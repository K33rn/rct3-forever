// Making the game's windows: controls, their texts, lists' entries and laying rows out from the top down. Shared by the
// hand-written window builders (hand9d.cpp and after).
#pragma once
#include "game_text.h"
#include <stdint.h>
#include <string.h>

namespace {
struct Window;
struct WindowCalls {
    void(__thiscall *destroy)(Window *, uint32_t);
    void *calls1[7];
    const float *(__thiscall *size)(Window *, float *);             // +0x20: width, height
    void *calls9[52];
    const float *(__thiscall *list_size)(Window *, float *);        // +0xF4: the same, for a list
};
struct Window {
    const WindowCalls *calls;
    uint8_t pad4[0x78];
    float left, top, right, bottom;      // +0x7C
    uint32_t &at(uint32_t offset) { return *(uint32_t *)((uint8_t *)this + offset); }
};
struct Rect {
    float left, top, right, bottom;
};
struct ScreenModes {
    uint32_t pad0, width, height;        // (the one in use)
    int32_t smoothing;                   // +0xC
    uint32_t pad10;
    const uint32_t (*modes)[2];          // +0x14
    uint32_t pad18;
    int32_t count;                       // +0x1C
};
template <class R, class... A> R call(uint32_t at, void *self, A... a) { return ((R(__thiscall *)(void *, A...))(uintptr_t)at)(self, a...); }
inline uint32_t game(uint32_t at) { return *(const uint32_t *)(uintptr_t)at; }
inline const char *name_at(uint32_t at) { return (const char *)(uintptr_t)at; }

// a game text looked up by name; asked for when it is missing (0x49B9F0), if so said
struct NamedText {
    uint32_t room[16];
    const uint32_t *found;
    explicit NamedText(uint32_t name, uint32_t maker = 0x4040f0, uint32_t table = 0x1303cfc)
        : found(call<const uint32_t *, const char *, uint32_t, uint32_t>(maker, room, name_at(name), table, 1)) {}
    NamedText(const NamedText &) = delete;
    ~NamedText() { call<void>(0xbd1880, room); }
    const uint16_t *chars() const { return (const uint16_t *)(uintptr_t)found[2]; }
    void must_be_there() { ((void(__fastcall *)(const uint32_t **))0x49b9f0)(&found); }
};

// making controls
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
Window *new_title(uint32_t name) {
    void *const p = memory(0x130);
    if (!p) return nullptr;
    const NamedText text(name);
    return call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x6ab4e0, p, 0, 0, text.found, 0x210);
}
Window *new_tick_box() {
    void *const p = memory(0x144);
    return p ? call<Window *, uint32_t, uint32_t>(0x6abd90, p, 0, 0) : nullptr;
}
Window *new_list() {
    void *const p = memory(0x578);
    return p ? call<Window *, uint32_t, uint32_t>(0x69f710, p, 0, 0) : nullptr;
}

// what controls are given
enum Missing { let_be, ask };
void give_text(uint32_t how, Window *to, uint32_t name, Missing missing) {
    NamedText ref(name);
    if (missing == ask) ref.must_be_there();
    const Text text(wide_or_none(ref.chars()));
    call<void, const Text *>(how, to, &text);
}
void set_label(Window *to, uint32_t name, Missing missing = let_be) { give_text(0x67b4f0, to, name, missing); }
void set_help(Window *to, uint32_t name, Missing missing = let_be) { give_text(0x6ae070, to, name, missing); }
void set_tooltip(Window *to, uint32_t name) {
    const NamedText ref(name);
    call<void, const uint32_t *>(0xbd14e0, (uint8_t *)to + 0x9c, ref.found);
}
void set_action(uint32_t number, Window *to) { ((void(__fastcall *)(uint32_t, Window *))0x4797c0)(number, to); }
void set_flag(Window *to, void *flags, uint32_t bit) { call<void, void *, uint32_t>(0x6abd60, to, flags, bit); }

// a list's entries (a list keeps them in a window of its own at +0x104)
struct Entries {
    uint8_t *window;
    explicit Entries(Window *list) : window((uint8_t *)list + 0x104) {}
    void count(int32_t n) { call<void, int32_t>(0x6a0b20, window, n); }
    void select(uint32_t n) { call<void, uint32_t>(0x6a0040, window, n); }
    TextBlock *&text(int32_t n) { return (*(TextBlock ***)(window + 0x1c8))[n]; }
    void changed() { call<void>(0x6a0560, window); }
    void set(int32_t n, const Text &to) {
        TextBlock *&held = text(n);
        if (to.block != held) {
            let_go(held);
            held = to.shared();
        }
        changed();
    }
    void set(int32_t n, uint32_t name) {
        const NamedText ref(name);
        set(n, Text(wide_or_none(ref.chars())));
    }
};

// a wide text as bytes, for the C library: written in the text's own memory, after its characters
const char *as_bytes(Text &text) {
    TextBlock *&t = text.block;
    const auto room = [&text](uint32_t n) { call<void, uint32_t>(0xbcffe0, &text, n); };
    if (t->room <= t->length || t->wide[t->length]) {
        room(t->length);
        t->wide[t->length] = 0;
    }
    room((t->length + 1) * 3);
    char *const bytes = (char *)(t->wide + t->length + 1);
    uint32_t k = 0;
    for (; k < t->length && t->wide[k]; k++) bytes[k] = (char)t->wide[k];
    bytes[k] = 0;
    return bytes;
}
void append_bytes(Text &to, const unsigned char *from) {
    const uint32_t n = (uint32_t)strlen((const char *)from);
    call<void, uint32_t>(0xbcffe0, &to, to.block->length + n + 1);
    uint16_t *const at = to.block->wide + to.block->length;
    for (uint32_t k = 0; k < n; k++) at[k] = from[k];
    at[n] = 0;
    to.block->length += n;
}
bool is_named(Text &language, const char *name) {
    const Text other(wide_text(name));
    return !call<int32_t, const Text *>(0xbce970, &language, &other);
}
bool language_is(const char *name) {
    Text current;
    call<void>(0x453630, &current);
    return is_named(current, name);
}

// the laying out: where the next row goes, and its rows' heights
struct Rows {
    Window *page;
    volatile float y;                    // (volatile: kept as a float, as the game keeps it, not as the processor's longer number)
    static void put(Window *w, Window *on, const Rect &where, uint32_t how = 6) {
        call<void, uint32_t, Window *, const Rect *>(0x6b1640, w, how, on, &where);
    }
    static const float *size(Window *w, float *to) { return w->calls->size(w, to); }
    static const float *list_size(Window *w, float *to) { return w->calls->list_size(w, to); }
    void at(float left, Window *w) {
        float room[4];
        const float *const s = size(w, room);
        const float top = y;
        put(w, page, {left, top, s[0] + left, s[1] + top});
    }
    void list_at(float left, Window *w) {
        float room[4];
        const float *const s = list_size(w, room);
        const float top = y;
        put(w, page, {left, top, s[0] + left, s[1] + top});
    }
    void list_after(float edge, float gap, Window *w, bool list = true) {
        float room[4];
        const float *const s = list ? list_size(w, room) : size(w, room);
        const long double left = (long double)edge + gap;
        const float top = y;
        put(w, page, {(float)left, top, (float)(s[0] + left), (float)((long double)s[1] + top)});
    }
    void down(float by) { y = y - by; }
};
struct SliderRow {
    uint32_t controls, name, low, high;  // (where its three controls are kept, its game text's name, its two actions)
};
void slider_row(Window *self, float y, const SliderRow &row, bool middle, float step) {
    call<void, float, Window **, Window **, Window **, const char *, uint32_t, uint32_t, float, float, float, float, float>(
        0x601710, self, y, (Window **)&self->at(row.controls), (Window **)&self->at(row.controls + 4), middle ? (Window **)&self->at(row.controls + 8) : nullptr,
        name_at(row.name), row.low, row.high, 120.0f, 260.0f, 100.0f, 0.0f, step);
}

// a wide text's bytes, for the file functions
struct Narrow : Text {
    explicit Narrow(const Text &from) { call<void, const Text *>(0xbd01c0, this, &from); }
};
// the files found in a folder, one at a time
struct Found;
struct FoundCalls {
    void *call0;
    uint8_t(__thiscall *there_is)(Found *);   // (one more)
    void(__thiscall *next)(Found *);
    void *name;
    uint8_t(__thiscall *is_folder)(Found *);
};
struct Found {
    const FoundCalls *calls;
};
struct Finder {
    void *pad0;
    Found *found;                        // +4
    uint32_t pad8[14];
};

// a window made with a name of its own in a scope
struct EditorScope {
    uint32_t pad0;
    uint8_t registered;                  // +4: its event names are in
    uint8_t pad5[3];
    const char *name;                    // +8
};
// a window's name: its kind's own scope's and the one given, or the scope's alone
template <class Set> void with_full_name(uint32_t own_scope, const EditorScope *scope, Text *name, Set give) {
    const auto own = [own_scope] { return *(const EditorScope **)(uintptr_t)own_scope; };
    const EditorScope *const base = own();
    const auto set = [&](const Text *to) { give(scope ? scope : own(), to); };
    if (!name) {
        Text made;
        set(call<const Text *, const EditorScope *>(0x41c740, &made, base));
        return;
    }
    {
        const Text first(base->name ? wide_text(base->name) : no_wide_text());
        Text before, whole;
        call<void, Text *, const char *>(0x403be0, (void *)&first, &before, ":");
        call<void, Text *, const Text *>(0x403bb0, &before, &whole, name);
        if (whole.block != name->block) {
            let_go(name->block);
            name->block = whole.shared();
        }
    }
    set(name);
}
inline void name_window(Window *self, uint32_t own_scope, const EditorScope *scope, Text *name) {
    with_full_name(own_scope, scope, name, [self](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *>(0x6af7e0, self, in, full);
    });
}
// an event heard by one of a window's parts, for a scope
inline void listen(const EditorScope *scope, uint32_t event, uint32_t part) {
    uint32_t room[16];
    call<void, const void *>(0xbecc10, (void *)scope, call<const void *, uint32_t, uint32_t>(0xbeca40, room, event, part));
    call<void>(0xbec5e0, room);
}
// its events known to the scope it is made in (its kind's own one when none is given), once
inline void listen_once(EditorScope *scope, uint32_t own_scope, uint32_t event, uint32_t part) {
    EditorScope *const in = scope ? scope : *(EditorScope **)(uintptr_t)own_scope;
    if (!in->registered) listen(in, event, part);
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
}
// a control named in its window and that window's kind's scope, what its maker takes before and after the name given
template <class... A> Window *new_named_in(Window *on, uint32_t scope, uint32_t size, uint32_t name, uint32_t maker, A... a) {
    void *const p = memory(size);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(name)));
    Text full;
    const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, on, game(scope));
    return call<Window *, uint32_t, const Text *, A...>(maker, p, 0, named, a...);
}
}   // namespace
