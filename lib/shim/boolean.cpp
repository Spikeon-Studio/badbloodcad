// One try of a boolean, and the repair of a shape.
#include "ctx.hpp"

#include <BOPAlgo_GlueEnum.hxx>
#include <BRepAlgoAPI_Common.hxx>
#include <BRepAlgoAPI_Cut.hxx>
#include <BRepAlgoAPI_Fuse.hxx>
#include <BRepBuilderAPI_Copy.hxx>
#include <NCollection_List.hxx>
#include <ShapeFix_Shape.hxx>

extern "C" {
// One try of a boolean. kind: 0 add, 1 cut, 2 common. glue: 0 off, 1 shift, 2 full. EMPTY: OCCT did not finish.
int32_t bc_boolean(void *p, uint32_t a, uint32_t b, int32_t kind, double fuzzy, int32_t glue, int32_t simplify, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        BRepAlgoAPI_Fuse fuse;
        BRepAlgoAPI_Cut cut;
        BRepAlgoAPI_Common common;
        BRepAlgoAPI_BooleanOperation &op = kind == 0 ? (BRepAlgoAPI_BooleanOperation &)fuse
                                         : kind == 1 ? (BRepAlgoAPI_BooleanOperation &)cut : common;
        NCollection_List<TopoDS_Shape> la, lb;
        la.Append(at(c, a));
        lb.Append(at(c, b));
        op.SetArguments(la);
        op.SetTools(lb);
        if (fuzzy > 0) op.SetFuzzyValue(fuzzy);
        if (glue) op.SetGlue(glue == 1 ? BOPAlgo_GlueShift : BOPAlgo_GlueFull);
        op.Build();
        if (!op.IsDone()) return EMPTY;
        // Join the faces on one surface that the boolean divided. If the join fails, the faces stay divided.
        if (simplify) try { op.SimplifyResult(); } catch (const Standard_Failure &) {}
        return put_with_tags(c, op, {a, b}, out);
    });
}

int32_t bc_valid(void *p, uint32_t a, int32_t *out) {
    return guard(p, [&](Ctx *c) { *out = is_valid(at(c, a)); return OK; });
}

// Repair a copy of the shape. ShapeFix changes edges in place, and a result shares them with its inputs.
int32_t bc_fix(void *p, uint32_t a, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        ShapeFix_Shape f(BRepBuilderAPI_Copy(at(c, a), true, false).Shape());
        f.Perform();
        return put(c, f.Shape(), out);
    });
}
}
