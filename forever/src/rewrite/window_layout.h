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
// as large as what it shows, where it is (a list by its own measure)
void fit_here(Window *w) {
    float room[4];
    const float *const s = Rows::size(w, room);
    grow_to(w, s[0], s[1]);
}
void fit_list_here(Window *w) {
    float room[4];
    const float *const s = Rows::list_size(w, room);
    grow_to(w, s[0], s[1]);
}
// a window made of another kind's: that kind's maker, given the full name
template <class... A> void make_as(uint32_t maker, Window *self, uint32_t own_scope, const EditorScope *scope, Text *name, A... a) {
    with_full_name(own_scope, scope, name, [=](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *, A...>(maker, self, in, full, a...);
    });
}
// a text kept in a window, changed for another
void change_text(Window *w, uint32_t at, const Text &to) {
    TextBlock *&held = *(TextBlock **)&w->at(at);
    if (to.block == held) return;
    let_go(held);
    held = to.shared();
}
void change_text_named(Window *w, uint32_t at, uint32_t name, uint32_t table = 0x1303cfc) {
    const NamedText ref(name, 0x4040f0, table);
    change_text(w, at, Text(wide_or_none(ref.chars())));
}
// one of the texts the game keeps itself
TextBlock *kept_text(uint32_t at) { return wide_or_none((const uint16_t *)(uintptr_t)game(at)); }
void set_tooltip_in(uint32_t table, Window *w, uint32_t name) {
    const NamedText ref(name, 0x4040f0, table);
    call<void, const uint32_t *>(0xbd14e0, (uint8_t *)w + 0x9c, ref.found);
}
Window *new_title_kept(uint32_t ref, uint32_t look = 0x210) { return made(0x130, 0x6ab4e0, ref, look); }
Window *new_picture_kept(uint32_t ref) { return made(0xd4, 0x69a280, ref, 0u); }
Window *new_slider() { return made(0x10c, 0x6a8d00, 0x5010u); }
// a slider: how far it goes and by how much, how it is written, the number it sets
void goes(Window *w, float low, float high, float step) { call<void, float, float, float>(0x6a82d0, w, low, high, step); }
void goes_whole(Window *w, int32_t low, int32_t high, int32_t step) { call<void, int32_t, int32_t, int32_t>(0x6a8350, w, low, high, step); }
void digits(Window *w, uint32_t before, uint32_t after) { call<void, uint32_t, uint32_t>(0x6a7920, w, before, after); }
void written_as(Window *w, uint32_t mask, uint32_t how) { call<void, uint32_t, uint32_t>(0x6a7910, w, mask, how); }
void sets(Window *w, void *number) { call<void, void *>(0x6a8300, w, number); }
void sets_whole(Window *w, void *number) { call<void, void *>(0x6a8380, w, number); }
// a button pressed in, its pictures (up, and down), and larger under the mouse by 1.4615 and as much smaller otherwise
void press(Window *w) { call<void, uint32_t>(0x67a580, w, 1); }
void set_looks(Window *w, uint32_t up, uint32_t down) {
    call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, w, up, up, down, down, down, up, 1);
}
void set_larger(Window *w) { call<void, float>(0x67a8c0, w, 1.4615384f); }
void set_smaller(Window *w, float by = 0.68421054f) { call<void, float>(0x67a8a0, w, by); }
// something put last among what hears from a part, or first
struct Link {
    Link *next, *before;
};
void join(Link *at, Link *list) {
    at->next = list->next;
    list->next->before = at;
    at->before = list;
    list->next = at;
}
void hear_from(Window *self, uint32_t by, void *from, uint32_t as) { call<void, void *, void *>(0x6af710, (uint8_t *)self + by, from, (uint8_t *)self + as); }
// an object as one of its kinds (the part of it that is that kind), if it is one
struct KindPart {
    uint32_t pad[4];
    uint32_t offset;                     // +0x10
};
struct KindTable {
    uint32_t pad[5];
    const KindPart *const *parts;        // +0x14
    int32_t count;                       // +0x18
};
uint8_t *part_of_kind(void *object, uint32_t kind) {
    if (!object) return nullptr;
    const KindTable *const table = own<const KindTable *>(object, 4);
    const int32_t number = *(const int32_t *)(uintptr_t)kind;
    if (!table || number >= table->count) return nullptr;
    const KindPart *const part = table->parts[number];
    return part ? (uint8_t *)object + part->offset : nullptr;
}
// the game's scenario, made when it is first asked for
uint32_t scenario() {
    const uint32_t s = game(0x1306194);
    return s ? s : ((uint32_t(__cdecl *)())0x708520)();
}
// a window's parts, by where it keeps them
struct Parts {
    Window *self;
    Window *&operator()(uint32_t at) const { return *(Window **)&self->at(at); }
    void add(uint32_t at, uint32_t how = 6) const { add_to((*this)(at), self, how); }
};
void sides_from_corner(Window *w, Exact wide, Exact tall) { Layout::sides(w, w->left, w->top, w->left + wide, w->top + tall); }
// put on a window at its corner, as large as what it shows
void put_shown(Window *w, Window *on, float left = 0, float top = 0) {
    float room[4];
    const float *const s = Rows::size(w, room);
    Rows::put(w, on, {left, top, s[0] + left, s[1] + top});
}
void label_with(Window *w, const Text &label) { call<void, const Text *>(0x67b4f0, w, &label); }
// one of the game's pictures, its reference in a place of our own: by a name of bytes, or left for the game to fill in
struct KeptPicture {
    uint32_t room[16];
    KeptPicture() {}
    explicit KeptPicture(const Narrow &name) { by_name(name); }
    KeptPicture(const KeptPicture &) = delete;
    ~KeptPicture() { call<void>(0xbd1880, room); }
    void by_name(const Text &name) { call<void, const Text *, uint32_t, uint32_t>(0x41cab0, room, &name, 0x1303cfc, 1); }
    uint32_t picture() const { return room[2]; }
};
struct Reference {                       // to an object, joined to that object's list of them
    uint32_t calls, handle;
    Link place;
    Reference *owner;
};
void refer(Reference *ref, uint8_t *handle) {
    ref->calls = 0xf26ae0;
    ref->owner = ref;
    ref->handle = (uint32_t)(uintptr_t)handle;
    join(&ref->place, *(Link **)(handle + 0x20));
}
void __fastcall refer_to_object(Reference *ref, void *object) { refer(ref, call<uint8_t *>(0x805700, object)); }
// a reference that also keeps the object as one of its kinds, looked for when it is asked for
struct KindReference {
    Reference to;
    void *as_kind;                       // +0x14
    uint8_t looked;                      // +0x18
};
// the game's window manager, made when it is first asked for
uint8_t *manager() {
    if (!game(0x12f8084))
        if (void *const p = memory(0x54)) call<void, uint32_t>(0x659770, p, 0);
    return (uint8_t *)(uintptr_t)game(0x12f8084);
}
// a plain window named for a scope of its own
Window *new_plain_window(uint32_t size, uint32_t scope) {
    void *const p = memory(size);
    if (!p) return nullptr;
    Text full;
    const Text *const named = call<const Text *, uint32_t>(0x41c740, &full, game(scope));
    return call<Window *, uint32_t, const Text *>(0x6af7e0, p, game(scope), named);
}
// a button's picture from one of the game's tables of them
struct ArtPicture {
    uint32_t room[16];
    const uint32_t *found;
    explicit ArtPicture(uint32_t art) : found(call<const uint32_t *, uint32_t *>(0x4f06b0, (void *)(uintptr_t)art, room)) {}
    ArtPicture(const ArtPicture &) = delete;
    ~ArtPicture() { call<void>(0xbd1880, room); }
};
// the round buttons of the dialogs about a person, an animal or a ride
void make_round(Window *w) {
    set_larger(w);
    set_smaller(w);
    set_picture(w, 0x13038dc, 1);
}
}   // namespace
