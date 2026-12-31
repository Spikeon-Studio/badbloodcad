// The sum of a solid and a ball.
#include "ctx.hpp"

#include <BRepOffsetAPI_MakeOffsetShape.hxx>

extern "C" {
// Make the solid larger by r (r > 0), with round edges, or smaller (r < 0).
int32_t bc_offset_solid(void *p, uint32_t a, double r, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        BRepOffsetAPI_MakeOffsetShape off;
        off.PerformByJoin(at(c, a), r, 1e-6, BRepOffset_Skin, false, false, GeomAbs_Arc);
        if (!off.IsDone()) throw std::runtime_error("the exact offset failed");
        return put(c, off.Shape(), out);
    });
}
}
