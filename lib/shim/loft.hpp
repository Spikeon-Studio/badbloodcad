// A solid through closed wires.
#pragma once
#include "ctx.hpp"

using Wires = std::vector<TopoDS_Wire>;

// How the edges of one wire find the edges of the next wire.
enum Match {
    AS_THEY_ARE = 0,    // edge i goes to edge i, and OCCT changes nothing
    BY_OCCT = 1,        // OCCT divides the wires until they have the same edges
    BY_CORNERS = 2,     // first give a corner very small edges, where edges of the other wire end in it
    BY_DIRECTION = 3,   // as BY_OCCT, but two corners of a wire never get the same corner of a different wire
    CORNERS_OR_DIRECTION = 4,    // BY_CORNERS, or BY_DIRECTION if the corners do not give the wires the same count of edges
};

// The same wires with the same count of edges (BY_CORNERS).
Wires same_edges(Wires wires);
TopoDS_Shape loft(Wires wires, bool ruled, Match match);
// The outline of a 2D shape at the height z. The shape must be one face with no holes.
TopoDS_Wire outline_at(const TopoDS_Shape &shape, double z);
