// Pairs of functions that do the same for two kinds of things, the second lot found by likeness (tested by tools/equiv/tests/repeats_zzzzzzzzzh.inc).
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzh;

// ---- 0xc0eab0 ----
// An effect's object copied, with what was said of it by name.
struct Chain { Chain *next, *before; void *its; };
struct Said {
    uint32_t table;
    Chain link;
    char *name;
    uint16_t *value;   // (counted)
    uint8_t is_shown;
};
static_assert(__builtin_offsetof(Said, name) == 0x10 && sizeof(Said) == 0x1c);
struct Effected {
    uint32_t table, unknown;
    uint32_t place[4];
    uint32_t unknown18[2];
    void *itself;
    uint32_t *shared;   // (counted)
    Chain first, last;
    uint32_t kind;
};
static_assert(__builtin_offsetof(Effected, place) == 8 && __builtin_offsetof(Effected, first) == 0x28 && __builtin_offsetof(Effected, kind) == 0x40);
void *from_pool(uint32_t size) { return tell<void *>(0xca1eb0, at<uint8_t *>(0x13e3318) + 4, 4u, size); }
Said *said_again(const Said &from) {
    Said *const its = (Said *)from_pool(sizeof(Said));
    if (!its) return nullptr;
    its->table = 0xfaf9c0;
    its->link.its = its;
    uint32_t size = 0;
    while (from.name[size++]) {}
    char *const name = (char *)from_pool(size);
    for (uint32_t i = 0; i < size; i++) name[i] = from.name[i];
    its->name = name;
    its->is_shown = from.is_shown;
    its->link.next = its->link.before = nullptr;
    its->value = from.value;
    if (its->value) ++*its->value;
    return its;
}
void effect_copied(Effected &self, const Effected &from, const void *other) {
    self.table = 0xfafb14;
    self.itself = &self;
    self.shared = from.shared;
    self.first = {&self.last, nullptr, nullptr};
    self.last = {nullptr, &self.first, nullptr};
    self.kind = from.kind;
    if (self.shared) ++*self.shared;
    for (const Chain *one = from.first.next; one && one->next; one = one->next) {
        Chain *const link = &said_again(*(const Said *)one->its)->link, *const before = self.last.before;
        link->next = before->next;
        before->next->before = link;
        link->before = before;
        before->next = link;
    }
    tell(0xc0d640, &self, from.place, other);
    self.unknown18[0] = self.unknown18[1] = 0;
}
Effected *__fastcall effect_made_like(Effected *self, uint32_t, const Effected *from, const void *other) {
    g_repeats_zzzzzzzzzh++;
    tell(0xc0d530, self, in((void *)from, 4));
    effect_copied(*self, *from, other);
    return self;
}
Effected *__fastcall effect_made_of(Effected *self, uint32_t, const Effected *from) {
    g_repeats_zzzzzzzzzh++;
    tell(0xc102d0, self, from);
    effect_copied(*self, *from, self->place);
    return self;
}

// ---- 0xc6fc70 ----
// An object made from its parts: how many there are is asked first, then which.
template <uint32_t SIZE, uint32_t MAKER, bool IS_COUNTED_AGAIN> void *__fastcall made_of_parts(uint8_t *self, uint32_t, uint32_t a, uint32_t b) {
    g_repeats_zzzzzzzzzh++;
    enum : uint32_t { PARTS = 0xbd70b0, ITS_OWNER = 0x210 };
    int32_t many = tell<int32_t>(PARTS, self, a, b, 0u);
    uint32_t *const parts = (uint32_t *)room_for_many(many * sizeof(uint32_t));
    if (parts)
        for (int32_t i = 0; i < many; i++) parts[i] = 0;
    const int32_t given = tell<int32_t>(PARTS, self, a, b, parts);
    if (IS_COUNTED_AGAIN) many = given;
    void *const made = made_new(SIZE, MAKER, self - ITS_OWNER, a, b, parts, many);
    freed(parts);
    return made;
}

// ---- 0xbe9630 ----
// Pieces of a buffer moved together, so that what is free lies behind them.
struct Stretch {
    int32_t first;
    uint32_t unknown;
    int32_t size, from, length;   // (the size of each thing in it: none when it is free)
    uint32_t unknown14;
    Stretch *next;
};
static_assert(__builtin_offsetof(Stretch, next) == 0x18);
struct Buffer {
    uint32_t unknown;
    void *its;
    uint32_t unknown8;
    uint16_t locks, unlocks_due;
    uint32_t unknown10[4];
    Stretch *all;
};
static_assert(__builtin_offsetof(Buffer, all) == 0x20);
template <class... A> uint32_t device_told(void *object, uint32_t slot, A... a) { return ((uint32_t(__stdcall *)(void *, A...))in(*(void **)object, slot))(object, a...); }
enum Direct : uint32_t { LOCK = 0x2c, UNLOCK = 0x30, MAKES_VERTICES = 0x68, MAKES_INDICES = 0x6c, NO_MEMORY_LEFT = 0x88760827 };
template <uint32_t WAS_LOCKED, uint32_t LENGTHENED, bool IS_FAULT_KEPT> void __fastcall drawn_together(Buffer *self) {
    g_repeats_zzzzzzzzzh++;
    enum : uint32_t { HAS_LOCKED = 0x13d3220, HAS_FAILED = 0x13d321c };
    for (Stretch *free = self->all; free && free->next; free = free->next) {
        Stretch &used = *free->next;
        if (free->size || !used.size) continue;
        const int32_t size = used.size, count = used.length / size;
        free->size = size;
        free->first = (free->from + size - 1) / size;
        uint8_t *bytes;
        const uint32_t result = device_told(self->its, LOCK, free->from, used.length + used.from - free->from, &bytes, 0u);
        if (at<uint8_t>(WAS_LOCKED)) at(HAS_LOCKED) = 1;
        if (!result) self->locks++, self->unlocks_due++;
        else {
            if (IS_FAULT_KEPT && result == NO_MEMORY_LEFT) at(HAS_FAILED) = 1;
            bytes = nullptr;
        }
        ((void *(__cdecl *)(void *, const void *, uint32_t))0xddf260)(bytes + (free->first * size - free->from), bytes + (used.first * size - free->from), count * size);
        if (self->locks && !--self->locks)
            while (self->unlocks_due) {
                device_told(self->its, UNLOCK);
                self->unlocks_due--;
            }
        const int32_t end = used.length + used.from;
        free->length = (free->first + count) * size - free->from;
        const int32_t middle = free->length + free->from;
        used.length = end - middle;
        used.from = middle;
        tell(LENGTHENED, self, &used);
    }
}

// ---- 0x77db50 ----
// The least of what those who are to do a thing have left (-1: all of it, or nobody does it).
enum : uint32_t { GUEST = 0x130654c, MIND = 0x130694c };
struct Places { uint32_t unknown[2]; int32_t count; uint32_t unknownC[5]; uint8_t *all; };
static_assert(__builtin_offsetof(Places, all) == 0x20);
template <uint32_t WHAT, uint32_t LEFT_AT> Exact __fastcall least_left(const Places *self) {
    g_repeats_zzzzzzzzzh++;
    enum : uint32_t { SIZE = 0x14, WHO = 4, ITS_MIND = 0x31c, HAS_DONE = 0x7837d0 };
    float least = 1;
    for (int32_t i = 0; i < self->count; i++) {
        uint8_t *const guest = part_of(self->all + i * SIZE + WHO, GUEST);
        if (tell<uint8_t>(HAS_DONE, other<MIND>(guest, ITS_MIND), WHAT, -1)) continue;
        const float left = in<float>(guest, LEFT_AT);
        if (!(left > least)) least = left;
    }
    return least < 1.0f ? least : -1.0f;
}

// ---- 0xa1e410 ----
template <uint32_t KIND> void __fastcall chosen_by_name(uint8_t *self, uint32_t, void *thing) {   // (by how its name begins)
    g_repeats_zzzzzzzzzh++;
    enum : uint32_t { ASKS = 0xa4, LIST = 0x84, ITS_ROWS = 8, FIRST = 0x24, NAME = 0x20, PIECE_OF = 0xbd0810, CHOSEN = 0xa1e060 };
    struct Entry { uint32_t kind; TextBlock *name; };
    if (!in<uint8_t>(self, ASKS)) return;
    void *const list = in<void *>(self, LIST);
    if (!list) return;
    for (const Chain *row = in<const Chain *>(in<void *>(list, ITS_ROWS), FIRST); row && row->next; row = row->next) {
        const Entry &its = *(const Entry *)row->its;
        bool is_it = false;
        if (its.kind == KIND) {
            Text begins;
            is_it = !tell<int32_t>(0xbce970, tell<void *>(PIECE_OF, (uint8_t *)thing + NAME, &begins.block, 0u, its.name->length), &its.name);
        }
        if (is_it) tell(CHOSEN, self, 0u);
    }
}

// ---- 0xbeb270 ----
// Room in one of the buffers, or in a new one that is large enough.
template <uint32_t BUFFERS, uint32_t MAKES, uint32_t FORMAT, uint32_t GIVES, uint32_t MAKER> void *__fastcall buffer_room(uint8_t *self, uint32_t, uint32_t count, uint32_t size) {
    g_repeats_zzzzzzzzzh++;
    enum : uint32_t { SCREEN = 4, DEVICE = 0x24c, HOW = 0x3c4, SOFTWARE = 0x10, LEAST = 0x100000, LAST_OF_ALL = 0x10, LINK = 0x10, MANAGED = 1 };
    struct Link { Link *next, *before; void *its; };
    for (const Link *one = in<const Link *>(self, BUFFERS); one && one->next; one = one->next)
        if (void *const room = tell<void *>(GIVES, one->its, count, size)) return room;
    const uint32_t needed = count * size;
    uint32_t whole = LEAST;
    while (whole < needed) whole += whole;
    void *const screen = in<void *>(self, SCREEN);
    void *buffer;
    if (device_told(in<void *>(screen, DEVICE), MAKES, whole, in(screen, HOW) >> 1 & SOFTWARE, FORMAT, (uint32_t)MANAGED, &buffer, 0u)) return nullptr;
    void *const made = made_new(0x30, MAKER, buffer, whole);
    Link *const before = in<Link *>(self, BUFFERS + LAST_OF_ALL), *const link = &in<Link>(made, LINK);
    link->next = before->next;
    before->next->before = link;
    link->before = before;
    before->next = link;
    return tell<void *>(GIVES, made, count, size);
}

// ---- 0x7fd5b0 ----
template <uint32_t TABLE, uint32_t MAKES, uint32_t ONE, uint32_t ONE_AT, uint32_t OTHER, uint32_t OTHER_AT> void *__cdecl two_names_read() {   // what an attribute with two names is read by
    g_repeats_zzzzzzzzzh++;
    enum : uint32_t { TEXT_FIELD = 0xf29780, IS_STRING = 0xf29794 };
    static constexpr uint32_t FIELDS[][2] = {{ONE, ONE_AT}, {OTHER, OTHER_AT}};
    void *const all = memory(0x20);
    if (all) {
        of(0x808700, all);
        in(all, 0x18) = TABLE, in(all, 0x1c) = MAKES;
    }
    for (const auto &[name, where] : FIELDS) {
        void *const field = made_new(0x2c, 0x8088c0, name, (uint32_t)IS_STRING, 0u, where);
        if (field) in(field, 0) = TEXT_FIELD;
        tell(0x8087e0, all, field);
    }
    return all;
}

// ---- 0xca38d0 ----
template <uint32_t POINT_OF> void __fastcall point_moved(uint8_t *self) {   // a bone's point, where its model stands now
    g_repeats_zzzzzzzzzh++;
    enum : uint32_t { THING = 4, MODEL = 8, NUMBER = 0xc, TO = 0x10, STANDS = 0x18, STRENGTH = 0xe8, WHICH = 0x9c, GIVEN = 0xc213b0 };
    struct Stands { Place place; uint32_t none; float turn[3][4]; };
    uint8_t *const thing = in<uint8_t *>(self, THING);
    const float strong = kept(in<float>(thing, STRENGTH));
    if (!(strong > 0.0f)) return;
    const uint32_t which = in(thing, WHICH);
    const Stands &stands = *in<const Stands *>(self, STANDS);
    Place room;
    const Place &its = *tell<const Place *>(POINT_OF, in<void *>(self, MODEL), &room, thing, in(in<void *>(self, NUMBER), 0x14));
    const auto &m = stands.turn;
    const float right_z = kept((Exact)its.z * m[2][1]), deep_z = kept((Exact)its.z * m[2][2]), up_y = kept((Exact)its.y * m[1][1]), deep_y = kept((Exact)its.y * m[1][2]);
    const float x_x = kept((Exact)its.x * m[0][0]), up_x = kept((Exact)its.x * m[0][1]), deep_x = kept((Exact)its.x * m[0][2]);
    const float up = kept((Exact)up_x + up_y), deep = kept((Exact)deep_x + deep_y);
    const float x = kept(((Exact)its.y * m[1][0] + x_x) + (Exact)its.z * m[2][0]), y = kept((Exact)up + right_z);
    const Place to = {kept((Exact)x + stands.place.x), kept((Exact)y + stands.place.y), kept(((Exact)deep + deep_z) + stands.place.z)};
    tell(GIVEN, in<void *>(self, TO), &to, which, strong);
}

// ---- 0x81d4a0 ----
// A queue's first ride on this path that has room: as many free seats as are asked for, or nobody in it at all.
enum Everything : uint32_t { ALL = 0x130b49c, ALL_TAIL = 0x130b4a0, ALL_HEAD = 0x130b4ac, ALL_FIRST = 0x130b4b4, ALL_END = 0x130b4b8 };
template <class F> uint8_t *first_on_path(const void *path, F has_room) {
    enum : uint32_t { IS_AT = 0x833850, WHERE = 0x120, HOW = 0x7c, HOW_MORE = 0x58, ON_PATH = 0x71b370, SEATS = 0x64, SEATS_MANY = 0x68, SEAT_SIZE = 0x60, IN_SEAT = 0x44, IS_CLOSED = 4, IS_SEEN = 1 };
    if (!path || at(ALL_TAIL) == at(ALL_HEAD)) return nullptr;
    for (uint8_t **item = at<uint8_t **>(ALL) + at(ALL_FIRST); item < at<uint8_t **>(ALL) + at(ALL_END); item++) {
        if (!*item) continue;
        uint8_t *const its = of<uint8_t *>(IS_AT, *item);
        const Place &there = in<Place>(its, WHERE);
        const Place where = {there.x, kept(there.y), kept(there.z)};
        if (tell<void *>(ON_PATH, called<void *>(0x40a010), &where, 0u) != path) continue;
        int32_t free = 0;
        const int32_t many = in<int32_t>(*item, SEATS_MANY);
        for (int32_t i = 0; i < many; i++)
            if (!in(in<void *>(in<uint8_t *>(*item, SEATS) + i * SEAT_SIZE, IN_SEAT), 0xc)) free++;
        if (!has_room(free, many)) continue;
        uint8_t *const how = of<uint8_t *>(IS_AT, *item);
        if (!(in(how, HOW) & IS_CLOSED) || in(how, HOW_MORE) & IS_SEEN) return *item;
    }
    return nullptr;
}
uint8_t *__fastcall one_with_room(const void *path, int32_t many) {
    g_repeats_zzzzzzzzzh++;
    return first_on_path(path, [many](int32_t free, int32_t) { return free >= many; });
}
uint8_t *__fastcall one_with_nobody(const void *path) {
    g_repeats_zzzzzzzzzh++;
    return first_on_path(path, [](int32_t free, int32_t all) { return free == all; });
}

// ---- 0x703320 ----
// The squares within a shape as a picture, each in a colour by what it is.
struct WithinRows { uint8_t unknown[0x14], first, last, from[0x100], to[0x100]; };
static_assert(__builtin_offsetof(WithinRows, to) == 0x116);
enum SquareFlags : uint32_t { IS_BOUGHT = 1, IS_OWNED = 2, IS_SOLD = 4, IS_WATER = 8, IS_ROUGH = 0x10 };
enum : uint32_t { CLEAR = 0xffffff, SOLID = 0xffffffff };
template <class F> void squares_pictured(const WithinRows &self, uint32_t *picture, uint32_t across, F colour) {
    enum : uint32_t { SQUARES = 0x24, SQUARE_SIZE = 0x18, FLAGS = 0x12 };
    uint8_t *const grid = grid_known();
    for (uint8_t row = self.first; row <= self.last; row++)
        for (uint32_t column = self.from[row]; column <= self.to[row]; column++)
            picture[row * across + column] = colour(in<uint8_t>(in<uint8_t *>(grid, SQUARES), (grid[ACROSS] * row + column) * SQUARE_SIZE + FLAGS));
}
void __fastcall owned_pictured(const WithinRows *self, uint32_t, uint32_t *picture, uint32_t across) {
    g_repeats_zzzzzzzzzh++;
    squares_pictured(*self, picture, across, [](uint32_t is) { return (is & IS_OWNED) && !(is & (IS_BOUGHT | IS_SOLD)) ? SOLID : CLEAR; });
}
void __fastcall sold_pictured(const WithinRows *self, uint32_t, uint32_t *picture, uint32_t across) {
    g_repeats_zzzzzzzzzh++;
    squares_pictured(*self, picture, across, [](uint32_t is) { return (is & IS_OWNED) && !(is & IS_BOUGHT) && (is & IS_SOLD) ? SOLID : CLEAR; });
}
void __fastcall ground_pictured(const WithinRows *self, uint32_t, uint32_t *picture, uint32_t across) {
    g_repeats_zzzzzzzzzh++;
    enum : uint32_t { WATER = 0x7fffffff, ROUGH = 0x7f3f72e5 };
    squares_pictured(*self, picture, across, [](uint32_t is) { return is & IS_WATER ? (uint32_t)WATER : is & IS_ROUGH ? (uint32_t)ROUGH : (uint32_t)CLEAR; });
}

// ---- 0x9db1c0 ----
template <uint32_t KIND, uint32_t NAME, uint32_t WORDS> void __fastcall window_opened(uint8_t *self) {   // a list and the window about it
    g_repeats_zzzzzzzzzh++;
    enum : uint32_t { WINDOW = 0x64, LIST = 0x74, TITLE = 0x9c };
    in<void *>(self, LIST) = made_new(0x2c, 0x65fb30, KIND);
    in<void *>(self, WINDOW) = made_new(0x164, 0x6a2620, 0u, 0u, in(self, LIST), 0xa175u);
    {
        GameTextRef title(words(NAME));
        tell(0xbd14e0, in<uint8_t *>(self, WINDOW) + TITLE, &title);
    }
    tell(0x67b4b0, in<void *>(self, WINDOW), WORDS, 0u);
    tell(0x67a8a0, in<void *>(self, WINDOW), 0.4f);
    tell(0x67a7a0, in<void *>(self, WINDOW), 1u);
}

// ---- 0x4c9f20 ----
template <uint32_t ROWS, uint32_t COMPARED> void __fastcall rows_sorted(void *self, uint32_t, int32_t first, int32_t last, void *by, uint32_t is_down, uint32_t how) {
    g_repeats_zzzzzzzzzh++;
    const auto row = [self](int32_t i) -> uint32_t & { return in<uint32_t *>(self, ROWS)[i]; };
    const auto compared = [=](uint32_t one, uint32_t other) { return ((int32_t(__fastcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))COMPARED)(by, is_down & 0xff, how, one, other); };
    while (first < last) {
        const uint32_t middle = row((first + last) / 2);
        int32_t low = first, high = last;
        while (low <= high) {
            while (low < last && compared(row(low), middle) < 0) low++;
            while (high > first && compared(row(high), middle) > 0) high--;
            if (low > high) break;
            const uint32_t its = row(low);
            row(low) = row(high);
            row(high) = its;
            low++, high--;
        }
        if (first < high) rows_sorted<ROWS, COMPARED>(self, 0, first, high, by, is_down, how);
        first = low;
    }
}

// ---- 0xc5f020 ----
// What the mouse does in a window that others lie in: first its own, then that of the one it is over, as seen from there.
enum : uint32_t { NEXT_IN = 0x74, IS_WITHIN = 0xbe7780 };
struct Spot { float x, y; };
struct Box { float left, top, right, bottom; };   // (upwards from the bottom)
template <class F> bool others_told(void *self, void *a, const Spot &where, const Spot &seen_at, F is_done) {
    Box box;
    for (void *one = ask<void *>(self, NEXT_IN, &box, a, &where, (void *)nullptr); one; one = ask<void *>(self, NEXT_IN, &box, a, &where, one))
        if (tell<uint8_t>(IS_WITHIN, &box, &seen_at) && is_done(one, box)) return true;
    return false;
}
template <uint32_t FIRST, uint32_t OTHERS, uint32_t AT_LAST> uint8_t __fastcall mouse_told(void *self, uint32_t, void *a, const Spot *where, uint32_t how) {
    g_repeats_zzzzzzzzzh++;
    if (ask<uint8_t>(self, FIRST, a, where, how)) return 1;
    Spot spot = *where;   // (moved for each that is asked, and not moved back for the next)
    const bool is_done = others_told(self, a, *where, spot, [&](void *one, Box &box) {
        const float left = box.left, bottom = box.bottom;
        spot = {kept((Exact)spot.x - left), kept((Exact)spot.y - bottom)};
        box = {0, kept((Exact)box.top - bottom), kept((Exact)box.right - left), 0};
        return ask<uint8_t>(one, OTHERS, &box, &spot, how) != 0;
    });
    return is_done ? 1 : ask<uint8_t>(self, AT_LAST, a, where, how);
}
template <uint32_t FIRST, uint32_t OTHERS, uint32_t AT_LAST, bool IS_BEGUN_ANEW> uint8_t __fastcall mouse_over(void *self, uint32_t, void *a, const Spot *where) {
    g_repeats_zzzzzzzzzh++;
    if (IS_BEGUN_ANEW) in(self, 0x80) = 0, in(self, 0x84) = 0;
    if (ask<uint8_t>(self, FIRST, a, where)) return 1;
    const Spot spot = *where;
    const bool is_done = others_told(self, a, *where, spot, [&](void *one, const Box &box) {
        const Spot there = {kept((Exact)spot.x - box.left), kept((Exact)spot.y - box.bottom)};
        const Box its = {0, kept((Exact)box.top - box.bottom), kept((Exact)box.right - box.left), 0};
        return ask<uint8_t>(one, OTHERS, &its, &there) != 0;
    });
    return is_done ? 1 : ask<uint8_t>(self, AT_LAST, a, where);
}

// ---- 0xcf1080 ----
// Shapes drawn in one colour, each with its own picture.
struct Shapes { void **pictures; int32_t count; void **shapes; };
struct Settings { const void *each[16]; };
template <class F> void shapes_drawn(const Shapes &self, const void *matrix, uint32_t with, F way) {
    enum : uint32_t { PLACED_AS = 0xb8, SHADED = 0xac, DRAWN = 0x44, COUNTS = 0x1408b88, FRAME = 0x14 };
    void *const device = at<void *>(0x13d0db8);
    ask(device, PLACED_AS, 0u, matrix);
    for (int32_t i = 0; i < self.count; i++) {
        uint32_t room[8];
        const uint32_t frame = in(self.pictures[i], FRAME), shader = at(with);
        ask(device, SHADED, shader, way(room, &frame));
        of(0xcd6480, (void *)COUNTS);
        ask(device, DRAWN, self.shapes[i]);
        tell(0xcd63a0, (void *)COUNTS, self.shapes[i], 0u);
    }
}
template <class... S> void *way_to_shade(uint32_t maker, void *room, const S *...settings) {   // (from as many as it has, and then nothing)
    uint8_t nothing;
    Settings all;
    const void *const given[] = {settings...};
    for (uint32_t i = 0; i < 16; i++) all.each[i] = i < sizeof...(S) ? given[i] : &nothing;
    return tell<void *>(maker, room, all);
}
void __fastcall shapes_lit(const Shapes *self, uint32_t, const void *matrix, const uint32_t *colour) {
    g_repeats_zzzzzzzzzh++;
    static const uint32_t YES = 1;
    shapes_drawn(*self, matrix, 0x130bb34, [colour](void *room, const uint32_t *frame) { return way_to_shade(0x5bab50, room, frame, &YES, &YES, colour); });
}
void __fastcall shapes_plain(const Shapes *self, uint32_t, const void *matrix, const uint32_t *colour) {
    g_repeats_zzzzzzzzzh++;
    shapes_drawn(*self, matrix, 0x130bb08, [colour](void *room, const uint32_t *frame) { return way_to_shade(0x8c8a70, room, frame, colour); });
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc0eab0[] = {0x6a, 0xff, 0x68, 0xd0, 0xf2, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::EffectMadeLike", 0xc0eab0, first_0xc0eab0, (&effect_made_like), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xc109c0[] = {0x6a, 0xff, 0x68, 0x10, 0xf6, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::EffectMadeOf", 0xc109c0, first_0xc109c0, (&effect_made_of), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xc6fc70[] = {0x6a, 0xff, 0x68, 0x4b, 0x3b, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::MadeOfParts", 0xc6fc70, first_0xc6fc70, (&made_of_parts<0x10, 0xc05bc0, false>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xc751b0[] = {0x6a, 0xff, 0x68, 0x1b, 0x3c, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::MadeOfPartsSecond", 0xc751b0, first_0xc751b0, (&made_of_parts<0x18, 0xc73a70, true>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xc96610[] = {0x6a, 0xff, 0x68, 0x4b, 0x44, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::MadeOfPartsThird", 0xc96610, first_0xc96610, (&made_of_parts<0x18, 0xc934b0, true>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xbe9630[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x57, 0x8b, 0x7d, 0x20, 0x85, 0xff, 0x0f, 0x84};
REWRITE("RepeatsZZZZZZZZZH::DrawnTogether", 0xbe9630, first_0xbe9630, (&drawn_together<0x13d317a, 0xbe9590, true>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xbfd310[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x57, 0x8b, 0x7d, 0x20, 0x85, 0xff, 0x0f, 0x84};
REWRITE("RepeatsZZZZZZZZZH::DrawnTogetherOther", 0xbfd310, first_0xbfd310, (&drawn_together<0x13d317b, 0xbfd270, false>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x77db50[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x08, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("RepeatsZZZZZZZZZH::LeastLeft", 0x77db50, first_0x77db50, (&least_left<1, 0x428>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x77dc70[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x08, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("RepeatsZZZZZZZZZH::LeastLeftOther", 0x77dc70, first_0x77dc70, (&least_left<2, 0x42c>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xa1e410[] = {0x6a, 0xff, 0x68, 0x19, 0xa9, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::ChosenByName", 0xa1e410, first_0xa1e410, (&chosen_by_name<2>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xa1e530[] = {0x6a, 0xff, 0x68, 0x49, 0xa9, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::ChosenByNameOther", 0xa1e530, first_0xa1e530, (&chosen_by_name<3>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xbeb270[] = {0x6a, 0xff, 0x68, 0xfb, 0xe4, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::VertexRoom", 0xbeb270, first_0xbeb270, (&buffer_room<0x1bc, 0x68, 0, 0xbea3b0, 0xbea2d0>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xbfec60[] = {0x6a, 0xff, 0x68, 0xab, 0xe9, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::IndexRoom", 0xbfec60, first_0xbfec60, (&buffer_room<0x3c, 0x6c, 0x65, 0xbfdfd0, 0xbfdef0>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x7fd5b0[] = {0x6a, 0xff, 0x68, 0xd1, 0xb4, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::TwoNamesRead", 0x7fd5b0, first_0x7fd5b0, (&two_names_read<0xf75208, 0x7fd540, 0xf30970, 0x10, 0xf30964, 0x14>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x7ff060[] = {0x6a, 0xff, 0x68, 0x01, 0xb9, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::TwoNamesReadOther", 0x7ff060, first_0x7ff060, (&two_names_read<0xf37688, 0x7feff0, 0xf3b60c, 8, 0xf3b5f4, 0xc>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xca38d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZH::PointMoved", 0xca38d0, first_0xca38d0, (&point_moved<0xc5abc0>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xca3c10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZH::PointMovedOther", 0xca3c10, first_0xca3c10, (&point_moved<0xc5b220>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x81d4a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x8b, 0xd9, 0x85, 0xdb};
REWRITE("RepeatsZZZZZZZZZH::OneWithRoom", 0x81d4a0, first_0x81d4a0, (&one_with_room), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x81d5c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x8b, 0xd9, 0x85, 0xdb};
REWRITE("RepeatsZZZZZZZZZH::OneWithNobody", 0x81d5c0, first_0x81d5c0, (&one_with_nobody), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x703320[] = {0x83, 0xec, 0x08, 0x55, 0x56, 0x8b, 0xf1, 0x57, 0x89, 0x74, 0x24, 0x10, 0xe8, 0x5f};
REWRITE("RepeatsZZZZZZZZZH::OwnedPictured", 0x703320, first_0x703320, (&owned_pictured), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x703400[] = {0x83, 0xec, 0x08, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x89, 0x7c, 0x24, 0x10, 0xe8, 0x7f};
REWRITE("RepeatsZZZZZZZZZH::SoldPictured", 0x703400, first_0x703400, (&sold_pictured), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x7035d0[] = {0x83, 0xec, 0x08, 0x55, 0x56, 0x8b, 0xf1, 0x57, 0x89, 0x74, 0x24, 0x10, 0xe8, 0xaf};
REWRITE("RepeatsZZZZZZZZZH::GroundPictured", 0x7035d0, first_0x7035d0, (&ground_pictured), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x9db1c0[] = {0x6a, 0xff, 0x68, 0x2e, 0x58, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::WindowOpened", 0x9db1c0, first_0x9db1c0, (&window_opened<2, 0xf53784, 0x12fb754>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xa5c090[] = {0x6a, 0xff, 0x68, 0x2e, 0x27, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZH::WindowOpenedOther", 0xa5c090, first_0xa5c090, (&window_opened<3, 0xf8f284, 0x12ff910>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x4c9f20[] = {0x51, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x14, 0x8b, 0xe9, 0x8b, 0x4c, 0x24, 0x10, 0x3b};
REWRITE("RepeatsZZZZZZZZZH::RowsSorted", 0x4c9f20, first_0x4c9f20, (&rows_sorted<0x174, 0x4cc090>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0x788030[] = {0x51, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x14, 0x8b, 0xe9, 0x8b, 0x4c, 0x24, 0x10, 0x3b};
REWRITE("RepeatsZZZZZZZZZH::RowsSortedOther", 0x788030, first_0x788030, (&rows_sorted<0x180, 0x78a210>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xc5f020[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x1c, 0x53, 0x8b, 0x5d, 0x0c, 0x56};
REWRITE("RepeatsZZZZZZZZZH::MouseTold", 0xc5f020, first_0xc5f020, (&mouse_told<0x14, 0x50, 0xd4>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xc5f260[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x1c, 0x53, 0x8b, 0x5d, 0x0c, 0x56};
REWRITE("RepeatsZZZZZZZZZH::MouseToldOther", 0xc5f260, first_0xc5f260, (&mouse_told<0x24, 0x60, 0xdc>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xc5ec10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x34, 0x53, 0x8b, 0x5d, 0x0c, 0x56};
REWRITE("RepeatsZZZZZZZZZH::MouseOver", 0xc5ec10, first_0xc5ec10, (&mouse_over<0x18, 0x54, 0xe4, true>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xc5ed20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x34, 0x53, 0x8b, 0x5d, 0x0c, 0x56};
REWRITE("RepeatsZZZZZZZZZH::MouseOverOther", 0xc5ed20, first_0xc5ed20, (&mouse_over<0x1c, 0x58, 0xe8, false>), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xcf1080[] = {0x83, 0xec, 0x30, 0x53, 0x56, 0x57, 0x8b, 0x3d, 0xb8, 0x0d, 0x3d, 0x01, 0x8b, 0x07};
REWRITE("RepeatsZZZZZZZZZH::ShapesLit", 0xcf1080, first_0xcf1080, (&shapes_lit), &g_repeats_zzzzzzzzzh);
static const uint8_t first_0xcf1190[] = {0x83, 0xec, 0x24, 0x53, 0x56, 0x57, 0x8b, 0x3d, 0xb8, 0x0d, 0x3d, 0x01, 0x8b, 0x07};
REWRITE("RepeatsZZZZZZZZZH::ShapesPlain", 0xcf1190, first_0xcf1190, (&shapes_plain), &g_repeats_zzzzzzzzzh);
