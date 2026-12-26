// More of the same kind: files kept by their names, languages listed, things made, ended and copied, a piece of track found by its number, joined and turned, a
// design shown over a square, the weather's names, sounds checked, tabs, lights, a window's list, codes for repeated bytes.
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzi;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
Block wide_letters(const char *from) { return from ? wide_text(from) : no_wide_text(); }
Block byte_letters(const char *from) { return from ? made_by(0xbcfb10, from) : ((Block(__fastcall *)(uint32_t))0xbd0520)(1); }
const float FURTHEST = 3.4028235e38f;
struct Listed { Listed *next, *prev; uint8_t *thing; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)
void many_ended(void *all, uint32_t size, uint32_t ends) {   // (how many is kept before them)
    uint32_t *const room = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *room, ends);
    freed(room);
}

// ---- 0xa04420 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall model_kept(Block *self, uint8_t *thing) {   // in a file of its own name; and its name among those that are known
    g_repeats_zzzzzi++;
    enum : uint32_t { NAME = 0x40, FILL = 0x18, ENDING = 0xf2a7d4 };
    struct Names { Block *all; int32_t room, many; } &names = in<Names>(self, 4);
    const int32_t MORE = 0x20;
    const Block &name = in<Block>(thing, NAME);
    if (!name->length) return false;
    tell(0xa04010, self, &name);
    uint32_t head[8];
    of(0x80a5d0, head);
    ask(thing, FILL, head);
    tell(0xa021f0, thing, head);
    {
        Text path, whole;
        const Block *const its = joined(*joined(*self, &path.block, name), &whole.block, (const char *)ENDING);
        call_in_place(0x804d50, (void *)its, 0x14, [](uint8_t *area, void *context) { in_place::reference_to((uint32_t *)area, context); }, thing);
    }
    if (tell<int32_t>(0xa03df0, self, &name) < 0) {
        if (names.many >= names.room) tell(0x460f20, &names, names.many + MORE);
        text_shared(names.all[names.many++], name);
        of(0xa03e40, self);
    }
    return true;
}

// ---- 0x6eb470 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall choices_listed(uint8_t *self) {   // of a kind and a group: by their names
    g_repeats_zzzzzi++;
    enum : uint32_t { ALL = 0x13060b8, SIZE = 0x88, LIST = 0x158, KIND = 0x184, GROUP_OF = 0x188, NAMES = 0x1c8, NAME = 0x28 };
    const auto all = [] {
        if (!at<void *>(ALL))
            if (void *const room = memory(SIZE)) tell(0x6e9d70, room, 0u);
        return at<void *>(ALL);
    };
    const int32_t many = tell(0x6e99b0, all(), in(self, KIND), in(self, GROUP_OF));
    tell(0x6a0b20, in<void *>(self, LIST), many);
    for (int32_t i = 0; i < many; i++) {
        void *const its = tell<void *>(0x6e9a40, all(), in(self, KIND), in(self, GROUP_OF), i);
        Text name;
        const Block &given = *ask<const Block *>(its, NAME, &name);
        void *const list = in<void *>(self, LIST);
        text_shared(in<Block *>(list, NAMES)[i], given);
        of(0x6a0560, list);
    }
}

// ---- 0x914660 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall drops_made(uint8_t *self) {   // of water: the pictures that they are drawn with are found by name
    g_repeats_zzzzzi++;
    enum : uint32_t { TABLE = 0xf7d0e4, KIND = 0x10ec9e4, PICTURES = 0x13d0e04, DROP = 0xf7d0d8, WASH = 0xf7d0c8 };
    static const uint32_t DISTANCES[] = {0x5c, 0x6c, 0x7c, 0x9c};
    const auto picture = [](uint32_t name) {
        const Text its(byte_letters((const char *)(uintptr_t)name));
        return tell(0xbdf160, at<void *>(PICTURES), &its);
    };
    tell(0xcd2b30, self, at(KIND));
    in(self, 0) = TABLE;
    memset(self + 8, 0, 0x1c);
    in(self, 0x24) = picture(DROP);
    in(self, 0x28) = picture(WASH);
    memset(self + 0x2c, 0, 0x14);
    for (uint32_t i = 0; i < sizeof(DISTANCES) / sizeof(*DISTANCES); i++) in<float>(self, DISTANCES[i]) = FURTHEST;
    return self;
}

// ---- 0xb7c480 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall herd_made(uint8_t *self) {   // as what is asked for has it
    g_repeats_zzzzzi++;
    enum : uint32_t { SIZE = 0x1b0, SMALL = 0xf270b8, PLACE = 0xa0, SECOND_PLACE = 0xb0, WHERE = 0xc0, HAS_SECOND = 0xc4, NUMBER = 0xc8, IS_NUMBERED = 0xcc, IS_CHANGED = 0xcd, KIND = 0xe0, OWNER = 0xf0 };
    uint8_t *its = (uint8_t *)memory(SIZE);
    if (its) its = tell<uint8_t *>(0xb6a000, its, 0u, 0u, 0u, (uint32_t)(*of<const float *>(0xb7a600, self) < at<const float>(SMALL)));
    if (self[IS_NUMBERED]) tell(0xb69dc0, its, in(self, NUMBER));
    else {
        ask(its, 0x38, self + PLACE, in(self, WHERE));
        if (self[HAS_SECOND]) ask(its, 0x3c, self + SECOND_PLACE);
    }
    its[0xd5] = self[0xce], its[0xd4] = self[0xcf], in(its, 0xd8) = in(self, 0xd0);
    ask(its, 0x44, self + KIND);
    ask(its, 0x48, other<ANIMAL>(self, OWNER));
    self[IS_CHANGED] = 0;
    return its;
}

// ---- 0x58bab0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Group { int32_t many; uint8_t *all; uint8_t has_last; };
const void *__thiscall stand_of(uint8_t *self, int32_t which, uint32_t, void *place) {   // where a guest may stand, by its number along the track; and where the piece is
    g_repeats_zzzzzi++;
    enum : uint32_t { TRACK = 4, DESIGN = 0x40, ITS_DESIGN = 0x94, FLAGS = 0x18, HAS_MORE = 0x400000, VERSION = 0xe4, STANDS = 0xe8, SIZE = 0x24, NOTHING = 0x12f5420, IS_KNOWN = 0x12f5444 };
    const auto last = [self] { return of<uint8_t *>(0x5d4f70, in<void *>(self, TRACK)); };
    for (uint8_t *piece = of<uint8_t *>(0x5d4f10, in<void *>(self, TRACK)); piece; piece = piece_before(piece)) {
        uint8_t *const design = ask<uint8_t *>(piece + DESIGN, ITS_DESIGN);
        if (!(in(design, FLAGS) & HAS_MORE) || in<int32_t>(design, VERSION) < 2) break;
        const Group *const stands = in<const Group *>(design, STANDS);
        if (!stands) break;
        const int32_t many = stands->many - !stands->has_last;   // (its last is the first of the next, but for the last piece)
        if (which < many + (piece == last())) {
            if (place) {
                uint32_t its[16];
                memcpy(place, tell<const void *>(0x5c0720, piece, its), sizeof(its));
            }
            return stands->all + which * SIZE;
        }
        which -= stands->many - !stands->has_last;
        if (piece == last()) break;
    }
    at<uint32_t>(IS_KNOWN) |= 1;
    return (const void *)NOTHING;
}

// ---- 0xaf2e40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_ended(uint8_t *self) {   // with its lists and what it has made
    g_repeats_zzzzzi++;
    enum : uint32_t { FIRST = 0x4c, SECOND = 0x54, ITS = 0x5c, SHOWS = 0x1341354, NAME = 0xb0, SIZE = 0x1c, ENDS = 0x4a47a0 };
    const auto list_ended = [self](uint32_t which) {
        if (void *const all = in<void *>(self, which)) many_ended(all, SIZE, ENDS);
        in(self, which) = 0;
    };
    tables_set(self, {{0, 0xf96870}, {4, 0xf9686c}, {0x40, 0xf96864}});
    list_ended(SECOND), in(self, SECOND + 4) = 0;
    list_ended(FIRST), in(self, FIRST + 4) = 0;
    deleted(other<SHOWS>(self, ITS));
    let_go(in<Block>(self, NAME));
    reference_gone(self, 0x9c);
    reference_gone(self, 0x78);
    reference_gone(self, ITS);
    list_ended(SECOND);
    list_ended(FIRST);
    of(0xcd2b50, self + 0x40);
    of(0x800940, self);
}

// ---- 0x5f22f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_let_go(uint8_t *self, uint8_t *piece) {   // of a track: those beside it are joined; if the track began with it, it begins with the one after
    g_repeats_zzzzzi++;
    enum : uint32_t { STARTS = 0x40, FIRST = 0x48, SECOND = 0x64, WHICH = 0x11c, PIECE_OF = 0x12f565c, TABLE = 0xf3fae0, SIZE = 0x1c };
    const int32_t which = in<int32_t>(piece, WHICH);
    void *const after = of<void *>(0x5eb8f0, piece), *const before = of<void *>(0x5eb950, piece);
    if (after) tell(0x5ed140, after, before);
    if (before) tell(0x5ed090, before, after);
    const auto start = [=] { return which == -2 ? self + FIRST : which == -1 ? self + SECOND : in<uint8_t *>(self, STARTS) + which * SIZE; };
    if (piece == other<PIECE_OF>(start(), 0)) kept_anew(start(), TABLE, after, 0x5eb9b0);
}

// ---- 0x5cbe70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lift_turned(uint8_t *self, int32_t way) {   // to go another way, as its design has a speed for it
    g_repeats_zzzzzi++;
    enum : uint32_t { PIECE_AT = 0x40, DESIGN = 0x94, FLAGS = 0x18, IS_ONE_WAY = 0x100, HAS_MORE = 0x400000, VERSION = 0xe4, STATE = 0x21c, SPEED = 0x220, WAY = 0x228 };
    enum State : uint32_t { STILL = 0, BACK = 2, OVER = 9 };
    const auto design = [self] { return ask<uint8_t *>(self + PIECE_AT, DESIGN); };
    const auto speed = [](uint8_t *its, int32_t which) {   // (-1: none)
        const int32_t many = in<int32_t>(its, 0x8c);
        const bool are_here = !(in(its, FLAGS) & HAS_MORE) || in(its, VERSION) == 1;
        if (are_here) return which < 9 ? in<int32_t>(its, 0x8c + which * 4) : -1;
        return which < many ? in<const int32_t *>(its, 0x90)[which] : -1;
    };
    const auto set = [self](int32_t to) {
        tell(0x5c9640, self, of(0x5bd960, (void *)(uintptr_t)to));
        of(0x5c1070, self);
    };
    if (!way && in(design(), FLAGS) & IS_ONE_WAY) return;
    if (in<int32_t>(self, WAY) == way) return;
    const int32_t was = in<int32_t>(self, SPEED);
    in<int32_t>(self, WAY) = way;
    if (was < 0) {
        set(way);
        return;
    }
    if ((!way && in(self, STATE) == BACK && speed(design(), 3) < 0) || (way == 1 && in(self, STATE) == STILL && speed(design(), 1) < 0)) {
        const int32_t which = of(0x5bd920, in<void *>(self, WAY));
        if (speed(design(), which) == in<int32_t>(self, SPEED)) in(self, STATE) = which;
        return;
    }
    if (way == 4 || (!way && in(self, STATE) == OVER)) set(way);
}

// ---- 0xa06110 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall fits_any(uint8_t *self, int32_t many) {   // whether a design may be put together with one of those that are here
    g_repeats_zzzzzi++;
    enum : uint32_t { DESIGN = 0x9c, KIND = 0x48, IS_ANY = 0x13, ALL = 0x4c, HOW = 0x54, SHOWN = 0x5c, SHOWN_MANY = 0x64, FITS = 0x68, WITH = 0x6c, SIZE = 0x14 };
    const bool is_free = called<uint8_t *>(0x40ea40)[0x14];
    uint8_t &fits = self[FITS];
    void **const with = &in<void *>(self, WITH);
    for (int32_t i = 0; i < many && !fits; i++) {
        uint8_t *const part = with[i] ? part_in(with[i], ATTRACTION) : nullptr;
        if (!part || !in<void *>(part, DESIGN)) continue;
        const bool is_any = is_free && in(in<void *>(part, DESIGN), KIND) == IS_ANY;
        for (int32_t j = 0; j < in<int32_t>(self, SHOWN_MANY) && !fits; j++) {
            uint8_t *const its = part_of(in<uint8_t *>(self, ALL) + in<const int32_t *>(self, SHOWN)[j] * SIZE + 4, ATTRACTION);
            if (is_any) {
                const uint32_t kind = in(in<void *>(its, DESIGN), KIND);
                if (kind == 4 || kind == 0x22) continue;
            }
            if (((uint8_t(__fastcall *)(void *, void *, uint32_t, uint32_t))0x85eee0)(part + DESIGN, inside(its, DESIGN), in(self, HOW), in(self, HOW + 4))) fits = 1;
        }
    }
}

// ---- 0x9ea680 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__stdcall weather_said(Block *to, const uint8_t *weather) {   // its name, in the player's own language
    g_repeats_zzzzzi++;
    enum : uint32_t { KIND = 0x10, NOT_KNOWN = 0xf86100 };
    static const uint32_t NAMES[] = {0x12faf78, 0x12f9c54, 0x12fb2f8, 0x12fe4a4, 0x1303a48, 0x13019cc, 0x12fb49c};
    const uint32_t kind = in((void *)weather, KIND);
    *to = kind < sizeof(NAMES) / sizeof(*NAMES) ? wide_or_none(at<const uint16_t *>(NAMES[kind])) : wide_text((const char *)NOT_KNOWN);
    return to;
}

// ---- 0x82a4e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Sounds { int32_t many; void **all; uint32_t unknown; const uint32_t *length; };
void __thiscall sounds_set(uint8_t *self, const Sounds *sounds, uint32_t given, uint8_t is_later) {   // all of them go round, or none
    g_repeats_zzzzzi++;
    enum : uint32_t { GOES_ROUND = 8, LENGTH = 0x40, TITLE = 0xf76b48, MESSAGE = 0xf76b28 };
    in<const Sounds *>(self, 0) = sounds;
    in(self, 4) = given;
    if (!is_later) in(self, LENGTH) = *sounds->length;
    bool is_known = false;
    for (int32_t i = 0; i < sounds->many; i++) {
        void *const one = sounds->all[i];
        if (!one) continue;
        const uint8_t goes_round = of<uint8_t>(0xce45e0, one);
        if (!is_known) {
            is_known = true;
            in(self, GOES_ROUND) = goes_round != 0;
        } else if ((uint8_t)(in(self, GOES_ROUND) & 1) != goes_round) {
            const Text title(wide_text((const char *)TITLE)), message(wide_text((const char *)MESSAGE));
            ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title);
        }
    }
}

// ---- 0xa2b5f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall bar_placed(uint8_t *self) {   // in the place of its name on the screen, instead of what was there; it ends if there is no such place
    g_repeats_zzzzzi++;
    enum : uint32_t { NAME = 0xb4, PLACE = 0xbc, SCREEN = 0x1342788, PLACES = 0x5c, BAR = 0x40, NOTHING = 0xf264ad, IS_SHOWN = 0x8c, IS_WAITING = 0x8d };
    enum : uint32_t { HAS = 0x6c, FLAGS = 0x28, IS_SIZED = 3, IS_CHANGED = 0x20, WIDE = 0x64, HIGH = 0x68 };   // (of a place)
    struct Named {
        uint32_t words[2];
        uint8_t *its;
        uint32_t more[4];
        explicit Named(const Block &name) {
            const Bytes narrow(name);
            tell(0x7fcaa0, this, &narrow, at<uint8_t *>(SCREEN) + PLACES, 0u);
        }
        ~Named() { of(0xbd1880, this); }
    } named(in<Block>(self, NAME));
    if (!tell<uint8_t>(0xbd1420, &named, 0u)) {
        deleted(self);
        return;
    }
    const auto place = [self]() -> uint8_t *& { return in<uint8_t *>(self, PLACE); };
    place() = named.its;
    if (void *const was = in<void *>(place(), HAS)) {
        ((void(__fastcall *)(void *, void *))0x8057d0)(was, self);
        deleted(in<void *>(place(), HAS));
    }
    in<void *>(place(), HAS) = self;
    if (place()[FLAGS] & IS_SIZED) in(place(), FLAGS) |= IS_CHANGED;
    tell(0x9812f0, self + BAR, in(place(), WIDE), in(place(), HIGH));
    tell(0x9828e0, self + BAR, 7u, wide_text((const char *)NOTHING));
    self[IS_WAITING] = 0;
    self[IS_SHOWN] = 1;
}

// ---- 0x8df9d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall tab_shown(uint8_t *self) {   // the first has the lists, the others not
    g_repeats_zzzzzi++;
    enum : uint32_t { TAB = 0x100, BUTTONS = 0x17c, LISTS = 0x1cc, NAMES = 0x1ec, MORE = 0x20c, SHOW = 0x6b0990, HIDE = 0x6afc20, SCROLL = 0xf0 };
    static const uint8_t BUTTON_OF[] = {0, 2, 1};   // (by its tab)
    const uint32_t tab = in(self, TAB);
    if (tab < 3) {
        for (uint32_t i = 0; i < 3; i++) tell(0x67a580, in<void *>(self, BUTTONS + i * 4), (uint32_t)(i == (tab == 0 ? 0u : tab == 1 ? 1u : 2u)));
        const uint32_t how = tab ? HIDE : SHOW;
        void *const more = in<void *>(self, MORE);
        for (uint32_t i = 0; i < 8; i++) {
            of(how, in<void *>(self, LISTS + i * 4));
            of(how, in<void *>(self, NAMES + i * 4));
        }
        of(how, more);
    }
    ask(self, SCROLL, 4.0f);
}

// ---- 0x9d8210 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall tiles_copied(uint8_t *self, uint8_t *from) {   // each with a reference to a copy of what the other's has
    g_repeats_zzzzzi++;
    enum : uint32_t { KIND = 0x13ce454, ALL = 0x40, SIZE = 0x44, SIZE_TO = 0x48, MANY = 0x4c, IS_NEW = 0x50, ITEM = 0x20, HAS = 0x13ce47c, COPY = 0x1c, TABLE = 0xf7ff14 };
    tell(0x800a80, self, at(KIND), 0u, 0u);
    tables_set(self, {{0, 0xf80090}, {4, 0xf8008c}, {ALL, 0}, {SIZE, 0}});
    in(self, SIZE_TO) = in(from, SIZE_TO), in(self, MANY) = in(from, MANY), self[IS_NEW] = from[IS_NEW];
    tell(0x991f50, self + ALL, in(from, SIZE));
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const its = in<uint8_t *>(from, ALL) + i * ITEM;
        in(in<uint8_t *>(self, ALL), i * ITEM) = in(its, 0);
        void *const copy = ask<void *>(other<HAS>(its, 4), COPY);
        kept_anew<true>(in<uint8_t *>(self, ALL) + i * ITEM + 4, TABLE, copy, 0x98a550);
    }
    return self;
}

// ---- 0x543be0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall torch_lit(uint8_t *self) {   // a guest's lights, by what it does
    g_repeats_zzzzzi++;
    enum : uint32_t { OWNER = 0xf0, LIGHT = 0x12c, BEAM = 0x130, BEAM_WAY = 0x134, DOES = 0x38c, LOOKS = 0x394, SHAPE = 0x6f4, WIDEST = 0xf2705c, HIDE = 0x6afc20, SHOW = 0x6b0990 };
    static const uint32_t OTHERS[] = {0x114, 0x11c, 0x120, 0x128};
    uint8_t *const owner = in<uint8_t *>(self, OWNER);
    const uint32_t does = owner ? in(owner, DOES) : 0;
    if (void *const light = in<void *>(self, LIGHT)) {
        void *const beam = in<void *>(self, BEAM);
        if (owner && of<uint8_t>(0xbb41f0, (void *)(uintptr_t)does)) {
            of(HIDE, light);
            of(HIDE, beam);
            const uint8_t *const shape = in<const uint8_t *>(owner, SHAPE);
            float wide = in<float>((void *)shape, 0x108);
            if ((does == 7 || does == 8) && wide > at<const float>(WIDEST)) wide = 2;
            if (called<uint8_t *>(0x40e4c0)[0x14]) tell(0x6a82d0, beam, 1.0f, 1000.0f, in((void *)shape, 0x110));
            else tell(0x6a82d0, beam, wide, in((void *)shape, 0x10c), in((void *)shape, 0x110));
            in(self, BEAM_WAY) = in(owner, LOOKS);
            tell(0x6a8300, beam, self + BEAM_WAY);
        } else {
            of(SHOW, light);
            of(SHOW, beam);
        }
    }
    for (uint32_t i = 0; i < 4; i++)
        if (void *const one = in<void *>(self, OTHERS[i])) of(owner && does == 4 ? SHOW : HIDE, one);
}

// ---- 0xc339e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall list_window_made(uint8_t *self, uint32_t a, uint32_t kind, uint32_t given) {   // named as its kind is, with one row for the name
    g_repeats_zzzzzi++;
    enum : uint32_t { TABLE = 0xfb07b8, ALL = 0x110, IS_CHANGED = 0x128, KIND = 0x12c, ROW = 0x100, ROW_SIZE = 0xf0, BLACK = 0xff000000 };
    tell(0xc33730, self, 0u, 0u, given);
    in(self, 0) = TABLE;
    Listed *const ends = &in<Listed>(self, ALL);
    ends[0] = {&ends[1], nullptr, nullptr}, ends[1] = {nullptr, &ends[0], nullptr};
    self[IS_CHANGED] = 0;
    in(self, KIND) = kind;
    char *const name = tell<char *>(0xc326a0, self, a, kind);
    {
        const Text title(wide_letters(name));
        tell(0xc60e60, self, &title);
    }
    void *row = memory(ROW_SIZE);
    if (row) {
        const Text text(wide_letters(name));
        row = tell<void *>(0xc661d0, row, &text, (uint32_t)BLACK, 0u);
    }
    in<void *>(self, ROW) = row;
    destroyed(name);
    return self;
}

// ---- 0xbe2250 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Codes {   // what is being made shorter, two bytes at a time
    uint8_t unknown[0x210];
    uint16_t out[0x400];
    uint32_t out_many;
    uint8_t unknown_a14[0x204];
    uint32_t bits, most_bits;
    const uint8_t *from[0x400];
    uint16_t known[0x400];
    uint32_t known_many;
};
static_assert(offsetof(Codes, out_many) == 0xa10 && offsetof(Codes, bits) == 0xc18 && offsetof(Codes, from) == 0xc20 && offsetof(Codes, known) == 0x1c20 && offsetof(Codes, known_many) == 0x2420);
uint16_t __thiscall code_of(Codes *self, const uint8_t *of_what) {   // one that is known, or a new one, put out with how many bits it stands for
    g_repeats_zzzzzi++;
    enum : uint32_t { SORT = 0xc000, KNOWN = 0x4000, BITS = 0x10f2ba8 };
    const uint32_t before = tell(0xbe1bd0, self, of_what);
    if ((before & SORT) <= KNOWN) return before;
    const uint8_t kind = of_what[2], times = of_what[3];
    const uint32_t bits = !times ? at<uint32_t>(BITS + kind * 4) : times == 1 ? 16 : times > 0x7f ? (times - 0x7f) * at<uint32_t>(BITS + kind * 4) + 4 : 0;
    const uint16_t code = (uint16_t)self->bits | KNOWN;
    self->bits += bits;
    if (self->bits > self->most_bits) self->most_bits = self->bits;
    static const uint8_t SHORT[][2] = {{4, 8}, {8, 7}, {12, 6}, {16, 5}, {36, 4}, {48, 3}, {64, 2}};   // (these have a word of their own)
    bool is_short = false;
    for (uint32_t i = 0; i < 7; i++)
        if (SHORT[i][0] == bits) {
            tell(0xbdc5c0, self, (uint32_t)SHORT[i][1]);
            is_short = true;
        }
    if (!is_short) {
        self->out[self->out_many++] = 1;
        self->out[self->out_many++] = bits;
    }
    self->out[self->out_many++] = code;
    self->out[self->out_many++] = before;
    self->from[self->known_many] = of_what;
    self->known[self->known_many++] = code;
    return code;
}

// ---- 0xa2c410 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall missing_named(uint8_t *self, Block *to) {   // the names of those that have no place, one after another
    g_repeats_zzzzzi++;
    enum : uint32_t { MANY = 0x1c, ALL = 0x20, PLACE = 0xbc, NAME = 0xb4, SPACE = 0xf28e54 };
    Text all(no_wide_text());
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const one = in<uint8_t **>(self, ALL)[i];
        if (in(one, PLACE)) continue;
        Text name;
        const Block &its = *joined(in<Block>(one, NAME), &name.block, (const char *)SPACE);
        added(all.block, its);
    }
    *to = all.shared();
    return to;
}

// ---- 0x59de70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_added(uint8_t *self, uint8_t *piece) {   // to a track, whose ends it may become; those that wait to hear are told
    g_repeats_zzzzzi++;
    enum : uint32_t { HEARD = 0xb8, FIRST = 0x6c, LAST = 0x88, IS_CHANGED = 0xd8, TABLE = 0xf3b08c, KEEP = 0x560f00, TOLD = 0xc };
    const auto before = [piece] { return of<void *>(0x5d4a90, piece); };
    const auto after = [piece] { return of<void *>(0x5d49d0, piece); };
    for (Listed *one = or_none(in<Listed *>(self, HEARD)); one;) {
        Listed *const next = or_none(one->next);
        ask(one->thing, TOLD, piece);
        one = next;
    }
    if (before()) {
        void *const its = after();
        tell(0x5d7c70, before(), its);
    } else {
        kept_anew(self + FIRST, TABLE, after(), KEEP);
        self[IS_CHANGED] = 1;
    }
    if (after()) {
        void *const its = before();
        tell(0x5d7bc0, after(), its);
    } else kept_anew(self + LAST, TABLE, before(), KEEP);
}

// ---- 0xaf2560 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall soaked_bar_made(uint8_t *self, uint8_t *maker, uint32_t) {   // how wet a guest is, over them
    g_repeats_zzzzzi++;
    enum : uint32_t { GUEST = 0xf4, HEIGHT = 0xf0, PICTURE = 0x110, KIND = 0x1303cfc, BAR = 0xf309e0, FRAME = 0xf84278 };
    tell(0x9b2340, self, 0u, 0u);
    tables_set(self, {{0, 0xf966c8}, {4, 0xf966b4}, {0xd4, 0xf966a8}});
    in_place::reference_null((uint32_t *)(self + GUEST));
    in(self, GUEST) = 0xf308c0, in(self, GUEST + 0x14) = 0, self[GUEST + 0x18] = 1;
    ::made_known(maker, 0x13ce604, 0x13ce5c4, 0);
    void *const room = memory(0x1c);
    in<void *>(self, PICTURE) = room ? tell<void *>(0x41cb90, room, (uint32_t)BAR, (uint32_t)KIND, 1u) : nullptr;
    uint32_t frame[7];
    tell(0x6b0230, self, tell(0x41cb90, frame, (uint32_t)FRAME, (uint32_t)KIND, 1u), 0u);
    of(0xbd1880, frame);
    in(self, HEIGHT) = 4;
    return self;
}

// ---- 0x5831c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall attraction_ended(uint8_t *self) {   // what is shown of it is let go
    g_repeats_zzzzzi++;
    enum : uint32_t { SHAPE = 0x24c, PLACE = 0x240, MADE = 0x20c, SHOWS = 0x1313c60, FLAGS = 0x1103b6c, ALL = 0x1313c88, LIST = 0xf264b0 };
    tables_set(self, {{0, 0xf3c2c8}, {4, 0xf3c2b4}, {0x11c, 0xf3c2ac}, {0x124, 0xf3c2a4}});
    if (void *const shape = in<void *>(self, SHAPE)) {
        if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
        in(self, SHAPE) = 0;
    }
    unlink(&in<Node>(self, PLACE));
    deleted(in<void *>(self, MADE));
    of(0x8dd710, one_of(SHOWS, 0x88, 0x8dd190));
    at<uint8_t *>(FLAGS)[0x66a] = 0;
    of(0x8e4070, at<void *>(ALL));
    static const uint32_t LISTS[] = {0x170, 0x128};
    for (uint32_t i = 0; i < 2; i++) {
        in(self, LISTS[i]) = LIST;
        of(0xbd36c0, self + LISTS[i]);
    }
    of(0xcd2b50, self + 0x11c);
    of(0x5f7b70, self);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa04420[] = {0x6a, 0xff, 0x68, 0xa0, 0x88, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::ModelKept", 0xa04420, first_0xa04420, (&model_kept), &g_repeats_zzzzzi);
static const uint8_t first_0x6eb470[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x4e, 0x68, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::ChoicesListed", 0x6eb470, first_0x6eb470, (&choices_listed), &g_repeats_zzzzzi);
static const uint8_t first_0x914660[] = {0x6a, 0xff, 0x68, 0xb4, 0x92, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::DropsMade", 0x914660, first_0x914660, (&drops_made), &g_repeats_zzzzzi);
static const uint8_t first_0xb7c480[] = {0x6a, 0xff, 0x68, 0x2b, 0x7d, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::HerdMade", 0xb7c480, first_0xb7c480, (&herd_made), &g_repeats_zzzzzi);
static const uint8_t first_0x58bab0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x89, 0x4c, 0x24};
REWRITE("RepeatsZZZZZI::StandOf", 0x58bab0, first_0x58bab0, (&stand_of), &g_repeats_zzzzzi);
static const uint8_t first_0xaf2e40[] = {0x6a, 0xff, 0x68, 0x87, 0xdb, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::RideEnded", 0xaf2e40, first_0xaf2e40, (&ride_ended), &g_repeats_zzzzzi);
static const uint8_t first_0x5f22f0[] = {0x6a, 0xff, 0x68, 0x08, 0x69, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::PieceLetGo", 0x5f22f0, first_0x5f22f0, (&piece_let_go), &g_repeats_zzzzzi);
static const uint8_t first_0x5cbe70[] = {0x56, 0x57, 0x8b, 0x7c, 0x24, 0x0c, 0x85, 0xff, 0x8b, 0xf1, 0x75, 0x18, 0x8b, 0x46};
REWRITE("RepeatsZZZZZI::LiftTurned", 0x5cbe70, first_0x5cbe70, (&lift_turned), &g_repeats_zzzzzi);
static const uint8_t first_0xa06110[] = {0x83, 0xec, 0x0c, 0x57, 0x8b, 0xf9, 0xe8, 0x25, 0x89, 0xa0, 0xff, 0x8a, 0x40, 0x14};
REWRITE("RepeatsZZZZZI::FitsAny", 0xa06110, first_0xa06110, (&fits_any), &g_repeats_zzzzzi);
static const uint8_t first_0x9ea680[] = {0x6a, 0xff, 0x68, 0xd8, 0x6e, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::WeatherSaid", 0x9ea680, first_0x9ea680, (&weather_said), &g_repeats_zzzzzi);
static const uint8_t first_0x82a4e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xd6, 0xf1, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::SoundsSet", 0x82a4e0, first_0x82a4e0, (&sounds_set), &g_repeats_zzzzzi);
static const uint8_t first_0xa2b5f0[] = {0x6a, 0xff, 0x68, 0x5b, 0xc4, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::BarPlaced", 0xa2b5f0, first_0xa2b5f0, (&bar_placed), &g_repeats_zzzzzi);
static const uint8_t first_0x8df9d0[] = {0x51, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x00, 0x01, 0x00, 0x00, 0x83, 0xe8};
REWRITE("RepeatsZZZZZI::TabShown", 0x8df9d0, first_0x8df9d0, (&tab_shown), &g_repeats_zzzzzi);
static const uint8_t first_0x9d8210[] = {0x6a, 0xff, 0x68, 0xbb, 0x52, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::TilesCopied", 0x9d8210, first_0x9d8210, (&tiles_copied), &g_repeats_zzzzzi);
static const uint8_t first_0x543be0[] = {0x51, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xf0, 0x00, 0x00, 0x00, 0x85, 0xc0, 0x74};
REWRITE("RepeatsZZZZZI::TorchLit", 0x543be0, first_0x543be0, (&torch_lit), &g_repeats_zzzzzi);
static const uint8_t first_0xc339e0[] = {0x6a, 0xff, 0x68, 0x1a, 0x04, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::ListWindowMade", 0xc339e0, first_0xc339e0, (&list_window_made), &g_repeats_zzzzzi);
static const uint8_t first_0xbe2250[] = {0x83, 0xec, 0x08, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x55, 0x56, 0x53, 0x8b, 0xf1, 0xe8};
REWRITE("RepeatsZZZZZI::CodeOf", 0xbe2250, first_0xbe2250, (&code_of), &g_repeats_zzzzzi);
static const uint8_t first_0xa2c410[] = {0x6a, 0xff, 0x68, 0x89, 0xc6, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::MissingNamed", 0xa2c410, first_0xa2c410, (&missing_named), &g_repeats_zzzzzi);
static const uint8_t first_0x59de70[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x80, 0x25, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::PieceAdded", 0x59de70, first_0x59de70, (&piece_added), &g_repeats_zzzzzi);
static const uint8_t first_0xaf2560[] = {0x6a, 0xff, 0x68, 0xb1, 0xd9, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::SoakedBarMade", 0xaf2560, first_0xaf2560, (&soaked_bar_made), &g_repeats_zzzzzi);
static const uint8_t first_0x5831c0[] = {0x6a, 0xff, 0x68, 0xb8, 0x0a, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZI::AttractionEnded", 0x5831c0, first_0x5831c0, (&attraction_ended), &g_repeats_zzzzzi);
