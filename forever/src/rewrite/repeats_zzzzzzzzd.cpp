// A body's bones turned by all that plays at once, and a place on a piece of track (tested by tools/equiv/tests/repeats_zzzzzzzzd.inc).
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzd;

// ---- from one way of being turned to another: straight there, the speed made nearly even (as in repeats_zzp.cpp) ----
struct Quaternion { float v[4]; };
// four products added in the order that the digits give
template <int ORDER> Exact alike(const Quaternion &a, const Quaternion &b) {
    const auto part = [&](int k) { return (Exact)a.v[k] * b.v[k]; };
    return ((part(ORDER / 1000) + part(ORDER / 100 % 10)) + part(ORDER / 10 % 10)) + part(ORDER % 10);
}
template <int ORDER> Quaternion between(const Quaternion &a, const Quaternion &b, float much) {
    const Exact same = alike<ORDER>(a, b);
    Quaternion to;
    if (same < 0) {   // (the long way round)
        ((void(__fastcall *)(Quaternion *, const Quaternion *, const Quaternion *, float))0xc2f650)(&to, &a, &b, much);
        return to;
    }
    const Exact off = 1.0f - same * 0.899999976f, by = off * off * 0.449999988f;
    const Exact on = (((by + by) * much + (-by - (by + by))) * much + (by + 1.0f)) * much;
    const auto moved = [&](uint32_t k) { return (Exact)kept((Exact)kept((Exact)b.v[k] - a.v[k]) * on) + a.v[k]; };
    const float x = kept((Exact)kept(((Exact)b.v[0] - a.v[0]) * on) + a.v[0]), z = kept(moved(2));
    const Exact y = ((Exact)b.v[1] - a.v[1]) * on + a.v[1], w = moved(3);
    const Exact length = root(((w * w + (Exact)z * z) + y * y) + (Exact)x * x);
    if (!(length > 1.17549435e-38f)) return {{0, 0, 0, 1}};
    const Exact back = 1.0f / length;
    return {{kept(x * back), kept(y * back), kept(z * back), kept(w * back)}};
}

// ---- 0xbb8430 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall turn_blended(Quaternion *self, const Quaternion *from, float share, const Quaternion *to, float much, bool is_mixed) {   // between two moments, and into what it was
    g_repeats_zzzzzzzzd++;
    const Quaternion now = much == 0 ? *from : between<3021>(*from, *to, much);
    *self = is_mixed ? between<3201>(*self, now, share) : now;
}

// ---- 0xbba430 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Motion {
    uint8_t unknown00[0x14];
    const uint16_t *bones;   // (in another's: see Playing) which of its own each of the body's is, and one more
    uint32_t unknown18, many;
    uint8_t unknown20[0xc];
    const Quaternion *turns;
    uint8_t unknown30[0xc];
    const struct Keys { uint16_t many, first; } *keys;   // each bone's own (none: all have one for every moment)
    uint8_t unknown40[0xc];
    const uint16_t *moments;
};
static_assert(offsetof(Motion, many) == 0x1c && offsetof(Motion, turns) == 0x2c && offsetof(Motion, keys) == 0x3c && offsetof(Motion, moments) == 0x4c);
struct Playing {
    uint8_t unknown00[0x10];
    const Motion *motion;
    uint8_t unknown14[0xc];
    uint32_t rank;
    uint8_t unknown24[0xc];
    float share, along;
    uint16_t unknown38, moment;
    const Motion *whose;
};
static_assert(offsetof(Playing, rank) == 0x20 && offsetof(Playing, share) == 0x30 && offsetof(Playing, moment) == 0x3a && offsetof(Playing, whose) == 0x3c);
struct Taken {   // what turns the bone, and how much of it all
    const Playing *its;
    uint32_t bone;
    float share;
};
struct Player {
    struct Node { Node *next, *before; const Playing *its; } *first;
    uint8_t unknown04[0x18];
    const struct Body { uint8_t unknown00[0x10]; const uint8_t *bones; } *body;
};
constexpr float NEXT_TO_NONE = 0.00999999978f;

// Those of the highest rank take what they ask for, the next ones a share of what is left. Gives how much is left to the bone as the body has it.
float shared_out(const Player *self, Taken *taken, uint32_t bone, uint32_t &many) {
    float left = 1;
    const auto after = [](const Player::Node *node) { return node->next && node->next->next ? node->next : nullptr; };
    const Player::Node *node = self->first;
    if (!node->next) return left;
    while (node) {
        const uint32_t rank = node->its->rank, start = many;
        Exact sum = 0;
        do {
            const Playing *const its = node->its;
            if (const uint16_t which = its->whose->bones[bone]) {
                const Exact share = (Exact)left * its->share;
                if (share > NEXT_TO_NONE) {
                    taken[many++] = {its, which - 1u, kept(share)};
                    sum += share;
                }
            }
            node = after(node);
        } while (node && node->its->rank == rank);
        if (many <= start) continue;
        const Exact rest = left - sum;
        if (rest <= NEXT_TO_NONE) {   // nothing for the others
            const float each = kept(left / sum);
            for (uint32_t i = start; i < many; i++) taken[i].share = kept((Exact)taken[i].share * each);
            return 0;
        }
        left = kept(rest);
    }
    return left;
}
template <int BY_KEYS, int BY_MOMENTS> Quaternion turned_by(const Taken &taken) {
    const Playing &its = *taken.its;
    const Motion &motion = *its.motion;
    if (motion.keys) {
        const Motion::Keys &keys = motion.keys[taken.bone];
        int32_t which;
        float along;
        tell(0xbb69e0, (void *)&its, motion.moments + keys.first, (uint32_t)keys.many, &which, &along);
        const Quaternion *const before = &its.motion->turns[keys.first + which];
        return along == 0 ? *before : between<BY_KEYS>(before[0], before[1], along);
    }
    const Quaternion *const before = &motion.turns[its.moment * motion.many + taken.bone];
    return its.along == 0 ? *before : between<BY_MOMENTS>(before[0], before[motion.many], its.along);
}
void __thiscall bone_now(const Player *self, Taken *taken, uint32_t bone, float *to) {
    g_repeats_zzzzzzzzd++;
    enum : uint32_t { EACH_BONE = 0x60, ITS_TURN = 0x10 };
    uint32_t many = 0;
    const float left = shared_out(self, taken, bone, many);
    const Quaternion &own = *(const Quaternion *)(self->body->bones + (uint16_t)bone * EACH_BONE + ITS_TURN);
    Quaternion now;
    if (!many) now = own;
    else {
        now = turned_by<321, 231>(taken[0]);
        float all = taken[0].share;
        for (uint32_t i = 1; i < many; i++) {
            all = kept((Exact)all + taken[i].share);
            const float much = kept((Exact)taken[i].share / all);
            const Quaternion another = turned_by<213, 3102>(taken[i]);
            now = between<3012>(now, another, much);
        }
        if (left > 0) now = between<3012>(own, now, left);
    }
    const auto [x, y, z, w] = now.v;
    const Exact twice_x = (Exact)x + x, twice_y = (Exact)y + y, twice_z = (Exact)z + z;
    const Exact xx = twice_x * x, xy = twice_y * x, wz = twice_z * w;
    const float xz = kept(twice_x * z), wx = kept(twice_x * w), yy = kept(twice_y * y), wy = kept(twice_y * w), yz = kept(twice_z * y), zz = kept(twice_z * z);
    const Exact but_x = 1.0f - xx;
    for (uint32_t r = 0; r < 3; r++) to[r * 4 + 3] = 0;
    to[0] = kept((1.0f - (Exact)yy) - zz), to[1] = kept(wz + xy), to[2] = kept((Exact)xz - wy);
    to[4] = kept(xy - wz), to[5] = kept(but_x - zz), to[6] = kept((Exact)yz + wx);
    to[8] = kept((Exact)wy + xz), to[9] = kept((Exact)yz - wx), to[10] = kept(but_x - yy);
}

// ---- 0x5c4eb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <int X, int Y, int Z> void put_onto(Place *its, const Matrix &pose) {   // from the piece's own
    if (!its) return;
    const Place at = *its;
    const auto part = [&](uint32_t row, uint32_t k) { return (Exact)(&at.x)[row] * pose[row * 4 + k]; };
    *its = {kept(summed<X>(part(0, 0), part(1, 0), part(2, 0)) + pose[12]), kept(summed<Y>(part(0, 1), part(1, 1), part(2, 1)) + pose[13]), kept(summed<Z>(part(0, 2), part(1, 2), part(2, 2)) + pose[14])};
}
template <int... ORDERS> void turned_onto(Turn *its, const Matrix &pose) {
    if (!its) return;
    const Turn turn = *its;
    uint32_t n = 0;
    const auto sum = [&]<int ORDER>() {
        const float *const row = (const float *)turn.rows[n / 3];
        const uint32_t k = n % 3;
        ((float *)its->rows[n / 3])[k] = kept(summed<ORDER>((Exact)row[0] * pose[k], (Exact)row[1] * pose[4 + k], (Exact)row[2] * pose[8 + k]));
        n++;
    };
    (sum.template operator()<ORDERS>(), ...);
}
// how far along a piece of track: where that is and how it is turned there, and the same for its two rails when they are asked for
bool __thiscall place_on_piece(uint8_t *self, float along, Place *middle, Turn *turn, uint32_t unknown, uint32_t how, Place *left, Turn *left_turn, Place *right, Turn *right_turn) {
    g_repeats_zzzzzzzzd++;
    enum : uint32_t { SHAPE = 0x40, SHAPE_KIND = 0x94, IS_BACKWARDS = 0x190, FLAGS = 0x18, TURNS_OVER = 0x10, KEEPS_RAILS = 0x10000, RAISED = 0x154 };
    enum How : uint32_t { PLAIN, ONLY_ITS, WITHOUT_RAILS, RAISED_TOO = 4 };
    constexpr float HALF_ROUND = 3.14159274f;
    void *const shape = ask<void *>(self + SHAPE, SHAPE_KIND);
    if (of<uint8_t>(0x5c1590, self) && !(in(shape, FLAGS) & KEEPS_RAILS)) how = WITHOUT_RAILS;
    if (!tell<uint8_t>(0xbc7940, shape, along, middle, turn, (uint32_t)self[IS_BACKWARDS], unknown, how, left, left_turn, right, right_turn)) return false;
    if (in(shape, FLAGS) & TURNS_OVER) {
        const bool is_past = of<Exact>(0xbc78f0, shape) * at<float>(0x10ee9a0) < along;
        if (self[IS_BACKWARDS] != (uint8_t)is_past)
            for (Turn *const its : (Turn *const[]){turn, left_turn, right_turn}) {
                if (!its && its != turn) continue;
                tell(0xbede50, its, HALF_ROUND);
                its->counted();
            }
    }
    Matrix pose;
    tell(0x5c0200, self, &pose, (uint32_t)(how == ONLY_ITS));
    put_onto<210, 201, 201>(middle, pose);
    put_onto<102, 102, 102>(left, pose);
    put_onto<102, 102, 102>(right, pose);
    turned_onto<201, 201, 210, 102, 102, 102, 102, 102, 102>(turn, pose);
    turned_onto<201, 201, 210, 210, 102, 102, 201, 201, 102>(left_turn, pose);
    turned_onto<201, 201, 102, 102, 102, 210, 102, 210, 210>(right_turn, pose);
    if (how != PLAIN && how != WITHOUT_RAILS && how != RAISED_TOO) return true;
    uint8_t *const ride = of<uint8_t *>(0x5d4950, of<void *>(0x5c0040, self));
    if (of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, ride))[1] < 2) return true;
    const float raised = in<float>(ride, RAISED);
    if (raised == 0) return true;
    const Place &up = turn->row(1);
    const Exact x = (Exact)raised * up.x;
    const float y = kept((Exact)raised * up.y), z = kept((Exact)raised * up.z);
    for (Place *const its : (Place *const[]){middle, left, right})
        if (its) *its = {kept(x + its->x), kept((Exact)y + its->y), kept((Exact)z + its->z)};
    return true;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xbb8430[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x3c, 0xd9, 0x05, 0xe0, 0x64, 0xf2};
REWRITE("RepeatsZZZZZZZZD::TurnBlended", 0xbb8430, first_0xbb8430, (&turn_blended), &g_repeats_zzzzzzzzd);
static const uint8_t first_0xbba430[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZD::BoneNow", 0xbba430, first_0xbba430, (&bone_now), &g_repeats_zzzzzzzzd);
static const uint8_t first_0x5c4eb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x8b, 0xd9, 0x8b, 0x43};
REWRITE("RepeatsZZZZZZZZD::PlaceOnPiece", 0x5c4eb0, first_0x5c4eb0, (&place_on_piece), &g_repeats_zzzzzzzzd);
