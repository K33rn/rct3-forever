// Pairs of functions that do the same for two kinds of things, the third lot found by likeness (tested by tools/equiv/tests/repeats_zzzzzzzzzi.inc).
#include "language_text.h"
#include "libraries.h"
#include "ray_meets.h"
#include "made_and_ended.h"

namespace {

volatile long g_repeats_zzzzzzzzzi;

// ---- 0x7b3890 ----
template <uint8_t IS_MET(void *, Line &, float *)> void __fastcall one_met(const Ray *self, uint32_t, void *const *its, const Place *least, const Place *most, uint8_t is_box_first) {
    g_repeats_zzzzzzzzzi++;
    if (!is_box_first || box_met(*self, *least, *most)) met_by(*self, *its, IS_MET);
}

// ---- 0xb5cda0 ----
// The same in a field quartered again and again: what is in a quarter itself, then what is in its quarters.
struct Quarter { uint32_t quarters, unknown[2]; uint32_t has_some; int32_t count; uint32_t unknown14; const Shown *all; };
static_assert(sizeof(Quarter) == 0x1c);
struct Quarters { uint32_t unknown[2]; const Quarter *all; };
template <uint8_t IS_MET(void *, Line &, float *)> void __fastcall met_in_quarter(const Quarters *self, uint32_t, int32_t which, const Ray *ray) {
    g_repeats_zzzzzzzzzi++;
    enum : uint32_t { ANY = 0xf };
    const Quarter &its = self->all[which];
    if (its.has_some || its.count)
        for (int32_t i = 0; i < its.count; i++)
            if (its.all[i].is_shown) met_by(*ray, its.all[i].its, IS_MET);
    if (!(its.quarters & ANY)) return;
    for (int32_t i = 0; i < 4; i++)
        if (its.quarters & 1u << i) met_in_quarter<IS_MET>(self, 0, which * 4 + 1 + i, ray);
}

// ---- 0x605880 ----
template <uint32_t DEEP> float *__fastcall size_in_language(void *, uint32_t, float *to) {   // (one language's words are longer)
    g_repeats_zzzzzzzzzi++;
    enum : uint32_t { LONGER = 0xf296e8 };
    const Text now(language());
    to[0] = same_text(now.block, words(LONGER)) ? 500.0f : 460.0f;
    to[1] = (float)DEEP;
    return to;
}

// ---- 0x9fcaf0 ----
// A scene's lamps switched on, each less bright by how many pictures are added up; the others switched off.
struct Lamp { uint32_t unknown, kind; float colours[3][4]; uint32_t unknown38[0x12]; };
static_assert(sizeof(Lamp) == 0x80);
template <class F> void lamps_switched(uint8_t *self, F strength) {
    enum : uint32_t { DEVICE = 0x13d0db8, LAMPS = 0x54, WHICH = 0x64, MANY = 0x6c, STRENGTH = 0x74, LAMP_SIZE = 0x30, ITS_LAMP = 8, IS_ADDED_UP = 0x10edb90, LIT_BY = 0x88, SWITCHED = 0x8c, MOST = 4 };
    void *const device = at<void *>(DEVICE);
    int32_t i = 0;
    for (; i < in<int32_t>(self, MANY); i++) {
        Lamp lamp;
        tell(0x454930, &lamp, in(in<uint8_t *>(self, LAMPS) + in<const int32_t *>(self, WHICH)[i] * LAMP_SIZE, ITS_LAMP));
        const Exact strong = strength((Exact)in<float>(self, STRENGTH), at(IS_ADDED_UP) != 0);
        for (auto &colour : lamp.colours)
            for (uint32_t k = 0; k < 3; k++) colour[k] = kept(colour[k] * strong);
        ask(device, LIT_BY, i, &lamp);
        ask(device, SWITCHED, i, 1u);
    }
    for (; i < (int32_t)MOST; i++) ask(device, SWITCHED, i, 0u);
}
void __fastcall lamps_on(uint8_t *self) {
    g_repeats_zzzzzzzzzi++;
    lamps_switched(self, [](Exact its, bool is_added_up) { return is_added_up ? its * 0.5f : its; });
}
void __fastcall lamps_on_dimly(uint8_t *self) {
    g_repeats_zzzzzzzzzi++;
    lamps_switched(self, [](Exact its, bool is_added_up) { return is_added_up ? its * 0.25f : its * 0.5f; });
}

// ---- 0xc5ee20 ----
// What the mouse does in a window that others lie in: first its own, then that of the one it is over, as seen from there.
struct Spot { float x, y; };
struct Box { float left, top, right, bottom; };   // (upwards from the bottom)
template <uint32_t FIRST, uint32_t OTHERS, uint32_t AT_LAST> uint8_t __fastcall mouse_gone(void *self, uint32_t, void *a, const Spot *where) {
    g_repeats_zzzzzzzzzi++;
    enum : uint32_t { NEXT_IN = 0x74, IS_WITHIN = 0xbe7780 };
    if (ask<uint8_t>(self, FIRST, a, where)) return 1;
    Spot spot = *where;   // (moved for each that is asked, and not moved back for the next)
    Box box;
    for (void *one = ask<void *>(self, NEXT_IN, &box, a, where, (void *)nullptr); one; one = ask<void *>(self, NEXT_IN, &box, a, where, one)) {
        if (!tell<uint8_t>(IS_WITHIN, &box, &spot)) continue;
        const float left = box.left, bottom = box.bottom;
        spot = {kept((Exact)spot.x - left), kept((Exact)spot.y - bottom)};
        box = {0, kept((Exact)box.top - bottom), kept((Exact)box.right - left), 0};
        if (ask<uint8_t>(one, OTHERS, &box, &spot)) return 1;
    }
    return ask<uint8_t>(self, AT_LAST, a, where);
}

// ---- 0x6b1f20 ----
template <uint32_t FIRST, uint32_t SECOND, uint32_t THIRD, uint32_t CLASS> void *__fastcall heard_made(uint8_t *self, uint32_t, uint8_t *maker, void *by, void *from) {   // (told of what happens to another)
    g_repeats_zzzzzzzzzi++;
    enum : uint32_t { SOUND = 4, EAR = 0x1c, EARS = 0x3c, EVENT = 0x1305d04 };
    in(self, 0) = 0xf2694c;
    tell(0x685070, self + SOUND, from, 1.0f);
    tell(0x6af6c0, self + EAR, self);
    in(self, 0) = FIRST, in(self, SOUND) = SECOND, in(self, EAR) = THIRD;
    tell(0x6af710, self + EARS, by, self + EAR);
    ::made_known(maker, CLASS, EVENT, EAR);
    of(0x685160, self + SOUND);
    return self;
}

// ---- 0x58ac50 ----
// The place of a corner, as its body stands now.
template <uint32_t CORNER> Place *__fastcall corner_in_park(uint8_t *self, uint32_t, Place *to, int32_t which, uint32_t how) {
    g_repeats_zzzzzzzzzi++;
    enum : uint32_t { MADE_READY = 0x58a7a0, SHAPE = 4, ROWS = 0x10, PIECE_SIZE = 0x24 };
    tell(MADE_READY, self, how);
    const auto &m = in<float[3][4]>(self, ROWS);
    const Place &its = *(const Place *)(in<const uint8_t *>(in<void *>(self, SHAPE), 4) + which * PIECE_SIZE + CORNER);
    const Place by_z = {kept((Exact)m[2][0] * its.z), kept((Exact)m[2][1] * its.z), kept((Exact)m[2][2] * its.z)}, by_y = {kept((Exact)m[1][0] * its.y), kept((Exact)m[1][1] * its.y), kept((Exact)m[1][2] * its.y)};
    const float x = kept((Exact)kept((Exact)m[0][0] * its.x) + by_y.x), y = kept((Exact)m[0][1] * its.x + by_y.y);
    const Exact z = (Exact)m[0][2] * its.x + by_y.z;
    *to = {kept((Exact)x + by_z.x), kept((Exact)y + by_z.y), kept(z + by_z.z)};
    return to;
}

// ---- 0xb2e570 ----
// An animal that turns: done with when it has turned past the way it is to look.
template <uint32_t ENDED, bool IS_ALWAYS_DONE, uint32_t GOES_ON> uint8_t __fastcall animal_turned(uint8_t *self, uint32_t, void *by) {
    g_repeats_zzzzzzzzzi++;
    enum : uint32_t { ITS = 0xb7a5a0, MATRIX = 0xb448b0, TO_X = 0xa0, TO_Z = 0xa8, SIDE = 0xb4, STOPS = 0x50, GROUP_OF = 0xb7bb70, IS_MEMBER = 0x13ceedc, IS_TURNED = 0x74 };
    const float *const matrix = of<const float *>(MATRIX, of<void *>(ITS, self));
    const float side = kept((Exact)matrix[10] * in<float>(self, TO_X) - (Exact)matrix[8] * in<float>(self, TO_Z)), before = in<float>(self, SIDE);
    if ((before < 0.0f && side >= 0.0f) || (before >= 0.0f && side < 0.0f) || before == side) {
        ask(self, STOPS);
        if (void *const group = of<void *>(GROUP_OF, self))
            if (uint8_t *const part = part_in(group, IS_MEMBER)) part[IS_TURNED] = 1;
        if (!IS_ALWAYS_DONE) return tell<uint8_t>(ENDED, self, 0u);
        of(ENDED, self);
        return 1;
    }
    return tell<uint8_t>(GOES_ON, self, by);
}

// ---- 0xcc91a0 ----
Block *__fastcall small_letters(void *, uint32_t, Block *to, const Block *text) {   // a text in small letters (a byte of each)
    g_repeats_zzzzzzzzzi++;
    Text made(no_wide_text());
    for (uint32_t i = 0; i < (*text)->length; i++) {
        const uint16_t letter = (uint8_t)((int32_t(__cdecl *)(uint32_t))0xdde005)((*text)->wide[i]);
        const uint32_t length = made.block->length;
        tell(0xbcffe0, &made.block, length + 2);
        made.block->wide[length] = letter;
        made.block->wide[length + 1] = 0;
        made.block->length = length + 1;
    }
    *to = made.shared();
    return to;
}

// ---- 0xc4cde0 ----
// A table by what is asked for, made larger when it is full.
struct Table {
    uint32_t unknown, room, count;
    void *places;
    uint8_t *items;
    uint16_t *signs;
};
template <uint32_t NEXT_SIZE, uint32_t MADE, uint32_t ADDED, uint32_t ITEM> void __fastcall table_grown(Table *self) {
    g_repeats_zzzzzzzzzi++;
    if (self->count != self->room) return;
    Table larger;
    tell(MADE, &larger, of(NEXT_SIZE, (void *)(uintptr_t)self->room));
    for (uint32_t i = 0; i < self->count; i++) tell(ADDED, &larger, self->items + i * ITEM, &self->signs[i]);
    const Table before = *self;
    self->room = larger.room, self->count = larger.count, self->places = larger.places, self->items = larger.items, self->signs = larger.signs;
    freed(before.places), freed(before.items), freed(before.signs);
}

// ---- 0xc4e040 ----
template <uint32_t IS_IT, uint32_t MAKER> uint32_t __fastcall number_of_one_like(uint8_t *self, uint32_t, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {   // (added when there is none yet)
    g_repeats_zzzzzzzzzi++;
    enum : uint32_t { LIST = 0x1c, COUNT = 0x1c, ALL = 0x28, GROWN = 0xc48c30 };
    for (uint32_t i = 1; i < in(self, COUNT); i++)
        if (tell<uint8_t>(IS_IT, in<void **>(self, ALL)[i], a, b, c, d, e)) return i;
    void *const made = made_new(0xc, MAKER, a, b, c, d, e);
    tell(GROWN, self + LIST, in(self, COUNT) + 1);
    in<void **>(self, ALL)[in(self, COUNT)] = made;
    return in(self, COUNT)++;
}

// ---- 0x82b060 ----
// Something on a path that is moved or turned: how high it is, from the ground or from the path.
struct OnPath {
    uint32_t unknown[0x21];
    void *model;
    uint32_t unknown88[5];
    uint8_t *path;
    uint32_t column, row;
    int32_t high;
    uint32_t turn, how;
    uint32_t unknownB4[0xd];
    int32_t above;
    uint32_t unknownEC[0x11];
    uint8_t is_free;
};
static_assert(__builtin_offsetof(OnPath, path) == 0x9c && __builtin_offsetof(OnPath, above) == 0xe8 && __builtin_offsetof(OnPath, is_free) == 0x130);
enum : uint32_t { TAKEN_AWAY = 0x829b70 };
void height_found(OnPath &self) {
    enum : uint32_t { FLAGS = 4, IS_KEPT_HIGH = 0x20, PLACED = 0x85db30, STEPS_HIGH = 0x85cae0 };
    of(TAKEN_AWAY, &self);
    const bool is_high = self.is_free || in(self.path, FLAGS) & IS_KEPT_HIGH;
    Matrix place;
    ((void(__fastcall *)(Matrix *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))PLACED)(&place, self.path, self.column, self.row, 0, self.turn, self.how);
    const int32_t ground = ((int32_t(__stdcall *)(uint32_t))STEPS_HIGH)(place.all[13]);
    if (is_high) self.above = self.high - ground;
    else self.high = self.above + ground;
}
void __fastcall moved_on_path(OnPath *self, uint32_t, uint32_t column, uint32_t row) {
    g_repeats_zzzzzzzzzi++;
    of(TAKEN_AWAY, self);
    self->row = row, self->column = column;
    height_found(*self);
}
void __fastcall turned_on_path(OnPath *self, uint32_t, uint32_t turn) {
    g_repeats_zzzzzzzzzi++;
    of(TAKEN_AWAY, self);
    self->turn = turn;
    if (self->model) tell(0x869860, self->model, turn);
    height_found(*self);
}

// ---- 0xcb8420 ----
template <uint32_t TABLE, uint32_t CLASS, uint32_t KIND> void *__fastcall played_made(uint8_t *self, uint32_t, uint8_t *maker, void *by) {
    g_repeats_zzzzzzzzzi++;
    enum : uint32_t { BELOW = 0x13e6fa8, MADE = 0xbf5160 };
    uint8_t *const its = maker ? maker : at<uint8_t *>(CLASS);
    tell(MADE, self, its ? its : at<uint8_t *>(BELOW), by);
    in(self, 0) = 0xfc0d3c;
    in(self, 0x14) = in(self, 0x18) = 0;
    if (!its) at<uint8_t *>(BELOW)[4] = 1;
    in(self, 0) = TABLE;
    self[0x1c] = 0;
    ::made_known(maker, CLASS, KIND, 0);
    return self;
}

// ---- 0xa2acc0 ----
template <uint32_t ENDING, uint32_t NAME> void *__fastcall one_named(uint8_t *self, uint32_t, const Block *name) {   // (with how such names end)
    g_repeats_zzzzzzzzzi++;
    enum : uint32_t { COUNT = 0x1c, ALL = 0x20 };
    for (int32_t i = 0; i < in<int32_t>(self, COUNT); i++) {
        Text whole;
        joined(*name, &whole.block, words(ENDING));
        if (!tell<int32_t>(0xbce970, in<uint8_t **>(self, ALL)[i] + NAME, &whole.block)) return in<void **>(self, ALL)[i];
    }
    return nullptr;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7b3890[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x28, 0x8a, 0x45, 0x14, 0x84, 0xc0};
REWRITE("RepeatsZZZZZZZZZI::PersonMet", 0x7b3890, first_0x7b3890, (&one_met<person_met>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xb5bda0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x28, 0x8a, 0x45, 0x14, 0x84, 0xc0};
REWRITE("RepeatsZZZZZZZZZI::AnimalMet", 0xb5bda0, first_0xb5bda0, (&one_met<animal_met>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xb6c100[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x28, 0x8a, 0x45, 0x14, 0x84, 0xc0};
REWRITE("RepeatsZZZZZZZZZI::WildOneMet", 0xb6c100, first_0xb6c100, (&one_met<wild_one_met>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xb5cda0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0x75, 0x08};
REWRITE("RepeatsZZZZZZZZZI::AnimalMetInQuarter", 0xb5cda0, first_0xb5cda0, (&met_in_quarter<animal_met>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xb711a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x57, 0x8b, 0x7d};
REWRITE("RepeatsZZZZZZZZZI::WildOneMetInQuarter", 0xb711a0, first_0xb711a0, (&met_in_quarter<wild_one_met>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0x605880[] = {0x6a, 0xff, 0x68, 0x6b, 0x91, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::SizeInLanguage", 0x605880, first_0x605880, (&size_in_language<280>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0x607570[] = {0x6a, 0xff, 0x68, 0x4b, 0x94, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::SizeInLanguageOther", 0x607570, first_0x607570, (&size_in_language<300>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0x9fcaf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZZZZI::LampsOn", 0x9fcaf0, first_0x9fcaf0, (&lamps_on), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0x9fcbf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZZZZI::LampsOnDimly", 0x9fcbf0, first_0x9fcbf0, (&lamps_on_dimly), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xc5ee20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x1c, 0x53, 0x8b, 0x5d, 0x0c, 0x56};
REWRITE("RepeatsZZZZZZZZZI::MouseGone", 0xc5ee20, first_0xc5ee20, (&mouse_gone<0x2c, 0x64, 0xe0>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xc5ef20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x1c, 0x53, 0x8b, 0x5d, 0x0c, 0x56};
REWRITE("RepeatsZZZZZZZZZI::MouseGoneOther", 0xc5ef20, first_0xc5ef20, (&mouse_gone<0x10, 0x4c, 0xd0>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0x6b1f20[] = {0x6a, 0xff, 0x68, 0x91, 0xe5, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::HeardMade", 0x6b1f20, first_0x6b1f20, (&heard_made<0xf60b90, 0xf60b80, 0xf60b54, 0x1305d4c>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0x6b21b0[] = {0x6a, 0xff, 0x68, 0x51, 0xe6, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::HeardMadeOther", 0x6b21b0, first_0x6b21b0, (&heard_made<0xf60bd4, 0xf60bc4, 0xf60b98, 0x1305d48>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0x58ac50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x7c, 0x8b, 0x45, 0x10, 0x56, 0x50};
REWRITE("RepeatsZZZZZZZZZI::CornerInPark", 0x58ac50, first_0x58ac50, (&corner_in_park<0xc>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0x58ad50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x7c, 0x8b, 0x45, 0x10, 0x56, 0x50};
REWRITE("RepeatsZZZZZZZZZI::CornerInParkOther", 0x58ad50, first_0x58ad50, (&corner_in_park<0x18>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xb2e570[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x08, 0x56, 0x57, 0x8b, 0xf1, 0xe8};
REWRITE("RepeatsZZZZZZZZZI::AnimalTurned", 0xb2e570, first_0xb2e570, (&animal_turned<0xb7aad0, false, 0xb7cba0>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xb2e670[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x08, 0x56, 0x57, 0x8b, 0xf1, 0xe8};
REWRITE("RepeatsZZZZZZZZZI::AnimalTurnedOther", 0xb2e670, first_0xb2e670, (&animal_turned<0xb7bbd0, true, 0xb7bf00>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xcc91a0[] = {0x6a, 0xff, 0x68, 0x51, 0x68, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::SmallLetters", 0xcc91a0, first_0xcc91a0, (&small_letters), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xcef120[] = {0x6a, 0xff, 0x68, 0x11, 0x78, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::SmallLettersOther", 0xcef120, first_0xcef120, (&small_letters), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xc4cde0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xd8, 0x1a, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::TableGrown", 0xc4cde0, first_0xc4cde0, (&table_grown<0xc478d0, 0xc48950, 0xc47380, 0x14>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xc4ced0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xf8, 0x1a, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::TableGrownOther", 0xc4ced0, first_0xc4ced0, (&table_grown<0xc47920, 0xc48a50, 0xc47660, 0x30>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xc4e040[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x9b, 0x1c, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::NumberOfOneLike", 0xc4e040, first_0xc4e040, (&number_of_one_like<0xc443c0, 0xc48fc0>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xc4e120[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xbb, 0x1c, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::NumberOfOneLikeOther", 0xc4e120, first_0xc4e120, (&number_of_one_like<0xc44500, 0xc49180>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0x82b060[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x4c, 0x56, 0x8b, 0xf1, 0xe8, 0xff};
REWRITE("RepeatsZZZZZZZZZI::MovedOnPath", 0x82b060, first_0x82b060, (&moved_on_path), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0x82b220[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x4c, 0x56, 0x8b, 0xf1, 0xe8, 0x3f};
REWRITE("RepeatsZZZZZZZZZI::TurnedOnPath", 0x82b220, first_0x82b220, (&turned_on_path), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xcb8420[] = {0x6a, 0xff, 0x68, 0x40, 0x60, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::PlayedMade", 0xcb8420, first_0xcb8420, (&played_made<0xfc0d64, 0x13e6fa4, 0x13e6fc0>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xcb8630[] = {0x6a, 0xff, 0x68, 0x80, 0x60, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::PlayedMadeOther", 0xcb8630, first_0xcb8630, (&played_made<0xfc0d8c, 0x13e6f98, 0x13e6fac>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xa2acc0[] = {0x6a, 0xff, 0x68, 0xa8, 0xc2, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::OneNamed", 0xa2acc0, first_0xa2acc0, (&one_named<0xf89274, 0x40>), &g_repeats_zzzzzzzzzi);
static const uint8_t first_0xa2c580[] = {0x6a, 0xff, 0x68, 0xa8, 0xc6, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZI::OneNamedOther", 0xa2c580, first_0xa2c580, (&one_named<0xf751c0, 0xb4>), &g_repeats_zzzzzzzzzi);
