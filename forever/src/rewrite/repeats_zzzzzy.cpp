// Many kinds again: windows ended, trains stepped through, grids made higher and lower, texts by their many, programs and formats found, clothes, a pool's room, sounds listed, saved files unpacked.
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzy;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class R = uint32_t, class... A> R com(void *object, uint32_t slot, A... a) { return ((R(__stdcall *)(void *, A...))in(*(void **)object, slot))(object, a...); }
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void *array_of(uint32_t many, uint32_t size, uint32_t maker, uint32_t ender) {   // (how many is kept before them)
    uint32_t *const room = (uint32_t *)room_for_many(many * size + 4);
    if (!room) return nullptr;
    *room = many;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room + 1, size, many, maker, ender);
    return room + 1;
}
void array_ended(void *all, uint32_t size, uint32_t ender) {
    uint32_t *const room = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *room, ender);
    freed(room);
}
template <uint32_t N> void all_deleted(void *self, const uint16_t (&all)[N]) {
    for (const uint32_t one : all) deleted(in<void *>(self, one));
}
uint8_t *land_squares() {
    void *const land = called<void *>(0x40a090);
    made_known(land);
    return in<uint8_t *>(land, 0x54);
}

// ---- 0x9dc8f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall particle_window_ended(uint8_t *self) {
    g_repeats_zzzzzy++;
    enum : uint32_t { SIX = 0x114, SIX_AT = 4, SIX_SIZE = 0x1c, REFERENCES = 0x108 };
    static const uint32_t TABLES[][2] = {{0, 0xf85470}, {4, 0xf85458}, {0xd4, 0xf85444}};
    static const uint16_t FIRST[] = {0xec, 0xf0, 0x104}, REST[] = {0x11c, 0x120, 0x110, 0x128, 0x12c, 0x124, 0x134};
    tables_set(self, TABLES);
    all_deleted(self, FIRST);
    if (uint8_t *const six = in<uint8_t *>(self, SIX)) {
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(six + SIX_AT, SIX_SIZE, 6, 0x402bd0);
        destroyed(six);
    }
    all_deleted(self, REST);
    if (void *const references = in<void *>(self, REFERENCES)) {
        array_ended(references, 0x14, 0x40f730);
        in(self, REFERENCES) = 0;
    }
    of(0x659b40, self);
}

// ---- 0x4cf580 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall next_seat(uint8_t *self) {   // the next kind of place to look from: at the front, or one of two further back
    g_repeats_zzzzzy++;
    enum : uint32_t { CARS_MANY = 0xc4, RIDE = 0x38, RIDE_KIND = 0x12f5544, TRAIN = 0x50, CAR = 0x54, PLACE = 0x58, PLACES = 3, LEFT = 0x30, ENTERED = 0x14 };
    uint8_t *const owner = self - 4;
    in(self, CAR) = 0;
    void *const train = of<void *>(0x4ce0e0, owner);
    if (!train) return;
    int32_t place = in<int32_t>(self, PLACE), found = -1;
    const auto is_right = [&place](void *car) {
        const auto rows = [car] { return of<int32_t>(0x50e6d0, car); };
        if (!place) return rows() == 1 || rows() >= 3;
        return place > 0 && place <= 2 && rows() >= 2;
    };
    while (found == -1) {
        if (++place >= (int32_t)PLACES) place = 0;
        for (int32_t i = 0; i < in<int32_t>(train, CARS_MANY) && found == -1; i++)
            if (is_right(tell<void *>(0x561240, train, i))) found = i;
    }
    if (in<int32_t>(self, CAR) != found) {
        const auto is_there = [owner] { return of<uint8_t>(0x4cdf90, owner); };
        const auto its_train = [&]() -> void * { return is_there() ? tell<void *>(0x5a7300, other<RIDE_KIND>(owner, RIDE), in(self, TRAIN)) : nullptr; };
        const auto its_car = [&]() -> void * {
            if (!is_there()) return nullptr;
            void *const one = its_train();
            return tell<void *>(0x561240, one, in(self, CAR));
        };
        ask(its_car(), LEFT, -1, 0u);
    }
    in<int32_t>(self, CAR) = found;
    in<int32_t>(self, PLACE) = place;
    ask(self, ENTERED);
    of(0x503860, self);
}

// ---- 0x934360 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct MeshRow { uint32_t unknown; float (*corners)[4]; uint32_t unknown8[2]; uint16_t *numbers; uint32_t unknown14; uint32_t (*places)[2]; uint32_t unknown1C; uint32_t *colours; uint32_t unknown24, reference[5], unknown3C; };
struct MeshRows { MeshRow *all; int32_t room, many, corners, numbers; };
void __thiscall mesh_added(uint8_t *self, MeshRows *to, void *whose) {
    g_repeats_zzzzzy++;
    struct Mesh { int32_t corners_many; uint32_t (*corners)[4]; uint32_t unknown8; int32_t numbers_many; const uint16_t *numbers; uint32_t unknown14; uint32_t (*places)[2]; uint32_t unknown1C; const uint32_t *colours; };
    static_assert(sizeof(MeshRow) == 0x40 && offsetof(MeshRow, reference) == 0x28 && offsetof(Mesh, colours) == 0x20);
    enum : uint32_t { MESH = 0x20 };
    if (to->many >= to->room) tell(0x933450, to, to->many + 16);
    MeshRow &row = to->all[to->many];
    const auto mesh = [self]() -> const Mesh & { return *in<const Mesh *>(self, MESH); };
    const int32_t corners = mesh().corners_many, numbers = mesh().numbers_many;
    tell(0x92e7f0, &row, corners, numbers, 0x80u);
    forget((uint8_t *)row.reference);
    refer((uint8_t *)row.reference, of<uint8_t *>(0x805700, whose));
    for (int32_t i = 0; i < mesh().corners_many; i++) {
        memcpy(row.corners[i], mesh().corners[i], 0xc);
        memcpy(row.places[i], mesh().places[i], 8);
        row.colours[i] = mesh().colours[i];
    }
    for (int32_t i = 0; i < mesh().numbers_many; i++) row.numbers[i] = mesh().numbers[i];
    to->corners += corners;
    to->numbers += numbers;
    to->many++;
}

// ---- 0xa3e3e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall picture_shown(uint8_t *self, uint32_t where) {   // with a colour for each of its corners, or one for all
    g_repeats_zzzzzy++;
    enum : uint32_t { IS_SHOWN = 0xc, LOOK = 0x10, COLOURS = 0x20, SIZE = 0x24, PICTURE = 0x28, ONE_COLOUR = 0x20, WHERE = 0x44, CORNERS = 0x48 };
    if (!self[IS_SHOWN] || !in(self, LOOK)) return nullptr;
    uint8_t *const made = (uint8_t *)made_new(0x78, 0xa402b0, in(self, PICTURE));
    in(made, WHERE) = where;
    uint32_t *to = &in(made, CORNERS);
    const uint8_t *const all = in<const uint8_t *>(self, COLOURS), *const one = in<const uint8_t *>(self, LOOK) + ONE_COLOUR;
    for (uint32_t corner = 0; corner < 4; corner++)
        for (uint32_t part = 0; part < 3; part++) *to++ = all ? all[part * 4 + corner] : one[part];
    tell(0xa40300, made, in(self, SIZE));
    return made;
}

// ---- 0x4f8830 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall track_button(uint8_t *self, void *button) {   // what each of the buttons of the track's window does
    g_repeats_zzzzzy++;
    enum : uint32_t { BUTTONS = 0x748, MANY = 0x20, IS_ASKING = 0x614, KIND = 0x144, IS_AUTO = 0x5f0 };
    enum Which : uint32_t { TURNS = 0, SLOPES = 7, AUTO = 0xe, SPECIALS = 0x15, NO_ASKING = 0x1d, ANSWER, NO_ASKING_EITHER, NONE };
    if (!button) return;
    uint32_t which = 0;
    while (which < MANY && in<void *>(self, BUTTONS + which * 4) != button) which++;
    if (in(self, IS_ASKING) && which != NO_ASKING && which != NO_ASKING_EITHER) {
        tell(0x4f6200, self, 0u);
        if (which == ANSWER) return;
    }
    static const struct { uint32_t which, what; } DEEDS[] = {{0xf, 0x4f67c0}, {0x10, 0x4f6810}, {0x11, 0x4f6860}, {0x12, 0x4f68b0}, {0x13, 0x4f6900}, {0x14, 0x4f52a0}, {ANSWER, 0x4f6940}, {NO_ASKING, 0x4f6c10}, {NO_ASKING_EITHER, 0x4f3cb0}};
    if (which < SLOPES) tell(0x4f65f0, self, which - TURNS);
    else if (which < AUTO) tell(0x4f6670, self, which - SLOPES);
    else if (which >= SPECIALS && which < NO_ASKING) tell(0x4f66f0, self, which - SPECIALS);
    else if (which == AUTO) {
        const uint32_t kind = in(self, KIND);
        if (kind != 1 && kind != 3 && kind != 4) return;
        in(self, IS_AUTO) = !in(self, IS_AUTO);
        tell(0x4f1740, self, 8u);
        tell(0x4f5530, self, 0u, 1u, 0u, 0u);
    } else
        for (const auto &one : DEEDS)
            if (one.which == which) of(one.what, self);
}

// ---- 0xb46ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall listener_ended(uint8_t *self) {
    g_repeats_zzzzzy++;
    enum : uint32_t { TO = 0x40, KIND = 0x13ce94c, SECOND = 0x5c, PLACES = 0x7c, THIRD = 0x84 };
    in(self, 0) = 0xf99bb8, in(self, 4) = 0xf99bb4;
    if (other<KIND>(self, TO)) of(0xb33390, other<KIND>(self, TO));
    of(0xb45700, self + SECOND);
    reference_gone(self, THIRD);
    if (void *const places = in<void *>(self, PLACES)) {
        array_ended(places, 0x1c, 0xb367a0);
        in(self, PLACES) = 0;
    }
    reference_gone(self, SECOND);
    reference_gone(self, TO);
    of(0x800940, self);
}

// ---- 0xc4f0e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Program { uint32_t table, unknown[8]; uint32_t size; const uint8_t *all; uint16_t first, second; };
Program *__thiscall program_found(uint8_t *self, uint32_t what) {   // or made; those that are the same are kept once
    g_repeats_zzzzzy++;
    enum : uint32_t { MAKER = 8, MADE = 0x20, LIST = 0x6c, FOUND = 0xac };
    struct List { uint32_t many, unknown[2]; Program **all; } &list = in<List>(self, LIST);
    static_assert(offsetof(Program, size) == 0x24 && sizeof(Program) == 0x30);
    if (const uint16_t *const known = tell<const uint16_t *>(0xc477d0, self + FOUND, what)) return list.all[*known];
    uint32_t number = 0, how = 0;
    if (void *const its = ask<void *>(in<void *>(self, MAKER), MADE, what, &how)) {
        Program *made = (Program *)made_new(sizeof(Program), 0xc4ea20, self, its, what, how);
        const uint32_t many = list.many;
        for (number = 1; number < many; number++) {
            const Program *const one = list.all[number];
            if (!tell<uint8_t>(0xc46ce0, made, one) || made->first != one->first || made->second != one->second || made->size != one->size || memcmp(made->all, one->all, made->size)) continue;
            deleted(made);
            made = list.all[number];
            break;
        }
        if (number == list.many) {
            tell(0xc48db0, &list, list.many + 1);
            list.all[list.many] = made;
            list.many++;
        }
    }
    uint32_t kept_as = number;
    tell(0xc47660, self + FOUND, what, &kept_as);
    of(0xc484a0, self);
    of(0xc48640, self);
    return list.all[number];
}

// ---- 0xcaddf0 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall path_turned(Block *to, const Block *from) {   // each stroke the other way
    g_repeats_zzzzzy++;
    (*from)->holders++;
    Text path(*from);
    for (uint32_t i = 0; i < path.block->length; i++)
        if (own_byte((Text &&)path, i) == '/') own_byte((Text &&)path, i) = '\\';
    *to = path.shared();
    return to;
}

// ---- grids of land made higher and lower -----------------------------------------------------------------------------------------------------------------------------------
struct Side { uint32_t unknown, what, unknown8, whose, unknown10, how; };   // (two for each square)
static_assert(sizeof(Side) == 0x18);
enum Grid : uint32_t { WIDE = 0x58, HIGH, SIDES = 0x5c, WHOSE = 0x60 };
Side *sides_for(uint8_t *self, uint8_t high) { return ((Side * (__fastcall *)(uint8_t, uint8_t))0x93d870)(self[WIDE], high); }
void row_kept(uint8_t *self, Side *all, uint32_t z, uint32_t to_z) {
    for (uint32_t x = 0; x < self[WIDE]; x++)
        for (uint32_t k = 0; k < 2; k++) {
            Side &from = in<Side *>(self, SIDES)[(z * self[WIDE] + x) * 2 + k], &to = all[(to_z * self[WIDE] + x) * 2 + k];
            to.how = from.how;
            if (from.what) {
                tell(0x93cd30, &to, from.what);
                of(0x93cbe0, &from);
            }
            to.whose = in(self, WHOSE);
        }
}
void sides_now(uint8_t *self, Side *all, uint8_t high) {
    if (Side *const before = in<Side *>(self, SIDES)) array_ended(before, sizeof(Side), 0x93cd20);
    in<Side *>(self, SIDES) = all;
    self[HIGH] = high;
    of(0x93d990, self);
    of(0x94ad30, self);
}

// ---- 0x94c610 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall grid_raised(uint8_t *self, int32_t by) {   // with empty rows before the others
    g_repeats_zzzzzy++;
    enum : int32_t { MOST = 0xfe };
    if (by <= 0 || self[HIGH] + by > MOST) return 0;
    Side *const all = sides_for(self, (uint8_t)(self[HIGH] + by));
    for (uint32_t z = 0; z < self[HIGH]; z++) row_kept(self, all, z, z + by);
    sides_now(self, all, (uint8_t)(self[HIGH] + by));
    return 1;
}

// ---- 0x94c160 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall grid_lowered(uint8_t *self, int32_t by) {   // without its last rows
    g_repeats_zzzzzy++;
    if (by <= 0 || by >= self[HIGH]) return 0;
    tell(0x93d7b0, self, 0u, (uint32_t)(uint8_t)(self[HIGH] - by), (uint32_t)(uint8_t)(self[WIDE] - 1), (uint32_t)(uint8_t)(self[HIGH] - 1));
    Side *const all = sides_for(self, (uint8_t)(self[HIGH] - by));
    for (int32_t z = 0; z < self[HIGH] - by; z = (uint8_t)(z + 1)) row_kept(self, all, z, z);
    sides_now(self, all, (uint8_t)(self[HIGH] - by));
    return 1;
}

// ---- 0xc4c320 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Names { Block *all; uint8_t *flags; uint32_t many; };
Names *__thiscall names_begun(Names *self, const char *const *names, const uint32_t *flags, uint32_t many) {
    g_repeats_zzzzzy++;
    self->all = nullptr;
    self->flags = nullptr;
    self->many = many;
    if (names) {
        self->all = (Block *)array_of(many, sizeof(Block), 0x448170, 0x403de0);
        for (uint32_t i = 0; i < many; i++) {
            Block &own = self->all[i];
            const char *const name = names[i];
            let_go(own);
            own = name ? made_by(0xbcfb10, name) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1);
        }
    }
    if (flags) {
        self->flags = (uint8_t *)room_for_many(many);
        for (uint32_t i = 0; i < many; i++) self->flags[i] = (uint8_t)flags[i];
    }
    return self;
}

// ---- 0xc49180 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Inputs { uint8_t (*all)[4]; Block *names; uint32_t many; };
Inputs *__thiscall inputs_begun(Inputs *self, const Block *names, const uint32_t *kinds, const uint32_t *places, const uint32_t *rooms, uint32_t many) {
    g_repeats_zzzzzy++;
    self->names = nullptr;
    self->many = many;
    if (names) self->names = (Block *)array_of(many, sizeof(Block), 0x448170, 0x403de0);
    self->all = (uint8_t(*)[4])room_for_many(many * 4);
    if (self->all && (int32_t)many > 0) memset(self->all, 0, many * 4);
    for (uint32_t i = 0; i < many; i++) {
        if (self->names) text_shared(self->names[i], names[i]);
        self->all[i][0] = (uint8_t)kinds[i];
        self->all[i][1] = (uint8_t)places[i];
        self->all[i][2] = (uint8_t)rooms[i];
        self->all[i][3] = 0;
    }
    return self;
}

// ---- 0xb52b70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall mover_ended(uint8_t *self) {   // what it carries put back, or let go of
    g_repeats_zzzzzy++;
    enum : uint32_t { CARRIED = 0x130, WHAT = 0x134, OBJECT = 0xc, IS_BACK = 0x148, IS_ON = 0x14a, SHOWN = 0x14c, NUMBER = 0x150, WHERE = 0x160, STATE = 0xc4, PUT_DOWN = 5 };
    if (void *const carried = in<void *>(self, CARRIED))
        if (!in(self, SHOWN)) {
            if (in<int32_t>(self, NUMBER) == -1) {
                in(carried, STATE) = PUT_DOWN;
                tell(0xb47f20, in<void *>(self, CARRIED), self + WHERE);
                in(self, CARRIED) = 0;
                reference(self, WHAT).let_go();
            } else {
                tell(0xb47f20, carried, self + WHERE);
                self[IS_BACK] = 1;
                of(0xb529b0, self);
            }
        }
    void *const carried = in<void *>(self, CARRIED);
    self[IS_ON] = 0;
    deleted(carried);
    void *const handle = in<void *>(self, WHAT + 4);
    in(self, CARRIED) = 0;
    deleted(in<void *>(handle, OBJECT));
    reference(self, WHAT).let_go();
    deleted(in<void *>(self, SHOWN));
    in(self, SHOWN) = 0;
    of(0x5f7710, self);
}

// ---- 0x88e0b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lights_dropped(uint8_t *self, void *light) {   // by all that are lit by it, on their own or in a square
    g_repeats_zzzzzy++;
    struct Lit { uint32_t flags, unknown4; uint32_t what; uint32_t unknownC[0x49]; void *light; uint32_t unknown134[7]; };
    static_assert(sizeof(Lit) == 0x150 && offsetof(Lit, light) == 0x130);
    struct Held { uint32_t unknown[5]; Lit *all; int32_t many; };
    struct Cell { Held *held[4]; uint32_t unknown[12]; };
    struct Cells { int32_t high, wide; Cell *all; };
    struct Scene { Cells **grids; int32_t grids_many; uint8_t unknown[0x2c]; Lit *all; int32_t many; } &scene = in<Scene>(self, 0x390);
    static_assert(offsetof(Scene, all) == 0x34);
    enum : uint32_t { IS_LIT = 1 << 4 };
    const auto dropped = [light](Lit &one) {
        if (!(one.flags & IS_LIT) || one.light != light) return;
        tell(0x90d380, one.light, one.what);
        one.flags &= ~IS_LIT;
    };
    for (int32_t i = 0; i < scene.many; i++) dropped(scene.all[i]);
    for (int32_t i = 0; i < scene.grids_many; i++)
        for (int32_t k = 0; k < scene.grids[i]->high * scene.grids[i]->wide; k++)
            for (uint32_t n = 0; n < 4; n++)
                if (Held *const held = scene.grids[i]->all[k].held[n])
                    for (int32_t m = 0; m < held->many; m++) dropped(held->all[m]);
}

// ---- 0x7f8d60 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall guest_dressed(uint8_t *self) {   // each part it has none of, by its look; some by another part's
    g_repeats_zzzzzy++;
    enum : uint32_t { LOOKS = 0x130abd8, LOOK = 0x121, PARTS = 0x124, PARTS_MANY = 5, SIZE = 0x14, OBJECT = 0xc, LUCK = 0x5b4, HIGH = 0x5b8, CHILD = 0x5bc, OWN_HIGH = 0x41c, IS_NEW = 0xc1, IS_CHANGED = 0xc2 };
    static const int32_t INSTEAD[PARTS_MANY] = {-1, 3, 4, 1, 2};
    struct Look { uint32_t unknown[3]; int32_t many; const uint32_t *names; };
    if (const Look *const look = tell<const Look *>(0x7fa730, at<void *>(LOOKS), (uint32_t)self[LOOK])) {
        void *const shelf = called<void *>(0x741e60);
        const auto found = [=](int32_t i) { return tell<void *>(0x7bbde0, shelf, i < look->many ? look->names[i] : 0u); };
        for (uint32_t i = 0; i < PARTS_MANY; i++) {
            uint8_t *const part = self + PARTS + i * SIZE;
            if (in(in<void *>(part, 4), OBJECT)) continue;
            void *its = found(i);
            if (!its) its = found(INSTEAD[i]);
            if (!its) continue;
            forget(part);
            refer(part, of<uint8_t *>(0x805700, its));
        }
    }
    if (in<int32_t>(self, LUCK) < 0) in<int32_t>(self, LUCK) = called<int32_t>(0x4751e0) % 2;
    of(0x762a10, self);
    if (void *const child = in<void *>(self, CHILD)) {
        if (of<int32_t>(0x6f1010, child) > 0) in<float>(self, HIGH) = ((float(__fastcall *)(void *))0x6f13c0)(in<void *>(self, CHILD));
        else in(self, HIGH) = in(self, OWN_HIGH);
    }
    self[IS_NEW] = 0;
    self[IS_CHANGED] = 0;
}

// ---- 0x5a7740 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall car_described(Block *to, void *car) {   // by the game's own text for it, or by its name as it is
    g_repeats_zzzzzy++;
    enum : uint32_t { NAME = 4, TEXTS = 0x1303cfc, WORDS = 2 };
    const char *const name = in<const char *>(car, NAME);
    if (!name) {
        *to = wide_text("<car description undefined>");
        return to;
    }
    uint32_t found[7];
    tell(0x4040f0, found, name, (uint32_t)TEXTS, 1u);
    bool is_found;
    {
        const Text none(no_wide_text());
        is_found = tell<uint8_t>(0xbd1420, found, 0u);
    }
    *to = is_found ? wide_or_none((const uint16_t *)(uintptr_t)found[WORDS]) : wide_text(name);
    of(0xbd1880, found);
    return to;
}

// ---- 0x8ea430 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shape_listed(uint8_t *self, int32_t which) {   // in one of two lists, by its kind; each shape keeps its place there
    g_repeats_zzzzzy++;
    enum : uint32_t { SHAPES = 0x118, MORE = 20 };
    struct Shape { uint8_t unknown, is_soft; uint8_t unknown2[0xa2]; uint32_t is_hard; int32_t place; uint8_t unknownAC[0x84]; };
    static_assert(sizeof(Shape) == 0x130 && offsetof(Shape, place) == 0xa8);
    struct Lists { int32_t unknown[2], hard_many, hard_room, *hard, soft_many, soft_room, *soft, *soft_state; } &lists = *(Lists *)self;
    Shape &shape = in<Shape *>(called<void *>(0x8ea330), SHAPES)[which];
    const auto roomier = [](int32_t many) { return many ? many + (int32_t)MORE : (int32_t)MORE; };
    const auto copied = [](int32_t *to, const int32_t *from, const int32_t &many) {
        for (int32_t i = 0; i < many; i++) to[i] = from[i];
    };
    if (shape.is_soft) {
        if (lists.soft_many >= lists.soft_room) {
            const int32_t room = roomier(lists.soft_many);
            int32_t *const before = lists.soft, *const state_before = lists.soft_state;
            lists.soft = (int32_t *)room_for_many(room * 4);
            lists.soft_state = (int32_t *)room_for_many(room * 4);   // (what was there is not kept)
            copied(lists.soft, before, lists.soft_many);
            freed(before);
            freed(state_before);
            lists.soft_room = room;
        }
        lists.soft[lists.soft_many] = which;
        shape.is_hard = 0;
        shape.place = lists.soft_many++;
        return;
    }
    if (lists.hard_many >= lists.hard_room) {
        const int32_t room = roomier(lists.hard_many);
        int32_t *const before = lists.hard;
        lists.hard = (int32_t *)room_for_many(room * 4);
        copied(lists.hard, before, lists.hard_many);
        freed(before);
        lists.hard_room = room;
    }
    lists.hard[lists.hard_many] = which;
    shape.is_hard = 1;
    shape.place = lists.hard_many++;
}

// ---- 0x891df0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall materials_chosen(uint8_t *self, int32_t which) {   // for each part of a model, those of the look it has
    g_repeats_zzzzzy++;
    enum : uint32_t { MODELS = 0x14, OWN_LOOK = 1 << 3, LIBRARY = 0x10ffa14, LOOKS = 8, LOOK_SIZE = 0x70, LOOK_ALL = 0x60 };
    enum Kind : uint32_t { PLAIN = 0, MOVED = 3 };
    enum : int32_t { FIRST_WITH_OWN = 0x1000000 };
    struct Part { uint32_t kind, unknown4; uint8_t *mesh; uint32_t unknownC[2]; uint8_t *moved; };
    struct Parts { uint32_t unknown[5]; int32_t many; Part **all; };
    struct Model { uint32_t flags, unknown4; uint8_t *whose; const Parts *parts; uint32_t unknown10[0x18]; uint32_t looks[12]; uint32_t *materials[0x2c]; };
    static_assert(offsetof(Model, looks) == 0x70 && offsetof(Model, materials) == 0xa0 && sizeof(Model) == 0x150);
    struct Material { uint32_t unknown[2], its, unknownC; };
    Model &model = in<Model *>(self, MODELS)[which];
    const auto look_of = [](uint32_t number, int32_t i) { return in<const Material *>(in<uint8_t *>(called<void *>(0xce7cc0), LOOKS) + number * LOOK_SIZE, LOOK_ALL)[i].its; };
    const auto has_own = [&model](const uint8_t *mesh, int32_t i) {
        if (in(in<void *const *>((void *)mesh, 0x28)[i], 0xc) != 2 || !(model.flags & OWN_LOOK)) return false;
        void *const its = in<void *>(model.whose, 0xc);
        return (int32_t)(in(its, 0) & 0xff000000) >= FIRST_WITH_OWN && in(its, 0x34);
    };
    for (int32_t k = 0; k < model.parts->many; k++) {
        const Part &part = *model.parts->all[k];
        if (part.kind == PLAIN) {
            const int32_t many = in<int32_t>(part.mesh, 0x24);
            for (int32_t i = 0; i < many; i++)
                if (!has_own(part.mesh, i)) model.materials[k][i] = look_of(model.looks[k], i);
        } else if (part.kind == MOVED) {
            const int32_t many = in<int32_t>(part.moved, 0x44);
            const uint32_t number = tell(0x40c3a0, at<void *>(LIBRARY), model.looks[k]);
            for (int32_t i = 0; i < many; i++) model.materials[k][i] = look_of(number, i);
        }
    }
}

// ---- 0xc042a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Screen { int32_t wide, high; uint32_t rate, format, unknown10, unknown14; uint8_t is_whole; };
void __thiscall screen_nearest(uint8_t *self, const Screen *wanted, Screen *to, uint32_t which) {   // of those that the card can show; the one wanted when it can
    g_repeats_zzzzzy++;
    enum : uint32_t { CARDS = 4, HOW_MANY = 0x18, MODE = 0x1c };
    enum Format : uint32_t { FULL = 20, FULL_CLEAR, FULL_PLAIN, SMALL_CLEAR = 25, SMALL = 24 };
    struct Mode { int32_t wide, high; uint32_t rate, format; };
    const uint32_t formats[] = {wanted->format, 2, 3, 8, 5, 4};
    uint32_t format = 0;
    int32_t many = 0;
    for (const uint32_t one : formats) {
        format = of(0xbd3c60, (void *)(uintptr_t)one);
        if (format == FULL || format == FULL_CLEAR) format = FULL_PLAIN;
        else if (format == SMALL_CLEAR) format = SMALL;
        many = com<int32_t>(in<void *>(self, CARDS), HOW_MANY, which, format);
        if (many > 0) break;
    }
    if (many <= 0) {
        memset(to, 0, 0x14);
        to->is_whole = 1;
        return;
    }
    uint32_t best = ~0u;
    for (int32_t i = 0; i < many; i++) {
        Mode mode;
        com(in<void *>(self, CARDS), MODE, which, format, i, &mode);
        if (mode.wide == wanted->wide && mode.high == wanted->high) {
            memcpy(to, wanted, 0x18);
            to->is_whole = wanted->is_whole;
            return;
        }
        const auto apart = [](int32_t a, int32_t b) { return a < b ? b - a : a - b; };
        const uint32_t far_off = (uint32_t)apart(wanted->high, mode.high) * (uint32_t)apart(wanted->wide, mode.wide);
        if (far_off >= best) continue;
        to->wide = mode.wide, to->high = mode.high, to->rate = mode.rate;
        to->format = of(0xbd3dc0, (void *)(uintptr_t)mode.format);
        to->unknown10 = 0;
        to->is_whole = 1;
        best = far_off;
    }
}

// ---- 0x929420 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall fence_drawn_to(uint8_t *self, uint8_t *from, uint8_t *to, const float *from_place, const float *to_place, uint8_t is_new) {   // or why it cannot be
    g_repeats_zzzzzy++;
    enum : uint32_t { FLAGS = 0x68, IS_NEW = 0x20, IS_NONE = 2, WHY = 0x318, FIRST = 0x328, SECOND = 0x32c, NUMBER = 0x330, LOOK = 0x30, PLACE = 0x10, ITS_LOOK = 0x24, SHOWN = 0x20 };
    enum Why : uint32_t { SAME_POST = 2, TOO_LOW = 6, NO_POST = 0xd };
    enum : uint32_t { TOLD = 0x12f56d4, TOLD_KIND = 0x133a170 };
    const auto flags = [self]() -> uint32_t & { return in(self, FLAGS); };
    flags() = is_new ? flags() | IS_NEW : flags() & ~IS_NEW;
    if (!from || !to) {
        void *const object = at<void *>(TOLD);
        if (void *const told = object ? part_in(object, TOLD_KIND) : nullptr) tell(0x923f60, told, (uint32_t)NO_POST, 0u);
        in(self, WHY) = NO_POST;
        flags() |= IS_NONE;
        return;
    }
    if (from == to) {
        tell(0x925dd0, self, (uint32_t)SAME_POST, 0u, 0u);
        return;
    }
    if ((Exact)from_place[1] - to_place[1] < 7.999f) {
        tell(0x925dd0, self, (uint32_t)TOO_LOW, 0u, 0u);
        return;
    }
    flags() &= ~IS_NONE;
    const auto end = [self](uint32_t which) { return in<uint8_t *>(self, which); };
    memcpy(end(FIRST) + PLACE, from_place, 0xc);
    memcpy(end(SECOND) + PLACE, to_place, 0xc);
    in(end(FIRST), ITS_LOOK) = in(from, LOOK);
    in(end(SECOND), ITS_LOOK) = in(to, LOOK);
    static const uint32_t ENDS[] = {FIRST, SECOND};
    for (const uint32_t one : ENDS) {
        void *const shown = in<void *>(end(one), SHOWN);
        in(shown, 8) = in(shown, 0x14) = 0;
    }
    tell(0x927630, self, from_place, 1u);
    tell(0x927630, self, to_place, 2u);
    in<int32_t>(self, NUMBER) = -1;
}

// ---- 0x500250 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall cars_marked(uint8_t *self, int32_t many) {   // where each is, by the piece it is on or by what kind it is
    g_repeats_zzzzzy++;
    enum : uint32_t { CARS = 0x30, CAR = 0x130b5c8, DESIGN = 0x9c, ALONG = 0xa8, ON = 0xbc, OBJECT = 0xc, TRACK = 0x130bbec, PIECE = 0x12f5608, KIND = 0x48, KINDS = 45 };
    enum What : uint8_t { AS_FIRST, AS_SECOND, NOT };
    const auto what_of = [](uint32_t kind) { return kind < 3 ? AS_FIRST : kind < 12 || (kind >= 30 && kind < 38) || kind == KINDS - 1 ? AS_SECOND : NOT; };
    for (int32_t i = 0; i < many; i++) {
        void *const object = in<void *>(self, CARS + i * 4);
        uint8_t *const car = object ? part_in(object, CAR) : nullptr;
        if (!car) continue;
        int32_t x, z;
        tell(0x8386a0, in<void *>(car, DESIGN), &x, &z);
        x += in<int32_t>(car, ALONG), z += in<int32_t>(car, ALONG);
        void *const on = in<void *>(in<void *>(car, ON), OBJECT);
        void *const track = on ? part_in(on, TRACK) : nullptr;
        void *const piece = track ? part_in(track, PIECE) : nullptr;
        if (piece) {
            tell(0x4ffe20, self, piece, x, z);
            continue;
        }
        const uint32_t kind = in(in<void *>(car, DESIGN), KIND);
        if (kind >= KINDS) continue;
        const What what = what_of(kind);
        if (what != NOT) tell(what == AS_FIRST ? 0x5000e0 : 0x500160, self, car, x, z);
    }
}

// ---- 0xcd65a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall draws_listed(uint8_t *self) {   // how much each kind of drawing took, then all of them
    g_repeats_zzzzzy++;
    enum : uint32_t { ALL = 0x140013c, FIRST_LINE = 0x10, TOTAL = 0xfc3500, LINE = 0xfc3508 };
    struct Drawn { int32_t shapes, batches, changes, textures, least, most; const char *name; };
    if (!at(ALL)) return;
    const auto less = [](int32_t a, int32_t b) { return a > b ? b : a; };
    const auto said = [self](uint32_t line, const char *name, const Drawn &its) {
        ((void(__cdecl *)(void *, uint32_t, uint32_t, const char *, const char *, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t))0xc092e0)(self, line, 1, (const char *)LINE, name, its.shapes, its.batches, its.changes, its.textures, its.least, its.most);
    };
    Drawn all = {0, 0, 0, 0, 0x7fffffff, 0, (const char *)TOTAL};
    uint32_t line = FIRST_LINE;
    for (const Node *node = *at<const Node *const *>(ALL); node && node->next; node = node->next) {
        const Drawn &its = *(const Drawn *)node->value;
        Drawn shown = its;
        shown.least = less(its.least, its.most);
        said(line++, its.name, shown);
        all.shapes += its.shapes, all.batches += its.batches, all.changes += its.changes, all.textures += its.textures;
        all.least = less(all.least, its.least);
        all.most = its.most > all.most ? its.most : all.most;
    }
    all.least = less(all.least, all.most);
    said(line + 1, all.name, all);
}

// ---- 0xafa2e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall flow_ended(uint8_t *self, int32_t which) {   // what flows from it moved one nearer; the last place is free then
    g_repeats_zzzzzy++;
    struct Flow { uint32_t unknown[2]; int32_t before, next; uint32_t flags; int32_t squares[4]; uint32_t unknown24; int32_t kept_as; };
    static_assert(sizeof(Flow) == 0x2c);
    struct Flows { uint32_t unknown[2]; int32_t *kept; uint32_t unknownC[2]; Flow *all; uint32_t unknown18[2]; int32_t *free, free_room, free_many, wide, high; } &flows = *(Flows *)self;
    static_assert(offsetof(Flows, high) == 0x30);
    struct Square { uint8_t x, unknown1, z, unknown3[13]; };
    enum : uint32_t { GRID = 0x28, PLACES = 0xc, IS_USED = 1, MORE = 0x100 };
    enum : int32_t { NONE = -1 };
    Flow &first = flows.all[which];
    if (first.kept_as >= 0) flows.kept[first.kept_as] = NONE;
    for (const int32_t &square : first.squares) {
        uint8_t *const grid = land_squares() + GRID;
        const int32_t number = square;
        const Square &its = in<const Square *>(grid, 0)[number];
        tell(0x8bfef0, grid, in<uint32_t *>(grid, PLACES) + (its.z << 8 | its.x), number);
    }
    if (first.before != NONE) flows.all[first.before].next = NONE;
    int32_t last = which;
    for (int32_t next = first.next; next != NONE; next = flows.all[next].next) {
        Flow &to = flows.all[last];
        const int32_t before = to.before;
        to = flows.all[next];
        if (before != NONE) flows.all[before].next = last;
        to.before = before;
        if (to.kept_as >= 0) flows.kept[to.kept_as] = last;
        last = next;
    }
    Flow &ended = flows.all[last];
    if (last >= flows.high * flows.wide) {
        if (flows.free_many + 1 >= flows.free_room) tell(0x417c20, &flows.free, flows.free_many + (int32_t)MORE);
        flows.free[flows.free_many++] = last;
    }
    ended.flags &= ~IS_USED;
    ended.next = NONE;
}

// ---- 0xb84f90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall keeper_called(uint8_t *self, void *who) {   // when the way to the animal is shorter than to the one it is going to
    g_repeats_zzzzzy++;
    enum : uint32_t { X = 0xc, Z = 0xd, PARK = 0x10, LONG = 0x14, WAY = 0x18, TO = 0x24, IS_SAME = 0x28, TURN = 0x2c, LAND = 0x34 };
    enum : uint32_t { WHERE = 0x52c, FLAGS = 0x408, IS_ILL = 2, WAITED = 0x518, HOUSE = 0x4e0, FINDER = 0x13d0038, WAY_LONG = 0xc, MOST = 0x32 };
    uint8_t *const animal = of<uint8_t *>(0x7a6670, who);
    if (!animal || in(animal, WHERE) != in(self, PARK) || !(animal[FLAGS] & IS_ILL)) return;
    const int32_t waited = in<int32_t>(animal, WAITED) + 1;
    alignas(16) float where[4];
    where[3] = FLT_MAX;
    tell(0x740390, animal, where);
    uint8_t x, z;
    tell(0x8bcc90, in<void *>(self, LAND), where[0], where[2], &x, &z);
    bool is_same = false;
    if (void *const house = in<void *>(animal, HOUSE)) {
        if (!tell<uint8_t>(0x7ae680, house, (uint32_t)self[Z], (uint32_t)self[X])) {
            const int32_t turn = in<int32_t>(self, TURN);
            in(self, TURN) = turn == -1 ? 1 : turn & 1;
            return;
        }
        is_same = true;
    }
    const uint8_t from_z = self[Z], from_x = self[X];
    in(self, TURN) = 0;
    void *finder = at<void *>(FINDER);
    if (!finder) finder = called<void *>(0xb79110);
    float costs[3] = {1, 6.5f, 1};
    ask(finder, 0x18, costs);
    ask(finder, 0x1c, 1.5f);
    ask(finder, 0xc, (uint32_t)self[Z], (uint32_t)self[X]);
    void *const way = called<void *>(0xb0e190);
    if (ask<uint8_t>(finder, 0, (uint32_t)x, (uint32_t)z, (uint32_t)MOST, way, 0u)) {
        const int32_t is_long = in<int32_t>(way, WAY_LONG) * waited;
        if (!in(self, TO) || (!self[IS_SAME] && is_same) || in<int32_t>(self, LONG) > is_long) {
            self[IS_SAME] = is_same;
            in<void *>(self, TO) = animal;
            ((void(__fastcall *)(void *, void *, uint32_t, uint32_t))0x73cb50)(way, self + WAY, from_z, from_x);
            in<int32_t>(self, LONG) = is_long;
        }
    }
    of(0xb0e0d0, way);
}

// ---- 0xe03e90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall font_kept(uint32_t name, uint32_t size, const uint32_t *looks, uint32_t how) {   // made when it is new, counted when it is not
    g_repeats_zzzzzy++;
    struct Font { uint32_t name, size, looks[3], how; void *its; uint32_t holders; };
    static_assert(sizeof(Font) == 0x20);
    enum : uint32_t { MANY = 0x141dcdc, ALL = 0x141dce4, ROOM = 0x141dce8 };
    enum : int32_t { FIRST_ROOM = 64 };
    const auto all = [] { return at<Font *>(ALL); };
    int32_t &many = at<int32_t>(MANY), place;
    if (((uint8_t(__fastcall *)(uint32_t, uint32_t, const uint32_t *, uint32_t, int32_t *))0xe03cd0)(name, size, looks, how, &place)) {
        Font &font = all()[place];
        font.holders++;
        return font.its;
    }
    if (many >= at<int32_t>(ROOM)) tell(0xe03da0, (void *)ALL, many > 0 ? many * 2 : FIRST_ROOM);
    for (int32_t i = many; i > place; i--) all()[i] = all()[i - 1];
    Font &font = all()[place];
    font.name = name, font.size = size;
    memcpy(font.looks, looks, sizeof font.looks);
    font.how = how;
    font.its = made_new(4, 0xcc1f30, name, size, looks[0], looks[1], looks[2], how);
    font.holders = 1;
    many++;
    return font.its;
}

// ---- 0x82ef60 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall model_changed(uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, float f) {   // taken out of the scene once, when anything is not as it was
    g_repeats_zzzzzy++;
    enum : uint32_t { FLAGS = 0x7c, IS_OUT = 1 << 3, A = 0xa0, B = 0xa4, C = 0xa8, D = 0xac, E = 0xb0, F = 0xb4, SCENE = 0x1310ef8 };
    bool is_changed = false;
    const auto change = [&] {
        if (!is_changed && !(in(self, FLAGS) & IS_OUT)) {
            of(0x82b350, self);
            tell(0x876740, at<void *>(SCENE), self);
            tell(0x840660, called<void *>(0x841750), self);
        }
        is_changed = true;
    };
    if (a != in(self, A) || b != in(self, B)) {
        change();
        tell(0x82b060, self, a, b);
    }
    if (c != in(self, C) || !(in<float>(self, F) == f)) {
        change();
        tell(0x82b140, self, c, f);
    }
    if (d != in(self, D)) {
        change();
        tell(0x82b220, self, d);
    }
    if (e != in(self, E)) {
        change();
        of(0x829b70, self);
        in(self, E) = e;
        of(0x829b70, self);
    }
    if (is_changed) of(0x82b5c0, self);
}

// ---- 0x838530 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pictures_sized(uint8_t *self, int32_t many) {   // those there kept, new ones without a picture and in the middle
    g_repeats_zzzzzy++;
    struct Placed { uint32_t unknown[4]; float middle[2]; uint32_t unknown18[11]; float second_middle[2]; uint32_t unknown4C[3]; };
    static_assert(sizeof(Placed) == 0x58 && offsetof(Placed, second_middle) == 0x44);
    struct List { int32_t many; Placed *all; } &list = in<List>(self, 0x34);
    if (many == list.many) return;
    Placed *const before = list.all;
    if (many <= 0) {
        if (before) {
            freed(before);
            list.all = nullptr;
        }
        list.many = 0;
        return;
    }
    list.all = (Placed *)room_for_many(many * sizeof(Placed));
    const int32_t both = many < list.many ? many : list.many;
    if (both > 0) memcpy(list.all, before, both * sizeof(Placed));
    for (int32_t i = both; i < many; i++) list.all[i] = {.middle = {0.5f, 0.5f}, .second_middle = {0.5f, 0.5f}};
    freed(before);
    list.many = many;
}

// ---- 0xb69dc0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall way_taken(uint8_t *self, const uint8_t *way) {   // a copy of it to go by, or none to be had
    g_repeats_zzzzzy++;
    enum : uint32_t { WAY = 0x17c, STEPS = 4, STEPS_MANY = 0xc, IS_NONE = 0x186, STATE = 0x158, HOW = 0x150, WHERE_X = 0x110, WHERE_Z = 0x118, WAIT = 0x180, BEGUN = 0x34 };
    struct Step { uint32_t first[3]; uint8_t x, unknownD[3]; uint8_t z, unknown11[3]; uint32_t rest[3]; uint8_t flag, unknown21[3]; uint32_t second[5], unknown38[2], third[3], unknown4C, fourth[2]; uint8_t last, unknown59[0x17]; };
    static_assert(sizeof(Step) == 0x70 && offsetof(Step, z) == 0x10 && offsetof(Step, flag) == 0x20 && offsetof(Step, third) == 0x40 && offsetof(Step, fourth) == 0x50 && offsetof(Step, last) == 0x58);
    void *const squares = land_squares();
    const auto many = [way] { return in<int32_t>((void *)way, STEPS_MANY); };
    const auto steps = [way] { return in<const Step *>((void *)way, STEPS); };
    if (many() > 0) {
        uint8_t *const own = in<uint8_t *>(self, WAY);
        tell(0xb0e0f0, own, many());
        for (int32_t i = 0; i < many(); i++) {
            Step &to = in<Step *>(own, STEPS)[i];
            const Step &from = steps()[i];
            memcpy(&to, &from, offsetof(Step, flag));
            to.flag = from.flag;
            memcpy(to.second, from.second, sizeof to.second);
            memcpy(to.third, from.third, sizeof to.third);
            memcpy(to.fourth, from.fourth, sizeof to.fourth);
            to.last = from.last;
        }
        self[IS_NONE] = 0;
        in(self, STATE) = 1;
        const Step &last = steps()[many() - 1];
        ask(self, BEGUN, (uint32_t)last.x, (uint32_t)last.z, in(self, HOW));
    } else self[IS_NONE] = 1;
    uint8_t x, z;
    tell(0x8bcc90, squares, in(self, WHERE_X), in(self, WHERE_Z), &x, &z);
    in(self, WAIT) = 6;
}

// ---- 0x80d930 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall caches_begun(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {   // the one keeper of them, in place of the last
    g_repeats_zzzzzy++;
    enum : uint32_t { BY_NAME = 0x40, ALL = 0x44, MAKER = 0x130ac54, READER = 0x130ac18, FIELDS = 0x1c, IS_KNOWN = 4, ONLY = 0x130ac4c };
    tell(0x800a80, self, maker, a, b);
    in(self, 0) = 0xf75678, in(self, 4) = 0xf75674;
    in<void *>(self, BY_NAME) = made_new(0xc, 0xbe79b0, 0x80d8a0u, 0u);
    uint32_t *const all = (uint32_t *)memory(0xc);
    if (all) all[0] = all[1] = all[2] = 0;
    in<uint32_t *>(self, ALL) = all;
    const bool is_own = !maker;
    if (is_own) maker = at<uint8_t *>(MAKER);
    if (!maker[IS_KNOWN])
        if (uint8_t *const reader = part_in(maker, READER)) {
            void *const field = made_new(0x2c, 0x8088c0, "FlexiCache", "flexicachelist", 0u, 0x40u);
            if (field) in(field, 0) = 0xf75654;
            tell(0x8087e0, reader + FIELDS, field);
        }
    if (is_own) at<uint8_t *>(MAKER)[IS_KNOWN] = 1;
    deleted(at<void *>(ONLY));
    at<uint8_t *>(ONLY) = self;
    return self;
}

// ---- 0x9769e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sprites_drawn(uint8_t *self, uint8_t *const *all, int32_t many) {   // those of one look after the other
    g_repeats_zzzzzy++;
    enum : uint32_t { SETTINGS = 0x12f018c, OPTIONS = 0x24, IS_FLAT = 2, CARD = 0x13d0db8, STATE_SET = 0xa4, PLACED = 0xb8, HOW = 5, FLAT = 2, SOLID = 3, UNMOVED = 0x10f2fa0, SCREEN = 0x1103c58, VIEW = 0x310, LOOK_NOW = 0x40 };
    enum : uint32_t { LOOK = 0x20, IS_HIDDEN = 0x1c, ITS_KIND = 0x1c };
    struct Place { uint32_t at[4]; };
    const auto card_told = [](uint32_t how) {
        if (in<uint8_t *>(at<void *>(SETTINGS), OPTIONS)[IS_FLAT]) ask(at<void *>(CARD), STATE_SET, (uint32_t)HOW, how);
    };
    card_told(FLAT);
    ask(at<void *>(CARD), PLACED, 0u, (uint32_t)UNMOVED);
    uint8_t *const squares = land_squares();
    uint32_t light[16];
    tell(0x8bdf80, squares, light);
    tell(0x4377e0, in<void *>(at<void *>(SCREEN), VIEW), 0x1cu, light);
    const uint32_t view = of(0x9fbf10, called<void *>(0x425920));
    uint32_t &look_now = in(self, LOOK_NOW);
    look_now = 0;
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const one = all[i];
        uint32_t look = in(in<void *>(one, LOOK), ITS_KIND);
        if (look != look_now) {
            const uint32_t its = look;
            tell(0x976940, self - 4, &look_now, &look, view);
            look_now = its;
        }
        if (!in(one, IS_HIDDEN)) tell(0x9686a0, in<void *>(one, LOOK), self + 0xc, self + 0x1c, in<Place>(self, 0x2c));
    }
    card_told(SOLID);
}

// ---- 0xc40280 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall chunk_read(uint8_t *self, uint32_t from, uint32_t data, int32_t number) {   // of a file read as it is needed; all that waited for it told
    g_repeats_zzzzzy++;
    enum : uint32_t { NAME = 0x24, MANY = 0x2c, WAITED = 0x44, STATE = 0x60, WAITING_MANY = 0x90, WAITING = 0x94, READ = 0x88, IS_CHECKED = 0x10f3058, TOLD = 0x14, DELETED = 0x1c };
    struct Waiting { void *who; uint32_t what; };
    struct Numbers { uint32_t unknown[2]; uint16_t many, unknownA; uint32_t unknownC; const uint16_t *all; };
    tell(0xc3c850, self, from, number);
    const int32_t waited = in<int32_t>(self, WAITED);
    if (waited != number && waited != -1 && at<uint8_t>(IS_CHECKED)) {
        Block &name = in<Block>(self, NAME);
        if (name->room <= name->length || name->bytes[name->length]) {
            tell(0xbd02b0, &name, name->length);
            name->bytes[name->length] = 0;
        }
        ((void(__cdecl *)(const char *, const char *))0xc34850)("Finalising out of sequence streamed data request in overlay '%s'", name->bytes);
    }
    in<int32_t>(self, WAITED) = -1;
    const auto waiting = [self]() -> Waiting * { return in<Waiting *>(self, WAITING); };
    if (waiting() && in(self, WAITING_MANY)) {
        for (int32_t i = 0; i < in<int32_t>(self, WAITING_MANY); i++) {
            const int32_t state = in<int32_t>(self, STATE);
            if (state <= 0 || state > 5) continue;
            if (state < 5) ask(waiting()[i].who, TOLD, data, number);
            else if (const Numbers *const its = tell<const Numbers *>(0xc3b2c0, self, waiting()[i].what, number))
                for (int32_t k = 0; k < its->many; k++) ask(waiting()[i].who, TOLD, data, (uint32_t)its->all[k]);
            if (waiting()[i].who) ask(waiting()[i].who, DELETED, 1u);
        }
        freed(waiting());
        in(self, WAITING) = 0;
    }
    tell(0xc3b9e0, self, number);
    if (number > -1 && number < in<int32_t>(self, MANY)) in<uint32_t *>(self, READ)[number >> 5] |= 1u << (number & 31);
}

// ---- 0xce7ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pool { uint32_t kind; uint8_t is_moved, unknown5[3]; int32_t its, taken, left; uint32_t unknown14[3], used; };
void __thiscall corners_placed(uint8_t *self, uint32_t which, uint32_t part) {   // in the first pool with room; the last one made larger, or a new one, when none has
    g_repeats_zzzzzy++;
    enum : uint32_t { LOOKS = 8, LOOK_SIZE = 0x70, LOOK_ALL = 0x60, CORNERS = 0x18, KINDS = 4, ALL = 0x10f4688, MOST = ALL + 12 };
    struct Material { uint8_t *mesh; uint32_t unknown; int32_t pool; uint32_t place; };
    struct Pools { uint32_t unknown[8]; Pool **all; uint32_t unknown24; int32_t many, placed, kind; uint8_t is_changed; } &pools = *(Pools *)self;
    static_assert(offsetof(Pools, is_changed) == 0x34 && offsetof(Pool, used) == 0x20);
    uint8_t *const look = in<uint8_t *>(called<void *>(0xce7cc0), LOOKS) + which * LOOK_SIZE;
    const auto material = [=]() -> Material & { return in<Material *>(look, LOOK_ALL)[part]; };
    const int32_t corners = in<int32_t>(material().mesh, CORNERS);
    const auto placed = [&](int32_t i) {
        const uint32_t place = tell(0xce7370, pools.all[i], which, part, corners);
        material().pool = i;
        material().place = place;
        pools.placed++;
        pools.is_changed = 1;
    };
    for (int32_t i = 0; i < pools.many; i++)
        if (corners <= pools.all[i]->left) return placed(i);
    const int32_t left = pools.many > 0 ? at<int32_t>(MOST) - pools.all[pools.many - 1]->taken : 0;
    if (left < corners) {
        if (pools.many > 0) tell(0xce6820, pools.all[pools.many - 1], 3u);
        tell(0xce7450, self, pools.many + 1);
        pools.kind = -1;
    }
    for (int32_t kind = pools.kind + 1; kind < (int32_t)KINDS; kind++) {
        Pool &last = *pools.all[pools.many - 1];
        if (at<int32_t>(ALL + kind * 4) - last.taken < corners) continue;
        if ((uint32_t)kind != last.kind) {
            const auto keeper = [] { return called<void *>(0xcefbb0); };
            last.kind = kind;
            if (last.its != -1) tell(0xcefc40, keeper(), last.its);
            last.its = tell<int32_t>(0xcefdd0, keeper(), last.is_moved ? last.kind + KINDS : last.kind);
            last.left = at<int32_t>(ALL + last.kind * 4) - last.taken;
            last.used = 0;
        }
        pools.kind = kind;
        break;
    }
    placed(pools.many - 1);
}

// ---- 0xb10430 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall food_made(uint32_t kind, uint32_t where) {
    g_repeats_zzzzzy++;
    static const char *const NAMES[] = {"foodmeat", "foodhay", "foodleaves"};
    Text name(wide_text(""));
    if (kind < 3) {
        let_go(name.block);
        name.block = wide_text(NAMES[kind]);
    }
    void *const room = memory(0xb0);
    return room ? tell<void *>(0xb0fd40, room, 0u, 0u, 0u, where, name.shared()) : nullptr;
}

// ---- 0xa4ad40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sure_asked(uint8_t *self) {   // whether it is to be done, over what it is about
    g_repeats_zzzzzy++;
    enum : uint32_t { OVER = 0x170, BOX = 0x190, IS_ASKED = 0x1b8, MESSAGE = 0x12fd650, TITLE = 0x1302f20, YES_OR_NO = 0xc };
    if (in(self, IS_ASKED)) of(0x6a65b0, self + BOX);
    const Text message(wide_or_none(at<const uint16_t *>(MESSAGE)));
    const Text title(wide_or_none(at<const uint16_t *>(TITLE)));
    const Block start = wide_text("");
    const Block its_title = title.shared();
    box_asks(self + BOX, message.shared(), its_title, self + OVER, (Buttons)YES_OR_NO, start);
}

// ---- 0x9b9d40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall choices_window_ended(uint8_t *self) {   // and all in its list, each of which leaves it as it ends
    g_repeats_zzzzzy++;
    enum : uint32_t { HOLDS = 0xd4, LIST = 0xd8 };
    static const uint32_t TABLES[][2] = {{0, 0xf83938}, {4, 0xf83920}, {HOLDS, 0xf83914}};
    static const uint16_t WINDOWS[] = {0x108, 0x10c, 0x118, 0x110, 0x11c, 0x114, 0x120, 0x124, 0x128, 0x12c, 0xf4, 0xf8, 0xfc, 0x100, 0x104};
    tables_set(self, TABLES);
    all_deleted(self, WINDOWS);
    in(self, HOLDS) = 0xf5099c;
    while (in<const Node *>(self, LIST)->next) deleted((void *)in<const Node *>(self, LIST)->value);
    of(0x6b0ea0, self);
}

// ---- 0xa3d4c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Unpacked { uint8_t *all; int32_t room, many; };
Unpacked *__thiscall unpacked_from(Unpacked *self, const char *path) {   // a byte many times, or many bytes as they are; the file's last word is not of them
    g_repeats_zzzzzy++;
    enum : int32_t { LAST_WORD = 4, MORE = 0x400 };
    self->all = nullptr;
    self->room = self->many = 0;
    uint32_t file[4];
    tell(0xbe5b20, file, path, 0u);
    const auto reads = [&file](void *to, int32_t size) { return tell(0xbe5020, file, to, size) != 0; };
    const auto room_made = [self](int32_t more) {
        if (self->room < self->many + more) tell(0xa3d440, self, self->room + MORE);
    };
    if (of<uint8_t>(0xbe40d0, file)) {
        const int32_t end = of<int32_t>(0xbe4030, file) - LAST_WORD;
        while (of<int32_t>(0xbe40b0, file) < end) {
            int8_t how;
            bool is_read = reads(&how, 1);
            int32_t many = 0;
            if (is_read && how < 0) {
                many = 1 - how;
                room_made(many);
                uint8_t value;
                is_read = reads(&value, 1);
                if (is_read) memset(self->all + self->many, value, many);
            } else if (is_read) {
                many = how + 1;
                room_made(many);
                is_read = reads(self->all + self->many, many);
            }
            if (!is_read) {
                self->many = 0;
                break;
            }
            self->many += many;
        }
    }
    of(0xbe5360, file);
    of(0xbe4f30, file);
    return self;
}

// ---- 0x72f480 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Fences { void **all; uint8_t unknown4[2], has_first, unknown7; uint16_t room, many; int32_t *place; };   // (the first is kept apart)
void __stdcall fences_moved(const Fences *from, Fences *to, int32_t by_x, int32_t by_z) {   // from one square's to another's
    g_repeats_zzzzzy++;
    enum : uint32_t { FENCE = 0x130638c, X = 0x88, Z = 0x89 };
    const auto moved = [=](uint8_t *fence) { fence[X] += (uint8_t)by_x, fence[Z] += (uint8_t)by_z; };
    const uint32_t many = from->many + (from->has_first ? 1 : 0);
    void *const *const all = from->has_first ? from->all : from->all + 1;
    uint32_t i = 0;
    if (many && from->has_first)
        if (uint8_t *const first = (uint8_t *)from->all[0]) {
            moved(first);
            to->all[0] = first;
            to->has_first = 1;
            i = 1;
        }
    for (; i < many; i++) {
        void *const object = all[i];
        uint8_t *const fence = object ? part_in(object, FENCE) : nullptr;
        moved(fence);
        const uint16_t place = (uint16_t)(to->many + 1), needed = (uint16_t)(place + 1);
        if (needed > to->room) {
            void **const room = (void **)room_for_many(needed * 4);
            memcpy(room, to->all, to->room * 4);
            freed(to->all);
            to->room = needed;
            to->all = room;
        }
        to->all[place] = fence;
        to->many++;
    }
    if (int32_t *const place = from->place) {
        place[3] += by_x, place[4] += by_z;
        to->place = place;
    }
}

// ---- 0x47c6e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sounds_listed(uint32_t kind, uint32_t *column, uint32_t *line, uint32_t *number) {   // each on a line of its own, then in another column
    g_repeats_zzzzzy++;
    enum : uint32_t { KINDS = 0x10edda8, KIND_SIZE = 0x18, WHOLE = 0x14, NAME = 0x44, IS_KEPT = 0x10, IS_PLAYING, LAST_LINE = 40, FIRST_LINE = 2, WIDE = 40 };
    for (const Node *node = at<const Node *>(KINDS + kind * KIND_SIZE); node && node->next; node = node->next) {
        uint8_t *const sound = (uint8_t *)node->value;
        const char *const playing = sound[IS_PLAYING] ? "PLY" : "STP", *const kept_too = sound[IS_KEPT] ? "PSY" : "PSN";
        const uint32_t its_number = *number, its_line = *line;
        *line = its_line + 1;
        ++*number;
        const char *const name = letters_of(in<Block>(sound, NAME));
        ((void(__cdecl *)(uint32_t, uint32_t, const char *, uint32_t, const char *, double, const char *, const char *))0x496c60)(its_line, *column, "Sound %d: %s [ (%.2f) %s %s ]", its_number, name, in<float>(sound, WHOLE), kept_too, playing);
        if (*(int32_t *)line < (int32_t)LAST_LINE) continue;
        *line = FIRST_LINE;
        *column += WIDE;
    }
}

// ---- 0x779b60 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Given { uint32_t words[5]; };   // (a reference, made where it is given and let go of here)
void __thiscall riders_told(uint8_t *self, uint32_t what, Given whom) {   // each of them, with one to it and one to nothing
    g_repeats_zzzzzy++;
    enum : uint32_t { MANY = 0x48, ALL = 0x60, SIZE = 0x14, RIDER = 0x130654c, TOLD = 0xe0 };
    struct Call { uint32_t what; uint8_t *handle, *nothing; };
    uint8_t *const handle = (uint8_t *)(uintptr_t)whom.words[1];
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const nothing = called<uint8_t *>(0x805750);
        in(handle, 8)++;
        Call call = {what, handle, nothing};
        uint8_t *const rider = part_of(&in(in<uint8_t *>(self, ALL), i * SIZE + 4), RIDER);
        call_in_place(in(*(void **)rider, TOLD), rider, 4 + 2 * sizeof(Given), [](uint8_t *area, void *context) {
            const Call &its = *(const Call *)context;
            const auto joined_to = [](uint8_t *reference, uint8_t *to) {
                in(reference, 0) = 0xf26ae0;
                in<uint8_t *>(reference, 0x10) = reference;
                in<uint8_t *>(reference, 4) = to;
                Node *const head = in<Node *>(to, 0x20), *const link = (Node *)(reference + 8);
                link->next = head->next;
                head->next->prev = link;
                link->prev = head;
                head->next = link;
            };
            in(area, 0) = its.what;
            joined_to(area + 4 + sizeof(Given), its.nothing);
            joined_to(area + 4, its.handle);
        }, &call);
    }
    reference_ended(whom.words);
}

// ---- 0x801ae0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Reader { uint32_t unknown; int32_t at, first, end, unknown10; uint8_t held[4]; };
int32_t number_read(Reader *reader) {
    int32_t number;
    if (reader->at < reader->first || reader->at + 4 > reader->end) tell(0x809210, reader, &number, 4u);
    else {
        number = *(const int32_t *)(reader->held + (reader->at - reader->first));
        reader->at += 4;
    }
    return number;
}
uint32_t __thiscall kind_read_by_name(uint8_t *self, Reader **reader, const char *name) {   // the others of the file passed over
    g_repeats_zzzzzy++;
    enum : uint32_t { NAME = 0x34 };
    struct Kinds { void ***all; int32_t many; } &kinds = *(Kinds *)self;
    int32_t which = 0;
    for (; which < kinds.many; which++) {
        void *const kind = *kinds.all[which];
        if (kind && !((int32_t(__cdecl *)(const char *, const char *))0xde22df)(name, in<const char *>(kind, NAME))) break;
    }
    if (which >= kinds.many) return 0;
    const int32_t many = number_read(*reader);
    for (int32_t i = 0; i < many; i++) {
        const int32_t number = number_read(*reader);
        uint32_t state[3];
        of(0x807d00, state);
        const bool is_it = number == which;
        const uint32_t result = tell(is_it ? 0x8018e0 : 0x801980, kinds.all[number], *reader, state);
        of(0x807d20, state);
        if (is_it) return result;
    }
    return 0;
}

// ---- 0x499720 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Named { uint8_t is_used, unknown1[3]; Block name; uint8_t flag, unknown9[3]; uint32_t rest[3]; };
struct NamedAll { Named *all; int32_t *free; int32_t many, room; };
void __thiscall names_room(NamedAll *self, int32_t room) {   // for more of them; those that are free listed by number
    g_repeats_zzzzzy++;
    static_assert(sizeof(Named) == 0x18);
    if (room <= self->room) return;
    Named *const before = self->all;
    int32_t *const free_before = self->free;
    self->all = (Named *)array_of(room, sizeof(Named), 0x4987a0, 0x4992a0);
    self->free = (int32_t *)room_for_many(room * 4);
    for (int32_t i = 0; i < self->room; i++) {
        Named &to = self->all[i];
        const Named &from = before[i];
        to.is_used = from.is_used;
        text_shared(to.name, from.name);
        to.flag = from.flag;
        memcpy(to.rest, from.rest, sizeof to.rest);
    }
    const int32_t many = self->room - self->many;
    for (int32_t i = 0; i < many; i++) self->free[i] = free_before[i];
    for (int32_t i = self->room; i < room; i++) self->free[many - self->room + i] = i;
    if (before) array_ended(before, sizeof(Named), 0x4992a0);
    if (free_before) freed(free_before);
    self->room = room;
}

// ---- 0xb9a520 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall squares_painted(uint8_t *self, int32_t from_x, int32_t from_z, int32_t to_x, int32_t to_z) {   // all of them but those between
    g_repeats_zzzzzy++;
    enum : uint32_t { WIDE = 0x64, HIGH = 0x68, ALL = 0x6c, LOW_COLOUR = 0x10f0a18, OTHER_COLOUR = 0x7fffb200, WATERS = 0x12f468c };
    enum Mark : uint16_t { IS_SEEN = 0x40, IS_LOW = 0x80, HAS_HEIGHT = 0x100, HAS_WATER = 0x200, IS_ASKED = 0x400 };
    struct Square { int32_t water; uint32_t unknown[5]; };
    struct Waters { uint32_t unknown[2]; int32_t wide; uint32_t unknownC; uint16_t *marks; uint32_t unknown14[7]; float *heights; };
    static_assert(offsetof(Waters, heights) == 0x30);
    const uint32_t low_colour = at(LOW_COLOUR), other_colour = OTHER_COLOUR;
    void *const painter = called<void *>(0x87c930);
    for (int32_t x = 0; x < in<int32_t>(self, WIDE); x++)
        for (int32_t z = 0; z < in<int32_t>(self, HIGH); z++) {
            const Square &square = in<const Square *>(self, ALL)[in<int32_t>(self, WIDE) * z + x];
            if (square.water < 0 || (x >= from_x && x <= to_x && z >= from_z && z <= to_z)) continue;
            Waters *waters = at<Waters *>(WATERS);
            if (!waters) waters = called<Waters *>(0x494470);
            const int32_t water = square.water;
            uint16_t &mark = waters->marks[waters->wide * z + x];
            const auto asked = [=](uint32_t what) { return tell(what, waters, x, z); };
            const auto height = [=]() -> float & { return waters->heights[waters->wide * z + x]; };
            if (!(mark & IS_ASKED)) mark |= (uint8_t)asked(0x494920) ? HAS_WATER | IS_ASKED : IS_ASKED;
            bool is_low = false;
            if ((mark & HAS_WATER) && (int32_t)asked(0x4948d0) == water) {
                if (!(mark & HAS_HEIGHT)) {
                    mark |= HAS_HEIGHT;
                    float &its = height();
                    its = ((float(__thiscall *)(void *, int32_t, int32_t))0x492ed0)(waters, x, z);
                }
                if (!(height() > 0)) {
                    if (!(mark & IS_SEEN)) mark |= (uint8_t)asked(0x492730) ? IS_LOW | IS_SEEN : IS_SEEN;
                    is_low = mark & IS_LOW;
                }
            }
            tell(0x87c460, painter, x, z, is_low ? &low_colour : &other_colour);
        }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9dc8f0[] = {0x6a, 0xff, 0x68, 0x06, 0x5b, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::ParticleWindowEnded", 0x9dc8f0, first_0x9dc8f0, (&particle_window_ended), &g_repeats_zzzzzy);
static const uint8_t first_0x4cf580[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x8b, 0xf1, 0x8d, 0x4e, 0xfc, 0x89, 0x74, 0x24, 0x08};
REWRITE("RepeatsZZZZZY::NextSeat", 0x4cf580, first_0x4cf580, (&next_seat), &g_repeats_zzzzzy);
static const uint8_t first_0x934360[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x18, 0x8b, 0x47, 0x08, 0x8b};
REWRITE("RepeatsZZZZZY::MeshAdded", 0x934360, first_0x934360, (&mesh_added), &g_repeats_zzzzzy);
static const uint8_t first_0xa3e3e0[] = {0x6a, 0xff, 0x68, 0x3b, 0xe8, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::PictureShown", 0xa3e3e0, first_0xa3e3e0, (&picture_shown), &g_repeats_zzzzzy);
static const uint8_t first_0x4f8830[] = {0x57, 0x8b, 0xf9, 0x8b, 0x4c, 0x24, 0x08, 0x85, 0xc9, 0x0f, 0x84, 0x69, 0x01, 0x00};
REWRITE("RepeatsZZZZZY::TrackButton", 0x4f8830, first_0x4f8830, (&track_button), &g_repeats_zzzzzy);
static const uint8_t first_0xb46ef0[] = {0x6a, 0xff, 0x68, 0xb7, 0x4a, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::ListenerEnded", 0xb46ef0, first_0xb46ef0, (&listener_ended), &g_repeats_zzzzzy);
static const uint8_t first_0xc4f0e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x4b, 0x1d, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::ProgramFound", 0xc4f0e0, first_0xc4f0e0, (&program_found), &g_repeats_zzzzzy);
static const uint8_t first_0xcaddf0[] = {0x6a, 0xff, 0x68, 0xa7, 0x58, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::PathTurned", 0xcaddf0, first_0xcaddf0, (&path_turned), &g_repeats_zzzzzy);
static const uint8_t first_0x94c610[] = {0x83, 0xec, 0x14, 0x53, 0x8b, 0x5c, 0x24, 0x1c, 0x85, 0xdb, 0x57, 0x8b, 0xf9, 0x0f};
REWRITE("RepeatsZZZZZY::GridRaised", 0x94c610, first_0x94c610, (&grid_raised), &g_repeats_zzzzzy);
static const uint8_t first_0x94c160[] = {0x83, 0xec, 0x10, 0x53, 0x8b, 0x5c, 0x24, 0x18, 0x85, 0xdb, 0x57, 0x8b, 0xf9, 0x0f};
REWRITE("RepeatsZZZZZY::GridLowered", 0x94c160, first_0x94c160, (&grid_lowered), &g_repeats_zzzzzy);
static const uint8_t first_0xc4c320[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x46, 0x1a, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::NamesBegun", 0xc4c320, first_0xc4c320, (&names_begun), &g_repeats_zzzzzy);
static const uint8_t first_0xc49180[] = {0x6a, 0xff, 0x68, 0x1b, 0x19, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::InputsBegun", 0xc49180, first_0xc49180, (&inputs_begun), &g_repeats_zzzzzy);
static const uint8_t first_0xb52b70[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x8f, 0x30, 0x01, 0x00, 0x00, 0x33, 0xdb};
REWRITE("RepeatsZZZZZY::MoverEnded", 0xb52b70, first_0xb52b70, (&mover_ended), &g_repeats_zzzzzy);
static const uint8_t first_0x88e0b0[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x8b, 0xd9, 0x8b, 0x83, 0xc8, 0x03, 0x00, 0x00, 0x56};
REWRITE("RepeatsZZZZZY::LightsDropped", 0x88e0b0, first_0x88e0b0, (&lights_dropped), &g_repeats_zzzzzy);
static const uint8_t first_0x7f8d60[] = {0x83, 0xec, 0x0c, 0x53, 0x57, 0x8b, 0xf9, 0x0f, 0xb6, 0x87, 0x21, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZZY::GuestDressed", 0x7f8d60, first_0x7f8d60, (&guest_dressed), &g_repeats_zzzzzy);
static const uint8_t first_0x5a7740[] = {0x6a, 0xff, 0x68, 0x7a, 0x2e, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::CarDescribed", 0x5a7740, first_0x5a7740, (&car_described), &g_repeats_zzzzzy);
static const uint8_t first_0x8ea430[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0xf2, 0xfe, 0xff, 0xff};
REWRITE("RepeatsZZZZZY::ShapeListed", 0x8ea430, first_0x8ea430, (&shape_listed), &g_repeats_zzzzzy);
static const uint8_t first_0x891df0[] = {0x83, 0xec, 0x10, 0x8b, 0x51, 0x14, 0x55, 0x8b, 0x6c, 0x24, 0x18, 0x69, 0xed, 0x50};
REWRITE("RepeatsZZZZZY::MaterialsChosen", 0x891df0, first_0x891df0, (&materials_chosen), &g_repeats_zzzzzy);
static const uint8_t first_0xc042a0[] = {0x83, 0xec, 0x28, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x38, 0x8b, 0x46, 0x0c, 0x8b};
REWRITE("RepeatsZZZZZY::ScreenNearest", 0xc042a0, first_0xc042a0, (&screen_nearest), &g_repeats_zzzzzy);
static const uint8_t first_0x929420[] = {0x8a, 0x44, 0x24, 0x14, 0x53, 0x56, 0x33, 0xdb, 0x8b, 0xf1, 0x3a, 0xc3, 0x8b, 0x46};
REWRITE("RepeatsZZZZZY::FenceDrawnTo", 0x929420, first_0x929420, (&fence_drawn_to), &g_repeats_zzzzzy);
static const uint8_t first_0x500250[] = {0x83, 0xec, 0x14, 0x8b, 0x44, 0x24, 0x18, 0x85, 0xc0, 0x89, 0x0c, 0x24, 0x0f, 0x8e};
REWRITE("RepeatsZZZZZY::CarsMarked", 0x500250, first_0x500250, (&cars_marked), &g_repeats_zzzzzy);
static const uint8_t first_0xcd65a0[] = {0x83, 0xec, 0x2c, 0xa1, 0x3c, 0x01, 0x40, 0x01, 0x89, 0x4c, 0x24, 0x14, 0x33, 0xc9};
REWRITE("RepeatsZZZZZY::DrawsListed", 0xcd65a0, first_0xcd65a0, (&draws_listed), &g_repeats_zzzzzy);
static const uint8_t first_0xafa2e0[] = {0x51, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x18, 0x6b, 0xff, 0x2c, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZY::FlowEnded", 0xafa2e0, first_0xafa2e0, (&flow_ended), &g_repeats_zzzzzy);
static const uint8_t first_0xb84f90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZY::KeeperCalled", 0xb84f90, first_0xb84f90, (&keeper_called), &g_repeats_zzzzzy);
static const uint8_t first_0xe03e90[] = {0x6a, 0xff, 0x68, 0xcb, 0x85, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::FontKept", 0xe03e90, first_0xe03e90, (&font_kept), &g_repeats_zzzzzy);
static const uint8_t first_0x82ef60[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x10, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xa0, 0x00, 0x00};
REWRITE("RepeatsZZZZZY::ModelChanged", 0x82ef60, first_0x82ef60, (&model_changed), &g_repeats_zzzzzy);
static const uint8_t first_0x838530[] = {0x83, 0xec, 0x08, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x34, 0x57, 0x8b, 0x7c, 0x24, 0x14};
REWRITE("RepeatsZZZZZY::PicturesSized", 0x838530, first_0x838530, (&pictures_sized), &g_repeats_zzzzzy);
static const uint8_t first_0xb69dc0[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x8b, 0xd9, 0xe8, 0xc4, 0x02, 0x8a, 0xff, 0x8b, 0xf0};
REWRITE("RepeatsZZZZZY::WayTaken", 0xb69dc0, first_0xb69dc0, (&way_taken), &g_repeats_zzzzzy);
static const uint8_t first_0x80d930[] = {0x6a, 0xff, 0x68, 0xee, 0xce, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::CachesBegun", 0x80d930, first_0x80d930, (&caches_begun), &g_repeats_zzzzzy);
static const uint8_t first_0x9769e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0xa1, 0x8c, 0x01, 0x2f, 0x01};
REWRITE("RepeatsZZZZZY::SpritesDrawn", 0x9769e0, first_0x9769e0, (&sprites_drawn), &g_repeats_zzzzzy);
static const uint8_t first_0xc40280[] = {0x8b, 0x44, 0x24, 0x04, 0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x18, 0x57, 0x50, 0x8b};
REWRITE("RepeatsZZZZZY::ChunkRead", 0xc40280, first_0xc40280, (&chunk_read), &g_repeats_zzzzzy);
static const uint8_t first_0xce7ef0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0xe8, 0xc2, 0xfd, 0xff, 0xff};
REWRITE("RepeatsZZZZZY::CornersPlaced", 0xce7ef0, first_0xce7ef0, (&corners_placed), &g_repeats_zzzzzy);
static const uint8_t first_0xb10430[] = {0x6a, 0xff, 0x68, 0x5f, 0x07, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::FoodMade", 0xb10430, first_0xb10430, (&food_made), &g_repeats_zzzzzy);
static const uint8_t first_0xa4ad40[] = {0x6a, 0xff, 0x68, 0x21, 0xfc, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::SureAsked", 0xa4ad40, first_0xa4ad40, (&sure_asked), &g_repeats_zzzzzy);
static const uint8_t first_0x9b9d40[] = {0x6a, 0xff, 0x68, 0x91, 0x2b, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::ChoicesWindowEnded", 0x9b9d40, first_0x9b9d40, (&choices_window_ended), &g_repeats_zzzzzy);
static const uint8_t first_0xa3d4c0[] = {0x6a, 0xff, 0x68, 0xa0, 0xe7, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::UnpackedFrom", 0xa3d4c0, first_0xa3d4c0, (&unpacked_from), &g_repeats_zzzzzy);
static const uint8_t first_0x72f480[] = {0x83, 0xec, 0x10, 0x8b, 0x54, 0x24, 0x14, 0x8a, 0x4a, 0x06, 0x84, 0xc9, 0x55, 0x8b};
REWRITE("RepeatsZZZZZY::FencesMoved", 0x72f480, first_0x72f480, (&fences_moved), &g_repeats_zzzzzy);
static const uint8_t first_0x47c6e0[] = {0x83, 0xec, 0x18, 0x8d, 0x04, 0x49, 0x8d, 0x04, 0xc5, 0xa8, 0xdd, 0x0e, 0x01, 0x89};
REWRITE("RepeatsZZZZZY::SoundsListed", 0x47c6e0, first_0x47c6e0, (&sounds_listed), &g_repeats_zzzzzy);
static const uint8_t first_0x779b60[] = {0x6a, 0xff, 0x68, 0xc8, 0x18, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::RidersTold", 0x779b60, first_0x779b60, (&riders_told), &g_repeats_zzzzzy);
static const uint8_t first_0x801ae0[] = {0x6a, 0xff, 0x68, 0x38, 0xbe, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::KindReadByName", 0x801ae0, first_0x801ae0, (&kind_read_by_name), &g_repeats_zzzzzy);
static const uint8_t first_0x499720[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xab, 0xf7, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZZY::NamesRoom", 0x499720, first_0x499720, (&names_room), &g_repeats_zzzzzy);
static const uint8_t first_0xb9a520[] = {0x83, 0xec, 0x18, 0xa1, 0x18, 0x0a, 0x0f, 0x01, 0x55, 0x56, 0x8b, 0xf1, 0x89, 0x74};
REWRITE("RepeatsZZZZZY::SquaresPainted", 0xb9a520, first_0xb9a520, (&squares_painted), &g_repeats_zzzzzy);
