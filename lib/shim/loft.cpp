// A solid through closed wires.
#include "child.hpp"
#include "loft.hpp"

#include <BRepAdaptor_Curve.hxx>
#include <BRepBuilderAPI_GTransform.hxx>
#include <BRepBuilderAPI_MakeVertex.hxx>
#include <BRepOffsetAPI_ThruSections.hxx>
#include <gp_GTrsf.hxx>

TopoDS_Shape loft(Wires wires, bool ruled, Match match) {
    if (match == BY_CORNERS) wires = same_edges(std::move(wires));
    BRepOffsetAPI_ThruSections op(true, ruled);
    for (auto &w : wires) op.AddWire(w);
    op.CheckCompatibility(match != AS_THEY_ARE);
    op.Build();
    if (!op.IsDone()) throw std::runtime_error("OCCT can not make the loft");
    return op.Shape();
}

TopoDS_Wire outline_at(const TopoDS_Shape &shape, double z) {
    const Shapes faces = explore(shape, TopAbs_FACE);
    if (faces.size() != 1 || explore(faces[0], TopAbs_WIRE).size() != 1)
        throw std::runtime_error("each shape of a loft must be one outline with no holes");
    return TopoDS::Wire(translated(wires_of(faces[0])[0], 0, 0, z));
}

extern "C" {
// Through polygons: `sizes` has the count of the points of each of the n polygons.
int32_t bc_loft_polygons(void *p, const double *points, const uint64_t *sizes, size_t n, const double *heights, int32_t match, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        Wires wires;
        for (size_t i = 0; i < n; points += 2 * sizes[i++]) wires.push_back(polygon_wire(points, sizes[i], heights[i]));
        return put(c, loft(wires, true, (Match)match), out);
    });
}

// Through the outlines of 2D shapes, with their true curves. seconds: see child.hpp.
int32_t bc_loft_shapes(void *p, const uint32_t *ids, size_t n, const double *heights, int32_t ruled, int32_t match, double seconds,
                       uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        Wires wires;
        for (size_t i = 0; i < n; i++) wires.push_back(outline_at(at(c, ids[i]), heights[i]));
        return put(c, in_child(seconds, [&] { return loft(wires, ruled, (Match)match); }), out);
    });
}

// From wire i of a face at z = 0 to the same wire at the height h, with a different scale. Two scales of 0 give a point.
int32_t bc_taper_wire(void *p, uint32_t face, uint64_t i, double h, double sx, double sy, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        const TopoDS_Wire w = TopoDS::Wire(wires_of(at(c, face)).at(i));
        BRepOffsetAPI_ThruSections op(true, true);
        op.AddWire(w);
        if (sx == 0 && sy == 0) {
            op.AddVertex(BRepBuilderAPI_MakeVertex(gp_Pnt(0, 0, h)).Vertex());
        } else {
            gp_GTrsf g;
            g.SetValue(1, 1, sx);
            g.SetValue(2, 2, sy);
            g.SetTranslationPart(gp_XYZ(0, 0, h));
            op.AddWire(TopoDS::Wire(BRepBuilderAPI_GTransform(w, g, true).Shape()));
        }
        op.Build();
        if (!op.IsDone()) throw std::runtime_error("OCCT can not make the loft");
        return put(c, op.Shape(), out);
    });
}
}
