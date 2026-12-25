// A thing's name and ticket price set in a small window, and the window with the list of what can be heard in the park.
#include "window_build.h"

namespace {

volatile long g_repeats_zzzb;

Window *&part(Window *self, uint32_t at) { return *(Window **)&self->at(at); }
void add(Window *self, uint32_t at) { call<void, uint32_t, Window *>(0x6b1330, part(self, at), 6, self); }
void put(Window *self, uint32_t at, const Rect &where) { Rows::put(part(self, at), self, where); }
void resized(Window *it, const Rect &to) { call<void, const Rect *>(0x6afaf0, it, &to); }
Window *new_words() {   // (its text at +0x114)
    void *const p = memory(0x118);
    return p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x210) : nullptr;
}
void words_become(Window *it, TextBlock *to) {
    TextBlock *&held = *(TextBlock **)&it->at(0x114);
    if (to == held) return;
    let_go(held);
    held = to;
    to->holders++;
}
// the part a thing has for a use, by the number its kinds are given
struct Kinds {
    uint8_t unknown[0x14];
    struct Entry { uint8_t unknown[0x10]; int32_t at; } **by_number;
    int32_t many;
};
uint8_t *part_for(uint8_t *thing, uint32_t number_at) {
    if (!thing) return nullptr;
    const Kinds *const kinds = (*(const Kinds *(__fastcall *const *const *)(void *))thing)[1](thing);
    const int32_t number = (int32_t)game(number_at);
    if (!kinds || number >= kinds->many || !kinds->by_number[number]) return nullptr;
    return (uint8_t *)((uint32_t)(uintptr_t)thing + kinds->by_number[number]->at);
}

// ---- 0x4bde80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Name { uint32_t place, what, name; };
Window *__thiscall price_window(Window *self, EditorScope *scope, Text *name, uint32_t passed_on, uint8_t *thing) {
    g_repeats_zzzb++;
    const uint32_t own_scope = 0x12f4c00;
    with_full_name(own_scope, scope, name, [&](const EditorScope *in, const Text *full) { call<void, const EditorScope *, const Text *, uint32_t>(0x63b780, self, in, full, passed_on); });
    self->at(0) = 0xf31c40, self->at(4) = 0xf31c2c;
    *(uint8_t **)&self->at(0xd8) = thing;
    static const uint32_t NONE_YET[] = {0xdc, 0xe0, 0xe8, 0xec, 0xf0, 0xf4, 0xf8};
    for (const uint32_t at : NONE_YET) self->at(at) = 0;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;

    float wide = 155;
    uint8_t *const ride = part_for(thing, 0x13cde74);
    if (ride) wide = language_is(name_at(0xf296ac)) ? 220 : 190;
    const auto row = [&](uint32_t at, int32_t what, uint32_t called) {
        const Text text(wide_text(name_at(called)));
        part(self, at) = ((Window *(__stdcall *)(const Text *, const int32_t *, uint8_t *, float))0x4bdb80)(&text, &what, thing, wide);
    };
    row(0xe8, 10, 0xf31dfc), row(0xf4, 9, 0xf31df4), row(0xf8, 3, 0xf31de8);
    float across = 360;
    if (ride) row(0xec, 11, 0xf31dd0), row(0xf0, 13, 0xf31dbc);
    else row(0xec, 11, 0xf31db0), across = 340;

    const uint8_t *settings = *(const uint8_t **)0x1305dd8;
    if (!settings) settings = ((const uint8_t *(__cdecl *)())0x6c1da0)();
    const auto words_put = [self] {
        float room[4];
        const float *const size = Rows::size(part(self, 0xdc), room);
        put(self, 0xdc, {5, 82, (float)(((long double)size[0] + 15.0f) + 5.0f), (float)((long double)size[1] + 82.0f)});
    };
    const auto price = [thing] { return (*(int32_t(__fastcall *const *const *)(void *))thing)[0x84 / 4](thing); };
    if ((settings[0x68] >> 2 & 1) && (part_for(thing, 0x13cde74) || part_for(thing, 0x12f51b4) || ((uint32_t(__fastcall *)(void *))0x4bd9d0)(thing))) {   // it costs nothing here
        part(self, 0xdc) = new_words();
        {
            const NamedText free_words(0xf31d94);
            const Text text(wide_or_none(free_words.chars()));
            words_become(part(self, 0xdc), text.block);
        }
        words_put();
    } else if (price() >= 0) {
        part(self, 0xdc) = new_words();
        {
            const NamedText price_words(0xf31d60, 0x4040f0, 0x12f4c04);
            const Text text(wide_or_none(price_words.chars()));
            call<void, const Text *>(0x41bea0, part(self, 0xdc), &text);
        }
        words_put();
        part(self, 0xe0) = new_named_in(self, own_scope, 0x10c, 0xf31d54, 0x6a8d00, 0x1010u);
        call<void, int32_t, int32_t, int32_t>(0x6a8350, part(self, 0xe0), 0, ride ? 2000 : 1000, 10);
        self->at(0xe4) = (uint32_t)price();
        call<void, uint32_t *>(0x6a8380, part(self, 0xe0), &self->at(0xe4));
        put(self, 0xe0, {130, 82, 210, 98});
    }

    float top = part(self, 0xf0) ? 66 : 58;
    const float right = across + 5;
    const auto next = [&](uint32_t at) { put(self, at, {5, top, right, top + 16}), top -= 16; };
    next(0xe8);
    if (part(self, 0xf0)) next(0xf0);
    next(0xec), next(0xf4);
    put(self, 0xf8, {5, 0, right, 16});
    const long double left = self->left, above = self->top;
    resized(self, {(float)left, (float)above, (float)((left + across) + 5.0f), (float)(((long double)self->bottom - self->top) + above)});
    *(volatile uint32_t *)0x10eeab0 = 3;
    return self;
}

// ---- 0x65db70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Window *turn_button(Window *self, uint32_t at, uint32_t look, uint32_t picture, float left) {
    void *const p = memory(0x13c);
    part(self, at) = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x67be80, p, 0, 0, look, 1) : nullptr;
    call<void, uint32_t>(0x67a7a0, part(self, at), 1);
    call<void, uint32_t, uint32_t>(0x67b4b0, part(self, at), picture, 1);
    call<void, uint32_t, uint32_t>(0x67b800, part(self, at), game(0x12f87c4), 1);
    const Window *const it = part(self, at);
    put(self, at, {left, 1, (float)(((long double)it->right - it->left) + left), (float)(((long double)it->bottom - it->top) + 1.0f)});
    return part(self, at);
}
Window *__thiscall sounds_window(Window *self, EditorScope *scope, Text *name) {
    g_repeats_zzzb++;
    const uint32_t own_scope = 0x12f80cc, turned_scope = 0x12f80c4;
    name_window(self, own_scope, scope, name);
    self->at(0xd4) = 0xf4d8b8;
    call<void, uint32_t>(0xcd2b30, &self->at(0xd8), game(0x10ec9e8));
    self->at(0) = 0xf4da40, self->at(4) = 0xf4da28, self->at(0xd4) = 0xf4da24, self->at(0xd8) = 0xf4da1c;
    TextBlock *&title = *(TextBlock **)&self->at(0xe0);
    title = no_wide_text();
    self->at(0xe4) = 0;
    part(self, 0xe8) = new_named_in(self, own_scope, 0x578, 0xf4dc9c, 0x69f710);
    for (uint32_t at = 0xec; at <= 0xf8; at += 4) self->at(at) = 0;
    part(self, 0x100) = new_named_in(self, own_scope, 0xdc, 0xf4dc8c, 0x6a0d40, &self->at(0xd4));
    self->at(0x104) = self->at(0x108) = 0;
    listen_once(scope, own_scope, 0x1400128, 0xd8);

    part(self, 0xe4) = new_words();
    {
        const NamedText words(0xf4dc78);
        let_go(title);
        title = wide_or_none(words.chars());
    }
    words_become(part(self, 0xe4), title);
    const auto as_wide = [self](uint32_t at, float wide) {
        add(self, at);
        const Window *const it = part(self, at);
        resized(part(self, at), {it->left, it->top, (float)((long double)it->left + wide), (float)((long double)it->top + 16.0f)});
    };
    as_wide(0xe4, 300);
    as_wide(0xe8, 250);

    const auto sounds = [] { return ((void *(__cdecl *)())0x5435a0)(); };
    const int32_t many = ((int32_t(__fastcall *)(void *))0x53c790)(sounds());
    const auto entries = [self] { return Entries(part(self, 0xe8)); };
    entries().count(many);
    entries().select(0);
    set_tooltip(part(self, 0xe8), 0xf4dc64);
    for (int32_t i = 0; i < many; i++) {
        Text its;
        call<void, Text *, int32_t>(0x53dd80, sounds(), &its, i);
        entries().set(i, its);
    }
    turn_button(self, 0xf0, 0x15, 0x12fcbe4, 216);
    turn_button(self, 0xec, 0x14, 0x1304f94, 182);
    Window *both = nullptr;
    if (void *const p = memory(0x11c)) {
        Window *const left = part(self, 0xec), *const right = part(self, 0xf0);
        {
            Text whole;
            const Text *const full = call<const Text *, uint32_t>(0x41c740, &whole, game(turned_scope));
            call<void, uint32_t, const Text *, uint32_t>(0x6aae60, p, game(turned_scope), full, 0x210);
        }
        both = (Window *)p;
        both->at(0) = 0xf4db60, both->at(4) = 0xf4db48;
        part(both, 0x114) = left, part(both, 0x118) = right;
        (*(EditorScope **)(uintptr_t)turned_scope)->registered = 1;
    }
    part(self, 0xf8) = both;
    both->at(0xe0) = game(0x10eec44);
    put(self, 0xf8, {2, 6, 184, 24});
    call<void>(0x6a0bb0, part(self, 0x100));
    return self;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4bde80[] = {0x6a, 0xff, 0x68, 0x15, 0x2b, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZB::PriceWindow", 0x4bde80, first_0x4bde80, (&price_window), &g_repeats_zzzb);
static const uint8_t first_0x65db70[] = {0x6a, 0xff, 0x68, 0x48, 0x5e, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZB::SoundsWindow", 0x65db70, first_0x65db70, (&sounds_window), &g_repeats_zzzb);
