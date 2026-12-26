// More of the same kind: a pool's edges, a message kept with who it is about, a guest's next place, sources of names, a seat's square, a window ended, what waits
// to be drawn, a square freed, things copied and made, the ground's shadow, places left, a name's last letter, names registered.
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzk;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
Block wide_letters(const char *from) { return from ? wide_text(from) : no_wide_text(); }
Block byte_letters(const char *from) { return from ? made_by(0xbcfb10, from) : ((Block(__fastcall *)(uint32_t))0xbd0520)(1); }
struct Kind { uint32_t kind_of, part_at; };
template <uint32_t MANY> void all_known(uint8_t *maker, uint32_t default_maker, const Kind (&kinds)[MANY]) {   // a class is told once what it can be asked for as
    const bool is_own = !maker;
    if (is_own) maker = at<uint8_t *>(default_maker);
    if (!maker[4])
        for (const Kind &its : kinds) {
            uint32_t kind[5];
            tell(0xbecc10, maker, tell(0xbeca40, kind, its.kind_of, its.part_at));
            of(0xbec5e0, kind);
        }
    if (is_own) at<uint8_t *>(default_maker)[4] = 1;
}
struct Listed { Listed *next, *prev; uint8_t *thing; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)

// ---- 0xabbab0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_tool_used(uint8_t *self, int32_t kind, uint32_t how) {   // on a square: the edges about it made again
    g_repeats_zzzzzk++;
    enum : uint32_t { KIND = 0x120, HOW = 0x130, IS_USED = 0x20c, SHOWN = 0x284, X = 0x128, Z = 0x12c, LEVEL = 0x134, WHICH = 0x13c, PATHS = 0x160, PATHS_OF = 0x13ce3d8, LEVELS = 0x13cdfe4 };
    in(self, KIND) = kind;
    in(self, HOW) = how;
    self[IS_USED] = 1;
    deleted(in<void *>(self, SHOWN));
    in(self, SHOWN) = 0;
    if (kind == 6 || kind == 8 || kind == 9) {
        const auto about = [](void *its, int32_t x, int32_t z) { tell(0xabf250, its, x - 1, z - 1, x + 1, z + 1); };
        const int32_t x = in<int32_t>(self, X), z = in<int32_t>(self, Z);
        about(other<PATHS_OF>(self, PATHS), x, z);
        if (void *const above = tell<void *>(0xa9f090, at<void *>(LEVELS), in(self, LEVEL) + 1)) about(above, in<int32_t>(self, X), in<int32_t>(self, Z));
    } else {
        of(0xaaf4e0, self);
        of(0xaaf680, self);
        tell(0xaaf900, self, in(self, X), in(self, Z));
        tell(0xabb3c0, self, 0u, 0u);
    }
    of(0xabaef0, self);
    tell(0xa9ef10, at<void *>(LEVELS), in(self, WHICH));
}

// A call whose first argument is known only when the one in place is made: they wait here until then.
struct Late { uint32_t first, second, function; void *who; Block *message; };
__attribute__((naked)) void late() { __asm__("movl 4(%ecx), %edx\n movl 8(%ecx), %eax\n movl (%ecx), %ecx\n jmp *%eax"); }

// ---- 0xba9700 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_told(uint8_t *self, Block message) {   // of the one that is looked at; kept as nobody's if there is none
    g_repeats_zzzzzk++;
    enum : uint32_t { LOOKS_AT = 0x98, KIND = 8, ABOUT = 0x8c };
    void *const animal = of<void *>(0xbaf4d0, in<void *>(self, LOOKS_AT));
    Late its = {0, KIND, 0x620470, animal, &message};
    void *const kept = (void *)(uintptr_t)call_in_place((uintptr_t)&late, &its, 0x14, [](uint8_t *area, void *context) {
        Late &call = *(Late *)context;
        in_place::reference_to((uint32_t *)area, call.who);
        call.first = (uint32_t)(uintptr_t)letters_of(*call.message);
    }, &its);
    if (!animal) in(kept, ABOUT) = 0;
    let_go(message);
}

// ---- 0x7df090 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall goes_to_last(uint8_t *self) {   // of the places it has in mind, if that is there still; otherwise it is out of mind
    g_repeats_zzzzzk++;
    enum : uint32_t { PLACES = 0x270, PATH_OF = 0x12f51b4, POINTS = 0x138, GOES_TO = 0x1bc, POINT = 0x2b8, WALKS = 0xb };
    struct Place { uint32_t path[5]; int32_t from, to; };
    struct Places { Place *all; int32_t many; } &places = in<Places>(self, PLACES);
    const int32_t last = places.many - 1;
    if (last < 0) return false;
    void *const object = in<void *>((void *)(uintptr_t)places.all[last].path[1], 0xc);
    uint8_t *const path = object ? part_in(object, PATH_OF) : nullptr;
    if (path) {
        const int32_t many = ask<int32_t>(path, POINTS);
        const Place &its = places.all[last];
        if (its.from >= 0 && its.from < many && its.to >= 0 && its.to < many) {
            forget(self + GOES_TO);
            refer(self + GOES_TO, of<uint8_t *>(0x805700, path));
            in<int32_t>(self, POINT) = places.all[last].from;
            tell(0x7cd220, self, (uint32_t)WALKS, 0u);
            return true;
        }
    }
    tell(0x7dc790, &places, 0u);
    return false;
}

// ---- 0xbd9d20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall source_set(uint8_t *self, const uint8_t *from) {   // where symbols are looked for: that which had it is told, and that which has it; a ring of them is wrong
    g_repeats_zzzzzk++;
    enum : uint32_t { SOURCE = 0x24, USERS = 0x28, JOINED = 4, LEFT = 8, REACHES = 0x14, MESSAGE = 0xfa53a0 };
    const auto source = [self]() -> void *& { return in<void *>(self, SOURCE); };
    void *const its = in<void *>((void *)from, SOURCE);
    if (its == source()) return self;
    if (source()) ask(source(), LEFT, self + USERS);
    source() = in<void *>((void *)from, SOURCE);
    if (source()) {
        if (ask<uint8_t>(source(), REACHES, source())) {
            Block narrow;
            {
                Text name;
                tell(0xbd01c0, &narrow, ((Block * (__fastcall *)(Text *, void *))0xbd9c90)(&name, source()));
            }
            Text letters(narrow);
            if (letters.block->room <= letters.block->length || letters.block->bytes[letters.block->length]) {
                tell(0xbd02b0, &letters, letters.block->length);
                letters.block->bytes[letters.block->length] = 0;
            }
            ((void(__cdecl *)(const char *, const char *))0xc34850)((const char *)MESSAGE, letters.block->bytes);
        }
        ask(source(), JOINED, self + USERS);
    }
    of(0xc20f60, self);
    return self;
}

// ---- 0x5362b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall seat_square(uint8_t *self, int32_t which, uint8_t *x, uint8_t *z, uint8_t *way, uint32_t *level) {   // the one before the attraction that who sits there is going to, and the way in
    g_repeats_zzzzzk++;
    enum : uint32_t { SEATS = 0x138, GOES_TO = 0x94, LAND_READY = 0x2c, LAND_SIZE = 0x54, NO_WAY = 0xff };
    static const struct { int8_t x, z; uint8_t way; } BEFORE[] = {{1, 0, 0}, {0, -1, 3}, {-1, 0, 1}, {0, 1, 2}};   // (by the way that it is turned)
    if (which >= ask<int32_t>(self, SEATS)) return false;
    void *const seat = tell<void *>(0x532dc0, self, which);
    if (!of(0x558f20, seat)) return false;
    uint8_t *const attraction = other<ATTRACTION>(of<void *>(0x558f20, seat), GOES_TO);
    if (!attraction) return false;
    *x = attraction[0xa0], *z = attraction[0xa4], *way = NO_WAY;
    const uint32_t turned = in(attraction, 0xac);
    if (turned < 4) *x += BEFORE[turned].x, *z += BEFORE[turned].z, *way = BEFORE[turned].way;
    uint8_t *const land = called<uint8_t *>(0x40a090);
    if (!(land[LAND_READY] & 1)) of(0x800860, land);
    const uint8_t *const size = in<const uint8_t *>(land, LAND_SIZE);
    if (*x >= size[4] || *z >= size[5] || *way >= 4) return false;
    *level = in(attraction, 0xa8);
    return true;
}

// ---- 0x68ec00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall text_box_ended(uint8_t *self) {   // with its pointer, its texts and its lines
    g_repeats_zzzzzk++;
    enum : uint32_t { POINTER = 0x10c, FLAGS = 0x94, IS_SHOWN = 4, TEXT = 0x114, TITLE = 0xf8, LINES = 0xe8, SIZE = 4, ENDS = 0x4012e0, BASE = 0xd8 };
    tables_set(self, {{0, 0xf52a00}, {4, 0xf529e8}, {0xd4, 0xf529e4}, {BASE, 0xf529dc}});
    void *const pointer = in<void *>(self, POINTER);
    if (pointer && in(pointer, FLAGS) & IS_SHOWN) of(0x6b08f0, pointer);
    deleted(in<void *>(self, POINTER));
    in(self, POINTER) = 0;
    let_go(in<Block>(self, TEXT));
    let_go(in<Block>(self, TITLE));
    if (uint32_t *const lines = in<uint32_t *>(self, LINES)) {   // (how many is kept before them)
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(lines, SIZE, lines[-1], ENDS);
        freed(lines - 1);
        in(self, LINES) = 0;
    }
    of(0xcd2b50, self + BASE);
    of(0x6b0ea0, self);
}

// ---- 0x97adf0 ------------------------------------------------------------------------------------------------------------------------------------------------------
class Timed {   // how long something takes, added to the clock of its kind while that is the one that runs
    uint8_t *const clock;
    enum : uint32_t { RUNS = 0x12f0058, TOTALS = 8, WHICH = 0x328, BEGAN = 0x330, BEFORE = 0x350, FLAGS = 0x354 };
public:
    explicit Timed(uint32_t of_kind) : clock((uint8_t *)(uintptr_t)of_kind) {
        if (!(clock[FLAGS] & 1)) of(0x46fc00, clock);
        at<void *>(RUNS) = clock;
        in<uint64_t>(clock, BEGAN) = called<uint64_t>(0x4363d0);
    }
    ~Timed() {
        uint64_t &total = in<uint64_t>(clock, TOTALS + in(clock, WHICH) * 8);
        total += called<uint64_t>(0x4363d0) - in<uint64_t>(clock, BEGAN);
        if (!(clock[FLAGS] & 1)) of(0x46f990, clock);
        at(RUNS) = in(clock, BEFORE);
    }
};
void __fastcall waiting_drawn(uint8_t *self) {   // batch by batch, each with its picture
    g_repeats_zzzzzk++;
    enum : uint32_t { MANY = 0x38, PARTS = 0x48, ALL = 0x4c, KINDS = 0x50, PICTURES = 0x78, PICTURES_CLOCK = 0x1340f18, DRAWS_CLOCK = 0x1340ba8 };
    struct Waiting { int32_t many; uint32_t unknown, picture, how; uint32_t *shapes, *firsts; int32_t *counts; uint32_t unknown_1c, *sides; int32_t waits; uint8_t unknown_28[0x30]; };
    static_assert(sizeof(Waiting) == 0x58 && offsetof(Waiting, waits) == 0x24);
    for (int32_t i = 0; i < in<int32_t>(self, KINDS); i++) {
        Waiting &its = in<Waiting *>(self, ALL)[i];
        if (its.many <= 0 || its.waits <= 0) continue;
        {
            const Timed time(PICTURES_CLOCK);
            void *const drawing = called<void *>(0x425920);
            tell(0x9f8b40, in<void *>(drawing, PICTURES), its.picture, its.how);
        }
        {
            const Timed time(DRAWS_CLOCK);
            for (int32_t part = 0; part < in<int32_t>(self, PARTS); part++) {
                if (its.counts[part] <= 0) continue;
                tell(0xce9200, called<void *>(0xce7cc0), its.shapes[part], its.firsts[part], its.counts[part], its.sides[part]);
                its.counts[part] = 0;
                its.sides[part] = 0;
            }
        }
        its.waits = 0;
    }
    in(self, MANY) = 0;
}

// ---- 0x4cde30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall plot_let_go(uint8_t *self, int32_t which) {   // its number may be used again; the squares about it are to be looked at
    g_repeats_zzzzzk++;
    enum : uint32_t { ALL = 0x94, FREE = 0x98, USED = 0x9c, MANY = 0xa0, IS_CHANGED = 0xa4, SIZE = 0x2c, WIDE = 0x5c, HIGH = 0x5d };
    struct Plot { uint8_t is_used; uint8_t unknown[7]; int32_t x, z; };
    Plot &its = *(Plot *)(in<uint8_t *>(self, ALL) + which * SIZE);
    const int32_t x = its.x, z = its.z;
    if (its.is_used) {
        its.is_used = false;
        in<int32_t *>(self, FREE)[in<int32_t>(self, MANY) - in<int32_t>(self, USED)] = which;
        in<int32_t>(self, USED)--;
        self[IS_CHANGED] = 1;
    }
    uint8_t *const land = called<uint8_t *>(0x40a010);
    const int32_t wide = land[WIDE], high = land[HIGH];
    const auto least = [](int32_t one, int32_t other) { return one < other ? one : other; };
    const auto not_under_none = [](int32_t one) { return one > 0 ? one : 0; };
    tell(0x724580, land, least(not_under_none(x - 1), wide), least(not_under_none(z - 1), high), not_under_none(least(x + 1, wide)), not_under_none(least(z + 1, high)));
    self[IS_CHANGED] = 1;
}

// ---- 0xc10b30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall sound_copied(uint8_t *self, uint8_t *from, uint32_t given) {   // with its own of the parts that the other has
    g_repeats_zzzzzk++;
    enum : uint32_t { ROOM = 0x13e3318, FIRST = 0xbc, SECOND = 0xc0, OWN = 0xb8 };
    const auto part = [from](uint32_t which, uint32_t size, uint32_t copier) -> void * {
        if (!in<void *>(from, which)) return nullptr;
        void *const room = tell<void *>(0xca1eb0, at<uint8_t *>(ROOM) + 4, 4u, size);
        return room ? tell<void *>(copier, room, in<void *>(from, which)) : nullptr;
    };
    tell(0xc0d530, self, in(from, 4));
    tell(0xc0a110, self + 0x18, from + 0x18);
    tell(0xc106b0, self + 0x94, from + 0x94);
    tables_set(self, {{0x94, 0xfafb1c}, {0, 0xfafb24}, {0x18, 0xfafb20}});
    in<void *>(self, OWN) = self;
    in<void *>(self, FIRST) = part(FIRST, 0x94, 0xc10730);
    in<void *>(self, SECOND) = part(SECOND, 0x44, 0xc109c0);
    tell(0xc0d640, self, from + 8, given);
    in(self, 0xb0) = in(self, 0xb4) = 0;
    return self;
}

// ---- 0x875ce0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall picker_made(uint8_t *self, uint8_t *maker) {   // of a square: none looked at yet, nothing near
    g_repeats_zzzzzk++;
    enum : uint32_t { FAR_AWAY = 9999999, WATCHES = 0x10, LEFT = 0x88, TIMER = 0x3c, TOLD = 0x874c20 };
    in(self, 0) = 0xf2694c;
    of(0x8fb150, self + 4);
    const uint32_t none[] = {~0u, ~0u}, start[] = {0, 0};
    tell(0x488290, self + WATCHES, 0x10u, self + LEFT, start, none);
    tables_set(self, {{0, 0xf78ebc}, {4, 0xf78eb0}, {WATCHES, 0xf78ea8}, {0x38, 0xf78ea4}});
    tell(0xbe79b0, self + TIMER, (uint32_t)TOLD, 0u);
    memset(self + 0x48, 0, 0x2c);
    in(self, 0x54) = in(self, 0x58) = in(self, 0x64) = in(self, 0x68) = FAR_AWAY;
    memset(self + 0x7c, 0, 0xc);
    memset(self + 0xc8, 0, 0xc);
    all_known(maker, 0x1310f00, {{0x1339fc4, 4}});
    return self;
}

// ---- 0xafdfa0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shadow_drawn(uint8_t *self, int32_t which) {   // on one of three pictures
    g_repeats_zzzzzk++;
    enum : uint32_t { WAITS = 0x34, PLACE = 0x10f2fa0, DEVICE = 0x13d0db8, STATE = 0x13d0e34, PLACES = 0xb8, DRAWS_ON = 0xac, OWN = 0x131158c, OTHER = 0x13114ac, SECOND = 0x1311474, THIRD = 0x13115fc };
    if (self[WAITS]) of(0xafdec0, self);
    alignas(16) uint32_t place[16];
    memcpy(place, (const void *)PLACE, sizeof(place));
    ask(at<void *>(DEVICE), PLACES, 0u, place);
    const auto drawn_on = [](uint32_t picture) { ask(at<void *>(DEVICE), DRAWS_ON, at(picture), at(STATE)); };
    if (which == 0) {
        of(0x454cb0, called<void *>(0x438c10));
        drawn_on(called<uint8_t *>(0x40e980)[0x14] ? OTHER : OWN);
    } else if (which == 1) drawn_on(SECOND);
    else if (which == 2) drawn_on(THIRD);
    of(0xafa5b0, self);
    if (which == 0) of(0x454c00, called<void *>(0x438c10));
}

// ---- 0xa39c90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall particle_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {   // with no name and no picture yet
    g_repeats_zzzzzk++;
    enum : uint32_t { DEFAULT_MAKER = 0x13428bc, EDITED = 0x40, SHOWN = 0x44, NAME = 0xb4, PICTURE = 0xb8 };
    tell(0x800a80, self, maker ? maker : at<uint8_t *>(DEFAULT_MAKER), a, b);
    tell(0x981ee0, self + SHOWN, self);
    tables_set(self, {{0, 0xf89f10}, {4, 0xf89f0c}, {EDITED, 0xf89eec}, {SHOWN, 0xf89ed4}});
    tell(0xbd05b0, self + NAME, 0u);
    tell(0xbd05b0, self + PICTURE, 0u);
    all_known(maker, DEFAULT_MAKER, {{0x13428ac, 0}, {0x12f0014, EDITED}, {0x13412ac, SHOWN}});
    return self;
}

// ---- 0x769cb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall litter_near(uint8_t *self) {   // to be swept by one of the staff
    g_repeats_zzzzzk++;
    enum : uint32_t { PLACE = 0x80, ALL = 0x130625c, SIZE = 0xd0, IS_READY = 0x2c, SWEEPS = 0x4b8, TABLE = 0xf6c74c };
    const float place[] = {in<float>(self, PLACE), in<float>(self, PLACE + 4), in<float>(self, PLACE + 8)};
    if (!at<void *>(ALL)) {
        void *const room = memory(SIZE);
        uint8_t *const all = room ? tell<uint8_t *>(0x7232c0, room, 0u, 0u, 0u) : nullptr;
        at<void *>(ALL) = all;
        if (!(all[IS_READY] & 1)) of(0x800860, all);
    }
    void *const its = tell<void *>(0x71b370, at<void *>(ALL), place, 0u);
    if (its) tell(0x7c32f0, self, its);
    kept_anew(self + SWEEPS, TABLE, its, 0x75ae10);
}

// ---- 0x92c5c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall effect_let_go(uint8_t *self, void *wanted) {   // what is drawn of the two that are now, and that of all which is another's
    g_repeats_zzzzzk++;
    enum : uint32_t { ALL = 0x6c, PLACE = 0x58, EFFECT_OF = 0x133a158 };
    static const uint32_t NOW[] = {0x328, 0x32c};
    for (uint32_t i = 0; i < 2; i++) {
        if (void *const its = *in<void **>(self, NOW[i])) tell(0x90f880, its, self + PLACE);
        *in<void **>(self, NOW[i]) = nullptr;
    }
    for (Listed *one = or_none(in<Listed *>(self, ALL)); one; one = or_none(one->next)) {
        if (other<EFFECT_OF>(one->thing, 0) != wanted) continue;
        unlink((Node *)one);
        if (uint8_t *const thing = one->thing) {
            of(0x923e00, thing);
            destroyed(thing);
        }
        destroyed(one);
        return;
    }
}

// ---- 0x68e200 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall last_letter_again(uint8_t *self) {   // in Korean, where it may be made of more than one: the last is typed anew
    g_repeats_zzzzzk++;
    enum : uint32_t { LANGUAGE = 0x1305be4, NAME = 0x24, KOREAN = 0xf529d4, TYPED = 0xe0, TEXT = 0x124, LENGTH = 0x128 };
    uint8_t *language = at<uint8_t *>(LANGUAGE);
    if (language == (uint8_t *)~0u) language = nullptr;
    else if (!language) {
        called(0x436190);
        language = at<uint8_t *>(LANGUAGE);
    }
    if (!is_same(in<Text>(language, NAME), Text(wide_text((const char *)KOREAN)))) return;
    const auto length = [self] { return in<int32_t>(in<void *>(self, TYPED), LENGTH); };
    if (length() <= 0) return;
    Text letter;
    tell(0xbd05b0, &letter, (uint32_t)own_letter(*in<Block *>(in<void *>(self, TYPED), TEXT), length() - 1));
    const int32_t many = length();
    tell(0x68d7d0, self, &letter, many - 1, many);
}

// ---- 0xcbe870 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Symbols {   // found by a function that is given with them
    uint32_t unknown;
    uint8_t(__fastcall *find)(void *with, uint32_t which, Text *name);
    void *with;
    uint32_t unknown_c;
    Block file;
    uint8_t unknown_14[0x10];
    struct Known { Block file; uint32_t number, when; };
    struct { int32_t many; uint32_t unknown[2]; Known *all; } known;
};
static_assert(offsetof(Symbols, file) == 0x10 && offsetof(Symbols, known) == 0x24);
uint8_t __thiscall symbol_named(Symbols *self, uint32_t which) {   // its file is remembered with it
    g_repeats_zzzzzk++;
    enum : uint32_t { NUMBER = 0x10f45c8, WHEN = 0x13f7014 };
    Text name(byte_letters(nullptr));
    if (!self->find(self->with, which, &name)) return false;
    {
        const uint32_t number = at(NUMBER);
        const Text file(self->file);
        file.block->holders++;
        const uint32_t when = at(WHEN);
        tell(0xcbe170, &self->known, self->known.many + 1);
        Symbols::Known &its = self->known.all[self->known.many++];
        text_shared(its.file, file.block);
        its.when = when, its.number = number;
    }
    const uint32_t length = name.block->length;
    if (name.block->room <= length || name.block->bytes[length]) {
        tell(0xbd02b0, &name, length);
        name.block->bytes[name.block->length] = 0;
    }
    ((void(__fastcall *)(const char *, uint32_t))0xcbc870)(name.block->bytes, length);
    at(NUMBER) = 1;
    return true;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xabbab0[] = {0x8b, 0x44, 0x24, 0x08, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x84, 0x02, 0x00, 0x00, 0x85};
REWRITE("RepeatsZZZZZK::PoolToolUsed", 0xabbab0, first_0xabbab0, (&pool_tool_used), &g_repeats_zzzzzk);
static const uint8_t first_0xba9700[] = {0x6a, 0xff, 0x68, 0x40, 0xb9, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZK::AnimalTold", 0xba9700, first_0xba9700, (&animal_told), &g_repeats_zzzzzk);
static const uint8_t first_0x7df090[] = {0x51, 0x55, 0x8b, 0xa9, 0x74, 0x02, 0x00, 0x00, 0x4d, 0x89, 0x4c, 0x24, 0x04, 0x79};
REWRITE("RepeatsZZZZZK::GoesToLast", 0x7df090, first_0x7df090, (&goes_to_last), &g_repeats_zzzzzk);
static const uint8_t first_0xbd9d20[] = {0x6a, 0xff, 0x68, 0x60, 0xdb, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZK::SourceSet", 0xbd9d20, first_0xbd9d20, (&source_set), &g_repeats_zzzzzk);
static const uint8_t first_0x5362b0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x06, 0xff, 0x90, 0x38, 0x01, 0x00, 0x00, 0x8b, 0x4c, 0x24};
REWRITE("RepeatsZZZZZK::SeatSquare", 0x5362b0, first_0x5362b0, (&seat_square), &g_repeats_zzzzzk);
static const uint8_t first_0x68ec00[] = {0x6a, 0xff, 0x68, 0x0b, 0xb7, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZK::TextBoxEnded", 0x68ec00, first_0x68ec00, (&text_box_ended), &g_repeats_zzzzzk);
static const uint8_t first_0x97adf0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x50, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("RepeatsZZZZZK::WaitingDrawn", 0x97adf0, first_0x97adf0, (&waiting_drawn), &g_repeats_zzzzzk);
static const uint8_t first_0x4cde30[] = {0x8b, 0x54, 0x24, 0x04, 0x8b, 0xc2, 0x6b, 0xc0, 0x2c, 0x83, 0xec, 0x14, 0x55, 0x56};
REWRITE("RepeatsZZZZZK::PlotLetGo", 0x4cde30, first_0x4cde30, (&plot_let_go), &g_repeats_zzzzzk);
static const uint8_t first_0xc10b30[] = {0x6a, 0xff, 0x68, 0x51, 0xf6, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZK::SoundCopied", 0xc10b30, first_0xc10b30, (&sound_copied), &g_repeats_zzzzzk);
static const uint8_t first_0x875ce0[] = {0x6a, 0xff, 0x68, 0x91, 0x33, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZK::PickerMade", 0x875ce0, first_0x875ce0, (&picker_made), &g_repeats_zzzzzk);
static const uint8_t first_0xafdfa0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZK::ShadowDrawn", 0xafdfa0, first_0xafdfa0, (&shadow_drawn), &g_repeats_zzzzzk);
static const uint8_t first_0xa39c90[] = {0x6a, 0xff, 0x68, 0xa7, 0xdf, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZK::ParticleMade", 0xa39c90, first_0xa39c90, (&particle_made), &g_repeats_zzzzzk);
static const uint8_t first_0x769cb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x83, 0x0c, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZK::LitterNear", 0x769cb0, first_0x769cb0, (&litter_near), &g_repeats_zzzzzk);
static const uint8_t first_0x92c5c0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x28, 0x03, 0x00, 0x00, 0x8b, 0x08, 0x85, 0xc9, 0x74};
REWRITE("RepeatsZZZZZK::EffectLetGo", 0x92c5c0, first_0x92c5c0, (&effect_let_go), &g_repeats_zzzzzk);
static const uint8_t first_0x68e200[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb6, 0xb5, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZZK::LastLetterAgain", 0x68e200, first_0x68e200, (&last_letter_again), &g_repeats_zzzzzk);
static const uint8_t first_0xcbe870[] = {0x6a, 0xff, 0x68, 0x80, 0x65, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZK::SymbolNamed", 0xcbe870, first_0xcbe870, (&symbol_named), &g_repeats_zzzzzk);
