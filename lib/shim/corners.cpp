// Give the wires of a loft the same count of edges.
//
// An inset of an outline can lose an edge: an arc becomes a corner. In the wire with the corner, the corner gets the same
// count of very small edges, so that OCCT finds an edge for each edge.
#include "loft.hpp"

#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeVertex.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepExtrema_DistShapeShape.hxx>
#include <BRepTools_WireExplorer.hxx>
#include <BRep_Tool.hxx>
#include <GCPnts_AbscissaPoint.hxx>
#include <GeomAdaptor_Curve.hxx>
#include <Geom_Curve.hxx>

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

static const double SMALL = 1e-5;    // mm: the length that a corner takes from each of its two edges

// An edge of a wire: a curve, and its two ends in the direction of the wire.
struct Part {
    occ::handle<Geom_Curve> curve;
    double from, to;
    gp_Pnt start() const { return curve->Value(from); }
    gp_Pnt end() const { return curve->Value(to); }
    double length() const { return GCPnts_AbscissaPoint::Length(GeomAdaptor_Curve(curve), std::min(from, to), std::max(from, to)); }
    double at_length(double u, double length) const { return GCPnts_AbscissaPoint(GeomAdaptor_Curve(curve), length, u).Parameter(); }
    TopoDS_Edge edge() const {
        const TopoDS_Edge e = BRepBuilderAPI_MakeEdge(curve, std::min(from, to), std::max(from, to)).Edge();
        return from > to ? TopoDS::Edge(e.Reversed()) : e;
    }
};

static std::vector<Part> parts_of(const TopoDS_Wire &w) {
    std::vector<Part> r;
    for (BRepTools_WireExplorer x(w); x.More(); x.Next()) {
        double a, b;
        const occ::handle<Geom_Curve> curve = BRep_Tool::Curve(x.Current(), a, b);
        if (x.Current().Orientation() == TopAbs_REVERSED) std::swap(a, b);
        r.push_back({curve, a, b});
    }
    return r;
}

static gp_XYZ between(const gp_Pnt &a, const gp_Pnt &b, double t) { return a.XYZ() * (1 - t) + b.XYZ() * t; }

// The wire `few`, with small edges at each corner where two points of `many`, one after the other, are nearest to it.
static TopoDS_Wire grown(const TopoDS_Wire &few, const TopoDS_Wire &many) {
    std::vector<Part> parts = parts_of(few);
    const std::vector<Part> other = parts_of(many);
    const size_t n = parts.size(), m = other.size();
    if (!n || !m) throw std::runtime_error("an outline of the loft has no edges");
    std::vector<gp_Pnt> corners;
    for (auto &x : parts) corners.push_back(x.start());
    std::vector<int> near;    // the corner of `few` that is nearest to each corner of `many`, or -1 for a point on an edge
    for (auto &x : other) {
        BRepExtrema_DistShapeShape d(BRepBuilderAPI_MakeVertex(x.start()).Vertex(), few);
        if (!d.IsDone() || !d.NbSolution()) throw std::runtime_error("OCCT finds no distance between two outlines");
        const gp_Pnt q = d.PointOnShape2(1);
        size_t best = 0;
        for (size_t k = 1; k < n; k++) if (q.Distance(corners[k]) < q.Distance(corners[best])) best = k;
        near.push_back(q.Distance(corners[best]) < 1e-6 * (1 + d.Value()) + 1e-7 ? (int)best : -1);
    }
    std::map<size_t, int> extra;    // the count of the small edges at a corner
    // a circle has one edge, which starts and ends at the same corner, but it does not end in that corner
    for (size_t i = 0; i < m && m > 1; i++)
        if (near[i] >= 0 && near[i] == near[(i + 1) % m]) extra[(size_t)near[i]]++;
    if (extra.empty()) return few;
    for (size_t i = 0; i < n; i++) {
        Part &x = parts[i];
        const double direction = x.to > x.from ? 1 : -1, small = direction * std::min(SMALL, 0.25 * x.length());
        const double from = x.from, to = x.to;
        if (extra.count(i)) x.from = x.at_length(from, small);
        if (extra.count((i + 1) % n)) x.to = x.at_length(to, -small);
    }
    BRepBuilderAPI_MakeWire w;
    for (size_t i = 0; i < n; i++) {
        const size_t k = (i + 1) % n;
        w.Add(parts[i].edge());
        if (!extra.count(k)) continue;
        // small lines around the corner, from the end of this edge to the start of the next one
        const gp_Pnt a = parts[i].end(), b = parts[k].start();
        gp_Pnt last = a;
        for (int j = 1; j <= extra[k]; j++) {
            const gp_Pnt q = j == extra[k] ? b : gp_Pnt((between(a, b, (double)j / extra[k]) + corners[k].XYZ()) * 0.5);
            w.Add(BRepBuilderAPI_MakeEdge(last, q).Edge());
            last = q;
        }
    }
    if (!w.IsDone()) throw std::runtime_error("the outlines of the loft do not match");
    return w.Wire();
}

static size_t count(const TopoDS_Wire &w) { return parts_of(w).size(); }

Wires same_edges(Wires w) {
    // forward and back, until no wire changes
    for (int round = 0; round < 6; round++) {
        std::vector<size_t> before, after;
        for (auto &x : w) before.push_back(count(x));
        const size_t n = w.size() - 1;
        for (size_t step = 0; step < 2 * n; step++) {
            const size_t i = step < n ? step : 2 * n - 1 - step;
            const TopoDS_Wire a = grown(w[i], w[i + 1]), b = grown(w[i + 1], w[i]);
            if (count(a) != count(b)) throw std::runtime_error("the outlines of the loft do not match");
            w[i] = a;
            w[i + 1] = b;
        }
        for (auto &x : w) after.push_back(count(x));
        if (after == before) break;
    }
    std::set<size_t> counts;
    for (auto &x : w) counts.insert(count(x));
    if (counts.size() != 1) throw std::runtime_error("the outlines of the loft do not get the same count of edges");
    return w;
}
