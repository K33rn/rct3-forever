// Hand-written rewrites, batch 9h: windows made whole. Tests in tools/equiv/tests/hand9h.inc.
#include "window_layout.h"

namespace {
// buttons that each turn a bit of a number on and off, with their pictures (the last state looks like the first) and what they say
struct Toggle {
    uint32_t pictures[5], says;
};
Window *new_toggle(uint32_t *bits, uint32_t bit, const Toggle &t) {
    Window *const w = made(0x144, 0x68cd80, (void *)bits, bit, 0u, 0x22u);
    const uint32_t first = game(t.pictures[0]);
    call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(
        0x67b710, w, first, game(t.pictures[1]), game(t.pictures[2]), game(t.pictures[3]), game(t.pictures[4]), first, 1);
    return w;
}
}   // namespace

// ---- Window::Build4D6730(this, of) (0x4D6730): eight lines of text about something and a button under them, at the right of the
// screen. thiscall, ret 4, gives this: its constructor.
static volatile long g_eight_lines;
static Window *__fastcall eight_lines_build(Window *self, void *, uint8_t *of) {
    g_eight_lines++;
    call<void, uint32_t, uint32_t>(0x6af7e0, self, 0, 0);
    call<void, void *, Window *>(0x7fade0, (uint8_t *)self + 0xd4, of ? of + 4 : nullptr, self);
    self->at(0) = 0xf33950;
    self->at(4) = 0xf33938;
    self->at(0xd4) = 0xf33930;
    self->at(0xec) = (uint32_t)(uintptr_t)of;
    Window **const part = (Window **)&self->at(0xf0);
    for (int k = 0; k < 8; k++) part[k] = new_text();
    part[8] = new_button(0x1b, 1);
    for (int k = 0; k < 9; k++) put_box(part[k], self, 0, 20.0f * (8 - k), 200.0f, 20.0f);
    grow_to(self, 200.0f, 180.0f);
    Window *const all = screen();
    put_at(self, all, Layout::width(all) - Layout::width(self), Layout::height(all) * 0.5f);
    return self;
}
static const uint8_t eight_lines_original[] = {0x6a, 0xff, 0x68, 0xa9, 0x46, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Window::Build4D6730", 0x4d6730, eight_lines_original, &eight_lines_build, &g_eight_lines);

// ---- Guest::DescribeCounts(this, ?, ?, kind, of) (0x7E2E60): the box that shows one of a guest's numbers -------------------------
// thiscall, ret 0x10, gives this: its constructor. The counts of what they have done and bought are shown in words, from none to
// "many": six texts kept in a table of their own. How its digits are written goes by the kind too.
static volatile long g_guest_count;
static Window *__fastcall guest_count_build(Window *self, void *, uint32_t, uint32_t, uint32_t kind, uint32_t of) {
    g_guest_count++;
    call<void, uint32_t, uint32_t, uint32_t>(0x6a18b0, self, 0, 0, 0x2014);
    self->at(0) = 0xf72c18;
    self->at(4) = 0xf72c04;
    self->at(0x154) = kind;
    self->at(0x158) = of;
    self->at(0x15c) = 0;
    enum { kFirstInWords = 17 };
    static const uint32_t words[5][6] = {
        {0xf72fd8, 0xf72fc8, 0xf72fb8, 0xf72fa8, 0xf72f98, 0xf72f88},      // rides
        {0xf72f74, 0xf72f60, 0xf72f4c, 0xf72f38, 0xf72f24, 0xf72f10},      // food
        {0xf72f00, 0xf72ef0, 0xf72ee0, 0xf72ed0, 0xf72ec0, 0xf72eac},      // drinks
        {0xf72e98, 0xf72e84, 0xf72e70, 0xf72e5c, 0xf72e48, 0xf72e34},      // souvenirs
        {0xf53e30, 0xf53e3c, 0xf53e48, 0xf53e54, 0xf53e64, 0xf53e70}};     // minutes
    uint32_t mask = 0x1f800, how;
    if (kind > 23) return self;
    if (kind == 0 || (kind >= 9 && kind < kFirstInWords)) how = 0x1000;
    else if (kind == 1 || kind == 2) how = 0x4800;
    else if (kind < 9 || kind >= kFirstInWords + 5) how = 0;
    else {
        void *const p = memory(0xac);
        uint8_t *const table = p ? call<uint8_t *>(0x7e2220, p) : nullptr;
        self->at(0x15c) = (uint32_t)(uintptr_t)table;
        for (uint32_t k = 0; k < 6; k++) {
            const NamedText word(words[kind - kFirstInWords][k]);
            call<void, const uint32_t *>(0xbd14e0, table + 4 + 0x1c * k, word.found);
        }
        self->at(0x150) = (uint32_t)(uintptr_t)table;
        mask = 0x1f806, how = 0x7000;
    }
    call<void, uint32_t, uint32_t>(0x6a9e50, self, mask, how);
    return self;
}
static const uint8_t guest_count_original[] = {0x6a, 0xff, 0x68, 0xaf, 0x92, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Guest::DescribeCounts", 0x7e2e60, guest_count_original, &guest_count_build, &g_guest_count);

// ---- LandscapeResize::Build(this, scope, name, of) (0x45D090): the dialog that makes the park's land larger or smaller ----------
// thiscall, ret 0xC, gives this: its constructor. Columns and rows, each with more and fewer at either end.
static volatile long g_land_resize;
static Window *__fastcall land_resize_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t of) {
    g_land_resize++;
    const uint32_t own = 0x1106de0, number_scope = 0x1106ddc;
    const auto part = [self](uint32_t at) -> Window *& { return *(Window **)&self->at(at); };
    name_window(self, own, scope, name);
    self->at(0) = 0xf2a0d8;
    self->at(4) = 0xf2a0c4;
    self->at(0xd4) = of;
    part(0xd8) = new_title(0xf2a410);
    part(0xdc) = new_title_named(0xf2a400, 0x14);
    part(0xe0) = new_title_named(0xf2a3f0, 0x14);
    for (uint32_t k = 0; k < 2; k++) {                   // (the columns' number, then the rows')
        Window *const w = (Window *)memory(0x158);
        if (w) {
            with_full_name(number_scope, nullptr, nullptr, [w](const EditorScope *in, const Text *full) {
                call<void, const EditorScope *, const Text *, uint32_t>(0x6a18b0, w, in, full, 0x10);
            });
            w->at(0) = 0xf2a210;
            w->at(4) = 0xf2a1f8;
            *((uint8_t *)w + 0x154) = (uint8_t)k;
            registered_now(number_scope);
        }
        part(0xe4 + 4 * k) = w;
    }
    for (uint32_t k = 0; k < 8; k++) part(0xec + 4 * k) = new_button(0x4089a00 + k, 1);
    part(0x10c) = new_title(0xf2a3d0);
    part(0x110) = new_named_in(self, own, 0x10c, 0xf2a3c8, 0x6a8d00, 0x5010u);
    self->at(0x114) = 1;
    part(0x118) = new_picture(0xf2a3b4, 0);
    if (!scope) registered_now(own);

    set_colour(part(0x118), 0xffffffff);
    add_to(part(0x118), self);
    const uint32_t kMore = 0x1304c1c, kFewer = 0x12fa488;
    const struct { uint32_t at, picture, digits, says; } controls[10] = {
        {0xec, kMore, 0, 0xf2a3a4}, {0xf0, kFewer, 0, 0xf2a394}, {0xe4, 0, 0x10, 0xf2a388}, {0xf4, kMore, 0, 0xf2a378}, {0xf8, kFewer, 0, 0xf2a368},
        {0xfc, kMore, 0, 0xf2a358}, {0x100, kFewer, 0, 0xf2a348}, {0xe8, 0, 2, 0xf2a33c}, {0x104, kMore, 0, 0xf2a32c}, {0x108, kFewer, 0, 0xf2a31c}};
    for (const auto &c : controls) {
        if (c.picture) set_picture(part(c.at), c.picture, 1);
        else call<void, uint32_t, uint32_t>(0x6a9e50, part(c.at), 0x36, c.digits);
        set_tooltip(part(c.at), c.says);
        add_to(part(c.at), self);
    }
    grow_to(self, 440.0f, 220.0f);
    return self;
}
static const uint8_t land_resize_original[] = {0x6a, 0xff, 0x68, 0xf6, 0xb7, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("LandscapeResize::Build", 0x45d090, land_resize_original, &land_resize_build, &g_land_resize);

// ---- MessageConsole::AddButtons(this) (0x61C400): the messages' own window in the console, with a button to look back through them
// and one to look on. thiscall, no arguments.
static volatile long g_console_buttons;
static void __fastcall console_buttons(Window *self) {
    g_console_buttons++;
    Rows::put((Window *)(uintptr_t)self->at(0x114), self, {42.0f, 0, 460.0f, 840.0f});
    static const struct { uint32_t at, name, picture, icon, pressed, says; float left; } buttons[2] = {
        {0x140, 0xf43b7c, 0x13024a0, 0x1302498, 0x1302690, 0xf43b50, 350.0f}, {0x13c, 0xf43b3c, 0x1301b1c, 0x1301b14, 0x12fb1a0, 0xf43b14, 330.0f}};
    for (const auto &b : buttons) {
        Window *const w = new_named_in(self, 0x12f57ac, 0x13c, b.name, 0x67be80, 3u, 0x40u);
        self->at(b.at) = (uint32_t)(uintptr_t)w;
        can_press(w);
        set_picture(w, b.picture, 1);
        set_icon(w, b.icon, 1);
        call<void, uint32_t>(0x67b4c0, w, b.pressed);
        put_at(w, self, b.left, 5.0f);
        set_tooltip(w, b.says);
    }
}
static const uint8_t console_buttons_original[] = {0x6a, 0xff, 0x68, 0x90, 0xbf, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MessageConsole::AddButtons", 0x61c400, console_buttons_original, &console_buttons, &g_console_buttons);

// ---- StaffWindow::BuildHire(this, scope, name, kind) (0x7F2A50): the button that hires one of the five kinds of staff -------------
// thiscall, ret 0xC, gives this: its constructor.
static volatile long g_hire_button;
static Window *__fastcall hire_button_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t kind) {
    g_hire_button++;
    with_full_name(0x130ab64, scope, name, [self](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *, uint32_t, uint32_t>(0x67be80, self, in, full, 0x20, 1);
    });
    self->at(0) = 0xf747d0;
    self->at(4) = 0xf747bc;
    self->at(0xd4) = 0xf747a8;
    self->at(0xdc) = 0xf747a4;
    self->at(0x13c) = kind;
    static const uint32_t staff[5][2] = {   // (its picture, what it says: maintenance, mechanic, security, entertainer, animal keeper)
        {0x1303ccc, 0xf7478c}, {0x13049b4, 0xf74778}, {0x12f9ebc, 0xf74764}, {0x12f989c, 0xf7474c}, {0x1304e84, 0xf74734}};
    if (kind < 5) {
        const uint32_t p = game(staff[kind][0]);
        call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, self, p, p, p, p, p, p, 1);
        set_tooltip(self, staff[kind][1]);
    }
    return self;
}
static const uint8_t hire_button_original[] = {0x6a, 0xff, 0x68, 0x07, 0xa6, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StaffWindow::BuildHire", 0x7f2a50, hire_button_original, &hire_button_build, &g_hire_button);

// ---- Toolbar::Button7F1280(this, on, x, y) (0x7F1280): a row of six buttons for the bits of +0x178, seven with Wild! -------------
// thiscall, ret 0xC. Each 24 across, beside the one before; the row's middle at y.
static volatile long g_toggle_row;
static void __fastcall toggle_row(Window *self, void *, Window *on, float x, float y) {
    g_toggle_row++;
    static const Toggle row[7] = {
        {{0x12fe338, 0x12fcefc, 0x1302fe4, 0x13039a0, 0x12fd474}, 0x130454c}, {{0x13048b8, 0x12fc9a0, 0x13035e8, 0x12f9394, 0x12ffb48}, 0x1304990},
        {{0x12febc0, 0x12f9634, 0x13046a4, 0x13059c8, 0x12fe204}, 0x12fb1d8}, {{0x12fc070, 0x12fba34, 0x130507c, 0x1304b04, 0x1300b40}, 0x12f8df8},
        {{0x12fdddc, 0x13015dc, 0x12f9244, 0x130076c, 0x13018b4}, 0x12fa758}, {{0x12fbdb4, 0x12fedd4, 0x1300c3c, 0x130053c, 0x1304618}, 0x13006f4},
        {{0x13023dc, 0x12fe664, 0x12f9d34, 0x13017f0, 0x12f8b44}, 0x12fc6c0}};
    const Window *first = nullptr, *before = nullptr;
    for (uint32_t k = 0; k < 7; k++) {
        if (k == 6 && !(expansions() >> 1 & 1)) break;
        Window *const w = new_toggle(&self->at(0x178), 1u << k, row[k]);
        grow_to(w, 24.0f, 24.0f);
        says(w, row[k].says);
        if (!first) {
            put_at(w, on, x, y - Layout::height(w) * 0.5f);
            first = w;
        } else {
            const Exact tall = Layout::height(w);
            put_box(w, on, before->right, first->top, Layout::width(w), k == 6 ? tall : kept(tall));
        }
        before = w;
    }
}
static const uint8_t toggle_row_original[] = {0x6a, 0xff, 0x68, 0xfd, 0xa3, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Toolbar::Button7F1280", 0x7f1280, toggle_row_original, &toggle_row, &g_toggle_row);

// ---- Toolbar::Build7A86F0(this, on) (0x7A86F0): the same for the bits of +0x408, one more with Soaked! and one with Wild! --------
// thiscall, ret 8. Each 19 along from the one before.
static volatile long g_toggle_bar;
static void __fastcall toggle_bar(Window *self, void *, Window *on, uint32_t) {
    g_toggle_bar++;
    static const Toggle bar[8] = {
        {{0x12fcc5c, 0x12fb544, 0x12ff934, 0x12f9864, 0x1303674}, 0x12fdf08}, {{0x1305610, 0x1300c58, 0x12f8ff8, 0x12fb138, 0x1301dbc}, 0x12fafe0},
        {{0x12fa62c, 0x12fd110, 0x12ff624, 0x130347c, 0x12faac4}, 0x12fd5a0}, {{0x1300e18, 0x12f9688, 0x130570c, 0x12fa8e8, 0x12f8ccc}, 0x13033b0},
        {{0x12f9ed8, 0x12fd164, 0x12fe530, 0x12f86ac, 0x13055a0}, 0x1302b0c}, {{0x12fded8, 0x12ff3a0, 0x12f951c, 0x12fddf8, 0x12fbfe4}, 0x12fab80},
        {{0x12fc620, 0x1305418, 0x130213c, 0x12f8d04, 0x12fc054}, 0x13059dc}, {{0x12fdc38, 0x13033f0, 0x12f9b04, 0x12fcc78, 0x13047d8}, 0x1302738}};
    float x = 39.0f;
    for (uint32_t k = 0; k < 8; k++) {
        if (k >= 6 && !(expansions() >> (k - 6) & 1)) continue;
        Window *const w = new_toggle(&self->at(0x408), 1u << k, bar[k]);
        says(w, bar[k].says);
        put_at(w, on, x, 18.0f);
        x += 19.0f;
    }
}
static const uint8_t toggle_bar_original[] = {0x6a, 0xff, 0x68, 0x68, 0x64, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Toolbar::Build7A86F0", 0x7a86f0, toggle_bar_original, &toggle_bar, &g_toggle_bar);

// ---- TrackImporter::Layout(this) (0x673B90): the window things are picked in from a scrolled list, laid out by its size -----------
// thiscall, no arguments. Buttons along the top and the bottom, the list between them, the entries shown one under the other.
static volatile long g_selection_layout;
static void __fastcall selection_layout(Window *self) {
    g_selection_layout++;
    const Layout in = {self};
    const uint8_t *const flags = (const uint8_t *)self;
    set_tooltip(in.part(0x108), flags[0x150] ? 0xf4fb70 : 0xf4fb50);

    const Exact below = self->at(0x128) ? 36.0f : -5.0f;                 // (a row of buttons under the list, or none)
    in.box(0x10c, 5.0f, below + 13.0f, in.width() - 5.0f - 8.0f, in.height() - 5.0f - 36.0f - 5.0f - 5.0f - below - 8.0f);
    const auto upper = [&in] { return in.height() - 5.0f - 36.0f; };
    const auto along = [self](uint32_t list, uint32_t count, auto top) {        // where the row of them ends
        float x = 5.0f;
        for (int32_t k = 0; k < (int32_t)self->at(count); k++) {
            Window *const w = field<Window *>(self, list)[k];
            if (!w) continue;
            Layout::box(w, x, top(), Layout::width(w), Layout::height(w));
            x = kept(Layout::width(w) + x);
        }
        return x;
    };
    const float end = along(0x11c, 0x120, upper);
    Window *const close = in.part(0x134), *const all = in.part(0x108);
    in.move(0x134, in.width() - Layout::width(close) - 8.0f, in.height() - 5.0f - Layout::height(close));
    if (flags[0x141]) in.move(0x108, in.width() - Layout::width(all) - 8.0f, upper());
    else {                                               // (beside the last button, or left of the close button)
        const float most = kept((Exact)close->left - Layout::width(all) - 8.0f);
        in.move(0x108, end < most ? most : end, upper());
    }
    along(0x124, 0x128, [] { return (Exact)8.0f; });
    if (in.part(0x144)) in.box(0x144, in.width() - 120.0f, in.height() - 42.0f, 30.0f, 30.0f);

    // ---- the entries, down from the top of the list
    struct Entry {
        Entry *next;
        uint32_t pad4;
        Window *shown;
    };
    const Window *const list = in.part(0x10c);
    const float wide = kept(Layout::width(list) - 18.0f);
    float y = 0;
    uint32_t stripe = 1;
    bool any = false;
    for (const Entry *e = field<Entry>(self, 0xf0); e && e->next; e = e->next) {
        if (!is_shown(e->shown)) continue;
        float room[4];
        const float tall = Rows::size(e->shown, room)[1];
        y = kept((Exact)y - tall);
        stripe = own<uint8_t>(e->shown, 0x100, stripe);
        Layout::box(e->shown, 0, y, wide, tall);
        any = true;
    }
    const float last = Layout::height(list) + y > 0 ? kept(-Layout::height(list)) : y;   // (the rest of the list is left empty)
    set_colour(in.part(0x110), game(stripe ? 0x10eed48 : 0x10eed40));
    in.box(0x110, 0, last, wide, (Exact)y - last);
    if (any) in.hide(0x114);
    else {
        const Rect nothing_here = {0, last, wide, 0};
        call<void, const Rect *>(0x6afd40, in.part(0x114), &nothing_here);
    }
    scrolls_over(in.part(0x10c), 0, kept((Exact)last - 1.0f), 50.0f, 0);
}
static const uint8_t selection_layout_original[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x50, 0x85, 0xe3, 0x00};
REWRITE("TrackImporter::Layout", 0x673b90, selection_layout_original, &selection_layout, &g_selection_layout);

// ---- ParticleDesigner::Build(this, scope, name) (0x9BEB30): the fireworks' own designer ------------------------------------------
// thiscall, ret 8, gives this: its constructor. The emitters' list, what each is made of and the view of it at the right.
static volatile long g_particle_designer;
static Window *__fastcall particle_designer_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_particle_designer++;
    const uint32_t scope_at = 0x134146c;
    const auto part = [self](uint32_t at) -> Window *& { return *(Window **)&self->at(at); };
    const auto add = [self, &part](uint32_t at) { add_to(part(at), self); };
    name_window(self, scope_at, scope, name);
    hears(self, 0xd4);
    self->at(0) = 0xf83fe8;
    self->at(4) = 0xf83fd4;
    self->at(0xd4) = 0xf83fcc;
    self->at(0xdc) = 0xf83fc4;
    part(0xe0) = made(0x15c, 0x9bbab0);
    part(0xec) = made(0x12c, 0x9c1af0);
    static const uint32_t actions[6] = {0x4a13085, 0x4a13084, 0x4a13080, 0x4a13081, 0x4a13082, 0x4a13083};
    for (uint32_t k = 0; k < 6; k++) part(0xf0 + 4 * k) = new_button(actions[k], 0x80);
    part(0x108) = made(0x16c, 0x6a43e0, 0u);
    part(0x10c) = made(0x198, 0x9ae410, 0x100u);
    part(0x110) = made(0xd4, 0x69a280, 0x12fe624u, 0u);
    part(0x114) = made(0x130, 0x6ab4e0, 0x12fee90u, 0x210u);
    part(0x118) = made(0x158, 0x9965e0, 0x4a13087u, 0x80u);
    part(0x11c) = new_text();
    part(0x120) = new_named_in(self, scope_at, 0x220, 0xf2a894, 0x6846f0, 7u, 0u);
    part(0x124) = new_named_in(self, scope_at, 0x10c, 0xf3edb4, 0x6a8d00, 0x5010u);
    {   // a reference to an object, joined to that object's list of them
        struct Link {
            Link *next, *before;
        };
        uint32_t *const ref = &self->at(0x128);
        Link *const at = (Link *)(ref + 2);
        ref[0] = 0xf26ae0;
        ref[4] = (uint32_t)(uintptr_t)ref;
        uint8_t *const object = ((uint8_t * (*)())0x805750)();
        ref[1] = (uint32_t)(uintptr_t)object;
        Link *const list = *(Link **)(object + 0x20);
        at->next = list->next;
        list->next->before = at;
        at->before = list;
        list->next = at;
    }
    for (uint32_t at = 0x13c; at <= 0x144; at += 4) self->at(at) = 0;
    *((uint8_t *)self + 0x148) = 0;
    listen_once(scope, scope_at, 0x1400128, 0xd4);

    *(Window **)(*(uint8_t **)((uint8_t *)part(0xe0) + 0x154) + 0xf8) = self;
    const auto fit = [](Window *w) {
        float room[4];
        const float *const s = Rows::size(w, room);
        Layout::box(w, w->left, w->top, s[0], s[1]);
    };
    add(0x110);
    add(0x114);
    fit(part(0x114));
    add(0x118);
    set_icon_named(part(0x118), 0xf83fa4, 0);
    can_press(part(0x118));
    grow_to(part(0x118), 18.0f, 18.0f);
    const auto waits = [&part](uint32_t at) {            // (on the screen, not shown yet)
        add_to(part(at), screen(), 4);
        Layout::hide(part(at));
    };
    waits(0xe0);
    const Text folder(wide_text(name_at(0xf44724)));
    const auto file_dialog = [self, &folder](uint32_t icon, uint32_t saves) -> Window * {
        void *const p = memory(0x300);
        if (!p) return nullptr;
        const NamedPicture picture(icon);
        return call<Window *, uint32_t, uint32_t, const Text *, void *, uint32_t, const uint32_t *>(0x9bd9f0, p, 0, 0, &folder, &self->at(0xdc), saves,
                                                                                                     picture.found);
    };
    part(0xe4) = file_dialog(0xf3bd9c, 0);
    waits(0xe4);
    call<void, TextBlock *>(0x57ac20, part(0xe4), wide_text(name_at(0xf3bd8c)));   // (which lets it go)
    part(0xe8) = file_dialog(0xf342d4, 1);
    waits(0xe8);
    add(0xec);
    static const struct { uint32_t at, kept, named, says; } buttons[5] = {
        {0xf0, 0x12facd0, 0, 0xf83f7c}, {0xf4, 0x1302348, 0, 0xf83f54}, {0xf8, 0x1305988, 0, 0xf83f30}, {0xfc, 0, 0xf3bd9c, 0xf83edc}, {0x100, 0, 0xf342d4, 0xf83ebc}};
    for (const auto &b : buttons) {
        if (b.kept) set_icon(part(b.at), b.kept, 0);
        else set_icon_named(part(b.at), b.named, 0);
        can_press(part(b.at));
        set_tooltip(part(b.at), b.says);
        add(b.at);
    }
    set_icon_named(part(0x104), 0xf40780, 0);
    can_press(part(0x104));
    add(0x108);
    scrolls_over(part(0x108), 0, 0, 1000.0f, 1000.0f);
    scroll_back(part(0x108));
    set_c_text(part(0x11c), 0xf83f1c);
    add(0x11c);
    fit(part(0x11c));
    put_box(part(0x10c), self, Layout::width(self) - 256.0f, 0, 256.0f, 256.0f);
    add(0x120);
    const auto may_be_typed = [&part](uint32_t marks) {
        TextBlock *&held = *(TextBlock **)&part(0x120)->at(0x130);
        let_go(held);
        held = wide_text(name_at(marks));
    };
    may_be_typed(0xf5180c);
    if (game(0x1103b9c)) may_be_typed(0xf83f04);
    add(0x124);
    grow_to(part(0x124), 80.0f, 16.0f);
    call<void, int32_t, int32_t, int32_t>(0x6a8350, part(0x124), 0, 10000, 1);
    call<void, uint32_t, uint32_t>(0x6a7910, part(0x124), 0x1f000, 0x1000);
    call<void>(0x9be000, self);
    return self;
}
static const uint8_t particle_designer_original[] = {0x6a, 0xff, 0x68, 0xc6, 0x35, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ParticleDesigner::Build", 0x9beb30, particle_designer_original, &particle_designer_build, &g_particle_designer);

// ---- ScenarioMenu::Build(this) (0x62D2A0): the scenario editor's own menu at the corner of the screen -----------------------------
// thiscall, no arguments. Nine entries one under the other, as wide as the widest, room for ten, and a way out at the bottom.
static volatile long g_scenario_menu;
static void __fastcall scenario_menu_build(Window *self) {
    g_scenario_menu++;
    enum { kEntries = 9 };
    Window **const entry = (Window **)&self->at(0x114);
    static const uint32_t names[kEntries][2] = {         // (what each is called, what it says)
        {0xf469c8, 0xf46904}, {0xf469b0, 0xf468ec}, {0xf46998, 0xf468d4}, {0xf46984, 0xf468c0}, {0xf46970, 0xf468ac},
        {0xf46958, 0xf46890}, {0xf46940, 0xf46878}, {0xf4692c, 0xf46864}, {0xf4691c, 0xf46850}};
    for (int k = 0; k < kEntries; k++) set_label(entry[k], names[k][0]);
    for (int k = 0; k < kEntries; k++) set_tooltip(entry[k], names[k][1]);
    float room[4];
    const float tall = Rows::size(entry[kEntries - 1], room)[1];
    float widest = 150.0f;
    for (int k = 0; k < kEntries; k++) {
        const float w = Rows::size(entry[k], room)[0];
        if (!(w < widest)) widest = w;
    }
    const float wide = kept((Exact)widest + 10.0f), whole = kept((Exact)tall * 10.0f);
    float y = whole;
    for (int k = 0; k < kEntries; k++) {
        if (!is_shown(entry[k])) continue;
        y = kept((Exact)y - tall);
        Layout::box(entry[k], 0, y, wide, tall);
    }
    Window **const marks = (Window **)&self->at(0x138);
    call<void>(0x67ab30, marks[0]);
    for (int k = 0; k < kEntries; k++) marks[k]->at(0x94) |= 0x400000;

    Window *const quit = (Window *)(uintptr_t)self->at(0x15c);
    const float across = kept((Exact)wide + tall), bottom = kept((Exact)tall * 0.0f);
    set_label(quit, 0xf46844);
    set_tooltip(quit, 0xf46844);
    const float needs = Rows::size(quit, room)[0];
    put_box(quit, self, 0, bottom, across < needs ? Rows::size(quit, room)[0] : across, tall);
    Window *const all = screen();
    const float left = kept(Layout::width(all) - across);
    Layout::box(self, left, Layout::height(all) - whole - 32.0f, across, whole);
}
static const uint8_t scenario_menu_original[] = {0x6a, 0xff, 0x68, 0x9e, 0xee, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ScenarioMenu::Build", 0x62d2a0, scenario_menu_original, &scenario_menu_build, &g_scenario_menu);

// ---- PoolDirt::Build(this, scope, name, a, pool) (0xA80C80): the developers' window about a pool's dirt ---------------------------
// thiscall, ret 0x10, gives this: its constructor. A line for each of the twelve and six sliders for the numbers behind them.
static volatile long g_pool_dirt;
static Window *__fastcall pool_dirt_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint32_t pool) {
    g_pool_dirt++;
    const uint32_t scope_at = 0x13cdea4, lines = 12;
    const auto part = [self](uint32_t at) -> Window *& { return *(Window **)&self->at(at); };
    with_full_name(scope_at, scope, name, [self, a](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *, uint32_t>(0x63b780, self, in, full, a);
    });
    self->at(0) = 0xf90348;
    self->at(4) = 0xf90330;
    self->at(0xd8) = pool;
    if (!scope) registered_now(scope_at);
    Window *const page = made(0x16c, 0x6a43e0, 0u);
    part(0x11c) = page;
    Rows::put(page, self, {0, 0, 300.0f, 100.0f});
    Window **const line = ((Window * *(__cdecl *)(uint32_t))0xbcdfd0)(4 * lines);
    self->at(0xdc) = (uint32_t)(uintptr_t)line;
    self->at(0xe0) = lines;
    float y = 0;
    for (uint32_t k = 0; k < lines; k++) {
        void *const p = memory(0x134);
        line[k] = p ? call<Window *, uint32_t, uint32_t>(0xa80ab0, p, pool, k) : nullptr;
        put_box(line[k], page, 0, y, 200.0f, 16.0f);
        y = kept((Exact)y + 18.0f);
    }
    self->at(0xf4) = 0;
    *(float *)&self->at(0xf8) = 1.0f;
    const uint32_t here = (uint32_t)(uintptr_t)self;
    const struct {
        uint32_t slider, title, shows;
        float low, high, step;
        uint32_t digits, places, name, says;
    } rows[6] = {
        {0xe4, 0x104, 0x10f24d0, 0, 100.0f, 0.1f, 3, 1, 0xf90830, 0xf90798},
        {0xe8, 0x108, 0x13cdf18, 100.0f, 100000.0f, 100.0f, 6, 0, 0xf9081c, 0xf90768},
        {0xec, 0x10c, 0x13cdf20, 0.1f, 100.0f, 0.1f, 3, 1, 0xf90808, 0xf90748},
        {0xf0, 0x110, 0x13cdf14, 0, 1.0f, 0.001f, 4, 3, 0xf907f4, 0xf906f0},
        {0xfc, 0x114, here + 0xf4, 0, 1e13f, 0.1f, 10, 1, 0xf907e0, 0xf906b4},
        {0x100, 0x118, here + 0xf8, 0, 1.0f, 0.01f, 1, 4, 0xf907cc, 0xf90668}};
    for (const auto &r : rows) part(r.slider) = made(0x10c, 0x6a8d00, 0x5810u);
    for (const auto &r : rows) call<void, float, float, float>(0x6a82d0, part(r.slider), r.low, r.high, r.step);
    for (const auto &r : rows) call<void, uint32_t, uint32_t>(0x6a7920, part(r.slider), r.digits, r.places);
    for (const auto &r : rows) call<void, uint32_t>(0x6a8300, part(r.slider), r.shows);
    for (const auto &r : rows) part(r.title) = new_text();
    for (const auto &r : rows) add_to(part(r.slider), page);
    for (const auto &r : rows) add_to(part(r.title), page);
    for (const auto &r : rows) set_c_text(part(r.title), r.name);
    for (const auto &r : rows) {
        const Text text(wide_text(name_at(r.says)));
        call<void, const Text *>(0x6ae070, part(r.slider), &text);
    }
    for (const auto &r : rows) {
        const float next = kept((Exact)y + 16.0f);
        Layout::sides(part(r.title), 0, y, 170.0f, next);
        Layout::sides(part(r.slider), 170.0f, y, 270.0f, next);
        y = next;
    }
    scrolls_over(page, 0, 0, 280.0f, y);
    grow_to(self, 300.0f, 100.0f);
    *(uint32_t *)0x10eeab0 = 11;
    return self;
}
static const uint8_t pool_dirt_original[] = {0x6a, 0xff, 0x68, 0x0e, 0x41, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PoolDirt::Build", 0xa80c80, pool_dirt_original, &pool_dirt_build, &g_pool_dirt);

// ---- TerrainEditor::BuildShapes(this, scope, name, of) (0x8E04B0): how the land is shaped: in a round, or along a line -----------
// thiscall, ret 0xC, gives this: its constructor. Three buttons for the kinds of shape over two curves.
static volatile long g_land_shapes;
static Window *__fastcall land_shapes_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t of) {
    g_land_shapes++;
    const uint32_t scope_at = 0x1313c7c;
    uint8_t *const bytes = (uint8_t *)self;
    with_full_name(scope_at, scope, name, [self](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *>(0x65a2d0, self, in, full);
    });
    hears(self, 0xec);
    self->at(0) = 0xf7c5b0;
    self->at(4) = 0xf7c598;
    self->at(0xd4) = 0xf7c584;
    self->at(0xec) = 0xf7c57c;
    self->at(0xf4) = of;
    self->at(0xf8) = 0xf7c56c;
    bytes[0xfc] = 0;
    bytes[0xfd] = 1;
    self->at(0x100) = 0;
    const float curve[8] = {1.0f, 0, 0, 0, 1.0f, 0, 1.0f, 0};   // (both curves the same to begin with)
    memcpy(bytes + 0x104, curve, sizeof curve);
    memcpy(bytes + 0x124, curve, sizeof curve);
    call<void>(0xbdbd90, bytes + 0x144);
    listen_once(scope, scope_at, 0x1400128, 0xec);
    static const struct { uint32_t icon, says; float left; } shapes[3] = {
        {0xf7c854, 0xf7c840, 4.0f}, {0xf7c828, 0xf7c810, 40.0f}, {0xf7c7f8, 0xf7c7e0, 76.0f}};
    for (uint32_t k = 0; k < 3; k++) {
        Window *const w = new_button(0x62d1e0 + k, 0x20);
        self->at(0x17c + 4 * k) = (uint32_t)(uintptr_t)w;
        set_icon_named(w, shapes[k].icon, 0);
        can_press(w);
        set_tooltip(w, shapes[k].says);
        put_box(w, (Window *)(uintptr_t)self->at(0xe4), shapes[k].left, 300.0f, 32.0f, 32.0f);
    }
    for (uint32_t k = 0; k < 2; k++) {                   // (a curve's own controls, at its place)
        const float place[2] = {k ? 192.0f : 4.0f, 4.0f};
        uint8_t *const controls = bytes + 0x188 + 0x44 * k;
        call<void, const float *, void *, void *, void *, void *>(0x8dfe40, self, place, controls, controls + 0x20, controls + 0x40, bytes + 0x104 + 0x20 * k);
    }
    set_colour(self, 0xffc1c1c1);
    call<void, float>(0x659d10, self, 4.0f);
    Layout::box(self, 31.0f, 110.0f, Layout::width(self), Layout::height(self));
    call<void>(0x8df9d0, self);
    return self;
}
static const uint8_t land_shapes_original[] = {0x6a, 0xff, 0x68, 0xc7, 0x82, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TerrainEditor::BuildShapes", 0x8e04b0, land_shapes_original, &land_shapes_build, &g_land_shapes);

// ---- TrackImporter::LayoutSearch(this) (0xA3AE30): the track importer's window, by how far its search has got --------------------
// thiscall, no arguments. Over the usual layout: the button that starts or stops the search, and the line that says what it found.
static volatile long g_import_search;
static void __fastcall import_search_layout(Window *self) {
    g_import_search++;
    const Layout in = {self};
    const Exact x = *(const float *)0x10f2088, y = *(const float *)0x10f208c;
    const bool listed = *((const uint8_t *)self + 0x188) != 0;    // (tracks have been found)
    Window *&line = *(Window **)&self->at(0x180);
    Window *const button = in.part(0x178), *const tracks = in.part(0x184);
    call<void>(0x673b90, self);
    in.hide(0x108);
    const auto keeping_height = [](Window *w, Exact left, Exact top) { Layout::box(w, left, top, Layout::width(w), kept(Layout::height(w))); };
    keeping_height(button, x + 10.0f, y + 40.0f);
    Layout::box(tracks, x, y + 15.0f, Layout::width(tracks), Layout::height(tracks));
    if (listed) {
        Window *const list = in.part(0x10c);
        Layout::sides(list, list->left, list->top, list->right, (Exact)list->bottom - 50.0f);
        scroll_back(list);
        add_to(in.part(0x17c), self);
    } else {
        in.hide(0x17c);
        keeping_height(button, x + 10.0f, y + 50.0f);
        keeping_height(tracks, x + 60.0f, y + 60.0f);
    }

    const bool searching = self->at(0x1a0) != 0;
    set_icon_named(button, searching ? 0xf34260 : 0xf34b30, 1);
    set_picture(button, 0x13038dc, 1);
    set_tooltip(button, searching ? 0xf4f730 : 0xf89f2c);
    const auto put_line = [&](Exact top) {
        const Exact left = x + 60.0f;
        put_box(line, self, left, top, in.width() - left - 40.0f, 64.0f);
    };
    if (line) line->calls->destroy(line, 1);
    if (!searching && listed) {                          // "tracks found", "finished" and how many
        Text whole;
        {
            const NamedText found(0xf8a0bc);
            const Text between(wide_text(name_at(0xf38c84)));
            const NamedText finished(0xf8a0a4);
            Text start;
            const Text *const s = ((const Text *(__fastcall *)(Text *, const uint16_t *, const Text *))0x442120)(&start, finished.chars(), &between);
            call<void, Text *, const uint16_t *>(0x4420e0, (void *)s, &whole, found.chars());
        }
        {
            const Text before(wide_text(name_at(0xf28e58)));
            Text count;
            const Text *const c = ((const Text *(__fastcall *)(Text *, uint32_t))0xcd23d0)(&count, self->at(0x19c));
            ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&whole, &before, c);
        }
        line = new_text(8);
        call<void, const Text *>(0x41bea0, line, &whole);
        put_line(kept(y + 10.0f));
    } else {
        line = new_title_named(searching ? 0xf8a08c : 0xf264ad, 8);
        put_line(y + 10.0f);
    }
    own<void>(tracks, searching ? 0xfc : 0xf8);
    line->at(0x94) |= 0x18;
}
static const uint8_t import_search_original[] = {0x6a, 0xff, 0x68, 0xc5, 0xe2, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TrackImporter::LayoutSearch", 0xa3ae30, import_search_original, &import_search_layout, &g_import_search);

// ---- AutoConfig::Build(this, chosen) (0x6397C0): the first run's question, how good the game should look ---------------------------
// thiscall, ret 4, gives this: its constructor. The five settings to choose from under a text, OK and Cancel.
static volatile long g_auto_config;
static Window *__fastcall auto_config_build(Window *self, void *, uint32_t chosen) {
    g_auto_config++;
    const auto part = [self](uint32_t at) -> Window *& { return *(Window **)&self->at(at); };
    call<void, uint32_t, uint32_t>(0x65a2d0, self, 0, 0);
    hears(self, 0xec);
    call<void>(0x4535c0, (uint8_t *)self + 0xf4);
    self->at(0) = 0xf48ba8;
    self->at(4) = 0xf48b90;
    self->at(0xd4) = 0xf48b7c;
    self->at(0xec) = 0xf48b74;
    self->at(0xf4) = 0xf48b6c;
    part(0x104) = made(0xd4, 0x6af7e0);
    self->at(0x108) = 0;
    part(0x10c) = new_title_named(0xf48cc8, 8);
    part(0x110) = new_list();
    part(0x114) = new_button(0x6a5c5, 1);
    part(0x118) = new_button(0x6a5c6, 1);
    part(0x104)->at(0x94) &= ~0x18u;

    enum { kSettings = 5, kSettingSize = 0x8c };
    Entries settings(part(0x110));
    settings.count(kSettings);
    settings.select(chosen);
    for (int32_t k = 0; k < kSettings; k++) settings.set(k, game(0xf488b0 + kSettingSize * k));
    static const uint32_t buttons[2][3] = {{0x114, 0x1304f94, 0xf48cb8}, {0x118, 0x12fcbe4, 0xf48ca4}};
    for (const auto &b : buttons) {
        Window *const w = part(b[0]);
        set_icon(w, b[1], 0);
        can_press(w);
        set_picture(w, 0x12f87c4, 1);
        set_tooltip(w, b[2]);
    }

    const float wide = 310.0f;
    const float text_tall = kept(own<Exact, float>(part(0x10c), 0x24, wide));
    float list[4];
    Rows::list_size(part(0x110), list);
    Window *const page = part(0xe4);
    const float left = kept((320.0f - (Exact)(list[0] < wide ? wide : list[0])) * 0.5f), top = kept(112.0f - (Exact)text_tall - 8.0f);
    put_box(part(0x10c), page, (Exact)left + 10.0f, top, wide, text_tall);
    put_box(part(0x110), page, (Exact)left + 5.0f, (Exact)top - ((Exact)list[1] + 8.0f), list[0], list[1]);
    const float across = kept(Layout::width(part(0x114)));
    const float x = kept(256.0f - ((Exact)across + across)), bottom = kept(Layout::height(part(0x114)) + 8.0f);
    const Exact next = (Exact)across * 1.2f + x;
    Rows::put(part(0x114), page, {x, 8.0f, (float)((Exact)across + x), bottom});
    Rows::put(part(0x118), page, {(float)next, 8.0f, (float)(across + next), bottom});
    call<void, float>(0x659d10, self, 4.0f);
    return self;
}
static const uint8_t auto_config_original[] = {0x6a, 0xff, 0x68, 0x0f, 0x0d, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AutoConfig::Build", 0x6397c0, auto_config_original, &auto_config_build, &g_auto_config);

// ---- MapPage::Build(this, scope, name, kind, land) (0x6B7480): one page of the map window ----------------------------------------
// thiscall, ret 0x10, gives this: its constructor. The map itself, and on the attractions' page (1) what its colours mean.
static volatile long g_map_page;
static Window *__fastcall map_page_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t kind, uint32_t land) {
    g_map_page++;
    enum { kColours = 8, kFirstAid = 5 };
    name_window(self, 0x1305d94, scope, name);
    self->at(0) = 0xf61568;
    self->at(4) = 0xf61550;
    self->at(0xd4) = kind;
    struct Colour {
        Window *text, *swatch;
    };
    Colour *const colours = (Colour *)&self->at(0xd8);
    static const uint32_t names[kColours][2] = {{0xf61540, 0xf61530}, {0xf6151c, 0xf61508}, {0xf614f4, 0xf614dc}, {0xf614c4, 0xf614ac},
                                                {0xf61498, 0xf61484}, {0xf61470, 0xf6145c}, {0xf61450, 0xf61440}, {0xf61430, 0xf6141c}};
    for (int k = 0; k < kColours; k++) {
        colours[k].text = new_title(names[k][0]);
        colours[k].swatch = new_picture(names[k][1], 1);
    }
    const auto address = [self](uint32_t at) { return (uint32_t)(uintptr_t)&self->at(at); };
    self->at(0x118) = address(0x124);                    // (an empty list)
    self->at(0x11c) = self->at(0x120) = self->at(0x124) = 0;
    self->at(0x128) = address(0x118);
    self->at(0x12c) = 0;
    void *const p = memory(0x60fc);
    Window *const map = p ? call<Window *, uint32_t, uint32_t, Window *, uint32_t>(0x6b6ad0, p, 0, 0, self, land) : nullptr;
    self->at(0x130) = (uint32_t)(uintptr_t)map;
    if (!scope) registered_now(0x1305d94);
    grow_to(self, 351.0f, 393.0f);

    if (kind == 1) {
        const auto row = [self](const Colour &c, float x, float y, float wide) {
            float room[4];
            const Exact tall = Rows::size(c.text, room)[1];
            put_at(c.swatch, self, x, (tall - Layout::height(c.swatch)) * 0.5f + y);
            put_box(c.text, self, (Exact)c.swatch->right + 2.0f, y, wide, tall);
        };
        for (int k = 0; k < 4; k++) row(colours[k], 17.0f, 60.0f - 15.0f * k, 128.0f);
        float y = 60.0f;
        for (int k = 4; k < kColours; k++) {
            if (k == kFirstAid && !colours[k].text) continue;
            if (k > 4) y -= 15.0f;
            row(colours[k], 160.0f, y, 180.0f);
        }
    }
    Rows::put(map, self, {63.0f, 105.0f, 351.0f, 393.0f});
    return self;
}
static const uint8_t map_page_original[] = {0x6a, 0xff, 0x68, 0x43, 0xf2, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MapPage::Build", 0x6b7480, map_page_original, &map_page_build, &g_map_page);

// ---- DatePicker::Build(this, scope, name, of) (0x67FAF0): the little calendar a date is picked in ---------------------------------
// thiscall, ret 0xC, gives this: its constructor. Opens on the month and day that its date has, counted in game time from the
// park's own beginning.
static volatile long g_date_picker;
static Window *__fastcall date_picker_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t of) {
    g_date_picker++;
    enum { kDays = 31, kMonthLength = 360, kMonths = 8, kYearLength = kMonthLength * kMonths };   // (8 months, as long each whatever their days)
    const auto part = [self](uint32_t at) -> Window *& { return *(Window **)&self->at(at); };
    with_full_name(0x12f83e4, scope, name, [self](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *, uint32_t>(0x67dac0, self, in, full, 0);
    });
    self->at(0) = 0xf50eb0;
    self->at(4) = 0xf50e9c;
    part(0xdc) = new_picture(0xf2a3b4, 0);
    part(0xe0) = new_button(0xe, 1);
    part(0xe4) = new_button(0xd, 1);
    part(0xe8) = new_text(0x212);
    self->at(0x168) = of;
    Rows::put(part(0xdc), self, {0, 0, 151.0f, 76.0f});
    static const uint32_t turns[2][3] = {{0xe0, 0x12fb034, 0x12fb03c}, {0xe4, 0x12fcbc8, 0x12fcbd0}};
    for (const auto &t : turns) {
        Window *const w = part(t[0]);
        set_icon(w, t[1], 0);
        set_picture(w, t[2], 0);
        add_to(w, self);
        grow_to(w, 17.0f, 17.0f);
    }
    part(0xe8)->at(0xe0) = game(0x10eed6c);
    add_to(part(0xe8), self);
    for (int32_t day = 1; day <= kDays; day++) {
        Window *const w = new_button(0x14, 0x80);
        part(0xe8 + 4 * day) = w;
        char number[32];
        ((int(__cdecl *)(char *, const char *, int32_t))0xddcdb5)(number, name_at(0xf28e5c), day);
        call<void, const char *>(0x67bb20, w, number);
        add_to(w, self);
        grow_to(w, 21.0f, 12.0f);
    }

    const float *const date = field<float>(field<uint8_t>(self, 0x168), 0x130);
    const float then = date ? *date : 0;
    uint32_t clock = game(0x1106c54);
    if (!clock) clock = ((uint32_t(__cdecl *)())0x444090)();
    const Exact since = (Exact)then - *(const float *)(uintptr_t)(clock + 0x54);
    const int32_t years = whole_below(kept(since * (1.0f / kYearLength)));
    const Exact in_year = (Exact)kept(since) - years * kYearLength;
    const int32_t month = whole_below(kept(in_year * (1.0f / kMonthLength)));
    self->at(0x16c) = (uint32_t)month;
    const int32_t *const days = (const int32_t *)0x10ec748;
    self->at(0x170) = (uint32_t)whole_below(kept(((Exact)kept(in_year) - month * kMonthLength) / days[month]));
    return self;
}
static const uint8_t date_picker_original[] = {0x6a, 0xff, 0x68, 0x44, 0x9b, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("DatePicker::Build", 0x67faf0, date_picker_original, &date_picker_build, &g_date_picker);

// ---- MapWindow::Build(this, scope, name) (0x6B4C00): the map, with a page each for the people, the attractions and the scenery ----
// thiscall, ret 8, gives this: its constructor. The map's own picture (0x40000 bytes) is inside it.
static volatile long g_map_window;
static Window *__fastcall map_window_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_map_window++;
    const uint32_t scope_at = 0x1305d88, inner_scope = 0x1305d78;
    enum { kPages = 3 };
    with_full_name(scope_at, scope, name, [self](const EditorScope *in, const Text *full) {
        const NamedPicture icon(0xf400ec);
        call<void, const EditorScope *, const Text *, const uint32_t *>(0x644170, self, in, full, icon.found);
    });
    hears(self, 0x154);
    self->at(0) = 0xf60e80;
    self->at(4) = 0xf60e68;
    self->at(0xd4) = 0xf60e64;
    self->at(0xe8) = 0xf60e50;
    self->at(0xf0) = 0xf60e24;
    self->at(0x154) = 0xf60e1c;
    Window *const inside = (Window *)memory(0xd8);
    if (inside) {
        name_window(inside, inner_scope, nullptr, nullptr);
        inside->at(0) = 0xf61138;
        inside->at(4) = 0xf61120;
        inside->at(0xd4) = (uint32_t)(uintptr_t)self;
    }
    self->at(0x15c) = (uint32_t)(uintptr_t)inside;
    Window **const page = (Window **)&self->at(0x160), **const tab = (Window **)&self->at(0x16c);
    uint8_t *const picture = (uint8_t *)self + 0x17c;
    for (uint32_t k = 0; k < kPages; k++) page[k] = made(0x134, 0x6b7480, k, (void *)picture);
    const auto holder = [&page](uint32_t k) { return page[k] ? (void *)&page[k]->at(4) : nullptr; };   // (the part of a page that has its tab)
    for (uint32_t k = 0; k < kPages; k++) tab[k] = made(0x168, 0x6b4040, holder(k), 0x1365u, self);
    Window *const title = new_text();
    self->at(0x178) = (uint32_t)(uintptr_t)title;
    call<void>(0x6b5800, picture);
    self->at(0x40180) = 0;
    self->at(0x40184) = 0;
    *((uint8_t *)self + 0x40188) = 1;
    listen_once(scope, scope_at, 0x1400128, 0x154);

    add_to(title, self, 4);
    title->at(0xe0) = game(0x10ef28c);
    for (uint32_t k = 0; k < kPages; k++) Rows::put(page[k], inside, {0, 0, (float)Layout::width(page[k]), (float)Layout::height(page[k])});
    for (uint32_t k = 0; k < kPages; k++) own<void>(holder(k), k ? 8 : 4, tab[k]);   // (the first one open)
    static const struct { uint32_t icon, says; float top; } tabs[kPages] = {{0xf61298, 0xf61280, 0}, {0xf61270, 0xf61258, 40.0f}, {0xf6124c, 0xf61230, 80.0f}};
    float room[4];
    for (uint32_t k = 0; k < kPages; k++) {
        can_press(tab[k]);
        {
            const NamedPicture icon(tabs[k].icon);
            call<void, uint32_t, uint32_t>(0x67b800, tab[k], icon.found[2], 1);
        }
        set_icon_named(tab[k], tabs[k].icon, 1);
        set_tooltip(tab[k], tabs[k].says);
        const float *const s = Rows::size(tab[k], room);
        put_box(tab[k], inside, 5.0f, tabs[k].top, s[0], s[1]);
    }
    const float *s = Rows::list_size(page[0], room);
    Rows::put(inside, self, {0, 0, s[0], s[1]});
    put_at(self, screen(), 64.0f, 455.0f);
    Layout::hide(self);
    s = Rows::list_size(page[0], room);
    Layout::box(inside, inside->left, inside->top, s[0], s[1]);
    Layout::box(page[0], 0, -105.0f, Layout::width(page[0]), Layout::height(page[0]));
    {
        const NamedText people(0xf610ec);
        const Text text(wide_or_none(people.chars()));
        TextBlock *&held = *(TextBlock **)&title->at(0x114);
        if (text.block != held) {
            let_go(held);
            held = text.shared();
        }
    }
    return self;
}
static const uint8_t map_window_original[] = {0x6a, 0xff, 0x68, 0xbc, 0xed, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MapWindow::Build", 0x6b4c00, map_window_original, &map_window_build, &g_map_window);
