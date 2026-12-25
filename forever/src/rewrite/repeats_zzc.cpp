// Plain geometry: a cubic through noise and a sheet filled from it, a mesh put between its keys and turned, how a strip between two lines
// is cut at a height, a moving ball against a triangle, and the handles by which a thing is moved.
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzc;

struct Point { float x, y, z; };
struct Point4 { float x, y, z, w; };

// ---- 0x49ee80, 0x49f810: noise of 32 by 32, which goes round, looked up between its points by a cubic -------------------------------------------------
struct Cubic {   // through four in a row, from the second (0) to the third (1)
    Exact bend, turn, slope, start;
    Exact at(Exact t) const { return (((turn - bend) * t * t + slope * t) + bend * t * t * t) + start; }
};
Cubic through(float a, float b, float c, float d) {
    const Exact first = (Exact)a - b;
    return {((Exact)d - c) - first, first, (Exact)c - a, b};
}
Cubic through_rounded(float a, float b, float c, float d) {
    const float first = kept((Exact)a - b);
    return {kept(((Exact)d - c) - first), first, (Exact)c - a, b};
}
struct Noise {
    static constexpr int AROUND = 32;
    Point4 points[AROUND][AROUND];

    const Point4 &of_row(int row, int column) const { return points[row & (AROUND - 1)][column & (AROUND - 1)]; }
    Point along(int row, int column, Exact t) const {
        const Point4 &a = of_row(row, column - 1), &b = of_row(row, column), &c = of_row(row, column + 1), &d = of_row(row, column + 2);
        return {kept(through_rounded(a.x, b.x, c.x, d.x).at(t)), kept(through_rounded(a.y, b.y, c.y, d.y).at(t)), kept(through(a.z, b.z, c.z, d.z).at(t))};
    }
    void look(Point &to, int row, Exact down, int column, Exact across) const {
        const Point a = along(row - 1, column, across), b = along(row, column, across), c = along(row + 1, column, across), d = along(row + 2, column, across);
        to = {kept(through(a.x, b.x, c.x, d.x).at(down)), kept(through(a.y, b.y, c.y, d.y).at(down)), kept(through(a.z, b.z, c.z, d.z).at(down))};
    }
};
void __thiscall noise_at(const Noise *self, Point *to, float across, float down) {
    g_repeats_zzc++;
    const Exact x = (Exact)across * 32.0f, y = (Exact)down * 32.0f;
    const int column = whole(x - 0.5f), row = whole(y - 0.5f);
    self->look(*to, row, y - row, column, kept(x - column));
}
struct NoiseSheet {
    static constexpr int WIDE = 256;
    Point4 points[WIDE][WIDE];
    float from[2], by[2];
};
static_assert(__builtin_offsetof(NoiseSheet, from) == 0x100000);
NoiseSheet *__fastcall noise_sheet_made(NoiseSheet *self) {
    g_repeats_zzc++;
    constexpr float EACH = 0.0038910505827516317f, NOTHING = 3.4028235e38f;
    self->from[0] = self->from[1] = 0, self->by[0] = self->by[1] = 1;
    static Noise noise;
    of(0x49f7b0, &noise);
    for (int row = 0; row < NoiseSheet::WIDE; row++) {
        const Exact y = ((Exact)row * EACH) * 32.0f;
        const int its_row = whole(y - 0.5f);
        const float down = kept(y - its_row);
        for (int column = 0; column < NoiseSheet::WIDE; column++) {
            const Exact x = ((Exact)column * EACH) * 32.0f;
            const int its_column = whole(x - 0.5f);
            Point4 &to = self->points[row][column];
            noise.look((Point &)to, its_row, down, its_column, x - its_column);
            to.w = NOTHING;
        }
    }
    return self;
}

// ---- 0xcd1660: a mesh between two times of two ways it moves, turned, its corners given as they are drawn -----------------------------------------------
struct Packed {   // three in one: 11, 10 and 11 bits
    uint32_t bits;
    int x() const { return bits >> 21; }
    int y() const { return bits >> 11 & 0x3ff; }
    int z() const { return bits & 0x7ff; }
};
struct Moves {
    struct Corner { uint16_t point, way; float u, v; };
    struct Size { float from[3], unknown, by[3], unknown_two[9]; };
    int32_t corners, unknown, points, ways, unknown_two[2];
    const Corner *drawn;
    uint32_t unknown_three[2];
    const Size *sizes;
};
static_assert(sizeof(Moves::Size) == 0x40 && sizeof(Moves::Corner) == 0xc && __builtin_offsetof(Moves, drawn) == 0x18 && __builtin_offsetof(Moves, sizes) == 0x24);
struct WhenMoved { int32_t which; uint32_t when; uint8_t goes_round; };   // (when: a float, only passed on)
struct Between {   // two times of one way it moves, and how far it is from the first to the second
    float share;
    const Packed *points[2], *ways[2];

    Between(const Moves *moves, const WhenMoved &when) {
        tell(0xcd0c60, (void *)moves, when.which, when.when, (uint32_t)when.goes_round, &share, &points[0], &points[1], &ways[0], &ways[1]);
    }
};
struct Whole3 { Exact x, y, z; };
Whole3 between(const Packed &a, const Packed &b, float share) {
    const Exact x = kept((Exact)(b.x() - a.x()) * share), y = kept((Exact)(b.y() - a.y()) * share), z = kept((Exact)(b.z() - a.z()) * share);
    return {kept(x + a.x()), y + a.y(), z + a.z()};
}
Whole3 between_second(const Packed &a, const Packed &b, float share) {
    const Exact x = kept((Exact)(b.x() - a.x()) * share), y = (Exact)(b.y() - a.y()) * share, z = (Exact)(b.z() - a.z()) * share;
    return {kept(x + a.x()), kept(y + a.y()), z + a.z()};
}
Whole3 toward(const Whole3 &a, const Whole3 &b, float by) {   // (each is rounded where the game keeps it)
    const float ax = kept(a.x), ay = kept(a.y);
    const Exact x = kept((b.x - ax) * by), y = ((Exact)kept(b.y) - ay) * by, z = kept((Exact)kept((Exact)kept(b.z) - a.z) * by);
    return {kept(x + ax), y + ay, z + a.z};
}
Whole3 turned_by(const Matrix4 &by, const Whole3 &v) {
    const float(&m)[4][4] = by.m;
    return {(v.y * m[1][0] + v.z * m[2][0]) + v.x * m[0][0], (v.z * m[2][1] + v.y * m[1][1]) + v.x * m[0][1], (v.x * m[0][2] + v.z * m[2][2]) + v.y * m[1][2]};
}
struct DrawnCorner { Point place, way; float u, v; };
void __thiscall mesh_between(const Moves *self, const WhenMoved *first, const WhenMoved *second, float share, const Matrix4 *by, const float *slides, DrawnCorner *to) {
    g_repeats_zzc++;
    const Between one(self, *first), other(self, *second);
    const Moves::Size &size = self->sizes[first->which], &size_too = self->sizes[second->which];
    Point4 *const points = &at<Point4>(0x13fe100), *const ways = points + self->points;
    const int32_t how = at<int32_t>(0x13fe0f4);
    if (how < 0 || how > 3) return;

    for (int32_t i = 0; i < self->points; i++) {
        const auto sized = [](const Whole3 &v, const Moves::Size &its) { return Whole3{v.x * its.by[0] + its.from[0], v.y * its.by[1] + its.from[1], v.z * its.by[2] + its.from[2]}; };
        const Whole3 a = sized(between(one.points[0][i], one.points[1][i], one.share), size), b = sized(between_second(other.points[0][i], other.points[1][i], other.share), size_too);
        const Whole3 v = turned_by(*by, toward(a, b, share));
        points[i].x = kept(v.x + by->m[3][0]), points[i].y = kept(v.y + by->m[3][1]), points[i].z = kept(v.z + by->m[3][2]);
    }
    for (int32_t i = 0; i < self->ways; i++) {   // (every one from the first: the game never goes on to the next)
        const auto as_way = [](const Whole3 &v) { return Whole3{v.x * 0.0009770395699888468f - 1.0f, v.y * 0.0019550342112779617f - 1.0f, v.z * 0.0009770395699888468f - 1.0f}; };
        const Whole3 a = as_way(between(*one.ways[0], *one.ways[1], one.share)), b = as_way(between_second(*other.ways[0], *other.ways[1], other.share));
        const Whole3 v = turned_by(*by, toward(a, b, share));
        ways[i].x = kept(v.x), ways[i].y = kept(v.y), ways[i].z = kept(v.z);
    }
    for (int32_t i = 0; i < self->corners; i++) {
        const Moves::Corner &corner = self->drawn[i];
        const Point4 &place = points[corner.point], &way = ways[corner.way];
        to[i] = {{place.x, place.y, place.z}, {way.x, way.y, way.z}, kept((Exact)corner.u + slides[0]), kept((Exact)corner.v + slides[1])};
    }
}

// ---- 0x95e900: how many triangles, and corners, the part of a strip between two lines makes where a level cuts it ----------------------------------------
// The lines go from one end of the strip to the other; only where the upper is over the lower is there anything to cut.
int strip_cut_when_apart(float level, float low, float low_end, float high, float high_end) {   // the upper is over the lower at both ends
    if (level >= (high_end < high ? high : high_end)) return 2;
    if (high < low_end) return level > low_end ? 3 : level > high ? 2 : level > low;
    if (high_end < low) return level > low ? 3 : level > high_end ? 2 : level > low_end;
    if (level > high || level > high_end) return 3;
    if (level > (low_end < low ? low : low_end)) return 2;
    return level > low || level > low_end;
}
int strip_cut_when_crossed(float level, float cross, float low, float high) {   // they cross on the way, so there is only this end
    if (level >= (high < cross ? cross : high)) return 1;
    if (cross > high) return level >= high ? 2 : level > low;
    if (cross > low) return level >= cross ? 2 : level > low;
    return level >= low ? 2 : level > cross;
}
void __fastcall strip_cut(int32_t *corners, int32_t *triangles, float level, float low, float low_end, float high, float high_end) {
    g_repeats_zzc++;
    const bool is_over = high > low, is_over_at_end = high_end > low_end;
    int made = 0;
    if (is_over && is_over_at_end) made = strip_cut_when_apart(level, low, low_end, high, high_end);
    else if (is_over || is_over_at_end) {
        const Exact rises = (Exact)low_end - low, opens = (rises - high_end) + high;
        if (!(__builtin_fabsl(opens) > 1e-6f)) return;
        const float cross = kept((((Exact)high - low) / opens) * rises + low);
        made = is_over ? strip_cut_when_crossed(level, cross, low, high) : strip_cut_when_crossed(level, cross, low_end, high_end);
    }
    if (made) *corners += made + 2, *triangles += made;
}

// ---- 0xcd9840: when, on its way, a ball first touches a triangle, and which way it is pushed off ---------------------------------------------------------
constexpr float NEVER = 2;
float times(const Point &a, const Point &b, int order) {   // one along the other
    const Exact x = (Exact)a.x * b.x, y = (Exact)a.y * b.y, z = (Exact)a.z * b.z;
    return kept(order == 201 ? (z + x) + y : order == 12 ? (x + y) + z : (y + z) + x);
}
struct Swept {
    float near_it, near_by_way, way_squared;   // from the triangle's corner to the ball: squared, along its way; and the way itself
    float reach_squared;
    float *when;

    // the first time at which it is as near as it reaches: a root of the usual kind
    static bool first_time(float a, Exact half_b, Exact ac, Exact &time, bool may_only_touch) {
        const float half_b_kept = kept(half_b);
        const Exact under = half_b * half_b_kept - ac;
        if (!(under >= 0)) return false;
        const float its_root = kept(root(under));
        if (!((Exact)its_root + a >= -(Exact)half_b_kept)) return false;
        if (!(may_only_touch ? half_b_kept <= its_root : half_b_kept < its_root)) return false;
        time = -(((Exact)its_root + half_b_kept) / a);
        if (time < 0) time = 0;
        return true;
    }
    // where along an edge it touches, 0 to 1; or -1
    Exact edge(float length, float along, float along_way, Exact near_there, Exact way_there) const {
        const float a = kept((Exact)way_squared * length - (Exact)along_way * along_way);
        const Exact c = (near_there - reach_squared) * length - (Exact)along * along;
        if (__builtin_fabsl(a) > 0) {
            Exact time;
            if (!first_time(a, way_there * length - (Exact)along_way * along, c * a, time, true) || !(time < *when)) return -1;
            const Exact place = (Exact)along_way * time + along;
            if (!(place >= 0) || !(kept(place) <= length)) return -1;
            *when = kept(time);
            return (Exact)kept(place) / length;
        }
        if (!(c <= 0)) return -1;   // it goes along the edge, too far from it
        if (__builtin_fabsl(way_squared) < 1e-6f) {
            const Exact share = (Exact)along / length;
            if (!(share >= 0) || !(share <= 1)) return -1;
            *when = 0;
            return share;
        }
        const Exact by = 1.0f / (Exact)along_way;
        float starts = kept(-((Exact)along * by));
        Exact ends = ((Exact)length - along) * by;
        if (starts > ends) {
            const float was = starts;
            starts = kept(ends), ends = was;
        }
        if (!(starts <= 1) || !(ends >= 0)) return -1;
        const float time = starts < 0 ? 0 : starts;
        if (!(time < *when)) return -1;
        *when = time;
        return ((Exact)time * along_way + along) / length;
    }
    bool corner(Exact near_there, Exact way_there) const {
        Exact time;
        if (!first_time(way_squared, way_there, (near_there - reach_squared) * way_squared, time, false) || !(time < *when)) return false;
        *when = kept(time);
        return true;
    }
};
bool __fastcall ball_touches(const Point *middle, const Point *way, float reach, const Point *corner, const Point *edge, const Point *other, Point *to, float *when) {
    g_repeats_zzc++;
    const Point off = {kept((Exact)middle->x - corner->x), kept((Exact)middle->y - corner->y), kept((Exact)middle->z - corner->z)};
    const float reach_squared = kept((Exact)reach * reach);
    const auto middle_then = [&] {
        const Exact t = *when;
        return Whole3{t * way->x + middle->x, kept((Exact)kept(t * way->y) + middle->y), kept((Exact)kept(t * way->z) + middle->z)};
    };

    // its plane
    const Exact nx = (Exact)other->z * edge->y - (Exact)edge->z * other->y, ny = (Exact)edge->z * other->x - (Exact)edge->x * other->z, nz = (Exact)edge->x * other->y - (Exact)other->x * edge->y;
    const float over = kept((nz * off.z + ny * off.y) + nx * off.x), reach_there = kept(((nz * nz + ny * ny) + nx * nx) * reach_squared);
    if ((Exact)over * over < reach_there) *when = 0;
    else {
        const Exact goes = (nz * way->z + ny * way->y) + nx * way->x;
        if (goes * over >= 0) return false;
        const float side = over < 0 ? -1.0f : 1.0f;
        const Exact time = (root(reach_there) * side - over) / goes;
        *when = kept(time);
        if (!(time < 1)) return false;
    }

    // where on it: by its two edges
    const float along_edge = times(off, *edge, 201), along_other = times(off, *other, 12), edge_way = times(*way, *edge, 201), other_way = times(*way, *other, 201);
    const float edge_squared = times(*edge, *edge, 12), both = times(*edge, *other, 201), other_squared = times(*other, *other, 12);
    const float p = kept((Exact)edge_way * *when + along_edge), q = kept((Exact)*when * other_way + along_other);
    const float by = kept(1.0f / ((Exact)other_squared * edge_squared - (Exact)both * both));
    const Exact on_edge = ((Exact)p * other_squared - (Exact)q * both) * by, on_other = ((Exact)q * edge_squared - (Exact)p * both) * by;
    if (on_edge >= 0 && on_other >= 0 && on_edge + on_other < 1) {
        const Exact x = ((Exact)kept(on_edge * edge->x) + corner->x) + kept(on_other * other->x);
        const float y = kept((Exact)kept((Exact)kept(on_edge * edge->y) + corner->y) + kept(on_other * other->y));
        const float z = kept((Exact)kept(on_edge * edge->z + corner->z) + kept(on_other * other->z));
        const Whole3 then = middle_then();
        const Exact dx = then.x - x, dy = then.y - y, dz = then.z - z, length = root((dx * dx + dz * dz) + dy * dy);
        if (length == 0) *to = {kept(dx), kept(dy), 1};
        else {
            const Exact each = 1.0f / length;
            *to = {kept(dx * each), kept(dy * each), kept(dz * each)};
        }
        return true;
    }

    // or on what is round it: the edges it is past, then the corners
    const Swept swept = {times(off, off, 120), times(off, *way, 201), times(*way, *way, 120), reach_squared, when};
    *when = NEVER;
    const Exact near_it = swept.near_it, sum = on_edge + on_other;
    const Exact near_edge_end = ((near_it - along_edge) - along_edge) + edge_squared, near_other_end = ((near_it - along_other) - along_other) + other_squared;
    const auto touches_at = [&](const Point &e, Exact share) { *to = {kept((Exact)kept(share * e.x) + corner->x), kept((Exact)kept(share * e.y) + corner->y), kept(share * e.z + corner->z)}; };
    if (on_other < 0) {
        const Exact share = swept.edge(edge_squared, along_edge, edge_way, near_it, swept.near_by_way);
        if (share >= 0) touches_at(*edge, share);
    }
    if (on_edge < 0) {
        const Exact share = swept.edge(other_squared, along_other, other_way, near_it, swept.near_by_way);
        if (share >= 0) touches_at(*other, share);
    }
    if (sum > 1) {
        const float length = kept((((Exact)other_squared - both) - both) + edge_squared), its_way = kept((Exact)other_way - edge_way);
        const float along = kept((((Exact)along_other - along_edge) - both) + edge_squared);
        const Exact share = swept.edge(length, along, its_way, near_edge_end, (Exact)swept.near_by_way - edge_way);
        if (share >= 0) {
            const Exact rest = 1.0f - share;
            *to = {kept((rest * edge->x + corner->x) + kept(share * other->x)), kept((Exact)kept((Exact)kept(rest * edge->y) + corner->y) + kept(share * other->y)),
                   kept((Exact)kept((Exact)kept(rest * edge->z) + corner->z) + kept(share * other->z))};
        }
    }
    const bool is_past = kept(sum) > 1;
    if ((on_edge < 0 || on_other < 0) && swept.corner(near_it, swept.near_by_way)) *to = *corner;
    if ((on_other < 0 || is_past) && swept.corner(near_edge_end, (Exact)swept.near_by_way - edge_way))
        *to = {kept((Exact)corner->x + edge->x), kept((Exact)corner->y + edge->y), kept((Exact)corner->z + edge->z)};
    if ((on_edge < 0 || is_past) && swept.corner(near_other_end, (Exact)swept.near_by_way - other_way))
        *to = {kept((Exact)corner->x + other->x), kept((Exact)corner->y + other->y), kept((Exact)corner->z + other->z)};
    if (!(*when > -1e-4f) || !(*when < 1.0001f)) return false;

    const Whole3 then = middle_then();
    const Exact dx = then.x - to->x, dy = then.y - to->y, dz = then.z - to->z, length = root((dz * dz + dy * dy) + dx * dx);
    if (length == 0) *to = {kept(dx), kept(dy), 1};
    else {
        const Exact each = 1.0f / length;
        *to = {kept(dx * each), kept(dy * each), kept(dz * each)};
    }
    return true;
}

// ---- 0x9f2f20: the handles by which a thing is moved: its three axes, the corner between each two, and a mark in the middle ---------------------------------
struct Handles {
    uint8_t unknown[0x10];
    Matrix4 stands;
    uint32_t unknown_two;
    uint32_t mark;
    uint8_t *of;
    uint32_t chosen;
};
static_assert(__builtin_offsetof(Handles, mark) == 0x54 && __builtin_offsetof(Handles, chosen) == 0x5c);
void __fastcall handles_drawn(Handles *self) {
    g_repeats_zzc++;
    float rows[4][4];
    tell(0x9eea50, self->of, &self->stands, rows);
    const float size = field<float>(self->of, 0x198);
    void *const lines = singleton<void *>(0x481560);
    uint32_t colours[] = {0xff000000, 0xffff0000, 0xff0000ff, 0xff00c000, 0xffc0c000, 0xffc0c000, 0xffc0c000};
    colours[self->chosen] |= 0xa0a0a0;

    const Point middle = {rows[3][0], rows[3][1], rows[3][2]};
    const auto line = [&](const Point &from, const Point &to, uint32_t colour) { tell(0x481620, lines, &from, &to, colour, colour); };
    const auto out = [&](int a, Exact by_a, int b, Exact by_b, int c) {   // so far along two of the axes, and not at all along the third
        const auto its = [&](int i) { return kept((((Exact)rows[a][i] * by_a + (Exact)rows[b][i] * by_b) + rows[3][i]) + (Exact)rows[c][i] * 0.0f); };
        return Point{its(0), its(1), its(2)};
    };
    line(middle, out(0, size, 1, 0, 2), colours[1]);
    line(middle, out(1, size, 0, 0, 2), colours[2]);
    line(middle, out(2, size, 0, 0, 1), colours[3]);
    const Exact half = (Exact)size * 0.5f;
    static constexpr struct { uint8_t a, b, c, colour; } CORNERS[] = {{0, 1, 2, 4}, {0, 2, 1, 5}, {1, 0, 2, 4}, {1, 2, 0, 6}, {2, 0, 1, 5}, {2, 1, 0, 6}};
    for (const auto &its : CORNERS) line(out(its.a, half, its.b, 0, its.c), out(its.a, half, its.b, half, its.c), colours[its.colour]);

    const Exact by = (Exact)size * 0.16666667f;
    Matrix4 place;
    for (int c = 0; c < 4; c++) {
        for (int r = 0; r < 3; r++) place.m[r][c] = kept(by * self->stands.m[r][c]);
        place.m[3][c] = self->stands.m[3][c];
    }
    void *const drawn = ((void *(__cdecl *)())0xcec500)();
    tell(0xcf0400, tell<void *>(0xcec560, drawn, at(0x1341ca8 + self->mark * 0x1c), 0u, (void *)0x10f2fa0), &place, (void *)0x1341c90, 0u, 1.0f, 0u);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x49ee80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0xd9, 0x45};
REWRITE("RepeatsZZC::NoiseAt", 0x49ee80, first_0x49ee80, (&noise_at), &g_repeats_zzc);
static const uint8_t first_0x49f810[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0xb8, 0x04, 0x41, 0x00, 0x00, 0xe8, 0x50, 0xdf};
REWRITE("RepeatsZZC::NoiseSheetMade", 0x49f810, first_0x49f810, (&noise_sheet_made), &g_repeats_zzc);
static const uint8_t first_0xcd1660[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x34, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZC::MeshBetween", 0xcd1660, first_0xcd1660, (&mesh_between), &g_repeats_zzc);
static const uint8_t first_0x95e900[] = {0x51, 0xd9, 0x44, 0x24, 0x14, 0x53, 0xd8, 0x5c, 0x24, 0x10, 0x56, 0x57, 0xdf, 0xe0};
REWRITE("RepeatsZZC::StripCut", 0x95e900, first_0x95e900, (&strip_cut), &g_repeats_zzc);
static const uint8_t first_0xcd9840[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0xd9, 0x01};
REWRITE("RepeatsZZC::BallTouches", 0xcd9840, first_0xcd9840, (&ball_touches), &g_repeats_zzc);
static const uint8_t first_0x9f2f20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZC::HandlesDrawn", 0x9f2f20, first_0x9f2f20, (&handles_drawn), &g_repeats_zzc);
