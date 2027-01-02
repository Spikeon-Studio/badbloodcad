// The table of the shapes, and small steps of OCCT.
#include "ctx.hpp"

#include <BRepBuilderAPI_Transform.hxx>
#include <BRepCheck_Analyzer.hxx>
#include <BRepGProp.hxx>
#include <GProp_GProps.hxx>
#include <BRep_Builder.hxx>
#include <Message.hxx>
#include <Message_Messenger.hxx>
#include <NCollection_List.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS_Compound.hxx>

#include <algorithm>
#include <cstring>
#include <malloc.h>

const TopoDS_Shape &at(Ctx *c, uint32_t i) {
    if (i >= c->table.size()) throw std::out_of_range("no shape with this number");
    return c->table[i];
}

int32_t put(Ctx *c, const TopoDS_Shape &s, uint32_t *out) {
    if (s.IsNull()) return EMPTY;
    c->table.push_back(s);
    *out = (uint32_t)(c->table.size() - 1);
    return OK;
}

Shapes explore(const TopoDS_Shape &s, TopAbs_ShapeEnum kind) {
    Shapes r;
    for (TopExp_Explorer e(s, kind); e.More(); e.Next()) r.push_back(e.Current());
    return r;
}

TopoDS_Shape join(const Shapes &v) {
    if (v.size() == 1) return v[0];
    TopoDS_Compound c;
    BRep_Builder b;
    b.MakeCompound(c);
    for (auto &s : v) b.Add(c, s);
    return c;
}

TopoDS_Shape moved(const TopoDS_Shape &s, const gp_Trsf &t) { return BRepBuilderAPI_Transform(s, t, true).Shape(); }

TopoDS_Shape translated(const TopoDS_Shape &s, double x, double y, double z) {
    gp_Trsf t;
    t.SetTranslation(gp_Vec(x, y, z));
    return moved(s, t);
}

double area(const TopoDS_Shape &s) {
    GProp_GProps g;
    BRepGProp::SurfaceProperties(s, g, 1e-7, false);
    return g.Mass();
}

// The volume by Gauss-Kronrod integration. The adaptive Gauss integration is wrong on a B-spline face with many knots.
double volume(const TopoDS_Shape &s) {
    GProp_GProps g;
    BRepGProp::VolumePropertiesGK(s, g, 1e-7, false, true);
    return g.Mass();
}

// The check of a full compound can fail if each solid in it is valid, so this function also checks the solids (or the
// faces) one at a time.
bool is_valid(const TopoDS_Shape &s) {
    if (BRepCheck_Analyzer(s).IsValid()) return true;
    if (s.ShapeType() != TopAbs_COMPOUND) return false;
    auto parts = explore(s, TopAbs_SOLID);
    if (parts.empty()) parts = explore(s, TopAbs_FACE);
    return !parts.empty() && std::all_of(parts.begin(), parts.end(),
                                         [](const TopoDS_Shape &x) { return BRepCheck_Analyzer(x).IsValid(); });
}

int32_t put_with_tags(Ctx *c, BRepBuilderAPI_MakeShape &op, const std::vector<uint32_t> &from, uint32_t *out, bool made) {
    const int32_t rc = put(c, op.Shape(), out);
    if (rc != OK) return rc;
    Tags all;
    for (uint32_t i : from) {
        auto have = c->tags.find(i);
        if (have == c->tags.end()) continue;
        for (auto &[name, faces] : have->second) {
            Shapes &mine = all[name];
            for (auto &f : faces) {
                const NCollection_List<TopoDS_Shape> &now = made && op.Modified(f).IsEmpty() ? op.Generated(f) : op.Modified(f);
                for (auto &m : now) if (m.ShapeType() == TopAbs_FACE) mine.push_back(m);
                if (now.IsEmpty() && !op.IsDeleted(f)) mine.push_back(f);
            }
        }
    }
    if (!all.empty()) c->tags[*out] = std::move(all);
    return OK;
}

extern "C" {
void *bc_new() {
    try {
        Message::DefaultMessenger()->ChangePrinters().Clear();    // OCCT writes its STEP log to the standard output
        return new Ctx;
    } catch (...) { return nullptr; }
}

void bc_free(void *p) {
    try { delete (Ctx *)p; } catch (...) {}
    malloc_trim(0);
}

// A value of 0 does not change the tolerance.
void bc_set_tolerance(void *p, double linear, double angular, double curve) {
    Ctx *c = (Ctx *)p;
    if (linear > 0) c->linear = linear;
    if (angular > 0) c->angular = angular;
    if (curve > 0) c->curve = curve;
}

void bc_sizes(void *p, uint64_t *points, uint64_t *index) {
    *points = ((Ctx *)p)->points.size();
    *index = ((Ctx *)p)->index.size();
}

void bc_take_arrays(void *p, double *points, size_t np, uint64_t *index, size_t ni) {
    Ctx *c = (Ctx *)p;
    std::copy_n(c->points.begin(), std::min(np, c->points.size()), points);
    std::copy_n(c->index.begin(), std::min(ni, c->index.size()), index);
    c->points = {};
    c->index = {};
}

uint64_t bc_bytes_len(void *p) { return ((Ctx *)p)->bytes.size(); }
uint64_t bc_error_len(void *p) { return ((Ctx *)p)->error.size(); }

static void take(std::string &s, uint8_t *d, size_t n) {
    std::memcpy(d, s.data(), std::min(n, s.size()));
    std::string().swap(s);
}
void bc_take_bytes(void *p, uint8_t *d, size_t n) { take(((Ctx *)p)->bytes, d, n); }
void bc_take_error(void *p, uint8_t *d, size_t n) { take(((Ctx *)p)->error, d, n); }
}
