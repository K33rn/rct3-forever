// More of the same kind: rows and columns of a list, a line chosen by its first letter, an effect's stages, watches kept in order of when they come, two trains made
// one, meshes drawn with their looks, ground that must be drawn again, a mesh made simpler, windows put before one another, things ended.
#include "drawn_together.h"
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzg;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
struct Node {   // (a list has one of its own at each end, that hold nothing)
    Node *next, *prev;
    void *thing;
};
void put_after(Node *where, Node *one) {
    one->next = where->next;
    where->next->prev = one;
    one->prev = where;
    where->next = one;
}
void put_before(Node *where, Node *one) {
    one->prev = where->prev;
    where->prev->next = one;
    one->next = where;
    where->prev = one;
}
void taken_out(Node *one) {
    if (one->prev && one->next && one->next->prev == one && one->prev->next == one) {
        one->next->prev = one->prev;
        one->prev->next = one->next;
    }
    one->next = one->prev = nullptr;
}
Node *held(Node *one) { return one && one->next ? one : nullptr; }
void device_told(uint32_t way, uint32_t state, void *stats) {
    ask(at<void *>(DEVICE), 0xac, way, state);
    of(0xcd6480, stats);
}
enum : uint32_t { DRAWN = 0x1408b88 };

// ---- 0xc69190 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall row_added(uint8_t *self, const char *name, uint8_t is_sorted, uint8_t is_dim, uint8_t is_once) {   // to a list; false if it may be there only once and is
    g_repeats_zzzzzg++;
    enum : uint32_t { ROWS = 0xf8, FIRST = 0xb0, ROW_SIZE = 0xf0, HEIGHT = 0x80, DIM = 0xff808080, BLACK = 0xff000000, ADD = 0xbc };
    void *row = memory(ROW_SIZE);
    if (row) {
        const Text text(name ? wide_text(name) : no_wide_text());
        row = tell<void *>(0xc661d0, row, &text, is_dim ? DIM : BLACK, (uint32_t)HEIGHT);
    }
    if (is_sorted) {
        int32_t i = 0;
        for (Node *one = held(in<Node *>(in<void *>(self, ROWS), FIRST)); one; one = held(one->next), i++) {
            const int32_t order = ((int32_t(__cdecl *)(const char *, const char *))0xde22df)(name, ask<const char *>(one->thing, 0));
            if (order < 0) {
                tell(0xc679e0, in<void *>(self, ROWS), i, row);
                return true;
            }
            if (!order && is_once) return false;
        }
    }
    ask(in<void *>(self, ROWS), ADD, row);
    return true;
}

// ---- 0xa54220 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Column { uint32_t value; Block name; };
struct Columns {
    uint32_t table;
    Block title;
    int32_t chosen;
    Column *all;
    int32_t many;
    uint32_t kind;
};
static_assert(sizeof(Columns) == 0x18);
Columns *__thiscall columns_made(Columns *self, const Columns *from) {   // as others, or as none; those that these do not have are empty
    g_repeats_zzzzzg++;
    enum : uint32_t { TABLE = 0xf8ea64, TITLE = 0xf30568, NOTHING = 0xf264ad };
    self->table = TABLE;
    self->title = wide_text((const char *)TITLE);
    self->chosen = 0, self->all = nullptr, self->many = 0;
    int32_t i = 0;
    if (from) text_shared(self->title, from->title);
    self->kind = from ? from->kind : ~0u;
    tell(0xa53b80, &self->all, of(0xa532a0, self));
    if (from)
        for (; i < self->many && i < from->many; i++) {
            self->all[i].value = from->all[i].value;
            text_shared(self->all[i].name, from->all[i].name);
        }
    for (; i < self->many; i++) {
        self->all[i].value = 0;
        let_go(self->all[i].name);
        self->all[i].name = wide_text((const char *)NOTHING);
    }
    self->chosen = from && from->chosen < self->many ? from->chosen : 0;
    of(0xa517c0, self);
    return self;
}

// ---- 0x86d130 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall stage_come(uint8_t *self, uint32_t stage) {   // of an effect: its particles are made at the first and ended at the last, where another effect may take over
    g_repeats_zzzzzg++;
    enum Stage : uint32_t { ENDED, FIRST_COLOUR = 2, SECOND_COLOUR = 3, STOPPED = 4, LAST = 5 };
    enum : uint32_t { KIND = 0xc, NEXT = 0x10, FLAGS = 0x14, OWNER = 0x18, AFTER = 0x28, PARTICLES = 0x2c, MOVES = 0x30, SCALE = 0x48, STAGE = 0x4c, PLACE_OF = 0x100 };
    enum : uint32_t { MADE_OF = 0x18, FOLLOWS = 0x800, IS_KEPT = 2 };   // (of a kind)
    enum : uint32_t { WORLD = 0x12f018c, EFFECTS = 0xbc, TIMES = 0x1106e38, COLOURS = 0x10f0a18, NONE = ~0u };
    const auto particles = [] { return called<uint8_t *>(0x87c930); };
    uint32_t &its = in(self, PARTICLES);
    if (stage == in(self, STAGE)) return;
    const uint32_t *const kind = in<const uint32_t *>(self, KIND);
    float stands[16];
    tell(0x860790, self, stands);
    if (in(self, STAGE) == ENDED) {
        if (in(self, AFTER) != NONE) {
            tell(0x8a0530, in<void *>(at<void *>(WORLD), EFFECTS), in(self, AFTER));
            in(self, AFTER) = NONE;
        }
        tell(0x860550, self, 0u);
        const uint32_t made_of = *in<const uint32_t *>((void *)kind, MADE_OF), when = tell(0x45e4f0, at<void *>(TIMES), self);
        its = tell(0x87ca90, particles(), stands, made_of, self + MOVES, in(self, SCALE), when);
        if (*in<const uint32_t *>(self, KIND) & FOLLOWS) tell(0x87b8f0, particles(), its, in(self, OWNER));
        tell(0x87bac0, particles(), its, (uint32_t)self[FLAGS] & 1);
    }
    in(self, STAGE) = stage;
    if (stage == ENDED) {
        if (its != NONE) {
            tell(0x87c330, particles(), its);
            its = NONE;
        }
        of(0x869bf0, self);
        if (self[FLAGS] & 1) {
            void *const effects = in<void *>(at<void *>(WORLD), EFFECTS);
            uint32_t from[2] = {0, 0};
            if (in(self, PLACE_OF) != NONE) memcpy(from, in<uint8_t *>(in<void *>(called<void *>(0x425920), 0x78), 0x10) + in(self, PLACE_OF) * 0x90 + 0x10, sizeof(from));
            const uint32_t is_seen = of(0x860760, self);
            in(self, AFTER) = tell(0x89fef0, effects, self, in(self, KIND), in(self, NEXT), stands, self + MOVES, in(self, SCALE), from[0], from[1], in(self, 0xac), in(self, OWNER), in(self, 0x1c), in(self, 0x20), in(self, 0x24), in(self, 0x144),
                                   in(self, 0x14c), in(self, 0x148), is_seen, (uint32_t)(self[FLAGS] >> 3 & 1));
        }
    } else if (stage == STOPPED) tell(0x87bb00, particles(), its);
    else if (stage == LAST) {
        const uint32_t which = its;
        in<uint8_t *>(particles(), 0xc)[which * 0x80 + 0x66] = 1;
    } else {
        uint32_t colour[4];
        tell(0x402c40, colour, 1.0f, 1.0f, 1.0f, 0.5f);
        if (stage == FIRST_COLOUR) colour[0] = at(COLOURS + 4);
        if (stage == SECOND_COLOUR) colour[0] = at(COLOURS);
        tell(0x87bae0, particles(), its, colour);
    }
    if (!(*in<const uint32_t *>(self, KIND) & IS_KEPT)) of(0x8656e0, self);
}

// ---- 0xc65490 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall line_by_key(uint8_t *self, const uint32_t *event) {   // the next line that begins with a letter, or the one above or below
    g_repeats_zzzzzg++;
    enum : uint32_t { KEY = 8, CHOSEN = 0xf4, ROWS = 0xf8, LIST = 0xb0, ROW_NODE = 0x74 };
    enum Key : uint32_t { UP = 0x10003, DOWN = 0x10004, PAGE_UP = 0x1000a, PAGE_DOWN = 0x1000b };
    const int32_t PAGE = 8;
    const auto choose = [self](int32_t which) { return tell(0xc65160, self, which), (uint8_t) true; };
    const auto back = [&](int32_t by) {
        const int32_t to = in<int32_t>(self, CHOSEN) - by;
        return choose(to < 0 ? 0 : to);
    };
    const auto on = [&](int32_t by) {
        const int32_t to = in<int32_t>(self, CHOSEN) + by, last = of<int32_t>(0xc32ee0, in<uint8_t *>(self, ROWS) + LIST) - 1;
        return choose(to < last ? to : last);
    };
    const auto capital = [](int32_t letter) { return letter >= 'a' && letter <= 'z' ? letter - 'a' + 'A' : letter; };
    if (event[0] != KEY) return tell<uint8_t>(0xc62da0, self, event);
    const int32_t key = event[1], letter = capital(key);
    if (letter >= 'A' && letter <= 'Z') {
        const auto look = [&](Node *from, int32_t which) {   // (its number, or -1)
            for (Node *one = held(from); one; one = held(one->next), which++)
                if (capital(*ask<const char *>(one->thing, 0)) == letter) return which;
            return -1;
        };
        const auto first = [self] { return in<Node *>(in<void *>(self, ROWS), LIST); };
        const int32_t chosen = in<int32_t>(self, CHOSEN);
        int32_t found = chosen == -1 ? look(first(), 0) : look(in<Node *>(tell<void *>(0xc62240, in<void *>(self, ROWS), chosen), ROW_NODE), chosen + 1);
        if (found < 0) found = look(first(), 0);
        return found < 0 ? true : choose(found);
    }
    switch (key) {
    case UP: return back(1);
    case DOWN: return on(1);
    case PAGE_UP: return back(PAGE);
    case PAGE_DOWN: return on(PAGE);
    }
    return tell<uint8_t>(0xc62da0, self, event);
}

// ---- 0xa9d4a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall group_shown(uint8_t *self) {   // those of a group that are seen are listed anew, and a box is made for them
    g_repeats_zzzzzg++;
    enum : uint32_t { GROUP_OF = 0x4c, ALL = 0x50, LISTED = 0x54, SEEN = 0x64, GROUPS = 0x13ce3dc, SHOWS = 0xcc, IS_HIDDEN = 0x5c, KINDS = 0x10f2190, BOX_SIZE = 0xd8 };
    const uint32_t KIND = 3, WAYS = 2;
    while (Node *const one = held(in<Node *>(self, LISTED))) {
        taken_out(one);
        if (one->thing) {
            reference_ended((uint32_t *)one->thing);
            destroyed(one->thing);
        }
        destroyed(one);
    }
    bool is_any = of(0xa85490, in<void *>(self, GROUP_OF));
    if (!is_any) {
        if (!at<void *>(GROUPS)) {
            void *const room = memory(0xc);
            at<void *>(GROUPS) = room ? of<void *>(0xac3e30, room) : nullptr;
        }
        is_any = of(0xac2c50, at<void *>(GROUPS));
    }
    if (is_any && in<Node *>(self, ALL))
        for (Node *one = held(in<Node *>(self, ALL)->next); one; one = held(one->next)) {
            uint8_t *const part = (uint8_t *)find_interface(in<uint8_t *>(one->thing, 4), (const int32_t *)DISPLAY);
            if (!part) continue;
            void *const shown = in<void *>(part, SHOWS);
            if (!shown || in(shown, IS_HIDDEN)) continue;
            Node *const seen = (Node *)memory(sizeof(Node));
            if (seen) {
                void *const room = memory(0x14);
                seen->thing = room ? tell<void *>(0x40f6e0, room, part) : nullptr;
            }
            put_after(in<Node *>(self, SEEN), seen);
        }
    at(KINDS) = KIND;
    struct { uint32_t *all, many; } ways = {(uint32_t *)room_for_many(WAYS * 4), WAYS};
    ways.all[0] = KIND, ways.all[1] = KIND + 1;
    void *const room = memory(BOX_SIZE);
    void *const box = room ? tell<void *>(0xa9cca0, room, 0u, 0u, in(self, GROUP_OF), self + LISTED, &ways) : nullptr;
    freed(ways.all);
    return box;
}

// ---- 0x877cd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Watched {   // (a reference to it is at its start)
    uint32_t reference[5];
    int32_t when;
};
static_assert(sizeof(Watched) == 0x18);
void __thiscall watched_too(uint8_t *self, uint8_t *thing) {   // by its kind: those that come later in order of when, others as they are told of
    g_repeats_zzzzzg++;
    enum : uint32_t { SHOWS = 0xcc, FLAGS = 4, IS_SMALL = 0x4000, IS_LARGE = 0x8000, TIMES = 0x18, KIND = 0x48, ANY_SMALL = 0x5c, ANY_LARGE = 0x5d };
    enum Kind : int32_t { FIRST_TIMED = 0xc, LAST_TIMED = 0xf, ALWAYS = 0x10, ONLY = 0x11 };
    enum : uint32_t { TIMED = 4, THE_ONLY = 0x44, THE_ALWAYS = 0x38 };
    struct Watches { Watched *all; int32_t room, many; };
    const uint32_t MORE = 0x14;
    uint8_t *const shows = in<uint8_t *>(thing, SHOWS);
    const uint32_t flags = in(shows, FLAGS);
    if (flags & (IS_SMALL | IS_LARGE)) {
        if (!(flags & IS_SMALL)) self[ANY_LARGE] = 1;
        self[ANY_SMALL] = 1;
    }
    const auto watch = [thing](Watched &one, int32_t when) {
        forget((uint8_t *)&one);
        refer((uint8_t *)&one, of<uint8_t *>(0x805700, thing));
        one.when = when;
    };
    const int32_t kind = in<int32_t>(shows, KIND);
    if (kind >= FIRST_TIMED && kind <= LAST_TIMED) {
        Watches &its = in<Watches>(self, TIMED + (kind - FIRST_TIMED) * sizeof(Watches));
        if (its.many >= its.room) tell(0x877ab0, &its, its.many + MORE);
        const int32_t *const times = in<const int32_t *>(shows, TIMES);
        const int32_t when = times[2] - times[1];
        int32_t place = 0;
        while (place < its.many && when >= its.all[place].when) place++;
        for (int32_t i = its.many; i > place; i--) tell(0x8760c0, &its.all[i], &its.all[i - 1]);
        its.many++;
        watch(its.all[place], when);
    } else if (kind == ALWAYS) {
        Watches &its = in<Watches>(self, THE_ALWAYS);
        if (its.many >= its.room) tell(0x876dd0, &its, its.many + MORE);
        watch(its.all[its.many++], 0);
    } else if (kind == ONLY) watch(in<Watched>(self, THE_ONLY), 0);
}

// ---- 0x53d8f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall coat_moved(uint8_t *self, uint8_t *coat, const Text *to) {   // from the group that it is in to the one of that name
    g_repeats_zzzzzg++;
    enum : uint32_t { GROUPS = 0x30, MANY = 0x34, IS_CHANGED = 0x50, GROUP_OF = 0x5c, NAME = 0x60 };
    struct Group { void *its; Node *coats; uint32_t unknown[3]; Node *listed; };
    static_assert(offsetof(Group, listed) == 0x14);
    const auto group = [self](int32_t i) { return in<Group **>(self, GROUPS)[i]; };
    const auto named = [](void *its, Text &name) -> Text & { return *tell<Text *>(0x53cb80, its, &name); };
    int32_t which = -1;
    uint8_t *found = nullptr;
    for (int32_t i = 0; i < in<int32_t>(self, MANY) && (!found || which == -1); i++) {
        if (which == -1) {
            Text name;
            if (is_same(named(group(i)->its, name), *to)) which = i;
        }
        if (found) continue;
        bool is_its;
        {
            Text its, name;
            const Text &own = named(in<void *>(coat, GROUP_OF), its);
            is_its = is_same(named(group(i)->its, name), own);
        }
        if (!is_its) continue;
        for (Node *one = held(group(i)->coats); one; one = held(one->next)) {
            if (!is_same(*(const Text *)one->thing, in<Text>(coat, NAME))) continue;
            taken_out(one);
            found = (uint8_t *)one->thing;
            destroyed(one);
            break;
        }
    }
    Node *const one = (Node *)memory(sizeof(Node));
    if (one) one->thing = found;
    put_after(group(which)->listed, one);
    in<void *>(coat, GROUP_OF) = group(which)->its;
    found[4] = 1;
    self[IS_CHANGED] = 1;
}

// ---- 0xcf09b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Look { uint32_t unknown[4], flags, colour, unknown18, picture; };
void __thiscall mesh_drawn(uint8_t *self, uint32_t stands, int32_t which, void **shape, uint8_t, float seen, int32_t instead) {   // one of a model's, with its look, if its picture is there
    g_repeats_zzzzzg++;
    enum : uint32_t { LOOKS = 0, MESHES = 8, IS_COLOURED = 0x1000, IS_CHOSEN = 0x8000, COLOURS = 0x1103be0, PICTURES = 0x1106e38, STAND = 0xb8, DRAW = 0x44 };
    void *const device = at<void *>(DEVICE);
    const auto look = [=]() -> const Look & { return *in<const Look **>(self, LOOKS)[which]; };
    const uint32_t flags = look().flags;
    uint32_t picture;
    if (flags & IS_COLOURED) {
        uint32_t made[8];
        of(0x42d200, made);
        tell(0x42dd30, at<void *>(COLOURS), made, look().flags);
        picture = made[0];
    } else if (flags & IS_CHOSEN) {
        void *const pictures = at<void *>(PICTURES);
        picture = of(0x465860, (void *)(uintptr_t)(instead >= 0 && instead < in<int32_t>(pictures, 0x18) ? in<uint32_t *>(pictures, 0x14)[instead] : in(pictures, 0x1c)));
    } else picture = shape ? of(0xcc1c60, *shape) : 0;
    if (!picture) return;
    ask(device, STAND, 0u, stands);
    const uint32_t way = of(0xcc1c60, *shape);
    uint32_t colour[4];
    const uint32_t light = *tell<const uint32_t *>(0x402c40, colour, 1.0f, 1.0f, 1.0f, seen), one = 1, two = 1, its = look().colour;
    uint32_t state[8];
    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
    const uint32_t begun = tell(0x5bab50, state, &its, &one, &two, &light, u, u, u, u, u, u, u, u, u, u, u, u);
    device_told(way, begun, (void *)DRAWN);
    const auto mesh = [=] { return in<uint32_t *>(self, MESHES)[which]; };
    ask(device, DRAW, mesh());
    tell(0xcd63a0, (void *)DRAWN, mesh(), 0u);
}

// ---- 0x853dc0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ground_drawn(uint8_t *self, uint8_t *to) {   // each of its parts that has anything to draw, the picture set only where it is another
    g_repeats_zzzzzg++;
    enum : uint32_t { SHAPE = 0xc, WAY = 0x10, IS_NEW = 0x14, LOOK = 0x18, FROM = 0x1c, IS_LIT = 0x24, PARTS = 0x28, MANY = 0x2c, EMPTY = 0x34, PART_SIZE = 0x130 };
    enum : uint32_t { PLACE = 8, FLAT = 0x48, WATER = 0x68, STEEP = 0xa0, EDGES = 0xe0, WALLS = 0x120 };   // (of a part: how many of each)
    enum : uint32_t { TO_WAY = 0x28, TO_KIND = 0x2c, TO_LOOK = 0x30, TO_PLACE = 0x40, KIND = 3 };
    if (in(self, IS_NEW) == 1) in(self, WAY) = of(0xcc1c60, in<void *>(self, SHAPE));
    tell(0x84d3a0, to, in(self, FROM), in(self, FROM + 4));
    tell(0x84d470, to, (uint32_t)self[IS_LIT]);
    const int32_t end = in<int32_t>(self, MANY) - in<int32_t>(self, EMPTY);
    int32_t drawn = 0;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const part = in<uint8_t *>(self, PARTS) + i * PART_SIZE;
        if (*(int32_t *)part <= 0) continue;
        const auto has = [part](uint32_t what) { return in<int32_t>(part, what) > 0; };
        const bool is_ground = has(FLAT) || has(STEEP) || has(EDGES) || has(WALLS), is_water = has(WATER);
        if (is_ground || is_water) {
            if (memcmp(part + PLACE, to + TO_PLACE, 8)) {
                memcpy(to + TO_PLACE, part + PLACE, 8);
                void *const places = in<void *>(called<void *>(0x425920), 0x78);
                tell(0x9f8b40, places, in(to, TO_PLACE), in(to, TO_PLACE + 4));
            }
            if (is_ground) {
                const uint32_t look = in(self, LOOK), way = in(self, WAY);
                if (way != in(to, TO_WAY) || in(to, TO_KIND) != KIND || look != in(to, TO_LOOK)) {
                    in(to, TO_LOOK) = look, in(to, TO_WAY) = way, in(to, TO_KIND) = KIND;
                    uint32_t state[8];
                    const uint32_t one = 1, none = 0;
                    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
                    const uint32_t begun = tell(0x499160, state, &look, &one, &none, u, u, u, u, u, u, u, u, u, u, u, u, u);
                    device_told(in(to, TO_WAY), begun, (void *)DRAWN);
                }
                if (has(FLAT)) tell(0x8583e0, self, part);
                if (has(STEEP)) tell(0x858bb0, self, part);
                if (has(EDGES)) tell(0x8595a0, self, part);
                if (has(WALLS)) tell(0x85a060, self, part);
            }
            if (is_water) tell(0x8588d0, self, part, to);
        }
        if (++drawn >= end) break;
    }
}

// ---- 0x82b350 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ground_under(uint8_t *self) {   // a building's, to be drawn again: all of its squares, and the one before each door
    g_repeats_zzzzzg++;
    enum : uint32_t { FLAGS = 0x7c, NOT_ON_GROUND = 8, PLAN = 0x9c, X = 0xa0, Z = 0xa4, WAY = 0xac, GROUND = 0x1310ef8, WIDE = 0x48, HIGH = 0x4c };
    struct Door { int32_t x, z; uint32_t unknown[5]; int32_t to_x, to_z; uint32_t unknown24[13]; };
    static_assert(sizeof(Door) == 0x58);
    struct Plan { uint32_t unknown[4]; int32_t wide, high; uint32_t unknown18[7]; int32_t doors; const Door *door; };
    static_assert(offsetof(Plan, door) == 0x38);
    if (in(self, FLAGS) & NOT_ON_GROUND) return;
    const auto plan = [self] { return in<const Plan *>(self, PLAN); };
    const auto square = [&](int32_t x, int32_t z, int32_t (&to)[2]) {
        ((void(__fastcall *)(uint32_t, uint32_t, int32_t, int32_t, int32_t *, int32_t *, uint32_t, const Plan *))0x8275d0)(in(self, X), in(self, Z), x, z, &to[0], &to[1], in(self, WAY), plan());
    };
    const int32_t FAR_OFF = 9999999, last_x = plan()->wide - 1, last_z = plan()->high - 1;
    int32_t from[2] = {FAR_OFF, FAR_OFF}, to[2] = {-FAR_OFF, -FAR_OFF};
    for (int32_t corner = 0; corner < 4; corner++) {
        int32_t its[2];
        square(corner & 1 ? last_x : 0, corner & 2 ? last_z : 0, its);
        for (int32_t k = 0; k < 2; k++) {
            if (its[k] < from[k]) from[k] = its[k];
            if (its[k] > to[k]) to[k] = its[k];
        }
    }
    uint8_t *const ground = at<uint8_t *>(GROUND);
    const auto changed = [ground](int32_t x, int32_t z, int32_t x_to, int32_t z_to) { tell(0x874cf0, ground, x, z, x_to, z_to); };
    changed(from[0], from[1], to[0] + 1, to[1] + 1);
    if (!plan()) return;
    for (int32_t i = 0; i < plan()->doors; i++) {
        const Door &door = plan()->door[i];
        if (door.x == door.to_x && door.z == door.to_z) continue;
        int32_t its[2];
        square(door.to_x, door.to_z, its);
        if (its[0] >= 0 && its[0] < in<int32_t>(ground, WIDE) && its[1] >= 0 && its[1] < in<int32_t>(ground, HIGH)) changed(its[0], its[1], its[0] + 1, its[1] + 1);
    }
}

// ---- 0x937b20 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Grid {   // a mesh over squares
    uint32_t unknown[2];
    int32_t more, unknown_c[3], many;
    uint16_t *order;   // (three corners for each triangle)
    int32_t room, unknown24[3], wide, high;
    const uint16_t *corners;
    uint16_t corner(int32_t x, int32_t z) const { return corners[wide * z + x]; }
    void add(uint16_t a, uint16_t b, uint16_t c) {
        if (many + 3 > room) tell(0x493860, &order, room + more);
        order[many] = a, order[many + 1] = b, order[many + 2] = c;
        many += 3;
    }
};
static_assert(offsetof(Grid, order) == 0x1c && offsetof(Grid, corners) == 0x38);
uint8_t __thiscall made_simpler(Grid *self, uint32_t level) {   // where a larger square may stand for smaller ones, two triangles for all that are in it; whether there was one
    g_repeats_zzzzzg++;
    enum : uint32_t { ANY = 0xffff };
    int32_t *const gone = (int32_t *)room_for_many(self->many / 3 * 4);
    const int32_t step = 1 << (level & 31), end_x = self->wide - step, end_z = self->high - step;
    int32_t gone_many = 0, made = 0;
    for (int32_t z = 0; z < end_z; z += step)
        for (int32_t x = 0; x < end_x; x += step) {
            const int32_t x_to = x + step, z_to = z + step;
            const auto is_in = [=](uint32_t corner) { return tell<uint8_t>(0x9375c0, self, corner, x, z, x_to, z_to) != 0; };
            if (is_in(ANY)) continue;
            for (int32_t i = 0; i < self->many; i += 3)
                if (is_in(self->order[i]) && is_in(self->order[i + 1]) && is_in(self->order[i + 2])) gone[gone_many++] = i;
            made++;
            self->add(self->corner(x, z), self->corner(x, z_to), self->corner(x_to, z));
            self->add(self->corner(x_to, z), self->corner(x, z_to), self->corner(x_to, z_to));
        }
    if (made > 0) {
        for (int32_t i = 1; i < gone_many; i++)   // (in order)
            for (int32_t j = i; j > 0 && gone[j - 1] > gone[j]; j--) {
                const int32_t other = gone[j];
                gone[j] = gone[j - 1], gone[j - 1] = other;
            }
        const int32_t room = self->many - gone_many * 3;
        uint16_t *const kept = (uint16_t *)room_for_many(room * 2);
        int32_t many = 0;
        for (int32_t i = 0, next = 0; i < self->many; i += 3) {
            if (next < gone_many && gone[next] == i) {
                next++;
                continue;
            }
            for (int32_t k = 0; k < 3; k++) kept[many++] = self->order[i + k];
        }
        uint16_t *const before = self->order;
        self->order = kept, self->room = room, self->many = many;
        if (before) freed(before);
    }
    freed(gone);
    return made > 0;
}

// ---- 0x90dc10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall squares_ended(uint8_t *self) {   // a set of a path's squares: the ground where they were is told of
    g_repeats_zzzzzg++;
    enum : uint32_t { ALL = 0, END = 4, EMPTY = 0x10, FROM = 0x18, TO = 0x1c, SHAPE = 0x20, ROOM = 0x24, ROOM_MANY = 0x28, NUMBER = 0x34, LISTED = 0x58, GROUND = 0x12f468c, SETS = 0x133a270 };
    static const uint32_t ROOMS[] = {0x90, 0x84, 0x78, 0x4c, 0x40};
    of(0x9421a0, self);
    uint8_t least[2] = {0, 0}, most[2] = {0, 0};
    bool is_any = false;
    if (in(self, END) != in(self, EMPTY))
        for (uint8_t **one = in<uint8_t **>(self, ALL) + in(self, FROM), **const end = in<uint8_t **>(self, ALL) + in(self, TO); one < end; one++) {
            if (!*one) continue;
            for (uint32_t k = 0; k < 2; k++) {
                const uint8_t its = (*one)[k];
                if (!is_any || its < least[k]) least[k] = its;
                if (!is_any || its > most[k]) most[k] = its;
            }
            is_any = true;
        }
    if (is_any) {
        void *const ground = at<void *>(GROUND) ? at<void *>(GROUND) : called<void *>(0x494470);
        tell(0x4944d0, ground, (uint32_t)least[0], (uint32_t)least[1], (uint32_t)most[0], (uint32_t)most[1]);
    }
    for (Node *one; (one = held(in<Node *>(self, LISTED)));) {
        taken_out(one);
        destroyed(one);
    }
    tell(0x9454e0, one_of(SETS, 0x178, 0x947720), in(self, NUMBER));
    if (void *const shape = in<void *>(self, SHAPE))
        if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
    freed(in<void *>(self, ROOM));
    in(self, ROOM_MANY) = 0;
    for (uint32_t i = 0; i < sizeof(ROOMS) / sizeof(*ROOMS); i++) {
        void *&its = in<void *>(self, ROOMS[i]);
        if (its) freed(its);
        its = nullptr;
    }
    of(0x478360, self);
}

// ---- 0xb74ae0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void many_ended(void *all, uint32_t size, uint32_t ends) {   // (how many is kept before them)
    uint32_t *const room = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *room, ends);
    freed(room);
}
void __fastcall view_ended(uint8_t *self) {   // with all that it has made
    g_repeats_zzzzzg++;
    enum : uint32_t { OWN = 0x30, POOL_OF = 0x50, PARTS = 0x54, NAMES = 0x58, PARTS_MANY = 0x60, LINES = 0x64, FIRST = 0x68, SECOND = 0x6c, POINTS = 0xb0, ROOM = 0x2b4, SIZE = 0x1c, PART_BASE = 0xf2694c };
    struct Part { uint8_t is_own, unknown1[3]; void *its; uint32_t unknown8; };
    tables_set(self, {{0, 0xf9b60c}, {4, 0xf9b604}, {0x10, 0xf9b5f8}, {0x18, 0xf9b578}, {0x20, 0xf9b570}, {0x4c, 0xf9b56c}});
    for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) {
        const Part &part = in<const Part *>(self, PARTS)[i];
        if (part.is_own) deleted(part.its);
    }
    if (void *const lines = in<void *>(self, LINES)) {
        if (void *const all = in<void *>(lines, 8)) many_ended(all, SIZE, 0xb6b8f0);
        destroyed(lines);
    }
    if (void *const pool = in<void *>(self, POOL_OF)) {
        of(0xb75d10, pool);
        destroyed(pool);
    }
    deleted(in<void *>(self, FIRST));
    if (void *const second = in<void *>(self, SECOND)) ask(second, 4, 1u);
    deleted(in<void *>(self, OWN));
    called(0xb4af50);
    if (void *const room = in<void *>(self, ROOM)) freed(room);
    in(self, ROOM) = 0;
    in(self, 0xe0) = 0xf284e0;
    reference_ended(&in(self, 0xb8));
    if (void *const points = in<void *>(self, POINTS)) many_ended(points, SIZE, 0xb15310);
    in(self, POINTS) = 0;
    reference_ended(&in(self, 0x94));
    reference_ended(&in(self, 0x78));
    if (void *const parts = in<void *>(self, PARTS)) freed(parts);
    if (void *const names = in<void *>(self, NAMES)) freed(names);
    of(0x440ed0, self + 0x20);
    of(0x6835a0, self + 0x18);
    of(0x8fb110, self + 0x10);
    of(0xcd2b50, self + 4);
    in(self, 0) = PART_BASE;
}

// ---- 0xc55580 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall kinds_made(uint8_t is_on) {   // the lists that shaders wait in, one for each kind that has one; or let go of
    g_repeats_zzzzzg++;
    enum : uint32_t { ARE_MADE = 0x13e6cf8, KINDS = 0x13e6bb0 };
    const uint32_t MANY = 15;
    static const uint8_t WITH_LIST[] = {0, 1, 2, 7, 8, 10, 12, 11, 9};
    struct Kind { uint32_t kind; Node first, last; };
    static_assert(sizeof(Kind) == 0x1c);
    const auto told = [](uint32_t on) { ((void(__fastcall *)(uint32_t))0xc553e0)(on); };
    uint8_t &are_made = at<uint8_t>(ARE_MADE);
    if (!are_made == !is_on) __builtin_debugtrap();   // (asked for twice)
    if (is_on) {
        told(1);
        at<Kind **>(KINDS) = (Kind **)room_for_many(MANY * 4);
        memset(at<Kind **>(KINDS), 0, MANY * 4);
        for (uint32_t i = 0; i < sizeof(WITH_LIST); i++) {
            Kind *const kind = (Kind *)memory(sizeof(Kind));
            if (kind) *kind = {WITH_LIST[i], {&kind->last, nullptr, nullptr}, {nullptr, &kind->first, nullptr}};
            at<Kind **>(KINDS)[WITH_LIST[i]] = kind;
        }
    } else {
        for (uint32_t i = 0; i < MANY; i++)
            if (Kind *const kind = at<Kind **>(KINDS)[i]) destroyed(kind);
        freed(at<Kind **>(KINDS));
        told(0);
    }
    are_made = is_on != 0;
}

// ---- 0x6b1330 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall window_put(uint8_t *self, uint32_t how, uint8_t *other) {   // into another's own, or before or behind it
    g_repeats_zzzzzg++;
    enum How : uint32_t { BEFORE, AFTER, BESIDE_LAST, BESIDE_FIRST, LAST_IN, FIRST_IN, LAST_ABOVE, FIRST_ABOVE };
    enum : uint32_t { OWNER = 0x3c, PLACE = 0x40, OWN_FIRST = 0x4c, OWN_LAST = 0x5c, ABOVE_FIRST = 0x64, ABOVE_LAST = 0x74, FLAGS = 0x94 };
    enum : uint32_t { IS_PLACED = 1, IS_SHOWN = 2, IS_MADE_ANEW = 0x20, IS_ABOVE = 0x1000 };
    enum : uint32_t { TAKEN = 0x18, GIVEN = 0x1c, MOVED = 0x10, LISTENS = 0x1342708, LINE = 759 };
    typedef uint8_t(__fastcall * Report)(uint32_t, uint32_t, uint32_t, uint32_t);
    if (!other && ((Report)0x68f640)(0xf60978, LINE, 0xf6099c, 0xf609a8) == 1) __builtin_debugtrap();
    const auto owner_of = [](uint8_t *its) { return in<uint8_t *>(its, OWNER); };
    const auto place_of = [](uint8_t *its, uint32_t where) { return &in<Node>(its, where); };
    uint32_t &flags = in(self, FLAGS);
    uint8_t *const before = owner_of(self);
    Node *const place = place_of(self, PLACE);
    if (before) {
        ask(before, TAKEN, self);
        taken_out(place);
    }
    if (how <= FIRST_ABOVE) {
        const bool is_in = how >= LAST_IN;
        tell(0x6b0d50, self, is_in ? other : owner_of(other));
        const bool is_above = is_in ? how >= LAST_ABOVE : in(other, FLAGS) & IS_ABOVE;
        if (how == BEFORE) put_before(place_of(other, PLACE), place);
        else if (how == AFTER) put_after(place_of(other, PLACE), place);
        else {
            uint8_t *const owner = is_in ? other : owner_of(other);
            if (how & 1) put_after(in<Node *>(owner, is_above ? ABOVE_LAST : OWN_LAST), place);
            else put_before(in<Node *>(owner, is_above ? ABOVE_FIRST : OWN_FIRST), place);
        }
        flags = is_above ? flags | IS_ABOVE : flags & ~IS_ABOVE;
    }
    flags |= IS_PLACED;
    uint8_t *const owner = owner_of(self);
    if (before != owner && (flags & IS_MADE_ANEW || (owner && in(owner, FLAGS) & IS_MADE_ANEW))) {
        of(0x6ad600, self);
        ((void(__fastcall *)(void *, uint32_t, uint32_t, uint32_t))0x6af460)(nullptr, 0, 0, 0);
    }
    ask(self, MOVED);
    uint8_t *const now = owner_of(self);
    const bool is_shown = flags & IS_SHOWN;
    if (now && in(now, FLAGS) & IS_SHOWN) {
        if (!is_shown) of(0x6ae130, self);
    } else if (is_shown) of(0x6ae2f0, self);
    if (uint8_t *const last = owner_of(self)) ask(last, GIVEN, self);
    if (void *const listens = at<void *>(LISTENS)) tell(0xa1f860, listens, self);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc69190[] = {0x6a, 0xff, 0x68, 0x9e, 0x2b, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZG::RowAdded", 0xc69190, first_0xc69190, (&row_added), &g_repeats_zzzzzg);
static const uint8_t first_0xa54220[] = {0x6a, 0xff, 0x68, 0x07, 0x17, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZG::ColumnsMade", 0xa54220, first_0xa54220, (&columns_made), &g_repeats_zzzzzg);
static const uint8_t first_0x86d130[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x8b, 0x5d, 0x08, 0x56};
REWRITE("RepeatsZZZZZG::StageCome", 0x86d130, first_0x86d130, (&stage_come), &g_repeats_zzzzzg);
static const uint8_t first_0xc65490[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x8b, 0x4c, 0x24, 0x10, 0x83, 0x39, 0x08, 0x0f};
REWRITE("RepeatsZZZZZG::LineByKey", 0xc65490, first_0xc65490, (&line_by_key), &g_repeats_zzzzzg);
static const uint8_t first_0xa9d4a0[] = {0x6a, 0xff, 0x68, 0x94, 0x67, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZG::GroupShown", 0xa9d4a0, first_0xa9d4a0, (&group_shown), &g_repeats_zzzzzg);
static const uint8_t first_0x877cd0[] = {0x51, 0x53, 0x55, 0x8b, 0x6c, 0x24, 0x10, 0x8b, 0x9d, 0xcc, 0x00, 0x00, 0x00, 0x8b};
REWRITE("RepeatsZZZZZG::WatchedToo", 0x877cd0, first_0x877cd0, (&watched_too), &g_repeats_zzzzzg);
static const uint8_t first_0x53d8f0[] = {0x6a, 0xff, 0x68, 0x9b, 0xbe, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZG::CoatMoved", 0x53d8f0, first_0x53d8f0, (&coat_moved), &g_repeats_zzzzzg);
static const uint8_t first_0xcf09b0[] = {0x83, 0xec, 0x20, 0x53, 0x8b, 0x5c, 0x24, 0x2c, 0x55, 0x8b, 0x6c, 0x24, 0x34, 0x56};
REWRITE("RepeatsZZZZZG::MeshDrawn", 0xcf09b0, first_0xcf09b0, (&mesh_drawn), &g_repeats_zzzzzg);
static const uint8_t first_0x853dc0[] = {0x83, 0xec, 0x40, 0x55, 0x8b, 0xe9, 0x83, 0x7d, 0x14, 0x01, 0x56, 0x57, 0x89, 0x6c};
REWRITE("RepeatsZZZZZG::GroundDrawn", 0x853dc0, first_0x853dc0, (&ground_drawn), &g_repeats_zzzzzg);
static const uint8_t first_0x82b350[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x7c, 0xc1, 0xe8, 0x03, 0xa8, 0x01};
REWRITE("RepeatsZZZZZG::GroundUnder", 0x82b350, first_0x82b350, (&ground_under), &g_repeats_zzzzzg);
static const uint8_t first_0x937b20[] = {0x83, 0xec, 0x2c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x18, 0xb8, 0x56, 0x55};
REWRITE("RepeatsZZZZZG::MadeSimpler", 0x937b20, first_0x937b20, (&made_simpler), &g_repeats_zzzzzg);
static const uint8_t first_0x90dc10[] = {0x6a, 0xff, 0x68, 0xf0, 0x90, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZG::SquaresEnded", 0x90dc10, first_0x90dc10, (&squares_ended), &g_repeats_zzzzzg);
static const uint8_t first_0xb74ae0[] = {0x6a, 0xff, 0x68, 0x51, 0x78, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZG::ViewEnded", 0xb74ae0, first_0xb74ae0, (&view_ended), &g_repeats_zzzzzg);
static const uint8_t first_0xc55580[] = {0xa0, 0xf8, 0x6c, 0x3e, 0x01, 0x53, 0x33, 0xdb, 0x3a, 0xcb, 0x0f, 0x84, 0x24, 0x02};
REWRITE("RepeatsZZZZZG::KindsMade", 0xc55580, first_0xc55580, (&kinds_made), &g_repeats_zzzzzg);
static const uint8_t first_0x6b1330[] = {0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x14, 0x85, 0xff, 0x8b, 0xf1, 0x75, 0x1e, 0x68};
REWRITE("RepeatsZZZZZG::WindowPut", 0x6b1330, first_0x6b1330, (&window_put), &g_repeats_zzzzzg);
