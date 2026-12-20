// Hand-written rewrites, batch 9l: the pages about guests and rides on the side bar, the terrain painter's, and more of the
// editors' windows made whole. Tests in tools/equiv/tests/hand9l.inc.
#include "window_pages.h"

// ---- what the pages about a guest, a group and a ride are made of -------------------------------------------------------------------------
namespace {
struct Page {                            // what opens it and its button, kept next to each other in what has the pages
    uint32_t at;
    Opener::Kind kind;
    uint32_t called, help, place, picture;
};
enum { kButtonAfter = 0x50 };            // (its button's place after its opener's)
struct Pages {
    uint8_t *self;
    uint32_t own_scope;
    Window *&part(uint32_t at) const { return *(Window **)(self + at); }
    uint32_t &at(uint32_t offset) const { return *(uint32_t *)(self + offset); }
    Opener *opener(const Page &p) const { return (Opener *)(self + p.at); }
    Window *button(const Page &p) const { return part(p.at + kButtonAfter); }
    void make(const Page &p, const void *about) const {
        opener(p)->make(side_bar(), about, p.kind);
        part(p.at + kButtonAfter) = new_opener_button(opener(p), p.called, own_scope);
    }
    void give(const Page &p) const { give_place(side_bar(), p.place, button(p), p.picture); }
    // as if its button had been pressed
    void open(const Page &p) const { own<void, Window *>(self + p.at + 4, 4, button(p)); }
    // what all of these begin with: the side bar is told, and what is shown is referred to
    void begin(const uint8_t *about) const {
        at(0) = 0xf2694c;
        call<void, void *>(0x63d060, self + 4, side_bar());
        call<void, const void *, void *>(0x7fade0, self + 0xc, about ? about + 4 : nullptr, self);
    }
    void show_view(Window *view) const { call<void, Window *>(0x63a8e0, side_bar(), view); }
};
const uint32_t kPageNow = 0x10eeb70;     // (the number of the guest's page last looked at)
}   // namespace

// ---- GroupPages::Build(this, scope, guest, group) (0x652C50): the pages about a group of guests ------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. The photo has a place only when the group has one.
static volatile long g_group_pages;
static uint8_t *__fastcall group_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *guest, uint8_t *group) {
    g_group_pages++;
    const uint32_t own_scope = 0x12f8058;
    enum { kRides, kStats, kCash, kMembers, kPages };
    static const Page pages[kPages] = {{0x24, {0xf4b634, 0xf4b620, 0xf4b5f4}, 0xf32a8c, 0xf4c4d8, 1, 0x13005a4},
                                       {0x78, {0xf4b680, 0xf4b66c, 0xf4b640}, 0xf3766c, 0xf4c4bc, 2, 0x12fd258},
                                       {0xcc, {0xf4b6cc, 0xf4b6b8, 0xf4b68c}, 0xf4c440, 0xf4c4a0, 3, 0x12feb2c},
                                       {0x120, {0xf4a688, 0xf4a674, 0xf4a648}, 0xf4c438, 0xf4c480, 4, 0x13013f8}};
    const Pages in = {self, own_scope};
    in.begin(guest);
    in.at(0) = 0xf4b170;
    in.at(4) = 0xf4b16c;
    in.at(0xc) = 0xf4b164;
    for (int k = kRides; k <= kCash; k++) in.make(pages[k], guest);
    // (the members' opener knows the group too, which is kept where the others have their button)
    const Page &members = pages[kMembers];
    Window *&members_button = in.part(0x174), *&photo = in.part(0x178), *&view = in.part(0x17c);
    in.opener(members)->make(side_bar(), guest, members.kind);
    in.at(0x170) = (uint32_t)(uintptr_t)group;
    members_button = new_opener_button(in.opener(members), members.called, own_scope);
    photo = new_in_scope(0x140, 0xf4c51c, own_scope, 0x6484f0, guest);
    if (void *const p = memory(0xd4)) {
        const Text text(wide_text(name_at(0xf4c3b4)));
        const NamedPicture nobody(0xf4c4fc);
        Text full;
        const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(own_scope));
        const uint32_t *shown = nobody.found;
        call<void>(0x431360, &shown);
        view = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x69a4d0, p, 0, named, nobody.found[2], 1);
    } else view = nullptr;
    if (!scope) registered_now(own_scope);

    for (int k = kRides; k <= kCash; k++) set_help(in.button(pages[k]), pages[k].help, ask);
    set_help(members_button, members.help, ask);
    set_help(photo, 0xf4c464, ask);
    for (int k = kRides; k <= kCash; k++) in.give(pages[k]);
    give_place(side_bar(), members.place, members_button, members.picture);
    if (group[0x544]) give_place(side_bar(), 5, photo, 0x130304c);
    in.show_view(view);
    own<void, Window *>(self + members.at + 4, 4, members_button);
    return self;
}
static const uint8_t group_pages_original[] = {0x6a, 0xff, 0x68, 0x95, 0x42, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GroupPages::Build", 0x652c50, group_pages_original, &group_pages_build, &g_group_pages);

// ---- PersonPages::Build(this, scope, person) (0x6512A0): the pages about a person that all of them have ------------------------------------
// thiscall, ret 8, gives this: its constructor. The page last looked at is opened again, if it is one of these.
static volatile long g_person_pages;
static uint8_t *__fastcall person_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *person) {
    g_person_pages++;
    const uint32_t own_scope = 0x12f801c, listener = 0x24;
    enum { kPages = 4 };
    static const Page pages[kPages] = {{0x30, {0xf4b3d4, 0xf4b3c0, 0xf4b394}, 0xf4c3cc, 0xf4c39c, 0, 0x1301158},
                                       {0x84, {0xf4b420, 0xf4b40c, 0xf4b3e0}, 0xf485ac, 0xf4c380, 1, 0x1304044},
                                       {0xd8, {0xf4b46c, 0xf4b458, 0xf4b42c}, 0xf32a8c, 0xf4c360, 2, 0x13005a4},
                                       {0x12c, {0xf4b4b8, 0xf4b4a4, 0xf4b478}, 0xf4c3c0, 0xf4c344, 3, 0x13035fc}};
    const Pages in = {self, own_scope};
    in.begin(person);
    call<void, uint32_t>(0xcd2b30, self + listener, game(0x10ec9e8));
    in.at(0) = 0xf4b124;
    in.at(4) = 0xf4b120;
    in.at(0xc) = 0xf4b118;
    in.at(listener) = 0xf4b110;
    in.at(0x2c) = (uint32_t)(uintptr_t)person;
    for (const Page &p : pages) in.make(p, person);
    Window *&view = in.part(0x180);
    view = new_in_scope(0x2c0, 0xf4c3b4, own_scope, 0x670380);
    self[0x184] = 0;
    in.at(0x188) = 0;
    listen_once(scope, own_scope, 0x1400128, listener);
    for (const Page &p : pages) set_help(in.button(p), p.help, ask);
    for (const Page &p : pages) in.give(p);
    const uint32_t now = game(kPageNow);
    if (now < kPages) in.open(pages[now]);
    in.show_view(view);
    return self;
}
static const uint8_t person_pages_original[] = {0x6a, 0xff, 0x68, 0x9e, 0x3c, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PersonPages::Build", 0x6512a0, person_pages_original, &person_pages_build, &g_person_pages);

// ---- GuestPages::Build(this, scope, guest) (0x651F40): the pages about a guest: a person's, and four more --------------------------------
// thiscall, ret 8, gives this: its constructor.
static volatile long g_guest_pages;
static uint8_t *__fastcall guest_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *guest) {
    g_guest_pages++;
    const uint32_t own_scope = 0x12f8054, first = 4;
    enum { kPages = 3 };
    // (the passport's is called what the cash's is)
    static const Page pages[kPages] = {{0x18c, {0xf4b504, 0xf4b4f0, 0xf4b4c4}, 0xf3766c, 0xf4c420, 4, 0x12fd258},
                                       {0x1e0, {0xf4b550, 0xf4b53c, 0xf4b510}, 0xf4c440, 0xf4c3f0, 5, 0x12feb2c},
                                       {0x234, {0xf4b59c, 0xf4b588, 0xf4b55c}, 0xf4c440, 0xf4c3d4, 6, 0x12ff53c}};
    const Pages in = {self, own_scope};
    call<void, uint32_t, uint8_t *>(0x6512a0, self, scope ? (uint32_t)(uintptr_t)scope : game(own_scope), guest);
    in.at(0) = 0xf4b140;
    in.at(4) = 0xf4b13c;
    in.at(0xc) = 0xf4b134;
    in.at(0x24) = 0xf4b12c;
    for (const Page &p : pages) in.make(p, guest);
    Window *&group = in.part(0x288);
    group = new_in_scope(0x140, 0xf4c438, own_scope, 0x648290, guest);
    if (!scope) registered_now(own_scope);
    set_help(in.button(pages[0]), pages[0].help, ask);
    set_help(group, 0xf4c408, ask);
    set_help(in.button(pages[1]), pages[1].help, ask);
    set_help(in.button(pages[2]), pages[2].help, ask);
    in.give(pages[0]);
    give_place(side_bar(), 7, group, 0x13013f8);
    in.give(pages[1]);
    in.give(pages[2]);
    const uint32_t now = game(kPageNow) - first;
    if (now < kPages) in.open(pages[now]);
    return self;
}
static const uint8_t guest_pages_original[] = {0x6a, 0xff, 0x68, 0xbd, 0x3e, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GuestPages::Build", 0x651f40, guest_pages_original, &guest_pages_build, &g_guest_pages);

// ---- AttractionPages::Build(this, scope, attraction) (0x634FA0): the pages about a ride, a stall or another attraction -----------------------
// thiscall, ret 8, gives this: its constructor. An attraction's kind can do without some of them.
namespace {
struct AttractionKind {                  // (from the game's data)
    uint8_t pad0, version;               // +1
    uint8_t pad2[0x3e];
    uint32_t without;                    // +0x40: pages (only from version 3)
};
enum WithoutPage { kNoState = 1, kNoView = 2, kNoThoughts = 4, kNoFinances = 8, kNoCustomers = 0x10 };
}   // namespace
static volatile long g_attraction_pages;
static uint8_t *__fastcall attraction_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *attraction) {
    g_attraction_pages++;
    const uint32_t own_scope = 0x12f7e74, listener = 0x24;
    enum { kView, kFinances, kThoughts, kCustomers, kPages };
    static const Page pages[kPages] = {{0x38, {0xf47c20, 0xf47c0c, 0xf47be0}, 0xf34b30, 0xf34dc4, 0, 0x13005a4},
                                       {0x90, {0xf47928, 0xf47914, 0xf478e8}, 0xf485b8, 0xf4858c, 1, 0x12faaf4},
                                       {0xe4, {0xf47974, 0xf47960, 0xf47934}, 0xf485ac, 0xf4856c, 2, 0x1304044},
                                       {0x138, {0xf479c0, 0xf479ac, 0xf47980}, 0xf317f8, 0xf4854c, 8, 0x12fd4dc}};
    const Pages in = {self, own_scope};
    in.begin(attraction);
    call<void, uint32_t>(0xcd2b30, self + listener, game(0x10ec9e8));
    in.at(0) = 0xf47764;
    in.at(4) = 0xf47760;
    in.at(0xc) = 0xf47758;
    in.at(listener) = 0xf47750;
    Window *&view = in.part(0x2c);
    view = made(0xf8, 0x448790, attraction);
    self[0x30] = 0;
    uint8_t *&shown = *(uint8_t **)(self + 0x34);
    shown = attraction;
    // (the first page's opener has the view too, where the others have their button)
    Window *&view_button = in.part(0x8c), *&state = in.part(0x18c);
    in.opener(pages[kView])->make(side_bar(), attraction, pages[kView].kind);
    in.part(0x88) = view;
    view_button = new_opener_button(in.opener(pages[kView]), pages[kView].called, own_scope);
    for (int k = kFinances; k < kPages; k++) in.make(pages[k], attraction);
    if (void *const p = memory(0x1b4)) {
        const Text text(wide_text(name_at(0xf31614)));
        Text full;
        const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(own_scope));
        const float wide = (float)call<Exact, uint32_t>(0x63a860, side_bar(), 3);
        state = call<Window *, uint32_t, const Text *, uint8_t *, float, uint32_t>(0x5996a0, p, 0, named, attraction, wide, 0x9145);
    } else state = nullptr;
    listen_once(scope, own_scope, 0x1400128, listener);

    set_help(view_button, pages[kView].help, ask);
    set_help(in.button(pages[kFinances]), pages[kFinances].help, ask);
    set_help(in.button(pages[kThoughts]), pages[kThoughts].help, ask);
    set_help(state, 0xf34da0, ask);
    set_help(in.button(pages[kCustomers]), pages[kCustomers].help, ask);
    const auto has = [&shown](uint32_t page) {
        const AttractionKind *const kind = *(const AttractionKind *const *)(shown + 0xa8);
        return kind->version < 3 || !(kind->without & page);
    };
    if (has(kNoView)) give_place(side_bar(), pages[kView].place, view_button, pages[kView].picture);
    if (has(kNoFinances)) in.give(pages[kFinances]);
    if (has(kNoThoughts)) in.give(pages[kThoughts]);
    if (has(kNoState)) give_place(side_bar(), 4, state, 0x12faaf4);
    if (has(kNoCustomers)) in.give(pages[kCustomers]);
    if (!is_shown((Window *)tool_bar())) {
        // the page last looked at again, or the first when this attraction has no such page
        uint32_t &last = *(uint32_t *)0x10eeaac;
        const uint32_t page = last;
        const uint32_t now = call<uint8_t, uint32_t>(0x631d30, self, page) ? page : 0;
        last = now;
        call<void, uint32_t>(0x632930, self, now);
    }
    in.show_view(view);
    return self;
}
static const uint8_t attraction_pages_original[] = {0x6a, 0xff, 0x68, 0xb5, 0x01, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AttractionPages::Build", 0x634fa0, attraction_pages_original, &attraction_pages_build, &g_attraction_pages);

// ---- PaintTool::Build(this, scope, b) (0x8CC740): the tool that paints the land -------------------------------------------------------------
// thiscall, ret 8, gives this: its constructor. Two menus of what to paint with on the tool bar: the ground, and the cliffs.
static volatile long g_paint_tool;
static uint8_t *__fastcall paint_tool_build(uint8_t *self, void *, EditorScope *scope, uint32_t b) {
    g_paint_tool++;
    const uint32_t own_scope = 0x131162c, radius_shown = 0x10f0ae8;
    const Pages in = {self, own_scope};
    in.at(0) = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, tool_bar());
    in.at(0) = 0xf7af10;
    in.at(4) = 0xf7af0c;
    in.at(0xc) = b;
    Window *&editor = in.part(0x10), *&radius = in.part(0x14), *&for_developers = in.part(0x30);
    editor = new_in_scope(0x150, 0xf34420, own_scope, 0x8e5610);
    radius = new_in_scope(0x100, 0xf327d8, own_scope, 0x8cd720);
    for_developers = nullptr;
    if (!scope) registered_now(own_scope);
    call<void, float, float>(0x8cd470, radius, 1.0f, 50.0f);
    call<void, uint32_t>(0x8cd440, radius, radius_shown);
    set_tooltip(radius, 0xf7b2ac);
    call<void, Window *>(0x63a8e0, tool_bar(), radius);
    editor->at(0x140) = radius_shown;
    // (a menu, its opener and its button are kept next to each other)
    static const Opener::Kind opens = {0xf7b0b0, 0xf7b09c, 0xf7b070};
    static const struct { uint32_t at, menu, button; } menus[2] = {{0x18, 0xf7b2a0, 0xf7b294}, {0x24, 0xf7b288, 0xf7b27c}};
    for (uint32_t k = 0; k < 2; k++) {
        Window *&menu = in.part(menus[k].at);
        menu = new_in_scope(0x144, menus[k].menu, own_scope, 0x8cbeb0, editor, k);
        Opener *const opener = (Opener *)memory(sizeof(Opener));
        if (opener) opener->make(tool_bar(), menu, opens);
        *(Opener **)(self + menus[k].at + 4) = opener;
        in.part(menus[k].at + 8) = new_opener_button(opener, menus[k].button, own_scope);
    }
    Window *const base = in.part(0x20), *const cliff = in.part(0x2c);
    set_tooltip(base, 0xf7b260);
    set_tooltip(cliff, 0xf7b244);
    const auto give = [](uint32_t place, Window *w, uint32_t named) {
        const NamedPicture picture(named);
        give_place(tool_bar(), place, w, (uint32_t)(uintptr_t)picture.found);
    };
    give(4, base, 0xf7b22c);
    give(5, cliff, 0xf7b214);
    if (game(0x1103b9c)) {
        Window *const button = new_button(0, 1);
        if (button) {
            button->at(0) = 0xf7ae08;
            button->at(4) = 0xf7adf0;
            button->at(0xd4) = 0xf7addc;
            button->at(0xdc) = 0xf7add8;
        }
        for_developers = button;
        give(9, button, 0xf7b22c);
    }
    return self;
}
static const uint8_t paint_tool_original[] = {0x6a, 0xff, 0x68, 0x8b, 0x66, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PaintTool::Build", 0x8cc740, paint_tool_original, &paint_tool_build, &g_paint_tool);

// ---- AnimalViewer::Build(this, scope, name) (0xB80690): the developers' window to look at the animals' animations ------------------------------
// thiscall, ret 8, gives this: its constructor.
namespace {
// what is told of each species there is, to be put in the window's list of them
struct SpeciesHearer {
    uint32_t calls;
    Window *window;
};
void set_new_text(Entries &entries, int32_t n, uint32_t text) {
    let_go(entries.text(n));
    entries.text(n) = wide_text(name_at(text));
    entries.changed();
}
void set_c_label(Window *w, uint32_t text) { call<void, const char *>(0x67bb20, w, name_at(text)); }
}   // namespace
static volatile long g_animal_viewer;
static Window *__fastcall animal_viewer_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_animal_viewer++;
    const uint32_t own_scope = 0x13d0154;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf9be68;
    self->at(4) = 0xf9be54;
    part(0xd4) = made(0x280, 0xb433a0);
    static const uint32_t actions[5] = {0x1b, 0, 1, 2, 3};
    for (int k = 0; k < 5; k++) part(0xd8 + 4 * k) = new_button(actions[k], 1);
    for (uint32_t at = 0xec; at <= 0xf4; at += 4) part(at) = new_slider();
    part(0xf8) = new_text();
    part(0xfc) = new_text();
    for (uint32_t at = 0x100; at <= 0x10c; at += 4) part(at) = new_list();
    part(0x110) = new_tick_box();
    part(0x114) = new_tick_box();
    KeptPart *&species = *(KeptPart **)&self->at(0x118);   // (and how many)
    const int32_t &species_count = *(const int32_t *)&self->at(0x11c);
    species = nullptr;
    self->at(0x11c) = 0;
    if (!scope) registered_now(own_scope);
    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x13049e4, 0);
    Rows::put(part(0xd4), self, {0, 0, 400.0f, 400.0f});

    const SpeciesHearer hearer = {0xf9be00, self};
    call<void, const SpeciesHearer *>(0xb329f0, (void *)(uintptr_t)game(0x13ce934), &hearer);
    Entries kinds(part(0x100));
    kinds.count(species_count);
    for (int32_t k = 0; k < species_count; k++) {
        Text called;
        kinds.set(k, *call<const Text *, Text *>(0xb33590, species[k].get(0x13ce94c), &called));
    }
    kinds.select(0);
    enum { kMotions = 31 };
    Entries motions(part(0x104));
    motions.count(kMotions);
    for (int32_t k = 0; k < kMotions; k++) {
        Text called;
        motions.set(k, *((const Text *(__fastcall *)(Text *, int32_t))0xcdf1e0)(&called, k));
    }
    motions.select(0);
    Entries ages(part(0x108));
    ages.count(3);
    static const uint32_t age_names[3] = {0xf9be48, 0xf9be3c, 0xf99254};
    for (int k = 0; k < 3; k++) set_new_text(ages, k, age_names[k]);
    ages.select(0);
    Entries detail(part(0x10c));
    detail.count(4);
    static const uint32_t detail_names[4] = {0xf9be34, 0xf3ec58, 0xf9be30, 0xf9be24};
    for (int k = 0; k < 4; k++) set_new_text(detail, k, detail_names[k]);
    detail.select(0);

    const auto put = [self, part](uint32_t at, float left, float top, float right) { Rows::put(part(at), self, {left, top, right, top + 26.0f}); };
    put(0xe4, 400, 0, 500);
    set_c_label(part(0xe4), 0xf808fc);
    put(0xe8, 500, 0, 600);
    set_c_label(part(0xe8), 0xf49c64);
    put(0xd8, 600, 0, 700);
    set_c_label(part(0xd8), 0xf3d89c);
    put(0x100, 400, 60, 700);
    put(0x104, 400, 30, 700);
    put(0x108, 420, 90, 560);
    put(0x10c, 560, 90, 700);
    Window *const view = part(0xd4);
    set_c_label(part(0x110), 0xf9be1c);
    set_flag(part(0x110), &view->at(0xec), 1);
    put(0x110, 400, 120, 480);
    set_c_label(part(0x114), 0xf5b2ec);
    set_flag(part(0x114), &view->at(0xec), 2);
    put(0x114, 480, 120, 560);
    set_c_label(part(0xdc), 0xf81be4);
    set_c_label(part(0xe0), 0xf81bdc);
    const auto range = [part](uint32_t at) { goes(part(at), -1000.0f, 1000.0f, 0.033333335f); };
    Window *const speed = part(0xec), *const walk_to_run = part(0xf0), *const run_to_walk = part(0xf4);
    sets(speed, &view->at(0xf0));
    range(0xec);
    written_as(speed, 0x1f000, 0x5000);
    digits(speed, 2, 3);
    put(0xdc, 400, 150, 500);
    put(0xe0, 500, 150, 600);
    put(0xec, 600, 150, 700);
    range(0xf0);
    sets(walk_to_run, &view->at(0xf8));
    written_as(walk_to_run, 0x1f000, 0x5000);
    digits(walk_to_run, 2, 2);
    range(0xf4);
    sets(run_to_walk, &view->at(0xfc));
    written_as(run_to_walk, 0x1f000, 0x5000);
    digits(run_to_walk, 2, 2);
    set_c_text(part(0xf8), 0xf9be10);
    set_c_text(part(0xfc), 0xf9be04);
    put(0xf8, 400, 180, 480);
    put(0xf0, 480, 180, 550);
    put(0xfc, 550, 180, 630);
    put(0xf4, 630, 180, 700);
    return self;
}
static const uint8_t animal_viewer_original[] = {0x6a, 0xff, 0x68, 0xba, 0x86, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AnimalViewer::Build", 0xb80690, animal_viewer_original, &animal_viewer_build, &g_animal_viewer);

// ---- ShelterFeeding::Build(this, scope, name, a, shelter) (0xAFFC20): how often the animals of a shelter are fed ------------------------------
// thiscall, ret 0x10, gives this: its constructor.
namespace {
float wider_right(Window *a, Window *b) {
    const float x = a->right, y = b->right;
    return kept(x < y ? y : x);
}
}   // namespace
static volatile long g_shelter_feeding;
static Window *__fastcall shelter_feeding_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint8_t *shelter) {
    g_shelter_feeding++;
    const uint32_t own_scope = 0x13ce684, shown_text = 0x114;
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, a);
    self->at(0) = 0xf96d68;
    self->at(4) = 0xf96d50;
    self->at(0xd8) = (uint32_t)(uintptr_t)shelter;
    Window *&interval = part(0xdc), *&label = part(0xe0), *&cost = part(0xe4), *&keeper = part(0xe8);
    interval = new_named_in(self, own_scope, 0x578, 0xf96f58, 0x69f710);
    label = new_named_in(self, own_scope, 0x118, 0xf96f50, 0x6ab2a0, 0x210u);
    cost = new_text();
    keeper = new_named_in(self, own_scope, 0x13c, 0xf96f44, 0x67be80, 0x11u, 0x100u);
    if (!scope) registered_now(own_scope);

    Entries how_often(interval);
    how_often.count(3);
    static const uint32_t names[3] = {0xf96f1c, 0xf96ef8, 0xf96ed4};
    for (int k = 0; k < 3; k++) how_often.set(k, names[k]);
    how_often.select(*(const uint32_t *)(shelter + 0x64));
    set_help(interval, 0xf96eb4);
    Rows::put(interval, self, {10.0f, 60.0f, 140.0f, 80.0f});
    change_text_named(label, shown_text, 0xf96e94);
    Rows::put(label, self, {10.0f, 80.0f, 210.0f, 100.0f});
    set_icon(keeper, 0x1303d50, 0);
    can_press(keeper);
    set_larger(keeper);
    set_smaller(keeper);
    set_picture(keeper, 0x13038dc, 1);
    set_help(keeper, 0xf96e70);
    put_at(keeper, self, wider_right(interval, label), 60.0f);
    Text costs;
    {
        const NamedText ref(0xf96e5c);
        costs.block = wide_or_none(ref.chars());
    }
    {
        const Text place(wide_text(name_at(0xf28e58)));
        const uint32_t so_much = call<uint32_t>(0xb85780, shelter);
        Text money;
        put_in(costs, place, *((const Text *(__fastcall *)(Text *, uint32_t, uint32_t))0x6be770)(&money, so_much, 0));
    }
    change_text(cost, shown_text, costs);
    put_shown(cost, self, 10.0f, 10.0f);
    const float right = wider_right(keeper, cost);
    Layout::sides(self, self->left, self->top, (Exact)self->left + right + 30.0f, Layout::height(self) + self->top);
    *(uint32_t *)0x10f2acc = 2;
    return self;
}
static const uint8_t shelter_feeding_original[] = {0x6a, 0xff, 0x68, 0x2f, 0xea, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ShelterFeeding::Build", 0xaffc20, shelter_feeding_original, &shelter_feeding_build, &g_shelter_feeding);

// ---- AnimalDetails::Build(this, scope, name, a, animal) (0xB07670): an animal's name, when it was bought, how well it is, and its sale -------
// thiscall, ret 0x10, gives this: its constructor. Laid out from the top down.
static volatile long g_animal_details;
static Window *__fastcall animal_details_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint8_t *animal) {
    g_animal_details++;
    const uint32_t own_scope = 0x13ce6a8, shown_text = 0x114;
    const float tall = 20.0f, apart = 25.0f, left = 95.0f, right = 275.0f;
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, a);
    self->at(0) = 0xf974d8;
    self->at(4) = 0xf974c4;
    Text &called = *(Text *)&self->at(0xd8);
    called.block = no_wide_text();
    refer_to_object((Reference *)&self->at(0xdc), animal);
    self->at(0xdc) = 0xf975cc;
    self->at(0xf0) = (uint32_t)(uintptr_t)animal;
    *(uint8_t *)&self->at(0xf4) = 1;
    const auto named = [self](uint32_t size, uint32_t name, uint32_t maker, auto... a) { return new_named_in(self, own_scope, size, name, maker, a...); };
    Window *&name_shown = part(0xf8), *&bought_label = part(0xfc), *&bought = part(0x100), *&condition_label = part(0x104), *&condition = part(0x108), *&sell = part(0x10c);
    name_shown = named(0x118, 0xf2a894, 0x6ab2a0, 0x18u);
    bought_label = named(0x118, 0xf9761c, 0x6ab2a0, 0x1cu);
    bought = named(0x15c, 0xf97610, 0x6a1b50, 0x6810u);
    condition_label = named(0x118, 0xf97600, 0x6ab2a0, 0x1cu);
    condition = named(0x110, 0xf975f4, 0x6a3540, 0u, 0u);
    sell = named(0x13c, 0xf975ec, 0x67be80, 0x11u, 0x100u);
    if (!scope) registered_now(own_scope);

    float y = kept(Layout::height(self) - tall);
    {
        Text now;
        take(called, *call<const Text *, Text *>(0xb073b0, animal, &now));
    }
    change_text(name_shown, shown_text, called);
    Rows::put(name_shown, self, {left, y, right, (float)((Exact)y + tall)});
    const auto row = [&](Window *label, uint32_t says) {
        y = kept((Exact)y - apart);
        change_text(label, shown_text, Text(kept_text(says)));
        const float bottom = kept((Exact)y + tall);
        Rows::put(label, self, {5.0f, y, 85.0f, bottom});
        return bottom;
    };
    float bottom = row(bought_label, 0x1303364);
    number(bought, 0x154) = number(animal, 0xb8);
    Rows::put(bought, self, {left, y, right, bottom});
    bottom = row(condition_label, 0x12fa354);
    condition->at(0x104) = game(0x10f270c);
    condition->at(0x108) = game(0x10f2714);
    call<void, float, float>(0x6a2b80, condition, 0, 1.0f);
    call<void, void *>(0x6a3120, condition, animal + 0x110);
    const auto help = [](Window *w, uint32_t says) {
        const Text text(kept_text(says));
        call<void, const Text *>(0x6ae070, w, &text);
    };
    help(condition, 0x12ff6b0);
    Rows::put(condition, self, {left, y, 175.0f, bottom});
    const float x = kept((Exact)bought->right - 36.0f - 5.0f);
    set_larger(sell);
    set_smaller(sell);
    can_press(sell);
    set_icon_named(sell, 0xf975d4, 1);
    set_picture(sell, 0x13038dc, 1);
    help(sell, 0x12f927c);
    put_at(sell, self, x, 41.0f);
    Layout::sides(self, self->left, self->top, (Exact)self->left + bought->right, Layout::height(self) + self->top);
    return self;
}
static const uint8_t animal_details_original[] = {0x6a, 0xff, 0x68, 0x78, 0xf7, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AnimalDetails::Build", 0xb07670, animal_details_original, &animal_details_build, &g_animal_details);

// ---- StaffPanel::Build(this, scope, name, a, b) (0x7F3260): the list of the staff, and the buttons that hire ---------------------------------
// thiscall, ret 0x10, gives this: its constructor.
static volatile long g_staff_panel;
static Window *__fastcall staff_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t a, uint32_t b) {
    g_staff_panel++;
    const uint32_t own_scope = 0x130ab5c;
    const float gap = 2.0f, wide = 330.0f;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf74508;
    self->at(4) = 0xf744f4;
    self->at(0xd4) = b;
    *(uint8_t *)&self->at(0xd8) = a;
    self->at(0xdc) = 0x2f;
    Window *&list = part(0xe0);
    list = made(0x1bc, 0x7f2f00);
    if (!scope) registered_now(own_scope);

    Window *const filter = new_title(0xf74998);
    put_shown(filter, self);
    Window *const hire = new_title(0xf74988);
    {
        const float below = filter->bottom;
        float room[4];
        const float *const s = Rows::size(hire, room);
        put_box(hire, self, 0, (Exact)below + 6.0f, s[0], s[1]);
    }
    float x = kept((Exact)filter->right + gap);
    if (gap + (Exact)hire->right > x) x = kept((Exact)hire->right + gap);
    call<void, Window *, float, float>(0x7f1280, list, self, x, kept(((Exact)filter->bottom + filter->top) * 0.5f));

    // one for each kind of staff; the animals' keepers with Wild! alone
    enum { kKeeper = 4 };
    static const uint32_t hires[5] = {0xf74978, 0xf74968, 0xf74954, 0xf74940, 0xf7492c};
    const auto hire_button = [&](uint32_t k) { return new_named_in(self, own_scope, 0x140, hires[k], 0x7f2a50, k); };
    Window *last = hire_button(0);
    put_at(last, self, x, hire->top);
    const auto next = [&](uint32_t k) {
        Window *const w = hire_button(k);
        put_box(w, self, (Exact)last->right + gap, hire->top, Layout::width(w), kept(Layout::height(w)));
        last = w;
    };
    for (uint32_t k = 1; k < kKeeper; k++) next(k);
    if (expansions() >> 1 & 1) next(kKeeper);

    Window *const expand = new_named_in(self, own_scope, 0x13c, 0xf74920, 0x67be80, 0x4602528u, 1u);
    set_picture(expand, 0x12fc460, 1);
    set_tooltip(expand, 0xf74908);
    Window *const contract = new_named_in(self, own_scope, 0x13c, 0xf748fc, 0x67be80, 0x4602529u, 1u);
    set_picture(contract, 0x12fe7ec, 1);
    set_tooltip(contract, 0xf748e4);
    Window *const all = new_title(0xf748d4);
    fit_here(all);
    put_at(contract, self, wide - Layout::width(contract), 0);
    put_at(expand, self, wide - Layout::width(expand), (Exact)contract->bottom + 1.0f);
    put_at(all, self, (Exact)expand->left - gap - Layout::width(all), 0);
    Rows::put(list, self, {0, 40.0f, wide, 272.0f});
    return self;
}
static const uint8_t staff_panel_original[] = {0x6a, 0xff, 0x68, 0x79, 0xa9, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StaffPanel::Build", 0x7f3260, staff_panel_original, &staff_panel_build, &g_staff_panel);

// ---- SkyPanel::Build(this, scope, name) (0x9DFBA0): the park's fence, and the land beyond it ------------------------------------------------
// thiscall, ret 8, gives this: its constructor.
namespace {
// the land beyond the park, made when it is first asked for, and begun if it has not been
void need_background() {
    const auto there = [] { return (uint8_t *)(uintptr_t)game(0x1341864); };
    if (there()) return;
    if (void *const p = memory(0x460)) call<void, uint32_t, uint32_t, uint32_t>(0x9e51d0, p, 0, 0, 0);
    if (!(there()[0x2c] & 1)) call<void>(0x800860, there());
}
}   // namespace
static volatile long g_sky_panel;
static Window *__fastcall sky_panel_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_sky_panel++;
    const uint32_t own_scope = 0x134184c, fences = 0xe0;
    enum { kBackgrounds = 8 };
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf858d8;
    self->at(4) = 0xf858c4;
    Window *&label = part(0xd4), *&list = part(0xd8), *&no_fence = part(0xdc), *&fence = part(0x12c);
    label = new_title(0xf85ae8);
    list = new_list();
    no_fence = new_button(0x15, 0x100);
    call<void, uint32_t>(0x70a0f0, &self->at(fences), 0);
    fence = made(0x164, 0x6a2620, &self->at(fences + 4), 0x8000u);
    if (!scope) registered_now(own_scope);
    const auto button = [self](Window *w, uint32_t icon, float left, uint32_t tip) {
        set_larger(w);
        set_smaller(w);
        can_press(w);
        set_icon(w, icon, 1);
        set_picture(w, 0x13038dc, 1);
        put_at(w, self, left, 0);
        set_tooltip(w, tip);
    };
    button(fence, 0x1302508, 0, 0xf85ad4);
    button(no_fence, 0x12fbab8, 32.0f, 0xf85ac0);

    need_background();
    Entries backgrounds(list);
    backgrounds.count(kBackgrounds);
    static const uint32_t names[kBackgrounds] = {0xf85aa0, 0xf85a80, 0xf85a64, 0xf85a48, 0xf85a28, 0xf85a08, 0xf859e8, 0xf859cc};
    for (int k = 0;; k++) {
        need_background();
        if (k >= kBackgrounds) break;
        backgrounds.set(k, names[k]);
    }
    backgrounds.select(game(0x1341868));
    {
        const float below = fence->bottom, left = fence->left;
        float room[4];
        const float *const s = Rows::size(label, room);
        put_box(label, self, left, (Exact)below + 5.0f, s[0], s[1]);
    }
    float room[4];
    const float *const s = Rows::list_size(list, room);
    put_box(list, self, (Exact)label->right + 5.0f, label->top, s[0], Layout::height(label));
    return self;
}
static const uint8_t sky_panel_original[] = {0x6a, 0xff, 0x68, 0x7d, 0x62, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SkyPanel::Build", 0x9dfba0, sky_panel_original, &sky_panel_build, &g_sky_panel);

// ---- ScenarioRules::Build(this, scope, name) (0x70A6F0): what a scenario does not allow, and how hard it is -----------------------------------
// thiscall, ret 8, gives this: its constructor.
static volatile long g_scenario_rules;
static Window *__fastcall scenario_rules_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_scenario_rules++;
    const uint32_t own_scope = 0x13061f8;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    call<void>(0x441030, &self->at(0xd4));
    self->at(0) = 0xf691e8;
    self->at(4) = 0xf691d4;
    self->at(0xd4) = 0xf691d0;
    for (uint32_t at = 0xe4; at <= 0xf4; at += 4) part(at) = new_tick_box();
    Window *&label = part(0xf8), *&list = part(0xfc);
    label = new_title_kept(0x13012c4);
    list = new_list();
    if (!scope) registered_now(own_scope);

    // (the third is made as large as the first: so the game has it)
    static const struct { uint32_t at, flag, says; float top; uint32_t as_large_as; } boxes[5] = {
        {0xe4, 2, 0x12f9110, 100.0f, 0xe4}, {0xe8, 4, 0x12f87a8, 80.0f, 0xe8}, {0xec, 8, 0x12fd8d4, 60.0f, 0xe4}, {0xf0, 0x10, 0x12fca2c, 40.0f, 0xf0},
        {0xf4, 0x20, 0x13027cc, 20.0f, 0xf4}};
    for (const auto &b : boxes) {
        set_flag(part(b.at), (void *)(uintptr_t)(scenario() + 0x5c), b.flag);
        label_with(part(b.at), Text(kept_text(b.says)));
        float room[4];
        const float *const s = Rows::size(part(b.as_large_as), room);
        put_box(part(b.at), self, 0, b.top, s[0], s[1]);
    }
    put_shown(label, self);
    enum { kEntries = 10 };
    static const uint32_t says[kEntries] = {0x12fe760, 0x12f9ef4, 0x12ff410, 0x12fa1b0, 0x1302d0c, 0x12faa70, 0x12fd084, 0x12f8d74, 0x12ff42c, 0x1300034};
    Entries entries(list);
    entries.count(kEntries);
    for (int k = 0; k < kEntries; k++) entries.set(k, Text(kept_text(says[k])));
    const uint32_t weather = game(0x1341930);
    entries.select(*(const uint32_t *)(uintptr_t)((weather ? weather : ((uint32_t(__cdecl *)())0x9ead70)()) + 0x58));
    float room[4];
    const float after = Rows::size(label, room)[0];
    const float *const s = Rows::list_size(list, room);
    put_box(list, self, (Exact)after + 10.0f, 0, s[0], s[1]);
    return self;
}
static const uint8_t scenario_rules_original[] = {0x6a, 0xff, 0x68, 0xdc, 0xa1, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ScenarioRules::Build", 0x70a6f0, scenario_rules_original, &scenario_rules_build, &g_scenario_rules);

// ---- FireworkMixer::Build(this, scope, name, a) (0x9B0CA0): where a firework is put together from its effects ----------------------------------
// thiscall, ret 0xC, gives this: its constructor. Trees of three kinds of effects, and a designer for each.
namespace {
const Text &numbered(Text &to, uint32_t name, const Text &n) { return *((const Text *(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&to, name_at(name), &n); }
Window *new_effect_tree(Window *self, uint32_t own_scope, int32_t k) {
    void *const p = memory(0xe8);
    if (!p) return nullptr;
    Text number, type;
    const Narrow type_name(numbered(type, 0xf82cf4, written_number(number, k)));
    struct Ref {
        uint32_t room[16];
        const uint32_t *found;
        explicit Ref(const Text &name) {
            const uint32_t table = ((uint32_t(__cdecl *)())0x454800)();
            found = call<const uint32_t *, const Text *, uint32_t, uint32_t>(0x410c90, room, &name, table, 1);
        }
        ~Ref() { call<void>(0xbd1880, room); }
    } const ref(type_name);
    TextBlock *const title = wide_or_none((const uint16_t *)(uintptr_t)ref.found[2]);   // (the maker's to let go)
    Text number_too, root, full;
    const Text &named = numbered(root, 0xf82cdc, written_number(number_too, k));
    const Text *const all = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &named, self, game(own_scope));
    return call<Window *, uint32_t, const Text *, Window *, TextBlock *>(0x9aa8a0, p, 0, all, self, title);
}
Window *new_designer(uint32_t action, uint32_t title, uint32_t glyph, uint32_t tip) {
    void *const p = memory(0xe0);
    if (!p) return nullptr;
    const Text title_text(wide_text(name_at(title))), glyph_text(wide_text(name_at(glyph))), tip_text(wide_text(name_at(tip)));
    return call<Window *, uint32_t, uint32_t, uint32_t, const Text *, const Text *, const Text *>(0x9aadd0, p, 0, 0, action, &tip_text, &glyph_text, &title_text);
}
struct WindowArray {
    Window **of;
    int32_t count;
    void make(int32_t n) {
        if (of) {
            ((void(__cdecl *)(void *))0xbce010)(of);
            of = nullptr;
        }
        of = (Window **)((void *(__cdecl *)(uint32_t))0xbcdfd0)(n * 4);
        count = n;
    }
};
struct Effects {                         // (all the effects there are, each to know the mixer)
    uint8_t pad0[0xc];
    Window **of;                         // +0x0C
    int32_t count;
    uint32_t pad14;
    Window *mixer;                       // +0x18
};
}   // namespace
static volatile long g_firework_mixer;
static Window *__fastcall firework_mixer_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a) {
    g_firework_mixer++;
    const uint32_t own_scope = 0x1341410, frame_scope = 0x1341428, listener = 0xd4;
    enum { kTypes = 3 };
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    hears(self, listener);
    self->at(0xe0) = 0;
    self->at(0) = 0xf82898;
    self->at(4) = 0xf82880;
    self->at(0xd4) = 0xf82878;
    self->at(0xdc) = 0xf82864;
    self->at(0xe4) = a;
    part(0xe8) = made(0x16c, 0x6a43e0, 0u);
    Window *const frame = new_plain_window(0xd8, frame_scope);
    if (frame) {
        frame->at(0) = 0xf82558;
        frame->at(4) = 0xf82540;
        frame->at(0xd4) = (uint32_t)(uintptr_t)self;
        registered_now(frame_scope);
    }
    part(0xec) = frame;
    for (uint32_t at = 0xf0; at <= 0x10c; at += 4) self->at(at) = 0;
    *(TextBlock **)&self->at(0x110) = wide_text(name_at(0xf264ad));
    part(0x11c) = made(0xd4, 0x6af7e0);
    self->at(0x120) = 0;
    self->at(0x124) = 0;
    *(uint8_t *)&self->at(0x128) = 0;
    listen_once(scope, own_scope, 0x1400128, listener);

    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x13019fc, 0);
    set_colour(self, 0xff56abe4);
    WindowArray &trees = *(WindowArray *)&self->at(0xf0), &designers = *(WindowArray *)&self->at(0xf8);
    trees.make(kTypes);
    designers.make(kTypes);
    for (int32_t k = 0; k < kTypes; k++) {
        Window *const tree = new_effect_tree(self, own_scope, k);
        trees.of[k] = tree;
        designers.of[k] = nullptr;
    }
    static const struct { uint32_t action, title, glyph, tip; } designs[kTypes] = {
        {0xea01ebe, 0xf59568, 0xf8146c, 0xf82cb8}, {0xea01ebc, 0xf82ca4, 0xf81480, 0xf82c84}, {0xea01ebd, 0xf82c6c, 0xf81494, 0xf82c48}};
    for (int32_t k = 0; k < kTypes; k++) {
        Window *const designer = new_designer(designs[k].action, designs[k].title, designs[k].glyph, designs[k].tip);
        designers.of[k] = designer;
    }
    Window *&ok = part(0x108), *&cancel = part(0x10c), *&behind = part(0x11c);
    part(0x104) = made(0x198, 0x9ae410, 0x100u);
    ok = new_named_in(self, own_scope, 0x13c, 0xf79dcc, 0x67be80, 0x14u, 1u);
    cancel = new_named_in(self, own_scope, 0x13c, 0xf4f730, 0x67be80, 0x15u, 1u);
    set_tooltip(ok, 0xf48cb8);
    set_tooltip(cancel, 0xf48ca4);
    const auto dress = [](Window *w, uint32_t icon) {
        can_press(w);
        set_icon(w, icon, 0);
        set_picture(w, 0x12f87c4, 1);
    };
    dress(ok, 0x1304f94);
    ok->at(0x94) |= 0x400000;
    dress(cancel, 0x12fcbe4);
    call<void, uint32_t, uint32_t>(0x6b0230, behind, 0x13049e4, 0);
    set_colour(behind, 0xffffffff);
    static const uint32_t shown[5] = {0x11c, 0xe8, 0x104, 0x108, 0x10c};
    for (uint32_t at : shown) part.add(at);
    Effects *const effects = (Effects *)(uintptr_t)game(0x1341408);
    effects->mixer = self;
    for (int32_t k = 0; k < effects->count; k++) effects->of[k]->at(0xe0) = (uint32_t)(uintptr_t)self;
    call<void>(0x9aa0a0, self);
    return self;
}
static const uint8_t firework_mixer_original[] = {0x6a, 0xff, 0x68, 0x68, 0x21, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FireworkMixer::Build", 0x9b0ca0, firework_mixer_original, &firework_mixer_build, &g_firework_mixer);

// ---- AnimalNeeds::Build(this, scope, name, a, animal) (0xB0C650): how well an animal is, need by need ----------------------------------------
// thiscall, ret 0x10, gives this: its constructor. For the developers a list of numbers; else what it thinks, its company and its shelter.
namespace {
// the animal's picture: its constructor is given a reference itself, which is in a list by its own address, so it is made right
// among the arguments
Window *new_needs_picture(void *animal) {
    void *const p = memory(0x12c);
    if (!p) return nullptr;
    void *made;
    __asm__ volatile(
        "pushl $0x18\n\t"
        "subl $0x14, %%esp\n\t"
        "movl %%esp, %%ecx\n\t"
        "movl %[of], %%edx\n\t"
        "call *%[refer]\n\t"
        "pushl $4\n\t"
        "pushl $0\n\t"
        "pushl $0\n\t"
        "movl %[self], %%ecx\n\t"
        "movl $0xb80020, %%eax\n\t"
        "call *%%eax\n\t"
        : "=a"(made)
        : [of] "S"(animal), [self] "D"(p), [refer] "b"(&refer_to_object)
        : "ecx", "edx", "memory", "cc");
    return (Window *)made;
}
}   // namespace
static volatile long g_animal_needs;
static Window *__fastcall animal_needs_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint8_t *animal) {
    g_animal_needs++;
    const uint32_t own_scope = 0x13ce6d8, listener = 0xd8, frame_scope = 0x12f8144, shown_text = 0x114, sheltered = 0xe0;
    const float left = 256.0f, right = 490.0f;
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, a);
    hears(self, listener);
    self->at(0) = 0xf978e0;
    self->at(4) = 0xf978cc;
    self->at(listener) = 0xf978c4;
    self->at(sheltered) = 0xf978c0;
    Window *&page = part(0xe4), *&frame = part(0xe8), *&numbers = part(0xec), *&thoughts = part(0x13c), *&says = part(0x140), *&shelter = part(0x144), *&company = part(0x148);
    page = nullptr;
    if (void *const p = memory(0xdc)) {
        const uint32_t page_scope = 0x1306a88;
        const NamedPicture curved(0xf3a784);
        Text full;
        const Text *const named = call<const Text *, uint32_t>(0x41c740, &full, game(page_scope));
        page = call<Window *, uint32_t, const Text *, const uint32_t *, uint32_t>(0x69a280, p, game(page_scope), named, curved.found, 0);
    }
    if (page) {
        page->at(0) = 0xf4b6f0;
        page->at(4) = 0xf4b6d8;
        page->at(0xd4) = game(0x10f273c);
        page->at(0xd8) = 1;
    }
    frame = new_plain_window(0xd4, frame_scope);
    if (frame) {
        frame->at(0) = 0xf35a00;
        frame->at(4) = 0xf359ec;
    }
    numbers = made(0x1a4, 0x665af0, 35.0f);
    refer_to_object((Reference *)&self->at(0xf0), animal);
    self->at(0xf0) = 0xf29584;
    self->at(0x104) = (uint32_t)(uintptr_t)animal;
    *(uint8_t *)&self->at(0x108) = 1;
    struct Need {
        uint32_t says, at;               // (its label, and where the animal keeps it)
        bool better_low;
    };
    enum { kNeeds = 6 };
    static const Need needs[kNeeds] = {{0x1302fc0, 0x130, false}, {0x130493c, 0x140, false}, {0x12fdd80, 0x134, true},
                                       {0x12fd060, 0x138, true},  {0x1304f5c, 0x13c, false}, {0x12ffe6c, 0x144, false}};
    const auto label = [part](int k) -> Window *& { return part(0x10c + 8 * k); };
    const auto bar = [part](int k) -> Window *& { return part(0x110 + 8 * k); };
    for (int k = 0; k < kNeeds; k++) {
        label(k) = new_title_kept(needs[k].says);
        bar(k) = made(0x110, 0x6a3540, 0u, 0u);
    }
    thoughts = new_needs_picture(animal);
    says = new_text(0x10);
    shelter = new_text(8);
    company = new_text(0x18);
    Text &shelter_called = *(Text *)&self->at(0x14c);
    shelter_called.block = no_wide_text();
    listen_once(scope, own_scope, 0x1400128, listener);

    Rows::put(page, self, {0, 0, right, 100.0f}, 7);
    Rows::put(frame, self, {0, 0, 16.0f, 100.0f});
    *(uint32_t *)0x10f2900 = 1;
    for (int k = 0; k < kNeeds; k++) {
        const float top = 85.0f - 13.0f * k;
        put_shown(label(k), page, 25.0f, top);
        Window *const b = bar(k);
        Rows::put(b, page, {177.0f, top, 240.0f, top + 11.0f});
        b->at(0x104) = 0xffa0a0a0;
        if (needs[k].better_low) call<void, float, float>(0x6a2b80, b, 1.0f, 0);
        else call<void, float, float>(0x6a2b80, b, 0, 1.0f);
        call<void, void *>(0x6a3120, b, animal + needs[k].at);
    }
    if (game(0x1103b9c)) {
        Rows::put(numbers, self, {240.0f, 19.0f, right, 100.0f});
        call<void>(0xb0aec0, self);
    } else {
        float y = 85.0f;
        Rows::put(thoughts, self, {left, 85.0f, right, 100.0f});
        Text thinks;
        call<void, Text *>(0xb0c1b0, self, &thinks);
        if (thinks.block->length) {
            y = 66.0f;
            call<void, const Text *>(0x41bea0, says, &thinks);
            Rows::put(says, self, {left, 66.0f, right, 82.0f});
        }
        Text needs_company;
        {
            const NamedText ref(0xf97b04);
            needs_company.block = wide_or_none(ref.chars());
        }
        Text so_many;
        call<void, Text *, uint32_t>(0xbbee40, animal + 0xd8, &so_many, 2);
        {
            const Text place(wide_text(name_at(0xf97af8)));
            Text filled;
            take(needs_company, *((const Text *(__fastcall *)(Text *, const Text *, const Text *, const Text *))0xcd25c0)(&filled, &needs_company, &place, &so_many));
        }
        change_text(company, shown_text, needs_company);
        y = kept((Exact)y - 16.0f);
        Rows::put(company, self, {left, y, right, (float)((Exact)y + 16.0f)});
        y = kept((Exact)y - 32.0f);
        call<void, void *>(0xb92850, (void *)(uintptr_t)game(0x13d0200), &self->at(sheltered));
        Text needs_shelter;
        {
            const NamedText ref(0xf97adc);
            needs_shelter.block = wide_or_none(ref.chars());
        }
        {
            const Text place(wide_text(name_at(0xf97acc)));
            put_in(needs_shelter, place, shelter_called);
        }
        change_text(shelter, shown_text, needs_shelter);
        Rows::put(shelter, self, {left, y, right, (float)((Exact)y + 32.0f)});
    }
    Layout::sides(self, self->left, self->top, (Exact)self->left + page->right + 30.0f, Layout::height(self) + self->top);
    return self;
}
static const uint8_t animal_needs_original[] = {0x6a, 0xff, 0x68, 0x9d, 0x03, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AnimalNeeds::Build", 0xb0c650, animal_needs_original, &animal_needs_build, &g_animal_needs);

// ---- ColourMixer::Build(this, scope, name, colour, with_alpha, b) (0x67DFD0): a colour mixed from its parts ------------------------------------
// thiscall, ret 0x14, gives this: its constructor. Wider when how clear it is can be set too.
static volatile long g_colour_mixer;
static Window *__fastcall colour_mixer_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t colour, uint8_t with_alpha, uint8_t b) {
    g_colour_mixer++;
    const uint32_t own_scope = 0x12f83c8;
    const float top = 40.0f, bottom = 140.0f;
    const Parts part = {self};
    make_as(0x67dac0, self, own_scope, scope, name, 0u);
    self->at(0) = 0xf508a8;
    self->at(4) = 0xf50894;
    self->at(0xdc) = colour;
    self->at(0xe0) = 0;
    for (uint32_t at = 0xe4; at <= 0xf0; at += 4) number(self, at) = 1.0f;
    uint8_t *const flags = (uint8_t *)&self->at(0xf4);
    flags[0] = with_alpha;
    flags[1] = b;
    part(0xf8) = new_button(0x14, 0x80);
    part(0xfc) = new_button(0x15, 0x80);
    part(0x100) = new_picture_kept(0x13049e4);
    for (uint32_t at = 0x104; at <= 0x110; at += 4) part(at) = made(0x110, 0x6a3540, 1u, 1u);
    if (!scope) registered_now(own_scope);

    const float wide = flags[0] ? 95.0f : 70.0f, all = kept((Exact)wide + wide + 5.0f);
    static const uint32_t colours[4] = {0xffff0000, 0xff00ff00, 0xff0000ff, 0xffffffff};
    for (int k = 0; k < 4; k++) {
        if (k == 3 && !flags[0]) break;
        Window *const bar = part(0x104 + 4 * k);
        bar->at(0x104) = 0xff7f7f7f;
        bar->at(0x108) = colours[k];
        Rows::put(bar, self, {25.0f * k, top, 25.0f * k + 20.0f, bottom});
        call<void, float, float>(0x6a2b80, bar, 0, 1.0f);
        call<void, void *>(0x6a3120, bar, &self->at(0xe4 + 4 * k));
    }
    const Exact after = (Exact)wide + 5.0f;
    Rows::put(part(0x100), self, {(float)after, top, (float)(after + wide), bottom});
    const auto button = [&](Window *w, float from_right, uint32_t icon) {
        const Exact left = (Exact)all - from_right;
        Rows::put(w, self, {(float)left, 0, (float)(left + 40.0f), top});
        set_icon(w, icon, 0);
        can_press(w);
    };
    button(part(0xf8), 80.0f, 0x1304f94);
    button(part(0xfc), 40.0f, 0x12fcbe4);
    return self;
}
static const uint8_t colour_mixer_original[] = {0x6a, 0xff, 0x68, 0x91, 0x98, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ColourMixer::Build", 0x67dfd0, colour_mixer_original, &colour_mixer_build, &g_colour_mixer);

// ---- ScrollBar::Build(this, scope, name, a, upright) (0x6A4D20): a scroll bar, with its two buttons ----------------------------------------------
// thiscall, ret 0x10, gives this: its constructor. How it looks depends on which way it goes.
static volatile long g_scroll_bar;
static Window *__fastcall scroll_bar_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint8_t upright) {
    g_scroll_bar++;
    const uint32_t own_scope = 0x1305c84;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0xd8) = 0;
    self->at(0) = 0xf5f200;
    self->at(4) = 0xf5f1e8;
    self->at(0xd4) = 0xf5f1d4;
    self->at(0xdc) = a;
    number(self, 0xec) = 20.0f;
    if (!scope) registered_now(own_scope);
    Window *&more = part(0x104), *&less = part(0x108), *&bar = part(0x10c), *&thumb = part(0x110);
    more = new_named_in(self, own_scope, 0x13c, 0xf5f300, 0x67be80, 0xbu, 0x41u);
    less = new_named_in(self, own_scope, 0x13c, 0xf5f2f4, 0x67be80, 0xcu, 0x41u);
    if (upright) {
        self->at(0x94) |= 0x400000;
        set_picture(more, 0x1300a7c, 1);
        set_icon(more, 0x1300a74, 0);
        can_press(more);
        const uint32_t look = game(0x13037a8);
        set_looks(less, look, look);
        set_icon(less, 0x13037a0, 0);
        can_press(less);
        bar = new_picture_kept(0x12f89ec);
        thumb = new_picture_kept(0x13052dc);
    } else {
        set_picture(more, 0x1303770, 1);
        set_icon(more, 0x1303768, 0);
        can_press(more);
        set_picture(less, 0x12ffaf4, 1);
        set_icon(less, 0x12ffaec, 0);
        can_press(less);
        bar = new_picture_kept(0x12fe0ac);
        thumb = new_picture_kept(0x12fade8);
    }
    add_to(more, self, 4);
    add_to(less, self, 4);
    add_to(bar, self, 7);
    bar->at(0x94) |= 0x18;
    add_to(thumb, self, 7);
    thumb->at(0x94) |= 0x18;
    return self;
}
static const uint8_t scroll_bar_original[] = {0x6a, 0xff, 0x68, 0x9e, 0xd3, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ScrollBar::Build", 0x6a4d20, scroll_bar_original, &scroll_bar_build, &g_scroll_bar);

// ---- FrontScreen::LayOut(this) (0xA40C80): the game's menu laid out on a screen of any size ---------------------------------------------------
// thiscall: its places are those of a screen of 1024 by 768, as far as the functions asked for them go.
namespace {
struct Pair {
    float x, y;
};
struct FrontLayout {
    uint8_t *self;
    Window *part(uint32_t at) const { return *(Window **)(self + at); }
    Pair place(float x, float y) const {
        Pair room;
        return *call<const Pair *, Pair *, float, float>(0xa45310, self, &room, x, y);
    }
    Pair button_size() const {
        Pair size;
        call<void, Pair *, uint32_t, uint32_t>(0xa45700, self, &size, 4, 0);
        return size;
    }
    // a button as much smaller as the screen is, the way it is the smallest
    void shrink(Window *w) const {
        Pair room;
        const float down = call<const Pair *, Pair *>(0xa452e0, self, &room)->y, across = call<const Pair *, Pair *>(0xa452e0, self, &room)->x;
        const float by = kept(down > across ? across : down);
        set_smaller(w, kept(call<Exact, uint32_t>(0xa45180, self, 4) * by));
    }
    static void box(Window *w, const Pair &at, const Pair &size) { Layout::sides(w, at.x, at.y, (Exact)size.x + at.x, (Exact)size.y + at.y); }
};
}   // namespace
static volatile long g_front_layout;
static void __fastcall front_layout(uint8_t *self) {
    g_front_layout++;
    const FrontLayout in = {self};
    call<void>(0xa463a0, self);
    const Pair size = in.button_size();
    // two texts below one another, on a panel as tall as they need
    const auto says_in = [](Window *w, uint32_t text, uint32_t colour) {
        call<void, uint32_t>(0xbd14e0, &w->at(0xec), text);
        const uint32_t c = game(colour);
        w->at(0xe4) = c;
        w->at(0xe8) = c;
    };
    const auto tall_when = [](Window *w, float wide) { return own<Exact, float>(w, 0x24, wide); };
    Window *const first = in.part(0x264), *const second = in.part(0x268);
    says_in(first, 0x12fe854, 0x12f9570);
    const float first_tall = kept(tall_when(first, in.place(225.0f, 0).x) + 10.0f);
    if (((uint8_t(__cdecl *)())0x4533c0)()) says_in(second, 0x12fd54c, 0x12f93cc);
    else says_in(second, 0x12fc490, 0x1302388);
    const float wide = in.place(225.0f, 0).x, left_over = in.place(0, kept((Exact)260.0f - first_tall)).y;
    const Exact short_of = tall_when(second, wide) + ((Exact)size.y + size.y) - left_over;
    const float more = short_of < 0 ? 0 : kept(short_of);
    {
        const Pair corner = in.place(15.0f, 468.0f);
        const float top = kept((Exact)corner.y - more);
        const Pair large = in.place(245.0f, 260.0f);
        Layout::sides(in.part(0x27c), corner.x, top, (Exact)large.x + corner.x, (Exact)more + large.y + top);
    }
    {
        const Pair at = in.place(25.0f, kept((Exact)728.0f - first_tall)), large = in.place(225.0f, first_tall);
        in.box(first, at, large);
    }
    {
        const Pair at = in.place(25.0f, kept((Exact)468.0f - first_tall - more)), large = in.place(225.0f, kept((Exact)more + 260.0f));
        in.box(second, at, large);
    }
    // four buttons in a row from the right, then three where they are asked to be
    static const struct { uint32_t at; float along; } row[4] = {{0x274, -4.1f}, {0x278, -3.1f}, {0x26c, -2.1f}, {0x270, -1.1f}};
    for (const auto &b : row) {
        in.shrink(in.part(b.at));
        const float dx = kept((Exact)size.x * 1.2f * b.along), dy = kept((Exact)size.y * 0.4f - more);
        const Pair from = in.place(260.0f, 468.0f);
        const Pair at = {kept((Exact)dx + from.x), kept((Exact)dy + from.y)};
        in.box(in.part(b.at), at, size);
    }
    static const struct { uint32_t at, place; } others[3] = {{0x25c, 3}, {0x254, 4}, {0x258, 5}};
    for (const auto &b : others) {
        in.shrink(in.part(b.at));
        Pair at;
        call<void, Pair *, uint32_t, uint32_t, uint32_t>(0xa457a0, self, &at, 4, b.place, 0);
        in.box(in.part(b.at), at, in.button_size());
    }
}
static const uint8_t front_layout_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x3c, 0x56, 0x8b, 0xf1, 0xe8, 0x0f};
REWRITE("FrontScreen::LayOut", 0xa40c80, front_layout_original, &front_layout, &g_front_layout);
