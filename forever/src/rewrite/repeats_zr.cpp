// What a line meets: the ground square by square, a block of triangles cell by cell; and the planes round what is seen.
#include "exact_math.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zr;

struct Point {
    float x, y, z;
    float operator[](int i) const { return (&x)[i]; }
    float &operator[](int i) { return (&x)[i]; }
};
struct Point4 {
    float x, y, z, w;
    float operator[](int i) const { return (&x)[i]; }
    operator Point() const { return {x, y, z}; }
};
Point from_to(const Point &from, const Point &to) { return {kept((Exact)to.x - from.x), kept((Exact)to.y - from.y), kept((Exact)to.z - from.z)}; }

// ---- the ground -----------------------------------------------------------------------------------------------------------------------------
struct Square {
    float heights[4];   // at its corners: bit 0 of which is one further along x, bit 1 along z
    uint8_t unknown[3], has_edge;   // a bit for each side: x before, x after, z before, z after
    const Square *shown;            // how it looks while it is being changed
};
static_assert(sizeof(Square) == 0x18);
struct Ground {
    uint32_t unknown;
    uint8_t wide, deep, unknown_6[6];
    float x, z;
    float size_x, size_z;
    uint32_t unknown_1c[2];
    const Square *squares;
    uint32_t hidden[3];     // what 0x8bff50 looks through
    const uint32_t *hidden_from;

    const Square *at(uint8_t column, uint8_t row) const { return &squares[wide * row + column]; }
    const float *heights(const Square *of, uint8_t is_shown) const { return is_shown && of->shown ? of->shown->heights : of->heights; }
    Point corner(int column, int row, const float *heights, int which) const {
        return {kept((Exact)(column + (which & 1)) * size_x + x), heights[which], kept((Exact)(row + (which >> 1)) * size_z + z)};
    }
};
static_assert(__builtin_offsetof(Ground, size_x) == 0x14 && __builtin_offsetof(Ground, squares) == 0x24 && __builtin_offsetof(Ground, hidden_from) == 0x34);

// 0x8bc700: where on the ground a line begins: the square and how far into it. A line from outside begins at the side it comes in by.
uint8_t __thiscall ground_entered(const Ground *ground, const Point *eye, const Point *way, float *into_x, float *into_z, uint8_t *column, uint8_t *row) {
    g_repeats_zr++;
    const float wide = ground->wide, deep = ground->deep, size_x = ground->size_x, size_z = ground->size_z;
    float gone = 0;
    const Exact x = (Exact)eye->x - ground->x;
    *into_x = kept(x);
    float at = kept(below(kept(x / size_x)));
    float into = kept(*into_x - (Exact)at * size_x);
    *into_x = into;
    if (at < 0) {
        if (way->x <= 0) return false;
        gone = kept(-(((Exact)at * size_x + into) / way->x));
        *into_x = 0, *column = 0;
    } else if (!(at < wide)) {
        if (way->x >= 0) return false;
        gone = kept((((Exact)wide - at) * size_x - into) / way->x);
        *into_x = size_x, *column = ground->wide - 1;
    } else *column = (uint8_t)whole(at);

    const auto column_again = [&](Exact gone) {
        const Exact x = gone * way->x + ((Exact)eye->x - ground->x);
        *into_x = kept(x);
        const float at = kept(below(kept(x / size_x)));
        if (at < 0 || at > wide) return false;
        *into_x = kept(*into_x - (Exact)at * size_x);
        *column = (uint8_t)whole(at);
        return true;
    };
    const Exact z = ((Exact)eye->z - ground->z) + (Exact)gone * way->z;
    *into_z = kept(z);
    at = kept(below(kept(z / size_z)));
    into = kept(*into_z - (Exact)at * size_z);
    *into_z = into;
    if (at < 0) {
        if (way->z <= 0) return false;
        *into_z = 0, *row = 0;
        if (!column_again(gone - ((Exact)at * size_z + into) / way->z)) return false;
    } else if (!(at < deep)) {
        if (way->z >= 0) return false;
        *into_z = size_z, *row = ground->deep - 1;
        if (!column_again((((Exact)deep - at) * size_z - into) / way->z + gone)) return false;
    } else *row = (uint8_t)whole(at);
    return *column < ground->wide && *row < ground->deep;
}

// 0x8c5360: the first a line meets of the ground: a square's own two triangles, or the wall up to the next square. `side`: which wall, 0xff
// for the ground itself.
uint8_t __thiscall ground_met(const Ground *ground, const Point *eye, const Point *way, float *away, Point *normal, uint8_t *column, uint8_t *row, uint8_t *side, uint8_t is_shown) {
    g_repeats_zr++;
    enum : uint8_t { GROUND_ITSELF = 0xff };
    float into_x, into_z;
    if (!tell<uint8_t>(0x8bc700, (void *)ground, eye, way, &into_x, &into_z, column, row)) return false;
    // which way it goes, how fast in squares, and how much of this square is behind it
    const auto along = [](float way, float size, float into, float &speed, int32_t &step) {
        const Exact each = 1.0f / (Exact)size, its = each * way;
        const bool is_on = its >= 0;
        speed = is_on ? kept(its) : -kept(its);
        step = is_on ? 1 : -1;
        return is_on ? ((Exact)size - into) / size : each * into;
    };
    float speed_x, speed_z;
    int32_t step_x, step_z;
    const Exact left_x = along(way->x, ground->size_x, into_x, speed_x, step_x), left_z = along(way->z, ground->size_z, into_z, speed_z, step_z);
    float x_first = kept(left_z * speed_x - speed_z * left_x);   // not below 0: the next square is along x

    // a wall's corners: `near` and `other` of the next square, `ours` and `ours_other` of this one, each beside its own
    static const struct {
        uint8_t near_one, other, ours, ours_other;
        int8_t x, z;
    } WALLS[4] = {{2, 0, 3, 1, -1, 0}, {1, 3, 0, 2, 1, 0}, {0, 1, 2, 3, 0, -1}, {3, 2, 1, 0, 0, 1}};
    for (;;) {
        const Square *const square = ground->at(*column, *row);
        const float *const ours = ground->heights(square, is_shown);
        Point corners[4];
        for (int i = 0; i < 4; i++) corners[i] = ground->corner(*column, *row, ours, i);
        const auto is_met = [&](uint32_t test, const Point &at, const Point &one, const Point &two) {
            const Point u = from_to(at, one), v = from_to(at, two);
            return ((uint8_t(__fastcall *)(const Point *, const Point *, const Point *, const Point *, const Point *, Point *, float *))test)(&at, &u, &v, eye, way, normal, away) != 0;
        };
        if (is_met(0x8bbb60, corners[2], corners[1], corners[0]) || is_met(0x8bbb60, corners[2], corners[3], corners[1])) {
            *side = GROUND_ITSELF;
            const Exact length = root(squared<210>(normal->x, normal->y, normal->z));
            if (length == 0) normal->z = 1;
            else {
                const Exact each = 1.0f / length;
                *normal = {kept(each * normal->x), kept(each * normal->y), kept(each * normal->z)};
            }
            return true;
        }
        const bool is_x = !(x_first < 0);
        x_first = is_x ? kept((Exact)x_first - speed_z) : kept((Exact)x_first + speed_x);
        const int32_t step = is_x ? step_x : step_z;
        uint8_t &moved = is_x ? *column : *row;
        moved += (uint8_t)step;
        if (moved == (step < 0 ? 0xff : is_x ? ground->wide : ground->deep)) return false;
        const int wall = (is_x ? 0 : 2) + (step < 0);
        if (square->has_edge & (is_x ? step < 0 ? 1 : 2 : step < 0 ? 4 : 8)) continue;

        const auto &its = WALLS[wall];
        const float *const next = ground->heights(ground->at(*column, *row), is_shown);
        *side = (uint8_t)wall;
        *normal = {(float)its.x, 0, (float)its.z};
        const Point near_one = ground->corner(*column, *row, next, its.near_one), other = ground->corner(*column, *row, next, its.other);
        const auto is_flat = [](float up) { return !(__builtin_fabsf(up) > 0.01f); };
        float up = kept((Exact)near_one.y - corners[its.ours].y);
        const float other_up = kept((Exact)other.y - corners[its.ours_other].y);
        if (is_flat(up)) {
            up = other_up;
            if (is_flat(up) || !is_met(0x8bbd40, other, corners[its.ours_other], corners[its.ours])) continue;
        } else if (!is_met(0x8bbd40, near_one, corners[its.ours_other], corners[its.ours])) {
            up = other_up;
            if (is_flat(up) || !is_met(0x8bbd40, near_one, other, corners[its.ours_other])) continue;
        }
        if (up < 0) *normal = {-normal->x, -normal->y, -normal->z};
        const float height = kept((Exact)way->y * *away + eye->y);
        if (!tell<uint8_t>(0x8bff50, (void *)ground->hidden, ground->hidden_from[(*side << 8) + *column], (uint32_t)*row, height)) return true;
    }
}

// ---- a block of triangles ---------------------------------------------------------------------------------------------------------------------
struct Grid {
    uint32_t unknown;
    const Point4 *corners, *places;    // (the same ones: to look with, to answer with)
    const uint32_t (*triangles)[3];
    int32_t count;
    uint8_t goes_round[2], unknown_16[10];   // along x, along y: past its end is its start again
    Point4 low, high, size;
    uint32_t *marks;
    int32_t mark, across;
    uint32_t unknown_5c;
    const int32_t *starts;             // of each cell's triangles in `order`, and one more
    const uint32_t *order;
};
static_assert(__builtin_offsetof(Grid, goes_round) == 0x14 && __builtin_offsetof(Grid, low) == 0x20 && __builtin_offsetof(Grid, marks) == 0x50 && __builtin_offsetof(Grid, across) == 0x58 &&
              __builtin_offsetof(Grid, order) == 0x64);

// (0x95f1e0 takes two of the corners in registers of its own)
bool triangle_met(const Point *way, const Point *eye, const Point4 *a, const Point4 *b, const Point4 *c, float *off, float *to_b, float *to_c) {
    const void *const rest[4] = {a, off, to_b, to_c};
    uint32_t is_met;
    __asm__ volatile("pushl 12(%%eax)\n\tpushl 8(%%eax)\n\tpushl 4(%%eax)\n\tpushl (%%eax)\n\tmovl $0x95f1e0, %%eax\n\tcalll *%%eax"
                     : "=a"(is_met), "+c"(way), "+d"(eye)
                     : "a"(rest), "S"(c), "D"(b)
                     : "memory", "cc", "st", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return (is_met & 0xff) != 0;
}

// 0x95fce0: from cell to cell along a line until one has a triangle it meets
uint8_t __thiscall grid_walked(const Grid *grid, int32_t x, int32_t y, int32_t z, const Point *eye, const Point *way, float *off, Point *met) {
    g_repeats_zr++;
    constexpr float FAR_OFF = 1e8f;
    const int32_t across = grid->across;
    Point from = *eye, its = {};
    int32_t cell[3] = {x, y, z}, step[3], end[3];
    float next[3], each[3];
    for (int i = 0; i < 3; i++) {
        const float w = (*way)[i];
        step[i] = w < 0 ? -1 : w > 0 ? 1 : 0;
        end[i] = step[i] < 0 ? -1 : across;
        next[i] = step[i] ? kept(((((Exact)(cell[i] + (step[i] > 0)) / across) * grid->size[i] + grid->low[i]) - from[i]) / w) : FAR_OFF;
        each[i] = w == 0 ? FAR_OFF : kept(__builtin_fabsl(((Exact)grid->size[i] / across) / w));
    }
    for (;;) {
        const int32_t *const starts = &grid->starts[(cell[1] + across * cell[2]) * across + cell[0]];
        bool is_met = false;
        float nearest = 1e10f;
        for (int32_t n = starts[0]; n < starts[1]; n++) {
            const uint32_t *const corners = grid->triangles[grid->order[n]];
            float away, to_b, to_c;
            if (!triangle_met(way, &from, &grid->corners[corners[0]], &grid->corners[corners[1]], &grid->corners[corners[2]], &away, &to_b, &to_c) || !(away > 0.06f) || !(away < nearest)) continue;
            is_met = true, nearest = away;
            const Point4 &a = grid->places[corners[0]], &b = grid->places[corners[1]], &c = grid->places[corners[2]];
            const auto one = [&](int i) {
                Exact along_b = (Exact)b[i] - a[i], along_c = (Exact)c[i] - a[i];
                if (i == 2) along_b = kept(along_b), along_c = kept(along_c);
                along_b *= to_b, along_c *= to_c;
                if (i == 0) along_b = kept(along_b);
                if (i < 2) along_c = kept(along_c);
                return kept(kept(along_b + a[i]) + along_c);
            };
            its = {one(0), one(1), one(2)};
        }
        // on through the side that is nearest, if what was met is not nearer still
        const int i = next[0] < next[1] ? next[0] < next[2] ? 0 : 2 : next[1] < next[2] ? 1 : 2;
        bool is_over = is_met && nearest <= next[i];
        if (!is_over && (cell[i] += step[i]) == end[i]) {
            if (i < 2 && grid->goes_round[i]) from[i] = kept(from[i] - (Exact)step[i] * grid->size[i]), cell[i] -= across * step[i];
            else is_over = true;
        }
        if (is_over) {
            if (is_met) *off = nearest, *met = its;
            return is_met;
        }
        next[i] = kept((Exact)each[i] + next[i]);
    }
}

// 0x960e90: the same from anywhere: a line from outside begins where it comes in
uint8_t __thiscall grid_met(Grid *grid, const Point *eye, const Point *way, float *off, Point *met) {
    g_repeats_zr++;
    if (grid->mark++ > 0x40000000) {
        grid->mark = 1;
        for (int32_t i = 0; i < grid->count; i++) grid->marks[i] = 0;
    }
    const auto is_in = [&](const Point &at, int i) { return at[i] >= grid->low[i] && at[i] <= grid->high[i]; };
    Point at = *eye;
    float before = 0;
    if (!(is_in(at, 0) && is_in(at, 1) && is_in(at, 2))) {
        bool is_found = false;
        for (int i = 0; i < 3 && !is_found; i++) {
            const bool is_low = (*eye)[i] < grid->low[i];
            if (!is_low && !((*eye)[i] > grid->high[i])) continue;
            if (is_low ? (*way)[i] <= 0 : (*way)[i] >= 0) return false;
            const Exact away = ((Exact)(is_low ? grid->low : grid->high)[i] - (*eye)[i]) / (*way)[i];
            before = kept(away);
            at = {kept(away * way->x + eye->x), kept((Exact)before * way->y + eye->y), kept((Exact)kept((Exact)before * way->z) + eye->z)};
            is_found = is_in(at, i == 0 ? 1 : 0) && is_in(at, i == 2 ? 1 : 2);
        }
        if (!is_found) return false;
    }
    int32_t cell[3];
    for (int i = 0; i < 3; i++) {
        cell[i] = whole(kept(below(kept((((Exact)at[i] - grid->low[i]) / grid->size[i]) * grid->across))));
        if (cell[i] < 0) cell[i] = 0;
        if (cell[i] >= grid->across) cell[i] = grid->across - 1;
    }
    if (!tell<uint8_t>(0x95fce0, grid, cell[0], cell[1], cell[2], &at, way, off, met)) return false;
    *off = kept((Exact)before + *off);
    return true;
}

// ---- planes -----------------------------------------------------------------------------------------------------------------------------------
struct Plane {
    Point normal;
    float unused, off;
    uint32_t more[3];
};
struct Planes {
    uint32_t unknown[4];
    Plane all[6];
};

// 0xbd5c70: the six planes round a part of what the camera sees, from its eight corners
void __thiscall planes_round(void *device, Planes *planes, float a, float b, float c, float d) {
    g_repeats_zr++;
    Point4 corners[8];
    for (Point4 &corner : corners) corner.w = 3.4028234663852886e38f;
    tell(0xbd5360, device, corners, a, b, c, d);
    static const uint8_t THREE[6][3] = {{0, 1, 2}, {5, 4, 7}, {4, 0, 6}, {1, 5, 3}, {4, 5, 0}, {2, 3, 6}};
    for (int i = 0; i < 6; i++) {
        const Point4 &at = corners[THREE[i][0]], &one = corners[THREE[i][1]], &two = corners[THREE[i][2]];
        const Exact ax = (Exact)one.x - at.x, ay = (Exact)one.y - at.y, az = (Exact)one.z - at.z;
        const float bx = kept((Exact)two.x - at.x), by = kept((Exact)two.y - at.y);
        Exact bz = (Exact)two.z - at.z;
        if (i == 4) bz = kept(bz);   // (kept from the plane before the last)
        const float x = kept(by * az - bz * ay), y = kept(bz * ax - az * bx);
        const Exact z = ay * bx - by * ax;
        const Point4 plane = {x, y, kept(z), kept(i == 1 ? summed<21>((Exact)at.x * x, (Exact)at.y * y, at.z * z) : summed<12>((Exact)at.x * x, (Exact)at.y * y, at.z * z))};
        tell(0xc1e790, &planes->all[i], &plane);
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8bc700[] = {0x83, 0xec, 0x0c, 0x8b, 0x54, 0x24, 0x18, 0x53, 0x55, 0x8b, 0x6c, 0x24, 0x18, 0xd9};
REWRITE("RepeatsZR::GroundEntered", 0x8bc700, first_0x8bc700, (&ground_entered), &g_repeats_zr);
static const uint8_t first_0x8c5360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x03, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZR::GroundMet", 0x8c5360, first_0x8c5360, (&ground_met), &g_repeats_zr);
static const uint8_t first_0x95fce0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x8b, 0xd1};
REWRITE("RepeatsZR::GridWalked", 0x95fce0, first_0x95fce0, (&grid_walked), &g_repeats_zr);
static const uint8_t first_0x960e90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x8b, 0x41, 0x54, 0x3d, 0x00};
REWRITE("RepeatsZR::GridMet", 0x960e90, first_0x960e90, (&grid_met), &g_repeats_zr);
static const uint8_t first_0xbd5c70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xcc, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZR::PlanesRound", 0xbd5c70, first_0xbd5c70, (&planes_round), &g_repeats_zr);
