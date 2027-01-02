// Faces at a place in space: the solid that a face makes when it moves, and the split of a solid.
#include "ctx.hpp"

#include <BRepAlgoAPI_Splitter.hxx>
#include <BRepPrimAPI_MakePrism.hxx>
#include <NCollection_List.hxx>

extern "C" {
// The solid that the face fills when it moves along the vector by (3 numbers).
int32_t bc_face_prism(void *p, uint32_t f, const double *by, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        TopoDS_Shape s = BRepPrimAPI_MakePrism(at(c, f), gp_Vec(by[0], by[1], by[2])).Shape();
        if (volume(s) < 0) s.Reverse();    // the face pointed along the vector
        return put(c, s, out);
    });
}

// The parts of the solid between the faces, in one compound. EMPTY: OCCT did not finish.
int32_t bc_split(void *p, uint32_t a, const uint32_t *faces, size_t n, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        NCollection_List<TopoDS_Shape> body, cutters;
        body.Append(at(c, a));
        for (size_t i = 0; i < n; i++) cutters.Append(at(c, faces[i]));
        BRepAlgoAPI_Splitter op;
        op.SetArguments(body);
        op.SetTools(cutters);
        op.Build();
        if (!op.IsDone()) return EMPTY;
        return put_with_tags(c, op, {a}, out);
    });
}
}
