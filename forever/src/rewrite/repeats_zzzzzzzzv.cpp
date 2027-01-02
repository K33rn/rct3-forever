// A patch of land joined to what is round it, and a skeleton read with what hangs on it
// (tested by tools/equiv/tests/repeats_zzzzzzzzv.inc).
#include "game_text.h"
#include "made_and_ended.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzv;

// ---- 0x8e16e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Corner : int { FIRST, SECOND, THIRD, FOURTH };   // of a square: left and right in front, left and right behind
struct LandSquare { float corners[4]; uint32_t unknown[2]; };
struct Patch {
    const uint8_t *land;
    int32_t left, top, right, bottom, last_column, last_row;
    float (*heights)[4];

    float around(int32_t column, int32_t row, Corner which) const { return (*(const LandSquare *const *)(land + 0x24))[row * land[ACROSS] + column].corners[which]; }
    bool has(int32_t column, int32_t row) const { return column >= left && column <= right && row >= top && row <= bottom; }
    float &own(int32_t column, int32_t row, Corner which) const { return heights[(row - top) * (right - left + 1) + column - left][which]; }
    float height(int32_t column, int32_t row, Corner which) const { return has(column, row) ? own(column, row, which) : around(column, row, which); }

    static void meets(float from, float &to) {
        if (__builtin_fabsl((Exact)from - to) < 0.00999999978f) to = from;
    }
    void four_meet(int32_t x, int32_t z) const;
    void at_left_edge(int32_t z) const;
    void at_right_edge(int32_t z) const;
    void at_front(int32_t x) const;
    void at_back(int32_t x) const;
};
// where four squares meet: those of their heights that are nearly the same are made the same. At two ends of the patch the game looks at another
// place than the one that is meant, and that is kept.
void Patch::four_meet(int32_t x, int32_t z) const {
    const int32_t columns[4] = {x, x - 1, x, x - 1}, rows[4] = {z, z, z - 1, z - 1};
    float all[4];
    for (int k = 0; k < 4; k++) all[k] = height(columns[k], rows[k], (Corner)k);
    if (x > right && z == top) all[FIRST] = around(x, z, SECOND), all[THIRD] = around(x - 1, z - 1, THIRD), all[FOURTH] = around(x, z - 1, FOURTH);
    if (x > right && z > bottom) all[FIRST] = around(left + 1, z, FIRST), all[SECOND] = around(left, z, SECOND), all[THIRD] = around(left + 1, z - 1, THIRD);
    tell(0x8e0c30, all, 0.00999999978f);
    for (int k = 0; k < 4; k++)
        if (has(columns[k], rows[k])) own(columns[k], rows[k], (Corner)k) = all[k];
}
// at an edge of the land only two meet (and the ends are left as they are where the patch has none beside it, or compared with another place)
void Patch::at_left_edge(int32_t z) const {
    if (z == top) return;
    if (z <= bottom) meets(own(0, z, FIRST), own(0, z - 1, THIRD));
    else meets(around(0, top + 1, FIRST), own(0, bottom, THIRD));
}
void Patch::at_right_edge(int32_t z) const {
    if (z == top) meets(around(left, top - 1, FOURTH), own(right, top, SECOND));
    else if (z <= bottom) meets(own(right, z, SECOND), own(right, z - 1, FOURTH));
    else meets(around(right, top + 1, SECOND), own(right, bottom, FOURTH));
}
void Patch::at_front(int32_t x) const {
    if (x > left) meets(height(x, 0, FIRST), own(x - 1, 0, SECOND));
}
void Patch::at_back(int32_t x) const {
    if (x == left) meets(around(x - 1, last_row, FOURTH), own(x, last_row, THIRD));
    else meets(height(x, last_row, THIRD), own(x - 1, last_row, FOURTH));
}
void __fastcall patch_joined(uint8_t *self) {
    g_repeats_zzzzzzzzv++;
    enum : uint32_t { PLACE = 0x194, HEIGHTS = 0x1ac, GRID = 0x54 };
    uint8_t *const all = called<uint8_t *>(0x40a090);
    made_known(all);
    const uint8_t *const land = in<const uint8_t *>(all, GRID), *const place = self + PLACE;
    const Patch patch = {land, place[0], place[1], place[2], place[3], land[ACROSS] - 1, land[ALONG] - 1, in<float(*)[4]>(self, HEIGHTS)};
    for (int32_t z = patch.top; z <= patch.bottom + 1; z++)
        for (int32_t x = patch.left; x <= patch.right + 1; x++) {
            const bool is_left = x == 0, is_right = x > patch.last_column, is_front = z == 0, is_back = z > patch.last_row;
            if ((is_left || is_right) && (is_front || is_back)) continue;
            if (is_left) patch.at_left_edge(z);
            else if (is_right) patch.at_right_edge(z);
            else if (is_front) patch.at_front(x);
            else if (is_back) patch.at_back(x);
            else patch.four_meet(x, z);
        }
}

// ---- 0xc2bac0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Bone {
    enum : uint32_t { IS_USED = 4, IS_DONE = 2, IS_TOP = 0x32, IS_LINKED = 0x40, IS_READ = 0x80 };
    Bits place;
    uint32_t unknown[0x11], is;
    Bone *parent, *after;
    Bone *first_below, *beside;
    const void *name;
    uint32_t unknown_two[2];
    Bits turn;
    uint32_t unknown_three[0x21];
    uint32_t moves[4];   // at 0x100
    Bits turn_at_rest;
    uint32_t unknown_four[5];
    float times;
    uint32_t moved;
    uint32_t unknown_five[2];
    uint32_t steps[4];   // at 0x140
    Bits place_at_rest;
    uint32_t unknown_six[5];
    float place_times;
    uint32_t place_moved;
    uint32_t unknown_seven[2];

    void used() {
        is |= IS_USED;
    }
    void marked() {   // and all that it hangs from
        for (Bone *one = this; one && !(one->is & (one == this ? (uint32_t)IS_DONE : (uint32_t)IS_TOP)); one = one->parent) {
            one->is |= IS_DONE;
            tell(0xc21380, one->moves, 1u), tell(0xc21380, one->steps, 1u);
        }
    }
};
static_assert(__builtin_offsetof(Bone, is) == 0x50 && __builtin_offsetof(Bone, name) == 0x64 && __builtin_offsetof(Bone, turn) == 0x70 && __builtin_offsetof(Bone, moves) == 0x100 && __builtin_offsetof(Bone, times) == 0x130 &&
              __builtin_offsetof(Bone, steps) == 0x140 && __builtin_offsetof(Bone, place_times) == 0x170 && sizeof(Bone) == 0x180);
struct Bones {
    uint32_t count;
    Bone **all;

    Bone *made(uint32_t which) {
        tell(0xc256f0, this, which);
        return all[which];
    }
    void used(uint32_t which) {
        made(which)->used();
        made(which)->marked();
    }
};
struct Chunks {   // what was read: numbered chunks of each kind
    void **table;
    uint8_t **words;
    enum Kind : uint32_t { A_BONE = 0x100, ON_ONE_BONE = 0x101, ON_FOUR_BONES = 0x104, LOOSE = 0x105 };

    template <class T> const T *of_kind(uint32_t kind, uint32_t which) {
        void *const *const found = tell<void *const *>(0xc2ca20, this, kind, which);
        return found ? (const T *)found[1] : nullptr;
    }
    int32_t many(uint32_t from, uint32_t to) {
        int32_t count = 0;
        for (uint32_t kind = from; kind <= to; kind++)
            for (uint32_t i = 0; tell(0xc2ca20, this, kind, i); i++) count++;
        return count;
    }
};
struct Number { int32_t is, among_same; };
struct Hung {   // a corner, and the bones that it follows
    enum : int32_t { MOST = 4 };
    Bits at;
    uint32_t none;
    int32_t more;
    struct Share { int32_t bone; float is; } shares[MOST];
    uint32_t unknown[3];
    Bits rest;
    uint32_t none_two;
};
static_assert(sizeof(Hung) == 0x50 && __builtin_offsetof(Hung, rest) == 0x40);
struct Loose {
    Bits at;
    uint32_t none;
    int32_t bone;
    uint32_t unknown[3];
    Bits rest;
    uint32_t none_two;
};
static_assert(sizeof(Loose) == 0x30 && __builtin_offsetof(Loose, rest) == 0x20);
template <class T> T *all_made(int32_t count) {
    T *const all = (T *)room_for_many((uint32_t)count * sizeof(T));
    if (all)
        for (int32_t i = 0; i < count; i++) all[i].none = all[i].none_two = NO_NUMBER;
    return all;
}
void moved_on(Hung &to, const Hung &from) { to.at = from.at, to.more = from.more, memcpy(to.shares, from.shares, sizeof to.shares), to.rest = from.rest; }
void moved_on(Loose &to, const Loose &from) { to.at = from.at, to.bone = from.bone, to.rest = from.rest; }
// a place for it among the others, by its number; those of the same number are counted from 0
template <class T> T &put_in_order(T *all, Number *numbers, int32_t count, int32_t number) {
    int32_t at = 0, before = -1;
    for (; at < count && numbers[at].is <= number; at++) before = numbers[at].is == number ? numbers[at].among_same : -1;
    for (int32_t i = count; i > at; i--) numbers[i] = numbers[i - 1];
    for (int32_t i = count; i > at; i--) moved_on(all[i], all[i - 1]);
    numbers[at] = {number, before + 1};
    return all[at];
}
struct Skeleton {
    uint32_t is_made;
    Chunks *from;
    uint8_t is_read, unknown[3];
    Bones bones;
    int32_t bone_count;
    Hung *hung;
    Number *hung_numbers;
    int32_t hung_count;
    Loose *loose;
    Number *loose_numbers;
    int32_t loose_count;

    void bones_read();
    void hung_read();
    void loose_read();
    void links_turned();
};
static_assert(__builtin_offsetof(Skeleton, hung) == 0x18 && __builtin_offsetof(Skeleton, loose_count) == 0x2c);
void Skeleton::bones_read() {
    struct Given {
        uint32_t number, parent;
        float turn[3][3];
        Bits place;
        int32_t name;
    };
    enum : uint32_t { NAMED = 5 };
    for (uint32_t i = 0; const Given *const given = from->of_kind<Given>(Chunks::A_BONE, i); i++) {
        const uint32_t number = given->number, parent = given->parent;
        if (number < bones.count && bones.all[number]) continue;
        Bone *const bone = bones.made(number);
        bone->parent = bones.made(parent);
        alignas(16) float turn[3][4];
        for (int r = 0; r < 3; r++) memcpy(turn[r], given->turn[r], sizeof given->turn[r]);
        const float *const a = turn[0], *const b = turn[1], *const c = turn[2];
        const Exact size = (((Exact)c[2] * b[1] - (Exact)c[1] * b[2]) * a[0] - ((Exact)b[0] * c[2] - (Exact)c[0] * b[2]) * a[1]) + ((Exact)b[0] * c[1] - (Exact)c[0] * b[1]) * a[2];
        if (size < 0.949999988f || size > 1.04999995f) {   // made square where it isn't (its name is asked for, and not said)
            Text name;
            ask(from, NAMED * 4, &name);
            tell(0xbedac0, turn, c, b);
        }
        bone->place = given->place;
        bone->name = (const uint32_t *)((const uint32_t *const *)from->words)[given->name >> 16] + (given->name & 0xffff);
        bone->place_at_rest = bone->place, bone->place_moved = 0, bone->place_times = 1;
        Bits room;
        bone->turn = bone->turn_at_rest = *tell<const Bits *>(0xbee5b0, turn, &room);
        bone->moved = 0, bone->times = 1;
        bone->beside = bone->parent->first_below, bone->parent->first_below = bone;
        bone->is |= Bone::IS_READ;
        bone_count++;
    }
}
void Skeleton::hung_read() {
    struct Given {
        float number;
        Bits at;
        struct { float bone; uint32_t share; } shares[Hung::MOST];   // (what is left is the last one's)
    };
    hung_count = from->many(Chunks::ON_ONE_BONE, Chunks::ON_FOUR_BONES);
    if (hung) ((void(__cdecl *)(void *))0xbce010)(hung);
    if (hung_numbers) ((void(__cdecl *)(void *))0xbce010)(hung_numbers);
    hung = all_made<Hung>(hung_count), hung_numbers = (Number *)room_for_many((uint32_t)hung_count * sizeof(Number));
    int32_t count = 0;
    for (uint32_t kind = Chunks::ON_ONE_BONE; kind <= Chunks::ON_FOUR_BONES; kind++)
        for (uint32_t i = 0; const Given *const given = from->of_kind<Given>(kind, i); i++) {
            Hung &one = put_in_order(hung, hung_numbers, count, whole(given->number));
            one.at = given->at, one.more = (int32_t)(kind - Chunks::ON_ONE_BONE);
            float left = 1;
            for (int32_t k = 0; k <= one.more; k++) {
                one.shares[k].bone = whole(given->shares[k].bone);
                if (k < one.more) *(uint32_t *)&one.shares[k].is = given->shares[k].share;
                else one.shares[k].is = left;
                bones.used((uint32_t)one.shares[k].bone);
                left = kept((Exact)left - one.shares[k].is);
            }
            count++;
        }
}
void Skeleton::loose_read() {
    struct Given { float number; Bits at; float bone; };
    loose_count = from->many(Chunks::LOOSE, Chunks::LOOSE);
    if (loose) ((void(__cdecl *)(void *))0xbce010)(loose);
    if (loose_numbers) ((void(__cdecl *)(void *))0xbce010)(loose_numbers);
    loose = all_made<Loose>(loose_count), loose_numbers = (Number *)room_for_many((uint32_t)loose_count * sizeof(Number));
    int32_t count = 0;
    for (uint32_t i = 0; const Given *const given = from->of_kind<Given>(Chunks::LOOSE, i); i++) {
        Loose &one = put_in_order(loose, loose_numbers, count, whole(given->number));
        one.at = given->at, one.bone = whole(given->bone);
        bones.used((uint32_t)one.bone);
        count++;
    }
}
void Skeleton::links_turned() {   // from each marked bone up, so that they can be gone through from the top down
    for (uint32_t i = 2; (int32_t)i < (int32_t)bones.count; i++) {
        Bone *const bone = bones.all[i];
        if (!bone || !(bone->is & Bone::IS_LINKED)) continue;
        Bone *last = bone, *next = bone->parent;
        for (; next->is & Bone::IS_LINKED; next = next->parent) {
            next->is &= ~(uint32_t)Bone::IS_LINKED;
            next->after = last;
            last = next;
        }
        bone->is &= ~(uint32_t)Bone::IS_LINKED;
        bone->after = next->after;
        next->after = last;
    }
}
void __thiscall skeleton_read(Skeleton *self, Chunks *from) {
    g_repeats_zzzzzzzzv++;
    of(0xc2b950, self);
    self->is_made = 1, self->from = from, self->is_read = 1;
    self->bones.all[1]->name = ((const void *const *)from->words)[2];
    self->bone_count = 2;
    self->bones_read(), self->hung_read(), self->loose_read(), self->links_turned();
    Matrix still = UNMOVED;
    tell(0xc21df0, self->bones.all[1], &still);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8e16e0[] = {0x83, 0xec, 0x48, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0xa2, 0x89, 0xb2, 0xff};
REWRITE("RepeatsZZZZZZZZV::PatchJoined", 0x8e16e0, first_0x8e16e0, (&patch_joined), &g_repeats_zzzzzzzzv);
static const uint8_t first_0xc2bac0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x98, 0xff, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZV::SkeletonRead", 0xc2bac0, first_0xc2bac0, (&skeleton_read), &g_repeats_zzzzzzzzv);
