// Hand-written rewrites, batch 9j: more windows made whole, and the challenges' page laid out. Tests in tools/equiv/tests/hand9j.inc.
#include "window_layout.h"

namespace {
const uint32_t kThings = 0x12f4c04;      // (the table of texts about rides and shops)

// ---- lists of things asked of the player: a row for each, with what it asks for
struct AskedCalls {
    void *calls0[11];
    int32_t(__thiscall *lines)(void *);      // +0x2C
    void *calls30[3];
    uint8_t(__thiscall *has_button)(void *);     // +0x3C
    uint32_t(__thiscall *is_choice)(void *);     // +0x40: whether the button stays pressed
};
struct Asked {
    const AskedCalls *calls;
};
struct AskedRow {
    enum { kLines = 16 };
    Window *line, *separator, *title;
    Window *lines[kLines];               // +0x0C
    Window *button;                      // +0x4C
};
struct AskedRows {
    AskedRow *rows;
    int32_t count, room;

    static void destroy(Window *w) {
        if (w) w->calls->destroy(w, 1);
    }
    void clear() {
        for (int32_t k = 0; k < count; k++) {
            AskedRow &r = rows[k];
            destroy(r.line);
            destroy(r.separator);
            destroy(r.title);
            for (int i = 0; i < AskedRow::kLines; i++) destroy(rows[k].lines[i]);
            destroy(rows[k].button);
        }
    }
    void make_room(int32_t n) {
        count = n;
        if (n <= room) return;
        room = n + n;
        ((void(__cdecl *)(void *))0xbce010)(rows);
        rows = ((AskedRow * (__cdecl *)(uint32_t))0xbcdfd0)((uint32_t)room * sizeof(AskedRow));
    }
    void make(int32_t k, Asked *asked, Window *on, float wide, uint32_t title_colour, uint32_t line_colour) {
        AskedRow &r = rows[k];
        r.title = new_text();
        r.title->at(0xe0) = game(title_colour);
        add_to(r.title, on);
        r.separator = made(0xd4, 0x69a280, 0x12fa368u, 1u);
        add_to(r.separator, on);
        r.line = new_picture_kept(0x13049e4);
        set_colour(r.line, game(line_colour));
        grow_to(r.line, wide, 2.0f);
        add_to(r.line, on);
        int32_t i = 0;
        if (asked->calls->lines(asked) > 0) {
            do {
                r.lines[i] = new_text();
                add_to(r.lines[i], on);
                i++;
            } while (i < asked->calls->lines(asked));
        }
        for (; i < AskedRow::kLines; i++) r.lines[i] = nullptr;
        if (asked->calls->has_button(asked)) {
            r.button = new_button(0x14, asked->calls->is_choice(asked) ? 0x80 : 1);
            add_to(r.button, on);
        } else r.button = nullptr;
    }
};
}   // namespace

// ---- ChallengeWindow::MakeRows(this) (0x6CCF70): a challenge's objectives, a row for each, made anew ----------------------------------
// thiscall, no arguments.
static volatile long g_challenge_rows;
static void __fastcall challenge_rows_make(Window *self) {
    g_challenge_rows++;
    const uint8_t *const offered = field<uint8_t>(self, 0xec);
    if (offered) {
        AskedRows &rows = *(AskedRows *)&self->at(0xe0);
        const uint32_t kind = *(const uint32_t *)(offered + 0x58);
        const auto challenges = [] { return (void *)(uintptr_t)game(0x1305e20); };
        rows.clear();
        rows.make_room(call<int32_t, uint32_t>(0x6c80c0, challenges(), kind));
        const float wide = kept(Layout::width(self) - 2.0f);
        for (int32_t k = 0; k < rows.count; k++)
            rows.make(k, call<Asked *, uint32_t, int32_t>(0x6c8180, challenges(), kind, k), self, wide, 0x10ef3cc, 0x10ef3c0);
    }
    call<void>(0x6cca80, self);
    own<void>(self, 0xe4);
}
static const uint8_t challenge_rows_original[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xa2, 0x1d, 0xe4, 0x00};
REWRITE("ChallengeWindow::MakeRows", 0x6ccf70, challenge_rows_original, &challenge_rows_make, &g_challenge_rows);

// ---- ObjectivesWindow::MakeRows(this) (0x6EDEB0): the same for the scenario's objectives -----------------------------------------------
// thiscall, no arguments.
static volatile long g_objective_rows;
static void __fastcall objective_rows_make(Window *self) {
    g_objective_rows++;
    AskedRows &rows = *(AskedRows *)&self->at(0x104);
    const auto objectives = [] {                         // (which puts itself there)
        if (!game(0x13060b8))
            if (void *const p = memory(0x88)) call<void, uint32_t>(0x6e9d70, p, 0);
        return (void *)(uintptr_t)game(0x13060b8);
    };
    rows.clear();
    void *const all = objectives();
    rows.make_room(call<int32_t, uint32_t, uint32_t>(0x6e99b0, all, self->at(0x100), 0));
    float room[4];
    const float wide = kept((Exact)Rows::size(self, room)[0] - 2.0f);
    for (int32_t k = 0; k < rows.count; k++) {
        void *const from = objectives();
        rows.make(k, call<Asked *, uint32_t, uint32_t, int32_t>(0x6e9a40, from, self->at(0x100), 0, k), self, wide, 0x10ef5d4, 0x10ef5c8);
    }
    call<void>(0x6ed990, self);
    own<void>(self, 0xe4);
}
static const uint8_t objective_rows_original[] = {0x6a, 0xff, 0x68, 0x88, 0x6f, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ObjectivesWindow::MakeRows", 0x6edeb0, objective_rows_original, &objective_rows_make, &g_objective_rows);

// ---- SavedSelectionWindow::Build(this, scope, name, on) (0xA054D0): the part of the park taken hold of, to be saved ---------------------
// thiscall, ret 0x10, gives this: its constructor.
static volatile long g_saved_selection;
static Window *__fastcall saved_selection_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint32_t) {
    g_saved_selection++;
    const uint32_t own_scope = 0x1341de0;
    const Parts part = {self};
    call<void, const void *, Text *, uint32_t>(0x63b780, self, scope ? scope : *(EditorScope **)(uintptr_t)own_scope, name, on);
    self->at(0) = 0xf870b8;
    self->at(4) = 0xf870a4;
    part(0xdc) = new_named_in(self, own_scope, 0x134, 0xf34420, 0xa04da0, 1u);
    *(TextBlock **)&self->at(0xe0) = no_wide_text();
    part(0xe4) = new_named_in(self, own_scope, 0x13c, 0xf49c64, 0x67be80, 0x8e966du, 1u);
    part(0xec) = new_title_named(0xf8722c, 8);
    if (!scope) registered_now(own_scope);

    const auto picture = [](Window *w, uint32_t called) {
        const NamedPicture p(called);
        call<void, uint32_t, uint32_t>(0x67b800, w, p.found[2], 0);
    };
    picture(part(0xe4), 0xf34260);
    set_help(part(0xe4), 0xf8720c);
    Rows::put(part(0xe4), self, {8.0f, 0, 48.0f, 40.0f});
    part(0xd8) = made(0x304, 0xa08010, 1u, self, part(0xdc));
    Window *const held = part(0xd8);
    part(0xe8) = new_named_in(self, own_scope, 0x164, 0xf342e4, 0x6a2620, held ? (void *)((uint8_t *)held + 4) : nullptr, 0x8075u);
    picture(part(0xe8), 0xf871ec);
    set_help(part(0xe8), 0xf871cc);
    Rows::put(part(0xe8), self, {56.0f, 0, 96.0f, 40.0f});
    Rows::put(part(0xec), self, {8.0f, 40.0f, 316.0f, 80.0f});
    sides_from_corner(self, 320.0f, 80.0f);
    own<void>(part(0xdc), 0xf8);
    part(0xdc)->at(0x130) = 2;
    return self;
}
static const uint8_t saved_selection_original[] = {0x6a, 0xff, 0x68, 0x03, 0x8c, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SavedSelectionWindow::Build", 0xa054d0, saved_selection_original, &saved_selection_build, &g_saved_selection);

// ---- PauseMenu::Build(this, scope, name, a, b) (0xA423D0): the menu over a park that is being played ------------------------------------
// thiscall, ret 0x10, gives this: its constructor. Its places are the game menu's (0xA45310: from a place on a screen of 800 by 600).
static volatile long g_pause_menu;
static Window *__fastcall pause_menu_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint32_t b) {
    g_pause_menu++;
    const uint32_t own_scope = 0x13428e4;
    const Parts part = {self};
    make_as(0xa46870, self, own_scope, scope, name, 0u);
    self->at(0x170) = 0xf2dfd4;
    call<void>(0x441030, &self->at(0x174));
    call<void>(0x441090, &self->at(0x184));
    self->at(0x174) = 0xf8d900;
    self->at(0) = 0xf8d950;
    self->at(4) = 0xf8d93c;
    self->at(0xd4) = 0xf8d910;
    self->at(0xf4) = 0xf8d908;
    self->at(0x170) = 0xf8d904;
    self->at(0x184) = 0xf8d8f8;
    self->at(0x194) = 1;
    call<void, uint32_t, uint32_t, uint32_t>(0x6a5e20, &self->at(0x198), 0, 1, 1);
    self->at(0x230) = self->at(0x234) = 0;
    self->at(0x238) = a;
    self->at(0x23c) = b;
    for (uint32_t at = 0x240; at <= 0x24c; at += 4) self->at(at) = 0;
    *(uint16_t *)&self->at(0x250) = 0;
    self->at(0x254) = 0;
    const auto button = [self](uint32_t called, uint32_t action) { return new_named_in(self, own_scope, 0x13c, called, 0x67be80, action, 0x100u); };
    part(0x254) = button(0xf8da98, 0x1ed8c95);
    part(0x258) = button(0xf8da8c, 0x1ed8c96);
    part(0x25c) = button(0xf8da84, 0x1ed8c97);
    part(0x264) = new_text(0x18);
    part(0x268) = new_text(0x208);
    part(0x26c) = button(0xf824a8, 0x1ed8c9b);
    part(0x270) = button(0xf342e4, 0x1ed8c9a);
    part(0x274) = button(0xf8da80, 0x1ed8c98);
    part(0x278) = button(0xf8da78, 0x1ed8c99);
    if (!scope) registered_now(own_scope);

    *((uint8_t *)self + 0xfc) = 1;
    *((uint8_t *)self + 0xfd) = 0;
    struct Two {
        float x, y;
    };
    struct Place {
        Two corner, size;
        Place(Window *menu, float x, float y, float wide, float tall) {
            corner = *call<const Two *, Two *, float, float>(0xa45310, menu, &corner, x, y);
            size = *call<const Two *, Two *, float, float>(0xa45310, menu, &size, wide, tall);
        }
        void put(Window *w, Window *on) const { put_box(w, on, corner.x, corner.y, size.x, size.y); }
    };
    {
        const Place place(self, 34.0f, 360.0f, 220.0f, 248.0f);
        Window *const panel = part(0x27c) = made(0xd4, 0x6af7e0);
        call<void, uint32_t, uint32_t>(0x6b0230, panel, 0x13019fc, 0);
        place.put(panel, self);
        panel->at(0x94) |= 0x18;
    }
    Place(self, 34.0f, 590.0f, 220.0f, 22.0f).put(part(0x264), self);
    Place(self, 34.0f, 360.0f, 220.0f, 230.0f).put(part(0x268), self);
    static const uint32_t buttons[7] = {0x26c, 0x270, 0x254, 0x258, 0x25c, 0x274, 0x278};
    for (uint32_t at : buttons) part.add(at);

    const auto icon = [&part, self](uint32_t at, uint32_t place, uint32_t picture) {
        call<void, uint32_t, uint32_t, Window *, uint32_t, Window *, uint32_t>(0xa47190, self, 4, place, part(at), picture, self, 0);
    };
    static const uint32_t icons[6][3] = {{0x274, 0, 0x1303be4}, {0x278, 0, 0x12fc1b8}, {0x26c, 0, 0x13056b0}, {0x270, 0, 0x12fc030}, {0x25c, 3, 0x1303928}, {0x254, 4, 0x1302efc}};
    for (const auto &i : icons) icon(i[0], i[1], i[2]);
    {
        const NamedPicture quit(0xf40108);
        icon(0x258, 5, (uint32_t)(uintptr_t)quit.found);
    }
    void *const people = memory(0x1c);
    self->at(0x114) = people ? call<uint32_t, const char *, uint32_t, uint32_t>(0x41cb90, people, name_at(0xf5b4d8), 0x1303cfc, 1) : 0;
    self->at(0x118) = 0;
    call<void>(0xa40c80, self);
    Layout::hide(self);
    return self;
}
static const uint8_t pause_menu_original[] = {0x6a, 0xff, 0x68, 0x28, 0xef, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PauseMenu::Build", 0xa423d0, pause_menu_original, &pause_menu_build, &g_pause_menu);

// ---- EmployeeDialog::Build(this, scope, name, on, employee) (0x790100): a member of the staff ------------------------------------------
// thiscall, ret 0x10, gives this: its constructor, over PersonDialog's (0x648940). Where they patrol, warning and sacking them, training;
// not for one kind of them, who has none of these.
static volatile long g_employee_dialog;
static Window *__fastcall employee_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *employee) {
    g_employee_dialog++;
    const uint32_t own_scope = 0x1306ac8;
    enum { kMostWarnings = 3 };
    const Parts part = {self};
    make_as(0x648940, self, own_scope, scope, name, on, employee);
    self->at(0) = 0xf6e240;
    self->at(4) = 0xf6e228;
    self->at(0xd8) = 0xf6e1fc;
    self->at(0xf8) = 0xf6e1f4;
    self->at(0x12c) = (uint32_t)(uintptr_t)employee;
    for (uint32_t at = 0x130; at <= 0x140; at += 4) self->at(at) = 0;
    part(0x144) = new_named_in(self, own_scope, 0x138, 0xf6f320, 0x7ae890, self->at(0x12c));
    if (!scope) registered_now(own_scope);
    if (!part_of_kind(employee, 0x1306c7c)) {
        static const uint32_t buttons[5][3] = {{0x13c, 0xf6f318, 0x8b0}, {0x138, 0xf6f310, 0x8b1}, {0x130, 0xf6f304, 0x8ae}, {0x134, 0xf6f2f4, 0x8af}, {0x140, 0xf3e36c, 0x8b2}};
        for (const auto &b : buttons) part(b[0]) = new_named_in(self, own_scope, 0x13c, b[1], 0x67be80, b[2], 0x100u);
    }

    Window *const after = part(0x128) ? part(0x128) : part(0x11c) ? part(0x11c) : part(0x118);
    const float x = kept((Exact)after->left + 40.0f);
    Window *last = nullptr;
    const auto put = [&](uint32_t at, Exact left) { put_box(part(at), self, left, 8.0f, 32.0f, 32.0f); };
    const auto press_for = [&part](uint32_t at, uint32_t icon) {
        set_icon(part(at), icon, 1);
        can_press(part(at));
    };
    if (part(0x130) && part(0x134)) {
        make_round(part(0x130));
        says(part(0x130), 0x130534c);
        press_for(0x130, 0x1303e68);
        put(0x130, x);
        last = part(0x130);
        make_round(part(0x134));
        says(part(0x134), 0x12f9098);
        press_for(0x134, 0x1302d3c);
        put(0x134, (Exact)x + 40.0f);
        Layout::hide(part(0x134));
    }
    float &sack_at = number(self, 0x148);
    if (part(0x138)) {
        make_round(part(0x138));
        press_for(0x138, 0x12fc260);
        says(part(0x138), 0x1301740);
        sack_at = kept((Exact)x + 40.0f);
        put(0x138, (Exact)x + 40.0f);
        last = part(0x138);
    }
    if (part(0x13c)) {
        make_round(part(0x13c));
        press_for(0x13c, 0x12f90b4);
        says(part(0x13c), 0x1304bf8);
        if (*(const uint32_t *)(field<uint8_t>(self, 0x12c) + 0x410) <= kMostWarnings) put(0x13c, (Exact)sack_at + 40.0f);
        last = part(0x13c);
    }
    if (part(0x140)) {
        says(part(0x140), 0x13005dc);
        make_round(part(0x140));
        can_press(part(0x140));
        put(0x140, (Exact)sack_at + 80.0f);
        last = part(0x140);
    }
    *(uint32_t *)0x10ef98c = 0;
    float right = part(0x110)->right;
    if (last && !(last->right < right)) right = last->right;
    Layout::sides(self, self->left, self->top, (Exact)self->left + right + 30.0f, Layout::height(self) + self->top);
    return self;
}
static const uint8_t employee_dialog_original[] = {0x6a, 0xff, 0x68, 0x60, 0x3b, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("EmployeeDialog::Build", 0x790100, employee_dialog_original, &employee_dialog_build, &g_employee_dialog);

// ---- GuestNeeds::Build(this, scope, name, a, b) (0x64C950): what a guest needs, as bars -------------------------------------------------
// thiscall, ret 0x10, gives this: its constructor. From the top down; with Soaked! there is one more.
static volatile long g_guest_needs;
static Window *__fastcall guest_needs_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint32_t b) {
    g_guest_needs++;
    const uint32_t own_scope = 0x12f8000;
    enum { kBars = 5 };
    const Parts part = {self};
    make_as(0x64c060, self, own_scope, scope, name, a, b);
    self->at(0) = 0xf4a7d0;
    self->at(4) = 0xf4a7b8;
    self->at(0xd8) = 0xf4a7b0;
    static const uint32_t titles[kBars] = {0x12fec7c, 0x130121c, 0x12fd3a8, 0x12fee74, 0x12ff5ac};
    for (uint32_t k = 0; k < kBars; k++) {
        part(0x110 + 8 * k) = new_title_kept(titles[k]);
        part(0x114 + 8 * k) = made(0x110, 0x6a3540, 0u, 0u);
    }
    part(0x138) = made(0xd4, 0x69a280, 0x1305330u, 1u);
    if (!scope) registered_now(own_scope);

    const auto places = [] { return *(const volatile float *)0x12f8068; };
    const float left = places(), right = kept((Exact)left + 63.0f);
    const auto row = [&](uint32_t at, float y, float low, float high) {
        Window *const title = part(at), *const bar = part(at + 4), *const on = part(0xe0);
        put_shown(title, on, 25.0f, y);
        bar->at(0x104) = 0xffa0a0a0;
        call<void, float, float>(0x6a2b80, bar, low, high);
        Rows::put(bar, part(0xe0), {left, y, right, y + 11.0f});
    };
    row(0x110, 72.0f, 0.125f, 0.5f);
    row(0x118, 59.0f, 1.0f, 0);
    row(0x120, 46.0f, 1.0f, 0);
    row(0xf0, 33.0f, 0, 1.0f);
    float y = 20.0f;
    if (expansions() & 1) {
        row(0x130, 20.0f, 0, 1.0f);
        y = 7.0f;
    }
    row(0x128, y, 0, 1.0f);
    const float picture_at = *(const volatile float *)0x12f8028;
    Rows::put(part(0x138), part(0xe0), {picture_at, 5.0f, picture_at + 24.0f, 29.0f});
    return self;
}
static const uint8_t guest_needs_original[] = {0x6a, 0xff, 0x68, 0x9d, 0x31, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GuestNeeds::Build", 0x64c950, guest_needs_original, &guest_needs_build, &g_guest_needs);

// ---- ResearchPage::Build(this, scope, name) (0x9806B0): what research costs, and what is looked into first -------------------------------
// thiscall, ret 8, gives this: its constructor. A row for each kind of thing there is: its picture, its name and a bar, on a panel of one
// of two colours in turn.
static volatile long g_research_page;
static Window *__fastcall research_page_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_research_page++;
    const uint32_t own_scope = 0x13412a4;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf7f518;
    self->at(4) = 0xf7f504;
    self->at(0xd4) = self->at(0xd8) = 0;
    part(0xdc) = new_title(0xf7f660);
    part(0xe0) = new_title(0xf7f648);
    part(0xe4) = new_picture_kept(0x12fe624);
    part(0xe8) = new_named_in(self, own_scope, 0x10c, 0xf7f640, 0x6a8d00, 0x5010u);
    if (!scope) registered_now(own_scope);

    uint8_t *const research = ((uint8_t * (__cdecl *)())0x4366e0)();
    static const uint32_t shown[4] = {0xe4, 0xdc, 0xe0, 0xe8};
    for (uint32_t at : shown) part.add(at);
    written_as(part(0xe8), 0x1f000, 0x1000);
    goes_whole(part(0xe8), 0, 50000, 1000);
    sets_whole(part(0xe8), research + 0x94);
    call<void, uint32_t>(0x980400, &self->at(0xd4), *(const uint32_t *)(research + 0xa0));
    struct Row {
        Window *panel, *picture, *title, *bar;
    };
    struct RowList {
        Row *rows;
        int32_t count;
    };
    const RowList &list = *(const RowList *)&self->at(0xd4);
    for (int32_t k = 0; k < list.count; k++) {
        if (!((uint8_t(__fastcall *)(int32_t))0x9846f0)(k)) continue;
        const auto row = [&list, k]() -> Row & { return list.rows[k]; };
        row().panel = made(0xd4, 0x6af7e0);
        {
            Window *w = nullptr;
            if (void *const p = memory(0xd4)) {
                KeptPicture picture;
                const void *const found = ((const void *(__fastcall *)(KeptPicture *, int32_t))0x984ba0)(&picture, k);
                w = call<Window *, uint32_t, uint32_t, const void *, uint32_t>(0x69a280, p, 0, 0, found, 0);
            }
            row().picture = w;
        }
        {
            Window *w = nullptr;
            if (void *const p = memory(0x130)) {
                KeptPicture text;
                const void *const found = ((const void *(__fastcall *)(KeptPicture *, int32_t))0x984ec0)(&text, k);
                w = call<Window *, uint32_t, uint32_t, const void *, uint32_t>(0x6ab4e0, p, 0, 0, found, 0x210);
            }
            row().title = w;
        }
        row().bar = new_named_in(self, own_scope, 0x110, 0xf7f634, 0x6a3540, 0u, 1u);
        Window *const bar = row().bar;
        call<void, float, float>(0x6a2b80, bar, 0, 1.0f);
        call<void, void *>(0x6a3120, bar, field<float>(research, 0x9c) + k);
        bar->at(0x108) = game(0x10f0cb8);
        const bool odd = k & 1;
        bar->at(0x104) = game(odd ? 0x10f0cac : 0x10f0ca4);
        set_tooltip(bar, 0xf7f61c);
        Window *const panel = row().panel;
        set_colour(panel, game(odd ? 0x10f0ca4 : 0x10f0cac));
        call<void, uint32_t, uint32_t>(0x6b0230, panel, 0x13049e4, 0);
        add_to(panel, self);
        add_to(row().picture, panel);
        add_to(row().title, panel);
        add_to(row().bar, panel);
    }
    call<void>(0x980160, self);
    return self;
}
static const uint8_t research_page_original[] = {0x6a, 0xff, 0x68, 0x04, 0xd3, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ResearchPage::Build", 0x9806b0, research_page_original, &research_page_build, &g_research_page);

// ---- the buttons that steer a path or a flume: three to turn, five for how steep, and two more ------------------------------------------
namespace {
struct TrackButtons {
    enum { kTurns = 3, kButtons = 8 };
    Window *self;
    uint32_t own_scope, art, kept_at;        // (the first of their pictures' entries, and where the window keeps them again)

    Window *&at(uint32_t where) const { return *(Window **)&self->at(where); }
    Window *make(uint32_t called) const { return new_named_in(self, own_scope, 0x13c, called, 0x67be80, 0x11u, 0xa0u); }
    void make_all(uint32_t first) const {
        static const uint32_t names[kButtons] = {0xf69878, 0xf6986c, 0xf69860, 0xf69854, 0xf69848, 0xf6983c, 0xf69830, 0xf69824};
        for (uint32_t k = 0; k < kButtons; k++) at(first + 4 * k) = make(names[k]);
    }
    void hear_all(uint32_t first, uint32_t by, uint32_t as) const {
        for (uint32_t k = 0; k < kButtons; k++) hear_from(self, by + 0x20 * k, at(first + 4 * k), as);
    }
    void dress(uint32_t where, uint32_t k, uint32_t picture, Window *on, const Rect &to) const {
        at(kept_at + 4 * k) = at(where);
        {
            const ArtPicture p(art + 4 * picture);
            set_icon(at(where), (uint32_t)(uintptr_t)p.found, 0);
        }
        can_press(at(where));
        Rows::put(at(where), on, to);
    }
    void dress_all(uint32_t first, Window *on, float steep_from) const {
        for (uint32_t k = 0; k < kButtons; k++) {
            const float left = k < kTurns ? steep_from + 30.0f + 30.0f * k : steep_from + 30.0f * (k - kTurns);
            if (k < kTurns) dress(first + 4 * k, k, k, on, {left, 68.0f, left + 28.0f, 93.0f});
            else dress(first + 4 * k, k, k, on, {left, 37.0f, left + 29.0f, 67.0f});
        }
    }
};
// the strip at the side of it
Window *new_strip() {
    Window *const w = new_plain_window(0xd4, 0x12f8144);
    if (w) w->at(0) = 0xf35a00, w->at(4) = 0xf359ec;
    return w;
}
void help_kept(Window *w, uint32_t text) {
    const Text help(kept_text(text));
    call<void, const Text *>(0x6ae070, w, &help);
}
}   // namespace

// ---- PathEditor::Build(this, scope, name, on, cuts) (0x710060): the paths' advanced editor -----------------------------------------------
// thiscall, ret 0x10, gives this: its constructor.
static volatile long g_path_editor;
static Window *__fastcall path_editor_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint32_t cuts) {
    g_path_editor++;
    const uint32_t own_scope = 0x1306214, listener = 0xd8;
    const Parts part = {self};
    const TrackButtons buttons = {self, own_scope, 0x10ef66c, 0x258};
    make_as(0x63b780, self, own_scope, scope, name, on);
    call<void, Window *>(0x6af6c0, &self->at(listener), self);
    self->at(0) = 0xf695a8;
    self->at(4) = 0xf69590;
    self->at(0xd8) = 0xf69564;
    self->at(0xf8) = cuts;
    buttons.make_all(0xfc);
    part(0x11c) = new_text();
    part(0x120) = new_text();
    part(0x124) = buttons.make(0xf69818);
    part(0x128) = buttons.make(0xf6980c);
    buttons.hear_all(0xfc, 0x130, listener);
    hear_from(self, 0x230, field<void>(field<void>(manager(), 0x2c), 0xf4), listener);
    part(0x250) = made(0xd4, 0x70f2d0);
    part(0x254) = new_strip();
    listen_once(scope, own_scope, 0x1305d04, listener);

    *(Window **)0x1306208 = self;
    Rows::put(part(0x250), self, {30.0f, 0, 202.0f, 100.0f}, 7);
    Rows::put(part(0x254), self, {202.0f, 0, 218.0f, 100.0f}, 7);
    buttons.dress_all(0xfc, self, 40.0f);
    call<void, uint32_t, uint32_t>(0x6a9e50, part(0x11c), 8, 8);
    call<void, uint32_t, uint32_t>(0x6a9e50, part(0x11c), 0x30, 0x10);
    Rows::put(part(0x11c), self, {40.0f, 4.0f, 120.0f, 30.0f});
    buttons.dress(0x128, 9, 9, self, {118.0f, -1.0f, 158.0f, 29.0f});
    buttons.dress(0x124, 8, 8, self, {159.0f, 1.0f, 199.0f, 31.0f});
    if (self->at(0xf8)) {
        const NamedPicture picture(*(const volatile uint8_t *)0x1306224 ? 0xf697c8 : 0xf697a8);
        call<void, uint32_t, uint32_t>(0x67b3c0, part(0x128), picture.found[2], 1);
    }
    help_kept(part(0x124), 0x12fa108);
    set_help(part(0x128), 0xf697e8);
    sides_from_corner(self, 218.0f, 100.0f);
    return self;
}
static const uint8_t path_editor_original[] = {0x6a, 0xff, 0x68, 0x94, 0xb2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PathEditor::Build", 0x710060, path_editor_original, &path_editor_build, &g_path_editor);

// ---- FlumeEditor::Build(this, scope, name, on, slide) (0xAA7100): a pool slide's editor --------------------------------------------------
// thiscall, ret 0x10, gives this: its constructor. As the path editor's, on a panel that can be put away, with the manager's two buttons.
static volatile long g_slide_editor;
static Window *__fastcall slide_editor_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *slide) {
    g_slide_editor++;
    const uint32_t own_scope = 0x13ce014, listener = 0xd8;
    const Parts part = {self};
    const TrackButtons buttons = {self, own_scope, 0x10f2608, 0x27c};
    make_as(0x63b780, self, own_scope, scope, name, on);
    call<void, Window *>(0x6af6c0, &self->at(listener), self);
    hears(self, 0xf8);
    self->at(0x100) = 0xf90f18;
    self->at(0) = 0xf92750;
    self->at(4) = 0xf92738;
    self->at(0xd8) = 0xf9270c;
    self->at(0xf8) = 0xf92704;
    self->at(0x100) = 0xf926ec;
    self->at(0x104) = (uint32_t)(uintptr_t)slide;
    self->at(0x108) = *(const uint32_t *)(slide + 0x24);
    const auto special = [self](uint32_t size, uint32_t called, const uint32_t (&calls)[4]) {   // (a button of a kind of its own)
        Window *const w = new_named_in(self, own_scope, size, called, 0x67be80, 0u, 0x100u);
        if (w) w->at(0) = calls[0], w->at(4) = calls[1], w->at(0xd4) = calls[2], w->at(0xdc) = calls[3];
        return w;
    };
    part(0x10c) = special(0x13c, 0xf9295c, {0xf924b8, 0xf924a0, 0xf9248c, 0xf92488});
    Window *const expand = special(0x140, 0xf92950, {0xf925e8, 0xf925d4, 0xf925c0, 0xf925bc});
    if (expand) expand->at(0x13c) = (uint32_t)(uintptr_t)self;
    part(0x110) = expand;
    part(0x114) = made(0xd4, 0x6af7e0);
    part(0x118) = made(0xd4, 0x6af7e0);
    buttons.make_all(0x11c);
    part(0x13c) = new_text();
    part(0x140) = new_text();
    part(0x144) = buttons.make(0xf69818);
    self->at(0x14c) = self->at(0x150) = 0;
    buttons.hear_all(0x11c, 0x154, listener);
    hear_from(self, 0x254, field<void>(field<void>(manager(), 0x2c), 0xf4), listener);
    part(0x274) = made(0xd4, 0xaa6060);
    part(0x278) = new_strip();
    {
        EditorScope *const in = scope ? scope : *(EditorScope **)(uintptr_t)own_scope;
        if (!in->registered) {
            listen(in, 0x1305d04, listener);
            listen(in, 0x1400128, 0xf8);
        }
        if (!scope) registered_now(own_scope);
    }

    *(Window **)0x13ce008 = self;
    help_kept(part(0x10c), 0x1304260);
    says(part(0x110), 0x1304920);
    const auto give = [](uint32_t place, Window *w, uint32_t picture) {
        call<void, uint32_t, Window *, uint32_t>(0x63b3d0, field<void>(manager(), 0x2c), place, w, picture);
    };
    give(0, part(0x110), 0x1302310);
    give(1, part(0x10c), 0x12f931c);
    call<void>(0xaa5f80, part(0x10c));
    own<void>(part(0x108), 0xf8);
    Window *const panel = part(0x114);
    Rows::put(part(0x274), panel, {0, 0, 172.0f, 100.0f}, 7);
    Rows::put(part(0x278), panel, {172.0f, 0, 188.0f, 100.0f}, 7);
    buttons.dress_all(0x11c, panel, 10.0f);
    Rows::put(part(0x13c), panel, {10.0f, 4.0f, 120.0f, 25.0f});
    Rows::put(part(0x140), panel, {10.0f, 4.0f, 120.0f, 25.0f});
    buttons.dress(0x144, 8, 8, panel, {124.0f, 1.0f, 159.0f, 31.0f});
    help_kept(part(0x144), 0x12fa108);
    part.add(0x114);
    grow_to(panel, 188.0f, 100.0f);
    call<void, void *>(0xaa6d40, self, slide);
    part.add(0x118);
    grow_to(part(0x118), 50.0f, 100.0f);
    call<void>(0xaa5b70, self);
    return self;
}
static const uint8_t slide_editor_original[] = {0x6a, 0xff, 0x68, 0x08, 0x7a, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FlumeEditor::Build", 0xaa7100, slide_editor_original, &slide_editor_build, &g_slide_editor);

// ---- PersonDialog::Build(this, scope, name, on, person) (0x648940): a guest or one of the staff -------------------------------------------
// thiscall, ret 0x10, gives this: its constructor. Their name to change, what they are doing, and round buttons: to pick them up, for their
// thoughts, and some that only VIPs or the developers have.
static volatile long g_person_dialog;
static Window *__fastcall person_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *person) {
    g_person_dialog++;
    const uint32_t own_scope = 0x12f805c, listener = 0xd8, guest_kind = 0x130654c, vip_kind = 0x130abd4;
    enum { kAvatar = 10 };
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, on);
    call<void, Window *>(0x6af6c0, &self->at(listener), self);
    hears(self, 0xf8);
    self->at(0) = 0xf4bc28;
    self->at(4) = 0xf4bc10;
    self->at(0xd8) = 0xf4bbe4;
    self->at(0xf8) = 0xf4bbdc;
    *(TextBlock **)&self->at(0x100) = no_wide_text();
    self->at(0x108) = (uint32_t)(uintptr_t)person;
    part(0x10c) = new_named_in(self, own_scope, 0x220, 0xf2a894, 0x6846f0, game(0xf516dc), 0x22u);
    part(0x110) = new_named_in(self, own_scope, 0x11c, 0xf29620, 0x7e3cf0, 2u, (void *)person);
    const auto button = [self](uint32_t called, uint32_t action) { return new_named_in(self, own_scope, 0x13c, called, 0x67be80, action, 0x100u); };
    part(0x114) = button(0xf4bbd4, 0xd05);
    {
        Window *w = nullptr;
        if (void *const p = memory(0x14c)) {
            const Text text(wide_text(name_at(0xf4bbc0)));
            Text full;
            const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
            const float size = kept(call<Exact, uint32_t>(0x63a860, field<void>(manager(), 0x28), 3));
            w = call<Window *, uint32_t, const Text *, void *, float>(0x7f4540, p, 0, named, person, size);
        }
        part(0x118) = w;
    }
    for (uint32_t at = 0x11c; at <= 0x128; at += 4) self->at(at) = 0;
    {
        EditorScope *const in = scope ? scope : *(EditorScope **)(uintptr_t)own_scope;
        if (!in->registered) {
            listen(in, 0x1305d04, listener);
            listen(in, 0x1400128, 0xf8);
        }
        if (!scope) registered_now(own_scope);
    }

    void *const guest = part_of_kind(person, guest_kind);
    call<void, uint32_t, uint32_t>(0x6a9e50, part(0x110), 8, 8);
    Rows::put(part(0x110), self, {20.0f, 40.0f, 235.0f, 72.0f});
    {
        Text text;
        change_text(self, 0x100, *call<const Text *, Text *>(0x7c8700, field<void>(self, 0x108), &text));
    }
    Window *const name_box = part(0x10c);
    Rows::put(name_box, self, {19.0f, 74.0f, 169.0f, 94.0f});
    name_box->at(0x124) = (uint32_t)(uintptr_t)&self->at(0x100);
    void *const hear = memory(0x20);
    self->at(0x104) = hear ? call<uint32_t, void *, void *>(0x6af710, hear, name_box, &self->at(listener)) : 0;

    const auto finish = [self](Window *w, uint32_t icon, float left) {
        set_icon(w, icon, 1);
        can_press(w);
        put_box(w, self, left, 8.0f, 32.0f, 32.0f);
    };
    make_round(part(0x114));
    set_tooltip(part(0x114), part_of_kind(person, guest_kind) ? 0xf4bbac : 0xf4bb94);
    finish(part(0x114), 0x12fcd6c, 19.0f);
    make_round(part(0x118));
    set_tooltip(part(0x118), guest ? 0xf4bb74 : 0xf4bb54);
    finish(part(0x118), 0x12ff7dc, 59.0f);
    float x = 99.0f;
    if (game(0x10edd18)) {
        Window *const w = part(0x11c) = button(0xf4bb44, 0xd07);
        make_round(w);
        set_tooltip(w, 0xf4bb20);
        finish(w, 0x12ff788, x);
        x = 139.0f;
    }
    if (part_of_kind(person, vip_kind)) {
        Window *const w = part(0x120) = button(0xf4bb10, 0xd06);
        make_round(w);
        set_tooltip(w, 0xf4bafc);
        finish(w, 0x1303e68, x);
        x += 40.0f;
    }
    if (game(0x1103b9c) && guest) {                      // (for the developers)
        Window *const w = part(0x124) = button(0xf4bae8, 0xd08);
        make_round(w);
        {
            const Text text(wide_text(name_at(0xf4bab8)));
            call<void, const Text *>(0x6ae070, w, &text);
        }
        finish(w, 0x13035fc, x);
        x += 40.0f;
    }
    const auto group = [guest] { return call<const uint32_t *>(0x758b10, guest); };
    if (!guest || !group() || group()[0x44 / 4] != kAvatar) {
        Window *const w = part(0x128) = button(0xf4baa0, 0xd09);
        make_round(w);
        set_tooltip(w, 0xf4ba84);
        set_icon_named(w, person[0x2a4] ? 0xf4ba64 : 0xf4ba44, 1);
        can_press(w);
        put_box(w, self, x, 8.0f, 32.0f, 32.0f);
    }
    Layout::sides(self, self->left, self->top, (Exact)self->left + part(0x110)->right + 25.0f, Layout::height(self) + self->top);
    return self;
}
static const uint8_t person_dialog_original[] = {0x6a, 0xff, 0x68, 0xbb, 0x2b, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PersonDialog::Build", 0x648940, person_dialog_original, &person_dialog_build, &g_person_dialog);

// ---- AdvertWindow::Build(this, scope, name, object) (0x4224F0): the player's pictures and films, to show on a billboard -------------------
// thiscall, ret 0xC, gives this: its constructor. For a billboard also the adverts there are for a thing of its kind.
namespace {
struct Advertised {                      // (the billboard, as it is asked about here)
    uint32_t pad[0x84 / 4];
    const uint32_t *shown;               // +0x84
    uint32_t pad88[5];
    const uint32_t *item;                // +0x9C
    uint32_t padA0[0x118 / 4];
    int32_t advert;                      // +0x1B8
};
struct Adverts {
    uint32_t pad[5];
    const uint32_t *const *list;         // +0x14
    int32_t count;                       // +0x18
    const uint32_t *none;                // +0x1C
};
// (its places go up: as far as it can)
void to_the_top(Window *page) {
    const float far_up[2] = {0, 200000000.0f};
    call<void, const float *>(0x6a41d0, page, far_up);
}
}   // namespace
static volatile long g_advert_window;
static Window *__fastcall advert_window_build(Window *self, void *, EditorScope *scope, Text *name, void *object) {
    g_advert_window++;
    const uint32_t own_scope = 0x1103b38, billboard_kind = 0x130b5c8;
    const Parts part = {self};
    const auto byte = [self](uint32_t at) -> uint8_t & { return *((uint8_t *)self + at); };
    make_as(0x467a80, self, own_scope, scope, name);
    self->at(0xe8) = 0xf270f4;
    self->at(0xec) = 0;
    hears(self, 0xf0);
    self->at(0xf8) = 0xf27108;
    self->at(0xfc) = 0;
    static const uint32_t calls[6][2] = {{0, 0xf27898}, {4, 0xf27884}, {0xd4, 0xf27880}, {0xe8, 0xf2786c}, {0xf0, 0xf27864}, {0xf8, 0xf2785c}};
    for (const auto &c : calls) self->at(c[0]) = c[1];
    part(0x100) = made(0x16c, 0x6a43e0, 0u);
    part(0x104) = made(0xd4, 0x6af7e0);
    for (uint32_t at = 0x108; at <= 0x128; at += 4) self->at(at) = 0;
    self->at(0x120) = ~0u;
    KindReference &of = *(KindReference *)&self->at(0x12c);
    refer_to_object(&of.to, object);
    of.to.calls = 0xf2776c;
    of.as_kind = object;
    of.looked = 1;
    byte(0x148) = object != nullptr;
    byte(0x149) = 1;
    const auto button = [self](uint32_t called, uint32_t action) { return new_named_in(self, own_scope, 0x13c, called, 0x67be80, action, 1u); };
    part(0x14c) = button(0xf27a54, 0x1b);
    part(0x150) = button(0xf27a44, 0x1c);
    part(0x154) = made(0xd4, 0x6af7e0);
    self->at(0x158) = 0;
    part(0x15c) = new_text(8);
    part(0x160) = new_text();
    part(0x164) = new_text();
    self->at(0x168) = self->at(0x16c) = 0;
    part(0x170) = made(0x1d0, 0x6a07e0, 1u);
    part(0x174) = button(0xf27a38, 0x4a9c40f);
    part(0x178) = new_text();
    part(0x17c) = button(0xf27a28, 0x4a9c410);
    part(0x180) = new_text();
    byte(0x184) = 0;
    self->at(0x188) = ~0u;
    self->at(0x18c) = 0;
    *(TextBlock **)&self->at(0x19c) = no_wide_text();

    {
        const NamedPicture back(0xf27a10);
        call<void, const void *, uint32_t>(0x6b0230, self, back.found, 0);
    }
    part.add(0x100);
    {
        Text documents, pictures;
        Text *const in = call<Text *>(0x458130, &documents);
        change_text(self, 0x19c, *call<const Text *, Text *, const char *>(0x403be0, in, &pictures, name_at(0xf27a00)));
    }
    call<void>(0x4214f0, self);
    Window *const over = new_plain_window(0xe0, 0x1103b34);
    if (over) {
        over->at(0) = 0xf273b8;
        over->at(4) = 0xf273a0;
        over->at(0xd4) = (uint32_t)(uintptr_t)self;
        over->at(0xd8) = ~0u;
        *((uint8_t *)over + 0xdc) = 0;
    }
    part(0x158) = over;
    over->at(0x94) |= 0x18;
    static const uint32_t shown[4] = {0x158, 0x160, 0x15c, 0x164};
    for (uint32_t at : shown) part.add(at);
    change_text_named(part(0x164), 0x114, byte(0x148) ? 0xf279e8 : 0xf27698);

    static const uint32_t icons[2][2] = {{0x14c, 0x1303570}, {0x150, 0x1301c64}};
    for (const auto &i : icons) {
        Window *const w = part(i[0]);
        call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(
            0x67b710, w, game(0x12fe044), game(0x12fdb20), game(0x12fe044), game(0x12fdb20), game(0x12fb464), game(0x12fe044), 1);
        set_icon(w, i[1], 0);
        can_press(w);
    }
    Window *const corner = part(0x154);
    {
        const NamedPicture back(0xf279c0);
        call<void, const void *, uint32_t>(0x6b0230, corner, back.found, 1);
    }
    grow_to(corner, 36.0f, 20.0f);
    part.add(0x154);
    const auto in_corner = [&](uint32_t at, float left) { put_box(part(at), corner, left, 3.0f, Layout::width(part(at)), Layout::height(part(at)), 4); };
    in_corner(0x150, 3.0f);
    in_corner(0x14c, 19.0f);
    if (game(0x1103b9c)) {                               // (for the developers)
        part(0x18c) = button(0xf27a54, 0xcc10b9dd);
        call<void, const char *>(0x67bb20, part(0x18c), name_at(0xf279ac));
        part.add(0x18c);
    }
    call<void, uint32_t>(0x41e400, self, self->at(0x120));
    to_the_top(part(0x100));
    for (uint32_t at = 0x170; at <= 0x180; at += 4) part.add(at);
    if (!byte(0x148)) return self;

    // ---- the adverts made for what the billboard's thing is
    void *const all = (void *)(uintptr_t)(game(0x1106e38) + 0x84c);
    const auto billboard = [&of] {
        if (!of.looked) {
            of.as_kind = part_of_kind(*(void **)(uintptr_t)(of.to.handle + 0xc), billboard_kind);
            of.looked = 1;
        }
        return (const Advertised *)of.as_kind;
    };
    const uint32_t *const item = billboard()->item;
    enum { kKnowsItsGroup = 0x20000 };                   // (written by a late enough version)
    const int32_t group = (int32_t)(item[2] & 0xffff0000) < kKnowsItsGroup ? -1 : (int32_t)item[0xe8 / 4];
    struct AdvertList {
        uint32_t pad[2];
        int32_t count;                   // +8
    };
    Window *const page = part(0x16c) = made(0x16c, 0x6a43e0, 0u);
    const auto look_for = [all](int32_t k, int32_t how) { return call<int32_t, int32_t, int32_t>(0x45ef10, all, k, how); };
    int32_t n = 0;
    for (int32_t k = 0; k < ((const AdvertList *)all)->count; k++) {
        if (look_for(k, group) == -1) continue;
        const int32_t advert = look_for(k, 2);
        if (advert == -1) continue;
        n++;
        Window *const w = made(0xe4, 0x41d4c0, advert, self);
        call<void, int32_t>(0x41bb30, &self->at(0x124), n);
        field<Window *>(self, 0x124)[n - 1] = w;
        const Exact top = (Exact)(n - 1) * 68.0f;
        Rows::put(w, page, {0, (float)top, 180.0f, (float)(top + 68.0f)});
    }
    scrolls_over(page, 0, 0, 170.0f, kept((Exact)n * 68.0f));
    part.add(0x16c);
    to_the_top(page);

    const int32_t chosen = billboard()->advert;
    self->at(0x188) = (uint32_t)chosen;
    const Adverts *const adverts = (const Adverts *)(uintptr_t)game(0x1106e38);
    const uint32_t *const advert = chosen < 0 || chosen >= adverts->count ? adverts->none : adverts->list[chosen];
    if (advert && (int32_t)advert[0x44 / 4] > 1) byte(0x184) = 1;
    const int32_t *const films = *(const int32_t *const *)(uintptr_t)((const uint32_t *)(uintptr_t)billboard()->shown[3])[0x18 / 4];
    if (films) byte(0x149) = *films <= 0 || *films > 3;
    return self;
}
static const uint8_t advert_window_original[] = {0x6a, 0xff, 0x68, 0xef, 0x72, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AdvertWindow::Build", 0x4224f0, advert_window_original, &advert_window_build, &g_advert_window);

// ---- PoolFilterDialog::Build(this, scope, name, on, filter) (0xA9DBB0): a pool's filter --------------------------------------------------
// thiscall, ret 0x10, gives this: its constructor. How often it is inspected, what cleans the water, and how well it has held.
namespace {
Window *new_title_of(uint32_t name) {    // (from the things' table)
    void *const p = memory(0x130);
    if (!p) return nullptr;
    const NamedText text(name, 0x4040f0, kThings);
    return call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x6ab4e0, p, 0, 0, text.found, 0x210);
}
// a line of a title and what is to be said after it
Window *new_line(uint32_t name) {
    void *const p = memory(0xe4);
    if (!p) return nullptr;
    const Text after(wide_text(name_at(0xf2738c)));
    const NamedText text(name, 0x4040f0, kThings);
    const Text before(wide_or_none(text.chars()));
    return call<Window *, const Text *, const Text *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x6160d0, p, &before, &after, 15, 0x10f2534, 0x10f2538, 0, 0, 0);
}
template <int N> void entries_from(Window *list, Text *(__fastcall *of)(Text *, int32_t)) {
    Entries entries(list);
    entries.count(N);
    for (int32_t k = 0; k < N; k++) {
        Text text;
        entries.set(k, *of(&text, k));
    }
}
}   // namespace
static volatile long g_pool_filter;
static Window *__fastcall pool_filter_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint32_t filter) {
    g_pool_filter++;
    const uint32_t own_scope = 0x13cdfe0;
    typedef Text *(__fastcall *TextOf)(Text *, int32_t);
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, on);
    hears(self, 0xd8);
    self->at(0) = 0xf92078;
    self->at(4) = 0xf92064;
    self->at(0xd8) = 0xf9205c;
    self->at(0xe0) = filter;
    part(0xe4) = new_title_of(0xf389e8);
    part(0xe8) = new_list();
    part(0xec) = new_text();
    part(0xf0) = new_list();
    part(0xf4) = new_line(0xf389b4);
    part(0xf8) = new_title_of(0xf9217c);
    part(0xfc) = new_text();
    part(0x100) = new_named_in(self, own_scope, 0x13c, 0xf38978, 0x67be80, 0x11u, 0x100u);
    part(0x104) = new_title_of(0xf38a34);
    part(0x108) = made(0x110, 0x6a3540, 0u, 0u);
    part(0x110) = new_text();
    part(0x114) = new_title_of(0xf38a10);
    part(0x118) = made(0x110, 0x6a3540, 0u, 0u);
    part(0x120) = new_text();
    part(0x124) = new_line(0xf38984);
    listen_once(scope, own_scope, 0x1400128, 0xd8);

    const auto title = [&part, self](uint32_t at, float y) { Rows::put(part(at), self, {5.0f, y, 125.0f, y + 16.0f}); };
    const auto beside = [&part, self](uint32_t at, float y) { Rows::put(part(at), self, {130.0f, y, 305.0f, y + 16.0f}); };
    const auto colour = [&part](uint32_t at) { part(at)->at(0xe0) = game(0x10f2534); };
    title(0x104, 80.0f);
    colour(0x104);
    beside(0x108, 80.0f);
    Window *const held = part(0x108);
    held->at(0x108) = 0xff00ff00;
    held->at(0x104) = 0xffbfbfbf;
    call<void, float, float>(0x6a2b80, held, 0, 1.0f);
    self->at(0x10c) = 0;
    call<void, void *>(0x6a3120, held, &self->at(0x10c));
    Rows::put(part(0x110), self, {310.0f, 80.0f, 370.0f, 96.0f});
    title(0xe4, 62.0f);
    colour(0xe4);
    entries_from<7>(part(0xe8), (TextOf)0x4c3eb0);
    beside(0xe8, 62.0f);
    title(0xec, 44.0f);
    change_text_named(part(0xec), 0x114, 0xf9216c);
    colour(0xec);
    entries_from<3>(part(0xf0), (TextOf)0xa7c8c0);
    beside(0xf0, 44.0f);
    Rows::put(part(0xf4), self, {5.0f, 26.0f, 355.0f, 42.0f});
    float room[4];
    Window *const dirt = part(0xf8);
    Rows::put(dirt, self, {5.0f, 8.0f, Rows::size(dirt, room)[0] + 5.0f, 24.0f});
    colour(0xf8);
    const Exact after = (Exact)dirt->right + 5.0f;
    Rows::put(part(0xfc), self, {(float)after, 8.0f, (float)(after + 350.0f), 24.0f});
    Window *const mechanic = part(0x100);
    put_at(mechanic, self, 353.0f, 8.0f);
    set_icon(mechanic, 0x12f8f64, 0);
    can_press(mechanic);
    make_round(mechanic);
    set_tooltip_in(kThings, mechanic, 0xf34004);
    Layout::sides(self, self->left, self->top, (Exact)self->left + 420.0f, Layout::height(self) + self->top);
    *(uint32_t *)0x10eeab0 = 8;
    return self;
}
static const uint8_t pool_filter_original[] = {0x6a, 0xff, 0x68, 0xe1, 0x6a, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PoolFilterDialog::Build", 0xa9dbb0, pool_filter_original, &pool_filter_build, &g_pool_filter);

// ---- CircularView::Build(this, scope, name, on_the_left) (0x63BA10): the round window in a corner, with a panel beside it -----------------
// thiscall, ret 0xC, gives this: its constructor.
static volatile long g_circular_view;
static Window *__fastcall circular_view_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t side) {
    g_circular_view++;
    const uint32_t own_scope = 0x12f7e94, circle_scope = 0x12f7e9c, kNotPressed = 0x18;
    const bool left = (uint8_t)side;
    const Parts part = {self};
    const auto circle = [](uint32_t called, float inner) -> Window * {   // (a round picture, only pressed within that much of it)
        void *const p = memory(0xd8);
        if (!p) return nullptr;
        const NamedPicture picture(called);
        Window *const w = (Window *)p;
        {
            Text full;
            const Text *const named = call<const Text *, uint32_t>(0x41c740, &full, game(circle_scope));
            call<void, uint32_t, const Text *, const uint32_t *, uint32_t>(0x69a280, w, game(circle_scope), named, picture.found, 1);
        }
        w->at(0) = 0xf49170;
        w->at(4) = 0xf49158;
        number(w, 0xd4) = inner;
        registered_now(circle_scope);
        w->at(0x94) &= ~kNotPressed;
        return w;
    };
    name_window(self, own_scope, scope, name);
    *((uint8_t *)self + 0xd4) = (uint8_t)side;
    self->at(0) = 0xf48ef8;
    self->at(4) = 0xf48ee4;
    self->at(0xd8) = self->at(0xdc) = 0;
    part(0xe0) = circle(0xf49320, 1.0f);
    part(0xe4) = circle(0xf4930c, 0.15f);
    part(0xe8) = new_picture(0xf492f8, 0);
    part(0xec) = circle(left ? 0xf492e0 : 0xf492c8, 0.15f);
    part(0xf0) = new_picture(left ? 0xf492ac : 0xf49290, 0);
    {
        Window *w = nullptr;
        if (void *const p = memory(0xdc)) {
            const NamedPicture picture(0xf36b18);
            w = call<Window *, uint32_t, uint32_t, Window *, const uint32_t *, uint32_t, uint32_t>(0x63ccb0, p, 0, 0, self, picture.found, 0, left ? side : 0);
        }
        part(0xf4) = w;
    }
    part(0xf8) = new_named_in(self, own_scope, 0x144, 0xf4927c, 0x67c370, 0x100u);
    part(0xfc) = new_picture(0xf4926c, 0);
    if (!scope) registered_now(own_scope);

    Window *const solid = part(0xe0), *const hollow = part(0xe4), *const shadow = part(0xe8), *const edge = part(0xec), *const edge_shadow = part(0xf0);
    Window *const panel = part(0xf4), *const close = part(0xf8), *const patch = part(0xfc);
    Window *const pressed[3] = {solid, hollow, edge}, *const not_pressed[3] = {shadow, edge_shadow, patch};
    for (Window *w : pressed) w->at(0x94) &= ~kNotPressed;
    for (Window *w : not_pressed) w->at(0x94) |= kNotPressed;
    const auto as_the_circle = [solid](Window *w) { sides_from_corner(w, Layout::width(solid), Layout::height(solid)); };
    as_the_circle(hollow);
    as_the_circle(shadow);
    call<void, float>(0x67a8c0, close, 1.3f);
    set_picture(close, 0x1303578, 1);
    close->at(0x140) = (uint32_t)(uintptr_t)self;
    close->at(0x13c) = 0x63a6f0;                         // (what it does)
    sides_from_corner(panel, left ? 570.0f : 350.0f, 130.0f);
    add_to(close, self);
    grow_to(close, 14.0f, 14.0f);
    self->at(0x94) |= kNotPressed;
    const auto show = [&](Window *w) {
        add_to(w, self, 7);
        as_the_circle(w);
    };
    show(solid);
    show(hollow);
    show(edge);
    add_to(patch, edge, 7);
    grow_to(patch, 35.0f, 18.0f);
    add_to(panel, self, 7);
    show(edge_shadow);
    show(shadow);
    return self;
}
static const uint8_t circular_view_original[] = {0x6a, 0xff, 0x68, 0x9c, 0x12, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("CircularView::Build", 0x63ba10, circular_view_original, &circular_view_build, &g_circular_view);

// ---- ChallengesPage::Layout(this) (0x6C8CD0): the scenario editor's page about a challenge, laid out --------------------------------------
// thiscall, no arguments. From the top: the challenge's picture and what it asks for, the rewards that aren't asked for yet to choose from,
// then rows of its settings.
static volatile long g_challenges_page;
static void __fastcall challenges_page_layout(Window *self) {
    g_challenges_page++;
    const Layout in = {self};
    enum { kMostAsked = 8 };
    const auto asked_count = [self] { return call<int32_t, uint32_t>(0x6c80c0, (void *)(uintptr_t)game(0x1305e20), self->at(0x218)); };
    const auto asked = [self](int32_t k) { return call<uint8_t *, uint32_t, int32_t>(0x6c8180, (void *)(uintptr_t)game(0x1305e20), self->at(0x218), k); };
    const int32_t count = asked_count();
    for (int32_t k = 0; k < count; k++) call<void>(0x6d6160, asked(k));
    {
        Window *const picture = in.part(0x1a4);
        Layout::box(picture, (70.0f - Layout::width(picture)) * 0.5f, (70.0f - Layout::height(picture)) * 0.5f, Layout::width(picture), kept(Layout::height(picture)));
    }
    const int32_t chosen = (int32_t)in.part(0x1a8)->at(0x174);
    if (chosen >= 0) {
        uint8_t *const c = asked(chosen);
        Window *const &shown = *(Window *const *)(c + 0x58);
        if (!shown) own<void>(c, 0x58);                  // (which makes it)
        if (shown) Rows::put(shown, self, {80.0f, 0, (float)(in.width() - 70.0f - 10.0f + 80.0f), 70.0f});
    }
    Layout::sides(in.part(0x210), 0, 80.0f, in.width(), 182.0f);
    Layout::sides(in.part(0x1a8), 2.0f, 82.0f, in.width() - 4.0f + 2.0f, 180.0f);
    float y = 192.0f;

    // ---- what else could be asked for
    in.hide(0x214);
    in.hide(0x118);
    Entries list(in.part(0x118));
    list.count((int32_t)game(0x1305f4c) + 1);
    list.set(0, Text(kept_text(0x1300750)));
    int32_t entries = 1;
    for (int32_t k = 0; k < (int32_t)game(0x1305f4c); k++) {
        void *const kind = ((void *const *)(uintptr_t)game(0x1305f44))[k];
        if (!own<uint8_t>(kind, 8)) continue;
        if (own<uint8_t>(kind, 0xc)) {                   // (only once: is it asked for already)
            int32_t i = 0;
            for (; i < count; i++) {
                uint8_t *const a = asked(i);
                if (a && own<void *>(a, 0x20) == kind) break;
            }
            if (i < count) continue;
        }
        {
            Text named;
            list.set(entries, *own<const Text *>(kind, 4, &named));
        }
        field<void *>(self, 0x1a0)[entries - 1] = kind;
        entries++;
    }
    list.count(entries);
    list.select(0);
    const auto show = [](Window *w, float left, float top, Exact right, float bottom) {
        const Rect to = {left, top, (float)right, bottom};
        call<void, const Rect *>(0x6afd40, w, &to);
    };
    if (count < kMostAsked && entries > 1) {
        show(in.part(0x214), 0, 192.0f, in.width(), 210.0f);
        show(in.part(0x118), 2.0f, 194.0f, in.width() - 4.0f + 2.0f, 208.0f);
        y = 220.0f;
    }
    {
        Window *const only = in.part(0x20c);
        {
            const Text help(kept_text(0x13015c0));
            call<void, const Text *>(0x6ae070, only, &help);
        }
        label_with(only, Text(kept_text(0x1303fc0)));
        Layout::sides(only, 0, y, in.width(), (Exact)y + 18.0f);
    }
    const auto down = [&y](float by) { y = kept((Exact)y + by); };
    down(28.0f);

    // ---- rows of titles as wide as they are and what they are about, each after the one before
    float room[4];
    const auto size = [&](uint32_t at) { return Rows::size(in.part(at), room)[0]; };
    const auto after = [&](uint32_t before, float gap, uint32_t at, float wide) {
        const Exact left = (Exact)in.part(before)->right + gap;
        Layout::sides(in.part(at), left, y, left + wide, (Exact)y + 18.0f);
    };
    const auto first = [&](uint32_t at) { Layout::sides(in.part(at), 0, y, size(at), (Exact)y + 18.0f); };
    if (expansions() & 2) {
        const float wide = size(0x158);
        const Exact left = (Exact)size(0x13c) + 8.0f;
        Layout::sides(in.part(0x158), left, y, left + wide, (Exact)y + 18.0f);
        after(0x158, 8.0f, 0x15c, 100.0f);
        down(18.0f);
    }
    first(0x13c);
    after(0x13c, 8.0f, 0x140, size(0x140));
    after(0x140, 8.0f, 0x144, 100.0f);
    after(0x144, 8.0f, 0x148, size(0x148));
    after(0x148, 8.0f, 0x14c, 100.0f);
    after(0x14c, 8.0f, 0x150, size(0x150));
    after(0x150, 8.0f, 0x154, language_is(name_at(0xf28e7c)) ? 80.0f : 100.0f);
    down(28.0f);
    first(0x1cc);
    after(0x1cc, 4.0f, 0x1d0, 270.0f);
    after(0x1d0, 8.0f, 0x1f4, size(0x1f4));
    after(0x1f4, 8.0f, 0x1f8, 88.0f);
    after(0x1f8, 8.0f, 0x1fc, size(0x1fc));
    after(0x1fc, 8.0f, 0x200, 88.0f);
    down(28.0f);
    first(0x204);
    after(0x204, 10.0f, 0x208, 110.0f);
    down(28.0f);

    // ---- and four whose titles are as wide as the widest, with the rest of the line for the other
    static const uint32_t titles[4] = {0xf8, 0x100, 0x108, 0x110};
    float widest = size(titles[0]);
    for (int k = 1; k < 4; k++) {
        const float wide = size(titles[k]);
        if (widest < wide) widest = wide;
    }
    for (int k = 4; k--;) {
        const float bottom = kept((Exact)y + (k ? 32.0f : 16.0f));
        Window *const title = in.part(titles[k]);
        Layout::sides(title, 0, y, widest, bottom);
        const Exact left = (Exact)title->right + 10.0f;
        Layout::sides(in.part(titles[k] + 4), left, y, in.width() - left + left, bottom);
        down(42.0f);
    }
}
static const uint8_t challenges_page_original[] = {0x6a, 0xff, 0x68, 0x2c, 0x14, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ChallengesPage::Layout", 0x6c8cd0, challenges_page_original, &challenges_page_layout, &g_challenges_page);

// ---- SoundTrackEditor::Build(this, scope, name, sounds, distances, chosen, timeline, editor) (0x8883A0): an animation's sounds, over time ---
// thiscall, ret 0x1C, gives this: its constructor. The developers' editor of which sound starts, stops and changes when: four tracks under
// each other (how high, how loud, off and on), over the names of the sounds and a button for each track to put a key in.
namespace {
struct SoundEvent {                      // (how many there are goes by the last's kind: 0)
    float at;
    uint32_t kind;                       // 1 starts, 2 stops, 3 how loud, 4 how high
};
struct SoundNames {
    int32_t count;
    const char *const *names;            // +4
    int32_t tracks;                      // +8
    const uint8_t *const *events;        // +0xC: a track's each
};
struct Timeline {
    uint32_t pad0;
    int32_t count;                       // +4
    uint32_t pad8;
    const float *lengths;                // +0xC: of each part of the animation
};
void append(Text &to, const Text &from) {
    const uint32_t n = from.block->length;
    call<void, uint32_t>(0xbcffe0, &to, to.block->length + n + 1);
    uint16_t *const at = to.block->wide + to.block->length;
    uint32_t k = 0;
    for (; k < n && from.block->wide[k]; k++) at[k] = from.block->wide[k];
    at[k] = 0;
    to.block->length += n;
}
void replace(Text &held, const Text &by) {
    if (by.block == held.block) return;
    let_go(held.block);
    held.block = by.shared();
}
}   // namespace
static volatile long g_sound_editor;
static Window *__fastcall sound_editor_build(Window *self, void *, EditorScope *scope, Text *name, const SoundNames *sounds, float *distances, uint32_t chosen,
                                             const Timeline *timeline, uint8_t *editor) {
    g_sound_editor++;
    const uint32_t own_scope = 0x1310fb4;
    const Parts part = {self};
    const Layout in = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf79620;
    self->at(4) = 0xf7960c;
    self->at(0xd4) = (uint32_t)(uintptr_t)sounds;
    self->at(0xd8) = (uint32_t)(uintptr_t)distances;
    self->at(0xdc) = chosen;
    self->at(0xe0) = (uint32_t)(uintptr_t)editor;
    self->at(0xec) = 0;
    if (!scope) registered_now(own_scope);

    // ---- the sounds' names, each up to its colon, in one line
    part(0xf0) = new_text();
    Text all(no_wide_text());
    for (int32_t k = 0; k < sounds->count; k++) {
        Text one(no_wide_text());
        if (const char *const from = sounds->names[k]) {
            {
                Text whole;
                replace(one, *((const Text *(__fastcall *)(Text *, const char *))0xbdb590)(&whole, from));
            }
            Text before;
            const int32_t colon = call<int32_t, uint32_t, uint32_t>(0xbced70, &one, ':', 0);
            replace(one, *call<const Text *, Text *, uint32_t, int32_t>(0xbd0810, &one, &before, 0, colon));
        } else {
            let_go(one.block);
            one.block = wide_text(name_at(0xf79ea0));
        }
        if (k > 0) append_bytes(all, (const unsigned char *)name_at(0xf28e54));
        append(all, one);
    }
    change_text(part(0xf0), 0x114, all);
    fit_here(part(0xf0));
    const auto square_by = [&part](uint32_t at, uint32_t by) {
        const Exact side = Layout::height(part(by));
        sides_from_corner(part(at), side, side);
    };
    part(0xe8) = new_button(0xd5321, 2);
    square_by(0xe8, 0xf0);
    part(0xe4) = call<Window *, uint32_t>(0x827840, field<void>(field<void>(editor, 0x170), 0x158), self->at(0xdc));
    fit_here(part(0xe4));
    set_tooltip(part(0xe4), 0xf79e8c);

    // ---- the tracks: each its title, its button for a key and itself
    const Text hint(wide_text(name_at(0xf79e58)));
    const auto head = [&](uint32_t title, uint32_t called, uint32_t button, uint32_t action) {
        part(title) = new_title(called);
        fit_here(part(title));
        part(button) = new_button(action, 1);
        square_by(button, title);
        call<void, const Text *>(0x6ae070, part(button), &hint);
    };
    const auto keys = [&](uint32_t at, uint32_t colour) {
        part(at) = made(0x110, 0x888140, colour, timeline, self);
        set_tooltip(part(at), 0xf79e38);
    };
    const auto curve = [&](uint32_t at, uint32_t colour, float most) {
        part(at) = made(0x120, 0x8868b0, colour, most, timeline, self);
        set_tooltip(part(at), 0xf79e38);
    };
    const uint32_t on = 0xf4, on_key = 0xf8, on_track = 0xfc, off = 0x100, off_key = 0x104, off_track = 0x108;
    const uint32_t loud = 0x10c, loud_track = 0x110, loud_key = 0x114, high = 0x118, high_track = 0x11c, high_key = 0x120;
    head(on, 0xf79e48, on_key, 0xd5322);
    keys(on_track, 0xff33cc33);
    head(off, 0xf79e28, off_key, 0xd5323);
    keys(off_track, 0xffcc3333);
    head(loud, 0xf79e14, loud_key, 0xd5324);
    curve(loud_track, 0xff333333, 1.0f);
    head(high, 0xf79e00, high_key, 0xd5325);
    curve(high_track, 0xff3333cc, 4.0f);

    // ---- from how near to how far it is heard
    enum { kNumbers = 3 };
    float *const heard = (float *)(uintptr_t)self->at(0xd8);
    if (heard) {
        static const uint32_t titles[kNumbers] = {0xf79df0, 0xf79de0, 0xf79dd0};
        for (uint32_t k = 0; k < kNumbers; k++) {
            const bool whole = k == 2;
            Window *const title = part(0x124 + 8 * k) = new_text();
            set_c_text(title, titles[k]);
            Window *const w = part(0x128 + 8 * k) = made(0x10c, 0x6a8d00, whole ? 0u : 0x800u);
            if (whole) goes_whole(w, 0, 4, 1);
            else goes(w, -1.0f, 400.0f, 1.0f);
            (whole ? sets_whole : sets)(w, heard + k);
        }
    } else
        for (uint32_t at = 0x124; at <= 0x138; at += 4) self->at(at) = 0;

    // ---- laid out, from the top: the numbers, then the tracks
    const float tall = *(const volatile uint8_t *)0x1310f9d ? 200.0f : 60.0f;
    Exact y = 0;
    if (part(0xd8)) {
        float room[4], x = 0;
        for (uint32_t k = 0; k < kNumbers; k++) {
            Window *const title = part(0x124 + 8 * k), *const w = part(0x128 + 8 * k);
            const float wide = Rows::size(title, room)[0];
            const Exact left = k ? (Exact)part(0x120 + 8 * k)->right + 8.0f : (Exact)x;
            Rows::put(title, self, {(float)left, 16.0f, (float)(left + wide), 32.0f});
            const Exact beside = (Exact)title->right + 4.0f;
            Rows::put(w, self, {(float)beside, 16.0f, (float)(beside + 60.0f), 32.0f});
        }
        y = (Exact)part(0x130)->top + 20.0f;
    }
    const auto put_title = [&](uint32_t at, Exact top) { put_at(part(at), self, 0, top); };
    const float step = kept((Exact)tall + 4.0f);
    put_title(high, y);
    put_title(loud, (Exact)part(high)->top + ((Exact)tall + 4.0f));
    put_title(off, (Exact)part(loud)->top + step);
    put_title(on, (Exact)part(off)->bottom + 4.0f);
    put_title(0xe8, (Exact)part(on)->bottom + 4.0f);
    const auto put_after = [&](uint32_t at, uint32_t before) {
        const float height = kept(Layout::height(part(at)));
        put_box(part(at), self, (Exact)part(before)->right + 4.0f, part(0xe8)->top, Layout::width(part(at)), height);
    };
    put_after(0xe4, 0xe8);
    put_after(0xf0, 0xe4);
    Layout::sides(self, self->left, self->top, (Exact)self->left + (*(const volatile uint8_t *)0x1310f9c ? 2000.0f : 500.0f), (Exact)self->top + part(0xf0)->bottom);

    // ---- the keys' buttons at the right of the widest title, the tracks in what is left
    Exact widest = Layout::width(part(high));
    const auto wider = [&widest](Exact wide) {
        if (widest < wide) widest = wide;
    };
    const auto both = [&part](uint32_t a, uint32_t b) { return Layout::width(part(a)) + Layout::width(part(b)) + 4.0f; };
    wider(Layout::width(part(loud)));
    wider(both(off, off_key));
    wider(both(on, on_key));
    wider(both(loud, loud_key));
    wider(both(high, high_key));
    const float left = kept(widest + 4.0f), wide = kept(in.width() - left), edge = kept((Exact)left - 4.0f);
    const auto put_key = [&](uint32_t at, uint32_t title) {
        Window *const w = part(at);
        const float height = kept(Layout::height(w));
        put_box(w, self, edge - Layout::width(w), part(title)->top, Layout::width(w), height);
    };
    put_key(on_key, on);
    put_key(off_key, off);
    put_key(loud_key, loud);
    put_key(high_key, high);
    const float right = kept((Exact)wide + left);
    const auto put_track = [&](uint32_t at, uint32_t title, Exact height) {
        const float top = part(title)->top;
        Rows::put(part(at), self, {left, top, right, (float)(top + height)});
    };
    put_track(high_track, high, tall);
    put_track(loud_track, loud, tall);
    put_track(off_track, off, Layout::height(part(off)));
    put_track(on_track, on, Layout::height(part(on)));

    // ---- the keys there are
    const auto made_of = [self] { return field<const SoundNames>(self, 0xd4); };
    if (made_of()->tracks != timeline->count) {
        const Text title(wide_text(name_at(0xf79dcc)));
        const Text wrong(wide_text(name_at(0xf79d9c)));
        ((void(__fastcall *)(const Text *, const Text *))0x468450)(&wrong, &title);
    }
    float from = 0;
    for (int32_t k = 0; k < made_of()->tracks; k++) {
        const uint8_t *at = made_of()->events[k];
        bool more = at;
        while (more) {
            const SoundEvent &e = *(const SoundEvent *)at;
            at += sizeof(SoundEvent);
            switch (e.kind) {
            case 0: more = false; break;
            case 1: call<void, float>(0x8849b0, part(on_track), kept((Exact)e.at + from)); break;
            case 2: call<void, float>(0x8849b0, part(off_track), kept((Exact)e.at + from)); break;
            case 3:
            case 4: {
                const uint32_t value = ((const uint32_t *)at)[0];
                const float when = ((const float *)at)[1];
                at += 8;
                call<void, float, uint32_t>(0x8850f0, part(e.kind == 3 ? loud_track : high_track), kept((Exact)when + from), value);
                break;
            }
            }
        }
        from = kept((k < timeline->count ? (Exact)timeline->lengths[k] : 0.0f) + from);
    }
    call<void>(0x8860f0, self);
    return self;
}
static const uint8_t sound_editor_original[] = {0x6a, 0xff, 0x68, 0x00, 0x4a, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SoundTrackEditor::Build", 0x8883a0, sound_editor_original, &sound_editor_build, &g_sound_editor);
