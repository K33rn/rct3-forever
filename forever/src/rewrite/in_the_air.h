// Specks and trails in the air, and what they come from (for repeats_zzzzzzzzzb.cpp on).
#pragma once
#include "whereabouts.h"

namespace {
struct Vec { Exact x, y, z; };
struct Spot {   // (and a word nobody uses)
    Place its;
    uint32_t unknown;
    Bits &bits() { return *(Bits *)this; }
    const Bits &bits() const { return *(const Bits *)this; }
};
void moved_by(Place &its, const Vec &by) { its = {kept(by.x + its.x), kept(by.y + its.y), kept(by.z + its.z)}; }
struct Speck {
    Spot at, way;
    float falls, drifts, size, grows, turn, turns, lasts, left;
    int32_t kind;
    float stretches;   // the way it goes, or (less than 0) against it
    uint32_t burns;
    float unknown_two, from_high;
    uint32_t unknown_three;
    const Spot *path, *path_beside;   // it goes along between the two, when there are any
    int32_t path_points;
    float pace, aside;
    uint32_t unknown_four, is_in_game_time;
    uint8_t lies_its_way, unused[0xb];
};
static_assert(sizeof(Speck) == 0x80 && __builtin_offsetof(Speck, left) == 0x3c && __builtin_offsetof(Speck, path) == 0x58 && __builtin_offsetof(Speck, is_in_game_time) == 0x70);
struct Spring {   // of specks
    uint8_t is_on, unused[3];
    int32_t kind;
    float least, every, lasts, size, grows, size_varies, turns, turns_vary, until_next, strays;
    Spot way, way_before;
    float way_strays, falls, drifts;
    uint32_t unknown, shape, unused_two[3];
    Spot from, to, facing;
    float across;
    const Spot *path, *path_beside;
    int32_t path_points;
    float pace;
    uint8_t has_way, unused_three[3];
    uint32_t is_in_game_time, burns, unknown_two, unknown_three;
    uint8_t unknown_four, unused_four[7];
};
static_assert(sizeof(Spring) == 0xd0 && __builtin_offsetof(Spring, way) == 0x30 && __builtin_offsetof(Spring, shape) == 0x60 && __builtin_offsetof(Spring, across) == 0xa0 && __builtin_offsetof(Spring, unknown_four) == 0xc8);
enum Shape : uint32_t { NOTHING = 0, FROM_A_PLACE = 1, FROM_A_LINE = 2, FROM_A_RING = 3, FROM_A_PATH = 4 };
struct TrailPoint {
    Spot at, before;
    float turn, turn_before, unused[2];
    Spot way, way_before;
    float strong, unused_two[3];
};
static_assert(sizeof(TrailPoint) == 0x60 && __builtin_offsetof(TrailPoint, way) == 0x30);
struct Trail {
    uint8_t is_on, unused[0xf];
    Spot from, way;
    float turn, turns;
    TrailPoint *points;
    int32_t count, first;
    float since, until_next, left;
    uint32_t is_in_game_time, unused_two[3];
};
static_assert(sizeof(Trail) == 0x60 && __builtin_offsetof(Trail, points) == 0x38);
struct Ordered { int32_t which; float deep; };
struct Specks {   // drawn alike: how many there are, and what they take of the card's memory
    Speck *all;
    int32_t count, room, corners, numbers;
    uint8_t is_ordered, unused[3];   // the farthest first
    Ordered *order;
};
static_assert(sizeof(Specks) == 0x1c);
struct Elapsed { float in_game, unknown[2], always; };
struct Rectangle { float left, top, right, bottom; };
struct InTheAir {
    uint32_t unknown[2];
    float step, sinks;   // (of the trails)
    Rectangle pictures[20];   // where each kind's is in the picture of them all
    Specks specks[3];
    Spring *sources;
    uint32_t unknown_three[2];
    int32_t source_count;
    Trail *trails;
    int32_t *trails_free, trails_used, trail_count, trail_corners, trail_numbers;
    uint32_t unknown_four[4];
    void *bent_by;   // what the card draws them by, which shows what is behind bent
    uint32_t unknown_five[2];
    float light[3];
    uint32_t light_shows;

    void lit();
    void sent_out(Spring &source, const Vec &pace, const Place &eye);
    void trail_on(Trail &trail, int32_t which, float time);
    void speck_on(Speck &speck, float time);
    const Place &blown(const Speck &speck, Place *to) { return *tell<const Place *>(0x94cd80, this, to, &speck); }   // how its way changes, with the wind
};
static_assert(__builtin_offsetof(InTheAir, specks) == 0x150 && __builtin_offsetof(InTheAir, sources) == 0x1a4 && __builtin_offsetof(InTheAir, trail_numbers) == 0x1c8 && __builtin_offsetof(InTheAir, light) == 0x1e8);
}   // namespace
