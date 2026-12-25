// Long functions of sums written out, once more: strips of ground, the handle things are moved by, a guide of lines, light thrown on a sheet.
#include "exact_math.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zq;

struct Point {
    float x, y, z;
    float operator[](int i) const { return (&x)[i]; }
};
struct Point4 {
    float x, y, z, w;
    float operator[](int i) const { return (&x)[i]; }
    operator Point() const { return {x, y, z}; }
};

// the sum of four products, a row by a column, added in the order the digits give
template <class Row> Exact product(const char *order, const Row &row, const float *column, int step = 4) {
    const auto part = [&](char k) { return (Exact)row[k - '0'] * column[(k - '0') * step]; };
    return ((part(order[0]) + part(order[1])) + part(order[2])) + part(order[3]);
}

// the game's object for the ground, made ready to be looked at
uint8_t *ground_ready() {
    uint8_t *const ground = singleton<uint8_t *>(0x40a090);
    if (!(field(ground, 0x2c) & 1)) of(0x800860, ground);
    return ground;
}

// ---- strips ---------------------------------------------------------------------------------------------------------------------------------
// 0x434070: a strip a little above one edge of a square of ground, for a list of what is to be drawn. Its ends are cut to where the other two
// corners are; how much, four numbers in the game's data say.
struct Strip {
    Point corners[4];
    float across[4][2];
};
struct Strips {
    Strip *all;
    uint32_t unknown;
    int32_t count;
};
static_assert(sizeof(Strip) == 0x50);
float cut(int i) { return at<float>(0x10ec6e4 + i * 4); }   // 0.1, 0.4, 0.6, 0.9

// a point a little (`by`) towards both others; `is_last`: the game has rounded their sum there
Point between(const Point &from, const Point &b, const Point &c, float by, bool is_last) {
    const Exact stays = 1.0f - ((Exact)by + by);
    const auto one = [&](int axis) {
        Exact both = (Exact)c[axis] + b[axis];
        if (axis == 0 || (axis == 2 && is_last)) both = kept(both);
        const Exact moved = axis == 2 ? both * by : (Exact)kept(both * by);
        return kept(kept(from[axis] * stays) + moved);
    };
    return {one(0), one(1), one(2)};
}
// one with a share of each other, `rounded`: which of the two is a float before the sum of x is
Point shared(const Point &from, const Point &b, const Point &c, float of_b, float of_c, bool is_b_first) {
    const Exact stays = ((Exact)1.0f - cut(0)) - cut(1);
    const auto one = [&](int axis) {
        const Exact its = from[axis] * stays, more = (Exact)b[axis] * of_b;
        const Exact two = axis ? (Exact)kept((Exact)kept(its) + kept(more)) : is_b_first ? more + kept(its) : its + kept(more);
        return kept(two + kept((Exact)c[axis] * of_c));
    };
    return {one(0), one(1), one(2)};
}
void __stdcall strip_added(Strips *to, uint32_t square, uint32_t turned, uint32_t edge) {
    g_repeats_zq++;
    uint8_t *const ground = tell<uint8_t *>(0x71b370, singleton(0x40a010), square, 0u);
    if (!ground) return;
    Point4 corners[4];
    for (Point4 &corner : corners) corner.w = 3.4028234663852886e38f;
    ask(ground, 0x24, corners, field(ground_ready(), 0x54));
    float above = 0.01f;
    const uint8_t kind = field<uint8_t>(ground, 0x8b);
    if (kind == 1 || kind == 2) above = ask(ground, 0x30) == 1 || ask(ground, 0x30) == 2 ? 0.2f : 0.1f;

    const Point &b = corners[1], &c = corners[2], &from = corners[edge == 3 ? 3 : 0];
    Point its[4] = {};
    if (edge == 0 || edge == 3) {
        its[0] = between(from, b, c, cut(edge ? 1 : 0), false);
        its[1] = shared(from, b, c, cut(1), cut(0), false);
        its[2] = shared(from, b, c, cut(0), cut(1), true);
        its[3] = between(from, b, c, cut(edge ? 0 : 1), true);
    } else if (edge < 3) {
        const float of_b = cut(edge == 1 ? 2 : 0), of_c = cut(edge == 1 ? 0 : 2);
        const Exact stays = ((Exact)1.0f - cut(0)) - cut(2);
        const auto end = [&](const Point &p, Exact stays, bool is_last) {
            const auto part = [&](const Point &q, int axis, float by, bool is_exact) { return is_exact && !is_last ? (Exact)q[axis] * by : (Exact)kept((Exact)q[axis] * by); };
            return Point{kept((Exact)kept(p.x * stays + part(b, 0, of_b, true)) + part(c, 0, of_c, false)),
                         kept((Exact)kept((Exact)kept(p.y * stays) + part(b, 1, of_b, true)) + part(c, 1, of_c, false)),
                         kept((Exact)kept((Exact)kept(p.z * stays) + part(b, 2, of_b, false)) + part(c, 2, of_c, true))};
        };
        const auto two = [](Exact p, Exact q) { return kept((Exact)kept(p) + kept(q)); };
        const float b_then = cut(edge == 1 ? 3 : 1), c_then = cut(edge == 1 ? 1 : 3);
        its[0] = end(corners[0], stays, false);
        its[1] = {kept((Exact)c.x * of_c + (Exact)b.x * b_then), two((Exact)b.y * b_then, (Exact)c.y * of_c), two((Exact)b.z * b_then, (Exact)c.z * of_c)};
        its[2] = {kept((Exact)c.x * c_then + kept((Exact)b.x * of_b)), two((Exact)b.y * of_b, (Exact)c.y * c_then), two((Exact)b.z * of_b, (Exact)c.z * c_then)};
        its[3] = end(corners[3], kept(stays), true);
    }
    static const uint8_t ACROSS[4][4][2] = {{{0, 0}, {1, 0}, {0, 1}, {1, 1}}, {{0, 1}, {0, 0}, {1, 1}, {1, 0}}, {{1, 0}, {1, 1}, {0, 0}, {0, 1}}, {{1, 1}, {0, 1}, {1, 0}, {0, 0}}};
    Strip &strip = to->all[to->count++];
    for (int i = 0; i < 4; i++) {
        strip.corners[i] = {its[i].x, kept((Exact)its[i].y + above), its[i].z};
        if (turned < 4)
            for (int k = 0; k < 2; k++) strip.across[i][k] = ACROSS[turned][i][k];
    }
}

// ---- the handle ------------------------------------------------------------------------------------------------------------------------------
// What things are moved by: three arrows and, between each two, a square.
struct Matrix {
    Point4 rows[4];
};
struct HandleLook {
    uint8_t unknown[0x198];
    float size;
    uint32_t unknown_19c, axes;
};
struct Handle {
    enum : uint32_t { NONE, FIRST_ARROW, OF_THE_SQUARES = 4 };
    uint8_t unknown[0x10];
    Matrix place;
    uint8_t unknown_50[8];
    HandleLook *look;
    uint32_t held;
};
static_assert(__builtin_offsetof(HandleLook, axes) == 0x1a0 && __builtin_offsetof(Handle, look) == 0x58);

// 0x9eea50: which way the handle points: as the camera does, as the thing does or as the world does
void __thiscall handle_axes(const HandleLook *look, const Matrix *thing, Matrix *to) {
    g_repeats_zq++;
    enum : uint32_t { OF_THE_CAMERA = 1, OF_THE_THING = 2, OF_THE_WORLD = 4 };
    if (look->axes == OF_THE_THING) {
        *to = *thing;
        return;
    }
    if (look->axes != OF_THE_CAMERA && look->axes != OF_THE_WORLD) return;
    const float x = thing->rows[3].x, y = thing->rows[3].y, z = thing->rows[3].z;
    if (look->axes == OF_THE_CAMERA) {
        const uint8_t *game = at<const uint8_t *>(0x13429a8);
        if (!game) game = singleton<const uint8_t *>(0xa63450);
        const uint8_t *camera = *(const uint8_t *const *)(game + 0x48);
        if (!camera) camera = game + 0x200;
        const Point4 *const its = (const Point4 *)(camera + 0x120);
        const Point axes[3] = {its[0], its[1], its[2]};
        for (int i = 0; i < 3; i++) (Point &)to->rows[i] = axes[i], to->rows[i].w = 0;
    } else {
        for (int i = 0; i < 3; i++) to->rows[i] = {i == 0 ? 1.0f : 0.0f, i == 1 ? 1.0f : 0.0f, i == 2 ? 1.0f : 0.0f, 0};
    }
    to->rows[3] = {x, y, z, 1};
}

// 0x9f1fa0: where a line meets one of the handle's squares, the one along `u` and `v`; `off` stays far when it does not
void __thiscall square_met(const Handle *handle, const Point *normal, const Point *u, const Point *v, const Matrix *place, const Point *way, const Point *eye, float *off, Point *met) {
    g_repeats_zq++;
    *off = 1e7f;
    if (((Exact)normal->y * way->y + (Exact)normal->z * way->z) + (Exact)way->x * normal->x == 0) return;
    Point4 turn[3];
    (Point &)turn[0] = *u, (Point &)turn[1] = *v, (Point &)turn[2] = {-way->x, -way->y, -way->z};
    of(0xbee0c0, turn);
    const Point4 &from = place->rows[3];
    const float x = kept((Exact)eye->x - from.x);
    const Exact y = (Exact)eye->y - from.y, z = (Exact)eye->z - from.z;
    const float along_u = kept((Exact)kept((Exact)x * turn[0].x + turn[1].x * y) + kept(turn[2].x * z));
    const float along_v = kept(((Exact)kept((Exact)x * turn[0].y) + turn[1].y * y) + kept(turn[2].y * z));
    const float along = kept((Exact)kept((Exact)kept((Exact)x * turn[0].z) + kept(turn[1].z * y)) + turn[2].z * z);
    if (!(along_u > 0)) return;
    const float half = kept((Exact)handle->look->size * 0.5f);
    if (!(along_u < half) || !(along_v > 0) || !(along_v < half)) return;
    const auto one = [&](int axis) { return kept((Exact)kept((Exact)along_u * (*u)[axis]) + kept((Exact)along_v * (*v)[axis])); };
    const Point its = {kept((Exact)along_v * v->x + (Exact)along_u * u->x), one(1), one(2)};
    *met = its;
    *off = along;
}

// 0x9f21d0: what of the handle a line from the eye meets first: an arrow near its point, or a square
uint32_t __thiscall handle_met(Handle *handle, const Point *way, const Point *eye, Point *axis, uint32_t *is_arrow, Point *where, uint8_t is_held) {
    g_repeats_zq++;
    const float size = handle->look->size, thick = kept((Exact)size * 0.125f), point = kept((Exact)size - thick);
    Matrix axes;
    tell(0x9eea50, handle->look, &handle->place, &axes);
    const float close = kept((Exact)thick * thick);
    // a point given by how far along each axis it is: the game multiplies by the zeros too
    const auto place = [&](int on, float by, int i) {
        const auto share = [&](int k) { return kept((Exact)axes.rows[k][i] * (k == on ? by : 0.0f)); };
        return kept((Exact)kept((Exact)share(0) + share(1)) + share(2));
    };
    uint32_t met = Handle::NONE;
    float nearest = 1e6f;
    const auto is_met = [&](uint32_t part, int on) {
        met = part;
        const Point its = {place(on, 1, 0), place(on, 1, 1), place(on, 1, 2)};
        *axis = its;
        *is_arrow = part < Handle::OF_THE_SQUARES;
    };
    for (int on = 0; on < 3; on++) {
        const int second = on == 0 ? 1 : 0, third = on == 2 ? 1 : 2;
        const auto tip = [&](int i) {
            const Exact out = (Exact)axes.rows[on][i] * point;
            return (((on == 0 && i == 0 ? (Exact)kept(out) : out) + axes.rows[3][i]) + kept((Exact)axes.rows[second][i] * 0.0f)) + kept((Exact)axes.rows[third][i] * 0.0f);
        };
        const Exact x = kept(tip(0) - eye->x), y = tip(1) - eye->y, z = (Exact)kept(tip(2)) - eye->z;
        const Exact along_x = x * way->x, along_y = y * way->y, along_z = z * way->z;
        const float along = kept(on == 1 ? (along_x + along_z) + along_y : (along_z + along_y) + along_x);
        const Exact off = on == 2 ? squared<21>(x, y, z) : squared<210>(x, y, z);
        if (!(off - (Exact)along * along < close) || !(along < nearest)) continue;
        is_met(Handle::FIRST_ARROW + on, on);
        nearest = along;
        const Point its = {place(on, point, 0), place(on, point, 1), place(on, point, 2)};
        *where = its;
    }
    for (int on = 0; on < 3; on++) {   // the square across each axis
        const Point normal = axes.rows[on], u = axes.rows[(on + 1) % 3], v = axes.rows[(on + 2) % 3];
        float along;
        Point its;
        tell(0x9f1fa0, handle, &normal, &u, &v, &axes, way, eye, &along, &its);
        if (!(along < nearest)) continue;
        is_met(Handle::OF_THE_SQUARES + 2 - on, on);
        nearest = along;
        *where = its;
    }
    if (is_held) handle->held = met;
    return met;
}

// ---- a guide ---------------------------------------------------------------------------------------------------------------------------------
// 0x4bc500: an arrow and a triangle over what is being put down, from eight points turned with it.
struct Guide {
    uint8_t unknown[0x2e0];
    void *square;
    uint32_t unknown_2e4[3];
    float arrow[4][4], triangle[4][4];
    uint8_t is_allowed, unknown_371[0x2b];
    uint32_t turned;
};
static_assert(__builtin_offsetof(Guide, arrow) == 0x2f0 && __builtin_offsetof(Guide, is_allowed) == 0x370 && __builtin_offsetof(Guide, turned) == 0x39c);

void line(const Point &from, const Point &to, uint32_t colour) { tell(0x481620, singleton(0x481560), &from, &to, colour, colour); }

struct Turned {   // four points, x of the first two not rounded
    Exact x[2];
    float rest[4][3];
    Turned(const float (&points)[4][4], const float (&by)[4][4], const char *const (&orders)[4][2]) {
        for (int p = 0; p < 4; p++) {
            for (int axis = 0; axis < 3; axis++) {
                const Exact its = product(orders[p][axis != 0], points[p], &by[0][axis]);
                if (axis == 0 && p < 2) x[p] = its;
                rest[p][axis] = kept(its);
            }
        }
    }
    Exact operator()(int p, int axis) const { return axis == 0 && p < 2 ? x[p] : (Exact)rest[p][axis]; }
};
void __fastcall guide_drawn(const Guide *guide) {
    g_repeats_zq++;
    const int32_t turns = (of<int32_t>(0x59a2d0, (const void *)(uintptr_t)guide->turned) + 2) % 4;
    Point4 place, turn[4];
    place.w = 3.4028234663852886e38f;
    tell(0x843c30, guide->square, &place);
    const Point4 *const rows = of<const Point4 *>(0xbc5d50, turn, turns);
    float by[4][4];
    for (int k = 0; k < 4; k++)
        for (int axis = 0; axis < 3; axis++) by[k][axis] = (k < 3 ? rows[k] : place)[axis];

    static const char *const ARROW[4][2] = {{"2103", "2031"}, {"0213", "2031"}, {"1320", "1203"}, {"3210", "2031"}};
    const Turned a(guide->arrow, by, ARROW);
    enum { SIDE, UP, BACK, MIDDLE };
    // a part of the second that is added last, rounded unless it is x
    const auto part = [](const Turned &of, int axis, float share) { return axis ? (Exact)kept(of(UP, axis) * share) : of(UP, axis) * share; };
    const auto point = [](auto one) { return Point{kept(one(0)), kept(one(1)), kept(one(2))}; };
    const auto none = [](const Turned &of, int axis) { return axis ? (Exact)kept(of(SIDE, axis) * 0.0f) : of(SIDE, axis) * 0.0f; };
    const auto low = [&](int axis) {
        const Exact its = a(BACK, axis) * 0.6f + part(a, axis, 0.2f);
        return axis ? (Exact)kept(its) : its;
    };
    const Point tail = point([&](int axis) { return ((a(MIDDLE, axis) - a(BACK, axis) * 1.0f) + none(a, axis)) + part(a, axis, 0.2f); });
    const Point head = point([&](int axis) { return ((a(MIDDLE, axis) + a(BACK, axis)) + none(a, axis)) + part(a, axis, 0.2f); });
    const Point left = point([&](int axis) { return (a(MIDDLE, axis) - a(SIDE, axis) * 0.25f) + low(axis); });
    const Point right = point([&](int axis) { return (a(SIDE, axis) * 0.25f + a(MIDDLE, axis)) + low(axis); });
    line(tail, head, ~0u), line(head, left, ~0u), line(head, right, ~0u);

    static const char *const TRIANGLE[4][2] = {{"0132", "1023"}, {"1320", "1203"}, {"3210", "2031"}, {"1023", "1203"}};
    const Turned t(guide->triangle, by, TRIANGLE);
    const auto back = [&](int axis) {
        const Exact its = part(t, axis, 0.2f) - t(BACK, axis) * 0.7f;
        return axis ? (Exact)kept(its) : its;
    };
    const Point front = point([&](int axis) { return ((t(BACK, axis) + t(SIDE, axis)) * 0.0f + t(MIDDLE, axis)) + part(t, axis, 0.2f); });
    const Point one = point([&](int axis) { return (t(SIDE, axis) * 0.5f + t(MIDDLE, axis)) + back(axis); });
    const Point other = point([&](int axis) { return (t(MIDDLE, axis) - t(SIDE, axis) * 0.5f) + back(axis); });
    const uint32_t colour = guide->is_allowed ? 0xff00ff00 : 0xffff0000;
    line(front, one, colour), line(one, other, colour), line(other, front, colour);
}

// ---- thrown light ----------------------------------------------------------------------------------------------------------------------------
// 0xc9d530: the next of a sheet's lights: what the device needs to draw its shadow. False after the last.
struct Thrown {
    uint8_t unknown[0xc];
    uint32_t place;   // three to a picture, one in each colour
    float strength;
    uint8_t unknown_14[0xec];
    float from[4][4], lens[4][4];
};
static_assert(__builtin_offsetof(Thrown, from) == 0x100);
struct Sheet {
    uint8_t unknown[0x4c];
    Node *next;
    uint8_t unknown_50[0xc];
    void **pictures;
    uint8_t unknown_60[0xc];
    uint32_t drawn_by, given_to;
};
static_assert(__builtin_offsetof(Sheet, pictures) == 0x5c && __builtin_offsetof(Sheet, given_to) == 0x70);

uint8_t __thiscall next_thrown(Sheet *sheet, void *device) {
    g_repeats_zq++;
    const Node *const node = sheet->next;
    if (!node) return false;
    const Thrown &it = *(const Thrown *)node->value;
    sheet->next = node->next->next ? node->next : nullptr;

    const uint32_t picture = it.place / 3, colour = it.place % 3;
    const float strength = it.strength <= 0 ? 0 : it.strength < 1 ? it.strength : 1;
    const uint32_t shade = (uint32_t)whole(((Exact)strength + 1.0f) * 0.5f * 255.0f) << (16 - colour * 8) | (0x7f7f7f & ~(0xffu << (16 - colour * 8))) | 0x7f000000;

    float seen[4][4];
    const float *const given = ask<const float *>(device, 0xb4, 1u);
    for (int i = 0; i < 16; i++) seen[i / 4][i % 4] = given[i];
    of(0xc1fc30, seen);   // (turned round)

    // what is seen as the light sees it; the first numbers of each product are not rounded before they are used
    static const char *const SEEN[4][4] = {{"3102", "2103", "3201", "3120"}, {"1203", "1320", "3201", "0123"}, {"2031", "1302", "3201", "1230"}, {"2031", "1302", "3201", "1230"}};
    static const char *const THROWN[4][4] = {{"2031", "0132", "3201", "1023"}, {"2310", "1302", "3201", "1230"}, {"2310", "1302", "3201", "1230"}, {"2310", "1302", "3201", "1230"}};
    Exact by_light[4][4], on_lens[4][4];
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) {
            const Exact its = product(SEEN[r][c], seen[r], &it.from[0][c]);
            by_light[r][c] = r == 0 && c < 2 ? its : (Exact)kept(its);
        }
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) {
            const Exact its = product(THROWN[r][c], by_light[r], &it.lens[0][c]);
            on_lens[r][c] = r == 0 && c < 3 ? its : (Exact)kept(its);
        }

    // where on the picture that is, and how far off as a place in a row of shades (the zeros are the game's own)
    float on_picture[4][4], depth[4][4];
    const float per_depth = kept((Exact)it.lens[2][2] + 0.0078125f), nearest = it.lens[3][2];
    for (int r = 0; r < 4; r++) {
        const Exact *const p = on_lens[r], *const q = by_light[r];
        const Exact half = r ? p[3] * 0.5f : (Exact)kept(p[3] * 0.5f);
        const float x = kept(p[0] * 0.0f), y = kept(p[1] * 0.0f), z = kept(p[2] * 0.0f);
        on_picture[r][0] = kept(((p[0] * 0.5f + y) + z) + half);
        on_picture[r][1] = kept(((x - p[1] * 0.5f) + z) + half);
        on_picture[r][2] = on_picture[r][3] = kept(((x + y) + z) + p[3]);
        const Exact none = r == 1 ? (q[1] + q[0]) * 0.0f : q[0] * 0.0f + q[1] * 0.0f;
        depth[r][0] = kept((q[3] * nearest + q[2] * per_depth) + none);
        depth[r][1] = kept((q[2] * 0.5f + q[3] * 0.0f) + none);
        depth[r][2] = kept((q[3] * 0.0f + none) + q[2]);
        depth[r][3] = kept((q[2] * 0.0f + none) + q[3]);
    }

    const uint32_t drawn_by = sheet->drawn_by;
    void *const of_picture = of<void *>(0xbfc470, sheet->pictures[picture]);
    uint32_t settings[0x24];
    const uint8_t no = 0;
    void *const its = tell<void *>(0xc9d0f0, settings, &of_picture, &drawn_by, &shade, on_picture, depth, &no, &no, &no, &no, &no, &no, &no, &no, &no, &no, &no);
    ask(device, 0xb0, sheet->given_to, its);
    return true;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x434070[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZQ::StripAdded", 0x434070, first_0x434070, (&strip_added), &g_repeats_zq);
static const uint8_t first_0x9eea50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x5c, 0x8b, 0x81, 0xa0, 0x01, 0x00};
REWRITE("RepeatsZQ::HandleAxes", 0x9eea50, first_0x9eea50, (&handle_axes), &g_repeats_zq);
static const uint8_t first_0x9f1fa0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZQ::SquareMet", 0x9f1fa0, first_0x9f1fa0, (&square_met), &g_repeats_zq);
static const uint8_t first_0x9f21d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0x8b, 0x41};
REWRITE("RepeatsZQ::HandleMet", 0x9f21d0, first_0x9f21d0, (&handle_met), &g_repeats_zq);
static const uint8_t first_0x4bc500[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf8, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZQ::GuideDrawn", 0x4bc500, first_0x4bc500, (&guide_drawn), &g_repeats_zq);
static const uint8_t first_0xc9d530[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x02, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZQ::NextThrown", 0xc9d530, first_0xc9d530, (&next_thrown), &g_repeats_zq);
