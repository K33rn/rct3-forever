// What is heard of a train: those who scream on it, its rumble, its chain, water, the push of a boost and the lock of a lift
// (tested by tools/equiv/tests/repeats_zzzzzzzzt.inc).
#include "guests_scream.h"

namespace {

volatile long g_repeats_zzzzzzzzt;

// ---- 0x570bd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
float least_of(float a, float b) { return b < a ? b : a; }
struct Loop {   // a sound that goes on, made when it is first heard
    enum Far : uint32_t { A_LITTLE_LOWER = 0x3f7d70a4, A_LITTLE_HIGHER = 0x3f8147ae };
    void *unknown;
    Sound *sound;

    void stands(const Place &at, const Place &goes) { tell(0x579b90, this, &at), tell(0x579bd0, this, &goes); }
    void is_loud(float loudness) { tell(0x579d40, this, loudness); }
    void is_high(uint32_t rate) { tell(0x579c10, this, rate); }
    void goes_on(bool does) { tell(0x579c50, this, (uint32_t)does); }
};
void made_louder(Sound *sound, float loudness) { sound->loudness = loudness, field<float>(sound->settings, 0x58) = loudness_of(sound->kind, loudness); }
void begun_as_it_is(Sound *sound) {   // (from where it was, where it is begun already)
    sound->is_begun = 1;
    if (!sound->kind) sound->is_single = 1;
    else if (!sound->is_marked) {
        tell(0xce4770, sound->settings, sound->settings + 0x50);
        sound->is_marked = 1;
        sound->from_start = 0;
    }
}
void ended(Sound *sound) {
    sound->is_begun = 0;
    if (!sound->is_marked) return;
    tell(0xce4780, sound->settings, sound->settings + 0x50);
    sound->is_marked = 0;
}
void put_at(Sound *sound, const Place &at) { field<Bits>(sound->settings, 0x60) = *(const Bits *)&at; }

struct Train {
    enum At : uint32_t {
        RIDE_AT = 0x44, STATE = 0x60, SPEED = 0x70, CARS = 0xc4, IS_LOUD = 0x1c0, CHAIN_DOES = 0x26c, CHAIN_FOR = 0x270, CHAIN = 0x2c8, WATER = 0x2cc, WATER_LEFT = 0x2d0, WATER_LOUD = 0x2d4, IS_AT_BACK = 0x2d8,
        IS_IN_WATER = 0x2d9, BOOST = 0x2dc, IS_BOOSTED = 0x2e0, BOOST_FOR = 0x2e4, SCREAMS = 0x2e8, SCREAM_COUNT = 0x2f4, SCREAMS_LOUD = 0x2f8, IS_LOCKED = 0x2fc, ON_CHAIN = 0x300, IS_ON = 0x304
    };
    enum : uint32_t { SIZE = 0x64, MADE = 0x47d160 };
    enum Chain : uint32_t { IS_OFF, GETS_LOUD, RUNS, GETS_QUIET };
    uint8_t *self;
    float time;
    Place at, goes, behind;   // (how far it is from its middle to one end)
    float weighs;

    template <class T = uint32_t> T &its(uint32_t where) const { return in<T>(self, where); }
    Loop *loop(uint32_t where) const { return its<Loop *>(where); }
    uint8_t *ride() const { return other<TRAIN>(self, RIDE_AT); }
    bool is_silent_kind() const { enum : uint8_t { SILENT = 0x13 }; return *of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, in<void *>(ride(), 0x6f4))) == SILENT; }
    uint8_t *first_car() const { return tell<uint8_t *>(0x561240, self, 0u); }
    Sound *made(uint32_t what) const { return sound_made(SIZE, MADE, what, (void *)&at); }

    bool is_there();
    void screamed() const;
    void rumbles(float speed) const;
    void chain_runs() const;
    void splashes(float speed) const;
    void boosts() const;
    void locks() const;
    void heard();
};
bool Train::is_there() {
    uint8_t *const all = tell<uint8_t *>(0x569dc0, self, 0u);
    if (!all) return false;
    enum : uint32_t { IS_AT = 0x20, BEHIND = 0x30, HAS_PLACE = 0xc0, GOES = 0xd0, HAS_WAY = 0xf0, WEIGHS = 0x110, HAS_WEIGHT = 0x130 };
    if (!all[HAS_WAY] || !all[HAS_PLACE] || !all[HAS_WEIGHT]) return false;
    at = in<Place>(all, IS_AT), behind = in<Place>(all, BEHIND), goes = in<Place>(all, GOES), weighs = in<float>(all, WEIGHS);
    return true;
}
// more of them the faster it falls, and the more they are pressed into their seats
void Train::screamed() const {
    enum : uint32_t { CHANCE_WAS = 0x12f5358, MANY_WERE = 0x12f535c, ALL_SCREAMS = 0x12f5364, IS_ENCLOSED = 0x38, DOES = 0x38c, LOOK = 0x121 };
    enum : int32_t { MOST = 3, STANDS = 8 };
    const float falls = goes.y < -3.0f ? kept((__builtin_fabsl(goes.y) - 3.0f) * 0.333333343f) : 0;
    const float pressed = weighs > 10.0f ? least_of(0.5f, kept((Exact)weighs * 0.0166666675f)) : 0;
    const float chance = least_of(1, kept((Exact)pressed + falls));
    int32_t men = 0, women = 0, riders = 0;
    if (!ask<uint8_t>(ride(), IS_ENCLOSED) && !its<uint8_t>(IS_LOUD) && in<int32_t>(ride(), DOES) != STANDS) {
        const int32_t seats = of<int32_t>(0x5636a0, self);
        for (int32_t i = 0; i < seats; i++) {
            void *const part = tell<void *>(0x56a0c0, self, i), *const rider = part ? of<void *>(0x4d1840, part) : nullptr;
            const uint8_t *const guest = rider ? of<const uint8_t *>(0x4712b0, rider) : nullptr;
            if (!guest) continue;
            riders++;
            if (luck() < (Exact)chance * time * 10.0f) (guest[LOOK] ? women : men)++;
        }
    }
    Sound **const all = &its<Sound *>(SCREAMS);
    int32_t &many = its<int32_t>(SCREAM_COUNT);
    if (riders > many) {
        const int32_t scream = men + women, wanted = scream > MOST ? (int32_t)MOST : scream;
        ::at<float>(CHANCE_WAS) = chance, ::at<float>(MANY_WERE) = (float)scream;
        for (int32_t i = many; i < wanted; i++) {
            const uint32_t what = scream_of(men, women);
            its<float>(SCREAMS_LOUD) = 1;
            void *const room = memory(SIZE);
            Sound *const sound = all[i] = room ? tell<Sound *>(MADE, room, 0u, 0u, what, &at, &goes, 0u) : nullptr;
            {
                Text number, name;
                joined("TrackedRideGuestScream", &name.block, *of<const Block *>(0xcd23d0, &number.block, i));
                text_shared(sound->name, name.block);
            }
            heard_from(sound, 2, 80);
            sound_faster(sound, luck() * 0.699999988f + 0.800000012f);
            made_louder(sound, its<float>(SCREAMS_LOUD));
            sound_begun(sound);
            ::at(ALL_SCREAMS)++;
        }
        if (wanted > many) many = wanted;
    }
    float &loud = its<float>(SCREAMS_LOUD);
    if (goes.y > -1.0f) loud = kept(loud - (Exact)time * 0.5f);
    for (int32_t i = 0; i < many; i++) {
        if (loud < 0) {
            loud = 0;
            ended(all[i]);
            continue;
        }
        put_at(all[i], at);
        field<Bits>(all[i]->settings, 0x70) = *(const Bits *)&goes;
        made_louder(all[i], loud);
    }
}
// three sounds in one another's place from slow to fast, each of them twice: at one end a little lower, at the other a little higher
void Train::rumbles(float speed) const {
    enum : uint32_t { SLOW = 0x2b0, MIDDLE = 0x2b4, FAST = 0x2b8, OTHER_END = 0xc, CAR_RUNS = 0x414, IS_HEAVY = 0x3c, CRAWLS = 0x12, IS_BROKEN = 0x2d };
    Exact loud = 1;
    if (its<uint8_t>(IS_LOUD)) loud = 0.400000006f, speed = kept((Exact)speed * 4.0f);
    if (is_silent_kind()) speed = kept((Exact)speed + speed);
    if (its(STATE) == CRAWLS) speed = kept((Exact)speed + 0.5f);
    if (its<uint8_t>(IS_AT_BACK)) loud = least_of(kept(loud), 0.800000012f);
    if (its(STATE) == IS_BROKEN) loud = 0;
    if (its<int32_t>(CARS) > 0 && in(in<void *>(first_car(), CAR_RUNS), IS_HEAVY)) speed = kept((Exact)speed + speed);

    Exact slow = speed < 4.0f ? (Exact)1 : speed < 15.0f ? 1.0f - ((Exact)speed - 4.0f) * 0.0909090936f : (Exact)0;
    float fast = speed < 8.0f ? 0 : speed < 20.0f ? kept(((Exact)speed - 8.0f) * 0.0833333358f) : 1;
    float middle = kept(1.0f - slow - fast);
    if (!loop(FAST)) {
        middle = kept((Exact)middle + fast), fast = 0;
        if (!loop(MIDDLE)) slow = slow + middle, middle = 0;
    }
    const Exact by_speed = (Exact)speed * 0.0500000007f + 0.100000001f;
    float all = kept(by_speed);
    if (by_speed > 1.0f) all = 1;
    else if (all > speed) all = kept((Exact)speed * 0.100000001f);
    const float share[3] = {least_of(1, kept(all * slow * loud)), least_of(1, kept((Exact)all * middle * loud)), least_of(1, kept((Exact)all * fast * loud))};

    const Place ahead = {kept((Exact)behind.x + at.x), kept((Exact)behind.y + at.y), kept((Exact)behind.z + at.z)};
    const Place back = its<uint8_t>(IS_AT_BACK) ? Place{kept((Exact)at.x - behind.x), kept((Exact)at.y - behind.y), kept((Exact)at.z - behind.z)} : at;
    for (uint32_t k = 0; k < 3; k++) {
        const auto heard_at = [&](Loop *end, const Place &where, uint32_t rate) { end->stands(where, goes), end->is_loud(share[k]), end->is_high(rate); };
        const uint32_t which = SLOW + k * 4;
        if (!loop(which)) continue;
        heard_at(loop(which), back, Loop::A_LITTLE_LOWER);
        if (loop(which + OTHER_END)) heard_at(loop(which + OTHER_END), ahead, Loop::A_LITTLE_HIGHER);
    }
}
// the chain: as loud as so many cars are on it, and it takes a while to get there and back
void Train::chain_runs() const {
    uint32_t &does = its(CHAIN_DOES);
    float &lasts = its<float>(CHAIN_FOR);
    Loop *const chain = loop(CHAIN);
    const auto is_past = [&](float end) {
        const Exact now = (Exact)time + lasts;
        lasts = kept(now);
        return now > end;
    };
    switch (does) {
    case IS_OFF:
        if (its<int32_t>(ON_CHAIN) <= 0) break;
        does = GETS_LOUD;
        if (chain) chain->is_loud(0), chain->goes_on(true);
        lasts = 0;
        break;
    case GETS_LOUD:
        if (is_past(1)) does = RUNS;
        break;
    case RUNS:
        if (!its(ON_CHAIN)) does = GETS_QUIET, lasts = 0;
        break;
    case GETS_QUIET:
        if (!is_past(0.5f)) break;
        does = IS_OFF;
        if (chain) chain->goes_on(false);
        break;
    }
    if (!chain || does == IS_OFF) return;
    chain->stands(at, goes);
    int32_t cars = its<int32_t>(ON_CHAIN) < 1 ? 1 : its<int32_t>(ON_CHAIN);
    __asm__("" : "+r"(cars));   // (so that the sum for one car is not done ahead, more exactly than the FPU would)
    const float most = kept(1.0f - 0.99000001f / ((Exact)cars * 0.5f + 1.0f));
    switch (does) {
    case GETS_LOUD: return chain->is_loud(kept((lasts < 0.5f ? (Exact)0 : ((Exact)lasts - 0.5f) * 2) * most));
    case RUNS: return chain->is_loud(most);
    case GETS_QUIET: return chain->is_loud(kept((lasts < 0.5f ? 1.0f - (Exact)lasts * 2 : (Exact)0) * most));
    }
}
void Train::splashes(float speed) const {
    enum : uint32_t { CAR_IS = 0x39c, IS_WET = 4, FAST = 0x1303348, SLOWER = 0x13017b8, SLOW = 0x12ff1c4 };
    uint8_t &is_in = its<uint8_t>(IS_IN_WATER);
    float &loud = its<float>(WATER_LOUD), &left = its<float>(WATER_LEFT);
    if (!(in(first_car(), CAR_IS) & IS_WET)) is_in = 0;
    else if (!is_in) {
        is_in = 1;
        uint32_t what = speed > 8.0f ? ::at(FAST) : 0;
        if (what) loud = 1;
        else if ((what = speed > 5.0f ? ::at(SLOWER) : 0)) loud = 0.600000024f;
        else if ((what = ::at(SLOW))) loud = 0.300000012f;
        if (what) {
            const float its_loudness = is_silent_kind() ? 0.300000012f : 1;
            Sound *const splash = made(what);
            sound_named(splash, "SplashSound");
            splash->is_kept = 1;
            begun_as_it_is(splash);
            heard_from(splash, 10, 160);
            splash->reach = 170;
            made_louder(splash, its_loudness);
        }
    }
    Loop *const water = loop(WATER);
    if (!water) return;
    if (is_in) {
        water->stands(at, goes), water->is_loud(loud), water->goes_on(true);
        left = 3;
    }
    if (!water->sound || !water->sound->is_begun) return;
    left = kept((Exact)left - time);
    water->stands(at, goes);
    if (left > 0) water->is_loud(kept((Exact)left * 0.333333343f * loud));
    else water->is_loud(0), water->goes_on(false);
}
void Train::boosts() const {
    enum : uint32_t { WHAT = 0x12f8bd0 };
    float &lasts = its<float>(BOOST_FOR);
    Sound *&boost = its<Sound *>(BOOST);
    if (its<uint8_t>(IS_BOOSTED)) {
        lasts = least_of(1, kept((Exact)time + lasts));
        if (const uint32_t what = boost ? 0 : ::at(WHAT)) {
            boost = made(what);
            sound_named(boost, "Boost");
            heard_from(boost, 10, 80);
            begun_as_it_is(boost);
        }
    } else {
        const float left = kept((Exact)lasts - time);
        lasts = left > 0 ? left : 0;
    }
    if (!boost) return;
    put_at(boost, at);
    made_louder(boost, least_of(0.5f, lasts));
    sound_faster(boost, (Exact)lasts * 0.600000024f + 0.400000006f);
}
void Train::locks() const {
    enum : uint32_t { WHAT = 0x1302e5c };
    if (!its<uint8_t>(IS_LOCKED)) return;
    if (const uint32_t what = ::at(WHAT)) {
        Sound *const lock = made(what);
        sound_named(lock, "LockToSpiralLiftHill");
        lock->is_kept = 1;
        begun_as_it_is(lock);
        heard_from(lock, 10, 100);
        lock->reach = 110;
        made_louder(lock, 1);
    }
    its<uint8_t>(IS_LOCKED) = 0;
}
void Train::heard() {
    those_over_ended(&its<Sound *>(SCREAMS), its<int32_t>(SCREAM_COUNT));
    if (is_there()) {
        const float speed = kept(root(squared<102>((Exact)goes.x, (Exact)goes.y, (Exact)goes.z)));
        screamed();
        rumbles(speed);
        chain_runs();
        if (its<int32_t>(CARS) > 0) splashes(speed), boosts(), locks();
    }
    const bool is_still = __builtin_fabsl(its<float>(SPEED)) < 0.00999999978f;
    if ((is_still || !its(IS_ON)) && loop(CHAIN)) loop(CHAIN)->is_loud(0);
}
void __thiscall train_heard(uint8_t *self, float time) {
    g_repeats_zzzzzzzzt++;
    Train train = {self, time};
    train.heard();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x570bd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x18, 0xfa, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZT::TrainHeard", 0x570bd0, first_0x570bd0, (&train_heard), &g_repeats_zzzzzzzzt);
