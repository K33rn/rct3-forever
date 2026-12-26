// More of the kind before: rows and columns taken from a grid, grids made larger, what is waiting shared between trains, a set of settings copied, things
// drawn from a pool of pictures, streams given to the device, walls measured, a square chosen, two pieces compared where they meet, windows ended.
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzn;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class R = uint32_t, class... A> R com(void *object, uint32_t which, A... a) { return ((R(__stdcall *)(void *, A...))in<uint32_t>(in<void *>(object, 0), which))(object, a...); }
struct Listed { Listed *next, *prev; uint8_t *thing; };
void after(Listed *place, Listed *one) {
    one->next = place->next;
    place->next->prev = one;
    one->prev = place;
    place->next = one;
}
void taken_from_its_list(Listed *one) {   // (it must be in one)
    if (!one || !one->prev || !one->next || one->next->prev != one || one->prev->next != one) return __builtin_debugtrap();
    one->next->prev = one->prev;
    one->prev->next = one->next;
    one->next = one->prev = nullptr;
}
int32_t lesser(int32_t a, int32_t b) { return a < b ? a : b; }
int32_t larger(int32_t a, int32_t b) { return a > b ? a : b; }
uint8_t *ready(uint8_t *world) {
    made_known(world);
    return world;
}

// ---- 0xa3d7a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Candidate { uint32_t unknown[2]; uint8_t *kind; uint8_t unknown2[0x24]; uint8_t is_other_way; };
uint32_t __thiscall best_kept(uint8_t *self, uint32_t, Candidate *one) {   // the one that fits best of those shown to it, the others ended; it goes on looking
    g_repeats_zzzzzn++;
    enum : uint32_t { SET = 8, SORT = 0xc, FACING = 0x10, FROM_X = 0x14, TO_X = 0x18, FROM_Z = 0x1c, TO_Z = 0x20, FLAGS = 0x24, KEPT = 0x40, ITS_SET = 0xd0, FROM = 0x90, TO = 0x50, ANY_SORT = 0x3b };
    enum : uint32_t { ITS_SORT = 0x10, ITS_FACING = 0x14, ITS_FLAGS = 0x18, IS_SO = 0x10000000, OTHER_WAY = 0x80000000, ALIKE = 2 | 8 | 0x40 };
    static_assert(offsetof(Candidate, is_other_way) == 0x30);
    const auto ended = [](Candidate *its) {
        of(0x4ee120, its);
        destroyed(its);
    };
    if (!tell<uint8_t>(0x5cfb10, self + 4 + in(in<void *>(self, 4), 4), one)) {
        if (one) ended(one);
        return 0;
    }
    const uint32_t sort = in(self, SORT);
    const auto fits = [&] {
        uint8_t *const from = (uint8_t *)one + FROM, *const to = (uint8_t *)one + TO;
        if (in(one, ITS_SET) != in(self, SET) || of(0xbc54b0, from) != in(self, FROM_X) || of(0xbc54b0, to) != in(self, TO_X) || of(0xbc54e0, from) != in(self, FROM_Z) || of(0xbc54e0, to) != in(self, TO_Z)) return false;
        uint32_t facing = in(one->kind, ITS_FACING);
        if (one->is_other_way && (facing == 1 || facing == 2)) facing = 3 - facing;
        const bool is_so = of<uint8_t>(0xa3d970, one->kind) != 0;
        const uint32_t wanted = in(self, FLAGS), its_sort = in(one->kind, ITS_SORT);
        if (is_so != ((wanted & IS_SO) != 0)) return false;
        if (its_sort != sort && (its_sort || sort != ANY_SORT)) return false;   // (one of no sort will do for any)
        if (sort && facing != in(self, FACING)) return false;
        return !((in(one->kind, ITS_FLAGS) ^ wanted) & ALIKE);
    };
    if (fits()) {
        Candidate *&kept = in<Candidate *>(self, KEPT);
        if (Candidate *const was = kept) {
            const bool was_of_sort = in(was->kind, ITS_SORT) == sort, is_of_sort = in(one->kind, ITS_SORT) == sort;
            const uint8_t way = (in(self, FLAGS) & OTHER_WAY) != 0;
            if (is_of_sort != was_of_sort ? is_of_sort : way != was->is_other_way && way == one->is_other_way) {
                ended(was);
                kept = nullptr;
            }
        }
        if (!kept) kept = one;
    }
    if (in<Candidate *>(self, KEPT) != one) ended(one);
    return 0;
}

// ---- 0x72fc30 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Cell { uint32_t *all; uint8_t x, z, unknown; uint16_t room, many; uint32_t more; };
static_assert(sizeof(Cell) == 0x10 && offsetof(Cell, room) == 8);
struct CellGrid { uint8_t wide, high; Cell **cells; };
void grid_cut(CellGrid *self, uint32_t from_x, uint32_t from_z, uint32_t wide, uint32_t high) {   // to a part of it: every cell that is left made anew, what stood on it moved
    const uint32_t bytes = wide * high * 4, old_wide = self->wide;
    Cell **const left = (Cell **)room_for_many(bytes);
    memset(left, 0, bytes);
    const auto row = [&](uint32_t z) {
        for (uint32_t x = 0; x < wide; x++) {
            Cell *const old = self->cells[(from_z + z) * old_wide + from_x + x];
            if (!old) continue;
            Cell *const made = (Cell *)memory(sizeof(Cell));
            if (made) {
                const uint16_t room = old->many + 1;
                made->all = (uint32_t *)room_for_many(room * 4u);
                made->x = x, made->z = z, made->unknown = 0, made->room = room, made->many = 0, made->more = 0;
                memset(made->all, 0, room * 4u);
            }
            left[z * wide + x] = made;
            tell(0x72f480, self, old, made, 0u - from_x, 0u - from_z);
        }
    };
    for (uint32_t z = 0; z < high; z++) row(z);
    freed(self->cells);
    self->cells = left;
}
bool can_lose(int32_t many, uint8_t of_all) { return many > 0 && many < of_all; }
void empty_part(CellGrid *self, uint32_t from_x, uint32_t from_z, uint32_t to_x, uint32_t to_z) { tell(0x72f310, self, from_x, from_z, to_x, to_z); }
bool __thiscall last_rows_lost(CellGrid *self, int32_t many) {
    g_repeats_zzzzzn++;
    if (!can_lose(many, self->high)) return false;
    empty_part(self, 0, self->high - many, self->wide - 1, self->high - 1);
    grid_cut(self, 0, 0, self->wide, self->high - many);
    self->high -= many;
    return true;
}

// ---- 0x72f610 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall first_columns_lost(CellGrid *self, int32_t many) {
    g_repeats_zzzzzn++;
    if (!can_lose(many, self->wide)) return false;
    empty_part(self, 0, 0, many - 1, self->high - 1);
    grid_cut(self, many, 0, self->wide - many, self->high);
    self->wide -= many;
    return true;
}

// ---- 0x72f820 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall last_columns_lost(CellGrid *self, int32_t many) {
    g_repeats_zzzzzn++;
    if (!can_lose(many, self->wide)) return false;
    empty_part(self, self->wide - many, 0, self->wide - 1, self->high - 1);
    grid_cut(self, 0, 0, self->wide - many, self->high);
    self->wide -= many;
    return true;
}

// ---- 0x72fa20 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall first_rows_lost(CellGrid *self, int32_t many) {
    g_repeats_zzzzzn++;
    if (!can_lose(many, self->high)) return false;
    empty_part(self, 0, 0, self->wide - 1, many - 1);
    grid_cut(self, 0, many, self->wide, self->high - many);
    self->high -= many;
    return true;
}

// ---- 0x774f30 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall trains_share(uint8_t *self, int32_t amount, uint32_t why) {   // taken from those that have the most first, so that they come to have as much as each other
    g_repeats_zzzzzn++;
    enum : uint32_t { MANY = 0x48, HAS = 0x44c, CHANGES = 0x2e8, WORKROOM = 0x1306924, WORKROOM_MANY = 0x1306928 };
    const Holders trains = members(self);
    if (trains.size() > at<int32_t>(WORKROOM_MANY)) {
        int32_t room = 1;
        while (room < trains.size()) room <<= 1;
        tell(0x417c20, &at(WORKROOM), room);
    }
    const auto has = [](int32_t i) -> int32_t & { return at<int32_t *>(WORKROOM)[i]; };
    int32_t in_all = 0;
    for (int32_t i = 0; i < trains.size(); i++) in_all += has(i) = in<int32_t>(part_of(trains[i], MEMBER), HAS);
    if (in_all < amount) return false;
    for (int32_t left = amount; left;) {
        const int32_t many = trains.size();
        int32_t most = 0, next = 0, have_most = 0;
        for (int32_t i = 0; i < many; i++) {
            if (has(i) > most) next = most, most = has(i), have_most = 1;
            else if (has(i) == most) have_most++;
        }
        int32_t each = most - next;
        if (each * have_most > left) each = (have_most + left - 1) / have_most;
        for (int32_t i = 0; i < trains.size(); i++) {
            if (has(i) != most) continue;
            const int32_t taken = lesser(left, each);
            left -= taken;
            has(i) -= taken;
        }
    }
    for (int32_t i = 0; i < trains.size(); i++) {
        uint8_t *const train = part_of(trains[i], MEMBER);
        const int32_t less = in<int32_t>(train, HAS) - has(i);
        if (!less) continue;
        tell(0x758590, train + HAS, less, why);
        in(train, CHANGES)++;
    }
    return true;
}

// ---- 0x913e10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall settings_copied(uint8_t *self, const uint8_t *from) {
    g_repeats_zzzzzn++;
    const auto same = [=](uint32_t start, uint32_t end) { memcpy(self + start, from + start, end - start); };
    const auto listed = [=](uint32_t where, uint32_t size, uint32_t make_room) {
        const int32_t many = in<const int32_t>((void *)from, where + 4);
        tell(make_room, self + where, many);
        if (many > 0) memcpy(in<void *>(self, where), in<void *>((void *)from, where), many * size);
    };
    same(4, 0x14);
    listed(0x14, 8, 0x46f560);
    listed(0x1c, 8, 0x46f560);
    same(0x24, 0x5d);
    same(0x60, 0x70);
    listed(0x70, 8, 0x9130a0);
    same(0x78, 0x7c);
    listed(0x7c, 0x14, 0x913ca0);
    same(0x84, 0x8c);
    listed(0x8c, 8, 0x46f560);
    same(0x94, 0x98);
}

// ---- 0xa7f870 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall step_goes_on(uint8_t *self, uint32_t passed) {   // of what moves: false when it is over
    g_repeats_zzzzzn++;
    enum : uint32_t { HOW = 0xb0, STEP = 0xb4, IS_CLOSED = 0xc0, OF_IS_OPEN = 0xc7, OF_SPEED = 0x228, PLACE = 0x40, FIND = 0x104, HALF = 0xf2651c };
    enum : uint32_t { LEAVES = 2, ARRIVES = 4, BOTH = 5 };
    const auto owner = [self] { return of<uint8_t *>(0x4d1840, self); };
    const auto shape = [self] { return of<uint8_t *>(0xa7eb40, self); };
    const auto goes = [=](uint32_t way) { return tell<uint8_t>(way, self, passed) != 0; };
    const auto ends = [self] {
        tell(0x4d2800, self, 2u, 0u);
        return false;
    };
    switch (in(self, HOW)) {
    case BOTH:
        switch (in(self, STEP)) {
        case 1: case 2: case 5: return goes(0xa7f3b0);
        case 3: case 4: return goes(0xa7f570);
        }
        return true;
    case ARRIVES:
        if (!owner()[OF_IS_OPEN]) return goes(0xa7f570);
        if (!goes(0xa7f3b0)) return false;
        tell(0x7cc770, owner(), 0u);
        return ends();
    case LEAVES: {
        if (owner()[OF_IS_OPEN]) return goes(0xa7f6b0);
        if (!goes(0xa7f3b0)) return false;
        if (!self[IS_CLOSED]) {
            uint32_t number = 0;
            uint8_t *const its = owner();
            if (void *const found = ask<void *>(its, FIND, 0u, shape(), &number)) {
                uint32_t place[4];
                const uint32_t there = tell(0x4bb540, shape() + PLACE, place);
                tell(0x4bf020, shape(), found, number, there);
            }
        }
        if (!self[IS_CLOSED]) return false;
        uint8_t *const its = owner();
        float speed = of<float>(0xa7b4a0, shape());
        if (of(0x4a8770, its)) speed = (Exact)speed * at<const float>(HALF);
        tell(0x7cc770, its, 1u);
        in<float>(its, OF_SPEED) = speed;
        return ends();
    }
    }
    return true;
}

// ---- 0x8e33b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Six { uint16_t its[3]; };
struct Squares { uint32_t unknown; int32_t x, x_to, z, z_to; Six *all; int32_t many; };
void __thiscall squares_reach(Squares *self, int32_t x, int32_t z) {   // made larger so that this square is one of them
    g_repeats_zzzzzn++;
    static_assert(offsetof(Squares, all) == 0x14);
    if (!self->many) {
        self->x = self->x_to = x;
        self->z = self->z_to = z;
        tell(0x8e3250, &self->all, 1u);
        return;
    }
    if (x >= self->x && x <= self->x_to && z >= self->z && z <= self->z_to) return;
    const int32_t from_x = lesser(x, self->x), to_x = larger(x, self->x_to), from_z = lesser(z, self->z), to_z = larger(z, self->z_to), wide = to_x - from_x + 1;
    struct { Six *all = nullptr; int32_t many = 0; } made;
    tell(0x8e3250, &made, (to_z - from_z + 1) * wide);
    Six *const all = made.all;
    for (int32_t its_x = self->x; its_x <= self->x_to; its_x++)
        for (int32_t its_z = self->z; its_z <= self->z_to; its_z++)
            all[(its_z - from_z) * wide + its_x - from_x] = self->all[(its_z - self->z) * (self->x_to - self->x + 1) + its_x - self->x];
    tell(0x8e32e0, &self->all, &made);
    if (all) freed(all);
    self->x = from_x, self->x_to = to_x, self->z = from_z, self->z_to = to_z;
}

// ---- 0x445750 ------------------------------------------------------------------------------------------------------------------------------------------------------
void shared_less(void *its) {   // counted in it, sixteen bits; its second function ends it
    if (!--in<uint16_t>(its, 4)) ask(its, 4);
}
void shared_less_by(void *its) {   // (or its first)
    if (!--in<uint16_t>(its, 4)) ask(its, 0, 1u);
}
struct Corner { uint32_t its[6]; };
struct Chunk { uint32_t unknown; int32_t next, corners, indexes; Corner all[0x12c]; uint16_t index[0x1c2]; };
static_assert(offsetof(Chunk, index) == 0x1c30 && sizeof(Chunk) == 0x1fb4);
struct Span { uint32_t picture; int32_t first; };
struct Chunks { Chunk *all; uint32_t unknown; Span *spans; uint32_t unknown2[2]; int32_t spans_many; };
void __fastcall chunks_drawn(Chunks *self) {   // each picture's together, as many at a time as sixteen bits can number
    g_repeats_zzzzzn++;
    enum : uint32_t { DEVICE = 0x13d0db8, DRAWN_BY = 0x13d0e34, LOCK = 8, UNLOCK = 0xc, DRAWS_WITH = 0xac, DRAWS = 0x44 };
    const int32_t MOST = 0xffff, NONE = -1;
    void *const device = at<void *>(DEVICE);
    int32_t rest = NONE;
    for (int32_t i = 0; i < self->spans_many; i++) {
        const Span &span = self->spans[i];
        const int32_t first = rest < 0 ? span.first : rest;
        int32_t corners_many = 0, indexes_many = 0;
        rest = NONE;
        for (int32_t k = first; k >= 0; k = self->all[k].next) {
            const Chunk &its = self->all[k];
            if (corners_many + its.corners > MOST) {   // (the rest of it is the next to be drawn)
                rest = k;
                i--;
                break;
            }
            corners_many += its.corners, indexes_many += its.indexes;
        }
        void *const corners = ((void *(__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)(corners_many, 0x1201, 2);
        void *const indexes = of<void *>(0xbffb60, (void *)(uintptr_t)indexes_many, 2u);
        Corner *corner = ask<Corner *>(corners, LOCK, 0u, corners_many, 0u);
        uint16_t *index = ask<uint16_t *>(indexes, LOCK, 0u, indexes_many, 0u);
        if (corner && index) {
            uint16_t before = 0;
            for (int32_t k = first; k != rest; k = self->all[k].next) {
                const Chunk &its = self->all[k];
                for (int32_t n = 0; n < its.corners; n++) *corner++ = its.all[n];
                for (int32_t n = 0; n < its.indexes; n++) *index++ = its.index[n] + before;
                before += its.corners;
            }
        }
        ask(corners, UNLOCK);
        ask(indexes, UNLOCK);
        void *const drawn = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, corners, indexes, 0x40000000, 0, 0, 0, 0, 0, 0);
        ask(device, DRAWS_WITH, span.picture, at(DRAWN_BY));
        ask(device, DRAWS, drawn);
        shared_less(drawn);
        shared_less_by(corners);
        shared_less_by(indexes);
    }
}

// ---- 0x8ff430 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall crossing_joined(uint8_t *self, uint32_t x, uint32_t z, uint32_t which, uint8_t *piece) {   // a piece put at one side of it, or none any more
    g_repeats_zzzzzn++;
    struct Crossing { uint32_t unknown[2]; uint8_t *sides[4]; uint32_t corners, triangles; };
    enum : uint32_t { ALL = 0x3c, MANY = 0x40, CORNERS = 0x133a028, TRIANGLES = 0x133a02c, FLAGS = 8, OTHER = 0xc, OTHER_FLAGS = 0x20 };
    static const struct { uint32_t flag, back; } SIDES[4] = {{0x20, 0x2c}, {0x10, 0x28}, {0x80, 0x24}, {0x40, 0x20}};
    Crossing *crossing;
    if (piece) {
        crossing = tell<Crossing *>(0x8ff000, self, x, z, 0u);
        crossing->sides[which] = piece;
    } else {
        int32_t place;
        crossing = tell<Crossing *>(0x8ff150, self, x, z, &place);
        if (!crossing) return;
        crossing->sides[which] = nullptr;
        if (!crossing->sides[0] && !crossing->sides[1] && !crossing->sides[2] && !crossing->sides[3]) {
            for (int32_t i = place; i < in<int32_t>(self, MANY) - 1; i++) in<Crossing **>(self, ALL)[i] = in<Crossing **>(self, ALL)[i + 1];
            in(self, MANY)--;
            at(CORNERS) -= crossing->corners;
            at(TRIANGLES) -= crossing->triangles;
            return destroyed(crossing);
        }
    }
    const bool is_whole = crossing->sides[0] && crossing->sides[1] && crossing->sides[2] && crossing->sides[3];
    for (uint32_t i = 0; i < 4; i++) {
        uint8_t *const its = crossing->sides[i];
        if (!its) continue;
        const auto set = [&](uint32_t &flags) { flags = is_whole ? flags | SIDES[i].flag : flags & ~SIDES[i].flag; };
        set(in(its, FLAGS));
        if (void *const other = in<void *>(its, OTHER)) set(in(other, OTHER_FLAGS));
    }
    for (uint32_t i = 0; i < 4; i++)
        if (uint8_t *const its = crossing->sides[i]) in<Crossing *>(its, SIDES[i].back) = is_whole ? crossing : nullptr;
    of(0x8fdb30, crossing);
}

// ---- 0xce8d80 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t put_in_pool(uint8_t *self, uint8_t *const *parts, int32_t many, const uint32_t *place, float far_, const float *moved, uint32_t a, uint32_t b, float near_, uint32_t how, uint32_t is_all) {   // a place taken from the pool, each part that can be drawn put with its like
    struct Entry { uint8_t *part, *kept; int32_t at, next; };
    struct Placed { uint8_t is_used; uint32_t unknown[3], place[16]; float far_, near_; uint32_t how, is_all; Entry *entries; int32_t many; uint32_t unknown2[2]; };
    struct Pool { Placed *all; int32_t *unused; int32_t used, many; } &pool = in<Pool>(self, 8);
    static_assert(sizeof(Placed) == 0x70 && offsetof(Placed, entries) == 0x60);
    enum : uint32_t { FLAGS = 0x10, INDEXES = 0x1c, LEVEL = 4, DRAWN_BY = 4, LOOK = 8, LOOK_WHERE = 0x10, OF_MANY = 0x28, NOT_DRAWN = 0x9004, ENTRIES = 0x1400b78, USUAL = 0x1310e60, FIRST_ROOM = 200 };
    if (pool.used >= pool.many) tell(0xce78e0, &pool, pool.many > 0 ? pool.many * 2 : FIRST_ROOM);
    const int32_t number = pool.unused[pool.many - pool.used - 1];
    const auto its = [&]() -> Placed & { return pool.all[number]; };
    its().is_used = 1;
    pool.used++;
    memcpy(its().place, place, sizeof(its().place));
    its().far_ = far_, its().near_ = near_, its().how = how, its().is_all = is_all;
    Placed &one = its();
    one.entries = tell<Entry *>(0xce76b0, (void *)ENTRIES, many);
    its().many = many;
    for (int32_t i = 0; i < many; i++) {
        its().entries[i].part = parts[i];
        uint8_t *const part = parts[i];
        if (in(part, FLAGS) & NOT_DRAWN || (in<int32_t>(part, INDEXES) / 3 >= in<int32_t>(self, LEVEL) && !is_all)) {
            its().entries[i].kept = nullptr;
            its().entries[i].next = -1;
            its().entries[i].at = -1;
            continue;
        }
        uint8_t *const by = in<uint8_t *>(part, DRAWN_BY) ? in<uint8_t *>(part, DRAWN_BY) : at<uint8_t *>(USUAL);
        const uint32_t look = in(part, LOOK), where = in(by, LOOK_WHERE);
        float by_how_far[3] = {moved[0], moved[1], moved[2]};
        for (uint32_t k = 0; k < 3; k++)
            if (!(where & 1u << k)) by_how_far[k] = 0;
        const uint32_t drawn = *((const uint32_t *(__fastcall *)(void *, uint32_t, float *, uint32_t))0xe03e90)(by, look, by_how_far, a);
        uint8_t *const kept = tell<uint8_t *>(0xce7a90, self, drawn, by, look, by_how_far, a, b);
        its().entries[i].kept = kept;
        const uint32_t were = in(kept, OF_MANY);
        tell(0xce7ef0, kept, number, i);
        const uint32_t are = in(kept, OF_MANY);
        void *const told = in<void *>(self, 0);
        if (are != were && told) ask(told, 0, drawn, b, are);
    }
    return number;
}
int32_t __thiscall shape_placed(uint8_t *self, uint8_t *const *parts, int32_t many, const uint32_t *place, float far_, const float *moved, uint32_t a, uint32_t b, float near_, uint32_t how, uint32_t is_all) {
    g_repeats_zzzzzn++;
    return put_in_pool(self, parts, many, place, far_, moved, a, b, near_, how, is_all);
}

// ---- 0xce8b00 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall model_placed(uint8_t *self, uint8_t *model, const uint32_t *place, float far_, const float *moved, uint32_t a, uint32_t b, float near_, uint32_t how, uint32_t is_all) {   // (all the parts of a model)
    g_repeats_zzzzzn++;
    enum : uint32_t { PARTS_MANY = 0x24, PARTS = 0x28 };
    return put_in_pool(self, in<uint8_t *const *>(model, PARTS), in<int32_t>(model, PARTS_MANY), place, far_, moved, a, b, near_, how, is_all);
}

// ---- 0x9c0b50 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall wide_window_ended(uint8_t *self) {
    g_repeats_zzzzzn++;
    enum : uint32_t { SHARED = 0x12c, LIST = 0x140 };
    static const uint32_t ITS[] = {0x11c, 0x110, 0x114, 0x118, 0xec, 0xf0, 0xf4, 0xe0, 0xe4, 0xe8, 0xf8, 0xfc, 0x100, 0x104, 0x108, 0x120, 0x124};
    tables_set(self, {{0, 0xf83fe8}, {4, 0xf83fd4}, {0xd4, 0xf83fcc}, {0xdc, 0xf83fc4}});
    for (uint32_t i = 0; i < sizeof(ITS) / sizeof(*ITS); i++) deleted(in<void *>(self, ITS[i]));
    deleted(in<void *>(in<void *>(self, SHARED), 0xc));
    if (void *const list = in<void *>(self, LIST)) {
        of(0x9bfc80, list);
        destroyed(list);
    }
    deleted(in<void *>(self, 0x10c));
    reference_gone(self, 0x128);
    of(0xcd2b50, self + 0xd4);
    of(0x6b0ea0, self);
}

// ---- 0xc9d280 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall waiting_drawn(uint8_t *self, void *device) {   // onto the pictures kept for it, three to a picture; what is drawn is then on the other list
    g_repeats_zzzzzn++;
    enum : uint32_t { DONE = 0x14, WAITING = 0x1c, ENDED = 0x34, PLACES = 0x44, PICTURES = 0x50, PICTURES_ALL = 0x5c, WANTED = 0x60, LEFT = 0x64, IS_ENDED = 0x68, UNUSED = 0x13e6df4, UNUSED_MANY = 0x13e6dfc };
    enum : uint32_t { WHERE = 0xa8, NUMBER = 0xc, GIVES_VIEW = 0xc0, TAKES_VIEW = 0xc4, DRAWS_ON = 0xc8, DRAWN_ON = 0xcc, CLEARS = 0x3c, DRAWS = 0xf0, SIDE = 0x100 };
    struct View { uint32_t x, z, wide, high; float from, to; };
    uint32_t &many = in(self, PICTURES);
    const auto picture = [self](uint32_t i) -> uint32_t *& { return in<uint32_t **>(self, PICTURES_ALL)[i]; };
    const auto first = [self](uint32_t list) {
        Listed *const one = in<Listed *>(self, list);
        return one->next ? one : nullptr;
    };
    if (self[IS_ENDED]) {
        self[IS_ENDED] = 0;
        while (Listed *const one = first(ENDED)) {
            taken_from_its_list((Listed *)one->thing);
            if (Listed *const its = (Listed *)one->thing) {
                of(0xc9bab0, its);
                its->next = at<Listed *>(UNUSED);
                at<Listed *>(UNUSED) = its;
                at(UNUSED_MANY)++;
            }
        }
        const uint32_t wanted = (in(self, WANTED) + 2) / 3;
        while (many > wanted) {
            uint32_t *const last = picture(many - 1);
            if (last[1] == 1) ask(last, 0, 1u);
            else last[1]--;
            many--;
            picture(many) = nullptr;
        }
        in(self, LEFT) = 0;
    }
    if (!first(WAITING)) return;
    View was;
    ask(device, GIVES_VIEW, &was);
    void *const was_on = ask<void *>(device, DRAWN_ON);
    uint32_t on = -1u;
    while (Listed *const one = first(WAITING)) {
        uint8_t *const thing = one->thing;
        const uint32_t number = in(in<void *>(thing, WHERE), NUMBER), which = number / 3;
        taken_from_its_list(one);
        after(in<Listed *>(self, DONE), one);
        after(in<Listed *>(self, PLACES), in<Listed *>(thing, WHERE));
        in(thing, WHERE) = 0;
        if (which >= many) {
            uint32_t *const made = ((uint32_t * (__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbfcd30)(4, SIDE, SIDE, 0, 0);
            tell(0xc9bf70, &many, many + 1);
            picture(many) = made;
            many++;
        }
        if (on != which) {
            View view = {1, 1, SIDE - 2, SIDE - 2, 0, 1};
            ask(device, DRAWS_ON, picture(which));
            ask(device, CLEARS, 0u, 0u, 1u, 0x7f7f7f7fu, 1.0f, 0u);
            ask(device, TAKES_VIEW, &view);
            on = which;
        }
        ask(device, DRAWS, number % 3, thing + 0x10, thing + 0x50, thing + 0x90);
    }
    ask(device, DRAWS_ON, was_on);
    ask(device, TAKES_VIEW, &was);
}

// ---- 0xbe90c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall streams_given(uint8_t *self, uint8_t *drawn_by) {   // to the device, those that it has already left as they are; false when one is not ready
    g_repeats_zzzzzn++;
    enum : uint32_t { INDEXES_MANY = 8, CORNERS = 0xc, MORE = 0x10, FROM = 0x14, FIRST_INDEX = 0x18, INDEXES = 0x1c, STREAMS = 0x30, FORMAT = 0x40, MANY = 0x4c, ITS_SIZE = 0xc, READY = 0x18 };
    enum : uint32_t { DEVICE = 0x24c, SETS_FORMAT = 0x15c, SETS_STREAM = 0x190, SETS_INDEXES = 0x1a0, MOST = 4 };
    struct Given { void *format, *unknown, *stream[MOST]; uint32_t from[MOST], size[MOST]; void *indexes; } &given = in<Given>(drawn_by, 0x3c8);
    static_assert(offsetof(Given, from) == 0x18 && offsetof(Given, indexes) == 0x38);
    struct Buffer { uint32_t from; void **its; void *kept() const { return its[1]; } };
    const auto device = [&] { return in<void *>(drawn_by, DEVICE); };
    const auto none_from = [&](uint32_t i) {
        for (; i < MOST; i++) {
            if (!given.stream[i]) continue;
            com(device(), SETS_STREAM, i, nullptr, 0u, 0u);
            given.stream[i] = nullptr;
        }
    };
    if (!in(self, FORMAT)) of(0xbe9040, self);
    void *const format = in<void *>(in<void *>(self, FORMAT), 0xc);
    if (!format) return false;
    if (given.format != format) {
        com(device(), SETS_FORMAT, format);
        given.format = format;
    }
    const uint32_t from = in(self, CORNERS) + in(self, FROM), to = in(self, MORE) + in(self, FROM);
    const auto stream = [self](uint32_t i) { return in<void *>(self, STREAMS + i * 4); };
    const bool is_one = in(self, MANY) == 1;
    if (!in(self, MANY)) return false;
    uint32_t i = 0;
    for (; i < in(self, MANY); i++) {
        void *const its = stream(i);
        const Buffer *const buffer = ask<const Buffer *>(its, READY, from, to);
        if (!buffer) return false;
        const uint32_t size = in(its, ITS_SIZE), start = is_one ? 0 : buffer->from * size;   // (the only one is always from its start)
        void *const kept = buffer->kept();
        if (given.stream[i] == kept && given.from[i] == start && given.size[i] == size) continue;
        com(device(), SETS_STREAM, i, kept, start, size);
        given.stream[i] = kept, given.from[i] = start, given.size[i] = size;
    }
    none_from(i);
    void *kept = nullptr;
    if (void *const indexes = in<void *>(self, INDEXES)) {
        const uint32_t first = in(self, FIRST_INDEX);
        const Buffer *const buffer = ask<const Buffer *>(indexes, READY, first, in(self, INDEXES_MANY) + first);
        if (!buffer) return false;
        kept = buffer->kept();
    }
    if (given.indexes != kept) {
        com(device(), SETS_INDEXES, kept);
        given.indexes = kept;
    }
    return true;
}

// ---- 0x7a4170 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall many_parted_window_ended(uint8_t *self) {
    g_repeats_zzzzzn++;
    enum : uint32_t { ROWS = 0x218, ROWS_MANY = 11, LIST = 0x19c };
    static const uint32_t ITS[] = {0x214, 0x1d4, 0x1d8, 0x1dc, 0x1e4, 0x1ec, 0x1f4, 0x1fc, 0x204, 0x20c, 0x244, 0x1e0, 0x1e8, 0x1f0, 0x1f8, 0x200, 0x208, 0x210};
    tables_set(self, {{0, 0xf700d8}, {4, 0xf700c4}, {0x16c, 0xf700b8}});
    deleted(in<void *>(self, 0x248));
    for (uint32_t i = 0; i < ROWS_MANY; i++) deleted(in<void *>(self, ROWS + i * 4));
    for (uint32_t i = 0; i < sizeof(ITS) / sizeof(*ITS); i++) deleted(in<void *>(self, ITS[i]));
    if (void *const list = in<void *>(self, LIST)) freed(list);
    in(self, LIST) = 0;
    in(self, 0x16c) = 0xf304f0;
    of(0x6a3df0, self);
}

// ---- 0xabce40 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Four { uint32_t its[4]; };
struct Fours { Four *all; int32_t many; };
void __fastcall fours_resized(Fours *self, int32_t x, int32_t z, int32_t x_to, int32_t z_to, int32_t new_x, int32_t new_z, int32_t new_x_to, int32_t new_z_to) {   // to other bounds, where they meet as they were
    g_repeats_zzzzzn++;
    const int32_t wide = x_to - x + 1, many = (z_to - z + 1) * wide, new_wide = new_x_to - new_x + 1;
    Fours old = {nullptr, 0};
    tell(0xabc4f0, &old, many);
    for (int32_t i = 0; i < many; i++) old.all[i] = self->all[i];
    tell(0xabc440, self, (new_z_to - new_z + 1) * new_wide);
    for (int32_t its_x = larger(new_x, x); its_x <= lesser(new_x_to, x_to); its_x++)
        for (int32_t its_z = larger(new_z, z); its_z <= lesser(new_z_to, z_to); its_z++)
            self->all[(its_z - new_z) * new_wide + its_x - new_x] = old.all[(its_z - z) * wide + its_x - x];
    if (old.all) freed(old.all);
}

// ---- 0x687720 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall folder_of(uint8_t *self, Block *to) {   // as it was given if it is a whole path, else in the game's own
    g_repeats_zzzzzn++;
    enum : uint32_t { FOLDER = 0x188, COLON = 0xf2738c, STROKE = 0xf265e4 };
    Block &own = in<Block>(self, FOLDER);
    const auto given = [&] {
        own->holders++;
        *to = own;
        return to;
    };
    const auto is_stroke = [&own](uint32_t i) { return own_letter(own, i) == '\\' || own_letter(own, i) == '/'; };
    if (tell<int32_t>(0xbd0960, &own, words(COLON), 0u) != -1) return given();
    if (own->length > 2 && is_stroke(0) && is_stroke(1)) return given();   // (another machine's)
    Text path;
    joined(joined(called<const char *>(0xc03a80), &path.block, own)[0], to, words(STROKE));
    return to;
}

// ---- 0x85cfd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Side { uint32_t flags; int32_t low, high; uint32_t *is_solid; uint32_t unknown; };
struct Block3 { uint8_t *shape; int32_t x, z, level; };   // (a block of walls and where it stands)
bool __fastcall walls_meet(const Block3 *one, const Block3 *next, uint32_t way) {   // both solid at some height, where the one goes on into the next
    g_repeats_zzzzzn++;
    enum : uint32_t { FLAGS = 4, IS_MEASURED = 0x1000, WIDE = 0x10, SIDES = 0x18, IS_THERE = 1 };
    static_assert(sizeof(Side) == 0x14);
    if (!(in(next->shape, FLAGS) & IS_MEASURED)) return true;
    int32_t row, column, its_row, its_column;
    const int32_t x = one->x, z = one->z;
    if (!tell<uint8_t>(0x827530, (void *)next, x + (way == 2) - (way == 0), z + (way == 1) - (way == 3), &column, &row)) return false;
    const auto side = [](const Block3 *of_, int32_t r, int32_t c) -> const Side & { return in<Side *>(of_->shape, SIDES)[in<int32_t>(of_->shape, WIDE) * r + c]; };
    const Side &there = side(next, row, column);
    if (!(there.flags & IS_THERE)) return false;
    tell(0x827530, (void *)one, x, z, &its_column, &its_row);
    const Side &here = side(one, its_row, its_column);
    const auto is_solid = [](const Side &its, int32_t y) { return (its.is_solid[(uint32_t)y >> 5] >> (y & 31) & 1) != 0; };
    const int32_t low = here.low + one->level, high = here.high + one->level, its_low = there.low + next->level, its_high = there.high + next->level;
    if (low >= its_high || high <= its_low) return false;
    for (int32_t y = larger(low, its_low); y < lesser(high, its_high); y++)
        if (is_solid(here, y - low) && is_solid(there, y - its_low)) return true;
    return false;
}

// ---- 0xb94970 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall squares_chosen(uint8_t *self, uint32_t pointed) {   // from where the pointer was put down to where it is: marked, or the land under them shown
    g_repeats_zzzzzn++;
    struct Square { uint8_t x, z; } &start = in<Square>(self, 0x134), &now = in<Square>(self, 0x136), &last = in<Square>(self, 0x138);
    enum : uint32_t { WHERE = 0x140, TOLD = 0x154, HOW = 0x15c, SHOWS = 0, MARKS = 1 };
    const auto map = [] { return called<void *>(0x491140); };
    const auto with_all = [&](uint32_t what, int32_t more) {
        const int32_t x = lesser(start.x, now.x) - more, z = lesser(start.z, now.z) - more, x_to = larger(start.x, now.x) + more, z_to = larger(start.z, now.z) + more;
        return tell(what, map(), x, z, x_to, z_to);
    };
    Square its;
    const auto is_moved = [&] { return tell<uint8_t>(0xb94650, self, pointed, &its.x, &its.z, self + WHERE) && (its.x != now.x || its.z != now.z); };
    uint32_t answer = 0;
    switch (in(self, HOW)) {
    case MARKS:
        if (is_moved()) now = its;
        answer = with_all(0xba3070, 0);
        break;
    case SHOWS:
        if (is_moved()) {
            with_all(0xb98870, 1);
            now = its;
            with_all(0xba4030, 0);
        }
        answer = of(0xb9ca60, map());
        break;
    }
    if (void *const told = in<void *>(self, TOLD)) tell(0x6c2e80, told, answer);
    last = now;
}

// ---- 0x90f8f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall walls_counted(uint8_t *self, uint32_t *corners, uint32_t *indexes) {   // of the squares that are waiting: how much room what is cut of their sides needs
    g_repeats_zzzzzn++;
    enum : uint32_t { ALL = 0, END = 4, EMPTY = 0x10, FROM = 0x18, TO = 0x1c, LEVEL = 0x30, GROUND = 0x54 };
    struct Waiting { uint8_t x, z, is_far, unknown; uint32_t more[4]; uint32_t kind; };
    struct Tile { uint32_t heights[4]; uint8_t unknown[3], cut; uint32_t more; };
    struct Ground { uint32_t unknown; uint8_t wide, high; uint8_t unknown2[0x1e]; Tile *tiles; };
    static_assert(sizeof(Tile) == 0x18 && offsetof(Tile, cut) == 0x13 && offsetof(Ground, tiles) == 0x24 && offsetof(Waiting, kind) == 0x14);
    enum : uint8_t { CUT_LEFT = 1, CUT_RIGHT = 2, CUT_UP = 4, CUT_DOWN = 8 };
    const Ground *const ground = in<const Ground *>(ready(called<uint8_t *>(0x40a090)), GROUND);
    uint32_t their_corners = 0, their_triangles = 0, cut_corners = 0, cut_triangles = 0;
    if (in(self, END) != in(self, EMPTY))
        for (Waiting **one = in<Waiting **>(self, ALL) + in(self, FROM); one < in<Waiting **>(self, ALL) + in(self, TO); one++) {
            const Waiting *const its = *one;
            if (!its) continue;
            switch (its->kind) {
            case 1: case 2: case 4: case 7: their_corners += 3, their_triangles++; break;
            case 3: case 5: case 6: their_corners += 4, their_triangles += 2; break;
            }
            const uint8_t x = its->x, z = its->z, is_far = its->is_far, kind = (uint8_t)its->kind;
            const auto cut = [&](int32_t by_x, int32_t by_z, uint8_t is_cut, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {   // (its own heights a and b against c and d of the next)
                const auto tile = [ground](uint8_t x, uint8_t z) -> const Tile & { return ground->tiles[z * ground->wide + x]; };
                const Tile &here = tile(x, z);
                if (here.cut & is_cut) return;
                const Tile &next = tile(x + by_x, z + by_z);
                ((void(__fastcall *)(uint32_t *, uint32_t *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0x95e900)(&cut_corners, &cut_triangles, in(self, LEVEL), here.heights[a], here.heights[b], next.heights[c], next.heights[d]);
            };
            if (is_far) {
                if (kind & 3 && z < (uint8_t)(ground->high - 1)) cut(0, 1, CUT_DOWN, 2, 3, 0, 1);
                if (kind & 5 && x < (uint8_t)(ground->wide - 1)) cut(1, 0, CUT_RIGHT, 3, 1, 2, 0);
            } else {
                if (kind & 3 && z) cut(0, -1, CUT_UP, 1, 0, 3, 2);
                if (kind & 5 && x) cut(-1, 0, CUT_LEFT, 0, 2, 1, 3);
            }
        }
    *corners = their_corners + cut_corners;
    *indexes = (their_triangles + cut_triangles) * 3;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa3d7a0[] = {0x83, 0xec, 0x08, 0x53, 0x8b, 0x5c, 0x24, 0x14, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x04};
REWRITE("RepeatsZZZZZN::BestKept", 0xa3d7a0, first_0xa3d7a0, (&best_kept), &g_repeats_zzzzzn);
static const uint8_t first_0x72fc30[] = {0x6a, 0xff, 0x68, 0xcb, 0xc8, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZN::LastRowsLost", 0x72fc30, first_0x72fc30, (&last_rows_lost), &g_repeats_zzzzzn);
static const uint8_t first_0x72f610[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x6b, 0xc8, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZZN::FirstColumnsLost", 0x72f610, first_0x72f610, (&first_columns_lost), &g_repeats_zzzzzn);
static const uint8_t first_0x72f820[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x8b, 0xc8, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZZN::LastColumnsLost", 0x72f820, first_0x72f820, (&last_columns_lost), &g_repeats_zzzzzn);
static const uint8_t first_0x72fa20[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xab, 0xc8, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZZN::FirstRowsLost", 0x72fa20, first_0x72fa20, (&first_rows_lost), &g_repeats_zzzzzn);
static const uint8_t first_0x774f30[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x8b, 0x0d};
REWRITE("RepeatsZZZZZN::TrainsShare", 0x774f30, first_0x774f30, (&trains_share), &g_repeats_zzzzzn);
static const uint8_t first_0x913e10[] = {0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x10, 0x8b, 0x46, 0x04, 0x57, 0x8b, 0xf9, 0x89};
REWRITE("RepeatsZZZZZN::SettingsCopied", 0x913e10, first_0x913e10, (&settings_copied), &g_repeats_zzzzzn);
static const uint8_t first_0xa7f870[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZN::StepGoesOn", 0xa7f870, first_0xa7f870, (&step_goes_on), &g_repeats_zzzzzn);
static const uint8_t first_0x8e33b0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x88, 0x84, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZN::SquaresReach", 0x8e33b0, first_0x8e33b0, (&squares_reach), &g_repeats_zzzzzn);
static const uint8_t first_0x445750[] = {0x83, 0xec, 0x28, 0x8b, 0xc1, 0x8b, 0x0d, 0xb8, 0x0d, 0x3d, 0x01, 0x8b, 0x50, 0x14};
REWRITE("RepeatsZZZZZN::ChunksDrawn", 0x445750, first_0x445750, (&chunks_drawn), &g_repeats_zzzzzn);
static const uint8_t first_0x8ff430[] = {0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x1c, 0x33, 0xdb, 0x3b, 0xfb, 0x8b, 0xf1, 0x0f};
REWRITE("RepeatsZZZZZN::CrossingJoined", 0x8ff430, first_0x8ff430, (&crossing_joined), &g_repeats_zzzzzn);
static const uint8_t first_0xce8d80[] = {0x83, 0xec, 0x14, 0x8b, 0x41, 0x14, 0x53, 0x55, 0x56, 0x8d, 0x71, 0x08, 0x89, 0x4c};
REWRITE("RepeatsZZZZZN::ShapePlaced", 0xce8d80, first_0xce8d80, (&shape_placed), &g_repeats_zzzzzn);
static const uint8_t first_0xce8b00[] = {0x83, 0xec, 0x14, 0x8b, 0x41, 0x14, 0x53, 0x55, 0x56, 0x8d, 0x71, 0x08, 0x89, 0x4c};
REWRITE("RepeatsZZZZZN::ModelPlaced", 0xce8b00, first_0xce8b00, (&model_placed), &g_repeats_zzzzzn);
static const uint8_t first_0x9c0b50[] = {0x6a, 0xff, 0x68, 0x8f, 0x37, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZN::WideWindowEnded", 0x9c0b50, first_0x9c0b50, (&wide_window_ended), &g_repeats_zzzzzn);
static const uint8_t first_0xc9d280[] = {0x83, 0xec, 0x40, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x68, 0x84, 0xc0, 0x57};
REWRITE("RepeatsZZZZZN::WaitingDrawn", 0xc9d280, first_0xc9d280, (&waiting_drawn), &g_repeats_zzzzzn);
static const uint8_t first_0xbe90c0[] = {0x83, 0xec, 0x10, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x40, 0x85, 0xc0, 0x89, 0x74};
REWRITE("RepeatsZZZZZN::StreamsGiven", 0xbe90c0, first_0xbe90c0, (&streams_given), &g_repeats_zzzzzn);
static const uint8_t first_0x7a4170[] = {0x6a, 0xff, 0x68, 0xff, 0x5c, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZN::ManyPartedWindowEnded", 0x7a4170, first_0x7a4170, (&many_parted_window_ended), &g_repeats_zzzzzn);
static const uint8_t first_0xabce40[] = {0x6a, 0xff, 0x68, 0x28, 0x85, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZN::FoursResized", 0xabce40, first_0xabce40, (&fours_resized), &g_repeats_zzzzzn);
static const uint8_t first_0x687720[] = {0x6a, 0xff, 0x68, 0xad, 0xa6, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZN::FolderOf", 0x687720, first_0x687720, (&folder_of), &g_repeats_zzzzzn);
static const uint8_t first_0x85cfd0[] = {0x83, 0xec, 0x20, 0x53, 0x57, 0x8b, 0xfa, 0x8b, 0x07, 0x8b, 0xd9, 0x8b, 0x48, 0x04};
REWRITE("RepeatsZZZZZN::WallsMeet", 0x85cfd0, first_0x85cfd0, (&walls_meet), &g_repeats_zzzzzn);
static const uint8_t first_0xb94970[] = {0x51, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x5c, 0x01, 0x00, 0x00, 0x33, 0xc0, 0x2b};
REWRITE("RepeatsZZZZZN::SquaresChosen", 0xb94970, first_0xb94970, (&squares_chosen), &g_repeats_zzzzzn);
static const uint8_t first_0x90f8f0[] = {0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0x57, 0x89, 0x74, 0x24, 0x24, 0xe8, 0x90, 0xa7};
REWRITE("RepeatsZZZZZN::WallsCounted", 0x90f8f0, first_0x90f8f0, (&walls_counted), &g_repeats_zzzzzn);
