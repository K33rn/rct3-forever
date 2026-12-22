// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the kinds a box can list, the
// stops a train goes past, the file a scenario is in, a track's section or what is said when it is missing, whose turn an animal's visit
// is, a place for a seat, a stall put down, two animals brought together, lines of a tree, and a good many things let go.
#include "exact_math.h"
#include "game_text.h"
#include "growing_text.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_m;
using Block = TextBlock *;
template <class T = uint32_t> T &at(uint32_t address) { return *(T *)(uintptr_t)address; }
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void ended(void *thing) { if (thing) ask(thing, 0, 1u); }
void freed(void *room) { ((void(__cdecl *)(void *))0xbce000)(room); }
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }
Block one_of_the_games(uint32_t address) { return wide_or_none(at<const uint16_t *>(address)); }
template <class... A> void print(char *to, const char *form, A... a) { ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(to, form, a...); }
template <class R = uint32_t> R of(uint32_t function, const void *thing) { return ((R(__fastcall *)(const void *))function)(thing); }
void said_to_user(const Block &words, const Block &title) { ((void(__fastcall *)(const Block *, const Block *))0x468450)(&words, &title); }
struct Bytes : Text {   // the same text in bytes
    explicit Bytes(const Block &from) { tell(0xbd01c0, &block, &from); }
};
// a text's letters as bytes, kept after its own (it is made longer for them)
const char *letters_of(Block &text) {
    enum : uint32_t { ROOM = 0xbcffe0 };
    if (text->room <= text->length || text->wide[text->length]) {
        tell(ROOM, &text, text->length);
        text->wide[text->length] = 0;
    }
    tell(ROOM, &text, (text->length + 1) * 3);
    const uint32_t length = text->length;
    char *const to = (char *)(text->wide + length + 1);
    uint32_t i = 0;
    for (; i < length && text->wide[i]; i++) to[i] = (char)text->wide[i];
    to[i] = 0;
    return to;
}
void broken(const char *title, const char *words) {
    const Text its_title(wide_text(title)), text(wide_text(words));
    said_to_user(text.block, its_title.block);
}

// things let go
void room_gone(void *self, uint32_t place) {
    void *&room = field<void *>(self, place);
    if (!room) return;
    ((void(__cdecl *)(void *))0xbce010)(room);
    room = nullptr;
}
void array_gone(void *self, uint32_t place, uint32_t size, uint32_t each_gone) {   // (how many is kept before it)
    uint32_t *&all = field<uint32_t *>(self, place);
    if (!all) return;
    uint32_t *const room = all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *room, each_gone);
    ((void(__cdecl *)(void *))0xbce010)(room);
    all = nullptr;
}
void reference_gone(uint8_t *reference) {
    field(reference, 0) = 0xf26ae0;
    forget(reference);
}
void refers_to_nothing(uint8_t *reference) {
    forget(reference);
    refer(reference, singleton<uint8_t *>(0x805750));
}

// ---- the kinds a box can list --------------------------------------------------------------------------------------------------
void __fastcall kinds_listed(uint8_t *self) {
    g_repeats_m++;
    enum : uint32_t { MOST = 8, SHOWN = 0x12c, CHOSEN = 0x14c };
    const auto window = [self] { return field<uint8_t *>(self, 0x108); };
    uint8_t *const box = window() + 0x104;
    uint32_t count = 0;
    const auto named = [=](uint32_t row, uint32_t name) {
        {
            const Text text(one_of_the_games(name));
            text_shared(field<Block *>(box, 0x1c8)[row], text.block);
            of(0x6a0560, box);
        }
    };
    const auto shows = [=](uint32_t row, uint32_t what) { field(self, SHOWN + row * 4) = field(self, what); };
    tell(0x6a0b20, box, (uint32_t)MOST);
    if (field(self, 0x104)) {
        named(0, 0x1304420), named(1, 0x12ffb10), named(2, 0x12ff2dc);
        shows(0, 0x15c), shows(1, 0x160), shows(2, 0x164);
        count = 3;
    }
    if (field(self, 0xfc)) {
        named(count, 0x13039bc);
        shows(count++, 0x168);
        if (field(self, 0x100)) {
            named(count, 0x12fd340), named(count + 1, 0x12fdebc), named(count + 2, 0x12fd880);
            shows(count, 0x16c), shows(count + 1, 0x170), shows(count + 2, 0x174);
            count += 3;
        } else {
            named(count, 0x12fdf64);
            shows(count++, 0x178);
        }
    }
    tell(0x6a0b20, box, count);
    float room[2];
    const float *const size = ask<const float *>(window(), 0xf4, (float *)room);
    const float x = field<float>(window(), 0x7c), y = field<float>(window(), 0x80);
    float place[4] = {x, y, kept((Exact)x + size[0]), kept((Exact)y + size[1])};
    tell(0x6afaf0, window(), (float *)place);
    for (uint32_t i = count; i < MOST; i++) field(self, SHOWN + i * 4) = 0;
    void *&chosen = field<void *>(self, CHOSEN);
    uint32_t row = 0;
    while (row < MOST && field<void *>(self, SHOWN + row * 4) != chosen) row++;
    if (row < MOST) tell(0x6a0040, box, row);
    else if (chosen) {
        of(0x6b0990, chosen);
        chosen = nullptr;
    }
    if (!chosen && field(self, SHOWN)) {
        tell(0x6a0040, box, 0u);
        chosen = field<void *>(self, SHOWN);
        of(0x6afc20, chosen);
        ask(self, 0xe4);
    }
}

// ---- the stops a train goes past -----------------------------------------------------------------------------------------------
void __thiscall stops_passed(uint8_t *self, uint32_t) {
    g_repeats_m++;
    const auto track = [self] { return kept_part<0x12f5638>(self + 0xdc); };
    const auto told = [self](uint32_t function, int32_t stop) { tell(function, of<void *>(0x564420, self), stop, self); };
    const auto stays = [](uint32_t state) {   // (what it does while it goes past none)
        return (state >= 0x21 && state <= 0x2c) || state == 0x32 || (state >= 0x3a && state <= 0x3e) || state == 0x42 || state == 0x45;
    };
    for (int32_t i = 0; i < field<int32_t>(track(), 0x158); i++) {
        if (stays(field(self, 0x60))) continue;
        uint8_t *const all = track();
        const uint32_t now = field(self, 0x68);
        float before = kept((Exact)field<float>(self, 0x68) - field<float>(self, 0x6c));
        tell(0x5dbcd0, track(), &before);   // (round the track)
        uint8_t *const stop = field<uint8_t *>(all, 0x154) + i * 0x24;
        told(tell<uint8_t>(0x5dbc60, track(), field(&before, 0), now, field(stop, 4), field(stop, 0x10)) ? 0x5da910 : 0x5da9f0, i);
    }
}

// ---- the file a scenario is in -------------------------------------------------------------------------------------------------
struct Files {   // those of a kind in a folder
    uint32_t unknown;
    void *it;
    explicit Files(const Block &folder, const char *kind) {
        const Text every(made_by(0xbcfb10, kind));
        const Bytes in(folder);
        tell(0xbe5570, this, &in.block, &every.block);
    }
    ~Files() { of(0xbe47b0, this); }
    bool more() { return ask<uint8_t>(it, 4) != 0; }
    void next() { ask(it, 8); }
    bool is_folder() { return ask<uint8_t>(it, 0x10) != 0; }
    Block *name(Block *to) { return tell<Block *>(0x4042d0, this, to); }
};
Block *__fastcall scenario_file(Block *to, int32_t campaign, int32_t which) {
    g_repeats_m++;
    const int32_t number = which + 1;
    const auto own_folder = [] {
        const char *const own = singleton<const char *>(0xc03a80);
        return own ? wide_text(own) : no_wide_text();
    };
    Text wanted;
    {
        Text its, whole;
        const Block *const first = ((const Block *(__fastcall *)(Block *, int32_t, int32_t))0xa51a80)(&its.block, campaign, number);
        const Bytes name(*joined(*first, &whole.block, "_filename"));
        const GameTextRef found(name);
        wanted.block = wide_or_none(found.chars);
    }
    Text folder(wide_text(""));
    if (campaign > -1) {
        Text digits, named;
        const Block *const its_digits = ((const Block *(__fastcall *)(Block *, int32_t))0xcd23d0)(&digits.block, campaign);
        const Bytes name(*((const Block *(__fastcall *)(Block *, const char *, const Block *))0x403ce0)(&named.block, "AOP_FSName_", its_digits));
        const Text end(wide_text("\\"));
        const GameTextRef found(name);
        Text whole;
        text_shared(folder.block, *((const Block *(__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(&whole.block, found.chars, &end.block));
    }
    Text path;
    {
        const Text own(own_folder());
        Text half;
        joined(*joined(own.block, &half.block, "Campaigns\\Base\\"), &path.block, folder.block);
    }
    Files files(path.block, "*.dat");
    for (; files.more(); files.next()) {
        if (files.is_folder()) continue;
        const auto is_it = [&] {
            Text name;
            return tell(0xbd0f90, files.name(&name.block), &wanted.block, 0u) != ~0u;
        };
        if (!is_it()) continue;
        Text name;
        tell(0xbd12c0, &path.block, to, files.name(&name.block));
        return to;
    }
    char words[0x40];
    print(words, "Campaigns\\Base\\Scenario%02d.dat", number);
    const Text own(own_folder());
    joined(own.block, to, words);
    return to;
}

// ---- a track's section, or what is said when it is missing ---------------------------------------------------------------------
uint8_t *__thiscall section_or_message(uint8_t *self, int32_t which) {
    g_repeats_m++;
    const auto cars = [self] { return of<void *>(0x59ac60, self); };
    const auto kind = [=] { return field<uint8_t *>(cars(), 0x6f4); };
    uint8_t *const section = field<uint8_t **>(kind(), 4)[which];
    if (!section) {
        char number[0x20], all[0x20];
        print(number, "%d", which);
        uint8_t *const its = kind();
        print(all, "%d", of<uint8_t>(0xbb4230, its) ? field(its, 0) : field(its, 0x130));
        Text words;
        {
            Text name;
            const Block *const its_name = ask<const Block *>(cars(), 0x3c, &name.block);
            Text a, b, c, d;
            joined(*joined(*joined(*joined(*joined(*its_name, &a.block, ": track section "), &b.block, number), &c.block, " (0-based) of "), &d.block, all), &words.block, " unresolved: see trr file");
        }
        const Text title(wide_text("Unresolved TrackSection"));
        said_to_user(words.block, title.block);
        return nullptr;
    }
    enum { IS_SHOWN = 0xd0, SHAPE = 4, HAS_WATER = 0xd4 };
    if (field(section, IS_SHOWN) && field(section, SHAPE)) return section;
    const auto missing = [&](const char *title, const char *form) {
        char words[0x400];
        const uint32_t its = field(section, 0);
        {
            Text name;
            Block *const its_name = ask<Block *>(cars(), 0x3c, &name.block);
            print(words, form, letters_of(*its_name), its);
        }
        broken(title, words);
    };
    if (field(section, HAS_WATER) && !(field(section, 0xd8) && field(section, 0xdc)))
        missing("Broken Track Section Water Spline Resource", "Track Section '%s' - '%s' is missing water spline resources!");
    else missing("Broken Track Section Resource", "Track Section '%s' - '%s' is missing resources!");
    return section;
}

// ---- how many of a group want something ----------------------------------------------------------------------------------------
int32_t __thiscall how_many_want(uint8_t *self, void *what, int32_t *of_those) {
    g_repeats_m++;
    int32_t count = 0;
    *of_those = 0;
    for (int32_t i = 0; i < field<int32_t>(self, 0x48); i++) {
        uint8_t *const one = part_of(field<uint8_t *>(self, 0x60) + i * 0x14 + 4, 0x130654c);
        const auto place = [one] { return kept_part<0x12f4e84>(one + 0x2c0); };
        if (!place() || of<void *>(0x4d18c0, place()) != what || place()[0xc0]) continue;
        count++;
        if (tell<uint8_t>(0x784840, kept_part<0x130694c>(one + 0x320), what)) ++*of_those;
    }
    return count;
}

// ---- lines of a tree -----------------------------------------------------------------------------------------------------------
void __thiscall tree_lines(uint8_t *self, bool has_lines, bool is_last) {
    g_repeats_m++;
    enum { SHORT = 0xdc, DOWN = 0xe0, SIDEWAYS = 0xe4, DOWN_AFTER = 0xe8, SHORT_AFTER = 0xec };
    for (const uint32_t line : (const uint32_t[]){SHORT, DOWN, SIDEWAYS, DOWN_AFTER}) {
        ended(field<void *>(self, line));
        field(self, line) = 0;
    }
    self[0xf0] = has_lines, self[0xf1] = is_last;
    const auto line = [self](uint32_t place, const char *picture) {
        void *made = memory(0xd4);
        if (made) {
            uint32_t found[8];
            const void *const its_picture = tell<const void *>(0x41cb90, (uint32_t *)found, picture, 0x1303cfcu, 1u);
            field(self, place) = tell(0x69a280, made, 0u, 0u, its_picture, 1u);
            of(0xbd1880, found);
        } else field(self, place) = 0;
        tell(0x6b1330, field<void *>(self, place), 6u, self);
    };
    if (has_lines) {
        line(SHORT, "GUI2_ParticleDesigner_TreeVerticalShort"), line(DOWN, "GUI2_ParticleDesigner_TreeVertical");
        if (is_last) line(SIDEWAYS, "GUI2_ParticleDesigner_TreeCorner");
        else line(SIDEWAYS, "GUI2_ParticleDesigner_TreeRightT"), line(DOWN_AFTER, "GUI2_ParticleDesigner_TreeVertical"), line(SHORT_AFTER, "GUI2_ParticleDesigner_TreeVerticalShort");
    }
    ask(self, 0xe4);
}

// ---- what is kept, found first when there is none ------------------------------------------------------------------------------
void *__fastcall kept_or_found(uint8_t *self) {
    g_repeats_m++;
    const auto part = [self] { return kept_part<0x1341524>(self + 0x1c); };
    if (part()) return part();
    {
        uint32_t reference[7];
        uint8_t *const found = ((uint8_t * (__fastcall *)(uint32_t *, void *))0x803d30)(reference, self + 0x34);
        kept_anew(self + 0x18, 0xf83f00, part_of(found + 4, 0x1341524), 0x9bd8f0);
        of(0x40f730, reference);
    }
    if (!part()) return nullptr;
    of(0x9c60a0, part());
    return part();
}

// ---- whether a ride's piece is where a stop is ---------------------------------------------------------------------------------
bool __fastcall same_as_stop(uint8_t *self) {
    g_repeats_m++;
    const auto piece = [self] { return kept_part<0x12f5608>(self + 0x104); };
    const auto stops = [self] { return ask<void *>(self, 0x68); };
    uint8_t *const kind = ask<uint8_t *>(piece() + 0x40, 0x94);
    if (field(kind, 0x10) != 3 && !(kind[0x18] & 0x40)) return false;
    if (field(kind, 0x64) == 7) return false;
    const float along = tell<float>(0x5bd760, piece(), 1u);
    int32_t &stop = field<int32_t>(self, 0x18c);
    for (stop = 0; stop < of<int32_t>(0x532ea0, stops()); stop++) {
        const int32_t which = stop;
        uint8_t *const one = field<uint8_t *>(of<void *>(0x5bffe0, piece()), 0x110) + which * 0x30;
        if (tell<uint8_t>(0x5dbbf0, of<void *>(0x5bffe0, piece()), along, field(one, 4), field(one, 0x10))) break;
    }
    const auto here = [&] { return tell<uint8_t *>(0x531730, stops(), stop); };
    if (!here()) return false;
    uint32_t x, y, z;
    tell(0x847480, here() + 0x40, &x, &y, &z);
    const auto its = [&](uint32_t place) { return field(kept_part<0x130b5c8>(piece() + 0x98), place); };
    return its(0xa0) == x && its(0xa8) == z && its(0xa4) == y;
}

// ---- two brought together ------------------------------------------------------------------------------------------------------
void *__fastcall two_brought_together(void *where, uint8_t *first, uint8_t *second) {
    g_repeats_m++;
    enum : uint32_t { GROUP = 0x13cea88 };
    field(first, 0xc8) = 0, field(second, 0xc8) = 0;
    uint8_t *const group = kept_part<GROUP>(first + 0xb0);
    tell(0xb53f10, group, of(0xb537d0, second));
    uint8_t *made = (uint8_t *)memory(0xd0);
    if (made) made = tell<uint8_t *>(0xb543d0, made, 0u, 0u, 0u);
    kept_anew(made + 0x40, 0xf29584, where, 0x44e540);
    kept_anew(made + 0x5c, 0xf992f0, first, 0xb36950);
    kept_anew(made + 0x78, 0xf992f0, second, 0xb36950);
    tell(0xb54970, first, made), tell(0xb54970, second, made);
    kept_anew(made + 0xac, 0xf9a9a0, kept_part<GROUP>(second + 0xb0), 0xb53610);
    return made;
}

// ---- an animal's visit to another, a step on -----------------------------------------------------------------------------------
void __thiscall visit_step(uint8_t *self, uint32_t how_long) {
    g_repeats_m++;
    enum { AWAY = 1, COMES = 4, WAITS = 8, HOST_LEAVES = 0xa, GUEST_LEAVES = 0xb };
    const auto place = [self] { return kept_part<0x13ce968>(self + 0x80); };
    const auto other = [self] { return kept_part<0x13ce834>(self + 0x9c); };
    const auto animal = [self] { return of<void *>(0xb7a5a0, self); };
    uint32_t &state = field(self, 0x78);
    const auto leaves = [self] { tell(0xb7aad0, self, 0u); };
    uint8_t &is_over = self[0xed];
    const uint8_t &is_guest = self[0xe0];
    if (!is_over) {
        if (!place() || !other() || place()[0x1f4] || !of<uint8_t>(0xb45520, place())) {   // (nowhere to be, or nobody there)
            is_over = 1;
            if (!of<uint8_t>(0xb35710, animal())) return leaves();
            if (is_guest) state = GUEST_LEAVES;
            else if (state == AWAY) return leaves();
            else state = HOST_LEAVES;
        }
        if (state == COMES || state == WAITS) {   // still where it was to stand?
            const uint8_t *const at_it = of<const uint8_t *>(0xb448b0, animal());
            float stands[4];
            for (uint32_t i = 0; i < 3; i++) stands[i] = field<float>((void *)at_it, 0x30 + i * 4);
            if (!((uint8_t(__fastcall *)(const float *, const void *, float))0xb47a90)(stands, self + 0xd0, 0.1f)) {
                is_over = 1;
                if (!of<uint8_t>(0xb35710, animal())) return leaves();
                state = is_guest ? GUEST_LEAVES : HOST_LEAVES;
                field(other(), 0x78) = is_guest ? HOST_LEAVES : GUEST_LEAVES;
            }
        }
    }
    static const uint32_t STEPS[] = {0, 0xb1f980, 0xb1f920, 0, 0xb1f9d0, 0xb1fa50, 0xb1fe20, 0xb21de0, 0xb21ea0, 0xb1faf0, 0xb1fa80, 0xb1fab0, 0, 0xb21b90, 0xb1fd30, 0xb21d30, 0xb1fe80};
    if (state >= sizeof STEPS / sizeof *STEPS) return;
    if (const uint32_t step = STEPS[state]) tell(step, self, how_long);
    else leaves();
}

// ---- a place for a seat --------------------------------------------------------------------------------------------------------
void __thiscall seat_place(uint8_t *self, uint32_t *to, int32_t which) {
    g_repeats_m++;
    const auto about = [self] { return kept_part<0x130b5c8>(kept_part<0x130bbec>(self + 0x3b0) + 0x98); };
    uint32_t bones;
    if (which < field<int32_t>(self, 0x370)) bones = 0x36c;
    else {
        which -= field<int32_t>(self, 0x370);
        bones = 0x374;
        if (which >= field<int32_t>(self, 0x378)) {
            char words[0x400];
            {
                Text name;
                Block *const its_name = ((Block * (__fastcall *)(Block *, uint32_t))0xbdb590)(&name.block, field(about(), 0x9c));
                print(words, "%s seat/inspection point %d", letters_of(*its_name), which);
            }
            broken("Attempt to access missing seat/inspection point", words);
            return;
        }
    }
    void *const shape = field<uint8_t *>(about(), 0x84) + 8;
    uint32_t room[16];
    const uint32_t *const from = ask<const uint32_t *>(shape, 8, (uint32_t *)room, field<uint32_t *>(self, bones)[which]);
    for (uint32_t i = 0; i < 16; i++) to[i] = from[i];
}

// ---- a stall put down ----------------------------------------------------------------------------------------------------------
void __fastcall stall_placed(uint8_t *self) {
    g_repeats_m++;
    enum : uint32_t { MAP = 0x12f4e4c };
    const auto stall = [self] { return kept_part<0x130bbec>(self + 0x1f0); };
    const auto queues = [] { return singleton<void *>(0x47dbd0); };
    const auto facing = [=] { return ask(stall() + 0x40, 0x24); };
    if (!stall()) return;
    int32_t &before = field<int32_t>(self, 0x23c);
    if (before >= 0) {
        tell(0x4cde30, at<void *>(MAP), before);
        before = -1;
    }
    {
        void *const map = at<void *>(MAP);
        const uint32_t x = field(stall(), 0x64), y = field(stall(), 0x68), z = field(stall(), 0x6c);
        before = tell<int32_t>(0x4d0cb0, map, 4u, x, y, z, (facing() + 1) & 3, self);
    }
    struct Area { uint32_t words[6]; } area;
    of(0x843900, &area);
    ask(stall() + 0x40, 0x1c, &area);
    uint32_t x = field(stall(), 0x64), y = field(stall(), 0x68);
    switch (facing()) {   // what is in front of it
    case 0: y--; break;
    case 1: x--; break;
    case 2: y++; break;
    case 3: x++; break;
    }
    uint32_t &queue = field(self, 0x240);
    tell(0x734360, queues(), queue);
    void *const about = kept_part<0x130b5c8>(stall() + 0x98);
    Area given;
    tell(0x8439b0, &given, &area);
    queue = tell(0x735d20, queues(), given, x, y, about, ~0u, 0u);
    tell(0x7359a0, queues(), queue, x, y);
}

// ---- one attached instead of another -------------------------------------------------------------------------------------------
void __thiscall attached_anew(uint8_t *self, void *what, uint32_t a, uint32_t b, uint32_t c) {
    g_repeats_m++;
    uint8_t *const reference = self + 0x100;
    const auto part = [=] { return kept_part<0x13ce94c>(reference + 4); };
    if (part()) {
        of(0xb33390, part());
        refers_to_nothing(reference);
    }
    kept_anew(reference, 0xf96b08, what, 0xb368d0);
    if (!part()) return;
    tell(0xb33d10, part(), 1u);
    Block const none = wide_text("");
    tell(0xb42f50, self, field(part(), 0x54), a, b, c, none, 1u);
}

// ---- a coaster's train moved on ------------------------------------------------------------------------------------------------
void __thiscall moves_on(uint8_t *self, uint32_t) {
    g_repeats_m++;
    enum { MOVES, HAS_MOVED };
    const auto track = [self] { return kept_part<0x130bbec>(self + 0x3b0); };
    const auto now_at = [=](void *place) {
        void *const kind = field<void *>(kept_part<0x130b5c8>(track() + 0x98), 0x84);
        tell(0x869950, kind, *field<void **>(self, 0x38c), place);
        *field<void **>(self, 0x38c) = place;
    };
    const auto anew = [self] { return tell<void *>(0x4afef0, self, 0u); };
    uint32_t &state = field(self, 0x3e0);
    if (state == HAS_MOVED) {
        now_at(anew());
        state = MOVES;
        return;
    }
    if (state != MOVES) return;
    for (Node *node = field<Node *>(self, 0xcc); node->next; node = node->next) {
        uint8_t *const pieces = of<uint8_t *>(0x846ae0, track() + 0x40);
        const int32_t which = of<int32_t>(0x4ab750, self);
        const uint32_t *const piece = field<uint32_t *>(pieces, 0xb4) + which * 3;
        void *const one = (void *)node->value;
        const uint32_t its = field(one, 0xbc);
        if (its == piece[1] || its == piece[2]) ask(one, 0x44);
    }
    if (field<int32_t>(self, 0x3dc) >= field<int32_t>(self, 0x3e4)) {
        tell(0x4ace60, self, 0u);
        now_at(anew());
        return;
    }
    of(0x846ae0, track() + 0x40);
    now_at((void *)(uintptr_t)(of(0x4ab750, self) + 4));
    state = HAS_MOVED;
    field(self, 0x3dc)++;
}

// ---- let go --------------------------------------------------------------------------------------------------------------------
void __fastcall big_tool_gone(uint8_t *self) {
    g_repeats_m++;
    enum : uint32_t { SHOWN = 0x12f50b0, KEEPER = 0x12f523c };
    field(self, 0) = 0xf376c0, field(self, 4) = 0xf376bc, field(self, 0x160) = 0xf376b0;
    const auto picture_gone = [self](uint32_t place) {
        void *const picture = field<void *>(self, place);
        if (!picture) return;
        of(0x86a0d0, picture);
        freed(picture);
    };
    picture_gone(0x418);
    if (void *const helper = field<void *>(self, 0x404)) ask(helper, 0x14, 1u);
    for (int32_t i = 0; i < field<int32_t>(self, 0x314); i++) of(0x512840, field<uint8_t *>(self, 0x310) + i * 0x1c);
    for (uint32_t i = 0; i < 4; i++) picture_gone(0x438 + i * 0x90);
    for (uint32_t i = 0; i < 2; i++) picture_gone(0x674 + i * 0x50);
    if (at(SHOWN) == field(self, 0x428)) at(SHOWN) = 0;
    for (int32_t i = 0; i < field<int32_t>(self, 0x960); i++) ended(kept_part<0x13417cc>(field<uint8_t *>(self, 0x95c) + i * 0x28 + 8));
    const auto marks_gone = [self] { array_gone(self, 0x95c, 0x28, 0x513620); };
    marks_gone();
    field(self, 0x960) = 0;
    if (void *const list = field<void *>(self, 0x428)) {
        array_gone(list, 8, 0x10, 0x5106c0);
        freed(list);
    }
    if (self[0x2c] & 1) {
        if (!at(KEEPER))
            if (void *const room = memory(0xf0)) tell(0x54bc30, room, 0u, 0u, 0u);
        tell(0x54c410, at<void *>(KEEPER), self);
        of(0x5113f0, self);
        for (const uint32_t list : (const uint32_t[]){0x944, 0x94c, 0x954}) tell(0x50e630, self, self + list);
        field(self, 0x39c) &= ~0x80u;
    }
    room_gone(self, 0x964);
    marks_gone();
    for (const uint32_t room : (const uint32_t[]){0x954, 0x94c, 0x944, 0x938, 0x930, 0x928, 0x91c, 0x914, 0x90c}) room_gone(self, room);
    reference_gone(self + 0x8ec);
    array_gone(self, 0x8c4, 0x14, 0x50ee20);
    room_gone(self, 0x8b8), room_gone(self, 0x8ac);
    reference_gone(self + 0x890);
    room_gone(self, 0x7b8), room_gone(self, 0x7b0);
    array_gone(self, 0x310, 0x1c, 0x510770);
    reference_gone(self + 0x2e4), reference_gone(self + 0x2c8), reference_gone(self + 0x168);
    of(0x506820, self);
}
void __fastcall one_of_two_gone(uint8_t *self) {
    g_repeats_m++;
    static const struct { uint32_t place, table; } TABLES[] = {{0, 0xf87dac}, {4, 0xf87da8}, {0x40, 0xf87d8c}, {0x48, 0xf87d80}};
    for (const auto &one : TABLES) field(self, one.place) = one.table;
    if (self[0x2c] & 1) {
        --at(0x1342688);
        if (self[0x14c]) of(0xa158d0, self);
        const auto before = [self] { return kept_part<0x134269c>(self + 0x114); };
        const auto after = [self] { return kept_part<0x134269c>(self + 0x130); };
        const auto instead = [](auto of_whom, uint32_t place, auto whom) {   // (its neighbours made each other's)
            uint32_t reference[7];
            tell(0xa15390, (uint32_t *)reference, whom());
            tell(0xa14b70, of_whom() + place, (uint32_t *)reference);
            of(0x40f730, reference);
        };
        if (after()) instead(after, 0x110, before);
        if (before()) instead(before, 0x12c, after);
        if (field<int32_t>(self, 0x170) >= 0) tell(0x964b80, at<void *>(0x133b4cc), field(self, 0x170));
    }
    room_gone(self, 0x164);
    of(0x40f730, self + 0x12c), of(0x40f730, self + 0x110);
    of(0xa19d10, self);
}
void __fastcall two_lists_gone(uint8_t *self) {
    g_repeats_m++;
    field(self, 0) = 0xf2a83c, field(self, 4) = 0xf2a838, field(self, 0x40) = 0xf2a830;
    tell(0x460de0, at<void *>(0x1106e38), 0u);
    const auto list_gone = [self](uint32_t list) { array_gone(self, list, 0x1c, 0x4603b0); };
    for (const uint32_t list : (const uint32_t[]){0x48, 0x50}) {
        for (int32_t i = 0; i < field<int32_t>(self, list + 4); i++) {
            uint8_t *const reference = field<uint8_t *>(self, list) + i * 0x1c;
            ended(kept_part<0x1106e4c>(reference + 4));
            refers_to_nothing(reference);
        }
        list_gone(list);
        field(self, list + 4) = 0;
    }
    list_gone(0x50), list_gone(0x48);
    of(0xcd2b50, self + 0x40);
    of(0x800940, self);
}
void __fastcall many_parts_gone(uint8_t *self) {
    g_repeats_m++;
    static const struct { uint32_t place, table; } TABLES[] = {{0, 0xf619d8}, {4, 0xf619c4}, {0xd4, 0xf619c0}, {0xe4, 0xf619b8}};
    for (const auto &one : TABLES) field(self, one.place) = one.table;
    for (const uint32_t which : (const uint32_t[]){0xf0, 0xf8, 0x100, 0x128, 0x12c, 0x130, 0x11c, 0x120, 0x124, 0x10c, 0x110, 0x114, 0x118, 0x134, 0x13c, 0x144, 0x108, 0x104, 0xf4, 0xfc, 0x140, 0x138, 0x354})
        ended(field<void *>(self, which));
    enum { PAGES = 5, ON_A_PAGE = 25 };
    for (uint32_t page = 0; page < PAGES; page++) {
        for (uint32_t i = 0; i < ON_A_PAGE; i++) ended(field<void *>(self, 0x14c + (page * ON_A_PAGE + i) * 4));
        ended(field<void *>(self, 0x340 + page * 4));
    }
    of(0xcd2b50, self + 0xe4);
    of(0x440ed0, self + 0xd4);
    of(0x6b0ea0, self);
}
void __fastcall grid_window_gone(uint8_t *self) {
    g_repeats_m++;
    static const struct { uint32_t place, table; } TABLES[] = {{0, 0xf823ec}, {4, 0xf823e8}, {0xc, 0xf823d8}, {0x10, 0xf823d0}, {0x14, 0xf823a4}};
    for (const auto &one : TABLES) field(self, one.place) = one.table;
    for (const uint32_t which : (const uint32_t[]){0x34, 0x50}) {
        uint8_t *const reference = self + which;
        const auto part = [=] { return kept_part<0x1310f90>(reference + 4); };
        if (!part()) continue;
        of(0x880f60, part());
        refers_to_nothing(reference);
    }
    at<uint8_t *>(0x1103b6c)[0x66a] = 0;
    const auto part_gone = [self](uint32_t which) {
        ended(field<void *>(self, which));
        field(self, which) = 0;
    };
    part_gone(0xf4), part_gone(0x148), part_gone(0x94), part_gone(0x98);
    if (void *const picture = field<void *>(self, 0x90)) {
        of(0x6af760, picture);
        freed(picture);
    }
    field(self, 0x90) = 0;
    for (const uint32_t which : (const uint32_t[]){0x8c, 0x1a8, 0x19c, 0x1a0, 0x1a4, 0x1ac}) part_gone(which);
    at(0x13413ec) = 0;
    for (Node *node = at<Node *>(0x10f0d70); node->next; node = node->next) of(0x6a1e20, (void *)node->value);
    for (const uint32_t list : (const uint32_t[]){0x14c, 0xf8, 0x9c}) of(0x63ab90, self + list);
    for (const uint32_t reference : (const uint32_t[]){0x70, 0x50, 0x34}) of(0x40f730, self + reference);
    of(0x6b0150, self + 0x14);
    of(0x63d010, self + 4);
    field(self, 0) = 0xf2694c;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9b6980[] = {0x6a, 0xff, 0x68, 0x98, 0x26, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::KindsListed", 0x9b6980, first_0x9b6980, (&kinds_listed), &g_repeats_m);
static const uint8_t first_0x568350[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x33, 0xc0, 0x57, 0x8b, 0xf1, 0x89, 0x44, 0x24};
REWRITE("RepeatsM::StopsPassed", 0x568350, first_0x568350, (&stops_passed), &g_repeats_m);
static const uint8_t first_0xa51f80[] = {0x6a, 0xff, 0x68, 0x2a, 0x13, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::ScenarioFile", 0xa51f80, first_0xa51f80, (&scenario_file), &g_repeats_m);
static const uint8_t first_0x59b230[] = {0x6a, 0xff, 0x68, 0x25, 0x23, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::SectionOrMessage", 0x59b230, first_0x59b230, (&section_or_message), &g_repeats_m);
static const uint8_t first_0x5230f0[] = {0x6a, 0xff, 0x68, 0x87, 0xab, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::BigToolGone", 0x5230f0, first_0x5230f0, (&big_tool_gone), &g_repeats_m);
static const uint8_t first_0x77e1c0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x4c, 0x24, 0x18, 0x33, 0xdb, 0x89};
REWRITE("RepeatsM::HowManyWant", 0x77e1c0, first_0x77e1c0, (&how_many_want), &g_repeats_m);
static const uint8_t first_0x672990[] = {0x6a, 0xff, 0x68, 0xe8, 0x84, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::TreeLines", 0x672990, first_0x672990, (&tree_lines), &g_repeats_m);
static const uint8_t first_0x9c5850[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xf0, 0x3e, 0xe7, 0x00, 0x50};
REWRITE("RepeatsM::KeptOrFound", 0x9c5850, first_0x9c5850, (&kept_or_found), &g_repeats_m);
static const uint8_t first_0xa16bf0[] = {0x6a, 0xff, 0x68, 0x02, 0xa0, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::OneOfTwoGone", 0xa16bf0, first_0xa16bf0, (&one_of_two_gone), &g_repeats_m);
static const uint8_t first_0x4624a0[] = {0x6a, 0xff, 0x68, 0xf5, 0xbc, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::TwoListsGone", 0x4624a0, first_0x4624a0, (&two_lists_gone), &g_repeats_m);
static const uint8_t first_0x6b9c10[] = {0x6a, 0xff, 0x68, 0xda, 0xf5, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::ManyPartsGone", 0x6b9c10, first_0x6b9c10, (&many_parts_gone), &g_repeats_m);
static const uint8_t first_0x5eba30[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x18, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsM::SameAsStop", 0x5eba30, first_0x5eba30, (&same_as_stop), &g_repeats_m);
static const uint8_t first_0xb552a0[] = {0x6a, 0xff, 0x68, 0xab, 0x62, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::TwoBroughtTogether", 0xb552a0, first_0xb552a0, (&two_brought_together), &g_repeats_m);
static const uint8_t first_0xb23050[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8a, 0x86};
REWRITE("RepeatsM::VisitStep", 0xb23050, first_0xb23050, (&visit_step), &g_repeats_m);
static const uint8_t first_0x4ac5a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3d, 0x14, 0xe1, 0x00, 0x64};
REWRITE("RepeatsM::SeatPlace", 0x4ac5a0, first_0x4ac5a0, (&seat_place), &g_repeats_m);
static const uint8_t first_0x592da0[] = {0x83, 0xec, 0x20, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x04, 0x02, 0x00, 0x00};
REWRITE("RepeatsM::StallPlaced", 0x592da0, first_0x592da0, (&stall_placed), &g_repeats_m);
static const uint8_t first_0xb437b0[] = {0x6a, 0xff, 0x68, 0xfb, 0x46, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::AttachedAnew", 0xb437b0, first_0xb437b0, (&attached_anew), &g_repeats_m);
static const uint8_t first_0x9a6ac0[] = {0x6a, 0xff, 0x68, 0xf1, 0x0c, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsM::GridWindowGone", 0x9a6ac0, first_0x9a6ac0, (&grid_window_gone), &g_repeats_m);
static const uint8_t first_0x4b1ec0[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xe0, 0x03, 0x00, 0x00, 0x83, 0xe8, 0x00};
REWRITE("RepeatsM::MovesOn", 0x4b1ec0, first_0x4b1ec0, (&moves_on), &g_repeats_m);
