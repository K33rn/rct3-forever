// A way searched for over the land's squares, two animals set beside each other, a sheet's areas joined, a strip cut at a height, and things placed.
#include "interfaces.h"
#include "land_heights.h"
#include "matrix_sums.h"

namespace {

volatile long g_repeats_zzn;

struct Point { float x, y, z; };

// ---- 0xb792d0: a way to where an animal stands, searched for from the square it wants: always on from the open square that seems nearest -------------------------------
struct WaySquare {
    float cost, left, total;   // so far, still to go at the least, and both
    int32_t column, row, steps, from_column, from_row;
    uint8_t blocked;   // which of the ways on from it
    uint32_t others[5], unknown[2], more[3];
    float unknown_two;
    uint32_t last[2];
    uint8_t is_last;
    WaySquare *next, *before;   // (from the one's to the other's)
    WaySquare *itself;
    uint32_t unknown_three[2];

    void become(const WaySquare &what) {
        cost = what.cost, left = what.left, total = what.total, column = what.column, row = what.row, steps = what.steps, from_column = what.from_column, from_row = what.from_row, blocked = what.blocked;
        for (int i = 0; i < 5; i++) others[i] = what.others[i];
        for (int i = 0; i < 3; i++) more[i] = what.more[i];
        for (int i = 0; i < 2; i++) last[i] = what.last[i];
        is_last = what.is_last;
    }
    bool is_nearer(const WaySquare &than) const { return total < than.total; }
};
static_assert(__builtin_offsetof(WaySquare, others) == 0x24 && __builtin_offsetof(WaySquare, more) == 0x40 && __builtin_offsetof(WaySquare, is_last) == 0x58);
static_assert(__builtin_offsetof(WaySquare, next) == 0x5c && __builtin_offsetof(WaySquare, itself) == 0x64 && sizeof(WaySquare) == 0x70);
struct OpenSquares {   // the nearest first: each no further than the two after it at twice its place
    WaySquare *all;
    int32_t room, many;

    void make_room(int32_t most) { tell(0xb0def0, this, most); }
    void add(const WaySquare &what) {
        int32_t i = many++;
        if (many > room) make_room(many);
        for (; i > 0; i = (i - 1) >> 1) {
            const WaySquare &above = all[(i - 1) >> 1];
            if (!what.is_nearer(above)) break;
            all[i].become(above);
        }
        all[i].become(what);
    }
    void take_first(WaySquare &to) {
        to.become(all[0]);
        if (!--many) return;
        all[0].become(all[many]);
        const WaySquare what = all[0];
        int32_t i = 0, k = 1;
        for (; k < many; k = i * 2 + 1) {
            if (k + 1 < many && !all[k].is_nearer(all[k + 1])) k++;
            if (!all[k].is_nearer(what)) break;
            all[i].become(all[k]), i = k;
        }
        all[i].become(what);
    }
};
struct Walker {
    void **table;
    uint8_t unknown[0xc];
    OpenSquares open;
    uint32_t *done;   // the squares gone on from, in a ring
    uint8_t unknown_two[0x20];
    float x, unknown_three, z;
    uint8_t unknown_four[0x24];
    float most_height;
};
static_assert(__builtin_offsetof(Walker, done) == 0x1c && __builtin_offsetof(Walker, x) == 0x40 && __builtin_offsetof(Walker, most_height) == 0x70);
bool __thiscall way_searched(Walker *self, int32_t column, int32_t row, int32_t most_steps, WaySquare *found, uint32_t only_straight) {
    g_repeats_zzn++;
    const int MOST_TRIES = 200;
    static const struct { int8_t column, row; uint8_t bit; bool is_slanted; } WAYS[8] = {{-1, 1, 0x01, true}, {-1, 0, 0x08, false}, {-1, -1, 0x20, true}, {0, 1, 0x02, false}, {0, -1, 0x40, false}, {1, 1, 0x04, true}, {1, 0, 0x10, false}, {1, -1, 0x80, true}};
    BuiltSquares *const built = BuiltSquares::it();
    if (most_steps < 1) most_steps = 1;
    const LandHeights &land = land_made();
    const Square own = square_at(land, self->x, self->z);
    const auto to_go = [&](int32_t c, int32_t r) { return __builtin_fabsl((Exact)(r - own.row)) + __builtin_fabsl((Exact)(c - own.column)); };
    WaySquare now = {};
    now.left = now.total = kept(to_go(column, row)), now.column = column, now.row = row, now.steps = 1, now.from_column = now.from_row = -1;
    found->become(now);
    const int32_t standing = standing_at(column, row);
    const int32_t last_row = (uint8_t)(land.deep - 1), last_column = (uint8_t)(land.wide - 1);
    if (self->open.room < 0) self->open.make_room(0);
    self->open.many = 0;
    of(0xb781b0, &self->done);
    self->open.add(now);
    for (int tries = 0; self->open.many; tries++) {
        self->open.take_first(now);
        if (now.column == own.column && now.row == own.row) return found->become(now), true;
        if (tries > MOST_TRIES) break;
        for (const auto &way : WAYS) {
            WaySquare next = {};
            next.column = now.column + way.column, next.row = now.row + way.row;
            if ((uint8_t)only_straight && way.is_slanted) continue;
            if (next.column >= last_column || next.column < 0 || next.row >= last_row || next.row < 0 || !built->filled_by(standing, next.column, next.row, self->most_height)) {
                now.blocked |= way.bit;
                continue;
            }
            if (!built->is_way(now.column, now.row, next.column, next.row) || now.steps + 1 > most_steps) continue;
            next.steps = now.steps + 1, next.from_column = now.column, next.from_row = now.row;
            const float cost = now.cost;
            next.cost = kept(ask<Exact>(self, 0x3c, &next) + cost);
            const Exact left = to_go(next.column, next.row);
            next.left = kept(left), next.total = kept(left + next.cost), next.blocked = 0;
            float cost_there = 10000;
            if (tell<uint8_t>(0xb78630, self, &next, &self->open, &cost_there) && cost_there <= next.cost) continue;
            if (tell<uint8_t>(0xb78630, self, &next, &self->open, &cost_there)) {
                tell(0xb786b0, self, &next, &self->open);
                continue;
            }
            WaySquare other = {};
            if (!ask<uint8_t>(self, 0x28, &next, &other)) self->open.add(next);
        }
        WaySquare *const done = (WaySquare *)memory(sizeof(WaySquare));
        done->unknown_two = 3.40282347e38f, done->itself = done;
        done->become(now);
        uint32_t *const link = (uint32_t *)&done->next, *const ring = self->done;
        link[1] = ring[1], *(uint32_t **)(uintptr_t)ring[1] = link;
        *(uint32_t **)&link[0] = ring, *(uint32_t **)&ring[1] = link;
    }
    ask(self, 0x2c, found);
    return false;
}

// ---- 0xb21400: two animals put beside each other, facing away from or along the line between two others: by their sizes, both on the ground ------------------------------
void __thiscall put_beside(uint8_t *self, void *kind) {
    g_repeats_zzn++;
    if (!self[0xe0]) return;
    uint8_t *const goal = kept_part<0x13ce968>(self + 0x80);
    if (!goal) return;
    uint8_t *const mate = kept_part<0x13ce834>(self + 0x9c);
    if (!mate) return;
    const bool is_other_size = goal[0xfd];
    const float length = kept(of<Exact>(is_other_size ? 0xb355b0 : 0xb355f0, kind)), wide = kept(of<Exact>(is_other_size ? 0xb35630 : 0xb35670, kind));
    const auto place_of = [](void *what) { return *(const Point *)(of<uint8_t *>(0xb448b0, what) + 0x30); };
    const Point here = place_of(kind), there = place_of(goal);
    const Exact z_off = (Exact)there.z - here.z;
    const Point off = {kept((Exact)there.x - here.x), kept((Exact)there.y - here.y), kept(z_off)};
    Point way = {off.x, off.y, 1};
    const Exact far_off = root((z_off * z_off + (Exact)off.x * off.x) + (Exact)off.y * off.y);
    if (far_off != 0) {
        const Exact by = 1.0f / far_off;
        way = {kept(off.x * by), kept(off.y * by), kept(z_off * by)};
    }
    // to its side: across the way and up
    const Point side = {kept((Exact)way.y * 0.0f - way.z), kept((Exact)way.z * 0.0f - (Exact)way.x * 0.0f), kept((Exact)way.x - (Exact)way.y * 0.0f)};
    const auto is_away = [&] { return of<uint8_t>(0xb356b0, kind) != 0; };
    Point &own = field<Point>(self, 0xd0), facing = way, mates;
    if (is_away()) {
        facing = {-way.x, -way.y, -way.z};
        own = here;
        const Point across = {kept((Exact)side.x * wide), kept((Exact)side.y * wide), kept((Exact)side.z * wide)};
        const float back = kept((Exact)facing.x * length);
        mates.x = kept((Exact)kept((Exact)here.x - back) + across.x);
        mates.y = kept((Exact)kept(here.y - (Exact)facing.y * length) + across.y);
        mates.z = kept((here.z - (Exact)facing.z * length) + across.z);
    } else {   // each half its length and half its width from the middle
        const Exact half_wide = (Exact)wide * 0.5f, half_length = (Exact)length * 0.5f;
        const float half_x = kept((Exact)off.x * 0.5f), middle_x = kept((Exact)half_x + here.x), middle_y = kept((Exact)off.y * 0.5f + here.y);
        const Exact middle_z = (Exact)off.z * 0.5f + here.z;
        const Point across = {kept(side.x * half_wide), kept(side.y * half_wide), kept(side.z * half_wide)};
        const Exact along_x = way.x * half_length;
        const float along_y = kept(way.y * half_length), along_z = kept(way.z * half_length);
        const Exact own_x = (middle_x - along_x) + across.x, own_y = (Exact)kept((Exact)middle_y - along_y) + across.y;
        own.z = kept((Exact)kept(middle_z - along_z) + across.z), own.x = kept(own_x), own.y = kept(own_y);
        mates.x = kept((Exact)kept(along_x + middle_x) - across.x);
        mates.y = kept((Exact)kept((Exact)along_y + middle_y) - across.y);
        mates.z = kept((middle_z + along_z) - across.z);
    }
    of(0xb1f7e0, &own);
    of(0xb1f7e0, &mates);
    field<Point>(mate, 0xd0) = mates;
    field<Point>(self, 0xc0) = facing;
    field<Point>(mate, 0xc0) = is_away() ? facing : Point{-facing.x, -facing.y, -facing.z};
    field<uint32_t>(self, 0x78) = field<uint32_t>(mate, 0x78) = 2;
    self[0xe1] = mate[0xe1] = 0;
}

// ---- 0x95ec30: an upright strip between two points of the ground and a height over each, cut at a level: which shape is left of it ---------------------------------------
void __fastcall strip_cut(void *to, void *numbers, void *many, float level, const Point *a, const Point *b, float over_a, float over_b, uint32_t what, uint32_t which) {
    g_repeats_zzn++;
    const uint32_t level_word = field((void *)&level, 0);
    const auto cut = [&](uint32_t function, const Point *first, const Point *second, const Point *third) {
        ((void(__fastcall *)(void *, void *, void *, uint32_t, const Point *, const Point *, const Point *, uint32_t, uint32_t))(uintptr_t)function)(to, numbers, many, level_word, first, second, third, what, which);
    };
    const auto cut_four = [&](uint32_t function, const Point *first, const Point *second, const Point *third, const Point *fourth) {
        ((void(__fastcall *)(void *, void *, void *, uint32_t, const Point *, const Point *, const Point *, const Point *, uint32_t, uint32_t))(uintptr_t)function)(to, numbers, many, level_word, first, second, third, fourth, what, which);
    };
    // (three or four corners in order round it: one of them under the level, two next to each other, or all but one)
    enum : uint32_t { WHOLE_THREE = 0x95dd10, WHOLE = 0x95de00, ONE_UNDER = 0x95df40, TWO_OF_THREE = 0x95e160, TWO_UNDER = 0x95e3d0, THREE_UNDER = 0x95e640 };
    const auto higher = [](float x, float y) { return y > x ? y : x; };
    Point top_a = *a, top_b = *b;
    top_a.y = over_a, top_b.y = over_b;
    const bool is_over_a = over_a > a->y, is_over_b = over_b > b->y;
    if (is_over_a && is_over_b) {
        if (level >= higher(over_b, over_a)) {
            ((void(__fastcall *)(void *, void *, void *, const Point *, const Point *, const Point *, const Point *, uint32_t, uint32_t))WHOLE)(to, numbers, many, a, b, &top_a, &top_b, what, which);
            return;
        }
        const auto only_a = [&] { if (level > a->y) cut(ONE_UNDER, a, &top_a, b); };
        const auto only_b = [&] { if (level > b->y) cut(ONE_UNDER, b, a, &top_b); };
        const auto all_but_b = [&] { cut_four(THREE_UNDER, b, a, &top_a, &top_b); };
        const auto all_but_a = [&] { cut_four(THREE_UNDER, &top_b, b, a, &top_a); };
        if (over_a < b->y) {
            if (level > b->y) all_but_b();
            else if (level > over_a) cut_four(TWO_UNDER, a, &top_a, &top_b, b);
            else only_a();
        } else if (over_b < a->y) {
            if (level > a->y) all_but_a();
            else if (level > over_b) cut_four(TWO_UNDER, &top_b, b, a, &top_a);
            else only_b();
        } else if (level > over_a) all_but_b();
        else if (level > over_b) all_but_a();
        else if (level > higher(b->y, a->y)) cut_four(TWO_UNDER, b, a, &top_a, &top_b);
        else if (level > a->y) only_a();
        else only_b();
        return;
    }
    if (!is_over_a && !is_over_b) return;
    // over only one of them: a corner, its top, and where the two lines cross
    const Exact differs = (((Exact)b->y - a->y) - over_b) + over_a;
    if (!(__builtin_fabsl(differs) > 9.99999997e-07f)) return;
    const float part = kept(((Exact)over_a - a->y) / differs), part_x = kept(((Exact)b->x - a->x) * part), z_off = kept((Exact)b->z - a->z);
    const Point crossing = {kept((Exact)part_x + a->x), kept(((Exact)b->y - a->y) * part + a->y), kept((Exact)z_off * part + a->z)};
    const Point *const corner = is_over_a ? a : b, *const top = is_over_a ? &top_a : &top_b;
    const Point *const round[3] = {corner, is_over_a ? top : &crossing, is_over_a ? &crossing : top};
    const auto cut_from = [&](uint32_t function, int first) { cut(function, round[first], round[(first + 1) % 3], round[(first + 2) % 3]); };
    const int the_top = is_over_a ? 1 : 2, the_crossing = 3 - the_top;
    const auto two_under = [&](int highest) { cut_from(TWO_OF_THREE, (highest + 1) % 3); };
    const auto corner_under = [&] { if (level > corner->y) cut_from(ONE_UNDER, 0); };
    if (level >= higher(top->y, crossing.y)) ((void(__fastcall *)(void *, void *, void *, const Point *, const Point *, const Point *, uint32_t, uint32_t))WHOLE_THREE)(to, numbers, many, round[0], round[1], round[2], what, which);
    else if (crossing.y > top->y) {
        if (level >= top->y) two_under(the_crossing);
        else corner_under();
    } else if (crossing.y > corner->y) {
        if (level >= crossing.y) two_under(the_top);
        else corner_under();
    } else if (level >= corner->y) two_under(the_top);
    else if (level > crossing.y) cut_from(ONE_UNDER, the_crossing);
}

// ---- 0x8133c0: an area of a sheet joined with the one it shares the most of their common room with, and on, while that is more than half ---------------------------------
struct Area { uint8_t unknown[8]; float left, top, right, bottom; uint8_t unknown_two[0x20]; float used; };
struct Sheet { uint8_t unknown[8]; Area **areas; int32_t *order; int32_t many; };
static_assert(__builtin_offsetof(Area, used) == 0x38 && __builtin_offsetof(Sheet, many) == 0x10);
bool __thiscall areas_joined(Sheet *self, int32_t which) {
    g_repeats_zzn++;
    for (bool is_any = false;; is_any = true) {
        const Area &area = *self->areas[which];
        int32_t best = -1;
        float best_part = 0, best_used, best_room;
        for (int32_t i = 0; i < self->many; i++) {
            if (i == which) continue;
            const Area &other = *self->areas[i];
            const float left = other.left < area.left ? other.left : area.left, right = other.right > area.right ? other.right : area.right;
            const float top = other.top < area.top ? other.top : area.top, bottom = area.bottom < other.bottom ? other.bottom : area.bottom;
            const float room = kept(((Exact)bottom - top) * ((Exact)right - left));
            const Exact both = (Exact)other.used + area.used;
            const float used = both > room ? room : kept(both);
            const Exact part = (Exact)used / room;
            if (part > best_part) best = i, best_part = kept(part), best_used = used, best_room = room;
        }
        if (!(best_part > 0.5f)) return is_any;
        const int32_t joined = tell<int32_t>(0x812f50, self, which, best, best_room, best_used, best_part);
        int32_t place = 0;
        while (place < self->many && self->order[place] != joined) place++;
        which = place < self->many ? tell<int32_t>(0x813280, self, joined, place) : joined;
    }
}

// ---- 0xb015e0: something put a little over a place, turned as asked for --------------------------------------------------------------------------------------------------
void __thiscall put_over(uint8_t *self, const Point *place, const float (*turned)[4]) {
    g_repeats_zzn++;
    const float(&by)[3][4] = at<const float[3][4]>(0x10f2d00);
    const float(&middle)[3] = at<const float[3]>(0x13d29c0);
    const Exact to[3] = {place->x, (Exact)place->y + 0.1f, place->z};
    Matrix4 its;
    for (int r = 0; r < 4; r++) {
        const float *const row = r < 3 ? turned[r] : middle;
        for (int c = 0; c < 3; c++) {
            const Exact sum = ((Exact)row[2] * by[2][c] + (Exact)row[1] * by[1][c]) + (Exact)row[0] * by[0][c];
            its.m[r][c] = kept(sum + (r < 3 ? kept(to[c] * 0.0f) : to[c]));
        }
        const Exact last = (((Exact)row[2] + row[1]) + row[0]) * 0.0f;
        its.m[r][3] = kept(r < 3 ? last : last + 1.0f);
    }
    tell(0x869400, field<void *>(self, 0x2d4), &its);
}

// ---- 0x7f6060: something placed by a part of another: turned a quarter, and moved along both ways ------------------------------------------------------------------------
void __thiscall put_by(uint8_t *self) {
    g_repeats_zzn++;
    const auto part = [self] { return find_interface(field<uint8_t *>(self, 0x44), (const int32_t *)0x13d0680); };
    if (!part()) return;
    Matrix4 its;
    tell(0xbae8e0, part(), field<uint32_t>(self, 0xb8), &its);
    static const Matrix4 FROM_IT = {{{0, 0, -1, 0}, {0, 1, 0, 0}, {1, 0, 0, 0}, {2.5f, 2, 0, 1}}};
#define ORDER "1023"
    static constexpr Orders4 ORDERS = {{ORDER, ORDER, ORDER, ORDER}, {ORDER, ORDER, ORDER, ORDER}, {ORDER, ORDER, ORDER, ORDER}, {ORDER, ORDER, ORDER, ORDER}};
#undef ORDER
    field<Matrix4>(self, 0x70) = multiplied(FROM_IT, its, ORDERS);
    tell(0x4d2800, self, 0x100u, 0u);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb792d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xce, 0x79, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZN::WaySearched", 0xb792d0, first_0xb792d0, (&way_searched), &g_repeats_zzn);
static const uint8_t first_0xb21400[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZN::PutBeside", 0xb21400, first_0xb21400, (&put_beside), &g_repeats_zzn);
static const uint8_t first_0x95ec30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0xd9, 0x45, 0x18, 0x53, 0x56};
REWRITE("RepeatsZZN::StripCut", 0x95ec30, first_0x95ec30, (&strip_cut), &g_repeats_zzn);
static const uint8_t first_0x8133c0[] = {0x83, 0xec, 0x34, 0x8b, 0x44, 0x24, 0x38, 0xd9, 0x05, 0xe0, 0x64, 0xf2, 0x00, 0x53};
REWRITE("RepeatsZZN::AreasJoined", 0x8133c0, first_0x8133c0, (&areas_joined), &g_repeats_zzn);
static const uint8_t first_0xb015e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe0, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZN::PutOver", 0xb015e0, first_0xb015e0, (&put_over), &g_repeats_zzn);
static const uint8_t first_0x7f6060[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb8, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZN::PutBy", 0x7f6060, first_0x7f6060, (&put_by), &g_repeats_zzn);
