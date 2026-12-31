// The wires and the faces of the 2D shapes.
#include "ctx.hpp"

#include <BRepAdaptor_Curve.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakePolygon.hxx>
#include <BRepClass_FaceClassifier.hxx>
#include <BRepTools.hxx>

#include <cmath>

extern const gp_Pln XY(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1));

static bool same(const gp_Pnt &a, const gp_Pnt &b) { return std::abs(a.X() - b.X()) + std::abs(a.Y() - b.Y()) <= 1e-9; }

TopoDS_Wire polygon_wire(const double *p, uint64_t n, double z) {
    // two equal points, one after the other, would make an edge with no length
    std::vector<gp_Pnt> v;
    for (uint64_t i = 0; i < n; i++) {
        const gp_Pnt q(p[2 * i], p[2 * i + 1], z);
        if (v.empty() || !same(q, v.back())) v.push_back(q);
    }
    while (v.size() > 1 && same(v.front(), v.back())) v.pop_back();
    BRepBuilderAPI_MakePolygon m;
    for (auto &q : v) m.Add(q);
    m.Close();
    return m.Wire();
}

TopoDS_Face face_of(const TopoDS_Wire &w) {
    TopoDS_Face f = BRepBuilderAPI_MakeFace(XY, w, true).Face();
    return area(f) < 0 ? BRepBuilderAPI_MakeFace(XY, TopoDS::Wire(w.Reversed()), true).Face() : f;
}

static bool holds(const TopoDS_Face &f, const TopoDS_Shape &wire) {
    BRepAdaptor_Curve c(TopoDS::Edge(explore(wire, TopAbs_EDGE).at(0)));
    BRepClass_FaceClassifier k(f, c.Value((c.FirstParameter() + c.LastParameter()) / 2), 1e-7);
    return k.State() == TopAbs_IN;
}

// The faces of closed wires, by the even-odd rule: a wire inside an odd count of other wires is a hole.
TopoDS_Shape wires_to_faces(const Shapes &wires) {
    struct Item { TopoDS_Shape wire; TopoDS_Face face; double area; int depth; };
    std::vector<Item> v;
    for (auto &w : wires) {
        try {
            TopoDS_Face f = face_of(TopoDS::Wire(w));
            double a = area(f);
            if (std::abs(a) > 1e-9) v.push_back({w, f, a, 0});
        } catch (const Standard_Failure &) {}    // a wire that makes no face has no area
    }
    for (auto &i : v)
        for (auto &j : v)
            if (&i != &j && j.area > i.area) i.depth += holds(j.face, i.wire);
    Shapes out;
    for (auto &i : v) {
        if (i.depth % 2) continue;
        BRepBuilderAPI_MakeFace m(i.face);
        for (auto &j : v)
            if (j.depth == i.depth + 1 && holds(i.face, j.wire))
                m.Add(TopoDS::Wire(explore(j.face, TopAbs_WIRE).at(0).Reversed()));
        out.push_back(m.Face());
    }
    return out.empty() ? TopoDS_Shape() : join(out);
}

// The wires of a face. The outline is the first.
Shapes wires_of(const TopoDS_Shape &face) {
    TopoDS_Wire outer = BRepTools::OuterWire(TopoDS::Face(face));
    Shapes r{outer};
    for (auto &w : explore(face, TopAbs_WIRE))
        if (!w.IsSame(outer)) r.push_back(w);
    return r;
}
