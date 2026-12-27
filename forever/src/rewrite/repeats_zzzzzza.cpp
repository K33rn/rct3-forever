// Many kinds again: how loud a mix is, squares of water, couplings between cars, marks along a row, toggles of windows, dialogs drawn, people on slides, birds heard, heights put back, effects drawn.
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include "sound_begun.h"
#include "drawn_alike.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzza;

template <class R = uint32_t, class... A> R com(void *object, uint32_t which, A... a) { return ((R(__stdcall *)(void *, A...))in<uint32_t>(in<void *>(object, 0), which))(object, a...); }
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
struct Rect { float left, top, right, bottom; };
struct Place { float x, y, z; };
struct Turned { float rows[3][4]; int32_t turns; };   // (and how often it was turned since its rows were last made square to each other)
enum : uint32_t { WRITER = 0x12f84c8, FINDER = 0x1306cd0, PICTURES = 0x1303cfc, WHITE = ~0u, LEFT = 0x7c, TOP = 0x80, RIGHT = 0x84, BOTTOM = 0x88 };

float wide(void *window) { return kept((Exact)in<float>(window, RIGHT) - in<float>(window, LEFT)); }
Exact wide_exactly(void *window) { return (Exact)in<float>(window, RIGHT) - in<float>(window, LEFT); }
Exact high_exactly(void *window) { return (Exact)in<float>(window, BOTTOM) - in<float>(window, TOP); }
Exact not_below(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v <= r ? r : r + 1.0f;
}
void writer_there() {   // (it keeps itself)
    if (at(WRITER)) return;
    if (void *const room = memory(0x38)) of(0x699ea0, room);
}
void finder_there() {
    if (!at(FINDER)) made_new(0xe4, 0x7b6180, 0u);
}
void *writer() { return called<void *>(0x402f70); }
void picture_drawn(const Rect &where, uint32_t picture) { tell(0x6957f0, writer(), &where, picture, 0u, 0u); }
struct Picture {   // one by its name
    uint32_t found[7];
    uint32_t its;
    explicit Picture(const char *name) : its(in(tell<void *>(0x41cb90, found, name, (uint32_t)PICTURES, 1u), 8)) {}
    ~Picture() { of(0xbd1880, found); }
};
struct Name { uint32_t words[5]; };
uint32_t picture_named(const char *name) { return Picture(name).its; }

// a sound where something is
uint8_t *sound_made(uint32_t which, const float *from) {
    const Place place = {from[0], from[1], from[2]}, still = {};
    return (uint8_t *)made_new(SOUND_SIZE, 0x47d160, 0u, 0u, which, &place, &still, 0u);
}
enum : uint32_t { SOUND_IS_OWN = 0x13, SOUND_FULL = 0x1c, SOUND_NAME = 0x44, ITS_NEAR = 0x80, ITS_FAR = 0x84 };

// ---- 0xaf1290 ------------------------------------------------------------------------------------------------------------------------------------------------------
Exact __fastcall mix_worth(uint8_t *self) {   // more for each that is in it, less for those that it has already
    g_repeats_zzzzzza++;
    enum : uint32_t { OF = 0x5c, KIND = 0x1341354, LIST = 0x4c, MANY = 0x50, ITS_KIND = 0x13ce600, SIZE = 0x1c };
    Exact level;
    __asm__("fldln2; fxch; fyl2x" : "=t"(level) : "0"((Exact)(of<int32_t>(0x989080, other<KIND>(self, OF)) + 1)));
    const float grown = kept(level * 4.0f);
    const auto its = [self](int32_t i) { return other<ITS_KIND>(in<uint8_t *>(self, LIST), i * SIZE); };
    float all = 1;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        void *const one = its(i);
        float less = 0.7f;
        for (int32_t before = 0; before < i; before++)
            if (its(before) == one) less = kept((1.0f / (Exact)(i + 1 - before) + 1.0f) * less);
        all = kept(1.0f - (Exact)less + all);
    }
    return (Exact)all * 8.0f + grown;
}

// ---- 0xa9a4c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall water_moved(uint8_t *self, const float *mouse) {   // a square's height, as far as the mouse was moved; those above and below are looked at again
    g_repeats_zzzzzza++;
    enum : uint32_t { SQUARES = 0x198, SQUARES_KIND = 0x13ce3d8, WINDOW = 0x1b4, X = 0x1b8, Z = 0x1b9, OWN = 0x1bc, FROM = 0x1d4, SCALE = 0x1d8, HEIGHTS = 0x1106d08, LAYERS = 0x13cdfe4 };
    enum Square : uint32_t { LEVEL = 0x124, IS_CHANGED = 0x20c };
    if (!other<SQUARES_KIND>(self, SQUARES)) return;
    const float moved = kept(((Exact)mouse[1] - in<float>(self, FROM)) * in<float>(self, SCALE) * at<float>(HEIGHTS));
    const int32_t level = whole(kept(not_below(moved)));
    const auto x = [self]() -> uint32_t { return self[X]; };
    const auto z = [self]() -> uint32_t { return self[Z]; };
    if (uint8_t *const square = tell<uint8_t *>(0xabd410, other<SQUARES_KIND>(self, SQUARES), x(), z())) {
        const int32_t before = in<int32_t>(square, LEVEL);
        if (before != level) {
            in<int32_t>(square, LEVEL) = level;
            of(0xabaef0, square);
            square[IS_CHANGED] = 1;
            of(0xaaf4e0, square);
            of(0xaaf680, square);
            of(0xab51b0, square);
            tell(0xabb3c0, square, 1u, 0u);
            const int32_t both[] = {before, level};
            for (const int32_t each : both)
                if (void *const layer = tell<void *>(0xa9f090, at<void *>(LAYERS), in<int32_t>(self, OWN) + each)) tell(0xabf250, layer, x() - 1, z() - 1, x() + 1, z() + 1);
        }
    }
    void *const squares = other<SQUARES_KIND>(self, SQUARES);
    const uint32_t shown = tell(0xabd910, squares, x(), z(), x(), z());
    if (void *const window = in<void *>(self, WINDOW)) tell(0x6c2e80, window, shown);
}

// ---- 0xac6000 ------------------------------------------------------------------------------------------------------------------------------------------------------
float *__thiscall slide_end_at(uint8_t *self, float *to) {   // where one side of a pool's piece is
    g_repeats_zzzzzza++;
    enum : uint32_t { TILE = 4, FLAGS = 0x20, IS_LOW = 1, SIDE = 0x21, PLACE = 0x40, DEEP = 0x124, LEVEL = 0x138, SIDES = 9 };
    constexpr float ABOVE = 0.35f, HALF = 1.5f;
    const auto tile = [self] { return other<POOL_TILE>(self, TILE); };
    float where[4];
    where[3] = FLT_MAX;
    tell(0x843c30, tile() + PLACE, where);
    const int32_t level = in<int32_t>(tile(), LEVEL);
    const int32_t high = tell<int32_t>(0xaba650, tile(), (uint32_t)self[SIDE]) + level;
    Exact x = where[0], y = (Exact)high + ABOVE + where[1];
    float z = where[2];
    if (self[FLAGS] & IS_LOW) y += kept((Exact)in<int32_t>(tile(), DEEP));
    const uint32_t side = self[SIDE];
    if (side < SIDES) {
        if (side / 3 == 0) z = kept((Exact)z + HALF);
        else if (side / 3 == 2) z = kept((Exact)z - HALF);
        if (side % 3 == 0) x -= HALF;
        else if (side % 3 == 2) x += HALF;
    }
    to[0] = kept(x), to[1] = kept(y), to[2] = z;
    return to;
}

// ---- 0xb44a30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_named(uint8_t *self) {   // its kind and its name shown over where it is
    g_repeats_zzzzzza++;
    enum : uint32_t { SHOWN = 0x5c, SHOWN_KIND = 0x13d0168, KEEPER = 0x13ceee8, MARKER = 0x50, PLACE = 0x40, IS_ON = 0x1103b9c, NOTES = 0x13064e8, KINDS = 0xb8, AT = 0x80 };
    uint8_t *const its = other<SHOWN_KIND>(self, SHOWN);
    tell(0xb76290, in<void *>(at<void *>(KEEPER), MARKER), its ? its + PLACE : nullptr);
    if (!at(IS_ON) || !at(NOTES) || !self) return;
    uint8_t *const animal = part_in(self, ANIMAL);
    if (!animal) return;
    Text whole_text;
    {
        Text name, kind, line;
        const Block *const its_name = tell<const Block *>(0xb37860, animal, &name.block);
        void *const its_kind = ask<void *>(animal + KINDS, 0, &kind.block);
        tell(0x403bb0, tell<void *>(0x403be0, its_kind, &line.block, "\n"), &whole_text.block, its_name);
        // (let go of in the order they were joined)
        let_go(line.handed_over());
        let_go(kind.handed_over());
    }
    float where[4];
    memcpy(where, other<SHOWN_KIND>(self, SHOWN) + AT, sizeof(where));
    float room[4];
    const float *const head = tell<const float *>(0xb354d0, animal, room);
    where[1] = kept((Exact)head[1] + where[1] + 1.0f);
    tell(0x7516e0, at<void *>(NOTES), where, whole_text.shared(), self, 0u);
}

// ---- 0xb6f6d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall nearest_in(uint8_t *self, const float *from, int32_t yard) {   // of those within the same fences
    g_repeats_zzzzzza++;
    enum : uint32_t { ALL = 0xb0, MANY = 0xb4, KIND = 0x13ce714, SIZE = 0x1c, PLACE = 0x40, GRID = 0x54 };
    struct Yards { uint32_t unknown[0x19]; int32_t wide, high; uint8_t *cells; };
    static_assert(offsetof(Yards, wide) == 0x64);
    enum : uint32_t { CELL = 0x18 };
    void *const land = called<void *>(0x40a090);
    made_known(land);
    void *const grid = in<void *>(land, GRID);
    const auto one = [self](int32_t i) { return other<KIND>(in<uint8_t *>(self, ALL), i * SIZE); };
    uint8_t *best = nullptr;
    float least = 0;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        if (!one(i)) continue;
        Place place;
        memcpy(&place, one(i) + PLACE, sizeof(place));
        uint8_t x, z;
        tell(0x8bcc90, grid, place.x, place.z, &x, &z);
        const Yards &yards = *called<const Yards *>(0x491140);
        const int32_t its = x < yards.wide && z < yards.high ? in<int32_t>(yards.cells, (yards.wide * z + x) * CELL) : -1;
        if (its != yard) continue;
        const Exact dx = (Exact)from[0] - place.x, dy = (Exact)from[1] - place.y, dz = (Exact)from[2] - place.z;
        const float far_off = kept(dz * dz + dy * dy + dx * dx);
        if (best && !(far_off < least)) continue;
        best = one(i);
        least = far_off;
    }
    return best;
}

// ---- 0x8b07b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall camera_swung(uint8_t *self) {   // about what it looks at, always as far away
    g_repeats_zzzzzza++;
    enum : uint32_t { AT = 0xe0, ABOUT = 0xf0, ROWS = 0x100, TURNS = 0x130, ANGLE = 0x140, CAMERA = 0x158 };
    enum Camera : uint32_t { ITS_ROWS = 0x120, ITS_TURNS = 0x150, ITS_PLACE = 0x160, CHANGED = 0x1a4, IS_CHILD = 0x1a7, OWN = 2, OWN_AND_ALL = 3 };
    enum : int32_t { MANY_TURNS = 100 };
    constexpr float FAR_OFF = -1.98f;
    Turned turned;
    for (uint32_t i = 0; i < 3; i++) memcpy(turned.rows[i], self + ROWS + i * 0x10, sizeof(Place)), turned.rows[i][3] = FLT_MAX;
    turned.turns = in<int32_t>(self, TURNS);
    tell(0xbeddc0, &turned, in(self, ANGLE));
    if (++turned.turns > MANY_TURNS) {
        tell(0xbedac0, &turned, turned.rows[2], turned.rows[1]);
        turned.turns = 0;
    }
    uint8_t *const camera = in<uint8_t *>(self, CAMERA);
    const auto changed = [camera] { in<uint16_t>(camera, CHANGED) |= (uint16_t)(camera[IS_CHILD] ? OWN_AND_ALL : OWN); };
    for (uint32_t i = 0; i < 3; i++) memcpy(camera + ITS_ROWS + i * 0x10, turned.rows[i], sizeof(Place));
    in<int32_t>(camera, ITS_TURNS) = turned.turns;
    changed();
    const float *const ahead = turned.rows[2], *const about = &in<float>(self, ABOUT);
    const Exact x = (Exact)ahead[0] * FAR_OFF + about[0], y = (Exact)kept((Exact)ahead[1] * FAR_OFF) + about[1], z = (Exact)kept((Exact)ahead[2] * FAR_OFF) + about[2];
    float *const place = &in<float>(self, AT);
    place[2] = kept(z), place[0] = kept(x), place[1] = kept(y);
    memcpy(camera + ITS_PLACE, place, sizeof(Place));
    changed();
}

// ---- 0xae2670 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall colours_row_drawn(uint8_t *self) {   // squares in turn dark and light, and a picture on each
    g_repeats_zzzzzza++;
    enum : uint32_t { LIST = 0xf0, ALL = 0x40, MANY = 0x4c, SIZE = 0x1c, KIND = 0x13ce570, PICTURE = 0x58, DARK = 0xff000000, LIGHT = 0xffb2b2b2 };
    constexpr float FIRST = 2, EDGE = 2, SIDE = 32, STEP = 36;
    of(0x6ace50, self);
    float x = FIRST;
    for (uint32_t i = 0; wide_exactly(self) > x; i++) {
        const uint32_t colour = i & 1 ? DARK : LIGHT;
        const Rect where = {kept((Exact)x - EDGE), 0, kept((Exact)x + (SIDE + EDGE)), STEP};
        tell(0x694e90, writer(), &where, &colour);
        x = kept((Exact)x + STEP);
    }
    x = FIRST;
    if (!in(self, LIST)) return;
    const auto list = [self] { return in<uint8_t *>(self, LIST); };
    for (int32_t i = 0; i < in<int32_t>(list(), MANY); i++) {
        if (const uint32_t picture = of(0x45b400, other<KIND>(in<uint8_t *>(list(), ALL), i * SIZE) + PICTURE)) {
            const Rect where = {x, EDGE, kept((Exact)x + SIDE), SIDE + EDGE};
            tell(0x6950b0, writer(), &where, picture, 0u, 0u, 0u);
        }
        x = kept((Exact)x + STEP);
    }
}

// ---- 0x4b0760 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall train_pushed(uint8_t *self) {   // the ends of a powered train looked ahead of; and each car's loudness begun anew
    g_repeats_zzzzzza++;
    struct Car { Car *next, *prev; uint8_t *its; };
    enum : uint32_t { FIRST = 0xcc, LAST = 0xdc, FLAGS = 0xe4, IS_LOUD = 0x4000, HELD = 0x358, HELD_TOO = 0x364, BEFORE = 0x38c, MANY = 0x394, DRIVE = 0x3a8, PIECE_AT = 0x3ac };
    enum Drive : uint32_t { ITS_FLAGS = 4, OTHER = 0x18, IS_POWERED = 0x80000 };
    enum Its : uint32_t { STATE = 0xb0, IS_MOVING = 3, STEPPED = 0x44, LOOKED = 0x48, AHEAD = 0x70, AT = 0x80 };
    enum : uint32_t { DESIGN = 0x94, SOUNDS = 0x84 };
    constexpr float FAR_OFF = 2.5f;
    void *const drive = in<void *>(self, DRIVE);
    const bool is_powered = in(of<uint8_t>(0xbb5120, drive) ? in<void *>(drive, 0) : in<void *>(drive, OTHER), ITS_FLAGS) & IS_POWERED;
    const auto there = [](Car *car) { return car && car->next ? car : nullptr; };
    const auto one_before = [](Car *car) { return car->prev && car->prev->prev ? car->prev : nullptr; };
    Car *next;
    for (Car *car = there(in<Car *>(self, FIRST)); car; car = next) {
        next = there(car->next);
        if (!of(0x4d1840, car->its) || of(0x4d1880, car->its)) continue;
        const bool is_moving = in(car->its, STATE) == IS_MOVING;
        ask(car->its, STEPPED);
        if (!is_powered || !is_moving) continue;
        if (!(next && one_before(next) == car) && one_before((Car *)(self + LAST - 4)) != car) continue;
        const uint8_t *const place = of<const uint8_t *>(0x4d1840, car->its);
        const float *const ahead = &in<float>((void *)place, AHEAD), *const its = &in<float>((void *)place, AT);
        float from[4], to[4];
        memcpy(from, its, sizeof(Place));
        to[0] = kept((Exact)ahead[0] * FAR_OFF + its[0]), to[1] = kept((Exact)ahead[1] * FAR_OFF + its[1]), to[2] = kept((Exact)kept((Exact)ahead[2] * FAR_OFF) + its[2]);
        ask(car->its, LOOKED, from, to);
    }
    if (!(in(self, FLAGS) & IS_LOUD)) return;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint32_t &held = in<uint32_t *>(self, HELD)[i];
        if (held) {
            held = 0;
            in<uint32_t *>(self, HELD_TOO)[i] = 0;
        }
        const uint32_t now = tell(0x4afef0, self, i);
        void *const design = other<ATTRACTION>(other<PLACED>(self, PIECE_AT), DESIGN);
        const auto before = [=]() -> uint32_t & { return in<uint32_t *>(self, BEFORE)[i]; };
        tell(0x869950, in<void *>(design, SOUNDS), before(), now);
        before() = now;
    }
}

// ---- 0x4c89b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall camera_on_ride(uint8_t *self, float time) {   // (always)
    g_repeats_zzzzzza++;
    struct Step { float time; uint32_t unknown[3]; float rows[4][4]; } step;
    static_assert(offsetof(Step, rows) == 0x10);
    enum : uint32_t { MOVER = 0x5c, MOVER_KIND = 0x12f5300, TIME = 0x7c, HOW = 0xc4, SEAT_NOW = 0xdc, TABLE = 0xf32724 };
    enum How : uint32_t { NOT = 0, FREE = 3, BESIDE, BEHIND, BEHIND_TOO };
    in<float>(self, TIME) = kept((Exact)time + in<float>(self, TIME));
    const uint32_t seat = in(self, SEAT_NOW);
    step.time = time;
    for (float (&row)[4] : step.rows) row[3] = FLT_MAX;
    if (!tell<uint8_t>(0x4c7600, self, &step)) {
        void *const mover = other<MOVER_KIND>(self, MOVER);
        kept_anew(self + MOVER, TABLE, nullptr, 0x4c5240);
        deleted(mover);
        return 1;
    }
    const float *const v = step.rows[2];
    float *const side = step.rows[3];   // (square to it and to straight up)
    const Exact none = (Exact)v[1] * 0.0f;
    const Exact x = none - v[2], y = (Exact)v[2] * 0.0f - (Exact)v[0] * 0.0f;
    side[2] = kept((Exact)v[0] - none), side[0] = kept(x), side[1] = kept(y);
    const auto moved = [&](uint32_t how) { tell(how, self, &step); };
    switch (in(self, HOW)) {
        case NOT: break;
        case FREE: moved(0x4c59f0); break;
        case BESIDE: moved(0x4c7e40); break;
        case BEHIND:
        case BEHIND_TOO: moved(0x4c5a90); break;
        default:
            static const uint32_t ALL[] = {0x4c84e0, 0x4c8740, 0x4c5620, 0x4c4ba0};
            for (const uint32_t how : ALL) moved(how);
            if (in(self, SEAT_NOW) != seat) moved(0x4c82f0);
            moved(0x4c8230);
    }
    return 1;
}

// ---- 0x85ae60 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shadow_shaped(uint8_t *self, uint32_t shape, uint32_t from, uint32_t whose) {   // its picture as large as it needs
    g_repeats_zzzzzza++;
    enum : uint32_t { SHAPE = 0x14, FROM = 0x18, WHOSE = 0x1c, SIZE = 0x20, DEEP = 0x24, SHADER = 0x28, FINE = 0x174, IS_PLAIN = 0x10, IS_DEEP = 0x1106dc1, SHADERS = 0x13d0e04 };
    const auto settings = [] { return called<uint8_t *>(0x8ea330); };
    in(self, SHAPE) = shape, in(self, FROM) = from, in(self, WHOSE) = whose;
    const float fine = in<float>(settings(), FINE);
    float rows[3][4];
    for (float (&row)[4] : rows) row[3] = FLT_MAX;
    ((uint32_t(__fastcall *)(uint32_t, uint32_t, void *))0x864760)(in(self, SHAPE), in(self, FROM), rows);
    const auto long_as = [fine](const float (&v)[4]) { return whole(root((Exact)v[2] * v[2] + (Exact)v[1] * v[1] + (Exact)v[0] * v[0]) * fine); };
    const int32_t both[] = {long_as(rows[1]), long_as(rows[2])};
    int32_t size = 0;
    for (int32_t each : both) {
        each = each < 8 ? 8 : each > 0x100 ? 0x100 : each;
        int32_t its = 0;
        while (1 << its < each) its++;
        if (its > size) size = its;
    }
    in<int32_t>(self, SIZE) = size;
    in(self, DEEP) = 16;
    if (!settings()[IS_PLAIN]) in(self, DEEP) = at<uint8_t>(IS_DEEP) ? 32 : 16;
    const Text name(made_by(0xbcfb10, "ShapeShadow"));
    in(self, SHADER) = tell(0xbdf160, at<void *>(SHADERS), &name.block);
}

// ---- 0x7d2d00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall climber_timed(uint8_t *self, float time) {   // up to the slide, a while of waiting, and down
    g_repeats_zzzzzza++;
    enum : uint32_t { TILE = 0x1bc, SIDE = 0x2b8, STATE = 0x190, HOW = 0x194, POSE = 0xb8, POSED = 0xbc, QUICK = 0x118, UNTIL = 0x1a4, KIND = 0x120, IS_SLIDE = 4, LONG = 0xfc35d8, AWAY = 0x103, CLIMBS = 0x105 };
    enum How : uint32_t { WALKS = 0, WAITS, LEAVES };
    enum Pose : uint32_t { STANDING = 0x45, WAITING, LEAVING };
    const auto away = [self] { tell(0x7cd220, self, (uint32_t)AWAY, 0u); };
    const auto posed = [self](uint32_t pose) { in(self, POSE) = pose, in(self, POSED) = 0; };
    const auto is_past = [self] { return in<float>(self, POSED) > at<float>(LONG + in(self, POSE) * 4); };
    uint8_t *const object = in<uint8_t *>(in<uint8_t *>(self, TILE + 4), 0xc);
    uint8_t *const tile = object ? part_in(object, POOL_TILE) : nullptr;
    if (!tile || in(tile, KIND) != IS_SLIDE || !tell<uint8_t>(0xab3a80, tile, in(self, SIDE), self)) away();
    if (in(self, STATE) == CLIMBS && in(self, HOW) == WALKS) {
        in(self, POSE) = 0;
        float rows[4][4];
        tell(0xaae4a0, tile, rows, in(self, SIDE));
        const float step = kept((Exact)time * in<float>(self, QUICK));
        const Place place = {rows[3][0], rows[3][1], rows[3][2]}, ahead = {rows[2][0], rows[2][1], rows[2][2]};
        if (tell<uint8_t>(0x7c2f40, self, &place, &ahead, step)) of(0x7c3ec0, self);
        else {
            posed(STANDING);
            in(self, HOW) = WAITS;
            in<float>(self, UNTIL) = kept((called<Exact>(0x475180) + 1.0f) * 30.0f);
        }
    }
    if (in(self, STATE) != CLIMBS) return;
    if (in(self, HOW) == WAITS) {
        if (in(self, POSE) != STANDING) in(self, POSE) = WAITING;
        else if (is_past()) posed(WAITING);
        const Exact left = (Exact)in<float>(self, UNTIL) - time;
        in<float>(self, UNTIL) = kept(left);
        if (left < 0) {
            posed(LEAVING);
            in(self, HOW) = LEAVES;
        }
    }
    if (in(self, HOW) == LEAVES && is_past()) away();
}

// ---- 0x7d56d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall person_dried(uint8_t *self) {   // what they held let go of; and those near them told of it
    g_repeats_zzzzzza++;
    struct Told { uint32_t table; void *found[0x40]; uint32_t many; void *who; void *room; uint32_t rooms, unknown; };
    static_assert(offsetof(Told, many) == 0x104 && sizeof(Told) == 0x118);
    enum : uint32_t { STATE = 0x190, DRY = 0x101, SINCE = 0x3d8, HOLDS = 0x3dc, PLACE = 0x80, STARTED = 0xa4, TABLE = 0xf71d14 };
    static const float FAR_OFF[] = {5, 0.5f, 5};
    in(self, STATE) = DRY;
    in(self, SINCE) = 0;
    tell(0x7d3fb0, self, 0u);
    if (void *const holds = in<void *>(self, HOLDS)) {
        of(0xa7a100, holds);
        if (void *const its = in<void *>(self, HOLDS)) {
            of(0xa79ee0, its);
            destroyed(its);
        }
        in(self, HOLDS) = 0;
    }
    Told told;
    told.many = 0, told.table = TABLE, told.who = self, told.rooms = 0;
    told.room = room_for_many(0);
    told.unknown = 0;
    const float *const at_place = &in<float>(self, PLACE);
    float low[4], high[4];
    for (uint32_t i = 0; i < 3; i++) low[i] = kept((Exact)at_place[i] - FAR_OFF[i]), high[i] = kept((Exact)at_place[i] + FAR_OFF[i]);
    finder_there();
    tell(0x7bb4d0, at<void *>(FINDER), low, high, &told);
    of(0x7d4410, &told);
    ask(self, STARTED, 0u, 1u);
    if (told.room) freed(told.room);
}

// ---- 0x6ae890 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall window_darkened(uint8_t *self, uint8_t is_whole) {   // in its own shape
    g_repeats_zzzzzza++;
    enum : uint32_t { SHAPED = 0x2c, PART = 0x66ffffff, WHOLE = 0x66000000 };
    enum Shape : uint32_t { SQUARE = 0, CIRCLE, DIALOG, LOZENGE, SHAPES };
    static const char *const NAMES[] = {nullptr, "GUIHighlightMask_Circle_Darken", "GUIHighlightMask_Dialog_Darken", "GUIHighlightMask_LozengeWithShadow_Darken"};
    constexpr float EDGE_WIDE = 3;
    writer_there();
    void *const its = at<void *>(WRITER);
    Rect where = {0, 0, wide(self), kept(high_exactly(self))};
    if (!is_whole && ask(self, SHAPED) == CIRCLE) {
        where.right = kept((Exact)where.right + EDGE_WIDE), where.bottom = kept((Exact)where.bottom + EDGE_WIDE);
        where.left = -EDGE_WIDE, where.top = -EDGE_WIDE;
    }
    const uint32_t colour = is_whole ? WHOLE : PART, shape = ask(self, SHAPED);
    if (shape >= SHAPES) return;
    if (shape == SQUARE) return (void)tell(0x694e90, its, &where, &colour);
    const Picture picture(NAMES[shape]);
    tell(0x6957f0, its, &where, picture.its, &colour, 0u);
}

// ---- 0x61fd30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall notices_timed(uint8_t *self, float time) {   // the old ones go, the others are moved together; from the newest back, round the row
    g_repeats_zzzzzza++;
    enum : uint32_t { ROW = 0x40, MANY = 0x44, NEXT = 0x48, WINDOW = 0x50, THERE = 0x54, SIZE = 0x14, NOTICE = 0x12f57bc, AGE = 0x5c, IS_WANTED = 0x20 };
    constexpr float OLDEST = 1200;
    made_known(self);
    const auto before = [self](int32_t i) { return i - 1 < 0 ? in<int32_t>(self, MANY) - 1 : i - 1; };
    const auto slot = [self](int32_t i) { return in<uint8_t *>(self, ROW) + i * SIZE; };
    bool is_changed = false;
    int32_t now = before(in<int32_t>(self, NEXT)), put = now;
    do {
        uint8_t *const one = slot(now);
        const auto object = [one] { return in<uint8_t *>(in<uint8_t *>(one, 4), 0xc); };
        uint8_t *const its = object();
        if (!its) break;
        uint8_t *const notice = part_in(its, NOTICE);
        bool is_kept = false;
        if (notice) {
            const Exact age = (Exact)time + in<float>(notice, AGE);
            in<float>(notice, AGE) = kept(age);
            is_kept = !(age > OLDEST) && ask<uint8_t>(notice, IS_WANTED);
        }
        if (is_kept) {
            if (put != now) {
                refers_as(slot(put), slot(now));
                reference(slot(now), 0).let_go();
            }
            put = before(put);
        } else {
            deleted(notice ? notice : in<uint8_t *>(in<uint8_t *>(slot(now), 4), 0xc));
            reference(slot(now), 0).let_go();
            in(self, THERE)--;
            is_changed = true;
            of(0x61f3f0, in<void *>(self, WINDOW));
        }
        now = before(now);
    } while (now != in<int32_t>(self, NEXT));
    if (is_changed) tell(0x61ef90, in<void *>(self, WINDOW), 0u);
}

// ---- 0x7b1750 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall rider_let_off(uint8_t *self) {   // a little back from where they stood
    g_repeats_zzzzzza++;
    enum : uint32_t { TIMER = 0x130, WHO = 0x134, IS_WAITING = 0x175, IS_ANY = 0x10edcd8 };
    enum Who : uint32_t { AHEAD = 0x60, PLACE = 0x80, IS_PLACED = 0x8c, POSE = 0xb8, POSED = 0xbc, KIND = 0x120, KIND_TOO, GOES = 0x3d4, LEFT_IT = 0xe4, NOT_ONE = 8, STANDS = 0x23 };
    uint8_t *const object = in<uint8_t *>(in<uint8_t *>(self, WHO + 4), 0xc);
    uint8_t *const who = object ? part_in(object, PERSON) : nullptr;
    reference(self, WHO).let_go();
    of(0x7e4180, in<void *>(self, TIMER));
    if (who[KIND] != NOT_ONE) {
        Place ahead;
        memcpy(&ahead, who + AHEAD, sizeof(ahead));
        const Exact back = ((Exact(__fastcall *)(uint32_t, uint32_t, uint32_t))0x7b05e0)(who[KIND], who[KIND_TOO], 0);
        float *const place = &in<float>(who, PLACE);
        in<float>(who, IS_PLACED) = 1;
        place[2] = kept(place[2] - ahead.z * back);
        place[0] = kept((Exact)place[0] - kept(ahead.x * back));
        place[1] = kept((Exact)place[1] - kept(ahead.y * back));
    }
    in(who, POSE) = STANDS;
    in(who, POSED) = 0;
    if (self[IS_WAITING] && at(IS_ANY)) {
        of(0x7c3c60, who);
        in(who, GOES) = 0;
        tell(0x7cfa20, who, 0u, 0u);
    } else ask(who, LEFT_IT);
}

// ---- 0x7891e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall money_drawn(uint8_t *self) {   // coins and notes in rows from the bottom up, closer together the more there are
    g_repeats_zzzzzza++;
    enum : uint32_t { WORTH = 0xdc, KINDS = 0xe0, MANY = 0xe8, FROM = 0xec };
    struct Close { int32_t above; float across, up; };
    static const Close CLOSE[] = {{618, 2, 4}, {400, 3, 4}, {250, 4, 4}, {120, 5, 5}, {100, 6, 8}};
    static const uint32_t KIND_PICTURES[] = {0x12fd810, 0x1302fac, 0x1301dd8};
    constexpr float WIDE = 13, HIGH = 12, EDGES = 26;
    of(0x6ace50, self);
    float x = 0, y = kept((Exact)in<float>(in<void *>(self, FROM), TOP) - HIGH - 1.0f), across = 8, up = 8;
    for (const Close &each : CLOSE)
        if (in<int32_t>(self, WORTH) > each.above) {
            across = each.across, up = each.up;
            break;
        }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const Rect where = {x, y, kept((Exact)x + WIDE), kept((Exact)y + HIGH)};
        const uint32_t kind = in<const uint32_t *>(self, KINDS)[i];
        if (kind < 3) {
            const uint32_t picture = at(KIND_PICTURES[kind]);
            picture_drawn(where, picture);
        }
        x = kept((Exact)across + x);
        if (wide_exactly(self) - EDGES < x) {
            const Exact higher = (Exact)y - up;
            x = 0;
            y = kept(higher);
            if (higher < 0) break;
        }
    }
}

// ---- 0x8436d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall tours_timed(uint8_t *self, const void *step) {   // (told as the second of its bases)
    g_repeats_zzzzzza++;
    enum : uint32_t { BASE = 0x30, STEP_LONG = 0xc, TOURS = 0x30, MANY = 0x34, RATE_AFTER = 0x9c, IS_NIGHT = 0xf8, NIGHT = 0x10edc28, RATE = 0x10f07a4, KEEPER = 0x10ffa14, TIMES = 0x130b740, HAS_STOPS = 0x9c, PARK = 0x1306194, RATES = 0x60, WHICH = 0x64 };
    constexpr float AGAIN = 120;
    const auto time = [step] { return in((void *)step, STEP_LONG); };
    uint8_t *const base = self - BASE;
    tell(0x842870, base, time());
    const Exact left = (Exact)in<float>(self, RATE_AFTER) - in<float>((void *)step, STEP_LONG);
    in<float>(self, RATE_AFTER) = kept(left);
    if (left < 0) {
        in<float>(self, RATE_AFTER) = AGAIN;
        const float all = kept(called<Exact>(0x7e9130));
        const auto rate = [] {
            void *park = at<void *>(PARK);
            if (!park) park = called<void *>(0x708520);
            return in<const float *>(park, RATES)[in(park, WHICH)];
        };
        at<float>(RATE) = rate() < 1.0f ? 0 : kept(1.0f / (all / ((Exact)rate() + 1.0f) * 25.0f + 1.0f));
    }
    of(0x40d430, at<void *>(KEEPER));
    {
        const Timed timed(TIMES);
        for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
            void *const tour = in<void **>(self, TOURS)[i];
            if (in(tour, HAS_STOPS)) tell(0x82f710, tour, time());
        }
    }
    const bool is_night = at(NIGHT) != 0;
    if ((in(self, IS_NIGHT) != 0) != is_night) tell(0x840860, base, (uint32_t)is_night);
}

// ---- 0xac86e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall bar_drawn(uint8_t *self) {   // its two ends as wide as they are, the rest between
    g_repeats_zzzzzza++;
    struct Size { uint32_t unknown[4]; float wide, high; };
    of(0x6ace50, self);
    const uint32_t middle = picture_named("Blender_Bar_Mid"), left = picture_named("Blender_Bar_Left"), right = picture_named("Blender_Bar_Right");
    const auto size = [](uint32_t picture) -> const Size & { return *in<const Size *>(in<void *>((void *)(uintptr_t)picture, 0xc), 4); };
    const Size &first = size(left), &last = size(right);
    const float all = wide(self), from = kept(wide_exactly(self) - last.wide);
    const Rect parts[] = {{0, 0, first.wide, first.high}, {first.wide, 0, from, last.high}, {from, 0, all, last.high}};
    const uint32_t pictures[] = {left, middle, right};
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t colour = WHITE;
        writer_there();
        tell(0x6957f0, at<void *>(WRITER), &parts[i], pictures[i], &colour, 0u);
    }
}

// ---- 0x48daa0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall camera_row_made(uint8_t *self, uint8_t *camera) {
    g_repeats_zzzzzza++;
    enum : uint32_t { FOCUS = 0xd4, FIRST, CAMERA = 0xe4, TIME = 0xe0, HOW = 6, BUTTON_SIZE = 0x13c, NUMBER_SIZE = 0x220, FLAGS = 0x94, IS_OFF = 0x400000, SHOWS = 0x124, ITS_TIME = 0x74, SECOND = 0x40, DIGITS = 0xf516dc };
    struct Button { const char *name; Rect where; };
    static const Button BUTTONS[] = {{"Focus", {0, 0, 80, 24}}, {"VP1", {90, 0, 170, 24}}, {"VP2", {180, 0, 260, 24}}};
    tell(0x6af7e0, self, 0u, 0u);
    in(self, 0) = 0xf2e498, in(self, 4) = 0xf2e480;
    in<void *>(self, CAMERA) = camera;
    for (uint32_t i = 0; i < 3; i++) {
        void *const button = made_new(BUTTON_SIZE, 0x67be80, 0u, 0u, 0x14u, 1u);
        in<void *>(self, FOCUS + i * 4) = button;
        tell(0x67bb20, button, BUTTONS[i].name);
        const Rect where = BUTTONS[i].where;
        tell(0x6b1640, in<void *>(self, FOCUS + i * 4), (uint32_t)HOW, self, &where);
    }
    void *const time = made_new(NUMBER_SIZE, 0x6846f0, 0u, 0u, at(DIGITS), 0u);
    in<void *>(self, TIME) = time;
    in<uint8_t *>(time, SHOWS) = in<uint8_t *>(self, CAMERA) + ITS_TIME;
    const Rect where = {270, 2, 350, 22};
    tell(0x6b1640, in<void *>(self, TIME), (uint32_t)HOW, self, &where);
    const float *const second = &in<float>(camera, SECOND);
    if (second[0] == 0 && second[1] == 0 && second[2] == 0)
        for (uint32_t i = 1; i < 3; i++) in(in<void *>(self, FOCUS + i * 4), FLAGS) |= IS_OFF;
    return self;
}

// ---- 0x574740 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_shuttled(uint8_t *self, const float *stops) {   // turned back at the end of what it is on, or begun when it stands
    g_repeats_zzzzzza++;
    enum : uint32_t { TRAIN_AT = 0x44, FRONT = 0x68, LONG = 0x6c, SPEED = 0x70, WHICH = 0xbc, IS_THERE = 0x238, IS_HELD = 0x70, SOUNDED = 0x34, TURNS = 0x17, BEGINS = 0x1b };
    enum Stretches : uint32_t { ALL = 0x110, MANY = 0x114, SIZE = 0x30, FROM = 4, UNTIL = 0x10 };
    constexpr float NEARLY = 0.01f;
    const auto track = [self] { return of<void *>(0x564420, self); };
    const auto stretch = [=] {
        const int32_t which = in<int32_t>(self, WHICH);
        return in<uint8_t *>(track(), ALL) + which * SIZE;
    };
    const auto within = [=](float *where) { tell(0x5dbcd0, track(), where); };
    const auto is_passed = [](float from, float to, float speed, float where) { return ((uint8_t(__stdcall *)(float, float, float, float))0x59a1e0)(from, to, speed, where); };
    const auto turned = [self] {
        self[IS_THERE] = 0;
        ask(self, SOUNDED, (uint32_t)TURNS);
    };
    const int32_t which = in<int32_t>(self, WHICH);
    if (which >= 0 && which < in<int32_t>(track(), MANY)) {
        const float longer = kept(of<Exact>(0x5d37d0, stretch()));
        const uint32_t end = of(0x5d37b0, stretch());
        if (end == 1) {
            float where = kept((Exact)in<float>(stretch(), FROM) + longer + NEARLY);
            within(&where);
            const float speed = in<float>(self, SPEED), back = kept(of<Exact>(0x5657b0, self));
            if (is_passed(stops[2], back, speed, where)) {
                in<float>(self, FRONT) = kept((Exact)in<float>(self, LONG) + where);
                within(&in<float>(self, FRONT));
                return turned();
            }
        } else if (end == 0) {
            float where = kept((Exact)in<float>(stretch(), UNTIL) + longer - NEARLY);
            within(&where);
            if (is_passed(stops[1], in<float>(self, FRONT), in<float>(self, SPEED), where)) {
                in<float>(self, FRONT) = where;
                return turned();
            }
        }
    }
    if (!(in<float>(self, SPEED) == 0) || in(other<TRAIN>(self, TRAIN_AT), IS_HELD)) return;
    if (of(0x572570, self)) ask(self, SOUNDED, (uint32_t)BEGINS);
}

// ---- 0x9c7340 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall particle_added(uint8_t *self, const uint32_t *place, const uint32_t *speed, const uint8_t *rows, float life, uint32_t whose) {
    g_repeats_zzzzzza++;
    struct Particle {
        float life, size;
        uint32_t unknown8[2], place[4], speed[4];
        uint8_t rows[0x40];
        float turns;
        uint32_t unknown74;
        int32_t frame;
        uint8_t is_begun, unknown7D[3];
        uint32_t whose, unknown84[3];
    };
    static_assert(sizeof(Particle) == 0x90 && offsetof(Particle, turns) == 0x70 && offsetof(Particle, whose) == 0x80);
    enum : uint32_t { SIZE = 0x4c, UNLIKE = 0x50, ALL = 0x94, ROOM = 0x98, MANY = 0x9c };
    enum : int32_t { MORE = 100 };
    constexpr float LEAST = 0.05f;
    const auto by_chance = [] { return called<Exact>(0x475180) - 0.5f; };
    const int32_t many = in<int32_t>(self, MANY);
    if (many >= in<int32_t>(self, ROOM)) tell(0x9c71d0, self + ALL, many + MORE);
    Particle &one = in<Particle *>(self, ALL)[in<int32_t>(self, MANY)];
    one.life = life;
    const Exact unlike = by_chance() * in<float>(self, UNLIKE);
    one.size = kept((unlike + unlike + 1.0f) * in<float>(self, SIZE));
    if (one.size < LEAST) one.size = LEAST;
    memcpy(one.place, place, sizeof(Place));
    memcpy(one.speed, speed, sizeof(Place));
    for (uint32_t i = 0; i < 3; i++) memcpy(one.rows + i * 0x10, rows + i * 0x10, sizeof(Place));
    memcpy(one.rows + 0x30, rows + 0x30, 4);
    const Exact turns = by_chance();
    one.turns = kept(turns + turns);
    one.frame = -1;
    one.is_begun = 0;
    one.whose = whose;
    in<int32_t>(self, MANY)++;
}

// what may be switched on and off, a picture for each
enum : uint32_t { TOGGLES = 0x408, HINT = 0x9c };
struct Toggle { uint32_t bit, looks[5], hint; float left; };   // (the looks: up, up under the mouse, down, down under the mouse, off)
void *toggle_made(uint8_t *self, const Toggle &its) {
    void *const button = made_new(0x144, 0x68cd80, 0u, 0u, self + TOGGLES, its.bit, 0u, 0x22u);
    const uint32_t up = at(its.looks[0]);
    tell(0x67b710, button, up, at(its.looks[1]), at(its.looks[2]), at(its.looks[3]), at(its.looks[4]), up, 1u);
    return button;
}
void toggle_put(void *button, void *window, const Toggle &its) {
    enum : uint32_t { HOW = 6 };
    constexpr float DOWN = 18;
    tell(0xbd14e0, (uint8_t *)button + HINT, its.hint);
    const Rect where = {its.left, DOWN, kept(wide_exactly(button) + its.left), kept(high_exactly(button) + DOWN)};
    tell(0x6b1640, button, (uint32_t)HOW, window, &where);
}

// ---- 0x798fd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall three_toggles_made(uint8_t *self, void *window, uint32_t) {
    g_repeats_zzzzzza++;
    static const Toggle ALL[] = {
        {1, {0x12fa194, 0x12fc738, 0x12fe4c0, 0x1304634, 0x1300638}, 0x1300c6c, 39},
        {2, {0x12fc24c, 0x1305370, 0x130355c, 0x13038c0, 0x1304a40}, 0x12fef38, 58},
        {4, {0x12fd9d0, 0x1302f90, 0x12fce38, 0x1301ed4, 0x1301320}, 0x12fe704, 77},
    };
    for (const Toggle &each : ALL) toggle_put(toggle_made(self, each), window, each);
}

// ---- 0x73e790 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall two_toggles_made(uint8_t *self, void *window, uint32_t) {   // (as they are now)
    g_repeats_zzzzzza++;
    static const Toggle ALL[] = {
        {1, {0x12f8b60, 0x12f997c, 0x1300e6c, 0x12fa85c, 0x1300654}, 0x12fe950, 39},
        {2, {0x1301d84, 0x12fd864, 0x12fe9ac, 0x12f8700, 0x12fd3e8}, 0x1301414, 58},
    };
    for (const Toggle &each : ALL) {
        void *const button = toggle_made(self, each);
        tell(0x67a580, button, (uint32_t)((in(self, TOGGLES) & each.bit) != 0));
        toggle_put(button, window, each);
    }
}

// ---- 0xa4b8f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall units_shown(uint8_t *self, uint32_t one, uint32_t other_one) {   // which of the ways to say it fits, the last with more room
    g_repeats_zzzzzza++;
    enum : uint32_t { BOX = 0xf8, WORDS = 0xec, LOOKS = 0xe4, ENGLISH_LOOK = 0x12f9570, ENGLISH_WORDS = 0x12fe854 };
    static const uint32_t OTHERS[][2] = {{0x12f93cc, 0x12fd54c}, {0x1302388, 0x12fc490}};
    constexpr float MORE = 5;
    bool is_english;
    {
        Text current;
        const void *const its = of<const void *>(0x453630, &current.block);
        {
            const Text english(wide_text("English"));
            is_english = tell<int32_t>(0xbce970, (void *)its, &english.block) == 0;
        }
        is_english = is_english || called<uint8_t>(0x4533c0);
    }
    uint32_t look = at(ENGLISH_LOOK), hint = ENGLISH_WORDS;
    if (!is_english) {
        bool is_fit = false;
        for (const uint32_t (&each)[2] : OTHERS) {
            look = at(each[0]), hint = each[1];
            const uint32_t looks[2] = {look, look};
            is_fit = tell<uint8_t>(0xa4b4d0, self, one, other_one, hint, looks);
            if (is_fit) break;
        }
        if (!is_fit) {
            void *const box = in<void *>(self, BOX);
            const Exact left = (Exact)in<float>(box, LEFT) - MORE;
            const float top = in<float>(box, TOP);
            const Rect where = {kept(left), top, kept(wide_exactly(box) + 2 * MORE + left), kept(high_exactly(box) + top)};
            tell(0x6afaf0, box, &where);
        }
    }
    tell(0xbd14e0, in<uint8_t *>(self, BOX) + WORDS, hint);
    void *const box = in<void *>(self, BOX);
    in(box, LOOKS) = in(box, LOOKS + 4) = look;
}

// ---- 0x8e1480 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall land_brushed(uint8_t *self) {   // the corners of each square kept as they were, changed, and how much they are changed added up
    g_repeats_zzzzzza++;
    struct Brush { void *grid; uint8_t bounds[4]; float *now; float strength; void *from, *to; };
    static_assert(sizeof(Brush) == 0x18);
    enum : uint32_t { WAY = 0x12c, SHAPE = 0x13c, FROM = 0x150, TO = 0x170, BOUNDS = 0x194, BEFORE = 0x19c, NOW = 0x1a0, ALL = 0x1a4, WEIGHTS = 0x1a8, BRUSHED = 0xc };
    enum Land : uint32_t { GRID = 0x54, LOWEST = 0x84, HIGHEST = 0x88, GRID_WIDE = 4, CELLS = 0x24, CORNERS = 4, CELL = 6 };
    uint8_t *const land = called<uint8_t *>(0x40a090);
    made_known(land);
    const uint8_t *const bounds = self + BOUNDS;   // (the first column and row, the last)
    void *const grid = in<void *>(land, GRID);
    const auto each_corner = [bounds](const auto &what) {
        for (uint32_t z = bounds[1]; z <= bounds[3]; z++)
            for (uint32_t x = bounds[0]; x <= bounds[2]; x++)
                for (uint32_t corner = 0; corner < CORNERS; corner++) what(x, z, corner);
    };
    uint32_t *copied = in<uint32_t *>(self, BEFORE);
    each_corner([&](uint32_t x, uint32_t z, uint32_t corner) { *copied++ = in<const uint32_t *>(grid, CELLS)[(in<uint8_t>(grid, GRID_WIDE) * z + x) * CELL + corner]; });
    Brush brush = {grid, {}, in<float *>(self, NOW), *in<const float *>(self, WAY), self + FROM, self + TO};
    memcpy(brush.bounds, bounds, sizeof(brush.bounds));
    ask(in<void *>(self, SHAPE), BRUSHED, &brush, in(self, WEIGHTS));
    const float lowest = in<float>(land, LOWEST), highest = in<float>(land, HIGHEST);
    float *height = in<float *>(self, NOW);
    each_corner([&](uint32_t, uint32_t, uint32_t) {
        const float v = *height, above = v >= lowest ? v : lowest;
        *height++ = above > highest ? highest : above;
    });
    const float *before = in<const float *>(self, BEFORE), *now = in<const float *>(self, NOW), *weight = in<const float *>(self, WEIGHTS);
    in<float>(self, ALL) = 0;
    each_corner([&](uint32_t, uint32_t, uint32_t) { in<float>(self, ALL) = kept(__builtin_fabsl(((Exact)*now++ - *before++) * *weight++) + in<float>(self, ALL)); });
}

// ---- 0x756550 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall thief_timed(uint8_t *self) {   // whether to rob someone near
    g_repeats_zzzzzza++;
    struct Near { uint32_t table; void *found[0x40]; uint32_t many; void *more[0x100]; void *room; uint32_t rooms, all; };
    static_assert(offsetof(Near, room) == 0x508);
    enum : uint32_t { PLACE = 0x80, STATE = 0x190, HOW = 0x194, WHOM = 0x1bc, AFTER = 0x500, TABLE = 0xf6c144, FOLLOWS = 0xd, HOWS = 4 };
    constexpr float FAR_OFF = 4;
    Near near_by;
    near_by.many = 0, near_by.table = TABLE, near_by.room = nullptr, near_by.rooms = near_by.all = 0;
    float place[4];
    memcpy(place, self + PLACE, sizeof(Place));
    finder_there();
    tell(0x7bb470, at<void *>(FINDER), place, FAR_OFF, &near_by);
    if (near_by.all && in<float>(self, AFTER) < 0) {
        const float chance = kept(called<Exact>(0x475180));
        if (of<Exact>(0x754b40, self) > chance) {
            memcpy(place, self + PLACE, sizeof(Place));
            void *const whom = tell<void *>(0x7554c0, &near_by, place);
            forget(self + WHOM);
            refer(self + WHOM, of<uint8_t *>(0x805700, whom));
            const uint32_t how = of(0x754d90, self);
            tell(0x7cd220, self, (uint32_t)FOLLOWS, how);
            if (in(self, HOW) < HOWS) tell(0x7ec730, self, in(self, HOW) + 1);
            of(0x754f80, self);
        }
    }
    if (!in(self, STATE)) of(0x7ec830, self);
    if (near_by.room) freed(near_by.room);
}

// ---- 0x8164f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall trees_strewn(uint8_t *self, void *wood) {   // some of them, each turned by chance until it fits
    g_repeats_zzzzzza++;
    enum : uint32_t { MANY = 0x6c, KIND = 0x130b540, TABLE = 0xf75b08, NO_TABLE = 0xf26ae0, WAYS = 4 };
    struct Side { uint32_t words[5]; void *object; uint8_t is_kept, unknown19[3]; int32_t way; };
    static_assert(sizeof(Side) == 0x20 && offsetof(Side, way) == 0x1c);
    const auto begun = [](Side &side, void *object) {
        in_place::reference_to(side.words, object);
        side.words[0] = TABLE, side.object = object, side.is_kept = 1;
    };
    tell(0x816100, self, wood);
    const float many = kept(not_below(kept((Exact)in<int32_t>(wood, MANY) * 0.22222222f)));
    for (float i = 0; i < many;) {
        void *const tree = of<void *>(0x81f040, wood);
        Side place;
        begun(place, nullptr);
        place.way = -1;
        {
            Side its;
            begun(its, tree);
            tell(0x8156c0, &place, &its);
            reference_ended(its.words);
        }
        const int32_t way = place.way = called<int32_t>(0x4751e0) % (int32_t)WAYS;
        int32_t other_way = called<Exact>(0x475180) < 0.5f ? way : (way + 1) % (int32_t)WAYS;
        while (!tell<uint8_t>(0x8211f0, other<KIND>(&place, 0), place.way, other_way, self, 0u, 1u))
            if (++other_way >= (int32_t)WAYS) other_way = 0;
        reference_ended(place.words);
        const Exact next = (Exact)i + 1.0f;
        i = kept(next);
    }
}

// ---- 0x67b0e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall button_pressed(uint8_t *self, const float *mouse) {
    g_repeats_zzzzzza++;
    enum : uint32_t { AT = 0x8c, FLAGS = 0x94, IS_OFF = 0x400000, IS_TOLD = 0x800000, BOX = 0xd4, HOW = 0xe4, TEXT = 0xf4, DOWN_LOOK = 0x114, IS_DOWN = 0xfc, DOWN_SET = 0xf8 };
    enum How : uint32_t { KIND = 3, STAYS = 1, MOVES = 0x60, BY_ITSELF = 0, PRESSED = 0x20, PRESSED_AND_MOVES = 0x40 };
    enum : uint32_t { TOLD = 0x12f83f0, TEACHER = 0x1342708, MOVER_SIZE = 0x268, WITH_MOUSE = 0x4000000 };
    if (in(self, FLAGS) & IS_OFF) return;
    void *const told = at<void *>(TOLD);
    if (told && in(told, FLAGS) & IS_TOLD) tell(0xa1f8b0, at<void *>(TEACHER), self);
    if ((in(self, HOW) & KIND) == STAYS && ask<uint8_t>(self, IS_DOWN) != 1) {
        ask(self, DOWN_SET, 1u);
        of(0x67a410, self);
    }
    called(0x69a830);
    const auto moved = [=] {
        void *const mover = memory(MOVER_SIZE);
        if (!mover) return;
        Name none, moves;
        tell(0xbd1940, &none, 0u, 0u, 0u, 0u);
        tell(0xbd1940, &moves, (uint32_t)WITH_MOUSE, 0u, 0u, 0u);
        const float x = kept((Exact)in<float>(self, AT) + mouse[0]), y = kept((Exact)in<float>(self, AT + 4) + mouse[1]);
        float room[4];
        const float *const from = tell<const float *>(0x6ad560, self, room);
        const float where[2] = {kept((Exact)from[0] + x), kept((Exact)from[1] + y)};
        tell(0x683060, mover, 0u, 0u, self + BOX, where, 0u, &moves, &none);
    };
    switch (in(self, HOW) & MOVES) {
        case BY_ITSELF: moved(); break;
        case PRESSED:
            if (void *const text = in<void *>(self, TEXT)) tell(0x6b01e0, text, in(self, DOWN_LOOK), 0u);
            of(0x67aff0, self);
            break;
        case PRESSED_AND_MOVES:
            moved();
            of(0x67aff0, self);
            break;
    }
}

// ---- 0x61f220 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall notices_drawn(uint8_t *self) {   // the list's head, its ground in tiles, and each line in turn dark and light
    g_repeats_zzzzzza++;
    enum : uint32_t { HEAD_LEFT = 0x12f9a24, HEAD_RIGHT = 0x1300948, TILE = 0x130084c, LINES = 0x114, WHERE = 0xec, MANY = 0xf4, IS_CHANGED = 0xf8, DARK = 0xffe5e5e5 };
    constexpr float MIDDLE = 236, ALL = 474, HIGH = 315, EDGE_WIDE = 10, LINE_RIGHT = 462;
    const auto high = [](uint32_t picture) { return in<float>(in<void *>(at<void *>(picture), 0xc), 0xc); };
    of(0x6ace50, self);
    tell(0x61ef90, self, 0u);
    picture_drawn({0, 0, MIDDLE, high(HEAD_LEFT)}, at(HEAD_LEFT));
    picture_drawn({MIDDLE, 0, ALL, high(HEAD_RIGHT)}, at(HEAD_RIGHT));
    float down = 0, rest = HIGH;
    for (bool is_more = true; is_more;) {
        const float head = high(HEAD_LEFT), tile = high(TILE);
        picture_drawn({0, kept((Exact)head + down), ALL, kept((Exact)tile + head + down)}, at(TILE));
        down = kept((Exact)high(TILE) + down);
        const Exact left = (Exact)rest - high(TILE);
        rest = kept(left);
        is_more = left > 0;
    }
    void *const its = writer();
    for (int32_t i = 0;; i++) {
        void *const list = in<void *>(self, LINES);
        if (in<uint8_t>(list, IS_CHANGED)) of(0x61ea40, list);
        if (i >= in<int32_t>(list, MANY)) return;
        Rect where;
        tell(0xbe7450, &where, in<const Rect *>(list, WHERE) + i);
        where.left = kept((Exact)where.left + EDGE_WIDE), where.right = LINE_RIGHT;
        const uint32_t colour = i & 1 ? DARK : WHITE;
        tell(0x694e90, its, &where, &colour);
    }
}

// ---- 0x7888d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall table_laid_out(uint8_t *self, float row_high, float between, float value_left, float value_wide, float name_left, float name_wide, uint32_t a, uint32_t b, uint32_t c) {
    g_repeats_zzzzzza++;
    enum : uint32_t { AREA = 0x154, NAMES = 0x180, NAMES_MANY = 0x188, LINES = 0x18c, LINES_MANY = 0x194, SHOWN = 0x19c, WHICH = 0xf8, IS_LIGHT = 0xd4, LIGHT = 0x10ef948, DARK = 0x10ef940, HOW = 6 };
    enum Which : uint32_t { OF_NAMES = 0, OF_LINES };
    const auto which = [self] { return in(in<void *>(self, SHOWN), WHICH); };
    const uint32_t first = which();
    of(0x7881b0, self);
    if (first == OF_NAMES) tell(0x788030, self, first, in(self, NAMES_MANY) - 1, a, b, c);
    else if (first == OF_LINES) tell(0x788140, self, 0u, in(self, LINES_MANY) - 1);
    const float right = kept((Exact)name_left + name_wide);
    const Rect value = {value_left, 0, kept((Exact)value_left + value_wide), row_high}, name = {name_left, 0, right, row_high}, line = {0, 0, right, row_high};
    Rect row = line;
    row.top = 0, row.bottom = row_high;
    const int32_t many = in<int32_t>(self, first == OF_LINES ? LINES_MANY : NAMES_MANY);
    bool is_light = true;
    for (int32_t i = 0; i < many; i++) {
        if (i) row.top = kept((Exact)row.top - between), row.bottom = kept((Exact)row.bottom - between);
        row.top = kept((Exact)row.top - row_high), row.bottom = kept((Exact)row.bottom - row_high);
        const uint32_t now = which();
        if (now <= OF_LINES) {
            const auto one = [=] { return in<uint8_t **>(self, now == OF_LINES ? LINES : NAMES)[i]; };
            uint8_t *const its = one();
            its[IS_LIGHT] = is_light;
            tell(0x6ad0b0, its, at(is_light ? LIGHT : DARK));
            if (now == OF_LINES) tell(0x78a530, one(), &line);
            else tell(0x789000, one(), &value, &name);
            tell(0x6b1640, one(), (uint32_t)HOW, self, &row);
        }
        is_light = !is_light;
    }
    const Rect all = {0, row.top, right, 0};
    tell(0xbe7450, self + AREA, &all);
    of(0x6a3e90, self);
}

// ---- 0x7cbfd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall splash_heard(uint8_t *self, float loud) {   // a person into the water, the small ones less
    g_repeats_zzzzzza++;
    enum : uint32_t { PLACE = 0x80, KIND = 0x120, KIND_TOO, LOUD_SOUND = 0x1303348, QUIET_SOUND = 0x13017b8 };
    constexpr float LEAST = 0.1f;
    float chance = 0.9f;
    if (self[KIND] == 0) loud = kept((Exact)loud - 0.2f), chance = 0.39999998f;
    else if (self[KIND] == 1) loud = kept((Exact)loud - LEAST), chance = 0.59999996f;
    if (self[KIND_TOO] == 1) loud = kept((Exact)loud - LEAST), chance = kept((Exact)chance - LEAST);
    if (loud < LEAST) return;
    const uint32_t which = called<Exact>(0x475180) < chance ? LOUD_SOUND : QUIET_SOUND;
    uint8_t *const sound = sound_made(at(which), &in<float>(self, PLACE));
    {
        const Text name(wide_text("PeepSplash"));
        Block &its = in<Block>(sound, SOUND_NAME);
        if (its != name.block) {
            let_go(its);
            its = name.shared();
        }
    }
    sound[SOUND_IS_OWN] = 1;
    sound_begun(sound);
    in<float>(in<void *>(sound, SOUND_ITS), ITS_NEAR) = 10;
    in<float>(in<void *>(sound, SOUND_ITS), ITS_FAR) = 90;
    in<float>(sound, SOUND_FULL) = 100;
    sound_loud(sound, loud);
}

// ---- 0x9f3b30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall bone_followed(uint8_t *self, uint8_t is_all) {   // one end of another, and those that follow it
    g_repeats_zzzzzza++;
    struct Listed { Listed *next, *prev; void *its; };
    enum : uint32_t { ROWS = 0x10, PLACE = 0x40, IS_PLACED = 0x4c, FOLLOWED = 0x50, END = 0x54, FOLLOWERS = 0x60, FROM = 0x10, HALF = 0x20, OTHER_HALF = 0x30 };
    if (uint8_t *const from = in<uint8_t *>(self, FOLLOWED)) {
        const uint32_t end = in(self, END);
        float place[4] = {0, 0, 0}, ahead[4] = {0, 0, 1}, up[4] = {0, 1, 0};
        if (end <= 2) {
            const uint32_t half = end == 2 ? (uint32_t)OTHER_HALF : (uint32_t)HALF;
            memcpy(ahead, from + half, sizeof(Place));
            const float *const its = &in<float>(from, FROM), *const more = &in<float>(from, half);
            if (end) for (uint32_t i = 0; i < 3; i++) place[i] = kept((Exact)its[i] + more[i]);
            else memcpy(place, its, sizeof(Place));
        }
        Turned turned;
        for (float (&row)[4] : turned.rows) row[3] = FLT_MAX;
        tell(0xbedac0, &turned, ahead, up);
        for (uint32_t i = 0; i < 3; i++) memcpy(self + ROWS + i * 0x10, turned.rows[i], sizeof(Place)), in(self, ROWS + i * 0x10 + 0xc) = 0;
        memcpy(self + PLACE, place, sizeof(Place));
        in<float>(self, IS_PLACED) = 1;
    }
    if (!is_all) return;
    for (const Listed *one = in<const Listed *>(self, FOLLOWERS); one && one->next; one = one->next) tell(0x9f3b30, one->its, 0u);
}

// ---- 0xa19830 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall gull_timed(uint8_t *self, float time) {   // heard now and then
    g_repeats_zzzzzza++;
    enum : uint32_t { STATE = 0x68, PLACE = 0xb0, SOUNDS = 0x1303cfc };
    enum State : uint32_t { FLIES = 0x200, LANDS, SITS };
    static const char *const NAMES[] = {"Seagull01", "Seagull02", "Seagull03"};
    Exact power = (Exact)time * -0.01f, part;
    __asm__("fldl2e; fmulp; fld %%st(0); frndint; fxch; fsub %%st(1), %%st; f2xm1; fld1; faddp; fscale; fstp %%st(1)" : "=t"(part) : "0"(power) : "st(1)", "st(2)");
    const float quiet = kept(part);
    if (called<Exact>(0x475180) > quiet) {
        const int32_t which = called<int32_t>(0x4751e0) % 3;
        uint32_t found[7];
        const uint32_t its = in(tell<void *>(0x5a3350, found, NAMES[which == 1 || which == 2 ? which : 0], (uint32_t)SOUNDS, 1u), 8);
        of(0xbd1880, found);
        if (its) {
            uint8_t *const sound = sound_made(its, &in<float>(self, PLACE));
            sound[SOUND_IS_OWN] = 1;
            sound_begun(sound);
            in<float>(in<void *>(sound, SOUND_ITS), ITS_NEAR) = 10;
            in<float>(in<void *>(sound, SOUND_ITS), ITS_FAR) = 50;
            sound_loud(sound, 1);
        }
    }
    switch (in(self, STATE)) {
        case FLIES: tell(0xa18e20, self, time); break;
        case LANDS: tell(0xa19310, self, time); break;
        case SITS: tell(0xa187b0, self, time); break;
        default: in(self, STATE) = in(self, STATE + 4) = in(self, STATE + 8) = 0;
    }
}

// ---- 0xc6f8e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mesh_drawn(uint8_t *self, void *mesh, const float *look) {   // once for each pass of its effect; what is the same as before is not set again
    g_repeats_zzzzzza++;
    enum : uint32_t { DEVICE = 0x24c, BLENDS = 0x404, WRITES = 0x420, IS_FLAT = 0x424, IS_CHANGED = 0x4e8, EFFECT = 0x4ec, MAY_WRITE = 0x6a4, MAY_BE_FLAT = 0x6a8, MAY_BLEND = 0xa30, PASS = 0xa70, PASS_BEFORE = 0xa74 };
    enum Pass : uint32_t { SHADER = 0x14, MATERIAL = 0x18, SEEN = 0x24, ITS_BLEND = 0x5f, IS_LIT = 0x60, ITS_WRITES = 0x6c, ITS_FLAT = 0x70 };
    enum Device : uint32_t { MATERIAL_SET = 0xc4, STATE_SET = 0xe4, DEEP = 7, FLAT = 14, LIGHT_FROM = 0x1b, BLEND = 0x1c, COLOURS = 0xa8 };
    enum : uint32_t { IS_SHOWN = 0x10f2f00, IS_DEEP_FIRST = 0x13d3173 };
    struct Passes { void **all; uint16_t many; };
    if (!tell<uint8_t>(0xbe90c0, mesh, self)) return;
    const Passes *const passes = in<const Passes *>(in<void *>(self, EFFECT), 0xc);
    const auto pass = [self] { return in<uint8_t *>(self, PASS); };
    const auto device = [self] { return in<void *>(self, DEVICE); };
    const auto state = [=](uint32_t which, uint32_t to) { com(device(), STATE_SET, which, to); };
    const auto state_kept = [=](uint32_t which, uint32_t to, uint32_t kept_at) {
        if (in(self, kept_at) == to) return;
        state(which, to);
        in(self, kept_at) = to;
    };
    const auto writes = [=] { state_kept(COLOURS, in(pass(), ITS_WRITES) & in(self, MAY_WRITE), WRITES); };
    const auto drawn = [=] { tell(0xbe8db0, mesh, self); };
    for (uint32_t i = 0; i < passes->many; i++) {
        if (self[IS_CHANGED] || passes->many > 1) {
            tell(0xbdcf60, passes->all[i], self, in<void *>(self, EFFECT));
            self[IS_CHANGED] = 0;
            if (in<uint8_t *>(self, PASS_BEFORE) != pass()) {
                com(in<void *>(pass(), SHADER), 0x14);
                in<uint8_t *>(self, PASS_BEFORE) = pass();
            }
            if (pass()[IS_LIT]) {
                if (look[2] < 1.0f) {   // (seen through)
                    const float seen = in<float>(pass(), SEEN);
                    in<float>(pass(), SEEN) = kept((Exact)seen * look[2]);
                    com(device(), MATERIAL_SET, pass() + MATERIAL);
                    in<float>(pass(), SEEN) = seen;
                    state(LIGHT_FROM, 1);
                    in(self, PASS_BEFORE) = 0;
                } else com(device(), MATERIAL_SET, pass() + MATERIAL);
            }
        }
        writes();
        state_kept(FLAT, in(pass(), ITS_FLAT) && in(self, MAY_BE_FLAT), IS_FLAT);
        state_kept(BLEND, pass()[ITS_BLEND] && in(self, MAY_BLEND), BLENDS);
        if (!at(IS_SHOWN)) continue;
        if (at<uint8_t>(IS_DEEP_FIRST)) {
            state_kept(COLOURS, 0, WRITES);
            state(DEEP, 0);
            drawn();
            writes();
            state(DEEP, 1);
        }
        drawn();
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xaf1290[] = {0x83, 0xec, 0x20, 0x53, 0x8b, 0xd9, 0x8a, 0x43, 0x74, 0x84, 0xc0, 0x56, 0x89, 0x5c};
REWRITE("RepeatsZZZZZZA::MixWorth", 0xaf1290, first_0xaf1290, (&mix_worth), &g_repeats_zzzzzza);
static const uint8_t first_0xa9a4c0[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xb0, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZZZZA::WaterMoved", 0xa9a4c0, first_0xa9a4c0, (&water_moved), &g_repeats_zzzzzza);
static const uint8_t first_0xac6000[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZZZZZZA::SlideEndAt", 0xac6000, first_0xac6000, (&slide_end_at), &g_repeats_zzzzzza);
static const uint8_t first_0xb44a30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x80, 0x48, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZA::AnimalNamed", 0xb44a30, first_0xb44a30, (&animal_named), &g_repeats_zzzzzza);
static const uint8_t first_0xb6f6d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x57, 0x8b, 0xd9};
REWRITE("RepeatsZZZZZZA::NearestIn", 0xb6f6d0, first_0xb6f6d0, (&nearest_in), &g_repeats_zzzzzza);
static const uint8_t first_0x8b07b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZA::CameraSwung", 0x8b07b0, first_0x8b07b0, (&camera_swung), &g_repeats_zzzzzza);
static const uint8_t first_0xae2670[] = {0x83, 0xec, 0x20, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0xd2, 0xa7, 0xbc, 0xff};
REWRITE("RepeatsZZZZZZA::ColoursRowDrawn", 0xae2670, first_0xae2670, (&colours_row_drawn), &g_repeats_zzzzzza);
static const uint8_t first_0x4b0760[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZA::TrainPushed", 0x4b0760, first_0x4b0760, (&train_pushed), &g_repeats_zzzzzza);
static const uint8_t first_0x4c89b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf8, 0x35, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZA::CameraOnRide", 0x4c89b0, first_0x4c89b0, (&camera_on_ride), &g_repeats_zzzzzza);
static const uint8_t first_0x85ae60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x53, 0x17, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZA::ShadowShaped", 0x85ae60, first_0x85ae60, (&shadow_shaped), &g_repeats_zzzzzza);
static const uint8_t first_0x7d2d00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZA::ClimberTimed", 0x7d2d00, first_0x7d2d00, (&climber_timed), &g_repeats_zzzzzza);
static const uint8_t first_0x7d56d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa9, 0x84, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZA::PersonDried", 0x7d56d0, first_0x7d56d0, (&person_dried), &g_repeats_zzzzzza);
static const uint8_t first_0x6ae890[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x33, 0xe1, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZZZA::WindowDarkened", 0x6ae890, first_0x6ae890, (&window_darkened), &g_repeats_zzzzzza);
static const uint8_t first_0x61fd30[] = {0x83, 0xec, 0x10, 0x57, 0x8b, 0xf9, 0xf6, 0x47, 0x2c, 0x01, 0x75, 0x05, 0xe8, 0x1f};
REWRITE("RepeatsZZZZZZA::NoticesTimed", 0x61fd30, first_0x61fd30, (&notices_timed), &g_repeats_zzzzzza);
static const uint8_t first_0x7b1750[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x8b, 0xd9, 0x8b, 0x83};
REWRITE("RepeatsZZZZZZA::RiderLetOff", 0x7b1750, first_0x7b1750, (&rider_let_off), &g_repeats_zzzzzza);
static const uint8_t first_0x7891e0[] = {0x83, 0xec, 0x20, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x64, 0x3c, 0xf2, 0xff, 0x8b, 0x86};
REWRITE("RepeatsZZZZZZA::MoneyDrawn", 0x7891e0, first_0x7891e0, (&money_drawn), &g_repeats_zzzzzza);
static const uint8_t first_0x8436d0[] = {0x6a, 0xff, 0x68, 0xb8, 0x0c, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZA::ToursTimed", 0x8436d0, first_0x8436d0, (&tours_timed), &g_repeats_zzzzzza);
static const uint8_t first_0xac86e0[] = {0x6a, 0xff, 0x68, 0x11, 0x92, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZA::BarDrawn", 0xac86e0, first_0xac86e0, (&bar_drawn), &g_repeats_zzzzzza);
static const uint8_t first_0x48daa0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x34, 0xea, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZA::CameraRowMade", 0x48daa0, first_0x48daa0, (&camera_row_made), &g_repeats_zzzzzza);
static const uint8_t first_0x574740[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xbc, 0x00, 0x00, 0x00, 0x85, 0xc0};
REWRITE("RepeatsZZZZZZA::TrainShuttled", 0x574740, first_0x574740, (&train_shuttled), &g_repeats_zzzzzza);
static const uint8_t first_0x9c7340[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x9c, 0x00, 0x00, 0x00, 0x3b, 0x86, 0x98, 0x00, 0x00};
REWRITE("RepeatsZZZZZZA::ParticleAdded", 0x9c7340, first_0x9c7340, (&particle_added), &g_repeats_zzzzzza);
static const uint8_t first_0x798fd0[] = {0x6a, 0xff, 0x68, 0x31, 0x4f, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZA::ThreeTogglesMade", 0x798fd0, first_0x798fd0, (&three_toggles_made), &g_repeats_zzzzzza);
static const uint8_t first_0x73e790[] = {0x6a, 0xff, 0x68, 0x36, 0xdc, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZA::TwoTogglesMade", 0x73e790, first_0x73e790, (&two_toggles_made), &g_repeats_zzzzzza);
static const uint8_t first_0xa4b8f0[] = {0x6a, 0xff, 0x68, 0x7c, 0xfd, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZA::UnitsShown", 0xa4b8f0, first_0xa4b8f0, (&units_shown), &g_repeats_zzzzzza);
static const uint8_t first_0x8e1480[] = {0x83, 0xec, 0x34, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x02, 0x8c, 0xb2, 0xff};
REWRITE("RepeatsZZZZZZA::LandBrushed", 0x8e1480, first_0x8e1480, (&land_brushed), &g_repeats_zzzzzza);
static const uint8_t first_0x756550[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x09, 0xff, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZA::ThiefTimed", 0x756550, first_0x756550, (&thief_timed), &g_repeats_zzzzzza);
static const uint8_t first_0x8164f0[] = {0x6a, 0xff, 0x68, 0x90, 0xd4, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZA::TreesStrewn", 0x8164f0, first_0x8164f0, (&trees_strewn), &g_repeats_zzzzzza);
static const uint8_t first_0x67b0e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe6, 0x93, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZZZA::ButtonPressed", 0x67b0e0, first_0x67b0e0, (&button_pressed), &g_repeats_zzzzzza);
static const uint8_t first_0x61f220[] = {0x83, 0xec, 0x20, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0x22, 0xdc, 0x08, 0x00};
REWRITE("RepeatsZZZZZZA::NoticesDrawn", 0x61f220, first_0x61f220, (&notices_drawn), &g_repeats_zzzzzza);
static const uint8_t first_0x7888d0[] = {0x83, 0xec, 0x50, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x9c, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZZZA::TableLaidOut", 0x7888d0, first_0x7888d0, (&table_laid_out), &g_repeats_zzzzzza);
static const uint8_t first_0x7cbfd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x8e, 0x80, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZA::SplashHeard", 0x7cbfd0, first_0x7cbfd0, (&splash_heard), &g_repeats_zzzzzza);
static const uint8_t first_0x9f3b30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x6c, 0x56, 0x8b, 0xf1, 0x8b, 0x46};
REWRITE("RepeatsZZZZZZA::BoneFollowed", 0x9f3b30, first_0x9f3b30, (&bone_followed), &g_repeats_zzzzzza);
static const uint8_t first_0xa19830[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xce, 0xa2, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZA::GullTimed", 0xa19830, first_0xa19830, (&gull_timed), &g_repeats_zzzzzza);
static const uint8_t first_0xc6f8e0[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x10, 0x56, 0xe8, 0xd0, 0x97};
REWRITE("RepeatsZZZZZZA::MeshDrawn", 0xc6f8e0, first_0xc6f8e0, (&mesh_drawn), &g_repeats_zzzzzza);
