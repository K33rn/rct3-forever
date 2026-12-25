// A chain of joints that reaches for a point, the skirt round a piece of water, where a track's end is and faces, and how high a thing stands on its square.
#include "land_heights.h"
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzg;

struct Point { float x, y, z; };
struct Point4 { float x, y, z, unknown; };
struct Vector { Exact x, y, z; };
enum : int { XZ_Y = 201, ZY_X = 210 };
Exact sine(Exact v) { __asm__("fsin" : "+t"(v)); return v; }
Exact cosine(Exact v) { __asm__("fcos" : "+t"(v)); return v; }
Exact angle_of(Exact up, Exact along) {
    __asm__("fpatan" : "=t"(along) : "0"(along), "u"(up) : "st(1)");
    return along;
}
template <typename A, typename B> Vector from_to(const A &a, const B &b) { return {(Exact)b.x - a.x, (Exact)b.y - a.y, (Exact)b.z - a.z}; }
template <int ORDER> Exact length_of(const Vector &v) { return root(squared<ORDER>(v.x, v.y, v.z)); }

// ---- 0xc23870: joints bent, one by one from the first, so that the last ends where it is wanted; then all turned the way there ----------------------------
struct Joint {
    float unknown[4];
    Point4 own[3];     // turned from the one before
    float place[4];    // from the one before
    Point4 turned[3];
    Point4 at, way;    // `way`: to the next one
    float length, distance, unknown_two[2];   // to the next, and from the first to the next
};
static_assert(sizeof(Joint) == 0xb0 && __builtin_offsetof(Joint, at) == 0x80);
// the way from a joint to the next, and how far that is from the first
template <int ORDER> void joint_faces(Joint &joint, const Point &next, const Joint &first) {
    const Vector way = from_to(joint.at, next);
    joint.way.x = kept(way.x), joint.way.y = kept(way.y), joint.way.z = kept(way.z);
    const Exact length = root(squared<ZY_X>(joint.way.x, joint.way.y, joint.way.z)), by = 1.0f / length;
    joint.length = kept(length), joint.way.x = kept(by * joint.way.x), joint.way.y = kept(by * joint.way.y), joint.way.z = kept(by * joint.way.z);
    joint.distance = kept(length_of<ORDER>(from_to(first.at, next)));
}
// where a joint is, from the one before it
Point joint_place(const Joint &joint, const Point4 (&rows)[3], const Point4 &from) {
    const float *const p = joint.place;
    const Point a = {kept((Exact)p[0] * rows[0].x), kept((Exact)p[0] * rows[0].y), kept((Exact)p[0] * rows[0].z)};
    const Exact b = (Exact)p[1] * rows[1].x, c = (Exact)p[2] * rows[2].x;
    const float y = kept((Exact)kept((Exact)p[1] * rows[1].y) + a.y), z = kept((Exact)kept((Exact)p[1] * rows[1].z) + a.z);
    return {kept((b + a.x) + c + from.x), kept((Exact)kept((Exact)y + kept((Exact)p[2] * rows[2].y)) + from.y), kept((Exact)kept((Exact)z + kept((Exact)p[2] * rows[2].z)) + from.z)};
}
using Orders3 = const char *const[3][3];
void joint_turned(Joint &joint, const Point4 (&by)[3], Orders3 &orders) {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) {
            const float *const row = &joint.own[r].x;
            const char *const order = orders[r][c];
            Exact sum = 0;
            for (int k = 0; k < 3; k++) {
                const int from = order[k] - '0';
                const Exact part = (Exact)row[from] * (&by[from].x)[c];
                sum = k ? sum + part : part;
            }
            (&joint.turned[r].x)[c] = kept(sum);
        }
}
void joint_bent(Joint &joint, const Point &axis, float turn) {
    const float up = kept(sine(turn)), along = kept(cosine(turn));
    for (Point4 &row : joint.own) tell(0xbfb1c0, &row, &axis, up, along);
}
Point to_point(const Point &turned, const Joint &from) {
    return {kept((Exact)turned.x + from.at.x), kept((Exact)turned.y + from.at.y), kept((Exact)turned.z + from.at.z)};
}
struct Chain { uint32_t unknown; int32_t count; };
const float NEXT_TO_NOTHING = 1e-20f, HALF_TURN = 3.14159274f;

Point *__stdcall chain_reaches(Point *to, Joint *all, const Chain *chain, const Point *end, const Point *wanted) {
    g_repeats_zzg++;
    Joint &first = all[0];
    const int32_t count = chain->count;
    Point at = *wanted;
    const float stretch = kept((Exact)kept(length_of<XZ_Y>(from_to(first.at, *end))) - length_of<XZ_Y>(from_to(first.at, at)));
    Exact long_all = 0;
    int32_t i = 0;
    for (; i < count - 1; i++) joint_faces<ZY_X>(all[i], (const Point &)all[i + 1].at, first), long_all = long_all + all[i].length;
    joint_faces<XZ_Y>(all[i], at, first);
    long_all = long_all + all[i].length;
    const float share = kept(1.0f / (long_all - first.length));

    for (i = 1; i < count; i++) {
        Joint &joint = all[i];
        const Joint &before = all[i - 1];
        (Point &)joint.at = joint_place(joint, before.turned, before.at);
        // how it is bent now, and about what
        const Point4 &one = before.way, &other = joint.way;
        const Exact x = (Exact)one.y * other.z - (Exact)other.y * one.z, y = (Exact)other.x * one.z - (Exact)other.z * one.x;
        const float z = kept((Exact)other.y * one.x - (Exact)one.y * other.x), up = kept(root(squared<XZ_Y>(x, y, z)));
        const Exact by = 1.0f / (Exact)up;
        const float rounded_by = kept(by);
        const Point axis = {kept(by * x), kept(rounded_by * y), kept((Exact)rounded_by * z)};
        const float bend = kept(angle_of(up, summed<102>((Exact)other.x * one.x, (Exact)other.y * one.y, (Exact)other.z * one.z)));
        const float distance = kept(length_of<XZ_Y>(from_to(first.at, joint.at)));
        const Point &next = i == count - 1 ? at : (const Point &)all[i + 1].at;
        Vector apart = from_to(first.at, next);
        apart.x = kept(apart.x);
        const float away = kept(length_of<XZ_Y>(apart));
        // how it must be bent for the next one to be as far away as wanted
        const Exact far_wanted = (Exact)share * joint.length * stretch + joint.distance;
        const float wants = kept(far_wanted);
        float angle;
        if (far_wanted + joint.length <= distance) angle = HALF_TURN;
        else if ((Exact)distance + joint.length <= wants) angle = 0;
        else if ((Exact)wants + distance <= joint.length) angle = HALF_TURN;
        else angle = kept(HALF_TURN - ((Exact(__stdcall *)(float, float, float))0xc23650)(wants, distance, joint.length));
        const Exact length = joint.length, bent = ((length * length + (Exact)distance * distance) - (Exact)away * away) / ((length * distance) + (length * distance));
        const float rounded_bent = kept(bent);
        Exact now;
        if (bent <= -1.0f) now = HALF_TURN;
        else if (rounded_bent >= 1.0f) now = 0;
        else {
            now = rounded_bent;
            uint32_t function = 0xddebc0;   // (its arc cosine, by the game's library)
            __asm__ volatile("call *%1" : "+t"(now), "+a"(function) : : "ecx", "edx", "memory", "cc");
        }
        now = HALF_TURN - now;
        Exact turning = angle - now;
        float turn = kept(turning);
        const Exact all_bent = turning + bend, other_way = -(Exact)angle - now;   // (the other way round, where that bends it less)
        const float rounded_all = kept(all_bent);
        if (all_bent > HALF_TURN) {
            if (-((Exact)rounded_all - HALF_TURN) < other_way + bend) turn = kept(other_way);
        } else if (rounded_all < 0 && rounded_all < other_way + bend) turn = kept(other_way);

        const Vector exact_rest = from_to(joint.at, at);
        Point rest = {kept(exact_rest.x), kept(exact_rest.y), kept(exact_rest.z)};
        const Exact turned = __builtin_fabsl((Exact)turn);
        if (!(turned < NEXT_TO_NOTHING)) tell(0xbfb0b0, &rest, &axis, turn);
        at = to_point(rest, joint);
        const Point4(&rows)[3] = before.turned;
        const Point own_axis = {kept(summed<ZY_X>((Exact)axis.x * rows[0].x, (Exact)axis.y * rows[0].y, (Exact)axis.z * rows[0].z)),
                                kept(summed<102>((Exact)axis.x * rows[1].x, (Exact)axis.y * rows[1].y, (Exact)axis.z * rows[1].z)),
                                kept(summed<XZ_Y>((Exact)axis.x * rows[2].x, (Exact)axis.y * rows[2].y, (Exact)axis.z * rows[2].z))};
        if (turned > NEXT_TO_NOTHING) joint_bent(joint, own_axis, turn);
        static Orders3 BENT = {{"201", "210", "210"}, {"210", "201", "210"}, {"102", "210", "021"}};
        joint_turned(joint, rows, BENT);
    }

    // the whole of it turned to where it is wanted
    const Vector to_end = from_to(first.at, *end), exact_now = from_to(first.at, at);
    const Point ends = {kept(to_end.x), kept(to_end.y), kept(to_end.z)};
    Point now = {kept(exact_now.x), kept(exact_now.y), kept(exact_now.z)};
    Vector axis = {exact_now.z * ends.y - (Exact)now.y * ends.z, (Exact)now.x * ends.z - (Exact)ends.x * now.z, (Exact)ends.x * now.y - (Exact)now.x * ends.y};
    const Exact long_axis = length_of<ZY_X>(axis);
    if (long_axis == 0) axis.z = 1;
    else {
        const Exact by = 1.0f / long_axis;
        axis = {axis.x * by, axis.y * by, axis.z * by};
    }
    const Point rounded_axis = {kept(axis.x), kept(axis.y), kept(axis.z)};
    const auto flat = [&](const Point &p, bool is_exact) -> Vector {   // what of it is across the axis
        const Exact along = summed<ZY_X>(axis.x * p.x, axis.y * p.y, axis.z * p.z);
        const Vector v = {p.x - along * axis.x, (Exact)p.y - kept(along * axis.y), (Exact)p.z - kept(along * axis.z)};
        return is_exact ? Vector{v.x, v.y, kept(v.z)} : Vector{kept(v.x), kept(v.y), kept(v.z)};
    };
    const Vector one = flat(ends, true), other = flat(now, false);
    const float across_x = kept(other.y * one.z - other.z * one.y), across_y = kept(one.x * other.z - other.x * one.z);
    const Exact across_z = other.x * one.y - one.x * other.y;
    const float turn = kept(angle_of(summed<ZY_X>(across_x * axis.x, across_y * axis.y, across_z * axis.z), summed<ZY_X>(other.x * one.x, other.y * one.y, other.z * one.z)));
    const float turned = __builtin_fabsf(turn);
    if (!(turned < NEXT_TO_NOTHING)) tell(0xbfb0b0, &now, &rounded_axis, turn);
    const Point reached = to_point(now, first);
    if (turned > NEXT_TO_NOTHING) joint_bent(first, rounded_axis, turn);
    for (int r = 0; r < 3; r++) (Point &)first.turned[r] = (const Point &)first.own[r];
    for (i = 1; i < count; i++) {
        static Orders3 ALL = {{"021", "021", "021"}, {"021", "021", "021"}, {"021", "021", "021"}};
        (Point &)all[i].at = joint_place(all[i], all[i - 1].turned, all[i - 1].at);
        joint_turned(all[i], all[i - 1].turned, ALL);
    }
    *to = reached;
    return to;
}

// ---- 0x908c00: the skirt round a patch of water: its four edges in one strip, less clear the more they are looked at from the side ------------------------
struct Edge { Point at, way; uint32_t colour; float across, down; };
static_assert(sizeof(Edge) == 0x24);
struct Water {
    int32_t across, unknown;
    float left, top, right, bottom, level, unknown_two[2], margin, unknown_three, steep, unknown_four[4];
    const float *heights;
    uint32_t unknown_five[5];
    Edge *edges;
};
static_assert(__builtin_offsetof(Water, margin) == 0x24 && __builtin_offsetof(Water, heights) == 0x40 && __builtin_offsetof(Water, edges) == 0x58);
uint32_t edge_colour(float facing) {
    Exact clear;
    uint32_t function = 0xddd040;   // (a power of it: the first)
    __asm__ volatile("call *%1" : "=t"(clear), "+a"(function) : "0"((Exact)1.0), "u"((Exact)1.0f - facing) : "st(1)", "ecx", "edx", "memory", "cc");
    return (uint32_t)whole((clear * 0.25f + 0.75f) * 255.0f) << 24 | 0xc0c0c;
}
Exact water_level(const Water &water, float height) {
    const Exact high = (Exact)height * water.steep;
    return (high < 0.5f ? (Exact)0.5f : high) + water.level;
}
void __fastcall water_edges(Water *self) {
    g_repeats_zzg++;
    const Point eye = *(const Point *)0x14002c0;
    const int32_t n = self->across;
    Edge *const all = self->edges;
    if (n <= 1) {
        const Exact x = ((Exact)self->right + self->left) * 0.5f, z = ((Exact)self->bottom + self->top) * 0.5f;
        const Exact y = water_level(*self, self->heights[0]);
        const Exact away_y = eye.y - y, away_z = eye.z - z, length = root((away_z * away_z + away_y * away_y) + (Exact)kept(eye.x - x) * kept(eye.x - x));
        const float facing = kept(length != 0 ? away_y * (1.0f / length) : away_y);
        all[0].at = {kept(x), kept(y), kept(z)}, all[0].way = {0, 1, 0}, all[0].colour = edge_colour(facing < 0 ? -facing : facing), all[0].across = kept(x), all[0].down = kept(z);
        return;
    }
    const float step = kept(((Exact)self->right - self->left) / n * 6.0f / self->steep);
    const float step_squared = kept((Exact)step * step);
    const Exact margin = (Exact)self->margin * 0.5f, exact_right = self->right - margin;
    const float left = kept(margin + self->left), right = kept(exact_right), wide = kept(exact_right - left), top = kept(margin + self->top), bottom = kept(self->bottom - margin);
    const float *const heights = self->heights;
    const int32_t last = n - 1;
    const auto put = [&](Edge &edge, float x, float z, const Vector &from, float height, Exact way_x, Exact way_z, Exact squares) {
        const Exact length = root(squares + step_squared);
        float way_y = step;
        if (length == 0) way_z = 1;
        else {
            const Exact by = 1.0f / length;
            way_x = way_x * by, way_y = kept(step * by), way_z = way_z * by;
        }
        const Exact y = water_level(*self, height);
        Vector away = {from.x, eye.y - y, from.z};
        const float distance = kept(length_of<ZY_X>(away));
        if (distance == 0) away.z = 1;
        else {
            const Exact by = 1.0f / (Exact)distance;
            away = {away.x * by, away.y * by, away.z * by};
        }
        const float facing = kept(summed<ZY_X>(away.x * way_x, away.y * way_y, away.z * way_z));
        edge = {{x, kept(y), z}, {kept(way_x), way_y, kept(way_z)}, edge_colour(facing < 0 ? -facing : facing), x, z};
    };
    for (int32_t i = 0; i < last; i++) {
        const float along = kept((Exact)i / last * wide);
        const int32_t before = i > 0 ? i - 1 : 0, back = last - i, after = back < last ? back + 1 : last;
        {
            const float height = heights[i], x = kept((Exact)along + left);
            const Exact way_x = (Exact)heights[before] - heights[i + 1], way_z = (Exact)height - heights[n + i];
            put(all[i], x, top, {(Exact)eye.x - x, 0, kept((Exact)eye.z - top)}, height, way_x, way_z, way_x * way_x + way_z * way_z);
        }
        {
            const float height = heights[n * i + last], z = kept((Exact)along + top);
            const Exact way_x = (Exact)heights[n * i + last - 1] - height, way_z = (Exact)heights[n * before + last] - heights[n * (i + 1) + last];
            put(all[last + i], right, z, {kept((Exact)eye.x - right), 0, (Exact)eye.z - z}, height, way_x, way_z, way_x * way_x + way_z * way_z);
        }
        {
            const float height = heights[n * last + back], x = kept((Exact)right - along);
            const Exact way_x = (Exact)heights[n * last + back - 1] - heights[n * last + after], way_z = (Exact)heights[(last - 1) * n + back] - height;
            put(all[last * 2 + i], x, bottom, {(Exact)eye.x - x, 0, kept((Exact)eye.z - bottom)}, height, way_x, way_z, way_x * way_x + way_z * way_z);
        }
        {
            const float height = heights[n * back], z = kept((Exact)bottom - along);
            const Exact way_x = (Exact)height - heights[n * back + 1], way_z = (Exact)heights[(back - 1) * n] - heights[n * after];
            put(all[last * 3 + i], left, z, {kept((Exact)eye.x - left), 0, (Exact)eye.z - z}, height, way_x, way_z, way_x * way_x + way_z * way_z);
        }
    }
    all[last * 4] = all[0];
}

// ---- 0xbc8500, 0xbc8aa0: the middle between a piece of track's two sides at either end, and which way it goes there ----------------------------------------
struct SidePoint { Point at, comes, goes; };
struct Side { int32_t count; const SidePoint *points; };
struct Piece {
    uint32_t unknown;
    const uint8_t *kind;   // how many squares it takes up at 0x10 and 0x14
    uint32_t unknown_two[4], flags, unknown_three[3];
    const Side *sides[2];
    uint8_t unknown_four[0xb4];
    int32_t version;
    uint8_t unknown_five[0x24];
    const Side *other_sides[2];
    enum : uint32_t { HAS_OTHER = 0x400000 };

    const Side &side(int which, bool is_other) const { return is_other ? *(flags & HAS_OTHER && version >= 2 ? other_sides[which] : nullptr) : *sides[which]; }
};
static_assert(__builtin_offsetof(Piece, flags) == 0x18 && __builtin_offsetof(Piece, sides) == 0x28 && __builtin_offsetof(Piece, version) == 0xe4 && __builtin_offsetof(Piece, other_sides) == 0x10c);
const SidePoint &end_of(const Side &side, bool is_start) { return is_start ? side.points[0] : side.points[side.count - 1]; }
Point *__fastcall track_end(const Piece *self, uint32_t, Point *to, uint8_t is_start, int32_t turn, uint8_t is_other) {
    g_repeats_zzg++;
    const Point &one = end_of(self->side(1, is_other), is_start).at, &other = end_of(self->side(0, is_other), is_start).at;
    const Point middle = {kept((Exact)kept((Exact)other.x + one.x) * 0.5f), kept(((Exact)other.y + one.y) * 0.5f), kept(((Exact)other.z + one.z) * 0.5f)};
    Matrix4 by;
    const float(&m)[4][4] = of<Matrix4 *>(0xbc5d50, &by, turn)->m;
    const Exact y_x = (Exact)middle.y * m[1][0], y_y = (Exact)middle.y * m[1][1];
    const float x = kept((Exact)kept((Exact)middle.x * m[0][0] + y_x) + (Exact)middle.z * m[2][0]), y = kept((Exact)kept((Exact)middle.x * m[0][1]) + y_y);
    const float z = kept((Exact)kept((Exact)middle.x * m[0][2]) + kept((Exact)middle.y * m[1][2]));
    const Exact turned_y = (Exact)y + kept((Exact)middle.z * m[2][1]);
    const float turned_z = kept((Exact)z + kept((Exact)middle.z * m[2][2]));
    Exact wide = (Exact)*(const int32_t *)(self->kind + 0x10) * *(const float *)0x10f2b30;
    float deep = kept((Exact)*(const int32_t *)(self->kind + 0x14) * *(const float *)0x10f2b38);
    if (turn == 1 || turn == 3) {
        const float swapped = kept(wide);
        wide = deep, deep = swapped;
    }
    *to = {kept(wide * 0.5f + x), kept(turned_y), kept((Exact)kept((Exact)deep * 0.5f) + turned_z)};
    return to;
}

struct Point4To { Point at; float unknown; };
struct TrackWay {
    const Piece *piece;
    uint32_t flags;
    enum : uint32_t { IS_START = 1, IS_BACK = 2 };
    uint32_t unknown[2];
    Point4To at, ahead, across;
};
template <int ORDER> Point one_long(const Vector &v) {
    const Exact length = length_of<ORDER>(v);
    if (length == 0) return {0, 0, 1};
    const Exact by = 1.0f / length;
    return {kept(v.x * by), kept(v.y * by), kept(v.z * by)};
}
Point way_turned(const Point &p, const float (&m)[4][4]) {
    const Exact y_x = (Exact)p.y * m[1][0], z_z = (Exact)p.z * m[2][2];
    const float x = kept((Exact)p.x * m[0][0]), y = kept((Exact)kept((Exact)p.x * m[0][1]) + kept((Exact)p.y * m[1][1])), z = kept((Exact)kept((Exact)p.x * m[0][2]) + kept((Exact)p.y * m[1][2]));
    return {kept((x + y_x) + kept((Exact)p.z * m[2][0])), kept((Exact)y + kept((Exact)p.z * m[2][1])), kept(z + z_z)};
}
void __fastcall track_way(TrackWay *self, uint32_t, const Piece *piece, int32_t turn, uint8_t is_start, uint8_t is_back, uint8_t is_other) {
    g_repeats_zzg++;
    self->piece = piece;
    Point at;
    self->at.at = *tell<Point *>(0xbc8500, (void *)piece, &at, (uint32_t)is_start, turn, (uint32_t)is_other);
    const SidePoint &left = end_of(piece->side(1, is_other), is_start), &right = end_of(piece->side(0, is_other), is_start);
    const auto ahead = [&](const SidePoint &side) -> const Point & { return is_start ? side.goes : side.comes; };
    const Point &one = ahead(left), &other = ahead(right);
    const Vector both = {kept(-(Exact)one.x - other.x), kept(-(Exact)one.y - other.y), -(Exact)one.z - other.z};
    self->ahead.at = is_other && is_start ? one_long<XZ_Y>(both) : one_long<ZY_X>(both);
    Vector across = is_start ? from_to(left.at, right.at) : from_to(right.at, left.at);
    across.x = kept(across.x);
    if (is_other) across.y = kept(across.y);
    self->across.at = one_long<ZY_X>(across);
    Matrix4 by;
    of(0xbc5d50, &by, turn);
    self->ahead.at = way_turned(self->ahead.at, by.m), self->across.at = way_turned(self->across.at, by.m);
    self->flags = (is_start ? TrackWay::IS_START : 0) | (is_back ? TrackWay::IS_BACK : 0);
}

// ---- 0x85db30: where a thing stands on its square of the land, and how it leans with it -------------------------------------------------------------------
struct Standing {
    uint32_t unknown, flags, kind;   // what of the square it takes up; over it, which sort of thing
    uint32_t unknown_two;
    int32_t wide, deep;
    enum : uint32_t { ON_THE_GROUND = 0x2000, LEANS = 0x800000 };

    bool leans() const { return (int32_t)(kind & 0xffff0000) >= 0x20000 && flags & LEANS; }
};
enum : uint32_t { WHOLE, EDGE, EDGE_IN, HALF, QUARTER, MIDDLE_EDGE, WHOLE_TOO, HALF_TOO, EDGE_IN_TOO, KINDS };
struct Offset { float x, z; };
Matrix4 *__fastcall stands_where(Matrix4 *to, const Standing *thing, int32_t column, int32_t row, int32_t base, uint32_t turn, uint32_t quarter) {
    g_repeats_zzg++;
    Matrix4 at;
    of(0x85cb30, &at, turn);
    const LandHeights *const land = land_heights();
    const uint32_t kind = thing->kind & 0xffff;
    float x = kept((Exact)column), z = kept((Exact)row), height = 0;
    static const Offset EDGES[4] = {{0.15f, 0.5f}, {0.5f, 0.85f}, {0.85f, 0.5f}, {0.5f, 0.15f}}, EDGES_IN[4] = {{0.05f, 0.5f}, {0.5f, 0.95f}, {0.95f, 0.5f}, {0.5f, 0.05f}},
                        HALVES[4] = {{0, 0.5f}, {0.5f, 1}, {1, 0.5f}, {0.5f, 0}}, QUARTERS[4] = {{0.25f, 0.75f}, {0.75f, 0.75f}, {0.25f, 0.25f}, {0.75f, 0.25f}},
                        MIDDLES[4] = {{0.25f, 0.5f}, {0.5f, 0.75f}, {0.75f, 0.5f}, {0.5f, 0.25f}};
    static const Offset *const OFFSETS[KINDS] = {nullptr, EDGES, EDGES_IN, HALVES, QUARTERS, MIDDLES, nullptr, HALVES, EDGES_IN};
    const uint32_t which = kind == QUARTER ? quarter : turn;
    if (kind == WHOLE || kind == WHOLE_TOO) {
        const bool is_turned = turn == 1 || turn == 3;
        x = kept((Exact)(is_turned ? thing->deep : thing->wide) * 0.5f + x), z = kept((Exact)(is_turned ? thing->wide : thing->deep) * 0.5f + z);
    } else if (kind < KINDS && which < 4) x = kept((Exact)x + OFFSETS[kind][which].x), z = kept((Exact)z + OFFSETS[kind][which].z);
    x = kept((Exact)kept((Exact)x * land->square_wide) + land->left), z = kept((Exact)kept((Exact)z * land->square_deep) + land->top);

    enum How : uint8_t { SPOT, EDGE_MEAN, CORNER, NONE };
    static const uint8_t HOW[KINDS] = {SPOT, EDGE_MEAN, EDGE_MEAN, EDGE_MEAN, SPOT, SPOT, SPOT, CORNER, EDGE_MEAN}, LEANING[KINDS] = {SPOT, EDGE_MEAN, EDGE_MEAN, EDGE_MEAN, NONE, NONE, NONE, CORNER, EDGE_MEAN};
    // the corners of the square: at the edge it stands on, and at the corner
    static const uint8_t EDGE_CORNERS[5][2] = {{2, 0}, {3, 2}, {1, 3}, {0, 1}, {0, 0}}, CORNERS[5][3] = {{2, 0, 3}, {3, 2, 1}, {1, 3, 0}, {0, 1, 2}, {0, 0, 0}};
    const uint32_t way = turn < 4 ? turn : 4;
    const auto corners = [&]() -> const float * { return land->squares[land->wide * (uint8_t)row + (uint8_t)column]; };
    if (kind < KINDS) {
        if (HOW[kind] == SPOT) height = kept(height_at<true>(*land, x, z));
        else if (HOW[kind] == EDGE_MEAN) height = kept(((Exact)corners()[EDGE_CORNERS[way][0]] + corners()[EDGE_CORNERS[way][1]]) * 0.5f);
        else height = corners()[CORNERS[way][0]];
    }
    const float steps = kept((Exact)height * *(const float *)0x1310e78);
    Exact nearest = steps;
    __asm__("frndint" : "+t"(nearest));
    const int32_t up = whole(steps > nearest ? nearest + 1.0f : nearest) + base;
    Exact y = up;
    const Point spot = {x, kept(y), z};
    if (thing->flags & Standing::ON_THE_GROUND) {
        const uint8_t how = kind < KINDS ? LEANING[kind] : (uint8_t)NONE;
        if (how == EDGE_MEAN) {
            const uint8_t *const two = EDGE_CORNERS[way];
            float one, other;
            uint8_t *const path = kind == HALF ? nullptr : tell<uint8_t *>(0x71b370, singleton(0x40a010), &spot, 0u);
            if (path) {
                Point4 found[4];
                ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0x402b90)(found, 0x10, 4, 0x407490);
                ask(path, 0x24, (Point4 *)found, land);
                one = found[two[0]].y, other = found[two[1]].y;
            } else one = corners()[two[0]], other = corners()[two[1]];
            y = ((Exact)other + one) * 0.5f;
            if ((int32_t)(thing->kind & 0xffff0000) >= 0x20000 ? (thing->flags & Standing::LEANS) != 0 : kind == HALF) at.m[2][1] = kept(((Exact)other - one) * 0.25f);
        } else if (how == CORNER) {
            const uint8_t *const three = CORNERS[way];
            y = corners()[three[0]];
            if (thing->leans()) {
                const float one = corners()[three[0]], other = corners()[three[1]];
                at.m[0][1] = kept(((Exact)one - corners()[three[2]]) * 0.25f), at.m[2][1] = kept(((Exact)other - one) * 0.25f), y = ((Exact)one + other) * 0.5f;
            }
        } else if (how == SPOT && thing->leans() && thing->wide == 1 && thing->deep == 1) {
            const float *const c = corners();
            const Exact far_side = (Exact)c[3] + c[2], near_side = (Exact)c[1] + c[0], one = (Exact)c[2] + c[0], other = (Exact)c[3] + c[1];
            const Exact down = far_side - near_side, along = other - one;
            if (turn < 4) {
                const Exact LEANS[4][2] = {{-along, -down}, {down, -along}, {along, down}, {-down, along}};
                at.m[0][1] = kept(LEANS[turn][0] * 0.125f), at.m[2][1] = kept(LEANS[turn][1] * 0.125f);
            }
            y = ((far_side + c[1]) + c[0]) * 0.25f;
        } else y = height_at<false>(*land_heights(), x, z);
        y = y + base;
    }
    at.m[3][0] = x, at.m[3][1] = kept(y), at.m[3][2] = z;
    *to = at;
    return to;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc23870[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZG::ChainReaches", 0xc23870, first_0xc23870, (&chain_reaches), &g_repeats_zzg);
static const uint8_t first_0x908c00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0xa1, 0xc0};
REWRITE("RepeatsZZG::WaterEdges", 0x908c00, first_0x908c00, (&water_edges), &g_repeats_zzg);
static const uint8_t first_0xbc8500[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x98, 0x00, 0x00, 0x00, 0x8a, 0x45};
REWRITE("RepeatsZZG::TrackEnd", 0xbc8500, first_0xbc8500, (&track_end), &g_repeats_zzg);
static const uint8_t first_0xbc8aa0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x8b, 0x45, 0x0c, 0x53, 0x8b};
REWRITE("RepeatsZZG::TrackWay", 0xbc8aa0, first_0xbc8aa0, (&track_way), &g_repeats_zzg);
static const uint8_t first_0x85db30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZG::StandsWhere", 0x85db30, first_0x85db30, (&stands_where), &g_repeats_zzg);
