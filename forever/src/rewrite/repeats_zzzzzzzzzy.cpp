// Families of a few: libraries looked in, classes put together, tools for dragging, texts, lists let go, bones moved by their parents, keys between times, sounds that go on.
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "whereabouts.h"

namespace {
volatile long g_repeats_zzzzzzzzzy;

// ---- 0x403130 0x403780 0x44e930 0x92eb70 ----
// Libraries told where to look.
template <uint32_t IS_TOLD> void __fastcall banners_looked_for(uint8_t *self) {   // (once)
    g_repeats_zzzzzzzzzy++;
    if (self[IS_TOLD]) return;
    looks_in(self + IS_TOLD + 4, "GUI\\Banner\\Banner");
    self[IS_TOLD] = 1;
}
void *__fastcall helicopter_found(uint8_t *self) {
    g_repeats_zzzzzzzzzy++;
    enum : uint32_t { LIBRARY = 0x16c, NAMED = 0x44e2a0 };
    looks_in(self + LIBRARY, "WildAnimals\\Helicopter\\Helicopter");
    Found its;
    tell(NAMED, &its, "Helicopter", self + LIBRARY, 1u);
    return its.its;
}
void __fastcall waterfalls_looked_for(uint8_t *self) {
    g_repeats_zzzzzzzzzy++;
    enum : uint32_t { LIBRARY = 0x74 };
    looks_in(self + LIBRARY, "WaterFlow\\WaterFlow");
}

// ---- 0x9681d0 0x970b40 0x976880 0x979c30 ----
// Four classes put together: what each is built on, its tables, what it begins with, and its kind made known.
enum : uint32_t { PLAIN_TABLE = 0xf2694c, THEIR_KIND = 0x133b510, OTHER_KIND = 0x133d070 };
void *__thiscall holder_made(uint8_t *self, uint8_t *maker) {
    g_repeats_zzzzzzzzzy++;
    in(self, 0) = PLAIN_TABLE;
    of(0x966450, self + 4);
    for (uint32_t k = 8; k < 0x14; k += 4) in(self, k) = 0;
    in(self, 0) = 0xf7e698, in(self, 4) = 0xf7e684;
    ::made_known(maker, 0x133d088, THEIR_KIND, 4);
    return self;
}
void *__thiscall rows_made(uint8_t *self, uint8_t *maker) {
    g_repeats_zzzzzzzzzy++;
    enum : uint32_t { ROWS = 17, ROW = 0xc, ALL_MADE = 0xddcf99, ROW_MADE = 0x970940, ROW_ENDED = 0x970950 };
    in(self, 0) = PLAIN_TABLE;
    of(0x966450, self + 4);
    in(self, 0) = 0xf7e95c, in(self, 4) = 0xf7e948;
    ::made_known(maker, 0x133d12c, THEIR_KIND, 4);
    uint32_t *const room = (uint32_t *)room_for_many(4 + ROWS * ROW);   // (how many there are, then they)
    if (room) {
        *room = ROWS;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))ALL_MADE)(room + 1, ROW, ROWS, ROW_MADE, ROW_ENDED);
    }
    in<void *>(self, 8) = room ? room + 1 : nullptr;
    return self;
}
void *__thiscall farthest_made(uint8_t *self, uint8_t *maker) {
    g_repeats_zzzzzzzzzy++;
    enum : uint32_t { AS_FAR_AS_CAN_BE = 0x7f7fffff };
    in(self, 0) = PLAIN_TABLE;
    tell(0x967c10, self + 4, self);
    in(self, 0) = 0xf7eacc, in(self, 4) = 0xf7eab8;
    in(self, 0x1c) = in(self, 0x2c) = AS_FAR_AS_CAN_BE;
    ::made_known(maker, 0x133f36c, OTHER_KIND, 4);
    return self;
}
void *__thiscall waiting_made(uint8_t *self, uint8_t *maker) {
    g_repeats_zzzzzzzzzy++;
    in(self, 0) = PLAIN_TABLE;
    tell(0x967c10, self + 4, self);
    in(self, 0) = 0xf7ec7c, in(self, 4) = 0xf7ec68;
    in(self, 0x10) = 1500;
    for (uint32_t k = 0x24; k < 0x30; k += 4) in(self, k) = 0;
    ::made_known(maker, 0x133fddc, OTHER_KIND, 4);
    return self;
}

// ---- 0x534ce0 0x534d80 0x5376c0 0x537760 ----
// What a ride has for each of its stations (where it has any) taken away and put there anew: the ways in, and the ways out.
template <class F> void each_station_with(uint8_t *self, uint32_t its, F anew) {
    enum : uint32_t { LAYOUT = 0x12f5338, KEPT = 0x204, MANY = 0x44 };
    for (int32_t i = 0; i < in<int32_t>(other<LAYOUT>(self, KEPT), MANY); i++) {
        if (!tell(its, self, i)) continue;
        deleted(tell<void *>(its, self, i));
        anew(i);
    }
}
enum : uint32_t { WAY_IN = 0x5316a0, WAY_OUT = 0x531730 };
void way_in_put(uint8_t *self, int32_t i, uint32_t how) { tell(0x534970, self, i, 0u, how); }
void way_out_put(uint8_t *self, int32_t i, bool is_told) {
    enum : uint32_t { STATION = 0x532e30, TOLD = 0x120 };
    const auto station = [&] { return tell<void *>(STATION, self, i); };
    void *const its = station();
    of(0x557c20, its);
    tell(0x55ad30, its, 0u);
    if (is_told) ask(self, TOLD);
    tell(0x5590a0, station(), self);
    tell(0x559140, station(), self);
}
void __fastcall ways_in_again(uint8_t *self) {
    g_repeats_zzzzzzzzzy++;
    each_station_with(self, WAY_IN, [self](int32_t i) { way_in_put(self, i, 1); });
}
void __thiscall ways_in_again_as(uint8_t *self, uint32_t how) {
    g_repeats_zzzzzzzzzy++;
    each_station_with(self, WAY_IN, [=](int32_t i) { way_in_put(self, i, how); });
}
void __fastcall ways_out_again(uint8_t *self) {
    g_repeats_zzzzzzzzzy++;
    each_station_with(self, WAY_OUT, [self](int32_t i) { way_out_put(self, i, true); });
}
void __thiscall ways_out_again_as(uint8_t *self, uint8_t is_told) {
    g_repeats_zzzzzzzzzy++;
    each_station_with(self, WAY_OUT, [=](int32_t i) { way_out_put(self, i, is_told); });
}

// ---- 0x683810 0x748f50 0x9a9af0 0xb42850 ----
// A tool for dragging given to one of a thing's parts, by a name: with any side held, and nothing marked.
void dragged_by(void *part, void *name) {
    enum : uint32_t { SIZE = 0x268, KEYS_MADE = 0xbd1940, MADE = 0x683060, HELD = 0x4000000 };
    void *const room = memory(SIZE);
    if (!room) return;
    uint32_t none[5], held[5];
    tell(KEYS_MADE, none, 0u, 0u, 0u, 0u);
    tell(KEYS_MADE, held, (uint32_t)HELD, 0u, 0u, 0u);
    tell(MADE, room, 0u, 0u, part, name, 1u, held, none);
}
void __thiscall window_dragged(uint8_t *self, void *name) {
    g_repeats_zzzzzzzzzy++;
    self[0x218] = 0;
    dragged_by(self + 0x11c, name);
}
void __thiscall path_dragged(uint8_t *self, void *name) {
    g_repeats_zzzzzzzzzy++;
    dragged_by(self ? inside(self, 0xe8) : nullptr, name);
    self[0xe48] = 1;
}
void __thiscall again_dragged(uint8_t *self, void *name) {
    g_repeats_zzzzzzzzzy++;
    of(0x69a830, self);
    self[0xf4] = 0;
    dragged_by(self + 0xd4, name);
}
void __thiscall part_dragged(uint8_t *self, void *name) {
    g_repeats_zzzzzzzzzy++;
    dragged_by(self ? inside(self, 0xdc) : nullptr, name);
}

// ---- 0x683e60 0xc3c790 0xcafb20 ----
// A text of a thing's given to one more, or one with nothing in it.
enum : uint32_t { WIDENED = 0xbcf850, AS_IT_IS = 0xbcfb10 };
Block *given_or_none(Block *to, const Block *its, uint32_t maker) {
    const Text none(its ? nullptr : made_by(maker, ""));
    *to = its ? *its : none.block;
    (*to)->holders++;
    return to;
}
Block *__thiscall title_given(void *self, Block *to) {
    g_repeats_zzzzzzzzzy++;
    return given_or_none(to, in<const Block *>(self, 0x124), WIDENED);
}
Block *__thiscall column_named(void *self, Block *to, int32_t which) {
    g_repeats_zzzzzzzzzy++;
    enum : uint32_t { MANY = 0x2c, NAMES = 0x38 };
    return given_or_none(to, which >= 0 && which < in<int32_t>(self, MANY) ? in<const Block *>(self, NAMES) + which : nullptr, AS_IT_IS);
}
Block *__thiscall name_of_its(void *self, Block *to) {
    g_repeats_zzzzzzzzzy++;
    uint8_t *const its = in<uint8_t *>(self, 0x34);
    return given_or_none(to, its ? &in<Block>(its, 0x24) : nullptr, AS_IT_IS);
}

// ---- 0x479a20 0x479b20 0x479c30 0x47a260 ----
// A setting as a line of a file, when it is another than it was at first: its name and what it is, or nothing.
Block *no_line(Block *to) { return *to = wide_text((const uint16_t *)u""), to; }
template <class... A> Block *line(Block *to, const char *form, A... a) {
    char room[0x200];
    print(room, form, a...);
    return *to = wide_text(room), to;
}
struct WholeSetting { int32_t is, at_first; uint32_t unknown[3]; };
struct RealSetting {
    float is, at_first;
    uint32_t unknown[3];
    bool is_changed() const { return __builtin_fabsl((Exact)is - at_first) > 0.001f; }
};
struct Switch { uint32_t is; uint8_t at_first, unknown[3]; };
enum : int32_t { WHOLE_ONES = 25, REAL_ONES = 30, SWITCHES = 81 };
const RealSetting *real_settings() { return &at<RealSetting>(0x10ed860); }
Block *__thiscall whole_as_line(Block *to, const char *name, int32_t which) {
    g_repeats_zzzzzzzzzy++;
    if (which < 0 || which >= WHOLE_ONES) return no_line(to);
    const WholeSetting &its = (&at<WholeSetting>(0x10ed668))[which];
    return its.is == its.at_first ? no_line(to) : line(to, "%s %d", name, its.is);
}
Block *__thiscall real_as_line(Block *to, const char *name, int32_t which) {
    g_repeats_zzzzzzzzzy++;
    if (which < 0 || which >= REAL_ONES) return no_line(to);
    const RealSetting &its = real_settings()[which];
    return its.is_changed() ? line(to, "%s %f", name, (double)its.is) : no_line(to);
}
Block *__thiscall switch_as_line(Block *to, const char *name, int32_t which) {
    g_repeats_zzzzzzzzzy++;
    if (which < 0 || which >= SWITCHES) return no_line(to);
    const Switch &its = (&at<Switch>(0x10edab8))[which];
    const uint8_t is = its.is != 0;
    return is == its.at_first ? no_line(to) : line(to, "%s %d", name, (int32_t)is);
}
Block *__thiscall two_as_line(Block *to, const char *name, int32_t which) {   // (that one and the one after it)
    g_repeats_zzzzzzzzzy++;
    if (which < 0 || which + 1 >= REAL_ONES) return no_line(to);
    const RealSetting *const its = real_settings() + which;
    return its[0].is_changed() || its[1].is_changed() ? line(to, "%s %f %f", name, (double)its[0].is, (double)its[1].is) : no_line(to);
}

// ---- 0x510520 0x591220 0x81d120 ----
// The name of a guest's part by its number, in two digits. Where it goes is in a register of the game's own choosing.
template <bool CAPITAL> Block *__fastcall peep_named(Block *to, uint32_t, int32_t number) {
    g_repeats_zzzzzzzzzy++;
    char room[0x20];
    number++;
    print(room, CAPITAL ? number > 9 ? "Peep%d" : "Peep0%d" : number > 9 ? "peep%d" : "peep0%d", number);
    return *to = wide_text(room), to;
}
template <bool CAPITAL> __attribute__((naked)) void peep_named_regs() {
    __asm__("movl %%esi, %%ecx\n\tjmp %c0" : : "i"(&peep_named<CAPITAL>));
}

// ---- 0x6710b0 0x7ab680 0x871940 0xa9d390 ----
// Lists of references that are let go of with them.
void references_emptied(void *self, uint32_t offset) {
    while (in<Node *>(self, offset)->next) {
        Node *const one = in<Node *>(self, offset);
        unlink(one);
        if (one->value) {
            reference_ended((uint32_t *)one->value);
            destroyed(one->value);
        }
        destroyed(one);
    }
}
void __fastcall all_let_go(void *self) {
    g_repeats_zzzzzzzzzy++;
    references_emptied(self, 0x40);
}
void __fastcall listener_ended(void *self) {
    g_repeats_zzzzzzzzzy++;
    static const uint32_t TABLES[][2] = {{0, 0xf70c60}, {4, 0xf70c58}, {0x40, 0xf70c3c}, {0x48, 0xf70c1c}, {0x400, 0xf70c08}, {0x404, 0xf70c04}, {0x500, 0xf70bf8}};
    tables_set(self, TABLES);
    references_emptied(self, 0x50c);
    in(self, 0x500) = 0xf304f0;
    of(0x7eb450, self);
}
void __fastcall parts_ended(void *self) {
    g_repeats_zzzzzzzzzy++;
    deleted(in<void *>(self, 0x54));
    deleted(in<void *>(self, 0x50));
    references_emptied(self, 0x38);
    of(0xbd99e0, (uint8_t *)self + 4);
    let_go(in<Block>(self, 0));
}
void __fastcall chooser_ended(void *self) {
    g_repeats_zzzzzzzzzy++;
    static const uint32_t TABLES[][2] = {{0, 0xf91fec}, {4, 0xf91fd8}, {0x20, 0xf91fac}};
    tables_set(self, TABLES);
    references_emptied(self, 0x54);
    of(0x63ab90, self);
}

// ---- 0xb24540 0xb69f20 0xb7b460 ----
// Lights handed on: as many copied to where they are to be (what is between their parts is left as it was).
struct Light {
    uint32_t first[8];
    uint8_t is_one, unknown21[3];
    uint32_t second[5], unknown38[2], third[3], unknown4c, fourth[2];
    uint8_t is_other, unknown59[0x17];
    Light &operator=(const Light &its) {
        const auto copied = [](auto &to, const auto &from) { memcpy(&to, &from, sizeof(to)); };
        copied(first, its.first), copied(second, its.second), copied(third, its.third), copied(fourth, its.fourth);
        is_one = its.is_one, is_other = its.is_other;
        return *this;
    }
};
static_assert(sizeof(Light) == 0x70 && __builtin_offsetof(Light, third) == 0x40 && __builtin_offsetof(Light, fourth) == 0x50);
void lights_copied(void *to, const Light *const &from, const int32_t &many) {
    enum : uint32_t { AS_MANY = 0xb0e0f0, ALL = 4 };
    tell(AS_MANY, to, many);
    for (int32_t i = 0; i < many; i++) in<Light *>(to, ALL)[i] = from[i];
}
template <uint32_t AT> void __fastcall lights_handed_on(uint8_t *self) {   // (and then there are none here)
    g_repeats_zzzzzzzzzy++;
    enum : uint32_t { MANY = AT + 4, GO_TO = AT + 8, AS_MANY_HERE = 0xb24190 };
    if (in<int32_t>(self, MANY) <= 0) return;
    lights_copied(in<void *>(self, GO_TO), in<const Light *>(self, AT), in<int32_t>(self, MANY));
    tell(AS_MANY_HERE, self + AT, 0u);
}
void __thiscall lights_taken(uint8_t *self, void *from) {
    g_repeats_zzzzzzzzzy++;
    lights_copied(in<void *>(self, 0xc8), in<const Light *>(from, 4), in<int32_t>(from, 0xc));
    self[0xcc] = 1;
}

// ---- 0x8ddaf0 0x8ddea0 ----
// The edge of a square of land given to the one beside it, and how far that has moved counted.
struct LandSquare { float corners[4]; uint32_t unknown, kept; };   // (its near side from left to right, then its far side)
void edge_given(uint8_t *self, int32_t across, int32_t along, bool is_to_far) {
    enum : uint32_t { MAY_BE = 0x8dce20, TO_MOVE = 0x8dcde0, KEEPER = 0x10f0aa4, KEPT = 0x41cd80, MOVED = 0x68, GRID = 0x54 };
    void *const land = singleton(0x40a090);
    made_known(land);
    uint8_t *const grid = in<uint8_t *>(land, GRID);
    if (is_to_far ? along >= grid[5] - 1 : along <= 0) return;
    const auto square = [grid](uint32_t x, int32_t z) { return &in<LandSquare>(in<void *>(grid, 0x24), ((uint8_t)z * grid[4] + x) * sizeof(LandSquare)); };
    const uint32_t from = is_to_far ? 2 : 0, to = is_to_far ? 0 : 2;
    const uint32_t *const edge = (const uint32_t *)&square((uint8_t)across, along)->corners[from];
    const union { uint32_t bits[2]; float height[2]; } its = {{edge[0], edge[1]}};
    along += is_to_far ? 1 : -1;
    LandSquare *const beside = square(across, along);
    if (!(uintptr_t)beside) return;
    if (!tell<uint8_t>(MAY_BE, self, across, along, from, its.bits[0], from + 1, its.bits[1])) return;
    tell(TO_MOVE, self, across, along);
    Exact moved = in<float>(self, MOVED);
    for (uint32_t k = 0; k < 2; k++) {
        const Exact by = (Exact)square((uint8_t)across, along)->corners[to + k] - its.height[k];
        moved = (by < 0 ? -by : by) + moved;
    }
    in<float>(self, MOVED) = kept(moved);
    for (uint32_t k = 0; k < 2; k++) {
        if (!beside->kept) beside->kept = tell(KEPT, (void *)KEEPER, beside);
        memcpy(&beside->corners[to + k], &its.bits[k], 4);
    }
}
void __thiscall edge_given_far(uint8_t *self, int32_t across, int32_t along) {
    g_repeats_zzzzzzzzzy++;
    edge_given(self, across, along, true);
}
void __thiscall edge_given_near(uint8_t *self, int32_t across, int32_t along) {
    g_repeats_zzzzzzzzzy++;
    edge_given(self, across, along, false);
}

// ---- 0x4aa670 0x82a7b0 0x98b9f0 ----
// What a thing refers to changed for another.
struct ReferenceGiven { uint32_t words[5]; };
void __thiscall refers_as_given(uint8_t *self, ReferenceGiven its) {
    g_repeats_zzzzzzzzzy++;
    refers_as(self + 0x9c, (uint8_t *)&its);
    reference_gone(&its, 0);
}
void now_refers(uint8_t *reference, void *object) {
    uint32_t its[5];
    in_place::reference_to(its, object);
    refers_as(reference, (uint8_t *)its);
    reference_gone(its, 0);
}
void __thiscall follows(uint8_t *self, void *object) {
    g_repeats_zzzzzzzzzy++;
    now_refers(self + 0x88, object);
}
void __thiscall watches(uint8_t *self, void *object, uint32_t how) {
    g_repeats_zzzzzzzzzy++;
    in<void *>(self, 0x44) = object, in(self, 0x14) = how;
    now_refers(self, object);
}

// ---- 0xcc1880 0xcc2d40 0xcc3eb0 0xcc4f80 ----
// Two keys of a cache in order: by what each is of, by what else there is, then by the look.
struct Look { uint32_t words[3]; };
int32_t looks_in_order(const void *one, const void *other, uint32_t part_of_one, uint32_t look) {
    const auto its = [=](const void *key) { return of(part_of_one, in<const void *>((void *)key, 0)); };
    const uint32_t of_other = its(other), of_one = its(one);
    return ((int32_t(__fastcall *)(uint32_t, uint32_t, Look, Look))0xcc4aa0)(of_one, of_other, in<Look>((void *)one, look), in<Look>((void *)other, look));
}
int32_t in_order(const void *one, const void *other, uint32_t offset) {
    const int32_t a = in<int32_t>((void *)one, offset), b = in<int32_t>((void *)other, offset);
    return a < b ? -1 : a > b;
}
enum : uint32_t { PLAIN_MASK = 0x644d20, OTHER_MASK = 0xcc47a0 };
int32_t __fastcall shapes_in_order(const void *one, const void *other) {
    g_repeats_zzzzzzzzzy++;
    enum : uint32_t { ONE_IS_ENOUGH = 0x13f7084 };
    if (const int32_t first = in_order(one, other, 0)) return first;
    if (at<uint8_t>(ONE_IS_ENOUGH)) return 0;
    for (const uint32_t offset : (const uint32_t[]){4, 0x14})
        if (const int32_t its = in_order(one, other, offset)) return its;
    return looks_in_order(one, other, PLAIN_MASK, 8);
}
int32_t __fastcall one_and_look_in_order(const void *one, const void *other) {
    g_repeats_zzzzzzzzzy++;
    const int32_t first = in_order(one, other, 0);
    return first ? first : looks_in_order(one, other, OTHER_MASK, 4);
}
template <uint32_t MASK> int32_t __fastcall two_and_look_in_order(const void *one, const void *other) {
    g_repeats_zzzzzzzzzy++;
    for (const uint32_t offset : (const uint32_t[]){0, 4})
        if (const int32_t its = in_order(one, other, offset)) return its;
    return looks_in_order(one, other, MASK, 8);
}

// ---- 0xcc1f30 0xcc4da0 0xcc5700 ----
// A thing from a cache: the one that is there, or a new one, held either way.
template <uint32_t FOUND, uint32_t SIZE, uint32_t MADE, class... A> void **from_cache(void **self, A... key) {
    *self = ((void *(__fastcall *)(A...))FOUND)(key...);
    if (!*self) {
        void *const room = memory(SIZE);
        *self = room ? tell<void *>(MADE, room, key...) : nullptr;
    }
    of(0xcc2110, *self);
    return self;
}
void **__thiscall shape_from_cache(void **self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
    g_repeats_zzzzzzzzzy++;
    return from_cache<0xcc1990, 0x34, 0xcc1ab0>(self, a, b, c, d, e, f);
}
template <uint32_t FOUND, uint32_t SIZE, uint32_t MADE> void **__thiscall look_from_cache(void **self, uint32_t a, uint32_t b, uint32_t c) {
    g_repeats_zzzzzzzzzy++;
    return from_cache<FOUND, SIZE, MADE>(self, a, b, c);
}

// ---- 0xcc8490 0xcc8810 ----
// A model's bones where they are now: each as it is at rest, moved by what plays, then by its parent. Those up to the first that only follow, or from it on.
struct Turned { float row[4][4]; };
struct Track { uint32_t unknown, first, after; };
struct Skeleton {
    uint32_t unknown;
    int32_t tracks_many;
    Track **tracks;
    uint32_t unknown_too[6];
    int32_t many, leading;
    const int32_t *parents;
    const Turned *at_rest;
};
static_assert(__builtin_offsetof(Skeleton, at_rest) == 0x30);
struct BoneHook { void(__fastcall *moved)(uint32_t, uint32_t, Turned *, uint32_t is_after); uint32_t its, more; uint8_t is_after, unknown[3]; };
struct HookedBone { int32_t bone, hook; };
struct Pose {
    const Skeleton *skeleton;
    Turned *all;
    uint8_t is_old, unknown[0xb];
    struct Playing { uint8_t is, unknown[3]; void *its; } *playing;
    BoneHook *hooks;
    const HookedBone *hooked;   // (in order)
    int32_t hooked_many;
};
static_assert(__builtin_offsetof(Pose, hooked_many) == 0x20);
template <bool IS_LEADING> void moved_by(Turned &bone, const Turned &parent) {
    Turned now;
    for (uint32_t i = 0; i < 4; i++)
        for (uint32_t k = 0; k < 3; k++) {
            const Exact x = (Exact)bone.row[i][0] * parent.row[0][k], y = (Exact)bone.row[i][1] * parent.row[1][k], z = (Exact)bone.row[i][2] * parent.row[2][k];
            const Exact sum = i ? summed<21>(x, y, z) : IS_LEADING ? k ? summed<21>(x, y, z) : summed<120>(x, y, z) : k ? summed<120>(x, y, z) : summed<12>(x, y, z);
            now.row[i][k] = kept(i == 3 ? sum + parent.row[3][k] : sum);
        }
    for (uint32_t i = 0; i < 4; i++) now.row[i][3] = i == 3 ? 1.0f : 0.0f;
    bone = now;
}
template <bool IS_LEADING> void __fastcall bones_moved(Pose *self) {
    g_repeats_zzzzzzzzzy++;
    enum : uint32_t { PLAYED = 0xcc6f00 };
    enum : int32_t { NO_BONE = -1 };
    const auto first = [self] { return IS_LEADING ? 1 : self->skeleton->leading; };
    const auto end = [self] { return IS_LEADING ? self->skeleton->leading : self->skeleton->many; };
    for (int32_t i = first(); i < end(); i++) self->all[i] = self->skeleton->at_rest[i];
    for (int32_t i = 0; i < self->skeleton->tracks_many; i++)
        if (self->playing[i].is) {
            Track *const track = self->skeleton->tracks[i];
            void *const its = self->playing[i].its;
            if (IS_LEADING) tell(PLAYED, self, track, its, 0u, track->after);
            else tell(PLAYED, self, track, its, track->after, track->first);
        }
    int32_t which = 0, next = self->hooked_many > 0 ? self->hooked[0].bone : NO_BONE;
    if (!IS_LEADING)   // (the one after the last is looked at too)
        while (next >= 0 && next < self->skeleton->leading) next = which < self->hooked_many ? self->hooked[++which].bone : NO_BONE;
    for (int32_t i = first(); i < end(); i++) {
        const BoneHook *hook = nullptr;
        if (i == next) {
            hook = &self->hooks[self->hooked[which++].hook];
            next = which < self->hooked_many ? self->hooked[which].bone : NO_BONE;
        }
        if (hook && !hook->is_after) hook->moved(hook->its, hook->more, &self->all[i], 0);
        moved_by<IS_LEADING>(self->all[i], self->all[self->skeleton->parents[i]]);
        if (hook && hook->is_after) hook->moved(hook->its, hook->more, &self->all[i], 1);
    }
    self->is_old = 0;
}

// ---- 0xc5abc0 0xc5af00 ----
// Where something is at a time, or how it is turned, from its keys: the first, the last, or between two.
struct Keys {
    uint32_t many;   // (the highest bit: they are packed)
    const void *all;
};
struct Key { float value[3], time; };
struct PlainKeys {
    const float (*all)[4];
    Exact time(uint32_t i) const { return all[i][3]; }
    Exact value(uint32_t i, uint32_t k) const { return all[i][k]; }
};
struct PackedKeys {
    const int16_t (*all)[4];
    static constexpr float UNIT = 1.0f / 4096;
    Exact time(uint32_t i) const { return (Exact)(uint16_t)all[i][3] * UNIT; }
    Exact value(uint32_t i, uint32_t k) const { return (Exact)all[i][k] * UNIT; }
};
template <class K> Key key(const K &keys, uint32_t i) {
    return {{kept(keys.value(i, 0)), kept(keys.value(i, 1)), kept(keys.value(i, 2))}, kept(keys.time(i))};
}
template <class K, class F> void at_time(const K &keys, uint32_t many, float time, float *to, F between) {
    uint32_t step = 1, before = 0;   // (as many as there are until then)
    while (step <= many / 2) step *= 2;
    for (; step; step /= 2)
        if (before + step <= many && keys.time(before + step - 1) <= time) before += step;
    if (before && before < many) {
        const Key from = key(keys, before - 1), until = key(keys, before);
        between(to, from.value, until.value, kept(((Exact)time - from.time) / ((Exact)until.time - from.time)));
    } else {
        const Key its = key(keys, before ? many - 1 : 0);
        memcpy(to, its.value, sizeof(its.value));
    }
}
template <class F> float *at_time(const Keys &keys, float *to, float time, F between) {
    enum : uint32_t { IS_PACKED = 0x80000000 };
    const uint32_t many = keys.many & ~IS_PACKED;
    if (!many) to[0] = to[1] = to[2] = 0;
    else if (keys.many & IS_PACKED) at_time(PackedKeys{(const int16_t(*)[4])keys.all}, many, time, to, between);
    else at_time(PlainKeys{(const float(*)[4])keys.all}, many, time, to, between);
    return to;
}
float *__thiscall place_at_time(const Keys *self, float *to, uint32_t, float time) {
    g_repeats_zzzzzzzzzy++;
    return at_time(*self, to, time, [](float *its, const float *from, const float *until, float part) {
        for (uint32_t k = 0; k < 3; k++) {
            const Exact whole_way = (Exact)until[k] - from[k];
            const float way = kept((k == 2 ? (Exact)kept(whole_way) : whole_way) * part);
            its[k] = kept((Exact)from[k] + way);
        }
    });
}
float *__thiscall turn_at_time(const Keys *self, float *to, uint32_t, float time) {
    g_repeats_zzzzzzzzzy++;
    enum : uint32_t { BETWEEN = 0xc5a1f0 };
    return at_time(*self, to, time, [](float *its, const float *from, const float *until, float part) { ((float *(__fastcall *)(float *, const float *, const float *, float))BETWEEN)(its, from, until, part); });
}

// ---- 0xc536d0 0xc56320 ----
// The sounds that are read as they play: what is most needed next read on, as often as there is time for.
struct Sound {
    uint32_t unknown[2];
    int32_t rank;
    float loudness;
    uint32_t is;
    int32_t kind;
    uint32_t unknown_too[2];
    int32_t due;
    float left;
    void *lock;
};
static_assert(__builtin_offsetof(Sound, lock) == 0x28);
enum SoundIs : uint32_t { IS_ANOTHER_KIND = 2, IS_READ = 0x20, IS_NONE = 0x2000, IS_ENDED = 0x20000, IS_TIMED = 0x100000, IS_AGAIN = 0x200000, IS_KEPT = 0x2000000 };
enum : uint32_t { HELD = 8, LET_GO = 4, NO_SOUND = 0xff };   // (a lock's own)
void sounds_go_on() {
    enum : uint32_t {
        IS_BEGUN = 0x13e6cf4, TURN_BEGAN = 0x13e6cf0, LOCK = 0x13e6cd8, TURNS = 0x13e6c54, NOW = 0xc1a8c0, LAST = 0x13e6ce0, CLOCK = 0x10f3204, TIMES = 0x10f32c0, ALL = 0x13e6bb8,
        ONLY = 0x10f32bc, IS_BUSY = 0x13e6c38, SOON = 0x10f31fc, READ_ON = 0xc52570, BUSY_FOR = 0x13e6cec, BUSY = 0x13e6ce8, SAYS = 0xde073a
    };
    enum : int32_t { MANY = 32, STREAMED = 5 };
    const Exact A_MICROSECOND = 1e-6f, A_BLOCK = 0.1f;
    if (!(at<uint8_t>(IS_BEGUN) & 1)) {
        at<uint8_t>(IS_BEGUN) |= 1;
        at(TURN_BEGAN) = 0;
    }
    ask(at<void *>(LOCK), HELD);
    at(TURNS)++;
    const uint64_t now = singleton<uint64_t>(NOW);
    const uint32_t before = at(LAST);
    at(LAST) = (uint32_t)now, at(LAST + 4) = (uint32_t)(now >> 32);
    at(CLOCK) += (uint32_t)now - before;
    if (!at(CLOCK)) at(CLOCK) = 1;
    at(TURN_BEGAN) = at(CLOCK);
    const auto read_on = [](uint32_t which) { ((void(__fastcall *)(uint32_t))READ_ON)(which); };
    for (uint32_t times = at(TIMES); times; times--) {
        uint32_t most = NO_SOUND, soonest = NO_SOUND;
        int32_t last = 0, rank = 0;
        float loudness = 0, left = 0, soonest_in = 0;
        for (int32_t i = 0; i < MANY; i++) {
            const Sound &its = *(&at<const Sound *>(ALL))[i];
            if (its.is & IS_NONE) continue;
            last = i;
            if (its.kind != STREAMED || its.is & IS_READ) continue;
            if (most == NO_SOUND || its.rank > rank || (its.rank == rank && (its.loudness > loudness || (its.loudness == loudness && its.left < left)))) {
                most = i;
                rank = its.rank, loudness = its.loudness, left = its.left;
            }
            const float due_in = kept((Exact)(int32_t)(its.due - at(CLOCK)) * A_MICROSECOND);
            if (its.is & IS_TIMED && due_in > 0 && (soonest == NO_SOUND || due_in < soonest_in)) soonest = i, soonest_in = due_in;
        }
        const uint32_t only = at(ONLY);
        at(IS_BUSY) = 0;
        const uint32_t first = only != NO_SOUND ? only : soonest != NO_SOUND && soonest_in < at<float>(SOON) ? soonest : most;
        if (only != NO_SOUND || first != NO_SOUND) read_on(first);
        for (int32_t i = 0; i <= last; i++) read_on(i);
    }
    ask(at<void *>(LOCK), LET_GO);
    Exact busy_for = (Exact)(int32_t)(at(CLOCK) - at(TURN_BEGAN)) * A_MICROSECOND + at<float>(BUSY_FOR);
    at<float>(BUSY_FOR) = kept(busy_for);
    if (!(busy_for > A_BLOCK)) return;
    int32_t busy = at<int32_t>(BUSY);
    for (; busy_for > A_BLOCK; busy++) busy_for -= A_BLOCK;
    at<float>(BUSY_FOR) = kept(busy_for);
    at<int32_t>(BUSY) = busy;
    ((int(__cdecl *)(const char *, ...))SAYS)("BLOCK %ds\n", busy);
}
void __cdecl sounds_read_on() {
    g_repeats_zzzzzzzzzy++;
    sounds_go_on();
}
struct ComingSound {   // one that is read while another has its place
    int32_t state;
    uint8_t *reader;
    Sound *its;
};
void stopped(Sound *its) {
    enum : uint32_t { STOPPED = 0x13e6c3c };
    if (its->is & IS_NONE) return;
    ask(its->lock, HELD);
    if (!(its->is & IS_ENDED)) at(STOPPED)++;
    its->is |= IS_ENDED;
    ask(its->lock, LET_GO);
}
void __fastcall coming_sound_goes_on(ComingSound *self) {
    g_repeats_zzzzzzzzzy++;
    enum : int32_t { IS_READING = 0, IS_THERE = 1, IS_NOT_THERE = 2, IS_DONE = 7 };
    enum : uint32_t { GOES_ON = 0xc55910, HOW_FAR = 0x1c, MADE = 0x34, ENDED = 0xc501d0, NO_ONE = 0x13e6c98, LISTENERS = 0xcc, LISTENERS_MANY = 0xe4, ROOM = 0xc50920, NODE = 0x30, ADDED = 0xc51260 };
    if (self->state == IS_THERE || self->state == IS_NOT_THERE) return sounds_go_on();
    if (self->state != IS_READING) return;
    of(GOES_ON, self->reader);
    if (in<int32_t>(self->reader, HOW_FAR) != IS_DONE) return;
    Sound *const made = in<Sound *>(self->reader, MADE);
    in(self->reader, MADE) = 0;
    deleted(self->reader);
    self->reader = nullptr;
    if (made && !(made->is & IS_ANOTHER_KIND)) {
        Sound *const old = self->its;
        for (const uint32_t offset : (const uint32_t[]){0x40, 8, 0xc, 0xb0}) in(made, offset) = in(old, offset);
        made->is |= old->is & (IS_AGAIN | IS_KEPT);
        each_value(in<Node *>(old, LISTENERS), [made](uint8_t *one) {
            if (void *const node = ((void *(__fastcall *)(uint32_t))ROOM)(NODE)) tell(ADDED, node, &in(made, LISTENERS), one);
            in(made, LISTENERS_MANY)++;
        });
        tell(ENDED, self->its, 0u);
        self->its = made;
        self->state = IS_THERE;
        return sounds_go_on();
    }
    if (made) stopped(made);
    stopped(self->its);
    self->its = at<Sound *>(NO_ONE);
    self->state = IS_NOT_THERE;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x403130[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xf0, 0x48, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::BannersLookedFor403130", 0x403130, first_0x403130, (&banners_looked_for<0x1c>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x403780[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe0, 0x49, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::BannersLookedFor403780", 0x403780, first_0x403780, (&banners_looked_for<0x24>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x44e930[] = {0x6a, 0xff, 0x68, 0xa0, 0xa3, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::HelicopterFound", 0x44e930, first_0x44e930, (&helicopter_found), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x92eb70[] = {0x6a, 0xff, 0x68, 0x60, 0xa4, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::WaterfallsLookedFor", 0x92eb70, first_0x92eb70, (&waterfalls_looked_for), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x9681d0[] = {0x6a, 0xff, 0x68, 0x5b, 0xb8, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::HolderMade", 0x9681d0, first_0x9681d0, (&holder_made), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x970b40[] = {0x6a, 0xff, 0x68, 0x66, 0xbf, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::RowsMade", 0x970b40, first_0x970b40, (&rows_made), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x976880[] = {0x6a, 0xff, 0x68, 0x6b, 0xc3, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::FarthestMade", 0x976880, first_0x976880, (&farthest_made), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x979c30[] = {0x6a, 0xff, 0x68, 0x1b, 0xc7, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::WaitingMade", 0x979c30, first_0x979c30, (&waiting_made), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x534ce0[] = {0x55, 0x56, 0x57, 0x8b, 0xf1, 0x33, 0xed, 0xeb, 0x07, 0x8d, 0xa4, 0x24, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZY::WaysInAgain", 0x534ce0, first_0x534ce0, (&ways_in_again), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x534d80[] = {0x55, 0x56, 0x57, 0x8b, 0xf1, 0x33, 0xed, 0xeb, 0x07, 0x8d, 0xa4, 0x24, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZY::WaysOutAgain", 0x534d80, first_0x534d80, (&ways_out_again), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x5376c0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x33, 0xed, 0x8d, 0x64};
REWRITE("RepeatsZZZZZZZZZY::WaysInAgainAs", 0x5376c0, first_0x5376c0, (&ways_in_again_as), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x537760[] = {0x53, 0x8a, 0x5c, 0x24, 0x08, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x33, 0xed, 0x8d, 0x64};
REWRITE("RepeatsZZZZZZZZZY::WaysOutAgainAs", 0x537760, first_0x537760, (&ways_out_again_as), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x683810[] = {0x6a, 0xff, 0x68, 0xeb, 0x9f, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::WindowDragged", 0x683810, first_0x683810, (&window_dragged), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x748f50[] = {0x6a, 0xff, 0x68, 0xdb, 0xea, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::PathDragged", 0x748f50, first_0x748f50, (&path_dragged), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x9a9af0[] = {0x6a, 0xff, 0x68, 0x6b, 0x14, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::AgainDragged", 0x9a9af0, first_0x9a9af0, (&again_dragged), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xb42850[] = {0x6a, 0xff, 0x68, 0x2b, 0x45, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::PartDragged", 0xb42850, first_0xb42850, (&part_dragged), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x683e60[] = {0x6a, 0xff, 0x68, 0xc4, 0xa0, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::TitleGiven", 0x683e60, first_0x683e60, (&title_given), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xc3c790[] = {0x6a, 0xff, 0x68, 0x94, 0x12, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::ColumnNamed", 0xc3c790, first_0xc3c790, (&column_named), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xcafb20[] = {0x6a, 0xff, 0x68, 0xa4, 0x5c, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::NameOfIts", 0xcafb20, first_0xcafb20, (&name_of_its), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x479a20[] = {0x6a, 0xff, 0x68, 0xdc, 0xd7, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::WholeAsLine", 0x479a20, first_0x479a20, (&whole_as_line), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x479b20[] = {0x6a, 0xff, 0x68, 0x0c, 0xd8, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::RealAsLine", 0x479b20, first_0x479b20, (&real_as_line), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x479c30[] = {0x6a, 0xff, 0x68, 0x3c, 0xd8, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::SwitchAsLine", 0x479c30, first_0x479c30, (&switch_as_line), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x47a260[] = {0x6a, 0xff, 0x68, 0x0c, 0xd9, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::TwoAsLine", 0x47a260, first_0x47a260, (&two_as_line), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x510520[] = {0x6a, 0xff, 0x68, 0x5b, 0x98, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::PeepNamed510520", 0x510520, first_0x510520, (&peep_named_regs<true>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x591220[] = {0x6a, 0xff, 0x68, 0x3b, 0x16, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::PeepNamed591220", 0x591220, first_0x591220, (&peep_named_regs<true>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x81d120[] = {0x6a, 0xff, 0x68, 0x2b, 0xe2, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::PeepNamed81D120", 0x81d120, first_0x81d120, (&peep_named_regs<false>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x6710b0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0x33, 0xdb, 0xeb, 0x06, 0x8d, 0x9b, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZY::AllLetGo", 0x6710b0, first_0x6710b0, (&all_let_go), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x7ab680[] = {0x6a, 0xff, 0x68, 0x51, 0x67, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::ListenerEnded", 0x7ab680, first_0x7ab680, (&listener_ended), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x871940[] = {0x6a, 0xff, 0x68, 0xd3, 0x2a, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::PartsEnded", 0x871940, first_0x871940, (&parts_ended), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xa9d390[] = {0x6a, 0xff, 0x68, 0x48, 0x67, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::ChooserEnded", 0xa9d390, first_0xa9d390, (&chooser_ended), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xb24540[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x9c, 0x00, 0x00, 0x00, 0x85, 0xc0, 0x0f, 0x8e, 0xcb};
REWRITE("RepeatsZZZZZZZZZY::LightsHandedOnB24540", 0xb24540, first_0xb24540, (&lights_handed_on<0x98>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xb69f20[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x78, 0x01, 0x00, 0x00, 0x85, 0xc0, 0x0f, 0x8e, 0xcb};
REWRITE("RepeatsZZZZZZZZZY::LightsHandedOnB69F20", 0xb69f20, first_0xb69f20, (&lights_handed_on<0x174>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xb7b460[] = {0x51, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x18, 0x8b, 0x47, 0x0c, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZZZZY::LightsTaken", 0xb7b460, first_0xb7b460, (&lights_taken), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x8ddaf0[] = {0x83, 0xec, 0x0c, 0x56, 0x89, 0x4c, 0x24, 0x08, 0xe8, 0x93, 0xc5, 0xb2, 0xff, 0x8b};
REWRITE("RepeatsZZZZZZZZZY::EdgeGivenFar", 0x8ddaf0, first_0x8ddaf0, (&edge_given_far), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x8ddea0[] = {0x83, 0xec, 0x0c, 0x56, 0x89, 0x4c, 0x24, 0x08, 0xe8, 0xe3, 0xc1, 0xb2, 0xff, 0x8b};
REWRITE("RepeatsZZZZZZZZZY::EdgeGivenNear", 0x8ddea0, first_0x8ddea0, (&edge_given_near), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x4aa670[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x08, 0x13, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::RefersAsGiven", 0x4aa670, first_0x4aa670, (&refers_as_given), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x82a7b0[] = {0x6a, 0xff, 0x68, 0xe8, 0xf1, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::Follows", 0x82a7b0, first_0x82a7b0, (&follows), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0x98b9f0[] = {0x6a, 0xff, 0x68, 0x68, 0xde, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZY::Watches", 0x98b9f0, first_0x98b9f0, (&watches), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xcc1880[] = {0x55, 0x8b, 0xec, 0x83, 0xec, 0x10, 0x56, 0x57, 0xb8, 0xcc, 0xcc, 0xcc, 0xcc, 0x89};
REWRITE("RepeatsZZZZZZZZZY::ShapesInOrder", 0xcc1880, first_0xcc1880, (&shapes_in_order), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xcc2d40[] = {0x55, 0x8b, 0xec, 0x83, 0xec, 0x10, 0x56, 0x57, 0xb8, 0xcc, 0xcc, 0xcc, 0xcc, 0x89};
REWRITE("RepeatsZZZZZZZZZY::OneAndLookInOrder", 0xcc2d40, first_0xcc2d40, (&one_and_look_in_order), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xcc3eb0[] = {0x55, 0x8b, 0xec, 0x83, 0xec, 0x10, 0x56, 0x57, 0xb8, 0xcc, 0xcc, 0xcc, 0xcc, 0x89};
REWRITE("RepeatsZZZZZZZZZY::TwoAndLookInOrderCC3EB0", 0xcc3eb0, first_0xcc3eb0, (&two_and_look_in_order<OTHER_MASK>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xcc4f80[] = {0x55, 0x8b, 0xec, 0x83, 0xec, 0x10, 0x56, 0x57, 0xb8, 0xcc, 0xcc, 0xcc, 0xcc, 0x89};
REWRITE("RepeatsZZZZZZZZZY::TwoAndLookInOrderCC4F80", 0xcc4f80, first_0xcc4f80, (&two_and_look_in_order<PLAIN_MASK>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xcc1f30[] = {0x55, 0x8b, 0xec, 0x6a, 0xff, 0x68, 0xfb, 0x66, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZY::ShapeFromCache", 0xcc1f30, first_0xcc1f30, (&shape_from_cache), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xcc4da0[] = {0x55, 0x8b, 0xec, 0x6a, 0xff, 0x68, 0xcb, 0x67, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZY::LookFromCacheCC4DA0", 0xcc4da0, first_0xcc4da0, (&look_from_cache<0xcc5050, 0x30, 0xcc50e0>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xcc5700[] = {0x55, 0x8b, 0xec, 0x6a, 0xff, 0x68, 0x1b, 0x68, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZY::LookFromCacheCC5700", 0xcc5700, first_0xcc5700, (&look_from_cache<0xcc3f80, 0x38, 0xcc4010>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xcc8490[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZY::BonesMovedCC8490", 0xcc8490, first_0xcc8490, (&bones_moved<true>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xcc8810[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZY::BonesMovedCC8810", 0xcc8810, first_0xcc8810, (&bones_moved<false>), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xc5abc0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x8b, 0x01, 0x53, 0x56, 0x57};
REWRITE("RepeatsZZZZZZZZZY::PlaceAtTime", 0xc5abc0, first_0xc5abc0, (&place_at_time), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xc5af00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x8b, 0x01, 0x53, 0x56, 0x57};
REWRITE("RepeatsZZZZZZZZZY::TurnAtTime", 0xc5af00, first_0xc5af00, (&turn_at_time), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xc536d0[] = {0xa0, 0xf4, 0x6c, 0x3e, 0x01, 0x83, 0xec, 0x20, 0xa8, 0x01, 0x75, 0x11, 0x83, 0x0d};
REWRITE("RepeatsZZZZZZZZZY::SoundsReadOn", 0xc536d0, first_0xc536d0, (&sounds_read_on), &g_repeats_zzzzzzzzzy);
static const uint8_t first_0xc56320[] = {0x83, 0xec, 0x20, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x07, 0x85, 0xc0, 0x0f};
REWRITE("RepeatsZZZZZZZZZY::ComingSoundGoesOn", 0xc56320, first_0xc56320, (&coming_sound_goes_on), &g_repeats_zzzzzzzzzy);
