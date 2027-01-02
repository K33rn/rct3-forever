// An outline drawn along two paths and made into solid pieces, and the pools looked at again where the land under them changed
// (tested by tools/equiv/tests/repeats_zzzzzzzzs.inc).
#include "whereabouts.h"
#include "bodies_apart.h"

namespace {

volatile long g_repeats_zzzzzzzzs;

// ---- 0xcdcf50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Path {
    uint8_t unknown[0xc];
    float length;

    void at(Exact along, Plane &place, Plane &way) const { tell(0xbcc740, (void *)this, kept(along), &place, &way, 0u, 0u); }
};
struct Outline {
    struct Spot { float across, unknown, up, unknown_two[6]; };
    int32_t count;
    const Spot *spots;
};
static_assert(sizeof(Outline::Spot) == 0x24);
struct Lump {   // one of the parts without hollows that the outline is made of
    enum : int32_t { MOST = 0x20 };
    int32_t count, spots[MOST];
};
struct Solid {
    int32_t corner_count;
    int32_t *corners;
    int32_t index_count;
    int32_t *indices;   // three to a face, among its corners
    int32_t side_count;
    Plane *sides;
    float *distances;
    uint32_t colour;
};
static_assert(sizeof(Solid) == 0x20);
void *room_of(uint32_t bytes) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(bytes); }
template <class T> T *room_for(int32_t count) { return (T *)room_of((uint32_t)count * sizeof(T)); }
Plane *planes_for(int32_t count) {
    Plane *const all = room_for<Plane>(count);
    if (all)
        for (int32_t i = 0; i < count; i++) *(uint32_t *)&all[i].unknown = NO_NUMBER;
    return all;
}
Exact length_of(Exact x, Exact y, Exact z) { return root(squared<XZ_Y>(x, y, z)); }

struct Sweep {
    enum : int32_t { RINGS = 0x81, SPOTS = 0x1000 };
    const Outline &outline;
    Plane *points;
    Plane ways[RINGS];
    int32_t numbers[SPOTS];

    Sweep(const Outline &its, Plane *to) : outline(its), points(to) {}

    void ring_made(int32_t ring, Exact share, const Path &one, const Path &other, float length, float *low, float *high);
    bool rises(int32_t a, int32_t next_a, int32_t b, int32_t next_b) const;
    void faces_made(Solid &solid, const Lump *parts, int32_t part, int32_t base) const;
    void sides_made(Solid &solid, const void *self, const Lump &part, int32_t ring, int32_t base) const;
    void renumbered(Solid &solid, int32_t base);
};
// across from the one path to the other, and up from both
void Sweep::ring_made(int32_t ring, Exact share, const Path &one, const Path &other, float length, float *low, float *high) {
    Plane from, from_way, to, to_way;
    *(uint32_t *)&from.unknown = *(uint32_t *)&from_way.unknown = *(uint32_t *)&to.unknown = *(uint32_t *)&to_way.unknown = NO_NUMBER;
    one.at(share * one.length, from, from_way), other.at((Exact)length * share, to, to_way);
    const Point middle = {kept(((Exact)to.x + from.x) * 0.5f), kept(((Exact)to.y + from.y) * 0.5f), kept((Exact)kept((Exact)to.z + from.z) * 0.5f)};
    const Exact way_x = (Exact)to_way.x + from_way.x, way_y = (Exact)to_way.y + from_way.y;
    const float way_z = kept((Exact)to_way.z + from_way.z);
    const Exact exact_z = (Exact)to.z - from.z;
    Plane across = {kept((Exact)to.x - from.x), kept((Exact)to.y - from.y), 0, 0};
    const Exact wide = length_of(across.x, across.y, exact_z);
    if (wide == 0) across.z = 1;
    else {
        const Exact by = 1.0f / wide;
        across.x = kept(across.x * by), across.y = kept(across.y * by), across.z = kept(exact_z * by);
    }
    Exact up_x = across.z * way_y - (Exact)across.y * way_z;
    float up_y = kept((Exact)way_z * across.x - across.z * way_x), up_z;
    const Exact exact_up = across.y * way_x - way_y * across.x, tall = length_of(up_x, up_y, exact_up);
    if (tall == 0) up_z = 1;
    else {
        const Exact by = 1.0f / tall;
        up_x = up_x * by, up_y = kept(up_y * by), up_z = kept(exact_up * by);
    }
    for (int32_t i = 0; i < outline.count; i++) {
        const Exact aside = -(Exact)outline.spots[i].across, above = -(Exact)outline.spots[i].up;
        const float x = kept(aside * across.x + middle.x), y = kept(across.y * aside + middle.y), z = kept((Exact)kept(across.z * aside) + middle.z);
        const Exact height = (Exact)kept(up_y * above) + y;
        const int32_t which = ring * outline.count + i;
        if (!which) *low = *high = kept(height);
        else {
            if (height < *low) *low = kept(height);
            if (height > *high) *high = kept(height);
        }
        Plane &point = points[which];
        point.x = kept((Exact)kept(above * up_x) + x), point.y = kept(height), point.z = kept((Exact)kept(above * up_z) + z);
    }
    Plane &ahead = ways[ring];
    ahead.x = kept(way_x), ahead.y = kept(way_y), ahead.z = way_z;
    made_one_long(ahead, root(squared<XY_Z>(ahead.x, ahead.y, ahead.z)));
}
// which of the two ways to fold four corners into two faces leaves no hollow
bool Sweep::rises(int32_t a, int32_t next_a, int32_t b, int32_t next_b) const {
    const Plane &one = points[a], &next_one = points[next_a], &other = points[b], &next_other = points[next_b];
    const Exact x = (Exact)other.x - next_one.x, y = (Exact)other.y - next_one.y, z = (Exact)other.z - next_one.z;
    const Point along = {kept((Exact)next_other.x - one.x), kept((Exact)next_other.y - one.y), kept((Exact)next_other.z - one.z)};
    const Plane out = {kept(along.y * z - along.z * y), kept(along.z * x - z * along.x), kept(y * along.x - along.y * x), 0};
    const float this_x = kept((Exact)kept((Exact)next_other.x + one.x) * 0.5f), this_y = kept(((Exact)next_other.y + one.y) * 0.5f);
    const Exact this_z = ((Exact)next_other.z + one.z) * 0.5f;
    const float that_x = kept(((Exact)other.x + next_one.x) * 0.5f);
    const Exact that_y = ((Exact)other.y + next_one.y) * 0.5f, that_z = (Exact)kept((Exact)other.z + next_one.z) * 0.5f;
    return summed<XZ_Y>((Exact)this_x * out.x, (Exact)this_y * out.y, this_z * out.z) > summed<XZ_Y>((Exact)that_x * out.x, that_y * out.y, that_z * out.z);
}
void Sweep::faces_made(Solid &solid, const Lump *parts, int32_t part, int32_t base) const {
    const Lump &its = parts[part];
    const int32_t rim = outline.count;
    int32_t *to = solid.indices;
    const auto face = [&to](int32_t a, int32_t b, int32_t c) { to[0] = a, to[1] = b, to[2] = c, to += 3; };
    // (the one before is looked up by its spot, not by its place in the part: the same where the spots are numbered from 0)
    int32_t last = its.spots[its.count - 1];
    for (int32_t i = 0; i < its.count; i++) {
        const int32_t a = its.spots[last] + base, b = its.spots[i] + base;
        if (rises(a, a + rim, b, b + rim)) face(a + rim, b + rim, a), face(a, b + rim, b);
        else face(a, a + rim, b), face(b, a + rim, b + rim);
        last = its.spots[i];
    }
    for (int32_t i = 2; i < its.count; i++) {
        const int32_t first = its.spots[0] + base, before = its.spots[i - 1] + base, here = its.spots[i] + base;
        face(first, before, here), face(first + rim, here + rim, before + rim);
    }
}
void Sweep::sides_made(Solid &solid, const void *self, const Lump &part, int32_t ring, int32_t base) const {
    int32_t side = 0;
    for (; side < part.count * 2; side++) {
        const int32_t *const its = solid.indices + side * 3;
        const Plane a = points[its[0]], b = points[its[1]], c = points[its[2]];
        tell(0xcdce20, (void *)self, &a, &b, &c, &solid.sides[side], &solid.distances[side]);
    }
    const auto end = [&](const Plane &way, float turned, int32_t corner) {
        Plane &its = solid.sides[side];
        const Plane &point = points[corner];
        its.x = way.x * turned, its.y = way.y * turned, its.z = way.z * turned;
        solid.distances[side++] = kept(-summed<ZY_X>((Exact)point.x * its.x, (Exact)point.y * its.y, (Exact)point.z * its.z));
    };
    end(ways[ring], -1, base), end(ways[ring + 1], 1, base + outline.count);
}
// its corners are numbered as they are met, and only those it has are listed
void Sweep::renumbered(Solid &solid, int32_t base) {
    const int32_t end = base + outline.count * 2;
    for (int32_t i = base; i < end; i++) numbers[i] = -1;
    int32_t count = 0;
    for (int32_t i = 0; i < solid.index_count; i++)
        if (int32_t &number = numbers[solid.indices[i]]; number == -1) number = count++;
    solid.corner_count = count;
    solid.corners = room_for<int32_t>(count);
    for (int32_t i = base; i < end; i++)
        if (numbers[i] != -1) solid.corners[numbers[i]] = i;
    for (int32_t i = 0; i < solid.index_count; i++) solid.indices[i] = numbers[solid.indices[i]];
}
uint32_t any_colour() {   // of three that are twice as bright together as one can be
    const auto chance = [] { return called<Exact>(0x475180); };
    const auto most_one = [](Exact v) { return v > 1.0f ? (Exact)1.0f : v; };
    const float red = kept(chance() * 2), left = kept((Exact)at<const float>(0xfc35d0) - red), green = kept(chance() * left);
    const Exact blue = chance() * ((Exact)left - green);
    const auto part = [&](Exact v) { return (uint32_t)whole(most_one(v) * 255.0f); };
    const uint32_t r = part(red), g = part(green), b = part(blue);
    return ((r | 0xffffff00u) << 8 | g) << 8 | b;
}
void __thiscall track_made_solid(const void *self, const Path *one, const Path *other, const Outline *outline, int32_t steps, int32_t *point_count, int32_t *index_count, Plane **points, uint16_t **indices, float *low,
                                 float *high, const Lump *parts, int32_t part_count, Solid *solids, int32_t *solid_count) {
    g_repeats_zzzzzzzzs++;
    const int32_t rim = outline->count;
    *point_count = (steps + 1) * rim, *index_count = steps * rim * 6;
    *points = planes_for(*point_count);
    *indices = room_for<uint16_t>(*index_count);
    Sweep sweep(*outline, *points);
    for (int32_t ring = 0; ring <= steps; ring++) sweep.ring_made(ring, kept((Exact)ring / steps), *one, *other, other->length, low, high);

    uint16_t *to = *indices;
    for (int32_t step = 0; step < steps; step++)
        for (int32_t i = 0; i < rim; i++) {
            const int32_t here = step * rim + i, before = step * rim + (i ? i : rim) - 1;
            const int32_t corners[] = {before, before + rim, here, here, before + rim, here + rim};
            for (const int32_t corner : corners) *to++ = (uint16_t)corner;
        }
    *solid_count = steps * part_count;
    for (int32_t step = 0; step < steps; step++)
        for (int32_t part = 0; part < part_count; part++) {
            const int32_t base = step * rim, count = parts[part].count;
            Solid &solid = solids[step * part_count + part];
            solid.index_count = count * 12 - 12;
            solid.indices = room_for<int32_t>(solid.index_count);
            sweep.faces_made(solid, parts, part, base);
            solid.side_count = count * 2 + 2;
            solid.sides = planes_for(solid.side_count);
            solid.distances = room_for<float>(solid.side_count);
            sweep.sides_made(solid, self, parts[part], step, base);
            sweep.renumbered(solid, base);
            solid.colour = any_colour();
        }
}

// ---- 0x94a5f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pool {
    uint8_t unknown[0x2c], is_changed, unknown_two[3];
    float level;
    uint8_t unknown_three[8];
    int32_t number;
};
static_assert(__builtin_offsetof(Pool, level) == 0x30 && __builtin_offsetof(Pool, number) == 0x3c);
struct Half {   // of a square, cut from corner to corner
    uint8_t column, row, side, unknown;
    Pool *pool;
    uint32_t unknown_two[3];
    int32_t lies;   // how the pool lies over it
};
static_assert(sizeof(Half) == 0x18);
struct Floods {   // the pools to be filled again, each with the levels that it runs over at
    struct One {
        Pool *pool;
        float *levels;
        int32_t room, count;
    };
    One *all;
    uint32_t unknown;
    int32_t count;

    One &of_pool(Pool *pool) { return *tell<One *>(0x947680, this, pool); }
    void over(Pool *pool, float level) {
        enum : int32_t { MORE = 0x10 };
        One &one = of_pool(pool);
        if (one.count >= one.room) tell(0x423de0, &one.levels, one.room + MORE);
        one.levels[one.count++] = level;
    }
};
Floods &floods() { return at<Floods>(0x133a2ac); }
struct LandSquare { float corners[4]; uint32_t unknown[2]; };
struct Pools {
    uint8_t unknown[0x2c], is_known, unknown_two[0x2b];
    uint8_t across, along, unknown_three[2];
    Half *halves;
    uint8_t unknown_four[0x100];
    struct Kept { uint32_t unknown; uint8_t is_changed, unknown_two[7]; } *kept_as;
    uint32_t unknown_five;
    int32_t busy;

    Half &half(int32_t column, int32_t row, int32_t side) { return halves[(row * across + column) * 2 + side]; }
    void changed(const Pool &pool) { kept_as[pool.number].is_changed = 1; }
    void looked_at(Half &half, const uint8_t *grid);
    void may_run_into(const Half &from, uint8_t column, uint8_t row, float a, float b);
};
static_assert(__builtin_offsetof(Pools, across) == 0x58 && __builtin_offsetof(Pools, kept_as) == 0x160 && __builtin_offsetof(Pools, busy) == 0x168);
// the pool over the edge runs in here where either end of the edge is under it
void Pools::may_run_into(const Half &from, uint8_t column, uint8_t row, float a, float b) {
    if (column >= across || row >= along) return;
    Pool *const pool = half(column, row, (uint8_t)(1 - from.side)).pool;
    if (!pool || !(a < pool->level || b < pool->level)) return;
    changed(*pool);
    floods().over(pool, kept((Exact)(a < b ? a : b) - 0.00999999978f));
}
void Pools::looked_at(Half &half, const uint8_t *grid) {
    enum Now : uint8_t { AS_IT_WAS, IS_HIGHER, IS_DRY, IS_FILLED };
    enum : uint32_t { WHAT_NOW = 0xf7e1a0, WAYS = 8, SQUARES = 0x24 };
    if (half.pool) {
        const int32_t lay = half.lies;
        tell(0x93cc50, &half, grid);
        const uint8_t now = at<const uint8_t[]>(WHAT_NOW)[lay * (int32_t)WAYS + half.lies];
        if (now < IS_HIGHER || now > IS_FILLED) return;
        changed(*half.pool);
        if (now == IS_HIGHER) half.pool->is_changed = 1;
        else if (now == IS_DRY) of(0x93cbe0, &half);
        else floods().of_pool(half.pool);
        return;
    }
    const Half was = half;
    const float *const corners = (*(const LandSquare *const *)(grid + SQUARES))[was.row * grid[ACROSS] + was.column].corners;
    const uint8_t over = (uint8_t)(was.side * 2 - 1);
    const int nearest = was.side ? 3 : 0;
    may_run_into(was, was.column, (uint8_t)(was.row + over), corners[nearest], corners[was.side ? 2 : 1]);
    may_run_into(was, (uint8_t)(was.column + over), was.row, corners[nearest], corners[was.side ? 1 : 2]);
}
void listeners_told() {
    enum : uint32_t { LISTENERS = 0x10f0c6c, HEARS = 1 };
    struct Listener { Listener *next; uint32_t unknown; void *is; };
    const Listener *one = at<const Listener *>(LISTENERS);
    while (one && one->next) {
        const Listener *const next = one->next->next ? one->next : nullptr;
        ask(one->is, HEARS * 4);
        one = next;
    }
}
void __thiscall pools_looked_at_again(uint8_t *part, uint8_t left, uint8_t top, uint8_t right, uint8_t bottom) {
    g_repeats_zzzzzzzzs++;
    enum : uint32_t { PART_AT = 0x40, GRID = 0x54 };
    Pools *const self = (Pools *)(part - PART_AT);
    made_known(self);
    uint8_t *const land = called<uint8_t *>(0x40a090);
    made_known(land);
    const uint8_t *const grid = *(const uint8_t *const *)(land + GRID);
    floods().count = 0;
    for (int32_t row = top; row <= bottom; row++)
        for (int32_t column = left; column <= right; column++)
            for (int32_t side = 0; side < 2; side++) self->looked_at(self->half(column, row, side), grid);
    self->busy++;
    bool is_any = false;
    for (; floods().count; is_any = true) {
        const Floods::One &last = floods().all[--floods().count];
        tell(0x9485c0, self, last.pool, last.room ? last.levels : nullptr, last.count);
    }
    self->busy--;
    if (!is_any) return;
    of(0x9489a0, self);
    listeners_told();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xcdcf50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0xb8, 0xd4, 0x49, 0x00, 0x00, 0xe8, 0x10, 0x08};
REWRITE("RepeatsZZZZZZZZS::TrackMadeSolid", 0xcdcf50, first_0xcdcf50, (&track_made_solid), &g_repeats_zzzzzzzzs);
static const uint8_t first_0x94a5f0[] = {0x83, 0xec, 0x40, 0x53, 0x55, 0x56, 0x8b, 0xe9, 0x8a, 0x45, 0xec, 0xa8, 0x01, 0x57};
REWRITE("RepeatsZZZZZZZZS::PoolsLookedAtAgain", 0x94a5f0, first_0x94a5f0, (&pools_looked_at_again), &g_repeats_zzzzzzzzs);
