// More larger ones on their own: the sheets that water is drawn of, a mesh of triangles that know their neighbours, whether one piece lies on the
// grid of another, what meets a piece of a path, the time that goes by for all, how dear a stretch of land is to walk, a thing picked in a part of
// the park (tested by tools/equiv/tests/repeats_zzzzzzzzzu.inc).
#include "built_squares.h"
#include "card_buffers.h"
#include "drawn_alike.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "water_mesh.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzu;

// ---- 0x95a700 ----
uint16_t __thiscall triangle_added(Mesh *self, uint32_t a, uint32_t b, uint32_t c) {
    g_repeats_zzzzzzzzzu++;
    enum : uint32_t { EDGE = 0x95a660 };
    const uint16_t which = (uint16_t)self->triangles_many;
    Triangle &its = self->triangles[which];
    self->triangles_many++;
    its.corner[0] = (uint16_t)a, its.corner[1] = (uint16_t)b, its.corner[2] = (uint16_t)c, its.next = its.kind = NONE, its.under = its.turned = 0;
    const auto side = [&](uint32_t from, uint32_t to) {
        const uint16_t at = tell<uint16_t>(EDGE, self, from, to);
        Edge &edge = self->edges[at];
        (edge.from == (uint16_t)from && edge.to == (uint16_t)to ? edge.left : edge.right) = which;
    };
    side(a, b), side(b, c), side(c, a);
    return which;
}

// ---- 0x95a510 ----
void __fastcall kinds_forgotten(Mesh *self) {
    g_repeats_zzzzzzzzzu++;
    for (int32_t i = 0; i < self->triangles_many; i++) self->triangles[i].under = 0, self->triangles[i].kind = NONE;
    for (int32_t i = 0; i < self->levels_many; i++) self->levels[i].first = 0;
    self->is_fresh = 1;
}

// ---- 0x95b8d0 ----
// The mesh made of its corners and triangles. Triangles in a ring after the first each know the next, and how the texture goes on from one to
// the other. (The corners are looked up as if each triangle had the first three places, as the game does it.)
void __thiscall mesh_made(Mesh *self, int32_t corners, int32_t triangles, int32_t ring, float (*places)[4], const uint16_t *which, uint32_t about, const uint32_t *before, uint32_t after, uint32_t after_too) {
    g_repeats_zzzzzzzzzu++;
    enum : uint32_t { ROOM = 0x95a150, WORDS_ROOM = 0x493860, ADDED = 0x95a700, FRESH = 0x95a510 };
    self->places = places, self->places_many = corners, self->edges_many = 0;
    tell(ROOM, &self->triangles, triangles);
    self->triangles_many = 0;
    tell(WORDS_ROOM, &self->edge_at, corners);
    tell(WORDS_ROOM, &self->kind_at, corners);
    self->about[0] = about, self->about[1] = before[0], self->about[2] = before[1], self->about[3] = after, self->about[4] = after_too;
    for (int32_t i = 0; i < corners; i++) self->edge_at.all[i] = NONE;
    for (int32_t i = 0; i < triangles; i++, which += 3) tell(ADDED, self, (uint32_t)which[0], (uint32_t)which[1], (uint32_t)which[2]);
    static const uint8_t ENDS[3][2] = {{1, 2}, {2, 0}, {0, 1}}, TURNS[3][2] = {{1, 2}, {3, 1}, {2, 3}};
    for (int32_t i = 1; i < ring; i++) {
        const int32_t then = i + 1 == ring ? 0 : i + 1;
        Triangle &mine = self->triangles[(uint16_t)i], &other = self->triangles[(uint16_t)then];
        mine.next = (uint16_t)then, other.next = (uint16_t)i;
        int32_t a = 0, b = 0;   // (a corner that both have)
        while (a < 3 && mine.corner[a] != other.corner[b])
            if (++b == 3) b = 0, a++;
        const auto is_near = [&](uint32_t my_end, uint32_t other_end) {
            const float *const one = places[ENDS[a][my_end]], *const two = places[ENDS[b][other_end]];
            const Exact x = (Exact)one[0] - two[0], z = (Exact)one[2] - two[2];
            return (x < 0 ? -x : x) < 0.01f && (z < 0 ? -z : z) < 0.01f;
        };
        uint32_t ends = 0;   // (mine and the other's, those nearest each other)
        while (ends < 3 && !is_near(ends >> 1, ends & 1)) ends++;
        mine.turned = TURNS[a][ends >> 1], other.turned = TURNS[b][ends & 1];
    }
    of(FRESH, self);
}

// A sheet of water as the card has it: in as many pieces as its corners need.
struct Sheet {
    uint32_t kind;
    float level, low, middle;
    void **pieces;
    int32_t pieces_many;
    void **squares;
    int32_t squares_many;
    void begun(uint32_t its_kind, float its_level, float its_low, float its_middle) { kind = its_kind, level = its_level, low = its_low, middle = its_middle; }
    void squares_kept(void *const *from, int32_t many) {
        void **const to = squares = (void **)room_for_many(many * sizeof(void *));
        squares_many = many;
        for (int32_t i = 0; i < many; i++) to[i] = from[i];
    }
};
void *numbers_kept(uint32_t many) { return ((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(many, 0); }
void *piece_of(void *corners, void *numbers) {
    enum : uint32_t { SHOWN = 0xbe8fe0, TRIANGLES = 3, ALL_IN_ORDER = 0x40000000 };
    return ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))SHOWN)(TRIANGLES, corners, numbers, ALL_IN_ORDER, 0, 0, 0, 0, 0, 0);
}

// ---- 0x9123e0 ----
Sheet *__thiscall sheet_made(Sheet *self, uint32_t kind, float level, float low, float middle, void *const *squares, int32_t squares_many, void *corners, const uint32_t *numbers, int32_t many) {
    g_repeats_zzzzzzzzzu++;
    self->begun(kind, level, low, middle);
    self->pieces = (void **)room_for_many(sizeof(void *)), self->pieces_many = 1;
    self->squares_kept(squares, squares_many);
    void *const held = numbers_kept(many);
    if (uint16_t *const to = card_opened<uint16_t>(held, many))
        for (int32_t i = 0; i < many; i++) to[i] = (uint16_t)numbers[i];
    card_closed(held);
    self->pieces[0] = piece_of(corners, held);
    card_dropped(held);
    return self;
}

// ---- 0x946fc0 ----
// All the water of one kind made into a sheet to be drawn: from its squares, and from the mesh where it has one.
struct WaterSquares { uint32_t unknown[12]; float level; uint32_t unknown_two[2]; uint32_t kind; };
struct Listed { WaterSquares **all; int32_t room; };
Sheet *__thiscall water_sheet(uint8_t *self, uint32_t kind) {
    g_repeats_zzzzzzzzzu++;
    enum At : uint32_t { SQUARES = 0x64, MESH = 0xb0 };
    enum : uint32_t { LIST = 0x133a2d8, LONGER = 0x926200, COUNTED = 0x90f8f0, MESH_COUNTED = 0x95b610, FILLED = 0x90fbb0, MESH_FILLED = 0x95b6b0, SMALL = 0xffff, MADE = 0x9123e0, LARGE_MADE = 0x9124d0 };
    Listed &list = at<Listed>(LIST);
    int32_t many = 0, corners_many = 0, numbers_many = 0;
    float level = 0;
    bool has_mesh = false;
    in<Between<WaterSquares>>(self, SQUARES).each([&](WaterSquares **its) {
        if ((*its)->kind != kind) return true;
        if (!many) level = (*its)->level;
        if (many >= list.room) tell(LONGER, &list, (many + 4) & ~3);
        list.all[many] = *its;
        many++;
        int32_t corners, numbers;
        tell(COUNTED, *its, &corners, &numbers);
        corners_many += corners, numbers_many += numbers;
        return true;
    });
    if (corners_many && numbers_many && in<void *>(self, MESH)) {
        int32_t corners, numbers;
        tell(MESH_COUNTED, in<void *>(self, MESH), kind, &corners, &numbers);
        corners_many += corners, numbers_many += numbers;
        has_mesh = corners || numbers;
    }
    if (corners_many <= 0 || numbers_many <= 0) return nullptr;

    void *held = nullptr, *own = nullptr, *to_corners;
    if (corners_many <= (int32_t)SMALL) {
        held = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(corners_many, 1, 0);
        to_corners = card_opened<void>(held, corners_many);
    } else to_corners = own = room_for_many(corners_many * 12);
    void *const numbers = room_for_many(numbers_many * 4);
    void *to_numbers = numbers;
    float low = level, middle = level;
    if (to_corners && to_numbers) {
        uint32_t so_far = 0;
        float its_low, its_levels;
        middle = 0;
        const auto with = [&] {
            low = its_low > low ? low : its_low;
            middle = kept((Exact)its_levels + middle);
        };
        for (int32_t i = 0; i < many; i++) {
            if (list.all[i]->kind != kind) continue;
            tell(FILLED, list.all[i], &to_corners, &to_numbers, &so_far, &its_low, &its_levels);
            with();
        }
        if (in<void *>(self, MESH) && has_mesh) {
            tell(MESH_FILLED, in<void *>(self, MESH), kind, &to_corners, &to_numbers, &so_far, &its_low, &its_levels);
            with();
        }
        middle = kept((Exact)middle / corners_many);
    }
    Sheet *made;
    if (held) {
        card_closed(held);
        void *const room = memory(sizeof(Sheet));
        made = room ? tell<Sheet *>(MADE, room, kind, level, low, middle, list.all, many, held, numbers, numbers_many) : nullptr;
        card_dropped(held);
    } else {
        void *const room = memory(sizeof(Sheet));
        made = room ? tell<Sheet *>(LARGE_MADE, room, kind, level, low, middle, list.all, many, own, numbers, corners_many, numbers_many) : nullptr;
        freed(own);
    }
    freed(numbers);
    return made;
}

// ---- 0x8fb1f0 ----
uint8_t __fastcall all_allow(uint32_t column, uint32_t row, void *was, void *is) {
    g_repeats_zzzzzzzzzu++;
    enum : uint32_t { ASKED = 0x1339fd8, ALLOWS = 4 };
    return at<Between<void>>(ASKED).each([&](void **its) { return ask<uint8_t>(*its, ALLOWS, column, row, was, is) != 0; });
}

// ---- 0xbc40a0 ----
// Whether two directions are as near to each other as the less exact of the two things allows.
uint32_t __thiscall lies_alike(void *self, const Place *one, const Place *two, void *other) {
    g_repeats_zzzzzzzzzu++;
    enum : uint32_t { STRAYS = 0xbc3f20 };
    const float others = kept(of<Exact>(STRAYS, other));
    const Exact its = of<Exact>(STRAYS, self), most = its > others ? its : (Exact)others;
    return 1.0f - most <= summed<210>((Exact)one->x * two->x, (Exact)one->y * two->y, (Exact)one->z * two->z);
}

// ---- 0xbc5580 ----
// How many squares one piece is from another, when both lie on the same grid; turned over when the other is joined from its other end.
struct Joined { uint8_t *piece; uint32_t unknown[3]; Place at; uint32_t unknown_two; Place up; uint32_t unknown_three; Place along; };
static_assert(__builtin_offsetof(Joined, along) == 0x30);
int32_t on_grid(uint8_t *strays, float its, uint32_t axis, float allowed) {
    enum : uint32_t { NEAREST = 0xbc4ff0, SIDES = 0x10f2b30, TIMES = 0x13d0a80 };
    return tell<int32_t>(NEAREST, strays, its, at<float>(SIDES + axis * 4), at<float>(TIMES + axis * 4), allowed);
}
uint8_t __thiscall squares_from(Joined *self, const Joined *other, int32_t *x, int32_t *z, int32_t *y, uint32_t how, uint8_t is_turned) {
    g_repeats_zzzzzzzzzu++;
    enum : uint32_t { ALIKE = 0xbc40a0, ALLOWED = 0xbc3eb0, KIND = 0x10, LOOKS = 0x18, NEED_NOT_FACE = 0x2000000, ONLY_NEAR = 4 };
    const auto facing = [&](const Place &way) { return is_turned ? Place{-way.x, -way.y, -way.z} : way; };
    const Place up = facing(other->up), along = facing(other->along);
    if (how == ONLY_NEAR) {
        if (!(summed<210>((Exact)up.x * self->up.x, (Exact)up.y * self->up.y, (Exact)up.z * self->up.z) >= 0.5f)) return false;
        struct { int32_t at[3]; uint8_t strays[3]; } its[2];
        const Place *const places[2] = {&self->at, &other->at};
        for (uint32_t i = 0; i < 2; i++) {
            const Place place = *places[i];
            its[i].at[0] = on_grid(&its[i].strays[0], place.x, 0, 0.1f);
            its[i].at[1] = on_grid(&its[i].strays[1], place.y, 1, 0.1f);
            its[i].at[2] = on_grid(&its[i].strays[2], place.z, 2, 0.1f);
        }
        for (uint32_t i = 0; i < 3; i++)
            if (its[0].strays[i] != its[1].strays[i]) return false;
        *x = its[0].at[0] - its[1].at[0], *z = its[0].at[2] - its[1].at[2], *y = its[0].at[1] - its[1].at[1];
        return true;
    }
    uint8_t *const piece = self->piece;
    const Place own_up = self->up;
    if (!tell<uint8_t>(ALIKE, piece, &own_up, &up, other->piece)) return false;
    if (!(in(piece, LOOKS) & NEED_NOT_FACE) && in(piece, KIND) != 0x1e && in(piece, KIND) != 0x1f) {
        const Place own_along = self->along;
        if (!tell<uint8_t>(ALIKE, piece, &own_along, &along, other->piece)) return false;
    }
    const Place off = {kept((Exact)self->at.x - other->at.x), kept((Exact)self->at.y - other->at.y), kept((Exact)self->at.z - other->at.z)};
    uint8_t strays;
    const auto side = [&](int32_t *to, float its, uint32_t axis, void *whose) {
        *to = on_grid(&strays, its, axis, kept(of<float>(ALLOWED, whose)));
        return !strays;
    };
    return side(x, off.x, 0, piece) && side(y, off.y, 1, self->piece) && side(z, off.z, 2, self->piece);
}

// ---- 0x71dce0 ----
struct Lists {   // the small things of the park, those on each square in a list of their own
    uint8_t unknown[0x54], across, unknown_two[3];
    void **all;
    uint8_t unknown_three[0x40], first[2], last[2], is_changed;
};
static_assert(__builtin_offsetof(Lists, all) == 0x58 && __builtin_offsetof(Lists, is_changed) == 0xa0);
uint32_t __thiscall any_within(Lists *self, uint8_t column, uint8_t row, uint8_t last_column, uint8_t last_row) {
    g_repeats_zzzzzzzzzu++;
    enum : uint32_t { MEASURED = 0x71c230 };
    if (self->is_changed) of(MEASURED, self);
    const auto they_meet = [&](uint32_t side, uint8_t from, uint8_t to) { return (from > self->first[side] ? from : self->first[side]) <= (to < self->last[side] ? to : self->last[side]); };
    return they_meet(0, column, last_column) && they_meet(1, row, last_row);
}

// ---- 0x72f060 ----
struct Thing { uint32_t unknown[34]; uint8_t column, row, unknown_two[2], is_gone; };
static_assert(__builtin_offsetof(Thing, is_gone) == 0x8c);
struct List { Thing **all; uint16_t unknown; uint8_t has_first, unknown_two; uint16_t unknown_three, many; };
int32_t __thiscall things_listed(const List *self, Thing ***to) {   // (the first place is for one of its own, when it has it)
    g_repeats_zzzzzzzzzu++;
    if (self->has_first) {
        *to = self->all;
        return self->many + 1;
    }
    if (self->many) *to = self->all + 1;
    return self->many;
}
int32_t things_at(const Lists *lists, uint32_t column, uint32_t row, Thing ***to) {
    enum : uint32_t { LISTED = 0x72f060 };
    void *const list = lists->all[lists->across * row + column];
    return list ? tell<int32_t>(LISTED, list, to) : 0;
}

// ---- 0x71be20 ----
// Whether anything on a square is in the way between two heights.
uint8_t __thiscall is_in_the_way(const Lists *self, float low, float high, uint32_t column, uint32_t row) {
    g_repeats_zzzzzzzzzu++;
    enum : uint32_t { KIND = 0x30, IS_LAND = 3, STANDS = 0x130638c, HOW_HIGH = 0x28, LAND_HEIGHTS = 0x8bcf80 };
    Thing **all;
    const int32_t many = things_at(self, (uint8_t)column, (uint8_t)row, &all);
    for (int32_t i = 0; i < many; i++) {
        Thing *const its = all[i];
        if (its->is_gone) continue;
        float from, to;
        void *stands = nullptr;
        bool is_land = ask(its, KIND) == IS_LAND;
        if (!is_land) {
            stands = all[i] ? part_in(all[i], STANDS) : nullptr;
            is_land = ask(stands, KIND) == IS_LAND;
        }
        if (is_land) {
            tell(LAND_HEIGHTS, grid_known(), column, row, &from, &to);
            to = kept((Exact)1.0f * 3.0f - 0.01f + to);
        } else ask(stands, HOW_HIGH, &from, &to);
        if (from <= high && to >= low) return true;
    }
    return false;
}

// ---- 0x71ef40 ----
// One of the small things of a part of the park, any of them: of all there are when they are few, else one that is come upon.
Thing *__thiscall any_of_them(Lists *self, uint32_t column, uint32_t row, uint32_t last_column, uint32_t last_row, uint8_t where_marked) {
    g_repeats_zzzzzzzzzu++;
    enum : uint32_t { UNTIL = 0x130634c, FROM = 0x1306350, WITHIN = 0x71dce0, NOT_THESE = 0x13063a0, SQUARES = 0x24, SQUARE = 0x18, MARKS = 0x12, MARKED = 2, TRIES = 99999 };
    enum : int32_t { FEW = 16 };
    if (at<int32_t>(UNTIL) - at<int32_t>(FROM) <= 0 || !tell<uint8_t>(WITHIN, self, column, row, last_column, last_row)) return nullptr;
    uint8_t *const grid = grid_known();
    const auto may_be = [&](uint32_t c, uint32_t r) { return !where_marked || in<uint8_t *>(grid, SQUARES)[(grid[ACROSS] * r + c) * SQUARE + MARKS] & MARKED; };
    const auto is_one = [](Thing *its) { return !its->is_gone && !part_in(its, NOT_THESE); };
    const uint8_t first_c = (uint8_t)column, first_r = (uint8_t)row, last_c = (uint8_t)last_column, last_r = (uint8_t)last_row;
    Thing *few[FEW];
    int32_t many = 0;
    for (uint8_t r = first_r; r <= last_r && many <= FEW; r++)
        for (uint8_t c = first_c; c <= last_c && many <= FEW; c++) {
            Thing **all = nullptr;
            const int32_t here = things_at(self, c, r, &all);
            if (!here || !may_be(c, r)) continue;
            for (int32_t i = 0; i < here && many <= FEW; i++) {
                Thing *const its = all[i];
                if (!is_one(its)) continue;
                if (many < FEW) few[many] = its;
                many++;
            }
        }
    if (!many) return nullptr;
    if (many <= FEW) return few[any() % many];
    const float across = (float)(last_c - first_c + 1), along = (float)(last_r - first_r + 1);
    for (uint32_t tries = TRIES; tries; tries--) {
        const uint8_t c = (uint8_t)(whole((Exact)luck() * across) + first_c);
        const uint8_t r = (uint8_t)(whole((Exact)luck() * along) + first_r);
        Thing **all = nullptr;
        const int32_t here = things_at(self, c, r, &all);
        if (!here) continue;
        Thing *const its = all[any() % here];
        if (may_be(its->column, its->row) && is_one(its)) return its;
    }
    return nullptr;
}

// ---- 0xa05e10 ----
// What a flat piece meets when it is put down: each of its squares on, and the pieces that are there told of it until something is in the way.
struct Turned { int32_t from, across, along, unknown; };   // (where its squares are, along one side of the park)
struct Square { uint32_t flags; int32_t low, high, unknown[2]; };
struct Below { uint32_t unknown[4]; int32_t across, unknown_two; const Square *squares; uint32_t unknown_three[11]; uint32_t kind; };
struct Put { uint32_t unknown, object[4]; };
struct Which { int32_t *all, room, many; };
struct PieceSquares {
    uint8_t unknown[0x28];
    int32_t across, column, column_across, column_along, along, row, row_across, row_along;
    const uint8_t *is_there;
    const Put *put;
    int32_t put_many, at_column, at_row;
    Which found;
    uint8_t is_over;
};
static_assert(sizeof(Put) == 0x14 && __builtin_offsetof(PieceSquares, is_there) == 0x48 && __builtin_offsetof(PieceSquares, is_over) == 0x68);
void __thiscall squares_met(PieceSquares *self, int32_t across, int32_t column, int32_t column_across, int32_t column_along, int32_t along, int32_t row, int32_t row_across, int32_t row_along, const uint8_t *is_there, const Put *put, int32_t put_many) {
    g_repeats_zzzzzzzzzu++;
    enum : uint32_t { ROOM = 0x417c20, SMALL_THINGS = 0x40a010, TOLD = 0x44cc40, SETTINGS = 0x40ea40, PIECES = 0x130b5c8, AT_SQUARE = 0x827530, IN_THE_WAY = 0x71be20, MET = 0x48c620 };
    enum Piece : uint32_t { ITS_SQUARES = 0x9c, ITS_HEIGHT = 0xc, IS_GONE = 0x131 };
    self->across = across, self->column = column, self->column_across = column_across, self->column_along = column_along;
    self->along = along, self->row = row, self->row_across = row_across, self->row_along = row_along;
    self->is_over = 0, self->is_there = is_there, self->put = put, self->put_many = put_many;
    if (put_many > self->found.room) tell(ROOM, &self->found, put_many);
    void *const small_things = called<void *>(SMALL_THINGS), *const told = called<void *>(TOLD);
    const uint8_t not_paths = called<uint8_t *>(SETTINGS)[0x14];
    for (int32_t j = 0; j < self->along && !self->is_over; j++)
        for (int32_t i = 0; i < self->across && !self->is_over; i++) {
            if (!*is_there++) continue;
            self->at_column = j * column_along + i * column_across + column;
            self->at_row = j * row_along + i * row_across + row;
            self->found.many = 0;
            for (int32_t k = 0; k < self->put_many && !self->is_over; k++) {
                void *const object = in<void *>((void *)self->put[k].object[0], 0xc);
                if (!object) continue;
                uint8_t *const piece = part_in(object, PIECES);
                if (piece[IS_GONE]) continue;
                void *const squares = piece + ITS_SQUARES;
                int32_t its_column, its_row;
                if (!tell<uint8_t>(AT_SQUARE, squares, self->at_column, self->at_row, &its_column, &its_row)) continue;
                const Below *const below = in<const Below *>(squares, 0);
                const Square &square = below->squares[below->across * its_row + its_column];
                if (!(square.flags & 1)) continue;
                self->found.all[self->found.many++] = k;
                if (not_paths && (below->kind == 4 || below->kind == 0x22)) continue;
                const Exact height = (Exact)in<int32_t>(squares, ITS_HEIGHT);
                if (tell<uint8_t>(IN_THE_WAY, small_things, kept((Exact)square.low + height), kept((Exact)square.high + height), (uint32_t)(uint8_t)self->at_column, (uint32_t)(uint8_t)self->at_row)) self->is_over = 1;
            }
            if (self->found.many && !self->is_over) tell(MET, told, self->at_column, self->at_row, self);
        }
}

// ---- 0x7c2740 ----
// A guest's picture goes on to the next when it was shown for long enough.
void __thiscall picture_goes_on(uint8_t *self, float time, uint8_t is_shown) {
    g_repeats_zzzzzzzzzu++;
    enum At : uint32_t { PICTURE = 0xb8, SHOWN_FOR = 0xbc, SPEED = 0x114 };
    enum : uint32_t { LAST_FOR = 0xfc35d8, GOES_ON = 0xa0 };
    enum : int32_t { ALL = 348 };
    const int32_t picture = in<int32_t>(self, PICTURE);
    const Exact since = (Exact)time * in<float>(self, SPEED) + in<float>(self, SHOWN_FOR);
    in<float>(self, SHOWN_FOR) = kept(since);
    const float until = at<float[ALL]>(LAST_FOR)[picture];
    if (since >= until) {
        in<float>(self, SHOWN_FOR) = kept(since - until);
        if (is_shown) in<int32_t>(self, PICTURE) = (picture + 1) % ALL;
    }
    ask(self, GOES_ON, time);
}

// ---- 0x7bae80 ----
// The time that goes by for all the guests: as fast as the park is set to, each picture shown or only some.
struct Passed { float in_all; uint32_t unknown[2]; float now; };
void __thiscall time_for_all(uint8_t *self, const Passed *time) {
    g_repeats_zzzzzzzzzu++;
    enum At : uint32_t { LOOKED_FROM = 0x14, ALL = 0x18, HOW = 0x38, HOW_BEFORE = 0x3c, SPEED = 0x40, CROWD = 0x44 };
    enum Guest : uint32_t { PICTURE = 0xb8, SHOWN_FOR = 0xbc, MARKS = 0xe0, STAYS = 0x190, GOES_ON = 0x1c };
    enum : uint32_t { TIMES = 0x1306d60, CAMERA = 0x1400160, SEES_FAR = 0x7c3d50, PASSED = 0x1307ee8, CROWD_GOES_ON = 0x7b0790, PICTURE_GOES_ON = 0x7c2740, AFTER = 0x7b9ee0, STOPPED = 1 };
    enum How : uint32_t { BY_PICTURES = 1, BY_PICTURES_ON = 2 };
    const Timed timed(TIMES);
    tell(SEES_FAR, (void *)CAMERA, kept((Exact)in<float>(in<void *>(self, LOOKED_FROM), 0x2c) * 0.75f));
    const uint32_t speed = in(self, SPEED);
    const float passed = kept((Exact)(speed == 0 ? 0.05f : speed == 2 ? 8.0f : 1.0f) * time->now);
    at<float>(PASSED) = passed;
    tell(CROWD_GOES_ON, in<void *>(self, CROWD), passed);
    Between<uint8_t> &all = in<Between<uint8_t>>(self, ALL);
    if (time->now <= 0) all.each([&](uint8_t **its) {
        in(*its, MARKS) |= STOPPED;
        const int32_t stays = in<int32_t>(*its, STAYS);
        ask(*its, GOES_ON, stays > 0 && stays <= 2 ? time->in_all : 0.0f);
        return true;
    });
    else {
        const auto pictures = [&](uint32_t are_shown) { all.each([&](uint8_t **its) { return tell(PICTURE_GOES_ON, *its, passed, are_shown), true; }); };
        switch (in(self, HOW)) {
        case BY_PICTURES:
            if (!in(self, HOW_BEFORE)) all.each([](uint8_t **its) { return in(*its, PICTURE) = in(*its, SHOWN_FOR) = 0, true; });
            pictures(0);
            break;
        case BY_PICTURES_ON: pictures(1); break;
        default: all.each([&](uint8_t **its) { return ask(*its, GOES_ON, passed), true; });
        }
        in(self, HOW_BEFORE) = in(self, HOW);
    }
    tell(AFTER, self - 4, passed);
}

// ---- 0x87c460 ----
// A square of the land kept, with what it costs.
struct Cost { int32_t column, row; uint32_t its; };
void __thiscall square_costs(uint8_t *self, int32_t column, int32_t row, const uint32_t *cost) {
    g_repeats_zzzzzzzzzu++;
    enum : uint32_t { COSTS = 0x3c, LONGER = 0x87c030 };
    struct Costs { Cost *all; int32_t room, many; };
    if (column < 0 || column >= grid_known()[ACROSS] || row < 0 || row >= grid_known()[ALONG]) return;
    Costs &costs = in<Costs>(self, COSTS);
    if (costs.many >= costs.room) tell(LONGER, &costs, costs.many > 0 ? costs.many * 2 : 0x40);
    costs.all[costs.many] = {column, row, *cost};
    costs.many++;
}

// ---- 0xb9a210 ----
// What each square of a stretch of land costs an animal: little where it lives or where its like do, when it may stand there.
void __thiscall stretch_costs(uint8_t *self, int32_t first_column, int32_t first_row, int32_t last_column, int32_t last_row) {
    g_repeats_zzzzzzzzzu++;
    enum At : uint32_t { MANY_ACROSS = 0x64, KINDS = 0x6c, AREAS = 0x74, LIVES_IN = 0xac, LIKES = 0xb4, AREA = 0xb8, AREA_IS = 8, KIND_SIZE = 0x18 };
    enum : uint32_t { COSTS = 0x87c930, AT_MOST = 0x50, OWN = 0x10f0a14, LIKE_OWN = 0x10f0a18, NEVER = 0x7fffb200, KEPT = 0x87c460 };
    const uint32_t own = at(OWN), other = in(called<void *>(COSTS), AT_MOST), like_own = at(LIKE_OWN), never = NEVER;
    void *const costs = called<void *>(COSTS);
    for (int32_t column = first_column; column <= last_column; column++)
        for (int32_t row = first_row; row <= last_row; row++) {
            const int32_t kind = in<int32_t>(in<uint8_t *>(self, KINDS), (in<int32_t>(self, MANY_ACROSS) * row + column) * KIND_SIZE);
            const uint32_t *cost = &other, *when_it_may = nullptr;
            if (kind == in<int32_t>(self, LIVES_IN)) when_it_may = &own;
            else if (kind >= 0) {
                const uint32_t *const its = in<const uint32_t *>(in<uint8_t *>(self, AREAS), kind * AREA + AREA_IS), *const liked = in<const uint32_t *>(self, LIKES);
                if (its[0] == liked[0] && its[1] == liked[1]) when_it_may = &like_own;
            }
            if (when_it_may) cost = BuiltSquares::it()->filled_by(kind, column, row, 0) ? when_it_may : &never;
            tell(KEPT, costs, column, row, cost);
        }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x95a700[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x55, 0x56, 0x8b, 0xf1, 0x66, 0x8b, 0x6e, 0x1c, 0x8b};
REWRITE("RepeatsZZZZZZZZZU::TriangleAdded", 0x95a700, first_0x95a700, (&triangle_added), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x95a510[] = {0x8b, 0x41, 0x1c, 0x33, 0xd2, 0x85, 0xc0, 0x7e, 0x25, 0x33, 0xc0, 0x57, 0x8d, 0x64};
REWRITE("RepeatsZZZZZZZZZU::KindsForgotten", 0x95a510, first_0x95a510, (&kinds_forgotten), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x95b8d0[] = {0x83, 0xec, 0x34, 0x8b, 0x44, 0x24, 0x44, 0x53, 0x55, 0x8b, 0x6c, 0x24, 0x44, 0x56};
REWRITE("RepeatsZZZZZZZZZU::MeshMade", 0x95b8d0, first_0x95b8d0, (&mesh_made), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x9123e0[] = {0x8b, 0x44, 0x24, 0x04, 0x8b, 0x54, 0x24, 0x0c, 0x53, 0x8b, 0xd9, 0x8b, 0x4c, 0x24};
REWRITE("RepeatsZZZZZZZZZU::SheetMade", 0x9123e0, first_0x9123e0, (&sheet_made), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x946fc0[] = {0x6a, 0xff, 0x68, 0xd6, 0xad, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZU::WaterSheet", 0x946fc0, first_0x946fc0, (&water_sheet), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x8fb1f0[] = {0x51, 0xa1, 0xdc, 0x9f, 0x33, 0x01, 0x53, 0x55, 0x89, 0x4c, 0x24, 0x08, 0x2b, 0x05};
REWRITE("RepeatsZZZZZZZZZU::AllAllow", 0x8fb1f0, first_0x8fb1f0, (&all_allow), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0xbc40a0[] = {0x8b, 0xd1, 0x8b, 0x4c, 0x24, 0x0c, 0xe8, 0x75, 0xfe, 0xff, 0xff, 0xd9, 0x5c, 0x24};
REWRITE("RepeatsZZZZZZZZZU::LiesAlike", 0xbc40a0, first_0xbc40a0, (&lies_alike), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0xbc5580[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x57, 0x8b, 0x7d};
REWRITE("RepeatsZZZZZZZZZU::SquaresFrom", 0xbc5580, first_0xbc5580, (&squares_from), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x71dce0[] = {0x8a, 0x81, 0xa0, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x74, 0x05, 0xe8, 0x41, 0xe5, 0xff};
REWRITE("RepeatsZZZZZZZZZU::AnyWithin", 0x71dce0, first_0x71dce0, (&any_within), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x72f060[] = {0x8a, 0x51, 0x06, 0x84, 0xd2, 0x0f, 0xb7, 0x41, 0x0a, 0x74, 0x0c, 0x8b, 0x09, 0x8b};
REWRITE("RepeatsZZZZZZZZZU::ThingsListed", 0x72f060, first_0x72f060, (&things_listed), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x71be20[] = {0x0f, 0xb6, 0x41, 0x54, 0x0f, 0xb6, 0x54, 0x24, 0x10, 0x8b, 0x49, 0x58, 0x0f, 0xaf};
REWRITE("RepeatsZZZZZZZZZU::IsInTheWay", 0x71be20, first_0x71be20, (&is_in_the_way), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x71ef40[] = {0x83, 0xec, 0x58, 0xa1, 0x4c, 0x63, 0x30, 0x01, 0x8b, 0x15, 0x50, 0x63, 0x30, 0x01};
REWRITE("RepeatsZZZZZZZZZU::AnyOfThem", 0x71ef40, first_0x71ef40, (&any_of_them), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0xa05e10[] = {0x8b, 0x44, 0x24, 0x04, 0x8b, 0x54, 0x24, 0x0c, 0x83, 0xec, 0x2c, 0x55, 0x56, 0x8b};
REWRITE("RepeatsZZZZZZZZZU::SquaresMet", 0xa05e10, first_0xa05e10, (&squares_met), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x7c2740[] = {0xd9, 0x44, 0x24, 0x04, 0x8b, 0x91, 0xb8, 0x00, 0x00, 0x00, 0xd8, 0x89, 0x14, 0x01};
REWRITE("RepeatsZZZZZZZZZU::PictureGoesOn", 0x7c2740, first_0x7c2740, (&picture_goes_on), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x7bae80[] = {0x6a, 0xff, 0x68, 0x78, 0x71, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZU::TimeForAll", 0x7bae80, first_0x7bae80, (&time_for_all), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0x87c460[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x85, 0xdb, 0x56, 0x8b, 0xf1, 0x0f, 0x8c, 0x96, 0x00};
REWRITE("RepeatsZZZZZZZZZU::SquareCosts", 0x87c460, first_0x87c460, (&square_costs), &g_repeats_zzzzzzzzzu);
static const uint8_t first_0xb9a210[] = {0x83, 0xec, 0x1c, 0xa1, 0x14, 0x0a, 0x0f, 0x01, 0x53, 0x8b, 0xd9, 0x57, 0x89, 0x5c};
REWRITE("RepeatsZZZZZZZZZU::StretchCosts", 0xb9a210, first_0xb9a210, (&stretch_costs), &g_repeats_zzzzzzzzzu);
