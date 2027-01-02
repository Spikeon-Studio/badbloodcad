// Faces from exact curves.
#include "ctx.hpp"

#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRep_Tool.hxx>
#include <GC_MakeArcOfCircle.hxx>
#include <GeomAPI_ProjectPointOnCurve.hxx>
#include <GeomAPI_PointsToBSpline.hxx>
#include <Geom_BSplineCurve.hxx>
#include <NCollection_Array1.hxx>
#include <NCollection_HSequence.hxx>
#include <ShapeAnalysis_FreeBounds.hxx>
#include <ShapeExtend_WireData.hxx>
#include <ShapeFix_Wire.hxx>
#include <TopLoc_Location.hxx>
#include <gp_Circ.hxx>

#include <cmath>

enum { LINE = 0, ARC = 1, CIRCLE = 2, SPLINE = 3, SMOOTH = 4, THROUGH = 5, NEXT = 6 };

static TopoDS_Edge spline(const double *v) {
    const int degree = (int)v[0], nk = (int)v[1], np = (int)v[2];
    const bool weights = v[3] != 0;
    const double *k = v + 4, *q = k + nk, *w = q + 2 * np;
    std::vector<double> knots;
    std::vector<int> times;
    for (int i = 0; i < nk; i++) {
        if (!knots.empty() && std::abs(k[i] - knots.back()) < 1e-12) times.back()++;
        else { knots.push_back(k[i]); times.push_back(1); }
    }
    NCollection_Array1<gp_Pnt> points(1, np);
    for (int i = 0; i < np; i++) points.SetValue(i + 1, gp_Pnt(q[2 * i], q[2 * i + 1], 0));
    NCollection_Array1<double> K(1, (int)knots.size());
    NCollection_Array1<int> M(1, (int)knots.size());
    for (size_t i = 0; i < knots.size(); i++) {
        K.SetValue((int)i + 1, knots[i]);
        M.SetValue((int)i + 1, times[i]);
    }
    if (!weights) return BRepBuilderAPI_MakeEdge(new Geom_BSplineCurve(points, K, M, degree)).Edge();
    NCollection_Array1<double> W(1, np);
    for (int i = 0; i < np; i++) W.SetValue(i + 1, w[i]);
    return BRepBuilderAPI_MakeEdge(new Geom_BSplineCurve(points, W, K, M, degree)).Edge();
}

// A smooth curve that is not more than the tolerance from each of the n points (x, y). OCCT can give a curve that is not
// good between the points: see bc_spline_fits.
static occ::handle<Geom_BSplineCurve> curve_near(const double *p, int n, double tolerance) {
    NCollection_Array1<gp_Pnt> points(1, n);
    for (int i = 0; i < n; i++) points.SetValue(i + 1, gp_Pnt(p[2 * i], p[2 * i + 1], 0));
    GeomAPI_PointsToBSpline f(points, 3, 8, GeomAbs_C2, tolerance);
    if (!f.IsDone()) throw std::runtime_error("OCCT found no curve near the points");
    return f.Curve();
}

// The edge of one curve. `v` goes to the numbers of the next curve. A null edge: a line with no length.
static TopoDS_Edge edge_of(int kind, const double *v) {
    const gp_Pnt a(v[0], v[1], 0);
    switch (kind) {
    case LINE:
        if (std::abs(v[2] - v[0]) + std::abs(v[3] - v[1]) < 1e-12) return TopoDS_Edge();
        return BRepBuilderAPI_MakeEdge(a, gp_Pnt(v[2], v[3], 0)).Edge();
    case ARC:
        return BRepBuilderAPI_MakeEdge(gp_Circ(gp_Ax2(a, gp_Dir(0, 0, 1)), v[2]), v[3], v[4]).Edge();
    case CIRCLE:
        return BRepBuilderAPI_MakeEdge(gp_Circ(gp_Ax2(a, gp_Dir(0, 0, 1)), v[2])).Edge();
    case THROUGH:
        return BRepBuilderAPI_MakeEdge(GC_MakeArcOfCircle(a, gp_Pnt(v[2], v[3], 0), gp_Pnt(v[4], v[5], 0)).Value()).Edge();
    case SPLINE:
        return spline(v);
    case SMOOTH:
        return BRepBuilderAPI_MakeEdge(curve_near(v + 2, (int)v[1], v[0])).Edge();    // the tolerance, the number of points, the points
    }
    throw std::runtime_error("unknown kind of curve");
}

using Edges = occ::handle<NCollection_HSequence<TopoDS_Shape>>;

static occ::handle<Geom_Curve> curve_of(const TopoDS_Shape &edge) {
    TopLoc_Location at;
    double a, b;
    return BRep_Tool::Curve(TopoDS::Edge(edge), at, a, b);
}

// The edges of the wire, with the first one of `edges` at the start. OCCT starts a wire at an edge that depends on the
// rounding of the numbers, and a loft joins the edges of two wires by their place. The wire has copies of the edges, but
// each copy has the curve of its edge.
static occ::handle<ShapeExtend_WireData> in_order(const TopoDS_Wire &wire, const Edges &edges) {
    const occ::handle<ShapeExtend_WireData> data = new ShapeExtend_WireData(wire);
    const int n = data->NbEdges();
    for (int i = 1; i <= edges->Length(); i++)
        for (int k = 1; k <= n; k++) {
            if (curve_of(data->Edge(k)) != curve_of(edges->Value(i))) continue;
            if (k > 1) data->SetLast(k - 1);
            return data;
        }
    return data;
}

// Join the edges, and add each closed wire to `wires`.
static void close_wires(const Edges &edges, double gap, Shapes &wires) {
    if (edges->IsEmpty()) return;
    const Edges found = ShapeAnalysis_FreeBounds::ConnectEdgesToWires(edges, gap, false);
    for (int i = 1; i <= found->Length(); i++) {
        ShapeFix_Wire fix;
        fix.Load(in_order(TopoDS::Wire(found->Value(i)), edges));
        fix.SetPrecision(gap);
        fix.FixConnected(gap);
        fix.FixClosed(gap);
        if (fix.Wire().Closed()) wires.push_back(fix.Wire());
    }
}

// The angle between two directions, from 0 to pi.
static double turn(double a, double b) { return std::abs(std::remainder(b - a, 2 * M_PI)); }

// True if the smooth curve near the n points is good: each point is not more than the tolerance from it, and also the points
// on the lines between them, with the height of the arc that the two ends of the line show. `step`: the distance between the
// points on a line that this measures.
static bool curve_is_good(const double *p, int n, double tolerance, double step) {
    const occ::handle<Geom_BSplineCurve> curve = curve_near(p, n, 0.5 * tolerance);
    std::vector<double> length(n - 1), way(n - 1), angle(n, 0.0), t(n, 0.0);
    for (int i = 0; i + 1 < n; i++) {
        const double x = p[2 * i + 2] - p[2 * i], y = p[2 * i + 3] - p[2 * i + 1];
        length[i] = std::hypot(x, y);
        way[i] = std::atan2(y, x);
        t[i + 1] = t[i] + length[i];
    }
    for (int i = 1; i + 1 < n; i++) angle[i] = turn(way[i - 1], way[i]);
    if (n > 2) {
        angle[0] = angle[1];
        angle[n - 1] = angle[n - 2];
    }
    const double u0 = curve->FirstParameter(), u1 = curve->LastParameter(), all = t[n - 1];
    for (double &x : t) x = u0 + (u1 - u0) * x / all;
    // look only near the place where the point must be, because the curve can come near itself
    const double around = 0.05 * (u1 - u0) + 2.0 * (t[1] - t[0]);
    const auto is_near = [&](double x, double y, double low, double high, double limit) {
        const GeomAPI_ProjectPointOnCurve q(gp_Pnt(x, y, 0), curve, std::max(u0, low - around), std::min(u1, high + around));
        return q.NbPoints() > 0 && q.LowerDistance() <= limit;
    };
    for (int i = 0; i < n; i++)
        if (!is_near(p[2 * i], p[2 * i + 1], t[i], t[i], tolerance)) return false;
    for (int i = 0; i + 1 < n; i++) {
        const double height = 1.5 * length[i] * (angle[i] + angle[i + 1]) / 16.0;
        const int k = std::max(1, (int)std::ceil(length[i] / step) - 1);
        for (int j = 1; j <= k; j++) {
            const double u = (double)j / (k + 1);
            const double x = p[2 * i] + u * (p[2 * i + 2] - p[2 * i]), y = p[2 * i + 1] + u * (p[2 * i + 3] - p[2 * i + 1]);
            if (!is_near(x, y, t[i], t[i + 1], tolerance + 4.0 * u * (1.0 - u) * height)) return false;
        }
    }
    return true;
}

extern "C" {
// OK if a smooth curve near the n points (x, y) is good, and EMPTY if not. See curve_is_good.
int32_t bc_spline_fits(void *p, const double *points, size_t n, double tolerance, double step) {
    return guard(p, [&](Ctx *) -> int32_t {
        try {
            return curve_is_good(points, (int)n / 2, tolerance, step) ? OK : EMPTY;
        } catch (const std::exception &) {    // OCCT found no curve
            return EMPTY;
        }
    });
}

// The faces of the closed wires that the curves make, by the even-odd rule. `places` has the place of the first number of
// each curve in `values`. The ends of two curves can be `gap` apart. After NEXT, the curves make new wires.
// largest: only the wire with the largest area.
int32_t bc_curves(void *p, const int32_t *kinds, size_t n, const uint64_t *places, const double *values, double gap, int32_t largest,
                  uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        Shapes wires;
        Edges edges = new NCollection_HSequence<TopoDS_Shape>();
        for (size_t i = 0; i < n; i++) {
            if (kinds[i] == NEXT) {
                close_wires(edges, gap, wires);
                edges = new NCollection_HSequence<TopoDS_Shape>();
                continue;
            }
            const TopoDS_Edge e = edge_of(kinds[i], values + places[i]);
            if (!e.IsNull()) edges->Append(e);
        }
        close_wires(edges, gap, wires);
        if (largest) {
            TopoDS_Face best;
            for (auto &w : wires) {
                const TopoDS_Face f = face_of(TopoDS::Wire(w));
                if (best.IsNull() || area(f) > area(best)) best = f;
            }
            return best.IsNull() ? (int32_t)EMPTY : put(c, best, out);
        }
        const TopoDS_Shape f = wires_to_faces(wires);
        return f.IsNull() ? (int32_t)EMPTY : put(c, f, out);
    });
}
}
