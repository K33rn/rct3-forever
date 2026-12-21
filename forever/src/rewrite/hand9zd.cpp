// Hand-written batch 9zd: more windows of the game's own, each built from its parts. Written from what each function does (see
// docs/notes/rewritten.md); the equivalence test checks each against the game's own.
#include "window_pages.h"
#include "in_place_call.h"
#include <cstring>
#include <initializer_list>

namespace {
// a reference by name to one of the game's things, found in what the game's pictures read from (0x477680's +0x1C, 0x8FC950)
void refer_in_pictures(uint32_t *at, uint32_t name) {
    uint32_t from[16];
    void *const pictures = ((void *(__cdecl *)())0x477680)();
    const void *const source = call<const void *, uint32_t *>(0x8fc950, pictures, from);
    call<void, const char *, const void *, uint32_t>(0x403f30, at, name_at(name), source, 1);
    call<void>(0xbd99e0, from);
}
}   // namespace

// ---- FireworkSlotTool::Build(this, scope, name, show, value) (0x999AC0): the tool that picks a slot for a firework in the show -----
// thiscall, ret 0x10, gives this: its constructor. Made as a tool (0x5F7C50, shown) with its full name in its scope (its kind's own at
// 0x134139C). Its effect (+0x120: 16 of them, kept at +0x158, from 0 to -1), a part that hears nothing yet (+0x148) and what hears of it
// (+0x150, its colours the game's 0x10EC9E8). Its highlight (+0x198, "FireworkSlotHighlight") and its locus (+0x200, "SlotVectorLocus"),
// both found where the game's pictures are; the show (+0x1B4) and a reference to nothing (+0x1B8). Nothing chosen (+0x1CC -1), two
// distances as far as can be (+0x1DC, +0x1EC), a list of six of them (+0x1F0, 0xE0 bytes) and its state cleared; the value (+0x21C)
// and its mode 2 (+0x220). It listens for its scope's event 0x1341388 and the game's 0x1400128.
static volatile long g_firework_slot_tools;
static Window *__fastcall firework_slot_tool_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t show, uint32_t value) {
    g_firework_slot_tools++;
    const uint32_t own_scope = 0x134139c;
    make_as(0x5f7c50, self, own_scope, scope, name, 0u, 0u, 0u);
    {
        int32_t from[2] = {0, 0}, to[2] = {-1, -1};
        call<void, uint32_t, uint32_t *, int32_t *, int32_t *>(0x488290, &self->at(0x120), 0x10, &self->at(0x158), from, to);
    }
    self->at(0x148) = 0xf270f4, self->at(0x14c) = 0;
    call<void, uint32_t>(0xcd2b30, &self->at(0x150), game(0x10ec9e8));
    self->at(0) = 0xf809c0, self->at(4) = 0xf809a8, self->at(0x120) = 0xf809a0, self->at(0x148) = 0xf8098c, self->at(0x150) = 0xf80984;
    refer_in_pictures(&self->at(0x198), 0xf8096c);
    self->at(0x1b4) = show;
    refer((Reference *)&self->at(0x1b8), ((uint8_t * (__cdecl *)())0x805750)());
    self->at(0x1cc) = 0xffffffff;
    self->at(0x1dc) = 0x7f7fffff, self->at(0x1ec) = 0x7f7fffff;
    uint32_t *const far_list = (uint32_t *)memory(0xe0);
    if (far_list) {
        far_list[0] = 0xf2dd74;
        for (uint32_t k = 0; k < 6; k++) far_list[(0x1c + 0x20 * k) / 4] = 0x7f7fffff;
        far_list[0xd0 / 4] = 6, far_list[0] = 0xf2dda4;
    }
    self->at(0x1f0) = (uint32_t)(uintptr_t)far_list;
    self->at(0x1f4) = 0, self->at(0x1f8) = 0, self->at(0x1fc) = 0;
    refer_in_pictures(&self->at(0x200), 0xf8095c);
    self->at(0x21c) = value, self->at(0x220) = 2, self->at(0x224) = 0;
    EditorScope *const in = scope ? scope : *(EditorScope **)(uintptr_t)own_scope;
    if (!in->registered) listen(in, 0x1341388, 0), listen(in, 0x1400128, 0x150);
    if (!scope) registered_now(own_scope);
    return self;
}
static const uint8_t firework_slot_tool_original[] = {0x6a, 0xff, 0x68, 0xa8, 0xf2, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FireworkSlotTool::Build", 0x999ac0, firework_slot_tool_original, &firework_slot_tool_build, &g_firework_slot_tools);

// ---- ThingRows::Build(this, scope, name, owner, high, gap) (0x5981E0): a scrolled column of rows, one for each of an owner's things -------
// thiscall, ret 0x14, gives this: its constructor. Made as a frame (0x6A43E0) with its full name in its scope (its kind's own at
// 0x12F54B0); the owner (+0x16C), each row's height (+0x170) and the gap between rows (+0x174), and an empty list of the rows (+0x178,
// its head at +0x184, the list's end at +0x188). For each of the owner's things (counted along its chain at +0x208; each from 0x591DD0)
// a row (0x597FB0) given the thing's name (its +0x9C's text, the long one when there is one), put across the frame 800 wide, each a
// height (and after the first a gap) below the one before, and joined to the list's front. Then it scrolls over as much as the rows take.
static volatile long g_thing_rows;
static Window *__fastcall thing_rows_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *owner, float high, float gap) {
    g_thing_rows++;
    const uint32_t own_scope = 0x12f54b0;
    make_as(0x6a43e0, self, own_scope, scope, name, 0u);
    self->at(0) = 0xf3d4d0, self->at(4) = 0xf3d4bc;
    self->at(0x16c) = (uint32_t)(uintptr_t)owner;
    number(self, 0x170) = high, number(self, 0x174) = gap;
    {
        uint32_t *const list = &self->at(0x178);
        list[0] = (uint32_t)(uintptr_t)&list[3], list[1] = 0, list[2] = 0;
        list[3] = 0, list[5] = 0, list[4] = (uint32_t)(uintptr_t)list;
    }
    if (!scope) registered_now(own_scope);
    int32_t count = 0;
    for (const uint32_t *p = *(const uint32_t *const *)(owner + 0x208); *p && p; p = (const uint32_t *)(uintptr_t)*p) count++;
    float down = 0.0f;
    for (int32_t k = 0; k < count; k++) {
        down = kept(k > 0 ? (Exact)down - number(self, 0x174) - number(self, 0x170) : (Exact)down - number(self, 0x170));
        uint8_t *const thing = call<uint8_t *, int32_t>(0x591dd0, owner, k);
        const uint8_t *const names = *(const uint8_t *const *)(thing + 0x9c);
        const uint16_t *const long_one = *(const uint16_t *const *)(names + 0x10);
        const uint16_t *const called = long_one ? long_one : *(const uint16_t *const *)(names + 0xc);
        Text text(called ? wide_text(called) : no_wide_text());
        Window *const row = ((Window * (__stdcall *)(Text *, uint32_t, uint8_t *))0x597fb0)(&text, 0, thing);
        float sides[4] = {0.0f, down, 800.0f, kept((Exact)number(self, 0x170) + down)};
        call<void, uint32_t, Window *, float *>(0x6b1640, row, 6, self, sides);
        uint32_t *const node = (uint32_t *)memory(0xc);
        if (node) node[2] = (uint32_t)(uintptr_t)row;
        join((Link *)node, *(Link **)&self->at(0x188));
    }
    scrolls_over(self, 0.0f, down, kept((Exact)number(self, 0x84) - number(self, 0x7c)), 0.0f);
    return self;
}
static const uint8_t thing_rows_original[] = {0x6a, 0xff, 0x68, 0xc7, 0x1d, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThingRows::Build", 0x5981e0, thing_rows_original, &thing_rows_build, &g_thing_rows);

// ---- OptionsPanel::Build(this, scope, name, which) (0x608130): a panel of the game's options, as wide as the options screen ------------
// thiscall, ret 0xC, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x12F570C); what
// hears of it (+0xD4, its colours the game's 0x10EC9E8) and which (+0xDC). It listens for the game's event 0x1400128. Its frame (+0xE0,
// 0x6A43E0) 270 high and 460 wide, or 500 in German (the game's language, 0x453630); then it is as big as what it holds (0x5FD4B0).
static volatile long g_options_panels;
static Window *__fastcall options_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t which) {
    g_options_panels++;
    const uint32_t own_scope = 0x12f570c;
    name_window(self, own_scope, scope, name);
    call<void, uint32_t>(0xcd2b30, &self->at(0xd4), game(0x10ec9e8));
    self->at(0) = 0xf40b40, self->at(4) = 0xf40b28, self->at(0xd4) = 0xf40b20;
    self->at(0xdc) = which, self->at(0xe0) = 0;
    listen_once(scope, own_scope, 0x1400128, 0xd4);
    {
        void *const p = memory(0x16c);
        *(Window **)&self->at(0xe0) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6a43e0, p, 0, 0, 0) : nullptr;
    }
    {
        Text language;
        const Text *const spoken = call<const Text *>(0x453630, &language);
        bool german;
        {
            const Text named(wide_text(name_at(0xf296e8)));
            german = call<int32_t, const Text *>(0xbce970, (void *)spoken, &named) == 0;
        }
        float sides[4] = {0.0f, 0.0f, german ? 500.0f : 460.0f, 270.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, (Window *)(uintptr_t)self->at(0xe0), 6, self, sides);
    }
    float room[2];
    const float *const size = call<const float *, float *>(0x5fd4b0, self, room);
    {
        const float left = number(self, 0x7c), top = number(self, 0x80);
        float sides[4] = {left, top, (float)((Exact)left + size[0]), (float)((Exact)top + size[1])};
        call<void, float *>(0x6afaf0, self, sides);
    }
    return self;
}
static const uint8_t options_panel_original[] = {0x6a, 0xff, 0x68, 0xb0, 0x96, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("OptionsPanel::Build", 0x608130, options_panel_original, &options_panel_build, &g_options_panels);

// ---- SoundTrackList::Build(this, scope, name, owner, value, top) (0x88A5F0): a scrolled column of sound track editors, one for each track --
// thiscall, ret 0x14, gives this: its constructor. Made as a frame (0x6A43E0) with its full name in its scope (its kind's own at
// 0x1310FA8); the top (+0x170) and an empty list of the editors (+0x174, its head at +0x180, the list's end at +0x184). For each of the
// owner's tracks (+0x70 of them; each 0x10 bytes from +0x74, and from version 1 on 0xC bytes of its own from +0xD4) an editor
// (0x8883A0, 0x13C) given the track, its own bytes, its number, the value and this; each put across the frame below the one before,
// with a gap of 5, and joined to the list's front. Then it scrolls over as much as they take (2000 wide when the game's 0x1310F9C says).
static volatile long g_sound_track_lists;
static Window *__fastcall sound_track_list_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *owner, uint32_t value,
                                                 uint32_t top) {
    g_sound_track_lists++;
    const uint32_t own_scope = 0x1310fa8;
    make_as(0x6a43e0, self, own_scope, scope, name, 0u);
    self->at(0x170) = top;
    self->at(0) = 0xf79b70, self->at(4) = 0xf79b5c;
    {
        uint32_t *const list = &self->at(0x174);
        list[0] = (uint32_t)(uintptr_t)&list[3], list[1] = 0, list[2] = 0;
        list[3] = 0, list[5] = 0, list[4] = (uint32_t)(uintptr_t)list;
    }
    if (!scope) registered_now(own_scope);
    float down = 0.0f;
    for (int32_t k = 0; k < *(const int32_t *)(owner + 0x70); k++) {
        Window *editor = nullptr;
        if (void *const p = memory(0x13c)) {
            const uint32_t own_bytes = (int32_t)(*(const uint32_t *)(owner + 8) & 0xffff0000) >= 0x10000 ? *(const uint32_t *)(owner + 0xd4) + 0xc * k : 0;
            editor = call<Window *, uint32_t, uint32_t, uint32_t, uint32_t, int32_t, uint32_t, Window *>(
                0x8883a0, p, 0, 0, *(const uint32_t *)(owner + 0x74) + 0x10 * k, own_bytes, k, value, self);
        }
        {
            const Exact above = (Exact)down - ((Exact)number(editor, 0x88) - number(editor, 0x80));
            float sides[4] = {0.0f, kept(above), kept((Exact)number(editor, 0x84) - number(editor, 0x7c)),
                              kept((Exact)number(editor, 0x88) - number(editor, 0x80) + above)};
            call<void, uint32_t, Window *, float *>(0x6b1640, editor, 6, self, sides);
        }
        down = kept((Exact)down - ((Exact)number(editor, 0x88) - number(editor, 0x80) + 5.0f));
        uint32_t *const node = (uint32_t *)memory(0xc);
        if (node) node[2] = (uint32_t)(uintptr_t)editor;
        join((Link *)node, *(Link **)&self->at(0x184));
    }
    scrolls_over(self, 0.0f, kept((Exact)down + 5.0f), *(const uint8_t *)0x1310f9c ? 2000.0f : 0.0f, 0.0f);
    return self;
}
static const uint8_t sound_track_list_original[] = {0x6a, 0xff, 0x68, 0x2f, 0x4b, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SoundTrackList::Build", 0x88a5f0, sound_track_list_original, &sound_track_list_build, &g_sound_track_lists);

// ---- MemberLook::Build(this, thing, which, scope, name) (0x789E20): a thing's two coloured marks, as in its group's list ------------------
// thiscall, ret 0x10, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x1306A74); not
// yet shown (+0xD4), a reference to the thing (+0xD8); two texts (+0xEC, +0xF0, look 0x210) and two plain parts (+0xF4, +0xF8). Its
// size from the game's 0x13049E4, then told which (0x7897E0). When the thing is a group member (its kind 0x130654C), the first part
// takes the look of its two colours (0x660E20) and the second the game's look 0x1302FAC, both put on it; both kept from the keys.
static volatile long g_member_looks;
static Window *__fastcall member_look_build(Window *self, void *, void *thing, uint32_t which, EditorScope *scope, Text *name) {
    g_member_looks++;
    const uint32_t own_scope = 0x1306a74;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf6dd40, self->at(4) = 0xf6dd28;
    *((uint8_t *)self + 0xd4) = 0;
    refer_to_object((Reference *)&self->at(0xd8), thing);
    part(0xec) = new_text(0x210);
    part(0xf0) = new_text(0x210);
    part(0xf4) = made(0xd4, 0x6af7e0);
    part(0xf8) = made(0xd4, 0x6af7e0);
    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x13049e4, 0);
    call<void, uint32_t>(0x7897e0, self, which);
    void *const object = *(void **)(uintptr_t)(((Reference *)&self->at(0xd8))->handle + 0xc);
    if (const uint8_t *const member = part_of_kind(object, 0x130654c)) {
        const uint32_t look = ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x660e20)(member[0x120], member[0x121]);
        call<void, uint32_t, uint32_t>(0x6b01e0, part(0xf4), look, 0);
        part.add(0xf4);
        call<void, uint32_t, uint32_t>(0x6b01e0, part(0xf8), game(0x1302fac), 0);
        part.add(0xf8);
    }
    part(0xf4)->at(0x94) |= 0x18;
    part(0xf8)->at(0x94) |= 0x18;
    if (!scope) registered_now(own_scope);
    return self;
}
static const uint8_t member_look_original[] = {0x6a, 0xff, 0x68, 0x4e, 0x2a, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MemberLook::Build", 0x789e20, member_look_original, &member_look_build, &g_member_looks);

// ---- ShowMusicPanel::Build(this, scope, name) (0x99A900): the firework show's music: the game's tunes in a list ----------------------
// thiscall, ret 8, gives this: its constructor. Made as a panel (0x65A2D0) with its full name in its scope (its kind's own at 0x13413A4);
// what hears of it (+0xEC, nothing yet: +0xF0) and a ride's music list (+0xF4, 0x53BF80, told of it there). The list put on the panel's
// frame (+0xE4) at 8, 8, 247 wide and 8 below what it shows; filled with the names of the game's tunes (0x5435A0: 0x53C790 of them, each
// 0x53DD80) and nothing chosen. Its border 8, and it is 20 wider and 200 taller than it was.
static volatile long g_show_music_panels;
static Window *__fastcall show_music_panel_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_show_music_panels++;
    const uint32_t own_scope = 0x13413a4;
    const Parts part = {self};
    make_as(0x65a2d0, self, own_scope, scope, name);
    self->at(0xec) = 0xf33924;
    self->at(0) = 0xf80b18, self->at(4) = 0xf80b04, self->at(0xd4) = 0xf80af0, self->at(0xec) = 0xf80ae8, self->at(0xf0) = 0;
    {
        void *const p = memory(0x5a8);
        part(0xf4) = p ? call<Window *, uint32_t, uint32_t, uint32_t *>(0x53bf80, p, 0, 0, &self->at(0xec)) : nullptr;
    }
    if (!scope) registered_now(own_scope);
    {
        float room[2];
        const float *const shows = own<const float *, float *>(part(0xf4), 0xf4, room);
        float sides[4] = {8.0f, 8.0f, 247.0f, kept((Exact)shows[1] + 8.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0xf4), 6, (Window *)(uintptr_t)self->at(0xe4), sides);
    }
    void *const music = ((void *(__cdecl *)())0x5435a0)();
    const int32_t tunes = call<int32_t>(0x53c790, music);
    Entries(part(0xf4)).count(tunes);
    for (int32_t k = 0; k < tunes; k++) {
        Text called;
        call<void, Text *, int32_t>(0x53dd80, ((void *(__cdecl *)())0x5435a0)(), &called, k);
        Entries(part(0xf4)).set(k, called);
    }
    Entries(part(0xf4)).select(0);
    call<void, float>(0x659d10, self, 8.0f);
    float sides[4] = {20.0f, 200.0f, kept((Exact)number(self, 0x84) - number(self, 0x7c) + 20.0f), kept((Exact)number(self, 0x88) - number(self, 0x80) + 200.0f)};
    call<void, float *>(0x6afaf0, self, sides);
    return self;
}
static const uint8_t show_music_panel_original[] = {0x6a, 0xff, 0x68, 0x37, 0xf4, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ShowMusicPanel::Build", 0x99a900, show_music_panel_original, &show_music_panel_build, &g_show_music_panels);

// ---- ThingNameRow::Build(this, scope, name, thing, list) (0x97FA40): a row of a list: a thing's name, a coloured mark and a picture -----
// thiscall, ret 0x10, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x1341290); what
// hears of it (+0xD4, nothing yet), this (+0xEC), the list (+0xF4) and the thing (+0xF8). Its parts: a text (+0xFC, look 0x210), a plain
// part kept from the keys (+0x100) and a picture (+0x104, the game's 0x1304D48, hidden), put on it; its size from the game's 0x13049E4.
// When the thing's object (+0x48) is of the kind 0x12F0020 and has a look (its own function 3), the mark takes it. The text says the
// thing's name (its own function 2: 0x200 its look) and so does the tooltip. It goes into the thing's list of hearers (+0x58, before
// that one) and the list is told of it (0x97E050).
static volatile long g_thing_name_rows;
static Window *__fastcall thing_name_row_build(Window *self, void *, EditorScope *scope, Text *name, void *thing, void *list) {
    g_thing_name_rows++;
    const uint32_t own_scope = 0x1341290;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    {
        uint32_t *const hears = &self->at(0xd4);
        hears[0] = 0xf3cf10, hears[3] = (uint32_t)(uintptr_t)hears, hears[1] = 0, hears[2] = 0;
    }
    self->at(0) = 0xf7f158, self->at(4) = 0xf7f140, self->at(0xd4) = 0xf7f138;
    self->at(0xec) = (uint32_t)(uintptr_t)self, self->at(0xf0) = 0;
    self->at(0xf4) = (uint32_t)(uintptr_t)list, self->at(0xf8) = (uint32_t)(uintptr_t)thing;
    part(0xfc) = new_text(0x210);
    part(0x100) = made(0xd4, 0x6af7e0);
    {
        void *const p = memory(0xd4);
        part(0x104) = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x69a280, p, 0, 0, 0x1304d48, 0) : nullptr;
    }
    *((uint8_t *)self + 0x108) = 0, *((uint8_t *)self + 0x109) = 0;
    if (!scope) registered_now(own_scope);
    self->at(0xe4) = 0, self->at(0xe8) = 0;
    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x13049e4, 0);
    part(0x100)->at(0x94) |= 0x18;
    part.add(0xfc), part.add(0x100), part.add(0x104);
    call<void>(0x6b0990, part(0x104));
    if (uint8_t *const kind = part_of_kind(*(void **)((uint8_t *)thing + 0x48), 0x12f0020))
        if (own<uint32_t, uint32_t>(kind, 0xc, 0)) call<void, uint32_t, uint32_t>(0x6b01e0, part(0x100), own<uint32_t, uint32_t>(kind, 0xc, 0), 0);
    {
        Text called;
        change_text(part(0xfc), 0x114, *own<const Text *, Text *>(thing, 8, &called));
    }
    call<void, uint32_t, uint32_t>(0x6a9e50, part(0xfc), 0x200, 0);
    {
        Text called;
        call<void, const Text *>(0x6ae070, self, own<const Text *, Text *>(thing, 8, &called));
    }
    {
        Link *const node = (Link *)&self->at(0xd8), *const next = *(Link **)((uint8_t *)thing + 0x58);
        node->before = next->before, next->before->next = node, node->next = next, next->before = node;
    }
    call<void, Window *>(0x97e050, list, self);
    return self;
}
static const uint8_t thing_name_row_original[] = {0x6a, 0xff, 0x68, 0x23, 0xd0, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThingNameRow::Build", 0x97fa40, thing_name_row_original, &thing_name_row_build, &g_thing_name_rows);

// ---- FinancesWindow::Build(this, scope, name) (0x6B9270): the park's finances: a title, the figures, a chart and the tabs over them --------
// thiscall, ret 8, gives this: its constructor. Made as a dialog (0x63A3A0, its place the game's 0x12F89B4) with its full name in its scope
// (its kind's own at 0x1305DC0). Its title ("FinancialManagement_Title", +0x154), its figures (+0x158, 0x6BBAE0), a chart (+0x15C,
// 0x6149D0: kind 0x6F, 630 by 368) and the tabs between them (+0x160, 0x6B8D60), each given the title. The game's finances window
// before it is let go (its own function 0, with 1) and this is it (0x1305DB0). The figures and the chart put on it as big as they are
// and hidden, the figures shown the tabs' choice, the tabs put on it (4) and the title across them, 610 by 20, its look 0x10EF368.
static volatile long g_finances_windows;
static Window *__fastcall finances_window_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_finances_windows++;
    const uint32_t own_scope = 0x1305dc0;
    const Parts part = {self};
    make_as(0x63a3a0, self, own_scope, scope, name, 0x12f89b4u);
    self->at(0) = 0xf617e8, self->at(4) = 0xf617d0, self->at(0xd4) = 0xf617cc, self->at(0xe8) = 0xf617b8, self->at(0xf0) = 0xf6178c;
    part(0x154) = new_title(0xf61950);
    {
        void *const p = memory(0x35c);
        part(0x158) = p ? call<Window *, uint32_t, uint32_t, Window *>(0x6bbae0, p, 0, 0, part(0x154)) : nullptr;
    }
    {
        void *const p = memory(0x11c);
        part(0x15c) = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t, Window *, float, float>(0x6149d0, p, 0, 0, 0x6f, 0, part(0x154), 630.0f, 368.0f)
                        : nullptr;
    }
    {
        void *const p = memory(0xdc);
        part(0x160) = p ? call<Window *, uint32_t, uint32_t, Window *, Window *, Window *>(0x6b8d60, p, 0, 0, part(0x158), part(0x15c), part(0x154)) : nullptr;
    }
    if (!scope) registered_now(own_scope);
    if (void *const before = (void *)(uintptr_t)game(0x1305db0)) own<void, uint32_t>(before, 0, 1);
    *(Window **)(uintptr_t)0x1305db0 = self;
    auto whole = [self](Window *w, uint32_t how, Window *on) {
        float sides[4] = {0.0f, 0.0f, kept((Exact)number(w, 0x84) - number(w, 0x7c)), kept((Exact)number(w, 0x88) - number(w, 0x80))};
        call<void, uint32_t, Window *, float *>(0x6b1640, w, how, on, sides);
    };
    whole(part(0x158), 6, self);
    call<void>(0x6b0990, part(0x158));
    whole(part(0x15c), 6, self);
    call<void>(0x6b0990, part(0x15c));
    own<void, uint32_t>((uint8_t *)part(0x158) + 4, 4, part(0x160)->at(0xd4));
    whole(part(0x160), 4, self);
    {
        float sides[4] = {0.0f, 0.0f, 610.0f, 20.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x154), 6, part(0x160), sides);
    }
    part(0x154)->at(0xe0) = game(0x10ef368);
    return self;
}
static const uint8_t finances_window_original[] = {0x6a, 0xff, 0x68, 0xa9, 0xf4, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FinancesWindow::Build", 0x6b9270, finances_window_original, &finances_window_build, &g_finances_windows);

// ---- ShowPartRow::Build(this, scope, name, part, value) (0x99DA30): a row of the firework show dialog: a mark and a glyph for its kind -----
// thiscall, ret 0x10, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x13413BC); a part
// that hears nothing yet (+0xD4) and the value (+0xDC). A key of its own (+0xE0, made at line 0x237 of the show dialog's file: 0x200001D
// and 0x200006B). Two plain parts (+0x184 at 4,4 to 12,12; +0x188 at 16,2 to 28,14), both kept from the keys; the part (+0x18C) and it as
// the kind 0x13413E8 (+0x190), nothing chosen (+0x194 -1), shown (+0x198) and nothing (+0x19C). The second part shows the glyph of the
// part's kind (+0xF0: a firework, a laser or a water jet). Then it is brought up to date (0x99C070).
static volatile long g_show_part_rows;
static Window *__fastcall show_part_row_build(Window *self, void *, EditorScope *scope, Text *name, void *shown, uint32_t value) {
    g_show_part_rows++;
    const uint32_t own_scope = 0x13413bc;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0xd4) = 0xf270f4, self->at(0xd8) = 0, self->at(0xdc) = value;
    self->at(0) = 0xf80c70, self->at(4) = 0xf80c58, self->at(0xd4) = 0xf80c44;
    {
        uint32_t first[5], second[5];
        const void *const a = call<const void *, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, first, 0x200006b, 0, 0, 0);
        const void *const b = call<const void *, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, second, 0x200001d, 0, 0, 0);
        (void)a, (void)b;
        call<void, const char *, uint32_t, uint32_t, Window *, const void *, const void *>(0x6b2ff0, &self->at(0xe0), name_at(0xf814a8), 0x237, 0, self,
                                                                                         second, first);
    }
    part(0x184) = made(0xd4, 0x6af7e0);
    part(0x188) = made(0xd4, 0x6af7e0);
    self->at(0x18c) = (uint32_t)(uintptr_t)shown, self->at(0x194) = 0xffffffff;
    *((uint8_t *)self + 0x198) = 1, self->at(0x19c) = 0;
    if (!scope) registered_now(own_scope);
    self->at(0x190) = (uint32_t)(uintptr_t)part_of_kind(shown, 0x13413e8);
    {
        float sides[4] = {4.0f, 4.0f, 12.0f, 12.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x184), 6, self, sides);
    }
    part(0x184)->at(0x94) |= 0x18;
    {
        float sides[4] = {16.0f, 2.0f, 28.0f, 14.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x188), 6, self, sides);
    }
    part(0x188)->at(0x94) |= 0x18;
    const uint32_t kind = *(const uint32_t *)((const uint8_t *)shown + 0xf0);
    if (kind < 3) {
        const NamedPicture glyph(kind == 0 ? 0xf8146c : kind == 1 ? 0xf81480 : 0xf81494);
        call<void, uint32_t, uint32_t>(0x6b01e0, part(0x188), glyph.found[2], 0);
    }
    call<void>(0x99c070, self);
    return self;
}
static const uint8_t show_part_row_original[] = {0x6a, 0xff, 0x68, 0xcc, 0xf7, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ShowPartRow::Build", 0x99da30, show_part_row_original, &show_part_row_build, &g_show_part_rows);

// ---- AboutDialog::Build(this, scope, name) (0x6236E0): the "about the game" dialog: a title, the program's information, the credits and tabs --
// thiscall, ret 8, gives this: its constructor. Made as a dialog (0x63A3A0, its picture "File_AboutRCT") with its full name in its scope
// (its kind's own at 0x12F57DC). Its title ("ProgramInfoDialog_ProgramInfoTabHelp", +0x154), the program's information (+0x158,
// 0x623090), the credits (+0x15C, 0x621BD0, "ProgramInfoDialog_GeneralCredits") and the tabs between them (+0x160, 0x622BF0), each given
// the title. The information and the credits put on it and hidden, the information shown the tabs' choice, the tabs put on it (4) and
// the title across them, 280 by 20, its look 0x10EEA80. Then it is 190 wider and 200 taller, its corner at 190, 200.
static volatile long g_about_dialogs;
static Window *__fastcall about_dialog_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_about_dialogs++;
    const uint32_t own_scope = 0x12f57dc;
    const Parts part = {self};
    with_full_name(own_scope, scope, name, [self](const EditorScope *in, const Text *full) {
        const NamedPicture picture(0xf40794);
        call<void, const EditorScope *, const Text *, const uint32_t *>(0x63a3a0, self, in, full, picture.found);
    });
    self->at(0) = 0xf440e8, self->at(4) = 0xf440d0, self->at(0xd4) = 0xf440cc, self->at(0xe8) = 0xf440b8, self->at(0xf0) = 0xf4408c;
    part(0x154) = new_title(0xf442fc);
    {
        void *const p = memory(0x100);
        part(0x158) = p ? call<Window *, uint32_t, uint32_t, Window *>(0x623090, p, 0, 0, part(0x154)) : nullptr;
    }
    {
        void *const p = memory(0x18c);
        if (p) {
            Text credits(wide_text(name_at(0xf443ec)));
            part(0x15c) = call<Window *, uint32_t, uint32_t, Window *, Text *>(0x621bd0, p, 0, 0, part(0x154), &credits);
        } else
            part(0x15c) = nullptr;
    }
    {
        void *const p = memory(0xdc);
        part(0x160) = p ? call<Window *, uint32_t, uint32_t, Window *, Window *, Window *>(0x622bf0, p, 0, 0, part(0x158), part(0x15c), part(0x154)) : nullptr;
    }
    if (!scope) registered_now(own_scope);
    part.add(0x158);
    call<void>(0x6b0990, part(0x158));
    part.add(0x15c);
    call<void>(0x6b0990, part(0x15c));
    own<void, uint32_t>((uint8_t *)part(0x158) + 4, 4, part(0x160)->at(0xd4));
    part.add(0x160, 4);
    {
        float sides[4] = {0.0f, 0.0f, 280.0f, 20.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x154), 6, part(0x160), sides);
    }
    part(0x154)->at(0xe0) = game(0x10eea80);
    float sides[4] = {190.0f, 200.0f, kept((Exact)number(self, 0x84) - number(self, 0x7c) + 190.0f), kept((Exact)number(self, 0x88) - number(self, 0x80) + 200.0f)};
    call<void, float *>(0x6afaf0, self, sides);
    return self;
}
static const uint8_t about_dialog_original[] = {0x6a, 0xff, 0x68, 0xe5, 0xcd, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AboutDialog::Build", 0x6236e0, about_dialog_original, &about_dialog_build, &g_about_dialogs);

// ---- TutorialCard::Build(this, scope, name, tutorial) (0xA5A0E0): a tutorial's card: a button to start it and its description ------------
// thiscall, ret 0xC, gives this: its constructor. Made as a card (0xA46870, 1) with its full name in its scope (its kind's own at
// 0x1342978); nothing yet (+0x170, +0x180, +0x184), an empty text (+0x174) and the tutorial (+0x188); kept from the keys. Its button
// ("StartTutorialButton", +0x178: action 0x3B3733F1, the game's look 0x10F20B0) and its description ("TutorialDescription", +0x17C, look
// 0x218, with an empty reference), each named in this card. The button laid out in the card's fifth place (0xA47190, for the game's
// 0x1301008); the description put 100 to the right of and 100 above where the fifth place is (0xA457A0), 200 by 300, and kept from the
// keys. Then the card is filled in (0xA59430, 0xA58E80).
static volatile long g_tutorial_cards;
static Window *__fastcall tutorial_card_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t tutorial) {
    g_tutorial_cards++;
    const uint32_t own_scope = 0x1342978;
    const Parts part = {self};
    make_as(0xa46870, self, own_scope, scope, name, 1u);
    self->at(0) = 0xf8f098, self->at(4) = 0xf8f080, self->at(0xd4) = 0xf8f054, self->at(0xf4) = 0xf8f04c;
    self->at(0x170) = 0;
    self->at(0x174) = (uint32_t)(uintptr_t)no_wide_text();
    self->at(0x180) = 0, self->at(0x184) = 0, self->at(0x188) = tutorial;
    if (!scope) registered_now(own_scope);
    self->at(0x94) |= 0x18;
    part(0x178) = new_named_in(self, own_scope, 0x13c, 0xf8f1d4, 0x67be80, 0x3b3733f1u, game(0x10f20b0));
    {
        Window *description = nullptr;
        if (void *const p = memory(0x130)) {
            const Text text(wide_text(name_at(0xf8f1c0)));
            uint32_t nothing[16];
            call<void>(0xbd1550, nothing);
            nothing[0] = 0xf26530;
            {
                Text full;
                const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
                description = call<Window *, uint32_t, const Text *, uint32_t *, uint32_t>(0x6ab4e0, p, 0, named, nothing, 0x218);
            }
            call<void>(0xbd1880, nothing);
        }
        part(0x17c) = description;
    }
    call<void, uint32_t, int32_t, Window *, uint32_t, Window *, uint32_t>(0xa47190, self, 5, -1, part(0x178), 0x1301008, self, 0);
    float at[2];
    call<void, float *, int32_t, uint32_t, uint32_t>(0xa457a0, self, at, -1, 5, 0);
    {
        float sides[4] = {kept((Exact)at[0] + 100.0f), kept((Exact)at[1] - 100.0f), kept((Exact)at[0] + 300.0f), kept((Exact)at[1] + 200.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x17c), 6, self, sides);
    }
    part(0x17c)->at(0x94) |= 0x18;
    call<void>(0xa59430, self);
    call<void>(0xa58e80, self);
    return self;
}
static const uint8_t tutorial_card_original[] = {0x6a, 0xff, 0x68, 0xd9, 0x25, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TutorialCard::Build", 0xa5a0e0, tutorial_card_original, &tutorial_card_build, &g_tutorial_cards);

// ---- ParticlePictureGrid::Build(this, scope, name) (0x9C2F50): the particle designer's pictures, a button for each, ten to a row -----------
// thiscall, ret 8, gives this: its constructor. Made as a panel (0x67DAC0) with its full name in its scope (its kind's own at 0x1341498);
// three lists as long as there are particle pictures (0x477680's +0xA4; the pictures at +0xA0): the buttons (+0xE0), the marks over them
// (+0xE8) and the pictures on them (+0xF0), each with its count after it. Each button (action 0x5584B80 and its number) 40 by 40, ten to a
// row; its picture (the game's 0x13049E4, black) as big as it; its mark a plain window in its own scope (0x1341494), kept from the keys,
// told its picture, nothing chosen, put where the button says (+0x12C).
static volatile long g_particle_picture_grids;
static Window *__fastcall particle_picture_grid_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_particle_picture_grids++;
    const uint32_t own_scope = 0x1341498;
    make_as(0x67dac0, self, own_scope, scope, name, 0u);
    self->at(0) = 0xf845f8, self->at(4) = 0xf845e4;
    for (uint32_t at = 0xdc; at <= 0xf4; at += 4) self->at(at) = 0;
    if (!scope) registered_now(own_scope);
    struct Pictures {
        uint8_t pad[0xa0];
        const uint32_t *each;            // +0xA0
        int32_t count;                   // +0xA4
    };
    const auto pictures = (const Pictures *(__cdecl *)())0x477680;
    float across = 0.0f, down = 0.0f;
    int32_t in_row = 0;
    const int32_t count = pictures()->count;
    for (uint32_t at : {0xe0u, 0xe8u, 0xf0u}) {
        if (self->at(at)) ((void(__cdecl *)(uint32_t))0xbce010)(self->at(at)), self->at(at) = 0;
        if (count) self->at(at) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(count * 4);
        self->at(at + 4) = (uint32_t)count;
    }
    for (int32_t k = 0; k < count; k++) {
        const uint32_t picture = pictures()->each[k];
        Window *button = nullptr;
        if (void *const p = memory(0x13c)) button = call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x67be80, p, 0, 0, 0x5584b80 + k, 1);
        const float right = kept((Exact)across + 40.0f), bottom = kept((Exact)down + 40.0f);
        {
            float sides[4] = {across, down, right, bottom};
            call<void, uint32_t, Window *, float *>(0x6b1640, button, 6, self, sides);
        }
        Window *shown = nullptr;
        if (void *const p = memory(0xd4)) shown = call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x69a280, p, 0, 0, 0x13049e4, 0);
        set_colour(shown, 0xff000000);
        {
            float sides[4] = {0.0f, 0.0f, kept((Exact)number(button, 0x84) - number(button, 0x7c)), kept((Exact)number(button, 0x88) - number(button, 0x80))};
            call<void, uint32_t, Window *, float *>(0x6b1640, shown, 6, button, sides);
        }
        Window *const mark = new_plain_window(0xdc, 0x1341494);
        if (mark) {
            mark->at(0) = 0xf844f0, mark->at(4) = 0xf844dc, mark->at(0xd4) = 0, mark->at(0xd8) = 0xffffffff;
            registered_now(0x1341494);
            mark->at(0x94) |= 0x18;
        }
        mark->at(0xd4) = picture;
        call<void, uint32_t, Window *, uint32_t *>(0x6b1640, mark, 6, button, &button->at(0x12c));
        ((Window **)(uintptr_t)self->at(0xe0))[k] = button;
        ((Window **)(uintptr_t)self->at(0xe8))[k] = mark;
        ((Window **)(uintptr_t)self->at(0xf0))[k] = shown;
        if (++in_row == 10) down = bottom, across = 0.0f, in_row = 0;
        else across = right;
    }
    return self;
}
static const uint8_t particle_picture_grid_original[] = {0x6a, 0xff, 0x68, 0x70, 0x3b, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ParticlePictureGrid::Build", 0x9c2f50, particle_picture_grid_original, &particle_picture_grid_build, &g_particle_picture_grids);
