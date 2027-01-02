// Bodies made of points held together, and what is left of a face when it is cut by planes: for repeats_zzf.cpp, repeats_zzzzzzzzo.cpp and repeats_zzzzzzzzr.cpp.
#pragma once
#include "matrix_sums.h"
#include "repeats.h"

namespace {
struct Point { float x, y, z; };
struct Plane { float x, y, z, unknown; };
struct Vector { Exact x, y, z; };
struct Node {
    float heaviness, unknown[3];
    Point at;
    float unknown_two;
    Point was;
    float unknown_three[5], pushed;
};
static_assert(__builtin_offsetof(Node, was) == 0x20 && __builtin_offsetof(Node, pushed) == 0x40);
struct Link {
    Node *one, *other;
    float length;
};
struct Body {
    uint32_t unknown;
    float weight, reach;
    Node **nodes;
    int32_t node_count;
    const Link *const *links;
    int32_t link_count;
    uint8_t unknown_two[0xc];
    float grip, stiff;
    uint8_t unknown_three[0x14];
    uint32_t flags;
    const int32_t (*faces)[3];
    uint32_t unknown_four;
    int32_t face_count;
    uint8_t unknown_five[0x1c];
    float low[4], high[4];
    Point middle;
    uint32_t unknown_six;
    bool is_moved;

    void box_found() {
        if (is_moved) of(0xa6f3a0, this), is_moved = false;
    }
};
static_assert(__builtin_offsetof(Body, grip) == 0x28 && __builtin_offsetof(Body, flags) == 0x44 && __builtin_offsetof(Body, face_count) == 0x50 && __builtin_offsetof(Body, low) == 0x70 &&
              __builtin_offsetof(Body, middle) == 0x90 && __builtin_offsetof(Body, is_moved) == 0xa0);
struct Corner {
    Point at;
    uint32_t unknown;
    int32_t side;   // of the face it came from; NO_SIDE where it was cut
    uint32_t unknown_two[3];
};
enum : int32_t { NO_SIDE = -1 };
struct Cutter {
    uint8_t unknown[0xb0];
    uint32_t sides_cut[0x400][3];
    Corner *corners[0x400];
    int32_t counts[0x400];

    void put(int32_t slot, const Point &a, const Point &b, const Point &c) {
        const Point *const all[3] = {&a, &b, &c};
        for (int k = 0; k < 3; k++) sides_cut[slot][k] = 0, corners[slot][k].at = *all[k], corners[slot][k].side = k;
        counts[slot] = 3;
    }
    void cut(int32_t slot, const Plane &by, float at) { tell(0xa6c690, this, slot, &by, at); }
    bool is_left(int32_t slot) const { return counts[slot] >= 3; }
};
static_assert(__builtin_offsetof(Cutter, corners) == 0x30b0 && __builtin_offsetof(Cutter, counts) == 0x40b0 && sizeof(Corner) == 0x20);

enum : int { XY_Z = 102, XZ_Y = 201, ZY_X = 210 };
Vector from_to(const Point &a, const Point &b) { return {(Exact)b.x - a.x, (Exact)b.y - a.y, (Exact)b.z - a.z}; }
Point rounded(const Vector &v) { return {kept(v.x), kept(v.y), kept(v.z)}; }
// v is made one long, given how long it is; each part of it as it was where it has no length
void made_one_long(Plane &v, Exact length) {
    if (length == 0) {
        v.z = 1;
        return;
    }
    const Exact by = 1.0f / length;
    v.x = kept(v.x * by), v.y = kept(v.y * by), v.z = kept(v.z * by);
}
// the plane of a face, not yet one long; the sums keep one side's x or its y on the FPU, and the other's z until it was first used
template <bool IS_Y_EXACT> void plane_across(Plane &to, const Point &a, const Point &b, const Point &c) {
    Vector one = from_to(a, b);
    const Vector other = from_to(a, c);
    one.z = kept(one.z);
    if (IS_Y_EXACT) one.x = kept(one.x);
    else one.y = kept(one.y);
    const Point o = rounded(other);
    to.x = kept(other.z * one.y - o.y * one.z), to.y = kept(o.x * one.z - one.x * o.z), to.z = kept(one.x * o.y - o.x * one.y);
}
template <int ORDER> Exact dot(const Plane &plane, const Point &p) { return summed<ORDER>((Exact)plane.x * p.x, (Exact)plane.y * p.y, (Exact)plane.z * p.z); }
struct Mark {
    bool is, is_met;
    float push;
};
struct Face {
    Plane corners[3];
    uint32_t ways;   
    uint32_t unknown[3];
    enum : uint32_t { AS_IT_IS = 1, ONE_SIDED = 2 };   // (else it is turned to the side the body came from)

    const Point &at(int k) const { return (const Point &)corners[k]; }
};
static_assert(sizeof(Face) == 0x40);
}   // namespace
