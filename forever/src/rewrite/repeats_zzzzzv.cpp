// Many kinds again: squares of a land and the pointer upon them, texts put together, a shader's constants, things begun and ended, particles listed, a paint's name, rows of a list, an animal watched.
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzv;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
bool is_one(const Node *node) { return node && node->next; }   // (the last of a list is only its end)
void linked_after(Node *head, Node *node) {
    node->next = head->next;
    head->next->prev = node;
    node->prev = head;
    head->next = node;
}
void unlinked(Node *node) {   // (as unlink, but one that is in no list is left as it is)
    if (!node || !node->prev || !node->next || node->next->prev != node || node->prev->next != node) return;
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node->prev = nullptr;
}
Block text_at(uint32_t kept_at) { return wide_or_none(at<const uint16_t *>(kept_at)); }
struct Squares {   // the land's, column after column in each row
    struct One { uint32_t words[4], unknown10; uint32_t *link; };
    void *table;
    uint8_t wide, high, unknown6[0x1e];
    One *all;
};
static_assert(sizeof(Squares::One) == 0x18 && offsetof(Squares, all) == 0x24);
Squares *squares_of_land() {
    void *const land = called<void *>(0x40a090);
    made_known(land);
    return in<Squares *>(land, 0x54);
}
uint8_t *pointers() {   // what follows the mouse, made when first asked for
    enum : uint32_t { ITS = 0x12f8084, SHOWN = 0x2c };
    if (!at<void *>(ITS)) made_new(0x54, 0x659770, 0u);
    return in<uint8_t *>(at<void *>(ITS), SHOWN);
}
struct Known { uint32_t kind, part_at; };
template <uint32_t N> bool kinds_told(uint8_t *maker, uint32_t global, const Known (&all)[N]) {   // as made_known, of many kinds; whether they were told now
    const bool own = !maker;
    if (own) maker = at<uint8_t *>(global);
    const bool is_new = !maker[4];
    if (is_new)
        for (uint32_t i = 0; i < N; i++) {
            uint32_t kind[5];
            tell(0xbecc10, maker, tell(0xbeca40, kind, all[i].kind, all[i].part_at));
            tell(0xbec5e0, kind);
        }
    return is_new;
}

// ---- 0x8e4070 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall changes_shown(uint8_t *self) {   // all squares about those that were changed as they were, and told of; then none are changed
    g_repeats_zzzzzv++;
    struct Changed { uint32_t unknown; int32_t left, right, top, bottom; uint32_t rest; } &changed = *(Changed *)self;
    enum : uint32_t { FREE = 0x10f0ab4, TOLD = 0xc, HOW = 0x23 };
    if (changed.left <= changed.right && changed.top <= changed.bottom) {
        Squares *const land = squares_of_land();
        const auto at_least_none = [](int32_t v) { return v < 0 ? 0 : v; };
        const auto at_most = [](int32_t v, int32_t most) { return v > most ? most : v; };
        const int32_t left = at_least_none(changed.left - 2), top = at_least_none(changed.top - 2), right = at_most(changed.right + 2, land->wide - 1), bottom = at_most(changed.bottom + 2, land->high - 1);
        if (left <= right && top <= bottom) {
            for (int32_t x = left; x <= right; x++)
                for (int32_t z = top; z <= bottom; z++) {
                    Squares::One &square = land->all[(uint8_t)z * land->wide + x];
                    uint32_t *const kept = square.link;
                    if (!kept) continue;
                    memcpy(square.words, kept, sizeof square.words);
                    linked_after(at<Node *>(FREE), (Node *)(kept + 4));
                    square.link = nullptr;
                }
            ask(land, TOLD, left, top, right, bottom, (uint32_t)HOW);
            ((void(__fastcall *)(uint8_t, uint8_t, int32_t, int32_t))0x8fb270)((uint8_t)left, (uint8_t)top, right, bottom);
        }
    }
    changed.left = 0, changed.right = -1, changed.top = 0, changed.bottom = -1;
    tell(0x8e3250, &changed.rest, 0u);
}

// ---- 0xb9e690 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall paths_begun(uint8_t *self, int32_t many) {   // three words of each, and one for each of what they are for
    g_repeats_zzzzzv++;
    struct Words {
        uint32_t *all;
        int32_t many;
        void made(int32_t count) {
            if (all) {
                freed(all);
                all = nullptr;
            }
            if (count) all = (uint32_t *)room_for_many(count * 4);
            many = count;
        }
    };
    struct Paths { uint32_t table; Words each[3]; Words *rows; uint32_t rows_many, unknown24[2]; int32_t across; } &paths = *(Paths *)self;
    static_assert(offsetof(Paths, rows) == 0x1c && offsetof(Paths, across) == 0x2c);
    paths.table = 0xf9cdb4;
    for (Words &one : paths.each) one = {};
    paths.rows = nullptr, paths.rows_many = 0;
    of(0x6c3be0, paths.unknown24);
    for (Words &one : paths.each) one.made(many);
    tell(0xb9baf0, &paths.rows, many);
    const int32_t across = paths.across;
    for (int32_t i = 0; i < many; i++) {
        for (Words &one : paths.each) one.all[i] = 0;
        paths.rows[i].made(across);
        for (int32_t k = 0; k < across; k++) paths.rows[i].all[k] = 0;
    }
    return self;
}

// ---- 0x717050 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pointed_at(uint8_t *self, void *thing) {   // (or at nothing)
    g_repeats_zzzzzv++;
    enum : uint32_t { HOW = 0x228, IS_ON = 0x230, WHAT = 0x238, KIND = 0x130638c, SIDE = 0xbc, TIP_OF = 0x80, TIP_HOW = 0x84 };
    uint8_t side = 0;
    uint8_t *const what = self + WHAT;
    const auto tip_shown = [](void *of_what, uint8_t how) {
        void *const tip = called<void *>(0x40a010);
        in<void *>(tip, TIP_OF) = of_what;
        in<uint8_t>(tip, TIP_HOW) = how;
    };
    if (thing && tell<uint8_t>(0x716d20, self, thing)) {
        in(self, IS_ON) = 1;
        forget(what);
        refer(what, of<uint8_t *>(0x805700, thing));
        in(self, HOW) = tell(0x716da0, self, thing);
        if (uint8_t *const part = part_in(thing, KIND)) side = part[SIDE];
        const uint8_t how = self[HOW];
        tip_shown(thing, how);
    } else {
        in(self, IS_ON) = 0;
        reference(self, WHAT).let_go();
        tip_shown(nullptr, 0);
    }
    tell(0x8bc450, squares_of_land(), (uint32_t)side);
}

// ---- 0xbde370 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall constants_set(uint8_t *self, const uint8_t *library, const uint32_t *list, const uint32_t *banks, uint32_t *to) {   // each as its kind is: a truth, a word, a grey, or up to four parts of a colour
    g_repeats_zzzzzv++;
    enum Kind : uint8_t { TRUTH = 2, WORD = 4, GREY = 8, ONE, TWO, THREE, FOUR };
    enum : uint32_t { WHICH = 0xc, PLACES = 8, DESIGNS = 0x38, WHERE = 0x3fff };
    struct Set { uint16_t which, at, to, unknown; };
    struct Kept { uint8_t kind, unknown; };
    struct Design { uint32_t unknown; const Kept *all; };
    const Design *const design = in<const Design *const *>((void *)library, DESIGNS)[in<uint16_t>(self, WHICH)];
    for (uint32_t i = 0; i < list[1]; i++) {
        const Set &set = ((const Set *)(uintptr_t)list[2])[i];
        const uint16_t place = in<const uint16_t *>(self, PLACES)[set.which];
        const uint8_t *const from = (const uint8_t *)(uintptr_t)(banks[1 + (place >> 14)] + (place & WHERE));
        const uint32_t *const value = (const uint32_t *)from;
        const uint32_t k = set.at;
        const auto coloured = [&](uint32_t red, uint32_t green, uint32_t blue, uint32_t clear) { tell(0xb96f90, to + set.to, red, green, blue, clear); };
        switch (design->all[set.which].kind) {
        case TRUTH: to[set.to] = value[k] ? ~0u : 0; break;
        case WORD: to[set.to] = value[k]; break;
        case GREY: {
            int32_t grey = (int32_t)__builtin_llrintl((Exact)((const float *)from)[k] * 255);
            grey = grey < 0 ? 0 : grey;
            grey = grey > 0xff ? 0xff : grey;
            to[set.to] = grey * 0x1010101u;
            break;
        }
        case ONE: coloured(value[k], 0, 0, 0); break;
        case TWO: coloured(value[k * 2], value[k * 2 + 1], 0, 0); break;
        case THREE: coloured(value[k * 3], value[k * 3 + 1], value[k * 3 + 2], 0); break;
        case FOUR: coloured(value[k * 4], value[k * 4 + 1], value[k * 4 + 2], value[k * 4 + 3]); break;
        default: __builtin_debugtrap();
        }
    }
}

// ---- sides of the land that are open -------------------------------------------------------------------------------------------------------------------------------------
struct Place { float x, y, z, w; };
void side_closed(uint8_t *self, const Place &first, const Place &second, const Place &third, const Place &fourth, const uint32_t (&names)[5], uint32_t how) {   // four corners, and what they are named by
    const auto whole_place = [](const Place &from) { 
        Place to = from;
        to.w = FLT_MAX;
        return to;
    };
    alignas(16) const Place corners[4] = {whole_place(first), whole_place(second), whole_place(third), whole_place(fourth)};
    tell(0x419920, self, corners, names, how);
}
struct Beside {   // the corners of the square beside
    alignas(16) Place corners[4];
    Beside(uint8_t *self, uint32_t x, uint32_t z) {
        enum : uint32_t { LAND = 0x50, SQUARES = 0x54, CORNERS = 0x2c };
        for (Place &one : corners) one.w = FLT_MAX;
        void *const land = in<void *>(self, LAND);
        made_known(land);
        ask(in<void *>(land, SQUARES), CORNERS, corners, x, z);
    }
};
uint32_t name_of(uint32_t kind, uint32_t z, uint32_t x) { return (z | kind << 8) << 8 | x; }   // (of a corner or an edge)

// ---- 0x419d90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall side_closed_above(uint8_t *self, const Place *corners, uint32_t x, int32_t z, uint32_t how) {
    g_repeats_zzzzzv++;
    if (z <= 0) return;
    const Beside beside(self, x, (uint8_t)(z - 1));
    const uint32_t names[] = {name_of(1, z, x), name_of(6, z, 0) | (x + 1), name_of(6, z, x), ((uint32_t)z << 8) - 0x100 | x | 0x50000, name_of(8, z, x)};
    side_closed(self, corners[0], corners[1], beside.corners[2], beside.corners[3], names, how);
}

// ---- 0x419f10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall side_closed_left(uint8_t *self, const Place *corners, int32_t x, uint32_t z, uint32_t how) {
    g_repeats_zzzzzv++;
    if (x <= 0) return;
    const Beside beside(self, (uint8_t)(x - 1), z);
    const uint32_t names[] = {name_of(2, z, x), name_of(6, z, x), (z + 1) << 8 | x | 0x60000, name_of(4, z, x - 1), name_of(7, z, x)};
    side_closed(self, corners[2], corners[0], beside.corners[3], beside.corners[1], names, how);
}

// ---- 0xa2ab50 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall names_joined(uint8_t *self, Block *to) {   // of all that are free, one after the other
    g_repeats_zzzzzv++;
    enum : uint32_t { MANY = 0x1c, ALL = 0x20, NAME = 0x40, IS_TAKEN = 0x48 };
    Text all(no_wide_text());
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const its = in<uint8_t **>(self, ALL)[i];
        if (in(its, IS_TAKEN)) continue;
        Text name;
        added(all.block, *joined(in<Block>(its, NAME), &name.block, " "));
    }
    *to = all.shared();
    return to;
}

// ---- 0xae6130 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall kinds_copied(uint8_t *self, uint8_t *from) {   // each of its things used once more, and named as there
    g_repeats_zzzzzv++;
    enum : uint32_t { MAKER = 0x13ce590, KIND = 0x13ce570, SIZE = 0x1c, THINGS = 0x40, MANY = 0x44, NAMES = 0x48, NAMES_MANY = 0x4c, IS_COPY = 0x60, USERS = 0x78 };
    tell(0x800a80, self, at(MAKER), 0u, 0u);
    in(self, 0) = 0xf957f8, in(self, 4) = 0xf957f4;
    in(self, THINGS) = in(self, MANY) = 0;
    in(self, NAMES) = in(self, NAMES_MANY) = 0;
    tell(0xae4f40, self + THINGS, in(from, MANY));
    tell(0x460e80, self + NAMES, in(from, NAMES_MANY));
    self[IS_COPY] = 1;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        tell(0xae1620, in<uint8_t *>(self, THINGS) + i * SIZE, in<uint8_t *>(from, THINGS) + i * SIZE);
        in(other<KIND>(in<uint8_t *>(self, THINGS), i * SIZE), USERS)++;
        text_shared(in<Block *>(self, NAMES)[i], in<Block *>(from, NAMES)[i]);
    }
    return self;
}

// ---- 0xa89220 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall dirt_named(Block *to, uint32_t dirt) {
    g_repeats_zzzzzv++;
    static const uint32_t NAMES[] = {0x1304d88, 0x12fbe08, 0x12ff090, 0x1304da4, 0x12f8e38, 0x13005c8};
    const uint32_t how = tell(0xa883a0, to, dirt);
    *to = how < 6 ? text_at(NAMES[how]) : wide_text("Unknown dirtiness!");
    return to;
}

// ---- 0x5880e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_ended(uint8_t *self) {   // its sound, its lights and what it follows
    g_repeats_zzzzzv++;
    static const uint32_t TABLES[][2] = {{0, 0xf3c838}, {4, 0xf3c834}, {0x40, 0xf3c7a8}, {0x50, 0xf3c784}, {0x54, 0xf3c760}, {0x140, 0xf3c6c0}, {0x198, 0xf3c6b4}};
    enum : uint32_t { NAME = 0x1c8, SECOND_NAME = 0x1cc, FOLLOWS = 0x1d4, LIGHTS = 0x1fc, LIGHTS_MANY = 4, SOUND = 0x20c, WORLD = 0x12f4e4c };
    tables_set(self, TABLES);
    of(0x4ad740, self + FOLLOWS);
    if (in<int32_t>(self, SOUND) >= 0) {
        const uint32_t sound = in(self, SOUND);
        tell(0x734360, called<void *>(0x47dbd0), sound);
        in<int32_t>(self, SOUND) = -1;
    }
    for (uint32_t i = 0; i < LIGHTS_MANY; i++) {
        const int32_t light = in<int32_t>(self, LIGHTS + i * 4);
        if (light >= 0) tell(0x4cde30, at<void *>(WORLD), light);
    }
    reference_ended(&in(self, FOLLOWS));
    let_go(in<Block>(self, SECOND_NAME));
    let_go(in<Block>(self, NAME));
    of(0x4c48d0, self);
}

// ---- 0x7e3ae0 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall watched_named(uint8_t *self, Block *to) {
    g_repeats_zzzzzv++;
    enum What : uint32_t { PERSON_WATCHED, STAFF, PLACE, WINDOW };
    enum : uint32_t { KIND = 0x114, ITS = 0x118, PERSON_NAME = 0x48, STAFF_KIND = 0x1b4, PLACE_NAME = 0x90, WINDOW_OF = 0x84, NONE = 0x1302ba0 };
    uint8_t *const its = in<uint8_t *>(self, ITS);
    switch (in(self, KIND)) {
    case PERSON_WATCHED: ask(its + PERSON_NAME, 0, to); return to;
    case STAFF: ((void(__fastcall *)(Block *, uint8_t, uint32_t))0x444f10)(to, 1, in(its, STAFF_KIND)); return to;
    case PLACE: ask(its, PLACE_NAME, to); return to;
    case WINDOW:
        if (void *const window = ask<void *>(its, WINDOW_OF)) {
            *to = *of<Block *>(0x4c0850, window);
            (*to)->holders++;
            return to;
        }
        *to = text_at(NONE);
        return to;
    }
    *to = wide_text("");
    return to;
}

// ---- 0x674180 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall custom_opened(uint8_t *self) {   // a window about it over its own
    g_repeats_zzzzzv++;
    enum : uint32_t { SCOPE = 0x12f81ac, HEARS = 0xf0, WHERE = 0x10c, PLACED = 6, SHOWN = 0xf4 };
    void *window = nullptr;
    if (void *const room = memory(0x15c)) {
        const Text title(wide_text("Custom"));
        Text full;
        window = tell<void *>(0x4237f0, room, 0u, tell(0x6a39d0, &full.block, &title.block, self, at(SCOPE)), 0u, self);
    }
    if (!window) return;
    tell(0x6728b0, window, self ? self + HEARS : nullptr);
    tell(0x6b1330, window, (uint32_t)PLACED, in(self, WHERE));
    ask(window, SHOWN);
}

// ---- keys that a deed is done by -----------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { DEED_HEARS = 4, DEED_KEYS = 0x24, DEED_IS_ON = 0x64, DEED_LOOKS = 0x68, DEED_WHICH = 0x6c, DEED_WAS_ON = 0x70, DEED_NAME = 0x74, DEED_OF = 0x94, DEED_LINK = 0x98, DEEDS = 0x1305d5c, DEEDS_LIST = 0x34 };
void deed_begun(uint8_t *self, uint32_t looks, uint32_t which, uint8_t *keeper) {
    in(self, 0) = 0xf2694c;
    tell(0x6af6c0, self + DEED_HEARS, self);
    of(0xbd2740, self + DEED_KEYS);
    in(self, DEED_WHICH) = which;
    static const uint32_t TABLES[][2] = {{0, 0xf60cd0}, {DEED_HEARS, 0xf60ca4}, {DEED_KEYS, 0xf60ca0}};
    tables_set(self, TABLES);
    in(self, DEED_LOOKS) = looks;
    tell(0x6af710, self + DEED_NAME, keeper, self + DEED_HEARS);
}
void deed_known(uint8_t *self, uint8_t *maker) {
    enum : uint32_t { MAKER = 0x1305d6c, KIND = 0x1305d04 };
    ((Node *)(self + DEED_LINK))->value = self;
    ::made_known(maker, MAKER, KIND, DEED_HEARS);
}
void deed_listed(uint8_t *self, uint8_t *keeper) {
    tell(0xbd3750, self + DEED_KEYS, in(keeper, DEED_OF) >> 2 & 0xffffff01);
    self[DEED_WAS_ON] = self[DEED_IS_ON];
    linked_after(in<Node *>(at<void *>(DEEDS), DEEDS_LIST), (Node *)(self + DEED_LINK));
}

// ---- 0x6b3190 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall deed_of_window(uint8_t *self, uint32_t looks, uint32_t which, uint8_t *maker, uint8_t *keeper, uint8_t *window) {
    g_repeats_zzzzzv++;
    enum : uint32_t { ITS_DEED = 0x38 };
    deed_begun(self, looks, which, keeper);
    in<uint8_t *>(self, DEED_OF) = window;
    deed_known(self, maker);
    in<uint8_t *>(window, ITS_DEED) = self;
    of(0x6b2880, window);
    deed_listed(self, keeper);
    return self;
}

// ---- 0x6b2ff0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall deed_of_keys(uint8_t *self, uint32_t looks, uint32_t which, uint8_t *maker, uint8_t *keeper, const uint32_t *keys, const uint32_t *second_keys) {
    g_repeats_zzzzzv++;
    deed_begun(self, looks, which, keeper);
    in(self, DEED_OF) = 0;
    deed_known(self, maker);
    tell(0xbd34e0, self + DEED_KEYS, keys);
    tell(0xbd34e0, self + DEED_KEYS, second_keys);
    deed_listed(self, keeper);
    return self;
}

// ---- 0x9c48e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall ghost_begun(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {
    g_repeats_zzzzzv++;
    enum : uint32_t { NAMED = 0x10ec9e4, MAKER = 0x13414e8, OBJECT = 8, PLACE_END = 0x5c, SECOND_END = 0x6c, HOW = 0x88, IS_SEEN = 0x90, NUMBER = 0x94, WHAT = 0x98, NUMBERS = 0x13414b8 };
    tell(0xcd2b30, self, at(NAMED));
    tell(0x800a80, self + OBJECT, maker ? maker : at<uint8_t *>(MAKER), a, b);
    static const uint32_t TABLES[][2] = {{OBJECT, 0xf84898}, {0, 0xf84890}, {0xc, 0xf8488c}};
    tables_set(self, TABLES);
    in<float>(self, PLACE_END) = in<float>(self, SECOND_END) = FLT_MAX;
    in(self, HOW) = 0;
    self[IS_SEEN] = 0;
    in(self, WHAT) = 0xf26ae0;
    in<uint8_t *>(self, WHAT + 0x10) = self + WHAT;
    uint8_t *const none = called<uint8_t *>(0x805750);
    in<uint8_t *>(self, WHAT + 4) = none;
    linked_after(in<Node *>(none, 0x20), (Node *)(self + WHAT + 8));
    static const Known KINDS[] = {{0x13414d8, 0u - OBJECT}, {0x1400128, 0u - OBJECT}};
    if (kinds_told(maker, MAKER, KINDS)) ask(maker ? maker : at<uint8_t *>(MAKER), 4);
    if (!maker) at<uint8_t *>(MAKER)[4] = 1;
    in(self, NUMBER) = tell(0xcdee80, (void *)NUMBERS, self);
    return self;
}

// ---- 0xb9f740 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall link_placed(uint8_t *self, Node *link) {   // among those of the group that has the square it stands on
    g_repeats_zzzzzv++;
    enum : uint32_t { WIDE = 0x64, HIGH = 0x68, SQUARES = 0x6c, GROUPS = 0x74, GROUP_SIZE = 0xb8, HELD = 0x5c, LISTED = 0xc4, PLACED_AT = 0x40 };
    struct Square { int32_t group; uint32_t unknown[5]; };
    unlinked(link);
    uint8_t *const thing = (uint8_t *)link->value;
    link->next = link->prev = nullptr;
    alignas(16) float where[4];
    where[3] = FLT_MAX;
    tell(0x843c30, thing + PLACED_AT, where);
    uint8_t x, z;
    tell(0x8bcc90, squares_of_land(), where[0], where[2], &x, &z);
    const int32_t wide = in<int32_t>(self, WIDE);
    const int32_t group = x < wide && z < in<int32_t>(self, HIGH) ? in<const Square *>(self, SQUARES)[wide * z + x].group : -1;
    uint8_t *const held = other<0x13d0634>(in<uint8_t *>(self, GROUPS) + group * (int32_t)GROUP_SIZE, HELD);
    linked_after(in<Node *>(held, LISTED), link);
}

// ---- 0x86df00 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall finder_begun(uint8_t *self, uint32_t of_what, uint8_t *maker, uint8_t how) {
    g_repeats_zzzzzv++;
    enum : uint32_t { HEARS = 8, WAYS = 0x2c, OF_WHAT = 0x30, FOUND = 0x34, HOW = 0x40, MAKER = 0x1310ea0 };
    in(self, 0) = 0xf2694c;
    const uint32_t none[2] = {};
    tell(0x48c9c0, self + HEARS, self, none);
    of(0x4749d0, self + WAYS);
    for (uint32_t i = 0; i < 3; i++) in(self, FOUND + i * 4) = 0;
    static const uint32_t TABLES[][2] = {{0, 0xf7849c}, {HEARS, 0xf78490}, {WAYS, 0xf78474}};
    tables_set(self, TABLES);
    in(self, OF_WHAT) = of_what;
    self[HOW] = how;
    static const Known KINDS[] = {{0x1310ea4, 0}, {0x12f4640, HEARS}, {0x12f007c, WAYS}};
    kinds_told(maker, MAKER, KINDS);
    if (!maker) at<uint8_t *>(MAKER)[4] = 1;
    of(0x86d880, self);
    return self;
}

// ---- 0x9d4800 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__cdecl car_parts() {   // read when there is such a file, or new
    g_repeats_zzzzzv++;
    enum : uint32_t { KIND = 0x1341614, OBJECT = 0xc };
    const Text path(wide_text(".\\Cars\\CarParts.pc"));
    if (is_file(path.block)) {
        uint32_t reference[7];
        void *const object = in<void *>(in<void *>(((void *(__fastcall *)(uint32_t *, const Block *))0x803d30)(reference, &path.block), 4), OBJECT);
        uint8_t *const parts = object ? part_in(object, KIND) : nullptr;
        of(0x40f730, reference);
        if (parts) return parts;
    }
    return made_new(0x48, 0x9d4420, 0u, 0u, 0u);
}

// ---- 0xb13c50 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall chase_named(uint8_t *self, Block *to) {
    g_repeats_zzzzzv++;
    enum : uint32_t { DONE = 0x78 };
    enum : int32_t { FLEEING = 5, FINISHED = 9 };
    const int32_t done = in<int32_t>(self, DONE);
    if (done >= FINISHED) *to = wide_text("WAS_CHASE FINISHED (DEBUG)");
    else {
        const GameTextRef found(done < FLEEING ? "WildAnimalState_Chasing" : "WildAnimalState_Fleeing");
        *to = words_of(found);
    }
    return to;
}

// ---- 0x8781c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall tile_found(uint8_t *self, uint8_t *land, int32_t x, int32_t z, int32_t *side) {   // what is on a square that shows something, and which way it lies when the land is turned
    g_repeats_zzzzzv++;
    struct Tile { uint32_t flags, unknown[3]; int32_t side; };
    struct Grid { uint32_t unknown[4]; int32_t wide; uint32_t unknown14; const Tile *all; };
    enum : uint32_t { GRID = 0x9c, TURNED = 0xac, IS_SHOWN = 2 };
    static_assert(sizeof(Tile) == 0x14 && offsetof(Grid, all) == 0x18);
    const auto tile = [=]() -> const Tile & {
        const Grid &grid = *in<const Grid *>(land, GRID);
        return grid.all[grid.wide * z + x];
    };
    if (!(tile().flags & IS_SHOWN)) return 0;
    const char *const named = of<const char *>(0x827ef0, land);
    const Text name(named ? wide_text(named) : no_wide_text());
    const uint32_t found = tell(0x878090, self, &name.block);
    int32_t its = tile().side;
    const int32_t turned = in<int32_t>(land, TURNED);
    if (its >= 2 && its <= 5) {   // (four sides)
        its += turned;
        if (its > 5) its -= 4;
    } else if ((its == 6 || its == 7) && (turned == 1 || turned == 3)) its = its == 6 ? 7 : 6;   // (two ways across)
    *side = its;
    return found;
}

// ---- 0x690150 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall columns_kept(uint8_t *self, int32_t many) {   // those too many ended, those that are missing made
    g_repeats_zzzzzv++;
    struct Column { uint8_t *its; int32_t which; };
    enum : uint32_t { FLAGS = 0x94, OWNER = 0xfc, MANY = 0x164, FIRST = 0x168, WHERE = 0x188, ALL = 0x190, PLACED = 6, IS_NONE = 0x400000, SIZE = 0x13c };
    const auto all = [self] { return in<Column *>(self, ALL); };
    for (int32_t i = many; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const its = all()[i].its;
        of(0x6b0e30, its);
        deleted(its);
    }
    if (many != in<int32_t>(self, MANY)) tell(0x68f810, self + ALL, many);
    for (int32_t i = in<int32_t>(self, MANY); i < many; i++) {
        all()[i].which = -1;
        uint8_t *const made = (uint8_t *)made_new(SIZE, 0x67be80, 0u, 0u, 0x11u, 0x181u);
        all()[i].its = made;
        uint8_t *const its = all()[i].its;
        tell(0x6b1330, its, (uint32_t)PLACED, in(self, WHERE));
        in(its, OWNER) = in(self, OWNER);
        tell(0x67a940, its, of(0x67ab70, self));
    }
    const bool is_past = in<int32_t>(self, FIRST) >= many;
    in<int32_t>(self, MANY) = many;
    if (is_past) tell(0x68faf0, self, 0u);
    if (many) {
        in(self, FLAGS) &= ~IS_NONE;
        of(0x68f990, self);
    } else in(self, FLAGS) |= IS_NONE;
}

// ---- 0x830210 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall shape_chosen(uint8_t *self) {   // by chance one of two, when none was yet
    g_repeats_zzzzzv++;
    enum : uint32_t { KIND = 0x130ab8c, FROM = 0x84, SHAPE = 0x174, WHICH = 0x190, NAMED = 8 };
    if (!other<KIND>(self, SHAPE)) {
        const int32_t which = in<int32_t>(self, WHICH);
        if (which < 0) return nullptr;
        uint8_t *const from = in<uint8_t *>(self, FROM) + 8;
        uint32_t room[10], reference[7];
        void *const its = ask<void *>(from, NAMED, room, which);
        const uint32_t is_even = ~called(0x4751e0) & 1;
        tell(0x82e160, reference, ((uint32_t(__fastcall *)(uint32_t, void *, void *))0x7f4f10)(is_even, its, self));
        tell(0x82e010, self + SHAPE, reference);
        of(0x40f730, reference);
    }
    return other<KIND>(self, SHAPE);
}

// ---- 0x808bf0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall fields_read(uint8_t *self, uint8_t *kinds, uint32_t of_what, uint32_t many, void *stream) {   // each by its name, those that are not known kept as they are
    g_repeats_zzzzzv++;
    struct Field { uint32_t kind, size, unknown[2]; char name[0x170]; } field;
    uint8_t room[0x78];
    enum : uint32_t { KINDS = 4, OF_WHAT = 8, ALL = 0xc, MANY = 0x10, MAKES = 4, KINDS_MAKERS = 0xc, KINDS_LOOK = 4, KINDS_MANY = 0x18 };
    in<uint8_t *>(self, KINDS) = kinds;
    in(self, OF_WHAT) = of_what;
    in(self, 0) = 0xf75480;
    in(self, MANY) = many;
    in<void *>(self, ALL) = room_for_many(many * 4);
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        ((void(__fastcall *)(void *, Field *))0x806610)(stream, &field);
        void *maker = nullptr;
        if (kinds) {
            const char *const name = field.name;
            uint32_t which;
            uint8_t unused;
            if (((uint8_t(__fastcall *)(const char *const *, uint32_t, uint32_t, uint32_t *, uint8_t *))0x807970)(&name, in(kinds, KINDS_LOOK), in(kinds, KINDS_MANY), &which, &unused)) maker = in<void **>(kinds, KINDS_MAKERS)[which];
        }
        void *const made = maker ? ask<void *>(maker, MAKES, room, field.kind, field.size, stream) : made_new(0xc, 0x806960, field.kind, field.size, stream);
        in<void **>(self, ALL)[i] = made;
    }
    return self;
}

// ---- 0xb7e990 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_watched(uint8_t *self, uint8_t *animal) {   // what is wrong with it, where it is, and what it was last at
    g_repeats_zzzzzv++;
    enum : uint32_t { FLAGS = 0xcd, HAS_YOUNG = 0xce, IS_LOW = 0xcf, LAST = 0xd0, IS_KEPT = 0xd4, PLACE = 0xe0, ITS = 0xf0, IS_WELL = 0xfd, ITS_LAST = 0xec, YOUNG = 0x94 };
    self[IS_LOW] = self[HAS_YOUNG] = self[FLAGS] = 0;
    const auto is_kept = [self] { return in<volatile uint8_t>(self, IS_KEPT) != 0; };
    if (!is_kept()) {
        const int32_t least = of<int32_t>(0xb34b80, of<void *>(0xb7a5a0, self));
        if (of<int32_t>(0xb34b10, animal) < least) self[IS_LOW] = 1;
        else if (!is_kept() && !animal[IS_WELL] && is_one(in<const Node *>(of<void *>(0xb37ca0, animal), YOUNG))) self[HAS_YOUNG] = 1;
        if (!is_kept()) in(self, LAST) = in(animal, ITS_LAST);
    }
    uint32_t room[4];
    memcpy(self + PLACE, tell<const uint32_t *>(0xb354d0, animal, room), 12);
    kept_anew(self + ITS, 0xf29584, animal, 0x44e540);
    tell(0xb7c9a0, self, animal);
}

// ---- 0x695e80 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Run {   // a run of points in the one list of them all; those that are free are chained by their numbers
    uint32_t unknown[4];
    uint32_t how;
    uint16_t number, next;
    uint32_t place;
    uint32_t words[4];
    int32_t many, from;
    uint32_t of_what, unknown38[2];
};
uint8_t *__stdcall run_begun(uint32_t kind, int32_t many, const uint32_t *of_what) {
    g_repeats_zzzzzv++;
    enum : uint32_t { FREE = 0x10eedb4, FIRST = 0x10eedcc, LAST = 0x10eedce, RUNS = 0x12f84cc, RUNS_MANY = 0x12f84d0, POINTS_USED = 0x12f84bc, POINTS = 0x12f85ec, POINTS_MANY = 0x12f85f0, KEPT = 0x12f8614, KEPT_MANY = 0x12f861c, MORE = 0x100 };
    enum : uint16_t { NONE = 0xffff };
    struct Kept { uint32_t unknown[8], words[4], unknown30[4]; };
    static_assert(sizeof(Run) == 0x40 && offsetof(Run, how) == 0x10 && offsetof(Run, from) == 0x30 && sizeof(Kept) == 0x40);
    const auto run = [](uint32_t which) -> Run & { return at<Run *>(RUNS)[which]; };
    uint16_t which = at<uint16_t>(FREE);
    if (which == NONE) {   // more of them
        const uint32_t before = at(RUNS_MANY), after = before + MORE;
        tell(0x6930b0, (void *)RUNS, after);
        for (uint32_t i = before; i < after; i++) run(i).number = (uint16_t)i, run(i).next = (uint16_t)(i + 1);
        run(after - 1).next = NONE;
        which = (uint16_t)before;
    }
    Run &its = run(which);
    const uint16_t next = its.next;
    at<uint16_t>(FREE) = next;
    if (!tell<uint8_t>(0x691d80, (void *)KEPT, kind, 0u, 0u, &its, 0u, 0u, &its.place)) {
        its.next = next;
        at<uint16_t>(FREE) = its.number;
        return nullptr;
    }
    const Kept &last = at<const Kept *>(KEPT)[at<int32_t>(KEPT_MANY) - 1];
    its.how = (its.how & 0xffffff03) | 3;
    const int32_t from = at<int32_t>(POINTS_USED);
    at<int32_t>(POINTS_USED) = from + many + 1;
    if (from + many + 1 > at<int32_t>(POINTS_MANY)) tell(0x46f560, (void *)POINTS, from + many + 1);
    its.from = from;
    for (uint32_t i = 0; i < 4; i++) its.words[i] = last.words[i];
    its.many = many;
    its.of_what = *of_what;
    if (at<uint16_t>(FIRST) == NONE) at<uint16_t>(FIRST) = its.number;
    else run(at<uint16_t>(LAST)).next = its.number;
    at<uint16_t>(LAST) = its.number;
    its.next = NONE;
    return at<uint8_t *>(POINTS) + its.from * 8;
}

// ---- 0x445d40 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Corner { uint32_t words[6]; };
void __thiscall square_put(uint8_t **self, const Corner *first, const Corner *second, const Corner *third, const Corner *fourth, uint32_t look) {   // as two triangles, with those of the same look
    g_repeats_zzzzzv++;
    struct Pool { uint32_t unknown[2]; int32_t corners_many, numbers_many; Corner corners[300]; uint16_t numbers[450]; };
    enum : uint32_t { CORNERS = 4, NUMBERS = 6 };
    static_assert(sizeof(Pool) == 0x1fb4 && offsetof(Pool, numbers) == 0x1c30);
    static const uint8_t ORDER[NUMBERS] = {0, 1, 2, 2, 1, 3};
    const int32_t which = tell<int32_t>(0x445af0, self, look, (uint32_t)CORNERS, (uint32_t)NUMBERS);
    Pool &pool = ((Pool *)*self)[which];
    const Corner *const from[CORNERS] = {first, second, third, fourth};
    for (uint32_t i = 0; i < CORNERS; i++) pool.corners[pool.corners_many + i] = *from[i];
    for (uint32_t i = 0; i < NUMBERS; i++) pool.numbers[pool.numbers_many + i] = (uint16_t)(pool.corners_many + ORDER[i]);
    pool.corners_many += CORNERS;
    pool.numbers_many += NUMBERS;
}

// ---- 0x6841a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall letter_put(uint8_t *self, uint32_t place, uint16_t letter) {   // into what is written there
    g_repeats_zzzzzv++;
    enum : uint32_t { WRITTEN = 0x124 };
    Text all;
    part_of_text(*in<const Block *>(self, WRITTEN), &all.block, 0, place);
    const uint32_t before = all.block->length;
    room_for(all.block, before + 2);
    all.block->wide[before] = letter;
    all.block->wide[before + 1] = 0;
    all.block->length = before + 1;
    {
        Text rest;
        added(all.block, *part_of_text(*in<const Block *>(self, WRITTEN), &rest.block, place, -1));
    }
    Block &written = *in<Block *>(self, WRITTEN);
    Block const was = written;
    written = all.block;
    all.block = was;
}

// ---- 0x4e2630 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall ride_put_down(uint8_t *self, uint8_t *maker, void *ride, uint32_t how) {   // shown with the pointer until it is
    g_repeats_zzzzzv++;
    enum : uint32_t { MAKER = 0x12f4f78, SHOWN = 0xa8, SIZE = 0x1b0, PLACE_OF = 0xa8, CLEAR = 0x3e99999a };
    tell(0x4e1ca0, self, maker ? maker : at<uint8_t *>(MAKER), ride, 0u);
    static const uint32_t TABLES[][2] = {{0, 0xf34b90}, {4, 0xf34b8c}, {0xc, 0xf34b88}, {0x10, 0xf34b80}, {0x14, 0xf34b78}, {0x2c, 0xf34b70}};
    tables_set(self, TABLES);
    void *const shown = made_new(SIZE, 0x813fc0, 0u, 0u);
    in<void *>(self, SHOWN) = shown;
    if (!maker) at<uint8_t *>(MAKER)[4] = 1;
    uint8_t *const pointer = pointers();
    tell(0x63a8e0, pointer, in(self, SHOWN));
    tell(0x83f800, in<void *>(self, SHOWN), how, 0u);
    const auto place = [ride] { return ask<const uint32_t *>(ride, PLACE_OF, 0u); };
    const uint32_t *const across = place();
    const uint32_t z = place()[2], y = place()[1];
    tell(0x83dbc0, in<void *>(self, SHOWN), across[0], y, z);
    tell(0x839170, in<void *>(self, SHOWN), 0u, 0u);
    tell(0x839190, in<void *>(self, SHOWN), (uint32_t)CLEAR);
    return self;
}

// ---- 0x5f8290 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall asker_begun(uint8_t *self, uint8_t *maker, uint8_t *first, uint8_t *second) {
    g_repeats_zzzzzv++;
    enum : uint32_t { LIST = 8, LIST_END = 0x14, HEARD = 0x20, HEARS = 0x24, FIRST = 0x44, SECOND = 0x48, BOX = 0x4c, IS_ASKED = 0x50, OF_FIRST = 0x54, OF_SECOND = 0x74, MAKER = 0x12f56ec, KIND = 0x1305d04 };
    in(self, 0) = 0xf2694c;
    Node *const head = (Node *)(self + LIST), *const end = (Node *)(self + LIST_END);
    *head = {end, nullptr, nullptr};
    *end = {nullptr, head, nullptr};
    in(self, HEARD) = 0xf2dfd4;
    tell(0x6af6c0, self + HEARS, self);
    static const uint32_t TABLES[][2] = {{0, 0xf40778}, {4, 0xf40764}, {HEARD, 0xf40760}, {HEARS, 0xf40734}};
    tables_set(self, TABLES);
    in<uint8_t *>(self, FIRST) = first, in<uint8_t *>(self, SECOND) = second;
    in<void *>(self, BOX) = made_new(0x98, 0x6a5e20, 0u, 1u, 1u);
    in(self, IS_ASKED) = 0;
    tell(0x6af710, self + OF_FIRST, first, self + HEARS);
    tell(0x6af710, self + OF_SECOND, second, self + HEARS);
    ::made_known(maker, MAKER, KIND, HEARS);
    return self;
}

// ---- 0x40fb70 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall advert_begun(uint8_t *self, uint8_t *maker, uint32_t of_what, uint32_t kind, Block name, Block path) {   // (the texts are given for good)
    g_repeats_zzzzzv++;
    enum : uint32_t { OBJECT = 0x14, HEARS = 0x18, KIND = 0x20, SHOWN = 0x24, NAME = 0x28, PATH = 0x2c, NAMED = 0x10ec9e8, MAKER = 0x1103a80, HEARD = 0x1400128 };
    tell(0x413650, self, of_what);
    in(self, OBJECT) = 0xf2694c;
    tell(0xcd2b30, self + HEARS, at(NAMED));
    static const uint32_t TABLES[][2] = {{0, 0xf26b28}, {OBJECT, 0xf26b20}, {HEARS, 0xf26b18}};
    tables_set(self, TABLES);
    in(self, KIND) = kind;
    in(self, SHOWN) = 0;
    in<Block>(self, NAME) = name;
    in<Block>(self, PATH) = path;
    ::made_known(maker, MAKER, HEARD, HEARS - OBJECT);
    return self;
}

// ---- 0x4c1d20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall visitor_ready(uint8_t *self) {   // how much it has, its number, its name and what it wants
    g_repeats_zzzzzv++;
    enum : uint32_t { NAME = 0x6c, HAS = 0x7c, DEEDS_KEPT = 0x9c, DEEDS_MANY = 0xa0, WANTS = 0xac, NUMBER = 0xb0, FLAGS = 0xe4, STATE = 0x104, SETTINGS = 0x1106c54, FIRST_HAS = 0x48, WORLD = 0x12f4e4c, MANY = 10, IS_READY = 2 };
    if (in<float>(self, HAS) < 0) {
        void *settings = at<void *>(SETTINGS);
        if (!settings) settings = called<void *>(0x444090);
        in(self, HAS) = in(settings, FIRST_HAS);
    }
    in(self, FLAGS) &= ~3u;
    of(0x845e40, self);
    if (in(self, DEEDS_MANY) != MANY) tell(0x4bf730, self + DEEDS_KEPT, (uint32_t)MANY);
    in(self, NUMBER) = tell(0x4ccde0, at<void *>(WORLD), self);
    if (!in<Block>(self, NAME)->length) {
        {
            Text name;
            text_shared(in<Block>(self, NAME), *tell<Block *>(0x4c0db0, self, &name.block));
        }
        of(0x4c0c90, self);
    }
    uint8_t *const wants = (uint8_t *)memory(0x14);
    if (wants) {
        tell(0x443ee0, wants, 1u, 0u);
        in(wants, 0) = 0xf31eb4;
        in<uint8_t *>(wants, 0x10) = self;
    }
    in<uint8_t *>(self, WANTS) = wants;
    in(self, STATE) = IS_READY;
}

// ---- 0xaf3d80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall burst_ended(uint8_t *self) {   // its light or its glow put out first
    g_repeats_zzzzzv++;
    enum : uint32_t { HEARS = 0x40, OF_WHAT = 0x48, SECOND = 0xbc, LINK = 0xd8, SHOWN = 0xe4, SHOWN_KIND = 0xe8, THIRD = 0xf0, IS_TOLD = 0x10c, KEEPER = 0x133a380, KIND = 0x13ce628, OBJECT = 0xc, ENDED = 0x1c };
    enum : uint32_t { LIGHT, GLOW, NOTHING };
    static const uint32_t TABLES[][2] = {{0, 0xf968c8}, {4, 0xf968c4}, {HEARS, 0xf968bc}};
    tables_set(self, TABLES);
    if (in<int32_t>(self, SHOWN) > -1) {
        void *const keeper = at<void *>(KEEPER);
        if (in(self, SHOWN_KIND) == LIGHT) tell(0x94eeb0, keeper, in(self, SHOWN), 1u);
        else if (in(self, SHOWN_KIND) == GLOW) tell(0x94ef60, keeper, in(self, SHOWN));
        in(self, SHOWN_KIND) = NOTHING;
        in<int32_t>(self, SHOWN) = -1;
    }
    if (void *const object = in<void *>(in<void *>(self, OF_WHAT + 4), OBJECT))
        if (self[IS_TOLD]) ask(part_in(object, KIND), ENDED);
    unlink((Node *)(self + LINK));
    reference_gone(self, THIRD);
    reference_gone(self, SECOND);
    reference_gone(self, OF_WHAT);
    of(0xcd2b50, self + HEARS);
    of(0x800940, self);
}

// ---- 0xb08ab0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall fence_put_down(uint8_t *self, uint8_t *maker, uint32_t what, uint32_t how, uint32_t) {   // shown with the pointer until it is
    g_repeats_zzzzzv++;
    enum : uint32_t { OF_POINTER = 4, SHOWN = 0xc, SIZE = 0x280, MAKER = 0x13ce6b0, LOOK = 0xc8, FLAGS = 0xec, ITS_LOOK = 0x1302d7c, IS_HELD = 4 };
    in(self, 0) = 0xf2694c;
    tell(0x63d060, self + OF_POINTER, pointers());
    in(self, 0) = 0xf9768c, in(self, OF_POINTER) = 0xf97688;
    void *const made = made_new(SIZE, 0xb433a0, 0u, 0u);
    in<void *>(self, SHOWN) = made;
    if (!maker) at<uint8_t *>(MAKER)[4] = 1;
    const auto shown = [self] { return in<void *>(self, SHOWN); };
    in(shown(), LOOK) = at(ITS_LOOK);
    tell(0xb437b0, shown(), what, how, 0u, 0u);
    in(shown(), FLAGS) |= IS_HELD;
    of(0xb42390, shown());
    tell(0xb42380, shown(), 0u);
    uint8_t *const pointer = pointers();
    tell(0x63a8e0, pointer, shown());
    return self;
}

// ---- 0x615b60 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall pair_begun(uint8_t *self, const Block *name, uint8_t *beside, const Block *more, uint32_t of_what, const uint32_t *look, const uint32_t *look_beside, uint32_t is_on, uint32_t a, uint32_t b) {   // a title of its own by what it is about
    g_repeats_zzzzzv++;
    enum : uint32_t { TITLE = 0xd4, BESIDE = 0xd8, OF_WHAT = 0xdc, IS_ON = 0xe0, SIZE = 0x118, LOOK = 0xe0, WRITTEN = 0x114, HOW = 0x210 };
    tell(0x6af7e0, self, a, b);
    in(self, 0) = 0xf42c08, in(self, 4) = 0xf42bf4;
    void *const title = made_new(SIZE, 0x6ab2a0, 0u, 0u, (uint32_t)HOW);
    in<void *>(self, TITLE) = title;
    in<uint8_t *>(self, BESIDE) = beside;
    in(self, OF_WHAT) = of_what;
    self[IS_ON] = (uint8_t)is_on;
    {
        Text full;
        const Block *const its = joined(*name, &full.block, *more);
        text_shared(in<Block>(in<void *>(self, TITLE), WRITTEN), *its);
    }
    in(in<void *>(self, TITLE), LOOK) = *look;
    in(in<void *>(self, BESIDE), LOOK) = *look_beside;
    return self;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8e4070[] = {0x83, 0xec, 0x1c, 0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x04, 0x8b, 0x4f, 0x08, 0x33};
REWRITE("RepeatsZZZZZV::ChangesShown", 0x8e4070, first_0x8e4070, (&changes_shown), &g_repeats_zzzzzv);
static const uint8_t first_0xb9e690[] = {0x6a, 0xff, 0x68, 0xdf, 0xa7, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::PathsBegun", 0xb9e690, first_0xb9e690, (&paths_begun), &g_repeats_zzzzzv);
static const uint8_t first_0x717050[] = {0x51, 0x53, 0x55, 0x8b, 0x6c, 0x24, 0x10, 0x56, 0x57, 0x33, 0xff, 0x3b, 0xef, 0x8b};
REWRITE("RepeatsZZZZZV::PointedAt", 0x717050, first_0x717050, (&pointed_at), &g_repeats_zzzzzv);
static const uint8_t first_0xbde370[] = {0x83, 0xec, 0x14, 0x53, 0x8b, 0xd9, 0x8b, 0x4c, 0x24, 0x1c, 0x0f, 0xb7, 0x43, 0x0c};
REWRITE("RepeatsZZZZZV::ConstantsSet", 0xbde370, first_0xbde370, (&constants_set), &g_repeats_zzzzzv);
static const uint8_t first_0x419d90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZV::SideClosedAbove", 0x419d90, first_0x419d90, (&side_closed_above), &g_repeats_zzzzzv);
static const uint8_t first_0x419f10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZV::SideClosedLeft", 0x419f10, first_0x419f10, (&side_closed_left), &g_repeats_zzzzzv);
static const uint8_t first_0xa2ab50[] = {0x6a, 0xff, 0x68, 0x89, 0xc2, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::NamesJoined", 0xa2ab50, first_0xa2ab50, (&names_joined), &g_repeats_zzzzzv);
static const uint8_t first_0xae6130[] = {0x6a, 0xff, 0x68, 0xde, 0xc0, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::KindsCopied", 0xae6130, first_0xae6130, (&kinds_copied), &g_repeats_zzzzzv);
static const uint8_t first_0xa89220[] = {0x6a, 0xff, 0x68, 0xdd, 0x4e, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::DirtNamed", 0xa89220, first_0xa89220, (&dirt_named), &g_repeats_zzzzzv);
static const uint8_t first_0x5880e0[] = {0x6a, 0xff, 0x68, 0xc2, 0x0f, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::CarEnded", 0x5880e0, first_0x5880e0, (&car_ended), &g_repeats_zzzzzv);
static const uint8_t first_0x7e3ae0[] = {0x6a, 0xff, 0x68, 0x86, 0x93, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::WatchedNamed", 0x7e3ae0, first_0x7e3ae0, (&watched_named), &g_repeats_zzzzzv);
static const uint8_t first_0x674180[] = {0x6a, 0xff, 0x68, 0xa8, 0x85, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::CustomOpened", 0x674180, first_0x674180, (&custom_opened), &g_repeats_zzzzzv);
static const uint8_t first_0x6b3190[] = {0x6a, 0xff, 0x68, 0xd1, 0xe8, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::DeedOfWindow", 0x6b3190, first_0x6b3190, (&deed_of_window), &g_repeats_zzzzzv);
static const uint8_t first_0x6b2ff0[] = {0x6a, 0xff, 0x68, 0x91, 0xe8, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::DeedOfKeys", 0x6b2ff0, first_0x6b2ff0, (&deed_of_keys), &g_repeats_zzzzzv);
static const uint8_t first_0x9c48e0[] = {0x6a, 0xff, 0x68, 0xe1, 0x3d, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::GhostBegun", 0x9c48e0, first_0x9c48e0, (&ghost_begun), &g_repeats_zzzzzv);
static const uint8_t first_0xb9f740[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0x75, 0x08};
REWRITE("RepeatsZZZZZV::LinkPlaced", 0xb9f740, first_0xb9f740, (&link_placed), &g_repeats_zzzzzv);
static const uint8_t first_0x86df00[] = {0x6a, 0xff, 0x68, 0x66, 0x23, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::FinderBegun", 0x86df00, first_0x86df00, (&finder_begun), &g_repeats_zzzzzv);
static const uint8_t first_0x9d4800[] = {0x6a, 0xff, 0x68, 0x6e, 0x4e, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::CarParts", 0x9d4800, first_0x9d4800, (&car_parts), &g_repeats_zzzzzv);
static const uint8_t first_0xb13c50[] = {0x6a, 0xff, 0x68, 0x81, 0x0d, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::ChaseNamed", 0xb13c50, first_0xb13c50, (&chase_named), &g_repeats_zzzzzv);
static const uint8_t first_0x8781c0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe3, 0x35, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::TileFound", 0x8781c0, first_0x8781c0, (&tile_found), &g_repeats_zzzzzv);
static const uint8_t first_0x690150[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x3b, 0xb8, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::ColumnsKept", 0x690150, first_0x690150, (&columns_kept), &g_repeats_zzzzzv);
static const uint8_t first_0x830210[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa8, 0xf5, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZV::ShapeChosen", 0x830210, first_0x830210, (&shape_chosen), &g_repeats_zzzzzv);
static const uint8_t first_0x808bf0[] = {0x6a, 0xff, 0x68, 0x57, 0xc9, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::FieldsRead", 0x808bf0, first_0x808bf0, (&fields_read), &g_repeats_zzzzzv);
static const uint8_t first_0xb7e990[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x08, 0x82, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZV::AnimalWatched", 0xb7e990, first_0xb7e990, (&animal_watched), &g_repeats_zzzzzv);
static const uint8_t first_0x695e80[] = {0x53, 0x56, 0x57, 0x66, 0x8b, 0x3d, 0xb4, 0xed, 0x0e, 0x01, 0x66, 0x81, 0xff, 0xff};
REWRITE("RepeatsZZZZZV::RunBegun", 0x695e80, first_0x695e80, (&run_begun), &g_repeats_zzzzzv);
static const uint8_t first_0x445d40[] = {0x8b, 0x44, 0x24, 0x14, 0x56, 0x6a, 0x06, 0x6a, 0x04, 0x50, 0x8b, 0xf1, 0xe8, 0x9f};
REWRITE("RepeatsZZZZZV::SquarePut", 0x445d40, first_0x445d40, (&square_put), &g_repeats_zzzzzv);
static const uint8_t first_0x6841a0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x10, 0xa1, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::LetterPut", 0x6841a0, first_0x6841a0, (&letter_put), &g_repeats_zzzzzv);
static const uint8_t first_0x4e2630[] = {0x6a, 0xff, 0x68, 0x0e, 0x5f, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::RidePutDown", 0x4e2630, first_0x4e2630, (&ride_put_down), &g_repeats_zzzzzv);
static const uint8_t first_0x5f8290[] = {0x6a, 0xff, 0x68, 0x17, 0x78, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::AskerBegun", 0x5f8290, first_0x5f8290, (&asker_begun), &g_repeats_zzzzzv);
static const uint8_t first_0x40fb70[] = {0x6a, 0xff, 0x68, 0x1c, 0x58, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::AdvertBegun", 0x40fb70, first_0x40fb70, (&advert_begun), &g_repeats_zzzzzv);
static const uint8_t first_0x4c1d20[] = {0x6a, 0xff, 0x68, 0xa3, 0x2e, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::VisitorReady", 0x4c1d20, first_0x4c1d20, (&visitor_ready), &g_repeats_zzzzzv);
static const uint8_t first_0xaf3d80[] = {0x6a, 0xff, 0x68, 0xe6, 0xdc, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::BurstEnded", 0xaf3d80, first_0xaf3d80, (&burst_ended), &g_repeats_zzzzzv);
static const uint8_t first_0xb08ab0[] = {0x6a, 0xff, 0x68, 0x84, 0xf9, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::FencePutDown", 0xb08ab0, first_0xb08ab0, (&fence_put_down), &g_repeats_zzzzzv);
static const uint8_t first_0x615b60[] = {0x6a, 0xff, 0x68, 0xdb, 0xae, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZV::PairBegun", 0x615b60, first_0x615b60, (&pair_begun), &g_repeats_zzzzzv);
