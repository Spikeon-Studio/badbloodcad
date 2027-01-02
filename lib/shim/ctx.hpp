// What the files of the shim share: the table of the shapes, the errors, and small steps of OCCT.
//
// OCCT has no C interface. Each C function here does one step of OCCT. The decisions (which boolean to try, which result
// is good) are in the Blood code. No C++ exception leaves a C function: it returns OK, FAILED (read the message with
// bc_take_error), or EMPTY (OCCT gave no shape, and this is not an error).
#pragma once
#include <BRepBuilderAPI_MakeShape.hxx>
#include <Standard_Failure.hxx>
#include <TopAbs_ShapeEnum.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Shape.hxx>
#include <TopoDS_Wire.hxx>
#include <gp_Pln.hxx>
#include <gp_Pnt.hxx>
#include <gp_Trsf.hxx>

#include <cstdint>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

enum { OK = 0, EMPTY = 1, FAILED = -1 };

using Shapes = std::vector<TopoDS_Shape>;
using Tags = std::map<std::string, Shapes>;    // the faces that have each name

struct Ctx {
    Shapes table;
    std::map<uint32_t, Tags> tags;   // the names of the faces of a shape, by the number of the shape
    // The largest distance (mm) and angle (radians) between a mesh and the true surface, and the largest distance between
    // a line and its curve.
    double linear = 0.01, angular = 0.1, curve = 0.005;
    std::string error, bytes;
    std::vector<double> points;      // the points of the last result, for bc_take_arrays
    std::vector<uint64_t> index;     // the numbers of the last result, for bc_take_arrays
};

template <class F> int32_t guard(void *p, F f) {
    Ctx *c = (Ctx *)p;
    try {
        return f(c);
    } catch (const Standard_Failure &e) {
        c->error = e.ExceptionType();
        if (*e.what()) c->error += std::string(": ") + e.what();
    } catch (const std::exception &e) {
        c->error = e.what();
    } catch (...) {
        c->error = "unknown C++ exception";
    }
    return FAILED;
}

const TopoDS_Shape &at(Ctx *c, uint32_t i);
int32_t put(Ctx *c, const TopoDS_Shape &s, uint32_t *out);
// Put the result of an operation in the table. Its faces keep the names of the faces that they come from.
// made: the operation reports a face that changed as generated, and not as modified. Only a draft does this.
int32_t put_with_tags(Ctx *c, BRepBuilderAPI_MakeShape &op, const std::vector<uint32_t> &from, uint32_t *out, bool made = false);

Shapes explore(const TopoDS_Shape &s, TopAbs_ShapeEnum kind);
TopoDS_Shape join(const Shapes &v);
TopoDS_Shape moved(const TopoDS_Shape &s, const gp_Trsf &t);
TopoDS_Shape translated(const TopoDS_Shape &s, double x, double y, double z);
double area(const TopoDS_Shape &s);
double volume(const TopoDS_Shape &s);
bool is_valid(const TopoDS_Shape &s);

extern const gp_Pln XY;    // the plane of all 2D shapes, with the normal up
TopoDS_Wire polygon_wire(const double *p, uint64_t n, double z = 0);
TopoDS_Face face_of(const TopoDS_Wire &w);
TopoDS_Shape wires_to_faces(const Shapes &wires);
Shapes wires_of(const TopoDS_Shape &face);    // the outline is the first
