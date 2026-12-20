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
// put on another window, at a place and as large as given
void put_box(Window *w, Window *on, Exact left, Exact top, Exact wide, Exact tall, uint32_t how = 6) {
    Rows::put(w, on, {(float)left, (float)top, (float)(wide + left), (float)(tall + top)}, how);
}
void put_at(Window *w, Window *on, Exact left, Exact top) { put_box(w, on, left, top, Layout::width(w), Layout::height(w)); }
void grow_to(Window *w, float wide, float tall) { Layout::sides(w, w->left, w->top, (Exact)w->left + wide, (Exact)w->top + tall); }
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
Window *new_text(uint32_t look = 0x210) { return made(0x118, 0x6ab2a0, look); }   // (its text given later)
Window *new_button(uint32_t action, uint32_t how) { return made(0x13c, 0x67be80, action, how); }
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
// a button: whether it can be pressed, its icon (one of the game's kept ones, or found by name) and its picture
void can_press(Window *w) { call<void, uint32_t>(0x67a7a0, w, 1); }
void set_icon(Window *w, uint32_t icon, uint32_t how) { call<void, uint32_t, uint32_t>(0x67b4b0, w, icon, how); }
void set_icon_named(Window *w, uint32_t name, uint32_t how) {
    const NamedPicture picture(name);
    set_icon(w, (uint32_t)(uintptr_t)picture.found, how);
}
void set_picture(Window *w, uint32_t kept_in, uint32_t how) { call<void, uint32_t, uint32_t>(0x67b800, w, game(kept_in), how); }
void set_colour(Window *w, uint32_t colour) { call<void, uint32_t>(0x6ad0b0, w, colour); }
void add_to(Window *w, Window *on, uint32_t how = 6) { call<void, uint32_t, Window *>(0x6b1330, w, how, on); }
// what there is of a scrolled window, and back to its start
void scrolls_over(Window *w, float left, float top, float right, float bottom) {
    const Rect all = {left, top, right, bottom};
    call<void, const Rect *>(0xbe7450, (uint8_t *)w + 0x154, &all);
    call<void>(0x6a3e90, w);
}
void scroll_back(Window *w) {
    const float start[2] = {0, 0};
    call<void, const float *>(0x6a41d0, w, start);
}
Window *screen() { return (Window *)(uintptr_t)game(0x12f83f0); }
void hears(Window *self, uint32_t at) { call<void, uint32_t>(0xcd2b30, (uint8_t *)self + at, game(0x10ec9e8)); }
void set_c_text(Window *w, uint32_t text) { call<void, const char *>(0x4d7e70, w, name_at(text)); }
void registered_now(uint32_t own_scope) { (*(EditorScope **)(uintptr_t)own_scope)->registered = 1; }
void says(Window *w, uint32_t kept_text) { call<void, uint32_t>(0xbd14e0, (uint8_t *)w + 0x9c, kept_text); }
// which expansions there are, found out once: bit 0 Soaked!, bit 1 Wild!
uint32_t expansions() {
    if (!*(const uint8_t *)0x130ac24) call<void>(0x80a7f0, (void *)0x130ac28);
    return game(0x130ac28);
}
// the whole number not above a number, as the game gets it
int32_t whole_below(float v) {
    Exact near_it = v;
    __asm__("frndint" : "+t"(near_it));
    return (int32_t)(v < near_it ? near_it - 1.0f : near_it);
}
}   // namespace
