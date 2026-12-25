// Three windows: the one a passport's gift is chosen in (the park's rides in order of their names), the list of what can be built with a
// button for each sort of it, and the one that tells what program this is.
#include "exact_math.h"
#include "wave.h"
#include "window_build.h"

namespace {

volatile long g_repeats_zzzm;

template <class T> T &in(void *of, uint32_t offset) { return *(T *)((uint8_t *)of + offset); }
Window *&part(Window *self, uint32_t at) { return in<Window *>(self, at); }
template <class R = uint32_t> R of(uint32_t function, const void *thing) { return ((R(__fastcall *)(const void *))(uintptr_t)function)(thing); }
template <class... A> Window *made(uint32_t size, uint32_t maker, A... a) {
    void *const p = memory(size);
    return p ? call<Window *, A...>(maker, p, a...) : nullptr;
}
void become(TextBlock *&text, const Text &to) { text_shared(text, to.block); }

// ---- 0x46e810 ------------------------------------------------------------------------------------------------------------------------------------------------------------
using Ride = uint8_t;
struct RidesByName {   // a heap, the last by its name on top
    Ride **all;
    int32_t room, many;

    static bool is_after(const Ride *one, const Ride *other) {
        uint8_t how;
        return call<uint8_t, const Ride *, const Ride *>(0x46d0b0, &how, one, other) != 0;
    }
    void put(Ride *one) {
        int32_t at = many++;
        if (many > room) call<void, int32_t>(0x46c500, this, many);
        while (at > 0) {
            const int32_t above = (at - 1) >> 1;
            if (!is_after(one, all[above])) break;
            all[at] = all[above];
            at = above;
        }
        all[at] = one;
    }
    void sort() {
        for (int32_t last = many - 1; last > 0; last--) {
            Ride *const top = all[0];
            all[0] = all[last];
            all[last] = top;
            Ride *const one = all[0];
            int32_t at = 0, left = 1, right = 2;
            const auto goes_down_to = [&](int32_t next) {
                if (!is_after(all[next], one)) return false;
                all[at] = all[next];
                at = next;
                left = at * 2 + 1, right = left + 1;
                return true;
            };
            bool is_done = false;
            while (!is_done && right < last) is_done = !goes_down_to(is_after(all[left], all[right]) ? left : right);
            if (!is_done && left < last) goes_down_to(left);
            all[at] = one;
        }
    }
};
struct RideKind {
    uint8_t unknown[0x28];
    uint32_t bits, sorts;
    uint8_t more;                        // +0x30
    uint8_t unknown_too[0xf];
    int32_t costs;                       // +0x40
    bool can_be_given() const { return bits & 0x200 && (sorts & 0x3f) == 0x3f && more & 0xa; }
};
const RideKind *kind_of(const Ride *ride) { return *(const RideKind *const *)(ride + 0xbc); }

Window *__thiscall gift_window(Window *self, EditorScope *scope, Text *name, uint32_t passed_on, uint32_t kept_too) {
    g_repeats_zzzm++;
    const uint32_t own_scope = 0x12f0038;
    with_full_name(own_scope, scope, name, [&](const EditorScope *in, const Text *full) { call<void, const EditorScope *, const Text *, uint32_t>(0x63b780, self, in, full, passed_on); });
    self->at(0) = 0xf2c968, self->at(4) = 0xf2c950;
    part(self, 0xd8) = new_title(0xf2cbcc);
    part(self, 0xdc) = made(0x10c, 0x6a8d00, 0u, 0u, 0x5010u);
    part(self, 0xe0) = new_title(0xf2cbac);
    part(self, 0xe4) = new_list();
    RidesByName &rides = in<RidesByName>(self, 0xe8);
    rides.room = 0;
    rides.all = ((Ride **(__cdecl *)(uint32_t))0xbcdfd0)(0);
    rides.many = 0;
    self->at(0xf4) = kept_too;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;

    const auto put_label = [self](uint32_t which, float top, float foot) {
        float room[2];
        const float *const size = Rows::size(part(self, which), room);
        const long double tall = size[1], wide = size[0];
        Rows::put(part(self, which), self, {5.0f, top, (float)(wide + 5.0f), (float)(tall + foot)});
    };
    put_label(0xd8, 2.0f, 2.0f);
    const long double after = (long double)part(self, 0xd8)->right + 10.0f;
    Rows::put(part(self, 0xdc), self, {(float)after, 2.0f, (float)(after + 40.0f), 16.0f});
    Rows::put(part(self, 0xe4), self, {20.0f, 22.0f, 260.0f, 37.0f});
    put_label(0xe0, 42.0f, 42.0f);
    call<void, uint32_t, uint32_t, uint32_t>(0x6a8350, part(self, 0xdc), 1, 10, 1);
    uint8_t *const passport = *(uint8_t *const *)0x12f0028;
    call<void, uint8_t *>(0x6a8380, part(self, 0xdc), passport + 0x40);

    Ride *const chosen = of<Ride *>(0xa28e20, ref_interface<0x1342768>(*(uint8_t *const *)0x12f0028 + 0x44));
    uint8_t *const every = *(uint8_t *const *)0x1342788;
    bool is_listed = false;
    for (int32_t i = in<int32_t>(every, 0x1c) - 1; i >= 0; i--) {
        Ride *const ride = call<Ride *, int32_t>(0xa2af00, every, i);
        const RideKind *const kind = ride ? kind_of(ride) : nullptr;
        if (!kind || !of<uint8_t>(0x981700, ride + 0x40) || !kind->can_be_given()) continue;
        rides.put(ride);
        if (ride == chosen) is_listed = true;
    }
    if (!is_listed) rides.put(chosen);
    rides.sort();

    Entries list(part(self, 0xe4));
    list.count(rides.many);
    for (int32_t i = 0; i < rides.many; i++) {
        if (!*(const uint32_t *)0x1305dd8) ((void(__cdecl *)())0x6c1da0)();
        {
            Text costs, called;
            const int32_t money = kind_of(rides.all[i])->costs;
            ((void(__fastcall *)(Text *, int32_t, uint32_t))0x6be770)(&costs, money, 0);
            uint8_t *const named = rides.all[i] + 0x40;
            const Text *const its = (*(const Text *(__thiscall *const *const *)(void *, Text *))named)[2](named, &called);
            Text first, whole;
            call<void, Text *, const char *>(0x403be0, (void *)its, &first, name_at(0xf2cba4));
            call<void, Text *, const Text *>(0x403bb0, &first, &whole, &costs);
            list.set(i, whole);
        }
        if (rides.all[i] == chosen) list.select((uint32_t)i);
    }
    const long double left = self->left, top = self->top;
    const Rect where = {(float)left, (float)top, (float)(left + part(self, 0xdc)->right), (float)((long double)self->bottom - self->top + top)};
    call<void, const Rect *>(0x6afaf0, self, &where);
    return self;
}

// ---- 0x4c9530 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Sort {   // of what can be built (0x1c bytes)
    uint32_t unknown[2];
    const uint16_t *called;              // +8
    uint32_t unknown_too[4];
};
bool is_pack_there(uint32_t pack) {
    if (!*(const volatile uint8_t *)0x130ac24) call<void>(0x80a7f0, (void *)0x130ac28);
    return *(const volatile uint32_t *)0x130ac28 >> pack & 1;
}
Window *__thiscall building_window(Window *self, EditorScope *scope, Text *name) {
    g_repeats_zzzm++;
    enum : uint32_t { own_scope = 0x12f4cac, EVERY_SORT = 0x12f4d78 };
    with_full_name(own_scope, scope, name, [&](const EditorScope *in, const Text *full) { call<void, const EditorScope *, const Text *, uint32_t>(0x63a3a0, self, in, full, EVERY_SORT); });
    call<void, uint32_t>(0xcd2b30, &self->at(0x154), game(0x10ec9e8));
    self->at(0) = 0xf32930, self->at(4) = 0xf3291c, self->at(0xd4) = 0xf32918, self->at(0xe8) = 0xf32904, self->at(0xf0) = 0xf328d8;
    self->at(0x154) = 0xf328d0, self->at(0x15c) = 0xf328c8;
    part(self, 0x160) = made(0x118, 0x6ab2a0, 0u, 0u, 0x210u);
    part(self, 0x17c) = nullptr;
    int32_t &shown = in<int32_t>(self, 0x180);
    shown = -1;
    listen_once(scope, own_scope, 0x1400128, 0x154);
    for (uint32_t button = 0x164; button <= 0x178; button += 4) self->at(button) = 0;
    const auto button = [self](uint32_t which, uint32_t called) { call<void, uint32_t, TextBlock *>(0x4c8f40, self, which, wide_text(name_at(called))); };
    button(0, 0xf32a8c), button(1, 0xf32a84), button(2, 0xf32a78);
    if (is_pack_there(0)) button(3, 0xf32a58);
    if (is_pack_there(1)) button(4, 0xf32a64), button(5, 0xf32a50);
    button(6, 0xf32a60);

    Window *const title = part(self, 0x160);
    call<void, uint32_t, Window *>(0x6b1330, title, 4, self);
    part(self, 0x160)->at(0xe0) = game(0x10ee2b8);
    if (shown != 0) {
        if (Window *const before = part(self, 0x17c)) before->calls->destroy(before, 1);
        shown = 0;
        part(self, 0x17c) = made(0x160, 0x4b7ad0, 0u, 0u, 0u, 0u);
        call<void, uint32_t, Window *>(0x6b1330, part(self, 0x17c), 6, self);
        {
            const Text called(wide_or_none(((const Sort *)0x12f4cb0)[shown].called));
            become(in<TextBlock *>(part(self, 0x160), 0x114), called);
        }
        (*(void(__thiscall *const *const *)(Window *, uint32_t))self)[0x100 / 4](self, EVERY_SORT + (uint32_t)shown * sizeof(Sort));
    }
    const Window &screen = **(const Window *const *)0x12f83f0;
    const long double wide = (long double)self->right - self->left, tall = (long double)self->bottom - self->top;
    const float over = kept((long double)screen.right - screen.left - wide), screen_tall = kept((long double)screen.bottom - screen.top);
    const long double left = (long double)over * 0.5f;
    const float top = kept((screen_tall - tall) * 0.5f);
    const Rect where = {(float)left, top, (float)((long double)self->right - self->left + left), (float)((long double)self->bottom - self->top + top)};
    call<void, uint32_t, const Window *, const Rect *>(0x6b1640, self, 4, &screen, &where);
    call<void>(0x6b0990, self);
    return self;
}

// ---- 0x623090 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct TextNamed {   // one of the game's texts by a name put together
    uint32_t room[16];
    explicit TextNamed(const Text &name) { call<void, const Text *, uint32_t, uint32_t>(0x410c90, room, &name, 0x1303cfc, 1); }
    TextNamed(const TextNamed &) = delete;
    ~TextNamed() { call<void>(0xbd1880, room); }
    bool is_there() { return call<uint8_t, uint32_t>(0xbd1420, room, 0) != 0; }
    const uint16_t *chars() const { return (const uint16_t *)(uintptr_t)room[2]; }
};
struct Lines {
    Window **all;
    int32_t room;
};
Window *__thiscall about_window(Window *self, EditorScope *scope, Text *name, uint32_t kept_too) {
    g_repeats_zzzm++;
    const uint32_t own_scope = 0x12f57d8;
    name_window(self, own_scope, scope, name);
    of<void>(0x4535c0, &self->at(0xd4));
    self->at(0) = 0xf44208, self->at(4) = 0xf441f4, self->at(0xd4) = 0xf441ec;
    self->at(0xe4) = kept_too;
    part(self, 0xe8) = made(0x118, 0x6ab2a0, 0u, 0u, 0x210u);
    for (uint32_t list = 0xf0; list <= 0xfc; list += 4) self->at(list) = 0;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;

    TextBlock *block;
    {
        const NamedText called(0xf443d8);
        block = wide_or_none(called.chars());
    }
    Text title(block);
    uint16_t version[4];
    if (call<uint8_t>(0x457550, version)) {
        char said[0x80];
        ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(said, name_at(0xf443c4), version[0], version[1], version[2], version[3]);
        append_bytes(title, (const unsigned char *)said);
    }
    become(in<TextBlock *>(part(self, 0xe8), 0x114), title);

    Lines &lines = in<Lines>(self, 0xf0);
    int32_t many = 0;
    const auto one_shown = [&](int32_t number) {   // (or there are no more)
        Text called;
        {
            Text digits;
            ((void(__fastcall *)(Text *, int32_t))0xcd23d0)(&digits, number);
            ((void(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&called, name_at(0xf443ac), &digits);
        }
        struct Found {
            alignas(TextNamed) uint8_t room[sizeof(TextNamed)];
            explicit Found(const Text &called) {
                const Narrow bytes(called);
                call<void, const Text *, uint32_t, uint32_t>(0x410c90, room, &bytes, 0x1303cfc, 1);
            }
            ~Found() { it().~TextNamed(); }
            TextNamed &it() { return *(TextNamed *)room; }
        } found(called);
        if (!found.it().is_there()) return false;
        const Text said(wide_or_none(found.it().chars()));
        if (call<int32_t, const char *, uint32_t>(0xbd0960, (void *)&said, name_at(0xf443a4), 0) != -1 && !is_pack_there(0)) return true;
        Window *const line = made(0x130, 0x6ab4e0, 0u, 0u, (const void *)found.room, 0x210u);
        many++;
        call<void, int32_t>(0x6216f0, &lines, many);
        lines.all[many - 1] = line;
        return true;
    };
    for (int32_t number = 1; one_shown(number); number++) {}
    of<void>(0x6218d0, self);
    return self;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x46e810[] = {0x6a, 0xff, 0x68, 0x50, 0xcc, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZM::GiftWindow", 0x46e810, first_0x46e810, (&gift_window), &g_repeats_zzzm);
static const uint8_t first_0x4c9530[] = {0x6a, 0xff, 0x68, 0x6e, 0x38, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZM::BuildingWindow", 0x4c9530, first_0x4c9530, (&building_window), &g_repeats_zzzm);
static const uint8_t first_0x623090[] = {0x6a, 0xff, 0x68, 0x23, 0xcd, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZM::AboutWindow", 0x623090, first_0x623090, (&about_window), &g_repeats_zzzm);
