// Big functions of plain arithmetic: the planes and colours round an outline drawn out into a band, the shader's
// matrices, and the placing of a thing by the marker points it is fixed to.
#include "shader_matrices.h"

namespace {
typedef float Spot[4];

// The plane facing away from its corner, {x, y, z, distance}: what the dot with the corner comes to, the other way round.
template <int DOT> void plane_at(float *plane, const float *normal, const float *corner) {
    for (int k = 0; k < 3; k++) ((uint32_t *)plane)[k] = ((const uint32_t *)normal)[k];
    plane[3] = (float)-summed<DOT>((Exact)normal[0] * corner[0], (Exact)normal[1] * corner[1], (Exact)normal[2] * corner[2]);
}

// ---- The outline of a flat shape: rings of corners (two on top, two underneath), and the corners drawn out from them. ----
struct Outline {
    int32_t ring[2];    // corners along each of the two edges of the ring (gone round twice)
    int32_t side[2];    // and of the sides
    uint32_t unknown;
    const Spot *corners;        // +0x14
    uint32_t unknown_18;
    uint32_t *colours;          // +0x1c
    uint32_t unknown_20[2];
    Spot *ring_planes;          // +0x28
    Spot *side_planes;          // +0x2c
};
static_assert(__builtin_offsetof(Outline, corners) == 0x14 && __builtin_offsetof(Outline, side_planes) == 0x2c, "layout");

// The normal of a face from a corner and the next corner each way: (to_u - corner) x (to_v - corner), made a unit; a face
// of no size faces +z. Here z is kept in the FPU until it is scaled.
template <int LENGTH> void face(float *normal, const float *corner, const float *to_u, const float *to_v) {
    const float ux = kept((Exact)to_u[0] - corner[0]), uy = kept((Exact)to_u[1] - corner[1]);
    const Exact uz = (Exact)to_u[2] - corner[2];
    const Exact vx = (Exact)to_v[0] - corner[0], vy = (Exact)to_v[1] - corner[1], vz = (Exact)to_v[2] - corner[2];
    const float x = kept(uy * vz - uz * vy), y = kept(uz * vx - vz * ux);
    const Exact z = vy * ux - uy * vx;
    normal[0] = x, normal[1] = y, normal[2] = (float)z;
    const Exact length = root(squared<LENGTH>(x, y, z));
    if (length == 0) {
        normal[2] = 1.0f;
        return;
    }
    const Exact scale = 1.0f / length;
    normal[0] = (float)(x * scale), normal[1] = (float)(y * scale), normal[2] = (float)(z * scale);
}

// The same, with every difference but one rounded and the normal measured once it is rounded.
template <int LENGTH> void face_rounded(float *normal, const float *corner, const float *to_u, const float *to_v) {
    const float ux = kept((Exact)to_u[0] - corner[0]), uy = kept((Exact)to_u[1] - corner[1]), uz = kept((Exact)to_u[2] - corner[2]);
    const Exact vx = (Exact)to_v[0] - corner[0];
    const float vy = kept((Exact)to_v[1] - corner[1]), vz = kept((Exact)to_v[2] - corner[2]);
    normal[2] = kept((Exact)vy * ux - uy * vx);
    normal[0] = kept((Exact)uy * vz - (Exact)uz * vy);
    normal[1] = kept(uz * vx - (Exact)vz * ux);
    const Exact length = root(squared<LENGTH>(normal[0], normal[1], normal[2]));
    if (length == 0) {
        normal[2] = 1.0f;
        return;
    }
    const Exact scale = 1.0f / length;
    for (int k = 0; k < 3; k++) normal[k] = (float)(scale * normal[k]);
}

// Round the ring twice (and round the sides twice), each corner with two of its own drawn out: a face and its plane for
// each. `drawn` holds the drawn out corners in pairs, for the ring from the start and for the sides from the start again.
template <int LENGTH, int DOT> void ring_run(const Spot *&in, const Spot *&drawn, Spot *&normal, Spot *&plane, int32_t n) {
    for (int32_t k = 0; k < n; k++, in++, drawn += 2, normal++, plane++) {
        face<LENGTH>(*normal, drawn[1], in[1], drawn[0]);
        plane_at<DOT>(*plane, *normal, drawn[1]);
    }
}
void side_run(const Spot *&in, const Spot *&drawn, Spot *&normal, Spot *&plane, int32_t n) {
    for (int32_t k = 0; k < n; k++, in++, drawn += 2, normal++, plane++) {
        face<21>(*normal, in[0], drawn[0], in[1]);
        plane_at<120>(*plane, *normal, in[0]);
    }
}

volatile long g_paired;
void __fastcall planes_of_pairs(const Outline *o, void *, const Spot *drawn_out, Spot *ring_normals, Spot *side_normals) {
    g_paired++;
    const Spot *in = o->corners, *drawn = drawn_out;
    Spot *normal = ring_normals, *plane = o->ring_planes;
    ring_run<102, 120>(in, drawn, normal, plane, o->ring[0]);
    ring_run<21, 12>(in, drawn, normal, plane, o->ring[1]);
    ring_run<210, 12>(in, drawn, normal, plane, o->ring[0]);
    ring_run<21, 102>(in, drawn, normal, plane, o->ring[1] - 1);
    face<21>(*normal, drawn[1], o->corners[0], drawn[0]);   // the last one closes the ring
    plane_at<210>(*plane, *normal, drawn[1]);

    in = o->corners, drawn = drawn_out, normal = side_normals, plane = o->side_planes;
    side_run(in, drawn, normal, plane, o->side[0]);
    side_run(in, drawn, normal, plane, o->side[1]);
    side_run(in, drawn, normal, plane, o->side[0]);
    side_run(in, drawn, normal, plane, o->side[1] - 1);
    face<21>(*normal, in[0], drawn[0], o->corners[0]);
    plane_at<120>(*plane, *normal, in[0]);
}
const uint8_t planes_of_pairs_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x83, 0x39, 0x00, 0x8b, 0x41, 0x14};
REWRITE("Outline::PlanesOfPairs", 0x8ef1e0, planes_of_pairs_original, planes_of_pairs, &g_paired);

// The band drawn out with half as many corners inside as outside: the faces point in and out by turns, an odd one standing
// on the inside corner it shares with the next.
template <int LENGTH, int DOT> void zigzag_run(const Spot *&in, const Spot *&drawn, Spot *&normal, Spot *&plane, int32_t n) {
    for (int32_t k = 0; k < n; k++, drawn++, normal++, plane++) {
        if (k & 1) {
            face_rounded<LENGTH>(*normal, drawn[1], in[1], drawn[0]);
            in++;
        } else {
            face_rounded<LENGTH>(*normal, drawn[0], drawn[1], in[0]);
        }
        plane_at<DOT>(*plane, *normal, drawn[0]);
    }
}
template <int DOT> void zigzag_sides(const Spot *&in, const Spot *&drawn, Spot *&normal, Spot *&plane, int32_t n) {
    for (int32_t k = 0; k < n; k++, in++, drawn += 2, normal++, plane++) {
        face<210>(*normal, drawn[1], in[1], in[0]);
        plane_at<DOT>(*plane, *normal, in[0]);
    }
}

volatile long g_zigzag;
void __fastcall planes_of_zigzag(const Outline *o, void *, const Spot *drawn_out, Spot *ring_normals, Spot *side_normals) {
    g_zigzag++;
    const Spot *in = o->corners, *drawn = drawn_out;
    Spot *normal = ring_normals, *plane = o->ring_planes;
    zigzag_run<21, 120>(in, drawn, normal, plane, o->ring[0]);
    in += o->ring[0] & 1;
    zigzag_run<21, 210>(in, drawn, normal, plane, o->ring[1]);
    in += o->ring[1] & 1;
    zigzag_run<102, 120>(in, drawn, normal, plane, o->ring[0]);
    in += o->ring[0] & 1;
    zigzag_run<21, 120>(in, drawn, normal, plane, o->ring[1] - 1);
    if (o->ring[1] & 1) face_rounded<12>(*normal, drawn[0], drawn_out[0], in[0]);
    else face_rounded<12>(*normal, drawn_out[0], o->corners[0], drawn[0]);
    plane_at<210>(*plane, *normal, drawn[0]);

    // the sides: two drawn out corners to each inside, one back after an odd edge
    in = o->corners, drawn = drawn_out, normal = side_normals, plane = o->side_planes;
    zigzag_sides<102>(in, drawn, normal, plane, o->side[0]);
    drawn -= o->ring[0] & 1;
    zigzag_sides<12>(in, drawn, normal, plane, o->side[1]);
    drawn -= o->ring[1] & 1;
    zigzag_sides<21>(in, drawn, normal, plane, o->side[0]);
    drawn -= o->ring[0] & 1;
    zigzag_sides<12>(in, drawn, normal, plane, o->side[1] - 1);
    const float *last = o->ring[1] & 1 ? drawn_out[0] : drawn[1];
    face_rounded<12>(*normal, last, o->corners[0], in[0]);
    plane_at<12>(*plane, *normal, in[0]);
}
const uint8_t planes_of_zigzag_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x8b, 0x41, 0x14, 0x8b, 0x55, 0x0c};
REWRITE("Outline::PlanesOfZigzag", 0x8efd20, planes_of_zigzag_original, planes_of_zigzag, &g_zigzag);

// ---- The colours of an outline's corners, each the mean of the two or three drawn out corners next to it. ----
const float kOver255 = 0.003921569f, kThird = 0.33333331f;   // (the third the game has is one bit short)

Exact mean(int32_t sum, float share) { return (Exact)sum * kOver255 * share; }
int32_t channel(uint32_t colour, int at) { return colour >> at & 0xff; }
uint32_t packed(const int32_t *sums, float share) {   // red, green, blue from the top
    uint32_t colour = 0;
    for (int k = 0; k < 3; k++) colour = colour << 8 | (uint32_t)whole(mean(sums[k], share) * 255.0f);
    return colour;
}
uint32_t mixed(uint32_t a, uint32_t b) {
    const int32_t sums[3] = {channel(a, 16) + channel(b, 16), channel(a, 8) + channel(b, 8), channel(a, 0) + channel(b, 0)};
    return packed(sums, 0.5f);
}
uint32_t mixed(uint32_t a, uint32_t b, uint32_t c) {
    const int32_t sums[3] = {channel(a, 16) + channel(b, 16) + channel(c, 16), channel(a, 8) + channel(b, 8) + channel(c, 8),
                             channel(a, 0) + channel(b, 0) + channel(c, 0)};
    return packed(sums, kThird);
}
void recolour(uint32_t *&to, uint32_t colour) {   // (what is in the top byte stays)
    *to ^= (*to ^ colour) & 0xffffff;
    to++;
}

struct Drawn {   // along the drawn out corners, two to each inside
    uint32_t *to;
    const uint32_t *from;
    void edge(int32_t k, int32_t n) {
        for (; k < n; k++, from += 2) recolour(to, mixed(from[0], from[1], from[2]));
    }
    // an edge with an odd number ends on a pair, and the corner after it is another
    void corner(bool odd, int32_t n) {
        if (odd && n > 1) recolour(to, mixed(from[0], from[1])), from++;
        recolour(to, odd ? mixed(from[1], from[2]) : mixed(from[0], from[1], from[2]));
    }
    void past(int32_t n) { from += 1 + (n > 1); }
};

volatile long g_coloured;
void __fastcall blend_colours(const Outline *o, void *, const uint32_t *drawn, uint8_t in_pairs) {
    g_coloured++;
    const int32_t first = o->ring[0], second = o->ring[1], across = o->side[0], down = o->side[1];
    uint32_t *to = o->colours;
    if (in_pairs) {   // each from the second of one pair and the first of the next, the first from the last of all
        const uint32_t *before = drawn + (first + second) * 4 - 1;
        for (int32_t k = (across + down) * 2; k > 0; k--, drawn += 2) {
            const uint32_t colour = mixed(*drawn, *before);
            before = drawn + 1;
            recolour(to, colour);
        }
        return;
    }
    Drawn at = {to, drawn + (first > 1)};
    // the first corner closes the ring (its colour goes by way of one of floats)
    int32_t sums[3];
    const uint32_t last = drawn[(first + second) * 2 - 1];
    for (int k = 0; k < 3; k++) {
        const int bit = 16 - 8 * k;
        sums[k] = channel(drawn[0], bit) + channel(drawn[1], bit) + (second & 1 ? 0 : channel(last, bit));
    }
    const float share = second & 1 ? 0.5f : kThird;
    uint32_t start;
    ((uint32_t * (__thiscall *)(uint32_t *, float, float, float, float))0x402c40)(
        &start, (float)mean(sums[0], share), (float)mean(sums[1], share), (float)mean(sums[2], share), 0.0f);
    recolour(at.to, start);

    at.edge(1 + (first & 1), across);
    at.corner(o->ring[0] & 1, o->side[0]);
    at.past(o->ring[1]);
    at.edge(1 + (second & 1), down);
    at.corner(second & 1, down);
    at.past(first);
    at.edge(1 + (first & 1), across);
    at.corner(first & 1, across);
    at.past(second);
    at.edge(2, down);
    if (down > 1) recolour(at.to, second & 1 ? mixed(at.from[0], at.from[1]) : mixed(at.from[0], at.from[1], drawn[0]));
}
const uint8_t blend_colours_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x14, 0x8a, 0x45, 0x0c, 0x84, 0xc0};
REWRITE("Outline::BlendColours", 0x8f1060, blend_colours_original, blend_colours, &g_coloured);

// ---- The shader constants for the matrices: where things are seen from, and each bone's. ----
const SumOrders kSetOrders = {
    {{"2103", "3012", "0312", "2301"}, {"2031", "0132", "0321", "3210"}, {"2031", "1032", "3201", "3210"}, {"2031", "1032", "2301", "3210"}},
    {{"0321", "2031", "3120", "1230"}, {"1032", "0321", "1230", "0132"}, {"1032", "0321", "1320", "0132"}, {"1032", "0321", "1320", "0132"}},
    {{"3102", "3012", "3102", "3102"}, {"3210", "3201", "3210", "3210"}}};

volatile long g_matrices;
void __fastcall set_matrices(ShaderConstants *to, void *, const SeenFrom *from, uint32_t which) {
    g_matrices++;
    enum { kSeen = 0xb, kOther = 4, kChanged = 0x10 };
    if (which & kSeen) set_seen(to, from, kSetOrders);
    if (which & kOther) set_other(to, from);
    if (which & kChanged) to->changed = 1;
}
const uint8_t set_matrices_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x8b, 0x45, 0x0c, 0x85, 0xc0};
REWRITE("ShaderConstants::SetMatrices", 0xc73fe0, set_matrices_original, set_matrices, &g_matrices);

// ---- Where a thing stands, from the marker points that carry it (wheels, corners, rails), part of the way between their
// last two places. ----
struct Marker {
    uint8_t unknown[0x10];
    float now[4];      // +0x10
    float before[4];   // +0x20
};
struct Placing {
    int32_t kind;
    uint32_t unknown[2];
    const Marker *const *markers;   // +0xc
};
struct Point {
    Exact x, y, z;
};
enum { kApart = 1, kScaled = 2, kWhole = 4 };   // where a marker's place is rounded: the way it went, its share, the place

Exact between(const Marker *m, int axis, int rounded) {
    Exact v = (Exact)m->now[axis] - m->before[axis];
    if (rounded & kApart) v = kept(v);
    v *= *(const float *)0x13429e0;   // how far on from the last step
    if (rounded & kScaled) v = kept(v);
    v += m->before[axis];
    return rounded & kWhole ? kept(v) : v;
}
// Most are rounded the same way, z sometimes left in the FPU
Point place(const Marker *m, int x = kScaled | kWhole, int y = kWhole, int z = kApart | kWhole) {
    return {between(m, 0, x), between(m, 1, y), between(m, 2, z)};
}
const int kAll = kApart | kScaled | kWhole;

float halfway(Exact a, Exact b) { return kept(kept(a + b) * (Exact)0.5f); }
Point rounded(const Point &p) { return {kept(p.x), kept(p.y), kept(p.z)}; }
Point middle(const Point &a, const Point &b) { return {halfway(a.x, b.x), halfway(a.y, b.y), halfway(a.z, b.z)}; }
Point middle(const Point &a, const Point &b, const Point &c, const Point &d) {
    return {kept(kept(kept((a.x + b.x) + c.x) + d.x) * (Exact)0.25f), kept(kept(((a.y + b.y) + c.y) + d.y) * (Exact)0.25f),
            kept(((kept(a.z + b.z) + c.z) + d.z) * 0.25f)};
}
Point operator-(const Point &a, const Point &b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }

// Made a unit: z rounded, the others only where asked; no length at all points along +z.
template <int LENGTH> Point unit(const Point &p, bool round_x = false, bool round_y = false) {
    const Exact length = root(squared<LENGTH>(p.x, p.y, p.z));
    Point u = p;
    if (length == 0) {
        u.z = 1.0f;
        return u;
    }
    const Exact scale = 1.0f / length;
    u.x *= scale, u.y *= scale, u.z = kept(u.z * scale);
    if (round_x) u.x = kept(u.x);
    if (round_y) u.y = kept(u.y);
    return u;
}
Point cross(const Point &a, const Point &b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }

void put(float *row, const Point &p, float w) { row[0] = (float)p.x, row[1] = (float)p.y, row[2] = (float)p.z, row[3] = w; }

volatile long g_placings;
Matrix *__fastcall place_by_markers(const Placing *placing, void *, Matrix *out) {
    g_placings++;
    enum { kEightCorners = 1, kThreeAndOne = 2, kRails = 3, kCross = 4, kRailsToo = 5 };
    const Marker *const *m = placing->markers;
    Point side, up, along, at;
    switch (placing->kind) {
    case kCross: {   // a marker at each end and one at each side
        const int loose = kApart;
        const Point across = rounded(place(m[0], kScaled | kWhole, kWhole, loose) - place(m[2], kScaled | kWhole, kWhole, loose));
        along = unit<21>(place(m[1]) - place(m[3]));
        up = unit<21>(cross(along, across));
        side = cross(up, along);
        at = middle(place(m[1], kAll, kAll, kAll), place(m[3], kScaled | kWhole, kApart | kWhole, kApart | kScaled));
        break;
    }
    case kEightCorners: {   // a box: the first four in front, the odd ones on one side
        Point p[8];
        for (int k = 0; k < 8; k++) p[k] = place(m[k]);
        const Point front = middle(p[1], p[0], p[2], p[3]), back = middle(p[5], p[4], p[6], p[7]);
        at = {kept((back.x + front.x) * 0.5f), kept((back.y + front.y) * 0.5f), halfway(back.z, front.z)};
        along = unit<210>(back - front);
        const Point odd = middle(p[3], p[1], p[5], p[7]), even = middle(p[2], p[0], p[4], p[6]);
        Point across = odd - even;
        across.x = kept(across.x), across.y = kept(across.y);
        up.x = along.y * across.z - along.z * across.y;
        up.z = along.x * across.y - along.y * across.x;
        up.y = along.z * across.x - along.x * kept(across.z);
        up = unit<210>(up);
        side = cross(up, along);
        break;
    }
    case kThreeAndOne: {   // three markers underneath, one above
        const Point a = place(m[0], kScaled | kWhole, kWhole, kApart), b = place(m[1]), c = place(m[2]), top = place(m[3]);
        const float third = 0.333333343f;
        at = {(c.x + (b.x + a.x)) * third, kept(kept(kept(b.y + a.y) + c.y) * (Exact)third), kept(kept(kept(b.z + a.z) + c.z) * (Exact)third)};
        Point rise = top - at;
        rise.y = kept(rise.y);
        up = unit<210>(rise, false, true);
        along = unit<210>(cross(rounded(b - c), up));
        side = cross(up, along);
        break;
    }
    case kRails:
    case kRailsToo: {   // pairs of markers, seven pairs of a frame and one in the middle of it
        const int x = kScaled | kWhole, y = kWhole, loose = kApart;
        at = middle(place(m[17], x, y, loose), place(m[16], x, y, loose));
        const Point one0 = place(m[0], x, y, loose), one1 = place(m[1], x, y, loose);
        const Point one = {halfway(one1.x, one0.x), halfway(one1.y, one0.y), kept((one0.z + one1.z) * 0.5f)};
        const Point two0 = place(m[8]), two1 = place(m[9]);
        const Point two = {kept((two1.x + two0.x) * 0.5f), kept((two1.y + two0.y) * 0.5f), halfway(two1.z, two0.z)};
        Point across = one - two;
        across.z = kept(across.z);
        const Point low0 = place(m[4], x, y, loose), low1 = place(m[5], kScaled, kScaled | kWhole, kApart | kWhole);
        const Point low = {halfway(low1.x, low0.x), (low1.y + low0.y) * 0.5f, kept(low1.z + low0.z) * (Exact)0.5f};
        const Point high = middle(place(m[13], kAll, kAll, kAll), place(m[12], kAll, kAll, kAll));
        Point rise = high - low;
        rise.x = kept(rise.x), rise.y = kept(rise.y);
        up = cross(rise, across);
        up.x = kept(up.x), up.y = kept(up.y);
        up = unit<21>(up, true, true);
        side = unit<21>(across);
        along = cross(side, up);
        break;
    }
    default:
        return out;   // (the game has no others, and would give back what was on the stack)
    }
    put((*out)[0], side, 0.0f), put((*out)[1], up, 0.0f), put((*out)[2], along, 0.0f), put((*out)[3], at, 1.0f);
    return out;
}
const uint8_t place_by_markers_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x00, 0x01, 0x00, 0x00, 0x8b, 0x01, 0x48};
REWRITE("Placing::ByMarkers", 0xa6d7b0, place_by_markers_original, place_by_markers, &g_placings);

// ---- The triangles of the things near something (what it may run into): for a thing whose shape says so, the twelve of
// its box; for others, those of its model that reach into the box looked at. ----
struct Triangle {
    float corner[3][4];   // (the fourth of each left alone)
    uint32_t sides;       // +0x30: 2 when it is met from both sides, 0 from one
    uint32_t unknown[3];
};
Triangle *const g_triangles = (Triangle *)0x1342a00;
uint32_t &g_triangle_count = *(uint32_t *)0x13429e8;
const float *const g_near_from = (const float *)0x10f2100, *const g_near_to = (const float *)0x10f2110;

struct Faces {   // some of a model's triangles
    uint8_t unknown[0x14];
    int32_t facing;            // +0x14: 1 from one side only, 2 wound the other way
    int32_t vertices;          // +0x18
    int32_t corners;           // +0x1c
    const float (*vertex)[9];  // +0x20: the place first
    const void *index;         // +0x24
};
struct FaceList {
    uint8_t unknown[0x24];
    int32_t count;             // +0x24
    const Faces *const *faces; // +0x28
};
struct BonedModel {
    uint8_t unknown[0x38];
    int32_t bent_count;              // +0x38: faces that bend with the bones (their vertices worked out elsewhere)
    const Faces *const *bent;        // +0x3c
    uint32_t unknown_40;
    int32_t count;                   // +0x44
    const Faces *const *faces;       // +0x48
};
struct LevelModel {
    int32_t kind;              // 0: plain, 3: with bones
    uint32_t unknown;
    const FaceList *plain;     // +0x8
    uint32_t unknown_c[2];
    const BonedModel *boned;   // +0x14
};
struct Shape {
    uint32_t flags;
    uint8_t unknown[0x10];
    int32_t levels;                     // +0x14
    const LevelModel *const *level;     // +0x18
};
struct Shown {   // a shape somewhere in the park
    uint8_t unknown[0xc];
    const Shape *shape;        // +0xc
    uint32_t layer;            // +0x10
    uint8_t unknown_14[0x38];
    uint32_t hidden;           // +0x4c
    uint8_t unknown_50[0x10];
    float place[4][4];         // +0x60
};
static_assert(__builtin_offsetof(Shown, place) == 0x60 && __builtin_offsetof(BonedModel, count) == 0x44 && sizeof(Triangle) == 0x40, "layout");

// A corner moved to its place in the park. `last` says, for x, y and z, which of the three products is added last.
void moved(float *to, const float *v, const float (*m)[4], const char *last) {
    float r[3];
    for (int axis = 0; axis < 3; axis++) {
        const Exact part[3] = {(Exact)v[0] * m[0][axis], (Exact)v[1] * m[1][axis], (Exact)v[2] * m[2][axis]};
        const int at = last[axis] - '0';
        r[axis] = kept(((part[at == 0] + part[at == 2 ? 1 : 2]) + part[at]) + m[3][axis]);
    }
    for (int axis = 0; axis < 3; axis++) to[axis] = r[axis];
}

void add_box(const Shown *thing, const float *low, const float *high, bool move) {
    struct Face {
        uint8_t corner[3];      // bits 4, 2 and 1: the high x, y and z
        const char *last[3];    // how each is added up
    };
    static const Face faces[12] = {
        {{0, 2, 4}, {"000", "202", "112"}}, {{6, 2, 4}, {"020", "100", "000"}}, {{5, 7, 1}, {"012", "010", "101"}},
        {{3, 7, 1}, {"020", "212", "110"}}, {{1, 3, 0}, {"100", "010", "012"}}, {{2, 3, 0}, {"020", "101", "002"}},
        {{4, 6, 5}, {"212", "110", "100"}}, {{7, 6, 5}, {"020", "012", "010"}}, {{4, 5, 0}, {"101", "012", "212"}},
        {{1, 5, 0}, {"020", "100", "000"}}, {{2, 3, 6}, {"012", "010", "101"}}, {{7, 3, 6}, {"020", "212", "110"}}};
    for (const Face &f : faces) {
        Triangle &t = g_triangles[g_triangle_count];
        for (int k = 0; k < 3; k++) {
            const float at[3] = {(f.corner[k] & 4 ? high : low)[0], (f.corner[k] & 2 ? high : low)[1], (f.corner[k] & 1 ? high : low)[2]};
            if (move) moved(t.corner[k], at, thing->place, f.last[k]);
            else for (int axis = 0; axis < 3; axis++) t.corner[k][axis] = at[axis];
        }
        g_triangles[++g_triangle_count].sides = 2;   // (the game marks the one after: the first keeps what it had)
    }
}

// Counted only if it reaches into the box looked at (on each axis, a corner below its top and one above its bottom)
void count_if_near(Triangle &t, int32_t facing) {
    for (int axis = 0; axis < 3; axis++) {
        bool below = false, above = false;
        for (const auto &corner : t.corner)
            below |= corner[axis] < g_near_to[axis], above |= corner[axis] > g_near_from[axis];
        if (!below || !above) return;
    }
    t.sides = facing == 1 ? 0 : 2;
    g_triangle_count++;
}
void add_faces(const Faces *f, const float (*place)[4], const char *const last_turned[3], const char *const last[3]) {
    const bool turned = f->facing == 2;
    const uint32_t *index = (const uint32_t *)f->index;
    for (int32_t n = 0; n < f->corners / 3; n++, index += 3) {
        Triangle &t = g_triangles[g_triangle_count];
        const uint32_t order[3] = {index[0], index[turned ? 2 : 1], index[turned ? 1 : 2]};
        for (int k = 0; k < 3; k++) moved(t.corner[k], f->vertex[order[k]], place, (turned ? last_turned : last)[k]);
        count_if_near(t, f->facing);
    }
}
void add_bent(const Faces *f, const float (*vertex)[3]) {   // (these are where they should be already)
    const bool turned = f->facing == 2;
    const uint16_t *index = (const uint16_t *)f->index;
    for (int32_t n = 0; n < f->corners / 3; n++, index += 3) {
        Triangle &t = g_triangles[g_triangle_count];
        const uint32_t order[3] = {index[0], index[turned ? 2 : 1], index[turned ? 1 : 2]};
        for (int k = 0; k < 3; k++)
            for (int axis = 0; axis < 3; axis++) ((uint32_t(*)[4])t.corner)[k][axis] = ((const uint32_t(*)[3])vertex)[order[k]][axis];
        count_if_near(t, f->facing);
    }
}

uint8_t *interface_of(void *object, uint32_t id_at) {
    if (!object) return nullptr;
    struct Classes {
        uint8_t unknown[0x14];
        uint8_t **by_id;
        int32_t count;
    };
    const Classes *c = ((const Classes *(__thiscall *)(void *))(*(void ***)object)[1])(object);
    if (!c) return nullptr;
    const int32_t id = *(const int32_t *)(uintptr_t)id_at;
    if (id >= c->count || !c->by_id[id]) return nullptr;
    return (uint8_t *)object + *(const int32_t *)(c->by_id[id] + 0x10);
}

volatile long g_gathered;
void __fastcall gather_triangles(int32_t count, void *const *things) {
    g_gathered++;
    for (int32_t k = 0; k < count; k++) {
        const Shown *shown;
        bool move = false;
        if (const uint8_t *scenery = interface_of(things[k], 0x130b5c8)) {
            const uint32_t kind = *(const uint32_t *)(*(const uint8_t *const *)(scenery + 0x9c) + 0x48);
            if (kind == 0x15 || (kind >= 1 && kind <= 3)) continue;   // nothing to run into
            shown = *(const Shown *const *)(scenery + 0x84);
        } else {
            const uint8_t *solid = interface_of(things[k], 0x1310eb0);
            if (!solid) continue;
            shown = *(const Shown *const *)(solid + 0x30), move = solid[0x40];
        }
        if (!shown) continue;
        const Shape *shape = shown->shape;
        enum : uint32_t { kMet = 0x80, kAsBox = 0x100, kTight = 0x200 };
        const uint32_t flags = shape->flags;
        if (!(flags & kMet) || shown->hidden) continue;
        if (!*(const uint8_t *)0x10f20f0 && shown->layer == 0x12) continue;

        if (flags & kAsBox) {
            float low[4], high[4];
            low[3] = high[3] = 3.4028235e38f;
            ((void(__fastcall *)(const Shape *, float *, float *, const float (*)[4]))0x864620)(shape, low, high, shown->place);
            if (shape->flags & kTight) {   // a fifth off each side, and off the top
                const float fifth = 0.2f;
                const float x = kept(((Exact)high[0] - low[0]) * fifth), z_size = kept((Exact)high[2] - low[2]);
                const Exact z = (Exact)z_size * fifth;
                low[0] = kept((Exact)x + low[0]), low[2] = kept(low[2] + z);
                high[0] = kept((Exact)high[0] - x);
                high[1] = kept(high[1] - ((Exact)high[1] - low[1]) * fifth);
                high[2] = kept(high[2] - z);
            }
            add_box(shown, low, high, move);
            continue;
        }
        if (shape->levels <= 0) continue;
        const uint32_t which = flags >> 16 & 0xff;
        const LevelModel *model = shape->level[which];
        if (model->kind == 0) {
            static const char *const turned[3] = {"010", "100", "000"}, *const straight[3] = {"100", "020", "210"};
            for (int32_t n = 0; n < model->plain->count; n++) add_faces(model->plain->faces[n], shown->place, turned, straight);
        } else if (model->kind == 3) {
            static const char *const turned[3] = {"010", "101", "002"}, *const straight[3] = {"000", "011", "210"};
            for (int32_t n = 0; n < model->boned->count; n++) add_faces(model->boned->faces[n], shown->place, turned, straight);
            const float(*vertex)[3] = ((const float(*(__thiscall *)(const Shown *, uint32_t))[3])0x860920)(shown, which);
            if (!vertex) continue;
            for (int32_t n = 0; n < model->boned->bent_count; n++) {
                add_bent(model->boned->bent[n], vertex);
                vertex += model->boned->bent[n]->vertices;
            }
        }
    }
}
const uint8_t gather_triangles_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x03, 0x00, 0x00};
REWRITE("Collision::GatherTriangles", 0xa68080, gather_triangles_original, gather_triangles, &g_gathered);
}   // namespace
