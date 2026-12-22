// Hand-written batch 9zp: more functions written from understanding (see CLAUDE.md), checked by tools/equiv/tests/hand9zp.inc.
#include "rewrite.h"
#include "window_pages.h"
#include "streams.h"
#include "in_place_call.h"
#include "game_text.h"
#include <initializer_list>

// ---- RenderSettings::Set(this, which, value) (0xC04D00): one of a render state's settings set -------------------------------------------------
// thiscall, ret 8. Settings 0x13 (+0x4F4), 0x26..0x29 (+0x50..+0x5C), 0x2A (+0x70), 0x2B..0x2F (+0x90..+0xA0) and 0x30..0x33 (+0x60..+0x6C) are
// kept as given; 0x20 and 0x21 as flags (+0xAC, +0xAD's bytes); 0x34..0x3B are its eight stages' (0xBD6B70 given the stage), 0x3C another
// (0xBD6B10), and 0x3D, 0x3E switches 0x12 and 0x13 (0xBD6AA0, given the flag in the value's low byte). Others are ignored. It gives back what it
// happens to hold: for the settings kept, the value or the setting's place in the game's own list of them (slot 0 for 0x13, 1 and 2 for 0x20 and
// 0x21, 3 on for 0x26 on, 28 for one ignored, which less 0x13 for one past them all); for those passed on, what that gave.
static volatile long g_render_states_set;
static uint32_t __fastcall render_state_set(uint8_t *self, void *, uint32_t which, uint32_t value) {
    g_render_states_set++;
    uint32_t *const words = (uint32_t *)self;
    const uint32_t flag = (value & ~0xffu) | (value != 0);
    if (which - 0x13 > 0x2b) return which - 0x13;
    const uint32_t slot = which == 0x13 ? 0 : which == 0x20 ? 1 : which == 0x21 ? 2 : which >= 0x26 ? which - 0x23 : 28;
    switch (which) {
    case 0x13: words[0x4f4 / 4] = value; return slot;
    case 0x20: self[0xac] = (uint8_t)flag; return flag;
    case 0x21: self[0xad] = (uint8_t)flag; return value;
    case 0x26: case 0x27: case 0x28: case 0x29: words[(0x50 + 4 * (which - 0x26)) / 4] = value; break;
    case 0x2a: words[0x70 / 4] = value; break;
    case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f: words[(0x90 + 4 * (which - 0x2b)) / 4] = value; break;
    case 0x30: case 0x31: case 0x32: case 0x33: words[(0x60 + 4 * (which - 0x30)) / 4] = value; break;
    case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39: case 0x3a: case 0x3b:
        return call<uint32_t, uint32_t, uint32_t>(0xbd6b70, self, which - 0x34, value);
    case 0x3c: return call<uint32_t, uint32_t>(0xbd6b10, self, value);
    case 0x3d: return call<uint32_t, uint32_t, uint32_t>(0xbd6aa0, self, 0x12, flag);
    case 0x3e: return call<uint32_t, uint32_t, uint32_t>(0xbd6aa0, self, 0x13, flag);
    default: return slot;
    }
    // (the even settings from 0x26 are set through eax, which so keeps the value; the odd through edx, leaving the slot)
    return (which & 1) ? slot : value;
}
static const uint8_t render_state_set_original[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xc0, 0xed, 0x83, 0xf8, 0x2b, 0x0f, 0x87, 0xea};
REWRITE("RenderSettings::Set", 0xc04d00, render_state_set_original, &render_state_set, &g_render_states_set);

// ---- ModeButtons::Choose(this, choice) (0x8D0170): one of six modes chosen (by its name's id, 0x4706C6 on) ---------------------------------------
// thiscall, ret 4. The choice is kept (0x10F0AD4). For one of the six: the view (+0x12C) is told what it shows (the first three this one's own
// +0x148, the last three what this one holds at +0x14C), which of three (+0x144) and whether it is the third (+0x148); the mode's button (+0x130
// on) pressed (0x67A580 given 1) and the panel (+0x150) told whether it is one of the last three (0x8CD5B0). Gives back what that gave, or for
// another choice (as it happens) the choice less the first id.
static volatile long g_modes_chosen;
static uint32_t __fastcall mode_buttons_choose(uint8_t *self, void *, uint32_t choice) {
    g_modes_chosen++;
    *(volatile uint32_t *)0x10f0ad4 = choice;
    const uint32_t mode = choice - 0x4706c6;
    if (mode > 5) return mode;
    uint32_t *const words = (uint32_t *)self;
    const uint32_t which = mode % 3;
    *(uint32_t *)(*(uint8_t **)(self + 0x12c) + 0x14c) = mode < 3 ? (uint32_t)(uintptr_t)(self + 0x148) : words[0x14c / 4];
    uint8_t *const view = *(uint8_t **)(self + 0x12c);
    *(uint32_t *)(view + 0x144) = which, *(uint32_t *)(view + 0x148) = which == 2;
    call<void, uint32_t>(0x67a580, (void *)(uintptr_t)words[(0x130 + 4 * mode) / 4], 1);
    return call<uint32_t, uint32_t>(0x8cd5b0, (void *)(uintptr_t)words[0x150 / 4], mode >= 3);
}
static const uint8_t mode_buttons_choose_original[] = {0x8b, 0x44, 0x24, 0x04, 0xa3, 0xd4, 0x0a, 0x0f, 0x01, 0x05, 0x3a, 0xf9, 0xb8};
REWRITE("ModeButtons::Choose", 0x8d0170, mode_buttons_choose_original, &mode_buttons_choose, &g_modes_chosen);

// ---- RenderSettings::Get(this, which) (0xC04BB0): one of a render state's settings, as RenderSettings::Set keeps them --------------------------
// thiscall, ret 4. 0x13, 0x26..0x33 as kept; 0x20, 0x21 its flags; 0x40 (+0x4F0) and 0x41 (+0x4F8's byte) besides; none for any other. (For
// 0x30..0x33 the value is also left where the setting asked for was given.)
static volatile long g_render_states_got;
static uint32_t __fastcall render_state_get(const uint8_t *self, void *, uint32_t which) {
    g_render_states_got++;
    const uint32_t *const words = (const uint32_t *)self;
    switch (which) {
    case 0x13: return words[0x4f4 / 4];
    case 0x20: return self[0xac];
    case 0x21: return self[0xad];
    case 0x26: case 0x27: case 0x28: case 0x29: return words[(0x50 + 4 * (which - 0x26)) / 4];
    case 0x2a: return words[0x70 / 4];
    case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f: return words[(0x90 + 4 * (which - 0x2b)) / 4];
    case 0x30: case 0x31: case 0x32: case 0x33: {
        const uint32_t value = words[(0x60 + 4 * (which - 0x30)) / 4];
        *(volatile uint32_t *)&which = value;
        return value;
    }
    case 0x40: return words[0x4f0 / 4];
    case 0x41: return self[0x4f8];
    default: return 0;
    }
}
static const uint8_t render_state_get_original[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xc0, 0xed, 0x83, 0xf8, 0x2e, 0x0f, 0x87, 0xb7};
REWRITE("RenderSettings::Get", 0xc04bb0, render_state_get_original, &render_state_get, &g_render_states_got);

// ---- ParkSlider::Bind(this, number, kind) (0x6E9EC0): a slider made for one of the park's numbers --------------------------------------------
// thiscall, ret 8; gives back what binding it gave. For each of the 23 kinds: how far it goes and by how much (0x6A8350), and how it is written
// (0x6A7910: plain, or for the money ones with their sign); then the number bound (0x6A8380) and kept (+0x10C). Another kind is bound as it is.
static volatile long g_park_sliders_bound;
static uint32_t __fastcall park_slider_bind(Window *self, void *, void *number, uint32_t kind) {
    g_park_sliders_bound++;
    // low, high, step and how it is written, by kind (1 on)
    static const int32_t kinds[23][4] = {
        {0, 36, 1, 4},          {100000, 100000000, 10000, 0x1004}, {10000, 1000000, 1000, 0x1004}, {10000, 1000000, 1000, 0x1004},
        {10000, 1000000, 1000, 0x1004}, {10000, 1000000, 1000, 0x1004}, {1000, 1000000, 1000, 0x1004}, {1, 50, 1, 4},
        {0, 50, 1, 4},          {0, 50, 1, 4},          {0, 50, 1, 4},          {0, 100, 5, 4},
        {0, 100, 5, 4},         {0, 100, 5, 4},         {0, 100, 5, 4},         {1, 10, 1, 4},
        {0, 5000, 10, 4},       {0, 1000, 25, 4},       {0, 5000, 25, 4},       {0, 5000, 10, 4},
        {1, 10, 1, 4},          {1, 500, 1, 4},         {1, 10000, 1, 4}};
    if (kind - 1 <= 22) {
        const int32_t *const k = kinds[kind - 1];
        goes_whole(self, k[0], k[1], k[2]);
        written_as(self, 0x1f006, (uint32_t)k[3]);
    }
    const uint32_t given = call<uint32_t, void *>(0x6a8380, self, number);
    self->at(0x10c) = (uint32_t)(uintptr_t)number;
    return given;
}
static const uint8_t park_slider_bind_original[] = {0x8b, 0x44, 0x24, 0x08, 0x56, 0x48, 0x83, 0xf8, 0x16, 0x57, 0x8b, 0xf1, 0x0f};
REWRITE("ParkSlider::Bind", 0x6e9ec0, park_slider_bind_original, &park_slider_bind, &g_park_sliders_bound);

// ---- Ledger::Amount(this, which, whole) (0x6B98D0): one of a ledger's amounts, made positive when asked --------------------------------------
// fastcall (the ledger, which), ret 4 (whether to give it as a size). Entries 0..17 are kept in turn (+4 on), 22 and 23 at +0x50 and +0x4C; 18..21
// are worked out (0x6BC8B0, 0x6BC880, 0x6BC8F0, 0x6BC850) and 24 is the whole: what 0x6BC7F0 gives with all twenty kept added. Any other is none.
static volatile long g_ledger_amounts;
static int32_t __fastcall ledger_amount(uint8_t *self, uint32_t which, uint32_t whole) {
    g_ledger_amounts++;
    const int32_t *const kept = (const int32_t *)(self + 4);
    int32_t amount = 0;
    if (which <= 17)
        amount = kept[which];
    else if (which == 22)
        amount = kept[0x4c / 4];
    else if (which == 23)
        amount = kept[0x48 / 4];
    else if (which == 18)
        amount = call<int32_t>(0x6bc8b0, self);
    else if (which == 19)
        amount = call<int32_t>(0x6bc880, self);
    else if (which == 20)
        amount = call<int32_t>(0x6bc8f0, self);
    else if (which == 21)
        amount = call<int32_t>(0x6bc850, self);
    else if (which == 24) {
        uint32_t sum = (uint32_t)call<int32_t>(0x6bc7f0, self);
        for (uint32_t k = 0; k < 20; k++) sum += (uint32_t)kept[k];
        amount = (int32_t)sum;
    }
    if ((uint8_t)whole) amount = (int32_t)(((uint32_t)amount ^ (uint32_t)(amount >> 31)) - (uint32_t)(amount >> 31));
    return amount;
}
static const uint8_t ledger_amount_original[] = {0x33, 0xc0, 0x83, 0xfa, 0x18, 0x56, 0x8b, 0xf1, 0x0f, 0x87, 0x39, 0x01, 0x00};
REWRITE("Ledger::Amount", 0x6b98d0, ledger_amount_original, &ledger_amount, &g_ledger_amounts);

// ---- ToolButtons::Choose(this, choice) (0x8DB980): one of six tools chosen (by its name's id, 0x4706BE on; the fifth id is none of them) --------
// thiscall, ret 4. The choice is kept (0x10F0AD8); the tool's button (+0x134 on) pressed (0x67A580 given 1) and the view (+0x12C) given the tool's
// own settings (+0x13C: one of the six kept at 0x1313C04 on). Gives back (as it happens) the view for the first and fourth, what pressing gave
// for the others, or the choice less the first id for one that is none.
static volatile long g_tools_chosen;
static uint32_t __fastcall tool_buttons_choose(uint8_t *self, void *, uint32_t choice) {
    g_tools_chosen++;
    *(volatile uint32_t *)0x10f0ad8 = choice;
    const uint32_t tool = choice - 0x4706be;
    if (tool > 6 || tool == 4) return tool;
    static const uint32_t settings[7] = {0x1313c04, 0x1313c10, 0x1313c54, 0x1313c30, 0, 0x1313c44, 0x1313c18};
    const uint32_t button = tool < 4 ? tool : tool - 1;
    const uint32_t pressed = call<uint32_t, uint32_t>(0x67a580, *(void **)(self + 0x134 + 4 * button), 1);
    uint8_t *const view = *(uint8_t **)(self + 0x12c);
    *(uint32_t *)(view + 0x13c) = settings[tool];
    return tool == 0 || tool == 3 ? (uint32_t)(uintptr_t)view : pressed;
}
static const uint8_t tool_buttons_choose_original[] = {0x8b, 0x44, 0x24, 0x04, 0xa3, 0xd8, 0x0a, 0x0f, 0x01, 0x05, 0x42, 0xf9, 0xb8};
REWRITE("ToolButtons::Choose", 0x8db980, tool_buttons_choose_original, &tool_buttons_choose, &g_tools_chosen);

// ---- Vip::Tell(this, what) (0x7F92C0): a VIP's news told, with a reference to the VIP -------------------------------------------------------
// thiscall, ret 4; gives back what. What is one of the thirteen VIP events (its name, 0xF58D54 on) or, past them, the name itself. The news is
// told (0x620470: the name, none, and a plain reference to the VIP made where it is given); then +0x5C4 none and +0x5C8 what was told.
static volatile long g_vips_told;
static void __cdecl vip_reference(uint8_t *area, void *vip) { in_place::reference_to((uint32_t *)area, vip); }
static uint32_t __fastcall vip_tell(uint8_t *self, void *, uint32_t what) {
    g_vips_told++;
    static const uint32_t events[13] = {0xf58d54, 0xf58d6c, 0xf58d84, 0xf58d9c, 0xf58db4, 0xf58dcc, 0xf58de4,
                                        0xf58dfc, 0xf58e14, 0xf58e38, 0xf58e4c, 0xf58e60, 0xf58e70};
    const uint32_t name = what <= 12 ? events[what] : what;
    call_in_place_fast(0x620470, name, 0, 0x14, vip_reference, self);
    *(uint32_t *)(self + 0x5c4) = 0, *(uint32_t *)(self + 0x5c8) = what;
    return what;
}
static const uint8_t vip_tell_original[] = {0x51, 0x8b, 0x44, 0x24, 0x08, 0x83, 0xf8, 0x0c, 0x53, 0x55, 0x56, 0x57, 0x8b};
REWRITE("Vip::Tell", 0x7f92c0, vip_tell_original, &vip_tell, &g_vips_told);

// ---- Editor::Command(this, which, unused) (0xAA5400): one of an editor's ten commands carried out -----------------------------------------------
// thiscall, ret 8. 0 and 2 turn its selection (+0x140: taken out, 0xAA3970; turned by 3 or 1, 0xAA4180; put back, 0xAA3A40); 1 is 0xAA4FF0; 3..7
// move it by -2..2 (0xAA53C0); 8 is 0xAA3CD0 and 9 its +0x1AC's (0xAA3DE0). Gives back what that gave, or (as it happens) which for another.
static volatile long g_editor_commands;
static uint32_t __fastcall editor_command(uint8_t *self, void *, uint32_t which, uint32_t) {
    g_editor_commands++;
    uint8_t *const selection = self + 0x140;
    switch (which) {
    case 0:
    case 2:
        call<void, uint8_t *>(0xaa3970, self, selection);
        call<void, uint32_t>(0xaa4180, selection, which ? 1 : 3);
        return call<uint32_t, uint8_t *>(0xaa3a40, self, selection);
    case 1: return call<uint32_t>(0xaa4ff0, self);
    case 3: case 4: case 5: case 6: case 7: return call<uint32_t, int32_t>(0xaa53c0, self, (int32_t)which - 5);
    case 8: return call<uint32_t>(0xaa3cd0, self);
    case 9: return call<uint32_t>(0xaa3de0, self + 0x1ac);
    default: return which;
    }
}
static const uint8_t editor_command_original[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xf8, 0x09, 0x56, 0x8b, 0xf1, 0x0f, 0x87, 0xba};
REWRITE("Editor::Command", 0xaa5400, editor_command_original, &editor_command, &g_editor_commands);

// the box (its offset in the panel) for each shop kind, none for a kind with no box of its own
static uint32_t shop_box(uint32_t kind) {
    switch (kind) {
    case 0: case 21: return 0x148;
    case 1: return 0x144;
    case 2: return 0x140;
    case 3: case 15: case 16: case 17: return 0x134;
    case 4: return 0x13c;
    case 5: return 0x150;
    case 6: return 0x138;
    case 19: return 0x14c;
    default: return 0;
    }
}
// ---- ShopPanel::Show(this, value, kind) (0x555420): a value shown in the box for its kind -----------------------------------------------------
// thiscall, ret 8 (the value; the kind's first byte gives it). Each of the shop kinds has its box (+0x134..+0x150) given the value (0x670910);
// others show nothing. Gives back what showing gave, or (as it happens) the kind for one with no box.
static volatile long g_shop_panels_shown;
static uint32_t __fastcall shop_panel_show(uint8_t *self, void *, uint32_t value, const uint8_t *kind) {
    g_shop_panels_shown++;
    const uint32_t which = *kind;
    const uint32_t box = shop_box(which);
    if (!box) return which;
    return call<uint32_t, uint32_t>(0x670910, *(void **)(self + box), value);
}
static const uint8_t shop_panel_show_original[] = {0x8b, 0x44, 0x24, 0x08, 0x0f, 0xb6, 0x00, 0x83, 0xf8, 0x15, 0x0f, 0x87, 0xa3};
REWRITE("ShopPanel::Show", 0x555420, shop_panel_show_original, &shop_panel_show, &g_shop_panels_shown);

// ---- Scenery::Has(this, what) (0xA8AB50): whether a scenery item has one of the eleven kinds of thing ----------------------------------------
// thiscall, ret 4; the answer in the low byte. 1, 3..7, 10 and 11 are counts kept (+0xD8, +0xA8, +0x7C, +0x80, +0xA0, +0xAC, +0x70 twice) that
// must be above none; 2 asks 0x8A93B0 for its count; anything else is always so. Only the low byte is the answer: the rest is what was there.
static volatile long g_scenery_has;
static uint32_t __fastcall scenery_has(uint8_t *self, void *, uint32_t what) {
    g_scenery_has++;
    static const uint16_t counts[12] = {0, 0xd8, 0, 0xa8, 0x7c, 0x80, 0xa0, 0xac, 0, 0, 0x70, 0x70};
    if (what == 2) {
        const int32_t count = call<int32_t>(0xa893b0, self);
        return ((uint32_t)count & ~0xffu) | (count > 0);
    }
    if (what > 11 || !counts[what]) return (what & ~0xffu) | 1;
    return *(const int32_t *)(self + counts[what]) > 0;
}
static const uint8_t scenery_has_original[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xf8, 0x0b, 0x0f, 0x87, 0x8f, 0x00, 0x00, 0x00};
REWRITE("Scenery::Has", 0xa8ab50, scenery_has_original, &scenery_has, &g_scenery_has);

// ---- StaffList::Build(this, unused, unused, kind) (0x5F9660): a list of staff, made for one of eleven kinds -----------------------------------
// thiscall, ret 0xC; gives back this. A window (0x6A18B0, as 0x2614) made a staff list (its two tables), its kind kept (+0x154); then how its
// entries are drawn set for the kind (0x6A9E50 under 0x1F800), the first kind also without two of its frame's flags (+0x94). Others are left.
static volatile long g_staff_lists_built;
static Window *__fastcall staff_list_build(Window *self, void *, uint32_t, uint32_t, uint32_t kind) {
    g_staff_lists_built++;
    call<void, uint32_t, uint32_t, uint32_t>(0x6a18b0, self, 0, 0, 0x2614);
    self->at(0) = 0xf408a8, self->at(4) = 0xf40894;
    self->at(0x154) = kind;
    if (kind > 10) return self;
    static const uint16_t drawn[11] = {0xf000, 0x1000, 0x1000, 0x4800, 0x1000, 0x1000, 0x1800, 0x1800, 0x1000, 0, 0x3800};
    if (kind == 0) self->at(0x94) &= ~0x18u;
    call<void, uint32_t, uint32_t>(0x6a9e50, self, 0x1f800, drawn[kind]);
    return self;
}
static const uint8_t staff_list_build_original[] = {0x6a, 0xff, 0x68, 0x48, 0x7c, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StaffList::Build", 0x5f9660, staff_list_build_original, &staff_list_build, &g_staff_lists_built);

// ---- ResearchList::Build(this, shown, unused, kind, of) (0x543730): a list of research, made for one of five kinds -----------------------------
// thiscall, ret 0x10; gives back this. A window (0x6A18B0, as 0x2010) made a research list, with its kind (+0x154), what it is of (+0x158) and no
// sorter yet (+0x15C); one not shown marks the research as wanting a look (0x12F5228's +4). Then how its entries are drawn set for the kind (0x6A9E50
// under 0x1F000); the second and last kinds get a sorter of their own (four bytes, kept at +0x15C and +0x150). Others are left.
static volatile long g_research_lists_built;
static Window *__fastcall research_list_build(Window *self, void *, uint32_t shown, uint32_t, uint32_t kind, uint32_t of) {
    g_research_lists_built++;
    call<void, uint32_t, uint32_t, uint32_t>(0x6a18b0, self, 0, 0, 0x2010);
    self->at(0x158) = of;
    self->at(0) = 0xf38f70, self->at(4) = 0xf38f5c;
    self->at(0x154) = kind;
    self->at(0x15c) = 0;
    if (!shown) (*(uint8_t *volatile *)0x12f5228)[4] = 1;
    uint32_t drawn;
    switch (kind) {
    case 0: drawn = 0x8000; break;
    case 2: case 3: drawn = 0x4000; break;
    case 1: case 4: {
        uint32_t *const sorter = (uint32_t *)memory(4);
        if (sorter) *sorter = 0xf38f54;
        self->at(0x15c) = (uint32_t)(uintptr_t)sorter, self->at(0x150) = (uint32_t)(uintptr_t)sorter;
        drawn = 0x7000;
        break;
    }
    default: return self;
    }
    call<void, uint32_t, uint32_t>(0x6a9e50, self, 0x1f000, drawn);
    return self;
}
static const uint8_t research_list_build_original[] = {0x6a, 0xff, 0x68, 0x98, 0xcc, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ResearchList::Build", 0x543730, research_list_build_original, &research_list_build, &g_research_lists_built);

// ---- Six::Written(this, into, which) (0xBBEE40): one of six numbers kept, written as text -----------------------------------------------------
// thiscall, ret 8; gives back into. The number (this + 4 * which) is written into the text (0xCD23D0); past the six, into holds an empty text.
static volatile long g_six_written;
static TextBlock **__fastcall six_written(const int32_t *self, void *, TextBlock **into, uint32_t which) {
    g_six_written++;
    if (which <= 5)
        ((void *(__fastcall *)(TextBlock **, int32_t))0xcd23d0)(into, self[which]);
    else
        *into = wide_text(name_at(0xf264ad));
    return into;
}
static const uint8_t six_written_original[] = {0x6a, 0xff, 0x68, 0xab, 0xca, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Six::Written", 0xbbee40, six_written_original, &six_written, &g_six_written);

// ---- ShopKind::Named(into, kind) (0x4CB940): the name of one of seventeen kinds of shop item, as a text of its own -----------------------------
// fastcall, no stack arguments; gives back into. The kind's name looked up in the shop texts (0x12F4C04); into holds a copy of what was found,
// or the shared empty text. The twelfth kind and any past them have no name to look up (none is asked for).
static volatile long g_shop_kinds_named;
static TextBlock **__fastcall shop_kind_named(TextBlock **into, uint32_t kind) {
    g_shop_kinds_named++;
    static const uint32_t names[17] = {0xf330cc, 0xf330a4, 0xf33078, 0xf33054, 0xf32f50, 0xf32f24, 0xf33028, 0xf33000, 0xf32fd4,
                                       0xf32fac, 0xf32f80, 0,        0xf330cc, 0xf32f10, 0xf32ef8, 0xf32ee4, 0xf32ecc};
    NamedText name(kind <= 16 ? names[kind] : 0, 0x4040f0, 0x12f4c04);
    *into = wide_or_none(name.chars());
    return into;
}
static const uint8_t shop_kind_named_original[] = {0x6a, 0xff, 0x68, 0x5c, 0x3c, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ShopKind::Named", 0x4cb940, shop_kind_named_original, &shop_kind_named, &g_shop_kinds_named);

// ---- the kind of a scenery item (its first byte: by its own part, 0x4A1880 then 0xBB5160, or its other, 0x4A18B0 then 0xBB5190), none if neither
static uint32_t item_kind(void *item) {
    if (call<void *>(0x4a1880, item)) return *call<const uint8_t *>(0xbb5160, call<void *>(0x4a1880, item));
    if (call<void *>(0x4a18b0, item)) return *call<const uint8_t *>(0xbb5190, call<void *>(0x4a18b0, item));
    return 0xffffffff;
}
// the box (0..3) for kinds 7..14: none for the fourth (kind 10) or any other
static int item_box(uint32_t kind) {
    const uint32_t k = kind - 7;
    if (k > 7 || k == 3) return -1;
    return k < 3 ? (int)k : 3;
}

// ---- ItemBoxes::Shown(this, item) (0x584CE0): what the box for an item's kind shows (0x67AB30), or none ------------------------------------------
// thiscall, ret 4. The four boxes are kept at +0x150 on.
static volatile long g_item_boxes_shown;
static uint32_t __fastcall item_boxes_shown(uint8_t *self, void *, void *item) {
    g_item_boxes_shown++;
    const int box = item_box(item_kind(item));
    if (box < 0) return 0;
    return call<uint32_t>(0x67ab30, *(void **)(self + 0x150 + 4 * box));
}
static const uint8_t item_boxes_shown_original[] = {0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x10, 0x8b, 0xd9, 0x8b, 0xcf, 0x83, 0xce};
REWRITE("ItemBoxes::Shown", 0x584ce0, item_boxes_shown_original, &item_boxes_shown, &g_item_boxes_shown);

// ---- ItemBoxes::Put(this, item, value) (0x584BB0): an item put in the box for its kind -------------------------------------------------------
// thiscall, ret 8. The box (+0x140 on) is first given its own setting (+0x150 on) through its second table's second entry, then the item and the
// value (0x670730). Gives back what that gave, or (as it happens) the kind less 7 for an item with no box.
static volatile long g_item_boxes_set;
static uint32_t __fastcall item_boxes_show(uint8_t *self, void *, void *item, uint32_t value) {
    g_item_boxes_set++;
    const uint32_t kind = item_kind(item);
    const int box = item_box(kind);
    if (box < 0) return kind - 7;
    uint8_t *const shown = *(uint8_t **)(self + 0x140 + 4 * box);
    own<void, uint32_t>(shown + 4, 4, *(uint32_t *)(self + 0x150 + 4 * box));
    return call<uint32_t, void *, uint32_t>(0x670730, shown, item, value);
}
static const uint8_t item_boxes_show_original[] = {0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x10, 0x8b, 0xf1, 0x8b, 0xcf, 0x83, 0xcb};
REWRITE("ItemBoxes::Put", 0x584bb0, item_boxes_show_original, &item_boxes_show, &g_item_boxes_set);

// ---- RideBoxes::Shown(this, ride) (0x871F20): what the box for a ride's type shows (0x67AB30), or none ---------------------------------------------
// thiscall, ret 4. Only for a ride whose name is set (its +0xC4, 0xBD1420) and whose kind (+0xCC) has a type (+0x58): the type (+0x48) picks one of
// nine boxes (+0x154 on).
static volatile long g_ride_boxes_shown;
static uint32_t __fastcall ride_boxes_shown(uint8_t *self, void *, uint8_t *ride) {
    g_ride_boxes_shown++;
    if (!(uint8_t)call<uint32_t, uint32_t>(0xbd1420, ride + 0xc4, 0)) return 0;
    const uint8_t *const kind = *(const uint8_t **)(ride + 0xcc);
    if (!*(const uint32_t *)(kind + 0x58)) return 0;
    const uint32_t type = *(const uint32_t *)(kind + 0x48);
    static const uint8_t boxes[45] = {   // (as offsets from +0x154 in words; 0xff for none)
        0, 0, 0, 0, 2, 4, 6, 8, 8, 8, 8, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 14, 0xff, 14,
        0xff, 0xff, 0xff, 0xff, 0xff, 10, 12, 6, 6, 6, 6, 4, 4, 4, 6, 0xff, 0xff, 0xff, 12, 12, 20, 8};
    if (type > 44 || boxes[type] == 0xff) return 0;
    return call<uint32_t>(0x67ab30, *(void **)(self + 0x154 + 4 * boxes[type]));
}
static const uint8_t ride_boxes_shown_original[] = {0x56, 0x57, 0x8b, 0x7c, 0x24, 0x0c, 0x8b, 0xf1, 0x6a, 0x00, 0x8d, 0x8f, 0xc4};
REWRITE("RideBoxes::Shown", 0x871f20, ride_boxes_shown_original, &ride_boxes_shown, &g_ride_boxes_shown);

// ---- Described::For(into, kind, what) (0x49DC50): a text made by one of six describers, or the shared empty one ----------------------------------
// fastcall, ret 4; gives back into.
static volatile long g_described;
static void *__fastcall described_for(void *into, uint32_t kind, uint32_t what) {
    g_described++;
    static const uint32_t describers[6] = {0x49d5a0, 0x49cd90, 0x49d650, 0x49d7d0, 0x49d950, 0x49dad0};
    if (kind <= 5)
        call<void, uint32_t>(describers[kind], into, what);
    else
        *(TextBlock **)into = no_wide_text();
    return into;
}
static const uint8_t described_for_original[] = {0x51, 0x83, 0xfa, 0x05, 0x56, 0x8b, 0xf1, 0xc7, 0x44, 0x24, 0x04, 0x00, 0x00};
REWRITE("Described::For", 0x49dc50, described_for_original, &described_for, &g_described);

// ---- Device::Checked(this, code) (0xC57E40): a code that went wrong reported, by what it was -----------------------------------------------------
// thiscall, ret 4; gives back the code. Codes -1..-6 are reported (0xC50A80) as 0x1080..0x1085, any lower as 0x1086; none at all for one that is fine.
static volatile long g_device_checks;
static int32_t __fastcall device_checked(void *self, void *, int32_t code) {
    g_device_checks++;
    if (code >= 0) return code;
    call<void, uint32_t>(0xc50a80, self, code >= -6 ? (uint32_t)(0x107f - code) : 0x1086);
    return code;
}
static const uint8_t device_checked_original[] = {0x56, 0x8b, 0x74, 0x24, 0x08, 0x85, 0xf6, 0x0f, 0x8d, 0x80, 0x00, 0x00, 0x00};
REWRITE("Device::Checked", 0xc57e40, device_checked_original, &device_checked, &g_device_checks);

// ---- Contest::Construct(this, a, b, c, kind) (0xB98420): a contest made from its base (0xB982D0 given a, b and c), by kind --------------------
// thiscall, ret 0x10; gives back this. Its table set and no stage (+0x1D0 -1) or result (+0x1D4) yet; then kind 0 starts it at stage 0, 3 at
// stage 2, 2 at stage 4 counting it (+0x1B8) and 1 at stage 6 counting it (+0x1BC). Any other kind is left.
static volatile long g_contests_made;
static uint8_t *__fastcall contest_construct(uint8_t *self, void *, uint32_t a, uint32_t b, uint32_t c, uint32_t kind) {
    g_contests_made++;
    call<void, uint32_t, uint32_t, uint32_t>(0xb982d0, self, a, b, c);
    uint32_t *const w = (uint32_t *)self;
    w[0] = 0xf9cd00;
    w[0x1d0 / 4] = 0xffffffff, w[0x1d4 / 4] = 0;
    switch (kind) {
    case 0: w[0x1d0 / 4] = 0; break;
    case 1: w[0x1bc / 4]++, w[0x1d0 / 4] = 6; break;
    case 2: w[0x1b8 / 4]++, w[0x1d0 / 4] = 4; break;
    case 3: w[0x1d0 / 4] = 2; break;
    }
    return self;
}
static const uint8_t contest_construct_original[] = {0x8b, 0x44, 0x24, 0x0c, 0x8b, 0x54, 0x24, 0x04, 0x56, 0x8b, 0xf1, 0x8b, 0x4c};
REWRITE("Contest::Construct", 0xb98420, contest_construct_original, &contest_construct, &g_contests_made);

// ---- Shop::SetMode(this, mode) (0x4C7A90): a shop's mode changed, and what it shows set for the new one --------------------------------------------
// thiscall, ret 4. Nothing if the mode (+0xC4) is already that; mode 0 is only kept. Otherwise the view is chosen by the mode (1 and 4: 0; 2: 1,
// starting over (+0xC8, +0x90); 3: 6, made ready (0x4C7140) and marked fresh; 4 first cleared (0x4C6A40); 5: 7; 6: 8; others: the mode with its
// low byte cleared) and shown (0x4C5890, then 0x7D6560 on what it gave), which is given back. The fresh mark is the mode's own low byte (as it lies).
static volatile long g_shop_modes;
static uint32_t __fastcall shop_set_mode(uint8_t *self, void *, uint32_t mode) {
    g_shop_modes++;
    uint32_t *const kept = (uint32_t *)(self + 0xc4);
    if (*kept == mode) return mode;
    *kept = mode;
    const uint32_t asked = mode;
    volatile uint8_t *const fresh = (volatile uint8_t *)&mode;
    *fresh = 0;
    uint32_t view;
    switch (asked) {
    case 0: return asked;
    case 1: view = 0; break;
    case 2: view = 1, *(uint32_t *)(self + 0xc8) = 0, *(uint32_t *)(self + 0x90) = 0; break;
    case 3: view = 6, *fresh = 1, call<void>(0x4c7140, self); break;
    case 4: view = 0, call<void>(0x4c6a40, self); break;
    case 5: view = 7; break;
    case 6: view = 8; break;
    default: view = *(volatile uint32_t *)&mode; break;
    }
    void *const shown = call<void *, uint32_t, uint32_t>(0x4c5890, self, view, *(volatile uint32_t *)&mode);
    return call<uint32_t>(0x7d6560, shown);
}
static const uint8_t shop_set_mode_original[] = {0x8b, 0x44, 0x24, 0x04, 0x56, 0x8b, 0xf1, 0x39, 0x86, 0xc4, 0x00, 0x00, 0x00};
REWRITE("Shop::SetMode", 0x4c7a90, shop_set_mode_original, &shop_set_mode, &g_shop_modes);

// ---- RideStats::Total(this) (0x7E2180): one of eight figures added up over a ride's cars ----------------------------------------------------------
// thiscall, no arguments. For each car of the ride (+0x158: its count at +0x48, each from 0x773710) the figure picked by +0x154 (the car's own
// functions from +0x50 on) is added; a pick past the eight adds nothing.
static volatile long g_ride_stats;
static int32_t __fastcall ride_stats_total(uint8_t *self) {
    g_ride_stats++;
    int32_t total = 0;
    for (int32_t k = 0; k < *(int32_t *)(*(uint8_t **)(self + 0x158) + 0x48); k++) {
        void *const car = call<void *, int32_t>(0x773710, *(void **)(self + 0x158), k);
        const uint32_t pick = *(uint32_t *)(self + 0x154);
        if (pick <= 7) total += own<int32_t>(car, 0x50 + 4 * pick);
    }
    return total;
}
static const uint8_t ride_stats_total_original[] = {0x53, 0x8b, 0xd9, 0x8b, 0x8b, 0x58, 0x01, 0x00, 0x00, 0x8b, 0x41, 0x48, 0x56};
REWRITE("RideStats::Total", 0x7e2180, ride_stats_total_original, &ride_stats_total, &g_ride_stats);

// ---- Placer::Place(this, where, thing, how) (0x720F70): a thing placed by the placer for its kind (its own function at +0x30) ------------------------
// thiscall, ret 0xC. Kinds 0, 1, 2, 4 and 5 have placers (0x71EA30, 0x71EA70, 0x71EAE0, 0x71EB50, 0x71EBC0, each given where, thing and how);
// gives back what that gave, or for another kind no (the kind with its low byte cleared).
static volatile long g_placed;
static uint32_t __fastcall placer_place(void *self, void *, uint32_t where, void *thing, uint32_t how) {
    g_placed++;
    const uint32_t kind = own<uint32_t>(thing, 0x30);
    static const uint32_t placers[6] = {0x71ea30, 0x71ea70, 0x71eae0, 0, 0x71eb50, 0x71ebc0};
    if (kind > 5 || !placers[kind]) return kind & ~0xffu;
    return call<uint32_t, uint32_t, void *, uint32_t>(placers[kind], self, where, thing, how);
}
static const uint8_t placer_place_original[] = {0x56, 0x8b, 0x74, 0x24, 0x0c, 0x8b, 0x06, 0x57, 0x8b, 0xf9, 0x8b, 0xce, 0xff};
REWRITE("Placer::Place", 0x720f70, placer_place_original, &placer_place, &g_placed);

// ---- Fives::Refresh(this, which) (0xB4CDC0): one of five parts (0x54 bytes each from +0x38) given its own value (+0x4C in it) -------------------
// thiscall, ret 4. Which 0..3 are the first four parts and 5 the fifth (4 is none): the part's own second function is given the value, which is also
// left where which was. Gives back what that gave, or this.
static volatile long g_fives_refreshed;
static uint32_t __fastcall fives_refresh(uint8_t *self, void *, uint32_t which) {
    g_fives_refreshed++;
    if (which > 5 || which == 4) return (uint32_t)(uintptr_t)self;
    uint8_t *const part = self + 0x38 + 0x54 * (which == 5 ? 4 : which);
    const uint32_t value = *(uint32_t *)(part + 0x4c);
    *(volatile uint32_t *)&which = value;
    return own<uint32_t, uint32_t>(part, 4, value);
}
static const uint8_t fives_refresh_original[] = {0x8b, 0xc1, 0x8b, 0x4c, 0x24, 0x04, 0x83, 0xf9, 0x05, 0x77, 0x7e, 0xff, 0x24};
REWRITE("Fives::Refresh", 0xb4cdc0, fives_refresh_original, &fives_refresh, &g_fives_refreshed);

// ---- Fours::Refresh(this, which) (0x632EF0): one of four parts (from +0x19C) given its own value, if which can be ---------------------------------
// thiscall, ret 4. If 0x631D30 allows which, which 1, 2, 6 and 8 are the four parts: the part's own second function given its value (+0x50 in it),
// which is also left where which was. Any other (or not allowed) goes to 0x632930. Gives back what was called's answer.
static volatile long g_fours_refreshed;
static uint32_t __fastcall fours_refresh(uint8_t *self, void *, uint32_t which) {
    g_fours_refreshed++;
    const uint8_t allowed = (uint8_t)call<uint32_t, uint32_t>(0x631d30, self, which);
    int part_no = -1;
    if (allowed) part_no = which == 1 ? 0 : which == 2 ? 1 : which == 6 ? 2 : which == 8 ? 3 : -1;
    if (part_no < 0) return call<uint32_t, uint32_t>(0x632930, self, which);
    static const uint16_t parts[4] = {0x19c, 0x1f4, 0x248, 0x29c}, values[4] = {0x1ec, 0x240, 0x294, 0x2e8};
    uint8_t *const part = self + parts[part_no];
    const uint32_t value = *(uint32_t *)(self + values[part_no]);
    *(volatile uint32_t *)&which = value;
    return own<uint32_t, uint32_t>(part, 4, value);
}
static const uint8_t fours_refresh_original[] = {0x56, 0x8b, 0x74, 0x24, 0x08, 0x56, 0x8b, 0xd1, 0xe8, 0x33, 0xee, 0xff, 0xff};
REWRITE("Fours::Refresh", 0x632ef0, fours_refresh_original, &fours_refresh, &g_fours_refreshed);

// ---- a shop item's description: by its first part (0x4A1800, 0xBB5130, then 0xBB3E70), its second (0x4A1840, 0xBB4280, 0xBB3E70) or its third
// (0x4A1880, 0xBB5160); none if it has none of them
static const uint8_t *shop_item_described(void *item) {
    if (call<void *>(0x4a1800, item)) return call<const uint8_t *>(0xbb3e70, call<void *>(0xbb5130, call<void *>(0x4a1800, item)));
    if (call<void *>(0x4a1840, item)) return call<const uint8_t *>(0xbb3e70, call<void *>(0xbb4280, call<void *>(0x4a1840, item)));
    if (call<void *>(0x4a1880, item)) return call<const uint8_t *>(0xbb5160, call<void *>(0x4a1880, item));
    return nullptr;
}
// a box given its own setting (kept 0x30 on from it, in the panel) through its second table's second entry, then the item and value (0x670730)
static uint32_t box_put(uint8_t *self, uint32_t box, uint32_t setting, void *item, uint32_t value) {
    uint8_t *const shown = *(uint8_t **)(self + box);
    own<void, uint32_t>(shown + 4, 4, *(uint32_t *)(self + setting));
    return call<uint32_t, void *, uint32_t>(0x670730, shown, item, value);
}

// ---- ShopPanel::Read(this, item) (0x555740): what the box for a shop item's kind shows (0x67AB30), or none ------------------------------------
// thiscall, ret 4. The boxes read here are the second set (0x30 on from those ShopPanel::Show fills).
static volatile long g_shop_panels_read;
static uint32_t __fastcall shop_panel_shown(uint8_t *self, void *, void *item) {
    g_shop_panels_read++;
    const uint8_t *const described = shop_item_described(item);
    const uint32_t box = described ? shop_box(*described) : 0;
    if (!box) return 0;
    return call<uint32_t>(0x67ab30, *(void **)(self + box + 0x30));
}
static const uint8_t shop_panel_shown_original[] = {0x56, 0x8b, 0x74, 0x24, 0x08, 0x57, 0x8b, 0xf9, 0x8b, 0xce, 0xe8, 0xb1, 0xc0};
REWRITE("ShopPanel::Read", 0x555740, shop_panel_shown_original, &shop_panel_shown, &g_shop_panels_read);

// ---- ShopPanel::Put(this, item, value) (0x555520): a shop item put in the box for its kind (see box_put) ------------------------------------------
// thiscall, ret 8. Gives back what putting gave; for none, as it happens, 0 for an item with no description, 8 for a kind with no box below 22,
// or the kind itself past them.
static volatile long g_shop_panels_put;
static uint32_t __fastcall shop_panel_put(uint8_t *self, void *, void *item, uint32_t value) {
    g_shop_panels_put++;
    const uint8_t *const described = shop_item_described(item);
    if (!described) return 0;
    const uint32_t kind = *described;
    if (kind > 21) return kind;
    const uint32_t box = shop_box(kind);
    if (!box) return 8;
    return box_put(self, box, box + 0x30, item, value);
}
static const uint8_t shop_panel_put_original[] = {0x56, 0x57, 0x8b, 0x7c, 0x24, 0x0c, 0x8b, 0xf1, 0x8b, 0xcf, 0xe8, 0xd1, 0xc2};
REWRITE("ShopPanel::Put", 0x555520, shop_panel_put_original, &shop_panel_put, &g_shop_panels_put);

// ---- RideBoxes::Put(this, ride, value) (0x871CB0): a ride put in the box for its type (see box_put; each box's setting just after it) -------------
// thiscall, ret 8. As RideBoxes::Shown picks (from +0x150), save that a kind with its 26th flag (+4) set has its own box (+0x1A8). Gives back what
// putting gave, or (as it happens) what stopped it: the name's answer, the ride's kind, or its type.
static volatile long g_ride_boxes_put;
static uint32_t __fastcall ride_boxes_put(uint8_t *self, void *, uint8_t *ride, uint32_t value) {
    g_ride_boxes_put++;
    const uint32_t named = call<uint32_t, uint32_t>(0xbd1420, ride + 0xc4, 0);
    if (!(uint8_t)named) return named;
    const uint8_t *const kind = *(const uint8_t **)(ride + 0xcc);
    if (!*(const uint32_t *)(kind + 0x58)) return (uint32_t)(uintptr_t)kind;
    if (*(const uint32_t *)(kind + 4) >> 25 & 1) return box_put(self, 0x1a8, 0x1ac, ride, value);
    const uint32_t type = *(const uint32_t *)(kind + 0x48);
    static const uint8_t picks[45] = {0, 0, 0, 0, 1, 2, 3, 4, 4, 4, 4, 9, 9, 9, 9, 9, 9, 9, 9, 9, 5, 9, 5, 9, 9, 9, 9, 9, 6, 7, 3, 3, 3, 3, 2, 2, 2,
                                      3, 9, 9, 9, 7, 7, 8, 4};
    static const uint16_t boxes[9] = {0x150, 0x158, 0x160, 0x168, 0x170, 0x188, 0x178, 0x180, 0x1a0};
    if (type > 44 || picks[type] == 9) return type;
    const uint32_t box = boxes[picks[type]];
    return box_put(self, box, box + 4, ride, value);
}
static const uint8_t ride_boxes_put_original[] = {0x56, 0x57, 0x8b, 0x7c, 0x24, 0x0c, 0x8b, 0xf1, 0x6a, 0x00, 0x8d, 0x8f, 0xc4};
REWRITE("RideBoxes::Put", 0x871cb0, ride_boxes_put_original, &ride_boxes_put, &g_ride_boxes_put);

// ---- Advisor::Speak(this, topic) (0x7A0860): one of the advisor's topics spoken -----------------------------------------------------------------
// thiscall, ret 4. Topics 0 and 14..24 each have their own speaker (16 and 21 are the general one, 0x7A0030, given 0x10 or 0x15, which is also left
// where the topic was); gives back what it gave. Topics 1..13 give back 11 and any past 24 the topic, as they happen to.
static volatile long g_advisor_spoke;
static uint32_t __fastcall advisor_speak(void *self, void *, uint32_t topic) {
    g_advisor_spoke++;
    if (topic > 24) return topic;
    if (topic >= 1 && topic <= 13) return 11;
    if (topic == 16 || topic == 21) {
        const uint32_t general = topic == 16 ? 0x10 : 0x15;
        *(volatile uint32_t *)&topic = general;
        return call<uint32_t, uint32_t>(0x7a0030, self, general);
    }
    static const uint32_t speakers[25] = {0x7a0000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x79df20, 0x79df80, 0, 0x7a0180, 0x7a02b0,
                                          0x79df50, 0x79dfb0, 0, 0x79dfb0, 0x7a03a0, 0x7a0480};
    return call<uint32_t>(speakers[topic], self);
}
static const uint8_t advisor_speak_original[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xf8, 0x18, 0x77, 0x6d, 0x0f, 0xb6, 0x80, 0x0c};
REWRITE("Advisor::Speak", 0x7a0860, advisor_speak_original, &advisor_speak, &g_advisor_spoke);

// ---- a texture format's bits per texel and the least size a level may have (1, or 4 for the block-packed ones); none for an unknown format
struct TexelFormat {
    uint32_t bits, least;
};
static TexelFormat texel_format(uint32_t format) {
    // by format 1..29: 24, 32, 16, 8 (least 1), 4 and 8 (least 4), 64, 128, or none
    static const uint8_t kinds[29] = {0, 1, 1, 2, 2, 8, 3, 2, 2, 2, 3, 2, 2, 8, 8, 2, 2, 4, 5, 5, 3, 3, 8, 2, 1, 6, 1, 6, 7};
    static const TexelFormat formats[9] = {{24, 1}, {32, 1}, {16, 1}, {8, 1}, {4, 4}, {8, 4}, {64, 1}, {128, 1}, {0, 1}};
    if (format - 1 > 28) return formats[8];
    return formats[kinds[format - 1]];
}
static uint32_t at_least(uint32_t least, uint32_t size) { return least < size ? size : least; }

// ---- CubeTexture::Bytes(this) (0xC5C060): how many bytes a cube texture's six faces take, all levels -----------------------------------------------
// thiscall, no arguments. Its edge (+0x14), levels (+0x18), format (+0x20; none unless +0x24 is set).
static volatile long g_cube_bytes;
static uint32_t __fastcall cube_texture_bytes(const uint8_t *self) {
    g_cube_bytes++;
    const uint32_t *const w = (const uint32_t *)self;
    const TexelFormat f = w[0x24 / 4] ? texel_format(w[0x20 / 4]) : TexelFormat{0, 1};
    uint32_t texels = 0;
    for (uint32_t level = 0; level < w[0x18 / 4]; level++) {
        const uint32_t edge = at_least(f.least, w[0x14 / 4] >> (level & 31));
        texels += edge * edge;
    }
    return texels * f.bits * 6 >> 3;
}
static const uint8_t cube_texture_bytes_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xd1, 0x8b, 0x42, 0x24, 0x57, 0x33, 0xff, 0x85};
REWRITE("CubeTexture::Bytes", 0xc5c060, cube_texture_bytes_original, &cube_texture_bytes, &g_cube_bytes);

// ---- FlatTexture::Bytes(this) (0xC5BEC0): how many bytes a texture takes, all levels -------------------------------------------------------------------
// thiscall, no arguments. Its width (+0x14), height (+0x18), levels (+0x1C), format (+0x24; none unless +0x28 is set).
static volatile long g_flat_bytes;
static uint32_t __fastcall flat_texture_bytes(const uint8_t *self) {
    g_flat_bytes++;
    const uint32_t *const w = (const uint32_t *)self;
    const TexelFormat f = w[0x28 / 4] ? texel_format(w[0x24 / 4]) : TexelFormat{0, 1};
    uint32_t bits = 0;
    for (uint32_t level = 0; level < w[0x1c / 4]; level++)
        bits += at_least(f.least, w[0x14 / 4] >> (level & 31)) * at_least(f.least, w[0x18 / 4] >> (level & 31)) * f.bits;
    return bits >> 3;
}
static const uint8_t flat_texture_bytes_original[] = {0x83, 0xec, 0x10, 0x8b, 0xd1, 0x8b, 0x42, 0x28, 0x56, 0x33, 0xf6, 0x85, 0xc0};
REWRITE("FlatTexture::Bytes", 0xc5bec0, flat_texture_bytes_original, &flat_texture_bytes, &g_flat_bytes);

// ---- Terrain::Corners(out, x, y, turn) (0x71DA80): a terrain cell's four corner heights, in the order its turn (0..3) sees them -----------------------
// stdcall in form (this unused), ret 0x10. The terrain (0x40A090) is made ready first if it is not (+0x2C bit 0; 0x800860); its grid (+0x54) has a
// row's length (byte +4) and the cells (+0x24, 24 bytes each), each with its corners as four words. Another turn leaves out as it was. Gives back the
// cells (or, for another turn, the grid), as it happens.
static volatile long g_terrain_corners;
static uint32_t __fastcall terrain_corners(void *, void *, uint32_t *out, uint32_t x, uint32_t y, uint32_t turn) {
    g_terrain_corners++;
    uint8_t *const terrain = ((uint8_t * (__cdecl *)())0x40a090)();
    if (!(terrain[0x2c] & 1)) call<void>(0x800860, terrain);
    const uint8_t *const grid = *(const uint8_t **)(terrain + 0x54);
    const uint32_t t = (uint32_t)(int32_t)(int8_t)turn;
    if (t > 3) return (uint32_t)(uintptr_t)grid;
    static const uint8_t orders[4][4] = {{1, 3, 0, 2}, {0, 2, 3, 1}, {2, 3, 0, 1}, {0, 1, 2, 3}};
    for (int k = 0; k < 4; k++) {
        const uint32_t *const cells = *(const uint32_t *const *)(grid + 0x24);
        out[k] = cells[6 * (grid[4] * (uint8_t)x + (uint8_t)y) + orders[t][k]];
    }
    return *(const uint32_t *)(grid + 0x24);
}
static const uint8_t terrain_corners_original[] = {0x56, 0xe8, 0x0a, 0xc6, 0xce, 0xff, 0x8b, 0xf0, 0xf6, 0x46, 0x2c, 0x01, 0x75};
REWRITE("Terrain::Corners", 0x71da80, terrain_corners_original, &terrain_corners, &g_terrain_corners);

// ---- Placing::Find(this, where, wanted) (0x58A400): what a placing tool is over found, and which way it faces ------------------------------------
// thiscall, ret 8. The thing is looked for (0x5D1D80 on where: the tool's kind +0xF4, its set +0xF8, and the ten words wanted); if none, again with
// wanted's fourth word turned over (none to one, anything else to none), in a copy. What was found (+0x104) is let go unless its kind (its
// +0x18, +8, +4, first word, +0x44) allows it (0x981700). For something found, some tool kinds (0x13..0x80) set its facing (+0x100: 3, or 4 when the
// thing's +0x18 +0x30 is set; others the other way round), and the tool's look is redone (0x589440). Then the tool is shown (0x589180, given back).
static volatile long g_placing_found;
static uint32_t __fastcall placing_find(uint8_t *self, void *, void *where, const uint32_t *wanted) {
    g_placing_found++;
    uint32_t *const w = (uint32_t *)self;
    w[0x104 / 4] = call<uint32_t, uint32_t, uint32_t, const uint32_t *>(0x5d1d80, where, w[0xf4 / 4], w[0xf8 / 4], wanted);
    if (!w[0x104 / 4]) {
        uint32_t copy[10];
        for (int k = 0; k < 10; k++) copy[k] = wanted[k];
        copy[3] = copy[3] == 0;
        w[0x104 / 4] = call<uint32_t, uint32_t, uint32_t, const uint32_t *>(0x5d1d80, where, w[0xf4 / 4], w[0xf8 / 4], copy);
    }
    if (w[0x104 / 4]) {
        const uint8_t *const found = *(const uint8_t **)(uintptr_t)(w[0x104 / 4] + 0x18);
        const uint8_t *const kind = **(const uint8_t *const **)(*(const uint8_t *const *)(found + 8) + 4);
        if (!(uint8_t)call<uint32_t>(0x981700, (void *)(kind + 0x44))) w[0x104 / 4] = 0;
    }
    if (w[0x104 / 4]) {
        // by tool kind from 0x13: 0 faces 3 (4 when set), 1 the other way, 2 not at all
        static const char facings[] = "01000222222222222222222222222222222222222222222222222222222220222222222222222200000002222000101011101100000100";
        const uint32_t k = w[0xf4 / 4] - 0x13;
        if (k <= 0x6d && facings[k] != '2') {
            const uint8_t set = (*(const uint8_t **)(uintptr_t)(w[0x104 / 4] + 0x18))[0x30] != 0;
            w[0x100 / 4] = facings[k] == '0' ? 3 + set : 4 - set;
        }
        call<void>(0x589440, self);
    }
    return call<uint32_t>(0x589180, self);
}
static const uint8_t placing_find_original[] = {0x83, 0xec, 0x28, 0x53, 0x55, 0x8b, 0x6c, 0x24, 0x34, 0x56, 0x8b, 0x74, 0x24};
REWRITE("Placing::Find", 0x58a400, placing_find_original, &placing_find, &g_placing_found);

// ---- Walker::Face(this, centred) (0xA065F0): a walk over a footprint set up for its facing -----------------------------------------------------
// thiscall, ret 4; gives back 1. The steps along and across (+0x20..+0x2C) start at none. For facings 0..3 (+0x14) the start (+0x18, +0x1C) is the
// place (+8, +0xC), moved back by half the footprint (its +0x44, +0x48, halved) when centred, turned with the facing, and the two steps set to
// match. With the terrain made ready (0x40A090; 0x800860), the facing's corner order is kept as bytes (+0x30..+0x33) and as words (+0x34..+0x40).
static volatile long g_walkers_faced;
static uint32_t __fastcall walker_face(uint8_t *self, void *, uint32_t centred) {
    g_walkers_faced++;
    int32_t *const w = (int32_t *)self;
    int32_t half_x = 0, half_y = 0;
    w[0x20 / 4] = w[0x24 / 4] = w[0x28 / 4] = w[0x2c / 4] = 0;
    if ((uint8_t)centred) {
        const int32_t *const print = *(const int32_t *const *)self;
        half_x = print[0x44 / 4] >> 1, half_y = print[0x48 / 4] >> 1;
    }
    const int32_t x = w[8 / 4], y = w[0xc / 4];
    switch ((uint32_t)w[0x14 / 4]) {
    case 0: w[0x18 / 4] = x - half_x, w[0x1c / 4] = y - half_y, w[0x20 / 4] = 1, w[0x2c / 4] = 1; break;
    case 1: w[0x18 / 4] = x - half_y, w[0x1c / 4] = y + half_x, w[0x24 / 4] = -1, w[0x28 / 4] = 1; break;
    case 2: w[0x18 / 4] = x + half_x, w[0x1c / 4] = y + half_y, w[0x20 / 4] = -1, w[0x2c / 4] = -1; break;
    case 3: w[0x18 / 4] = x + half_y, w[0x1c / 4] = y - half_x, w[0x28 / 4] = -1, w[0x24 / 4] = 1; break;
    }
    uint8_t *const terrain = ((uint8_t * (__cdecl *)())0x40a090)();
    if (!(terrain[0x2c] & 1)) call<void>(0x800860, terrain);
    const uint32_t facing = (uint32_t)w[0x14 / 4];
    if (facing > 3) return 1;
    static const uint8_t corners[4][4] = {{0, 1, 2, 3}, {2, 0, 3, 1}, {3, 2, 1, 0}, {1, 3, 0, 2}};
    static const uint8_t words[4][4] = {{0, 1, 2, 3}, {1, 3, 0, 2}, {3, 2, 1, 0}, {2, 0, 3, 1}};
    for (int k = 0; k < 4; k++) self[0x30 + k] = corners[facing][k];
    for (int k = 0; k < 4; k++) w[0x34 / 4 + k] = words[facing][k];
    return 1;
}
static const uint8_t walker_face_original[] = {0x8a, 0x54, 0x24, 0x04, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x57, 0x33, 0xff, 0x33};
REWRITE("Walker::Face", 0xa065f0, walker_face_original, &walker_face, &g_walkers_faced);

// ---- Footprint::Placed(this, out, x, y, height, area, turn, unused) (0x8470F0): where a footprint lands, turned within an area ------------------------------
// thiscall, ret 0x1C; gives back y. Out gets the footprint's kind (+0x20), its height (+0x2C) moved from the area's floor (+0x10) to height, and its two
// facings (+0x30, +0x34) turned by turn (a negative turn first made one of 0..3), all mod 4. Its size (a box of four words zeroed by 0x843900, filled by
// its own function at +0x1C and turned by 0x843A30) and its place in the area (+0x24, +0x28 from the area's corner) give where it lands for turns 0..3,
// moved to x, y.
static volatile long g_footprints_placed;
static int32_t __fastcall footprint_placed(uint8_t *self, void *, int32_t *out, int32_t x, int32_t y, int32_t height, const int32_t *area, int32_t turn, uint32_t) {
    g_footprints_placed++;
    const int32_t *const w = (const int32_t *)self;
    out[0] = w[0x20 / 4];
    out[3] = w[0x2c / 4] - area[4] + height;
    if (turn < 0) turn += 4;
    out[4] = (w[0x30 / 4] + turn) & 3;
    out[5] = (w[0x34 / 4] + turn) & 3;
    int32_t size[6];
    call<void>(0x843900, size);
    own<void, int32_t *>(self, 0x1c, size);
    call<void, int32_t>(0x843a30, size, turn);
    const int32_t along = w[0x24 / 4] - area[0], across = w[0x28 / 4] - area[1];
    switch ((uint32_t)turn) {
    case 0: out[1] = along, out[2] = across; break;
    case 1: out[1] = across, out[2] = area[2] - area[0] - size[3] - along + size[1]; break;
    case 2:
        out[1] = area[2] - area[0] - size[2] - along + size[0];
        out[2] = area[3] - area[1] - size[3] - across + size[1];
        break;
    case 3: out[1] = area[3] - area[1] - size[2] - across + size[0], out[2] = along; break;
    }
    out[1] += x, out[2] += y;
    return y;
}
static const uint8_t footprint_placed_original[] = {0x8b, 0x54, 0x24, 0x10, 0x83, 0xec, 0x18, 0x53, 0x8b, 0x5c, 0x24, 0x30, 0x55};
REWRITE("Footprint::Placed", 0x8470f0, footprint_placed_original, &footprint_placed, &g_footprints_placed);

// ---- Mesh::Gather(this, group, a, b, c, nearest, found) (0x95B6B0): each triangle of a group handed on, by its kind --------------------------------
// thiscall, ret 0x18. nearest starts far off (1e20 as a float) and found at none. Each triangle (+0x14: 16 bytes each, +0x1C of them) of the group
// (its +8) is handed, with a, b and c and its three corners (+0, +2, +4: points of 16 bytes from +0) in the order its kind (+0xA bits 1..3) says, to
// one of three (0x95DF40, 0x95E160 also given its +0xC, or 0x95DD10). Gives back the count of triangles looked at. (The function keeps its counts
// where nearest and found were given, as the game's does.)
static volatile long g_mesh_gathers;
static uint32_t __fastcall mesh_gather(uint8_t *self, void *, uint32_t group, uint32_t a, uint32_t b, uint32_t c, uint32_t *nearest, uint32_t *found) {
    g_mesh_gathers++;
    uint32_t *const far_off = nearest, *const none = found;
    *far_off = 0x60ad78ec, *none = 0;
    volatile uint32_t *const count = (volatile uint32_t *)&found, *const at = (volatile uint32_t *)&nearest;
    *count = 0;
    if (*(int32_t *)(self + 0x1c) <= 0) return 0;
    *at = 0;
    // corner orders for kinds 1..7 (0x95DF40 for 1, 2, 4; 0x95E160 for 3, 5, 6; 0x95DD10 for 7)
    static const uint8_t orders[8][3] = {{0, 0, 0}, {0, 1, 2}, {1, 2, 0}, {0, 1, 2}, {2, 0, 1}, {2, 0, 1}, {1, 2, 0}, {0, 1, 2}};
    static const uint8_t takers[8] = {0, 1, 1, 2, 1, 2, 2, 3};
    do {
        const uint8_t *const tri = *(const uint8_t **)(self + 0x14) + *at;
        if (*(const uint16_t *)(tri + 8) == group) {
            const uint32_t kind = (tri[0xa] & 0xe) >> 1;
            if (kind) {
                const uint8_t *const points = *(const uint8_t **)self;
                const uint16_t *const corners = (const uint16_t *)tri;
                const uint8_t *const p0 = points + 16 * corners[orders[kind][0]], *const p1 = points + 16 * corners[orders[kind][1]],
                                     *const p2 = points + 16 * corners[orders[kind][2]];
                typedef void(__fastcall * Seven)(uint32_t, uint32_t, uint32_t, uint32_t, const uint8_t *, const uint8_t *, const uint8_t *, uint32_t *,
                                                 uint32_t *);
                typedef void(__fastcall * Six)(uint32_t, uint32_t, uint32_t, const uint8_t *, const uint8_t *, const uint8_t *, uint32_t *, uint32_t *);
                const uint32_t also = *(const uint32_t *)(tri + 0xc);
                if (takers[kind] == 1)
                    ((Seven)0x95df40)(a, b, c, also, p0, p1, p2, none, far_off);
                else if (takers[kind] == 2)
                    ((Seven)0x95e160)(a, b, c, also, p0, p1, p2, none, far_off);
                else
                    ((Six)0x95dd10)(a, b, c, p0, p1, p2, none, far_off);
            }
        }
        *count = *count + 1, *at = *at + 16;
    } while ((int32_t)*count < *(int32_t *)(self + 0x1c));
    return *count;
}
static const uint8_t mesh_gather_original[] = {0x53, 0x8b, 0x5c, 0x24, 0x1c, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x20, 0x33, 0xc0};
REWRITE("Mesh::Gather", 0x95b6b0, mesh_gather_original, &mesh_gather, &g_mesh_gathers);

// ---- Visits::Note(this, thing) (0x7F1ED0): a thing seen, kept in the list to look at or handed on now ------------------------------------------------
// thiscall, ret 4. Things of kinds 4..9 and 11 (+0x120) are kept only if their kind's flag (+4: bits 0..4, 6, 5) is set; 12 and 13 never; any other
// always. One kept goes on the end of the list (+0x38: the things, room +0x3C, count +0x40; grown by 0x7F0660 to twice its room when full), and the
// list's things are given back. One not kept is looked up for the whole (this less 0x174, 0x7EB8D0) and, if found, its own first function given 1
// (also left where the thing was), which is given back; or none.
static volatile long g_visits_noted;
static uint32_t __fastcall visits_note(uint8_t *self, void *, uint8_t *thing) {
    g_visits_noted++;
    static const int8_t flags[10] = {0, 1, 2, 3, 4, 6, -1, 5, -2, -2};   // for kinds 4..13: -1 always kept, -2 never
    const uint32_t k = (uint32_t)thing[0x120] - 4;
    const int flag = k <= 9 ? flags[k] : -1;
    const bool kept = flag == -1 || (flag >= 0 && (*(uint32_t *)(self + 4) >> flag & 1));
    if (!kept) {
        void *const found = call<void *, uint8_t *>(0x7eb8d0, thing, self - 0x174);
        if (!found) return 0;
        *(volatile uint32_t *)&thing = 1;
        return own<uint32_t, uint32_t>(found, 0, 1);
    }
    uint8_t *const list = self + 0x38;
    int32_t *const room = (int32_t *)(list + 4), *const count = (int32_t *)(list + 8);
    if (*count >= *room && *room * 2 > *room) call<void, int32_t>(0x7f0660, list, *room * 2);
    const int32_t n = *count;
    if (n + 1 > *room) call<void, int32_t>(0x7f0660, list, n + 1);
    *count = n + 1;
    uint8_t **const things = *(uint8_t ***)list;
    things[n] = thing;
    return (uint32_t)(uintptr_t)things;
}
static const uint8_t visits_note_original[] = {0x55, 0x8b, 0x6c, 0x24, 0x08, 0x0f, 0xb6, 0x85, 0x20, 0x01, 0x00, 0x00, 0x83};
REWRITE("Visits::Note", 0x7f1ed0, visits_note_original, &visits_note, &g_visits_noted);

// ---- Layers::Cell(this, x, y, layer, value) (0x89CAF0): a grid cell's piece on one of four layers, made when there is none -------------------------
// thiscall, ret 0x10; gives back the piece. The grid (+8: four pieces a cell, rows of +0 cells) is looked in; a missing piece is made (0x60 bytes, by
// the layer's own maker: 0x891920, 0x891960, 0x8919A0, 0x8919E0) and given the value (+0x10). One already there is given back as it is.
static volatile long g_layer_cells;
static uint32_t __fastcall layers_cell(uint8_t *self, void *, int32_t x, int32_t y, uint32_t layer, uint32_t value) {
    g_layer_cells++;
    const uint32_t at = (((*(uint32_t *)self * y + x) << 4) + layer) << 2;
    const uint32_t there = *(uint32_t *)(*(uint8_t **)(self + 8) + at);
    if (there) return there;
    static const uint32_t makers[4] = {0x891920, 0x891960, 0x8919a0, 0x8919e0};
    if (layer <= 3) {
        void *const room = memory(0x60);
        *(uint32_t *)(*(uint8_t **)(self + 8) + at) = room ? call<uint32_t>(makers[layer], room) : 0;
    }
    uint8_t *const piece = *(uint8_t **)(*(uint8_t **)(self + 8) + at);
    *(uint32_t *)(piece + 0x10) = value;
    return *(uint32_t *)(*(uint8_t **)(self + 8) + at);
}
static const uint8_t layers_cell_original[] = {0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x0f, 0xaf, 0x44, 0x24, 0x0c, 0x03, 0x44, 0x24};
REWRITE("Layers::Cell", 0x89caf0, layers_cell_original, &layers_cell, &g_layer_cells);

// ---- Options::Differs(this, which) (0x5D1270): whether one of eleven settings is off its usual value ----------------------------------------------
// thiscall, ret 4. which is a single bit: 1 and 2 (+0, +4) are usually 7, 4 (+8) 8, 8 to 0x100 (+0xC..+0x20) 2, 0x200 (+0x24) 3. For another the low
// byte is none and the rest what was left of which, as it happens.
static volatile long g_options_differ;
static uint32_t __fastcall options_differs(const uint32_t *self, void *, int32_t which) {
    g_options_differ++;
    int place = -1;
    uint32_t usual = 2;
    switch (which) {
    case 1: place = 0, usual = 7; break;
    case 2: place = 1, usual = 7; break;
    case 4: place = 2, usual = 8; break;
    case 8: place = 3; break;
    case 0x10: place = 4; break;
    case 0x20: place = 5; break;
    case 0x40: place = 6; break;
    case 0x80: place = 7; break;
    case 0x100: place = 8; break;
    case 0x200: place = 9, usual = 3; break;
    }
    if (place >= 0) return self[place] != usual;
    if (which <= 0x20) return (uint32_t)(which - 1) <= 15 ? 0 : (uint32_t)(which - 1) & ~0xffu;
    if (which < 0x100) return (uint32_t)(which - 0x80) & ~0xffu;
    return (uint32_t)which & ~0xffu;
}
static const uint8_t options_differs_original[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xf8, 0x20, 0x7f, 0x6d, 0x74, 0x5d, 0x48, 0x83};
REWRITE("Options::Differs", 0x5d1270, options_differs_original, &options_differs, &g_options_differ);

// ---- Attraction::Sound(this) (0x525FC0): the sound an attraction makes for its kind, its part found once ---------------------------------------------
// thiscall, no arguments. The first time (+0x180 not yet set) its part (+0x17C) is found: through its model (+0x16C's +0xC; its own second function's
// table, +0x14, of +0x18 entries) at the current one (0x12F537C), each entry's +0x10 counted from the model; none if missing. Then eight of its
// part's kinds (+0x60) play a sound (0x525A50: 0, 2, 3, 8, 0xA, 0xC, 0xE or 0x10), given back; another gives back its kind less 3, as it happens.
static volatile long g_attraction_sounds;
static uint32_t __fastcall attraction_sound(uint8_t *self) {
    g_attraction_sounds++;
    if (!self[0x180]) {
        uint32_t part = 0;
        uint8_t *const model = *(uint8_t **)(*(uint8_t **)(self + 0x16c) + 0xc);
        if (model) {
            const uint8_t *const table = own<const uint8_t *>(model, 4);
            const int32_t current = *(volatile int32_t *)0x12f537c;
            if (table && current < *(const int32_t *)(table + 0x18)) {
                const uint8_t *const entry = (*(const uint8_t *const *const *)(table + 0x14))[current];
                if (entry) part = *(const uint32_t *)(entry + 0x10) + (uint32_t)(uintptr_t)model;
            }
        }
        *(uint32_t *)(self + 0x17c) = part, self[0x180] = 1;
    }
    const uint32_t kind = *(const uint32_t *)(*(const uint8_t **)(self + 0x17c) + 0x60) - 3;
    int32_t sound;
    switch (kind) {
    case 0: sound = 8; break;
    case 1: sound = 0xa; break;
    case 10: sound = 0; break;
    case 19: sound = 2; break;
    case 21: sound = 3; break;
    case 24: sound = 0xe; break;
    case 25: sound = 0xc; break;
    case 65: sound = 0x10; break;
    default: return kind;
    }
    return call<uint32_t, int32_t>(0x525a50, self, sound);
}
static const uint8_t attraction_sound_original[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x80, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45};
REWRITE("Attraction::Sound", 0x525fc0, attraction_sound_original, &attraction_sound, &g_attraction_sounds);

// ---- Weather::Ready(this) (0x9EADE0): the weather's look chosen for the scenario's climate, and its fog made once -------------------------------------
// thiscall, no arguments. Nothing while 0x10EDAE0 is set (it is given back). Otherwise after 0x9EA300 the scenario (0x134292C), when it has one and
// no set look (+0x28 is -1), picks the look (+0x58) by its climate (+0x1C, 0..17). With no fog yet (+0x9C), one is made (0x1C bytes: 0x4278B0, then
// its table, -1.0 and the rest none). Gives back, as it happens, what made it, or the scenario.
static volatile long g_weather_ready;
static uint32_t __fastcall weather_ready(uint8_t *self) {
    g_weather_ready++;
    const uint32_t busy = *(volatile uint32_t *)0x10edae0;
    if (busy) return busy;
    call<void>(0x9ea300, self);
    const uint8_t *const scenario = *(const uint8_t *volatile *)0x134292c;
    uint32_t given = (uint32_t)(uintptr_t)scenario;
    if (scenario && *(const int32_t *)(scenario + 0x28) == -1) {
        static const uint8_t looks[18] = {5, 5, 2, 0, 1, 6, 3, 5, 2, 2, 0, 1, 6, 3, 0, 7, 0, 6};
        const uint32_t climate = *(const uint32_t *)(scenario + 0x1c);
        if (climate <= 17) *(uint32_t *)(self + 0x58) = looks[climate];
    }
    if (!*(uint32_t *)(self + 0x9c)) {
        uint32_t *const fog = (uint32_t *)memory(0x1c);
        given = (uint32_t)(uintptr_t)fog;
        if (fog) {
            given = call<uint32_t>(0x4278b0, fog);
            fog[0] = 0xf85ed0, fog[1] = 0xbf800000, fog[2] = fog[3] = 0, fog[5] = fog[6] = 0;
        }
        *(uint32_t **)(self + 0x9c) = fog;
    }
    return given;
}
static const uint8_t weather_ready_original[] = {0x6a, 0xff, 0x68, 0xcb, 0x6f, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Weather::Ready", 0x9eade0, weather_ready_original, &weather_ready, &g_weather_ready);

// ---- ConfirmBox::Answered(this, from, answer) (0xA431B0): a confirming box's answer, passed on to the window it asks for ---------------------------
// thiscall, ret 8. Only for its own box (from is this + 0x28): what it was asking (+0xC0, 1..5) gives what to pass on (+0xC4: 1, 3, 4, 5, 6;
// otherwise none). Yes (1 or 4) passes it on (0xA41870 of the window, this less 0x170); a close (0x400) passes on 1; no (2, 8) passes nothing; either way
// the question is then cleared. Gives back what passing on gave, or (as it happens) this + 0x28 for another box, or what was left of the answer.
static volatile long g_confirm_answers;
static uint32_t __fastcall confirm_box_answered(uint8_t *self, void *, void *from, int32_t answer) {
    g_confirm_answers++;
    if (from != self + 0x28) return (uint32_t)(uintptr_t)(self + 0x28);
    uint32_t *const asked = (uint32_t *)(self + 0xc0), *const pass = (uint32_t *)(self + 0xc4);
    static const uint8_t passes[5] = {1, 3, 4, 5, 6};
    *pass = 0;
    if (*asked - 1 <= 4) *pass = passes[*asked - 1];
    if (answer == 1 || answer == 4) {
        const uint32_t given = call<uint32_t, uint32_t>(0xa41870, self - 0x170, *pass);
        *pass = 0, *asked = 0;
        return given;
    }
    if (answer == 0x400) {
        const uint32_t given = call<uint32_t, uint32_t>(0xa41870, self - 0x170, 1);
        *asked = 0;
        return given;
    }
    if (answer == 2 || answer == 8) *pass = 0;
    *asked = 0;
    return answer == 2 ? 0 : answer < 4 ? (uint32_t)(answer - 2) : (uint32_t)answer;
}
static const uint8_t confirm_box_answered_original[] = {0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x08, 0x8d, 0x46, 0x28, 0x3b, 0xc8, 0x75};
REWRITE("ConfirmBox::Answered", 0xa431b0, confirm_box_answered_original, &confirm_box_answered, &g_confirm_answers);

// ---- ParkView::Follow(this) (0x7F2E20): the camera set to follow what the view is on (one of five kinds of thing, +0x13C) --------------------------
// thiscall, no arguments. The thing chosen (0x797D70, 0x79EB70, 0x7E93D0, 0x755BF0 for none in particular, or 0x741280) has its place asked for (its
// part at +0x40, own function +0xC, into three words cleared first); then the camera (0x40DA80) follows it (0x7B28F0), given back.
static volatile long g_park_views_followed;
static uint32_t __fastcall park_view_follow(uint8_t *self) {
    g_park_views_followed++;
    void *thing = nullptr;
    const uint32_t kind = *(uint32_t *)(self + 0x13c);
    static const uint32_t choosers[5] = {0x797d70, 0x79eb70, 0x7e93d0, 0x755bf0, 0x741280};
    if (kind <= 4) thing = call<void *>(choosers[kind], kind == 4 ? nullptr : (void *)(uintptr_t)0xffffffff);
    if (thing) {
        alignas(16) uint32_t place[4] = {0, 0, 0, 0};
        own<void, uint32_t *>((uint8_t *)thing + 0x40, 0xc, place);
    }
    void *const camera = ((void *(__cdecl *)())0x40da80)();
    return call<uint32_t, void *>(0x7b28f0, camera, thing);
}
static const uint8_t park_view_follow_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x1c, 0x8b, 0x81, 0x3c, 0x01};
REWRITE("ParkView::Follow", 0x7f2e20, park_view_follow_original, &park_view_follow, &g_park_views_followed);
