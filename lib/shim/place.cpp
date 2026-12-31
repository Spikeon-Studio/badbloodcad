// Move, turn, and transform a shape.
#include "ctx.hpp"

#include <BRepBuilderAPI_GTransform.hxx>
#include <BRepBuilderAPI_Transform.hxx>
#include <ShapeFix_Shape.hxx>
#include <gp_Ax1.hxx>
#include <gp_GTrsf.hxx>
#include <gp_Mat.hxx>

#include <cmath>

static int32_t put_moved(Ctx *c, uint32_t a, const gp_Trsf &t, uint32_t *out) {
    BRepBuilderAPI_Transform op(at(c, a), t, true);
    return put_with_tags(c, op, {a}, out);
}

// The nearest matrix that only turns (or mirrors), if m is one to 0.0001. A general transform would make each face a
// B-spline surface, and a caller often has a rotation with rounded numbers.
static bool nearest_turn(gp_Mat &m) {
    const gp_Mat p = m.Multiplied(m.Transposed());
    for (int i = 1; i <= 3; i++)
        for (int k = 1; k <= 3; k++)
            if (std::abs(p(i, k) - (i == k)) > 1e-4) return false;
    for (int n = 0; n < 8; n++) m = (m + m.Inverted().Transposed()) * 0.5;    // the polar decomposition, by the method of Newton
    return true;
}

extern "C" {
int32_t bc_move(void *p, uint32_t a, double x, double y, double z, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        gp_Trsf t;
        t.SetTranslation(gp_Vec(x, y, z));
        return put_moved(c, a, t, out);
    });
}

// Rotate about the world axes: x first, then y, then z, in degrees.
int32_t bc_rotate(void *p, uint32_t a, double x, double y, double z, uint32_t *out) {
    return guard(p, [&](Ctx *c) {
        gp_Trsf t;
        const std::pair<double, gp_Dir> turns[] = {{x, gp_Dir(1, 0, 0)}, {y, gp_Dir(0, 1, 0)}, {z, gp_Dir(0, 0, 1)}};
        for (auto &k : turns) {
            if (k.first == 0) continue;
            gp_Trsf r;
            r.SetRotation(gp_Ax1(gp_Pnt(0, 0, 0), k.second), k.first * M_PI / 180);
            t = r * t;
        }
        return put_moved(c, a, t, out);
    });
}

// Apply a 3 x 4 matrix (12 numbers, by rows). A matrix that turns, mirrors, moves, and has one scale for all the axes
// keeps the type of each surface. All other matrices make B-spline surfaces. EMPTY: the result is not valid.
int32_t bc_transform(void *p, uint32_t a, const double *m, uint32_t *out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        const gp_Mat full(m[0], m[1], m[2], m[4], m[5], m[6], m[8], m[9], m[10]);
        const double scale = std::cbrt(std::abs(full.Determinant()));
        if (scale > 1e-12) {
            gp_Mat turn = full * (1 / scale);
            if (nearest_turn(turn)) {
                turn = turn * scale;
                gp_Trsf t;
                t.SetValues(turn(1, 1), turn(1, 2), turn(1, 3), m[3], turn(2, 1), turn(2, 2), turn(2, 3), m[7],
                            turn(3, 1), turn(3, 2), turn(3, 3), m[11]);
                return put_moved(c, a, t, out);
            }
        }
        BRepBuilderAPI_GTransform op(at(c, a), gp_GTrsf(full, gp_XYZ(m[3], m[7], m[11])), true);
        if (is_valid(op.Shape())) return put_with_tags(c, op, {a}, out);
        ShapeFix_Shape fix(op.Shape());    // the B-spline surfaces can leave wrong tolerances
        fix.Perform();
        return is_valid(fix.Shape()) ? put(c, fix.Shape(), out) : (int32_t)EMPTY;
    });
}
}
