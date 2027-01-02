// The water's mesh of triangles and how they are filled in (for the repeats_*.cpp files from repeats_zzzzzzzzzu.cpp on).
#pragma once
#include "exact_math.h"
#include <stdint.h>

namespace {

template <class T> struct Between {   // (those from first to last of a longer list, some of them empty)
    T **all;
    int32_t until, unknown[2], from, unknown_two, first, last;
    template <class F> bool each(F does) {   // (until one says no)
        if (until != from)
            for (T **its = all + first; its < all + last; its++)
                if (*its && !does(its)) return false;
        return true;
    }
};
static_assert(__builtin_offsetof(Between<void>, last) == 0x1c);

// A mesh whose triangles know their neighbours, and whose edges know the triangles at their sides.
enum : uint16_t { NONE = 0xffff };
struct Triangle { uint16_t corner[3], next, kind; uint8_t under, turned; float level; };
struct Edge { uint16_t from, to, left, right; uint32_t rest[2]; };
struct Mesh {
    float (*places)[4];
    int32_t places_many;
    Edge *edges;
    int32_t edges_room, edges_many;
    Triangle *triangles;
    int32_t triangles_room, triangles_many;
    struct { uint16_t *all; int32_t room; } edge_at, kind_at;
    uint32_t unknown;
    uint8_t is_fresh;
    uint32_t about[5], unknown_two[4];
    struct { uint32_t first, second; } *levels;
    int32_t levels_many;
};
static_assert(sizeof(Triangle) == 0x10 && __builtin_offsetof(Mesh, is_fresh) == 0x34 && __builtin_offsetof(Mesh, levels_many) == 0x60);

// A triangle put where the water is drawn from: whole when its corners are all under water, else what of it is, its first one or two corners being so.
enum Wet : uint32_t { WHOLE_WET = 0x95dd10, ONE_WET = 0x95df40, TWO_WET = 0x95e160 };
inline void wet_filled(uint32_t how, void **corners, void **numbers, uint32_t *many, float level, const float *first, const float *second, const float *third, float *all_levels, float *low) {
    if (how == WHOLE_WET) ((void(__fastcall *)(void **, void **, uint32_t *, const float *, const float *, const float *, float *, float *))how)(corners, numbers, many, first, second, third, all_levels, low);
    else ((void(__fastcall *)(void **, void **, uint32_t *, float, const float *, const float *, const float *, float *, float *))how)(corners, numbers, many, level, first, second, third, all_levels, low);
}
}   // namespace
