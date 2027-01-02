// The sides of water where it ends against a neighbour, and the pictures in a corner of the screen (tested by tools/equiv/tests/repeats_zzzzzzzze.inc).
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzze;

// ---- 0xafb740 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct WaterPoint { Place is, faces; uint32_t colour; float u, v; };
static_assert(sizeof(WaterPoint) == 0x24);
struct Spray { uint32_t *all; int32_t room, many; };
struct WaterSides {
    uint8_t unknown00[0x4c];
    WaterPoint *points;
    uint16_t *corners;
    int32_t many_points, many_corners;
    uint8_t unknown5c[8];
    Spray spray;
};
static_assert(offsetof(WaterSides, points) == 0x4c && offsetof(WaterSides, many_corners) == 0x58 && offsetof(WaterSides, spray) == 0x64);
struct AtCorner {   // of a square: how high its water stands there (far below all of it: none), and the land
    float water = -200000000.0f, land = 0;
    AtCorner(int32_t x, int32_t z, uint32_t corner) { tell(0xaf8f10, this, x, z, corner); }
    bool is_wet_at(float level) const {
        constexpr float NEAR_ENOUGH = 0.0799999982f;
        return (Exact)water + NEAR_ENOUGH > level && (Exact)land - NEAR_ENOUGH < level;
    }
};
float lower(float a, float b) { return b > a ? a : b; }
float higher(float a, float b) { return b < a ? a : b; }
struct Square { int32_t x, z; };
struct Ends { float one, other; };   // heights at the two ends of the edge
struct Edge {   // between a square and the next
    Square own, next;
    AtCorner corners[4];   // the one end's on both squares, then the other's
    const float *own_levels, *next_levels;
    int32_t many_own, many_next;
    bool is_along_x;
};
uint32_t paled(uint32_t colour) {
    uint32_t its = 0xff;
    for (int32_t by = 16; by >= 0; by -= 8) its = its << 8 | (uint32_t)whole(((Exact)(int32_t)(colour >> by & 0xff) * 0.00392156886f + 1.0f) * 0.5f * 255.0f);
    return its;
}
// two drops of it where much of it falls from the one to the other
void sprayed(WaterSides *self, const Place &at, uint32_t colour) {
    enum : uint32_t { STATE = 0, COLOUR = 8, WHERE = 0x40, LONG = 0x60 };
    enum : int32_t { MORE = 0x20 };
    const auto drops = [] { return called<void *>(0x425920); };
    Spray &spray = self->spray;
    if (spray.many + 2 >= spray.room) tell(0x417c20, &spray, spray.many + MORE);
    for (uint32_t i = 0; i < 2; i++) {
        const uint32_t id = tell(0x9fea10, drops(), 0u, 0u);
        uint8_t *const drop = tell<uint8_t *>(0x9fc8f0, drops(), id);
        in(drop, STATE) = 1;
        in<Place>(drop, WHERE) = at;
        tell(0x454850, drop + COLOUR, colour | 0xff000000);
        in<float>(drop, LONG) = 3;
        tell(0x9fc980, drops(), id);
        spray.all[spray.many++] = id;
    }
}
void water_side(WaterSides *self, uint8_t *grid, const Edge &edge, float faces, const Ends &below, const Ends &above, uint32_t colour, bool does_fall) {
    enum : uint32_t { LEFT = 0xc, FRONT = 0x10, WIDE = 0x14, DEEP = 0x18 };
    constexpr float OFF = 0.00200000009f, SPRAY_OFF = 0.400000006f, MUCH = 4;
    const float wide = in<float>(grid, WIDE), deep = in<float>(grid, DEEP), left = in<float>(grid, LEFT), front = in<float>(grid, FRONT);
    const bool is_x = edge.is_along_x;
    float x, z;
    if (is_x) x = kept((Exact)edge.own.x * wide + left), z = kept((Exact)edge.next.z * deep + (Exact)faces * OFF + front);
    else x = kept((Exact)edge.next.x * wide + (Exact)faces * OFF + left), z = kept((Exact)edge.own.z * deep + front);
    of(0xafb0a0, self);
    static const uint8_t ORDER[] = {0, 1, 2, 2, 1, 3};
    for (const uint8_t corner : ORDER) self->corners[self->many_corners++] = (uint16_t)(self->many_points + corner);
    if (does_fall) {
        const float sum = kept((Exact)above.other + above.one);
        if (sum - ((Exact)below.other + below.one) > MUCH) {
            const float y = kept((((Exact)sum + below.other) + below.one) * 0.25f);
            const Exact half = (Exact)(is_x ? wide : deep) * 0.5f, off = (Exact)faces * SPRAY_OFF;
            sprayed(self, is_x ? Place{kept(x + half), y, kept(off + z)} : Place{kept(off + x), y, kept(z + half)}, colour);
        }
    }
    const uint32_t pale = paled(colour);
    const Exact length = (Exact)(is_x ? wide : deep) + OFF;
    const float start = is_x ? x : z, from = kept((Exact)start - OFF), to = kept(length + start), last_to = is_x ? to : kept((Exact)kept(length) + start);
    const auto put_in = [&](float along, float y, float u) {
        self->points[self->many_points++] = {is_x ? Place{along, y, z} : Place{x, y, along}, is_x ? Place{0, 0, faces} : Place{faces, 0, 0}, pale, u, kept((Exact)y * 0.25f)};
    };
    put_in(from, above.one, 0), put_in(to, above.other, 1);
    put_in(from, below.one, 0), put_in(last_to, below.other, 1);
}
// The levels of both squares from below: water begins at each and ends at the next, now on one side, now on the other. What lies under both lands isn't seen.
void sides_of_edge(WaterSides *self, uint8_t *grid, const Edge &edge, bool is_counted, int32_t *points, int32_t *corners) {
    constexpr float FAR_BELOW = -10000;
    const AtCorner *const at = edge.corners;
    const Ends low = {lower(at[0].land, at[1].land), lower(at[2].land, at[3].land)}, high = {higher(at[0].land, at[1].land), higher(at[2].land, at[3].land)};
    Ends last = {FAR_BELOW, FAR_BELOW};
    bool is_wet = false, does_fall = false;
    float faces = 0;
    uint32_t colour = 0;
    int32_t own = 0, next = 0;
    for (uint32_t many = 0; own < edge.many_own || next < edge.many_next; many++) {
        const bool is_top = many & 1;
        const bool is_own = next == edge.many_next || (own < edge.many_own && edge.own_levels[own] <= edge.next_levels[next]);
        const float level = is_own ? edge.own_levels[own++] : edge.next_levels[next++];
        if (!is_top) {
            const Square &square = is_own ? edge.own : edge.next;
            faces = is_own ? -1.0f : 1.0f;
            does_fall = tell<uint8_t>(0xafa0e0, self, square.x, square.z, level, &colour);
        }
        Ends now = {level, level};
        for (const AtCorner &corner : edge.corners) is_wet |= corner.is_wet_at(level);
        if (!is_wet || level > lower(high.one, high.other)) {
            const bool is_over_one = level >= low.one, is_over_other = level >= low.other, is_over_none = !is_over_one && !is_over_other;
            if (!is_top && is_over_one && is_over_other) return;
            if (is_over_one || (is_top && !is_over_none)) now.one = higher(last.one, low.one);
            if (is_over_other || (is_top && !is_over_none)) now.other = higher(last.other, low.other);
        }
        if (is_top) {
            is_wet = false;
            if (is_counted) *points += 4, *corners += 6;
            else water_side(self, grid, edge, faces, last, now, colour, does_fall);
        }
        last = now;
    }
}
void __thiscall waters_between(WaterSides *self, int32_t x, int32_t z, uint8_t is_counted, int32_t *points, int32_t *corners) {   // this square and the next to the right, and the one behind; or how many points that takes
    g_repeats_zzzzzzzze++;
    const auto room = [] { return ((float *(__cdecl *)(uint32_t))0xbcdfd0)(0x400); };
    uint8_t *const grid = grid_known();
    if (x >= grid[ACROSS] - 1 || z >= grid[ALONG] - 1) return;
    float *const right_levels = room(), *const back_levels = room();
    const float *levels[3] = {right_levels, back_levels, nullptr};
    int32_t many[3];
    const Square own = {x, z}, right = {x + 1, z}, back = {x, z + 1};
    tell(0xafb160, self, right.x, right.z, &levels[0], &many[0]);
    tell(0xafb160, self, back.x, back.z, &levels[1], &many[1]);
    tell(0xafb160, self, own.x, own.z, &levels[2], &many[2]);
    const AtCorner own_right_front(x, z, 1), own_right_back(x, z, 3), own_left_back(x, z, 2);
    const AtCorner right_front(right.x, z, 0), right_back(right.x, z, 2), back_left(x, back.z, 0), back_right(x, back.z, 1);
    sides_of_edge(self, grid, {own, right, {own_right_front, right_front, own_right_back, right_back}, levels[2], levels[0], many[2], many[0], false}, is_counted, points, corners);
    sides_of_edge(self, grid, {own, back, {own_left_back, back_left, own_right_back, back_right}, levels[2], levels[1], many[2], many[1], true}, is_counted, points, corners);
    ((void(__cdecl *)(const void *))0xbce010)(levels[0]);
    ((void(__cdecl *)(const void *))0xbce010)(levels[1]);
}

// ---- 0xa48ca0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spot2 { float x, y; };
struct Shown { uint8_t unknown00[0xc]; const uint8_t *its; const Spot2 &size() const { return *(const Spot2 *)(its + 8); } };
void corner_shown() {   // five pictures about a place of their own, and one more over them while it is asked for
    g_repeats_zzzzzzzze++;
    enum : uint32_t { IS_ASKED = 0xfc, IS_ON = 0xfe, ONE_MORE = 0x114, ITS_PICTURE = 8 };
    static const struct { uint32_t picture; Spot2 at; } PICTURES[] = {{0x12fe4f8, {0, 663}}, {0x12fcb28, {32, 250}}, {0x12f9fd4, {90, 153}}, {0x13008bc, {135, 99}}, {0x1300f14, {314, 117}}};
    uint8_t *const self = at<uint8_t *>(0x1342900);
    const auto sized = [self](const Spot2 &size) { Spot2 its; return *tell<const Spot2 *>(0xa455d0, self, &its, &size); };
    const auto placed = [self](const Spot2 &at) { Spot2 its; return *tell<const Spot2 *>(0xa45310, self, &its, at.x, at.y); };
    const uint32_t white = 0xffffffff;
    const auto drawn = [&white](const Rect &on, const Shown *picture) { tell(0x6957f0, called<void *>(0x402f70), &on, picture, &white, 0u); };
    const Spot2 about = {295, 105}, off = sized(about);
    Rect on[5];
    uint32_t n = 0;
    for (const auto &its : PICTURES) {   // (each placed by its lower left corner)
        const Spot2 size = sized(at<const Shown *>(its.picture)->size()), at = placed(its.at);
        const float top = kept((Exact)at.y - size.y), right = kept((Exact)size.x + at.x);
        Rect &to = on[n++];
        to.left = kept((Exact)off.x + at.x), to.top = kept((Exact)off.y + top), to.right = kept((Exact)off.x + right), to.bottom = kept((Exact)off.y + at.y);
    }
    n = 0;
    for (const auto &its : PICTURES) drawn(on[n++], at<const Shown *>(its.picture));
    if (!self[IS_ON] || !self[IS_ASKED] || !in(self, ONE_MORE)) return;
    const auto picture = [self] { return in<const Shown *>(in<void *>(self, ONE_MORE), ITS_PICTURE); };
    const Spot2 at = placed({0, 74}), whole = picture()->size(), size = sized(whole);
    const float wide = kept((Exact)size.x * 0.75f), high = kept((Exact)size.y * 0.75f);
    Rect over;
    over.left = at.x, over.top = at.y, over.right = kept((Exact)at.x + wide), over.bottom = kept((Exact)at.y + high);
    drawn(over, picture());
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xafb740[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZE::WatersBetween", 0xafb740, first_0xafb740, (&waters_between), &g_repeats_zzzzzzzze);
static const uint8_t first_0xa48ca0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x7c, 0x56, 0x8b, 0x35, 0x00, 0x29};
REWRITE("RepeatsZZZZZZZZE::CornerShown", 0xa48ca0, first_0xa48ca0, (&corner_shown), &g_repeats_zzzzzzzze);
