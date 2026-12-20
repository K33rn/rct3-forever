// Hand-written rewrites, batch 9u: more pages of controls, made one by one and laid out from the top down. Tests in
// tools/equiv/tests/hand9u.inc.
#include "window_build.h"
#include <string.h>

// ---- EffectDesigner::Build(this) (0xAED820): the page for one of the park's light effects -----------------------------------
// thiscall, no arguments. Like the laser's page (0xAD1850), with a label on the left and its control on the right for each
// thing the effect has: a picture of it, three numbers that change with time and its colour, whether it scales with how long it
// lasts, how long it lasts, what that costs, its name and the effect itself shown beside them. Every control also goes into the
// page's list of them (+0xE8). The effect is the page's object (+0x108) taken as one: looked up once and kept there.
namespace {
struct EffectPage {
    Window *self;
    volatile float y, foot;              // (where the next row goes, and where this one's label ends; floats, as the game keeps them)
    uint32_t &word(uint32_t at) { return self->at(at); }
    // the object as an effect: the class info's entry for the class number (a game global) gives where in it that part is
    uint8_t *effect() {
        uint8_t *const holder = (uint8_t *)(uintptr_t)word(0x108);
        if (!holder[0xd4]) {
            uint8_t *found = nullptr;
            uint8_t *const object = *(uint8_t **)(*(uint8_t **)(holder + 0xc0) + 0xc);
            if (object) {
                const uint8_t *const info = ((const uint8_t *(__thiscall *)(void *))(*(void ***)object)[1])(object);
                const int32_t number = (int32_t)game(0x13ce628);
                if (info && number < *(const int32_t *)(info + 0x18)) {
                    const uint8_t *const entry = (*(const uint8_t *const **)(info + 0x14))[number];
                    if (entry) found = object + *(const uint32_t *)(entry + 0x10);
                }
            }
            *(uint8_t **)(holder + 0xd0) = found;
            holder[0xd4] = 1;
        }
        return *(uint8_t **)(holder + 0xd0);
    }
    void keep(Window *w) {               // (at the list's end)
        struct Place {
            void *list, *at, *end;
        };
        uint8_t *const list = (uint8_t *)self + 0xe8;
        uint32_t made[8];
        call<void, void *, Place, Window *>(0xacd810, list, made, Place{list, list + 0xc, list + 0xc}, w);
    }
    void put(Window *w, const Rect &where) {
        Rows::put(w, self, where);
        keep(w);
    }
    void below(const Window *w, float gap) { y = (float)((long double)w->bottom - w->top + y + gap); }
    // a row's label, its words given to it directly
    Window *label(uint32_t name, float tall, float lower = 0.0f, bool sets_foot = true) {
        void *const p = memory(0x118);
        Window *const w = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x210) : nullptr;
        {
            const NamedText ref(name);
            const Text text(wide_or_none(ref.chars()));
            TextBlock *&held = *(TextBlock **)((uint8_t *)w + 0x114);
            if (text.block != held) {
                let_go(held);
                held = text.shared();
            }
        }
        const long double top = (long double)y + lower;
        const float bottom = (float)(top + tall);
        if (sets_foot) foot = bottom;
        put(w, {15.0f, (float)top, 195.0f, bottom});
        return w;
    }
    // the control on the right of a label's row, as wide as the page
    void wide_row(Window *w, float gap) {
        Rows::put(w, self, {200.0f, y, 456.0f, foot});
        call<void>(0xac8900, w);
        keep(w);
        below(w, gap);
    }
    // a number of the effect's that can change with time: the part that draws it, and what holds both
    void graph_row(uint32_t label_name, uint32_t number) {
        label(label_name, 16.0f);
        Window *w = nullptr;
        if (void *const p = memory(0x108)) {
            void *const q = memory(0x124);
            Window *const drawn = q ? call<Window *, uint32_t, uint32_t, int32_t>(0xac9a00, q, 0, 0, -1) : nullptr;
            void *const value = call<void *>(number, effect());
            w = call<Window *, uint32_t, const Text *, void *, Window *, void *>(0xac8300, p, 0, nullptr, value, drawn, (uint8_t *)self + 0xd4);
        }
        wide_row(w, 3.0f);
    }
};
int32_t rounded_as_set(long double value) {   // (the processor's own rounding, to 64 bits, the low half kept)
    int64_t whole;
    __asm__("fistpll %0" : "=m"(whole) : "t"(value) : "st");
    return (int32_t)whole;
}
}   // namespace
static volatile long g_effect_designers;
static void __fastcall effect_designer_build(Window *self) {
    g_effect_designers++;
    EffectPage page = {self, 0.0f, 0.0f};
    const auto word = [self](uint32_t at) -> uint32_t & { return self->at(at); };
    call<void>(0xaecb60, self);

    // the picture of it
    Window *const view = (Window *)memory(0xdc);
    if (view) {
        call<void, uint32_t, uint32_t>(0x6af7e0, view, 0, 0);
        view->at(0) = 0xf94208;
        view->at(4) = 0xf941f4;
        view->at(0xd8) = 0;
    }
    Rows::put(view, self, {200.0f, 45.0f, 456.0f, 53.0f});
    view->at(0xd4) = *(const uint32_t *)(page.effect() + 0x40);
    page.keep(view);
    word(0x120) = (uint32_t)(uintptr_t)view;
    page.y = (float)((long double)view->bottom - view->top + 48.0f);

    page.graph_row(0xf950c0, 0xae8c80);
    page.graph_row(0xf96458, 0xae8ce0);
    page.graph_row(0xf9643c, 0xae8d40);

    // its colour: named for the scope it is in
    page.label(0xf9507c, 16.0f);
    {
        Window *const w = (Window *)memory(0x108);
        if (w) {
            void *const q = memory(0x124);
            Window *const drawn = q ? call<Window *, uint32_t, uint32_t, int32_t>(0xac94f0, q, 0, 0, -1) : nullptr;
            void *const colour = call<void *>(0xae8da0, page.effect());
            Text scope;
            const Text *const name = call<const Text *, uint32_t>(0x41c740, &scope, game(0x13ce490));
            call<Window *, uint32_t, const Text *, void *, Window *, void *>(0xac8300, w, game(0x13ce490), name, colour, drawn, (uint8_t *)self + 0xd4);
            w->at(0) = 0xf94328;
            w->at(4) = 0xf94310;
            w->at(0xd4) = 0xf942fc;
        }
        page.wide_row(w, 10.0f);
    }
    const float box_top = page.y;

    // whether it scales with how long it lasts
    {
        Window *const scale = new_tick_box();
        set_label(scale, 0xf9500c);
        const float top = page.y;
        Rows::put(scale, self, {15.0f, top, 340.0f, (float)((long double)top + 18.0f)});
        word(0x114) = *(call<const uint8_t *>(0xae8da0, page.effect()) + 0x50);
        set_flag(scale, &word(0x114), 1);
        word(0x110) = (uint32_t)(uintptr_t)scale;
        page.keep(scale);
        page.below(scale, 3.0f);
    }

    // how long it lasts
    {
        page.label(0xf94f34, 14.0f);
        void *const p = memory(0x10c);
        Window *const w = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6a8d00, p, 0, 0, 0x5010) : nullptr;
        call<void, float, float, float>(0x6a82d0, w, 0.01f, 600.0f, 1.0f);
        call<void, uint32_t, uint32_t>(0x6a7920, w, 2, 1);
        Rows::put(w, self, {200.0f, page.y, 340.0f, page.foot});
        call<void, void *>(0x6a8300, w, page.effect() + 0x40);
        page.keep(w);
        word(0x10c) = (uint32_t)(uintptr_t)w;
        page.below(w, 3.0f);
    }

    // what it costs: by the second, as long as it lasts
    {
        Window *const cost_label = page.label(0xf94f20, 14.0f, 3.0f, false);
        if (!game(0x1305dd8)) ((void(__cdecl *)())0x6c1da0)();
        uint8_t *const effect = page.effect();
        const float lasts = *(const float *)(page.effect() + 0x40);
        struct Calls {
            void *calls0[9];
            long double(__thiscall *cost)(void *);   // +0x24
        };
        const int32_t whole = rounded_as_set((*(const Calls **)effect)->cost(effect) * lasts);
        TextBlock *&cost = *(TextBlock **)&word(0x12c);
        {
            Text money;
            const Text *const got = ((const Text *(__fastcall *)(Text *, int32_t, uint32_t))0x6be770)(&money, whole, 0);
            if (got->block != cost) {
                let_go(cost);
                cost = got->shared();
            }
        }
        void *const p = memory(0x118);
        Window *const shown = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab730, p, 0, 0, 0x210) : nullptr;
        shown->at(0x114) = (uint32_t)(uintptr_t)&cost;   // (it shows whatever is written there)
        const float top = page.y;
        page.put(shown, {200.0f, top, 340.0f, (float)((long double)top + 18.0f)});
        page.below(cost_label, 3.0f);
    }

    // its name, typed in
    {
        page.label(0xf94e8c, 14.0f, 3.0f, false);
        void *const p = memory(0x220);
        Window *const name = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x6846f0, p, 0, 0, game(0xf516dc), 0) : nullptr;
        const float top = page.y;
        Rows::put(name, self, {200.0f, top, 340.0f, (float)((long double)top + 18.0f)});
        name->at(0x124) = (uint32_t)(uintptr_t)(page.effect() + 0x44);
        page.keep(name);
    }

    // the effect itself, shown beside the rows from its colour's down
    {
        void *const p = memory(0x198);
        Window *const shown = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x9ae410, p, 0, 0, 0x80) : nullptr;
        Rows::put(shown, self, {345.0f, box_top, 473.0f, (float)((long double)box_top + 128.0f)});
        call<void, uint32_t>(0x9af040, shown, word(0x108));
        *((uint8_t *)shown + 0x140) = 1;
        ((Window *)(uintptr_t)word(0x120))->at(0xd8) = (uint32_t)(uintptr_t)&shown->at(0x150);
        page.keep(shown);
    }
}
static const uint8_t effect_designer_original[] = {0x6a, 0xff, 0x68, 0x68, 0xd3, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("EffectDesigner::Build", 0xaed820, effect_designer_original, &effect_designer_build, &g_effect_designers);

// ---- DebugMenu::Make(this) (0xC348F0): a debugging window's controls, made as it is ------------------------------------------
// thiscall, no arguments; gives the window. Its frame first (named, at a place and size of its own), then its own calls (a
// table at 0xFB0400) and the part it keeps at +0x13C. The shared debugging state is told none is chosen; then five buttons, each
// with what it tells when pressed (a listener holding the window, the last three with a number for which), two lines of text,
// a box round them and one round a line and the second text, and a box round all of these and the kept part. A button's,
// line's and box's texts are let go after it is put in; a listener is let go too (freed when nothing else holds it).
namespace {
struct Listener {
    const void *const *calls;
    int32_t holders;
    uint8_t *owner;
    int32_t which;                       // (in the bigger kind)
};
void release(Listener *l) {
    if (--l->holders == 0) ((void(__thiscall *)(Listener *, uint32_t))(*(void *const **)l)[0])(l, 1);
}
uint8_t *debug_state() { return ((uint8_t * (__cdecl *)())0xc345e0)(); }
// a button: its text (or the empty one), a part with the same text over it, and its listener
void add_button(uint8_t *self, uint32_t calls, int32_t which, uint32_t name, bool titled) {
    void *const p = memory(0x100);
    void *button = nullptr;
    Listener *held = nullptr;
    TextBlock *on_top = nullptr, *title = nullptr;
    bool top_made = false;
    if (p) {
        Listener *const l = (Listener *)memory(which < 0 ? 0xc : 0x10);
        if (l) {
            l->holders = 0;
            l->calls = (const void *const *)(uintptr_t)calls;
            l->owner = self;
            if (which >= 0) l->which = which;
        }
        held = l;
        l->holders++;
        void *top = nullptr;
        if (void *const q = memory(0xf0)) {
            on_top = wide_text(name_at(name));
            top_made = true;
            top = call<void *, TextBlock **, uint32_t, uint32_t>(0xc661d0, q, &on_top, 0xffffffff, 0);
        }
        if (titled) title = wide_text(name_at(name));
        else call<void, uint32_t>(0xbd05b0, &title, 0);
        button = call<void *, TextBlock **, void *, Listener **, uint32_t, float, float, uint32_t, uint32_t>(0xc6caa0, p, &title, top, &held, titled ? 0x1000 : 0x4000,
                                                                                                             1.0f, 1.0f, 0xffc0c0c0, 0);
    }
    uint8_t *const box = *(uint8_t **)(self + 0x10c);
    ((void(__thiscall *)(void *, void *))(*(void ***)box)[0xbc / 4])(box, button);
    if (p) {
        let_go(title);
        if (top_made) let_go(on_top);
        release(held);
    }
}
void *new_line(uint32_t name) {
    void *const p = memory(0xe0);
    if (!p) return nullptr;
    Text text(wide_text(name_at(name)));
    return call<void *, Text *, uint32_t, uint32_t, uint32_t>(0xc69eb0, p, &text, 0x80, 0, 0);
}
}   // namespace
static volatile long g_debug_menus;
static uint8_t *__fastcall debug_menu_make(uint8_t *self) {
    g_debug_menus++;
    {
        Text name(wide_text(name_at(0xfb09e0)));
        const float at[2] = {0.1f, -0.1f}, size[2] = {0.5f, 0.18f};
        call<void, Text *, uint32_t, const float *, const float *, uint32_t, float, uint32_t, uint32_t, uint32_t>(0xc6c590, self, &name, 0, at, size, 0x2093, 1.0f, 0,
                                                                                                                  0xff202020, 0xffa0a0a0);
    }
    *(uint32_t *)self = 0xfb0400;
    void *const p = memory(0xf0);
    *(void **)(self + 0x13c) = p ? call<void *>(0xc32f60, p) : nullptr;
    uint8_t made[8];
    call<void>(0xc03a50, made);
    const bool there = game(0x13e6a20) != 0;
    made[4] = 0;
    uint8_t *const state = debug_state();
    *(uint32_t *)(state + 0x34) = 0;
    *(uint32_t *)(state + 0x38) = *(const uint32_t *)(made + 4);
    if (!made[4]) call<void>(0xc32e80, state + 0x1c);
    ((void(__thiscall *)(void *))(*(void ***)state)[2])(state);

    add_button(self, 0xfb035c, -1, 0xf49c64, true);
    add_button(self, 0xfb0364, -1, 0xf3d894, true);
    add_button(self, 0xfb036c, 0, 0xfb09d4, false);
    add_button(self, 0xfb036c, 2, 0xfb09c8, false);
    add_button(self, 0xfb036c, 1, 0xfb09c0, false);
    *(void **)(self + 0x134) = new_line(0xfb09a4);
    *(void **)(self + 0x138) = new_line(0xfb0988);
    void *lines = nullptr;
    if (void *const q = memory(0xf0)) {
        Text text(wide_text(name_at(0xfb0974)));
        lines = call<void *, Text *, void *, uint32_t, uint32_t, float, uint32_t>(0xc69ab0, q, &text, *(void **)(self + 0x134), 0x8110, 0, 0.016f, 0xffb0b0b0);
    }
    uint8_t *second = nullptr;
    if (void *const q = memory(0xf0)) {
        Text inner_text;
        void *inner = nullptr;
        if (void *const r = memory(0xc0)) {
            call<void, uint32_t>(0xbd05b0, &inner_text, 0);
            inner = call<void *, Text *, uint32_t, float>(0xc66d30, r, &inner_text, 0xffffffff, 1.0f);
        }
        Text text(wide_text(name_at(0xfb0960)));
        second = call<uint8_t *, Text *, void *, uint32_t, uint32_t, float, uint32_t>(0xc69ab0, q, &text, inner, 0x8010, 0, 0.016f, 0xffb0b0b0);
    }
    ((void(__thiscall *)(void *, void *))(*(void ***)second)[0xbc / 4])(second, *(void **)(self + 0x138));
    void *all = nullptr;
    if (void *const q = memory(0xe0)) {
        Text text(wide_text(name_at(0xfb0954)));
        all = call<void *, Text *, uint32_t, uint32_t>(0xc69f90, q, &text, 0x184, 0);
    }
    call<void, void *, uint32_t, float, uint32_t, uint32_t>(0xc6a040, all, second, 0x20, 0.1f, 0, 1);
    call<void, void *, uint32_t, float, uint32_t, uint32_t>(0xc6a040, all, lines, 0x10, 0.7f, 0, 1);
    *(void **)(self + 0x130) = all;
    call<void, void *, uint32_t, float, uint32_t, uint32_t>(0xc6a040, all, *(void **)(self + 0x13c), 0x10, 0.0f, 1, 1);
    call<void, void *>(0xc69de0, self, *(void **)(self + 0x130));
    if (!there) {
        debug_state();
        debug_state();
    }
    debug_state();
    return self;
}
static const uint8_t debug_menu_original[] = {0x6a, 0xff, 0x68, 0xb3, 0x09, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("DebugMenu::Make", 0xc348f0, debug_menu_original, &debug_menu_make, &g_debug_menus);

// ---- Person::StatusText(this, out) (0x7C8B10): what a guest (or a member of staff) is doing, as words ------------------------
// thiscall; gives the place given. The thing's name (from its part of the class at the game global 0x12F4C64, when it has
// one) is put in brackets (none without it); then by what it is doing (+0x190, with +0x194 saying more for some) one of the game's texts is
// chosen: one held in a game global, a fixed one (the ones written for the editor's tools when the game global 0x1103B9C says
// so), or one written out from a game global with the bracketed name (or the name) in it; for a few the bracketed name goes
// after. For what has no words, the empty text.
namespace {
typedef TextBlock *Held;
Held *joined(Held *out, Held *left, Held *right) { return call<Held *, Held *, Held *>(0x403bb0, left, out, right); }
Held *written(Held *out, uint32_t how, Held *with) { return ((Held * (__fastcall *)(Held *, uint32_t, Held *)) 0x442120)(out, how, with); }
Held held_text(uint32_t at) { return wide_or_none((const uint16_t *)(uintptr_t)game(at)); }
Held fixed_text(uint32_t at) { return wide_text(name_at(at)); }
uint8_t *named_part(uint8_t *self) {
    uint8_t *const object = *(uint8_t **)(*(uint8_t **)(self + 0x1c0) + 0xc);
    if (!object) return nullptr;
    const uint8_t *const info = ((const uint8_t *(__thiscall *)(void *))(*(void ***)object)[1])(object);
    if (!info) return nullptr;
    const int32_t number = (int32_t)game(0x12f4c64);
    if (number >= *(const int32_t *)(info + 0x18)) return nullptr;
    const uint8_t *const entry = (*(const uint8_t *const **)(info + 0x14))[number];
    if (!entry) return nullptr;
    return (uint8_t *)((uintptr_t)object + *(const uint32_t *)(entry + 0x10));   // (as a number: it can come to none)
}
}   // namespace
static volatile long g_status_texts;
static Held *__fastcall status_text(uint8_t *self, void *, Held *out) {
    g_status_texts++;
    Held name = no_wide_text(), bracketed = no_wide_text();
    if (uint8_t *const part = named_part(self)) {
        Held *const own = call<Held *>(0x4c0850, part);
        if (*own != name) {
            let_go(name);
            name = *own;
            name->holders++;
        }
        Held after = fixed_text(0xf26490), before = fixed_text(0xf3a648), first, both;
        Held *const whole = joined(&both, joined(&first, &before, &name), &after);
        if (*whole != bracketed) {
            let_go(bracketed);
            bracketed = *whole;
            bracketed->holders++;
        }
        let_go(both);
        let_go(first);
        let_go(before);
        let_go(after);
    }
    const int32_t doing = *(const int32_t *)(self + 0x190);
    const uint32_t more = *(const uint32_t *)(self + 0x194);
    switch (doing) {
    case 0: *out = held_text(0x12f9474); break;
    case 1: *out = held_text(more == 1 ? 0x12fc01c : 0x12fb42c); break;
    case 2: *out = held_text(0x12fb330); break;
    case 3: *out = held_text(0x12fa824); break;
    case 4: *out = held_text(0x12fea54); break;
    case 5: *out = held_text(0x12ffb9c); break;
    case 7: {
        Held what = no_wide_text();
        if (game(0x1103b9c)) {
            static const uint32_t tools[8] = {0xf71fe4, 0xf71fcc, 0xf71fb8, 0xf71fa4, 0xf71f90, 0xf71f78, 0xf71f64, 0xf71f50};
            if (more <= 7) {
                let_go(what);
                what = fixed_text(tools[more]);
            }
        } else {
            const uint16_t *const words = (const uint16_t *)(uintptr_t)game(0x1303a10);
            let_go(what);
            what = wide_or_none(words);
        }
        joined(out, &what, &bracketed);
        let_go(what);
        break;
    }
    case 8: written(out, game(0x12fc0a8), &bracketed); break;
    case 9: written(out, game(0x12f8690), &bracketed); break;
    case 10: {
        uint32_t how;
        switch (more) {
        case 2: how = 0x12f9538; break;
        case 3: how = 0x12f96a4; break;
        case 4: how = 0x12fa5bc; break;
        case 6:
        case 7: how = 0x1300dc4; break;
        default: how = 0x1303150; break;
        }
        written(out, game(how), &bracketed);
        break;
    }
    case 11: {
        Held mark = fixed_text(0xf28e54), made;
        joined(out, written(&made, game(0x12f95fc), &mark), &name);
        let_go(made);
        let_go(mark);
        break;
    }
    case 0x100: *out = held_text(0x12fd6c0); break;
    case 0x101: *out = held_text(0x130260c); break;
    case 0x103:
        if (game(0x1103b9c)) {
            static const uint32_t tools[8] = {0xf71f3c, 0xf71f2c, 0xf71f18, 0xf71f04, 0xf71ef0, 0xf71edc, 0xf71ec4, 0xf71ea4};
            *out = fixed_text(more <= 7 ? tools[more] : 0xf71e8c);
        } else {
            switch (more) {
            case 3: written(out, game(0x1303a10), &bracketed); break;
            case 4: *out = held_text(0x12fdb74); break;
            case 5: *out = held_text(0x12f8c24); break;
            case 6: *out = held_text(0x12f87fc); break;
            case 7: *out = held_text(0x12fcb0c); break;
            default: *out = held_text(self[0x224] ? 0x12ff9c0 : 0x12f9c70); break;
            }
        }
        break;
    case 0x104:
        if (game(0x1103b9c)) {
            static const uint32_t tools[4] = {0xf71e74, 0xf71e5c, 0xf71e40, 0xf71e30};
            *out = fixed_text(more <= 3 ? tools[more] : 0xf71e14);
        } else {
            *out = held_text(more == 3 ? 0x12f8c24 : 0x12fdf48);
        }
        break;
    case 0x105:
        if (game(0x1103b9c)) *out = fixed_text(more == 0 ? 0xf71dc8 : more == 1 ? 0xf71dd8 : more == 2 ? 0xf71de8 : 0xf71df8);
        else *out = held_text(0x12faae0);
        break;
    case 0x106: {
        uint8_t *const object = *(uint8_t **)(*(uint8_t **)(self + 0x1c0) + 0xc);
        uint8_t *const ride = object ? call<uint8_t *>(0x44c990, object) : nullptr;
        if (!ride) {
            *out = held_text(0x130267c);
            break;
        }
        Held pattern = fixed_text(0xf2e02c), what = held_text(0x12ff598), its;
        uint8_t *const named = ride + 0xb8;
        Held *const it = ((Held * (__thiscall *)(void *, Held *))(*(void ***)named)[0])(named, &its);
        ((void(__fastcall *)(Held *, Held *, Held *, Held *))0xcd25c0)(out, &what, &pattern, it);
        let_go(its);
        let_go(what);
        let_go(pattern);
        break;
    }
    default: *out = fixed_text(0xf264ad); break;
    }
    let_go(bracketed);
    let_go(name);
    return out;
}
static const uint8_t status_text_original[] = {0x6a, 0xff, 0x68, 0x55, 0x7f, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Person::StatusText", 0x7c8b10, status_text_original, &status_text, &g_status_texts);

// ---- QuestionBox::QuestionBox(this, question, owner) (0xC6DDC0): a debugging window asking yes or no ----------------------
// thiscall with two arguments (the question's text, and a counted reference to whom the answer goes, held at +0x100). The
// window is made as a column of parts (its base made with the empty text, its list of parts empty), and in it: a row with
// a picture and the question, a gap, and a row with the two buttons (each with its listener: 1 for yes, 0 for no, and its
// key). Then it is sized to what is in it, put in the middle across and at its height from the top (+0xF4), and handed to
// the windows' keeper (the game global 0x13E6D00).
namespace {
template <class T> T &field(void *p, uint32_t at) { return *(T *)((uint8_t *)p + at); }
void base_part(void *p, uint32_t look) {
    Text none;
    call<void, uint32_t>(0xbd05b0, &none, 0);
    call<void, Text *, uint32_t>(0xc65f20, p, &none, look);
}
void no_parts(uint8_t *list) {
    field<uint32_t>(list, 8) = 0, field<uint32_t>(list, 0x14) = 0, field<uint32_t>(list, 4) = 0;
    field<uint8_t *>(list, 0) = list + 0xc, field<uint8_t *>(list, 0x10) = list, field<uint32_t>(list, 0xc) = 0;
}
// a column (or row) of parts: its base, no parts yet, and how far apart they are (none: left as it is)
uint8_t *new_column(uint32_t size, uint32_t look, uint32_t calls, const uint32_t *apart) {
    uint8_t *const p = (uint8_t *)memory(size);
    if (!p) return nullptr;
    base_part(p, look);
    no_parts(p + 0xb0);
    field<uint32_t>(p, 0xc8) = 0x3d23d70a;   // (0.04)
    field<uint32_t>(p, 0) = calls;
    if (apart) field<uint32_t>(p, 0xd0) = *apart;
    return p;
}
// a framed part round another, with a title, made in the memory given
uint8_t *frame(void *p, Text *title, void *inside, uint32_t dc) {
    call<void, Text *, uint32_t, void *>(0xc69910, p, title, 0, inside);
    field<uint32_t>(p, 0) = 0xfb7ee0;
    field<uint32_t>(p, 0xd0) = 0, field<uint32_t>(p, 0xd4) = 0, field<uint32_t>(p, 0xd8) = 0, field<uint32_t>(p, 0xdc) = dc;
    field<uint32_t>(p, 0xe0) = 0xff202020, field<uint32_t>(p, 0xe4) = 0;
    return (uint8_t *)p;
}
void put_in(void *into, void *part) { ((void(__thiscall *)(void *, void *))(*(void ***)into)[0xbc / 4])(into, part); }
void *new_picture(Text *none, uint32_t colour) {   // (its text the empty one, made into the place given)
    void *const p = memory(0xc0);
    if (!p) return nullptr;
    call<void, uint32_t>(0xbd05b0, none, 0);
    return call<void *, Text *, uint32_t, float>(0xc66d30, p, none, colour, 1.0f);
}
// a button: its listener (which answer), the part with its words over it, and its key; put in the row, then let go
void add_answer(uint8_t *self, void *row, int32_t which, uint32_t words, uint32_t key) {
    void *button = nullptr;
    Listener *held = nullptr;
    Text over, title;
    void *const p = memory(0x100);
    if (p) {
        Listener *const l = (Listener *)memory(0x10);
        if (l) l->holders = 0, l->calls = (const void *const *)(uintptr_t)0xfb75e4, l->owner = self, l->which = which;
        held = l;
        l->holders++;
        void *top = nullptr;
        if (void *const q = memory(0xf0)) {
            over.block = wide_text(name_at(words));
            top = call<void *, Text *, uint32_t, uint32_t>(0xc661d0, q, &over, 0xff000000, 0);
        }
        title.block = wide_text(name_at(key));
        button = call<void *, Text *, void *, Listener **, uint32_t, float, float, uint32_t, uint32_t>(0xc6caa0, p, &title, top, &held, 0, 1.0f, 4.0f, 0xffc0c0c0, 0);
    }
    put_in(row, button);
    if (p) {
        let_go(title.handed_over());
        if (over.block) let_go(over.handed_over());
        release(held);
    }
}
}   // namespace
static volatile long g_question_boxes;
static uint8_t *__fastcall question_box(uint8_t *self, void *, Text *question, uint8_t **owner) {
    g_question_boxes++;
    {
        Text none;
        call<void, uint32_t>(0xbd05b0, &none, 0);
        call<void, Text *, uint32_t>(0xc65f20, self, &none, 0x50);
        no_parts(self + 0xb0);
        field<uint32_t>(self, 0xc8) = 0x3d23d70a;
        field<uint32_t>(self, 0xd0) = 0x3ecccccd, field<uint32_t>(self, 0xd4) = 0x3ecccccd;   // (0.4)
        field<uint32_t>(self, 0xd8) = 0x3f800000, field<uint32_t>(self, 0xdc) = 0;
        field<uint32_t>(self, 0xe0) = 0xff202020, field<uint32_t>(self, 0xe4) = 0;
        field<uint32_t>(self, 0) = 0xfb81b8;
        field<uint32_t>(self, 0xf0) = 0x3e99999a, field<uint32_t>(self, 0xf4) = 0xbe4ccccd;   // (0.3, -0.2)
        self[0xf8] = 0;
    }
    field<uint32_t>(self, 0) = 0xfb9340;
    field<uint8_t *>(self, 0x100) = *owner;
    field<int32_t>(*owner, 4)++;
    static const uint32_t wide = 0x40800000, narrow = 0x40000000;   // (4 and 2 apart)
    uint8_t *const column = new_column(0xe0, 0, 0xfb82a8, &wide);
    uint8_t *const buttons = new_column(0xe0, 0x204, 0xfb82a8, &narrow);
    uint8_t *found = nullptr;
    {
        Text title;
        if (void *const p = memory(0xf0)) {
            title.block = wide_text(name_at(0xfb9338));
            found = frame(p, &title, buttons, 0);
        }
    }
    uint8_t *const question_row = new_column(0xd0, 0, 0xfb7c68, nullptr);
    {
        Text none;
        put_in(question_row, new_picture(&none, 0xff600000));
    }
    {
        uint8_t *framed = nullptr;
        Text inner_title, title;
        if (void *const p = memory(0xf0)) {
            void *inner = nullptr;
            if (void *const q = memory(0xf0)) {
                inner_title.block = wide_text(name_at(0xfb932c));
                inner = call<void *, Text *, uint32_t, uint32_t>(0xc661d0, q, &inner_title, 0xffffffff, 0);
            }
            call<void, uint32_t>(0xbd05b0, &title, 0);
            framed = frame(p, &title, inner, 0x3f800000);
        }
        put_in(question_row, framed);
    }
    put_in(column, question_row);
    {
        void *said = nullptr;
        if (void *const p = memory(0x110)) {
            call<void, Text *, uint32_t, uint32_t>(0xc661d0, p, question, 0xff000000, 0);
            field<uint32_t>(p, 0) = 0xfb77c8;
            field<uint32_t>(p, 0x100) = 0x3f800000;
            said = p;
        }
        put_in(column, said);
    }
    put_in(column, found);
    {
        Text none;
        call<void, void *>(0xc67710, self, new_picture(&none, 0xffa0a0a0));
    }
    call<void, void *>(0xc67710, self, column);
    add_answer(self, buttons, 1, 0xfb9324, 0xf38c68);
    add_answer(self, buttons, 0, 0xfb931c, 0xf38c64);

    // sized to what is in it, in the middle across
    struct Calls {
        void *calls0[0x6c / 4];
        const float *(__thiscall *size)(void *, float *, const float *);   // +0x6C
    };
    const float whole[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    float room[4];
    const float *const got = (*(const Calls **)self)->size(self, room, whole);
    const long double wide_by = (long double)got[2] - got[0], high = (long double)got[3] - got[1];
    const float top = field<float>(self, 0xf4);
    const float left = (float)((1.0L - wide_by) * 0.5L);
    field<float>(self, 0xf0) = left;
    const float where[4] = {left, (float)((long double)field<float>(self, 0xf4) - high), (float)((long double)left + wide_by), top};
    uint8_t *const keeper = (uint8_t *)(uintptr_t)game(0x13e6d00);
    call<void, const float *>(0xbe7450, field<uint8_t *>(keeper, 0x10c) + 0x2c, where);
    uint8_t *const again = (uint8_t *)(uintptr_t)game(0x13e6d00);
    ((void(__thiscall *)(void *, void *))(*(void ***)again)[0xf4 / 4])(again, self);
    return self;
}
static const uint8_t question_box_original[] = {0x6a, 0xff, 0x68, 0xfb, 0x39, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("QuestionBox::QuestionBox", 0xc6ddc0, question_box_original, &question_box, &g_question_boxes);

// ---- MessageBox::MessageBox(this, text, kind) (0xC6CEE0): a debugging window with a message and a button to go on ----------
// thiscall with two arguments (the text, and the kind: 0 a message, 1 a warning, anything else an error). Made like the
// question box: a column with a row (a picture in the kind's colour, and the kind's name framed), the text and a row with
// the button (its listener with 1, its key the empty text). Sized to what is in it (wider when it must be, as it is set to
// be the first time: kept at +0xD0 and +0xD4), put in the middle across and handed to the windows' keeper.
namespace {
float bits(uint32_t b) {
    float f;
    memcpy(&f, &b, 4);
    return f;
}
uint32_t colour_of(float r, float g, float b) {
    uint32_t c;
    call<void, float, float, float>(0x402bf0, &c, r, g, b);
    return c;
}
}   // namespace
static volatile long g_message_boxes;
static uint8_t *__fastcall message_box(uint8_t *self, void *, Text *message, int32_t kind) {
    g_message_boxes++;
    {
        Text none;
        call<void, uint32_t>(0xbd05b0, &none, 0);
        call<void, Text *, uint32_t>(0xc65f20, self, &none, 0x50);
        no_parts(self + 0xb0);
        field<uint32_t>(self, 0xc8) = 0x3d23d70a;
        field<uint32_t>(self, 0xd0) = 0x3ecccccd, field<uint32_t>(self, 0xd4) = 0x3ecccccd;
        field<uint32_t>(self, 0xd8) = 0x3f800000, field<uint32_t>(self, 0xdc) = 0;
        field<uint32_t>(self, 0xe0) = 0xff202020, field<uint32_t>(self, 0xe4) = 0;
        field<uint32_t>(self, 0) = 0xfb81b8;
        field<uint32_t>(self, 0xf0) = 0x3e99999a, field<uint32_t>(self, 0xf4) = 0xbe4ccccd;
        self[0xf8] = 0;
    }
    field<uint32_t>(self, 0) = 0xfb9230;
    static const uint32_t wide = 0x40800000, narrow = 0x3f800000;   // (4 and 1 apart)
    uint8_t *const column = new_column(0xe0, 0, 0xfb82a8, &wide);
    uint8_t *const buttons = new_column(0xe0, 4, 0xfb82a8, &narrow);
    uint8_t *const heading = new_column(0xd0, 0, 0xfb7c68, nullptr);

    // the kind: a picture in its colour, and its name framed
    {
        Text none;
        void *picture = nullptr;
        if (void *const p = memory(0xc0)) {
            call<void, uint32_t>(0xbd05b0, &none, 0);
            const uint32_t colour = kind == 0 ? 0xff006000 : kind == 1 ? colour_of(bits(0x3ec0c0c1), bits(0x3ec0c0c1), 0.0f) : colour_of(bits(0x3ec0c0c1), 0.0f, 0.0f);
            picture = call<void *, Text *, uint32_t, float>(0xc66d30, p, &none, colour, 1.0f);
        }
        put_in(heading, picture);
    }
    {
        void *framed = nullptr;
        Text name, title;
        if (void *const p = memory(0xf0)) {
            void *inner = nullptr;
            if (void *const q = memory(0xf0)) {
                name.block = wide_text(name_at(kind == 0 ? 0xf43d7c : kind == 1 ? 0xfb9228 : 0xf4f594));
                inner = call<void *, Text *, uint32_t, uint32_t>(0xc661d0, q, &name, colour_of(1.0f, 1.0f, 1.0f), 0);
            }
            call<void, uint32_t>(0xbd05b0, &title, 0);
            const float none[2] = {0.0f, 0.0f};
            const uint32_t edge = kind == 0 ? 0xff202020 : colour_of(bits(0x3e008081), bits(0x3e008081), bits(0x3e008081));
            framed = call<void *, Text *, void *, const float *, uint32_t, uint32_t, float, uint32_t, uint32_t>(0xc699c0, p, &title, inner, none, 0, 0, 1.0f, edge, 0);
        }
        put_in(heading, framed);
    }
    put_in(column, heading);
    {
        void *said = nullptr;
        if (void *const p = memory(0x110)) {
            call<void, Text *, uint32_t, uint32_t>(0xc661d0, p, message, 0xff000000, 0);
            field<uint32_t>(p, 0) = 0xfb77c8;
            field<uint32_t>(p, 0x100) = 0x3f800000;
            said = p;
        }
        put_in(column, said);
    }
    put_in(column, buttons);
    {
        Text none;
        call<void, void *>(0xc67710, self, new_picture(&none, 0xffa0a0a0));
    }
    call<void, void *>(0xc67710, self, column);

    // the button to go on
    {
        void *button = nullptr;
        Listener *held = nullptr;
        Text over, key;
        void *const p = memory(0x100);
        if (p) {
            Listener *const l = (Listener *)memory(0x10);
            if (l) l->holders = 0, l->calls = (const void *const *)(uintptr_t)0xfb75e4, l->owner = self, l->which = 1;
            held = l;
            l->holders++;
            void *top = nullptr;
            if (void *const q = memory(0xf0)) {
                over.block = wide_text(name_at(0xfb921c));
                top = call<void *, Text *, uint32_t, uint32_t>(0xc661d0, q, &over, 0xff000000, 0);
            }
            call<void, uint32_t>(0xbd05b0, &key, 0);
            button = call<void *, Text *, void *, Listener **, uint32_t, float, float, uint32_t, uint32_t>(0xc6caa0, p, &key, top, &held, 0x200, 1.0f, 4.0f, 0xffc0c0c0, 0);
        }
        put_in(buttons, button);
        if (p) {
            let_go(key.handed_over());
            if (over.block) let_go(over.handed_over());
            release(held);
        }
    }

    // sized to what is in it (wider, the first time it is more than was set), in the middle across
    struct Calls {
        void *calls0[0x6c / 4];
        const float *(__thiscall *size)(void *, float *, const float *);   // +0x6C
    };
    const float whole[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    float room[4];
    const float *got = (*(const Calls **)self)->size(self, room, whole);
    volatile float wide_by = (float)((long double)got[2] - got[0]), high = (float)((long double)got[3] - got[1]);
    if (wide_by > field<float>(self, 0xd0)) {
        const float more[4] = {0.0f, -0.4f, 0.4f, 0.0f};
        got = (*(const Calls **)self)->size(self, room, more);
        wide_by = (float)((long double)got[2] - got[0]);
        field<float>(self, 0xd0) = wide_by;
        high = (float)((long double)got[3] - got[1]);
        field<float>(self, 0xd4) = high;
        field<uint32_t>(self, 0x1c) |= 3;
    }
    const float top = field<float>(self, 0xf4);
    const long double left = (1.0L - field<float>(self, 0xd0)) * 0.5L;
    field<float>(self, 0xf0) = (float)left;
    const float where[4] = {(float)left, (float)((long double)field<float>(self, 0xf4) - high), (float)(left + wide_by), top};
    uint8_t *const keeper = (uint8_t *)(uintptr_t)game(0x13e6d00);
    call<void, const float *>(0xbe7450, field<uint8_t *>(keeper, 0x10c) + 0x2c, where);
    uint8_t *const again = (uint8_t *)(uintptr_t)game(0x13e6d00);
    ((void(__thiscall *)(void *, void *))(*(void ***)again)[0xf4 / 4])(again, self);
    return self;
}
static const uint8_t message_box_original[] = {0x6a, 0xff, 0x68, 0x6e, 0x37, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MessageBox::MessageBox", 0xc6cee0, message_box_original, &message_box, &g_message_boxes);
