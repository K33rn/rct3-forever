// More of the same kind: the parts of guests' bodies, what a thing looks like and some windows ended, a park begun once its land is there, water
// that spreads to the squares beside, a cache of textures written, files gone through by a pattern.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzv;

enum : uint32_t { LAND = 0x1311650, GROUND = 0x54, STYLES = 0x12f8084 };

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void ended_with(void *thing, uint32_t ender) {
    if (!thing) return;
    of(ender, thing);
    destroyed(thing);
}
void each_ended(uint32_t *all, uint32_t size, uint32_t ender) {   // (how many there are stands before them)
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, all[-1], ender);
    freed(all - 1);
}
void *ground() {   // the land's own, a land of 90 by 90 begun when there is none
    if (!at(LAND)) {
        made_in(0x98, 0x8d63a0, 0u, 0u, 0u);
        made_known(at<void *>(LAND));
        tell(0x8d41b0, at<void *>(LAND), 90u, 90u);
    }
    void *const land = at<void *>(LAND);
    made_known(land);
    return in<void *>(land, GROUND);
}
template <uint32_t N> void deleted_all(void *self, const uint16_t (&where)[N]) {   // each forgotten once it is gone
    for (const uint16_t one : where) {
        deleted(in<void *>(self, one));
        in(self, one) = 0;
    }
}
template <uint32_t N> void freed_all(void *self, const uint16_t (&where)[N]) {
    for (const uint16_t one : where) {
        if (!in(self, one)) continue;
        freed(in<void *>(self, one));
        in(self, one) = 0;
    }
}
const char *plain(Block &text) {   // a text in bytes with its end marked
    if (text->room <= text->length || text->bytes[text->length]) {
        tell(0xbd02b0, &text, text->length);
        text->bytes[text->length] = 0;
    }
    return text->bytes;
}

// ---- 0x7fec50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__cdecl body_groups_made() {   // which groups a guest's body is put together from
    g_repeats_zzzzv++;
    enum : uint32_t { REFERENCE_SIZE = 8, FIRST_AT = 8 };
    void *const all = memory(0x20);
    if (all) {
        of(0x808700, all);
        in(all, 0x18) = 0xf33478;
        in(all, 0x1c) = 0x7febe0;
    }
    static const uint32_t NAMES[] = {0xf725c8, 0xf725b8, 0xf725a8, 0xf72590, 0xf72578};   // (head, body, legs, swimsuit's body, swimsuit's legs)
    uint32_t its_place = FIRST_AT;
    for (const uint32_t name : NAMES) {
        void *const one = memory(0x2c);
        if (one) {
            tell(0x8088c0, one, name, 0xf75158u, (uint32_t)REFERENCE_SIZE, its_place);   // ("fakereference")
            in(one, 0) = 0xf75144;
        }
        tell(0x8087e0, all, one);
        its_place += REFERENCE_SIZE;
    }
    return all;
}

// ---- 0x86a0d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall look_ended(uint8_t *self) {   // all that it had shown elsewhere taken away
    g_repeats_zzzzv++;
    enum : uint32_t { PAIRS = 0x118, PAIRS_MANY = 0x11c, PAIR_SIZE = 0x20, PAIR = 0x18, SHADOWS = 0x133a380, STILL = 0x28, MODEL = 0x2c, LIGHT = 0xa0, TREE = 0x100 };
    enum : uint32_t { PARTS = 0x104, PARTS_MANY = 0x108, PART_SIZE = 0x48, PART_SHOWN = 0x30, SOUND = 0x144, FLAT = 0x14c, SMOKE = 0x120, SMOKE_MANY = 0x124, HAS_LIST = 0xf8, LIST = 0xf4 };
    const int32_t NONE = -1;
    static const uint32_t TABLES[][2] = {{0, 0xf78300}, {4, 0xf782fc}, {8, 0xf782e8}};
    tables_set(self, TABLES);
    for (int32_t i = 0; i < in<int32_t>(self, PAIRS_MANY); i++)
        for (uint32_t k = 0; k < 2; k++) {
            const int32_t shadow = in<int32_t>(in<uint8_t *>(self, PAIRS) + i * PAIR_SIZE + PAIR, k * 4);
            if (shadow != NONE) tell(0x94ef60, at<void *>(SHADOWS), shadow);
        }
    if (in<int32_t>(self, TREE) != NONE) tell(0x9fb280, in<void *>(called<void *>(0x425920), 0x78), in(self, TREE));
    for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) {
        const int32_t shown = in<int32_t>(in<uint8_t *>(self, PARTS) + i * PART_SIZE, PART_SHOWN);
        if (shown != NONE) tell(0x9fe2a0, called<void *>(0x425920), shown);
    }
    if (in<int32_t>(self, STILL) != NONE) {
        tell(0x8a0530, in<void *>(at<void *>(0x12f018c), 0xbc), in(self, STILL));
        in<int32_t>(self, STILL) = NONE;
    }
    tell(0x860550, self, 1u);
    if (in<int32_t>(self, MODEL) != NONE) {
        const uint32_t model = in(self, MODEL);
        tell(0x87c330, called<void *>(0x87c930), model);
    }
    if (in<int32_t>(self, LIGHT) != NONE) {
        const uint32_t light = in(self, LIGHT);
        tell(0x8eb6c0, called<void *>(0x8ea330), light);
    }
    if (in<int32_t>(self, SOUND) != NONE) tell(0x4996a0, at<void *>(0x12f46a4), in(self, SOUND));
    if (in<int32_t>(self, FLAT) >= 0) tell(0x42d8b0, at<void *>(0x1103be0), in(self, FLAT));
    if (in(self, SMOKE_MANY)) {
        void *const all = at<void *>(0x133b4cc);
        for (int32_t i = 0; i < in<int32_t>(self, SMOKE_MANY); i++) {
            const int32_t smoke = in<int32_t *>(self, SMOKE)[i];
            if (smoke >= 0) tell(0x964b80, all, smoke);
        }
        freed_all(self, {SMOKE});
        in(self, SMOKE_MANY) = 0;
    }
    if (self[HAS_LIST]) {
        Node **const list = in<Node **>(self, LIST);
        while ((*list)->next) {
            Node *const first = *list;
            unlink(first);
            destroyed((void *)first->value);
            destroyed(first);
        }
        destroyed(in<void *>(self, LIST));
    }
    freed_all(self, {0x180, 0x128, 0x120, 0x118, 0x110});
    if (uint32_t *const parts = in<uint32_t *>(self, PARTS)) {
        each_ended(parts, PART_SIZE, 0x863b60);
        in(self, PARTS) = 0;
    }
}

// ---- 0x5021b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall options_ended(uint8_t *self) {   // the options as they were are put back
    g_repeats_zzzzv++;
    enum : uint32_t { OPEN = 0x11c, IS_KEPT = 0x121, ROWS = 0x100, ROWS_MANY = 0x108, BEFORE = 0x130, OPTIONS = 0x10f07b8, OPTIONS_MANY = 0x60, IS_STYLED = 0xdc, OPTION = 0x2c1, IS_LIT = 0x2c2 };
    static const uint32_t TABLES[][2] = {{0, 0xf368e8}, {4, 0xf368d4}, {0xd4, 0xf368cc}};
    tables_set(self, TABLES);
    if (void *const open = in<void *>(self, OPEN)) ask(open, 0x20);
    if (!self[IS_KEPT]) {
        static const uint16_t OWN[] = {0xe0, 0xe4, 0xe8, 0xec, 0xf0, 0xf4, 0xfc, 0xf8, 0x118, 0x114};
        for (const uint16_t one : OWN) deleted(in<void *>(self, one));
        for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++) deleted(in<void **>(self, ROWS)[i]);
        for (uint32_t i = 0; i < OPTIONS_MANY; i++) at<uint32_t[]>(OPTIONS)[i] = in<uint32_t[OPTIONS_MANY]>(self, BEFORE)[i];
        if (self[IS_STYLED]) {
            if (!at(STYLES)) made_in(0x54, 0x659770, 0u);
            if (void *const styles = at<void *>(STYLES)) tell(0x6595a0, styles, 3u);
        }
        called<void>(0x642cb0);
        ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(0x48, self[OPTION]);
        if (self[IS_LIT]) {
            tell(0x440bf0, at<void *>(0x1106c48), 0x17u, 1u);
            void *lights = at<void *>(0x13429a8);
            const float dim[3] = {0.1f, 0.1f, 0.1f};
            if (!lights) lights = called<void *>(0xa63450);
            tell(0xa62f30, lights, dim);
        }
    }
    freed_all(self, {ROWS});
    of(0xcd2b50, self + 0xd4);
    of(0x6b0ea0, self);
}

// ---- 0x92db40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall square_spreads(uint8_t *self, uint8_t x, uint8_t z, uint32_t, uint32_t what) {   // to the four beside it, as long as nothing found there stands in its way
    g_repeats_zzzzv++;
    enum : uint32_t { FLAGS = 0xc, SPREADS = 2, KINDS = 0x10, FOUND = 0x2f4, FOUND_MANY = 0x2fc, WHOLE = 0x5c, WIDE = 4, HIGH = 5, KIND_FLAGS = 0x40, IS_STOPPED = 0x10, KIND = 0x133a158 };
    in(self, FOUND_MANY) = 0;
    if (!(self[FLAGS] & SPREADS)) return 1;
    const auto each_kind = [self](auto f) { each_value(in<Node *>(self, KINDS), [&f](uint8_t *one) { f(((Reference *)one)->its<KIND>()); }); };
    each_kind([x, z](uint8_t *kind) { tell(0x91c1d0, kind, (uint32_t)x, (uint32_t)z); });
    uint8_t *const land = called<uint8_t *>(0x40a090);
    made_known(land);
    const uint8_t *const size = in<const uint8_t *>(land, GROUND);
    const auto tried = [self, what](uint8_t x, uint8_t z) {
        for (uint32_t way = 0; way < 2; way++) tell(0x92b9e0, self - WHOLE, x, z, way, what);
    };
    if (z < size[HIGH] - 1) tried(x, z + 1);
    if (x < size[WIDE] - 1) tried(x + 1, z);
    if (z > 0) tried(x, z - 1);
    if (x > 0) tried(x - 1, z);
    if (!in(self, FOUND_MANY)) return 1;
    each_kind([self](uint8_t *kind) {
        for (int32_t i = 0; i < in<int32_t>(self, FOUND_MANY); i++)
            if (tell<uint8_t>(0x919510, kind, in<uint32_t *>(self, FOUND)[i])) in(kind, KIND_FLAGS) |= IS_STOPPED;
    });
    return 0;
}

// ---- 0x74d8a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall big_window_ended(uint8_t *self) {   // with its lists and its five pages
    g_repeats_zzzzv++;
    enum : uint32_t { THINGS = 0xdc, THINGS_MANY = 0xe0, OPEN_MANY = 0x8c, PAGES = 0x114, PAGES_MANY = 5, TITLE = 0x400 };
    struct Page { uint32_t unknown0[0xf]; void *head, *foot, **rows; int32_t rows_many; };
    static_assert(sizeof(Page) == 0x4c && offsetof(Page, head) == 0x3c);
    static const uint32_t TABLES[][2] = {{0, 0xf6bc38}, {4, 0xf6bc20}, {0xd4, 0xf6bc18}};
    tables_set(self, TABLES);
    for (int32_t i = 0; i < in<int32_t>(self, THINGS_MANY); i++) ended_with(in<void **>(self, THINGS)[i], 0x7467c0);
    int32_t &open = in<int32_t>(called<void *>(0x440fd0), OPEN_MANY);
    open = open + 1 > 0 ? open + 1 : 0;
    in(self, 0xe4) = in(self, 0xe8) = 0;
    deleted_all(self, {0xf4, 0xfc, 0xf8, 0x100, 0x104, 0x108, 0x10c, 0x110});
    for (uint32_t i = 0; i < PAGES_MANY; i++) {
        Page &page = in<Page[PAGES_MANY]>(self, PAGES)[i];
        deleted(page.head);
        page.head = nullptr;
        deleted(page.foot);
        page.foot = nullptr;
        for (int32_t k = 0; k < page.rows_many; k++) {
            deleted(page.rows[k]);
            page.rows[k] = nullptr;
        }
        if (page.rows_many) {
            if (page.rows) freed(page.rows);
            page.rows_many = 0;
            page.rows = nullptr;
        }
    }
    deleted_all(self, {0x290, 0x294, 0x3e0, 0x3e4, 0x3e8, 0x3ec, 0x3f0, 0x3f4, 0x488});
    of(0x6b2db0, self + 0x404);
    let_go(in<Block>(self, TITLE));
    of(0x6b36d0, self + 0x33c);
    of(0x6b36d0, self + 0x298);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(self + PAGES, sizeof(Page), PAGES_MANY, 0x746060);
    freed_all(self, {0xec, THINGS});
    of(0xcd2b50, self + 0xd4);
    of(0x6b0ea0, self);
}

// ---- 0x4e29f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall editor_ended(uint8_t *self) {   // its windows closed, and what it was about let go of unless that is in use still
    g_repeats_zzzzv++;
    enum : uint32_t { ABOUT = 0x2c, IS_BUSY = 0x874 };
    static const uint32_t TABLES[][2] = {{0, 0xf34c24}, {4, 0xf34c1c}, {0x10, 0xf34c14}, {0x28, 0xf34c0c}};
    tables_set(self, TABLES);
    deleted_all(self, {0x80, 0x90, 0x94, 0x98, 0x8c, 0x84, 0x88, 0x9c, 0xa8, 0xa0, 0xa4});
    tell(0x8bc450, ground(), 0u);
    void *const about = in<void *>(self, ABOUT);
    if (about && !of<uint8_t>(0x5a3d60, about) && !in<uint8_t>(in<void *>(self, ABOUT), IS_BUSY)) {
        in(self, ABOUT) = 0;
        of(0x7fae60, self + 0x10);
    }
    of(0x63ab90, self + 0x30);
    of(0x7fae20, self + 0x10);
    of(0x4e4110, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0xc59170 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall next_by_pattern(uint8_t *self) {   // the next name in a folder of the library that is as the pattern says; no name when there are no more
    g_repeats_zzzzv++;
    enum : uint32_t { ALL = 4, FOLDER = 8, PATTERN = 0xc, NAME = 0x10, IS_FOLDER = 0x14 };
    Block &folder = in<Block>(self, FOLDER), &pattern = in<Block>(self, PATTERN), &name = in<Block>(self, NAME);
    const auto name_made = [&name](const char *from) {
        let_go(name);
        name = made_by(0xbcfb10, from);
    };
    struct Entry { uint32_t unknown0[3]; const char *path; };
    do {
        const Entry *entry;
        {
            Text so_far;
            Block *const joined_up = tell<Block *>(0x7fbff0, &folder, &so_far.block, &name);
            if (self[IS_FOLDER]) {   // (all that is in it passed: "0" comes after "/")
                Text after;
                Block *const its = tell<Block *>(0x403e10, joined_up, &after.block, "0");
                entry = tell<const Entry *>(0xc58620, in<void *>(self, ALL), plain(*its));
            } else entry = tell<const Entry *>(0xc586b0, in<void *>(self, ALL), plain(*joined_up));
        }
        const uint32_t folder_long = folder->length;
        if (!entry || ((int32_t(__cdecl *)(const char *, const char *, uint32_t))0xde0910)(entry->path, plain(folder), folder_long)) {
            name_made("");
            self[IS_FOLDER] = 0;
            return;
        }
        uint32_t end = folder->length;
        while (entry->path[end] && entry->path[end] != '/') end++;
        if (entry->path[end]) {
            void *const room = memory(0x10);
            const uint32_t from = folder->length;
            const Text its(room ? tell<Block>(0xbcfa40, room, entry->path + from, end - from) : nullptr);
            text_shared(name, its.block);
            self[IS_FOLDER] = 1;
        } else {
            self[IS_FOLDER] = 0;
            name_made(entry->path + folder->length);
        }
        const char *const its_name = plain(name);
        if (tell<uint8_t>(0xbe41c0, self, plain(pattern), its_name)) return;
    } while (true);
}

// ---- 0xc48640 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall textures_cached(uint8_t *self) {   // written to "STCache.bin": how many of each kind, then all of them
    g_repeats_zzzzv++;
    enum : uint32_t { FILES = 8, MADE = 0xc, DONE = 0x14, VERSION = 0x10000, IS_CACHE = 0x435453, IS_STYLE = 0x555356, IS_TABLE = 0x4c425449, IS_STATE = 0x44534353, STAMPS = 0xc4 };
    enum : uint32_t { STYLES_HELD = 0x4c, SHAPES = 0x5c, SURFACES = 0x6c, WAYS = 0x84, LAYERS = 0x9c, STATES = 0xb4, WAY_SIZE = 0x14, WORD = 4 };
    struct Style { uint32_t unknown0, number; const uint16_t *table; uint32_t first[3], second[3]; };
    struct State { uint32_t kind; uint8_t its[0x2c]; };
    static_assert(offsetof(Style, second) == 0x18 && sizeof(State) == 0x30);
    void *const files = in<void *>(self, FILES);
    struct Writer {
        uint32_t room[0x14];
        void number(uint32_t n) { tell(0xca55f0, this, n); }
        void small(uint16_t n) { tell(0xca6460, this, (uint32_t)n); }
        ~Writer() { of(0xca6150, this); }
        void bytes(const void *from, uint32_t many) { tell(0xca6050, this, from, many); }
        Writer() {}
        Writer(const Writer &) = delete;
    } to;
    tell(0xca58b0, &to, ask(files, MADE), 0xfb7178u, 0u, 0u);
    to.number(IS_CACHE);
    to.number(VERSION);
    static const uint32_t FIRST[] = {STAMPS, STAMPS + 4, STYLES_HELD, SHAPES, SURFACES, LAYERS, WAYS, STATES}, PLAIN[] = {SHAPES, SURFACES}, IN_A_ROW[] = {LAYERS, WAYS};
    for (const uint32_t one : FIRST) to.number(in(self, one));
    for (uint32_t i = 1; i < in(self, STYLES_HELD); i++) {
        Style *const style = in<Style **>(self, STYLES_HELD + 0xc)[i];
        to.number(IS_STYLE);
        to.number(style->number);
        const uint16_t *const table = style->table;
        to.number(IS_TABLE);
        if (table) {
            to.small(table[0]);
            to.small(table[1]);
            to.bytes(table + 2, table[1]);
            tell(0xca5550, &to, WORD - 1);   // (so that what comes next begins at a whole word)
        } else to.number(0);
        tell(0xc46770, style->first, &to);
        tell(0xc46770, style->second, &to);
    }
    for (const uint32_t kind : PLAIN)
        for (uint32_t i = 1; i < in(self, kind); i++) tell(0xc47010, in<void **>(self, kind + 0xc)[i], &to);
    for (const uint32_t kind : IN_A_ROW)
        for (uint32_t i = 0; i < in(self, kind); i++) {
            tell(0xc44020, in<uint8_t *>(self, kind + 8) + i * WAY_SIZE, &to);
            to.number(in<const uint16_t *>(self, kind + 0xc)[i]);
        }
    for (uint32_t i = 0; i < in(self, STATES); i++) {
        const State &state = in<const State *>(self, STATES + 8)[i];
        to.number(IS_STATE);
        to.number(state.kind);
        to.bytes(state.its, sizeof state.its);
        to.number(in<const uint16_t *>(self, STATES + 0xc)[i]);
    }
    ask(in<void *>(self, FILES), DONE, &to);
}

// ---- 0xc102d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall shader_lists_copied(uint8_t *self, uint8_t *from) {   // two lists of shaders, each held by a new holder of its own
    g_repeats_zzzzv++;
    enum : uint32_t { LISTS = 8, LISTS_MANY = 2, THE_SHADERS = 0x13e3318, ROOMS = 4, EACH = 4 };
    struct Its { uint16_t unknown0, number; int32_t form; };
    struct Held { uint16_t holders, number; uint32_t kind; Its *its; };
    struct List { Held **all; uint32_t many; };
    enum : uint32_t { ONE_OF_ONE = 2 };
    const auto room = [](uint32_t size) { return tell<void *>(0xca1eb0, at<uint8_t *>(THE_SHADERS) + ROOMS, (uint32_t)EACH, size); };
    in(self, 0) = 0xfafae0;
    tell(0xc0a670, self + 4, from + 4);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + LISTS, sizeof(List), LISTS_MANY, 0xc093a0, 0xc0d460);
    for (uint32_t k = 0; k < LISTS_MANY; k++) {
        const List &old = in<List[LISTS_MANY]>(from, LISTS)[k];
        List &list = in<List[LISTS_MANY]>(self, LISTS)[k];
        for (uint32_t i = 0; i < old.many; i++) {
            const uint16_t number = old.all[i]->number;
            Its *its = old.all[i]->its;
            if (its) {
                if (!its->form) its = tell<Its *>(0xc0cff0, its, (uint32_t)number);
                else if (its->form < 0 || its->form > 2 || its->number != number) its = nullptr;
            }
            Held *const one = (Held *)room(sizeof(Held));
            *one = {1, number, ONE_OF_ONE, its};
            const uint32_t before = list.many++;
            Held **const all = (Held **)room(list.many * sizeof(Held *));
            if (list.all) {
                memcpy(all, list.all, before * sizeof(Held *));
                tell(0xca1f80, at<uint8_t *>(THE_SHADERS) + ROOMS, list.all);
            }
            list.all = all;
            all[before] = one;
        }
    }
    return self;
}

void land_reached(void *land, uint32_t what) {   // (that function is given the land in esi)
    uint32_t function = 0x8d3a90;
    __asm__ volatile("pushl %[what]\n\tcall *%%eax" : "+a"(function), [what] "+d"(what) : "S"(land) : "ecx", "memory", "cc");
}

// ---- 0x8d4390 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall park_begun(uint8_t *self) {   // all that goes by its land told of it, what is missing made
    g_repeats_zzzzv++;
    enum : uint32_t { NEWS = 0x90, WAYS = 0x7c, IS_OLD = 0x5d, IS_FRESH = 0x5e, WATER = 0x80, WIDE = 4, HIGH = 5, PATHS = 0x12f4634, SKY = 0x1306cd0, SHOWS = 0x1103c1c };
    const auto land = [self] { return in<uint8_t *>(self, GROUND); };
    tell(0x417130, in<void *>(self, NEWS), self);
    if (land()) {
        land_reached(land(), at(0x10ed71c));
        uint32_t place;
        const uint32_t *const its = tell<const uint32_t *>(0x4262f0, at<void *>(0x1103b6c), &place);
        ask(land(), 0x10, its, 1u);
        of(0x876fa0, at<void *>(0x1310ef8));
        of(0x703950, called<void *>(0x7048e0));
        of(0x9fba20, called<void *>(0x425920));
        tell(0x44aec0, at<void *>(0x1106cf8), land());
        if (!at(SHOWS)) {
            at<void *>(SHOWS) = made_in(0x58, 0x430010, 0u, 0u, 0u);
            made_known(at<void *>(SHOWS));
        }
        tell(0x431b80, at<void *>(SHOWS), land());
        of(0x47e1a0, at<void *>(0x12f018c));
        in<void *>(self, WAYS) = made_in(0x50, 0x8f7870, land());
        if (self[IS_OLD]) of(0x41a8e0, in<void *>(self, NEWS));
        self[IS_FRESH] = !self[IS_OLD];
        const uint32_t wide = land()[WIDE], high = land()[HIGH];
        void *grid = at<void *>(0x12f468c);
        if (!grid) grid = called<void *>(0x494470);
        tell(0x494f10, grid, wide, high);
        tell(0x42db10, at<void *>(0x1103be0), 0u, 0u, (uint32_t)(uint8_t)(land()[WIDE] - 1), (uint32_t)(uint8_t)(land()[HIGH] - 1));
    }
    if (!at(PATHS)) at<void *>(PATHS) = made_in(0x24, 0x48a400);
    tell(0x48ad70, at<void *>(PATHS), land());
    if (!at(SKY)) made_in(0xe4, 0x7b6180, 0u);
    tell(0x7b7a80, at<void *>(SKY), land());
    tell(0xb73e80, at<void *>(0x13ceee8), land());
    tell(0xb5de60, at<void *>(0x13cead8), land());
    if (!in(self, WATER)) in<void *>(self, WATER) = made_in(0x18, 0x8d9c70);
    else of(0x8d3740, self);
}

// ---- 0x4f3cf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall builder_mode_set(uint8_t *self, uint32_t mode) {
    g_repeats_zzzzv++;
    enum Mode : uint32_t { FIRST = 1, PLACING = 3, FROM_CURSOR = 4, WAITING = 5, AGAIN = 6 };
    enum : uint32_t { MODE = 0x144, HELP = 0x740, LIST = 0x5d0, AIM = 0x148, TOOL = 0x65c, TURNED = 0x668, FROM = 0x670, TO = 0x6b0, CHOSEN = 0x5c4, IS_AIMED = 0x60c, DESIGN = 0xa8, KIND = 0x34 };
    const uint32_t before = in(self, MODE);
    const bool is_left = before != mode && (before == AGAIN || before == PLACING) && mode != WAITING, stays = before == mode && before == PLACING;
    if (mode != WAITING) {
        ended_with(in<void *>(self, HELP), 0x5a0000);
        in(self, HELP) = 0;
    }
    in(self, MODE) = mode;
    if (is_left) tell(0x59da80, in<void *>(self, LIST), self + 0x13c);
    const auto aim = [self] { return in<void *>(self, AIM); };
    const auto aims = [self, &aim](uint32_t at_what) {
        const uint32_t kind = called<uint8_t *>(0x40e0b0)[0x14] ? (uint32_t)-1 : in(in<void *>(in<void *>(self, CHOSEN), DESIGN), KIND);
        tell(0x4bb990, aim(), in(self, TOOL), self + FROM, self + TO, (uint32_t)self[TURNED], kind);
        tell(0x4bbae0, aim(), at_what);
    };
    tell(0x4bbde0, aim(), 0u);
    switch (mode) {
    case FIRST:
        self[TURNED] = 1;
        aims(2);
        break;
    case PLACING:
    case FROM_CURSOR:
    case AGAIN:
        if (in(self, IS_AIMED)) {
            uint32_t place[6];
            of(0x843900, place);
            ask(in<void *>(self, TOOL), 0x1c, place);
            tell(0x4bbc80, aim(), place[0], place[1], place[4]);
            const uint32_t turn = ask(in<void *>(self, TOOL), 0x24);
            tell(0x4bbce0, aim(), turn);
        }
        aims(1);
        break;
    case WAITING: break;
    default: tell(0x4bbae0, aim(), 0u);
    }
    if (!stays) of(0x4f3150, self);
    of(0x4f1050, self);
}

// ---- 0x703e90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall outlines_shown(uint8_t *self, uint32_t which, uint8_t is_shown) {   // of the squares chosen, each in a colour of its own
    g_repeats_zzzzv++;
    enum : uint32_t { SHOWN = 0x64, OUTLINES = 0x98, FROM = 0x6c, TO = 0x70, COLOURS_MANY = 0x30, COLOURS = 0x34 };
    enum Which : uint32_t { CHOSEN = 2, CHOSEN_TOO = 3 };
    uint8_t *const shown = self + SHOWN;
    if (is_shown != shown[which]) {
        shown[which] = is_shown;
        if (which == CHOSEN || which == CHOSEN_TOO) tell(0x7036e0, self, 0u, 0u, in(self, FROM), in(self, TO));
    }
    const auto outline = [self](uint32_t i, bool is_there, uint32_t kinds, uint32_t table) {
        void *&its = in<void *>(self, OUTLINES + i * 4);
        if (is_there == (its != nullptr)) return;
        if (!is_there) {
            deleted(its);
            its = nullptr;
            return;
        }
        void *const room = memory(0x218);
        if (room) {
            void *const all = in<void *>(self, kinds);
            const uint32_t *const *const first = in<uint16_t>(all, COLOURS_MANY) > 0 ? *in<const uint32_t *const **>(all, COLOURS) : nullptr;
            tell(0x447530, room, **first);
            in(room, 0) = table;
        }
        its = room;
    };
    outline(0, shown[0], 0xb0, 0xf68aac);
    outline(1, shown[1], 0xcc, 0xf68ab4);
    outline(2, shown[6], 0xe8, 0xf68abc);
    outline(3, shown[4] || shown[5], 0xe8, 0xf68ac4);
}

// ---- 0xb15a30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall goes_to_nearest(uint8_t *animal) {   // to the nearest place of the kind that is there, when there is a way
    g_repeats_zzzzv++;
    enum : uint32_t { FINDER = 0x13d0038, PLACES = 0x13ceee8, STANDS = 0x30, FINDS = 4, TO = 0x14, FROM = 0x18, FOR_SIZE = 0x1c, STEPS = 20, NEAR_AT = 0x40 };
    struct Square { int32_t which; uint32_t unknown4[5]; };
    struct Grid { uint32_t unknown0[0x19]; int32_t wide, high; const Square *all; };
    struct Route {   // (what the finder writes the way in)
        uint32_t steps[8];
        uint8_t is_found, unknown21[0x2b];
        float best = 3.4028234663852886e+38f;
        uint32_t unknown50[3], first = 0, last = 0;
        void *owner = this;
        uint32_t unknown68[2];
        Route() : is_found(0) {}
    };
    static_assert(offsetof(Route, best) == 0x4c && offsetof(Route, first) == 0x5c && offsetof(Route, owner) == 0x64);
    struct Place { float x, y, z; };
    void *const land = ground();
    const Grid *const grid = called<const Grid *>(0x491140);
    void *finder = at<void *>(FINDER);
    if (!finder) finder = called<void *>(0xb79110);
    const auto stands = [animal] { return *(const Place *)(of<const uint8_t *>(0xb448b0, animal) + STANDS); };
    uint8_t column, row;
    const Place from = stands();
    tell(0x8bcc90, land, from.x, from.z, &column, &row);
    const int32_t which = column < grid->wide && row < grid->high ? grid->all[grid->wide * row + column].which : -1;
    const Place now = stands();
    uint8_t *const nearest = tell<uint8_t *>(0xb6f6d0, at<void *>(PLACES), &now, which);
    if (!nearest) return nullptr;
    const Place goal = *(const Place *)(nearest + NEAR_AT);
    ask(finder, TO, &goal);
    uint32_t at_it[4];
    ask(finder, FROM, tell<const void *>(0xb354d0, animal, at_it));
    ask(finder, FOR_SIZE, 0u);
    Route way;
    if (!ask<uint8_t>(finder, FINDS, (uint32_t)column, (uint32_t)row, (uint32_t)STEPS, &way)) return nullptr;
    return made_in(0xc0, 0xb158b0, 0u, 0u, 0u);
}

// ---- 0xcb1480 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall blur_sized(uint8_t *self, int32_t wide, int32_t high) {   // pictures of half and a quarter of the screen's size, and a triangle over the whole of each
    g_repeats_zzzzv++;
    enum : uint32_t { WIDE = 8, HIGH = 0xc, HALF = 0x18, HALF_TOO = 0x1c, QUARTER = 0x20, CORNERS = 0x24, OPEN = 8, CLOSED = 0xc, CORNERS_MANY = 9, KIND = 2, SIZES = 3 };
    struct Point { float x, y; };
    struct Corner { Point at; float deep, near_by; Point on, on_too; };
    of(0xcb1360, self);
    in<int32_t>(self, WIDE) = wide;
    in<int32_t>(self, HIGH) = high;
    const auto picture = [](int32_t its_wide, int32_t its_high) { return ((uint32_t(__fastcall *)(uint32_t, int32_t, int32_t, uint32_t, uint32_t))0xbfcd30)(KIND, its_wide, its_high, 0, 0); };
    in(self, HALF) = picture(wide >> 1, high >> 1);
    in(self, HALF_TOO) = picture(wide >> 1, high >> 1);
    in(self, QUARTER) = picture(wide >> 2, high >> 2);
    Corner *to = ask<Corner *>(in<void *>(self, CORNERS), OPEN, 0u, (uint32_t)CORNERS_MANY, 0u);
    const auto over = [](Point *out, const Point &from, const Point &across, const Point &down) { tell(0xc1c2e0, out, &from, &across, &down); };   // (a triangle over all of an oblong)
    Point on[3];
    over(on, {0, 0}, {1, 0}, {0, 1});
    for (uint32_t i = 0; i < SIZES; i++) {
        Point its[3];
        over(its, {-0.53125f, -0.53125f}, {(float)(wide >> i), 0}, {0, (float)(high >> i)});
        for (uint32_t k = 0; k < 3; k++) *to++ = {its[k], 0, 1, on[k], on[k]};
    }
    ask(in<void *>(self, CORNERS), CLOSED);
}

// ---- 0x7eb590 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall station_opened(uint8_t *self) {   // its number the figure that its name ends with, or the next that is free
    g_repeats_zzzzv++;
    enum : uint32_t { STATE = 0x120, HAS_NO_DOORS = 5, DOORS_KEPT = 0x2a8, DOORS = 0x408, DOORS_ALL = 0x3f, DOORS_FROM = 26, NAME = 0x1b0, NUMBER = 0x4fc, LAST_NUMBER = 0x170 };
    enum : uint32_t { IS_A_TEST = 0x68, KEPT = 0x40c, KEPT_BEFORE = 0x4f8, SOUND = 0x430, SOUND_OF = 0x400 };
    if (self[STATE] != HAS_NO_DOORS && in(self, DOORS_KEPT) != ~0u) in(self, DOORS) = (in(self, DOORS) & ~DOORS_ALL) | in(self, DOORS_KEPT) >> DOORS_FROM;
    uint32_t reference[5];
    in_place::reference_to(reference, self);
    of(0x7cd9b0, self);
    if (!in((void *)(uintptr_t)reference[1], 0xc)) {   // (gone by that)
        of(0x40f730, reference);
        return;
    }
    in<void *>(self, SOUND) = made_in(0x14, 0x6c3650, self + SOUND_OF);
    in(self, KEPT_BEFORE) = in(self, KEPT);
    if (the_park()[IS_A_TEST] & 1 || called<uint8_t *>(0x40e8c0)[0x14]) of(0x7ea1e0, self);
    of(0x7ea4e0, self);
    int32_t *const last = ask<int32_t *>(self, LAST_NUMBER);
    int32_t &number = in<int32_t>(self, NUMBER);
    if (last) {
        if (number < 0) {
            Block &name = in<Block>(self, NAME);
            const int32_t many = name->length;
            const char *const letters = letters_of(name);
            int32_t worth = 1;
            for (int32_t i = many - 1; i >= 0 && letters[i] >= '0' && letters[i] <= '9'; i++, worth *= 10) {   // (only the last figure counts: it looks on past the end, where there are none)
                if (number < 0) number = 0;
                number += (letters[i] - '0') * worth;
            }
        }
        if (number >= *last) *last = number + 1;
    }
    reference_ended(reference);
}

// ---- 0x94ae40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall water_drawn_begun(uint8_t *self) {   // for the land as large as it is now
    g_repeats_zzzzv++;
    enum : uint32_t { SQUARES = 0x5c, SQUARE_SIZE = 0x18, WIDE = 0x58, HIGH = 0x59, SHAPES = 0x64, USED = 0x68, FREE = 0x74, FROM = 0x7c, TO = 0x80, CARD_IS_OLD = 0x133a2c0 };
    enum : uint32_t { CAN_MIRROR = 0x10edaf0, CAN_SHINE = 0x10edaf8, SHADERS = 0x133a274, MIRROR = 0xa8, SHINE = 0xac, WAVES = 0xb0, FOAM = 0x158, OPTION = 7 };
    const auto shaders = [] {
        if (!at(SHADERS)) called<void>(0x940ea0);
        return at(SHADERS);
    };
    if (in(self, SQUARES)) {
        const uint8_t *const land = (const uint8_t *)ground();
        if (self[WIDE] != land[4] || self[HIGH] != land[5]) {
            if (in(self, USED) != in(self, FREE))
                for (void **one = in<void **>(self, SHAPES) + in(self, FROM); one < in<void **>(self, SHAPES) + in(self, TO); one++) ended_with(*one, 0x90dc10);
            if (uint32_t *const squares = in<uint32_t *>(self, SQUARES)) {
                each_ended(squares, SQUARE_SIZE, 0x93cd20);
                in(self, SQUARES) = 0;
            }
        }
    }
    if (!in(self, SQUARES)) {
        const uint8_t *const land = (const uint8_t *)ground();
        self[WIDE] = land[4];
        self[HIGH] = land[5];
        in(self, SQUARES) = ((uint32_t(__fastcall *)(uint8_t, uint8_t))0x93d870)(land[4], land[5]);
    }
    of(0x93d990, self);
    if (!at(CARD_IS_OLD) && at(CAN_MIRROR)) ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(OPTION, 0);
    if (at(CAN_MIRROR)) {
        void *const room = memory(0x80);
        in(self, MIRROR) = room ? tell(0x958dc0, room, shaders()) : 0;
    }
    if (in(self, MIRROR) || at(CAN_SHINE)) {
        void *const room = memory(0x4c);
        in(self, SHINE) = room ? tell(0x911d30, room, shaders()) : 0;
    }
    of(0x93e840, self);
    of(0x93f4f0, self);
    in<void *>(self, WAVES) = made_in(0x64, 0x95a3d0);
    tell(0x959fb0, in<void *>(self, WAVES), (uint32_t)(at(CAN_MIRROR) == 0));
    of(0x94ad30, self);
    in<void *>(self, FOAM) = made_in(0x30, 0x90b640);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7fec50[] = {0x6a, 0xff, 0x68, 0xb2, 0xb8, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZV::BodyGroupsMade", 0x7fec50, first_0x7fec50, (&body_groups_made), &g_repeats_zzzzv);
static const uint8_t first_0x86a0d0[] = {0x6a, 0xff, 0x68, 0xf4, 0x1e, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZV::LookEnded", 0x86a0d0, first_0x86a0d0, (&look_ended), &g_repeats_zzzzv);
static const uint8_t first_0x5021b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xca, 0x8e, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZV::OptionsEnded", 0x5021b0, first_0x5021b0, (&options_ended), &g_repeats_zzzzv);
static const uint8_t first_0x92db40[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0xf6, 0x47, 0x0c, 0x02, 0x89};
REWRITE("RepeatsZZZZV::SquareSpreads", 0x92db40, first_0x92db40, (&square_spreads), &g_repeats_zzzzv);
static const uint8_t first_0x74d8a0[] = {0x6a, 0xff, 0x68, 0xfd, 0xf2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZV::BigWindowEnded", 0x74d8a0, first_0x74d8a0, (&big_window_ended), &g_repeats_zzzzv);
static const uint8_t first_0x4e29f0[] = {0x6a, 0xff, 0x68, 0xec, 0x5f, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZV::EditorEnded", 0x4e29f0, first_0x4e29f0, (&editor_ended), &g_repeats_zzzzv);
static const uint8_t first_0xc59170[] = {0x6a, 0xff, 0x68, 0x7c, 0x25, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZV::NextByPattern", 0xc59170, first_0xc59170, (&next_by_pattern), &g_repeats_zzzzv);
static const uint8_t first_0xc48640[] = {0x6a, 0xff, 0x68, 0xb8, 0x18, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZV::TexturesCached", 0xc48640, first_0xc48640, (&textures_cached), &g_repeats_zzzzv);
static const uint8_t first_0xc102d0[] = {0x6a, 0xff, 0x68, 0x51, 0xf5, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZV::ShaderListsCopied", 0xc102d0, first_0xc102d0, (&shader_lists_copied), &g_repeats_zzzzv);
static const uint8_t first_0x8d4390[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x07, 0x79, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZV::ParkBegun", 0x8d4390, first_0x8d4390, (&park_begun), &g_repeats_zzzzv);
static const uint8_t first_0x4f3cf0[] = {0x83, 0xec, 0x18, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x44, 0x01, 0x00, 0x00, 0x57};
REWRITE("RepeatsZZZZV::BuilderModeSet", 0x4f3cf0, first_0x4f3cf0, (&builder_mode_set), &g_repeats_zzzzv);
static const uint8_t first_0x703e90[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xec, 0x92, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZV::OutlinesShown", 0x703e90, first_0x703e90, (&outlines_shown), &g_repeats_zzzzv);
static const uint8_t first_0xb15a30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x4c, 0x10, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZV::GoesToNearest", 0xb15a30, first_0xb15a30, (&goes_to_nearest), &g_repeats_zzzzv);
static const uint8_t first_0xcb1480[] = {0x83, 0xec, 0x60, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0xd2, 0xfe, 0xff, 0xff};
REWRITE("RepeatsZZZZV::BlurSized", 0xcb1480, first_0xcb1480, (&blur_sized), &g_repeats_zzzzv);
static const uint8_t first_0x7eb590[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x03, 0x9a, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZV::StationOpened", 0x7eb590, first_0x7eb590, (&station_opened), &g_repeats_zzzzv);
static const uint8_t first_0x94ae40[] = {0x6a, 0xff, 0x68, 0x42, 0xb1, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZV::WaterDrawnBegun", 0x94ae40, first_0x94ae40, (&water_drawn_begun), &g_repeats_zzzzv);
