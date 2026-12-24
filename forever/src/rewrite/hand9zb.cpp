// Hand-written batch 9zb: more windows of the game's own, each built from its parts. Written from what each function does (see
// docs/notes/rewritten.md); the equivalence test checks each against the game's own.
#include "window_pages.h"
#include "in_place_call.h"
#include <initializer_list>

// ---- InfoCard::Build(this, scope, name, value, text, shown, ticked, kind, first, second, third, look) (0x68B800): a card with a picture,
// an icon, a button that may be there and up to three lines ---------------------------------------------------------------------------
// thiscall, ret 0x2C, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x12F8470). Its
// parts: a frame (+0xD4, 0x6869F0), a picture (+0xD8, 0x63FFD0, with the look given; the game's picture 0x12FE624, 8 by 7 from the
// corner to the game's size), an icon (+0xDC, 0x68B1A0, of the kind given; 280 to 390 across, 4 to 68 down) and three titles (+0xEC on).
// It keeps the text given (+0xE8), the value (+0xFC) and whether it is ticked (+0xF9). When shown, a button (+0xE0, 0x687F30, told of the
// text; its tooltip the game's) at 91 across. The three lines, each in the game's colour, 96 to 296 across and 14 high, 15 apart going
// up from 55 (from 41 under the button).
static volatile long g_info_cards;
static Window *__fastcall info_card_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t value, const Text *text,
                                          uint32_t ticked, uint32_t shown, uint32_t kind, const Text *first, const Text *second,
                                          const Text *third, uint32_t look) {
    g_info_cards++;
    const uint32_t own_scope = 0x12f8470;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x6af7e0, self, own_scope, scope, name);
    self->at(0) = 0xf51d60, self->at(4) = 0xf51d4c;
    {
        void *const p = memory(0xd8);
        part(0xd4) = p ? call<Window *, uint32_t, uint32_t>(0x6869f0, p, 0, 0) : nullptr;
    }
    {
        void *const p = memory(0xdc);
        part(0xd8) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x63ffd0, p, 0, 0, look) : nullptr;
    }
    {
        void *const p = memory(0xe8);
        part(0xdc) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x68b1a0, p, 0, 0, kind) : nullptr;
    }
    self->at(0xe0) = 0, self->at(0xe4) = 0;
    self->at(0xe8) = (uint32_t)(uintptr_t)text->block;
    text->block->holders++;
    for (uint32_t at : {0xecu, 0xf0u, 0xf4u}) {
        void *const p = memory(0x118);
        part(at) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x210) : nullptr;
    }
    *((uint8_t *)self + 0xf9) = (uint8_t)ticked, *((uint8_t *)self + 0xf8) = 0;
    self->at(0xfc) = value;
    {
        float sides[4] = {8.0f, 7.0f, (float)((Exact)*(const float *)(uintptr_t)0x10eeda8 + 8.0f),
                          (float)((Exact)*(const float *)(uintptr_t)0x10eedac + 7.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0xd8), 6, self, sides);
    }
    call<void, uint32_t, uint32_t>(0x6b0230, part(0xd8), 0x12fe624, 0);
    {
        float sides[4] = {280.0f, 4.0f, 390.0f, 68.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0xdc), 6, self, sides);
    }
    float down = 55.0f;
    if ((uint8_t)shown) {
        void *const p = memory(0x220);
        Window *const button = p ? call<Window *, uint32_t, uint32_t>(0x687f30, p, 0, 0) : nullptr;
        part(0xe0) = button;
        button->at(0x124) = (uint32_t)(uintptr_t)&self->at(0xe8);
        {
            const NamedText tip(0xf52330);
            call<void, const uint32_t *>(0xbd14e0, (uint8_t *)part(0xe0) + 0x9c, tip.found);
        }
        float sides[4] = {91.0f, 55.0f, (float)((Exact)*(const float *)(uintptr_t)0x12f8460 + 91.0f), 69.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(0xe0), 6, self, sides);
        down = 41.0f;
    }
    const struct {
        uint32_t at;
        const Text *said;
    } lines[3] = {{0xec, first}, {0xf0, second}, {0xf4, third}};
    for (const auto &line : lines) {
        change_text(part(line.at), 0x114, *line.said);
        part(line.at)->at(0xe0) = game(0x10eed94);
        float sides[4] = {96.0f, down, 296.0f, (float)((Exact)down + 14.0f)};
        call<void, uint32_t, Window *, float *>(0x6b1640, part(line.at), 6, self, sides);
        down = kept((Exact)down - 15.0f);
    }
    return self;
}
static const uint8_t info_card_original[] = {0x6a, 0xff, 0x68, 0x97, 0xb0, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("InfoCard::Build", 0x68b800, info_card_original, &info_card_build, &g_info_cards);

// ---- SceneryPlacer::Build(this, scope, name) (0x83BD00): the scenery placing tool: its state, what it refers to and its keys ----------------
// thiscall, ret 8, gives this: its constructor. Made as a tool (0x5F7C50, not shown) with its full name in its scope (its kind's own at
// 0x130B630). Its effect (+0x120: 16 of them, kept at +0x194, from 0 to -1), what hears of it (+0x148, its colours the game's 0x10EC9E8),
// three references to nothing (+0x158, +0x2A4, +0x2B8) and one of its own kind (+0x1EC), two sets of keys (+0x21C, +0x260) and the rest
// of its state cleared (what it has chosen -1, its two sizes -1). Then it listens for the game's event 0x1400128, takes its keys (two to
// turn, two to raise) and is the game's tool of its kind (0x130B62C).
static volatile long g_scenery_placers;
static Window *__fastcall scenery_placer_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_scenery_placers++;
    const uint32_t own_scope = 0x130b630;
    uint8_t *const bytes = (uint8_t *)self;
    make_as(0x5f7c50, self, own_scope, scope, name, 0u, 0u, 1u);
    {
        int32_t from[2] = {0, 0}, to[2] = {-1, -1};
        call<void, uint32_t, uint32_t *, int32_t *, int32_t *>(0x488290, &self->at(0x120), 0x10, &self->at(0x194), from, to);
    }
    call<void, uint32_t>(0xcd2b30, &self->at(0x148), game(0x10ec9e8));
    self->at(0x150) = 0xf31ac4, self->at(0x148) = 0xf77370, self->at(0x120) = 0xf77368;
    self->at(0) = 0xf77258, self->at(4) = 0xf77244, self->at(0x150) = 0xf7723c;
    bytes[0x154] = 0, bytes[0x155] = 0;
    in_place::reference_null(&self->at(0x158));
    for (uint32_t at = 0x16c; at <= 0x17c; at += 4) self->at(at) = 0;
    self->at(0x180) = 0xffffffff;
    bytes[0x184] = 0, bytes[0x185] = 0, bytes[0x186] = 0, bytes[0x187] = 0xff;
    self->at(0x188) = 0, self->at(0x18c) = 0, self->at(0x190) = 0;
    for (uint32_t at = 0x1d4; at <= 0x1e4; at += 4) self->at(at) = 0;
    bytes[0x1e8] = 0;
    in_place::reference_to(&self->at(0x1ec), nullptr);
    self->at(0x1ec) = 0xf6c74c, self->at(0x200) = 0, bytes[0x204] = 1;
    bytes[0x208] = 0, bytes[0x209] = 0, self->at(0x20c) = 0;
    call<void>(0xbd2740, &self->at(0x21c));
    call<void>(0xbd2740, &self->at(0x260));
    in_place::reference_null(&self->at(0x2a4));
    in_place::reference_null(&self->at(0x2b8));
    self->at(0x2cc) = 0, self->at(0x2d0) = 0xbf800000, self->at(0x2d4) = 0xbf800000, self->at(0x2dc) = 0;
    bytes[0x2e0] = 0, self->at(0x2f0) = 0, self->at(0x2f4) = 0, self->at(0x2f8) = 0, self->at(0x300) = 0, bytes[0x304] = 0;
    for (uint32_t at = 0x308; at <= 0x318; at += 4) self->at(at) = 0;
    self->at(0x31c) = 0x501502f9;
    listen_once(scope, own_scope, 0x1400128, 0x148);
    auto key = [self](uint32_t keys, uint32_t first, uint32_t also) {
        uint32_t combination[5];
        const void *const made = call<const void *, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, combination, first, also, 0, 0);
        call<void, const void *>(0xbd34e0, &self->at(keys), made);
    };
    key(0x260, 0x200002a, 0), key(0x260, 0x2000036, 0), key(0x21c, 0x200002c, 0x200001d), key(0x21c, 0x200002c, 0);
    *(Window **)(uintptr_t)0x130b62c = self;
    return self;
}
static const uint8_t scenery_placer_original[] = {0x6a, 0xff, 0x68, 0x6c, 0x04, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SceneryPlacer::Build", 0x83bd00, scenery_placer_original, &scenery_placer_build, &g_scenery_placers);

// ---- OptionsScreen::Build(this, scope, name, which) (0x610E30): the game options screen (wider in German) -----------------------------
// thiscall, ret 0xC, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x12F5718); what
// hears of it (+0xD4, its colours the game's 0x10EC9E8); which (+0xE4); its state cleared, three lists of its own (+0x194, +0x22C,
// +0x2C4) and whether the game has its second thing (+0x3CC, 0x10EDB98). It listens for the game's event 0x1400128. Its frame (+0xE0,
// 0x6A43E0) 270 high and 460 wide, or 500 in German (the game's language, 0x453630); hidden unless the game is in its fifth state
// (0x10ED820), when it says so (+0x3DC). Then whether the options' second flag is set (+0x374, 0x12F4618), its pages made (0x60AB70)
// and it is as big as they are (0x6019F0).
static volatile long g_options_screens;
static Window *__fastcall options_screen_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t which) {
    g_options_screens++;
    const uint32_t own_scope = 0x12f5718;
    uint8_t *const bytes = (uint8_t *)self;
    make_as(0x6af7e0, self, own_scope, scope, name);
    call<void, uint32_t>(0xcd2b30, &self->at(0xd4), game(0x10ec9e8));
    self->at(0xdc) = 0xf2dfd4, self->at(0xe4) = which;
    self->at(0) = 0xf40d70, self->at(4) = 0xf40d58, self->at(0xd4) = 0xf40d50, self->at(0xdc) = 0xf40d4c, self->at(0xe0) = 0;
    for (uint32_t at = 0xe8; at <= 0x190; at += 4) self->at(at) = 0;
    for (uint32_t at : {0x194u, 0x22cu, 0x2c4u}) call<void, uint32_t, uint32_t, uint32_t>(0x6a5e20, &self->at(at), 0, 1, 0);
    for (uint32_t at = 0x35c; at <= 0x374; at += 4) self->at(at) = 0;
    for (uint32_t at = 0x384; at <= 0x3c8; at += 4) self->at(at) = 0;
    self->at(0x3cc) = game(0x10edb98) != 0;
    self->at(0x3d0) = 0, self->at(0x3d4) = 0, self->at(0x3d8) = 0, bytes[0x3dc] = 0, bytes[0x3dd] = 0;
    self->at(0x3e0) = 0, self->at(0x3e4) = 0, self->at(0x3e8) = 0;
    listen_once(scope, own_scope, 0x1400128, 0xd4);
    {
        void *const p = memory(0x16c);
        *(Window **)&self->at(0xe0) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6a43e0, p, 0, 0, 0) : nullptr;
    }
    {
        Text language;
        const Text *const spoken = call<const Text *>(0x453630, &language);
        bool german;
        {
            const Text named(wide_text(name_at(0xf296e8)));
            german = call<int32_t, const Text *>(0xbce970, (void *)spoken, &named) == 0;
        }
        float sides[4] = {0.0f, 0.0f, german ? 500.0f : 460.0f, 270.0f};
        call<void, uint32_t, Window *, float *>(0x6b1640, (Window *)(uintptr_t)self->at(0xe0), 6, self, sides);
    }
    if (game(0x10ed820) == 5) bytes[0x3dc] = 1;
    else call<void>(0x6b0990, (Window *)(uintptr_t)self->at(0xe0));
    self->at(0x374) = 0;
    self->at(0x374) = *((const uint8_t *)(uintptr_t)game(0x12f4618) + 1) != 0;
    call<void>(0x60ab70, self);
    float room[2];
    const float *const size = call<const float *, float *>(0x6019f0, self, room);
    {
        const float left = *(const float *)&self->at(0x7c), top = *(const float *)&self->at(0x80);
        float sides[4] = {left, top, (float)((Exact)left + size[0]), (float)((Exact)top + size[1])};
        call<void, float *>(0x6afaf0, self, sides);
    }
    return self;
}
static const uint8_t options_screen_original[] = {0x6a, 0xff, 0x68, 0x6a, 0xa8, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("OptionsScreen::Build", 0x610e30, options_screen_original, &options_screen_build, &g_options_screens);

// ---- ChoiceStrip::Build(this, scope, name, on, second) (0x8CBEB0): a button for each of a list's filled entries ---------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a strip (0x679FB0, 0x2B0) with its full name in its scope (its kind's own at
// 0x1313C0C); what it is on (+0x12C) and which of the game's two lists it shows (+0x130: the first at 0x1339FB4's +0x38, as many as its
// +0x40 and one more, or the second at +0x44, +0x4C). As many buttons (+0x13C) and the entries they are for (+0x140) as there are filled
// entries (+0x134); 128 by 256, its four gaps 5. Each button named after its number, with the entry's picture, the game's two looks and
// the entry's tooltip.
static volatile long g_choice_strips;
static Window *__fastcall choice_strip_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint32_t second) {
    g_choice_strips++;
    const uint32_t own_scope = 0x1313c0c;
    make_as(0x679fb0, self, own_scope, scope, name, 0x2b0u);
    const bool other = (uint8_t)second != 0;
    self->at(0x12c) = on;
    self->at(0) = 0xf7b120, self->at(4) = 0xf7b10c, self->at(0xd4) = 0xf7b0e0;
    *((uint8_t *)self + 0x130) = (uint8_t)second;
    self->at(0x134) = 0, self->at(0x138) = 0;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    const uint8_t *const lists = (const uint8_t *)(uintptr_t)game(0x1339fb4);
    const int32_t last = *(const int32_t *)(lists + (other ? 0x4c : 0x40));
    auto entry = [lists, other](int32_t k) { return *(const uint8_t *const *)(lists + (other ? 0x44 : 0x38)) + 0x1c * k; };
    for (int32_t k = 0; k <= last; k++)
        if (*(const uint32_t *)(entry(k) + 8)) self->at(0x134)++;
    self->at(0x13c) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(self->at(0x134) * 4);
    const uint32_t entries = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(self->at(0x134) * 4);
    self->at(0x94) |= 0x18;
    self->at(0x140) = entries;
    {
        float sides[4] = {0.0f, 0.0f, 128.0f, 256.0f};
        call<void, float *>(0xbe7450, &self->at(0x7c), sides);
    }
    for (uint32_t at : {0x114u, 0x118u, 0x11cu, 0x120u}) {
        *(float *)&self->at(at) = 5.0f;
        call<void>(0x679450, self);
    }
    const NamedText kept_up(0xf7b0d4, 0x41cb90), kept_down(0xf7b0c8, 0x41cb90);
    uint32_t made = 0;
    for (int32_t k = 0; k <= last; k++) {
        const uint8_t *const thing = *(const uint8_t *const *)(entry(k) + 8);
        if (!thing) continue;
        Window *button = nullptr;
        if (void *const p = memory(0x13c)) {
            Text number;
            written_number(number, (int32_t)made);
            Text called;
            const Text *const named =
                ((const Text *(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&called, name_at(0xf7b0bc), &number);
            Text full;
            const Text *const whole = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, named, self, game(own_scope));
            button = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, whole, 0x4706ba, 4);
        }
        call<void, uint32_t>(0x67a7a0, button, 1);
        {
            const NamedText picture(*(const uint32_t *)(thing + 0x1c), 0x41cb90);
            call<void, const uint32_t *, uint32_t>(0x67b4b0, button, picture.found, 0);
        }
        {
            const uint32_t lit = game(0x12fdef4), plain = game(0x12fc0c4);
            call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, button, lit, lit, plain, plain, plain, lit, 1);
        }
        {
            const NamedText tip(*(const uint32_t *)(thing + 0x18));
            call<void, const uint32_t *>(0xbd14e0, (uint8_t *)button + 0x9c, tip.found);
        }
        call<void, uint32_t, Window *>(0x6b1330, button, 6, self);
        ((int32_t *)(uintptr_t)self->at(0x140))[made] = k;
        ((Window **)(uintptr_t)self->at(0x13c))[made] = button;
        made++;
    }
    return self;
}
static const uint8_t choice_strip_original[] = {0x6a, 0xff, 0x68, 0xed, 0x63, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ChoiceStrip::Build", 0x8cbeb0, choice_strip_original, &choice_strip_build, &g_choice_strips);

// ---- FileLabel::Build(this, scope, name, which, file, value) (0x9ABD00): a label showing a file's name without its folder or ending ----
// thiscall, ret 0x14, gives this: its constructor, and lets go of the file name it is given. Named (0x6AF7E0) with its full name in its
// scope (its kind's own at 0x1341420); which (+0xE0), the file's name kept (+0xE4), the value (+0xF0), 12 (+0xF8) and a reference to
// nothing (+0xFC). Its title (+0xEC) shows the name cut after its last "/" and "\" and before its last ".", which is its tooltip too.
namespace {
// a text cut to a part of it (0xBD0810) when that part is another text
void cut(Text &text, int32_t from, int32_t count) {
    Text part;
    const Text *const kept = call<const Text *, Text *, int32_t, int32_t>(0xbd0810, &text, &part, from, count);
    if (kept->block != text.block) {
        let_go(text.block);
        text.block = kept->shared();
    }
}
int32_t last_of(Text &text, uint32_t mark) { return call<int32_t, const char *, int32_t>(0xbd0ab0, &text, name_at(mark), -1); }
}   // namespace
static volatile long g_file_labels;
static Window *__fastcall file_label_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t which, TextBlock *file,
                                           uint32_t value) {
    g_file_labels++;
    const uint32_t own_scope = 0x1341420;
    make_as(0x6af7e0, self, own_scope, scope, name);
    self->at(0xd4) = 0xf270f4, self->at(0xd8) = 0, self->at(0xe0) = which;
    self->at(0) = 0xf829b8, self->at(4) = 0xf829a0, self->at(0xd4) = 0xf8298c;
    *((uint8_t *)self + 0xdc) = 0;
    self->at(0xe4) = (uint32_t)(uintptr_t)file;
    file->holders++;
    self->at(0xe8) = 0;
    {
        void *const p = memory(0x118);
        *(Window **)&self->at(0xec) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x10) : nullptr;
    }
    self->at(0xf0) = value;
    *(float *)&self->at(0xf8) = 12.0f;
    in_place::reference_to(&self->at(0xfc), nullptr);
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x13049e4, 0);
    Window *const title = (Window *)(uintptr_t)self->at(0xec);
    call<void, uint32_t, Window *>(0x6b1330, title, 6, self);
    title->at(0x94) &= ~0x200u;
    {
        file->holders++;
        Text shown(file);
        int32_t at = last_of(shown, 0xf287f0);
        if (at != -1) cut(shown, at + 1, -1);
        at = last_of(shown, 0xf265e4);
        if (at != -1) cut(shown, at + 1, -1);
        at = last_of(shown, 0xf27994);
        if (at != -1) cut(shown, 0, at);
        change_text((Window *)(uintptr_t)self->at(0xec), 0x114, shown);
        call<void, const Text *>(0x6ae070, self, &shown);
    }
    let_go(file);
    return self;
}
static const uint8_t file_label_original[] = {0x6a, 0xff, 0x68, 0xe1, 0x17, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FileLabel::Build", 0x9abd00, file_label_original, &file_label_build, &g_file_labels);

// ---- ChildRow::Build(this, scope, name, said, picture, of, which) (0x6755A0): a row in a list of what something holds -----------------
// thiscall, ret 0x18, gives this: its constructor, and lets go of the text it is given. Made as a titled row (0x672520) with its full name
// in its scope (its kind's own at 0x12F81B0); an empty list of its own (+0x108 on), what it is of (+0x120), a part (+0x128) and the
// "ShowChildren" tick button (+0x12C); which (+0x130). It listens for the game's event 0x12F819C. With no which (-1) it shows the picture
// and the text given; otherwise it keeps a number for it (+0x104): 1000 less which when the game's name for it starts "Rota" (as the
// game's own finding says), else less which. The button unticked, with the game's two looks.
static volatile long g_child_rows;
static Window *__fastcall child_row_build(Window *self, void *, EditorScope *scope, Text *name, TextBlock *said, uint32_t picture,
                                          uint32_t of, int32_t which) {
    g_child_rows++;
    const uint32_t own_scope = 0x12f81b0;
    make_as(0x672520, self, own_scope, scope, name);
    self->at(0x110) = 0, self->at(0x11c) = 0, self->at(0x10c) = 0, self->at(0x108) = (uint32_t)(uintptr_t)&self->at(0x114);
    self->at(0x118) = (uint32_t)(uintptr_t)&self->at(0x108), self->at(0x114) = 0;
    self->at(0) = 0xf4fdc8, self->at(4) = 0xf4fdb4, self->at(0x120) = of;
    *((uint8_t *)self + 0x124) = 0;
    {
        void *const p = memory(0xd4);
        *(Window **)&self->at(0x128) = p ? call<Window *, uint32_t, uint32_t>(0x6af7e0, p, 0, 0) : nullptr;
    }
    {
        Window *button = nullptr;
        if (void *const p = memory(0x13c)) {
            const Text text(wide_text(name_at(0xf4fda4)));
            Text full;
            const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
            button = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, named, 7, 2);
        }
        *(Window **)&self->at(0x12c) = button;
    }
    self->at(0x130) = (uint32_t)which;
    listen_once(scope, own_scope, 0x12f819c, 0);
    call<void, uint32_t, Window *>(0x6b1330, (Window *)(uintptr_t)self->at(0x128), 6, self);
    call<void, uint32_t, Window *>(0x6b1330, (Window *)(uintptr_t)self->at(0x12c), 6, self);
    if (which == -1) {
        call<void, uint32_t, uint32_t>(0x6b01e0, (Window *)(uintptr_t)self->at(0xd4), picture, 0);
        TextBlock *&held = *(TextBlock **)((uint8_t *)(uintptr_t)self->at(0xd8) + 0x114);
        if (said != held) {
            let_go(held);
            held = said;
            said->holders++;
        }
    } else {
        int32_t number;
        {
            Text whole, start;
            const Text *const t = call<const Text *, Text *, int32_t>(0x672380, (uint8_t *)(uintptr_t)game(0x1106e38) + 0x84c, &whole, which);
            const Text *const first = call<const Text *, Text *, int32_t, int32_t>(0xbd0810, (void *)t, &start, 0, 4);
            number = call<int32_t, const char *>(0xbcec90, (void *)first, name_at(0xf2a874)) ? 1000 - which : -which;
        }
        self->at(0x104) = (uint32_t)number;
    }
    Window *const button = (Window *)(uintptr_t)self->at(0x12c);
    call<void, uint32_t>(0x67a580, button, 0);
    {
        const uint32_t lit = game(0x1300d54), plain = game(0x12fefcc);
        call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x67b710, button, lit, lit, plain, plain, plain, lit, 1);
    }
    let_go(said);
    return self;
}
static const uint8_t child_row_original[] = {0x6a, 0xff, 0x68, 0x05, 0x89, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ChildRow::Build", 0x6755a0, child_row_original, &child_row_build, &g_child_rows);

// ---- EditBox::Build(this, scope, name, how, value) (0x6846F0): a box text is typed into, with its keys ---------------------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a titled part (0x6AAE60) with its full name in its scope (its kind's own at
// 0x12F8428), its look 0x400 and 8 when how has 8, else 0x10 (as the game works it out from how, by its bits). What hears
// of it (+0x114, the game's colours 0x10EC9E8), black (+0x12C), its text (+0x130), when it was made (+0x138, 0xC1A8C0), the value
// (+0x148) and three sets of keys (+0x14C, +0x190, +0x1D4). It listens for the game's event 0x1400128 and takes its keys (to move left
// and right with the two shifts, to the start and end, up and down). How it is shows in its flags; unless the last says not, a caret
// (+0x144, 0x68E950). Its text the game's 0xF5180C, its picture the game's 0x13049E4, not framed, its border 4.
static volatile long g_edit_boxes;
static Window *__fastcall edit_box_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t how, uint32_t value) {
    g_edit_boxes++;
    const uint32_t own_scope = 0x12f8428;
    const uint32_t eight = how & 8;
    make_as(0x6aae60, self, own_scope, scope, name, (~(how + how) & 0x10) | eight | 0x400);
    call<void, uint32_t>(0xcd2b30, &self->at(0x114), game(0x10ec9e8));
    self->at(0x11c) = 0xf270f4, self->at(0x120) = 0;
    self->at(0) = 0xf51710, self->at(4) = 0xf516fc, self->at(0x114) = 0xf516f4, self->at(0x11c) = 0xf516e0;
    self->at(0x124) = 0, self->at(0x128) = 0, self->at(0x12c) = 0xff000000;
    self->at(0x130) = (uint32_t)(uintptr_t)no_wide_text();
    const uint64_t now = ((uint64_t(__cdecl *)())0xc1a8c0)();
    self->at(0x148) = value;
    self->at(0x138) = (uint32_t)now, self->at(0x13c) = (uint32_t)(now >> 32), self->at(0x144) = 0;
    for (uint32_t at : {0x14cu, 0x190u, 0x1d4u}) call<void>(0xbd2740, &self->at(at));
    listen_once(scope, own_scope, 0x1400128, 0x114);
    auto key = [self](uint32_t keys, uint32_t first, uint32_t also) {
        uint32_t combination[5];
        const void *const made = call<const void *, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, combination, first, also, 0, 0);
        call<void, const void *>(0xbd34e0, &self->at(keys), made);
    };
    key(0x14c, 0x200002e, 0x200001d), key(0x14c, 0x200002e, 0x200006b);
    key(0x190, 0x200002f, 0x200001d), key(0x190, 0x200002f, 0x200006b), key(0x190, 0x2000080, 0x200002a), key(0x190, 0x2000080, 0x2000036);
    key(0x1d4, 0x200002d, 0x200001d), key(0x1d4, 0x200002d, 0x200006b);
    if (how & 1) self->at(0x94) |= 0x400000;
    if (how & 2) self->at(0x94) |= 0x800000;
    if (how & 4) self->at(0x94) |= 0x1000000;
    if (eight) self->at(0x94) |= 0x2000000;
    if (how & 0x20) self->at(0x94) |= 0x10000000;
    if (!((self->at(0x94) >> 28) & 1)) {
        void *const p = memory(0x120);
        self->at(0x144) = p ? (uint32_t)(uintptr_t)call<void *, uint32_t, uint32_t, Window *>(0x68e950, p, 0, 0, self) : 0;
    }
    {
        let_go((TextBlock *)(uintptr_t)self->at(0x130));
        void *const p = memory(0x10);
        self->at(0x130) = p ? (uint32_t)(uintptr_t)call<TextBlock *, const char *>(0xbcf850, p, name_at(0xf5180c)) : 0;
    }
    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x13049e4, 0);
    self->at(0x94) &= ~0x18u;
    *(float *)&self->at(0x108) = 4.0f;
    return self;
}
static const uint8_t edit_box_original[] = {0x6a, 0xff, 0x68, 0x26, 0xa2, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("EditBox::Build", 0x6846f0, edit_box_original, &edit_box_build, &g_edit_boxes);

// ---- ObjectivesPanel::Build(this, scope, name) (0x6EEDB0): the scenario's objectives, three rows of them ------------------------------
// thiscall, ret 8, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x13060F4); what
// hears of it (+0xD4, the game's colours 0x10EC9E8), two titles (+0x110, +0x114) and a picture (+0x118). It listens for the game's event
// 0x1400128. Which of its two slots is free (+0x100: the first of the game's 10th and 11th not taken, as its list at 0x13060FC, made if
// it is not there yet, says). Then three rows: a title (+0xDC on) with the game's text and colour, 47 across, 457 by 31; a picture
// (+0xE8 on) and the game's tick picture (+0xF4 on, not shown). Its rows filled (0x6EDEB0) and it is the game's panel (0x13060F0).
static volatile long g_objectives_panels;
static Window *__fastcall objectives_panel_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_objectives_panels++;
    const uint32_t own_scope = 0x13060f4;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x6af7e0, self, own_scope, scope, name);
    call<void, uint32_t>(0xcd2b30, &self->at(0xd4), game(0x10ec9e8));
    self->at(0) = 0xf66d50, self->at(4) = 0xf66d38, self->at(0xd4) = 0xf66d30;
    self->at(0x100) = 0, self->at(0x104) = 0, self->at(0x108) = 0, self->at(0x10c) = 0;
    for (uint32_t at : {0x110u, 0x114u}) {
        void *const p = memory(0x118);
        part(at) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x208) : nullptr;
    }
    {
        void *const p = memory(0xd4);
        part(0x118) = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x69a280, p, 0, 0, 0x12fd300, 0) : nullptr;
    }
    listen_once(scope, own_scope, 0x1400128, 0xd4);
    uint32_t slot = 10;
    do {
        if (!game(0x13060fc))
            if (void *const p = memory(0x48)) call<void, uint32_t>(0x6ef4f0, p, 0);
        if (!call<uint32_t, uint32_t>(0x6ef460, (void *)(uintptr_t)game(0x13060fc), slot)) break;
    } while (++slot < 12);
    self->at(0x100) = slot - 10;
    call<void, uint32_t, Window *>(0x6b1330, part(0x118), 6, self);
    for (uint32_t k = 0; k < 3; k++) {
        Window *title = nullptr;
        if (void *const p = memory(0x130))
            title = call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x6ab4e0, p, 0, 0, game(0x10ef5a8 + 4 * k), 0x210);
        part(0xdc + 4 * k) = title;
        call<void, uint32_t>(0xbd14e0, (uint8_t *)title + 0xec, 0x1301cf0);
        const uint32_t colour = game(0x1303914);
        title->at(0xe4) = colour, title->at(0xe8) = colour;
        *(float *)&title->at(0x108) = 47.0f;
        {
            const float left = *(const float *)&title->at(0x7c), top = *(const float *)&title->at(0x80);
            float sides[4] = {left, top, (float)((Exact)left + 457.0f), (float)((Exact)top + 31.0f)};
            call<void, float *>(0x6afaf0, title, sides);
        }
        call<void, uint32_t, uint32_t>(0x6b0230, title, 0x13049e4, 0);
        call<void, uint32_t>(0x6ad0b0, title, 0xffe5e5e5);
        call<void, uint32_t, Window *>(0x6b1330, title, 6, self);
        {
            void *const p = memory(0xd4);
            part(0xe8 + 4 * k) = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x69a280, p, 0, 0, game(0x10ef5b4 + 4 * k), 1) : nullptr;
        }
        call<void, uint32_t, Window *>(0x6b1330, part(0xe8 + 4 * k), 6, self);
        Window *tick = nullptr;
        if (void *const p = memory(0xd4)) {
            const NamedText picture(0xf66e84, 0x41cb90);
            tick = call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x69a280, p, 0, 0, picture.found, 1);
        }
        part(0xf4 + 4 * k) = tick;
    }
    call<void>(0x6edeb0, self);
    *(Window **)(uintptr_t)0x13060f0 = self;
    return self;
}
static const uint8_t objectives_panel_original[] = {0x6a, 0xff, 0x68, 0xf0, 0x70, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ObjectivesPanel::Build", 0x6eedb0, objectives_panel_original, &objectives_panel_build, &g_objectives_panels);
