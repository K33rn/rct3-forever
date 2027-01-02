// Bodies made of points held together, and what is left of a face when it is cut by planes: for repeats_zzf.cpp, repeats_zzzzzzzzo.cpp and repeats_zzzzzzzzr.cpp.
#pragma once
#include "matrix_sums.h"
#include "repeats.h"

namespace {
struct Point { float x, y, z; };
struct Plane { float x, y, z, unknown; };
struct Vector { Exact x, y, z; };
struct Node {
    float heaviness, unknown[3];
    Point at;
    float unknown_two;
    Point was;
    float unknown_three[5], pushed;
};
static_assert(__builtin_offsetof(Node, was) == 0x20 && __builtin_offsetof(Node, pushed) == 0x40);
struct Link {
    Node *one, *other;
    float length;
};
struct Quad { int32_t first, corners[4]; };   // four nodes, and where in the faces its two lie
struct Body {
    uint32_t unknown;
    float weight, reach;
    Node **nodes;
    int32_t node_count;
    const Link *const *links;
    int32_t link_count;
    uint8_t unknown_two[0xc];
    float grip, stiff;
    uint8_t unknown_three[0x14];
    uint32_t flags;
    const int32_t (*faces)[3];
    uint32_t unknown_four;
    int32_t face_count;
    uint32_t unknown_five[2];
    const Quad *quads;
    int32_t quad_count;
    uint32_t unknown_seven[3];
    float low[4], high[4];
    Point middle;
    uint32_t unknown_six;
    bool is_moved;

    void box_found() {
        if (is_moved) of(0xa6f3a0, this), is_moved = false;
    }
};
static_assert(__builtin_offsetof(Body, grip) == 0x28 && __builtin_offsetof(Body, flags) == 0x44 && __builtin_offsetof(Body, face_count) == 0x50 && __builtin_offsetof(Body, low) == 0x70 &&
              __builtin_offsetof(Body, middle) == 0x90 && __builtin_offsetof(Body, is_moved) == 0xa0);
struct Corner {
    Point at;
    uint32_t unknown;
    int32_t side;   // of the face it came from; NO_SIDE where it was cut
    uint32_t unknown_two[3];
};
enum : int32_t { NO_SIDE = -1 };
struct Cutter {
    uint8_t unknown[0xb0];
    uint32_t sides_cut[0x400][3];
    Corner *corners[0x400];
    int32_t counts[0x400];

    void put(int32_t slot, const Point &a, const Point &b, const Point &c) {
        const Point *const all[3] = {&a, &b, &c};
        for (int k = 0; k < 3; k++) sides_cut[slot][k] = 0, corners[slot][k].at = *all[k], corners[slot][k].side = k;
        counts[slot] = 3;
    }
    void cut(int32_t slot, const Plane &by, float at) { tell(0xa6c690, this, slot, &by, at); }
    bool is_left(int32_t slot) const { return counts[slot] >= 3; }
};
static_assert(__builtin_offsetof(Cutter, corners) == 0x30b0 && __builtin_offsetof(Cutter, counts) == 0x40b0 && sizeof(Corner) == 0x20);

enum : int { XY_Z = 102, XZ_Y = 201, ZY_X = 210 };
Vector from_to(const Point &a, const Point &b) { return {(Exact)b.x - a.x, (Exact)b.y - a.y, (Exact)b.z - a.z}; }
Point rounded(const Vector &v) { return {kept(v.x), kept(v.y), kept(v.z)}; }
// v is made one long, given how long it is; each part of it as it was where it has no length
void made_one_long(Plane &v, Exact length) {
    if (length == 0) {
        v.z = 1;
        return;
    }
    const Exact by = 1.0f / length;
    v.x = kept(v.x * by), v.y = kept(v.y * by), v.z = kept(v.z * by);
}
// the plane of a face, not yet one long; the sums keep one side's x or its y on the FPU, and the other's z until it was first used
template <bool IS_Y_EXACT> void plane_across(Plane &to, const Point &a, const Point &b, const Point &c) {
    Vector one = from_to(a, b);
    const Vector other = from_to(a, c);
    one.z = kept(one.z);
    if (IS_Y_EXACT) one.x = kept(one.x);
    else one.y = kept(one.y);
    const Point o = rounded(other);
    to.x = kept(other.z * one.y - o.y * one.z), to.y = kept(o.x * one.z - one.x * o.z), to.z = kept(one.x * o.y - o.x * one.y);
}
template <int ORDER> Exact dot(const Plane &plane, const Point &p) { return summed<ORDER>((Exact)plane.x * p.x, (Exact)plane.y * p.y, (Exact)plane.z * p.z); }
struct Mark {
    bool is, is_met;
    float push;
};
struct Face {
    Plane corners[3];
    uint32_t ways;
    uint32_t unknown[3];
    enum : uint32_t { AS_IT_IS = 1, ONE_SIDED = 2 };   // (else it is turned to the side the body came from)

    const Point &at(int k) const { return (const Point &)corners[k]; }
};
static_assert(sizeof(Face) == 0x40);
template <int ORDER> Exact speed_of(const Node &node) {
    const Vector v = from_to(node.was, node.at);
    return squared<ORDER>(v.x, v.y, v.z) / node.heaviness;
}
// all of them slowed, so that together they go no faster than before
template <int ORDER> void slowed(const Body &body, float by) {
    for (int32_t i = 0; i < body.node_count; i++) {
        Node &node = *body.nodes[i];
        const Vector v = from_to(node.was, node.at);
        const float y = kept(v.y);
        const Exact fast = squared<ORDER>(v.x, y, v.z);
        if (!(fast > 0)) continue;
        const Exact scale = root(by * fast) / root(fast);
        node.at = {kept((Exact)kept(v.x * scale) + node.was.x), kept((Exact)kept(y * scale) + node.was.y), kept(v.z * scale + node.was.z)};
    }
}
// a node pushed along the normal; where it runs into what is there, it is held back along it too. The four who ask round in ways of their own.
enum Who { FIRST, SECOND, OFF_FACES, OFF_FACES_SIMPLY };
constexpr bool is_by_faces(Who who) { return who == OFF_FACES || who == OFF_FACES_SIMPLY; }
constexpr bool is_second(Who who) { return who == SECOND || who == OFF_FACES_SIMPLY; }
template <Who WHO> void node_pushed(Node &node, const Plane &normal, const Point &middle, Exact distance, Exact held) {
    const float by = kept(distance);
    Vector move = {normal.x * (is_by_faces(WHO) ? distance : (Exact)by), (Exact)normal.y * by, kept((Exact)normal.z * by)};
    Vector from = from_to(middle, node.at);
    if (WHO != FIRST) from.z = kept(from.z);
    const Exact side = summed<WHO == FIRST ? ZY_X : XZ_Y>(from.x * normal.x, from.y * normal.y, from.z * normal.z);
    if (WHO == FIRST ? side >= 0 : side <= 0) {
        Vector fast = from_to(node.was, node.at);
        fast.x = kept(fast.x);
        if (is_second(WHO)) fast.z = kept(fast.z);
        const Exact into = summed<is_second(WHO) ? XZ_Y : ZY_X>(fast.x * normal.x, fast.y * normal.y, fast.z * normal.z);
        if (WHO == FIRST ? into > 0 : into < 0) {
            const float along = kept(into);
            const Vector slide = {kept(fast.x - (Exact)normal.x * along), fast.y - (Exact)along * normal.y, (Exact)kept(fast.z) - kept((Exact)along * normal.z)};
            const Exact length = root(squared<is_by_faces(WHO) ? ZY_X : XZ_Y>(slide.x, slide.y, slide.z));
            if (length > 0) {
                const float slides = kept(length);
                if (held > slides) held = slides;
                const Exact share = held / slides;
                move.x = move.x - kept(slide.x * share), move.y = move.y - kept(slide.y * share), move.z = kept(move.z - slide.z * share);
            }
        }
    }
    node.at = {kept(move.x + node.at.x), kept(move.y + node.at.y), kept(move.z + node.at.z)};
}
template <int ORDER> float area_left(const Corner *all, int32_t count) {
    float area = 0;
    for (int32_t k = 2; k < count; k++) {
        const Vector one = from_to(all[0].at, all[k - 1].at), other = from_to(all[0].at, all[k].at);
        const Point o = rounded(other);
        const float x = kept(other.z * one.y - o.y * one.z), y = kept(o.x * one.z - one.x * other.z);
        area = kept(root(squared<ORDER>(x, y, one.x * o.y - o.x * one.y)) + area);
    }
    return area;
}
struct KeptFor { uint32_t made, ways, places, distances, areas; };   // where the game keeps what it works out
struct Inside {   // what of the faces near a body lies in it: each piece's middle, weighed by its area, and the way they all look; not if it is none
    int32_t pieces;
    Point at;
    Plane way;

    template <int LENGTH, int DISTANCE, int ORDER> bool found(Cutter &self, Body &body, const KeptFor &room);
};
template <int LENGTH, int DISTANCE, int ORDER> bool Inside::found(Cutter &self, Body &body, const KeptFor &room) {
    uint32_t &made = *(uint32_t *)room.made;
    Plane *const planes = (Plane *)room.ways, *const places = (Plane *)room.places;
    if (!(made & 1)) {
        made |= 1;
        for (int i = 0; i < 0x20; i++) planes[i].unknown = 3.40282347e38f;
    }
    if (!(made & 2)) {
        made |= 2;
        for (int i = 0; i < 0x400; i++) places[i].unknown = 3.40282347e38f;
    }
    float *const distances = (float *)room.distances, *const areas = (float *)room.areas;

    Vector sum = {0, 0, 0};
    for (int32_t i = 0; i < body.node_count; i++) {
        const Point &was = body.nodes[i]->was;
        sum = {sum.x + was.x, sum.y + was.y, kept(sum.z + was.z)};
    }
    const Exact share = 1.0f / (Exact)body.node_count;
    const Point middle = {kept(share * sum.x), kept(kept(share) * sum.y), kept(kept(share) * sum.z)};
    const auto corner = [&](int32_t face, int k) -> const Point & { return body.nodes[body.faces[face][k]]->at; };
    for (int32_t j = 0; j < body.face_count; j++) {
        Plane &plane = planes[j];
        plane_across<false>(plane, corner(j, 0), corner(j, 1), corner(j, 2));
        made_one_long(plane, root(squared<LENGTH>(plane.x, plane.y, plane.z)));
        distances[j] = kept(dot<DISTANCE>(plane, corner(j, 0)));
    }

    // what of the faces lies in the body: each piece's middle, weighed by its area, and the way they all look
    pieces = 0, at = {0, 0, 0}, way = {0, 0, 0, 0};
    float large = 0;
    const Face *const faces = (const Face *)0x1342a00;
    for (int32_t i = 0; i < *(const volatile int32_t *)0x13429e8; i++) {
        const Face &face = faces[i];
        self.put(pieces, face.at(0), face.at(1), face.at(2));
        for (int32_t j = 0; j < body.face_count; j++) self.cut(pieces, planes[j], distances[j]);
        if (!self.is_left(pieces)) continue;
        const Corner *const all = self.corners[pieces];
        areas[pieces] = area_left<ORDER>(all, self.counts[pieces]);
        const Exact area = (Exact)areas[pieces] * 0.5f;
        areas[pieces] = kept(area);
        const Vector one = {kept((Exact)face.at(1).x - face.at(0).x), kept((Exact)face.at(1).y - face.at(0).y), kept((Exact)face.at(1).z - face.at(0).z)}, other = from_to(face.at(0), face.at(2));
        const Point o = rounded(other);
        Exact x = other.z * one.y - o.y * one.z;
        float y = kept(o.x * one.z - one.x * o.z), z = 1;
        const Exact last = one.x * o.y - o.x * one.y, length = root(squared<ORDER>(x, y, last));
        if (length != 0) {
            const Exact by = 1.0f / length;
            x = x * by, y = kept(y * by), z = kept(last * by);
        }
        const auto looks_away = [&](const Point &seen_from) {
            const Vector to = from_to(face.at(0), seen_from);
            return summed<ORDER>(to.x * x, to.y * y, to.z * z) < 0;
        };
        if (face.ways & Face::ONE_SIDED) {
            if (looks_away(body.middle)) continue;
        } else if (!(face.ways & Face::AS_IT_IS) && looks_away(middle)) x = -x, y = -y, z = -z;
        const float by_area = kept(area);
        way = {kept(x * by_area + way.x), kept((Exact)by_area * y + way.y), kept((Exact)kept((Exact)by_area * z) + way.z), 0};
        Point &place = (Point &)places[pieces];
        const int32_t count = self.counts[pieces];
        place = all[0].at;
        for (int32_t k = 1; k < count; k++) place = {kept((Exact)all[k].at.x + place.x), kept((Exact)all[k].at.y + place.y), kept((Exact)all[k].at.z + place.z)};
        const Exact each = 1.0f / (Exact)count;
        place = {kept(each * place.x), kept(each * place.y), kept(each * place.z)};
        at = {kept(area * place.x + at.x), kept((Exact)kept(area * place.y) + at.y), kept((Exact)kept(area * place.z) + at.z)};
        large = kept(area + large);
        pieces++;
    }
    if (!(large > 0)) return false;
    const Exact by = 1.0f / (Exact)large;
    body.flags |= 1;
    at = {kept(at.x * by), kept(at.y * by), kept(at.z * by)};
    made_one_long(way, root(squared<ZY_X>(way.x, way.y, way.z)));
    return true;
}
}   // namespace
