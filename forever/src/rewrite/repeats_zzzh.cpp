// The window of the game's makers: their names in the texts numbered after a name, those of the content packs first, each line put to
// one side of the window by chance and the parts of it (between bars) one under another.
#include "exact_math.h"
#include "window_build.h"

namespace {

volatile long g_repeats_zzzh;

template <class R = uint32_t> R of(uint32_t function, const void *thing) { return ((R(__fastcall *)(const void *))(uintptr_t)function)(thing); }
void resized(Window *it, const Rect &to) { call<void, const Rect *>(0x6afaf0, it, &to); }
Exact wide(const Window *it) { return (Exact)it->right - it->left; }
Exact high(const Window *it) { return (Exact)it->bottom - it->top; }
int32_t bar_after(const Text &text, uint32_t from) { return call<int32_t, uint32_t, uint32_t>(0xbced70, (void *)&text, '|', from); }
struct PartOf : Text {
    PartOf(const Text &text, uint32_t from, int32_t count) { call<void, Text *, uint32_t, int32_t>(0xbd0810, (void *)&text, this, from, count); }
};
struct Joined : Text {
    Joined(const Text &first, const Text &second) { call<void, Text *, const Text *>(0x403bb0, (void *)&first, this, &second); }
    Joined(const Text &first, const char *second) { call<void, Text *, const char *>(0x403be0, (void *)&first, this, second); }
};
void put_after(Text &to, const Text &more) {
    TextBlock *&text = to.block;
    const uint32_t length = more.block->length;
    call<void, uint32_t>(0xbcffe0, &to, text->length + length + 1);
    const uint16_t *const from = more.block->wide;
    uint16_t *const end = text->wide + text->length;
    uint32_t i = 0;
    for (; i < length && from[i]; i++) end[i] = from[i];
    end[i] = 0;
    text->length += length;
}
void become(Text &text, const uint16_t *words) {
    let_go(text.block);
    text.block = wide_or_none(words);
}
void number_said(char *to, int32_t number) { ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(to, name_at(0xf28e5c), number); }

// ---- 0x621bd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { PACKS = 0x130ac28, PACK_NAMES = 0x130ac2c, NAME_OF_ALL = 0x130ac34, ARE_LOOKED_FOR = 0x130ac24 };
enum : int32_t { THE_GAME = -1, MANY_PACKS = 2 };
uint32_t packs_there() {
    if (!*(const volatile uint8_t *)ARE_LOOKED_FOR) of(0x80a7f0, (void *)PACKS);
    return *(const volatile uint32_t *)PACKS;
}
struct Line {   // the parts of one line
    Window *page;
    float *y;            // (kept by the page: it goes down from 0)
    bool is_at_left;
    float margin;
    Window **parts;
    int32_t many;
    float outside;       // how far one goes over the window's side

    void add(const Text &said, uint32_t from, int32_t count) {
        void *const room = memory(0x118);
        Window *const it = room ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, room, 0, 0, 0x210) : nullptr;
        parts[many++] = it;
        {
            const PartOf part(said, from, count);
            text_shared(*(TextBlock **)&it->at(0x114), part.block);
        }
        if (from == 0 && count != -1) it->at(0xe0) = game(0x10eea80);   // (its title in another colour)
        float size[2];
        const float *const its = it->calls->size(it, size);
        resized(it, {it->left, it->top, kept((Exact)its[0] + it->left), kept((Exact)its[1] + it->top)});
        const Exact top = *y - high(it);
        *y = kept(top);
        if (is_at_left) {
            Rows::put(it, page, {margin, kept(top), kept(wide(it) + margin), kept(high(it) + top)});
            is_outside(it->right - wide(page));
        } else {
            const Exact left = wide(page) - margin - wide(it);
            const float its_height = kept(high(it));
            Rows::put(it, page, {kept(left), kept(top), kept(wide(it) + left), kept(its_height + top)});
            is_outside(-(Exact)it->left);
        }
    }
    void is_outside(Exact by) { if (by > outside) outside = kept(by); }
    void brought_in() {
        if (!(outside > 0)) return;
        for (int32_t k = 0; k < many; k++) {
            Window *const it = parts[k];
            const Exact left = is_at_left ? (Exact)it->left - outside : (Exact)it->left + outside;
            const float its_height = kept(high(it));
            resized(it, {kept(left), it->top, kept(wide(it) + left), kept((Exact)its_height + it->top)});
        }
    }
};
void line_put(Window *page, const Text &said, int32_t number) {
    float &y = *(float *)&page->at(0xe0);
    y = kept((Exact)y - 25);
    const float its_width = kept(wide(page));
    const float margin = kept(((Exact(__cdecl *)())0x475180)() * its_width * 0.35f);
    int32_t many = 1;
    for (int32_t at = bar_after(said, 0); at != -1; at = bar_after(said, at + 1)) many++;
    Line line = {page, &y, (number & 1) != 0, margin, (Window **)((void *(__cdecl *)(uint32_t))0xbcdfd0)(many * 4), 0, 0};
    int32_t before = -1;
    for (int32_t at = bar_after(said, 0); at != -1; at = bar_after(said, before + 1)) {
        line.add(said, before + 1, at - before - 1);
        before = at;
    }
    line.add(said, before + 1, -1);
    line.brought_in();
    ((void(__cdecl *)(void *))0xbce010)(line.parts);
}
// what the line says: the title that a pack or the game itself has before the first, then the texts numbered from 0 for as long as they go on
bool line_found(Text &said, const Text &name, int32_t pack, int32_t number) {
    if (number < 0) {
        packs_there();
        const TextBlock *const *const title = pack == THE_GAME ? (const TextBlock *const *)NAME_OF_ALL : (const TextBlock *const *)PACK_NAMES + pack;
        const Narrow bytes(*(const Text *)title);
        const GameTextRef found(bytes);
        become(said, found.chars);
        return true;
    }
    char digits[0x20];
    number_said(digits, number);
    const auto look = [&](uint32_t *found) {
        const Joined numbered(name, digits);
        const Narrow bytes(numbered);
        call<void, const Text *, uint32_t, uint32_t>(0x410c90, found, &bytes, 0x1303cfc, 1);
    };
    uint32_t found[16];
    look(found);
    const bool is_there = call<uint8_t, uint32_t>(0xbd1420, found, 0) != 0;
    if (is_there) become(said, *(const uint16_t *const volatile *)&found[2]);
    of(0xbd1880, found);
    return is_there;
}
struct Keys {   // up to four that do the same
    uint32_t room[5];
    explicit Keys(uint32_t key) { call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, room, key, 0, 0, 0); }
};
Window *__thiscall makers_window(Window *self, EditorScope *scope, Text *name, uint32_t passed_on, const Text *texts) {
    g_repeats_zzzh++;
    const uint32_t own_scope = 0x12f57e8;
    name_window(self, own_scope, scope, name);
    call<void, uint32_t>(0xcd2b30, &self->at(0xd4), game(0x10ec9e8));
    self->at(0) = 0xf43e90, self->at(4) = 0xf43e78, self->at(0xd4) = 0xf43e70;
    self->at(0xdc) = passed_on;
    self->at(0xe0) = 0;
    const Keys one(0x200006b), other(0x200001d);
    call<void, uint32_t, uint32_t, uint32_t, Window *, const Keys *, const Keys *>(0x6b2ff0, &self->at(0xe8), 0xf4432c, 0x17b, 0, self, &other, &one);
    listen_once(scope, own_scope, 0x1400128, 0xd4);
    resized(self, {self->left, self->top, kept((Exact)self->left + 530), kept((Exact)self->top + 250)});

    for (int32_t pack = MANY_PACKS - 1; pack >= THE_GAME; pack--) {
        if (!(packs_there() >> (pack & 31) & 1) && pack != THE_GAME) continue;
        Text its_name(texts->shared());
        if (pack >= 0) {
            char digits[0x20];
            number_said(digits, pack);
            const Text end(wide_text(name_at(0xf26540))), number(wide_text(digits)), start(wide_text(name_at(0xf44324)));
            const Joined first(start, number);
            put_after(its_name, Joined(first, end));
        }
        for (int32_t number = -1;; number++) {
            Text said(no_wide_text());
            if (!line_found(said, its_name, pack, number)) break;
            line_put(self, said, number);
        }
    }
    const float size[2] = {0, kept(high(self))};
    call<void, const float *>(0x6acd70, self, size);
    *(float *)&self->at(0xe4) = kept(high(self));
    return self;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x621bd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x22, 0xcb, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZH::MakersWindow", 0x621bd0, first_0x621bd0, (&makers_window), &g_repeats_zzzh);
