// A solid from a function of the place (a level set). Manifold calls the function, but the function is Blood code.
//
// No callback goes from C to Blood. Each call here is one pass with the samples that Blood knows. If Manifold asks for a
// point with no sample, the pass writes down the point. Blood computes these points, and calls again with all the samples.
#include "ctx.hpp"

#include <cstring>
#include <manifold/manifoldc.h>
#include <unordered_map>

namespace {
struct Key {
    uint64_t x, y, z;
    bool operator==(const Key &o) const { return x == o.x && y == o.y && z == o.z; }
};
struct Hash {
    size_t operator()(const Key &k) const { return (k.x * 0x9E3779B97F4A7C15u ^ k.y) * 0xC2B2AE3D27D4EB4Fu ^ (k.z * 0x165667B19E3779F9u); }
};
struct Samples {
    std::unordered_map<Key, double, Hash> known;
    std::vector<double> missing;
};
Key key(double x, double y, double z) {
    Key k;
    std::memcpy(&k.x, &x, 8);
    std::memcpy(&k.y, &y, 8);
    std::memcpy(&k.z, &z, 8);
    return k;
}
// Manifold does not expect an exception here, so a failure only sets the value.
double sample(double x, double y, double z, void *p) {
    Samples *s = (Samples *)p;
    const auto r = s->known.emplace(key(x, y, z), -1.0);
    if (r.second) s->missing.insert(s->missing.end(), {x, y, z});
    return r.first->second;
}
}

extern "C" {
// One pass. `points` has x, y, and z of each known sample. EMPTY: samples are missing, and bc_take_arrays gives their
// points. The solid goes to `out` only for OK, and the caller owns it. `box` is the smallest x, y, and z, then the largest.
int32_t bc_level_set(void *p, const double *points, const double *values, size_t n, const double *box, double edge, double level,
                     double tolerance, void **out) {
    return guard(p, [&](Ctx *c) -> int32_t {
        Samples s;
        s.known.reserve(2 * n);
        for (size_t i = 0; i < n; i++) s.known.emplace(key(points[3 * i], points[3 * i + 1], points[3 * i + 2]), values[i]);
        ManifoldBox *b = manifold_box(manifold_alloc_box(), box[0], box[1], box[2], box[3], box[4], box[5]);
        ManifoldManifold *m = manifold_level_set_seq(manifold_alloc_manifold(), sample, b, edge, level, tolerance, &s);
        manifold_delete_box(b);
        if (s.missing.empty()) {
            *out = m;
            return OK;
        }
        manifold_delete_manifold(m);
        c->points = std::move(s.missing);
        c->index.clear();
        return EMPTY;
    });
}
}
