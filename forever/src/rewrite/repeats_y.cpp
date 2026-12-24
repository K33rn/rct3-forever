// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): how a guest is getting on, and
// a graph.
#include "exact_math.h"
#include "in_place_call.h"
#include "repeats.h"
#include <stddef.h>

namespace {

volatile long g_repeats_y;

Exact chance() { return ((Exact(__cdecl *)())0x475180)(); }
uint8_t *made_once(uint32_t where, uint32_t maker) {
    uint8_t *const it = at<uint8_t *>(where);
    return it ? it : singleton<uint8_t *>(maker);
}

// ---- how a guest is getting on -------------------------------------------------------------------------------------------------------
// Everything about a guest that goes by itself: what they are doing wears on them or does them good, the weather and what they carry
// too; every fourth time they look at what they need, every eighth they may say so. What they feel goes after what is so, bit by bit.
// Some names are better not given to a guest. Now and then an action of theirs is begun, and the rest waits for the next time.
struct Weather {
    enum : uint32_t { SUNNY = 0, BRIGHT = 1, RAINY = 3 };   // (from that on it rains, or worse)
    uint8_t *const it = made_once(0x1341930, 0x9ead70);
    float warmth() const { return field<float>(it, 0x5c); }
    int32_t kind() const { return field<int32_t>(it, 0x6c); }
};

struct Guest {
    enum : uint32_t {
        PLACE = 0x80, MOVE = 0xb8, MOVE_TIME = 0xbc, SHADED = 0xc7, AGE = 0x120, STATE = 0x190, STEP = 0x194, NAME = 0x1b0, GOAL = 0x1bc, GOAL_HANDLE = 0x1c0, IN_WATER = 0x224, LIKES = 0x278,
        PLACE_AT = 0x2b8, STOOD = 0x2dc, WAITED = 0x2e0, TIMES = 0x2e4, RIDE_FAULT = 0x304, TIME_IN_PARK = 0x310, RIDE_TIMES = 0x314, CARRIED = 0x320, LOOKS = 0x350, LOOKED_AT = 0x358, LOOK_FROM = 0x36c, LOOK_TO = 0x370,
        IS_LEAVING = 0x404, ENERGY = 0x408, HAPPINESS = 0x40c, NAUSEA = 0x410, SUNBURN = 0x414, FELT_ENERGY = 0x418, FELT_HAPPINESS = 0x41c, FELT_NAUSEA = 0x420, FELT_SUNBURN = 0x424,
        FOOD = 0x428, DRINK = 0x42c, TOILET = 0x430, IS_IN_PARK = 0x444, CASH = 0x44c, CASH_ELSEWHERE = 0x468, TIME_LEAVING = 0x494, PAUSE = 0x498, LITTER_TIMES = 0x499, SICK_AFTER = 0x4a0,
        IS_BORED = 0x4a4, ON_THEM = 0x4ac, HAS_TO_GO = 0x4b4, EATEN = 0x4e4, GROUP = 0x4f0, WETNESS = 0x504, POOL_WISH = 0x508, POOL_NEED = 0x50c, SWAM_AT = 0x510, SHOW_TIME = 0x548, SHOW = 0x54c,
        WANTS_CASH = 0x558
    };
    enum : uint32_t { HEADED = 4, QUEUEING = 7, ON_RIDE = 8, ON_BENCH = 0xc, OUTSIDE = 0xd, AT_ENTRANCE = 0xe, WALKING = 0x10, GONE = 0x11, AT_FIREWORKS = 0x13, AT_ENTERTAINER = 0x14, AT_SHOW = 0x15,
                      WATCHES_RIDE = 0x100, SWIMMING = 0x103, IN_JACUZZI = 0x105 };   // (states)
    enum : uint8_t { CHILD = 0, TEENAGER = 1, SPECIAL = 3 };                         // (ages)
    enum : uint32_t { WANTS_FOOD, WANTS_DRINK, WANTS_TOILET, WANTS_UMBRELLA, WANTS_MACHINE, WANTS_FIRST_AID, WANTS_HOME, WANTS_BENCH, WANTS_BIN, WANTS_SUN_BLOCK };   // (told to their group)
    enum : uint32_t { HUNGRY = 4, THIRSTY = 5, TIRED = 2, NEEDS_TOILET = 0xc, GOING_HOME = 0x13, SICK = 0x14, VERY_SICK = 0x15, SHORT_OF_CASH = 0x18 };   // (thoughts)
    enum : uint32_t { FOOD_THING = 1, DRINK_THING = 2, SHADE_THING = 0x60, CAMERA = 0x2000, SUN_BLOCK = 0x10000 };                                 // (things carried)
    static constexpr uint32_t BELONGINGS = 0x130694c, GROUP_PART = 0x1306920, THING_PART = 0x1342768;
    enum : uint32_t { IN_HAND = 0x40 };   // (which of the belongings)
    uint8_t *self;

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    uint8_t *carried() const { return kept_part<BELONGINGS>(self + CARRIED); }
    uint8_t *group() const { return of<uint8_t *>(0x758b10, self); }
    void asks_group(uint32_t what) const { tell(0x758e60, self, what); }
    bool begins(uint32_t action) const { return tell<uint8_t>(0x7c31e0, self, action, 0u) != 0; }
    void looks_away() const { of(0x7cadd0, self); }
    bool has(uint32_t kind) const { return tell<uint8_t>(0x7837d0, carried(), kind, -1) != 0; }
    bool is_visible_walker() const { return its(STATE) == HEADED || its(STATE) == WATCHES_RIDE; }
    bool is_on_paths() const { return its(STATE) == WALKING && (its(STEP) == 1 || its(STEP) == 2 || its(STEP) == 4); }

    void thinks(uint32_t what, uint32_t about = 0) const {   // (about their goal, or nothing)
        struct Thought { uint32_t what; const uint8_t *about; } thought = {what, about ? self + about : nullptr};
        const auto told = [](uint8_t *area, void *context) {
            const Thought &it = *(const Thought *)context;
            uint32_t *const words = (uint32_t *)area;
            in_place::reference_null(words + 6);
            if (it.about) tell(0x4caa70, words + 1, it.about);
            else in_place::reference_null(words + 1);
            words[0] = it.what;
        };
        call_in_place(field<uint32_t>(*(void **)self, 0xe0), self, 0x2c, told, &thought);
    }
    // a want or a feeling more or less: what it came to, before it was rounded
    Exact changes(uint32_t what, Exact by) const {
        const Exact now = its<float>(what) + by;
        its<float>(what) = kept(now);
        return now;
    }
    void rises(uint32_t what, Exact by) const { if (changes(what, by) > 1.0f) its<float>(what) = 1; }
    void falls(uint32_t what, Exact by) const { if (changes(what, -by) < 0) its<float>(what) = 0; }
    void rises_below(uint32_t what, float most, Exact by) const { if (its<float>(what) < most) changes(what, by); }
    bool is_called(const char *name) const {
        Text plain;
        ((void(__fastcall *)(Block *, const void *))0xcd27d0)(&plain.block, self + NAME);
        const Text given(wide_text(name));
        return tell<int32_t>(0xbce970, &plain.block, &given.block) == 0;
    }

    void goes_on() const;
    void at_the_show() const;
    void drips() const;
    void looks_about() const;
    void sees_litter() const;
    bool plays_about() const;
    void minds_the_rain() const;
    void on_a_ride() const;
    void says_what_is_needed() const;
    bool does() const;
    void sits() const;
    bool queues() const;
    bool walks() const;
    void may_go_home() const;
    void swims() const;
    void burns(bool is_wild) const;
    void as_named() const;
    void wears() const;
    bool is_sick() const;
    void eats() const;
    void bites(uint8_t *thing) const;
    void faints() const;
    void as_named_more() const;
    void follows(uint32_t felt, uint32_t what, Exact up, Exact down) const;
    void feels() const;
};

void Guest::at_the_show() const {   // (the longer it lasts, the less they do)
    if (its<uint8_t>(AGE) == SPECIAL || !its(SHOW) || its(STATE) == AT_SHOW) return;
    const uint32_t show = its(SHOW);
    float &since = its<float>(SHOW_TIME);
    const Exact often = show == 3 || show == 2 ? 0.2f : since < 20.0f ? 1.0f / (since * (Exact)1.3f + 4.0f) : 0.03333333507180214f;
    since = kept((Exact)since + 4.0f);
    if (chance() < kept(often * 4.0f)) {
        const bool is_there = is_visible_walker();
        if (group() ? is_there || is_on_paths() : is_there) {
            if (its(SHOW) != 3) {
                begins(0x26), thinks(0x7f);
            } else if (of(0x7caea0, self) && tell<uint8_t>(0x7837d0, of<void *>(0x7caea0, self), +CAMERA, -1)) {
                begins(0x1f);
            }
        }
    }
    if (since >= 5000.0f) its(SHOW_TIME) = 0;
}
void Guest::drips() const {
    int32_t &wetness = its<int32_t>(WETNESS);
    if (wetness <= 0) return;
    if (chance() < kept(1.0f / (5.0f - (Exact)wetness) * 4.0f) && begins(chance() < 0.5f ? 0x39 : 0x38)) {
        const float none[3] = {0, 0, 0};
        const uint32_t drops = tell(0x950e10, at<void *>(0x133a380), 0xfu, 0.1f, 0.5f, 0.1f, 0.1f, 1.0f, 1.0f, 0u, 0.5f, &none[0], 0.3f, 0.5f, 0u, 0.15f, 0x71c9f2cau, 0u, 0u);
        void *const room = memory(0x40);
        tell(0x9d5cb0, at<void *>(0x13417d0), room ? tell(0x9d5de0, room, self, 1.0f, 0u, drops, at<float>(0xfc36a8)) : 0);
        if (wetness > 3) wetness = 3;
    }
    if (chance() < 0.8f) wetness--;
}
void Guest::looks_about() const {
    if (its(LOOKS) == 3 || its(LOOKS) == 6) return;
    const bool may_look = is_visible_walker() || (its(STATE) == QUEUEING && its(STEP) == 2);
    uint8_t *const with = group();
    if (!may_look && !(with && is_on_paths())) {
        if (!with || !field(with, 0xe4)) looks_away();
        return;
    }
    if (its(LOOKS) && (chance() < 0.75f || (its<float>(LOOK_FROM) == 0 && its<float>(LOOK_TO) == 0))) looks_away();
    void *const other = with ? tell<void *>(0x773150, with, self) : nullptr;
    if (its(LOOKS) == 1 && other == field<void *>(its<void *>(LOOKED_AT), 0xc)) looks_away();
    if (other) {
        if (its(LOOKS)) return;
        if (chance() < 0.25f) tell(0x7cf660, self, other, -0.1f);
    }
    if (its(LOOKS) || !(chance() < 0.75f)) return;
    uint8_t *&people = at<uint8_t *>(0x1306cd0);
    if (!people) {
        void *const room = memory(0xe4);
        if (room) tell(0x7b6180, room, 0u);   // (it makes itself known)
    }
    if (void *const seen = tell<void *>(0x7b9aa0, people, self, 0u, 10.0f, 0.5f)) tell(0x7cf660, self, seen, 1.5f);
}
void Guest::sees_litter() const {   // (now and then: the more there is, the worse, but there are four ways to say it)
    if (its(STATE) != ON_BENCH && its(STATE) != HEADED && its(STATE) != WALKING) return;
    if (its<uint8_t>(LITTER_TIMES)++ <= 0x12) return;
    its<uint8_t>(LITTER_TIMES) = 0;
    if (tell<uint8_t>(0x49b610, self + LIKES, 0xfu, 0u) || tell<uint8_t>(0x49b610, self + LIKES, 3u, 0u)) return;
    const int32_t nice = of<int32_t>(0x75ef80, self);
    if (nice <= 0) return;
    changes(HAPPINESS, nice == 1 ? 0.18f : 0.1f);
    thinks(nice == 1 ? 8 : nice == 2 ? 6 : nice == 3 ? 0x10 : 9);
    if (its<float>(HAPPINESS) > 1.0f) its<float>(HAPPINESS) = 1;
}

// `from` to the power of `by` * 25
Exact raised(const volatile double from, Exact by) {   // (worked out as precisely as the game works, not beforehand)
    Exact log, log_two, two_log, whole_part, rest;
    __asm__("fldln2" : "=t"(log_two));
    __asm__("fyl2x" : "=t"(log) : "0"((Exact)from), "u"(log_two) : "st(1)");
    __asm__("fldl2e" : "=t"(two_log));
    const Exact power = log * (by * 25.0f) * two_log;
    __asm__("frndint" : "=t"(whole_part) : "0"(power));
    __asm__("f2xm1" : "=t"(rest) : "0"(power - whole_part));
    Exact all = rest + 1.0f;
    __asm__("fscale" : "+t"(all) : "u"(whole_part));
    return all;
}
bool Guest::plays_about() const {   // (with something carried; whether an action was begun)
    if (its(STATE) != HEADED && its(STATE) != WALKING) return false;
    if (chance() < 0.005 && of<uint8_t>(0x7854e0, carried())) {
        begins(its<uint8_t>(AGE) == CHILD ? 0xab : 0x2c);
        return true;
    }
    uint8_t *const park = made_once(0x1306194, 0x708520);
    const float &crowd = field<float *>(park, 0x60)[field(park, 0x64)];
    const Exact rule = ((Exact(__cdecl *)())0x7e9130)();
    if (chance() < kept(raised(0.2666666852931186, rule / ((Exact)crowd + 1.0f)) * 0.015f)) of(0x785560, carried());
    return false;
}
void Guest::minds_the_rain() const {
    bool may_need_shade = Weather().kind() >= Weather::RAINY;
    if (!may_need_shade && Weather().warmth() > 27.0f) {   // (or the sun is high)
        uint8_t *const sky = at<uint8_t *>(0x1103b6c);
        const float &hour = field<float>(sky, 0x114);
        may_need_shade = ((Exact(__fastcall *)(void *))0x4261d0)(sky) * 0.0416666679084301f < hour && ((Exact(__fastcall *)(void *))0x4261e0)(at<void *>(0x1103b6c)) * 0.0416666679084301f > hour;
    }
    if (!may_need_shade) of(0x7855e0, carried());
    else if (!of<uint8_t>(0x786340, carried()) && Weather().kind() >= Weather::RAINY) asks_group(WANTS_UMBRELLA);
}
void Guest::on_a_ride() const {   // (a long one is no fun)
    uint8_t &times = its<uint8_t>(RIDE_TIMES);
    if (its(STATE) != ON_RIDE) {
        times = 0;
        return;
    }
    if (++times < 0xf) return;
    falls(HAPPINESS, 0.019999999552965164f);
    if (times >= 0x16 && chance() > its<float>(FELT_HAPPINESS)) thinks(its(RIDE_FAULT) == 0x1a ? 0x12 : 0x11, GOAL);
}
void Guest::says_what_is_needed() const {
    if (its(TIMES) & 7 || !its<uint8_t>(IS_IN_PARK) || (its(STATE) != HEADED && its(STATE) != ON_BENCH && its(STATE) != WALKING)) return;
    if (field<int32_t>(carried(), IN_HAND) < 0) {   // (nothing in hand: something to drink, or to eat)
        if (has(DRINK_THING)) tell(0x784640, carried(), +DRINK_THING);
        else if (has(FOOD_THING)) tell(0x784640, carried(), +FOOD_THING);
    }
    uint32_t thoughts[8];
    uint32_t count = 0;
    if (its<uint8_t>(IS_LEAVING)) {
        if (!its<uint8_t>(HAS_TO_GO)) thoughts[count++] = GOING_HOME;
    } else {
        const float energy = its<float>(FELT_ENERGY);
        if (energy <= 0.27000001072883606f || (energy < 0.35f && chance() < 0.03f)) thoughts[count++] = TIRED;
        const auto wants = [&](uint32_t what) { return its<float>(what) < 0.3f || (its<float>(what) < 0.5f && chance() < 0.01f); };
        if (wants(FOOD) && !has(FOOD_THING)) thoughts[count++] = HUNGRY;
        if (wants(DRINK) && !has(DRINK_THING)) thoughts[count++] = THIRSTY;
        if (its<float>(TOILET) > 0.63f) thoughts[count++] = NEEDS_TOILET;
        if (its<float>(FELT_NAUSEA) >= 0.63f) thoughts[count++] = SICK;
        if (!of(0x4a87a0, self) && (its<uint8_t>(WANTS_CASH) || its<int32_t>(CASH) < 1500)) thoughts[count++] = SHORT_OF_CASH;
    }
    if (its<uint8_t>(WANTS_CASH) && tell<int32_t>(0x4cd590, at<void *>(0x12f4e4c), 0xcu) > 0) {   // (there is a machine for it)
        asks_group(WANTS_MACHINE);
        its<uint8_t>(WANTS_CASH) = 0;
        return;
    }
    if (!count) return;
    const volatile double drawn = (double)(chance() * (int32_t)count);
    Exact nearest = drawn;
    __asm__("frndint" : "+t"(nearest));
    const uint32_t what = thoughts[(int32_t)(drawn >= nearest ? nearest : nearest - 1.0f)];
    thinks(what);
    switch (what) {
    case TIRED: asks_group(WANTS_BENCH); break;
    case HUNGRY: asks_group(WANTS_FOOD); break;
    case THIRSTY: asks_group(WANTS_DRINK); break;
    case NEEDS_TOILET: asks_group(WANTS_TOILET); break;
    case SICK: asks_group(WANTS_FIRST_AID); break;
    case SHORT_OF_CASH: asks_group(WANTS_MACHINE); break;
    }
}

void Guest::sits() const {   // (on a bench: it does them good)
    rises_below(ENERGY, 0.9f, 0.08f);
    if (its<float>(DRINK) > 0.019999999552965164f) changes(DRINK, -(Exact)0.01600000075995922f), rises(TOILET, 0.012000000104308128f);
    if (its<float>(NAUSEA) > 0.1f) changes(NAUSEA, -(Exact)0.024000000208616257f);
    if (its<float>(FELT_NAUSEA) > its<float>(NAUSEA)) falls(FELT_NAUSEA, 0.05f);
    if (its(STEP) != 1) return;
    uint8_t *const goal = field<uint8_t *>(its<void *>(GOAL_HANDLE), 0xc);
    void *bench = nullptr;
    if (goal) {
        bench = of<void *>(0x758150, goal);
        uint8_t *const piece = of<uint8_t *>(0x833850, bench);
        if (field(piece, 0x7c) & 4 && !(field(piece, 0x58) & 1)) bench = nullptr;   // (going, or gone)
    }
    if (!bench) {
        tell(0x7cd220, self, 0u, 0u);
        return;
    }
    if (ask<uint8_t>(self, 0x158)) return;
    const bool is_wanted = tell<uint8_t>(0x81ce00, bench, its(PLACE_AT)) != 0;
    const Exact drawn = chance();
    if (is_wanted ? drawn < its<float>(ENERGY) : drawn < its<float>(ENERGY) - (Exact)0.1f) its(MOVE) = 0x47, its(MOVE_TIME) = 0, its(STEP) = 3;   // (they get up)
}
bool Guest::queues() const {
    if (its<float>(WAITED) > 80.0f) {
        falls(HAPPINESS, 0.0015999999595806003f);
        chance();   // (drawn for nothing)
        if (!(its<float>(WAITED) > 500.0f)) return false;
        thinks(0x1f, GOAL);
        if (chance() < 0.3f) {
            begins(0x14);
            return true;
        }
        if (its<float>(WAITED) > 540.0f && its<float>(FELT_HAPPINESS) < 0.2549019753932953f && chance() < 0.03333333507180214f) {
            thinks(0x83, GOAL);
            of(0x7ce720, self);
            tell(0x7cd220, self, 0u, 0u);
        }
    } else if (its<float>(STOOD) > 40.0f && chance() < 0.0010000000474974513f) {
        thinks(0x4d, GOAL);
    }
    return false;
}
void Guest::may_go_home() const {
    if (!its<uint8_t>(IS_IN_PARK)) return;
    const Text none(no_wide_text());
    if (!its<uint8_t>(IS_LEAVING)) {
        float how_likely = 0;
        if (its<float>(FELT_HAPPINESS) < 0.26f) how_likely = 0.05f;
        else if (its<float>(FELT_ENERGY) < 0.2f && its<float>(FELT_HAPPINESS) < 0.5f) how_likely = 0.04f;
        if (!(field<uint8_t>(the_park(), 0x68) & 1) && !of(0x4a87a0, self) && its<int32_t>(CASH) < 500 && (!tell(0x4cd590, at<void *>(0x12f4e4c), 0xcu) || its<int32_t>(CASH_ELSEWHERE) < 1000))
            how_likely = kept((Exact)how_likely + 1.0f);
        const int32_t time = its<int32_t>(TIME_IN_PARK);
        if (time > 1800) how_likely = kept((Exact)how_likely + 0.01f);
        else if (time > 900) how_likely = kept((Exact)how_likely + 0.005f);
        if (chance() < how_likely) of(0x75e740, self);
    }
    if (its<uint8_t>(IS_LEAVING) && its<int32_t>(TIME_LEAVING) > 60) thinks(GOING_HOME);
}
bool Guest::walks() const {
    if (its<float>(ENERGY) > 0.13f) {
        const uint8_t age = its<uint8_t>(AGE);
        falls(ENERGY, age == CHILD ? 0.006f : age == TEENAGER ? 0.008f : 0.01f);
    }
    if (its<float>(DRINK) > 0.019999999552965164f) {
        const float thirst = Weather().warmth() >= 28.0f ? 0.008f : Weather().warmth() >= 25.0f ? 0.0055f : Weather().warmth() >= 21.0f ? 0.004f : 0.003f;
        changes(DRINK, -(Exact)thirst);
        if (is_called("thirsty bob")) changes(DRINK, -(Exact)0.1f);
        if (its<float>(DRINK) < 0) its<float>(DRINK) = 0;
    }
    if (Weather().warmth() >= 27.0f && chance() < 0.1f) {
        begins(0x37);
        return true;
    }
    if (Weather().warmth() <= 11.0f && chance() < 0.1f) {
        begins(0x39);
        return true;
    }
    may_go_home();
    return false;
}
void Guest::swims() const {
    struct { float x, y, z; } const place = {its<float>(PLACE), its<float>(PLACE + 4), its<float>(PLACE + 8)};
    uint8_t *const section = tell<uint8_t *>(0xa9f170, at<void *>(0x13cdfe4), &place);
    uint8_t *const pools = section ? tell<uint8_t *>(0xaa0250, at<void *>(0x13cdfe4), field(section, 0x13c)) : nullptr;
    if (pools) {
        of(0xa887f0, pools);
        field<float>(pools, 0xdc) = kept((Exact)field<float>(pools, 0xdc) + 1.0f);
        switch (((uint32_t(__stdcall *)(float))0xa883a0)(kept(field<float>(pools, 0x50) / (Exact)field<int32_t>(pools, 0x6c)))) {   // (how dirty they are)
        case 0: rises_below(HAPPINESS, 0.7f, 0.0020000000949949026f); break;
        case 1: rises_below(HAPPINESS, 0.7f, 0.0010000000474974513f); break;
        case 2: rises_below(NAUSEA, 1.0f, 0.0010000000474974513f); break;
        case 3: rises_below(NAUSEA, 1.0f, 0.005f); break;
        case 4: rises_below(NAUSEA, 1.0f, 0.04f); break;
        case 5: rises_below(NAUSEA, 1.0f, 0.1f); break;
        }
        if (its(STEP) == 2 && its<uint8_t>(IN_WATER)) falls(ENERGY, 0.013000000268220901f);
        falls(POOL_NEED, 0.1f);
        its(SWAM_AT) = field(made_once(0x1106c54, 0x444090), 0x48);
    }
    if (its(STEP) == 6) rises_below(ENERGY, 0.9f, 0.08f), rises_below(HAPPINESS, 0.8f, 0.01f);
    if (!its<uint8_t>(IN_WATER) || its<uint8_t>(AGE) != CHILD || !(its<float>(TOILET) > 0.9f)) return;
    if (!(chance() < (its<float>(TOILET) - (Exact)0.9f) * 9.999998092651367f * 0.5f)) return;
    its(TOILET) = 0;   // (some children do)
    if (pools) of(0x758370, pools);
    void *cloud;
    {
        const Text path(wide_text("ParticleEffects\\PurpleCloud.frw"));
        cloud = tell<void *>(0x9c5d50, singleton(0x9c5560), &path.block);
    }
    tell(0x9d4e50, cloud, 0u, 0u);
    void *const room = memory(0x40);
    tell(0x9d5cb0, at<void *>(0x13417d0), room ? tell(0x9d5de0, room, self, -0.1f, 1u, cloud, 10.0f) : 0);
}
bool Guest::does() const {   // (whether an action was begun)
    switch (its(STATE)) {
    case ON_BENCH: sits(); break;
    case QUEUEING:
        if (queues()) return true;
        break;
    case HEADED:
    case OUTSIDE:
    case AT_ENTRANCE:
    case WALKING:
        if (walks()) return true;
        break;
    case AT_FIREWORKS: rises(HAPPINESS, 0.05f); break;
    case AT_ENTERTAINER:
        if (its<uint8_t>(IS_BORED)) {
            const float less = kept(changes(HAPPINESS, -(Exact)0.01f));
            its<float>(HAPPINESS) = less > 0 ? less : 0;
        } else {
            rises(HAPPINESS, 0.019999999552965164f);
        }
        break;
    case SWIMMING: swims(); return false;
    case IN_JACUZZI:
        rises_below(ENERGY, 0.9f, 0.08f);
        if (its<float>(HAPPINESS) < 0.8f) changes(HAPPINESS, 0.04f);
        else if (chance() > 0.8f) thinks(0xb8);
        return false;
    default: return false;
    }
    of(0x75e4c0, self);   // (more names)
    return false;
}

void Guest::burns(bool is_wild) const {
    if (!is_wild) return;
    const Weather weather;
    if ((weather.kind() != Weather::SUNNY && weather.kind() != Weather::BRIGHT) || !(weather.warmth() > 20.0f)) return;
    float burn = kept((weather.warmth() - (Exact)20.0f) * (weather.kind() == Weather::SUNNY ? 1.0f : 0.5f)), block = 1;
    const int32_t which = tell<int32_t>(0x783850, carried(), +SUN_BLOCK, -1);
    if (which >= 0) {
        block = field<float>(tell<void *>(0x783750, carried(), which), 0x60);
        if (chance() < 0.01f) tell(0x784320, carried(), which);   // (it is used up)
    } else if (its<float>(FELT_SUNBURN) > 0.3f) {
        const Exact drawn = chance();
        if (drawn + drawn < its<float>(FELT_SUNBURN)) asks_group(WANTS_SUN_BLOCK);
    }
    burn = kept((Exact)burn / block);
    Exact more = burn;
    if (has(SHADE_THING)) more *= 0.2f;
    if (!its<uint8_t>(SHADED)) more *= 0.5f;
    rises(SUNBURN, more * 0.0010000000474974513f);
}
void Guest::as_named() const {
    if (is_called("vomit man")) changes(NAUSEA, 0.2f);
    if (is_called("flameboy")) changes(SUNBURN, 0.3f);
    if (is_called("lobster face")) changes(SUNBURN, 0.15f);
    else if (is_called("slow burner")) changes(SUNBURN, 0.05f);
}
void Guest::wears() const {   // (what they need or feel makes them less happy)
    falls(NAUSEA, 0.008f);
    falls(SUNBURN, 9.999999747378752e-05f);
    const auto sad = [&](bool is_so, Exact by) { if (is_so) changes(HAPPINESS, -by); };
    sad(its<float>(FELT_ENERGY) < 0.2f, 0.008f);
    const auto lacks = [&](uint32_t what) { sad(its<float>(what) < 0.3f, its<float>(what) < 0.1f ? 0.008f : 0.0020000000949949026f); };
    lacks(FOOD), lacks(DRINK);
    sad(its<float>(TOILET) > 0.76f, 0.01f);
    sad(its<float>(FELT_NAUSEA) > 0.5f, 0.008f);
}
bool Guest::is_sick() const {
    if (!(its<float>(NAUSEA) > 0.5f) || !(chance() < (its<float>(FELT_NAUSEA) - (Exact)0.5f) * 0.5f)) return false;
    its<float>(NAUSEA) = kept((Exact)its<float>(NAUSEA) * 0.5f);
    falls(FELT_NAUSEA, 0.11764705926179886f);
    changes(HAPPINESS, -(Exact)0.05f);
    begins(0x2a);
    return true;
}

// ---- what they have in hand: eaten an eighth at a time
struct ThingRef {   // a reference to a thing carried
    uint32_t words[7];
    explicit ThingRef(uint8_t *thing) { tell(0x46d9d0, words, thing); }
    ThingRef(const ThingRef &) = delete;
    ~ThingRef() {
        forget((uint8_t *)words);
        refer((uint8_t *)words, singleton<uint8_t *>(0x805750));
        of(0x40f730, words);
    }
    uint8_t *thing() { return kept_part<Guest::THING_PART>(words + 1); }
};
void Guest::bites(uint8_t *thing) const {
    enum : uint32_t { LEFT_OVER = 0x6c, FILLS = 0x58, QUENCHES = 0x5c, USE = 0xa0, MAKES_SICK = 0x9c };
    asks_group(WANTS_BENCH);
    float share = 0.125f;
    const Exact eaten = changes(EATEN, 0.125f);
    if (eaten > 1.0f) {   // (all of it: what is left over is in hand now, or nothing)
        share = kept(0.125f - (eaten - 1.0f));
        uint8_t *const left_over = kept_part<THING_PART>(thing + LEFT_OVER);
        tell(0x783e40, carried(), field(carried(), IN_HAND), left_over);
        field<int32_t>(carried(), IN_HAND) = -1;
        its<float>(EATEN) = 0;
        if (field<uint8_t>(thing, MAKES_SICK)) its<float>(SICK_AFTER) = 10;
        uint8_t *const rest = kept_part<THING_PART>(thing + LEFT_OVER);
        if (rest && field<uint8_t>(field<void *>(rest, USE), 0x28) & 4) asks_group(WANTS_BIN);
    }
    tell(0x784dd0, carried(), field(carried(), IN_HAND));
    const auto takes = [&](uint32_t what, uint32_t how_much) {
        const Exact now = changes(what, field<float>(thing, how_much) * (Exact)share);
        if (now > 1.0f) its<float>(what) = 1;
        else if (now < 0) its<float>(what) = 0;
    };
    takes(FOOD, FILLS), takes(DRINK, QUENCHES);
    if (field<float>(thing, FILLS) > 0) rises(TOILET, field<float>(thing, FILLS) * (Exact)share * 0.2f);
}
void Guest::eats() const {
    if (field<int32_t>(carried(), IN_HAND) < 0 || its(STATE) == ON_RIDE) return;
    if (!tell<void *>(0x783750, carried(), field(carried(), IN_HAND))) return;
    ThingRef held(tell<uint8_t *>(0x783750, carried(), field(carried(), IN_HAND)));
    uint8_t *const thing = held.thing();
    uint8_t *const use = thing ? field<uint8_t *>(thing, 0xa0) : nullptr;
    if (use && field<uint8_t>(use, 0x28) & 3) {
        bites(thing);
        return;
    }
    if (!use) tell(0x783e40, carried(), field(carried(), IN_HAND), 0u);
    field<int32_t>(carried(), IN_HAND) = -1;
    its<float>(EATEN) = 0;
}

void Guest::faints() const {   // (what a bad meal does, once its time is over)
    if (!(its<float>(SICK_AFTER) < 0)) return;
    const auto less = [&](uint32_t what, Exact by) {
        const float now = kept(changes(what, -by));
        its<float>(what) = now > 0 ? now : 0;
    };
    less(ENERGY, 0.2f), less(HAPPINESS, 0.2f), rises(NAUSEA, 0.82f);
    if (!at(0x10edbd8)) less(FELT_ENERGY, 0.1f), less(FELT_HAPPINESS, 0.1f), rises(FELT_NAUSEA, 0.5f);
    its(SICK_AFTER) = 0;
}
void Guest::as_named_more() const {
    if (is_called("happy camper") && its<float>(HAPPINESS) < 0.9f) changes(HAPPINESS, 0.1f);
    else if (is_called("sad panda") && its<float>(HAPPINESS) > 0.1f) changes(HAPPINESS, -(Exact)0.1f);
    else if (is_called("make like a tree")) of(0x75e740, self);
}
void Guest::follows(uint32_t felt, uint32_t what, Exact up, Exact down) const {   // what they feel, on its way to what is so
    const float to = its<float>(what);
    if (to > its<float>(felt)) {
        if (changes(felt, up) > to) its<float>(felt) = to;
    } else if (changes(felt, -down) < to) {
        its<float>(felt) = to;
    }
}
void Guest::feels() const {
    if (at(0x10edbd8)) return;
    const bool is_rested = its<float>(ENERGY) > its<float>(FELT_ENERGY);
    follows(FELT_ENERGY, ENERGY, 0.01600000075995922f, 0.008f);
    if (is_rested && its<float>(FELT_ENERGY) > 0.5f) its<float>(FELT_ENERGY) = 0.5f;
    if (!is_rested && its<float>(FELT_ENERGY) < 0.125f) its<float>(FELT_ENERGY) = 0.125f;
    if (its<float>(HAPPINESS) < 0) its<float>(HAPPINESS) = 0;
    follows(FELT_HAPPINESS, HAPPINESS, 0.01600000075995922f, 0.01600000075995922f);
    follows(FELT_NAUSEA, NAUSEA, 0.06f, 0.01600000075995922f);
    if (its<float>(SUNBURN) < 0) its<float>(SUNBURN) = 0;
    else if (its<float>(SUNBURN) > 1.0f) its<float>(SUNBURN) = 1;
    follows(FELT_SUNBURN, SUNBURN, 0.01600000075995922f, 0.01f);
}

void Guest::goes_on() const {
    void *&on_them = its<void *>(ON_THEM);
    if (on_them && its(STATE) != GONE) ask(on_them, 0, 1u), on_them = nullptr;
    if (its<uint8_t>(IS_IN_PARK)) its(TIME_IN_PARK)++;
    if (!(field<uint8_t>(made_once(0x1306194, 0x708520), 0x5c) & 1)) {   // (the park is closed)
        part_of(self + GROUP, GROUP_PART);
        if (its(STATE) != AT_ENTRANCE) its<uint8_t>(HAS_TO_GO) = 1, asks_group(WANTS_HOME);
    }
    if (its(STATE) != SWIMMING) its<float>(POOL_NEED) = kept(its<float>(POOL_WISH) * (Exact)0.01f + its<float>(POOL_NEED));
    at_the_show();
    drips();
    looks_about();
    if (its(STATE) == 2) of(0x786340, carried());
    if (!(++its(TIMES) & 3)) {
        if (its<uint8_t>(PAUSE)) its<uint8_t>(PAUSE)--;
        sees_litter();
        if (plays_about()) return;
        minds_the_rain();
        on_a_ride();
        says_what_is_needed();
        if (its<float>(FELT_NAUSEA) >= 0.78f) thinks(VERY_SICK);
        else if (its<float>(FELT_NAUSEA) >= 0.55f) thinks(SICK);
        if (has_object(self + GROUP)) {
            of(0x773ad0, group());
            if (its(STATE) == HEADED && its<uint8_t>(AGE) != SPECIAL) of(0x760810, self);
        }
        if (does()) return;
        changes(HAPPINESS, its<float>(HAPPINESS) > 0.5f ? -(Exact)0.004f : (Exact)0.004f);   // (it passes)
        const auto is_wild = [] {
            if (!at<uint8_t>(0x130ac24)) of(0x80a7f0, (void *)0x130ac28);   // (found out once)
            return (at<uint8_t>(0x130ac28) & 1) != 0;
        };
        burns(is_wild());
        as_named();
        wears();
        if (its<float>(FELT_SUNBURN) > 0.5f && is_wild()) changes(HAPPINESS, -(Exact)0.0010000000474974513f);
        if (is_sick()) return;
    }
    eats();
    faints();
    as_named_more();
    feels();
    of(0x75e0d0, self);
    if (its(STATE) != ON_RIDE) ask(self, 0x140, 0u, 0u);
}
void __fastcall guest_goes_on(uint8_t *self) {
    g_repeats_y++;
    Guest{self}.goes_on();
}

// ---- a graph -------------------------------------------------------------------------------------------------------------------------
// What the park's (or a ride's) records are drawn as: its frame with eight lines across, a tick and a name for each record that can be
// shown, a line for each that is chosen, the latest at the right, and what the numbers beside it are, for the one chosen last.
struct Records {   // a number of values, the newest at `first`, going round
    float *values;
    int32_t first, room, count;
    uint8_t is_never_below;
    float operator[](int32_t back) const { return values[(first + back) % room]; }
};
struct Point { float x, y; };
struct Box { float left, top, right, bottom; };

struct Graph {
    enum : uint32_t { PARENT = 0x3c, AREA = 0x7c, OPACITY = 0xc4, CAN_SHOW = 0xd8, CHOSEN = 0xdc, OF = 0xe0, BUTTONS = 0xe4, ORDERS = 0xe8, WAS_LAST = 0xec, LAST_ORDER = 0xf0, COUNT = 0xf4, SHOWS = 0xf8, SHOWED = 0xfc, NUMBERS = 0x100 };
    enum Kind : uint32_t { PLAIN, MONEY, PERCENT, IN_UNITS, WARMTH };
    enum : uint32_t { GREY = 0x7f7f7f, WHITE = 0xffffff, BLACK = 0 };
    static constexpr int32_t NUMBERED = 5;
    uint8_t *self, *renderer = nullptr;
    int32_t last = -1;   // (the button pressed last)
    float *font = nullptr;
    float size = 0, above = 0, below = 0;   // (of the letters, and of a line of them)
    float height = 0;
    Box plot = {};
    float high_line = 0, low_line = 0;      // (the first and the last line across)
    float steps = 0, back = 0, by_step = 0, down_by_step = 0, tall = 0;
    int32_t step_count = 0, longest = 0;
    uint32_t grey = 0;
    // of the one shown with its numbers
    uint32_t main = 0, main_colour = 0xff000000, main_unit = 0;
    Kind main_kind = PLAIN;
    float main_scale = 0.005f, main_middle = 0.5f;
    int32_t legends = 0, seen = 0, which = -1;

    explicit Graph(uint8_t *graph) : self(graph) {}
    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    uint8_t *button(int32_t i) const { return its<uint8_t **>(BUTTONS)[i]; }
    int32_t &order(int32_t i) const { return its<int32_t *>(ORDERS)[i]; }
    int32_t count() const { return its<int32_t>(COUNT); }
    uint32_t colour(float full, uint32_t rgb) const {
        Exact opacity = its<float>(OPACITY);
        if (void *const parent = its<void *>(PARENT)) opacity *= ((Exact(__fastcall *)(void *))0x484c70)(parent);
        return (uint32_t)whole(opacity * full) << 24 | rgb;
    }
    Point *lines(const Box &within, uint32_t points, const uint32_t &in) const { return tell<Point *>(0x695e80, renderer, &within, points, &in); }
    void line(const Box &within, Point from, Point to, const uint32_t &in) const {
        if (Point *const p = lines(within, 2, in)) p[0] = from, p[1] = to;
    }
    static int32_t down(float v) { return whole(::below(v)); }

    void orders_buttons();
    void measures();
    void chooses() const;
    void frame();
    Exact across(int32_t i, int32_t of, float share) const { return (i * (Exact)low_line + (of - i) * (Exact)high_line) * share; }
    void legend(uint32_t colour);
    const Records *records(uint32_t what, Kind &kind, uint32_t &unit, const Records *&scaled_as) const;
    void draws(uint32_t what);
    void ticks() const;
    void numbers() const;
    float across_at(int32_t i) const { return kept(i * (Exact)back / steps + plot.right); }
    struct Size { float wide, high; };
    Size measured(const Block &text) const {
        Size its_size;
        tell(0x692710, renderer, &its_size, &text, font, size, size, 0u);
        return its_size;
    }
    void named(const Block &text, const Size &room, float x, const uint32_t &in) const;
    void mark(float x) const;
    void dates(const uint32_t &black) const;
    void times(const uint32_t &black) const;
    void drawn();
};

void Graph::orders_buttons() {   // (which was pressed after which)
    int32_t &highest = its<int32_t>(LAST_ORDER);
    for (int32_t i = 0; i < count(); i++) {
        if (field(button(i), 0x140) & *field<uint32_t *>(button(i), 0x13c)) {
            if (order(i) == -1) order(i) = ++highest;
        } else if (const int32_t was = order(i); was != -1) {
            if (--highest >= 0)
                for (int32_t j = 0; j < count(); j++)
                    if (j != i && order(j) > was) order(j)--;
            order(i) = -1;
        }
        if (last == -1 ? order(i) != -1 : order(i) > order(last)) last = i;
    }
    int32_t &before = its<int32_t>(WAS_LAST);
    if (before != last) {
        enum : uint32_t { TEXT_COLOUR = 0xfc };
        if (before >= 0) field(button(before), TEXT_COLOUR) = 0xff000000;
        if (last >= 0) field(button(last), TEXT_COLOUR) = at(0x10eea60);
    }
    before = last;
}
void Graph::measures() {
    font = at<float *>(0x13037e0), size = at<float>(0x1302bd8);
    above = kept((Exact)size * font[1]), below = kept((Exact)size * font[2]);
    plot.left = kept((Exact)size * 8.5f);
    const float wide = kept((Exact)size * 3.0f);
    uint8_t *&the_renderer = at<uint8_t *>(0x12f84c8);
    if (!the_renderer) {
        void *const room = memory(0x38);
        if (room) of(0x699ea0, room);   // (it makes itself known)
    }
    const Box &area = its<Box>(AREA);
    height = kept((Exact)area.bottom - area.top);
    plot.top = (float)((count() >> 1) * 14 + 44);
    renderer = the_renderer;
    const float line = kept((Exact)below + above);
    plot.bottom = kept((Exact)height - 5.0f - line - 5.0f);
    plot.right = kept((Exact)area.right - area.left - 5.0f - wide * (Exact)0.5f);
    const Exact room = (Exact)plot.right - plot.left;
    step_count = down(its(OF) ? kept(room * 0.5f) : kept(room / wide * 4.0f));
    const Exact to_left = (Exact)plot.left - plot.right;
    back = kept(to_left);
    steps = (float)step_count;
    const Exact each = 1.0f / (Exact)steps;
    down_by_step = kept(each * 0.0f), by_step = kept(each * to_left);   // (they go back, and no further down)
    tall = kept((Exact)plot.bottom - plot.top);
    const Exact half = (Exact)line * 0.5f;
    high_line = kept((Exact)plot.top - half + below), low_line = kept((Exact)plot.bottom + half - above);
}
void Graph::chooses() const {   // (what has just been asked for, or what still is shown: the highest of it)
    const uint32_t shows = its(SHOWS), added = shows & ~its(SHOWED);
    if (added) its(CHOSEN) = added;
    else if (!(its(CHOSEN) & shows)) its(CHOSEN) = shows;
    const int32_t chosen = its<int32_t>(CHOSEN);
    int32_t under = chosen >> 1;
    for (int32_t by = 1; by < 32; by *= 2) under |= under >> by;
    its(SHOWED) = shows, its(CHOSEN) = chosen & ~under;
}
void Graph::frame() {
    const uint32_t ground = colour(127.5f, WHITE);
    tell(0x694e90, renderer, &plot, &ground);
    grey = colour(255.0f, GREY);
    for (int32_t i = 0; i <= 8; i++) {
        if (Point *const p = lines(plot, 2, grey)) {
            const float y = kept(across(i, 8, 0.125f) + ((Exact)above - below) * 0.5f);
            p[0] = {plot.left, y}, p[1] = {plot.right, y};
        }
    }
}
void Graph::legend(uint32_t in) {   // (a tick beside its button, in two columns)
    float x = 5;
    if (legends >= (count() + 1) / 2) {
        const Box &area = its<Box>(AREA);
        const float middle = kept(((Exact)area.right - area.left) * 0.5f - 40.0f);
        x = 185.0f < middle ? middle : 185.0f;
    }
    uint8_t *const beside = button(seen);
    const float y = kept(((Exact)field<float>(beside, 0x88) + field<float>(beside, 0x80)) * 0.5f);
    const Box within = {x, kept((Exact)y - 8.0f), kept((Exact)x + 10.0f), kept((Exact)y + 8.0f)};
    if (Point *const p = lines(within, 4, in)) {
        p[0] = {x, within.top}, p[1] = {kept((Exact)x + 3.0f), kept((Exact)y + 2.0f)};
        p[2] = {kept((Exact)x + 5.0f), kept((Exact)y - 5.0f)}, p[3] = {within.right, within.bottom};
        legends++;
    }
}
const Records *Graph::records(uint32_t what, Kind &kind, uint32_t &unit, const Records *&scaled_as) const {
    const auto park = [](uint32_t at) { return (const Records *)(the_park() + at); };
    const auto guests = [](uint32_t at) { return (const Records *)(made_once(0x1306194, 0x708520) + at); };
    const auto rides = [&](uint32_t which, uint32_t in) {
        unit = in, kind = IN_UNITS;
        return ask<const Records *>(its<void *>(OF), which);
    };
    const auto like_all = [&](uint32_t at) {   // (so that they may be compared)
        const Records *const found = guests(at);
        scaled_as = guests(0x60);
        return found;
    };
    kind = PLAIN;
    switch (what) {
    case 1: case 2: case 4: case 8: case 0x10: case 0x20: case 0x40: kind = MONEY; return park(0x88 + (uint32_t)__builtin_ctz(what) * 0x14);
    case 0x80: return like_all(0x88);
    case 0x100: return like_all(0x9c);
    case 0x200: return like_all(0xb0);
    case 0x400: return guests(0xc4);
    case 0x800: return guests(0xd8);
    case 0x1000: return guests(0xec);
    case 0x2000: return guests(0x60);
    case 0x4000: return guests(0x100);
    case 0x8000: return guests(0x114);
    case 0x10000: return guests(0x128);
    case 0x20000: case 0x100000: case 0x400000: case 0x800000: return park(0x88);
    case 0x40000: case 0x200000: kind = PERCENT; return park(0x88);
    case 0x80000: kind = WARMTH; return park(0x88);
    case 0x1000000: return rides(0, 3);
    case 0x2000000: return rides(4, 2);
    case 0x4000000: return rides(0xc, 5);
    case 0x8000000: return rides(0x10, 5);
    case 0x10000000: return rides(8, 5);
    }
    return nullptr;
}
void Graph::draws(uint32_t what) {
    which++;
    uint32_t in;
    tell(0x611c20, self, &in, what);
    legend(in);
    seen++;
    if (!(its(SHOWS) & what)) return;
    Kind kind;
    uint32_t unit = 0;
    const Records *scaled_as = nullptr;
    const Records *const all = records(what, kind, unit, scaled_as);
    if (!all) return;
    if (!scaled_as) scaled_as = all;
    const auto shown = [&](float v) { return kind == IN_UNITS ? ((Exact(__fastcall *)(uint32_t, uint32_t, float))0x49cac0)(unit, 0, v) : (Exact)v; };

    // so that the furthest is within one, two or five of something
    float least = 0, most = 0;
    for (int32_t i = 1; i < scaled_as->count; i++) {
        const Exact v = shown((*scaled_as)[i]);
        if (v < least) least = kept(v);
        if (v > most) most = kept(v);
    }
    if (-least > most) most = -least;
    const volatile float tenth = 0.1f;   // (worked out as precisely as the game works, not beforehand)
    Exact unit_is = 1;
    if (most > 10.0f) do unit_is *= tenth; while (unit_is * most > 10.0f);
    const Exact reaches = unit_is * most;
    float scale = kept(unit_is * (reaches > 5.0f ? tenth : reaches > 2.0f ? 0.2f : 0.5f)), middle = 0;
    if (!scaled_as->is_never_below) scale = kept((Exact)scale * 0.5f), middle = 0.5f;
    if (which == last) main = what, main_scale = scale, main_middle = middle, main_colour = in, main_kind = kind, main_unit = unit;

    int32_t points = all->count - 1 > step_count + 1 ? step_count + 1 : all->count - 1;
    if (void *const ride = its<void *>(OF)) {
        const int32_t has = ask<int32_t>(ride, 0x18);
        if (has < 2) return;
        if (has - 1 < points) points = has - 1;
    }
    if (points > longest) longest = points;
    const auto place = [&](int32_t i, Exact v) {
        const Exact up = v * scale + middle;
        const float to_right = kept((Exact)kept(i * (Exact)by_step) + plot.right);
        return Point{kept((Exact)to_right + kept(up * 0.0f)), kept(i * (Exact)down_by_step + plot.top + up * tall)};
    };
    for (int32_t i = 1; i < points; i++) {
        const float first = kept(shown((*all)[i]));
        const Exact second = shown((*all)[i + 1]);
        const Point from = place(i - 1, first), to = place(i, second);
        const Box within = {kept((Exact)(from.x < to.x ? from.x : to.x) - 1.0f), kept((Exact)(from.y < to.y ? from.y : to.y) - 1.0f), kept((Exact)(from.x > to.x ? from.x : to.x) + 1.0f), kept((Exact)(from.y > to.y ? from.y : to.y) + 1.0f)};
        line(within, from, to, in);
    }
}
void Graph::ticks() const {
    const float off = kept(((Exact)above - below) * 0.5f), left = kept((Exact)plot.left - 5.0f);
    for (int32_t i = 0; i <= 4; i++) {
        const float y = kept(across(i, 4, 0.25f) + off);
        line({left, kept((Exact)y - 1.0f), plot.left, kept((Exact)y + 1.0f)}, {left, y}, {plot.left, y}, main_colour);
    }
}
void Graph::numbers() const {   // (from the lowest, or the highest below nothing)
    if (!main) return;
    const Exact all = 1.0f / (Exact)main_scale;
    const float FROM_NOTHING[] = {0, 0.25f, 0.5f, 0.75f, 1.0f}, AROUND_IT[] = {-0.5f, -0.25f, 0, 0.25f, 0.5f};
    Block *const texts = &its<Block>(NUMBERS);
    float values[NUMBERED];
    for (int32_t i = 0; i < NUMBERED; i++) values[i] = kept(all * (main_middle == 0 ? FROM_NOTHING : AROUND_IT)[i]);
    for (int32_t i = 0; i < NUMBERED; i++) {
        const float v = values[i];
        char written[0x20];
        Text made;
        switch (main_kind) {
        case PLAIN:
        case PERCENT:
            if (main_kind == PLAIN) print(written, "%d", whole(v));
            else print(written, "%d%%", (double)v);   // (as the game does: not what is meant)
            let_go(texts[i]);
            texts[i] = wide_text(written);
            continue;
        case MONEY: ((void(__fastcall *)(Block *, int32_t, uint32_t))0x6be770)(&made.block, whole(v), 0); break;
        case IN_UNITS: ((void(__fastcall *)(Block *, uint32_t, float))0x49dc50)(&made.block, main_unit, v); break;
        case WARMTH: tell(0x9ea1f0, &made.block, v); break;
        }
        text_shared(texts[i], made.block);
    }
    const uint32_t black = colour(255.0f, BLACK);
    const float step = kept(((Exact)low_line - high_line) * 0.25f);
    Box where = {0, high_line, kept((Exact)plot.left - 5.0f), kept((Exact)high_line + step)};
    for (int32_t i = 0; i < NUMBERED; i++) {
        tell(0x695220, renderer, &where, &texts[i], &black, font, size, size, 2u, 2u, 1u, 0u);
        where.top = where.bottom, where.bottom = kept((Exact)where.bottom + step);
    }
}
void Graph::named(const Block &text, const Size &room, float x, const uint32_t &in) const {
    const float half = kept((Exact)room.wide * 0.5f);
    const Exact foot = (Exact)height - 5.0f;
    const Box where = {kept((Exact)x - half), kept(foot - room.high), kept((Exact)x + half), kept(foot)};
    tell(0x695220, renderer, &where, &text, &in, font, size, size, 0u, 0u, 1u, 0u);
}
void Graph::mark(float x) const {   // (a tick at the foot)
    const Box &area = its<Box>(AREA);
    const Exact foot = (Exact)area.bottom - area.top - 5.0f - above - below;
    const Point from = {x, kept(foot)}, to = {x, kept(foot - 5.0f)};
    line({kept((Exact)x - 1.0f), to.y, kept((Exact)x + 1.0f), from.y}, from, to, grey);
}
void Graph::dates(const uint32_t &black) const {   // (every fourth month has its name)
    const auto month = [](int32_t before) {
        const uint8_t *const clock = made_once(0x1106c54, 0x444090);
        return down(kept(((Exact)field<float>((void *)clock, 0x48) - field<float>((void *)clock, 0x54)) * 0.011111111380159855f)) - before - 1;
    };
    for (int32_t i = 0; i < longest; i++) {
        if (month(i) % 4) continue;
        const int32_t which_one = month(i) / 4 % 8;
        const Text name(wide_or_none(field<const uint16_t *>(at<void *[8]>(0x10eee70)[which_one < 0 ? which_one + 8 : which_one], 8)));
        const float x = across_at(i);
        named(name.block, measured(name.block), x, black);
        mark(x);
    }
}
void Graph::times(const uint32_t &black) const {   // (how long the ride has gone on, by its seconds)
    const int32_t every = ask<int32_t>(its<void *>(OF), 0x14), has = ask<int32_t>(its<void *>(OF), 0x18);
    if (has < 2) return;
    for (int32_t i = 0; i < longest; i++) {
        const int32_t record = has - 2 - i;
        if (record % every) continue;
        const float x = across_at(i);
        if (record % (every * 5) == 0) {
            const int32_t time = record / every;
            char written[0x20];
            print(written, "%d:%2.2d", time / 60, time % 60);
            const Size room = measured(Text(wide_text(written)).block);
            named(Text(wide_text(written)).block, room, x, black);
        }
        mark(x);
    }
}
void Graph::drawn() {
    orders_buttons();
    measures();
    chooses();
    frame();
    for (int32_t i = 0; i < 32; i++)
        if (its(CAN_SHOW) & 1u << i) draws(1u << i);
    ticks();
    numbers();
    const uint32_t black = colour(255.0f, BLACK);
    if (its(OF)) times(black);
    else dates(black);
    const uint32_t sides = colour(255.0f, GREY);
    line(plot, {plot.left, plot.top}, {plot.left, plot.bottom}, sides);
    line(plot, {plot.right, plot.top}, {plot.right, plot.bottom}, sides);
}
void __fastcall graph_drawn(uint8_t *self) {
    g_repeats_y++;
    Graph(self).drawn();
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x765990[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xce, 0x0b, 0xe5, 0x00, 0x64};
REWRITE("RepeatsY::GuestGoesOn", 0x765990, first_0x765990, (&guest_goes_on), &g_repeats_y);
static const uint8_t first_0x612250[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x3a, 0xac, 0xe2, 0x00, 0x64};
REWRITE("RepeatsY::GraphDrawn", 0x612250, first_0x612250, (&graph_drawn), &g_repeats_y);
