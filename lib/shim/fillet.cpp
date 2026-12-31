// The fillet and the chamfer of edges.
#include "ctx.hpp"

#include <BRepFilletAPI_MakeChamfer.hxx>
#include <BRepFilletAPI_MakeFillet.hxx>

template <class Op> static int32_t cut_edges(Ctx *c, uint32_t a, const uint32_t *ids, size_t n, double size, uint32_t *out) {
    Op op(at(c, a));
    for (size_t i = 0; i < n; i++) op.Add(size, TopoDS::Edge(at(c, ids[i])));
    op.Build();
    if (!op.IsDone()) return EMPTY;
    return put_with_tags(c, op, {a}, out);
}

extern "C" {
// EMPTY: OCCT did not finish. The size can be too large for a face.
int32_t bc_fillet(void *p, uint32_t a, const uint32_t *ids, size_t n, double radius, uint32_t *out) {
    return guard(p, [&](Ctx *c) { return cut_edges<BRepFilletAPI_MakeFillet>(c, a, ids, n, radius, out); });
}

int32_t bc_chamfer(void *p, uint32_t a, const uint32_t *ids, size_t n, double distance, uint32_t *out) {
    return guard(p, [&](Ctx *c) { return cut_edges<BRepFilletAPI_MakeChamfer>(c, a, ids, n, distance, out); });
}
}
