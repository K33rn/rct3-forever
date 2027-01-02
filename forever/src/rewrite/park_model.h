// A model that stands in the park: what moves, its lamps, and what comes from its bones (for repeats_zzzzzzzzzc.cpp on).
#pragma once
#include "whereabouts.h"

namespace {
struct Bone {
    uint8_t unknown[0x30];
    Place at;
    float one;
};
struct Motion { uint8_t unknown[0xe], is_over; };
struct MotionRing {
    MotionRing *next, **before;   // (an end has no next)
    Motion *its;
};
struct Kind {
    uint32_t flags;
    float sways;
    uint32_t unknown[3];
    int32_t part_count;
    const int32_t *const *parts;   // what kind each is first
    enum : uint32_t { ALL_ARE_SET = 0x800 };
    enum : int32_t { BONES = 2, SKIN = 3 };
};
static_assert(__builtin_offsetof(Kind, part_count) == 0x14);
struct Spot {   // at a bone, which is where the model's are or in the park's own measure
    const Bone *bone;
    uint8_t is_in_park, has_own, unused[2];
};
struct Shade {   // something that gives a lamp its colour: the model's own colours, or one that is set
    Spot spot;
    uint32_t from;
    float colour[4];
};
static_assert(sizeof(Shade) == 0x1c);
struct Lamp {
    Spot spot;   // (the byte after: whether it has one colour and reach, or those of what is near)
    uint32_t colour_from;
    float colour[4], reach;
    Spot reaches_to;
    const Shade *shades;
    int32_t shade_count, light;
    uint8_t is_cast, unknown[3];
    int32_t kind, how;
    float now, to;
    enum : int32_t { FLICKERS = 1, WAVERS = 3 };
};
static_assert(sizeof(Lamp) == 0x48 && __builtin_offsetof(Lamp, light) == 0x30 && __builtin_offsetof(Lamp, how) == 0x3c);
struct Splash { Spot spot; float until_next; };
struct Jet {
    Spot from, to;
    int32_t how;
    float speed;
    int32_t springs[2];
    enum : int32_t { STEAM = 0, WATER = 1, SPRAY = 2 };
};
static_assert(sizeof(Jet) == 0x20);
enum : int32_t { NONE = -1 };
struct Model {
    uint8_t unknown[0xc];
    const Kind *kind;
    uint8_t unknown_one[4];
    uint32_t flags;
    int32_t parts[4], tree;
    uint8_t unknown_two[0x10];
    uint32_t colours[3];   // (none: 0)
    uint8_t unknown_eleven[4];
    uint32_t is_dark;
    uint8_t unknown_three[0x10];
    Matrix matrix;
    uint8_t unknown_four[0x20];
    Place sways;
    uint32_t unknown_five;
    Place swayed_from;
    uint32_t unknown_six;
    Place swayed_to;
    uint32_t unknown_seven;
    float swaying;
    MotionRing **motions;
    uint8_t unknown_eight, is_fast, unknown_nine[0xa];
    Lamp *lamps;
    int32_t lamp_count;
    uint32_t unknown_ten;
    Splash *splashes;
    int32_t splash_count;
    Jet *jets;
    int32_t jet_count, *smokes, smokes_made;
    const Spot *smoke_spots;
    int32_t smoke_count;
    float lit_from, lit_until;
    uint8_t is_lit, unused[3];
    float flicker, strong;
    enum : uint32_t { HAS_LAMPS = 1, ONLY_FIRST_IS_SET = 0x10, FEW_LAMPS = 0x20, SWAYS = 0x40, STANDS_STILL = 0x80, HAS_MORE = 0x100 };

    void moved_on(float time);
    void swayed();
    void lamps_on(float time);
    void splashed(float time);
    void smoked();
    void jet_on(Jet &jet, void *air) const;
    void lamp_set(int32_t which);
};
static_assert(__builtin_offsetof(Model, tree) == 0x28 && __builtin_offsetof(Model, colours) == 0x3c && __builtin_offsetof(Model, is_dark) == 0x4c && __builtin_offsetof(Model, matrix) == 0x60 && __builtin_offsetof(Model, sways) == 0xc0 &&
              __builtin_offsetof(Model, motions) == 0xf4 && __builtin_offsetof(Model, lamps) == 0x104 && __builtin_offsetof(Model, splashes) == 0x110 && __builtin_offsetof(Model, smokes) == 0x120 &&
              __builtin_offsetof(Model, lit_from) == 0x130 && __builtin_offsetof(Model, strong) == 0x140);
// (ORDERs: in which the three are added)
template <int X, int Y, int Z> Place carried(const Matrix &m, const Place &p) {
    return {kept(summed<X>((Exact)m[0] * p.x, (Exact)m[4] * p.y, (Exact)m[8] * p.z) + m[12]), kept(summed<Y>((Exact)m[1] * p.x, (Exact)m[5] * p.y, (Exact)m[9] * p.z) + m[13]),
            kept(summed<Z>((Exact)m[2] * p.x, (Exact)m[6] * p.y, (Exact)m[10] * p.z) + m[14])};
}
}   // namespace
