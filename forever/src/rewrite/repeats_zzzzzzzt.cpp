// The shadows of what stands on the land drawn into the picture that is kept of them, a few at a time; a car held back or let go by a piece of its
// track; an animal that goes up to a thing and does something with it (tested by tools/equiv/tests/repeats_zzzzzzzt.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "game_text.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzt;

// ---- 0x8ed250 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Area { float x0, z0, x1, z1; };
struct Shadowed {   // (one of the things that have a shadow)
    uint8_t is_there, is_away, unknown02[0x4e];
    uint32_t box[12];
    Place least;
    uint32_t unknown8c;
    Place most;
    uint32_t unknown9c;
    void **looks;   // (how it is drawn first)
    uint8_t unknowna4[8], is_marked, is_drawn, unknownae[2];
    uint8_t unknownb0[0x80];
};
static_assert(sizeof(Shadowed) == 0x130 && offsetof(Shadowed, least) == 0x80 && offsetof(Shadowed, most) == 0x90 && offsetof(Shadowed, looks) == 0xa0 && offsetof(Shadowed, is_marked) == 0xac);
class Shadows {
    uint8_t *self;
    void *device;
    bool is_drawing = false;

  public:
    enum At : uint32_t {
        PICTURE = 0xc, IS_WHOLE = 0x11, NEAR_TURN = 0x20, BEFORE = 0x50, FAR_TURN = 0x80, OWN_TURN = 0xb0, TURN_NOW = 0xe0, ALL = 0x118, ALL_MANY = 0x120, EACH_MANY = 0x124, AWAY_MANY = 0x128, IN_ORDER = 0x12c, IS_UNSORTED = 0x134,
        FINENESS = 0x170, IS_ASKED = 0x17c, IS_ASKED_TOO = 0x17d, NEAR_COLOUR = 0x180, FAR_COLOUR = 0x184, STILL_COLOUR = 0x188, MARKED_MANY = 0x18c, CHANGED = 0x190, IS_LATE = 0x1a0, IS_LATER = 0x1a4, TOUCHED = 0x1a8, TOUCHED_FOR = 0x1b8,
        DRAWN_MANY = 0x1bc, DRAWS_BY = 0x1c0
    };
    enum Draws : uint32_t { MORE_BEGINS = 0x34, SHOWS = 0x44, ENDS = 0x50, STATE = 0x90, STATE_SET = 0x94, FILLS = 0xa4, PICTURE_SET = 0xb0, DRAWN_TO = 0xc8 };
    enum Look : uint32_t { LOOK_BEGINS = 4, LOOK_COLOUR = 8, LOOK_ENDS = 0xc };
    enum : int32_t { PENDING_MOST = 1000 };
    Shadows(uint8_t *self, void *device) : self(self), device(device) {}

    Shadowed &thing(int32_t which) const { return in<Shadowed *>(self, ALL)[which]; }
    Area &changed() const { return in<Area>(self, CHANGED); }
    static void turned_as(uint8_t *self, At to, At from) {
        for (uint32_t r = 0; r < 3; r++) in<Bits>(self, to + r * 0x10) = in<Bits>(self, from + r * 0x10);
    }
    void turned_as(At from) const { turned_as(self, TURN_NOW, from); }
    static uint32_t mask_of(uint32_t colour) { return colour == 0 ? 0xff0000 : colour == 1 ? 0xff00 : colour == 2 ? 0xff : 0; }
    static uint32_t bit_of(uint32_t colour) { return colour < 3 ? 1u << colour : 0; }

    void begins() {
        if (is_drawing) return;
        of(0x8e9e40, self);
        is_drawing = true;
    }
    void ends() {
        if (is_drawing) ask(device, ENDS);
        is_drawing = false;
    }
    void look_ends() const {
        if (void *const look = in<void *>(self, DRAWS_BY)) ask(look, LOOK_ENDS);
    }
    void look_begins(const Shadowed &it) const {
        look_ends();
        in<void *>(self, DRAWS_BY) = *it.looks;
        ask(*it.looks, LOOK_BEGINS);
    }
    static void placed(const Shadowed &it) { of(0x8ea3c0, (void *)&it); }

    void those_that_stand(int32_t many) {   // the ones that are not in the picture yet
        enum : uint32_t { PENDING = 0x1337fe8, DRAWN_TOGETHER = 0x8ec9d0, MAIN_COLOURS = 3 };
        int32_t *const pending = (int32_t *)PENDING;
        const uint32_t colour = in(self, STILL_COLOUR);
        int32_t waiting = 0;
        const auto flushed = [&] {
            tell(DRAWN_TOGETHER, thing(pending[0]).looks, pending, waiting, (uint32_t)MAIN_COLOURS, mask_of(colour));
            waiting = 0;
        };
        int32_t i = 0;
        while (in<int32_t>(self, DRAWN_MANY) < many) {
            const auto next = [&] { return in<const int32_t *>(self, IN_ORDER)[i]; };
            const auto is_to_be_drawn = [](const Shadowed &it) { return it.is_there && !it.is_away && !it.is_drawn; };
            while (!is_to_be_drawn(thing(next()))) i++;
            const int32_t which = next();
            Shadowed &it = thing(which);
            if (*it.looks != in<void *>(self, DRAWS_BY)) {
                if (waiting > 0) flushed();
                ends();
                look_begins(it);
                ask(*it.looks, LOOK_COLOUR, bit_of(colour));
            }
            placed(it);
            enum : uint32_t { SHAPE = 0x14, PARTS = 0x18, PART_NAME = 4 };
            uint8_t *const look = (uint8_t *)*it.looks, *const whole_look = look ? look - 4 : nullptr;
            const char *const name = in<const char *>(*in<void **>(in<void *>(whole_look, SHAPE), PARTS), PART_NAME);
            const Text unused(name ? wide_text(name) : no_wide_text());
            begins();
            if (waiting >= PENDING_MOST) flushed();
            pending[waiting] = which;
            it.is_drawn = 1;
            waiting++;
            in<int32_t>(self, DRAWN_MANY)++;
        }
        if (waiting > 0) flushed();
    }

    // what has changed made white again, and what touches it marked
    void changed_cleared(const uint8_t *grid, float wide_land, float deep_land) {
        Area &area = changed();
        const Exact fine = 1.0f / (Exact)(int32_t)(1u << (in(self, FINENESS) & 31));
        const float more_x = kept(fine * wide_land), more_z = kept(fine * deep_land);
        const Exact x0 = (Exact)area.x0 - more_x;
        area.x0 = kept(x0);
        const float z0 = kept((Exact)area.z0 - more_z);
        area.z0 = z0;
        const float x1 = kept((Exact)more_x + area.x1);
        area.x1 = x1;
        const Exact z1 = (Exact)more_z + area.z1;
        const float z1_kept = kept(z1);
        area.z1 = z1_kept;
        const float left = *(const float *)(grid + LEFT), front = *(const float *)(grid + FRONT);
        if (x0 < left) area.x0 = left;
        if (z0 < front) area.z0 = front;
        const Exact right = (Exact)wide_land + left, back = (Exact)deep_land + front;
        if (x1 > right) area.x1 = kept(right);
        if (z1_kept > back) area.z1 = kept(back);
        ask(device, ENDS);
        tell(0x8e6330, self, &area);
        ask(device, MORE_BEGINS);
        white_drawn(area);
        for (int32_t i = 0; i < in<int32_t>(self, EACH_MANY); i++) {
            Shadowed &it = thing(i);
            if (!it.is_there || it.is_away || !(touches(it) || touches_when_turned(it))) continue;
            if (it.is_drawn) it.is_drawn = 0, in<int32_t>(self, DRAWN_MANY)--;
            if (!it.is_marked) it.is_marked = 1, in<int32_t>(self, MARKED_MANY)++;
        }
        turned_as(OWN_TURN);
        area = NOTHING;
        ask(device, ENDS);
        of(0x8e8870, self);
        ask(device, MORE_BEGINS);
    }
    bool touches(const Shadowed &it) const {
        const Area &area = changed();
        return it.least.x <= area.x1 && it.most.x >= area.x0 && it.least.z <= area.z1 && it.most.z >= area.z0;
    }
    bool touches_when_turned(Shadowed &it) const {   // from either light: as it was again afterwards
        uint32_t box[12];
        tell(0x8e62b0, box, it.box);
        const Bits least = *(const Bits *)&it.least, most = *(const Bits *)&it.most;
        bool is_seen = false;
        for (const At light : (const At[]){NEAR_TURN, FAR_TURN}) {
            turned_as(light);
            placed(it);
            if ((is_seen = touches(it))) break;
        }
        *(Bits *)&it.least = least;
        *(Bits *)&it.most = most;
        tell(0x8e62f0, it.box, box);
        return is_seen;
    }
    void white_drawn(const Area &area) const {
        enum : uint32_t { MADE = 0xbec340, CORNERS = 6, PARTS = 0x201, ONCE = 3, OPENED = 8, CLOSED = 0xc, SHAPE_MADE = 0xbe8fe0, TRIANGLES = 3, IN_ORDER_ALL = 0x40000000, NO_SHADE = 0x13d0e34, WHITE = ~0u };
        struct Corner { float x; uint32_t y; float z; uint32_t colour; };
        void *const corners = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))MADE)(CORNERS, PARTS, ONCE);
        if (Corner *const to = ask<Corner *>(corners, OPENED, 0u, (uint32_t)CORNERS, 0u)) {
            const float x0 = area.x0, z0 = area.z0, x1 = area.x1, z1 = area.z1;
            const Corner all[CORNERS] = {{x0, 0, z1, WHITE}, {x1, 0, z1, WHITE}, {x0, 0, z0, WHITE}, {x0, 0, z0, WHITE}, {x1, 0, z1, WHITE}, {x1, 0, z0, WHITE}};
            memcpy(to, all, sizeof all);
        }
        ask(corners, CLOSED);
        void *const shape = ((void *(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))SHAPE_MADE)(TRIANGLES, corners, 0, IN_ORDER_ALL, 0, 0, 0, 0, 0, 0);
        ask(device, PICTURE_SET, in(self, PICTURE), at(NO_SHADE));
        ask(device, SHOWS, shape);
        enum : uint32_t { HOLDERS = 4, SHAPE_GONE = 4, GONE = 0 };
        if (--in<int16_t>(shape, HOLDERS) == 0) ask(shape, SHAPE_GONE);
        if (--in<int16_t>(corners, HOLDERS) == 0) ask(corners, GONE, 1u);
    }

    void those_that_are_marked() {   // drawn once from each of the lights
        enum : uint32_t { DRAWN_ONCE = 0x8ec360, FROM_NEAR = 1, FROM_FAR = 2 };
        if (in<int32_t>(self, MARKED_MANY) <= 0) return;
        const uint32_t nearer = in(self, NEAR_COLOUR), farther = in(self, FAR_COLOUR);
        const auto look_gone = [this] {
            look_ends();
            in<void *>(self, DRAWS_BY) = nullptr;
        };
        look_gone();
        int32_t left = in<int32_t>(self, MARKED_MANY);
        for (int32_t i = 0; in<int32_t>(self, MARKED_MANY) > 0 && left > 0; i++) {
            const int32_t which = in<const int32_t *>(self, IN_ORDER)[i];
            Shadowed &it = thing(which);
            if (!it.is_marked) continue;
            if (*it.looks != in<void *>(self, DRAWS_BY)) {
                ends();
                look_begins(it);
                turned_as(NEAR_TURN);
                ask(*it.looks, LOOK_COLOUR, bit_of(nearer));
                turned_as(FAR_TURN);
                ask(*it.looks, LOOK_COLOUR, bit_of(farther));
            }
            begins();
            turned_as(NEAR_TURN);
            placed(it);
            tell(DRAWN_ONCE, it.looks, which, (uint32_t)FROM_NEAR, mask_of(nearer));
            turned_as(FAR_TURN);
            placed(it);
            tell(DRAWN_ONCE, it.looks, which, (uint32_t)FROM_FAR, mask_of(farther));
            it.is_marked = 0;
            in<int32_t>(self, MARKED_MANY)--;
            left--;
        }
        look_gone();
        turned_as(OWN_TURN);
    }
    static constexpr Area NOTHING = {9999999, 9999999, -9999999, -9999999};
};
Exact above(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v <= r ? r : r + 1.0f;
}
void __fastcall shadows_kept(uint8_t *self) {
    g_repeats_zzzzzzzt++;
    enum : uint32_t { ARE_ON = 0x10ed780, TIMES = 0x1103b6c, DEVICE = 0x13d0db8, SCREENS = 0x1103c58, EFFECT = 0x310, FROM_LIGHT = 0x1c, SORTED = 0x8ea140, AREA_TOUCHED = 0x8e7130 };
    enum Time : uint32_t { FROM = 0x20, NOW = 0x110, MOVED = 0x170, UNTIL = 0x200 };
    using S = Shadows;
    if (!at(ARE_ON)) return;
    tell(0x8e6150, self, at<uint8_t *>(TIMES) + MOVED);
    S::turned_as(self, S::BEFORE, S::TURN_NOW);
    S::turned_as(self, S::TURN_NOW, S::OWN_TURN);
    uint8_t *const time = at<uint8_t *>(TIMES);
    if (self[S::IS_LATER]) {
        in(self, S::IS_LATE) = 1;
        self[S::IS_LATER] = 0;
    }
    if (--in<int32_t>(self, S::TOUCHED_FOR) <= 0) {
        const auto touched = in<uint32_t[4]>(self, S::TOUCHED);
        const uint32_t x0 = touched[0], z0 = touched[1], x1 = touched[2], z1 = touched[3];
        in(self, S::TOUCHED_FOR) = 0;
        tell(AREA_TOUCHED, self, x0, z0, x1, z1, 1u);
        in<Area>(self, S::TOUCHED) = S::NOTHING;
    }
    const int32_t most = in<int32_t>(self, S::ALL_MANY) - in<int32_t>(self, S::AWAY_MANY);
    Exact share = 1;
    if (self[S::IS_WHOLE]) self[S::IS_WHOLE] = 0;
    else share = ((Exact)in<float>(time, NOW) - in<float>(time, FROM)) / ((Exact)in<float>(time, UNTIL) - in<float>(time, FROM));
    int32_t many = whole(kept(above(kept((Exact)most * share))));
    if (many > most) many = most;
    const Area &changed = in<Area>(self, S::CHANGED);
    const bool has_changed = changed.x0 < changed.x1 && changed.z0 < changed.z1;
    if (in<int32_t>(self, S::DRAWN_MANY) >= many && !self[S::IS_ASKED] && !self[S::IS_ASKED_TOO] && !in(self, S::MARKED_MANY) && !has_changed) return;

    void *const device = at<void *>(DEVICE);
    uint32_t usual[16], plain[16];
    ask(device, S::STATE, usual);
    tell(0x84d220, plain, usual);
    plain[0] = 0;
    ask(device, S::STATE_SET, plain);
    const Matrix unmoved = UNMOVED;
    tell(0x4377e0, in<void *>(at<void *>(SCREENS), EFFECT), (uint32_t)FROM_LIGHT, &unmoved);
    if (self[S::IS_UNSORTED]) {
        tell(SORTED, self, in(self, S::IN_ORDER), in(self, S::EACH_MANY));
        self[S::IS_UNSORTED] = 0;
    }
    S shadows(self, device);
    shadows.those_that_stand(many);
    const uint8_t *const grid = grid_there();
    const float wide_land = kept((Exact)grid[ACROSS] * *(const float *)(grid + WIDE)), deep_land = kept((Exact)grid[ALONG] * *(const float *)(grid + DEEP));
    ask(device, S::FILLS, 9u, 0xfu);
    shadows.begins();
    if (has_changed) shadows.changed_cleared(grid, wide_land, deep_land);
    shadows.those_that_are_marked();
    shadows.ends();
    ask(device, S::DRAWN_TO, 0u);
    ask(device, S::STATE_SET, usual);
}

// ---- 0x576d40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool is_linked(uint32_t does) {   // (what a car does that keeps it with others on the track)
    static const uint8_t ALL[] = {0xd, 0x16, 0xf, 0x34, 0xa, 0x37, 0x22, 0x24, 0x3b, 0x3d, 0x2c, 0x28, 0x2d, 0x13, 0x1e, 0x45, 0x46};
    for (const uint8_t one : ALL)
        if (does == one) return true;
    return false;
}
void __thiscall held_back(uint8_t *self, float seconds, uint8_t *car, float *speed) {
    g_repeats_zzzzzzzt++;
    enum Holds : uint32_t { IS_ON = 0, STATE = 4, LEVEL = 8, FASTEST = 0xc, SPEEDS_UP = 0x10, SLOWS = 0x14, OFTEN = 0x18, ON_SLOPES = 0x1c, SLOPE_HOLDS = 0x20, ITS_PIECE = 0x24, HOLDS_FOR = 0x40, LETS_GO = 0x44, IS_TOLD = 0x45, STOOD_FOR = 0x48 };
    enum State : uint32_t { AT_REST, IS_UP, GOES_DOWN, GOES_UP };
    enum ItsCar : uint32_t { DOES = 0x60, CAR_SPEED = 0x70, CAR_FLAGS = 0x11c, HOLDER_STATE = 0x1c4, DESIGN = 0x29c, DOES_NEXT = 0x34, COMES_IN = 0xd, IS_LAST = 0x16, THEN_STOPS = 0x17 };
    enum : uint32_t { TRACK_OF = 0x564420, FRONT_OF = 0x55f590, BACK_OF = 0x5657b0, ON_TRACK = 0x5dbcd0, BESIDE = 0x5daa80, IS_BETWEEN = 0x5dbbf0, NEXT_ONE = 0x5dab20, FAR_FROM = 0x5dbba0, PIECE_KEPT = 0xf35618, KEEPS = 0x4e6410 };
    enum : uint32_t { TRAIN_RIDE = 0x360, IS_DRIVEN = 0x3ab, TRAIN_TIME = 0x3b0, CURVE = 0x40, CURVE_IS = 0x94 };
    if (!self[IS_ON]) return;
    uint8_t *const train = of<uint8_t *>(0x560f80, car);
    const auto track_of_car = [car] { return of<void *>(TRACK_OF, car); };
    void *const track = track_of_car();
    const void *const design = in<const void *>(car, DESIGN);
    const bool is_driven = train[IS_DRIVEN] != 0;
    if (!is_driven) self[IS_TOLD] = 0;
    else if (!self[IS_TOLD]) {
        self[LETS_GO] = car[CAR_FLAGS] & 1;
        self[IS_TOLD] = 1;
    }
    reference(train, TRAIN_RIDE).its<RIDE>();
    const auto its_piece = [self] { return reference(self, ITS_PIECE).its<PIECE>(); };
    uint8_t *const was_on = its_piece();
    kept_anew(self + ITS_PIECE, PIECE_KEPT, of<void *>(0x5610c0, car), KEEPS);
    enum : uint32_t { ROOM_COMING = 0xa8, ROOM = 0xac };
    const float room = in<float>((void *)design, in(car, DOES) == COMES_IN ? ROOM_COMING : ROOM);
    const auto front_of = [](void *one) { return of<Exact>(FRONT_OF, one); };
    const auto back_of = [](void *one) { return of<Exact>(BACK_OF, one); };
    float front = kept(front_of(car) + room);
    tell(ON_TRACK, track_of_car(), &front);
    float back = kept(back_of(car) - room);
    tell(ON_TRACK, track_of_car(), &back);
    const auto state = [self]() -> uint32_t & { return in(self, STATE); };
    const auto is_between = [&](Exact where) { return tell<uint8_t>(IS_BETWEEN, track, kept(where), back, front) != 0; };
    bool may_change = false;
    if (state() != GOES_DOWN && state() != GOES_UP) {
        void *const before = tell<void *>(BESIDE, track, car, 1u), *const after = tell<void *>(BESIDE, track, car, 0u);
        if (in(car, DOES) == COMES_IN) may_change = !(before && is_between(back_of(before))) && !(after && is_between(front_of(after)));
    }
    struct { uint32_t kind; uint8_t is_loose, unknown5[3]; } wanted = {0xf3b800, state() == GOES_DOWN || state() == AT_REST, {}};
    uint8_t *const other = tell<uint8_t *>(NEXT_ONE, track, car, 1u, &wanted);
    float far_off = 0, its_speed = 0;
    if (other) {
        back_of(other);
        far_off = kept(tell<Exact>(FAR_FROM, track, front, kept(back_of(other))));
        if (is_between(back_of(other))) far_off = 0;
        its_speed = in<float>(other, CAR_SPEED);
    }
    const auto curve_of = [](uint8_t *piece) { return ask<uint8_t *>(piece + CURVE, CURVE_IS); };
    if (may_change) {
        const auto changes = [&] {
            if (is_driven) return self[LETS_GO] != (state() == AT_REST);
            const Exact chance = luck();
            if ((Exact)seconds * in<float>(self, OFTEN) > chance && (!other || far_off > 10.0f)) return true;
            if (its_piece() && its_piece() != was_on) {   // on a slope, now and then
                enum : uint32_t { HIGH_AT = 0xbc5be0 };
                const float STEEP = 0.1f;
                uint8_t *const curve = curve_of(its_piece());
                const float from = kept(tell<Exact>(HIGH_AT, curve, 0u, 0u));
                const Exact rises = __builtin_fabsl((Exact)from - tell<Exact>(HIGH_AT, curve, 1u, 0u));
                const float slope = kept(rises);
                if (rises > STEEP) {
                    const bool is_time = luck() < in<float>(self, ON_SLOPES);
                    const Exact holds = (Exact)slope * in<float>(self, SLOPE_HOLDS) * 0.5f + in<float>(self, HOLDS_FOR);
                    in<float>(self, HOLDS_FOR) = kept(holds);
                    if (holds > 1.0f) in<float>(self, HOLDS_FOR) = 1;
                    if (is_time) return true;
                }
            }
            return other && in(other, HOLDER_STATE) == state() && far_off < 10.0f && in<float>(self, FASTEST) > its_speed;
        };
        if (changes()) state() = state() == IS_UP ? GOES_DOWN : GOES_UP;
    }

    const float fastest = kept((is_driven ? 0.75f : 1.0f) * (Exact)in<float>(self, FASTEST)), slows = in<float>(self, SLOWS);
    const auto slowed_by = [speed](Exact less) { *speed = kept((Exact)*speed - less); };
    const auto is_slowed = [&] {
        if (other) {   // no faster than the one before it, the nearer the less
            const auto its_or = [&](Exact its, float alone) { return is_linked(in(other, DOES)) ? its : (Exact)alone; };
            if (far_off <= 0.001) return *speed = 0, true;
            if (far_off < room) {
                const Exact most = its_or(its_speed, 1);
                if (most < *speed) return *speed = kept(most), true;
            } else if (far_off < 1.0f) {
                if (its_or(its_speed < 1.0f ? 1.0f : its_speed, 1) < *speed) return slowed_by((Exact)seconds * slows * 5.0f), true;
            } else if (far_off < 5.0f && its_or((Exact)its_speed + 1.0f, 2) < *speed) return slowed_by((Exact)seconds * slows), true;
        }
        float &holds_for = in<float>(self, HOLDS_FOR);
        if (!(holds_for > 0)) return false;
        const Exact left = (Exact)holds_for - seconds;
        holds_for = kept(left);
        if (left <= 0) holds_for = 0;
        if (!(((Exact)in<float>(self, SLOPE_HOLDS) + 0.25f) * in<float>(self, FASTEST) < *speed)) return false;
        slowed_by((Exact)seconds * slows * 0.5f);
        return true;
    };
    const bool was_slowed = is_slowed();
    if (is_driven && *speed > fastest) slowed_by((Exact)seconds * slows);
    else if (!was_slowed && is_linked(in(car, DOES)) && *speed < fastest) *speed = kept((Exact)seconds * in<float>(self, SPEEDS_UP) + *speed);

    float &stood_for = in<float>(self, STOOD_FOR);
    if (*speed <= 0) {
        *speed = 0;
        const float stood = kept((Exact)seconds + stood_for);
        stood_for = stood;
        // whether it stands where it may be got out of, or the one behind it does
        const auto is_in_the_way = [&](uint8_t *piece) {
            enum Curve : uint32_t { KIND = 0x10, FLAGS = 0x18, USED_AS = 0x64, IS_PLATFORM = 3, IS_LEVEL = 0x40, WAITS_THERE = 7 };
            const uint8_t *const curve = curve_of(piece);
            return (*(const uint32_t *)(curve + KIND) == IS_PLATFORM || (curve[FLAGS] & IS_LEVEL)) && *(const uint32_t *)(curve + USED_AS) != WAITS_THERE;
        };
        const auto stops = [&] {
            const uint32_t does = in(car, DOES);
            if (does == IS_LAST) return other != nullptr;   // (the game asks how far off it is even when there is none: whatever was left there)
            if (does != COMES_IN || !is_driven || stood < 5.0f) return false;
            if (is_in_the_way(its_piece())) return true;
            const auto time = [train] { return in<float>(train, TRAIN_TIME); };
            if (time() > 10.0f && time() < 60.0f && piece_before(its_piece()) && is_in_the_way(piece_before(its_piece()))) return true;
            return time() > 60.0f;
        };
        if (stops()) ask(car, DOES_NEXT, (uint32_t)THEN_STOPS);
    } else stood_for = 0;

    const float SLOWEST = 0.1f;
    Exact moves = (Exact)*speed * SLOWEST;
    if (moves < SLOWEST) moves = SLOWEST;
    float &level = in<float>(self, LEVEL);
    if (state() == GOES_DOWN) {
        const Exact now = (Exact)level - moves * seconds;
        level = kept(now);
        if (now <= 0) level = 0, state() = AT_REST;
    } else if (state() == GOES_UP) {
        const Exact now = moves * seconds + level;
        level = kept(now);
        if (now >= 1.0f) level = 1, state() = IS_UP;
    }
}

// ---- 0xb25e60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact high_at(const uint8_t *grid, float x, float z) {   // how high the land is there, in the square's half where it is
    enum : uint32_t { ONCE_WIDE = 0x1c, ONCE_DEEP = 0x20, HEIGHTS = 0x24 };
    struct Heights { float all[6]; };
    const auto number = [grid](uint32_t which) { return *(const float *)(grid + which); };
    const float along_x = kept(((Exact)x - number(LEFT)) * number(ONCE_WIDE)), along_z = kept(((Exact)z - number(FRONT)) * number(ONCE_DEEP));
    const float from_x = kept(below(along_x)), from_z = kept(below(along_z));
    const int32_t column = whole(from_x), row = whole(from_z), across = grid[ACROSS];
    if (column < 0 || row < 0 || column >= across || row >= grid[ALONG]) return -32768.0f;
    const Exact part_z = (Exact)along_z - from_z, part_x = (Exact)along_x - from_x, both = part_x + part_z;
    const float (&high)[6] = (*(const Heights *const *)(grid + HEIGHTS))[row * across + column].all;
    if (both > 1.0f) return ((both - 1.0f) * high[3] + (1.0f - part_x) * high[2]) + (1.0f - part_z) * high[1];
    return ((1.0f - both) * high[0] + part_x * high[1]) + part_z * high[2];
}
class Player {
    uint8_t *self;
    void *thing;
    uint8_t *animal;

  public:
    enum At : uint32_t { ITS_THING = 0x78, STAGE = 0x94, SEARCHES_AS = 0xa0, THERE = 0xb0, SQUARE = 0xc0, HOW = 0xc4, DOING = 0xc8, IS_SAME_SQUARE = 0xe4, TRIES = 0xe8, STANDS_AT = 0xf0 };
    enum Stage : uint32_t { LOOKS_FOR_IT, GOES_NEAR, IS_NEAR, LEAPS, IS_DONE, IS_OVER, GIVES_UP_WALK, WALKS };
    enum How : uint32_t { SLOWLY, AT_ONCE };
    enum : uint32_t { THING_KIND = 0x13ceabc, POSE_OF = 0xb448b0, PLACE_OF = 0xb567f0, DOES_NEXT = 0xb47380, NEAR_ENOUGH = 0x10f277c, TASK_BY_KIND = 0xb7e830, TASK = 0xb7e8a0, MIND_OF = 0xb44cd0, MODEL_OF = 0xb55b40, IS_TAKEN = 0xb55f90 };
    struct Spot { Place is; uint32_t most = NO_NUMBER; };
    enum : uint32_t { AHEAD_ROW = 0x20, PLACE_ROW = 0x30 };
    Player(uint8_t *self, void *thing, uint8_t *animal) : self(self), thing(thing), animal(animal) {}

    void stage_is(Stage now) const { in(self, STAGE) = now; }
    void tries_again(Stage from) const {
        in(self, STAGE) = from;
        in<int32_t>(self, TRIES)++;
    }
    void ends() const { tell(0xb7aad0, self, 0u); }
    void does(void *what) const { tell(DOES_NEXT, animal, what); }
    void does_kind(uint32_t which, uint8_t how) const { does(((void *(__fastcall *)(uint32_t, uint8_t))TASK_BY_KIND)(which, how)); }
    uint8_t *pose() const { return of<uint8_t *>(POSE_OF, animal); }
    Bits own_place() const { return in<Bits>(pose(), PLACE_ROW); }
    Bits own_ahead() const { return in<Bits>(pose(), AHEAD_ROW); }
    Place there(const void *from = nullptr) const {
        Spot spot;
        tell(PLACE_OF, thing, &spot, from);
        return spot.is;
    }
    bool is_taken() const { return of<uint8_t>(IS_TAKEN, thing) != 0; }
    uint32_t model_flags() const { return in(of<void *>(MODEL_OF, thing), 0x50); }
    static bool is_climbed(uint32_t flags) { return (flags & 4) && (flags & 2); }
    void *mind() const { return in<void *>(of<void *>(MIND_OF, animal), 4); }
    static Cell square_at(const Bits &place) {
        Cell its = {};
        tell(0x8bcc90, grid_there(), place.x, place.z, &its.x, &its.z);
        return its;
    }
    void is_there_now(const Place &it) const { in<Bits>(self, THERE) = *(const Bits *)&it; }
    template <int ORDER> bool has_moved(const Place &it) const {
        const Place &was = in<Place>(self, THERE);
        return root(squared<ORDER>((Exact)it.x - was.x, (Exact)it.y - was.y, (Exact)it.z - was.z)) > at<float>(NEAR_ENOUGH);
    }
    void doing_forgotten() const { reference(self, DOING).let_go(); }

    void looks_for_it() const;
    void goes_near() const;
    void walks_from_there(const Place &from) const;
    void is_near() const;
    void leaps() const;
    void is_done() const;
    void walks() const;
};
void Player::looks_for_it() const {
    enum : uint32_t { HERD = 0x13d0038, HERD_MADE = 0xb79110, ITS_AREA = 0xb354d0, SQUARE_OF = 0xb55fd0, FINDS = 0, LEAVES = 0xc, AREA_IS = 0x18, AREA_HOW = 0x1c, FARTHEST = 0x14 };
    void *const herd = at(HERD) ? at<void *>(HERD) : called<void *>(HERD_MADE);
    uint32_t room[16];
    ask(herd, AREA_IS, tell<uint32_t>(ITS_AREA, animal, room));
    ask(herd, AREA_HOW, 0u);
    Cell &square = in<Cell>(self, SQUARE);
    tell(SQUARE_OF, thing, &square.x, &square.z);
    const Cell on = square_at(own_place());
    tell(PLACE_OF, thing, self + THERE, 0u);
    if (square.x != on.x || square.z != on.z) {
        ask(herd, LEAVES, (uint32_t)square.x, (uint32_t)square.z);
        if (!ask<uint8_t>(herd, FINDS, (uint32_t)on.x, (uint32_t)on.z, (uint32_t)FARTHEST, in(self, SEARCHES_AS), 1u)) return ends();
        if (!is_taken() && is_climbed(model_flags())) {   // one that is jumped at from afar, when it can
            enum : uint32_t { SKILLS_MANY = 8, SKILLS = 0xc, LEAPS_SKILL = 3, IS_BUSY = 0x1d0 };
            void *const its = mind();
            const bool can_leap = in<int32_t>(its, SKILLS_MANY) > (int32_t)LEAPS_SKILL && in<const uint32_t *>(its, SKILLS)[LEAPS_SKILL] != 0;
            if (can_leap && luck() < 0.8f && !animal[IS_BUSY]) {
                in(self, HOW) = SLOWLY;
                stage_is(IS_DONE);
                void *const leap = made_new(0x98, 0xb12e10, 0u, 0u, 0u);
                tell(0xb13680, leap, thing);
                return does(leap);
            }
        }
        self[IS_SAME_SQUARE] = 0;
        void *const walk = of<void *>(0xb7e920, in<void *>(self, SEARCHES_AS));
        does(walk);
        uint8_t to_it[0x1c];
        tell(0xb24850, to_it, walk);
        tell(0xb246c0, self + DOING, to_it);
        of(0x40f730, to_it);
    }
    stage_is(GOES_NEAR);
}
void Player::goes_near() const {
    enum : int32_t { TRIES_MOST = 10 };
    if (in<int32_t>(self, TRIES) > TRIES_MOST) return ends();
    doing_forgotten();
    const Cell on = square_at(own_place());
    const Place spot = there();
    const Cell its = square_at(*(const Bits *)&spot);
    if (on.x == its.x && on.z == its.z) {
        self[IS_SAME_SQUARE] = 0;
        if (!has_moved<12>(spot)) return walks_from_there(spot);
    } else if (!is_taken() && !self[IS_SAME_SQUARE]) {
        const Cell &square = in<Cell>(self, SQUARE);
        if (its.x == square.x && its.z == square.z) return ends();
    }
    tries_again(LOOKS_FOR_IT);
}
void Player::walks_from_there(const Place &from) const {   // to where it can be reached
    is_there_now(from);
    const Bits own = own_place();
    const Place &here = *(const Place *)&own, its = there(&own);
    enum : uint32_t { REACHES = 0xb23a50, LEAPS_FROM = 0xb23a10, CAN_BE_LEAPT_AT = 3 };
    float reach = kept(tell<Exact>(REACHES, self, animal));
    const Exact leaps_from = tell<Exact>(LEAPS_FROM, self, animal);
    const float leap = kept(leaps_from);
    if (!(leaps_from < 0) && (model_flags() & CAN_BE_LEAPT_AT) && !is_climbed(model_flags()) && luck() < 0.8f) {
        in(self, HOW) = AT_ONCE;
        reach = leap;
    }
    Exact z = (Exact)its.z - here.z;
    const float up = kept((Exact)its.y - here.y);
    Place way = {kept((Exact)its.x - here.x), 0, 1};
    if (__builtin_fabsl((Exact)up) == 1.0f) {   // (straight above: the way the animal looks)
        const Place &ahead = in<Place>(pose(), AHEAD_ROW);
        z = -(Exact)ahead.z;
        way.x = -ahead.x;
    }
    const Exact length = root((Exact)way.x * way.x + z * z);
    if (length != 0) {
        const Exact once = 1.0f / length;
        way = {kept(once * way.x), kept(once * 0.0f), kept(z * once)};
    }
    const Exact less_z = (Exact)way.z * reach;
    const float less_y = kept((Exact)way.y * reach), less_x = kept((Exact)way.x * reach);
    Place to;
    to.z = kept((Exact)its.z - less_z);
    to.y = kept((Exact)its.y - less_y);
    to.x = kept((Exact)its.x - less_x);
    to.y = kept(high_at(grid_there(), to.x, to.z));
    in<Bits>(self, STANDS_AT) = *(const Bits *)&to;
    enum : uint32_t { FACES = 0xb1f6e0, IS_CAREFUL = 0xd4 };
    uint8_t *const walk = tell<uint8_t *>(TASK, &to, 0.05f);
    tell(FACES, walk, &way);
    walk[IS_CAREFUL] = 1;
    does(walk);
    stage_is(WALKS);
}
void Player::walks() const {
    const Place spot = there();
    if (has_moved<21>(spot) && !is_taken()) return tries_again(LOOKS_FOR_IT);
    is_there_now(spot);
    const Place &here = in<Place>(pose(), PLACE_ROW), &stands = in<Place>(self, STANDS_AT);
    const float off_x = kept((Exact)here.x - stands.x);
    if (root(squared<21>(off_x, (Exact)here.y - stands.y, (Exact)here.z - stands.z)) > 0.15f) {
        stage_is(GOES_NEAR);
        if (!is_taken()) in<int32_t>(self, TRIES)++;
        return;
    }
    if (is_taken()) {
        enum : uint32_t { WAITS = 0x15 };
        stage_is(LOOKS_FOR_IT);
        return does_kind(WAITS, 1);
    }
    const Place its = there();
    Place way = {kept((Exact)its.x - stands.x), kept((Exact)its.y - stands.y), 1};
    const Exact z = (Exact)its.z - stands.z, length = root(squared<21>(way.x, way.y, z));
    if (length != 0) {
        const Exact once = 1.0f / length;
        way = {kept(once * way.x), kept(once * way.y), kept(z * once)};
    }
    if (void *const turns = ((void *(__fastcall *)(void *, const Place *))0xb2f490)(animal, &way)) does(turns);
    stage_is(IS_NEAR);
}
void Player::is_near() const {
    const Place spot = there();
    if (has_moved<12>(spot)) return tries_again(LOOKS_FOR_IT);
    const Bits own = own_place();
    const Place &here = *(const Place *)&own, its = there(&own);
    const Exact reach = tell<Exact>(0xb23a50, self, animal);
    if (__builtin_fabsl(root(squared<12>((Exact)its.x - here.x, (Exact)its.y - here.y, (Exact)its.z - here.z)) - reach) > 0.15f) return tries_again(GOES_NEAR);
    stage_is(IS_DONE);
    if (in(self, HOW) == AT_ONCE) {
        void *const leap = made_new(0xb0, 0xb14c80, 0u, 0u, 0u);
        tell(0xb14a70, leap, 8u, 9u, 0xau, 5.0f, 1u);
        return does(leap);
    }
    enum : uint32_t { STRENGTH = 0x24, USES = 0xb25c60 };
    const uint32_t strength = in(mind(), STRENGTH);
    const Bits ahead = own_ahead();
    does(((void *(__fastcall *)(void *, const Place *, const Bits *, uint32_t, float))USES)(thing, &spot, &ahead, strength, 1));
}
void Player::leaps() const {
    enum : uint32_t { LEAPT_ON = 0xb589c0 };
    tell(0xb23990, animal, 0.02f);
    const Bits ahead = own_ahead();
    const Place here = in<Place>(pose(), PLACE_ROW);
    const Place to = {here.x, kept((Exact)here.y + 2.0f), here.z};
    tell(LEAPT_ON, thing, &to, &ahead, 1u);
    stage_is(IS_DONE);
}
void Player::is_done() const {   // once more, mostly
    if (in(self, HOW) == AT_ONCE) of(0xb55f70, thing);
    stage_is(luck() < 0.7f && !is_climbed(model_flags()) ? LOOKS_FOR_IT : IS_OVER);
}
void __thiscall plays_with_it(uint8_t *self, uint32_t) {
    g_repeats_zzzzzzzt++;
    void *const thing = reference(self, Player::ITS_THING).its<Player::THING_KIND>();
    if (!thing) return Player(self, nullptr, nullptr).ends();
    const Player player(self, thing, of<uint8_t *>(0xb7a5a0, self));
    switch (in(self, Player::STAGE)) {
    case Player::LOOKS_FOR_IT: return player.looks_for_it();
    case Player::GOES_NEAR: return player.goes_near();
    case Player::IS_NEAR: return player.is_near();
    case Player::LEAPS: return player.leaps();
    case Player::IS_DONE: return player.is_done();
    case Player::IS_OVER: return player.ends();
    case Player::GIVES_UP_WALK: {
        enum : uint32_t { TURNS_AWAY = 0x14 };
        player.doing_forgotten();
        player.does_kind(TURNS_AWAY, 0);
        return player.stage_is(Player::IS_OVER);
    }
    case Player::WALKS: return player.walks();
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8ed250[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x47, 0x89, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZT::ShadowsKept", 0x8ed250, first_0x8ed250, (&shadows_kept), &g_repeats_zzzzzzzt);
static const uint8_t first_0x576d40[] = {0x6a, 0xff, 0x68, 0x18, 0xfc, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZT::HeldBack", 0x576d40, first_0x576d40, (&held_back), &g_repeats_zzzzzzzt);
static const uint8_t first_0xb25e60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x1f, 0x22, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZT::PlaysWithIt", 0xb25e60, first_0xb25e60, (&plays_with_it), &g_repeats_zzzzzzzt);
