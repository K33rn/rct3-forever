// A water cannon aimed at those who come near, by itself or by whoever holds it; water dropped from a ride's cars
// (tested by tools/equiv/tests/repeats_zzzzzzzo.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "park_sounds.h"
#include "referred.h"
#include "sound_begun.h"
#include "whereabouts.h"
#include <math.h>

namespace {

volatile long g_repeats_zzzzzzzo;

enum : uint32_t { SPRAYS = 0x133a380, SPRAY_MOVED = 0x94ddd0, SPRAY_ENDED = 0x94ef60, WATER_SOUND = 0x12ff65c, SOUND_MADE = 0x47d160, FADER_MADE = 0x47d570, LOOK_OF = 0x833850, LOOK_PLACE = 0x120, OWN_SECONDS = 3, POSE_OF = 8 };
enum : int32_t { NO_SPRAY = -1 };
void *sprays() { return at<void *>(SPRAYS); }

// ---- 0x8b8ea0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Cannon : uint32_t {   // (in the part that goes on by itself)
    THING = 0x58, SPRAY_GOES = 0x18, SPRAY_FROM = 0x28, IS_SPRAYING = 0x38, SPRAY = 0x3c, OTHER_SPRAY = 0x40, SPRAY_LASTED = 0x48, AIMED = 0x50, NUMBER = 0x84, BONE = 0xa4, HOLDER = 0xb0, AIMS = 0xcc, MUZZLE = 0xd8, SHOT_FOR = 0xe8, TARGET = 0x140,
    TARGET_WAS = 0x168, TARGET_GOES = 0x178, STATE = 0x188, STATE_FOR = 0x18c, WATER_TAKES = 0x190, HEARD = 0x194, MODE = 0x198, A_HOLDER = 0x130654c
};
enum States : uint32_t { AT_REST = 0, BACK_TO_REST = 1, FOUND = 2, FOLLOWED = 3 };
constexpr uint32_t BOTH_SPRAYS[] = {SPRAY, OTHER_SPRAY};
enum Modes : uint32_t { BY_ITSELF = 2, BY_HAND = 3 };
enum : uint32_t { STATE_PUT = 0x8b8ca0 };
bool is_shooting(uint8_t *self) { return in(self, MODE) == BY_ITSELF || in(self, MODE) == BY_HAND; }
uint8_t *target_of(uint8_t *self) { return reference(self, TARGET).its<PERSON>(); }
enum : uint32_t { PERSON_PLACE = 0x80 };
void target_followed(uint8_t *self, float seconds) {   // where it goes while the water is on its way
    const Place &is = in<Place>(target_of(self), PERSON_PLACE), &was = in<Place>(self, TARGET_WAS);
    const float z = kept((Exact)is.z - was.z);
    const Exact y = (Exact)is.y - was.y, x = (Exact)is.x - was.x, once = 1.0f / (Exact)seconds;
    const float fast_z = kept(z * once), fast_y = kept(once * y), takes = in<float>(self, WATER_TAKES);
    const float far_z = kept((Exact)fast_z * takes), far_y = kept((Exact)fast_y * takes), far_x = kept(once * x * takes);
    in<Place>(self, TARGET_GOES) = {kept((Exact)far_x + far_x), kept((Exact)far_y + far_y), kept((Exact)far_z + far_z)};
}
bool target_aimed_at(uint8_t *self) {   // false when the water cannot come there
    enum : uint32_t { AIM_AT = 0x8b6140 };
    const float sway = kept(sine((Exact)in<float>(self, STATE_FOR) * 5.0f) * 0.5f + 1.0f);
    const Place &is = in<Place>(target_of(self), PERSON_PLACE), &goes = in<Place>(self, TARGET_GOES);
    const float y = kept((Exact)is.y + goes.y);
    const Place ahead = {kept((Exact)is.x + goes.x), kept((Exact)y + sway), kept((Exact)is.z + goes.z)};
    uint32_t aim[2];
    float takes = ahead.y;
    bool can = tell<uint8_t>(AIM_AT, self - THING, &ahead, aim, &takes, 1u);
    if (!can) {
        const Place &now = in<Place>(target_of(self), PERSON_PLACE);
        const Place over = {now.x, kept((Exact)now.y + 1.0f), now.z};
        can = tell<uint8_t>(AIM_AT, self - THING, &over, aim, &takes, 1u);
    }
    if (!can) return false;
    in(self, AIMS) = aim[0];
    in(self, AIMS + 4) = aim[1];
    in<float>(self, WATER_TAKES) = takes;
    return true;
}
void state_goes_on(uint8_t *self, float seconds) {
    enum : uint32_t { OTHERWISE = 1 };
    const auto put_as = [self](uint32_t how) { tell(STATE_PUT, self - THING, how); };
    const Exact since = (Exact)seconds + in<float>(self, STATE_FOR);
    in<float>(self, STATE_FOR) = kept(since);
    const float chance = kept((Exact)seconds * 0.333333343f);
    if (since > 1.0f && luck() < chance) return put_as(OTHERWISE);
    switch (in(self, STATE)) {
    case AT_REST: return put_as(OTHERWISE);
    case BACK_TO_REST:
        if (in<float>(self, SHOT_FOR) == 0) put_as(0);
        return;
    case FOUND:
    case FOLLOWED:
        if (target_of(self) && in(self, STATE) == FOLLOWED) target_followed(self, seconds);
        if (target_of(self) && target_aimed_at(self)) return;
        reference(self, TARGET).let_go();
        return put_as(OTHERWISE);
    }
}
float no_further(Exact step, float all) { return kept((all < 0 && step < all) || (all > 0 && step > all) ? (Exact)all : step); }
void aim_goes_on(uint8_t *self, float seconds) {
    float *const aimed = &in<float>(self, AIMED), *const aims = &in<float>(self, AIMS);
    if (aims[0] != aimed[0] || aims[1] != aimed[1]) {
        const float aside = kept((Exact)aims[0] - aimed[0]);
        const Exact up = (Exact)aims[1] - aimed[1];
        const float up_kept = kept(up);
        if (!(fabsl(up) + fabsl((Exact)aside) >= 0.0299999993f)) {
            in(self, AIMED) = in(self, AIMS);
            in(self, AIMED + 4) = in(self, AIMS + 4);
            if (in(self, STATE) == BACK_TO_REST) tell(STATE_PUT, self - THING, 1u);
        } else {
            enum : uint32_t { FAST = 0x13112c8, FAST_IS_KNOWN = 0x13112cc };
            if (!(at(FAST_IS_KNOWN) & 1)) {
                at(FAST_IS_KNOWN) |= 1;
                at<float>(FAST) = kept((Exact)at<float>(0x10f0a88) / at<float>(0x10f0a84));
            }
            const Exact fast = (Exact)seconds * at<float>(FAST), step_up = fast * up_kept;
            const float step = no_further(kept(fast * aside), aside);
            const bool is_past = (up_kept < 0 && step_up < up_kept) || (up_kept > 0 && step_up > up_kept);
            aimed[0] = kept((Exact)step + aimed[0]);
            aimed[1] = kept((is_past ? (Exact)up_kept : step_up) + aimed[1]);
        }
    }
    uint8_t *const target = target_of(self);
    if (!target) return;
    const Place &is = in<Place>(target_of(self), PERSON_PLACE);
    in(self, TARGET_WAS) = *(const uint32_t *)&is.x;
    in<float>(self, TARGET_WAS + 4) = is.y;
    in<float>(self, TARGET_WAS + 8) = is.z;
    in(self, STATE) = FOLLOWED;
}
Sound *water_heard(uint8_t *self) {
    void *const what = at<void *>(WATER_SOUND), *const room = memory(SOUND_SIZE);
    Sound *sound = nullptr;
    if (room) {
        const Place still = {0, 0, 0};
        const uint8_t *const look = of<const uint8_t *>(LOOK_OF, self - THING) + LOOK_PLACE;
        const struct { uint32_t x; float y, z; } place = {*(const uint32_t *)look, ((const float *)look)[1], ((const float *)look)[2]};
        sound = tell<Sound *>(SOUND_MADE, room, 0u, 0u, what, &place, &still, 1u);
    }
    sound_named(sound, "WaterCannon");
    heard_from(sound, 10, 100);
    sound_loud((uint8_t *)sound, 0.800000012f);
    sound_goes_on(sound, 0.75f, 1.33333337f);
    return sound;
}
void shot_goes_on(uint8_t *self, float seconds) {
    const Exact lasted = (Exact)seconds + in<float>(self, SPRAY_LASTED);
    in<float>(self, SPRAY_LASTED) = kept(lasted);
    if (lasted > 1.5f && in<int32_t>(self, SPRAY) != NO_SPRAY) {
        for (uint32_t which : BOTH_SPRAYS) {
            tell(SPRAY_ENDED, sprays(), in(self, which));
            in<int32_t>(self, which) = NO_SPRAY;
        }
    } else if (in<int32_t>(self, IS_SPRAYING) >= 1) {
        const Place &goes = in<Place>(self, SPRAY_GOES), &from = in<Place>(self, SPRAY_FROM);
        const float far_z = kept(lasted * goes.z), far_y = kept(lasted * goes.y), far_x = kept(lasted * goes.x);
        const Place now = {kept((Exact)far_x + from.x), kept((Exact)far_y + from.y), kept((Exact)far_z + from.z)};
        if (in<int32_t>(self, SPRAY) != NO_SPRAY)
            for (uint32_t which : BOTH_SPRAYS) tell(SPRAY_MOVED, sprays(), in(self, which), &now);
    }
    const Exact shot = (Exact)seconds + in<float>(self, SHOT_FOR);
    in<float>(self, SHOT_FOR) = kept(shot);
    if (in(self, MODE) == BY_HAND) in<float>(self, SHOT_FOR) = kept(((Exact)seconds + seconds) + shot);
    const Place is = in<Place>(of<void *>(LOOK_OF, self - THING), LOOK_PLACE);
    const Place &eye = in<Place>(camera_now(), CAMERA_PLACE);
    const Exact z = (Exact)eye.z - is.z, y = (Exact)eye.y - is.y, x = (Exact)eye.x - is.x, far_exact = root((x * x + y * y) + z * z);
    const float off = kept(far_exact);
    enum : uint32_t { SEEN_NEAR = 0x94dcc0, SHOOTS = 0x8b7370 };
    tell(SEEN_NEAR, sprays(), in(self, NUMBER), far_exact <= 300.0f ? 1u : 0u);
    if (!(off <= 200.0f)) return;
    Exact every = 0.5f;   // (less often from further off)
    if (!(off <= 70.0f)) {
        every = (Exact)off * 0.0115384618f - 0.307692319f;
        if (!(every >= 0)) return;
    }
    if (every <= in<float>(self, SHOT_FOR)) {
        of(SHOOTS, self - THING);
        in(self, SHOT_FOR) = 0;
    }
}
void __thiscall cannon_goes_on(uint8_t *self, const float *times) {
    g_repeats_zzzzzzzo++;
    enum : uint32_t { HOLDER_DOES = 0x190, HOLDS = 0x11, HOLDER_STATE = 0x194, HOLDER_READY = 1, LEFT_ALONE = 0x8b6e80, LOOKS = 0x759800, LOOKS_AT = 0x7cf660, LOOKS_AT_IT = 0x7cacb0, BONES = 0x84, BONES_ITSELF = 8, TURNS = 0x8b6a80 };
    if (times[OWN_SECONDS] <= 0) return;
    uint8_t *const thing = self - THING;
    bool is_away = false;   // (whoever holds it)
    uint8_t *const holder = reference(self, HOLDER).its<A_HOLDER>();
    if (in(self, MODE) == BY_ITSELF) {
        if (!holder) of(LEFT_ALONE, thing);
        else if (in(holder, HOLDER_DOES) != HOLDS) {
            reference(self, HOLDER).let_go();
            of(LEFT_ALONE, thing);
        } else {
            of(LOOKS, holder);
            is_away = in(holder, HOLDER_STATE) != HOLDER_READY;
        }
        if (!is_away && in(self, MODE) == BY_ITSELF) {
            state_goes_on(self, times[OWN_SECONDS]);
            if (holder) {
                if (target_of(self)) tell(LOOKS_AT, holder, target_of(self), 1.5f);
                else tell(LOOKS_AT_IT, holder, thing, 0.5f);
            }
            aim_goes_on(self, times[OWN_SECONDS]);
        }
    }
    const float ASIDE_MOST = 0.942477882f, DOWN_MOST = -0.314159274f;
    float *const aimed = &in<float>(self, AIMED);
    if (aimed[0] > ASIDE_MOST) aimed[0] = ASIDE_MOST;
    else if (aimed[0] < -ASIDE_MOST) aimed[0] = -ASIDE_MOST;
    if (aimed[1] > ASIDE_MOST) aimed[1] = ASIDE_MOST;
    else if (aimed[1] < DOWN_MOST) aimed[1] = DOWN_MOST;
    Matrix pose;
    ask(in<uint8_t *>(of<void *>(LOOK_OF, thing), BONES) + BONES_ITSELF, POSE_OF, &pose, in(self, BONE));
    if (!is_away && is_shooting(self)) of(TURNS, thing);
    Turn turn = turn_in(pose);
    target_of(self);
    tell(0xbedd30, &turn, 1.57079637f);
    turn.counted();
    const Place &up = turn.row(1);
    const float out_y = kept((Exact)up.y * 3.0f), out_x = kept((Exact)up.x * 3.0f);
    in<Place>(self, MUZZLE) = {kept((Exact)pose[12] + out_x), kept((Exact)pose[13] + out_y), kept((Exact)up.z * 3.0f + pose[14])};
    if (!is_away) {
        if (is_shooting(self)) shot_goes_on(self, times[OWN_SECONDS]);
        if (is_shooting(self) && !in(self, HEARD)) {
            Sound *const sound = water_heard(self);
            in<Sound *>(self, HEARD) = sound;
            return;
        }
    }
    if (is_shooting(self)) return;
    Sound *const sound = in<Sound *>(self, HEARD);
    if (!sound) return;
    sound->is_begun = 0;
    if (sound->is_marked) {
        tell(0xce4780, sound->settings, sound->settings + ITS_PLACE);
        sound->is_marked = 0;
    }
    deleted(in<void *>(self, HEARD));
    in(self, HEARD) = 0;
}

// ---- 0x51a6b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Drop {   // where one of a ride's cars drops water
    int32_t spray, other_spray;
    float lasts;
    int32_t bone, left;
};
static_assert(sizeof(Drop) == 0x14);
enum Drops : uint32_t { ON_RIDE = 0x190, IS_ON_RIDE = 0x250, MODEL = 0x424, FAST = 0x880, MANY_DROPS = 0x8c0, ALL_DROPS = 0x8c4, NEXT_IN = 0x8cc, OLD_SPECKS = 0x8d0, SPECKS = 0x8e0, MAY_DROP = 0x8e8 };
void *water_specks(const Place &place, const Place &up, uint32_t how) {
    void *const specks = made_new(0xb0, 0x9c48e0, 0u, 0u, 0u);
    tell(0x9c52b0, specks, &place, &up, 1.0f, 9.81000042f, 1.29999995f, 1.5f, 1.5f, how, 0u);
    return specks;
}
void specks_listed(uint8_t *self, void *specks) {   // as the first
    Row *const row = (Row *)memory(sizeof(Row));
    if (row) {
        void *const held = memory(0x1c);
        row->its = held ? tell<void *>(0x513160, held, specks) : nullptr;
    }
    Row *const all = in<Row *>(self, SPECKS);
    row->next = all->next;
    all->next->before = row;
    row->before = all;
    all->next = row;
}
void old_specks_ended(uint8_t *self) {
    Row *row = in<Row *>(self, OLD_SPECKS);
    while (row && row->next) {
        Row *const next = row->next;
        of(0x50f0d0, row);
        if (void *const held = row->its) {
            of(0x40f730, held);
            destroyed(held);
        }
        destroyed(row);
        row = next;
    }
}
void splash_heard(const Matrix &pose) {
    enum : uint32_t { DROP_SOUND = 0x1302e5c, FADER_SIZE = 0x2c };
    const Place still = {0, 0, 0};
    void *const what = at<void *>(DROP_SOUND);
    void *const room = memory(SOUND_SIZE);
    Sound *const sound = room ? tell<Sound *>(SOUND_MADE, room, 0u, 0u, what, &pose.bits(), &still, 0u) : nullptr;
    sound_named(sound, "DropWater");
    sound->is_kept = 1;
    sound_begun((uint8_t *)sound);
    heard_from(sound, 10, 80);
    sound->reach = 90;
    sound_loud((uint8_t *)sound, 0.400000006f);
    void *const loop = at<void *>(WATER_SOUND);
    if (!what) return;
    struct Fader { uint32_t unknown[3]; Sound *sound; float loudness, unknown14, slower, lasts; uint32_t unknown20; uint8_t is_on; };
    void *const fader_room = memory(FADER_SIZE);
    Fader *const fader = fader_room ? tell<Fader *>(FADER_MADE, fader_room, 0u, 0u, loop, &pose.bits(), &still, 0u) : nullptr;
    Sound *const its = fader->sound;
    fader->is_on = 1;
    fader->loudness = 0.800000012f;
    fader->lasts = 2;
    fader->unknown14 = 0;
    fader->slower = 1.89999998f;
    sound_named(its, "DropWaterLoopFader");
    heard_from(its, 10, 80);
}
void drop_goes_on(const Drop &drop, const Matrix &pose) {
    enum : uint32_t { GOES_ON = 0x94dd40 };
    const auto sprayed = [&](int32_t Drop::*which) {
        const Bits place = pose.bits();
        tell(SPRAY_MOVED, sprays(), drop.*which, &place);
        void *const all = sprays();
        uint32_t white;
        tell(0x402bf0, &white, 1.0f, 1.0f, 1.0f);
        tell(GOES_ON, all, drop.*which, -1.0f, &pose.row(2), white);
    };
    sprayed(&Drop::spray);
    sprayed(&Drop::other_spray);
}
void __thiscall drops_go_on(uint8_t *self, float seconds) {
    g_repeats_zzzzzzzo++;
    enum : uint32_t { RIDE_OF = 0x5120f0, PLACE_IN = 0x40, KIND_OF = 0x94, TRACK_OF = 0x5d4930, OWNER = 0x5c0040, ENDED = 0x50c090, BEGUN = 0x50c0d0, IS_NEAR = 0x50dff0, MAY_NOW = 0x518390, WETS = 0x5aa650, STOPS = 2, IS_UNDER = 0x40, KIND = 0x10, KIND_HOW = 0x18, UNDER_KIND = 3, LARGE = 1, SMALL_TOO = 0x21 };
    enum : int32_t { NO_BONE = -1 };
    const int32_t &many = in<int32_t>(self, MANY_DROPS);
    if (many <= 0) return;
    uint8_t *const car = of<uint8_t *>(RIDE_OF, self + ON_RIDE);
    if (!car) return;
    void *const kind = ask<void *>(car + PLACE_IN, KIND_OF);
    if (!kind || !in<uint8_t>(self, IS_ON_RIDE) || in<float>(self, FAST) < 0) return;
    void *const track = of<void *>(TRACK_OF, of<void *>(OWNER, car));
    float &next_in = in<float>(self, NEXT_IN);
    next_in = kept((Exact)next_in - seconds);
    const auto drop = [self](int32_t i) -> Drop & { return in<Drop *>(self, ALL_DROPS)[i]; };
    const auto pose_of = [self](Matrix &pose, int32_t bone) { ask(in<void *>(self, MODEL), POSE_OF, &pose, bone); };
    bool may = true;
    for (int32_t i = 0; i < many; i++) {
        if (drop(i).spray == NO_SPRAY) continue;
        drop(i).lasts = kept((Exact)drop(i).lasts - seconds);
        if (drop(i).lasts <= 0) {
            of(ENDED, &drop(i));
            continue;
        }
        if (!in<uint8_t>(self, MAY_DROP)) may = false;
        Matrix pose;
        pose_of(pose, drop(i).bone);
        drop_goes_on(drop(i), pose);
        if (next_in <= 0) specks_listed(self, water_specks(*(const Place *)&pose.bits(), pose.row(1), LARGE));
    }
    const uint32_t how = in(kind, KIND_HOW);
    const bool is_under = in(kind, KIND) == UNDER_KIND || (how & IS_UNDER);
    if (next_in <= 0 && !(how & STOPS) && !is_under) {
        tell(WETS, track, self);
        const int32_t first = any() % many;
        for (int32_t i = 0; may && i < many; i++) {   // (the first that can, from any of them on)
            const int32_t which = (first + i) % many;
            if (!tell<uint32_t>(MAY_NOW, self, which) && !in<uint8_t>(self, MAY_DROP)) continue;
            const Drop &its = drop(which);
            if (its.spray != NO_SPRAY || its.left <= 0 || its.bone == NO_BONE) continue;
            Matrix pose;
            pose_of(pose, its.bone);
            const Place place = *(const Place *)&pose.bits();
            may = false;
            if (!in<uint8_t>(self, MAY_DROP) && !tell<uint8_t>(IS_NEAR, self, &pose.row(1), &place)) break;
            tell(BEGUN, &drop(which), &place, &pose.row(2));
            drop(which).left--;
            void *const specks = water_specks(place, pose.row(1), SMALL_TOO);
            old_specks_ended(self);
            specks_listed(self, specks);
            splash_heard(pose);
        }
    }
    if (next_in <= 0) {
        next_in = 0.200000003f;
        in<uint8_t>(self, MAY_DROP) = 0;
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8b8ea0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd7, 0x5d, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZO::CannonGoesOn", 0x8b8ea0, first_0x8b8ea0, (&cannon_goes_on), &g_repeats_zzzzzzzo);
static const uint8_t first_0x51a6b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x52, 0x9e, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZO::DropsGoOn", 0x51a6b0, first_0x51a6b0, (&drops_go_on), &g_repeats_zzzzzzzo);
