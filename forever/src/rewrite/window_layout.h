// Laying the game's windows out by their size, and more of what they are made of. Shared by the hand-written window builders
// and layouts (hand9g.cpp and after).
#pragma once
#include "window_build.h"

namespace {
using Exact = long double;               // (not rounded to a float until it is a side)
// a number rounded to a float where the game did, which the compiler would otherwise put off
float kept(Exact v) {
    volatile float at = (float)v;
    return at;
}
// A window and its parts, each kept at its own place in the window. What is kept as a float here was one in the game too.
struct Layout {
    Window *self;
    Window *part(uint32_t at) const { return *(Window **)((uint8_t *)self + at); }
    static Exact width(const Window *w) { return (Exact)w->right - w->left; }
    static Exact height(const Window *w) { return (Exact)w->bottom - w->top; }
    Exact width() const { return width(self); }
    Exact height() const { return height(self); }
    static void sides(Window *w, Exact left, Exact top, Exact right, Exact bottom) {
        const Rect to = {(float)left, (float)top, (float)right, (float)bottom};
        call<void, const Rect *>(0x6afaf0, w, &to);
    }
    static void box(Window *w, Exact left, Exact top, Exact wide, Exact tall) { sides(w, left, top, wide + left, tall + top); }
    void box(uint32_t at, Exact left, Exact top, Exact wide, Exact tall) const { box(part(at), left, top, wide, tall); }
    // as large as it is
    void move(uint32_t at, Exact left, Exact top) const { box(at, left, top, width(part(at)), height(part(at))); }
    // as large as what it shows
    void fit(uint32_t at, Exact left, Exact top) const {
        float room[4];
        const float *const s = Rows::size(part(at), room);
        box(at, left, top, s[0], s[1]);
    }
    void whole(uint32_t at) const { sides(part(at), 0, 0, width(), height()); }
    void show(uint32_t at) const { call<void, uint32_t, Window *>(0x6b1330, part(at), 6u, self); }
    static void hide(Window *w) { call<void>(0x6b0990, w); }
    void hide(uint32_t at) const { hide(part(at)); }
};
bool is_shown(Window *w) { return w->at(0x94) & 1; }
float &number(void *of, uint32_t at) { return *(float *)((uint8_t *)of + at); }
template <class T> T *field(const void *of, uint32_t at) { return *(T *const *)((const uint8_t *)of + at); }
// one of an object's own functions, by its place in its table
template <class R, class... A> R own(void *object, uint32_t at, A... a) {
    return ((R(__thiscall *)(void *, A...))(*(void ***)object)[at / 4])(object, a...);
}
template <class... A> Window *made(uint32_t size, uint32_t maker, A... a) {
    void *const p = memory(size);
    return p ? call<Window *, uint32_t, uint32_t, A...>(maker, p, 0, 0, a...) : nullptr;
}
Window *new_title_named(uint32_t name, uint32_t look) {
    void *const p = memory(0x130);
    if (!p) return nullptr;
    const NamedText text(name);
    return call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x6ab4e0, p, 0, 0, text.found, look);
}
// one of the game's pictures looked up by name
struct NamedPicture : NamedText {
    explicit NamedPicture(uint32_t name) : NamedText(name, 0x41cb90) {}
};
Window *new_picture(uint32_t name, uint32_t how) {
    void *const p = memory(0xd4);
    if (!p) return nullptr;
    const NamedPicture picture(name);
    return call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x69a280, p, 0, 0, picture.found, how);
}
}   // namespace
