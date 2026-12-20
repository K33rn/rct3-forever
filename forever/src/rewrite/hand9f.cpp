// Hand-written rewrites, batch 9f: the scenario editor's dialogs. Tests in tools/equiv/tests/hand9f.inc.
#include "window_build.h"

namespace {
template <class... A> Window *made(uint32_t size, uint32_t maker, A... a) {
    void *const p = memory(size);
    return p ? call<Window *, uint32_t, uint32_t, A...>(maker, p, 0, 0, a...) : nullptr;
}
// a title whose text is one the game keeps a reference to
Window *new_title_of(uint32_t ref, uint32_t look = 0x210) { return made(0x130, 0x6ab4e0, ref, look); }
Window *new_title_named(uint32_t name, uint32_t look) {
    void *const p = memory(0x130);
    if (!p) return nullptr;
    const NamedText text(name);
    return call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x6ab4e0, p, 0, 0, text.found, look);
}
Window *new_slider() { return made(0x10c, 0x6a8d00, 0x5010u); }
Window *new_bar() { return made(0x110, 0x6a3540, 0u, 1u); }

// a dialog whose layout is the game's own: its controls are put in by name, then only their sizes are changed
struct Dialog {
    Window *self;
    Window *&at(uint32_t offset) const { return *(Window **)((uint8_t *)self + offset); }
    void add(uint32_t w, uint32_t how = 6) const { call<void, uint32_t, Window *>(0x6b1330, at(w), how, self); }
    static void resize(Window *w, const Rect &to) { call<void, const Rect *>(0x6afaf0, w, &to); }
    void as_large_as_it_is(uint32_t which) const {
        Window *const w = at(which);
        float room[4];
        const float *const s = Rows::size(w, room);
        resize(w, {w->left, w->top, s[0] + w->left, s[1] + w->top});
    }
    void as_large(uint32_t which, float width, float height) const {
        Window *const w = at(which);
        resize(w, {w->left, w->top, w->left + width, w->top + height});
    }
    void add_label(uint32_t w) const {
        add(w);
        as_large_as_it_is(w);
    }
    // a list kept with the part of the dialog that hears from it
    void hear(uint32_t by, void *from) const { call<void, void *, void *>(0x6af710, (uint8_t *)self + by, from, (uint8_t *)self + 0xd4); }
    void hear_list(uint32_t by, uint32_t list) const { hear(by, (uint8_t *)at(list) + 0x104); }
};
// a slider of whole numbers: how far it goes, how it is written, the number it sets
void whole_range(Window *w, int32_t low, int32_t high, int32_t step) { call<void, int32_t, int32_t, int32_t>(0x6a8350, w, low, high, step); }
void written_as(Window *w, uint32_t mask, uint32_t how) { call<void, uint32_t, uint32_t>(0x6a7910, w, mask, how); }
void sets_whole(Window *w, void *number) { call<void, void *>(0x6a8380, w, number); }

// which expansions there are, found out once: bit 0 Soaked!, bit 1 Wild!
uint32_t expansions() {
    if (!*(const uint8_t *)0x130ac24) call<void>(0x80a7f0, (void *)0x130ac28);
    return game(0x130ac28);
}
// the peeps and groups there are to choose from
struct Choice {
    uint32_t pad0;
    const char *key;                     // +4: what it is saved as
    const uint16_t *shown;               // +8
};
struct Choices {
    uint32_t pad0;
    Choice **items;                      // +4
    int32_t count;                       // +8
    uint32_t room[1];
    Choices() { call<void>(0x6c3be0, this); }
    Choices(const Choices &) = delete;
    ~Choices() {
        if (items) ((void(__cdecl *)(void *))0xbce010)(items);
    }
};
bool chosen(const Choice *c, const void *now) {
    const Text key(c->key ? wide_text(c->key) : no_wide_text());
    return !call<int32_t, const Text *>(0xbce970, (void *)now, &key);
}
}   // namespace

// ---- ChallengeSetupDialog::Build(this, scope, name, challenge) (0x6CA020): the scenario editor's challenge dialog ---------------
// thiscall, ret 0xC, gives this: its constructor. Makes its controls, named in the dialog so the layout file places them, then
// ties each to the challenge's own fields and fills the lists in.
static volatile long g_challenge_dialogs;
static Window *__fastcall challenge_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t challenge) {
    g_challenge_dialogs++;
    const uint32_t own = 0x1305e38;
    const Dialog dialog = {self};
    name_window(self, own, scope, name);
    void *const listener = (uint8_t *)self + 0xd4;
    call<void, Window *>(0x6af6c0, listener, self);
    self->at(0xf4) = 0xf31470;
    self->at(0) = 0xf62bc8;
    self->at(4) = 0xf62bb0;
    self->at(0xd4) = 0xf62b84;
    self->at(0xf4) = 0xf62b78;

    // ---- the controls: four texts, each with its box; then titles with what they are for
    const auto box = [self](uint32_t called, uint32_t lines) { return new_named_in(self, own, 0x220, called, 0x6846f0, lines, 0u); };
    const auto list = [self](uint32_t called) { return new_named_in(self, own, 0x578, called, 0x69f710); };
    const auto slider = [self](uint32_t called) { return new_named_in(self, own, 0x10c, called, 0x6a8d00, 0x5010u); };
    const struct { uint32_t title, box, title_name, box_name, look, lines; } texts[4] = {
        {0xf8, 0xfc, 0xf63180, 0xf6316c, 0, 7},
        {0x100, 0x104, 0xf63140, 0xf63124, 8, 15}, {0x108, 0x10c, 0xf630f4, 0xf630d8, 8, 15}, {0x110, 0x114, 0xf630a8, 0xf6308c, 8, 15}};
    for (const auto &t : texts) {
        dialog.at(t.title) = new_title_named(t.title_name, t.look);
        dialog.at(t.box) = box(t.box_name, t.lines);
    }
    dialog.at(0x118) = list(0xf63078);
    dialog.hear_list(0x11c, 0x118);
    dialog.at(0x13c) = new_title(0xf6305c);
    dialog.at(0x140) = new_title(0xf6303c);
    dialog.at(0x144) = slider(0xf63028);
    dialog.at(0x148) = new_title(0xf63000);
    dialog.at(0x14c) = slider(0xf62fe8);
    dialog.at(0x150) = new_title(0xf62fc4);
    dialog.at(0x154) = list(0xf62fb8);
    dialog.at(0x158) = new_title(0xf62f94);
    dialog.at(0x15c) = list(0xf62f8c);
    dialog.hear_list(0x160, 0x154);
    dialog.hear_list(0x180, 0x15c);
    self->at(0x1a0) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(4 * game(0x1305f4c));
    dialog.at(0x1a4) = new_named_in(self, own, 0x13c, 0xf62f7c, 0x67be80, 0x15u, 0x80u);
    dialog.at(0x1a8) = new_named_in(self, own, 0x1d0, 0xf62f6c, 0x6a07e0, 1u);
    dialog.hear(0x1ac, dialog.at(0x1a8));
    dialog.at(0x1cc) = new_title(0xf62f48);
    dialog.at(0x1d0) = list(0xf6240c);
    dialog.hear_list(0x1d4, 0x1d0);
    dialog.at(0x1f4) = new_title(0xf62f1c);
    dialog.at(0x1f8) = slider(0xf62f00);
    dialog.at(0x1fc) = new_title(0xf62ed8);
    dialog.at(0x200) = slider(0xf62f00);
    dialog.at(0x204) = new_title_of(0x12fd290);
    dialog.at(0x208) = slider(0xf62ec4);
    dialog.at(0x20c) = new_tick_box();
    for (uint32_t at = 0x210; at <= 0x214; at += 4) dialog.at(at) = made(0xd4, 0x69a280, 0x12fe624u, 0u);
    self->at(0x218) = challenge;
    listen_once(scope, own, 0x1305c0c, 0xf4);

    // ---- in the dialog, tied to the challenge
    dialog.add(0x210, 7);
    dialog.add(0x214, 7);
    set_tooltip(dialog.at(0x118), 0xf62e98);
    dialog.add(0x118);
    dialog.as_large(0x118, 155.0f, 15.0f);
    set_tooltip(dialog.at(0x1a8), 0xf62e70);
    dialog.add(0x1a8);
    dialog.as_large(0x1a8, 300.0f, 300.0f);
    set_tooltip(dialog.at(0x1a4), 0xf62e44);
    dialog.add(0x1a4);
    call<void, uint32_t, uint32_t>(0x67b4b0, dialog.at(0x1a4), 0x12fa598, 0);
    call<void, uint32_t>(0x67a7a0, dialog.at(0x1a4), 1);
    dialog.as_large(0x1a4, 30.0f, 38.0f);

    uint8_t *const of = call<uint8_t *, uint32_t>(0x6c8160, (void *)(uintptr_t)game(0x1305e20), self->at(0x218));
    for (const auto &t : texts) dialog.add(t.title);
    for (uint32_t k = 0; k < 4; k++) {
        dialog.at(texts[k].box)->at(0x124) = (uint32_t)(uintptr_t)(of + 0x7c + 4 * k);
        dialog.add(texts[k].box);
    }
    const auto number = [&dialog, of](uint32_t at, int32_t high, int32_t step, uint32_t how, uint32_t field) {
        whole_range(dialog.at(at), 0, high, step);
        written_as(dialog.at(at), 0x1f000, how);
        sets_whole(dialog.at(at), of + field);
    };
    number(0x1f8, 2000, 1, 0x11000, 0x5c);
    number(0x200, 2000, 1, 0x11000, 0x60);
    {
        Entries kinds(dialog.at(0x1d0));
        kinds.count(4);
        for (int32_t k = 0; k < 4; k++) {
            Text text;
            kinds.set(k, *((const Text *(__fastcall *)(Text *, int32_t))0x6c4b30)(&text, k));
        }
        kinds.select(*(const uint32_t *)(of + 0x70));
    }
    const uint32_t kind_and_numbers[6] = {0x1cc, 0x1d0, 0x1f8, 0x200, 0x1f4, 0x1fc};
    for (uint32_t at : kind_and_numbers) dialog.add(at);
    number(0x208, 1000, 1, 0x11000, 0x68);
    dialog.add(0x204);
    dialog.add(0x208);
    set_flag(dialog.at(0x20c), of + 0x8c, 1);
    dialog.add(0x20c);
    number(0x144, 500000, 1000, 0x1000, 0x48);
    number(0x14c, 100000, 1000, 0x1000, 0x4c);
    for (uint32_t at = 0x13c; at <= 0x154; at += 4) dialog.add(at);
    if (expansions() >> 1 & 1) {
        dialog.add(0x158);
        dialog.add(0x15c);
    }
    {
        Entries prizes(dialog.at(0x154));
        prizes.count(5);
        for (int32_t k = 0; k < 5; k++) {
            Text text;
            prizes.set(k, *((const Text *(__fastcall *)(Text *, int32_t))0x6c4f40)(&text, k));
        }
        prizes.select(*(const uint32_t *)(of + 0x50));
    }
    {   // the group it can bring: none, or one of those there are
        Entries groups(dialog.at(0x15c));
        const Choices there;
        groups.count(there.count + 1);
        uint32_t now = 0;
        groups.set(0, 0xf62e24);
        for (int32_t k = 0; k < there.count; k++) {
            groups.set(k + 1, Text(wide_or_none(there.items[k]->shown)));
            if (chosen(there.items[k], of + 0x54)) now = (uint32_t)k + 1;
        }
        groups.select(now);
    }
    call<void>(0x6c9b80, self);
    call<void, int32_t>(0x6a0040, dialog.at(0x1a8), -1);
    return self;
}
static const uint8_t challenge_dialog_original[] = {0x6a, 0xff, 0x68, 0x0f, 0x1c, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ChallengeSetupDialog::Build", 0x6ca020, challenge_dialog_original, &challenge_dialog_build, &g_challenge_dialogs);

// ---- VIPConditionSetupDialog::Build(this, scope, name, condition) (0x6F9670): the scenario editor's VIP dialog -------------------
// thiscall, ret 0xC, gives this: its constructor. How the VIP feels on arriving, then a row for everything they can be asked to
// enjoy: a tick box (a bit of the condition's +0xD0), a title and the number wanted.
namespace {
struct VipDialog : Dialog {
    uint8_t *vip() const { return (uint8_t *)(uintptr_t)self->at(0xf8); }   // (the condition; its own fields from here)
    void tick(uint32_t box, uint32_t field, uint32_t bit) const {
        set_flag(at(box), vip() + field, bit);
        add_label(box);
    }
    static void coloured(Window *bar) {
        bar->at(0x108) = game(0x10ef5ec);
        bar->at(0x104) = game(0x10ef5e4);
    }
    void range(uint32_t bar, float low, float high) const { call<void, float, float>(0x6a2b80, at(bar), low, high); }
    void shows(uint32_t bar, uint32_t field) const { call<void, void *>(0x6a3120, at(bar), vip() + field); }
    void add_bar(uint32_t bar) const {
        add(bar);
        coloured(at(bar));
        as_large(bar, 90.0f, 14.0f);
    }
    // a row: its tick box, its title, its bar and what the two are for
    void row(uint32_t box, uint32_t bit, uint32_t field, float low, float high, uint32_t bar_tip, uint32_t box_tip) const {
        tick(box, 0xd0, bit);
        add_label(box + 4);
        shows(box + 8, field);
        range(box + 8, low, high);
        add_bar(box + 8);
        set_tooltip(at(box + 8), bar_tip);
        set_tooltip(at(box), box_tip);
    }
};
// the kinds of themed area: those of the manager's that have a name
struct ThemeKind {
    const uint32_t *of;
    uint8_t pad4[0x48];
};
struct ThemeKinds {
    uint8_t pad0[0x10];
    const ThemeKind *all;                // +0x10
    int32_t count;                       // +0x14
};
const ThemeKinds *theme_kinds() { return ((const ThemeKinds *(__cdecl *)())0x8839b0)(); }
}   // namespace
static volatile long g_vip_dialogs;
static Window *__fastcall vip_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t condition) {
    g_vip_dialogs++;
    const uint32_t own = 0x130613c;
    VipDialog dialog;
    dialog.self = self;
    const auto control = [&dialog](uint32_t at) -> Window *& { return dialog.at(at); };
    name_window(self, own, scope, name);
    call<void, Window *>(0x6af6c0, (uint8_t *)self + 0xd4, self);
    self->at(0xf4) = 0xf31470;
    self->at(0) = 0xf679e0;
    self->at(4) = 0xf679c8;
    self->at(0xd4) = 0xf6799c;
    self->at(0xf4) = 0xf67990;
    self->at(0xf8) = condition;

    // ---- the controls
    control(0xfc) = new_tick_box();
    control(0x100) = new_tick_box();
    control(0x104) = new_title_of(0x12f9ae0);
    control(0x108) = new_title_of(0x130446c);
    control(0x10c) = new_bar();
    control(0x110) = new_bar();
    const uint32_t bar_rows[5][2] = {{0x12c, 0x1305950}, {0x138, 0x1305a4c}, {0x144, 0x12f8f80}, {0x150, 0x12fffd8}, {0x170, 0x12fbce8}};
    const auto new_bar_row = [&](const uint32_t(&row)[2]) {
        control(row[0]) = new_tick_box();
        control(row[0] + 4) = new_title_of(row[1]);
        control(row[0] + 8) = new_bar();
    };
    for (uint32_t k = 0; k < 4; k++) new_bar_row(bar_rows[k]);
    control(0x15c) = new_tick_box();
    control(0x160) = new_title(0xf6722c);
    control(0x164) = new_slider();
    control(0x168) = new_list();
    new_bar_row(bar_rows[4]);
    control(0x17c) = new_tick_box();
    control(0x180) = new_title_of(0x1301804);
    control(0x184) = new_slider();
    control(0x188) = new_slider();
    control(0x18c) = new_tick_box();
    control(0x190) = new_title(0xf67f80);
    control(0x194) = new_slider();
    control(0x198) = new_slider();
    control(0x19c) = new_tick_box();
    control(0x1a0) = new_title_of(0x12fe8c4);
    control(0x1a4) = new_list();
    dialog.hear_list(0x1a8, 0x1a4);
    self->at(0x1c8) = 0;
    self->at(0x1cc) = 0;
    control(0x1d0) = new_tick_box();
    control(0x1d4) = new_title_of(0x12feee4);
    control(0x1d8) = new_tick_box();
    control(0x1dc) = new_title_of(0x12fef00);
    control(0x1e0) = new_slider();
    control(0x1e4) = new_title_of(0x13054b8);
    listen_once(scope, own, 0x1305c0c, 0xf4);
    const bool soaked = expansions() & 1;
    const bool wild = expansions() >> 1 & 1;

    // ---- how the VIP arrives: a tick box over two bars, and three bars more
    dialog.tick(0xfc, 0xb0, 1);
    dialog.add_label(0x104);
    const auto feeling = [&dialog](uint32_t bar, uint32_t field, uint32_t tip) {
        dialog.range(bar, 0.0f, 1.0f);
        dialog.shows(bar, field);
        set_tooltip(dialog.at(bar), tip);
        dialog.add_bar(bar);
    };
    feeling(0x10c, 0xb4, 0xf67f54);
    dialog.tick(0x100, 0xb0, 0x10);
    dialog.add_label(0x108);
    feeling(0x110, 0xb8, 0xf67f28);

    control(0x120) = new_title_of(0x1304df0);
    dialog.add_label(0x120);
    control(0x114) = new_bar();
    dialog.range(0x114, 0.0f, 7.0f);
    dialog.shows(0x114, 0xa8);
    dialog.add_bar(0x114);
    control(0x124) = new_title_of(0x12fabb8);
    dialog.add_label(0x124);
    control(0x118) = new_bar();              // (a whole number, 0 to 3)
    call<void, int32_t, int32_t>(0x6a2bb0, control(0x118), 0, 3);
    call<void, void *>(0x6a3140, control(0x118), dialog.vip() + 0xac);
    dialog.add_bar(0x118);
    control(0x128) = new_title_of(0x12f882c);
    dialog.add_label(0x128);
    control(0x11c) = new_bar();
    dialog.range(0x11c, 0.0f, 1.0f);
    dialog.shows(0x11c, 0xc0);
    dialog.add_bar(0x11c);
    set_tooltip(control(0x114), 0xf67ef8);
    set_tooltip(control(0x118), 0xf67ecc);
    set_tooltip(control(0x11c), 0xf67eac);

    // ---- what they are to enjoy
    dialog.row(0x12c, 2, 0xd8, 0.0f, 1.0f, 0xf67e80, 0xf67e54);
    dialog.row(0x138, 0x40, 0x108, 1.0f, 650.0f, 0xf67e24, 0xf67df4);
    dialog.row(0x144, 1, 0xd4, 1.0f, 40.0f, 0xf67dc8, 0xf67d9c);
    const auto slider = [&dialog](uint32_t at, float width) {
        dialog.add(at);
        dialog.as_large(at, width, 14.0f);
    };
    if (wild) {
        dialog.row(0x150, 0x100, 0x110, 1.0f, 40.0f, 0xf67d70, 0xf67d44);

        // how many animals, and which
        const Choices there;
        dialog.tick(0x15c, 0xd0, 0x200);
        dialog.add_label(0x160);
        whole_range(control(0x164), 1, 40, 1);
        self->at(0x16c) = *(const uint32_t *)(dialog.vip() + 0x118);
        sets_whole(control(0x164), &self->at(0x16c));
        written_as(control(0x164), 0x1f006, 0x5000);
        call<void, uint32_t, uint32_t>(0x6a7920, control(0x164), 1, 2);
        slider(0x164, 30.0f);
        Entries animals(control(0x168));
        animals.count(there.count);
        uint32_t now = 0;
        for (int32_t k = 0; k < there.count; k++) {
            animals.set(k, Text(wide_or_none(there.items[k]->shown)));
            if (chosen(there.items[k], dialog.vip() + 0x11c)) now = (uint32_t)k;
        }
        animals.select(now);
        slider(0x168, 90.0f);
        set_tooltip(control(0x164), 0xf67d1c);
        set_tooltip(control(0x168), 0xf67cf0);
    }
    dialog.row(0x170, 0x20, 0x104, 1.0f, 10.0f, 0xf67cc0, 0xf67c94);

    // rides of a kind: how many and how long
    dialog.tick(0x17c, 0xd0, 0x10);
    dialog.add_label(0x180);
    whole_range(control(0x184), 1, 5, 1);
    sets_whole(control(0x184), dialog.vip() + 0xf4);
    written_as(control(0x184), 0x1f006, 0);
    slider(0x184, 30.0f);
    call<void, float, float, float>(0x6a82d0, control(0x188), 1.0f, 10.0f, 0.1f);
    call<void, void *>(0x6a8300, control(0x188), dialog.vip() + 0xf8);
    written_as(control(0x188), 0x1f006, 0x5000);
    call<void, uint32_t, uint32_t>(0x6a7920, control(0x188), 1, 2);
    slider(0x188, 90.0f);
    set_tooltip(control(0x17c), 0xf67c64);
    set_tooltip(control(0x184), 0xf67c34);
    set_tooltip(control(0x188), 0xf67c00);

    if (wild) {
        dialog.tick(0x18c, 0xd0, 0x400);
        dialog.add_label(0x190);
        whole_range(control(0x194), 1, 50, 1);
        sets_whole(control(0x194), dialog.vip() + 0x120);
        written_as(control(0x194), 0x1f006, 0);
        slider(0x194, 90.0f);
    }
    set_tooltip(control(0x18c), 0xf67bd0);
    set_tooltip(control(0x194), 0xf67b9c);

    // a themed area, of one of the themes that have a name
    dialog.tick(0x19c, 0xd0, 8);
    dialog.add_label(0x1a0);
    {
        Entries themes(control(0x1a4));
        const int32_t all = theme_kinds()->count;
        int32_t count = 0;
        for (int32_t k = 0; k < all; k++)
            if (theme_kinds()->all[k].of[1]) count++;
        uint32_t *&numbers = *(uint32_t **)&self->at(0x1c8);
        if (numbers) {
            ((void(__cdecl *)(void *))0xbce010)(numbers);
            numbers = nullptr;
        }
        if (count) numbers = ((uint32_t * (__cdecl *)(uint32_t))0xbcdfd0)(4 * (uint32_t)count);
        self->at(0x1cc) = (uint32_t)count;
        themes.count(count);
        int32_t next = 0;
        uint32_t now = 0;
        for (int32_t k = 0; k < all; k++) {
            if (!theme_kinds()->all[k].of[1]) continue;
            numbers[next] = (uint32_t)k;
            {
                Text text;
                themes.set(next, *call<const Text *, Text *, int32_t>(0x6722d0, (void *)theme_kinds(), &text, k));
            }
            if ((uint32_t)k == *(const uint32_t *)(dialog.vip() + 0xe8)) now = (uint32_t)next;
            next++;
        }
        themes.select(now);
    }
    slider(0x1a4, 90.0f);
    set_tooltip(control(0x19c), 0xf67b70);
    set_tooltip(control(0x1a4), 0xf67b44);

    dialog.tick(0x1d0, 0xd0, 4);
    dialog.add_label(0x1d4);
    set_tooltip(control(0x1d0), 0xf67b18);
    if (soaked) {
        dialog.tick(0x1d8, 0xd0, 0x80);
        dialog.add_label(0x1dc);
        set_tooltip(control(0x1d8), 0xf67af4);
    }
    whole_range(control(0x1e0), 1, 8, 1);
    sets_whole(control(0x1e0), dialog.vip() + 0x144);
    dialog.add_label(0x1e0);
    dialog.add_label(0x1e4);
    return self;
}
static const uint8_t vip_dialog_original[] = {0x6a, 0xff, 0x68, 0xbe, 0x87, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("VIPConditionSetupDialog::Build", 0x6f9670, vip_dialog_original, &vip_dialog_build, &g_vip_dialogs);

// ---- RideOpModeDialog::Build(this, scope, name, extra, ride) (0x544E00): how a ride is run ------------------------------------
// thiscall, ret 0x10, gives this: its constructor. What can be set depends on the ride, which is asked each kind in turn: a
// column down the left for the block section, the speeds, the circuits and the stations kept together, then one to its right for
// what a train waits for and how long. The game's own texts say what each is.
namespace {
// an object seen as another of its kinds: where that part of it is, or none (the kind's number is kept by the game at the address)
struct KindPart {
    uint8_t pad0[0x10];
    uint32_t offset;                     // +0x10
};
struct KindTable {
    uint8_t pad0[0x14];
    const KindPart *const *parts;        // +0x14: by the kind's number
    int32_t count;                       // +0x18
};
struct Kinded {
    struct Calls {
        void *first;
        const KindTable *(__thiscall *kinds)(const void *);
    } *calls;
};
uint8_t *as_kind(void *object, uint32_t kind) {
    if (!object) return nullptr;
    const KindTable *const table = ((const Kinded *)object)->calls->kinds(object);
    const int32_t number = *(const int32_t *)(uintptr_t)kind;
    if (!table || number >= table->count) return nullptr;
    const KindPart *const part = table->parts[number];
    return part ? (uint8_t *)object + part->offset : nullptr;
}
// a name's text as the player's language has it, for the ride options
const uint32_t kWaits[3] = {0x164, 0x178, 0x18c};      // a wait's tick box, its flag, label, slider and seconds after it
const uint32_t kSpeeds[3] = {0x10c, 0x130, 0x13c};     // the speeds' sliders
void option_text(Text &out, const Text &name) { ((const Text *(__stdcall *)(Text *, const Text *))0x544740)(&out, &name); }
struct RideOptions : Dialog {
    volatile float y, after;             // (the row's top, and where what comes after its first control goes; floats, as the game keeps them)
    static long double width(const Window *w) { return (long double)w->right - w->left; }
    static long double height(const Window *w) { return (long double)w->bottom - w->top; }
    void place(Window *w, float left) const {
        const float top = y;
        Rows::put(w, self, {left, top, (float)(width(w) + left), (float)(height(w) + top)});
    }
    void sized_at(uint32_t w, float left, bool list = false) const {
        if (list) {
            float room[4];
            const float *const s = Rows::list_size(at(w), room);
            const Window *const now = at(w);
            resize(at(w), {now->left, now->top, s[0] + now->left, s[1] + now->top});
        } else {
            as_large_as_it_is(w);
        }
        place(at(w), left);
    }
    void below(uint32_t w) { y = (float)((long double)y - (height(at(w)) + 2.0f)); }
    void label(uint32_t w) const { at(w) = made(0x118, 0x6ab2a0, 0x210u); }
    // a label's words, put in it directly or by its own function
    void says(uint32_t w, uint32_t name, bool directly = true) const {
        const Text called(wide_text(name_at(name)));
        Text shown;
        option_text(shown, called);
        if (!directly) {
            call<void, const Text *>(0x41bea0, at(w), &shown);
            return;
        }
        TextBlock *&held = *(TextBlock **)((uint8_t *)at(w) + 0x114);
        if (shown.block != held) {
            let_go(held);
            held = shown.shared();
        }
    }
    static void entry(Entries &list, int32_t n, uint32_t name) {
        const Text called(wide_text(name_at(name)));
        Text shown;
        option_text(shown, called);
        list.set(n, shown);
    }
    // a speed's slider, beside its label
    void beside(uint32_t slider, uint32_t w) const {
        const Window *const l = at(w);
        const long double left = (long double)l->right + 10.0f;
        const float top = y;
        Rows::put(at(slider), self, {(float)left, top, (float)(left + 130.0f), (float)(height(l) + top)});
    }
    void sets(uint32_t slider, uint32_t field, float now) const {
        *(volatile float *)&self->at(field) = now;
        call<void, void *>(0x6a8300, at(slider), &self->at(field));
    }
    // how many circuits, from the fewest to the most there can be
    void circuits(int32_t low, int32_t high) const {
        at(0x154) = new_slider();
        whole_range(at(0x154), low, high, 1);
    }
    void circuits_placed() {
        const float top = y;
        Rows::put(at(0x154), self, {140.0f, top, 180.0f, (float)(height(at(0x150)) + top)});
        below(0x150);
    }
    // a wait: its tick box, set when the ride has one (its seconds less than nothing: none), its label and its slider of seconds
    void wait(uint32_t box, int32_t seconds, uint32_t name, float left, const void *ride, uint32_t field) {
        self->at(box + 4) = seconds >= 0;
        set_flag(at(box), &self->at(box + 4), 1);
        sized_at(box, left);
        after = (float)(width(at(box)) + left + 2.0f);
        says(box + 8, name, false);
        sized_at(box + 8, after);
        Window *const slider = at(box + 0xc);
        if (field == 0x28c) after = (float)(width(at(box + 8)) + after + 7.0f);
        whole_range(slider, 0, 250, 5);
        written_as(at(box + 0xc), 0x1f000, 0x10000);
        self->at(box + 0x10) = *(const uint32_t *)((const uint8_t *)ride + field);
        sets_whole(at(box + 0xc), &self->at(box + 0x10));
        float room[4];
        const float tall = Rows::size(at(box + 0xc), room)[1];
        as_large(box + 0xc, 120.0f, tall);
    }
};
}   // namespace
static volatile long g_ride_op_dialogs;
static Window *__fastcall ride_op_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t extra, uint8_t *ride) {
    g_ride_op_dialogs++;
    const uint32_t own = 0x12f5234;
    RideOptions page;
    page.self = self;
    const auto word = [self](uint32_t at) -> uint32_t & { return self->at(at); };
    const auto control = [&page](uint32_t at) -> Window *& { return page.at(at); };
    with_full_name(own, scope, name, [self, extra](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *, uint32_t>(0x63b780, self, in, full, extra);
    });
    void *const listener = &word(0xdc);
    word(0xd8) = 0xf3123c;
    call<void>(0x4535c0, listener);
    word(0xdc) = 0xf39210;
    word(0) = 0xf39240;
    word(4) = 0xf39228;
    word(0xd8) = 0xf39218;
    word(0xec) = (uint32_t)(uintptr_t)ride;
    uint8_t *const tracked = as_kind(ride, 0x12f5544);    // (a ride with trains on a track)
    word(0xf0) = (uint32_t)(uintptr_t)tracked;
    uint8_t *const other = as_kind(ride, 0x12f4b54);      // (one that runs for so long, and can be trained for)
    word(0xf4) = (uint32_t)(uintptr_t)other;
    for (uint32_t at = 0xf8; at <= 0x13c; at += 4)
        if (at != 0x100 && at != 0x110 && at != 0x118 && at != 0x124 && at != 0x134) word(at) = 0;

    // the controls there are whatever the ride is
    control(0x144) = new_tick_box();
    control(0x14c) = new_title(0xf39470);
    page.label(0x150);
    control(0x154) = new_slider();
    page.label(0x15c);
    control(0x160) = new_list();
    for (uint32_t box : kWaits) {
        control(box) = new_tick_box();
        page.label(box + 8);
        control(box + 0xc) = new_slider();
    }
    word(0x1a0) = word(0x1a4) = word(0x1a8) = 0;
    if (!scope) (*(EditorScope **)(uintptr_t)own)->registered = 1;

    const float top = 85.0f;
    page.y = top;
    const uint8_t *const track = tracked ? *(const uint8_t **)(tracked + 0x6f4) : nullptr;
    const auto can = [ride](uint32_t what) { return ((uint8_t(__thiscall *)(void *, uint32_t))(*(void ***)ride)[0xf8 / 4])(ride, what) != 0; };
    const auto has_mode = [track](int32_t k) { return call<uint8_t, int32_t>(0xbb4190, (void *)track, k) != 0; };

    if (can(0) && tracked) {   // the way it is run: those of the 16 the track can have
        if (!tracked[0x378]) {                   // (found once)
            void *const kept = *(void **)(*(uint8_t **)(tracked + 0x364) + 0xc);
            *(uint8_t **)(tracked + 0x374) = as_kind(kept, 0x12f54e0);
            tracked[0x378] = 1;
        }
        call<void, void *>(0x59ab30, *(void **)(tracked + 0x374), &word(0xd8));
        control(0xf8) = new_list();
        int32_t modes = 0;
        for (int32_t k = 0; k < 16; k++)
            if (has_mode(k)) modes++;
        Entries list(control(0xf8));
        list.count(modes);
        int32_t row = 0, first = 16;
        bool found = false;
        for (int32_t k = 0; k < 16; k++) {
            if (!has_mode(k)) continue;
            Text shown;
            {
                const char *const mode = ((const char *(__fastcall *)(int32_t))0xbb40e0)(k);
                const Text called(mode ? wide_text(mode) : no_wide_text());
                option_text(shown, called);
            }
            list.set(row, shown);
            if (first == 16) first = k;
            if (*(const int32_t *)(tracked + 0x38c) == k) {
                list.select((uint32_t)row);
                found = true;
            }
            row++;
        }
        if (!found) {
            list.select(0);
            call<void, int32_t>(0x5b7270, tracked, first);
        }
        page.sized_at(0xf8, 5.0f, true);
        page.below(0xf8);
    }
    if (can(1)) {
        control(0xfc) = new_tick_box();
        page.sized_at(0xfc, 5.0f);
        page.after = (float)(page.width(control(0xfc)) + 5.0f);
        page.label(0x104);
        page.says(0x104, 0xf3945c);      // BlockSection
        page.sized_at(0x104, page.after);
        page.below(0x104);
    }
    if (can(2) && tracked) {
        page.label(0x108);
        page.says(0x108, 0xf3944c);      // LiftChainSpeed
        page.sized_at(0x108, 5.0f);
        control(0x10c) = new_slider();
        const bool any = ((const uint8_t *(__cdecl *)())0x40e4c0)()[0x14];   // (any speed at all, for testing)
        const float step = *(const float *)(track + 0xf8);
        if (any) call<void, float, float, float>(0x6a82d0, control(0x10c), 1.0f, 1000.0f, step);
        else call<void, float, float, float>(0x6a82d0, control(0x10c), *(const float *)(track + 0xf0), *(const float *)(track + 0xf4), step);
        written_as(control(0x10c), 0x1f000, 0xb000);
        page.sets(0x10c, 0x110, *(const float *)(tracked + 0x398));
        page.beside(0x10c, 0x108);
        page.below(0x108);
    }
    if (can(3) && tracked) {
        page.label(0x12c);
        page.says(0x12c, 0xf3943c);      // LaunchSpeed
        page.sized_at(0x12c, 5.0f);
        control(0x130) = new_slider();   // (how far it goes is set below, by 0x543B00 and those after it)
        written_as(control(0x130), 0x1f000, 0xb000);
        page.beside(0x130, 0x12c);
        page.below(0x12c);
    }
    if (can(4) && tracked) {
        page.label(0x138);
        page.says(0x138, 0xf33780);      // Speed
        page.sized_at(0x138, 5.0f);
        page.after = (float)((long double)control(0x138)->right + 10.0f);
        control(0x13c) = new_slider();
        const float *const speeds = (const float *)(track + 0x80);   // (the slowest, the fastest, the step)
        call<void, float, float, float>(0x6a82d0, control(0x13c), speeds[0], speeds[1], speeds[2]);
        written_as(control(0x13c), 0x1f000, 0xb000);
        page.sets(0x13c, 0x140, *(const float *)(tracked + 0x3a4));
        const float left = page.after, at = page.y;
        Rows::put(control(0x13c), self, {left, at, left + 130.0f, (float)(page.height(control(0x138)) + at)});
        page.below(0x138);
    }
    if (can(5) && tracked) {
        page.label(0x150);
        page.says(0x150, 0xf383c0);      // NumCircuits
        page.sized_at(0x150, 5.0f);
        const int32_t *const limits = *(const int32_t **)(ride + 0x294);
        const int32_t low = limits[3] < 1 ? 1 : limits[3];
        const int32_t high = limits[4] < 0 ? 100 : limits[4] < 1 ? 1 : limits[4];
        page.circuits(low, high);
        word(0x158) = *(const uint32_t *)(ride + 0x280);
        sets_whole(control(0x154), &word(0x158));
        page.circuits_placed();
    }
    if (can(6)) {
        control(0x114) = new_tick_box();
        page.sized_at(0x114, 5.0f);
        page.after = (float)(page.width(control(0x114)) + 5.0f);
        page.label(0x11c);
        page.says(0x11c, 0xf3941c);      // SyncStations
        page.sized_at(0x11c, page.after);
        set_tooltip(control(0x114), 0xf393f4);
        set_tooltip(control(0x11c), 0xf393f4);
    }

    // ---- the column on the right, past the sliders if they come that far
    volatile float edge = word(0xf0) ? 240.0f : 5.0f;
    page.y = top;
    for (uint32_t at : kSpeeds) {
        const Window *const slider = control(at);
        if (slider && slider->right > edge) edge = slider->right + 1.0f;
    }
    if (can(7)) {
        page.says(0x15c, 0xf393ec);      // WaitFor
        page.sized_at(0x15c, edge);
        page.after = (float)(page.width(control(0x15c)) + edge + 7.0f);
        const bool only_full = track && call<const int8_t *>(0xbb3e70, call<void *>(0xbb4280, (void *)track))[0x30] < 0;
        Entries loads(control(0x160));
        loads.count(only_full ? 1 : 5);
        page.entry(loads, 0, 0xf393e0);  // FullLoad, 3_4Load, 1_2Load, 1_4Load, AnyLoad
        for (int32_t k = 1; k < 5 && !only_full; k++) page.entry(loads, k, 0xf393e0 - 8 * (uint32_t)k);
        loads.select(*(const uint32_t *)(ride + 0x290));
        page.sized_at(0x160, page.after, true);
        page.below(0x15c);
    }
    float shortest = 0.0f, longest = 0.0f;   // (the rows of the two waits; the game leaves them unset for a ride with neither)
    if (can(8)) {
        page.wait(0x164, *(const int32_t *)(ride + 0x284), 0xf383b4, edge, ride, 0x284);   // MinWaitTime
        shortest = page.y;
        page.below(0x16c);
    }
    if (can(9)) {
        page.wait(0x178, *(const int32_t *)(ride + 0x288), 0xf383a8, edge, ride, 0x288);   // MaxWaitTime
        longest = page.y;
        page.below(0x180);
    }
    if (can(13)) {
        page.wait(0x18c, *(const int32_t *)(ride + 0x28c), 0xf393ac, edge, ride, 0x28c);   // DepartureInterval
        page.place(control(0x198), page.after);
        page.below(0x198);
    }
    if (can(10)) {
        control(0x120) = new_tick_box();
        page.sized_at(0x120, edge);
        page.after = (float)(page.width(control(0x120)) + edge);
        page.label(0x128);
        page.says(0x128, 0xf39394, false);   // LeaveIfAnotherArrives
        page.sized_at(0x128, page.after);
        page.below(0x120);
        set_tooltip(control(0x120), 0xf39364);
        set_tooltip(control(0x128), 0xf39364);
    }
    if (control(0x170) && control(0x184)) {   // the two waits' sliders, one above the other past the longer label
        const float a = control(0x180)->right, b = control(0x16c)->right;
        page.after = (a >= b ? a : b) + 10.0f;
        const float below_labels = page.y;
        page.y = shortest;
        page.place(control(0x170), page.after);
        page.y = longest;
        page.place(control(0x184), page.after);
        page.y = below_labels;
    }
    if (can(11)) {                       // little friction: the track's less than the usual
        word(0x148) = *(const float *)(tracked + 0x6c0) < 0.9f;
        set_flag(control(0x144), &word(0x148), 1);
        page.sized_at(0x144, edge);
        page.after = (float)(page.width(control(0x144)) + edge + 2.0f);
        page.sized_at(0x14c, page.after);
        set_tooltip(control(0x144), 0xf39344);
        set_tooltip(control(0x14c), 0xf39344);
        page.below(0x14c);
    }
    if (can(5) && other) {
        page.label(0x150);
        page.says(0x150, 0xf383c0, false);   // NumCircuits
        page.sized_at(0x150, 5.0f);
        int32_t low = call<int32_t>(0x4a8a00, other);
        if (low < 1) low = 1;
        int32_t high = call<int32_t>(0x4a8990, other);
        if (high > 10) high = 10;
        if (high < low) high = low;
        page.circuits(low, high);
        sets_whole(control(0x154), other + 0x400);
        page.circuits_placed();
    }
    if (can(12)) {                       // how well its staff are trained
        page.label(0x1a0);
        page.says(0x1a0, 0xf39334, false);   // TrainingLabel
        page.sized_at(0x1a0, 5.0f);
        page.after = (float)(page.width(control(0x1a0)) + 12.0f);
        Window *const bar = made(0x110, 0x6a3540, 0u, 0u);
        control(0x1a4) = bar;
        const auto colour = [](float r, float g, float b) {
            uint32_t packed;
            call<void, float, float, float, float>(0x402c40, &packed, r, g, b, 1.0f);
            return packed;
        };
        bar->at(0x108) = colour(0.0f, 1.0f, 0.0f);
        control(0x1a4)->at(0x104) = colour(0.75f, 0.75f, 0.75f);
        const int32_t most = call<int32_t>(0x4a94b0, other);
        call<void, int32_t, int32_t>(0x6a2bb0, control(0x1a4), 0, most);
        word(0x1ac) = 0;
        call<void, void *>(0x6a3140, control(0x1a4), &word(0x1ac));
        const auto right_of_label = [&page, &control, self](Window *w, float wide) {
            const float left = page.after, at = page.y;
            Rows::put(w, self, {left, at, left + wide, (float)(page.height(control(0x1a0)) + at)});
        };
        right_of_label(control(0x1a4), 100.0f);
        page.after = (float)(page.width(control(0x1a4)) + page.after + 7.0f);
        Window *const train = made(0x144, 0x544250, other);
        control(0x1a8) = train;
        right_of_label(train, 30.0f);
    }

    // ---- as wide as all that is in it
    float room[4];
    const float wide = call<const float *, float *, uint32_t>(0x6adcc0, self, room, 0)[0];
    const float left = self->left, at = self->top;
    Dialog::resize(self, {left, at, (float)((long double)wide + left + 30.0f), (float)(page.height(self) + at)});
    call<void>(0x543b00, self);
    call<void>(0x543b40, self);
    call<void>(0x543b90, self);
    call<void>(0x543be0, self);
    call<void>(0x543d80, self);
    const auto now_set = [&](uint32_t box, uint32_t field) {
        if (!control(box)) return;
        const uint8_t *const of = *(const uint8_t **)&word(0xf0);
        if (!of) return;
        word(box + 4) = of[field];
        set_flag(control(box), &word(box + 4), 1);
    };
    now_set(0x114, 0x3a8);
    now_set(0x120, 0x3a9);
    if (word(0x1a0)) word(0x1ac) = call<uint32_t>(0x4a8af0, other) + 1;
    call<void, uint32_t>(0x544cf0, self, 1);
    *(uint32_t *)0x10eeab0 = 6;
    return self;
}
static const uint8_t ride_op_dialog_original[] = {0x6a, 0xff, 0x68, 0x6d, 0xd2, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("RideOpModeDialog::Build", 0x544e00, ride_op_dialog_original, &ride_op_dialog_build, &g_ride_op_dialogs);

// ---- AttractionDialog::BuildIcons(this, scope, name, extra, attraction, kept) (0x4D9EF0): an attraction's window --------------
// thiscall, ret 0x14, gives this: its constructor. Along the top a row of picture buttons, those the attraction has a use for,
// each put where the one before it ended; under them its name (and its pool complex's), then as wide as what is in it.
namespace {
// a reference to an object, in its list of those that point at it
struct Reference {
    uint32_t calls;
    uint8_t *handle;
    uint32_t next, before;               // (+8: its place in the list at the handle's +0x20)
    Reference *owner;
};
void __fastcall refer_to(Reference *ref, void *object) {
    ref->calls = 0xf26ae0;
    ref->owner = ref;
    ref->handle = call<uint8_t *>(0x805700, object);
    uint32_t *const list = *(uint32_t **)(ref->handle + 0x20);
    const uint32_t place = (uint32_t)(uintptr_t)&ref->next;
    ref->next = list[0];
    ((uint32_t *)(uintptr_t)list[0])[1] = place;
    ref->before = (uint32_t)(uintptr_t)list;
    list[0] = place;
}
// the attraction's shown part: its constructor is given such a reference itself, not a pointer to one, and the reference is in a
// list by its own address, so it is made right among the arguments
Window *new_shown(void *attraction) {
    void *const p = memory(0x12c);
    if (!p) return nullptr;
    void *made;
    __asm__ volatile(
        "pushl $0x10\n\t"
        "subl $0x14, %%esp\n\t"
        "movl %%esp, %%ecx\n\t"
        "movl %[of], %%edx\n\t"
        "call *%[refer]\n\t"
        "pushl $1\n\t"
        "pushl $0\n\t"
        "pushl $0\n\t"
        "movl %[self], %%ecx\n\t"
        "movl $0x4d60a0, %%eax\n\t"
        "call *%%eax\n\t"
        : "=a"(made)
        : [of] "S"(attraction), [self] "D"(p), [refer] "b"(&refer_to)
        : "ecx", "edx", "memory", "cc");
    return (Window *)made;
}
const uint32_t kThings = 0x12f4c04, kCommon = 0x1303cfc;   // (two of the game's tables of texts and pictures)
struct IconRow : Dialog {
    volatile float x;                    // (where the next one goes)
    Window *button(uint32_t name) const { return new_named_in(self, 0x12f4efc, 0x13c, name, 0x67be80, 0x11u, 0x100u); }
    void tip(uint32_t w, uint32_t name, uint32_t table = kThings) const {
        const NamedText text(name, 0x4040f0, table);
        call<void, const uint32_t *>(0xbd14e0, (uint8_t *)at(w) + 0x9c, text.found);
    }
    void sizes(uint32_t w) const {       // (larger under the mouse, by 1.4615, and as much smaller otherwise)
        call<void, uint32_t>(0x67a8c0, at(w), 0x3fbb13b1);
        call<void, uint32_t>(0x67a8a0, at(w), 0x3f2f286c);
        call<void, uint32_t>(0x67a7a0, at(w), 1);
    }
    void sound(uint32_t w) const { call<void, uint32_t, uint32_t>(0x67b800, at(w), game(0x13038dc), 1); }
    // its picture: one the game keeps a reference to, or one by name
    void pictured(uint32_t w, uint32_t ref, uint32_t how = 1) const {
        sizes(w);
        call<void, uint32_t, uint32_t>(0x67b4b0, at(w), ref, how);
        sound(w);
    }
    void pictured_by_name(uint32_t w, uint32_t name, uint32_t table) const {
        sizes(w);
        picture_named(w, name, table);
        sound(w);
    }
    void picture_named(uint32_t w, uint32_t name, uint32_t table) const {
        const NamedText ref(name, 0x41cb90, table);
        call<void, const uint32_t *, uint32_t>(0x67b4b0, at(w), ref.found, 1);
    }
    void put_at(uint32_t which, float left) const {
        Window *const w = at(which);
        Rows::put(w, self, {left, 8.0f, (float)((long double)w->right - w->left + left), (float)((long double)w->bottom - w->top + 8.0f)});
    }
    void put(uint32_t w, float step = 36.0f) {
        put_at(w, x);
        x = x + step;
    }
};
// a kept text made the same as another
void same_text(TextBlock *&held, const Text *as) {
    if (as->block == held) return;
    let_go(held);
    held = as->shared();
}
float further(float a, float b) { return a < b ? b : a; }
}   // namespace
static volatile long g_attraction_dialogs;
static Window *__fastcall attraction_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t extra, uint8_t *attraction, uint32_t kept) {
    g_attraction_dialogs++;
    const uint32_t own = 0x12f4efc;
    IconRow icons;
    icons.self = self;
    const auto word = [self](uint32_t at) -> uint32_t & { return self->at(at); };
    const auto control = [&icons](uint32_t at) -> Window *& { return icons.at(at); };
    const auto text = [self](uint32_t at) -> TextBlock *& { return *(TextBlock **)&self->at(at); };
    const auto part = [self](uint32_t at) { return *(uint8_t **)&self->at(at); };
    with_full_name(own, scope, name, [self, extra](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *, uint32_t>(0x63b780, self, in, full, extra);
    });
    void *const listener = &word(0xe0);
    word(0xd8) = 0xf3391c;
    word(0xdc) = 0xf33924;
    call<void, Window *>(0x6af6c0, listener, self);
    word(0) = 0xf33d80;
    word(4) = 0xf33d6c;
    word(0xd8) = 0xf33d64;
    word(0xdc) = 0xf33d5c;
    word(0xe0) = 0xf33d30;
    word(0x104) = 0;
    text(0x108) = no_wide_text();
    text(0x10c) = no_wide_text();
    word(0x110) = kept;
    word(0x114) = (uint32_t)(uintptr_t)attraction;
    // what it is: one with ways in and out, one with a track, a pool complex, a stall
    const uint32_t kinds[4] = {0x12f51b4, 0x12f5544, 0x13cde74, 0x12f5494};
    for (uint32_t k = 0; k < 4; k++) word(0x118 + 4 * k) = (uint32_t)(uintptr_t)as_kind(attraction, kinds[k]);

    // ---- the controls
    const auto name_box = [self](uint32_t called) { return new_named_in(self, own, 0x220, called, 0x6846f0, game(0xf516dc), 0x50u); };
    control(0x128) = new_shown(part(0x114));
    control(0x12c) = new_named_in(self, own, 0x134, 0xf34420, 0xa04da0, 0u);
    *(uint8_t *)&word(0x130) = 0;
    control(0x134) = icons.button(0xf34408);     // ToggleSelectSavedArea
    control(0x138) = icons.button(0xf343f8);     // ClearSavedArea
    control(0x13c) = icons.button(0xf3130c);     // Camera
    control(0x140) = icons.button(0xf343f0);     // Delete
    control(0x144) = name_box(0xf2a894);
    word(0x148) = 0;
    text(0x14c) = no_wide_text();
    control(0x150) = part(0x11c) ? new_named_in(self, own, 0x100, 0xf343e0, 0x4d7480, part(0x11c), 0u) : nullptr;
    control(0x154) = nullptr;
    if (part(0x11c) && !call<uint8_t>(0x5a19c0, part(0x11c))) {
        Window *const popup = control(0x150);
        control(0x154) = new_named_in(self, own, 0x164, 0xf343d4, 0x6a2620, popup ? (uint8_t *)popup + 4 : nullptr, 0x203u);
    }
    for (uint32_t at = 0x158; at <= 0x168; at += 4) word(at) = 0;
    control(0x16c) = made(0xd4, 0x69a280, 0x1300358u, 1u);
    control(0x170) = new_named_in(self, own, 0x5a8, 0xf343cc, 0x53bf80, &word(0xdc));
    word(0x174) = word(0x178) = word(0x17c) = 0;
    {
        void *const camera = memory(0x154);      // (named in the scope alone)
        Window *made_camera = nullptr;
        if (camera) {
            const Text called(wide_text(name_at(0xf343c4)));
            Text full;
            const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &called, game(own));
            made_camera = call<Window *, uint32_t, const Text *, uint8_t *>(0x4d6dd0, camera, 0, named, attraction);
        }
        control(0x180) = made_camera;
    }
    control(0x184) = icons.button(0xf343b4);     // QueueLineSign
    word(0x188) = word(0x18c) = word(0x194) = 0;
    listen_once(scope, own, 0x1305d04, 0xe0);
    *(uint8_t *)&word(0x190) = 0;
    if (part(0x118)) part(0x118)[0x2b6] = 1;

    if (uint8_t *const entered = part(0x118)) {  // its ways in and out: a pool's path, or an entrance and an exit that can be moved
        if (((uint8_t(__thiscall *)(void *))(*(void ***)entered)[0x13c / 4])(entered)) {
            control(0x164) = icons.button(0xf343a8);
        } else {
            const auto movable = [&part](uint32_t state) {
                uint8_t *const track = *(uint8_t **)(part(0x118) + 0x294);
                const uint8_t ways = call<const uint8_t *>(0xbb3e70, track)[1];
                return ways <= 1 || *(const uint32_t *)(track + state) != 4;
            };
            if (movable(0x28)) control(0x15c) = icons.button(0xf3067c);
            if (movable(0x2c)) control(0x160) = icons.button(0xf30674);
        }
    }

    // ---- the row of them: delete, what is saved, the fence and its colours
    icons.pictured(0x140, 0x13003e4);
    icons.tip(0x140, 0xf34380);
    icons.put_at(0x140, 20.0f);
    icons.x = 65.0f;
    if (part(0x120)) {
        icons.tip(0x140, 0xf3434c);
        control(0x168) = icons.button(0xf34338);
        icons.pictured_by_name(0x168, 0xf34320, kCommon);
        icons.tip(0x168, 0xf342f0);
        icons.put_at(0x168, 65.0f);
        icons.x = 110.0f;
        control(0x158) = icons.button(0xf342e4);
        call<void, uint32_t>(0xbd14e0, (uint8_t *)control(0x158) + 0x9c, 0x1302428);
    } else if (part(0x11c) && !call<uint8_t>(0x5a19c0, part(0x11c))) {
        control(0x158) = icons.button(0xf342e4);
        icons.tip(0x158, 0xf34280);
        icons.pictured(0x134, 0x1301c9c);
        icons.tip(0x134, 0xf33e74, kCommon);
        icons.put_at(0x134, 65.0f);
        icons.pictured_by_name(0x138, 0xf34260, kCommon);
        icons.tip(0x138, 0xf34240, kCommon);
        icons.put_at(0x138, 101.0f);
        icons.x = 146.0f;
    }
    if (control(0x158)) {
        icons.pictured_by_name(0x158, 0xf342d4, kThings);
        icons.put(0x158, 45.0f);
    }
    if (control(0x154) && game(0x1103b9c)) {
        icons.pictured_by_name(0x154, 0xf342d4, kThings);
        {
            const Text says(wide_text(name_at(0xf342a4)));
            call<void, const Text *>(0x6ae070, control(0x154), &says);
        }
        icons.put(0x154);
    }
    const auto colours = [&](uint32_t called) { return new_named_in(self, own, 0x1bc, called, 0x6452f0, 0u, &word(0xd8), 0u, 0u); };
    if (part(0x118) && control(0x15c)) {
        control(0x174) = icons.button(0xf34234);
        icons.pictured(0x174, 0x1302508);
        icons.tip(0x174, 0xf3420c);
        icons.put(0x174);
        control(0x178) = colours(0xf34200);
        icons.put_at(0x178, icons.x);
        call<void, uint32_t>(0x644e90, control(0x178), 7);
        icons.tip(0x178, 0xf341d4);
        icons.x = icons.x + 36.0f;
    }

    // ---- under it, what shows it and its name, each name heard by the window
    const auto heard = [&](Window *box) {
        void *const p = memory(0x20);
        return (uint32_t)(uintptr_t)(p ? call<void *, Window *, void *>(0x6af710, p, box, listener) : nullptr);
    };
    Rows::put(control(0x128), self, {20.0f, 46.0f, 220.0f, 66.0f});
    same_text(text(0x108), call<const Text *>(0x4c0850, attraction));
    control(0x144)->at(0x124) = (uint32_t)(uintptr_t)&text(0x108);
    word(0x100) = heard(control(0x144));
    Rows::put(control(0x144), self, {20.0f, 74.0f, 200.0f, 94.0f});
    if (part(0x120)) {
        control(0x148) = name_box(0xf341c4);
        same_text(text(0x10c), call<const Text *>(0xa89bf0, call<void *>(0xa7c440, part(0x120))));
        control(0x148)->at(0x124) = (uint32_t)(uintptr_t)&text(0x10c);
        word(0x104) = heard(control(0x148));
        const long double left = (long double)control(0x144)->right + 10.0f;
        Rows::put(control(0x148), self, {(float)left, 74.0f, (float)(left + 180.0f), 94.0f});
    }
    if (part(0x118)) {                           // its music: a sign half way down the name, and the list past it
        Window *const beside = control(0x144), *const sign = control(0x16c);
        const long double sign_tall = (long double)sign->bottom - sign->top;
        const float top = (float)(((long double)beside->bottom - beside->top - sign_tall) * 0.5f + beside->top);
        const long double left = (long double)beside->right + 10.0f;
        Rows::put(sign, self, {(float)left, top, (float)((long double)sign->right - sign->left + left), (float)(sign_tall + top)}, 7);
        const Window *const by = control(0x144);
        const float tall = by->bottom - by->top, list_top = by->top;
        const long double list_left = (long double)control(0x16c)->right + 5.0f;
        Rows::put(control(0x170), self, {(float)list_left, list_top, (float)(list_left + 180.0f), tall + list_top});
    }

    // ---- the rest of the row
    if (control(0x164)) {
        icons.pictured(0x164, 0x130263c);
        icons.tip(0x164, 0xf3419c);
        icons.put(0x164);
    }
    if (control(0x15c)) {
        icons.pictured_by_name(0x15c, 0xf34180, kThings);
        icons.tip(0x15c, 0xf34154);
        icons.put(0x15c);
    }
    if (control(0x160)) {
        icons.pictured_by_name(0x160, 0xf3413c, kThings);
        icons.tip(0x160, 0xf34114);
        icons.put_at(0x160, icons.x);
        icons.x = icons.x + (part(0x118) ? 36.0f : 45.0f);   // (always the first: there is only an exit with that part)
    }
    if (part(0x118) && control(0x15c)) {
        icons.pictured_by_name(0x184, 0xf340f0, kCommon);
        icons.tip(0x184, 0xf340c8);
        icons.put(0x184, 45.0f);
    }
    *(uint32_t *)0x10eeab0 = 0;
    icons.pictured_by_name(0x13c, 0xf340b4, kCommon);
    icons.tip(0x13c, 0xf34088);
    icons.put(0x13c);
    if (part(0x118)) {
        icons.sizes(0x180);
        {
            const NamedText pressed(0xf34074, 0x41cb90, kCommon);
            call<void, const uint32_t *>(0x67b4c0, control(0x180), pressed.found);
        }
        icons.picture_named(0x180, 0xf34060, kCommon);
        icons.sound(0x180);
        icons.put(0x180);
    }
    if (part(0x124)) {
        control(0x18c) = colours(0xf34054);
        icons.put_at(0x18c, icons.x);
        uint8_t *const stall = part(0x124);
        const uint32_t which = ((uint32_t(__thiscall *)(void *))(*(void ***)stall)[0xac / 4])(stall);
        call<void, uint32_t>(0x6455c0, control(0x18c), which);
        icons.tip(0x18c, 0xf3403c);
        icons.x = icons.x + 36.0f;
    }
    if (as_kind(part(0x114), 0x12f5494) || call<uint32_t>(0x4d64b0, part(0x114))) {   // (what can break down)
        control(0x188) = icons.button(0xf3402c);
        icons.pictured(0x188, 0x12f8f64, 0);
        icons.tip(0x188, 0xf34004);
        icons.put(0x188);
    }
    if (game(0x1103b9c)) {
        control(0x194) = made(0x13c, 0x67be80, 0x11u, 0x100u);
        call<void, const char *>(0x67bb20, control(0x194), name_at(0xf34000));
        const long double left = (long double)icons.x - 36.0f;
        Rows::put(control(0x194), self, {(float)left, 44.0f, (float)(left + 36.0f), 80.0f});
    }
    call<void, uint32_t>(0x4d9b10, self, 1);

    // ---- as wide as the furthest of it
    float most = further(control(0x170)->right, control(0x128)->right);
    most = further(icons.x, most);
    if (part(0x120)) most = further(control(0x148)->right, most);
    const float left = self->left, top = self->top;
    Dialog::resize(self, {left, top, (float)((long double)most + left + 30.0f), (float)((long double)self->bottom - self->top + top)});
    return self;
}
static const uint8_t attraction_dialog_original[] = {0x6a, 0xff, 0x68, 0x84, 0x56, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AttractionDialog::BuildIcons", 0x4d9ef0, attraction_dialog_original, &attraction_dialog_build, &g_attraction_dialogs);
