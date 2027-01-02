// What goes on in the park from one frame to the next, and the waters with what is seen in them
// (tested by tools/equiv/tests/repeats_zzzzzzzzm.inc).
#include "game_text.h"
#include "whereabouts.h"
#include "drawn_alike.h"

namespace {

volatile long g_repeats_zzzzzzzzm;
void *the(uint32_t which) { return at<void *>(which); }

// ---- 0x43d940 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Seen {   // a camera's way of looking
    uint8_t unknown00[0x18];
    uint32_t flags;
    uint8_t unknown1c[8];
    uint32_t doing;
    enum : uint32_t { HEARD = 2, IS_OVER = 4 };
};
struct Passing {
    uint8_t unknown000[0x54];
    uint8_t is_next;
    uint8_t unknown055[3];
    uint32_t key, other_key;
    uint8_t unknown060[0x68];
    void *nothing_shown, *paused_over;
    uint8_t unknown0d0[0x10];
    enum : int32_t { MOST = 0x20 };
    void *asked[MOST];
    int32_t first, past;
    uint8_t unknown168[0x3c];
    uint32_t is_moved;
    uint8_t unknown1a8[8];
    Seen *film;
    uint32_t unknown1b4;
    Seen *still;
    uint8_t unknown1bc[0x120];
    uint32_t stops;
    uint32_t sounds;
    uint32_t unknown2e4;
    float waited;
    uint8_t unknown2ec[0x1c];
    uint32_t *flown;
    uint32_t before_flown;
    uint8_t unknown310[0x40];
    Seen **tunes;
    int32_t many, which;
    Seen *tune, *quiet;
};
static_assert(offsetof(Passing, asked) == 0xe0 && offsetof(Passing, first) == 0x160 && offsetof(Passing, is_moved) == 0x1a4 && offsetof(Passing, still) == 0x1b8 && offsetof(Passing, stops) == 0x2dc && offsetof(Passing, waited) == 0x2e8 && offsetof(Passing, flown) == 0x308 && offsetof(Passing, tunes) == 0x350 && offsetof(Passing, quiet) == 0x360);
enum State : uint32_t { NOTHING = 0, HELD = 0xe, LEFT_ALONE = 0x13 };
enum Sound : uint32_t { STARTS = 0x475cb0, ENDS = 0x475d00, STOPS = 0x475d50, AS_LOUD = 0x4756e0 };
void *states() { return called<void *>(0x440fd0); }
uint32_t state() { return in(states(), 0x70); }
bool may(uint32_t what) { return tell<uint8_t>(0x43ffb0, states(), what); }
void state_ends(uint32_t which) { tell(0x440bf0, states(), which, 0u); }
struct Step {   // the time that has passed, to be handed to others
    uint32_t words[9];
    Step(float time, float how) { of(0xcdb780, this), tell(0xcdb7b0, this, time, how); }
};
void told_of_screen(uint32_t is_on) { tell(0x617f40, at<void *>(0x12f5770), is_on, wide_text("")); }
void flight_ended(Passing *self) {
    enum : uint32_t { ITS_CAMERA = 0x48, ENDED = 0xf284e0 };
    self->waited = 0;
    if (!self->flown) return;
    in(at(SHOWS) ? the(SHOWS) : called<void *>(0xa63450), ITS_CAMERA) = self->before_flown;
    uint32_t *const old = self->flown;
    self->before_flown = 0;
    if (old) {
        *old = ENDED;
        ((void(__cdecl *)(void *))0xbce000)(old);
    }
    self->flown = nullptr;
}
bool is_left_alone(Passing *self, float seconds) {   // whether the screen was dark already, and is so still
    enum : uint32_t { LONGEST = 0x10eda7c, FIRST_KEY = 5, SECOND_KEY = 0x16 };
    if (state() != LEFT_ALONE) return flight_ended(self), false;
    const bool was = self->waited > 0;
    if (!was) told_of_screen(1);
    const Exact waited = (Exact)seconds + self->waited;
    self->waited = kept(waited);
    if (!(waited > at<float>(LONGEST))) {
        if (!was) of(0x438140, self);
        return was;
    }
    told_of_screen(0);
    state_ends(self->key), state_ends(self->other_key);
    of(0x440ea0, states());
    self->key = FIRST_KEY, self->other_key = SECOND_KEY;
    flight_ended(self);
    return false;
}
void asked_for_done(Passing *self) {
    enum : uint32_t { ITS_PAGE = 0x12f83f0, ASKS = 0xf285d0 };
    while (self->first != self->past) {
        void *const what = self->asked[self->first++];
        if (self->first >= Passing::MOST) self->first = 0;
        if (!what) return;
        const uint32_t asks = ASKS;
        tell(0x6af3e0, the(ITS_PAGE), &asks, what);
    }
}
bool is_shown_only(Passing *self, float seconds) {   // when there is no park
    enum : uint32_t { STEPS = 8 };
    const Timed timed(0x1105ea8);
    if (state() == NOTHING) {
        const Step step(seconds, seconds);
        ask(self->nothing_shown, STEPS, &step);
        return true;
    }
    if (state() == HELD) {
        const Step step(seconds, seconds);
        ask((uint8_t *)self->paused_over + 8, STEPS, &step);
    }
    if (self->still) {
        tell(0x46b8b0, self->still, seconds);
        if (self->still->flags & Seen::IS_OVER) of(0x437de0, self);
    }
    if (self->film) {
        tell(0x46b8b0, self->film, seconds);
        if (self->film->flags & Seen::IS_OVER) tell(0x438040, self, 0u);
    }
    return false;
}
void ends_as_asked() {
    enum : uint32_t { IS_ENDED = 0x10ec73c, HAS_PARK = 0x1341c54, IS_CLOSED = 0x10edca0, SETTING = 0x3d };
    const auto set_off = [] { ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(SETTING, 0); };
    if (at<uint8_t>(IS_ENDED)) {
        const uint32_t has = at(HAS_PARK);
        at<uint8_t>(IS_ENDED) = 0;
        if (has) set_off(), state_ends(2), state_ends(0x16);
    }
    if (at(IS_CLOSED)) set_off(), ((void(__fastcall *)(uint32_t, uint8_t))0x639ec0)(5, 0);
}
void guests_come(Passing *self, float step) {
    enum : uint32_t { IS_KEPT_OUT = 0x10edad0, IS_SHUT = 0x14, PARK = 0x1306194, GUESTS_IN = 0x1306c68 };
    struct Park {
        uint8_t unknown000[0x5c];
        uint32_t flags;
        float *most;
        int32_t most_at;
        uint8_t unknown068[0xac];
        float *worth;
        int32_t worth_at;
        uint8_t unknown11c[0x34];
        float *liked;
        int32_t liked_at;
        uint8_t unknown158[0x20];
        float how_many;
        uint8_t unknown17c[0x10];
        float draws;
        enum : uint32_t { IS_OPEN = 1 };
    };
    static_assert(offsetof(Park, worth) == 0x114 && offsetof(Park, liked) == 0x150 && offsetof(Park, how_many) == 0x178 && offsetof(Park, draws) == 0x18c);
    constexpr float PLENTY = 200, CHANCES = 131072, AS_OFTEN = 96;
    Park *const park = at(PARK) ? at<Park *>(PARK) : called<Park *>(0x708520);
    if (at(IS_KEPT_OUT) || called<uint8_t *>(0x40e800)[IS_SHUT] || !(park->flags & Park::IS_OPEN)) return;
    const Timed timed(0x1103ff0);
    float worth = park->worth[park->worth_at];
    if (worth > PLENTY) worth = kept(((Exact)worth - PLENTY) * 0.5f + PLENTY);   // (half of what is over)
    if (!(worth > 0)) worth = 0;
    const float how_many = park->how_many;
    park->draws = kept((Exact)worth + park->liked[park->liked_at]);
    const float chance = kept(called<Exact>(0x475180) * CHANCES);
    const int32_t rides = of<int32_t>(0x437a10, self);
    if (!((Exact)rides * how_many * step * AS_OFTEN > chance) || !(park->most[park->most_at] < park->draws)) return;
    ((void(__fastcall *)(uint32_t))0x781da0)(0xb);
    if (!at(GUESTS_IN)) made_new(0x58, 0x7a70a0, 0u, 0u, 0u);
    of(0x7a9a80, the(GUESTS_IN));
}
float park_step(Passing *self, float seconds, bool is_dark) {   // none while it is stopped
    enum : uint32_t { MAY_STOP = 0x2e, IS_FASTEST = 0x30, IS_FAST = 0x2f, FASTEST = 0x10ec744, FAST = 0x10ec740 };
    if (!is_dark && (may(MAY_STOP) || (~(self->stops >> 1) & self->stops & 1))) return 0;
    float step = may(IS_FASTEST) ? kept((Exact)at<float>(FASTEST) * seconds) : may(IS_FAST) ? kept((Exact)at<float>(FAST) * seconds) : seconds;
    if (is_dark) step = kept((Exact)step * 0.01f);
    guests_come(self, step);
    called(0x79c950), called(0x79cb60);
    return step;
}
float far_from_park() {   // how far the camera is from the land: 0 when it is near, 1 when it is far
    enum : uint32_t { HEIGHTS = 0x3c, ITS_CAMERA = 0x48, OWN_CAMERA = 0x200, PLACE = 0x160 };
    constexpr float ALL_FAR = 300, ALL_NEAR = 50, PART = 0.00400000019f;
    uint8_t *const show = at(SHOWS) ? at<uint8_t *>(SHOWS) : called<uint8_t *>(0xa63450);
    const auto camera = [show] { return in(show, ITS_CAMERA) ? in<uint8_t *>(show, ITS_CAMERA) : show + OWN_CAMERA; };
    if (camera() != show + OWN_CAMERA) return 0;
    uint8_t *const grid = grid_there();
    Place least, most;
    ask(grid, HEIGHTS, &least.y, &most.y);
    least.x = in<float>(grid, LEFT), least.z = in<float>(grid, FRONT);
    most.x = kept((Exact)(int32_t)grid[ACROSS] * in<float>(grid, WIDE) + least.x);
    most.z = kept((Exact)(int32_t)grid[ALONG] * in<float>(grid, DEEP) + least.z);
    const Place from = in<Place>(camera(), PLACE);
    const auto off = [](float v, float low, float high) -> Exact { return v < low ? (Exact)v - low : v > high ? (Exact)v - high : 0; };
    const float x = kept(off(from.x, least.x, most.x)), y = kept(off(from.y, least.y, most.y));
    const Exact z = off(from.z, least.z, most.z);
    const Exact exact = root(squared<210>(x, y, z));
    const float away = kept(exact);
    if (exact >= ALL_FAR) return 1;
    return away > ALL_NEAR ? kept(((Exact)away - ALL_NEAR) * PART) : 0;
}
void quiet_ended(const Passing *self) {
    if (!self->quiet || self->quiet->doing != Seen::HEARD) return;
    of(STOPS, self->quiet);
    tell(ENDS, self->quiet, 1u);
}
bool is_busy() { return called<uint8_t>(0x4571b0); }
void tune_chosen(Passing *self) {
    if (self->tune && self->tune->doing != Seen::HEARD) of(0x436df0, self);
    if (self->tune || is_busy()) return;
    if (self->many > 1) {
        self->which = (self->which + 1) % self->many;
        Seen *const next = self->tunes[self->which];
        self->tune = next == self->tune ? self->tunes[self->many - 1] : next;
        self->is_next = 1;
    } else {
        tell(0x439c90, self, &self->sounds);
        self->is_next = 0;
    }
    if (self->tune) tell(STARTS, self->tune, 1u);
}
void sounds_go_on(Passing *self, float seconds) {
    enum : uint32_t { IS_LOADING = 0x6c, FRAMES = 0x664 };
    constexpr float HALF = 0.5f;
    const Timed timed(0x1106578);
    ((void(__stdcall *)(float))0xce5850)(seconds);
    called(0x47cdd0);
    ((void(__stdcall *)(float))0x476790)(seconds);
    called(0x476a30);
    switch (state()) {
    case 0: case 0xf: case 0x10: case 0x11: case 0x12:
        quiet_ended(self);
        if (self->tune) of(0x436df0, self);
        break;
    case 1: case 3: case 0xe:
        if (self->quiet) {
            if (!is_busy()) {
                if (self->quiet->doing != Seen::HEARD) of(STOPS, self->quiet), tell(STARTS, self->quiet, 1u);
                tell(AS_LOUD, self->quiet, HALF);
            } else if (self->quiet->doing == Seen::HEARD) tell(ENDS, self->quiet, 1u);
            const Step step(HALF, HALF);
            ask(called<uint8_t *>(0x5435a0) + 4, 0, &step);
        }
        if (self->tune) of(0x436df0, self);
        break;
    default:
        if (in<uint8_t>(states(), IS_LOADING)) break;
        quiet_ended(self);
        tune_chosen(self);
    }
    if (self->tune && self->tune->doing == Seen::HEARD) {
        const float away = far_from_park();
        const bool is_silent = ((uint8_t(__fastcall *)(uint8_t))0x98ae10)(0);
        tell(AS_LOUD, self->tune, kept((Exact)(is_silent ? 0 : away) * HALF));
    }
    in<uint16_t>(the(SCREEN), FRAMES)++;
}
void __thiscall time_passed(Passing *self, float seconds) {
    g_repeats_zzzzzzzzm++;
    enum : uint32_t { IS_MOVED = 0x13d321c, IS_SLOWED = 0x1103c78, FILMS = 0x13d0d84, TRACKS = 0x12f5798 };
    const Timed timed(0x11057d0);
    const bool is_dark = is_left_alone(self, seconds);
    if (self->is_moved) at(IS_MOVED) = 1;
    if (at<uint8_t>(IS_SLOWED)) seconds = kept((Exact)seconds * 0.200000003f);
    if (seconds > 0) tell(0x436eb0, self, kept((Exact)1 / seconds));
    {
        const Timed timed(0x1104a30);
        tell(0xbd2d70, the(FILMS), seconds);
        asked_for_done(self);
    }
    if (is_shown_only(self, seconds)) return;
    ends_as_asked();
    const float step = park_step(self, seconds, is_dark);
    ((void(__stdcall *)(float, float))0x475260)(seconds, step);
    if (!at(TRACKS)) made_new(0x58, 0x61e450, 0u, 0u, 0u);
    made_known(the(TRACKS));
    tell(0x61fd30, the(TRACKS), step);
    {
        const Timed timed(0x1103c88);
        tell(0x85a550, called<void *>(0x85bc70), seconds);
    }
    sounds_go_on(self, seconds);
}

// ---- 0x9447b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Water {
    uint8_t unknown00[0x20];
    void *picture;
    uint32_t its_least, its_most;
    uint8_t is_changed, unknown2d[3];
    float level;
    uint8_t unknown34[0x40];
    float how_much;
};
struct Waters {
    uint8_t unknown00[0x64];
    Water **all;
    int32_t many, unknown6c[2], gone, unknown78, first, past;
    uint8_t unknown84[0x24];
    void *mirror, *surface, *falls;
    int32_t largest;
    Water *largest_one;
};
static_assert(offsetof(Water, level) == 0x30 && offsetof(Water, how_much) == 0x74 && offsetof(Waters, gone) == 0x74 && offsetof(Waters, mirror) == 0xa8 && offsetof(Waters, largest_one) == 0xb8);
struct alignas(16) Viewed {
    uint8_t unknown000[0xe0];
    uint32_t view[16];
    float turn[3][4];
    uint32_t unknown150[4];
    Place place;
    uint32_t unknown16c;
    float cut_at[4];   // nothing under this plane is drawn
    float middle[2];
    uint32_t unknown188[3];
    float as_wide;
    uint32_t unknown198[2];
    float scale;
    uint8_t is_old, unknown1a5[2], is_cut;
    uint32_t unknown1a8[2];
    enum : uint32_t { ALL_OLD = 3 };
    Viewed(const void *of_which) { tell(0xcd7d00, this, of_which); }
    void operator=(const Viewed &that) { tell(0xcd6850, this, &that); }
};
static_assert(offsetof(Viewed, turn) == 0x120 && offsetof(Viewed, place) == 0x160 && offsetof(Viewed, middle) == 0x180 && offsetof(Viewed, as_wide) == 0x194 && offsetof(Viewed, scale) == 0x1a0 && offsetof(Viewed, is_cut) == 0x1a7 && sizeof(Viewed) == 0x1b0);
struct Area { int32_t left, top, wide, high; float nearest, farthest; };   // of the screen
enum Device : uint32_t { SHOWN_NOW = 0x34, CALLED = 0x44, CLEARS = 0x50, WITHIN = 0xc4 };
enum : uint32_t { VIEW_SEEN = 0x1400160, HAS_MANY = 0x10edb00, IS_ONE = 0x133a2c8, OF_CAMERA = 1 };
void camera_set(void *device, Viewed &camera) {
    alignas(16) uint32_t room[16];
    ask(device, 0xb8, (uint32_t)OF_CAMERA, tell<const void *>(0xcd78a0, &camera, room));
    if (camera.is_old & 1) of(0xcd75c0, &camera);
    placed_as(device, OF_VIEW, camera.view);
}
struct Within {   // of what is seen, from -1 to 1 across the screen
    float left = 1, top = 1, right = -1, bottom = -1;
    void kept_in() {
        const auto keep = [](float &its) { its = !(its > -1) ? -1 : its < 1 ? its : 1; };
        keep(left), keep(top), keep(right), keep(bottom);
    }
    bool is_any() const { return right > left && bottom > top; }
};
void no_box_set() {   // (once, though it is not used)
    enum : uint32_t { NO_BOX = 0x133a320, IS_SET = 0x133a348 };
    constexpr float MOST = 1000000;
    static const float ITS[10] = {MOST, MOST, MOST, -MOST, -MOST, -MOST, -MOST, MOST, MOST, MOST};
    if (at<uint8_t>(IS_SET) & 1) return;
    at(IS_SET) |= 1;
    memcpy(&at(NO_BOX), ITS, sizeof ITS);
}
// the part of the screen that has any water
bool area_found(Waters *self, const Viewed &camera, const void *falls, float wide, float high, Area *area) {
    enum : uint32_t { IS_CUT_OUT = 0x10f0c68 };
    *area = {0, 0, 0, 0, 0, 1};
    if (!at(IS_CUT_OUT) || !self->mirror || of<uint8_t>(0x958c50, self->mirror)) {
        area->wide = whole(wide), area->high = whole(high);
        return true;
    }
    Within sides;
    no_box_set();
    if (falls) tell(0x941c00, self, &camera, &sides.left, &sides.top, &sides.right, &sides.bottom);
    if (self->many != self->gone)
        for (Water **its = self->all + self->first; its < self->all + self->past; its++)
            if (const Water *const water = *its) tell(0x93df70, self, water->its_least, water->its_most, water->level, &camera, &sides.left, &sides.top, &sides.right, &sides.bottom);
    sides.kept_in();
    if (!sides.is_any()) return false;
    area->left = whole(((Exact)sides.left + 1) * wide * 0.5f);
    area->wide = whole(((Exact)sides.right - sides.left) * wide * 0.5f);
    area->top = whole(((Exact)sides.top + 1) * high * 0.5f);
    area->high = whole(((Exact)sides.bottom - sides.top) * high * 0.5f);
    return true;
}
struct Settings {   // what is drawn of the park in the water
    uint8_t unknown00[4], unknown04, shows[5], unknown0a, unknown0b, unknown0c, unknown0d[3];
    float nearest, least;
    float farthest;
    Settings() {
        enum : uint32_t { QUALITY = 0x12f018c };
        static const struct { uint32_t is_not, which; } ITS[] = {{0x10edb08, 0}, {0x10edb10, 3}, {0x10edb20, 4}, {0x10edb18, 1}, {0x10edd28, 2}};
        quality = at<uint8_t *>(QUALITY);
        tell(0x47de90, this, quality + 4);
        farthest = kept((Exact)farthest * 4.0f);
        for (const auto &its : ITS) shows[its.which] = !at(its.is_not);
        memset(unknown00, 0, sizeof unknown00);
        unknown0a = 0, unknown0b = 1, unknown0c = 1;
        nearest = 0, least = 0.5f;
    }
    uint8_t *quality;
};
static_assert(offsetof(Settings, nearest) == 0x10 && offsetof(Settings, farthest) == 0x18);
// the camera as if it were under the water and looked up, for no more than the area
Rect mirrored(Viewed &camera, float level, const Area &area, float wide, float high) {
    camera.place.y = kept((Exact)level + level - camera.place.y);
    struct { float x, y, z, unused; } sides[3];
    const auto flipped = [](float v) { return kept(-(Exact)v); };
    for (uint32_t i = 0; i < 3; i++) {
        const float *const its = camera.turn[i];
        if (i == 1) sides[i] = {flipped(its[0]), its[1], flipped(its[2]), 3.40282347e+38f};
        else sides[i] = {its[0], flipped(its[1]), its[2], 3.40282347e+38f};
    }
    tell(0xbedac0, &sides[0], &sides[2], &sides[1]);
    for (uint32_t i = 0; i < 3; i++) memcpy(camera.turn[i], &sides[i], sizeof(Place));
    camera.unknown150[0] = 0;
    const float part_x = kept((Exact)1 / wide), part_y = kept((Exact)1 / high);
    const Exact left = (Exact)area.left * part_x * 2 - 1, top = (Exact)area.top * part_y * 2 - 1;
    const Exact right = (Exact)area.wide * part_x * 2 + left;
    const float bottom = kept((Exact)area.high * part_y * 2 + top);
    const Exact across_all = right - left;
    camera.scale = kept(2.0f / across_all);
    const float down_all = kept((Exact)bottom - top);
    camera.as_wide = kept((Exact)camera.as_wide * across_all / down_all);
    camera.middle[0] = kept((right + left) / (left - right)), camera.middle[1] = kept(((Exact)bottom + top) / down_all);
    camera.is_cut = 1;
    camera.cut_at[0] = 0, camera.cut_at[1] = 1, camera.cut_at[2] = 0, camera.cut_at[3] = kept(-(Exact)level);
    camera.is_old |= Viewed::ALL_OLD;
    camera_set(the(SCREEN), camera);
    constexpr float EDGE = 0.0500000007f;
    const Exact from_x = (Exact)area.left * part_x, from_y = (Exact)area.top * part_y;
    const float to_x = kept((Exact)(area.wide + area.left) * part_x), to_y = kept((Exact)(area.high + area.top) * part_y);
    const float edge_x = kept((to_x - from_x) * EDGE), edge_y = kept((to_y - from_y) * EDGE);
    return {kept(edge_x + from_x), kept(edge_y + from_y), kept((Exact)to_x - edge_x), kept((Exact)to_y - edge_y)};
}
void picture_called(void *device, void *picture) {
    ask(device, CALLED, picture);
    tell(0xcd63a0, &at(0x133a284), picture, 0u);
}
void surface_shown(const Waters *self, Water *const *its, const Viewed &camera, const Area &area, void *falls) {
    enum : uint32_t { BEGINS = 0x9122a0, ENDS = 0x912340, WHOLE = 0x90c7d0, EDGES = 0x90cae0, TEXTURES = 0x133b4cc };
    void *const device = the(SCREEN);
    of(0x912150, self->surface);
    ask(device, WITHIN, &area);
    ask(device, SHOWN_NOW);
    if (falls) picture_called(device, falls);
    Water *const water = *its;
    if (water->is_changed) of(0x90dea0, water);
    if (void *const picture = water->picture) picture_called(device, picture);
    const float time = kept(of<Exact>(0x911be0, self->surface));
    const auto shown = [&](uint32_t pass, uint32_t what) {
        tell(pass, self->surface, what == WHOLE ? 0u : 1u);
        tell(what, *its, &camera, time, 1u);
    };
    shown(BEGINS, WHOLE), shown(ENDS, WHOLE), shown(BEGINS, EDGES), shown(ENDS, EDGES);
    tell(0x9640f0, the(TEXTURES), 0u);
    ask(device, CLEARS);
    of(0x910380, self->surface);
}
// (one picture does for all that are as high, and only the largest has one of its own when there is not to be more than one)
bool is_mirrored(const Waters *self, const Water *water, int32_t which, bool is_one) {
    if (!is_one && self->mirror && self->many != self->gone) {
        int32_t i = 0;
        for (Water *const *its = self->all + self->first, *const *const past = self->all + self->past; its < past; its++) {
            if (!*its) continue;
            if (i == which) break;
            if ((*its)->level == water->level) return false;
            i++;
        }
    }
    return (which == self->largest || !is_one) && self->mirror;
}
void __fastcall waters_shown(Waters *self) {
    g_repeats_zzzzzzzzm++;
    enum : uint32_t { WIDE = 0x14, HIGH = 0x18 };
    void *const falls = self->falls ? of<void *>(0x95dc50, self->falls) : nullptr;
    self->largest_one = nullptr;
    if ((self->many == self->gone && !falls) || (!self->mirror && !self->surface)) return;
    at(IS_ONE) = !at(HAS_MANY);
    self->largest = 0;
    if (self->many != self->gone) {
        float most = -1;
        int32_t i = 0;
        for (Water **its = self->all + self->first; its < self->all + self->past; its++) {
            if (!*its) continue;
            if ((*its)->how_much > most) most = (*its)->how_much, self->largest = i, self->largest_one = *its;
            i++;
        }
    }
    void *const sized = self->mirror ? self->mirror : self->surface;
    const float wide = in<float>(sized, WIDE), high = in<float>(sized, HIGH);
    void *const device = the(SCREEN);
    const Viewed before(&at(VIEW_SEEN));
    Viewed camera(&before);
    const Settings settings;
    Area area;
    if (!area_found(self, camera, falls, wide, high, &area) || area.wide <= 0 || area.high <= 0 || self->many == self->gone) return;
    int32_t which = 0;
    for (Water **its = self->all + self->first; its < self->all + self->past; its++) {
        if (!*its) continue;
        const float level = (*its)->level;
        const Rect part = mirrored(camera, level, area, wide, high);
        const bool is_one = !at(HAS_MANY) || at(IS_ONE);
        if (is_mirrored(self, *its, which, is_one)) {
            tell(0x958c90, self->mirror, &before, level, &part, is_one ? 0 : which);
            ask(device, WITHIN, &area);
            ask(device, SHOWN_NOW);
            tell(0x480f80, settings.quality, &camera, &settings);
            ask(device, CLEARS);
            of(0x958940, self->mirror);
        }
        camera.place = before.place;
        for (uint32_t i = 0; i < 3; i++) memcpy(camera.turn[i], before.turn[i], sizeof(Place));
        camera.unknown150[0] = before.unknown150[0];
        camera.as_wide = kept(-(Exact)camera.as_wide);
        camera.is_cut = 0;
        camera.is_old |= Viewed::ALL_OLD;
        placed_as(device, OF_WORLD, &at(0x10f2fa0));
        camera_set(device, camera);
        if (self->surface) surface_shown(self, its, camera, area, which ? nullptr : falls);
        ((void(__thiscall *)(void *, const void *))0xcd6850)(&at(VIEW_SEEN), &before);
        camera = before;
        which++;
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x43d940[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x0f, 0x8e, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZM::TimePassed", 0x43d940, first_0x43d940, (&time_passed), &g_repeats_zzzzzzzzm);
static const uint8_t first_0x9447b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf6, 0xac, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZM::WatersShown", 0x9447b0, first_0x9447b0, (&waters_shown), &g_repeats_zzzzzzzzm);
