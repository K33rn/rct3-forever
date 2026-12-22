// More functions the game has in nearly equal versions, each written once here (see near_twins.cpp), the larger ones: a skeleton's bones
// and what hangs on them, vertices moved by bones for the card, places changed in a line of things, controls given their looks.
#include <cstddef>
#include "exact_math.h"
#include "interfaces.h"

namespace {

volatile long g_near_twins_e;

float at_random() { return ((float(__cdecl *)())0x475180)(); }   // (0 to 1)
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
// products added in the order given, one digit each
inline Exact in_order(const Exact *products, const char *order) {
    Exact sum = products[order[0] - '0'];
    while (*++order) sum += products[*order - '0'];
    return sum;
}

// ---- a skeleton -------------------------------------------------------------------------------------------------------------
struct Turn { float now[4], to[4], from[4], part; uint32_t words[3]; };   // on the way from one to the other: how much of it is done
struct Bone {
    uint8_t before[0x10];
    float own[4][4];   // against its parent
    uint32_t flags;    // +0x50
    Bone *parent, *next;
    uint32_t words[2];
    float (*for_skin)[4];   // +0x64
    uint8_t between[0x18];
    float from_rest[4][4];  // +0x80
    float whole[4][4];      // +0xc0
    Turn turn, place;       // +0x100, +0x140
};
struct Joined { int32_t bone; float share; };
struct SkinVertex { float at[3]; uint32_t word; int32_t last; Joined joined[5]; uint32_t word3c; float now[4]; };
struct Pointer { float along[4]; int32_t bone; uint32_t words[3]; float now[4]; };   // a direction that turns with a bone
struct Skeleton {
    int32_t state;
    uint32_t word4;
    uint8_t to_begin;
    int32_t count;
    Bone **bones;   // +0x10
    uint32_t word14;
    SkinVertex *vertices;
    uint32_t word1c;
    int32_t vertex_count;
    Pointer *pointers;
    uint32_t word28;
    int32_t pointer_count;
};
static_assert(sizeof(SkinVertex) == 0x50 && sizeof(Pointer) == 0x30 && offsetof(Bone, place) == 0x140 && offsetof(Bone, whole) == 0xc0, "as the game has them");
enum { CHANGED = 1, SKINS = 4, MOVES = 8, NEEDED = 0x23, MOVED = 0x100 };

// the orders in which its compiler added each entry's products: by the columns, the first row's own when it differs
struct Orders { const char *first[4], *others[4], *skin[4][4]; };
const Orders WITH_CHOICE = {{"012", "021", "201", "120"}, {"012", "021", "210", "120"},
                            {{"3021", "1032", "3012", "0312"}, {"1032", "0321", "1032", "1032"}, {"1032", "0321", "1320", "1032"}, {"1032", "0321", "1230", "0132"}}};
const Orders NEEDED_ONLY = {{"102", "210", "201", "120"}, {"102", "021", "210", "120"},
                            {{"2103", "2310", "1230", "0213"}, {"0231", "1320", "1320", "3210"}, {"0231", "1320", "1320", "3210"}, {"2031", "2130", "1302", "3210"}}};

void bone_moved(Bone *bone) {
    Turn &turn = bone->turn, &place = bone->place;
    if (!(turn.part < 1.0f)) for (int i = 0; i < 3; i++) turn.now[i] = turn.to[i];
    else {
        float between[4];
        const float *const now = ((const float *(__fastcall *)(float *, const float *, const float *, float))0xc5a1f0)(between, turn.from, turn.to, turn.part);
        for (int i = 0; i < 3; i++) turn.now[i] = now[i];
    }
    if (!(place.part < 1.0f)) for (int i = 0; i < 3; i++) place.now[i] = place.to[i];
    else {
        const Exact left = 1.0f - (Exact)place.part;
        for (int i = 0; i < 3; i++) {
            const Exact to = (Exact)place.part * place.to[i];
            place.now[i] = kept((Exact)kept(left * place.from[i]) + (i < 2 ? kept(to) : to));
        }
    }
    for (int i = 0; i < 3; i++) bone->own[3][i] = place.now[i];
    tell(0xbee460, bone->own, (float *)turn.now);
    bone->flags |= MOVED;
}
void bone_placed(Bone *bone, const Orders &orders) {
    const float(*const on)[4] = bone->parent->whole;
    float whole[4][4];
    for (int row = 0; row < 4; row++)
        for (int column = 0; column < 4; column++) {
            Exact products[3];
            for (int i = 0; i < 3; i++) products[i] = (Exact)bone->own[row][i] * on[i][column];
            whole[row][column] = kept(in_order(products, (row ? orders.others : orders.first)[column]) + (Exact)on[3][column] * (row == 3 ? 1.0f : 0.0f));
        }
    __builtin_memcpy(bone->whole, whole, sizeof whole);
}
void bone_for_skin(Bone *bone, const Orders &orders) {
    float skin[4][4];
    for (int row = 0; row < 4; row++)
        for (int column = 0; column < 4; column++) {
            Exact products[4];
            for (int i = 0; i < 4; i++) products[i] = (Exact)bone->from_rest[row][i] * bone->whole[i][column];
            skin[row][column] = kept(in_order(products, orders.skin[row][column]));
        }
    __builtin_memcpy(bone->for_skin, skin, sizeof skin);
}
// each vertex where its bones have it. The game does four bones at a time and what is over one by one: where a sum is rounded to a
// float on the way depends on which of the four it is
void vertices_moved(Skeleton *self) {
    for (int32_t v = 0; v < self->vertex_count; v++) {
        SkinVertex &vertex = self->vertices[v];
        const int32_t count = vertex.last + 1, in_fours = count >= 4 ? count & ~3 : 0;
        const Exact px = vertex.at[0], py = vertex.at[1], pz = vertex.at[2];
        Exact x = 0, y = 0, z = 0;
        for (int32_t i = 0; i < count; i++) {
            const Joined &joined = (&vertex.joined[0])[i];
            const float(*const m)[4] = self->bones[joined.bone]->for_skin;
            const auto moved = [&](int c) { return ((pz * m[2][c] + py * m[1][c]) + px * m[0][c]) + m[3][c]; };
            const int step = i < in_fours ? i & 3 : 4;
            const Exact share = joined.share, dx = kept(moved(0) * share), dy = moved(1) * share, dz = (Exact)kept(moved(2)) * share;
            x += dx, y += step == 0 || step == 3 ? kept(dy) : dy, z += step == 4 ? dz : kept(dz);
            if (step == 1 || step == 2) x = kept(x);
            if (step >= 2) y = kept(y);
            if (step != 1) z = kept(z);
        }
        vertex.now[0] = kept(x), vertex.now[1] = kept(y), vertex.now[2] = kept(z);
    }
}
void pointers_turned(Skeleton *self) {
    for (int32_t i = 0; i < self->pointer_count; i++) {
        Pointer &pointer = self->pointers[i];
        const float(*const m)[4] = self->bones[pointer.bone]->for_skin;
        const auto part = [&](int axis, int c) { return (Exact)m[axis][c] * pointer.along[axis]; };
        const float x = kept((Exact)kept((Exact)kept(part(0, 0)) + kept(part(1, 0))) + kept(part(2, 0))), y = kept((Exact)kept(part(0, 1) + kept(part(1, 1))) + kept(part(2, 1))),
                    z = kept((part(0, 2) + kept(part(1, 2))) + kept(part(2, 2)));
        pointer.now[0] = x, pointer.now[1] = y, pointer.now[2] = z;
    }
}
void __thiscall skeleton_moved(Skeleton *self, int only_needed) {
    g_near_twins_e++;
    if (self->count) {
        if (self->to_begin) {
            self->to_begin = 0;
            for (Bone *bone = self->bones[0]->next; bone; bone = bone->next) bone->flags &= ~CHANGED;
        }
        for (Bone *bone = self->bones[0]->next; bone; bone = bone->next) {
            if (only_needed && !(bone->flags & NEEDED)) continue;
            if (bone->flags & MOVES) bone_moved(bone);
            bone_placed(bone, WITH_CHOICE);
            bone_for_skin(bone, WITH_CHOICE);
        }
    }
    vertices_moved(self);
    pointers_turned(self);
    self->state = 3;
}
void __thiscall skeleton_moved_as_needed(Skeleton *self) {
    g_near_twins_e++;
    for (Bone *bone = self->bones[0]->next; bone; bone = bone->next) {
        if (!(bone->flags & NEEDED)) continue;
        if (bone->flags & MOVES) bone_moved(bone);
        bone_placed(bone, NEEDED_ONLY);
        if (bone->flags & SKINS) bone_for_skin(bone, NEEDED_ONLY);
    }
    vertices_moved(self);
    pointers_turned(self);
    self->state = 3;
}

// ---- vertices moved by up to four bones, for the card -----------------------------------------------------------------------
// runs of vertices: the sizes of a vertex before and after, then for each run its vertices times four and how many bones each has, less
// one; 0 and a number for so many to pass over, 0 and 0 at the end. BONES, SHARES and COLOUR: where a vertex has them, after its one or
// two directions; then the orders of sums (exact_math.h): the place's first and other two by the first bone, the other two by more, a
// direction's first
template <uint32_t BONES, uint32_t SHARES, uint32_t COLOUR, int FIRST_X, int FIRST_YZ, int MORE_YZ, int TURNED_X>
void __fastcall vertices_for_card(const float (*bones)[4][4], const float *times, float strength, const float *plus, const uint16_t *runs, const uint8_t *from, uint8_t *to) {
    g_near_twins_e++;
    const uint32_t size = runs[0], size_after = runs[1];
    int32_t opaque = whole((Exact)strength * 255.0f);
    opaque = opaque < 0 ? 0 : opaque > 255 ? 255 : opaque;
    const Exact times_u = times[0], times_v = times[1], plus_u = plus[0];
    const float plus_v = plus[1];
    for (runs += 3;;) {
        if (!*runs) {
            const uint32_t over = runs[1];
            if (!over) return;
            from += over * size, to += over * size_after, runs += 2;
            continue;
        }
        const uint32_t more = *runs & 3;
        for (const uint8_t *const end = from + (*runs++ >> 2) * size; from < end; from += size, to += size_after) {
            const float *const p = (const float *)from, *const uv = (const float *)(from + COLOUR + 4);
            const float(*const first)[4] = bones[from[BONES]];
            float *const out = (float *)to;
            const Exact x = p[0], y = p[1], z = p[2];
            Exact ax = summed<FIRST_X>(x * first[0][0], y * first[1][0], z * first[2][0]) + first[3][0];
            Exact ay = summed<FIRST_YZ>(x * first[0][1], y * first[1][1], z * first[2][1]) + first[3][1];
            Exact az = summed<FIRST_YZ>(x * first[0][2], y * first[1][2], z * first[2][2]) + first[3][2];
            if (more) {
                const auto share = [&](uint32_t i) { return (Exact)from[SHARES + i] * 0.003921568859368563f; };
                const float own = kept(share(0));
                ax *= own, ay *= own, az = kept(az * own);
                for (uint32_t k = 2; k <= more + 1; k++) {   // (the second bone last)
                    const uint32_t i = k <= more ? k : 1;
                    const float(*const m)[4] = bones[from[BONES + i]];
                    const Exact s = i == 1 ? kept(share(1)) : share(i);
                    ax += (((z * m[2][0] + y * m[1][0]) + x * m[0][0]) + m[3][0]) * s;
                    ay += (summed<MORE_YZ>(x * m[0][1], y * m[1][1], z * m[2][1]) + m[3][1]) * s;
                    az += (summed<MORE_YZ>(x * m[0][2], y * m[1][2], z * m[2][2]) + m[3][2]) * s;
                    az = kept(az);
                }
            }
            out[0] = kept(ax), out[1] = kept(ay), out[2] = kept(az);
            // the directions by the first bone alone; the second's last part is lost to the number after it, as in the game
            const uint32_t AFTER = BONES / 4 - (BONES > 0x18);
            for (uint32_t n = 3; n < AFTER; n += 3) {
                const auto turned = [&](int axis, int c) { return (Exact)p[n + axis] * first[axis][c]; };
                out[n] = kept(summed<TURNED_X>(turned(0, 0), turned(1, 0), turned(2, 0)));
                for (int c = 1; c < 3; c++) out[n + c] = kept((turned(2, c) + turned(1, c)) + turned(0, c));
            }
            if (BONES > 0x18) ((uint32_t *)out)[8] = ((const uint32_t *)from)[9];
            ((uint32_t *)out)[AFTER] = (*(const uint32_t *)(from + COLOUR) & 0xffffff) | (((from[COLOUR + 3] + 1) * (uint32_t)opaque) << 16 & 0xff000000);
            out[AFTER + 1] = kept(times_u * uv[0] + plus_u), out[AFTER + 2] = kept(times_v * uv[1] + plus_v);
        }
    }
}

// ---- a thing changes places with one beside it, and goes to that end of the line -------------------------------------------
struct Line { uint32_t id, before, after, moved, assign, make, to_first, to_last; bool either; };   // (each keeps the one before and the one after; `either`: the one before will do when none is after)
constexpr Line LINE_A = {0x1342680, 0x120, 0x13c, 0x15c, 0xa11350, 0xa11af0, 0xa11680, 0xa11570, false}, LINE_B = {0x134269c, 0x110, 0x12c, 0x14c, 0xa14b70, 0xa15390, 0, 0, true};
template <const Line &LINE> uint8_t *beside(uint8_t *thing, uint32_t side) { return kept_part<LINE.id>(thing + side + 4); }
template <const Line &LINE> void set_beside(uint8_t *thing, uint32_t side, uint8_t *other) {
    uint32_t reference[7];
    tell(LINE.make, reference, other);
    tell(LINE.assign, thing + side, (uint32_t *)reference);
    tell(0x40f730, reference);
}
template <const Line &LINE> uint8_t *__thiscall place_changed(uint8_t *self) {
    g_near_twins_e++;
    bool later = at_random() < 0.5f;
    if (LINE.either && later && !beside<LINE>(self, LINE.after)) later = false;
    const uint32_t side = later ? LINE.after : LINE.before, back = later ? LINE.before : LINE.after;
    uint8_t *const other = beside<LINE>(self, side);
    if (!other) return nullptr;
    tell(LINE.assign, other + back, self + back);
    if (beside<LINE>(self, back)) {   // (looked for again once the reference is made)
        uint32_t reference[7];
        tell(LINE.make, reference, other);
        tell(LINE.assign, beside<LINE>(self, back) + side, (uint32_t *)reference);
        tell(0x40f730, reference);
    }
    field(other, 0x68) = field(self, 0x68), field(other, 0x6c) = field(self, 0x6c), field(other, 0x70) = 0;
    for (uint32_t at = 0xf0; at <= 0xf8; at += 4) field(other, at) = field(self, at);
    uint8_t *end = other;
    const bool first = at_random() < 0.5f;
    const uint32_t outward = first ? LINE.before : LINE.after, inward = first ? LINE.after : LINE.before;
    while (beside<LINE>(end, outward)) end = beside<LINE>(end, outward);
    set_beside<LINE>(self, inward, end);
    set_beside<LINE>(self, outward, nullptr);
    set_beside<LINE>(end, outward, self);
    if (const uint32_t then = first ? LINE.to_first : LINE.to_last) tell(then, self);
    other[LINE.moved] = 1, self[LINE.moved] = 0;
    return other;
}

// ---- a control given the looks it does not have yet --------------------------------------------------------------------------
// a new thing of the control's, kept at `slot`
void look_kept(uint8_t *slot, uint32_t size, uint32_t make, uint32_t table, uint32_t assign) {
    void *const room = memory(size);
    void *const made = room ? tell<void *>(make, room, 0u, 0u, 0u) : nullptr;
    kept_anew(slot, table, made, assign);
}
struct Look { uint32_t slot; float value; uint32_t colour; };   // (a colour when it has one)
template <uint32_t WIDTH> void looks_given(uint8_t *self, const Look (&looks)[4]) {
    g_near_twins_e++;
    for (const Look &look : looks) {
        uint8_t *const slot = self + look.slot;
        if (kept_part<0x13ce450>(slot + 4)) continue;
        look_kept(slot, 0x58, 0x9900a0, 0xf7ff1c, 0x98a770);
        void *const room = memory(0x48);
        void *const value = !room ? nullptr : look.colour ? tell<void *>(0xac7150, room, 0u, 0u, 0u, look.colour) : tell<void *>(0xac6ed0, room, 0u, 0u, 0u, look.value);
        tell(0x991c30, kept_part<0x13ce450>(slot + 4), kept((Exact)field<float>(self, WIDTH) * 0.5f), value);
    }
}
void __thiscall looks_and_more(uint8_t *self) {
    static const Look LOOKS[4] = {{0x5c, 0.5f, 0}, {0x94, 1.005f, 0}, {0xb0, 0.5f, 0}, {0x78, 0, 0xff334cff}};
    looks_given<0x44>(self, LOOKS);
    if (!kept_part<0x13ce55c>(self + 0xd4)) look_kept(self + 0xd0, 0x68, 0xae5ec0, 0xf95388, 0xad8380);
    tell(0xad86a0, self);
}
void __thiscall looks_only(uint8_t *self) {
    static const Look LOOKS[4] = {{0x48, 0, 0}, {0x64, 1.005f, 0}, {0x9c, 10, 0}, {0x80, 0, 0xffffffff}};
    looks_given<0x40>(self, LOOKS);
    tell(0xaf46c0, self);
}

// ---- where something stands by a piece of track: at a height, so far ahead of its middle and so far to the side ------------
struct Placement { float side[3]; uint32_t word0c; uint32_t word10; float up; uint32_t words[2]; float ahead[3]; uint32_t word2c; float at[3], one; };
template <class Height> void placed_by(uint8_t *self, Placement *to, Height height_of, float ahead_by, float side_by) {
    float middle[3], side[3] = {1, 0, 0}, ahead[3] = {0, 0, 1};
    tell(0xaae430, self, (float *)middle);
    const float *const x = (const float *)0x10f2e90, *const z = (const float *)0x10f2eb0;
    const auto facing = [&](const float *a, float times_a, const float *s, float times_s) { for (int i = 0; i < 3; i++) ahead[i] = a[i] * times_a, side[i] = s[i] * times_s; };
    switch (field(self, 0x130)) {
    case 1: facing(x, -1, z, 1); break;
    case 2: facing(z, 1, x, 1); break;
    case 4: facing(x, 1, z, -1); break;
    case 8: facing(z, -1, x, -1); break;
    }
    const Exact height = height_of(), flat = height * 0.0f;
    const auto near_by = [&](int i, float up) { return kept((Exact)middle[i] + kept((Exact)kept((Exact)kept((Exact)side[i] * side_by) + up) + kept((Exact)ahead[i] * ahead_by))); };
    const float at_x = kept(((flat + (Exact)side[0] * side_by) + (Exact)ahead[0] * ahead_by) + middle[0]), at_y = near_by(1, kept(height)), at_z = near_by(2, kept(flat));
    for (int i = 0; i < 3; i++) to->side[i] = side[i], to->ahead[i] = ahead[i];
    to->word0c = to->word10 = to->words[0] = to->words[1] = to->word2c = 0;
    to->up = to->one = 1;
    to->at[0] = at_x, to->at[1] = at_y, to->at[2] = at_z;
}
float own_height(uint8_t *self) { return field<float>(field<void *>(kept_part<0x13ce3f8>(self + 0x180), 0xc0), 0x1bc); }
template <int AHEAD_BY, int SIDE_BY_TENTHS> Placement *__thiscall placed_at_height(uint8_t *self, Placement *to, float height) {   // (from the piece's own)
    g_near_twins_e++;
    const int32_t levels = whole(kept(below(kept((Exact) * (const float *)0x1106d08 * height)))) - field<int32_t>(self, 0x134);
    const float above = kept((Exact)levels * 1.0f);
    placed_by(self, to, [=] { return (Exact)above + own_height(self); }, AHEAD_BY, SIDE_BY_TENTHS / 10.0f);
    return to;
}
Placement *__thiscall placed_beside(uint8_t *self, Placement *to) {
    g_near_twins_e++;
    placed_by(self, to, [=] { return (Exact)own_height(self); }, -0.15f, -0.55f);
    return to;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc26020[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsE::SkeletonMoved", 0xc26020, first_0xc26020, (&skeleton_moved), &g_near_twins_e);
static const uint8_t first_0xc26ef0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsE::SkeletonMovedAsNeeded", 0xc26ef0, first_0xc26ef0, (&skeleton_moved_as_needed), &g_near_twins_e);
static const uint8_t first_0xbf2880[] = {0x83, 0xec, 0x24, 0xd9, 0x44, 0x24, 0x28, 0x53, 0xd8, 0x0d, 0xc0, 0x64, 0xf2, 0x00};
REWRITE("NearTwinsE::VerticesForCardBF2880", 0xbf2880, first_0xbf2880, (&vertices_for_card<0x18, 0x1c, 0x20, 12, 102, 201, 201>), &g_near_twins_e);
static const uint8_t first_0xbf2290[] = {0x83, 0xec, 0x24, 0xd9, 0x44, 0x24, 0x28, 0x53, 0xd8, 0x0d, 0xc0, 0x64, 0xf2, 0x00};
REWRITE("NearTwinsE::VerticesForCardBF2290", 0xbf2290, first_0xbf2290, (&vertices_for_card<0x18, 0x1a, 0x1c, 12, 102, 201, 120>), &g_near_twins_e);
static const uint8_t first_0xa123b0[] = {0x6a, 0xff, 0x68, 0x50, 0x9d, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsE::PlaceChangedA123B0", 0xa123b0, first_0xa123b0, (&place_changed<LINE_A>), &g_near_twins_e);
static const uint8_t first_0xa158d0[] = {0x6a, 0xff, 0x68, 0x70, 0x9f, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsE::PlaceChangedA158D0", 0xa158d0, first_0xa158d0, (&place_changed<LINE_B>), &g_near_twins_e);
static const uint8_t first_0xada110[] = {0x6a, 0xff, 0x68, 0xdb, 0xb5, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsE::LooksAndMore", 0xada110, first_0xada110, (&looks_and_more), &g_near_twins_e);
static const uint8_t first_0xaf6d60[] = {0x6a, 0xff, 0x68, 0x78, 0xe2, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsE::LooksOnly", 0xaf6d60, first_0xaf6d60, (&looks_only), &g_near_twins_e);
static const uint8_t first_0xab3220[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsE::PlacedAtHeightAB3220", 0xab3220, first_0xab3220, (&placed_at_height<0, 5>), &g_near_twins_e);
static const uint8_t first_0xab35b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsE::PlacedAtHeightAB35B0", 0xab35b0, first_0xab35b0, (&placed_at_height<5, 0>), &g_near_twins_e);
static const uint8_t first_0xab2ec0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsE::PlacedBeside", 0xab2ec0, first_0xab2ec0, (&placed_beside), &g_near_twins_e);
static const uint8_t first_0xbf2e70[] = {0x83, 0xec, 0x28, 0xd9, 0x44, 0x24, 0x2c, 0x53, 0xd8, 0x0d, 0xc0, 0x64, 0xf2, 0x00};
REWRITE("NearTwinsE::VerticesForCardBF2E70", 0xbf2e70, first_0xbf2e70, (&vertices_for_card<0x28, 0x2a, 0x2c, 12, 210, 201, 102>), &g_near_twins_e);
static const uint8_t first_0xbf3500[] = {0x83, 0xec, 0x28, 0xd9, 0x44, 0x24, 0x2c, 0x53, 0xd8, 0x0d, 0xc0, 0x64, 0xf2, 0x00};
REWRITE("NearTwinsE::VerticesForCardBF3500", 0xbf3500, first_0xbf3500, (&vertices_for_card<0x28, 0x2c, 0x30, 201, 201, 210, 102>), &g_near_twins_e);
