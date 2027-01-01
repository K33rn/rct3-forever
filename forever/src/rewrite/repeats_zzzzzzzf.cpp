// The sea spread over the land, a guest who comes in, a picture drawn with its edges, how many trains and cars a ride has, models drawn from the farthest,
// where a thing may be put, a row with a picture in it (tested by tools/equiv/tests/repeats_zzzzzzzf.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzf;

// ---- 0x942a70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Half { uint8_t x, z, is_far, unused; };   // (one of the two triangles of a square of the land)
struct Shore { uint32_t x, z; uint16_t side, unknown; float high; };   // (where water comes to the edge of the land)
static_assert(sizeof(Half) == 4 && sizeof(Shore) == 0x10);
int32_t __thiscall water_spread(uint8_t *self, Half from, float high, int32_t only) {   // from a triangle over all that is lower; how many, none when it comes to water that is not `only`
    g_repeats_zzzzzzzf++;
    struct Wet { uint32_t unknown; int32_t its; uint32_t unknown8; int32_t round; uint32_t state; uint32_t unknown14; };
    struct Tile { float corners[4]; uint32_t unknown[2]; };
    static_assert(sizeof(Wet) == 0x18 && sizeof(Tile) == 0x18);
    enum : uint32_t { ITS_ACROSS = 0x58, ITS_ALONG = 0x59, WET = 0x5c, ROUND = 0x60, TO_LOOK_AT = 0xa0, SHORES = 0xb0, TILES = 0x24, MOST_SHORES = 0x400 };
    enum State : uint32_t { NEW, DRY, BY_SHORE };
    enum Side : uint16_t { AT_LEFT, AT_RIGHT, AT_FRONT, AT_BACK };
    made_known(self);
    const uint8_t *grid = grid_known();
    const auto wet_at = [self](uint32_t x, uint32_t z, uint32_t is_far) -> Wet & { return in<Wet *>(self, WET)[(self[ITS_ACROSS] * z + x) * 2 + is_far]; };
    const auto tile_at = [&grid](uint32_t x, uint32_t z) -> const Tile & { return in<const Tile *>((void *)grid, TILES)[grid[ACROSS] * z + x]; };
    const auto to_look_at = [self](int32_t i) -> Half & { return in<Half *>(self, TO_LOOK_AT)[i]; };
    const int32_t round = ++in<int32_t>(self, ROUND);
    wet_at(from.x, from.z, from.is_far).round = round;
    to_look_at(0) = from;
    int32_t many = 1, found = 0;
    bool is_by_shore = false;
    const auto reached = [&](Wet &its, const Half &where) {
        its.round = round;
        to_look_at(many++) = where;
    };
    while (many) {
        while (many) {
            const Half here = to_look_at(--many);
            Wet &its = wet_at(here.x, here.z, here.is_far);
            const float *const corners = tile_at(here.x, here.z).corners;
            const float a = corners[here.is_far ? 3 : 0], b = corners[here.is_far ? 2 : 1], c = corners[here.is_far ? 1 : 2];
            const bool a_low = a < high, b_low = b < high, c_low = c < high;
            if (!a_low && !b_low && !c_low) {
                its.state = DRY;
                continue;
            }
            if (is_by_shore) its.state = BY_SHORE;
            else {
                if (only && its.its != only) return 0;
                found++;
                its.state = NEW;
            }
            const auto goes_to = [&](uint8_t x, uint8_t z) {
                const Half next = {x, z, (uint8_t)(1 - here.is_far), 0};
                if (x >= grid[ACROSS] || z >= grid[ALONG]) return;
                Wet &its_next = wet_at(x, z, next.is_far);
                if (its_next.round != round && tell<uint8_t>(0x941ef0, self, high, &here, &next, grid)) reached(its_next, next);
            };
            const uint8_t beside = (uint8_t)(here.is_far * 2 - 1);
            if (a_low || b_low) goes_to(here.x, here.z + beside);
            if (a_low || c_low) goes_to(here.x + beside, here.z);
            if (b_low || c_low) goes_to(here.x, here.z);
        }
        if (!found) break;
        if (!is_by_shore) {   // then over what is beyond the edge of the land, and in again from there
            is_by_shore = true;
            of(0x95ad10, in<void *>(self, SHORES));
        }
        const int32_t across = self[ITS_ACROSS], along = self[ITS_ALONG];
        grid = grid_known();
        bool is_more = false;
        const auto shore = [&](uint32_t x, uint32_t z, uint32_t is_far, uint32_t one, uint32_t other, uint16_t side) {
            const Wet &its = wet_at(x, z, is_far);
            if (its.round != in<int32_t>(self, ROUND) || its.state != NEW) return;
            const float *const corners = tile_at(x, z).corners;
            if (!(corners[one] < high) && !(corners[other] < high)) return;
            const Shore at = {x, z, side, 0, high};
            if (tell<uint8_t>(0x95ad40, in<void *>(self, SHORES), &at)) is_more = true;
        };
        const uint8_t last_x = (uint8_t)(across - 1), last_z = (uint8_t)(along - 1);
        for (int32_t x = 0; x < across; x++) shore((uint8_t)x, 0, 0, 0, 1, AT_FRONT);
        for (int32_t z = 0; z < along; z++) shore(last_x, (uint8_t)z, 1, 1, 3, AT_RIGHT);
        for (int32_t x = across - 1; x >= 0; x--) shore((uint8_t)x, last_z, 1, 3, 2, AT_BACK);
        for (int32_t z = along - 1; z >= 0; z--) shore(0, (uint8_t)z, 0, 2, 0, AT_LEFT);
        if (!is_more) continue;
        Shore all[MOST_SHORES];
        const int32_t many_shores = tell<int32_t>(0x95b320, in<void *>(self, SHORES), high, all);
        static const uint8_t CORNERS[][2] = {{0, 2}, {1, 3}, {0, 1}, {2, 3}};
        for (int32_t i = 0; i < many_shores; i++) {
            const Shore &at = all[i];
            const Half where = {(uint8_t)at.x, (uint8_t)at.z, at.side == AT_RIGHT || at.side == AT_BACK, 0};
            const float *const corners = tile_at(where.x, where.z).corners;
            if (!(corners[CORNERS[at.side][0]] < at.high) && !(corners[CORNERS[at.side][1]] < at.high)) continue;
            Wet &its = wet_at(where.x, where.z, where.is_far);
            if (its.round != round || its.state == DRY) reached(its, where);
        }
    }
    return found;
}

// ---- 0x7a7e40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__cdecl guest_come_in() {   // on a free square, dressed as the first family is (none when a part is missing or there is no square)
    g_repeats_zzzzzzzf++;
    enum : uint32_t { IS_MISSING = 0x1306c6c, MODELS = 0x13070cc, NAMES = 0x10efc34, MANY = 5, KIND = 0x120, UNKNOWN121, PARTS = 0x124, EACH_PART = 0x14, SINCE = 0x1b4, WAY = 0x198, OFF = 0x100, POSE = 0x50, ANGLE = 0x110, MARKS = 0xc0, LOOKS = 0xc5, ONE_SIZE = 0x4d8, OTHER_SIZE = 0x4dc, A_GUEST = 0xb };
    if (at<uint8_t>(IS_MISSING)) return nullptr;
    const uint8_t *const grid = grid_there();
    void *parts[MANY];
    for (uint32_t i = 0; i < MANY; i++) {
        if (!at(MODELS))
            if (void *const room = memory(0x6c)) of(0x7be2f0, room);
        parts[i] = tell<void *>(0x7bbde0, at<void *>(MODELS), at<const char *[]>(NAMES)[i]);
        if (!parts[i]) {
            at<uint8_t>(IS_MISSING) = 1;
            return nullptr;
        }
    }
    const uint8_t last_x = grid[ACROSS] - 1, last_z = grid[ALONG] - 1;
    void *const square = tell<void *>(0x71ef40, map_kept(), 0u, 0u, (uint32_t)last_x, (uint32_t)last_z, 1u);
    if (!square) return nullptr;
    uint32_t room[4];
    const Bits place = *tell<const Bits *>(0x726930, square, room);
    uint8_t *const self = (uint8_t *)made_new(0x560, 0x7a7260, 0u, 0u, 0u);
    for (uint32_t i = 0; i < MANY; i++) refers_to(self + PARTS + i * EACH_PART, parts[i]);
    self[KIND] = A_GUEST, self[UNKNOWN121] = 0;
    in(self, SINCE) = in(times(), 0x48);
    tell(0x7cd6e0, self, wide_text("%ME%"));
    struct Spots { struct { Bits is; uint32_t w; } *all; uint32_t unknown; int16_t now; };
    Spots &way = in<Spots>(self, WAY);
    tell(0x7e5110, &way, 1u);
    way.all[0].is = place;
    way.now = 0;
    const auto some_way_off = [] { return kept(luck() * 2.5f - 1.25f); };
    Place &off = in<Place>(self, OFF);
    off.x = some_way_off();
    off.z = some_way_off();
    Matrix &pose = in<Matrix>(self, POSE);
    pose = UNMOVED;
    const Place &spot = *(const Place *)&way.all[way.now].is;
    const Place stands = {kept((Exact)off.x + spot.x), kept((Exact)off.y + spot.y), kept((Exact)off.z + spot.z)};
    memcpy(&pose.bits(), &stands, sizeof stands);
    in<float>(self, ANGLE) = kept(luck() * 6.28318548f);
    for (uint32_t k = 0; k < 5; k++) self[MARKS + k] = 0;
    self[LOOKS] = any() & 0xf;
    const auto size = [] { return kept(luck() * 0.8f + 0.1f); };
    in<float>(self, OTHER_SIZE) = size();
    in<float>(self, ONE_SIZE) = size();
    made_known(self);
    return self;
}

// ---- 0xc1cea0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spot2 { float x, y; };
uint32_t colour_of(float red, float green, float blue, float clear) {
    uint32_t colour;
    tell(0x402c40, &colour, red, green, blue, clear);
    return colour;
}
template <uint32_t FUNCTION, class... A> const void *effect_with(void *room, const A *...a) {   // (each of these takes sixteen, those that it does not use of no size)
    using Given = const void *;
    uint8_t none;
    Given all[16] = {a...};
    for (uint32_t i = sizeof...(a); i < 16; i++) all[i] = &none;
    return ((Given(__thiscall *)(void *, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given, Given))FUNCTION)(
        room, all[0], all[1], all[2], all[3], all[4], all[5], all[6], all[7], all[8], all[9], all[10], all[11], all[12], all[13], all[14], all[15]);
}
void __thiscall passed_over(uint8_t *self, void *device, uint32_t source, void *picture, uint8_t has_edges, uint32_t how, float clear) {   // the whole screen, by one triangle larger than it
    g_repeats_zzzzzzzf++;
    enum : uint32_t { WIDE_IS = 8, HIGH_IS = 0xc, LEVEL = 0x30, CORNERS = 0x34, MESH_OF_ALL = 0x38, MIXES = 0x40, BLURS = 0x44, HAS_STRENGTH = 0x58, BRIGHT = 0x5c, STRENGTH = 0x60 };
    enum Device : uint32_t { DRAWS_ON = 0x34, DRAWS = 0x44, DRAWN = 0x50, WITH = 0xb0, ONTO = 0xc8, OPENED = 8, CLOSED = 0xc, LET_GO = 0x14 };
    enum How : uint32_t { ONCE, TWICE, FOUR_TIMES, MIXED };
    struct Corner { float x, y, z, w, u, v, more[9]; };
    static_assert(sizeof(Corner) == 0x3c);
    const auto across = [self](uint32_t which) { return kept((Exact)in<uint32_t>(self, which)); };
    const Spot2 down = {0, across(HIGH_IS)}, over = {across(WIDE_IS), 0}, outside = {-0.53125f, -0.53125f};
    Spot2 on[4], of_it[4];
    tell(0xc1c2e0, on, &outside, &over, &down);
    const Spot2 whole_down = {0, 1}, whole_over = {1, 0}, start = {0, 0};
    tell(0xc1c2e0, of_it, &start, &whole_over, &whole_down);
    void *const buffer = in<void *>(self, CORNERS);
    Corner *const to = ask<Corner *>(buffer, OPENED, 0u, 3u, 0u);
    if (!to) return;
    ask(in<void *>(self, CORNERS), CLOSED);
    uint32_t room[16];
    const float ALL_OF = 255;
    const auto byte_of = [](Exact v) { return (uint32_t)(uint8_t)whole(v); };
    const auto corners_put = [&](auto more) {
        for (uint32_t i = 0; i < 3; i++) {
            Corner &its = to[i];
            its.x = on[i].x, its.y = on[i].y, its.z = 0, its.w = 1, its.u = of_it[i].x, its.v = of_it[i].y;
            more(its, i);
        }
    };
    if (how <= FOUR_TIMES) {
        corners_put([](Corner &its, uint32_t) {
            for (uint32_t k = 0; k < 9; k++) its.more[k] = k % 4 ? 0 : 1;
        });
        const uint32_t times = 1u << how;
        const uint32_t light = colour_of(0, 0, in<float>(self, BRIGHT), clear);
        const uint32_t strong = colour_of(0, 0, 0, self[HAS_STRENGTH] ? in<float>(self, STRENGTH) : 1.0f);
        const uint32_t edges = has_edges, level = in(self, LEVEL);
        ask(device, WITH, in(self, BLURS), effect_with<0xc1c990>(room, &source, &level, &edges, &times, &light, &strong));
    } else if (how == MIXED) {
        corners_put([&](Corner &its, uint32_t i) { its.more[0] = of_it[i].x, its.more[1] = of_it[i].y, its.more[2] = 0; });
        float sharp = 0;
        if (clear < 0.99000001f) {
            const float some = kept(0.5f / ((Exact)1.0f - clear)), least = some <= 0 ? 0 : some;
            sharp = least < 1 ? least : 1;
        }
        if (has_edges) {
            const uint32_t strong = byte_of((Exact)sharp * in<float>(self, STRENGTH) * ALL_OF), bright = byte_of((Exact)in<float>(self, BRIGHT) * ALL_OF);
            const uint32_t light = 1u << 24 | bright * 0x10101, edge = byte_of((Exact)clear * ALL_OF) << 24 | strong * 0x10101;
            const uint32_t pictured = of(0xbfc470, picture);
            ask(device, WITH, in(self, MIXES), effect_with<0xc1cae0>(room, &source, &pictured, &edge, &light));
        } else {
            const uint32_t colour = byte_of((Exact)sharp * ALL_OF) * 0x10101 | byte_of((Exact)clear * ALL_OF) << 24;
            ask(device, WITH, in(self, MIXES), effect_with<0xc1cc20>(room, &source, &colour));
        }
    }
    ask(device, ONTO, picture);
    ask(device, DRAWS_ON);
    ask(device, DRAWS, in(self, MESH_OF_ALL));
    ask(device, DRAWN);
    ask(in<void *>(self, CORNERS), LET_GO);
}

// ---- 0x57ca10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct RideText : Found {   // one of the texts about rides and shops
    explicit RideText(uint32_t name) { tell(0x4040f0, this, words(name), 0x12f4c04u, 1u); }
    TextBlock *text() const { return wide_or_none((const uint16_t *)its); }
};
void __fastcall trains_and_cars_shown(uint8_t *self) {   // how many a ride may have, and what its length is called
    g_repeats_zzzzzzzf++;
    enum : uint32_t { RIDE_OF = 0xf8, TRAIN_KIND = 0x700, FEWER = 0x10c, HOW_MANY = 0x110, LABEL = 0x114, BESIDE_IT = 0x118, CARS = 0x11c, LEAST = 0x20, MOST = 0x24, IS_TOLD = 0xb0, AS_LARGE = 0x20 };
    enum : uint32_t { TOO_SHORT = 0xf3bcfc, NOT_ALLOWED = 0xf3bce0, MANY_CARS = 0xf3bcb4, MANY_TRAINS = 0xf3bc8c };
    void *const ride = in<void *>(self, RIDE_OF);
    void *const kind = in<void *>(ride, TRAIN_KIND);
    const auto many = [self] { return child(self, HOW_MANY); };
    int32_t &cars = in<int32_t>(self, CARS);
    if (!kind) {
        tell(0x6a8350, many(), 0u, 0u, 0u);
        cars = 0;
        tell(0x6a8300, many(), 0u);
        hidden(many());
        return;
    }
    const int32_t for_station = of<int32_t>(0x5aebb0, ride);
    int32_t most = in<int32_t>(kind, MOST);
    Text why(no_wide_text());
    const bool is_short = for_station < most;
    if (is_short) most = for_station;
    {
        const RideText name(is_short ? TOO_SHORT : NOT_ALLOWED);
        let_go(why.handed_over());
        why.block = name.text();
    }
    ask(in<void *>(self, RIDE_OF), IS_TOLD, &why.block);
    tell(0x6a8180, many(), &why.block);
    const int32_t least = in<int32_t>(kind, LEAST);
    if (most < least) most = least;
    tell(0x6a8350, many(), least, most, 1u);
    cars = of<int32_t>(0x5a1b40, in<void *>(self, RIDE_OF));
    if (cars > most) {
        cars = most;
        tell(0x5b0460, in<void *>(self, RIDE_OF), most);
    }
    tell(0x6a8380, many(), &cars);
    const bool is_one = in(kind, MOST) == 1;
    const auto shown_or_not = is_one ? hidden : shown;
    shown_or_not(child(self, FEWER));
    shown_or_not(many());
    {
        const RideText name(is_one ? MANY_CARS : MANY_TRAINS);
        const Text text(name.text());
        tell(0x41bea0, child(self, LABEL), &text.block);
    }
    float room[2];
    void *const label = child(self, LABEL);
    const Spot2 &size = *ask<const Spot2 *>(label, AS_LARGE, room);
    const float left = in<float>(label, X0), top = in<float>(label, Y0);
    put(label, left, top, (Exact)size.x + left, (Exact)size.y + top);
    const float one = in<float>(child(self, LABEL), X1), other = in<float>(child(self, FEWER), X1);
    const Exact after = (Exact)(one >= other ? one : other) + 10.0f;
    void *const beside = child(self, BESIDE_IT);
    const float its_top = in<float>(beside, Y0);
    put(beside, after, its_top, wide(beside) + after, high(beside) + its_top);
}

// ---- 0xced5f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void nearer_by(float far_off) {   // (what is drawn from here on comes before what is as far off)
    enum : uint32_t { VIEW = 0x1400240, CAMERA = 0x1400160, IS_OLD = 0x1400304, NEARER = 0x14002fc };
    at<uint8_t>(IS_OLD) |= 1;
    at<float>(NEARER) = far_off;
    void *const device = at<void *>(SCREEN);
    of(0xcd75c0, &at(CAMERA));
    placed_as(device, OF_VIEW, &at(VIEW));
}
void __fastcall models_drawn(uint8_t *self) {   // those that are solid first, then those that one sees through
    g_repeats_zzzzzzzf++;
    struct Model { float far_off; uint32_t its_place; uint32_t unknown8[3]; uint32_t kind; };
    struct Own { uint32_t its; uint32_t unknown4; uint32_t colours; uint32_t unknown0c[7]; int32_t many; uint32_t unknown2c; const uint32_t *all; };
    struct Part { int32_t thing, which; float far_off; };
    static_assert(offsetof(Model, kind) == 0x14 && offsetof(Own, many) == 0x28 && offsetof(Own, all) == 0x30);
    enum : uint32_t { THINGS = 0, EACH_THING = 0x70, DRAWERS = 0x10, FIRST = 0x58, MANY = 0x70, SECOND = 0x78, PARTS = 0x7c, MANY_PARTS = 0x80, IN_ORDER = 0x88, SEEN_THROUGH = 2, NO_MORE = 0x10f2fa0 };
    enum Thing : uint32_t { ITS_POSE = 0x10, IS_FADED = 0x50, FADED = 0x54, IS_SHOWN = 0x58, PIECES = 0x64, EACH_PIECE = 0xc };
    const auto model = [self](uint32_t list, int32_t i) { return in<Model **>(self, list)[i]; };
    in(self, MANY_PARTS) = 0;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++)
        if (const Own *const its = (const Own *)model(FIRST, i))
            for (int32_t k = 0; k < its->many; k++) tell(0xce9470, called<void *>(0xcec500), its->all[k], its->colours, its->its);
    void *const device = at<void *>(SCREEN);
    const Matrix still = UNMOVED;
    const auto models = [&](uint32_t list, bool is_through, uint32_t draws) {
        for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
            const Model *const its = model(list, i);
            if (!its || (its->kind == SEEN_THROUGH) != is_through) continue;
            nearer_by(kept((Exact)its->far_off - 1.0f));
            of(draws, model(list, i));
        }
    };
    const auto parts = [&](bool is_through) {
        for (int32_t i = 0; i < in<int32_t>(self, MANY_PARTS); i++) {
            const Part &part = in<const Part *>(self, PARTS)[in<const int32_t *>(self, IN_ORDER)[i]];
            uint8_t *const thing = in<uint8_t *>(self, THINGS) + part.thing * EACH_THING;
            if (!thing[IS_SHOWN]) break;
            const auto piece = [&] { return *(const Model *const *)(in<const uint8_t *>(thing, PIECES) + part.which * EACH_PIECE); };
            if ((piece()->kind == SEEN_THROUGH) != is_through) continue;
            nearer_by(kept((Exact)part.far_off - 1.0f));
            const uint8_t *const place = (const uint8_t *)(uintptr_t)piece()->its_place;
            const int32_t drawer = tell<int32_t>(0xceb190, self, in((void *)place, 0x28), in((void *)place, 0x24), 0u, (uint32_t)NO_MORE);
            const bool is_faded = thing[IS_FADED] != 0;
            tell(0xcf09b0, in<void **>(self, DRAWERS)[drawer], thing + ITS_POSE, part.which, in((void *)piece(), 0x10), (uint32_t)is_faded, is_faded ? in(thing, FADED) : (uint32_t)::ONE, 0u);
        }
    };
    const auto all = [&](bool is_through) {
        placed_as(device, OF_WORLD, &still);
        models(FIRST, is_through, 0xcec9b0);
    };
    all(false);
    of(0xceb670, self);
    parts(false);
    placed_as(device, OF_WORLD, &still);
    of(0xceb410, self);
    models(SECOND, false, 0xcecc40);
    models(FIRST, true, 0xcec9b0);
    parts(true);
    placed_as(device, OF_WORLD, &still);
    models(SECOND, true, 0xcecc40);
    view_as_before(1);
}

// ---- 0x841f70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall places_looked_at(uint8_t *self, int32_t many) {   // whether what is to be put may be where it is, among the things that are there
    g_repeats_zzzzzzzf++;
    enum : uint32_t { KEPT = 0x130bb20, MANY_KEPT = 0x130bb24, EACH_KEPT = 0x1c, HELD = 0x64, WHAT_FOR = 0xa4, MAY_BE = 0xa8, COLUMN = 0xac, ROW = 0xb0, LOW = 0xb4, HIGH = 0xb8 };
    enum Its : uint32_t { FLAGS = 0x58, SHAPE = 0x9c, AS_HIGH = 0xa8, ITS_SCENE = 0xbc, ITS_SURFACE = 0x40, CORNERS_OF = 0x2c };
    enum What : uint32_t { LOOKS, REMOVES };
    if (many > at<int32_t>(MANY_KEPT)) tell(0x841ed0, &at(KEPT), many);
    const auto entry = [](int32_t i) { return at<uint8_t *>(KEPT) + i * EACH_KEPT; };
    for (int32_t i = 0; i < many; i++) kept_where(0xf2776c, part_in(in<void *>(self, HELD + i * 4), ATTRACTION), 0x733a90, [&] { return entry(i); });
    uint8_t &may_be = self[MAY_BE];
    const auto low = [self] { return in<const float *>(self, LOW); };
    const auto high = [self] { return in<const float *>(self, HIGH); };
    const auto looked_at = [&](uint8_t *its) {
        struct Shape { uint32_t unknown, flags, unknown8[2]; int32_t across; uint32_t unknown14; const uint8_t *cells; };
        static_assert(offsetof(Shape, cells) == 0x18);
        uint8_t *const shape = its + SHAPE;
        const auto kind = [shape] { return *(const Shape *const *)shape; };
        if (kind()->flags >> 3 & 1 && !(in(its, FLAGS) & 1)) {
            may_be = 0;
            return;
        }
        if (!of<uint8_t>(0x827960, its)) return;
        const auto is_any = [&] {
            for (uint32_t k = 0; k < 4; k++)
                if (high()[k] > low()[k]) return true;
            return false;
        };
        if (!is_any()) return;
        int32_t x, z;
        tell(0x827530, shape, in(self, COLUMN), in(self, ROW), &x, &z);
        uint8_t *const scene = part_of(&in(its, ITS_SCENE), PLACED);
        uint8_t *const surface = scene ? (uint8_t *)inside(scene, ITS_SURFACE) : nullptr;
        if (surface) {
            struct { Place is; uint32_t w; } corners[4];
            uint8_t *const grid = grid_there();
            for (auto &corner : corners) corner.w = NO_NUMBER;
            ask(grid, CORNERS_OF, corners, (uint32_t)self[COLUMN], (uint32_t)self[ROW]);
            const auto is_met = [&](const float *heights) {
                for (uint32_t k = 0; k < 4; k++) memcpy(&corners[k].is.y, &heights[k], sizeof(float));
                return ((uint8_t(__fastcall *)(void *, void *, uint32_t, uint32_t, const void *))0x85e7b0)(shape, surface, in(self, COLUMN), in(self, ROW), corners) != 0;
            };
            if (!is_met(low()) && is_met(high())) may_be = 0;
            return;
        }
        struct Cell2 { uint32_t flags; int32_t high; uint32_t unknown[3]; };
        const auto cell = [&]() -> const Cell2 & { return ((const Cell2 *)kind()->cells)[kind()->across * z + x]; };
        if (!(cell().flags & 1)) return;
        const int32_t is_high = cell().high + of<int32_t>(0x827930, its);
        const Exact top = (Exact)is_high * at<const float>(0xf29428);   // (one step is one high)
        for (uint32_t k = 0; k < 4; k++)
            if (top < high()[k] && top >= low()[k]) may_be = 0;
    };
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const its = ((Reference *)entry(i))->its<ATTRACTION>();
        if (!its) continue;
        const uint32_t what = in(self, WHAT_FOR);
        if (what == LOOKS) looked_at(its);
        else if (what == REMOVES) {
            made_known(its);
            if (in(in<void *>(its, SHAPE), 4) >> 4 & 1) ask(its, 0, 1u);
            else if (!of<uint8_t>(0x827960, its)) of(0x82fc30, its);
        }
    }
}

// ---- 0xc6a040 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall picture_put_in(uint8_t *self, void *picture, uint32_t how, float large, uint8_t is_plain, uint8_t is_shaded) {   // a row's or a column's, as wide or as high as it is when not told
    g_repeats_zzzzzzzf++;
    enum : uint32_t { SCREENS = 0x13e6d00, EDGE_X = 0x194, EDGE_Y = 0x198, ITS_FLAGS = 0x1c, IS_COLUMN = 4, PART_OF = 0x6c, SHADE = 0xff202020, AS_IT_IS = 0x3f800000 };
    void *const screens = at<void *>(SCREENS);
    const float edge_x = kept((Exact)in<float>(screens, EDGE_X) * 2.0f), edge_y = kept((Exact)in<float>(screens, EDGE_Y) * 2.0f);
    const bool is_column = (self[ITS_FLAGS] & IS_COLUMN) != 0;
    void *drawn = picture;
    if (is_column) {
        how |= 0x103;
        if (is_plain) how = (how & ~3u) | 0x1080;
        else if (!(how & 0x1000)) how |= 0x4000;
    } else {
        how |= 0x83;
        if (is_plain) how = (how & ~3u) | 0x2100;
        else if (!(how & 0x2000)) how |= 0x800;
        if (is_shaded) {
            void *const room = memory(0xf0);
            drawn = nullptr;
            if (room) {
                const float GREY = 0.690196097f;
                Text none;
                tell(0xbd05b0, &none.block, 0u);
                uint32_t grey;
                tell(0x402bf0, &grey, GREY, GREY, GREY);
                drawn = tell<void *>(0xc69ab0, room, &none.block, picture, 0x8190u, 0u, 0.0160000008f, grey);
            }
        }
    }
    const Rect whole_of = {0, 0, 1, 1};
    Rect room_for_it;
    const Rect &its = *ask<const Rect *>(picture, PART_OF, &room_for_it, &whole_of);
    const Exact its_wide = (Exact)its.right - its.left, its_high = (Exact)its.bottom - its.top;
    Spot2 size;
    if (is_column) size = {large == 0 ? kept(its_wide + edge_x) : large, kept(its_high + edge_y)};
    else {
        const float as_high = kept(its_high);
        size = {kept(its_wide + edge_x), large == 0 ? kept((Exact)as_high + edge_y) : large};
    }
    void *made = nullptr;
    if (void *const room = memory(0x100)) {
        const char *const name = ask<const char *>(picture, 0);
        const Text text(name ? wide_text(name) : no_wide_text());
        const Spot2 where = {0, 0};
        made = tell<void *>(0xc69e20, room, &text.block, drawn, &where, &size, how, (uint32_t)AS_IT_IS, 0u, (uint32_t)SHADE, 0u);
    }
    tell(0xc69f00, self, made);
    return made;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x942a70[] = {0xb8, 0x90, 0x40, 0x00, 0x00, 0xe8, 0xf6, 0xac, 0x49, 0x00, 0x53, 0x55, 0x56, 0x8b};
REWRITE("RepeatsZZZZZZZF::WaterSpread", 0x942a70, first_0x942a70, (&water_spread), &g_repeats_zzzzzzzf);
static const uint8_t first_0x7a7e40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x87, 0x63, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZF::GuestComeIn", 0x7a7e40, first_0x7a7e40, (&guest_come_in), &g_repeats_zzzzzzzf);
static const uint8_t first_0xc1cea0[] = {0x81, 0xec, 0x8c, 0x00, 0x00, 0x00, 0x53, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x0c};
REWRITE("RepeatsZZZZZZZF::PassedOver", 0xc1cea0, first_0xc1cea0, (&passed_over), &g_repeats_zzzzzzzf);
static const uint8_t first_0x57ca10[] = {0x6a, 0xff, 0x68, 0x94, 0x00, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZF::TrainsAndCarsShown", 0x57ca10, first_0x57ca10, (&trains_and_cars_shown), &g_repeats_zzzzzzzf);
static const uint8_t first_0xced5f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZF::ModelsDrawn", 0xced5f0, first_0xced5f0, (&models_drawn), &g_repeats_zzzzzzzf);
static const uint8_t first_0x841f70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb3, 0x0b, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZF::PlacesLookedAt", 0x841f70, first_0x841f70, (&places_looked_at), &g_repeats_zzzzzzzf);
static const uint8_t first_0xc6a040[] = {0x6a, 0xff, 0x68, 0x42, 0x2d, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZF::PicturePutIn", 0xc6a040, first_0xc6a040, (&picture_put_in), &g_repeats_zzzzzzzf);
