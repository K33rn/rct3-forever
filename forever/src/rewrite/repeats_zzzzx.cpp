// More of the same kind: windows and views ended, texts put together (a form filled in, a line split, keys named), what was kept read back, pieces of
// track read from their bytes, guests who ride together, textures given to the card.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzx;

enum : uint32_t { ALL = 0x12f4e4c, CARD = 0x13d0db8, SOUNDS = 0x47dbd0, SOUND_ENDED = 0x734360, KNOWN = 0x2c, OBJECT = 0xc };

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void ended_with(void *thing, uint32_t ender) {
    if (!thing) return;
    of(ender, thing);
    destroyed(thing);
}
void each_ended(uint32_t *all, uint32_t size, uint32_t ender) {   // (how many there are stands before them)
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, all[-1], ender);
    freed(all - 1);
}
template <uint32_t N> void deleted_all(void *self, const uint16_t (&where)[N]) {
    for (const uint16_t one : where) deleted(in<void *>(self, one));
}
template <uint32_t N> void freed_all(void *self, const uint16_t (&where)[N]) {   // each forgotten once it is gone
    for (const uint16_t one : where) {
        if (!in(self, one)) continue;
        freed(in<void *>(self, one));
        in(self, one) = 0;
    }
}
void ended_at(void *self, uint32_t from) { reference_ended(&in(self, from)); }
void *object_at(void *self, uint32_t from) { return in<void *>(in<void *>(self, from + 4), OBJECT); }   // (what a reference refers to)
struct Listed { Listed *next, *prev; void *its; };
template <class F> void list_ended(Listed *const &first, F ended) {   // from its first on until only its end is left
    while (first->next) {
        Listed *const one = first;
        unlink((Node *)one);
        ended(one->its);
        destroyed(one);
    }
}
void sound_ended(void *self, uint32_t where) {   // (none is below nought)
    const int32_t sound = in<int32_t>(self, where);
    if (sound < 0) return;
    tell(SOUND_ENDED, called<void *>(SOUNDS), sound);
    in(self, where) = ~0u;
}
void light_ended(void *self, uint32_t where) {
    const int32_t light = in<int32_t>(self, where);
    if (light < 0) return;
    tell(0x4cde30, at<void *>(ALL), light);
    in(self, where) = ~0u;
}

// ---- 0x4a5dc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall file_kind_kept(uint8_t *self, const char *name) {   // "Name:trr": which kind of file each is, by the letters at its end
    g_repeats_zzzzx++;
    enum : uint32_t { FOLDER = 0x18, KINDS = 0x1c, ENDING = 4 };
    static const struct { char letters[4]; uint32_t kind; } ENDINGS[] = {{"anr", 1}, {"trr", 3}, {"sta", 4}, {"sat", 5}, {"vtr", 6}, {"rst", 7}, {"chg", 8}, {"vwg", 9}};
    struct Names { Block folder, name; };
    struct Kept { uint32_t unknown0[2]; void *own; Names names; uint32_t kind; };
    static_assert(sizeof(Kept) == 0x18);
    const int32_t many = (int32_t)strlen(name);
    if (many < (int32_t)ENDING || name[many - ENDING] != ':') return;
    const char *const end = name + many - 3;
    for (const auto &ending : ENDINGS) {
        bool is_it = true;
        for (uint32_t i = 0; i < 3 && is_it; i++) is_it = ((int(__cdecl *)(int))0xdde005)(end[i]) == ending.letters[i];
        if (!is_it) continue;
        void *const room = memory(0x10);
        const Text its(room ? tell<Block>(0xbcf770, room, name, many - ENDING) : nullptr);
        Names names = {in<Block>(self, FOLDER), its.block};
        names.folder->holders++;
        names.name->holders++;
        if (!tell(0xbe82b0, self + KINDS, &names)) {
            Kept *const kept = (Kept *)memory(sizeof(Kept));
            if (kept) {
                kept->own = kept;
                kept->names = names;
                names.folder->holders++;
                names.name->holders++;
                kept->kind = ending.kind;
            }
            tell(0xbe8230, self + KINDS, (uint8_t *)kept + 0xc, kept);
        }
        of(0x4a35b0, &names);
        return;
    }
}

// ---- 0x4d5d40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall words_about(uint8_t *self, Block *to) {   // what is written of a guest, of one who works here or of an animal, whichever it is of
    g_repeats_zzzzx++;
    enum : uint32_t { ITS = 0x11c, GUEST = 0x12f4c64, WORKER = 0x13cdf10, AN_ANIMAL = 0x13ce968, WHAT = 0x114, IS_YOUNG = 0x234, SPECIES = 0xb8 };
    uint8_t *const guest = part_of(self + ITS, GUEST), *const worker = part_of(self + ITS, WORKER), *const animal = part_of(self + ITS, AN_ANIMAL);
    const uint32_t what = in(self, WHAT);
    const auto shared = [to](const Block *its) {
        *to = *its;
        (*to)->holders++;
        return to;
    };
    if (guest) {
        if (what == 0) return shared(of<const Block *>(0x4c0850, guest));
        if (what == 1) return ask(guest, 0x50, to), to;
    } else if (worker) {
        if (what == 0) return shared(of<const Block *>(0xa89bf0, worker));
        if (what == 1) return tell(0xa8b8b0, worker, to), to;
    } else if (animal) {
        switch (what) {
        case 0: ask(animal + SPECIES, 0, to); return to;
        case 1: tell(0xb37860, animal, to); return to;
        case 2: case 3: {
            const uint32_t is_long = what == 3;
            tell(0xb37f70, animal, to, is_long, is_long, is_long);
            return to;
        }
        case 4: {
            const GameTextRef said(in<int32_t>(animal, IS_YOUNG) > 0 ? "Yes" : "No");
            *to = words_of(said);
            return to;
        }
        }
    }
    *to = no_wide_text();
    return to;
}

// ---- 0x594f70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall track_ride_ended(uint8_t *self) {   // all that refers to it is let go of
    g_repeats_zzzzx++;
    static const uint32_t TABLES[][2] = {{0, 0xf3d1f0}, {4, 0xf3d1ec}, {0x40, 0xf3d160}, {0x50, 0xf3d13c}, {0x54, 0xf3d118}, {0x140, 0xf3d078}, {0x198, 0xf3d06c}, {0x1a8, 0xf3d064}};
    enum : uint32_t { STATION = 0x1ec, CARS = 0x208, PIECES = 0x220, SOUND = 0x240, LIGHT = 0x23c, HEARD = 0x1a8, HEARD_LINK = 0x1ac, OWNER = 0x1d0 };
    tables_set(self, TABLES);
    of(0x4ad740, self + STATION);
    const auto each_let_go = [](uint32_t of_it) {   // (what each reference is to is ended first)
        return [of_it](void *one) {
            if (!one) return;
            of(of_it, one);
            reference_ended((uint32_t *)one);
            destroyed(one);
        };
    };
    list_ended(in<Listed *>(self, CARS), each_let_go(0x5937e0));
    list_ended(in<Listed *>(self, PIECES), each_let_go(0x593900));
    sound_ended(self, SOUND);
    light_ended(self, LIGHT);
    freed_all(self, {0x24c});
    reference_gone(self, STATION);
    reference_gone(self, OWNER);
    let_go(in<Block>(self, 0x1c4));
    let_go(in<Block>(self, 0x1c0));
    freed_all(self, {0x1b8});
    in(self, HEARD) = 0xf3cf10;
    unlink((Node *)(self + HEARD_LINK));
    of(0x4c48d0, self);
}

// ---- 0x437de0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall next_film_begun(uint8_t *self) {   // of those made for a screen most like this one; one that cannot be shown is passed over
    g_repeats_zzzzx++;
    enum : uint32_t { SHOWN = 0x1b8, FILMS = 0x1bc, FILMS_MANY = 0x1c4, WHICH = 0x1c8, IS_FAST = 0x31c, FILM_SIZE = 0x34, FILM_WIDE = 0x10, FILM_HIGH = 0x14, FILM_FLAGS = 0x18, IS_BROKEN = 4 };
    struct Films { int32_t wide, high, rate, many; Block *names; };
    deleted(in<void *>(self, SHOWN));
    in(self, SHOWN) = 0;
    const bool is_fast = in(at<void *>(CARD), IS_FAST) & 0xff00;
    const int32_t wide = is_fast ? 800 : 640, high = is_fast ? 600 : 480, rate = is_fast ? 30 : 15;
    const auto apart = [](int32_t a, int32_t b) { return a > b ? a - b : b - a; };
    const Films *best = nullptr;
    int32_t best_apart = 0;
    for (int32_t i = 0, many = in<int32_t>(self, FILMS_MANY); i < many; i++) {
        const Films *const one = in<const Films *const *>(self, FILMS)[i];
        const int32_t its_apart = apart(rate, one->rate) + apart(high, one->high) + apart(wide, one->wide);
        if (best && its_apart >= best_apart) continue;
        best = one;
        best_apart = its_apart;
    }
    if (!best) return;
    for (int32_t i = 0; !in(self, SHOWN) && i < best->many; i++) {
        int32_t &which = in<int32_t>(self, WHICH);
        if (++which >= best->many) which = 0;
        void *film = memory(FILM_SIZE);
        if (film) film = tell<void *>(0x46b750, film, letters_of(best->names[which]), 0u);
        in<void *>(self, SHOWN) = film;
        if (!(in(film, FILM_FLAGS) & IS_BROKEN) && in(film, FILM_WIDE) && in(film, FILM_HIGH)) continue;
        ask(film, 0, 1u);
        in(self, SHOWN) = 0;
    }
}

// ---- 0xc18a70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Bits {   // which parts of something large are there, kept in a file
    int32_t size, part_size, many;
    uint32_t *words;
    int32_t words_many, there_many, there_at_first;
    uint8_t is_ready;
    void *file;
};
void *__thiscall bits_made(Bits *self, void *name, int32_t size, int32_t part_size) {
    g_repeats_zzzzx++;
    enum : uint32_t { STREAMS = 0x13e33ac, FLAGS = 0x10, IS_WRONG = 2, READS = 0, BITS = 32 };
    enum How : uint32_t { TO_MAKE = 1, TO_HAVE = 2 };
    self->size = size;
    self->part_size = part_size;
    self->is_ready = 0;
    self->many = (size + part_size - 1) / part_size;
    self->words_many = (self->many + (int32_t)BITS - 1) / (int32_t)BITS;
    const uint32_t bytes = self->words_many * 4;
    self->words = (uint32_t *)room_for_many(bytes);
    memset(self->words, 0, bytes);
    const auto opened = [self, name](How how) {   // (true once it is)
        uint32_t asked[15];
        tell(0xc51580, asked, name, (uint32_t)how, 1u);
        void *const file = tell<void *>(0xc17070, at<void *>(STREAMS), name, asked);
        self->file = file;
        of(0xc51600, asked);
        of(0xc55050, self->file);
        return !(in(self->file, FLAGS) & IS_WRONG);
    };
    const auto closed = [self] {
        tell(0xc501d0, self->file, 0u);
        called<void>(0xc53980);
    };
    if (opened(TO_HAVE)) {
        tell(0xc53340, self->file, 0u, self->words, self->words_many * 4, 0u, 0u, 0u);
        of(0xc55050, self->file);
    } else {
        closed();
        if (!opened(TO_MAKE)) {
            self->is_ready = 0;
            return self;
        }
        tell(0xc502a0, self->file, self->words_many * 4);
        of(0xc55050, self->file);
        of(0xc50aa0, self->file);
        closed();
        if (!opened(TO_HAVE)) {
            self->is_ready = 1;
            return self;
        }
    }
    self->there_many = 0;
    for (int32_t i = 0; i < self->many; i++) {
        const int32_t word = i / (int32_t)BITS;
        if (word < self->words_many && self->words[word] >> i % BITS & 1) self->there_many++;
    }
    self->there_at_first = self->there_many;
    self->is_ready = 1;
    return self;
}

// ---- 0x69cac0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall typing_begun(uint8_t *self, uint8_t is_quiet) {   // which keys there are, whether their own editor may show its windows, and what it can be asked
    g_repeats_zzzzx++;
    enum : uint32_t { HOW = 0x24, IS_KOREAN = 0x29, SHOWS = 0x20, EDITORS_OWN = 0x2c, SYSTEMS_OWN = 0x30, READING = 0x34, READING_WINDOW = 0x38, IS_HELD = 0x1c, WHERE = 0x31, FULL_CONTROL = 0x1f };
    enum : uint32_t { LAYOUT_OF = 0xf2633c, VERSION_OF = 0xf26148, LET_GO = 0xf260cc, LOADED = 0xf260d0, PLACE_OF = 0xf260d4, SYSTEM_FOLDER = 0xf26158, OVER_ALL = 0x12f8420, IN_THE_WAY = 0x13037e0, IS_DEBUGGED = 0x10edbb0, PRECISION = 0x10f2f6c };
    const auto loaded = [](const char *path) { return at<void *(__stdcall *)(const char *)>(LOADED)(path); };
    const auto place_of = [](void *library, const char *name) { return at<void *(__stdcall *)(void *, const char *)>(PLACE_OF)(library, name); };
    void *const keys = at<void *(__stdcall *)(uint32_t)>(LAYOUT_OF)(0);
    if (!tell<uint8_t>(0x69ba20, self, keys, self + HOW)) tell(0x40a6e0, self + HOW, "");
    self[IS_KOREAN] = tell<uint8_t>(0x403c20, self + HOW, "Ko");
    if (void *const over_all = at<void *>(OVER_ALL)) ask(over_all, 0xe4);
    self[SHOWS] = 1;
    bool is_shown = false;
    if (called<uint8_t>(0x452d60)) {
        uint32_t version[39];
        version[0] = sizeof(version);
        at<uint32_t(__stdcall *)(void *)>(VERSION_OF)(version);   // (it would say so for some; it is said already)
        uint8_t *const in_the_way = at<uint8_t *>(IN_THE_WAY);
        if (in_the_way && !(in_the_way[IS_HELD] & 1)) {
            ask(at<void *>(CARD), 0x78, (uint32_t)WHERE, in_the_way, 0u);
            is_shown = !(in_the_way[IS_HELD] & 1);
        }
    }
    if (!is_shown) self[SHOWS] = 0;
    ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(FULL_CONTROL, at(IS_DEBUGGED) && self[SHOWS]);
    of(0x69b690, self);
    in(self, READING) = in(self, READING_WINDOW) = 0;
    char path[0x108];
    if (((uint32_t(__stdcall *)(void *, char *, uint32_t))0xbb258a)(keys, path, 0x104)) {
        if (void *const before = in<void *>(self, EDITORS_OWN)) at<uint32_t(__stdcall *)(void *)>(LET_GO)(before);
        void *&own = in<void *>(self, EDITORS_OWN);
        if ((own = loaded(path))) {
            in<void *>(self, READING) = place_of(own, "GetReadingString");
            in<void *>(self, READING_WINDOW) = place_of(own, "ShowReadingWindow");
        }
    }
    void *&system = in<void *>(self, SYSTEMS_OWN);
    if (!system && at<uint32_t(__stdcall *)(char *, uint32_t)>(SYSTEM_FOLDER)(path, 0x105)) {
        strcat(path, "\\IMM32.DLL");
        if ((system = loaded(path))) {
            static const struct { uint32_t kept_at; const char *name; } ASKED[] = {{0x1305bd4, "ImmLockIMC"}, {0x1305bd8, "ImmUnlockIMC"}, {0x1305bdc, "ImmLockIMCC"}, {0x1305be0, "ImmUnlockIMCC"}};
            for (const auto &one : ASKED) at<void *>(one.kept_at) = place_of(system, one.name);
        }
    }
    ((uint32_t(__cdecl *)(uint32_t, uint32_t))0xdde54d)(at(PRECISION), 0x30300);   // (libraries may have changed how numbers are rounded)
    if (!is_quiet) called<void>(0x452e40);
}

// ---- 0xbad9e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall gate_begun(uint8_t *self) {   // the squares under it, its lights at both ends, and its sound from one end to the other
    g_repeats_zzzzx++;
    enum : uint32_t { WIDE = 0x1d8, COLUMN = 0x1dc, ROW = 0x1e0, SIDE = 0x1e4, LIGHT = 0x20c, OTHER_LIGHT = 0x210, SOUND = 0x214, IS_BEGUN = 0x21c, PLACE = 0x40, LIGHT_KIND = 0x10, SQUARES = 0x491140, SOUND_FROM = 0x7359a0 };
    struct End { uint32_t unknown0[25]; int32_t x, y, z; };
    static_assert(offsetof(End, x) == 0x64);
    struct Square { int32_t x, y, z; uint32_t more[3]; };
    static const struct { int8_t x, y; uint8_t edge; } SIDES[] = {{-1, 0, 1}, {0, 1, 2}, {1, 0, 4}, {0, -1, 8}};   // (which way is out, and which edge of a square it is)
    const int32_t many = in<int32_t>(self, WIDE);
    const uint32_t side = in(self, SIDE);
    if (many > 0) {
        for (int32_t i = 0; i < in<int32_t>(self, WIDE); i++) {
            const uint32_t its_side = in(self, SIDE);
            if (its_side > 3) continue;
            const int32_t column = in<int32_t>(self, COLUMN) + (its_side & 1 ? i : 0), row = in<int32_t>(self, ROW) + (its_side & 1 ? 0 : i);
            tell(0xb9a810, called<void *>(SQUARES), column, row, (uint32_t)SIDES[its_side].edge);
        }
        self[IS_BEGUN] = 1;
    }
    if (side <= 3) {
        const int32_t column = in<int32_t>(self, COLUMN), row = in<int32_t>(self, ROW), last = in<int32_t>(self, WIDE) - 1;
        tell(0xb98870, called<void *>(SQUARES), column, row, side & 1 ? column + last : column, side & 1 ? row : row + last);
    }
    const uint32_t looks = (in<uint8_t>(self, SIDE) - 2) & 3;
    const auto lit = [self, looks](uint32_t where, uint32_t end_of) {
        light_ended(self, where);
        const End *const end = of<const End *>(end_of, self);
        if (end) in(self, where) = tell(0x4d0cb0, at<void *>(ALL), (uint32_t)LIGHT_KIND, end->x, end->y, end->z, looks, self);
        return end;
    };
    const End *const from = lit(LIGHT, 0xbad550), *const to = lit(OTHER_LIGHT, 0xbad5c0);
    sound_ended(self, SOUND);
    if (!to || !from) return;
    const uint32_t its_side = in(self, SIDE);
    const int32_t out_x = its_side <= 3 ? SIDES[its_side].x : 0, out_y = its_side <= 3 ? SIDES[its_side].y : 0;
    Square place, there;
    of(0x843900, &place);
    ask(self + PLACE, 0x1c, &place);
    const int32_t to_x = to->x + out_x, to_y = to->y + out_y, from_x = from->x + out_x, from_y = from->y + out_y;
    tell(0x8439b0, &there, &place);
    const uint32_t sound = tell(0x735d20, called<void *>(SOUNDS), there, to_x, to_y, 0u, ~0u, 0u);
    in(self, SOUND) = sound;
    tell(SOUND_FROM, called<void *>(SOUNDS), sound, to_x, to_y);
    void *const sounds = called<void *>(SOUNDS);
    tell(SOUND_FROM, sounds, in(self, SOUND), from_x, from_y);
}

// ---- 0x71b500 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __stdcall path_look(uint8_t *piece, uint8_t *turned) {   // which model a piece of a path has among those beside it, and how it is turned
    g_repeats_zzzzx++;
    enum : uint32_t { DESIGN = 0x78, DESIGN_PART = 0x13063f0, KIND_OF = 0x30, X = 0x88, Z = 0x89, HEIGHT = 0xa4, SLOPES = 0x8d, SQUARE = 0x1f, CORNERS = 0xcc, SHARED = 0xf6a2e8, UPPER = 0xf6a3f8, LOWER = 0xf6a408 };
    enum : uint32_t { WEST_AT = 0x64, EAST_AT = 0x68, NORTH_AT = 0x6c, SOUTH_AT = 0x70 };
    enum Kind : uint32_t { FLAT, STEPS, STEPS_TOO, UNUSED, SLOPE, SLOPE_TOO };
    enum Special : uint32_t { HAS_CORNERS = 1, HAS_MORE = 2 };
    struct Way { uint8_t turned, before, after; };
    static const Way UP[4] = {{2, EAST_AT, WEST_AT}, {0, WEST_AT, EAST_AT}, {1, SOUTH_AT, NORTH_AT}, {3, NORTH_AT, SOUTH_AT}}, DOWN[4] = {{0, WEST_AT, EAST_AT}, {2, EAST_AT, WEST_AT}, {3, NORTH_AT, SOUTH_AT}, {1, SOUTH_AT, NORTH_AT}};
    uint8_t *const design = part_of(piece + DESIGN, DESIGN_PART);
    void *const all = at<void *>(ALL);
    const uint32_t kind = ask(piece, KIND_OF);
    const auto side = [piece](uint32_t which) { return in<uint8_t *>(piece, which); };
    const auto special = [design] {
        const uint32_t *const its = in<const uint32_t *>(design, CORNERS);
        return its && *its & HAS_MORE;
    };
    const auto more_model = [design, piece](uint32_t which) { return tell(0x730770, design, which, (uint32_t)piece[SLOPES]); };
    const auto model = [design, piece](uint32_t which) { return tell(0x730720, design, which, (uint32_t)piece[SLOPES]); };
    if (kind == FLAT) {
        const int32_t x = piece[X], z = piece[Z];
        const auto is_beside = [&](uint32_t which, int32_t its_x, int32_t its_z, uint32_t from) { return side(which) || tell(0x4cc880, all, (uint32_t)SQUARE, its_x, its_z, in(piece, HEIGHT), from); };
        uint32_t beside = 0;
        if (is_beside(WEST_AT, x - 1, z, 0)) beside |= 1;
        if (is_beside(EAST_AT, x + 1, z, 2)) beside |= 2;
        if (is_beside(NORTH_AT, x, z - 1, 3)) beside |= 4;
        if (is_beside(SOUTH_AT, x, z + 1, 1)) beside |= 8;
        if (*in<const uint32_t *>(design, CORNERS) & HAS_CORNERS) {   // (one at a corner touches both of those beside)
            uint8_t *const west = side(WEST_AT), *const east = side(EAST_AT), *const north = side(NORTH_AT), *const south = side(SOUTH_AT);
            const auto meets = [](uint8_t *one, uint32_t by, uint8_t *other, uint32_t by_other) { return one && in(one, by) && in(one, by) == in(other, by_other); };
            if (north && meets(west, NORTH_AT, north, WEST_AT)) beside |= 0x10;
            if (north && meets(east, NORTH_AT, north, EAST_AT)) beside |= 0x20;
            if (south && meets(west, SOUTH_AT, south, WEST_AT)) beside |= 0x40;
            if (south && meets(east, SOUTH_AT, south, EAST_AT)) beside |= 0x80;
        }
        const uint8_t look = at<const uint8_t[1]>(SHARED)[beside];
        *turned = look >> 6;
        if (special() && !(beside & 0xf))
            if (const uint32_t its = more_model(0)) return its;
        return model(look & 0x3f);
    }
    if (kind == UNUSED || kind > SLOPE_TOO) return 0;
    const uint32_t slopes = piece[SLOPES];
    bool is_first = true, is_last = true;
    if (slopes <= 3) {
        const Way &way = (kind == STEPS || kind == SLOPE ? UP : DOWN)[slopes];
        *turned = way.turned;
        is_first = !side(way.before), is_last = !side(way.after);
    }
    if (kind == STEPS || kind == STEPS_TOO) {
        if ((is_first || is_last) && special())
            if (const uint32_t its = more_model(is_first ? is_last ? 1 : 2 : 3)) return its;
        return model(0xe);
    }
    const auto leads_on = [&](uint32_t table) {
        const uint8_t which = at<const uint8_t[1]>(table)[slopes * 4];
        return which <= 4 && in<uint8_t *[5]>(piece, WEST_AT)[which];
    };
    const bool leads_up = leads_on(UPPER), leads_down = leads_on(LOWER);
    uint32_t look = 0xf;
    if (leads_up) look = leads_down ? 0x12 : kind == SLOPE ? 0x11 : 0x10;
    else if (leads_down) look = kind == SLOPE ? 0x10 : 0x11;
    if ((is_first || is_last) && special()) {
        const uint32_t ends = is_first ? is_last ? 0 : 1 : 2;
        if (const uint32_t its = more_model(4 + (look - 0xf) * 3 + ends)) return its;
    }
    return model(look);
}

// ---- 0xbded20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Answer { uint32_t what; uint32_t from; void *values; uint32_t how; };
Answer *__thiscall steps_followed(uint8_t *self, uint8_t *place, void *given) {   // short steps on numbers, which say in the end how something is to be drawn
    g_repeats_zzzzx++;
    enum : uint32_t { MANY = 4, OF = 0xc, HOWS = 0x10, STEPS = 0x14, OWN = 0x18, ITS_FROM = 0x24, ITS_VALUES = 0x14, ROOM = 0x4a4, PAGE = 0x4000, PAGE_BITS = 14 };
    enum Step : uint16_t { NOTHING, COPY, MATRIX, THREE_ROWS, THREE_BY_THREE, FOUR, THREE, TWO, ONE, JUMP_UNLESS, IS_SAME, FROM_CLOCK, FROM_LIST, UNUSED, ANSWERS };
    struct Numbers { uint32_t unknown0[2]; uint8_t *pages[133]; } numbers;
    struct List { const uint32_t *all; uint32_t many; };
    static_assert(sizeof(Numbers) == 0x21c);
    const uint16_t *step = in<const uint16_t *>(self, STEPS);
    Answer *const answer = tell<Answer *>(0xbdd860, place + ROOM, in<uint16_t>(self, MANY) + (uint32_t)sizeof(Answer), 4u);
    answer->from = in(in<void *>(self, OF), ITS_FROM);
    answer->what = 0;
    answer->values = answer + 1;
    answer->how = 0;
    const auto answered = [self, answer](const uint16_t *its) {
        answer->what = its[1];
        answer->how = in<const uint32_t *>(self, HOWS)[its[2]];
        return answer;
    };
    step = in<const uint16_t *>(self, STEPS);
    if (*step == ANSWERS) return answered(step);
    void *const its = in<void *>(self, OF);
    tell(0xbdeb50, &numbers, given, self + OWN, in(its, ITS_FROM), in(its, ITS_VALUES), answer->values);
    const auto number = [&numbers](uint16_t which) { return tell<const uint32_t *>(0xbdd0d0, &numbers, (uint32_t)which); };
    const auto kept_at = [&numbers](uint16_t where) { return (uint32_t *)(numbers.pages[where >> PAGE_BITS] + where % PAGE); };
    static const uint8_t SIZES[] = {0, 0, 64, 48, 36, 16, 12, 8, 4};
    for (;;) switch (*step) {
        case NOTHING: return nullptr;
        case COPY: {
            const uint32_t *const from = number(step[3]);
            memcpy(kept_at(step[2]), from, step[1]);
            step += 4;
            break;
        }
        case MATRIX: case THREE_ROWS: case THREE_BY_THREE: case FOUR: case THREE: case TWO: case ONE: {
            const uint32_t *const from = number(step[2]);
            memcpy(kept_at(step[1]), from, SIZES[*step]);
            step += 3;
            break;
        }
        case JUMP_UNLESS: step += *number(step[1]) ? 3 : step[2]; break;
        case IS_SAME: {
            const uint32_t *const other = number(step[3]), *const one = number(step[2]);
            *kept_at(step[1]) = *one == *other;
            step += 4;
            break;
        }
        case FROM_CLOCK: {
            void *const clock = (void *)(uintptr_t)*number(step[2]);
            const uint32_t value = clock ? tell(0xbdc4f0, clock, *number(step[3])) : 0;
            *kept_at(step[1]) = value;
            step += 4;
            break;
        }
        case FROM_LIST: {
            const List *const list = (const List *)(uintptr_t)*number(step[2]);
            const uint32_t value = list ? list->all[*number(step[3]) % list->many] : 0;
            *kept_at(step[1]) = value;
            step += 4;
            break;
        }
        case ANSWERS: return answered(step);
        default: break;   // (there are none such: it would never end)
        }
}

// ---- 0xc4e200 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *shape_begun() {   // (nothing in it yet)
    uint8_t *const its = (uint8_t *)memory(0x30);
    if (!its) return nullptr;
    memset(its, 0, 0x2c);
    in(its, 0) = 0xfb7160;
    in<uint16_t>(its, 0xc) = in<uint16_t>(its, 0x18) = 0xffff;
    return its;
}
struct Reader {   // a file of the game's own to read from
    uint32_t words[4];
    explicit Reader(const char *name) { tell(0xbe5b20, this, name, 0u); }
    Reader(const Reader &) = delete;
    ~Reader() { of(0xbe4f30, this); }
    bool is_open() { return of<uint8_t>(0xbe40d0, this) != 0; }
    bool gives(void *to, int32_t bytes) { return tell<int32_t>(0xbe5020, this, to, bytes) == bytes; }
    template <class T> bool gives(T &to) { return gives(&to, sizeof(T)); }
};
uint8_t __fastcall shaders_read_back(uint8_t *self) {   // those kept from the last time, when they are for this card; else none are kept
    g_repeats_zzzzx++;
    enum : uint32_t { IS_KEPT = 4, MORE = 8, KINDS = 0x4c, SHAPES = 0x5c, SHAPES_TOO = 0x6c, BY_KEY = 0x94, BY_KEY_TOO = 0x7c, STATES = 0xac, CARD_KIND = 0xc4, CARD_DRIVER = 0xc8, IS_OURS = 0x435453, VERSION = 0x10000, IS_STATE = 0x44534353 };
    struct Header { uint32_t what, version, card, driver, kinds, shapes, shapes_too, keys, keys_too, states; };
    struct List { uint32_t many, unknown4[2]; void **all; };
    static_assert(sizeof(Header) == 0x28);
    of(0xc48240, self);
    if (!self[IS_KEPT]) return 0;
    self[IS_KEPT] = 0;
    Reader file("STCache.bin");
    const auto is_all_read = [self, &file] {
        Header header;
        if (!file.is_open() || !file.gives(header) || header.what != IS_OURS || header.version != VERSION || header.card != in(self, CARD_KIND) || header.driver != in(self, CARD_DRIVER)) return false;
        const auto list_read = [&file](List &list, uint32_t many, uint32_t room_begun, uint32_t room_made, uint32_t read, auto made) {   // (the first is none)
            const auto added = [&](void *one) {
                tell(room_made, &list, list.many + 1);
                list.all[list.many] = one;
                list.many++;
            };
            tell(room_begun, &list, many);
            added(nullptr);
            for (uint32_t i = 1; i < many; i++) {
                void *const one = made();
                if (!tell<uint8_t>(read, one, &file)) {
                    deleted(one);
                    return false;
                }
                added(one);
            }
            return true;
        };
        if (!list_read(in<List>(self, KINDS), header.kinds, 0xc47c00, 0xc48d50, 0xc46ec0, [] { return made_in(0x24, 0xc46de0); })) return false;
        if (!list_read(in<List>(self, SHAPES), header.shapes, 0xc47c90, 0xc48db0, 0xc470a0, [] { return made_in(0x30, 0xc46f10); })) return false;
        if (!list_read(in<List>(self, SHAPES_TOO), header.shapes_too, 0xc47c90, 0xc48db0, 0xc470a0, shape_begun)) return false;
        const auto keys_read = [&file](void *to, uint32_t many) {
            tell(0xc489c0, to, many);
            for (uint32_t i = 0; i < many; i++) {
                struct { uint32_t words[4]; void *letters; } key = {};
                uint32_t which = 0;
                if (!tell<uint8_t>(0xc440c0, &key, &file) || !file.gives(which)) {
                    freed(key.letters);
                    return false;
                }
                const uint32_t its = which;
                tell(0xc47380, to, &key, &its);
            }
            return true;
        };
        if (!keys_read(self + BY_KEY, header.keys) || !keys_read(self + BY_KEY_TOO, header.keys_too)) return false;
        tell(0xc48ac0, self + STATES, header.states);
        for (uint32_t i = 0; i < header.states; i++) {
            struct { uint32_t kind, more[11]; } state = {};
            uint32_t what, which = 0;
            if (!file.gives(what) || what != IS_STATE || !file.gives(state.kind) || !file.gives(state.more) || !file.gives(which)) return false;
            const uint32_t its = which;
            tell(0xc47660, self + STATES, &state, &its);
        }
        return ask<uint8_t>(in<void *>(self, MORE), 4, &file) != 0;
    };
    if (is_all_read()) return 1;
    of(0xc48240, self);
    return 0;
}

// ---- 0xa495e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sandbox_window_ended(uint8_t *self) {   // with its buttons and lists; the libraries that it looked in are the game's own again
    g_repeats_zzzzx++;
    static const uint32_t TABLES[][2] = {{0, 0xf8e338}, {4, 0xf8e320}, {0xd4, 0xf8e2f4}, {0xf4, 0xf8e2ec}, {0x170, 0xf8e2e8}, {0x174, 0xf8e2e4}};
    enum : uint32_t { ROWS_MANY = 0x240, PAGES = 0x100, PAGES_MANY = 5, SHOWN = 0x18c, HAS_LIBRARY = 0x39c, LIBRARY = 0x364, THE_ONE = 0x1342900 };
    tables_set(self, TABLES);
    deleted_all(self, {0x340, 0x32c, 0x314, 0x250, 0x2b4, 0x244, 0x230, 0x254, 0x2ac, 0x2b8, 0x2b0, 0x310, 0x318, 0x31c, 0x320, 0x328, 0x324, 0x330, 0x334, 0x338, 0x33c, 0x344, 0x350, 0x348, 0x354, 0x358});
    static const uint16_t ROWS[] = {0x23c, 0x248, 0x234, 0x228};
    for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++)
        for (const uint16_t row : ROWS) deleted(in<void **>(self, row)[i]);
    deleted_all(self, {0x34c, 0x35c});
    for (uint32_t i = 0; i < PAGES_MANY; i++) {
        void *&page = in<void *[PAGES_MANY]>(self, PAGES)[i];
        deleted(page);
        page = nullptr;
    }
    of(0xa46fa0, self);
    deleted(in<void *>(self, SHOWN));
    in(self, SHOWN) = 0;
    if (self[HAS_LIBRARY]) {
        const FilesHeld held;
        for (uint32_t place = 4; place--;) {
            Source none;
            void *const its = of<void *>(0xbd9ad0, &none);
            looks_in(self + LIBRARY, place, its);
        }
    }
    at(THE_ONE) = 0;
    of(0xbd99e0, self + LIBRARY);
    of(0xa494f0, self + 0x2bc);
    of(0xa494f0, self + 0x258);
    freed_all(self, {0x248, 0x23c, 0x234, 0x228});
    of(0x6a69d0, self + 0x190);
    of(0x440ed0, self + 0x174);
    of(0xa47070, self);
}

// ---- 0x4c23e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall attraction_ended(uint8_t *self) {   // with what is told of it
    g_repeats_zzzzx++;
    static const uint32_t TABLES[][2] = {{0, 0xf32088}, {4, 0xf32084}, {0x40, 0xf31ff8}, {0x50, 0xf31fd4}, {0x54, 0xf31fb0}};
    enum : uint32_t { SHOWN = 0xac, LIST = 0xcc, NUMBER = 0xb0 };
    tables_set(self, TABLES);
    ended_with(in<void *>(self, SHOWN), 0x443fe0);
    Listed *one = in<Listed *>(self, LIST);
    if (one->next)
        while (one) {
            Listed *const next = one->next->next ? one->next : nullptr;
            unlink((Node *)one);
            deleted(one->its);
            destroyed(one);
            one = next;
        }
    if (const uint32_t number = in(self, NUMBER)) tell(0x4cce20, at<void *>(ALL), number);
    freed_all(self, {0x134, 0x12c});
    of(0x4c2370, self + 0x108);
    reference_gone(self, 0xe8);
    of(0x58ee00, self + 0xb8);
    freed_all(self, {0x9c});
    let_go(in<Block>(self, 0x6c));
    let_go(in<Block>(self, 0x68));
    of(0x58ea10, self + 0x54);
    in(self, 0x40) = 0xf31e20;
    of(0x800940, self);
}

// ---- 0xbce410 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint16_t *__fastcall form_filled(uint16_t *to, uint32_t size, const uint16_t *form, uint8_t **given) {   // a text with what is given put in; fractions are written by the library, as bytes
    g_repeats_zzzzx++;
    enum : uint32_t { SPACE = ' ', TEN = 10, SIXTEEN = 16, OF_O = 7 };   // (seven, not eight)
    uint16_t *end = to;
    uint32_t left = size - 1;
    const auto next_given = [given]() -> uint32_t {
        *given += 4;
        return ((const uint32_t *)*given)[-1];
    };
    const auto put = [&end, &left](const auto *from) {   // no more than there is room for
        uint32_t many = 0;
        while (from[many]) many++;
        if (many > left) many = left;
        uint32_t i = 0;
        for (; i < many && from[i]; i++) end[i] = from[i];
        end[i] = 0;
        end += many;
    };
    const auto put_number = [&end](int32_t number, uint32_t room, uint32_t base) {
        ((void(__fastcall *)(int32_t, uint32_t, uint16_t *, uint32_t))0xbce310)(number, room, end, base);
        while (*end) end++;
    };
    while (left) {
        uint16_t letter = *form++;
        if (!letter) break;
        if (letter != '%') *end++ = letter;
        else {
            uint16_t *const start = end;
            const uint16_t *const how = form;
            uint32_t width = 0;
            bool has_plus = false, is_to_left = false;
            for (;; ) {
                letter = *form++;
                for (; letter >= '0' && letter <= '9'; letter = *form++) width = width * 10 + letter - '0';
                if (letter == '+') has_plus = true;
                else if (letter == '-') is_to_left = true;
                else if (letter != 'l') break;
            }
            switch (letter) {
            case 0: form--; break;
            case '.': case 'E': case 'G': case 'e': case 'f': case 'g': {
                char its_form[0x80], written[0x200];
                const uint32_t many = (uint32_t)(form - how);
                uint32_t i = 0;
                its_form[0] = '%';
                for (; i < many && how[i]; i++) its_form[i + 1] = (char)how[i];
                its_form[i + 1] = 0;
                *given += 8;
                print(written, its_form, ((const double *)*given)[-1]);
                uint32_t length = (uint32_t)strlen(written);
                if (length > left) length = left;
                for (i = 0; i < length - 1 && written[i]; i++) end[i] = (uint8_t)written[i];   // (all but the last)
                end[i] = 0;
                end += length;
                width = length;
                break;
            }
            case 'C': case 'c': *end++ = (uint16_t)next_given(); break;
            case 'o': put_number(next_given(), left, OF_O); break;
            case 'X': case 'x': put_number(next_given(), left, SIXTEEN); break;
            case 'u': {
                uint32_t room = left;
                if (has_plus) *end++ = '+', room--;
                put_number(next_given(), room, TEN);
                break;
            }
            case 'd': case 'i': {
                int32_t number = next_given();
                uint32_t room = left;
                if (number < 0) *end++ = '-', room--, number = (int32_t)(0u - (uint32_t)number);
                else if (has_plus) *end++ = '+', room--;
                put_number(number, room, TEN);
                break;
            }
            case 's': put((const uint16_t *)(uintptr_t)next_given()); break;
            case 'S': put((const uint8_t *)(uintptr_t)next_given()); break;
            default: *end++ = letter;
            }
            const uint32_t many = (uint32_t)(end - start);
            if (many < width) {
                const uint32_t rest = size - (uint32_t)(end - to) - 1;
                const uint32_t spaces = width - many < rest ? width - many : rest;
                if (!is_to_left) {
                    memmove(start + spaces, start, many * 2);
                    end = start;   // (what comes after is written over it)
                }
                if ((int32_t)spaces > 0)
                    for (uint32_t i = 0; i < spaces; i++) *end++ = SPACE;
            }
        }
        left = size - (uint32_t)(end - to) - 1;
    }
    *end = 0;
    return to;
}

// ---- 0x75b690 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall guest_rides(uint8_t *self, uint32_t time) {   // from choosing a ride to getting off it, one step after another; those of a group begin together
    g_repeats_zzzzx++;
    enum : uint32_t { WAITS = 0x4b4, IS_HELD_BACK = 0x404, DOES = 0x190, STEP = 0x194, RIDES = 0xe, THE_GROUPS = 0x1306194, ARE_THERE = 0x5c, MANY = 0x48, CARRIED_BY = 0x4ec, CARRIER = 0x1306920, IS_CARRYING = 0xe4 };
    enum : uint32_t { WISHES = 0x400, RIDE_REF = 0x1bc, WALKS_FOR = 0x494, IS_DONE = 0x758dc0, DOES_NOW = 0x7cd220, WANDERS = 6, STATION_OF = 0x6f0c40, WALKS = 0x7c4970, HURRY = 0x7c3100 };
    enum Step : uint32_t { CHOOSES, GOES, GETS_ON, RIDING, GETS_OFF };
    uint32_t &step = in(self, STEP);
    const auto member = [](void *group, int32_t i) { return tell<uint8_t *>(0x773710, group, i); };
    const auto does = [self](uint32_t what) { tell(DOES_NOW, self, what, 0u); };
    const auto is_at = [self, &step](Step its) { return step == its; };
    const auto rides = [self] { return in(self, DOES) == RIDES; };
    const auto ride = [self] { return object_at(self, RIDE_REF); };
    if (self[WAITS] && step != GETS_OFF) {
        uint8_t *groups = at<uint8_t *>(THE_GROUPS);
        if (!groups) groups = called<uint8_t *>(0x708520);
        if (groups[ARE_THERE] & 1) {
            void *const group = of<void *>(0x758b10, self);
            bool are_all_off = true;
            if (group) {
                for (int32_t i = 0; i < in<int32_t>(group, MANY); i++) {
                    uint8_t *const one = member(group, i);
                    if (one == self || (one && (in(one, DOES) != RIDES || in(one, STEP) != GETS_OFF))) continue;
                    are_all_off = false;
                    self[WAITS] = 0;
                    self[IS_HELD_BACK] = 1;
                }
                if (are_all_off) {
                    tell(0x772ef0, group, 6u);
                    for (int32_t i = 0; i < in<int32_t>(group, MANY); i++) member(group, i)[IS_HELD_BACK] = 0;
                }
            } else self[IS_HELD_BACK] = 0;
            if (are_all_off) {
                self[WAITS] = 0;
                does(0);
                return;
            }
        }
    }
    uint8_t *const carrier = part_of(self + CARRIED_BY + 4, CARRIER);
    if (carrier && in(carrier, IS_CARRYING)) {
        tell(0x758e60, self, 6u);
        tell(0x780b90, carrier, self);
        return;
    }
    if (rides() && is_at(CHOOSES)) {
        void *chosen;
        if (tell<uint8_t>(0x76e140, called<void *>(0x757f50), self + WISHES, &chosen)) {
            uint8_t *const to = self + RIDE_REF;
            void *const its = chosen;
            forget(to);
            refer(to, of<uint8_t *>(0x805700, its));
            step = GOES;
        } else {
            of(IS_DONE, self);
            does(WANDERS);
        }
    }
    if (rides() && is_at(GOES)) {
        uint32_t place[6];
        void *const station = ride() ? of<void *>(STATION_OF, ride()) : nullptr;
        if (station && tell<uint8_t>(0x7c9e60, self, tell(0x726930, of<void *>(0x7089e0, station), place))) {
            step = GETS_ON;
            in(self, WALKS_FOR) = 200;
        } else if (!station || !tell<uint8_t>(0x7597d0, self, of(0x7089e0, station))) {
            of(IS_DONE, self);
            does(WANDERS);
        }
    }
    if (!rides()) return;
    if (is_at(GETS_ON)) {
        of(HURRY, self);
        const uint32_t walked = ride() && of(STATION_OF, ride()) ? tell(WALKS, self, time) : 1;
        if (walked == 1) {
            of(IS_DONE, self);
            does(WANDERS);
        } else if (walked == 2) {
            of(IS_DONE, self);
            step = RIDING;
        }
    }
    if (!rides()) return;
    if (is_at(RIDING)) {
        uint32_t place[6];
        void *way_out = nullptr;
        if (ride() && !(way_out = of<void *>(0x40a140, ride())))
            if (void *const station = of<void *>(STATION_OF, ride())) way_out = tell<void *>(0x708a30, station, 1.0f, 0.5f);
        void *const gate = way_out ? of<void *>(0x786a40, way_out) : nullptr;
        if (gate && tell<uint8_t>(0x7c9e60, self, tell(0x726930, gate, place))) {
            of(IS_DONE, self);
            step = GETS_OFF;
        } else {
            if (way_out) of(IS_DONE, self);
            does(WANDERS);
        }
    }
    if (!rides() || !is_at(GETS_OFF)) return;
    of(HURRY, self);
    const uint32_t walked = tell(WALKS, self, time);
    if (walked == 1 || walked == 2) does(WANDERS);
}

// ---- 0xca6cc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Shelf {   // room for many small things in one piece of memory; the free parts say in it which free ones are beside them
    struct Part { uint32_t from; uint16_t before, after; };   // (its lowest bit says that it is used)
    struct Free { uint16_t before, after; };
    Part *parts;
    uint8_t *room;
    uint16_t unknown8, unused;
    uint32_t from(uint16_t which) const { return parts[which].from & ~1u; }
    Free &free(uint16_t which) const { return *(Free *)(room + from(which)); }
    void put_back(uint16_t which) {
        parts[which].after = unused;
        unused = which;
    }
    void left_out(uint16_t which) {   // of the free ones
        const Free its = free(which);
        free(its.after).before = its.before;
        free(its.before).after = its.after;
    }
};
uint16_t __thiscall shelf_given(Shelf *self, uint32_t size) {   // which part is it now; none is nought
    g_repeats_zzzzx++;
    enum : uint32_t { LEAST = 4 };
    size = (size + 3) & ~3u;
    const uint16_t rest = of<uint16_t>(0xca6bc0, self);
    if (!rest) return 0;
    for (uint16_t one = self->free(0).after; one; one = self->free(one).after) {
        const int32_t over = (int32_t)(self->from(self->parts[one].after) - self->parts[one].from - size);
        if (over < 0) continue;
        if (over >= (int32_t)LEAST) {   // what is left over is a part of its own
            Shelf::Part *const parts = self->parts;
            self->left_out(one);
            parts[rest].from = parts[one].from + size;
            parts[rest].before = one;
            parts[rest].after = parts[one].after;
            parts[parts[one].after].before = rest;
            parts[one].after = rest;
            self->free(rest).before = 0;
            self->free(rest).after = self->free(0).after;
            self->free(self->free(0).after).before = rest;
            self->free(0).after = rest;
        } else {
            if (!self->free(one).after) break;   // (the last is never used up)
            self->left_out(one);
            self->put_back(rest);
        }
        self->parts[one].from |= 1;
        return one;
    }
    self->put_back(rest);
    return 0;
}

// ---- 0x421160 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenery_window_ended(uint8_t *self) {   // with its buttons, its pages and what was held
    g_repeats_zzzzx++;
    static const uint32_t TABLES[][2] = {{0, 0xf27898}, {4, 0xf27884}, {0xd4, 0xf27880}, {0xe8, 0xf2786c}, {0xf0, 0xf27864}, {0xf8, 0xf2785c}};
    enum : uint32_t { PAGES = 0x124, PAGES_MANY = 0x128, NAME = 0x19c, HELD = 0x12c, ROWS = 0x118, ROW_SIZE = 0x2c, HEARS = 0xf8, HEARS_OF = 0xfc };
    tables_set(self, TABLES);
    deleted_all(self, {0x100, 0x104, 0x158, 0x160, 0x164, 0x168, 0x16c, 0x154, 0x14c, 0x150, 0x15c, 0x18c, 0x170, 0x174, 0x178, 0x17c, 0x180});
    of(0x420da0, self);
    for (int32_t i = 0; i < in<int32_t>(self, PAGES_MANY); i++) {
        deleted(in<void **>(self, PAGES)[i]);
        in<void **>(self, PAGES)[i] = nullptr;
    }
    freed_all(self, {PAGES});
    in(self, PAGES_MANY) = 0;
    let_go(in<Block>(self, NAME));
    ended_at(self, HELD);
    freed_all(self, {PAGES});
    if (uint32_t *const rows = in<uint32_t *>(self, ROWS)) {
        each_ended(rows, ROW_SIZE, 0x41d990);
        in(self, ROWS) = 0;
    }
    freed_all(self, {0x110, 0x108});
    in(self, HEARS) = 0xf27108;
    if (void *const of_it = in<void *>(self, HEARS_OF)) tell(0x672160, of_it, self + HEARS);
    of(0xcd2b50, self + 0xf0);
    of(0x6835a0, self + 0xe8);
    of(0x4676d0, self);
}

// ---- 0xa7a3a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall songs_ended(uint8_t *self) {   // all that was read, the letters of their names, and what was made of them
    g_repeats_zzzzx++;
    static const uint32_t TABLES[][2] = {{0, 0xf8f998}, {4, 0xf8f990}, {0xc, 0xf8f98c}};
    enum : uint32_t { ANOTHER = 0x13429b4, SONGS = 0x50c0, SONGS_MANY = 0x50c4, NAMES = 0x4c, NAMES_MANY = 0x50, SHOWN = 0x98, SHOWN_MANY = 0xac, PARTS = 0x30b0, PARTS_MANY = 0x400, LAST = 0x50b0, PLAYER = 0x94 };
    struct Name { void *letters; uint32_t unknown4[2]; };
    tables_set(self, TABLES);
    deleted(at<void *>(ANOTHER));
    for (int32_t i = 0; i < in<int32_t>(self, SONGS_MANY); i++) {
        of(0xa7a100, in<void **>(self, SONGS)[i]);
        ended_with(in<void **>(self, SONGS)[i], 0xa79ee0);
    }
    for (int32_t i = 0; i < in<int32_t>(self, NAMES_MANY); i++) freed(in<const Name *>(self, NAMES)[i].letters);
    for (int32_t i = 0; i < in<int32_t>(self, SHOWN_MANY); i++) deleted((&in<void *>(self, SHOWN))[i]);
    for (uint32_t i = 0; i < PARTS_MANY; i++) freed((&in<void *>(self, PARTS))[i]);
    freed(in<void *>(self, LAST));
    deleted(in<void *>(self, PLAYER));
    called<void>(0xa7a9a0);
    freed_all(self, {0x50d4, 0x50cc, 0x50c0, 0x50b4, 0x84, 0x78, 0x6c, 0x60, 0x54, 0x4c, 0x40});
    of(0x440ed0, self + 0xc);
    of(0xcd2b50, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0xb56ec0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall shore_looked_at(uint8_t *self, uint8_t *who, uint32_t with) {   // is there still water of the same pool where they stand? each square is asked once
    g_repeats_zzzzx++;
    enum : uint32_t { STEP = 0x104, WHO = 0x108, WITH = 0x10c, IS_THERE = 0x110, X = 0x100, Z = 0x108, GROUND = 0x54, THE_POOLS = 0x12f468c };
    enum Known : uint16_t { SAID_SHORE = 0x40, IS_SHORE = 0x80, HAS_DEPTH = 0x100, IS_WATER = 0x200, SAID_WATER = 0x400 };
    struct Map { uint32_t unknown0[25]; int32_t wide, high; const uint32_t (*squares)[6]; };
    struct Pools { uint32_t unknown0[2]; int32_t wide; uint32_t unknownc; uint16_t *known; uint32_t unknown14[7]; float *depths; };
    static_assert(offsetof(Map, wide) == 0x64 && offsetof(Pools, depths) == 0x30);
    in(self, STEP) = 0;
    in(self, 0) = 0xf9aa6c;
    in<void *>(self, WHO) = who;
    in(self, WITH) = with;
    self[IS_THERE] = 1;
    const uint32_t x = in(who, X), z = in(who, Z);
    void *const land = called<void *>(0x40a090);
    made_known(land);
    uint8_t column, row;
    tell(0x8bcc90, in<void *>(land, GROUND), x, z, &column, &row);
    const Map *const map = called<const Map *>(0x491140);
    const auto is_there = [map, column, row] {
        if (column >= map->wide || row >= map->high) return false;
        const uint32_t which = map->squares[map->wide * row + column][0];
        if (which == ~0u) return false;
        Pools *pools = at<Pools *>(THE_POOLS);
        if (!pools) pools = called<Pools *>(0x494470);
        const int32_t c = column, r = row;
        const auto square = [pools, c, r] { return pools->wide * r + c; };
        uint16_t &known = pools->known[square()];
        if (!(known & SAID_WATER)) {
            const bool is_water = tell<uint8_t>(0x494920, pools, c, r) != 0;
            known |= is_water ? SAID_WATER | IS_WATER : SAID_WATER;
        }
        if (!(known & IS_WATER) || tell(0x4948d0, pools, c, r) != which) return false;
        if (!(known & HAS_DEPTH)) {
            known |= HAS_DEPTH;
            float &depth = pools->depths[square()];
            depth = tell<float>(0x492ed0, pools, c, r);
        }
        if (pools->depths[square()] > 0) return false;
        if (!(known & SAID_SHORE)) {
            const bool is_shore = tell<uint8_t>(0x492730, pools, c, r) != 0;
            known |= is_shore ? SAID_SHORE | IS_SHORE : SAID_SHORE;
        }
        return (known & IS_SHORE) != 0;
    };
    if (!is_there()) self[IS_THERE] = 0;
    return self;
}

// ---- 0xc1bbb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t *__fastcall line_split(uint32_t *result, void *options, const char *line, uint32_t with) {   // at its spaces, except between quotes
    g_repeats_zzzzx++;
    enum : uint32_t { WRONG = 0xf270d4, NOT_CLOSED = 0x3e03, FILE_AT = 0x13d28c0, FILE_NAME = 0xfaff64, LINE_AT = 0x10f2e60, LINE = 0xee, SAID = 0x13d28c8, SAID_LAST = 0x13d2947, SAID_MOST = 0x7f };
    enum State { BETWEEN, IN_WORD, IN_QUOTES, AFTER_SLASH } state = BETWEEN;
    static const char LETTERS[] = "\"'?\\abfnrtv", MEANT[] = "\"'?\\\a\b\f\n\r\t\v";
    const auto is_space = [](char letter) { return ((int(__cdecl *)(int))0xdde895)(letter) != 0; };
    char *words[512], letters[0x400], *to = letters;
    uint32_t many = 0;
    for (const char *next = line; *next; next++) {
        const char letter = *next;
        switch (state) {
        case BETWEEN:
            if (is_space(letter)) break;
            words[many++] = to;
            state = letter == '"' ? IN_QUOTES : IN_WORD;
            if (state == IN_WORD) *to++ = letter;
            break;
        case IN_WORD:
            if (is_space(letter)) *to++ = 0, state = BETWEEN;
            else *to++ = letter;
            break;
        case IN_QUOTES:
            if (letter == '"') *to++ = 0, state = BETWEEN;
            else if (letter == '\\') state = AFTER_SLASH;
            else *to++ = letter;
            break;
        case AFTER_SLASH:
            if (const char *const which = strchr(LETTERS, letter)) *to++ = MEANT[which - LETTERS];
            else *to++ = '\\', *to++ = letter;
            state = IN_QUOTES;
        }
    }
    if (state == IN_QUOTES || state == AFTER_SLASH) {
        ((void(__cdecl *)(const char *))0xde073a)("Quoted option not closed\n");
        result[0] = WRONG;
        result[1] = NOT_CLOSED;
        at(FILE_AT) = FILE_NAME;
        at(LINE_AT) = LINE;
        ((void(__cdecl *)(char *, const char *, uint32_t))0xddef30)(&at<char>(SAID), line, SAID_MOST);
        at<uint8_t>(SAID_LAST) = 0;
        return result;
    }
    if (state == IN_WORD) *to = 0;
    uint32_t from = 0;
    ((void(__fastcall *)(uint32_t *, void *, uint32_t *, char **, uint32_t, uint32_t))0xc1b6d0)(result, options, &from, words, many, with);
    return result;
}

// ---- 0x59a7d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall coaster_group_ended(uint8_t *self) {   // the pieces of its line one after another; those who hear of it are told
    g_repeats_zzzzx++;
    static const uint32_t TABLES[][2] = {{0, 0xf3da98}, {4, 0xf3da94}, {0x40, 0xf3da08}};
    enum : uint32_t { ITS_LINE = 0x6c, LIST = 0xb8, THINGS = 0xd0, THINGS_MANY = 0xd4, THE_TOLD = 0x133a1d8 };
    tables_set(self, TABLES);
    for (uint8_t *one = other<LINE>(self, ITS_LINE); one;) {
        uint8_t *const next = of<uint8_t *>(0x5d49d0, one);
        ask(one, 0, 1u);
        one = next;
    }
    list_ended(in<Listed *>(self, LIST), [](void *) {});
    for (int32_t i = 0; i < in<int32_t>(self, THINGS_MANY); i++)
        if (void *const thing = in<void **>(self, THINGS)[i]) ask(thing, 4, 1u);
    if (in(self, KNOWN) & 1) {
        uint32_t reference[5];
        in_place::reference_to(reference, self);
        one_of(THE_TOLD, 0x1b8, 0x92f800);
        tell(0x937420, at<void *>(THE_TOLD), reference);
        reference_ended(reference);
    }
    freed_all(self, {THINGS});
    ended_at(self, 0x88);
    ended_at(self, ITS_LINE);
    ended_at(self, 0x50);
    in(self, 0x40) = 0xf31e20;
    of(0x800940, self);
}

// ---- 0x9911e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void refers_to_nothing(uint8_t *to) {   // (as a reference to nothing, which is then ended)
    uint32_t nothing[5];
    in_place::reference_null(nothing);
    refers_as(to, (uint8_t *)nothing);
    of(0x40f730, nothing);
}
void __fastcall row_added(uint8_t *self) {   // an empty one after the others
    g_repeats_zzzzx++;
    enum : uint32_t { ROWS = 0x104, MANY = 0x108, SIZE = 0x58, KIND = 0x14, NAME = 0x18, OTHER = 0x1c, IS_CHOSEN = 0x40 };
    static const uint8_t NOUGHTS[] = {0x30, 0x38, 0x3c, 0x34, 0x44, 0x48, 0x4c};
    const uint32_t which = in(self, MANY);
    tell(0x98fe90, self + ROWS, which + 1);
    uint8_t *const row = in<uint8_t *>(self, ROWS) + which * SIZE;
    refers_to_nothing(row);
    in(row, KIND) = 0;
    let_go(in<Block>(row, NAME));
    in<Block>(row, NAME) = wide_text("");
    refers_to_nothing(row + OTHER);
    for (const uint8_t one : NOUGHTS) in(row, one) = 0;
    row[IS_CHOSEN] = 0;
}

// ---- 0x5fcce0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall keys_named(uint8_t *self, Block *to) {   // "Alt+Shift+Ctrl+A": those to press for something
    g_repeats_zzzzx++;
    enum : uint32_t { FLAGS = 0x94, IS_OWN = 4, WHAT = 0x134, MAY_CHANGE = 0x3c, OWN_KEYS = 0x120, ITS_KEYS = 0x24, DEVICE = 0xf000000, KEYBOARD = 0x2000000, SIDE = 0x7f0000, NAMES = 0x10eef0c };
    enum : uint32_t { ALT_NAME = 0x12fef78, SHIFT_NAME = 0x12fe300, CTRL_NAME = 0x12faeec, BETWEEN = 0x13043cc };
    enum Key : uint32_t { CTRL = 0x1d, SHIFT = 0x2a, RIGHT_SHIFT = 0x36, ALT = 0x38, LAST_CTRL = 0x6b, LAST_ALT = 0x76 };
    struct Keys { uint32_t its[4]; int32_t many; } keys;
    struct Name { uint32_t unknown0[2]; const uint16_t *words; };
    tell(0xbd1940, &keys, 0u, 0u, 0u, 0u);
    void *const what = in<void *>(self, WHAT);
    keys = in(self, FLAGS) & IS_OWN && in<uint8_t>(what, MAY_CHANGE) ? in<const Keys>(self, OWN_KEYS) : in<const Keys>(in<void *>(self, WHAT), ITS_KEYS);
    Text last(no_wide_text());
    bool has_ctrl = false, has_shift = false, has_alt = false;
    for (int32_t i = 0; i < keys.many; i++) {
        if ((keys.its[i] & DEVICE) != KEYBOARD) continue;
        const uint32_t key = (keys.its[i] & ~(uint32_t)SIDE) - KEYBOARD;   // (either one of two)
        switch (key) {
        case CTRL: case LAST_CTRL: has_ctrl = true; break;
        case SHIFT: case RIGHT_SHIFT: has_shift = true; break;
        case ALT: case LAST_ALT: has_alt = true; break;
        default: {
            const uint16_t *const words = at<const Name *const[1]>(NAMES)[key]->words;
            let_go(last.block);
            last.block = wide_or_none(words);
        }
        }
    }
    Text all(no_wide_text());
    bool has_one = false;
    const auto put = [&all](const uint16_t *words, uint32_t many) {
        Block &text = all.block;
        room_for(text, text->length + many + 1);
        uint16_t *const end = text->wide + text->length;
        uint32_t i = 0;
        for (; i < many && words[i]; i++) end[i] = words[i];
        end[i] = 0;
        text->length += many;
    };
    const auto put_words = [&put](uint32_t name) {
        const uint16_t *const words = at<const uint16_t *>(name);
        uint32_t many = 0;
        while (words[many]) many++;
        put(words, many);
    };
    if (has_alt) {
        let_go(all.block);
        all.block = wide_or_none(at<const uint16_t *>(ALT_NAME));
        has_one = true;
    }
    if (has_shift) {
        if (has_one) put_words(BETWEEN);
        put_words(SHIFT_NAME);
        has_one = true;
    }
    if (has_ctrl) {
        if (has_one) put_words(BETWEEN);
        put_words(CTRL_NAME);
        has_one = true;
    }
    if (last.block->length) {
        if (has_one) put_words(BETWEEN);
        put(last.block->wide, last.block->length);
    }
    *to = all.shared();
    return to;
}

// ---- 0x87ca90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Drawn {   // one thing to be drawn, with a shader for each of its parts
    uint8_t is_used;
    const uint32_t *what;
    float colour[3], light;
    uint32_t unknown18[2];
    float place[16];
    uint32_t unknown60;
    uint8_t unknown64, unknown65, unknown66;
    int32_t unknown68;
    void **shaders;
    void *sound;
    uint32_t more, unknown78[2];
};
struct Mesh { uint32_t unknown0; void *shader, *look; uint32_t unknownc, flags; };
void *shader_of(void *shader, void *look, const float *colour, float light) { return made_in(4, 0xcc1f30, shader, look, colour[0], colour[1], colour[2], light); }
uint32_t __thiscall drawn_added(uint8_t *self, const float *place, uint32_t *what, const float *colour, float light, uint32_t more) {   // which one it is now
    g_repeats_zzzzx++;
    enum : uint32_t { DRAWN = 0xc, SHADER_LISTS = 0x1310f14, NO_LOOK = 0x1310e60, NOT_DRAWN = 0x9000, SOUND_WITH = 0x10ec9e4, STREAM = 0x13d0e04, FIRST_ROOM = 200 };
    enum Kind : uint32_t { MODEL = 0, SOUND = 2, SKINNED = 3, FLAT = 4 };
    struct Slots { Drawn *all; const uint32_t *free; int32_t used, many; };
    struct Model { uint32_t unknown0[9]; int32_t many; const Mesh *const *meshes; };
    struct Skinned { uint32_t unknown0[14]; int32_t more_many; const Mesh *const *more; uint32_t unknown40; int32_t many; const Mesh *const *meshes; };
    static_assert(sizeof(Drawn) == 0x80 && offsetof(Drawn, shaders) == 0x6c && offsetof(Model, many) == 0x24 && offsetof(Skinned, meshes) == 0x48);
    Slots &slots = in<Slots>(self, DRAWN);
    if (slots.used >= slots.many) tell(0x87bee0, &slots, slots.many > 0 ? slots.many * 2 : (int32_t)FIRST_ROOM);
    const uint32_t which = slots.free[slots.many - slots.used - 1];
    slots.all[which].is_used = 1;
    slots.used++;
    Drawn &its = slots.all[which];
    memcpy(its.place, place, sizeof(its.place));
    its.what = what;
    memcpy(its.colour, colour, sizeof(its.colour));
    its.light = light;
    its.unknown64 = 1;
    its.shaders = nullptr;
    its.unknown65 = 0;
    its.unknown68 = -1;
    its.more = more;
    its.unknown66 = 0;
    const auto shaders_for = [&its](int32_t many) { its.shaders = many > 0 ? tell<void **>(0x87bcb0, (void *)(uintptr_t)SHADER_LISTS, many) : nullptr; };
    const auto shader = [&its](const Mesh *mesh) { return mesh->look ? shader_of(mesh->shader ? mesh->shader : at<void *>(NO_LOOK), mesh->look, its.colour, its.light) : nullptr; };
    switch (what[0]) {
    case MODEL:
        if (const Model *const model = (const Model *)(uintptr_t)what[2]) {
            const int32_t many = model->many;
            shaders_for(many);
            for (int32_t i = 0; i < many; i++) {
                const Mesh *const mesh = model->meshes[i];
                void *const one = mesh->look && mesh->flags & NOT_DRAWN ? nullptr : shader(mesh);
                its.shaders[i] = one;
            }
        }
        break;
    case SKINNED:
        if (const Skinned *const model = (const Skinned *)(uintptr_t)what[5]) {
            const int32_t many = model->many, more_many = model->more_many;
            shaders_for(many + more_many);
            if (many + more_many <= 0) break;
            for (int32_t i = 0; i < many; i++) {
                void *const one = shader(model->meshes[i]);
                its.shaders[i] = one;
            }
            for (int32_t i = 0, first = many > 0 ? many : 0; i < more_many; i++) {
                void *const one = shader(model->more[i]);
                its.shaders[first + i] = one;
            }
        }
        break;
    case SOUND: its.sound = made_in(0x140, 0xcd8a60, 0u, at(SOUND_WITH), its.what[3], 1u); break;
    case FLAT: {
        its.shaders = tell<void **>(0x87bcb0, (void *)(uintptr_t)SHADER_LISTS, 1);
        void *one = nullptr;
        if (what[6]) {
            void *look;
            {
                const Text name(made_by(0xbcfb10, "BillboardStandard"));
                look = tell<void *>(0xbdf160, at<void *>(STREAM), &name);
            }
            one = shader_of((void *)(uintptr_t)what[6], look, colour, light);
        }
        its.shaders[0] = one;
    }
    }
    tell(0x87b910, self, which, its.place);
    return which;
}

// ---- 0xc92db0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Layer { void *shown; uint8_t states[8]; };   // what the card has been told of one
struct Layers {   // the textures of a pass
    uint8_t unknown0[0xc4], kinds[6];
    uint16_t many;
    uint8_t unknowncc[4];
    struct { uint8_t states[8]; uint8_t *picture, *cube; uint32_t unknown10; } its[1];
};
void __thiscall textures_shown(uint8_t *self, uint8_t is_all) {   // only what has changed is told; those no longer used are taken away
    g_repeats_zzzzx++;
    enum : uint32_t { DEVICE = 0x24c, PASS = 0x2144, LAYERS = 0x21ac, LAYERS_MANY = 0x226c, IS_OPEN = 0x4e8, SHADER = 0x2140, WITH = 0x4ec, FRAME = 0x1ccc, SHOWS = 0x41, SAMPLES = 0x45, TURNS = 0x43, LOADER = 0x470 };
    enum : uint32_t { SET_BY_SHADER = 1, FIRST_CUBE_STATE = 2, STATES_MANY = 7, IS_TURNED = 7, TURNS_STATE = 0x18, TURNED = 0x100, TURNS_MOST = 8 };
    static const uint8_t STATES[STATES_MANY] = {1, 2, 6, 5, 7, 9, 8};   // (the card's own numbers for them)
    static_assert(offsetof(Layers, many) == 0xca && offsetof(Layers, its) == 0xd0 && sizeof(((Layers *)nullptr)->its[0]) == 0x14);
    const auto device = [self](uint32_t which) { return in<void **>(in<void *>(self, DEVICE), 0)[which]; };
    const auto shown = [&](uint32_t i, void *picture) { ((uint32_t(__stdcall *)(void *, uint32_t, void *))device(SHOWS))(in<void *>(self, DEVICE), i, picture); };
    const auto sampled = [&](uint32_t i, uint32_t state, uint32_t value) { ((uint32_t(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))device(SAMPLES))(in<void *>(self, DEVICE), i, state, value); };
    const auto turned = [&](uint32_t i, bool is_turned) { ((uint32_t(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))device(TURNS))(in<void *>(self, DEVICE), i, TURNS_STATE, is_turned ? TURNED : 0); };
    Layer *const layers = &in<Layer>(self, LAYERS);
    uint32_t &many = in(self, LAYERS_MANY);
    const auto taken_away = [&](uint32_t i) {
        if (layers[i].shown) {
            shown(i, nullptr);
            layers[i].shown = nullptr;
        }
        if (layers[i].states[IS_TURNED] && i < TURNS_MOST) {
            turned(i, false);
            layers[i].states[IS_TURNED] = 0;
        }
    };
    const auto pass = [self] { return in<Layers *>(self, PASS); };
    if (!pass()) {
        if (!self[IS_OPEN] && !is_all) return;
        const uint32_t used = tell(0xbdcbd0, in<void *>(in<void *>(self, SHADER), 0x2c), self, in(self, WITH), in(self, FRAME) + 0x24);
        for (uint32_t i = used; i < many; i++) taken_away(i);
        many = used;
        return;
    }
    if (!self[IS_OPEN]) return;
    const auto picture_of = [](uint8_t *kept, uint32_t its_at, uint32_t loader_at, uint32_t name_at, uint32_t is_late_at, uint32_t loads) -> void * {   // read when it is first shown
        void *&its = in<void *>(kept, its_at);
        if (!its) {
            its = tell<void *>(loads, in<void *>(in<void *>(kept, loader_at), LOADER), kept + name_at);
            if (!its) return nullptr;
        }
        kept[is_late_at] = 0;
        return in<void *>(its, its_at);
    };
    uint32_t i = 0;
    for (; i < pass()->many; i++) {
        Layers *const now = pass();
        const auto &its = now->its[i];
        Layer &layer = layers[i];
        const uint8_t kind = now->kinds[i];
        if (kind && !its.picture && !its.cube) taken_away(i);
        else if (kind) {
            void *const picture = its.picture ? picture_of(its.picture, 0x28, 0x30, 8, 0x34, 0xc5c7f0) : picture_of(its.cube, 0x24, 0x28, 0x14, 0x2c, 0xc5c990);
            if (layer.shown != picture) {
                shown(i, picture);
                layer.shown = picture;
            }
            if (picture && kind & SET_BY_SHADER) {
                for (uint32_t k = its.picture ? 0 : FIRST_CUBE_STATE; k < STATES_MANY; k++) {
                    const uint8_t state = its.states[k];
                    if (layer.states[k] == state) continue;
                    sampled(i, STATES[k], state);
                    layer.states[k] = state;
                }
                const uint8_t is_turned = its.states[IS_TURNED];
                if (layer.states[IS_TURNED] != is_turned && i < TURNS_MOST) {
                    turned(i, is_turned);
                    layer.states[IS_TURNED] = is_turned;
                }
            }
        }
        pass()->kinds[i] = 0;
    }
    for (; i < many; i++) taken_away(i);
    many = pass()->many;
}

// ---- 0x5a2880 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall queue_let_on(uint8_t *self, uint8_t *queue, uint8_t is_anyone) {   // those who may ride, and with them all of their group who wait here
    g_repeats_zzzzx++;
    enum : uint32_t { SEATS = 0x3d4, NUMBER = 0xbc, PLACE = 0xf0, LEAVES = 0xe0, GUEST = 0x130654c, GROUP_MANY = 0x48, DOES = 0x190, WAITS = 8, WALKS = 7, RIDE_REF = 0x1bc, FROM = 0x2b4 };
    if (!of<uint8_t>(0x559bf0, tell<void *>(0x532e30, self, of(0x564550, queue)))) return;
    const int32_t many = in<int32_t>(self, SEATS);
    uint8_t *const is_seen = (uint8_t *)room_for_many(many), *const may_ride = (uint8_t *)room_for_many(many);
    for (int32_t i = 0; i < many; i++) may_ride[i] = is_seen[i] = 0;
    const auto waiting = [queue](int32_t i) -> uint8_t * {   // (none when nobody is there or they are leaving)
        uint8_t *const place = tell<uint8_t *>(0x56a0c0, queue, i);
        return place;
    };
    const auto in_queue = [queue] { return of<int32_t>(0x5636a0, queue); };
    if (!is_anyone)
        for (int32_t i = 0; i < in_queue(); i++) {
            uint8_t *const place = waiting(i);
            uint8_t *const who = place ? of<uint8_t *>(0x4d1840, place) : nullptr;
            if (!who || ask(place + LEAVES, 0x10)) continue;
            in(place, PLACE) = in(queue, NUMBER);
            if (is_seen[in(place, NUMBER)]) continue;
            const uint32_t how = ask(self, 0x38);
            const uint8_t may = tell<uint8_t>(0x7ded70, who, of(0x564550, queue), how);
            const auto seen = [&](uint8_t *its) {
                is_seen[in(its, NUMBER)] = 1;
                may_ride[in(its, NUMBER)] = may;
            };
            uint8_t *const guest = part_in(who, GUEST);
            void *const group = guest ? of<void *>(0x758b10, guest) : nullptr;
            if (!group) {
                seen(place);
                continue;
            }
            for (int32_t k = 0; k < in<int32_t>(group, GROUP_MANY); k++) {
                uint8_t *const one = tell<uint8_t *>(0x773710, group, k);
                if (in(one, DOES) == WAITS)
                    if (uint8_t *const its = of<uint8_t *>(0x7cae40, one))
                        if (of<uint8_t *>(0x4d18c0, its) == self) seen(its);
                if (may && (in(one, DOES) == WAITS || in(one, DOES) == WALKS) && object_at(one, RIDE_REF) == self) in(one, FROM) = of(0x564550, queue);
            }
        }
    for (int32_t i = 0; i < in_queue(); i++) {
        uint8_t *const place = waiting(i);
        if (!place || !of(0x4d1840, place) || ask(place + LEAVES, 0x10)) continue;
        in(place, PLACE) = of(0x5644e0, queue);
        if (is_anyone || may_ride[in(place, NUMBER)]) ask(place, 0x44);
    }
    if (may_ride) freed(may_ride);
    if (is_seen) freed(is_seen);
}

// ---- 0xa3fc20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct TrackRead {   // a piece of track, from the two bytes that it is kept as
    uint8_t is_there, unknown1[3];
    uint32_t flags;
    const uint8_t *from;
    uint32_t curve, slope, turned, kinds[2], banks[2], how;
    uint32_t colours[3];
    int32_t speed, station;
    float brake;
    int32_t speeds_many;
    uint32_t schemes[4][3];
};
uint32_t mirrored(uint32_t bank) {
    static const uint8_t MIRRORED[] = {4, 5, 6, 7, 0, 1, 2, 3};
    return MIRRORED[bank];
}
void __fastcall track_piece_read(TrackRead *self) {
    g_repeats_zzzzx++;
    enum : uint32_t { WAYS = 0xf8b738, TELLS = 0x13428d4, NO_MORE = 0xff, STEEP = 0x28, STEEP_BUT = 0x26, SPEED_STEP = 45, IS_LEFT = 0x400000, IS_RIGHT = 0x800000 };
    enum Flags : uint32_t { MIRRORED = 1, IS_COVERED = 4, IS_OPEN = 8, IS_LOW = 0x10 };
    enum How : uint32_t { LIFTS = 2, ENCLOSED = 8, STATION = 0x40, IS_BACKWARDS = 0x20000000, STOPS = 0x40000000, TURNS_BACK = 0x80000000 };
    enum Slope : uint32_t { BRAKES = 1, BRAKES_TOO = 2, STATION_PIECE = 3 };
    struct Way { uint32_t curve, slope, kinds[2], banks[2], how; uint8_t turns_back, is_there, unknown1e[2]; };
    static_assert(sizeof(Way) == 0x20 && offsetof(TrackRead, colours) == 0x2c && offsetof(TrackRead, speeds_many) == 0x44);
    static_assert(offsetof(TrackRead, schemes) == 0x48);
    const uint32_t which = self->from[0];
    if (which == NO_MORE) {
        self->is_there = 0;
        return;
    }
    const uint8_t more = self->from[1];
    const auto tells = [] { return at<void *>(TELLS); };
    char said[0x400];
    self->from += 2;
    const Way &way = at<const Way[1]>(WAYS)[which];
    self->is_there = way.is_there;
    if (way.is_there) {
        self->speed = 0;
        self->brake = 0;
        self->station = -1;
        self->curve = ((uint32_t(__stdcall *)(uint32_t, uint32_t))0xa3fab0)(way.curve, (self->flags >> 1) & 0xffffff01);
        self->slope = way.slope;
        self->kinds[0] = way.kinds[0], self->kinds[1] = way.kinds[1];
        self->banks[0] = way.banks[0], self->banks[1] = way.banks[1];
        self->how = way.how;
        self->turned = way.how & IS_RIGHT ? 1 : way.how & IS_LEFT ? 2 : 0;
        if (way.turns_back) self->how |= TURNS_BACK;
        if (self->flags & MIRRORED) self->how |= IS_BACKWARDS;
        if (self->flags & IS_OPEN) self->how &= ~(uint32_t)ENCLOSED;
        if (self->flags & IS_LOW && self->slope == STEEP) self->slope = STEEP_BUT;
    } else if (tells()) {
        print(said, "No match for track piece %d", which);
        tell(0xa3e960, tells(), said);
    }
    if (self->is_there) {
        if (self->slope == STATION_PIECE || self->how & STATION) {
            self->station = more & 3;
            if (more & 8) self->how |= STOPS;
        } else if (self->slope == BRAKES || self->slope == BRAKES_TOO) self->brake = (float)(more & 0xf);
        else if (self->speeds_many) self->speed = ((more & 0xf) - 4) * (int32_t)SPEED_STEP / self->speeds_many * self->speeds_many;
    }
    if (self->is_there) {
        memcpy(self->colours, self->schemes[more >> 4 & 3], sizeof(self->colours));
        if (more & 0x40) self->how ^= IS_BACKWARDS;
        if (more & 0x80) self->how |= LIFTS;
        if (self->how & IS_BACKWARDS)
            for (uint32_t &bank : self->banks) bank = mirrored(bank);
        if (self->how & TURNS_BACK) {   // (what it began with it ends with)
            const uint32_t kinds[2] = {self->kinds[0], self->kinds[1]}, banks[2] = {self->banks[0], self->banks[1]};
            self->curve = of(0xbc41b0, (void *)(uintptr_t)self->curve);
            for (uint32_t i = 0; i < 2; i++) self->kinds[i] = of(0xbc4b50, (void *)(uintptr_t)kinds[!i]), self->banks[i] = of(0xbc4c00, (void *)(uintptr_t)banks[!i]);
            const bool is_over = (!self->banks[0] && self->banks[1] == 4) || (self->banks[0] == 4 && !self->banks[1]);
            if (self->slope && self->turned && !is_over) {
                if (self->turned == 1) self->turned = 2;
                else if (self->turned == 2) self->turned = 1;
            }
        }
    }
    const auto may_lift = [](uint32_t kind) { return kind <= 5 && kind != 2 && kind != 4; };
    if (self->flags & IS_COVERED && may_lift(self->kinds[0]) && may_lift(self->kinds[1]) && (self->kinds[0] || self->kinds[1])) self->how |= LIFTS;
    if (!self->is_there || !tells()) return;
    static const char *const TURNED[] = {"", "L", "R"};
    const auto name = [](uint32_t of_what, uint32_t its) { return of<const char *>(of_what, (const void *)(uintptr_t)its); };
    enum : uint32_t { CURVE_NAME = 0xbc4150, SLOPE_NAME = 0xbc4240, BANK_NAME = 0xbc4ba0, KIND_NAME = 0xbc4af0 };
    print(said, "Adding track piece %d ( %s / %s )->( %s / %s ) Curve: %s( %s%s ) Flags:%s%s%s", which, name(KIND_NAME, self->kinds[0]), name(BANK_NAME, self->banks[0]), name(KIND_NAME, self->kinds[1]), name(BANK_NAME, self->banks[1]),
          name(CURVE_NAME, self->curve), name(SLOPE_NAME, self->slope), TURNED[self->turned], self->how & STATION ? " Station" : "", self->how & ENCLOSED ? " Enclosed" : "", self->how & LIFTS ? " LiftChain" : "");
    tell(0xa3e860, tells(), said);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4a5dc0[] = {0x6a, 0xff, 0x68, 0x46, 0x0c, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::FileKindKept", 0x4a5dc0, first_0x4a5dc0, (&file_kind_kept), &g_repeats_zzzzx);
static const uint8_t first_0x4d5d40[] = {0x6a, 0xff, 0x68, 0x7d, 0x45, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::WordsAbout", 0x4d5d40, first_0x4d5d40, (&words_about), &g_repeats_zzzzx);
static const uint8_t first_0x594f70[] = {0x6a, 0xff, 0x68, 0xc5, 0x19, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::TrackRideEnded", 0x594f70, first_0x594f70, (&track_ride_ended), &g_repeats_zzzzx);
static const uint8_t first_0x437de0[] = {0x6a, 0xff, 0x68, 0x9b, 0x83, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::NextFilmBegun", 0x437de0, first_0x437de0, (&next_film_begun), &g_repeats_zzzzx);
static const uint8_t first_0xc18a70[] = {0x6a, 0xff, 0x68, 0xde, 0xfa, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::BitsMade", 0xc18a70, first_0xc18a70, (&bits_made), &g_repeats_zzzzx);
static const uint8_t first_0x69cac0[] = {0x81, 0xec, 0xb0, 0x01, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x53, 0x55, 0x56};
REWRITE("RepeatsZZZZX::TypingBegun", 0x69cac0, first_0x69cac0, (&typing_begun), &g_repeats_zzzzx);
static const uint8_t first_0xbad9e0[] = {0x83, 0xec, 0x28, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xd8, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZX::GateBegun", 0xbad9e0, first_0xbad9e0, (&gate_begun), &g_repeats_zzzzx);
static const uint8_t first_0x71b500[] = {0x51, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x14, 0x8b, 0x46, 0x78, 0x57, 0x8b, 0x78};
REWRITE("RepeatsZZZZX::PathLook", 0x71b500, first_0x71b500, (&path_look), &g_repeats_zzzzx);
static const uint8_t first_0xbded20[] = {0x81, 0xec, 0x28, 0x02, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x55, 0x56, 0x8b};
REWRITE("RepeatsZZZZX::StepsFollowed", 0xbded20, first_0xbded20, (&steps_followed), &g_repeats_zzzzx);
static const uint8_t first_0xc4e200[] = {0x6a, 0xff, 0x68, 0xdb, 0x1c, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::ShadersReadBack", 0xc4e200, first_0xc4e200, (&shaders_read_back), &g_repeats_zzzzx);
static const uint8_t first_0xa495e0[] = {0x6a, 0xff, 0x68, 0xb1, 0xf8, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::SandboxWindowEnded", 0xa495e0, first_0xa495e0, (&sandbox_window_ended), &g_repeats_zzzzx);
static const uint8_t first_0x4c23e0[] = {0x6a, 0xff, 0x68, 0x39, 0x30, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::AttractionEnded", 0x4c23e0, first_0x4c23e0, (&attraction_ended), &g_repeats_zzzzx);
static const uint8_t first_0xbce410[] = {0x81, 0xec, 0xb0, 0x02, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x56, 0x57, 0x89};
REWRITE("RepeatsZZZZX::FormFilled", 0xbce410, first_0xbce410, (&form_filled), &g_repeats_zzzzx);
static const uint8_t first_0x75b690[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZZZZX::GuestRides", 0x75b690, first_0x75b690, (&guest_rides), &g_repeats_zzzzx);
static const uint8_t first_0xca6cc0[] = {0x83, 0xec, 0x10, 0x8b, 0x44, 0x24, 0x14, 0x83, 0xc0, 0x03, 0x83, 0xe0, 0xfc, 0x56};
REWRITE("RepeatsZZZZX::ShelfGiven", 0xca6cc0, first_0xca6cc0, (&shelf_given), &g_repeats_zzzzx);
static const uint8_t first_0x421160[] = {0x6a, 0xff, 0x68, 0x07, 0x6e, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::SceneryWindowEnded", 0x421160, first_0x421160, (&scenery_window_ended), &g_repeats_zzzzx);
static const uint8_t first_0xa7a3a0[] = {0x6a, 0xff, 0x68, 0xbe, 0x38, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::SongsEnded", 0xa7a3a0, first_0xa7a3a0, (&songs_ended), &g_repeats_zzzzx);
static const uint8_t first_0xb56ec0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x8b, 0x45, 0x08, 0x53, 0x56};
REWRITE("RepeatsZZZZX::ShoreLookedAt", 0xb56ec0, first_0xb56ec0, (&shore_looked_at), &g_repeats_zzzzx);
static const uint8_t first_0xc1bbb0[] = {0x81, 0xec, 0x10, 0x0c, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x53, 0x55, 0x8b};
REWRITE("RepeatsZZZZX::LineSplit", 0xc1bbb0, first_0xc1bbb0, (&line_split), &g_repeats_zzzzx);
static const uint8_t first_0x59a7d0[] = {0x6a, 0xff, 0x68, 0x3d, 0x22, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::CoasterGroupEnded", 0x59a7d0, first_0x59a7d0, (&coaster_group_ended), &g_repeats_zzzzx);
static const uint8_t first_0x9911e0[] = {0x6a, 0xff, 0x68, 0x4b, 0xe5, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::RowAdded", 0x9911e0, first_0x9911e0, (&row_added), &g_repeats_zzzzx);
static const uint8_t first_0x5fcce0[] = {0x6a, 0xff, 0x68, 0x1f, 0x7f, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::KeysNamed", 0x5fcce0, first_0x5fcce0, (&keys_named), &g_repeats_zzzzx);
static const uint8_t first_0x87ca90[] = {0x6a, 0xff, 0x68, 0x2a, 0x38, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::DrawnAdded", 0x87ca90, first_0x87ca90, (&drawn_added), &g_repeats_zzzzx);
static const uint8_t first_0xc92db0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x44, 0x21, 0x00};
REWRITE("RepeatsZZZZX::TexturesShown", 0xc92db0, first_0xc92db0, (&textures_shown), &g_repeats_zzzzx);
static const uint8_t first_0x5a2880[] = {0x6a, 0xff, 0x68, 0x10, 0x28, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZX::QueueLetOn", 0x5a2880, first_0x5a2880, (&queue_let_on), &g_repeats_zzzzx);
static const uint8_t first_0xa3fc20[] = {0x81, 0xec, 0x18, 0x04, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x56, 0x8b, 0xf1};
REWRITE("RepeatsZZZZX::TrackPieceRead", 0xa3fc20, first_0xa3fc20, (&track_piece_read), &g_repeats_zzzzx);
