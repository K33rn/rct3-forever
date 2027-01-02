// More of the larger ones: a shape's joints and edges drawn to be looked at, the camera on someone else, the marks on squares of the land, a stretch of
// track tried by a car, what is shot flying.
#include "in_place_call.h"
#include "whereabouts.h"

namespace {
volatile long g_repeats_zzzzzzzzzzk;

// ---- what some of the below share ----
enum : uint32_t { SQUARES = 0x24, SQUARES_A_UNIT = 0x1c };
struct LandSquare { float corners[4]; uint8_t unknown10[2], flags, unknown13[5]; };
static_assert(sizeof(LandSquare) == 0x18);
LandSquare &square_of(uint8_t *grid, uint8_t column, uint8_t row) { return in<LandSquare *>(grid, SQUARES)[row * grid[ACROSS] + column]; }
// how high the land is, far below where there is none (past the line between its two triangles the three parts are summed in either order)
template <bool IS_LAST_FIRST> Exact land_height(uint8_t *grid, float x, float z) {
    const float across = kept(((Exact)x - in<float>(grid, LEFT)) * in<float>(grid, SQUARES_A_UNIT));
    const float along = kept(((Exact)z - in<float>(grid, FRONT)) * in<float>(grid, SQUARES_A_UNIT + 4));
    const float first_across = kept(below(across)), first_along = kept(below(along));
    const int32_t column = whole(first_across), row = whole(first_along);
    if (column < 0 || row < 0 || column >= grid[ACROSS] || row >= grid[ALONG]) return -32768.0f;
    const float *const h = square_of(grid, (uint8_t)column, (uint8_t)row).corners;
    const Exact u = (Exact)across - first_across, v = (Exact)along - first_along, both = u + v;
    if (both <= 1.0f) return ((1.0f - both) * h[0] + u * h[1]) + v * h[2];
    const Exact last = (both - 1.0f) * h[3], third = (1.0f - u) * h[2], second = (1.0f - v) * h[1];
    return IS_LAST_FIRST ? (last + third) + second : (third + second) + last;
}
float middle_of(uint8_t *grid, int32_t square, uint32_t size, uint32_t from) { return kept(((Exact)square + 0.5f) * in<float>(grid, size) + in<float>(grid, from)); }

// ---- 0x926780 ----
// What a shape is made of drawn over it, as is asked: its two ends always, then where it goes, its joints, its edges or its boxes.
struct Colour {
    uint32_t its;
    Colour(float red, float green, float blue, float alpha) { tell(0x402c40, this, red, green, blue, alpha); }
};
struct Edge { float x0, z0, x1, z1, y; };
struct Outline { Edge *edges; uint32_t unknown4; int32_t edges_many; uint8_t *joints; uint32_t unknown10; int32_t joints_many; uint8_t *ends; uint32_t unknown1c; int32_t ends_many; };
struct Numbers {   // written beside things
    uint8_t its[0x60];
    Numbers() { of(0x449580, this); }
    ~Numbers() {
        of(0x44ac40, this);
        of(0x44b890, this);
    }
    void add(int32_t number, const void *place) { tell(0x44a200, this, number, place); }
};
void __fastcall shape_looked_at(uint8_t *self) {
    g_repeats_zzzzzzzzzzk++;
    enum At : uint32_t { WHAT = 0x310, IS_ASKED = 0x315, FROM = 0x328, TO = 0x32c, BOXES = 0x334, MORE_BOXES = 0x340, AHEAD = 0x380, BEGINS = 0x390, FIRST_WAY = 0x3a0, SECOND_WAY = 0x3b0, LEFT_END = 0x3d0, RIGHT_END = 0x3e0, ITS_PLACE = 0x10, ITS_OUTLINE = 0x20 };
    enum What : uint32_t { WAYS = 1, JOINTS = 4, EDGES = 5, BOXED = 6, BOXED_TOO = 8 };
    enum : uint32_t { LOOKED_AT = 0x1103b9c, LINES = 0x481560, DOT = 0x482160, LINE = 0x481620, BOX_SHOWN = 0x474580, WHITE = 0xffffffff, PURPLE = 0xffff00ff, RED = 0xffff0000 };
    if (!at(LOOKED_AT) || !self[IS_ASKED]) return;
    const auto dot = [](const void *place, float size, const void *colour) { tell(DOT, called<void *>(LINES), place, size, colour); };
    const auto line = [](const void *from, const void *to, uint32_t colour, uint32_t other) { tell(LINE, called<void *>(LINES), from, to, colour, other); };
    const float small = 0.25f, large = 0.5f;
    const auto white = [] { return Colour(1, 1, 1, 1); };
    { const Colour green(0, 1, 0, 1); dot(self + LEFT_END, large, &green); }
    { const Colour red(1, 0, 0, 1); dot(self + RIGHT_END, large, &red); }
    const auto shape = [self](uint32_t which) { return in<uint8_t *>(self, which); };
    const auto outline = [shape](uint32_t which) -> const Outline & { return *in<const Outline *>(shape(which), ITS_OUTLINE); };
    const auto place_of = [shape](uint32_t which) { return in<Bits>(shape(which), ITS_PLACE); };
    { const Bits from = place_of(FROM); const Colour yellow(1, 1, 0, 1); dot(&from, large, &yellow); }
    { const Bits to = place_of(TO); const Colour pink(1, 0, 1, 1); dot(&to, large, &pink); }
    const auto boxes = [self](uint32_t from) { for (uint32_t i = 0; i < 3; i++) of(BOX_SHOWN, in<void *>(self, from + i * 4)); };
    switch (in(self, WHAT)) {
    case WAYS: {
        { const Colour its = white(); dot(self + AHEAD, large, &its); }
        const Place &begins = in<Place>(self, BEGINS);
        { const Colour its = white(); dot(&begins, large, &its); }
        const auto way = [&](uint32_t which, const Colour &colour) {
            const Colour from = white();
            const Place &by = in<Place>(self, which);
            const Place to = {kept((Exact)by.x + begins.x), kept((Exact)by.y + begins.y), kept((Exact)by.z + begins.z)};
            line(&begins, &to, from.its, colour.its);
        };
        way(FIRST_WAY, Colour(0, 0, 1, 1));
        way(SECOND_WAY, Colour(1, 0, 0, 1));
        break;
    }
    case JOINTS: {
        Numbers numbers;
        for (int32_t i = 0; i < outline(FROM).joints_many; i++) {
            uint8_t *const joint = outline(FROM).joints + i * 0x10;
            { const Colour yellow(1, 1, 0, 1); dot(joint, small, &yellow); }
            numbers.add(i, outline(FROM).joints + i * 0x10);
        }
        const uint32_t white_too = WHITE, purple = PURPLE;
        for (int32_t i = 0; i < outline(FROM).ends_many; i++) dot(outline(FROM).ends + i * 0x10, small, &white_too);
        for (int32_t i = 0; i < outline(TO).joints_many; i++) dot(outline(TO).joints + i * 0x10, small, &purple);
        for (int32_t i = 0; i < outline(TO).ends_many; i++) dot(outline(TO).ends + i * 0x10, small, &white_too);
        break;
    }
    case EDGES: {
        Numbers numbers;
        const auto edge = [&](uint32_t which, int32_t i, Place *ends) {   // (the first larger than the rest)
            const Edge &its = outline(which).edges[i];
            ends[0] = {its.x0, its.y, its.z0}, ends[1] = {its.x1, its.y, its.z1};
        };
        Place ends[2];
        for (int32_t i = 0; i < outline(FROM).edges_many; i++) {
            edge(FROM, i, ends);
            const Colour its = i ? Colour(1, 0.5f, 0, 1) : white();
            dot(&ends[0], i ? small : large, &its);
            const Colour yellow(1, 1, 0, 1), from = white();
            line(&ends[0], &ends[1], from.its, yellow.its);
            const float x = kept((Exact)ends[1].x + ends[0].x), y = kept((Exact)ends[1].y + ends[0].y);
            const Place middle = {kept((Exact)x * 0.5f), kept((Exact)y * 0.5f), kept(((Exact)ends[1].z + ends[0].z) * 0.5f)};
            numbers.add(i, &middle);
        }
        for (int32_t i = 0; i < outline(TO).edges_many; i++) {
            edge(TO, i, ends);
            const Colour its = i ? Colour(1, 0, 0.5f, 1) : white();
            dot(&ends[0], i ? small : large, &its);
            line(&ends[0], &ends[1], WHITE, RED);
        }
        break;
    }
    case BOXED: boxes(BOXES); break;
    case BOXED_TOO: boxes(MORE_BOXES); break;
    }
}

// ---- 0x7b1ba0 ----
// The camera at someone's shoulder given someone else (or no one): where it is to begin from when it was at one of the park's gates, a wave, and the view
// begun anew.
void __thiscall followed(uint8_t *self, uint8_t *who) {
    g_repeats_zzzzzzzzzzk++;
    enum At : uint32_t { EYE = 0x120, MOVES = 0x130, WHO = 0x134, IS_BEGUN = 0x148, HIGH = 0x14c, POINTER = 0x154, IS_VISITOR = 0x176 };
    enum Of : uint32_t { ITS_PLACE = 0x80, WHAT_IT_DOES = 0xb8, SINCE = 0xbc, COLUMN = 0x120, ROW = 0x121, KIND = 0x190, WAITS = 0x1a4, IS_OTHER = 0x3d4, SPEAKS = 0xc8, DOES = 0xe0 };
    enum : uint32_t { VISITOR = 0x13064a0, MOVES_MADE = 0x7e4940, MOVES_ENDED = 0x7e4180, MOVES_BEGUN = 0x7e4140, MOVES_TO = 0x7e4030, VIEW = 0x7b0750, VIEW_BEGUN = 0x7b1750, AREAS = 0x491140, AREA = 0xb99d60, AREA_MIDDLE = 0xb99db0 };
    enum : uint32_t { GATES_MANY = 0x708960, GATE = 0x708970, WAYS_OF = 0x7089e0, LOOKS_OF = 0x833850, LOOKS = 0xac, PLACE_OF = 0x726930, GAME = 0x12f83f0, SCREEN = 0xdc, EYES_AT = 0x7b05e0, BEGINS_TO = 0x7cd220 };
    enum Does : uint32_t { WAVES = 0x47, WAITS_THERE = 0x48, LOOKS_ROUND = 0x49 };
    const auto before = [self] { return (uint8_t *)find_interface(in<uint8_t *>(self, WHO + 4), (const int32_t *)PERSON); };
    if (who && !in(self, MOVES)) {
        void *const moves = memory(0xd0);
        in<void *>(self, MOVES) = moves ? of<void *>(MOVES_MADE, moves) : nullptr;
    }
    uint8_t *const was = before();
    if (was == who) return;
    if (was) {
        const auto begins_at = [self](uint8_t *view, float x, Exact high, float z) {
            in<float>(view, ITS_PLACE + 4) = kept(high + 3.0f);
            in<float>(view, ITS_PLACE) = x;
            in<float>(view, ITS_PLACE + 8) = z;
            self[IS_BEGUN] = 1;
        };
        bool is_there = self[IS_BEGUN];
        if (self[IS_VISITOR]) {
            uint8_t column, row;
            const uint32_t area = of(AREA, called<void *>(AREAS));
            is_there = tell<uint8_t>(AREA_MIDDLE, called<void *>(AREAS), area, &column, &row);
            if (is_there) {
                uint8_t *const view = of<uint8_t *>(VIEW, self), *const grid = grid_there();
                const float z = middle_of(grid, row, DEEP, FRONT), x = middle_of(grid, column, WIDE, LEFT);
                begins_at(view, x, land_height<true>(grid, x, z), z);
            }
        } else if (!is_there) {
            for (int32_t i = 0; i < called<int32_t>(GATES_MANY); i++) {
                static const uint8_t BY_LOOKS[] = {0x70, 0x68, 0x6c, 0x64};
                void *const gate = of<void *>(GATE, (void *)i);
                uint8_t *const ways = of<uint8_t *>(WAYS_OF, gate);
                const uint32_t looks = in(of<void *>(LOOKS_OF, gate), LOOKS);
                void *const way = looks < 4 ? in<void *>(ways, BY_LOOKS[looks]) : nullptr;
                if (!way) continue;
                uint8_t *const view = of<uint8_t *>(VIEW, self);
                Place room;
                const Place &place = *tell<const Place *>(PLACE_OF, way, &room);
                begins_at(view, place.x, place.y, place.z);
                is_there = true;
                break;
            }
        }
        if (is_there) of(VIEW_BEGUN, self);
        deleted(before());
    }
    forget(self + WHO);
    refer(self + WHO, of<uint8_t *>(0x805700, who));
    self[IS_VISITOR] = who && part_in(who, VISITOR);
    if (!who) {
        if (void *const moves = in<void *>(self, MOVES)) of(MOVES_ENDED, moves);
        return;
    }
    // (what it does is said with no one and nothing to do it to)
    const float chance = kept(called<Exact>(0x475180) * 3.0f);
    const int32_t which = whole(kept(below(chance)));
    uint32_t does = which == 1 ? WAITS_THERE : which == 2 ? LOOKS_ROUND : WAVES;
    call_in_place(in<uint32_t>(in<void *>(who, 0), DOES), who, 4 + 2 * 0x14, [](uint8_t *area, void *context) {
        in_place::reference_null((uint32_t *)(area + 0x18));
        in_place::reference_null((uint32_t *)(area + 4));
        *(uint32_t *)area = *(const uint32_t *)context;
    }, &does);
    ask(who, SPEAKS);
    enum : uint32_t { WAITING = 3 };
    const bool is_waiting = in(who, KIND) == WAITING;
    in(who, WAITS) = in(who, SINCE) = 0;
    in(who, WHAT_IT_DOES) = is_waiting ? WAITS_THERE : LOOKS_ROUND;
    tell(BEGINS_TO, who, 1u, (uint32_t)is_waiting);
    in(who, IS_OTHER) = is_waiting;
    in<float>(self, HIGH) = kept(((Exact(__fastcall *)(uint32_t, uint32_t, uint32_t))EYES_AT)(who[COLUMN], who[ROW], 0) + 4.0f);
    in<Bits>(self, EYE) = in<Bits>(who, ITS_PLACE);
    in<float>(self, EYE + 4) = kept((Exact)in<float>(self, EYE + 4) + in<float>(self, HIGH));
    of(MOVES_BEGUN, in<void *>(self, MOVES));
    tell(MOVES_TO, in<void *>(self, MOVES), self + EYE, in(self, HIGH), 1u);
    void *const screen = in<void *>(at<void *>(GAME), SCREEN);
    const float x = kept((Exact)in<float>(screen, 0x7c) - in<float>(screen, 0xd4)), y = kept((Exact)in<float>(screen, 0x80) - in<float>(screen, 0xd8));
    for (uint32_t i = 0; i < 3; i++) in<float>(self, POINTER + i * 8) = x, in<float>(self, POINTER + 4 + i * 8) = y;
    in(self, POINTER + 0x18) = in(self, POINTER + 0x1c) = 0;
    in<uint16_t>(self, POINTER + 0x20) = 0;
}

// ---- 0x704160 ----
// The marks that show which squares of the land are one's own and which could be: made where they are wanted, each at its square's middle, and moved where
// the land changed.
struct Square4 { int32_t x0, z0, x1, z1; };
void __fastcall marks_put(uint8_t *self) {
    g_repeats_zzzzzzzzzzk++;
    enum At : uint32_t { LOADED = 0x44, LOOKS = 0x4c, MARK = 0x60, SHOWS_FREE = 0x66, SHOWS_OWN = 0x67, WIDE_ALL = 0x6c, DEEP_ALL = 0x70, MOVED = 0x74, CHANGED = 0x84, MARKS = 0x94, WALLS = 0x98 };
    enum : uint32_t { IS_LOADED = 0xbd1420, NAME = 0xf2e194, FOUND = 0xbdf160, FOUND_IN = 0x13d0e04, MARK_MADE = 0xcc1f30, MAP = 0x1306194, MAP_MADE = 0x708520, MAP_PICTURE = 0x190, MAP_CHANGED = 0x7096e0, WALL_SHOWN = 0x4473c0 };
    enum : uint32_t { ALL = 0x10ff9c4, ADDED = 0x409e00, TAKEN = 0x409c80, PUT = 0x408630, SIZED = 0x408750, COLOURED = 0x4087c0, FREE_SIZE = 0x10ef624, FREE_COLOUR = 0x10ef634, OWN_SIZE = 0x10ef62c, OWN_COLOUR = 0x10ef644 };
    enum Is : uint8_t { THERE = 1, TAKEN_UP = 2, OWN = 4 };
    enum : uint32_t { NONE = 0xffffffff };
    const auto all = [] { return at<void *>(ALL); };
    if (!in(self, MARK) && tell<uint8_t>(IS_LOADED, self + LOADED, 0u)) {
        void *looks;
        {
            const Text name(made_by(0xbcfb10, words(NAME)));
            looks = tell<void *>(FOUND, at<void *>(FOUND_IN), &name.block);
        }
        in<void *>(self, MARK) = made_new(4, MARK_MADE, in(self, LOOKS), looks, 0u, 0u, 0u, 0u);
    }
    Square4 &changed = in<Square4>(self, CHANGED), &moved = in<Square4>(self, MOVED);
    if (changed.z0 < changed.z1 && changed.x0 < changed.x1) {
        uint8_t *const map = at(MAP) ? at<uint8_t *>(MAP) : called<uint8_t *>(MAP_MADE);
        tell(MAP_CHANGED, in<void *>(map, MAP_PICTURE), changed.x0 - 1, changed.z0 - 1, changed.x1 + 1, changed.z1 + 1);
    }
    if (in(self, MARK)) {
        uint8_t *const grid = grid_there();
        const auto mark = [self](int32_t x, int32_t z) -> uint32_t & { return in<uint32_t *>(self, MARKS)[in<int32_t>(self, WIDE_ALL) * z + x]; };
        const auto looks_as = [&](uint32_t its, uint32_t size, uint32_t colour) {
            tell(SIZED, all(), its, at(size), at(size + 4));
            tell(COLOURED, all(), its, colour);
        };
        for (int32_t z = changed.z0; z < changed.z1; z++)
            for (int32_t x = changed.x0; x < changed.x1; x++) {
                const uint8_t its = square_of(grid, (uint8_t)x, (uint8_t)z).flags;
                const bool is_there = (its & (THERE | TAKEN_UP)) == THERE;
                const bool is_free = is_there && !(its & OWN) && self[SHOWS_FREE] & 1, is_own = is_there && its & OWN && self[SHOWS_OWN] & 1;
                const bool was_none = mark(x, z) == NONE;
                if (is_free || is_own) {
                    if (was_none) {
                        const uint32_t made = tell(ADDED, all(), in(self, MARK));
                        mark(x, z) = made;
                    }
                    looks_as(mark(x, z), is_free ? FREE_SIZE : OWN_SIZE, is_free ? FREE_COLOUR : OWN_COLOUR);
                } else if (!was_none) {
                    tell(TAKEN, all(), mark(x, z));
                    mark(x, z) = NONE;
                }
                if (!was_none || mark(x, z) == NONE) continue;
                Place place = {middle_of(grid, x, WIDE, LEFT), 0, middle_of(grid, z, DEEP, FRONT)};
                place.y = kept(land_height<true>(grid, place.x, place.z));
                tell(PUT, all(), mark(x, z), &place);
            }
        for (int32_t z = moved.z0; z < moved.z1; z++)
            for (int32_t x = moved.x0; x < moved.x1; x++) {
                if (mark(x, z) == NONE) continue;
                Place place = {middle_of(grid, x, WIDE, LEFT), 0, middle_of(grid, z, DEEP, FRONT)};
                place.y = kept(land_height<false>(grid, place.x, place.z));
                tell(PUT, all(), mark(x, z), &place);
            }
        changed = moved = {in<int32_t>(self, WIDE_ALL), in<int32_t>(self, DEEP_ALL), 0, 0};
    }
    for (uint32_t i = 0; i < 4; i++) if (void *const wall = in<void *>(self, WALLS + i * 4)) of(WALL_SHOWN, wall);
}

// ---- 0x93b5f0 ----
// What is heard or felt along a piece of track worked out anew for how its train goes: a car of its own goes along it for a while, and what it meets is kept
// as stretches.
struct Curve { int32_t many; uint8_t *places; };
struct Stretch { int32_t first, end; uint32_t unknown8; };
void __thiscall track_tried(uint8_t *self, uint32_t is_asked) {
    g_repeats_zzzzzzzzzzk++;
    enum At : uint32_t { LOOKS = 4, FLAGS = 8, STRETCHES = 0xc, MANY = 0x14, LAST_LONG = 0x18, ALL_LONG = 0x34, TRACK = 0x38, SEAT_PLACE = 0x50, SPEED = 0x64, HOW_FAST = 0x68, CAR_THERE = 0x6c, SEAT_BONE = 0x70 };
    enum : uint32_t { SPEED_OF = 0x5c0120, CLEARED = 0x939950, LEAST = 0x10f0c60, MOST = 0x10f0c64, LOOKS_OF = 0x5c20a0, CURVE_OF = 0x94, DESIGN = 0x94, BONES = 0x84, BONE = 0xf7deb8, IS_LAST = 0x190, LENGTH_OF_ONE = 0x24 };
    enum : uint32_t { CAR_MADE = 0x577ac0, CAR_PUT = 0x577bd0, CAR_SIZE = 0x3f0, CAR_DOES = 0x60, GOES_ALONG = 0xd, CAR_MOVED = 0x44, TIME = 0x10f0c50, STEP = 0x10f0c54, TRIED = 0x939ee0, KEPT = 0x9399a0, CLEARED_TOO = 2 };
    void *const piece = find_interface(in<uint8_t *>(self, TRACK + 4), (const int32_t *)PIECE);
    const float speed = kept((Exact)of<int32_t>(SPEED_OF, piece));
    if (in<float>(self, SPEED) == speed && !(uint8_t)is_asked) return;
    of(CLEARED, self);
    in<float>(self, SPEED) = speed;
    static const uint8_t NOTHING[] = {MANY, LAST_LONG, ALL_LONG, 0x60, CAR_THERE, 0x70, 0x74, 0x78, 0x80, 0x84, 0x88, 0x90, 0x94, 0x98};
    for (uint8_t which : NOTHING) in(self, which) = 0;
    in(self, FLAGS) &= ~CLEARED_TOO;
    of(0x59acc0, of<void *>(0x5d4870, of<void *>(0x5bffe0, piece)));
    in<float>(self, HOW_FAST) = kept((((Exact)in<float>(self, SPEED) - 1.0f) * at<float>(0xf7decc)) * ((Exact)at<float>(MOST) - at<float>(LEAST)) + at<float>(LEAST));
    tell(LOOKS_OF, piece, self + LOOKS);
    uint8_t *const way = (uint8_t *)piece + 0x40;
    const auto curve = [way](uint32_t side) { return in<const Curve *>(ask<void *>(way, CURVE_OF), side); };
    const Curve *const one = curve(0x20), *const other_one = curve(0x24);
    Place &seat = in<Place>(self, SEAT_PLACE);
    seat = {0, -1.0f, 0};
    float length = 1.2f;
    const auto design = [piece] { return other<ATTRACTION>(piece, DESIGN); };
    const auto bones = [design] { return in<uint8_t *>(design(), BONES) + 8; };
    int32_t bone;
    {
        const Text name(wide_text(words(BONE)));
        bone = ask<int32_t>(bones(), 0, &name.block);
    }
    if (bone >= 0) {
        Matrix room;
        const Place at_bone = ask<const Matrix *>(bones(), 8, &room, bone)->place();

        uint8_t *const pose = design() + 0xf0;
        struct { float rows[3][4]; int32_t times; } turn;
        for (uint32_t r = 0; r < 3; r++) *(Place *)turn.rows[r] = *(const Place *)(pose + r * 0x10), *(uint32_t *)&turn.rows[r][3] = NO_NUMBER;
        const Place &put_at = *(const Place *)(pose + 0x30), its = put_at;
        tell(0xbedac0, &turn, turn.rows[2], turn.rows[1]);
        in<Place>(self, SEAT_BONE) = at_bone;
        const bool is_last = ((const uint8_t *)piece)[IS_LAST];
        const auto end_of = [is_last](const Curve *curve) -> const Place & { return *(const Place *)(curve->places + (is_last ? curve->many - 1 : 0) * (int32_t)LENGTH_OF_ONE); };
        const Place &a = end_of(one), &b = end_of(other_one);
        const auto half = [](float one, float other) { return kept((Exact)kept((Exact)one + other) * 0.5f); };
        const Place middle = {half(a.x, b.x), half(a.y, b.y), half(a.z, b.z)};
        const auto &t = turn.rows;
        // the seat there, as the track is turned and put
        const Exact x = ((Exact)middle.y * t[1][0] + kept((Exact)middle.x * t[0][0])) + kept((Exact)middle.z * t[2][0]);
        const float y = kept((Exact)kept((Exact)middle.x * t[0][1] + kept((Exact)middle.y * t[1][1])) + kept((Exact)middle.z * t[2][1]));
        const Exact z = (Exact)kept((Exact)middle.z * t[2][2]) + kept((Exact)middle.x * t[0][2] + kept((Exact)middle.y * t[1][2]));
        const Exact dx = ((Exact)kept((Exact)kept(x) + its.x) + seat.x) - at_bone.x;
        const float dy = kept((((Exact)y + its.y) + seat.y) - at_bone.y), dz = kept((Exact)kept((z + its.z) + seat.z) - at_bone.z);
        length = kept(root((dx * dx + (Exact)dy * dy) + (Exact)dz * dz));
    }
    void *const car = made_new(CAR_SIZE, CAR_MADE, 0u);
    tell(CAR_PUT, car, piece, in(self, SPEED), length);
    in(self, CAR_THERE) = 0;
    if (0.0f < at<float>(TIME)) {
        float time = 0;
        uint8_t goes_on = 1;
        while (in(car, CAR_DOES) == GOES_ALONG && goes_on) {
            goes_on = tell<uint8_t>(TRIED, self, car, 0u);
            ask(car, CAR_MOVED, at(STEP));
            const Exact now = (Exact)time + at<float>(STEP);
            time = kept(now);
            if (!(now < at<float>(TIME))) break;
        }
    }
    deleted(car);
    const auto many = [self]() -> int32_t & { return in<int32_t>(self, MANY); };
    const auto last = [self, many]() -> Stretch & { return in<Stretch *>(self, STRETCHES)[many() - 1]; };
    if (many() > 0) last().end = last().first + in<int32_t>(self, LAST_LONG) + 1;
    in(self, LAST_LONG) = 0;
    if (many() > 0) {
        if (last().end - last().first <= 1) many()--;
        if (last().end >= in<int32_t>(self, ALL_LONG)) last().end = in<int32_t>(self, ALL_LONG) - 1;
    }
    of(KEPT, self);
}

// ---- 0xb03590 ----
// What is shot flying on: what it meets first on its way, told that it was hit when it is someone, and itself ended when it meets anything else or is old.
void __thiscall shot_flies(uint8_t *self, float since) {
    g_repeats_zzzzzzzzzzk++;
    enum At : uint32_t { PLACE = 0x10, SPEED = 0x20, AGE = 0x30, HAS_HIT = 0x34, MODEL = 0x8c };
    enum : uint32_t { THINGS = 0x13ceee8, THING_MET = 0xb75570, PERSON_MET = 0x7b9bb0, PEOPLE_MADE = 0x7b6180, LOOKER_MADE = 0x48a400, TREE_MET = 0x48c300, LAND_MET = 0x8c5360, AS_ANIMAL = 0x44c990, AS_PERSON = 0x40da20, ANIMAL_HIT = 0xb34dd0, PERSON_HIT = 0x7c44a0 };
    enum : uint32_t { SOUND_MADE = 0x47cee0, SOUND_KIND = 0x12f9a5c, SOUND_NAME = 0xf97248, SOUND_PLAYED = 0xce4770, MODEL_PUT = 0x869400 };
    static const volatile double A_LITTLE = 0.1f, OLD = 10.0f;
    bool is_over = false;
    Place &place = in<Place>(self, PLACE), &speed = in<Place>(self, SPEED);
    in<float>(self, AGE) = kept((Exact)since + in<float>(self, AGE));
    const auto squares = [](Exact a, Exact b, Exact c) { return (a * a + b * b) + c * c; };
    const float far_off = kept(root(squares((Exact)since * speed.x, (Exact)since * speed.y, (Exact)since * speed.z)) + (Exact)A_LITTLE);
    Place way = speed;
    const Exact length = root(squares(speed.z, speed.y, speed.x));
    if (length == 0) way.z = 1.0f;
    else {
        const Exact scale = 1.0f / length;
        way = {kept(way.x * scale), kept(way.y * scale), kept(speed.z * scale)};
    }
    float to_thing, to_person, to_tree, to_land;
    void *const thing = tell<void *>(THING_MET, at<void *>(THINGS), &place, &way, &to_thing, -1);
    if (!at(PEOPLE)) made_new(0xe4, PEOPLE_MADE, 0u);   // (they keep themselves)
    void *const person = tell<void *>(PERSON_MET, at<void *>(PEOPLE), &place, &way, &to_person, -1);
    struct { uint32_t x, y, z, no_number; } where;
    where.no_number = NO_NUMBER;
    uint32_t which[2] = {}, part[2] = {};
    if (!at(LOOKER)) {
        void *const room = memory(0x24);
        at<void *>(LOOKER) = room ? of<void *>(LOOKER_MADE, room) : nullptr;
    }
    void *const tree = tell<void *>(TREE_MET, at<void *>(LOOKER), &place, &way, &to_tree, part, which);
    uint8_t column, row, side;
    const bool is_land = tell<uint8_t>(LAND_MET, grid_there(), &place, &way, &to_land, &where, &side, &column, &row, 0u);
    void *met = thing;
    float to_it = to_thing;
    if (!thing || (person && to_person < to_thing)) met = person, to_it = to_person;
    if (!met || (tree && to_tree < to_it)) met = tree, to_it = to_tree;
    if (is_land && to_land < to_it && to_land < far_off) is_over = true;
    else if (met && !self[HAS_HIT] && to_it < far_off) {
        if (of(AS_ANIMAL, met)) {
            of(ANIMAL_HIT, of<void *>(AS_ANIMAL, met));
            self[HAS_HIT] = 1;
        } else if (of(AS_PERSON, met)) {
            of(PERSON_HIT, of<void *>(AS_PERSON, met));
            self[HAS_HIT] = 1;
        } else is_over = true;
    }
    if (self[HAS_HIT] && !is_over) {
        enum Sound : uint32_t { ITS = 0xc, IS_GIVEN = 0x10, IS_PLAYING = 0x11, IS_WANTED = 0x12, IS_ONCE = 0x13, WAITS = 0x18, HEARD = 0x30, ITS_NAME = 0x44 };
        uint8_t *const sound = (uint8_t *)made_new(0x64, SOUND_MADE, 0u, 1u, at(SOUND_KIND), 0u);
        {
            const Text name(wide_text(words(SOUND_NAME)));
            text_shared(in<Block>(sound, ITS_NAME), name.block);
        }
        sound[IS_ONCE] = sound[IS_GIVEN] = 1;
        if (!in(sound, WAITS)) sound[IS_WANTED] = 1;
        else if (!sound[IS_PLAYING]) {
            uint8_t *const its = in<uint8_t *>(sound, ITS);
            tell(SOUND_PLAYED, its, its + 0x50);
            sound[IS_PLAYING] = 1;
            in(sound, HEARD) = 0;
        }
    }
    const float deeper = kept((Exact)since * speed.z);
    place.x = kept((Exact)since * speed.x + place.x);
    place.y = kept((Exact)since * speed.y + place.y);
    place.z = kept((Exact)deeper + place.z);
    speed.y = kept((Exact)speed.y - ((Exact)since + since));
    // turned the way it flies
    Turn turn;
    for (uint32_t r = 0; r < 3; r++) for (uint32_t i = 0; i < 3; i++) turn.rows[r][i] = r == i ? (uint32_t)ONE : 0;
    turn.times = 0;
    const Exact now = root(squares(speed.z, speed.y, speed.x));
    Exact x = speed.x, y = speed.y;
    float z = 1.0f;
    if (now != 0) {
        const Exact scale = 1.0f / now;
        x *= scale, y *= scale, z = kept(speed.z * scale);
    }
    const Place back = {kept(-x), kept(-y), -z}, up = {0, 1, 0};
    turn.square(&back, &up);
    const Matrix its = placed_at(turn, &place);
    tell(MODEL_PUT, in<void *>(self, MODEL), &its);
    if (is_over || self[HAS_HIT] || in<float>(self, AGE) > (Exact)OLD) deleted(self);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x926780[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x83, 0x9f, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZK::ShapeLookedAt", 0x926780, first_0x926780, (&shape_looked_at), &g_repeats_zzzzzzzzzzk);
static const uint8_t first_0x7b1ba0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x6e, 0x6d, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZK::Followed", 0x7b1ba0, first_0x7b1ba0, (&followed), &g_repeats_zzzzzzzzzzk);
static const uint8_t first_0x704160[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x29, 0x93, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZK::MarksPut", 0x704160, first_0x704160, (&marks_put), &g_repeats_zzzzzzzzzzk);
static const uint8_t first_0x93b5f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x07, 0xaa, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZK::TrackTried", 0x93b5f0, first_0x93b5f0, (&track_tried), &g_repeats_zzzzzzzzzzk);
static const uint8_t first_0xb03590[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x41, 0xec, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZK::ShotFlies", 0xb03590, first_0xb03590, (&shot_flies), &g_repeats_zzzzzzzzzzk);
