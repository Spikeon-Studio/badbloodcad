// The first shapes: solids, a circle, and a face from polygons.
#include "ctx.hpp"

#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <BRepPrimAPI_MakeCone.hxx>
#include <BRepPrimAPI_MakeCylinder.hxx>
#include <BRepPrimAPI_MakeSphere.hxx>
#include <ShapeFix_Face.hxx>
#include <gp_Circ.hxx>

extern "C" {
int32_t bc_box(void *p, double x, double y, double z, uint32_t *out) {
    return guard(p, [&](Ctx *c) { return put(c, BRepPrimAPI_MakeBox(x, y, z).Shape(), out); });
}

int32_t bc_cone(void *p, double h, double r1, double r2, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        if (std::abs(r1 - r2) < 1e-12) return put(c, BRepPrimAPI_MakeCylinder(r1, h).Shape(), out);
        return put(c, BRepPrimAPI_MakeCone(r1, r2, h).Shape(), out);
    });
}

int32_t bc_sphere(void *p, double r, uint32_t *out) {
    return guard(p, [&](Ctx *c) { return put(c, BRepPrimAPI_MakeSphere(r).Shape(), out); });
}

int32_t bc_circle(void *p, double r, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        gp_Circ k(gp_Ax2(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1)), r);
        TopoDS_Wire w = BRepBuilderAPI_MakeWire(BRepBuilderAPI_MakeEdge(k).Edge()).Wire();
        return put(c, BRepBuilderAPI_MakeFace(XY, w, true).Face(), out);
    });
}

// One face: the first loop is the outline (counterclockwise), and the other loops are holes.
int32_t bc_face(void *p, const double *points, const uint64_t *sizes, uint64_t loops, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        BRepBuilderAPI_MakeFace m(XY, polygon_wire(points, sizes[0]), true);
        for (uint64_t i = 1, k = sizes[0]; i < loops; k += sizes[i++]) m.Add(polygon_wire(points + 2 * k, sizes[i]));
        ShapeFix_Face fix(m.Face());
        fix.FixOrientation();
        return put(c, fix.Face(), out);
    });
}
}
