// Pairs of functions that do the same for two kinds of things, the fourth lot found by likeness (tested by tools/equiv/tests/repeats_zzzzzzzzzj.inc).
#include "libraries.h"
#include "ray_meets.h"
#include "made_and_ended.h"

namespace {

volatile long g_repeats_zzzzzzzzzj;

// ---- 0xc256f0 ----
// Things by number, each made when it is first asked for.
struct ByNumber { uint32_t room; uint32_t *all; };
void room_to(ByNumber &self, uint32_t which) {
    if (which < self.room) return;
    uint32_t *const all = (uint32_t *)room_for_many(which * sizeof(uint32_t) + sizeof(uint32_t));
    for (uint32_t i = 0; i < self.room; i++) all[i] = self.all[i];
    for (uint32_t i = self.room; i <= which; i++) all[i] = 0;
    if (self.all) freed(self.all);
    self.all = all;
    self.room = which + 1;
}
void __fastcall curve_there(ByNumber *self, uint32_t, uint32_t which) {
    g_repeats_zzzzzzzzzj++;
    room_to(*self, which);
    if (self->all[which]) return;
    void *const made = memory(0x180);
    const uint32_t its = made ? of(0xc21d60, made) : 0;
    self->all[which] = its;
}
void __fastcall named_there(ByNumber *self, uint32_t, uint32_t which) {
    g_repeats_zzzzzzzzzj++;
    room_to(*self, which);
    if (self->all[which]) return;
    uint8_t *const made = (uint8_t *)memory(0x40);
    if (made) {
        in(made, 8) = 0;
        of(0xbd9ad0, made + 0xc);
    }
    self->all[which] = (uint32_t)(uintptr_t)made;
}

// ---- 0x7372c0 ----
// Parts made by a class: the one given, or the class's own, which is told once what it makes.
void class_known(uint8_t *maker, uint32_t own, uint32_t kind, bool is_begun) {
    uint8_t *const its = maker ? maker : at<uint8_t *>(own);
    if (!its[4]) {
        uint32_t room[5];
        tell(0xbecc10, its, tell(0xbeca40, room, kind, 0u));
        of(0xbec5e0, room);
        if (is_begun) ask(its, 4);
    }
    if (!maker) at<uint8_t *>(own)[4] = 1;
}
template <uint32_t CLASS, uint32_t KIND, bool IS_BEGUN, class F> void *part_made(uint8_t *self, uint8_t *maker, F made) {
    g_repeats_zzzzzzzzzj++;
    made(maker ? maker : at<uint8_t *>(CLASS));
    class_known(maker, CLASS, KIND, IS_BEGUN);
    return self;
}
void *__fastcall first_part(uint8_t *self, uint32_t, uint8_t *maker, uint32_t a, uint32_t b) {
    return part_made<0x1306448, 0x1306428, true>(self, maker, [=](void *its) { tell(0x7362f0, self, its, a, b, 0u), in(self, 0) = 0xf6aa5c, in(self, 4) = 0xf6aa58; });
}
void *__fastcall second_part(uint8_t *self, uint32_t, uint8_t *maker, uint32_t a, uint32_t b) {
    return part_made<0x1306998, 0x1306954, true>(self, maker, [=](void *its) { tell(0x833a40, self, its, a, b), in(self, 0) = 0xf6d9b8, in(self, 4) = 0xf6d9b4, in<int32_t>(self, 0x58) = -1; });
}
void *__fastcall third_part(uint8_t *self, uint32_t, uint8_t *maker) {
    return part_made<0x12f538c, 0x12f5390, false>(self, maker, [=](void *its) { tell(0x56bf80, self, its, 0u, 0u), in(self, 0) = 0xf3b810, in(self, 4) = 0xf3b808, in(self, 0x40) = 0xf3b804; });
}
void *__fastcall fourth_part(uint8_t *self, uint32_t, uint8_t *maker) {
    return part_made<0x12f7ef0, 0x12f7ee0, false>(self, maker, [=](void *its) { tell(0x8e5df0, self, its, 0u, 3u, 4u, 1u), in(self, 0) = 0xf49990, in(self, 4) = 0xf49978, in(self, 0x11c) = 0xf49964; });
}
void *__fastcall fifth_part(uint8_t *self, uint32_t, uint8_t *maker, uint32_t by) {
    return part_made<0x13e6fa0, 0x13e6fd0, false>(self, maker, [=](void *its) { tell(0xbf5160, self, its, by), in(self, 0) = 0xfc0d18; });
}
void *__fastcall sixth_part(uint8_t *self, uint32_t, uint8_t *maker, uint32_t by) {
    return part_made<0x13e6f9c, 0x13e6f74, false>(self, maker, [=](void *its) { tell(0xbf5160, self, its, by), in(self, 0) = 0xfc0db4, in(self, 0x14) = 0; });
}

// ---- 0xa54ba0 ----
template <uint32_t LISTENS> void *__fastcall named_listener(uint8_t *self, uint32_t, uint8_t *maker, void *to, Block name) {   // (the name let go here)
    g_repeats_zzzzzzzzzj++;
    enum : uint32_t { HELD = 4, EAR = 0x14, NAME = 0x2c, CLASS = 0x1342938, LAST_TOLD = 0x7c };
    const Text given(name);
    in(self, 0) = 0xf2694c;
    of(0x441030, self + HELD);
    tell(LISTENS, self + EAR, to);
    in(self, HELD) = 0xf8eae0, in(self, 0) = 0xf8ead8, in(self, EAR) = 0xf8ead4;
    in<Block>(self, NAME) = given.shared();
    if (!maker) at<uint8_t *>(CLASS)[4] = 1;
    in(called<void *>(0x440fd0), LAST_TOLD) = 0;
    return self;
}

// ---- 0x44c7e0 ----
bool turned_about(Turn &self, const Place &by) {   // (about the way it points to, as far as it is long)
    enum : uint32_t { ROW_TURNED = 0xbfb1c0 };
    const Exact length = root(((Exact)by.x * by.x + (Exact)by.y * by.y) + (Exact)by.z * by.z);
    if (!(length > 1e-20f)) return false;
    const Exact each = 1.0f / length;
    const Place about = {kept(each * by.x), kept(each * by.y), kept(each * by.z)};
    const float across = kept(sine(length)), along = kept(cosine(length));
    for (auto &row : self.rows) tell(ROW_TURNED, row, &about, across, along);
    return true;
}
Turn *__fastcall rows_turned(Turn *self, uint32_t, const Place *by) {
    g_repeats_zzzzzzzzzj++;
    turned_about(*self, *by);
    return self;
}
Turn *__fastcall turn_turned(Turn *self, uint32_t, const Place *by) {
    g_repeats_zzzzzzzzzj++;
    turned_about(*self, *by);
    self->counted();
    return self;
}

// ---- 0x4dea30 ----
// One in a queue before another: what it does when the other comes, and how it goes on.
enum QueueSlots : uint32_t { NOW_BEFORE = 0x54, IS_TOLD = 0x3c, GOES_ON = 0x40, TELLS = 0x78, COMES = 0x88, GOES = 0x8c };
void behind_told(uint8_t *self, uint8_t *other) {
    uint8_t *const now = ask<uint8_t *>(self, NOW_BEFORE);
    if (now && now != other) tell(0x7a0b50, now, self);
}
void follows(uint8_t *self, uint8_t *other, uint32_t flag) {
    enum : uint32_t { FLAGS = 0x408, STATE = 8, FOLLOWED = 0x3c, REFERRED = 0x4de780, SET = 0x4de510, WAITS = 2, IS_FOLLOWING = 4 };
    if (!(in(other, FLAGS) & flag)) {
        in(self, STATE) = WAITS;
        return;
    }
    uint32_t to[sizeof(Reference) / sizeof(uint32_t)];
    tell(REFERRED, to, other);
    tell(SET, self + FOLLOWED, to);
    of(0x40f730, to);
    in(self, STATE) = IS_FOLLOWING;
}
uint8_t __fastcall comes_behind(uint8_t *self, uint32_t, uint8_t *other) {
    g_repeats_zzzzzzzzzj++;
    behind_told(self, other);
    if (ask<uint8_t>(self, IS_TOLD)) ask(self, TELLS);
    ask(self, COMES);
    if (ask<uint8_t>(self, GOES_ON)) follows(self, other, 1);
    return 1;
}
uint8_t __fastcall goes_behind(uint8_t *self, uint32_t, uint8_t *other) {
    g_repeats_zzzzzzzzzj++;
    behind_told(self, other);
    ask(self, GOES);
    if (ask<uint8_t>(self, IS_TOLD)) follows(self, other, 2);
    return 1;
}

// ---- 0xca7020 ----
struct Setting { uint32_t unknown; float *its; float least, most; };
template <uint32_t WHICH> void __fastcall setting_read(const Setting *self, uint32_t, const char *text) {
    g_repeats_zzzzzzzzzj++;
    const float said = kept(((Exact(__cdecl *)(const char *))0xde0466)(text));
    const float least = self->least, above = said < least ? least : said;
    const float most = self->most;
    self->its[WHICH] = above > most ? most : above;
}
template <uint32_t WHICH> void __fastcall setting_written(const Setting *self, uint32_t, char *to, uint32_t room) {
    g_repeats_zzzzzzzzzj++;
    char text[0x64];
    print(text, words(0xf5e814), (double)self->its[WHICH]);
    ((char *(__cdecl *)(char *, const char *, uint32_t))0xddef30)(to, text, room);
    to[room - 1] = 0;
}

// ---- 0x7b9bb0 ----
template <uint32_t ALL, uint32_t MEETS> void *__fastcall met_between(uint8_t *self, uint32_t, const Bits *from, const Bits *to, float *far_off, uint32_t looked_for) {   // (and how far off it is)
    g_repeats_zzzzzzzzzj++;
    Line line;
    *(Bits *)line.from = *from, *(Bits *)line.to = *to;
    line.looked_for = looked_for, line.met = nullptr, line.far_off = 0;
    const Ray ray = {from, to, &line};
    tell(MEETS, in<void *>(self, ALL), &ray);
    *far_off = line.far_off;
    return line.met;
}

// ---- 0xca3a50 ----
template <uint32_t POINT_OF, uint32_t GIVEN> void __fastcall point_given(uint8_t *self) {   // (a thing's point to what is to follow it)
    g_repeats_zzzzzzzzzj++;
    enum : uint32_t { THING = 4, MODEL = 8, NUMBER = 0xc, TO = 0x10, STRENGTH = 0xe8, WHICH = 0x9c };
    uint8_t *const thing = in<uint8_t *>(self, THING);
    const float strong = kept(in<float>(thing, STRENGTH));
    if (!(strong > 0.0f)) return;
    uint32_t room[4];
    const void *const its = tell<const void *>(POINT_OF, in<void *>(self, MODEL), room, thing, in(in<void *>(self, NUMBER), 0x14));
    tell(GIVEN, in<void *>(self, TO), its, in(thing, WHICH), strong);
}

// ---- 0x7894e0 ----
Block *__fastcall words_of_two(Block *to, uint32_t which) {
    g_repeats_zzzzzzzzzj++;
    enum : uint32_t { FIRST = 0xf330cc, SECOND = 0xf6de34 };
    const GameTextRef its(which == 0 ? words(FIRST) : which == 1 ? words(SECOND) : nullptr);
    *to = wide_or_none(its.chars);
    return to;
}

// ---- 0x81ce40 ----
struct Seat { uint32_t unknown[0xe]; float along; uint32_t unknown3C[2]; uint32_t who; uint32_t unknown48[6]; };
static_assert(sizeof(Seat) == 0x60 && __builtin_offsetof(Seat, along) == 0x38 && __builtin_offsetof(Seat, who) == 0x44);
template <class F> uint8_t *other_person(const uint8_t *self, int32_t which, F is_past) {
    enum : uint32_t { SEATS = 0x64, MANY = 0x68 };
    const int32_t many = in<int32_t>((void *)self, MANY);
    Seat *const seats = in<Seat *>((void *)self, SEATS);
    for (int32_t i = 0; i < many; i++)
        if (has_object(&seats[i].who) && i != which && is_past(seats[i].along, seats[which].along)) return part_of(&seats[i].who, PERSON);
    return nullptr;
}
uint8_t *__fastcall person_before(const uint8_t *self, uint32_t, int32_t which) {
    g_repeats_zzzzzzzzzj++;
    return other_person(self, which, [](float its, float own) { return its < own; });
}
uint8_t *__fastcall person_after(const uint8_t *self, uint32_t, int32_t which) {
    g_repeats_zzzzzzzzzj++;
    return other_person(self, which, [](float its, float own) { return its > own; });
}

// ---- 0x643a10 ----
template <uint32_t LISTENS> void __fastcall window_about(uint8_t *self, uint32_t, uint32_t) {   // (as large as the one it is for)
    g_repeats_zzzzzzzzzj++;
    enum : uint32_t { OWNER = 0xd4, WIDE = 0x7c, KEYS = 0xbd1940, MAKER = 0x683060, MOVES = 0x4000000 };
    void *const room = memory(0x268);
    if (!room) return;
    uint32_t none[5], moves[5];
    tell(KEYS, none, 0u, 0u, 0u, 0u);
    tell(KEYS, moves, (uint32_t)MOVES, 0u, 0u, 0u);
    uint8_t *const owner = in<uint8_t *>(self, OWNER);
    struct Size { uint32_t wide, high; } size = in<Size>(owner, WIDE);
    tell(MAKER, room, 0u, 0u, owner ? owner + LISTENS : nullptr, &size, 1u, moves, none);
}

// ---- 0xa261b0 ----
template <uint32_t WHICH> Block *__fastcall chosen_words(uint8_t *self, uint32_t, Block *to) {
    g_repeats_zzzzzzzzzj++;
    enum : uint32_t { CHOSEN = 0x84, ITS = 8, NOTHING = 0xf264ad };
    void *const chosen = in<void *>(self, CHOSEN);
    if (chosen) {
        *to = in<const Text *>(chosen, ITS)[WHICH].shared();
        return to;
    }
    const Text none(wide_text(words(NOTHING)));
    *to = none.shared();
    return to;
}

// ---- 0x58bce0 ----
template <uint32_t CORNER> Place *__fastcall corner_of_piece(void *self, uint32_t, Place *to, uint32_t a, uint32_t b) {
    g_repeats_zzzzzzzzzj++;
    enum : uint32_t { PIECE = 0x58bab0 };
    float m[4][4];
    const Place &its = *(const Place *)(tell<const uint8_t *>(PIECE, self, a, b, m) + CORNER);
    const Place by_z = {kept((Exact)m[2][0] * its.z), kept((Exact)m[2][1] * its.z), kept((Exact)m[2][2] * its.z)};
    const float y_x = kept((Exact)m[1][0] * its.y), y_y = kept((Exact)m[1][1] * its.y), x_z = kept((Exact)m[0][2] * its.x);
    const float x = kept((Exact)m[0][0] * its.x + y_x), y = kept((Exact)m[0][1] * its.x + y_y);
    *to = {kept((Exact)x + by_z.x), kept((Exact)y + by_z.y), kept((x_z + (Exact)m[1][2] * its.y) + by_z.z)};
    return to;
}

// ---- 0xbeb390 ----
// A buffer of one's own, kept with the others like it.
struct OwnBuffer {
    uint32_t table;
    void *its;
    uint32_t size;
    uint16_t locks, unlocks_due;
    struct Link { Link *next, *before; void *its; } link;
    uint32_t unused;
    void *itself;
    uint8_t is_changed_often;
};
static_assert(__builtin_offsetof(OwnBuffer, link) == 0x10 && __builtin_offsetof(OwnBuffer, is_changed_often) == 0x24);
template <uint32_t MAKES, uint32_t FORMAT, uint32_t TABLE, uint32_t LAST> void *__fastcall own_buffer(uint8_t *self, uint32_t, uint32_t count, uint32_t each, uint8_t is_changed_often) {
    g_repeats_zzzzzzzzzj++;
    enum : uint32_t { SCREEN = 4, DEVICE = 0x24c, HOW = 0x3c4, SOFTWARE = 0x10, CHANGED_OFTEN = 0x208 };
    void *const screen = in<void *>(self, SCREEN), *const device = in<void *>(screen, DEVICE);
    const uint32_t size = count * each;
    void *buffer;
    if (((uint32_t(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t, void **, uint32_t))in(*(void **)device, MAKES))(device, size, (in(screen, HOW) >> 1 & SOFTWARE) | (is_changed_often ? CHANGED_OFTEN : 0), FORMAT, 0, &buffer, 0)) return nullptr;
    OwnBuffer *const made = (OwnBuffer *)memory(sizeof(OwnBuffer));
    if (made) {
        made->its = buffer, made->size = size;
        made->locks = made->unlocks_due = 0;
        made->table = TABLE;
        made->link.its = made;
        made->is_changed_often = is_changed_often;
        made->unused = 0;
        made->itself = made;
    }
    OwnBuffer::Link *const before = in<OwnBuffer::Link *>(self, LAST), *const link = &made->link;
    link->next = before->next;
    before->next->before = link;
    link->before = before;
    before->next = link;
    return &made->unused;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc256f0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xdb, 0xfe, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::CurveThere", 0xc256f0, first_0xc256f0, (&curve_there), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xc43840[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xcb, 0x17, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::NamedThere", 0xc43840, first_0xc43840, (&named_there), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x7372c0[] = {0x6a, 0xff, 0x68, 0x00, 0xd3, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::FirstPart", 0x7372c0, first_0x7372c0, (&first_part), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x786bc0[] = {0x6a, 0xff, 0x68, 0xb0, 0x23, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::SecondPart", 0x786bc0, first_0x786bc0, (&second_part), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x577ac0[] = {0x6a, 0xff, 0x68, 0x40, 0xfc, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::ThirdPart", 0x577ac0, first_0x577ac0, (&third_part), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x641440[] = {0x6a, 0xff, 0x68, 0x80, 0x1b, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::FourthPart", 0x641440, first_0x641440, (&fourth_part), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xcb81f0[] = {0x6a, 0xff, 0x68, 0x00, 0x60, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::FifthPart", 0xcb81f0, first_0xcb81f0, (&fifth_part), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xcb8860[] = {0x6a, 0xff, 0x68, 0xc0, 0x60, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::SixthPart", 0xcb8860, first_0xcb8860, (&sixth_part), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xa54ba0[] = {0x6a, 0xff, 0x68, 0x71, 0x18, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::NamedListener", 0xa54ba0, first_0xa54ba0, (&named_listener<0xa544a0>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xa54c90[] = {0x6a, 0xff, 0x68, 0xb1, 0x18, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::NamedListenerOther", 0xa54c90, first_0xa54c90, (&named_listener<0xa54220>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x44c7e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZZZJ::RowsTurned", 0x44c7e0, first_0x44c7e0, (&rows_turned), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x44d180[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZZZJ::TurnTurned", 0x44d180, first_0x44d180, (&turn_turned), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x4dea30[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x38, 0x59, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::ComesBehind", 0x4dea30, first_0x4dea30, (&comes_behind), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x4deb00[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x58, 0x59, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::GoesBehind", 0x4deb00, first_0x4deb00, (&goes_behind), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca7020[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x0c, 0x56, 0x50, 0x8b, 0xf1, 0xe8, 0x36, 0x94};
REWRITE("RepeatsZZZZZZZZZJ::SettingRead", 0xca7020, first_0xca7020, (&setting_read<0>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca7a90[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x0c, 0x56, 0x50, 0x8b, 0xf1, 0xe8, 0xc6, 0x89};
REWRITE("RepeatsZZZZZZZZZJ::SettingReadOther", 0xca7a90, first_0xca7a90, (&setting_read<0>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca7c60[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x0c, 0x56, 0x50, 0x8b, 0xf1, 0xe8, 0xf6, 0x87};
REWRITE("RepeatsZZZZZZZZZJ::SettingReadSecond", 0xca7c60, first_0xca7c60, (&setting_read<1>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca7e30[] = {0x83, 0xec, 0x08, 0x8b, 0x44, 0x24, 0x0c, 0x56, 0x50, 0x8b, 0xf1, 0xe8, 0x26, 0x86};
REWRITE("RepeatsZZZZZZZZZJ::SettingReadThird", 0xca7e30, first_0xca7e30, (&setting_read<2>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca70b0[] = {0x83, 0xec, 0x68, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x56, 0x89, 0x44, 0x24, 0x68, 0x8b};
REWRITE("RepeatsZZZZZZZZZJ::SettingWritten", 0xca70b0, first_0xca70b0, (&setting_written<0>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca7b20[] = {0x83, 0xec, 0x68, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x56, 0x89, 0x44, 0x24, 0x68, 0x8b};
REWRITE("RepeatsZZZZZZZZZJ::SettingWrittenOther", 0xca7b20, first_0xca7b20, (&setting_written<0>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca7cf0[] = {0x83, 0xec, 0x68, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x56, 0x89, 0x44, 0x24, 0x68, 0x8b};
REWRITE("RepeatsZZZZZZZZZJ::SettingWrittenSecond", 0xca7cf0, first_0xca7cf0, (&setting_written<1>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca7ec0[] = {0x83, 0xec, 0x68, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x56, 0x89, 0x44, 0x24, 0x68, 0x8b};
REWRITE("RepeatsZZZZZZZZZJ::SettingWrittenThird", 0xca7ec0, first_0xca7ec0, (&setting_written<2>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x7b9bb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x3c, 0x8b, 0x45, 0x08, 0x8b, 0x10};
REWRITE("RepeatsZZZZZZZZZJ::PersonMetBetween", 0x7b9bb0, first_0x7b9bb0, (&met_between<0x4c, 0x7b7e70>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xb5f270[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x3c, 0x8b, 0x45, 0x08, 0x8b, 0x10};
REWRITE("RepeatsZZZZZZZZZJ::AnimalMetBetween", 0xb5f270, first_0xb5f270, (&met_between<0x24, 0xb5e100>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xb75570[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x3c, 0x8b, 0x45, 0x08, 0x8b, 0x10};
REWRITE("RepeatsZZZZZZZZZJ::WildOneMetBetween", 0xb75570, first_0xb75570, (&met_between<0x64, 0xb74190>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca3a50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x4e};
REWRITE("RepeatsZZZZZZZZZJ::PointGiven", 0xca3a50, first_0xca3a50, (&point_given<0xc5abc0, 0xc213b0>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca3b10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x4e};
REWRITE("RepeatsZZZZZZZZZJ::PointGivenSecond", 0xca3b10, first_0xca3b10, (&point_given<0xc5af00, 0xc21520>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca3dd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x4e};
REWRITE("RepeatsZZZZZZZZZJ::PointGivenThird", 0xca3dd0, first_0xca3dd0, (&point_given<0xc5b220, 0xc213b0>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xca3ed0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x4e};
REWRITE("RepeatsZZZZZZZZZJ::PointGivenFourth", 0xca3ed0, first_0xca3ed0, (&point_given<0xc5b710, 0xc21520>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x7894e0[] = {0x6a, 0xff, 0x68, 0x6c, 0x28, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::WordsOfTwo", 0x7894e0, first_0x7894e0, (&words_of_two), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x789be0[] = {0x6a, 0xff, 0x68, 0x7c, 0x29, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::WordsOfTwoOther", 0x789be0, first_0x789be0, (&words_of_two), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x81ce40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x8b, 0x41, 0x68, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZJ::PersonBefore", 0x81ce40, first_0x81ce40, (&person_before), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x81cf00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x8b, 0x41, 0x68, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZJ::PersonAfter", 0x81cf00, first_0x81cf00, (&person_after), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x643a10[] = {0x6a, 0xff, 0x68, 0xab, 0x1e, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::WindowAbout", 0x643a10, first_0x643a10, (&window_about<0xe8>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x65a1d0[] = {0x6a, 0xff, 0x68, 0x8b, 0x56, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::WindowAboutOther", 0x65a1d0, first_0x65a1d0, (&window_about<0xd4>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xa261b0[] = {0x6a, 0xff, 0x68, 0x84, 0xb8, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::ChosenWords", 0xa261b0, first_0xa261b0, (&chosen_words<0>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xa26270[] = {0x6a, 0xff, 0x68, 0xb4, 0xb8, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZJ::ChosenWordsOther", 0xa26270, first_0xa26270, (&chosen_words<1>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x58bce0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x80, 0x00, 0x00, 0x00, 0x8b, 0x55};
REWRITE("RepeatsZZZZZZZZZJ::CornerOfPiece", 0x58bce0, first_0x58bce0, (&corner_of_piece<0xc>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0x58bda0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x80, 0x00, 0x00, 0x00, 0x8b, 0x55};
REWRITE("RepeatsZZZZZZZZZJ::CornerOfPieceOther", 0x58bda0, first_0x58bda0, (&corner_of_piece<0x18>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xbeb390[] = {0x53, 0x56, 0x8b, 0x74, 0x24, 0x0c, 0x0f, 0xaf, 0x74, 0x24, 0x10, 0x57, 0x6a, 0x00};
REWRITE("RepeatsZZZZZZZZZJ::OwnVertices", 0xbeb390, first_0xbeb390, (&own_buffer<0x68, 0, 0xfa5774, 0x1e4>), &g_repeats_zzzzzzzzzj);
static const uint8_t first_0xbfed80[] = {0x53, 0x56, 0x8b, 0x74, 0x24, 0x0c, 0x0f, 0xaf, 0x74, 0x24, 0x10, 0x57, 0x6a, 0x00};
REWRITE("RepeatsZZZZZZZZZJ::OwnIndices", 0xbfed80, first_0xbfed80, (&own_buffer<0x6c, 0x65, 0xfa5cb0, 0x64>), &g_repeats_zzzzzzzzzj);
