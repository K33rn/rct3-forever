// Longer ones, each of its own: whether something may stand on a square, lights on both sides of what moves, the buttons for what hangs on a pool's walls, a duck
// heard now and then, which sides of a pool's tile have what (tested by tools/equiv/tests/repeats_zzzzzzzzzo.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "sound_begun.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzo;

// ---- 0x494960 ----
// Whether something cannot stand at a place: off the land or the park, on a slope, a path's wrong kind, in other water than it wants, or where something stands already.
uint8_t *map_there() {
    if (!at(MAP)) {
        at<void *>(MAP) = made_new(0xd0, 0x7232c0, 0u, 0u, 0u);
        made_known(at<void *>(MAP));
    }
    return at<uint8_t *>(MAP);
}
uint8_t *water_there() {
    enum : uint32_t { WATER = 0x133a270 };
    return one_of<uint8_t>(WATER, 0x178, 0x947720);
}
struct StandingSought {   // (told of what stands about the place)
    uint32_t room[0x8a];
    uint8_t is_found, unknown[3];
    uint32_t unknown_two[8];
    StandingSought(int32_t column, int32_t row, uint32_t x, uint32_t z) {
        enum : uint32_t { KINDS = 0x101c00c, KINDS_TOO = 0x4000004 };
        const uint32_t kinds[] = {KINDS, KINDS_TOO}, none[] = {0, 0};
        tell(0x491e30, this, column, row, x, z, kinds, none);
    }
    StandingSought(const StandingSought &) = delete;
    ~StandingSought() { of(0x4882d0, this); }
};
static_assert(__builtin_offsetof(StandingSought, is_found) == 0x228);
struct LandSquare { uint32_t unknown[4]; uint8_t kind, unknown_two, flags; uint8_t unknown_three[5]; };
static_assert(sizeof(LandSquare) == 0x18 && __builtin_offsetof(LandSquare, flags) == 0x12);
int32_t area_at(int32_t column, int32_t row) {   // (none: -1)
    enum At : uint32_t { AREAS_WIDE = 0x64, AREAS_DEEP = 0x68, AREAS = 0x6c, SIZE = 0x18 };
    uint8_t *const all = called<uint8_t *>(0x491140);
    const int32_t wide = in<int32_t>(all, AREAS_WIDE);
    if (column >= wide || row >= in<int32_t>(all, AREAS_DEEP)) return -1;
    return in<int32_t>(in<uint8_t *>(all, AREAS), (wide * row + column) * SIZE);
}
uint8_t __stdcall cannot_stand(uint32_t x, uint32_t z, int32_t column, int32_t row, int32_t area, float water_off) {
    g_repeats_zzzzzzzzzo++;
    enum : uint32_t { IS_IN_PARK = 0x493930, IS_OWNED = 2, HEIGHTS = 0x8bcf80, SQUARES = 0x24, PATH_AT = 0x71b4a0, PATH_KIND = 0x8b, WRONG_PATH = 2, ALL_WITHIN = 0x48c5d0, WATER_AT = 0x93da00 };
    const float steepest = 1.5f, tall = 6.5f;
    StandingSought sought(column, row, x, z);
    uint8_t *const grid = grid_there();
    if (column < 0 || row < 0 || column >= grid[ACROSS] || row >= grid[ALONG]) return 1;
    const uint32_t where[] = {x, z};
    if (!tell<uint8_t>(IS_IN_PARK, grid, where)) return 1;
    if (!(in<const LandSquare *>(grid, SQUARES)[grid[ACROSS] * (uint8_t)row + (uint8_t)column].flags & IS_OWNED)) return 1;
    float low, high;
    tell(HEIGHTS, grid, column, row, &low, &high);
    if ((Exact)high - low > steepest) return 1;
    void *const path = tell<void *>(PATH_AT, map_there(), column, row);
    if (path && in<uint8_t>(path, PATH_KIND) == WRONG_PATH) return 1;
    const auto side_at = [grid](int32_t square, Grid size, Grid from) { return kept((Exact)square * in<float>(grid, size) + in<float>(grid, from)); };
    const Place least = {side_at(column, WIDE, LEFT), low, side_at(row, DEEP, FRONT)}, most = {side_at(column + 1, WIDE, LEFT), kept((Exact)high + tall), side_at(row + 1, DEEP, FRONT)};
    tell(ALL_WITHIN, looker(), &least, &most, &sought);
    const int32_t its_area = area_at(column, row);
    float surface;
    uint32_t unused;
    if (tell<uint8_t>(WATER_AT, water_there(), column, row, &unused, &surface) && __builtin_fabsl((Exact)surface - low) > water_off) return 1;
    return sought.is_found || its_area != area;
}

// ---- 0x549c50 ----
// The lights on both sides of something that moves, turned outwards, and the one that goes with it.
void __fastcall side_lights_moved(uint8_t *self, uint32_t, uint32_t) {
    g_repeats_zzzzzzzzzo++;
    enum At : uint32_t { WHOSE = 0x44, ONE_SIDE = 0x4c, OTHER_SIDE = 0x60, WITH_IT = 0x70, ITS = 0xc, ITS_PLACE = 0x60, ITS_SPEED = 0x70 };
    enum Mover : uint32_t { TURN_THERE = 0x1c0, IS_TURN_KNOWN = 0x250, SPEED = 0x260, IS_SPEED_KNOWN = 0x280 };
    enum : uint32_t { LIGHT = 0x13417cc, PLACE_OF = 0x548b40, TURNED = 0xbeddc0, PUT = 0x9d4fc0, FACES = 0x9d5040 };
    const float quarter_turn = 1.5707964f, off = 0.75f;
    uint8_t *const whose = in<uint8_t *>(self, WHOSE);
    if (!whose) return;
    union { Place place; Bits bits; } here;
    tell(PLACE_OF, whose, &here);
    Bits speed = {0, 0, 0};
    if (whose[IS_SPEED_KNOWN]) speed = in<Bits>(whose, SPEED);
    Turn turn = UNTURNED;
    {
        const Turn *const its = whose[IS_TURN_KNOWN] ? &in<const Turn>(whose, TURN_THERE) : nullptr;
        for (uint32_t r = 0; r < 3; r++) *(Bits *)turn.rows[r] = *(const Bits *)its->rows[r];
        turn.times = its->times;
    }
    const Place &across = turn.row(0), side = {kept((Exact)across.x * off), kept((Exact)across.y * off), kept((Exact)across.z * off)};
    tell(TURNED, &turn, quarter_turn);
    turn.counted();
    const auto put = [&](uint32_t which, float way, auto faces) {
        void *const light = part_of(self + which, LIGHT);
        const Place there = {kept((Exact)here.place.x + way * side.x), kept((Exact)here.place.y + way * side.y), kept((Exact)here.place.z + way * side.z)};
        tell(PUT, light, &there);
        faces();
        tell(FACES, light, &turn);
    };
    put(ONE_SIDE, 1, [] {});
    put(OTHER_SIDE, -1, [&turn] {   // (the other way)
        for (uint32_t r = 0; r < 3; r += 2)
            for (uint32_t k = 0; k < 3; k++) turn.rows[r][k] ^= 0x80000000;
    });
    if (void *const with = in<void *>(self, WITH_IT)) {
        in<Bits>(in<void *>(with, ITS), ITS_PLACE) = here.bits;
        in<Bits>(in<void *>(with, ITS), ITS_SPEED) = speed;
    }
}

// ---- 0xaa6d40 ----
// The buttons for what may hang on a pool's walls, three under one another and the next three beside them; the last one is for the wall itself.
struct WallButtons {
    enum At : uint32_t { OWNER = 0x100, INSIDE = 0x118, BUTTONS = 0x14c, LOOK = 0xcc, NAME = 0xbc };
    enum : uint32_t { PUT = 0x6b1640, TO_LEFT_TOP = 6, ROOM = 0x5020f0, PICTURES = 0x67b710, IN_COLUMN = 3 };
    uint8_t *self;
    int32_t many = 0;
    void *owner() const { return self ? self + OWNER : nullptr; }
    template <class T> void added(void *button, void *of_what, T high_of) {
        void *const look = in<void *>(of_what, LOOK);
        const uint32_t usual = in(look, 0x58), pressed = in(look, 0x5c);
        tell(0x67a7a0, button, 0u);
        tell(PICTURES, button, pressed, pressed, usual, usual, usual, pressed, 1u);
        const Exact left = (Exact)(many / IN_COLUMN) * 32.0f + 7.0f, top = 64.0f - (Exact)(many % IN_COLUMN) * 32.0f;
        const auto its_high = high_of(button);
        const Rect where = {kept(left), kept(top), kept(wide(button) + left), kept(its_high + top)};
        tell(PUT, button, (uint32_t)TO_LEFT_TOP, in(self, INSIDE), &where);
        tell(ROOM, self + BUTTONS, many + 1);
        in<void **>(self, BUTTONS)[many++] = button;
    }
};
struct HungThing { void *unknown, *its; };
struct HungNode { HungNode *next; void *unknown; HungThing *what; };
void __thiscall wall_buttons_made(uint8_t *self, void *pool) {
    g_repeats_zzzzzzzzzo++;
    enum : uint32_t { WALL_OF = 0xa85490, ALL_KINDS = 0x8749e0, KINDS = 0x210, NAMED = 0x6a39d0, NAMES = 0x13ce014, MADE = 0x837060, WALL_MADE = 0xa86820, WALLS_LOOK = 0xaadee0, WALL = 2 };
    WallButtons buttons = {self};
    if (of(WALL_OF, pool)) {
        for (const HungNode *node = in<const HungNode *>(of<void *>(ALL_KINDS, nullptr, 0u), KINDS); node && node->next; node = node->next) {
            void *const thing = node->what->its;
            uint8_t *const kind = in<void *>(thing, 0xc) ? part_of(&node->what->its, DISPLAY) : nullptr;
            if (!kind) continue;
            void *const look = in<void *>(kind, WallButtons::LOOK);
            if (!look || !in(look, 0x5c)) continue;
            void *button = nullptr;
            if (void *const room = memory(0x1a4)) {
                Text name(nullptr);
                tell(NAMED, &name.block, kind + WallButtons::NAME, self, at(NAMES));
                button = tell<void *>(MADE, room, 0u, &name.block, kind, 0u);
            }
            tell(0x8362d0, button, buttons.owner());
            buttons.added(button, kind, [](void *its) { return kept(high(its)); });
        }
    }
    void *button = nullptr;
    if (void *const room = memory(0x160)) {
        void *const owner = buttons.owner();
        button = tell<void *>(WALL_MADE, room, 0u, 0u, (uint32_t)WALL, of(WALL_OF, pool), owner);
    }
    buttons.added(button, of<void *>(WALLS_LOOK, of<void *>(WALL_OF, pool), (uint32_t)WALL), [](void *its) { return high(its); });
}

// ---- 0xa14040 ----
// A duck: heard now and then wherever it is, and what it does now done on.
void __thiscall duck_goes_on(uint8_t *self, float time) {
    g_repeats_zzzzzzzzzo++;
    enum At : uint32_t { DOES = 0x68, DOES_TOO = 0x6c, DOES_SINCE = 0x70, WHERE = 0xb0 };
    enum Does : uint32_t { SWIMS = 0x200, FLIES = 0x201 };
    enum Sound : uint32_t { NAME = 0x44, IS_KEPT = 0x13, FADES = 0x1c, LENGTH = 0x28, LENGTH_TOO = 0x34, SPEED = 0x24, LASTS = 0x40, NEAREST = 0x80, FARTHEST = 0x84, ITS_SPEED = 0x5c };
    enum : uint32_t { FOUND = 0x5a3350, MADE = 0x47d160, SWIMS_ON = 0xa13340, FLIES_ON = 0xa13850 };
    const float no_longer = kept(e_to((Exact)time * -0.015f));
    const auto is_heard = [self](const char *name) {
        uint32_t its;
        {
            Found found;
            its = in(tell<void *>(FOUND, &found, name, (uint32_t)TEXTS, 1u), 8);
        }
        if (!its) return;
        uint8_t *sound = nullptr;
        if (void *const room = memory(SOUND_SIZE)) {
            const Place &there = in<Place>(self, WHERE);
            const Place where = {there.x, kept(there.y), kept(there.z)}, still = {0, 0, 0};
            sound = tell<uint8_t *>(MADE, room, 0u, 0u, its, &where, &still, 0u);
        }
        {
            const Text called_so(wide_text("Duck"));
            text_shared(in<Block>(sound, NAME), called_so.block);
        }
        sound[IS_KEPT] = 1;
        sound_begun(sound);
        void *const sounds = in<void *>(sound, SOUND_ITS);
        in<float>(sounds, NEAREST) = 10.0f;
        in<float>(sounds, FARTHEST) = 50.0f;
        in<float>(sound, FADES) = 80.0f;
        sound_loud(sound, 1);
        const Exact speed = luck() * 0.2f + 0.9f;
        in<float>(sound, SPEED) = kept(speed);
        in<float>(in<void *>(sound, SOUND_ITS), ITS_SPEED) = kept(speed * in<float>(sound, LENGTH));
        in(sound, SOUND_TIME) = 0;
        in<float>(sound, LASTS) = kept((Exact)in<float>(sound, LENGTH_TOO) / speed);
    };
    if (luck() > no_longer) {
        const int32_t which = any() % 3;
        is_heard(which == 1 ? "Duck02" : which == 2 ? "Duck03" : "Duck01");
    }
    switch (in(self, DOES)) {
    case SWIMS: tell(SWIMS_ON, self, time); break;
    case FLIES: tell(FLIES_ON, self, time); break;
    default: in(self, DOES) = in(self, DOES_TOO) = in(self, DOES_SINCE) = 0;
    }
}

// ---- 0xaad930 ----
// Which sides of a pool's tile have a wall to be drawn and which are open, from what is cut off it; less those beside another tile.
struct TileSides {   // a bit for each way, four ways to a set
    enum Sets : uint32_t { OPEN = 0, OPEN_TOO = 4, WALLS = 8, CORNERS = 12, IS_PLAIN = 0x10000, IS_WHOLE = 0x20000 };
    enum Turned : uint32_t { RIGHT = 1, OPPOSITE = 2, LEFT_OF = 3 };
    uint32_t all;
    static uint32_t turned(uint32_t sides, uint32_t by) { return ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x8438e0)(sides, by); }
    static uint32_t both(uint32_t sides) { return sides << OPEN_TOO | sides; }
    void without_wall(uint32_t sides) { all &= ~(sides << WALLS); }
    void opened(uint32_t sides) {
        all |= both(sides);
        without_wall(sides);
    }
    void with_corner(uint32_t sides) { all |= sides << CORNERS; }
    void plain() { all = (all & ~(uint32_t)IS_WHOLE) | IS_PLAIN; }

    enum Cut : uint32_t { ONE_SIDE = 1, QUARTER, HALF, HALF_TOO, THREE, WHOLE };
    enum More : uint32_t { NOTHING = 0, FIRST = 0x08, SECOND = 0x10, THIRD = 0x20, FOURTH = 0x30, FIFTH = 0x38 };
    void more_cut(uint32_t side, uint32_t more, uint32_t next) {   // (beyond a cut: the walls that go with it)
        if (more == SECOND || more == FOURTH) without_wall(turned(side, next));
        if (more == THIRD || more == FOURTH) without_wall(turned(side, LEFT_OF));
    }
    void cut(uint32_t code) {
        static constexpr uint8_t WAYS[] = {2, 4, 8, 1};
        const uint32_t side = WAYS[code >> 6], more = code & 0x38;
        switch (code & 7) {
        case ONE_SIDE:
            if (more == THIRD || more == FOURTH) without_wall(turned(side, LEFT_OF));
            if (more == SECOND || more == FOURTH) without_wall(side);
            break;
        case QUARTER:
            opened(side);
            if (more == NOTHING || more == FIRST) with_corner(side);
            more_cut(side, more, RIGHT);
            if (more == FIFTH) {
                const uint32_t next = turned(side, RIGHT);
                plain();
                without_wall(next);
                without_wall(turned(side, LEFT_OF));
            }
            break;
        case HALF:
        case HALF_TOO: {
            const uint32_t sides = turned(side, RIGHT) | side;
            opened(sides);
            if (more == FIRST) {
                if ((code & 7) == HALF) with_corner(sides);
                else plain();
            }
            more_cut(side, more, OPPOSITE);
            if (more == FIFTH) {
                without_wall(turned(side, OPPOSITE));
                plain();
                without_wall(turned(side, LEFT_OF));
                all |= turned(side, OPPOSITE);
                all |= turned(side, LEFT_OF);
            }
            break;
        }
        case THREE: {
            const uint32_t opposite = turned(side, OPPOSITE), sides = opposite | turned(side, RIGHT) | side;
            opened(sides);
            if (more == FIRST) with_corner(sides);
            break;
        }
        case WHOLE:
            all = (all & ~(0xfu << WALLS)) | 0xff;
            if (more == FIRST) with_corner(0xf);
            break;
        }
    }
};
uint32_t __fastcall tile_sides(const uint8_t *self) {
    g_repeats_zzzzzzzzzo++;
    enum At : uint32_t { CUTS = 0x118, KIND = 0x120, PLACE = 0x128, WAY = 0x130, LEVEL = 0x134, CLOSED = 0x210 };
    enum Kind : uint32_t { IS_CUT, IS_STEPS, IS_SLOPE = 3 };
    enum : uint32_t { TILES = 0x13cdfe4, BESIDE = 0xa9f310, NOTHING_CUT = TileSides::IS_WHOLE | 0xfu << TileSides::WALLS, STEPS = TileSides::IS_PLAIN | 0xff };
    const auto its = [self](uint32_t at) { return in((void *)self, at); };
    TileSides sides = {0};
    switch (its(KIND)) {
    case IS_CUT:
        sides.all = NOTHING_CUT;
        for (uint32_t i = 0; i < 4 && self[CUTS + i]; i++) sides.cut(self[CUTS + i]);
        break;
    case IS_STEPS: sides.all = STEPS; break;
    case IS_SLOPE: sides.all = TileSides::both(TileSides::turned(its(WAY), TileSides::OPPOSITE)); break;
    }
    const uint32_t open = sides.all & ~(its(CLOSED) << TileSides::OPEN_TOO);
    return open & ~TileSides::both(tell(BESIDE, at<void *>(TILES), its(PLACE), its(PLACE + 4), its(LEVEL), 3u));
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x494960[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x43, 0xf3, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZO::CannotStand", 0x494960, first_0x494960, (&cannot_stand), &g_repeats_zzzzzzzzzo);
static const uint8_t first_0x549c50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZO::SideLightsMoved", 0x549c50, first_0x549c50, (&side_lights_moved), &g_repeats_zzzzzzzzzo);
static const uint8_t first_0xaa6d40[] = {0x6a, 0xff, 0x68, 0xcf, 0x74, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZO::WallButtonsMade", 0xaa6d40, first_0xaa6d40, (&wall_buttons_made), &g_repeats_zzzzzzzzzo);
static const uint8_t first_0xa14040[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x4e, 0x9e, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZO::DuckGoesOn", 0xa14040, first_0xa14040, (&duck_goes_on), &g_repeats_zzzzzzzzzo);
static const uint8_t first_0xaad930[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x20, 0x01, 0x00, 0x00, 0x57, 0x33};
REWRITE("RepeatsZZZZZZZZZO::TileSides", 0xaad930, first_0xaad930, (&tile_sides), &g_repeats_zzzzzzzzzo);
