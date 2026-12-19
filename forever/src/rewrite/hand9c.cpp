// Hand-written rewrites, batch 9c: texts (messages, names, language and flag names), the other C source writer and the pool squares' edges. Tests in
// tools/equiv/tests/hand9c.inc.
#include "game_text.h"
#include "source_text.h"
#include <initializer_list>
#include <string.h>

// ---- DataExport::WriteDefines(this, out, data) (0xC4A710): packed values written out as C #defines ------------------------
// As WriteArrays (hand9.cpp: the same values, kinds and data), but every name in capitals. First the size of each declared list
// whose length the data holds (any other list stops at a breakpoint; a single value needs nothing). Then each value: a
// list as its size and a define for every element, "<NAME>_<place>", a single one as "<NAME>". These names start with "_".
// Two slips of the game's are kept: a list of 32-bit values has its length read from the wrong place (the byte at its
// place counted in dwords), and a list of bits has its size's name a "_" short.
namespace {
// the text held there made the holder's own (a copy, when others hold it too), to be changed
inline void own(Text9 *&held) {
    Text9 *const shared = held;
    if ((int32_t)shared->pad0 <= 1) return;
    shared->pad0--;
    Text9 *const copy = (Text9 *)((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x10);
    held = copy ? ((Text9 * (__thiscall *)(Text9 *, const char *, uint32_t))0xbcfa40)(copy, shared->chars, shared->length) : nullptr;
}
inline char &changed_char(Text9 *&held, uint32_t at) {   // (the text grows to have it)
    own(held);
    if (at >= held->length) {
        ((void(__thiscall *)(Text9 **, uint32_t))0xbd02b0)(&held, at + 1);
        held->length = at + 1;
    }
    return held->chars[at];
}
inline char capital(char c) { return (char)((int(__cdecl *)(int))0xdded5c)(c); }
inline void let_go(Text9 *t) { let_go((TextBlock *)t); }
}   // namespace
static volatile long g_define_writes;
static void __fastcall write_defines(const Export9 *self, void *, Text9 **out, const uint8_t *data) {
    g_define_writes++;
    SourceText9 text = {out};
    Bits9 bits = {data, 0};
    for (uint32_t i = 0; i < self->declared_count; i++) {
        const uint32_t many = self->declared_kinds[i] >> 8;
        if (many > 0x7f) asm volatile("int3");
        if (many != 1) continue;
        const uint32_t length = (uint8_t)bits.take(8);
        Text9 *name = const_cast<Text9 *>(self->declared_names[i]);
        name->pad0++;
        for (uint32_t k = 0; k < name->length; k++) {
            char &c = changed_char(name, k);
            c = capital(c);
        }
        text << "#define _" << name << "_SIZE " << (int32_t)length << "\n";
        let_go(name);
    }
    for (uint32_t i = 0; i < self->count; i++) {
        Text9 *name = ((Text9 * (__fastcall *)(uint8_t)) 0xbd0520)(1);   // (the shared empty text)
        Text9 *&plain = const_cast<Text9 **>(self->names)[i];
        ((void(__thiscall *)(Text9 **, uint32_t))0xbd0350)(&name, plain->length + 1);
        changed_char(name, 0) = '_';
        for (uint32_t k = 0; k < plain->length; k++) {
            own(plain);
            const char *const from = plain->chars + k;
            char &to = changed_char(name, k + 1);
            to = capital(*from);
        }
        const uint32_t type = self->kinds[i] & 0xff, many = self->kinds[i] >> 8;
        if (type == 2 || type == 0x1d || type == 0x25) {
            const uint32_t size = type == 2 ? 1 : type == 0x1d ? 32 : 8, length_size = size == 32 ? 32 : 8;
            if (many > 0x7f) {
                bits.align(length_size);
                const uint32_t length = (uint32_t)(int8_t)data[bits.at / length_size];
                bits.at += length_size;
                text << (size == 1 ? "#define " : "#define _") << name << "_SIZE " << (int32_t)length << "\n";
                for (uint32_t k = 0; k < length; k++) text << "#define " << name << "_" << (int32_t)k << " " << bits.take(size) << "\n";
                bits.at += (many - 0x7f - length) * size;
            } else {
                bits.align(size);
                text << "#define " << name << " " << bits.take(size) << "\n";
            }
        } else {
            asm volatile("int3");
        }
        let_go(name);
    }
    text << "\n";
}
static const uint8_t write_defines_original[] = {0x6a, 0xff, 0x68, 0x17, 0x1a, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("DataExport::WriteDefines", 0xc4a710, write_defines_original, &write_defines, &g_define_writes);

// ---- CoasterCondition::Describe(this, out, part) (0x6D1540): one part of what a coaster condition says -------------------
// thiscall, ret 8; gives out. The game's texts say %CLASS% for what is counted: "Flumes" when bits 6 to 8 of +0x70 are 1, else
// "Coasters". How many are wanted is at +0x74; flag 0x20 of +0x70 changes which texts are used.
//   part 0: with the flag one text; without it the text for 1, 2 or 3, or a text, the number and a text for more;
//   part 1: with the flag the texts for 1, 2 or 3 or more likewise; without it what 0x6D6CA0 says;
//   part 2: with the flag what 0x6D6CA0 says; without it nothing. Any other part: nothing.
namespace {
struct CoasterCondition {
    uint8_t pad0[0x70];
    uint32_t flags;
    int32_t wanted;
};
// the game's text of that name, with %CLASS% replaced in the name (0xCD25C0), looked up as bytes (0xBD01C0)
struct ClassText {
    const Text find, name;
    Text replaced, bytes;
    const GameTextRef ref;
    ClassText(uint32_t key, const Text &what)
        : find(wide_text("%CLASS%")), name(wide_text((const char *)(uintptr_t)key)), replaced(), bytes(), ref(fill(what)) {}
    const Text &fill(const Text &what) {
        ((Text * (__fastcall *)(Text *, const Text *, const Text *, const Text *))0xcd25c0)(&replaced, &name, &find, &what);
        ((Text * (__thiscall *)(Text *, const Text *))0xbd01c0)(&bytes, &replaced);
        return bytes;
    }
};
void set_text(Text &to, const ClassText &from) {
    let_go(to.block);
    to.block = wide_or_none(from.ref.chars);
}
template <class Char> void append(Text &to, const Char *from) {
    uint32_t n = 0;
    while (from[n]) n++;
    ((void(__thiscall *)(Text *, uint32_t))0xbcffe0)(&to, to.block->length + n + 1);   // (room for it: the text may move)
    uint16_t *const at = to.block->wide + to.block->length;
    for (uint32_t k = 0; k < n; k++) at[k] = (uint16_t)from[k];
    at[n] = 0;
    to.block->length += n;
}
void append_number(Text &to, uint32_t format, int32_t number) {
    unsigned char digits[32];
    ((int(__cdecl *)(void *, const char *, ...))0xddcdb5)(digits, (const char *)(uintptr_t)format, number);
    append(to, digits);
}
TextBlock *describe(const CoasterCondition &self, const Text &what, bool task) {
    Text text(no_wide_text());
    static const uint32_t few_task[3] = {0xf637e4, 0xf63800, 0xf6381c}, few_state[3] = {0xf63898, 0xf638c8, 0xf638f8};
    if (self.wanted >= 1 && self.wanted <= 3) {
        set_text(text, ClassText((task ? few_task : few_state)[self.wanted - 1], what));
        return text.handed_over();
    }
    set_text(text, ClassText(task ? 0xf6385c : 0xf63964, what));
    if (task && text.block->length) append(text, (const unsigned char *)" ");
    append_number(text, task ? 0xf63858 : 0xf6395c, self.wanted);
    append(text, ClassText(task ? 0xf63838 : 0xf63928, what).ref.chars);
    return text.handed_over();
}
}   // namespace
static volatile long g_conditions_described;
static TextBlock **__fastcall condition_describe(CoasterCondition *self, void *, TextBlock **out, int32_t part) {
    g_conditions_described++;
    Text what(no_wide_text());
    const bool flumes = (self->flags & 0x1c0) == 0x40, flagged = self->flags >> 5 & 1;
    let_go(what.block);
    what.block = wide_text(flumes ? "Flumes" : "Coasters");
    if (part == 0 && flagged)
        *out = wide_or_none(ClassText(0xf6387c, what).ref.chars);
    else if (part == 0 || (part == 1 && flagged))
        *out = describe(*self, what, part == 0);
    else if (part == 1 || (part == 2 && flagged))
        ((void(__thiscall *)(CoasterCondition *, TextBlock **, uint32_t))0x6d6ca0)(self, out, 0);
    else
        *out = wide_text("");
    return out;
}
static const uint8_t condition_describe_original[] = {0x6a, 0xff, 0x68, 0xf1, 0x29, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("CoasterCondition::Describe", 0x6d1540, condition_describe_original, &condition_describe, &g_conditions_described);

// ---- Language::FromName(language, code) (0x69BA20): is the game's language (0x453630, lower-cased by 0xCD2160) the one
// Windows numbers so? stdcall, ret 8; only the number's low 10 bits count. code (when given) is set to the language's two
// letters, or to nothing for one the game doesn't know. Chinese has two names. --------------------------------------------
namespace {
struct LanguageName {
    uint32_t number, code, name;
};
const LanguageName language_names[] = {
    {0x06, 0xf5e074, 0xf5e06c}, {0x07, 0xf5e080, 0xf5e078}, {0x09, 0xf5e0dc, 0xf5e0d4}, {0x0a, 0xf5e0bc, 0xf5e0b4},
    {0x0b, 0xf5e0a4, 0xf5e09c}, {0x0c, 0xf5e0b0, 0xf5e0a8}, {0x10, 0xf5e08c, 0xf5e084}, {0x11, 0xf5e038, 0xf5e0c8},
    {0x12, 0xf529d4, 0xf5e0c0}, {0x13, 0xf5e098, 0xf5e090}, {0x14, 0xf337e0, 0xf5e060}, {0x1d, 0xf5e05c, 0xf5e054},
};
void replace(TextBlock **held, const char *with) {
    if (!held) return;
    let_go(*held);
    *held = wide_text(with);
}
bool same_text(const Text &a, const Text &b) { return !((int32_t(__thiscall *)(const Text *, const Text *))0xbce970)(&a, &b); }
}   // namespace
static volatile long g_languages_checked;
static bool __stdcall language_is(uint32_t language, TextBlock **code) {
    g_languages_checked++;
    Text current;
    ((void(__thiscall *)(Text *))0x453630)(&current);
    ((void(__thiscall *)(Text *))0xcd2160)(&current);
    replace(code, "");
    language &= 0x3ff;
    if (language == 4) {
        replace(code, (const char *)0xf5e050);
        for (const char *name : {"chinese", "schinese"})
            if (same_text(current, Text(wide_text(name)))) return true;
        return false;
    }
    for (const LanguageName &l : language_names) {
        if (l.number != language) continue;
        replace(code, (const char *)(uintptr_t)l.code);
        const Text name(wide_text((const char *)(uintptr_t)l.name));
        Text lower;
        ((Text * (__fastcall *)(Text *, const Text *))0xcd27d0)(&lower, &name);
        return same_text(current, lower);
    }
    return false;
}
static const uint8_t language_is_original[] = {0x6a, 0xff, 0x68, 0x3c, 0xc5, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Language::FromName", 0x69ba20, language_is_original, &language_is, &g_languages_checked);

// ---- Waterfall::CreationFailureText(this, reason, unused) (0x923F60): says why a waterfall can't be made, in its window ---
// thiscall, ret 8. Only when the window (+0x150) has nothing up yet (+0x28): a mark kept (+0x20), then for the reasons 2 to 17
// the window's box (0x6A6AC0) with the reason's text, over the place at +0x11C.
static volatile long g_waterfall_failures;
static void __fastcall waterfall_failure(uint8_t *self, void *, uint32_t reason, uint32_t) {
    g_waterfall_failures++;
    static const uint32_t texts[16] = {0xf7d810, 0xf7d7e8, 0xf7d7c0, 0xf7d794, 0xf7d760, 0xf7d738, 0xf7d70c, 0xf7d6e4,
                                       0xf7d6c0, 0xf7d6c0, 0xf7d694, 0xf7d660, 0xf7d62c, 0xf7d5f8, 0xf7d5c8, 0xf7d598};
    uint32_t *const window = *(uint32_t **)(self + 0x150);
    if (window[0x28 / 4]) return;
    window[0x20 / 4] = 0x25b628a;
    if (reason < 2 || reason > 17) return;
    const bool other = reason == 12;   // (marked and flagged otherwise)
    if (other) window[0x20 / 4] = 0x16cbbe9;
    TextBlock *const last = wide_text(""), *const second = wide_text("");
    const GameTextRef ref((const char *)(uintptr_t)texts[reason - 2]);
    TextBlock *const what = wide_or_none(ref.chars);
    ((void(__thiscall *)(void *, TextBlock *, TextBlock *, void *, uint32_t, TextBlock *, uint32_t))0x6a6ac0)(
        *(void **)(self + 0x150), what, second, self + 0x11c, other ? 0xc : 1, last, 0x1e);
}
static const uint8_t waterfall_failure_original[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xd9, 0x9d, 0xe6, 0x00};
REWRITE("Waterfall::CreationFailureText", 0x923f60, waterfall_failure_original, &waterfall_failure, &g_waterfall_failures);

// ---- TrackPiece::ParseFlags(this, name) (0xBB47D0): the animation a track piece's name stands for --------------------------
// thiscall, ret 4; the name is handed over. Looked for (0xBB4460) in lower case, then with the words for how the piece is
// built taken out one after another (every one of each: 0xCD23A0); its place, or 0 when none is found.
static volatile long g_track_names;
static int32_t __fastcall track_name_place(void *self, void *, TextBlock *given) {
    g_track_names++;
    const Text name(given);
    Text lower;
    ((Text * (__fastcall *)(Text *, const Text *))0xcd27d0)(&lower, &name);
    const auto look = [self, &lower] { return ((int32_t(__thiscall *)(void *, TextBlock *))0xbb4460)(self, lower.shared()); };
    static const char *const words[] = {"inv", "chain", "down", "booster", "capped", "joined_r", "joined", "_l", "_r"};
    for (const char *word : words) {
        const int32_t place = look();
        if (place != -1) return place;
        const Text nothing(wide_text("")), taken_out(wide_text(word));
        ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&lower, &taken_out, &nothing);
    }
    const int32_t place = look();
    return place != -1 ? place : 0;
}
static const uint8_t track_name_original[] = {0x6a, 0xff, 0x68, 0x36, 0xc8, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TrackPiece::ParseFlags", 0xbb47d0, track_name_original, &track_name_place, &g_track_names);

// ---- Texts::LookupA5C260(out, award) (0xA5C260): an award's name, a copy of the game's loaded text for it (nothing when it
// isn't loaded), or "Invalid Award!" past the last. fastcall; gives out. ---------------------------------------------------
static volatile long g_award_names;
static TextBlock **__fastcall award_name(TextBlock **out, uint32_t award) {
    g_award_names++;
    static const uint32_t texts[31] = {0x12ffc28, 0x12fddc0, 0x12fa3fc, 0x1305b88, 0x12fadb8, 0x12ff9a4, 0x12fcbb4, 0x12fda40,
                                       0x12fd51c, 0x1302f74, 0x130339c, 0x12ffd08, 0x12ff480, 0x13053fc, 0x1300dfc, 0x12f8f34,
                                       0x12fa9ac, 0x12fe824, 0x12f9e68, 0x12fb368, 0x12fb57c, 0x12fe370, 0x12fa9e4, 0x1302ac0,
                                       0x12fcee0, 0x1303bb4, 0x12f8efc, 0x12ffcb4, 0x12fd20c, 0x1304fd4, 0x1300fd8};
    *out = award < 31 ? wide_or_none(*(const uint16_t *const *)(uintptr_t)texts[award]) : wide_text("Invalid Award!");
    return out;
}
static const uint8_t award_name_original[] = {0x6a, 0xff, 0x68, 0xa0, 0x28, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Texts::LookupA5C260", 0xa5c260, award_name_original, &award_name, &g_award_names);

// ---- PoolComplex::ColoursAB6050(this) (0xAB6050): the edge and surface of one pool square, from what it is and what is on it --
// thiscall, no arguments. +0xE9 is a ring of 20 bytes round the square (five a side), +0xFD its 3x3 surface. Both start in
// one value, the shape (+0x120) paints its pattern on them, then the things on the square (the list at +0x1C4, each with its
// direction at +0x7C) and the neighbours' sides (0xA9F310). A pattern is written out below as it is seen: "." leaves a byte, a
// digit is its value, "#" 0xC0 and "*" 0x88. Patterns turn with a direction: 0x40, 0x80 or 0xC0 (or 1, 2 or 4) turn the
// ring by 15, 10 or 5; any other leaves it.
extern "C" int32_t __cdecl forever_grid3_rotateindex(int32_t cell, uint32_t direction);   // (hand4.cpp)
namespace {
struct PoolPattern {
    char ring[21], surface[10];
};
// shape 0: up to four parts, one a byte of +0x118 (the first 0 byte ends them): its kind in the low 3 bits, its size in the
// next 3, its direction in the top 2
const PoolPattern part_side[4] = {{"......##.#..........", "0........"}, {"...####8#0..........", "00......."},
                                  {"......#1#8#.##......", "0..0....."}, {"...###1888#.##......", "00.0....."}};
const PoolPattern part_corner[4] = {{".#1#81#8#0..........", "000......"}, {"#18881#8#0........##", "000..0..."},
                                    {".#1#811888#.##......", "0000....."}, {"88888888888#0#.0#.#1", "000000..."}};
const PoolPattern part_half[7] = {{"118881#8#0......#1#8", "000..0..0"}, {"118881#8#0...###1888", "000..0.00"},
                                  {"1188811888#.##..#1#8", "0000.0..0"}, {"#1888#1888#.##.#1#88", "0000.0.00"},
                                  {"888888888880#8#88888", "000000.00"}, {"1#8#81#8#0......#1#8", "000..0..0"},
                                  {"888888880##....#8#18", "000.00..0"}};
const PoolPattern part_three = {"1#8#81#8#0.#1#81#8#8", "000..0000"}, part_most = {"1#8#81#8#81#8#81#8#8", "0000.0000"};
// shape 5: by the low 4 bits of +0x118, 10 to 15 (the last isn't turned)
const PoolPattern channel[6] = {{"....................", "....0...."}, {".....8..............", ".0..0...."},
                                {".....8.........8....", ".0..0..0."}, {"8....8..............", ".0..00..."},
                                {"8....8....8.........", ".0.000..."}, {"8....8....8....8....", ".0.000.0."}};
const PoolPattern steps[4] = {{".....8.........4....", ".1..1..0."}, {".....4.........5....", ".2..1..0."},
                              {"..........8....4....", "...11..0."}, {"8..............4....", "....11.0."}};
const PoolPattern edge_three = {"...........#.##.###.", "........."}, edge_most = {"##.#.##.#.......#.#.", "........."},
                  edge_all = {"*#.#.*#.#.*#.#.*#.#.", "........."};

uint32_t ring_place(uint32_t at, uint32_t direction) {
    switch (direction) {
    case 1: case 0x40: return (at + 15) % 20;
    case 2: case 0x80: return (at + 10) % 20;
    case 4: case 0xc0: return (at + 5) % 20;
    default: return at;
    }
}
struct PoolSquare {
    uint8_t *ring, *surface;
    uint8_t &edge(uint32_t at, uint32_t direction) { return ring[ring_place(at, direction)]; }
    void paint(const PoolPattern &p, uint32_t direction) {
        const auto value = [](char c) { return (uint8_t)(c == '#' ? 0xc0 : c == '*' ? 0x88 : c - '0'); };
        for (uint32_t k = 0; k < 20; k++)
            if (p.ring[k] != '.') edge(k, direction) = value(p.ring[k]);
        for (uint32_t k = 0; k < 9; k++)
            if (p.surface[k] != '.') surface[forever_grid3_rotateindex((int32_t)k, direction)] = value(p.surface[k]);
    }
    // the first two places of each side: set to a value, or bits added
    void corners(uint8_t keep, uint8_t add) {
        for (uint32_t k = 0; k < 20; k += 5) ring[k] = (ring[k] & keep) | add, ring[k + 1] = (ring[k + 1] & keep) | add;
    }
};
struct PoolThing {
    PoolThing *next;
    uint32_t pad4;
    const uint32_t *what;
};
uint32_t pool_sides(const uint8_t *self) {   // a bit for every side with a neighbour
    const uint32_t *const at = (const uint32_t *)(self + 0x128);
    return ((uint32_t(__thiscall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xa9f310)(*(void **)0x13cdfe4, at[0], at[1], at[3], 3);
}
void paint_parts(PoolSquare &square, uint32_t parts) {
    for (int k = 0; k < 4 && (parts & 0xff); k++, parts >>= 8) {
        const uint32_t size = parts >> 3 & 7, direction = parts & 0xc0;
        switch (const uint32_t kind = parts & 7) {
        case 1: square.paint(part_side[size == 2 ? 1 : size == 4 ? 2 : size == 6 ? 3 : 0], direction); break;
        case 2: square.paint(part_corner[size == 2 ? 1 : size == 4 ? 2 : size >= 6 ? 3 : 0], direction); break;
        case 3:
        case 4: square.paint(part_half[size == 7 ? 4 : size % 2 == 0 ? size / 2 : kind == 3 ? 5 : 6], direction); break;
        case 5: square.paint(part_three, direction); break;
        case 6: square.paint(part_most, direction); break;
        }
    }
}
void paint_thing(PoolSquare &square, const uint32_t *what) {
    const uint32_t direction = what[0x7c / 4], kind = what[0x8c / 4], flags = what[0x88 / 4], steps_kind = what[0x90 / 4];
    if (kind == 1) {
        square.corners(0xff, 0x80);
        square.edge(15, direction) = 0xc0;
    } else if (kind == 2) {
        square.edge(15, direction) = 2;
    } else if (kind == 7) {
        for (uint32_t k : {15, 12})
            if ((square.edge(k, direction) & 0x3f) == 1) square.edge(k, direction) |= 0xc0;
        if (!(square.edge(19, direction) & 0x3f)) square.edge(19, direction) |= 0xc0;
    }
    if (flags & 0x12) square.corners(0, 0x88);
    if (flags & 0x10)
        for (uint32_t k = 3; k < 20; k += 5) square.ring[k] = 0xc0;
    static const PoolPattern one = {".............#4#.5#.", ".......1."}, two = {".....5........#4.#..", "....1..2."};
    if (steps_kind == 1) square.paint(one, direction);
    if (steps_kind == 2) square.paint(two, direction);
}
}   // namespace
static volatile long g_pools_painted;
static void __fastcall pool_paint(uint8_t *self) {
    g_pools_painted++;
    const int32_t shape = *(const int32_t *)(self + 0x120);
    const uint32_t direction = *(const uint32_t *)(self + 0x130), parts = *(const uint32_t *)(self + 0x118);
    self[0x110] = pool_sides(self) != 0;
    PoolSquare square = {self + 0xe9, self + 0xfd};
    const bool built = shape >= 5 && shape <= 9;
    memset(square.ring, shape == 0 ? 9 : built ? 0xc0 : 8, 20);
    memset(square.surface, shape == 0 ? 0xfe : built ? 0xff : 0, 9);
    if (built) square.corners(0, 0x48);
    switch (shape) {
    case 0: paint_parts(square, parts); break;
    case 2: square.paint(edge_most, direction); break;
    case 3: square.paint(edge_three, direction); break;
    case 4: square.paint(edge_all, 0); break;
    case 5:
        if ((parts & 15) >= 10) square.paint(channel[(parts & 15) - 10], (parts & 15) == 15 ? 0 : parts & 0xc0);
        break;
    case 6: case 7: case 8: case 9: square.paint(steps[shape - 6], direction); break;
    }
    for (const PoolThing *thing = *(const PoolThing **)(self + 0x1c4); thing->next; thing = thing->next) paint_thing(square, thing->what);
    const uint32_t sides = pool_sides(self);
    static const uint8_t turns[4] = {10, 5, 0, 15};
    for (uint32_t side = 0; side < 4; side++) {
        if (!(sides >> side & 1)) continue;
        for (uint32_t k : {0, 1, 16, 17, 18}) square.ring[(turns[side] + k) % 20] |= 0x40;
        for (uint32_t k : {3, 4}) square.ring[(turns[side] + k) % 20] |= 0x80;
    }
    self[0xe8] = 0;
    ((void(__thiscall *)(void *, uint32_t))0xab5e10)(self + 0x108, 0);
}
static const uint8_t pool_paint_original[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0x34, 0x01, 0x00, 0x00};
REWRITE("PoolComplex::ColoursAB6050", 0xab6050, pool_paint_original, &pool_paint, &g_pools_painted);
