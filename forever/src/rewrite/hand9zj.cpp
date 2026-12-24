// Hand-written rewrites, batch 9zj: more windows. Each from reading what the game's own does: what it makes, in what order, where it puts it.
#include "rewrite.h"
#include "window_pages.h"
#include "in_place_call.h"
#include <cstring>
#include <initializer_list>

// ---- HeldTextDialog::Build(this, scope, name, a, b, c, d, e, text) (0xA49240): a file dialog keeping a text of its own --------------------------
// thiscall, ret 0x20, gives this: its constructor. Made as a file dialog (0x619180, given a, b, c and 0) with its full name in its scope (its
// kind's own at 0x1342910, known from then on when none is given); d and e kept (+0x314, +0x318) and the text given held once more (+0x31C).
static volatile long g_held_text_dialogs;
static Window *__fastcall held_text_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                                                 uint32_t e, const Text *text) {
    g_held_text_dialogs++;
    const uint32_t own_scope = 0x1342910;
    make_as(0x619180, self, own_scope, scope, name, a, b, c, 0u);
    self->at(0x314) = d;
    self->at(0) = 0xf8e180, self->at(4) = 0xf8e16c, self->at(0xd4) = 0xf8e168, self->at(0xe8) = 0xf8e154, self->at(0xf0) = 0xf8e128;
    self->at(0x154) = 0xf8e124, self->at(0x158) = 0xf8e11c, self->at(0x2ec) = 0xf8e114, self->at(0x2fc) = 0xf8e10c;
    self->at(0x318) = e;
    TextBlock *const block = text->block;
    self->at(0x31c) = (uint32_t)(uintptr_t)block;
    block->holders++;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    return self;
}
static const uint8_t held_text_dialog_original[] = {0x6a, 0xff, 0x68, 0x74, 0xf7, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("HeldTextDialog::Build", 0xa49240, held_text_dialog_original, &held_text_dialog_build, &g_held_text_dialogs);

// ---- LabelledWindow::Build(this, scope, name) (0x48FD90): a window with one label in it --------------------------------------------------------
// thiscall, ret 8, gives this: its constructor. Named in its scope (its kind's own at 0x12F4670; not marked known); its look the game's
// 0x13019FC. Its label (+0xD4: 0x6AB2A0, 0x1A) given the game's text at 0x12FE854 and both its colours the game's 0x12F9570, put in this (6).
static volatile long g_labelled_windows;
static Window *__fastcall labelled_window_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_labelled_windows++;
    name_window(self, 0x12f4670, scope, name);
    self->at(0) = 0xf2e7c0, self->at(4) = 0xf2e7ac;
    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x13019fc, 0);
    void *const p = memory(0x118);
    Window *const label = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x1a) : nullptr;
    self->at(0xd4) = (uint32_t)(uintptr_t)label;
    call<void, uint32_t>(0xbd14e0, (uint8_t *)label + 0xec, 0x12fe854);
    const uint32_t colour = game(0x12f9570);
    label->at(0xe4) = colour, label->at(0xe8) = colour;
    call<void, uint32_t, Window *>(0x6b1330, label, 6, self);
    return self;
}
static const uint8_t labelled_window_original[] = {0x6a, 0xff, 0x68, 0xef, 0xec, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("LabelledWindow::Build", 0x48fd90, labelled_window_original, &labelled_window_build, &g_labelled_windows);

// ---- TimeChart::Build(this, scope, name, source) (0x99CF40): a chart of 5000 steps, each starting at its own number --------------------------------
// thiscall, ret 0xC, gives this: its constructor. Named in its scope (its kind's own at 0x13413D8, known from then on when none is given); its
// table of steps (+0xD4) empty at first, the source kept (+0xDC), its span 3600 (+0xE0). Its colour 0xFF001999 (0x6AD0B0) and look the game's
// 0x13049E4; then its table made 5000 long (0x99BDE0), each step's value its own number and its other word 0.
static volatile long g_time_charts;
static Window *__fastcall time_chart_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t source) {
    g_time_charts++;
    const uint32_t own_scope = 0x13413d8;
    name_window(self, own_scope, scope, name);
    uint32_t *const steps = &self->at(0xd4);
    self->at(0) = 0xf81240, self->at(4) = 0xf8122c;
    steps[0] = 0, steps[1] = 0;
    self->at(0xdc) = source;
    number(self, 0xe0) = 3600.0f;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    call<void, uint32_t>(0x6ad0b0, self, 0xff001999);
    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x13049e4, 0);
    call<void, uint32_t>(0x99bde0, steps, 5000);
    for (int32_t k = 0; k < 5000; k++) {
        uint32_t *const step = (uint32_t *)(uintptr_t)steps[0] + 2 * k;
        *(float *)&step[0] = (float)k, step[1] = 0;
    }
    return self;
}
static const uint8_t time_chart_original[] = {0x6a, 0xff, 0x68, 0x42, 0xf6, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TimeChart::Build", 0x99cf40, time_chart_original, &time_chart_build, &g_time_charts);

// ---- ChoiceRow::Build(this, scope, name, open) (0x68B1A0): a row of choices, empty at first ------------------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Named in its scope (its kind's own at 0x12F8448; not marked known). Its choices (+0xD4, how
// many +0xD8) none, none chosen (+0xDC -1), its text empty (+0xE0), two flags clear (the bytes +0xE4, +0xE5) and the byte given kept (+0xE6).
// (It then empties its choices, which are none just made.)
static volatile long g_choice_rows;
static Window *__fastcall choice_row_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t open) {
    g_choice_rows++;
    name_window(self, 0x12f8448, scope, name);
    self->at(0) = 0xf52588, self->at(4) = 0xf52570;
    self->at(0xd4) = 0, self->at(0xd8) = 0, self->at(0xdc) = 0xffffffff;
    self->at(0xe0) = (uint32_t)(uintptr_t)no_wide_text();
    uint8_t *const bytes = (uint8_t *)self;
    bytes[0xe4] = 0, bytes[0xe5] = 0, bytes[0xe6] = (uint8_t)open;
    return self;
}
static const uint8_t choice_row_original[] = {0x6a, 0xff, 0x68, 0xe0, 0xaf, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ChoiceRow::Build", 0x68b1a0, choice_row_original, &choice_row_build, &g_choice_rows);

// ---- RideDetailsWindow::Build and BlankDetailsWindow::Build (0xB4D470, 0x78FEC0): details windows on the curved background ---------------------
// thiscall, ret 0x10, give this: constructors, as DetailsWindow::Build's (details_titles.cpp). The background (0x669750) made with the full
// name in the scope (the kind's own when none is given), a value, a part of the object (+0x200, or +0x278) and a reference passed by value,
// made where the call reads it: to the object for the one, to nothing for the other. Then their tables, the kind's scope marked known when
// none was given, and a game value set ([0x10F2900] = 2, or [0x10EF98C] = 1).
struct DetailsBackground {
    const EditorScope *in;
    const Text *full;
    uint32_t value;
    uint8_t *object;
    uint32_t part;
    bool to_object;
};
static void __cdecl fill_details_background(uint8_t *area, void *context) {
    const DetailsBackground &a = *(const DetailsBackground *)context;
    if (a.to_object) in_place::reference_to((uint32_t *)(area + 0x10), a.object);   // (made first, as the game does)
    else in_place::reference_null((uint32_t *)(area + 0x10));
    uint32_t *const words = (uint32_t *)area;
    words[0] = (uint32_t)(uintptr_t)a.in, words[1] = (uint32_t)(uintptr_t)a.full, words[2] = a.value, words[3] = (uint32_t)(uintptr_t)(a.object + a.part);
}
struct DetailsKind {
    uint32_t own_scope, part;
    bool to_object;
    uint32_t table0, table4, table_d8, global, value;
};
static Window *details_window(Window *self, EditorScope *scope, Text *name, uint32_t value, uint8_t *object, const DetailsKind &kind) {
    with_full_name(kind.own_scope, scope, name, [&](const EditorScope *in, const Text *full) {
        DetailsBackground a = {in, full, value, object, kind.part, kind.to_object};
        call_in_place(0x669750, self, 0x24, fill_details_background, &a);
    });
    self->at(0) = kind.table0, self->at(4) = kind.table4, self->at(0xd8) = kind.table_d8;
    if (!scope) *((uint8_t *)(uintptr_t)game(kind.own_scope) + 4) = 1;
    *(uint32_t *)(uintptr_t)kind.global = kind.value;
    return self;
}
static volatile long g_ride_details_windows, g_blank_details_windows;
static Window *__fastcall ride_details_window_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t value, uint8_t *object) {
    g_ride_details_windows++;
    static const DetailsKind kind = {0x13ce9e8, 0x200, true, 0xf99da8, 0xf99d94, 0xf99d90, 0x10f2900, 2};
    return details_window(self, scope, name, value, object, kind);
}
static Window *__fastcall blank_details_window_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t value, uint8_t *object) {
    g_blank_details_windows++;
    static const DetailsKind kind = {0x1306aec, 0x278, false, 0xf6e100, 0xf6e0e8, 0xf6e0e4, 0x10ef98c, 1};
    return details_window(self, scope, name, value, object, kind);
}
static const uint8_t ride_details_window_original[] = {0x6a, 0xff, 0x68, 0xd4, 0x52, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t blank_details_window_original[] = {0x6a, 0xff, 0x68, 0x54, 0x39, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("RideDetailsWindow::Build", 0xb4d470, ride_details_window_original, &ride_details_window_build, &g_ride_details_windows);
REWRITE("BlankDetailsWindow::Build", 0x78fec0, blank_details_window_original, &blank_details_window_build, &g_blank_details_windows);

// ---- EmptyReferencePanel::Build(this, scope, name) (0x7B1930): a panel holding a reference to nothing yet -----------------------------------------
// thiscall, ret 8, gives this: its constructor. Made as a panel (0x5F7C50, 0, 0, 0) with its full name in its scope (its kind's own at
// 0x1306CC4, known from then on when none is given); four words cleared (+0x120, +0x124, +0x128, +0x130), a reference to nothing made in
// place (+0x134) and four flags clear (the bytes +0x148, +0x150, +0x175, +0x176).
static volatile long g_empty_reference_panels;
static Window *__fastcall empty_reference_panel_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_empty_reference_panels++;
    const uint32_t own_scope = 0x1306cc4;
    make_as(0x5f7c50, self, own_scope, scope, name, 0u, 0u, 0u);
    self->at(0) = 0xf71750, self->at(4) = 0xf71738;
    self->at(0x120) = 0, self->at(0x124) = 0, self->at(0x128) = 0, self->at(0x130) = 0;
    in_place::reference_null(&self->at(0x134));
    uint8_t *const bytes = (uint8_t *)self;
    bytes[0x148] = 0, bytes[0x150] = 0, bytes[0x175] = 0, bytes[0x176] = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    return self;
}
static const uint8_t empty_reference_panel_original[] = {0x6a, 0xff, 0x68, 0x34, 0x6d, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("EmptyReferencePanel::Build", 0x7b1930, empty_reference_panel_original, &empty_reference_panel_build, &g_empty_reference_panels);

// ---- TextKeepingLabel::Build(this, scope, name, a, text) (0x6FF630): a label keeping a text given to it by value -------------------------------
// thiscall, ret 0x10 (the text given by value: this lets it go), gives this: its constructor. Made as a text part (0x6AAE60, 0) with its full
// name in its scope (its kind's own at 0x130615C, known from then on when none is given); a kept (+0x114) and the text held (+0x118); its
// colour 0xFF05ABE5 (+0xE0). Then the text given let go.
static volatile long g_text_keeping_labels;
static Window *__fastcall text_keeping_label_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, TextBlock *text) {
    g_text_keeping_labels++;
    const uint32_t own_scope = 0x130615c;
    make_as(0x6aae60, self, own_scope, scope, name, 0u);
    self->at(0x114) = a;
    self->at(0) = 0xf682c0, self->at(4) = 0xf682ac;
    self->at(0x118) = (uint32_t)(uintptr_t)text;
    text->holders++;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    self->at(0xe0) = 0xff05abe5;
    let_go(text);
    return self;
}
static const uint8_t text_keeping_label_original[] = {0x6a, 0xff, 0x68, 0x1c, 0x8c, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TextKeepingLabel::Build", 0x6ff630, text_keeping_label_original, &text_keeping_label_build, &g_text_keeping_labels);

// ---- EmptyReferenceButton::Build(this, scope, name) (0x42E060): a button holding a reference to nothing yet ----------------------------------------
// thiscall, ret 8, gives this: its constructor. Made as a button (0x67BE80, 0, 0x120) with its full name in its scope (its kind's own at
// 0x1103C00, known from then on when none is given) and a reference to nothing made in place (+0x13C).
static volatile long g_empty_reference_buttons;
static Window *__fastcall empty_reference_button_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_empty_reference_buttons++;
    const uint32_t own_scope = 0x1103c00;
    make_as(0x67be80, self, own_scope, scope, name, 0u, 0x120u);
    self->at(0) = 0xf282c0, self->at(4) = 0xf282ac, self->at(0xd4) = 0xf28298, self->at(0xdc) = 0xf28294;
    in_place::reference_null(&self->at(0x13c));
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    return self;
}
static const uint8_t empty_reference_button_original[] = {0x6a, 0xff, 0x68, 0xe4, 0x7e, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("EmptyReferenceButton::Build", 0x42e060, empty_reference_button_original, &empty_reference_button_build, &g_empty_reference_buttons);

// ---- ListEntryView::Build(this, scope, name, which, owner) (0x41D4C0): a window showing one entry of the game's list ------------------------------
// thiscall, ret 0x10, gives this: its constructor. Named in its scope (its kind's own at 0x1103B28; not marked known); the owner (+0xD4) and
// which (+0xE0) kept; what the game's list finds for which (0x45EEA0 on +0x84C of 0x1106E38: +0xD8), and what the entry at which gives
// (0x465860: +0xDC), the list's spare entry (+0x1C) when which is out of its range.
static volatile long g_list_entry_views;
static Window *__fastcall list_entry_view_build(Window *self, void *, EditorScope *scope, Text *name, int32_t which, uint32_t owner) {
    g_list_entry_views++;
    name_window(self, 0x1103b28, scope, name);
    self->at(0) = 0xf27500, self->at(4) = 0xf274ec;
    self->at(0xd4) = owner, self->at(0xe0) = (uint32_t)which;
    self->at(0xd8) = call<uint32_t, int32_t>(0x45eea0, (uint8_t *)(uintptr_t)game(0x1106e38) + 0x84c, which);
    const uint32_t *const list = (const uint32_t *)(uintptr_t)game(0x1106e38);
    void *const entry = which >= 0 && which < (int32_t)list[0x18 / 4] ? (void *)(uintptr_t)((const uint32_t *)(uintptr_t)list[0x14 / 4])[which]
                                                                     : (void *)(uintptr_t)list[0x1c / 4];
    self->at(0xdc) = call<uint32_t>(0x465860, entry);
    return self;
}
static const uint8_t list_entry_view_original[] = {0x6a, 0xff, 0x68, 0xd4, 0x68, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ListEntryView::Build", 0x41d4c0, list_entry_view_original, &list_entry_view_build, &g_list_entry_views);

// ---- SixPairsPanel::Build(this, scope, name, owner) (0xA36280): a panel with six pairs of places, all empty -------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Named in its scope (its kind's own at 0x13428A0, known from then on when none is given); the
// owner kept (+0xD4), +0x108 cleared, and each of six pairs (+0xD8 and +0xF0 on) cleared in turn.
static volatile long g_six_pairs_panels;
static Window *__fastcall six_pairs_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t owner) {
    g_six_pairs_panels++;
    const uint32_t own_scope = 0x13428a0;
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf89a60, self->at(4) = 0xf89a48, self->at(0xd4) = owner, self->at(0x108) = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    for (uint32_t k = 0; k < 6; k++) self->at(0xd8 + 4 * k) = 0, self->at(0xf0 + 4 * k) = 0;
    return self;
}
static const uint8_t six_pairs_panel_original[] = {0x6a, 0xff, 0x68, 0x44, 0xd7, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SixPairsPanel::Build", 0xa36280, six_pairs_panel_original, &six_pairs_panel_build, &g_six_pairs_panels);

// ---- PlainEditBox::Build(this, scope, name) (0x687F30): an edit box of the game's style, 0x50 long ---------------------------------------------------
// thiscall, ret 8, gives this: its constructor. Made as an edit box (0x6846F0, the game's 0xF516DC style and 0x20, 0x50) with its full name in
// its scope (its kind's own at 0x12F8468; not marked known); its four tables set.
static volatile long g_plain_edit_boxes;
static Window *__fastcall plain_edit_box_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_plain_edit_boxes++;
    make_as(0x6846f0, self, 0x12f8468, scope, name, game(0xf516dc) | 0x20, 0x50u);
    self->at(0) = 0xf520b0, self->at(4) = 0xf5209c, self->at(0x114) = 0xf52094, self->at(0x11c) = 0xf52080;
    return self;
}
static const uint8_t plain_edit_box_original[] = {0x6a, 0xff, 0x68, 0xe4, 0xa7, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PlainEditBox::Build", 0x687f30, plain_edit_box_original, &plain_edit_box_build, &g_plain_edit_boxes);

// ---- LookedEntry::Build(this, scope, name, how) (0x6A07E0): an entry whose look follows how it is made -------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as an entry (0x6A43E0, 0) with its full name in its scope (its kind's own at 0x1305C1C,
// known from then on when none is given). How kept (+0x16C), +0x170 cleared, none chosen (+0x174 -1), two of the game's values kept
// (+0x178, +0x17C from 0x10EF1A8, 0x10EF1AC); its text a copy of the game's 0x13037D8 (+0x180, 0xBD1800) and both its colours the game's
// 0x1302BD8 (+0x19C, +0x1A0); five words and two more cleared, a span of 256 by 256 (+0x1B8, +0x1BC). Its colour the game's 0x10EF1A4
// (0x6AD0B0); then, when bit 2 of how is set, its text the game's 0x12FF5E4 and colours 0x1301E2C, otherwise 0x13037D8 and 0x1302BD8 again.
// Last it is laid out (0x6A0560).
static volatile long g_looked_entries;
static Window *__fastcall looked_entry_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t how) {
    g_looked_entries++;
    const uint32_t own_scope = 0x1305c1c;
    make_as(0x6a43e0, self, own_scope, scope, name, 0u);
    self->at(0) = 0xf5e5f0, self->at(4) = 0xf5e5d8;
    self->at(0x16c) = how, self->at(0x170) = 0, self->at(0x174) = 0xffffffff;
    self->at(0x178) = game(0x10ef1a8), self->at(0x17c) = game(0x10ef1ac);
    uint8_t *const text = (uint8_t *)self + 0x180;
    call<void, uint32_t>(0xbd1800, text, 0x13037d8);
    self->at(0x180) = 0xf2eabc;
    self->at(0x1a0) = game(0x1302bd8), self->at(0x19c) = game(0x1302bd8);
    for (uint32_t at = 0x1a4; at <= 0x1b4; at += 4) self->at(at) = 0;
    number(self, 0x1b8) = 256.0f, number(self, 0x1bc) = 256.0f;
    self->at(0x1c8) = 0, self->at(0x1cc) = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    call<void, uint32_t>(0x6ad0b0, self, game(0x10ef1a4));
    const bool marked = (self->at(0x16c) & 2) != 0;
    call<void, uint32_t>(0xbd14e0, text, marked ? 0x12ff5e4 : 0x13037d8);
    const uint32_t colour = game(marked ? 0x1301e2c : 0x1302bd8);
    self->at(0x19c) = colour, self->at(0x1a0) = colour;
    call<void>(0x6a0560, self);
    return self;
}
static const uint8_t looked_entry_original[] = {0x6a, 0xff, 0x68, 0x00, 0xcc, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("LookedEntry::Build", 0x6a07e0, looked_entry_original, &looked_entry_build, &g_looked_entries);

// ---- NamedWindow::Build(this, scope, name) (0x6AF7E0): the plain window every named one is first made as -------------------------------------------
// thiscall, ret 8, gives this: its constructor. First its base (its calls 0xF2694C, 0xF3A07C and an empty list at +8); then its name: the one
// given, made whole with its kind's own scope's (0x1305CFC, whatever scope is given), or that scope's own, given to its name part (+0x20,
// 0x6A0F40). Then its calls (0xF607D8, 0xF607C0) and its own empty parts: +0x2C, a list at +0x24, +0x3C, itself at +0x48, +0x54, lists at +0x4C
// and +0x64, its sides and two more (+0x7C to +0x90) nothing, its flags 0x800 (+0x94), an empty text (+0x98), an empty name found in what a
// fresh 0xBDBD90 gives (+0x9C, 0x4040F0), itself (+0xC0), a scale of 1 (+0xC4), +0xC8 and +0xCC nothing and none chosen (+0xD0 -1). Its kind's
// scope marked known when none is given, and it is put first in the game's list of windows (+0xB8, in the list at 0x10EF25C).
static void empty_list(uint32_t *list) {   // (as the game writes one: first where its end is, then the rest)
    list[5] = 0, list[1] = 0, list[4] = (uint32_t)(uintptr_t)list, list[3] = 0, list[0] = (uint32_t)(uintptr_t)&list[3];
}
static volatile long g_named_windows;
static Window *__fastcall named_window_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_named_windows++;
    self->at(0) = 0xf2694c, self->at(4) = 0xf3a07c;
    {
        uint32_t *const list = &self->at(8);
        list[2] = 0, list[5] = 0, list[1] = 0, list[0] = (uint32_t)(uintptr_t)&list[3], list[4] = (uint32_t)(uintptr_t)list, list[3] = 0;
    }
    with_full_name(0x1305cfc, nullptr, name, [self](const EditorScope *, const Text *full) {
        call<void, const Text *>(0x6a0f40, (uint8_t *)self + 0x20, full);
    });
    self->at(0) = 0xf607d8, self->at(4) = 0xf607c0, self->at(0x2c) = 0;
    empty_list(&self->at(0x24));
    self->at(0x3c) = 0, self->at(0x48) = (uint32_t)(uintptr_t)self, self->at(0x54) = 0;
    empty_list(&self->at(0x4c));
    {
        uint32_t *const list = &self->at(0x64);
        list[2] = 0, list[5] = 0, list[3] = 0, list[0] = (uint32_t)(uintptr_t)&list[3], list[1] = 0, list[4] = (uint32_t)(uintptr_t)list;
    }
    for (uint32_t at = 0x7c; at <= 0x90; at += 4) self->at(at) = 0;
    self->at(0x94) = 0x800;
    self->at(0x98) = (uint32_t)(uintptr_t)no_wide_text();
    {
        uint32_t fresh[14];
        const uint32_t table = call<uint32_t>(0xbdbd90, fresh);
        call<void, const char *, uint32_t, uint32_t>(0x4040f0, (uint8_t *)self + 0x9c, (const char *)0xf264ad, table, 1);
        call<void>(0xbd99e0, fresh);
    }
    self->at(0xc0) = (uint32_t)(uintptr_t)self;
    number(self, 0xc4) = 1.0f;
    self->at(0xc8) = 0, self->at(0xcc) = 0, self->at(0xd0) = 0xffffffff;
    if (!scope) *((uint8_t *)(uintptr_t)game(0x1305cfc) + 4) = 1;
    uint32_t *const head = (uint32_t *)(uintptr_t)game(0x10ef25c);
    uint32_t *const node = &self->at(0xb8);
    node[0] = head[0], ((uint32_t *)(uintptr_t)head[0])[1] = (uint32_t)(uintptr_t)node, node[1] = (uint32_t)(uintptr_t)head, head[0] = (uint32_t)(uintptr_t)node;
    return self;
}
static const uint8_t named_window_original[] = {0x6a, 0xff, 0x68, 0xbe, 0xe1, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("NamedWindow::Build", 0x6af7e0, named_window_original, &named_window_build, &g_named_windows);
