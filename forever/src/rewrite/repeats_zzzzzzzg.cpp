// Water that runs in from the edge, a model's pieces drawn, the nearest guest there is a way to, a path to be built on from another, things lit and drawn by
// their looks, rings of water, a mender's next work, the next piece of a path, clothes chosen (tested by tools/equiv/tests/repeats_zzzzzzzg.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzg;

// ---- 0x95ad40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall water_run_in(void *self, const void *from) {   // {x, z, side, how high}: over each face that it reaches from there, until all is above it; whether any was dry
    g_repeats_zzzzzzzg++;
    struct Shore { uint32_t x, z; uint16_t side, unknown; float high; };
    struct Point { uint32_t unknown; float high; uint32_t more[2]; };
    struct Edge { uint32_t unknown; uint16_t one, other; uint32_t more[2]; };
    struct Face { uint16_t points[3], beyond; uint8_t unknown8[2], flags, side; uint32_t unknown0c; };
    struct Reached { uint16_t face, unknown; float high; };
    static_assert(sizeof(Point) == 0x10 && sizeof(Edge) == 0x10 && sizeof(Face) == 0x10 && sizeof(Reached) == 8);
    enum : uint32_t { POINTS = 0, EDGES = 8, MANY_EDGES = 0x10, FACES = 0x14, MANY_FACES = 0x1c, MANY = 0x133b4b8, ALL = 0x133b4c0, ROOM = 0x133b4c4, MORE = 0x200, NONE = 0xffff, IS_WET = 0x20 };
    enum Side : uint32_t { LEFT_SIDE, RIGHT_SIDE, FRONT_SIDE, BACK_SIDE };
    const Shore &shore = *(const Shore *)from;
    const uint8_t *const grid = grid_known();
    const uint32_t across = grid[ACROSS], along = grid[ALONG];
    uint32_t corner;   // (counted round the edge, two to each square)
    switch (shore.side) {
    case FRONT_SIDE: corner = (uint16_t)(shore.x * 2); break;
    case RIGHT_SIDE: corner = (uint16_t)(shore.z + across) * 2; break;
    case BACK_SIDE: corner = ((uint16_t)(across * 2 - shore.x) + along) * 2 - 2; break;
    case LEFT_SIDE: corner = (uint16_t)((along + across) * 2 - shore.z) * 2 - 2; break;
    default: corner = (uint32_t)(uintptr_t)from;
    }
    int32_t &many = at<int32_t>(MANY);
    const auto reached = [&many](uint16_t face, float high) {
        if (many >= at<int32_t>(ROOM)) tell(0x95a2c0, &at(ALL), many + MORE);
        Reached &its = at<Reached *>(ALL)[many];
        its.face = face;
        its.high = high;
        many++;
    };
    const auto edge_between = [self](uint32_t one, uint32_t other) -> uint16_t { return tell<uint16_t>(0x95a570, self, one, other); };
    const auto edge = [self](uint32_t i) -> const Edge & { return in<const Edge *>(self, EDGES)[i]; };
    const auto face = [self](uint32_t i) -> Face & { return in<Face *>(self, FACES)[i]; };
    const float high = shore.high;
    reached(edge(edge_between(corner, corner + 1)).one, high);
    bool is_any = false;
    while (many) {
        const Reached now = at<const Reached *>(ALL)[--many];
        Face &its = face(now.face);
        if (its.flags & IS_WET) continue;
        its.flags |= IS_WET;
        is_any = true;
        const auto is_below = [&](uint16_t point) { return in<const Point *>(self, POINTS)[point].high < now.high; };
        bool is_low[3];
        for (uint32_t k = 0; k < 3; k++) is_low[k] = is_below(its.points[k]);
        static const uint8_t SIDES[] = {1, 3, 2};
        for (uint32_t k = 0; k < 3; k++) {
            const uint32_t k_next = (k + 1) % 3;
            if (!is_low[k] && !is_low[k_next]) continue;
            const uint16_t over = edge_between(its.points[k], its.points[k_next]);
            uint16_t next = NONE;
            if (over < in<int32_t>(self, MANY_EDGES)) {
                next = edge(over).one;
                if (next == now.face) next = edge(over).other;
            }
            const int32_t many_faces = in<int32_t>(self, MANY_FACES);
            if (next < many_faces) {
                if (!(face(next).flags & IS_WET)) reached(next, now.high);
                continue;
            }
            if (its.side != SIDES[k] || its.beyond >= many_faces) continue;   // (where the land ends, what it is joined to)
            const Face &joined = face(its.beyond);
            if (joined.flags & IS_WET) continue;
            uint16_t one = NONE, other = NONE;
            switch (joined.side) {
            case 1: one = joined.points[0], other = joined.points[1]; break;
            case 2: one = joined.points[0], other = joined.points[2]; break;
            case 3: one = joined.points[1], other = joined.points[2]; break;
            }
            if (is_below(one) || is_below(other)) reached(joined.beyond, now.high);
        }
    }
    return is_any;
}

// ---- 0xccc720 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <uint32_t FUNCTION, class... A> const void *look_with(void *room, const A *...a) {   // (each of these takes sixteen, those that it does not use of no size)
    using Given = const void *;
    uint8_t none;
    Given all[16] = {a...};
    for (uint32_t i = sizeof...(a); i < 16; i++) all[i] = &none;
    return ((Given(__thiscall *)(void *, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given))FUNCTION)(
        room, all[0], all[1], all[2], all[3], all[4], all[5], all[6], all[7], all[8], all[9], all[10], all[11], all[12], all[13], all[14], all[15]);
}
void __fastcall pieces_drawn(void *self, void **const *pictures, uint8_t is_faded, float clear, int32_t colour) {   // those that do not move, then those that do
    g_repeats_zzzzzzzg++;
    struct Piece { uint32_t unknown[4]; uint32_t flags, style; };
    enum : uint32_t { MOVED = 0x38, ALL_MOVED = 0x3c, STILL = 0x44, ALL_STILL = 0x48, COLOURS = 0x1106e38, NO_EFFECTS = 0x13d0e34, IS_COLOURED = 0x8000, DRAWN_ONCE = 0x1400318, WITH = 0xac };
    struct Colours { uint32_t unknown[5]; void *const *all; int32_t many; void *any; };
    static_assert(offsetof(Colours, many) == 0x18);
    void *const device = at<void *>(SCREEN);
    const Matrix where = *of<const Matrix *>(0xcc6270, self);
    placed_as(device, OF_WORLD, &where);
    void *const body = *(void **)self;
    const auto made_ready = [&](void *const *picture, const Piece &piece) {
        const uint32_t its = of(0xcc1c60, *picture);
        if (piece.flags & IS_COLOURED) {
            const Colours &all = *at<const Colours *>(COLOURS);
            void *const which = colour >= 0 && colour < all.many ? all.all[colour] : all.any;
            const uint32_t no_effects = at(NO_EFFECTS);
            ask(device, WITH, of(0x465860, which), no_effects);
            return;
        }
        uint32_t room[16];
        const uint32_t style = piece.style, one = 1, other_one = 1;
        const void *look;
        if (is_faded) {
            const uint32_t white = (uint32_t)whole((Exact)clear * 255.0f) << 24 | 0xffffff;
            look = look_with<0x5bab50>(room, &style, &one, &other_one, &white);
        } else look = look_with<0x8534a0>(room, &style);
        ask(device, WITH, its, look);
        of(0xcd6480, &at(DRAWN_ONCE));
    };
    int32_t i = 0;
    for (; i < in<int32_t>(body, STILL); i++) {
        if (!pictures[i]) continue;
        const Piece *const piece = in<const Piece *const *>(body, ALL_STILL)[i];
        made_ready(pictures[i], *piece);
        of(0xccbbf0, (void *)piece);
    }
    const Matrix unmoved = UNMOVED;
    placed_as(device, OF_WORLD, &unmoved);
    void **const *const others = pictures + i;
    for (int32_t k = 0; k < in<int32_t>(body, MOVED); k++) {
        if (!others[k]) continue;
        made_ready(others[k], *in<const Piece *const *>(body, ALL_MOVED)[k]);
        ((void(__fastcall *)(void *, int32_t))0xccc5d0)(self, k);
    }
    placed_as(device, OF_WORLD, &unmoved);
}

// ---- 0x79b9f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *ways_kept() {
    enum : uint32_t { WAYS = 0x1309e20 };
    if (!at(WAYS)) {
        void *const room = memory(0x10);
        void *const made = room ? of<void *>(0x7e6ea0, room) : nullptr;
        at<void *>(WAYS) = made;
    }
    return at<void *>(WAYS);
}
void *square_on(const void *place) { return tell<void *>(0x71b370, map_kept(), place, 0u); }
struct Areas { uint8_t unknown[0x64]; int32_t across, along; const uint8_t *all; };
int32_t area_at(int32_t x, int32_t z) {   // (which of the keepers' areas it is in)
    enum : uint32_t { EACH_AREA = 0x18 };
    const Areas &its = *called<const Areas *>(0x491140);
    if (x < 0 || z < 0 || x >= its.across || z >= its.along) return -1;
    return *(const int32_t *)(its.all + (its.across * z + x) * EACH_AREA);
}
void *__fastcall nearest_to_go_to(const Place *from, void *where, float reach, uint32_t kinds, void *way_out, int32_t area) {   // of those within reach, and the way there; none when there is no way
    g_repeats_zzzzzzzg++;
    enum : uint32_t { MANY_BEGUN = 0x1306bcc, MANY_ENDED = 0x1306bd8, ALL = 0x1306bc8, FIRST = 0x1306be0, END = 0x1306be4, WHERE = 0x50, IS_TAKEN = 0xa8, KINDS = 0xb4, X = 0xb8, Z = 0xb9 };
    uint8_t *const grid = grid_there();
    void *const map = map_kept();
    Cell here{}, least, most;
    const void *const square = tell<void *>(0x71b370, map, from, 0u);
    if (!square) tell(0x8bcc90, grid, from->x, from->z, &here.x, &here.z);
    tell(0x8bcc90, grid, kept((Exact)from->x - reach), kept((Exact)from->z - reach), &least.x, &least.z);
    tell(0x8bcc90, grid, kept((Exact)from->x + reach), kept((Exact)from->z + reach), &most.x, &most.z);
    uint8_t *nearest = nullptr;
    float far_to = 1e8f;
    if (at(MANY_BEGUN) != at(MANY_ENDED))
        for (uint8_t **its = at<uint8_t **>(ALL) + at(FIRST); its < at<uint8_t **>(ALL) + at(END); its++) {
            uint8_t *const one = *its;
            if (!one || in(one, IS_TAKEN) || (kinds && !(in(one, KINDS) & kinds))) continue;
            const uint8_t x = one[X], z = one[Z];
            bool is_near = x >= least.x && x <= most.x && z >= least.z && z <= most.z;
            if (where && !tell<uint8_t>(0x7ae680, where, (uint32_t)x, (uint32_t)z)) is_near = false;
            if (area_at(x, z) != area || !is_near) continue;
            const Place &its_place = in<Place>(one, WHERE);
            const Exact far_off = root(squared<12>((Exact)its_place.x - from->x, (Exact)its_place.y - from->y, (Exact)its_place.z - from->z));
            const float its_far = kept(far_off);
            if (!(far_off < far_to)) continue;
            if (nearest && !(luck() < 0.75f)) continue;   // (not always the nearest)
            nearest = one;
            far_to = its_far;
        }
    if (!nearest) return nullptr;
    const Way way;
    const void *const its_square = tell<void *>(0x71b370, map, nearest + WHERE, 0u);
    Ends ends = {{square}, its_square, 0, 0, 0xff, 0, 0xffff, 0, {}};
    if (!square) ends.cell = here, ends.is_cell |= 2;
    if (!its_square) {
        const Cell its = {nearest[X], nearest[Z]};
        memcpy(&ends.to, &its, sizeof its);
        ends.is_cell |= 1;
    }
    if (!tell<uint8_t>(0x7e8ca0, ways_kept(), &ends, &way, 1u, 1.0f, 0.0f)) return nullptr;
    if (way_out) tell(0x7e5190, way_out, &way);
    return nearest;
}

// ---- 0x715170 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Joined : uint32_t { MEMBER_TILE = 0x13063bc, IS_RAISED = 0x1306224 };
struct Joint {   // where a path is joined to another
    uint8_t is_there, is_new, unknown02[2];
    int32_t a, b;
    uint32_t how;
    struct { uint32_t words[5]; } from;
    uint32_t bend, side;
    int32_t high;
    Joint() { in_place::reference_null(from.words); }
    Joint(const Joint &) = delete;
    ~Joint() { of(0x40f730, &from); }
};
static_assert(offsetof(Joint, from) == 0x10 && offsetof(Joint, high) == 0x2c);
void __fastcall path_joined_on(uint8_t *self) {   // how the path that is begun goes on from what the pointer is on
    g_repeats_zzzzzzzg++;
    enum : uint32_t { SIDES = 0x168, EACH_SIDE = 0xc, COLUMN = 0x160, ROW = 0x164, LAST = 0x1d8, SIDE = 0x228, BEND = 0x22c, ON = 0x23c, HANDLE_OBJECT = 0xc, PATH_PART = 0x13063f0 };
    enum How : uint32_t { LEVEL, UP_OR_DOWN, TO_OTHER };
    enum Bend : uint32_t { STRAIGHT, AS_IT_IS = 3 };
    struct Side { uint8_t is_met, unknown1[3]; int32_t high; uint32_t bend; };
    const auto on = [self] { return in<void *>(in<void *>(self, ON), HANDLE_OBJECT); };
    if (!on()) {
        of(0x714f30, self);
        return;
    }
    Joint joint;
    tell(0x7141a0, &joint, on());
    refers_to(&joint.from, of<void *>(0x7134c0, self));
    joint.is_new = 1;
    joint.side = in(self, SIDE);
    tell(0x713650, self, &joint);
    joint.bend = AS_IT_IS;
    void *const tile = part_of(self + ON, MEMBER_TILE);
    for (uint32_t k = 0; k < 4; k++) tell(0x713960, self + SIDES + k * EACH_SIDE, tile, k);
    const Side &its = in<const Side[]>(self, SIDES)[joint.side];
    if (its.is_met) {
        joint.high = its.high;
        joint.bend = its.bend;
        joint.how = !part_of(&joint.from.words[1], PATH_PART) ? TO_OTHER : joint.bend == AS_IT_IS ? LEVEL : UP_OR_DOWN;
    } else joint.is_there = 0;
    if (joint.bend != AS_IT_IS || in(self, BEND)) joint.bend = in(self, BEND);
    if (joint.how == LEVEL && joint.bend != AS_IT_IS) joint.how = UP_OR_DOWN;
    if (joint.is_there) {
        struct Heights { float all[4]; };
        const auto heights = [&](Heights &to, int32_t b, int32_t a) { tell(0x71da80, map_kept(), &to, b, a, joint.side); };
        const auto straightened = [&] {
            joint.bend = STRAIGHT;
            if (joint.how == LEVEL) joint.how = UP_OR_DOWN;
        };
        const auto is_raised = [] { return at<uint8_t>(IS_RAISED) != 0; };
        const auto apart = [](float one, float other) { return __builtin_fabsl((Exact)one - other); };
        if (joint.bend == AS_IT_IS) {
            float least, most;
            tell(0x8bcf80, grid_there(), joint.a, joint.b, &least, &most);
            if ((Exact)most - least > 2.0f && !is_raised()) straightened();
            else {
                Heights there, here;
                heights(there, joint.b, joint.a);
                heights(here, self[ROW], self[COLUMN]);
                const auto is_apart = [&](uint32_t k) {
                    return is_raised() ? (Exact)there.all[k] - here.all[k + 2] > 3.0f : apart(there.all[k], here.all[k + 2]) > 2.0f;
                };
                if (is_raised() ? is_apart(0) && is_apart(1) : is_apart(0) || is_apart(1)) straightened();
            }
        } else if (joint.bend == STRAIGHT) {
            const float level = (float)joint.high;
            Heights here;
            heights(here, joint.b, joint.a);
            if (apart(here.all[0], level) < 1.0f && apart(here.all[1], level) < 1.0f && apart(level, here.all[2]) < 2.0f && apart(level, here.all[3]) < 2.0f) {
                if (joint.how == UP_OR_DOWN) joint.how = LEVEL;
                else if (joint.how == TO_OTHER) joint.bend = AS_IT_IS;
            }
        }
        if (!tell<uint8_t>(0x713180, &joint, (uint32_t)at<uint8_t>(IS_RAISED))) tell(0x713f10, self, &joint);
    }
    if (!tell(0x713110, &joint, self + LAST)) {
        of(0x714f30, self);
        tell(0x714ce0, self + LAST, &joint);
        of(0x714e40, self);
    }
}

// ---- 0x855560 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Listed { Listed *next, *before; void *const *its; };
struct Chain {   // a list between its two ends, each half in the other
    Listed *first, *none;
    uint32_t unknown8;
    Listed *end, *last;
    void emptied() {
        first = (Listed *)&end;
        none = nullptr;
        last = (Listed *)this;
        end = nullptr;
    }
};
static_assert(offsetof(Chain, end) == 0xc && offsetof(Chain, last) == 0x10);
void __thiscall looks_drawn(uint8_t *self, uint8_t *scene) {   // what was put by to be drawn, those that look alike together
    g_repeats_zzzzzzzg++;
    enum : uint32_t { ORDERED = 0x24, OTHERS = 0x3c, ROOMS = 0x54, SORTS = 0xb0, TOGETHER = 0x140, MOST_TOGETHER = 0x144, AT_FIRST = 0x80 };
    enum Scene : uint32_t { ITS_LIGHT = 0, GROUPS = 4, MANY_GROUPS = 8, SEEN = 0x10, MANY_SEEN = 0x18, LIGHT_OF = 0x3c };
    enum : uint32_t { OPTIONS = 0x12f018c, HAS_LIGHTS = 0xb0, WEATHER = 0x1103b6c, GETS = 0x90, SETS = 0x94, DRAWN = 0x50, DRAWS_ON = 0x34 };
    struct Light { uint32_t kind, unknown4, colour; uint32_t unknown0c[7]; float near_by, far_by; struct { float x, y, z, by; } way; };
    static_assert(offsetof(Light, near_by) == 0x28 && sizeof(Light) == 0x40);
    struct Look { void *picture; uint32_t unknown04[15]; uint32_t style, unknown44, a, b, unknown50, c; void *listed; uint32_t unknown5c; };
    static_assert(offsetof(Look, style) == 0x40 && offsetof(Look, listed) == 0x58 && sizeof(Look) == 0x60);
    struct Group { uint8_t unknown[0x5c]; Look *all; uint32_t unknown60[2]; int32_t many; };
    static_assert(offsetof(Group, many) == 0x68);
    void *const device = at<void *>(SCREEN);
    Light before;
    bool is_lit = false;
    if (void *const thing = in<void *>(scene, ITS_LIGHT))
        if (at<uint8_t *>(OPTIONS)[HAS_LIGHTS]) {
            const uint32_t which = in(thing, LIGHT_OF);
            if (void *const light = tell<void *>(0x949210, called<void *>(0x436770), which)) {
                struct Weather { float red, green, blue, clear; uint32_t unknown[2]; float near_by, far_by; };
                ask(device, GETS, &before);
                const Weather &weather = *(const Weather *)(at<const uint8_t *>(WEATHER) + 0x110 + 0xc4);
                is_lit = true;
                Light now;
                tell(0x84d220, &now, &before);
                now.kind = 5;
                tell(0x912c20, light, &now.near_by, &now.far_by, 0u);
                now.near_by = kept((Exact)now.near_by * weather.near_by);
                now.far_by = kept((Exact)now.far_by * weather.far_by);
                struct { float red, green, blue, clear; } its;
                of(0x912a30, &its);
                const Exact red = (Exact)its.red * weather.red, clear = (Exact)its.clear * weather.clear;
                const float green = kept((Exact)its.green * weather.green), blue = kept((Exact)its.blue * weather.blue);
                now.way.x = 0, now.way.y = 1, now.way.z = 0;
                const auto part = [](Exact v) { return (uint32_t)whole(v * 255.0f); };
                now.colour = ((part(clear) << 8 | part(red)) << 8 | part(green)) << 8 | part(blue);
                now.way.by = -in<float>(light, 4);
                ask(device, DRAWN);
                ask(device, SETS, &now);
                ask(device, DRAWS_ON);
            }
        }
    for (int32_t i = 0; i < in<int32_t>(scene, MANY_GROUPS); i++) {
        Group &group = *in<Group **>(scene, GROUPS)[i];
        for (int32_t k = 0; k < group.many; k++) {
            Look *const look = &group.all[k];
            struct Entry { void *its; Listed link; };
            Entry *const entry = of<Entry *>(0x42c9a0, self + ROOMS);
            entry->its = look;
            look->listed = entry;
            Listed *const last = in<Chain>(self, ORDERED).last;
            entry->link.next = last->next;
            last->next->before = &entry->link;
            entry->link.before = last;
            last->next = &entry->link;
        }
        group.many = 0;
    }
    const auto first = [self] { return in<Chain>(self, ORDERED).first; };
    if (first()->next) {
        const int32_t many_seen = in<int32_t>(scene, MANY_SEEN);
        if (many_seen > 0) tell(0x80ce90, self + SORTS, scene + SEEN, many_seen, self + OTHERS, self + ROOMS);
        tell(0x42ca70, self + ROOMS, self + ORDERED, self + OTHERS);
        const auto together = [self]() -> const Look **& { return in<const Look **>(self, TOGETHER); };
        int32_t &most = in<int32_t>(self, MOST_TOGETHER);
        if (most < (int32_t)AT_FIRST) {
            if (together()) {
                freed(together());
                together() = nullptr;
            }
            together() = (const Look **)room_for_many(AT_FIRST * sizeof(void *));
            most = AT_FIRST;
        }
        const auto look_of = [](const Listed *listed) { return (const Look *)*listed->its; };
        const auto is_alike = [](const Look &a, const Look &b) { return a.style == b.style && a.a == b.a && a.b == b.b && a.c == b.c && (a.style || a.picture == b.picture); };
        const Listed *now = first();
        const Look *last = look_of(now);
        together()[0] = last;
        int32_t many = 1;
        for (now = now->next; now && now->next; now = now->next) {
            const Look *const look = look_of(now);
            if (is_alike(*look, *last)) {
                if (many >= most) tell(0x84e370, self + TOGETHER, many * 2);
                together()[many++] = look;
            } else {
                tell(0x854820, self, many);
                many = 1;
                together()[0] = look;
            }
            last = look;
        }
        tell(0x854820, self, many);
    }
    in<Chain>(self, ORDERED).emptied();
    in<Chain>(self, OTHERS).emptied();
    of(0x42bf10, self + ROOMS);
    in(scene, MANY_SEEN) = 0;
    if (is_lit) {
        ask(device, DRAWN);
        ask(device, SETS, &before);
        ask(device, DRAWS_ON);
    }
}

// ---- 0xafb2d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall waters_of_square(uint8_t *self, int32_t x, int32_t z, uint8_t is_counted, int32_t *points, int32_t *corners) {   // each that lies under it, from above and from below; or how many points they take
    g_repeats_zzzzzzzg++;
    struct Point { Place is, faces; uint32_t colour; float u, v; };
    static_assert(sizeof(Point) == 0x24);
    enum : uint32_t { POINTS = 0x4c, CORNERS = 0x50, MANY_POINTS = 0x54, MANY_CORNERS = 0x58, TILES = 0x24, EACH_TILE = 0x18 };
    const float OVER = 0.00400000019f, HALF_OVER = 0.00200000009f;
    const float *levels = nullptr;
    int32_t many;
    tell(0xafb160, self, x, z, &levels, &many);
    uint8_t *const grid = grid_known();
    const float *const land = (const float *)(in<const uint8_t *>(grid, TILES) + (grid[ACROSS] * (uint8_t)z + x) * EACH_TILE);
    float lowest = land[0];
    for (uint32_t k = 1; k < 4; k++)
        if (lowest > land[k]) lowest = land[k];
    const float least = kept((Exact)lowest - 0.0500000007f);
    for (int32_t i = 0; i < many; i++) {
        if (!(levels[i] < least)) return;
        if (is_counted) {
            *points += 4, *corners += 6;
            continue;
        }
        const float wide_is = in<float>(grid, WIDE), deep_is = in<float>(grid, DEEP);
        const Place from = {kept((Exact)x * wide_is + in<float>(grid, LEFT) - HALF_OVER), levels[i], kept((Exact)z * deep_is + in<float>(grid, FRONT) - HALF_OVER)};
        of(0xafb0a0, self);
        static const uint8_t FROM_ABOVE[] = {0, 2, 1, 2, 3, 1}, FROM_BELOW[] = {0, 1, 2, 2, 1, 3};
        const bool is_above = !(i & 1);
        for (const uint8_t corner : is_above ? FROM_ABOVE : FROM_BELOW) {
            in<uint16_t *>(self, CORNERS)[in(self, MANY_CORNERS)] = (uint16_t)(in<uint16_t>(self, MANY_POINTS) + corner);
            in(self, MANY_CORNERS)++;
        }
        const Place faces = {0, is_above ? 1.0f : -1.0f, 0};
        uint32_t colour;
        tell(0xafa0e0, self, x, z, levels[i], &colour);
        const float far_x = kept((Exact)wide_is + OVER + from.x), far_z = kept((Exact)deep_is + OVER + from.z), last_z = kept((Exact)kept((Exact)deep_is + OVER) + from.z);
        const auto put_in = [&](float at_x, float at_z, float u, float v) {
            Point &its = in<Point *>(self, POINTS)[in(self, MANY_POINTS)++];
            its = {{at_x, from.y, at_z}, faces, colour, u, v};
        };
        put_in(from.x, from.z, 0, 0);
        put_in(far_x, from.z, 0, 1);
        put_in(from.x, far_z, 1, 0);
        put_in(far_x, last_z, 1, 1);
    }
}

// ---- 0x7a1970 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *works_part(void *object) { return part_in(object, 0x12f4f30); }
void __fastcall work_looked_for(uint8_t *self) {   // what the ride beside them needs first, then what they were sent to, those that they cannot get to taken from the list
    g_repeats_zzzzzzzg++;
    enum : uint32_t { WHERE = 0x80, STATE = 0x190, DOES = 0x408, WORKS = 0x540, GATE_PART = 0x13063a0, GATE = 0x140, RIDE_HANDLE = 0x1c0, HANDLE_OBJECT = 0xc };
    enum Does : uint32_t { INSPECTS = 1, MENDS = 2 };
    enum Gate : uint32_t { STANDS_AT = 0x30, IS_BROKEN = 0x3c, IS_TO_INSPECT = 0x40, WHO_IS_THERE = 0x54 };
    struct Work { uint32_t unknown0; uint8_t *to; uint32_t unknown08[4]; uint8_t *what; uint32_t unknown1c[3]; uint32_t does; };
    static_assert(offsetof(Work, what) == 0x18 && offsetof(Work, does) == 0x28);
    struct Node { Node *next, *before; Work *its; };
    const auto idles = [self] { of(0x7ec830, self); };
    const auto is_ride_tended = [&]() -> bool {
        const Bits here = in<Bits>(self, WHERE);
        void *const square = square_on(&here);
        if (!square) return false;
        void *const gate_part = part_in(square, GATE_PART);
        if (!gate_part) return false;
        void *const entrance = of<void *>(0x7291a0, gate_part);
        uint8_t *const ride = entrance ? of<uint8_t *>(0x735fd0, entrance) : nullptr;
        if (!ride) return false;
        void *const gate = ride + GATE;
        uint32_t needs = 0;
        if (ask<uint8_t>(gate, IS_BROKEN) && in(self, DOES) & MENDS) needs = MENDS;
        if (ask<uint8_t>(gate, IS_TO_INSPECT) && in(self, DOES) & INSPECTS) needs |= INSPECTS;
        if (void *const other = ask<void *>(gate, WHO_IS_THERE)) {
            if (of<void *>(0x436660, in<void *>(in<void *>(other, RIDE_HANDLE), HANDLE_OBJECT)) == ride) {
                const uint32_t state = in(other, STATE);
                if ((state >= 0x10 && state <= 0x12) || (state >= 0x15 && state <= 0x17) || state == 0xe) return false;
            }
            tell(0x7a0b50, other, gate);
        }
        if (!needs) return false;
        void *const works = works_part(ride);
        return tell<uint8_t>(0x7a13c0, self, works, needs, 1u, works) != 0;
    };
    if (is_ride_tended()) return;
    const uint32_t state = in(self, STATE);
    const bool is_free = !state || state == 4 || state == 0xe || state == 0xf || state == 0x13 || state == 0x14;
    Node *node = is_free ? in<Node *>(self, WORKS) : nullptr;
    if (!node || !node->next) return idles();
    const auto is_taken = [&](Work *work) {
        void *const what = part_of(&work->what, 0x12f4f30), *const to = part_of(&work->to, 0x12f4f30);
        if (!what || !to) return false;
        if (!(work->does & INSPECTS && ask<uint8_t>(what, IS_TO_INSPECT)) && !(work->does & MENDS && ask<uint8_t>(what, IS_BROKEN))) return false;
        struct { Place is; uint32_t w; } there;
        there.w = NO_NUMBER;
        bool is_far = !ask<uint8_t>(to, STANDS_AT, &there, 1u);
        const Bits here = in<Bits>(self, WHERE);
        const void *const from_square = square_on(&here), *const to_square = square_on(&there);
        if (!from_square || !to_square) is_far = true;
        const Ends ends = {{from_square}, to_square, 0, 0, 0xff, 0, 0xffff, 0, {}};
        const Way way;
        return !is_far && tell<uint8_t>(0x7e8ca0, ways_kept(), &ends, &way, 1u, 1.0f, 0.5f) && tell<uint8_t>(0x7a0930, self, work);
    };
    while (node) {
        Node *const next = node->next && node->next->next ? node->next : nullptr;
        if (is_taken(node->its)) return;
        unlink((::Node *)node);
        if (Work *const work = node->its) {
            reference_gone(work, 0x14);
            reference_gone(work, 0);
            destroyed(work);
        }
        destroyed(node);
        node = next;
    }
    idles();
}

// ---- 0x717400 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall path_goes_on(uint8_t *self) {   // the next piece of it, as steep as the pointer is above it; what was shown before is ended
    g_repeats_zzzzzzzg++;
    enum : uint32_t { MOVED_X = 0x154, MOVED_Z = 0x158, POINTED_Y = 0x15c, ON = 0x214, SHOWN = 0x224, FLAGS = 0x24c, IS_AS_BEFORE = 1, HANDLE_OBJECT = 0xc, HIGH_PART = 0x130638c, ITS_HIGH = 0xa4, TILE_X = 0x88, TILE_Z = 0x89, GOES_TO = 0x8d, NEW_HIGH = 0x12f56d8, PRICES = 0x1305dd8 };
    enum Tile : uint32_t { HIGH_AT = 0x1c, SLOPE = 0x30 };
    static const int32_t RISES[] = {0, 2, -2, 0, 1, -1};
    const auto on = [self] { return in<void *>(in<void *>(self, ON), HANDLE_OBJECT); };
    void *&shown_now = in<void *>(self, SHOWN);
    void *made = nullptr;
    if (on()) {
        uint8_t *const grid = grid_there();
        uint8_t *const tile = part_of(self + ON, MEMBER_TILE);
        const float wide_is = in<float>(grid, WIDE), deep_is = in<float>(grid, DEEP);
        const float x = kept(((Exact)tile[TILE_X] + in<float>(self, MOVED_X)) * wide_is + in<float>(grid, LEFT));
        const float z = kept(((Exact)tile[TILE_Z] + in<float>(self, MOVED_Z)) * deep_is + in<float>(grid, FRONT));
        const float high = ask<float>(tile, HIGH_AT, x, z);
        void *const high_part = part_in(tile, HIGH_PART);
        int32_t new_high = high_part ? in<int32_t>(high_part, ITS_HIGH) : whole(high);
        const auto slope = [tile] { return ask<uint32_t>(tile, SLOPE); };
        const uint32_t its_slope = slope();
        if (its_slope <= 5) new_high += RISES[its_slope];
        struct { Place is; uint32_t w; } by;
        by.w = NO_NUMBER;
        if (!(self[FLAGS] & IS_AS_BEFORE)) {
            const float MOST = 2, LEAST = -2, off = kept((Exact)high - in<float>(self, POINTED_Y)), some = off > MOST ? MOST : off;
            by.is = {0, some >= LEAST ? some : LEAST, 0};
        } else {
            const uint32_t as_before = slope();
            if (as_before <= 5) by.is = {0, (float)RISES[as_before], 0};
        }
        switch (tile[GOES_TO]) {
        case 0: by.is.x = -wide_is; break;
        case 1: by.is.x = wide_is; break;
        case 2: by.is.z = -deep_is; break;
        case 3: by.is.z = deep_is; break;
        }
        Joint joint;
        tell(0x7141a0, &joint, on());
        joint.is_new = 0;
        of(0x714f30, self);
        void *const kind = of<void *>(0x713c40, &joint);
        if (!shown_now) of(0x7136d0, self);
        if (shown_now) tell(0x6c2e80, shown_now, kind);
        if (of<uint8_t>(0x7140a0, self)) {
            void *const prices = at<void *>(PRICES);
            at<int32_t>(NEW_HIGH) = new_high;
            tell(0x6bce00, prices ? prices : called<void *>(0x6c1da0), kind, 3u, 0u, 0u);
            made = tell<void *>(0x713240, &joint, (uint32_t)at<uint8_t>(IS_RAISED));
            tell(0x7162e0, self, made);
            tell(0x713880, self, &by);
            of(0x713560, self);
        }
    }
    if (made) tell(0x717050, self, made);
    deleted(shown_now);
    shown_now = nullptr;
    return made;
}

// ---- 0x74e710 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Clothes {   // what someone wears, by name
    TextBlock *name;
    uint32_t kind, sex;
    TextBlock *parts[5];
    uint32_t unknown20[5];
    uint32_t colours[6];
    int32_t which;
};
static_assert(offsetof(Clothes, parts) == 0xc && offsetof(Clothes, colours) == 0x34 && offsetof(Clothes, which) == 0x4c);
void __thiscall clothes_shown(uint8_t *self, Clothes *clothes) {   // in the window where they are chosen (none: nobody's)
    g_repeats_zzzzzzzg++;
    enum : uint32_t { CHOSEN = 0xe4, BODIES = 0xec, MANY_BODIES = 0xf0, FIGURE = 0xf8, BODY_LIST = 0x10c, PART_LISTS = 0x14c, COLOUR_LISTS = 0x154, EACH_LIST = 0x4c, MODEL = 0x3ec, NAMES = 0x3f4, NAME = 0x400, FROM = 0x454, VIEW = 0x47c, MANY_PARTS = 5, MANY_COLOURS = 6, HAS_CHANGED = 0xe4 };
    enum Others : uint32_t { FIGURE_WEARS = 0x124, LIST_IS_AT = 0xd8, MODEL_WEARS = 0xf8, MODEL_PARTS = 0xd94, MODEL_MANY = 0xd9c, NAMES_LIST = 0x104, MANY_NAMES = 0x274, TEXT_MADE = 0x4027f0, TEXT_ENDED = 0x4012e0 };
    struct Body { uint32_t kind, sex; float high; uint32_t unknown; };
    struct Kind { uint8_t unknown[0x18]; const char *name; };
    static_assert(sizeof(Body) == 0x10 && sizeof(Kind) == 0x1c);
    const auto model = [self] { return in<void *>(self, MODEL); };
    const auto all_taken_off = [](void *its) {
        if (in<void *>(its, MODEL_WEARS))
            for (uint32_t k = 0; k < MANY_PARTS; k++) tell(0x746390, its, k);
    };
    const auto colour_list = [self](uint32_t k) { return in<void *>(self, COLOUR_LISTS + k * EACH_LIST); };
    in<Clothes *>(self, CHOSEN) = clothes;
    if (!clothes) {
        in(in<void *>(self, FIGURE), FIGURE_WEARS) = 0;
        void *const its = model();
        all_taken_off(its);
        in(its, MODEL_WEARS) = 0;
        of(0x7469d0, its);
        for (uint32_t k = 0; k < MANY_COLOURS; k++) tell(0x69e940, colour_list(k), 0u);
        ask(self, HAS_CHANGED);
        return;
    }
    text_shared(in<TextBlock *>(self, NAME), clothes->name);
    in<Clothes *>(in<void *>(self, FIGURE), FIGURE_WEARS) = clothes;
    const auto bodies = [self] { return in<const Body *>(self, BODIES); };
    int32_t body = 0;
    for (int32_t i = 0; i < in<int32_t>(self, MANY_BODIES); i++)
        if (bodies()[i].kind == clothes->kind && bodies()[i].sex == clothes->sex) {
            body = i;
            break;
        }
    {
        void *const its = model();
        all_taken_off(its);
        in<Clothes *>(its, MODEL_WEARS) = clothes;
        for (uint32_t k = 0; k < MANY_PARTS; k++) tell(0x745730, its, k);
        of(0x7469d0, its);
    }
    struct View { uint32_t from; float high, other_high; };
    View &view = in<View>(self, VIEW);
    const float high_is = bodies()[body].high;
    view = {in(self, FROM), high_is, high_is};
    tell(0x7455f0, model(), kept((Exact)high_is * 0.75f), kept((Exact)high_is * 0.449999988f));
    TextBlock *wears[MANY_PARTS];
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(wears, 4, MANY_PARTS, TEXT_MADE, TEXT_ENDED);
    for (uint32_t k = 0; k < MANY_PARTS; k++) text_shared(wears[k], clothes->parts[k]);
    in<int32_t>(in<void *>(self, BODY_LIST), LIST_IS_AT) = body;
    const Body &its_body = bodies()[body];
    tell(0x74dc30, self, its_body.kind, its_body.sex, in((void *)&its_body, 8), 1u);
    const auto named = [](const char *name) { return name ? wide_text(name) : no_wide_text(); };
    for (uint32_t k = 0; k < MANY_PARTS; k++) {
        const auto kinds = [&] { return in<const Kind *>(model(), MODEL_PARTS + k * 0x10); };
        const auto many = [&] { return in<int32_t>(model(), MODEL_MANY + k * 0x10); };
        int32_t &chosen = in<int32_t>(self, PART_LISTS + k * EACH_LIST);
        int32_t i = 0;
        for (; i < many(); i++) {
            const Text name(named(kinds()[i].name));
            if (tell<int32_t>(0xbce970, &wears[k], &name.block)) continue;
            chosen = i;
            break;
        }
        if (i == many()) {   // (what there is none of any more is made the first that there is)
            const char *const first = kinds()[0].name;
            let_go(clothes->parts[k]);
            clothes->parts[k] = named(first);
            chosen = 0;
        }
        tell(0x745e40, self, k, 1u);
    }
    for (uint32_t k = 0; k < MANY_COLOURS; k++) tell(0x69e940, colour_list(k), &clothes->colours[k]);
    uint8_t *const names = in<uint8_t *>(self, NAMES);
    if (clothes->which >= 0 && clothes->which < in<int32_t>(names, MANY_NAMES)) tell(0x6a0040, names + NAMES_LIST, clothes->which);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(wears, 4, MANY_PARTS, TEXT_ENDED);
    ask(self, HAS_CHANGED);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x95ad40[] = {0x83, 0xec, 0x10, 0x53, 0x56, 0x32, 0xdb, 0x57, 0x8b, 0xf1, 0x88, 0x5c, 0x24, 0x0f};
REWRITE("RepeatsZZZZZZZG::WaterRunIn", 0x95ad40, first_0x95ad40, (&water_run_in), &g_repeats_zzzzzzzg);
static const uint8_t first_0xccc720[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZG::PiecesDrawn", 0xccc720, first_0xccc720, (&pieces_drawn), &g_repeats_zzzzzzzg);
static const uint8_t first_0x79b9f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x69, 0x54, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZG::NearestToGoTo", 0x79b9f0, first_0x79b9f0, (&nearest_to_go_to), &g_repeats_zzzzzzzg);
static const uint8_t first_0x715170[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x89, 0xb7, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZG::PathJoinedOn", 0x715170, first_0x715170, (&path_joined_on), &g_repeats_zzzzzzzg);
static const uint8_t first_0x855560[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZG::LooksDrawn", 0x855560, first_0x855560, (&looks_drawn), &g_repeats_zzzzzzzg);
static const uint8_t first_0xafb2d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x8b, 0x55};
REWRITE("RepeatsZZZZZZZG::WatersOfSquare", 0xafb2d0, first_0xafb2d0, (&waters_of_square), &g_repeats_zzzzzzzg);
static const uint8_t first_0x7a1970[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x0c, 0x5a, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZG::WorkLookedFor", 0x7a1970, first_0x7a1970, (&work_looked_for), &g_repeats_zzzzzzzg);
static const uint8_t first_0x717400[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x53, 0xb8, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZG::PathGoesOn", 0x717400, first_0x717400, (&path_goes_on), &g_repeats_zzzzzzzg);
static const uint8_t first_0x74e710[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xb1, 0xf4, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZG::ClothesShown", 0x74e710, first_0x74e710, (&clothes_shown), &g_repeats_zzzzzzzg);
