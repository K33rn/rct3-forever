// Many kinds once more: how far along lines, animals ridden, sprays, a ride's piece at a distance, cars that wait and brake, effects chosen from a list, bars with their labels, the edges of a path, corners of water,
// animals that seek and end, how large a shape is, a camera's own things, deals, a crowd's grid, nozzles, animals carried, rings of sparks, gulls, what flies, land raised (tested by tools/equiv/tests/repeats_zzzzzzc.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzzc;

template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
struct Place { float x, y, z; };
struct Bits { uint32_t x, y, z; };   // (a place as it is, not reckoned with)
struct Rect { float left, top, right, bottom; };
enum : uint32_t { NO_NUMBER = 0x7f7fffff, ONE = 0x3f800000, PARTICLES = 0x133a380, PEOPLE = 0x1306cd0, MAP = 0x130625c, STALL_PART = 0x130b454, PLACE = 0x120 };

struct Turn {   // which way something looks, and how often it was turned since its rows were last made square to each other
    uint32_t rows[3][4];
    int32_t times;
};
void made_square(Turn &its) { tell(0xbedac0, &its, its.rows[2], its.rows[1]); }
enum About : uint32_t { OWN_ACROSS = 0xbedd30, OWN_UPRIGHT = 0xbeddc0, WORLDS_UPRIGHT = 0xbedf70 };
void turned_about(Turn &its, About axis, float by) {
    tell(axis, &its, by);
    if (++its.times <= 100) return;
    made_square(its);
    its.times = 0;
}
Turn turn_of(const uint32_t *placed) {   // from the first three rows of where something is
    Turn its;
    for (uint32_t r = 0; r < 3; r++) {
        for (uint32_t c = 0; c < 3; c++) its.rows[r][c] = placed[r * 4 + c];
        its.rows[r][3] = NO_NUMBER;
    }
    made_square(its);
    return its;
}
const Turn UNTURNED = {{{ONE, 0, 0, NO_NUMBER}, {0, ONE, 0, NO_NUMBER}, {0, 0, ONE, NO_NUMBER}}, 0};

void refers_to(void *self, uint32_t offset, void *object) {   // from here on
    uint8_t *const reference = (uint8_t *)self + offset;
    forget(reference);
    refer(reference, of<uint8_t *>(0x805700, object));
}
struct Referring {   // to an object, for a while
    uint32_t words[7];
    Referring(uint32_t maker, void *object) { tell(maker, words, object); }
    Referring(const Referring &) = delete;
    ~Referring() { of(0x40f730, words); }
};
void *people() {   // (they keep themselves)
    if (!at(PEOPLE)) made_new(0xe4, 0x7b6180, 0u);
    return at<void *>(PEOPLE);
}
float chance_between(float least, float most) { return kept(((Exact(__stdcall *)(float, float))0x475230)(least, most)); }
uint8_t *stall_of(void *thing) { return of<uint8_t *>(0x833850, thing); }

// ---- 0xae1b40 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall lines_reach(uint8_t *self, float along, Place *to) {   // how far from the start one is, that far along lines one after the other
    g_repeats_zzzzzzc++;
    enum : uint32_t { LINES = 0x40, LINES_MANY = 0x44, SIZE = 0x1c, LINE_KIND = 0x13ce570, POINTS = 0x40, POINTS_MANY = 0x50, LONG = 0x54 };
    struct Point { float x, y; };
    float gone = 0;
    Point sum = {0, 0};
    bool is_on = false;
    const auto moved = [&sum](const Point &from, const Point &end) { sum = {kept((Exact)end.x - from.x + sum.x), kept((Exact)end.y - from.y + sum.y)}; };
    for (int32_t i = 0; i < in<int32_t>(self, LINES_MANY); i++) {
        uint8_t *const line = other<LINE_KIND>(in<uint8_t *>(self, LINES), i * SIZE);
        if (!line) continue;
        gone = kept((Exact)gone + in<float>(line, LONG));
        const uint32_t many = in(line, POINTS_MANY);
        const Point *const points = in<const Point *>(line, POINTS);
        const Point none = {0, 0}, first = many ? points[0] : none;
        if (gone > along) {
            Point end;
            is_on = tell<uint8_t>(0xae09f0, line, kept(along - ((Exact)gone - in<float>(line, LONG))), &end) != 0;
            moved(first, end);
            break;
        }
        moved(first, many ? points[many - 1] : none);
    }
    *(Point *)to = sum;
    return is_on;
}

// what an animal is that is ridden, and where it is on its ride
enum Ridden : uint32_t { ITS_TRAIN = 0x40, ITS_ANIMAL = 0x5c, RIDDEN = 0x12f5300, TRAINS_RIDE = 0x360, ITS_LINE = 0xdc, ANIMAL_PLACED = 0x70 };
const float *seat_of(void *self, float *room) { return tell<const float *>(0x4c5e10, self, room); }
float *ridden_placed(void *self) { return &in<float>(other<RIDDEN>(self, ITS_ANIMAL), ANIMAL_PLACED); }
uint8_t *rides_line(void *self) { return of<uint8_t *>(0x59b030, other<RIDE>(other<TRAIN>(self, ITS_TRAIN), TRAINS_RIDE)); }

// ---- 0x4c7b40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ridden_begins(uint8_t *self) {   // put where its seat is, along the way that it goes
    g_repeats_zzzzzzc++;
    enum : uint32_t { HOW = 0xc4, FROM = 0x78, TO = 0x88, SLANT = 0x8c, WAY = 0x58, WAYS = 0x110, WAY_SIZE = 0x30 };
    {
        const float *const m = ridden_placed(self);
        float room[4];
        const float *const v = seat_of(self, room);
        const auto sum = [&](uint32_t i) { return kept(((Exact)m[4 + i] * v[1] + (Exact)m[8 + i] * v[2]) + (Exact)m[i] * v[0] + m[12 + i]); };
        const auto across = [&](uint32_t i) { return kept((((Exact)m[4 + i] * v[1] + (Exact)m[i] * v[0]) + (Exact)m[8 + i] * v[2]) + m[12 + i]); };
        const Place there = {sum(0), across(1), across(2)};
        *(Place *)(ridden_placed(self) + 12) = there;
    }
    const uint32_t which = ask(other<RIDDEN>(self, ITS_ANIMAL), WAY);
    const uint8_t *const line = rides_line(self);
    tell(0x4c5b60, self, in(in<uint8_t *>((void *)line, WAYS) + which * WAY_SIZE, 8), self + FROM, self + TO, self + ITS_LINE);
    const Bits ahead = *(const Bits *)(ridden_placed(self) + 8);
    uint32_t room[16];
    const Bits lines = *(const Bits *)(tell<const uint8_t *>(0x5c07f0, in<void *>(self, ITS_LINE), room, 1u) + 0x20);
    in<float>(self, SLANT) = kept(((Exact(__fastcall *)(const Bits *, const Bits *))0x50bea0)(&ahead, &lines));
    if (in(self, HOW) == 1) return;
    in(self, HOW) = 1;
    tell(0x7d6560, of<void *>(0x4c5890, self), 0u, 0u);
}

// ---- 0x4c7140 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ridden_seeks(uint8_t *self) {   // a place a little ahead, as high as the ride is there
    g_repeats_zzzzzzc++;
    enum : uint32_t { HOW = 0xc0, TO = 0xa0 };
    const float far_off = in(self, HOW) == 1 ? chance_between(0.4f, 0.6f) : chance_between(0.5f, 2.0f);
    const float *const m = ridden_placed(self);
    const Place ahead = {kept((Exact)m[8] * far_off), kept((Exact)m[9] * far_off), kept((Exact)m[10] * far_off)};
    Place &to = in<Place>(self, TO);
    to = {kept((Exact)m[12] + ahead.x), kept((Exact)m[13] + ahead.y), kept((Exact)m[14] + ahead.z)};
    tell(0x4c5b60, self, of(0x5d4fd0, rides_line(self)), 0u, 0u, self + ITS_LINE);
    float rooms[2][4];
    const float *const one_side = tell<const float *>(0x5beb30, in<void *>(self, ITS_LINE), rooms[0], 1u);
    const float *const other_side = tell<const float *>(0x5beb30, in<void *>(self, ITS_LINE), rooms[1], 0u);
    to.y = kept(((Exact)one_side[1] + other_side[1]) * 0.5f);
    const float *const now = ridden_placed(self);
    const Place up = {now[1], now[5], now[9]};
    float room[4];
    const float *const v = seat_of(self, room);
    const Exact deep = ((Exact)up.x * v[0] + (Exact)up.y * v[1]) + (Exact)up.z * v[2];
    to.y = kept((Exact)to.y - deep);
}

// ---- 0xaf60e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall jet_goes_on(uint8_t *self, const float *times) {   // as strong as it is by now, who it wets, until it ends
    g_repeats_zzzzzzc++;
    enum : uint32_t { OWNER_BEFORE = 0x40, PLACE_AT = 0x20, WAYS_AT = 0x40, IS_ON = 0x70, TIME = 0x74, IS_SHOWN_ONLY = 0x78, KIND = 0x7c, STREAM = 0xa4, IS_OWN = 0xa8, COST = 0xac, WHOSE = 0xb0 };
    enum : uint32_t { JET_KIND = 0x13ce628, FEATURE = 0x1341354, COSTS = 0x24, LASTS = 0x40 };
    uint8_t *const owner = self - OWNER_BEFORE;
    const float time = in(self, IS_SHOWN_ONLY) ? times[0] : times[3];
    if (!self[IS_ON]) return;
    const auto kind = [self] { return other<JET_KIND>(self, KIND); };
    const auto strength = [&] { return tell<Exact>(0xaf49c0, kind(), in<float>(self, TIME)); };
    in<float>(self, TIME) = kept((Exact)in<float>(self, TIME) + time);
    if (in<int32_t>(self, STREAM) > -1) {
        void *const particles = at<void *>(PARTICLES);
        if (!in(self, IS_OWN)) {
            const Exact now = strength();
            const float strong = kept(now), *const way = &in<const float>(self, WAYS_AT);
            const float z = kept(now * way[2]);
            const Place goes = {kept((Exact)strong * way[0]), kept((Exact)strong * way[1]), z};
            tell(0x94dc80, particles, in(self, STREAM), self + PLACE_AT, &goes);
        } else of(0xaf5360, owner);
    }
    if (!in(self, IS_SHOWN_ONLY)) {
        const Exact cost = ask<Exact>(kind(), COSTS) * time + in<float>(self, COST);
        in<float>(self, COST) = kept(cost);
        if (const int32_t paid = whole(cost)) {
            tell(0x6bce00, the_park(), paid, 0x12u, 1u, 0u);
            in<float>(self, COST) = kept((Exact)in<float>(self, COST) - paid);
        }
        if (((uint8_t(__stdcall *)(float, float))0xadaaf0)(0.3f, time)) {
            void *wets = nullptr;
            if (void *const room = memory(0x30)) {
                void *const whose = other<FEATURE>(self, WHOSE);
                const Exact now = strength();
                wets = tell<void *>(0x9883d0, room, whose, self + PLACE_AT, kept(now + now), 0u, 0u, 1u);
            }
            tell(0x7b5010, people(), wets);
            deleted(wets);
        }
    }
    if (!((Exact)in<float>(self, TIME) > in<float>(kind(), LASTS))) return;
    in(self, TIME) = 0;
    self[IS_ON] = 0;
    tell(0xaf3b90, owner, 0u);
}

// a ride's line, and its pieces from one end to the other
enum Piece : uint32_t { ITS_KIND = 0x40, KIND_OF = 0x94, FROM_HERE = 0x1c0, FROM_THERE = 0x1c4 };
bool is_ring(void *line) { return of<uint8_t>(0x5d97a0, line) != 0; }
uint8_t *kind_of(uint8_t *piece) { return ask<uint8_t *>(piece + ITS_KIND, KIND_OF); }
void *line_of(void *piece) { return of<void *>(0x5c0040, piece); }

// ---- 0x5d9e80 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall piece_there(uint8_t *self, float along, uint8_t *near_it, uint32_t by, uint8_t *is_first, uint8_t *is_other) {   // the piece that far along the line, looked for from the one near it
    g_repeats_zzzzzzc++;
    enum : uint32_t { LONG = 0x108, HALF = 0x10c, ITS_RIDE = 0x50, COASTER = 0x6f4, IS_REVERSED = 0xc0 };
    const auto ride = [self] { return of<void *>(0x5d48d0, self); };
    const bool is_near = !(of<uint8_t>(0x59af60, ride()) && !(along < in<float>(self, HALF)));
    const bool is_turned = (in(in<void *>(of<void *>(0x59acc0, ride()), COASTER), IS_REVERSED) != 0) != !is_near;
    if (is_first) *is_first = is_near;
    if (is_other) *is_other = is_turned;
    if (along < 0) {
        if (!is_ring(self)) return nullptr;
        along = kept((Exact)along + in<float>(self, LONG));
    } else if (!(along < in<float>(self, LONG))) {
        if (!is_ring(self)) return nullptr;
        along = kept((Exact)along - in<float>(self, LONG));
    }
    const auto first = [self] { return of<uint8_t *>(0x5d4f10, self); };
    const auto last = [self] { return of<uint8_t *>(0x5d4f70, self); };
    uint8_t *piece = near_it && line_of(near_it) == self ? near_it : first();
    if (!piece) return nullptr;
    const auto starts = [&] { return in<float>(piece, is_near ? FROM_HERE : FROM_THERE); };
    const auto long_here = [&]() -> Exact {
        void *const kind = kind_of(piece);
        if (!of<uint8_t>(0x59af60, other<RIDE>(self, ITS_RIDE))) return of<Exact>(0xbc78f0, kind);
        return tell<Exact>(is_turned ? 0x5bd8e0 : 0x5bd8a0, piece, by);
    };
    if (along < starts()) do {   // (back from there)
        if (piece == (is_near ? first() : last())) return nullptr;
        piece = is_near ? piece_after(piece) : piece_before(piece);
    } while (along < starts());
    else for (;;) {
        const Exact length = long_here();
        if (along < length + starts()) break;
        if (piece == (is_near ? last() : first())) return nullptr;
        piece = is_near ? piece_before(piece) : piece_after(piece);
    }
    return piece;
}

// ---- 0x8b6a80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall spray_shown(uint8_t *self) {   // from the nozzle, to where that points
    g_repeats_zzzzzzc++;
    enum : uint32_t { EFFECT = 0xc0, EFFECT_KIND = 0x13417cc, STREAM = 0xdc, NOZZLE = 0xfc, SHAPE = 0x84, BONES = 8, POSE = 8 };
    constexpr float FAST = 25, QUARTER_ROUND = 1.5707964f;
    if (other<EFFECT_KIND>(self, EFFECT)) {
        tell(0x9d4e40, other<EFFECT_KIND>(self, EFFECT), 1u);
        tell(0x9d4e50, other<EFFECT_KIND>(self, EFFECT), 0u, 0u);
        return;
    }
    const bool is_new = in<int32_t>(self, STREAM) == -1;
    uint32_t pose[16];
    ask(in<uint8_t *>(stall_of(self), SHAPE) + BONES, POSE, pose, in(self, NOZZLE));
    Turn its = turn_of(pose);
    its.times = 0;
    turned_about(its, OWN_ACROSS, QUARTER_ROUND);
    float way[3];
    memcpy(way, its.rows[1], sizeof(way));
    const Bits from = *(const Bits *)(pose + 12);
    const Place goes = {kept((Exact)way[0] * FAST), kept((Exact)way[1] * FAST), kept((Exact)way[2] * FAST)};
    void *const particles = at<void *>(PARTICLES);
    if (is_new) in(self, STREAM) = tell(0x950c50, particles, &from, &goes, 0.02f, 0.4f, 1.5f, 0u);
    else tell(0x94dc80, particles, in(self, STREAM), &from, &goes);
}

// ---- 0x4c7750 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall car_may_go(uint8_t *self, uint32_t) {   // unless it waits its time on a brake
    g_repeats_zzzzzzc++;
    enum : uint32_t { ALONG = 0x78, WAITED = 0x80, WAITS = 0x84, STATE = 0x70, PIECES_BEFORE = 0x120 };
    enum Kind : uint32_t { NUMBER = 0x10, FLAGS = 0x18, HOW = 0x64, STATION = 3, STOPS = 1 << 6, BRAKE = 7 };
    const auto line = [self] { return line_of(in<void *>(self, ITS_LINE)); };
    const auto train = [self] { return other<TRAIN>(self, ITS_TRAIN); };
    const int32_t its = tell<int32_t>(0x5e1010, line(), in(self, ALONG));
    if (its < 0) return false;
    const int32_t which = in<int32_t>(line(), PIECES_BEFORE) + its;
    if (which < 0 || !of<uint8_t>(0x559bf0, tell<void *>(0x532e30, train(), which))) return false;
    if (!in(train(), STATE)) return true;
    float &waits = in<float>(self, WAITS);
    if (waits < 0) waits = kept(of<Exact>(0x4c74d0, self));
    if (in<float>(self, WAITED) < waits) return false;
    void *const its_line = line();
    if (!is_ring(its_line)) return true;
    float along = kept(in<float>(self, ALONG) - ((Exact)in<float>(self, WAITED) - waits));
    if (!tell<uint8_t>(0x5dbcd0, line(), &along)) return true;
    uint8_t *piece = tell<uint8_t *>(0x5d9e80, its_line, along, in(self, ITS_LINE), 0u, 0u, 0u);
    if (!piece) return false;
    const auto goes_free = [&] {   // (made to stop trains, but not by a brake)
        void *const kind = kind_of(piece);
        return (in(kind, NUMBER) == STATION || in(kind, FLAGS) & STOPS) && in(kind, HOW) != BRAKE;
    };
    const auto long_here = [&] { return of<Exact>(0x5bd740, piece); };
    if (goes_free()) return true;
    float least = kept(waits - ((Exact)along - in<float>(piece, FROM_HERE)));
    for (const uint8_t *const first = piece; !goes_free();) {
        least = kept(long_here() + least);
        piece = piece_before(piece);
        if (!piece || piece == first) return false;
    }
    const float own = kept(long_here());
    float most = least;
    const uint8_t *const first = piece;
    do {
        if (!goes_free()) break;
        most = kept(long_here() + most);
        piece = piece_before(piece);
    } while (piece && piece != first);
    waits = chance_between(kept((Exact)least - own), kept((Exact)most - own));
    return false;
}

// ---- 0x565a60 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_turns_back(uint8_t *self, const float *ends) {   // when it has come to the end of the piece, and what pieces it is on then
    g_repeats_zzzzzzc++;
    enum : uint32_t { ALONG = 0x68, LONG = 0x6c, SPEED = 0x70, FRONT = 0x80, BACK = 0x9c, IS_BACK = 0xb8, STEP = 0x10ee9a4 };
    const auto line = [self] { return of<void *>(0x564420, self); };
    const auto front = [self] { return other<PIECE>(self, FRONT); };
    const float start = in<float>(front(), FROM_HERE), speed = in<float>(self, SPEED);
    float &along = in<float>(self, ALONG);
    const auto ending = [&](float at_line) {
        float there = at_line;
        tell(0x5dbcd0, line(), &there);
        return there;
    };
    const auto passes = [&](float where, float end) { return tell<uint8_t>(0x5bd670, front(), kept((Exact)where - start), kept((Exact)end - start)) != 0; };
    const auto twice = [] { return (Exact)at<const float>(STEP) + at<const float>(STEP); };
    if (speed > 0) {
        if (!passes(along, ends[1])) return;
        self[IS_BACK] = !self[IS_BACK];
        along = kept(twice() + along + in<float>(self, LONG));
    } else if (speed < 0) {
        const float behind = ending(kept((Exact)along - in<float>(self, LONG)));
        if (!passes(behind, ends[2])) return;
        self[IS_BACK] = !self[IS_BACK];
        along = kept((Exact)along - (twice() + in<float>(self, LONG)));
    } else return;
    Bits where;
    Turn turn = UNTURNED;
    void *piece;
    const auto found = [&](float at_line, uint32_t way) { return tell<uint8_t>(0x5da220, line(), at_line, way, &where, &turn, &piece, 0.5f, 0u, 0u, 0u, 0u, 0u) != 0; };
    const auto is_on = [&](uint32_t slot) {
        const Referring its(0x4ea450, piece);
        tell(0x4e6410, self + slot, its.words);
    };
    if (found(along, of(0x5610c0, self))) is_on(FRONT);
    const float behind = ending(kept((Exact)along - in<float>(self, LONG)));
    if (found(behind, of(0x561120, self))) is_on(BACK);
}

// ---- 0x9a05e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall effect_chosen(uint8_t *self, const float *where) {   // from the list: the window for one of its kind, opened below
    g_repeats_zzzzzzc++;
    enum : uint32_t { LIST = 0xdc, CHOSEN = 0x194, PANEL = 0x18c, ROWS = 0xf4, LEFT = 0x7c, TOP = 0x80, BOTTOM = 0x88, HIGH = 0x90, PRESSED = 0x80, PARENT = 0xd4, KEYS = 0x1342708, KEY_HELD = 0xa4 };
    enum Row : uint32_t { KIND = 0x34, FIREWORK = 0x48, LASER = 0x4c, JET = 0x50, JET_KIND = 0x13ce628, JET_OF = 0xbc, FIREWORK_OF = 0xcc };
    enum : uint32_t { EDITED = 0x1103b9c, SHOWS = 0x1103c58, SHOW = 0x34c, SHOW_TIMES = 0x154, SCRIPT = 0xe0 };
    enum Kind : int32_t { A_FIREWORK, A_LASER, A_JET };
    constexpr float HEAD = 16;
    const auto list = [self] { return in<uint8_t *>(self, LIST); };
    uint8_t *const row = tell<uint8_t *>(0x989090, in<void *>(list(), ROWS), in(self, CHOSEN));
    uint8_t *const panel = in<uint8_t *>(self, PANEL);
    const Exact down = (Exact)in<float>(panel, TOP) + where[1];
    const float there[] = {kept((Exact)in<float>(panel, LEFT) + where[0]), kept(down)};
    if (down < -((Exact)in<float>(list(), HIGH) - HEAD)) {
        ask(list(), PRESSED, there);
        return;
    }
    if (!row) return;
    if (const uint8_t *const *const keys = at<const uint8_t *const *>(KEYS))
        if (*keys && (*keys)[KEY_HELD]) return;
    const float x = where[0], y = kept((in<float>(list(), BOTTOM) - ((Exact)in<float>(list(), HIGH) - HEAD)) - in<float>(panel, TOP) + 2.0f);
    Text folder;
    {
        Text all, own, first, both;
        const Block *const its_own = of<const Block *>(0x458150, &own.block);
        const Block *const everything = of<const Block *>(0x458130, &all.block);
        joined(*joined(*joined(*everything, &first.block, "\\"), &both.block, *its_own), &folder.block, "\\");
        let_go(both.handed_over());
        let_go(first.handed_over());
        let_go(all.handed_over());
    }
    const auto opened = [&](void *window) {
        uint8_t *const now = in<uint8_t *>(self, PANEL);
        ((void(__fastcall *)(void *, void *, float, float, uint32_t))0x6a9d30)(now ? now + PARENT : nullptr, window, x, y, 0);
    };
    const auto editor = [&](uint32_t maker, const char *inside) -> void * {
        void *const room = memory(0xf0);
        if (!room) return nullptr;
        Text path;
        return tell<void *>(maker, room, 0u, 0u, list(), joined(folder.block, &path.block, inside));
    };
    switch (in<int32_t>(row, KIND)) {
    case A_JET: {
        void *const window = editor(0x9a02f0, "WaterJetEffects\\");
        tell(0xaef810, window, other<JET_KIND>(in<void *>(row, JET), JET_OF));
        opened(window);
        break;
    }
    case A_LASER: {
        void *const window = editor(0x9a00a0, "LaserEffects\\");
        tell(0xad6460, window, of(0xadb340, in<void *>(row, LASER)));
        opened(window);
        break;
    }
    case A_FIREWORK: {
        const auto its = [row] { return in<void *>(in<void *>(row, FIREWORK), FIREWORK_OF); };
        if (at(EDITED)) {
            of(0x99f6b0, in<void *>(list(), SCRIPT));
            void *const times = in<void *>(in<void *>(at<void *>(SHOWS), SHOW), SHOW_TIMES);
            tell(0x9c0d30, times, of(0x9cba80, its()));
            break;
        }
        void *const window = made_new(0x100, 0x9c3b50, 0u, 0u);
        tell(0x9c2360, window, its());
        opened(window);
        break;
    }
    default: break;
    }
}

// ---- 0x8dfe40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall factors_laid_out(uint8_t *self, const float *where, uint32_t *labels, uint8_t **bars, uint8_t **curve, const float *values) {   // what a camera's way is reckoned by: a curve shown, and eight bars below with their labels
    g_repeats_zzzzzzc++;
    enum : uint32_t { OWNER = 0xe4, CURVE_AREA = 0xd4, CURVE_COLOUR = 0xe4, RED = 0xff0000ff, POINTS_MANY = 0x80, HOW_HELD = 6, LEFT_TOP = 2, TIP = 0x9c, TEXTS = 0x1303cfc, LABEL_LOOK = 0x210, BAR_LOOK = 0x5010, MANY = 8 };
    constexpr float CURVE_SIZE = 128, BELOW = 132, LABEL_WIDE = 120, BAR_WIDE = 64, ROW_HIGH = 16, EVERY = 20, STEP = 0.05f;
    static const char *const LABELS[MANY] = {"TE_Label_LinearFactor", "TE_Label_RandomFactor", "TE_Label_CenterFactor", "TE_Label_EdgeFactor", "TE_Label_ScaleInC", "TE_Label_ScaleOutC", "TE_Label_ScaleInE", "TE_Label_ScaleOutE"};
    static const char *const TIPS[MANY] = {"TE_TT_LinearFactor", "TE_TT_RandomFactor", "TE_TT_CenterFactor", "TE_TT_EdgeFactor", "TE_TT_ScaleInC", "TE_TT_ScaleOutC", "TE_TT_ScaleInE", "TE_TT_ScaleOutE"};
    static const float LEAST[MANY] = {-1, 0, 0, 0, -20, -20, -20, -20}, MOST[MANY] = {1, 1, 0.95f, 0.95f, 20, 20, 20, 20};
    struct Named {   // one of the game's texts
        uint32_t room[16];
        const void *its;
        explicit Named(const char *name) { its = tell<const void *>(0x4040f0, room, name, TEXTS, 1u); }
        Named(const Named &) = delete;
        ~Named() { of(0xbd1880, room); }
    };
    const auto placed = [self](void *thing, const Rect &area) { tell(0x6b1640, thing, (uint32_t)HOW_HELD, in(self, OWNER), &area); };
    const float left = where[0];
    float top = where[1];
    *curve = (uint8_t *)made_new(0xf0, 0x68d2b0, 0u, 0u);
    const Rect area = {0, -2, 2, 2};
    tell(0xbe7450, *curve + CURVE_AREA, &area);
    in(*curve, CURVE_COLOUR) = RED;
    tell(0x68d1d0, *curve, (uint32_t)POINTS_MANY);
    placed(*curve, {left, top, kept((Exact)left + CURVE_SIZE), kept((Exact)top + CURVE_SIZE)});
    top = kept((Exact)top + BELOW);
    const float bar_left = kept((Exact)left + LABEL_WIDE);
    for (uint32_t i = 0; i < MANY; i++) {
        labels[i] = 0;
        if (void *const room = memory(0x130)) {
            const Named name(LABELS[i]);
            labels[i] = tell(0x6ab4e0, room, 0u, 0u, name.its, (uint32_t)LABEL_LOOK);
        }
        const float bottom = kept((Exact)top + ROW_HIGH);
        placed((void *)(uintptr_t)labels[i], {left, top, bar_left, bottom});
        uint8_t *const bar = bars[i] = (uint8_t *)made_new(0x10c, 0x6a8d00, 0u, 0u, (uint32_t)BAR_LOOK);
        tell(0x6a82d0, bar, LEAST[i], MOST[i], STEP);
        tell(0x6a7920, bar, (uint32_t)HOW_HELD, (uint32_t)LEFT_TOP);
        {
            const Named tip(TIPS[i]);
            tell(0xbd14e0, bars[i] + TIP, tip.its);
        }
        placed(bars[i], {bar_left, top, kept((Exact)bar_left + BAR_WIDE), bottom});
        top = kept((Exact)top + EVERY);
    }
    for (uint32_t i = 0; i < MANY; i++) tell(0x6a8300, bars[i], values + i);
}

// ---- 0x72e7c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall path_edges_shown(uint8_t *self, uint8_t is_anew) {   // those that it has, at the height it has there
    g_repeats_zzzzzzc++;
    enum : uint32_t { EDGES = 0xf4, IS_HIDDEN = 0x8c, HANDLE = 0xac, OBJECT = 0xc, SHOWN = 0x104, HIGH = 0xa4, SHAPE = 0x30, ONE_WAY = 0xd0, OTHER_WAY = 0xd1, COLOURS = 0x120, X = 0x88, Z = 0x89, WAY = 0xac, LIGHT_AT = 0x1b0 };
    enum Shape : uint32_t { FLAT = 0, RISES = 1, FALLS = 2, PLAIN = 3, RISES_HALF = 4, FALLS_HALF = 5 };
    static const uint8_t WAYS[4] = {0, 2, 3, 1};
    int32_t *const edges = &in<int32_t>(self, EDGES);
    const auto gone = [](int32_t &edge) {
        of(0x42e8b0, (void *)(uintptr_t)edge);
        edge = -1;
    };
    if (is_anew)
        for (uint32_t i = 0; i < 4; i++) gone(edges[i]);
    if (self[IS_HIDDEN]) return;
    void *const object = in<void *>(in<void *>(self, HANDLE), OBJECT);
    const uint8_t *const stands = object ? part_in(object, ATTRACTION) : nullptr;
    const auto shown = [self] { return other<DISPLAY>(self, SHOWN); };
    if (!shown()) {
        of(0x729010, self);
        tell(0x72df40, self, 0u);
        return;
    }
    const auto shape = [self] { return ask(self, SHAPE); };
    float high = (float)in<int32_t>(self, HIGH), slant = 0;
    const float *its_high = &high, *its_slant = &slant;
    const auto is_slanted = [&](float by, float half) { high = kept((Exact)high + by), slant = half; };
    switch (shape()) {
    case RISES: is_slanted(1, 0.5f); break;
    case FALLS: is_slanted(-1, 0.5f); break;
    case PLAIN: its_high = its_slant = nullptr; break;
    case RISES_HALF: is_slanted(0.5f, 0.25f); break;
    case FALLS_HALF: is_slanted(-0.5f, 0.25f); break;
    default: break;
    }
    void *const light = of<void *>(0x7291a0, self);
    uint8_t *const its_light = light ? of<uint8_t *>(0x735fd0, light) : nullptr;
    const auto made = [&](int32_t &edge, uint32_t way) {
        if (edge >= 0) return;
        edge = ((int32_t(__fastcall *)(uint32_t, uint32_t, uint32_t, void *, const uint8_t *, const float *, const float *))0x42e990)(self[X], self[Z], way, shown(), self + COLOURS, its_high, its_slant);
        of(0x42e720, (void *)(uintptr_t)edge, its_light ? its_light + LIGHT_AT : nullptr);
    };
    const auto none = [&](int32_t &edge) {
        if (edge >= 0) gone(edge);
    };
    switch (shape()) {
    case FLAT: case PLAIN:
        for (uint32_t i = 0; i < 4; i++)
            if (i == self[ONE_WAY] || i == self[OTHER_WAY]) none(edges[i]);
            else made(edges[i], WAYS[i]);
        break;
    case RISES: case FALLS: case RISES_HALF: case FALLS_HALF: {
        if (!stands) break;
        const uint32_t way = stands[WAY];
        made(edges[0], (way - 1) & 3);
        slant = -slant;
        made(edges[1], (way + 1) & 3);
        none(edges[2]), none(edges[3]);
        break;
    }
    default: break;
    }
}

// ---- 0xaabdf0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall water_square_put(uint32_t which, struct Corner *corners, uint16_t *order, void *tile, uint32_t edge) {   // four corners of it, white but where the water ends
    g_repeats_zzzzzzc++;
    enum : uint32_t { WHOSE = 4, SHAPE = 0x21, X = 0x128, Z = 0x12c, GRID = 0x54, WHITE = 0x10f2654 };
    struct Corner { Place at; uint32_t colour; float across, along; } *const all = (Corner *)((uint8_t *)corners + which * 0x60);
    static_assert(sizeof(Corner) == 0x18);
    struct Grid { uint32_t unknown[3]; float left, front, wide, deep; };
    constexpr float ABOVE = 0.3f;
    const auto pool = [tile] { return other<POOL_TILE>(tile, WHOSE); };
    if (!pool()) return;
    void *const land = called<void *>(0x40a090);
    made_known(land);
    const Grid grid = *in<const Grid *>(land, GRID);
    const float x = kept((Exact)in<int32_t>(pool(), X) * grid.wide + grid.left), y = kept((Exact)of<int32_t>(0xac6b00, tile) + ABOVE);
    const Exact z = (Exact)in<int32_t>(pool(), Z) * grid.deep + grid.front;
    const float near_z = kept(z), far_z = kept((Exact)grid.deep + z), far_x = kept((Exact)grid.wide + x);
    const uint32_t white = at(WHITE);
    all[0] = {{x, y, near_z}, white, 0, 0};
    all[1] = {{x, y, far_z}, white, 0, 1};
    all[2] = {{far_x, y, near_z}, white, 1, 0};
    all[3] = {{far_x, y, far_z}, white, 1, 1};
    static const uint8_t TWO[] = {0, 1, 2, 2, 1, 3};   // (triangles)
    for (uint32_t i = 0; i < 6; i++) order[which * 6 + i] = (uint16_t)(which * 4 + TWO[i]);
    static const uint8_t AT_EDGE[] = {1 << 1, 1 << 1 | 1 << 3, 1 << 3, 1 << 1 | 1 << 0, 0, 1 << 3 | 1 << 2, 1 << 0, 1 << 2 | 1 << 0, 1 << 2};   // (which corners, by where in the pool it is)
    const uint8_t shape = in<uint8_t>(tile, SHAPE);
    if (shape >= sizeof(AT_EDGE)) return;
    for (uint32_t i = 0; i < 4; i++)
        if (AT_EDGE[shape] >> i & 1) all[i].colour = edge;
}

// ---- 0xb1c290 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mates_seek(uint8_t *self, uint32_t) {   // a quiet place, the nearest that luck gives, and both go there
    g_repeats_zzzzzzc++;
    enum : uint32_t { MATE = 0x7c, MATE_KIND = 0x13ce7e0, STATE = 0x78, IS_FIRST = 0x98, SPOT = 0x9c, SPOT_KIND = 0x13d01dc, TRIES = 0xb8, WAY = 0xc0, SPOTS = 0x13d01e8, ITS_PLACE = 0x50, WHERE = 0x14 };
    enum State : uint32_t { BEGINS = 1, SEEKS, GOES };
    enum Goes : uint32_t { AS_FIRST = 3, AS_SECOND = 4 };
    constexpr int32_t MOST_TRIES = 4;
    uint8_t *const animal = of<uint8_t *>(0xb7a5a0, self);
    uint8_t *const mate = other<MATE_KIND>(self, MATE);
    const auto given_up = [self] { tell(0xb7aad0, self, 0u); };
    if (!mate || in(self, STATE) == SEEKS || in(self, STATE) == GOES) {
        given_up();
        return;
    }
    if (in(self, STATE) != BEGINS) return;
    uint8_t *spot = nullptr;
    if (self[IS_FIRST]) {
        if (in<int32_t>(self, TRIES) > MOST_TRIES) {
            given_up();
            return;
        }
        spot = other<SPOT_KIND>(self, SPOT);
        if (!spot) {
            in(self, TRIES)++;
            void *const herd = tell<void *>(0xb9aae0, called<void *>(0x491140), animal), *const spots = at<void *>(SPOTS);
            const auto next = [&](void *before) { return tell<uint8_t *>(0xb91550, spots, of(0xb44ef0, animal), herd, before); };
            uint8_t *one = next(nullptr);
            const Place here = *(const Place *)(of<const uint8_t *>(0xb448b0, animal) + 0x30);
            float least = 0;
            for (; one; one = next(one)) {
                float there[8];
                ask(one + ITS_PLACE, WHERE, there, 0u);
                const Exact z = (Exact)here.z - there[2], y = (Exact)here.y - there[1], x = (Exact)here.x - there[0];
                const float far_off = kept(root((x * x + y * y) + z * z));
                if (spot && !(far_off < least && called<Exact>(0x475180) < 0.75)) continue;
                spot = one;
                least = far_off;
            }
        }
    } else spot = other<SPOT_KIND>(mate, SPOT);
    if (!spot) return;
    {
        const Referring its(0x73ec20, spot);
        tell(0x73e100, self + SPOT, its.words);
    }
    uint8_t *const way = self + WAY;
    if (!tell<uint8_t>(0xb8dbd0, spot, (uint32_t)(self[IS_FIRST] ? AS_FIRST : AS_SECOND), animal, way, 0u)) {
        given_up();
        return;
    }
    tell(0xb47380, animal, ((uint32_t(__fastcall *)(void *, uint32_t, void *, void *))0xb31b20)(way, 4, spot, self));
    in(self, STATE) = GOES;
}

// ---- 0xb3c980 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_struck(uint8_t *self) {   // a flash where it is, and two effects kept
    g_repeats_zzzzzzc++;
    enum : uint32_t { SINCE = 0x18c, IS_STRUCK = 0x190, FIRST = 0x194, SECOND = 0x1b0, FLASH_PLACE = 0x40, FLASH_TURN = 0x50, FLASH_LOW = 0x9c, EFFECT = 0xf36f6c };
    in(self, SINCE) = 0;
    self[IS_STRUCK] = 1;
    uint8_t *const flash = (uint8_t *)made_new(0xc0, 0xb10140, 0u, 0u, 0u);
    const auto pose = [self] { return of<const uint32_t *>(0xb448b0, self); };
    const auto place = [&] { return *(const Bits *)(pose() + 12); };
    in<Bits>(flash, FLASH_PLACE) = place();
    in(flash, FLASH_LOW) = in(flash, FLASH_PLACE + 4);
    const Turn its = turn_of(pose());
    for (uint32_t r = 0; r < 3; r++) in<Bits>(flash, FLASH_TURN + r * 0x10) = *(const Bits *)its.rows[r];
    in(flash, FLASH_TURN + 0x30) = 0;
    made_known(flash);
    const auto effect = [&](const char *file, uint32_t slot) {
        void *its_effect;
        {
            const Text name(wide_text(file));
            its_effect = tell<void *>(0x9c5d50, called<void *>(0x9c5560), &name.block);
        }
        const Bits here = place();
        tell(0x9d4fc0, its_effect, &here);
        struct { uint32_t words[5]; void *object; uint8_t is_kept; } reference;
        in_place::reference_to(reference.words, its_effect);
        reference.words[0] = EFFECT, reference.object = its_effect, reference.is_kept = 1;
        tell(0x510890, self + slot, &reference);
        of(0x40f730, &reference);
    };
    effect("ParticleEffects\\AnimalKill.frw", FIRST);
    effect("ParticleEffects\\AnimalKill2.frw", SECOND);
}

// how large a shape of the kind that it is may be; what is missing is told
void size_of_shape(const uint8_t *self, Bits *least, Bits *most) {
    enum : uint32_t { KIND = 0, NAME = 4, PLAIN = 8, BONES = 0xc, MOVING = 0x10, WIDE = 0x20, HIGH = 0x24, BONES_ITS = 0x10 };
    enum Kind : uint32_t { A_PLAIN = 0, WITH_BONES = 2, A_MOVING = 3, A_SQUARE = 4 };
    const auto its = [self](uint32_t where) { return in<const uint8_t *>((void *)self, where); };
    const auto missing = [&](const char *title, const char *form) {
        char words[0x400];
        print(words, form, its(NAME));
        const Text head(wide_text(title)), message(wide_text(words));
        ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &head);
    };
    const auto taken = [&](const uint8_t *from, const uint8_t *to) { *least = *(const Bits *)from, *most = *(const Bits *)to; };
    switch (in((void *)self, KIND)) {
    case A_PLAIN:
        if (const uint8_t *const shape = its(PLAIN)) taken(shape, shape + 0xc);
        else missing("Missing StaticShapeData", "Missing StaticShapeData for '%s'");
        break;
    case WITH_BONES: {
        if (!its(BONES)) missing("Broken Boned Shape", "No BoneShapeData for '%s'");
        const uint8_t *const shape = in<const uint8_t *>((void *)its(BONES), BONES_ITS);
        taken(shape + 0x10, shape + 0x20);
        break;
    }
    case A_MOVING:
        if (const uint8_t *const shape = its(MOVING)) taken(shape, shape + 0xc);
        else missing("Missing BoneShape", "Missing BoneShape for '%s'");
        break;
    case A_SQUARE: {
        const Exact half = (Exact)in<const float>((void *)self, WIDE) * 0.5f;
        const Place low = {kept(-half), 0, kept(-half)}, high = {kept(half), in<const float>((void *)self, HIGH), kept(half)};
        *(Place *)least = low, *(Place *)most = high;
        break;
    }
    default: break;
    }
}

// ---- 0x863c30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall shape_size(const uint8_t *self, Bits *least, Bits *most) {
    g_repeats_zzzzzzc++;
    size_of_shape(self, least, most);
}

// ---- 0x864150 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall shown_size(uint8_t *self, Bits *least, Bits *most) {   // of what is shown; nothing when that was never reckoned
    g_repeats_zzzzzzc++;
    enum : uint32_t { SHAPES = 0x18 };
    size_of_shape(in<const uint8_t *>(in<void *>(self, SHAPES), 0), least, most);
    if (((const Place *)most)->y < ((const Place *)least)->y) *least = *most = {0, 0, 0};
}

// ---- 0x48f640 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall view_button_pressed(uint8_t *self, uint32_t, uint32_t which) {   // the camera's place taken as from, to or up; else whether a word is one of the game's texts
    g_repeats_zzzzzzc++;
    enum : uint32_t { FROM = 0xd4, TO = 0xd8, UP = 0xdc, WORD = 0xe0, VIEW = 0xe4, CAMERAS = 0x13429a8, NOW = 0x48, OWN = 0x200, EYE = 0x160, FLAGS = 0x94, IS_OFF = 1 << 22, COLOUR = 0xe0, TEXT = 0x74, FROM_AT = 0x40, TO_AT = 0x50, UP_AT = 0x60 };
    enum Colour : uint32_t { GREEN = 0xff007f00, RED = 0xff7f0000, BLACK = 0xff000000 };
    uint8_t *cameras = at<uint8_t *>(CAMERAS);
    if (!cameras) cameras = called<uint8_t *>(0xa63450);
    uint8_t *const now = in<uint8_t *>(cameras, NOW);
    const Bits eye = in<Bits>(now ? now : cameras + OWN, EYE);
    uint8_t *const view = in<uint8_t *>(self, VIEW);
    if (which == in(self, FROM)) {
        in<Bits>(view, FROM_AT) = eye;
        static const uint32_t BUTTONS[] = {TO, UP};
        for (const uint32_t button : BUTTONS) in(in<void *>(self, button), FLAGS) &= ~IS_OFF;
        return true;
    }
    if (which == in(self, TO) || which == in(self, UP)) {
        const Place &from = in<Place>(view, FROM_AT), &its = *(const Place *)&eye;
        in<Place>(view, which == in(self, TO) ? TO_AT : UP_AT) = {kept((Exact)from.x - its.x), kept((Exact)from.y - its.y), kept((Exact)from.z - its.z)};
        return true;
    }
    in<Block>(view, TEXT)->holders++;
    const Text text(in<Block>(view, TEXT));
    const auto begins = [&](const char *with) {
        Text first;
        const Block *const letter = part_of_text(text.block, &first.block, 0, 1);
        const Text other_one(wide_text(with));
        return tell<int32_t>(0xbce970, (void *)letter, &other_one.block) == 0;
    };
    uint32_t colour = BLACK;
    if (begins("*")) {
        Text name;
        const Bytes in_bytes(*part_of_text(text.block, &name.block, 1, -1));
        const void *its;
        {
            uint32_t found[16];
            its = in<const void *>(tell<void *>(0x410c90, found, &in_bytes.block, called(0x454800), 1u), 8);
            of(0xbd1880, found);
        }
        colour = its ? GREEN : RED;
    }
    in(in<void *>(self, WORD), COLOUR) = colour;
    return false;
}

// ---- 0x75ba90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall drawing_goes_on(uint8_t *self, float time) {   // to the stall, stood before it until done, or given up
    g_repeats_zzzzzzc++;
    enum : uint32_t { WHERE = 0x1c0, OBJECT = 0xc, WAITS_FOR = 0x5c, STATE = 0x190, STEP = 0x194, WAITED = 0x1a4, SELLS = 0x31c, SELLS_KIND = 0x130694c, STANDS = 0x318, MOTION = 0xb8, MOTION_TIME = 0xbc, SPEED = 0x118, LASTS = 0xfc35d8, MOVES = 0x13c };
    enum : uint32_t { NOTHING = 0, DEALING = 15, STANDS_DRAWN = 0xf0 };
    enum Step : uint32_t { TURNS, WALKS, IS_DRAWN, BEGINS };
    enum : uint32_t { TURNED_AWAY = 1, TURNED_TO = 2 };
    void *const object = in<void *>(in<void *>(self, WHERE), OBJECT);
    uint8_t *const stall = object ? part_in(object, STALL_PART) : nullptr;
    const auto given_up = [self] { tell(0x7cd220, self, 0u, 0u); };
    const auto is_at = [self](Step step) { return in(self, STATE) == DEALING && in(self, STEP) == step; };
    const auto sells = [self] { return other<SELLS_KIND>(self, SELLS); };
    const auto place = [&] { return in<Bits>(stall_of(stall), PLACE); };
    const auto walks = [&] {
        in(stall, WAITS_FOR) = 1;
        const Bits to = place();
        tell(0x7c6280, self, &to, 7.0f, 0u);
        in(self, STEP) = WALKS;
    };
    const auto leaves = [&] {
        in(stall, WAITS_FOR) = 0;
        given_up();
    };
    if (!stall) given_up();
    if (is_at(BEGINS)) {
        if (tell<uint8_t>(0x7837d0, sells(), 4u, -1)) walks();
        if (in(self, STEP) != WALKS) given_up();
    }
    if (is_at(TURNS)) {
        of(0x7c3100, self);
        const uint32_t turned = tell(0x7c4970, self, time);
        if (turned == TURNED_AWAY) given_up();
        else if (turned == TURNED_TO) walks();
    }
    if (is_at(WALKS)) {
        of(0x7c3100, self);
        const Bits to = place();
        if (!tell<uint8_t>(0x7c2970, self, &to, kept((Exact)time * in<float>(self, SPEED)), 0.5f)) {
            if (tell<uint8_t>(0x7856c0, sells(), stall)) {
                in(self, MOTION) = STANDS_DRAWN;
                in(self, MOTION_TIME) = 0;
                in(self, STEP) = IS_DRAWN;
            } else leaves();
        }
    }
    if (is_at(IS_DRAWN) && in<float>(self, MOTION_TIME) > at<const float>(LASTS + in(self, MOTION) * 4)) leaves();
    if (in(self, STATE) != NOTHING) return;
    in(self, WAITED) = 0;
    ask(self, MOVES);
    in(self, MOTION) = in(self, STANDS);
    in(self, MOTION_TIME) = 0;
}

// ---- 0xb9c230 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall plots_grow(uint8_t *self, const int32_t *kinds, const float *shares, int32_t many) {   // squares of a kind begun and then full, as luck has it
    g_repeats_zzzzzzc++;
    enum : uint32_t { WIDE = 0x64, DEEP = 0x68, SQUARES = 0x6c, KINDS = 0x74, KIND_SIZE = 0xb8, SHOWS = 4, SHOWS_KIND = 0x13d05fc, GROWS = 0x5c, GROWS_KIND = 0x13d0634, COUNTED = 0xcc, FULL = 0xa4, IS_FULL = 0x1c };
    enum State : uint32_t { EMPTY, BEGUN, DONE };
    struct Square { int32_t kind; uint32_t state; uint8_t ways[4]; const uint8_t *const *pieces; uint32_t unknown10[2]; };
    static_assert(sizeof(Square) == 0x18);
    constexpr uint8_t WAY = 7 << 2, HAS_ROOM = 1 << 2;
    for (int32_t x = 0; x < in<int32_t>(self, WIDE); x++)
        for (int32_t z = 0; z < in<int32_t>(self, DEEP); z++) {
            Square &square = in<Square *>(self, SQUARES)[in<int32_t>(self, WIDE) * z + x];
            for (int32_t k = 0; k < many; k++) {
                const int32_t which = kinds[k];
                if (square.kind != which) continue;
                const uint32_t its = which * KIND_SIZE;
                const auto shows = [&] { return other<SHOWS_KIND>(in<uint8_t *>(self, KINDS), its + SHOWS); };
                const auto has_room = [&](uint32_t i) { return (square.ways[i] & WAY) == HAS_ROOM; };
                shows();
                if (!has_room(0) && !has_room(1) && !has_room(2) && !has_room(3)) continue;
                if (square.state == DONE) continue;
                uint8_t *const grows = other<GROWS_KIND>(in<uint8_t *>(self, KINDS), its + GROWS);
                float share = kept(of<Exact>(0xba9500, grows) * shares[k]);
                if (square.state == BEGUN) share = kept((Exact)share * 0.5f);
                if (!(called<Exact>(0x475180) < share)) continue;
                in(grows, COUNTED)++;
                float &full = in<float>(grows, FULL);
                if (square.state == EMPTY) {
                    square.state = BEGUN;
                    if (full < 1.0f) {
                        const Exact now = (Exact)1.0f / share + full;
                        full = now < 1.0f ? kept(now) : 1;
                    }
                } else if (square.state == BEGUN) {
                    square.state = DONE;
                    ask(grows, IS_FULL);
                    full = 1;
                }
                for (uint32_t i = 0; i < 4; i++) {
                    shows();
                    if (!has_room(i)) continue;
                    const Bits there = in<const Bits>(in<uint8_t *>((void *)square.pieces[i], 0x30), 0x90);
                    tell(0x54f610, called<void *>(0x4779c0), &there);
                }
                tell(0xb98870, self, x, z, x, z);
            }
        }
}

// ---- 0x8b1d30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall teller_begun(uint8_t *self) {   // nobody at its windows; its light above the door
    g_repeats_zzzzzzc++;
    enum : uint32_t { SERVES = 0x7c, SERVED = 0x1c, SERVES_KIND = 0xf2cd44, LIGHT = 0x158, SQUARE = 0xf0, WAY = 0xac, FROM = 0xe0, IS_SEEN = 0x14c, HIGH = 0x148, POSE = 0x100, BOX = 0x40 };
    enum Light : uint32_t { ITS_PLACE = 0x160, ITS_TURN = 0x120, TURNS = 0x150, IS_CHANGED = 0x1a4, IS_FIXED = 0x1a6, IS_LINKED = 0x1a7, ITS_HIGH = 0x190, ITS_NEAR = 0x188 };
    constexpr float ABOVE = 1.87f, BEFORE = -1.98f;
    for (uint32_t i = 0; i < 4; i++) kept_where(SERVES_KIND, nullptr, 0x771dd0, [&] { return in<uint8_t *>(self, SERVES) + i * SERVED; });
    if (in(self, LIGHT)) return;
    float least[4], most[4];
    tell(0x48caf0, stall_of(self) + BOX, least, most);
    const Bits place = in<Bits>(stall_of(self), PLACE);
    float room[4];
    Place &square = in<Place>(self, SQUARE);
    square = *tell<const Place *>(0x726930, tell<void *>(0x71b370, one_of(MAP, 0xd0, 0x7232c0), &place, 0u), room);
    square.y = kept((Exact)square.y + ABOVE);
    static const Place WAYS[] = {{-1, 0, 0}, {0, 0, 1}, {1, 0, 0}, {0, 0, -1}};
    const Place way = WAYS[in(stall_of(self), WAY) & 3];
    in<Place>(self, FROM) = {kept((Exact)kept((Exact)way.x * BEFORE) + square.x), kept((Exact)kept((Exact)way.y * BEFORE) + square.y), kept((Exact)way.z * BEFORE + square.z)};
    uint8_t *const light = (uint8_t *)made_new(0x1b0, 0xcd7bb0);
    in<uint8_t *>(self, LIGHT) = light;
    const auto changed = [light](uint32_t what) { in<uint16_t>(light, IS_CHANGED) |= what; };
    in<Bits>(light, ITS_PLACE) = in<Bits>(self, FROM);
    changed(light[IS_LINKED] ? 3 : 2);
    const Place up = {0, 1, 0};
    tell(0xbedac0, light + ITS_TURN, &way, &up);
    in(light, TURNS) = 0;
    changed(light[IS_LINKED] ? 3 : 2);
    changed(3);
    light[IS_FIXED] = 0;
    in(light, ITS_HIGH) = in(self, HIGH);
    in<float>(light, ITS_NEAR) = 0.1f;
    for (uint32_t r = 0; r < 3; r++) in<Bits>(self, POSE + r * 0x10) = in<Bits>(light, ITS_TURN + r * 0x10);
    in(self, POSE + 0x30) = in(light, TURNS);
    self[IS_SEEN] = 1;
}

// ---- 0xb526b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_carried(uint8_t *self, uint8_t *animal, uint8_t is_shown, uint8_t *from) {   // taken up from where it is, or from where it was in what held it
    g_repeats_zzzzzzc++;
    enum : uint32_t { CARRIED = 0x134, HANDLE = 0x138, OBJECT = 0xc, IS_HELD = 0x14a, PUT_BACK = 0xfc, LET_GO = 0x110, HERD = 0x150, SHOWN = 0x14c, POSE = 0x160, HOLDS = 0xa8, HOLDS_POSE = 0x60 };
    struct Pose { uint32_t all[16]; };
    if (in(in<void *>(self, HANDLE), OBJECT) && self[IS_HELD]) {
        ask(self, PUT_BACK);
        ask(self, LET_GO, 0u);
    }
    refers_to(self, CARRIED, animal);
    in(self, HERD) = tell(0xb9aae0, called<void *>(0x491140), animal);
    Pose &pose = in<Pose>(self, POSE);
    uint8_t *const holds = from ? in<uint8_t *>(from, HOLDS) : nullptr;
    if (holds) pose = in<Pose>(holds, HOLDS_POSE);
    else {
        pose = *of<const Pose *>(0xb448b0, animal);
        const float *const up = (const float *)&pose.all[8];
        float *const place = (float *)&pose.all[12];
        const Exact high = of<Exact>(0xb35e30, animal);   // (from its feet to its middle)
        const float z = kept((Exact)up[2] * high), y = kept((Exact)up[1] * high);
        const Place now = {kept(high * up[0] + place[0]), kept((Exact)y + place[1]), kept((Exact)z + place[2])};
        *(Place *)place = now;
    }
    if (!is_shown) return;
    void *const room = memory(0x120);
    in(self, SHOWN) = room ? tell(0x6c3050, room, 0u, 0u, of(0xb35520, animal)) : 0;
}

// ---- 0xa0d300 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sparks_thrown(uint8_t *self, uint32_t what) {   // four rings of five, each steeper and every other one slower
    g_repeats_zzzzzzc++;
    enum : uint32_t { SPARKS = 0x54, WHERE = 0x5c };
    struct Spark { Spark *next, *prev; void *its; };
    constexpr float STEEPEST = 0.5235988f, LESS = 0.2617994f, ROUND = 1.2566371f, FASTER = 0.15f, SLOWER = 0.05f;
    const auto chance = [] { return called<Exact>(0x475180); };
    float slope = STEEPEST;
    for (int32_t ring = 0; ring < 4; ring++) {
        Exact cosine = slope, sine = slope;
        __asm__("fcos" : "+t"(cosine));
        __asm__("fsin" : "+t"(sine));
        const Place ahead = {kept(cosine), kept(sine), 0}, up = {0, 0, 1};
        Turn its = UNTURNED;
        tell(0xbed970, &its, &ahead, &up);
        its.times = 0;
        const float speed = ring % 2 ? SLOWER : FASTER;
        for (int32_t i = 0; i < 5; i++) {
            Turn own = its;
            turned_about(own, WORLDS_UPRIGHT, kept(chance() * 0.5f - 0.25f));
            const float fast = kept(((chance() * 0.4f - 0.2f) + 1.0f) * speed);
            void *const spark = made_new(0x60, 0xa0bb50, what, own.rows[2], in(self, WHERE), fast);
            Spark *const one = (Spark *)memory(sizeof(Spark));
            if (one) one->its = spark;
            Spark *const all = in<Spark *>(self, SPARKS);
            one->next = all->next;
            all->next->prev = one;
            one->prev = all;
            all->next = one;
            turned_about(its, WORLDS_UPRIGHT, ROUND);
        }
        slope = kept((Exact)slope - LESS);
    }
}

// ---- 0xa18e20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall gull_rests(uint8_t *self, float time) {   // until it goes for somebody, or for what lies there; else straightens itself
    g_repeats_zzzzzzc++;
    enum : uint32_t { WINGS = 0xc4, WINGS_TIME = 0xc8, WINGS_CHANGED = 0xcc, WINGS_BEAT = 0xd4, STATE = 0x68, STEP = 0x6c, STATE_TIME = 0x70, AFTER = 0x120, WENT = 0x134, TEASED = 0x138, WAY = 0xf0, THINGS = 0x1306bcc, THINGS_GONE = 0x1306bd8, SEEKS = 0xf87ea4 };
    enum State : uint32_t { FLIES = 0, RESTS = 0x200, GOES_FOR_THING = 0x201, GOES_FOR_GUEST = 0x202 };
    enum : uint32_t { SPREAD = 2, REACH = 0xf0 };
    constexpr float FAR_OFF = 500, FULL_TURN = 6.28f, FASTER = 4;
    constexpr int32_t MOST = 10, MANY_THINGS = 25;
    const auto becomes = [self](State state) {
        in(self, STATE) = state;
        in(self, STEP) = in(self, STATE_TIME) = 0;
    };
    if (in(self, WINGS) != SPREAD) {
        in(self, WINGS) = SPREAD;
        in(self, WINGS_TIME) = in(self, WINGS_BEAT) = 0;
        self[WINGS_CHANGED] = 1;
    }
    if (in(self, STATE) != RESTS) return;
    if (!in(self, STEP)) {
        if (in<int32_t>(self, TEASED) < in<int32_t>(self, WENT) / 4) {
            struct { uint32_t table, reach, unknown8; void *whose; void *found; uint32_t unknown14; } seeks = {SEEKS, REACH, 0, self, nullptr, 0};
            tell(0x7b5010, people(), &seeks);
            if (seeks.found) {
                refers_to(self, AFTER, seeks.found);
                in(self, TEASED)++;
                becomes(GOES_FOR_GUEST);
                return;
            }
        }
        void *const thing = of<void *>(0x79bef0, (void *)2);
        if (thing && in<int32_t>(self, WENT) < MOST && [] {
                const int32_t many = at<int32_t>(THINGS) - at<int32_t>(THINGS_GONE);
                return called<int32_t>(0x4751e0) % MANY_THINGS < many;
            }()) {
            refers_to(self, AFTER, thing);
            in(self, WENT)++;
            becomes(GOES_FOR_THING);
        } else {
            in<Place>(self, WAY) = {FAR_OFF, 0, 0};
            const Exact angle = called<Exact>(0x475180) * FULL_TURN;
            const float turned = kept(root(angle * angle));
            if (!(turned < 1e-20f)) {
                const Exact to_one = (Exact)1.0f / turned, none = to_one * 0.0f;
                const Place about = {kept(none), kept(angle * to_one), kept(none)};
                tell(0xbfb0b0, self + WAY, &about, turned);
            }
            in(self, STEP) = 1;
        }
    }
    if (in(self, STATE) == RESTS && in(self, STEP) == 1 && !tell<uint8_t>(0xa0f990, self, self + WAY, kept((Exact)time * FASTER))) becomes(FLIES);
}

// ---- 0xb04ae0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall rider_flies(uint8_t *self, const float *times) {   // about the animal that it looks at, leaning no further than it may; ended with it
    g_repeats_zzzzzzc++;
    enum : uint32_t { OWNER_BEFORE = 4, LEAN = 0x28, SLANT = 0x2c, WINDOW = 0x3c, TURN = 0x16c, TURNS = 0x19c, PLACE_AT = 0x1ac, IS_CHANGED = 0x1f0, IS_LINKED = 0x1f3, ANGLE = 0x200, IS_BACK = 0x204, WATCHED = 0x208, HELPS = 0x228 };
    enum : uint32_t { NOW_AT = 0x24c, BEFORE_AT = 0x25c, WAY = 0x26c, IS_FOLLOWED = 0x2d4, IS_FIXED = 0x2dc, SCREENS = 0x12f83f0, SCREEN_ITS = 0xdc, HELP_NUMBER = 8, HELP_TIME = 4 };
    constexpr float FAST = 0.05f, MOST_LEAN = 0.35f;
    uint8_t *const owner = self - OWNER_BEFORE;
    const float time = times[0];
    uint32_t number = 0;
    const auto there = [](Node *node) { return node->next ? node : nullptr; };   // (the last one is nobody)
    for (Node *node = there(in<Node *>(self, HELPS)), *next; node; node = next) {
        next = there(node->next);
        ask(node->value, HELP_NUMBER, number++);
        ask(node->value, HELP_TIME, time);
    }
    uint8_t *const watched = other<ANIMAL>(self, WATCHED);
    if (!watched) {
        of(0x6afc20, in<void *>(at<void *>(SCREENS), SCREEN_ITS));
        deleted(in<void *>(self, WINDOW));
        deleted(owner);
        return;
    }
    if (self[IS_FIXED]) {
        tell(0xb02a00, owner, time);
        return;
    }
    if (self[IS_FOLLOWED]) tell(0xb01c20, owner, time);
    float &angle = in<float>(self, ANGLE);
    const Exact by = (Exact)time * FAST;
    angle = kept(self[IS_BACK] ? by + angle : angle - by);
    uint32_t ahead[4], place[4];
    ahead[3] = place[3] = NO_NUMBER;
    tell(0xb01420, owner, watched, angle, ahead, place);
    const Place up = {0, 1, 0};
    Turn its = UNTURNED;
    tell(0xbedac0, &its, ahead, &up);
    its.times = 0;
    static const uint32_t LEANS[] = {LEAN, SLANT};
    for (const uint32_t which : LEANS) {
        float &lean = in<float>(self, which);
        if (lean < -MOST_LEAN) lean = -MOST_LEAN;
        if (lean > MOST_LEAN) lean = MOST_LEAN;
    }
    turned_about(its, OWN_ACROSS, -in<float>(self, SLANT));
    turned_about(its, OWN_UPRIGHT, in<float>(self, LEAN));
    const auto changed = [self] { in<uint16_t>(self, IS_CHANGED) |= self[IS_LINKED] ? 3 : 2; };
    const Bits &now = *(const Bits *)place;
    in<Bits>(self, PLACE_AT) = now;
    changed();
    for (uint32_t r = 0; r < 3; r++) in<Bits>(self, TURN + r * 0x10) = *(const Bits *)its.rows[r];
    in(self, TURNS) = its.times;
    changed();
    tell(0xb015e0, owner, place, &its);
    in<Bits>(self, BEFORE_AT) = in<Bits>(self, NOW_AT);
    in<Bits>(self, NOW_AT) = now;
    in<Bits>(self, WAY) = *(const Bits *)its.rows[2];
}

// ---- 0x8db050 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall copies_kept_up(struct Copies *all) {   // those of what is gone let go, new ones shown; when there are none, all that stand on the land gone through for them
    g_repeats_zzzzzzc++;
    struct Copy {
        uint32_t place[3], unknownC[2];
        void *of_what;
        uint32_t unknown18[3];
        uint8_t *shown;
        uint32_t refers;
        void *handle;
    };
    static_assert(offsetof(Copy, of_what) == 0x14 && offsetof(Copy, shown) == 0x24 && offsetof(Copy, handle) == 0x2c);
    struct Copies { int32_t many, unknown4; Copy **each; uint32_t unknownC[2]; uint8_t unknown14, is_lit; } &its = *(Copies *)all;
    enum : uint32_t { OBJECT = 0xc, REFERS = 0x28, LOOK = 0x84, LOOK_ITS = 0xc, COLOURS = 0x9c, COLOURS_ITS = 0x48, FLAGS = 0x14, IS_LIT = 1, IS_SHOWN = 2, LAND = 0x1311650, OF_LAND = 90, GRID = 0x54, STANDS = 0x7c, HIGHS = 0x3c };
    if (its.many) {
        for (int32_t i = 0; i < its.many;) {
            Copy *const one = its.each[i];
            void *const of_what = in<void *>(one->of_what, OBJECT);
            if (!of_what) {
                its.many--;
                of(0x8da1b0, one);
                destroyed(one);
                its.each[i] = its.each[its.many];
                continue;
            }
            i++;
            if (in(one->handle, OBJECT)) continue;
            uint8_t *const kind = part_in(of_what, ATTRACTION);
            const uint32_t placed[16] = {ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, ONE, 0, one->place[0], one->place[1], one->place[2], ONE};
            void *const made = of<void *>(0x8277a0, kind);
            tell(0x8826f0, made, 1u);
            refers_to(one, REFERS, made);
            void *const room = memory(0x190);
            one->shown = room ? tell<uint8_t *>(0x86d3a0, room, in(in<void *>(kind, LOOK), LOOK_ITS), in(in<void *>(kind, COLOURS), COLOURS_ITS), 0u, 0u, 0u, 0u, 0u) : nullptr;
            if (!(in(one->shown, FLAGS) & IS_SHOWN)) {
                in(one->shown, FLAGS) |= IS_SHOWN;
                of(0x8656e0, one->shown);
            }
            tell(0x869400, one->shown, placed);
            if (its.is_lit != (in(one->shown, FLAGS) & IS_LIT)) tell(0x861050, one->shown, (uint32_t)its.is_lit);
        }
        return;
    }
    const auto land = [] { return at<void *>(LAND); };
    if (!at(LAND)) {
        made_new(0x98, 0x8d63a0, 0u, 0u, 0u);
        made_known(land());
        tell(0x8d41b0, land(), (uint32_t)OF_LAND, (uint32_t)OF_LAND);
    }
    void *const its_land = land();
    made_known(its_land);
    struct Grid { uint32_t table; uint8_t wide, deep, unknown6[2]; uint32_t unknown8; float left, front, each_wide, each_deep; } *const grid = in<Grid *>(its_land, GRID);
    const float corner[2] = {grid->left, grid->front};
    const float end[2] = {kept((Exact)grid->wide * grid->each_wide + corner[0]), kept((Exact)grid->deep * grid->each_deep + corner[1])};
    float lowest, highest;
    ask(grid, HIGHS, &lowest, &highest);
    uint32_t seen[0x110];
    tell(0x8d9be0, seen, &its, in(its_land, STANDS), corner, end);
    const Place least = {corner[0], lowest, corner[1]}, most = {end[0], kept((Exact)highest + 2.0f), end[1]};
    tell(0x48c5d0, called<void *>(0x44cc40), &least, &most, seen);
    of(0x4882d0, seen);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xae1b40[] = {0x83, 0xec, 0x24, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x44, 0x85, 0xc0, 0xc7, 0x44, 0x24};
REWRITE("RepeatsZZZZZZC::LinesReach", 0xae1b40, first_0xae1b40, (&lines_reach), &g_repeats_zzzzzzc);
static const uint8_t first_0x4c7b40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZC::RiddenBegins", 0x4c7b40, first_0x4c7b40, (&ridden_begins), &g_repeats_zzzzzzc);
static const uint8_t first_0x4c7140[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0x83};
REWRITE("RepeatsZZZZZZC::RiddenSeeks", 0x4c7140, first_0x4c7140, (&ridden_seeks), &g_repeats_zzzzzzc);
static const uint8_t first_0xaf60e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x26, 0xe1, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::JetGoesOn", 0xaf60e0, first_0xaf60e0, (&jet_goes_on), &g_repeats_zzzzzzc);
static const uint8_t first_0x5d9e80[] = {0x51, 0x53, 0x8b, 0xd9, 0xc6, 0x44, 0x24, 0x06, 0x01, 0xe8, 0x42, 0xaa, 0xff, 0xff};
REWRITE("RepeatsZZZZZZC::PieceThere", 0x5d9e80, first_0x5d9e80, (&piece_there), &g_repeats_zzzzzzc);
static const uint8_t first_0x8b6a80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZC::SprayShown", 0x8b6a80, first_0x8b6a80, (&spray_shown), &g_repeats_zzzzzzc);
static const uint8_t first_0x4c7750[] = {0x83, 0xec, 0x10, 0x53, 0x56, 0x8b, 0xd9, 0x8b, 0x43, 0x78, 0x8b, 0x8b, 0xdc, 0x00};
REWRITE("RepeatsZZZZZZC::CarMayGo", 0x4c7750, first_0x4c7750, (&car_may_go), &g_repeats_zzzzzzc);
static const uint8_t first_0x565a60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd0, 0xf1, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::CarTurnsBack", 0x565a60, first_0x565a60, (&car_turns_back), &g_repeats_zzzzzzc);
static const uint8_t first_0x9a05e0[] = {0x6a, 0xff, 0x68, 0xfb, 0xfc, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZC::EffectChosen", 0x9a05e0, first_0x9a05e0, (&effect_chosen), &g_repeats_zzzzzzc);
static const uint8_t first_0x8dfe40[] = {0x6a, 0xff, 0x68, 0xee, 0x81, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZC::FactorsLaidOut", 0x8dfe40, first_0x8dfe40, (&factors_laid_out), &g_repeats_zzzzzzc);
static const uint8_t first_0x72e7c0[] = {0x8a, 0x44, 0x24, 0x04, 0x83, 0xec, 0x10, 0x84, 0xc0, 0x53, 0x56, 0x57, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZC::PathEdgesShown", 0x72e7c0, first_0x72e7c0, (&path_edges_shown), &g_repeats_zzzzzzc);
static const uint8_t first_0xaabdf0[] = {0x83, 0xec, 0x18, 0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x34, 0x8a, 0x47, 0x1c, 0x84};
REWRITE("RepeatsZZZZZZC::WaterSquarePut", 0xaabdf0, first_0xaabdf0, (&water_square_put), &g_repeats_zzzzzzc);
static const uint8_t first_0xb1c290[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x58, 0x18, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::MatesSeek", 0xb1c290, first_0xb1c290, (&mates_seek), &g_repeats_zzzzzzc);
static const uint8_t first_0xb3c980[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x33, 0x3d, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::AnimalStruck", 0xb3c980, first_0xb3c980, (&animal_struck), &g_repeats_zzzzzzc);
static const uint8_t first_0x863c30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x26, 0x1a, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::ShapeSize", 0x863c30, first_0x863c30, (&shape_size), &g_repeats_zzzzzzc);
static const uint8_t first_0x864150[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xc6, 0x1a, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::ShownSize", 0x864150, first_0x864150, (&shown_size), &g_repeats_zzzzzzc);
static const uint8_t first_0x48f640[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x73, 0xec, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::ViewButtonPressed", 0x48f640, first_0x48f640, (&view_button_pressed), &g_repeats_zzzzzzc);
static const uint8_t first_0x75ba90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZC::DrawingGoesOn", 0x75ba90, first_0x75ba90, (&drawing_goes_on), &g_repeats_zzzzzzc);
static const uint8_t first_0xb9c230[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZC::PlotsGrow", 0xb9c230, first_0xb9c230, (&plots_grow), &g_repeats_zzzzzzc);
static const uint8_t first_0x8b1d30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x6e, 0x53, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::TellerBegun", 0x8b1d30, first_0x8b1d30, (&teller_begun), &g_repeats_zzzzzzc);
static const uint8_t first_0xb526b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xbb, 0x5f, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::AnimalCarried", 0xb526b0, first_0xb526b0, (&animal_carried), &g_repeats_zzzzzzc);
static const uint8_t first_0xa0d300[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x1b, 0x9a, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::SparksThrown", 0xa0d300, first_0xa0d300, (&sparks_thrown), &g_repeats_zzzzzzc);
static const uint8_t first_0xa18e20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x53, 0xa2, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::GullRests", 0xa18e20, first_0xa18e20, (&gull_rests), &g_repeats_zzzzzzc);
static const uint8_t first_0xb04ae0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZC::RiderFlies", 0xb04ae0, first_0xb04ae0, (&rider_flies), &g_repeats_zzzzzzc);
static const uint8_t first_0x8db050[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x65, 0x7f, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZC::CopiesKeptUp", 0x8db050, first_0x8db050, (&copies_kept_up), &g_repeats_zzzzzzc);
