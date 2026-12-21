// Hand-written rewrites, batch 9x: more pages from the side bar (a scenery item's, a coaster's) and tools. Tests in
// tools/equiv/tests/hand9x.inc.
#include "window_pages.h"

namespace {
uint8_t *opens(Window *w) { return w ? (uint8_t *)w + 4 : nullptr; }
// a part named "Colour" on a bar (kept at bar in the window manager): as wide as the bar's place given, the colours those of what is given
Window *colour_part(uint32_t bar, uint32_t own_scope, uint32_t place, void *of) {
    void *const p = memory(0x1bc);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(0xf34b20)));
    Text full;
    const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(own_scope));
    const float wide = (float)call<Exact, uint32_t>(0x63a860, field<void>(manager(), bar), place);
    return call<Window *, uint32_t, const Text *, float, void *, uint32_t, uint32_t>(0x6452f0, p, 0, named, wide, of, 0, 0);
}
// what an attraction's kind leaves out of its pages (from its third version on), by the bit of each
bool kind_has(uint8_t *self, uint32_t page) {
    const uint8_t *const kind = *(const uint8_t **)(*(uint8_t **)(self + 0x34) + 0xa8);
    const uint32_t without = kind[1] && kind[1] >= 3 ? *(const uint32_t *)(kind + 0x40) : 0;
    return !(without & page);
}
}   // namespace

// ---- SceneryItemPages::Build(this, scope, item) (0x664DA0): the side bar for a scenery item picked ------------------------------------------
// thiscall, ret 8, gives this: its constructor. Its colours (+0x2C), what destroys it (+0x30), what it holds (+0x40); for a firework
// base, light or the like (its kind's +0x48: 0x1D, 0x29, 0x2A) the firework master's page opened from a button of its own (+0x34,
// +0x38); its adverts (+0x5C) and their page (+0x60), with a place of its own when the item can show them. The item is told.
static volatile long g_scenery_item_pages;
static uint8_t *__fastcall scenery_item_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *item) {
    g_scenery_item_pages++;
    const uint32_t own_scope = 0x12f8114;
    auto at = [self](uint32_t offset) -> uint32_t & { return *(uint32_t *)(self + offset); };
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)(self + offset); };
    at(0) = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, side_bar());
    call<void, const void *, void *>(0x7fade0, self + 0xc, item ? item + 4 : nullptr, self);
    at(0x24) = 0xf3391c;
    at(0) = 0xf4e738, at(4) = 0xf4e734, at(0xc) = 0xf4e72c, at(0x24) = 0xf4e724;
    at(0x28) = (uint32_t)(uintptr_t)item;
    part(0x2c) = colour_part(0x28, own_scope, 1, self + 0x24);
    part(0x30) = new_in_scope(0x144, 0xf4e76c, own_scope, 0x664b10, 0u, self);
    at(0x34) = 0, at(0x38) = 0;
    if (void *const p = memory(0x1d0)) part(0x40) = call<Window *, uint8_t *>(0x6644d0, p, item);
    else part(0x40) = nullptr;
    // an empty list at +0x44: its end at +0x50
    at(0x4c) = 0, at(0x58) = 0, at(0x48) = 0, at(0x44) = (uint32_t)(uintptr_t)(self + 0x50), at(0x54) = (uint32_t)(uintptr_t)(self + 0x44), at(0x50) = 0;
    at(0x5c) = 0, at(0x60) = 0;
    if (!scope) registered_now(own_scope);
    give_place(side_bar(), 0, part(0x30), 0x13003e4);
    give_place(side_bar(), 1, part(0x2c), 0x12fbbec);
    set_tooltip(part(0x30), 0xf36294);
    set_tooltip(part(0x2c), 0xf3403c);
    at(0x3c) = 2;
    const uint32_t kind = *(uint32_t *)(*(uint8_t **)(item + 0x9c) + 0x48);
    if (kind == 0x1d || kind == 0x29 || kind == 0x2a) {
        // the firework master's page: a thing on the game's list of them (0x10F0D70), at its end
        if (uint32_t *const page = (uint32_t *)memory(0x28)) {
            page[3] = 0, page[6] = 0, page[2] = 0, page[5] = (uint32_t)(uintptr_t)(page + 1), page[4] = 0, page[1] = (uint32_t)(uintptr_t)(page + 4);
            page[0] = 0xf47f0c;
            page[9] = (uint32_t)(uintptr_t)page;
            uint32_t *const list = *(uint32_t **)(uintptr_t)0x10f0d70;
            page[8] = list[1];
            *(uint32_t **)(uintptr_t)list[1] = page + 7;
            page[7] = (uint32_t)(uintptr_t)list;
            list[1] = (uint32_t)(uintptr_t)(page + 7);
            at(0x34) = (uint32_t)(uintptr_t)page;
        } else at(0x34) = 0;
        part(0x38) = new_in_scope(0x164, 0xf4e75c, own_scope, 0x6a2620, (void *)(uintptr_t)at(0x34), 0x8265u);
        set_tooltip(part(0x38), 0xf4e740);
        give_place(side_bar(), at(0x3c)++, part(0x38), 0x12fb06c);
    }
    call<void, uint32_t>(0x6455c0, part(0x2c), *(uint32_t *)(item + 0x9c));
    if (void *const p = memory(0x1a0)) part(0x5c) = call<Window *, uint32_t, uint32_t, uint8_t *>(0x4224f0, p, 0, 0, item);
    else part(0x5c) = nullptr;
    part(0x60) = new_in_scope(0x140, 0xf4863c, own_scope, 0x6338d0, part(0x5c));
    set_help(part(0x60), 0xf485c4);
    if ((*(uint8_t **)(item + 0x9c))[7] & 2 || (*(uint8_t **)(item + 0x84))[0x15] & 1) {
        const NamedPicture picture(0xf485e0);
        give_place(side_bar(), at(0x3c)++, part(0x60), (uint32_t)(uintptr_t)picture.found);
    }
    call<void, Window *>(0x63a8e0, side_bar(), part(0x40));
    call<void, uint8_t *>(0x829520, (void *)(uintptr_t)at(0x28), self);
    return self;
}
static const uint8_t scenery_item_pages_original[] = {0x6a, 0xff, 0x68, 0x2e, 0x6e, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SceneryItemPages::Build", 0x664da0, scenery_item_pages_original, &scenery_item_pages_build, &g_scenery_item_pages);

// ---- CoasterPages::Build(this, scope, coaster) (0x638790): a ride's pages, and the graphs' page and the track's ----------------------------------
// thiscall, ret 8, gives this: its constructor. The track's page (+0x2EC) is there only for a ride that isn't one of those without
// (0x5A19C0). Unless the tool bar is shown, the page last looked at is opened again, the seventh (the graphs) through its own opener.
static volatile long g_coaster_pages;
static uint8_t *__fastcall coaster_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *coaster) {
    g_coaster_pages++;
    const uint32_t own_scope = 0x12f7e5c;
    auto at = [self](uint32_t offset) -> uint32_t & { return *(uint32_t *)(self + offset); };
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)(self + offset); };
    call<void, uint32_t, uint8_t *>(0x6377d0, self, scope ? (uint32_t)(uintptr_t)scope : game(own_scope), coaster);
    at(0) = 0xf47cec, at(4) = 0xf47ce8, at(0xc) = 0xf47ce0, at(0x24) = 0xf47cd8;
    at(0x2ec) = 0;
    Opener *const graphs = (Opener *)(self + 0x2f0);
    graphs->make(side_bar(), coaster, {0xf47f00, 0xf47eec, 0xf47ec0});
    part(0x340) = new_opener_button(graphs, 0xf48778, own_scope);
    if (!scope) registered_now(own_scope);
    if (!call<uint8_t>(0x5a19c0, coaster)) {
        part(0x2ec) = new_in_scope(0x154, 0xf3dc44, own_scope, 0x634ae0, coaster);
        set_help(part(0x2ec), 0xf34d7c, ask);
        if (kind_has(self, 0x40000)) call<void, uint32_t, Window *, uint32_t, uint32_t>(0x63b400, side_bar(), 7, part(0x2ec), 0x1301dec, 0x12facec);
    }
    set_help(part(0x340), 0xf48758, ask);
    if (kind_has(self, 0x80000)) give_place(side_bar(), 0xa, part(0x340), 0x1302230);
    if (!(((const uint8_t *)tool_bar())[0x94] & 1)) {
        uint32_t &last = *(uint32_t *)(uintptr_t)0x10eeaac;
        const uint32_t was = last;
        const uint32_t now = call<uint8_t, uint32_t>(0x631d30, self, was) ? was : 0;
        last = now;
        if (call<uint8_t, uint32_t>(0x631d30, self, now) && now == 7) own<void, Window *>(self + 0x2f4, 4, part(0x340));
        else call<void, uint32_t>(0x632ef0, self, now);
    }
    return self;
}
static const uint8_t coaster_pages_original[] = {0x6a, 0xff, 0x68, 0x88, 0x0a, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("CoasterPages::Build", 0x638790, coaster_pages_original, &coaster_pages_build, &g_coaster_pages);

// ---- ViewFilters::Build(this, scope, name, park) (0x62CA40): the window of what the park's view shows ----------------------------------------
// thiscall, ret 0xC, gives this: its constructor. A window named in its scope; nine tick boxes (+0x138 on), each for a bit of what is
// shown (+0x160: 2, 4 and on to 0x200) and each with a button (+0x114 on) opening a page of the third bar's (0x619890: 1, 4, 7, 9) or
// one of its own (+0x168, +0x170, +0x174, +0x180: 0x65FB30 of 0, 5, 6, 9) or the park's. The park knows this window (+0x2F0, its
// eighth). The buttons are added to this (0x6B1330, as 7). Without Wild! the last but one button is left out (0x6B0990).
static volatile long g_view_filters;
static uint8_t *__fastcall view_filters_build(uint8_t *self, void *, EditorScope *scope, Text *name, uint8_t *park) {
    g_view_filters++;
    const uint32_t own_scope = 0x12f7e08;
    auto at = [self](uint32_t offset) -> uint32_t & { return *(uint32_t *)(self + offset); };
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)(self + offset); };
    name_window((Window *)self, own_scope, scope, name);
    call<void>(0x441030, self + 0xd4);
    at(0xe4) = 0xf466e0;
    call<void, uint32_t>(0xcd2b30, self + 0xe8, game(0x10ec9e8));
    call<void, uint8_t *>(0x6af6c0, self + 0xf4, self);
    at(0) = 0xf46750, at(4) = 0xf46738, at(0xd4) = 0xf46734, at(0xe4) = 0xf46724, at(0xe8) = 0xf4671c, at(0xf4) = 0xf466f0;
    part(0x15c) = made(0x13c, 0x67be80, 0x14u, 0x25u);
    at(0x160) = 0, at(0x188) = 0;
    at(0x18c) = (uint32_t)(uintptr_t)park;
    call<void, uint32_t, uint8_t *>(0x6af710, self + 0x190, game(0x12f83f0), self + 0xf4);
    EditorScope *const in = scope ? scope : *(EditorScope **)(uintptr_t)own_scope;
    if (!in->registered) {
        listen(in, 0x1305d04, 0xf4);
        listen(in, 0x1400128, 0xe8);
    }
    if (!scope) registered_now(own_scope);
    for (uint32_t k = 0; k < 9; k++) {
        at(0x164 + 4 * k) = 0;
        part(0x138 + 4 * k) = new_tick_box();
    }
    const auto third_bars = [](uint32_t page) { return call<Window *, uint32_t>(0x619890, field<void>(field<void>(manager(), 0x30), 0xf8), page); };
    Window *const first = third_bars(1), *const fourth = third_bars(4), *const seventh = third_bars(7), *const ninth = third_bars(9);
    static const uint32_t kinds[4][2] = {{0x168, 0}, {0x170, 5}, {0x174, 6}, {0x180, 9}};
    for (const auto &k : kinds) {
        if (void *const p = memory(0x2c)) part(k[0]) = call<Window *, uint32_t>(0x65fb30, p, k[1]);
        else part(k[0]) = nullptr;
    }
    *(uint8_t **)(park + 0x2f0) = self;
    *(uint32_t *)(park + 0x2f4) = 8;
    void *const opened[9] = {seventh, part(0x168), first, part(0x170), part(0x174), fourth, ninth, part(0x180), park ? park + 4 : nullptr};
    for (uint32_t k = 0; k < 9; k++) {
        if (void *const p = memory(0x164)) part(0x114 + 4 * k) = call<Window *, uint32_t, uint32_t, void *, uint32_t>(0x6a2620, p, 0, 0, opened[k], 0x25);
        else part(0x114 + 4 * k) = nullptr;
    }
    for (uint32_t k = 0; k < 9; k++) call<void, uint8_t *, uint32_t>(0x6abd60, part(0x138 + 4 * k), self + 0x160, 2u << k);
    for (uint32_t k = 0; k < 9; k++) call<void, uint32_t, uint8_t *>(0x6b1330, part(0x114 + 4 * k), 7, self);
    if (!(expansions() & 2)) call<void>(0x6b0990, part(0x130));
    return self;
}
static const uint8_t view_filters_original[] = {0x6a, 0xff, 0x68, 0x2d, 0xed, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ViewFilters::Build", 0x62ca40, view_filters_original, &view_filters_build, &g_view_filters);

// ---- WildAnimalItemPages::Build(this, scope, item) (0xB08510): the side bar for an animal's thing (a feeder, a toy...) ----------------------
// thiscall, ret 8, gives this: its constructor. A view (+0x30) and the page that names it (+0x34, button +0x84), opened.
static volatile long g_animal_item_pages;
static uint8_t *__fastcall animal_item_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *item) {
    g_animal_item_pages++;
    const uint32_t own_scope = 0x13ce69c;
    auto at = [self](uint32_t offset) -> uint32_t & { return *(uint32_t *)(self + offset); };
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)(self + offset); };
    at(0) = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, side_bar());
    call<void, const void *, void *>(0x7fade0, self + 0xc, item ? item + 4 : nullptr, self);
    call<void, uint32_t>(0xcd2b30, self + 0x24, game(0x10ec9e8));
    at(4) = 0xf9746c, at(0) = 0xf97470, at(0xc) = 0xf97464, at(0x24) = 0xf9745c;
    at(0x2c) = (uint32_t)(uintptr_t)item;
    part(0x30) = new_in_scope(0x2c0, 0xf4c3b4, own_scope, 0x670380);
    Opener *const names = (Opener *)(self + 0x34);
    names->make(side_bar(), item, {0xf974b8, 0xf974a4, 0xf97478});
    part(0x84) = new_opener_button(names, 0xf34b30, own_scope);
    listen_once(scope, own_scope, 0x1400128, 0x24);
    set_help(part(0x84), 0xf97630, ask);
    give_place(side_bar(), 0, part(0x84), 0x13005a4);
    own<void, Window *>(self + 0x38, 4, part(0x84));
    call<void, Window *>(0x63a8e0, side_bar(), part(0x30));
    return self;
}
static const uint8_t animal_item_pages_original[] = {0x6a, 0xff, 0x68, 0xc3, 0xf8, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("WildAnimalItemPages::Build", 0xb08510, animal_item_pages_original, &animal_item_pages_build, &g_animal_item_pages);

// ---- SavedSelectionTool::Build(this, selection) (0xA09420): the tool for placing a saved selection ---------------------------------------------
// thiscall, ret 4, gives this: its constructor. On the tool bar: the editor (+0xC), what opens its choices (+0x10, button +0x60), what
// turns it (+0x64) and its colours (+0x68), none named. The editor is told it is placing (+0x1D4) and shown; the choices opened; the
// button and (when there is one) the bar's own part's last one (+0xF4, its +0xD8) left out.
static volatile long g_saved_selection_tools;
static uint8_t *__fastcall saved_selection_tool_build(uint8_t *self, void *, uint8_t *selection) {
    g_saved_selection_tools++;
    auto at = [self](uint32_t offset) -> uint32_t & { return *(uint32_t *)(self + offset); };
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)(self + offset); };
    call<void, void *>(0x63d060, self, tool_bar());
    at(8) = 0xf3391c;
    at(0) = 0xf87738, at(8) = 0xf87730;
    part(0xc) = made(0x1d8, 0xa08bc0, selection);
    Opener *const choices = (Opener *)(self + 0x10);
    choices->make(tool_bar(), selection, {0xf8777c, 0xf87768, 0xf8773c});
    part(0x60) = made(0x164, 0x6a2620, (void *)&choices->heard, 0x9165u);
    {
        Window *const editor = part(0xc);
        part(0x64) = made(0x148, 0x62aca0, editor ? (uint8_t *)editor + 0x11c : nullptr);
    }
    if (void *const p = memory(0x1bc)) {
        const float wide = (float)call<Exact, uint32_t>(0x63a860, tool_bar(), 2);
        part(0x68) = call<Window *, uint32_t, uint32_t, float, uint8_t *, uint32_t, uint32_t>(0x6452f0, p, 0, 0, wide, self + 8, 0, 0);
    } else part(0x68) = nullptr;
    at(0x6c) = 0, at(0x70) = 0, at(0x74) = 0;
    {
        const NamedPicture picture(0xf871ac);
        give_place(tool_bar(), 0, part(0x60), (uint32_t)(uintptr_t)picture.found);
    }
    {
        const NamedPicture second(0xf34afc), first(0xf34ae0);
        call<void, uint32_t, Window *, uint32_t, uint32_t>(0x63b400, tool_bar(), 1, part(0x64), (uint32_t)(uintptr_t)first.found,
                                                           (uint32_t)(uintptr_t)second.found);
    }
    give_place(tool_bar(), 2, part(0x68), 0x12fbbec);
    call<void, uint32_t>(0x644e90, part(0x68), 7);
    set_tooltip(part(0x68), 0xf87788);
    own<void, Window *>(self + 0x14, 4, part(0x60));
    part(0xc)->at(0x1d4) = 1;
    own<void>(part(0xc), 0xf8);
    call<void>(0x6b0990, part(0x60));
    if (uint8_t *const bar = (uint8_t *)(uintptr_t)at(4))
        if (uint8_t *const inside = *(uint8_t **)(bar + 0xf4))
            if (Window *const last = *(Window **)(inside + 0xd8)) call<void>(0x6b0990, last);
    return self;
}
static const uint8_t saved_selection_tool_original[] = {0x6a, 0xff, 0x68, 0xe1, 0x93, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SavedSelectionTool::Build", 0xa09420, saved_selection_tool_original, &saved_selection_tool_build, &g_saved_selection_tools);

// ---- DeleteSelectionTool::Build(this) (0x642160): the tool for clearing or deleting what is selected ------------------------------------------
// thiscall, no arguments, gives this: its constructor. On the tool bar: the selection (+8), and its two buttons, "Clear" (+0xC) and
// "Delete" (+0x10), named in it; the selection shown.
namespace {
Window *selection_button(Window *selection, uint32_t name, uint32_t how) {
    void *const p = memory(0x144);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(name)));
    Text full;
    const uint32_t in = own<uint32_t>(selection, 4);
    const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, selection, in);
    return call<Window *, uint32_t, const Text *, Window *, uint32_t>(0x641bd0, p, 0, named, selection, how);
}
}   // namespace
static volatile long g_delete_selection_tools;
static uint8_t *__fastcall delete_selection_tool_build(uint8_t *self) {
    g_delete_selection_tools++;
    auto at = [self](uint32_t offset) -> uint32_t & { return *(uint32_t *)(self + offset); };
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)(self + offset); };
    call<void, void *>(0x63d060, self, tool_bar());
    at(0) = 0xf49948;
    if (void *const p = memory(0x134)) part(8) = call<Window *, uint32_t>(0x641440, p, 0);
    else part(8) = nullptr;
    part(0xc) = selection_button(part(8), 0xf49c64, 0x575e2f);
    part(0x10) = selection_button(part(8), 0xf343f0, 0x575e30);
    set_help(part(0xc), 0xf49c44, ask);
    set_help(part(0x10), 0xf49c24, ask);
    {
        const NamedPicture picture(0xf49c04);
        give_place(tool_bar(), 2, part(0xc), (uint32_t)(uintptr_t)picture.found);
    }
    {
        const NamedPicture picture(0xf49be4);
        give_place(tool_bar(), 3, part(0x10), (uint32_t)(uintptr_t)picture.found);
    }
    own<void>(part(8), 0xf8);
    return self;
}
static const uint8_t delete_selection_tool_original[] = {0x6a, 0xff, 0x68, 0xca, 0x1d, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("DeleteSelectionTool::Build", 0x642160, delete_selection_tool_original, &delete_selection_tool_build, &g_delete_selection_tools);

// ---- SceneryTool::Show(this, on) (0x6621B0): the scenery tool shown with what it holds, or with what is picked --------------------------------
// thiscall, ret 4. Nothing when it is as asked. Shown: the view looks at what it holds (its kept part at +0x48, of kind [0x1310F90]: that
// part's own, +0xCC) and its colours are left out. Not: what is picked (+0x2C) is looked at, its colours given and kept. Then, when the
// object at 0x1313C60 can show what the view looks at and the buttons for it aren't there yet, they are made (+0x7C, +0x80).
namespace {
uint8_t *woken_1313c60() {
    if (!game(0x1313c60)) {
        if (void *const p = memory(0x88)) call<void, uint32_t, uint32_t, uint32_t>(0x8dd190, p, 0, 0, 0);
        uint8_t *const made = (uint8_t *)(uintptr_t)game(0x1313c60);
        if (!(made[0x2c] & 1)) call<void>(0x800860, made);
    }
    return (uint8_t *)(uintptr_t)game(0x1313c60);
}
}   // namespace
static volatile long g_scenery_tool_shows;
static void __fastcall scenery_tool_show(uint8_t *self, void *, uint8_t on) {
    g_scenery_tool_shows++;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)(self + offset); };
    if (on == self[0x64]) return;
    self[0x64] = on;
    if (on) {
        KeptPart *const held = (KeptPart *)(self + 0x48);
        call<void, uint32_t, uint32_t>(0x83f800, part(0x74), held->get(0x1310f90) ? *(uint32_t *)(held->get(0x1310f90) + 0xcc) : 0, 0);
        call<void>(0x6b0990, part(0x78));
    } else {
        KeptPart *const picked = (KeptPart *)(self + 0x2c);
        if (picked->get(0x1310f90)) {
            call<void, uint32_t, uint32_t>(0x83f800, part(0x74), *(uint32_t *)(picked->get(0x1310f90) + 0xcc), 0);
            call<void, uint32_t>(0x6455c0, part(0x78), *(uint32_t *)(picked->get(0x1310f90) + 0xcc));
            if (*(int32_t *)((uint8_t *)part(0x78) + 0x168) > 0) call<void>(0x6afc20, part(0x78));
        }
    }
    uint8_t *const shows = woken_1313c60();
    if (!call<uint8_t, uint32_t>(0x8dd060, shows, call<uint32_t>(0x839270, part(0x74)))) return;
    if (part(0x7c) || part(0x80)) return;
    static const uint32_t says_what[2][2] = {{0x7c, 0x12fb770}, {0x80, 0x13019a8}};
    for (const auto &b : says_what) {
        if (void *const p = memory(0x140)) part(b[0]) = call<Window *, uint32_t, uint32_t, uint8_t *>(0x8dd470, p, 0, 0, self + 0x20);
        else part(b[0]) = nullptr;
        says(part(b[0]), b[1]);
    }
    give_place(tool_bar(), 3, part(0x7c), 0x12ff980);
    give_place(tool_bar(), 4, part(0x80), 0x12ffda8);
    call<void, Window *, Window *>(0x8dd6f0, self + 0x20, part(0x7c), part(0x80));
    uint32_t &flags = *(uint32_t *)(uintptr_t)0x1313c64;
    woken_1313c60();
    flags |= 0x10;
    uint8_t *const shown = woken_1313c60();
    if (flags & 2 || game(0x10edc40)) {
        flags &= ~2u;
        ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(0x31, 0);
        call<void>(0x8dd710, shown);
        call<void, uint32_t>(0x8dd380, shown, 2);
    }
}
static const uint8_t scenery_tool_show_original[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xdd, 0x66, 0xe3, 0x00};
REWRITE("SceneryTool::Show", 0x6621b0, scenery_tool_show_original, &scenery_tool_show, &g_scenery_tool_shows);

// ---- RotatingWindow::Build(this, scope, name, of, item, title) (0xA8C7B0): a window on the tool bar for an item that can be turned ------------
// thiscall, ret 0x14, gives this: its constructor. Made (0x583EF0) with its full name in its scope (its kind's own at 0x13CDF38), keeping
// what it is of (+0x270) and the item (+0x274); a "Rotate" part (+0x278) named in it and placed on the tool bar, the title (a text given by
// value, +0x27C) kept, the tool bar's object told; the item's own part (+0x40) given to it, and it laid out.
static volatile long g_rotating_windows;
static Window *__fastcall rotating_window_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t of, uint8_t *item,
                                                TextBlock *title) {
    g_rotating_windows++;
    const uint32_t own_scope = 0x13cdf38;
    make_as(0x583ef0, self, own_scope, scope, name, 0u, 0x30u, 0u, 0u);
    self->at(0) = 0xf91558, self->at(4) = 0xf91540, self->at(0x11c) = 0xf91538, self->at(0x124) = 0xf91530;
    self->at(0x270) = of, self->at(0x274) = (uint32_t)(uintptr_t)item;
    Window *rotate = nullptr;
    if (void *const p = memory(0x148)) {
        const Text text(wide_text(name_at(0xf34b28)));
        Text full;
        const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
        rotate = call<Window *, uint32_t, const Text *, uint8_t *>(0x62aca0, p, 0, named, (uint8_t *)self + 0x124);
    }
    self->at(0x278) = (uint32_t)(uintptr_t)rotate;
    self->at(0x27c) = (uint32_t)(uintptr_t)title, title->holders++;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    {
        const NamedPicture off(0xf34afc), on(0xf34ae0);
        call<void, uint32_t, Window *, uint32_t, uint32_t>(0x63b400, tool_bar(), 1, rotate, (uint32_t)(uintptr_t)on.found,
                                                           (uint32_t)(uintptr_t)off.found);
    }
    uint8_t *const told = (uint8_t *)(uintptr_t)game(0x1313c88);
    *(uint32_t *)(told + 0x20) = 1, told[0x24] = 0;
    call<void, uint8_t *>(0x582a30, self, item ? item + 0x40 : nullptr);
    call<void>(0x5f76f0, self);
    let_go(title);
    return self;
}
static const uint8_t rotating_window_original[] = {0x6a, 0xff, 0x68, 0x6d, 0x54, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("RotatingWindow::Build", 0xa8c7b0, rotating_window_original, &rotating_window_build, &g_rotating_windows);

// ---- AnimalChoices::Build(this, scope, name, on, of) (0xBA8320): the tool bar's window of buttons for what can be placed for animals -----------
// thiscall, ret 0x10, gives this: its constructor. Made (0x63B780) with its full name in its scope (its kind's own at 0x13D061C); what it is
// of (+0xE0) and its view (+0xDC, 0xB90D30); a list of buttons (+0xE4) filled by the object at 0x13D0200 (told, as 0x10F2AD0 = 2, through
// the window's listener at +0xD8); a "Rotate" part (+0xFC) on the view's own part (+0x124). The buttons are set out in pairs, 50 apart from
// 25 across and 50 down, each its own size; the window made as wide as the furthest one and 8 more, as tall as it was.
static volatile long g_animal_choices;
static Window *__fastcall animal_choices_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint32_t of) {
    g_animal_choices++;
    const uint32_t own_scope = 0x13d061c;
    make_as(0x63b780, self, own_scope, scope, name, on);
    self->at(0xd8) = 0xf978b8;
    self->at(0) = 0xf9d4c0, self->at(4) = 0xf9d4a8, self->at(0xd8) = 0xf9d4a4;
    void *const view_memory = memory(0x290);
    Window *const view = view_memory ? call<Window *, uint32_t, uint32_t, uint32_t>(0xb90d30, view_memory, 0, 0, of) : nullptr;
    self->at(0xe0) = of, self->at(0xdc) = (uint32_t)(uintptr_t)view;
    {   // the list: empty, its end at +0xF0
        uint32_t *const list = &self->at(0xe4);
        list[2] = 0, list[5] = 0, list[1] = 0, list[0] = (uint32_t)(uintptr_t)&list[3], list[4] = (uint32_t)(uintptr_t)list, list[3] = 0;
    }
    Window *rotate = nullptr;
    if (void *const p = memory(0x148)) {
        uint8_t *const on_view = view ? (uint8_t *)view + 0x124 : nullptr;
        const Text text(wide_text(name_at(0xf34b28)));
        Text full;
        const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(own_scope));
        rotate = call<Window *, uint32_t, const Text *, uint8_t *>(0x62aca0, p, 0, named, on_view);
    }
    self->at(0xfc) = (uint32_t)(uintptr_t)rotate;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    *(uint32_t *)(uintptr_t)0x10f2ad0 = 2;
    call<void, void *>(0xb92850, (void *)(uintptr_t)game(0x13d0200), &self->at(0xd8));
    float furthest = 0;
    int at = -1;
    for (uint8_t *node = *(uint8_t **)&self->at(0xe4); *(uint32_t *)node && node; node = *(uint8_t **)node) {
        Window *const button = *(Window **)(node + 8);
        at++;
        const Exact across = (Exact)(at / 2) * 50.0f + 25.0f, down = 50.0f - (Exact)(at % 2) * 50.0f;
        const float tall = kept((Exact)*(float *)&button->at(0x88) - *(float *)&button->at(0x80));
        const Exact wide = (Exact)*(float *)&button->at(0x84) - *(float *)&button->at(0x7c);
        float place[4] = {(float)across, (float)down, (float)(across + wide), (float)(tall + down)};
        call<void, uint32_t, Window *, float *>(0x6b1640, button, 6, self, place);
        const float right = *(float *)&(*(Window **)(node + 8))->at(0x84);
        if (right > furthest) furthest = right;
    }
    {
        const Exact tall = (Exact)*(float *)&self->at(0x88) - *(float *)&self->at(0x80);
        const float left = *(float *)&self->at(0x7c), top = *(float *)&self->at(0x80);
        float place[4] = {left, top, (float)((Exact)left + furthest + 8.0f), (float)((Exact)top + tall)};
        call<void, float *>(0x6afaf0, self, place);
    }
    uint8_t *const told = (uint8_t *)(uintptr_t)game(0x1313c88);
    *(uint32_t *)(told + 0x20) = 2, told[0x24] = 0;
    {
        const NamedPicture off(0xf34afc), lit(0xf34ae0);
        call<void, uint32_t, Window *, uint32_t, uint32_t>(0x63b400, tool_bar(), 0, rotate, (uint32_t)(uintptr_t)lit.found,
                                                           (uint32_t)(uintptr_t)off.found);
    }
    return self;
}
static const uint8_t animal_choices_original[] = {0x6a, 0xff, 0x68, 0xc2, 0xb7, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AnimalChoices::Build", 0xba8320, animal_choices_original, &animal_choices_build, &g_animal_choices);
