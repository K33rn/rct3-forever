// Hand-written batch 9za: more windows of the game's own, each built from its parts. Written from what each function does (see
// docs/notes/rewritten.md); the equivalence test checks each against the game's own.
#include "window_pages.h"
#include "in_place_call.h"
#include <cstring>
#include <initializer_list>

namespace {
// a part made in the memory it asks for, named after `name` in its window and the window's kind's scope
template <class... A> Window *named_part(Window *self, uint32_t own_scope, uint32_t size, uint32_t name, uint32_t maker, A... a) {
    void *const p = memory(size);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(name)));
    Text full;
    const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
    return call<Window *, uint32_t, const Text *, A...>(maker, p, 0, named, a...);
}
// every `mark` (the game's C text) in a text replaced by another (0xCD23A0)
void replace_mark(Text &in, uint32_t mark, const uint16_t *with) {
    const Text by(wide_or_none(with));
    const Text named(wide_text(name_at(mark)));
    ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&in, &named, &by);
}
// a part's size (its call 0x20), into the room given
const float *size_of(Window *w, float *room) { return (*(const float *(__thiscall **)(Window *, float *))((uint8_t *)(uintptr_t)w->at(0) + 0x20))(w, room); }
}   // namespace

// ---- StallItemLine::Build(this, scope, name, on, item, stall) (0xA37A50): one of a stall's items: its colours, icon, name and price -----
// thiscall, ret 0x14, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x134289C); what
// hears of it (+0xD4, 0x6AF6C0) and its colours (+0xF4); what it is on (+0xF8), the item (+0x100), the stall (+0xFC). Its parts: the
// colours (+0x104, 0x6452F0) in a frame (+0x108), the icon (+0x10C, its picture the item's), the name (+0x110: its text +0x120 the
// item's own, told of by +0x124; when 0x1103B9C asks, green or red by whether the item's text holds "%ME%") and the price slider (+0x114,
// 0 to 2000 by 5, its value the item's +0x58). The line's tooltip is to drag it. Then a tick box for each of the item's choices (+0x118,
// +0x11C as many) the stall has, its bit of the item's +0x60, and its text the game's with the choice's and the item's names in it;
// the colours shown only for an item that has them (its +0x28's bit 0x4000), the frame hidden otherwise.
static volatile long g_stall_item_lines;
static Window *__fastcall stall_item_line_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *item,
                                                uint8_t *stall) {
    g_stall_item_lines++;
    const uint32_t own_scope = 0x134289c;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x6af7e0, self, own_scope, scope, name);
    call<void, Window *>(0x6af6c0, &self->at(0xd4), self);
    self->at(0xf4) = 0xf3391c;
    self->at(0) = 0xf89ba8, self->at(4) = 0xf89b90, self->at(0xd4) = 0xf89b64, self->at(0xf4) = 0xf89b5c;
    self->at(0xf8) = on, self->at(0xfc) = (uint32_t)(uintptr_t)stall, self->at(0x100) = (uint32_t)(uintptr_t)item;
    part(0x104) = named_part(self, own_scope, 0x1bc, 0xf34b20, 0x6452f0, 0u, &self->at(0xf4), 0u, 1u);
    {
        void *const p = memory(0xd4);
        part(0x108) = p ? call<Window *, uint32_t, uint32_t>(0x6af7e0, p, 0, 0) : nullptr;
    }
    part(0x10c) = named_part(self, own_scope, 0xd4, 0xf89644, 0x6af7e0);
    part(0x110) = named_part(self, own_scope, 0x220, 0xf2a894, 0x6846f0, game(0xf516dc), 0u);
    part(0x114) = named_part(self, own_scope, 0x10c, 0xf8977c, 0x6a8d00, 0x5010u);
    self->at(0x118) = 0, self->at(0x11c) = 0;
    self->at(0x120) = (uint32_t)(uintptr_t)no_wide_text();
    listen_once(scope, own_scope, 0x1305d04, 0xd4);
    uint8_t *const its = (uint8_t *)(uintptr_t)self->at(0x100);
    auto kind = [self]() { return *(uint8_t **)((uint8_t *)(uintptr_t)self->at(0x100) + 0x9c); };
    call<void, uint32_t, uint32_t>(0x6b01e0, part(0x10c), *(const uint32_t *)(kind() + 0x14), 0);
    part(0x10c)->at(0x94) |= 0x18;
    {
        const NamedText tip(0xf89cec);
        call<void, const uint32_t *>(0xbd14e0, (uint8_t *)self + 0x9c, tip.found);
    }
    call<void, uint32_t, uint32_t, uint32_t>(0x6a8350, part(0x114), 0, 0x7d0, 5);
    call<void, uint8_t *>(0x6a8380, part(0x114), (uint8_t *)(uintptr_t)self->at(0x100) + 0x58);
    call<void, uint32_t, uint32_t>(0x6a7910, part(0x114), 0x1f006, 0x1004);
    call<void>(0xa35f80, self);
    {
        Text called;
        const Text *const named = call<const Text *, Text *>(0xa30980, (void *)(uintptr_t)self->at(0x100), &called);
        change_text(self, 0x120, *named);
    }
    part(0x110)->at(0x124) = (uint32_t)(uintptr_t)&self->at(0x120);
    {
        void *const p = memory(0x20);
        self->at(0x124) = p ? (uint32_t)(uintptr_t)call<void *, Window *, uint32_t *>(0x6af710, p, part(0x110), &self->at(0xd4)) : 0;
    }
    if (game(0x1103b9c)) {
        const int32_t at = call<int32_t, const char *, uint32_t>(0xbd0960, (uint8_t *)(uintptr_t)self->at(0x100) + 0x64, name_at(0xf31f48), 0);
        call<void, uint32_t>(0x6ad0b0, part(0x110), at == -1 ? 0xffff0000 : 0xff00ff00);
    }
    for (uint32_t at : {0x10cu, 0x110u, 0x114u, 0x108u}) call<void, uint32_t, Window *>(0x6b1330, part(at), 6, self);
    call<void, uint32_t, Window *>(0x6b1330, part(0x104), 6, part(0x108));
    call<void, uint32_t, uint32_t>(0x67b800, part(0x104), game(0x13049ec), 0);
    {
        const NamedText tip(0xf3403c);
        call<void, const uint32_t *>(0xbd14e0, (uint8_t *)part(0x104) + 0x9c, tip.found);
    }
    {
        const uint32_t choices = *(const uint32_t *)(kind() + 0x5c);
        if (self->at(0x118)) ((void(__cdecl *)(uint32_t))0xbce010)(self->at(0x118)), self->at(0x118) = 0;
        if (choices) self->at(0x118) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(choices * 4);
        self->at(0x11c) = choices;
    }
    for (int32_t k = 0; k < *(const int32_t *)(kind() + 0x5c); k++) {
        uint8_t *const choice = k >= 0 && k < *(const int32_t *)(kind() + 0x5c) ? (*(uint8_t ***)(kind() + 0x60))[k] : nullptr;
        const uint8_t *const has = (const uint8_t *)(uintptr_t)self->at(0xfc);
        const int32_t had = *(const int32_t *)(has + 0x108);
        bool there = false;
        for (int32_t i = 0; i < had; i++)
            if (*(uint8_t *const *)(has + 0xf0 + 4 * i) == choice) {
                there = true;
                break;
            }
        Window **const boxes = (Window **)(uintptr_t)self->at(0x118);
        if (!there) {
            boxes[k] = nullptr;
            continue;
        }
        {
            Window *box = nullptr;
            if (void *const p = memory(0x144)) {
                Text full;
                const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, (const Text *)(*(uint8_t *const *)choice + 0x40),
                                                                                              self, game(own_scope));
                box = call<Window *, uint32_t, const Text *>(0x6abd90, p, 0, named);
            }
            ((Window **)(uintptr_t)self->at(0x118))[k] = box;
        }
        Window *const box = ((Window **)(uintptr_t)self->at(0x118))[k];
        call<void, uint8_t *, uint32_t>(0x6abd60, box, (uint8_t *)(uintptr_t)self->at(0x100) + 0x60, 1u << k);
        auto check = []() {
            const NamedText named(0xf89cd8);
            return wide_or_none(named.chars());
        };
        Text said(check());
        replace_mark(said, 0xf89974, *(const uint16_t *const *)(choice + 4));
        replace_mark(said, 0xf89cbc, *(const uint16_t *const *)(kind() + 0xc));
        call<void, const Text *>(0x6ae070, ((Window **)(uintptr_t)self->at(0x118))[k], &said);
        call<void, uint32_t, Window *>(0x6b1330, ((Window **)(uintptr_t)self->at(0x118))[k], 6, self);
    }
    const uint32_t coloured = (*(const uint32_t *)(kind() + 0x28) & 0x4000) ? 1 : 0;
    call<void, uint32_t>(0x644e90, part(0x104), coloured);
    if (!coloured) call<void>(0x6b0990, part(0x108));
    return self;
}
static const uint8_t stall_item_line_original[] = {0x6a, 0xff, 0x68, 0x65, 0xdb, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StallItemLine::Build", 0xa37a50, stall_item_line_original, &stall_item_line_build, &g_stall_item_lines);

// ---- StallItemRows::Build(this, scope, name, on) (0xA34280): six pictures, then a row for each of a list's items -------------------------
// thiscall, ret 0xC, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x1342894); what it
// is on (+0xD4). Six pictures (+0xD8 on), each with the tooltip and picture the game keeps for it; the rows' frame (+0xF4, 0x6A43E0),
// and when the list (on's +0x220) is empty, a title saying so (+0xF0). Then a row of 0x2C bytes (+0xF8, +0xFC as many) for each item
// (0x591F40): its name (striped, the game's two colours by turns), its picture, its text, an icon (if the game has the picture) and six
// tick buttons (named after the item and their number, each with the game's six pictures and a text with the item's in it); the one
// the item says is ticked.
static volatile long g_stall_item_rows;
static Window *__fastcall stall_item_rows_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on) {
    g_stall_item_rows++;
    const uint32_t own_scope = 0x1342894;
    auto made = [](uint32_t size) { return memory(size); };
    auto plain = [&made]() -> Window * {
        void *const p = made(0xd4);
        return p ? call<Window *, uint32_t, uint32_t>(0x6af7e0, p, 0, 0) : nullptr;
    };
    make_as(0x6af7e0, self, own_scope, scope, name);
    self->at(0xd4) = on, self->at(0) = 0xf89878, self->at(4) = 0xf89864;
    self->at(0xf0) = 0, self->at(0xf8) = 0, self->at(0xfc) = 0;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    for (uint32_t k = 0; k < 6; k++) {
        Window *const p = plain();
        *(Window **)&self->at(0xd8 + 4 * k) = p;
        call<void, uint32_t>(0xbd14e0, (uint8_t *)p + 0x9c, game(0x10ef154 + 4 * k));
        call<void, uint32_t, uint32_t>(0x6b01e0, p, game(0x13427e0 + 0x1c * k), 0);
        call<void, uint32_t, Window *>(0x6b1330, p, 6, self);
    }
    Window *const frame = [&]() -> Window * {
        void *const p = made(0x16c);
        if (!p) return nullptr;
        const Text text(wide_text(name_at(0xf50060)));
        Text full;
        const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
        return call<Window *, uint32_t, const Text *, uint32_t>(0x6a43e0, p, 0, named, 0);
    }();
    *(Window **)&self->at(0xf4) = frame;
    call<void, uint32_t, Window *>(0x6b1330, frame, 6, self);
    auto count = [self]() {
        uint32_t n = 0;
        for (void **node = *(void ***)((uint8_t *)(uintptr_t)self->at(0xd4) + 0x220); *node; node = (void **)*node) n++;
        return n;
    };
    if (!count()) {
        Window *said = nullptr;
        if (void *const p = made(0x130)) {
            const NamedText empty(0xf89a04);
            said = call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x6ab4e0, p, 0, 0, empty.found, 0x210);
        }
        *(Window **)&self->at(0xf0) = said;
        call<void, uint32_t, Window *>(0x6b1330, said, 6, self);
    }
    const uint32_t n = count();
    if (self->at(0xf8)) ((void(__cdecl *)(uint32_t))0xbce010)(self->at(0xf8)), self->at(0xf8) = 0;
    if (n) self->at(0xf8) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(n * 0x2c);
    self->at(0xfc) = n;
    for (uint32_t j = 0; j < self->at(0xfc); j++) {
        auto row = [self, j]() { return (uint32_t *)((uint8_t *)(uintptr_t)self->at(0xf8) + 0x2c * j); };
        row()[0] = call<uint32_t, uint32_t>(0x591f40, (void *)(uintptr_t)self->at(0xd4), j);
        auto its = [&row]() { return *(uint32_t **)((uint8_t *)(uintptr_t)row()[0] + 0x58); };
        auto its_name = [&its]() { return (const Text *)((uint8_t *)(uintptr_t)its()[0] + 0x40); };
        {
            Window *named = nullptr;
            if (void *const p = made(0xd4)) {
                Text full;
                const Text *const whole = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, its_name(), self, game(own_scope));
                named = call<Window *, uint32_t, const Text *>(0x6af7e0, p, 0, whole);
            }
            row()[1] = (uint32_t)(uintptr_t)named;
        }
        auto part = [&row](uint32_t k) { return (Window *)(uintptr_t)row()[k]; };
        call<void, uint32_t, uint32_t>(0x6b0230, part(1), 0x13049e4, 0);
        call<void, uint32_t>(0x6ad0b0, part(1), game(j & 1 ? 0x10f2058 : 0x10f2060));
        call<void, uint32_t, Window *>(0x6b1330, part(1), 6, (Window *)(uintptr_t)self->at(0xf4));
        row()[2] = (uint32_t)(uintptr_t)plain();
        call<void, uint32_t, uint32_t>(0x6b01e0, part(2), its()[2], 0);
        call<void, uint32_t, Window *>(0x6b1330, part(2), 6, part(1));
        {
            void *const p = made(0x118);
            row()[3] = p ? (uint32_t)(uintptr_t)call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x210) : 0;
        }
        {
            const Text text(wide_or_none((const uint16_t *)(uintptr_t)its()[1]));
            change_text(part(3), 0x114, text);
        }
        call<void, uint32_t, Window *>(0x6b1330, part(3), 6, part(1));
        row()[4] = (uint32_t)(uintptr_t)plain();
        bool pictured;
        {
            const NamedText icon(0xf899ec, 0x41cb90);
            pictured = icon.found[2] != 0;
        }
        if (pictured) {
            const NamedText icon(0xf899ec, 0x41cb90);
            call<void, const uint32_t *, uint32_t>(0x6b0230, part(4), icon.found, 0);
        }
        call<void, uint32_t, Window *>(0x6b1330, part(4), 6, part(1));
        for (uint32_t i = 0; i < 6; i++) {
            Window *tick = nullptr;
            if (void *const p = made(0x13c)) {
                Text number;
                written_number(number, (int32_t)i);
                Text marked, joined, full;
                call<void, Text *, const char *>(0x403be0, (void *)its_name(), &marked, name_at(0xf89700));
                call<void, Text *, const Text *>(0x403bb0, &marked, &joined, &number);
                const Text *const whole = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &joined, self, game(own_scope));
                tick = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, whole, 0x2d8134d5 + 6 * j + i, 7);
            }
            row()[5 + i] = (uint32_t)(uintptr_t)tick;
            {
                const NamedText a(0xf899d8, 0x41cb90), b(0xf899c0, 0x41cb90), c(0xf899a8, 0x41cb90), d(0xf89994, 0x41cb90),
                    e(0xf8997c, 0x41cb90), f(0xf899d8, 0x41cb90);
                call<void, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(
                    0x67b710, part(5 + i), f.found[2], e.found[2], d.found[2], c.found[2], b.found[2], a.found[2], 0);
            }
            Text said(wide_or_none((const uint16_t *)(uintptr_t)((const uint32_t *)(uintptr_t)game(0x10ef170 + 4 * i))[2]));
            replace_mark(said, 0xf89974, (const uint16_t *)(uintptr_t)its()[1]);
            call<void, const Text *>(0x6ae070, part(5 + i), &said);
            call<void, uint32_t, Window *>(0x6b1330, part(5 + i), 6, part(1));
        }
        call<void, uint32_t>(0x67a580, part(5 + *(const int32_t *)((uint8_t *)(uintptr_t)row()[0] + 0x54)), 1);
    }
    return self;
}
static const uint8_t stall_item_rows_original[] = {0x6a, 0xff, 0x68, 0xe4, 0xd5, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StallItemRows::Build", 0xa34280, stall_item_rows_original, &stall_item_rows_build, &g_stall_item_rows);

// ---- SceneryKindFilter::Build(this, scope, name) (0x8417F0): a slider, a button and a tick box for each kind of scenery -----------------
// thiscall, ret 8, gives this: its constructor. Made as a tool window (0x65A2D0) with its full name in its scope (its kind's own at
// 0x130BB1C), its picture the game's 0x12FBA48. A slider (+0x268) from 0.05 to 5 by 0.05 for its value (+0x26C, at first 3), the
// "Invert" button (+0x264), then 47 tick boxes (+0x260 down), each for its own bit (+0x1A4 down, each 1 at first), named by the game's
// table of kinds read backwards (the first seven with no name), 12 apart from 59 down. Its border 4, its size 80 by 200 more than it is.
namespace {
const uint32_t scenery_kinds[40] = {0xf77974, 0xf7796c, 0xf77964, 0xf7795c, 0xf34234, 0xf77950, 0xf77944, 0xf77938, 0xf7792c, 0xf77920,
                                    0xf77910, 0xf77904, 0xf778fc, 0xf778f0, 0xf778e0, 0xf778cc, 0xf778bc, 0xf3dc44, 0xf778b0, 0xf68fd8,
                                    0xf6fcb8, 0xf778a0, 0xf38208, 0xf77890, 0xf77884, 0xf77878, 0xf6587c, 0xf76944, 0xf77868, 0xf77858,
                                    0xf77848, 0xf77838, 0xf77824, 0xf77814, 0xf77804, 0xf777f4, 0xf777dc, 0xf777d0, 0xf777c4, 0xf777b4};
}   // namespace
static volatile long g_scenery_kind_filters;
static Window *__fastcall scenery_kind_filter_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_scenery_kind_filters++;
    const uint32_t own_scope = 0x130bb1c;
    make_as(0x65a2d0, self, own_scope, scope, name);
    self->at(0) = 0xf77560, self->at(4) = 0xf77548, self->at(0xd4) = 0xf77534;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    call<void, uint32_t, uint32_t>(0x6b0230, self, 0x12fba48, 0);
    *(float *)&self->at(0x26c) = 3.0f;
    float room[4];
    {
        void *const p = memory(0x10c);
        Window *const slider = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6a8d00, p, 0, 0, 0x5010) : nullptr;
        *(Window **)&self->at(0x268) = slider;
        call<void, float, float, float>(0x6a82d0, slider, 0.05f, 5.0f, 0.05f);
        call<void, uint32_t, uint32_t>(0x6a7920, slider, 3, 2);
        const float *const s = size_of(slider, room);
        float sides[4] = {5.0f, 8.0f, 55.0f, (float)((Exact)s[1] + 8.0f)};
        call<void, uint32_t, uint32_t, float *>(0x6b1640, slider, 6, self->at(0xe4), sides);
        call<void, uint32_t *>(0x6a8300, slider, &self->at(0x26c));
    }
    {
        void *const p = memory(0x13c);
        Window *const invert = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x67be80, p, 0, 0, 0x5587290, 1) : nullptr;
        *(Window **)&self->at(0x264) = invert;
        call<void, const char *>(0x67bb20, invert, name_at(0xf777ac));
        const float *const s = size_of(invert, room);
        float sides[4] = {5.0f, 28.0f, (float)((Exact)s[0] + 5.0f), (float)((Exact)s[1] + 28.0f)};
        call<void, uint32_t, uint32_t, float *>(0x6b1640, invert, 6, self->at(0xe4), sides);
    }
    float top = 59.0f;
    for (uint32_t k = 0; k < 47; k++) {
        uint32_t *const bit = &self->at(0x1a4 - 4 * k);
        *bit = 1;
        void *const p = memory(0x144);
        Window *const box = p ? call<Window *, uint32_t, uint32_t>(0x6abd90, p, 0, 0) : nullptr;
        const uint32_t which = 46 - k;
        call<void, const char *>(0x67bb20, box, which < 40 ? name_at(scenery_kinds[which]) : nullptr);
        call<void, uint32_t *, uint32_t>(0x6abd60, box, bit, 1);
        const float *const s = size_of(box, room);
        float sides[4] = {5.0f, top, (float)((Exact)s[0] + 5.0f), (float)((Exact)top + s[1])};
        call<void, uint32_t, uint32_t, float *>(0x6b1640, box, 6, self->at(0xe4), sides);
        *(Window **)&self->at(0x260 - 4 * k) = box;
        top = kept((Exact)top + 12.0f);
    }
    call<void, float>(0x659d10, self, 4.0f);
    {
        float sides[4] = {80.0f, 200.0f, (float)((Exact)*(const float *)&self->at(0x84) - *(const float *)&self->at(0x7c) + 80.0f),
                          (float)((Exact)*(const float *)&self->at(0x88) - *(const float *)&self->at(0x80) + 200.0f)};
        call<void, float *>(0x6afaf0, self, sides);
    }
    self->at(0x94) |= 0x18;
    return self;
}
static const uint8_t scenery_kind_filter_original[] = {0x6a, 0xff, 0x68, 0x73, 0x0b, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SceneryKindFilter::Build", 0x8417f0, scenery_kind_filter_original, &scenery_kind_filter_build, &g_scenery_kind_filters);

// ---- ScreenPanel::Build(this, scope, name, framed) (0xA46870): a panel the size of the screen, with two titles placed by its size --------
// thiscall, ret 0xC, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x13428F4); what
// hears of it (+0xD4, 0x6AF6C0) and its colours (+0xF4, the game's 0x10EC9E8); whether it is framed (+0x120); an empty list of its own
// (+0x124 on) and what tells it of the screen (+0x13C, 0x6AF710). Two titles (+0x168, +0x16C, 0xA465E0), each with the game's text and
// colour; placed the size of the screen window (0x12F83F0), the titles by its size (a 1024 by 768 screen's 256 by 32 and 24 high, and
// 256 by 16 and 16 high, both 512 wide). Then it is linked into the game's list of them (0x10F20A8).
static volatile long g_screen_panels;
static Window *__fastcall screen_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t framed) {
    g_screen_panels++;
    const uint32_t own_scope = 0x13428f4;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x6af7e0, self, own_scope, scope, name);
    call<void, Window *>(0x6af6c0, &self->at(0xd4), self);
    call<void, uint32_t>(0xcd2b30, &self->at(0xf4), game(0x10ec9e8));
    *((uint8_t *)self + 0x120) = framed;
    self->at(0) = 0xf8dd18, self->at(4) = 0xf8dd00, self->at(0xd4) = 0xf8dcd4, self->at(0xf4) = 0xf8dccc;
    *((uint8_t *)self + 0xfc) = 0, *((uint8_t *)self + 0xfd) = 1, *((uint8_t *)self + 0xfe) = 0;
    self->at(0x114) = 0, self->at(0x118) = 0, self->at(0x11c) = 0;
    self->at(0x12c) = 0, self->at(0x138) = 0, self->at(0x124) = (uint32_t)(uintptr_t)&self->at(0x130);
    self->at(0x130) = 0, self->at(0x128) = 0, self->at(0x134) = (uint32_t)(uintptr_t)&self->at(0x124);
    call<void, uint32_t, uint32_t *>(0x6af710, &self->at(0x13c), game(0x12f83f0), &self->at(0xd4));
    self->at(0x164) = (uint32_t)(uintptr_t)self;
    part(0x168) = named_part(self, own_scope, 0x11c, 0xf8dcc0, 0xa465e0, 0x12u, self, 0u);
    part(0x16c) = named_part(self, own_scope, 0x11c, 0xf8dcb4, 0xa465e0, 0x12u, self, 1u);
    listen_once(scope, own_scope, 0x1305d04, 0xd4);
    {
        const Window *const screen = (const Window *)(uintptr_t)game(0x12f83f0);
        const float *const s = (const float *)screen;
        float sides[4] = {0.0f, 0.0f, (float)((Exact)s[0x84 / 4] - s[0x7c / 4]), (float)((Exact)s[0x88 / 4] - s[0x80 / 4])};
        call<void, uint32_t, const Window *, float *>(0x6b1640, self, 4, screen, sides);
    }
    if (framed) self->at(0x94) |= 0x18;
    auto titled = [self, &part](uint32_t at, uint32_t text, uint32_t colour, float down, float high) {
        Window *const t = part(at);
        call<void, uint32_t>(0xbd14e0, (uint8_t *)t + 0xec, text);
        t->at(0xe4) = game(colour), t->at(0xe8) = game(colour);
        const float *const m = (const float *)self;
        const Exact wide = ((Exact)m[0x84 / 4] - m[0x7c / 4]) * 0.0009765625f, tall = ((Exact)m[0x88 / 4] - m[0x80 / 4]) * 0.0013020833721384406f;
        const Exact across = wide * 512.0f, height = tall * high, left = wide * 256.0f, top = tall * down;
        const float top_kept = kept(top);
        float sides[4] = {(float)left, top_kept, (float)(left + across), (float)(height + top_kept)};
        call<void, uint32_t, Window *, float *>(0x6b1640, t, 6, self, sides);
    };
    titled(0x168, 0x12fe854, 0x12f9570, 32.0f, 24.0f);
    titled(0x16c, 0x12fc490, 0x1302388, 16.0f, 16.0f);
    self->at(0x100) = 0, self->at(0x104) = 0, self->at(0x108) = 0, self->at(0x10c) = 0, self->at(0x110) = 0;
    {
        uint32_t *const list = (uint32_t *)(uintptr_t)game(0x10f20a8), *const node = &self->at(0x15c);
        node[0] = list[0];
        ((uint32_t *)(uintptr_t)list[0])[1] = (uint32_t)(uintptr_t)node;
        node[1] = (uint32_t)(uintptr_t)list;
        list[0] = (uint32_t)(uintptr_t)node;
    }
    return self;
}
static const uint8_t screen_panel_original[] = {0x6a, 0xff, 0x68, 0xf6, 0xf5, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ScreenPanel::Build", 0xa46870, screen_panel_original, &screen_panel_build, &g_screen_panels);

// ---- AvatarScreen::Build(this, scope, name) (0x7507D0): the screen panel that holds the avatar editor ---------------------------------
// thiscall, ret 8, gives this: its constructor. Made as a framed screen panel (0xA46870) with its full name in its scope (its kind's own
// at 0x13064D0). What it keeps (+0x174, 0x74EBB0), a title (+0x17C), a titled part over what it keeps (+0x180, 0x7473B0), the editor
// itself (+0x184, 0x749DC0) and a list of its own (+0x18C). The editor's six looks: three by two, each 1.6 and with its picture (the
// game's, each checked there); the editor scaled (0xA455D0, for 734 by 527), both it and the titled part the panel's size; the editor
// hidden, then both told to start (0x7485B0, 0x74E710).
static volatile long g_avatar_screens;
static Window *__fastcall avatar_screen_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_avatar_screens++;
    const uint32_t own_scope = 0x13064d0;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0xa46870, self, own_scope, scope, name, 1u);
    self->at(0x170) = 0xf2dfd4;
    self->at(0) = 0xf6bd88, self->at(4) = 0xf6bd74, self->at(0xd4) = 0xf6bd48, self->at(0xf4) = 0xf6bd40, self->at(0x170) = 0xf6bd3c;
    {
        void *const p = memory(0x24);
        self->at(0x174) = p ? (uint32_t)(uintptr_t)call<void *>(0x74ebb0, p) : 0;
    }
    self->at(0x178) = 0;
    {
        void *const p = memory(0x118);
        part(0x17c) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x210) : nullptr;
    }
    {
        void *const p = memory(0x100);
        part(0x180) = p ? call<Window *, uint32_t, uint32_t, uint32_t, Window *>(0x7473b0, p, 0, 0, self->at(0x174), self) : nullptr;
    }
    {
        void *const p = memory(0x490);
        part(0x184) = p ? call<Window *, uint32_t, uint32_t, Window *>(0x749dc0, p, 0, 0, self) : nullptr;
    }
    self->at(0x188) = 0;
    call<void, uint32_t, uint32_t, uint32_t>(0x6a5e20, &self->at(0x18c), 0, 1, 0);
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    ((void(__cdecl *)())0x7bea50)();
    struct Look {
        uint32_t across, down;
        float size;
        uint32_t picture;
    } looks[6];
    const uint32_t pictures[6] = {0xf4e2f0, 0xf4e2d0, 0xf4e2b0, 0xf4e290, 0xf4e274, 0xf4e254};
    for (uint32_t k = 0; k < 6; k++) {
        looks[k].across = k / 2, looks[k].down = k % 2, looks[k].size = 1.6f;
        const NamedText picture(pictures[k], 0x41cb90);
        const uint32_t *checked = picture.found;
        ((void(__fastcall *)(const uint32_t **))0x431360)(&checked);
        looks[k].picture = picture.found[2];
    }
    {
        uint8_t *const kept = (uint8_t *)part(0x184) + 0xec;
        call<void, uint32_t>(0x745b10, kept, 6);
        for (uint32_t k = 0; k < 6; k++) memcpy(*(uint8_t **)kept + 0x10 * k, &looks[k], 0x10);
    }
    float room[4];
    size_of(part(0x184), room);
    {
        float out[2];
        const float wanted[2] = {734.0f, 527.0f};
        call<void, float *, const float *>(0xa455d0, self, out, wanted);
    }
    auto as_big = [self](Window *w) {
        const float *const m = (const float *)self;
        float sides[4] = {0.0f, 0.0f, (float)((Exact)m[0x84 / 4] - m[0x7c / 4]), (float)((Exact)m[0x88 / 4] - m[0x80 / 4])};
        call<void, uint32_t, Window *, float *>(0x6b1640, w, 6, self, sides);
    };
    as_big(part(0x184));
    call<void>(0x6b0990, part(0x184));
    size_of(part(0x180), room);
    as_big(part(0x180));
    if (part(0x180)) call<void>(0x7485b0, part(0x180));
    self->at(0x178) = 0;
    if (part(0x184)) call<void, uint32_t>(0x74e710, part(0x184), 0);
    return self;
}
static const uint8_t avatar_screen_original[] = {0x6a, 0xff, 0x68, 0xf1, 0xf8, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AvatarScreen::Build", 0x7507d0, avatar_screen_original, &avatar_screen_build, &g_avatar_screens);
