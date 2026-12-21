// Hand-written rewrites, batch 9w: more of the pages shown from the side bar (about an animal, a guest, a staff member) and their
// like. Tests in tools/equiv/tests/hand9w.inc.
#include "window_pages.h"

namespace {
struct PageAt {                          // a page: what opens it, kept in what has the pages, and its button after it (+0x50)
    uint32_t at;
    Opener::Kind kind;
    uint32_t called;
};
struct SideBarPages {
    uint8_t *self;
    uint32_t own_scope;
    Window *&part(uint32_t at) const { return *(Window **)(self + at); }
    uint32_t &at(uint32_t offset) const { return *(uint32_t *)(self + offset); }
    Window *button(const PageAt &p) const { return part(p.at + 0x50); }
    // what all of these begin with: the side bar is told, and what is shown is referred to
    void begin(const uint8_t *about) const {
        at(0) = 0xf2694c;
        call<void, void *>(0x63d060, self + 4, side_bar());
        call<void, const void *, void *>(0x7fade0, self + 0xc, about ? about + 4 : nullptr, self);
    }
    void make(const PageAt &p, const void *about) const {
        Opener *const o = (Opener *)(self + p.at);
        o->make(side_bar(), about, p.kind);
        part(p.at + 0x50) = new_opener_button(o, p.called, own_scope);
    }
    void open(const PageAt &p) const { own<void, Window *>(self + p.at + 4, 4, button(p)); }
};
// whether the game's global object [0x1342708] has its own object marked (+0xA4): then the page last looked at is not opened again
bool kept_marked(bool global_may_be_none) {
    uint8_t **const global = *(uint8_t **volatile *)(uintptr_t)0x1342708;
    if (global_may_be_none && !global) return false;
    return *global && (*global)[0xa4];
}
}   // namespace

// ---- AnimalPages::Build(this, scope, animal, page) (0xBA6CD0): the pages about an animal -----------------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Two pages and a view; the page asked for opened (none: the first when the global object
// is marked, else the one last looked at, [0x10F2ACC]); the view shown on the side bar, told of the animal's look (0xB87720).
static volatile long g_animal_pages;
static uint8_t *__fastcall animal_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *animal, uint32_t page) {
    g_animal_pages++;
    const SideBarPages in = {self, 0x13d0604};
    static const PageAt pages[2] = {{0x24, {0xf9d284, 0xf9d270, 0xf9d244}, 0xf34b30}, {0x78, {0xf9d2d0, 0xf9d2bc, 0xf9d290}, 0xf9d2dc}};
    in.begin(animal);
    in.at(0) = 0xf9d23c, in.at(4) = 0xf9d238, in.at(0xc) = 0xf9d230;
    for (const PageAt &p : pages) in.make(p, animal);
    in.part(0xcc) = made(0x1b0, 0x813fc0);
    in.at(0xd0) = (uint32_t)(uintptr_t)animal;
    if (!scope) registered_now(in.own_scope);
    says(in.button(pages[0]), 0x1300e48);
    says(in.button(pages[1]), 0x1303a5c);
    give_place(side_bar(), 0, in.button(pages[0]), 0x12f9ac4);
    give_place(side_bar(), 1, in.button(pages[1]), 0x12ff750);
    const uint32_t open = page ? page : kept_marked(false) ? 1 : game(0x10f2acc);
    if (open == 1 || open == 2) in.open(pages[open - 1]);
    call<void, void *, uint32_t>(0x83f800, in.part(0xcc), call<void *>(0xb87720, (void *)(uintptr_t)in.at(0xd0)), 0);
    call<void, Window *>(0x63a8e0, side_bar(), in.part(0xcc));
    return self;
}
static const uint8_t animal_pages_original[] = {0x6a, 0xff, 0x68, 0x61, 0xb3, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AnimalPages::Build", 0xba6cd0, animal_pages_original, &animal_pages_build, &g_animal_pages);

// ---- GuestCashPages::Build(this, scope, guest) (0x652940): a guest's pages, and one more about their money -------------------------------------
// thiscall, ret 8, gives this: its constructor. The fourth page opened when it was the one last looked at ([0x10EEB70]).
static volatile long g_guest_cash_pages;
static uint8_t *__fastcall guest_cash_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *guest) {
    g_guest_cash_pages++;
    const SideBarPages in = {self, 0x12f7ff4};
    static const PageAt page = {0x18c, {0xf4b5e8, 0xf4b5d4, 0xf4b5a8}, 0xf3766c};
    call<void, uint32_t, uint8_t *>(0x6512a0, self, scope ? (uint32_t)(uintptr_t)scope : game(in.own_scope), guest);
    in.at(0) = 0xf4b15c, in.at(4) = 0xf4b158, in.at(0xc) = 0xf4b150, in.at(0x24) = 0xf4b148;
    in.make(page, guest);
    if (!scope) registered_now(in.own_scope);
    set_help(in.button(page), 0xf4c448, ask);
    give_place(side_bar(), 4, in.button(page), 0x12fd258);
    if (game(0x10eeb70) == 4) in.open(page);
    return self;
}
static const uint8_t guest_cash_pages_original[] = {0x6a, 0xff, 0x68, 0x5f, 0x3f, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GuestCashPages::Build", 0x652940, guest_cash_pages_original, &guest_cash_pages_build, &g_guest_cash_pages);

// ---- StaffPages::Build(this, scope, staff) (0x78D290): the pages about a staff member that all of them have --------------------------------------
// thiscall, ret 8, gives this: its constructor. Two pages and a view; the staff member knows these (+0x4F4). Unless the global object is
// marked, the page for the game's mode ([0x10EF988]: 0 the second, 1 the first) opened.
static volatile long g_staff_pages;
static uint8_t *__fastcall staff_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *staff) {
    g_staff_pages++;
    const SideBarPages in = {self, 0x1306ad0};
    static const PageAt pages[2] = {{0x30, {0xf6ef84, 0xf6ef70, 0xf6ef44}, 0xf485ac}, {0x84, {0xf6efd0, 0xf6efbc, 0xf6ef90}, 0xf2a894}};
    in.begin(staff);
    call<void, uint32_t>(0xcd2b30, self + 0x24, game(0x10ec9e8));
    in.at(0x24) = 0xf6ee20;
    in.at(0) = 0xf6ee34, in.at(4) = 0xf6ee30, in.at(0xc) = 0xf6ee28;
    in.at(0x2c) = (uint32_t)(uintptr_t)staff;
    for (const PageAt &p : pages) in.make(p, staff);
    in.part(0xd8) = new_in_scope(0x2c0, 0xf4c3b4, in.own_scope, 0x670380);
    if (!scope) registered_now(in.own_scope);
    *(uint8_t **)(staff + 0x4f4) = self;
    call<void, Window *>(0x63a8e0, side_bar(), in.part(0xd8));
    give_place(side_bar(), 1, in.button(pages[0]), 0x1304044);
    give_place(side_bar(), 0, in.button(pages[1]), 0x1301d60);
    set_tooltip(in.button(pages[0]), 0xf6de34);
    set_tooltip(in.button(pages[1]), 0xf6f288);
    if (!kept_marked(true)) {
        const uint32_t mode = game(0x10ef988);
        if (mode <= 1) in.open(pages[1 - mode]);
    }
    return self;
}
static const uint8_t staff_pages_original[] = {0x6a, 0xff, 0x68, 0x4c, 0x31, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StaffPages::Build", 0x78d290, staff_pages_original, &staff_pages_build, &g_staff_pages);

// ---- the pages about one kind of staff member: StaffPages::Build (given the scope as it is), this kind's tables, and its "Stats" page ----------
namespace {
struct StaffKind {
    uint8_t *self;
    uint32_t own_scope;
    SideBarPages in() const { return {self, own_scope}; }
    void begin(EditorScope *scope, uint8_t *staff, uint32_t t0, uint32_t t4, uint32_t tc, uint32_t t24) const {
        call<void, EditorScope *, uint8_t *>(0x78d290, self, scope, staff);
        in().at(0) = t0, in().at(4) = t4, in().at(0xc) = tc, in().at(0x24) = t24;
    }
    // the costume part: named "Costume", as wide as the side bar's place given
    Window *costume(uint8_t *staff, uint32_t place) const {
        void *const p = memory(0x1b0);
        if (!p) return nullptr;
        const Text text(wide_text(name_at(0xf6c4d8)));
        Text full;
        const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(own_scope));
        const float wide = (float)call<Exact, uint32_t>(0x63a860, side_bar(), place);
        return call<Window *, uint32_t, const Text *, uint8_t *, float>(0x7ef3d0, p, 0, named, staff, wide);
    }
    // unless the global object is marked: the page for the game's mode opened (2 the first given, 3 the second)
    void open_for_mode(const PageAt *first, const PageAt *second) const {
        if (kept_marked(true)) return;
        const uint32_t mode = game(0x10ef988);
        if (mode == 2 && first) in().open(*first);
        else if (mode == 3 && second) in().open(*second);
    }
};
}   // namespace

// ---- HandymanPages::Build(this, scope, staff) (0x78F1C0): a staff member's pages, and their stats ------------------------------------------------
static volatile long g_staff_kind_pages;
static uint8_t *__fastcall stats_staff_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *staff) {
    g_staff_kind_pages++;
    const StaffKind kind = {self, 0x1306ad4};
    static const PageAt stats = {0xdc, {0xf6f1e4, 0xf6f1d0, 0xf6f1a4}, 0xf3766c};
    kind.begin(scope, staff, 0xf6eee8, 0xf6eee4, 0xf6eedc, 0xf6eed4);
    kind.in().make(stats, staff);
    if (!scope) registered_now(kind.own_scope);
    give_place(side_bar(), 2, kind.in().button(stats), 0x12fd258);
    set_tooltip(kind.in().button(stats), 0xf59be8);
    kind.open_for_mode(&stats, nullptr);
    return self;
}
static const uint8_t stats_staff_pages_original[] = {0x6a, 0xff, 0x68, 0xec, 0x36, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("HandymanPages::Build", 0x78f1c0, stats_staff_pages_original, &stats_staff_pages_build, &g_staff_kind_pages);

// ---- EntertainerPages::Build(this, scope, staff) (0x78ED20): a staff member's pages, their stats and their costume ---------------------------------
static uint8_t *__fastcall costume_staff_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *staff) {
    g_staff_kind_pages++;
    const StaffKind kind = {self, 0x1306a94};
    static const PageAt stats = {0xdc, {0xf6f1e4, 0xf6f1d0, 0xf6f1a4}, 0xf3766c};
    kind.begin(scope, staff, 0xf6eec4, 0xf6eec0, 0xf6eeb8, 0xf6eeb0);
    kind.in().make(stats, staff);
    kind.in().part(0x130) = kind.costume(staff, 3);
    if (!scope) registered_now(kind.own_scope);
    give_place(side_bar(), 2, kind.in().button(stats), 0x12fd258);
    call<void, uint32_t, Window *>(0x63b270, side_bar(), 3, kind.in().part(0x130));
    call<void, uint32_t>(0x65aa90, kind.in().part(0x130), 2);
    set_tooltip(kind.in().part(0x130), 0xf6f2c4);
    set_tooltip(kind.in().button(stats), 0xf59be8);
    kind.open_for_mode(&stats, nullptr);
    return self;
}
static const uint8_t costume_staff_pages_original[] = {0x6a, 0xff, 0x68, 0x62, 0x36, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("EntertainerPages::Build", 0x78ed20, costume_staff_pages_original, &costume_staff_pages_build, &g_staff_kind_pages);

// ---- MascotPages::Build(this, scope, staff) (0x78F490): a staff member's pages, with a part of its own at +0xDC (0x756BC0), their stats, a
// part the staff member makes (0x7573E0) and their costume, the staff member's own (its slot 0x15C) ---------------------------------------------------
static uint8_t *__fastcall own_costume_staff_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *staff) {
    g_staff_kind_pages++;
    const StaffKind kind = {self, 0x1306ab8};
    static const PageAt stats = {0xec, {0xf6f1e4, 0xf6f1d0, 0xf6f1a4}, 0xf3766c};
    call<void, EditorScope *, uint8_t *>(0x78d290, self, scope, staff);
    call<void, uint8_t *>(0x756bc0, self + 0xdc, staff);
    kind.in().at(0) = 0xf6ef10, kind.in().at(4) = 0xf6ef0c, kind.in().at(0xc) = 0xf6ef04, kind.in().at(0x24) = 0xf6eefc;
    kind.in().at(0xdc) = 0xf6eef8;
    kind.in().make(stats, staff);
    kind.in().part(0x144) = kind.costume(staff, 4);
    if (!scope) registered_now(kind.own_scope);
    kind.in().part(0x140) = call<Window *, void *, uint32_t, uint32_t>(0x7573e0, staff, *(void **)(uintptr_t)(game(0x12f8084) + 0x28), game(kind.own_scope), 0xf);
    give_place(side_bar(), 2, kind.in().button(stats), 0x12fd258);
    call<void, uint32_t, Window *>(0x63b270, side_bar(), 3, kind.in().part(0x140));
    call<void, uint32_t, Window *>(0x63b270, side_bar(), 4, kind.in().part(0x144));
    call<void, uint32_t>(0x65aa90, kind.in().part(0x144), own<uint32_t>(staff, 0x15c));
    set_tooltip(kind.in().part(0x144), 0xf6f2dc);
    set_tooltip(kind.in().button(stats), 0xf59be8);
    kind.open_for_mode(&stats, nullptr);
    return self;
}
static const uint8_t own_costume_staff_pages_original[] = {0x6a, 0xff, 0x68, 0x06, 0x38, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MascotPages::Build", 0x78f490, own_costume_staff_pages_original, &own_costume_staff_pages_build, &g_staff_kind_pages);

// ---- MechanicPages::Build(this, scope, staff) (0x78F9F0): a staff member's pages, their stats and their tasks --------------------------------------
static uint8_t *__fastcall tasks_staff_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *staff) {
    g_staff_kind_pages++;
    const StaffKind kind = {self, 0x1306ae4};
    static const PageAt stats = {0xdc, {0xf6f230, 0xf6f21c, 0xf6f1f0}, 0xf3766c}, tasks = {0x130, {0xf6f27c, 0xf6f268, 0xf6f23c}, 0xf6f2bc};
    kind.begin(scope, staff, 0xf6ef34, 0xf6ef30, 0xf6ef28, 0xf6ef20);
    kind.in().make(stats, staff);
    kind.in().make(tasks, staff);
    if (!scope) registered_now(kind.own_scope);
    give_place(side_bar(), 2, kind.in().button(stats), 0x12fd258);
    give_place(side_bar(), 3, kind.in().button(tasks), 0x12fe4d4);
    set_tooltip(kind.in().button(tasks), 0xf6f298);
    set_tooltip(kind.in().button(stats), 0xf59be8);
    kind.open_for_mode(&stats, &tasks);
    return self;
}
static const uint8_t tasks_staff_pages_original[] = {0x6a, 0xff, 0x68, 0x00, 0x39, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MechanicPages::Build", 0x78f9f0, tasks_staff_pages_original, &tasks_staff_pages_build, &g_staff_kind_pages);

// ---- FireworksTool::Build(this, scope) (0x9A8460): the tool for fireworks shows -------------------------------------------------------------
// thiscall, ret 4, gives this: its constructor. On the tool bar: the editor (+0x8C) and what turns it (+0x94), a view (+0x98), the bases
// to fire from (+0x9C, its button +0xF4), the displays' and the mix master's pages (+0xF8 and +0x14C, buttons +0x148 and +0x19C), and
// what loads and keeps shows from the player's "Fireworks" folder (+0x1A0, +0x1A4; the load button +0x1A8). The one made before is
// destroyed; this is the one now ([0x13413EC]). Whatever the empty name finds (0xC16D10) is told the folder (its slot 0x34).
namespace {
void join_text(const Text &a, const char *b, Text &whole) { call<void, Text *, const char *>(0x403be0, (void *)&a, &whole, b); }
// a folder in the player's documents: <documents>\<the game's folder><folder>
void user_folder(const char *folder, Text &path) {
    Text product, root, slash, whole;
    const Text *const game_folder = call<const Text *>(0x458150, &product);
    join_text(*call<const Text *>(0x458130, &root), "\\", slash);
    call<void, Text *, const Text *>(0x403bb0, &slash, &whole, game_folder);
    join_text(whole, folder, path);
}
// a reference to no object, or to the object the editor shows (0x805750), and the calls it makes
void refer_kind(uint8_t *at, uint8_t *handle, uint32_t calls) {
    KindReference *const r = (KindReference *)at;
    refer(&r->to, handle);
    r->to.calls = calls;
    r->as_kind = nullptr;
    r->looked = 1;
}
// what turns what a tool holds, in a place on the tool bar (the second, unless told), with its two pictures
void rotate_and_more(Window *rotate, uint32_t place = 1) {
    const NamedPicture second(0xf34afc), first(0xf34ae0);
    call<void, uint32_t, Window *, uint32_t, uint32_t>(0x63b400, tool_bar(), place, rotate, (uint32_t)(uintptr_t)first.found, (uint32_t)(uintptr_t)second.found);
}
struct Listed {
    Listed *next;
    uint32_t pad4;
    void *what;
};
}   // namespace
static volatile long g_fireworks_tools;
static uint8_t *__fastcall fireworks_tool_build(uint8_t *self, void *, EditorScope *scope) {
    g_fireworks_tools++;
    const SideBarPages in = {self, 0x1341400};
    in.at(0) = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, tool_bar());
    in.at(0xc) = 0xf4e4a4, in.at(0x10) = 0xf31ac4;
    call<void, uint8_t *>(0x6af6c0, self + 0x14, self);
    in.at(4) = 0xf823e8, in.at(0x14) = 0xf823a4, in.at(0) = 0xf823ec, in.at(0xc) = 0xf823d8, in.at(0x10) = 0xf823d0;
    refer_kind(self + 0x34, call<uint8_t *>(0x805700, nullptr), 0xf3815c);
    refer_kind(self + 0x50, call<uint8_t *>(0x805700, nullptr), 0xf3815c);
    self[0x6c] = 0;
    refer_kind(self + 0x70, ((uint8_t * (__cdecl *)())0x805750)(), 0xf7ff18);
    in.part(0x8c) = new_in_scope(0x320, 0xf34420, in.own_scope, 0x83bd00);
    if (void *const p = memory(0x20)) in.part(0x90) = call<Window *, Window *, uint8_t *>(0x6af710, p, in.part(0x8c), self + 0x14);
    else in.part(0x90) = nullptr;
    in.part(0x94) = new_in_scope(0x148, 0xf34b28, in.own_scope, 0x62aca0, self + 0x10);
    in.part(0x98) = new_in_scope(0x1b0, 0xf4c3b4, in.own_scope, 0x813fc0);
    uint8_t *const shows = ((uint8_t * (__fastcall *)(uint32_t, uint32_t))0x8749e0)(0, 0) + 0x1f8;
    call<void, uint32_t, uint8_t *, uint8_t *, uint32_t>(0x4dd080, self + 0x9c, 0, self + 0xc, shows, 0);
    in.part(0xf4) = new_in_scope(0x164, 0xf824c8, in.own_scope, 0x6a2620, self + 0xa0, 0x9165u);   // (what opens the bases, four bytes in)
    static const PageAt pages[2] = {{0xf8, {0xf81fd0, 0xf81fbc, 0xf81f90}, 0xf824bc}, {0x14c, {0xf8201c, 0xf82008, 0xf81fdc}, 0xf824b0}};
    for (const PageAt &p : pages) {
        Opener *const o = (Opener *)(self + p.at);
        o->make(tool_bar(), self, p.kind);
        in.part(p.at + 0x50) = new_opener_button(o, p.called, in.own_scope);
    }
    in.at(0x1ac) = 0;
    listen_once(scope, in.own_scope, 0x1305d04, 0x14);
    void **const made_before = (void **)(uintptr_t)0x13413ec;
    if (void *const old = *made_before) ((void(__thiscall *)(void *, uint32_t))(*(void ***)old)[0])(old, 1);
    *made_before = self;

    Text folder;
    user_folder("\\Fireworks", folder);
    void *found;
    {
        const Text none(made_by(0xbcfb10, ""));
        found = call<void *>(0xc16d10, (void *)&none);
    }
    if (found) {
        Text copy;
        call<void, const Text *>(0xbd01c0, &copy, &folder);
        own<void, Text *>(found, 0x34, &copy);
    }
    if (void *const p = memory(0x388)) {
        Text inside;
        join_text(folder, "\\", inside);
        in.part(0x1a0) = call<Window *, uint32_t, uint32_t, const Text *, uint32_t>(0x9a5d00, p, 0, 0, &inside, 0x12ff4e8);
    } else in.part(0x1a0) = nullptr;
    if (void *const p = memory(0x2fc)) {
        Text inside;
        join_text(folder, "\\", inside);
        in.part(0x1a4) = call<Window *, uint32_t, uint32_t, const Text *, uint32_t, uint8_t *>(0x9a63c0, p, 0, 0, &inside, 0x12ff4e8, self);
    } else in.part(0x1a4) = nullptr;
    Window *const loads = in.part(0x1a4);
    in.part(0x1a8) = new_in_scope(0x164, 0xf824a8, in.own_scope, 0x6a2620, loads ? (uint8_t *)loads + 4 : nullptr, 0x8075u);
    set_tooltip(in.part(0x19c), 0xf8248c);
    change_text_named(in.part(0x19c), 0x124, 0xf8246c);
    set_tooltip(in.part(0x1a8), 0xf82454);
    set_tooltip(in.part(0xf4), 0xf8243c);
    set_tooltip(in.part(0x148), 0xf82420);
    give_place(tool_bar(), 0, in.part(0x19c), 0x12fb06c);
    rotate_and_more(in.part(0x94));
    give_place(tool_bar(), 2, in.part(0x1a8), 0x13056b0);
    give_place(tool_bar(), 3, in.part(0x148), 0x13013c0);
    give_place(tool_bar(), 4, in.part(0xf4), 0x12ff814);
    own<void>(in.part(0x8c), 0xf8);
    call<void, uint32_t, uint32_t>(0x83f800, in.part(0x98), 0, 0);
    in.part(0x1ac) = new_in_scope(0x200, 0xf82410, in.own_scope, 0x994e60, self);
    call<void, Window *>(0x63a8e0, tool_bar(), in.part(0x98));
    if (!call<uint32_t>(0x9a7d90, self)) in.part(0x19c)->at(0x94) |= 0x400000;
    own<void, Window *>(self + 0xfc, 4, in.part(0x148));
    for (Listed *n = *(Listed **)(uintptr_t)0x10f0d70; n->next && n; n = n->next) call<void>(0x6a1e20, n->what);
    return self;
}
static const uint8_t fireworks_tool_original[] = {0x6a, 0xff, 0x68, 0xab, 0x13, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FireworksTool::Build", 0x9a8460, fireworks_tool_original, &fireworks_tool_build, &g_fireworks_tools);

// ---- SceneryTool::Build(this, scope) (0x662750): the tool for placing scenery -------------------------------------------------------------
// thiscall, ret 4, gives this: its constructor. On the tool bar: the editor (+0x68) and what turns what it holds (+0x6C), what shows
// scenery hidden (+0x70), a view (+0x74) and its colours (+0x78, as wide as the bar's second place). The one made before is destroyed;
// this is the one now ([0x12F80FC]). The view looks at what the editor holds.
namespace {
// a part named "Colour" for a tool on the tool bar: as wide as the bar's place given, the colours those of what is given
Window *colour_part(uint32_t own_scope, uint32_t place, void *of) {
    void *const p = memory(0x1bc);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(0xf34b20)));
    Text full;
    const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(own_scope));
    const float wide = (float)call<Exact, uint32_t>(0x63a860, tool_bar(), place);
    return call<Window *, uint32_t, const Text *, float, void *, uint32_t, uint32_t>(0x6452f0, p, 0, named, wide, of, 0, 0);
}
}   // namespace
static volatile long g_scenery_tools;
static uint8_t *__fastcall scenery_tool_build(uint8_t *self, void *, EditorScope *scope) {
    g_scenery_tools++;
    const SideBarPages in = {self, 0x12f8104};
    in.at(0) = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, tool_bar());
    in.at(0xc) = 0xf3391c;
    call<void>(0x441030, self + 0x10);
    call<void>(0x8dc9b0, self + 0x20);
    in.at(4) = 0xf4e470, in.at(0x10) = 0xf4e464, in.at(0) = 0xf4e474, in.at(0xc) = 0xf4e468, in.at(0x20) = 0xf4e45c;
    refer_kind(self + 0x2c, ((uint8_t * (__cdecl *)())0x805750)(), 0xf3815c);
    refer_kind(self + 0x48, ((uint8_t * (__cdecl *)())0x805750)(), 0xf3815c);
    self[0x64] = 0;
    in.part(0x68) = new_in_scope(0x320, 0xf34420, in.own_scope, 0x83bd00);
    Window *const editor = in.part(0x68);
    in.part(0x6c) = new_in_scope(0x148, 0xf34b28, in.own_scope, 0x62aca0, editor ? (uint8_t *)editor + 0x150 : nullptr);
    in.part(0x70) = new_in_scope(0x150, 0xf4e47c, in.own_scope, 0x42e060);
    in.part(0x74) = new_in_scope(0x1b0, 0xf4c3b4, in.own_scope, 0x813fc0);
    in.part(0x78) = colour_part(in.own_scope, 2, self + 0xc);
    in.at(0x7c) = 0, in.at(0x80) = 0;
    if (!scope) registered_now(in.own_scope);
    void **const made_before = (void **)(uintptr_t)0x12f80fc;
    if (void *const old = *made_before) ((void(__thiscall *)(void *, uint32_t))(*(void ***)old)[0])(old, 1);
    *made_before = self;
    call<void, uint32_t, Window *>(0x63b270, tool_bar(), 0, in.part(0x70));
    rotate_and_more(in.part(0x6c));
    give_place(tool_bar(), 2, in.part(0x78), 0x12fbbec);
    in.part(0x68)->at(0x17c) = 0;
    own<void>(in.part(0x68), 0xf8);
    *(uint8_t *)(uintptr_t)(game(0x1103b6c) + 0x66a) = 1;
    call<void, uint32_t, uint32_t>(0x83f800, in.part(0x74), in.part(0x68)->at(0x16c), 0);
    call<void, uint32_t>(0x42e2b0, in.part(0x70), 0);
    call<void, Window *>(0x63a8e0, tool_bar(), in.part(0x74));
    return self;
}
static const uint8_t scenery_tool_original[] = {0x6a, 0xff, 0x68, 0xef, 0x68, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SceneryTool::Build", 0x662750, scenery_tool_original, &scenery_tool_build, &g_scenery_tools);

// ---- TrackTool::Build(this, scope, ride, unused) (0x4E30F0): the tool for building a ride's track ---------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. On the tool bar: the view's page (+0x30, button +0x80), the track's editor (+0x84) and
// its area (+0x88, button +0x8C), what turns the piece (+0x90), the ride's states (+0x94), its colours (+0x98), and for a ride that
// can, a new segment (+0x9C). A ride whose kind is the third version or later and has a robot arm gets the arm's angle editor too
// (+0xA0, its area +0xA4, button +0xA8). The area is opened.
namespace {
// what opens a part kept at +4 in it, or none
uint8_t *opens(Window *w) { return w ? (uint8_t *)w + 4 : nullptr; }
// the robot arm's part of a ride, when its kind has one
bool has_robot_arm(uint8_t *ride) {
    uint8_t *const kept = *(uint8_t **)(ride + 0x6f4);
    const uint8_t *const kind = call<const uint8_t *>(0xbb3e70, call<void *>(0xbb4280, kept));
    return kind[1] && kind[1] >= 3 && *(uint32_t *)(kept + 0x1a0);
}
}   // namespace
static volatile long g_track_tools;
static uint8_t *__fastcall track_tool_build(uint8_t *self, void *, EditorScope *scope, uint8_t *ride, uint32_t) {
    g_track_tools++;
    const SideBarPages in = {self, 0x12f4f84};
    in.at(0) = 0xf2694c;
    call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0x4e4410, self + 4, 0, 0, 0, 0);
    call<void, const void *, void *>(0x7fade0, self + 0x10, ride ? ride + 4 : nullptr, self);
    in.at(0x28) = 0xf3391c;
    in.at(0) = 0xf34c24, in.at(4) = 0xf34c1c, in.at(0x10) = 0xf34c14, in.at(0x28) = 0xf34c0c;
    in.at(0x2c) = (uint32_t)(uintptr_t)ride;
    Opener *const view = (Opener *)(self + 0x30);
    view->make(tool_bar(), ride, {0xf34aac, 0xf34a98, 0xf34a6c});
    in.part(0x80) = new_opener_button(view, 0xf34b30, in.own_scope);
    if (void *const p = memory(0x820)) in.part(0x84) = call<Window *, uint8_t *, uint8_t *, uint32_t, uint32_t>(0x4f89e0, p, ride, self, 0, 0);
    else in.part(0x84) = nullptr;
    if (void *const p = memory(0x50)) in.part(0x88) = call<Window *, uint32_t, Window *>(0x4e2940, p, 0, in.part(0x84));
    else in.part(0x88) = nullptr;
    in.part(0x8c) = new_in_scope(0x164, 0xf34e44, in.own_scope, 0x6a2620, opens(in.part(0x88)), 0x9165u);
    {
        Window *const turns = *(Window **)((uint8_t *)in.part(0x84) + 0x148);
        in.part(0x90) = new_in_scope(0x148, 0xf34b28, in.own_scope, 0x62aca0, turns ? (uint8_t *)turns + 0x12c : nullptr);
    }
    if (void *const p = memory(0x1b4)) {
        const Text text(wide_text(name_at(0xf31614)));
        Text full;
        const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(in.own_scope));
        const float wide = (float)call<Exact, uint32_t>(0x63a860, tool_bar(), 3);
        in.part(0x94) = call<Window *, uint32_t, const Text *, uint8_t *, float, uint32_t>(0x5996a0, p, 0, named, ride, wide, 0x9145);
    } else in.part(0x94) = nullptr;
    in.part(0x98) = colour_part(in.own_scope, 4, self + 0x28);
    if (call<uint8_t>(0x5a1980, ride)) {
        Window *const editor = in.part(0x84);
        in.part(0x9c) = new_in_scope(0x148, 0xf34e34, in.own_scope, 0x4ebeb0, editor ? (uint8_t *)editor + 0x140 : nullptr);
    } else in.part(0x9c) = nullptr;
    in.at(0xa0) = 0, in.at(0xa4) = 0, in.at(0xa8) = 0;
    if (!scope) registered_now(in.own_scope);
    give_place(tool_bar(), 0, in.part(0x80), 0x13005a4);
    rotate_and_more(in.part(0x90));
    give_place(tool_bar(), 2, in.part(0x8c), 0x1301dec);
    give_place(tool_bar(), 3, in.part(0x94), 0x12faaf4);
    give_place(tool_bar(), 4, in.part(0x98), 0x12fbbec);
    if (in.part(0x9c)) {
        const NamedPicture second(0xf34e04), first(0xf34de0);
        call<void, uint32_t, Window *, uint32_t, uint32_t>(0x63b400, tool_bar(), 5, in.part(0x9c), (uint32_t)(uintptr_t)first.found,
                                                           (uint32_t)(uintptr_t)second.found);
    }
    set_help(in.part(0x80), 0xf34dc4, ask);
    set_help(in.part(0x94), 0xf34da0, ask);
    set_help(in.part(0x8c), 0xf34d7c, ask);
    call<void, uint32_t>(0x644e90, in.part(0x98), 7);
    if (has_robot_arm(ride)) {
        if (void *const p = memory(0x124)) in.part(0xa0) = call<Window *, uint32_t, uint32_t, Window *>(0x5802b0, p, 0, 0, in.part(0x84));
        else in.part(0xa0) = nullptr;
        if (void *const p = memory(0x50)) in.part(0xa4) = call<Window *, uint32_t, Window *>(0x4e2940, p, 0, in.part(0xa0));
        else in.part(0xa4) = nullptr;
        in.part(0xa8) = new_in_scope(0x164, 0xf34d68, in.own_scope, 0x6a2620, opens(in.part(0xa4)), 0x9165u);
        set_tooltip(in.part(0xa8), 0xf34d4c);
        const NamedText picture(0xf34d34, 0x41cb90, 0x12f4ff8);
        give_place(tool_bar(), 6, in.part(0xa8), (uint32_t)(uintptr_t)picture.found);
    }
    own<void, Window *>(opens(in.part(0x88)), 4, in.part(0x8c));
    return self;
}
static const uint8_t track_tool_original[] = {0x6a, 0xff, 0x68, 0xca, 0x63, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TrackTool::Build", 0x4e30f0, track_tool_original, &track_tool_build, &g_track_tools);

// ---- the game's object at 0x1313C60 (0x8DD190 puts itself there), made when there is none and then woken (0x800860) unless it is ----------
namespace {
uint8_t *woken_1313c60() {
    if (!game(0x1313c60)) {
        if (void *const p = memory(0x88)) call<void, uint32_t, uint32_t, uint32_t>(0x8dd190, p, 0, 0, 0);
        uint8_t *const made = (uint8_t *)(uintptr_t)game(0x1313c60);
        if (!(made[0x2c] & 1)) call<void>(0x800860, made);
    }
    return (uint8_t *)(uintptr_t)game(0x1313c60);
}
// the two buttons a tool has for what it shows (at shows in the tool), in two places on the tool bar from the one given; the object at
// 0x1313C60 told of the change (its flags 0x1313C64 given 0x10), and shown again when its flags have 2 or [0x10EDC40] says so
void show_buttons(uint8_t *self, uint32_t first, uint32_t second, uint32_t shows, uint32_t place) {
    const uint32_t ats[2] = {first, second};
    for (uint32_t at : ats) {
        if (void *const p = memory(0x140)) *(Window **)(self + at) = call<Window *, uint32_t, uint32_t, uint8_t *>(0x8dd470, p, 0, 0, self + shows);
        else *(Window **)(self + at) = nullptr;
    }
    Window *const a = *(Window **)(self + first), *const b = *(Window **)(self + second);
    says(a, 0x12fb770);
    says(b, 0x13019a8);
    give_place(tool_bar(), place, a, 0x12ff980);
    give_place(tool_bar(), place + 1, b, 0x12ffda8);
    call<void, Window *, Window *>(0x8dd6f0, self + shows, a, b);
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
}   // namespace

// ---- CoasterTool::Build(this, scope, ride, track) (0x4E1CA0): the tool for building a coaster's track ---------------------------------------
// thiscall, ret 0xC, gives this: its constructor. On the tool bar: the track's editor (+0x40), the view's page (+0x44, button +0x94),
// what turns the piece (+0x98) and the colours (+0x9C); when the ride's kept part says so (its slot 0x70), what shows its parts (+0xA0,
// +0xA4). This is the one now ([0x12F4F54]). The view is opened.
static volatile long g_coaster_tools;
static uint8_t *__fastcall coaster_tool_build(uint8_t *self, void *, EditorScope *scope, uint8_t *ride, uint32_t track) {
    g_coaster_tools++;
    const SideBarPages in = {self, 0x12f4f5c};
    in.at(0) = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, tool_bar());
    in.at(0xc) = 0xf348d8, in.at(0x10) = 0xf3391c;
    call<void, const void *, void *>(0x7fade0, self + 0x14, ride ? ride + 4 : nullptr, self);
    call<void>(0x8dc9b0, self + 0x2c);
    in.at(0) = 0xf34ad8, in.at(4) = 0xf34ad4, in.at(0xc) = 0xf34ad0, in.at(0x10) = 0xf34ac8, in.at(0x14) = 0xf34ac0, in.at(0x2c) = 0xf34ab8;
    in.at(0x38) = (uint32_t)(uintptr_t)ride, in.at(0x3c) = track;
    in.part(0x40) = new_in_scope(0x290, 0xf34420, in.own_scope, 0x4e1410, ride, self + 0xc, track);
    Opener *const view = (Opener *)(self + 0x44);
    view->make(tool_bar(), ride, {0xf34aac, 0xf34a98, 0xf34a6c});
    in.part(0x94) = new_opener_button(view, 0xf34b30, in.own_scope);
    {
        Window *const editor = in.part(0x40);
        in.part(0x98) = new_in_scope(0x148, 0xf34b28, in.own_scope, 0x62aca0, editor ? (uint8_t *)editor + 0x124 : nullptr);
    }
    in.part(0x9c) = colour_part(in.own_scope, 2, self + 0x10);
    in.at(0xa0) = 0, in.at(0xa4) = 0;
    if (!scope) registered_now(in.own_scope);
    *(uint8_t **)(uintptr_t)0x12f4f54 = self;
    rotate_and_more(in.part(0x98), 0);
    give_place(tool_bar(), 1, in.part(0x94), 0x13005a4);
    give_place(tool_bar(), 2, in.part(0x9c), 0x12fbbec);
    if (own<uint8_t>(ride + 0x40, 0x70)) show_buttons(self, 0xa0, 0xa4, 0x2c, 3);
    call<void, uint32_t>(0x644e90, in.part(0x9c), 7);
    own<void, Window *>(self + 0x48, 4, in.part(0x94));
    return self;
}
static const uint8_t coaster_tool_original[] = {0x6a, 0xff, 0x68, 0x9a, 0x5e, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("CoasterTool::Build", 0x4e1ca0, coaster_tool_original, &coaster_tool_build, &g_coaster_tools);

// ---- PlacedItemTool::Build(this, item, where, a, b) (0x663680): the tool shown for something placed in the park --------------------------------
// thiscall, ret 0x10, gives this: its constructor. A tool (0x4E4410) told the item's own part (+0xCC) and where it is (three words);
// the item referred to (+0x20, its kept part of kind [0x1310F90] at hand) and none (+0x3C); on the tool bar, what opens its choices
// (+0x5C, its button +0xB4, both without names) and its colours (+0xB8). When it has that part: when the object at 0x1313C60 can show
// the part's own (0x8DD060), the buttons for what it shows (+0xBC, +0xC0); the colours are those of the part's own, and the part told
// (0x8826F0). The choices are opened.
static volatile long g_placed_item_tools;
static uint8_t *__fastcall placed_item_tool_build(uint8_t *self, void *, uint8_t *item, const uint32_t *where, uint32_t a, uint32_t b) {
    g_placed_item_tools++;
    const SideBarPages in = {self, 0};
    call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0x4e4410, self, item ? *(uint32_t *)(item + 0xcc) : 0, where[0], where[1], where[2]);
    in.at(0xc) = 0xf4e4a4, in.at(0x10) = 0xf3391c;
    call<void>(0x8dc9b0, self + 0x14);
    in.at(0x14) = 0xf4e4b4, in.at(0) = 0xf4e4d4, in.at(0xc) = 0xf4e4c4, in.at(0x10) = 0xf4e4bc;
    refer_kind(self + 0x20, call<uint8_t *>(0x805700, item), 0xf3815c);
    ((KindReference *)(self + 0x20))->as_kind = item;
    refer_kind(self + 0x3c, call<uint8_t *>(0x805700, nullptr), 0xf3815c);
    self[0x58] = 0;
    call<void, uint32_t, uint8_t *, uint32_t, uint32_t>(0x4dd080, self + 0x5c, 0, self + 0xc, a, b);
    if (void *const p = memory(0x164)) in.part(0xb4) = call<Window *, uint32_t, uint32_t, uint8_t *, uint32_t>(0x6a2620, p, 0, 0, self + 0x60, 0x9165);
    else in.part(0xb4) = nullptr;
    if (void *const p = memory(0x1bc)) {
        const float wide = (float)call<Exact, uint32_t>(0x63a860, tool_bar(), 1);
        in.part(0xb8) = call<Window *, uint32_t, uint32_t, float, uint8_t *, uint32_t, uint32_t>(0x6452f0, p, 0, 0, wide, self + 0x10, 0, 0);
    } else in.part(0xb8) = nullptr;
    in.at(0xbc) = 0, in.at(0xc0) = 0;
    give_place(tool_bar(), 0, in.part(0xb4), 0x13005a4);
    give_place(tool_bar(), 1, in.part(0xb8), 0x12fbbec);
    KeptPart *const kept = (KeptPart *)(self + 0x20);
    if (kept->get(0x1310f90)) {
        const uint32_t own_part = *(uint32_t *)(kept->get(0x1310f90) + 0xcc);
        if (call<uint8_t, uint32_t>(0x8dd060, woken_1313c60(), own_part)) show_buttons(self, 0xbc, 0xc0, 0x14, 2);
        call<void, uint32_t>(0x6455c0, in.part(0xb8), *(uint32_t *)(kept->get(0x1310f90) + 0xcc));
        call<void, uint32_t>(0x8826f0, kept->get(0x1310f90), 1);
    }
    own<void, Window *>(self + 0x60, 4, in.part(0xb4));
    return self;
}
static const uint8_t placed_item_tool_original[] = {0x6a, 0xff, 0x68, 0x98, 0x6a, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PlacedItemTool::Build", 0x663680, placed_item_tool_original, &placed_item_tool_build, &g_placed_item_tools);
