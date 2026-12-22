// Hand-written rewrites, batch 9zl: more windows and more of what the game does by rote. Each from reading what the game's own does.
#include "rewrite.h"
#include "window_pages.h"
#include <cstring>
#include <initializer_list>

// ---- KeyedWindow::Build(this, scope, name, first, second, keyed) (0x5F7C50): a named window that may answer two keys -------------------------
// thiscall, ret 0x14, gives this: its constructor. Named in its scope (its kind's own at 0x12F56E0, known from then on when none is given), its
// keys (+0xD4) an empty list (0xBD2740); the bytes +0x118 and +0x119 cleared, +0x11A and +0x11B the two given; flagged 0x100000 (+0x94). When
// it is keyed, keys 0x200001D and 0x200006B are added (0xBD1940 makes each, 0xBD34E0 adds it) and, if its byte +0x114 is set, +0x118 and +0x119
// set too.
static volatile long g_keyed_windows;
static Window *__fastcall keyed_window_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t first, uint32_t second, uint32_t keyed) {
    g_keyed_windows++;
    const uint32_t own_scope = 0x12f56e0;
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf40448, self->at(4) = 0xf40430;
    uint8_t *const bytes = (uint8_t *)self;
    call<void>(0xbd2740, bytes + 0xd4);
    bytes[0x118] = 0, bytes[0x119] = 0, bytes[0x11a] = (uint8_t)first, bytes[0x11b] = (uint8_t)second;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    self->at(0x94) |= 0x100000;
    if (!(uint8_t)keyed) return self;
    uint32_t key[7];
    for (uint32_t id : {0x200001du, 0x200006bu}) call<void, const void *>(0xbd34e0, bytes + 0xd4, call<const void *, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, key, id, 0, 0, 0));
    if (bytes[0x114]) bytes[0x118] = 1, bytes[0x119] = 1;
    return self;
}
static const uint8_t keyed_window_original[] = {0x6a, 0xff, 0x68, 0x22, 0x77, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("KeyedWindow::Build", 0x5f7c50, keyed_window_original, &keyed_window_build, &g_keyed_windows);

// ---- OwnedStrip::Build(this, scope, name, owner) (0x63B780): a strip its owner keeps one of, placed on the owner's +0xF4 -----------------------
// thiscall, ret 0xC, gives this: its constructor. Named in its scope (its kind's own at 0x12F7E8C, known from then on when none is given) and
// given its owner (+0xD4); the owner's strip before it (+0xDC) deleted (its slot 0, with 1) and this kept instead. Placed (0x6B1640, how 6) on
// the owner's +0xF4 from 12 to 112 down, across from 0 to 314 or, when the owner's byte +0xD4 is set, from 10 to 324; the owner's +0xE4 and +0xE8
// hidden (0x6B0990) and +0xEC, +0xF0 and +0xF4 shown (0x6AFC20).
static volatile long g_owned_strips;
static Window *__fastcall owned_strip_build(Window *self, void *, EditorScope *scope, Text *name, Window *owner) {
    g_owned_strips++;
    name_window(self, 0x12f7e8c, scope, name);
    self->at(0) = 0xf49008, self->at(4) = 0xf48ff0;
    self->at(0xd4) = (uint32_t)(uintptr_t)owner;
    if (void *const before = (void *)(uintptr_t)owner->at(0xdc)) own<void, uint32_t>(before, 0, 1);
    const bool inset = ((uint8_t *)owner)[0xd4];
    owner->at(0xdc) = (uint32_t)(uintptr_t)self;
    const float left = inset ? 10.0f : 0.0f;
    const float sides[4] = {left, 12.0f, left + 314.0f, 112.0f};
    call<void, uint32_t, uint32_t, const float *>(0x6b1640, self, 6, owner->at(0xf4), sides);
    for (uint32_t at : {0xe4u, 0xe8u}) call<void>(0x6b0990, (void *)(uintptr_t)owner->at(at));
    for (uint32_t at : {0xecu, 0xf0u, 0xf4u}) call<void>(0x6afc20, (void *)(uintptr_t)owner->at(at));
    return self;
}
static const uint8_t owned_strip_original[] = {0x6a, 0xff, 0x68, 0x04, 0x10, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("OwnedStrip::Build", 0x63b780, owned_strip_original, &owned_strip_build, &g_owned_strips);

// ---- LookedButton::Build(this, scope, name) (0x6ABD90): a button of kind 7 (0x22) with the game's look ---------------------------------------
// thiscall, ret 8, gives this: its constructor. Made as a button (0x67BE80: 7, 0x22) with its full name in its scope (its kind's own at 0x1305CE0,
// known from then on when none is given); what it is bound to (+0x13C) and its mask (+0x140) none. Its state set (0x67A580: whether the bound word
// has a bit of the mask, which with nothing bound is no), its one picture the game's 0x12FA370 (0x67B800), its face (+0xF0) flagged 6 (0x6A9E50)
// and given 5 at +0x108, and its look the game's 0x1304878 (0x67B4B0).
static volatile long g_looked_buttons;
static Window *__fastcall looked_button_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_looked_buttons++;
    const uint32_t own_scope = 0x1305ce0;
    make_as(0x67be80, self, own_scope, scope, name, 7u, 0x22u);
    self->at(0) = 0xf60418, self->at(4) = 0xf60400, self->at(0xd4) = 0xf603ec, self->at(0xdc) = 0xf603e8;
    self->at(0x13c) = 0, self->at(0x140) = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    const uint32_t *const bound = (const uint32_t *)(uintptr_t)self->at(0x13c);
    const uint32_t mask = self->at(0x140);
    call<void, uint32_t>(0x67a580, self, bound ? (mask & ~0xffu) | ((mask & *bound) != 0) : 0);
    call<void, uint32_t, uint32_t>(0x67b800, self, game(0x12fa370), 0);
    call<void, uint32_t, uint32_t>(0x6a9e50, (void *)(uintptr_t)self->at(0xf0), 6, 0);
    *(uint32_t *)(uintptr_t)(self->at(0xf0) + 0x108) = 0x40a00000;
    call<void, uint32_t, uint32_t>(0x67b4b0, self, 0x1304878, 0);
    return self;
}
static const uint8_t looked_button_original[] = {0x6a, 0xff, 0x68, 0x54, 0xe0, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("LookedButton::Build", 0x6abd90, looked_button_original, &looked_button_build, &g_looked_buttons);

// ---- StyledButton::Build(this, scope, name, given, flags) (0x6A2620): a button of kind 10 whose style comes from its flags ----------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a button (0x67BE80: 10 and a style made of the flags: always 0x22, bit 12 as 1, bit
// 13 as 0x80, bits 9 to 11 and 15 to 16 moved down by 7) with its full name in its scope (its kind's own at 0x1305C4C,
// known from then on when none is given). Nothing bound (+0x13C), the flags kept (+0x140), the bytes +0x144 and +0x160 cleared and +0x150 and
// +0x15C pointing at itself; then given what it was given (0x6A22A0).
static volatile long g_styled_buttons;
static Window *__fastcall styled_button_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t given, uint32_t flags) {
    g_styled_buttons++;
    const uint32_t own_scope = 0x1305c4c;
    const uint32_t style = ((((flags >> 1) & 0xc700) | (flags & 0x2000)) >> 6) | (((flags & 0x1000) | 0x22000) >> 12);
    make_as(0x67be80, self, own_scope, scope, name, 10u, style);
    self->at(0) = 0xf5ebb8, self->at(4) = 0xf5eba4, self->at(0xd4) = 0xf5eb90, self->at(0xdc) = 0xf5eb8c;
    self->at(0x13c) = 0, self->at(0x140) = flags;
    uint8_t *const bytes = (uint8_t *)self;
    bytes[0x144] = 0, self->at(0x150) = (uint32_t)(uintptr_t)self, self->at(0x15c) = (uint32_t)(uintptr_t)self, bytes[0x160] = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    call<void, uint32_t>(0x6a22a0, self, given);
    return self;
}
static const uint8_t styled_button_original[] = {0x6a, 0xff, 0x68, 0xe4, 0xce, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StyledButton::Build", 0x6a2620, styled_button_original, &styled_button_build, &g_styled_buttons);

// ---- PlainFileDialog::Build(this, scope, name, saving, folder, kind, how) (0x6A9260): the load and save dialog as it is, for "MyGame.dat" -----
// thiscall, ret 0x18, gives this: its constructor. The load and save dialog (0x688E50) with its full name in its scope (its kind's own at
// 0x1305CB8), given straight on what it was given and the file "MyGame.dat" (made after the full name, given by value); then its own calls.
static volatile long g_plain_file_dialogs;
static Window *__fastcall plain_file_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t saving, uint32_t folder, uint32_t kind,
                                                  uint32_t how) {
    g_plain_file_dialogs++;
    with_full_name(0x1305cb8, scope, name, [&](const EditorScope *in, const Text *full) {
        TextBlock *const file = wide_text((const char *)0xf464b4);
        call<Window *, const EditorScope *, const Text *, uint32_t, uint32_t, uint32_t, uint32_t, TextBlock *>(0x688e50, self, in, full, saving, folder, kind,
                                                                                                                how, file);
    });
    self->at(0) = 0xf5fcf8, self->at(4) = 0xf5fce0, self->at(0xd4) = 0xf5fcdc, self->at(0xe8) = 0xf5fcc8, self->at(0xf0) = 0xf5fc9c;
    self->at(0x154) = 0xf5fc98, self->at(0x158) = 0xf5fc90;
    return self;
}
static const uint8_t plain_file_dialog_original[] = {0x6a, 0xff, 0x68, 0x8f, 0xdb, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PlainFileDialog::Build", 0x6a9260, plain_file_dialog_original, &plain_file_dialog_build, &g_plain_file_dialogs);

// ---- PanelHolder::Construct(this, first, a, b, c) (0x4E4410): a holder of one nameless panel, put in the game's panel keeper ---------------------
// thiscall, ret 0x10, gives this. The panel keeper (0x12F8084) made when there is none yet (0x659770 on 0x54 bytes, with 0: it keeps itself); this
// made as its base on the keeper's +0x2C (0x63D060), of its kind (0xF34EA8). Its panel (+8; 0x1C0 bytes, or none) made (0x813FC0) in its kind's
// scope (0x12F4F90) under a name made there (0x41C740), of its own kind, holding this (+0x1B0). The keeper made again if gone, the panel put on
// its +0x2C (0x63A8E0), and given: `first` (0x83F800, with 0), the three others (0x83DBC0), 0 and 0 (0x839170) and 0.3 (0x839190).
static volatile long g_panel_holders;
static void make_panel_keeper() {
    if (game(0x12f8084)) return;
    if (void *const p = memory(0x54)) call<void, uint32_t>(0x659770, p, 0);
}
static uint8_t *__fastcall panel_holder_construct(uint8_t *self, void *, uint32_t first, uint32_t a, uint32_t b, uint32_t c) {
    g_panel_holders++;
    auto keeper_part = [] { return (void *)(uintptr_t)*(uint32_t *)(uintptr_t)(game(0x12f8084) + 0x2c); };
    make_panel_keeper();
    call<void, void *>(0x63d060, self, keeper_part());
    *(uint32_t *)self = 0xf34ea8;
    Window *panel = (Window *)memory(0x1c0);
    if (panel) {
        with_full_name(0x12f4f90, nullptr, nullptr, [&](const EditorScope *in, const Text *full) {
            call<void, const EditorScope *, const Text *>(0x813fc0, panel, in, full);
        });
        panel->at(0) = 0xf34ed0, panel->at(4) = 0xf34eb8, panel->at(0xdc) = 0xf34eb0, panel->at(0x1b0) = (uint32_t)(uintptr_t)self;
    }
    *(Window **)(self + 8) = panel;
    make_panel_keeper();
    call<void, Window *>(0x63a8e0, keeper_part(), *(Window **)(self + 8));
    void *const held = *(void **)(self + 8);
    call<void, uint32_t, uint32_t>(0x83f800, held, first, 0);
    call<void, uint32_t, uint32_t, uint32_t>(0x83dbc0, held, a, b, c);
    call<void, uint32_t, uint32_t>(0x839170, held, 0, 0);
    call<void, uint32_t>(0x839190, held, 0x3e99999a);
    return self;
}
static const uint8_t panel_holder_original[] = {0x6a, 0xff, 0x68, 0xfa, 0x64, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PanelHolder::Construct", 0x4e4410, panel_holder_original, &panel_holder_construct, &g_panel_holders);

// ---- EightRowsPanel::Lay(this) (0x9B4420): a panel's header, its eight rows in one frame, and two parts at its right ---------------------------
// thiscall, no arguments. With p its part +0x158 and q its part +0x154 (h, w for heights and widths, as the FPU leaves them): the frame +0x150
// from p's height down to its own height (its own height less p's, and p's again), across all of it. The eight rows +0x15C to +0x178 all in one
// place: 2 in, from p's height and 2 down to the frame's height less 4 below that, across to the frame's width less 2 (each rounded first as the
// game did). Then p at the right, as tall as it is, and q to p's left, as tall as it is.
static volatile long g_eight_rows_panels;
static void __fastcall eight_rows_panel_lay(Window *self) {
    g_eight_rows_panels++;
    const Layout in = {self};
    Window *const p = in.part(0x158), *const q = in.part(0x154), *const frame = in.part(0x150);
    const Exact high = Layout::height(p);
    Layout::sides(frame, 0, high, in.width(), (in.height() - high) + high);
    const float top = kept(Layout::height(p) + 2);
    const float right = kept((Layout::width(frame) - 4) + 2);
    const float bottom = kept((Layout::height(frame) - 4) + top);
    for (uint32_t at = 0x15c; at <= 0x178; at += 4) Layout::sides(in.part(at), 2, top, right, bottom);
    const Exact left = in.width() - Layout::width(p);
    Layout::sides(p, left, 0, Layout::width(p) + left, Layout::height(p));
    const Exact q_left = p->left - Layout::width(q);
    Layout::sides(q, q_left, 0, Layout::width(q) + q_left, Layout::height(q));
}
static const uint8_t eight_rows_panel_original[] = {0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x58, 0x01, 0x00, 0x00, 0xd9};
REWRITE("EightRowsPanel::Lay", 0x9b4420, eight_rows_panel_original, &eight_rows_panel_lay, &g_eight_rows_panels);

// ---- ThreeColumnsPanel::Lay(this) (0x9B56A0): eleven parts in three rows of columns either side of the middle -------------------------------------
// thiscall, no arguments. Each part keeps its size and is put at one of three lefts and one of three tops, all from the panel's width and the
// height of its part +0xD8 (d), each rounded as the game kept it: the lefts 0, 5 short of the middle less d's width (a), 5 past the middle (b),
// and the width less d's (c); the tops twice d's height, d's height, and 0. Top row: +0xEC at 0, +0xD8 at a, +0xF0 at b, +0xDC at c; middle row:
// +0xF4 at 0, +0xE0 at a and +0x100 from b to the right edge and down to the top row; bottom row: +0xF8 at 0, +0xE4 at a, +0xFC at b, +0xE8 at c.
static volatile long g_three_columns_panels;
static void __fastcall three_columns_panel_lay(Window *self) {
    g_three_columns_panels++;
    const Layout in = {self};
    Window *const d = in.part(0xd8);
    const float a = kept(((in.width() * 0.5f) - 5) - Layout::width(d));
    const float b = kept((in.width() * 0.5f) + 5);
    const float c = kept(in.width() - Layout::width(d));
    const Exact tall = Layout::height(d);
    const float middle = kept(tall), top = kept(tall + tall);
    auto at = [&](uint32_t part, Exact left, Exact y) { in.move(part, left, y); };
    at(0xec, 0, top), at(0xd8, a, top), at(0xf0, b, top), at(0xdc, c, top);
    at(0xf4, 0, middle), at(0xe0, a, middle);
    Layout::sides(in.part(0x100), b, middle, (in.width() - b) + b, (top - middle) + middle);
    at(0xf8, 0, 0), at(0xe4, a, 0), at(0xfc, b, 0), at(0xe8, c, 0);
}
static const uint8_t three_columns_panel_original[] = {0x83, 0xec, 0x24, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("ThreeColumnsPanel::Lay", 0x9b56a0, three_columns_panel_original, &three_columns_panel_lay, &g_three_columns_panels);

// ---- FourColumnsPanel::Lay(this) (0x9B6320): ten parts in four columns, two of them either side of the middle -----------------------------------
// thiscall, no arguments. As ThreeColumnsPanel::Lay, from the panel's width and its part +0xD8's (d) size: lefts 0, a (5 short of the middle less
// d's width), b (5 past the middle) and c (the width less d's); tops twice d's height, d's height and 0. Each part keeps its size: +0xEC at
// (0, top), +0xD8 (a, top), +0xF0 (0, middle), +0xDC (a, middle), +0xF4 (b, top), +0xE0 (c, top), +0xF8 (b, middle), +0xE4 (c, middle), +0xFC
// (b, 0) and +0xE8 (c, 0).
static volatile long g_four_columns_panels;
static void __fastcall four_columns_panel_lay(Window *self) {
    g_four_columns_panels++;
    const Layout in = {self};
    Window *const d = in.part(0xd8);
    const float a = kept(((in.width() * 0.5f) - 5) - Layout::width(d));
    const float b = kept((in.width() * 0.5f) + 5);
    const float c = kept(in.width() - Layout::width(d));
    const Exact tall = Layout::height(d);
    const float middle = kept(tall), top = kept(tall + tall);
    in.move(0xec, 0, top), in.move(0xd8, a, top), in.move(0xf0, 0, middle), in.move(0xdc, a, middle);
    in.move(0xf4, b, top), in.move(0xe0, c, top), in.move(0xf8, b, middle), in.move(0xe4, c, middle);
    in.move(0xfc, b, 0), in.move(0xe8, c, 0);
}
static const uint8_t four_columns_panel_original[] = {0x83, 0xec, 0x24, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("FourColumnsPanel::Lay", 0x9b6320, four_columns_panel_original, &four_columns_panel_lay, &g_four_columns_panels);

// ---- HeaderedPanel::Lay(this) (0x66A860): a header 80 tall across the top, a body below, and the header's parts in a row ---------------------------
// thiscall, no arguments. With h its header (+0x128): the header across the top, 80 tall; the body (+0xD8) from the header's bottom to the
// panel's (its height less that, and it again). In the header: +0x134 at its left, middled up and down; +0x12C a square of the header's height
// at +0x134's right; +0x138 at +0x12C's right and +0x134's top; +0x130 from +0x138's right to the header's width (less that, and it again) and
// from 40 above the header's height, 40 tall. Then +0x148 at the header's right; +0x144 5 to its left, at its top; and +0x140 from +0x12C's
// right to 20 short of +0x144's left, from +0x144's top, 30 tall. Each keeps its size unless said.
static volatile long g_headered_panels;
static void __fastcall headered_panel_lay(Window *self) {
    g_headered_panels++;
    const Layout in = {self};
    Window *const header = in.part(0x128);
    Layout::sides(header, 0, 0, in.width(), 80);
    Layout::sides(in.part(0xd8), 0, header->bottom, in.width(), (in.height() - header->bottom) + header->bottom);
    Window *const first = in.part(0x134);
    in.move(0x134, 0, (Layout::height(header) - Layout::height(first)) * 0.5f);
    Layout::sides(in.part(0x12c), first->right, 0, Layout::height(header) + first->right, Layout::height(header));
    in.move(0x138, in.part(0x12c)->right, first->top);
    const float after = in.part(0x138)->right;
    const Exact up = Layout::height(header) - 40;
    Layout::sides(in.part(0x130), after, up, (Layout::width(header) - after) + after, up + 40);
    Window *const last = in.part(0x148), *const before = in.part(0x144);
    const Exact from_right = Layout::width(header) - Layout::width(before);
    Layout::sides(last, from_right, 0, Layout::width(last) + from_right, Layout::height(last));
    in.move(0x144, (last->left - Layout::width(before)) - 5, last->top);
    const float square_right = in.part(0x12c)->right;
    Layout::sides(in.part(0x140), square_right, before->top, ((before->left - square_right) - 20) + square_right, before->top + 30.0f);
}
static const uint8_t headered_panel_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("HeaderedPanel::Lay", 0x66a860, headered_panel_original, &headered_panel_lay, &g_headered_panels);

// ---- PairedRowsPanel::Lay(this) (0x6C6900): three rows of a label and what it labels, a bar below them and a box in the bar ---------------------
// thiscall, no arguments. Each row's label at 2 in, the first at the top and each next one 3 below the one before (that top kept as the game
// kept it); what each labels 5 to the label's right and 3 lower: +0x10C with +0x118, +0x108 with +0x114, +0x104 with +0x110. Then the bar
// (+0x140) across the panel 15 below the last label, 75 tall, and the box (+0x11C) 2 inside it from 2 below its top, 71 tall. Parts keep their
// size unless said.
static volatile long g_paired_rows_panels;
static void __fastcall paired_rows_panel_lay(Window *self) {
    g_paired_rows_panels++;
    const Layout in = {self};
    in.move(0x10c, 2, 0);
    in.move(0x118, Layout::width(in.part(0x10c)) + 5, 3);
    float top = kept(Layout::height(in.part(0x10c)) + 3);
    in.move(0x108, 2, top);
    in.move(0x114, Layout::width(in.part(0x108)) + 5, top + (Exact)3);
    top = kept((Layout::height(in.part(0x108)) + top) + 3);
    in.move(0x104, 2, top);
    in.move(0x110, Layout::width(in.part(0x104)) + 5, top + (Exact)3);
    const float bar = kept(((Layout::height(in.part(0x104)) + top) + 3) + 12);
    Layout::sides(in.part(0x140), 0, bar, in.width(), bar + 75.0f);
    const Exact inside = bar + (Exact)2;
    Layout::sides(in.part(0x11c), 2, inside, (in.width() - 4) + 2, inside + 71);
}
static const uint8_t paired_rows_panel_original[] = {0x83, 0xec, 0x14, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x0c, 0x01, 0x00, 0x00, 0xd9};
REWRITE("PairedRowsPanel::Lay", 0x6c6900, paired_rows_panel_original, &paired_rows_panel_lay, &g_paired_rows_panels);

// ---- StackedPanel::Lay(this) (0x7007A0): four parts stacked up from the bottom at the left, and the rest of the panel to their right -----------
// thiscall, no arguments. +0xE4 at the bottom left, +0xE0 on it, +0xDC on that, +0xE8 on that, each keeping its size. Then +0xD8 from +0xE4's width
// to the right edge (the width less that, and it again), all the way down; and +0xD4 inside it, 2 in from its left and top and 2 short of the
// bottom, 2 short of the right edge.
static volatile long g_stacked_panels;
static void __fastcall stacked_panel_lay(Window *self) {
    g_stacked_panels++;
    const Layout in = {self};
    Window *const bottom = in.part(0xe4);
    in.move(0xe4, 0, in.height() - Layout::height(bottom));
    uint32_t below = 0xe4;
    for (uint32_t at : {0xe0u, 0xdcu, 0xe8u}) in.move(at, 0, in.part(below)->top - Layout::height(in.part(at))), below = at;
    const Exact wide = Layout::width(bottom);
    Layout::sides(in.part(0xd8), wide, 0, (in.width() - wide) + wide, in.height());
    const Exact left = wide + 2;
    Layout::sides(in.part(0xd4), left, 2, ((in.width() - wide) - 4) + left, (in.height() - 4) + 2);
}
static const uint8_t stacked_panel_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xe4, 0x00, 0x00, 0x00, 0xd9};
REWRITE("StackedPanel::Lay", 0x7007a0, stacked_panel_original, &stacked_panel_lay, &g_stacked_panels);

// ---- RightAlignedParts::Lay(this) (0x78A750): six parts with their right edges at 360 ----------------------------------------------------------
// thiscall, no arguments. +0xD8, +0xE0, +0xE8, +0xF0, +0xF8 and +0x100 each moved so it ends at 360 across, keeping its size and its top.
static volatile long g_right_aligned_parts;
static void __fastcall right_aligned_parts_lay(Window *self) {
    g_right_aligned_parts++;
    const Layout in = {self};
    for (uint32_t at : {0xd8u, 0xe0u, 0xe8u, 0xf0u, 0xf8u, 0x100u}) in.move(at, 360.0f - Layout::width(in.part(at)), in.part(at)->top);
}
static const uint8_t right_aligned_parts_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xd8, 0x00, 0x00, 0x00, 0xd9};
REWRITE("RightAlignedParts::Lay", 0x78a750, right_aligned_parts_original, &right_aligned_parts_lay, &g_right_aligned_parts);

// ---- SquareGridPanel::Lay(this) (0xA55B30): nine squares a third of the panel's height, and what is beside them --------------------------------
// thiscall, no arguments. With s a third of the panel's height (multiplied by the float nearest a third; kept as the game kept it, and twice it):
// the squares column by column, +0xF0 +0xF4 +0xF8 down the left, +0xFC +0x100 +0x104 next to them (the first square from the third exactly as
// worked out). Then +0x114 80 wide, all the way down, at the right of +0x104; +0x108 from its right to the panel's, in the bottom third; +0x110
// the same in the top third; and +0xEC the panel's size, where it is.
static volatile long g_square_grid_panels;
static void __fastcall square_grid_panel_lay(Window *self) {
    g_square_grid_panels++;
    const Layout in = {self};
    const Exact third = in.height() * 0.333333343f;
    const float one = kept(third), two = kept((Exact)one + one);
    Layout::sides(in.part(0xf0), 0, 0, third, third);
    Layout::sides(in.part(0xf4), 0, one, one, two);
    Layout::sides(in.part(0xf8), 0, two, one, (Exact)two + one);
    Layout::sides(in.part(0xfc), one, 0, two, one);
    Layout::sides(in.part(0x100), one, one, two, two);
    Layout::sides(in.part(0x104), one, two, two, (Exact)two + one);
    const float after = in.part(0x104)->right;
    Layout::sides(in.part(0x114), after, 0, after + 80.0f, in.height());
    const float beside = in.part(0x114)->right;
    const Exact low = in.height() - one;
    Layout::sides(in.part(0x108), beside, low, (in.width() - beside) + beside, low + one);
    Layout::sides(in.part(0x110), beside, 0, (in.width() - beside) + beside, one);
    Window *const back = in.part(0xec);
    Layout::box(back, back->left, back->top, in.width(), in.height());
}
static const uint8_t square_grid_panel_original[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x88, 0x00, 0x00, 0x00, 0x8b};
REWRITE("SquareGridPanel::Lay", 0xa55b30, square_grid_panel_original, &square_grid_panel_lay, &g_square_grid_panels);

// ---- FourPairsPanel::Lay(this) (0xAA2400): four rows of a label and its value at fixed places ---------------------------------------------------
// thiscall, no arguments. Laid out as its kind's base first (0x63AAB0); then each row's label from 10 to 200 across and its value from 200 to 300,
// 16 tall, the rows from 80 up in steps of 20: +0xEC with +0xFC, +0xF0 with +0x100, +0xF4 with +0x104, +0xF8 with +0x108.
static volatile long g_four_pairs_panels;
static void __fastcall four_pairs_panel_lay(Window *self) {
    g_four_pairs_panels++;
    call<void>(0x63aab0, self);
    const Layout in = {self};
    static const uint16_t rows[4][2] = {{0xec, 0xfc}, {0xf0, 0x100}, {0xf4, 0x104}, {0xf8, 0x108}};
    float top = 80;
    for (const auto &row : rows) {
        Layout::sides(in.part(row[0]), 10, top, 200, top + 16);
        Layout::sides(in.part(row[1]), 200, top, 300, top + 16);
        top -= 20;
    }
}
static const uint8_t four_pairs_panel_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0xe8, 0xa5, 0x86, 0xb9, 0xff, 0x8b, 0x8e};
REWRITE("FourPairsPanel::Lay", 0xaa2400, four_pairs_panel_original, &four_pairs_panel_lay, &g_four_pairs_panels);

// ---- ToolbarPanel::Lay(this) (0x9B6660): two corners, a strip along the bottom, four equal buttons in a row and one at the right -----------------
// thiscall, no arguments. +0xF0 at the top left and +0xF4 at the top right, +0xD8 at the bottom left, each keeping its size. Then a row 5 below
// +0xF4 and 5 above +0xD8 (both kept as the game kept them): its button width a quarter of 17.5 short of half the panel's width, its step that
// and 5; buttons +0xDC, +0xE0, +0xE4 and +0xE8 at 0, 1, 2 and 3 steps (the first nought times a step, as the game had it), and +0xEC four widths
// and 15 wide at the right edge. When there is a +0xD4, +0xEC takes its colour (its four sides read as one: 0x402C40, then 0x6AD0B0).
static volatile long g_toolbar_panels;
static void __fastcall toolbar_panel_lay(Window *self) {
    g_toolbar_panels++;
    const Layout in = {self};
    in.move(0xf0, 0, 0);
    in.move(0xf4, in.width() - Layout::width(in.part(0xf4)), 0);
    in.move(0xd8, 0, in.height() - Layout::height(in.part(0xd8)));
    const float top = kept(in.part(0xf4)->bottom + (Exact)5);
    const float wide = kept(((in.width() * 0.5f) - 17.5f) * 0.25f);
    const float last = kept(((Exact)wide * 4) + 15);
    const Exact step_exact = (Exact)wide + 5;
    const float step = kept(step_exact);
    const float bottom = kept(((in.part(0xd8)->top - (Exact)5) - top) + top);
    const Exact first = step_exact * 0.0f;
    Layout::sides(in.part(0xdc), first, top, first + wide, bottom);
    Layout::sides(in.part(0xe0), step, top, (Exact)step + wide, bottom);
    const Exact two = (Exact)step + step, three = (Exact)step * 3;
    Layout::sides(in.part(0xe4), two, top, two + wide, bottom);
    Layout::sides(in.part(0xe8), three, top, three + wide, bottom);
    const Exact right = in.width() - last;
    Layout::sides(in.part(0xec), right, top, right + last, bottom);
    if (Window *const from = in.part(0xd4)) {
        uint32_t colour;
        call<void, float, float, float, float>(0x402c40, &colour, from->left, from->top, from->right, from->bottom);
        call<void, uint32_t>(0x6ad0b0, in.part(0xec), colour);
    }
}
static const uint8_t toolbar_panel_original[] = {0x83, 0xec, 0x24, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xf0, 0x00, 0x00, 0x00, 0xd9};
REWRITE("ToolbarPanel::Lay", 0x9b6660, toolbar_panel_original, &toolbar_panel_lay, &g_toolbar_panels);

// ---- ButtonRow::Lay(this) (0x8863A0): five buttons along the top from the right edge leftwards, 4 apart -------------------------------------------
// thiscall, no arguments. +0x118 at the top right; then +0x120, +0x11C, +0x124 and +0x128 each 4 to the left of the one before, at the top, each
// keeping its size.
static volatile long g_button_rows;
static void __fastcall button_row_lay(Window *self) {
    g_button_rows++;
    const Layout in = {self};
    in.move(0x118, in.width() - Layout::width(in.part(0x118)), 0);
    uint32_t before = 0x118;
    for (uint32_t at : {0x120u, 0x11cu, 0x124u, 0x128u}) {
        in.move(at, (in.part(before)->left - (Exact)4) - Layout::width(in.part(at)), 0);
        before = at;
    }
}
static const uint8_t button_row_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x18, 0x01, 0x00, 0x00, 0xd9};
REWRITE("ButtonRow::Lay", 0x8863a0, button_row_original, &button_row_lay, &g_button_rows);

// ---- IconedPanel::Lay(this) (0x6F14E0): a 40 square icon at the top left, a body beside it and parts to its right --------------------------------
// thiscall, no arguments. Laid out as its kind's base first (0x6D4620). The icon +0xDC 40 by 40 at the top left; with x 5 past its right (kept as
// the game kept it): the body +0xE0 at the bottom from x to 5 short of +0xE4 (as it is still placed), then +0xE4 at the bottom right; +0xEC at
// x along the top and +0xE8 at its right, each keeping its size.
static volatile long g_iconed_panels;
static void __fastcall iconed_panel_lay(Window *self) {
    g_iconed_panels++;
    call<void>(0x6d4620, self);
    const Layout in = {self};
    Layout::sides(in.part(0xdc), 0, 0, 40, 40);
    const float x = kept(in.part(0xdc)->right + (Exact)5);
    Window *const body = in.part(0xe0), *const corner = in.part(0xe4);
    const Exact down = in.height() - Layout::height(body);
    Layout::sides(body, x, down, (((in.width() - x) - Layout::width(corner)) - 5) + x, Layout::height(body) + down);
    in.move(0xe4, in.width() - Layout::width(corner), in.height() - Layout::height(corner));
    in.move(0xec, x, 0);
    in.move(0xe8, in.part(0xec)->right, 0);
}
static const uint8_t iconed_panel_original[] = {0x83, 0xec, 0x14, 0x56, 0x8b, 0xf1, 0xe8, 0x35, 0x31, 0xfe, 0xff, 0x8b, 0x8e};
REWRITE("IconedPanel::Lay", 0x6f14e0, iconed_panel_original, &iconed_panel_lay, &g_iconed_panels);

// ---- HeaderedPair::Lay(this) (0xA81ED0): a header 80 tall, a body below it, two parts at the header's right and a slot before them ------------
// thiscall, no arguments. The header +0xFC across the top, 80 tall; the body +0xD8 from its bottom to the panel's (its height less that, and it
// again); +0x108 at the header's right and top; +0x104 5 to its left, at its top; +0x100 from the left to 20 short of +0x104, from its top, 30
// tall. Parts keep their size unless said.
static volatile long g_headered_pairs;
static void __fastcall headered_pair_lay(Window *self) {
    g_headered_pairs++;
    const Layout in = {self};
    Window *const header = in.part(0xfc);
    Layout::sides(header, 0, 0, in.width(), 80);
    Layout::sides(in.part(0xd8), 0, header->bottom, in.width(), (in.height() - header->bottom) + header->bottom);
    in.move(0x108, Layout::width(header) - Layout::width(in.part(0x108)), 0);
    Window *const last = in.part(0x108), *const before = in.part(0x104);
    in.move(0x104, (last->left - Layout::width(before)) - 5, last->top);
    Layout::sides(in.part(0x100), 0, before->top, before->left - (Exact)20, before->top + 30.0f);
}
static const uint8_t headered_pair_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("HeaderedPair::Lay", 0xa81ed0, headered_pair_original, &headered_pair_lay, &g_headered_pairs);

// ---- BesidePanel::Lay(this) (0x6DA760): a part 14 down, one 10 to its right as large as its list, and two below it ------------------------------
// thiscall, no arguments. Laid out as its kind's base first (0x6D4690). +0xD4 at the left 14 down, keeping its size; +0x118 10 to its right at
// its top, then made as large as its list (its call +0xF4) where it is; +0x14C under +0xD4 at its left, and +0x150 10 to +0x14C's right at its
// top, each keeping its size.
static volatile long g_beside_panels;
static void __fastcall beside_panel_lay(Window *self) {
    g_beside_panels++;
    call<void>(0x6d4690, self);
    const Layout in = {self};
    Window *const first = in.part(0xd4);
    Layout::sides(first, 0, 14, Layout::width(first), Layout::height(first) + 14.0f);
    in.move(0x118, first->right + (Exact)10, first->top);
    Window *const listed = in.part(0x118);
    float room[4];
    const float *const size = Rows::list_size(listed, room);
    Layout::box(listed, listed->left, listed->top, size[0], size[1]);
    in.move(0x14c, first->left, first->bottom);
    in.move(0x150, in.part(0x14c)->right + (Exact)10, in.part(0x14c)->top);
}
static const uint8_t beside_panel_original[] = {0x83, 0xec, 0x20, 0x56, 0x8b, 0xf1, 0xe8, 0x25, 0x9f, 0xff, 0xff, 0x8b, 0x8e};
REWRITE("BesidePanel::Lay", 0x6da760, beside_panel_original, &beside_panel_lay, &g_beside_panels);
