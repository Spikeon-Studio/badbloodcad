// One solid from solids that touch on whole faces, with no boolean.
#include "ctx.hpp"

#include <BRepAdaptor_Surface.hxx>
#include <BRepBuilderAPI_Sewing.hxx>
#include <BRepGProp.hxx>
#include <BRepTools.hxx>
#include <GProp_GProps.hxx>
#include <ShapeFix_Solid.hxx>
#include <TopoDS_Shell.hxx>
#include <TopoDS_Solid.hxx>

#include <algorithm>

namespace {
struct Side {
    size_t part;
    TopoDS_Shape face;
    double area;
    gp_Pnt center;
    gp_Vec normal;    // in the middle of the face, away from the material. It has no length if the surface has no normal there
    bool drop;
};
Side side_of(size_t part, const TopoDS_Shape &s) {
    const TopoDS_Face f = TopoDS::Face(s);
    GProp_GProps g;
    BRepGProp::SurfaceProperties(f, g);
    double u0, u1, v0, v1;
    BRepTools::UVBounds(f, u0, u1, v0, v1);
    gp_Pnt q;
    gp_Vec du, dv;
    BRepAdaptor_Surface(f).D1((u0 + u1) / 2, (v0 + v1) / 2, q, du, dv);
    gp_Vec n = du.Crossed(dv);
    if (n.Magnitude() > 1e-12) n.Normalize(); else n = gp_Vec(0, 0, 0);
    return {part, f, g.Mass(), g.CentreOfMass(), f.Orientation() == TopAbs_REVERSED ? n.Reversed() : n, false};
}
bool touch(const Side &a, const Side &b) {
    return a.part != b.part && std::abs(a.area - b.area) <= 1e-6 * std::max(1.0, a.area) && a.center.Distance(b.center) <= 1e-5
           && a.normal.Dot(b.normal) < -0.999999;
}
}

extern "C" {
// Remove each pair of equal faces of two solids, and sew the other faces. EMPTY: the solids have no such pair.
int32_t bc_join_touching(void *p, const uint32_t *ids, size_t n, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        std::vector<Side> v;
        for (size_t i = 0; i < n; i++)
            for (auto &f : explore(at(c, ids[i]), TopAbs_FACE)) v.push_back(side_of(i, f));
        bool any = false;
        for (size_t i = 0; i < v.size(); i++)
            for (size_t j = i + 1; j < v.size() && !v[i].drop; j++)
                if (!v[j].drop && touch(v[i], v[j])) any = v[i].drop = v[j].drop = true;
        if (!any) return EMPTY;
        BRepBuilderAPI_Sewing sew(1e-6);
        for (auto &s : v) if (!s.drop) sew.Add(s.face);
        sew.Perform();
        Shapes solids;
        for (auto &s : explore(sew.SewedShape(), TopAbs_SHELL)) solids.push_back(ShapeFix_Solid().SolidFromShell(TopoDS::Shell(s)));
        if (solids.empty()) throw std::runtime_error("the faces did not make a shell");
        return put(c, join(solids), out);
    });
}
}
