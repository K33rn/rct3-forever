// The pages the game shows from its two bars (about a guest, a ride, an animal, or a tool's menus), each opened by a button, and
// texts put together. Shared by hand9k.cpp and after.
#pragma once
#include "window_layout.h"

namespace {
// texts put together: the second after the first, in a third
const Text &plus(const Text &a, Text &to, const Text &b) { return *call<const Text *, Text *, const Text *>(0x403bb0, (void *)&a, &to, &b); }
const Text &plus(const Text &a, Text &to, const char *b) { return *call<const Text *, Text *, const char *>(0x403be0, (void *)&a, &to, b); }
const Text &plus(const Text &a, Text &to, const uint16_t *b) { return *call<const Text *, Text *, const uint16_t *>(0x4420e0, (void *)&a, &to, b); }
void take(Text &to, const Text &from) {
    if (from.block == to.block) return;
    let_go(to.block);
    to.block = from.shared();
}
// a number written, and put in a text where another is
const Text &written_number(Text &to, int32_t n) { return *((const Text *(__fastcall *)(Text *, int32_t))0xcd23d0)(&to, n); }
void put_in(Text &in, const Text &place, const Text &what) { ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&in, &place, &what); }
void append(Text &to, const Text &more) {
    call<void, uint32_t>(0xbcffe0, &to, to.block->length + more.block->length + 1);
    uint16_t *const at = to.block->wide + to.block->length;
    const uint16_t *const from = more.block->wide;
    uint32_t k = 0;
    for (; k < more.block->length && from[k]; k++) at[k] = from[k];
    at[k] = 0;
    to.block->length += more.block->length;
}
// a control named in a scope alone, what its maker takes after the name given
template <class... A> Window *new_in_scope(uint32_t size, uint32_t called, uint32_t scope, uint32_t maker, A... a) {
    void *const p = memory(size);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(called)));
    Text full;
    const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(scope));
    return call<Window *, uint32_t, const Text *, A...>(maker, p, 0, named, a...);
}
// What opens a menu or a page from its button: a part of the window, or one in memory of its own. It is three kinds of thing at once.
struct Opener {
    struct Kind {
        uint32_t calls, heard, shown;
    };
    uint32_t calls, heard;               // (the button is given the second)
    uint32_t pad8[6];
    uint32_t shown;                      // +0x20
    uint32_t pad24[10];
    uint32_t opens;                      // +0x4C: the menu, or what the page is about

    void make(void *list, const void *what, const Kind &kind) {
        call<void, uint32_t, void *>(0x63c840, this, 0, list);
        opens = (uint32_t)(uintptr_t)what;
        calls = kind.calls;
        heard = kind.heard;
        shown = kind.shown;
    }
};
Window *new_opener_button(Opener *opener, uint32_t called, uint32_t scope) {
    return new_in_scope(0x164, called, scope, 0x6a2620, opener ? &opener->heard : nullptr, 0x9165u);
}
// the windows' two bars, and something put in a bar's place
void *side_bar() { return field<void>(manager(), 0x28); }
void *tool_bar() { return field<void>(manager(), 0x2c); }
void give_place(void *bar, uint32_t place, Window *w, uint32_t picture) { call<void, uint32_t, Window *, uint32_t>(0x63b3d0, bar, place, w, picture); }
struct KeptPart {                        // a part of another object, looked for when it is first asked for
    uint32_t pad0;
    struct {
        uint8_t pad0[0xc];
        void *object;
    } const *owner;                      // +0x04
    uint32_t pad8[3];
    uint8_t *part;                       // +0x14
    uint8_t looked;                      // +0x18
    uint8_t *get(uint32_t kind) {
        if (!looked) {
            part = owner->object ? (uint8_t *)part_of_kind(owner->object, kind) : nullptr;
            looked = 1;
        }
        return part;
    }
};
}   // namespace
