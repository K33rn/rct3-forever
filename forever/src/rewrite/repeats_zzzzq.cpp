// More of the same kind: the screens that a machine can show, a park begun, lights, waterfalls told of, billboards made, places in a queue exchanged,
// windows that end.
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzq;

enum : uint32_t { SKY = 0x13429a8, CAMERA = 0x1103b6c, OPTIONS = 0x12f018c, RIDES_WINDOW = 0x1342708, VIEWS = 0x12f83f0, ANY_TABLE = 0xf26ae0 };

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
template <class T = void> T *or_made(uint32_t global, uint32_t maker) {
    T *const it = at<T *>(global);
    return it ? it : called<T *>(maker);
}
void put_first(Node *list, Node *node) {
    node->next = list->next;
    list->next->prev = node;
    node->prev = list;
    list->next = node;
}
template <class T = void> T *of_many(void *many, uint32_t offset, int32_t i) { return i < in<int32_t>(many, offset) ? in<T **>(many, offset + 4)[i] : in<T **>(many, offset + 4)[0]; }   // or the first
uint8_t *first_mesh(void *svd, int32_t lod) { return in<uint8_t **>(of_many<uint8_t>(svd, 0x50, lod), 0x18)[0]; }
struct Place { float x, y, z; };
struct Colour { uint32_t all; };   // (given in place)

// ---- 0x4833d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall screens_made(uint8_t *self, uint8_t is_window, uint8_t is_first, uint32_t wide, uint32_t high, uint32_t a, uint32_t b) {   // the sizes that both the card and the screen can show
    g_repeats_zzzzq++;
    struct Size { uint32_t wide, high; uint8_t is_shown, is_right; };
    struct Shown { uint32_t wide, high, unknown8[4]; uint8_t is_any; };
    struct Screen { uint8_t unknown0[0x24]; uint16_t size, unknown26; uint32_t given, unknown2c[16], wide, high, unknown74[10]; };
    static_assert(sizeof(Screen) == 0x9c && offsetof(Screen, given) == 0x28 && offsetof(Screen, wide) == 0x6c);
    enum : uint32_t { ONLY = 0x12f4618, CARD = 0x13d0db4, HOW_MANY = 0xc, GET = 0x10, CHANGES = 0xf263e4, SIZE_GIVEN = 0x180000, ONLY_TRIES = 2, ALL = 0x14, MANY = 0x1c };
    self[0] = is_window;
    self[1] = is_first;
    in(self, 4) = wide;
    in(self, 8) = high;
    in(self, 0xc) = a;
    in(self, 0x10) = b;
    in(self, ALL) = in(self, 0x18) = in(self, MANY) = 0;
    at<uint8_t *>(ONLY) = self;
    Size sizes[] = {{800, 600}, {1024, 768}, {1280, 960}, {1600, 1200}, {1280, 768}, {1280, 800}, {1440, 900}};
    const int32_t many = ask<int32_t>(at<void *>(CARD), HOW_MANY, 0u);
    for (int32_t i = 0; i < many; i++) {
        Shown shown = {};
        shown.is_any = 1;
        ask(at<void *>(CARD), GET, i, &shown, 0u);
        for (Size &size : sizes)
            if (!size.is_shown && shown.wide == size.wide && shown.high == size.high) size.is_shown = 1;
    }
    for (Size &size : sizes) {
        Screen screen = {};
        screen.size = sizeof(Screen);
        screen.wide = size.wide;
        screen.high = size.high;
        screen.given = SIZE_GIVEN;
        if (!((int32_t(__stdcall *)(const char *, Screen *, void *, uint32_t, void *))at(CHANGES))(nullptr, &screen, nullptr, ONLY_TRIES, nullptr)) size.is_right = 1;
    }
    in(self, MANY) = 0;
    for (const Size &size : sizes) in(self, MANY) += size.is_shown && size.is_right;
    tell(0x483340, self + ALL, in(self, MANY));
    in(self, MANY) = 0;
    for (const Size &size : sizes) {
        if (!size.is_shown || !size.is_right) continue;
        uint32_t *const to = in<uint32_t *>(self, ALL) + in(self, MANY)++ * 2;
        to[0] = size.wide;
        to[1] = size.high;
    }
    of(0x4831f0, self);
    return self;
}

// ---- 0x439280 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall park_begun(uint8_t *self, Block *name) {   // all that a park's first picture needs, and the picture
    g_repeats_zzzzq++;
    enum : uint32_t { CLOCK = 0x1105468, CLOCK_FLAGS = 0x11057bc, NOW_TIMED = 0x12f0058, BEGAN = 0x1105798, FRAMES = 0x1106d8c, STATE = 0x10ec710, STEP = 0x13d316c, SMOKE = 0x1306cd0, LAMPS = 0x133a270, LEVEL = 0x1103c80, LEVELS = 0x10ec714, IS_PLAIN = 0x10ec70c, WEATHER = 0x1341930, MODE = 0x13422c0 };
    enum : uint32_t { WORLD = 0x24, SCREEN = 0x50, FRAME = 0x330, DRAWS = 0x2c, ENDS = 0x30, WAITS = 0x34, SHOWS = 0x50, BEGINS = 0xa4 };
    void *clock = &at(CLOCK);
    if (!(at<uint8_t>(CLOCK_FLAGS) & 1)) of(0x46fc00, clock);
    at<void *>(NOW_TIMED) = clock;
    at<uint64_t>(BEGAN) = called<uint64_t>(0x4363d0);
    const auto frames = [] {
        if (!at<void *>(FRAMES)) {
            uint32_t *const made = (uint32_t *)memory(0x10);
            if (made) made[0] = made[1] = made[2] = made[3] = 0;
            at<void *>(FRAMES) = made;
        }
        return at<void *>(FRAMES);
    };
    const auto camera = [] { return at<uint8_t *>(CAMERA); };
    const auto drawing = [] { return called<void *>(0x425920); };
    const auto screen = [self] { return in<void *>(self, SCREEN); };
    uint8_t *const frame = tell<uint8_t *>(0x454b20, frames(), in(self, FRAME));
    {
        alignas(16) uint32_t room[4];
        const uint32_t *const looks = tell<const uint32_t *>(0x4261f0, camera(), room);
        for (uint32_t i = 0; i < 3; i++) in(frame, 0x50 + i * 4) = looks[i];
    }
    static const struct { uint8_t to; uint16_t from; } KEPT[] = {{0x28, 0x130}, {8, 0x140}, {0x18, 0x150}};
    for (const auto &one : KEPT)
        for (uint32_t i = 0; i < 4; i++) in(frame, one.to + i * 4) = in(camera(), one.from + i * 4);
    tell(0x436b40, tell<void *>(0x9fc8f0, drawing(), at(STATE)), frame);
    tell(0x9fc960, drawing(), at(STATE), in(camera(), 0x188));
    tell(0x9fc980, drawing(), at(STATE));
    ask(screen(), DRAWS);
    of(0x425d40, camera());
    of(0x47e0d0, at<void *>(OPTIONS));
    of(0x8ee760, called<void *>(0x8ea330));
    of(0x454ee0, frames());
    of(0x9fe290, drawing());
    called(0xcc2360);
    called(0x882660);
    of(0x704160, called<void *>(0x7048e0));
    at(0x13070f8) = 0;
    const uint32_t world = in(self, WORLD);
    if (!at(SMOKE)) made_in(0xe4, 0x7b6180, 0u);
    tell(0x7b28e0, at<void *>(SMOKE), world);
    tell(0xa0bd80, at<void *>(MODE), in(self, WORLD));
    of(0x436c00, self);
    const uint32_t step = at(STEP);
    of(0x9fcaf0, drawing());
    {
        uint8_t *const sky = or_made<uint8_t>(SKY, 0xa63450);
        void *const its = in<void *>(sky, 0x48);
        tell(0xcd6850, &at(0x1400160), its ? its : sky + 0x200);
    }
    ask(screen(), BEGINS, 9u, 0xfu);
    ask(screen(), SHOWS);
    of(0x9447b0, one_of(LAMPS, 0x178, 0x947720));
    of(0x436c00, self);
    of(0x426130, camera());
    static const struct { uint8_t to, bit; } BITS[] = {{4, 1}, {5, 3}, {6, 2}, {7, 4}};
    for (const auto &one : BITS) at<uint8_t *>(OPTIONS)[one.to] = at<uint32_t[]>(LEVELS)[at(LEVEL)] >> one.bit & 1;
    at<uint8_t *>(OPTIONS)[9] = !at<uint8_t>(IS_PLAIN);
    of(0x480e40, at<void *>(OPTIONS));
    of(0xa62ea0, or_made(SKY, 0xa63450));
    ask(or_made(WEATHER, 0x9ead70), 0x1c);
    ask(screen(), SHOWS);
    ask(screen(), BEGINS, 5u, 3u);
    ask(screen(), WAITS);
    at(STEP) = 0;
    ask(screen(), BEGINS, 9u, 0xfu);
    ask(screen(), SHOWS);
    ask(screen(), ENDS);
    const char *const letters = letters_of(*name);
    tell(0x626b90, at<void *>(VIEWS), letters);
    at(STEP) = step;
    of(0x4364d0, &clock);
}

// ---- 0x644fc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall looks_used(void *, uint8_t *svd) {   // the flags of all that a thing is painted with, from near and from far
    g_repeats_zzzzq++;
    enum : uint32_t { LODS = 0x50, ITS_NAME = 0x44, MESHES = 0x14, FLAGS = 0x10, NO_FIRST = 0x10, NO_SECOND = 0x20, NO_THIRD = 0x40, LINE_MOST = 0x400 };
    struct Painted { uint32_t unknown0; uint8_t *how; };
    if (!svd) return 0;
    uint32_t all = 0;
    for (int32_t i = 0; i < in<int32_t>(svd, LODS); i++) {
        uint8_t *const lod = of_many<uint8_t>(svd, LODS, i);
        if (!lod) {
            char line[LINE_MOST];
            {
                Text name;
                Text *const its = ask<Text *>(in<uint8_t *>(svd, 0) + ITS_NAME, 8, &name);
                print(line, "%s LOD %d", letters_of(its->block), i);
            }
            const Text message(wide_text(line)), title(wide_text("Missing svd"));
            ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title);
        }
        if (in<int32_t>(lod, MESHES) <= 0) continue;
        uint8_t *const mesh = in<uint8_t **>(lod, 0x18)[0];
        uint32_t its = 0;
        static const uint8_t PARTS[] = {8, 0x10};
        for (const uint32_t part : PARTS)
            if (uint8_t *const from = in<uint8_t *>(mesh, part))
                for (int32_t k = 0, many = in<int32_t>(from, 0x24); k < many; k++)
                    if (void *const how = in<Painted **>(from, 0x28)[k]->how) its |= in(how, FLAGS);
        if (void *const moves = in<void *>(mesh, 0xc)) {
            void *const from = in<void *>(moves, 0x10);
            for (int32_t k = 0, many = in<int32_t>(from, 0x30); k < many; k++)
                if (void *const how = in<Painted *>(from, 0x34)[k].how) its |= in(how, FLAGS);
        }
        if (void *const how = in<void *>(mesh, 0x18)) its |= in(how, FLAGS);
        if (lod[0] & NO_FIRST) its &= ~1u;
        if (lod[0] & NO_SECOND) its &= ~2u;
        if (lod[0] & NO_THIRD) its &= ~4u;
        all |= its;
    }
    return all;
}

// ---- 0x81e050 ------------------------------------------------------------------------------------------------------------------------------------------------------------
const Text *bone_name(Text *to, uint32_t number) {   // (which takes where to in a register of its own)
    const Text *made;
    __asm__ volatile("pushl %2\n\tcall *%3" : "=a"(made), "+S"(to) : "r"(number), "r"(0x81d120) : "ecx", "edx", "memory", "cc");
    return made;
}
void __fastcall riders_placed(uint8_t *self) {   // where a model has bones for them
    g_repeats_zzzzq++;
    enum : uint32_t { ALL_KINDS = 0x130b49c, KIND = 0x60, PLACES = 0x64, PLACE_SIZE = 0x60 };
    in(self, KIND) = tell(0xcdee80, &at(ALL_KINDS), self);
    const auto design = [self] { return of<uint8_t *>(0x833850, self); };
    uint8_t *const mesh = in<uint8_t **>(in<void *>(in<void *>(design(), 0x84), 0xc), 0x18)[0];
    if (void *const bones = in<void *>(mesh, 8)) {
        int32_t many = 0;
        for (;; many++) {
            Text name;
            if (tell<int32_t>(0xcef210, bones, bone_name(&name, many)) == -1) break;
        }
        tell(0x81dc30, self + PLACES, many);
        for (int32_t i = 0; i < many; i++) {
            Text name;
            alignas(16) uint32_t matrix[16];
            const Text *const its = bone_name(&name, i);
            uint32_t *const to = (uint32_t *)(in<uint8_t *>(self, PLACES) + i * PLACE_SIZE);
            const uint32_t *const from = tell<const uint32_t *>(0xcef610, bones, matrix, its);
            for (uint32_t k = 0; k < 16; k++) to[k] = from[k];
        }
    }
    uint8_t *const its = design();
    if (in(its, 0x7c) >> 2 & 1 && !(in(its, 0x58) & 1)) tell(0x8335e0, design(), 1u);
    of(0x833890, self);
}

// ---- 0x9c5dc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall particles_added(uint8_t *self) {   // new ones, by the first name that is free
    g_repeats_zzzzq++;
    enum : uint32_t { LINE_MOST = 0x100, IS_NAMED = 0xbe82b0 };
    char line[LINE_MOST];
    for (uint32_t i = 0;; i++) {
        print(line, "ParticleEffects\\NewParticle%d", i);
        const Text name(wide_text(line));
        if (!tell(IS_NAMED, self, &name)) break;
    }
    uint8_t *made = (uint8_t *)memory(0x38);
    if (made) {
        const Text name(wide_text(line));
        made = tell<uint8_t *>(0x9c5660, made, &name);
    }
    void *const first = made_in(0x120, 0x9c9220, 0u, 0u, 0u);
    made_known(first);
    tell(0x9c6b40, first, 0u);
    tell(0x9c5a80, made, first);
    of(0x9c5b80, made);
}

// ---- 0xc69ab0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall scrolled_made(uint8_t *self, uint32_t name, uint32_t how, uint32_t within, void *bar, uint32_t a, uint32_t b) {   // a window with a bar at its side, its own when none is given
    g_repeats_zzzzq++;
    enum : uint32_t { BAR = 0xd0, IS_HELD = 0xd4, WAITS = 0xdc, AT_SIDE = 0x180 };
    tell(0xc69910, self, name, within, how);
    in<void *>(self, BAR) = bar;
    in(self, 0xd8) = a;
    in(self, 0) = 0xfb7fd8;
    self[IS_HELD] = 0;
    in<float>(self, WAITS) = 0.1f;
    in(self, 0xe0) = 0;
    in(self, 0xe4) = b;
    if (in(self, BAR)) return self;
    void *made = memory(0xf0);
    if (made) {
        Text picture_name;
        void *picture = memory(0xc0);
        if (picture) {
            picture_name.block = wide_text("Scrollbar");
            Colour grey;
            tell(0x402bf0, &grey, 0.7529412f, 0.7529412f, 0.7529412f);
            picture = tell<void *>(0xc66d30, picture, &picture_name, grey, 1.0f);
        }
        {
            const Text bar_name(wide_text("Scrollbar"));
            const uint32_t nowhere[2] = {0, 0};
            made = tell<void *>(0xc699c0, made, &bar_name, picture, nowhere, within | AT_SIDE, 1.0f, 0u, Colour{0xff202020}, 0u);
            in<void *>(self, BAR) = made;
        }
    }
    return self;
}

// ---- 0x4c3eb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall tab_help(Block *to, uint32_t which) {   // what a window's tab is for
    g_repeats_zzzzq++;
    static const uint32_t TEXTS[] = {0x1305b34, 0x13046f8, 0x13054a4, 0x1300b94, 0x12fb4b8, 0x12fcf34, 0x12fd7d8};
    *to = which > 6 ? wide_text("") : wide_or_none(at<const uint16_t *>(TEXTS[which]));
    return to;
}

// ---- 0x83cfb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lamp_drawn(uint8_t *self) {   // its light: there while it is on or fades
    g_repeats_zzzzq++;
    enum : uint32_t { IS_ON = 0x154, MODEL = 0x16c, PLACE = 0x170, LIGHT = 0x180, IS_LIT = 0x184, IS_SHOWN = 0x1e8, NO_LIGHT = 0xffffffff, WHEN_ON = 0x10f0a18, WHEN_OFF = 0x10f0a1c, DRAWN_WITH = 0x1106e38 };
    const auto lights = [] { return called<void *>(0x87c930); };
    const auto lit = [self, &lights](uint32_t how) {
        alignas(16) uint32_t matrix[16];
        if (in(self, LIGHT) == NO_LIGHT) {
            int32_t lod = 0;
            tell(0x840070, called<void *>(0x841750), in(self, MODEL), &lod);
            const uint32_t drawn_with = in(at<void *>(DRAWN_WITH), 0x844);
            const uint32_t place[3] = {in(self, PLACE), in(self, PLACE + 4), in(self, PLACE + 8)};
            uint8_t *const mesh = first_mesh(in<void *>(self, MODEL), lod);
            void *const turned = tell<void *>(0x83a160, self, matrix);
            in(self, LIGHT) = tell(0x87ca90, lights(), turned, mesh, place, 0u, drawn_with);
        }
        void *const turned = tell<void *>(0x83a160, self, matrix);
        tell(0x87b910, lights(), in(self, LIGHT), turned);
        const uint32_t bright = at(how);
        tell(0x87bae0, lights(), in(self, LIGHT), &bright);
    };
    if ((!self[IS_LIT] && !self[IS_SHOWN]) || !in(self, MODEL)) {
        if (in(self, LIGHT) == NO_LIGHT) return;
        tell(0x87c330, lights(), in(self, LIGHT));
        in(self, LIGHT) = NO_LIGHT;
        return;
    }
    const bool is_on = self[IS_ON] != 0;
    if (is_on) lit(WHEN_ON);
    of(0x83cd30, self);
    if (!is_on) lit(WHEN_OFF);
}

// ---- 0x784030 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall slots_exchanged(uint8_t *self, int32_t a, int32_t b) {   // what is held in two of a hand's places, when each may be in the other's
    g_repeats_zzzzq++;
    enum : uint32_t { HELD = 0x5c, HELD_SIZE = 0x14, MANY = 7, CHOSEN = 0x40, OWNER = 0x104, SHOWN = 0x1309020, FITS = 0x10ef8d4, KIND = 0xa0, PLACES = 0x30 };
    if (a == b) return true;
    const auto held = [self](int32_t i) { return self + HELD + i * HELD_SIZE; };
    const auto fits = [&held](int32_t from, int32_t to) {
        if (from < 0 || from >= (int32_t)MANY) return true;
        void *const thing = in<void *>(in<void *>(held(from), 4), 0xc);
        void *const its = thing ? of<void *>(0x46c0a0, thing) : nullptr;
        return !its || (in(in<void *>(its, KIND), PLACES) & at<uint32_t[]>(FITS)[to]) != 0;
    };
    if (!fits(a, b) || !fits(b, a)) return false;
    uint32_t kept[5];
    kept[0] = ANY_TABLE;
    kept[4] = (uint32_t)(uintptr_t)kept;
    uint8_t *const handle = in<uint8_t *>(held(a), 4);
    in(handle, 8)++;
    kept[1] = (uint32_t)(uintptr_t)handle;
    put_first(in<Node *>(handle, 0x20), (Node *)&kept[2]);
    refers_as(held(a), held(b));
    refers_as(held(b), (uint8_t *)kept);
    forget((uint8_t *)kept);
    refer((uint8_t *)kept, called<uint8_t *>(0x805750));
    int32_t &chosen = in<int32_t>(self, CHOSEN);
    if (chosen == a) chosen = b;
    else if (chosen == b) chosen = a;
    tell(0x7838d0, self, a);
    tell(0x7838d0, self, b);
    of(0x7caf00, reference(self, OWNER).its<SHOWN>());
    of(0x40f730, kept);
    return true;
}

// ---- 0x4e1a30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_tools_ended(uint8_t *self) {
    g_repeats_zzzzq++;
    enum : uint32_t { SOUNDS = 0x1313c60, SOUND_FLAGS = 0x1313c64, IS_WAITING = 0x10, PLAYS = 2, IS_MUTE = 0x10edc40, ONLY = 0x12f4f54, SOUND = 0x31 };
    static const uint32_t TABLES[][2] = {{0, 0xf34ad8}, {4, 0xf34ad4}, {0xc, 0xf34ad0}, {0x10, 0xf34ac8}, {0x14, 0xf34ac0}, {0x2c, 0xf34ab8}};
    tables_set(self, TABLES);
    if (void *const its = in<void *>(self, 0x3c)) {
        of(0xa06a30, its);
        destroyed(its);
    }
    in(self, 0x3c) = 0;
    const auto ended = [self](uint32_t offset) {
        deleted(in<void *>(self, offset));
        in(self, offset) = 0;
    };
    static const uint8_t FIRST[] = {0x9c, 0x94, 0x40, 0x98};
    for (const uint32_t offset : FIRST) ended(offset);
    if (uint8_t *const piece = in<uint8_t *>(self, 0x38)) {
        if (ask<uint8_t>(piece + 0x40, 0x70)) {
            one_of(SOUNDS, 0x88, 0x8dd190);
            at(SOUND_FLAGS) &= ~(uint32_t)IS_WAITING;
            void *const sounds = one_of(SOUNDS, 0x88, 0x8dd190);
            if (at<uint8_t>(SOUND_FLAGS) & PLAYS || at(IS_MUTE)) {
                at(SOUND_FLAGS) &= ~(uint32_t)PLAYS;
                ((void(__fastcall *)(uint32_t, uint32_t))0x4797b0)(SOUND, 0);
                of(0x8dd710, sounds);
                tell(0x8dd380, sounds, 2u);
            }
        }
        in(self, 0x38) = 0;
        of(0x7fae60, self + 0x14);
    }
    ended(0xa0);
    ended(0xa4);
    at(ONLY) = 0;
    of(0x63ab90, self + 0x44);
    of(0x8dd6d0, self + 0x2c);
    of(0x7fae20, self + 0x14);
    of(0x63d010, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0x84edc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall batches_emptied(uint8_t *self) {   // for the next picture
    g_repeats_zzzzq++;
    struct Row { uint32_t unknown0[10], many, used, unknown30; };
    struct Buffer { uint32_t start, count, unknown8, unknownc, unknown10, unknown14; };
    struct Pass {
        int32_t is_used;
        uint32_t unknown4[3];
        uint8_t *rows;
        uint32_t unknown14[0x47];
    };
    static_assert(sizeof(Pass) == 0x130);
    struct Look { uint32_t unknown0[10]; Pass *passes; int32_t many; uint32_t unknown30[7], drawn, rows, unknown54[5], last; };
    static_assert(offsetof(Look, drawn) == 0x4c && offsetof(Look, last) == 0x68);
    struct Batch { uint32_t unknown0; Look **looks; int32_t many; uint32_t unknownc[3], drawn; uint8_t is_kept; };
    struct Group { Batch **all; int32_t many; uint32_t room; };
    enum : uint32_t { ROW_SIZE = 0x30, POINTS = 0x130, FACES = 0x138, POINTS_USED = 0xc00, FACES_USED = 0x1000 };
    static const uint16_t EMPTIED[] = {0x18, 0x30, 0x48, 0x4c, 0x50, 0x68, 0x80, 0x84, 0x88, 0xa0, 0xa4, 0xa8, 0xc0, 0xc4, 0xc8, 0xe0, 0xe4, 0xe8, 0x100, 0x104, 0x108, 0x120, 0x124, 0x128};
    for (uint32_t g = 0; g < 3; g++) {
        const Group &group = ((const Group *)self)[g];
        for (int32_t i = 0; i < group.many; i++) {
            Batch &batch = *group.all[i];
            if (batch.is_kept) batch.is_kept = 0;
            else
                for (int32_t k = 0; k < batch.many; k++) {
                    Look &look = *batch.looks[k];
                    look.drawn = look.last = 0;
                    for (int32_t p = 0; p < look.many; p++) {
                        Pass &pass = look.passes[p];
                        if (pass.is_used <= 0) continue;
                        for (int32_t row = 0; row < (int32_t)look.rows; row++) in(pass.rows, row * ROW_SIZE + 0x28) = in(pass.rows, row * ROW_SIZE + 0x2c) = 0;
                        for (const uint32_t offset : EMPTIED) in(&pass, offset) = 0;
                    }
                }
            batch.drawn = 0;
        }
    }
    static const uint32_t ROOMS[][2] = {{POINTS, POINTS_USED}, {FACES, FACES_USED}};
    for (const auto &room : ROOMS)
        if (uint8_t *const first = in<uint8_t *>(self, room[0])) {
            in<void *>(self, room[0] + 4) = first;
            in(first, room[1]) = 0;
        }
}

// ---- 0x51dbd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall effects_made(uint8_t *self) {   // a car's, of all those that are for its kind
    g_repeats_zzzzq++;
    struct Wanted { Block effect, car, bone; uint32_t a, b; };
    enum : uint32_t { MODEL = 0x420, ALL = 0x95c, MANY = 0x960, SIZE = 0x28, EFFECT = 0x13417cc, ITS_TABLE = 0xf36f6c, KEEPS = 0x510890, ENDED = 0x513620 };
    uint8_t *const known = of<uint8_t *>(0x9d4c70, called<void *>(0x477680));
    Text name;
    tell(0x510910, self, &name);
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) deleted(reference(in<uint8_t *>(self, ALL) + i * SIZE, 4).its<EFFECT>());
    if (uint8_t *const all = in<uint8_t *>(self, ALL)) {
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, SIZE, in(all - 4, 0), ENDED);
        freed(all - 4);
        in(self, ALL) = 0;
    }
    in(self, MANY) = 0;
    for (int32_t i = 0; i < in<int32_t>(known, 0x44); i++) {
        const auto wanted = [known, i]() -> Wanted & { return in<Wanted *>(known, 0x40)[i]; };
        if (tell(0xbce9d0, &wanted().car, &name)) continue;
        tell(0x51be40, self + ALL, in(self, MANY) + 1);
        uint8_t *const made = in<uint8_t *>(self, ALL) + (in(self, MANY) - 1) * SIZE;
        in(made, 0) = ask(in<void *>(self, MODEL), 0, &wanted().bone);
        void *const effects = called<void *>(0x9c5560);
        void *const effect = tell<void *>(0x9c5d50, effects, &wanted().effect);
        kept_where(ITS_TABLE, effect, KEEPS, [made] { return made + 4; });
        in(made, 0x20) = wanted().a;
        in(made, 0x24) = wanted().b;
    }
}

// ---- 0x4f1740 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall movement_found(uint8_t *self, uint32_t needs) {   // the one to go on with, or else the nearest to it that there is
    g_repeats_zzzzq++;
    struct Key { uint32_t words[10]; };
    struct Search { uint32_t table; void *all; int32_t how_well; Key found; Key *wanted; };
    enum : uint32_t { ALL = 0x5d8, NOW = 0x5dc, NOW_WAY = 0x5e0, KEY = 0x5e4, ALWAYS = 0x300, SEARCH = 0xf359dc, KINDS = 0x81, WAYS = 3 };
    Key &key = in<Key>(self, KEY);
    const auto all = [self] { return in<void *>(self, ALL); };
    const auto goes_on = [self](void *it) {
        in(self, NOW) = of(0x5d0630, it);
        in(self, NOW_WAY) = of(0x5d0640, it);
    };
    if (in(self, NOW)) {
        if (void *const it = tell<void *>(0x5d1d80, all(), in(self, NOW), in(self, NOW_WAY), &key)) goes_on(it);
        else in(self, NOW) = 0;
    }
    of(0x5d13c0, &key);
    if (tell(0x5d1d30, all(), &key)) return;
    Search search;
    search.table = SEARCH;
    of(0x5d10b0, &search.found);
    Key from = key;
    search.all = all();
    search.wanted = &key;
    search.how_well = -1;
    tell(0x5d1840, &from, ~(needs | ALWAYS), &search);
    if (search.how_well >= 0) {
        key = search.found;
        return;
    }
    if (in(self, NOW)) return;
    // any at all, one thing about it turned round after another
    const auto turned = [&key](uint32_t which) { key.words[which] = !key.words[which]; };
    for (uint32_t a = 0; a < 2; a++, turned(3))
        for (uint32_t b = 0; b < 2; b++, turned(7))
            for (uint32_t c = 0; c < 2; c++, turned(6))
                for (uint32_t d = 0; d < 2; d++, turned(5))
                    for (uint32_t e = 0; e < 2; e++, turned(4))
                        for (uint32_t kind = 0; kind < KINDS; kind++)
                            for (uint32_t way = 0; way < WAYS; way++)
                                if (void *const it = tell<void *>(0x5d1d80, all(), kind, way, &key)) {
                                    goes_on(it);
                                    return;
                                }
}

// ---- 0xcaf090 ------------------------------------------------------------------------------------------------------------------------------------------------------------
const char *ended_letters(Block &text) {   // a text in bytes, its end marked
    if (text->room <= text->length || text->bytes[text->length]) {
        tell(0xbd02b0, &text, text->length);
        text->bytes[text->length] = 0;
    }
    return text->bytes;
}
void __thiscall overlay_begun(uint8_t *self, int32_t which) {   // a resource's own file, one more of them, from those of all or from its own
    g_repeats_zzzzq++;
    enum : uint32_t { NAME = 0x24, COMMON = 0x5c, UNIQUE = 0x60, DATA = 0xfc, STATES = 0x100, READS = 0x104, IS_MOVED = 0x109, LOCKS = 8, UNLOCKS = 0xc };
    enum State : uint32_t { IS_READ = 2, IS_THERE = 3, IS_FAILED = 0xffffffff };
    const auto file = [self](uint32_t offset) { return in<void *>(self, offset); };
    const auto state = [self, which]() -> uint32_t & { return in<uint32_t *>(self, STATES)[which]; };
    if (which < 0 || which >= (file(COMMON) ? of<int32_t>(0xc3abf0, file(COMMON)) : 0) || state() == IS_THERE) return;
    uint8_t *const lock = in<uint8_t *>(called<void *>(0xc374c0), 0x9c);
    const auto closed = [&file] { of(0xc3b7c0, file(READS)); };
    if (file(READS)) {
        closed();
        if (of<uint8_t>(0xc3b790, file(READS))) return;
        of(0xc3c0d0, file(READS));
    }
    const auto has = [&file, which](uint32_t offset) { return file(offset) && tell<int32_t>(0xc3ad30, file(offset), which) > 0; };
    void *common = nullptr;
    if (!file(READS) && has(COMMON)) {
        in<void *>(self, READS) = file(COMMON);
        state() = IS_READ;
        ask(lock, LOCKS);
    } else if (file(UNIQUE) && file(READS) != file(UNIQUE) && has(UNIQUE)) {
        if (!file(READS)) ask(lock, LOCKS);
        in<void *>(self, READS) = file(UNIQUE);
        state() = IS_READ;
        common = file(COMMON);
    } else in(self, READS) = 0;
    if (!file(READS)) {   // all of it is there
        tell(0xc40280, file(COMMON), 0u, lock, which);
        if (file(UNIQUE)) tell(0xc40280, file(UNIQUE), file(COMMON), lock, which);
        state() = IS_THERE;
        self[IS_MOVED] = lock[5];
        const uint32_t data = ask(lock, UNLOCKS);
        in<uint32_t *>(self, DATA)[which] = data;
        uint32_t a = 0, b = 0;
        tell(0xcadca0, self, which, &a, &b);
        of(0xc20f60, self);
        return;
    }
    if (tell<uint8_t>(0xc3e840, file(READS), which)) {
        if (!tell<uint8_t>(0xc3ff60, file(READS), self, common, lock, which)) {
            state() = IS_FAILED;
            self[IS_MOVED] = 1;
            in<uint32_t *>(self, DATA)[which] = IS_FAILED;
        }
    } else {
        const auto told = (void(__cdecl *)(const char *, ...))0xbdab30;
        if (called<uint8_t>(0xbda0a0)) told("Resource_OverlayData::Resource_OverlayData: no overlay file for %s\n", ended_letters(in<Block>(self, NAME)));
        else {
            const char *const kind = file(READS) == file(COMMON) ? "common" : "unique";
            told("Resource_OverlayData::Resource_OverlayData: no %s overlay file for %s\n", kind, ended_letters(in<Block>(self, NAME)));
        }
    }
    closed();
}

// ---- 0xaa5c80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall options_window_ended(uint8_t *self) {
    g_repeats_zzzzq++;
    enum : uint32_t { ONLY = 0x13ce008, ROWS = 0x14c, ROWS_MANY = 0x150 };
    static const uint32_t TABLES[][2] = {{0, 0xf92750}, {4, 0xf92738}, {0xd8, 0xf9270c}, {0xf8, 0xf92704}, {0x100, 0xf926ec}};
    tables_set(self, TABLES);
    at(ONLY) = 0;
    static const uint16_t FIRST[] = {0x11c, 0x120, 0x124, 0x128, 0x12c, 0x130, 0x134, 0x138, 0x144, 0x274, 0x278, 0x13c, 0x140}, THEN[] = {0x114, 0x118}, LAST[] = {0x10c, 0x110}, PICTURES[] = {0x254, 0x234, 0x214, 0x1f4, 0x1d4, 0x1b4, 0x194, 0x174, 0x154};
    for (const uint32_t offset : FIRST) deleted(in<void *>(self, offset));
    for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++) deleted(in<void **>(self, ROWS)[i]);
    for (const uint32_t offset : THEN) deleted(in<void *>(self, offset));
    called(0x607d00);
    for (const uint32_t offset : LAST) deleted(in<void *>(self, offset));
    for (const uint32_t offset : PICTURES) of(0x6af760, self + offset);
    if (void *const rows = in<void *>(self, ROWS)) {
        freed(rows);
        in(self, ROWS) = 0;
    }
    of(0xcd2b50, self + 0xf8);
    of(0x6b0150, self + 0xd8);
    of(0x63a9c0, self);
}

// ---- 0x4f6cd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_picked(uint8_t *self, int32_t x, int32_t z, uint32_t a, uint32_t b, uint32_t) {   // when it may be from where it is
    g_repeats_zzzzq++;
    enum : uint32_t { WHOLE = 0xf4, STATE = 0x50, ANIMAL = 0x4d8, OPTIONS_KEPT = 0x4cc, HELP = 0x12f8084, MOST = 0xf27370 };
    if (in(self, STATE) != 1) return;
    const auto tutorial = []() -> uint8_t * {   // while one is being run
        uint8_t *const *const kept = at<uint8_t *const *>(RIDES_WINDOW);
        return kept && *kept && (*kept)[0xa4] ? *kept : nullptr;
    };
    if (tutorial()) {
        void *const runs = of<void *>(0xa1f810, at<void *>(RIDES_WINDOW));
        const Node *const step = in<const Node *>(runs, 0x84);
        int32_t left = step ? in<int32_t>(step->value, 0x48) : -1, top = step ? in<int32_t>(step->value, 0x4c) : -1;
        if (left > -1 && top > -1) {
            int32_t right = of<int32_t>(0x4eeef0, runs), bottom = of<int32_t>(0x4eef10, runs);
            if (right < 0 && bottom < 0) {
                if (left != x || top != z) return;
            } else {
                if (left > right) {
                    const int32_t kept = left;
                    left = right, right = kept;
                }
                if (top > bottom) {
                    const int32_t kept = top;
                    top = bottom, bottom = kept;
                }
                if (x < left || x > right || z < top || z > bottom) return;
            }
        }
    }
    tell(0x4f5950, self - WHOLE, x, z, a, b);
    ask(in<void *>(self, ANIMAL), 0x144);
    const auto told_of = [self] { made_in(0x344, 0x638790, 0u, in(self, ANIMAL)); };
    if (!(in<uint8_t *>(self, OPTIONS_KEPT)[0x94] & 1)) {
        told_of();
        return;
    }
    void *const view = at<void *>(VIEWS);
    if ((Exact)in<const float>(view, 0x84) - in<const float>(view, 0x7c) > at<const float>(MOST)) {
        told_of();
        return;
    }
    if (!tutorial()) return;
    told_of();
    if (!at(HELP)) made_in(0x54, 0x659770, 0u);
    tell(0x6595d0, at<void *>(HELP), 2u);
}

// ---- 0xa280a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall balloon_burst(uint8_t *self, const Place *place) {   // seen and heard
    g_repeats_zzzzq++;
    enum : uint32_t { EFFECTS = 0x4c, FROM = 0x1303cfc };
    void *dust;
    {
        const Text name(wide_text("ParticleEffects\\Dust.frw"));
        void *const effects = called<void *>(0x9c5560);
        dust = tell<void *>(0x9c5d50, effects, &name);
    }
    tell(0x9d4fc0, dust, place);
    tell(0x9d4e50, dust, 0u, 0u);
    Node *const node = (Node *)memory(sizeof(Node));
    if (node) node->value = dust;
    put_first(in<Node *>(self, EFFECTS), node);
    void *shot;
    {
        uint32_t found[4];
        shot = in<void *>(tell<void *>(0x5a3350, found, "GunShot1", (uint32_t)FROM, 1u), 8);
        of(0xbd1880, found);
    }
    uint8_t *its;
    {
        const Place still = {0, 0, 0};
        its = (uint8_t *)made_in(0x64, 0x47d160, 0u, 0u, shot, place, &still, 0u);
    }
    {
        const Text name(wide_text("BalloonPop"));
        text_shared(in<Block>(its, 0x44), name.block);
    }
    its[0x13] = 1;
    its[0x10] = 1;
    if (!in(its, 0x18)) its[0x12] = 1;
    else if (!its[0x11]) {
        uint8_t *const sound = in<uint8_t *>(its, 0xc);
        tell(0xce4770, sound, sound + 0x50);
        its[0x11] = 1;
        in(its, 0x30) = 0;
    }
    in<float>(in<void *>(its, 0xc), 0x80) = 10;
    in<float>(in<void *>(its, 0xc), 0x84) = 200;
}

// ---- 0x83b8a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pictures_placed(uint8_t *self, Place place) {   // a model's, for where it is now; those before them ended
    g_repeats_zzzzq++;
    enum : uint32_t { MODEL = 0, LOD = 4, MOVES = 0x1c, ALL = 0x28, MANY = 0x2c, ROOM = 0x30, MOST = 64, NO_PICTURE = 0x1310e60, LOOKS = 0x13d0e04 };
    enum Kind : uint32_t { IS_STILL = 0, IS_MOVED = 2, HAS_BONES = 3, IS_BILLBOARD = 4 };
    struct Part { uint32_t unknown0; void *picture; uint32_t points; };
    const auto all = [self]() -> void ** & { return in<void **>(self, ALL); };
    void *before[MOST];
    const int32_t before_many = in<int32_t>(self, MANY);
    for (int32_t i = 0; i < before_many; i++) before[i] = all()[i];
    in(self, MANY) = 0;
    if (void *const model = in<void *>(self, MODEL)) {
        uint8_t *const mesh = first_mesh(model, in<int32_t>(self, LOD));
        const auto room_made = [self, &all](int32_t many) {
            if (many > in<int32_t>(self, ROOM)) {
                freed(all());
                all() = (void **)room_for_many(many * 4);
                in<int32_t>(self, ROOM) = many;
            }
            in<int32_t>(self, MANY) = many;
        };
        const auto made = [&place](void *picture, uint32_t points) { return made_in(4, 0xcc1f30, picture, points, place, 0u); };
        const auto part_made = [&place](const Part *const *parts, int32_t i) -> void * {
            void *const room = memory(4);
            if (!room) return nullptr;
            const Part *const part = parts[i];
            return tell<void *>(0xcc1f30, room, part->picture ? part->picture : at<void *>(NO_PICTURE), part->points, place, 0u);
        };
        switch (in(mesh, 0)) {
            case IS_STILL: {
                uint8_t *const from = in<uint8_t *>(mesh, 8);
                room_made(in<int32_t>(from, 0x24));
                for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
                    void *const it = part_made(in<const Part *const *>(from, 0x28), i);
                    all()[i] = it;
                }
                break;
            }
            case HAS_BONES: {
                uint8_t *const from = in<uint8_t *>(mesh, 0x14);
                room_made(in<int32_t>(from, 0x44) + in<int32_t>(from, 0x38));
                int32_t to = 0;
                for (int32_t i = 0; i < in<int32_t>(from, 0x44); i++) {
                    void *const it = part_made(in<const Part *const *>(from, 0x48), i);
                    all()[to++] = it;
                }
                for (int32_t i = 0; i < in<int32_t>(from, 0x38); i++) {
                    void *const it = part_made(in<const Part *const *>(from, 0x3c), i);
                    all()[to++] = it;
                }
                break;
            }
            case IS_BILLBOARD: {
                room_made(1);
                uint32_t look;
                {
                    const Text name(made_by(0xbcfb10, "BillboardStandard"));
                    look = tell(0xbdf160, at<void *>(LOOKS), &name);
                }
                void *const it = made(in<void *>(mesh, 0x18), look);
                all()[0] = it;
                break;
            }
            case IS_MOVED:
                if (void *const moves = in<void *>(self, MOVES)) tell(0xcd88e0, moves, &place);
                break;
        }
    }
    for (int32_t i = 0; i < before_many; i++) {
        if (!before[i]) continue;
        of(0xcc2090, before[i]);
        destroyed(before[i]);
    }
}

// ---- 0x929700 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall waterfalls_told(uint8_t *self) {   // of, on the screen
    g_repeats_zzzzq++;
    enum : uint32_t { IS_TOLD = 0x1103b9c, FALLS = 0x6c, NOT = 0x68, LEFT = 0x32, RIGHT = 0x50, MODE = 0x310, FLOWS = 0x314, IS_SHOWN = 0x315, FAILED = 0x318, IS_OFF = 0x324, HIGH_WATER = 0x328, LOW_WATER = 0x32c, EDGE_CHOSEN = 0x330, FALL = 0x133a158 };
    const auto line = (void(__cdecl *)(uint32_t row, uint32_t column, const char *text, ...))0x496c60;
    if (!at(IS_TOLD) || !self[IS_SHOWN]) return;
    const auto falls = [self] { return in<const Node *>(self, FALLS); };
    const auto many = [&falls] {
        int32_t count = 0;
        for (const Node *node = falls(); node->next; count++) {
            node = node->next;
            if (!node) break;
        }
        return count;
    };
    const auto first = [&falls] { return ((Reference *)falls()->value)->its<FALL>(); };
    line(2, LEFT, "WaterfallManager:");
    line(3, LEFT, "Num waterfalls: %d", many());
    static const char *const MODES[] = {"RenderMode_Normal", "RenderMode_WireFrame", "RenderMode_Rasterization", "RenderMode_RasterizationPlanes", "RenderMode_WaterBodyVerts", "RenderMode_Edges", "RenderMode_SeparatingPlanes", "RenderMode_BoundingBox", "RenderMode_ValidLoWaterArea", "RenderMode_RayCastTris", "RenderMode_NarrowToHiVerts"};
    const uint32_t mode = in(self, MODE);
    if (mode <= 10) line(4, LEFT, "%d(%d) - %s", mode, 11, MODES[mode]);
    else line(4, LEFT, "<Unknown render mode>");
    line(5, LEFT, "FlowUVs: %d", self[FLOWS]);
    uint32_t row = 6;
    const uint32_t failed = in(self, FAILED);
    if (failed <= 1) {
        line(6, LEFT, "CreationFailure: %d - %s", failed, failed ? "CF_InvalidAngle" : "CF_None");
        row = 7;
    }
    if (falls()->next)
        if (void *const fall = first()) {
            line(row, LEFT, "TilesToFlatten: %d", in(fall, 0x1b8));
            line(row + 1, LEFT, "HiHeight: %.2f", (double)in<float>(fall, 0xf4));
        }
    row = 2;
    if (many()) {
        line(2, RIGHT, "DepthFactor: %d", (double)in<float>(first(), 0x12c));
        row = 3;
    }
    const auto of_water = [self](uint32_t which, uint32_t what) { return in(in<void *>(in<void *>(self, which), 0x20), what); };
    line(row++, RIGHT, "HiEdgeID: %d", in(self, EDGE_CHOSEN));
    line(row++, RIGHT, "NumHiVerts: %d", of_water(HIGH_WATER, 0x14));
    line(row++, RIGHT, "NumLoVerts: %d", of_water(LOW_WATER, 0x14));
    line(row++, RIGHT, "NumHiEdges: %d", of_water(HIGH_WATER, 8));
    line(row++, RIGHT, "NumLoEdges: %d", of_water(LOW_WATER, 8));
    if (self[IS_OFF]) line(row, RIGHT, "Waterfall creation disabled.");
    if (!(self[NOT] & 1)) line(row + 1, RIGHT, "Waterfall flatten land disabled.");
    if (!(self[NOT] & 0x10)) line(row + 2, RIGHT, "Waterfall check squareness disabled.");
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4833d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x1e, 0xe3, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZQ::ScreensMade", 0x4833d0, first_0x4833d0, (&screens_made), &g_repeats_zzzzq);
static const uint8_t first_0x439280[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xae, 0x85, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZQ::ParkBegun", 0x439280, first_0x439280, (&park_begun), &g_repeats_zzzzq);
static const uint8_t first_0x644fc0[] = {0x6a, 0xff, 0x68, 0xbd, 0x22, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZQ::LooksUsed", 0x644fc0, first_0x644fc0, (&looks_used), &g_repeats_zzzzq);
static const uint8_t first_0x81e050[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x50, 0xe3, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZQ::RidersPlaced", 0x81e050, first_0x81e050, (&riders_placed), &g_repeats_zzzzq);
static const uint8_t first_0x9c5dc0[] = {0x6a, 0xff, 0x68, 0xe5, 0x3f, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZQ::ParticlesAdded", 0x9c5dc0, first_0x9c5dc0, (&particles_added), &g_repeats_zzzzq);
static const uint8_t first_0xc69ab0[] = {0x6a, 0xff, 0x68, 0x76, 0x2c, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZQ::ScrolledMade", 0xc69ab0, first_0xc69ab0, (&scrolled_made), &g_repeats_zzzzq);
static const uint8_t first_0x4c3eb0[] = {0x6a, 0xff, 0x68, 0xd8, 0x32, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZQ::TabHelp", 0x4c3eb0, first_0x4c3eb0, (&tab_help), &g_repeats_zzzzq);
static const uint8_t first_0x83cfb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x58, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZZZZQ::LampDrawn", 0x83cfb0, first_0x83cfb0, (&lamp_drawn), &g_repeats_zzzzq);
static const uint8_t first_0x784030[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8b, 0x54, 0x24, 0x08, 0x6a, 0xff, 0x68, 0x88};
REWRITE("RepeatsZZZZQ::SlotsExchanged", 0x784030, first_0x784030, (&slots_exchanged), &g_repeats_zzzzq);
static const uint8_t first_0x4e1a30[] = {0x6a, 0xff, 0x68, 0x9e, 0x5c, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZQ::RideToolsEnded", 0x4e1a30, first_0x4e1a30, (&ride_tools_ended), &g_repeats_zzzzq);
static const uint8_t first_0x84edc0[] = {0x83, 0xec, 0x1c, 0x53, 0x57, 0x8b, 0xf9, 0x8d, 0x4f, 0x04, 0x55, 0x89, 0x7c, 0x24};
REWRITE("RepeatsZZZZQ::BatchesEmptied", 0x84edc0, first_0x84edc0, (&batches_emptied), &g_repeats_zzzzq);
static const uint8_t first_0x51dbd0[] = {0x6a, 0xff, 0x68, 0x40, 0xa3, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZQ::EffectsMade", 0x51dbd0, first_0x51dbd0, (&effects_made), &g_repeats_zzzzq);
static const uint8_t first_0x4f1740[] = {0x83, 0xec, 0x78, 0x8b, 0x54, 0x24, 0x7c, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0xdc};
REWRITE("RepeatsZZZZQ::MovementFound", 0x4f1740, first_0x4f1740, (&movement_found), &g_repeats_zzzzq);
static const uint8_t first_0xcaf090[] = {0x51, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x10, 0x85, 0xff, 0x8b, 0xf1, 0x0f, 0x8c, 0x7c};
REWRITE("RepeatsZZZZQ::OverlayBegun", 0xcaf090, first_0xcaf090, (&overlay_begun), &g_repeats_zzzzq);
static const uint8_t first_0xaa5c80[] = {0x6a, 0xff, 0x68, 0xd6, 0x72, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZQ::OptionsWindowEnded", 0xaa5c80, first_0xaa5c80, (&options_window_ended), &g_repeats_zzzzq);
static const uint8_t first_0x4f6cd0[] = {0x6a, 0xff, 0x68, 0xc1, 0x76, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZQ::AnimalPicked", 0x4f6cd0, first_0x4f6cd0, (&animal_picked), &g_repeats_zzzzq);
static const uint8_t first_0xa280a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x11, 0xbc, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZQ::BalloonBurst", 0xa280a0, first_0xa280a0, (&balloon_burst), &g_repeats_zzzzq);
static const uint8_t first_0x83b8a0[] = {0x6a, 0xff, 0x68, 0xa1, 0x03, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZQ::PicturesPlaced", 0x83b8a0, first_0x83b8a0, (&pictures_placed), &g_repeats_zzzzq);
static const uint8_t first_0x929700[] = {0xa1, 0x9c, 0x3b, 0x10, 0x01, 0x85, 0xc0, 0x57, 0x8b, 0xf9, 0x0f, 0x84, 0x6a, 0x03};
REWRITE("RepeatsZZZZQ::WaterfallsTold", 0x929700, first_0x929700, (&waterfalls_told), &g_repeats_zzzzq);
