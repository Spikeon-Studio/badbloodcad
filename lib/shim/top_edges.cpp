// The edges at the top of a prism.
#include "ctx.hpp"

#include <BRepAdaptor_Curve.hxx>
#include <BRepBuilderAPI_MakeVertex.hxx>
#include <BRepExtrema_DistShapeShape.hxx>
#include <TopExp.hxx>
#include <TopTools_ShapeMapHasher.hxx>
#include <NCollection_IndexedMap.hxx>

extern "C" {
// Put the edges with their middle at the height z in the table: first, first + 1, ... If `walls` is not the number of the
// prism, use only the edges with their middle above the outline of the flat shape `walls`.
int32_t bc_top_edges(void *p, uint32_t a, double z, uint32_t walls, uint32_t *first, uint64_t *count) {
    return guard(p, [&](Ctx *c) {
        TopoDS_Shape outline;
        if (walls != a) outline = join(explore(at(c, walls), TopAbs_EDGE));
        NCollection_IndexedMap<TopoDS_Shape, TopTools_ShapeMapHasher> all;
        TopExp::MapShapes(at(c, a), TopAbs_EDGE, all);
        Shapes found;
        for (int i = 1; i <= all.Extent(); i++) {
            const BRepAdaptor_Curve e(TopoDS::Edge(all.FindKey(i)));
            const gp_Pnt q = e.Value((e.FirstParameter() + e.LastParameter()) / 2);
            if (std::abs(q.Z() - z) >= 1e-7) continue;
            if (!outline.IsNull()) {
                BRepExtrema_DistShapeShape d(BRepBuilderAPI_MakeVertex(gp_Pnt(q.X(), q.Y(), 0)).Vertex(), outline);
                if (!d.IsDone() || d.Value() > 1e-4) continue;
            }
            found.push_back(all.FindKey(i));
        }
        *first = (uint32_t)c->table.size();
        *count = found.size();
        c->table.insert(c->table.end(), found.begin(), found.end());
        return OK;
    });
}
}
