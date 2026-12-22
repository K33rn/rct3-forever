// Hand-written rewrites, batch 9zk: more windows. Each from reading what the game's own does: what it makes, in what order, where it puts it.
#include "rewrite.h"
#include "window_pages.h"
#include "in_place_call.h"
#include <cstring>
#include <initializer_list>

// ---- ThingPictureWindow::Build(this, scope, name, thing) (0x66FA40): the window about one thing, with its picture and three pages ------------------
// thiscall, ret 0xC, gives this: its constructor, and the game's one such window (0x12F8150) from then on, the one before it deleted. Made as a
// picture window (0x63A3A0) with its full name in its scope (its kind's own at 0x12F8170, known from then on when none is given), given the
// thing's picture (0x66B7F0, which fills the picture it is pointed at in esi). What it keeps (+0x154, 0x800250), a reference to the thing (+0x164:
// its own kind 0xF30B38, the thing again at +0x178, the byte +0x17C set) and three pages (+0x180, 0x66CA30; +0x184, 0x66D1C0; +0x188,
// 0x66E3E0; each made in it). It is laid out (0x66DB80) and flagged 0x400000 (+0x94); the pages put in it (4, 6, 7); its grid set (0x642910:
// 0, 1, 3, 3, 0, 0) and it is put in the game's 0x12F83F0 (4).
static volatile long g_thing_picture_windows;
static Window *__fastcall thing_picture_window_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *thing) {
    g_thing_picture_windows++;
    const uint32_t own_scope = 0x12f8170;
    with_full_name(own_scope, scope, name, [&](const EditorScope *in, const Text *full) {
        uint32_t picture[16];
        uint32_t gives;
        uint8_t *of = thing;
        __asm__ volatile("call *%[fn]" : "=a"(gives), "+c"(of) : [fn] "r"(0x66b7f0u), "S"(picture) : "edx", "memory");
        call<Window *, const EditorScope *, const Text *, uint32_t>(0x63a3a0, self, in, full, gives);
        call<void>(0xbd1880, picture);
    });
    uint8_t *const bytes = (uint8_t *)self;
    call<void>(0x800250, bytes + 0x154);
    self->at(0x154) = 0xf4f404;
    self->at(0) = 0xf4f468, self->at(4) = 0xf4f450, self->at(0xd4) = 0xf4f44c, self->at(0xe8) = 0xf4f438, self->at(0xf0) = 0xf4f40c;
    in_place::reference_to(&self->at(0x164), thing);
    self->at(0x164) = 0xf30b38, self->at(0x178) = (uint32_t)(uintptr_t)thing, bytes[0x17c] = 1;
    void *p = memory(0xe0);
    self->at(0x180) = (uint32_t)(uintptr_t)(p ? call<Window *, uint32_t, uint32_t, Window *>(0x66ca30, p, 0, 0, self) : nullptr);
    p = memory(0xf0);
    self->at(0x184) = (uint32_t)(uintptr_t)(p ? call<Window *, uint32_t, uint32_t, Window *>(0x66d1c0, p, 0, 0, self) : nullptr);
    p = memory(0x168);
    self->at(0x188) = (uint32_t)(uintptr_t)(p ? call<Window *, uint32_t, uint32_t, Window *>(0x66e3e0, p, 0, 0, self) : nullptr);
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    if (void *const before = (void *)(uintptr_t)game(0x12f8150)) own<void, uint32_t>(before, 0, 1);
    *(uint32_t *)0x12f8150 = (uint32_t)(uintptr_t)self;
    call<void>(0x66db80, self);
    self->at(0x94) |= 0x400000;
    call<void, uint32_t, Window *>(0x6b1330, (void *)(uintptr_t)self->at(0x180), 4, self);
    call<void, uint32_t, Window *>(0x6b1330, (void *)(uintptr_t)self->at(0x184), 6, self);
    call<void, uint32_t, Window *>(0x6b1330, (void *)(uintptr_t)self->at(0x188), 7, self);
    call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x642910, self, 0, 1, 3, 3, 0, 0);
    call<void, uint32_t, uint32_t>(0x6b1330, self, 4, game(0x12f83f0));
    return self;
}
static const uint8_t thing_picture_window_original[] = {0x6a, 0xff, 0x68, 0x89, 0x7f, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThingPictureWindow::Build", 0x66fa40, thing_picture_window_original, &thing_picture_window_build, &g_thing_picture_windows);

// ---- DayLighting::SetKeys(this) (0x4284B0): the keys of the park's lighting through the day -------------------------------------------------------
// thiscall, no arguments. Every one of its 36 curves (16 bytes each from +0x420) is emptied (its count, +8, 0); then keys are added, in order:
// to one curve (0x426790 on the curve: a time of day as a fraction of it, and a value) or to three at once from a colour (0x428450: a time in
// hours, which three curves (n to n+2 of those from +0x420), the colour whose three values they take). With the fixed lighting flag (+0x669) the keys are
// few and the day never moves on (+0x660 0, +0x664 99999); otherwise a whole day's (+0x660 20/24, +0x664 7/24). The keys are the game's own.
struct LightStep {
    uint16_t on;   // the curve's place, or 0 for a colour's three
    uint32_t time, value, colour;
};
static const LightStep lights_indoors[] = {
    {0x4c0, 0x3ec00000, 0x3f000000, 0}, {0x420, 0x3ec00000, 0xbf490fdb, 0}, {0x4d0, 0x3ec00000, 0x00000000, 0}, {0x4e0, 0x3ec00000, 0x00000000, 0},
    {0x4f0, 0x3ec00000, 0x3f800000, 0}, {0x500, 0x3ec00000, 0x3f266666, 0}, {0x510, 0x3ec00000, 0x3f570a3d, 0}, {0, 0x41100000, 1, 0x1103b78},
    {0, 0x41100000, 4, 0x10ec600}, {0, 0x41100000, 7, 0x10ec610}
};

static const LightStep lights_outdoors[] = {
    {0x4d0, 0x00000000, 0x00000000, 0}, {0x4d0, 0x3e955555, 0x00000000, 0}, {0x4d0, 0x3eaaaaab, 0x3d300000, 0}, {0x4d0, 0x3f0aaaab, 0x3f000000, 0},
    {0x4d0, 0x3f555555, 0x3f3b0000, 0}, {0x4d0, 0x3f600000, 0x3f5c0000, 0}, {0x4d0, 0x3f655555, 0x3f800000, 0}, {0x4d0, 0x3f65555c, 0x00000000, 0},
    {0x4e0, 0x3ec00000, 0x3f800000, 0}, {0x4e0, 0x3f577777, 0x3f800000, 0}, {0x4e0, 0x3f588889, 0x00000000, 0}, {0x4e0, 0x3f7aaaab, 0x00000000, 0},
    {0x4f0, 0x3ec00000, 0x3f800000, 0}, {0x4f0, 0x3f577777, 0x3f800000, 0}, {0x4f0, 0x3f588889, 0x00000000, 0}, {0x4f0, 0x3f5aaaab, 0x00000000, 0},
    {0x4f0, 0x3f5bbbbc, 0x3f800000, 0}, {0x4f0, 0x3f7aaaab, 0x3f800000, 0}, {0x520, 0x00000000, 0x3ea3d70a, 0}, {0x530, 0x00000000, 0x3ec51eb8, 0},
    {0x540, 0x00000000, 0x3f000000, 0}, {0x520, 0x3ea00000, 0x3ea3d70a, 0}, {0x530, 0x3ea00000, 0x3ec51eb8, 0}, {0x540, 0x3ea00000, 0x3f000000, 0},
    {0x520, 0x3eb55555, 0x3fd9999a, 0}, {0x530, 0x3eb55555, 0x3fc51eb8, 0}, {0x540, 0x3eb55555, 0x3f8a3d71, 0}, {0x520, 0x3eeaaaab, 0x3fb9999a, 0},
    {0x530, 0x3eeaaaab, 0x3ff33333, 0}, {0x540, 0x3eeaaaab, 0x40033333, 0}, {0x520, 0x3f2aaaab, 0x3fb9999a, 0}, {0x530, 0x3f2aaaab, 0x3ff33333, 0},
    {0x540, 0x3f2aaaab, 0x40033333, 0}, {0x520, 0x3f400000, 0x3fdf5c29, 0}, {0x530, 0x3f400000, 0x3fc00000, 0}, {0x540, 0x3f400000, 0x3fb33333, 0},
    {0x520, 0x3f5aaaab, 0x3ea3d70a, 0}, {0x530, 0x3f5aaaab, 0x3ec51eb8, 0}, {0x540, 0x3f5aaaab, 0x3f000000, 0}, {0x550, 0x00000000, 0x3e99999a, 0},
    {0x550, 0x3ea00000, 0x3e99999a, 0}, {0x550, 0x3eb55555, 0x3f19999a, 0}, {0x550, 0x3eeaaaab, 0x3f000000, 0}, {0x550, 0x3f2aaaab, 0x3f000000, 0},
    {0x550, 0x3f400000, 0x3f28f5c3, 0}, {0x550, 0x3f5aaaab, 0x3e99999a, 0}, {0x560, 0x00000000, 0x3f43d70a, 0}, {0x570, 0x00000000, 0x3f666666, 0},
    {0x580, 0x00000000, 0x3f733333, 0}, {0x560, 0x3ea00000, 0x3f43d70a, 0}, {0x570, 0x3ea00000, 0x3f666666, 0}, {0x580, 0x3ea00000, 0x3f733333, 0},
    {0x560, 0x3eb55555, 0x3fae147b, 0}, {0x570, 0x3eb55555, 0x3fab851f, 0}, {0x580, 0x3eb55555, 0x3f35c28f, 0}, {0x560, 0x3eeaaaab, 0x3f75c28f, 0},
    {0x570, 0x3eeaaaab, 0x3f933333, 0}, {0x580, 0x3eeaaaab, 0x3f333333, 0}, {0x560, 0x3f2aaaab, 0x3f75c28f, 0}, {0x570, 0x3f2aaaab, 0x3f933333, 0},
    {0x580, 0x3f2aaaab, 0x3f333333, 0}, {0x560, 0x3f400000, 0x3faccccd, 0}, {0x570, 0x3f400000, 0x3f947ae1, 0}, {0x580, 0x3f400000, 0x3f333333, 0},
    {0x560, 0x3f5aaaab, 0x3f43d70a, 0}, {0x570, 0x3f5aaaab, 0x3f666666, 0}, {0x580, 0x3f5aaaab, 0x3f733333, 0}, {0x590, 0x00000000, 0x3f6e147b, 0},
    {0x590, 0x3ea00000, 0x3f6e147b, 0}, {0x590, 0x3eb55555, 0x3f333333, 0}, {0x590, 0x3eeaaaab, 0x3f19999a, 0}, {0x590, 0x3f2aaaab, 0x3f19999a, 0},
    {0x590, 0x3f400000, 0x3f333333, 0}, {0x590, 0x3f5aaaab, 0x3f6e147b, 0}, {0x5a0, 0x00000000, 0x3f800000, 0}, {0x5b0, 0x00000000, 0x3f19999a, 0},
    {0x5c0, 0x00000000, 0x3f8b851f, 0}, {0x5d0, 0x00000000, 0x3fa66666, 0}, {0x5e0, 0x00000000, 0x3f800000, 0}, {0x5f0, 0x00000000, 0x3f800000, 0},
    {0x600, 0x00000000, 0x3f800000, 0}, {0x610, 0x00000000, 0x00000000, 0}, {0x620, 0x00000000, 0x42880000, 0}, {0x630, 0x00000000, 0x3f800000, 0},
    {0x640, 0x00000000, 0x3f800000, 0}, {0x500, 0x00000000, 0x3f266666, 0}, {0x500, 0x3eaaaaab, 0x3f266666, 0}, {0x500, 0x3eb55555, 0x3e2e147b, 0},
    {0x500, 0x3f000000, 0x3e99999a, 0}, {0x500, 0x3f200000, 0x3e99999a, 0}, {0x500, 0x3f400000, 0x3df5c28f, 0}, {0x500, 0x3f600000, 0x3f266666, 0},
    {0x510, 0x00000000, 0x3f570a3d, 0}, {0x510, 0x3eaaaaab, 0x3f570a3d, 0}, {0x510, 0x3eb55555, 0x3f30a3d7, 0}, {0x510, 0x3f000000, 0x3f30a3d7, 0},
    {0x510, 0x3f200000, 0x3f333333, 0}, {0x510, 0x3f400000, 0x3f570a3d, 0}, {0x510, 0x3f600000, 0x3f570a3d, 0}, {0x4c0, 0x00000000, 0x3f4ccccd, 0},
    {0x4c0, 0x3e955555, 0x3f4ccccd, 0}, {0x4c0, 0x3e977777, 0x3f000000, 0}, {0x4c0, 0x3f500000, 0x3f000000, 0}, {0x4c0, 0x3f533333, 0x3f000000, 0},
    {0x4c0, 0x3f588889, 0x3f666666, 0}, {0x4c0, 0x3f5aaaab, 0x3f666666, 0}, {0x4c0, 0x3f5bbbbc, 0x3f000000, 0}, {0x4c0, 0x3f7aaaab, 0x3f000000, 0},
    {0x420, 0x00000000, 0xc0490fdb, 0}, {0x420, 0x3e955555, 0xbfbf0243, 0}, {0x420, 0x3ebaaaab, 0xbf71463b, 0}, {0x420, 0x3f0aaaab, 0x00000000, 0},
    {0x420, 0x3f4aaaab, 0x3f71463b, 0}, {0x420, 0x3f588889, 0x3fbf0243, 0}, {0x420, 0x3f7fe4b1, 0x40490fdb, 0}, {0, 0x00000000, 1, 0x1103b78},
    {0, 0x40e00000, 1, 0x1103b78}, {0, 0x40eccccd, 1, 0x10ec620}, {0, 0x41500000, 1, 0x10ec650}, {0, 0x419e0000, 1, 0x10ec680},
    {0, 0x41a26666, 1, 0x1103b78}, {0, 0x41a80000, 1, 0x1103b78}, {0, 0x41bb999a, 1, 0x1103b78}, {0, 0x00000000, 4, 0x10ec600},
    {0, 0x40e00000, 4, 0x10ec600}, {0, 0x40f4cccd, 4, 0x10ec630}, {0, 0x41500000, 4, 0x10ec660}, {0, 0x419e0000, 4, 0x10ec690},
    {0, 0x41a26666, 4, 0x10ec600}, {0, 0x41bc0000, 4, 0x10ec600}, {0, 0x00000000, 7, 0x10ec610}, {0, 0x40e00000, 7, 0x10ec610},
    {0, 0x40f4cccd, 7, 0x10ec640}, {0, 0x41500000, 7, 0x10ec670}, {0, 0x419e0000, 7, 0x10ec6a0}, {0, 0x41a26666, 7, 0x10ec610},
    {0, 0x41bc0000, 7, 0x10ec610}, {0x650, 0x00000000, 0x3de147ae, 0}, {0x650, 0x3e800000, 0x3de147ae, 0}, {0x650, 0x3e99999a, 0x3fc00000, 0},
    {0x650, 0x3f0aaaab, 0x40400000, 0}, {0x650, 0x3f555555, 0x3f99999a, 0}, {0x650, 0x3f600000, 0x3de147ae, 0}, {0x650, 0x3f7aaaab, 0x3de147ae, 0}
};

static void add_light_keys(uint8_t *self, const LightStep *steps, size_t count) {
    for (size_t k = 0; k < count; k++) {
        const LightStep &s = steps[k];
        if (s.on) call<void, uint32_t, uint32_t>(0x426790, self + s.on, s.time, s.value);
        else call<void, uint32_t, uint32_t, uint32_t>(0x428450, self, s.time, s.value, s.colour);
    }
}
static volatile long g_day_lightings;
static void __fastcall day_lighting_set_keys(uint8_t *self) {
    g_day_lightings++;
    for (uint32_t k = 0; k < 0x24; k++) *(uint32_t *)(self + 0x428 + 0x10 * k) = 0;
    if (self[0x669]) {
        add_light_keys(self, lights_indoors, sizeof lights_indoors / sizeof *lights_indoors);
        *(uint32_t *)(self + 0x660) = 0, *(uint32_t *)(self + 0x664) = 0x47c34f80;
    } else {
        add_light_keys(self, lights_outdoors, sizeof lights_outdoors / sizeof *lights_outdoors);
        *(uint32_t *)(self + 0x660) = 0x3f555555, *(uint32_t *)(self + 0x664) = 0x3e955555;
    }
}
static const uint8_t day_lighting_original[] = {0x56, 0x8b, 0xf1, 0x8d, 0x86, 0x28, 0x04, 0x00, 0x00, 0xb9, 0x24, 0x00, 0x00};
REWRITE("DayLighting::SetKeys", 0x4284b0, day_lighting_original, &day_lighting_set_keys, &g_day_lightings);

// ---- DayLighting::SetStillKeys(this) (0x428FB0): the keys of a lighting that does not move with the day ----------------------------------------
// thiscall, no arguments; as SetKeys, its curves emptied and keys added in order, two the same either way, then the rest by the fixed lighting
// flag (+0x669), all at 9 o'clock. With it set the day stands still at 0 (+0x660 0, +0x664 99999); without, it runs from 99999 to -99999.
static const LightStep still_lights_first[] = {
    {0x4c0, 0x3ec00000, 0x3f000000, 0}, {0x420, 0x3ec00000, 0xbf490fdb, 0}
};
static const LightStep still_lights_indoors[] = {
    {0x4d0, 0x3ec00000, 0x00000000, 0}, {0x4e0, 0x3ec00000, 0x00000000, 0}, {0x4f0, 0x3ec00000, 0x3f800000, 0}, {0x500, 0x3ec00000, 0x3e19999a, 0},
    {0x510, 0x3ec00000, 0x3e800000, 0}, {0, 0x41100000, 1, 0x1103b78}, {0, 0x41100000, 4, 0x10ec600}, {0, 0x41100000, 7, 0x10ec610}
};
static const LightStep still_lights_outdoors[] = {
    {0x4d0, 0x3ec00000, 0x3f000000, 0}, {0x4e0, 0x3ec00000, 0x3f800000, 0}, {0x4f0, 0x3ec00000, 0x3f800000, 0}, {0x500, 0x3ec00000, 0x3e8f5c29, 0},
    {0x510, 0x3ec00000, 0x3f266666, 0}, {0, 0x41100000, 1, 0x10ec650}, {0, 0x41100000, 4, 0x10ec660}, {0, 0x41100000, 7, 0x10ec670}
};
static volatile long g_still_day_lightings;
static void __fastcall day_lighting_set_still_keys(uint8_t *self) {
    g_still_day_lightings++;
    for (uint32_t k = 0; k < 0x24; k++) *(uint32_t *)(self + 0x428 + 0x10 * k) = 0;
    add_light_keys(self, still_lights_first, sizeof still_lights_first / sizeof *still_lights_first);
    if (self[0x669]) {
        add_light_keys(self, still_lights_indoors, sizeof still_lights_indoors / sizeof *still_lights_indoors);
        *(uint32_t *)(self + 0x660) = 0, *(uint32_t *)(self + 0x664) = 0x47c34f80;
    } else {
        add_light_keys(self, still_lights_outdoors, sizeof still_lights_outdoors / sizeof *still_lights_outdoors);
        *(uint32_t *)(self + 0x660) = 0x47c34f80, *(uint32_t *)(self + 0x664) = 0xc7c34f80;
    }
}
static const uint8_t still_day_lighting_original[] = {0x56, 0x8b, 0xf1, 0x8d, 0x86, 0x28, 0x04, 0x00, 0x00, 0xb9, 0x24, 0x00, 0x00};
REWRITE("DayLighting::SetStillKeys", 0x428fb0, still_day_lighting_original, &day_lighting_set_still_keys, &g_still_day_lightings);

// ---- Startup::MakeEverything() (0x4787C0): the game's parts made at start-up, in order, the loading screen moved on as it goes ------------------
// cdecl, no arguments; gives what its last step (0x4775A0, gone to, not called) gives. Its 82 steps, in the game's order, are each one of: the
// loading screen (0x12F5770) told how far along it is (0x617600: 0, then a tenth, two, ... nine); a function of the game's called on its own;
// one called on the object a global of the game's holds; or one called on what the step before it gave (that step a function on its own).
enum StartKind : uint8_t { Progress, Free, OnGlobal, OnGiven };
struct StartStep {
    StartKind kind;
    uint32_t at;     // the function (or, for Progress, how far along: a float's bits)
    uint32_t with;   // OnGlobal: the global; OnGiven: the function giving the object
};
static const StartStep start_steps[] = {
    {Progress, 0x3dcccccd, 0}, {Free, 0xa1f980, 0}, {Free, 0x436190, 0}, {Free, 0x8f92b0, 0}, {Free, 0x4097e0, 0}, {Free, 0x40d4c0, 0},
    {Free, 0x42d860, 0}, {Free, 0x853630, 0}, {Free, 0x876530, 0}, {Free, 0x9836a0, 0}, {Free, 0x499e90, 0}, {Free, 0x49a910, 0},
    {Free, 0x7fa9c0, 0}, {Free, 0x477410, 0}, {Progress, 0x3e4ccccd, 0}, {Free, 0x4d0ed0, 0}, {Free, 0xb916a0, 0}, {Free, 0x477a90, 0},
    {Free, 0xb74a70, 0}, {Free, 0x477e10, 0}, {Free, 0xaa1b10, 0}, {Free, 0x8e3620, 0}, {Free, 0x49e0f0, 0}, {Free, 0x4772f0, 0},
    {Progress, 0x3e99999a, 0}, {Free, 0x478540, 0}, {Progress, 0x3ecccccd, 0}, {Free, 0x4774d0, 0}, {Free, 0x477d50, 0}, {Free, 0x4777e0, 0},
    {Free, 0x47eae0, 0}, {Free, 0x4a7190, 0}, {Free, 0xb94390, 0}, {Free, 0xa0b120, 0}, {Progress, 0x3f000000, 0}, {Free, 0x744a10, 0},
    {Free, 0x478600, 0}, {Free, 0xa2a9d0, 0}, {Free, 0xa2d290, 0}, {Free, 0xb34180, 0}, {Free, 0xb129d0, 0}, {Progress, 0x3f19999a, 0},
    {Free, 0x478760, 0}, {Free, 0x964eb0, 0}, {OnGlobal, 0x9831c0, 0x13412dc}, {OnGiven, 0x87f2b0, 0x8839b0}, {Progress, 0x3f333333, 0},
    {OnGlobal, 0x4a4950, 0x12f4b1c}, {OnGlobal, 0xb935a0, 0x13d0200}, {OnGlobal, 0xb329c0, 0x13ce934}, {OnGlobal, 0xb11320, 0x13ce71c},
    {OnGlobal, 0xa2aef0, 0x1342788}, {OnGlobal, 0xa2a200, 0x134276c}, {Progress, 0x3f4ccccd, 0}, {OnGiven, 0x731e10, 0x477710},
    {OnGiven, 0x73a660, 0x477900}, {Free, 0x726060, 0}, {Progress, 0x3f666666, 0}, {OnGiven, 0xac3a80, 0x477870}, {OnGiven, 0xba5a90, 0x477240},
    {OnGlobal, 0xa0b1c0, 0x13422b0}, {Free, 0xb96ef0, 0}, {Free, 0xa0e1b0, 0}, {Free, 0x9ec270, 0}, {Free, 0x4b7000, 0}, {Free, 0x4e0eb0, 0},
    {Free, 0x9f4210, 0}, {Free, 0x477680, 0}, {Free, 0x5435a0, 0}, {Free, 0x4779c0, 0}, {Free, 0xa28a40, 0}, {Free, 0x9db400, 0},
    {Free, 0x757d10, 0}, {OnGlobal, 0x410750, 0x1103a88}, {Free, 0x477b20, 0}, {Free, 0x4771b0, 0}, {Free, 0x815470, 0}, {Free, 0x9df0e0, 0},
    {Free, 0x477cc0, 0}, {Free, 0x477bd0, 0}, {Free, 0x477100, 0}, {Free, 0x4775a0, 0}
};
static volatile long g_start_ups;
static uint32_t __cdecl startup_make_everything() {
    g_start_ups++;
    uint32_t given = 0;
    for (const StartStep &s : start_steps) {
        switch (s.kind) {
        case Progress: call<void, uint32_t, uint32_t>(0x617600, (void *)(uintptr_t)game(0x12f5770), 0, s.at); break;
        case Free: given = ((uint32_t(__cdecl *)())(uintptr_t)s.at)(); break;
        case OnGlobal: given = call<uint32_t>(s.at, (void *)(uintptr_t)game(s.with)); break;
        case OnGiven: given = call<uint32_t>(s.at, (void *)(uintptr_t)((uint32_t(__cdecl *)())(uintptr_t)s.with)()); break;
        }
    }
    return given;
}
static const uint8_t startup_original[] = {0x8b, 0x0d, 0x70, 0x57, 0x2f, 0x01, 0x68, 0xcd, 0xcc, 0xcc, 0x3d, 0x6a, 0x00};
REWRITE("Startup::MakeEverything", 0x4787c0, startup_original, &startup_make_everything, &g_start_ups);

// ---- RecordFile*::Write(this) (0xCB0BE0, 0xCB0510, 0xCB0A20): three records written out, field by field -------------------------------------
// thiscall, no arguments, gives a flag in al (the rest of eax as the game leaves it). Nothing is written while the stream (its pointer kept at
// `stream`) has an error (+0x14): eax is then the stream with al nought. Otherwise a writer is made (0xC56D00, fastcall: where to keep it, the
// record's room at `room`, the record's size in bytes), each field described (0xC51360 on the writer: where, how many bytes, three noughts) and
// written (0xC53340), and the writer finished (0xC50AA0, then 0xC501D0 with 0): al one, the rest as 0xC501D0 left it. The third first readies
// its stream (0xC55040).
struct RecordField {
    uint8_t at, size;
};
static uint32_t write_record(uint8_t *self, uint32_t stream, uint32_t room, uint32_t bytes, const RecordField *fields, size_t count) {
    const uint32_t kept = *(uint32_t *)(self + stream);
    if (*(uint32_t *)(uintptr_t)(kept + 0x14)) return kept & ~0xffu;
    void *writer;
    ((void(__fastcall *)(void **, void *, uint32_t))0xc56d00)(&writer, self + room, bytes);
    for (size_t k = 0; k < count; k++)
        call<void, uint32_t>(0xc53340, writer, call<uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t>(0xc51360, writer, self + fields[k].at, fields[k].size, 0, 0, 0));
    call<void>(0xc50aa0, writer);
    return (call<uint32_t, uint32_t>(0xc501d0, writer, 0) & ~0xffu) | 1;
}
static const RecordField record46_fields[] = {{0, 4}, {4, 2}, {6, 2}, {8, 2}, {10, 2}, {12, 2}, {14, 2}, {16, 4}, {20, 4}, {24, 4}, {28, 2}, {30, 2}, {32, 2},
                                              {34, 2}, {36, 2}, {40, 4}, {44, 4}};
static const RecordField record30_fields[] = {{0, 4}, {4, 2}, {6, 2}, {8, 2}, {10, 2}, {12, 2}, {16, 4}, {20, 4}, {24, 4}, {28, 2}, {30, 2}};
static const RecordField record22_fields[] = {{0, 4}, {4, 2}, {6, 2}, {8, 2}, {10, 2}, {12, 4}, {16, 4}, {20, 2}};
static volatile long g_record46_writes, g_record30_writes, g_record22_writes;
static uint32_t __fastcall record46_write(uint8_t *self) {
    g_record46_writes++;
    return write_record(self, 0x30, 0x34, 46, record46_fields, sizeof record46_fields / sizeof *record46_fields);
}
static uint32_t __fastcall record30_write(uint8_t *self) {
    g_record30_writes++;
    return write_record(self, 0x20, 0x24, 30, record30_fields, sizeof record30_fields / sizeof *record30_fields);
}
static uint32_t __fastcall record22_write(uint8_t *self) {
    g_record22_writes++;
    call<void>(0xc55040, (void *)(uintptr_t)*(uint32_t *)(self + 0x18));
    return write_record(self, 0x18, 0x1c, 22, record22_fields, sizeof record22_fields / sizeof *record22_fields);
}
static const uint8_t record46_original[] = {0x51, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x30, 0x8b, 0x48, 0x14, 0x85, 0xc9, 0x74};
static const uint8_t record30_original[] = {0x51, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x20, 0x8b, 0x48, 0x14, 0x85, 0xc9, 0x74};
static const uint8_t record22_original[] = {0x51, 0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x18, 0xe8, 0x14, 0x46, 0xfa, 0xff, 0x8b};
REWRITE("RecordFile46::Write", 0xcb0be0, record46_original, &record46_write, &g_record46_writes);
REWRITE("RecordFile30::Write", 0xcb0510, record30_original, &record30_write, &g_record30_writes);
REWRITE("RecordFile22::Write", 0xcb0a20, record22_original, &record22_write, &g_record22_writes);

// ---- ModeWindows::Show(this, mode) (0x70B860): which of fourteen windows show, by the mode ----------------------------------------------------
// thiscall, ret 4. In mode 7 the one at +0x15C shows (0x6AFC20), the one at +0x158 hides (0x6B0990) and the twelve from +0x160 to +0x18C
// show. In any other mode the twelve hide, and of the first two the one the settings' bit 1 (+0x68 of the game's settings, 0x1305DD8, made by
// 0x6C1DA0 when there are none yet) picks shows, +0x158 when it is set and +0x15C when not, the other hiding.
static volatile long g_mode_windows;
static void __fastcall mode_windows_show(uint8_t *self, void *, uint32_t mode) {
    g_mode_windows++;
    auto window = [&](uint32_t at) { return (void *)(uintptr_t)*(uint32_t *)(self + at); };
    const uint32_t show = 0x6afc20, hide = 0x6b0990;
    if (mode == 7) {
        call<void>(show, window(0x15c));
        call<void>(hide, window(0x158));
        for (uint32_t at = 0x160; at <= 0x18c; at += 4) call<void>(show, window(at));
        return;
    }
    uint8_t *settings = (uint8_t *)(uintptr_t)game(0x1305dd8);
    if (!settings) settings = ((uint8_t *(__cdecl *)())0x6c1da0)();
    const bool second = (*(uint32_t *)(settings + 0x68) >> 1) & 1;
    call<void>(second ? hide : show, window(0x15c));
    call<void>(second ? show : hide, window(0x158));
    for (uint32_t at = 0x160; at <= 0x18c; at += 4) call<void>(hide, window(at));
}
static const uint8_t mode_windows_original[] = {0x83, 0x7c, 0x24, 0x04, 0x07, 0x56, 0x8b, 0xf1, 0x0f, 0x85, 0x9e, 0x00, 0x00};
REWRITE("ModeWindows::Show", 0x70b860, mode_windows_original, &mode_windows_show, &g_mode_windows);

// ---- PartsPanel::SetPage(this, page) (0x701F50): a panel's page, and which of five parts of the game's (0x7048E0) are on for it -----------------
// thiscall, ret 4. Nothing when the page is the one it is on (+0x124); otherwise kept, its byte +0x12C cleared and, for pages up to 10, parts 0,
// 1, 2, 3 and 6 set on or off (0x703E90 on the parts' keeper, fetched each time: the part, on) in that order: page 0 all off (and first the
// terrain's +0x60 cleared, 0x40A090); pages 1 and 3 only 0 and 2 on; 2 and 4 only 1 and 3; from 5 all on.
static volatile long g_parts_pages;
static void __fastcall parts_panel_set_page(uint8_t *self, void *, uint32_t page) {
    g_parts_pages++;
    uint32_t &kept = *(uint32_t *)(self + 0x124);
    if (page == kept) return;
    kept = page, self[0x12c] = 0;
    if (page > 10) return;
    static const uint8_t which[11] = {0, 1, 2, 1, 2, 3, 3, 3, 3, 3, 3};
    static const uint8_t parts[5] = {0, 1, 2, 3, 6};
    static const uint8_t on[4][5] = {{0, 0, 0, 0, 0}, {1, 0, 1, 0, 0}, {0, 1, 0, 1, 0}, {1, 1, 1, 1, 1}};
    const uint8_t kind = which[page];
    if (kind == 0) *(uint32_t *)(((uint8_t *(__cdecl *)())0x40a090)() + 0x60) = 0;
    for (int k = 0; k < 5; k++) call<void, uint32_t, uint32_t>(0x703e90, ((void *(__cdecl *)())0x7048e0)(), parts[k], on[kind][k]);
}
static const uint8_t parts_panel_original[] = {0x8b, 0x44, 0x24, 0x04, 0x3b, 0x81, 0x24, 0x01, 0x00, 0x00, 0x0f, 0x84, 0x2b};
REWRITE("PartsPanel::SetPage", 0x701f50, parts_panel_original, &parts_panel_set_page, &g_parts_pages);

// ---- StepPanel::Refresh(this) (0xA23330): a panel showing one step of what it watches, or that it is global -------------------------------------
// thiscall, no arguments. When what it watches (+0xFC) has a step (+0x84, its record at +8) the three lists (+0x128, +0x12C, +0x120) are given
// the record and the two words after it (+0x124 of each), the title (+0x100, 0x4D7E70) "Step: n" (n from 0xA1ADB0 on what it watches, put in
// by the game's sprintf), the list +0x14C the record's +0x3C selected (0x6A0040), and the fields bound to the record's words from +0x40: number
// fields (0x6A8380) +0x174, +0x184, +0x188, +0x18C, +0x190 and +0x19C (from +0x40, +0x48 ... +0x58) and the flag fields (0x6ABD60, with 1)
// +0x17C at +0x44 and +0x1A4 at +0x5C. Without a step all get nought and the title "Global". Then +0x134 and +0x130 are refreshed (0xA21490,
// 0xA20AA0).
static volatile long g_step_panels;
static void __fastcall step_panel_refresh(uint8_t *self, void *) {
    g_step_panels++;
    auto part = [&](uint32_t at) { return (void *)(uintptr_t)*(uint32_t *)(self + at); };
    const uint8_t *const watched = (const uint8_t *)part(0xfc);
    const uint8_t *const step = (const uint8_t *)(uintptr_t)*(const uint32_t *)(watched + 0x84);
    uint8_t *const record = step ? (uint8_t *)(uintptr_t)*(const uint32_t *)(step + 8) : nullptr;   // (a step always has one)
    auto in_record = [&](uint32_t at) { return record ? record + at : nullptr; };
    *(uint8_t **)((uint8_t *)part(0x128) + 0x124) = in_record(0);
    *(uint8_t **)((uint8_t *)part(0x12c) + 0x124) = in_record(4);
    *(uint8_t **)((uint8_t *)part(0x120) + 0x124) = in_record(8);
    char title[0x30];
    if (record) {
        ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(title, (const char *)0xf88984, call<int>(0xa1adb0, (void *)watched));
        call<void, const char *>(0x4d7e70, part(0x100), title);
    } else {
        call<void, const char *>(0x4d7e70, part(0x100), (const char *)0xf8897c);
    }
    call<void, uint32_t>(0x6a0040, part(0x14c), record ? *(uint32_t *)(record + 0x3c) : 0);
    call<void, uint8_t *>(0x6a8380, part(0x174), in_record(0x40));
    call<void, uint8_t *, uint32_t>(0x6abd60, part(0x17c), in_record(0x44), 1);
    static const uint16_t numbers[][2] = {{0x184, 0x48}, {0x188, 0x4c}, {0x18c, 0x50}, {0x190, 0x54}, {0x19c, 0x58}};
    for (const auto &n : numbers) call<void, uint8_t *>(0x6a8380, part(n[0]), in_record(n[1]));
    call<void, uint8_t *, uint32_t>(0x6abd60, part(0x1a4), in_record(0x5c), 1);
    call<void>(0xa21490, part(0x134));
    call<void>(0xa20aa0, part(0x130));
}
static const uint8_t step_panel_original[] = {0x83, 0xec, 0x38, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x56, 0x8b, 0xf1, 0x89, 0x44};
REWRITE("StepPanel::Refresh", 0xa23330, step_panel_original, &step_panel_refresh, &g_step_panels);

// ---- ParkGraphs::Restart(this) (0x707070): the park rated again and every graph given its latest value once more -------------------------------
// thiscall, no arguments. The park is rated (0x705200) and 0x704CF0 run; the latest value (the word at the index, +4, of the values, +0) of five
// graphs (+0x60, +0x74, +0xB0, +0x9C, +0x88) set to nought; the game's 0x40DA80 object told of +0x50 (0x7B5010); and the thirteen graphs from
// +0x60 to +0x150 (0x14 bytes each) pushed their latest value again (0x611AF0), but +0x100 nought.
static volatile long g_park_graph_restarts;
static void __fastcall park_graphs_restart(uint8_t *self, void *) {
    g_park_graph_restarts++;
    call<void>(0x705200, self);
    call<void>(0x704cf0, self);
    auto latest = [&](uint32_t graph) -> uint32_t & {
        return ((uint32_t *)(uintptr_t)*(uint32_t *)(self + graph))[*(uint32_t *)(self + graph + 4)];
    };
    for (uint32_t graph : {0x60u, 0x74u, 0xb0u, 0x9cu, 0x88u}) latest(graph) = 0;
    call<void, uint8_t *>(0x7b5010, ((void *(__cdecl *)())0x40da80)(), self ? self + 0x50 : nullptr);
    for (uint32_t graph = 0x60; graph <= 0x150; graph += 0x14) call<void, uint32_t>(0x611af0, self + graph, graph == 0x100 ? 0 : latest(graph));
}
static const uint8_t park_graphs_original[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x85, 0xe1, 0xff, 0xff, 0x8b, 0xce};
REWRITE("ParkGraphs::Restart", 0x707070, park_graphs_original, &park_graphs_restart, &g_park_graph_restarts);

// ---- SharedStates::Construct(this, room) (0xC0BED0): the keeper of the shared render states, and every state's default -------------------------
// thiscall, ret 4, gives this. Known to the game from then on (0x13E3318). Its kind (0xFAFADC), its pool (+4: 0xCA2030 with 1; then given a block
// of `room` bytes from the aligned allocator 0xBCDFD0, kept at +0x60 too, by 0xCA2060), eleven empty lists (from +0x64, 0x18 bytes each: the
// first word pointing at the fourth, the fifth at the list itself) and then, 67 times, a default state made (0xC0AEE0: on what to copy from, a
// word with the state's kind in its low byte and the rest of `room`'s word above it) into its place from +0x16C (all of +0x16C to +0x278
// emptied first). Each copies its value from a zeroed room of sixteen bytes holding it, but kind 28 from the game's table at 0x10F2FA0.
struct SharedDefault {
    uint8_t kind;
    uint16_t at;
    uint32_t value;
};
static const SharedDefault shared_defaults[] = {
    {31, 0x16c, 0x1}, {31, 0x170, 0x1}, {2, 0x174, 0x0}, {0, 0x178, 0x0}, {5, 0x17c, 0x0}, {34, 0x180, 0x2}, {29, 0x184, 0x0}, {34, 0x188, 0x2},
    {34, 0x18c, 0x2}, {29, 0x190, 0x0}, {2, 0x194, 0x0}, {31, 0x198, 0x1}, {31, 0x19c, 0x1}, {35, 0x1a0, 0x4}, {32, 0x1a4, 0x1}, {32, 0x1a8, 0x2},
    {32, 0x1ac, 0x1}, {0, 0x1b0, 0x0}, {18, 0x1b4, 0x0}, {8, 0x1b8, 0x0}, {8, 0x1bc, 0x0}, {5, 0x1d0, 0x0}, {35, 0x1c0, 0x4}, {32, 0x1c4, 0x1},
    {32, 0x1c8, 0x2}, {32, 0x1cc, 0x1}, {34, 0x1d4, 0x2}, {29, 0x1d8, 0x0}, {34, 0x1dc, 0x2}, {34, 0x1e0, 0x2}, {29, 0x1e4, 0x0}, {32, 0x1e8, 0x1},
    {33, 0x1ec, 0xff}, {28, 0x1f0, 0}, {36, 0x1f4, 0x0}, {2, 0x1f8, 0x1}, {3, 0x1fc, 0x5}, {29, 0x200, 0x0}, {2, 0x204, 0x0},
    {4, 0x208, 0xffffffff}, {29, 0x20c, 0xf}, {6, 0x210, 0x1}, {4, 0x214, 0xffffffff}, {1, 0x218, 0x1}, {4, 0x21c, 0x0}, {2, 0x220, 0x1},
    {8, 0x224, 0x3f800000}, {2, 0x228, 0x0}, {30, 0x22c, 0x0}, {4, 0x230, 0x0}, {2, 0x234, 0x0}, {29, 0x238, 0xffffffff}, {8, 0x23c, 0x3f800000},
    {2, 0x240, 0x0}, {29, 0x244, 0x0}, {1, 0x248, 0x2}, {4, 0x24c, 0xffffffff}, {2, 0x250, 0x0}, {2, 0x254, 0x1}, {2, 0x258, 0x0}, {2, 0x25c, 0x0},
    {2, 0x260, 0x1}, {3, 0x264, 0x4}, {2, 0x268, 0x1}, {29, 0x26c, 0x0}, {2, 0x270, 0x1}, {2, 0x274, 0x0}
};
static volatile long g_shared_states;
static uint8_t *__fastcall shared_states_construct(uint8_t *self, void *, uint32_t room) {
    g_shared_states++;
    auto word = [&](uint32_t at) -> uint32_t & { return *(uint32_t *)(self + at); };
    word(0) = 0xfafadc;
    call<void, uint32_t>(0xca2030, self + 4, 1);
    word(0x60) = 0;
    for (uint32_t list = 0x64; list < 0x16c; list += 0x18) {
        word(list + 4) = word(list + 8) = word(list + 0xc) = word(list + 0x14) = 0;
        word(list + 0x10) = (uint32_t)(uintptr_t)(self + list), word(list) = (uint32_t)(uintptr_t)(self + list + 0xc);
    }
    *(uint32_t *)0x13e3318 = (uint32_t)(uintptr_t)self;
    void *const block = ((void *(__cdecl *)(uint32_t))0xbcdfd0)(room);
    word(0x60) = (uint32_t)(uintptr_t)block;
    call<void, void *, uint32_t>(0xca2060, self + 4, block, room);
    memset(self + 0x16c, 0, 0x278 - 0x16c);
    for (const SharedDefault &d : shared_defaults) {
        uint32_t value[4] = {d.value, 0, 0, 0};
        const void *from = d.kind == 28 ? (const void *)0x10f2fa0 : (const void *)value;
        word(d.at) = call<uint32_t, uint32_t>(0xc0aee0, (void *)from, (room & 0xffff0000u) | d.kind);
    }
    return self;
}
static const uint8_t shared_states_original[] = {0x6a, 0xff, 0x68, 0x7b, 0xf0, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SharedStates::Construct", 0xc0bed0, shared_states_original, &shared_states_construct, &g_shared_states);
