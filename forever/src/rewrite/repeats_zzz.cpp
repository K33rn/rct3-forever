// Two windows of the park's: a list on one of two pages, a button for each page.
#include "window_build.h"

namespace {

volatile long g_repeats_zzz;

struct Paged {   // what the two have alike, by where its kind's things are
    uint32_t scope, seen;   // (its kind's scope; the pages' buttons' own kind, known once one is made)
    uint32_t calls[4];
    uint32_t button_calls[4];
};
Window *&part(Window *self, uint32_t at) { return *(Window **)&self->at(at); }
void add(Window *self, uint32_t at, uint32_t how = 6) { call<void, uint32_t, Window *>(0x6b1330, part(self, at), how, self); }
Window *page_button(Window *self, const Paged &kind, uint32_t page) {
    void *const p = memory(0x148);
    if (!p) return nullptr;
    call<void, uint32_t, uint32_t>(0x67ee40, p, 0, 0);
    Window *const it = (Window *)p;
    static const uint32_t PLACES[] = {0, 4, 0xd4, 0xdc};
    for (int i = 0; i < 4; i++) it->at(PLACES[i]) = kind.button_calls[i];
    part(it, 0x140) = self, it->at(0x144) = page;
    ((uint8_t *)(uintptr_t)game(kind.seen))[4] = 1;
    return it;
}
// the window itself, its list and its buttons; what it shows is given
void begun(Window *self, const Paged &kind, uint32_t shown, EditorScope *scope, Text *name) {
    name_window(self, kind.scope, scope, name);
    call<void, Window *>(0x6af6c0, &self->at(0xd4), self);
    static const uint32_t PLACES[] = {0, 4, 0xd4, 0xf4};
    for (int i = 0; i < 4; i++) self->at(PLACES[i]) = kind.calls[i];
    self->at(0xf8) = shown;
    Window *const list = part(self, 0xfc) = new_named_in(self, kind.scope, 0x578, 0xf31630, 0x69f710);
    uint8_t *const entries = Entries(list).window;
    self->at(0x100) = (uint32_t)(uintptr_t)entries;
    call<void, void *, void *>(0x6af710, &self->at(0x104), entries, &self->at(0xd4));
    part(self, 0x124) = page_button(self, kind, 0);
    part(self, 0x128) = page_button(self, kind, 1);
}
void heard(EditorScope *scope, const Paged &kind) { listen_once(scope, kind.scope, 0x1305c0c, 0xf4); }
// both pages' buttons in the window, the first page's one down
void pages_added(Window *self, uint32_t label_from, uint32_t page_at) {
    add(self, 0x124);
    {
        const NamedText label(0xf315d0, 0x4040f0, label_from);
        const Text text(wide_or_none(label.chars()));
        call<void, const Text *>(0x67b4f0, part(self, 0x124), &text);
    }
    add(self, 0x128);
    self->at(page_at) = 0;
    call<void, uint32_t>(0x67ede0, part(self, 0x124), 1);
    call<void, uint32_t>(0x67ede0, part(self, 0x128), 0);
}
Entries entries_of(Window *self) { return Entries((Window *)(uintptr_t)(self->at(0x100) - 0x104)); }
const Text *text_of(uint32_t maker, Text &room, int32_t which) { return ((const Text *(__fastcall *)(Text *, int32_t))(uintptr_t)maker)(&room, which); }
void entry_set(Window *self, uint32_t maker, int32_t entry, int32_t which) {
    Text room;
    const Text *const text = text_of(maker, room, which);
    entries_of(self).set(entry, *text);
}
Window *picture_kept() {
    void *const p = memory(0xd4);
    return p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x69a280, p, 0, 0, 0x12fd300, 0) : nullptr;
}

// ---- 0x4b7ad0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Window *new_big_button(Window *self, uint32_t scope) {
    void *const p = memory(0x1b4);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(0xf31614)));
    Text full;
    const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(scope));
    return call<Window *, uint32_t, const Text *, float, uint32_t>(0x599c80, p, 0, named, 2.5f, 0x9145);
}
Window *new_heading() {
    void *const p = memory(0x130);
    if (!p) return nullptr;
    const NamedText text(0xf315ec, 0x4040f0, 0x12f4c04);
    return call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x6ab4e0, p, 0, 0, text.found, 0x14);
}
// IS_OTHER: the last few kinds are listed, without the big button
Window *__thiscall kinds_window(Window *self, uint32_t shown, uint32_t is_other, EditorScope *scope, Text *name) {
    g_repeats_zzz++;
    static const Paged KIND = {0x12f4b8c, 0x12f4b88, {0xf314c8, 0xf314b4, 0xf31488, 0xf3147c}, {0xf31360, 0xf31348, 0xf31334, 0xf31330}};
    begun(self, KIND, shown, scope, name);
    part(self, 0x12c) = new_named_in(self, KIND.scope, 0x180, 0xf31624, 0x4ca0b0);
    part(self, 0x130) = new_big_button(self, KIND.scope);
    part(self, 0x134) = new_heading();
    part(self, 0x158) = picture_kept();
    *(uint8_t *)&self->at(0x15c) = (uint8_t)is_other;
    heard(scope, KIND);
    add(self, 0xfc);
    add(self, 0x12c);
    const auto big = [self] { return part(self, 0x130); };
    call<void, uint32_t, uint32_t>(0x67b4b0, big(), 0x1304060, 0);
    {
        const NamedText help(0xf315ec, 0x4040f0, 0x12f4c04);
        call<void, const uint32_t *>(0xbd14e0, (uint8_t *)big() + 0x9c, help.found);
    }
    call<void, uint32_t>(0x67a8c0, big(), 0x3fbb13b1);   // (how large: 1.46 and 0.684)
    call<void, uint32_t>(0x67a8a0, big(), 0x3f2f286c);
    call<void, uint32_t>(0x67a7a0, big(), 1);
    big()->at(0x1a8) = big()->at(0x1ac) = big()->at(0x1b0) = game(0x1304068);
    call<void, uint32_t, uint32_t>(0x67b800, big(), game(0x13038dc), 1);
    if (!(uint8_t)is_other) add(self, 0x130);
    pages_added(self, 0x12f4c04, 0x13c);
    enum { FIRST_OTHER = 12, OTHERS = 5 };
    const int32_t many = (uint8_t)is_other ? OTHERS : self->at(0xf8) ? 6 : 11;
    entries_of(self).count(many);
    for (int32_t i = 0; i < many; i++) entry_set(self, 0x4cb940, i, (uint8_t)is_other ? FIRST_OTHER + i : i);
    entries_of(self).select(0);
    call<void, uint32_t>(0x4b79d0, self, 0);
    add(self, 0x158, 7);
    return self;
}

// ---- 0x770820 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Window *new_shown(Window *self, uint32_t scope) {
    void *const p = memory(0x1a0);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(0xf6d10c)));
    Text full;
    const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(scope));
    return call<Window *, Window *, uint32_t, const Text *>(0x788b50, p, self, 0, named);
}
Window *__thiscall two_kinds_window(Window *self, uint32_t shown, EditorScope *scope, Text *name) {
    g_repeats_zzz++;
    static const Paged KIND = {0x1306564, 0x1306560, {0xf6d018, 0xf6d000, 0xf6cfd4, 0xf6cfc8}, {0xf6ceb8, 0xf6cea0, 0xf6ce8c, 0xf6ce88}};
    begun(self, KIND, shown, scope, name);
    part(self, 0x12c) = new_shown(self, KIND.scope);
    part(self, 0x150) = picture_kept();
    heard(scope, KIND);
    add(self, 0xfc);
    add(self, 0x12c);
    if (!self->at(0xf8)) {
        pages_added(self, 0x1303cfc, 0x134);
        call<void>(0x7705f0, self);
    }
    add(self, 0x150, 7);
    entries_of(self).count(2);
    for (int32_t i = 0; i < 2; i++) entry_set(self, 0x7894e0, i, i);
    entries_of(self).select(0);
    self->at(0x130) = 0;
    {
        Text room;
        const Text *const first = text_of(0x7894e0, room, 0);
        call<void, const Text *>(0x67b4f0, part(self, 0x128), first);
    }
    if (Window *const it = part(self, 0x12c)) {
        it->at(0x198) = self->at(0x130);
        if (part(it, 0x19c)->at(0xf8) == 1) call<void>(0x787ff0, it);
    }
    call<void>(0x7705f0, self);
    return self;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4b7ad0[] = {0x6a, 0xff, 0x68, 0xaa, 0x20, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZ::KindsWindow", 0x4b7ad0, first_0x4b7ad0, (&kinds_window), &g_repeats_zzz);
static const uint8_t first_0x770820[] = {0x6a, 0xff, 0x68, 0x04, 0x14, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZ::TwoKindsWindow", 0x770820, first_0x770820, (&two_kinds_window), &g_repeats_zzz);
