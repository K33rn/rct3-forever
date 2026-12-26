// More of the same kind: things made with their names and lists, a file checked against its own sum, texts put together, an animal's next steps, the
// sides of a square gone round, a track's joins, a display put in its place.
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzh;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
Block wide_letters(const char *from) { return from ? wide_text(from) : no_wide_text(); }
Block byte_letters(const char *from) { return from ? made_by(0xbcfb10, from) : ((Block(__fastcall *)(uint32_t))0xbd0520)(1); }
const float FURTHEST = 3.4028235e38f;

// ---- 0xc3c3e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall archive_made(uint8_t *self, uint32_t named, const Block *path, uint8_t is_whole) {   // with nothing read yet
    g_repeats_zzzzzh++;
    enum : uint32_t { TABLE = 0xfb0db0, NAME = 0x20, PATH = 0x24, KINDS = 0x6c, IS_WHOLE = 0xa0, END = 0xbc };
    const uint32_t MANY = 9, SIZE = 0x18;
    of(0xc21020, self);
    in(self, 0) = TABLE;
    in<Block>(self, NAME) = byte_letters(nullptr);
    in<Block>(self, PATH) = *path;
    (*path)->holders++;
    memset(self + 0x28, 0, 8), self[0x30] = 0, memset(self + 0x34, 0, 0x10), in(self, 0x44) = ~0u, memset(self + 0x48, 0, 0x1c), self[0x64] = self[0x65] = 0, in(self, 0x68) = 0;
    uint32_t *const kinds = (uint32_t *)room_for_many(MANY * SIZE + 4);
    if (kinds) {
        *kinds = MANY;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(kinds + 1, SIZE, MANY, 0xc3aad0, 0xc3c210);
    }
    in<void *>(self, KINDS) = kinds ? kinds + 1 : nullptr;
    memset(self + 0x70, 0, 0x14), self[0x84] = 0, memset(self + 0x88, 0, 0x18), self[IS_WHOLE] = is_whole, memset(self + 0xa4, 0, END - 0xa4);
    Text name;
    text_shared(in<Block>(self, NAME), *((Block * (__fastcall *)(Text *, uint32_t))0xc3c260)(&name, named));
    return self;
}

// ---- 0x523790 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall looks_about(uint8_t *self, uint8_t is_on) {   // a guest that is in no car; its next three looks are chosen when it begins
    g_repeats_zzzzzh++;
    enum : uint32_t { RIDES_IN = 0x168, SEATED = 0x12f539c, FLAGS = 0x39c, LOOKS = 4, HAS_OTHER = 0x250, OTHER = 0x19c, IS_OTHER_READY = 0x940, LOOKED = 0x133a0f4 };
    static const uint32_t OWN[] = {0x90c, 0x914, 0x91c}, WITH_OTHER[] = {0x928, 0x930, 0x938};
    uint8_t *const car = other<CAR>(self, RIDES_IN);
    if (car && part_in(car, SEATED)) return;
    uint32_t &flags = in(self, FLAGS);
    if (is_on == ((flags & LOOKS) != 0)) return;
    if (!is_on) {
        of(0x5113f0, self);
        return;
    }
    const uint32_t *const looks = self[HAS_OTHER] && self[OTHER] && self[IS_OTHER_READY] ? WITH_OTHER : OWN;
    for (uint32_t i = 0; i < 3; i++) tell(0x51e5d0, self, self + looks[i], i + 1);
    uint32_t to[8];
    tell(0x51b7d0, self, to);
    tell(0x916280, at<void *>(LOOKED), to);
    flags |= LOOKS;
}

// ---- 0xabd790 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pools {   // the squares that a pool may be on
    uint8_t unknown[0x4c];
    int32_t x, z, to_x, to_z;
    uint8_t *squares;
    enum : uint32_t { SQUARE = 0x58, TILE = 0x1c };
    uint8_t *square(int32_t its_x, int32_t its_z) const {
        if (its_x < x || its_x > to_x || its_z < z || its_z > to_z) return nullptr;
        return squares + ((to_x - x + 1) * (its_z - z) + its_x - x) * SQUARE;
    }
};
static_assert(offsetof(Pools, squares) == 0x5c);
int32_t __thiscall deepest(const Pools *self, int32_t x, int32_t z, int32_t to_x, int32_t to_z) {   // of the pools in an area
    g_repeats_zzzzzh++;
    int32_t most = 0;
    for (int32_t its_x = x; its_x <= to_x; its_x++)
        for (int32_t its_z = z; its_z <= to_z; its_z++) {
            uint8_t *const square = self->square(its_x, its_z);
            uint8_t *const tile = square ? other<POOL_TILE>(square, Pools::TILE) : nullptr;
            int32_t its;
            if (tile && !tell<uint8_t>(0xaad870, tile, its_x, its_z, &its) && its > most) most = its;
        }
    return most;
}

// ---- 0x7fab10 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall is_file_whole(const Block *path) {   // whether its last word is the sum of the rest
    g_repeats_zzzzzh++;
    enum : uint32_t { FIRST_KEY = 0xd971, TIMES = 0x3193, LESS = 0x58bf, PART = 0x1000 };
    struct File {
        uint32_t words[5];
        explicit File(const Block &path) {
            const Bytes narrow(path);
            tell(0xbe5fd0, this, &narrow, 0u);
        }
        ~File() { of(0xbe4f30, this); }
        int32_t place() { return of(0xbe40b0, this); }
        uint32_t read(void *to, uint32_t many) { return tell(0xbe5020, this, to, many); }
    } file(*path);
    const auto is_whole = [&file] {
        if (!of<uint8_t>(0xbe40d0, &file)) return false;
        uint32_t sum = 0;
        uint16_t key = FIRST_KEY;
        const int32_t end = of<int32_t>(0xbe4030, &file) - 4;
        while (file.place() < end) {
            uint8_t part[PART];
            const int32_t rest = end - file.place(), many = rest < (int32_t)PART ? rest : (int32_t)PART;
            if (!file.read(part, many)) return false;
            for (int32_t i = 0; i < many; i++) {
                const uint8_t its = part[i] ^ key >> 8;
                sum += its;
                key = LESS - (its + key) * TIMES;
            }
        }
        uint32_t kept;
        return file.read(&kept, 4) && kept == sum;
    };
    const bool result = is_whole();
    of(0xbe5360, &file);
    return result;
}

// ---- 0x593370 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Listed { Listed *next, *prev; uint8_t *thing; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)
uint8_t __fastcall are_all_own(uint8_t *self) {   // whether each of a list's has the name that stands for the player's
    g_repeats_zzzzzh++;
    enum : uint32_t { ALL = 0x208, NAMED = 0x134288c, OWN_NAME = 0xf31f48 };
    for (Listed *one = or_none(in<Listed *>(self, ALL)); one; one = or_none(one->next)) {
        Text name;
        const Text &its = *tell<const Text *>(0x591170, other<NAMED>(one->thing, 0), &name);
        if (!is_same(its, Text(wide_text((const char *)OWN_NAME)))) return false;
    }
    return true;
}

// ---- 0x64aee0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lines_listed(uint8_t *self, Listed *const *all) {   // of those that have a name to show, each with a reference to it
    g_repeats_zzzzzh++;
    enum : uint32_t { LINES = 0xe0, NAMED = 0x12f4c64, NAME = 0x44 };
    of(0x665e90, in<void *>(self, LINES));
    for (Listed *one = or_none(*all); one; one = or_none(one->next)) {
        uint8_t *const part = (uint8_t *)find_interface(in<uint8_t *>(one->thing, 4), (const int32_t *)NAMED);
        if (!part) continue;
        struct Line {
            uint8_t *part;
            void *object;
            Text name;
        } line = {part, in<void *>(in<void *>(one->thing, 4), 0xc), Text()};
        call_in_place(0x666ae0, in<void *>(self, LINES), 0x1c, [](uint8_t *area, void *context) {   // (its name, what it refers to, no other text)
            Line &its = *(Line *)context;
            in<Block>(area, 0x18) = no_wide_text();
            in_place::reference_to((uint32_t *)(area + 4), its.object);
            in(area, 0) = ask(its.part, NAME, &its.name);
        }, &line);
    }
}

// ---- 0x442af0 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall money_said(Block *to, int32_t number) {   // with the sign of money before it, or after it with a space, as the language has it
    g_repeats_zzzzzh++;
    enum : uint32_t { SIGN = 0x12f9944, SPACE = 0xf28e54 };
    if (called<uint8_t>(0x4533c0)) {
        Text digits;
        tell(0x4420e0, numbered(&digits.block, number), to, at(SIGN));
        return to;
    }
    Text digits;
    const Block *const its = numbered(&digits.block, number);
    const Text space(wide_text((const char *)SPACE));
    Text sign;
    joined(*((Block * (__fastcall *)(Text *, uint32_t, const Text *))0x442120)(&sign, at(SIGN), &space), to, *its);
    return to;
}

// ---- 0xc36bd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall font_of(uint8_t *self, const char *name, uint32_t size) {   // made the first time that it is asked for
    g_repeats_zzzzzh++;
    enum : uint32_t { KNOWN = 0x28, FONT_SIZE = 0x3c };
    struct Key {
        uint32_t words[14];
        Key(const char *name, uint32_t size) {
            const Text its(byte_letters(name));
            tell(0xcadd90, this, &its, size);
        }
        ~Key() { of(0xc36530, this); }
    } key(name, size);
    void *its = tell<void *>(0xbe82b0, self + KNOWN, &key);
    if (its) return its;
    its = memory(FONT_SIZE);
    if (its) {
        const Text text(wide_letters(name));
        its = tell<void *>(0xc36b00, its, &text, size);
    }
    tell(0xbe8230, self + KNOWN, its, its);
    return its;
}

// ---- 0x6a39d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall path_named(Block *to, const Block *before, const uint8_t *kind, const uint8_t *entry) {   // (what is before, a dot, a part of the kind's own text from where the entry's name is)
    g_repeats_zzzzzh++;
    enum : uint32_t { DOT = 0xf27994, LETTERS = 8, WHOLE = 0x20 };
    joined(*before, to, (const char *)DOT);
    const Text name(wide_letters(in<const char *>((void *)entry, LETTERS)));
    const Text whole(in<Block>((void *)kind, WHOLE));
    whole.block->holders++;
    Text part;
    const Block &its = *part_of_text(whole.block, &part.block, tell(0xbcee60, (void *)&whole, &name, 0u), -1);
    added(*to, its);
    return to;
}

// ---- 0xa283f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct GuiBase {   // what is common to things that draw themselves on a window of the game's
    uint32_t to_window, to_drawn;
    uint32_t default_maker;
    // its class is told once what it can be asked for as
    void known(uint8_t *maker) const {
        const bool is_own = !maker;
        if (is_own) maker = at<uint8_t *>(default_maker);
        const auto told = [maker](uint32_t kind_of, uint32_t part_at) {
            uint32_t kind[5];
            tell(0xbecc10, maker, tell(0xbeca40, kind, kind_of, part_at));
            of(0xbec5e0, kind);
        };
        if (!maker[4]) told(0x12f007c, to_window), told(0x12f4640, to_drawn);
        if (is_own) at<uint8_t *>(default_maker)[4] = 1;
    }
};
void drawn_begun(uint8_t *drawn, uint8_t *base) {
    const uint32_t how[2] = {0x1000000, 0};
    tell(0x48c9c0, drawn, base, how);
    in(base, 0) = 0xf2694c;
}
void listed_first(uint32_t all, uint32_t list, Node *place) {   // in one of the lists of all of a kind
    Node *const head = in<Node *>(at<void *>(all), list);
    place->next = head->next;
    head->next->prev = place;
    place->prev = head;
    head->next = place;
}
void *__thiscall lamp_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
    g_repeats_zzzzzh++;
    enum : uint32_t { WINDOW = 0xa0, DRAWN = 0xa8, BASE = 0xc8, ALL = 0x1342740, LIST = 0x1c, PLACE = 0xe4 };
    tell(0x754670, self, a, b, 1u, c, d, e);
    of(0x4749d0, self + WINDOW);
    drawn_begun(self + DRAWN, self + BASE);
    in(self, 0xcc) = f;
    tables_set(self, {{0, 0xf8911c}, {WINDOW, 0xf89100}, {DRAWN, 0xf890f4}, {BASE, 0xf890ec}});
    in<float>(self, 0xdc) = FURTHEST;
    self[0xe0] = self[0xe1] = 0;
    in<void *>(self, 0xec) = self;
    in<double>(self, 0xf0) = 0.5;
    GuiBase{WINDOW - BASE, DRAWN - BASE, 0x134274c}.known(maker);
    listed_first(ALL, LIST, &in<Node>(self, PLACE));
    return self;
}

// ---- 0xa28780 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall lamp_copied(uint8_t *self, uint8_t *maker, uint8_t *from) {   // what the other was drawn with is taken from it
    g_repeats_zzzzzh++;
    enum : uint32_t { DRAWN = 8, BASE = 0x28, ALL = 0x1342740, LIST = 0x34, PLACE = 0x50, SPREAD = 0xf355e4, LEAST = 0xf283d8 };
    of(0x4749d0, self);
    drawn_begun(self + DRAWN, self + BASE);
    tables_set(self, {{0, 0xf8914c}, {DRAWN, 0xf89140}, {BASE, 0xf89138}});
    in<float>(self, 0x3c) = FURTHEST;
    in(self, 0x40) = in(self, 0x4c) = 0;
    in<void *>(self, PLACE + 8) = self;
    GuiBase{0u - BASE, DRAWN - BASE, 0x1342748}.known(maker);
    memcpy(self + 0x30, from + 0xd0, 0xc);
    in(self, 0x40) = in(from, 0x90);
    in(from, 0x90) = 0;
    self[0x5c] = from[0x84];
    in<float>(self, 0x48) = (float)(called<Exact>(0x475180) * at<const float>(SPREAD) - at<const float>(LEAST));
    listed_first(ALL, LIST, &in<Node>(self, PLACE));
    return self;
}

// ---- 0x817420 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Side { uint8_t reference[0x1c]; uint32_t way; };
void __thiscall next_side(uint8_t *self, Side *sides, int32_t which, int32_t by, uint8_t is_first) {   // of a path's square: gone round until one is joined, which is kept
    g_repeats_zzzzzh++;
    enum : uint32_t { PATH = 0x130b540, TABLE = 0xf75b08, FIRST = 0x74, SECOND = 0x94, NONE = ~0u };
    Side found;
    uint32_t *const words = (uint32_t *)&found;
    in_place::reference_to(words, nullptr);
    words[0] = TABLE, words[5] = 0, found.reference[0x18] = 1, found.way = NONE;
    while (!tell<uint8_t>(0x821020, other<PATH>(&sides[which], 0), sides[which].way, which, &found, 1u)) which = (which + by) % 4;
    tell(0x8151c0, &sides[which], which, self, 0u);
    Side &kept = in<Side>(self, is_first ? FIRST : SECOND);
    tell(0x8156c0, &kept, &found);
    kept.way = found.way;
    of(0x40f730, &found);
}

// ---- 0x534800 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall seats_changed(uint8_t *self) {   // the scenery on a car's seats taken off, or back on as its ride has it
    g_repeats_zzzzzh++;
    enum : uint32_t { FLAGS = 0xe4, ARE_OFF = 0x2000, SEATS = 0x138, RIDE_OF = 0x94, SCENERY = 0xc0, TABLE = 0xf37da4 };
    const auto seat = [self](int32_t i) { return tell<void *>(0x532930, self, i); };
    uint32_t &flags = in(self, FLAGS);
    const bool are_off = !(flags & ARE_OFF);
    flags ^= ARE_OFF;
    for (int32_t i = 0; i < ask<int32_t>(self, SEATS); i++) {
        if (!seat(i)) continue;
        uint32_t its = 0;
        if (!are_off) {
            void *const who = tell<void *>(0x532e30, self, i);
            if (of(0x558f80, who)) {
                const uint32_t scenery = in(of<void *>(0x827eb0, other<ATTRACTION>(of<void *>(0x558f80, who), RIDE_OF)), SCENERY);
                uint32_t asked[3] = {TABLE, scenery, 0};
                tell(0x87f320, called<void *>(0x8839b0), asked);
                its = asked[2];
            }
        }
        tell(0x737ce0, seat(i), its);
    }
}

// ---- 0xac9d60 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *copy_made(uint8_t *self, uint8_t *of_what, uint32_t given, uint32_t named, uint32_t make, uint32_t part, uint32_t table, uint32_t keep) {   // with its own name, and what it is a copy of kept
    enum : uint32_t { SIZE = 0x124, PATH = 0x20, KEPT = 0x108, HOW = 0xf0 };
    uint8_t *its = (uint8_t *)memory(SIZE);
    if (its) {
        Text name;
        its = tell<uint8_t *>(make, its, 0u, tell(0x6a39d0, &name, self + PATH, self, at(named)), given);
    }
    kept_anew(its + KEPT, table, of_what ? part_in(of_what, part) : nullptr, keep);
    in(its, HOW) = in(self, HOW);
    return its;
}
void *__thiscall slide_copied(uint8_t *self, uint8_t *of_what, uint32_t given) {
    g_repeats_zzzzzh++;
    return copy_made(self, of_what, given, 0x13ce494, 0xac9a00, 0x13ce434, 0xf93b58, 0xac8f00);
}

// ---- 0xac9880 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall pool_copied(uint8_t *self, uint8_t *of_what, uint32_t given) {
    g_repeats_zzzzzh++;
    enum : uint32_t { READY = 0xe4 };
    void *const its = copy_made(self, of_what, given, 0x13ce4a0, 0xac94f0, 0x13ce468, 0xf93b54, 0xac8ca0);
    ask(its, READY);
    return its;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc3c3e0[] = {0x6a, 0xff, 0x68, 0xfd, 0x11, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::ArchiveMade", 0xc3c3e0, first_0xc3c3e0, (&archive_made), &g_repeats_zzzzzh);
static const uint8_t first_0x523790[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8a, 0x86};
REWRITE("RepeatsZZZZZH::LooksAbout", 0x523790, first_0x523790, (&looks_about), &g_repeats_zzzzzh);
static const uint8_t first_0xabd790[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x0c, 0x8b, 0x54, 0x24, 0x14, 0x55, 0x57, 0x8b};
REWRITE("RepeatsZZZZZH::Deepest", 0xabd790, first_0xabd790, (&deepest), &g_repeats_zzzzzh);
static const uint8_t first_0x7fab10[] = {0x6a, 0xff, 0x68, 0x66, 0xb1, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::IsFileWhole", 0x7fab10, first_0x7fab10, (&is_file_whole), &g_repeats_zzzzzh);
static const uint8_t first_0x593370[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x3b, 0x17, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::AreAllOwn", 0x593370, first_0x593370, (&are_all_own), &g_repeats_zzzzzh);
static const uint8_t first_0x64aee0[] = {0x6a, 0xff, 0x68, 0x18, 0x2e, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::LinesListed", 0x64aee0, first_0x64aee0, (&lines_listed), &g_repeats_zzzzzh);
static const uint8_t first_0x442af0[] = {0x6a, 0xff, 0x68, 0xa4, 0x96, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::MoneySaid", 0x442af0, first_0x442af0, (&money_said), &g_repeats_zzzzzh);
static const uint8_t first_0xc36bd0[] = {0x6a, 0xff, 0x68, 0x8a, 0x0b, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::FontOf", 0xc36bd0, first_0xc36bd0, (&font_of), &g_repeats_zzzzzh);
static const uint8_t first_0x6a39d0[] = {0x6a, 0xff, 0x68, 0x7b, 0xd1, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::PathNamed", 0x6a39d0, first_0x6a39d0, (&path_named), &g_repeats_zzzzzh);
static const uint8_t first_0xa283f0[] = {0x6a, 0xff, 0x68, 0x62, 0xbc, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::LampMade", 0xa283f0, first_0xa283f0, (&lamp_made), &g_repeats_zzzzzh);
static const uint8_t first_0xa28780[] = {0x6a, 0xff, 0x68, 0xde, 0xbc, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::LampCopied", 0xa28780, first_0xa28780, (&lamp_copied), &g_repeats_zzzzzh);
static const uint8_t first_0x817420[] = {0x6a, 0xff, 0x68, 0xd8, 0xd5, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::NextSide", 0x817420, first_0x817420, (&next_side), &g_repeats_zzzzzh);
static const uint8_t first_0x534800[] = {0x83, 0xec, 0x0c, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xe4, 0x00, 0x00, 0x00, 0xf6, 0xc4};
REWRITE("RepeatsZZZZZH::SeatsChanged", 0x534800, first_0x534800, (&seats_changed), &g_repeats_zzzzzh);
static const uint8_t first_0xac9d60[] = {0x6a, 0xff, 0x68, 0xfc, 0x93, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::SlideCopied", 0xac9d60, first_0xac9d60, (&slide_copied), &g_repeats_zzzzzh);
static const uint8_t first_0xac9880[] = {0x6a, 0xff, 0x68, 0x3c, 0x93, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZH::PoolCopied", 0xac9880, first_0xac9880, (&pool_copied), &g_repeats_zzzzzh);
