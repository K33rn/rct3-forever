// A chain of bones bent so that its end reaches a place, or points at one: each joint in turn turned a little, the last first, a few rounds.
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzw;

struct Point { float x, y, z; };
struct Exactly { Exact x, y, z; };
struct Bone {
    uint8_t unknown[0x10];
    float world[4][4];
    uint32_t marks;
    Bone *over;
    uint8_t unknown_two[0x68];
    float own[4][4];   // as it is on the one over it
    uint8_t turns[0x40], places[0x40];
};
static_assert(__builtin_offsetof(Bone, over) == 0x54 && __builtin_offsetof(Bone, own) == 0xc0 && __builtin_offsetof(Bone, turns) == 0x100);
template <int MORE> struct Joint {
    Bone *bone, *over;
    uint8_t unknown[8];
    float own[4][4], world[4][4];
    uint8_t unknown_two[MORE];
};
struct Reach {   // what is asked of a chain
    uint32_t which;
    int32_t up, many, rounds;   // its last bone so many over the one asked for
    float near_enough;
    int32_t ahead;   // which way its end points
};
struct Bones {
    uint8_t unknown[0xc];
    uint32_t many;
    Bone **all;
    uint8_t unknown_two[0x10];
    struct Marked { uint8_t unknown[0x10]; uint32_t bone; uint8_t unknown_two[0xc]; Point at; uint32_t unknown_three; } *marked;
    void *known;
    int32_t many_known;
};
static_assert(__builtin_offsetof(Bones, marked) == 0x24 && sizeof(Bones::Marked) == 0x30);
const float NEXT_TO_NOTHING = 9.99999968e-21f;

template <class J> void read(J *joints, int32_t many, Bone *bone) {
    const auto rows = [](float (&to)[4][4], const float (&from)[4][4]) {
        for (int r = 0; r < 4; r++) for (int c = 0; c < 3; c++) to[r][c] = from[r][c];
    };
    for (int32_t i = many - 1; i >= 0; i--) {
        J &its = joints[i];
        its.bone = bone, its.over = bone->over;
        rows(its.own, bone->world), rows(its.world, bone->own);
        bone = bone->over;
    }
    rows(joints[0].own, joints[0].world);   // (the first is held by nothing)
}
// how one way is turned onto another: what about (made one long), and by what angle
struct Turning { Point about; Exact angle; };
template <int ORDER, bool IS_Z_KEPT> Turning turned_onto(const Point &from, const Point &to) {
    Exact a = (Exact)from.z * to.y - (Exact)from.y * to.z, b = (Exact)from.x * to.z - (Exact)from.z * to.x, c = (Exact)from.y * to.x - (Exact)from.x * to.y;
    const Exact length = root(squared<ORDER>(a, b, c));
    if (length == 0) c = 1;
    else {
        const Exact by = 1.0f / length;
        a *= by, b *= by, c *= by;
    }
    const Exact to_along = (c * to.z + b * to.y) + a * to.x;
    const Exact to_x = to.x - a * to_along, to_y = to.y - (Exact)kept(b * to_along);
    const float to_z = kept((Exact)to.z - kept(c * to_along));
    const Exact from_along = summed<ORDER>(a * from.x, b * from.y, c * from.z);
    const Point off = {kept(from.x - a * from_along), kept((Exact)from.y - kept(b * from_along)), kept((Exact)from.z - kept(c * from_along))};
    const float x = kept((Exact)off.y * to_z - off.z * to_y), y = kept(off.z * to_x - (Exact)to_z * off.x);
    const Exact z = off.x * to_y - off.y * to_x;
    const Exact sine = summed<ORDER>(x * a, y * b, (IS_Z_KEPT ? (Exact)kept(z) : z) * c), cosine = summed<ORDER>(off.x * to_x, off.y * to_y, (Exact)off.z * to_z);
    Exact angle;
    __asm__("fpatan" : "=t"(angle) : "0"(cosine), "u"(sine) : "st(1)");
    return {{kept(a), kept(b), kept(c)}, kept(angle)};
}
void turned(Point &it, const Point &about, float angle) { it = *tell<const Point *>(0xbfb0b0, &it, &about, angle); }
// a joint turned: about, as seen from the one before it
template <class J> void joint_turned(J *joints, int32_t which, Point about, double angle, float much) {
    if (which > 0) {
        const auto &rows = joints[which - 1].world;
        const auto on = [&](int r) { return kept(((Exact)about.x * rows[r][0] + (Exact)about.z * rows[r][2]) + (Exact)about.y * rows[r][1]); };
        about = {on(0), on(1), on(2)};
    }
    if (!(much > NEXT_TO_NOTHING)) return;
    Exact it = angle;
    __asm__("fsin" : "+t"(it));
    const float sine = kept(it);
    it = angle;
    __asm__("fcos" : "+t"(it));
    const float cosine = kept(it);
    for (int r = 0; r < 3; r++) tell(0xbfb1c0, joints[which].own[r], &about, sine, cosine);
}
// where each joint is now, from the first on
template <int FIRST, int ACROSS, int REST, class J> void placed(J *joints, int32_t many) {
    float rows[3][3];
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) rows[r][c] = joints[0].world[r][c] = joints[0].own[r][c];
    for (int32_t i = 1; i < many; i++) {
        J &its = joints[i];
        const float (&at)[4] = its.own[3], (&before)[4] = joints[i - 1].world[3];
        const Exact x = (((Exact)kept((Exact)at[0] * rows[0][0]) + (Exact)at[1] * rows[1][0]) + (Exact)at[2] * rows[2][0]) + before[0];
        const auto place = [&](int c) { return kept((Exact)kept((Exact)kept((Exact)kept((Exact)at[0] * rows[0][c]) + kept((Exact)at[1] * rows[1][c])) + kept((Exact)at[2] * rows[2][c])) + before[c]); };
        const Point there = {kept(x), place(1), place(2)};
        its.world[3][0] = there.x, its.world[3][1] = there.y, its.world[3][2] = there.z;
        float now[3][3];
        for (int r = 0; r < 3; r++) {
            const float (&own)[4] = its.own[r];
            const auto part = [&](int k, int c) { return (Exact)own[k] * rows[k][c]; };
            now[r][0] = kept(summed<ACROSS>(part(0, 0), part(1, 0), part(2, 0)));
            for (int c = 1; c < 3; c++) now[r][c] = kept(r ? summed<REST>(part(0, c), part(1, c), part(2, c)) : summed<FIRST>(part(0, c), part(1, c), part(2, c)));
        }
        for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) rows[r][c] = its.world[r][c] = now[r][c];
    }
}
// told to the bones: how each is turned on the one over it
template <class J> void told(const J *joints, int32_t many, uint32_t from, float share, uint32_t x_first) {
    const auto &over = joints[0].over->own;
    struct { float rows[3][4]; } first;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) {
            const float (&row)[4] = joints[0].world[r];
            const Exact x = (Exact)row[0] * over[c][0], y = (Exact)row[1] * over[c][1], z = (Exact)row[2] * over[c][2];
            first.rows[r][c] = kept(x_first >> (r * 4 + c) & 1 ? summed<21>(x, y, z) : summed<210>(x, y, z));
        }
    float turn[4], room[4];
    tell(0xbee5b0, &first, turn);
    tell(0xc21520, joints[0].bone->turns, turn, from, share);
    for (int32_t i = 1; i < many; i++) {
        const void *const its = tell<const void *>(0xbee5b0, (void *)joints[i].own, room);
        tell(0xc21520, joints[i].bone->turns, its, from, share);
    }
}

// ---- 0xc29300 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall chain_reaches(Bones *self, const Reach *reach, const Point *target, uint32_t from, float share) {
    g_repeats_zzw++;
    if (share <= 0) return;
    using J = Joint<0>;
    static_assert(sizeof(J) == 0x90);
    J *const joints = ((J *(__cdecl *)(uint32_t))0xbcdfd0)(reach->many * sizeof(J));
    if (joints) ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))0x402b90)(joints, sizeof(J), reach->many, 0xc25610);
    const auto marked = [self](uint32_t which) -> const Bones::Marked * {
        const int32_t i = tell<int32_t>(0xc22b60, self->known, which, 0u, self->many_known);
        return i < 0 ? nullptr : self->marked + i;
    };
    const Bones::Marked *mark = marked(reach->which);
    if (!mark) mark = marked(tell(0xc23470, self, reach->which));
    Bone *bone = self->all[mark->bone];
    for (int32_t i = reach->up; i > 0; i--) bone = bone->over;
    read(joints, reach->many, bone);
    const float enough = kept((Exact)reach->near_enough * reach->near_enough);
    Point end = mark->at;
    for (int32_t round = 0; round < reach->rounds; round++) {
        if (squared<21>((Exact)end.x - target->x, (Exact)end.y - target->y, (Exact)end.z - target->z) < enough) break;
        for (int32_t i = reach->many - 1; i >= 0; i--) {
            const Turning turning = turned_onto<21, true>(end, *target);
            const Exact exactly = turning.angle / (i + 1);
            const float angle = kept(exactly), much = kept(__builtin_fabsl(exactly));
            const double closely = (double)exactly;
            if (!(__builtin_fabsl(exactly) < NEXT_TO_NOTHING)) turned(end, turning.about, angle);
            joint_turned(joints, i, turning.about, closely, much);
        }
        placed<21, 21, 210>(joints, reach->many);
    }
    told(joints, reach->many, from, share, 0x601);
    ((void(__cdecl *)(void *))0xbce010)(joints);
}

// ---- 0xc29ed0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall chain_points(Bones *self, const Reach *reach, const Point *target, uint32_t from, float share) {
    g_repeats_zzw++;
    if (share <= 0) return;
    const auto bone_of = [self](uint32_t which) { return which < self->many ? self->all[which] : nullptr; };
    Bone *bone = bone_of(reach->which);
    if (!bone) {
        if (!(reach->which & 0xfffff000)) return;
        bone = bone_of(tell(0xc23470, self, reach->which));
        if (!bone) return;
    }
    enum : uint32_t { NO_LONGER_STILL = 2 };
    if (!(bone->marks & NO_LONGER_STILL)) {
        Bone *it = bone;
        do {
            it->marks |= NO_LONGER_STILL;
            tell(0xc21380, it->turns, 1u);
            tell(0xc21380, it->places, 1u);
            it = it->over;
        } while (it && !(it->marks & 0x32));
    }
    of(0xc220e0, bone);
    Bone *last = bone->over;
    for (int32_t i = reach->up; i > 0; i--) last = last->over;
    if (last->marks & 0x30) return;
    using J = Joint<0x20>;
    static_assert(sizeof(J) == 0xb0);
    tell(0xc258a0, at<void *>(0x13e4924), reach->many);
    J *const joints = *at<J **>(0x13e4924);
    read(joints, reach->many, last);
    Point end = *(const Point *)bone->own[3], ahead = {};
    switch (reach->ahead) {
    case 0: ahead = *(const Point *)bone->own[2]; break;
    case 1: ahead = *(const Point *)bone->own[0]; break;
    case 2: ahead = *(const Point *)bone->own[1]; break;
    }
    const float enough = kept((Exact)reach->near_enough * reach->near_enough);
    for (int32_t round = 0; round < reach->rounds; round++) {
        Exact x = (Exact)target->x - end.x, y = (Exact)target->y - end.y, z = (Exact)target->z - end.z;
        const Exact length = root(squared<210>(x, y, z));
        if (length == 0) z = 1;
        else {
            const Exact by = 1.0f / length;
            x *= by, y *= by, z = kept(z * by);
        }
        if (squared<210>(kept(ahead.x - x), ahead.y - y, ahead.z - z) < enough) break;
        for (int32_t i = reach->many - 1; i >= 0; i--) {
            const Point there = {kept((Exact)target->x - end.x), kept((Exact)target->y - end.y), kept((Exact)target->z - end.z)};
            const Turning turning = turned_onto<210, false>(ahead, there);
            const Exact exactly = turning.angle / (i + 1);
            const float angle = kept(exactly), much = kept(__builtin_fabsl(exactly));
            const double closely = (double)exactly;
            const Point &joint = *(const Point *)joints[i].world[3];
            Point off = {kept((Exact)end.x - joint.x), kept((Exact)end.y - joint.y), kept((Exact)end.z - joint.z)};
            if (!(__builtin_fabsl(exactly) < NEXT_TO_NOTHING)) turned(off, turning.about, angle);
            end = {kept((Exact)joint.x + off.x), kept((Exact)joint.y + off.y), kept((Exact)joint.z + off.z)};
            if (!(much < NEXT_TO_NOTHING)) turned(ahead, turning.about, angle);
            joint_turned(joints, i, turning.about, closely, much);
        }
        placed<210, 210, 210>(joints, reach->many);
    }
    told(joints, reach->many, from, share, 0x20);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc29300[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3e, 0xff, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZW::ChainReaches", 0xc29300, first_0xc29300, (&chain_reaches), &g_repeats_zzw);
static const uint8_t first_0xc29ed0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x01, 0x00, 0x00, 0xd9, 0x45};
REWRITE("RepeatsZZW::ChainPoints", 0xc29ed0, first_0xc29ed0, (&chain_points), &g_repeats_zzw);
