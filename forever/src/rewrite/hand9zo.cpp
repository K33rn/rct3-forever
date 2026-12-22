// Hand-written batch 9zo: more constructors and destructors written from understanding (see CLAUDE.md), checked by
// tools/equiv/tests/hand9zo.inc.
#include "rewrite.h"
#include "window_pages.h"
#include "streams.h"
#include "in_place_call.h"
#include <initializer_list>

// ---- Three ways a mover is made (0x84AE30 empty, 0x84BF60 as another is, 0x84C160 for a thing) -------------------------------------------------
// Each: its vtable (0xF77DC0); its three references (+4 its own, of kind 0xF3815C, always to nothing by the empty handle; +0x54 its place's, kind
// 0xF2776C; +0x70 its target's, kind 0xF77DB8), its two records (+0x20, +0xC4) made, its positions (+0x3C, +0x48) nought, its counts and flags
// cleared, +0xEC set, and itself put first in the movers' list (0x846590 gives it, made when need be), where it is kept (+0xE8).
namespace {
// a reference (the base reference 0xF26AE0 made by in_place) to nothing, by the empty handle or by nothing's own, of a kind, not yet looked at
void reference_empty(uint8_t *at, uint32_t kind, bool by_empty_handle) {
    if (by_empty_handle)
        in_place::reference_null((uint32_t *)at);
    else
        in_place::reference_to((uint32_t *)at, nullptr);
    *(uint32_t *)at = kind, *(uint32_t *)(at + 0x14) = 0, at[0x18] = 1;
}
void mover_started(Window *self, bool place_by_empty_handle, bool target_by_empty_handle) {
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf77dc0;
    reference_empty(at + 4, 0xf3815c, true);
    call<void>(0x827510, at + 0x20);
    for (uint32_t k = 0x3c; k <= 0x50; k += 4) self->at(k) = 0;
    reference_empty(at + 0x54, 0xf2776c, place_by_empty_handle);
    reference_empty(at + 0x70, 0xf77db8, target_by_empty_handle);
}
void mover_cleared(Window *self) {
    uint8_t *const at = (uint8_t *)self;
    self->at(0xb0) = 0, self->at(0xb4) = 0, self->at(0xb8) = 0;
    at[0xbc] = 0, at[0xbd] = 0, at[0xc0] = 0;
    call<void>(0x827510, at + 0xc4);
    at[0xec] = 1;
}
void mover_listed(Window *self) {
    void *const movers = ((void *(__cdecl *)())0x846590)();
    self->at(0xe8) = call<uint32_t, void *>(0x846410, movers, self);
}
}   // namespace

static volatile long g_movers_made;
// 0x84AE30: thiscall, no arguments; its place and target references by nothing's own handle; its slots (+0x98, +0x9C, +0xA4) none (-1)
static void *__fastcall mover_construct(Window *self) {
    g_movers_made++;
    uint8_t *const at = (uint8_t *)self;
    mover_started(self, false, false);
    at[0x8c] = 0, self->at(0x90) = 0, at[0x94] = 0;
    self->at(0x98) = 0xffffffff, self->at(0x9c) = 0xffffffff, self->at(0xa0) = 0, self->at(0xa4) = 0xffffffff;
    at[0xa8] = 0, self->at(0xac) = 0;
    mover_cleared(self);
    mover_listed(self);
    return self;
}
// 0x84BF60: thiscall, ret 4 (the mover copied); its references by the empty handle. Placed as the other is (0x84AFE0 given the other's place's
// first word, its five words +0x24..+0x34, and 1); the other's positions, target (0x8487C0), +0x94's byte, slots +0x98 and +0x9C, +0xA8's byte
// and +0xAC copied.
static void *__fastcall mover_construct_copy(Window *self, void *, const uint8_t *from) {
    g_movers_made++;
    uint8_t *const at = (uint8_t *)self;
    mover_started(self, true, true);
    at[0x8c] = 0, self->at(0x90) = 0, self->at(0xa0) = 0;
    mover_cleared(self);
    const uint32_t *const words = (const uint32_t *)from;
    call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x84afe0, self, **(const uint32_t *const *)(from + 0x20), words[0x24 / 4],
                                                                                         words[0x28 / 4], words[0x2c / 4], words[0x30 / 4], words[0x34 / 4], 1);
    for (uint32_t k = 0x3c; k <= 0x50; k += 4) self->at(k) = words[k / 4];
    call<void, const uint8_t *>(0x8487c0, at + 0x70, from + 0x70);
    at[0x94] = from[0x94];
    self->at(0x98) = words[0x98 / 4], self->at(0x9c) = words[0x9c / 4];
    at[0xa8] = from[0xa8];
    self->at(0xac) = words[0xac / 4];
    mover_listed(self);
    return self;
}
// 0x84C160: thiscall, ret 0xC (the thing, a byte for +0xA8, a word for +0xAC); its place reference by the empty handle, its target's by nothing's
// own; its slots +0x98, +0x9C none (-1). Placed at the thing (0x84AFE0 given the first word of its place (+8's +4), its +0x24, +0x28, +0x2C, +0x1C,
// 0 and 1).
static void *__fastcall mover_construct_for(Window *self, void *, const uint8_t *thing, uint32_t flag, uint32_t word) {
    g_movers_made++;
    uint8_t *const at = (uint8_t *)self;
    mover_started(self, true, false);
    self->at(0x98) = 0xffffffff, self->at(0x9c) = 0xffffffff;
    at[0x8c] = 0, self->at(0x90) = 0, at[0x94] = 0, self->at(0xa0) = 0;
    self->at(0xac) = word, at[0xa8] = (uint8_t)flag;
    mover_cleared(self);
    const uint32_t *const words = (const uint32_t *)thing;
    const uint32_t place = **(const uint32_t *const *)(*(const uint8_t *const *)(thing + 8) + 4);
    call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x84afe0, self, place, words[0x24 / 4], words[0x28 / 4], words[0x2c / 4],
                                                                                         words[0x1c / 4], 0, 1);
    mover_listed(self);
    return self;
}
static const uint8_t mover_construct_original[] = {0x6a, 0xff, 0x68, 0x79, 0x10, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t mover_construct_copy_original[] = {0x6a, 0xff, 0x68, 0x59, 0x11, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t mover_construct_for_original[] = {0x6a, 0xff, 0x68, 0x99, 0x11, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Mover::Construct", 0x84ae30, mover_construct_original, &mover_construct, &g_movers_made);
REWRITE("Mover::ConstructCopy", 0x84bf60, mover_construct_copy_original, &mover_construct_copy, &g_movers_made);
REWRITE("Mover::ConstructFor", 0x84c160, mover_construct_for_original, &mover_construct_for, &g_movers_made);

// ---- References handed over (0x84BB60, 0x55A530) and things made holding them (0xB31B20, 0xB23700) ------------------------------------------
// Each reference handed over is made for the moment: of its kind, to its object (which it also keeps at +0x14), not yet looked at; given to the
// member that keeps one (its own ObjectRef::Assign) and then let go (0x40F730).
namespace {
// (gives back what letting it go did)
uint32_t handed(uint8_t *to, uintptr_t keep, void *object, uint32_t kind) {
    uint32_t reference[7];
    in_place::reference_to(reference, object);
    reference[0] = kind, reference[5] = (uint32_t)(uintptr_t)object, ((uint8_t *)reference)[0x18] = 1;
    call<void, uint32_t *>(keep, to, reference);
    return call<uint32_t>(0x40f730, reference);
}
}   // namespace

// 0x84BB60: thiscall, ret 8 (a target, the one copied): the other's +0x44 reference taken (0x532A80), its +0x60 (seven words) and +0x7C (three)
// copied; its +0x94 reference to nothing (kind 0xF2776C) and its +0xB0 one to the target given (kind 0xF77DB8).
static volatile long g_references_handed;
static uint32_t __fastcall mover_take(uint8_t *self, void *, void *target, const uint8_t *from) {
    g_references_handed++;
    call<void, const uint8_t *>(0x532a80, self + 0x44, from + 0x44);
    for (uint32_t k = 0; k < 7; k++) ((uint32_t *)(self + 0x60))[k] = ((const uint32_t *)(from + 0x60))[k];
    for (uint32_t k = 0; k < 3; k++) ((uint32_t *)(self + 0x7c))[k] = ((const uint32_t *)(from + 0x7c))[k];
    handed(self + 0x94, 0x733a90, nullptr, 0xf2776c);
    return handed(self + 0xb0, 0x8487c0, target, 0xf77db8);
}
// 0x55A530: thiscall, ret 4 (the one moved from): its +0x1C and +0xB8 references taken (0x4AA7E0, 0x4E6410) and the other's set to nothing (kinds
// 0xF30B3C, 0xF35618); +0xD5's byte and +0x6C, +0x78, +0x7C, +0x8C, +0x84 taken, the other's last four left none (-1). Gives back (as it
// happens) the +0x7C word taken.
static uint32_t __fastcall placed_take(uint8_t *self, void *, uint8_t *from) {
    g_references_handed++;
    call<void, uint8_t *>(0x4aa7e0, self + 0x1c, from + 0x1c);
    handed(from + 0x1c, 0x4aa7e0, nullptr, 0xf30b3c);
    call<void, uint8_t *>(0x4e6410, self + 0xb8, from + 0xb8);
    handed(from + 0xb8, 0x4e6410, nullptr, 0xf35618);
    self[0xd5] = from[0xd5];
    for (uint32_t k : {0x6cu, 0x78u, 0x7cu, 0x8cu, 0x84u}) *(uint32_t *)(self + k) = *(const uint32_t *)(from + k);
    for (uint32_t k : {0x78u, 0x7cu, 0x8cu, 0x84u}) *(uint32_t *)(from + k) = 0xffffffff;
    return *(const uint32_t *)(self + 0x7c);
}
// 0xB31B20: fastcall (a word for +0xA0, a word for +0x7C), ret 8 (two things referred to): 0x130 bytes made (0xB30F30, given nothing); its +0x7C
// set; its +0x80 reference to the first thing (kind 0xF6AC9C); its +0xA0 set (0x73E520); +0x78 one; its +0x110 reference to the second (kind
// 0xF98464). Gives back what was made.
static uint8_t *__fastcall sight_make(uint32_t view, uint32_t place, void *first, void *second) {
    g_references_handed++;
    void *const memory = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x130);
    uint8_t *const made = memory ? call<uint8_t *, uint32_t, uint32_t, uint32_t>(0xb30f30, memory, 0, 0, 0) : nullptr;
    *(uint32_t *)(made + 0x7c) = place;
    handed(made + 0x80, 0x73e100, first, 0xf6ac9c);
    call<void, uint32_t>(0x73e520, made + 0xa0, view);
    *(uint32_t *)(made + 0x78) = 1;
    handed(made + 0x110, 0xb1b930, second, 0xf98464);
    return made;
}
// 0xB23700: fastcall (two things referred to), ret 4 (a word for +0x78): 0xF0 bytes made (0xB22930, given nothing); its +0x7C reference to the
// first (kind 0xF29584) and its +0x98 one to the second (kind 0xF98758); +0x78 set and, with no second, +0xE0's byte set. Gives back what was made.
static uint8_t *__fastcall link_make(void *first, void *second, uint32_t word) {
    g_references_handed++;
    void *const memory = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0xf0);
    uint8_t *const made = memory ? call<uint8_t *, uint32_t, uint32_t, uint32_t>(0xb22930, memory, 0, 0, 0) : nullptr;
    handed(made + 0x7c, 0x44e540, first, 0xf29584);
    handed(made + 0x98, 0xb21200, second, 0xf98758);
    *(uint32_t *)(made + 0x78) = word;
    if (!second) made[0xe0] = 1;
    return made;
}
static const uint8_t mover_take_original[] = {0x6a, 0xff, 0x68, 0x20, 0x11, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t placed_take_original[] = {0x6a, 0xff, 0x68, 0x10, 0xe7, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t sight_make_original[] = {0x6a, 0xff, 0x68, 0xfb, 0x2d, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t link_make_original[] = {0x6a, 0xff, 0x68, 0x1b, 0x1e, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Mover::Take", 0x84bb60, mover_take_original, &mover_take, &g_references_handed);
REWRITE("Placed::Take", 0x55a530, placed_take_original, &placed_take, &g_references_handed);
REWRITE("Sight::Make", 0xb31b20, sight_make_original, &sight_make, &g_references_handed);
REWRITE("Link::Make", 0xb23700, link_make_original, &link_make, &g_references_handed);

// 0xB55590: fastcall (two things referred to): 0xD0 bytes made (0xB543D0, given nothing); its +0x40 reference to the first (kind 0xF29584) and its
// +0xAC one to the second (kind 0xF9A9A0). Gives back what was made.
static uint8_t *__fastcall watch_make(void *first, void *second) {
    g_references_handed++;
    void *const memory = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0xd0);
    uint8_t *const made = memory ? call<uint8_t *, uint32_t, uint32_t, uint32_t>(0xb543d0, memory, 0, 0, 0) : nullptr;
    handed(made + 0x40, 0x44e540, first, 0xf29584);
    handed(made + 0xac, 0xb53610, second, 0xf9a9a0);
    return made;
}
// 0xB25C60: fastcall (a thing referred to, where it is: three words), ret 0xC (where it looks: three words, two words for +0xBC and +0xC0):
// 0xF0 bytes made (0xB24D70, given nothing); its +0xA0 reference to the thing (kind 0xF975CC); +0xBC, +0xC0 set, where it looks (+0xE0) and is
// (+0xD0) copied; +0x9C's byte set and +0x98 0x14. Gives back what was made.
static uint8_t *__fastcall spot_make(void *thing, const uint32_t *where, const uint32_t *looks, uint32_t first, uint32_t second) {
    g_references_handed++;
    void *const memory = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0xf0);
    uint8_t *const made = memory ? call<uint8_t *, uint32_t, uint32_t, uint32_t>(0xb24d70, memory, 0, 0, 0) : nullptr;
    handed(made + 0xa0, 0xb24230, thing, 0xf975cc);
    uint32_t *const words = (uint32_t *)made;
    words[0xbc / 4] = first, words[0xc0 / 4] = second;
    for (uint32_t k = 0; k < 3; k++) words[0xe0 / 4 + k] = looks[k];
    for (uint32_t k = 0; k < 3; k++) words[0xd0 / 4 + k] = where[k];
    made[0x9c] = 1, words[0x98 / 4] = 0x14;
    return made;
}
// 0x4D4F70: thiscall, ret 8 (two things referred to): its +0x40 reference to the first (kind 0xF2CD3C) and its +0x5C one to the second (kind
// 0xF32724); +0x78, +0x7C, +0x84 none and +0x80 one. Gives back (as it happens) what letting the last go did.
static uint32_t __fastcall aim_at(uint8_t *self, void *, void *first, void *second) {
    g_references_handed++;
    handed(self + 0x40, 0x4b52d0, first, 0xf2cd3c);
    const uint32_t given = handed(self + 0x5c, 0x4c5240, second, 0xf32724);
    uint32_t *const words = (uint32_t *)self;
    words[0x78 / 4] = 0, words[0x7c / 4] = 0, words[0x84 / 4] = 0;
    *(float *)(self + 0x80) = 1.0f;
    return given;
}
// 0x55B1B0: thiscall, no arguments; gives back this. Its two references (+0, +0x1C, kind 0xF30B3C) to nothing by nothing's own handle; its list
// (+0x38) empty; its +0x50 a plain reference by the empty handle; +0x64..+0x6C none and +0x70..+0x8C none (-1).
static void *__fastcall placed_construct(uint8_t *self) {
    g_references_handed++;
    reference_empty(self, 0xf30b3c, false);
    reference_empty(self + 0x1c, 0xf30b3c, false);
    uint32_t *const list = (uint32_t *)(self + 0x38);
    list[2] = 0, list[5] = 0, list[1] = 0, list[0] = (uint32_t)(uintptr_t)&list[3], list[4] = (uint32_t)(uintptr_t)list, list[3] = 0;
    in_place::reference_null((uint32_t *)(self + 0x50));
    for (uint32_t k = 0x70; k <= 0x8c; k += 4) *(uint32_t *)(self + k) = 0xffffffff;
    for (uint32_t k = 0x64; k <= 0x6c; k += 4) *(uint32_t *)(self + k) = 0;
    return self;
}
static const uint8_t watch_make_original[] = {0x6a, 0xff, 0x68, 0xdb, 0x62, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t spot_make_original[] = {0x6a, 0xff, 0x68, 0x93, 0x21, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t aim_at_original[] = {0x6a, 0xff, 0x68, 0xd0, 0x44, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t placed_construct_original[] = {0x6a, 0xff, 0x68, 0x63, 0xe8, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Watch::Make", 0xb55590, watch_make_original, &watch_make, &g_references_handed);
REWRITE("Spot::Make", 0xb25c60, spot_make_original, &spot_make, &g_references_handed);
REWRITE("Effect::AimAt", 0x4d4f70, aim_at_original, &aim_at, &g_references_handed);
REWRITE("Placed::Construct", 0x55b1b0, placed_construct_original, &placed_construct, &g_references_handed);

// ---- Thrown::Construct(this, owner, name) (0x4161F0): a thrown thing made, falling at 9.8 -------------------------------------------------------
// thiscall, ret 8; gives back this. What it is made from (0x685070, given 3 and none) and its vtable; its four far bounds (+0x3C, +0x4C, +0x5C,
// +0x6C) and +0x7C the largest float, +0x14, +0x80, +0x94 none; its stream (+0xA8) made and its name (+0xE0) looked up in the game's texts; its
// settings: none, but +0x11C 0.07, +0x120 2, +0x124 1, +0x140 6, +0x148 2, +0x164 -9.8 and +0x174 1; its owner twice (+0x18, +0x1C). Then it is
// readied (0x4153C0, 0x414D20) and shown (0x685140 given 1).
static volatile long g_thrown_made;
static void *__fastcall thrown_construct(uint8_t *self, void *, uint32_t owner, uint32_t name) {
    g_thrown_made++;
    uint32_t *const words = (uint32_t *)self;
    call<void, float, uint32_t>(0x685070, self, 3.0f, 0);
    words[0] = 0xf27070, words[0x14 / 4] = 0;
    for (uint32_t k : {0x3cu, 0x4cu, 0x5cu, 0x6cu, 0x7cu}) words[k / 4] = 0x7f7fffff;
    words[0x80 / 4] = 0, words[0x94 / 4] = 0;
    call<void>(0xbdbd90, self + 0xa8);
    call<void, uint32_t, uint32_t, uint32_t>(0x403f30, self + 0xe0, name, 0x1303cfc, 1);
    for (uint32_t k = 0xfc; k <= 0x10c; k += 4) words[k / 4] = 0;
    self[0x110] = 0;
    words[0x114 / 4] = 0, words[0x118 / 4] = 0;
    *(float *)(self + 0x11c) = 0.07f;
    words[0x124 / 4] = 1, words[0x128 / 4] = 0, words[0x120 / 4] = 2;
    words[0x130 / 4] = 0, words[0x134 / 4] = 0, words[0x138 / 4] = 0;
    *(float *)(self + 0x140) = 6.0f;
    words[0x144 / 4] = 0;
    *(float *)(self + 0x148) = 2.0f;
    words[0x150 / 4] = 0, words[0x160 / 4] = 0;
    *(float *)(self + 0x164) = -9.8f;
    words[0x168 / 4] = 0, words[0x174 / 4] = 1;
    words[0x18 / 4] = owner, words[0x1c / 4] = owner;
    call<void>(0x4153c0, self);
    call<void>(0x414d20, self);
    call<void, uint32_t>(0x685140, self, 1);
    return self;
}
static const uint8_t thrown_construct_original[] = {0x6a, 0xff, 0x68, 0xe4, 0x62, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Thrown::Construct", 0x4161f0, thrown_construct_original, &thrown_construct, &g_thrown_made);

// ---- GuiRenderers::Construct(this) (0x699EA0): the interface's renderers found and kept --------------------------------------------------------
// thiscall, no arguments; gives back this. Its two texts (+0, +0x1C, with their own vtables) made; it is the one kept at 0x12F84C8; the table at
// 0x12F84CC readied (0x6930B0 given none); the three slots at 0x10EEDB4, 0x10EEDCC, 0x10EEDCE none and 0x12F861C cleared; the colour, bitmap and
// z-mask renderers looked up in the game's texts (each made sure of, 0x696130) and what they give kept (0x12F84B0, 0x12F84B4, 0x12F84B8); its
// texts the kept texts 0x13037D8 and 0x1302BD0.
static volatile long g_gui_renderers_made;
static void *__fastcall gui_renderers_construct(uint8_t *self) {
    g_gui_renderers_made++;
    call<void>(0xbd1550, self);
    *(uint32_t *)self = 0xf2eabc;
    call<void>(0xbd1550, self + 0x1c);
    *(uint32_t *)(self + 0x1c) = 0xf2eac4;
    *(volatile uint32_t *)0x12f84c8 = (uint32_t)(uintptr_t)self;
    call<void, uint32_t>(0x6930b0, (void *)0x12f84cc, 0);
    *(volatile uint16_t *)0x10eedb4 = 0xffff, *(volatile uint16_t *)0x10eedcc = 0xffff, *(volatile uint16_t *)0x10eedce = 0xffff;
    *(volatile uint32_t *)0x12f861c = 0;
    const uint32_t renderers[][2] = {{0xf530cc, 0x12f84b0}, {0xf2864c, 0x12f84b4}, {0xf530b8, 0x12f84b8}};
    for (const auto &renderer : renderers) {
        const NamedText ref(renderer[0], 0x403f30);
        const uint32_t *held = ref.found;
        call<void>(0x696130, &held);
        *(volatile uint32_t *)(uintptr_t)renderer[1] = ref.found[2];
    }
    call<void, uint32_t>(0xbd14e0, self, 0x13037d8);
    call<void, uint32_t>(0xbd14e0, self + 0x1c, 0x1302bd0);
    return self;
}
static const uint8_t gui_renderers_construct_original[] = {0x6a, 0xff, 0x68, 0xab, 0xba, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GuiRenderers::Construct", 0x699ea0, gui_renderers_construct_original, &gui_renderers_construct, &g_gui_renderers_made);

// ---- Marker::Construct(this, where, owner) (0x9BE5E0): a marker made with its picture ---------------------------------------------------------
// thiscall, ret 8; gives back this. Its owner (+0); its two references (+4 kind 0xF83EFC, +0x20 kind 0xF83F00) to nothing; +0x3C, +0x40 none;
// its picture (+0x44: 0x13C bytes made by 0x67BE80, given none, none, 0x4A13086 and 0x80, when they could be had), +0x48's byte set, +0x49's
// clear, +0x4C, +0x50 none. The picture placed (0x6B1640 given 6, where, and an area: none, none, 0x1341470's value twice), given 0x10EEE90's
// value and none (0x67B4B0), coloured opaque black (0x67A8E0) and shown (0x67A7A0 given 1).
static volatile long g_markers_made;
static void *__fastcall marker_construct(uint8_t *self, void *, uint32_t where, uint32_t owner) {
    g_markers_made++;
    uint32_t *const words = (uint32_t *)self;
    words[0] = owner;
    reference_empty(self + 4, 0xf83efc, false);
    reference_empty(self + 0x20, 0xf83f00, false);
    words[0x3c / 4] = 0, words[0x40 / 4] = 0;
    void *const memory = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x13c);
    words[0x44 / 4] = memory ? call<uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67be80, memory, 0, 0, 0x4a13086, 0x80) : 0;
    self[0x48] = 1, self[0x49] = 0;
    words[0x4c / 4] = 0, words[0x50 / 4] = 0;
    const uint32_t kept = game(0x1341470);
    uint32_t area[4] = {0, 0, kept, kept};
    call<void, uint32_t, uint32_t, uint32_t *>(0x6b1640, (void *)(uintptr_t)words[0x44 / 4], 6, where, area);
    call<void, uint32_t, uint32_t>(0x67b4b0, (void *)(uintptr_t)words[0x44 / 4], game(0x10eee90), 0);
    call<void, uint32_t>(0x67a8e0, (void *)(uintptr_t)words[0x44 / 4], 0xff000000);
    call<void, uint32_t>(0x67a7a0, (void *)(uintptr_t)words[0x44 / 4], 1);
    return self;
}
static const uint8_t marker_construct_original[] = {0x6a, 0xff, 0x68, 0x17, 0x33, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Marker::Construct", 0x9be5e0, marker_construct_original, &marker_construct, &g_markers_made);

// ---- Two confirmation dialogs made (0xA7CC20 selling a pool complex, 0x4840B0 deleting an item from the editor) --------------------------------
// thiscall, ret 4 (where it is shown); each gives back this. What it is made from (0xCD2B30 given 0x10EC9E8's value, its part at +0xC by 0x441030)
// with its own vtables (+0, +8, +0xC); its reference (+0x1C) by the empty handle (the pool's of its own kind, not yet looked at); its list
// readied (0x6A5E20 given none, 1, none); its window (0xD4 bytes, made by 0x6AF7E0 given nothing, when they could be had); its text and title
// named in the interface's texts (0x454800 gives them); it is the one kept; its window shown at the place given (0x6B1330 given 4), hidden
// (0x6B0990) and its +0x94 flags 0x18 cleared.
namespace {
struct Dialog { uint32_t own0, own8, own_c, kind, list, window, text, text_name, title_name, kept; };
void *dialog_made(uint8_t *self, uint32_t place, const Dialog &d) {
    uint32_t *const words = (uint32_t *)self;
    call<void, uint32_t>(0xcd2b30, self, game(0x10ec9e8));
    words[2] = 0xf2dfd4;
    call<void>(0x441030, self + 0xc);
    words[3] = d.own_c, words[0] = d.own0, words[2] = d.own8;
    if (d.kind)
        reference_empty(self + 0x1c, d.kind, true);
    else
        in_place::reference_null((uint32_t *)(self + 0x1c));
    call<void, uint32_t, uint32_t, uint32_t>(0x6a5e20, self + d.list, 0, 1, 0);
    void *const memory = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0xd4);
    words[d.window / 4] = memory ? call<uint32_t, uint32_t, uint32_t>(0x6af7e0, memory, 0, 0) : 0;
    for (uint32_t k = 0; k < 2; k++) {
        const uint32_t table = ((uint32_t(__cdecl *)())0x454800)();
        call<void, uint32_t, uint32_t, uint32_t>(0x4040f0, self + d.text + 0x1c * k, k ? d.title_name : d.text_name, table, 1);
    }
    *(volatile uint32_t *)(uintptr_t)d.kept = (uint32_t)(uintptr_t)self;
    Window *const window = (Window *)(uintptr_t)words[d.window / 4];
    call<void, uint32_t, uint32_t>(0x6b1330, window, 4, place);
    call<void>(0x6b0990, (Window *)(uintptr_t)words[d.window / 4]);
    ((Window *)(uintptr_t)words[d.window / 4])->at(0x94) &= ~0x18u;
    return self;
}
}   // namespace
static volatile long g_dialogs_made;
static void *__fastcall sell_pool_dialog_construct(uint8_t *self, void *, uint32_t place) {
    g_dialogs_made++;
    return dialog_made(self, place, {0xf8fbd0, 0xf8fbcc, 0xf8fbd8, 0xf8fb8c, 0x38, 0xd0, 0xd4, 0xf8fbb0, 0xf8fb90, 0x13cde54});
}
static void *__fastcall delete_item_dialog_construct(uint8_t *self, void *, uint32_t place) {
    g_dialogs_made++;
    return dialog_made(self, place, {0xf2e020, 0xf2e01c, 0xf2e028, 0, 0x30, 0xc8, 0xcc, 0xf2dff8, 0xf2dfd8, 0x12f4620});
}
static const uint8_t sell_pool_dialog_construct_original[] = {0x6a, 0xff, 0x68, 0xc0, 0x3a, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t delete_item_dialog_construct_original[] = {0x6a, 0xff, 0x68, 0x80, 0xe3, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SellPoolDialog::Construct", 0xa7cc20, sell_pool_dialog_construct_original, &sell_pool_dialog_construct, &g_dialogs_made);
REWRITE("DeleteItemDialog::Construct", 0x4840b0, delete_item_dialog_construct_original, &delete_item_dialog_construct, &g_dialogs_made);

// 0xB27680: thiscall, ret 8 (two things referred to): its +0x114 and +0x130 references to them (kind 0xF29584). Gives back (as it happens) what
// letting the last go did.
static uint32_t __fastcall pair_refer(uint8_t *self, void *, void *first, void *second) {
    g_references_handed++;
    handed(self + 0x114, 0x44e540, first, 0xf29584);
    return handed(self + 0x130, 0x44e540, second, 0xf29584);
}
static const uint8_t pair_refer_original[] = {0x6a, 0xff, 0x68, 0xa0, 0x23, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Pair::ReferTo", 0xb27680, pair_refer_original, &pair_refer, &g_references_handed);

// ---- Inventions::Construct(this) (0x9830A0): the inventions' file opened and its records read -------------------------------------------------
// thiscall, no arguments; gives back this. Its stream (+0) made; +0x38..+0x40 none; its list (+0x44: two empty blocks, 0xBCDFD0 given none,
// growing by 0x80); its stream's first source the inventions' file (opened as its stream is) and its second the interface's texts (0x454800);
// then its first source told which records to read (0xBD9A90 given the record kind names 0xF7F74C, 0xF7F75C and itself twice).
static volatile long g_inventions_made;
static void *__fastcall inventions_construct(uint8_t *self) {
    g_inventions_made++;
    uint32_t *const words = (uint32_t *)self;
    call<void>(0xbdbd90, self);
    InputStream &in = *(InputStream *)self;
    words[0x38 / 4] = 0, words[0x3c / 4] = 0, words[0x40 / 4] = 0;
    uint32_t *const list = words + 0x44 / 4;
    list[1] = 0;
    list[0] = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(0);
    list[3] = 0;
    list[2] = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(0);
    list[4] = 0x80, list[5] = 0;
    hold_files();
    in.reads(NamedFileStream((const char *)0xf7f76c, in.stream()).stream(), 0);
    in.reads(*((const Stream *(__cdecl *)())0x454800)(), 1);
    let_files_go();
    const uint32_t records[4] = {0xf7f74c, 0xf7f75c, (uint32_t)(uintptr_t)self, (uint32_t)(uintptr_t)self};
    call<void, const uint32_t *>(0xbd9a90, call<void *, uint32_t>(0xbdbe60, self, 0), records);
    return self;
}
static const uint8_t inventions_construct_original[] = {0x6a, 0xff, 0x68, 0x96, 0xd6, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Inventions::Construct", 0x9830a0, inventions_construct_original, &inventions_construct, &g_inventions_made);

// ---- ShaderLibrary::Construct(this) (0xC4F590): the shader library made, with its default vertex and pixel shaders ---------------------------
// thiscall, no arguments; gives back this. Its vtable; not ready (+4's byte) and +8 none; its seven lists (+0xC..+0x6C, 0x10 bytes each: none of
// four, room for four made by 0xBCDFD0) and its three tables (+0x7C, +0x94 by 0xC48950 and +0xAC by 0xC48A50, each for four); +0xC4, +0xC8
// none. Each list then ends with a none (room made for one more by its own Array::Reserve). Whether it is ready is asked (0xC4F280), and its
// default vertex and pixel shaders added from their sources (0xC4DA10).
static volatile long g_shader_libraries_made;
static void *__fastcall shader_library_construct(uint8_t *self) {
    g_shader_libraries_made++;
    uint32_t *const words = (uint32_t *)self;
    words[0] = 0xfb726c, self[4] = 0, words[2] = 0;
    for (uint32_t list = 0xc; list <= 0x6c; list += 0x10) {
        uint32_t *const at = words + list / 4;
        at[0] = 0, at[1] = 4, at[2] = 0;
        at[3] = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(0x10);
    }
    call<void, uint32_t>(0xc48950, self + 0x7c, 4);
    call<void, uint32_t>(0xc48950, self + 0x94, 4);
    call<void, uint32_t>(0xc48a50, self + 0xac, 4);
    words[0xc4 / 4] = 0, words[0xc8 / 4] = 0;
    const uint32_t reserves[] = {0xc48bd0, 0xc48c30, 0xc48c90, 0xc48cf0, 0xc48d50, 0xc48db0, 0xc48db0};
    for (uint32_t k = 0; k < 7; k++) {
        uint32_t *const at = words + (0xc + 0x10 * k) / 4;
        call<void, uint32_t>(reserves[k], at, at[0] + 1);
        ((uint32_t *)(uintptr_t)at[3])[at[0]] = 0;
        at[0]++;
    }
    self[4] = call<uint8_t>(0xc4f280, self);
    call<void, uint32_t, uint32_t>(0xc4da10, self, 0xfb7260, 0xfb1320);
    call<void, uint32_t, uint32_t>(0xc4da10, self, 0xfb7254, 0xfb6bf0);
    return self;
}
static const uint8_t shader_library_construct_original[] = {0x6a, 0xff, 0x68, 0xf4, 0x1d, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ShaderLibrary::Construct", 0xc4f590, shader_library_construct_original, &shader_library_construct, &g_shader_libraries_made);
