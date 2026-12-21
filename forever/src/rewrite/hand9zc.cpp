// Hand-written batch 9zc: more windows of the game's own, each built from its parts. Written from what each function does (see
// docs/notes/rewritten.md); the equivalence test checks each against the game's own.
#include "window_pages.h"
#include "in_place_call.h"
#include <cstring>
#include <initializer_list>

// ---- LandButtons::Build(this, scope, name, on, what, shown, count, value) (0x8CE120): a strip of buttons, one for each kind of land ----
// thiscall, ret 0x1C, gives this: its constructor. Made as a strip (0x679FB0, 0x2B0) with its full name in its scope (its kind's own at
// 0x1313BFC); what it is on (+0x12C), what (+0x130), whether shown (+0x134), how many (+0x138) and the value (+0x14C). Room for as many
// buttons (+0x13C), two matrices for each (+0x140, +0x144, each a plain one: 1 0 0 0 1 0 1 0) and a word for each (+0x148, 0); its four
// gaps 5. Each button named "LandButton" and its number.
static volatile long g_land_buttons;
static Window *__fastcall land_buttons_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint32_t what,
                                             uint32_t shown, int32_t count, uint32_t value) {
    g_land_buttons++;
    const uint32_t own_scope = 0x1313bfc;
    make_as(0x679fb0, self, own_scope, scope, name, 0x2b0u);
    auto room = [](uint32_t bytes) { return (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(bytes); };
    self->at(0) = 0xf7b810, self->at(4) = 0xf7b7f8, self->at(0xd4) = 0xf7b7cc;
    self->at(0x12c) = on, self->at(0x130) = what;
    *((uint8_t *)self + 0x134) = (uint8_t)shown;
    self->at(0x138) = (uint32_t)count;
    self->at(0x13c) = room(count * 4);
    self->at(0x140) = room(count << 5);
    self->at(0x144) = room(count << 5);
    self->at(0x148) = room(count * 4);
    self->at(0x14c) = value;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    for (uint32_t at : {0x114u, 0x118u, 0x120u, 0x11cu}) {
        *(float *)&self->at(at) = 5.0f;
        call<void>(0x679450, self);
    }
    const float plain[8] = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f};
    for (int32_t k = 0; k < (int32_t)self->at(0x138); k++) {
        memcpy((uint8_t *)(uintptr_t)self->at(0x140) + 0x20 * k, plain, 0x20);
        memcpy((uint8_t *)(uintptr_t)self->at(0x144) + 0x20 * k, plain, 0x20);
        ((uint32_t *)(uintptr_t)self->at(0x148))[k] = 0;
        char called[32];
        ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(called, name_at(0xf7b7bc), k);
        Window *button = nullptr;
        if (void *const p = memory(0x13c)) {
            const Text text(wide_text(called));
            Text full;
            const Text *const whole = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
            button = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, whole, 0x4706bd, 4);
        }
        ((Window **)(uintptr_t)self->at(0x13c))[k] = button;
    }
    return self;
}
static const uint8_t land_buttons_original[] = {0x6a, 0xff, 0x68, 0xfc, 0x68, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("LandButtons::Build", 0x8ce120, land_buttons_original, &land_buttons_build, &g_land_buttons);

// ---- ThingButton::Build(this, scope, name, thing, value) (0xB0F1E0): a button for one of the things the park can have ----------------
// thiscall, ret 0x10, gives this: its constructor. Made as a button (0x67BE80, no action, look 4) with its full name in its scope (its
// kind's own at 0x13CE6E4). It keeps a handle on the thing (+0x13C on: linked in first among the handles the thing's owner keeps,
// 0x805700), the thing and that it is kept (+0x150, +0x154) and the value (+0x158). Its icon the thing's picture when it has one. Its
// tooltip the thing's name, ": ", its price as money, a new line and what it says of itself; the game's two button looks.
static volatile long g_thing_buttons;
static Window *__fastcall thing_button_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *thing, uint32_t value) {
    g_thing_buttons++;
    make_as(0x67be80, self, 0x13ce6e4, scope, name, 0u, 4u);
    self->at(0) = 0xf97cb0, self->at(4) = 0xf97c98, self->at(0xd4) = 0xf97c84, self->at(0xdc) = 0xf97c80;
    {
        uint32_t *const handle = &self->at(0x13c);
        uint32_t *const link = handle + 2;
        handle[0] = 0xf26ae0;
        link[2] = (uint32_t)(uintptr_t)handle;
        uint8_t *const owner = call<uint8_t *>(0x805700, thing);
        handle[1] = (uint32_t)(uintptr_t)owner;
        uint32_t *const head = *(uint32_t **)(owner + 0x20);
        link[0] = head[0];
        ((uint32_t *)(uintptr_t)head[0])[1] = (uint32_t)(uintptr_t)link;
        link[1] = (uint32_t)(uintptr_t)head;
        head[0] = (uint32_t)(uintptr_t)link;
        handle[0] = 0xf97c7c, handle[5] = (uint32_t)(uintptr_t)thing;
        *(uint8_t *)&handle[6] = 1;
    }
    self->at(0x158) = value;
    auto picture = [thing] { return call<uint32_t>(0xb10960, thing); };
    if (picture()) {
        call<void, uint32_t, uint32_t>(0x67b3c0, self, picture(), 0);
        call<void, uint32_t>(0x67a7a0, self, 1);
    }
    if (!game(0x1305dd8)) ((void(__cdecl *)())0x6c1da0)();
    Text tooltip;
    {
        uint8_t *const about = *(uint8_t **)(thing + 0x48);
        const Text says(wide_or_none(*(const uint16_t **)(about + 0x54)));
        Text money;
        const Text *const price = ((const Text *(__fastcall *)(Text *, uint32_t, uint32_t))0x6be770)(&money, *(uint32_t *)(about + 0x1c), 0);
        const Text called(wide_or_none(*(const uint16_t **)(*(uint8_t **)(thing + 0x48) + 0x3c)));
        Text a, b, c;
        plus(plus(plus(called, a, name_at(0xf5e1bc)), b, *price), c, name_at(0xf27cb4));   // ": ", a new line
        call<void, Text *, const Text *>(0x403bb0, (void *)&c, &tooltip, &says);
    }
    call<void, const Text *>(0x6ae070, self, &tooltip);
    {
        const uint32_t lit = game(0x12fdef4), plain = game(0x12fc0c4);
        call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, self, lit, lit, plain, plain, plain, lit, 1);
    }
    return self;
}
static const uint8_t thing_button_original[] = {0x6a, 0xff, 0x68, 0x60, 0x05, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThingButton::Build", 0xb0f1e0, thing_button_original, &thing_button_build, &g_thing_buttons);

// ---- SpeciesButton::Build(this, scope, name, species, value) (0xBA89A0): a button for one kind of animal ------------------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a button (0x67BE80, no action, look 4) with its full name in its scope (its
// kind's own at 0x13D0618). It keeps a handle on the kind (+0x140 on, linked in first among those its owner keeps, 0x805700), the value
// (+0x15C) and a text (+0x160, empty until it hears of the kind). Its icon the kind's picture when it has one. It is told of the kind as
// it changes (0x13CE934's hearers); its tooltip the kind's name, and the text heard in brackets after it when there is one.
static volatile long g_species_buttons;
static Window *__fastcall species_button_build(Window *self, void *, EditorScope *scope, Text *name, void *species, uint32_t value) {
    g_species_buttons++;
    make_as(0x67be80, self, 0x13d0618, scope, name, 0u, 4u);
    self->at(0x13c) = 0xf3a070;
    self->at(0) = 0xf9d5e8, self->at(4) = 0xf9d5d0, self->at(0xd4) = 0xf9d5bc, self->at(0xdc) = 0xf9d5b8, self->at(0x13c) = 0xf9d5b4;
    {
        uint32_t *const handle = &self->at(0x140);
        uint32_t *const link = handle + 2;
        handle[0] = 0xf26ae0;
        link[2] = (uint32_t)(uintptr_t)handle;
        uint8_t *const owner = call<uint8_t *>(0x805700, species);
        handle[1] = (uint32_t)(uintptr_t)owner;
        uint32_t *const head = *(uint32_t **)(owner + 0x20);
        link[0] = head[0];
        ((uint32_t *)(uintptr_t)head[0])[1] = (uint32_t)(uintptr_t)link;
        link[1] = (uint32_t)(uintptr_t)head;
        head[0] = (uint32_t)(uintptr_t)link;
        handle[0] = 0xf9c1b8, handle[5] = (uint32_t)(uintptr_t)species;
        *(uint8_t *)&handle[6] = 1;
    }
    self->at(0x15c) = value;
    Text &heard = *(Text *)&self->at(0x160);
    heard.block = no_wide_text();
    auto picture = [species] { return call<uint32_t>(0xb93330, species); };
    if (picture()) {
        call<void, uint32_t, uint32_t>(0x67b3c0, self, picture(), 0);
        call<void, uint32_t>(0x67a7a0, self, 1);
    }
    {
        Text tooltip;
        call<void, Text *>(0xb93490, species, &tooltip);
        call<void, void *>(0xb329f0, (void *)(uintptr_t)game(0x13ce934), &self->at(0x13c));
        if (heard.block->length) {
            Text opened;
            ((void(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&opened, name_at(0xf3a648), &heard);   // " ("
            Text closed;
            append(tooltip, plus(opened, closed, name_at(0xf26490)));   // ")"
        }
        call<void, const Text *>(0x6ae070, self, &tooltip);
    }
    {
        const uint32_t lit = game(0x12fdef4), plain = game(0x12fc0c4);
        call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, self, lit, lit, plain, plain, plain, lit, 1);
    }
    return self;
}
static const uint8_t species_button_original[] = {0x6a, 0xff, 0x68, 0x68, 0xb8, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SpeciesButton::Build", 0xba89a0, species_button_original, &species_button_build, &g_species_buttons);

// ---- FileList::Build(this, scope, name, where, kind, what, how, chosen, more) (0x45BB70): a list of the files of one kind ---------------
// thiscall, ret 0x20, gives this: its constructor. Made as a file list (0x6A9260) with its full name in its scope (its kind's own at
// 0x1106DD4): where to look, whether how is 1, and "*." with the kind after it, to match. A part of its own (+0x2E8, 0x800250), the
// file chosen (+0x2F8, held), what (+0x2FC) and how (+0x300); the name it gives a new file "default." with the kind after it (+0x194).
static volatile long g_file_lists;
static Window *__fastcall file_list_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t where, const Text *kind,
                                          uint32_t what, uint32_t how, const Text *chosen, uint32_t more) {
    g_file_lists++;
    const uint32_t own_scope = 0x1106dd4;
    with_full_name(own_scope, scope, name, [=](const EditorScope *in, const Text *full) {
        const Text stars(wide_text(name_at(0xf2a0a4)));   // "*."
        Text match;
        plus(stars, match, *kind);
        call<void, const EditorScope *, const Text *, bool, uint32_t, const Text *, uint32_t>(0x6a9260, self, in, full, how == 1, where, &match, more);
    });
    call<void>(0x800250, &self->at(0x2e8));
    self->at(0) = 0xf29f88, self->at(4) = 0xf29f74, self->at(0xd4) = 0xf29f70, self->at(0xe8) = 0xf29f5c, self->at(0xf0) = 0xf29f30;
    self->at(0x154) = 0xf29f2c, self->at(0x158) = 0xf29f24, self->at(0x2e8) = 0xf29f1c;
    self->at(0x2f8) = (uint32_t)(uintptr_t)chosen->shared();
    self->at(0x2fc) = what, self->at(0x300) = how;
    if (!scope) registered_now(own_scope);
    {
        const Text given(wide_text(name_at(0xf29f10)));   // "default."
        Text whole;
        change_text(self, 0x194, plus(given, whole, *kind));
    }
    return self;
}
static const uint8_t file_list_original[] = {0x6a, 0xff, 0x68, 0x06, 0xb4, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FileList::Build", 0x45bb70, file_list_original, &file_list_build, &g_file_lists);

// ---- MusicList::Build(this, scope, name, ride) (0x53BF80): the list of music a ride can play, in the ride's window -------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a list (0x69F710) with its full name in its scope (its kind's own at 0x12F51CC);
// what hears of the music (+0x578: none chosen yet, -1; the ride, +0x580), the music's name (+0x584, empty) and its tooltip (+0x588). The
// game's music is told of it (0x5435A0's, 0x53C770). The music's name empty again; its tooltip first one looked up in a table of its own
// (made and let go here), then the game's "AttractionViewDialogMusicToolTip", which it also says, as itself.
static volatile long g_music_lists;
static Window *__fastcall music_list_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t ride) {
    g_music_lists++;
    const uint32_t own_scope = 0x12f51cc;
    make_as(0x69f710, self, own_scope, scope, name);
    self->at(0x578) = 0xf38a78, self->at(0x57c) = 0xffffffff, self->at(0x580) = ride;
    self->at(0) = 0xf38ad8, self->at(4) = 0xf38ac0, self->at(0xd4) = 0xf38ab8, self->at(0xe0) = 0xf38a8c, self->at(0x100) = 0xf38a80;
    self->at(0x578) = 0xf38a7c;
    self->at(0x584) = (uint32_t)(uintptr_t)no_wide_text();
    void *const tooltip = &self->at(0x588);
    call<void>(0xbd1550, tooltip);
    self->at(0x588) = 0xf26530;
    if (!scope) registered_now(own_scope);
    call<void, void *>(0x53c770, ((void *(__cdecl *)())0x5435a0)(), &self->at(0x578));
    let_go((TextBlock *)(uintptr_t)self->at(0x584));
    {
        void *const p = memory(0x10);
        self->at(0x584) = p ? (uint32_t)(uintptr_t)call<TextBlock *, const char *>(0xbcf850, p, name_at(0xf264ad)) : 0;
    }
    {
        uint32_t table_room[16];
        void *const table = call<void *>(0xbdbd90, table_room);
        {
            const NamedText none(0xf264ad, 0x4040f0, (uint32_t)(uintptr_t)table);
            call<void, const uint32_t *>(0xbd14e0, tooltip, none.found);
        }
        call<void>(0xbd99e0, table_room);
    }
    *((uint8_t *)self + 0x5a4) = 0;
    const NamedText said(0xf38bf4, 0x4040f0, 0x12f4c04);
    call<void, const uint32_t *>(0xbd14e0, tooltip, said.found);
    *((uint8_t *)self + 0x5a4) = 1;
    call<void, const uint32_t *>(0xbd14e0, &self->at(0x9c), said.found);
    return self;
}
static const uint8_t music_list_original[] = {0x6a, 0xff, 0x68, 0x63, 0xbc, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MusicList::Build", 0x53bf80, music_list_original, &music_list_build, &g_music_lists);

// ---- Desktop::Build(this, scope, name) (0x681360): the desktop all the game's windows are on -------------------------------------------
// thiscall, ret 8, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x12F83F8); what hears
// of it (+0xD4, the game's colours 0x10EC9E8). Four keys of its own (+0xE0 and +0x198 by key combinations 0x4000000 and 0x4000001 and
// the game's own lines for them; +0x250 and +0x2C8 for 0x4000004 and 0x4000005), and its state (+0x340 on: nothing yet, as far off as
// 1e10, a quarter, the second key's two settings, room for 0x180 bytes in 0x20s). The game's flag at 0x10F2EC0 off; it listens for
// the game's event 0x1400128. Shown at once (+0x94 bit 2); the pointer (+0xDC, 128 by 128) inside it, its hot spot one in and one up
// from the bottom of the game's cursor picture, and placed (0x6B0740).
static volatile long g_desktops;
static Window *__fastcall desktop_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_desktops++;
    const uint32_t own_scope = 0x12f83f8;
    make_as(0x6af7e0, self, own_scope, scope, name);
    call<void, uint32_t>(0xcd2b30, &self->at(0xd4), game(0x10ec9e8));
    self->at(0) = 0xf51180, self->at(4) = 0xf51168, self->at(0xd4) = 0xf51160;
    auto key = [self](uint32_t at, uint32_t line, uint32_t combination, uint32_t a, uint32_t b, uint32_t c) {
        uint32_t keys[4];
        const void *const made = call<const void *, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, keys, combination, 0, 0, 0);
        call<void, const char *, uint32_t, uint32_t, Window *, uint32_t, uint32_t, uint32_t, uint32_t, const void *>(
            0x6b3a70, &self->at(at), name_at(0xf51280), line, 0, self, a, b, c, 0, made);   // (the game's own source file, by name)
    };
    key(0xe0, 0xca, 0x4000000, 1, 2, 3);
    key(0x198, 0xd1, 0x4000001, 4, 5, 6);
    call<void, uint32_t, Window *, uint32_t>(0x6b3390, &self->at(0x250), 0, self, 0x4000004);
    call<void, uint32_t, Window *, uint32_t>(0x6b3390, &self->at(0x2c8), 0, self, 0x4000005);
    *((uint8_t *)self + 0x340) = 0;
    self->at(0x344) = 0, self->at(0x348) = 0, self->at(0x34c) = 0x501502f9, self->at(0x350) = 0x3e800000, self->at(0x354) = 0;
    self->at(0x35c) = 0;
    *(float *)&self->at(0x364) = (float)(Exact) * (const float *)&self->at(0x318);
    self->at(0x360) = self->at(0x2a0);
    self->at(0x368) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(0x180);
    self->at(0x36c) = 0x20, self->at(0x370) = 0, self->at(0x374) = 0;
    ((void(__fastcall *)(uint8_t))0xc01520)(0);
    listen_once(scope, own_scope, 0x1400128, 0xd4);
    self->at(0x94) |= 2;
    Window *pointer = nullptr;
    if (void *const p = memory(0xe4)) pointer = call<Window *, uint32_t, uint32_t>(0x690c90, p, 0, 0);
    self->at(0xdc) = (uint32_t)(uintptr_t)pointer;
    call<void, uint32_t, Window *>(0x6b1330, pointer, 4, self);
    {
        const float size[2] = {128.0f, 128.0f};
        call<void, const float *, uint32_t>(0x690b70, pointer, size, 1);
    }
    {
        const uint8_t *const picture = *(const uint8_t *const *)((uintptr_t)game(0x1304228) + 0xc);
        float *const hot = (float *)&pointer->at(0xd4);
        hot[0] = 1.0f;
        hot[1] = (float)((Exact) * (const float *)(picture + 0xc) - 1.0f);
        const float *const r = (const float *)&pointer->at(0x7c);
        const float left = kept((float)((Exact)r[0] - hot[0]));
        const float top = kept((float)(((Exact)r[1] - hot[1]) + hot[1]));
        const Exact x = (Exact)left + hot[0];
        float sides[4] = {(float)x, top, (float)(((Exact)r[2] - r[0]) + x), (float)(((Exact)r[3] - r[1]) + top)};
        call<void, float *>(0x6afaf0, pointer, sides);
    }
    call<void>(0x6b0740, self);
    return self;
}
static const uint8_t desktop_original[] = {0x6a, 0xff, 0x68, 0x9b, 0x9d, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Desktop::Build", 0x681360, desktop_original, &desktop_build, &g_desktops);

// ---- GuestsSummary::Build(this, scope, name) (0x787810): the park's guests summary, with its three pages -----------------------------
// thiscall, ret 8, gives this: its constructor. Made as a paged window (0x63A3A0, its pages' kind 0x1306A10) with its full name in its
// scope (its kind's own at 0x13069B4); what hears of it (+0x154, the game's colours 0x10EC9E8), a title (+0x15C), no page yet (+0x16C,
// +0x170) and none chosen (+0x174, -1). It listens for the game's event 0x1400128. Its pages "Actions", "Thoughts" and
// "ParkGuestsSummary"; the title on it in the game's colour, the first page shown (0x7875D0), and it is set in the middle of the screen.
static volatile long g_guests_summaries;
static Window *__fastcall guests_summary_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_guests_summaries++;
    const uint32_t own_scope = 0x13069b4;
    make_as(0x63a3a0, self, own_scope, scope, name, 0x1306a10u);
    call<void, uint32_t>(0xcd2b30, &self->at(0x154), game(0x10ec9e8));
    self->at(0) = 0xf6da70, self->at(4) = 0xf6da58, self->at(0xd4) = 0xf6da54, self->at(0xe8) = 0xf6da40, self->at(0xf0) = 0xf6da14;
    self->at(0x154) = 0xf6da0c;
    {
        void *const p = memory(0x118);
        self->at(0x15c) = p ? (uint32_t)(uintptr_t)call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x210) : 0;
    }
    self->at(0x16c) = 0, self->at(0x170) = 0, self->at(0x174) = 0xffffffff;
    listen_once(scope, own_scope, 0x1400128, 0x154);
    uint32_t k = 0;
    for (uint32_t page : {0xf6db98u, 0xf485acu, 0xf6db84u})   // Actions, Thoughts, ParkGuestsSummary
        call<void, uint32_t, TextBlock *>(0x7873d0, self, k++, wide_text(name_at(page)));
    Window *const title = (Window *)(uintptr_t)self->at(0x15c);
    call<void, uint32_t, Window *>(0x6b1330, title, 4, self);
    title->at(0xe0) = game(0x10ef938);
    call<void, uint32_t>(0x7875d0, self, 0);
    {
        Window *const on = screen();
        const float *const w = (const float *)&self->at(0x7c), *const s = (const float *)&on->at(0x7c);
        const Exact wide = (Exact)w[2] - w[0], high = (Exact)w[3] - w[1];
        const float screen_high = kept((float)((Exact)s[3] - s[1]));
        const float spare_wide = kept((float)(((Exact)s[2] - s[0]) - wide));
        const float top = kept((float)(((Exact)screen_high - high) * 0.5f));
        const Exact left = (Exact)spare_wide * 0.5f;
        float sides[4] = {(float)left, top, (float)(((Exact)w[2] - w[0]) + left), (float)(((Exact)w[3] - w[1]) + top)};
        call<void, uint32_t, Window *, float *>(0x6b1640, self, 4, on, sides);
    }
    call<void>(0x6b0990, self);
    return self;
}
static const uint8_t guests_summary_original[] = {0x6a, 0xff, 0x68, 0x06, 0x26, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GuestsSummary::Build", 0x787810, guests_summary_original, &guests_summary_build, &g_guests_summaries);

// ---- ColourBar::Build(this, scope, name) (0x9C37A0): the particle designer's bar of ten colours -----------------------------------------
// thiscall, ret 8, gives this: its constructor. Made as a strip (0x67DAC0) with its full name in its scope (its kind's own at 0x134149C);
// nothing chosen (+0xDC). Ten colours, each a light one (+0xE0 on) and a deep one (+0x108 on): red, orange, yellow, green, sea green,
// turquoise, blue, indigo, violet and pink. A button for each (+0x130 on), side by side 18 across and 18 high, each its own action
// (0x5584B80 on), the designer's bar icon, in its light colour, and pressable.
static volatile long g_colour_bars;
static Window *__fastcall colour_bar_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_colour_bars++;
    const uint32_t own_scope = 0x134149c;
    make_as(0x67dac0, self, own_scope, scope, name, 0u);
    self->at(0) = 0xf842e0, self->at(4) = 0xf842c8, self->at(0xdc) = 0;
    if (!scope) registered_now(own_scope);
    static const uint32_t light[10] = {0xffff7d7d, 0xffffc240, 0xffc3ff60, 0xff00bf3d, 0xffbffffd,
                                       0xff7fcfff, 0xff6092ff, 0xffa360ff, 0xffea7fff, 0xffff9fe4};
    static const uint32_t deep[10] = {0xffff0000, 0xffbf6f00, 0xff8fff00, 0xff009f24, 0xff00dfc9,
                                      0xff007dbf, 0xff0030bf, 0xff6300bf, 0xffa600bf, 0xffdf008b};
    for (uint32_t k = 0; k < 10; k++) self->at(0xe0 + 4 * k) = light[k], self->at(0x108 + 4 * k) = deep[k];
    float x = 0;
    for (uint32_t k = 0; k < 10; k++) {
        Window *button = nullptr;
        if (void *const p = memory(0x13c)) button = call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x67be80, p, 0, 0, 0x5584b80 + k, 0x80);
        const float right = kept((Exact)x + 18.0f);
        float sides[4] = {x, 0.0f, right, 18.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, button, 6, self, sides);
        set_icon_named(button, 0xf83fa4, 0);   // GUI2_ParticleDesigner_BarIcon
        call<void, uint32_t>(0x67a8e0, button, self->at(0xe0 + 4 * k));
        can_press(button);
        self->at(0x130 + 4 * k) = (uint32_t)(uintptr_t)button;
        x = right;
    }
    return self;
}
static const uint8_t colour_bar_original[] = {0x6a, 0xff, 0x68, 0x47, 0x3c, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ColourBar::Build", 0x9c37a0, colour_bar_original, &colour_bar_build, &g_colour_bars);
