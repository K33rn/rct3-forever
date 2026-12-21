// Hand-written batch 9y: more windows of the game's own, each built from its parts. Written from what each function does (see
// docs/notes/rewritten.md); the equivalence test checks each against the game's own.
#include "window_pages.h"
#include "in_place_call.h"


// ---- AnimalKindCard::Build(this, scope, name, animal, place, which) (0xAFE510): the window telling about a wild animal ----------------------------
// thiscall, ret 0x14, gives this: its constructor. Made (0x675BE0) with its full name in its scope (its kind's own at 0x13CE674), the animal
// and where it is; the animal looked after (+0x158) and which of its kinds (+0x174: one of four, the animal's own kind's +0x18 to +0x24)
// this tells of. Its texts: what it is worth (+0x144), its name (+0xD8: with "(Rescued)" when the scenario rescues animals), its rarity
// (+0x148: named, with the number when 0x1103B9C asks), and its picture (+0xD4), when it has one.
static volatile long g_animal_kind_cards;
static Window *__fastcall animal_kind_card_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *animal, uint32_t place,
                                            uint32_t which) {
    g_animal_kind_cards++;
    const uint32_t own_scope = 0x13ce674;
    make_as(0x675be0, self, own_scope, scope, name, animal, place);
    self->at(0) = 0xf969e8, self->at(4) = 0xf969d4, self->at(0x108) = 0xf969d0, self->at(0x118) = 0xf969c8;
    {
        uint32_t *const looked = &self->at(0x158);
        in_place::reference_to(looked, animal);
        looked[0] = 0xf96b08, looked[5] = (uint32_t)(uintptr_t)animal, ((uint8_t *)looked)[0x18] = 1;
    }
    self->at(0x174) = which;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    const uint8_t *const kinds = *(const uint8_t **)(animal + 0x54);
    const uint8_t *const kind = *(const uint8_t **)(kinds + (which < 3 ? 0x18 + 4 * which : 0x24));
    Text worth;
    ((void(__fastcall *)(Text *, uint32_t, uint32_t))0x6be770)(&worth, *(const uint32_t *)(kind + 0x14), 0);
    change_text(*(Window **)&self->at(0x144), 0x114, worth);
    Text called(wide_or_none(*(const uint16_t *const *)(kind + 0x1c)));
    const uint8_t *const scenario = game(0x1306194) ? (const uint8_t *)(uintptr_t)game(0x1306194) : ((const uint8_t *(__cdecl *)())0x708520)();
    if (scenario[0x18a]) {
        const Text closing(wide_text(name_at(0xf26490)));
        const NamedText rescued(0xf96b28);
        const Text opening(wide_text(name_at(0xf3a648)));
        Text before, whole;
        const Text *const with = call<const Text *, Text *, const uint16_t *>(0x4420e0, (void *)&opening, &before, rescued.chars());
        append(called, *call<const Text *, Text *, const Text *>(0x403bb0, (void *)with, &whole, &closing));
    }
    change_text(*(Window **)&self->at(0xd8), 0x114, called);
    const uint32_t rarity = *(const uint32_t *)(kind + 0x18);
    Text rare;
    {
        const Text space(wide_text(name_at(0xf28e54)));
        const NamedText named(0xf96b14);
        ((void(__fastcall *)(Text *, const uint16_t *, const Text *))0x442120)(&rare, named.chars(), &space);
    }
    {
        Text number;
        append(rare, *call<const Text *, uint32_t>(0xb37de0, &number, rarity));
    }
    if (game(0x1103b9c)) {
        char written[0x40];
        float value;
        memcpy(&value, &rarity, 4);
        ((int(__cdecl *)(char *, const char *, double))0xddcdb5)(written, name_at(0xf96b0c), value);
        append_bytes(rare, (const unsigned char *)written);
    }
    change_text(*(Window **)&self->at(0x148), 0x114, rare);
    if (const uint32_t picture = *(const uint32_t *)(kind + 0x30)) call<void, uint32_t, uint32_t>(0x6b01e0, *(Window **)&self->at(0xd4), picture, 0);
    ((uint8_t *)(uintptr_t)game(0x1103b6c))[0x66a] = 1;
    return self;
}
static const uint8_t animal_kind_card_original[] = {0x6a, 0xff, 0x68, 0x7e, 0xe6, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AnimalKindCard::Build", 0xafe510, animal_kind_card_original, &animal_kind_card_build, &g_animal_kind_cards);

// ---- PropSizeFilter::Build(this, scope, name, on, of) (0xBAC0F0): the scenery tool's buttons for small, medium and large props ----------------
// thiscall, ret 0x10, gives this: its constructor. Made (0x63B780) with its full name in its scope (its kind's own at 0x13D0644); its view
// (+0xDC, 0xBAB740) of what it is of (+0xE0); a reference to nothing yet (+0xE4); told by the object at 0x12F4B1C (as 0x10F2AD0 = 3)
// through its listener (+0xD8). Its three tick buttons (+0x100, as many as +0x104 says), each named for its size, its picture and its
// tooltip the filter's own for that name, coloured, and set 45 apart from 20 across; the window 168 wide.
static volatile long g_prop_size_filters;
static Window *__fastcall prop_size_filter_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint32_t of) {
    g_prop_size_filters++;
    const uint32_t own_scope = 0x13d0644;
    make_as(0x63b780, self, own_scope, scope, name, on);
    self->at(0xd8) = 0xf3a074;
    self->at(0) = 0xf9da50, self->at(4) = 0xf9da38, self->at(0xd8) = 0xf9da34;
    void *const view_memory = memory(0x1e0);
    Window *const view = view_memory ? call<Window *, uint32_t, uint32_t, uint32_t>(0xbab740, view_memory, 0, 0, of) : nullptr;
    self->at(0xe0) = of, self->at(0xdc) = (uint32_t)(uintptr_t)view;
    {
        Reference *const nothing = (Reference *)&self->at(0xe4);
        refer(nothing, ((uint8_t * (__cdecl *)())0x805750)());
        nothing->calls = 0xf30b38;
        self->at(0xf8) = 0, ((uint8_t *)self)[0xfc] = 1;
    }
    self->at(0x100) = 0, self->at(0x104) = 0;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    *(uint32_t *)(uintptr_t)0x10f2ad0 = 3;
    call<void, void *>(0x4a1950, (void *)(uintptr_t)game(0x12f4b1c), &self->at(0xd8));
    if (const uint32_t had = self->at(0x100)) ((void(__cdecl *)(uint32_t))0xbce010)(had), self->at(0x100) = 0;
    self->at(0x100) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(0xc);
    self->at(0x104) = 3;
    static const uint32_t sizes[3] = {0xf77938, 0xf7792c, 0xf77920};
    for (int32_t k = 0; k < (int32_t)self->at(0x104); k++) {
        Text size(no_wide_text());
        if (k < 3) {
            let_go(size.block);
            size.block = wide_text(name_at(sizes[k]));
        }
        Window **const buttons = (Window **)(uintptr_t)self->at(0x100);
        Window *button = nullptr;
        if (void *const p = memory(0x13c)) {
            Text full;
            const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &size, self, game(own_scope));
            button = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, named, 0x11, 0xf);
        }
        buttons[k] = button;
        {
            const Text start(wide_text(name_at(0xf9db64)));
            Text whole;
            const Narrow picture_name(*call<const Text *, Text *, const Text *>(0x403bb0, (void *)&start, &whole, &size));
            uint32_t room[16];
            const void *const picture = call<const void *, const Text *, uint32_t, uint32_t>(0x41cab0, room, &picture_name, 0x1303cfc, 1);
            call<void, const void *, uint32_t>(0x67b4b0, buttons[k], picture, 0);
            call<void>(0xbd1880, room);
        }
        {
            const Text start(wide_text(name_at(0xf9db48)));
            Text whole;
            const Narrow help_name(*call<const Text *, Text *, const Text *>(0x403bb0, (void *)&start, &whole, &size));
            uint32_t room[16];
            const uint32_t *const found = call<const uint32_t *, const Text *, uint32_t, uint32_t>(0x410c90, room, &help_name, 0x1303cfc, 1);
            call<void, const uint32_t *>(0xbd14e0, (uint8_t *)buttons[k] + 0x9c, found);
            call<void>(0xbd1880, room);
        }
        call<void, uint32_t>(0x67a7a0, buttons[k], 1);
        const uint32_t dark = game(0x12fdef4), light = game(0x12fc0c4);
        call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, buttons[k], dark, dark, light, light, light, dark, 1);
        Window *const b = buttons[k];
        const Exact across = (Exact)k * 45.0f + 20.0f;
        const Exact tall = (Exact)*(float *)&b->at(0x88) - *(float *)&b->at(0x80);
        const Exact wide = (Exact)*(float *)&b->at(0x84) - *(float *)&b->at(0x7c);
        float place[4] = {(float)across, 50.0f, (float)(wide + across), (float)(tall + 50.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, b, 6, self, place);
    }
    {
        const float left = *(float *)&self->at(0x7c), top = *(float *)&self->at(0x80);
        const Exact tall = (Exact)*(float *)&self->at(0x88) - *(float *)&self->at(0x80);
        float place[4] = {left, top, (float)((Exact)left + 168.0f), (float)(tall + top)};
        call<void, float *>(0x6afaf0, self, place);
    }
    return self;
}
static const uint8_t prop_size_filter_original[] = {0x6a, 0xff, 0x68, 0x3e, 0xbe, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PropSizeFilter::Build", 0xbac0f0, prop_size_filter_original, &prop_size_filter_build, &g_prop_size_filters);

// ---- AnimalNameBar::Build(this, scope, name, on, animal) (0xB91C00): the bar with an animal's name, to change it, look at it or delete it ----
// thiscall, ret 0x10, gives this: its constructor. Made (0x63B780) with its full name in its scope (its kind's own at 0x13D01F8), its listener
// (+0xD8) its own; the animal (+0x100); a text (+0x104), the "Camera" (+0x108) and "Delete" (+0x10C) buttons and the "Name" box (+0x110),
// each named in it; the name it shows (+0xFC: the animal's, which the box is told is where it is kept) and its own empty text (+0x114).
// Delete and Camera are coloured and given their pictures and tooltips; each part put at its own place, and the window made as wide as
// the text (or 110, when it is shorter) and 30 more.
static volatile long g_animal_name_bars;
namespace {
// a button (0x67BE80) named in the window: the name of the game's given, its full name in the window's scope
Window *named_button(Window *self, uint32_t own_scope, uint32_t name, uint32_t kind, uint32_t how) {
    void *const p = memory(0x13c);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(name)));
    Text full;
    const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
    return call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, named, kind, how);
}
// a button's colours, how it is drawn, its picture and its font
void dressed(Window *button, uint32_t picture, uint32_t how) {
    call<void, uint32_t>(0x67a8c0, button, 0x3fbb13b1);
    call<void, uint32_t>(0x67a8a0, button, 0x3f2f286c);
    call<void, uint32_t>(0x67a7a0, button, 1);
    if (picture) call<void, uint32_t, uint32_t>(0x67b4b0, button, picture, how);
}
void placed(Window *part, Window *in, float left, float top, float right, float bottom) {
    float place[4] = {left, top, right, bottom};
    call<void, uint32_t, Window *, float *>(0x6b1640, part, 6, in, place);
}
float edge(Window *w, uint32_t at) { return *(float *)&w->at(at); }
}   // namespace
static Window *__fastcall animal_name_bar_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *animal) {
    g_animal_name_bars++;
    const uint32_t own_scope = 0x13d01f8;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x63b780, self, own_scope, scope, name, on);
    call<void, Window *>(0x6af6c0, &self->at(0xd8), self);
    self->at(0) = 0xf9c658, self->at(4) = 0xf9c644, self->at(0xd8) = 0xf9c618;
    *(TextBlock **)&self->at(0xfc) = no_wide_text();
    self->at(0x100) = (uint32_t)(uintptr_t)animal;
    {
        void *const p = memory(0x118);
        part(0x104) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x210) : nullptr;
    }
    part(0x108) = named_button(self, own_scope, 0xf3130c, 0x11, 0x100);
    part(0x10c) = named_button(self, own_scope, 0xf343f0, 0x11, 0x100);
    if (void *const p = memory(0x220)) {
        const Text text(wide_text(name_at(0xf2a894)));
        Text full;
        const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
        part(0x110) = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x6846f0, p, 0, named, game(0xf516dc), 0x50);
    } else part(0x110) = nullptr;
    *(TextBlock **)&self->at(0x114) = no_wide_text();
    listen_once(scope, own_scope, 0x1305d04, 0xd8);
    Window *const remove = part(0x10c);
    dressed(remove, 0x13003e4, 1);
    call<void, uint32_t, uint32_t>(0x67b800, remove, game(0x13038dc), 1);
    says(remove, 0x1302188);
    {
        const Exact tall = (Exact)edge(remove, 0x88) - edge(remove, 0x80), wide = (Exact)edge(remove, 0x84) - edge(remove, 0x7c);
        placed(remove, self, 20.0f, 8.0f, (float)(wide + 20.0f), (float)(tall + 8.0f));
    }
    placed(part(0x104), self, 20.0f, 46.0f, 220.0f, 66.0f);
    change_text(self, 0xfc, *call<const Text *>(0xb87790, animal));
    part(0x110)->at(0x124) = (uint32_t)(uintptr_t)&self->at(0xfc);
    {
        void *const p = memory(0x20);
        self->at(0xf8) = p ? (uint32_t)(uintptr_t)call<void *, Window *, uint32_t *>(0x6af710, p, part(0x110), &self->at(0xd8)) : 0;
    }
    placed(part(0x110), self, 20.0f, 74.0f, 200.0f, 94.0f);
    Window *const camera = part(0x108);
    dressed(camera, 0, 0);
    {
        const NamedPicture picture(0xf340b4);
        call<void, uint32_t, uint32_t>(0x67b4b0, camera, (uint32_t)(uintptr_t)picture.found, 1);
    }
    call<void, uint32_t, uint32_t>(0x67b800, camera, game(0x13038dc), 1);
    says(camera, 0x12fd8e8);
    {
        const Exact wide = (Exact)edge(camera, 0x84) - edge(camera, 0x7c), tall = (Exact)edge(camera, 0x88) - edge(camera, 0x80);
        placed(camera, self, 74.0f, 8.0f, (float)(wide + 74.0f), (float)(tall + 8.0f));
    }
    const float text_right = edge(part(0x104), 0x84);
    const float widest = !(110.0f >= text_right) ? text_right : 110.0f;
    {
        const float left = edge(self, 0x7c), top = edge(self, 0x80);
        const Exact tall = (Exact)edge(self, 0x88) - edge(self, 0x80);
        float place[4] = {left, top, (float)((Exact)left + widest + 30.0f), (float)(tall + top)};
        call<void, float *>(0x6afaf0, self, place);
    }
    *(uint32_t *)(uintptr_t)0x10f2acc = 1;
    return self;
}
static const uint8_t animal_name_bar_original[] = {0x6a, 0xff, 0x68, 0x9c, 0x99, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AnimalNameBar::Build", 0xb91c00, animal_name_bar_original, &animal_name_bar_build, &g_animal_name_bars);

// ---- StallItemsWindow::Build(this, scope, name, stall) (0xA38FD0): the window of what a stall sells -----------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made (0x6AF7E0) with its full name in its scope (its kind's own at 0x13428A4); its
// colour (+0xD4) the game's own; its listeners (+0xDC, +0xE4, +0xF4, +0xF8 its own, +0x118); the stall (+0x11C) and whether it is synchronised
// with the others of its kind (+0x124, its +0x238). Its parts, each named in it and put in it: the tick box for that (+0x120, labelled),
// the scroll area (+0x128), the trash can (+0x140: its picture and tooltip, 16 square); and, when the stall's kind has no list of its own
// (its +0x1C8's +4), the list of stalls (+0x174, told of by +0x178) filled. Then laid out (0xA371A0, 0xA38AE0).
namespace {
template <class... A> Window *named_part(Window *self, uint32_t own_scope, uint32_t size, uint32_t name, uint32_t maker, A... a) {
    void *const p = memory(size);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(name)));
    Text full;
    const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
    return call<Window *, uint32_t, const Text *, A...>(maker, p, 0, named, a...);
}
}   // namespace
static volatile long g_stall_items_windows;
static Window *__fastcall stall_items_window_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *stall) {
    g_stall_items_windows++;
    const uint32_t own_scope = 0x13428a4;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    name_window(self, own_scope, scope, name);
    call<void, uint32_t>(0xcd2b30, &self->at(0xd4), game(0x10ec9e8));
    self->at(0xdc) = 0xf270f4, self->at(0xe0) = 0;
    self->at(0xe4) = 0xf3cf10, self->at(0xf0) = (uint32_t)(uintptr_t)&self->at(0xe4), self->at(0xe8) = 0, self->at(0xec) = 0;
    self->at(0xf4) = 0xf3a074;
    call<void, Window *>(0x6af6c0, &self->at(0xf8), self);
    self->at(0x118) = 0xf31470;
    self->at(0xe4) = 0xf89d3c, self->at(0xd4) = 0xf89d58, self->at(0) = 0xf89d78, self->at(4) = 0xf89d60, self->at(0xdc) = 0xf89d44;
    self->at(0xf4) = 0xf89d38, self->at(0xf8) = 0xf89d0c, self->at(0x118) = 0xf89d00;
    self->at(0x11c) = (uint32_t)(uintptr_t)stall;
    self->at(0x124) = stall[0x238];
    for (uint32_t at = 0x12c; at <= 0x13c; at += 4) self->at(at) = 0;
    {   // a list, empty, its end at +0x158
        uint32_t *const list = &self->at(0x14c);
        list[2] = 0, list[5] = 0, list[1] = 0, list[0] = (uint32_t)(uintptr_t)&list[3], list[4] = (uint32_t)(uintptr_t)list, list[3] = 0;
    }
    self->at(0x164) = 0, self->at(0x168) = 0;
    for (uint32_t at = 0x16c; at <= 0x178; at += 4) self->at(at) = 0;
    listen_once(scope, own_scope, 0x1305c0c, 0x118);
    part(0x120) = named_part(self, own_scope, 0x144, 0xf3cff8, 0x6abd90);
    {
        const NamedText named(0xf8965c);
        const Text label(wide_or_none(named.chars()));
        call<void, const Text *>(0x67b4f0, part(0x120), &label);
    }
    call<void, uint32_t *, uint32_t>(0x6abd60, part(0x120), &self->at(0x124), 1);
    call<void, uint32_t, Window *>(0x6b1330, part(0x120), 6, self);
    part(0x128) = named_part(self, own_scope, 0x16c, 0xf50060, 0x6a43e0, 0u);
    call<void, uint32_t, Window *>(0x6b1330, part(0x128), 6, self);
    part(0x140) = named_part(self, own_scope, 0xd4, 0xf89e88, 0x6af7e0);
    Window *const trash = part(0x140);
    call<void, uint32_t, uint32_t>(0x6b0230, trash, 0x12fb8dc, 0);
    {
        const NamedText tip(0xf89e6c);
        call<void, const uint32_t *>(0xbd14e0, (uint8_t *)trash + 0x9c, tip.found);
    }
    call<void, uint32_t, Window *>(0x6b1330, trash, 6, self);
    {
        const float left = *(float *)&trash->at(0x7c), top = *(float *)&trash->at(0x80);
        float place[4] = {left, top, left + 16.0f, top + 16.0f};
        call<void, float *>(0x6afaf0, trash, place);
    }
    if (!*(const uint32_t *)(*(const uint8_t **)(stall + 0x1c8) + 4)) {
        part(0x174) = named_part(self, own_scope, 0x578, 0xf6599c, 0x69f710);
        void *const p = memory(0x20);
        self->at(0x178) = p ? (uint32_t)(uintptr_t)call<void *, uint8_t *, uint32_t *>(0x6af710, p, (uint8_t *)part(0x174) + 0x104, &self->at(0xf8)) : 0;
        call<void>(0xa37610, self);
        call<void, uint32_t, Window *>(0x6b1330, part(0x174), 6, self);
    }
    call<void>(0xa371a0, self);
    call<void>(0xa38ae0, self);
    return self;
}
static const uint8_t stall_items_window_original[] = {0x6a, 0xff, 0x68, 0xb2, 0xde, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StallItemsWindow::Build", 0xa38fd0, stall_items_window_original, &stall_items_window_build, &g_stall_items_windows);

// ---- ParkSummaryPanel::Build(this, scope, name, on, guests) (0x64C060): the panel of the park's figures over its curved background -----------
// thiscall, ret 0x10, gives this: its constructor. Made (0x63B780) with its full name in its scope (its kind's own at 0x12F8050); its
// colour (+0xD8). Its parts: the background (+0xE0: the "BackgroundCurved" picture, in the scope at 0x1306A88), a corner (+0xE4, in the
// one at 0x12F8144), four titles (+0xE8, +0xF0, +0xFC, +0x108: texts kept by the game), two blanks (+0xEC, +0xF4), two pictures (+0xF8,
// +0x104) and the guests' counts (+0x10C). The background is put where the game keeps it (0x12F7FEC on, as big as 0x10EEB98 says), and
// the rest on it at their places, some where the game keeps those (0x12F8068, 0x12F8028, 0x12F8030); then the panel made as wide as
// the background and 30 more.
namespace {
Window *made_at(uint32_t size, uint32_t maker, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    void *const p = memory(size);
    return p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(maker, p, a, b, c, d) : nullptr;
}
void put_on(Window *part, uint32_t how, Window *in, float left, float top, float right, float bottom) {
    float place[4] = {left, top, right, bottom};
    call<void, uint32_t, Window *, float *>(0x6b1640, part, how, in, place);
}
float float_at(uint32_t address) { return *(const float *)(uintptr_t)address; }
}   // namespace
static volatile long g_park_summary_panels;
static Window *__fastcall park_summary_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint32_t guests) {
    g_park_summary_panels++;
    const uint32_t own_scope = 0x12f8050;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x63b780, self, own_scope, scope, name, on);
    call<void, uint32_t>(0xcd2b30, &self->at(0xd8), game(0x10ec9e8));
    self->at(0) = 0xf4a6b0, self->at(4) = 0xf4a69c, self->at(0xd8) = 0xf4a694;
    if (void *const p = memory(0xdc)) {
        const NamedPicture picture(0xf3a784);
        Window *background;
        {
            Text in_scope;
            const EditorScope *const its = *(const EditorScope **)(uintptr_t)0x1306a88;
            const Text *const named = call<const Text *, const EditorScope *>(0x41c740, &in_scope, its);
            background = call<Window *, const EditorScope *, const Text *, uint32_t, uint32_t>(0x69a280, p, its, named,
                                                                                               (uint32_t)(uintptr_t)picture.found, 0);
        }
        background->at(0) = 0xf4b6f0, background->at(4) = 0xf4b6d8, background->at(0xd4) = game(0x10eeb80), background->at(0xd8) = 1;
        part(0xe0) = background;
    } else part(0xe0) = nullptr;
    if (void *const p = memory(0xd4)) {
        Window *corner;
        {
            Text in_scope;
            const EditorScope *const its = *(const EditorScope **)(uintptr_t)0x12f8144;
            const Text *const named = call<const Text *, const EditorScope *>(0x41c740, &in_scope, its);
            corner = call<Window *, const EditorScope *, const Text *>(0x6af7e0, p, its, named);
        }
        corner->at(0) = 0xf35a00, corner->at(4) = 0xf359ec;
        part(0xe4) = corner;
    } else part(0xe4) = nullptr;
    part(0xe8) = made_at(0x130, 0x6ab4e0, 0, 0, 0x12f8ea0, 0x210);
    part(0xec) = made_at(0x110, 0x6a3540, 0, 0, 0, 0);
    part(0xf0) = made_at(0x130, 0x6ab4e0, 0, 0, 0x1304b34, 0x210);
    part(0xf4) = made_at(0x110, 0x6a3540, 0, 0, 0, 0);
    part(0xf8) = made_at(0xd4, 0x69a280, 0, 0, 0x12fcd18, 1);
    part(0xfc) = made_at(0x130, 0x6ab4e0, 0, 0, 0x1300240, 0x210);
    self->at(0x100) = 0;
    part(0x104) = made_at(0xd4, 0x69a280, 0, 0, 0x1305624, 1);
    part(0x108) = made_at(0x130, 0x6ab4e0, 0, 0, 0x13054b8, 0x210);
    part(0x10c) = made_at(0x160, 0x7e2e60, 0, 0, 0x15, guests);
    listen_once(scope, own_scope, 0x1400128, 0xd8);
    Window *const background = part(0xe0);
    {
        const float left = float_at(0x12f7fec), top = float_at(0x12f7ff0);
        put_on(background, 7, self, left, top, (float)((Exact)left + float_at(0x10eeb98)), (float)((Exact)top + float_at(0x10eeb9c)));
    }
    put_on(part(0xe4), 6, self, 0.0f, 0.0f, 16.0f, float_at(0x10eeb9c));
    {
        const float across = float_at(0x12f8068);
        float size[4];
        Window *const title = part(0xe8);
        const float *const s = (*(const float *(__thiscall **)(Window *, float *))((uint8_t *)(uintptr_t)title->at(0) + 0x20))(title, size);
        put_on(title, 6, background, 25.0f, 85.0f, (float)((Exact)s[0] + 25.0f), (float)((Exact)s[1] + 85.0f));
        Window *const blank = part(0xec);
        put_on(blank, 6, background, across, 85.0f, (float)((Exact)across + 63.0f), 96.0f);
        blank->at(0x104) = 0xffa0a0a0;
        call<void, uint32_t, float>(0x6a2b80, blank, 0, 1.0f);
    }
    const float left = float_at(0x12f8028), right = float_at(0x12f8030);
    put_on(part(0xf8), 6, background, left, 68.0f, (float)((Exact)left + 24.0f), 92.0f);
    call<void, uint32_t, uint32_t>(0x6a9e50, part(0xfc), 8, 8);
    call<void, uint32_t, uint32_t>(0x6a9e50, part(0xfc), 0x30, 0x10);
    const float reach = kept((Exact)right + 150.0f);
    put_on(part(0xfc), 6, background, right, 70.0f, reach, 98.0f);
    put_on(part(0x104), 6, background, left, 38.0f, (float)((Exact)left + 24.0f), 62.0f);
    call<void, uint32_t, uint32_t>(0x6a9e50, part(0x108), 8, 8);
    call<void, uint32_t, uint32_t>(0x6a9e50, part(0x108), 0x30, 0x10);
    put_on(part(0x108), 6, background, right, 40.0f, reach, 68.0f);
    {
        const float x = *(float *)&self->at(0x7c), y = *(float *)&self->at(0x80);
        const Exact tall = (Exact)*(float *)&self->at(0x88) - *(float *)&self->at(0x80);
        float place[4] = {x, y, (float)((Exact)x + *(float *)&background->at(0x84) + 30.0f), (float)(tall + y)};
        call<void, float *>(0x6afaf0, self, place);
    }
    return self;
}
static const uint8_t park_summary_panel_original[] = {0x6a, 0xff, 0x68, 0xce, 0x30, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ParkSummaryPanel::Build", 0x64c060, park_summary_panel_original, &park_summary_panel_build, &g_park_summary_panels);

// ---- VipDetailsPanel::Build(this, scope, name, on, vip) (0x64D250): the park summary panel with a VIP's own details -------------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a park summary panel (0x64C060) with its full name in its scope (its kind's own
// at 0x12F8060), the VIP (+0x110). More parts on the background: three titles with a blank beside each (+0x114/+0x118, +0x11C/+0x120 and
// the summary's +0xF0/+0xF4), the VIP's temperament and opinion of the park (blanks +0x118, +0x120, with their tooltips), a button
// (+0x124), a picture (+0x128), another title (+0x12C), and three more of the VIP's figures (+0x100, +0x10C, +0x130). Each set beside
// the others by its own size (its slot 0x20), at places the game keeps (0x12F8068, 0x12F804C, 0x12F8028, 0x12F8030).
namespace {
const float *size_of(Window *w, float *room) { return (*(const float *(__thiscall **)(Window *, float *))((uint8_t *)(uintptr_t)w->at(0) + 0x20))(w, room); }
void says_named(Window *w, uint32_t name) {
    const NamedText named(name);
    const Text text(wide_or_none(named.chars()));
    call<void, const Text *>(0x6ae070, w, &text);
}
// a blank's colour and its frame
void greyed(Window *blank) {
    blank->at(0x104) = 0xffa0a0a0;
    call<void, uint32_t, float>(0x6a2b80, blank, 0, 1.0f);
}
}   // namespace
static volatile long g_vip_details_panels;
static Window *__fastcall vip_details_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *vip) {
    g_vip_details_panels++;
    const uint32_t own_scope = 0x12f8060;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x64c060, self, own_scope, scope, name, on, vip);
    self->at(0) = 0xf4a8e8, self->at(4) = 0xf4a8d4, self->at(0xd8) = 0xf4a8cc, self->at(0x110) = (uint32_t)(uintptr_t)vip;
    part(0x114) = made_at(0x130, 0x6ab4e0, 0, 0, 0x1300828, 0x210);
    part(0x118) = made_at(0x110, 0x6a3540, 0, 0, 0, 0);
    part(0x11c) = made_at(0x130, 0x6ab4e0, 0, 0, 0x12f9488, 0x210);
    part(0x120) = made_at(0x110, 0x6a3540, 0, 0, 0, 0);
    part(0x124) = made_at(0x13c, 0x67be80, 0, 0, 0x14, 0x80);
    part(0x128) = made_at(0xd4, 0x69a280, 0, 0, 0x12fb818, 1);
    part(0x12c) = made_at(0x130, 0x6ab4e0, 0, 0, 0x1305a4c, 0x210);
    self->at(0x130) = 0;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    Window *const background = part(0xe0);
    const float across = float_at(0x12f8068);
    float room[2];
    const float *s = size_of(part(0x114), room);
    put_on(part(0x114), 6, background, 25.0f, 66.0f, (float)((Exact)s[0] + 25.0f), (float)((Exact)s[1] + 66.0f));
    greyed(part(0x118));
    const float beyond = kept((Exact)across + 63.0f);
    put_on(part(0x118), 6, background, across, 66.0f, beyond, 79.0f);
    s = size_of(part(0x11c), room);
    put_on(part(0x11c), 6, background, 25.0f, 50.0f, (float)((Exact)s[0] + 25.0f), (float)((Exact)s[1] + 50.0f));
    greyed(part(0x120));
    put_on(part(0x120), 6, background, across, 50.0f, beyond, 63.0f);
    s = size_of(part(0xf0), room);
    put_on(part(0xf0), 6, background, 25.0f, 34.0f, (float)((Exact)s[0] + 25.0f), (float)((Exact)s[1] + 34.0f));
    greyed(part(0xf4));
    put_on(part(0xf4), 6, background, across, 34.0f, beyond, 47.0f);
    says_named(part(0x118), 0xf4c1fc);
    says_named(part(0x120), 0xf4c1e0);
    call<void, uint8_t *>(0x6a3120, part(0xec), vip + 0x41c);
    call<void, uint8_t *>(0x6a3120, part(0x118), vip + 0x5b0);
    call<void, uint8_t *>(0x6a3120, part(0x120), vip + 0x5b8);
    call<void, uint8_t *>(0x6a3120, part(0xf4), vip + 0x420);
    part(0x100) = made_at(0x11c, 0x7e2270, 0, 0, (uint32_t)(uintptr_t)vip, 0);
    s = size_of(part(0x100), room);
    {
        const float left = float_at(0x12f804c);
        put_on(part(0x100), 6, background, left, 70.0f, (float)((Exact)s[0] + left), (float)((Exact)s[1] + 70.0f));
    }
    part(0x10c) = made_at(0x160, 0x7e2e60, 0, 0, 0x15, (uint32_t)(uintptr_t)vip);
    s = size_of(part(0x10c), room);
    {
        const float left = float_at(0x12f804c);
        put_on(part(0x10c), 6, background, left, 47.0f, (float)((Exact)s[0] + left), (float)((Exact)s[1] + 47.0f));
    }
    call<void, uint32_t, uint32_t>(0x67b4b0, part(0x124), 0x1300320, 0);
    call<void, uint32_t>(0x67a7a0, part(0x124), 1);
    s = size_of(part(0x124), room);
    put_on(part(0x124), 6, background, 25.0f, 0.0f, (float)((Exact)s[0] + 25.0f), s[1]);
    {
        const float left = float_at(0x12f8028);
        put_on(part(0x128), 6, background, left, 5.0f, (float)((Exact)left + 24.0f), 29.0f);
    }
    s = size_of(part(0x12c), room);
    {
        const float left = float_at(0x12f8030);
        put_on(part(0x12c), 6, background, left, 16.0f, (float)((Exact)s[0] + left), (float)((Exact)s[1] + 16.0f));
    }
    {
        void *const p = memory(0x118);
        part(0x130) = p ? call<Window *, uint32_t, uint32_t, uint8_t *>(0x7e29b0, p, 0, 0, vip) : nullptr;
    }
    s = size_of(part(0x130), room);
    {
        const float left = float_at(0x12f8030);
        put_on(part(0x130), 6, background, left, 4.0f, (float)((Exact)left + s[0]), (float)((Exact)s[1] + 4.0f));
    }
    *(uint32_t *)(uintptr_t)0x10eeb74 = 4;
    return self;
}
static const uint8_t vip_details_panel_original[] = {0x6a, 0xff, 0x68, 0x98, 0x32, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("VipDetailsPanel::Build", 0x64d250, vip_details_panel_original, &vip_details_panel_build, &g_vip_details_panels);

// ---- ParkRowsPanel::Build(this, scope, name, on, of) (0x64EA20): a panel of five titled rows and two pictures over the curved background -------
// thiscall, ret 0x10, gives this: its constructor. Made (0x63B780) with its full name in its scope (its kind's own at 0x12F8018). Its parts:
// the background (+0xD8) and its corner (+0xDC) as the summary panel's, an area (+0xE0, 0x665AF0) where the game keeps it (0x10EEB90 on);
// five rows (+0xE4 on: a title, a text the game keeps for each at 0x10EF90C, and beside it a part of what `of` gives (0x7CAEA0) that
// knows its row, +0xF8 on), each 16 below the one before; and two pictures (+0x10C, two of them) of the two more things it gives, when
// they have pictures, 16 apart along the top.
static volatile long g_park_rows_panels;
static Window *__fastcall park_rows_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *of) {
    g_park_rows_panels++;
    const uint32_t own_scope = 0x12f8018;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x63b780, self, own_scope, scope, name, on);
    self->at(0) = 0xf4b190, self->at(4) = 0xf4b178;
    if (void *const p = memory(0xdc)) {
        const NamedPicture picture(0xf3a784);
        Window *background;
        {
            Text in_scope;
            const EditorScope *const its = *(const EditorScope **)(uintptr_t)0x1306a88;
            const Text *const named = call<const Text *, const EditorScope *>(0x41c740, &in_scope, its);
            background = call<Window *, const EditorScope *, const Text *, uint32_t, uint32_t>(0x69a280, p, its, named,
                                                                                               (uint32_t)(uintptr_t)picture.found, 0);
        }
        background->at(0) = 0xf4b6f0, background->at(4) = 0xf4b6d8, background->at(0xd4) = game(0x10eeb78), background->at(0xd8) = 0;
        part(0xd8) = background;
    } else part(0xd8) = nullptr;
    if (void *const p = memory(0xd4)) {
        Window *corner;
        {
            Text in_scope;
            const EditorScope *const its = *(const EditorScope **)(uintptr_t)0x12f8144;
            const Text *const named = call<const Text *, const EditorScope *>(0x41c740, &in_scope, its);
            corner = call<Window *, const EditorScope *, const Text *>(0x6af7e0, p, its, named);
        }
        corner->at(0) = 0xf35a00, corner->at(4) = 0xf359ec;
        part(0xdc) = corner;
    } else part(0xdc) = nullptr;
    {
        void *const p = memory(0x1a4);
        part(0xe0) = p ? call<Window *, uint32_t, uint32_t, float>(0x665af0, p, 0, 0, 10.0f) : nullptr;
    }
    self->at(0x110) = 2;
    self->at(0x10c) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(8);
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    {
        const float left = float_at(0x12f7fec), top = float_at(0x12f7ff0);
        put_on(part(0xd8), 7, self, left, top, (float)((Exact)left + float_at(0x10eeb98)), (float)((Exact)top + float_at(0x10eeb9c)));
    }
    put_on(part(0xdc), 6, self, 0.0f, 0.0f, 16.0f, float_at(0x10eeb9c));
    {
        const float left = float_at(0x10eeb90), top = float_at(0x10eeb94);
        put_on(part(0xe0), 6, self, left, top, (float)((Exact)left + 344.0f), (float)((Exact)top + 81.0f));
    }
    float above = 0.0f;
    for (uint32_t k = 0; k < 5; k++) {
        const float y = kept((Exact)above - 16.0f);
        Window *&title = part(0xe4 + 4 * k);
        title = made_at(0x130, 0x6ab4e0, 0, 0, *(const uint32_t *)(uintptr_t)(0x10ef90c + 4 * k), 0x210);
        float room[2];
        const float *const s = size_of(title, room);
        put_on(title, 6, part(0xe0), 10.0f, y, (float)((Exact)s[0] + 10.0f), (float)((Exact)s[1] + y));
        Window *value = nullptr;
        if (void *const q = memory(0x11c)) {
            const uint32_t from = call<uint32_t>(0x7caea0, of);
            value = call<Window *, uint32_t, uint32_t, uint32_t>(0x6aae60, q, 0, 0, 0x20);
            value->at(0x114) = from, value->at(0) = 0xf4c0d8, value->at(4) = 0xf4c0c0, value->at(0x118) = k;
        }
        part(0xf8 + 4 * k) = value;
        put_on(value, 6, part(0xe0), 150.0f, y, 550.0f, (float)((Exact)y + 21.0f));
        above = *(float *)&title->at(0x80);
    }
    Window **const pictures = (Window **)(uintptr_t)self->at(0x10c);
    int32_t across = 0;
    for (uint32_t k = 5; k < 7; k++, across += 16) {
        uint8_t *const thing = call<uint8_t *, uint32_t>(0x783750, call<void *>(0x7caea0, of), k);
        Window *&picture = pictures[k - 5];
        if (!thing || !*(const uint32_t *)(*(const uint8_t **)(thing + 0xa0) + 0x14)) {
            picture = nullptr;
            continue;
        }
        {
            void *const p = memory(0xd4);
            picture = p ? call<Window *, uint32_t, uint32_t>(0x6af7e0, p, 0, 0) : nullptr;
        }
        call<void, uint32_t, uint32_t>(0x6b01e0, picture, *(const uint32_t *)(*(const uint8_t **)(thing + 0xa0) + 0x14), 0);
        {
            Text called;
            call<void, const Text *>(0x6ae070, picture, call<const Text *, Text *>(0xa290d0, thing, &called));
        }
        const Exact left = (Exact)across + float_at(0x10eeb90);
        put_on(picture, 6, self, (float)left, 0.0f, (float)(left + 16.0f), 16.0f);
    }
    *(uint32_t *)(uintptr_t)0x10eeb74 = 3;
    {
        const float x = *(float *)&self->at(0x7c), y = *(float *)&self->at(0x80);
        const Exact tall = (Exact)*(float *)&self->at(0x88) - *(float *)&self->at(0x80);
        float place[4] = {x, y, (float)((Exact)x + *(float *)&part(0xe0)->at(0x84) + 30.0f), (float)(tall + y)};
        call<void, float *>(0x6afaf0, self, place);
    }
    return self;
}
static const uint8_t park_rows_panel_original[] = {0x6a, 0xff, 0x68, 0x67, 0x35, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ParkRowsPanel::Build", 0x64ea20, park_rows_panel_original, &park_rows_panel_build, &g_park_rows_panels);
