// A car's speed on its chain, somebody who walks to a seat of a flat ride and back, an animal at its toy, a guest who asks for an autograph, those who
// scream on a ride, rings where one may go, a rider on a slide, the guest pointed at (tested by tools/equiv/tests/repeats_zzzzzzx.inc).
#include "card_buffers.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "park_sounds.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzx;

struct Spot { float x, y, z; uint32_t none = NO_NUMBER; };

enum : uint32_t { RIDE_OF_TRAIN = 0x6f4 };
bool has_many_ways(void *ride) { return of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, ride))[1] >= 2; }   // (its track can be built for)

// ---- 0x567720 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_kept_moving(uint8_t *self, const float *by, const int32_t *beside) {   // by what its piece of track has: a chain, a lift, a brake, or the other way
    g_repeats_zzzzzzx++;
    enum : uint32_t { TRAIN_AT = 0x44, STATE = 0x60, ALONG = 0x68, SPEED = 0x70, IS_STOPPED = 0xf4, WAY = 0x274, IS_BACK = 0x278, RUNS = 0xd };
    enum : uint32_t { FAST = 0x3a4, SLOW = 0x394, LENGTH = 0xb8, GIVES = 0x128, RATE = 0x194 };
    enum Kind : uint32_t { TURNS = 5, TO_A_PLACE = 7, BACK_AND_ON = 8 };
    const auto train = [self] { return other<TRAIN>(self, TRAIN_AT); };
    const auto ride = [&train] { return in<uint8_t *>(train(), RIDE_OF_TRAIN); };
    const float time = by[0];
    const uint32_t kind = *(const uint32_t *)&by[4];
    const bool to_a_place = kind == TO_A_PLACE && !self[IS_BACK];
    if (!(in<float>(train(), to_a_place ? SLOW : FAST) >= 0)) return;
    if (in(self, STATE) != RUNS || in(self, IS_STOPPED)) return;
    float now = in<float>(self, SPEED);
    if (kind == TURNS || kind == BACK_AND_ON) now = __builtin_fabsf(now);
    float most = in<float>(train(), FAST), least = most;
    Exact gives = in<float>(ride(), GIVES);
    if (gives < 0) gives = (Exact)in<float>(train(), FAST) * 0.25f;
    if (to_a_place) gives = 0, most = least = in<float>(train(), SLOW);
    if (beside[6] > 0) most = kept(most - gives);
    if (beside[7] > 0) least = kept(gives + least);
    if (most < 1.0f) most = 1;
    uint8_t *const its = ride();
    const float rate = has_many_ways(its) ? in<float>(its, RATE) : 4.0f;
    Exact speed = now;
    if (now < most) {
        speed = (Exact)rate * time + now;
        if (speed > most) speed = most;
    } else if (now > least) {
        speed = now - (Exact)rate * time;
        if (speed < least) speed = least;
    }
    in<float>(self, SPEED) = kept(speed);
    if ((kind == TURNS && in(self, WAY) == 1) || (kind == BACK_AND_ON && self[IS_BACK])) in<float>(self, SPEED) = kept(speed * -1.0f);
    if (kind != BACK_AND_ON && !to_a_place) return;
    const auto line = [self] { return of<void *>(0x564420, self); };
    if (!tell<uint8_t>(0x5d7d20, line(), 0u)) return;
    const Exact place = (Exact)by[5] - in<float>(ride(), LENGTH);
    const float end = kept(place), start = kept(place - 2.0f);
    if (!tell<uint8_t>(0x5dbbf0, line(), in(self, ALONG), start, end)) return;
    const float length = kept((Exact)end - start), rest = kept((Exact)end - in<float>(self, ALONG));
    const bool goes_on = in<float>(self, SPEED) >= 0;
    Exact slowed = (Exact)(goes_on ? most : least) / length * rest;
    if (__builtin_fabsl(slowed) < 0.25f) slowed = 0.25f;
    in<float>(self, SPEED) = kept((goes_on ? 1.0f : -1.0f) * slowed);
}

// ---- 0x58d400 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool is_near(const Spot &place, const void *other_place, uint32_t squared_far) {   // (the other place in eax)
    uint32_t function = 0x58cd40, given = (uint32_t)(uintptr_t)&place;
    __asm__ volatile("pushl %[reach]\n\tcall *%%edx" : "+a"(other_place), "+c"(given), "+d"(function) : [reach] "S"(squared_far) : "memory", "cc");
    return (uint8_t)(uintptr_t)other_place != 0;
}
uint8_t __thiscall walked_to_seat(uint8_t *self, uint32_t time) {   // whether they are there
    g_repeats_zzzzzzx++;
    enum : uint32_t { PLACE = 0xa0, WHAT = 0xb4, NEAR_AT = 0xbc, STATE = 0x100, WAY = 0x104, STEP = 0x108, FROM_DOOR = 0x10c, IS_OPEN = 0x114, WALKS = 0x118, WHICH = 0x58, ITS_DESIGN = 0x94, POSE = 0xf0, ENTRANCE = 0x120 };
    enum What : uint32_t { NOTHING, GETS_ON, GETS_OFF, LEAVES = 4, CHANGES };
    enum State : uint32_t { ON_WAY = 1, IN_DOORWAY, TO_DOORWAY, TO_WAY, TO_SEAT, FROM_SEAT, IN_SEAT, OUT_OF_SEAT };
    struct Door { uint32_t which, unknown[3]; uint8_t is_open, unknown11[3]; };
    struct Walks { const Door *doors; uint32_t unknown4, reach; void *ways; uint8_t is_known; };
    struct Seats { uint32_t seat, kept; };
    static constexpr Seats OWN = {0x5316a0, 0x5355b0}, OTHER = {0x531730, 0x5355e0};
    void *const place = of<void *>(0x552780, self);
    if (!place) return true;
    const auto walks = [self]() -> Walks & { return *in<Walks *>(self, WALKS); };
    if (!walks().is_known) of(0x58ee80, &walks());
    const uint32_t what = in(self, WHAT);
    if (!what) return false;
    const auto which = [self] { return ask(self, WHICH); };
    const auto goes = [&](uint32_t state) { in(self, STATE) = state; };
    const auto towards = [&](const void *to) { return tell<uint8_t>(0x58c800, self, time, to) != 0; };
    const auto along = [&](void *way, uint32_t step) {   // to the place at a step of it
        Place its;   // (only the place is asked for)
        const uint32_t own = which();
        return towards(ask<const void *>(way, 0x24, &its, step, own));
    };
    const auto in_door = [&] { return tell<void *>(0x58ecd0, walks().ways, in<int32_t>(self, FROM_DOOR)); };
    const auto seat_of = [&](const Seats &seats) { return tell<void *>(seats.seat, place, which()); };
    const auto design = [](void *seat) { return other<ATTRACTION>(seat, ITS_DESIGN); };
    const auto at_end = [&]() -> bool {   // of the way: on to the door, or the seat
        switch (of(0x58d200, self)) {
        case 0: self[IS_OPEN] = 0; return false;
        case 1: self[IS_OPEN] = 1; return false;
        case 2: return true;
        case 3: break;
        default: return false;
        }
        const uint32_t now = in(self, WHAT);
        if (now != GETS_ON && now != CHANGES) {
            goes(now == GETS_OFF || now == LEAVES ? FROM_SEAT : TO_SEAT);
            return false;
        }
        goes(TO_WAY);
        const Door &door = walks().doors[in<int32_t>(self, WAY)];
        in(self, FROM_DOOR) = door.which;
        in(self, STEP) = 0;
        self[IS_OPEN] = door.is_open;
        if (door.is_open) in(self, STEP) = ask(in_door(), 4);
        return false;
    };
    const auto changed = [&]() -> bool {   // there, or on to the doorway
        const uint32_t now = in(self, WHAT);
        if (now != GETS_ON && now != CHANGES) {
            goes(TO_DOORWAY);
            return false;
        }
        if (now == CHANGES) self[IS_OPEN] = !self[IS_OPEN];
        return true;
    };
    const auto spot = [&](const Seats &seats, auto placed) {   // somewhere by the seat
        const Matrix &pose = in<const Matrix>(design(seat_of(seats)), POSE);
        Spot its;
        its.z = kept(placed(pose, 2)), its.y = kept(placed(pose, 1)), its.x = kept(placed(pose, 0));
        return its;
    };
    constexpr float AWAY = 2.0999999f, BESIDE = 0.800000012f;
    switch (in(self, STATE)) {
    case ON_WAY: {
        void *const way = of<void *>(0x58ecf0, walks().ways);
        return tell(0x58ca20, self, time, way, self + WAY) ? at_end() : false;
    }
    case IN_DOORWAY: {
        if (in<int32_t>(self, FROM_DOOR) >= 0) {
            const uint32_t how = tell(0x58ca20, self, time, in_door(), self + STEP);
            if (how == 1) {
                const uint32_t now = in(self, WHAT);
                if (now != GETS_ON && now != CHANGES) return false;
                Spot here;
                memcpy(&here, self + PLACE, sizeof(Bits));
                Place its;
                const void *const door = tell<const void *>(0x58df20, walks().ways, &its, in(self, NEAR_AT));
                if (!is_near(here, door, walks().reach)) return false;
                if (in(self, WHAT) == CHANGES) self[IS_OPEN] = !self[IS_OPEN];
                return true;
            }
            if (how != 2) return false;
        }
        return changed();
    }
    case TO_DOORWAY:
        if (!along(of<void *>(0x58ecf0, walks().ways), in(self, WAY))) return false;
        goes(ON_WAY);
        return at_end();
    case TO_WAY:
        if (in<int32_t>(self, FROM_DOOR) >= 0 && !along(in_door(), in(self, STEP))) return false;
        goes(IN_DOORWAY);
        return false;
    case TO_SEAT:
        tell(OTHER.kept, place, which());
        if (seat_of(OTHER)) {
            const Spot to = spot(OTHER, [](const Matrix &pose, uint32_t i) { return (((Exact)pose[8 + i] + pose[4 + i]) * 0.0f + ((Exact)pose[i] + pose[i])) + pose[12 + i]; });
            if (!towards(&to)) return false;
        }
        goes(IN_SEAT);
        return false;
    case IN_SEAT:
        if (seat_of(OTHER)) {
            const Spot to = spot(OTHER, [](const Matrix &pose, uint32_t i) {
                const Exact none = ((Exact)pose[8 + i] + pose[4 + i]) * 0.0f, away = (Exact)pose[i] * AWAY;
                return i ? (none - away) + pose[12 + i] : (none + pose[12 + i]) - away;
            });
            if (!towards(&to)) return false;
        }
        return true;
    case FROM_SEAT: {
        tell(OWN.kept, place, which());
        if (seat_of(OWN)) {
            const Spot to = spot(OWN, [](const Matrix &pose, uint32_t i) {
                const Exact none = ((Exact)pose[8 + i] + pose[4 + i]) * 0.0f, away = (Exact)pose[i] + pose[i];
                return i ? (none + away) + pose[12 + i] : (none + pose[12 + i]) + away;
            });
            if (!towards(&to)) return false;
        }
        Spot here;
        memcpy(&here, self + PLACE, sizeof(Bits));
        Walks &its = walks();
        const uint32_t own = which();
        in(self, WAY) = tell(0x58f7e0, &its, &here, own);
        const uint32_t now = in(self, WHAT);
        goes(now == LEAVES ? OUT_OF_SEAT : TO_DOORWAY);
        return now == GETS_OFF;
    }
    case OUT_OF_SEAT: {
        tell(OWN.kept, place, which());
        if (seat_of(OWN)) {
            const Spot to = spot(OWN, [](const Matrix &pose, uint32_t i) {
                const Exact beside = (Exact)pose[4 + i] * 0.0f - (Exact)pose[8 + i] * BESIDE, away = (Exact)pose[i] * AWAY;
                return i ? (beside - away) + pose[12 + i] : (beside + pose[12 + i]) - away;
            });
            if (!towards(&to)) return false;
        }
        Spot entrance;
        memcpy(&entrance, design(seat_of(OWN)) + ENTRANCE, sizeof(Bits));
        Walks &its = walks();
        const uint32_t own = which();
        in(self, WAY) = tell(0x58f7e0, &its, &entrance, own);
        goes(FROM_SEAT);
        return in(self, WHAT) == LEAVES;
    }
    }
    return false;
}

// ---- 0xb31440 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Spot place_begun_at(void *way, const Matrix &pose, bool first_z, bool also_y) {   // where a way begins, in the park (each sum in an order of its own)
    alignas(16) Spot begins;
    alignas(16) uint32_t ahead[4], turned[16];
    ahead[3] = NO_NUMBER;
    tell(0xbcc740, way, 0u, &begins, ahead, 0u, 0u);
    turned[3] = turned[7] = turned[11] = NO_NUMBER;
    tell(0xbed6e0, turned, 0x10f2ea0u, ahead);
    const auto placed = [&](uint32_t i, bool z_first) {
        const Exact x = (Exact)pose[i] * begins.x, y = (Exact)pose[4 + i] * begins.y, z = (Exact)pose[8 + i] * begins.z;
        return kept((z_first ? summed<210>(x, y, z) : summed<21>(x, y, z)) + pose[12 + i]);
    };
    Spot its;
    its.x = placed(0, true), its.z = placed(2, first_z), its.y = also_y ? placed(1, false) : 0;
    return its;
}
void __thiscall at_its_toy(uint8_t *self, uint32_t) {   // an animal that walks there, uses it and goes
    g_repeats_zzzzzzx++;
    enum : uint32_t { STATE = 0x78, WHAT = 0x7c, TOY_AT = 0x80, TOY = 0x13d01dc, GOAL = 0xa0, WAITED = 0x254, IS_LAST = 0xd4, WITH = 0x98 };
    enum State : uint32_t { WALKS = 1, TURNS, USES, GOES, ENDS };
    uint8_t *const toy = other<TOY>(self, TOY_AT);
    const auto ends = [self] { tell(0xb7aad0, self, 0u); };
    if (!toy) return ends();
    const auto animal = [self] { return of<void *>(0xb7a5a0, self); };
    const auto does = [&](void *what) { tell(0xb47380, animal(), what); };
    const auto goes = [self](uint32_t state) { in(self, STATE) = state; };
    const auto walk = [&](uint32_t is_back) {
        void *const its = made_new(0x130, 0xb1f040, 0u, 0u, 0u);
        tell(0xb169a0, its, self + GOAL, is_back, 1u);
        return its;
    };
    const auto cannot = [&] {
        goes(ENDS);
        of(0xb38f30, animal());
    };
    switch (in(self, STATE)) {
    case WALKS: {
        void *const way = tell<void *>(0xb856e0, toy, self + GOAL);
        const Matrix pose = in<const Matrix>(of<void *>(0xb87eb0, toy), 0x60);
        if (!way) return cannot();
        const Spot door = place_begun_at(way, pose, false, true);
        uint8_t *const its = tell<uint8_t *>(0xb7e8a0, (void *)&door, 1.0f);
        its[IS_LAST] = 1;
        does(its);
        return goes(TURNS);
    }
    case TURNS: {
        void *const way = tell<void *>(0xb856e0, toy, self + GOAL);
        const Matrix pose = in<const Matrix>(of<void *>(0xb87eb0, toy), 0x60);
        if (!way) return cannot();
        const Spot door = place_begun_at(way, pose, true, false);
        const Place here = in<const Place>(of<void *>(0xb448b0, animal()), 0x30);
        const float z = kept((Exact)door.z - here.z);
        const Exact x = (Exact)door.x - here.x;
        if (!(x * x + (Exact)z * z < 4.0f)) return cannot();
        does(walk(0));
        return goes(USES);
    }
    case USES: {
        void *const its = animal();
        in(its, WAITED) = 0;
        if (in(self, WHAT) != 1 || tell<uint8_t>(0xb8c070, toy, its)) {
            uint8_t *const use = (uint8_t *)made_new(0xc0, 0xb30780, 0u, 0u, 0u);
            kept_anew(use + WITH, 0xf98f98, self, 0xb2fbc0);
            tell(0xb47380, its, use);
        }
        return goes(GOES);
    }
    case GOES: {
        void *const its = animal();
        tell(0xb88200, toy, its);
        tell(0xb8be80, toy, its);
        does(walk(1));
        return goes(ENDS);
    }
    case ENDS: return ends();
    }
}

// ---- 0x75c3b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void says(uint8_t *guest, uint32_t what) {   // about nothing
    enum : uint32_t { SAYS = 0xe0, REFERENCE = 0x14 };
    call_in_place(in(in<void *>(guest, 0), SAYS), guest, 4 + 2 * REFERENCE, [](uint8_t *given, void *its) {
        in_place::reference_null((uint32_t *)(given + 4 + REFERENCE));
        in_place::reference_null((uint32_t *)(given + 4));
        in(given, 0) = *(const uint32_t *)its;
    }, &what);
}
void __thiscall goes_to_famous_one(uint8_t *self, float time) {   // a guest: there, facing them, for an autograph
    g_repeats_zzzzzzx++;
    enum : uint32_t { WHOM = 0x1c0, FAMOUS = 0x130abd4, TO_FAMOUS = 0x12, DOES = 0x190, STEP = 0x194, MOVE = 0xb8, MOVED_FOR = 0xbc, SPEED = 0x118, POSE = 0x50, PLACE = 0x80, MOVES_LAST = 0xfc35d8 };
    enum : uint32_t { CARRIED = 0x31c, CARRIES = 0x130694c, GLADNESS = 0x40c, EXCITED = 0x41c, NOT_EXCITED = 0x10edbd8, WAITED = 0x1a4, OWN_MOVE = 0x318, STANDS = 0x13c };
    enum Step : uint32_t { LOOKS, WALKS, TURNS, GETS };
    enum Move : uint32_t { WALKING = 0xb, WAITING = 0xc, SIGNED = 0xf0, WHAT_IS_SAID = 0x4c };
    uint8_t *const famous = (uint8_t *)find_interface(in<uint8_t *>(self, WHOM), (const int32_t *)FAMOUS);
    const auto gives_up = [self] { tell(0x7cd220, self, 0u, 0u); };
    const auto step = [self](uint32_t is) { in(self, STEP) = is; };
    const auto is_at = [self](uint32_t is) { return in(self, DOES) == TO_FAMOUS && in(self, STEP) == is; };
    const auto lasts = [self] { return at<const float[1]>(MOVES_LAST)[in(self, MOVE)]; };
    if (!famous || !of<uint8_t>(0x7f8360, famous)) gives_up();
    if (is_at(LOOKS)) {
        const auto square = [](const uint8_t *of_whom) {
            const Bits place = *(const Bits *)(of_whom + PLACE);
            return tell<void *>(0x71b370, map_kept(), &place, 0u);
        };
        void *const own = square(self), *const its = square(famous);
        const auto may_ask = [&] { return tell<uint8_t>(0x7f9110, famous, self) != 0; };
        if (own && own == its) {
            if (in(self, MOVE) != WAITING) {
                if (may_ask()) step(TURNS);
                else in(self, MOVE) = WAITING, in(self, MOVED_FOR) = 0;
            } else if (lasts() < in<float>(self, MOVED_FOR)) {
                if (may_ask()) step(TURNS);
                else gives_up();
            }
        } else if (its) {
            const Bits to = in<const Bits>(famous, PLACE);
            if (tell<uint8_t>(0x7c9e60, self, &to)) step(WALKS);
            else gives_up();
        } else gives_up();
    }
    if (is_at(WALKS)) {
        in(self, MOVE) = WALKING;
        says(self, WHAT_IS_SAID);
        const int32_t how = tell<int32_t>(0x7c4970, self, time);
        if (how > 0 && how <= 2) step(LOOKS);
    }
    if (is_at(TURNS)) {
        in(self, MOVE) = WALKING;
        says(self, WHAT_IS_SAID);
        const Matrix &pose = in<const Matrix>(famous, POSE);
        Place to, faces;
        float *const faced = &faces.x, *const at_it = &to.x;
        for (uint32_t i = 0; i < 3; i++) {
            const Exact right = (Exact)pose[i] * 0.0f;
            const float back = kept((Exact)pose[8 + i] * -1.0f), up = kept((Exact)pose[4 + i] * 0.0f);
            faced[i] = kept((i == 2 ? right + up : (Exact)kept((i ? right : (Exact)kept(right)) + up)) + back);
            at_it[i] = kept((((Exact)pose[4 + i] + pose[i]) * 0.0f + pose[12 + i]) + pose[8 + i]);
        }
        if (!tell<uint8_t>(0x7c2f40, self, &to, &faces, kept((Exact)time * in<float>(self, SPEED)))) {
            in(self, MOVE) = SIGNED;
            in(self, MOVED_FOR) = 0;
            step(GETS);
        }
    }
    if (is_at(GETS) && in<float>(self, MOVED_FOR) > lasts()) {
        void *const carried = other<CARRIES>(self, CARRIED);
        tell(0x784b20, carried, of(0x7f8f90, famous));
        const auto more = [self](uint32_t what, float by) {
            const Exact is = (Exact)in<float>(self, what) + by;
            in<float>(self, what) = is > 1.0f ? 1.0f : kept(is);
        };
        more(GLADNESS, 0.150000006f);
        if (!at(NOT_EXCITED)) more(EXCITED, 0.100000001f);
        tell(0x7cf180, self, famous);
        gives_up();
    }
    if (!in(self, DOES)) {
        in(self, WAITED) = 0;
        ask(self, STANDS);
        in(self, MOVE) = in(self, OWN_MOVE);
        in(self, MOVED_FOR) = 0;
    }
}

// ---- 0x4aae00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void sound_faster(Sound *sound, Exact rate) {   // (and so shorter)
    *(float *)&sound->others[1] = kept(rate);
    field<float>(sound->settings, 0x5c) = kept(rate * *(float *)&sound->others[2]);
    sound->from_start = 0;
    *(float *)&sound->more[3] = kept(*(float *)&sound->more[0] / rate);
}
void __thiscall riders_scream(uint8_t *self, float time) {   // a few of those on a flat ride, the more the faster it goes
    g_repeats_zzzzzzx++;
    enum : uint32_t { QUIET_ONE = 0x418, IS_QUIET = 0x13ce5ec, STATE = 0x354, RUNS = 3, SPEED = 0x234, SCREAMS = 0x404, MANY = 0x410, RIDERS = 0xcc, SHAPE = 0x43c, A_GUEST = 0x130654c, DOES = 0x308, LOOK = 0x121 };
    enum : int32_t { MOST = 3 };
    if (other<IS_QUIET>(self, QUIET_ONE)) return;
    const float speed = in<float>(self, SPEED);
    if (in(self, STATE) != RUNS || speed < 0.600000024f) return;
    Sound **const all = &in<Sound *>(self, SCREAMS);
    int32_t &many = in<int32_t>(self, MANY);
    int32_t left = 0;
    for (int32_t i = 0; i < many; i++) {
        if (all[i]->is_begun) all[left++] = all[i];
        else deleted(all[i]);
    }
    many = left;
    int32_t men = 0, women = 0, riders = 0;
    const Row *const first = in<const Row *>(self, RIDERS);
    if (first->next)
        for (const Row *one = first; one; one = one->next->next ? one->next : nullptr) {
            uint8_t *const rider = of<uint8_t *>(0x4d1840, one->its);
            uint8_t *const guest = rider ? part_in(rider, A_GUEST) : nullptr;
            if (!guest) continue;
            riders++;
            const uint32_t does = in(rider, DOES);
            if (does < 1 || does > 3) continue;
            const float most = speed < 1.0f ? speed : 1.0f;
            if ((Exact)most * 0.100000001f > luck() * time) (guest[LOOK] ? women : men)++;
        }
    if (riders <= many) return;
    const int32_t wanted = men + women > MOST ? (int32_t)MOST : men + women;
    for (int32_t i = many; i < wanted; i++) {
        const auto one_of = [](float among) { return whole(kept(below(kept(luck() * among)))); };
        uint32_t what;
        if (women < luck() * (men + women)) {
            if (men > 1) {
                const int32_t which = one_of(3);
                what = at(which == 1 ? 0x1301390 : which == 2 ? 0x12f9308 : 0x12fd5fc), men = 1;
            } else what = at(one_of(2) == 1 ? 0x130363c : 0x12fa958), men = 0;
        } else if (women > 1) {
            const int32_t which = one_of(3);
            what = at(which == 1 ? 0x12ff704 : which == 2 ? 0x1303dac : 0x12fcd04), women = 1;
        } else what = at(one_of(2) == 1 ? 0x12f9404 : 0x12fc118), women = 0;
        alignas(16) Spot least, most;
        tell(0x865410, in<void *>(self, SHAPE), &least, &most);
        const auto middle = [](float from, float to) { return kept((Exact)kept(((Exact)to - from) * 0.5f) + from); };
        Spot place = {middle(least.x, most.x), middle(least.y, most.y), middle(least.z, most.z)};
        Sound *const scream = sound_made(0x64, 0x47d160, what, &place);
        all[i] = scream;
        {
            Text number, name;
            joined("FlatRideGuestScream", &name.block, *of<const Block *>(0xcd23d0, &number.block, i));
            text_shared(scream->name, name.block);
        }
        heard_from(scream, 2, 80);
        sound_faster(scream, luck() * 0.699999988f + 0.800000012f);
        scream->loudness = 1;
        field<float>(scream->settings, 0x58) = loudness_of(scream->kind, 1);
        sound_begun(scream);
    }
    if (wanted > many) many = wanted;
}

// ---- 0x49e670 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall rings_drawn(const uint8_t *self) {   // above each place where one may go, paler with their height
    g_repeats_zzzzzzx++;
    enum : uint32_t { HOW = 0xc, EACH = 0x14, HIGH = 0x18, HALF = 0x1c, PLACES = 0x20, MANY = 0x28, UP = 0x34, PICTURE = 0x1303cfc, WAY = 0x13d0e34, DRAWN_WITH = 0xac, SHOWS = 0x44 };
    enum How : uint8_t { IS_HIDDEN = 1, GOES_DOWN = 2, BRIGHT_IN_MIDDLE = 4 };
    struct Ring { uint8_t is_shown, unknown1[0xf]; float x, y, z; uint32_t unknown1c, colour, unknown24[3]; };
    struct Corner { float x, y, z; uint32_t colour; float u, v; };
    enum : uint32_t { CORNER_KIND = 0x1201, AS_THREES = 0x40000000 };
    const auto its = [self](uint32_t at) { return *(const float *)(self + at); };
    const auto number = [self](uint32_t at) { return *(const int32_t *)(self + at); };
    if (self[HOW] & IS_HIDDEN) return;
    void *const device = at<void *>(SCREEN);
    const float apart = kept((Exact)its(HIGH) / number(EACH));
    alignas(16) float still[16];
    for (uint32_t i = 0; i < 16; i++) still[i] = i % 5 ? 0 : 1;
    placed_as(device, OF_WORLD, still);
    {
        Found picture;
        void *const found = tell<Found *>(0x403f30, &picture, "WaypointRing", (uint32_t)PICTURE, 1u)->its;
        ask(device, DRAWN_WITH, found, at(WAY));
    }
    const int32_t many = number(MANY), all = number(EACH) * many;
    if (all * 4 <= 0) return;
    void *const vertices = card_vertices((uint32_t)all * 4, CORNER_KIND);
    Corner *corner = card_opened<Corner>(vertices, (uint32_t)all * 4);
    void *const numbers = card_numbers((uint32_t)all * 6);
    uint16_t *to = card_opened<uint16_t>(numbers, (uint32_t)all * 6);
    uint16_t next = 0;
    const Ring *ring = *(const Ring *const *)(self + PLACES);
    for (int32_t shown = 0; shown < many; ring++) {   // (so many that are shown)
        if (!ring->is_shown) continue;
        shown++;
        uint32_t colour = ring->colour;
        float up = kept((Exact)apart * its(UP));
        if (self[HOW] & GOES_DOWN) up = kept((Exact)apart - up);
        for (int32_t k = 0; k < number(EACH); k++) {
            float clear = its(UP);
            if (self[HOW] & BRIGHT_IN_MIDDLE) clear = kept(1.0f - __builtin_fabsl(((Exact)up + up) - its(HIGH)) / its(HIGH));
            else if (k > 0) clear = kept(1.0f - ((Exact)up - apart) / ((Exact)its(HIGH) - apart));
            clear = clear > 0 ? clear : 0;
            clear = clear < 1 ? clear : 1;
            colour = (colour & 0xffffff) | (uint32_t)whole((Exact)clear * 255.0f) << 24;
            for (uint32_t i = 0; i < 4; i++, corner++) {
                const Exact half = its(HALF);
                const bool is_right = i >> 1, is_far = i & 1;
                corner->x = kept((is_right ? half : -half) + ring->x);
                corner->y = kept((Exact)up + ring->y);
                corner->z = kept((is_far ? half : -half) + ring->z);
                corner->colour = colour;
                corner->u = is_right, corner->v = is_far;
            }
            static constexpr uint8_t TWO_THREES[] = {0, 1, 2, 1, 2, 3};
            for (const uint8_t one : TWO_THREES) *to++ = (uint16_t)(next + one);
            next += 4;
            up = kept((Exact)up + apart);
        }
    }
    card_closed(vertices);
    card_closed(numbers);
    void *const made = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, vertices, numbers, AS_THREES, 0, 0, 0, 0, 0, 0);
    ask(device, SHOWS, made);
    card_dropped(vertices);
    card_dropped(numbers);
    if (!--field<uint16_t>(made, 4)) ask(made, 4);
}

// ---- 0x4d4650 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall slides_on(uint8_t *self, float time, uint8_t *piece, float along, const Matrix &pose) {   // somebody in a slide: faster down it, heard when over its edge
    g_repeats_zzzzzzx++;
    enum : uint32_t { TRAIN_AT = 0x40, RIDER_AT = 0x5c, BODY = 0x12f5300, FROM = 0x78, SPEED = 0x7c, UP_BEFORE = 0x80, HEARD_AT = 0x84, NO_PUSH = 0x158, PARTS = 0x40, KIND = 0x94, NOW = 0x48, PLACE = 0xa0 };
    enum : uint32_t { FALLS = 0x12f4ec0, IS_MADE = 0x12f4ed0, FALLS_BY = 0xc11cf5c3 };
    struct Kind { uint32_t unknown[4]; uint32_t family, unknown14, flags, unknown1c[0x12], special; };
    enum : uint32_t { A_TRACK = 3, MAY_JOIN = 0x40, NOT_THIS = 7 };
    constexpr float HEAVY = 50, LEVEL = 0.899999976f;
    if (!(at<uint8_t>(IS_MADE) & 1)) {
        at(IS_MADE) |= 1;
        at<Bits>(FALLS) = {0, FALLS_BY, 0};
    }
    const Place &falls = at<const Place>(FALLS);
    float pull = kept(summed<210>((Exact)falls.x * pose[8], (Exact)falls.y * pose[9], (Exact)falls.z * pose[10]) * HEAVY);
    void *const ride = in<void *>(other<TRAIN>(self, TRAIN_AT), RIDE_OF_TRAIN);
    float &speed = in<float>(self, SPEED);
    if (!has_many_ways(ride) || !in(ride, NO_PUSH)) {
        const Kind &kind = *ask<const Kind *>(piece + PARTS, KIND);
        if ((kind.family == A_TRACK || kind.flags & MAY_JOIN) && kind.special != NOT_THIS && (Exact)along - 4.0f < in<float>(self, FROM) && __builtin_fabsl((Exact)pose[5]) > LEVEL) {
            const Exact rest = (Exact)along - in<float>(self, FROM);
            pull = kept((0.25f - (Exact)speed * speed) / (rest + rest) * 75.0f + pull);
        }
    }
    const Exact presses = __builtin_fabsl(summed<120>((Exact)falls.x * HEAVY * pose[4], (Exact)falls.y * HEAVY * pose[5], (Exact)falls.z * HEAVY * pose[6]));
    if (speed > 1.0f) pull = kept(pull - presses * 0.200000003f);
    const Exact now_at = (pull - (Exact)speed * speed * 0.5f) * 0.0199999996f * time + speed;
    speed = now_at > 10.0f ? 10.0f : kept(now_at);
    if (speed < 0.5f) speed = 0.5f;
    const float up = pose[5];
    if (up > LEVEL && (Exact)time * 0.5f + in<float>(self, UP_BEFORE) < up) {
        const float now = in<float>(times(), NOW);
        if ((Exact)now - in<float>(self, HEARD_AT) > 0.5f) {
            if (luck() < 0.300000012f) {
                static constexpr uint32_t SOUNDS[] = {0x13001d8, 0x12f8ee0, 0x13058e8, 0x12fc8a4};
                const uint32_t what = at(SOUNDS[any() % 4]);
                Sound *sound = nullptr;
                if (void *const room = memory(0x64)) {
                    const float still[3] = {0, 0, 0};
                    Spot place;
                    memcpy(&place, other<BODY>(self, RIDER_AT) + PLACE, sizeof(Bits));
                    sound = tell<Sound *>(0x47d160, room, 0u, 0u, what, &place, still, 0u);
                }
                sound_named(sound, "Slide");
                sound->is_kept = 1;
                sound->is_begun = 1;
                if (!sound->kind) sound->is_single = 1;
                else if (!sound->is_marked) {
                    tell(0xce4770, sound->settings, sound->settings + 0x50);
                    sound->is_marked = 1;
                    sound->from_start = 0;
                }
                heard_from(sound, 5, 50);
                sound->reach = 60;
                const Exact loud = luck() * 0.25f + 0.75f;
                sound->loudness = kept(loud);
                field<float>(sound->settings, 0x58) = at<const uint32_t[1]>(0x12f0168)[sound->kind] ? 0 : kept(loud * at<const float[1]>(0x10edd40)[sound->kind]);
                sound_faster(sound, luck() * 0.150000006f + 0.850000024f);
            }
            in<float>(self, HEARD_AT) = now;
        }
    }
    in<float>(self, UP_BEFORE) = up;
}

// ---- 0xaac670 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __stdcall guest_pointed_at(const float *pointer, uint8_t *found) {   // and which ninth of their square it is over
    g_repeats_zzzzzzx++;
    enum : uint32_t { WHOM = 4, FLAGS = 0x20, NINTH = 0x21, IS_ABOVE = 1, HANDLE = 0xbc, LOOKS_FOR = 0xd, FARTHEST = 0x100000 };
    enum : uint32_t { FLOATS = 0x120, TILE_X = 0x128, TILE_Z = 0x12c, HIGH = 0x138, PLACE_IN = 0x40, ON_A_TILE = 2 };
    const uint8_t *const grid = grid_there();
    void *const page = at<void *>(PAGE);
    const float across = kept(wide(page)), down = kept(high(page)), x = pointer[0], y = pointer[1];
    alignas(16) Spot from, way;
    uint8_t *const camera = camera_now();
    const float at_y = kept(((Exact)y + y - down) / down), at_x = kept(((Exact)x + x - across) / across);
    tell(0xcd79c0, camera, at_x, at_y, &from, &way);
    float away;
    const uint32_t kinds[2] = {LOOKS_FOR, FARTHEST}, also[2] = {0, 0};
    void *const thing = tell<void *>(0x48c300, looker(), &from, &way, &away, kinds, also);
    void *const design = thing ? part_in(thing, ATTRACTION) : nullptr;
    void *const piece = design ? find_interface(in<uint8_t *>(design, HANDLE), (const int32_t *)PLACED) : nullptr;
    void *const stands = piece ? of<void *>(0x849d20, (uint8_t *)piece + 0x40) : nullptr;
    uint8_t *const tile = stands ? of<uint8_t *>(0x7c1e00, stands) : nullptr;
    if (!tile) return false;
    kept_anew(found + WHOM, 0xf72040, tile, 0x7cbf50);
    found[FLAGS] = 0;
    const float deep = kept((Exact)way.z * away);
    const Spot hit = {kept((Exact)way.x * away + from.x), kept((Exact)way.y * away + from.y), kept((Exact)from.z + deep)};
    const int32_t tile_x = in<int32_t>(tile, TILE_X), tile_z = in<int32_t>(tile, TILE_Z);
    if (in(tile, FLOATS) == ON_A_TILE) {
        alignas(16) Spot its;
        tell(0x843c30, tile + PLACE_IN, &its);
        if ((Exact)in<int32_t>(tile, HIGH) + its.y + 2.0f < hit.y) found[FLAGS] |= IS_ABOVE;
    }
    const auto edge = [grid](uint32_t which) { return *(const float *)(grid + which); };
    const float in_x = kept(((Exact)hit.x - edge(LEFT)) / edge(WIDE) - tile_x);
    const Exact in_z = ((Exact)hit.z - edge(FRONT)) / edge(DEEP) - tile_z;
    const auto third = [](Exact is, uint8_t low, uint8_t middle, uint8_t most) { return is < 0.300000012f ? low : is > 0.699999988f ? most : middle; };
    found[NINTH] = (uint8_t)(third(in_z, 6, 3, 0) + third(in_x, 0, 1, 2));
    return true;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x567720[] = {0x83, 0xec, 0x08, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x5c, 0x84, 0xc0, 0x57, 0x75};
REWRITE("RepeatsZZZZZZX::CarKeptMoving", 0x567720, first_0x567720, (&car_kept_moving), &g_repeats_zzzzzzx);
static const uint8_t first_0x58d400[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZX::WalkedToSeat", 0x58d400, first_0x58d400, (&walked_to_seat), &g_repeats_zzzzzzx);
static const uint8_t first_0xb31440[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x92, 0x2d, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZX::AtItsToy", 0xb31440, first_0xb31440, (&at_its_toy), &g_repeats_zzzzzzx);
static const uint8_t first_0x75c3b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x86, 0x04, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZX::GoesToFamousOne", 0x75c3b0, first_0x75c3b0, (&goes_to_famous_one), &g_repeats_zzzzzzx);
static const uint8_t first_0x4aae00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa4, 0x13, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZX::RidersScream", 0x4aae00, first_0x4aae00, (&riders_scream), &g_repeats_zzzzzzx);
static const uint8_t first_0x49e670[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe8, 0xff, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZX::RingsDrawn", 0x49e670, first_0x49e670, (&rings_drawn), &g_repeats_zzzzzzx);
static const uint8_t first_0x4d4650[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x0e, 0x44, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZX::SlidesOn", 0x4d4650, first_0x4d4650, (&slides_on), &g_repeats_zzzzzzx);
static const uint8_t first_0xaac670[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3e, 0x7e, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZZZX::GuestPointedAt", 0xaac670, first_0xaac670, (&guest_pointed_at), &g_repeats_zzzzzzx);
