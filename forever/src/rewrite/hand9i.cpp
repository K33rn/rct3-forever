// Hand-written rewrites, batch 9i: more windows made whole. Tests in tools/equiv/tests/hand9i.inc.
#include "window_layout.h"

namespace {
const uint32_t kThings = 0x12f4c04, kTrackThings = 0x12f4ff8;   // (two of the game's tables of texts and pictures, besides the common one)
}   // namespace

// ---- CoasterConditionSetupArea::Build(this, scope, name, condition) (0x6D3B00): what a coaster must do for a scenario's objective ---
// thiscall, ret 0xC, gives this: its constructor, over ConditionSetupArea's (0x6D4C10). The number to reach goes by the kind of condition
// (a table of how it is written and how far it goes); which coasters count and how many of them, unless there is nothing to choose.
static volatile long g_coaster_condition;
static Window *__fastcall coaster_condition_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *condition) {
    g_coaster_condition++;
    const uint32_t own_scope = 0x1305ee4;
    const Parts part = {self};
    make_as(0x6d4c10, self, own_scope, scope, name, (void *)condition);
    self->at(0) = 0xf63620;
    self->at(4) = 0xf63608;
    part(0xf4) = new_slider();
    part(0xf8) = new_list();
    part(0xfc) = new_slider();
    part(0x100) = new_tick_box();
    self->at(0x104) = (uint32_t)(uintptr_t)condition;
    if (!scope) registered_now(own_scope);

    enum { kOneDecimal = 0x5000 };
    struct Kind {
        uint32_t written;
        float low, high, step;
    };
    uint32_t &flags = *(uint32_t *)(condition + 0x70);
    const Kind &kind = ((const Kind *)0x10ef4d0)[flags & 15];
    says(part(0xf4), 0x12fce14);
    goes(part(0xf4), kind.low, kind.high, kind.step);
    sets(part(0xf4), condition + 0x78);
    written_as(part(0xf4), 0x1f000, kind.written);
    if (kind.written == kOneDecimal) digits(part(0xf4), 3, 1);
    part.add(0xf4);
    if (condition[0x54]) return self;

    Entries classes(part(0xf8));                         // coasters, or flumes
    classes.count(2);
    classes.set(0, 0xf63a88);
    classes.set(1, 0xf63a58);
    classes.select((flags & 0x1c0) == 0x40);
    part.add(0xf8);
    set_tooltip(part(0xf8), 0xf63a28);
    fit_list_here(part(0xf8));
    part.add(0xfc);
    goes_whole(part(0xfc), 1, 10, 1);
    sets_whole(part(0xfc), condition + 0x74);
    written_as(part(0xfc), 0x1f000, 0);
    fit_here(part(0xfc));
    set_tooltip(part(0xfc), 0xf63a00);
    part.add(0x100);
    set_flag(part(0x100), &flags, 0x20);
    set_label(part(0x100), 0xf639dc);
    fit_here(part(0x100));
    set_tooltip(part(0x100), 0xf639b4);
    return self;
}
static const uint8_t coaster_condition_original[] = {0x6a, 0xff, 0x68, 0xd9, 0x2d, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("CoasterConditionSetupArea::Build", 0x6d3b00, coaster_condition_original, &coaster_condition_build, &g_coaster_condition);

// ---- ConditionSetupArea::Build(this, scope, name, condition) (0x6D4C10): what every kind of condition has ---------------------------
// thiscall, ret 0xC, gives this: its constructor. A reward in money, whether the condition must be met by a date, and the date.
static volatile long g_condition_area;
static Window *__fastcall condition_area_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *condition) {
    g_condition_area++;
    const uint32_t own_scope = 0x1305f34;
    const Parts part = {self};
    make_as(0x6d4920, self, own_scope, scope, name, (void *)condition);
    self->at(0) = 0xf63c08;
    self->at(4) = 0xf63bf4;
    part(0xdc) = made(0x110, 0x6ea360);
    part(0xe0) = made(0x14c, 0x6ea0f0, (void *)part(0xdc));
    part(0xe4) = new_tick_box();
    part(0xe8) = new_text();
    part(0xec) = made(0x134, 0x67f3b0);
    self->at(0xf0) = (uint32_t)(uintptr_t)condition;
    if (!scope) registered_now(own_scope);

    if (!own<uint8_t>(condition, 0x60)) {
        sides_from_corner(self, 211.0f, 16.0f);
        return self;
    }
    Window *const money = part(0xdc), *const paid = part(0xe0), *const by_date = part(0xe4), *const date = part(0xec);
    says(money, 0x12fd840);
    call<void, void *, uint32_t>(0x6e9ec0, money, condition + 0x60, 1);
    fit_here(money);
    put_at(money, self, 400.0f - Layout::width(money), 0);
    says(paid, 0x13022d8);
    label_with(paid, Text(kept_text(0x12ffa68)));
    fit_here(paid);
    put_at(paid, self, money->left - Layout::width(paid), 0);
    if (*(const int32_t *)(condition + 0x60) > 0) {      // (there is one: its box is ticked)
        *field<uint32_t>(paid, 0x13c) |= paid->at(0x140);
        call<void>(0x6aba30, paid);
    }
    says(by_date, 0x12ff22c);
    set_flag(by_date, condition + 0x6c, 4);
    part.add(0xe4);
    fit_here(by_date);
    change_text(part(0xe8), 0x114, Text(kept_text(0x1303f34)));
    fit_here(part(0xe8));
    says(date, 0x12fb984);
    date->at(0x130) = (uint32_t)(uintptr_t)(condition + 0x68);
    part.add(0xec);
    fit_here(date);
    sides_from_corner(self, 211.0f, money->bottom);
    return self;
}
static const uint8_t condition_area_original[] = {0x6a, 0xff, 0x68, 0xc1, 0x2f, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ConditionSetupArea::Build", 0x6d4c10, condition_area_original, &condition_area_build, &g_condition_area);

// ---- VIPConditionArea::Build(this, scope, name, condition) (0x6F2D40): which VIP comes, and when ------------------------------------
// thiscall, ret 0xC, gives this: its constructor. The list is of the VIPs there are, with which of them each entry is beside it.
static volatile long g_vip_area;
static Window *__fastcall vip_area_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *condition) {
    g_vip_area++;
    const uint32_t own_scope = 0x130610c, list_scope = 0x1306114;
    const Parts part = {self};
    make_as(0x6d4920, self, own_scope, scope, name, (void *)condition);
    self->at(0) = 0xf66ee0;
    self->at(4) = 0xf66ecc;
    part(0xdc) = new_button(0x14, 1);
    Window *const list = (Window *)memory(0x584);
    if (list) {
        make_as(0x69f710, list, list_scope, nullptr, nullptr);
        list->at(0) = 0xf67090;
        list->at(4) = 0xf6707c;
        list->at(0xd4) = 0xf67074;
        list->at(0xe0) = 0xf67048;
        list->at(0x100) = 0xf6703c;
        list->at(0x578) = list->at(0x57c) = 0;
        list->at(0x580) = (uint32_t)(uintptr_t)condition;
        registered_now(list_scope);
    }
    part(0xe0) = list;
    part(0xe4) = made(0x134, 0x67f3b0);
    part(0xe8) = new_slider();
    part(0xec) = new_text();
    self->at(0xf0) = (uint32_t)(uintptr_t)condition;
    if (!scope) registered_now(own_scope);

    Layout::hide(part(0xd4));
    struct Vips {
        int32_t places;                  // (some of them empty)
        uint32_t pad4;
        uint32_t there_are;              // +8
    };
    const auto vips = [] { return (Vips *)(uintptr_t)game(0x130abd8); };
    const auto vip = [&vips](int32_t k) { return call<const uint8_t *, int32_t>(0x7fa730, vips(), k); };
    Entries names(list);
    names.count(vips()->there_are);
    const uint32_t room = vips()->there_are;
    if (room) list->at(0x578) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(room);
    list->at(0x57c) = room;
    uint8_t shown = 0;
    uint32_t chosen = 0;
    for (int32_t k = 0; k < vips()->places; k++) {
        if (!vip(k)) continue;
        if (k == condition[0x6c]) chosen = shown;
        names.set(shown, Text(wide_or_none(*(const uint16_t *const *)(vip(k) + 0x1c))));
        field<uint8_t>(part(0xe0), 0x578)[shown] = (uint8_t)k;
        shown++;
    }
    names.select(chosen);

    set_tooltip(part(0xe0), 0xf671f4);
    part.add(0xe0);
    fit_list_here(part(0xe0));
    set_tooltip(part(0xdc), 0xf671d8);
    set_icon(part(0xdc), 0x1300320, 0);
    set_picture(part(0xdc), 0x1300328, 0);
    part.add(0xdc);
    set_tooltip(part(0xe4), 0xf671b8);
    part.add(0xe4);
    fit_here(part(0xe4));
    part(0xe4)->at(0x130) = (uint32_t)(uintptr_t)(condition + 0x134);
    part.add(0xec);
    change_text_named(part(0xec), 0x114, 0xf67190);
    fit_here(part(0xec));
    part.add(0xe8);
    goes_whole(part(0xe8), 1, 12, 1);
    sets_whole(part(0xe8), condition + 0x140);
    Window *const every = part(0xe8);
    Layout::sides(every, every->left, every->top, (Exact)every->left + 40.0f, Layout::height(part(0xec)) + every->top);
    return self;
}
static const uint8_t vip_area_original[] = {0x6a, 0xff, 0x68, 0xc2, 0x78, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("VIPConditionArea::Build", 0x6f2d40, vip_area_original, &vip_area_build, &g_vip_area);

// ---- ObjectivesSetupDialog::Build(this, scope, name, scenario, objective) (0x6EBED0): an objective of the scenario, and its reward ---
// thiscall, ret 0x10, gives this: its constructor.
static volatile long g_objective_setup;
static Window *__fastcall objective_setup_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t of, uint32_t objective) {
    g_objective_setup++;
    const uint32_t own_scope = 0x13060d8, listener = 0xd4;
    const Parts part = {self};
    const auto tall_list = [self](uint32_t called) { return new_named_in(self, own_scope, 0x578, called, 0x69f710); };
    const auto type_in = [self](uint32_t called, uint32_t lines) { return new_named_in(self, own_scope, 0x220, called, 0x6846f0, lines, 0u); };
    name_window(self, own_scope, scope, name);
    call<void, Window *>(0x6af6c0, (uint8_t *)self + listener, self);
    self->at(0) = 0xf66618;
    self->at(4) = 0xf66604;
    self->at(0xd4) = 0xf665d8;
    self->at(0xf4) = 0xf665cc;
    part(0xf8) = type_in(0xf66b80, 7);
    part(0xfc) = type_in(0xf66b68, 15);
    part(0x100) = tall_list(0xf63078);
    hear_from(self, 0x104, Entries(part(0x100)).window, listener);
    part(0x124) = new_title(0xf66b3c);
    part(0x128) = tall_list(0xf66b2c);
    hear_from(self, 0x12c, Entries(part(0x128)).window, listener);
    self->at(0x14c) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(4 * game(0x1305f4c));
    part(0x150) = new_named_in(self, own_scope, 0x13c, 0xf66b1c, 0x67be80, 0x15u, 1u);
    part(0x154) = new_named_in(self, own_scope, 0x13c, 0xf62f7c, 0x67be80, 0x15u, 0x80u);
    part(0x158) = new_named_in(self, own_scope, 0x1d0, 0xf62f6c, 0x6a07e0, 1u);
    hear_from(self, 0x15c, part(0x158), listener);
    part(0x17c) = new_picture_kept(0x12fe624);
    part(0x180) = new_picture_kept(0x12fe624);
    self->at(0x184) = of;
    self->at(0x188) = objective;
    listen_once(scope, own_scope, 0x1305c0c, 0xf4);

    part.add(0x17c, 7);
    part.add(0x180, 7);
    enum { kRewards = 10 };
    Entries rewards(part(0x128));
    rewards.count(kRewards);
    for (int32_t k = 0; k < kRewards; k++) {
        if (!game(0x13060fc)) {                          // (which puts itself there)
            void *const p = memory(0x48);
            if (p) call<void, uint32_t>(0x6ef4f0, p, 0);
        }
        Text named;
        rewards.set(k, *call<const Text *, Text *, int32_t>(0x6f07f0, (void *)(uintptr_t)game(0x13060fc), &named, k));
    }
    rewards.select(0);
    part.add(0x124);
    part.add(0x128);
    set_tooltip(part(0x128), 0xf66af4);
    set_tooltip(part(0x100), 0xf62e98);
    part.add(0x100);
    grow_to(part(0x100), 155.0f, 15.0f);
    set_tooltip(part(0x158), 0xf62e70);
    part.add(0x158);
    grow_to(part(0x158), 300.0f, 300.0f);
    set_tooltip(part(0x154), 0xf62e44);
    part.add(0x154);
    set_icon(part(0x154), 0x12fa598, 0);
    can_press(part(0x154));
    grow_to(part(0x154), 30.0f, 38.0f);
    for (uint32_t k = 0; k < 2; k++) {                   // (the scenario's name and what it says, kept in the scenario itself)
        part(0xf8 + 4 * k)->at(0x124) = scenario() + 0x1dc + 4 * k;
        part.add(0xf8 + 4 * k);
    }
    call<void>(0x6eb470, self);
    call<void, int32_t>(0x6a0040, part(0x158), -1);
    return self;
}
static const uint8_t objective_setup_original[] = {0x6a, 0xff, 0x68, 0x6b, 0x6c, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ObjectivesSetupDialog::Build", 0x6ebed0, objective_setup_original, &objective_setup_build, &g_objective_setup);

// ---- RobotArmAngles::Build(this, scope, name, editor) (0x5802B0): the angles a RoboCoaster's arm has at a piece of its track --------
// thiscall, ret 0xC, gives this: its constructor. A slider for each joint, and buttons to copy a neighbour's angles or set them to 0.
static volatile long g_arm_angles;
static Window *__fastcall arm_angles_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *editor) {
    g_arm_angles++;
    const uint32_t own_scope = 0x12f53bc, listener = 0xd4;
    const Parts part = {self};
    const auto button = [self](uint32_t called) { return new_named_in(self, own_scope, 0x13c, called, 0x67be80, 0x14u, 0xa0u); };
    name_window(self, own_scope, scope, name);
    call<void, Window *>(0x6af6c0, (uint8_t *)self + listener, self);
    self->at(0) = 0xf3c068;
    self->at(4) = 0xf3c054;
    self->at(0xd4) = 0xf3c028;
    self->at(0xf4) = (uint32_t)(uintptr_t)editor;
    self->at(0xf8) = self->at(0xfc) = 0;
    call<void>(0x581220, (uint8_t *)self + 0x100);
    part(0x10c) = new_named_in(self, own_scope, 0x144, 0xf3c268, 0x6abd90);
    self->at(0x110) = 0;
    part(0x114) = button(0xf3c25c);
    part(0x118) = button(0xf3c250);
    part(0x11c) = button(0xf3c248);
    self->at(0x120) = ~0u;
    listen_once(scope, own_scope, 0x1305d04, listener);

    *(Window **)(editor + 0x7ec) = self;
    struct Joint {
        Window *slider;
        float angle;
        void *hears;
    };
    call<void, uint32_t>(0x57fe10, (uint8_t *)self + 0xf8, 4);
    const auto joint = [self](int32_t k) -> Joint & { return field<Joint>(self, 0xf8)[k]; };
    for (int32_t k = 0; k < (int32_t)self->at(0xfc); k++) {
        Window *const w = new_named_in(self, own_scope, 0x10c, 0xf3c238, 0x6a8d00, 0x5010u);
        joint(k).slider = w;
        joint(k).angle = 0;
        void *const p = memory(0x20);
        joint(k).hears = p ? call<void *, void *, void *>(0x6af710, p, w, (uint8_t *)self + listener) : nullptr;
        const float most = kept(((Exact(__fastcall *)(int32_t))0x581140)(k));
        const float least = kept(((Exact(__fastcall *)(int32_t))0x581180)(k));
        goes(w, least, most, 10.0f);
        written_as(w, 0x1f000, 0);
        sets(w, &joint(k).angle);
        put_box(w, self, 50.0f, k * 16.0f, 50.0f, 16.0f);
    }

    Window *const enable = part(0x10c);
    set_flag(enable, &self->at(0x110), 1);
    {
        const NamedText label(0xf3c220, 0x4040f0, kTrackThings);
        label_with(enable, Text(wide_or_none(label.chars())));
    }
    set_tooltip_in(kTrackThings, enable, 0xf3c204);
    fit_here(enable);
    put_at(enable, self, 50.0f, 80.0f);
    const float left = kept((Exact)enable->right + 5.0f), right = kept((Exact)left + 40.0f);
    static const struct { uint32_t at, icon, says; float top; } buttons[3] = {
        {0x11c, 0xf3c1ec, 0xf3c1d4, -2.0f}, {0x118, 0xf3c1b8, 0xf3c198, 34.0f}, {0x114, 0xf3c17c, 0xf3c15c, 66.0f}};
    for (const auto &b : buttons) {
        Window *const w = part(b.at);
        Rows::put(w, self, {left, b.top, right, b.top + 40.0f});
        {
            const NamedText icon(b.icon, 0x41cb90, kTrackThings);
            set_icon(w, (uint32_t)(uintptr_t)icon.found, 0);
        }
        can_press(w);
        set_tooltip_in(kTrackThings, w, b.says);
    }
    Layout::sides(self, self->left, self->top, (Exact)self->left + part(0x11c)->right + 10.0f, (Exact)self->top + 100.0f);
    return self;
}
static const uint8_t arm_angles_original[] = {0x6a, 0xff, 0x68, 0x04, 0x09, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("RobotArmAngles::Build", 0x5802b0, arm_angles_original, &arm_angles_build, &g_arm_angles);

// ---- ParticleDescWindow::BuildAppearance(this, scope, name) (0x9B8B40): how a particle looks ----------------------------------------
// thiscall, ret 8, gives this: its constructor. Five sliders with their titles, and the pictures it can have.
static volatile long g_particle_looks;
static Window *__fastcall particle_looks_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_particle_looks++;
    const uint32_t own_scope = 0x134143c;
    enum { kSliders = 5 };
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf834c8;
    self->at(4) = 0xf834b4;
    self->at(0xd4) = 0;
    static const struct { uint32_t title; float low, high, step; uint32_t before, after; } sliders[kSliders] = {
        {0x13047ec, 0.05f, 20.0f, 0.05f, 4, 2}, {0x12fb504, 0, 1.0f, 0.01f, 3, 2}, {0x13001b4, 0, 1.0f, 0.01f, 3, 2},
        {0x13041e8, 0, 1000.0f, 5.0f, 4, 0}, {0x12f907c, 0, 1000.0f, 5.0f, 4, 0}};
    for (uint32_t k = 0; k < kSliders; k++) part(0xd8 + 4 * k) = new_slider();
    for (uint32_t k = 0; k < kSliders; k++) part(0xec + 4 * k) = new_title_kept(sliders[k].title);
    part(0x100) = new_list();
    if (!scope) registered_now(own_scope);

    for (uint32_t k = 0; k < kSliders; k++) put_shown(part(0xec + 4 * k), self);
    for (uint32_t k = 0; k < kSliders; k++) {
        Window *const w = part(0xd8 + 4 * k);
        goes(w, sliders[k].low, sliders[k].high, sliders[k].step);
        digits(w, sliders[k].before, sliders[k].after);
        Rows::put(w, self, {0, 0, 60.0f, 15.0f});
    }

    struct Pictures {
        uint32_t pad[0xa8 / 4];
        const Text *const *names;        // +0xA8
        uint32_t padAC[3];
        int32_t count;                   // +0xB8
    };
    const auto pictures = (const Pictures *(__cdecl *)())0x477680;
    Entries list(part(0x100));
    list.count(pictures()->count + 1);
    TextBlock *&none = list.text(0);
    let_go(none);
    none = wide_text(name_at(0xf2e2cc));
    list.changed();
    for (int32_t k = 0; k < pictures()->count; k++) list.set(k + 1, *pictures()->names[k]);
    part.add(0x100);
    return self;
}
static const uint8_t particle_looks_original[] = {0x6a, 0xff, 0x68, 0x38, 0x2a, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ParticleDescWindow::BuildAppearance", 0x9b8b40, particle_looks_original, &particle_looks_build, &g_particle_looks);

// ---- FireworkDisplayRow::Build(this, scope, name, list, display) (0x996790): one of the park's firework displays, in their list -----
// thiscall, ret 0x10, gives this: its constructor. A display someone else may have made (its picture is shown) can only be opened.
static volatile long g_display_row;
static Window *__fastcall display_row_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *list, uint8_t *display) {
    g_display_row++;
    const uint32_t own_scope = 0x1341378;
    const Parts part = {self};
    const auto address = [self](uint32_t at) { return (uint32_t)(uintptr_t)&self->at(at); };
    const auto maker = [display] { return call<uint8_t *>(0x98a670, display); };
    const auto button = [self](uint32_t called, uint32_t size, uint32_t make, uint32_t action) {
        return new_named_in(self, own_scope, size, called, make, action, 0x80u);
    };
    name_window(self, own_scope, scope, name);
    call<void, void *, Window *>(0x7fade0, (uint8_t *)self + 0xd4, display ? display + 4 : nullptr, self);
    self->at(0) = 0xf806d8;
    self->at(4) = 0xf806c4;
    self->at(0xd4) = 0xf806bc;
    self->at(0xec) = 0xf806b0;
    self->at(0xf0) = address(0xfc);                      // (an empty list)
    self->at(0xf4) = self->at(0xf8) = self->at(0xfc) = 0;
    self->at(0x100) = address(0xf0);
    self->at(0x104) = 0;
    self->at(0x108) = (uint32_t)(uintptr_t)display;
    self->at(0x114) = address(0);
    self->at(0x118) = (uint32_t)(uintptr_t)list;
    part(0x11c) = button(0xf343f0, 0x13c, 0x67be80, 0x559d221);
    part(0x120) = button(0xf38254, 0x13c, 0x67be80, 0x559d220);
    part(0x124) = button(0xf342e4, 0x13c, 0x67be80, 0x559d223);
    part(0x128) = new_named_in(self, own_scope, 0x10c, 0xf28e04, 0x6a8d00, 0x5010u);
    part(0x12c) = button(0xf806a8, 0x158, 0x9965e0, 0x559d222);
    part(0x130) = nullptr;
    if (!scope) registered_now(own_scope);

    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x13049e4, 0);
    if (!maker()) {
        Window *const save = part(0x124);
        part.add(0x124);
        set_icon(save, 0x12fc030, 0);
        can_press(save);
        set_smaller(save, 0.5f);
        set_tooltip(save, 0xf80690);
    }
    Window *const open = part(0x120);
    part.add(0x120);
    set_tooltip(open, 0xf80668);
    call<void, const void *>(0x67b4f0, open, call<const void *>(0x98da70, display));
    if (game(0x1103b9c)) {                               // (for the developers: whose it is)
        const bool mine = is_named(*(Text *)(display + 0xec), name_at(0xf31f48));
        open->at(0xfc) = mine ? 0xff00ff00 : 0xffff0000;
    }
    if (!maker()) {
        Window *const time = part(0x128), *const months = part(0x12c), *const remove = part(0x11c);
        written_as(time, 0x1f000, 0xa000);
        goes_whole(time, 9 * 60, 24 * 60 - 1, 1);
        part.add(0x128);
        sets_whole(time, display + 0xf4);
        set_tooltip(time, 0xf80644);
        part.add(0x12c);
        set_icon_named(months, 0xf59bf4, 0);
        can_press(months);
        set_tooltip(months, 0xf8061c);
        part.add(0x11c);
        set_icon(remove, 0x12fb8dc, 0);
        can_press(remove);
        set_tooltip(remove, 0xf805f4);
    } else {
        void *const p = memory(0xd4);
        Window *logo = nullptr;
        if (p) {
            const Narrow called(*(const Text *)(maker() + 0xb0));
            const KeptPicture picture(called);
            logo = call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x69a4d0, p, 0, 0, picture.picture(), 1);
        }
        part(0x130) = logo;
        Rows::put(logo, self, {200.0f, -1.0f, 232.0f, 15.0f}, 4);
    }
    join((Link *)&self->at(0x10c), field<Link>(list, 0xe8));
    add_to(self, field<Window>(list, 0xf0));
    return self;
}
static const uint8_t display_row_original[] = {0x6a, 0xff, 0x68, 0x04, 0xef, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FireworkDisplayRow::Build", 0x996790, display_row_original, &display_row_build, &g_display_row);

// ---- ChallengeWindow::Build6CD960(this, scope, name) (0x6CD960): the challenge offered to the player ---------------------------------
// thiscall, ret 8, gives this: its constructor. If one of the five there can be is waiting for an answer it starts with that one.
static volatile long g_challenge_offer;
static Window *__fastcall challenge_offer_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_challenge_offer++;
    const uint32_t own_scope = 0x1305e48;
    enum { kChallenges = 5, kWaiting = 2 };
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    hears(self, 0xd4);
    self->at(0) = 0xf631f8;
    self->at(4) = 0xf631e0;
    self->at(0xd4) = 0xf631d8;
    self->at(0xdc) = 2;
    for (uint32_t at = 0xe0; at <= 0xec; at += 4) self->at(at) = 0;
    part(0xf0) = new_title_kept(0x1302bec, 0x202);
    part(0xf4) = new_title_kept(0x12fd290, 0x200);
    part(0xf8) = new_title_kept(0x12f8a40, 0x200);
    part(0xfc) = new_text(0x200);
    part(0x100) = new_text(0x200);
    part(0x104) = new_title_kept(0x12fac60, 0x200);
    part(0x108) = new_text(0x202);
    part(0x10c) = new_text(0x208);
    part(0x110) = new_picture_kept(0x12fd300);
    part(0x114) = new_text(0x14);
    for (uint32_t at = 0x118; at <= 0x120; at += 4) part(at) = new_button(0x14, 1);
    listen_once(scope, own_scope, 0x1400128, 0xd4);

    *(Window **)0x1305e3c = self;
    part(0x114)->at(0xe0) = game(0x10ef3cc);
    static const uint32_t icons[3] = {0x1304f94, 0x12fcbe4, 0x12f9d10};
    for (uint32_t k = 0; k < 3; k++) {
        Window *const w = part(0x118 + 4 * k);
        can_press(w);
        set_icon(w, icons[k], 0);
        set_picture(w, 0x12f87c4, 1);
    }
    set_smaller(part(0x120));
    for (uint32_t k = 0; k < kChallenges; k++) {
        const uint32_t *const c = call<const uint32_t *, uint32_t>(0x6c8160, (void *)(uintptr_t)game(0x1305e20), k);
        if (!c || c[0x44 / 4] != kWaiting) continue;
        self->at(0xec) = (uint32_t)(uintptr_t)c;
        self->at(0xdc) = 0;
        call<void, uint32_t>(0xbd14e0, (uint8_t *)part(0xf0) + 0x114, 0x12fe3a0);
        if (self->at(0x3c)) own<void>((void *)(uintptr_t)self->at(0x3c), 0xec, self);
        break;
    }
    call<void>(0x6ccf70, self);
    return self;
}
static const uint8_t challenge_offer_original[] = {0x6a, 0xff, 0x68, 0x89, 0x1f, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Window::Build6CD960", 0x6cd960, challenge_offer_original, &challenge_offer_build, &g_challenge_offer);

// ---- GameOptionsDialog::BuildPhotos(this) (0x606960): what the options about photos and the camera are called ------------------------
// thiscall, no arguments.
static volatile long g_photo_options;
static void __fastcall photo_options_build(Window *self) {
    g_photo_options++;
    const Parts part = {self};
    struct Named {
        uint32_t at, name, says;
    };
    const auto option = [&part](const Named &n) {
        set_label(part(n.at), n.name);
        set_tooltip(part(n.at), n.says);
    };
    static const Named photos[4] = {
        {0x104, 0xf41b88, 0xf41b64}, {0x10c, 0xf41b40, 0xf41b18}, {0x108, 0xf41af0, 0xf41ac8}, {0x110, 0xf41a7c, 0xf41a54}};
    static const uint32_t cameras[4] = {0xf41a18, 0xf419fc, 0xf419dc, 0xf419bc};
    static const Named views[2] = {{0x124, 0xf41994, 0xf41968}, {0x128, 0xf41934, 0xf418fc}};
    for (const Named &n : photos) option(n);
    change_text_named(part(0x114), 0x114, 0xf41a38);
    Entries list(part(0x118));
    for (int32_t k = 0; k < 4; k++) list.set(k, cameras[k]);
    for (const Named &n : views) option(n);
}
static const uint8_t photo_options_original[] = {0x6a, 0xff, 0x68, 0x89, 0x93, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GameOptionsDialog::BuildPhotos", 0x606960, photo_options_original, &photo_options_build, &g_photo_options);

// ---- ColourBars::Build9C3B50(this, scope, name) (0x9C3B50): a colour by its red, green, blue and how solid it is ---------------------
// thiscall, ret 8, gives this: its constructor. Four upright bars beside what they come to, with a title over them and a slider under.
static volatile long g_colour_bars;
static Window *__fastcall colour_bars_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_colour_bars++;
    const uint32_t own_scope = 0x13414a0;
    enum { kBars = 4 };
    const Parts part = {self};
    make_as(0x67dac0, self, own_scope, scope, name, 0u);
    self->at(0) = 0xf843e8;
    self->at(4) = 0xf843d4;
    self->at(0xdc) = 0;
    part(0xe0) = new_title_kept(0x12fef8c);
    for (uint32_t k = 0; k < kBars; k++) part(0xe4 + 4 * k) = made(0x110, 0x6a3540, 1u, 1u);
    part(0xf4) = new_picture_kept(0x13049e4);
    part(0xf8) = new_title_kept(0x12f91e8);
    part(0xfc) = new_slider();
    if (!scope) registered_now(own_scope);

    part.add(0xf4);
    Window *const title = part(0xe0), *const under = part(0xf8), *const slider = part(0xfc);
    put_shown(title, self);
    put_shown(under, self);
    static const uint32_t colours[kBars] = {0xffff0000, 0xff00ff00, 0xff0000ff, 0xffffffff};
    for (uint32_t k = 0; k < kBars; k++) {
        Window *const bar = part(0xe4 + 4 * k);
        call<void, float, float>(0x6a2b80, bar, 0, 1.0f);
        bar->at(0x104) = game(0x10f0e0c);
        bar->at(0x108) = colours[k];
        part.add(0xe4 + 4 * k);
    }
    goes(slider, 0, 1.0f, 0.01f);
    digits(slider, 3, 2);
    Rows::put(slider, self, {0, 0, 80.0f, (float)Layout::height(under)});
    const float all = kept(Layout::height(slider) + Layout::height(title) + 124.0f);
    Layout::box(under, 0, 18.0f, Layout::width(under), Layout::height(under));
    Layout::box(slider, 0, 0, Layout::width(slider), Layout::height(slider));
    Layout::box(title, 0, all - Layout::height(title), Layout::width(title), Layout::height(title));
    const float top = kept((Exact)slider->bottom + 19.0f), bottom = kept((Exact)top + 100.0f);
    for (uint32_t k = 0; k < kBars; k++) Layout::sides(part(0xe4 + 4 * k), 25.0f * k, top, 25.0f * k + 20.0f, bottom);
    Layout::sides(part(0xf4), 100.0f, top, 195.0f, bottom);
    return self;
}
static const uint8_t colour_bars_original[] = {0x6a, 0xff, 0x68, 0xfc, 0x3c, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Window::Build9C3B50", 0x9c3b50, colour_bars_original, &colour_bars_build, &g_colour_bars);

// ---- AvatarEditor::Layout747FE0(this) (0x747FE0): the parts of the avatar's window that go round its picture --------------------------
// thiscall, no arguments. The picture's window (+0xD8) says where each place round it is and how large; not every part is there.
static volatile long g_round_avatar;
static void __fastcall round_avatar_layout(Window *self) {
    g_round_avatar++;
    const Parts part = {self};
    void *const round = part(0xd8);
    struct Two {
        float x, y;
    };
    if (part(0xdc)) {                                    // (the title at its lower edge, the picture over it)
        const Two middle_of = {734.0f, 527.0f};
        Two middle, size;
        call<void, Two *, const Two *>(0xa455d0, round, &middle, &middle_of);
        call<void, Two *, float, float>(0xa45310, round, &size, 300.0f, 250.0f);
        const Exact left = middle.x - (Exact)size.x * 0.5f;
        const Exact top = (Exact)middle.y - kept((Exact)size.y * 0.5f) + ((Exact)size.y - 14.0f);
        Layout::sides(part(0xdc), left, top, left + size.x, (Exact)kept(top) + 14.0f);
        const float from = kept(left);
        const Exact above = middle.y - (Exact)size.y * 0.5f;
        Layout::sides(part(0xec), from, above, (Exact)from + size.x, (Exact)size.y - 26.0f + above);
    }
    static const struct { uint32_t at; int32_t step; } parts[7] = {{0xe0, 0}, {0xe8, 1}, {0xe4, 2}, {0xf8, -1}, {0xf4, -2}, {0xfc, -3}, {0xf0, -4}};
    for (const auto &p : parts) {
        if (!part(p.at)) continue;
        Two corner, size;
        call<void, Two *, uint32_t, int32_t, uint32_t>(0xa457a0, round, &corner, 5, p.step, 0);
        call<void, Two *, uint32_t, uint32_t>(0xa45700, round, &size, 5, 0);
        Layout::box(part(p.at), corner.x, corner.y, size.x, size.y);
    }
}
static const uint8_t round_avatar_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x2c, 0x56, 0x8b, 0xf1};
REWRITE("AvatarEditor::Layout747FE0", 0x747fe0, round_avatar_original, &round_avatar_layout, &g_round_avatar);

// ---- PoolEditor::Build(this, scope, name, on, pools) (0xA957A0): the swimming pools' editor -------------------------------------------
// thiscall, ret 0x10, gives this: its constructor. What to place (water, solid, or delete), how deep, with which brush, and how high.
static volatile long g_pool_editor;
static Window *__fastcall pool_editor_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *pools) {
    g_pool_editor++;
    const uint32_t own_scope = 0x13cdfa0, flags_at = 0x10f24fc;
    enum { kHeightSet = 2, kLargeBrushes = 4, kOtherBrush = 8 };
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, on);
    hears(self, 0xd8);
    self->at(0) = 0xf91a98;
    self->at(4) = 0xf91a84;
    self->at(0xd8) = 0xf91a7c;
    {
        void *const p = memory(0x230);
        part(0xe0) = p ? call<Window *, uint32_t, uint32_t, uint32_t, void *>(0xa94a30, p, 0, 0, call<uint32_t>(0xa85490, pools), pools) : nullptr;
    }
    self->at(0xe4) = (uint32_t)(uintptr_t)pools;
    const auto button = [self](uint32_t called, uint32_t action, uint32_t how) {
        return new_named_in(self, own_scope, 0x13c, called, 0x67be80, action, how);
    };
    part(0xe8) = button(0xf91bf0, 0x4f68d1c, 2);
    part(0xec) = new_named_in(self, own_scope, 0x10c, 0xf3ef54, 0x6a8d00, 0x5010u);
    static const struct { uint32_t at, called, action, how; } buttons[11] = {
        {0xf0, 0xf361b8, 0x4f68d09, 0xb}, {0xf4, 0xf91be8, 0x4f68d0a, 0xb}, {0xf8, 0xf343f0, 0x4f68d0b, 0xb},
        {0xfc, 0xf91be0, 0x4f68d14, 0xf}, {0x100, 0xf91bd8, 0x4f68d15, 0xf}, {0x104, 0xf91bd0, 0x4f68d16, 0xf},
        {0x108, 0xf79228, 0x4f68d17, 0x13}, {0x10c, 0xf91bc4, 0x4f68d18, 0x13}, {0x110, 0xf91bbc, 0x4f68d19, 0x13}, {0x114, 0xf91bb4, 0x4f68d1a, 0x13},
        {0x118, 0xf471ec, 0x4f68d1b, 2}};
    for (const auto &b : buttons) part(b.at) = button(b.called, b.action, b.how);
    part(0x11c) = new_text(8);
    listen_once(scope, own_scope, 0x1400128, 0xd8);

    const auto flags = [] { return game(0x10f24fc); };
    const auto show_height = [&part] { own<void>(part(0xec), 0x10c); };
    *(uint32_t *)0x10f2190 = 1;
    const uint8_t *const *const shown = (const uint8_t *const *)(uintptr_t)game(0x1342708);
    if (shown && *shown && (*shown)[0xa4]) {
        *(uint32_t *)(uintptr_t)flags_at |= kHeightSet;
        show_height();
    }
    const auto looks = [&part](uint32_t at, uint32_t up, uint32_t down) { set_looks(part(at), game(up), game(down)); };
    part.add(0xe8);
    set_tooltip(part(0xe8), 0xf91ba0);
    looks(0xe8, 0x13016bc, 0x12fdb90);
    goes_whole(part(0xec), -100, 100, 1);
    sets_whole(part(0xec), (void *)0x13cdf8c);
    fit_here(part(0xec));
    static const uint32_t first[4] = {0xec, 0xf0, 0xf4, 0x118}, then[5] = {0xf8, 0x108, 0x10c, 0x110, 0x114};
    for (uint32_t at : first) part.add(at);
    set_tooltip(part(0x118), 0xf91b90);
    for (uint32_t at : then) part.add(at);
    struct Look {
        uint32_t at, says, up, down;
    };
    const auto give = [&](const Look *l, int n) {        // (what they say, then how they look)
        for (int k = 0; k < n; k++) says(part(l[k].at), l[k].says);
        for (int k = 0; k < n; k++) looks(l[k].at, l[k].up, l[k].down);
    };
    static const Look kinds[3] = {{0xf0, 0x12fc378, 0x13016bc, 0x12fcc24}, {0xf4, 0x12fbe8c, 0x1301b70, 0x12fbd7c}, {0xf8, 0x12f92ac, 0x1302a34, 0x13050d0}};
    static const Look depths[3] = {{0xfc, 0x13002e8, 0x12fc86c, 0x130308c}, {0x100, 0x1304530, 0x12fb724, 0x1303188}, {0x104, 0x13036a4, 0x12f88a4, 0x1301668}};
    static const Look brushes[4] = {{0x108, 0x12f8da4, 0x1301940, 0x12f91b8}, {0x10c, 0x12fa5d0, 0x12fbc48, 0x1304a94},
                                    {0x110, 0x12f8ebc, 0x13003d0, 0x12f8fa4}, {0x114, 0x12f86c0, 0x1304a78, 0x12ffffc}};
    says(part(0xec), 0x1304e60);
    give(kinds, 3);
    give(depths, 3);
    give(brushes, 4);
    const uint32_t grid = NamedPicture(0xf47158).found[2], no_grid = NamedPicture(0xf4714c).found[2];
    set_looks(part(0x118), no_grid, grid);

    if (game(0x10edcd0)) press(part(0x118));
    if (flags() & kHeightSet) show_height();
    else press(part(0xe8));
    press(part(0x108 + (flags() & kOtherBrush ? 4 : 0) + (flags() & kLargeBrushes ? 8 : 0)));
    const uint32_t depth = game(0x10f2500);              // 1 shallow, 2 as usual, 3 deep
    if (depth >= 1 && depth <= 3) press(part(0xf8 + 4 * depth));
    press(part(0xf0));
    const uint32_t land = call<uint32_t>(0xa85490, pools);
    call<void, uint32_t, uint32_t>(0xa84d20, pools, ((uint32_t(__fastcall *)(uint32_t, uint32_t))0xaadee0)(land, 0), 0);
    sides_from_corner(self, 225.0f, 100.0f);
    own<void>(part(0xe0), 0xf8);
    return self;
}
static const uint8_t pool_editor_original[] = {0x6a, 0xff, 0x68, 0x90, 0x60, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PoolEditor::Build", 0xa957a0, pool_editor_original, &pool_editor_build, &g_pool_editor);

// ---- PoolWaves::Build(this, scope, name, on, pool) (0xAA2650): a pool's wave machine ---------------------------------------------------
// thiscall, ret 0x10, gives this: its constructor. How high and long its waves are and for how long they come (in seconds, every so many
// minutes); without a machine the two times can't be set.
static volatile long g_pool_waves;
static Window *__fastcall pool_waves_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, void *pool) {
    g_pool_waves++;
    const uint32_t own_scope = 0x13cdff8;
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, on);
    self->at(0) = 0xf92200;
    self->at(4) = 0xf921e8;
    self->at(0xd8) = (uint32_t)(uintptr_t)pool;
    self->at(0xdc) = self->at(0xe0) = 0;
    self->at(0xe4) = self->at(0xe8) = 1;
    static const uint32_t titles[4] = {0x12fde44, 0x12fd194, 0x12ffde0, 0x12fcab0};
    for (uint32_t k = 0; k < 4; k++) part(0xec + 4 * k) = new_title_kept(titles[k]);
    part(0xfc) = new_named_in(self, own_scope, 0x110, 0xf92300, 0x6a3540, 0u, 1u);
    part(0x100) = new_named_in(self, own_scope, 0x110, 0xf922f4, 0x6a3540, 0u, 1u);
    part(0x104) = new_named_in(self, own_scope, 0x10c, 0xf913a8, 0x6a8d00, 0x10010u);
    part(0x108) = new_named_in(self, own_scope, 0x10c, 0xf91398, 0x6a8d00, 0x8010u);
    if (!scope) registered_now(own_scope);

    const uint8_t *const machine = call<const uint8_t *>(0xa7c440, pool);
    if (machine) {
        const float *const waves = (const float *)(machine + 0x58);   // (height, length, seconds on, seconds between)
        self->at(0xdc) = *(const uint32_t *)&waves[0];
        self->at(0xe0) = *(const uint32_t *)&waves[1];
        self->at(0xe4) = (uint32_t)whole_below(waves[2]);
        self->at(0xe8) = (uint32_t)whole_below(kept((Exact)waves[3] * (1.0f / 60)));
    }
    const auto between = [](Window *w, uint32_t low, uint32_t high) { call<void, uint32_t, uint32_t>(0x6a2b80, w, game(low), game(high)); };
    const auto shows = [](Window *w, uint32_t *number) { call<void, void *>(0x6a3120, w, number); };
    Window *const height = part(0xfc), *const length = part(0x100), *const seconds = part(0x104), *const minutes = part(0x108);
    between(height, 0x10f24d4, 0x10f24dc);
    between(length, 0x10f24e8, 0x10f24e0);
    goes_whole(seconds, 0, 300, __builtin_lrintf(*(const volatile float *)0x10f24ec));
    goes_whole(minutes, 1, 20, 1);
    shows(height, &self->at(0xdc));
    shows(length, &self->at(0xe0));
    sets_whole(seconds, &self->at(0xe4));
    sets_whole(minutes, &self->at(0xe8));
    height->at(0x104) = length->at(0x104) = game(0x10f255c);
    height->at(0x108) = length->at(0x108) = game(0x10f2564);
    says(height, 0x13045d8);
    says(length, 0x12fc3b0);
    says(seconds, 0x12fa11c);
    says(minutes, 0x13024b4);
    for (uint32_t at = 0xec; at <= 0x108; at += 4) part.add(at);
    if (!machine || !*(const uint32_t *)(machine + 0xb8)) {
        own<void>(seconds, 0x10c);
        own<void>(minutes, 0x10c);
    }
    sides_from_corner(self, 330.0f, 100.0f);
    *(uint32_t *)0x10eeab0 = 6;
    return self;
}
static const uint8_t pool_waves_original[] = {0x6a, 0xff, 0x68, 0xe4, 0x6f, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PoolWaves::Build", 0xaa2650, pool_waves_original, &pool_waves_build, &g_pool_waves);

// ---- InventionEditor::Build(this, scope, name) (0x97E520): what can be researched in a scenario, and what there is already ------------
// thiscall, ret 8, gives this: its constructor. Three columns, each with a button to move what is chosen into it; which things are shown
// goes by two rows of buttons: one for each of the 12 kinds, and one for each theme.
namespace {
void named_after(KeptPicture &to, const char *before, const Text &name) {
    Text whole;
    const Text *const w = ((const Text *(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&whole, before, &name);
    const Narrow bytes(*w);
    to.by_name(bytes);
}
}   // namespace
static volatile long g_invention_editor;
static Window *__fastcall invention_editor_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_invention_editor++;
    const uint32_t own_scope = 0x1341294;
    enum { kColumns = 3, kColumnSize = 0x14, kKinds = 12 };
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf7f038;
    self->at(4) = 0xf7f024;
    self->at(0xd4) = 0xf7f020;
    self->at(0xd8) = 0;
    for (uint32_t at = 0x118; at <= 0x124; at += 4) self->at(at) = 0;
    part(0x128) = new_text(0x1c);
    part(0x12c) = new_text(0x2c);
    part(0x130) = made(0xd4, 0x6af7e0);
    static const uint32_t views[2][4] = {{0x134, 0x200006b, 0x200001d, 0x2b0}, {0x1d8, 0x2000036, 0x200002a, 0x2b1}};
    for (const auto &v : views) {                        // (where, its ids, its line in the game's source)
        uint32_t last[5], first[5];
        call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, last, v[1], 0, 0, 0);
        call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, first, v[2], 0, 0, 0);
        call<void, const char *, uint32_t, uint32_t, Window *, const void *, const void *>(0x6b2ff0, &self->at(v[0]), name_at(0xf7f314), v[3], 0, self, first, last);
    }
    if (!scope) registered_now(own_scope);

    static const uint32_t columns[kColumns][3] = {{0xf7f2f4, 0xf7f2b4, 0x43041a27}, {0xf7f294, 0xf7f280, 0x43041a28}, {0xf7f25c, 0xf7f24c, 0x43041a29}};
    for (uint32_t k = 0; k < kColumns; k++) {            // (its title, its list, what its button does, the button, a line under it)
        Window **const c = &part(0xdc + kColumnSize * k);
        c[0] = new_title_named(columns[k][0], 8);
        c[1] = made(0x188, 0x97d9b0);
        c[2] = new_title_named(0xf7f2c8, 8);
        c[3] = new_named_in(self, own_scope, 0x13c, columns[k][1], 0x67be80, columns[k][2], 1u);
        c[4] = new_picture_kept(0x12fd300);
    }
    for (uint32_t k = 0; k < kColumns; k++) {
        const uint32_t c = 0xdc + kColumnSize * k;
        for (uint32_t i = 0; i < 4; i++) part.add(c + 4 * i);
        part.add(c + 16, 7);
    }
    for (uint32_t at = 0x128; at <= 0x130; at += 4) part.add(at);
    for (uint32_t at = 0x128; at <= 0x12c; at += 4) part(at)->at(0xe0) = game(0x10f0ca0);
    for (uint32_t k = 0; k < kColumns; k++) set_picture(part(0xe8 + kColumnSize * k), 0x1303930, 1);

    const auto room_for = [](uint32_t n) { return (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(4 * n); };
    const auto kept_at = [self](uint32_t row, int32_t k) -> Window *& { return field<Window *>(self, row)[k]; };
    self->at(0x118) = room_for(kKinds);
    self->at(0x11c) = kKinds;
    for (int32_t k = 0; k < (int32_t)self->at(0x11c); k++) {
        if (!((uint8_t(__fastcall *)(int32_t))0x9846f0)(k)) {
            kept_at(0x118, k) = nullptr;
            continue;
        }
        Window *const w = new_button(7, 2);
        add_to(w, self);
        press(w);
        KeptPicture on, off;
        ((void(__fastcall *)(KeptPicture *, int32_t))0x984ba0)(&on, k);
        ((void(__fastcall *)(KeptPicture *, int32_t))0x984d30)(&off, k);
        set_looks(w, off.picture(), on.picture());
        {
            KeptPicture text;
            call<void, const void *>(0xbd14e0, (uint8_t *)w + 0x9c, ((const void *(__fastcall *)(KeptPicture *, int32_t))0x984ec0)(&text, k));
        }
        Layout::sides(w, w->left, w->top, Layout::width(w) * 0.68421054f + w->left, (Exact)w->top + kept(Layout::height(w) * 0.68421054f));
        kept_at(0x118, k) = w;
    }

    struct Theme {
        const uint32_t *named;           // (with no name at +4 it isn't shown)
        uint32_t pad[18];
    };
    struct Themes {
        uint32_t pad[4];
        const Theme *themes;             // +0x10
        int32_t count;                   // +0x14
    };
    const auto themes = (const Themes *(__cdecl *)())0x8839b0;
    {
        const Themes *const all = themes();
        if (all->count) self->at(0x120) = room_for((uint32_t)all->count);
        self->at(0x124) = (uint32_t)all->count;
    }
    for (int32_t k = 0; k < (int32_t)self->at(0x124); k++) {
        if (!themes()->themes[k].named[1]) {
            kept_at(0x120, k) = nullptr;
            continue;
        }
        Text called;
        call<void, Text *, int32_t>(0x672350, (void *)themes(), &called, k);
        KeptPicture on, off;
        named_after(on, name_at(0xf4fd54), called);
        named_after(off, name_at(0xf4fd40), called);
        Window *w = nullptr;
        if (void *const p = memory(0x13c)) {
            Text full;
            const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &called, self, game(own_scope));
            w = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, named, 7, 2);
        }
        add_to(w, self);
        {
            Text help;
            call<void, const Text *>(0x6ae070, w, call<const Text *, Text *, int32_t>(0x6722d0, (void *)themes(), &help, k));
        }
        press(w);
        set_looks(w, off.picture(), on.picture());
        kept_at(0x120, k) = w;
    }

    ((void(__fastcall *)(void *, uint32_t))0x981a10)(&self->at(0xd4), 0);
    call<void>(0x97e200, self);
    Window *const chosen = part(0xd8);
    part(0xd8) = nullptr;
    if (chosen) Layout::hide((Window *)(uintptr_t)chosen->at(0x104));
    for (uint32_t k = 0; k < kColumns; k++)
        if (Window *const list = part(0xe0 + kColumnSize * k)) call<void, uint32_t>(0x97cd00, list, 0);
    call<void>(0x97dc80, self);
    call<void>(0x97c630, self);
    return self;
}
static const uint8_t invention_editor_original[] = {0x6a, 0xff, 0x68, 0x18, 0xcf, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("InventionEditor::Build", 0x97e520, invention_editor_original, &invention_editor_build, &g_invention_editor);

// ---- Window::LayoutForLanguage(this) (0x4B8760): a row of up to eight lines, laid out for the language -------------------------------
// thiscall, no arguments. One under the other, taller ones in two columns for Korean; wider for Dutch and Brazilian Portuguese.
static volatile long g_language_layout;
static bool in_longer_language() {
    Text first;
    call<void>(0x453630, &first);
    if (is_named(first, name_at(0xf296e0))) return true;
    Text second;
    call<void>(0x453630, &second);
    return is_named(second, name_at(0xf296ac));
}
static void __fastcall language_layout(Window *self) {
    g_language_layout++;
    const Layout in = {self};
    const bool korean = language_is(name_at(0xf26694));
    const float tall = korean ? 20.0f : 12.0f, apart = tall + 2.0f;
    const float wide = in_longer_language() ? 300.0f : 250.0f;
    sides_from_corner(self, korean ? 440.0f : wide, 96.0f);
    const float across = kept(in.width() - 5.0f - 20.0f);
    const float bottom = kept(in.height() - tall);       // the lowest line; the others over it
    const auto line = [&](uint32_t at, float left, float right, float top) { Layout::sides(in.part(at), left, top, right, (Exact)top + tall); };
    if (!korean) {
        const float right = kept((Exact)across + 5.0f);
        line(0xf8, 5.0f, right, 0);
        if (in.part(0x104)) line(0x104, 5.0f, right, apart);
        line(0xf4, 5.0f, right, in.part(0x104) ? apart + apart : apart);
        const float second = kept((Exact)bottom - apart), third = kept((Exact)second - apart);
        line(0xe8, 5.0f, right, bottom);
        line(0xec, 5.0f, right, second);
        line(0xf0, 5.0f, right, third);
        const Exact fourth = (Exact)third - apart;
        if (in.part(0x100)) Layout::sides(in.part(0x100), 5.0f, fourth, right, fourth + tall);
    } else {
        const float column = kept((Exact)across * 0.5f), part_of = kept((Exact)across * 0.5f - 10.0f);
        const float right = kept((Exact)part_of + 5.0f), right_of_it = kept((Exact)part_of + column);
        const float second = kept((Exact)bottom - apart), third = kept((Exact)second - apart);
        line(0xe8, 5.0f, right, bottom);
        line(0xf8, column, right_of_it, bottom);
        line(0xec, 5.0f, right, second);
        line(0xf0, column, right_of_it, second);
        line(0xf4, 5.0f, right, third);
        if (in.part(0x100)) line(0x100, column, right_of_it, third);
        const Exact fourth = (Exact)third - apart;
        if (in.part(0x104)) Layout::sides(in.part(0x104), 5.0f, fourth, (Exact)across + 5.0f, fourth + tall);
    }
    call<void>(0x63aab0, self);
}
static const uint8_t language_layout_original[] = {0x6a, 0xff, 0x68, 0x93, 0x21, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Window::LayoutForLanguage", 0x4b8760, language_layout_original, &language_layout, &g_language_layout);

// ---- Window::BuildA56CC0(this, scope, name, text, list) (0xA56CC0): an entry of a list that can be opened up ---------------------------
// thiscall, ret 0x10, gives this: its constructor; the text is handed over to it. It puts itself last in the list.
static volatile long g_open_entry;
static Window *__fastcall open_entry_build(Window *self, void *, EditorScope *scope, Text *name, TextBlock *text, uint8_t *list) {
    g_open_entry++;
    const uint32_t own_scope = 0x1342968;
    const Parts part = {self};
    const Text given(text);
    const auto type_in = [](uint32_t how) { return made(0x15c, 0x6a1b50, how); };
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf8ecc8;
    self->at(4) = 0xf8ecb4;
    self->at(0xd4) = (uint32_t)(uintptr_t)list;
    self->at(0xe0) = (uint32_t)(uintptr_t)self;
    self->at(0xe4) = (uint32_t)(uintptr_t)given.shared();
    self->at(0xe8) = 0;
    static const uint32_t pictures[4] = {0x12fb590, 0x1303404, 0x13054d4, 0x1300da0};
    for (uint32_t k = 0; k < 4; k++) part(0xec + 4 * k) = new_picture_kept(pictures[k]);
    for (uint32_t k = 0; k < 3; k++) part(0xfc + 4 * k) = type_in(0x10);
    part(0x108) = made(0x220, 0x6846f0, game(0xf516dc), 0u);
    *(TextBlock **)&self->at(0x10c) = no_wide_text();
    part(0x110) = type_in(0x4800);
    part(0x114) = made(0xdc, 0x63ffd0, 0u);
    if (!scope) registered_now(own_scope);

    Link *const last = field<Link>(list, 0xe0), *const at = (Link *)&self->at(0xd8);
    at->before = last->before;
    last->before->next = at;
    at->next = last;
    last->before = at;
    add_to(self, field<Window>(list, 0xfc));
    for (uint32_t k = 0xf0; k <= 0x108; k += 4) part.add(k);
    part.add(0x114);
    part.add(0x110);
    part(0x108)->at(0x124) = (uint32_t)(uintptr_t)&self->at(0x10c);
    part.add(0xec, 4);
    return self;
}
static const uint8_t open_entry_original[] = {0x6a, 0xff, 0x68, 0x66, 0x1d, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Window::BuildA56CC0", 0xa56cc0, open_entry_original, &open_entry_build, &g_open_entry);

// ---- ParkDialog::BuildGuestWants(this, scope, name) (0x78A960): what the park's guests want, in numbers -------------------------------
// thiscall, ret 8, gives this: its constructor. Six lines from the bottom up, and with Soaked! whether they want pools under them.
static volatile long g_guest_wants;
static Window *__fastcall guest_wants_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_guest_wants++;
    const uint32_t own_scope = 0x1306a80;
    enum { kLines = 6 };
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf6df98;
    self->at(4) = 0xf6df84;
    static const uint32_t lines[kLines][2] = {{0x12fdfb0, 7}, {0x12febf0, 9}, {0x1303ddc, 10}, {0x13057ac, 11}, {0x1300d30, 12}, {0x12fbf50, 13}};
    for (uint32_t k = 0; k < kLines; k++) {              // (a line's title, and its number by which it is)
        part(0xd4 + 8 * k) = new_title_kept(lines[k][0]);
        part(0xd8 + 8 * k) = made(0x108, 0x5facf0, lines[k][1]);
    }
    Window *const pools = part(0x104) = new_named_in(self, own_scope, 0x144, 0xf6e08c, 0x6abd90);
    if (!scope) registered_now(own_scope);

    float room[4], y = 5.0f;
    if (expansions() & 1) {
        set_flag(pools, (void *)(uintptr_t)(scenario() + 0x1d4), 1);
        label_with(pools, Text(kept_text(0x12fe93c)));
        Rows::put(pools, self, {0, 5.0f, Rows::size(pools, room)[0], 20.0f});
        y = 25.0f;
    }
    for (uint32_t k = kLines; k--;) {
        Window *const title = part(0xd4 + 8 * k);
        const float wide = Rows::size(title, room)[0], bottom = y + 15.0f;
        Rows::put(title, self, {0, y, wide, bottom});
        Rows::put(part(0xd8 + 8 * k), self, {140.0f, y, k ? 205.0f : 240.0f, bottom});
        y += 20.0f;
    }
    return self;
}
static const uint8_t guest_wants_original[] = {0x6a, 0xff, 0x68, 0x63, 0x2c, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ParkDialog::BuildGuestWants", 0x78a960, guest_wants_original, &guest_wants_build, &g_guest_wants);

// ---- CoasterDebugWindow::Build(this, scope, name) (0x4E4DB0): the developers' window of what to draw of a coaster ----------------------
// thiscall, ret 8, gives this: its constructor. A box to tick for each of 43 things, all or none of them, and which car they are for.
static volatile long g_coaster_debug;
static Window *__fastcall coaster_debug_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_coaster_debug++;
    const uint32_t own_scope = 0x12f4fa8, box_scope = 0x12f4fa4;
    enum { kBoxes = 43 };
    const Parts part = {self};
    make_as(0x63a3a0, self, own_scope, scope, name, 0x1303ebcu);
    static const uint32_t calls[5][2] = {{0, 0xf35048}, {4, 0xf35030}, {0xd4, 0xf3502c}, {0xe8, 0xf35018}, {0xf0, 0xf34fec}};
    for (const auto &c : calls) self->at(c[0]) = c[1];
    Window *const all = part(0x200) = new_button(0x11, 0xa0);
    Window *const none = part(0x204) = new_button(0x11, 0xa0);
    Window *const only_car = part(0x208) = new_tick_box();
    Window *const car = part(0x20c) = new_slider();
    Window *const highlight = part(0x210) = new_tick_box();
    Window *const size = part(0x214) = new_slider();
    Window *const page = part(0x218) = made(0x16c, 0x6a43e0, 0u);

    const auto show = [](Window *w, const char *text) { call<void, const char *>(0x67bb20, w, text); };
    float y = 0;
    const auto down = [&y](const Window *w) { y = kept(y - Layout::height(w)); };
    for (uint32_t k = 0; k < kBoxes; k++) {
        Window *const box = (Window *)memory(0x14c);
        if (box) {
            {
                Text full;
                const Text *const named = call<const Text *, uint32_t>(0x41c740, &full, game(box_scope));
                call<void, uint32_t, const Text *>(0x6abd90, box, game(box_scope), named);
            }
            static const uint32_t box_calls[4][2] = {{0, 0xf353d8}, {4, 0xf353c4}, {0xd4, 0xf353b0}, {0xdc, 0xf353ac}};
            for (const auto &c : box_calls) box->at(c[0]) = c[1];
            *((uint8_t *)box + 0x148) = 0;
            box->at(0x144) = 0;
            set_flag(box, &box->at(0x144), 1);
        }
        show(box, ((const char *(__fastcall *)(uint32_t))0x4e4790)(k));
        fit_here(box);
        if (!k) down(box);
        put_at(box, page, 0, y);
        down(box);
        part(0x154 + 4 * k) = box;
    }
    y = kept((Exact)y - 10.0f);
    const auto shown_at = [&](Window *w, uint32_t text, Exact left) {
        show(w, name_at(text));
        fit_here(w);
        put_at(w, page, left, y);
    };
    shown_at(all, 0xf32a60, 0);
    shown_at(none, 0xf2e2cc, Layout::width(all) + 10.0f);
    y = kept((Exact)y - 10.0f - Layout::height(none));
    shown_at(only_car, 0xf354ec, 0);
    set_flag(only_car, (void *)0x12f4f98, 1);
    goes_whole(car, 0, 100, 1);
    sets_whole(car, (void *)0x12f4f9c);
    fit_here(car);
    put_at(car, page, Layout::width(only_car) + 5.0f, y);
    down(car);
    shown_at(highlight, 0xf354dc, 0);
    set_flag(highlight, (void *)0x10ee2f8, 1);
    down(highlight);
    goes(size, 0.5f, 10.0f, 0.1f);
    digits(size, 3, 1);
    sets(size, (void *)0x10ee2fc);
    fit_here(size);
    put_at(size, page, 0, y);
    Rows::put(page, self, {0, 0, 300.0f, 500.0f});
    scrolls_over(page, 0, kept((Exact)y - 5.0f), 0, 0);
    Rows::put(self, screen(), {0, 0, (float)Layout::width(self), (float)Layout::height(self)}, 4);
    sides_from_corner(self, 200.0f, 600.0f);
    *((uint8_t *)self + 0x151) = 0;
    return self;
}
static const uint8_t coaster_debug_original[] = {0x6a, 0xff, 0x68, 0x7d, 0x66, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("CoasterDebugWindow::Build", 0x4e4db0, coaster_debug_original, &coaster_debug_build, &g_coaster_debug);

// ---- ColourSwatch::Build(this, scope, name, count, colours) (0x65C1A0): the colours there are, to choose some of -----------------------
// thiscall, ret 0x10, gives this: its constructor. As square as a full grid of them can be, with buttons to choose all or none.
static volatile long g_colour_swatch;
static Window *__fastcall colour_swatch_build(Window *self, void *, EditorScope *scope, Text *name, int32_t count, void *colours) {
    g_colour_swatch++;
    const uint32_t own_scope = 0x12f80b4;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0xd4) = (uint32_t)count;
    self->at(0) = 0xf4d6f8;
    self->at(4) = 0xf4d6e4;
    struct Swatch {
        Window *button;
        uint8_t chosen;
    };
    Swatch **const swatches = ((Swatch * *(__cdecl *)(uint32_t))0xbcdfd0)(4 * (uint32_t)count);
    self->at(0xe0) = (uint32_t)(uintptr_t)swatches;
    self->at(0xe4) = (uint32_t)(uintptr_t)colours;
    self->at(0xf0) = 0;
    if (!scope) registered_now(own_scope);
    {
        const NamedPicture round(0xf49618);
        call<void, const void *, uint32_t>(0x6b0230, self, round.found, 0);
    }
    for (int32_t k = 0; k < (int32_t)self->at(0xd4); k++) {
        Swatch *const s = (Swatch *)memory(sizeof(Swatch));
        if (s) s->button = nullptr, s->chosen = 0;
        swatches[k] = s;
        Window *const w = s->button = new_named_in(self, own_scope, 0x13c, 0xf49604, 0x67be80, (uint32_t)k + 0x5b300fbu, 0x100u);
        set_picture(w, 0x12fab34, 0);
        call<void, uint32_t, uint32_t>(0x67b3c0, w, own<uint32_t>(colours, 0x14, k), 0);
        can_press(w);
        set_smaller(w, 0.8f);
        Rows::put(w, self, {0, 0, 16.0f, 16.0f});
        if (field<uint8_t>(colours, 0x24)[k]) {
            set_picture(w, 0x12fb090, 0);
            s->chosen = 1;
        }
    }
    static const struct { uint32_t called, icon, says; } buttons[2] = {{0xf4d868, 0xf4d850, 0xf4d830}, {0xf4d824, 0xf4d80c, 0xf4d7ec}};   // (all, none)
    for (uint32_t k = 0; k < 2; k++) {
        Window *const w = part(0xe8 + 4 * k) = new_named_in(self, own_scope, 0x13c, buttons[k].called, 0x67be80, 0x447d00u + k, 0x100u);
        set_larger(w);
        set_smaller(w);
        can_press(w);
        set_icon_named(w, buttons[k].icon, 1);
        set_picture(w, 0x13038dc, 1);
        set_tooltip(w, buttons[k].says);
        part.add(0xe8 + 4 * k);
    }
    Exact side = (int32_t)self->at(0xd4);
    __asm__("fsqrt" : "+t"(side));
    count = (int32_t)self->at(0xd4);
    int32_t rows = whole_below(kept(side));
    while (count / rows * rows != count) rows--;
    self->at(0xdc) = (uint32_t)rows;
    self->at(0xd8) = (uint32_t)(count / rows);
    float room[4];
    const float *const s = call<const float *, float *>(0x65bc10, self, room);
    sides_from_corner(self, s[0], s[1]);
    return self;
}
static const uint8_t colour_swatch_original[] = {0x6a, 0xff, 0x68, 0xb4, 0x5a, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ColourSwatch::Build", 0x65c1a0, colour_swatch_original, &colour_swatch_build, &g_colour_swatch);

// ---- StatusBar::Layout(this) (0x658620): the bar with the date, the money and the rest, laid out along the screen ----------------------
// thiscall, no arguments. In the two editors that have no park to run (modes 9 and 10) most of it is hidden.
static volatile long g_status_bar;
static void __fastcall status_bar_layout(Window *self) {
    g_status_bar++;
    const Layout in = {self};
    const auto mode = [] { return ((const uint32_t *(__cdecl *)())0x440fd0)()[0x70 / 4]; };
    float room[4];
    const auto shown_tall = [&](uint32_t at) { return Rows::size(in.part(at), room)[1]; };
    const auto middle = [&in](Exact tall) { return (in.height() - 3.0f - tall) * 0.5f + 3.0f; };
    const float buttons_at = kept(middle(Layout::height(in.part(0x110))));
    const float texts_at = kept(middle(shown_tall(0x120)));
    const float others_at = kept(middle(Layout::height(in.part(0x130))));
    const float top_138 = kept(in.height() - kept(Layout::height(in.part(0x138)))), top_13c = kept(in.height() - kept(Layout::height(in.part(0x13c))));
    const bool no_park = mode() == 9 || mode() == 10;
    const auto with_money = [no_park] {                  // (whether the park's money is shown)
        uint32_t clock = game(0x1106c54);
        if (!clock) clock = ((uint32_t(__cdecl *)())0x444090)();
        return call<uint8_t>(0x4414d0, (void *)(uintptr_t)clock) && !no_park;
    };
    {
        const bool money = with_money();
        const float tall = shown_tall(0x120);
        sides_from_corner(in.part(0x120), money ? 87.0f : 97.0f, tall);
    }
    sides_from_corner(in.part(0x124), 38.0f, shown_tall(0x124));
    grow_to(in.part(0x12c), 25.0f, 10.0f);
    {
        const float tall = shown_tall(0x134), wide = Rows::size(in.part(0x134), room)[0];
        sides_from_corner(in.part(0x134), wide < 35.0f ? 35.0f : wide, tall);
    }

    const auto put = [&in, self](uint32_t at, Exact left, Exact top) { put_at(in.part(at), self, left, top); };
    const auto after = [&in](uint32_t at) { return (Exact)in.part(at)->right; };
    put(0x10c, 5.0f, buttons_at);
    uint32_t before = 0x10c;
    if (with_money()) {
        put(0x108, after(0x10c) + 5.0f, buttons_at);
        before = 0x108;
    } else in.hide(0x108);
    for (uint32_t at = 0x110; at <= 0x11c; at += 4) {
        put(at, after(before) + 5.0f, buttons_at);
        before = at;
    }
    put(0x120, after(0x11c) + 2.0f, texts_at);
    put(0x124, after(0x120) + 2.0f, texts_at);
    put(0x128, after(0x124) + 5.0f, others_at);
    const auto put_middle = [&](uint32_t at, Exact left) {
        Window *const w = in.part(at);
        put_box(w, self, left, middle(Layout::height(w)), Layout::width(w), kept(Layout::height(w)));
    };
    put_middle(0x12c, after(0x128) + 2.0f);
    put(0x130, after(0x12c) + 2.0f, others_at);
    put(0x134, in.part(0x104)->left, texts_at);
    put(0x138, after(0x134) + 2.0f, top_138);
    put(0x13c, after(0x138), top_13c);
    put(0x140, after(0x13c), top_138);
    put(0x144, after(0x140), texts_at);

    Window *const avatar = in.part(0x148);
    put_middle(0x148, in.width() - 23.0f);
    set_help(avatar, 0xf4d08c);
    put_middle(0x14c, (Exact)avatar->left - 18.0f);
    set_tooltip(in.part(0x14c), 0xf4d06c);
    change_text_named(in.part(0x14c), 0x124, 0xf4d048);
    put_middle(0x150, (Exact)avatar->left - 36.0f);
    set_tooltip(in.part(0x150), 0xf4d030);
    change_text_named(in.part(0x150), 0x124, 0xf4d014);
    static const uint32_t the_park[13] = {0x10c, 0x124, 0x12c, 0x134, 0x148, 0x144, 0x140, 0x138, 0x130, 0x128, 0x13c, 0x14c, 0x150};
    if (no_park)
        for (uint32_t at : the_park) in.hide(at);
}
static const uint8_t status_bar_original[] = {0x6a, 0xff, 0x68, 0x61, 0x54, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StatusBar::Layout", 0x658620, status_bar_original, &status_bar_layout, &g_status_bar);

// ---- AttractionVehicleDialog::Build(this, scope, name, on, attraction, of) (0x57E180): a ride's cars and colours -----------------------
// thiscall, ret 0x14, gives this: its constructor. How many fit in it; for one with trains on a track how many cars and trains, and what
// its track, tunnels, lights and cars are painted.
static volatile long g_vehicle_dialog;
static Window *__fastcall vehicle_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *attraction, uint32_t of) {
    g_vehicle_dialog++;
    const uint32_t own_scope = 0x12f53ac;
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, on);
    call<void>(0x4535c0, &self->at(0xe0));
    self->at(0) = 0xf3bb98;
    self->at(4) = 0xf3bb80;
    self->at(0xd8) = 0xf3bb78;
    self->at(0xdc) = 0xf3bb68;
    self->at(0xe0) = 0xf3bb60;
    self->at(0xf0) = (uint32_t)(uintptr_t)attraction;
    self->at(0xf4) = of;
    uint8_t *const tracked = part_of_kind(attraction, 0x12f5544);
    self->at(0xf8) = (uint32_t)(uintptr_t)tracked;
    for (uint32_t at = 0xfc; at <= 0x108; at += 4) part(at) = new_text();
    for (uint32_t at = 0x10c; at <= 0x118; at += 4) self->at(at) = 0;
    const auto button = [self](uint32_t called) { return new_named_in(self, own_scope, 0x13c, called, 0x67be80, 0x11u, 0x100u); };
    const auto paint = [self](uint32_t called, uint32_t what) {
        return new_named_in(self, own_scope, 0x1bc, called, 0x6452f0, 0u, (void *)&self->at(0xd8), what, 0u);
    };
    part(0x12c) = button(0xf3bfd4);
    part(0x130) = new_button(0x209276, 1);
    part(0x134) = paint(0xf3bfc0, 0);
    part(0x138) = paint(0xf3bfc0, 2);
    part(0x13c) = paint(0xf3bfac, 1);
    part(0x140) = button(0xf3bfa0);
    part(0x144) = paint(0xf3bf94, 3);
    if (!scope) registered_now(own_scope);

    // ---- the lines of text and their sliders, down from the top
    Window *const called = part(0xfc), *const room_for = part(0x104), *const how_many = part(0x108);
    {
        Text text;
        change_text(called, 0x114, *own<const Text *>(attraction, 0x104, &text));
    }
    fit_here(called);
    float y = kept(100.0f - Layout::height(called));
    put_at(called, self, 5.0f, y);
    y = kept((Exact)y - 2.0f);
    const auto line = [self, &y](Window *w, uint32_t text) {
        change_text_named(w, 0x114, text, kThings);
        fit_here(w);
        y = kept(y - Layout::height(w));
        put_at(w, self, 5.0f, y);
    };
    line(room_for, 0xf3bf6c);
    const float beside = kept(Layout::width(room_for) + 12.0f);
    call<void>(0x57d170, self);
    if (field<TextBlock>(how_many, 0x114)->length) put_shown(how_many, self, beside, y);
    else Layout::hide(room_for);
    y = kept((Exact)y - 2.0f);
    if (tracked) {
        if (!tracked[0x378]) {                           // (its train, found once)
            *(uint8_t **)(tracked + 0x374) = part_of_kind(field<void>(field<void>(tracked, 0x364), 0xc), 0x12f54e0);
            tracked[0x378] = 1;
        }
        call<void, void *>(0x59ab30, *(void **)(tracked + 0x374), &self->at(0xdc));
        Window *const cars = part(0x10c) = new_text();
        line(cars, 0xf3bf48);
        Window *const cars_slider = part(0x110) = new_slider();
        const float cars_at = y;
        Window *const trains = part(0x114) = new_text();
        line(trains, 0xf3bc8c);
        Window *const trains_slider = part(0x118) = new_slider();
        const float left = kept((trains->right < cars->right ? cars->right : trains->right) + (Exact)10.0f), right = kept((Exact)left + 40.0f);
        Rows::put(cars_slider, self, {left, cars_at, right, (float)(cars_at + Layout::height(cars))});
        Rows::put(trains_slider, self, {left, y, right, (float)(y + Layout::height(trains))});
        call<void>(0x57ca10, self);
        goes_whole(trains_slider, 1, call<int32_t>(0x5a7240, tracked), 1);
        self->at(0x120) = *(const uint32_t *)(tracked + 0x3dc);
        sets_whole(trains_slider, &self->at(0x120));
    }

    // ---- what can be painted, along a row
    y = kept((Exact)y - 34.0f);
    const float bottom = kept((Exact)y + 32.0f);
    const auto tip = [](Window *w, uint32_t text) { set_tooltip_in(kThings, w, text); };
    const auto painted = [&](uint32_t at, Exact left, uint32_t colours, uint32_t text) {
        Rows::put(part(at), self, {(float)left, y, (float)(left + 32.0f), bottom});
        call<void, uint32_t>(0x644e90, part(at), colours);
        tip(part(at), text);
    };
    painted(0x134, 5.0f, 7, tracked ? 0xf3bf1c : 0xf3bef0);
    float x = 42.0f;
    if (tracked) {
        Window *const all = part(0x140);
        set_larger(all);
        set_icon(all, 0x12fbbec, 0);
        set_smaller(all);
        can_press(all);
        set_picture(all, 0x13038dc, 1);
        put_at(all, self, 47.0f, y);
        tip(all, 0xf3bec8);
        painted(0x13c, 82.0f, 1, 0xf3be9c);
        x = 116.0f;
    }
    x += 30.0f;
    if (const uint32_t lights = own<uint32_t>(attraction + 0x40, 0x4c)) {
        painted(0x138, x, lights, 0xf3be74);
        x += 37.0f;
    }
    if (tracked) {
        Window *const change = part(0x12c);
        set_larger(change);
        can_press(change);
        {
            const NamedText icon(0xf3be64, 0x41cb90, kThings);
            set_icon(change, (uint32_t)(uintptr_t)icon.found, 0);
        }
        set_smaller(change);
        set_picture(change, 0x13038dc, 1);
        put_at(change, self, x, (32.0f - Layout::height(change)) * 0.5f + y);
        tip(change, 0xf3be3c);
        painted(0x144, x + 40.0f, 7, 0xf3be14);
    }
    float size[4];
    const float *const all = call<const float *, float *, uint32_t>(0x6adcc0, self, size, 0);
    Layout::sides(self, self->left, self->top, (Exact)self->left + all[0] + 30.0f, Layout::height(self) + self->top);
    *(uint32_t *)0x10eeab0 = 1;
    call<void, uint32_t>(0x57ce30, self, 1);
    if (game(0x1103b9c)) {                               // (for the developers)
        Window *const particles = part(0x130);
        call<void, const char *>(0x67bb20, particles, name_at(0xf3be00));
        Rows::size(particles, size);
        put_box(particles, self, Layout::width(self) - size[0] - 20.0f, Layout::height(self) - size[1] - 10.0f, size[0], size[1]);
    }
    return self;
}
static const uint8_t vehicle_dialog_original[] = {0x6a, 0xff, 0x68, 0x9a, 0x05, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AttractionVehicleDialog::Build", 0x57e180, vehicle_dialog_original, &vehicle_dialog_build, &g_vehicle_dialog);

// ---- WildAnimalDialog::Build(this, scope, name, on, animal) (0xB097D0): one of Wild!'s animals ------------------------------------------
// thiscall, ret 0x10, gives this: its constructor. The animal's picture and name, and a row of buttons for what can be done with it.
namespace {
// the animal's picture: its constructor is given such a reference itself, not a pointer to one, and the reference is in a list by
// its own address, so it is made right among the arguments
Window *new_animal_picture(void *animal) {
    void *const p = memory(0x12c);
    if (!p) return nullptr;
    void *made;
    __asm__ volatile(
        "pushl $0x18\n\t"
        "subl $0x14, %%esp\n\t"
        "movl %%esp, %%ecx\n\t"
        "movl %[of], %%edx\n\t"
        "call *%[refer]\n\t"
        "pushl $1\n\t"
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
static volatile long g_wild_animal;
static Window *__fastcall wild_animal_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, void *animal) {
    g_wild_animal++;
    const uint32_t own_scope = 0x13ce6bc, animal_kind = 0x13ce968, listener = 0xd8;
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, on);
    call<void, Window *>(0x6af6c0, &self->at(listener), self);
    hears(self, 0xf8);
    self->at(0) = 0xf97700;
    self->at(4) = 0xf976ec;
    self->at(0xd8) = 0xf976c0;
    self->at(0xf8) = 0xf976b8;
    Text &called = *(Text *)&self->at(0x104);
    called.block = no_wide_text();
    KindReference &shown = *(KindReference *)&self->at(0x108);
    refer(&shown.to, ((uint8_t * (__cdecl *)())0x805750)());   // (to nothing yet)
    shown.to.calls = 0xf29584;
    shown.as_kind = nullptr;
    shown.looked = 1;
    part(0x124) = new_animal_picture(animal);
    static const struct { uint32_t at, called, icon, says; float left; } buttons[5] = {
        {0x128, 0xf3130c, 0xf340b4, 0xf34088, 20.0f}, {0x12c, 0xf97894, 0xf34060, 0xf9786c, 58.0f}, {0x130, 0xf975ec, 0xf975d4, 0xf97854, 96.0f},
        {0x134, 0xf9788c, 0xf9783c, 0xf97820, 134.0f}, {0x138, 0xf97880, 0xf56150, 0xf97808, 172.0f}};
    for (const auto &b : buttons) part(b.at) = new_named_in(self, own_scope, 0x13c, b.called, 0x67be80, 0x11u, 0x100u);
    part(0x13c) = new_named_in(self, own_scope, 0x220, 0xf2a894, 0x6846f0, game(0xf516dc), 0x50u);
    *(TextBlock **)&self->at(0x140) = no_wide_text();
    {
        EditorScope *const in = scope ? scope : *(EditorScope **)(uintptr_t)own_scope;
        if (!in->registered) {
            listen(in, 0x1305d04, listener);
            listen(in, 0x1400128, 0xf8);
        }
        if (!scope) registered_now(own_scope);
    }

    {
        KindReference given;
        refer_to_object(&given.to, animal);
        given.to.calls = 0xf29584;
        given.as_kind = animal;
        given.looked = 1;
        call<void, KindReference *>(0x44e540, &shown, &given);
        call<void>(0x40f730, &given);
    }
    Rows::put(part(0x124), self, {20.0f, 40.0f, 220.0f, 74.0f});
    if (!shown.looked) {
        shown.as_kind = part_of_kind(*(void **)(uintptr_t)(shown.to.handle + 0xc), animal_kind);
        shown.looked = 1;
    }
    {
        Text text;
        change_text(self, 0x104, *own<const Text *>((uint8_t *)shown.as_kind + 0xb8, 0, &text));
    }
    Window *const name_box = part(0x13c);
    name_box->at(0x124) = (uint32_t)(uintptr_t)&called;
    void *const hear = memory(0x20);
    self->at(0x100) = hear ? call<uint32_t, void *, void *>(0x6af710, hear, name_box, &self->at(listener)) : 0;
    Rows::put(name_box, self, {20.0f, 74.0f, 200.0f, 94.0f});
    *(uint32_t *)0x10f2900 = 0;
    for (const auto &b : buttons) {
        Window *const w = part(b.at);
        set_larger(w);
        set_smaller(w);
        can_press(w);
        set_icon_named(w, b.icon, 1);
        set_picture(w, 0x13038dc, 1);
        set_tooltip_in(b.at <= 0x12c ? kThings : 0x1303cfc, w, b.says);
        put_at(w, self, b.left, 8.0f);
    }
    const float picture_to = part(0x124)->right, buttons_to = part(0x138)->right;
    const float most = buttons_to < picture_to ? picture_to : buttons_to;
    Layout::sides(self, self->left, self->top, (Exact)self->left + (210.0f < most ? most : 210.0f) + 30.0f, Layout::height(self) + self->top);
    return self;
}
static const uint8_t wild_animal_original[] = {0x6a, 0xff, 0x68, 0x0c, 0xfe, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("WildAnimalDialog::Build", 0xb097d0, wild_animal_original, &wild_animal_build, &g_wild_animal);
