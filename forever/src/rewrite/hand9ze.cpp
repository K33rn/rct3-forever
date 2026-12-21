// Hand-written batch 9ze: more windows of the game's own, each built from its parts. Written from what each function does (see
// docs/notes/rewritten.md); the equivalence test checks each against the game's own.
#include "window_pages.h"
#include "in_place_call.h"
#include <cstring>
#include <initializer_list>

// ---- ThingKindButton::Build(this, scope, name, thing) (0x4D6DD0): a button for one of the park's things, told when its kind changes -------
// thiscall, ret 0xC, gives this: its constructor. Made as a button (0x67BE80, no action, look 0x100) with its full name in its scope (its
// kind's own at 0x12F4F08); what hears of it (+0x13C, its colours the game's 0x10EC9E8), the thing (+0x144) and that it is shown (+0x148).
// It listens for the game's event 0x1400128; its tooltip the game's 0x1303260 and its text the game's 0x1302A88 (or none). The thing as
// the kinds 0x12F4B54 (+0x150) and 0x12F5544 (+0x14C); then what hears of it is told of a cleared record (0xCDB780, 0xCDB7B0: 0, 0).
static volatile long g_thing_kind_buttons;
static Window *__fastcall thing_kind_button_build(Window *self, void *, EditorScope *scope, Text *name, void *thing) {
    g_thing_kind_buttons++;
    const uint32_t own_scope = 0x12f4f08;
    make_as(0x67be80, self, own_scope, scope, name, 0u, 0x100u);
    hears(self, 0x13c);
    self->at(0) = 0xf33a78, self->at(4) = 0xf33a64, self->at(0xd4) = 0xf33a50, self->at(0xdc) = 0xf33a4c, self->at(0x13c) = 0xf33a44;
    self->at(0x144) = (uint32_t)(uintptr_t)thing;
    *((uint8_t *)self + 0x148) = 1;
    listen_once(scope, own_scope, 0x1400128, 0x13c);
    says(self, 0x1303260);
    {
        const Text text(wide_or_none((const uint16_t *)(uintptr_t)game(0x1302a88)));
        change_text(self, 0x124, text);
    }
    self->at(0x150) = (uint32_t)(uintptr_t)part_of_kind((void *)(uintptr_t)self->at(0x144), 0x12f4b54);
    self->at(0x14c) = (uint32_t)(uintptr_t)part_of_kind((void *)(uintptr_t)self->at(0x144), 0x12f5544);
    uint32_t record[8];
    call<void>(0xcdb780, record);
    call<void, uint32_t, uint32_t>(0xcdb7b0, record, 0, 0);
    call<void, uint32_t *>(0x4d66b0, &self->at(0x13c), record);
    return self;
}
static const uint8_t thing_kind_button_original[] = {0x6a, 0xff, 0x68, 0x6d, 0x47, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThingKindButton::Build", 0x4d6dd0, thing_kind_button_original, &thing_kind_button_build, &g_thing_kind_buttons);

// ---- PersonPictureButton::Build(this, scope, name, value, reference, which) (0x7199A0): a button showing a person's picture -----------------
// thiscall, ret 0x14, gives this: its constructor. Made as a button (0x67BE80, no action, look 7) with its full name in its scope (its
// kind's own at 0x1306248); a part made as 0x441030 (+0x13C), what hears of it (+0x14C, nothing yet) and a part (+0x15C, 0x483DB0) given
// the park's +0x40 (the park from 0x1305DD8, made by 0x6C1DA0 when there is none). The value (+0x16C), a copy of the reference given
// (+0x170, one more holder of its handle) and which (+0x184, a byte). The person (the handle's object) as the kind 0x130646C when which
// is set, else 0x13063F0: its picture (+0xCC's +8, or +0xC) the button's icon, and what hears of it goes into that one's hearers (+0x98,
// before it). The part told (0x719710); the game's two button looks; then it is brought up to date (0x7195C0).
static volatile long g_person_picture_buttons;
static Window *__fastcall person_picture_button_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t value, const uint32_t *reference,
                                                      uint8_t which) {
    g_person_picture_buttons++;
    const uint32_t own_scope = 0x1306248;
    make_as(0x67be80, self, own_scope, scope, name, 0u, 7u);
    call<void>(0x441030, &self->at(0x13c));
    {
        uint32_t *const hears = &self->at(0x14c);
        hears[0] = 0xf3cf10, hears[3] = (uint32_t)(uintptr_t)hears, hears[1] = 0, hears[2] = 0;
    }
    {
        uint32_t park = game(0x1305dd8);
        if (!park) park = ((uint32_t(__cdecl *)())0x6c1da0)();
        call<void, uint32_t>(0x483db0, &self->at(0x15c), park ? park + 0x40 : 0);
    }
    self->at(0x16c) = value;
    self->at(0x14c) = 0xf6a054;
    self->at(0) = 0xf69f50, self->at(4) = 0xf69f38, self->at(0xd4) = 0xf69f24, self->at(0xdc) = 0xf69f20, self->at(0x13c) = 0xf69f1c, self->at(0x15c) = 0xf69f18;
    {
        Reference *const ref = (Reference *)&self->at(0x170);
        ref->calls = 0xf26ae0, ref->owner = ref;
        uint8_t *const handle = (uint8_t *)(uintptr_t)reference[1];
        (*(uint32_t *)(handle + 8))++;
        ref->handle = (uint32_t)(uintptr_t)handle;
        join(&ref->place, *(Link **)(handle + 0x20));
    }
    *((uint8_t *)self + 0x184) = which, self->at(0x188) = 0;
    if (!scope) registered_now(own_scope);
    void *const person = *(void **)(uintptr_t)(((Reference *)&self->at(0x170))->handle + 0xc);
    uint8_t *as_kind;
    uint32_t picture = 0;
    if (*((uint8_t *)self + 0x184)) {
        as_kind = part_of_kind(person, 0x130646c);
        if (const uint32_t *const pictures = *(const uint32_t *const *)(as_kind + 0xcc)) picture = pictures[2];
    } else {
        as_kind = part_of_kind(person, 0x13063f0);
        if (const uint32_t *const pictures = *(const uint32_t *const *)(as_kind + 0xcc)) picture = pictures[3];
    }
    {
        Link *const node = (Link *)&self->at(0x150), *const next = *(Link **)(as_kind + 0x98);
        node->before = next->before, next->before->next = node, node->next = next, next->before = node;
    }
    call<void>(0x719710, &self->at(0x15c));
    if (picture) {
        call<void, uint32_t, uint32_t>(0x67b3c0, self, picture, 0);
        call<void, uint32_t>(0x67a7a0, self, 1);
    }
    {
        const uint32_t lit = game(0x12fdef4), plain = game(0x12fc0c4);
        call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, self, lit, lit, plain, plain, plain, lit, 1);
    }
    call<void>(0x7195c0, self);
    return self;
}
static const uint8_t person_picture_button_original[] = {0x6a, 0xff, 0x68, 0x8c, 0xbb, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PersonPictureButton::Build", 0x7199a0, person_picture_button_original, &person_picture_button_build, &g_person_picture_buttons);

// ---- ChoiceColumns::Build (two copies: 0xB0ED00 and 0xA7FA90): a panel of buttons for a choice, laid out two to a row -------------------
// thiscall(this, scope, name, button, value), ret 0x10, gives this: its constructor. Made as a panel (0x63B780, given the button) with
// its full name in its scope (each copy's kind's own); what hears of it (+0xD8), a part of its own (+0xDC: 0xB5ACA0, or 0xA7AFE0 given
// the value), the value (+0xE0) and an empty list of buttons (+0xE4, its head at +0xF0, the list's end at +0xF4). With the game's
// choosing (0x10F2AD0 2, or 0x10F2190 4) set, the game's list of choices (0x13CE71C's 0xB11C20, or 0x12F4B1C's 0x4A1950) fills it. Each
// button then put in a column by its number halved (n) and a row by what is left (m): 25 + 50n across, 50 - 50m down, as big as it
// is; the panel
// as wide as the widest button's right side and 8 more, as tall as it was.
namespace {
struct ChoiceColumnsKind {
    uint32_t scope, calls, calls4, hears_first, hears, part_size, part_maker, choosing, choosing_value, choices, fill;
    bool part_takes_value;
};
Window *choice_columns_build(const ChoiceColumnsKind &kind, Window *self, EditorScope *scope, Text *name, uint32_t button, uint32_t value) {
    make_as(0x63b780, self, kind.scope, scope, name, button);
    self->at(0xd8) = kind.hears_first;
    self->at(0) = kind.calls, self->at(4) = kind.calls4, self->at(0xd8) = kind.hears;
    {
        void *const p = memory(kind.part_size);
        self->at(0xdc) = (uint32_t)(uintptr_t)(!p                     ? nullptr
                                                : kind.part_takes_value ? call<void *, uint32_t, uint32_t, uint32_t>(kind.part_maker, p, 0, 0, value)
                                                                        : call<void *, uint32_t, uint32_t>(kind.part_maker, p, 0, 0));
    }
    self->at(0xe0) = value;
    {
        uint32_t *const list = &self->at(0xe4);
        list[2] = 0, list[5] = 0, list[0] = (uint32_t)(uintptr_t)&list[3], list[3] = 0, list[1] = 0, list[4] = (uint32_t)(uintptr_t)list;
    }
    if (!scope) registered_now(kind.scope);
    *(uint32_t *)(uintptr_t)kind.choosing = kind.choosing_value;
    call<void, uint32_t *>(kind.fill, (void *)(uintptr_t)game(kind.choices), &self->at(0xd8));
    float widest = 0.0f;
    int32_t k = -1;
    for (const uint32_t *p = (const uint32_t *)(uintptr_t)self->at(0xe4); *p && p; p = (const uint32_t *)(uintptr_t)*p) {
        Window *const w = (Window *)(uintptr_t)p[2];
        const int32_t column = ++k / 2, row = k % 2;
        const Exact across = (Exact)column * 50.0f + 25.0f, down = 50.0f - (Exact)row * 50.0f;
        float sides[4] = {kept(across), kept(down), kept((Exact)number(w, 0x84) - number(w, 0x7c) + across), kept((Exact)number(w, 0x88) - number(w, 0x80) + down)};
        call<void, uint32_t, Window *, float *>(0x6b1640, w, 6, self, sides);
        if (number(w, 0x84) > widest) widest = number(w, 0x84);
    }
    float sides[4] = {number(self, 0x7c), number(self, 0x80), kept((Exact)number(self, 0x7c) + widest + 8.0f),
                      kept((Exact)number(self, 0x88) - number(self, 0x80) + number(self, 0x80))};
    call<void, float *>(0x6afaf0, self, sides);
    return self;
}
}   // namespace
static volatile long g_choice_columns;
static Window *__fastcall choice_columns_b0ed00(Window *self, void *, EditorScope *scope, Text *name, uint32_t button, uint32_t value) {
    g_choice_columns++;
    static const ChoiceColumnsKind kind = {0x13ce6e8, 0xf97b88, 0xf97b70, 0xf97b68, 0xf97b6c, 0x180, 0xb5aca0, 0x10f2ad0, 2, 0x13ce71c, 0xb11c20, false};
    return choice_columns_build(kind, self, scope, name, button, value);
}
static Window *__fastcall choice_columns_a7fa90(Window *self, void *, EditorScope *scope, Text *name, uint32_t button, uint32_t value) {
    g_choice_columns++;
    static const ChoiceColumnsKind kind = {0x13cde9c, 0xf8ffa8, 0xf8ff94, 0xf3a074, 0xf8ff90, 0x280, 0xa7afe0, 0x10f2190, 4, 0x12f4b1c, 0x4a1950, true};
    return choice_columns_build(kind, self, scope, name, button, value);
}
static const uint8_t choice_columns_b0ed00_original[] = {0x6a, 0xff, 0x68, 0x8f, 0x04, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t choice_columns_a7fa90_original[] = {0x6a, 0xff, 0x68, 0xff, 0x3d, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ChoiceColumns::Build", 0xb0ed00, choice_columns_b0ed00_original, &choice_columns_b0ed00, &g_choice_columns);
REWRITE("ChoiceColumns::Build", 0xa7fa90, choice_columns_a7fa90_original, &choice_columns_a7fa90, &g_choice_columns);

// ---- SideDialog::Build(this, scope, name) (0x660190): a dialog of the game's with a page of its own, the only one of its kind -------------
// thiscall, ret 8, gives this: its constructor. Made as a dialog (0x644170, its place the game's 0x12F9878) with its full name in its
// scope (its kind's own at 0x12F80D8). Its page (+0x154, 0x65FBA0, made for it), nothing more yet (+0x158); it is the game's one of its
// kind (0x12F80D4), its state 10 (+0x15C), the page put on it (4) and told the game's +0x70 (0x440FD0, 0x65FFE0). While its state is
// set, the state cleared and what was more let go (its own function 0, with 1) for a new one (+0x158, 0x70C330): its own function 0x100
// given the game's 0x10EEC48, the page's tooltip the game's 0x10EEC70, the new part put on it (6) and given to its own function 0xEC,
// and each of the game's 0x10EECB0 list brought up to date (0x6A1E20). Then it is placed (0x642910: 1, 3, 3) and they are again.
static volatile long g_side_dialogs;
static Window *__fastcall side_dialog_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_side_dialogs++;
    const uint32_t own_scope = 0x12f80d8;
    const Parts part = {self};
    make_as(0x644170, self, own_scope, scope, name, 0x12f9878u);
    self->at(0) = 0xf4dfe8, self->at(4) = 0xf4dfd0, self->at(0xd4) = 0xf4dfcc, self->at(0xe8) = 0xf4dfb8, self->at(0xf0) = 0xf4df8c;
    {
        void *const p = memory(0x15c);
        part(0x154) = p ? call<Window *, uint32_t, uint32_t, Window *>(0x65fba0, p, 0, 0, self) : nullptr;
    }
    self->at(0x158) = 0;
    if (!scope) registered_now(own_scope);
    *(Window **)(uintptr_t)0x12f80d4 = self;
    self->at(0x15c) = 10;
    part.add(0x154, 4);
    call<void, uint32_t>(0x65ffe0, part(0x154), *(const uint32_t *)(((uint8_t * (__cdecl *)())0x440fd0)() + 0x70));
    auto each_brought_up = [] {
        for (const uint32_t *p = (const uint32_t *)(uintptr_t)game(0x10eecb0); *p && p; p = (const uint32_t *)(uintptr_t)*p)
            call<void>(0x6a1e20, (void *)(uintptr_t)p[2]);
    };
    if (self->at(0x15c)) {
        self->at(0x15c) = 0;
        if (void *const before = part(0x158)) own<void, uint32_t>(before, 0, 1);
        {
            void *const p = memory(0x198);
            part(0x158) = p ? call<Window *, uint32_t, uint32_t>(0x70c330, p, 0, 0) : nullptr;
        }
        own<void, uint32_t>(self, 0x100, game(0x10eec48));
        call<void, uint32_t>(0xbd14e0, (uint8_t *)part(0x154) + 0x114, game(0x10eec70));
        part.add(0x158, 6);
        own<void, Window *>(self, 0xec, part(0x158));
        each_brought_up();
    }
    call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x642910, self, 0, 1, 3, 3, 0, 0);
    each_brought_up();
    return self;
}
static const uint8_t side_dialog_original[] = {0x6a, 0xff, 0x68, 0x2a, 0x62, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SideDialog::Build", 0x660190, side_dialog_original, &side_dialog_build, &g_side_dialogs);

// ---- NamedThingTool::Build(this, scope, name, thing) (0x826380): a tool for one of the park's things, kept on what the thing names ---------------
// thiscall, ret 0xC, gives this: its constructor. Made as a tool (0x5F7C50, shown) with its full name in its scope (its kind's own at
// 0x130B5A8); two references to nothing (+0x11C, +0x130) and the thing (+0x144). The first reference then moved to what the thing names
// (0x825B20: out of its handle's list, that handle let go, one more holder of the new one, first in its list) and told so (its own
// function 0). Then what it refers to, as the kind 0x130BBEC, is found as the kind 0x130B5C8 the first time (+0xA8, +0xAC) and that
// one set to 3 (0x82FC00).
static volatile long g_path_tools;
static Window *__fastcall path_tool_build(Window *self, void *, EditorScope *scope, Text *name, void *thing) {
    g_path_tools++;
    const uint32_t own_scope = 0x130b5a8;
    make_as(0x5f7c50, self, own_scope, scope, name, 0u, 0u, 0u);
    self->at(0) = 0xf76978, self->at(4) = 0xf76964;
    in_place::reference_null(&self->at(0x11c));
    in_place::reference_null(&self->at(0x130));
    self->at(0x144) = (uint32_t)(uintptr_t)thing;
    if (!scope) registered_now(own_scope);
    {
        uint32_t named[5];
        const Reference *const from = call<const Reference *, uint32_t *>(0x825b20, (void *)(uintptr_t)self->at(0x144), named);
        Reference *const ref = (Reference *)&self->at(0x11c);
        Link *const n = &ref->place;
        if (n->before && n->next && n->next->before == n && n->before->next == n) {
            n->next->before = n->before;
            n->before->next = n->next;
            n->next = nullptr, n->before = nullptr;
        } else
            __builtin_debugtrap();
        call<void, uint32_t>(0x8055c0, (void *)(uintptr_t)ref->handle, 0);
        uint8_t *const handle = (uint8_t *)(uintptr_t)from->handle;
        (*(uint32_t *)(handle + 8))++;
        ref->handle = (uint32_t)(uintptr_t)handle;
        join(n, *(Link **)(handle + 0x20));
        own<void>(ref, 0);
        call<void>(0x40f730, named);
    }
    if (uint8_t *const as_kind = part_of_kind(*(void **)(uintptr_t)(self->at(0x120) + 0xc), 0x130bbec)) {
        if (!as_kind[0xac]) {
            *(uint8_t **)(as_kind + 0xa8) = part_of_kind(*(void **)(uintptr_t)(*(const uint32_t *)(as_kind + 0x98) + 0xc), 0x130b5c8);
            as_kind[0xac] = 1;
        }
        call<void, uint32_t>(0x82fc00, *(void **)(as_kind + 0xa8), 3);
    }
    return self;
}
static const uint8_t path_tool_original[] = {0x6a, 0xff, 0x68, 0x98, 0xef, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("NamedThingTool::Build", 0x826380, path_tool_original, &path_tool_build, &g_path_tools);

// ---- SwatchButton::Build(this, scope, name, set, which) (0x7EF5E0): a 16-by-16 button showing one swatch of a set -----------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a button (0x6A2620, with no more and 0x18001) with its full name in its scope
// (its kind's own at 0x130A8CC); what it shows of the game's (+0x164, 0xCD2B30 of 0x10EC9E8), the set (+0x16C) and which (+0x170).
// Its choice (+0x174, 0x63DA80 given the set's byte for it at +0xC0, then the kind 0xF74124 with this as its owner) heard for the
// scope (0x1400128, of +0x164), once. Then the game's picture at 0x12FAB34 (0x67B800), the choice told the set's byte, its picture the
// set's pictures (its call 0x28 for which) at what the choice gives (+0x198), its look (1, 0x3FBB13B1, 0x3F4CCCCD), the choice given to
// it (0x6A22A0), and it sized 16 by 16 from where it is.
static volatile long g_swatch_buttons;
static Window *__fastcall swatch_button_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *set, uint32_t which) {
    g_swatch_buttons++;
    const uint32_t own_scope = 0x130a8cc;
    make_as(0x6a2620, self, own_scope, scope, name, 0u, 0x18001u);
    call<void, uint32_t>(0xcd2b30, &self->at(0x164), game(0x10ec9e8));
    self->at(0x170) = which;
    self->at(0) = 0xf74178, self->at(4) = 0xf74164, self->at(0xd4) = 0xf74150, self->at(0xdc) = 0xf7414c, self->at(0x164) = 0xf74144;
    self->at(0x16c) = (uint32_t)(uintptr_t)set;
    uint32_t *const choice = &self->at(0x174);
    call<void, uint32_t, uint32_t>(0x63da80, choice, 0, set[which + 0xc0]);
    choice[0] = 0xf74124, choice[0x28 / 4] = (uint32_t)(uintptr_t)self;
    listen_once(scope, own_scope, 0x1400128, 0x164);
    call<void, uint32_t, uint32_t>(0x67b800, self, game(0x12fab34), 0);
    uint8_t *const of = (uint8_t *)(uintptr_t)self->at(0x16c);
    const uint32_t *const pictures = own<const uint32_t *, uint32_t>(of, 0x28, self->at(0x170));
    call<void, uint32_t>(0x63d4b0, choice, ((const uint8_t *)(uintptr_t)self->at(0x16c))[self->at(0x170) + 0xc0]);
    call<void, uint32_t, uint32_t>(0x67b3c0, self, pictures[self->at(0x198)], 0);
    call<void, uint32_t>(0x67a7a0, self, 1);
    call<void, uint32_t>(0x67a8c0, self, 0x3fbb13b1);
    call<void, uint32_t>(0x67a8a0, self, 0x3f4ccccd);
    call<void, uint32_t *>(0x6a22a0, self, choice);
    float sides[4] = {number(self, 0x7c), number(self, 0x80), kept((Exact)number(self, 0x7c) + 16.0f), kept((Exact)number(self, 0x80) + 16.0f)};
    call<void, float *>(0x6afaf0, self, sides);
    return self;
}
static const uint8_t swatch_button_original[] = {0x6a, 0xff, 0x68, 0x18, 0xa1, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SwatchButton::Build", 0x7ef5e0, swatch_button_original, &swatch_button_build, &g_swatch_buttons);

// ---- ParkThingButton::Build(this, scope, name, thing, value) (0xAC4EF0): a round button for one of the park's things ----------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a button (0x67BE80, no action, look 7) with its full name in its scope (its
// kind's own at 0x13CE400; that scope is not marked as known). The value (+0x13C) and a reference to the thing that keeps the thing as
// its own kind (+0x140, the kind 0xF911C4: found already). Its icon the thing's picture (+0xC0's +8) when it has one; its tooltip the
// thing's name (its +0x40's call 8); its colours the game's two (0x12FDEF4, 0x12FC0C4); and it is greyed (0x67A580) when the value
// gives the thing itself (0xA85490).
static volatile long g_park_thing_buttons;
static Window *__fastcall park_thing_button_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *thing, uint32_t value) {
    g_park_thing_buttons++;
    make_as(0x67be80, self, 0x13ce400, scope, name, 0u, 7u);
    self->at(0x13c) = value;
    self->at(0) = 0xf936b0, self->at(4) = 0xf9369c, self->at(0xd4) = 0xf93688, self->at(0xdc) = 0xf93684;
    KindReference *const ref = (KindReference *)&self->at(0x140);
    ref->to.calls = 0xf26ae0, ref->to.owner = &ref->to;
    refer(&ref->to, call<uint8_t *>(0x805700, thing));
    ref->to.calls = 0xf911c4, ref->as_kind = thing, ref->looked = 1;
    {
        const uint8_t *const art = *(const uint8_t *const *)((uint8_t *)ref->as_kind + 0xc0);
        if (const uint32_t picture = art ? *(const uint32_t *)(art + 8) : 0) {
            call<void, uint32_t, uint32_t>(0x67b3c0, self, picture, 0);
            call<void, uint32_t>(0x67a7a0, self, 1);
        }
    }
    {
        Text called;
        void *const naming = (uint8_t *)ref->as_kind + 0x40;
        call<void, const Text *>(0x6ae070, self, own<const Text *, Text *>(naming, 8, &called));
    }
    const uint32_t lit = game(0x12fdef4), plain = game(0x12fc0c4);
    call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, self, lit, lit, plain, plain, plain, lit, 1);
    if (call<void *>(0xa85490, (void *)(uintptr_t)value) == thing) call<void, uint32_t>(0x67a580, self, 1);
    return self;
}
static const uint8_t park_thing_button_original[] = {0x6a, 0xff, 0x68, 0x9a, 0x8c, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ParkThingButton::Build", 0xac4ef0, park_thing_button_original, &park_thing_button_build, &g_park_thing_buttons);

// ---- ValueRows::Build(this, scope, name) (0x6BA6E0): a column of the 25 rows of the game's values that may be shown ----------------------
// thiscall, ret 8, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x1305DD4),
// with room for 25 rows (+0xD4, 0xBCDFD0; +0xD8 the count). For each value (its text from 0x6B9A90): a row (0x6AB4E0, look 0x14) when it
// has a text and is not hidden, else none. A value is shown when 0x6BA070 says so; else hidden when the person (0x1305DD8, or 0x6C1DA0)
// has +0x84 set or 0x6B9BA0 says no. The rows go one under the other from the top: each the game's row height (0x1302BD8) and 2 apart,
// as wide and tall as its own call 0x20 gives.
static volatile long g_value_rows;
static Window *__fastcall value_rows_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_value_rows++;
    const uint32_t own_scope = 0x1305dd4;
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf61ae0, self->at(4) = 0xf61acc, self->at(0xd4) = 0, self->at(0xd8) = 0;
    if (!scope) registered_now(own_scope);
    const Exact apart = (Exact)*(const float *)(uintptr_t)0x1302bd8 + 2.0f;
    const float step = kept(-apart), top = kept((apart < 0 ? -apart : apart) * 24.0f);
    Window **const rows = ((Window **(__cdecl *)(uint32_t))0xbcdfd0)(0x64);
    self->at(0xd4) = (uint32_t)(uintptr_t)rows, self->at(0xd8) = 25;
    const uint8_t *const person = game(0x1305dd8) ? (const uint8_t *)(uintptr_t)game(0x1305dd8) : ((const uint8_t *(__cdecl *)())0x6c1da0)();
    int32_t shown = 0;
    for (int32_t k = 0; k < 25; k++) {
        const uint32_t text = ((uint32_t(__fastcall *)(int32_t))0x6b9a90)(k);
        const bool hidden = !((uint8_t(__fastcall *)(int32_t))0x6ba070)(k) &&
                            (*(const uint32_t *)(person + 0x84) || !((uint8_t(__fastcall *)(int32_t))0x6b9ba0)(k));
        if (!text || hidden) {
            rows[k] = nullptr;
            continue;
        }
        void *const p = memory(0x130);
        rows[k] = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x6ab4e0, p, 0, 0, text, 0x14) : nullptr;
        const float y = kept((Exact)shown * step + top);
        uint32_t room[2];
        const float *const size = own<const float *, uint32_t *>(rows[k], 0x20, room);
        float sides[4] = {0.0f, y, size[0], kept((Exact)y + size[1])};
        call<void, uint32_t, Window *, float *>(0x6b1640, rows[k], 6, self, sides);
        shown++;
    }
    return self;
}
static const uint8_t value_rows_original[] = {0x6a, 0xff, 0x68, 0x8d, 0xf6, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ValueRows::Build", 0x6ba6e0, value_rows_original, &value_rows_build, &g_value_rows);

// ---- ScreenWidePanel::Build(this, scope, name, button, of) (0x9A80A0): a panel across the screen holding one part, shown at once ----------
// thiscall, ret 0x10, gives this: its constructor. Made as a panel (0x63B780, given the button) with its full name in its scope (its
// kind's own at 0x13413F4); its part (+0xD8, 0x9A0B90). The part given what `of` gives (0x9A7D90, 0x9A4AD0) and told 1 (0x99BC20). The
// panel then as wide as the screen (0x12F83F0's +0x7C) less its own +0x8C, what 0x6AD560 gives and 10, as tall as the part; the part in
// it from 20 across, as wide and tall as it. Then the window manager (made if need be) told 2 (0x6595D0).
static volatile long g_screen_wide_panels;
static Window *__fastcall screen_wide_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t button, void *of) {
    g_screen_wide_panels++;
    const uint32_t own_scope = 0x13413f4;
    make_as(0x63b780, self, own_scope, scope, name, button);
    self->at(0) = 0xf81e50, self->at(4) = 0xf81e38;
    const Parts part = {self};
    {
        void *const p = memory(0x1c0);
        part(0xd8) = p ? call<Window *, uint32_t, uint32_t>(0x9a0b90, p, 0, 0) : nullptr;
    }
    if (!scope) registered_now(own_scope);
    call<void, uint32_t>(0x9a4ad0, part(0xd8), call<uint32_t>(0x9a7d90, of));
    call<void, uint32_t>(0x99bc20, part(0xd8), 1);
    uint32_t room[2];
    const float tall = own<const float *, uint32_t *>(part(0xd8), 0x20, room)[1];
    const float *const screen = (const float *)((uint8_t *)(uintptr_t)game(0x12f83f0) + 0x7c);
    const float beside = number(self, 0x8c);
    uint32_t more_room[4];
    const float *const more = call<const float *, uint32_t *>(0x6ad560, self, more_room);
    const Exact wide = ((Exact)screen[2] - screen[0]) - ((Exact)beside + more[0]) - 10.0f;
    {
        const float y = number(self, 0x80);
        float sides[4] = {number(self, 0x7c), y, kept((Exact)number(self, 0x7c) + wide), kept((Exact)y + tall)};
        call<void, float *>(0x6afaf0, self, sides);
    }
    {
        float sides[4] = {20.0f, 0.0f, kept(((Exact)number(self, 0x84) - number(self, 0x7c)) - 20.0f + 20.0f),
                          kept((Exact)number(self, 0x88) - number(self, 0x80))};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0xd8), 6, self, sides);
    }
    call<void, uint32_t>(0x6595d0, manager(), 2);
    return self;
}
static const uint8_t screen_wide_panel_original[] = {0x6a, 0xff, 0x68, 0x6a, 0x0f, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ScreenWidePanel::Build", 0x9a80a0, screen_wide_panel_original, &screen_wide_panel_build, &g_screen_wide_panels);

// ---- RideNameDialog::Build(this, scope, name, ride) (0x6FF880): a dialog of a ride with its heading and a body named for it ----------------
// thiscall, ret 0xC, gives this: its constructor. Made as a dialog (0x644170, its place the game's 0x1300320) with its full name in its
// scope (its kind's own at 0x1306160). Its heading (+0x154): a plain window with its kind's own name (0x1306164, that scope then marked
// known), the ride (+0xD4), nothing yet (+0xD8), and what the ride keeps (0x6F23B0) given to it (0x6FEF60). Its body (+0x158, 0x6FF630)
// made with this as its owner and the ride's name (0x6F2410, handed over); the ride (+0x15C). The body put on it (4), the heading (6).
static volatile long g_ride_name_dialogs;
static Window *__fastcall ride_name_dialog_build(Window *self, void *, EditorScope *scope, Text *name, void *ride) {
    g_ride_name_dialogs++;
    const uint32_t own_scope = 0x1306160;
    const Parts part = {self};
    make_as(0x644170, self, own_scope, scope, name, 0x1300320u);
    self->at(0) = 0xf681a8, self->at(4) = 0xf68190, self->at(0xd4) = 0xf6818c, self->at(0xe8) = 0xf68178, self->at(0xf0) = 0xf6814c;
    Window *heading = (Window *)memory(0xdc);
    if (heading) {
        {
            Text full;
            const Text *const named = call<const Text *, uint32_t>(0x41c740, &full, game(0x1306164));
            call<void, uint32_t, const Text *>(0x6af7e0, heading, game(0x1306164), named);
        }
        heading->at(0xd4) = (uint32_t)(uintptr_t)ride;
        heading->at(0) = 0xf68058, heading->at(4) = 0xf68044, heading->at(0xd8) = 0;
        registered_now(0x1306164);
        call<void, uint32_t>(0x6fef60, heading, call<uint32_t>(0x6f23b0, (void *)(uintptr_t)heading->at(0xd4)));
    }
    part(0x154) = heading;
    {
        void *const p = memory(0x11c);
        if (p) {
            uint32_t called = 0;
            call<void, uint32_t *>(0x6f2410, ride, &called);
            part(0x158) = call<Window *, uint32_t, uint32_t, Window *, uint32_t>(0x6ff630, p, 0, 0, self, called);
        } else
            part(0x158) = nullptr;
    }
    self->at(0x15c) = (uint32_t)(uintptr_t)ride;
    if (!scope) registered_now(own_scope);
    part.add(0x158, 4);
    part.add(0x154, 6);
    return self;
}
static const uint8_t ride_name_dialog_original[] = {0x6a, 0xff, 0x68, 0xab, 0x8c, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("RideNameDialog::Build", 0x6ff880, ride_name_dialog_original, &ride_name_dialog_build, &g_ride_name_dialogs);

// ---- ListedPicture::Build(this, scope, name, list, a, b, frame) (0x6A98F0): a picture kept in a list, in a frame, with a mark ------------
// thiscall, ret 0x18, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x1305CC0);
// the list (+0xD4) and the frame (+0xD8). Its picture (+0xDC: the game's 0x130175C) and its mark (+0xE0: the picture named 0xF5FE28, 1),
// a and b (+0xE4, +0xE8), set (+0xEC) and this its own (+0xF8). It joins the list's +0x14 (its node +0xF0) and the frame is told of it
// (+0xD4); when the frame says so (+0xD8) the picture is given 0xFF56ABE4 (0x6AD0B0). The picture is put on it, the frame on the picture,
// and the picture's +0x94 bits 3 and 4 cleared.
static volatile long g_listed_pictures;
static Window *__fastcall listed_picture_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *list, uint32_t a, uint32_t b,
                                               Window *frame) {
    g_listed_pictures++;
    const uint32_t own_scope = 0x1305cc0;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf5fe50, self->at(4) = 0xf5fe38, self->at(0xd4) = (uint32_t)(uintptr_t)list;
    part(0xd8) = frame;
    part(0xdc) = made(0xd4, 0x69a280, 0x130175cu, 0u);
    part(0xe0) = new_picture(0xf5fe28, 1);
    self->at(0xe4) = a, self->at(0xe8) = b;
    *(uint8_t *)&self->at(0xec) = 1;
    self->at(0xf8) = (uint32_t)(uintptr_t)self;
    if (!scope) registered_now(own_scope);
    join((Link *)&self->at(0xf0), *(Link **)((uint8_t *)(uintptr_t)self->at(0xd4) + 0x14));
    part(0xd8)->at(0xd4) = (uint32_t)(uintptr_t)self;
    if (*(const uint8_t *)&part(0xd8)->at(0xd8)) call<void, uint32_t>(0x6ad0b0, part(0xdc), 0xff56abe4);
    add_to(part(0xdc), self);
    add_to(part(0xd8), part(0xdc));
    part(0xdc)->at(0x94) &= ~0x18u;
    return self;
}
static const uint8_t listed_picture_original[] = {0x6a, 0xff, 0x68, 0x33, 0xdc, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ListedPicture::Build", 0x6a98f0, listed_picture_original, &listed_picture_build, &g_listed_pictures);

// ---- TabbedDialog::Build (two copies: 0xACCE20 and 0xAE8E00): a dialog of the game's with its title text and a list kept -----------------
// thiscall(this, scope, name, a, b, which, c), ret 0x18, gives this: its constructor. Its title made from the copy's own text first; then
// made as a dialog (0x6A9260) with its full name in its scope (each copy's kind's own), given a with its low byte whether `which` is 1, a,
// the title and c. What it keeps (+0x2E8, 0x800250), b (+0x2F8) and which (+0x2FC); its bar (+0x300, 0x6A5E20: 0, 1, 0) and an empty
// text (+0x398). The tables are each copy's own.
namespace {
struct TabbedDialogKind {
    uint32_t scope, title, calls[8];
};
Window *tabbed_dialog_build(const TabbedDialogKind &kind, Window *self, EditorScope *scope, Text *name, uint32_t a, uint32_t b, uint32_t which,
                            uint32_t c) {
    {
        const Text title(wide_text(name_at(kind.title)));
        make_as(0x6a9260, self, kind.scope, scope, name, (a & 0xffffff00u) | (which == 1), a, &title, c);
    }
    call<void>(0x800250, &self->at(0x2e8));
    static const uint16_t at[8] = {0, 4, 0xd4, 0xe8, 0xf0, 0x154, 0x158, 0x2e8};
    for (int k = 0; k < 8; k++) self->at(at[k]) = kind.calls[k];
    self->at(0x2f8) = b, self->at(0x2fc) = which;
    call<void, uint32_t, uint32_t, uint32_t>(0x6a5e20, &self->at(0x300), 0, 1, 0);
    self->at(0x398) = (uint32_t)(uintptr_t)no_wide_text();
    if (!scope) registered_now(kind.scope);
    return self;
}
}   // namespace
static volatile long g_tabbed_dialogs;
static Window *__fastcall tabbed_dialog_acce20(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint32_t b, uint32_t which, uint32_t c) {
    g_tabbed_dialogs++;
    static const TabbedDialogKind kind = {0x13ce4d4, 0xf82c2c, {0xf945a0, 0xf9458c, 0xf94588, 0xf94574, 0xf94548, 0xf94544, 0xf9453c, 0xf94534}};
    return tabbed_dialog_build(kind, self, scope, name, a, b, which, c);
}
static Window *__fastcall tabbed_dialog_ae8e00(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint32_t b, uint32_t which, uint32_t c) {
    g_tabbed_dialogs++;
    static const TabbedDialogKind kind = {0x13ce5a4, 0xf82c1c, {0xf95c80, 0xf95c68, 0xf95c64, 0xf95c50, 0xf95c24, 0xf95c20, 0xf95c18, 0xf95c10}};
    return tabbed_dialog_build(kind, self, scope, name, a, b, which, c);
}
static const uint8_t tabbed_dialog_acce20_original[] = {0x6a, 0xff, 0x68, 0x13, 0x9a, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t tabbed_dialog_ae8e00_original[] = {0x6a, 0xff, 0x68, 0x13, 0xc8, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TabbedDialog::Build", 0xacce20, tabbed_dialog_acce20_original, &tabbed_dialog_acce20, &g_tabbed_dialogs);
REWRITE("TabbedDialog::Build", 0xae8e00, tabbed_dialog_ae8e00_original, &tabbed_dialog_ae8e00, &g_tabbed_dialogs);
