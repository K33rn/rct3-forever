// More of the kind before: things that end with all they have, a ride's windows and graphs begun, pieces for the ground's squares made, buffers for the card, names checked and looked up,
// a square's two halves drawn, flames, a view looked for, tracks copied.
#include "drawn_together.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzs;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
uint8_t *ready(uint8_t *thing) {
    made_known(thing);
    return thing;
}
template <uint32_t HEADER = 4> void many_ended(void *all, uint32_t size, uint32_t ender) {   // how many there are is kept before them
    uint8_t *const start = (uint8_t *)all - HEADER;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, in(start, 0), ender);
    freed(start);
}
template <uint32_t MANY> void each_deleted(void *self, const uint16_t (&all)[MANY]) {
    for (const uint32_t one : all) deleted(in<void *>(self, one));
}
template <uint32_t MANY> void each_freed(void *self, const uint16_t (&all)[MANY]) {
    for (const uint32_t one : all) freed(in<void *>(self, one));
}
uint8_t *ground_ready() {   // the ground, made when first asked for
    enum : uint32_t { ITS = 0x1311650, SIZE = 0x98, WIDE = 90 };
    if (!at<void *>(ITS)) {
        if (void *const room = memory(SIZE)) tell(0x8d63a0, room, 0u, 0u, 0u);
        ready(at<uint8_t *>(ITS));
        tell(0x8d41b0, at<void *>(ITS), (uint32_t)WIDE, (uint32_t)WIDE);
    }
    return ready(at<uint8_t *>(ITS));
}
uint8_t *lights() {   // (made when first asked for)
    uint8_t *const its = at<uint8_t *>(0x13429a8);
    return its ? its : called<uint8_t *>(0xa63450);
}
struct Place {   // where a piece is made, in squares
    uint32_t words[4];
    int32_t height;
    uint32_t last;
    Place() { of(0x843900, this); }
};
void *piece_for(const Place &place, uint32_t way, const void *of_what) { return made_new(0x44, 0x80b940, &place, way, 0u, 0u, ~0u, of_what); }

// ---- 0x419bb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall square_halves(void *self, const uint32_t *corners, int32_t x, int32_t z, uint32_t to) {   // of four corners, each half with who its corners and edges are
    g_repeats_zzzzzs++;
    enum What : int32_t { EDGE_ACROSS = 1, EDGE_ALONG, EDGE_BETWEEN, EDGE_AFTER, EDGE_BELOW, CORNER };
    struct alignas(16) Point { uint32_t at[3], w; };
    const auto point = [corners](uint32_t which) { return Point{{corners[which * 4], corners[which * 4 + 1], corners[which * 4 + 2]}, 0x7f7fffff}; };
    const auto edge = [x, z](What what) { return (uint32_t)((z | what << 8) << 8 | x); };   // (who each is: what, then its square)
    const uint32_t first = edge(CORNER), above = (uint32_t)((z + 1) << 8 | x | CORNER << 16), beside = (uint32_t)(x + 1 | (z | CORNER << 8) << 8), last = (uint32_t)(x + 1 | (z + 1) << 8 | CORNER << 16);
    Point points[3] = {point(0), point(2), point(1)};
    uint32_t its[3] = {first, above, beside}, edges[4] = {0, edge(EDGE_ALONG), edge(EDGE_ACROSS), edge(EDGE_BETWEEN)};
    tell(0x419100, self, points, its, edges, to);
    points[0] = point(2), points[1] = point(3);
    its[0] = above, its[1] = last;
    edges[1] = edge(EDGE_BELOW), edges[2] = edge(EDGE_BETWEEN), edges[3] = edge(EDGE_AFTER);
    tell(0x419100, self, points, its, edges, to);
}

// ---- 0x8e9c80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall bursts_ended(uint8_t *self) {
    g_repeats_zzzzzs++;
    struct Group { uint8_t unknown[0x10]; void *first; uint8_t unknown14[8]; void *second, *third; };
    enum : uint32_t { SOUNDS = 0x158, SOUNDS_MANY = 0x168, GROUPS = 0x138, GROUPS_MANY = 0x148, SHARED = 0x178, BURSTS = 0x118, BURST_SIZE = 0x130, UNUSED = 0x11c };
    in(self, 0) = 0xf7cd1c, in(self, 4) = 0xf7cd10;
    for (int32_t i = 0; i < in<int32_t>(self, SOUNDS_MANY); i++) deleted(in<void **>(self, SOUNDS)[i]);
    for (int32_t i = 0; i < in<int32_t>(self, GROUPS_MANY); i++)
        if (Group *const its = in<Group **>(self, GROUPS)[i]) {
            freed(its->first);
            freed(its->second);
            freed(its->third);
            destroyed(its);
        }
    static const uint16_t FIRST[] = {0x12c, 0x154}, REST[] = {0x158, 0x15c, 0x160, 0x164, 0x138, 0x13c, 0x140, 0x144};
    each_freed(self, FIRST);
    if (void *const shared = in<void *>(self, SHARED)) {
        uint32_t &holders = in(shared, 4);
        if (holders == 1) ask(shared, 0, 1u);
        else holders--;
    }
    each_freed(self, REST);
    if (void *const all = in<void *>(self, BURSTS)) many_ended<0x10>(all, BURST_SIZE, 0x8e71c0);
    if (void *const unused = in<void *>(self, UNUSED)) freed(unused);
    of(0x8fb110, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0x664620 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall stall_watched(uint8_t *self, uint32_t) {   // the first of its people that is somebody, or where it is when there are none
    g_repeats_zzzzzs++;
    enum : uint32_t { WHAT = 0x1b4, OBJECT = 0xc, MANY = 0x13c, PLACE = 0x120 };
    void *const object = in<void *>(in<void *>(self, WHAT), OBJECT);
    if (!object) return;
    uint8_t *const stall = of<uint8_t *>(0x41b040, object);
    if (!stall) return;
    for (int32_t i = 0; i < in<int32_t>(stall, MANY); i++) {
        uint32_t reference[5];
        const auto with = tell<uint32_t *>(0x664810, stall, reference, i);
        void *const its = of<void *>(0x6647e0, in<void *>(in<void *>(with, 4), OBJECT));
        reference_ended(reference);
        if (!its) continue;
        void *const window = memory(0x2c8);
        if (!window) return;
        uint8_t *const view = (uint8_t *)made_new(0x220, 0x8b9eb0, 0u);
        tell(0x503f60, window, 0u, 0u, its, view ? view + 0xc : nullptr);
        return;
    }
    alignas(16) uint32_t place[4];
    memcpy(place, stall + PLACE, 12);
    tell(0xa62ef0, lights(), place);
}

// ---- 0xa851a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall park_window_ended(uint8_t *self) {
    g_repeats_zzzzzs++;
    enum : uint32_t { ONLY = 0x13cdecc, LISTED = 0x10f21ac };
    static const uint32_t TABLES[][2] = {{0, 0xf91088}, {4, 0xf91084}, {0xc, 0xf9106c}, {0x10, 0xf91064}, {0x14, 0xf91060}};
    static const uint16_t OWN[] = {0xfc, 0xa8, 0x16c, 0x1c0, 0x220, 0x214, 0x218, 0x21c, 0x28, 0x24, 0x2c};
    tables_set(self, TABLES);
    each_deleted(self, OWN);
    at(ONLY) = 0;
    each_value(at<Node *>(LISTED), [](uint8_t *its) { of(0x6a1e20, its); });
    of(0x63ab90, self + 0x1c4);
    of(0x63ab90, self + 0x170);
    of(0xa9d390, self + 0x100);
    of(0x63ab90, self + 0xac);
    of(0x63ab90, self + 0x58);
    reference_gone(self, 0x30);
    of(0x440ed0, self + 0x14);
    of(0x63d010, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0x6610f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall ride_page_begun(uint8_t *self, uint32_t is_known, uint8_t *ride, uint32_t about, uint32_t a, uint32_t b) {
    g_repeats_zzzzzs++;
    enum : uint32_t { WITH = 0xa8, PLACED = 0x80, HEARS = 0xc8, RIDE = 0xe0, LIST = 0xe4, IS = 0xe8, VIEW = 0xec, SHOWN = 0x40, KNOWN = 0x12f80f0 };
    in(self, 0) = 0xf2694c;
    tell(0x663680, self + 4, about, ask(ride, WITH, 0u), a, 0u);
    tell(0x7fade0, self + HEARS, ride + 4, self);
    static const uint32_t TABLES[][2] = {{4, 0xf4e354}, {0, 0xf4e348}, {0x10, 0xf4e338}, {0x14, 0xf4e330}, {0x18, 0xf4e328}, {HEARS, 0xf4e320}};
    tables_set(self, TABLES);
    in<uint8_t *>(self, RIDE) = ride;
    uint8_t *const list = about ? (uint8_t *)made_new(0x130, 0x84cae0, 0u, 0u, 0u) : nullptr;
    in<uint8_t *>(self, LIST) = list;
    self[IS] = (uint8_t)b;
    in<void *>(self, VIEW) = about ? made_new(0x290, 0x4ddd80, 0u, 0u, b, ride, in(self, LIST), self) : nullptr;
    if (!is_known) at<uint8_t *>(KNOWN)[4] = 1;
    if (uint8_t *const its = in<uint8_t *>(self, LIST)) ask(its + SHOWN, PLACED, about, 0u, 0u, 0u, 0u, 0u, 1u);
    if (in(self, VIEW) && in(self, LIST)) tell(0x4dd9d0, in<void *>(self, VIEW), in(self, LIST));
    return self;
}

// ---- 0x939ba0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall train_followed(uint8_t *self, uint8_t *maker, uint8_t *train) {
    g_repeats_zzzzzs++;
    enum : uint32_t { MAKER = 0x133a248, KIND = 0x133a24c, REFERENCE = 0x38, CARS = 0x12f5608, FOLLOWERS = 0x133a25c };
    static const uint16_t EMPTY[] = {8, 0xc, 0x10, 0x14, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34}, FAR_OFF[] = {0x5c, 0x7c, 0x8c, 0x9c};
    in(self, 0) = 0xf7deb0, in(self, 4) = 0xf7deac;
    for (const uint32_t one : EMPTY) in(self, one) = 0;
    uint32_t *const reference = &in(self, REFERENCE);
    void *const handle = in<void *>(train, 4);
    reference[0] = 0xf26ae0, reference[4] = (uint32_t)(uintptr_t)reference, reference[1] = (uint32_t)(uintptr_t)handle;
    in(handle, 8)++;
    Node *const link = (Node *)(reference + 2), *const head = in<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    for (const uint32_t one : FAR_OFF) in<float>(self, one) = FLT_MAX;
    ::made_known(maker, MAKER, KIND, 0);
    uint8_t *const cars = part_of(self + REFERENCE + 4, CARS);
    void *const its = of<void *>(0x5d4870, of<void *>(0x5bffe0, cars));
    if (!at(FOLLOWERS)) made_new(0x38, 0x93c390, 0u);
    tell(0x93c190, at<void *>(FOLLOWERS), its);
    return self;
}

// ---- 0x8475e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall supports_put(void *self, void *list, uint8_t *map) {   // a piece for each place below that a thing stands on
    g_repeats_zzzzzs++;
    enum : uint32_t { SHAPE = 0x94, WAY = 0x24, LEVEL = 0xc };
    struct Stands { uint32_t x, z; int32_t height; uint32_t flags; };
    struct Shape { uint8_t unknown[0x18]; uint32_t flags; uint8_t unknown1c[0xc8]; int32_t version; uint8_t unknowne8[0xc]; int32_t many; const Stands *all; };
    static_assert(offsetof(Shape, version) == 0xe4 && offsetof(Shape, many) == 0xf4);
    enum : uint32_t { HAS_THEM = 0x400000, IS_HELD = 0x600, WAYS = 0xf };
    const auto shape = [self] { return ask<const Shape *>(self, SHAPE); };
    const auto many = [](const Shape *its) { return its->flags & HAS_THEM && its->version >= 2 ? its->many : 0; };
    if (!shape() || many(shape()) <= 0) return;
    for (int32_t i = 0; i < many(shape()); i++) {
        const Stands *const its = &shape()->all[i];
        if (!(its->flags & IS_HELD)) continue;
        Place place;
        uint32_t x, z;
        tell(0x828560, map, its->x, its->z, &x, &z);
        const uint32_t level = in(map, LEVEL), top = in(in<void *>(map, 0), LEVEL) + level;
        tell(0x843980, &place, x, z, x, z, level, top);
        place.height += its->height;
        const uint32_t flags = its->flags, way = of(0x59a2d0, ask<void *>(self, WAY));
        tell(0x80b670, list, piece_for(place, of(0x8438e0, (void *)(flags & WAYS), (void *)way), its));
    }
}

// ---- 0x797bb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall person_gone(uint8_t *self) {   // whoever it is with is told
    g_repeats_zzzzzs++;
    enum : uint32_t { MANY = 0x1306afc, WITH = 0x1c0, OBJECT = 0xc, WAY = 0x190, SEAT = 0x1bc, OWN = 0x51c, LINK = 0x510 };
    enum : uint32_t { RIDES = 0xd, SHOPS, WAITS, SITS };
    static const uint32_t TABLES[][2] = {{0, 0xf6f878}, {4, 0xf6f874}, {0x40, 0xf6f858}, {0x48, 0xf6f838}, {0x400, 0xf6f824}, {0x404, 0xf6f820}};
    tables_set(self, TABLES);
    if (!--at(MANY)) {   // (the last of all)
        of(0x754790, (void *)0x1306b1c);
        of(0x754790, (void *)0x1306b64);
        of(0x754790, (void *)0x1306b4c);
    }
    if (void *const with = in<void *>(in<void *>(self, WITH), OBJECT)) {
        const auto forgets = [with](uint32_t finder, uint32_t place) {
            if (void *const its = of<void *>(finder, with)) in(its, place) = 0;
        };
        switch (in(self, WAY)) {
        case RIDES: reference(self, SEAT).let_go(); break;
        case SHOPS: forgets(0x73b8c0, 0xa8); break;
        case WAITS: forgets(0x758110, 0x5c); break;
        case SITS: forgets(0x797110, 0x64); break;
        }
    }
    deleted(in<void *>(self, OWN));
    in(self, OWN) = 0;
    unlink((Node *)(self + LINK));
    of(0x7eb450, self);
}

// ---- 0xc51950 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall file_entry_ended(uint8_t *self) {   // what is being read for it is stopped first
    g_repeats_zzzzzs++;
    enum : uint32_t { IS_OPEN = 4, FLAGS = 0x10, OWNER = 0x28, NAME = 0x38, QUEUE = 0xcc, ROOM = 0xac, SLOT = 0xb8, IS_GONE = 0xbc, READS = 0xe8, OF_WHAT = 0xec };
    enum : uint32_t { WAITING = 0x13e6c3c, TIME = 0x13e6c98, TIMES = 0x13e6bb8, LOWEST = 0x13e6ca0, OPEN_MANY = 0x13e6ca4, LAST = 0x10f32bc, NONE = 0xff };
    enum : uint32_t { LOCK = 8, UNLOCK = 4, IS_DONE = 1 << 13, IS_COUNTED = 1 << 17, IS_STOPPED = 0x40 };
    in(self, 0) = 0xfb73d8;
    if (in(self, IS_OPEN)) {
        uint8_t *&reads = in<uint8_t *>(self, READS);
        if (uint8_t *const its = reads) {
            if (!(in(its, FLAGS) & IS_DONE)) {
                ask(in<void *>(its, OWNER), LOCK);
                if (!(in(its, FLAGS) & IS_COUNTED)) {
                    at(WAITING)++;
                    in(its, FLAGS) |= IS_COUNTED;
                }
                ask(in<void *>(its, OWNER), UNLOCK);
            }
            in(reads, FLAGS) |= IS_STOPPED;
            unlink((Node *)(reads + 0x2c));
            if (reads) ask(reads, 4, 1u);
            reads = nullptr;
        }
        if (void *const what = in<void *>(self, OF_WHAT)) {
            in(what, 0x34)--;
            in(self, OF_WHAT) = 0;
        }
        at(WAITING)--;
        of(0xc516d0, self + QUEUE);
        const uint32_t slot = self[SLOT];
        at(LAST) = NONE;
        ((uint32_t *)(uintptr_t)TIMES)[slot] = at(TIME);
        if (at<int32_t>(LOWEST) > (int32_t)slot) at(LOWEST) = slot;
        at(OPEN_MANY)--;
        self[SLOT] = NONE;
        if (!(in(self, FLAGS) & IS_STOPPED)) __builtin_debugtrap();
        freed(in<void *>(self, ROOM));
        if (uint8_t *const gone = in<uint8_t *>(self, IS_GONE)) *gone = 1;
    }
    let_go(in<Block>(self, NAME));
    deleted(in<void *>(self, OWNER));
}

// ---- 0x5c1ee0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall gate_put(uint8_t *self, uint8_t is_turned, void *list) {   // the piece that goes where a ride's gate is
    g_repeats_zzzzzs++;
    enum : uint32_t { SHOWN = 0x40, SHAPE = 0x94, PLACE = 0x1c, RIDE = 0x94, WAY = 0xac, IS_SECOND = 0x190 };
    static const uint8_t PIECES[] = {1, 9, 8, 0xc, 4, 6, 2, 3};
    void *const shown = self + SHOWN;
    if (of<uint8_t>(0xbc9280, ask<void *>(shown, SHAPE))) return;
    Place place;
    ask(shown, PLACE, &place);
    alignas(16) uint32_t turn[0x10];
    of(0xbc51e0, turn);
    const uint8_t is_second = self[IS_SECOND];
    void *const ride = other<ATTRACTION>(self, RIDE);
    const uint32_t way = of(0x59a2d0, in<void *>(ride, WAY));
    tell(0xbc9430, ask<void *>(shown, SHAPE), way, (uint32_t)(uint8_t)(is_second ^ is_turned), (uint32_t)is_second, turn, 0u);
    const uint32_t which = of(0xbc53b0, turn);
    tell(0x80b670, list, piece_for(place, which < sizeof PIECES ? PIECES[which] : 0, nullptr));
}

// ---- 0x4b6d10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall graph_list_about(uint8_t *self, uint8_t *ride) {   // the first of its graphs that there is
    g_repeats_zzzzzs++;
    enum : uint32_t { ABOUT = 0x44, BEFORE = 0x230, LIST = 0xc, BEGUN = 0x14, IS_EMPTY = 0x20, PLACE = 0x80, NOW = 0x48, NONE = 0x200, HEARS = 0x40, WHICH = 0x60, MANY = 0x64, ALL = 0x68 };
    struct Graph { uint32_t what; int32_t which; uint32_t unknown[3]; };
    if (!ride) return;
    kept_anew(self + ABOUT, 0xf2cd3c, ride, 0x4b52d0);
    of(0x4b6b90, self);
    uint8_t *const keeper = lights();
    in(self, BEFORE) = in(keeper, NOW) ? in(keeper, NOW) : (uint32_t)(uintptr_t)(keeper + NONE);
    in(self, BEFORE + 4) = 0;
    ask(self + LIST, BEGUN);
    in(lights(), NOW) = (uint32_t)(uintptr_t)(self + PLACE);
    const Graph *const all = in<const Graph *>(self, ALL);
    in(self, BEFORE + 8) = 0;
    int32_t &which = in<int32_t>(self, WHICH);
    which = 0;
    in(self, 0x70) = 0;
    const auto is_there = [](const Graph &one) { return one.what && one.which != -1; };
    while (!is_there(all[which]) && which < in<int32_t>(self, MANY)) which++;
    if (which >= in<int32_t>(self, MANY)) ask(self + LIST, IS_EMPTY);
    uint32_t event[6];
    of(0xcdb780, event);
    tell(0xcdb7b0, event, 0u, 0u);
    ask(self + 4, 0, event);
    ask(lights() + HEARS, 0, event);
}

// ---- 0xbec1a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall corners_buffer(uint32_t many, uint32_t each, uint32_t kind, uint32_t how) {   // room for corners of a kind, of the class for how they are used
    g_repeats_zzzzzs++;
    enum : uint32_t { KINDS = 0x13d0db0, CARD = 0x13d0db8, ONLY_PLAIN = 0x13d3178, OF_KIND = 0x10, ON_CARD = 0x460, IS_READ = 1, IS_CHANGED = 2, IS_OWN = 0x80 };
    struct Kind { uint32_t unknown, size; uint16_t unknown8, is_known; };
    const Kind *const its = in<const Kind *const *>(at<void *>(KINDS), OF_KIND)[kind];
    const uint32_t card = in(at<void *>(CARD), ON_CARD);
    if (!its->is_known) return nullptr;
    const auto made = [&](uint32_t rooms, uint32_t size, uint32_t maker) {
        void *const room = of<void *>(rooms, (void *)size);
        return room ? tell<void *>(maker, room, card, kind, each, many, its->size, how) : nullptr;
    };
    if (how & IS_OWN) {
        void *const room = memory(0x30);
        return room ? tell<void *>(0xbebee0, room, card, kind, each, many, its->size, how | IS_READ) : nullptr;
    }
    if (how & IS_CHANGED && how & IS_READ) return made(0xbea8a0, 0x30, 0xbeb9a0);
    if (!(how & IS_CHANGED) && !at<uint8_t>(ONLY_PLAIN)) return made(0xbea840, 0x3c, 0xbeb6e0);
    return made(0xbea900, 0x3c, 0xbebbd0);
}

// ---- 0x6eb620 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall hint_said(uint8_t *self, uint32_t which) {
    g_repeats_zzzzzs++;
    enum : uint32_t { SHOWS = 0xe4 };
    static const uint32_t WORDS[] = {0x12ff0e4, 0x12fbe40, 0x12fd570};
    if (which >= 3) return;
    const Text its(wide_or_none(at<const uint16_t *>(WORDS[which])));
    tell(0x41bea0, in<void *>(self, SHOWS), &its.block);
}

// ---- 0x744550 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall family_named(const Block *name, uint8_t is_owned) {   // the one that has a name, in the player's words or its own; made when there is none
    g_repeats_zzzzzs++;
    enum : uint32_t { KEEPER = 0x13064a4, NAME = 0x40, OWNER = 0x44, OWNERS = 0x10ef7ac, SIZE = 0x70 };
    const auto is_named = [name](const Block &its) { return tell(0xbce970, (void *)&its, name) == 0; };
    for (Node *node = in<Node *>(at<void *>(KEEPER), 4); node && node->next; node = node->next) {
        uint8_t *const its = (uint8_t *)node->value;
        if (is_named(in<Block>(its, NAME))) return its;
        Text said;
        tell(0x742780, node->value, &said.block);
        if (is_named(said.block)) return (uint8_t *)node->value;
    }
    uint8_t *const its = (uint8_t *)made_new(SIZE, 0x742380, 0u, 0u, 0u);
    text_shared(in<Block>(its, NAME), *name);
    in(its, OWNER) = is_owned ? at(OWNERS) : 0;
    return ready(its);
}

// ---- 0xba3d70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall fire_places_ended(uint8_t *self) {   // those that burn are put out first
    g_repeats_zzzzzs++;
    struct Square { int32_t which; uint32_t unknown[5]; };
    enum : uint32_t { WIDE = 0x64, HIGH = 0x68, SQUARES = 0x6c, PLACES = 0x74, PLACES_MANY = 0x78, PLACE_SIZE = 0xb8, ONLY = 0x13d0258, REFERENCE = 0xb0 };
    static const uint32_t TABLES[][2] = {{0, 0xf9d054}, {4, 0xf9d050}, {0x40, 0xf9d048}, {0x4c, 0xf9d03c}, {0x54, 0xf9d038}};
    tables_set(self, TABLES);
    for (int32_t x = 0; x < in<int32_t>(self, WIDE); x++)
        for (int32_t z = 0; z < in<int32_t>(self, HIGH); z++) {
            Square &square = in<Square *>(self, SQUARES)[in<int32_t>(self, WIDE) * z + x];
            if (square.which < 0 || square.which >= in<int32_t>(self, PLACES_MANY) || !in<uint8_t *>(self, PLACES)[square.which * PLACE_SIZE]) continue;
            tell(0xb9be60, self, &square);
            square.which = -1;
        }
    at(ONLY) = 0;
    reference_ended(&in(self, REFERENCE));
    const auto list_ended = [self](uint32_t offset, uint32_t size, uint32_t ender) {
        if (void *const all = in<void *>(self, offset)) {
            many_ended(all, size, ender);
            in(self, offset) = 0;
        }
    };
    list_ended(PLACES, PLACE_SIZE, 0xb9bc00);
    list_ended(SQUARES, sizeof(Square), 0xb99660);
    of(0x440ed0, self + 0x54);
    of(0x8fb110, self + 0x4c);
    of(0xcd2b50, self + 0x40);
    of(0x800940, self);
}

// ---- 0x42e990 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall shown_put(uint32_t x, uint32_t z, uint8_t which, uint8_t *design, const uint32_t *colours, const uint32_t *height, const uint32_t *turn) {   // one more thing shown, its number
    g_repeats_zzzzzs++;
    enum : uint32_t { SHAPES = 0xcc, FIRST_ROOM = 200 };
    struct Shapes { uint8_t unknown[0x48]; uint32_t many; uint32_t unknown4c, is_there; const uint32_t *all; };
    struct Entry { uint8_t is_used, unknown[3]; uint32_t x, z; uint8_t *shown; };
    struct Pool { Entry *all; int32_t *unused; int32_t used, room; } &pool = at<Pool>(0x1103c0c);
    alignas(16) uint32_t place[0x10];
    tell(0x85db30, place, x, z, 0u, (uint32_t)which, 0u);
    if (height) place[0xd] = *height;
    if (turn) place[9] = *turn;
    void *model = memory(0x190);
    if (model) {
        const uint32_t plain[3] = {0, 1, 2};
        const uint32_t *const its = colours ? colours : plain;
        const Shapes &shapes = *in<const Shapes *>(design, SHAPES);
        model = tell<void *>(0x86d5e0, model, *shapes.all, shapes.many, place, (uint32_t)which, its, its, 0u, 0u, 0u, 0u, 0u);
    }
    if (pool.used >= pool.room) tell(0x42e780, &pool, pool.room > 0 ? pool.room * 2 : (int32_t)FIRST_ROOM);
    const int32_t number = pool.unused[pool.room - pool.used - 1];
    pool.all[number].is_used = 1;
    pool.used++;
    Entry &entry = pool.all[number];
    entry.x = x, entry.z = z;
    uint8_t *const shown = (uint8_t *)made_new(0x48, 0x86df00, model, 0u, 1u);
    entry.shown = shown;
    shown[0x40] = 1;
    in<int32_t>(entry.shown, 0x38) = number;
    in(entry.shown, 0x34) = 0x42e6c0;
    return number;
}

// ---- 0x54ed80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall set_on_fire(uint8_t *self, uint32_t by, uint32_t from) {
    g_repeats_zzzzzs++;
    enum : uint32_t { FLAGS = 0x40, BY = 0x44, FLAMES = 0x70, FROM = 0x74, BURNS = 1, IS_BLACK = 4, FIRST = 0x130172c, SECOND = 0x12fdda4 };
    if (in(self, FLAGS) & BURNS) return;
    in(self, FLAGS) |= BURNS;
    if (!(in(self, FLAGS) & IS_BLACK)) of(0x54eb40, self);
    in(self, FROM) = from;
    uint8_t *&flames = in<uint8_t *>(self, FLAMES);
    if (!flames) {
        const uint32_t design = called<int32_t>(0xddedd7) % 2 == 1 ? at(SECOND) : at(FIRST);
        flames = (uint8_t *)made_new(0x64, 0x47cee0, 0u, 0u, design, 0u);
        {
            const Text name(wide_text("Burn"));
            text_shared(in<Block>(flames, 0x44), name.block);
        }
        const auto look = [&flames] { return in<uint8_t *>(flames, 0xc); };
        in<float>(look(), 0x80) = 10;
        in<float>(look(), 0x84) = 150;
        look()[0x54] = 1;
        uint8_t *const its = flames;
        its[0x10] = 1;
        if (!in(its, 0x18)) its[0x12] = 1;
        else if (!its[0x11]) {
            uint8_t *const what = in<uint8_t *>(its, 0xc);
            tell(0xce4770, what, what + 0x50);
            its[0x11] = 1;
            in(its, 0x30) = 0;
        }
    }
    in(self, BY) = by;
    of(0x548bf0, self);
}

// ---- 0xb84e00 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Search {   // for somewhere near that a thing would go to
    uint32_t table, wide, high;
    uint8_t z, x, unknowne[2];
    uint32_t about, unknown14, person[3];
    uint8_t *found;
    uint8_t is_done, unknown29[3];
    int32_t which;
    uint8_t how, unknown31[3];
    void *land;
};
static_assert(sizeof(Search) == 0x38);
Search *__thiscall search_begun(Search *self, uint8_t *thing, uint8_t how) {
    g_repeats_zzzzzs++;
    enum : uint32_t { ABOUT = 0x180, SQUARES = 0x54, WIDEST = 0x200 };
    self->wide = self->high = WIDEST;
    self->table = 0xf9c0c8;
    self->about = in(thing, ABOUT);
    self->unknown14 = 0;
    of(0x7e50e0, self->person);
    self->found = nullptr;
    self->is_done = 0;
    self->which = -1;
    self->how = how;
    self->land = in<void *>(ground_ready(), SQUARES);
    alignas(16) float place[4];
    place[3] = FLT_MAX;
    tell(0xb88480, thing, place);
    const float z = place[2];
    tell(0x8bcc90, in<void *>(ground_ready(), SQUARES), place[0], z, &self->x, &self->z);
    return self;
}

// ---- 0xb851b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall found_near(uint8_t *self) {   // what is found near by, or else word is sent that nothing is
    g_repeats_zzzzzs++;
    enum : uint32_t { SEARCHER = 0x1306cd0, ADVISER = 0x1306c68, SAID = 0xe0, NOTHING_AT_ALL = 0xe5, NOTHING_FREE = 0xe6 };
    Search search;
    tell(0xb84e00, &search, self, 0u);
    if (!at(SEARCHER)) made_new(0xe4, 0x7b6180, 0u);
    tell(0x7b5010, at<void *>(SEARCHER), &search);
    if (search.found) {
        tell(0x741940, search.found, self);
        uint8_t *const found = search.found;
        of(0x7e5100, search.person);
        return found;
    }
    if (!at(ADVISER)) made_new(0x58, 0x7a70a0, 0u, 0u, 0u);
    if (void *const says = of<void *>(0x7a66b0, at<void *>(ADVISER))) {
        struct What { uint32_t which; void *self; } what = {search.which == 1 ? (uint32_t)NOTHING_AT_ALL : (uint32_t)NOTHING_FREE, self};
        enum : uint32_t { REFERENCE = 0x14 };
        call_in_place(in(in<void *>(says, 0), SAID), says, 4 + 2 * REFERENCE, [](uint8_t *area, void *context) {   // (what it is about, and nothing)
            const What &its = *(const What *)context;
            of(0x42e030, area + 4 + REFERENCE);
            tell(0x40f6e0, area + 4, its.self);
            *(uint32_t *)area = its.which;
        }, &what);
    }
    of(0xb85140, &search);
    return nullptr;
}

// ---- 0x401310 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __stdcall is_no_file_name(Block name) {   // has a letter that a file's name may not have; the text is let go
    g_repeats_zzzzzs++;
    static const uint16_t NEVER[] = {'\\', '/', ':', '*', '?', '"', '<', '>', '|', 0};
    Text its(name);
    for (uint32_t i = 0; i < its.block->length; i++) {
        const uint16_t letter = own_letter(its.block, i);
        if (letter < 0x20 || letter > 0xfe) return true;
        for (const uint16_t one : NEVER)
            if (letter == one) return true;
    }
    return false;
}

// ---- 0x499c30 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall textures_begun(uint8_t *self, uint8_t *maker) {   // a page for each size from 64 to 512
    g_repeats_zzzzzs++;
    enum : uint32_t { MAKER = 0x12f46ac, NAMED = 0x10ec9e4, DRAWN = 4, NAMES = 0x1c, OTHERS = 0x38, PAGES = 0x6c, SMALLEST = 6, LARGEST = 9 };
    struct Page { uint32_t power, size; int32_t across; uint32_t unknown[7]; };
    static_assert(sizeof(Page) == 0x28);
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + DRAWN, at(NAMED));
    of(0x4535c0, self + 0xc);
    of(0xbd1550, self + NAMES);
    static const uint32_t TABLES[][2] = {{0xc, 0xf2eaf0}, {0, 0xf2eae8}, {DRAWN, 0xf2eae0}, {NAMES, 0xf2eabc}, {OTHERS, 0xf2eac4}};
    of(0xbd1550, self + OTHERS);
    tables_set(self, TABLES);
    self[0x7c] = 0;
    in(self, 0x80) = in(self, 0x84) = 0;
    ::made_known(maker, MAKER, 0x1400128, DRAWN);
    tell(0xbd14e0, self + NAMES, 0x13037d8u);
    tell(0xbd14e0, self + OTHERS, 0x1302bd0u);
    memset(self + 0x54, 0, 6 * 4);
    for (uint32_t power = SMALLEST; power <= LARGEST; power++) {
        Page *const page = (Page *)memory(sizeof(Page));
        if (page) {
            *page = {power, 1u << power, 0, {}};
            uint32_t a, b, c, d;
            int32_t each;
            tell(0x498630, self, &a, &b, &c, &d, &each);
            page->across = (int32_t)page->size / each;
        }
        in<Page *>(self, PAGES + (power - SMALLEST) * 4) = page;
    }
    return self;
}

// ---- 0x9a48a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall track_dropped(uint8_t *self, uint8_t *dropped, uint8_t is_copy) {   // a sound's row put in again at the end
    g_repeats_zzzzzs++;
    enum : uint32_t { TRACKS = 0xf4, ROW_AT = 0x194, CHANGED = 0x118 };
    in(self, 0xfc) = in(self, 0x100) = 0;
    self[CHANGED] = 1;
    const auto tracks = [self] { return in<void *>(self, TRACKS); };
    uint8_t *const its = is_copy ? tell<uint8_t *>(0x989090, tracks(), in(in<void *>(dropped, 4), ROW_AT)) : nullptr;
    if (!its) {
        tell(0x9a3f10, self, dropped);
        return;
    }
    const uint32_t kind = of(0x9888f0, its), sound = in(its, 0x14);
    Text name;
    tell(0x99cc10, its, &name.block);
    const uint32_t begins = in(its, 0x30), loud = in(its, 0x3c), length = of(0x98b850, its);
    of(0x9911e0, tracks());
    const uint32_t last = of(0x989080, tracks()) - 1;
    uint8_t *const more = tell<uint8_t *>(0x989090, tracks(), last);
    tell(0x98b9f0, more, kind, sound);
    tell(0x98b4c0, more, name.shared(), length);
    tell(0x9888e0, more, loud);
    tell(0x991680, tracks(), last, begins);
    tell(0x9a43b0, self, last);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x419bb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x57, 0x89, 0x4c};
REWRITE("RepeatsZZZZZS::SquareHalves", 0x419bb0, first_0x419bb0, (&square_halves), &g_repeats_zzzzzs);
static const uint8_t first_0x8e9c80[] = {0x6a, 0xff, 0x68, 0x59, 0x88, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::BurstsEnded", 0x8e9c80, first_0x8e9c80, (&bursts_ended), &g_repeats_zzzzzs);
static const uint8_t first_0x664620[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x2e, 0x6b, 0xe3, 0x00, 0x64};
REWRITE("RepeatsZZZZZS::StallWatched", 0x664620, first_0x664620, (&stall_watched), &g_repeats_zzzzzs);
static const uint8_t first_0xa851a0[] = {0x6a, 0xff, 0x68, 0x54, 0x48, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::ParkWindowEnded", 0xa851a0, first_0xa851a0, (&park_window_ended), &g_repeats_zzzzzs);
static const uint8_t first_0x6610f0[] = {0x6a, 0xff, 0x68, 0xc7, 0x63, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::RidePageBegun", 0x6610f0, first_0x6610f0, (&ride_page_begun), &g_repeats_zzzzzs);
static const uint8_t first_0x939ba0[] = {0x6a, 0xff, 0x68, 0x82, 0xa9, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::TrainFollowed", 0x939ba0, first_0x939ba0, (&train_followed), &g_repeats_zzzzzs);
static const uint8_t first_0x8475e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x4b, 0x0f, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::SupportsPut", 0x8475e0, first_0x8475e0, (&supports_put), &g_repeats_zzzzzs);
static const uint8_t first_0x797bb0[] = {0x6a, 0xff, 0x68, 0x08, 0x4e, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::PersonGone", 0x797bb0, first_0x797bb0, (&person_gone), &g_repeats_zzzzzs);
static const uint8_t first_0xc51950[] = {0x6a, 0xff, 0x68, 0x86, 0x1f, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::FileEntryEnded", 0xc51950, first_0xc51950, (&file_entry_ended), &g_repeats_zzzzzs);
static const uint8_t first_0x5c1ee0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x4b, 0x4c, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZS::GatePut", 0x5c1ee0, first_0x5c1ee0, (&gate_put), &g_repeats_zzzzzs);
static const uint8_t first_0x4b6d10[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe8, 0x1d, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::GraphListAbout", 0x4b6d10, first_0x4b6d10, (&graph_list_about), &g_repeats_zzzzzs);
static const uint8_t first_0xbec1a0[] = {0x6a, 0xff, 0x68, 0xe0, 0xe5, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::CornersBuffer", 0xbec1a0, first_0xbec1a0, (&corners_buffer), &g_repeats_zzzzzs);
static const uint8_t first_0x6eb620[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x99, 0x68, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::HintSaid", 0x6eb620, first_0x6eb620, (&hint_said), &g_repeats_zzzzzs);
static const uint8_t first_0x744550[] = {0x6a, 0xff, 0x68, 0xe4, 0xe3, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::FamilyNamed", 0x744550, first_0x744550, (&family_named), &g_repeats_zzzzzs);
static const uint8_t first_0xba3d70[] = {0x6a, 0xff, 0x68, 0xe1, 0xac, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::FirePlacesEnded", 0xba3d70, first_0xba3d70, (&fire_places_ended), &g_repeats_zzzzzs);
static const uint8_t first_0x42e990[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x66, 0x7f, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZS::ShownPut", 0x42e990, first_0x42e990, (&shown_put), &g_repeats_zzzzzs);
static const uint8_t first_0x54ed80[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x7e, 0xd7, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::SetOnFire", 0x54ed80, first_0x54ed80, (&set_on_fire), &g_repeats_zzzzzs);
static const uint8_t first_0xb84e00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf9, 0x8a, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZS::SearchBegun", 0xb84e00, first_0xb84e00, (&search_begun), &g_repeats_zzzzzs);
static const uint8_t first_0xb851b0[] = {0x6a, 0xff, 0x68, 0x66, 0x8b, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::FoundNear", 0xb851b0, first_0xb851b0, (&found_near), &g_repeats_zzzzzs);
static const uint8_t first_0x401310[] = {0x6a, 0xff, 0x68, 0x93, 0x46, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::IsNoFileName", 0x401310, first_0x401310, (&is_no_file_name), &g_repeats_zzzzzs);
static const uint8_t first_0x499c30[] = {0x6a, 0xff, 0x68, 0x2a, 0xf8, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::TexturesBegun", 0x499c30, first_0x499c30, (&textures_begun), &g_repeats_zzzzzs);
static const uint8_t first_0x9a48a0[] = {0x6a, 0xff, 0x68, 0x58, 0x06, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZS::TrackDropped", 0x9a48a0, first_0x9a48a0, (&track_dropped), &g_repeats_zzzzzs);
