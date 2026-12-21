// Hand-written rewrites, batch 9zh: more windows and the small functions beside them. Each from reading what the game's own does: what it makes,
// in what order, where it puts it.
#include "rewrite.h"
#include "window_pages.h"
#include "in_place_call.h"
#include <cstring>
#include <initializer_list>

// ---- EmployeeDetails::Build(this, scope, name, owner, employee) (0x791670): a staff member's hiring date, wage, laziness and happiness ---------
// thiscall, ret 0x10, gives this: its constructor. Made as a page (0x63B780, given the owner) with its full name in its scope (its kind's own
// at 0x1306AF0), and a listener (+0xD8, 0xCD2B30 of the game's 0x10EC9E8) told of event 0x1400128 once per scope. Its parts: the content
// (+0xE0, 0x665AF0, 10 apart), the employee (+0xE4), a curved background (+0xE8, 0x69A280 in the scope at 0x1306A88 with the picture
// "BackgroundCurved"), a plain window (+0xEC, named in the scope at 0x12F8144), and in pairs the titles "Employee_DateHired",
// "Employee_Wage", "StaffWindow_LazinessColumnHelp" and "Guest_Happiness" with the date (+0xF4, 0x6AAE60 told the employee), the wage
// (+0xFC, 0x7E36E0), the laziness (+0x104, 0x7E2E60) and a happiness bar (+0x10C). The background where the game keeps it (0x1306A8C) and as
// big as the game says (0x10EF9B0), the plain window 16 tall and as wide as that, the content at the game's 0x10EF9A8, 320 by 81. In the
// content, the date's title and value 16 above its foot (titles at 10, values at 180); for an employee without the kind 0x1306C7C (not an
// entertainer) the wage 32 above, laziness 48 and happiness 64. The content told where the happiness row stands (+0x170); the game's
// 0x10EF98C set to 2; then this sized to fit (0x6AFAF0), 30 wider than the content.
static float global_number(uint32_t at) { return *(const float *)(uintptr_t)at; }
static volatile long g_employee_details;
static Window *__fastcall employee_details_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t owner, uint8_t *employee) {
    g_employee_details++;
    const uint32_t own_scope = 0x1306af0;
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, owner);
    call<void, uint32_t>(0xcd2b30, (uint8_t *)self + 0xd8, game(0x10ec9e8));
    self->at(0) = 0xf6e350, self->at(4) = 0xf6e33c, self->at(0xd8) = 0xf6e334;
    part(0xe0) = made(0x1a4, 0x665af0, 0x41200000u);
    self->at(0xe4) = (uint32_t)(uintptr_t)employee;
    if (void *const p = memory(0xdc)) {
        const NamedPicture background(0xf3a784);
        Window *w;
        {
            Text scope_name;
            const uint32_t in = game(0x1306a88);
            w = call<Window *, uint32_t, const Text *, const uint32_t *, uint32_t>(
                0x69a280, p, in, call<const Text *, uint32_t>(0x41c740, &scope_name, in), background.found, 0);
        }
        w->at(0) = 0xf4b6f0, w->at(4) = 0xf4b6d8, w->at(0xd4) = game(0x10ef990), w->at(0xd8) = 0;
        part(0xe8) = w;
    } else {
        self->at(0xe8) = 0;
    }
    if (void *const p = memory(0xd4)) {
        Window *w;
        {
            Text scope_name;
            const uint32_t in = game(0x12f8144);
            w = call<Window *, uint32_t, const Text *>(0x6af7e0, p, in, call<const Text *, uint32_t>(0x41c740, &scope_name, in));
        }
        w->at(0) = 0xf35a00, w->at(4) = 0xf359ec;
        part(0xec) = w;
    } else {
        self->at(0xec) = 0;
    }
    part(0xf0) = new_title(0xf6f44c);
    if (void *const p = memory(0x118)) {
        Window *const w = call<Window *, uint32_t, uint32_t, uint32_t>(0x6aae60, p, 0, 0, 0x210);
        w->at(0) = 0xf6f340, w->at(4) = 0xf6f32c, w->at(0x114) = (uint32_t)(uintptr_t)employee;
        part(0xf4) = w;
    } else {
        self->at(0xf4) = 0;
    }
    part(0xf8) = new_title(0xf6f43c);
    part(0xfc) = made(0x100, 0x7e36e0, employee, 0u);
    part(0x100) = new_title(0xf55740);
    part(0x104) = made(0x160, 0x7e2e60, 1u, employee);
    part(0x108) = new_title(0xf584d8);
    part(0x10c) = made(0xd4, 0x69a280, 0x12f8784u, 0u);
    listen_once(scope, own_scope, 0x1400128, 0xd8);

    const auto put = [](Window *w, uint32_t how, Window *on, float left, float top, float right, float bottom) {
        float sides[4] = {left, top, right, bottom};
        call<void, uint32_t, Window *, float *>(0x6b1640, w, how, on, sides);
    };
    const auto size_of = [](Window *w, float *room) { return own<const float *, float *>(w, 0x20, room); };
    const float at_x = global_number(0x1306a8c), at_y = global_number(0x1306a90);
    put(part(0xe8), 7, self, at_x, at_y, kept((Exact)at_x + global_number(0x10ef9b0)), kept((Exact)at_y + global_number(0x10ef9b4)));
    put(part(0xec), 6, self, 0.0f, 0.0f, 16.0f, global_number(0x10ef9b4));
    {
        const float x = global_number(0x10ef9a8), y = global_number(0x10ef9ac);
        put(part(0xe0), 6, self, x, y, kept((Exact)x + 320.0f), kept((Exact)y + 81.0f));
    }
    Window *const content = part(0xe0);
    const auto row = [&](Window *w, float left, float up) {
        float room[2];
        const float *const size = size_of(w, room);
        put(w, 6, content, left, up, kept((Exact)size[0] + left), kept((Exact)size[1] + up));
    };
    row(part(0xf0), 10.0f, -16.0f);
    row(part(0xf4), 180.0f, -16.0f);
    if (!part_of_kind(employee, 0x1306c7c)) {
        row(part(0xf8), 10.0f, -32.0f);
        put(part(0xfc), 6, content, 180.0f, -32.0f, 280.0f, -16.0f);
        row(part(0x100), 10.0f, -48.0f);
        row(part(0x104), 180.0f, -48.0f);
        row(part(0x108), 10.0f, -64.0f);
        put(part(0x10c), 6, content, 180.0f, -64.0f, 196.0f, -48.0f);
    }
    content->at(0x170) = part(0x108)->at(0x80);
    *(uint32_t *)0x10ef98c = 2;
    {
        const float left = number(self, 0x7c), top = number(self, 0x80);
        float sides[4] = {left, top, kept((Exact)left + number(content, 0x84) + 30.0f), kept((Exact)number(self, 0x88) - top + top)};
        call<void, float *>(0x6afaf0, self, sides);
    }
    return self;
}
static const uint8_t employee_details_original[] = {0x6a, 0xff, 0x68, 0xb4, 0x3d, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("EmployeeDetails::Build", 0x791670, employee_details_original, &employee_details_build, &g_employee_details);

// ---- BuildingFileDialog::Build(this, scope, name, saving, a, b) (0xA08010): the load and save dialog for a building ----------------------------
// thiscall, ret 0x14, gives this: its constructor. The load and save dialog (0x688E50) with its full name in its scope (its kind's own at
// 0x1342260): saving or not, the buildings' folder (0xA06EA0 of the building store at the game's 0x1341DCC, made by 0xA048F0 when there is
// none), the kind "*.dat", the picture "File_SaveGame" or "File_LoadGame" as it saves or not, and the file "MyBuilding.dat" (given by
// value, made first). Then what it keeps (+0x2E8, 0x800250), the two given (+0x300 and +0x2F8) and whether it saves (+0x2FC).
static volatile long g_building_file_dialogs;
static Window *__fastcall building_file_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t saving, uint32_t a, uint32_t b) {
    g_building_file_dialogs++;
    const uint32_t picture_name = (uint8_t)saving ? 0xf342d4 : 0xf3bd9c;
    {
        const Text kind(wide_text((const char *)0xf5113c));
        with_full_name(0x1342260, scope, name, [&](const EditorScope *in, const Text *full) {
            TextBlock *const file = wide_text((const char *)0xf8741c);
            const NamedPicture picture(picture_name);
            if (!game(0x1341dcc))
                if (void *const p = memory(0x28)) call<void>(0xa048f0, p);
            Text folder;
            const Text *const shown = call<const Text *, Text *>(0xa06ea0, (void *)(uintptr_t)game(0x1341dcc), &folder);
            call<Window *, const EditorScope *, const Text *, uint32_t, const Text *, const Text *, const uint32_t *, TextBlock *>(
                0x688e50, self, in, full, saving, shown, &kind, picture.found, file);
        });
    }
    call<void>(0x800250, (uint8_t *)self + 0x2e8);
    self->at(0x2e8) = 0xf87414, self->at(0x2f8) = b, self->at(0x300) = a;
    self->at(0) = 0xf872f8, self->at(4) = 0xf872e0, self->at(0xd4) = 0xf872dc, self->at(0xe8) = 0xf872c8, self->at(0xf0) = 0xf8729c;
    self->at(0x154) = 0xf87298, self->at(0x158) = 0xf87290;
    *((uint8_t *)self + 0x2fc) = (uint8_t)saving;
    return self;
}
static const uint8_t building_file_dialog_original[] = {0x6a, 0xff, 0x68, 0x75, 0x90, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("BuildingFileDialog::Build", 0xa08010, building_file_dialog_original, &building_file_dialog_build, &g_building_file_dialogs);

// ---- PopupButton::Build(this, scope, name, look) (0x690580): a button that opens a little window of its own -------------------------------------
// thiscall, ret 0xC, gives this: its constructor. First its window (+0x188): a plain window named in its own scope (the game's 0x12F8498,
// known from then on), told of this (+0xD4) and given the game's 0x12FBA48. Then this made as an opener (0x6A2620) with its full name in
// its scope (its kind's own at 0x12F849C), opening that window (its +4), its style from the look: bit 3 clear gives 1, bit 2 gives 8,
// always 0x8000, bit 1 clear gives 0x2000. Nothing chosen (+0x164 none, +0x168 -1), one row (+0x16C), its sizes (16 and 16, 2 and 2, 64,
// 128) and nothing more (+0x190, +0x194); hidden at first (+0x94 bit 0x8000000) unless bit 0 of the look is set.
static volatile long g_popup_buttons;
static Window *__fastcall popup_button_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t look) {
    g_popup_buttons++;
    Window *popup = nullptr;
    if (void *const p = memory(0xd8)) {
        const uint32_t in = game(0x12f8498);
        {
            Text scope_name;
            call<Window *, uint32_t, const Text *>(0x6af7e0, p, in, call<const Text *, uint32_t>(0x41c740, &scope_name, in));
        }
        popup = (Window *)p;
        popup->at(0) = 0xf52e88, popup->at(4) = 0xf52e70, popup->at(0xd4) = (uint32_t)(uintptr_t)self;
        *((uint8_t *)(uintptr_t)game(0x12f8498) + 4) = 1;
        call<void, uint32_t, uint32_t>(0x6b0230, popup, 0x12fba48, 0);
    }
    self->at(0x188) = (uint32_t)(uintptr_t)popup;
    void *const opens = popup ? (uint8_t *)popup + 4 : nullptr;
    const uint32_t style = (~(look >> 3) & 1) | (((look & 4) | 0x4000) << 1) | (~(look << 12) & 0x2000);
    with_full_name(0x12f849c, scope, name, [&](const EditorScope *in, const Text *full) {
        call<Window *, const EditorScope *, const Text *, void *, uint32_t>(0x6a2620, self, in, full, opens, style);
    });
    self->at(0) = 0xf52cf8, self->at(4) = 0xf52ce4, self->at(0xd4) = 0xf52cd0, self->at(0xdc) = 0xf52ccc;
    self->at(0x164) = 0, self->at(0x168) = 0xffffffff, self->at(0x16c) = 1;
    self->at(0x170) = self->at(0x174) = 0x41800000, self->at(0x178) = self->at(0x17c) = 0x40000000;
    self->at(0x180) = 0x42800000, self->at(0x184) = 0x43000000, self->at(0x190) = self->at(0x194) = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(0x12f849c) + 4) = 1;
    if (!(look & 1)) self->at(0x94) |= 0x8000000;
    return self;
}
static const uint8_t popup_button_original[] = {0x6a, 0xff, 0x68, 0x10, 0xb9, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PopupButton::Build", 0x690580, popup_button_original, &popup_button_build, &g_popup_buttons);

// ---- ClosablePicture::Build(this, scope, name, owner, a, b, dark) (0x63CCB0): a picture window with a close button ------------------------------
// thiscall, ret 0x18, gives this: its constructor. Made as a picture window (0x69A280, given a and b) with its full name in its scope (its
// kind's own at 0x12F7EA4); the owner kept (+0xD4). Its "CloseButton" (+0xD8, 0x67C370, named in this) calls the game's 0x63C950 with the
// owner when pressed, wears the game's 0x12F9420 picture when dark or 0x1303524 when not, and sits on this (how 7). Neither of bits 3 and 4
// of its +0x94 kept.
static volatile long g_closable_pictures;
static Window *__fastcall closable_picture_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t owner, uint32_t a, uint32_t b, uint32_t dark) {
    g_closable_pictures++;
    const uint32_t own_scope = 0x12f7ea4;
    make_as(0x69a280, self, own_scope, scope, name, a, b);
    self->at(0) = 0xf493b0, self->at(4) = 0xf49398, self->at(0xd4) = owner, self->at(0xd8) = 0;
    Window *const close = new_named_in(self, own_scope, 0x144, 0xf27a54, 0x67c370, 1u);
    self->at(0xd8) = (uint32_t)(uintptr_t)close;
    close->at(0x13c) = 0x63c950, close->at(0x140) = owner;
    call<void, uint32_t, uint32_t>(0x67b800, close, game((uint8_t)dark ? 0x12f9420 : 0x1303524), 1);
    call<void, uint32_t, Window *>(0x6b1330, close, 7, self);
    self->at(0x94) &= ~0x18u;
    return self;
}
static const uint8_t closable_picture_original[] = {0x6a, 0xff, 0x68, 0x4c, 0x14, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ClosablePicture::Build", 0x63ccb0, closable_picture_original, &closable_picture_build, &g_closable_pictures);

// ---- ReferringList::Build(this, scope, name) (0xB522E0): a list window that refers to nothing yet -------------------------------------------------
// thiscall, ret 8, gives this: its constructor. Made as a list window (0x5F7C50, given nothing more) with its full name in its scope (its
// kind's own at 0x13CEA4C, known from then on when none is given). Nothing in +0x120 to +0x130, a reference to nothing (+0x134, joined to
// what 0x805750 gives), three flags and +0x14C cleared, none chosen (+0x150 -1), and the game's sixteen words at 0x10F2FA0 copied (+0x160).
static volatile long g_referring_lists;
static Window *__fastcall referring_list_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_referring_lists++;
    const uint32_t own_scope = 0x13cea4c;
    make_as(0x5f7c50, self, own_scope, scope, name, 0u, 0u, 0u);
    self->at(0) = 0xf9a810, self->at(4) = 0xf9a7fc;
    self->at(0x120) = self->at(0x124) = self->at(0x128) = self->at(0x130) = 0;
    in_place::reference_null(&self->at(0x134));
    uint8_t *const bytes = (uint8_t *)self;
    bytes[0x148] = bytes[0x149] = bytes[0x14a] = 0;
    self->at(0x14c) = 0, self->at(0x150) = 0xffffffff;
    for (uint32_t k = 0; k < 16; k++) self->at(0x160 + 4 * k) = game(0x10f2fa0 + 4 * k);
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    return self;
}
static const uint8_t referring_list_original[] = {0x6a, 0xff, 0x68, 0x84, 0x5f, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ReferringList::Build", 0xb522e0, referring_list_original, &referring_list_build, &g_referring_lists);

// ---- SoundOptions::Build(this, scope, name, owner) (0x608B40): the sound page of the options -----------------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x12F5724, known
// from then on when none is given), and a listener (+0xD4, 0xCD2B30 of the game's 0x10EC9E8). The owner kept (+0xEC), its parts and
// settings (+0xF0 to +0x140, +0x148, +0x14C, +0x154) cleared, +0x150 a half; whether sound is on (+0x144: the game's 0x10ED834 not
// below nought), the music's and the effects' volumes (+0xE0, +0xE4: channels 2 and 0 at the game's 0x10EDD40, through 0x47BE20) and the
// game's 0x10ECA08 (+0xE8); then the page built (0x5FE8A0).
static volatile long g_sound_options;
static Window *__fastcall sound_options_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t owner) {
    g_sound_options++;
    const uint32_t own_scope = 0x12f5724;
    name_window(self, own_scope, scope, name);
    call<void, uint32_t>(0xcd2b30, (uint8_t *)self + 0xd4, game(0x10ec9e8));
    self->at(0) = 0xf40c58, self->at(4) = 0xf40c44, self->at(0xd4) = 0xf40c3c, self->at(0xdc) = 0xf40c34;
    self->at(0xec) = owner;
    for (uint32_t at = 0xf0; at <= 0x140; at += 4) self->at(at) = 0;
    self->at(0x148) = self->at(0x14c) = 0, self->at(0x150) = 0x3f000000, self->at(0x154) = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    self->at(0x144) = (int32_t)game(0x10ed834) >= 0;
    const auto volume = (float(__fastcall *)(uint32_t))0x47be20;
    number(self, 0xe0) = volume(2);
    number(self, 0xe4) = volume(0);
    self->at(0xe8) = game(0x10eca08);
    call<void>(0x5fe8a0, self);
    return self;
}
static const uint8_t sound_options_original[] = {0x6a, 0xff, 0x68, 0x92, 0x97, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SoundOptions::Build", 0x608b40, sound_options_original, &sound_options_build, &g_sound_options);

// ---- KeyedList::Build(this, scope, name, owner) (0x994E60): a list window with an effect and a key of its own -----------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a list window (0x5F7C50, given nothing more) with its full name in its scope (its
// kind's own at 0x1341374), heard of the event 0x1341364 once per scope (at this). An effect (+0x11C on, 0x488290: 16, its place +0x148,
// nought and nought, none and none); the owner kept (+0x18C), nothing chosen (+0x188, +0x190, +0x194, +0x1A0, +0x1A4; +0x198 and
// +0x19C -1), its key (+0x1A8, 0xBD2740) and flags cleared; then the key set to 0x200002C (0xBD1940, given by 0xBD34E0).
static volatile long g_keyed_lists;
static Window *__fastcall keyed_list_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t owner) {
    g_keyed_lists++;
    const uint32_t own_scope = 0x1341374;
    make_as(0x5f7c50, self, own_scope, scope, name, 0u, 0u, 0u);
    {
        const uint32_t none[2] = {0xffffffff, 0xffffffff}, nought[2] = {0, 0};
        self->at(0x11c) = 0xf31ac4;
        call<void, uint32_t, uint32_t *, const uint32_t *, const uint32_t *>(0x488290, &self->at(0x120), 0x10, &self->at(0x148), nought, none);
    }
    self->at(0) = 0xf80270, self->at(4) = 0xf80258, self->at(0x11c) = 0xf80250, self->at(0x120) = 0xf80248;
    self->at(0x188) = 0, self->at(0x18c) = owner, self->at(0x190) = self->at(0x194) = 0;
    self->at(0x198) = self->at(0x19c) = 0xffffffff, self->at(0x1a0) = 0;
    uint8_t *const bytes = (uint8_t *)self;
    bytes[0x1a4] = 0;
    call<void>(0xbd2740, bytes + 0x1a8);
    bytes[0x1ec] = bytes[0x1ed] = 0;
    self->at(0x1f0) = self->at(0x1f4) = self->at(0x1f8) = self->at(0x1fc) = 0;
    listen_once(scope, own_scope, 0x1341364, 0);
    uint32_t key[5];   // (four keys and how many)
    call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, key, 0x200002c, 0, 0, 0);
    call<void, uint32_t *>(0xbd34e0, bytes + 0x1a8, key);
    return self;
}
static const uint8_t keyed_list_original[] = {0x6a, 0xff, 0x68, 0x06, 0xeb, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("KeyedList::Build", 0x994e60, keyed_list_original, &keyed_list_build, &g_keyed_lists);

// ---- PlusButton::Build(this, scope, name, what) (0x544250): a button with a plus sign on it ------------------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a button (0x67BE80, action 0x11, look 0xA0) with its full name in its scope (its
// kind's own at 0x12F5238); what it is for kept (+0x13C), +0x140 cleared, shown pressable (0x67A7A0). Its picture "SquarePlusSign" in the
// ride texts' table (0x12F4C04): when it is not there (0xBD1420) the game says so ("missing icon", with the picture's name copied, 0x468450).
// Then it wears that picture (0x67B4B0) and is set up (0x543EA0).
static volatile long g_plus_buttons;
static Window *__fastcall plus_button_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t what) {
    g_plus_buttons++;
    make_as(0x67be80, self, 0x12f5238, scope, name, 0x11u, 0xa0u);
    self->at(0x13c) = what;
    self->at(0) = 0xf390d0, self->at(4) = 0xf390bc, self->at(0xd4) = 0xf390a8, self->at(0xdc) = 0xf390a4, self->at(0x140) = 0;
    call<void, uint32_t>(0x67a7a0, self, 1);
    const NamedText picture(0xf39094, 0x41cb90, 0x12f4c04);
    if (!call<uint8_t, uint32_t>(0xbd1420, (void *)picture.room, 0)) {
        const Text title(wide_text((const char *)0xf39084));
        Text called;
        call<void, const void *>(0xbcfef0, &called, &picture.room[6]);
        ((void(__fastcall *)(Text *, const Text *))0x468450)(&called, &title);
    }
    call<void, const void *, uint32_t>(0x67b4b0, self, picture.room, 0);
    call<void>(0x543ea0, self);
    return self;
}
static const uint8_t plus_button_original[] = {0x6a, 0xff, 0x68, 0x37, 0xcd, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PlusButton::Build", 0x544250, plus_button_original, &plus_button_build, &g_plus_buttons);

// ---- ParticleDesignerBar::Build(this, scope, name) (0x9C1AF0): the particle designer's bar -------------------------------------------------------
// thiscall, ret 8, gives this: its constructor. Made as a titled window (0x9B2340) with its full name in its scope (its kind's own at
// 0x1341488), heard of the event 0x1341478 once per scope (at this). Nothing kept (+0xF4 to +0x100, +0x104), a reference to no particle
// kind yet (+0x110: to nothing, not looked for); its picture "GUI2_ParticleDesigner_Bar" (0x6B0230), its colours (+0x108 light grey, +0x10C
// darker) and the first given (0x6AD0B0); +0xF0 cleared.
static volatile long g_particle_designer_bars;
static Window *__fastcall particle_designer_bar_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_particle_designer_bars++;
    const uint32_t own_scope = 0x1341488;
    make_as(0x9b2340, self, own_scope, scope, name);
    self->at(0) = 0xf84168, self->at(4) = 0xf84154, self->at(0xd4) = 0xf84148;
    self->at(0xf4) = self->at(0xf8) = self->at(0xfc) = self->at(0x100) = 0;
    *((uint8_t *)self + 0x104) = 0;
    uint32_t *const kind = &self->at(0x110);
    in_place::reference_to(kind, nullptr);
    kind[0] = 0xf83f00, kind[5] = 0, *(uint8_t *)&kind[6] = 1;
    listen_once(scope, own_scope, 0x1341478, 0);
    {
        const NamedPicture bar(0xf84278);
        call<void, const uint32_t *, uint32_t>(0x6b0230, self, bar.found, 0);
    }
    self->at(0x108) = 0xffcccccc, self->at(0x10c) = 0xff666666;
    call<void, uint32_t>(0x6ad0b0, self, self->at(0x108));
    self->at(0xf0) = 0;
    return self;
}
static const uint8_t particle_designer_bar_original[] = {0x6a, 0xff, 0x68, 0x80, 0x39, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ParticleDesignerBar::Build", 0x9c1af0, particle_designer_bar_original, &particle_designer_bar_build, &g_particle_designer_bars);

// ---- TipWindow::Build(this, scope, name, text) (0x681CC0): a little window saying one text -------------------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x12F83FC, known
// from then on when none is given); bits 3 and 4 of its +0x94 set and the game's 0x13019FC picture behind it (0x6B0230). Its label (+0xD4,
// look 0x210) 8 in from each side, saying the text given (held at its +0x114), 4 between lines (+0x108), wrapping when the game says so
// (0x4533C0), on this; then this sized to fit what the label needs (0x681C00, 0x6AFAF0).
static volatile long g_tip_windows;
static Window *__fastcall tip_window_build(Window *self, void *, EditorScope *scope, Text *name, TextBlock *const *text) {
    g_tip_windows++;
    const uint32_t own_scope = 0x12f83fc;
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf512b8, self->at(4) = 0xf512a4;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    self->at(0x94) |= 0x18;
    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x13019fc, 0);
    Window *const label = made(0x118, 0x6ab2a0, 0x210u);
    self->at(0xd4) = (uint32_t)(uintptr_t)label;
    call<void, uint32_t, uint32_t>(0x6a9e50, label, 8, 8);
    {
        TextBlock *&held = *(TextBlock **)&label->at(0x114);
        TextBlock *const given = *text;
        if (given != held) {
            let_go(held);
            held = given;
            given->holders++;
        }
    }
    label->at(0x108) = 0x40800000;
    call<void, uint32_t, uint32_t>(0x6a9e50, label, 1, ((uint8_t(__cdecl *)())0x4533c0)() ? 1 : 0);
    call<void, uint32_t, Window *>(0x6b1330, label, 6, self);
    float room[2];
    const float *const size = call<const float *, float *>(0x681c00, self, room);
    const float left = number(self, 0x7c), top = number(self, 0x80);
    float sides[4] = {left, top, kept((Exact)left + size[0]), kept((Exact)top + size[1])};
    call<void, float *>(0x6afaf0, self, sides);
    return self;
}
static const uint8_t tip_window_original[] = {0x6a, 0xff, 0x68, 0xff, 0x9d, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TipWindow::Build", 0x681cc0, tip_window_original, &tip_window_build, &g_tip_windows);

// ---- ParticleDesignerTools::Build(this, scope, name) (0x9C34B0): the particle designer's five tool buttons -----------------------------------------
// thiscall, ret 8, gives this: its constructor. Made as a titled window (0x67DAC0, given nothing more) with its full name in its scope (its
// kind's own at 0x134148C, known from then on when none is given); +0xDC cleared. Its five buttons (a list of its own at +0xE0, five long at
// +0xE4): each a button (0x67BE80, actions 0x5584B80 on, look 0x80) 18 square, one beside the other from the left, wearing the game's
// picture for it (0x10EEE90 on) and pressable.
static volatile long g_particle_designer_tools;
static Window *__fastcall particle_designer_tools_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_particle_designer_tools++;
    const uint32_t own_scope = 0x134148c;
    make_as(0x67dac0, self, own_scope, scope, name, 0u);
    self->at(0) = 0xf84700, self->at(4) = 0xf846ec, self->at(0xdc) = self->at(0xe0) = self->at(0xe4) = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    if (self->at(0xe0)) ((void(__cdecl *)(void *))0xbce010)((void *)(uintptr_t)self->at(0xe0)), self->at(0xe0) = 0;
    self->at(0xe0) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(0x14);
    self->at(0xe4) = 5;
    float x = 0.0f;
    for (uint32_t k = 0; k < 5; k++) {
        Window *const button = made(0x13c, 0x67be80, 0x5584b80u + k, 0x80u);
        const float left = x;
        x = kept((Exact)x + 18.0f);
        float sides[4] = {left, 0.0f, x, 18.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, button, 6, self, sides);
        call<void, uint32_t, uint32_t>(0x67b4b0, button, game(0x10eee90 + 4 * k), 0);
        call<void, uint32_t>(0x67a7a0, button, 1);
        ((Window **)(uintptr_t)self->at(0xe0))[k] = button;
    }
    return self;
}
static const uint8_t particle_designer_tools_original[] = {0x6a, 0xff, 0x68, 0xdd, 0x3b, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ParticleDesignerTools::Build", 0x9c34b0, particle_designer_tools_original, &particle_designer_tools_build, &g_particle_designer_tools);

// ---- ThingNameLabel::Build(this, scope, name, thing) (0x6D4920): a window saying what a thing is called ------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x1305F38, known
// from then on when none is given); its label (+0xD4, look 0x210) and the thing (+0xD8). The label holds what the thing says it is called
// (its call 0x34), and sits at the top left as big as it needs.
static volatile long g_thing_name_labels;
static Window *__fastcall thing_name_label_build(Window *self, void *, EditorScope *scope, Text *name, void *thing) {
    g_thing_name_labels++;
    const uint32_t own_scope = 0x1305f38;
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf63b00, self->at(4) = 0xf63ae8;
    Window *const label = made(0x118, 0x6ab2a0, 0x210u);
    self->at(0xd4) = (uint32_t)(uintptr_t)label, self->at(0xd8) = (uint32_t)(uintptr_t)thing;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    {
        Text called;
        TextBlock *const given = *own<TextBlock *const *, Text *>(thing, 0x34, &called);
        TextBlock *&held = *(TextBlock **)&label->at(0x114);
        if (given != held) {
            let_go(held);
            held = given;
            given->holders++;
        }
    }
    float room[2];
    const float *const size = own<const float *, float *>(label, 0x20, room);
    float sides[4] = {0.0f, 0.0f, size[0], size[1]};
    call<void, uint32_t, Window *, float *>(0x6b1640, label, 6, self, sides);
    return self;
}
static const uint8_t thing_name_label_original[] = {0x6a, 0xff, 0x68, 0x07, 0x2f, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThingNameLabel::Build", 0x6d4920, thing_name_label_original, &thing_name_label_build, &g_thing_name_labels);

// ---- EditorsMenu::Build(this, scope, name) (0x62E0B0): the menu of the scenario editor and the people designer ----------------------------------
// thiscall, ret 8, gives this: its constructor. Made as a menu (0x679FB0, 0x2A0) with its full name in its scope (its kind's own at
// 0x12F7E10, known from then on when none is given) and an empty list of its entries (+0x12C). Two entries (0x62E550, each with the game's
// picture at 0x10EEAA0 on and 0x27), each 195 wide and as tall as it says, saying the game's words ("Scenario editor", "People designer"),
// on this (how 7), and put in the list.
static volatile long g_editors_menus;
static Window *__fastcall editors_menu_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_editors_menus++;
    const uint32_t own_scope = 0x12f7e10;
    make_as(0x679fb0, self, own_scope, scope, name, 0x2a0u);
    self->at(0) = 0xf46a58, self->at(4) = 0xf46a40, self->at(0xd4) = 0xf46a14;
    uint32_t *const list = &self->at(0x12c);
    list[2] = 0, list[5] = 0, list[1] = 0;
    list[0] = (uint32_t)(uintptr_t)&list[3], list[4] = (uint32_t)(uintptr_t)list, list[3] = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    for (uint32_t k = 0; k < 2; k++) {
        void *const p = memory(0x148);
        Window *const entry = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x62e550, p, game(0x10eeaa0 + 8 * k), 0, 0, 0x27) : nullptr;
        float room[2];
        const float *const size = own<const float *, float *>(entry, 0x20, room);
        const float left = number(entry, 0x7c), top = number(entry, 0x80);
        float sides[4] = {left, top, kept((Exact)left + 195.0f), kept((Exact)top + size[1])};
        call<void, float *>(0x6afaf0, entry, sides);
        call<void, const char *>(0x67bb20, entry, (const char *)(uintptr_t)game(0x10eea9c + 8 * k));
        call<void, uint32_t, Window *>(0x6b1330, entry, 7, self);
        uint32_t *const node = (uint32_t *)memory(0xc);
        if (node) node[2] = (uint32_t)(uintptr_t)entry;
        join((Link *)node, *(Link **)&self->at(0x13c));
    }
    return self;
}
static const uint8_t editors_menu_original[] = {0x6a, 0xff, 0x68, 0x3f, 0xef, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("EditorsMenu::Build", 0x62e0b0, editors_menu_original, &editors_menu_build, &g_editors_menus);
