// A window with a ride chosen in the list of them, and the one that a laser's colours are set in.
#include "window_build.h"

namespace {

volatile long g_repeats_zzzf;

Window *&part(Window *self, uint32_t at) { return *(Window **)&self->at(at); }
void add(Window *self, uint32_t at) { call<void, uint32_t, Window *>(0x6b1330, part(self, at), 6, self); }
template <class... A> Window *made(uint32_t size, uint32_t maker, A... a) {
    void *const p = memory(size);
    return p ? call<Window *, A...>(maker, p, a...) : nullptr;
}
template <class R = uint32_t> R of(uint32_t function, const void *thing) { return ((R(__fastcall *)(const void *))(uintptr_t)function)(thing); }
template <class... A> void print(char *to, uint32_t form, A... a) { ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(to, name_at(form), a...); }

// ---- 0x554a30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Ware : uint32_t { STAND = 1, SCENERY = 3, RIDE = 4, FLAT_RIDE = 5 };
const uint8_t *scenery_kind(const uint8_t *ware) { return of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, of<void *>(0x4a1840, ware))); }
struct Sizes { uint32_t unknown[4]; int32_t wide, deep; };
const Sizes *ware_known(const uint8_t *ware, uint32_t &sort) {   // its sort, and how large it is when it is one that stands on squares
    const auto one = [](const void *all, bool is_first, uint32_t other) { return *(const Sizes *const *)((const uint8_t *)all + (is_first ? 0 : other)); };
    switch (*(const uint32_t *)(ware + 0xbc)) {
    case STAND: {
        const auto its = [ware] { return of<void *>(0x4a1800, ware); };
        sort = *of<const uint8_t *>(0xbb3e70, of<void *>(0xbb5130, its()));
        void *const all = its();
        return one(all, of<uint8_t>(0xbb5120, all) != 0, 0x18);
    }
    case SCENERY: sort = *scenery_kind(ware); break;
    case RIDE: {
        const auto its = [ware] { return of<void *>(0x4a1880, ware); };
        sort = *of<const uint8_t *>(0xbb5160, its());
        void *const all = its();
        return one(all, of<const uint8_t *>(0xbb5160, all)[1] <= 1, 0x28);
    }
    case FLAT_RIDE: {
        const auto its = [ware] { return of<void *>(0x4a18b0, ware); };
        sort = *of<const uint8_t *>(0xbb5190, its());
        void *const all = its();
        return one(all, of<uint8_t>(0xbb5180, all) != 0, 8);
    }
    }
    return nullptr;
}
Window *__thiscall chosen_window(Window *self, EditorScope *scope, Text *name, uint8_t *ware, uint32_t passed_on) {
    g_repeats_zzzf++;
    const uint32_t own_scope = 0x12f530c;
    with_full_name(own_scope, scope, name, [&](const EditorScope *in, const Text *full) { call<void, const EditorScope *, const Text *, uint8_t *, uint32_t>(0x675be0, self, in, full, ware, passed_on); });
    uint8_t *park = *(uint8_t **)0x1305dd8;
    if (!park) park = ((uint8_t * (__cdecl *)())0x6c1da0)();
    call<void, uint8_t *>(0x483db0, &self->at(0x158), park ? park + 0x40 : nullptr);
    self->at(0) = 0xf39e90, self->at(4) = 0xf39e78, self->at(0x108) = 0xf39e74, self->at(0x118) = 0xf39e6c, self->at(0x158) = 0xf39e68;
    part(self, 0x168) = new_named_in(self, own_scope, 0x13c, 0xf3a044, 0x67be80, 0x14u, 1u);
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;

    const int32_t theme = call<int32_t, const uint8_t *>(0x883140, ((void *(__cdecl *)())0x8839b0)(), ware + 0xb4);
    self->at(0x14c) = theme < 0 ? 0 : theme;
    const Sizes *const sizes = ware_known(ware, self->at(0x150));
    call<void, uint32_t, uint32_t>(0x67b800, part(self, 0x168), game(0x13056b8), 0);
    char said[0x20];
    if (*(const uint32_t *)(ware + 0xbc) == SCENERY && !(*(const uint32_t *)(scenery_kind(ware) + 0x30) & 0x400)) {
        set_tooltip(part(self, 0x168), 0xf3a020);
        const int32_t many = of<int32_t>(0x66d100, ware);
        if (many > 0) add(self, 0x168);
        print(said, 0xf28e5c, many);
        const Text number(wide_text(said)), what(wide_text(name_at(0xf3a014)));
        const NamedText form(0xf39fec);
        const Text words(wide_or_none(form.chars()));
        Text whole;
        const Text *const its = ((const Text *(__fastcall *)(Text *, const Text *, const Text *, const Text *))0xcd25c0)(&whole, &words, &what, &number);
        call<void, const Text *>(0x41bea0, part(self, 0x148), its);
    } else if (sizes) {
        print(said, 0xf39fe4, sizes->wide, sizes->deep);
        call<void, const char *>(0x4d7e70, part(self, 0x148), said);
    }
    of(0x554130, &self->at(0x158));
    return self;
}

// ---- 0xacb7a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Reference {   // to a thing, kept in a list of all those to it
    uint32_t calls;
    uint8_t *handle;
    struct Link { Link *next, *before; Reference *its; } link;
    void *thing;
    uint8_t is_kept;
};
Window *__thiscall laser_window(Window *self, EditorScope *scope, Text *name, void *laser, Window *view) {
    const uint32_t own_scope = 0x13ce4b0;
    with_full_name(own_scope, scope, name, [&](const EditorScope *in, const Text *full) { call<void, const EditorScope *, const Text *, uint32_t>(0x67dac0, self, in, full, 1); });
    self->at(0xe0) = 0;
    self->at(0) = 0xf93fc8, self->at(4) = 0xf93fb0, self->at(0xdc) = 0xf93f9c, self->at(0xe4) = 0xf93f94;
    Reference &of_laser = *(Reference *)&self->at(0xe8);
    of_laser.link.its = &of_laser;
    of_laser.handle = of<uint8_t *>(0x805700, laser);
    Reference::Link *const head = *(Reference::Link **)(of_laser.handle + 0x20), *const mine = &of_laser.link;
    mine->next = head->next, head->next->before = mine, mine->before = head, head->next = mine;
    of_laser.calls = 0xf93b54, of_laser.thing = laser, of_laser.is_kept = 1;
    part(self, 0x104) = view;

    static const uint32_t COLOURS[] = {0xffcc0000, 0xff00cc00, 0xff0000cc, 0xffb2b2b2};   // (red, green, blue and all of them)
    enum { SLIDERS = 0x118, SET_TO = 0x108 };
    for (uint32_t k = 0; k < 4; k++) part(self, SLIDERS + k * 4) = made(0x110, 0x6a3540, 0u, 0u, 1u, 1u);
    part(self, 0x128) = made(0xd4, 0x6af7e0, 0u, 0u);
    part(self, 0x12c) = made(0xd4, 0x6af7e0, 0u, 0u);
    part(self, 0x130) = made(0xe0, 0xaca850, 0u, 0u, self);
    for (uint32_t k = 0; k < 4; k++) {
        const uint32_t at = SLIDERS + k * 4;
        add(self, at);
        call<void, uint32_t, uint32_t>(0x6a2bb0, part(self, at), 0, 0xff);
        part(self, at)->at(0x104) = 0xff000000;
        part(self, at)->at(0x108) = COLOURS[k];
        call<void, uint32_t *>(0x6a3140, part(self, at), &self->at(SET_TO + k * 4));
    }
    add(self, 0x128), add(self, 0x12c), add(self, 0x130);
    Window *const its_view = part(self, 0x104);
    ((void(__thiscall *)(Window *, uint32_t, uint32_t *))((void *const *)its_view->calls)[0x100 / 4])(its_view, 1, &self->at(0xe4));
    set_help(self, 0xf9410c);

    part(self, 0x13c) = new_named_in(self, own_scope, 0x13c, 0xf94108, 0x67be80, 0x14u, 1u);
    const auto done = [self] { return part(self, 0x13c); };
    call<void, uint32_t>(0x67a7a0, done(), 1);
    call<void, uint32_t, uint32_t>(0x67b4b0, done(), 0x1304f94, 0);
    call<void, uint32_t, uint32_t>(0x67b800, done(), game(0x13038dc), 1);
    set_tooltip(done(), 0xf940f0);
    const Window &its = *done();
    const long double wide = (long double)its.right - its.left, left = 146.0f - wide - 10.0f;
    Rows::put(done(), self, {(float)left, 5.0f, (float)(wide + left), (float)((long double)its.bottom - its.top + 5.0f)});
    of(0xacb270, self);
    return self;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x554a30[] = {0x6a, 0xff, 0x68, 0x5b, 0xe0, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZF::ChosenWindow", 0x554a30, first_0x554a30, (&chosen_window), &g_repeats_zzzf);
static const uint8_t first_0xacb7a0[] = {0x6a, 0xff, 0x68, 0xb6, 0x97, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZF::LaserWindow", 0xacb7a0, first_0xacb7a0, (&laser_window), &g_repeats_zzzf);
