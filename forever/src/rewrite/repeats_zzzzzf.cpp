// More of the same kind: a building's plan shown, litter's own kind found, surfaces that a model has, a building bought, shaders and their kinds found again,
// what a peep's model lacks said, a plan from the land, where an entrance may join a ride, a train's flight, objects read back by their names.
#include "drawn_together.h"
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzf;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
struct Listed { Listed *next, *prev; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)
uint8_t *world_loaded() {
    uint8_t *const world = called<uint8_t *>(0x40a090);
    if (!(world[0x2c] & 1)) of(0x800860, world);
    return world;
}
struct Land {   // the squares of a park
    uint8_t unknown[4], wide, high, unknown6[0x1e];
    uint8_t *squares;
    enum : uint32_t { SQUARE = 0x18, FLAGS = 0x12 };
    uint8_t flags(int32_t x, int32_t z) const { return squares[(wide * z + x) * SQUARE + FLAGS]; }
};
static_assert(sizeof(Land) == 0x28);

// ---- 0x72e1e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall plan_of(uint8_t *self, uint8_t *thing, uint8_t is_whole, uint8_t given) {   // of a thing, taken in hand; if it has a place in the list, it is referred to from here on
    g_repeats_zzzzzf++;
    enum : uint32_t { PLAN = 0x1306444, HAS_PARTS = 0x40, ACROSS = 0x88, ALONG = 0x89, WHOLE = 0xd0, NOT_WHOLE = 0xd1, REFERS = 0xd4, PLACE = 0xe8, PICTURES = 0xf4, MANY = 4, ALL = 0x10ef72c };
    enum : uint32_t { LISTED_WHOLE = 0x20, LISTED = 0x1c };
    struct Links { Links *next, *prev; } &place = in<Links>(self, PLACE);
    const auto is_linked = [&place] { return place.prev && place.next && place.next->prev == &place && place.prev->next == &place; };
    const auto plan = [thing] { return thing[HAS_PARTS] ? part_in(thing, PLAN) : nullptr; };
    of(0x72d2d0, self);
    tell(0x71bfe0, called<void *>(0x40a010), (uint32_t)self[ACROSS], (uint32_t)self[ALONG]);
    if (uint8_t *const its = plan()) {
        tell(0x72cde0, self, of(0x736010, its));
        tell(0x729040, self, of(0x736060, its));
        tell(0x72df40, self, of(0x7371c0, its));
        for (uint32_t i = 0; i < MANY; i++) {
            const uint32_t &picture = in(self, PICTURES + i * 4);
            if (picture == ~0u) continue;
            const uint32_t from = of(0x735fd0, its);
            ((void(__fastcall *)(uint32_t, uint32_t))0x42e720)(picture, from ? from + 0x1b0 : 0);
        }
    }
    if (is_linked()) {
        place.next->prev = place.prev;
        place.prev->next = place.next;
    }
    place.next = place.prev = nullptr;
    if (is_whole) {
        ask(thing, LISTED_WHOLE, &place);
        self[NOT_WHOLE] = given;
        if (uint8_t *const its = plan()) tell(0x736a90, its, 0u);
    } else {
        ask(thing, LISTED, &place);
        self[WHOLE] = given;
    }
    if (is_linked()) {
        forget(self + REFERS);
        refer(self + REFERS, of<uint8_t *>(0x805700, thing));
        tell(0x72e420, self, (uint32_t)is_whole);
        return;
    }
    Links *const all = at<Links *>(ALL);
    place.next = all->next;
    all->next->prev = &place;
    place.prev = all;
    all->next = &place;
}

// ---- 0x79d4f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall litter_of(uint32_t kind) {   // by its name; if it is not there, all of them are asked for, and it is looked for once more
    g_repeats_zzzzzf++;
    enum : uint32_t { NAMES = 0xf6fc78, ALL = 0xf6fd6c, ITS = 0xcc };
    const char *const all_named = (const char *)ALL;
    void *const things = called<void *>(0x8839b0);
    const auto found = [=] {
        const char *const its_name = at<const char *>(NAMES + kind * 4);
        const Text name(its_name ? wide_text(its_name) : no_wide_text());
        const Text all(wide_text(all_named));
        return tell<void *>(0x661660, things, &all, &name);
    };
    void *its = found();
    if (!its) {
        tell(0x881f60, things, wide_text(all_named));
        its = found();
    }
    return its ? in(its, ITS) : 0;
}

// ---- 0x867c80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall surfaces_drawn(uint8_t *self, int32_t which, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {   // of all of a shape's models, each with its own surface of that name; false if there is none
    g_repeats_zzzzzf++;
    enum : uint32_t { NAMES = 8, SHAPE = 0xc, MODELS = 0x18, IS_LAYERED = 0x800, WITH_SURFACES = 3 };
    enum : uint32_t { NAMED = 4, MANY = 0xc };
    struct Shape { uint32_t flags, unknown[4]; int32_t many; uint32_t **parts; };
    const auto shape = [self] { return in<Shape *>(self, SHAPE); };
    void *const names = self + NAMES;
    if (shape()->many <= 0) return false;
    const auto named = [names](Text &to, int32_t surface, int32_t model) { ask(names, NAMED, &to, surface, model); };
    Text name;
    named(name, which, 0);
    for (int32_t i = 0; i < shape()->many; i++) {
        if (*shape()->parts[i] != WITH_SURFACES) return i > 0;
        int32_t surface = which;
        if (i > 0)
            for (int32_t j = 0; j < ask<int32_t>(names, MANY, i); j++) {
                Text its;
                named(its, j, i);
                if (!is_same(its, name)) continue;
                surface = j;
                break;
            }
        if (!tell<uint8_t>(0xcc7200, tell<void *>(0x40c380, at<void *>(POOL), in(self, MODELS + i * 4)), surface, b, c, d, a)) return i > 0;
        if (!(shape()->flags & IS_LAYERED)) break;
    }
    return true;
}

// ---- 0x72c280 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall building_bought(uint8_t *self, uint32_t given) {   // put where it is shown, if it may stand there and there is the money
    g_repeats_zzzzzf++;
    enum : uint32_t { IS_PUT = 0x8c, ACROSS = 0x88, ALONG = 0x89, MONEY = 0x58, PARK_FLAGS = 0x68, IS_FREE = 1, PRICE = 0x40, SQUARES = 0x1310ef8, LISTED = 0x12f56d4, IS_HEARD = 0x10edcb8, BUILDING = 3 };
    enum : uint32_t { MESSAGE = 0xf6a694, PICTURE = 0x182b294 };
    if (self[IS_PUT]) return false;
    if (!of<uint8_t>(0x7295e0, self)) {
        box_says(new_box(PICTURE), (const char *)MESSAGE);
        return false;
    }
    const uint32_t price = ask(self, PRICE);
    const int32_t whole_price = of(0x727380, self) + price;
    uint8_t *const park = the_park();
    if (whole_price > 0 && in<int32_t>(park, MONEY) < whole_price && !(park[PARK_FLAGS] & IS_FREE)) {
        of(0x6bdf10, the_park());
        return false;
    }
    of(0x727550, self);
    uint32_t place[4];
    tell(0x726930, self, place);
    if (tell<uint8_t>(0x6bce00, the_park(), price, (uint32_t)BUILDING, 0u, 0u)) {
        const uint32_t x = self[ACROSS], z = self[ALONG];
        tell(0x874cf0, at<void *>(SQUARES), x, z, x + 1, z + 1);
        if (at<uint32_t>(LISTED))
            if (void *const all = of<void *>(0x7261f0, at<void *>(LISTED))) tell(0x717c80, all, self);
        if (at<uint32_t>(IS_HEARD)) tell(0x726ea0, self, given);
        ask(self, 0, 1u);
    }
    ((void(__fastcall *)(int32_t, uint32_t *))0x6c34e0)(whole_price, place);
    return true;
}

// ---- 0xc4d7a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct ShaderKey { uint16_t version, feature, source, unknown6, entry, first, second, many; const uint8_t *more; };
static_assert(sizeof(ShaderKey) == 0x14 && offsetof(ShaderKey, more) == 0x10);
void *__thiscall shader_of(uint8_t *self, const ShaderKey *key) {   // made the first time that it is asked for; those that come out the same are one
    g_repeats_zzzzzf++;
    enum : uint32_t { MAKER = 8, SOURCES = 0x28, TEXTS = 0x38, ENTRIES = 0x48, MANY = 0x5c, ALL = 0x68, KNOWN = 0x7c, NEWEST = 0xc8, VERSIONS = 0x10f306c, VERSIONS_MANY = 5, MAKE = 0x1c, NAMED = 0x24 };
    uint32_t &many = in(self, MANY);
    const auto all = [self] { return in<uint8_t **>(self, ALL); };
    if (const uint16_t *const known = tell<const uint16_t *>(0xc47500, self + KNOWN, key)) return all()[*known];
    uint32_t version = 0;
    if (!tell<uint8_t>(0xc48370, self, (uint32_t)key->feature)) {
        const int32_t newest = in<int32_t>(self, NEWEST);
        int32_t which = key->version;
        if (which > newest) return nullptr;
        if (!which) which = newest < VERSIONS_MANY ? newest : (int32_t)VERSIONS_MANY;
        if (!which) return nullptr;
        version = at<uint32_t>(VERSIONS + which * 4);
    }
    Text how;
    tell(0xc4c570, self, &how, key, version);
    uint8_t *const made = ask<uint8_t *>(in<void *>(self, MAKER), MAKE, self, version, &how, in<uint32_t *>(self, TEXTS)[key->first], in<uint32_t *>(self, TEXTS)[key->second], in<uint32_t *>(self, ENTRIES)[key->entry], in<uint32_t *>(self, SOURCES)[key->source]);
    uint32_t which = 0;
    if (made) {
        const auto is_one = [made](uint8_t *other) {
            return tell<uint8_t>(0xc46ce0, made, other) && in<uint16_t>(made, 0x2c) == in<uint16_t>(other, 0x2c) && in<uint16_t>(made, 0x2e) == in<uint16_t>(other, 0x2e) && tell<uint8_t>(0xc46970, made + NAMED, other + NAMED);
        };
        const uint32_t end = many;
        for (which = 1; which < end; which++)
            if (is_one(all()[which])) break;
        if (which == end) {
            tell(0xc48db0, &many, many + 1);
            all()[many] = made;
            many++;
        } else ask(made, 0, 1u);
    }
    ShaderKey kept = *key;
    uint8_t *const more = (uint8_t *)room_for_many(key->many);
    memcpy(more, key->more, key->many);
    kept.more = more;
    const uint32_t its = which;
    tell(0xc47380, self + KNOWN, &kept, &its);
    of(0xc484a0, self);
    of(0xc48640, self);
    return all()[which];
}

// ---- 0x7bfff0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall lacks_said(uint8_t *self, Block *to) {   // what of a peep's model is not found, line by line; true if it has it all
    g_repeats_zzzzzf++;
    enum : uint32_t { FIXED_LACKS = 0xf71b10, OPTIONAL_LACKS = 0xf71adc, PRINTED = 0xddcdb5 };
    const uint32_t KINDS = 2, LODS = 3;
    struct Parts { uint8_t fixed, needed, unknown[2]; uint32_t *all; };
    static const char *const NAMES[KINDS] = {"Main", "SwimSuit"};
    static const uint32_t WHERE[KINDS] = {0x1c, 0x38};
    bool is_whole = true;
    tell(0x40a6e0, to, "");
    for (uint32_t kind = 0; kind < KINDS; kind++)
        for (uint32_t lod = 0; lod < LODS; lod++) {
            const Parts &its = in<Parts>(self, WHERE[kind] + lod * sizeof(Parts));
            char line[0x400];
            for (int32_t i = 0; i < its.fixed; i++) {
                if (its.all[i]) continue;
                is_whole = false;
                ((int(__cdecl *)(char *, uint32_t, uint32_t, const char *, int32_t))PRINTED)(line, FIXED_LACKS, lod, NAMES[kind], i);
                add_letters(*to, line);
            }
            int32_t many = 0;
            for (int32_t i = 0; i < self[0xf]; i++) many += its.all[its.fixed + i] != 0;
            if (many >= its.needed) continue;
            const int32_t lacks = its.needed - many;
            is_whole = false;
            ((int(__cdecl *)(char *, uint32_t, uint32_t, int32_t, const char *, const char *))PRINTED)(line, OPTIONAL_LACKS, lod, lacks, NAMES[kind], lacks > 1 ? "s" : "");
            add_letters(*to, line);
        }
    return is_whole;
}

// ---- 0x7ae350 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Plan { uint32_t table; uint8_t x, z, wide, high; uint8_t *is_there; uint32_t unknown; };
Plan *plan_of_land() {   // of the squares that are marked, no larger than it must be, the last row first
    g_repeats_zzzzzf++;
    enum : uint32_t { WORLD = 0x1311650, LAND = 0x54, IS_LOADED = 0x2c, MARKED = 0x10, HEARD = 0x1306c98 };
    const uint32_t SIZE = 90;
    const auto loaded = [] {
        uint8_t *const world = at<uint8_t *>(WORLD);
        if (!(world[IS_LOADED] & 1)) of(0x800860, world);
        return world;
    };
    if (!at<uint32_t>(WORLD)) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        loaded();
        tell(0x8d41b0, at<void *>(WORLD), SIZE, SIZE);
    }
    const Land &land = *in<Land *>(loaded(), LAND);
    uint8_t from_x = land.wide, from_z = land.high, to_x = 0, to_z = 0;
    for (uint8_t z = 0; z < land.high; z++)
        for (uint8_t x = 0; x < land.wide; x++) {
            if (!(land.flags(x, z) & MARKED)) continue;
            if (x < from_x) from_x = x;
            if (z < from_z) from_z = z;
            if (x > to_x) to_x = x;
            if (z > to_z) to_z = z;
        }
    if (from_x > to_x || from_z > to_z) return nullptr;
    Plan *const plan = (Plan *)memory(sizeof(Plan));
    if (plan) {
        *plan = {0xf71508, 0, 0, 0, 0, nullptr, 0};
        at<uint8_t *>(HEARD)[4] = 1;
    }
    const uint8_t wide = to_x - from_x + 1, high = to_z - from_z + 1;
    plan->x = from_x, plan->z = from_z, plan->wide = wide, plan->high = high;
    tell(0x671ab0, &plan->is_there, (uint32_t)wide * high);
    for (uint32_t z = 0; z < high; z++)
        for (uint32_t x = 0; x < wide; x++) plan->is_there[plan->wide * (to_z - from_z - z) + x] = land.flags(from_x + x, from_z + z) >> 4 & 1;
    return plan;
}

// ---- 0x80b260 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Area { int32_t x, z, x_to, z_to, y; uint32_t unknown; };
struct Beside : Area { uint8_t sides, unknown19[0xf], is_on_path; };
static_assert(offsetof(Beside, sides) == 0x18 && offsetof(Beside, is_on_path) == 0x28);
uint8_t __thiscall may_join(const Beside *self, int32_t x, int32_t z, int32_t *y, uint32_t way, uint32_t *to_way, void *shape, uint8_t sides, uint8_t *is_joined, uint8_t needs_path) {   // whether a shape at that place stands beside this, and on which side
    g_repeats_zzzzzf++;
    enum Way : uint32_t { EAST, NORTH, WEST, SOUTH };
    enum Side : uint8_t { ON_EAST = 1, ON_NORTH = 2, ON_WEST = 4, ON_SOUTH = 8 };
    enum : uint8_t { ITS_WEST = 1, ITS_SOUTH = 2, ITS_EAST = 4, ITS_NORTH = 8 };   // (which of its own sides may be joined)
    enum : uint32_t { LAND = 0x54, IS_PATH = 2 };
    bool is_found = false, joined = false;
    uint32_t its_way = 0;
    int32_t its_y = 0;
    const auto found = [&](Way on, Side side) {
        joined = joined || sides & side;
        its_y = self->y, its_way = on;
        is_found = true;
        return joined;
    };
    const auto put_there = [&](Area &its, uint32_t how) {
        tell(0x8439b0, &its, shape);
        its.x_to += x - its.x, its.x = x;
        its.z_to += z - its.z, its.z = z;
        its.y = 0;
        tell(0x843d10, &its, way, how);
    };
    const auto look = [&] {
        Area its;
        put_there(its, 0);
        if (its.z_to >= self->z && its.z <= self->z_to) {
            if (self->sides & ITS_WEST && its.x_to == self->x - 1 && found(WEST, ON_WEST)) return;
            if (self->sides & ITS_EAST && its.x == self->x_to + 1 && found(EAST, ON_EAST)) return;
        }
        put_there(its, 1);
        if (its.x_to >= self->x && its.x <= self->x_to) {
            if (self->sides & ITS_NORTH && its.z_to == self->z - 1 && found(NORTH, ON_NORTH)) return;
            if (self->sides & ITS_SOUTH && its.z == self->z_to + 1) found(SOUTH, ON_SOUTH);
        }
    };
    look();
    if (!is_found) return false;
    if (self->is_on_path && needs_path) {   // (the square that it opens to)
        const int32_t to_x = its_way == EAST ? x + 1 : its_way == WEST ? x - 1 : x, to_z = its_way == NORTH ? z - 1 : its_way == SOUTH ? z + 1 : z;
        const Land &land = *in<Land *>(world_loaded(), LAND);
        if (to_x < 0 || to_x >= land.wide || to_z < 0 || to_z >= land.high || !(land.flags(to_x, to_z) & IS_PATH)) return false;
    }
    *y = its_y, *to_way = its_way, *is_joined = joined;
    return true;
}

// ---- 0x5d0a00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall opposite_made(uint8_t *self, void *track) {   // of a piece that has one, by its name; its ends are taken from this one's or found
    g_repeats_zzzzzf++;
    enum : uint32_t { PIECE = 8, FLAGS = 0x18, HAS_MORE = 0x400000, VERSION = 0xe4, OPPOSITE = 0x170 };
    enum : uint32_t { KIND = 0x1c, IS_BACK = 0x20, X = 0x24, Z = 0x28, Y = 0x2c, HOW = 0x30, FIRST = 0x34, LAST = 0x3c, SIZE = 0xe0 };
    void *const piece = in<void *>(self, PIECE);
    if (!piece || !(in(piece, FLAGS) & HAS_MORE) || in<int32_t>(piece, VERSION) < 3) return nullptr;
    const char *const *const its = in<const char *const *>(piece, OPPOSITE);
    if (!its) return nullptr;
    const Text name(*its ? wide_text(*its) : no_wide_text());
    struct Opposite {
        uint32_t words[7];
        Opposite(const Text &name, uint8_t *self) {
            const Bytes narrow(name.block);
            Source from;
            void *const there = tell<void *>(0xbd14b0, self, &from);
            tell(0x5bfe80, this, &narrow, there, 1u);
        }
        ~Opposite() { of(0xbd1880, this); }
    } found(name, self);
    static const uint32_t ENDS[] = {FIRST, LAST};
    uint8_t *made = nullptr;
    if (void *const room = memory(SIZE)) made = tell<uint8_t *>(0x5d08a0, room, (uint32_t)self[IS_BACK], &found, in(self, KIND), in(self, X), in(self, Z), in(self, Y), (uint32_t)self[HOW], 0u, 0u, 0u, 0u);
    for (const uint32_t end : ENDS)
        if (void *const next = in<void *>(self, end)) {
            const uint32_t opposite = of(0x5c6e30, next);
            in(made, end) = opposite;
            if (opposite) made[end + 4] = self[end + 4];
        }
    for (const uint32_t end : ENDS)
        if (!in(made, end)) {
            const uint32_t there = tell(0x59af70, track, in(self, X), in(self, Z), in(self, Y), (uint32_t)(end == FIRST), &found, in(self, KIND), (uint32_t)self[HOW], 0u, 0u, made + end + 4);
            in(made, end) = there;
        }
    return made;
}

// ---- 0x6857f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall is_allowed(uint8_t *self, void *known) {   // a design: whether the game has all that it needs. Asked once; what is known of its file is kept
    g_repeats_zzzzzf++;
    enum : uint32_t { NEEDS = 0xd4, NEEDS_MANY = 0xd8, FILE = 0xe0, IS_ASKED = 0xe4, IS_SO = 0xe5, IS_LISTED = 0xe6, PACKS_KNOWN = 0x130ac24, PACKS = 0x130ac28 };
    struct Need { uint32_t unknown[6]; int32_t pack; };
    struct Known { uint32_t unknown[3], packs; int32_t kind; uint8_t is_not, is_known; };
    struct Info { uint32_t flags, made[2], read[2], written[2], volume, size_high, size, more[3]; };
    static_assert(sizeof(Need) == 0x1c && sizeof(Info) == 0x34 && offsetof(Known, is_known) == 0x15);
    const auto packs = [] {
        if (!at<uint8_t>(PACKS_KNOWN)) of(0x80a7f0, (void *)PACKS);
        return at<uint32_t>(PACKS);
    };
    uint8_t &is_so = self[IS_SO];
    if (self[IS_ASKED]) return is_so;
    self[IS_ASKED] = 1;
    if (self[IS_LISTED]) {
        is_so = 1;
        for (int32_t i = 0; i < in<int32_t>(self, NEEDS_MANY); i++) {
            const uint32_t has = packs();
            const int32_t pack = in<Need *>(self, NEEDS)[i].pack;
            if (pack != -1 && (pack >= 2 || !(has >> (pack & 0x1f) & 1))) is_so = 0;
        }
        return is_so;
    }
    Block &file = in<Block>(self, FILE);
    uint32_t size = 0, written = 0;
    {
        enum : uint32_t { SHARED = 1, IF_THERE = 3, PLAIN = 0x80 };
        void *const opened = at<void *(__stdcall *)(const char *, uint32_t, uint32_t, void *, uint32_t, uint32_t, void *)>(0xf26120)(letters_of(file), 0, SHARED, nullptr, IF_THERE, PLAIN, nullptr);
        Info info;
        if (at<int32_t(__stdcall *)(void *, Info *)>(0xf26124)(opened, &info)) size = info.size, written = info.written[0];
        at<int32_t(__stdcall *)(void *)>(0xf26144)(opened);
    }
    Known &its = *tell<Known *>(0x456140, known, &file, size, written);
    if (!its.is_known) {
        const int32_t kind = ((int32_t(__fastcall *)(Block *, uint32_t *, int32_t *, uint8_t *))0x802330)(&file, &its.packs, &its.kind, &its.is_not);
        is_so = kind >= 0 && kind <= 1;
        its.is_known = 1;
        return is_so;
    }
    is_so = !(its.packs & ~packs());
    if (is_so) is_so = its.kind < 2;
    if (its.is_not) is_so = 0;
    return is_so;
}

// ---- 0x8424d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall flight_changed(uint8_t *self, void *flown) {   // what is flown from now on; if nothing, all that it was is let go
    g_repeats_zzzzzf++;
    enum : uint32_t { FLOWN = 0xd0, IS_ON = 0xd4, TIME = 0xd8, COUNT = 0xdc, LIGHT = 0xe0, CAMERA = 0xf8, WHERE = 0x10c, DISPLAY = 0x118, DISPLAY_WAS = 0x11c, DISPLAY_HOW = 0x120, WINDOW = 0x124 };
    enum : uint32_t { CAR = 0x130b5c8, LIGHTS = 0x1310f90, DISPLAYS = 0x10f07c0, DISPLAYS_HOW = 0x10f087c, WINDOWS = 0x12f83f0 };
    if (flown) {
        if (!in(self, WINDOW)) {
            void *const room = memory(0x270);
            void *const window = room ? tell<void *>(0x8417f0, room, 0u, 0u) : nullptr;
            in<void *>(self, WINDOW) = window;
            tell(0x6b1330, window, 6u, at<uint32_t>(WINDOWS));
            of(0x6b0990, in<void *>(self, WINDOW));
        }
    } else {
        const auto refers_to_none = [self](uint32_t where) {
            forget(self + where);
            refer(self + where, of<uint8_t *>(0x805700, nullptr));
        };
        if (has_object(self + CAMERA + 4)) {
            if (uint8_t *const car = part_of(self + CAMERA + 4, CAR)) ask(car, 0, 1u);
            refers_to_none(CAMERA);
        }
        if (has_object(self + LIGHT + 4)) {
            of(0x880f60, part_of(self + LIGHT + 4, LIGHTS));
            refers_to_none(LIGHT);
        }
        in(self, COUNT) = 0;
        for (uint32_t i = 0; i < 3; i++) in(self, WHERE + i * 4) = 0;
        self[IS_ON] = 0;
        in(self, TIME) = 0;
        const int32_t display = in<int32_t>(self, DISPLAY);
        if (display != -1) {
            at<uint32_t>(DISPLAYS + display * 4) = in(self, DISPLAY_WAS);
            at<uint32_t>(DISPLAYS_HOW + display * 4) = in(self, DISPLAY_HOW);
        }
    }
    in<void *>(self, FLOWN) = flown;
}

// ---- a list of objects read back, of a kind that is named ----
struct Saved {   // what is read from: a part of it at a time
    uint32_t unknown;
    int32_t at, first, end;
    uint32_t more;
    uint8_t held[1];
    void read(void *to, int32_t size) {
        if (at >= first && at + size <= end) {
            memcpy(to, held + (at - first), size);
            at += size;
        } else tell(0x809210, this, to, size);
    }
};
static_assert(offsetof(Saved, held) == 0x14);
struct SavedName {   // (no more than that many letters of it)
    char letters[0x100];
    explicit SavedName(Saved *from) {
        const uint32_t MOST = 0xfe;
        uint16_t length;
        from->read(&length, 2);
        const uint32_t kept = length < 0xff ? length : MOST;
        from->read(letters, kept);
        if (length >= 0xff) from->at += length - MOST;
        letters[kept] = 0;
    }
};
template <class F> void objects_read(void **list, Saved *from, F maker) {   // each by its own kind, or kept as it is if that is not known
    struct Head { uint32_t a, b, unknown[2]; char kind[0x170]; char name[0x84]; } head;
    static_assert(offsetof(Head, name) == 0x180);
    int32_t many;
    from->read(&many, 4);
    tell(0x7fb620, list, many);
    for (int32_t i = 0; i < many; i++) {
        ((void(__fastcall *)(Saved *, Head *))0x806610)(from, &head);
        void *const its = maker(head.kind);
        uint32_t made;
        if (its) made = ask(its, 4, head.name, head.a, head.b, from);
        else {
            void *const room = memory(0xc);
            made = room ? tell(0x806960, room, head.a, head.b, from) : 0;
        }
        ((uint32_t *)list[0])[i] = made;
    }
}
struct Objects { uint8_t *kind; void *all; uint32_t many; };
// ---- 0x7fc100 ----------------------------------------------------------------------------------------------------
Objects *__thiscall objects_of_map(Objects *self, Saved *from, uint8_t *kinds) {
    g_repeats_zzzzzf++;
    enum : uint32_t { KINDS = 8, LAST = 0x14 };
    self->all = nullptr, self->many = 0;
    const SavedName name(from);
    const char *const letters = name.letters;
    uint32_t which;
    const bool is_there = ((uint8_t(__fastcall *)(const char *const *, uint32_t, uint32_t, uint32_t *, uint32_t *))0x7fb900)(&letters, in(kinds, 0), in(kinds, LAST), &which, &which) != 0;
    uint8_t **const there = is_there ? in<uint8_t **>(kinds, KINDS) + which : nullptr;
    self->kind = there ? *there : nullptr;
    objects_read(&self->all, from, [self](const char *its) { return self->kind ? tell<void *>(0x808800, self->kind, its) : nullptr; });
    return self;
}
// ---- 0x8015a0 ----------------------------------------------------------------------------------------------------
Objects *__thiscall objects_of(Objects *self, Saved *from, const char *wanted) {   // (none if they are of another kind)
    g_repeats_zzzzzf++;
    enum : uint32_t { IS_READY = 4, MADE = 0x38, MAKERS = 0x1c };
    self->all = nullptr, self->many = 0;
    const SavedName name(from);
    self->kind = of<uint8_t *>(0x8061c0, (void *)name.letters);
    if (wanted && ((int(__cdecl *)(const char *, const char *))0xde22df)(name.letters, wanted)) self->kind = nullptr;
    else if (self->kind && !self->kind[IS_READY])   // (one is made, that all may be ready for it)
        if (void *const one = in<void *(__stdcall *)(uint32_t, uint32_t)>(self->kind, MADE)(1, 0)) ask(one, 0, 1u);
    objects_read(&self->all, from, [self](const char *its) { return self->kind ? tell<void *>(0x808800, self->kind + MAKERS, its) : nullptr; });
    return self;
}

// ---- 0x5ba900 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __stdcall piece_drawn(uint8_t *self, uint32_t) {   // its first model, where it stands
    g_repeats_zzzzzf++;
    enum : uint32_t { HANDLE = 0x58, PLACE = 0x68, IS_PLACED = 0x6c, MODELS = 0x54, SHAPES = 0x18, STANDS = 0xf0, STEPS = 0x10f2fa0, WAY = 0x130bb34 };
    enum : uint32_t { MESH = 0, PICTURE = 3 };
    struct Matrix { float cells[16]; };
    struct Mesh { uint32_t unknown[8]; int32_t many; uint32_t unknown24; uint8_t **looks; };
    struct Shape { uint32_t kind, unknown4; Mesh *mesh; uint32_t unknown_c[2]; void *picture; };
    const Shape &shape = **in<const Shape **>(*in<void **>(of<void *>(0x846ae0, self), MODELS), SHAPES);
    if (!self[IS_PLACED]) {
        void *const thing = in<void *>(in<void *>(self, HANDLE), 0xc);
        in(self, PLACE) = thing ? of(0x41b040, thing) : 0;
        self[IS_PLACED] = 1;
    }
    const Matrix stands = in<Matrix>(in<void *>(self, PLACE), STANDS);
    void *const device = at<void *>(DEVICE);
    if (shape.kind == PICTURE) {
        float colour[4];
        tell(0x402c40, colour, 1.0f, 0.0f, 0.0f, 1.0f);
        ((void(__fastcall *)(void *, const Matrix *, float *))0xcccc70)(shape.picture, &stands, colour);
    } else if (shape.kind == MESH) {
        const Mesh *const mesh = shape.mesh;
        void *const drawer = tell<void *>(0xcec560, called<void *>(0xcec500), mesh, 0u, (void *)STEPS);
        const int32_t many = mesh->many;
        for (int32_t i = 0; i < many; i++) {
            const uint32_t look = in(mesh->looks[i], 0x14), one = 1, two = 1, red = 0xffff0000, way = at<uint32_t>(WAY);
            uint32_t state[8];
            const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
            const uint32_t begun = tell(0x5bab50, state, &look, &one, &two, &red, u, u, u, u, u, u, u, u, u, u, u, u);
            ask(device, 0xac, way, begun);
            tell(0xceff50, drawer, &stands, i);
        }
    }
    return true;
}

// ---- 0x93c6f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall jets_said(uint8_t *self) {   // what they do, written over the picture
    g_repeats_zzzzzf++;
    enum : uint32_t { IS_SHOWN = 0x1103b9c, HOW = 0x10, SHOWS = 1, IS_WIBBLING = 2, ALL = 0x14, MODE = 0x30, KIND = 0x34, JET = 8 };
    static const uint32_t KINDS[] = {0xf7e12c, 0xf7e108, 0xf7e0e8, 0xf7e0c8, 0xf7e0a4, 0xf7e084, 0xf7e064, 0xf7e044, 0xf7defc, 0xf7defc, 0xf7defc, 0xf7e020, 0xf7dffc, 0xf7dfd8, 0xf7dfb0, 0xf7df7c, 0xf7df58, 0xf7df34, 0xf7df10};
    const uint32_t NO_KIND = 0xf7defc, KINDS_MANY = sizeof(KINDS) / sizeof(*KINDS);
    if (!at<uint32_t>(IS_SHOWN) || !(self[HOW] & SHOWS)) return;
    int32_t line = 2, across = 50;
    const auto said = [&](auto... what) { ((void(__cdecl *)(int32_t, int32_t, ...))0x496c60)(line++, across, what...); };
    said("WaterJetManager:");
    said("Wibble: %s", self[HOW] & IS_WIBBLING ? "On" : "Off");
    int32_t many = 0;
    for (Listed *one = or_none(in<Listed *>(self, ALL)); one; one = or_none(one->next)) many++;
    said("Num WaterJets: %d", many);
    const uint32_t mode = in(self, MODE), kind = in(self, KIND);
    said(mode == 0 ? "RenderMode_Normal" : mode == 1 ? "RenderMode_WireFrame" : "<Unknown render mode>");
    said((const char *)(kind < KINDS_MANY ? KINDS[kind] : NO_KIND));
    across = 90, line = 2;
    if (Listed *const first = or_none(in<Listed *>(self, ALL))) tell(0x939870, in<void *>(first, JET), &across, &line);
}

// ---- 0x858970 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall batch_drawn(uint8_t *its) {   // and then it is empty
    g_repeats_zzzzzf++;
    enum : uint32_t { ALL = 0x74, MANY = 0x80, CORNERS = 0x84, INDICES = 0x88 };
    struct Placed { uint32_t model, mesh; };
    const auto all = [its] { return in<const Placed *>(its, ALL); };
    uint16_t *next = nullptr;
    drawn_together(
        in(its, CORNERS), in(its, INDICES), in<int32_t>(its, MANY),
        [&](int32_t i, uint32_t *to) {
            const ModelOf model(all()[i].model, all()[i].mesh);
            model.ready();
            model.put(to);
            return model.mesh;
        },
        [&](int32_t i, uint16_t *start, uint16_t before) {
            if (!i) next = start;
            const Mesh *const mesh = ModelOf(all()[i].model, all()[i].mesh).mesh;
            in_order(mesh, mesh->triangles, next, before);
            return mesh;
        });
    in(its, MANY) = in(its, CORNERS) = in(its, INDICES) = 0;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x72e1e0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0xe2, 0xf0, 0xff, 0xff};
REWRITE("RepeatsZZZZZF::PlanOf", 0x72e1e0, first_0x72e1e0, (&plan_of), &g_repeats_zzzzzf);
static const uint8_t first_0x79d4f0[] = {0x6a, 0xff, 0x68, 0xd7, 0x55, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZF::LitterOf", 0x79d4f0, first_0x79d4f0, (&litter_of), &g_repeats_zzzzzf);
static const uint8_t first_0x867c80[] = {0x6a, 0xff, 0x68, 0xa0, 0x1d, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZF::SurfacesDrawn", 0x867c80, first_0x867c80, (&surfaces_drawn), &g_repeats_zzzzzf);
static const uint8_t first_0x72c280[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd4, 0xc4, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZF::BuildingBought", 0x72c280, first_0x72c280, (&building_bought), &g_repeats_zzzzzf);
static const uint8_t first_0xc4d7a0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xa8, 0x1b, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZF::ShaderOf", 0xc4d7a0, first_0xc4d7a0, (&shader_of), &g_repeats_zzzzzf);
static const uint8_t first_0x7bfff0[] = {0x81, 0xec, 0x1c, 0x08, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x53, 0x55, 0x56};
REWRITE("RepeatsZZZZZF::LacksSaid", 0x7bfff0, first_0x7bfff0, (&lacks_said), &g_repeats_zzzzzf);
static const uint8_t first_0x7ae350[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8b, 0x0d, 0x50, 0x16, 0x31, 0x01, 0x6a, 0xff};
REWRITE("RepeatsZZZZZF::PlanOfLand", 0x7ae350, first_0x7ae350, (&plan_of_land), &g_repeats_zzzzzf);
static const uint8_t first_0x80b260[] = {0x83, 0xec, 0x1c, 0x53, 0x8b, 0x5c, 0x24, 0x38, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x53};
REWRITE("RepeatsZZZZZF::MayJoin", 0x80b260, first_0x80b260, (&may_join), &g_repeats_zzzzzf);
static const uint8_t first_0x5d0a00[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x96, 0x56, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZF::OppositeMade", 0x5d0a00, first_0x5d0a00, (&opposite_made), &g_repeats_zzzzzf);
static const uint8_t first_0x6857f0[] = {0x83, 0xec, 0x3c, 0x55, 0x8b, 0xe9, 0x8a, 0x85, 0xe4, 0x00, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZZZF::IsAllowed", 0x6857f0, first_0x6857f0, (&is_allowed), &g_repeats_zzzzzf);
static const uint8_t first_0x8424d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xcb, 0x0b, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZF::FlightChanged", 0x8424d0, first_0x8424d0, (&flight_changed), &g_repeats_zzzzzf);
static const uint8_t first_0x7fc100[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x6c, 0xb2, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZF::ObjectsOfMap", 0x7fc100, first_0x7fc100, (&objects_of_map), &g_repeats_zzzzzf);
static const uint8_t first_0x8015a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xdc, 0xbd, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZF::ObjectsOf", 0x8015a0, first_0x8015a0, (&objects_of), &g_repeats_zzzzzf);
static const uint8_t first_0x5ba900[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZF::PieceDrawn", 0x5ba900, first_0x5ba900, (&piece_drawn), &g_repeats_zzzzzf);
static const uint8_t first_0x93c6f0[] = {0xa1, 0x9c, 0x3b, 0x10, 0x01, 0x83, 0xec, 0x08, 0x85, 0xc0, 0x56, 0x8b, 0xf1, 0x0f};
REWRITE("RepeatsZZZZZF::JetsSaid", 0x93c6f0, first_0x93c6f0, (&jets_said), &g_repeats_zzzzzf);
static const uint8_t first_0x858970[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x1c, 0x8b, 0x8e, 0x84, 0x00};
REWRITE("RepeatsZZZZZF::BatchDrawn", 0x858970, first_0x858970, (&batch_drawn), &g_repeats_zzzzzf);
