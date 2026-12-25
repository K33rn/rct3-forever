// Small squares that face the camera, the cells of ground beside a shape's edges, and where a joint is.
#include "exact_math.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zu;

struct Point {
    float x, y, z;
};
struct Point4 {
    float x, y, z, w;
    const float &operator[](int i) const { return (&x)[i]; }
    float &operator[](int i) { return (&x)[i]; }
};
struct Matrix {
    Point4 rows[4];
};

// the sum of four products, a row by a column, added in the order the digits give
Exact product(const char *order, const Point4 &row, const float *column) {
    const auto part = [&](char k) { return (Exact)row[k - '0'] * column[(k - '0') * 4]; };
    return ((part(order[0]) + part(order[1])) + part(order[2])) + part(order[3]);
}

// ---- specks -----------------------------------------------------------------------------------------------------------------------------------
struct Corners {
    float left, top, right, bottom;
};
struct Picture {        // the pictures a speck shows, one after another
    int32_t count;
    const Corners *const *places;
    void *image;
    uint32_t unknown;
    int32_t order;      // 0: again and again, 1: once in its life
    float each;
};
struct Speck {
    float age, lasts;   // the age from 0 to 1
    uint32_t unknown_8[2];
    Point at;
    uint32_t unknown_1c;
    Point way;
    uint32_t unknown_2c[17];
    float size;
    uint32_t colour, unknown_78[2];
    int32_t group;
    uint32_t unknown_84[3];
};
static_assert(sizeof(Speck) == 0x90 && __builtin_offsetof(Speck, size) == 0x70 && __builtin_offsetof(Speck, group) == 0x80);
struct Source {
    uint8_t unknown[0x4c];
    float turn;
    uint8_t unknown_50[0x44];
    const Speck *specks;
    uint32_t unknown_98;
    int32_t count;
    uint8_t unknown_a0[0x88];
    float speed, turns, size_first, size_last, size_more, length;
    uint8_t unknown_140[0x70];
    const Picture *picture;
};
static_assert(__builtin_offsetof(Source, specks) == 0x94 && __builtin_offsetof(Source, count) == 0x9c && __builtin_offsetof(Source, speed) == 0x128 && __builtin_offsetof(Source, picture) == 0x1b0);
struct Square {
    Corners picture;
    uint32_t colour;
    Point corners[4];
};
static_assert(sizeof(Square) == 0x44);
struct Drawn {
    int32_t which;
    float off;
};

Exact left_over(Exact v) {      // of whole ones, as the game's fmod says
    uint32_t a, c, d;
    __asm__ volatile("fld1\n\tmovl $0xddd39a, %%eax\n\tcalll *%%eax" : "+t"(v), "=a"(a), "=c"(c), "=d"(d) : : "memory", "cc", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return v;
}
// of what length, or none at all: then along z
void made_unit(float &x, float &y, float &z, Exact exact_z, Exact length) {
    if (length == 0) {
        z = 1;
        return;
    }
    const Exact each = 1.0f / length;
    x = kept(x * each), y = kept(y * each), z = kept(exact_z * each);
}

// The two ways across what the camera sees, level and up. The game has the sums twice, not rounded in the same places.
struct Facing {
    float ax, ay, az, bx, by, bz;
};
Facing facing(const float *view, bool is_first_kept) {
    const float x = view[2], y = view[6], z = view[10];
    const Exact none = 0.0f, level_y = y * none;
    Facing its;
    its.ax = kept(z - level_y), its.ay = kept(x * none - z * none);
    const Exact az = level_y - x;
    const float az_kept = kept(az);
    its.bx = kept(y * az - (Exact)its.ay * z);
    its.by = kept((Exact)z * its.ax - (is_first_kept ? (Exact)az_kept : az) * x);
    const Exact bz = (Exact)its.ay * x - (Exact)y * its.ax, az_used = is_first_kept ? (Exact)az_kept : az, bz_used = is_first_kept ? bz : (Exact)kept(bz);
    made_unit(its.ax, its.ay, its.az, az_used, root(squared<210>(its.ax, its.ay, az_used)));
    made_unit(its.bx, its.by, its.bz, bz_used, root(squared<210>(its.bx, its.by, bz_used)));
    return its;
}
// which of its pictures a speck shows now
int32_t shown_now(const Source &all, const Speck &speck, float each, int32_t before) {
    const Picture &picture = *all.picture;
    const float pictures = (float)picture.count;
    if (picture.order == 0) return whole(below(kept(left_over((Exact)speck.lasts * speck.age * each) * pictures)));
    return picture.order == 1 ? whole(below(kept((Exact)pictures * speck.age))) : before;
}
float each_picture(const Source &all) { return all.picture->count > 1 ? kept(1.0f / ((Exact)all.speed * all.picture->each)) : 0; }
// a speck's four corners, from how far round it is
void corners_put(Point *to, const Facing &by, const Source &all, const Speck &speck, float half, Exact turned, bool is_sine_kept) {
    const Exact size = ((1.0f - (Exact)speck.age) * all.size_first + (Exact)speck.age * all.size_last) * ((Exact)all.size_more * speck.size + 1.0f);
    Exact sine = turned, cosine = turned;
    __asm__("fsin" : "+t"(sine));
    __asm__("fcos" : "+t"(cosine));
    sine *= size;
    if (is_sine_kept) sine = kept(sine);
    const float c = kept(cosine * size), minus_s = kept(-sine);
    const float across = kept((Exact)minus_s + c);
    const Exact up = c + sine;
    const Exact by_b[4] = {c - sine, up, is_sine_kept ? -(Exact)kept(up) : -up, sine - c}, by_a[4] = {(Exact)minus_s - c, (Exact)minus_s + c, -across, (Exact)c - minus_s};
    for (int k = 0; k < 4; k++) {
        const Exact cx = kept(by.ax * by_a[k]) + by.bx * by_b[k];
        const float cy = kept((Exact)kept(by.ay * by_a[k]) + kept(by.by * by_b[k]));
        const Exact cz_exact = (Exact)kept(by.az * by_a[k]) + kept(by.bz * by_b[k]);
        const float cz = kept(cz_exact);
        // the corners that are behind are drawn back along its way, the others on
        const bool is_behind = (cz_exact * speck.way.z + (Exact)cy * speck.way.y) + cx * speck.way.x < 0;
        const Exact on_x = (Exact)half * speck.way.x;
        const float on_y = kept((Exact)half * speck.way.y), on_z = kept((Exact)half * speck.way.z);
        const float last_z = kept(is_behind ? (Exact)cz - on_z : (Exact)cz + on_z);
        to[k] = {kept((is_behind ? cx - on_x : cx + on_x) + speck.at.x), kept((is_behind ? (Exact)cy - on_y : (Exact)cy + on_y) + speck.at.y), kept((Exact)last_z + speck.at.z)};
    }
}
const Source &source_of(uint8_t *its, int32_t i) { return *field<const Source *const *>(its, 0x7c)[field<const int32_t *>(its, 0x90)[i]]; }

// the card's own room for corners, or for which of them make a triangle; and what is drawn from them. Each counts who holds it.
struct Held {
    uint32_t *calls;
    uint16_t holders;

    void *opened(int32_t many) { return tell<void *>(calls[8 / 4], this, 0u, many, 0u); }
    void closed() { tell(calls[0xc / 4], this); }
    void let_go() {
        if (!--holders) tell(calls[0], this, 1u);
    }
};
struct Corner {
    Point at;
    uint32_t colour;
    float u, v;
};
static_assert(sizeof(Corner) == 0x18);
void square_put(Corner *to, const Point *corners, uint32_t colour, const Corners &picture) {
    for (int k = 0; k < 4; k++) to[k] = {corners[k], colour, k & 1 ? picture.right : picture.left, k & 2 ? picture.bottom : picture.top};
}
// `fill` puts the squares; `ready` comes before they are drawn
template <class Fill, class Ready> void squares_drawn(int32_t many, Fill fill, Ready ready) {
    enum : uint32_t { CORNER_PARTS = 0x1201, OFTEN_CHANGED = 3, TRIANGLES = 3 };
    Held *const corners = ((Held * (__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)(many * 4, CORNER_PARTS, OFTEN_CHANGED);
    Corner *const to = (Corner *)corners->opened(many * 4);
    if (to) fill(to), corners->closed();
    Held *const order = ((Held * (__fastcall *)(int32_t, uint32_t))0xbffb60)(many * 6, OFTEN_CHANGED);
    uint16_t *const which = (uint16_t *)order->opened(many * 6);
    if (which) {
        static const uint8_t TWO_TRIANGLES[6] = {0, 1, 2, 2, 1, 3};
        for (int32_t i = 0; i < many * 6; i++) which[i] = (uint16_t)(i / 6 * 4 + TWO_TRIANGLES[i % 6]);
        order->closed();
    }
    if (to && which) {
        Held *const all = ((Held * (__fastcall *)(uint32_t, Held *, Held *, int32_t, uint32_t, int32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(TRIANGLES, corners, order, many * 6, 0, many * 4, 0, 0, 0, 0);
        void *const camera = *(void **)0x13d0db8;
        ready();
        tell((*(uint32_t **)camera)[0x44 / 4], camera, all);
        tell(0xcd63a0, (void *)0x1341558, all, 1u);
        if (!--all->holders) tell(all->calls[1], all);
    }
    corners->let_go();
    order->let_go();
}
void picture_shown(void *image) {
    void *const camera = *(void **)0x13d0db8;
    tell((*(uint32_t **)camera)[0xac / 4], camera, image, *(void **)0x13d0e34);
    tell(0xcd6480, (void *)0x1341558);
}
const float *camera_view() {
    void *const camera = *(void **)0x13d0db8;
    return tell<const float *>((*(uint32_t **)camera)[0xb4 / 4], camera, 1u);
}

// 0x9d1580: the specks of some sources that belong to one group, each a square turned to the camera and drawn out along its way; sorted by how
// far off they are, and drawn.
void __thiscall specks_drawn(uint8_t *its, int32_t from, int32_t to, int32_t most, int32_t group) {
    g_repeats_zu++;
    enum : int32_t { AT_ONCE = 15000 };
    if (most <= 0) return;
    if (most >= field<int32_t>(its, 0x208)) tell(0x9d1120, its + 0x204, most * 2), tell(0x9ce490, its + 0x20c, most * 2);
    const float *const view = camera_view();
    const float x = view[2], y = view[6], z = view[10];
    const Facing by = facing(view, false);
    picture_shown(source_of(its, from).picture->image);
    int32_t count = 0;
    for (int32_t i = from; i < to; i++) {
        const Source &all = source_of(its, i);
        const float half = kept((Exact)all.length * 0.5f), each = each_picture(all);
        int32_t shown = 0;
        for (int32_t s = 0; s < all.count; s++) {
            const Speck &speck = all.specks[s];
            if (speck.group != group) continue;
            Square &square = field<Square *>(its, 0x204)[count];
            Drawn &drawn = field<Drawn *>(its, 0x20c)[count];
            drawn.which = count;
            drawn.off = kept(summed<210>((Exact)x * speck.at.x, (Exact)y * speck.at.y, (Exact)z * speck.at.z));
            if (all.picture->count > 1) shown = shown_now(all, speck, each, shown);
            square.picture = *all.picture->places[shown];
            square.colour = speck.colour;
            corners_put(square.corners, by, all, speck, half, -((Exact)all.turns * all.turn * speck.age), false);
            count++;
        }
    }
    if (count > 1) ((void(__fastcall *)(Drawn *, int32_t))0x9d11b0)(field<Drawn *>(its, 0x20c), count);
    int32_t done = 0;
    for (; count - done >= AT_ONCE; done += AT_ONCE) tell(0x9cee10, its, done, (int32_t)AT_ONCE);
    if (count > done) tell(0x9cee10, its, done, count - done);
}

// 0x9cee10: some of the sorted squares drawn
void __thiscall sorted_drawn(uint8_t *its, int32_t from, int32_t many) {
    g_repeats_zu++;
    squares_drawn(many, [&](Corner *to) {
        for (int32_t i = from; i < from + many; i++, to += 4) {
            const Square &square = field<Square *>(its, 0x204)[field<Drawn *>(its, 0x20c)[i].which];
            square_put(to, square.corners, square.colour, square.picture);
        }
    }, [] {});
}

// 0x9cf070: the specks of some sources as they come, from one of the first's to one of the last's
void __thiscall unsorted_drawn(uint8_t *its, int32_t from, int32_t from_speck, int32_t last, int32_t last_end, int32_t many) {
    g_repeats_zu++;
    if (many <= 0) return;
    const Facing by = facing(camera_view(), true);
    void *const image = source_of(its, from).picture->image;
    squares_drawn(many, [&](Corner *to) {
        for (int32_t i = from; i <= last; i++) {
            const Source &all = source_of(its, i);
            const float half = kept((Exact)all.length * 0.5f), each = each_picture(all);
            const bool is_many = all.picture->count > 1;
            const int32_t end = i == last ? last_end : all.count;
            int32_t shown = 0;
            for (int32_t s = i == from ? from_speck : 0; s < end; s++, to += 4) {
                const Speck &speck = all.specks[s];
                if (is_many) shown = shown_now(all, speck, each, shown);
                Point corners[4];
                corners_put(corners, by, all, speck, half, -((Exact)speck.age * all.turns * all.turn), is_many);
                square_put(to, corners, speck.colour, *all.picture->places[shown]);
            }
        }
    }, [&] { picture_shown(image); });
}

// 0x9d11b0: the farthest first: quicksort, from one by chance
void __fastcall sorted_by_off(Drawn *all, uint32_t count) {
    g_repeats_zu++;
    const auto swapped = [](Drawn &a, Drawn &b) {
        const Drawn it = a;
        a = b, b = it;
    };
    while (count != 2) {
        swapped(all[0], all[((uint32_t(__cdecl *)())0x4751e0)() % count]);
        uint32_t low = 1, high = count - 1;
        while (low < high) {
            while (low < count && all[low].off >= all[0].off) low++;
            while (high > 0 && !(all[high].off >= all[0].off)) high--;
            if (low < high) swapped(all[low], all[high]);
        }
        if (high > 0) {
            swapped(all[0], all[high]);
            if (high > 1) ((void(__fastcall *)(Drawn *, uint32_t))0x9d11b0)(all, high);
        }
        if (high + 2 >= count) return;
        all += high + 1, count -= high + 1;
    }
    if (!(all[0].off >= all[1].off)) swapped(all[0], all[1]);
}

// ---- the ground beside a shape's edges -------------------------------------------------------------------------------------------------------------
struct Beside {     // a cell an edge goes through
    uint32_t corners[4];    // a bit for each of its corners: near the second edge; and beyond the first, the third, and the edge moved in
    uint8_t column, unknown_11[3], row, unknown_15[3];
    int32_t side;
    float heights[4];
};
static_assert(sizeof(Beside) == 0x2c && __builtin_offsetof(Beside, heights) == 0x1c);

uint8_t *ground_grid() {
    uint8_t *const ground = singleton<uint8_t *>(0x40a090);
    if (!(field(ground, 0x2c) & 1)) tell(0x800860, ground);
    return field<uint8_t *>(ground, 0x54);
}
struct Row {        // from which to which of a row's cells
    int32_t first, end;
};

// 0x91df50: an edge followed over the ground, cell by cell: where it comes into each (0x91bf90), and by which side (0x91d7d0)
void __thiscall edge_followed(uint8_t *shape, const Point *from, const Point *to, int32_t edge) {
    g_repeats_zu++;
    enum { X, Z };
    uint8_t *const grid = ground_grid();
    const float *const start = &field<float>(grid, 0xc), *const size = &field<float>(grid, 0x14);
    const float at[2] = {from->x, from->z}, on[2] = {kept((Exact)to->x - from->x), kept((Exact)to->z - from->z)};
    int32_t cell[2], last[2], step[2], side[2];
    float into[2], edge_at[2];
    for (int i = X; i <= Z; i++) {
        const Exact each = 1.0f / (Exact)size[i];
        const float off = kept((Exact)at[i] - start[i]);
        cell[i] = whole(kept(below(kept(each * off))));
        into[i] = kept(off - (Exact)cell[i] * size[i]);
        const bool is_on = on[i] > 0;
        step[i] = is_on ? 1 : -1, edge_at[i] = is_on ? size[i] : 0, side[i] = i * 2 + !is_on;
        last[i] = whole(kept(below(kept(((Exact)on[i] + into[i]) * kept(each))))) + cell[i];
    }
    const auto is_in = [&] { tell(0x91bf90, shape, cell[X], into[X], cell[Z], into[Z], from->y, edge); };
    const auto by_side = [&](int i) { tell(0x91d7d0, shape, cell[X], cell[Z], side[i], edge); };
    is_in();
    Row &row = field<Row *>(shape, 0x1b0)[cell[X]];
    if (cell[Z] < row.first) row.first = cell[Z];
    if (cell[Z] > row.end) row.end = cell[Z];
    tell(0x91c040, shape, cell[X], cell[Z], edge);

    // (as good as along one axis: then no steps along the other)
    const float far_x = __builtin_fabsf(on[X]), far_z = __builtin_fabsf(on[Z]);
    if (!(__builtin_fabsl((Exact)(far_z < far_x ? far_x : far_z) / (far_z > far_x ? far_x : far_z)) < *(const float *)0xf37b34)) step[far_x > far_z ? Z : X] = 0;
    while (cell[X] != last[X] || cell[Z] != last[Z]) {
        constexpr float NEVER = 1e6f;
        const float next_x = !step[X] ? NEVER : on[X] == 0 ? 0 : kept(((Exact)edge_at[X] - into[X]) / on[X]);
        const Exact next_z = !step[Z] ? (Exact)*(const float *)0xf3f398 : on[Z] == 0 ? 0 : ((Exact)edge_at[Z] - into[Z]) / on[Z];
        const bool is_both = __builtin_fabsl(next_x - next_z) < *(const float *)0xf27f4c, is_x = is_both || next_z > next_x, is_z = is_both || !is_x;
        const float into_x = is_x ? kept((Exact)size[X] - edge_at[X]) : kept(next_z * on[X] + into[X]);
        const float into_z = is_z ? kept((Exact)size[Z] - edge_at[Z]) : kept((Exact)next_x * on[Z] + into[Z]);
        into[X] = into_x, into[Z] = into_z;
        if (is_x) cell[X] += step[X];
        if (is_z) cell[Z] += step[Z];
        if (is_x) by_side(X);
        if (is_z) by_side(Z);
        is_in();
    }
}

// 0x91fa80: a shape of four corners put on the ground: which cells its edges go through, and which corners of those are on which side
void __thiscall shape_put(uint8_t *shape, const Point *a, const Point *b, const Point *c, const Point *d) {
    g_repeats_zu++;
    uint8_t *const grid = ground_grid();
    field(shape, 0x1b8) = 0, field(shape, 0x138) = 0, field(shape, 0x384) = 0;
    const int32_t deep = field<uint8_t>(grid, 4);
    Row *&rows = field<Row *>(shape, 0x1b0);
    int32_t &row_count = field<int32_t>(shape, 0x1b4);
    tell(0x91a1c0, &rows, deep);
    for (int32_t i = 0; i < row_count; i++) rows[i] = {deep, 0};
    const Point *const all[4] = {a, b, c, d};
    for (int k = 0; k < 4; k++) field<Point>(shape, 0x1c0 + k * 0x10) = *all[k];
    uint8_t column, row;
    tell(0x8bcc90, grid, b->x, b->z, &column, &row);
    field(shape, 0x308) = column, field(shape, 0x30c) = row;
    tell(0x91df50, shape, a, b, 1), tell(0x91df50, shape, b, c, 4), tell(0x91df50, shape, c, d, 2), tell(0x91df50, shape, d, a, 3);
    for (int32_t i = 0; i < row_count; i++)
        if (rows[i].end - rows[i].first > 0) field<int32_t>(shape, 0x1b8) += rows[i].end - rows[i].first;

    for (int32_t i = 0; i < field<int32_t>(shape, 0x138); i++) {
        Point4 corners[4];
        for (Point4 &corner : corners) corner.w = 3.4028234663852886e38f;
        uint8_t *const now = ground_grid();
        const auto cells = [&]() -> Beside * { return field<Beside *>(shape, 0x130); };
        tell((*(uint32_t **)now)[0x2c / 4], now, corners, (uint32_t)cells()[i].column, (uint32_t)cells()[i].row);
        const float half_x = kept((Exact)field<float>(grid, 0x14) * 0.5f);
        const Exact half_z = (Exact)field<float>(grid, 0x18) * 0.5f;
        const float reach = kept(root(half_z * half_z + (Exact)half_x * half_x));
        enum { FIRST = 1, THIRD, MOVED_IN, SECOND };
        const int32_t side = cells()[i].side;
        if (side < FIRST || side > SECOND) continue;
        const Point &from = side == FIRST ? *a : side == THIRD ? *c : *b, &to = side == FIRST ? *b : side == THIRD ? *d : *c;
        const Exact way_x = (Exact)to.x - from.x, way_z_exact = (Exact)to.z - from.z;
        const float way_y = kept((Exact)to.y - from.y), way_z = kept(way_z_exact);
        const Exact length = side == FIRST ? root((way_z_exact * way_z + (Exact)way_y * way_y) + way_x * way_x) : root((way_x * way_x + (Exact)way_z * way_z) + (Exact)way_y * way_y);
        Exact x = 0, y = 0, z = 1;
        if (length != 0) {
            const float each = kept(1.0f / length);
            x = way_x * each, y = (Exact)way_y * each, z = (Exact)way_z * each;
        }
        // level, and square to the edge
        const Exact none = 0.0f, level_y = y * none;
        float nx = kept(level_y - z);
        const Exact ny_exact = z * none - x * none, nz_exact = x - kept(level_y);
        float ny = kept(ny_exact), nz = kept(nz_exact);
        Exact ax = from.x, ay = from.y, az = from.z;
        if (side == MOVED_IN) {
            ax = kept((Exact)a->x - kept((Exact)nx * half_x)), ay = kept(a->y - ny_exact * half_x), az = a->z - (Exact)nz * half_x;
            nx = -nx, ny = -ny, nz = -nz;
        }
        for (int k = 0; k < 4; k++) {
            const Point4 &corner = corners[k];
            const Exact by_x = (Exact)corner.x * nx, by_y = (Exact)corner.y * ny;
            const Exact at_x = (Exact)-nx * ax, at_y = (Exact)-ny * ay;
            uint32_t &marks = cells()[i].corners[side == SECOND ? 0 : side];
            if (side == SECOND) {
                const Exact off = (((((by_x + corner.z * nz_exact) + by_y) + (k == 0 ? -nz_exact : (Exact)-nz) * az) + at_y) + at_x);
                if (__builtin_fabsl(off) < reach) marks |= 1u << k;
                continue;
            }
            const Exact by_z = side == MOVED_IN ? (Exact)corner.z * nz : corner.z * nz_exact, at_z = (side == MOVED_IN || k != 0 ? (Exact)-nz : -nz_exact) * az;
            if (((((by_x + at_x) + by_z) + by_y) + at_z) + at_y > 0) marks |= 1u << k, cells()[i].heights[k] = corner.y;
        }
    }
}

// ---- joints --------------------------------------------------------------------------------------------------------------------------------------
struct Joint {
    uint8_t unknown[0x50];
    uint8_t flags, unknown_51[3];
    Joint *parent;
    uint8_t unknown_58[0x68];
    Matrix place;
    uint8_t old[2][0x40];
};
static_assert(__builtin_offsetof(Joint, place) == 0xc0 && __builtin_offsetof(Joint, old) == 0x100);

// 0x861ae0: where one of a thing's joints is: of a still shape, of one that is moved by its own bones, or of one in the middle of a motion
Matrix *__thiscall joint_place(uint8_t *thing, Matrix *to, uint32_t which) {
    g_repeats_zu++;
    enum { STILL = 0, BONES = 2, MOTION = 3 };
    enum : uint8_t { WANTED = 2, IS_DONE = 0x32 };
    static const Matrix NOWHERE = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
    const auto put = [&](const char *const (&orders)[2][4], const Matrix &joint) {
        const Matrix &own = field<Matrix>(thing, 0x58), at = joint;
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++) to->rows[r][c] = kept(product(orders[r != 0][c], at.rows[r], &own.rows[0][c]));
    };
    uint8_t *const shape = field<uint8_t *>(thing, 4);
    if (field<int32_t>(shape, 0x14) > 0) {
        uint32_t *const first = *field<uint32_t **>(shape, 0x18);
        if (first[0] == STILL) {
            static const char *const ORDERS[2][4] = {{"1032", "3210", "1320", "0132"}, {"1320", "3210", "1320", "0132"}};
            put(ORDERS, *tell<const Matrix *>(0xcef080, (void *)first[2], which));
            return to;
        }
        if (first[0] == BONES) {
            uint8_t *const held = tell<uint8_t *>(0x40be00, *(void **)0x10ffa14, field(thing, 0x10)) + 0x34;
            uint8_t *const bones = tell<uint8_t *>(**(uint32_t **)held, held);
            Joint *const joint = which < field(bones, 0xc) ? field<Joint **>(bones, 0x10)[which] : nullptr;
            if (joint) {
                if (!(joint->flags & WANTED)) {
                    Joint *it = joint;
                    do {
                        it->flags |= WANTED;
                        tell(0xc21380, it->old[0], 1), tell(0xc21380, it->old[1], 1);
                        it = it->parent;
                    } while (it && !(it->flags & IS_DONE));
                }
                *to = joint->place;
                return to;
            }
        } else if (first[0] == MOTION) {
            static const char *const ORDERS[2][4] = {{"2103", "0321", "3021", "2130"}, {"3210", "0213", "3210", "0321"}};
            uint8_t is_whole;
            void *const motion = tell<void *>(0x40c380, *(void **)0x10ffa14, field(thing, 0x10));
            const Matrix *const at = tell<const Matrix *>(0xcc68c0, motion, which, &is_whole);
            if (is_whole) *to = *at;
            else put(ORDERS, *at);
            return to;
        }
    }
    *to = NOWHERE;
    return to;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9d1580[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x04, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZU::SpecksDrawn", 0x9d1580, first_0x9d1580, (&specks_drawn), &g_repeats_zu);
static const uint8_t first_0x9cee10[] = {0x83, 0xec, 0x0c, 0x8b, 0x44, 0x24, 0x10, 0x53, 0x8b, 0x5c, 0x24, 0x18, 0x55, 0x56};
REWRITE("RepeatsZU::SortedDrawn", 0x9cee10, first_0x9cee10, (&sorted_drawn), &g_repeats_zu);
static const uint8_t first_0x9cf070[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x04, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZU::UnsortedDrawn", 0x9cf070, first_0x9cf070, (&unsorted_drawn), &g_repeats_zu);
static const uint8_t first_0x9d11b0[] = {0x53, 0x55, 0x56, 0x8b, 0xda, 0x83, 0xfb, 0x02, 0x57, 0x8b, 0xf1, 0x0f, 0x84, 0xce};
REWRITE("RepeatsZU::SortedByOff", 0x9d11b0, first_0x9d11b0, (&sorted_by_off), &g_repeats_zu);
static const uint8_t first_0x91df50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x57, 0x8b, 0xd9};
REWRITE("RepeatsZU::EdgeFollowed", 0x91df50, first_0x91df50, (&edge_followed), &g_repeats_zu);
static const uint8_t first_0x91fa80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x24, 0x02, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZU::ShapePut", 0x91fa80, first_0x91fa80, (&shape_put), &g_repeats_zu);
static const uint8_t first_0x861ae0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZU::JointPlace", 0x861ae0, first_0x861ae0, (&joint_place), &g_repeats_zu);
