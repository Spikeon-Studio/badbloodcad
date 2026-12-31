// The exact image of a solid when a polynomial moves each point.
//
// If each point of a B-spline of degree p with the weights w moves by a polynomial of degree d, the result is a B-spline of
// degree d p with the weights w^d and the same knots. So the points at the Greville places of the new spline are sufficient to
// find it. This has two steps, because the polynomial is not in C++: bc_warp_points gives the points, and bc_warp_poly
// gets them after they moved.
#include "ctx.hpp"

#include <BRepBuilderAPI_Copy.hxx>
#include <BRepBuilderAPI_NurbsConvert.hxx>
#include <BRepTools.hxx>
#include <BRep_Builder.hxx>
#include <BRep_Tool.hxx>
#include <Geom2d_Curve.hxx>
#include <GeomConvert.hxx>
#include <Geom_BSplineCurve.hxx>
#include <Geom_BSplineSurface.hxx>
#include <Geom_TrimmedCurve.hxx>
#include <NCollection_Array1.hxx>
#include <NCollection_Array2.hxx>
#include <NCollection_IndexedMap.hxx>
#include <ShapeAnalysis_ShapeTolerance.hxx>
#include <ShapeFix_Solid.hxx>
#include <ShapeUpgrade_ShapeDivideClosed.hxx>
#include <TopExp.hxx>
#include <TopTools_ShapeMapHasher.hxx>
#include <math_Gauss.hxx>
#include <math_Matrix.hxx>

#include <cmath>
#include <random>

static const double TOLERANCE = 1e-6;
static const int CHECKS = 12;    // the points of each face that prove that the map is a polynomial of this degree

using ShapeMap = NCollection_IndexedMap<TopoDS_Shape, TopTools_ShapeMapHasher>;

// The splines of one degree with these knots.
struct Space {
    int degree;
    std::vector<double> knots;
    std::vector<int> times;

    std::vector<double> full() const {
        std::vector<double> t;
        for (size_t i = 0; i < knots.size(); i++) t.insert(t.end(), times[i], knots[i]);
        return t;
    }
    int size() const { return (int)full().size() - degree - 1; }

    // The space for the points after a polynomial of degree d moved them. An inner knot keeps its continuity.
    Space raised(int d) const {
        Space s{d * degree, knots, times};
        for (int &m : s.times) m += s.degree - degree;
        s.times.front() = s.times.back() = s.degree + 1;
        return s;
    }

    // One place for each control point, where an interpolation is stable.
    std::vector<double> places() const {
        const std::vector<double> t = full();
        std::vector<double> out(size());
        for (size_t i = 0; i < out.size(); i++) {
            double sum = 0;
            for (int k = 1; k <= degree; k++) sum += t[i + k];
            out[i] = std::min(std::max(sum / degree, t.front()), t.back());
        }
        return out;
    }

    // The value of each basis function at each place: a row for each place.
    math_Matrix values(const std::vector<double> &at) const {
        const std::vector<double> t = full();
        const int n = size();
        math_Matrix out(1, (int)at.size(), 1, n, 0.0);
        for (size_t row = 0; row < at.size(); row++) {
            const double x = at[row];
            int span = degree;
            while (span < n - 1 && x >= t[span + 1]) span++;
            std::vector<double> v(degree + 1, 0.0);
            v[0] = 1.0;
            for (int j = 1; j <= degree; j++) {
                double saved = 0.0;
                for (int r = 0; r < j; r++) {
                    const double right = t[span + r + 1], left = t[span + 1 - j + r];
                    const double part = v[r] / (right - left);
                    v[r] = saved + (right - x) * part;
                    saved = (x - left) * part;
                }
                v[j] = saved;
            }
            for (int j = 0; j <= degree; j++) out((int)row + 1, span - degree + j + 1) = v[j];
        }
        return out;
    }

    NCollection_Array1<double> knot_array() const {
        NCollection_Array1<double> a(1, (int)knots.size());
        for (size_t i = 0; i < knots.size(); i++) a.SetValue((int)i + 1, knots[i]);
        return a;
    }
    NCollection_Array1<int> times_array() const {
        NCollection_Array1<int> a(1, (int)times.size());
        for (size_t i = 0; i < times.size(); i++) a.SetValue((int)i + 1, times[i]);
        return a;
    }
};

// Change each column of x from the values at the places to the control points.
static void solve(const math_Matrix &values, math_Matrix &x) {
    const math_Gauss g(values);
    if (!g.IsDone()) throw std::runtime_error("the splines have no solution");
    math_Vector column(1, x.RowNumber());
    for (int j = 1; j <= x.ColNumber(); j++) {
        for (int i = 1; i <= x.RowNumber(); i++) column(i) = x(i, j);
        g.Solve(column);
        for (int i = 1; i <= x.RowNumber(); i++) x(i, j) = column(i);
    }
}

struct FacePlan {
    TopoDS_Face face;
    occ::handle<Geom_BSplineSurface> surface;
    Space u, v, new_u, new_v;
    std::vector<double> weights;    // of the old surface, at each place
    std::vector<gp_Pnt2d> checks;
};

struct EdgePlan {
    TopoDS_Edge edge;
    occ::handle<Geom_BSplineCurve> curve;
    Space t, new_t;
    std::vector<double> weights;
};

struct Plan {
    std::vector<FacePlan> faces;
    std::vector<EdgePlan> edges;
    Shapes vertices;
    std::vector<gp_Pnt> points;    // of each face: its places and its checks. Then of each edge, and then the vertices.
};

static FacePlan face_plan(const TopoDS_Face &f, int d) {
    TopLoc_Location moved;
    const occ::handle<Geom_BSplineSurface> old = occ::down_cast<Geom_BSplineSurface>(BRep_Tool::Surface(f, moved));
    if (old.IsNull() || !moved.IsIdentity()) throw std::runtime_error("a face has no spline surface");
    const occ::handle<Geom_BSplineSurface> s = occ::down_cast<Geom_BSplineSurface>(old->Copy());
    double u0 = s->UKnot(s->FirstUKnotIndex()), u1 = s->UKnot(s->LastUKnotIndex());
    double v0 = s->VKnot(s->FirstVKnotIndex()), v1 = s->VKnot(s->LastVKnotIndex());
    double a, b, c, e;
    BRepTools::UVBounds(f, a, b, c, e);
    // the curves of the face can go over the end of a period
    if (s->IsUPeriodic()) { u0 = a; u1 = std::min(b, a + s->UPeriod()); }
    if (s->IsVPeriodic()) { v0 = c; v1 = std::min(e, c + s->VPeriod()); }
    s->Segment(u0, u1, v0, v1);
    if (s->IsUPeriodic()) s->SetUNotPeriodic();
    if (s->IsVPeriodic()) s->SetVNotPeriodic();
    FacePlan p{f, s, {s->UDegree(), {}, {}}, {s->VDegree(), {}, {}}, {}, {}, {}, {}};
    for (int i = 1; i <= s->NbUKnots(); i++) { p.u.knots.push_back(s->UKnot(i)); p.u.times.push_back(s->UMultiplicity(i)); }
    for (int i = 1; i <= s->NbVKnots(); i++) { p.v.knots.push_back(s->VKnot(i)); p.v.times.push_back(s->VMultiplicity(i)); }
    p.new_u = p.u.raised(d);
    p.new_v = p.v.raised(d);
    const math_Matrix bu = p.u.values(p.new_u.places()), bv = p.v.values(p.new_v.places());
    math_Matrix w(1, s->NbUPoles(), 1, s->NbVPoles());
    for (int i = 1; i <= s->NbUPoles(); i++)
        for (int j = 1; j <= s->NbVPoles(); j++) w(i, j) = s->Weight(i, j);
    const math_Matrix at = bu * w * bv.Transposed();
    for (int i = 1; i <= at.RowNumber(); i++)
        for (int j = 1; j <= at.ColNumber(); j++) p.weights.push_back(at(i, j));
    std::mt19937 random(1);    // the two steps must get the same places
    const auto part = [&] { return (double)random() / (double)std::mt19937::max(); };
    for (int i = 0; i < CHECKS; i++) {
        const double x = part(), y = part();
        p.checks.push_back(gp_Pnt2d(u0 + (u1 - u0) * x, v0 + (v1 - v0) * y));
    }
    return p;
}

static EdgePlan edge_plan(const TopoDS_Edge &e, int d) {
    double a, b;
    const occ::handle<Geom_Curve> old = BRep_Tool::Curve(e, a, b);
    if (old.IsNull()) throw std::runtime_error("an edge has no curve");
    const occ::handle<Geom_BSplineCurve> c =
        occ::down_cast<Geom_BSplineCurve>(GeomConvert::CurveToBSplineCurve(new Geom_TrimmedCurve(old, a, b))->Copy());
    if (c->IsPeriodic()) c->SetNotPeriodic();
    c->Segment(a, b);
    EdgePlan p{e, c, {c->Degree(), {}, {}}, {}, {}};
    for (int i = 1; i <= c->NbKnots(); i++) { p.t.knots.push_back(c->Knot(i)); p.t.times.push_back(c->Multiplicity(i)); }
    p.new_t = p.t.raised(d);
    const math_Matrix values = p.t.values(p.new_t.places());
    for (int i = 1; i <= values.RowNumber(); i++) {
        double w = 0;
        for (int j = 1; j <= values.ColNumber(); j++) w += values(i, j) * c->Weight(j);
        p.weights.push_back(w);
    }
    return p;
}

static Plan plan_of(const TopoDS_Shape &work, int d) {
    Plan p;
    ShapeMap faces, edges, vertices;
    TopExp::MapShapes(work, TopAbs_FACE, faces);
    TopExp::MapShapes(work, TopAbs_EDGE, edges);
    TopExp::MapShapes(work, TopAbs_VERTEX, vertices);
    for (int i = 1; i <= faces.Extent(); i++) {
        p.faces.push_back(face_plan(TopoDS::Face(faces(i)), d));
        const FacePlan &f = p.faces.back();
        for (const double u : f.new_u.places())
            for (const double v : f.new_v.places()) p.points.push_back(f.surface->Value(u, v));
        for (const gp_Pnt2d &q : f.checks) p.points.push_back(f.surface->Value(q.X(), q.Y()));
    }
    for (int i = 1; i <= edges.Extent(); i++) {
        const TopoDS_Edge e = TopoDS::Edge(edges(i));
        if (BRep_Tool::Degenerated(e)) continue;
        p.edges.push_back(edge_plan(e, d));
        for (const double t : p.edges.back().new_t.places()) p.points.push_back(p.edges.back().curve->Value(t));
    }
    for (int i = 1; i <= vertices.Extent(); i++) {
        p.vertices.push_back(vertices(i));
        p.points.push_back(BRep_Tool::Pnt(TopoDS::Vertex(vertices(i))));
    }
    return p;
}

// Read the points after they moved, one after the other.
struct Reader {
    const double *at;
    gp_XYZ next() {
        const gp_XYZ p(at[0], at[1], at[2]);
        at += 3;
        return p;
    }
};

// Put a point with its weight in the four rows or columns of `x`.
static void put_point(math_Matrix &x, int row, int column, const gp_XYZ &p, double w) {
    x(row, column) = p.X() * w;
    x(row, column + 1) = p.Y() * w;
    x(row, column + 2) = p.Z() * w;
    x(row, column + 3) = w;
}

static occ::handle<Geom_BSplineSurface> new_surface(const FacePlan &f, int d, const gp_Pnt *before, Reader &moved) {
    const int nu = f.new_u.size(), nv = f.new_v.size();
    math_Matrix x(1, nu, 1, 4 * nv);
    for (int i = 0; i < nu; i++)
        for (int j = 0; j < nv; j++) put_point(x, i + 1, 4 * j + 1, moved.next(), std::pow(f.weights[i * nv + j], d));
    solve(f.new_u.values(f.new_u.places()), x);
    math_Matrix y(1, nv, 1, 4 * nu);
    for (int i = 0; i < nu; i++)
        for (int j = 0; j < nv; j++)
            for (int k = 1; k <= 4; k++) y(j + 1, 4 * i + k) = x(i + 1, 4 * j + k);
    solve(f.new_v.values(f.new_v.places()), y);
    NCollection_Array2<gp_Pnt> poles(1, nu, 1, nv);
    NCollection_Array2<double> weights(1, nu, 1, nv);
    for (int i = 1; i <= nu; i++)
        for (int j = 1; j <= nv; j++) {
            const int k = 4 * (i - 1);
            const double w = y(j, k + 4);
            poles.SetValue(i, j, gp_Pnt(y(j, k + 1) / w, y(j, k + 2) / w, y(j, k + 3) / w));
            weights.SetValue(i, j, w);
        }
    const occ::handle<Geom_BSplineSurface> s =
        new Geom_BSplineSurface(poles, weights, f.new_u.knot_array(), f.new_v.knot_array(), f.new_u.times_array(),
                                f.new_v.times_array(), f.new_u.degree, f.new_v.degree);
    for (int i = 0; i < CHECKS; i++) {
        const double size = 1.0 + before[nu * nv + i].XYZ().Modulus();
        if (gp_Pnt(moved.next()).Distance(s->Value(f.checks[i].X(), f.checks[i].Y())) > 1e-7 * size)
            throw std::runtime_error("the map is not a polynomial of this degree");
    }
    return s;
}

static occ::handle<Geom_BSplineCurve> new_curve(const EdgePlan &e, int d, Reader &moved) {
    const int n = e.new_t.size();
    math_Matrix x(1, n, 1, 4);
    for (int i = 0; i < n; i++) put_point(x, i + 1, 1, moved.next(), std::pow(e.weights[i], d));
    solve(e.new_t.values(e.new_t.places()), x);
    NCollection_Array1<gp_Pnt> poles(1, n);
    NCollection_Array1<double> weights(1, n);
    for (int i = 1; i <= n; i++) {
        poles.SetValue(i, gp_Pnt(x(i, 1) / x(i, 4), x(i, 2) / x(i, 4), x(i, 3) / x(i, 4)));
        weights.SetValue(i, x(i, 4));
    }
    return new Geom_BSplineCurve(poles, weights, e.new_t.knot_array(), e.new_t.times_array(), e.new_t.degree);
}

// The new surface of the face, and the same 2D curves on it, because the parameters of the surface do not change.
static void change_face(const BRep_Builder &build, const TopoDS_Face &f, const occ::handle<Geom_BSplineSurface> &s) {
    struct OnFace { TopoDS_Edge edge; occ::handle<Geom2d_Curve> one, two; };
    std::vector<OnFace> curves;
    ShapeMap edges;
    TopExp::MapShapes(f, TopAbs_EDGE, edges);
    double a, b;
    for (int i = 1; i <= edges.Extent(); i++) {
        const TopoDS_Edge e = TopoDS::Edge(edges(i));
        OnFace c{e, BRep_Tool::CurveOnSurface(e, f, a, b), {}};
        if (BRep_Tool::IsClosed(e, f)) {    // a seam has a curve for each side
            c.one = BRep_Tool::CurveOnSurface(TopoDS::Edge(e.Oriented(TopAbs_FORWARD)), f, a, b);
            c.two = BRep_Tool::CurveOnSurface(TopoDS::Edge(e.Oriented(TopAbs_REVERSED)), f, a, b);
        }
        curves.push_back(c);
    }
    build.UpdateFace(f, s, TopLoc_Location(), TOLERANCE);
    for (const OnFace &c : curves) {
        if (c.two.IsNull()) build.UpdateEdge(c.edge, c.one, s, TopLoc_Location(), TOLERANCE);
        else build.UpdateEdge(c.edge, c.one, c.two, s, TopLoc_Location(), TOLERANCE);
    }
}

// The solid if it is valid, or a new solid from its one shell, which corrects the direction of the shell.
static TopoDS_Shape good_solid(const TopoDS_Shape &s) {
    if (is_valid(s)) return s;
    const Shapes shells = explore(s, TopAbs_SHELL);
    if (shells.size() != 1) throw std::runtime_error("a solid with a space in it is not valid after the warp");
    const TopoDS_Shape fixed = ShapeFix_Solid().SolidFromShell(TopoDS::Shell(shells[0]));
    if (!is_valid(fixed)) throw std::runtime_error("the result is not a valid solid");
    return fixed;
}

extern "C" {
// A copy of the solid that has only spline surfaces, and no face that joins itself. It is the work of the two next functions.
int32_t bc_warp_work(void *p, uint32_t a, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        ShapeUpgrade_ShapeDivideClosed divide(at(c, a));
        divide.SetNbSplitPoints(1);
        divide.Perform();
        const TopoDS_Shape splines = BRepBuilderAPI_NurbsConvert(divide.Result(), true).Shape();
        return put(c, BRepBuilderAPI_Copy(splines, true, false).Shape(), out);
    });
}

// The points that must move: x, y, z for bc_take_arrays.
int32_t bc_warp_points(void *p, uint32_t work, int32_t degree) {
    return guard(p, [&](Ctx *c) {
        c->points.clear();
        c->index.clear();
        for (const gp_Pnt &q : plan_of(at(c, work), degree).points) c->points.insert(c->points.end(), {q.X(), q.Y(), q.Z()});
        return OK;
    });
}

// The new solid from the n numbers of the points after they moved. This changes `work`.
int32_t bc_warp_poly(void *p, uint32_t work, int32_t degree, const double *moved, size_t n, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        const TopoDS_Shape shape = at(c, work);
        const Plan plan = plan_of(shape, degree);
        if (n != 3 * plan.points.size()) throw std::runtime_error("wrong number of points");
        for (size_t i = 0; i < n; i++)
            if (!std::isfinite(moved[i])) throw std::runtime_error("a point is not finite");
        const BRep_Builder build;
        Reader next{moved};
        std::vector<occ::handle<Geom_BSplineSurface>> surfaces;
        for (const FacePlan &f : plan.faces) surfaces.push_back(new_surface(f, degree, plan.points.data() + (next.at - moved) / 3, next));
        for (size_t i = 0; i < surfaces.size(); i++) change_face(build, plan.faces[i].face, surfaces[i]);
        for (const EdgePlan &e : plan.edges) build.UpdateEdge(e.edge, new_curve(e, degree, next), TOLERANCE);
        for (const TopoDS_Shape &v : plan.vertices) build.UpdateVertex(TopoDS::Vertex(v), gp_Pnt(next.next()), TOLERANCE);
        Shapes solids;
        for (const TopoDS_Shape &s : explore(shape, TopAbs_SOLID)) solids.push_back(good_solid(s));
        if (solids.empty()) throw std::runtime_error("the result has no solid");
        const TopoDS_Shape s = join(solids);
        if (ShapeAnalysis_ShapeTolerance().Tolerance(s, 1) > 1e-4) throw std::runtime_error("the edges are not on the surfaces");
        return put(c, volume(s) < 0 ? s.Reversed() : s, out);
    });
}
}
