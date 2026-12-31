// The parts of the space that the upper half of a ball fills when its center moves on a flat face.
#include "ctx.hpp"

#include <BRepAdaptor_Curve.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepPrimAPI_MakePrism.hxx>
#include <BRepPrimAPI_MakeRevol.hxx>
#include <BRepPrimAPI_MakeSphere.hxx>
#include <BRepTools_WireExplorer.hxx>
#include <GCPnts_AbscissaPoint.hxx>
#include <GC_MakeArcOfCircle.hxx>

#include <cmath>

static const gp_Vec UP(0, 0, 1);

// One edge of a wire, in the direction of the wire.
struct Side {
    gp_Pnt a, b, center;
    gp_Vec from, to;    // the direction at a and at b
    double angle;       // of an arc, counterclockwise from the top
    double length;
    bool arc, line;
};

static Side side_of(const TopoDS_Edge &e) {
    const BRepAdaptor_Curve c(e);
    const double u0 = c.FirstParameter(), u1 = c.LastParameter();
    Side s;
    c.D1(u0, s.a, s.from);
    c.D1(u1, s.b, s.to);
    if (e.Orientation() == TopAbs_REVERSED) {
        std::swap(s.a, s.b);
        std::swap(s.from, s.to);
        s.from.Reverse();
        s.to.Reverse();
    }
    s.from.Normalize();
    s.to.Normalize();
    s.length = GCPnts_AbscissaPoint::Length(c);
    s.arc = c.GetType() == GeomAbs_Circle;
    s.line = c.GetType() == GeomAbs_Line;
    if (s.arc) {
        s.center = c.Circle().Location();
        s.angle = gp_Vec(s.center, s.a).Crossed(s.from).Z() > 0 ? std::abs(u1 - u0) : -std::abs(u1 - u0);
    }
    return s;
}

static TopoDS_Face arc_face(const gp_Pnt &a, const gp_Pnt &middle, const gp_Pnt &b, const std::vector<gp_Pnt> &corners) {
    BRepBuilderAPI_MakeWire w(BRepBuilderAPI_MakeEdge(GC_MakeArcOfCircle(a, middle, b).Value()).Edge());
    gp_Pnt last = b;
    for (const gp_Pnt &q : corners) {
        w.Add(BRepBuilderAPI_MakeEdge(last, q).Edge());
        last = q;
    }
    w.Add(BRepBuilderAPI_MakeEdge(last, a).Edge());
    return BRepBuilderAPI_MakeFace(w.Wire(), true).Face();
}

// The half disk around c that is square to the horizontal direction n, above c.
static TopoDS_Face half_disk(const gp_Pnt &c, const gp_Vec &n, double r) {
    const gp_Vec u(-n.Y(), n.X(), 0);
    return arc_face(c.Translated(u * r), c.Translated(UP * r), c.Translated(u * -r), {});
}

// The half disk around c in the plane of the vertical axis, but only on the side of c, so that a turn does not cross the axis.
static TopoDS_Face turn_disk(const gp_Pnt &c, const gp_Pnt &axis, double r) {
    gp_Vec d(axis, c);
    d.SetZ(0);
    const double rho = d.Magnitude();
    d.Normalize();
    if (rho > r * (1 + 1e-6)) return half_disk(c, gp_Vec(-d.Y(), d.X(), 0), r);
    const gp_Pnt near = c.Translated(d * -rho), far = c.Translated(d * r);
    // the disk touches the axis at one point
    if (rho >= r * (1 - 1e-6)) return arc_face(far, c.Translated(UP * r), near, {});
    const double half = std::acos(-rho / r) / 2;
    const gp_Pnt top = near.Translated(UP * std::sqrt(r * r - rho * rho));
    return arc_face(far, c.Translated((d * std::cos(half) + UP * std::sin(half)) * r), top, {near});
}

extern "C" {
// The parts have the numbers first, first + 1, ...: a prism of each face, a half tube along each edge, and a half ball at
// each corner. EMPTY: an edge is not a line and not an arc.
int32_t bc_ball_sweep(void *p, uint32_t a, double r, uint32_t *first, uint64_t *count) {
    return guard(p, [&](Ctx *c) -> int32_t {
        Shapes parts;
        for (auto &f : explore(at(c, a), TopAbs_FACE)) {
            parts.push_back(BRepPrimAPI_MakePrism(f, UP * r).Shape());
            for (auto &w : explore(f, TopAbs_WIRE)) {
                std::vector<Side> sides;
                for (BRepTools_WireExplorer x(TopoDS::Wire(w)); x.More(); x.Next()) sides.push_back(side_of(x.Current()));
                for (size_t i = 0; i < sides.size(); i++) {
                    const Side &s = sides[i], &before = sides[(i + sides.size() - 1) % sides.size()];
                    if (s.length < 1e-4) continue;    // no tube on an edge with no length
                    if (s.arc) {
                        const TopoDS_Face disk = turn_disk(s.a, s.center, r);
                        parts.push_back(BRepPrimAPI_MakeRevol(disk, gp_Ax1(s.center, gp_Dir(0, 0, 1)), s.angle).Shape());
                    } else if (s.line) {
                        parts.push_back(BRepPrimAPI_MakePrism(half_disk(s.a, s.from, r), gp_Vec(s.a, s.b)).Shape());
                    } else {
                        return EMPTY;
                    }
                    if (before.to.Angle(s.from) > 1e-3 * M_PI / 180)
                        parts.push_back(BRepPrimAPI_MakeSphere(gp_Ax2(s.a, gp_Dir(0, 0, 1)), r, 0.0, M_PI / 2).Shape());
                }
            }
        }
        *first = (uint32_t)c->table.size();
        *count = parts.size();
        c->table.insert(c->table.end(), parts.begin(), parts.end());
        return OK;
    });
}
}
