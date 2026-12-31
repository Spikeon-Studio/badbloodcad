// From 2D to 3D, from 3D to 2D, and the offset of a 2D shape.
#include "ctx.hpp"

#include <BRepAlgoAPI_Common.hxx>
#include <BRepBndLib.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepOffsetAPI_MakeOffset.hxx>
#include <BRepPrimAPI_MakePrism.hxx>
#include <BRepPrimAPI_MakeRevol.hxx>
#include <Bnd_Box.hxx>
#include <gp_Ax1.hxx>

extern "C" {
int32_t bc_extrude(void *p, uint32_t a, double h, uint32_t *out) {
    return guard(p, [&](Ctx *c) { return put(c, BRepPrimAPI_MakePrism(at(c, a), gp_Vec(0, 0, h)).Shape(), out); });
}

// Revolve a 2D shape (x is the radius, y is the height) about z.
int32_t bc_revolve(void *p, uint32_t a, double degrees, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        gp_Trsf up;
        up.SetRotation(gp_Ax1(gp_Pnt(0, 0, 0), gp_Dir(1, 0, 0)), M_PI / 2);
        gp_Ax1 z(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1));
        return put(c, BRepPrimAPI_MakeRevol(moved(at(c, a), up), z, degrees * M_PI / 180).Shape(), out);
    });
}

// The cut of a solid at the height z, as faces at z = 0. EMPTY: the plane does not touch the solid.
int32_t bc_section(void *p, uint32_t a, double z, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        Bnd_Box b;
        BRepBndLib::AddOptimal(at(c, a), b, false, false);
        if (b.IsVoid()) return EMPTY;
        gp_Pnt lo = b.CornerMin(), hi = b.CornerMax();
        gp_Pln plane(gp_Pnt(0, 0, z), gp_Dir(0, 0, 1));
        TopoDS_Face f = BRepBuilderAPI_MakeFace(plane, lo.X() - 1, hi.X() + 1, lo.Y() - 1, hi.Y() + 1).Face();
        BRepAlgoAPI_Common op(f, at(c, a));
        if (!op.IsDone()) throw std::runtime_error("the section failed");
        op.SimplifyResult();
        auto faces = explore(op.Shape(), TopAbs_FACE);
        if (faces.empty()) return EMPTY;
        return put(c, translated(join(faces), 0, 0, -z), out);
    });
}

int32_t bc_wire_count(void *p, uint32_t face, uint64_t *out) {
    return guard(p, [&](Ctx *c) { *out = wires_of(at(c, face)).size(); return OK; });
}

// The faces of one filled wire of a face (0 is the outline), larger by delta. A smaller outline can divide into many
// faces or go away (EMPTY), and a larger outline can close a gap into a hole. round: 1 for arcs, 0 for sharp corners.
int32_t bc_offset_wire(void *p, uint32_t face, uint64_t i, double delta, int32_t round, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        TopoDS_Face f = face_of(TopoDS::Wire(wires_of(at(c, face)).at(i)));
        BRepOffsetAPI_MakeOffset m(f, round ? GeomAbs_Arc : GeomAbs_Intersection);
        m.Perform(delta);
        if (!m.IsDone()) throw std::runtime_error("the exact offset failed");
        if (m.Shape().IsNull()) return EMPTY;
        auto w = explore(m.Shape(), TopAbs_WIRE);
        return w.empty() ? (int32_t)EMPTY : put(c, wires_to_faces(w), out);
    });
}
}
