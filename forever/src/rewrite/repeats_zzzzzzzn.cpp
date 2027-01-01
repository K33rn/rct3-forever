// A ride's sprays of water, a cloud of specks that fly and fade, a small scene shown with a camera and lights of its own
// (tested by tools/equiv/tests/repeats_zzzzzzzn.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzn;

constexpr uint32_t NOT_MOVED = 0x10f2fa0;   // (a matrix of the game's that moves nothing)

// ---- 0x932160 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact remainder_of(Exact value, Exact by) {   // (by the game's library)
    Exact left;
    uint32_t function = 0xddd39a;
    __asm__ volatile("call *%1" : "=t"(left), "+a"(function) : "0"(by), "u"(value) : "st(1)", "ecx", "edx", "memory", "cc");
    return left;
}
int32_t up_from(float v) {   // the whole number at or above
    Exact whole_one = v;
    __asm__("frndint" : "+t"(whole_one));
    return whole((Exact)v > whole_one ? whole_one + 1.0f : whole_one);
}
Place towards(Exact x, Exact y, Exact z, Exact length) {
    if (length == 0) return {0, 0, 1};
    const Exact once = 1.0f / length;
    return {kept(once * x), kept(y * once), kept(z * once)};
}
void __thiscall sprays_go_on(uint8_t *self, float seconds) {   // turned as they go, heard and seen every now and then
    g_repeats_zzzzzzzn++;
    enum : uint32_t { HOW = 0, RIDE_HANDLE = 0x44, TURNED = 0x64, MATRICES = 0x70, BIG = 0x1fc, BIG_MANY = 0x204, BIG_SINCE = 0x208, SMALL = 0x20c, SMALL_MANY = 0x214, SMALL_SINCE = 0x218 };
    enum : uint32_t { DESIGN_OF = 0x59acc0, LOOK = 0x6f4, FAST = 0x170, VERSION_OF = 0xbb4280, NUMBERS_OF = 0xbb3e70, OPTIONS = 0x47dc30, IS_MOVED = 0x1b0, TURN_BY = 0xc207a0, HIGH_AS = 0x1106d08, EYE = 0x14002c0, WATERS = 0x436770, WAVES = 0x154, HEARD = 0x133a0f4 };
    enum : uint32_t { LARGE = 0x10f0c0c, FIRST_FAST = 0x10f0c14, OTHER_FAST = 0x10f0c18, FIRST_SLOW = 0x10f0c24, OTHER_SLOW = 0x10f0c28, SPLASH = 2, IS_SLOW = 1, BOTH_KNOWN = 2 };
    const float QUARTER_BACK = -1.57079637f;
    uint8_t *const thing = in<uint8_t *>(in<void *>(self, RIDE_HANDLE), 0xc), *const ride = thing ? part_in(thing, RIDE) : nullptr;
    const auto fast = [&](uint32_t which) {   // (a design that is new enough says so itself)
        uint8_t *const look = in<uint8_t *>(of<void *>(DESIGN_OF, ride), LOOK);
        return of<const uint8_t *>(NUMBERS_OF, of<const void *>(VERSION_OF, look))[1] >= BOTH_KNOWN ? in<float>(look, FAST + which * 4) : -1.0f;
    };
    const auto is_slow = [self] { return (in<uint8_t>(self, HOW) & IS_SLOW) != 0; };
    float speeds[] = {fast(0), 0};
    speeds[1] = fast(1);
    if (speeds[0] < 0) speeds[0] = at<float>(is_slow() ? FIRST_SLOW : FIRST_FAST);
    if (speeds[1] < 0) speeds[1] = at<float>(is_slow() ? OTHER_SLOW : OTHER_FAST);
    float *const turned = &in<float>(self, TURNED);
    for (uint32_t i = 0; i < 2; i++) turned[i] = kept((Exact)speeds[i] * seconds + turned[i]);
    const float by[] = {kept((Exact)at<float>(FIRST_SLOW) * seconds * QUARTER_BACK), kept((Exact)at<float>(OTHER_SLOW) * seconds * QUARTER_BACK)};
    Matrix *const moved = in<Matrix[6]>(self, MATRICES);
    if (called<uint8_t *>(OPTIONS)[IS_MOVED]) {
        enum : uint32_t { DOWN = 9 };
        moved[0].all[0] = at(LARGE);
        for (uint32_t i = 0; i < 2; i++) {
            const Exact its = remainder_of(turned[i], 2.0);
            turned[i] = kept(its);
            moved[i][DOWN] = kept(-its);
        }
        for (uint32_t i = 0; i < 4; i++) tell(TURN_BY, &moved[2 + i], by[i % 2]);
    } else {
        for (uint32_t i = 0; i < 6; i++) moved[i] = UNMOVED;
        turned[0] = turned[1] = 0;
    }
    struct Spray { Place is; uint32_t unknown; };
    const auto aside = [] { return luck() - 0.5f; };
    const Exact since = (Exact)seconds + in<float>(self, BIG_SINCE);
    in<float>(self, BIG_SINCE) = kept(since);
    in<float>(self, SMALL_SINCE) = kept((Exact)seconds + in<float>(self, SMALL_SINCE));
    if (since > 0.5f) {
        for (int32_t i = 0; i < in<int32_t>(self, BIG_MANY); i++) {
            const float aside_z = kept(aside());
            const Exact aside_x = aside();
            const Place &its = in<const Spray *>(self, BIG)[i].is;
            const Place spot = {kept(aside_x + its.x), its.y, kept((Exact)aside_z + its.z)};
            const int32_t level = up_from(kept((Exact)its.y * at<float>(HIGH_AS)));
            tell(0x9024b0, in<void *>(called<void *>(WATERS), WAVES), level, spot.x, spot.z, 0.5f, 1.0f, 0u);
            const Place &eye = at<Place>(EYE);
            const float x = kept((Exact)eye.x - spot.x);
            const Exact y = (Exact)eye.y - spot.y, z = (Exact)eye.z - spot.z;
            const Place way = towards(x, y, z, root((z * z + y * y) + (Exact)x * x));
            tell(0x916070, at<void *>(HEARD), &spot, &way, (uint32_t)SPLASH);
        }
        in<float>(self, BIG_SINCE) = kept((Exact)in<float>(self, BIG_SINCE) - (luck() * 0.25f + 0.5f));
    }
    if (in<float>(self, SMALL_SINCE) > 0.100000001f) {
        enum : uint32_t { DROPS = 5 };
        for (int32_t i = 0; i < in<int32_t>(self, SMALL_MANY); i++) {
            const auto its = [self, i]() -> const Place & { return in<const Spray *>(self, SMALL)[i].is; };
            for (uint32_t drop = 0; drop < DROPS; drop++) {
                const float aside_z = kept(aside()), aside_x = kept(aside());
                const Place spot = {kept((Exact)aside_x + its().x), its().y, kept((Exact)aside_z + its().z)};
                const Exact chance = luck();
                const float large = kept(chance + chance + 1.0f);
                tell(0x9466b0, called<void *>(WATERS), &spot, large, 1.0f);
            }
            const Place &eye = at<Place>(EYE), &from = its();
            const float x = kept((Exact)eye.x - from.x);
            const Exact y = (Exact)eye.y - from.y, z = (Exact)eye.z - from.z;
            const Place way = towards(x, y, z, root(((Exact)x * x + z * z) + y * y));
            tell(0x916070, at<void *>(HEARD), &from, &way, (uint32_t)SPLASH);
        }
        in<float>(self, SMALL_SINCE) = kept((Exact)in<float>(self, SMALL_SINCE) - (luck() * 0.0500000007f + 0.100000001f));
    }
}

// ---- 0x9c8390 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Speck {
    float age, lasts;   // (gone at an age of 1)
    uint32_t unknown08[2];
    Place is;
    uint32_t unknown1c;
    Place goes;
    uint32_t unknown2c;
    Turn turn;
    uint32_t unknown64[4], colour;
    int32_t lamp;
    uint8_t has_burst, unknown7d[3];
    uint32_t is_by_game_time, unknown84[3];
};
static_assert(sizeof(Speck) == 0x90 && offsetof(Speck, turn) == 0x30 && offsetof(Speck, colour) == 0x74 && offsetof(Speck, is_by_game_time) == 0x80);
enum Cloud : uint32_t {
    CLOUD_HOW = 0xc, BURSTS_AT = 0x20, BURST = 0x24, ALL_SPECKS = 0x54, MANY_SPECKS = 0x5c, CHANGERS = 0x8c, MANY_CHANGERS = 0x90, BURSTS_TO = 0x94, TINT = 0x98, LOWEST = 0xa0, HIGHEST = 0xb0, MIDDLE = 0xc0, REACH = 0xd0, LAMP = 0x100, RED = 0x108, IS_COLOURED = 0x10c,
    IS_TINTED = 0x158, DRAG = 0x15c, HEAVY = 0x160, PUSH = 0x164, ROLLS = 0x168, SPINS = 0x16c, MATERIAL = 0x170
};
enum : uint32_t { LAMPS = 0x477680 };
void speck_moved(const uint8_t *self, Speck &speck, float seconds) {
    const auto number = [self](uint32_t which) { return in<const float>((void *)self, which); };
    Turn &turn = speck.turn;
    tell(0xbedd30, &turn, kept((Exact)seconds * number(ROLLS)));
    turn.counted();
    tell(0xbeddc0, &turn, kept((Exact)seconds * number(SPINS)));
    turn.counted();
    const float down = kept((Exact)number(HEAVY) * -9.81000042f), push = kept((Exact)number(PUSH) * 9.81000042f);
    const Place &ahead = turn.row(2);
    const float push_x = kept((Exact)ahead.x * push), push_y = kept((Exact)ahead.y * push), up = kept((Exact)push_y + down);
    const Exact push_z = (Exact)ahead.z * push, drag = number(DRAG);
    Place &goes = speck.goes, &is = speck.is;
    const float drag_y = kept((Exact)goes.y * drag), drag_z = kept((Exact)goes.z * drag);
    const Exact pulled_x = (Exact)push_x - (Exact)goes.x * drag;
    const float pulled_y = kept((Exact)up - drag_y), pulled_z = kept(push_z - drag_z), more_z = kept((Exact)pulled_z * seconds);
    goes = {kept(pulled_x * seconds + goes.x), kept((Exact)pulled_y * seconds + goes.y), kept((Exact)more_z + goes.z)};
    const float on_z = kept((Exact)goes.z * seconds);
    is = {kept((Exact)goes.x * seconds + is.x), kept((Exact)is.y + (Exact)goes.y * seconds), kept((Exact)is.z + on_z)};
    tell(0xbed6e0, &turn, &goes, turn.rows[2]);
    turn.times = 0;
}
struct Colour { float red, green, blue, strong; };
Colour speck_coloured(uint8_t *self, Speck &speck) {   // by its age
    enum : uint32_t { AT_AGE = 0x67cdd0, EACH = 0x14, MIXES = 0xc, TINT_RED = 0x7c };
    enum : uint32_t { IS_ADDED = 1 };
    const bool is_added = in(in<void *>(self, MATERIAL), MIXES) == IS_ADDED;
    float its[] = {1, 1, 1, is_added ? 1.0f : 0.0f};
    if (in<int32_t>(self, IS_COLOURED) > 0)
        for (uint32_t i = 0; i < (is_added ? 4 : 3); i++) its[i] = kept(tell<Exact>(AT_AGE, self + RED + i * EACH, speck.age));
    const auto byte = [](float v) { return (uint32_t)whole((Exact)v * 255.0f); };
    Exact red = its[0], green = its[1];
    if (in(self, IS_TINTED)) {
        const float *const tint = &in<float>(in<void *>(self, TINT), TINT_RED);
        red *= tint[0], green *= tint[1], its[2] = kept((Exact)its[2] * tint[2]);
        if (is_added) its[3] = kept((Exact)its[3] * tint[3]);
    }
    Colour all = {kept(red), kept(green), its[2], its[3]};
    if (is_added) all = {kept(its[3] * red), kept(its[3] * green), kept((Exact)its[3] * its[2]), its[3]};
    speck.colour = (byte(all.red) << 8 | byte(all.green)) << 8 | byte(all.blue);
    if (is_added) speck.colour = ((byte(all.strong) << 8 | byte(all.red)) << 8 | byte(all.green)) << 8 | byte(all.blue);
    return all;
}
void within_all(uint8_t *self, const Place &is) {   // as far as any of them is
    float *const lowest = &in<float>(self, LOWEST), *const highest = &in<float>(self, HIGHEST);
    const float its[] = {is.x, is.y, is.z};
    for (uint32_t i = 0; i < 3; i++)
        if (!(its[i] > lowest[i])) lowest[i] = its[i];
    for (uint32_t i = 0; i < 3; i++)
        if (its[i] >= highest[i]) highest[i] = its[i];
}
void __thiscall specks_go_on(uint8_t *self, const float *times) {
    g_repeats_zzzzzzzn++;
    enum : uint32_t { PUT_AS = 0x9c6170, GAME_TIME = 0, OWN_TIME = 3, NOWHERE = 0x13d29c0, CLOUD = 0x40, CHANGED = 0x9c6b90, IS_OVER = 0x9c69d0, LEFT = 8 };
    const float ENDLESS = 1e9f;
    enum : int32_t { NO_LAMP = -1 };
    float *const lowest = &in<float>(self, LOWEST), *const highest = &in<float>(self, HIGHEST), *const middle = &in<float>(self, MIDDLE);
    for (uint32_t i = 0; i < 3; i++) lowest[i] = ENDLESS, highest[i] = -ENDLESS;
    int32_t &many = in<int32_t>(self, MANY_SPECKS);
    const auto all = [self] { return in<Speck *>(self, ALL_SPECKS); };
    for (int32_t i = 0; i < many; i++) {
        Speck speck;
        tell(0x9c60c0, &speck, &all()[i]);
        const float seconds = times[speck.is_by_game_time ? GAME_TIME : OWN_TIME];
        if (!(seconds > 0)) continue;
        const float age = kept((Exact)seconds / speck.lasts + speck.age);
        speck.age = age > 1 ? 1.0f : age;
        speck_moved(self, speck, seconds);
        for (int32_t k = 0; k < in<int32_t>(self, MANY_CHANGERS); k++) tell(0x9cbdf0, in<void **>(self, CHANGERS)[k], &all()[i], &speck, in(self, CLOUD_HOW));
        if (in(self, BURSTS_TO) && !speck.has_burst && speck.age > in<float>(self, BURSTS_AT)) {
            tell(0x9d26f0, in<void *>(self, BURSTS_TO), &speck.is, &speck.goes, in(self, BURST), in(self, BURST + 4));
            speck.has_burst = 1;
        }
        if (speck.age >= 1) {   // the last in its place
            if (speck.lamp != NO_LAMP) tell(0x9ced80, called<void *>(LAMPS), speck.lamp);
            tell(PUT_AS, &all()[i], &all()[many - 1]);
            many--;
            i--;
            continue;
        }
        const Colour colour = speck_coloured(self, speck);
        if (in<int32_t>(self, LAMP) > 1) {
            if (speck.lamp == NO_LAMP) speck.lamp = tell<int32_t>(0x9d3a60, called<void *>(LAMPS), in(self, LAMP), in(self, LAMP + 4));
            tell(0x9cedb0, called<void *>(LAMPS), speck.lamp, &speck.is, colour.red, colour.green, colour.blue, colour.strong);
        }
        within_all(self, speck.is);
        tell(PUT_AS, &all()[i], &speck);
    }
    if (many > 0) {
        const Exact wide = (Exact)highest[0] - lowest[0], tall = (Exact)highest[1] - lowest[1];
        const float deep = kept((Exact)highest[2] - lowest[2]), half_wide = kept(wide * 0.5f), half_tall = kept(tall * 0.5f);
        const Exact half_deep = (Exact)deep * 0.5f;
        in<float>(self, REACH) = kept(root((half_deep * half_deep + (Exact)half_tall * half_tall) + (Exact)half_wide * half_wide));
        const float x = kept((Exact)half_wide + lowest[0]), y = kept((Exact)half_tall + lowest[1]), z = kept(half_deep + lowest[2]);
        middle[0] = x, middle[1] = y, middle[2] = z;
    } else {
        const Bits &nowhere = at<Bits>(NOWHERE);
        in<Bits>(self, LOWEST) = nowhere;
        in<Bits>(self, HIGHEST) = nowhere;
        in(self, REACH) = 0;
        in<Bits>(self, MIDDLE) = nowhere;
    }
    uint8_t *const cloud = self - CLOUD;
    of(CHANGED, cloud);
    if (in<int32_t>(self, LEFT) <= 0 && of<uint8_t>(IS_OVER, cloud)) ask(cloud, 0, 1u);
}

// ---- 0x9af4f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Scene : uint32_t {
    SCENE_HOW = -0x40u, TARGET = 8, FIRST_WAIT = 0x10, OTHER_WAIT = 0x2c, LAST_WAIT = 0x48, ITS_CAMERA = 0x64, LAYER = 0x68, IS_WAITING = 0x6c, WAITED = 0x70, WAITS_FOR = 0x78, SHOWN_FOR = 0x7c, DANCED = 0x84, DANCE = 0x88, WHOM = 0xa4, HAS_ONE = 0xc0, SCENE_ITSELF = 0xd4,
    A_DANCE = 0x13ce600, SOMEONE = 0x12f4b54
};
enum Draws : uint32_t { LIGHTS = 0x14, BEGINS = 0x2c, MORE_ENDS = 0x30, MORE_BEGINS = 0x34, CLEARED = 0x3c, ENDS = 0x50, LIGHT_SET = 0x88, LIGHT_ON = 0x8c, MATRIX_SET = 0xb8, DRAWN_TO = 0xc8 };
enum : uint32_t { LENS = 1, VIEW = 2, WORLD = 0, FAR_OFF = 0x190, NEAREST = 0x194, VIEW_MATRIX = 0xe0, LENS_OF = 0xcd78a0 };
enum Summed { X_Z_Y, Y_X_Z };
Turn looks_along(Exact x, float y, float z, Summed order) {   // the other way from (x, y, z), upright
    const Exact none = (Exact)y * 0.0f, side_z = x * -1.0f - none, side_y = (Exact)z * 0.0f - x * 0.0f;
    const float side_x = kept(none - (Exact)z * -1.0f);
    const float up_z = kept((Exact)y * side_x - side_y * x), up_y = kept(side_z * x - (Exact)z * side_x), up_x = kept((Exact)z * side_y - (Exact)y * side_z);
    const Exact length = root(order == X_Z_Y ? ((Exact)up_x * up_x + (Exact)up_z * up_z) + (Exact)up_y * up_y : ((Exact)up_y * up_y + (Exact)up_x * up_x) + (Exact)up_z * up_z);
    Place up = {0, 0, 1};
    if (length != 0) {
        const float once = kept(1.0f / length);
        up = {kept((Exact)once * up_x), kept((Exact)once * up_y), kept((Exact)once * up_z)};
    }
    const Place ahead = {kept(-x), -y, -z};
    Turn turn = UNTURNED;
    turn.square(&ahead, &up);
    turn.times = 0;
    return turn;
}
void looked_from(uint8_t *self, void *device, const Place &place, const Turn &turn, float how_far) {
    const auto camera = [self] { return in<uint8_t *>(self, ITS_CAMERA); };
    camera_put(camera(), *(const Bits *)&place);
    camera_turned(camera(), turn);
    enum : uint16_t { LENS_CHANGED = 3 };
    in<uint16_t>(camera(), CAMERA_CHANGED) |= LENS_CHANGED;
    in<float>(camera(), FAR_OFF) = how_far;
    in<uint16_t>(camera(), CAMERA_CHANGED) |= LENS_CHANGED;
    in<float>(camera(), NEAREST) = 1;
    Matrix lens;
    ask(device, MATRIX_SET, (uint32_t)LENS, tell<const void *>(LENS_OF, camera(), &lens));
    uint8_t *const its = camera();
    if (in<uint8_t>(its, CAMERA_CHANGED) & 1) of(0xcd75c0, its);
    ask(device, MATRIX_SET, (uint32_t)VIEW, its + VIEW_MATRIX);
    ask(device, MATRIX_SET, (uint32_t)WORLD, (uint32_t)NOT_MOVED);
}
struct Light {
    enum : uint32_t { FROM_AFAR = 3 };
    uint32_t kind, as, bright[4], shine[4], all_over[4], unknown38[2], is[3], unknown4c;
    Place shines;
    uint32_t unknown5c, more[7];
    uint8_t is_shadowed;
};
static_assert(offsetof(Light, is) == 0x40 && offsetof(Light, shines) == 0x50 && offsetof(Light, is_shadowed) == 0x7c);
void lit(void *device) {   // from two sides
    static const volatile float FROM[2][3] = {{8, 7, 10}, {-10, -7, -8}};
    enum : uint32_t { AS_COLOUR = 0x454850, WHITE = 0xffffffff, BLACK = 0xff000000 };
    const int32_t most = ask<int32_t>(device, LIGHTS, 1u), lit_by = most > 2 ? 2 : most;
    int32_t i = 0;
    for (; i < lit_by; i++) {
        Light light = {};
        tell(AS_COLOUR, light.all_over, (uint32_t)BLACK);
        tell(AS_COLOUR, light.bright, (uint32_t)WHITE);
        light.as = Light::FROM_AFAR;
        const float x = FROM[i][0], y = FROM[i][1], z = FROM[i][2];
        const float once = kept(1.0f / root(((Exact)x * x + (Exact)y * y) + (Exact)z * z));
        light.shines = {kept((Exact)once * x), kept((Exact)once * y), kept((Exact)once * z)};
        light.kind = Light::FROM_AFAR;
        ask(device, LIGHT_SET, i, &light);
        ask(device, LIGHT_ON, i, 1u);
    }
    for (; i < most; i++) ask(device, LIGHT_ON, i, 0u);
}
struct Body {   // someone's, as it is moved for the picture
    uint32_t unknown00[7];
    void *skin, *dress;
    int32_t moves;
    void *shown;
    uint32_t unknown2c[2];
    Body() { of(0x83b2e0, this); }
    Body(const Body &) = delete;
    ~Body() { of(0x83b340, this); }
};
static_assert(offsetof(Body, skin) == 0x1c && offsetof(Body, moves) == 0x24 && offsetof(Body, shown) == 0x28);
void *movers() { return at<void *>(0x10ffa14); }
void body_shown(uint8_t *self, void *device, uint8_t *who) {
    enum : uint32_t { LOOK_OF = 0x827eb0, MODEL = 0xcc, COLOURS = 0xcc, FIGURES = 0x54, PARTS = 0x18, HOW_MOVED = 0xc4 };
    enum : int32_t { STILL = -1 };
    enum Kind : uint32_t { PLAIN = 0, SKINNED = 2, BENT = 3, FLAT = 4 };
    void *const look = of<void *>(LOOK_OF, who);
    Body body;
    tell(0x83b480, &body, in(look, MODEL), 0u);
    const Matrix where = at<const Matrix>(NOT_MOVED);
    if (body.moves != STILL) {
        const Bits colours = in<Bits>(who, COLOURS);
        tell(0x40c1b0, movers(), body.moves, &where, 1.0f, &colours, 0u, 0u);
        tell<Exact>(0x40d010, movers(), body.moves, in(reference(self, DANCE).its<A_DANCE>(), HOW_MOVED), in(self, DANCED));
        tell(0x40c260, movers(), body.moves, 0u, 1u);
        if (body.dress) tell(0xcc6310, tell<void *>(0x40c380, movers(), body.moves), 0u);
    }
    const Bits &colours = in<Bits>(who, COLOURS);
    tell(0x83b8a0, &body, colours.x, colours.y, colours.z);
    void *const figure = *in<void **>(in<void *>(look, MODEL), FIGURES), *const part = *in<void **>(figure, PARTS);
    switch (in(part, 0)) {
    case PLAIN: {
        enum : uint32_t { MESH_OF = 8 };
        const uint32_t mesh = in(part, MESH_OF);
        void *const drawn = tell<void *>(0xcec560, called<void *>(0xcec500), mesh, 0u, (uint32_t)NOT_MOVED);
        tell(0xcf0740, drawn, &where, body.shown, 0u, 1.0f, 0u);
        break;
    }
    case BENT:
        tell(0x40c300, movers(), body.moves);
        ((void(__fastcall *)(void *, void *, uint32_t, float, int32_t))0xccc720)(tell<void *>(0x40c380, movers(), body.moves), body.shown, 1, 1, -1);
        break;
    case FLAT: {
        enum : uint32_t { WIDE = 0x20, HIGH = 0x24, RED = 0x28, BLUE = 0x2c, GREEN = 0x30, STRONG = 0x34, PICTURES = 0x10ff9c4 };
        const struct { uint32_t red; float green, blue, strong; } colour = {in(part, RED), in<float>(part, GREEN), in<float>(part, BLUE), in<float>(part, STRONG)};
        const Bits is = where.bits();
        const Place up = {0, 1, 0};
        tell(0x409830, at<void *>(PICTURES), *(const uint32_t *)body.shown, &is, in(part, WIDE), in(part, HIGH), -1, &up, &colour);
        break;
    }
    case SKINNED:
        if (body.skin) {
            tell(0xcd87a0, body.skin, &where);
            tell(0xcd8520, body.skin, device, 1u, 0u);
        }
        break;
    }
}
void someone_shown(uint8_t *self, void *device, float seconds) {   // dancing, from where all of them is seen
    uint8_t *const who = of<uint8_t *>(0x4aa5b0, reference(self, WHOM).its<SOMEONE>());
    in<float>(self, DANCED) = kept((Exact)seconds + in<float>(self, DANCED));
    enum : uint32_t { DANCE_LASTS = 0xbc, BOX_OF = 0x40 };
    if (in<float>(reference(self, DANCE).its<A_DANCE>(), DANCE_LASTS) <= in<float>(self, DANCED)) in(self, DANCED) = 0;
    struct Spot { Place is; uint32_t most = NO_NUMBER; } least, most;
    tell(0x48caf0, who + BOX_OF, &least, &most);
    const float deep = kept((Exact)most.is.z - least.is.z), wide = kept((Exact)most.is.x - least.is.x), large = deep >= wide ? deep : wide;
    const Exact quarter = (Exact)large * 0.25f;
    const Place from = {kept(quarter * -1.5f), kept((Exact)kept(quarter) * 4.0f), kept(quarter)};
    const Exact length = root(((Exact)from.y * from.y + (Exact)from.x * from.x) + (Exact)from.z * from.z);
    Exact x = 0;
    float y = 0, z = 1;
    if (length != 0) {
        const Exact once = 1.0f / length;
        z = kept((Exact)from.z * once), y = kept((Exact)from.y * once), x = once * from.x;
    }
    looked_from(self, device, from, looks_along(x, y, z, X_Z_Y), 1);
    lit(device);
    body_shown(self, device, who);
}
void layer_shown(uint8_t *self, void *device) {   // what is on the scene's own layer, when there is no one
    enum : uint32_t { WATERS_MADE = 0x133a270, SPRAYS = 0x133a380, LIGHTNINGS = 0x13ce524 };
    static const volatile double SQUARE = 90;
    const Exact length = root(SQUARE);
    Exact x = 0;
    float y = 0, z = 1;
    if (length != 0) {
        const Exact once = 1.0f / length;
        z = kept(once * -7.0f), y = kept(once * -5.0f), x = once * -4.0f;
    }
    looked_from(self, device, {-4, 3, -7}, looks_along(x, y, z, Y_X_Z), 40);
    of(0x9aa4a0, self - SCENE_ITSELF);
    tell(0xada8d0, at<void *>(LIGHTNINGS), in(self, LAYER), in(self, ITS_CAMERA));
    const uint32_t camera = in(self, ITS_CAMERA), layer = in(self, LAYER);
    tell(0x9d30e0, called<void *>(LAMPS), 0u, layer, camera);
    const auto waters = [] { return one_of<>(WATERS_MADE, 0x178, 0x947720); };
    for (uint32_t i = 0; i < 2; i++) {
        void *const its = waters();
        const uint32_t on = in(self, LAYER);
        void *const sprays = at<void *>(SPRAYS);
        const uint32_t one = of(0x941030, its), other = of(0x941010, its);
        if (i == 0) tell(0x955970, sprays, other, one, on);
        else tell(0x955a10, sprays, other, one, 0u, on);
    }
}
void __thiscall scene_shown(uint8_t *self, const float *times) {
    g_repeats_zzzzzzzn++;
    enum : uint32_t { IS_SHOWN = 2, BLUE = 0xff19337f, ALL_OF_IT = 7 };
    enum : uint32_t { A_PICTURE = 0x13417cc, A_SOUND = 0x13ce53c, A_FILM = 0x13ce638, PICTURE_READY = 0xc8, READY = 0xb0 };
    enum : uint32_t { GAME_TIME = 0, OWN_TIME = 3 };
    if (!(in(self, SCENE_HOW) & IS_SHOWN)) return;
    void *const device = at<void *>(SCREEN);
    ask(device, DRAWN_TO, in(self, TARGET));
    ask(device, BEGINS);
    uint32_t colour = BLUE;
    if (!in<uint8_t>(self, HAS_ONE)) {
        uint32_t made;
        colour = *tell<const uint32_t *>(0x402c40, &made, 0.0f, 0.0f, 0.0f, 1.0f);
    }
    ask(device, CLEARED, 0u, 0u, (uint32_t)ALL_OF_IT, colour, 1.0f, 0u);
    ask(device, MORE_BEGINS);
    if (in<uint8_t>(self, HAS_ONE)) someone_shown(self, device, times[GAME_TIME]);
    else layer_shown(self, device);
    ask(device, ENDS);
    ask(device, MORE_ENDS);
    ask(device, DRAWN_TO, 0u);
    if (!in<uint8_t>(self, IS_WAITING)) return;
    const auto is_not_ready = [](uint8_t *its, uint32_t ready) { return its && !its[ready]; };
    if (is_not_ready(reference(self, FIRST_WAIT).its<A_PICTURE>(), PICTURE_READY) || is_not_ready(reference(self, OTHER_WAIT).its<A_SOUND>(), READY) || is_not_ready(reference(self, LAST_WAIT).its<A_FILM>(), READY)) {
        const float waited = kept((Exact)in<float>(self, WAITED) + times[GAME_TIME]);
        in(self, SHOWN_FOR) = 0;
        in<float>(self, WAITED) = waited;
        if (waited > in<float>(self, WAITS_FOR)) of(0x9ac930, self - SCENE_ITSELF);
    } else {
        in(self, WAITED) = 0;
        in<float>(self, SHOWN_FOR) = kept((Exact)times[OWN_TIME] + in<float>(self, SHOWN_FOR));
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x932160[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZN::SpraysGoOn", 0x932160, first_0x932160, (&sprays_go_on), &g_repeats_zzzzzzzn);
static const uint8_t first_0x9c8390[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x54, 0x01, 0x00, 0x00, 0x53, 0xb8};
REWRITE("RepeatsZZZZZZZN::SpecksGoOn", 0x9c8390, first_0x9c8390, (&specks_go_on), &g_repeats_zzzzzzzn);
static const uint8_t first_0x9af4f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x93, 0x1c, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZN::SceneShown", 0x9af4f0, first_0x9af4f0, (&scene_shown), &g_repeats_zzzzzzzn);
