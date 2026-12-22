// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): an animal's state in words, a
// window of a ride's figures, the steps of making a family's faces, what someone is doing, and the ground made up to date about a place.
#include "exact_math.h"
#include "game_text.h"
#include "growing_text.h"
#include "in_place_call.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_d;
using Block = TextBlock *;
Block named(uint32_t at) { return wide_or_none(*(const uint16_t *const *)(uintptr_t)at); }   // (one of the texts the game keeps ready)
// what a function gives its text to made what a text says (shared, unless it already is)
void made_same(Block &text, const Block &with) {
    if (with == text) return;
    let_go(text);
    text = with;
    ++text->holders;
}
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }
Block *joined(const char *first, Block *to, const Block &second) { return ((Block * (__fastcall *)(Block *, const char *, const Block *))0x403ce0)(to, first, &second); }
Block *joined(const uint16_t *first, Block *to, const Block &second) { return ((Block * (__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(to, first, &second); }

// ---- an animal's state in words ------------------------------------------------------------------------------------------------
void __fastcall state_told(uint8_t *self) {
    g_repeats_d++;
    void *const list = field<void *>(self, 0xec);
    tell(0x665e90, list);
    uint8_t *const animal = kept_part<0x13ce968>(self + 0xf4);
    if (!animal) return;
    const auto line = [list](Text &text) { tell(0x666870, list, &text.block, 0u, no_wide_text()); };
    const auto in_words = [](Block *to, float number) { return tell<Block *>(0xcd2470, to, number); };
    {
        Text title(wide_text("Debug stats:"));
        line(title);
    }
    const auto quoted = [&](const char *what, uint32_t at) {
        Text whole;
        {
            Text start;
            joined(*joined(what, &start.block, field<Block>(animal, at)), &whole.block, "\"");
        }
        line(whole);
    };
    quoted("RawName: \"", 0x104), quoted("FMName: \"", 0x10c);
    const auto narrowed = [](const Block *from) {   // in bytes
        Block made;
        tell(0xbd01c0, &made, from);
        return made;
    };
    for (uint32_t i = 0; i < 6; i++) {
        GrowingWide whole(no_wide_text());
        {
            Text its_name;
            const Text name(narrowed(tell<const Block *>(0xbbeca0, animal + 0xd8, &its_name.block, i))), between(wide_text(": "));
            const GameTextRef shown(name);
            Text start;
            made_same(whole.block, *joined(shown.chars, &start.block, between.block));
        }
        {
            Text value;
            const Block *const given = tell<const Block *>(0xbbee40, animal + 0xd8, &value.block, i);
            whole.add(*(const Text *)given);
        }
        line(whole);
    }
    void *const nature = tell<void *>(0xb36e30, animal);
    for (uint32_t i = 0; i < 9; i++) {
        GrowingWide whole(no_wide_text());
        Text its_name;
        tell(0xbbefa0, nature, &its_name.block, i);
        Text name(narrowed(&its_name.block));
        const GameTextRef shown(name);
        let_go(name.handed_over());
        let_go(whole.handed_over());
        whole.block = wide_or_none(shown.chars);
        whole.add(Text(wide_text(": ")));
        {
            Text value;
            const Block *const given = tell<const Block *>(0xbbf1d0, nature, &value.block, i);
            whole.add(*(const Text *)given);
        }
        line(whole);
    }
    {
        Text whole(no_wide_text());
        const auto figure = [&](const char *what, float value) {
            {
                Text number;
                const Block *const said = in_words(&number.block, value);
                const Text between(wide_text(": "));
                const GameTextRef shown(what);
                Text start, all;
                made_same(whole.block, *joined(*joined(shown.chars, &start.block, between.block), &all.block, *said));
            }
            line(whole);
        };
        figure("WildEnclosureAssessment", kept(tell<Exact>(0xb3d250, animal, 0u)));
        float space[4];
        tell(0xb3af20, animal, (float *)space);
        figure("WildEnclosureSpace", space[2]);
    }
    static const struct { const char *what; uint32_t at; } NEEDS[] = {{"Health: ", 0x130},      {"Food: ", 0x134},       {"Drink: ", 0x138},         {"Social: ", 0x13c}, {"Enclosure: ", 0x140},
                                                                       {"Cleanliness: ", 0x144}, {"Tiredness: ", 0x148}, {"IsSleeping: ", 0x14c}, {"ColonFullness: ", 0x150}, {"Greed: ", 0x154}};
    for (const auto &need : NEEDS) {
        Text whole;
        {
            Text number;
            const Block *const said = need.at == 0x14c ? ((const Block *(__fastcall *)(Block *, uint32_t))0xcd23d0)(&number.block, animal[need.at]) : tell<Block *>(0xcd2470, &number.block, field(animal, need.at));   // (as it is kept, whatever it is)
            joined(need.what, &whole.block, *said);
        }
        line(whole);
    }
}

// ---- a ride's figures ----------------------------------------------------------------------------------------------------------
void shown_on(void *label, const Block &text) { tell(0x615d70, label, &text); }
void in_c_words(char *to, uint32_t how, uint32_t value) { ((int(__cdecl *)(char *, uint32_t, uint32_t))0xddcdb5)(to, how, value); }
void __fastcall figures_shown(uint8_t *self) {
    g_repeats_d++;
    const auto part = [self](uint32_t at) { return field<void *>(self, at); };
    const auto on = [&](uint32_t at) { tell(0x6afc20, part(at)); };
    const auto off = [&](uint32_t at) { tell(0x6b0990, part(at)); };
    char letters[256];
    if (uint8_t *const ride = field<uint8_t *>(self, 0xf0)) {
        bool known = field(ride, 0x66c) != 0;
        if (known) {
            const uint32_t NUMBER = 0;   // (just a number; the others have a function that makes their words)
            static const uint32_t SAID_BY[] = {0x49dd30, 0x49dd30, 0x49d580, 0x430be0, 0x49de30, 0x49de30, 0x49de30, 0x49d580, NUMBER, 0x430be0, NUMBER};
            for (uint32_t i = 0; i < 11; i++) {
                const uint32_t value = field(ride, 0x5d0 + i * 4), at = 0x120 + i * 4;
                if (SAID_BY[i] == NUMBER) {
                    in_c_words(letters, 0xf28e5c, value);
                    tell(0x616260, part(at), (const char *)letters);
                } else {
                    Text words;
                    shown_on(part(at), *tell<const Block *>(SAID_BY[i], &words.block, value));
                }
                on(at);
            }
        } else {
            for (uint32_t at = 0x120; at <= 0x148; at += 4) off(at);
            known = tell<uint8_t>(0x5a1b70, part(0xf0));
        }
        if (!known) return on(0x10c), off(0x110), off(0x114), off(0x118);
        off(0x10c);
    }
    const float *const figures = field<const float *>(self, 0xec) + 0x230 / 4;
    if (((const uint8_t *)figures)[0x1c]) {
        Text said(no_wide_text());
        for (uint32_t i = 0; i < 3; i++) {
            ((int(__cdecl *)(char *, uint32_t, double))0xddcdb5)(letters, 0xf30590, figures[i]);
            ((void(__fastcall *)(char *))0x49d480)(letters);
            {
                const Text number(wide_text((const char *)letters));
                Text start, middle, all;
                const Block *const begun = joined(number.block, &start.block, " (");
                const uint16_t *const rated = field<const uint16_t *>(((void *(__stdcall *)(float))0x4ff4a0)(figures[i]), 8);
                made_same(said.block, *joined(*tell<const Block *>(0x4420e0, (void *)begun, &middle.block, rated), &all.block, ")"));
            }
            shown_on(part(0x110 + i * 4), said.block);
        }
        if (void *const dial = part(0x11c)) field<int32_t>(dial, 0x158) = whole(figures[4]);
    } else
        for (uint32_t i = 0; i < 3; i++) {
            uint32_t room[16];
            const uint16_t *const chars = field<const uint16_t *>(tell<void *>(0x4040f0, (uint32_t *)room, "AttractionResultsDialogLabel_NotAssessed", 0x12f4c04u, 1u), 8);
            {
                const Text words(wide_or_none(chars));
                shown_on(part(0x110 + i * 4), words.block);
            }
            tell(0xbd1880, (uint32_t *)room);
        }
    on(0x110), on(0x114), on(0x118);
}

// ---- a family's faces ----------------------------------------------------------------------------------------------------------
struct FaceText {   // one of the game's texts, looked at first
    GameTextRef ref;
    explicit FaceText(const char *name) : ref(name) {
        const void *looked_at = &ref;
        tell(0x49b9f0, (const void **)&looked_at);
    }
    Block words() const { return wide_or_none(field<const uint16_t *>((void *)&ref, 8)); }
};
void __thiscall face_step(uint8_t *self, uint32_t step) {
    g_repeats_d++;
    uint32_t &now = field(self, 0x188);
    uint8_t *const faces = field<uint8_t *>(self, 0x174);
    void *const asker = self + 0x18c;
    const auto ask_so = [=](Block message, Block title, Block start) { tell(0x6a6ac0, asker, message, title, self + 0x170, 3u, start, 0x1eu); };
    const auto titled = [=](const char *name) {
        const FaceText text(name);
        const Text title(text.words());
        tell(0x41bea0, field<void *>(self, 0x17c), &title.block);
    };
    const auto turned_to = [=](uint32_t from, uint32_t to) {
        tell(0x6b0990, field<void *>(self, from));
        tell(0x6afc20, field<void *>(self, to));
        ask(self, 0xe4);
    };
    const auto new_one = [&](const char *start, const char *title, const char *message) {
        const FaceText s(start);
        const Block its_start = s.words();
        const FaceText t(title);
        const Block its_title = t.words();
        const FaceText m(message);
        ask_so(m.words(), its_title, its_start);
    };
    const auto about_one = [&](Text &message, const char *title) {   // (what was typed starts empty)
        const Block start = wide_text("");
        const FaceText t(title);
        const Block its_title = t.words();
        ++message.block->holders;
        ask_so(message.block, its_title, start);
    };
    const auto family = [=]() -> const Block & {
        void *const holder = field<uint8_t *>(faces, 4) + field(faces, 0x10) * 20 + 4;
        return *(const Block *)inside(part_of(holder, 0x13064bc), 0x40);
    };
    const auto put_name = [](Text &message, auto name_of) {   // (looked for once there is something to put it for)
        const Text old(wide_text("%NAME%"));
        ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&message.block, &old.block, &name_of());
    };
    const auto message_of = [](const char *name) {
        const FaceText text(name);
        return text.words();
    };
    const auto stays = [&](uint32_t list) { return now || !field(faces, list); };
    const uint32_t FAMILIES = 0xc, MEMBERS = 0x18;
    if (step == 0) {
        if (field(self, 0x1b4)) tell(0x6a65b0, asker);
        if (now == 5) {
            tell(0x74ec60, self, 0u);
            tell(0x7461b0, field<void *>(self, 0x180));
            titled("AvatarEditor_SubTitle");
            turned_to(0x184, 0x180);
        }
    } else if (step <= 6 && (step == 1 ? now != 0 : stays(step == 2 || step == 3 || step == 4 ? FAMILIES : MEMBERS))) step = now;
    else if (step == 1) new_one("AvatarEditor_AddAvatarDefault", "AvatarEditor_AddAvatarTitle", "AvatarEditor_AddAvatarMessage");
    else if (step == 2) {
        if (!field(faces, MEMBERS)) step = 0;
        else {
            Text message;
            {
                const FaceText text("AvatarEditor_SaveAvatarMessage");
                const Text words(text.words());
                Text start, middle;
                const Block *const begun = joined(words.block, &start.block, " '");
                joined(*joined(*begun, &middle.block, family()), &message.block, "'");
            }
            about_one(message, "AvatarEditor_SaveAvatarTitle");
        }
    } else if (step == 3) {
        Text message(message_of("AvatarEditor_DeleteAvatarMessage"));
        put_name(message, family);
        about_one(message, "AvatarEditor_DeleteAvatarTitle");
    } else if (step == 4) new_one("AvatarEditor_AddMemberDefault", "AvatarEditor_AddMemberTitle", "AvatarEditor_AddMemberMessage");
    else if (step == 5) {
        void *const list = field<void *>(field<void *>(self, 0x180), 0xd4);
        const int32_t which = field<int32_t>(list, 0x1c);
        tell(0x74ec60, self, which < field<int32_t>(list, 0x18) ? field(list, 0x14) + which * 80 : 0);
        titled("PersonEditor_SubTitle");
        turned_to(0x180, 0x184);
    } else if (step == 6) {
        Text message(message_of("AvatarEditor_DeleteMemberMessage"));
        put_name(message, [=]() -> const Block & { return *(const Block *)(field<uint8_t *>(faces, 0x14) + field(faces, 0x1c) * 80); });
        about_one(message, "AvatarEditor_DeleteMemberTitle");
    }
    now = step;
}

// ---- what someone is doing -----------------------------------------------------------------------------------------------------
uint8_t *part_in(uint8_t *object, uint32_t id) {   // a part of an object itself (what part_of finds by a holder)
    uint8_t *handle[4] = {nullptr, nullptr, nullptr, object};
    uint8_t *holder = (uint8_t *)handle;
    return part_of(&holder, id);
}
Block *__thiscall doing_named(uint8_t *self, Block *to) {
    g_repeats_d++;
    static const char *const FOLLOWING[] = {"Follow - Wait",         "Follow - Follow Leader",      "Follow - Flock", "Follow - Set Piece : Start", "Follow - Set Piece : Travel",
                                            "Follow - Set Piece : Gather", "Follow - Set Piece : Play"};
    Text name(no_wide_text()), bracketed(no_wide_text());
    uint8_t *const known = kept_part<0x12f4c64>(self + 0x560), *const place = known ? part_in(known, 0x12f4c64) : nullptr;
    if (place) {
        made_same(name.block, *tell<const Block *>(0x4c0850, place));
        const Text close(wide_text(")")), open(wide_text(" ("));
        Text start, all;
        made_same(bracketed.block, *joined(*joined(open.block, &start.block, name.block), &all.block, close.block));
    }
    const uint32_t what = field(self, 0x194);
    const auto by_function = [&](void *of, uint32_t function) { tell(function, of, to); };
    switch (field(self, 0x190)) {
    case 4:
        if (place) {
            const Text space(wide_text(" "));
            Text start;
            joined(*joined(*(const uint16_t *const *)0x12f95fc, &start.block, space.block), to, name.block);
        } else *to = named(0x12fea54);
        break;
    case 12: *to = named(what ? 0x1303fdc : 0x12fe9c8); break;
    case 13: *to = named(0x130022c); break;
    case 14: *to = named(0x1302eb0); break;
    case 15: *to = named(what <= 1 ? 0x13004cc : 0x12fa290); break;
    case 16:
        if (*(const uint32_t *)0x1103b9c) *to = what <= 6 ? wide_text(FOLLOWING[what]) : named(0x13052ac);
        else if (what == 4) *to = named(0x1304308);
        else by_function(tell<void *>(0x758b10, self), 0x7824c0);
        break;
    case 17: *to = named(0x12faa8c); break;
    case 18: *to = named(0x1302adc); break;
    case 19: *to = named(0x1301470); break;
    case 20: *to = named(0x13040d8); break;
    case 0x200: *to = named(what ? 0x12fb3d8 : 0x12fa300); break;
    default: by_function(self, 0x7c8b10);
    }
    return to;
}

// ---- trains and doors ----------------------------------------------------------------------------------------------------------
struct TrackCell { uint32_t word0[5]; uint8_t *car; uint32_t state, word1c[2]; };
struct TrackItem { uint32_t word0[6]; int32_t cell, word1c; };
static_assert(sizeof(TrackCell) == 0x24 && sizeof(TrackItem) == 0x20);
// may a train that waits go on? Not into a piece that has another in front of it, nor where it is not on the track
bool __fastcall may_go_on(uint8_t *self) {
    g_repeats_d++;
    const uint32_t state = field(self, 0x21c);
    if (state >= 4 && state <= 8) return false;
    const auto track = [self] { return kept_part<0x12f5638>(self + 0x140); };
    const auto cell = [&](int32_t i) { return &field<TrackCell *>(track(), 0x154)[i]; };
    int32_t here;
    for (int32_t i = 0;; i++) {
        if (i >= field<int32_t>(track(), 0x148)) return false;
        here = field<const TrackItem *>(track(), 0x144)[i].cell;
        if (cell(here)->car == self) break;
    }
    if (const void *const piece = tell<const void *>(0x5d67e0, track(), here))
        for (const uint8_t kind : (const uint8_t[]){0xd, 0x16, 0xf, 0x34, 0xa, 0x37, 0x22, 0x24, 0x3b, 0x3d, 0x2c, 0x28, 0x2d, 0x13, 0x1e, 0x45, 0x46})
            if (field((void *)piece, 0x60) == kind) return false;
    int32_t before = here - 1;
    if (before < 0) before = field<int32_t>(track(), 0x158);
    if (before == here || cell(before)->state != 5) return true;
    const uint8_t *const other = cell(before)->car;
    const auto waits = [other](uint32_t at) { return field((void *)other, at) == 6 || field((void *)other, at) == 7; };
    return !waits(0x21c) && !waits(0x224);
}
struct Turn { uint32_t word[6]; };
// two doors' squares told of to the ground on either side, and the doors themselves put there again
void __thiscall doors_placed(uint8_t *self, uint32_t what, uint32_t how) {
    g_repeats_d++;
    for (uint32_t at = 0x70; at <= 0x7c; at += 4) tell(0x42e8b0, (void *)(uintptr_t)field(self, at));
    for (uint32_t at = 0x70; at <= 0x7c; at += 4) field(self, at) = ~0u;
    const auto door = [self](uint32_t k) { return kept_part<0x130bbec>(self + 4 + k * 0x1c); };
    const auto facing = [&](uint32_t k) { return ask<int32_t>(door(k) + 0x40, 0x24); };
    if (what)
        for (uint32_t k = 0; k < 2; k++) {
            if (!door(k)) continue;
            const uint32_t x = field(door(k), 0x64), z = field(door(k), 0x68);
            const uint8_t way = (uint8_t)facing(k);
            const float height = (float)field<int32_t>(door(k), 0x6c);
            const auto beside = [=](uint8_t to) { return ((uint32_t(__fastcall *)(uint32_t, uint32_t, float, uint8_t, uint32_t, uint32_t, uint32_t))0x42eb40)(x, z, height, to & 3, what, how, 0); };
            field(self, 0x70 + k * 8) = beside(way - 1);
            field(self, 0x74 + k * 8) = beside(way + 1);
        }
    void *const ground = singleton(0x47dbd0);
    uint32_t *const placed = &field(self, 0x80);
    for (uint32_t k = 0; k < 2; k++) tell(0x734360, ground, placed[k]);
    placed[0] = placed[1] = ~0u;
    for (uint32_t k = 0; k < 2; k++) {
        if (!door(k)) continue;
        const int32_t x = field<int32_t>(door(k), 0x64), z = field<int32_t>(door(k), 0x68);
        static const int8_t ASIDE[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        const uint32_t way = (uint32_t)facing(k);
        const int32_t dx = way < 4 ? ASIDE[way][0] : 0, dz = way < 4 ? ASIDE[way][1] : 0;
        struct Given { Turn turn; int32_t x, z; void *who; int32_t way; uint32_t last; } given;
        tell(0x843900, &given.turn);
        ask(door(k) + 0x40, 0x1c, &given.turn);
        uint8_t *const at = door(k) + 0x40;
        given.who = kept_part<0x130b5c8>(door(k) + 0x98);
        given.x = x - dx, given.z = z - dz, given.last = 0;
        given.way = k ? -1 : (ask<int32_t>(at, 0x24) + 2) % 4;
        const auto fill = [](uint8_t *area, void *from) {
            const Given &g = *(const Given *)from;
            for (uint32_t i = 0x18; i < sizeof(Given); i += 4) field(area, i) = field(from, i);
            tell(0x8439b0, area, &g.turn);
        };
        placed[k] = call_in_place(0x735d20, ground, sizeof(Given), fill, &given);
        tell(0x7359a0, ground, placed[k], x + dx, z + dz);
        tell(0x7359a0, ground, placed[k], x - dx, z - dz);
    }
}

// ---- the ground ----------------------------------------------------------------------------------------------------------------
struct alignas(4) Square { uint8_t bytes[0x58]; };
// what stands on the squares of a place and next to it brought up to date: all told to forget, then to look, to join, and to be shown
void __thiscall place_changed(uint8_t *self, int32_t from_x, int32_t from_z, int32_t to_x, int32_t to_z) {
    g_repeats_d++;
    from_x--, from_z--, to_x++, to_z++;
    const auto square = [self](int32_t x, int32_t z) -> uint8_t * {
        const int32_t left = field<int32_t>(self, 0x4c), top = field<int32_t>(self, 0x50), right = field<int32_t>(self, 0x54);
        if (x < left || x > right || z < top || z > field<int32_t>(self, 0x58)) return nullptr;
        return (uint8_t *)(field<Square *>(self, 0x5c) + ((right - left + 1) * (z - top) - left + x));
    };
    const auto each = [=](auto f) {
        for (int32_t x = from_x; x <= to_x; x++)
            for (int32_t z = from_z; z <= to_z; z++) f(x, z, square(x, z));
    };
    const auto thing = [](uint8_t *s) { return kept_part<0x13ce3bc>(s + 4); };
    const auto over = [](uint8_t *s) { return kept_part<0x13ce3bc>(s + 0x20); };
    const auto both = [=](uint8_t *s, auto below, auto above) {   // (the lower one only when it is not hidden by the upper one)
        if (over(s)) {
            if (thing(s) && !s[0x54]) below(thing(s));
            above(over(s));
        } else if (thing(s)) below(thing(s));
    };
    each([=](int32_t, int32_t, uint8_t *s) {
        if (!s) return;
        if (over(s) && thing(s) && s[0x54]) ask(thing(s) + 0x40, 0x18), tell(0xaaf4e0, over(s));
        else both(s, [](uint8_t *one) { tell(0xaaf4e0, one); }, [](uint8_t *one) { tell(0xaaf4e0, one); });
    });
    for (const uint32_t what : (const uint32_t[]){0xaaf680, 0xab51b0})
        each([=](int32_t, int32_t, uint8_t *s) {
            const auto told = [what](uint8_t *one) { tell(what, one); };
            if (s) both(s, told, told);
        });
    void *const &ground = *(void **)0x13cdfe4;
    each([=, &ground](int32_t x, int32_t z, uint8_t *s) {
        if (s) {
            both(s, [s](uint8_t *one) { tell(0xabb3c0, one, 0u, (uint32_t)s[0x55]); }, [](uint8_t *one) { tell(0xabb3c0, one, 1u, 0u); });
            uint8_t *const path = part_of(s + 0x3c, 0x12f5544);
            if (path && field<int32_t>(s, 0x50) >= 0) {
                const uint32_t height = tell(0xaa0ce0, ground, x, z, field(self, 0x48), 4u);
                if (tell<uint8_t>(0x557e70, tell<void *>(0x532e30, path, field(s, 0x50)), x, z, height, field(self, 0x48))) tell(0x59c580, kept_part<0x12f54e0>(path + 0x364), 0u);
            }
        }
        tell(0xa9fd00, ground, x, z, field(self, 0x48));
    });
    if (!((const uint8_t *)ground)[0x2c]) tell(0xabdbb0, self, from_x, from_z, to_x, to_z);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb0aec0[] = {0x6a, 0xff, 0x68, 0x8a, 0x00, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsD::StateTold", 0xb0aec0, first_0xb0aec0, (&state_told), &g_repeats_d);
static const uint8_t first_0x55c650[] = {0x6a, 0xff, 0x68, 0xa8, 0xeb, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsD::FiguresShown", 0x55c650, first_0x55c650, (&figures_shown), &g_repeats_d);
static const uint8_t first_0x74ec80[] = {0x6a, 0xff, 0x68, 0x33, 0xf7, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsD::FaceStep", 0x74ec80, first_0x74ec80, (&face_step), &g_repeats_d);
static const uint8_t first_0x75cdf0[] = {0x6a, 0xff, 0x68, 0xfc, 0x05, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsD::DoingNamed", 0x75cdf0, first_0x75cdf0, (&doing_named), &g_repeats_d);
static const uint8_t first_0x5c6180[] = {0x51, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x1c, 0x02, 0x00, 0x00, 0x83, 0xf8, 0x04, 0x0f};
REWRITE("RepeatsD::MayGoOn", 0x5c6180, first_0x5c6180, (&may_go_on), &g_repeats_d);
static const uint8_t first_0x558380[] = {0x83, 0xec, 0x2c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x70, 0x57, 0xe8, 0x1f};
REWRITE("RepeatsD::DoorsPlaced", 0x558380, first_0x558380, (&doors_placed), &g_repeats_d);
static const uint8_t first_0xabf250[] = {0x83, 0xec, 0x0c, 0x8b, 0x44, 0x24, 0x18, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24};
REWRITE("RepeatsD::PlaceChanged", 0xabf250, first_0xabf250, (&place_changed), &g_repeats_d);
