// Hand-written rewrites, batch 9zg: more of the game's window constructors, written from what each does.
#include "window_pages.h"
#include "in_place_call.h"
#include <cstring>
#include <initializer_list>

namespace {
int32_t rounded(Exact v) {   // to a whole number as the FPU rounds
    int64_t n;
    __asm__("fistpll %0" : "=m"(n) : "t"(v) : "st");
    return (int32_t)n;
}
}   // namespace

// ---- Button::Build(this, scope, name, action, look) (0x67BE80): the game's button, that most windows are made of --------------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x12F8208).
// What hears for it (+0xD4) and what it says (+0xDC) with the action (+0xE0); the look (+0xE4), fully shown (+0xEC 1), none of its own yet
// (+0xF8); black and grey (+0xFC, +0x100), the game's 0x1301A04 for its six colours (+0x104 on), nothing (+0x11C, +0x120), no text (+0x124)
// and the game's 0x12FFAA0 (+0x128). Its event (0x12F820C, +0xDC) known to its scope once. Its frame (+0xE8, 0x69A280 of 0x13049E4) and
// its text (+0xF0, look 0x12) on it and hidden, the frame's flags 0x18 on; unless the look's sign bit is on, its picture (+0xF4, 0x69A4D0
// in its first colour) on it (how 7), flags 0x18 on; when the look has 0x300, flag 0x4000 on and its pressing (+0xF8, 0x67BBB0).
static volatile long g_buttons;
static Window *__fastcall button_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t action, uint32_t look) {
    g_buttons++;
    const uint32_t own_scope = 0x12f8208;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    self->at(0xd4) = 0xf270f4, self->at(0xd8) = 0, self->at(0xdc) = 0xf504f0, self->at(0xe0) = action;
    self->at(0) = 0xf50648, self->at(4) = 0xf50634, self->at(0xd4) = 0xf50620, self->at(0xdc) = 0xf5061c;
    self->at(0xe4) = look, self->at(0xec) = 0x3f800000, self->at(0xf8) = 0, self->at(0xfc) = 0xff000000, self->at(0x100) = 0xff7f7f7f;
    for (uint32_t at = 0x104; at <= 0x118; at += 4) self->at(at) = game(0x1301a04);
    self->at(0x11c) = 0, self->at(0x120) = 0;
    self->at(0x124) = (uint32_t)(uintptr_t)no_wide_text();
    self->at(0x128) = game(0x12ffaa0);
    listen_once(scope, own_scope, 0x12f820c, 0xdc);
    part(0xe8) = made(0xd4, 0x69a280, 0x13049e4u, 0u);
    add_to(part(0xe8), self);
    part(0xe8)->at(0x94) |= 0x18;
    call<void>(0x6b0990, part(0xe8));
    part(0xf0) = made(0x118, 0x6ab2a0, 0x12u);
    add_to(part(0xf0), self);
    call<void>(0x6b0990, part(0xf0));
    if (!((int8_t)look < 0)) {
        part(0xf4) = made(0xd4, 0x69a4d0, self->at(0x104), 0u);
        add_to(part(0xf4), self, 7);
        part(0xf4)->at(0x94) |= 0x18;
    } else {
        self->at(0xf4) = 0;
    }
    if (look & 0x300) {
        self->at(0x94) |= 0x4000;
        part(0xf8) = made(0xf4, 0x67bbb0, self);
    }
    return self;
}
static const uint8_t button_original[] = {0x6a, 0xff, 0x68, 0x44, 0x95, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Button::Build", 0x67be80, button_original, &button_build, &g_buttons);

// ---- VistaPointPanel::Build(this, scope, name, place, point) (0x81BBD0): a vista point's name, its music and its volume ---------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a panel (0x63B780, given `place`) with its full name in its scope (its kind's
// own at 0x130B47C); what hears for it (+0xD8) and the point referred to as one (+0xDC, kept as the kind 0x130B478 at +0xF0). Its name box
// (+0xF8, 0x6846F0 "VistaPointName", the game's 0xF516DC flags), two empty texts (+0xFC, +0x100), a picture (+0x104, 0x69A280 of
// 0x1300358), a music button (+0x108, 0x53BF80 "Music", told of +0xD8), a label (+0x10C, "Volume Label", look 0x214) and a slider
// (+0x110, 0x6A3540 "Volume", 0, 1); no volume yet (+0x114). Its name the point's (0x81AFA0) in both texts, the box's text the first.
// The box from 10, 75 to 210, 95; the picture after it (10 on, how 7) in the middle of its height; the music button 5 after the picture,
// 180 wide, as high and tall as the box. The volume the point's (+0x70), the slider grey with the game's 0x10F077C, 0 to 6 (0x6A2BB0),
// showing it (0x6A3140) with the game's 0x12FF0A4 tooltip, under the music button 36 above the box, 16 tall. The label's text the game's
// 0x12F9B74 (none at times), from the box's left to 5 before the slider, from the slider's top, 20 tall. It as wide as the further of the
// slider's and the music button's right and 30, as tall as it was.
static volatile long g_vista_point_panels;
static Window *__fastcall vista_point_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t place, void *point) {
    g_vista_point_panels++;
    const uint32_t own_scope = 0x130b47c;
    const Parts part = {self};
    with_full_name(own_scope, scope, name, [self, place](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *, uint32_t>(0x63b780, self, in, full, place);
    });
    self->at(0xd8) = 0xf33924;
    self->at(0) = 0xf76068, self->at(4) = 0xf76050, self->at(0xd8) = 0xf76048;
    KindReference *const ref = (KindReference *)&self->at(0xdc);
    ref->to.calls = 0xf26ae0, ref->to.owner = &ref->to;
    refer(&ref->to, call<uint8_t *>(0x805700, point));
    ref->to.calls = 0xf7615c, ref->as_kind = point, ref->looked = 1;
    part(0xf8) = new_named_in(self, own_scope, 0x220, 0xf76178, 0x6846f0, game(0xf516dc), 0u);
    self->at(0xfc) = (uint32_t)(uintptr_t)wide_text((const char *)0xf264ad);
    self->at(0x100) = (uint32_t)(uintptr_t)wide_text((const char *)0xf264ad);
    part(0x104) = made(0xd4, 0x69a280, 0x1300358u, 1u);
    part(0x108) = new_named_in(self, own_scope, 0x5a8, 0xf343cc, 0x53bf80, &self->at(0xd8));
    part(0x10c) = new_named_in(self, own_scope, 0x118, 0xf76168, 0x6ab2a0, 0x214u);
    part(0x110) = new_named_in(self, own_scope, 0x110, 0xf76160, 0x6a3540, 0u, 1u);
    self->at(0x114) = 0;
    if (!scope) registered_now(own_scope);
    KeptPart *const kept_point = (KeptPart *)ref;
    TextBlock *&first = *(TextBlock **)&self->at(0xfc), *&second = *(TextBlock **)&self->at(0x100);
    {
        Text called;
        TextBlock *const named = *call<TextBlock **, Text *>(0x81afa0, kept_point->get(0x130b478), &called);
        if (named != second) {
            let_go(second);
            second = named, named->holders++;
        }
        if (second != first) {
            let_go(first);
            first = second, second->holders++;
        }
    }
    Window *const box = part(0xf8);
    box->at(0x124) = (uint32_t)(uintptr_t)&first;
    {
        float sides[4] = {10.0f, 75.0f, 210.0f, 95.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0xf8), 6, self, sides);
    }
    {
        Window *const b = part(0xf8), *const picture = part(0x104);
        const float y = kept(((Exact)number(b, 0x88) - number(b, 0x80) - ((Exact)number(picture, 0x88) - number(picture, 0x80))) * 0.5f + number(b, 0x80));
        const Exact x = (Exact)number(b, 0x84) + 10.0f;
        float sides[4] = {kept(x), y, kept((Exact)number(picture, 0x84) - number(picture, 0x7c) + x),
                          kept((Exact)number(picture, 0x88) - number(picture, 0x80) + y)};
        call<void, uint32_t, Window *, float *>(0x6b1640, picture, 7, self, sides);
    }
    {
        Window *const b = part(0xf8), *const picture = part(0x104);
        const float top = number(b, 0x80);
        const float tall = kept((Exact)number(b, 0x88) - number(b, 0x80));
        const Exact x = (Exact)number(picture, 0x84) + 5.0f;
        float sides[4] = {kept(x), top, kept(x + 180.0f), kept((Exact)tall + top)};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x108), 6, self, sides);
    }
    {
        const uint8_t *const p = kept_point->get(0x130b478);
        self->at(0x114) = *(const uint32_t *)(p + 0x70);
    }
    Window *const slider = part(0x110);
    slider->at(0x104) = 0xff7f7f7f;
    part(0x110)->at(0x108) = game(0x10f077c);
    call<void, uint32_t, uint32_t>(0x6a2bb0, part(0x110), 0, 6);
    call<void, const uint8_t *>(0x6a3140, part(0x110), kept_point->get(0x130b478) + 0x70);
    call<void, uint32_t>(0xbd14e0, &part(0x110)->at(0x9c), 0x12ff0a4);
    {
        Window *const music = part(0x108);
        const float top = kept((Exact)number(part(0xf8), 0x80) - 36.0f);
        const float left = number(music, 0x7c);
        float sides[4] = {left, top, kept((Exact)number(music, 0x84) - number(music, 0x7c) + left), kept((Exact)top + 16.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x110), 6, self, sides);
    }
    {
        const uint16_t *const said = (const uint16_t *)(uintptr_t)game(0x12f9b74);
        TextBlock *const t = said ? wide_text(said) : no_wide_text();
        TextBlock *&label = *(TextBlock **)&part(0x10c)->at(0x114);
        if (t != label) {
            let_go(label);
            label = t, t->holders++;
        }
        let_go(t);
    }
    {
        Window *const s = part(0x110), *const b = part(0xf8);
        const float left = number(b, 0x7c), top = number(s, 0x80);
        float sides[4] = {left, top, kept((Exact)number(s, 0x7c) - number(b, 0x7c) - 5.0f + left), kept((Exact)top + 20.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0x10c), 6, self, sides);
    }
    {
        const float slider_right = number(part(0x110), 0x84), music_right = number(part(0x108), 0x84);
        const float right = slider_right >= music_right ? slider_right : music_right;
        const Exact left = number(self, 0x7c), top = number(self, 0x80);
        float sides[4] = {(float)left, (float)top, kept((left + right) + 30.0f), kept((Exact)number(self, 0x88) - number(self, 0x80) + top)};
        call<void, float *>(0x6afaf0, self, sides);
    }
    return self;
}
static const uint8_t vista_point_panel_original[] = {0x6a, 0xff, 0x68, 0x0e, 0xe1, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("VistaPointPanel::Build", 0x81bbd0, vista_point_panel_original, &vista_point_panel_build, &g_vista_point_panels);

// ---- ParticleSourceDialog::Build(this, scope, name) (0x57D4D0): choosing where a particle source sits, and its speeds -----------------------
// thiscall, ret 8, gives this: its constructor. Made as a dialog (0x644170, its place the game's 0x12FE4D4) with its full name in its scope
// (its kind's own at 0x12F53B0); three empty texts (+0x15C on), its content (+0x16C, a plain window), three buttons (+0x170 on, actions
// 0x16545C0F on, look 1), four texts (+0x17C on, look 0x210), a slider (+0x18C, 0x6A8D00 0x5010), a text (+0x190), a slider (+0x194), a
// list (+0x198, 0x6A07E0) and the speeds' bounds (+0x19C -1000, +0x1A0 1000). Down the content, each row's top a whole number: "Store"
// and "Select Particle Source" (buttons 50 wider than they say, in the middle of 300), "Minimum Speed: " and "Maximum Speed: " each with
// its slider (-1000 to 1000 by 1, showing a bound) after it on a 32 grid, 100 wide; the particle's, bone's and car's names (10 to 290),
// "Delete Selected", the list 90 tall, then the content 300 wide over it all. What looks after it (+0x158, 0x57ACB0); a file picker
// (+0x168, 0x9BD9F0: "ParticleEffects", told of +0x154, the picture "File_LoadGame") on the screen, hidden and given "MyFirework.frw"
// (0x57AC20); then it is filled (0x57BC40).
static volatile long g_particle_source_dialogs;
static Window *__fastcall particle_source_dialog_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_particle_source_dialogs++;
    const uint32_t own_scope = 0x12f53b0;
    const Parts part = {self};
    make_as(0x644170, self, own_scope, scope, name, 0x12fe4d4u);
    self->at(0x154) = 0xf3b874;
    self->at(0) = 0xf3ba08, self->at(4) = 0xf3b9f4, self->at(0xd4) = 0xf3b9f0, self->at(0xe8) = 0xf3b9dc, self->at(0xf0) = 0xf3b9b0, self->at(0x154) = 0xf3b9a8;
    for (uint32_t at : {0x15cu, 0x160u, 0x164u}) self->at(at) = (uint32_t)(uintptr_t)no_wide_text();
    part(0x16c) = made(0xd4, 0x6af7e0);
    for (uint32_t k = 0; k < 3; k++) part(0x170 + 4 * k) = made(0x13c, 0x67be80, 0x16545c0fu + k, 1u);
    for (uint32_t at : {0x17cu, 0x180u, 0x184u, 0x188u}) part(at) = new_text(0x210);
    part(0x18c) = made(0x10c, 0x6a8d00, 0x5010u);
    part(0x190) = new_text(0x210);
    part(0x194) = made(0x10c, 0x6a8d00, 0x5010u);
    part(0x198) = made(0x1d0, 0x6a07e0, 1u);
    self->at(0x19c) = 0xc47a0000, self->at(0x1a0) = 0x447a0000;
    if (!scope) registered_now(own_scope);
    Window *const content = part(0x16c);
    auto put = [content](Window *w, float left, float top, float right, float bottom) {
        float sides[4] = {left, top, right, bottom};
        call<void, uint32_t, Window *, float *>(0x6b1640, w, 6, content, sides);
    };
    auto size_of = [](Window *w, float *room) { return own<const float *, float *>(w, 0x20, room); };
    int32_t y;
    auto centred = [&](Window *b, uint32_t said, float top) {
        call<void, const char *>(0x67bb20, b, (const char *)(uintptr_t)said);
        float room[2];
        const float *const size = size_of(b, room);
        const float tall = size[1], wide = kept((Exact)size[0] + 50.0f);
        const Exact x = (300.0f - (Exact)wide) * 0.5f;
        put(b, kept(x), top, kept(x + wide), kept((Exact)tall + top));
        return rounded(tall);
    };
    y = centred(part(0x174), 0xf3bdf8, 10.0f) + 15;
    y = y + centred(part(0x170), 0xf3bde0, (float)y) + 10;
    auto with_slider = [&](Window *label, uint32_t said, Window *slider, uint32_t *bound, int32_t gap) {
        call<void, const char *>(0x4d7e70, label, (const char *)(uintptr_t)said);
        float room[2];
        const float *const size = size_of(label, room);
        const float wide = size[0], tall = size[1], top = (float)y;
        put(label, 10.0f, top, kept((Exact)wide + 10.0f), kept((Exact)tall + top));
        call<void, uint32_t, uint32_t, uint32_t>(0x6a82d0, slider, 0xc47a0000, 0x447a0000, 0x3f800000);
        call<void, uint32_t *>(0x6a8300, slider, bound);
        const int32_t x = 0x34 - (rounded((Exact)wide * -0.03125f) << 5);
        put(slider, (float)x, top, kept((Exact)x + 100.0f), kept((Exact)tall + top));
        y = y + rounded(tall) + gap;
    };
    with_slider(part(0x188), 0xf3bdd0, part(0x18c), &self->at(0x19c), 5);
    with_slider(part(0x190), 0xf3bdbc, part(0x194), &self->at(0x1a0), 10);
    auto named_row = [&](Window *label, uint32_t said, int32_t gap) {
        call<void, const char *>(0x4d7e70, label, (const char *)(uintptr_t)said);
        float room[2];
        const float *const size = size_of(label, room);
        const float tall = size[1], top = (float)y;
        put(label, 10.0f, top, 290.0f, kept((Exact)tall + top));
        y = y + rounded(tall) + gap;
    };
    named_row(part(0x184), 0xf3bb50, 5);
    named_row(part(0x180), 0xf3bb44, 5);
    named_row(part(0x17c), 0xf3bb38, 30);
    y = y + centred(part(0x178), 0xf3bdac, (float)y) + 5;
    put(part(0x198), 10.0f, (float)y, 290.0f, kept((Exact)y + 90.0f));
    y += 100;
    {
        float sides[4] = {0.0f, 0.0f, 300.0f, (float)y};
        call<void, uint32_t, Window *, float *>(0x6b1640, content, 6, self, sides);
    }
    part(0x158) = made(0x160, 0x57acb0, self);
    {
        const Text title(wide_text((const char *)0xf3bb28));
        if (void *const p = memory(0x300)) {
            const NamedPicture picture(0xf3bd9c);
            part(0x168) = call<Window *, uint32_t, uint32_t, const Text *, uint32_t *, uint32_t, const uint32_t *>(0x9bd9f0, p, 0, 0, &title,
                                                                                                               &self->at(0x154), 0, picture.found);
        } else {
            self->at(0x168) = 0;
        }
        add_to(part(0x168), screen(), 4);
        call<void>(0x6b0990, part(0x168));
        call<void, TextBlock *>(0x57ac20, part(0x168), wide_text((const char *)0xf3bd8c));
        call<void>(0x57bc40, self);
    }
    return self;
}
static const uint8_t particle_source_dialog_original[] = {0x6a, 0xff, 0x68, 0x7f, 0x02, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ParticleSourceDialog::Build", 0x57d4d0, particle_source_dialog_original, &particle_source_dialog_build, &g_particle_source_dialogs);

// ---- CheatValues::Build(this, scope, name) (0xA5E8A0): thirty-one tick boxes, each with a slider for its value, the shown ones stacked ------
// thiscall, ret 8, gives this: its constructor. Made as a plain window with its full name in its scope (its kind's own at 0x134299C); none
// shown last (+0x1CC). The values (the game's 0x134297C, made by 0xA5DE40 when there are none). For each of the 31: whether it may go below
// nought (0xA5A650), its tick box (+0xD4 on, 8 apart; 0x6ABD90) for its bit of the values' +0x74 and named by 0xA5C260, its slider (+0xD8
// on; 0x6A8D00 0x5010) from -100000 to 0 or 0 to 100000 in 1000s, showing the values' +0x6C entry, its look 0x1F006 and 0x1004. The game's
// table of which may be shown (0x130AC28) filled once (0x80A7F0); one whose group (0xA5A6A0) is none or a shown one of the first two has its
// box and then its slider put at the left one under the other, as big as each says, and is the last shown.
static volatile long g_cheat_values;
static Window *__fastcall cheat_values_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_cheat_values++;
    const uint32_t own_scope = 0x134299c;
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf8f5d0, self->at(4) = 0xf8f5bc, self->at(0x1cc) = 0;
    if (!scope) registered_now(own_scope);
    uint8_t *values = (uint8_t *)(uintptr_t)game(0x134297c);
    if (!values) values = ((uint8_t * (__cdecl *)())0xa5de40)();
    float y = 0.0f;
    for (int32_t k = 0; k < 31; k++) {
        const uint8_t below = ((uint8_t(__fastcall *)(int32_t))0xa5a650)(k);
        Window *&tick = *(Window **)&self->at(0xd4 + 8 * k), *&slider = *(Window **)&self->at(0xd8 + 8 * k);
        tick = made(0x144, 0x6abd90);
        call<void, uint8_t *, uint32_t>(0x6abd60, tick, values + 0x74, 1u << k);
        {
            Text called;
            call<void, const Text *>(0x67b4f0, tick, ((const Text *(__fastcall *)(Text *, int32_t))0xa5c260)(&called, k));
        }
        slider = made(0x10c, 0x6a8d00, 0x5010u);
        call<void, int32_t, int32_t, uint32_t>(0x6a8350, slider, below ? -100000 : 0, below ? 0 : 100000, 1000);
        call<void, uint32_t *>(0x6a8380, slider, *(uint32_t **)(values + 0x6c) + k);
        call<void, uint32_t, uint32_t>(0x6a7910, slider, 0x1f006, 0x1004);
        if (!*(const uint8_t *)0x130ac24) call<void>(0x80a7f0, (void *)0x130ac28);
        const int32_t group = ((int32_t(__fastcall *)(int32_t))0xa5a6a0)(k);
        if (group != -1 && (group >= 2 || !((1u << group) & game(0x130ac28)))) continue;
        for (Window *w : {tick, slider}) {
            float room[2];
            const float *const size = own<const float *, float *>(w, 0x20, room);
            float sides[4] = {0.0f, y, size[0], kept((Exact)y + size[1])};
            call<void, uint32_t, Window *, float *>(0x6b1640, w, 6, self, sides);
        }
        self->at(0x1cc) = (uint32_t)k;
        y = kept((Exact)number(slider, 0x88) - number(slider, 0x80) + y);
    }
    return self;
}
static const uint8_t cheat_values_original[] = {0x6a, 0xff, 0x68, 0x02, 0x2d, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("CheatValues::Build", 0xa5e8a0, cheat_values_original, &cheat_values_build, &g_cheat_values);

// ---- ResearchKind::Name, GreyName and Help(out, kind) (0x984BA0, 0x984D30, 0x984EC0): a research kind's words ---------------------------------
// fastcall (out in ECX, the kind in EDX), gives out. The text named for the kind (0 to 11: roller coasters, junior coasters, thrill, water,
// gentle and transport rides, other rides, shops, scenery, paths, show elements, pool rides) in the game's table (0x1303CFC), made into out
// (as a picture's, 0x41CB90; the help as words, 0x4040F0); any other kind gets a last name ("Man_Research", or for the help "Research_Title"). The three differ only in their names: plain, greyed out, and the help.
static Text *research_kind_words(Text *out, uint32_t kind, const uint32_t (&names)[13], uint32_t maker = 0x41cb90) {
    call<void, uint32_t, uint32_t, uint32_t>(maker, out, names[kind <= 11 ? kind : 12], 0x1303cfc, 1);
    return out;
}
static const uint32_t research_kind_names[13] = {0xf3a2cc, 0xf3a2b0, 0xf3a298, 0xf3a280, 0xf3a268, 0xf3a24c, 0xf3a220,
                                                 0xf40124, 0xf40130, 0xf4013c, 0xf7f8c8, 0xf3a238, 0xf437f4};   // ... "Man_Research"
static const uint32_t research_kind_grey_names[13] = {0xf7f9c0, 0xf7f934, 0xf7f9a4, 0xf7f988, 0xf7f9e0, 0xf7f9fc, 0xf7f918,
                                                      0xf7f978, 0xf7f964, 0xf7f954, 0xf7f8fc, 0xf7f8e0, 0xf437f4};   // the "_Grey" ones
static const uint32_t research_kind_help_names[13] = {0xf7faf8, 0xf7fa70, 0xf7fadc, 0xf7fac0, 0xf7fb18, 0xf7fb34, 0xf7fa54,
                                                      0xf7fab0, 0xf7faa0, 0xf7fa90, 0xf7fa34, 0xf7fa1c, 0xf7f60c};   // the "Help" ones
static volatile long g_research_kind_names, g_research_kind_grey_names, g_research_kind_helps;
static Text *__fastcall research_kind_name(Text *out, uint32_t kind) {
    g_research_kind_names++;
    return research_kind_words(out, kind, research_kind_names);
}
static Text *__fastcall research_kind_grey_name(Text *out, uint32_t kind) {
    g_research_kind_grey_names++;
    return research_kind_words(out, kind, research_kind_grey_names);
}
static Text *__fastcall research_kind_help(Text *out, uint32_t kind) {
    g_research_kind_helps++;
    return research_kind_words(out, kind, research_kind_help_names, 0x4040f0);
}
static const uint8_t research_kind_original[] = {0x51, 0x83, 0xfa, 0x0b, 0x56, 0x8b, 0xf1, 0xc7, 0x44, 0x24, 0x04, 0x00, 0x00};
REWRITE("ResearchKind::Name", 0x984ba0, research_kind_original, &research_kind_name, &g_research_kind_names);
REWRITE("ResearchKind::GreyName", 0x984d30, research_kind_original, &research_kind_grey_name, &g_research_kind_grey_names);
REWRITE("ResearchKind::Help", 0x984ec0, research_kind_original, &research_kind_help, &g_research_kind_helps);

// ---- Ride::PeopleOnText and PeopleQueueingText(this, out) (0x5318C0, 0x535020): how many are on a ride, or queueing, in words -------------------
// thiscall, ret 4, gives out. How many (0x4C13C0 or 0x534FE0 on this); the words for none to four, or for more ("PeopleOnRide0" to "4" or
// "X", "PeopleQueueing" the same) in the ride texts' table (0x12F4C04), copied out (or the empty text when there are none); every "#" in them
// (the game's 0xF28E58) given the count in figures (0xCD23D0, by 0xCD23A0); then held in out.
static TextBlock **people_text(TextBlock **out, uint32_t count, const uint32_t (&names)[6]) {
    TextBlock *said;
    {
        const NamedText words(names[count <= 4 ? count : 5], 0x4040f0, 0x12f4c04);
        said = wide_or_none(words.chars());
    }
    TextBlock *mark = wide_text((const char *)0xf28e58), *figures;
    ((TextBlock * *(__fastcall *)(TextBlock **, uint32_t))0xcd23d0)(&figures, count);
    ((void(__fastcall *)(TextBlock **, TextBlock **, TextBlock **))0xcd23a0)(&said, &mark, &figures);
    let_go(figures);
    let_go(mark);
    *out = said;
    said->holders++;
    let_go(said);
    return out;
}
static const uint32_t people_on_names[6] = {0xf37e20, 0xf37e10, 0xf37e00, 0xf37df0, 0xf37de0, 0xf37dd0};
static const uint32_t people_queueing_names[6] = {0xf381e4, 0xf381d4, 0xf381c4, 0xf381b4, 0xf381a4, 0xf38194};
static volatile long g_people_on_texts, g_people_queueing_texts;
static TextBlock **__fastcall people_on_text(void *self, void *, TextBlock **out) {
    g_people_on_texts++;
    return people_text(out, call<uint32_t>(0x4c13c0, self), people_on_names);
}
static TextBlock **__fastcall people_queueing_text(void *self, void *, TextBlock **out) {
    g_people_queueing_texts++;
    return people_text(out, call<uint32_t>(0x534fe0, self), people_queueing_names);
}
static const uint8_t people_on_text_original[] = {0x6a, 0xff, 0x68, 0xcf, 0xaf, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t people_queueing_text_original[] = {0x6a, 0xff, 0x68, 0xaf, 0xb2, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Ride::PeopleOnText", 0x5318c0, people_on_text_original, &people_on_text, &g_people_on_texts);
REWRITE("Ride::PeopleQueueingText", 0x535020, people_queueing_text_original, &people_queueing_text, &g_people_queueing_texts);

// ---- Fireworks::BlueLitColour and GreyLitColour(out) (0x912840, 0x912A30): a colour lit as the sky is now -----------------------------------------
// thiscall on the colour made (four floats), ret 0; gives the third part as scaled, before its cap (as bits). How high the sun is (up, the
// lighting's downward direction negated, 0x4261F0 on the game's 0x1103B6C; nought when below or not a number), and the dimming (1 - that
// + 0.8, at most 1). The lighting's ambient colour (+0x130) and its sun's (+0x140) times how high the sun is, added (the red's product
// stored first, the blue's not), each times the dimming; its last part the sun's own. That scaled for fireworks (0x9FBD30 on 0x425920's),
// copied out; then red, green and blue each capped at 1 and tinted (0.35, 0.35 and 0.6, or a grey quarter each).
static uint32_t lit_colour(float *out, float red, float green, float blue) {
    uint8_t *const lighting = (uint8_t *)(uintptr_t)game(0x1103b6c);
    float down[3];
    const float up = -call<const float *, float *>(0x4261f0, lighting, down)[1];
    const float high = up >= 0.0f ? up : 0.0f;
    const float more = kept(1.0f - (Exact)high + 0.8f), dim = more > 1.0f ? 1.0f : more;
    const float *const ambient = (const float *)(lighting + 0x130), *const sun = (const float *)(lighting + 0x140);
    const float red_lit = kept((Exact)high * sun[0]);
    float colour[4] = {kept((Exact)kept((Exact)red_lit + ambient[0]) * dim), kept((Exact)kept((Exact)high * sun[1] + ambient[1]) * dim),
                       kept(((Exact)high * sun[2] + ambient[2]) * dim), sun[3]};
    float scaled[4];
    void *const fireworks = ((void *(__cdecl *)())0x425920)();
    memcpy(out, call<const float *, float *, float *>(0x9fbd30, fireworks, scaled, colour), 16);
    uint32_t third;
    memcpy(&third, &out[2], 4);
    const float tints[3] = {red, green, blue};
    for (int k = 0; k < 3; k++) out[k] = kept((Exact)(out[k] > 1.0f ? 1.0f : out[k]) * tints[k]);
    return third;
}
static volatile long g_blue_lit_colours, g_grey_lit_colours;
static uint32_t __fastcall blue_lit_colour(float *out) {
    g_blue_lit_colours++;
    return lit_colour(out, 0.35f, 0.35f, 0.6f);
}
static uint32_t __fastcall grey_lit_colour(float *out) {
    g_grey_lit_colours++;
    return lit_colour(out, 0.25f, 0.25f, 0.25f);
}
static const uint8_t lit_colour_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x4c, 0x56, 0x8d, 0x44, 0x24};
REWRITE("Fireworks::BlueLitColour", 0x912840, lit_colour_original, &blue_lit_colour, &g_blue_lit_colours);
REWRITE("Fireworks::GreyLitColour", 0x912a30, lit_colour_original, &grey_lit_colour, &g_grey_lit_colours);
