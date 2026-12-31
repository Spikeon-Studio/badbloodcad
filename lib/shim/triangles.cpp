// An exact solid from triangles.
#include "ctx.hpp"

#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakePolygon.hxx>
#include <BRepBuilderAPI_MakeSolid.hxx>
#include <BRepBuilderAPI_Sewing.hxx>
#include <ShapeUpgrade_UnifySameDomain.hxx>
#include <TopoDS_Shell.hxx>
#include <TopoDS_Solid.hxx>

extern "C" {
// The solid that closed triangles make. The triangles in one plane become one face.
int32_t bc_solid_of_triangles(void *p, const double *points, const uint64_t *index, size_t n, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        BRepBuilderAPI_Sewing sew(1e-7);
        const auto corner = [&](size_t i) { return gp_Pnt(points[3 * index[i]], points[3 * index[i] + 1], points[3 * index[i] + 2]); };
        for (size_t i = 0; i + 2 < n; i += 3)
            sew.Add(BRepBuilderAPI_MakeFace(BRepBuilderAPI_MakePolygon(corner(i), corner(i + 1), corner(i + 2), true).Wire(), true).Face());
        sew.Perform();
        const Shapes shells = explore(sew.SewedShape(), TopAbs_SHELL);
        if (shells.empty()) return EMPTY;
        ShapeUpgrade_UnifySameDomain u(BRepBuilderAPI_MakeSolid(TopoDS::Shell(shells[0])).Solid(), true, true, true);
        u.Build();
        return put(c, u.Shape(), out);
    });
}
}
