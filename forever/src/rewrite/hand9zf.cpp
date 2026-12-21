// Hand-written rewrites, batch 9zf: more of the game's window constructors, written from what each does.
#include "window_pages.h"
#include "in_place_call.h"
#include <cstring>
#include <initializer_list>

namespace {
// the square root of a whole number as the x87 takes it (rounded as the precision in force says)
inline float root_of(int32_t n) {
    Exact v = (Exact)n;
    __asm__("fsqrt" : "+t"(v));
    return kept(v);
}
}   // namespace

// ---- SwatchGrid::Build(this, scope, name, pictures, count, chosen) (0x63D4E0): a square-ish grid of 16-by-16 swatch buttons -------------
// thiscall, ret 0x14, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x12F7EB0);
// the count (+0xD4), room for that many buttons (+0xE0, 0xBCDFD0) and what is chosen (+0xE4). Its picture the one named 0xF49618. Each
// button (0x67BE80, named 0xF49604 in this window, its action 0x5B3280B on from the first, look 0x100) with the game's picture at
// 0x12FAB34, its own picture, its look (1, 0x3F4CCCCD), 16 by 16 at the corner; the chosen one (+0x24 of what is chosen) the game's
// picture at 0x12FB090. Then the columns (+0xDC): the square root of the count, rounded down, then less until it divides the count; the
// rows (+0xD8) what is left. It is as wide as the first button's width times the rows, with 1 between each and 23 more, and as tall as
// that for the columns.
static volatile long g_swatch_grids;
static Window *__fastcall swatch_grid_build(Window *self, void *, EditorScope *scope, Text *name, const uint32_t *pictures, int32_t count,
                                            const uint8_t *chosen) {
    g_swatch_grids++;
    const uint32_t own_scope = 0x12f7eb0;
    name_window(self, own_scope, scope, name);
    self->at(0xd4) = (uint32_t)count;
    self->at(0) = 0xf494d8, self->at(4) = 0xf494c4;
    Window **const buttons = ((Window **(__cdecl *)(uint32_t))0xbcdfd0)((uint32_t)count << 2);
    self->at(0xe0) = (uint32_t)(uintptr_t)buttons, self->at(0xe4) = (uint32_t)(uintptr_t)chosen;
    if (!scope) registered_now(own_scope);
    {
        const NamedPicture picture(0xf49618);
        call<void, const uint32_t *, uint32_t>(0x6b0230, self, picture.found, 0);
    }
    for (int32_t k = 0; k < (int32_t)self->at(0xd4); k++) {
        buttons[k] = new_named_in(self, own_scope, 0x13c, 0xf49604, 0x67be80, (uint32_t)k + 0x5b3280b, 0x100u);
        Window *const b = ((Window **)(uintptr_t)self->at(0xe0))[k];
        call<void, uint32_t, uint32_t>(0x67b800, b, game(0x12fab34), 0);
        call<void, uint32_t, uint32_t>(0x67b3c0, b, pictures[k], 0);
        call<void, uint32_t>(0x67a7a0, b, 1);
        call<void, uint32_t>(0x67a8a0, b, 0x3f4ccccd);
        float sides[4] = {0.0f, 0.0f, 16.0f, 16.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, b, 6, self, sides);
    }
    Window **const all = (Window **)(uintptr_t)self->at(0xe0);
    call<void, uint32_t, uint32_t>(0x67b800, all[*(const uint32_t *)(chosen + 0x24)], game(0x12fb090), 0);
    const int32_t n = (int32_t)self->at(0xd4);
    int32_t columns = (int32_t)__builtin_floorf(root_of(n));
    self->at(0xdc) = (uint32_t)columns;
    while (n / columns * columns != n) self->at(0xdc) = (uint32_t)--columns;
    const int32_t rows = n / columns;
    self->at(0xd8) = (uint32_t)rows;
    const Exact wide = (Exact)number(all[0], 0x84) - number(all[0], 0x7c);
    const Exact across = (Exact)rows * wide + (Exact)(rows - 1) + 23.0f;
    const float down = kept((Exact)columns * wide + (Exact)(columns - 1) + 23.0f);
    const float y = number(self, 0x80);
    float sides[4] = {number(self, 0x7c), y, kept((Exact)number(self, 0x7c) + across), kept((Exact)down + y)};
    call<void, float *>(0x6afaf0, self, sides);
    return self;
}
static const uint8_t swatch_grid_original[] = {0x6a, 0xff, 0x68, 0x54, 0x15, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SwatchGrid::Build", 0x63d4e0, swatch_grid_original, &swatch_grid_build, &g_swatch_grids);

// ---- ColourField::Build(this, scope, name) (0x69F710): a field with a list of its own, a label and a small button beside it ---------------
// thiscall, ret 8, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x1305C04).
// Within it: what it shows (+0xD4, 0xCD2B30 of the game's 0x10EC9E8), what hears for it (+0xE0, 0x6AF6C0), a hook (+0x100), its list
// (+0x104, 0x6A07E0: 4), its label (+0x2D4, 0x6AB2A0, look 0x210) and its button (+0x3EC, 0x6A2620 named 0xF5E438 in this window, of
// the list's +4, 9); the list heard through +0x550 (0x6AF710); its colours black and grey (+0x570, +0x574). Its three events heard for
// the scope once (0x1400128 of +0xD4, 0x1305D04 of +0xE0, 0x1305C0C of +0x100). The label put on it; the button 2 from the left and as
// big as it is (4), its picture the game's 0x130451C and its tooltip 0x12FA584; the list's step 4 (+0x1A8) and brought up to date
// (0x6A0560); then this window's +0x94 bit 22 cleared and its colour (+0x3B4) the first.
static volatile long g_colour_fields;
static Window *__fastcall colour_field_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_colour_fields++;
    const uint32_t own_scope = 0x1305c04;
    name_window(self, own_scope, scope, name);
    call<void, uint32_t>(0xcd2b30, &self->at(0xd4), game(0x10ec9e8));
    call<void, Window *>(0x6af6c0, &self->at(0xe0), self);
    self->at(0x100) = 0xf31470;
    self->at(0) = 0xf5e338, self->at(4) = 0xf5e320, self->at(0xd4) = 0xf5e318, self->at(0xe0) = 0xf5e2ec, self->at(0x100) = 0xf5e2e0;
    call<void, uint32_t, uint32_t, uint32_t>(0x6a07e0, &self->at(0x104), 0, 0, 4);
    call<void, uint32_t, uint32_t, uint32_t>(0x6ab2a0, &self->at(0x2d4), 0, 0, 0x210);
    Window *const button = (Window *)&self->at(0x3ec);
    {
        const Text text(wide_text(name_at(0xf5e438)));
        Text full;
        const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
        call<void, uint32_t, const Text *, uint32_t *, uint32_t>(0x6a2620, button, 0, named, &self->at(0x108), 9);
    }
    hear_from(self, 0x550, &self->at(0x104), 0xe0);
    self->at(0x570) = 0xff000000, self->at(0x574) = 0xff7f7f7f;
    {
        EditorScope *const in = scope ? scope : *(EditorScope **)(uintptr_t)own_scope;
        if (!in->registered) {
            listen(in, 0x1400128, 0xd4);
            listen(in, 0x1305d04, 0xe0);
            listen(in, 0x1305c0c, 0x100);
        }
        if (!scope) registered_now(own_scope);
    }
    add_to((Window *)&self->at(0x2d4), self);
    self->at(0x3dc) = 0x40800000;
    {
        float sides[4] = {2.0f, 0.0f, kept((Exact)number(button, 0x84) - number(button, 0x7c) + 2.0f), kept((Exact)number(button, 0x88) - number(button, 0x80))};
        call<void, uint32_t, Window *, float *>(0x6b1640, button, 4, self, sides);
    }
    call<void, uint32_t, uint32_t>(0x67b800, button, game(0x130451c), 0);
    call<void, uint32_t>(0x67ab80, button, game(0x12fa584));
    button->at(0x94) |= 0x400000;
    self->at(0x2ac) = 0x40800000, self->at(0x2b0) = 0;
    call<void>(0x6a0560, &self->at(0x104));
    self->at(0x94) &= ~0x400000u;
    self->at(0x3b4) = self->at(0x570);
    return self;
}
static const uint8_t colour_field_original[] = {0x6a, 0xff, 0x68, 0xdb, 0xca, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ColourField::Build", 0x69f710, colour_field_original, &colour_field_build, &g_colour_fields);

// ---- NoticeIcon::Build(this, scope, name, notice) (0x467CB0): a 37-square icon for a notice, stacked up the right of the screen ----------
// thiscall, ret 0xC, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x12EFFF8);
// the notice (+0xD4) and this as the owner of its place in the game's list (+0xE4; +0xEC). Its frame (+0xD8: the game's picture
// 0x13021C0, 1) 3 in and 3 larger; the notice's own picture (its call 0xF4) when it has one (+0xDC, 0x69A4D0) over the frame; its button
// (+0xE0, 0x67BE80: action 0x1D, look 1) with the game's colours, its picture 0x12FCB3C, as big as it is. It is 37 square, put at the
// screen's right, as many of its height and 3 up from the bottom as there are notices in the game's list (0x10EC8F4) and one more;
// shown at once if the game says (0x12EFFF0, 0x6B0990); first in the game's list of them (0x10EC904); its tooltip the notice's text
// (its call 0xF8).
static volatile long g_notice_icons;
static Window *__fastcall notice_icon_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *notice) {
    g_notice_icons++;
    const uint32_t own_scope = 0x12efff8;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf2ab00, self->at(4) = 0xf2aae8, self->at(0xd4) = (uint32_t)(uintptr_t)notice, self->at(0xec) = (uint32_t)(uintptr_t)self;
    if (!scope) registered_now(own_scope);
    part(0xd8) = made(0xd4, 0x69a280, 0x13021c0u, 1u);
    {
        Window *const w = part(0xd8);
        float sides[4] = {3.0f, 3.0f, kept((Exact)number(w, 0x84) - number(w, 0x7c) + 3.0f), kept((Exact)number(w, 0x88) - number(w, 0x80) + 3.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, w, 6, self, sides);
    }
    if (own<uint32_t>(notice, 0xf4)) {
        void *const p = memory(0xd4);
        part(0xdc) = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x69a4d0, p, 0, 0, own<uint32_t>(notice, 0xf4), 0) : nullptr;
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0xdc), 6, self, (float *)&part(0xd8)->at(0x7c));
    } else
        part(0xdc) = nullptr;
    part(0xe0) = made(0x13c, 0x67be80, 0x1du, 1u);
    {
        const uint32_t a = game(0x12fe044), b = game(0x12fdb20), c = game(0x12fb464);
        call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, part(0xe0), a, b, a, b, c, a, 1);
    }
    call<void, uint32_t, uint32_t>(0x67b4b0, part(0xe0), 0x12fcb3c, 0);
    call<void, uint32_t>(0x67a7a0, part(0xe0), 1);
    {
        Window *const w = part(0xe0);
        float sides[4] = {0.0f, 0.0f, kept((Exact)number(w, 0x84) - number(w, 0x7c)), kept((Exact)number(w, 0x88) - number(w, 0x80))};
        call<void, uint32_t, Window *, float *>(0x6b1640, w, 6, self, sides);
    }
    {
        float sides[4] = {number(self, 0x7c), number(self, 0x80), kept((Exact)number(self, 0x7c) + 37.0f), kept((Exact)number(self, 0x80) + 37.0f)};
        call<void, float *>(0x6afaf0, self, sides);
    }
    {
        const uint32_t *at = (const uint32_t *)(uintptr_t)game(0x10ec8f4);
        int32_t n = 0;
        if (*at && at)
            for (;;) {
                at = (const uint32_t *)(uintptr_t)*at;
                n++;
                if (!*at || !at) break;
            }
        n++;
        Window *const screen = (Window *)(uintptr_t)game(0x12f83f0);
        const Exact down = ((Exact)number(screen, 0x88) - number(screen, 0x80)) - ((Exact)number(self, 0x88) - number(self, 0x80) + 3.0f) * (Exact)n;
        const Exact across = ((Exact)number(screen, 0x84) - number(screen, 0x7c)) - ((Exact)number(self, 0x84) - number(self, 0x7c));
        const float tall = kept((Exact)number(self, 0x88) - number(self, 0x80));
        float sides[4] = {kept(across), kept(down), kept((Exact)number(self, 0x84) - number(self, 0x7c) + across), kept((Exact)tall + down)};
        call<void, uint32_t, Window *, float *>(0x6b1640, self, 6, screen, sides);
    }
    if (*(const uint8_t *)(uintptr_t)0x12efff0) call<void>(0x6b0990, self);
    join((Link *)&self->at(0xe4), (Link *)(uintptr_t)game(0x10ec904));
    {
        Text said;
        call<void, const Text *>(0x6ae070, self, own<const Text *, Text *>(notice, 0xf8, &said));
    }
    return self;
}
static const uint8_t notice_icon_original[] = {0x6a, 0xff, 0x68, 0x2d, 0xc3, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("NoticeIcon::Build", 0x467cb0, notice_icon_original, &notice_icon_build, &g_notice_icons);

// ---- OptionPicker::Build(this, scope, name, ride, button) (0x756D60): a 32-square picker of the game's options for a ride ---------------
// thiscall, ret 0x10, gives this: its constructor. Made as a picker (0x690580, given the button) with its full name in its scope (its
// kind's own at 0x1306528); what it shows (+0x198, 0xCD2B30 of the game's 0x10EC9E8) heard for the scope once (0x1400128), the ride
// (+0x1A0) and two tables empty (+0x1A4/+0x1A8, +0x1AC/+0x1B0). Its look (1, 0x3FBB13B1, 0x3F2F286C); as many entries as the game's
// options (0x1306530: 0x690150 of its +8), room for that many (+0x1A4) and for every option (+0x1AC). Each option there is (0x7578C0)
// becomes the next entry: the entry's option (+0x1A4) and the option's entry (+0x1AC: of those not there, the next entry's number),
// its look, picture (the option's +0x20), the game's 0x13038D4, its text (the option's +0x1C, or none) and 0x11. Each entry 32 by 32
// (+0x170, +0x174), laid out (0x68F990); its tooltip the text named 0xF6C378; it is 32 square, and shows the ride's own (+0x121).
static volatile long g_option_pickers;
static Window *__fastcall option_picker_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *ride, uint32_t button) {
    g_option_pickers++;
    const uint32_t own_scope = 0x1306528;
    make_as(0x690580, self, own_scope, scope, name, button);
    call<void, uint32_t>(0xcd2b30, &self->at(0x198), game(0x10ec9e8));
    self->at(0) = 0xf6c3c8, self->at(4) = 0xf6c3b4, self->at(0xd4) = 0xf6c3a0, self->at(0xdc) = 0xf6c39c, self->at(0x198) = 0xf6c394;
    self->at(0x1a0) = (uint32_t)(uintptr_t)ride;
    self->at(0x1a4) = 0, self->at(0x1a8) = 0, self->at(0x1ac) = 0, self->at(0x1b0) = 0;
    listen_once(scope, own_scope, 0x1400128, 0x198);
    call<void, uint32_t>(0x67a7a0, self, 1);
    call<void, uint32_t>(0x67a8c0, self, 0x3fbb13b1);
    call<void, uint32_t>(0x67a8a0, self, 0x3f2f286c);
    uint32_t *const options = (uint32_t *)(uintptr_t)game(0x1306530);
    call<void, uint32_t>(0x690150, self, options[2]);
    auto table = [](uint32_t n) { return (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(n * 4); };
    if (const uint32_t n = options[2]) self->at(0x1a4) = table(n);
    self->at(0x1a8) = options[2];
    if (const uint32_t n = options[0]) self->at(0x1ac) = table(n);
    self->at(0x1b0) = options[0];
    int32_t entry = 0;
    for (int32_t k = 0; k < (int32_t)options[0]; k++) {
        const uint8_t *const option = call<const uint8_t *, int32_t>(0x7578c0, options, k);
        ((int32_t *)(uintptr_t)self->at(0x1ac))[k] = entry;
        if (!option) continue;
        ((int32_t *)(uintptr_t)self->at(0x1a4))[entry] = k;
        call<void, int32_t, uint32_t>(0x68ffe0, self, entry, 0x3fbb13b1);
        call<void, int32_t, uint32_t>(0x690030, self, entry, 0x3f2f286c);
        call<void, int32_t, uint32_t>(0x68fe50, self, entry, 1);
        call<void, int32_t, uint32_t>(0x68fd10, self, entry, *(const uint32_t *)(option + 0x20));
        call<void, int32_t, uint32_t>(0x68fd60, self, entry, 0x13038d4);
        {
            const Text text(wide_or_none(*(const uint16_t *const *)(option + 0x1c)));
            call<void, int32_t, const Text *>(0x68fe00, self, entry, &text);
        }
        call<void, int32_t, uint32_t>(0x68fc50, self, entry, 0x11);
        entry++;
    }
    self->at(0x174) = 0x42000000, self->at(0x170) = 0x42000000;
    call<void>(0x68f990, self);
    {
        const NamedText tip(0xf6c378);
        call<void, const uint32_t *>(0xbd14e0, &self->at(0x9c), tip.found);
    }
    {
        float sides[4] = {number(self, 0x7c), number(self, 0x80), kept((Exact)number(self, 0x7c) + 32.0f), kept((Exact)number(self, 0x80) + 32.0f)};
        call<void, float *>(0x6afaf0, self, sides);
    }
    const uint8_t own_option = ((const uint8_t *)(uintptr_t)self->at(0x1a0))[0x121];
    call<void, uint32_t>(0x68faf0, self, ((const uint32_t *)(uintptr_t)self->at(0x1ac))[own_option]);
    return self;
}
static const uint8_t option_picker_original[] = {0x6a, 0xff, 0x68, 0x21, 0x00, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("OptionPicker::Build", 0x756d60, option_picker_original, &option_picker_build, &g_option_pickers);

// ---- DragTool::Build(this, scope, name, owner, at, held, first, second) (0x683060): a screen-wide catcher for a drag from a point -----------
// thiscall, ret 0x1C, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x12F8410);
// what it shows (+0xD4, 0xCD2B30 of the game's 0x10EC9E8) heard for the scope once (0x1400128), its owner (+0xDC, told of it at +4) and
// the point: where it is from the main view's corner (the view 0x12F83F0's +0xDC: its left less its +0xD4, its top less its +0xD8, less
// the point; +0xE0) and the point three times (+0xE8 on). Its two handles (+0x108, +0x1B0: 0x6B3570 with 0xF51568, 0x6E and 0x6F, the
// game's pictures 0x12F840C and 0x12F8414, on the screen, first and second) each with this as its owner, neither pressed (+0x258,
// +0x264). It is the game's one (0x12F8404), as big as the screen on it (4); its step a half (+0x100); held when asked (+0x94 bit 20);
// and the mouse kept for the game's window (SetCapture of 0x13D3248).
static volatile long g_drag_tools;
static Window *__fastcall drag_tool_build(Window *self, void *, EditorScope *scope, Text *name, Window *owner, const float *at, uint8_t held,
                                          uint32_t first, uint32_t second) {
    g_drag_tools++;
    const uint32_t own_scope = 0x12f8410;
    name_window(self, own_scope, scope, name);
    call<void, uint32_t>(0xcd2b30, &self->at(0xd4), game(0x10ec9e8));
    self->at(0) = 0xf51470, self->at(4) = 0xf5145c, self->at(0xd4) = 0xf51454;
    self->at(0xdc) = (uint32_t)(uintptr_t)owner;
    {
        Window *const view = *(Window *const *)((uint8_t *)(uintptr_t)game(0x12f83f0) + 0xdc);
        const float top = kept((Exact)number(view, 0x80) - number(view, 0xd8));
        const Exact left = (Exact)number(view, 0x7c) - number(view, 0xd4);
        *(float *)&self->at(0xe0) = kept(left - at[0]);
        *(float *)&self->at(0xe4) = kept((Exact)top - at[1]);
    }
    for (uint32_t k = 0xe8; k < 0x100; k += 8) self->at(k) = ((const uint32_t *)at)[0], self->at(k + 4) = ((const uint32_t *)at)[1];
    uint32_t *const one = &self->at(0x108), *const two = &self->at(0x1b0);
    call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x6b3570, one, 0xf51568, 0x6e, game(0x12f840c), game(0x12f83f0), first);
    one[0] = 0xf513fc, one[1] = 0xf513d0, one[0x24 / 4] = 0xf513cc, one[0xa4 / 4] = (uint32_t)(uintptr_t)self;
    call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x6b3570, two, 0xf51568, 0x6f, game(0x12f8414), game(0x12f83f0), second);
    two[0] = 0xf51440, two[1] = 0xf51414, two[0x24 / 4] = 0xf51410, two[0xa4 / 4] = (uint32_t)(uintptr_t)self;
    *((uint8_t *)self + 0x258) = 0, *((uint8_t *)self + 0x264) = 0;
    listen_once(scope, own_scope, 0x1400128, 0xd4);
    ((Window *)(uintptr_t)self->at(0xdc))->at(4) = (uint32_t)(uintptr_t)self;
    *(Window **)(uintptr_t)0x12f8404 = self;
    {
        Window *const screen = (Window *)(uintptr_t)game(0x12f83f0);
        call<void, uint32_t, Window *, float *>(0x6b1640, self, 4, screen, (float *)&screen->at(0x7c));
    }
    self->at(0x100) = 0x3f000000, self->at(0x104) = 0;
    if (held) self->at(0x94) |= 0x100000;
    (*(int(__stdcall **)(uint32_t))(uintptr_t)0xf2634c)(((uint32_t(__cdecl *)())0xc08130)());
    return self;
}
static const uint8_t drag_tool_original[] = {0x6a, 0xff, 0x68, 0x76, 0x9f, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("DragTool::Build", 0x683060, drag_tool_original, &drag_tool_build, &g_drag_tools);

// ---- MapTiles::Build(this, scope, name, map, cells) (0x6B6AD0): a window over the park's map with its tables of tiles cleared -------------
// thiscall, ret 0x10, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x1305D98).
// Its tiles (+0xD4, 0x8FB150) and a reference empty (+0xDC: none, -1), what it shows (+0xE8, 0xCD2B30 of the game's 0x10EC9E8), the map
// (+0xF0), the cells (+0xF4), none counted (+0x60F8). Its two events heard for the scope once (0x1400128 of +0xE8, 0x1339FC4 of +0xD4).
// Then its first table of 0x800 all -1 (+0xF8), the next two all 0 (+0x20F8, +0x40F8), and the 0x10000 cells all 0.
static volatile long g_map_tiles;
static Window *__fastcall map_tiles_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t map, uint32_t *cells) {
    g_map_tiles++;
    const uint32_t own_scope = 0x1305d98;
    name_window(self, own_scope, scope, name);
    call<void>(0x8fb150, &self->at(0xd4));
    self->at(0xdc) = 0xf304f0, self->at(0xe0) = 0, self->at(0xe4) = 0xffffffff;
    call<void, uint32_t>(0xcd2b30, &self->at(0xe8), game(0x10ec9e8));
    self->at(0) = 0xf61310, self->at(4) = 0xf612f8, self->at(0xd4) = 0xf612ec, self->at(0xdc) = 0xf612e4, self->at(0xe8) = 0xf612dc;
    self->at(0xf0) = map, self->at(0xf4) = (uint32_t)(uintptr_t)cells, self->at(0x60f8) = 0;
    {
        EditorScope *const in = scope ? scope : *(EditorScope **)(uintptr_t)own_scope;
        if (!in->registered) {
            listen(in, 0x1400128, 0xe8);
            listen(in, 0x1339fc4, 0xd4);
        }
        if (!scope) registered_now(own_scope);
    }
    auto fill = [](volatile uint32_t *at, uint32_t n, uint32_t v) {
        for (uint32_t k = 0; k < n; k++) at[k] = v;
    };
    fill(&self->at(0xf8), 0x800, 0xffffffff);
    fill(&self->at(0x20f8), 0x800, 0);
    fill(&self->at(0x40f8), 0x800, 0);
    fill((volatile uint32_t *)(uintptr_t)self->at(0xf4), 0x10000, 0);
    return self;
}
static const uint8_t map_tiles_original[] = {0x6a, 0xff, 0x68, 0x8e, 0xef, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MapTiles::Build", 0x6b6ad0, map_tiles_original, &map_tiles_build, &g_map_tiles);

// ---- GrowingPanel::Build(this, scope, name, button, part) (0x8CBB10): a panel round one part, grown 40 at a time until the part fits -----
// thiscall, ret 0x10, gives this: its constructor. Made as a panel (0x63B780, given the button) with its full name in its scope (its
// kind's own at 0x1311628); the part (+0xD8). The screen's height (0x12F4618's +4) less 60 is the most. Each time round, 40 more: the
// part made 300 wide and as tall as the panel and that more, where it is; then put 30 in, as big as it is; the panel then as wide as
// the part and 40, as tall as it; until the part and 40 is less than the most.
static volatile long g_growing_panels;
static Window *__fastcall growing_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t button, Window *part) {
    g_growing_panels++;
    const uint32_t own_scope = 0x1311628;
    make_as(0x63b780, self, own_scope, scope, name, button);
    self->at(0) = 0xf7af30, self->at(4) = 0xf7af18, self->at(0xd8) = (uint32_t)(uintptr_t)part;
    if (!scope) registered_now(own_scope);
    const float most = kept((Exact)(int32_t)(((const uint32_t *)(uintptr_t)game(0x12f4618))[1] - 0x3c));
    float more = -40.0f;
    Window *w = (Window *)(uintptr_t)self->at(0xd8);
    do {
        more = kept((Exact)more + 40.0f);
        {
            const float x = number(w, 0x7c);
            const Exact y = number(w, 0x80);
            float sides[4] = {x, (float)y, kept((Exact)x + 300.0f), kept((Exact)number(self, 0x88) - number(self, 0x80) + more + y)};
            call<void, float *>(0x6afaf0, w, sides);
        }
        w = (Window *)(uintptr_t)self->at(0xd8);
        {
            float sides[4] = {30.0f, 0.0f, kept((Exact)number(w, 0x84) - number(w, 0x7c) + 30.0f), kept((Exact)number(w, 0x88) - number(w, 0x80))};
            call<void, uint32_t, Window *, float *>(0x6b1640, w, 6, self, sides);
        }
        {
            const Exact x = number(self, 0x7c), y = number(self, 0x80);
            Window *const p = (Window *)(uintptr_t)self->at(0xd8);
            float sides[4] = {(float)x, (float)y, kept((Exact)number(p, 0x84) - number(p, 0x7c) + 40.0f + x), kept((Exact)number(p, 0x88) - number(p, 0x80) + y)};
            call<void, float *>(0x6afaf0, self, sides);
        }
        w = (Window *)(uintptr_t)self->at(0xd8);
    } while ((Exact)number(w, 0x84) - number(w, 0x7c) + 40.0f >= (Exact)most);   // (not when either is no number)
    return self;
}
static const uint8_t growing_panel_original[] = {0x6a, 0xff, 0x68, 0xd4, 0x62, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GrowingPanel::Build", 0x8cbb10, growing_panel_original, &growing_panel_build, &g_growing_panels);

// ---- EightTicks::Build(this, scope, name, show) (0x997A30): a panel of the eight tick boxes of a show's settings -------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a panel (0x67DAC0, none more) with its full name in its scope (its kind's own at
// 0x1341384); the show (+0xDC). For each of the eight: whether the show has it (0x988800, +0xE0 on), its box (+0x100 on, 0x6ABD90)
// labelled with the game's text for it (0x10EEE70's, its +8, or none), keeping that whether (0x6ABD60, 1), put on the panel and as big
// as it says it is (its call 0x20), where it is.
static volatile long g_eight_ticks;
static Window *__fastcall eight_ticks_build(Window *self, void *, EditorScope *scope, Text *name, void *show) {
    g_eight_ticks++;
    const uint32_t own_scope = 0x1341384;
    make_as(0x67dac0, self, own_scope, scope, name, 0u);
    self->at(0) = 0xf803c0, self->at(4) = 0xf803a8, self->at(0xdc) = (uint32_t)(uintptr_t)show;
    if (!scope) registered_now(own_scope);
    for (uint32_t k = 0; k < 8; k++) {
        uint32_t *const has = &self->at(0xe0 + 4 * k);
        *has = call<uint8_t, uint32_t>(0x988800, (void *)(uintptr_t)self->at(0xdc), k);
        Window *&box = *(Window **)&self->at(0x100 + 4 * k);
        box = made(0x144, 0x6abd90);
        {
            const Text label(wide_or_none(*(const uint16_t *const *)((uint8_t *)(uintptr_t)game(0x10eee70 + 4 * k) + 8)));
            label_with(box, label);
        }
        call<void, uint32_t *, uint32_t>(0x6abd60, box, has, 1);
        add_to(box, self);
        uint32_t room[2];
        const float *const size = own<const float *, uint32_t *>(box, 0x20, room);
        const Exact x = number(box, 0x7c), y = number(box, 0x80);
        float sides[4] = {(float)x, (float)y, kept(x + size[0]), kept(y + size[1])};
        call<void, float *>(0x6afaf0, box, sides);
    }
    return self;
}
static const uint8_t eight_ticks_original[] = {0x6a, 0xff, 0x68, 0x42, 0xf0, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("EightTicks::Build", 0x997a30, eight_ticks_original, &eight_ticks_build, &g_eight_ticks);

// ---- ZooKeeperTool::Build(this, scope, name, thing) (0xBAB740): a tool over the park for a thing, with the zoo's helper made ready --------
// thiscall, ret 0xC, gives this: its constructor. Made as a tool (0x5F7C50, none more) with its full name in its scope (its kind's own at
// 0x13D063C); what hears for it (+0x11C), none yet (+0x120), the thing (+0x124), its state (+0x128 not set, +0x12C, +0x130 none, +0x140
// 2, +0x144 set, +0x145 not) and its bar (+0x148, 0x6A5E20: 0, 1, 0). The zoo's helper (0x1313C60, made by 0x8DD190 and readied by
// 0x800860 when it is not yet) told it is in use (0x1313C64 bit 4); unless it already was shown (bit 1) and the game has its window
// (0x10EDC40), the game says so (0x4797B0: 0x31), it is shown (bits 1 and 2) and told 0 (0x8DD380). The game's view is marked (+0x66A).
namespace {
uint8_t *zoo_helper() {
    if (!game(0x1313c60)) {
        if (void *const p = memory(0x88)) call<void, uint32_t, uint32_t, uint32_t>(0x8dd190, p, 0, 0, 0);
        if (!(*((const uint8_t *)(uintptr_t)game(0x1313c60) + 0x2c) & 1)) call<void>(0x800860, (void *)(uintptr_t)game(0x1313c60));
    }
    return (uint8_t *)(uintptr_t)game(0x1313c60);
}
}   // namespace
static volatile long g_zoo_keeper_tools;
static Window *__fastcall zoo_keeper_tool_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t thing) {
    g_zoo_keeper_tools++;
    const uint32_t own_scope = 0x13d063c;
    make_as(0x5f7c50, self, own_scope, scope, name, 0u, 0u, 0u);
    self->at(0x11c) = 0xf270f4, self->at(0x120) = 0, self->at(0x124) = thing;
    self->at(0) = 0xf9d8f0, self->at(4) = 0xf9d8d8, self->at(0x11c) = 0xf9d8c4;
    *((uint8_t *)self + 0x128) = 0, self->at(0x12c) = 0, self->at(0x130) = 0, self->at(0x140) = 2;
    *((uint8_t *)self + 0x144) = 1, *((uint8_t *)self + 0x145) = 0;
    call<void, uint32_t, uint32_t, uint32_t>(0x6a5e20, &self->at(0x148), 0, 1, 0);
    if (!scope) registered_now(own_scope);
    zoo_helper();
    *(volatile uint32_t *)(uintptr_t)0x1313c64 |= 0x10;
    uint8_t *const helper = zoo_helper();
    if (!(game(0x1313c64) & 2) || !game(0x10edc40)) {
        ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(0x31, 1);
        *(volatile uint32_t *)(uintptr_t)0x1313c64 |= 6;
        call<void, uint32_t>(0x8dd380, helper, 0);
    }
    *((uint8_t *)(uintptr_t)game(0x1103b6c) + 0x66a) = 1;
    return self;
}
static const uint8_t zoo_keeper_tool_original[] = {0x6a, 0xff, 0x68, 0x86, 0xbc, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ZooKeeperTool::Build", 0xbab740, zoo_keeper_tool_original, &zoo_keeper_tool_build, &g_zoo_keeper_tools);

// ---- RideModelView::Build(this, scope, name, ride, value) (0x4D4090): a 3D view of a ride's model, a coaster's set up for its train ------
// thiscall, ret 0x10, gives this: its constructor. Made as a model view (0x583EF0) with its full name in its scope (its kind's own at
// 0x12F4EBC): the ride's +0x40, its model (+0xA8's +0x34), none, and whether the ride is a coaster (the kind 0x12F5544). The ride
// (+0x270) and the value (+0x274); marked (+0x250) when the ride is also of the kind 0x12F5494. For a coaster whose track (its +0x6F4's
// kind data, 0xBB4280 then 0xBB3E70) has 3 or more trains (+1) and is of the type 0x15, the game's camera (0x1313C88) is set to 2
// (+0x20) and not moving (+0x24).
static volatile long g_ride_model_views;
static Window *__fastcall ride_model_view_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *ride, uint32_t value) {
    g_ride_model_views++;
    const uint32_t own_scope = 0x12f4ebc;
    uint8_t *const named = ride ? ride + 0x40 : nullptr;
    with_full_name(own_scope, scope, name, [&](const EditorScope *in, const Text *full) {
        const uint32_t model = *(const uint32_t *)(*(const uint8_t *const *)(ride + 0xa8) + 0x34);
        const uint32_t as_coaster = (uint32_t)(uintptr_t)part_of_kind(ride, 0x12f5544);
        const uint32_t coaster = (as_coaster & 0xffffff00u) | (as_coaster != 0);   // (the part's address with its low byte the answer)
        call<void, const EditorScope *, const Text *, uint8_t *, uint32_t, uint32_t, uint32_t>(0x583ef0, self, in, full, named, model, 0, coaster);
    });
    self->at(0) = 0xf33610, self->at(4) = 0xf335fc, self->at(0x11c) = 0xf335f4, self->at(0x124) = 0xf335ec;
    self->at(0x270) = (uint32_t)(uintptr_t)ride, self->at(0x274) = value;
    if (!scope) registered_now(own_scope);
    if (part_of_kind((void *)(uintptr_t)self->at(0x270), 0x12f5494)) *((uint8_t *)self + 0x250) = 1;
    if (const uint8_t *const coaster = part_of_kind(ride, 0x12f5544)) {
        void *const track = *(void *const *)(coaster + 0x6f4);
        auto data = [track] { return call<const uint8_t *>(0xbb3e70, call<void *>(0xbb4280, track)); };
        const uint8_t trains = data()[1];
        if (trains && trains >= 3 && data()[0] == 0x15) {
            uint8_t *const camera = (uint8_t *)(uintptr_t)game(0x1313c88);
            *(uint32_t *)(camera + 0x20) = 2, camera[0x24] = 0;
        }
    }
    return self;
}
static const uint8_t ride_model_view_original[] = {0x6a, 0xff, 0x68, 0xc4, 0x43, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("RideModelView::Build", 0x4d4090, ride_model_view_original, &ride_model_view_build, &g_ride_model_views);

// ---- TutorialFolderBar::Build(this, scope, name) (0xA24FE0): the tutorial maker's bar of Create, Clear, Load and Save -------------------
// thiscall, ret 8, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x1342730);
// four buttons (+0xD8 on, 0x67BE80: actions 0x15301A3D on, look 1), none more yet (+0xE8). Each named for its picture (0x67BB20) and
// told its tooltip, 90 wide and 30 tall from the left in turn. What the tutorial maker has open (0x1342708's 0xA1F810), when it has a
// window (0xA1A7D0), is kept (+0xE8) and put on it; and when there is one open its owner is told of it (its call 0xEC) and it is told
// to lay out (its call 0xE4).
static volatile long g_tutorial_folder_bars;
static Window *__fastcall tutorial_folder_bar_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_tutorial_folder_bars++;
    const uint32_t own_scope = 0x1342730;
    name_window(self, own_scope, scope, name);
    self->at(0xd4) = 0xf862e0;
    self->at(0) = 0xf88a28, self->at(4) = 0xf88a10, self->at(0xd4) = 0xf88a00;
    for (uint32_t k = 0; k < 4; k++) self->at(0xd8 + 4 * k) = (uint32_t)(uintptr_t)made(0x13c, 0x67be80, 0x15301a3du + k, 1u);
    self->at(0xe8) = 0;
    if (!scope) registered_now(own_scope);
    static const uint32_t pictures[4] = {0xf88d14, 0xf49c64, 0xf824a8, 0xf342e4}, tips[4] = {0xf88cec, 0xf88cc4, 0xf88ca0, 0xf88c7c};
    for (uint32_t k = 0; k < 4; k++) {
        Window *const button = (Window *)(uintptr_t)self->at(0xd8 + 4 * k);
        call<void, const char *>(0x67bb20, button, name_at(pictures[k]));
        {
            const Text tip(wide_text(name_at(tips[k])));
            call<void, const Text *>(0x6ae070, button, &tip);
        }
        float sides[4] = {90.0f * k, 0.0f, 90.0f * (k + 1), 30.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, button, 6, self, sides);
    }
    if (void *const open = call<void *>(0xa1f810, (void *)(uintptr_t)game(0x1342708))) {
        Window *const shown = call<Window *>(0xa1a7d0, open);
        self->at(0xe8) = (uint32_t)(uintptr_t)shown;
        if (shown) add_to(shown, self);
        if (void *const owner = (void *)(uintptr_t)self->at(0x3c)) own<void, Window *>(owner, 0xec, self);
        own<void>(self, 0xe4);
    }
    return self;
}
static const uint8_t tutorial_folder_bar_original[] = {0x6a, 0xff, 0x68, 0x1c, 0xb6, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TutorialFolderBar::Build", 0xa24fe0, tutorial_folder_bar_original, &tutorial_folder_bar_build, &g_tutorial_folder_bars);

// ---- OptionsDialog::Build(this, scope, name) (0x611460): the game's options dialog: a title, four pages and the tabs between them ---------
// thiscall, ret 8, gives this: its constructor. Made as a dialog (0x63A3A0, its place the game's 0x12FB264) with its full name in its
// scope (its kind's own at 0x12F571C); what it keeps (+0x154, 0x4535C0). Its title (+0x164: the text named 0xF41C5C, look 0x210) and
// its four pages each given the title (+0x168 0x608B40, +0x16C 0x608130, +0x170 0x610E30, +0x174 0x608E50), the tabs between them
// (+0x17C, 0x607670) and this its own (+0x18C). Each page put on it as big as it is and shown (0x6B0990); the first page given the
// tabs' choice (its second table's call 4); the tabs on it as big as they are (4); the title 160 by 20 on the tabs, its colour the
// game's 0x10EEA28; the dialog at 190, 200 as big as it was; then first in the game's list of dialogs (0x10EEA44; +0x184).
static volatile long g_options_dialogs;
static Window *__fastcall options_dialog_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_options_dialogs++;
    const uint32_t own_scope = 0x12f571c;
    const Parts part = {self};
    make_as(0x63a3a0, self, own_scope, scope, name, 0x12fb264u);
    call<void>(0x4535c0, &self->at(0x154));
    self->at(0) = 0xf41e00, self->at(4) = 0xf41de8, self->at(0xd4) = 0xf41de4, self->at(0xe8) = 0xf41dd0, self->at(0xf0) = 0xf41da4, self->at(0x154) = 0xf41d9c;
    part(0x164) = new_title_named(0xf41c5c, 0x210);
    part(0x168) = made(0x158, 0x608b40, part(0x164));
    part(0x16c) = made(0xe8, 0x608130, part(0x164));
    part(0x170) = made(0x3ec, 0x610e30, part(0x164));
    part(0x174) = made(0x154, 0x608e50, part(0x164));
    part(0x17c) = made(0xe4, 0x607670, part(0x168), part(0x16c), part(0x170), part(0x174), part(0x164));
    self->at(0x18c) = (uint32_t)(uintptr_t)self;
    if (!scope) registered_now(own_scope);
    auto as_big = [](Window *w, Window *on, uint32_t how) {
        float sides[4] = {0.0f, 0.0f, kept((Exact)number(w, 0x84) - number(w, 0x7c)), kept((Exact)number(w, 0x88) - number(w, 0x80))};
        call<void, uint32_t, Window *, float *>(0x6b1640, w, how, on, sides);
    };
    for (uint32_t at : {0x168u, 0x16cu, 0x170u, 0x174u}) {
        as_big(part(at), self, 6);
        call<void>(0x6b0990, part(at));
    }
    {
        void *const second = (uint8_t *)part(0x168) + 4;
        own<void, uint32_t>(second, 4, part(0x17c)->at(0xd4));
    }
    as_big(part(0x17c), self, 4);
    {
        float sides[4] = {0.0f, 0.0f, 160.0f, 20.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x164), 6, part(0x17c), sides);
    }
    part(0x164)->at(0xe0) = game(0x10eea28);
    {
        float sides[4] = {190.0f, 200.0f, kept((Exact)number(self, 0x84) - number(self, 0x7c) + 190.0f), kept((Exact)number(self, 0x88) - number(self, 0x80) + 200.0f)};
        call<void, float *>(0x6afaf0, self, sides);
    }
    join((Link *)&self->at(0x184), (Link *)(uintptr_t)game(0x10eea44));
    return self;
}
static const uint8_t options_dialog_original[] = {0x6a, 0xff, 0x68, 0x2d, 0xa9, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("OptionsDialog::Build", 0x611460, options_dialog_original, &options_dialog_build, &g_options_dialogs);

// ---- ThemeChoices::Build(this, scope, name, value, list, blank) (0x4DD260): a panel of buttons for the themes in a list, two to a column --
// thiscall, ret 0x14, gives this: its constructor. Made as a panel (0x63B780, given the window manager's +0x2C, the manager made if need
// be) with its full name in its scope (its kind's own at 0x12F4F14). For each entry of the list whose object is a theme (the kind
// 0x1310F90) that may be shown (0x981700 of its +0x44): a button (0x837060) named by the theme's name (+0xBC) in this window, given the
// theme and the value (0x8362D0). With `blank`, one more named "Blank" with none. Each button put by its number halved (n) and what is
// left (m): 25 + 50n across, 50 - 50m down, as big as it is; the panel as wide as the widest button's right side and 8, as tall as it was.
static volatile long g_theme_choices;
static Window *__fastcall theme_choices_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t value, const uint32_t *list,
                                              uint8_t blank) {
    g_theme_choices++;
    const uint32_t own_scope = 0x12f4f14;
    with_full_name(own_scope, scope, name, [self](const EditorScope *in, const Text *full) {
        const uint32_t place = *(const uint32_t *)(manager() + 0x2c);
        call<void, const EditorScope *, const Text *, uint32_t>(0x63b780, self, in, full, place);
    });
    self->at(0) = 0xf344b8, self->at(4) = 0xf344a0;
    if (!scope) registered_now(own_scope);
    int32_t count = -1;
    float widest = 0.0f;
    auto place = [&](Window *b) {
        call<void, uint32_t>(0x8362d0, b, value);
        const int32_t across_n = count / 2, down_n = count % 2;
        const Exact down = 50.0f - (Exact)down_n * 50.0f, across = (Exact)across_n * 50.0f + 25.0f;
        const float tall = kept((Exact)number(b, 0x88) - number(b, 0x80));
        float sides[4] = {kept(across), kept(down), kept((Exact)number(b, 0x84) - number(b, 0x7c) + across), kept((Exact)tall + down)};
        call<void, uint32_t, Window *, float *>(0x6b1640, b, 6, self, sides);
        if (number(b, 0x84) > widest) widest = number(b, 0x84);
    };
    for (const uint32_t *node = (const uint32_t *)(uintptr_t)list[0]; *node && node; node = (const uint32_t *)(uintptr_t)*node) {
        const uint8_t *const handle = *(const uint8_t *const *)((uint8_t *)(uintptr_t)node[2] + 4);
        if (!*(const uint32_t *)(handle + 0xc)) continue;
        uint8_t *const theme = part_of_kind(*(void *const *)(handle + 0xc), 0x1310f90);
        if (!theme || !call<uint8_t>(0x981700, theme + 0x44)) continue;
        count++;
        Window *b = nullptr;
        if (void *const p = memory(0x1a4)) {
            Text full;
            const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, (const Text *)(theme + 0xbc), self, game(own_scope));
            b = call<Window *, uint32_t, const Text *, uint8_t *, uint32_t>(0x837060, p, 0, named, theme, 0);
        }
        place(b);
    }
    if (blank) {
        count++;
        place(new_named_in(self, own_scope, 0x1a4, 0xf345ac, 0x837060, 0u, 0u));
    }
    const Exact x = number(self, 0x7c), y = number(self, 0x80);
    float sides[4] = {(float)x, (float)y, kept(x + widest + 8.0f), kept((Exact)number(self, 0x88) - number(self, 0x80) + y)};
    call<void, float *>(0x6afaf0, self, sides);
    return self;
}
static const uint8_t theme_choices_original[] = {0x6a, 0xff, 0x68, 0xeb, 0x57, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThemeChoices::Build", 0x4dd260, theme_choices_original, &theme_choices_build, &g_theme_choices);

// ---- ThingSlider::Build(this, scope, name, thing, owner) (0xACF690): a panel with a label, a slider for one of a thing's values and a button
// thiscall, ret 0x10, gives this: its constructor. Made as a panel (0x67DAC0, 1) with its full name in its scope (its kind's own at
// 0x13CE4B4); what hears for it (+0xDC; +0xE4), what it shows (+0xE8, 0xCD2B30 of the game's 0x10EC9E8) and a reference to the thing kept
// as its own kind (+0xF0, the kind 0xF93B58); the owner (+0x10C). Its label (+0x110, 0x6AB2A0, look 0x210) and slider (+0x114,
// 0x6A8D00, 0x5800), nothing more (+0x118); the owner told of it (its call 0x100: 1 and +0xE4). Both put on it; the slider from
// -31.4 to 31.4 in steps of 0.1 (0x6A82D0), 1 and 1 (0x6A7920), showing the thing's +0x40 (0x6A8300). Its tooltip the text named
// 0xF94C1C; its button (+0x12C, 0x67BE80 named 0xF94108 in this window: action 0x14, look 1) with its look, the game's pictures
// 0x1304F94 and 0x13038DC and the tooltip named 0xF940F0, at the right of 140 and 5 down, as big as it is.
static volatile long g_thing_sliders;
static Window *__fastcall thing_slider_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *thing, uint8_t *owner) {
    g_thing_sliders++;
    const uint32_t own_scope = 0x13ce4b4;
    const Parts part = {self};
    make_as(0x67dac0, self, own_scope, scope, name, 1u);
    self->at(0xdc) = 0xf270f4, self->at(0xe0) = 0, self->at(0xe4) = 0xf93e50;
    call<void, uint32_t>(0xcd2b30, &self->at(0xe8), game(0x10ec9e8));
    self->at(0xe8) = 0xf94d64;
    self->at(0) = 0xf94c70, self->at(4) = 0xf94c58, self->at(0xdc) = 0xf94c44, self->at(0xe4) = 0xf94c3c;
    KindReference *const ref = (KindReference *)&self->at(0xf0);
    ref->to.calls = 0xf26ae0, ref->to.owner = &ref->to;
    refer(&ref->to, call<uint8_t *>(0x805700, thing));
    ref->to.calls = 0xf93b58, ref->as_kind = thing, ref->looked = 1;
    self->at(0x10c) = (uint32_t)(uintptr_t)owner;
    part(0x110) = new_text(0x210);
    part(0x114) = made(0x10c, 0x6a8d00, 0x5800u);
    self->at(0x118) = 0;
    own<void, uint32_t, uint32_t *>((void *)(uintptr_t)self->at(0x10c), 0x100, 1, &self->at(0xe4));
    part.add(0x110);
    part.add(0x114);
    call<void, uint32_t, uint32_t, uint32_t>(0x6a82d0, part(0x114), 0xc1fb53ce, 0x41fb53ce, 0x3dcccccd);
    call<void, uint32_t, uint32_t>(0x6a7920, part(0x114), 1, 1);
    call<void, uint8_t *>(0x6a8300, part(0x114), (uint8_t *)ref->as_kind + 0x40);
    {
        const NamedText tip(0xf94c1c);
        const Text text(wide_or_none((const uint16_t *)(uintptr_t)tip.found[2]));
        call<void, const Text *>(0x6ae070, self, &text);
    }
    part(0x12c) = new_named_in(self, own_scope, 0x13c, 0xf94108, 0x67be80, 0x14u, 1u);
    Window *const button = part(0x12c);
    call<void, uint32_t>(0x67a7a0, button, 1);
    call<void, uint32_t, uint32_t>(0x67b4b0, part(0x12c), 0x1304f94, 0);
    call<void, uint32_t, uint32_t>(0x67b800, part(0x12c), game(0x13038dc), 1);
    {
        const NamedText tip(0xf940f0);
        call<void, const uint32_t *>(0xbd14e0, &part(0x12c)->at(0x9c), tip.found);
    }
    {
        Window *const w = part(0x12c);
        const Exact left = 140.0f - ((Exact)number(w, 0x84) - number(w, 0x7c));
        float sides[4] = {kept(left), 5.0f, kept((Exact)number(w, 0x84) - number(w, 0x7c) + left), kept((Exact)number(w, 0x88) - number(w, 0x80) + 5.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, w, 6, self, sides);
    }
    return self;
}
static const uint8_t thing_slider_original[] = {0x6a, 0xff, 0x68, 0x3d, 0xa0, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThingSlider::Build", 0xacf690, thing_slider_original, &thing_slider_build, &g_thing_sliders);

// ---- FileDialog::Build(this, scope, name, saving, folder, kind, how, file) (0x688E50): the load and save dialog ----------------------------
// thiscall, ret 0x1C, gives this: its constructor; the file name given by value is let go at the end. Made as a dialog (0x644170,
// given `how`) with its full name in its scope (its kind's own at 0x12F8454); what it shows (+0x158, 0xCD2B30 of the game's 0x10EC9E8).
// Its content (+0x160, 0x687480 "ContentWindow") and a frame (+0x164, 0x686720); no name box yet (+0x170); the folder and kind kept
// (+0x188, +0x198), the name empty (+0x194), two lists of its own (+0x19C, +0x234: 0x6A5E20), the rest cleared and whether it saves
// (+0x2E4). Its events known to its scope (0x1400128, at +0x158). Three buttons on the content, a pixel down, at 300, 334 and 368:
// load or save (+0x178, action 0x14, a little faded, its icon a copy of the game's save or load picture), cancel (+0x17C, 0x15) and
// delete (+0x180), each with the game's 0x12F87C4 picture. The button row (+0x174, 0x688280, told of the three, of saving and of this)
// in the game's 0x10EED94 colour from 8, 6 to the first button, 24 tall; under the first button the label "ScanningArea" (+0x184),
// 8 to 408 and 18 tall; when saving, the name box (+0x170, 0x6846F0 "FilenameEdit", any of " _.,'!()[]-+=#;" allowed, its text the
// name) under that, from 6. Under the last of them the list's border (+0x16C, to 408, 234 tall with the name box's height taken off
// when there is one, 0x6B0230 of the game's 0x12FE624) and in it the list (+0x168, 0x687100, 1 in, 400 wide). The content on it as
// big as it is, given 4 (its call 0xF0) and its owner told of it; it as big as its frame says, and in the middle of the screen. The
// game's shared file finder made once (0x12F8434, 0xBFACB0 of the screen's size); and the one for this folder (+0x2E0, 0x456200, or a
// new one, 0x455F80, given the folder).
static int32_t rounded(float v) {   // as the FPU rounds, to a whole number
    int64_t n;
    __asm__("fistpll %0" : "=m"(n) : "t"((Exact)v) : "st");
    return (int32_t)n;
}
static volatile long g_file_dialogs;
static Window *__fastcall file_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t saving, const Text *folder,
                                            const Text *kind, uint32_t how, TextBlock *file) {
    g_file_dialogs++;
    const uint32_t own_scope = 0x12f8454;
    const Parts part = {self};
    with_full_name(own_scope, scope, name, [self, how](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *, uint32_t>(0x644170, self, in, full, how);
    });
    self->at(0x154) = 0xf2dfd4;
    call<void, uint32_t>(0xcd2b30, &self->at(0x158), game(0x10ec9e8));
    self->at(0) = 0xf52408, self->at(4) = 0xf523f0, self->at(0xd4) = 0xf523ec, self->at(0xe8) = 0xf523d8, self->at(0xf0) = 0xf523ac;
    self->at(0x154) = 0xf523a8, self->at(0x158) = 0xf523a0;
    part(0x160) = new_named_in(self, own_scope, 0xd4, 0xf52390, 0x687480);
    part(0x164) = made(0xdc, 0x686720);
    self->at(0x170) = 0;
    self->at(0x188) = (uint32_t)(uintptr_t)folder->shared();
    self->at(0x18c) = 0, self->at(0x190) = 0;
    self->at(0x194) = (uint32_t)(uintptr_t)no_wide_text();
    self->at(0x198) = (uint32_t)(uintptr_t)kind->shared();
    call<void, uint32_t, uint32_t, uint32_t>(0x6a5e20, &self->at(0x19c), 0, 1, 1);
    call<void, uint32_t, uint32_t, uint32_t>(0x6a5e20, &self->at(0x234), 0, 1, 1);
    uint8_t *const bytes = (uint8_t *)self;
    bytes[0x2cc] = 1, self->at(0x2d0) = 0, self->at(0x2d4) = 0, bytes[0x2d8] = 0, self->at(0x2dc) = 0, self->at(0x2e0) = 0;
    bytes[0x2e4] = (uint8_t)saving, bytes[0x2e5] = 0;
    listen_once(scope, own_scope, 0x1400128, 0x158);
    auto button = [&](uint32_t at, float left) {
        Window *const b = part(at);
        float sides[4] = {left, 1.0f, kept((Exact)number(b, 0x84) - number(b, 0x7c) + left), kept((Exact)number(b, 0x88) - number(b, 0x80) + 1.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, b, 6, part(0x160), sides);
    };
    part(0x178) = new_named_in(self, own_scope, 0x13c, 0xf52384, 0x67be80, 0x14u, 1u);
    call<void, uint32_t>(0x67a8a0, part(0x178), 0x3f19999a);
    call<void, uint32_t>(0x67a7a0, part(0x178), 1);
    uint32_t icon[16];
    call<void, uint32_t>(0xbd1800, icon, (uint8_t)saving ? 0x12fc030u : 0x13056b0u);
    icon[0] = 0xf27390;
    call<void, uint32_t *, uint32_t>(0x67b4b0, part(0x178), icon, 1);
    call<void, uint32_t, uint32_t>(0x67b800, part(0x178), game(0x12f87c4), 1);
    button(0x178, 300.0f);
    part(0x17c) = new_named_in(self, own_scope, 0x13c, 0xf4f730, 0x67be80, 0x15u, 1u);
    call<void, uint32_t>(0x67a7a0, part(0x17c), 1);
    call<void, uint32_t, uint32_t>(0x67b4b0, part(0x17c), 0x12fad94, 1);
    call<void, uint32_t, uint32_t>(0x67b800, part(0x17c), game(0x12f87c4), 1);
    button(0x17c, 334.0f);
    part(0x180) = new_named_in(self, own_scope, 0x13c, 0xf343f0, 0x67be80, 0x2e796fbfu, 1u);
    call<void, uint32_t>(0x67a7a0, part(0x180), 1);
    call<void, uint32_t, uint32_t>(0x67b4b0, part(0x180), 0x12fa598, 1);
    call<void, uint32_t, uint32_t>(0x67b800, part(0x180), game(0x12f87c4), 1);
    button(0x180, 368.0f);
    const float row_right = kept((Exact)number(part(0x178), 0x7c) - 8.0f);
    part(0x174) = new_named_in(self, own_scope, 0x128, 0xf52370, 0x688280, part(0x178), part(0x17c), part(0x180), saving, self);
    part(0x174)->at(0xe0) = game(0x10eed94);
    {
        float sides[4] = {8.0f, 6.0f, kept((Exact)row_right + 8.0f), 24.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x174), 6, part(0x160), sides);
    }
    part(0x184) = new_named_in(self, own_scope, 0x118, 0xf52360, 0x6ab2a0, 0x210u);
    auto under = [&](Window *w, Window *below, float left) {
        const Exact top = (Exact)number(below, 0x88) + 4.0f;
        float sides[4] = {left, kept(top), 408.0f, kept(top + 18.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, w, 6, part(0x160), sides);
    };
    under(part(0x184), part(0x178), 8.0f);
    if ((uint8_t)saving) {
        if (file != (TextBlock *)(uintptr_t)self->at(0x194)) {
            let_go((TextBlock *)(uintptr_t)self->at(0x194));
            self->at(0x194) = (uint32_t)(uintptr_t)file, file->holders++;
        }
        part(0x170) = new_named_in(self, own_scope, 0x220, 0xf52350, 0x6846f0, game(0xf516dc) | 0x20, 0u);
        Window *const box = part(0x170);
        let_go((TextBlock *)(uintptr_t)box->at(0x130));
        box->at(0x130) = (uint32_t)(uintptr_t)wide_text((const char *)0xf52340);
        part(0x170)->at(0x124) = (uint32_t)(uintptr_t)&self->at(0x194);
        {
            const NamedText tip(0xf52330);
            call<void, const uint32_t *>(0xbd14e0, &part(0x170)->at(0x9c), tip.found);
        }
        under(part(0x170), part(0x184), 6.0f);
    }
    part(0x16c) = new_named_in(self, own_scope, 0xd4, 0xf52320, 0x6af7e0);
    Exact top;
    float tall;
    if ((uint8_t)saving) {
        Window *const box = part(0x170);
        const float box_tall = kept((Exact)number(box, 0x88) - number(box, 0x80) + 4.0f);
        top = (Exact)number(box, 0x88) + 4.0f;
        tall = kept(234.0f - (Exact)box_tall);
    } else {
        top = (Exact)number(part(0x184), 0x88) + 4.0f;
        tall = 234.0f;
    }
    {
        float sides[4] = {6.0f, kept(top), 408.0f, kept(((Exact)tall + top) + 2.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x16c), 6, part(0x160), sides);
    }
    call<void, uint32_t, uint32_t>(0x6b0230, part(0x16c), 0x12fe624, 0);
    part(0x168) = new_named_in(self, own_scope, 0x184, 0xf52318, 0x687100, self);
    {
        float sides[4] = {1.0f, 1.0f, 401.0f, kept((Exact)tall + 1.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x168), 6, part(0x16c), sides);
    }
    {
        Window *const content = part(0x160);
        float sides[4] = {0.0f, 0.0f, kept((Exact)number(content, 0x84) - number(content, 0x7c)), kept((Exact)number(content, 0x88) - number(content, 0x80))};
        call<void, uint32_t, Window *, float *>(0x6b1640, content, 6, self, sides);
        own<void, uint32_t>(content, 0xf0, 0x40800000);
        if (void *const owner = (void *)(uintptr_t)content->at(0x3c)) own<void, Window *>(owner, 0xec, content);
    }
    {
        float room[2];
        const float *const size = own<const float *, float *>(part(0x164), 0x20, room);
        float sides[4] = {0.0f, 0.0f, size[0], size[1]};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x164), 4, self, sides);
    }
    {
        Window *const s = screen();
        const Exact wide = (Exact)number(self, 0x84) - number(self, 0x7c), high = (Exact)number(self, 0x88) - number(self, 0x80);
        const float screen_wide = kept((Exact)number(s, 0x84) - number(s, 0x7c));
        const float spare_high = kept((Exact)number(s, 0x88) - number(s, 0x80) - high);
        const Exact left = ((Exact)screen_wide - wide) * 0.5f, upper = (Exact)spare_high * 0.5f;
        const Exact wide2 = (Exact)number(self, 0x84) - number(self, 0x7c);
        const float high2 = kept((Exact)number(self, 0x88) - number(self, 0x80));
        float sides[4] = {kept(left), kept(upper), kept(wide2 + left), kept((Exact)high2 + upper)};
        call<void, float *>(0x6afaf0, self, sides);
    }
    if (!game(0x12f8434)) {
        const int32_t high = rounded(*(const float *)0x10eed7c), wide = rounded(*(const float *)0x10eed78);
        *(uint32_t *)0x12f8434 =
            ((uint32_t(__fastcall *)(uint32_t, int32_t, int32_t, uint32_t, uint32_t, uint32_t))0xbfacb0)(2, wide, high, 1, 0, 1);
    }
    {
        uint8_t *finder = call<uint8_t *>(0x456200, &self->at(0x188));
        self->at(0x2e0) = (uint32_t)(uintptr_t)finder;
        if (!finder) {
            void *const p = memory(0x10);
            finder = p ? call<uint8_t *>(0x455f80, p) : nullptr;
            self->at(0x2e0) = (uint32_t)(uintptr_t)finder;
            TextBlock *&kept_name = *(TextBlock **)(finder + 8);
            TextBlock *const mine = (TextBlock *)(uintptr_t)self->at(0x188);
            if (mine != kept_name) {
                let_go(kept_name);
                kept_name = mine, mine->holders++;
            }
        }
    }
    call<void>(0xbd1880, icon);
    let_go(file);
    return self;
}
static const uint8_t file_dialog_original[] = {0x6a, 0xff, 0x68, 0x07, 0xad, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FileDialog::Build", 0x688e50, file_dialog_original, &file_dialog_build, &g_file_dialogs);

// a button for a theme kept by a reference (as the kind 0x1310F90): with one, its picture (+0xCC's +0x58, 0x67B3C0), faded when the
// button's picture is over 40 wide, pressable; its tooltip the theme's name (its +0x44's call 8), with " : " and how many there are (its
// +0x40's call 0, 0x6BEF60) when there are any. Then its pictures the game's 0x12FDEF4 and 0x12FC0C4 (0x67B710).
static void show_theme(Window *self, KeptPart *kept_theme) {
    if (uint8_t *const t = kept_theme->get(0x1310f90)) {
        call<void, uint32_t, uint32_t>(0x67b3c0, self, *(const uint32_t *)(*(const uint8_t *const *)(t + 0xcc) + 0x58), 0);
        const uint8_t *const picture = *(const uint8_t *const *)(call<const uint8_t *>(0x67ab30, self) + 0xc);
        call<void, uint32_t>(0x67a8a0, self, !(*(const float *)(picture + 8) <= 40.0f) ? 0x3ed00000u : 0x3f800000u);
        call<void, uint32_t>(0x67a7a0, self, 1);
        if (own<int32_t>(kept_theme->get(0x1310f90) + 0x40, 0) > 0) {
            const int32_t n = own<int32_t>(kept_theme->get(0x1310f90) + 0x40, 0);
            Text number;
            const Text *const counted = ((const Text *(__fastcall *)(Text *, int32_t))0x6bef60)(&number, n);
            Text called, with_mark, whole;
            const Text *const named = own<const Text *, Text *>(kept_theme->get(0x1310f90) + 0x44, 8, &called);
            call<void, Text *, const char *>(0x403be0, (void *)named, &with_mark, (const char *)0xf2cba4);
            call<void, const Text *>(0x6ae070, self, call<const Text *, Text *, const Text *>(0x403bb0, &with_mark, &whole, counted));
        } else {
            Text called;
            call<void, const Text *>(0x6ae070, self, own<const Text *, Text *>(kept_theme->get(0x1310f90) + 0x44, 8, &called));
        }
    }
    {
        const uint32_t a = game(0x12fdef4), b = game(0x12fc0c4);
        call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, self, a, a, b, b, b, a, 1);
    }
}

// ---- ThemeButton::Build(this, scope, name, theme, value) (0x837060): a button for a theme, with its picture and its name for a tooltip -----
// thiscall, ret 0x10, gives this: its constructor. Made as a button (0x67BE80: no action, look 4) with its full name in its scope (its
// kind's own at 0x130B624). What it keeps (+0x13C, 0x441030; +0x14C, 0x620DD0), an empty list (+0x15C), what it hears (+0x16C, 0x483DB0
// of the game's 0x1305DD8 or 0x6C1DA0's, its +0x40); the theme referred to as one (+0x17C, the kind 0x1310F90), the theme's +0x91 (1
// with none, +0x198), the value (+0x19C), nothing yet (+0x1A0). With a theme: its picture (+0xCC's +0x58, 0x67B3C0), faded when the
// button's picture is over 40 wide, pressable; its tooltip the theme's name (its +0x44's call 8), with " : " and how many there are
// (its +0x40's call 0, 0x6BEF60) when there are any. Its pictures the game's 0x12FDEF4 and 0x12FC0C4 (0x67B710); the game's 0x440FD0
// asked about 0x21 when there is a theme; and with a theme it is last in the theme's list of buttons (+0x9C; at +0x160).
static volatile long g_theme_buttons;
static Window *__fastcall theme_button_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *theme, uint32_t value) {
    g_theme_buttons++;
    const uint32_t own_scope = 0x130b624;
    make_as(0x67be80, self, own_scope, scope, name, 0u, 4u);
    call<void>(0x441030, &self->at(0x13c));
    call<void>(0x620dd0, &self->at(0x14c));
    self->at(0x15c) = 0xf3cf10, self->at(0x168) = (uint32_t)(uintptr_t)&self->at(0x15c), self->at(0x160) = 0, self->at(0x164) = 0;
    {
        uint32_t found = game(0x1305dd8);
        if (!found) found = ((uint32_t(__cdecl *)())0x6c1da0)();
        call<void, uint32_t>(0x483db0, &self->at(0x16c), found ? found + 0x40 : 0);
    }
    self->at(0x15c) = 0xf771dc, self->at(0x13c) = 0xf771d8, self->at(0x16c) = 0xf771d4;
    self->at(0) = 0xf770d0, self->at(4) = 0xf770bc, self->at(0xd4) = 0xf770a8, self->at(0xdc) = 0xf770a4, self->at(0x14c) = 0xf770a0;
    KindReference *const ref = (KindReference *)&self->at(0x17c);
    ref->to.calls = 0xf26ae0, ref->to.owner = &ref->to;
    refer(&ref->to, call<uint8_t *>(0x805700, theme));
    ref->to.calls = 0xf3815c, ref->as_kind = theme, ref->looked = 1;
    self->at(0x198) = theme ? theme[0x91] : 1;
    self->at(0x19c) = value, self->at(0x1a0) = 0;
    if (!scope) registered_now(own_scope);
    KeptPart *const kept_theme = (KeptPart *)ref;
    show_theme(self, kept_theme);
    if (kept_theme->get(0x1310f90) && call<uint8_t, uint32_t>(0x43ffb0, ((void *(__cdecl *)())0x440fd0)(), 0x21)) kept_theme->get(0x1310f90);
    if (theme) {
        Link *const list = *(Link **)(theme + 0x9c);
        Link *const mine = (Link *)&self->at(0x160);
        mine->before = list->before, list->before->next = mine, mine->next = list, list->before = mine;
    }
    return self;
}
static const uint8_t theme_button_original[] = {0x6a, 0xff, 0x68, 0x62, 0x01, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThemeButton::Build", 0x837060, theme_button_original, &theme_button_build, &g_theme_buttons);

// ---- ThemeItemButton::Build(this, scope, name, item, place, value) (0xA86820): a button for a theme's item, the theme found from the item --
// thiscall, ret 0x14, gives this: its constructor. Made as a button (0x67BE80: no action, look 4) with its full name in its scope (its
// kind's own at 0x13CDED8); the item (+0x13C) and the value (+0x140); a reference to nothing yet (+0x144), then given the theme the item
// is in at the place (0xAADEE0) by way of a reference made for it (0x532A80; let go, 0x40F730). Then as any theme's button (show_theme).
static volatile long g_theme_item_buttons;
static Window *__fastcall theme_item_button_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t item, uint32_t place, uint32_t value) {
    g_theme_item_buttons++;
    const uint32_t own_scope = 0x13cded8;
    make_as(0x67be80, self, own_scope, scope, name, 0u, 4u);
    self->at(0) = 0xf910c0, self->at(4) = 0xf910a8, self->at(0xd4) = 0xf91094, self->at(0xdc) = 0xf91090;
    self->at(0x13c) = item, self->at(0x140) = value;
    uint32_t *const ref = &self->at(0x144);
    in_place::reference_null(ref);
    ref[0] = 0xf3815c, ref[5] = 0, ((uint8_t *)ref)[0x18] = 1;
    if (!scope) registered_now(own_scope);
    {
        void *const theme = ((void *(__fastcall *)(uint32_t, uint32_t))0xaadee0)(place, item);
        uint32_t made[7];
        in_place::reference_to(made, theme);
        made[0] = 0xf3815c, made[5] = (uint32_t)(uintptr_t)theme, ((uint8_t *)made)[0x18] = 1;
        call<void, uint32_t *>(0x532a80, ref, made);
        call<void>(0x40f730, made);
    }
    show_theme(self, (KeptPart *)ref);
    return self;
}
static const uint8_t theme_item_button_original[] = {0x6a, 0xff, 0x68, 0xa2, 0x4c, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThemeItemButton::Build", 0xa86820, theme_item_button_original, &theme_item_button_build, &g_theme_item_buttons);

// ---- MusicNamePanel::Build(this, scope, name, place, thing) (0x4EC9A0): a thing's name box, with its music's picture and button beside it --
// thiscall, ret 0x10, gives this: its constructor. Made as a panel (0x63B780, given `place`) with its full name in its scope (its kind's
// own at 0x12F4FD8); what hears for it (+0xD8; +0xDC, 0x6AF6C0) and what it shows (+0xFC, 0xCD2B30 of the game's 0x10EC9E8). The thing
// (+0x108), an empty name (+0x10C), the thing's music part (+0x110, the kind 0x12F51B4), nothing (+0x114). Its name box (+0x118, 0x6846F0
// "Name", the game's 0xF516DC flags), another empty text (+0x11C), a picture (+0x120, 0x69A280 of 0x1300358), a music button (+0x124,
// 0x53BF80 "Music", told of +0xD8) and a text (+0x128, look 8). Its two events known to its scope (0x1305D04 at +0xDC, 0x1400128 at
// +0xFC) once. Its name the thing's (0x4C0850), the box's text; what hears the box (+0x104, 0x6AF710); the box from 30, 70 to 250, 90;
// the music's +0x40 when the game's 0x12F4F54 is there (+0x114). With a music part: the picture on it (how 7) 10 above the box's own
// height over it, in the middle of the box's height; the button after it, 2 on, as high as the picture is put; the button to the box's
// right and as tall. It as wide as the box's right and 10; the text across it less 5, 30 tall, empty (0x4D7E70).
static volatile long g_music_name_panels;
static Window *__fastcall music_name_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t place, void *thing) {
    g_music_name_panels++;
    const uint32_t own_scope = 0x12f4fd8;
    const Parts part = {self};
    with_full_name(own_scope, scope, name, [self, place](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *, uint32_t>(0x63b780, self, in, full, place);
    });
    self->at(0xd8) = 0xf33924;
    call<void, Window *>(0x6af6c0, &self->at(0xdc), self);
    call<void, uint32_t>(0xcd2b30, &self->at(0xfc), game(0x10ec9e8));
    self->at(0xfc) = 0xf35834;
    self->at(0) = 0xf35888, self->at(4) = 0xf35870, self->at(0xd8) = 0xf35868, self->at(0xdc) = 0xf3583c;
    self->at(0x108) = (uint32_t)(uintptr_t)thing;
    self->at(0x10c) = (uint32_t)(uintptr_t)no_wide_text();
    self->at(0x110) = (uint32_t)(uintptr_t)part_of_kind(thing, 0x12f51b4);
    self->at(0x114) = 0;
    part(0x118) = new_named_in(self, own_scope, 0x220, 0xf2a894, 0x6846f0, game(0xf516dc), 0u);
    self->at(0x11c) = (uint32_t)(uintptr_t)no_wide_text();
    part(0x120) = made(0xd4, 0x69a280, 0x1300358u, 1u);
    part(0x124) = new_named_in(self, own_scope, 0x5a8, 0xf343cc, 0x53bf80, &self->at(0xd8));
    part(0x128) = made(0x118, 0x6ab2a0, 8u);
    {
        EditorScope *const in = scope ? scope : *(EditorScope **)(uintptr_t)own_scope;
        if (!in->registered) {
            listen(in, 0x1305d04, 0xdc);
            listen(in, 0x1400128, 0xfc);
        }
        if (!scope) registered_now(own_scope);
    }
    {
        TextBlock *const named = *call<TextBlock **>(0x4c0850, thing);
        TextBlock *&mine = *(TextBlock **)&self->at(0x10c);
        if (named != mine) {
            let_go(mine);
            mine = named, named->holders++;
        }
    }
    Window *const box = part(0x118);
    box->at(0x124) = (uint32_t)(uintptr_t)&self->at(0x10c);
    {
        void *const p = memory(0x20);
        self->at(0x104) = p ? (uint32_t)(uintptr_t)call<void *, Window *, uint32_t *>(0x6af710, p, part(0x118), &self->at(0xdc)) : 0;
    }
    {
        float sides[4] = {30.0f, 70.0f, 250.0f, 90.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x118), 6, self, sides);
    }
    if (const uint32_t music = game(0x12f4f54)) self->at(0x114) = *(const uint32_t *)(uintptr_t)(music + 0x40);
    if (self->at(0x110)) {
        Window *const b = part(0x118), *const picture = part(0x120);
        const float above = kept((Exact)number(b, 0x80) - ((Exact)number(b, 0x88) - number(b, 0x80)) - 10.0f);
        {
            const Exact y = ((Exact)number(b, 0x88) - number(b, 0x80) - ((Exact)number(picture, 0x88) - number(picture, 0x80))) * 0.5f + above;
            const float left = number(b, 0x7c);
            float sides[4] = {left, kept(y), kept((Exact)number(picture, 0x84) - number(picture, 0x7c) + left),
                              kept((Exact)number(picture, 0x88) - number(picture, 0x80) + y)};
            call<void, uint32_t, Window *, float *>(0x6b1640, picture, 7, self, sides);
        }
        Window *const button = part(0x124);
        {
            const Exact x = ((Exact)number(b, 0x88) - number(b, 0x80) - ((Exact)number(picture, 0x88) - number(picture, 0x80))) * 0.5f +
                            number(picture, 0x84) + 2.0f;
            float sides[4] = {kept(x), above, kept((Exact)number(button, 0x84) - number(button, 0x7c) + x),
                              kept((Exact)number(button, 0x88) - number(button, 0x80) + above)};
            call<void, uint32_t, Window *, float *>(0x6b1640, button, 6, self, sides);
        }
        {
            const Exact left = number(button, 0x7c), top = number(button, 0x80);
            float sides[4] = {(float)left, (float)top, kept((Exact)number(b, 0x84) - number(button, 0x7c) + left),
                              kept((Exact)number(b, 0x88) - number(b, 0x80) + top)};
            call<void, float *>(0x6afaf0, button, sides);
        }
    }
    {
        const Exact left = number(self, 0x7c), top = number(self, 0x80);
        float sides[4] = {(float)left, (float)top, kept((left + number(part(0x118), 0x84)) + 10.0f), kept((Exact)number(self, 0x88) - number(self, 0x80) + top)};
        call<void, float *>(0x6afaf0, self, sides);
    }
    {
        float sides[4] = {0.0f, 0.0f, kept((Exact)number(self, 0x84) - number(self, 0x7c) - 5.0f), 30.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x128), 6, self, sides);
    }
    call<void, const char *>(0x4d7e70, part(0x128), (const char *)0xf264ad);
    return self;
}
static const uint8_t music_name_panel_original[] = {0x6a, 0xff, 0x68, 0x7d, 0x6e, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MusicNamePanel::Build", 0x4ec9a0, music_name_panel_original, &music_name_panel_build, &g_music_name_panels);
