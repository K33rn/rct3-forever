// Fifty-nine more functions that ask what a thing refers to: windows filled in and buttons shown, rides and lines begun and copied, texts with their
// marks replaced, what animals and people are shown doing, the parts of a frame timed.
#include "referred.h"

namespace {

volatile long g_repeats_zzzy;

enum : uint32_t { POOLS = 0x13cdfe4, WATER = 0x13ce3d8, CARRIES = 0x130694c, IS_HIDDEN = 0x400000, CAR_DESIGN = 0x12f5338, SHADERS = 0x13d0e04 };

Reference &one_of(void *self, uint32_t offset, int32_t i) { return in<Reference *>(self, offset)[i]; }
void *room_with_nothing(uint32_t size, uint32_t maker) {   // a thing made with nothing to start from
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, 0u, 0u, 0u) : nullptr;
}
void put_in(Block &in, const Block &place, const Block &what) { ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&in, &place, &what); }
void copied_with(Text &to, const Block &from, const Block &place, const Block &what) {
    ((void(__fastcall *)(Block *, const Block *, const Block *, const Block *))0xcd25c0)(&to.block, &from, &place, &what);
}
void joined_to(Text &to, const uint16_t *first, const Block &second) { ((void(__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(&to.block, first, &second); }
void refers_to(uint8_t *reference, void *thing) {   // (to something else from here on)
    forget(reference);
    refer(reference, of<uint8_t *>(0x805700, thing));
}
struct Told { uint32_t words[7]; };   // (a reference given for good)
struct Wide : Text { explicit Wide(const Block &bytes) { tell(0xbcfef0, &block, &bytes); } };   // a text in bytes as any other
struct Number : Text { explicit Number(int32_t number) { numbered(&block, number); } };
void hidden(void *button, bool is) {
    uint32_t &flags = in(button, 0x94);
    if (is) flags |= IS_HIDDEN;
    else flags &= ~IS_HIDDEN;
}
void copied(void *to, void *from, uint32_t first, uint32_t last) {   // (the words at the same places)
    for (uint32_t i = first; i <= last; i += 4) in(to, i) = in(from, i);
}
void nothing_at(void *self, uint32_t first, uint32_t last) {
    for (uint32_t i = first; i <= last; i += 4) in(self, i) = 0;
}
uint8_t *the_calendar() {
    uint8_t *const its = at<uint8_t *>(0x1306194);
    return its ? its : singleton<uint8_t *>(0x708520);
}
int32_t asked_whole(void *thing, uint32_t slot) { return whole(ask<Exact>(thing, slot)); }

struct FileStream {   // what is in one of the game's files, or in none
    uint32_t words[14];
    ~FileStream() { of(0xbd99e0, this); }
};
struct TextFound {   // a reference to one of the game's texts, however it was found
    uint32_t words[16];
    ~TextFound() { of(0xbd1880, this); }
};

// ---- 0x69b690 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall window_opened(uint8_t *self) {
    g_repeats_zzzy++;
    if (!in(self, 0x14) || !at(0x10edbb0)) return;
    {
        const Text end(wide_text(")")), start(wide_text("SetOpenStatus("));
        Text said, whole;   // (nothing is done with it)
        joined(*joined(start.block, &said.block, "true"), &whole.block, end.block);
    }
    const uint32_t is_there = at(0x10edbb0) != 0;
    ((int(__stdcall *)(uint32_t, uint32_t))0xbb259c)(in(self, 0x14), is_there);
}

// ---- 0xb8a850 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall group_wanted(uint8_t *self, uint8_t is_told) {
    g_repeats_zzzy++;
    enum : uint32_t { ITS_GROUP = 0x13064a0 };
    self[0x70] = 1;
    void *group = other<ITS_GROUP>(self, 0x190);
    if (!group) {
        group = of<void *>(0xb851b0, self);
        kept_anew(self + 0x190, 0xf9c1c4, group, 0xb872f0);
    }
    if (!is_told || !group) return;
    tell(0x741a30, group, self);
    of(0x73ba10, group);
}

// ---- 0x5a90e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall ride_rated(uint8_t *self) {   // by how much its design says each thing about it counts, in thirty-seconds
    g_repeats_zzzy++;
    const int32_t known = of<int32_t>(0x4bf190, self);
    const float twice = in<float>(self, 0x6c0) < 0.9f ? 2.0f : 1.0f;
    if (!in(self, 0x66c)) return known;
    enum : uint32_t { WEIGHTS = 0x6f4 };
    const auto weight = [self](uint32_t offset) { return in<int32_t>(in<void *>(self, WEIGHTS), offset); };
    const int32_t trains = of<int32_t>(0x59c8a0, other<RIDE>(self, 0x360)) * weight(0xac);
    const int32_t slows = whole((Exact)in<float>(self, 0x5dc) * -0.001f) * weight(0x94);
    const int32_t sum = in<int32_t>(self, 0x668) * weight(0xa0) - slows + in<int32_t>(self, 0x664) * weight(0x9c) + in<int32_t>(self, 0x660) * weight(0x98) +
                        in<int32_t>(self, 0x5fc) * weight(0x90);
    const int32_t costs = weight(0xa8) * in<int32_t>(self, 0x3d8);
    return known + whole(((Exact)trains + sum) + (Exact)in<int32_t>(self, 0x6b0) * weight(0xa4) * twice + costs) / 32;
}

// ---- 0x789ca0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall name_numbered(uint8_t *self) {
    g_repeats_zzzy++;
    const Number number(in<int32_t>(self, 0xdc));
    const Text gap(wide_text("  "));
    Text start, whole;
    const Block &says = *joined(*joined(in<Block>(self, 0xd8), &start.block, gap.block), &whole.block, number.block);
    text_shared(in<Block>(in<void *>(self, 0xec), 0x114), says);
}

// ---- 0x7a6790 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall plays_about(uint8_t *self, float time) {   // one of five things it does, step by step
    g_repeats_zzzy++;
    enum : uint32_t { STOPS = 0x13c, NOTHING = 0, PLAYS = 0xf, BEGINS = 0, NEXT = 1, WAITS = 2, LISTS = 0x10efc20, LENGTHS = 0xfc35d8, GAMES = 5 };
    uint32_t &state = in(self, 0x190), &step = in(self, 0x194), &now = in(self, 0xb8);
    float &left = in<float>(self, 0x534);
    int32_t &which = in<int32_t>(self, 0x53c), &at_step = in<int32_t>(self, 0x540);
    const auto shown = [self, &now](uint32_t what) {
        now = what;
        in(self, 0xbc) = 0;
    };
    if (state == PLAYS && step == BEGINS) {
        ask(self, STOPS);
        shown(in(self, 0x318));
        step = NEXT;
        const int32_t any = singleton<int32_t>(0x4751e0);
        at_step = 0;
        which = any % (int32_t)GAMES;
    }
    const auto list = [&which] { return at<int32_t *>(LISTS + which * 4); };   // (how many, and they)
    if (state == PLAYS && step == NEXT) {
        shown(list()[at_step + 1]);
        left = at<float>(LENGTHS + now * 4);
        step = WAITS;
        at_step++;
    }
    if (state == PLAYS && step == WAITS) {
        const Exact then = (Exact)left - time;
        left = (float)then;
        if (then < 0) {
            if (at_step < *list()) step = NEXT;
            else {
                left = 0;
                state = NOTHING;
            }
        }
    }
    if (state != NOTHING) return;
    in(self, 0x1a4) = 0;
    ask(self, STOPS);
    shown(in(self, 0x318));
}

// ---- 0x42b850 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall time_said(uint8_t *self, Block *to) {
    g_repeats_zzzy++;
    Text says(wide_or_none(in<const uint16_t *>(in<void *>(self, 0x74), 8))), time;
    of(0x442c60, &time, in(self, 0x70));
    {
        const Text mark(wide_text("%T%"));
        put_in(says.block, mark.block, time.block);
    }
    *to = says.shared();
    return to;
}

// ---- 0x6e7190 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { SO_FAR = 0x68, SAID_OTHERWISE = 0x6d6ca0 };
void current_begun(Text &says, const char *form) {   // a space, and the game's own words
    const Text space(wide_text(" "));
    const GameTextRef its(form);
    joined_to(says, its.chars, space.block);
}
Block *__thiscall visitors_said(uint8_t *self, Block *to, int32_t which) {
    g_repeats_zzzy++;
    if (which) return tell(SAID_OTHERWISE, self, to, which - 1), to;
    Text says;
    current_begun(says, "EnclosureVisitorsCondition_Current");
    {
        const Text mark(wide_text("#"));
        const Number many(asked_whole(self, SO_FAR));
        put_in(says.block, mark.block, many.block);
    }
    *to = says.shared();
    return to;
}

// ---- 0x6e28c0 ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall animals_said(uint8_t *self, Block *to, int32_t which) {
    g_repeats_zzzy++;
    if (which == 1) {
        const GameTextRef its(in(self, 0x90) ? "NumAnimalsOfSpeciesCondition_CountBoughtBredAnimals" : "NumAnimalsOfSpeciesCondition_CountBredAnimals");
        *to = words_of(its);
        return to;
    }
    if (which) return tell(SAID_OTHERWISE, self, to, which - 2), to;
    Text says;
    current_begun(says, "NumAnimalsOfSpeciesCondition_Current");
    {
        char digits[0x20];
        print(digits, "%d", asked_whole(self, SO_FAR));
        const Text many(wide_text(digits)), mark(wide_text("#"));
        put_in(says.block, mark.block, many.block);
    }
    *to = says.shared();
    return to;
}

// ---- 0x7fc8e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void files_held() { singleton(0xbdadc0); }
void files_let_go() { singleton(0xbd9fa0); }
uint8_t __fastcall file_begun(uint8_t *self) {   // whether what its name without the ending is can be read
    g_repeats_zzzy++;
    enum : uint32_t { FILES = 0x1342788, ENDING = 4 };
    Text name;
    const Block &its = in<Block>(self, 8);
    part_of_text(its, &name.block, 0, its->length - ENDING);
    FileStream reader;
    of(0xbdbd90, &reader);
    const auto reads = [&reader](const void *stream) { tell(0xbd9d20, tell<void *>(0xbdbe60, &reader, 0u), stream); };
    files_held();
    {
        FileStream stream;
        reads(tell<void *>(0x495bf0, at<void *>(FILES), &stream));
    }
    files_let_go();
    uint8_t is;
    {
        const Bytes path(name.block);
        TextFound found;
        is = tell<uint8_t>(0xbd1420, tell<void *>(0x7fcaa0, &found, &path, &reader, 1u), 0u);
    }
    files_held();
    {
        FileStream none;
        reads(of<void *>(0xbd9ad0, &none));
    }
    files_let_go();
    return is;
}

// ---- 0x70f680 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall key_shown(uint8_t *self, int32_t which, uint32_t how) {   // a button that says which key does something: its own, its other or its third
    g_repeats_zzzy++;
    enum : uint32_t { KEYS = 0x10ef66c, FIRST = 0, SECOND = 1, THIRD = 2 };
    void *const button = in<void *>(self, 0x258 + which * 4), *const key = (void *)(uintptr_t)(KEYS + which * 4);
    const auto says = [&](uint32_t found_by) {
        TextFound its;
        tell(0x67b4b0, button, tell<void *>(found_by, key, &its), 0u);
    };
    const auto is_any = [key](uint32_t found_by) {
        TextFound its;
        return tell<uint8_t>(0xbd1420, tell<void *>(found_by, key, &its), 0u) != 0;
    };
    const auto lit = [button](uint32_t is) { tell(0x67a7a0, button, is); };
    if (how == FIRST) {
        says(0x4f06b0);
        hidden(button, false);
        lit(1);
    } else if (how == SECOND) {
        const bool is = is_any(0x4f07f0);
        if (is) says(0x4f07f0);
        hidden(button, !is);
        lit(is);
    } else if (how == THIRD) {
        const bool is = is_any(0x4f0930);
        if (is) says(0x4f0930);
        lit(is);
        hidden(button, true);
    }
}

// ---- 0x82af50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall placed_on(uint8_t *self, void *what) {
    g_repeats_zzzy++;
    enum : uint32_t { STANDS_ON = 0x1103b60 };
    Reference &its = reference(self, 0x148);
    its.let_go();
    if (part_in(what, STANDS_ON)) refers_to((uint8_t *)&its, what);
}

// ---- 0x925540 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall water_told(uint8_t *self, void *who, uint32_t what) {
    g_repeats_zzzy++;
    enum : uint32_t { LOOKS = 0xd32435, MOVES = 0x16cbbe9, COMES = 4, GOES = 8, SHAPE = 0x133a158 };
    if (who != in<void *>(self, 0x34)) return;
    const auto all = [] { return singleton(0x624440); };
    const uint32_t kind = in(who, 0x20);
    if (kind == LOOKS) {
        if (what == GOES) reference(self, 0x38).let_go();
        else if (what == COMES && other<SHAPE>(self, 0x38)) {
            of(0x9260b0, all());
            of(0x9251d0, self + 0x38);
            of(0x928770, all());
        }
    } else if (kind == MOVES) {
        void *const its = all();
        if (what != COMES) return;
        uint8_t *const from = self + 0x14, *const to = self + 0x24;
        uint32_t unknown;
        in(self, 4) = tell(0x925bc0, its, from, &unknown);
        const uint32_t end = tell(0x925bc0, its, to, &unknown);
        in(self, 8) = end;
        tell(0x929420, its, in(self, 4), end, from, to, 1u);
    }
}

// ---- 0xa2c660 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall name_without_number(uint8_t *self, Block *to, int32_t which) {
    g_repeats_zzzy++;
    const Text name(in<Block>(in<void **>(self, 0x20)[which], 0xb4));
    name.block->holders++;
    const Text nothing(wide_text("")), mark(wide_text(":cid"));
    ((void(__fastcall *)(Block *, const Text *, const Text *, const Text *))0xcd25c0)(to, &name, &mark, &nothing);
    return to;
}

// ---- 0x70b750 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall more_keys_shown(uint8_t *self, uint32_t) {   // while a key is held, the other buttons
    g_repeats_zzzy++;
    enum : uint32_t { HELD = 0x20, SHOWS = 0x6afc20, HIDES = 0x6b0990, CHANGED = 0xfc };
    const uint8_t was = self[0x14c];
    const auto each = [self](uint32_t does, auto... which) { (of(does, in<void *>(self, which)), ...); };
    if (tell<uint8_t>(0x43ffb0, singleton(0x440fd0), (uint32_t)HELD)) {
        each(HIDES, 0x120, 0x124);
        each(SHOWS, 0x130, 0x12c, 0x128, 0x138, 0x13c, 0x134);
        self[0x14c] = 1;
    } else {
        each(HIDES, 0x128, 0x12c, 0x130, 0x134, 0x138, 0x13c);
        each(SHOWS, 0x124, 0x120);
        self[0x14c] = 0;
    }
    if (self[0x14c] == was || at<void *>(0x12f56d4) != in<void *>(self, 0x148)) return;
    tell(0x701f50, in<void *>(self, 0x148), 0u);
    ask(in<void *>(self, 0x148), CHANGED);
}

// ---- 0x68be70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall saved_thing_shown(uint8_t *self, const Block *path) {   // what a file says about itself, in the window that chooses one
    g_repeats_zzzy++;
    enum : uint32_t { DESCRIPTION = 0x12f7ecc, SAYS = 0x41bea0 };
    const auto window = [self](uint32_t offset) { return in<void *>(self, offset); };
    void *what;
    {
        const Text kind(made_by(0xbcfb10, "GUI2_DatDesc"));
        what = ((void *(__fastcall *)(const Block *, const Text *))0x803040)(path, &kind);
    }
    if (!what) {
        for (const uint32_t line : (const uint32_t[]){0xecu, 0xf0u, 0xf4u}) tell(0x4d7e70, window(line), "");
        return;
    }
    uint8_t *const its = part_in(what, DESCRIPTION);
    tell(SAYS, window(0xec), inside(its, 0x40));
    const auto says = [&](uint32_t line, uint32_t what_of) {
        Text words;
        void *const where = window(line);
        tell(SAYS, where, tell<const Block *>(what_of, its, &words));
    };
    says(0xf0, 0x63f310);
    says(0xf4, 0x63eed0);
    tell(0x63e310, window(0xd8), in(its, 0x5c));
    tell(0x68b6a0, window(0xdc), its + 0x64, path);
    const auto picture = [&] { return window(0xdc); };
    uint8_t *const chooser = in<uint8_t *>(self, 0xfc);
    if (chooser[0x2e4] || tell<uint8_t>(0x6857f0, picture(), in(chooser, 0x2e0)) || at<uint8_t>(0x1103ba0)) of(0x6b0990, window(0xd4));
    else {
        const float area[4] = {0, 0, (float)((Exact)in<float>(self, 0x84) - in<float>(self, 0x7c)), (float)((Exact)in<float>(self, 0x88) - in<float>(self, 0x80))};
        tell(0x6b1640, window(0xd4), 6u, self, area);
        of(0x6afc20, picture());
        in<void *>(window(0xd4), 0xd4) = picture();
    }
    deleted(what);
}

// ---- 0xb97250 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_told_about(uint8_t *self, uint8_t *animal) {
    g_repeats_zzzy++;
    enum : uint32_t { SAYS = 0x615d70 };
    const auto bar = [self](uint32_t shown_by, uint32_t kept_at, float is) {
        uint32_t colour;
        tell(0xb97150, &colour, is);
        in<float>(self, kept_at) = is;
        in(in<void *>(self, shown_by), 0x108) = colour;
    };
    bar(0xe4, 0xe8, in<float>(animal, 0xa0));
    bar(0xf0, 0xf4, kept(1.0f - (Exact)in<float>(animal, 0xa4)));
    tell(0x6a0040, inside(in<uint8_t *>(self, 0xfc), 0x104), in(animal, 0xb0));
    const auto says = [self](uint32_t line, int32_t number) {
        const Number words(number);
        tell(SAYS, in<void *>(self, line), &words);
    };
    says(0x100, whole(in<float>(animal, 0x58)) / 60);
    const int32_t children = of<int32_t>(0xba9350, animal);
    if (children == -1) tell(0x616260, in<void *>(self, 0x104), "");
    else says(0x104, children);
}

// ---- 0x7cafc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall does_with_hands_full(uint8_t *self, uint32_t *what) {   // what is shown for it: carrying something, or not
    g_repeats_zzzy++;
    enum : uint32_t { CARRIES_ONE = 0x800000, CARRIES_TWO = 0x1000000, STANDS = 9, WALKS = 0x2b, SITS = 0x3a, SITS_WITH = 0x46 };
    if (self[0xc7]) return;
    const uint32_t flags = in(self, 0x3ec);
    if (!(flags & CARRIES_ONE)) {
        if (*what == STANDS) *what = in(self, 0x11c);
        else if (*what == WALKS) *what = in(self, 0x318);
        else if (*what == SITS) *what = SITS_WITH;
        return;
    }
    switch (*what) {
    case 0: case 9: *what = STANDS; return;
    case 0x13: case 0x23: case 0x24: case 0x25: case 0x2b: *what = WALKS; return;
    case 0x3a: case 0x40: case 0x43: case 0x46: *what = SITS; return;
    }
    if (flags & CARRIES_TWO) of(0x7855e0, other<CARRIES>(self, 0x31c));
}

// ---- 0x92f510 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Point { float x, y; };
void __thiscall sleeper_corner(uint8_t *self, Point *to, uint8_t *piece, void *line, int32_t which, int32_t many, uint32_t is_second) {
    g_repeats_zzzy++;   // (turned over at every other piece of a kind)
    enum : uint32_t { DESIGN = 0x94, IS_SO = 0x8000, WAYS = 4 };
    tell(0x92e8b0, self, piece);
    int32_t alike = 0;
    const auto design = [](uint8_t *its) { return ask<uint8_t *>(its + 0x40, DESIGN); };
    const auto is_flat = [design](uint8_t *its) {
        const bool is_other_way = its[0x190];
        uint8_t *const all = design(its);
        return of<uint8_t>(0xbc4200, in<void *>(all, is_other_way ? 0xc : 8)) != 0;
    };
    while (piece) {
        piece = piece_after(piece);
        if (!piece || !(in(design(piece), 0x18) & IS_SO)) break;
        const bool is = is_flat(piece), was = is_flat(piece_before(piece));
        if (piece[0x190] != piece_before(piece)[0x190] || is != was) break;
        alike++;
        if (piece == of<uint8_t *>(0x5d4fd0, line)) break;
    }
    int32_t way = alike;
    if (((is_second != 0) - alike) % 2 == 0) way = alike < 3 ? alike + 1 : 0;
    const Point *const all = in<const Point *>(self, 0x58);
    const Point &same = all[which + many], &opposite = all[many - which - 1 + many];
    switch ((uint32_t)way) {
    case 0: *to = same; return;
    case 1: *to = {opposite.x, -opposite.y}; return;
    case 2: *to = {-same.x, -same.y}; return;
    case 3: *to = {-opposite.x, opposite.y}; return;
    }
    static_assert(WAYS == 4);
    *to = {0, 0};
}

// ---- 0xbae9d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Turned { uint32_t words[16]; };
void __thiscall seat_placed(uint8_t *self, Turned *to, int32_t which) {
    g_repeats_zzzy++;
    enum : uint32_t { BONE = 8 };
    struct Seat { int32_t car, bone; uint32_t unknown; };
    const auto seat = [&]() -> const Seat & { return in<Seat *>(self, 0x224)[in<int32_t *>(self, 0x22c)[which]]; };
    uint8_t *const bones = in<uint8_t *>(design_of(one_of(self, 0x1d4, seat().car).its<PLACED>()), 0x84) + 8;
    alignas(16) Turned room;
    *to = *ask<const Turned *>(bones, BONE, &room, seat().bone);
}

// ---- 0x59e330 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_copied(uint8_t *self, void *whose, uint8_t *from) {   // with a line for each of its lines
    g_repeats_zzzy++;
    kept_anew(self + 0x50, 0xf2cd3c, whose, 0x4b52d0);
    for (void *line = of<void *>(0x59b030, from); line; line = of<void *>(0x5d4970, line)) {
        uint8_t *const last = other<LINE>(self, 0x88);
        tell(0x5e2550, tell<void *>(0x59dc60, self, last), self, line);
    }
    copied(self, from, 0xa4, 0xac);
    self[0xb4] = from[0xb4];
    in(self, 0xb0) = in(from, 0xb0);
}

// ---- 0x533e20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_copied(uint8_t *self, uint8_t *from) {
    g_repeats_zzzy++;
    tell(0x4c1cd0, self, from);
    in(self, 0x224) = in(from, 0x224);
    copied(self, from, 0x280, 0x290);
    if (from[0x24c]) {
        const uint32_t c = in(from, 0x248), b = in(from, 0x244), a = in(from, 0x240);
        tell(0x501c80, self + 0x230, from + 0x230, a, b, c);
    }
    kept_anew(self + 0x204, 0xf38160, room_with_nothing(0x48, 0x55b870), 0x530fe0);
    uint8_t *const cars = other<CAR_DESIGN>(self, 0x204);
    tell(0x55bc70, cars, self, of(0x532f70, from));
}

// ---- 0xa89f30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall my_name_taken_out(uint8_t *self) {   // (a mark for it instead)
    g_repeats_zzzy++;
    const Text mark(wide_text("%ME%"));
    const Text me(wide_or_none(at<const uint16_t *>(0x12fdc8c)));
    put_in(in<Block>(self, 0x68), me.block, mark.block);
}

// ---- 0xab1450 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall pool_named(uint8_t *self, Block *to, uint32_t) {
    g_repeats_zzzy++;
    void *const pool = tell<void *>(0xaa0250, at<void *>(POOLS), in(self, 0x13c));
    if (!pool) {
        *to = wide_text("");
        return to;
    }
    Text more, line;
    const Block &rest = *tell<const Block *>(0xa8b8b0, pool, &more);
    joined(*joined(*of<const Block *>(0xa89bf0, pool), &line.block, "\n"), to, rest);
    return to;
}

// ---- 0x84afe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall display_followed(uint8_t *self, uint8_t *display, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint8_t is_so) {
    g_repeats_zzzy++;
    enum : uint32_t { BEGINS = 0x60 };
    kept_anew(self + 4, 0xf3815c, display, 0x532a80);
    const uint32_t all[] = {in(display, 0xcc), a, b, c, d, e};
    for (uint32_t i = 0; i < 6; i++) in(self, 0x20 + i * 4) = all[i];
    in(self, 0xa4) = ~0u;
    const uint32_t *const where = of<const uint32_t *>(0x87eec0, other<DISPLAY>(self, 4));
    for (uint32_t i = 0; i < 3; i++) in(self, 0x3c + i * 4) = where[i];
    copied(self + 0xc, self, 0x3c, 0x44);
    in(self, 0xb4) = in(self, 0xb8) = in(self, 0x90) = 0;
    self[0xbc] = 0;
    self[0xec] = is_so;
    ask(self, BEGINS);
}

// ---- 0xc002a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct KeyChange { uint32_t key; int8_t state; };
void __thiscall key_changed(uint8_t *self, const KeyChange *change) {
    g_repeats_zzzy++;
    enum : uint32_t { NAMES = 0x13d2a98, UP = 0x8000, AS_VIRTUAL = 1, TYPED = 0xc00280, KEYS_DOWN = 0x328 };
    struct Special { uint8_t from, to, is; };   // keys that are no letter, and the number of the first
    static const Special SPECIAL[] = {{0x0e, 0x0e, 0x00}, {0x0f, 0x0f, 0x1c}, {0x1c, 0x1c, 0x02}, {0x1d, 0x1d, 0x0c}, {0x2a, 0x2a, 0x0d}, {0x36, 0x36, 0x0d}, {0x38, 0x38, 0x0f},
                                      {0x3b, 0x44, 0x10}, {0x55, 0x56, 0x1a}, {0x6a, 0x6a, 0x02}, {0x6b, 0x6b, 0x0c}, {0x76, 0x76, 0x0f}, {0x78, 0x78, 0x08}, {0x79, 0x79, 0x03}, {0x7a, 0x7a, 0x0a},
                                      {0x7b, 0x7c, 0x05}, {0x7d, 0x7d, 0x09}, {0x7e, 0x7e, 0x04}, {0x7f, 0x7f, 0x0b}, {0x80, 0x80, 0x0e}, {0x81, 0x81, 0x01}};
    const uint32_t name = at(NAMES + change->key * 4);
    float *const pressed = in<float *>(self, 4);
    const bool is_down = change->state < 0;
    pressed[name] = is_down ? 1.0f : 0.0f;
    const uint32_t key = is_down ? change->key : change->key | UP;
    const uint32_t is = at<uint32_t(__stdcall *)(uint32_t, uint32_t, uint32_t)>(0xf2636c)(key & ~UP & 0xffff, AS_VIRTUAL, in(self, 0x324));
    uint8_t *const keys_down = self + KEYS_DOWN;
    keys_down[is] = (uint8_t)change->state;
    if (at<uint8_t>(0x10f2ec3) || !(in<float *>(self, 4)[name] > 0)) return;
    for (const Special &one : SPECIAL)
        if (name >= one.from && name <= one.to) return (void)tell(TYPED, self, 0x10000u + one.is + (name - one.from));
    uint32_t letters = 0;
    if (at<int(__stdcall *)(uint32_t, uint32_t, const uint8_t *, uint32_t *, uint32_t, uint32_t)>(0xf26368)(is, key, keys_down, &letters, 0, in(self, 0x324)) == 1)
        tell(TYPED, self, letters & 0xff);
}

// ---- 0x746590 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall said_line_begun(uint8_t *self, Block name, uint32_t a, uint32_t b, uint32_t c, uint8_t is_so) {   // (the name is its own)
    g_repeats_zzzy++;
    const Text given(name);
    Block &says = *(Block *)self;
    says = no_wide_text();
    in(self, 4) = a;
    in(self, 8) = b;
    in(self, 0xc) = c;
    self[0x10] = is_so;
    const auto found = [&given] {
        const Bytes its(given.block);
        const GameTextRef form((const Text &)its);
        return words_of(form);
    };
    Text words(found());
    {
        Text tidy;
        text_shared(words.block, *((const Block *(__fastcall *)(Text *, const Text *))0xcd27d0)(&tidy, &words));
    }
    text_shared(says, words.block);
    return self;
}

// ---- 0x9cb730 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall sound_copied(uint8_t *self) {
    g_repeats_zzzy++;
    enum : uint32_t { BEGINS = 0xc };
    uint8_t *const made = (uint8_t *)room_with_nothing(0x1c0, 0x9ca7c0);
    tell(0x9ca400, self, made);
    text_shared(in<Block>(made, 0x120), in<Block>(self, 0x120));
    copied(made, self, 0x124, 0x144);
    for (const uint32_t list : (const uint32_t[]){0x148u, 0x15cu, 0x170u, 0x184u}) tell(0x9c6f70, made + list, self + list);
    copied(made, self, 0x198, 0x1ac);
    TextFound found;
    {
        const Bytes name(in<Block>(self, 0x120));
        FileStream stream;
        tell(0x9868d0, &found, &name, tell<void *>(0x8fc950, singleton(0x477680), &stream), 1u);
    }
    in(made, 0x1b0) = found.words[2];
    made[0x1b5] = self[0x1b5];
    ask(made, BEGINS);
    return made;
}

// ---- 0x5cdb00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_begun(uint8_t *self, void *whose, void *kind, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint8_t is_other_way, uint32_t e, uint8_t f, uint32_t is_built) {
    g_repeats_zzzy++;
    void *const design = in<void *>(in<void *>(kind, 8), 4);
    in(self, 0x324) = e;
    kept_anew(self + 0x13c, 0xf3b08c, whose, 0x560f00);
    tell(0xbd14e0, self + 0x250, kind);
    self[0x190] = is_other_way;
    uint8_t *const shown = self + 0x40;
    tell(0x84bb20, shown, *(uint32_t *)design, a, b, c, d, 0u, is_built);
    {
        const Wide name(in<Block>(self, 0x268));
        text_shared(in<Block>(self, 0x138), name.block);
    }
    self[0x300] = f;
    if ((uint8_t)is_built) tell(0x84b880, shown, 0u);
    made_known(self);
    void *const ride = of<void *>(0x59acc0, of<void *>(0x5d4870, of<void *>(0x5bffe0, self)));
    tell(0x5cbe70, self, (uint32_t)(in(ride, 0x70) != 0));
    if (void *const colours = in<void *>(self, 0x258)) tell(0x84ba40, shown, of(0xbc9280, colours));
    if (uint8_t *const its = other<ATTRACTION>(self, 0x94))
        if (void *const picture = in<void *>(its, 0x84)) tell(0x865580, picture, 0u, 0u);
}

// ---- 0xcadf80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall slashed(Text *to, const Block *path) { return of<Block *>(0xcaddf0, to, path); }
Block *__thiscall path_beside(const Block *self, Block *to, const Block *path) {   // a path as seen from the folder of another
    g_repeats_zzzy++;
    Text its;
    slashed(&its, path);
    if (of<uint8_t>(0xcad810, &its)) {
        *to = *path;
        ++(*to)->holders;
        return to;
    }
    Text mine;
    slashed(&mine, self);
    const int32_t last = tell<int32_t>(0xbcf540, &mine, (uint32_t)'\\', -1);
    if (last == -1) {
        *to = its.shared();
        return to;
    }
    Text folder;
    tell(0x7fbff0, tell<void *>(0xbd0e90, &mine, &folder, 0u, last + 1), to, &its);
    return to;
}

// ---- 0x4b5060 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct BoneList {   // those of a design with a name and a number each
    uint8_t *bones;
    int32_t first, many, *all, room;
};
int32_t bone_named(uint8_t *bones, const void *name) { return ask<int32_t>(bones + 8, 0, name); }
void room_for_more(void *list, int32_t many) { tell(0x417c20, list, many); }
bool __thiscall doors_found(BoneList *self, uint8_t *piece) {
    g_repeats_zzzy++;
    enum : uint32_t { START = 0x12f4b7c, WITHOUT_NUMBER = 0x12f4b80 };
    self->bones = nullptr;
    self->first = -1;
    self->many = 0;
    if (!piece) return false;
    self->bones = in<uint8_t *>(design_of(piece), 0x84);
    self->first = bone_named(self->bones, (const void *)WITHOUT_NUMBER);
    for (bool is_more = true; is_more;) {
        Text name;
        {
            const Number number(self->many);
            joined(at<Block>(START), &name.block, number.block);
        }
        const int32_t bone = bone_named(self->bones, &name);
        is_more = bone != -1;
        if (!is_more) continue;
        if (self->room <= self->many) room_for_more(&self->all, self->many + 3);
        self->all[self->many++] = bone;
    }
    return self->bones != nullptr;
}

// ---- 0xab5b70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall tile_has(uint8_t *self, uint32_t which, void *what) {
    g_repeats_zzzy++;
    in(self, 0x210) |= which;
    static const uint32_t KEPT[][2] = {{1, 0x214}, {2, 0x230}, {4, 0x24c}, {8, 0x268}};
    for (const auto &one : KEPT)
        if (which == one[0]) {
            Told its;
            tell(0xa7caf0, &its, what);
            tell(0xa7b900, self + one[1], &its);
            reference_gone(&its, 0);
        }
    uint8_t *const water = other<WATER>(self, 0x160);
    const uint32_t x = in(self, 0x128), y = in(self, 0x12c);
    tell(0xabc2b0, water, x, y, x, y);
    if (void *const pool = tell<void *>(0xaa0250, at<void *>(POOLS), in(self, 0x13c))) tell(0xa8b690, pool, what);
}

// ---- 0xb930b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall shader_read(uint8_t *self) {
    g_repeats_zzzy++;
    FileStream stream;
    {
        const Bytes path(in<Block>(self, 0x44));
        tell(0x496610, singleton(0x496040), &stream, &path);
    }
    in(self, 0x68) = 0;
    {
        const Bytes name(in<Block>(self, 0x48));
        TextFound found;
        tell(0xbd14e0, self + 0x4c, tell<void *>(0xb92910, &found, &name, &stream, 1u));
    }
    const uint32_t its = in(self, 0x54);
    in(self, 0x68) = its;
    return its != 0;
}

// ---- 0x778580 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall group_meets(uint8_t *self, bool is_certain) {
    g_repeats_zzzy++;
    enum : uint32_t { MET = 0x404, WAS_GREETED = 0x4b4, DOING = 0xe, STEP = 3 };
    const Holders all = members(self);
    const auto member = [&all](int32_t i) { return part_of(all[i], MEMBER); };
    float chance = 0;
    if (is_certain) chance = 10;
    else {
        for (int32_t i = 0; i < all.size(); i++)
            if (at<uint8_t>((uint32_t)(uintptr_t)member(i) + MET)) chance = kept((Exact)chance + 1.0f);
        chance = kept((Exact)chance / all.size());
    }
    const bool is_day = !(the_calendar()[0x5c] & 1);
    if (!is_day && !(singleton<Exact>(0x475180) <= chance)) return false;
    for (int32_t i = 0; i < all.size(); i++) {
        if (is_day && !member(i)[MET]) member(i)[WAS_GREETED] = 1;
        member(i)[MET] = 1;
    }
    in(self, 0x7c) = DOING;
    in(self, 0x80) = STEP;
    uint8_t *const place = self + 0x84;
    forget(place);
    uint8_t *const handle = in<uint8_t *>(self, 0x50);
    in(handle, 8)++;
    refer(place, handle);
    void *found = nullptr;
    const bool is_any = tell<uint8_t>(0x76e140, singleton(0x757f50), self + 0x40, &found);
    if (is_any) refers_to(self + 0x98, found);
    else reference(self, 0x98).let_go();
    return true;
}

// ---- 0x88c780 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall entry_allowed(uint8_t *self, const Block *words) {   // (unless its words say not)
    g_repeats_zzzy++;
    enum : uint32_t { HAS_NO_ENTRY = 1 };
    struct Words { Text all; uint32_t at; } each;
    tell(0x834180, &each, words);
    Text word(no_wide_text());
    uint32_t &flags = in(self, 0x60), &how = in(self, 0x58);
    flags = 0;
    while (!tell(0x834540, &each, &word)) {
        const Text mark(wide_text("enablenoentry"));
        if (is_same(word, mark)) flags |= HAS_NO_ENTRY;
    }
    if (!(flags & HAS_NO_ENTRY) && how == 1) how = 0;
}

// ---- 0xae6460 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall photo_added(uint8_t *self) {
    g_repeats_zzzy++;
    enum : uint32_t { PHOTO = 0x13ce570, PHOTOS = 0x13ce548 };
    const int32_t i = in<int32_t>(self, 0x44);
    self[0x60] = 1;
    tell(0xae4fe0, self + 0x40, i + 1);
    tell(0x460f20, self + 0x48, i + 1);
    {
        const Text nothing(wide_text(""));
        void *const made = tell<void *>(0xae5400, at<void *>(PHOTOS), &nothing);
        kept_anew((uint8_t *)&one_of(self, 0x40, i), 0xf956f4, made, 0xae1620);
    }
    const auto photo = [self, i] { return one_of(self, 0x40, i).its<PHOTO>(); };
    in(photo(), 0x78)++;
    Block &name = in<Block *>(self, 0x48)[i];
    let_go(name);
    name = wide_text("");
    return photo();
}

// ---- 0xaa1c40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_thing_counted(uint8_t *self, int32_t which, int32_t kind, void *what) {
    g_repeats_zzzy++;
    struct Pool { int32_t many; uint8_t is_any, unknown[3]; int32_t *of_kinds; int32_t kinds; Reference its; };
    static_assert(sizeof(Pool) == 0x2c);
    enum : uint32_t { ITS_POOL = 0x13cdf10 };
    if (which < 0) return;
    if (which >= in<int32_t>(self, 0x34)) tell(0xaa17a0, self + 0x30, which + 1);
    const auto pool = [self](int32_t i) -> Pool & { return in<Pool *>(self, 0x30)[i]; };
    pool(which).many++;
    if (pool(which).its.its<ITS_POOL>() && what) tell(0xa8bb10, pool(which).its.its<ITS_POOL>(), what);
    if (kind < 0) return;
    pool(kind).is_any = 1;
    if (kind >= pool(which).kinds) {
        const int32_t were = pool(which).kinds;
        room_for_more(&pool(which).of_kinds, kind + 1);
        for (int32_t i = were; i < pool(which).kinds; i++) pool(which).of_kinds[i] = 0;
    }
    pool(which).of_kinds[kind]++;
}

// ---- 0x65ffe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall page_buttons_shown(uint8_t *self, uint32_t which) {
    g_repeats_zzzy++;
    enum : uint32_t { SETS = 7, CHANGED = 0xe4, SETTINGS = 0x130ac28, PAGES = 10 };
    const auto each = [self](bool is, auto... all) { (hidden(in<void *>(self, all), is), ...); };
    if (which == SETS) {
        each(true, 0x138, 0x140, 0x13c);
        each(false, 0x148, 0x14c, 0x150, 0x144, 0x154);
        if (!at<uint8_t>(0x130ac24)) of(0x80a7f0, (void *)SETTINGS);
        each(!(at(SETTINGS) >> 1 & 1), 0x158);
    } else {
        each(false, 0x138, 0x140);
        each(the_calendar()[0x5c] & 2, 0x13c);
        each(true, 0x148, 0x14c, 0x150, 0x144, 0x154, 0x158);
    }
    void *const pages = in<void *>(self, 0x130);
    const int32_t chosen = in<int32_t>(pages, 0x15c);
    if (chosen < 0 || chosen >= (int32_t)PAGES || in(in<void *>(self, 0x134 + chosen * 4), 0x94) & IS_HIDDEN) tell(0x65f830, pages, 0u);
    ask(self, CHANGED);
}

// ---- 0xa7cea0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_thing_asks(uint8_t *self, void *thing) {   // the box that says what is wrong with it
    g_repeats_zzzy++;
    enum : uint32_t { BUTTONS = 6 };
    void *const box = self + 0x38;
    const auto button = [self] { return in<void *>(self, 0xd0); };
    if (in(self, 0x60)) {
        of(0x6a65b0, box);
        of(0x6b0990, button());
    }
    kept_anew(self + 0x1c, 0xf8fb8c, thing, 0xa7b900);
    void *const over = in<void *>(button(), 0x3c);
    const float area[4] = {0, 0, (float)((Exact)in<float>(over, 0x84) - in<float>(over, 0x7c)), (float)((Exact)in<float>(over, 0x88) - in<float>(over, 0x80))};
    tell(0x6afd40, button(), area);
    of(0x6b1670, button());
    void *const pool = of<void *>(0xa7c440, thing);
    Text says;
    {
        const Text mark(wide_text("%NAME%")), form(wide_or_none(in<const uint16_t *>(self, 0xdc)));
        copied_with(says, form.block, mark.block, *of<const Block *>(0x4c0850, thing));
    }
    if (pool) {
        const Text mark(wide_text("%POOLCOMPLEXNAME%"));
        put_in(says.block, mark.block, *of<const Block *>(0xa89bf0, pool));
    }
    const Block start = wide_text(""), title = wide_or_none(in<const uint16_t *>(self, 0xf8));
    box_asks(box, says.shared(), title, self + 8, (Buttons)BUTTONS, start);
}

// ---- 0x7f8f90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall autographs(uint8_t *self) {   // (made when they are first wanted)
    g_repeats_zzzy++;
    enum : uint32_t { ITEMS = 0x1342788 };
    const auto its = [self] { return in<void *>(in<void *>(self, 0x594), 0xc); };
    if (its()) return its();
    void *const made = room_with_nothing(0xb0, 0xa29230);
    {
        const Text name(wide_text("Autograph"));
        const uint32_t kind = in(tell<void *>(0xa2c580, at<void *>(ITEMS), &name), 0xbc);
        tell(0xa297d0, made, kind, self);
    }
    refers_to(self + 0x590, made);
    return its();
}

// ---- 0x444890 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall measured(Block *to, int32_t unit, int32_t number, uint8_t is_one) {
    g_repeats_zzzy++;
    enum : uint32_t { ONE = 0x10eee70, MANY = 0x10eee50 };
    Text its(no_wide_text());
    const auto anew = [&its](const uint16_t *letters) {
        let_go(its.block);
        its.block = wide_or_none(letters);
    };
    anew(in<const uint16_t *>(at<void *>((is_one ? ONE : MANY) + unit * 4), 8));
    const bool is_after = singleton<uint32_t>(0x4533c0) & 0xff;
    Text said, start;
    const Block &many = *of<const Block *>(0x442af0, &said, number);
    if (is_after) joined(*joined(many, &start.block, ","), to, its.block);
    else joined(*joined(its.block, &start.block, ", "), to, many);
    return to;
}

// ---- 0x6cd750 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall amounts_said(uint8_t *self, Block *to) {
    g_repeats_zzzy++;
    enum : uint32_t { AMOUNT = 0x54, CHALLENGES = 0x1305e20 };
    const auto its = [self] { return in<void *>(self, 0xec); };
    Text says;
    tell(0x6c5e50, its(), &says);
    for (int32_t i = 0; i < 10; i++) {
        void *const one = tell<void *>(0x6c8180, at<void *>(CHALLENGES), in(its(), 0x58), i);
        if (!one) continue;
        char name[0x14];
        print(name, "%%AMOUNT%d%%", i + 1);
        const Text mark(wide_text(name));
        const Number amount(ask<int32_t>(one, AMOUNT));
        put_in(says.block, mark.block, amount.block);
    }
    *to = says.shared();
    return to;
}

// ---- 0xba4550 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall fences_made_anew(uint8_t *self) {   // those that changed: shared with what is alike, or made
    g_repeats_zzzy++;
    enum : uint32_t { KIND = 0x13d05fc, SHAPE = 0x13d0634 };
    struct Fence {
        uint8_t is_kept, unknown1[3];
        Reference kind;
        uint8_t unknown20[0x3c];
        Reference shape;
        uint8_t unknown78, is_changed, unknown7a[0x3e];
    };
    static_assert(sizeof(Fence) == 0xb8 && __builtin_offsetof(Fence, shape) == 0x5c);
    struct Square { int32_t fence; uint32_t unknown[5]; };
    const auto fence = [self](int32_t i) -> Fence & { return in<Fence *>(self, 0x74)[i]; };
    bool is_any = false;
    for (int32_t y = 0; y < in<int32_t>(self, 0x68); y++)
        for (int32_t x = 0; x < in<int32_t>(self, 0x64); x++) {
            const int32_t was = in<Square *>(self, 0x6c)[y * in<int32_t>(self, 0x64) + x].fence;
            if (was < 0 || !fence(was).is_changed) continue;
            is_any = true;
            const int32_t now = tell<int32_t>(0xba3f20, self, fence(was).kind.its<KIND>());
            tell(0xba1e90, self, x, y, now);
            if (fence(now).shape.its<SHAPE>()) continue;
            void *const made = of<void *>(0xbaa2e0, (void *)(uintptr_t)now);
            kept_anew<true>((uint8_t *)&fence(now).shape, 0xf9cf18, made, 0xb9bfa0);
        }
    for (int32_t i = 0; i < in<int32_t>(self, 0x78); i++) {
        if (!fence(i).is_changed) continue;
        fence(i).is_kept = 0;
        fence(i).is_changed = 0;
        if (fence(i).shape.its<SHAPE>()) deleted(fence(i).shape.its<SHAPE>());
    }
    if (!is_any) return;
    for (const uint32_t told : (const uint32_t[]){0xbaf5f0u, 0xb8c0f0u, 0x73d9d0u}) singleton(told);
}

// ---- 0x911d30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void shader_found(void *room, uint32_t &kept_at, const char *name) {
    Text its;
    uint32_t made = 0;
    if (room) {
        its.block = made_by(0xbcfb10, name);
        made = tell(0xbe6a60, room, tell(0xbdf160, at<void *>(SHADERS), &its));
    }
    kept_at = made;
}
uint8_t *__thiscall water_made(uint8_t *self, const void *files) {
    g_repeats_zzzy++;
    enum : uint32_t { SHADER_SIZE = 0x44 };
    nothing_at(self, 0, 4);
    self[0x10] = 1;
    nothing_at(self, 0x1c, 0x28);
    in<float>(self, 0x2c) = 0.5f;
    void *const room = memory(0x1c);
    in(self, 0x30) = room ? tell(0x403f30, room, "WaterReflectionAnimatedBumpMap", files, 1u) : 0;
    static const char *const RIPPLES[] = {"WaterRippleNeg", "WaterRipplePos"};
    for (uint32_t i = 0; i < 2; i++) {
        const Text name(made_by(0xbcfb10, RIPPLES[i]));
        in(self, 0x34 + i * 4) = tell(0xbdf160, at<void *>(SHADERS), &name);
    }
    nothing_at(self, 0x3c, 0x48);
    shader_found(memory(SHADER_SIZE), in(self, 8), "WaterTest");
    shader_found(memory(SHADER_SIZE), in(self, 0xc), "WaterStencil");
    for (const uint32_t begins : (const uint32_t[]){0x910270u, 0x910490u, 0x910ff0u}) of(begins, self);
    return self;
}

// ---- 0xabdbb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall water_squares_told(uint8_t *self, int32_t left, int32_t top, int32_t right, int32_t bottom) {   // the ground under a pool, tile by tile
    g_repeats_zzzy++;
    void *const land = in<void *>(singleton(0x436770), 0x154);
    struct Tile { Reference its; uint8_t unknown[0x3c]; };
    static_assert(sizeof(Tile) == 0x58);
    const auto edge = [self](uint32_t offset) { return in<int32_t>(self, offset); };
    for (int32_t x = left; x <= right; x++)
        for (int32_t y = top; y <= bottom; y++) {
            if (x < edge(0x4c) || x > edge(0x54) || y < edge(0x50) || y > edge(0x58)) continue;
            Tile *const tile = in<Tile *>(self, 0x5c) + ((edge(0x54) - edge(0x4c) + 1) * (y - edge(0x50)) - edge(0x4c) + x);
            if (!tile) continue;
            const auto its = [tile] { return tile->its.its<POOL_TILE>(); };
            if (!its() || in(its(), 0x120)) {
                tell(0x9051d0, land, x, y, in(self, 0x48));
                continue;
            }
            const int32_t level = in<int32_t>(its(), 0x138);
            const auto is_as_high = [&](int32_t beside_x, int32_t beside_y) -> uint32_t {
                uint8_t *const beside = tell<uint8_t *>(0xabd360, self, beside_x, beside_y);
                return beside && !in(beside, 0x120) && in<int32_t>(beside, 0x138) == level;
            };
            const uint32_t before = is_as_high(x - 1, y), after = is_as_high(x + 1, y), below = is_as_high(x, y + 1), above = is_as_high(x, y - 1);
            tell(0x905dc0, land, x, y, in(self, 0x48), before, after, below, above, (float)level, of(0xaae2b0, its()));
        }
}

// ---- 0x8d3140 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Counted {   // how long each part takes, counted in its own place
    uint32_t which;
    template <class T> volatile T &its(uint32_t offset) const { return *(volatile T *)(uintptr_t)(which + offset); }
    explicit Counted(uint32_t one) : which(one) {
        if (!(its<uint8_t>(0x354) & 1)) of(0x46fc00, (void *)(uintptr_t)which);
        *(volatile uint32_t *)0x12f0058 = which;
        its<uint64_t>(0x330) = ticks();
    }
    ~Counted() {
        volatile uint64_t &sum = its<uint64_t>(8 + its<uint32_t>(0x328) * 8);
        sum = sum + (ticks() - its<uint64_t>(0x330));
        if (!(its<uint8_t>(0x354) & 1)) of(0x46f990, (void *)(uintptr_t)which);
        *(volatile uint32_t *)0x12f0058 = its<uint32_t>(0x350);
    }
    static uint64_t ticks() { return ((uint64_t(__cdecl *)())0x4363d0)(); }
};
void __fastcall frame_shown(uint8_t *self) {
    g_repeats_zzzy++;
    enum : uint32_t { SET = 0xa4, CLEARS = 0x10, SHOWS = 0x18, OVERLAYS = 0x13ce668 };
    const auto view = [self] { return in<void *>(self, 0x54); };
    const auto drawing = [](uint32_t does) { of(does, singleton(0x425920)); };
    {
        const Counted all(0x1313890);
        ask(at<void *>(0x13d0db8), SET, 9u, 7u);
        ask(view(), CLEARS, at(0x1103b6c) + 0x170, 0u);
        drawing(0x9fcbf0);
        drawing(0x9fcbf0);
        const Counted scene(0x1312788);
        of(0x8f7c00, in<void *>(self, 0x7c));
    }
    {
        const Counted shown(0x13119c8);
        ask(view(), SHOWS);
    }
    drawing(0x9fcaf0);
    void *const overlays = at<void *>(OVERLAYS);
    tell(0xafdfa0, overlays, (uint32_t)(of<uint8_t>(0x8bc480, view()) != 0));
    const Counted over(0x13131c0);
    drawing(0x9fcaf0);
    of(0x71f4c0, singleton(0x40a010));
    of(0xafdc60, at<void *>(OVERLAYS));
    of(0x417160, in<void *>(self, 0x90));
}

// ---- 0x7a0b50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall thing_left(uint8_t *self, const void *which) {   // of those it goes to: the one it is at, or a later one forgotten
    g_repeats_zzzy++;
    enum : uint32_t { ITS_PLACE = 0x12f4f30, FIRST = 0xf, LEAVES = 0x7a0000, STOPS = 0x7a0480 };
    Node *const list = in<Node *>(self, 0x540);
    Node *const first = list->next ? list : nullptr;
    Node *found = nullptr;
    for (Node *node = first; node && !found; node = node->next->next ? node->next : nullptr) {
        uint8_t *const one = (uint8_t *)node->value;
        if (one && part_of(one + 0x18, ITS_PLACE) == which) found = node;
    }
    if (!found) return;
    if (found == first) {
        static const uint32_t DOES[] = {LEAVES, STOPS, STOPS, 0, 0, LEAVES, STOPS, STOPS};
        const uint32_t state = in(self, 0x190) - FIRST;
        if (state < 8 && DOES[state]) of(DOES[state], self);
        return;
    }
    unlink(found);
    if (void *const one = found->value) {
        of(0x79fa30, one);
        memory_free(one);
    }
    memory_free(found);
}

// ---- 0xbb5470 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall button_flag(const Block *name) {   // (the first of those that are not like it)
    g_repeats_zzzy++;
    enum : int32_t { NONE = 0x200000 };
    Text whole;
    {
        const Text start(wide_text("ButtonFlag"));
        joined(start.block, &whole.block, *name);
    }
    int32_t flag = 1;
    for (; flag < NONE; flag <<= 1) {
        uint8_t compares = 0;
        const uint32_t its = of(0xbb5310, (void *)(uintptr_t)flag);
        if (!tell(0xcd5370, &compares, &whole, its)) break;
    }
    return flag;
}

// ---- 0xcd21e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall replaced_once(uint32_t from, const Block *what, Block *text, const Block *with) {   // where what is put in ends, or -1
    g_repeats_zzzy++;
    if (!(*what)->length) return -1;
    const int32_t at = tell<int32_t>(0xbcee60, text, what, from);
    if (at == -1) return -1;
    Text after, before, start, whole;
    const Block &rest = *part_of_text(*text, &after.block, (*what)->length + at, -1);
    text_shared(*text, *joined(*joined(*part_of_text(*text, &before.block, 0, at), &start.block, *with), &whole.block, rest));
    return (*with)->length + at;
}

// ---- 0xb8e240 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall bones_found(uint8_t *self, uint32_t kind, uint8_t *bones, uint32_t a, int32_t each) {   // of an animals' house: where they eat, sleep, …
    g_repeats_zzzy++;
    static const char *const NAMES[] = {"Eat", "Drink", "Sleep", "Male", "Female"};
    in(self, 0x50) = a;
    in<int32_t>(self, 0x54) = each;
    in(self, 0x58) = kind;
    Text name(wide_text(""));
    if (in(self, 0x58) < 5) {
        let_go(name.block);
        name.block = wide_text(NAMES[in(self, 0x58)]);
    }
    uint8_t *const all = self + 0x40;
    int32_t i = 0;
    for (;; i++) {
        Text whole;
        {
            const Number number(i);
            joined(name.block, &whole.block, number.block);
        }
        const int32_t bone = bone_named(bones, &whole);
        if (bone == -1) break;
        if (in<int32_t>(self, 0x44) <= i) room_for_more(all, i + 3);
        in<int32_t *>(self, 0x40)[i] = bone;
    }
    if (in<int32_t>(self, 0x44) != i) room_for_more(all, i);
    const int32_t places = in<int32_t>(self, 0x54) * i;
    if (in<int32_t>(self, 0x4c) != places) tell(0xb8cc30, self + 0x48, places);
    return i;
}

// ---- 0x7d63e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall person_shown_on(uint8_t *self, uint32_t time) {
    g_repeats_zzzy++;
    enum : uint32_t { WAITS = 8, LENGTHS = 0xfc35d8, GOES_ROUND = 0xfc3b48, LOOKS = 0xfc5348, SHOWN = 0xdc, HAS_THINGS = 0xfe000000 };
    enum : int32_t { FIRST_LYING = 0x13f, LAST_LYING = 0x144 };
    const auto does = [self] { return in<int32_t>(self, 0xb8); };
    const auto length = [does] { return at<float>(LENGTHS + does() * 4); };
    float &now = in<float>(self, 0xbc);
    if (in(self, 0x190) == WAITS && now >= length()) of(0x7cf350, self);
    if (at<uint8_t>(GOES_ROUND + does()) && 8.0f * (Exact)length() <= now) now = (float)((Exact)now - length());
    ask(self, SHOWN);
    if (in(self, 0xec)) {
        in(self, 0xe0) |= 1;
        self[0x3f0] = 1;
        const uint32_t can = at(LOOKS + does() * 4), looks = in(self, 0x378);
        for (uint32_t i = 0; i < 6; i++) {   // the first of its looks that goes with it
            const uint32_t look = looks >> i * 3 & 7;
            if (!(can >> look & 1)) continue;
            in(self, 0xe4) = look;
            break;
        }
    }
    if (in(self, 0x3ec) & HAS_THINGS) tell(0x783da0, other<CARRIES>(self, 0x31c), time);
    if (self[0xc7]) in(self, 0x9c) = (in(self, 0x9c) & ~1u) | (does() >= FIRST_LYING && does() <= LAST_LYING);
}

// ---- 0xa83890 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pool_chosen(uint8_t *self) {   // the pool kept in the file chosen is what is put down next; the window is done
    g_repeats_zzzy++;
    enum : uint32_t { SAVED_POOL = 0x13cdf64, POOL = 0x13cdf50 };
    const auto files = [self] { return in<void *>(self, 0x154); };
    Text name;
    tell(0xa820e0, files(), &name);
    if (!name.block->length) return;
    Told loaded;
    void *const object = in<void *>(in<void *>(of<void *>(0x803d30, &loaded, &name), 4), 0xc);
    reference_gone(&loaded, 0);
    if (!object) return;
    uint8_t *const saved = part_in(object, SAVED_POOL);
    if (!saved) return deleted(object);
    void *const pool = of<void *>(0xa8d8b0, other<POOL>(saved, 0x60));
    for (int32_t i = 0; i < in<int32_t>(saved, 0x80); i++) tell(0xa8c210, pool, one_of(saved, 0x7c, i).its<TRAIN>());
    void *const room = memory(0x224);
    void *const made = room ? tell<void *>(0xa857e0, room, 0u, 5u) : nullptr;
    Text path;
    tell(0xa82180, files(), &path);
    tell(0xa85540, made, pool, path.handed_over());
    deleted(saved);
    deleted(self);
}

// ---- 0x569f10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_let_go(uint8_t *self) {
    g_repeats_zzzy++;
    for (const uint32_t beside : (const uint32_t[]){0x80u, 0x9cu}) kept_anew(self + beside, 0xf35618, nullptr, 0x4e6410);
    for (int32_t i = 0; i < in<int32_t>(self, 0xc4); i++) of(0x517500, one_of(self, 0xc0, i).its<RIDER>());
}

// ---- 0x725f30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall window_about(uint8_t *self, void *what) {
    g_repeats_zzzy++;
    enum : uint32_t { SCENERY = 0x13063f0 };
    if (!what) return;
    const bool is_scenery = part_in(what, SCENERY);
    refers_to(self + (is_scenery ? 4 : 0x18), what);
    self[0x2c] = !is_scenery;
}

// ---- 0x5b8c40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall stall_line_begun(uint8_t *self, uint8_t *ride, uint8_t *piece, void *supports, uint32_t a, uint32_t b, uint32_t c) {   // what a built ride was: for the list of them
    g_repeats_zzzy++;
    enum : uint32_t { TAKES_UP = 0x1c, COSTS = 0x6c, KEPT = 0x12f55bc };
    kept_anew(self + 0x100, 0xf2cd3c, ride, 0x4b52d0);
    text_shared(in<Block>(self, 0x11c), in<Block>(ride, 0x380));
    kept_anew(self + 0x15c, 0xf3ed80, supports, 0x5b7ad0);
    in(self, 0x120) = in(ride, 0x3cc);
    in(self, 0x124) = a;
    in(self, 0x128) = b;
    in(self, 0x12c) = c;
    struct { int32_t left, top, right, bottom; uint32_t unknown[2]; } taken;
    of(0x843900, &taken);
    ask(ride + 0x40, TAKES_UP, &taken);
    in<int32_t>(self, 0x134) = taken.bottom - taken.top + 1;
    in<int32_t>(self, 0x130) = taken.right - taken.left + 1;
    int32_t &costs = in<int32_t>(self, 0x138);
    costs = ask<int32_t>(piece + 0x40, COSTS, piece);
    if (supports) costs += of<int32_t>(0xa01550, supports);
    if (ride[0x24c]) {
        for (const uint32_t i : (const uint32_t[]){0u, 4u, 8u, 0x10u, 0x14u, 0x18u}) in(self, 0x40 + i) = in(ride, 0x230 + i);
        self[0x5c] = ride[0x24c];
    }
    if (in(ride, 0x66c)) tell(0x5bbfd0, self + 0x60, ride + 0x5d0);
    else of(0x5bc310, self + 0x60);
    kept_anew(self + 0x140, 0xf3ed7c, room_with_nothing(0x60, 0x5ba2d0), 0x5b7b50);
    tell(0x5b9c60, other<KEPT>(self, 0x140), 0u, piece);
    made_known(self);
}

// ---- 0xa9f570 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pools_moved(uint8_t *self, int32_t x, int32_t y) {   // all of the land's, and what is known of each
    g_repeats_zzzy++;
    for (int32_t i = 0; i < in<int32_t>(self, 0x28); i++) {
        const auto its = [self, i] { return one_of(self, 0x24, i).its<WATER>(); };
        if (its()) tell(0xabe060, its(), x, y);
    }
    each_value(at<Node *>(0x10f253c), [x, y](uint8_t *one) {
        for (const uint32_t corner : (const uint32_t[]){0x38u, 0x40u}) {
            in<int32_t>(one, corner) += x;
            in<int32_t>(one, corner + 4) += y;
        }
    });
}

// ---- 0xac8a30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall colours_shown(uint8_t *self) {   // a bar of colours running into each other, and the last to its end
    g_repeats_zzzy++;
    enum : uint32_t { COLOUR = 0x13ce47c, AS_COLOUR = 0x13ce468, PLAIN = 0x13049ec, RED = 0xff0000ff };
    struct Mark { float at; Reference colour; };
    struct Colours { uint8_t unknown[0x40]; Mark *all; uint32_t unknown44; float length; int32_t many; };
    struct Area { float left, top, right, bottom; };
    static_assert(sizeof(Mark) == 0x20 && __builtin_offsetof(Colours, many) == 0x4c);
    of(0xac86e0, self);
    void *const drawing = singleton(0x402f70);
    const auto wide = [self] { return (Exact)in<float>(self, 0x84) - in<float>(self, 0x7c); };
    const auto high = [self] { return (Exact)in<float>(self, 0x88) - in<float>(self, 0x80); };
    const float width = kept(wide());
    const Area whole = {0, 0, 1, 1};
    const Colours *const its = in<const Colours *>(self, 0xe0);
    const auto colour_of = [](Mark &mark) { return in(part_in(mark.colour.its<COLOUR>(), AS_COLOUR), 0x40); };
    uint32_t last = RED;
    float left = 0;
    if (its->many) {
        uint32_t before = colour_of(its->all[0]);
        for (int32_t i = 0; i < its->many; i++) {
            const float right = kept((Exact)its->all[i].at / its->length * width);
            last = colour_of(its->all[i]);
            const uint32_t corners[4] = {before, last, before, last};
            const Area area = {left, 0, right, (float)high()};
            tell(0x6950b0, drawing, &area, in(at<void *>(PLAIN), 4), &whole, 0u, corners);
            before = last;
            left = right;
        }
    }
    const Area rest = {left, 0, (float)wide(), (float)high()};
    tell(0x6957f0, drawing, &rest, at(PLAIN), &last, 0u);
}

// ---- 0x4df040 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall queue_or_exit_next(uint8_t *self) {   // the other of two lists of a ride's, when it has any in it
    g_repeats_zzzy++;
    enum : uint32_t { LISTS = 0x12f4b54, CHANGED = 0x14 };
    int32_t which = in<int32_t>(self, 0x250);
    for (;;) {
        if (++which >= 2) which = 0;
        uint8_t *const its = other<LISTS>(self, 0x34);
        if (its && (which == 0 || which == 1) && in<int32_t>(its, which ? 0x388 : 0x380) > 0) break;
    }
    if (which == in<int32_t>(self, 0x250)) return;
    in<int32_t>(self, 0x250) = which;
    in(self, 0x24c) = 0;
    in(self, 0x1e4) = at(which ? 0x10ee2f0 : 0x10ee2f4);
    self[0x1f8] |= 3;
    nothing_at(self, 0x214, 0x21c);
    nothing_at(self, 0x224, 0x22c);
    in(self, 0x244) = 1;
    in(self, 0x248) = 0;
    ask(self, CHANGED);
    of(0x503860, self);
}

// ---- 0x58d200 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall walks_to_station(uint8_t *self) {
    g_repeats_zzzy++;
    enum : uint32_t { WHICH = 0x58, IS_THERE = 2, WAY_IN = 0x5316a0, WAY_OUT = 0x531730 };
    const uint32_t state = in(self, 0xb4);
    if (state == 1 || state == 5) return tell(0x58f560, in<void *>(self, 0x118), in(self, 0x104), in(self, 0xbc));
    if (state < 2 || state > 4) return IS_THERE;
    const auto way = [self, state] { return of<uint8_t *>(state == 3 ? WAY_OUT : WAY_IN, tell<void *>(0x552780, self, ask(self, WHICH))); };
    if (!way()) return IS_THERE;
    uint8_t *const design = design_of(way());
    alignas(16) float where[4];
    for (uint32_t i = 0; i < 3; i++) where[i] = in<float>(design, 0x120 + i * 4);
    void *const walks = in<void *>(self, 0x118);
    return tell(0x58d100, self, tell(0x58f7e0, walks, where, ask(self, WHICH)));
}

// ---- 0x593280 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall items_named(uint8_t *self) {
    g_repeats_zzzy++;
    enum : uint32_t { ITEM = 0x134288c };
    each_value(in<Node *>(self, 0x208), [](uint8_t *one) {
        const Block mark = wide_text("%ME%");
        tell(0x591190, ((Reference *)one)->its<ITEM>(), mark);
    });
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x69b690[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xce, 0xc2, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZY::WindowOpened", 0x69b690, first_0x69b690, (&window_opened), &g_repeats_zzzy);
static const uint8_t first_0xb8a850[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xc8, 0x8d, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZY::GroupWanted", 0xb8a850, first_0xb8a850, (&group_wanted), &g_repeats_zzzy);
static const uint8_t first_0x5a90e0[] = {0x83, 0xec, 0x30, 0x56, 0x8b, 0xf1, 0xe8, 0xa5, 0x60, 0xf1, 0xff, 0xd9, 0x86, 0xc0};
REWRITE("RepeatsZZZY::RideRated", 0x5a90e0, first_0x5a90e0, (&ride_rated), &g_repeats_zzzy);
static const uint8_t first_0x789ca0[] = {0x6a, 0xff, 0x68, 0xbb, 0x29, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::NameNumbered", 0x789ca0, first_0x789ca0, (&name_numbered), &g_repeats_zzzy);
static const uint8_t first_0x7a6790[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x90, 0x01, 0x00, 0x00, 0x57, 0x33, 0xff, 0x83, 0xf8};
REWRITE("RepeatsZZZY::PlaysAbout", 0x7a6790, first_0x7a6790, (&plays_about), &g_repeats_zzzy);
static const uint8_t first_0x42b850[] = {0x6a, 0xff, 0x68, 0x47, 0x7d, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::TimeSaid", 0x42b850, first_0x42b850, (&time_said), &g_repeats_zzzy);
static const uint8_t first_0x6e7190[] = {0x6a, 0xff, 0x68, 0xee, 0x5c, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::VisitorsSaid", 0x6e7190, first_0x6e7190, (&visitors_said), &g_repeats_zzzy);
static const uint8_t first_0x6e28c0[] = {0x6a, 0xff, 0x68, 0xef, 0x4e, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::AnimalsSaid", 0x6e28c0, first_0x6e28c0, (&animals_said), &g_repeats_zzzy);
static const uint8_t first_0x7fc8e0[] = {0x6a, 0xff, 0x68, 0x60, 0xb3, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::FileBegun", 0x7fc8e0, first_0x7fc8e0, (&file_begun), &g_repeats_zzzy);
static const uint8_t first_0x70f680[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xcb, 0xac, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZY::KeyShown", 0x70f680, first_0x70f680, (&key_shown), &g_repeats_zzzy);
static const uint8_t first_0x82af50[] = {0x53, 0x56, 0x57, 0x8d, 0xb9, 0x48, 0x01, 0x00, 0x00, 0x8d, 0x77, 0x08, 0x85, 0xf6};
REWRITE("RepeatsZZZY::PlacedOn", 0x82af50, first_0x82af50, (&placed_on), &g_repeats_zzzy);
static const uint8_t first_0x925540[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x34, 0x39, 0x44, 0x24, 0x08, 0x0f, 0x85, 0x4c, 0x01};
REWRITE("RepeatsZZZY::WaterTold", 0x925540, first_0x925540, (&water_told), &g_repeats_zzzy);
static const uint8_t first_0xa2c660[] = {0x6a, 0xff, 0x68, 0x07, 0xc7, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::NameWithoutNumber", 0xa2c660, first_0xa2c660, (&name_without_number), &g_repeats_zzzy);
static const uint8_t first_0x70b750[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x9e, 0x4c, 0x01, 0x00, 0x00, 0x6a, 0x20, 0xe8, 0x6f};
REWRITE("RepeatsZZZY::MoreKeysShown", 0x70b750, first_0x70b750, (&more_keys_shown), &g_repeats_zzzy);
static const uint8_t first_0x68be70[] = {0x6a, 0xff, 0x68, 0xd3, 0xb0, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::SavedThingShown", 0x68be70, first_0x68be70, (&saved_thing_shown), &g_repeats_zzzy);
static const uint8_t first_0xb97250[] = {0x6a, 0xff, 0x68, 0xb0, 0xa2, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::AnimalToldAbout", 0xb97250, first_0xb97250, (&animal_told_about), &g_repeats_zzzy);
static const uint8_t first_0x7cafc0[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xc7, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x0f, 0x85, 0xe6};
REWRITE("RepeatsZZZY::DoesWithHandsFull", 0x7cafc0, first_0x7cafc0, (&does_with_hands_full), &g_repeats_zzzy);
static const uint8_t first_0x92f510[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x1c, 0x56, 0x8b, 0xe9, 0xe8};
REWRITE("RepeatsZZZY::SleeperCorner", 0x92f510, first_0x92f510, (&sleeper_corner), &g_repeats_zzzy);
static const uint8_t first_0xbae9d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZY::SeatPlaced", 0xbae9d0, first_0xbae9d0, (&seat_placed), &g_repeats_zzzy);
static const uint8_t first_0x59e330[] = {0x6a, 0xff, 0x68, 0xf8, 0x25, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::RideCopied", 0x59e330, first_0x59e330, (&ride_copied), &g_repeats_zzzy);
static const uint8_t first_0x533e20[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x03, 0xb2, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZY::TrainCopied", 0x533e20, first_0x533e20, (&train_copied), &g_repeats_zzzy);
static const uint8_t first_0xa89f30[] = {0x6a, 0xff, 0x68, 0x86, 0x4f, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::MyNameTakenOut", 0xa89f30, first_0xa89f30, (&my_name_taken_out), &g_repeats_zzzy);
static const uint8_t first_0xab1450[] = {0x6a, 0xff, 0x68, 0x0b, 0x7f, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::PoolNamed", 0xab1450, first_0xab1450, (&pool_named), &g_repeats_zzzy);
static const uint8_t first_0x84afe0[] = {0x6a, 0xff, 0x68, 0x98, 0x10, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::DisplayFollowed", 0x84afe0, first_0x84afe0, (&display_followed), &g_repeats_zzzy);
static const uint8_t first_0xc002a0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x8a, 0x43, 0x04, 0x84, 0xc0, 0x55, 0x56, 0x57, 0x8b};
REWRITE("RepeatsZZZY::KeyChanged", 0xc002a0, first_0xc002a0, (&key_changed), &g_repeats_zzzy);
static const uint8_t first_0x746590[] = {0x6a, 0xff, 0x68, 0x8b, 0xe6, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::SaidLineBegun", 0x746590, first_0x746590, (&said_line_begun), &g_repeats_zzzy);
static const uint8_t first_0x9cb730[] = {0x6a, 0xff, 0x68, 0x13, 0x47, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::SoundCopied", 0x9cb730, first_0x9cb730, (&sound_copied), &g_repeats_zzzy);
static const uint8_t first_0x5cdb00[] = {0x6a, 0xff, 0x68, 0x40, 0x53, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::PieceBegun", 0x5cdb00, first_0x5cdb00, (&piece_begun), &g_repeats_zzzy);
static const uint8_t first_0xcadf80[] = {0x6a, 0xff, 0x68, 0xf1, 0x58, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::PathBeside", 0xcadf80, first_0xcadf80, (&path_beside), &g_repeats_zzzy);
static const uint8_t first_0x4b5060[] = {0x6a, 0xff, 0x68, 0xa0, 0x1b, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::DoorsFound", 0x4b5060, first_0x4b5060, (&doors_found), &g_repeats_zzzy);
static const uint8_t first_0xab5b70[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe0, 0x80, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZZZY::TileHas", 0xab5b70, first_0xab5b70, (&tile_has), &g_repeats_zzzy);
static const uint8_t first_0xb930b0[] = {0x6a, 0xff, 0x68, 0x60, 0x9b, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::ShaderRead", 0xb930b0, first_0xb930b0, (&shader_read), &g_repeats_zzzy);
static const uint8_t first_0x778580[] = {0x51, 0x8a, 0x44, 0x24, 0x08, 0x84, 0xc0, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xc7};
REWRITE("RepeatsZZZY::GroupMeets", 0x778580, first_0x778580, (&group_meets), &g_repeats_zzzy);
static const uint8_t first_0x88c780[] = {0x6a, 0xff, 0x68, 0x93, 0x4e, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::EntryAllowed", 0x88c780, first_0x88c780, (&entry_allowed), &g_repeats_zzzy);
static const uint8_t first_0xae6460[] = {0x6a, 0xff, 0x68, 0x46, 0xc1, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::PhotoAdded", 0xae6460, first_0xae6460, (&photo_added), &g_repeats_zzzy);
static const uint8_t first_0xaa1c40[] = {0x56, 0x8b, 0x74, 0x24, 0x08, 0x85, 0xf6, 0x57, 0x8b, 0xf9, 0x0f, 0x8c, 0x3a, 0x01};
REWRITE("RepeatsZZZY::PoolThingCounted", 0xaa1c40, first_0xaa1c40, (&pool_thing_counted), &g_repeats_zzzy);
static const uint8_t first_0x65ffe0[] = {0x8b, 0x44, 0x24, 0x04, 0x53, 0x56, 0x8b, 0xf1, 0x83, 0xf8, 0x07, 0x8b, 0x86, 0x38};
REWRITE("RepeatsZZZY::PageButtonsShown", 0x65ffe0, first_0x65ffe0, (&page_buttons_shown), &g_repeats_zzzy);
static const uint8_t first_0xa7cea0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x57, 0x3b, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZZZY::PoolThingAsks", 0xa7cea0, first_0xa7cea0, (&pool_thing_asks), &g_repeats_zzzy);
static const uint8_t first_0x7f8f90[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x5e, 0xaf, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZY::Autographs", 0x7f8f90, first_0x7f8f90, (&autographs), &g_repeats_zzzy);
static const uint8_t first_0x444890[] = {0x6a, 0xff, 0x68, 0x97, 0x9b, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::Measured", 0x444890, first_0x444890, (&measured), &g_repeats_zzzy);
static const uint8_t first_0x6cd750[] = {0x6a, 0xff, 0x68, 0x6c, 0x1e, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::AmountsSaid", 0x6cd750, first_0x6cd750, (&amounts_said), &g_repeats_zzzy);
static const uint8_t first_0xba4550[] = {0x6a, 0xff, 0x68, 0x78, 0xad, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::FencesMadeAnew", 0xba4550, first_0xba4550, (&fences_made_anew), &g_repeats_zzzy);
static const uint8_t first_0x911d30[] = {0x6a, 0xff, 0x68, 0xdf, 0x91, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::WaterMade", 0x911d30, first_0x911d30, (&water_made), &g_repeats_zzzy);
static const uint8_t first_0xabdbb0[] = {0x83, 0xec, 0x1c, 0x53, 0x57, 0x8b, 0xd9, 0xe8, 0xb4, 0x8b, 0x97, 0xff, 0x8b, 0x80};
REWRITE("RepeatsZZZY::WaterSquaresTold", 0xabdbb0, first_0xabdbb0, (&water_squares_told), &g_repeats_zzzy);
static const uint8_t first_0x8d3140[] = {0xa0, 0xe4, 0x3b, 0x31, 0x01, 0x53, 0x56, 0xb3, 0x01, 0x84, 0xc3, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZY::FrameShown", 0x8d3140, first_0x8d3140, (&frame_shown), &g_repeats_zzzy);
static const uint8_t first_0x7a0b50[] = {0x51, 0x53, 0x55, 0x56, 0x8b, 0xe9, 0x8b, 0x85, 0x40, 0x05, 0x00, 0x00, 0x8b, 0x30};
REWRITE("RepeatsZZZY::ThingLeft", 0x7a0b50, first_0x7a0b50, (&thing_left), &g_repeats_zzzy);
static const uint8_t first_0xbb5470[] = {0x6a, 0xff, 0x68, 0x5b, 0xc8, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::ButtonFlag", 0xbb5470, first_0xbb5470, (&button_flag), &g_repeats_zzzy);
static const uint8_t first_0xcd21e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x50, 0x6c, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZY::ReplacedOnce", 0xcd21e0, first_0xcd21e0, (&replaced_once), &g_repeats_zzzy);
static const uint8_t first_0xb8e240[] = {0x6a, 0xff, 0x68, 0xea, 0x91, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::BonesFound", 0xb8e240, first_0xb8e240, (&bones_found), &g_repeats_zzzy);
static const uint8_t first_0x7d63e0[] = {0x56, 0x8b, 0xf1, 0x83, 0xbe, 0x90, 0x01, 0x00, 0x00, 0x08, 0x75, 0x1f, 0x8b, 0x86};
REWRITE("RepeatsZZZY::PersonShownOn", 0x7d63e0, first_0x7d63e0, (&person_shown_on), &g_repeats_zzzy);
static const uint8_t first_0xa83890[] = {0x6a, 0xff, 0x68, 0xe3, 0x44, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::PoolChosen", 0xa83890, first_0xa83890, (&pool_chosen), &g_repeats_zzzy);
static const uint8_t first_0x569f10[] = {0x6a, 0xff, 0x68, 0xf0, 0xf1, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::CarLetGo", 0x569f10, first_0x569f10, (&car_let_go), &g_repeats_zzzy);
static const uint8_t first_0x725f30[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x0c, 0x85, 0xed, 0x8b, 0xd9, 0x0f, 0x84, 0x0d, 0x01};
REWRITE("RepeatsZZZY::WindowAbout", 0x725f30, first_0x725f30, (&window_about), &g_repeats_zzzy);
static const uint8_t first_0x5b8c40[] = {0x6a, 0xff, 0x68, 0xd3, 0x46, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZY::StallLineBegun", 0x5b8c40, first_0x5b8c40, (&stall_line_begun), &g_repeats_zzzy);
static const uint8_t first_0xa9f570[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x28, 0x33, 0xdb, 0x3b, 0xc3, 0x56, 0x57};
REWRITE("RepeatsZZZY::PoolsMoved", 0xa9f570, first_0xa9f570, (&pools_moved), &g_repeats_zzzy);
static const uint8_t first_0xac8a30[] = {0x83, 0xec, 0x5c, 0x55, 0x8b, 0xe9, 0xe8, 0xa5, 0xfc, 0xff, 0xff, 0xe8, 0x30, 0xa5};
REWRITE("RepeatsZZZY::ColoursShown", 0xac8a30, first_0xac8a30, (&colours_shown), &g_repeats_zzzy);
static const uint8_t first_0x4df040[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0xae, 0x50, 0x02, 0x00, 0x00, 0x33, 0xdb, 0x57};
REWRITE("RepeatsZZZY::QueueOrExitNext", 0x4df040, first_0x4df040, (&queue_or_exit_next), &g_repeats_zzzy);
static const uint8_t first_0x58d200[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZY::WalksToStation", 0x58d200, first_0x58d200, (&walks_to_station), &g_repeats_zzzy);
static const uint8_t first_0x593280[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x13, 0x17, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZY::ItemsNamed", 0x593280, first_0x593280, (&items_named), &g_repeats_zzzy);
