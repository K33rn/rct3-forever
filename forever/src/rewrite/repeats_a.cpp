// Functions that are long in the game because it says the same thing again and again (a part looked up, a text made and let go), and
// short when each such thing has a name: names by language, notes about people and rides, pieces of a track joined and taken out,
// particles started and moved, an ending.
#include "game_text.h"
#include "growing_text.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_a;
using Block = TextBlock *;
Block words(const char *from) { return wide_text(from); }
Block named(const uint16_t *name) { return wide_or_none(name); }

// ---- what the game's language is ----------------------------------------------------------------------------------------------
bool same_text(const Block &a, const char *b) {
    const Text other(words(b));
    return tell<int32_t>(0xbce970, (void *)&a, &other.block) == 0;
}
template <int N> bool any_of(const Block &text, const char *const (&names)[N]) {
    for (const char *const name : names)
        if (same_text(text, name)) return true;
    return false;
}
Block language() {
    Block now;
    ((void(__fastcall *)(Block *))0x453630)(&now);
    return now;
}
bool __cdecl names_put_shortly() {
    g_repeats_a++;
    static const char *const NOT[] = {"French", "Italian", "Norwegian", "Chinese", "Korean", "SChinese", "Japanese", "Danish"};
    const Text now(language());
    return !any_of(now.block, NOT);
}
bool __stdcall needs_own_letters(Block language_name) {
    g_repeats_a++;
    static const char *const THEY[] = {"Chinese", "Korean", "SChinese", "Japanese", "Thai"};
    const Text name(language_name);
    return any_of(name.block, THEY);
}
bool __thiscall is_language(void *name) {
    g_repeats_a++;
    static const char *const ALL[] = {"English", "English", "French", "German", "Dutch", "Italian", "Spanish", "Danish", "Norwegian", "Swedish", "Finnish",
                                      "English", "Chinese", "Korean", "Japanese", "English", "Spanish", "BrazilianPortuguese", "SChinese", "English", "Thai"};
    for (const char *const one : ALL)
        if (tell<uint8_t>(0x403c20, name, one)) return true;
    return false;
}
// a day with its month's name (or its short one), as it is said in each language
struct Named { uint32_t word0, word4; const uint16_t *text; };
Block *__fastcall day_and_month(Block *to, uint32_t day_of, uint32_t month, uint8_t shortly) {
    g_repeats_a++;
    Text name(no_wide_text());
    const uint16_t *const month_name = (shortly ? (const Named *const *)0x10eee70 : (const Named *const *)0x10eee50)[month]->text;
    let_go(name.handed_over());
    name.block = named(month_name);
    Text day;
    ((void(__fastcall *)(Block *, uint32_t))0x442570)(&day.block, day_of);
    const Text now(language());
    const auto together = [&](Text &first, const char *between, Text &second) {
        Text with;
        Block *const start = tell<Block *>(0x403be0, &first.block, &with.block, between);
        tell(0x403bb0, start, to, &second.block);
    };
    static const char *const MONTH_FIRST[] = {"Korean", "Japanese"}, *const NOTHING_BETWEEN[] = {"Chinese", "SChinese"};
    if (any_of(now.block, MONTH_FIRST)) together(name, ",", day);
    else if (any_of(now.block, NOTHING_BETWEEN)) tell(0x403bb0, &name.block, to, &day.block);
    else if (same_text(now.block, "Danish")) together(day, ".", name);
    else if (same_text(now.block, "Norwegian")) together(day, ". ", name);
    else together(day, " ", name);
    return to;
}

// ---- notes for those who made the game -----------------------------------------------------------------------------------------
struct Notes {
    void *to;
    void say(Block text) const {
        const Text said(text);
        tell(0x496fe0, to, &said.block);
    }
    void say(const char *text) const { say(words(text)); }
    void number(uint32_t n) const { tell(0x496ea0, to, n); }
    void looks(const uint32_t *of) const { tell(0x4970d0, to, of); }
    void line() const { tell(0x496f70, to); }
    void deeper() const { tell(0x497090, to); }
    void back() const { tell(0x4970b0, to); }
};
bool __fastcall member_noted(void *to, const uint32_t *member) {
    g_repeats_a++;
    const Notes notes{to};
    const uint16_t *const *const KINDS = (const uint16_t *const *)0xf6af74, *const *const FINER = (const uint16_t *const *)0xf6af80;
    const uint16_t *const *const PARTS = (const uint16_t *const *)0xf6af88, *const *const COLOURS = (const uint16_t *const *)0xf6af9c;
    notes.say("Member "), notes.looks(member), notes.line(), notes.deeper(), notes.line();
    notes.say("Type "), notes.say(named(KINDS[member[1]])), notes.line();
    notes.say("SubType "), notes.say(named(FINER[member[2]])), notes.line();
    for (int i = 0; i < 5; i++) {
        notes.say("Part "), notes.say(named(PARTS[i])), notes.say(" "), notes.looks(member + 3 + i);
        notes.say(" "), notes.number(member[8 + i]), notes.line();
    }
    for (int i = 0; i < 6; i++) notes.say("Palette "), notes.say(named(COLOURS[i])), notes.say(" "), notes.number(member[13 + i]), notes.line();
    notes.say("RideIntensity "), notes.number(member[19]), notes.line();
    notes.back(), notes.line(), notes.line();
    return true;
}
// what a group of people wants, a line for each thing
Block *__thiscall wants_noted(const uint8_t *self, Block *to) {
    g_repeats_a++;
    static const struct { uint32_t want; const char *name; } WANTS[] = {{0x40, "Home\n"}, {0x10, "ATM\n"}, {0x20, "First Aid\n"}, {4, "Toilet\n"}, {1, "Food\n"}, {2, "Drink\n"},
        {8, "Umbrella\n"}, {0x200, "Sun block\n"}, {0x80, "Bench\n"}, {0x100, "Bin\n"}};
    const uint32_t &wants = *(const uint32_t *)(self + 0xe0);
    Text list(no_wide_text());
    for (const auto &w : WANTS) {
        if (!(wants & w.want)) continue;
        uint32_t length = 0;
        while (w.name[length]) length++;
        tell(0xbcffe0, &list.block, list.block->length + length + 1);
        uint16_t *const end = list.block->wide + list.block->length;
        for (uint32_t i = 0; i <= length; i++) end[i] = (uint8_t)w.name[i];
        list.block->length += length;
    }
    if (!list.block->length) {
        let_go(list.handed_over());
        list.block = words("None");
    }
    ((void(__fastcall *)(Block *, const char *, Block *))0x403ce0)(to, "Group's desired objects (NOT LOCALISED):\n", &list.block);
    return to;
}
// the letters a design's name stands for when it is written "Design(12AB,34)": each the number between two commas; else the name as it is
Block *__thiscall design_name(Block *to, Block name) {
    g_repeats_a++;
    Text text(name);
    const auto given = [&](const Text &t) { *to = t.shared(); };
    static const char START[] = "Design(";
    const uint32_t AFTER = sizeof START - 1;
    for (uint32_t i = 0; i < AFTER; i++)
        if (own_letter(text.block, i) != (uint8_t)START[i]) return given(text), to;
    Text made(words(""));
    Text digits(words("0123456789ABCDEF"));
    uint32_t number = 0, count = 0;
    for (uint32_t i = AFTER; i < text.block->length; i++) {
        if (own_letter(text.block, i) == ',' || own_letter(text.block, i) == ')') {
            own_letter(made.block, count++) = (uint16_t)number;
            number = 0;
            if (own_letter(text.block, i) == ')') return given(made), to;
            continue;
        }
        const int32_t digit = tell<int32_t>(0xbced20, &digits.block, (uint32_t)own_letter(text.block, i), 0u);
        if (digit == -1) break;
        number = (number << 4) + digit;
    }
    given(text);
    return to;
}
// the names of the kinds of thing one may own
Block *__thiscall kind_name(void *, Block *to, uint32_t kind) {
    g_repeats_a++;
    static const uint32_t NAMES[] = {0x12fd688, 0x12fdc1c, 0x1305140, 0x130102c, 0x1305b18, 0x1304f48, 0x12f920c, 0x12fe060, 0x12f9030, 0x1300964, 0x1301b54, 0x12fca48, 0x130443c};
    *to = kind == 0 ? words("---") : named(*(const uint16_t *const *)NAMES[kind > 12 ? 12 : kind - 1]);
    return to;
}
// the words of a page of settings
void __thiscall settings_worded(uint8_t *self) {
    g_repeats_a++;
    ask(self, 0xe4);
    static const struct { uint32_t control, line; const char *name; } LINES[] = {{0x104, 0, "GameOptionsDialog_Celcius"}, {0x104, 1, "GameOptionsDialog_Fahrenheit"},
        {0xfc, 0, "GameOptionsDialog_Metric"}, {0xfc, 1, "GameOptionsDialog_Imperial"}, {0xfc, 2, "GameOptionsDialog_SI"}};
    for (const auto &l : LINES) {
        const GameTextRef found(l.name);
        const Text text(named(found.chars));
        uint8_t *const control = field<uint8_t *>(self, l.control);
        text_shared(field<Block *>(control, 0x2cc)[l.line], text.block);
        tell(0x6a0560, control + 0x104);
    }
    const GameTextRef found("GameOptionsDialog_Fullscreen");
    const Text text(named(found.chars));
    tell(0x67b4f0, field<void *>(self, 0x154), &text.block);
}

// ---- a train on its track ------------------------------------------------------------------------------------------------------
// the sounds of a track, as slow, middling and fast as the ride says; those of its other side when it has one and they are to be heard
void __thiscall track_sounds_made(uint8_t *self, uint8_t one_side, uint8_t even_when_many) {
    g_repeats_a++;
    const auto ride = [self] { return kept_part<0x12f5544>(self + 0x48); };
    tell(0x5604c0, self);
    if (!ride()) return;
    uint8_t &has_right = self[0x2d8];
    has_right = 1;
    uint8_t *const track = field<uint8_t *>(ride(), 0x6f4);
    const uint8_t sides = tell<uint8_t *>(0xbb3e70, tell<void *>(0xbb4280, track))[1];
    if ((sides >= 2 && field(track, 0x178)) || one_side || (!even_when_many && *(const int32_t *)0x12f53a0 > 80)) has_right = 0;
    const auto made = [&](uint32_t at, uint32_t from) { field<void *>(self, at) = tell<void *>(0x55f500, self, field(ride(), from)); };
    made(0x2b0, 0x71c), made(0x2b4, 0x738), made(0x2b8, 0x754);
    if (has_right) made(0x2bc, 0x71c), made(0x2c0, 0x738), made(0x2c4, 0x754);
    made(0x2c8, 0x78c), made(0x2cc, 0x834);
    static const char *const NAMES[] = {"TrackSlowSound", "TrackMedSound", "TrackFastSound", "TrackSlowSoundRight", "TrackMedSoundRight", "TrackFastSoundRight", "ChainSound", "WaterPlume"};
    for (int i = 0; i < 8; i++) {
        void *const &sound = field<void *>(self, 0x2b0 + i * 4);
        if (!sound) continue;
        const Block name = words(NAMES[i]);
        tell(0x579f00, sound, name);
    }
}
// a piece of a list of parts taken out: the one before it and the one after it made each other's
void __thiscall piece_taken_out(uint8_t *self, uint8_t *piece) {
    g_repeats_a++;
    const uint32_t CLASS = 0xf92a9c, KEEP = 0xaaf2e0;
    const auto before = [piece] { return kept_part<0x13ce028>(piece + 0x154); };
    const auto after = [piece] { return kept_part<0x13ce028>(piece + 0x170); };
    if (before()) {
        uint8_t *const next = after();
        kept_anew(before() + 0x16c, CLASS, next, KEEP);
    }
    if (after()) {
        uint8_t *const last = before();
        kept_anew(after() + 0x150, CLASS, last, KEEP);
    } else kept_anew(self + 0x198, CLASS, before(), KEEP);
}
// a ride's place put on another ride: gone from the first one's list and squares, and on the other's
void __thiscall place_moved(uint8_t *self, void *to) {
    g_repeats_a++;
    const auto ride = [self] { return kept_part<0x13ce3bc>(self + 0x64); };
    Node *const link = (Node *)(self + 0x94);
    const auto squares_told = [&](uint32_t what) {
        tell(0xaae290, ride());
        if (field(self, 0x8c) != 6 || !(self[0x88] & 1)) return;
        const uint32_t z = field(ride(), 0x12c), x = field(ride(), 0x128), which = field(self, 0x7c);
        tell(what, tell<void *>(0xaaf360, ride()), x, z, which);
    };
    if (ride()) unlink(link), squares_told(0xabcbb0);
    kept_anew(self + 0x60, 0xf72040, to, 0x7cbf50);
    if (!ride()) return;
    Node *const first = field<Node *>(ride(), 0x1c4);
    link->prev = first->prev, first->prev->next = link;
    link->next = first, first->prev = link;
    squares_told(0xabca20);
}

// ---- people ---------------------------------------------------------------------------------------------------------------------
// what one of the people does when another of a group acts: one of two ways for the group's second and third
uint8_t __thiscall answered(uint8_t *self, int32_t which) {
    g_repeats_a++;
    const auto own = [self] { return kept_part<0x1309020>(self + 0x108); };
    const uint32_t doing = field(own(), 0xb8), CHEERING = 0x46;
    if (which < 0 || which >= 7) return false;
    void *const other = field<void *>(field<void *>(self, 0x60 + which * 0x14), 0xc);
    if (!other) return false;
    uint8_t *const seen = ((uint8_t * (__fastcall *)(void *))0x46c0a0)(other);
    if (!seen) return false;
    const auto starts = [&](uint32_t what) { return tell<uint8_t>(0x7c3230, own(), what, 1.5f); };
    const auto shows = [&](uint32_t what) { return tell<uint8_t>(0x7c31e0, own(), what, 1u); };
    const uint32_t &does = field(field<void *>(seen, 0xa0), 0x28);
    if ((does & 1) && (which == 1 || which == 2)) {
        if (doing == field(own(), 0x11c)) return starts(which == 2 ? 6 : does & 0x20 ? 9 : 5);
        if (doing == CHEERING) return shows(which == 2 ? 0x3e : 0x3d);
    }
    if ((does & 2) && (which == 1 || which == 2)) {
        if (doing == field(own(), 0x11c)) return starts(which == 2 ? 8 : 7);
        if (doing == CHEERING) return shows(which == 2 ? 0x3c : 0x3b);
    }
    return false;
}
// the one under the mouse shown as such, the one that was no more
void __thiscall pointed_at(uint8_t *self, void *where) {
    g_repeats_a++;
    const auto shown_as = [](uint8_t *one, uint32_t how) { tell(0x82fc00, kept_part<0x130b5c8>(one + 0x98), how); };
    const uint32_t PERSON = 0x130bbec;
    uint8_t *const now = tell<uint8_t *>(0x825a00, self, where), *const reference = self + 0x130;
    if (now || has_object(self + 0x134)) {
        if (uint8_t *const before = part_of(self + 0x134, PERSON)) shown_as(before, 0);
        forget(reference);
        refer(reference, now ? tell<uint8_t *>(0x805700, now) : singleton<uint8_t *>(0x805750));
        if (now) shown_as(now, 1);
    }
    if (uint8_t *const chosen = part_of(self + 0x120, PERSON)) shown_as(chosen, 3);
}
// where someone is
struct Place { float rows[4][4]; };
Place *__thiscall place_of(uint8_t *self, Place *to) {
    g_repeats_a++;
    uint8_t *const shown = kept_part<0x130bbec>(self + 0x1b0);
    const uint32_t *const from = shown ? &field(kept_part<0x130b5c8>(shown + 0x98), 0xf0) : (const uint32_t *)0x10f2fa0;
    for (int i = 0; i < 16; i++) ((volatile uint32_t *)to)[i] = from[i];
    return to;
}

// ---- particles and what they are in ---------------------------------------------------------------------------------------------
struct Particles {   // the three kinds one thing may have
    uint8_t *self;
    uint8_t *first() const { return kept_part<0x13417cc>(self + 0xe8); }
    uint8_t *second() const { return kept_part<0x13ce53c>(self + 0x104); }
    uint8_t *third() const { return kept_part<0x13ce638>(self + 0x120); }
};
void __thiscall particles_put_upright(uint8_t *self) {
    g_repeats_a++;
    const Particles has{self};
    alignas(16) Place place = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}}};
    const float up[4] = {0, 1, 0, 0}, nowhere[4] = {0, 0, 0, 0};
    tell(0xbedac0, &place, (const float *)nowhere, (const float *)up);
    const auto put_at_start = [](uint8_t *one) { field(one, 0x60) = 0, field(one, 0x64) = 0, field(one, 0x68) = 0; };
    if (has.first()) {
        const float start[4] = {0, 0, 0, 0};
        tell(0x9d4fc0, has.first(), (const float *)start);
        tell(0x9d5040, has.first(), &place);
    }
    if (has.second()) put_at_start(has.second()), tell(0x9885e0, has.second(), &place);
    if (has.third()) put_at_start(has.third()), tell(0x988500, has.third(), &place);
}
void __thiscall particles_started(uint8_t *self) {
    g_repeats_a++;
    const Particles has{self};
    const uint32_t &how = field(self, 0x13c);
    field(self, 0x150) = 0;
    if (has.first()) tell(0x9d4e50, has.first(), 0u, how);
    if (has.second()) tell(0xadaab0, has.second(), 0u, how);
    if (has.third()) tell(0xaf55a0, has.third(), 0u, how);
}
// the five lists of a set of things to buy
template <class F> bool each_list(uint8_t *self, F f) {
    return f(kept_part<0x13d0188>(self + 0xe4)) || f(kept_part<0x13d0198>(self + 0x100)) || f(kept_part<0x13d0198>(self + 0x11c)) || f(kept_part<0x13d0198>(self + 0x138)) ||
           f(kept_part<0x13d0198>(self + 0x154));
}
bool __thiscall in_a_list(uint8_t *self, void *thing) {
    g_repeats_a++;
    return each_list(self, [thing](uint8_t *list) { return tell<uint8_t>(0xb88d10, list, thing); });
}
uint8_t __thiscall list_tested(uint8_t *self, uint32_t which, uint32_t *why) {
    g_repeats_a++;
    if (which > 4) {
        if (why) *why = 3;
        return false;
    }
    uint8_t *const list = which == 0 ? kept_part<0x13d0188>(self + 0xe4) : kept_part<0x13d0198>(self + 0xe4 + which * 0x1c);
    return tell<uint8_t>(0xb88c30, list, why);
}

// ---- the colour each kind of ground is shown in on a map -----------------------------------------------------------------------
uint32_t *__stdcall map_colour(uint32_t *to, int32_t kind) {
    g_repeats_a++;
    struct Colour { float red, green, blue; };
    const auto of = [](float red, float green, float blue) { return Colour{red / 255, green / 255, blue / 255}; };
    const Colour WHITE = {1, 1, 1}, LAND = of(140, 215, 0), RED = of(255, 51, 51), GREEN = {0, 0.5f, 0}, BLUE = of(51, 51, 255);
    if (kind == 0x4000) return *to = 0xff5569b9, to;
    Colour c = WHITE;
    switch (kind) {
    case 1: case 0x1000000: c = RED; break;
    case 2: case 0x2000000: c = GREEN; break;
    case 4: case 0x4000000: c = BLUE; break;
    case 8: case 0x8000000: c = {0.5f, 0, 0.5f}; break;
    case 0x10: case 0x10000000: c = {0.5f, 0.5f, 0}; break;
    case 0x20: c = {0, 1, 1}; break;
    case 0x40: c = {0, 0, 0}; break;
    case 0x80: case 0x200000: case 0x400000: case 0x800000: c = LAND; break;
    case 0x100: c = of(250, 110, 20); break;
    case 0x200: c = of(245, 200, 20); break;
    case 0x400: c = of(240, 240, 20); break;
    case 0x800: c = of(155, 240, 25); break;
    case 0x1000: c = of(25, 245, 155); break;
    case 0x2000: c = of(25, 185, 245); break;
    case 0x8000: c = of(155, 30, 240); break;
    case 0x10000: c = of(145, 100, 170); break;
    case 0x20000: c = of(220, 20, 245); break;
    case 0x40000: c = of(170, 100, 170); break;
    case 0x80000: c = of(250, 15, 145); break;
    case 0x100000: c = of(175, 95, 95); break;
    }
    tell(0x402bf0, to, c.red, c.green, c.blue);
    return to;
}

// ---- two tables of pairs of bytes made when first asked for, and used ----------------------------------------------------------
struct Pair { uint8_t first, second; };
uint32_t __stdcall used_with_tables(void *with) {
    g_repeats_a++;
    uint32_t &made = *(uint32_t *)0x13e6da0;
    Pair *const inputs = (Pair *)0x13e6d70, *const outputs = (Pair *)0x13e6d48;
    const uint32_t INPUTS = 0x17, OUTPUTS = 0x13;
    if (!(made & 1)) {
        made |= 1;
        for (uint32_t i = 0; i < INPUTS; i++) inputs[i] = i < 5 ? Pair{0x25, 0} : i < 7 ? Pair{2, 0x87} : Pair{2, 0};
    }
    if (!(made & 2)) {
        made |= 2;
        static const uint8_t FIRST[OUTPUTS] = {11, 11, 11, 11, 12, 11, 12, 11, 12, 12, 12, 12, 28, 27, 27, 27, 27, 27, 27};
        for (uint32_t i = 0; i < OUTPUTS; i++) outputs[i] = {FIRST[i], (uint8_t)(i < 5 || i == OUTPUTS - 1)};
    }
    return tell(0xc4de80, with, (const Pair *)inputs, 0x10f3358u, INPUTS, (const Pair *)outputs, 0x10f33b8u, OUTPUTS);
}

// ---- the end of the page of a ride's train ------------------------------------------------------------------------------------
void __thiscall train_page_ended(uint8_t *self) {
    g_repeats_a++;
    field(self, 0) = 0xf39240, field(self, 4) = 0xf39228, field(self, 0xd8) = 0xf39218, field(self, 0xdc) = 0xf39210;
    uint8_t *const &shown = field<uint8_t *>(self, 0xf0);
    if (shown && kept_part<0x12f54e0>(shown + 0x364)) tell(0x59ab70, kept_part<0x12f54e0>(shown + 0x364), self + 0xd8);
    *(int32_t *)0x10eeab0 = -1;
    static const uint16_t OWN[] = {0xf8, 0xfc, 0x104, 0x108, 0x10c, 0x114, 0x11c, 0x120, 0x128, 0x12c, 0x130, 0x138, 0x13c, 0x150, 0x154,
                                   0x15c, 0x160, 0x164, 0x16c, 0x170, 0x178, 0x180, 0x184, 0x18c, 0x194, 0x198, 0x1a0, 0x1a8};
    for (const uint16_t at : OWN)
        if (void *const one = field<void *>(self, at)) ask(one, 0, 1u);
    tell(0x4535f0, self + 0xdc);
    tell(0x63a9c0, self);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb39c40[] = {0x6a, 0xff, 0x68, 0x60, 0x39, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::NamesPutShortly", 0xb39c40, first_0xb39c40, (&names_put_shortly), &g_repeats_a);
static const uint8_t first_0x452ed0[] = {0x6a, 0xff, 0x68, 0xd7, 0xa6, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::NeedsOwnLetters", 0x452ed0, first_0x452ed0, (&needs_own_letters), &g_repeats_a);
static const uint8_t first_0x453430[] = {0x56, 0x68, 0x94, 0x8e, 0xf2, 0x00, 0x8b, 0xf1, 0xe8, 0xe3, 0x07, 0xfb, 0xff, 0x84};
REWRITE("RepeatsA::IsLanguage", 0x453430, first_0x453430, (&is_language), &g_repeats_a);
static const uint8_t first_0x444100[] = {0x6a, 0xff, 0x68, 0x29, 0x9b, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::DayAndMonth", 0x444100, first_0x444100, (&day_and_month), &g_repeats_a);
static const uint8_t first_0x742e50[] = {0x6a, 0xff, 0x68, 0x77, 0xe1, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::MemberNoted", 0x742e50, first_0x742e50, (&member_noted), &g_repeats_a);
static const uint8_t first_0x779f30[] = {0x6a, 0xff, 0x68, 0x2c, 0x19, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::WantsNoted", 0x779f30, first_0x779f30, (&wants_noted), &g_repeats_a);
static const uint8_t first_0x401c30[] = {0x6a, 0xff, 0x68, 0x1b, 0x48, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::DesignName", 0x401c30, first_0x401c30, (&design_name), &g_repeats_a);
static const uint8_t first_0x6f07f0[] = {0x6a, 0xff, 0x68, 0x6a, 0x75, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::KindName", 0x6f07f0, first_0x6f07f0, (&kind_name), &g_repeats_a);
static const uint8_t first_0x5fe390[] = {0x6a, 0xff, 0x68, 0xd2, 0x82, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::SettingsWorded", 0x5fe390, first_0x5fe390, (&settings_worded), &g_repeats_a);
static const uint8_t first_0x562520[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x28, 0xf1, 0xe1, 0x00, 0x50};
REWRITE("RepeatsA::TrackSoundsMade", 0x562520, first_0x562520, (&track_sounds_made), &g_repeats_a);
static const uint8_t first_0xab57a0[] = {0x6a, 0xff, 0x68, 0xa8, 0x80, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::PieceTakenOut", 0xab57a0, first_0xab57a0, (&piece_taken_out), &g_repeats_a);
static const uint8_t first_0xa97f70[] = {0x6a, 0xff, 0x68, 0x08, 0x61, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::PlaceMoved", 0xa97f70, first_0xa97f70, (&place_moved), &g_repeats_a);
static const uint8_t first_0x784dd0[] = {0x51, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x1c, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsA::Answered", 0x784dd0, first_0x784dd0, (&answered), &g_repeats_a);
static const uint8_t first_0x825da0[] = {0x51, 0x8b, 0x44, 0x24, 0x08, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0x50, 0x89, 0x74, 0x24};
REWRITE("RepeatsA::PointedAt", 0x825da0, first_0x825da0, (&pointed_at), &g_repeats_a);
static const uint8_t first_0xa7bf80[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xc4, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsA::PlaceOf", 0xa7bf80, first_0xa7bf80, (&place_of), &g_repeats_a);
static const uint8_t first_0x9acb70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x57, 0x8b, 0xf1};
REWRITE("RepeatsA::ParticlesPutUpright", 0x9acb70, first_0x9acb70, (&particles_put_upright), &g_repeats_a);
static const uint8_t first_0x9ac930[] = {0x53, 0x56, 0x8b, 0xf1, 0xc7, 0x86, 0x50, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
REWRITE("RepeatsA::ParticlesStarted", 0x9ac930, first_0x9ac930, (&particles_started), &g_repeats_a);
static const uint8_t first_0xb8be80[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xf8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57};
REWRITE("RepeatsA::InAList", 0xb8be80, first_0xb8be80, (&in_a_list), &g_repeats_a);
static const uint8_t first_0xb8bc50[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xf8, 0x04, 0x56, 0x57, 0x8b, 0xf1, 0x0f, 0x87, 0xf1};
REWRITE("RepeatsA::ListTested", 0xb8bc50, first_0xb8bc50, (&list_tested), &g_repeats_a);
static const uint8_t first_0x611c20[] = {0x8b, 0x44, 0x24, 0x08, 0x3d, 0x00, 0x40, 0x00, 0x00, 0x56, 0x0f, 0x8f, 0x85, 0x01};
REWRITE("RepeatsA::MapColour", 0x611c20, first_0x611c20, (&map_colour), &g_repeats_a);
static const uint8_t first_0xc90590[] = {0x8b, 0x15, 0xa0, 0x6d, 0x3e, 0x01, 0x53, 0xbb, 0x01, 0x00, 0x00, 0x00, 0x32, 0xc0};
REWRITE("RepeatsA::UsedWithTables", 0xc90590, first_0xc90590, (&used_with_tables), &g_repeats_a);
static const uint8_t first_0x5449b0[] = {0x6a, 0xff, 0x68, 0x21, 0xce, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsA::TrainPageEnded", 0x5449b0, first_0x5449b0, (&train_page_ended), &g_repeats_a);
