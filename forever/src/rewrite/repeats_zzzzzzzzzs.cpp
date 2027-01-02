// More larger ones on their own: an edge of a tile drawn, whether what is beside a track stands in its way, the small map painted, where someone
// new comes in, a building's entrance shown, a picture written to a file (tested by tools/equiv/tests/repeats_zzzzzzzzzs.inc).
#include "exact_math.h"
#include "made_and_ended.h"
#include "near_squares.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzs;

// ---- 0xaa3680 ----
// The edge of a tile that is pointed at, drawn over it as a square, the one side higher where the tile goes up.
void __stdcall edge_drawn(uint8_t *tile, void *picture) {
    g_repeats_zzzzzzzzzs++;
    enum At : uint32_t { COLUMN = 0x18, ROW = 0x1c, WHICH = 0x20, NEARER = 0x2c };
    enum : uint32_t { CORNERS_MADE = 0xbec340, PARTS = 0x1001, ORDER_MADE = 0xbffb60, ONCE = 3, SHAPE_MADE = 0xbe8fe0, TRIANGLES = 3, ALL_IN_ORDER = 0x40000000, SPOTS = 0x10f2570, LEVELS = 0xaa3240 };
    void *const screen = at<void *>(SCREEN);
    ask(screen, LOOKS, picture, at(NO_SHADE));
    void *const held = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))CORNERS_MADE)(4, PARTS, ONCE);
    Corner *const corners = ask<Corner *>(held, OPENED, 0u, 4u, 0u);
    void *const order = ((void *(__fastcall *)(uint32_t, uint32_t))ORDER_MADE)(6, ONCE);
    uint16_t *const which = ask<uint16_t *>(order, OPENED, 0u, 6u, 0u);
    which[0] = 0, which[1] = 2, which[2] = which[3] = 1, which[4] = 2, which[5] = 3;

    uint8_t *const grid = grid_known();
    const Exact x = (Exact)in<int32_t>(tile, COLUMN) * in<float>(grid, WIDE) + in<float>(grid, LEFT), x_then = x + in<float>(grid, WIDE);
    const Exact z = (Exact)in<int32_t>(tile, ROW) * in<float>(grid, DEEP) + in<float>(grid, FRONT);
    const float z_then = kept(z + in<float>(grid, DEEP));
    const auto levels = [tile] { return tell<const int32_t *>(LEVELS, tile, in(tile, WHICH)); };
    const float low = kept((Exact)levels()[1] * 1.0f + 0.3f), up = kept(-((Exact)levels()[2] * 1.0f));
    for (uint32_t i = 0; i < 4; i++) corners[i].at = {kept(i & 1 ? x_then : x), low, i & 2 ? z_then : kept(z)};
    const auto raised = [&](uint32_t one, uint32_t other) { corners[one].at.y = corners[other].at.y = kept((Exact)up + low); };
    uint32_t turned = 0;
    switch (in(tile, WHICH)) {
    case 1: turned = 3, raised(1, 3); break;
    case 2: raised(0, 1); break;
    case 4: turned = 1, raised(0, 2); break;
    case 8: turned = 2, raised(2, 3); break;
    }
    for (uint32_t i = 0; i < 4; i++) corners[i].on = ((const Spot(*)[4])SPOTS)[turned][i];
    ask(held, CLOSED);
    ask(order, CLOSED);
    drawn_nearer(in(tile, NEARER));
    void *const shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))SHAPE_MADE)(TRIANGLES, held, order, ALL_IN_ORDER, 0, 0, 0, 0, 0, 0);
    ask(screen, DRAWS, shape);
    if (!--in<uint16_t>(held, 4)) ask(held, 0, 1u);
    if (!--in<uint16_t>(order, 4)) ask(order, 0, 1u);
    if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
    drawn_nearer(0);
}

// ---- 0x5e43b0 ----
// Whether a train may go on along a track from where it is: past what stands along the part it is on, and into the next.
struct Stretch {   // (from one length along the track to another; its track is a part it shares)
    const uint32_t *shared;
    float from;
    uint32_t unknown[2];
    float until;
    uint32_t unknown_too[3];
    int32_t which;
    void *track() { return *(void **)((uint8_t *)this + shared[1]); }
};
static_assert(__builtin_offsetof(Stretch, until) == 0x10 && __builtin_offsetof(Stretch, which) == 0x20);
uint32_t __thiscall may_go_on(uint8_t *self, uint32_t which, Stretch *stretch) {
    g_repeats_zzzzzzzzzs++;
    enum At : uint32_t { RIDE_OF = 0x50, STANDS = 0xe4, STANDS_MANY = 0xe8, PARTS = 0x154, PARTS_MANY = 0x158 };
    enum : uint32_t { ITS_TRACK = 0x5d48d0, KIND = 0x59acc0, IS_LOOKED = 0x70, IS_FREE = 0x3aa, STOPS = 0x390, WAY_OF_GOING = 0x38c, IS_LET = 4, FOUND = 0x5a7300, FROM = 0x55f590, UNTIL = 0x5657b0, TOUCHES = 0x5dbc60, IS_IN = 0x5dbbf0,
                      AFTER = 0x569da0, GOES_ROUND = 0x5d97a0, WHOSE = 0xbc, DOES = 0x60, AT_STOP = 0x5d6860, IS_STOP = 4, IS_HELD = 0x26, IS_TAKEN = 0x5d67e0 };
    struct Piece { uint32_t unknown[6], kind, its, last; };
    static_assert(sizeof(Piece) == 0x24);
    const auto kind = [self] { return of<uint8_t *>(KIND, of<void *>(ITS_TRACK, self)); };
    const auto rides = [self] { return of<uint8_t *>(KIND, other<RIDE>(self, RIDE_OF)); };
    if (!in(kind(), IS_LOOKED)) return 0;
    for (int32_t i = 0; i < in<int32_t>(self, STANDS_MANY); i++) {
        uint8_t *const first = tell<uint8_t *>(FOUND, rides(), in<uint32_t *>(self, STANDS)[i]);
        if (!first) break;
        {
            const float from = of<float>(FROM, first), until = of<float>(UNTIL, first);
            if (!tell<uint8_t>(TOUCHES, stretch->track(), until, from, stretch->from, stretch->until) || in(first, WHOSE) != which) continue;
        }
        uint8_t *last = first;   // (and all after it that the stretch touches too)
        for (uint8_t *next = tell<uint8_t *>(AFTER, first, 1u); next && next != first; next = tell<uint8_t *>(AFTER, next, 1u)) {
            const float from = of<float>(FROM, next), until = of<float>(UNTIL, next), low = stretch->from, high = stretch->until;
            void *const track = stretch->track();
            const auto is_over = [&] {
                if (low < high ? low < until && until < high : of<uint8_t>(GOES_ROUND, track) && (low < until || until < high)) return true;
                const auto is_in = [track](float its, float one, float other) { return tell<uint8_t>(IS_IN, track, its, one, other) != 0; };
                return is_in(from, low, high) || is_in(low, until, from) || is_in(high, until, from);
            };
            if (!is_over() || in(next, WHOSE) != which) break;
            last = next;
        }
        switch (in(last, DOES)) {
        case 0x0a: case 0x0d: case 0x0f: case 0x13: case 0x1e: case 0x22: case 0x24: case 0x28: case 0x2c: case 0x2d: case 0x34: case 0x37: case 0x3b: case 0x3d: case 0x45: case 0x46: return 1;
        }
        return 0;
    }
    if (in(rides(), WAY_OF_GOING) == IS_LET) return kind()[IS_FREE];
    int32_t next = stretch->which + 1;
    if (next >= in<int32_t>(self, PARTS_MANY)) {
        if (!of<uint8_t>(GOES_ROUND, self)) return 1;
        next = 0;
    } else if (next < 0) return 1;
    const Piece &part = in<Piece *>(self, PARTS)[next];
    const auto stop = [&] { return tell<uint8_t *>(AT_STOP, self, part.its); };
    if (part.kind == IS_STOP && (!stop() || in(stop(), DOES) != IS_HELD)) return 0;
    return !kind()[STOPS] || !tell(IS_TAKEN, self, next);
}

// ---- 0x6b6fc0 ----
// The small map painted where it has changed: the land's squares by height or kind, or in the one kind of map all that stands there.
struct Marks {   // a bit for each square
    enum : uint32_t { SIDE = 256, WORDS = SIDE * SIDE / 32 };
    uint32_t all[WORDS];
};
struct SmallMap {
    uint8_t unknown[0xdc];
    uint32_t guests[5];
    uint8_t *shows;
    uint32_t *picture;
    Marks changed, were, are;
};
static_assert(__builtin_offsetof(SmallMap, shows) == 0xf0 && __builtin_offsetof(SmallMap, changed) == 0xf8 && __builtin_offsetof(SmallMap, are) == 0x40f8);
uint32_t colour_standing(uint8_t *its) {
    enum : uint32_t { KIND = 0xa8 };
    switch (*in<const uint8_t *>(its, KIND)) {
    case 7: case 10: return 0xffdd6633;
    case 8: return 0xff999999;
    case 9: return 0xffff00ee;
    case 11: return 0xffbb00ff;
    case 12: return 0xffeeee00;
    case 13: return 0xff00ee66;
    case 14: return 0xff00bbee;
    }
    return 0xff550000;
}
void __thiscall small_map_painted(SmallMap *self, uint32_t, uint32_t, uint32_t, uint32_t) {
    g_repeats_zzzzzzzzzs++;
    enum : uint32_t { KIND_OF_MAP = 0xd4, WORLD = 0x12f4e4c, ALL = 0x64, ITS = 8, AFTER = 0x4cce80, SQUARES = 0x1c, NO_SQUARES = 0x843900, HEIGHTS = 0x6b67a0, KINDS = 0x6b6df0, CROWDS = 0x6b64b0, GUESTS = 0x40da80, GUESTS_SHOWN = 0x7b5010 };
    enum Kind : uint32_t { WHAT_STANDS = 1, LAND_ONLY };
    uint8_t *const grid = grid_known();
    called(0x44cc40);
    called(0x40a010);
    uint32_t *const picture = self->picture;
    const int32_t across = grid[ACROSS], along = grid[ALONG];
    const uint32_t kind = in(self->shows, KIND_OF_MAP);
    const uint32_t painted = kind == WHAT_STANDS ? HEIGHTS : kind == LAND_ONLY ? KINDS : CROWDS;
    if (kind != LAND_ONLY) {
        memset(&self->are, 0, sizeof self->are);
        if (kind == WHAT_STANDS) {
            void *const world = at<void *>(WORLD);
            uint32_t *const first = in<uint32_t *>(world, ALL);
            for (uint8_t *its = first && *first ? in<uint8_t *>(first, ITS) : nullptr; its; its = tell<uint8_t *>(AFTER, world, its)) {
                if (part_in(its, TRAIN)) continue;
                const uint32_t colour = colour_standing(its);
                int32_t squares[4];   // (left, front, right, back)
                of(NO_SQUARES, squares);
                ask(its + 0x40, SQUARES, squares);
                for (int32_t column = squares[0]; column <= squares[2]; column++)
                    for (int32_t row = squares[1]; row <= squares[3]; row++) {
                        const int32_t square = row * (int32_t)Marks::SIDE + column;
                        picture[square] = colour;
                        self->are.all[square >> 5] |= 1u << (column & 31);
                    }
            }
        } else tell(GUESTS_SHOWN, called<void *>(GUESTS), self->guests);
        for (uint32_t i = 0; i < Marks::WORDS; i++) {   // (what was covered is the land's again)
            self->changed.all[i] = (self->were.all[i] | self->changed.all[i]) & ~self->are.all[i];
            self->were.all[i] = self->are.all[i];
        }
    }
    for (int32_t row = 0; row < along; row++)
        for (int32_t first = 0; first <= across; first += 32) {   // (and the one after the last, when they end together)
            uint32_t &word = self->changed.all[(row * (int32_t)Marks::SIDE + first) / 32];
            if (const uint32_t changed = word) {
                for (int32_t column = first; column < first + 32 && column < across; column++)
                    if (changed >> (column & 31) & 1) picture[row * (int32_t)Marks::SIDE + column] = ((uint32_t(__fastcall *)(int32_t, int32_t))painted)(column, row);
                word = 0;
            }
        }
}

// ---- 0xb19170 ----
// Where someone who comes out of a building is to go: the nearest place to it that leads on, unless there is none, or they would rather stay.
Place standing_at(void *its) {
    enum : uint32_t { POSE = 0xb448b0, WHERE = 0x30 };
    return in<Place>(of<void *>(POSE, its), WHERE);
}
void __thiscall comes_out_to(uint8_t *self, void *building) {
    g_repeats_zzzzzzzzzs++;
    enum At : uint32_t { GOES_TO = 0x80, WHICH = 0x90, IS_SET = 0x94 };
    enum : uint32_t { WAYS_SIZE = 0x510, WAYS_MADE = 0xb18de0, LOOKED = 0xb75820, LOOKS_FOR = 0x13ceee8, WAYS_MANY = 0x108, WAYS = 0x110, GOES = 0x430, LEADS_ON = 0x440, KEEPER = 0x13d0038, KEEPER_MADE = 0xb79110, TOLD = 0x14, IN_SQUARE = 0x8bcc90, AT_MOST = 0x14 };
    uint8_t *const grid = grid_there();
    void *const ways = made_new(WAYS_SIZE, WAYS_MADE, building);
    {
        const Place from = standing_at(building);
        tell(LOOKED, at<void *>(LOOKS_FOR), &from, 35.0f, ways);
    }
    void *keeper = at<void *>(KEEPER);
    if (!keeper) keeper = called<void *>(KEEPER_MADE);
    const int32_t many = in<int32_t>(ways, WAYS_MANY);
    const bool has_ways = many > 0;
    const Place from = standing_at(building);
    Place to = in<Place>(ways, GOES);
    ask(keeper, TOLD, &to);
    uint8_t column, row;
    tell(IN_SQUARE, grid, from.x, from.z, &column, &row);
    if (!has_ways || !ask<uint8_t>(keeper, 0, (uint32_t)column, (uint32_t)row, (uint32_t)AT_MOST, in(self, WHICH), 1u)) {
        struct Way { Place at; uint32_t unknown; };
        float x_off = 10000, z_off = 10000;
        to = {0, 0, 0};
        for (int32_t i = 0; i < in<int32_t>(ways, WAYS_MANY); i++) {
            if (!in<uint32_t>(ways, LEADS_ON + i * 4)) continue;
            const Place &way = (&in<Way>(ways, WAYS))[i].at;
            const float x = kept((Exact)way.x - from.x);
            const Exact z_exact = (Exact)way.z - from.z;
            const float z = kept(z_exact);
            if (root((Exact)z_off * z_off + (Exact)x_off * x_off) > root(z_exact * z + (Exact)x * x)) to = way, x_off = x, z_off = z;
        }
    }
    bool is_gone = has_ways;
    if (is_gone) {
        const Exact x = (Exact)to.x - from.x, z = (Exact)to.z - from.z;
        const float away = kept(root(z * z + x * x));
        is_gone = luck() * 15.0f < away;
    }
    in<Place>(self, GOES_TO) = is_gone ? to : from;
    self[IS_SET] = 1;
}

// ---- 0x5844a0 ----
// The way in of a building being placed, shown by a square with an arrow on it.
void __fastcall way_in_drawn(uint8_t *self) {
    g_repeats_zzzzzzzzzs++;
    enum At : uint32_t { STANDS = 0x1b8, LEVEL = 0x1e8, WAY = 0x1fc, LOOK = 0x23c, SHAPE = 0x24c, IS_SHOWN = 0x250 };
    enum : uint32_t { CORNERS_OF = 0x10, SQUARES = 0x1c, NO_SQUARES = 0x843900, SPOTS = 0x10ee908, NEAR_BY = 0x3c23d70a, PICTURE = 0x13062e0, IS_THERE = 0xbd1420, PICTURE_ITS = 8 };
    void *const screen = at<void *>(SCREEN);
    uint8_t *const grid = grid_known();
    if (self[IS_SHOWN]) {
        void *const held = ask<void *>(in<void *>(self, SHAPE), CORNERS_OF, 0u);
        Corner *const corners = ask<Corner *>(held, OPENED, 0u, 4u, 0u);
        int32_t squares[4];
        of(NO_SQUARES, squares);
        ask(in<void *>(self, STANDS), SQUARES, squares);
        const uint32_t way = in(self, WAY);
        const Exact column = (Exact)squares[0] + (way == 1 ? -0.5f : way == 3 ? 0.5f : 0.0f), row = (Exact)squares[1] + (way == 0 ? -0.5f : way == 2 ? 0.5f : 0.0f);
        const Exact x = column * in<float>(grid, WIDE) + in<float>(grid, LEFT), z = row * in<float>(grid, DEEP) + in<float>(grid, FRONT);
        const float y = kept((Exact)in<int32_t>(self, LEVEL) * 1.0f);
        for (uint32_t i = 0; i < 4; i++) {
            corners[i].at = {kept(i & 1 ? x + in<float>(grid, WIDE) : x), y, kept(i & 2 ? z + in<float>(grid, DEEP) : z)};
            corners[i].on = ((const Spot(*)[4])SPOTS)[way][i];
        }
        ask(held, CLOSED);
        drawn_nearer(NEAR_BY);
        if (tell<uint8_t>(IS_THERE, (void *)PICTURE, 0u)) {
            const PictureLooks its(at<void *>(PICTURE + PICTURE_ITS));
            ask(screen, LOOKS_PICKED, in(self, LOOK), its.picked);
            ask(screen, DRAWS, in(self, SHAPE));
        }
    }
    drawn_nearer(0);
}

// ---- 0xbfb7b0 ----
// A picture on the card written to an open file, from its last row to its first, three bytes to a dot whatever it is kept in.
struct PartKept { uint32_t mask, up, again; };   // (moved to the top of a word, and its first bits again after its last)
struct DotKept { uint32_t bits; PartKept parts[3]; };   // (blue, green, red)
const DotKept &dot_kept(uint32_t format) {
    static const DotKept ALL[] = {
        {32, {{0xff, 24, 8}, {0xff00, 16, 8}, {0xff0000, 8, 8}}},
        {16, {{0x1f, 27, 5}, {0x7e0, 21, 6}, {0xf800, 16, 5}}},
        {16, {{0x1f, 27, 5}, {0x3e0, 22, 5}, {0x7c00, 17, 5}}},
        {16, {{0xf, 28, 4}, {0xf0, 24, 4}, {0xf00, 20, 4}}},
        {8, {{3, 30, 2}, {0x1c, 27, 3}, {0xe0, 24, 3}}},
    };
    switch (format) {
    case 4: return ALL[1];
    case 5: case 8: return ALL[2];
    case 9: case 10: return ALL[3];
    case 21: return ALL[4];
    }
    return ALL[0];
}
template <class T = uint32_t, class... As> T shared_asks(void *thing, uint32_t which, As... as) { return ((T(__stdcall *)(void *, As...))(*(void ***)thing)[which / 4])(thing, as...); }
uint32_t __thiscall picture_written(uint8_t *self, void *file) {
    g_repeats_zzzzzzzzzs++;
    enum At : uint32_t { CARD = 0x14, DEVICE = 0x24c };
    enum Asks : uint32_t { ACROSS_IS = 4, ALONG_IS = 8, FORMAT_IS = 0xc, ITS = 0x4c };
    enum Shared : uint32_t { LET_GO = 8, LOCKED = 0x34, UNLOCKED = 0x38, MADE_PLAIN = 0x90 };
    enum : uint32_t { IS_OPEN = 0xbe40d0, WRITTEN = 0xbe4060, CARDS_FORMAT = 0xbd3c60, COPIED = 0xcf40a3, IN_MEMORY = 2, ONLY_READ = 0x10, EIGHTS = 1, WHOLE = 2, WHOLE_TOO = 3 };
    if (!of<uint8_t>(IS_OPEN, file)) return 0;
    void *const its = ask<void *>(self, ITS);
    if (!its) return 0;
    void *const device = in<void *>(in<void *>(self, CARD), DEVICE);
    void *plain;
    {
        const uint32_t format = of(CARDS_FORMAT, ask<void *>(self, FORMAT_IS)), along = ask(self, ALONG_IS), across = ask(self, ACROSS_IS);
        if (shared_asks(device, MADE_PLAIN, across, along, format, (uint32_t)IN_MEMORY, &plain, 0u)) return 0;
    }
    struct { int32_t row; uint8_t *dots; } locked;
    if (((int32_t(__stdcall *)(void *, void *, void *, void *, void *, void *, uint32_t, uint32_t))COPIED)(plain, nullptr, nullptr, its, nullptr, nullptr, 1, 0) || shared_asks(plain, LOCKED, &locked, 0u, (uint32_t)ONLY_READ)) {
        shared_asks(plain, LET_GO);
        return 0;
    }
    const uint32_t across = ask(self, ACROSS_IS);
    const int32_t along = ask<int32_t>(self, ALONG_IS);
    const uint32_t format = ask(self, FORMAT_IS), bytes = across * 3;
    const auto row_at = [&locked](int32_t row) { return locked.dots + row * locked.row; };
    if (format == EIGHTS) {
        for (int32_t row = along - 1; row >= 0; row--) tell(WRITTEN, file, row_at(row), bytes);
    } else if (format == WHOLE || format == WHOLE_TOO) {
        const uint32_t all = ((bytes + 3) & ~3u) * along;
        uint8_t *const room = (uint8_t *)room_for_many(all + 4), *to = room;   // (each is written whole, over the one after it)
        for (int32_t row = along - 1; row >= 0; row--) {
            const uint8_t *from = row_at(row);
            for (uint32_t i = 0; i < across; i++, from += 4, to += 3) memcpy(to, from, 4);
            to = (uint8_t *)(((uintptr_t)to + 3) & ~(uintptr_t)3);
        }
        tell(WRITTEN, file, room, all);
        freed(room);
    } else {
        const DotKept &kept_as = dot_kept(format);
        uint8_t *const room = (uint8_t *)room_for_many(bytes);
        for (int32_t row = along - 1; row >= 0; row--) {
            const uint8_t *from = row_at(row);
            uint8_t *to = room;
            for (uint32_t i = 0; i < across; i++) {
                uint32_t dot = 0;
                for (uint32_t bits = 0; bits < kept_as.bits; bits += 8) dot |= (uint32_t)*from++ << bits;
                for (const PartKept &part : kept_as.parts) {
                    const uint32_t its_bits = (dot & part.mask) << part.up;
                    *to++ = (uint8_t)(its_bits >> part.again >> 24 | its_bits >> 24);
                }
            }
            tell(WRITTEN, file, room, bytes);
        }
        freed(room);
    }
    shared_asks(plain, UNLOCKED);
    shared_asks(plain, LET_GO);
    return 1;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xaa3680[] = {0x83, 0xec, 0x08, 0x8b, 0x15, 0x34, 0x0e, 0x3d, 0x01, 0x8b, 0x0d, 0xb8, 0x0d, 0x3d};
REWRITE("RepeatsZZZZZZZZZS::EdgeDrawn", 0xaa3680, first_0xaa3680, (&edge_drawn), &g_repeats_zzzzzzzzzs);
static const uint8_t first_0x5e43b0[] = {0x83, 0xec, 0x18, 0x57, 0x8b, 0xf9, 0xe8, 0x15, 0x05, 0xff, 0xff, 0x8b, 0xc8, 0xe8};
REWRITE("RepeatsZZZZZZZZZS::MayGoOn", 0x5e43b0, first_0x5e43b0, (&may_go_on), &g_repeats_zzzzzzzzzs);
static const uint8_t first_0x6b6fc0[] = {0x83, 0xec, 0x44, 0x53, 0x55, 0x56, 0x8b, 0xe9, 0x57, 0x89, 0x6c, 0x24, 0x10, 0xe8};
REWRITE("RepeatsZZZZZZZZZS::SmallMapPainted", 0x6b6fc0, first_0x6b6fc0, (&small_map_painted), &g_repeats_zzzzzzzzzs);
static const uint8_t first_0xb19170[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x5b, 0x14, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZS::ComesOutTo", 0xb19170, first_0xb19170, (&comes_out_to), &g_repeats_zzzzzzzzzs);
static const uint8_t first_0x5844a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0xa1, 0xb8};
REWRITE("RepeatsZZZZZZZZZS::WayInDrawn", 0x5844a0, first_0x5844a0, (&way_in_drawn), &g_repeats_zzzzzzzzzs);
static const uint8_t first_0xbfb7b0[] = {0x83, 0xec, 0x44, 0x57, 0x8b, 0xf9, 0x8b, 0x4c, 0x24, 0x4c, 0xe8, 0x11, 0x89, 0xfe};
REWRITE("RepeatsZZZZZZZZZS::PictureWritten", 0xbfb7b0, first_0xbfb7b0, (&picture_written), &g_repeats_zzzzzzzzzs);
