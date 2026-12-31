// A face that moves along a path.
#include "ctx.hpp"

#include <BRepAlgoAPI_Cut.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakePolygon.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepOffsetAPI_MakePipeShell.hxx>
#include <GeomAPI_Interpolate.hxx>
#include <Geom_BSplineCurve.hxx>
#include <NCollection_HArray1.hxx>

// A smooth curve through the points, or straight lines between them.
static TopoDS_Wire path_wire(const double *p, size_t n, bool closed, bool smooth) {
    if (!smooth) {
        BRepBuilderAPI_MakePolygon m;
        for (size_t i = 0; i < n; i++) m.Add(gp_Pnt(p[3 * i], p[3 * i + 1], p[3 * i + 2]));
        if (closed) m.Close();
        return m.Wire();
    }
    occ::handle<NCollection_HArray1<gp_Pnt>> v = new NCollection_HArray1<gp_Pnt>(1, (int)n);
    for (size_t i = 0; i < n; i++) v->SetValue((int)i + 1, gp_Pnt(p[3 * i], p[3 * i + 1], p[3 * i + 2]));
    GeomAPI_Interpolate curve(v, closed, 1e-7);
    curve.Perform();
    if (!curve.IsDone()) throw std::runtime_error("OCCT found no smooth curve through the points");
    return BRepBuilderAPI_MakeWire(BRepBuilderAPI_MakeEdge(curve.Curve()).Edge()).Wire();
}

extern "C" {
// The faces must be at the first point, square to the path. A closed path has no end faces.
int32_t bc_sweep(void *p, uint32_t a, const double *points, size_t n, int32_t closed, int32_t smooth, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        const TopoDS_Wire path = path_wire(points, n, closed, smooth);
        Shapes solids;
        for (auto &f : explore(at(c, a), TopAbs_FACE)) {
            TopoDS_Shape body;
            for (auto &w : wires_of(f)) {
                BRepOffsetAPI_MakePipeShell pipe(path);
                pipe.SetMode(false);    // the frame turns as little as it can
                pipe.SetTransitionMode(BRepBuilderAPI_RoundCorner);
                pipe.Add(w);
                pipe.Build();
                if (!pipe.IsDone()) return EMPTY;
                // a closed pipe is one shell, and a solid must close
                if (!pipe.MakeSolid() && !closed) return EMPTY;
                body = body.IsNull() ? pipe.Shape() : BRepAlgoAPI_Cut(body, pipe.Shape()).Shape();
            }
            solids.push_back(body);
        }
        return put(c, join(solids), out);
    });
}
}
