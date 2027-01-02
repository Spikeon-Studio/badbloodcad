// The faces of an exact solid, and their draft.
#include "ctx.hpp"

#include <BRepAdaptor_Surface.hxx>
#include <BRepOffsetAPI_DraftAngle.hxx>

enum { OTHER = 0, FLAT = 1, CYLINDER = 2 };

extern "C" {
// Put the faces of the shape in the table. They have the numbers first, first + 1, ...
int32_t bc_faces(void *p, uint32_t a, uint32_t *first, uint64_t *count) {
    return guard(p, [&](Ctx *c) {
        const Shapes found = explore(at(c, a), TopAbs_FACE);
        *first = (uint32_t)c->table.size();
        *count = found.size();
        c->table.insert(c->table.end(), found.begin(), found.end());
        return OK;
    });
}

// v gets 7 numbers: a point, a direction, and the radius. FLAT: the direction is square to the face, and it points away from
// the material. CYLINDER: the point and the direction are those of the axis. OTHER: v does not change.
int32_t bc_face_form(void *p, uint32_t f, int32_t *kind, double *v) {
    return guard(p, [&](Ctx *c) {
        const TopoDS_Face face = TopoDS::Face(at(c, f));
        const BRepAdaptor_Surface s(face);
        gp_Pnt q;
        gp_Dir d;
        double r = 0;
        *kind = OTHER;
        if (s.GetType() == GeomAbs_Plane) {
            const gp_Pln plane = s.Plane();
            *kind = FLAT;
            q = plane.Location();
            d = plane.Axis().Direction();
            if (plane.Direct() == (face.Orientation() == TopAbs_REVERSED)) d.Reverse();
        } else if (s.GetType() == GeomAbs_Cylinder) {
            const gp_Cylinder round = s.Cylinder();
            *kind = CYLINDER;
            q = round.Location();
            d = round.Axis().Direction();
            r = round.Radius();
        } else {
            return OK;
        }
        const double all[7] = {q.X(), q.Y(), q.Z(), d.X(), d.Y(), d.Z(), r};
        std::copy(all, all + 7, v);
        return OK;
    });
}

// Lean the faces. by: the direction of the pull, and a point and the normal of the plane where the faces do not move.
// EMPTY: OCCT did not finish.
int32_t bc_draft(void *p, uint32_t a, const uint32_t *ids, size_t n, double radians, const double *by, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        const gp_Dir pull(by[0], by[1], by[2]);
        const gp_Pln still(gp_Pnt(by[3], by[4], by[5]), gp_Dir(by[6], by[7], by[8]));
        BRepOffsetAPI_DraftAngle op(at(c, a));
        for (size_t i = 0; i < n; i++) {
            op.Add(TopoDS::Face(at(c, ids[i])), pull, radians, still);
            if (!op.AddDone()) return EMPTY;
        }
        op.Build();
        if (!op.IsDone()) return EMPTY;
        return put_with_tags(c, op, {a}, out, true);
    });
}
}
