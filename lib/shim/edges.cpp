// The names of the faces, and the edges between them.
#include "ctx.hpp"

#include <BRepAdaptor_Curve.hxx>
#include <BRepAdaptor_Surface.hxx>
#include <BRepClass_FaceClassifier.hxx>
#include <BRepGProp.hxx>
#include <BRep_Tool.hxx>
#include <GCPnts_QuasiUniformDeflection.hxx>
#include <GProp_GProps.hxx>
#include <GeomAPI_ProjectPointOnSurf.hxx>
#include <NCollection_IndexedMap.hxx>
#include <TopTools_ShapeMapHasher.hxx>

#include <algorithm>

enum { ANY = 0, CONVEX = 1, CONCAVE = 2 };

// The normal of the face at a point on it, away from the material. A null vector: the surface has no normal there.
static gp_Vec normal(const TopoDS_Face &f, const gp_Pnt &q) {
    double u, v;
    const GeomAPI_ProjectPointOnSurf near(q, BRep_Tool::Surface(f));
    if (near.NbPoints() == 0) return gp_Vec(0, 0, 0);
    near.LowerDistanceParameters(u, v);
    gp_Pnt at;
    gp_Vec du, dv;
    BRepAdaptor_Surface(f).D1(u, v, at, du, dv);
    gp_Vec n = du.Crossed(dv);
    if (n.Magnitude() < 1e-12) return gp_Vec(0, 0, 0);
    n.Normalize();
    return f.Orientation() == TopAbs_REVERSED ? n.Reversed() : n;
}

// The direction from a point of an edge into the face, square to the edge.
static gp_Vec into(const TopoDS_Face &f, const gp_Pnt &q, const gp_Vec &along, const gp_Vec &n) {
    const gp_Vec d = n.Crossed(along).Normalized();
    for (const double side : {1.0, -1.0}) {
        const BRepClass_FaceClassifier k(f, q.Translated(d * (side * 1e-3)), 1e-5);
        if (k.State() == TopAbs_IN || k.State() == TopAbs_ON) return d * side;
    }
    return d;
}

// CONVEX if the material is inside the angle, CONCAVE if not, and ANY for an edge where the surface turns no more than `turn`.
static int kind_of(const TopoDS_Edge &e, const TopoDS_Face &a, const TopoDS_Face &b, double turn) {
    const BRepAdaptor_Curve curve(e);
    gp_Pnt q;
    gp_Vec along;
    curve.D1((curve.FirstParameter() + curve.LastParameter()) / 2, q, along);
    if (along.Magnitude() < 1e-12) return ANY;
    along.Normalize();
    const gp_Vec na = normal(a, q), nb = normal(b, q);
    if (na.Magnitude() == 0 || nb.Magnitude() == 0 || na.Crossed(nb).Magnitude() < 1e-6 || na.Angle(nb) <= turn) return ANY;
    return na.Dot(into(b, q, along, nb)) < 0 ? CONVEX : CONCAVE;
}

extern "C" {
// Give the name to all the faces of the shape.
int32_t bc_tag(void *p, uint32_t a, const char *name, size_t n, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        const TopoDS_Shape s = at(c, a);
        Tags all;
        if (c->tags.count(a)) all = c->tags[a];
        Shapes &mine = all[std::string(name, n)];
        for (auto &f : explore(s, TopAbs_FACE)) mine.push_back(f);
        const int32_t rc = put(c, s, out);
        c->tags[*out] = std::move(all);
        return rc;
    });
}

// Put the edges with an angle, between two faces, in the table. They have the numbers first, first + 1, ... With two
// names, an edge must have a face with each name. kind: ANY, CONVEX, or CONCAVE. turn: the surface turns more than this angle
// (radians) at the edge.
int32_t bc_edges(void *p, uint32_t a, const char *one, size_t n_one, const char *two, size_t n_two, int32_t kind, double turn,
                 uint32_t *first, uint64_t *count) {
    return guard(p, [&](Ctx *c) {
        const TopoDS_Shape s = at(c, a);
        NCollection_IndexedMap<TopoDS_Shape, TopTools_ShapeMapHasher> edges;
        std::vector<Shapes> owners;
        for (auto &f : explore(s, TopAbs_FACE))
            for (auto &e : explore(f, TopAbs_EDGE)) {
                const size_t i = edges.Add(e);
                if (i > owners.size()) owners.emplace_back();
                owners[i - 1].push_back(f);
            }
        const auto names = c->tags.find(a);
        const auto has = [&](const TopoDS_Shape &f, const std::string &name) {
            if (names == c->tags.end() || !names->second.count(name)) return false;
            const Shapes &v = names->second[name];
            return std::any_of(v.begin(), v.end(), [&](const TopoDS_Shape &x) { return x.IsSame(f); });
        };
        const std::string na(one, n_one), nb(two, n_two);
        Shapes found;
        for (size_t i = 0; i < owners.size(); i++) {
            if (owners[i].size() != 2) continue;
            const TopoDS_Face fa = TopoDS::Face(owners[i][0]), fb = TopoDS::Face(owners[i][1]);
            const TopoDS_Edge e = TopoDS::Edge(edges.FindKey((int)i + 1));
            if (n_one + n_two && !(has(fa, na) && has(fb, nb)) && !(has(fb, na) && has(fa, nb))) continue;
            if (BRep_Tool::Degenerated(e)) continue;
            const int is = kind_of(e, fa, fb, turn);
            if (is != ANY && (kind == ANY || kind == is)) found.push_back(e);
        }
        *first = (uint32_t)c->table.size();
        *count = found.size();
        c->table.insert(c->table.end(), found.begin(), found.end());
        return OK;
    });
}

// Put the faces that have the edge in the table. They have the numbers first, first + 1, ...
int32_t bc_edge_faces(void *p, uint32_t a, uint32_t e, uint32_t *first, uint64_t *count) {
    return guard(p, [&](Ctx *c) {
        const TopoDS_Shape edge = at(c, e);
        Shapes found;
        for (auto &f : explore(at(c, a), TopAbs_FACE)) {
            const Shapes mine = explore(f, TopAbs_EDGE);
            if (std::any_of(mine.begin(), mine.end(), [&](const TopoDS_Shape &x) { return x.IsSame(edge); })) found.push_back(f);
        }
        *first = (uint32_t)c->table.size();
        *count = found.size();
        c->table.insert(c->table.end(), found.begin(), found.end());
        return OK;
    });
}

// v gets the normal of the face at the point q, away from the material. EMPTY: the surface has no normal there.
int32_t bc_face_normal(void *p, uint32_t f, const double *q, double *v) {
    return guard(p, [&](Ctx *c) -> int32_t {
        const gp_Vec n = normal(TopoDS::Face(at(c, f)), gp_Pnt(q[0], q[1], q[2]));
        if (n.Magnitude() == 0) return EMPTY;
        v[0] = n.X(), v[1] = n.Y(), v[2] = n.Z();
        return OK;
    });
}

int32_t bc_edge_length(void *p, uint32_t e, double *out) {
    return guard(p, [&](Ctx *c) {
        GProp_GProps g;
        BRepGProp::LinearProperties(at(c, e), g);
        *out = g.Mass();
        return OK;
    });
}

// v gets 12 numbers: the point and the direction at the start of the edge, and then the same at its end. The direction is
// 0, 0, 0 where the curve has no direction.
int32_t bc_edge_ends(void *p, uint32_t e, double *v) {
    return guard(p, [&](Ctx *c) {
        const BRepAdaptor_Curve curve(TopoDS::Edge(at(c, e)));
        const bool reversed = at(c, e).Orientation() == TopAbs_REVERSED;
        const double first = curve.FirstParameter(), last = curve.LastParameter();
        for (const double u : {reversed ? last : first, reversed ? first : last}) {
            gp_Pnt q;
            gp_Vec d;
            curve.D1(u, q, d);
            if (d.Magnitude() > 1e-12) d.Normalize();
            else d = gp_Vec(0, 0, 0);
            if (reversed) d.Reverse();
            for (const double x : {q.X(), q.Y(), q.Z(), d.X(), d.Y(), d.Z()}) *v++ = x;
        }
        return OK;
    });
}

// The points along an edge, in its direction: x, y, z for bc_take_arrays.
int32_t bc_edge_points(void *p, uint32_t e, double step) {
    return guard(p, [&](Ctx *c) {
        const BRepAdaptor_Curve curve(TopoDS::Edge(at(c, e)));
        const GCPnts_QuasiUniformDeflection d(curve, std::min(c->curve, step / 10));
        const int n = d.NbPoints();
        const bool reversed = at(c, e).Orientation() == TopAbs_REVERSED;
        c->points.clear();
        c->index.clear();
        for (int i = 1; i <= n; i++) {
            const gp_Pnt q = d.Value(reversed ? n + 1 - i : i);
            c->points.insert(c->points.end(), {q.X(), q.Y(), q.Z()});
        }
        return OK;
    });
}
}
