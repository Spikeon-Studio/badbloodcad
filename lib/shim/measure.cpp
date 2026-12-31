// The parts and the properties of a shape.
#include "ctx.hpp"

#include <BRepBndLib.hxx>
#include <BRepGProp.hxx>
#include <BRep_Builder.hxx>
#include <Bnd_Box.hxx>
#include <GProp_GProps.hxx>
#include <TopoDS_Compound.hxx>

extern "C" {
// Put each solid (kind 0) or face (kind 1) of the shape in the table. They have the numbers first, first + 1, ...
int32_t bc_parts(void *p, uint32_t a, int32_t kind, uint32_t *first, uint64_t *count) {
    return guard(p, [&](Ctx *c) {
        auto v = explore(at(c, a), kind == 0 ? TopAbs_SOLID : TopAbs_FACE);
        *first = (uint32_t)c->table.size();
        *count = v.size();
        c->table.insert(c->table.end(), v.begin(), v.end());
        const auto names = c->tags.find(a);
        if (names != c->tags.end())
            for (uint32_t i = 0; i < v.size(); i++) c->tags[*first + i] = names->second;
        return OK;
    });
}

int32_t bc_count(void *p, uint32_t a, int32_t kind, uint64_t *out) {
    return guard(p, [&](Ctx *c) {
        *out = explore(at(c, a), kind == 0 ? TopAbs_SOLID : TopAbs_FACE).size();
        return OK;
    });
}

// One compound that holds the shapes, with no boolean between them.
int32_t bc_compound(void *p, const uint32_t *ids, uint64_t n, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        TopoDS_Compound s;
        BRep_Builder b;
        b.MakeCompound(s);
        for (uint64_t i = 0; i < n; i++) b.Add(s, at(c, ids[i]));
        const int32_t rc = put(c, s, out);
        for (uint64_t i = 0; i < n; i++) {
            const auto names = c->tags.find(ids[i]);
            if (names == c->tags.end()) continue;
            for (auto &[name, faces] : names->second) {
                Shapes &all = c->tags[*out][name];
                all.insert(all.end(), faces.begin(), faces.end());
            }
        }
        return rc;
    });
}

int32_t bc_volume(void *p, uint32_t a, double *out) {
    return guard(p, [&](Ctx *c) { *out = volume(at(c, a)); return OK; });
}

int32_t bc_area(void *p, uint32_t a, double *out) {
    return guard(p, [&](Ctx *c) { *out = area(at(c, a)); return OK; });
}

// x0, y0, z0, x1, y1, z1 of the true surfaces.
int32_t bc_bounds(void *p, uint32_t a, double *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        Bnd_Box b;
        BRepBndLib::AddOptimal(at(c, a), b, false, false);
        if (b.IsVoid()) return EMPTY;
        gp_Pnt lo = b.CornerMin(), hi = b.CornerMax();
        const double v[6] = {lo.X(), lo.Y(), lo.Z(), hi.X(), hi.Y(), hi.Z()};
        std::copy(v, v + 6, out);
        return OK;
    });
}
}
