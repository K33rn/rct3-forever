// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the ground's squares drawn in
// four, what is drawn with which material, tracks that may join, files of nine kinds, a library's functions found, and some windows.
#include "game_text.h"
#include "in_place_call.h"
#include "interfaces.h"
#include "language_text.h"

namespace {

volatile long g_repeats_c;
using Block = TextBlock *;
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void gone(void *what) { ((void(__cdecl *)(void *))0xbce000)(what); }
void deleted(void *one) {
    if (one) ask(one, 0, 1u);
}
// a part of an object itself (what part_of finds by a holder)
uint8_t *part_in(uint8_t *object, uint32_t id) {
    uint8_t *handle[4] = {nullptr, nullptr, nullptr, object};
    uint8_t *holder = (uint8_t *)handle;
    return part_of(&holder, id);
}
Block copied(const Block &from) {
    Block copy;
    tell(0xbd01c0, &copy, (const void *)&from);
    return copy;
}

// ---- names ---------------------------------------------------------------------------------------------------------------------
Block *__fastcall start_named(Block *to, uint32_t when) {
    g_repeats_c++;
    static const char *const NAMES[] = {"ChallengeSetupDialog_StartConditionTimeAfterGameStart", "ChallengeSetupDialog_StartConditionTimeAfterAchievedApprentice",
                                        "ChallengeSetupDialog_StartConditionTimeAfterAchievedEntrepreneur", "ChallengeSetupDialog_StartConditionTimeAfterAchievedTycoon"};
    if (when > 3) return *to = wide_text("ERROR: Unknown start condition"), to;
    const GameTextRef name(NAMES[when]);
    *to = wide_or_none(name.chars);
    return to;
}
// what stands between an animal's names: one of many in Spanish, nothing in some languages, "the" in the others
Block *__thiscall middle_name(void *, Block *to) {
    g_repeats_c++;
    static const char *const NOTHING[] = {"German", "Swedish", "BrazilianPortuguese", "Dutch"};
    const Text now(language());
    if (same_text(now.block, "Spanish")) {
        const int32_t which = ((int32_t(__cdecl *)())0x4751e0)() % *(const int32_t *)0x1106d24;
        *to = wide_or_none((*(const uint16_t *const *const *)0x1106d38)[which]);
    } else if (any_of(now.block, NOTHING)) *to = wide_text("");
    else {
        const GameTextRef name("AnimalMiddleNameThe");
        *to = wide_or_none(name.chars);
    }
    return to;
}
// someone's own words (as they were typed, "#ME#" for their name) made theirs when they say something else than they did
void __thiscall own_words_set(uint8_t *self, Block words) {
    g_repeats_c++;
    const auto put_for = [](Block &text, const Block &old, const Block &other) { ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&text, &old, &other); };
    Text said(words);
    {
        const Text ours(wide_text("%ME%")), typed(wide_text("#ME#"));
        put_for(said.block, typed.block, ours.block);
    }
    Block &own = field<Block>(self, 0x1b0);
    Text now(own);
    ++now.block->holders;
    if (void *const person = field<void *>(self, 0x200)) {
        const Text name(wide_or_none(field<const uint16_t *>(person, 8))), ours(wide_text("%ME%"));
        put_for(now.block, ours.block, name.block);
    }
    if (!tell<int32_t>(0xbce970, &now.block, &said.block)) return;
    if (said.block != own) {
        let_go(own);
        own = said.block;
        ++own->holders;
    }
    Node *const link = (Node *)(self + 0x3c8);
    if (link->prev && link->next && link->next->prev == link && link->prev->next == link) {
        link->next->prev = link->prev;
        link->prev->next = link->next;
        link->next = link->prev = nullptr;
    }
    tell(0x412ef0, *(void **)0x1103a88, self, 1u);
}

// ---- parts told ----------------------------------------------------------------------------------------------------------------
void *__fastcall one_of_two(uint8_t *self) {
    g_repeats_c++;
    if (void *const first = kept_part<0x1310f90>(self + 0x1ec)) return first;
    return kept_part<0x1310f90>(self + 0x1d0);
}
// a cell and all those one way of it, then all those the other way
template <class F> void both_ways(uint8_t *self, F f) {
    for (const uint32_t way : (const uint32_t[]){0x124, 0x140})
        for (uint8_t *one = kept_part<0x1342680>(self + way); one; one = kept_part<0x1342680>(one + way)) f(one);
    f(self);
}
void __thiscall row_told(uint8_t *self, uint32_t what) {
    g_repeats_c++;
    both_ways(self, [what](uint8_t *one) { tell(0xa12cf0, one, what); });
}
void __fastcall row_seen_to(uint8_t *self) {
    g_repeats_c++;
    both_ways(self, [](uint8_t *one) { tell(0xa13070, one); });
}
void __fastcall four_told(uint8_t *self) {
    g_repeats_c++;
    for (uint32_t at = 0x60; at <= 0xb4; at += 0x1c) tell(0xad78f0, kept_part<0x13ce450>(self + at), field(self, 0x44));
}
void __fastcall train_let_out(uint8_t *self) {
    g_repeats_c++;
    tell(0x52fa60, self);
    const auto train = [self] { return kept_part<0x12f54e0>(self + 0x364); };
    if (train() && field(tell<void *>(0x59acc0, train()), 0x6f4)) tell(0x59c270, train(), 0u, 0u);
}
// whoever is kept looked for again, when there is a first of the group
void __fastcall kept_again(uint8_t *self) {
    g_repeats_c++;
    void *const group = self + 0x54;
    if (!kept_part<0x130bbec>(self + 4) || !part_of(group, 0x1306444)) return;
    const Node *const first = field<const Node *>(part_of(group, 0x1306444), 0x44);
    if (first->next && first->value) kept_part<0x130bbec>(self + 4);
}
void __fastcall pair_window_ended(uint8_t *self) {
    g_repeats_c++;
    field(self, 0) = 0xf76978, field(self, 4) = 0xf76964;
    for (const uint32_t at : (const uint32_t[]){0x120, 0x134})
        if (uint8_t *const person = part_of(self + at, 0x130bbec)) tell(0x82fc00, kept_part<0x130b5c8>(person + 0x98), 0u);
    tell(0x40f730, self + 0x130);
    tell(0x40f730, self + 0x11c);
    tell(0x5f7b70, self);
}
// a window shown for someone else, or for nobody
void __thiscall shown_for(uint8_t *self, void *who) {
    g_repeats_c++;
    const auto now = [self] { return kept_part<0x1310f90>(self + 0x18); };
    if (now()) tell(0x880f60, now());
    kept_anew(self + 0x14, 0xf3815c, who, 0x532a80);
    if (now()) tell(0x8826f0, now(), 1u);
    if (!self[0x4c]) tell(0x83f800, field<void *>(self, 0xfffffffc), now() ? field(now(), 0xcc) : 0, 0u);
    if (now()) tell(0x6455c0, field<void *>(self, 0xac), field(now(), 0xcc));
}

// ---- the ground ----------------------------------------------------------------------------------------------------------------
struct Corner { float x, y, z, w; };
struct Vertex { uint32_t place[3], normal[3], picture[2]; };
static_assert(sizeof(Vertex) == 32);
// a square of the ground's vertices put in the list for how it is drawn: whole when all of it is, or in four, each by itself
void __thiscall square_drawn(uint8_t *self, Vertex **plain, Vertex **edged, Vertex **covered, void *shape) {
    g_repeats_c++;
    struct alignas(16) Places {
        Corner at[9];   // (the four corners, the middles of the sides between 0-2, 1-3, 0-1 and 2-3 as the game has them, the middle)
        Places() { for (Corner &c : at) c.w = 3.4028234663852886e38f; }
    } places, normals;
    uint32_t x = 0, z = 0;
    if (const uint8_t *const cell = field<const uint8_t *>(self, 0x38)) x = cell[0x88], z = cell[0x89];
    else if (void *const other = field<void *>(self, 0x3c)) x = field(other, 0xc), z = field(other, 0x10);
    uint8_t *const land = singleton<uint8_t *>(0x40a090);
    if (!(land[0x2c] & 1)) tell(0x800860, land);
    ask(shape, 0x2c, (Corner *)places.at, x, z);
    ask(shape, 0x30, (Corner *)normals.at, x, z);
    float pictures[4][2];
    const auto drawn = [&](Vertex **to, const uint8_t (&corners)[4]) {
        for (uint32_t i = 0; i < 4; i++) {
            Vertex &v = (*to)[i];
            const uint32_t *const place = (const uint32_t *)&places.at[corners[i]], *const normal = (const uint32_t *)&normals.at[corners[i]];
            for (uint32_t k = 0; k < 3; k++) v.place[k] = place[k], v.normal[k] = normal[k];
            for (uint32_t k = 0; k < 2; k++) v.picture[k] = ((const uint32_t *)pictures[i])[k];
        }
        *to += 4;
    };
    static const uint8_t WHOLE[4] = {0, 1, 2, 3}, QUARTERS[4][4] = {{0, 6, 4, 8}, {6, 1, 8, 5}, {4, 8, 2, 7}, {8, 5, 7, 3}};
    typedef void(__fastcall * Pictures)(float(*)[2], uint16_t);
    const uint16_t how = field<uint16_t>(self, 0x32);
    if (self[0x34]) return ((Pictures)0x727bb0)(pictures, how), drawn(covered, WHOLE);
    if (how % 0x1111 == 0 && how <= 0x7777) return ((Pictures)0x727cc0)(pictures, how), drawn(how <= 0x3333 ? plain : edged, WHOLE);
    typedef void(__fastcall * Middles)(Corner *, Corner *, Corner *, Corner *, Corner *, Corner *);
    Corner *const p = places.at, *const n = normals.at;
    ((Middles)0x727de0)(p, p + 4, p + 5, p + 6, p + 7, p + 8);
    ((Middles)0x727ea0)(n, n + 4, n + 5, n + 6, n + 7, n + 8);
    for (uint32_t k = 0; k < 4; k++) {
        ((void(__fastcall *)(float(*)[2], uint16_t, uint32_t))0x727d30)(pictures, field<uint16_t>(self, 0x32), k);
        drawn((field<uint16_t>(self, 0x32) >> (4 * k) & 7) < 4 ? plain : edged, QUARTERS[k]);
    }
}

// ---- what is drawn -------------------------------------------------------------------------------------------------------------
struct Drawn { uint32_t word0; void *picture; uint32_t word8, kind, word10; const void *with; };
// two lists of things drawn on a device: the material each needs is set first (its picture's, made here when it has none yet)
void __fastcall all_drawn(uint8_t *self, uint32_t what) {
    g_repeats_c++;
    void *const device = *(void **)0x13d0db8;
    const uint8_t NOTHING = 0;   // (a material's settings are given by address: fourteen or fifteen of them as they are)
    uint32_t material[16];
    ask(device, 0xb8, 0u, what);
    const auto set = [&](uint32_t shader, void *made) {
        ask(device, 0xac, *(void **)(uintptr_t)shader, made);
        tell(0xcd6480, (void *)0x1400318);
    };
    const auto drawn_all = [&](uint32_t count, uint32_t items, uint32_t draw) {
        for (int32_t i = 0; i < field<int32_t>(self, count); i++) {
            Drawn *const one = field<Drawn **>(self, items)[i];
            void **own = nullptr;
            const void *n = &NOTHING, *with = one->with;
            if (one->kind == 0) {
                typedef void *(__thiscall * Plain)(void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *,
                                                  const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *);
                set(0x130bba4, ((Plain)0x8534a0)(material, &with, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n));
            } else if (one->kind <= 2) {
                const auto picture = [one] { return one->picture ? one->picture : *(void **)0x1310e60; };
                void *known = tell<void *>(0xcc1a20, picture());
                if (!known) {
                    void *const kind = ((void *(__fastcall *)(uint32_t))0xce1390)(one->kind == 1 ? 3 : 4);
                    void *const room = memory(4);
                    own = room ? tell<void **>(0xcc1f30, room, picture(), kind, 0u, 0u, 0u, 0u) : nullptr;
                    known = *own;
                }
                uint8_t *const frames = tell<uint8_t *>(0xcc1c60, known);
                void ***const first = field<uint16_t>(frames, 0x30) ? *field<void ****>(frames, 0x34) : nullptr;
                const void *const shown = **first;
                typedef void *(__thiscall * Pictured)(void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *,
                                                     const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *);
                set(one->kind == 1 ? 0x130bab0 : 0x130bb88, ((Pictured)0x85b290)(material, &shown, &with, n, n, n, n, n, n, n, n, n, n, n, n, n, n));
            }
            tell(draw, one);
            if (own) tell(0xcc2090, own), gone(own);
        }
    };
    drawn_all(0x44, 0x48, 0xccbbf0);
    drawn_all(0x38, 0x3c, 0xccc250);
}

// ---- tracks that join ----------------------------------------------------------------------------------------------------------
// whether two ends of paths and the like may be joined: a function for each two kinds (the lower kind first, but kind 3 before all)
bool joined(void *self, uint8_t *a, uint32_t kind_a, uint8_t side_a, uint8_t *b, uint32_t kind_b, uint8_t side_b) {
    static const uint32_t BY_KINDS[6][6] = {{0, 0x71d0a0, 0x71d0f0, 0, 0x71d140, 0x71d190},          {0, 0x71d1e0, 0x71d250, 0, 0x71d520, 0x71d590},
                                            {0, 0, 0x71d2c0, 0, 0x71d670, 0x71d600},                 {0x71ea30, 0x71ea70, 0x71eae0, 0x71cfa0, 0x71eb50, 0x71ebc0},
                                            {0, 0, 0, 0, 0x71d330, 0x71d3d0},                        {0, 0, 0, 0, 0, 0x71d480}};
    if (kind_a == 0 && kind_b == 0) return field(a, 0xa4) == field(b, 0xa4);
    const bool turned = !BY_KINDS[kind_a][kind_b];
    const uint32_t by = turned ? BY_KINDS[kind_b][kind_a] : BY_KINDS[kind_a][kind_b];
    uint8_t *const first = turned ? b : a, *const second = turned ? a : b;
    const uint8_t side = turned ? side_b : side_a;
    if (kind_a >= 4 && kind_b >= 4) return tell<uint8_t>(by, self, first, second, side, 1u);
    return tell<uint8_t>(by, self, first, second, side);
}
// what of a place joins this at a side of it, if anything
uint8_t *__thiscall joins_there(void *self, uint8_t *mine, void *place, uint8_t side) {
    g_repeats_c++;
    if (!place) return nullptr;
    uint8_t **there;
    const int32_t count = tell<int32_t>(0x72f060, place, (uint8_t ***)&there);
    const auto kind_of = [](uint8_t *one) { return ask<uint32_t>(one, 0x30); };
    const auto on = [](const uint8_t *one, uint8_t side) { return one[0xd0] == side || one[0xd1] == side; };
    const uint8_t across = side ^ 1;
    for (int32_t i = 0; i < count; i++) {
        uint8_t *const one = there[i];
        const uint8_t what = one[0x8b];
        if (what > 2) continue;
        uint8_t *const other = what == 2 ? part_in(one, 0x13063a0) : what == 1 ? part_in(one, 0x130638c) : one;
        if (!on(mine, side) || (what == 2 && !on(other, across))) continue;
        uint32_t my_kind, its_kind = 3;
        if (what == 1) {
            its_kind = kind_of(other);
            if (its_kind > 5 || its_kind == 3) continue;
        }
        my_kind = kind_of(mine);
        if (my_kind > 5) continue;
        if (what == 2 && (its_kind = kind_of(other)) > 5) continue;
        if (what == 2 ? joined(self, mine, my_kind, side, other, its_kind, across) : joined(self, other, its_kind, across, mine, my_kind, side)) return other;
    }
    return nullptr;
}

// ---- files ---------------------------------------------------------------------------------------------------------------------
// what a line of a list stands for read from its file: a kind of thing by its name, and what of it is wanted
bool __fastcall line_read(uint8_t *self) {
    g_repeats_c++;
    static const struct { uint32_t named, at, step, last; } KINDS[] = {
        {0x4a1df0, 0xc0, 0x4a1800, 0xbb5130}, {0x4a2090, 0xdc, 0, 0}, {0x4a2db0, 0xf8, 0x4a1840, 0xbb4280}, {0x4a25d0, 0x130, 0x4a1880, 0xbb5160}, {0x4a2b10, 0x168, 0x4a18b0, 0xbb5190},
        {0x4a2330, 0x114, 0, 0},              {0x4a2870, 0x14c, 0, 0}, {0x4a3050, 0x184, 0, 0},             {0x4a32f0, 0x1a0, 0, 0}};
    uint32_t file[13], reference[7];
    {
        const Text name(copied(field<Block>(self, 0xb4)));
        tell(0x496610, singleton(0x496040), (uint32_t *)file, &name.block);
    }
    uint32_t &found = field(self, 0x1bc);
    found = 0;
    const uint32_t kind = field(self, 0xbc) - 1;
    if (kind <= 8) {
        const auto &how = KINDS[kind];
        {
            const Text name(copied(field<Block>(self, 0xb8)));
            tell(0xbd14e0, self + how.at, tell<void *>(how.named, (uint32_t *)reference, &name.block, (uint32_t *)file, 1u));
            tell(0xbd1880, (uint32_t *)reference);
        }
        if (how.step) {
            if (tell(how.step, self)) {
                found = tell(how.last, tell<void *>(how.step, self));
                if (kind == 0 || kind == 2) found = tell(0xbb3e70, (void *)(uintptr_t)found);
            }
        } else if (void **const thing = field<void **>(self, how.at + 8))
            found = kind == 1 || kind == 5 ? tell(0xbb3e70, *thing) : (uint32_t)(uintptr_t)*thing;
    }
    const bool there = found != 0;
    tell(0xbd99e0, (uint32_t *)file);
    return there;
}
// the four folders things are looked for in
uint32_t *__fastcall folders_made(uint32_t *self) {
    g_repeats_c++;
    const uint32_t EACH = 0x4a36e0;
    static const char *const FOLDERS[] = {"Style", "Tracks\\Coasters", "Tracks\\TrackedRides", "Enclosures\\Fences"};
    self[1] = 0xf2e7a4, self[0] = 0xf30900, self[2] = 0xf308fc;
    tell(0xbe79b0, self + 3, EACH, 0u);
    self[6] = (uint32_t)(uintptr_t)no_wide_text();
    tell(0xbe79b0, self + 7, EACH, 0u);
    for (const char *const &folder : FOLDERS) {
        const char *const start = singleton<const char *>(0xc03a80);
        const Text here(start ? wide_text(start) : no_wide_text());
        Text whole;
        void *const path = tell<void *>(0x403be0, (void *)&here.block, &whole.block, folder);
        tell(0x4a49b0, self, path, (uint32_t)(&folder == FOLDERS));
    }
    return self;
}
// a library's functions found by name, once it is there
void __fastcall library_found(uint8_t *self) {
    g_repeats_c++;
    static const char *const NAMES[] = {"MMT_Initialize",      "MMT_DeInitialize", "MMT_NetUpdate",
                                        "MMT_FlushImpressionCache", "MMT_GetZoneHeaders", "MMT_GetInventoryElementHandle",
                                        "MMT_GetCurrentCrexForInventoryElement", "MMT_GetNextCrexForInventoryElement", "MMT_UpdateInventoryElement",
                                        "MMT_GetCrex",         "MMT_GetStatus",    "MMT_CancelRequest",
                                        "MMT_GetBinaryData",   "MMT_ShareSession", "MMT_JoinSession",
                                        "MMT_LeaveSession",    "MMT_GetID",        "MMT_GetName",
                                        "MMT_GetType",         "MMT_GetSize",      "MMT_GetVersion"};
    void *const &library = field<void *>(self, 0x888);
    if (library) return;
    field<void *>(self, 0x888) = (*(void *(__stdcall *const *)(const char *))0xf260d0)("m4d.dll");
    if (library)
        for (uint32_t i = 0; i < 21; i++) ((void *volatile *)0x1106de4)[i] = (*(void *(__stdcall *const *)(void *, const char *))0xf260d4)(library, NAMES[i]);
    ((void(__cdecl *)(uint32_t, uint32_t))0xdde54d)(*(const uint32_t *)0x10f2f6c, 0x30300);
}
void *__stdcall file_part_made(uint32_t kind) {
    g_repeats_c++;
    static const struct { uint32_t size, make; } PARTS[] = {{0x24, 0x9680e0}, {0x20, 0x974060}, {0x24, 0x9685d0}, {0x90, 0x968570}, {0x24, 0x96c470}, {0x24, 0x97ad80}, {0xb0, 0x97ab70},
                                                            {0, 0},           {0x24, 0x969b40}, {0x58, 0x969af0}, {0x24, 0x968de0}, {0x38, 0x968d90}, {0x20, 0x970c60}};
    if (kind > 12 || kind == 7) return nullptr;
    void *const room = memory(PARTS[kind].size);
    return room ? tell<void *>(PARTS[kind].make, room) : nullptr;
}
void __thiscall turned_and_shown(uint8_t *self, uint32_t first, const uint32_t *turn, const uint32_t *shown, uint8_t how, uint32_t last) {
    g_repeats_c++;
    tell(0x4bb920, self, first, last);
    self[0x2e8] = 1;
    for (uint32_t i = 0; i < 16; i++) field(self, 0x2f0 + i * 4) = *(const volatile uint32_t *)(turn + i);
    for (uint32_t i = 0; i < 16; i++) field(self, 0x330 + i * 4) = *(const volatile uint32_t *)(shown + i);
    self[0x370] = how;
}

// ---- a kind of thing that is saved, and a window's ending ------------------------------------------------------------------------
// a way point, and (once) what of it is saved: each field's name, what it is, how large and where
uint8_t *__thiscall way_point_made(uint8_t *self, uint8_t *maker, uint32_t whose) {
    g_repeats_c++;
    const uint32_t OWN = 0x13068f4, ONE = 0x3f800000, FLOAT = 0xf27b18, NUMBER = 0xf28db0, REFERENCE = 0xf294f8;
    static const struct { uint32_t name, type; uint8_t size, at; uint32_t table; } FIELDS[] = {
        {0xf2e8c0, 0xf3a7f8, 0, 0x48, 0xf3a7e4}, {0xf6d40c, 0xf29454, 12, 0x60, 0xf29440}, {0xf372a4, FLOAT, 4, 0x70, 0xf27b04},     {0xf327d8, FLOAT, 4, 0x74, 0xf27b04},     {0xf33780, FLOAT, 4, 0x78, 0xf27b04},
        {0xf6d404, NUMBER, 4, 0x7c, 0xf28d2c},   {0xf6d3f8, FLOAT, 4, 0x80, 0xf27b04},     {0xf6d3ec, FLOAT, 4, 0x84, 0xf27b04},     {0xf6d3e0, REFERENCE, 8, 0xa8, 0xf31ea0}, {0xf6d3d4, REFERENCE, 8, 0xbc, 0xf31ea0},
        {0xf6d3c8, REFERENCE, 8, 0xd0, 0xf31ea0}, {0xf6d3bc, NUMBER, 4, 0x90, 0xf28d2c},    {0xf6d3b0, NUMBER, 4, 0x94, 0xf28d2c},    {0xf6d3a4, NUMBER, 4, 0x98, 0xf28d2c},    {0xf6d398, FLOAT, 4, 0x9c, 0xf27b04},
        {0xf6d38c, FLOAT, 4, 0xa0, 0xf27b04},    {0xf6d380, FLOAT, 4, 0xa4, 0xf27b04}};
    const bool own = !maker;
    tell(0x7e4ce0, self, maker ? maker : *(uint8_t **)(uintptr_t)OWN, whose);
    field(self, 0) = 0xf6d424, field(self, 4) = 0xf6d420, field(self, 0x40) = 0xf6d418;
    tell(0x7e50e0, self + 0x48);
    field(self, 0x6c) = 0x7f7fffff;
    field(self, 0x88) = field(self, 0x8c) = 0;
    for (const uint32_t at : (const uint32_t[]){0x78, 0x9c, 0xa0, 0xa4}) field(self, at) = ONE;
    for (uint32_t at = 0xa8; at <= 0xd0; at += 0x14) in_place::reference_null((uint32_t *)(self + at));
    if (own) maker = *(uint8_t **)(uintptr_t)OWN;
    if (!maker[4]) {
        uint32_t kind[5];
        tell(0xbecc10, maker, tell(0xbeca40, (uint32_t *)kind, 0x1306904u, 0u));
        tell(0xbec5e0, (uint32_t *)kind);
        if (uint8_t *const saved = part_in(maker, 0x130ac18))
            for (const auto &f : FIELDS) {
                void *const one = memory(0x2c);
                if (one) tell(0x8088c0, one, f.name, f.type, (uint32_t)f.size, (uint32_t)f.at), field(one, 0) = f.table;
                tell(0x8087e0, saved + 0x1c, one);
            }
    }
    if (own) (*(uint8_t **)(uintptr_t)OWN)[4] = 1;
    return self;
}
void __fastcall design_window_ended(uint8_t *self) {
    g_repeats_c++;
    static const struct { uint16_t at; uint32_t table; } TABLES[] = {{0, 0xf35f98}, {4, 0xf35f80}, {0xd4, 0xf35f54}, {0xf4, 0xf35f3c}, {0xf8, 0xf35f34}, {0x100, 0xf35f30}, {0x104, 0xf35f2c}, {0x114, 0xf35f24},
                                                                     {0x124, 0xf35f18}, {0x128, 0xf35f10}, {0x12c, 0xf35f08}, {0x130, 0xf35ef8}, {0x134, 0xf35ef4}, {0x13c, 0xf35ef0}, {0x140, 0xf35ee8}};
    for (const auto &t : TABLES) field(self, t.at) = t.table;
    void *const &track = field<void *>(self, 0x5d0);
    void *const list = field<void *>(self, 0x5cc);
    field(self, 0x144) = 0;
    if (list) tell(0x5b56c0, list, 0u);
    if (field(self, 0x7f8) != ~0u) tell(0x44a690, *(void **)0x1106cf8, field(self, 0x7f8)), field(self, 0x7f8) = ~0u;
    (*(uint8_t **)0x1103b6c)[0x66a] = 0;
    if (field(self, 0x614)) tell(0x4f6200, self, 0u);
    if (track) {
        tell(0x59c9d0, track, 0u);
        void *const t = track;
        self[0x804] = 1;
        tell(0x59da80, t, self + 0x13c);
    }
    uint8_t *const view = field<uint8_t *>(self, 0x148);
    view[0x3b2] = view[0x3b3] = 0;
    void *const options = *(void **)0x1103c58;
    *(uint32_t *)0x12f4fe4 = 0;
    if (options) *(uint8_t *)0x12f4fe0 = field(options, 0x2dc) >> 1 & 1, field(options, 0x2dc) = 0;
    field(field<void *>(self, 0x14c), 0x84) = 0;
    if (track) {
        tell(0x59ab70, track, self + 0x130);
        tell(0x8450f0, field<uint8_t *>(self, 0x5d0) + 0x40, 0u);
    }
    ((void(__fastcall *)(uint32_t))0x827790)(0);
    const auto all = [self](uint32_t from, uint32_t to) { for (uint32_t at = from; at <= to; at += 4) deleted(field<void *>(self, at)); };
    all(0x154, 0x1c8), all(0x1d8, 0x1ec), all(0x1f4, 0x1fc), all(0x204, 0x20c), all(0x5b8, 0x5bc), all(0x1cc, 0x1d0);
    if (void *const last = field<void *>(self, 0x5d8)) ask(last, 4, 1u);
    deleted(field<void *>(self, 0x148)), deleted(field<void *>(self, 0x65c));
    if (void *const cars = field<void *>(self, 0x740)) tell(0x5a0000, cars), gone(cars);
    tell(0x4f1df0, self);
    deleted(field<void *>(self, 0x5c0));
    tell(0xafd100, *(void **)0x13ce668, field(self, 0x808));
    deleted(field<void *>(self, 0x150));
    void *const &light = *(void **)0x1313c88;
    tell(0x8e4070, light);
    field(light, 0x20) = 0, field<uint8_t>(light, 0x24) = 0;
    if (field(self, 0x5c8)) {
        const uint8_t *const *const world = *(const uint8_t *const **)0x1342708;
        if (world && *world && (*world)[0xa4] && field(*(void **)0x12f4618, 4) < 1000)
            if (void *const room = memory(0x2ec)) tell(0x6377d0, room, 0u, field(self, 0x5c8));
    }
    for (uint32_t at = 0x598; at >= 0x218; at -= 0x20) tell(0x6af760, self + at);
    tell(0x4b85c0, self + 0x134), tell(0x440f50, self + 0x114), tell(0x440ed0, self + 0x104), tell(0xcd2b50, self + 0xf8), tell(0x6b0150, self + 0xd4);
    tell(0x6b0ea0, self);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6c4b30[] = {0x6a, 0xff, 0x68, 0xf7, 0x09, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsC::StartNamed", 0x6c4b30, first_0x6c4b30, (&start_named), &g_repeats_c);
static const uint8_t first_0xb3a1a0[] = {0x6a, 0xff, 0x68, 0x59, 0x3a, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsC::MiddleName", 0xb3a1a0, first_0xb3a1a0, (&middle_name), &g_repeats_c);
static const uint8_t first_0x7cd6e0[] = {0x6a, 0xff, 0x68, 0x1c, 0x82, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsC::OwnWordsSet", 0x7cd6e0, first_0x7cd6e0, (&own_words_set), &g_repeats_c);
static const uint8_t first_0x4aa3e0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x00, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsC::OneOfTwo", 0x4aa3e0, first_0x4aa3e0, (&one_of_two), &g_repeats_c);
static const uint8_t first_0xa12ee0[] = {0x53, 0x55, 0x8b, 0xe9, 0x8a, 0x85, 0x38, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x57};
REWRITE("RepeatsC::RowTold", 0xa12ee0, first_0xa12ee0, (&row_told), &g_repeats_c);
static const uint8_t first_0xa131c0[] = {0x53, 0x55, 0x8b, 0xe9, 0x8a, 0x85, 0x38, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x57};
REWRITE("RepeatsC::RowSeenTo", 0xa131c0, first_0xa131c0, (&row_seen_to), &g_repeats_c);
static const uint8_t first_0xad86a0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x74, 0x84, 0xc0, 0x57, 0xb3, 0x01, 0x75, 0x39};
REWRITE("RepeatsC::FourTold", 0xad86a0, first_0xad86a0, (&four_told), &g_repeats_c);
static const uint8_t first_0x5a7fa0[] = {0x56, 0x57, 0x8b, 0xf1, 0xe8, 0xb7, 0x7a, 0xf8, 0xff, 0x8a, 0x86, 0x78, 0x03, 0x00};
REWRITE("RepeatsC::TrainLetOut", 0x5a7fa0, first_0x5a7fa0, (&train_let_out), &g_repeats_c);
static const uint8_t first_0x558da0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x18, 0x84, 0xc0, 0x75, 0x3a, 0x8b, 0x47, 0x04};
REWRITE("RepeatsC::KeptAgain", 0x558da0, first_0x558da0, (&kept_again), &g_repeats_c);
static const uint8_t first_0x825bd0[] = {0x6a, 0xff, 0x68, 0x04, 0xef, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsC::PairWindowEnded", 0x825bd0, first_0x825bd0, (&pair_window_ended), &g_repeats_c);
static const uint8_t first_0x663cf0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xb8, 0x6a, 0xe3, 0x00, 0x50};
REWRITE("RepeatsC::ShownFor", 0x663cf0, first_0x663cf0, (&shown_for), &g_repeats_c);
static const uint8_t first_0x72a4d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsC::SquareDrawn", 0x72a4d0, first_0x72a4d0, (&square_drawn), &g_repeats_c);
static const uint8_t first_0xccce30[] = {0x6a, 0xff, 0x68, 0x88, 0x6a, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsC::AllDrawn", 0xccce30, first_0xccce30, (&all_drawn), &g_repeats_c);
static const uint8_t first_0x7227f0[] = {0x83, 0xec, 0x10, 0x57, 0x8b, 0xf9, 0x8b, 0x4c, 0x24, 0x1c, 0x85, 0xc9, 0x75, 0x09};
REWRITE("RepeatsC::JoinsThere", 0x7227f0, first_0x7227f0, (&joins_there), &g_repeats_c);
static const uint8_t first_0x4a3820[] = {0x6a, 0xff, 0x68, 0x90, 0x08, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsC::LineRead", 0x4a3820, first_0x4a3820, (&line_read), &g_repeats_c);
static const uint8_t first_0x4a5a40[] = {0x6a, 0xff, 0x68, 0x15, 0x0c, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsC::FoldersMade", 0x4a5a40, first_0x4a5a40, (&folders_made), &g_repeats_c);
static const uint8_t first_0x45df00[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x88, 0x08, 0x00, 0x00, 0x85, 0xc0, 0x0f, 0x85, 0xbe};
REWRITE("RepeatsC::LibraryFound", 0x45df00, first_0x45df00, (&library_found), &g_repeats_c);
static const uint8_t first_0x970650[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xf4, 0xbe, 0xe6, 0x00, 0x50};
REWRITE("RepeatsC::FilePartMade", 0x970650, first_0x970650, (&file_part_made), &g_repeats_c);
static const uint8_t first_0x4bb990[] = {0x8b, 0x44, 0x24, 0x14, 0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x08, 0x50, 0x51, 0x8b};
REWRITE("RepeatsC::TurnedAndShown", 0x4bb990, first_0x4bb990, (&turned_and_shown), &g_repeats_c);
static const uint8_t first_0x7753d0[] = {0x6a, 0xff, 0x68, 0xf0, 0x17, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsC::WayPointMade", 0x7753d0, first_0x7753d0, (&way_point_made), &g_repeats_c);
static const uint8_t first_0x4f78f0[] = {0x6a, 0xff, 0x68, 0x46, 0x79, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsC::DesignWindowEnded", 0x4f78f0, first_0x4f78f0, (&design_window_ended), &g_repeats_c);
