// Meshes and polygons. Read the result with bc_sizes and bc_take_arrays.
#include "ctx.hpp"

#include <BRepAdaptor_Curve.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <BRepTools.hxx>
#include <BRepTools_WireExplorer.hxx>
#include <BRep_Tool.hxx>
#include <GCPnts_QuasiUniformDeflection.hxx>
#include <NCollection_IndexedMap.hxx>
#include <Poly_PolygonOnTriangulation.hxx>
#include <Poly_Triangulation.hxx>
#include <TopExp.hxx>
#include <TopTools_ShapeMapHasher.hxx>
#include <cmath>
#include <tuple>

extern "C" {
// The triangles of the shape. Two faces share the nodes of their common edge: the key of a node on an edge is the edge
// and the parameter, and the key of an end node is the vertex. A key from the position can not join them, because the
// two faces can put the same node at two points that are as far apart as the tolerance of the edge.
int32_t bc_mesh(void *p, uint32_t a) {
    return guard(p, [&](Ctx *c) {
        const TopoDS_Shape &s = at(c, a);
        BRepTools::Clean(s);    // a face from an input of a boolean keeps old triangles that do not agree with its neighbors
        BRepMesh_IncrementalMesh(s, c->linear, false, c->angular, true);
        c->points.clear();
        c->index.clear();
        NCollection_IndexedMap<TopoDS_Shape, TopTools_ShapeMapHasher> shapes;
        std::map<std::tuple<int, int, int64_t>, uint64_t> ids;    // (shape, what the last number is, number)
        auto node = [&](std::tuple<int, int, int64_t> key, const gp_Pnt &q) {
            auto r = ids.emplace(key, c->points.size() / 3);
            if (r.second) c->points.insert(c->points.end(), {q.X(), q.Y(), q.Z()});
            return r.first->second;
        };
        int fi = 0;
        for (auto &shape : explore(s, TopAbs_FACE)) {
            fi++;
            TopLoc_Location loc;
            const TopoDS_Face f = TopoDS::Face(shape);
            occ::handle<Poly_Triangulation> tri = BRep_Tool::Triangulation(f, loc);
            if (tri.IsNull()) continue;
            const gp_Trsf t = loc.Transformation();
            std::vector<int64_t> local(tri->NbNodes() + 1, -1);
            for (auto &es : explore(f, TopAbs_EDGE)) {
                const TopoDS_Edge e = TopoDS::Edge(es);
                if (BRep_Tool::Degenerated(e)) continue;
                occ::handle<Poly_PolygonOnTriangulation> poly = BRep_Tool::PolygonOnTriangulation(e, tri, loc);
                if (poly.IsNull()) continue;
                const TopoDS_Vertex v1 = TopExp::FirstVertex(e), v2 = TopExp::LastVertex(e);
                const gp_Pnt p1 = BRep_Tool::Pnt(v1), p2 = BRep_Tool::Pnt(v2);
                const int n = poly->NbNodes(), ek = shapes.Add(e);
                for (int k = 1; k <= n; k++) {
                    const int i = poly->Node(k);
                    const gp_Pnt q = tri->Node(i).Transformed(t);
                    if (k == 1 || k == n)
                        local[i] = node({shapes.Add(q.Distance(p1) <= q.Distance(p2) ? v1 : v2), 0, 0}, q);
                    else if (poly->HasParameters())
                        local[i] = node({ek, 1, std::llround(poly->Parameter(k) * 1e10)}, q);
                    else
                        local[i] = node({ek, 2, k}, q);
                }
            }
            for (int i = 1; i <= tri->NbNodes(); i++)
                if (local[i] < 0) local[i] = node({-fi, 3, i}, tri->Node(i).Transformed(t));
            const bool reversed = f.Orientation() == TopAbs_REVERSED;
            for (int j = 1; j <= tri->NbTriangles(); j++) {
                int v[3];
                tri->Triangle(j).Get(v[0], v[1], v[2]);
                if (reversed) std::swap(v[0], v[2]);
                for (int k : v) c->index.push_back((uint64_t)local[k]);
            }
        }
        return OK;
    });
}

// The loops of a 2D shape as lines. The index has two numbers for each loop: its face, and its count of points.
int32_t bc_loops(void *p, uint32_t a) {
    return guard(p, [&](Ctx *c) {
        c->points.clear();
        c->index.clear();
        uint64_t fi = 0;
        for (auto &f : explore(at(c, a), TopAbs_FACE)) {
            for (auto &w : explore(f, TopAbs_WIRE)) {
                const size_t start = c->points.size();
                for (BRepTools_WireExplorer x(TopoDS::Wire(w)); x.More(); x.Next()) {
                    BRepAdaptor_Curve curve(x.Current());
                    GCPnts_QuasiUniformDeflection d(curve, c->curve);
                    const int n = d.NbPoints();
                    const bool reversed = x.Current().Orientation() == TopAbs_REVERSED;
                    for (int i = 1; i < n; i++) {    // the last point is the first point of the next edge
                        const gp_Pnt q = d.Value(reversed ? n + 1 - i : i);
                        c->points.insert(c->points.end(), {q.X(), q.Y()});
                    }
                }
                const size_t n = (c->points.size() - start) / 2;
                if (n >= 3) c->index.insert(c->index.end(), {fi, n});
                else c->points.resize(start);
            }
            fi++;
        }
        return OK;
    });
}
}
