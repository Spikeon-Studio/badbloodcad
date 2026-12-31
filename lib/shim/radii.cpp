// Fillets with a radius that changes along the edge.
#include "child.hpp"

#include <BRepAdaptor_Curve.hxx>
#include <BRepFilletAPI_MakeFillet.hxx>
#include <BRepTools_WireExplorer.hxx>
#include <GCPnts_AbscissaPoint.hxx>
#include <NCollection_Array1.hxx>
#include <gp_Pnt2d.hxx>

#include <algorithm>
#include <cmath>

extern "C" {
// Points along wire i of a face, not more than `step` apart, in the direction of the wire. Each point has 8 numbers for
// bc_take_arrays: x, y, the direction (2), the length of the wire before the point, and for an arc the center (2) and the
// radius (0 for a line). The last point is the start again, and it has the full length.
int32_t bc_wire_samples(void *p, uint32_t face, uint64_t i, double step) {
    return guard(p, [&](Ctx *c) {
        c->points.clear();
        c->index.clear();
        double before = 0;
        for (BRepTools_WireExplorer x(TopoDS::Wire(wires_of(at(c, face)).at(i))); x.More(); x.Next()) {
            const BRepAdaptor_Curve e(x.Current());
            const bool back = x.Current().Orientation() == TopAbs_REVERSED;
            const double u0 = back ? e.LastParameter() : e.FirstParameter(), way = back ? -1 : 1;
            const double length = GCPnts_AbscissaPoint::Length(e);
            const int n = std::max(1, (int)std::ceil(length / step));
            const bool arc = e.GetType() == GeomAbs_Circle;
            const gp_Pnt center = arc ? e.Circle().Location() : gp_Pnt();
            for (int k = 0; k < n; k++) {
                const double s = length * k / n;
                gp_Pnt q;
                gp_Vec d;
                e.D1(k ? GCPnts_AbscissaPoint(e, way * s, u0).Parameter() : u0, q, d);
                d.Normalize();
                c->points.insert(c->points.end(), {q.X(), q.Y(), way * d.X(), way * d.Y(), before + s, center.X(), center.Y(),
                                                   arc ? e.Circle().Radius() : 0.0});
            }
            before += length;
        }
        c->points.insert(c->points.end(), c->points.begin(), c->points.begin() + 8);
        c->points[c->points.size() - 4] = before;
        return OK;
    });
}

// n points of an edge, with equal steps of its parameter: x, y, z for bc_take_arrays.
int32_t bc_edge_steps(void *p, uint32_t edge, uint64_t n) {
    return guard(p, [&](Ctx *c) {
        const BRepAdaptor_Curve e(TopoDS::Edge(at(c, edge)));
        c->points.clear();
        c->index.clear();
        for (uint64_t i = 0; i < n; i++) {
            const gp_Pnt q = e.Value(e.FirstParameter() + (e.LastParameter() - e.FirstParameter()) * i / (n - 1));
            c->points.insert(c->points.end(), {q.X(), q.Y(), q.Z()});
        }
        return OK;
    });
}

// `radii` has `each` numbers for each of the n edges: the radius at equal steps of the parameter. EMPTY: OCCT did not finish.
int32_t bc_fillet_radii(void *p, uint32_t a, const uint32_t *ids, size_t n, const double *radii, uint64_t each, double seconds, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        const TopoDS_Shape s = in_child(seconds, [&] {
            BRepFilletAPI_MakeFillet op(at(c, a));
            for (size_t i = 0; i < n; i++) op.Add(TopoDS::Edge(at(c, ids[i])));
            for (size_t i = 0; i < n; i++) {
                const TopoDS_Edge e = TopoDS::Edge(at(c, ids[i]));
                NCollection_Array1<gp_Pnt2d> v(1, (int)each);
                for (uint64_t k = 0; k < each; k++) v.SetValue((int)k + 1, gp_Pnt2d((double)k / (each - 1), radii[i * each + k]));
                const int contour = op.Contour(e);
                for (int j = 1; j <= op.NbEdges(contour); j++)
                    if (op.Edge(contour, j).IsSame(e)) op.SetRadius(v, contour, j);
            }
            op.Build();
            return op.IsDone() ? op.Shape() : TopoDS_Shape();
        });
        return s.IsNull() ? (int32_t)EMPTY : put(c, s, out);
    });
}
}
