// More of the same kind: things made with the names they are drawn by, windows with their parts, what a panel shows, a car's next piece, flares, texts by what is
// chosen, a camera begun, animals drawn many at a time.
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzj;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
Block wide_letters(const char *from) { return from ? wide_text(from) : no_wide_text(); }
Block byte_letters(const char *from) { return from ? made_by(0xbcfb10, from) : ((Block(__fastcall *)(uint32_t))0xbd0520)(1); }
const float FURTHEST = 3.4028235e38f;
struct Listed { Listed *next, *prev; void *thing; };

// ---- 0x85b060 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall shadows_made(uint8_t *self) {   // nothing drawn yet; what they are drawn by is found by name
    g_repeats_zzzzzj++;
    enum : uint32_t { TABLE = 0xf77f88, ALL = 0x13d0e04, COLOUR = 0xf77fa4, COPY = 0xf77f98 };
    of(0x441030, self);
    in(self, 0) = TABLE;
    memset(self + 0x10, 0, 0x20);
    in(self, 0x30) = ~0u;
    {
        const Text name(byte_letters((const char *)COLOUR));
        in(self, 0x34) = tell(0xbdf180, at<void *>(ALL), &name);
    }
    const Text name(byte_letters((const char *)COPY));
    in(self, 0x38) = tell(0xbdf160, at<void *>(ALL), &name);
    return self;
}

// ---- 0xa3c530 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall names_given(uint8_t *self, const Block *names) {   // an own list of them; an empty one ends them
    g_repeats_zzzzzj++;
    enum : uint32_t { LIST = 0x16c, MANY = 0x18c, ARE_GIVEN = 0x1a0, NOTHING = 0xf264ad };
    of(0xa3c1c0, self);
    if (!names) return;
    in(self, ARE_GIVEN) = 1;
    for (;; names++) {
        if (is_same(*(const Text *)names, Text(wide_text((const char *)NOTHING)))) return;
        Listed *const one = (Listed *)memory(sizeof(Listed));
        Block *const name = (Block *)memory(sizeof(Block));
        if (name) {
            *name = *names;
            (*name)->holders++;
        }
        one->thing = name;
        Listed *const head = in<Listed *>(self, LIST);
        one->next = head->next;
        head->next->prev = one;
        one->prev = head;
        head->next = one;
        in(self, MANY)++;
    }
}

// ---- 0x403610 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall screens_ended(uint8_t *self) {   // with all that they had made
    g_repeats_zzzzzj++;
    enum : uint32_t { KEPT = 0x20, LIST = 0xf264b0, BASE = 8 };
    static const uint32_t MADE[] = {0x110, 0x114}, SHARED[] = {0x108, 0x10c}, LISTS[] = {0x15c, 0x118}, NAMED[] = {0xec, 0xd0, 0xb4, 0x98, 0x7c, 0x60};
    tables_set(self, {{0, 0xf26500}, {BASE, 0xf264f4}});
    of(0x403020, self);
    if (void *const kept = in<void *>(self, KEPT)) {
        of(0x6a3bf0, kept);
        destroyed(kept);
    }
    for (uint32_t i = 0; i < 2; i++) deleted(in<void *>(self, MADE[i]));
    for (uint32_t i = 0; i < 2; i++)
        if (void *const its = in<void *>(self, SHARED[i])) ask(its, 4, 1u);
    for (uint32_t i = 0; i < 2; i++) {
        in(self, LISTS[i]) = LIST;
        of(0xbd36c0, self + LISTS[i]);
    }
    for (uint32_t i = 0; i < 6; i++) of(0xbd1880, self + NAMED[i]);
    of(0xbd99e0, self + 0x28);
    in(self, BASE) = 0xf264b4;
    of(0xcd2b50, self);
}

// ---- 0x9b5560 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall design_shown(uint8_t *self, uint8_t *design) {   // its colours, and which of the kinds it is by its name; or none
    g_repeats_zzzzzj++;
    enum : uint32_t { SHOWN = 0xd4, LABELS = 0xd8, LIST = 0x100, CHOICE = 0x104, NAME = 0x5c, KINDS = 0xa8, KINDS_MANY = 0xb8 };
    static const uint32_t COLOURS[] = {0x4c, 0x50, 0x60, 0x64, 0x68};
    const auto kinds = [] { return called<void *>(0x477680); };
    const auto chosen = [self](int32_t which) { tell(0x6a0040, in<uint8_t *>(self, LIST) + CHOICE, which); };
    in<void *>(self, SHOWN) = design;
    for (uint32_t i = 0; i < 5; i++) tell(0x6a8300, in<void *>(self, LABELS + i * 4), design ? design + COLOURS[i] : nullptr);
    chosen(0);
    if (!design) return;
    for (int32_t i = 0; i < in<int32_t>(kinds(), KINDS_MANY); i++)
        if (!tell(0xbce970, in<uint8_t *>(self, SHOWN) + NAME, in<void **>(kinds(), KINDS)[i])) chosen(i + 1);
}

// ---- 0xb587e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lamp_lit(uint8_t *self) {   // as its design has it
    g_repeats_zzzzzj++;
    enum : uint32_t { DESIGN = 0x84, LIGHT = 0x98, WHERE = 0xd0, IS_LIT = 0x138, SIZE = 0xb0 };
    static const uint32_t KINDS[] = {4, 1, 5, 2};
    if (in(self, IS_LIT) == 1) of(0xb567a0, self);
    const auto design = [self] { return in<uint8_t *>(self, DESIGN); };
    const auto light = [self]() -> uint8_t *& { return in<uint8_t *>(self, LIGHT); };
    const uint32_t its = in(design(), 0x28), kind = its < 4 ? KINDS[its] : 0;
    const float colour[] = {in<float>(design(), 0x2c), in<float>(design(), 0x30), in<float>(design(), 0x34), FURTHEST};
    void *const room = memory(SIZE);
    light() = room ? tell<uint8_t *>(0xa77740, room, self + WHERE, kind, colour, 1.0f) : nullptr;
    tell(0xa6c9e0, light(), in(design(), 0x48));
    in(light(), 0x2c) = in(design(), 0x4c);
    tell(0xa6c960, light(), in(design(), 0x40));
    tell(0xa6c9a0, light(), in(design(), 0x44));
    light()[0xa2] = 1;
    in(light(), 0x28) = in(design(), 0x58);
    tell(0xa7a000, light(), 0u);
    in(self, IS_LIT) = 1;
}

// ---- 0xc6c280 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall desktop_made(uint8_t *self) {   // which there is one of
    g_repeats_zzzzzj++;
    enum : uint32_t { FLAGS = 0x43, FIRST = 0xb0, SECOND = 0xf0, POINTER = 0x118, ONLY = 0x13e6d00, NAME = 0xf513b4, GREY = 0xff202020 };
    const auto list_begun = [self](uint32_t where) {
        Listed *const ends = &in<Listed>(self, where);
        ends[0] = {&ends[1], nullptr, nullptr}, ends[1] = {nullptr, &ends[0], nullptr};
    };
    {
        const Text name(wide_text((const char *)NAME));
        tell(0xc65f20, self, &name, (uint32_t)FLAGS);
        list_begun(FIRST);
        in<float>(self, 0xc8) = 0.04f;
        memset(self + 0xd0, 0, 0x10);
        in(self, 0xe0) = GREY, in(self, 0xe4) = 0;
    }
    in(self, 0) = 0xfb8d20;
    list_begun(SECOND);
    in(self, 0x108) = in(self, 0x10c) = 0;
    of(0xbd1550, self + POINTER);
    in(self, POINTER) = 0xf26520;
    self[0x134] = 0;
    memset(self + 0x138, 0, 0x10);
    in(self, 0x190) = in(self, 0x19c) = 0;
    at<void *>(ONLY) = self;
    return self;
}

// ---- 0xa13070 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall splash_begun(uint8_t *self) {   // once
    g_repeats_zzzzzj++;
    enum : uint32_t { STATE = 0x68, SPLASHING = 0x200, SPLASHED = 0x201, PLACE = 0xb0, DROPS = 0x100, SIZE = 0xa0, STARTS = 0x1c, TABLE = 0xf87be0 };
    if (in(self, STATE) == SPLASHING) return;
    void *const room = memory(SIZE);
    void *const drops = room ? tell<void *>(0xa181b0, room, 0u, 0u, 0u) : nullptr;
    const float place[] = {in<float>(self, PLACE), in<float>(self, PLACE + 4), in<float>(self, PLACE + 8)};
    tell(0xa17520, drops, place, 1u, 10.0f, 20.0f, 0.3f);
    ask(drops, STARTS, self);
    of(0xa103f0, self + DROPS);
    kept_anew(self + DROPS, TABLE, drops, 0xa11790);
    in(self, STATE) = SPLASHED, in(self, 0x6c) = 3, in(self, 0x70) = 0, self[0x15c] = 0;
}

// ---- 0x756170 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall dressed(uint8_t *self) {   // whatever has no piece of clothing gets that of its costume, or that of the next like it
    g_repeats_zzzzzj++;
    enum : uint32_t { COSTUMES = 0x1306530, COSTUME = 0x121, PIECES = 0x124, SIZE = 0x14, NEXT_LIKE = 0xfc58b8, DOES = 0x190, STEP = 0x194 };
    struct Costume { uint8_t unknown[0xc]; int32_t many; uint32_t *all; };
    const Costume *const costume = tell<const Costume *>(0x7578c0, at<void *>(COSTUMES), (uint32_t)self[COSTUME]);
    if (costume) {
        void *const pieces = called<void *>(0x741e60);
        const auto piece = [=](int32_t which) { return tell<void *>(0x7bbde0, pieces, which < costume->many ? costume->all[which] : 0u); };
        for (int32_t i = 0; i < 5; i++) {
            uint8_t *const kept = self + PIECES + i * SIZE;
            if (has_object(kept + 4)) continue;
            void *its = piece(i);
            if (!its) its = piece(((const int32_t *)NEXT_LIKE)[i]);
            if (!its) continue;
            forget(kept);
            refer(kept, of<uint8_t *>(0x805700, its));
        }
    }
    if (in(self, DOES) == 0xd && in<int32_t>(self, STEP) >= 4) in(self, STEP) = 1;
    of(0x7eb590, self);
}

// ---- 0x9f8130 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall flare_made(uint8_t *self, uint8_t *maker) {   // with the picture of its name
    g_repeats_zzzzzj++;
    enum : uint32_t { KIND = 0x10ec9e4, NAME = 0xf86c04, SIZES = 0x1c, PICTURE = 0x20 };
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + 4, at(KIND));
    tables_set(self, {{0, 0xf86bfc}, {4, 0xf86bf4}});
    memset(self + 0xc, 0, 0x10);
    ::made_known(maker, 0x1341d30, 0x1400128, 4);
    uint32_t place[14], found[7];
    tell(0x8fcd50, found, (uint32_t)NAME, tell(0x8fc950, called<void *>(0x477680), place), 1u);
    of(0xbd99e0, place);
    uint32_t *const its = (uint32_t *)(uintptr_t)found[2];
    in(self, SIZES) = its[2];
    tell(0xbe7450, self + PICTURE, *(uint32_t *)(uintptr_t)its[1]);
    of(0xbd1880, found);
    return self;
}

// ---- 0xb4f7c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall camera_window_made(uint8_t *self, uint32_t) {
    g_repeats_zzzzzj++;
    enum : uint32_t { SIZE = 0x2c8, OVER = 0x13ceee8, PART = 0x18, ENTRY = 0x13cea2c, HOW = 0x2c0, NAME = 0xf977f4 };
    void *const room = memory(SIZE);
    if (!room) return;
    uint8_t *const over = at<uint8_t *>(OVER);
    const Text name(wide_text((const char *)NAME));
    Text path;
    tell(0x503f60, room, 0u, tell(0x6a39d0, &path, &name, self, at(ENTRY)), in(self, HOW), over ? over + PART : nullptr);
}

// ---- 0x7573e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall costume_window_made(uint8_t *self, uint32_t kind, uint32_t entry, uint32_t given) {
    g_repeats_zzzzzj++;
    enum : uint32_t { SIZE = 0x1b4, NAME = 0xf6c4d8 };
    void *const room = memory(SIZE);
    if (!room) return nullptr;
    const Text name(wide_text((const char *)NAME));
    Text path;
    return tell<void *>(0x756d60, room, 0u, tell(0x6a39d0, &path, &name, kind, entry), self, given);
}

// ---- 0x7873d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct TabWindow { uint32_t entry, pictures, helps, over, tabs; };   // where each window keeps what its tabs are made with
void tab_made(uint8_t *self, int32_t which, Block name, const TabWindow &its) {
    enum : uint32_t { SIZE = 0x13c, FIRST_KEY = 0x108e35ff, HOW = 0x80, HELP = 0x9c, EACH = 0x1c };
    void *const room = memory(SIZE);
    uint8_t *tab = nullptr;
    if (room) {
        Text path;
        tab = tell<uint8_t *>(0x67be80, room, 0u, tell(0x6a39d0, &path, &name, self, at(its.entry)), which + (uint32_t)FIRST_KEY, (uint32_t)HOW);
    }
    tell(0x67b4b0, tab, its.pictures + which * EACH, 0u);
    tell(0x67a7a0, tab, 1u);
    tell(0x67a8a0, tab, 0.6f);
    tell(0xbd14e0, tab + HELP, its.helps + which * EACH);
    tell(0x6b1330, tab, 6u, in(self, its.over));
    in<void *>(self, its.tabs + which * 4) = tab;
    let_go(name);
}
void __thiscall staff_tab_made(uint8_t *self, int32_t which, Block name) {
    g_repeats_zzzzzj++;
    tab_made(self, which, name, {0x13069b4, 0x1306a10, 0x13069b8, 0x15c, 0x160});
}

// ---- 0x4c8f40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall park_tab_made(uint8_t *self, int32_t which, Block name) {
    g_repeats_zzzzzj++;
    tab_made(self, which, name, {0x12f4cac, 0x12f4d78, 0x12f4cb0, 0x160, 0x164});
}

// ---- 0x4d29d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_opened(uint8_t *self) {   // its settings as they are now; closed again if it cannot be shown
    g_repeats_zzzzzj++;
    enum : uint32_t { RIDE = 0x58, SETTINGS_OF = 0x1309020, NOW = 0x50, KEPT = 0x70, SIZE = 0x40, STATE = 0xb0, IS_OPEN = 0xb4, IS_BUSY = 0x5c, SHOWS = 0x108 };
    const auto ride = [self] { return part_of(self + RIDE, SETTINGS_OF); };
    in(self, IS_OPEN) = 1;
    in(self, STATE) = 2;
    memcpy(self + KEPT, ride() + NOW, SIZE);
    if (ask<uint8_t>(self, IS_BUSY)) {
        tell(0x4d2800, self, 3u, 0u);
        return;
    }
    uint8_t *const its = ride();
    if (!its || !ask<uint8_t>(its, SHOWS, 2u, 0u)) ask(self, 0, 1u);
}

// ---- 0x633ff0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall name_checked(uint8_t *self) {   // that which is typed, if it will do
    g_repeats_zzzzzj++;
    enum : uint32_t { FLAGS = 0x94, IS_GOOD = 0x400000, TYPED = 0x14c, NAME = 0x150 };
    Text name(no_wide_text());
    const uint8_t is_wrong = tell<uint8_t>(0x5a49a0, in<void *>(self, TYPED), &name);
    if (is_wrong) in(self, FLAGS) &= ~IS_GOOD;
    else in(self, FLAGS) |= IS_GOOD;
    text_shared(in<Block>(self, NAME), is_wrong ? Text(no_wide_text()).block : name.block);
}

// ---- 0xb563b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Batch {   // of the same shape, drawn at once
    struct One { uint8_t place[0x40]; float how_clear; uint32_t colour; void *shape; uint32_t unknown; };
    uint8_t unknown[0x3c];
    One *all;
    uint8_t unknown_40[8];
    uint32_t many, corners, sides;
    uint8_t unknown_54[0xdc];
};
static_assert(sizeof(Batch) == 0x130 && sizeof(Batch::One) == 0x50 && offsetof(Batch, many) == 0x48);
void __thiscall herd_drawn(uint8_t *self, uint32_t) {   // if it is near enough: each of its shapes put in its batch
    g_repeats_zzzzzj++;
    enum : uint32_t { DESIGN = 0x84, FURTHEST_AT = 0x18, SHAPES = 0xbc, DRAWN = 0xc0, WHICH = 0xc8, PLACE = 0xd0 };
    const float furthest = in<float>(in<void *>(self, DESIGN), FURTHEST_AT);
    if (!(of<Exact>(0xb55e90, self) < furthest)) return;
    const auto shapes = [self] { return in<uint8_t *>(self, SHAPES); };
    for (int32_t i = 0; i < in<int32_t>(shapes(), 0x24); i++) {
        uint8_t *const shape = in<uint8_t **>(shapes(), 0x28)[i];
        Batch &batch = in<Batch *>(in<void **>(self, DRAWN)[i], 0x28)[in<const int32_t *>(self, WHICH)[i]];
        Batch::One &one = batch.all[batch.many];
        memcpy(one.place, self + PLACE, sizeof(one.place));
        one.how_clear = 1;
        one.colour = 0xff;
        one.shape = shape;
        batch.many++;
        batch.corners += in(shape, 0x18);
        batch.sides += in(shape, 0x1c);
    }
}

// ---- 0xb72120 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall animal_camera_begun(uint8_t *self, void *animal, uint8_t is_same_view) {
    g_repeats_zzzzzj++;
    enum : uint32_t { ANIMAL_AT = 0xb8, TABLE = 0xf29584, IS_NEW = 0x2b0, WAS = 0x290, VIEW = 0x18, BEGINS = 0x14, MOVES = 4, CAMERA = 0xe0, NEVER = 0x38 };
    enum : uint32_t { SCREEN = 0x13429a8, NOW = 0x48, OWN = 0x200, SHAKES = 0x40 };
    const auto screen = [] { return at<uint8_t *>(SCREEN) ? at<uint8_t *>(SCREEN) : called<uint8_t *>(0xa63450); };
    kept_anew(self + ANIMAL_AT, TABLE, animal, 0x44e540);
    if (!is_same_view) {
        in(self, IS_NEW) = 1;
        uint8_t *const its = screen();
        in<void *>(self, WAS) = in<void *>(its, NOW) ? in<void *>(its, NOW) : its + OWN;
    }
    ask(self + VIEW, BEGINS);
    in<void *>(screen(), NOW) = self + CAMERA;
    in(self, NEVER) = in(self, NEVER + 4) = 0;
    uint32_t still[6];
    of(0xcdb780, still);
    tell(0xcdb7b0, still, 0u, 0u);
    ask(self + MOVES, 0, still);
    ask(screen() + SHAKES, 0, still);
    return true;
}

// ---- 0xa57530 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall tab_said(const uint8_t *self, Block *to) {   // the name of the one of four buttons that is down
    g_repeats_zzzzzj++;
    enum : uint32_t { WINDOW = 0x114, FLAGS = 0x94, IS_DOWN = 0x20, NOTHING = 0xf264ad };
    static const struct { uint32_t button, name; } TABS[] = {{0x19c, 0x12fff00}, {0x1c4, 0x1304a24}, {0x1c8, 0x13044ac}, {0x1cc, 0x12ff3f4}};
    void *const window = in<void *>((void *)self, WINDOW);
    for (uint32_t i = 0; i < 4; i++)
        if (in(in<void *>(window, TABS[i].button), FLAGS) & IS_DOWN) {
            *to = wide_or_none(at<const uint16_t *>(TABS[i].name));
            return to;
        }
    *to = wide_text((const char *)NOTHING);
    return to;
}

// ---- 0x798210 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall doing_said(uint8_t *self, Block *to) {   // what one of the staff does: four of its own, or what they all do
    g_repeats_zzzzzj++;
    enum : uint32_t { DOES = 0x190, FIRST = 0xd };
    static const uint32_t NAMES[] = {0x12fd7f4, 0x12fb4f0, 0x1302dec, 0x12fee60};
    const uint32_t which = in(self, DOES) - FIRST;
    if (which < 4) *to = wide_or_none(at<const uint16_t *>(NAMES[which]));
    else tell(0x7c8b10, self, to);
    return to;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x85b060[] = {0x6a, 0xff, 0x68, 0x99, 0x17, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::ShadowsMade", 0x85b060, first_0x85b060, (&shadows_made), &g_repeats_zzzzzj);
static const uint8_t first_0xa3c530[] = {0x6a, 0xff, 0x68, 0x1e, 0xe5, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::NamesGiven", 0xa3c530, first_0xa3c530, (&names_given), &g_repeats_zzzzzj);
static const uint8_t first_0x403610[] = {0x6a, 0xff, 0x68, 0xc4, 0x49, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::ScreensEnded", 0x403610, first_0x403610, (&screens_ended), &g_repeats_zzzzzj);
static const uint8_t first_0x9b5560[] = {0x8b, 0x44, 0x24, 0x04, 0x85, 0xc0, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xd8, 0x00, 0x00};
REWRITE("RepeatsZZZZZJ::DesignShown", 0x9b5560, first_0x9b5560, (&design_shown), &g_repeats_zzzzzj);
static const uint8_t first_0xb587e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xdb, 0x64, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZJ::LampLit", 0xb587e0, first_0xb587e0, (&lamp_lit), &g_repeats_zzzzzj);
static const uint8_t first_0xc6c280[] = {0x6a, 0xff, 0x68, 0xf3, 0x32, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::DesktopMade", 0xc6c280, first_0xc6c280, (&desktop_made), &g_repeats_zzzzzj);
static const uint8_t first_0xa13070[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xc3, 0x9d, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZJ::SplashBegun", 0xa13070, first_0xa13070, (&splash_begun), &g_repeats_zzzzzj);
static const uint8_t first_0x756170[] = {0x83, 0xec, 0x0c, 0x57, 0x8b, 0xf9, 0x0f, 0xb6, 0x87, 0x21, 0x01, 0x00, 0x00, 0x8b};
REWRITE("RepeatsZZZZZJ::Dressed", 0x756170, first_0x756170, (&dressed), &g_repeats_zzzzzj);
static const uint8_t first_0x9f8130[] = {0x6a, 0xff, 0x68, 0x46, 0x7f, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::FlareMade", 0x9f8130, first_0x9f8130, (&flare_made), &g_repeats_zzzzzj);
static const uint8_t first_0xb4f7c0[] = {0x6a, 0xff, 0x68, 0x58, 0x58, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::CameraWindowMade", 0xb4f7c0, first_0xb4f7c0, (&camera_window_made), &g_repeats_zzzzzj);
static const uint8_t first_0x7573e0[] = {0x6a, 0xff, 0x68, 0xc8, 0x00, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::CostumeWindowMade", 0x7573e0, first_0x7573e0, (&costume_window_made), &g_repeats_zzzzzj);
static const uint8_t first_0x7873d0[] = {0x6a, 0xff, 0x68, 0xec, 0x24, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::StaffTabMade", 0x7873d0, first_0x7873d0, (&staff_tab_made), &g_repeats_zzzzzj);
static const uint8_t first_0x4c8f40[] = {0x6a, 0xff, 0x68, 0xcc, 0x36, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::ParkTabMade", 0x4c8f40, first_0x4c8f40, (&park_tab_made), &g_repeats_zzzzzj);
static const uint8_t first_0x4d29d0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x58, 0x57, 0xc7, 0x86, 0xb4, 0x00, 0x00, 0x00, 0x01};
REWRITE("RepeatsZZZZZJ::RideOpened", 0x4d29d0, first_0x4d29d0, (&ride_opened), &g_repeats_zzzzzj);
static const uint8_t first_0x633ff0[] = {0x6a, 0xff, 0x68, 0x70, 0xfc, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::NameChecked", 0x633ff0, first_0x633ff0, (&name_checked), &g_repeats_zzzzzj);
static const uint8_t first_0xb563b0[] = {0x51, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x48, 0x18, 0x89};
REWRITE("RepeatsZZZZZJ::HerdDrawn", 0xb563b0, first_0xb563b0, (&herd_drawn), &g_repeats_zzzzzj);
static const uint8_t first_0xb72120[] = {0x6a, 0xff, 0x68, 0xf8, 0x74, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::AnimalCameraBegun", 0xb72120, first_0xb72120, (&animal_camera_begun), &g_repeats_zzzzzj);
static const uint8_t first_0xa57530[] = {0x6a, 0xff, 0x68, 0x17, 0x1e, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::TabSaid", 0xa57530, first_0xa57530, (&tab_said), &g_repeats_zzzzzj);
static const uint8_t first_0x798210[] = {0x6a, 0xff, 0x68, 0xac, 0x4e, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZJ::DoingSaid", 0x798210, first_0x798210, (&doing_said), &g_repeats_zzzzzj);
