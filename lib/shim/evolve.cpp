// A profile that goes around the outline of a face.
#include "child.hpp"

#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepOffsetAPI_MakeEvolved.hxx>
#include <GC_MakeArcOfCircle.hxx>

extern "C" {
// The profile has n parts in the plane x = 0. Each part has 6 numbers: the y and z of its start, of a point on it, and of its
// end. arcs[i] is 1 for an arc, and 0 for a line, which does not use the point on it. EMPTY: OCCT did not finish.
int32_t bc_evolve(void *p, uint32_t face, const int32_t *arcs, size_t n, const double *parts, double seconds, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        BRepBuilderAPI_MakeWire profile;
        for (size_t i = 0; i < n; i++) {
            const double *v = parts + 6 * i;
            const gp_Pnt a(0, v[0], v[1]), m(0, v[2], v[3]), b(0, v[4], v[5]);
            profile.Add(arcs[i] ? BRepBuilderAPI_MakeEdge(GC_MakeArcOfCircle(a, m, b).Value()).Edge() : BRepBuilderAPI_MakeEdge(a, b).Edge());
        }
        const TopoDS_Wire wire = profile.Wire();
        const TopoDS_Shape s = in_child(seconds, [&] {
            BRepOffsetAPI_MakeEvolved op(TopoDS::Face(at(c, face)), wire, GeomAbs_Arc, true, true, false, 1e-6);
            op.Build();
            return op.IsDone() ? op.Shape() : TopoDS_Shape();
        });
        return s.IsNull() ? (int32_t)EMPTY : put(c, s, out);
    });
}
}
