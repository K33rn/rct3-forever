// More functions the game has in nearly equal versions, each written once here (see near_twins.cpp): groups of models shown as two
// meshes, a row of three numbers to change with a button, what is linked to its neighbours taken out, the end of a path as a matrix.
#include "exact_math.h"
#include "game_text.h"
#include "model_vertices.h"

namespace {

volatile long g_near_twins_j;

// ---- groups of models, the still ones and those moved by bones, each kind shown as one mesh ----------------------------------
struct Still { const Model *model; uint32_t words[3]; float where[4][4]; uint32_t in_picture; const float (*moved)[4][4]; float opaque; uint32_t more; };
using BonedModel = ModelOf<uint16_t>;
// what is moved by bones, as four lists have it: how much is seen through it, and what its picture is multiplied by and moved
struct Boned {
    uint32_t shape, which, in_picture, word;
    float opaque() const { return 1.0f; }
    void picture_set(uint32_t how, float *times, float *plus) const {
        if (how & ANIMATED) part_of_picture(in_picture, times, plus);
    }
};
struct BonedClear : Boned {
    float seen;
    float opaque() const { return seen; }
};
struct BonedOnGround {
    uint32_t shape, which, in_picture, picture, word;
    float opaque() const { return 1.0f; }
    void picture_set(uint32_t how, float *times, float *plus) const {
        if (how & ANIMATED) part_of_picture(in_picture, times, plus);
        else if (how & ON_GROUND) {
            Placed placed;
            place_on_ground(placed, picture, how);
            times[0] = placed.times_u, times[1] = placed.times_v, plus[0] = placed.x, plus[1] = placed.z;
        }
    }
};
struct BonedOnGroundClear : BonedOnGround {
    float seen;
    float opaque() const { return seen; }
};
struct BonedPlain {
    uint32_t shape, which;
    float seen;
    float opaque() const { return seen; }
    void picture_set(uint32_t, float *, float *) const {}
};
struct Shape { struct { uint32_t words[15]; const BonedModel *const *models; const uint16_t *const *runs; } *parts; const float (*bones)[4][4]; };   // (runs: each after how many bones)
using MovedByBones = void(__fastcall *)(const float (*bones)[4][4], const float *times, float opaque, const float *plus, const uint16_t *runs, const ModelVertex *from, ModelVertex *to);
// what is waiting in a list: how many there are and the counts of vertices and numbers
struct Counts { int32_t count; uint32_t vertex_count, number_count; };

inline Shape *shape_of(uint32_t id) { return tell<Shape *>(0x40c380, *(void **)0x10ffa14, id); }

void mesh_shown(void *vertices, void *numbers, uint32_t count, bool both, uint32_t list) {
    if (both) card_shown(vertices, numbers, count, list);
    card_dropped(vertices);
    card_dropped(numbers);
}
void emptied(Counts &list) { list.count = 0, list.vertex_count = 0, list.number_count = 0; }

template <bool CLEAR, class STILL, class MOVING> void still_shown(const Still *const &things, Counts &list) {
    void *const vertices = card_vertices(list.vertex_count);
    ModelVertex *to = card_opened<ModelVertex>(vertices, list.vertex_count);
    const bool written = to;
    if (to) {
        for (int32_t i = 0; i < list.count; i++) {
            const Still &one = things[i];
            const uint32_t opaque = CLEAR ? opaque_bits(one.opaque) : 0;
            if (one.model->how & ANIMATED) to = moving_written<MOVING, CLEAR, 201>(*one.model, one.where, one.in_picture, opaque, to);
            else to = still_written<STILL, CLEAR>(*one.model, one.where, one.moved, opaque, to);
        }
        card_closed(vertices);
    }
    void *const numbers = card_numbers(list.number_count);
    const bool numbered = numbers_copied(numbers, list.number_count, list.count, [&](int32_t i) { return things[i].model; });
    mesh_shown(vertices, numbers, list.number_count, written && numbered, 0x1408b88);
    emptied(list);
}
template <class BONED> void boned_shown(const BONED *const &things, Counts &list) {
    void *const vertices = card_vertices(list.vertex_count);
    ModelVertex *to = card_opened<ModelVertex>(vertices, list.vertex_count);
    const bool written = to;
    if (to) {
        for (int32_t i = 0; i < list.count; i++) {
            const BONED &one = things[i];
            Shape *const shape = shape_of(one.shape);
            const BonedModel *const model = shape->parts->models[one.which];
            float times[2] = {1.0f, 1.0f}, plus[2] = {};
            one.picture_set(model->how, times, plus);
            const uint16_t *const runs = shape->parts->runs[one.which];
            tell(0xcc66b0, shape);
            // (a function for each way a vertex may be laid out, twice)
            const MovedByBones moved = ((const MovedByBones *)0x10f2db0)[*runs + *(volatile uint32_t *)0x13d2888 * 8];
            moved(shape->bones, times, one.opaque(), plus, runs + 1, model->vertices, to);
            to += model->vertex_count;
        }
        card_closed(vertices);
    }
    void *const numbers = card_numbers(list.number_count);
    const bool numbered = numbers_copied(numbers, list.number_count, list.count, [&](int32_t i) {
        const BONED &one = things[i];
        return shape_of(one.shape)->parts->models[one.which];
    });
    mesh_shown(vertices, numbers, list.number_count, written && numbered, 0x1400318);
    emptied(list);
}

// LISTS: where a group has them, 0x20 bytes apart; WAITING: where it is kept that there is something to show
template <uint32_t LISTS, uint32_t WAITING, class BONED, class STILL, class MOVING> void __fastcall groups_shown(uint8_t *self) {
    g_near_twins_j++;
    for (int32_t i = 0; i < field<int32_t>(self, 0x20); i++) {
        uint8_t *const group = field<uint8_t *>(self, 0x1c) + i * 0x58;
        if (field<int32_t>(group, 0) <= 0) continue;
        const bool CLEAR = sizeof(BONED) > sizeof(Boned);
        Counts &still = field<Counts>(group, LISTS + 4), &boned = field<Counts>(group, LISTS + 0x24);
        const auto looks_set = [group] { tell(0x9f8b40, field<void *>(singleton(0x425920), 0x78), field(group, 8), field(group, 0xc)); };
        if (still.count > 0 || boned.count > 0) looks_set();
        if (still.count > 0) {
            if (CLEAR) looks_set();   // (again)
            still_shown<CLEAR, STILL, MOVING>(field<const Still *>(group, LISTS), still);
        }
        if (boned.count > 0) boned_shown(field<const BONED *>(group, LISTS + 0x20), boned);
    }
    field(self, WAITING) = 0;
}
// a list of its own, with its counts 0xc bytes on
template <class BONED, uint32_t LIST> void __stdcall boned_waiting_shown(uint8_t *self) {
    g_near_twins_j++;
    boned_shown(field<const BONED *>(self, LIST), field<Counts>(self, LIST + 0xc));
}

// ---- flat pictures turned to look out along their own way ----------------------------------------------------------------------
struct Flat { float at[3]; uint32_t word; float ahead[3]; uint32_t word1c, grey; float left, top, right, bottom, u_left, v_top, u_right, v_bottom; uint32_t more[3]; };
static_assert(sizeof(Flat) == 0x50, "one after another");
struct FlatCorner { float at[3]; uint32_t colour; float u, v; };
int32_t level_of(float part) { return whole(kept(below(kept((Exact)part * 255.0f)))); }
struct Levels { int32_t red, green, blue; };
// UP: the way that is up for all of them
void flat_written(const Flat &flat, const float *up, const Levels &levels, FlatCorner *to) {
    const float *const n = flat.ahead, *const p = flat.at;
    Exact sx = (Exact)up[2] * n[1] - (Exact)n[2] * up[1], sy = (Exact)n[2] * up[0] - (Exact)up[2] * n[0];
    const Exact across = (Exact)up[1] * n[0] - (Exact)up[0] * n[1];
    float sz = kept(across);
    Exact tx = across * up[1] - sy * up[2], ty = sx * up[2] - (Exact)sz * up[0];
    const Exact along = sy * up[0] - sx * up[1];
    float tz;
    const Exact side = root((sx * sx + (Exact)sz * sz) + sy * sy);
    if (side == 0.0f) sz = 1;
    else {
        const Exact by = 1.0f / side;
        sx *= by, sy *= by, sz = kept(sz * by);
    }
    const Exact length = root((tx * tx + along * along) + ty * ty);
    if (length == 0.0f) tz = 1;
    else {
        const Exact by = 1.0f / length;
        tx *= by, ty *= by, tz = kept(along * by);
    }
    const uint32_t colour = ((flat.grey * levels.red & 0xffffff00) | 0xffff0000) << 8 | (flat.grey * levels.green & 0xff00) | flat.grey * levels.blue >> 8;
    for (int i = 0; i < 4; i++) {
        const float w = i & 1 ? flat.right : flat.left, h = i & 2 ? flat.top : flat.bottom;
        FlatCorner &c = to[i];
        if (i < 3) {
            const float x = kept(sx * w + p[0]), y = kept((Exact)kept(sy * w) + p[1]), z = kept((Exact)kept((Exact)sz * w) + p[2]);
            c.at[0] = kept((Exact)x + kept(tx * h)), c.at[1] = kept((Exact)y + kept(ty * h)), c.at[2] = kept(z + (Exact)tz * h);
        } else {   // (the last is rounded in other places)
            const float x = kept((Exact)kept(sx * w) + p[0]), y = kept(sy * w + p[1]);
            c.at[0] = kept((Exact)x + kept(tx * h)), c.at[1] = kept((Exact)y + kept(ty * h)), c.at[2] = kept(((Exact)sz * w + p[2]) + kept((Exact)tz * h));
        }
        c.colour = colour;
        __builtin_memcpy(&c.u, i & 1 ? &flat.u_right : &flat.u_left, 4);
        __builtin_memcpy(&c.v, i & 2 ? &flat.v_top : &flat.v_bottom, 4);
    }
}
void flats_shown(const Flat *flats, int32_t count, const float *up, const float *colour) {
    void *const vertices = card_vertices(count * 4, 0x1201);
    FlatCorner *corners = card_opened<FlatCorner>(vertices, count * 4);
    if (corners) {
        const Levels levels = {level_of(colour[0]), level_of(colour[1]), level_of(colour[2])};
        for (int32_t i = 0; i < count; i++) flat_written(flats[i], up, levels, corners + i * 4);
        card_closed(vertices);
    }
    void *const numbers = card_numbers(count * 6);
    uint16_t *to = card_opened<uint16_t>(numbers, count * 6);
    if (to) {
        const int two_triangles[] = {0, 1, 2, 2, 1, 3};
        for (int32_t i = 0; i < count; i++)
            for (int corner : two_triangles) *to++ = (uint16_t)(i * 4 + corner);
        card_closed(numbers);
    }
    if (corners && to) card_shown<true>(vertices, numbers, 0x40000000, 0x10ff9cc);
    card_dropped(vertices);
    card_dropped(numbers);
}
void __thiscall flats_shown_in_lots(uint8_t *self, const float *up, const float *colour) {   // (of no more than 16-bit numbers can tell apart)
    g_near_twins_j++;
    const int32_t MOST = 0x3fff, count = field<int32_t>(self, 0x4c);
    for (int32_t from = 0; from < count; from += MOST) flats_shown(field<const Flat *>(self, 0x40) + from, count - from < MOST ? count - from : MOST, up, colour);
    field(self, 0x4c) = 0;
}
void __thiscall flats_shown_at_once(uint8_t *self, const float *up, uint32_t, float red, float green, float blue, uint32_t) {
    g_near_twins_j++;
    const float colour[] = {red, green, blue};
    flats_shown(field<const Flat *>(self, 0x28), field<int32_t>(self, 0x24), up, colour);
    field(self, 0x24) = 0;
}

// ---- three numbers in a row, each to be changed, and a button -----------------------------------------------------------------
struct Listener { const void *const *calls; int32_t holders; void *owner; };
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
// MAKE_...: the makers of the three; APART: each has a number of its own, else they are parts of one
struct Floats { static const uint32_t CALLS = 0xfc0598, PRESSED = 0xfbf74c, X = 0xcaab80, Y = 0xcaab80, Z = 0xcaab80; static const bool APART = true; };
struct Colour { static const uint32_t CALLS = 0xfc04a8, PRESSED = 0xfbf744, X = 0xcabc00, Y = 0xcac0d0, Z = 0xcac5a0; static const bool APART = false; };
template <class KIND> uint8_t *__thiscall three_numbers_made(uint8_t *self, uint32_t above, uint8_t *values, uint32_t a, uint32_t b, uint32_t c, uint32_t name, uint32_t d) {
    g_near_twins_j++;
    tell(0xcab640, self, above, name);
    field(self, 0) = KIND::CALLS;
    field<uint8_t *>(self, 0x100) = values;
    const auto put_in = [self](void *what) { ask(field<void *>(self, 0xe4), 0xbc, what); };
    const uint32_t makers[] = {KIND::X, KIND::Y, KIND::Z}, names[] = {0xfc04a4, 0xfc04a0, 0xfc049c};
    for (uint32_t i = 0; i < 3; i++) {
        void *const room = memory(0xe0);
        put_in(room ? tell<void *>(makers[i], room, names[i], field(self, 0xec), values + (KIND::APART ? i * 4 : 0), a, b, c, d) : nullptr);
    }
    void *const room = memory(0x100);
    if (!room) {
        put_in(nullptr);
        return self;
    }
    Listener *const made = (Listener *)memory(sizeof(Listener));
    if (made) made->holders = 0, made->calls = (const void *const *)(uintptr_t)KIND::PRESSED, made->owner = self;
    Listener *volatile held = made;
    held->holders++;
    {
        Text label, title;
        void *top = nullptr;
        if (void *const label_room = memory(0xf0)) {
            label.block = wide_text((const char *)0xf3c248);
            top = tell<void *>(0xc661d0, label_room, &label, 0xff000000u, 0u);
        }
        tell(0xbd05b0, &title, 0u);
        const float size[2] = {};
        put_in(tell<void *>(0xc69cf0, room, &title, top, (Listener **)&held, 0x10u, (const float *)size, 1.0f, 0u, 0xff202020u, 0u, 1u));
    }
    Listener *const l = held;
    if (!--l->holders) ask(l, 0, 1u);
    return self;
}

// ---- what is linked to one on each side: theirs to it let go, and they do the same -------------------------------------------
// KIND: the part a neighbour is known by; NEXT: the reference to the next, 0x1c before the one to that before
struct Joined { static const uint32_t KIND = 0x134269c, NEXT = 0x110, CALLS = 0xf87d48, ASSIGN = 0xa14b70; static const bool TOLD = true; };
struct Coupled { static const uint32_t KIND = 0x1342680, NEXT = 0x120, CALLS = 0xf87c90, ASSIGN = 0xa11350; static const bool TOLD = false; };
template <class LINE> void __fastcall neighbours_let_go(uint8_t *self) {
    g_near_twins_j++;
    const auto let_go_of = [self](uint32_t mine, uint32_t its) {
        const auto neighbour = [&] { return kept_part<LINE::KIND>(self + mine + 4); };
        if (!neighbour()) return;
        kept_anew((uint8_t *)inside(neighbour(), its), LINE::CALLS, nullptr, LINE::ASSIGN);
        neighbours_let_go<LINE>(neighbour());
    };
    const uint32_t BEFORE = LINE::NEXT + 0x1c;
    let_go_of(LINE::NEXT, BEFORE);
    let_go_of(BEFORE, LINE::NEXT);
    __builtin_memset(self + 0x68, 0, 12);
    if (LINE::TOLD && field<uint8_t>(self, 0x14c)) tell(0xa0bc60, *(void **)0x13422c0);
}

// ---- one made like another: its values, and looks of its own, copies of the other's -------------------------------------------
struct LooksKind { uint32_t part, size, copy, calls, assign; };
constexpr LooksKind LOOKS = {0x13ce450, 0x58, 0x9d8210, 0xf7ff1c, 0x98a770}, MORE_LOOKS = {0x13ce55c, 0x68, 0xae6130, 0xf95388, 0xad8380};
template <uint32_t KIND> void looks_gone(uint8_t *slot) {
    if (uint8_t *const looks = kept_part<KIND>(slot + 4)) ask(looks, 0, 1u);
}
template <uint32_t KIND> void looks_copied(uint8_t *slot, uint8_t *from, const LooksKind &kind) {
    void *const room = memory(kind.size);
    kept_anew(slot, kind.calls, room ? tell<void *>(kind.copy, room, kept_part<KIND>(from + 4)) : nullptr, kind.assign);
}
void __thiscall made_like_with_more(uint8_t *self, uint8_t *other) {
    g_near_twins_j++;
    __builtin_memcpy(self + 0x40, other + 0x40, 0x14);
    text_shared(field<TextBlock *>(self, 0x54), field<TextBlock *>(other, 0x54));
    const uint32_t slots[] = {0x5c, 0x78, 0x94, 0xb0}, MORE = 0xd0;
    for (uint32_t at : slots) looks_gone<LOOKS.part>(self + at);
    looks_gone<MORE_LOOKS.part>(self + MORE);
    for (uint32_t at : slots) looks_copied<LOOKS.part>(self + at, other + at, LOOKS);
    looks_copied<MORE_LOOKS.part>(self + MORE, other + MORE, MORE_LOOKS);
    field(self, 0xcc) = field(other, 0xcc);
}
void __thiscall made_like(uint8_t *self, uint8_t *other) {
    g_near_twins_j++;
    field(self, 0x40) = field(other, 0x40);
    text_shared(field<TextBlock *>(self, 0x44), field<TextBlock *>(other, 0x44));
    field(self, 0xb8) = field(other, 0xb8);
    const uint32_t slots[] = {0x48, 0x64, 0x80, 0x9c};
    for (uint32_t at : slots) looks_gone<LOOKS.part>(self + at);
    for (uint32_t at : slots) looks_copied<LOOKS.part>(self + at, other + at, LOOKS);
}

// ---- where a path ends, or begins -------------------------------------------------------------------------------------------
struct PathPoint { float at[3], ahead[3], back[3]; };
struct PathSide { int32_t count; const PathPoint *points; };
struct Path { uint8_t before[0x28]; const PathSide *left, *right; };
struct Direction { float x, y, z, w; };
Direction unit(float x, Exact y, Exact z) {   // (straight ahead for no length)
    const Exact length = root((z * z + y * y) + (Exact)x * x);
    if (length == 0.0f) return {0, 0, 1.0f, 3.4028234663852886e38f};
    const Exact by = 1.0f / length;
    return {kept(x * by), kept(y * by), kept(z * by), 3.4028234663852886e38f};
}
// the matrix looks out of the path, its side from one of the path's sides to the other
template <uint32_t PATH, uint32_t TURNED> float *__thiscall path_end(uint8_t *self, float *to, uint8_t at_end) {
    g_near_twins_j++;
    const Path &path = *field<const Path *>(self, PATH);
    const bool first = field<uint8_t>(self, TURNED) != (at_end ? 0 : 1);
    const PathPoint &left = first ? path.left->points[0] : path.left->points[path.left->count - 1], &right = first ? path.right->points[0] : path.right->points[path.right->count - 1];
    const float *const l = first ? left.back : left.ahead, *const r = first ? right.back : right.ahead;
    const auto out = [&](int i) { return -(Exact)l[i] - r[i]; };
    alignas(16) Direction ahead = unit(kept(out(0)), kept(out(1)), out(2));
    const auto across = [&](int i) { return (Exact)(first ? left : right).at[i] - (first ? right : left).at[i]; };
    alignas(16) Direction side = unit(kept(across(0)), across(1), across(2));
    alignas(16) float m[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}};
    tell(0xbed970, (float *)m, &ahead, &side);
    for (int i = 0; i < 3; i++) __builtin_memcpy(to + i * 4, m[i], 12), to[i * 4 + 3] = 3.4028234663852886e38f;
    to[12] = 0;
    return to;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x96d180[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsJ::GroupsShown96D180", 0x96d180, first_0x96d180, (&groups_shown<0x20, 0x18, BonedClear, Order<201, 210, 12>, Order<210, 201, 210>>), &g_near_twins_j);
static const uint8_t first_0x96c930[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsJ::GroupsShown96C930", 0x96c930, first_0x96c930, (&groups_shown<0x10, 0x14, Boned, Order<201, 201, 210>, Order<201, 210, 102>>), &g_near_twins_j);
static const uint8_t first_0xcace00[] = {0x6a, 0xff, 0x68, 0x85, 0x57, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsJ::ThreeNumbersMadeCACE00", 0xcace00, first_0xcace00, (&three_numbers_made<Floats>), &g_near_twins_j);
static const uint8_t first_0xcaca70[] = {0x6a, 0xff, 0x68, 0xe5, 0x56, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsJ::ThreeNumbersMadeCACA70", 0xcaca70, first_0xcaca70, (&three_numbers_made<Colour>), &g_near_twins_j);
static const uint8_t first_0xa15ea0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x90, 0x9f, 0xe7, 0x00, 0x50};
REWRITE("NearTwinsJ::NeighboursLetGoA15EA0", 0xa15ea0, first_0xa15ea0, (&neighbours_let_go<Joined>), &g_near_twins_j);
static const uint8_t first_0xa12990[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x70, 0x9d, 0xe7, 0x00, 0x50};
REWRITE("NearTwinsJ::NeighboursLetGoA12990", 0xa12990, first_0xa12990, (&neighbours_let_go<Coupled>), &g_near_twins_j);
static const uint8_t first_0x5bebb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x9c, 0x00, 0x00, 0x00, 0x8b, 0x91};
REWRITE("NearTwinsJ::PathEnd5BEBB0", 0x5bebb0, first_0x5bebb0, (&path_end<0x258, 0x190>), &g_near_twins_j);
static const uint8_t first_0x5cfda0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x9c, 0x00, 0x00, 0x00, 0x8b, 0x51};
REWRITE("NearTwinsJ::PathEnd5CFDA0", 0x5cfda0, first_0x5cfda0, (&path_end<8, 0x30>), &g_near_twins_j);
static const uint8_t first_0x85a060[] = {0x83, 0xec, 0x34, 0x53, 0x8b, 0x5c, 0x24, 0x3c, 0x8b, 0x8b, 0x24, 0x01, 0x00, 0x00};
REWRITE("NearTwinsJ::BonedShown85A060", 0x85a060, first_0x85a060, (&boned_waiting_shown<BonedOnGroundClear, 0x114>), &g_near_twins_j);
static const uint8_t first_0x859d60[] = {0x83, 0xec, 0x30, 0x53, 0x8b, 0x5c, 0x24, 0x38, 0x8b, 0x8b, 0x04, 0x01, 0x00, 0x00};
REWRITE("NearTwinsJ::BonedShown859D60", 0x859d60, first_0x859d60, (&boned_waiting_shown<BonedOnGround, 0xf4>), &g_near_twins_j);
static const uint8_t first_0x858bb0[] = {0x83, 0xec, 0x20, 0x53, 0x8b, 0x5c, 0x24, 0x28, 0x8b, 0x8b, 0xa4, 0x00, 0x00, 0x00};
REWRITE("NearTwinsJ::BonedShown858BB0", 0x858bb0, first_0x858bb0, (&boned_waiting_shown<BonedPlain, 0x94>), &g_near_twins_j);
static const uint8_t first_0x857be0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x64, 0x01, 0x00, 0x00, 0x8b, 0x45};
REWRITE("NearTwinsJ::FlatsShownInLots", 0x857be0, first_0x857be0, (&flats_shown_in_lots), &g_near_twins_j);
static const uint8_t first_0x9686a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x54, 0x01, 0x00, 0x00, 0x53, 0x8b};
REWRITE("NearTwinsJ::FlatsShownAtOnce", 0x9686a0, first_0x9686a0, (&flats_shown_at_once), &g_near_twins_j);
static const uint8_t first_0xad9a00[] = {0x6a, 0xff, 0x68, 0x3f, 0xb5, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsJ::MadeLikeWithMore", 0xad9a00, first_0xad9a00, (&made_like_with_more), &g_near_twins_j);
static const uint8_t first_0xaf67e0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xec, 0xe1, 0xe8, 0x00, 0x50};
REWRITE("NearTwinsJ::MadeLike", 0xaf67e0, first_0xaf67e0, (&made_like), &g_near_twins_j);
