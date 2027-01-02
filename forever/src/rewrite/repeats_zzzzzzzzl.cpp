// All that is shown in a frame, one thing after another, and the way from goal to goal marked on the land
// (tested by tools/equiv/tests/repeats_zzzzzzzzl.inc).
#include "ways_there.h"
#include "drawn_alike.h"

namespace {

volatile long g_repeats_zzzzzzzzl;

// ---- 0x43caa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum The : uint32_t {
    DAY = 0x1103b6c, NOTES = 0x1106d8c, QUALITY = 0x12f018c, CLOUDS = 0x1341838, GUESTS = 0x1306cd0, FAIR = 0x13422c0, WATERS = 0x133a270, WEATHER = 0x1341930, TREES = 0x1313c60, MARKS = 0x1103c1c, ITS_PAGE = 0x12f83f0,
    FONT = 0x10ec710, DETAIL = 0x1103c80, DETAILS = 0x10ec714, TIMER = 0x13d316c, GUESTS_SHOWN = 0x13070f8, MANY_MESHES = 0x13d3210, MANY_CORNERS = 0x13d3214, TEXTURES_SET = 0x13d3190,
    IS_TIMED = 0x1103c5c, NUMBERS_SHOWN = 0x1103c60, MORE_SHOWN = 0x1103c61, RATE_SHOWN = 0x1103c64, FLAGS = 0x1103c7c, IS_PLAIN = 0x10ec70c, HAS_MARKS = 0x10ec70d,
};
enum State : uint32_t { NOTHING = 0, TITLE = 1, LOADS = 3, PLAYED = 4, EDITED = 6, BUILT = 7, LOOKED_AT = 9, FLOWN = 0xa, FILMED = 0xf, LEFT_ALONE = 0x13 };
enum Device : uint32_t { ENDS_SCENE = 0x30, SHOWN_NOW = 0x34, BEGINS = 0x2c, CLEARS = 0x50, IS_DONE = 0x54, LOOKS = 0x58, AS_LARGE = 0x6c, FILTERS = 0xa4, TEXTURE = 0xac, SIZE = 0xc0 };
struct Frame {
    uint8_t unknown000[0x24];
    uint32_t seconds;
    uint8_t unknown028[0x28];
    void *device;
    uint8_t unknown054[0xc];
    uint32_t look;
    void *loading;
    uint8_t unknown068[0x60];
    void *nothing_shown;
    uint8_t unknown0cc[0xe4];
    void *film, *unknown1b4, *still;
    uint8_t unknown1bc[0x10];
    void *behind;
    float rates[65];
    int32_t slowest, fastest;
    uint32_t unknown2dc[2];
    void *shot;
    uint8_t unknown2e8[0x48];
    uint32_t noted;
};
static_assert(offsetof(Frame, device) == 0x50 && offsetof(Frame, look) == 0x60 && offsetof(Frame, nothing_shown) == 0xc8 && offsetof(Frame, film) == 0x1b0 && offsetof(Frame, still) == 0x1b8 && offsetof(Frame, behind) == 0x1cc && offsetof(Frame, slowest) == 0x2d4 && offsetof(Frame, shot) == 0x2e4 && offsetof(Frame, noted) == 0x330);
void *the(uint32_t which) { return at<void *>(which); }
uint32_t state() { return in(called<void *>(0x440fd0), 0x70); }
void *style() { return called<void *>(0x425920); }
template <class... A> void *kept_known(uint32_t which, uint32_t size, uint32_t maker, A... a) {   // (the maker keeps it)
    if (!at(which)) {
        made_new(size, maker, a...);
        made_known(the(which));
    }
    return the(which);
}
void *notes_there() {
    if (!at(NOTES)) {
        uint32_t *const room = (uint32_t *)memory(0x10);
        if (room) memset(room, 0, 0x10);
        at<void *>(NOTES) = room;
    }
    return the(NOTES);
}
void *guests_there() {
    if (!at(GUESTS)) made_new(0xe4, 0x7b6180, 0u);
    return the(GUESTS);
}
void *waters_there() { return kept_known(WATERS, 0x178, 0x947720, 0u, 0u, 0u); }
void *weather_there() { return at(WEATHER) ? the(WEATHER) : called<void *>(0x9ead70); }
void light_set(const Frame *self) {
    struct Light { uint32_t unknown00[2], around[4], ahead[4], sun[4], unknown38[6]; Bits from; };
    enum : uint32_t { SUN = 0x130, AROUND = 0x140, AHEAD = 0x150, MIST = 0x188 };
    static_assert(offsetof(Light, from) == 0x50);
    Light *const light = tell<Light *>(0x454b20, notes_there(), self->noted);
    Bits room;
    light->from = *tell<const Bits *>(0x4261f0, the(DAY), &room);
    memcpy(light->sun, &in(the(DAY), SUN), sizeof light->sun);
    memcpy(light->around, &in(the(DAY), AROUND), sizeof light->around);
    memcpy(light->ahead, &in(the(DAY), AHEAD), sizeof light->ahead);
    tell(0x436b40, tell<void *>(0x9fc8f0, style(), at(FONT)), light);
    const uint32_t mist = in(the(DAY), MIST);
    tell(0x9fc960, style(), at(FONT), mist);
    tell(0x9fc980, style(), at(FONT));
}
void sky_shown(const Frame *self) {
    of(0x425d40, the(DAY)), of(0x47e0d0, the(QUALITY)), of(0x9df140, the(CLOUDS));
    {
        const Timed timed(0x1105b40);
        of(0x8ee760, called<void *>(0x8ea330));
    }
    of(0x454ee0, notes_there());
    of(0x9fe290, style());
    called(0xcc2360), called(0x882660);
    of(0x704160, called<void *>(0x7048e0));
    at(GUESTS_SHOWN) = 0;
    const uint32_t seconds = self->seconds;
    tell(0x7b28e0, guests_there(), seconds);
    tell(0xa0bd80, the(FAIR), self->seconds);
}
void seen_from_here(void *device) {   // as large as the device is
    enum : uint32_t { VIEW = 0xe0, IS_OLD = 0x1a4, IS_LATE = 0x1a6 };
    int32_t size[4];
    ask(device, SIZE, size);
    ask(device, AS_LARGE, (float)size[2], (float)size[3]);
    alignas(16) uint8_t camera[0x1c0];
    tell(0xcd7d00, camera, camera_now());
    camera[IS_OLD] |= 3, camera[IS_LATE] = 0;
    of(0xcd75c0, camera);
    placed_as(device, OF_VIEW, camera + VIEW);
}
void picture_shown(const Frame *self, void *picture) {
    enum : uint32_t { ITS_TEXTURE = 0x20, PLACE = 0x24, WHERE = 0x10, EMPTY = 0x13d0e34 };
    seen_from_here(self->device);
    ask(self->device, TEXTURE, in(picture, ITS_TEXTURE), at(EMPTY));
    memcpy(&in(self->behind, WHERE), &in(picture, PLACE), sizeof(Rect));
    of(0x6a3c00, self->behind);
}
void world_shown(Frame *self) {
    enum : uint32_t { SHOWN = 0x1c, VIEW_SEEN = 0x1400160, IS_WATCHED = 1 };
    enum Quality : uint32_t { SHADOWS = 4, TREES_MOVE = 5, IS_DETAILED = 6, HAS_LIGHTS = 7, IS_FULL = 9 };
    of(0x9fcaf0, style());
    tell(0xcd6850, &at(VIEW_SEEN), camera_now());
    {
        const Timed timed(0x1104358);
        of(0x436d50, self);
        of(0x9447b0, waters_there());
        of(0x4988c0, at<void *>(0x12f46a4));
        of(0x812650, called<void *>(0x436030));
        of(0x436c00, self);
    }
    of(0x426130, the(DAY));
    {
        const Timed timed(0x11068e0);
        const auto set = [](uint32_t which, uint32_t bit) { in<uint8_t>(the(QUALITY), which) = at<uint32_t[]>(DETAILS)[at(DETAIL)] >> bit & 1; };
        set(SHADOWS, 1), set(TREES_MOVE, 3), set(IS_DETAILED, 2), set(HAS_LIGHTS, 4);
        in<uint8_t>(the(QUALITY), IS_FULL) = !at<uint8_t>(IS_PLAIN);
        of(0x480e40, the(QUALITY));
    }
    of(0x53c550, called<void *>(0x5435a0));
    of(0x4824b0, called<void *>(0x481560));
    {
        const Timed timed(0x1105100);
        called(0x5f78e0), called(0x435850), called(0x49ed40);
    }
    if (at(FLAGS) & IS_WATCHED) of(0x7523e0, at<void *>(0x13064e8));
    of(0x429fc0, &at(0x1103ba8));
    of(0xa62ea0, at(SHOWS) ? the(SHOWS) : called<void *>(0xa63450));
    const Timed timed(0x1106210);
    ask(weather_there(), SHOWN);
}
void marks_shown(const Frame *self) {
    enum : uint32_t { IS_EDITED = 0x12f503c };
    if (!at<uint8_t>(HAS_MARKS) || self->still || self->film || at(IS_EDITED)) return;
    if (of<uint8_t>(0x8bc480, grid_there())) return;
    of(0x44c5f0, at<void *>(0x1106cf8));
    if (!at(MARKS)) {
        void *const made = made_new(0x58, 0x430010, 0u, 0u, 0u);
        at<void *>(MARKS) = made;
        made_known(made);
    }
    of(0x433dd0, the(MARKS));
}
template <class... A> void line(uint32_t row, uint32_t column, uint32_t form, A... a) { ((void(__cdecl *)(uint32_t, uint32_t, uint32_t, ...))0x496c60)(row, column, form, a...); }
void numbers_shown(const Frame *self) {
    enum : uint32_t { ALL = 0x20, GONE = 0x2c, IS_MOVED = 0x3c, STATE_NOW = 0x70, STATE_NEXT = 0x78, HOW = 0x13fe0f4, COLUMN = 0x28, ON = 0xf288e8, OFF = 0xf28914 };
    line(1, COLUMN, 0xf2892c, [](void *guests) { return in(guests, ALL) - in(guests, GONE); }(guests_there()));
    line(2, COLUMN, 0xf28918, at(GUESTS_SHOWN));
    static const uint32_t HOWS[] = {OFF, 0xf2890c, 0xf28904};
    const uint32_t how = at(HOW);
    line(3, COLUMN, 0xf288ec, how < 3 ? HOWS[how] : 0xf288fc);
    line(4, COLUMN, 0xf288cc, in(guests_there(), IS_MOVED) ? ON : OFF);
    const auto name_of = [](uint32_t which) { return of(0x440010, in<void *>(called<void *>(0x440fd0), which)); };
    line(5, COLUMN, 0xf288b8, name_of(STATE_NOW));
    line(6, COLUMN, 0xf288a4, name_of(STATE_NEXT));
    line(8, COLUMN, 0xf28880, (double)self->rates[self->slowest], (double)self->rates[self->fastest]);
    line(9, COLUMN, 0xf28870, at(MANY_CORNERS));
    line(10, COLUMN, 0xf28860, at(MANY_MESHES));
}
bool is_any(uint32_t what) { return state() == what; }
template <class... A> bool is_any(uint32_t what, A... others) { return is_any(what) || is_any(others...); }   // (asked for each again)
void over_it_shown(Frame *self) {   // drawn over the world, and what is for those who made the game
    enum : uint32_t { IS_ROUGH = 1, LENS = 0x12f4618, HAS_LENS = 0xc, WINDOWS = 0xf4, BLINKS = 0x12f8438, MESSAGE = 0x12f4654, CLOCK = 0x13d2ebc, RATE = 0x24, EACH = 0x28, GATE = 0x154 };
    const Timed timed(0x11046c0);
    marks_shown(self);
    const auto device = [self] { return self->device; };
    ask(device(), CLEARS);
    if (in(the(LENS), HAS_LENS)) ask(device(), LOOKS, self->look);
    if (at<uint8_t>(BLINKS)) called(0x685530);
    ask(device(), FILTERS, 5u, at<uint32_t[]>(DETAILS)[at(DETAIL)] & IS_ROUGH ? 2u : 3u);
    if (at<uint8_t>(HAS_MARKS)) ask(the(ITS_PAGE), WINDOWS);
    ask(device(), FILTERS, 5u, 3u);
    if (state() == LEFT_ALONE) of(0x43a7e0, self);
    ask(device(), SHOWN_NOW);
    if (at(MESSAGE)) of(0x48d9b0, the(MESSAGE));
    at(TIMER) = 0;
    if (at(RATE_SHOWN)) line(1, 1, 0xf28940, (double)in<float>(the(CLOCK), RATE), (double)((Exact)in<float>(the(CLOCK), EACH) * 1000.0f));
    if (at<uint8_t>(MORE_SHOWN)) of(0xcd65a0, called<void *>(0x496ba0)), called(0xcd6560);
    if (is_any(EDITED, PLAYED, BUILT, LOOKED_AT, FLOWN, LEFT_ALONE)) {
        of(0x9e88b0, weather_there());
        of(0x4cd2b0, at<void *>(0x12f4e4c));
        of(0x7b5260, guests_there());
        of(0x8417e0, called<void *>(0x841750));
        of(0x427950, the(DAY));
        of(0x8dca40, kept_known(TREES, 0x88, 0x8dd190, 0u, 0u, 0u));
        of(0x6c85f0, at<void *>(0x1305e20));
        of(0x8fd240, in<void *>(waters_there(), GATE));
        called(0x47c840);
        of(0xb91490, at<void *>(0x13d01e8));
    }
    if (at<uint8_t>(NUMBERS_SHOWN)) numbers_shown(self);
}
void shot_ended(Frame *self) {
    ask(self->shot, 0, 1u);
    self->shot = nullptr;
}
void pictures_taken(Frame *self) {
    enum : uint32_t { IS_ASKED = 0x6680, IS_FILMED = 0x65dc, GOES_ON = 4 };
    if (in(the(ITS_PAGE), IS_ASKED)) {
        if (self->shot) shot_ended(self);
        else of(0x437960, self);
    }
    if (self->shot) {
        if (in<uint8_t>(self->shot, GOES_ON)) of(0x468850, self->shot);
        else shot_ended(self);
    } else if (in(the(ITS_PAGE), IS_FILMED)) tell(0x626b90, the(ITS_PAGE), 0u);
}
void __fastcall frame_shown(Frame *self) {
    g_repeats_zzzzzzzzl++;
    enum : uint32_t { SHOWS_NOTHING = 4, TEXTURES = 0x80, IS_WAITING = 0x12 };
    const Timed timed(0x1104d98);
    of(0x512550, called<void *>(0x512410));
    of(0x473f30, called<void *>(0x471d10));
    at(MANY_CORNERS) = 0, at(MANY_MESHES) = 0;
    memset(&at(TEXTURES_SET), 0, TEXTURES);
    if (state() != NOTHING) {
        light_set(self);
        ask(self->device, BEGINS);
        switch (state()) {
        case TITLE: case 2: case PLAYED: case EDITED: case BUILT: case LOOKED_AT: case FLOWN: case 0xd: case LEFT_ALONE: sky_shown(self);
        }
    } else ask(self->device, BEGINS);
    of(0x436c00, self);
    const uint32_t timer = at(TIMER);
    if (state() == NOTHING) ask(self->nothing_shown, SHOWS_NOTHING);
    else {
        if (self->still) picture_shown(self, self->still);
        else if (self->film) picture_shown(self, self->film);
        else if (is_any(TITLE, LOADS, FILMED)) {
            seen_from_here(self->device);
            in<uint8_t>(the(QUALITY), IS_WAITING) = 0;
            of(0x43aeb0, self->loading);
        } else world_shown(self);
        over_it_shown(self);
        called(0x5106f0);
    }
    if (at(IS_TIMED)) ((void(__fastcall *)(uint32_t))0x470160)(2);
    called(0x496b30);
    ask(self->device, FILTERS, 9u, 0xfu);
    ask(self->device, CLEARS);
    pictures_taken(self);
    ask(self->device, ENDS_SCENE);
    ask(self->device, IS_DONE);
    at(TIMER) = timer;
}

// ---- 0x6fe280 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Goal {
    uint32_t unknown0;
    struct { uint32_t unknown0[3]; void *it; } *what;
    uint32_t unknown8[3];
    enum Kind : uint32_t { ON_PATH = 1, AT_GATE = 2, AT_STALL = 5, AT_OTHER_STALL = 6, AT_SCENERY = 7, AT_STAFF = 8, AT_RIDE = 9 } kind;
    void *it() const { return what->it; }
};
static_assert(offsetof(Goal, kind) == 0x14);
struct Stop {
    const Stop *next, *before;
    const Goal *goal;
    const Stop *following() const { return next->next ? next : nullptr; }
};
struct Route {
    uint8_t unknown00[0x40];
    int32_t many;
    uint32_t unknown44;
    void *who;
    const Stop *first;
    uint8_t unknown50[0x14];
    void *lines, *signs;
};
static_assert(offsetof(Route, many) == 0x40 && offsetof(Route, first) == 0x4c && offsetof(Route, lines) == 0x64);
enum : uint32_t { ITS_PATH = 0x436660, ITS_GATE = 0x6fc810, ITS_STALL = 0x6f0c40, ITS_COUNTER = 0x7089e0, ITS_SCENERY = 0x41b040, ITS_RIDE = 0x4bd9d0, ITS_PIECE = 0x5316a0, PIECE_NEAR = 0x4bf1f0, STOOD_AT = 0x726930 };
const Place *stood_at(void *square, Place *room) { return tell<const Place *>(STOOD_AT, square, room); }
Place middle_of(void *design) { return in<Place>(design, 0x120); }
void sign_put(const Route *self, const Goal *goal, const Place &at_now, uint32_t colour) {
    enum : uint32_t { BODY = 0x40 };
    const auto put = [&](const Place *where) { tell(0x49ed70, self->signs, where, colour); };
    Place room;
    switch (goal->kind) {
    case Goal::AT_RIDE: {
        Matrix pose = UNMOVED;
        tell(0xbae8e0, of<void *>(ITS_RIDE, goal->it()), 0u, &pose);
        room = pose.place();
        return put(&room);
    }
    case Goal::ON_PATH: {
        uint8_t *const path = of<uint8_t *>(ITS_PATH, goal->it());
        const int32_t which = tell<int32_t>(PIECE_NEAR, path, &at_now, 0u);
        if (which >= 0 && tell<void *>(ITS_PIECE, path, which)) room = middle_of(design_of(tell<uint8_t *>(ITS_PIECE, path, which)));
        else tell(0x843c30, path + BODY, &room);
        return put(&room);
    }
    case Goal::AT_STAFF: return put(tell<const Place *>(0x4bb540, of<uint8_t *>(0x49ac80, goal->it()) + BODY, &room));
    case Goal::AT_GATE: return put(stood_at(of<void *>(ITS_GATE, goal->it()), &room));
    case Goal::AT_STALL:
    case Goal::AT_OTHER_STALL: return put(stood_at(of<void *>(ITS_COUNTER, of<void *>(ITS_STALL, goal->it())), &room));
    case Goal::AT_SCENERY:
        room = middle_of(of<void *>(ITS_SCENERY, goal->it()));
        return put(&room);
    }
}
void *square_by(const Goal *goal, const Place &at_now, bool is_left) {   // of a path, where one leaves it or gets to it
    enum : uint32_t { DOOR = 0x68 };
    switch (goal->kind) {
    case Goal::AT_RIDE: return ask<void *>(of<void *>(ITS_RIDE, goal->it()), DOOR, (uint32_t)is_left);
    case Goal::ON_PATH: {
        void *const path = of<void *>(ITS_PATH, goal->it());
        const int32_t which = tell<int32_t>(PIECE_NEAR, path, &at_now, 0u);
        return tell<void *>(is_left ? 0x531ba0 : 0x531a80, path, which);
    }
    case Goal::AT_STAFF: return ask<void *>(of<void *>(0x483f00, goal->it()), DOOR, 0u);
    case Goal::AT_GATE: return of<void *>(ITS_GATE, goal->it());
    case Goal::AT_STALL:
    case Goal::AT_OTHER_STALL: return of<void *>(ITS_COUNTER, of<void *>(ITS_STALL, goal->it()));
    case Goal::AT_SCENERY: return of<void *>(0x827f40, of<void *>(ITS_SCENERY, goal->it()));
    }
    return nullptr;
}
void *ways_kept() {
    enum : uint32_t { WAYS = 0x1309e20 };
    if (!at(WAYS)) {
        void *const room = memory(0x10);
        void *const made = room ? of<void *>(0x7e6ea0, room) : nullptr;
        at<void *>(WAYS) = made;
    }
    return the(WAYS);
}
Ends between(const void *from, const void *to) { return {{from}, to, 0, 0, 0xff, 0, 0xffff, 0, {}}; }
struct Rides {   // those to be taken on the way
    enum : uint32_t { EACH = 0x1c, ENDED = 0x6fd630 };
    uint8_t *all = nullptr;
    int32_t many = 0;
    Rides() {}
    Rides(const Rides &) = delete;
    ~Rides() {
        if (!all) return;
        uint32_t *const room = (uint32_t *)all - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, EACH, *room, ENDED);
        ((void(__cdecl *)(void *))0xbce010)(room);
        all = nullptr;
    }
    void *starts(int32_t i) const { return of<void *>(0x7e5280, all + i * EACH); }
    void *ends(int32_t i) const { return of<void *>(0x7e52d0, all + i * EACH); }
};
void way_shown(const Route *self, const void *from, const void *to, bool is_late, bool is_late_after) {
    constexpr float ON_FOOT = 1, OFF_PATH = 0.5f;
    enum : uint32_t { MOST = 100000000 };
    Way way;
    const auto is_walked = [&way](const void *from, const void *to) {
        const Ends ends = between(from, to);
        return tell<uint8_t>(0x7e8ca0, ways_kept(), &ends, &way, 0u, ON_FOOT, OFF_PATH) != 0;
    };
    const auto shown = [&](bool is_first, bool is_second) { tell(0x4355e0, self->lines, &way, (uint32_t)is_first, (uint32_t)is_second); };
    if (is_walked(from, to)) return shown(is_late, is_late_after);
    Rides rides;
    const Ends ends = between(from, to);
    if (!tell<uint8_t>(0x7e8e40, ways_kept(), &ends, &rides, 0u, (uint32_t)MOST, ON_FOOT, OFF_PATH, 0u) || rides.many <= 0) return;
    if (void *const there = rides.starts(0))
        if (is_walked(from, there)) shown(is_late, is_late);
    for (int32_t i = 0; i < rides.many - 1; i++) {
        void *const off = rides.ends(i), *const on = rides.starts(i + 1);
        if (off && on && is_walked(off, on)) shown(is_late, is_late);
    }
    if (void *const off = rides.ends(rides.many - 1))
        if (is_walked(off, to)) shown(is_late, is_late_after);
}
void __thiscall route_shown(Route *self, int32_t chosen) {
    g_repeats_zzzzzzzzl++;
    enum : uint32_t { START = 0x13d29c0, COLOUR = 0x10ef604, CHOSEN_COLOUR = 0x10ef608 };
    if (void *const old = self->lines) {
        of(0x435790, old);
        ((void(__cdecl *)(void *))0xbce000)(old);
    }
    if (self->signs) ask(self->signs, 0, 1u);
    void *const room_for_lines = memory(0x18);
    self->lines = room_for_lines ? of<void *>(0x435140, room_for_lines) : nullptr;
    self->signs = made_new(0x38, 0x49e530, 0u);
    of(0x6fdf10, self);
    const Stop *stop = self->first;
    if (!stop->next) return;
    Place now = at<Place>(START), room;
    void *gate = of<void *>(0x6f2740, self->who);
    if (!gate) gate = called<void *>(0x786ed0);
    if (gate) now = *stood_at(of<void *>(0x786a40, gate), &room);
    for (int32_t i = 0; stop; i++, stop = stop->following()) {
        sign_put(self, stop->goal, now, at(i == chosen ? CHOSEN_COLOUR : COLOUR));
        const Stop *const next = stop->following();
        if (!next) continue;
        void *const from = square_by(stop->goal, now, true);
        if (from) now = *stood_at(from, &room);
        void *const to = square_by(next->goal, now, false);
        if (from && to) way_shown(self, from, to, i > self->many - 1, i >= self->many - 1);
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x43caa0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x8c, 0x8d, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZL::FrameShown", 0x43caa0, first_0x43caa0, (&frame_shown), &g_repeats_zzzzzzzzl);
static const uint8_t first_0x6fe280[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x88, 0x8a, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZL::RouteShown", 0x6fe280, first_0x6fe280, (&route_shown), &g_repeats_zzzzzzzzl);
