// Hand-written batch 9z: more windows of the game's own, each built from its parts. Written from what each function does (see
// docs/notes/rewritten.md); the equivalence test checks each against the game's own.
#include "window_pages.h"
#include "in_place_call.h"

namespace {
// a part made in the memory it asks for, with four more words for its maker (or none, when there is no memory)
Window *made_at(uint32_t size, uint32_t maker, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    void *const p = memory(size);
    return p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(maker, p, a, b, c, d) : nullptr;
}
// a part put in another (0x6B1640) at a place
void put_on(Window *part, uint32_t how, Window *in, float left, float top, float right, float bottom) {
    float place[4] = {left, top, right, bottom};
    call<void, uint32_t, Window *, float *>(0x6b1640, part, how, in, place);
}
float float_at(uint32_t address) { return *(const float *)(uintptr_t)address; }
// a window's size (its slot 0x20)
const float *size_of(Window *w, float *room) { return (*(const float *(__thiscall **)(Window *, float *))((uint8_t *)(uintptr_t)w->at(0) + 0x20))(w, room); }
}   // namespace
// ---- GuestNeedsCard::Build(this, scope, name, on, guest) (0x64DC40): a guest's needs with their name, thoughts and figures ----------------
// thiscall, ret 0x10, gives this: its constructor. Made as a guest's needs (0x64C950) with its full name in its scope (its kind's own at
// 0x12F8040), the guest (+0x13C). More parts on its area (+0xE0): a title (+0x140, its edges 8 and its text's 48 by 16) where the game
// keeps it (0x12F8030), the guest's own name bar (+0x144, 0x7E2810, and +0x148 no one yet), and two of the guest's figures (+0x100,
// +0x10C) at the place the game keeps (0x12F804C) with the bar under them; and the needs' blanks are told which of the guest's numbers
// each shows.
static volatile long g_guest_needs_cards;
static Window *__fastcall guest_needs_card_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *guest) {
    g_guest_needs_cards++;
    const uint32_t own_scope = 0x12f8040;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x64c950, self, own_scope, scope, name, on, guest);
    self->at(0) = 0xf4aa00, self->at(4) = 0xf4a9ec, self->at(0xd8) = 0xf4a9e4, self->at(0x13c) = (uint32_t)(uintptr_t)guest;
    part(0x140) = made_at(0x130, 0x6ab4e0, 0, 0, 0x12fbccc, 0x210);
    {
        void *const p = memory(0x118);
        part(0x144) = p ? call<Window *, uint32_t, uint32_t, uint8_t *>(0x7e2810, p, 0, 0, guest) : nullptr;
    }
    self->at(0x148) = 0xffffffff;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    Window *const area = part(0xe0);
    const float title_at = float_at(0x12f8030);
    call<void, uint32_t, uint32_t>(0x6a9e50, part(0x140), 8, 8);
    call<void, uint32_t, uint32_t>(0x6a9e50, part(0x140), 0x30, 0x10);
    put_on(part(0x140), 6, area, title_at, 4.0f, (float)((Exact)title_at + 150.0f), 32.0f);
    call<void, uint8_t *>(0x6a3120, part(0xec), guest + 0x41c);
    float room[2];
    part(0x100) = made_at(0x11c, 0x7e2270, 0, 0, (uint32_t)(uintptr_t)guest, 0);
    const float *s = size_of(part(0x100), room);
    {
        const float left = float_at(0x12f804c);
        put_on(part(0x100), 6, area, left, 77.0f, (float)((Exact)s[0] + left), (float)((Exact)s[1] + 77.0f));
    }
    part(0x10c) = made_at(0x160, 0x7e2e60, 0, 0, 0x15, (uint32_t)(uintptr_t)guest);
    s = size_of(part(0x10c), room);
    {
        const float left = float_at(0x12f804c);
        put_on(part(0x10c), 6, area, left, 47.0f, (float)((Exact)s[0] + left), (float)((Exact)s[1] + 47.0f));
    }
    static const struct { uint16_t part, number; } shows[] = {{0x114, 0x418}, {0x11c, 0x428}, {0x124, 0x42c}, {0xf4, 0x420}, {0x134, 0x424}, {0x12c, 0x430}};
    for (const auto &it : shows) call<void, uint8_t *>(0x6a3120, part(it.part), guest + it.number);
    s = size_of(part(0x144), room);
    {
        const float left = float_at(0x12f804c);
        put_on(part(0x144), 6, area, left, 11.0f, (float)((Exact)s[0] + left), (float)((Exact)s[1] + 11.0f));
    }
    *(uint32_t *)(uintptr_t)0x10eeb74 = 4;
    return self;
}
static const uint8_t guest_needs_card_original[] = {0x6a, 0xff, 0x68, 0x20, 0x33, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GuestNeedsCard::Build", 0x64dc40, guest_needs_card_original, &guest_needs_card_build, &g_guest_needs_cards);

// ---- StaffNeedsCard::Build(this, scope, name, on, staff) (0x64E110): a staff member's needs, as a guest's are, with their figures ----------
// thiscall, ret 0x10, gives this: its constructor. Made as a guest's needs (0x64C950) of the guest the staff member is (0x772B50) with
// its full name in its scope (its kind's own at 0x12F8010), the staff member (+0x13C). On its area (+0xE0): two of their figures
// (+0x100, +0x10C) at the place the game keeps (0x12F804C); and the needs' blanks are told which of their numbers each shows.
static volatile long g_staff_needs_cards;
static Window *__fastcall staff_needs_card_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *staff) {
    g_staff_needs_cards++;
    const uint32_t own_scope = 0x12f8010;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    with_full_name(own_scope, scope, name, [=](const EditorScope *in, const Text *full) {
        const uint32_t as_guest = call<uint32_t>(0x772b50, staff);
        call<void, const EditorScope *, const Text *, uint32_t, uint32_t>(0x64c950, self, in, full, on, as_guest);
    });
    self->at(0) = 0xf4c240, self->at(4) = 0xf4c228, self->at(0xd8) = 0xf4c220, self->at(0x13c) = (uint32_t)(uintptr_t)staff;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    Window *const area = part(0xe0);
    call<void, uint8_t *>(0x6a3120, part(0xec), staff + 0xb4);
    float room[2];
    part(0x100) = made_at(0x11c, 0x7e2270, 0, 0, 0, (uint32_t)(uintptr_t)staff);
    const float *s = size_of(part(0x100), room);
    {
        const float left = float_at(0x12f804c);
        put_on(part(0x100), 6, area, left, 77.0f, (float)((Exact)s[0] + left), (float)((Exact)s[1] + 77.0f));
    }
    if (void *const p = memory(0x160)) {
        const uint32_t as_guest = call<uint32_t>(0x772b50, staff);
        part(0x10c) = call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x7e2e60, p, 0, 0, 0x15, as_guest);
    } else part(0x10c) = nullptr;
    s = size_of(part(0x10c), room);
    {
        const float left = float_at(0x12f804c);
        put_on(part(0x10c), 6, area, left, 47.0f, (float)((Exact)s[0] + left), (float)((Exact)s[1] + 47.0f));
    }
    static const struct { uint16_t part, number; } shows[] = {{0x114, 0xb0}, {0x11c, 0xc0}, {0x124, 0xc4}, {0xf4, 0xb8}, {0x134, 0xbc}, {0x12c, 0xc8}};
    for (const auto &it : shows) call<void, uint8_t *>(0x6a3120, part(it.part), staff + it.number);
    return self;
}
static const uint8_t staff_needs_card_original[] = {0x6a, 0xff, 0x68, 0x8a, 0x33, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StaffNeedsCard::Build", 0x64e110, staff_needs_card_original, &staff_needs_card_build, &g_staff_needs_cards);

// ---- PersonNameStrip::Build(this, scope, name, on, person) (0x654840): a titled strip with a person's name, kept up as they change -----
// thiscall, ret 0x10, gives this: its constructor. Made (0x64E550) with its full name in its scope (its kind's own at 0x12F802C). It keeps
// in itself (+0xE4) what hears of the person's changes, with its own empty lists. Its parts: a title (+0x100, a text the game keeps), and
// the person's name (+0x104, 0x7E3CF0, of kind 3: in red) put just right of the title, as wide as it already is; +0x108 nothing yet. Then
// the name made 275 wide (as high as it asks), the listener told of the person (0x64B060), and a link between the two put first in both
// the listener's list of links (its +0x14) and the person's (+0x348).
static volatile long g_person_name_strips;
static Window *__fastcall person_name_strip_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *person) {
    g_person_name_strips++;
    const uint32_t own_scope = 0x12f802c;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x64e550, self, own_scope, scope, name, on);
    uint32_t *const hears = &self->at(0xe4);
    auto address = [](const void *p) { return (uint32_t)(uintptr_t)p; };
    hears[0] = 0xf4c540, hears[1] = address(hears + 4), hears[2] = 0, hears[3] = 0, hears[4] = 0, hears[5] = address(hears + 1), hears[6] = 0;
    self->at(0) = 0xf4c558, self->at(4) = 0xf4c544;
    part(0x100) = made_at(0x130, 0x6ab4e0, 0, 0, 0x12feb10, 0x210);
    part(0x104) = made_at(0x11c, 0x7e3cf0, 0, 0, 3, address(person));
    self->at(0x108) = 0;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    float room[2];
    Window *const title = part(0x100);
    const float *s = size_of(title, room);
    put_on(title, 6, self, 30.0f, 2.0f, (float)((Exact)s[0] + 30.0f), (float)((Exact)s[1] + 2.0f));
    Window *const named = part(0x104);
    named->at(0xe0) = 0xffff0000;
    {
        auto edge = [](Window *w, uint32_t at) { return *(const float *)&w->at(at); };
        const Exact left = (Exact)edge(title, 0x84) + 5.0f, top = edge(title, 0x80);
        put_on(named, 6, self, (float)left, (float)top, (float)(((Exact)edge(named, 0x84) - edge(named, 0x7c)) + left),
               (float)(((Exact)edge(named, 0x88) - edge(named, 0x80)) + top));
        s = size_of(named, room);
        const float at_left = edge(named, 0x7c), at_top = edge(named, 0x80);
        float place[4] = {at_left, at_top, (float)(((Exact)275.0f - at_left) + at_left), (float)((Exact)at_top + s[1])};
        call<void, float *>(0x6afaf0, named, place);
    }
    call<void, uint8_t *>(0x64b060, hears, person);
    if (uint32_t *const link = (uint32_t *)memory(0x1c)) {
        // (first in the listener's list: its words +0xC on)
        link[2] = address(link), link[5] = address(link), link[6] = address(hears);
        uint32_t *const theirs = (uint32_t *)(uintptr_t)hears[5];
        uint32_t *const first = (uint32_t *)(uintptr_t)theirs[0];
        link[3] = address(first), first[1] = address(link + 3), link[4] = address(theirs), theirs[0] = address(link + 3);
        // (and first in the person's)
        uint32_t *const theirs_too = *(uint32_t **)(person + 0x348);
        uint32_t *const their_first = (uint32_t *)(uintptr_t)theirs_too[0];
        link[0] = address(their_first), their_first[1] = address(link), link[1] = address(theirs_too), theirs_too[0] = address(link);
    }
    *(uint32_t *)(uintptr_t)0x10eeb74 = 2;
    return self;
}
static const uint8_t person_name_strip_original[] = {0x6a, 0xff, 0x68, 0xe8, 0x44, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PersonNameStrip::Build", 0x654840, person_name_strip_original, &person_name_strip_build, &g_person_name_strips);

// ---- GroupWatch::Build(this, scope, name, on, group) (0x654500): a window kept up as a guest group and each of its members change ------
// thiscall, ret 0x10, gives this: its constructor. Made (0x64E550) with its full name in its scope (its kind's own at 0x12F7FF8). It keeps
// in itself (+0xE4) what hears of the changes, with its own empty lists, told of the group's own (0x772B50, by 0x64B190); then for each
// member (0x773710, as many as +0x48 says) a link put first in both the listener's list of links (its +0x14) and the member's (+0x348).
static volatile long g_group_watches;
static Window *__fastcall group_watch_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *group) {
    g_group_watches++;
    const uint32_t own_scope = 0x12f7ff8;
    make_as(0x64e550, self, own_scope, scope, name, on);
    uint32_t *const hears = &self->at(0xe4);
    auto address = [](const void *p) { return (uint32_t)(uintptr_t)p; };
    hears[0] = 0xf4c64c, hears[1] = address(hears + 4), hears[2] = 0, hears[3] = 0, hears[4] = 0, hears[5] = address(hears + 1), hears[6] = 0;
    self->at(0) = 0xf4c668, self->at(4) = 0xf4c650;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    call<void, uint32_t>(0x64b190, hears, call<uint32_t>(0x772b50, group));
    for (int32_t k = 0; k < *(const int32_t *)(group + 0x48); k++) {
        uint8_t *const member = call<uint8_t *, int32_t>(0x773710, group, k);
        uint32_t *const link = (uint32_t *)memory(0x1c);
        if (!link) continue;
        link[2] = address(link), link[5] = address(link), link[6] = address(hears);
        uint32_t *const theirs = (uint32_t *)(uintptr_t)hears[5];
        uint32_t *const first = (uint32_t *)(uintptr_t)theirs[0];
        link[3] = address(first), first[1] = address(link + 3), link[4] = address(theirs), theirs[0] = address(link + 3);
        uint32_t *const members = *(uint32_t **)(member + 0x348);
        uint32_t *const member_first = (uint32_t *)(uintptr_t)members[0];
        link[0] = address(member_first), member_first[1] = address(link), link[1] = address(members), members[0] = address(link);
    }
    return self;
}
static const uint8_t group_watch_original[] = {0x6a, 0xff, 0x68, 0x52, 0x44, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GroupWatch::Build", 0x654500, group_watch_original, &group_watch_build, &g_group_watches);

// ---- GroupMembersWindow::Build(this, scope, name, on, group, page) (0x653AA0): a guest group's members, listed with their looks --------
// thiscall, ret 0x14, gives this: its constructor. Made (0x63B780) with its full name in its scope (its kind's own at 0x12F8008). It keeps
// a reference to the group (+0xD8, the kind 0xF2CD40: the group at +0xEC, held) and the page asked for (+0xF4). Its parts: the curved
// background (+0xF8) as the park panels', a text (+0xFC) and the list (+0x100, 0x660AD0) where the game keeps it (0x10EEB90 on). The
// list made as long as the group (+0x48), each row a member's name (their own call) and look (0x660E20 of their two bytes at +0x120),
// with the row of the group's own (0x772B50) marked. A group of kind 10 says so in the text above the list (a game text, " : " and
// the group's name). Then the page turned to (0x646880), and the window made as wide as the background and 30 more.
static volatile long g_group_members_windows;
static Window *__fastcall group_members_window_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *group,
                                                       const uint32_t *page) {
    g_group_members_windows++;
    const uint32_t own_scope = 0x12f8008;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    auto edge = [](Window *w, uint32_t at) { return *(const float *)&w->at(at); };
    make_as(0x63b780, self, own_scope, scope, name, on);
    self->at(0) = 0xf4bf58, self->at(4) = 0xf4bf44;
    {
        uint32_t *const reference = &self->at(0xd8);
        in_place::reference_to(reference, group);
        reference[0] = 0xf2cd40, reference[5] = (uint32_t)(uintptr_t)group, *(uint8_t *)&reference[6] = 1;
    }
    self->at(0xf4) = (uint32_t)(uintptr_t)page;
    if (void *const p = memory(0xdc)) {
        const NamedPicture picture(0xf3a784);
        Window *background;
        {
            Text in_scope;
            const EditorScope *const its = *(const EditorScope **)(uintptr_t)0x1306a88;
            const Text *const named = call<const Text *, const EditorScope *>(0x41c740, &in_scope, its);
            background = call<Window *, const EditorScope *, const Text *, uint32_t, uint32_t>(0x69a280, p, its, named,
                                                                                               (uint32_t)(uintptr_t)picture.found, 0);
        }
        background->at(0) = 0xf4b6f0, background->at(4) = 0xf4b6d8, background->at(0xd4) = game(0x10eeb78), background->at(0xd8) = 0;
        part(0xf8) = background;
    } else part(0xf8) = nullptr;
    {
        void *const p = memory(0x118);
        part(0xfc) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x210) : nullptr;
    }
    {
        void *const p = memory(0x190);
        part(0x100) = p ? call<Window *, uint32_t, uint32_t>(0x660ad0, p, 0, 0) : nullptr;
    }
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    {
        const float left = float_at(0x12f7fec), top = float_at(0x12f7ff0);
        put_on(part(0xf8), 7, self, left, top, (float)((Exact)left + float_at(0x10eeba0)), (float)((Exact)top + float_at(0x10eeba4)));
    }
    {
        const float left = float_at(0x10eeb90), top = float_at(0x10eeb94);
        put_on(part(0x100), 6, self, left, top, (float)((Exact)left + 294.0f), (float)((Exact)top + 81.0f));
    }
    const int32_t members = *(const int32_t *)(group + 0x48);
    void *const own = call<void *>(0x772b50, group);
    call<void, int32_t>(0x660d50, part(0x100), members);
    for (int32_t k = 0; k < members; k++) {
        uint8_t *const member = call<uint8_t *, int32_t>(0x773710, group, k);
        {
            Text called;
            uint8_t *const naming = member + 0x48;
            const Text *const got = (*(const Text *(__thiscall **)(void *, Text *))*(uintptr_t *)naming)(naming, &called);
            TextBlock *&row = ((TextBlock **)(uintptr_t)part(0x100)->at(0x174))[k];
            if (got->block != row) {
                let_go(row);
                row = got->block, row->holders++;
            }
        }
        const uint32_t look = ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x660e20)(member[0x120], member[0x121]);
        ((uint32_t *)(uintptr_t)part(0x100)->at(0x17c))[k] = look;
        if (member == own) part(0x100)->at(0x18c) = (uint32_t)k;
    }
    if (*(const int32_t *)(group + 0x44) == 10) {
        auto kind = []() {
            NamedText kind(0xf4c524);
            kind.must_be_there();
            return wide_or_none(kind.chars());
        };
        Text said(kind());
        append_bytes(said, (const unsigned char *)name_at(0xf2cba4));
        {
            const uint8_t *const its = call<const uint8_t *>(0x772c00, group);
            const Text &group_name = *(const Text *)(its + 0x40);
            append(said, group_name);
        }
        change_text(part(0xfc), 0x114, said);
        Window *const list = part(0x100);
        const float left = edge(list, 0x7c), above = kept((Exact)edge(list, 0x80) - 16.0f);
        put_on(part(0xfc), 6, self, left, above, (float)(((Exact)edge(list, 0x84) - edge(list, 0x7c)) + left),
               (float)((Exact)above + 14.0f));
    }
    call<void, uint32_t>(0x646880, self, *page);
    {
        const float x = edge(self, 0x7c), y = edge(self, 0x80);
        float place[4] = {x, y, (float)((Exact)x + edge(part(0xf8), 0x84) + 30.0f), (float)(((Exact)edge(self, 0x88) - edge(self, 0x80)) + y)};
        call<void, float *>(0x6afaf0, self, place);
    }
    return self;
}
static const uint8_t group_members_window_original[] = {0x6a, 0xff, 0x68, 0x70, 0x43, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GroupMembersWindow::Build", 0x653aa0, group_members_window_original, &group_members_window_build, &g_group_members_windows);

// ---- WatchedPanel::Build(this, scope, name, on, watched, reference) (0x669750): a curved panel kept up as something changes -------------
// thiscall, ret 0x24 (the reference, 0x14 bytes, given by value and let go here, 0x40F730), gives this: its constructor. Made (0x63B780)
// with its full name in its scope (its kind's own at 0x12F814C). It keeps in itself (+0xD8) what hears of the changes, with its own
// empty lists; its parts: the curved background (+0xF4, its colour the game's at 0x10EED08) 490 by 100, a corner (+0xF8) 16 wide, an
// area (+0xFC, 0x665AF0, 35 high) at 20, 19 to the background's right; and a reference (+0x100) to what the reference given is to,
// that handle held once more. The listener is told of what it watches (0x668DE0), and a link put first in both its list of links (its
// +0x14) and the one that keeps (+0x1C). The panel is made as wide as the area and 30 more.
namespace {
struct GivenReference { uint32_t word[5]; };
}   // namespace
static volatile long g_watched_panels;
static Window *__fastcall watched_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *watched,
                                              GivenReference reference) {
    g_watched_panels++;
    const uint32_t own_scope = 0x12f814c;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    auto address = [](const void *p) { return (uint32_t)(uintptr_t)p; };
    auto edge = [](Window *w, uint32_t at) { return *(const float *)&w->at(at); };
    make_as(0x63b780, self, own_scope, scope, name, on);
    uint32_t *const hears = &self->at(0xd8);
    hears[0] = 0xf4ef38, hears[1] = address(hears + 4), hears[2] = 0, hears[3] = 0, hears[4] = 0, hears[5] = address(hears + 1), hears[6] = 0;
    self->at(0) = 0xf4ef50, self->at(4) = 0xf4ef3c;
    if (void *const p = memory(0xdc)) {
        const NamedPicture picture(0xf3a784);
        Window *background;
        {
            Text in_scope;
            const EditorScope *const its = *(const EditorScope **)(uintptr_t)0x1306a88;
            const Text *const named = call<const Text *, const EditorScope *>(0x41c740, &in_scope, its);
            background = call<Window *, const EditorScope *, const Text *, uint32_t, uint32_t>(0x69a280, p, its, named,
                                                                                               (uint32_t)(uintptr_t)picture.found, 0);
        }
        background->at(0) = 0xf4b6f0, background->at(4) = 0xf4b6d8, background->at(0xd4) = game(0x10eed08), background->at(0xd8) = 0;
        part(0xf4) = background;
    } else part(0xf4) = nullptr;
    if (void *const p = memory(0xd4)) {
        Window *corner;
        {
            Text in_scope;
            const EditorScope *const its = *(const EditorScope **)(uintptr_t)0x12f8144;
            const Text *const named = call<const Text *, const EditorScope *>(0x41c740, &in_scope, its);
            corner = call<Window *, const EditorScope *, const Text *>(0x6af7e0, p, its, named);
        }
        corner->at(0) = 0xf35a00, corner->at(4) = 0xf359ec;
        part(0xf8) = corner;
    } else part(0xf8) = nullptr;
    {
        void *const p = memory(0x1a4);
        part(0xfc) = p ? call<Window *, uint32_t, uint32_t, float>(0x665af0, p, 0, 0, 35.0f) : nullptr;
    }
    {
        uint32_t *const kept_reference = &self->at(0x100);
        uint32_t *const handle = (uint32_t *)(uintptr_t)reference.word[1];
        kept_reference[0] = 0xf26ae0, kept_reference[4] = address(kept_reference);
        handle[2]++;
        kept_reference[1] = address(handle);
        uint32_t *const head = (uint32_t *)(uintptr_t)handle[8];
        kept_reference[2] = head[0], ((uint32_t *)(uintptr_t)head[0])[1] = address(kept_reference + 2);
        kept_reference[3] = address(head), head[0] = address(kept_reference + 2);
    }
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    put_on(part(0xf4), 7, self, 0.0f, 0.0f, 490.0f, 100.0f);
    put_on(part(0xf8), 6, self, 0.0f, 0.0f, 16.0f, 100.0f);
    put_on(part(0xfc), 6, self, 20.0f, 19.0f, 490.0f, 100.0f);
    call<void, uint8_t *>(0x668de0, hears, watched);
    if (uint32_t *const link = (uint32_t *)memory(0x1c)) {
        link[2] = address(link), link[5] = address(link), link[6] = address(hears);
        uint32_t *const theirs = (uint32_t *)(uintptr_t)hears[5];
        uint32_t *const first = (uint32_t *)(uintptr_t)theirs[0];
        link[3] = address(first), first[1] = address(link + 3), link[4] = address(theirs), theirs[0] = address(link + 3);
        uint32_t *const keeps = *(uint32_t **)(watched + 0x1c);
        uint32_t *const keeps_first = (uint32_t *)(uintptr_t)keeps[0];
        link[0] = address(keeps_first), keeps_first[1] = address(link), link[1] = address(keeps), keeps[0] = address(link);
    }
    {
        const float x = edge(self, 0x7c), y = edge(self, 0x80);
        const Exact high = (Exact)edge(self, 0x88) - edge(self, 0x80);
        float place[4] = {x, y, (float)((Exact)x + edge(part(0xfc), 0x84) + 30.0f), (float)((Exact)y + high)};
        call<void, float *>(0x6afaf0, self, place);
    }
    call<void>(0x40f730, &reference);
    return self;
}
static const uint8_t watched_panel_original[] = {0x6a, 0xff, 0x68, 0x24, 0x75, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("WatchedPanel::Build", 0x669750, watched_panel_original, &watched_panel_build, &g_watched_panels);

// ---- StallWindow::Build(this, scope, name, on, stall) (0x6689C0): a stall's window, holding its items or what it sells -----------------
// thiscall, ret 0x10, gives this: its constructor. Made (0x63B780) with its full name in its scope (its kind's own at 0x12F8138). Its one
// part (+0xD8): when the stall's first kind of goods (+0x1C8) has any to sell (+0x80), what it sells (0xA2F460); otherwise its items
// (StallItemsWindow, 0xA38FD0). The window made 25 wider than the part and as high, the part put 5 in; 0x10EEAB0 then 4.
static volatile long g_stall_windows;
static Window *__fastcall stall_window_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on, uint8_t *stall) {
    g_stall_windows++;
    const uint32_t own_scope = 0x12f8138;
    auto edge = [](Window *w, uint32_t at) { return *(const float *)&w->at(at); };
    make_as(0x63b780, self, own_scope, scope, name, on);
    self->at(0) = 0xf4ecf8, self->at(4) = 0xf4ece0;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    const uint32_t *const goods = *(const uint32_t **)(stall + 0x1c8);
    bool sells = false;
    if ((int32_t)goods[1] > 0) {
        const uint8_t *const first = *(const uint8_t **)(uintptr_t)goods[2];
        sells = *(const int32_t *)(first + 0x80) > 0;
    }
    Window *inner;
    if (sells) {
        void *const p = memory(0x110);
        inner = p ? call<Window *, uint32_t, uint32_t, uint8_t *>(0xa2f460, p, 0, 0, stall) : nullptr;
    } else {
        void *const p = memory(0x17c);
        inner = p ? call<Window *, uint32_t, uint32_t, uint8_t *>(0xa38fd0, p, 0, 0, stall) : nullptr;
    }
    *(Window **)&self->at(0xd8) = inner;
    float room[2];
    size_of(inner, room);
    {
        const float x = edge(self, 0x7c), y = edge(self, 0x80);
        float place[4] = {x, y, (float)((Exact)room[0] + 25.0f + x), (float)((Exact)y + room[1])};
        call<void, float *>(0x6afaf0, self, place);
    }
    put_on(inner, 6, self, 5.0f, 0.0f, (float)((Exact)room[0] + 5.0f), room[1]);
    *(uint32_t *)(uintptr_t)0x10eeab0 = 4;
    return self;
}
static const uint8_t stall_window_original[] = {0x6a, 0xff, 0x68, 0x0a, 0x73, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StallWindow::Build", 0x6689c0, stall_window_original, &stall_window_build, &g_stall_windows);

// ---- KindButton::Build(this, scope, name, of, kind) (0x667710): a button for a thing, its picture as its kind says -----------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a button (0x6A2620, with no more and 0x8001) with its full name in its scope
// (its kind's own at 0x12F8130); what it is of (+0x164) and its kind (+0x168). Told the thing's own (+0x1A0, 0x6A22A0); kinds 1 and 2
// show the two pictures the game keeps (0x130AB38, 0x130AB1C); then its value 0.385, shown, and the picture the game keeps at 0x13038DC.
static volatile long g_kind_buttons;
static Window *__fastcall kind_button_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *of, uint32_t kind) {
    g_kind_buttons++;
    const uint32_t own_scope = 0x12f8130;
    make_as(0x6a2620, self, own_scope, scope, name, 0u, 0x8001u);
    self->at(0) = 0xf4ea20, self->at(4) = 0xf4ea0c, self->at(0xd4) = 0xf4e9f8, self->at(0xdc) = 0xf4e9f4;
    self->at(0x164) = (uint32_t)(uintptr_t)of, self->at(0x168) = kind;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    call<void, uint8_t *>(0x6a22a0, self, (uint8_t *)(uintptr_t)self->at(0x164) + 0x1a0);
    if (self->at(0x168) == 1) call<void, uint32_t, uint32_t>(0x67b4b0, self, 0x130ab38, 0);
    else if (self->at(0x168) == 2) call<void, uint32_t, uint32_t>(0x67b4b0, self, 0x130ab1c, 0);
    call<void, uint32_t>(0x67a8a0, self, 0x3ec50d7a);
    call<void, uint32_t>(0x67a7a0, self, 1);
    call<void, uint32_t, uint32_t>(0x67b800, self, game(0x13038dc), 0);
    return self;
}
static const uint8_t kind_button_original[] = {0x6a, 0xff, 0x68, 0x64, 0x70, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("KindButton::Build", 0x667710, kind_button_original, &kind_button_build, &g_kind_buttons);

// ---- ColourChoices::Build(this, scope, name, of, which, chosen) (0x667C30): sixteen colour buttons for one of a thing's colours ---------
// thiscall, ret 0x14, gives this: its constructor. Made as a named window (0x6AF7E0) in its scope (its kind's own at 0x12F8128); what it
// is of (+0xD4), which of its colours (+0xD8) and the one chosen (+0xDC). Its picture the colours' surround (named at 0xF49618); the
// sixteen colours of that one (the thing's +0x164, its call 0x28) each a button (+0xE0 on, its text the game's 0x5B3280B on, kind
// 0x100) with a blue highlight (0xF495E8), its colour, shown and in the window; the chosen one's highlight white (0xF495CC).
static volatile long g_colour_choices;
static Window *__fastcall colour_choices_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *of, uint32_t which,
                                                uint32_t chosen) {
    g_colour_choices++;
    const uint32_t own_scope = 0x12f8128;
    make_as(0x6af7e0, self, own_scope, scope, name);
    self->at(0) = 0xf4e900, self->at(4) = 0xf4e8e8;
    self->at(0xd4) = (uint32_t)(uintptr_t)of, self->at(0xd8) = which, self->at(0xdc) = chosen;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    {
        const NamedPicture picture(0xf49618);
        call<void, const uint32_t *, uint32_t>(0x6b0230, self, picture.found, 0);
    }
    uint8_t *const owner = *(uint8_t **)((uint8_t *)(uintptr_t)self->at(0xd4) + 0x164);
    const uint32_t *const values =
        (*(const uint32_t *(__thiscall **)(void *, uint32_t))(*(uintptr_t *)owner + 0x28))(owner, self->at(0xd8));
    for (uint32_t k = 0; k < 16; k++) {
        Window *&button = *(Window **)&self->at(0xe0 + 4 * k);
        {
            void *const p = memory(0x13c);
            button = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x67be80, p, 0, 0, 0x5b3280b + k, 0x100) : nullptr;
        }
        {
            const NamedPicture picture(0xf495e8);
            call<void, uint32_t, uint32_t>(0x67b800, button, picture.found[2], 1);
        }
        call<void, uint32_t, uint32_t>(0x67b3c0, button, values[k], 0);
        call<void, uint32_t>(0x67a7a0, button, 1);
        call<void, uint32_t, Window *>(0x6b1330, button, 6, self);
    }
    {
        const NamedPicture picture(0xf495cc);
        call<void, uint32_t, uint32_t>(0x67b800, *(Window **)&self->at(0xe0 + 4 * chosen), picture.found[2], 0);
    }
    return self;
}
static const uint8_t colour_choices_original[] = {0x6a, 0xff, 0x68, 0xf7, 0x70, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ColourChoices::Build", 0x667c30, colour_choices_original, &colour_choices_build, &g_colour_choices);

// ---- StallGoodsWindow::Build(this, scope, name, stall) (0xA2F460): what a stall sells, one row each, under its sync box and two buttons --
// thiscall, ret 0xC, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x13427B0); its
// rows none yet (+0xD8, an empty block; +0xDC). It keeps a reference to the stall (+0xE0, the kind 0xF893B4: the stall's own interface
// already looked up at +0xF4, +0xF8), and the stall's sync choice (+0x100: its byte +0x238). When it has the stall: the sync tick box
// (+0xFC, as the stall items window's), the select-all and select-none buttons (+0x108, +0x10C: each with a picture the game keeps, the
// first colour swatch, value 0.8, shown and with its tooltip), the scroll area (+0x104), a background in it (+0xD4, coloured as the game
// keeps at 0x10F2050) and as many rows as the stall sells (+0x248: each 0xA2EDE0, coloured by turns as the game keeps them).
namespace {
// what a reference kept in place (its kind's +0x14 the interface found, +0x18 said when) is to, as the class at `kind` says: looked up
// once (as 0x772B50 does for others)
uint8_t *interface_kept(uint8_t *reference, uint32_t kind) {
    if (!reference[0x18]) {
        uint8_t *const object = *(uint8_t **)(*(uint8_t **)(reference + 4) + 0xc);
        uint8_t *found = nullptr;
        if (object) {
            uint8_t *const info = ((uint8_t * (__thiscall *)(void *))(*(void ***)object)[1])(object);
            if (info) {
                const int32_t number = *(const int32_t *)(uintptr_t)kind;
                if (number < *(const int32_t *)(info + 0x18)) {
                    const uint8_t *const entry = (*(uint8_t ***)(info + 0x14))[number];
                    if (entry) found = object + *(const int32_t *)(entry + 0x10);
                }
            }
        }
        *(uint8_t **)(reference + 0x14) = found, reference[0x18] = 1;
    }
    return *(uint8_t **)(reference + 0x14);
}
uint8_t *stall_of(Window *self) { return interface_kept((uint8_t *)&self->at(0xe0), 0x12f5494); }
template <class... A> Window *named_part(Window *self, uint32_t own_scope, uint32_t size, uint32_t name, uint32_t maker, A... a) {
    void *const p = memory(size);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(name)));
    Text full;
    const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
    return call<Window *, uint32_t, const Text *, A...>(maker, p, 0, named, a...);
}
}   // namespace
static volatile long g_stall_goods_windows;
static Window *__fastcall stall_goods_window_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *stall) {
    g_stall_goods_windows++;
    const uint32_t own_scope = 0x13427b0;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x6af7e0, self, own_scope, scope, name);
    self->at(0) = 0xf89528, self->at(4) = 0xf89514, self->at(0xd4) = 0, self->at(0xdc) = 0;
    self->at(0xd8) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(0);
    {
        uint32_t *const reference = &self->at(0xe0);
        in_place::reference_to(reference, stall);
        reference[0] = 0xf893b4;
    }
    self->at(0xf4) = (uint32_t)(uintptr_t)stall, ((uint8_t *)self)[0xf8] = 1;
    self->at(0x100) = stall[0x238];
    self->at(0x108) = 0, self->at(0x10c) = 0;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    if (!stall_of(self)) return self;
    part(0xfc) = named_part(self, own_scope, 0x144, 0xf3cff8, 0x6abd90);
    {
        const NamedText named(0xf8965c);
        const Text label(wide_or_none(named.chars()));
        call<void, const Text *>(0x67b4f0, part(0xfc), &label);
    }
    call<void, uint32_t *, uint32_t>(0x6abd60, part(0xfc), &self->at(0x100), 1);
    call<void, uint32_t, Window *>(0x6b1330, part(0xfc), 6, self);
    static const struct { uint16_t at; uint32_t text, picture, tip; } buttons[] = {{0x108, 0x349d4ea, 0x12fb090, 0xf4d830},
                                                                                  {0x10c, 0x349d4eb, 0x12fab34, 0xf4d7ec}};
    for (const auto &it : buttons) {
        Window *&button = part(it.at);
        button = named_part(self, own_scope, 0x13c, 0xf8964c, 0x67be80, it.text, 0x100u);
        call<void, uint32_t, uint32_t>(0x67b800, button, game(it.picture), 0);
        {
            const NamedPicture swatch(0xf5c044);
            call<void, uint32_t, uint32_t>(0x67b3c0, button, swatch.found[2], 0);
        }
        call<void, uint32_t>(0x67a7a0, button, 1);
        call<void, uint32_t>(0x67a8a0, button, 0x3f4ccccd);
        {
            const NamedText tip(it.tip);
            call<void, const uint32_t *>(0xbd14e0, (uint8_t *)button + 0x9c, tip.found);
        }
        call<void, uint32_t, Window *>(0x6b1330, button, 6, self);
    }
    part(0x104) = named_part(self, own_scope, 0x16c, 0xf50060, 0x6a43e0, 0u);
    call<void, uint32_t, Window *>(0x6b1330, part(0x104), 6, self);
    {
        const uint32_t rows = *(const uint32_t *)(stall_of(self) + 0x248);
        if (self->at(0xd8)) ((void(__cdecl *)(uint32_t))0xbce010)(self->at(0xd8)), self->at(0xd8) = 0;
        if (rows) self->at(0xd8) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(rows * 4);
        self->at(0xdc) = rows;
    }
    {
        void *const p = memory(0xd4);
        part(0xd4) = p ? call<Window *, uint32_t, uint32_t>(0x6af7e0, p, 0, 0) : nullptr;
    }
    call<void, uint32_t, uint32_t>(0x6b0230, part(0xd4), 0x13049e4, 0);
    call<void, uint32_t>(0x6ad0b0, part(0xd4), game(0x10f2050));
    call<void, uint32_t, Window *>(0x6b1330, part(0xd4), 6, part(0x104));
    for (int32_t k = 0; k < (int32_t)self->at(0xdc); k++) {
        void *const p = memory(0x108);
        Window *const row = p ? call<Window *, uint32_t, uint32_t, uint8_t *, int32_t>(0xa2ede0, p, 0, 0, stall, k) : nullptr;
        ((Window **)(uintptr_t)self->at(0xd8))[k] = row;
        call<void, uint32_t, uint32_t>(0x6b0230, row, 0x13049e4, 0);
        call<void, uint32_t>(0x6ad0b0, row, game((k & 1) ? 0x10f2040 : 0x10f2048));
        call<void, uint32_t, Window *>(0x6b1330, row, 6, part(0x104));
    }
    return self;
}
static const uint8_t stall_goods_window_original[] = {0x6a, 0xff, 0x68, 0x55, 0xcd, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StallGoodsWindow::Build", 0xa2f460, stall_goods_window_original, &stall_goods_window_build, &g_stall_goods_windows);

// ---- StallGoodsRow::Build(this, scope, name, stall, which) (0xA2EDE0): one of a stall's goods, its icon and name and three choices ------
// thiscall, ret 0x10, gives this: its constructor. Named (0x6AF7E0) with its full name in its scope (its kind's own at 0x13427AC); what
// hears of it (+0xD4, 0x6AF6C0). Its parts: the icon (+0xF8) and the name (+0xFC, 0x6846F0, as the game's look at 0xF516DC says) and
// its text (+0x100, empty), told of each other (+0x104, 0x6AF710). For a stall: its goods' third item (0x593500, 2) gives the icon its
// picture and the name its own (0xA30980), is told (0xA301E0), and the row's three choices (+0xF4, 0xA2EB70) are of the goods' three.
static volatile long g_stall_goods_rows;
static Window *__fastcall stall_goods_row_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *stall, uint32_t which) {
    g_stall_goods_rows++;
    const uint32_t own_scope = 0x13427ac;
    auto part = [self](uint32_t offset) -> Window *& { return *(Window **)&self->at(offset); };
    make_as(0x6af7e0, self, own_scope, scope, name);
    call<void, Window *>(0x6af6c0, &self->at(0xd4), self);
    self->at(0) = 0xf89420, self->at(4) = 0xf89408, self->at(0xd4) = 0xf893dc, self->at(0xf4) = 0;
    part(0xf8) = named_part(self, own_scope, 0xd4, 0xf89644, 0x6af7e0);
    part(0xfc) = named_part(self, own_scope, 0x220, 0xf2a894, 0x6846f0, game(0xf516dc), 0u);
    self->at(0x100) = (uint32_t)(uintptr_t)no_wide_text();
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    if (!stall) return self;
    auto item = [stall, which](uint32_t k) { return call<uint8_t *, uint32_t, uint32_t>(0x593500, stall, which, k); };
    uint8_t *const third = item(2);
    call<void, uint32_t, uint32_t>(0x6b01e0, part(0xf8), *(const uint32_t *)(*(const uint8_t **)(third + 0x9c) + 0x14), 0);
    part(0xf8)->at(0x94) |= 0x18;
    call<void, uint32_t, Window *>(0x6b1330, part(0xf8), 6, self);
    {
        Text called;
        const Text *const its = call<const Text *, Text *>(0xa30980, third, &called);
        change_text(self, 0x100, *its);
    }
    part(0xfc)->at(0x124) = (uint32_t)(uintptr_t)&self->at(0x100);
    call<void, uint32_t, Window *>(0x6b1330, part(0xfc), 6, self);
    {
        void *const p = memory(0x20);
        self->at(0x104) = p ? (uint32_t)(uintptr_t)call<void *, Window *, uint32_t *>(0x6af710, p, part(0xfc), &self->at(0xd4)) : 0;
    }
    call<void>(0xa301e0, third);
    self->at(0xf4) = (uint32_t)(uintptr_t)((void *(__cdecl *)(uint32_t))0xbcdfd0)(0xc);
    for (uint32_t k = 0; k < 3; k++) {
        void *const p = memory(0x34);
        void *choice = nullptr;
        if (p) choice = call<void *, Window *, uint32_t, uint8_t *>(0xa2eb70, p, self, k, k == 2 ? third : item(k));
        ((void **)(uintptr_t)self->at(0xf4))[k] = choice;
    }
    return self;
}
static const uint8_t stall_goods_row_original[] = {0x6a, 0xff, 0x68, 0x74, 0xcb, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StallGoodsRow::Build", 0xa2ede0, stall_goods_row_original, &stall_goods_row_build, &g_stall_goods_rows);

// ---- StallGoodsChoice::Build(this, row, which, item) (0xA2EB70): one of a goods row's three choices: a slider and two colour buttons -----
// thiscall, ret 0xC, gives this: its constructor (not a window: 0x34 bytes). Keeps the row (+0x14), which choice (+4) and a reference to
// the item (+0x18, the kind 0xF3CFD8: its interface already found, +0x2C, +0x30). Its parts, all put in the row: a slider (+8, 0x6A8D00,
// 0 to 2000 by 5, its value the item's +0x58), and two buttons (+0xC, +0x10: 0x65B7F0 of this, first and second), each with the
// look the game gives this choice (0x660E20) and the same tooltip.
static volatile long g_stall_goods_choices;
static uint8_t *__fastcall stall_goods_choice_build(uint8_t *self, void *, Window *row, uint32_t which, uint8_t *item) {
    g_stall_goods_choices++;
    auto word = [self](uint32_t at) -> uint32_t & { return *(uint32_t *)(self + at); };
    auto part = [self](uint32_t at) -> Window *& { return *(Window **)(self + at); };
    word(0x14) = (uint32_t)(uintptr_t)row, word(0) = 0xf893a4, word(4) = which;
    uint8_t *const reference = self + 0x18;
    in_place::reference_to((uint32_t *)reference, item);
    word(0x18) = 0xf3cfd8, word(0x2c) = (uint32_t)(uintptr_t)item, self[0x30] = 1;
    {
        void *const p = memory(0x10c);
        part(8) = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6a8d00, p, 0, 0, 0x5010) : nullptr;
    }
    call<void, uint32_t, uint32_t, uint32_t>(0x6a8350, part(8), 0, 0x7d0, 5);
    call<void, uint8_t *>(0x6a8380, part(8), interface_kept(reference, 0x134288c) + 0x58);
    call<void, uint32_t, uint32_t>(0x6a7910, part(8), 0x1f006, 0x1004);
    call<void, uint32_t, Window *>(0x6b1330, part(8), 6, row);
    call<void>(0xa2de90, self);
    for (uint32_t k = 0; k < 2; k++) {
        Window *&button = part(0xc + 4 * k);
        {
            void *const p = memory(0x17c);
            button = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint8_t *, uint32_t>(0x65b7f0, p, 0, 0, 0, self, k) : nullptr;
        }
        call<void, uint32_t, uint32_t>(0x67b3c0, button, 0, 0);
        const uint32_t look = ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x660e20)(which, k);
        call<void, uint32_t, uint32_t>(0x67b800, button, look, 1);
        call<void, uint32_t, Window *>(0x6b1330, button, 6, row);
    }
    for (uint32_t k = 0; k < 2; k++) {
        const NamedText tip(0xf8961c);
        call<void, const uint32_t *>(0xbd14e0, (uint8_t *)part(0xc + 4 * k) + 0x9c, tip.found);
    }
    return self;
}
static const uint8_t stall_goods_choice_original[] = {0x6a, 0xff, 0x68, 0x3c, 0xca, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StallGoodsChoice::Build", 0xa2eb70, stall_goods_choice_original, &stall_goods_choice_build, &g_stall_goods_choices);

// ---- ColourButton::Build(this, scope, name, of, colours, which) (0x65B7F0): a button showing one of a choice's colours -------------------
// thiscall, ret 0x14, gives this: its constructor. Made as a button (0x6A2620, with no more and 0x18001) with its full name in its scope
// (its kind's own at 0x12F80AC); what it is of (+0x168), where its colours come from (+0x16C), which of them (+0x178), and their pictures
// (+0x170, none yet). What it shows (+0x164, 0x65CB80 of what it is of and its own call 0x108: the kind 0xF4D698, this its owner) told
// to it (0x6A22A0); its size, picture, value and the game's picture at 0x13038DC; then as many pictures as there are colours (the
// colours' own call 0, made room for by 0x65B4F0), each kept by the name the colours give (their call 0xC).
static volatile long g_colour_buttons;
static Window *__fastcall colour_button_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t of, uint8_t *colours,
                                              uint32_t which) {
    g_colour_buttons++;
    const uint32_t own_scope = 0x12f80ac;
    make_as(0x6a2620, self, own_scope, scope, name, 0u, 0x18001u);
    self->at(0) = 0xf4d580, self->at(4) = 0xf4d568, self->at(0xd4) = 0xf4d554, self->at(0xdc) = 0xf4d550;
    self->at(0x168) = of, self->at(0x16c) = (uint32_t)(uintptr_t)colours, self->at(0x170) = 0, self->at(0x174) = 0, self->at(0x178) = which;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    uint8_t *shows = (uint8_t *)memory(0x34);
    if (shows) {
        const uint32_t own = (*(uint32_t(__thiscall **)(Window *))(*(uintptr_t *)self + 0x108))(self);
        call<void, uint32_t, uint32_t>(0x65cb80, shows, self->at(0x168), own);
        *(uint32_t *)shows = 0xf4d698, *(Window **)(shows + 0x2c) = self, shows[0x30] = 0;
    }
    self->at(0x164) = (uint32_t)(uintptr_t)shows;
    call<void, uint8_t *>(0x6a22a0, self, shows);
    call<void, uint32_t>(0x67a8c0, self, 0x3fbb13b1);
    call<void, uint32_t, uint32_t>(0x67b4b0, self, 0x12fbbec, 0);
    call<void, uint32_t>(0x67a8a0, self, 0x3f2f286c);
    call<void, uint32_t>(0x67a7a0, self, 1);
    call<void, uint32_t, uint32_t>(0x67b800, self, game(0x13038dc), 1);
    uint8_t *const from = (uint8_t *)(uintptr_t)self->at(0x16c);
    const int32_t count = (*(int32_t(__thiscall **)(void *, uint32_t))*(uintptr_t *)from)(from, self->at(0x178));
    call<void, int32_t>(0x65b4f0, &self->at(0x170), count);
    for (int32_t k = 0; k < count; k++) {
        KeptPicture picture;
        {
            Text called;
            const Text *const named =
                (*(const Text *(__thiscall **)(void *, Text *, int32_t, uint32_t))(*(uintptr_t *)from + 0xc))(from, &called, k, self->at(0x178));
            const Narrow narrow(*named);
            picture.by_name(narrow);
        }
        ((uint32_t *)(uintptr_t)self->at(0x170))[k] = picture.picture();
    }
    return self;
}
static const uint8_t colour_button_original[] = {0x6a, 0xff, 0x68, 0x05, 0x59, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ColourButton::Build", 0x65b7f0, colour_button_original, &colour_button_build, &g_colour_buttons);

// ---- TabStrip::Build(this, scope, name, on) (0x65FBA0): a title with ten tab buttons ----------------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a title (0x6AB4E0, with a blank text of the kind 0xF26530 and the usual look)
// with its full name in its scope (its kind's own at 0x12F80E0); what it is on (+0x130), its colour the game's at 0x10EECAC. Ten tab
// buttons (+0x134 on), each named after its number, its text the game's 0x34BE1E83 on, with its picture and tooltip the game keeps
// (0x10EEC48 on, 0x10EEC70 on), value 0.6, shown, in the window and 25 square.
static volatile long g_tab_strips;
static Window *__fastcall tab_strip_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t on) {
    g_tab_strips++;
    const uint32_t own_scope = 0x12f80e0;
    with_full_name(own_scope, scope, name, [=](const EditorScope *in, const Text *full) {
        uint32_t blank[16];
        call<void>(0xbd1550, blank);
        blank[0] = 0xf26530;
        call<void, const EditorScope *, const Text *, const uint32_t *, uint32_t>(0x6ab4e0, self, in, full, blank, 0x210);
        call<void>(0xbd1880, blank);
    });
    self->at(0) = 0xf4de90, self->at(4) = 0xf4de78, self->at(0x130) = on;
    if (!scope) (*(EditorScope **)(uintptr_t)own_scope)->registered = 1;
    self->at(0xe0) = game(0x10eecac);
    for (uint32_t k = 0; k < 10; k++) {
        Text number;
        written_number(number, (int32_t)k);
        Window *tab = nullptr;
        if (void *const p = memory(0x13c)) {
            Text called;
            const Text *const named =
                ((const Text *(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&called, name_at(0xf4e0ec), &number);
            Text full;
            const Text *const whole = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, named, self, game(own_scope));
            tab = call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, whole, 0x34be1e83 + k, 0x80);
        }
        *(Window **)&self->at(0x134 + 4 * k) = tab;
        call<void, uint32_t, uint32_t>(0x67b4b0, tab, game(0x10eec48 + 4 * k), 0);
        call<void, uint32_t>(0x67a8a0, tab, 0x3f19999a);
        call<void, uint32_t>(0x67a7a0, tab, 1);
        call<void, uint32_t>(0xbd14e0, (uint8_t *)tab + 0x9c, game(0x10eec70 + 4 * k));
        call<void, uint32_t, Window *>(0x6b1330, tab, 6, self);
        const float left = *(const float *)&tab->at(0x7c), top = *(const float *)&tab->at(0x80);
        float place[4] = {left, top, (float)((Exact)left + 25.0f), (float)((Exact)top + 25.0f)};
        call<void, float *>(0x6afaf0, tab, place);
    }
    return self;
}
static const uint8_t tab_strip_original[] = {0x6a, 0xff, 0x68, 0xc1, 0x61, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TabStrip::Build", 0x65fba0, tab_strip_original, &tab_strip_build, &g_tab_strips);
