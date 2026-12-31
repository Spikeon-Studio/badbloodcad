// Run a step of OCCT in a second process.
#pragma once
#include "ctx.hpp"

#include <functional>

// The shape that `make` gives, or a null shape. Some steps of OCCT can stop the program or can run with no end, and a thread
// can not prevent this. After `seconds`, or if the second process stops, this throws an exception. 0 seconds: no second
// process. The faces of the result are new faces, so they have no names.
TopoDS_Shape in_child(double seconds, const std::function<TopoDS_Shape()> &make);
