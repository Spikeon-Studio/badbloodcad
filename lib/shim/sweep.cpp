// A face that moves along a path: square to the path, with a turn, or with no turn.
#include "ctx.hpp"

#include <BRepAlgoAPI_Cut.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakePolygon.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepLib.hxx>
#include <BRepOffsetAPI_MakePipeShell.hxx>
#include <GC_MakeArcOfCircle.hxx>
#include <Geom2d_Line.hxx>
#include <GeomAPI_Interpolate.hxx>
#include <Geom_BSplineCurve.hxx>
#include <Geom_CylindricalSurface.hxx>
#include <NCollection_HArray1.hxx>

#include <cmath>
#include <functional>

using Pipe = BRepOffsetAPI_MakePipeShell;

// The solids of the faces. Each hole of a face is its own solid, and the function cuts it. set: how the face turns on the
// path. A null shape: OCCT did not finish.
static TopoDS_Shape along(const TopoDS_Shape &faces, const TopoDS_Wire &path, bool closed, const std::function<void(Pipe &)> &set) {
    Shapes solids;
    for (auto &f : explore(faces, TopAbs_FACE)) {
        TopoDS_Shape body;
        for (auto &w : wires_of(f)) {
            Pipe pipe(path);
            set(pipe);
            pipe.Add(w);
            pipe.Build();
            if (!pipe.IsDone()) return {};
            if (!pipe.MakeSolid() && !closed) return {};
            TopoDS_Shape s = pipe.Shape();
            if (volume(s) < 0) s.Reverse();    // the face pointed along the path
            body = body.IsNull() ? s : BRepAlgoAPI_Cut(body, s).Shape();
        }
        solids.push_back(body);
    }
    return solids.empty() ? TopoDS_Shape() : join(solids);
}

static TopoDS_Wire wire_of(const TopoDS_Edge &e) { return BRepBuilderAPI_MakeWire(e).Wire(); }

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
    return wire_of(BRepBuilderAPI_MakeEdge(curve.Curve()).Edge());
}

// A helix around the z axis from z = 0 to the height h. Its radius has no effect on the turn.
static TopoDS_Wire helix(double h, double radians) {
    const occ::handle<Geom_CylindricalSurface> tube = new Geom_CylindricalSurface(gp_Ax3(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1)), 20.0);
    const occ::handle<Geom2d_Line> line = new Geom2d_Line(gp_Pnt2d(0, 0), gp_Dir2d(radians, h));
    const TopoDS_Edge e = BRepBuilderAPI_MakeEdge(line, tube, 0.0, std::hypot(radians, h)).Edge();
    BRepLib::BuildCurves3d(e);
    return wire_of(e);
}

extern "C" {
// The faces must be at the first point, square to the path. A closed path has no end faces.
int32_t bc_sweep(void *p, uint32_t a, const double *points, size_t n, int32_t closed, int32_t smooth, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        return put(c, along(at(c, a), path_wire(points, n, closed, smooth), closed, [](Pipe &pipe) {
            pipe.SetMode(false);    // the frame turns as little as it can
            pipe.SetTransitionMode(BRepBuilderAPI_RoundCorner);
        }), out);
    });
}

// The flat shape goes up from z = 0 to the height h, and it turns around the z axis.
int32_t bc_twist(void *p, uint32_t a, double h, double radians, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        const TopoDS_Wire up = wire_of(BRepBuilderAPI_MakeEdge(gp_Pnt(0, 0, 0), gp_Pnt(0, 0, h)).Edge());
        const TopoDS_Wire turn = helix(h, radians);
        return put(c, along(at(c, a), up, false, [&](Pipe &pipe) { pipe.SetMode(turn, false); }), out);
    });
}

// The face moves along the arc through 3 points (9 numbers), and it does not turn.
int32_t bc_face_arc(void *p, uint32_t f, const double *v, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        const GC_MakeArcOfCircle arc(gp_Pnt(v[0], v[1], v[2]), gp_Pnt(v[3], v[4], v[5]), gp_Pnt(v[6], v[7], v[8]));
        if (!arc.IsDone()) throw std::runtime_error("the three points are in one line");
        return put(c, along(at(c, f), wire_of(BRepBuilderAPI_MakeEdge(arc.Value()).Edge()), false, [](Pipe &pipe) {
            pipe.SetMode(gp_Ax2(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1), gp_Dir(1, 0, 0)));
            pipe.SetTolerance(1e-7, 1e-7, 1e-6);
        }), out);
    });
}
}
