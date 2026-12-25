// Bodies made of points held together, pushed out of one another and out of the faces they run into.
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzf;

// what the two below share: a body, and what is left of a face when it is cut by planes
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
    uint8_t unknown_five[0x1c];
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
// a node pushed along the normal; where it runs into what is there, it is held back along it too. The three who ask round in ways of their own.
enum Who { FIRST, SECOND, OFF_FACES };
template <Who WHO> void node_pushed(Node &node, const Plane &normal, const Point &middle, Exact distance, Exact held) {
    const float by = kept(distance);
    Vector move = {normal.x * (WHO == OFF_FACES ? distance : (Exact)by), (Exact)normal.y * by, kept((Exact)normal.z * by)};
    Vector from = from_to(middle, node.at);
    if (WHO != FIRST) from.z = kept(from.z);
    const Exact side = summed<WHO == FIRST ? ZY_X : XZ_Y>(from.x * normal.x, from.y * normal.y, from.z * normal.z);
    if (WHO == FIRST ? side >= 0 : side <= 0) {
        Vector fast = from_to(node.was, node.at);
        fast.x = kept(fast.x);
        if (WHO == SECOND) fast.z = kept(fast.z);
        const Exact into = summed<WHO == SECOND ? XZ_Y : ZY_X>(fast.x * normal.x, fast.y * normal.y, fast.z * normal.z);
        if (WHO == FIRST ? into > 0 : into < 0) {
            const float along = kept(into);
            const Vector slide = {kept(fast.x - (Exact)normal.x * along), fast.y - (Exact)along * normal.y, (Exact)kept(fast.z) - kept((Exact)along * normal.z)};
            const Exact length = root(squared<WHO == OFF_FACES ? ZY_X : XZ_Y>(slide.x, slide.y, slide.z));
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

// ---- 0xa705b0: two bodies pushed apart: their faces are cut by one another's; what is left says where, which way and how deep ----------------------------
struct Mark {
    bool is, is_met;
    float push;
};
struct Meeting {   // of the faces left: where they are, and which way they look, by how large they are
    Exact way_x = 0, way_z = 0;
    float way_y = 0, large = 0;
    Point at = {0, 0, 0};

    template <int SIGN> void counted(const Cutter &cutter, int32_t slot, const Plane &plane, const int32_t (&face)[3], Mark *marks) {
        const int32_t count = cutter.counts[slot];
        if (count < 3) return;
        const Corner *const all = cutter.corners[slot];
        Exact area = 0;
        for (int32_t k = 1; k + 1 < count; k++) {
            const Vector one = from_to(all[0].at, all[k].at), other = from_to(all[0].at, all[k + 1].at);
            const Point o = rounded(other);
            const float x = kept(other.z * one.y - o.y * one.z), y = kept(o.x * one.z - one.x * o.z);
            const Exact z = one.x * o.y - o.x * one.y;
            area = root(squared<XZ_Y>(x, y, z)) + area;
        }
        area = area * 0.5f;
        way_x = way_x + area * plane.x * SIGN, way_y = kept(way_y + (Exact)kept(area * plane.y) * SIGN), way_z = way_z + (Exact)kept(area * plane.z) * SIGN;
        bool is_cut = false;
        Vector sum = {0, 0, 0};
        for (int32_t k = 0; k < count; k++) sum = {sum.x + all[k].at.x, sum.y + all[k].at.y, sum.z + all[k].at.z}, is_cut |= all[k].side == NO_SIDE;
        const Exact share = 1.0f / (Exact)count;
        const float rounded_share = kept(share), x = kept(share * sum.x);
        const Exact y = rounded_share * sum.y, z = (Exact)rounded_share * kept(sum.z);
        at = {kept((Exact)kept(x * area) + at.x), kept((Exact)kept(y * area) + at.y), kept(z * area + at.z)};
        large = kept(area + large);
        if (is_cut)
            for (int32_t node : face) marks[node].is_met = true;
    }
};
struct Sums { Vector at, was; };
Sums summed_up(const Body &body, Mark *marks) {
    Sums all = {};
    for (int32_t i = 0; i < body.node_count; i++) {
        marks[i].is = true, marks[i].is_met = false, marks[i].push = 0;
        const Node &node = *body.nodes[i];
        all.at = {all.at.x + node.at.x, all.at.y + node.at.y, all.at.z + node.at.z}, all.was = {all.was.x + node.was.x, all.was.y + node.was.y, all.was.z + node.was.z};
    }
    return all;
}
float deep_enough(const Cutter &cutter, const Plane &way, int32_t all) {   // by how far out the corners reach
    Exact most = -1e10f;
    float least = 1e10f;
    bool is_any = false;
    for (int32_t slot = 0; slot < all; slot++) {
        if (!cutter.is_left(slot)) continue;
        for (int32_t k = 0; k < cutter.counts[slot]; k++) {
            const Exact distance = dot<ZY_X>(way, cutter.corners[slot][k].at);
            const float rounded_far = kept(distance);
            if (distance < least) least = rounded_far;
            if (distance > most) most = rounded_far;
        }
        is_any = true;
    }
    return is_any ? kept(most - least) : 0;
}
float deep_by_means(const Cutter &cutter, const Plane &way, int32_t first, int32_t all) {   // by the means of the two sides
    Exact sums[2] = {0, 0};
    int32_t counts[2] = {0, 0};
    for (int32_t slot = 0; slot < all; slot++) {
        if (!cutter.is_left(slot)) continue;
        const int which = slot >= first;
        for (int32_t k = 0; k < cutter.counts[slot]; k++) sums[which] = sums[which] + dot<ZY_X>(way, cutter.corners[slot][k].at);
        counts[which] += cutter.counts[slot];
    }
    if (counts[0] <= 0 || counts[1] <= 0) return 0;
    const float one = kept((Exact)kept(sums[0]) / counts[0]);
    const Exact other = sums[1] / counts[1];
    return one > other ? kept(one - other) : 0;
}
// what comes back is how fast they go now, on top of `speed`
template <Who WHO> Exact all_pushed(Exact speed, Body &body, const Mark *marks, const Plane &way, const Point &at, float distance, float grip, float stiff) {
    bool is_any = false;
    for (int32_t i = 0; i < body.node_count; i++) {
        Node &node = *body.nodes[i];
        if (marks[i].is_met) {
            const Exact by = (Exact)distance * marks[i].push;
            const Exact held = (Exact)kept(by) * grip;
            node_pushed<WHO>(node, way, at, by * stiff, WHO == FIRST ? -held : held), is_any = true;
        }
        speed = speed_of<XZ_Y>(node) + speed;
    }
    if (is_any) body.is_moved = true;
    return speed;
}
void __fastcall bodies_apart(Cutter *self, uint32_t, Body *one, Body *other) {
    g_repeats_zzf++;
    one->box_found(), other->box_found();
    for (int k = 0; k < 3; k++)
        if (!(one->high[k] > other->low[k]) || !(one->low[k] < other->high[k])) return;

    enum : uint32_t { MADE = 0x13c3110, MARKS = 0x13c2c08, MARKS_TOO = 0x13c2b08, WAYS = 0x13c2f10, WAYS_TOO = 0x13c2d10, DISTANCES = 0x13c2a08, DISTANCES_TOO = 0x13c2a88 };
    uint32_t &made = *(uint32_t *)MADE;
    Plane *const planes = (Plane *)WAYS, *const planes_too = (Plane *)WAYS_TOO;
    for (int k = 0; k < 2; k++)
        if (!(made & 1u << k)) made |= 1u << k, ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0x402b90)(k ? planes_too : planes, 0x10, 0x20, 0x407490);
    Mark *const marks = (Mark *)MARKS, *const marks_too = (Mark *)MARKS_TOO;
    float *const distances = (float *)DISTANCES, *const distances_too = (float *)DISTANCES_TOO;

    // how the two moved since, together
    const Sums sums = summed_up(*one, marks), sums_too = summed_up(*other, marks_too);
    const Exact share = 1.0f / (Exact)one->node_count, share_too = 1.0f / (Exact)other->node_count;
    const float rounded_share = kept(share_too);
    const Point moved = {kept(kept(kept(sums.at.x) * share) - kept(sums.was.x) * share), kept((Exact)kept(kept(sums.at.y) * share) - kept(kept(sums.was.y) * share)),
                         kept(kept(sums.at.z) * share - kept(kept(sums.was.z) * share))};
    const Vector moved_too = {kept(kept(sums_too.at.x * share_too) - (Exact)rounded_share * kept(sums_too.was.x)), kept(rounded_share * sums_too.at.y - kept((Exact)rounded_share * kept(sums_too.was.y))),
                              (Exact)rounded_share * kept(sums_too.at.z) - kept((Exact)rounded_share * kept(sums_too.was.z))};
    const Point together = {kept(moved_too.x + moved.x), kept(moved_too.y + moved.y), kept(moved_too.z + moved.z)};

    const int32_t first = one->face_count, second = other->face_count;
    const auto corner = [](const Body &body, int32_t face, int k) -> const Point & { return body.nodes[body.faces[face][k]]->at; };
    for (int32_t i = 0; i < first; i++) self->put(i, corner(*one, i, 0), corner(*one, i, 1), corner(*one, i, 2));
    bool is_any = false;
    for (int32_t j = 0; j < second; j++) {
        Plane &plane = planes_too[j];
        const Point &at = corner(*other, j, 0);
        plane_across<true>(plane, at, corner(*other, j, 1), corner(*other, j, 2));
        made_one_long(plane, kept(root(squared<XY_Z>(plane.x, plane.y, plane.z))));
        distances_too[j] = kept(dot<XZ_Y>(plane, at));
        for (int32_t i = 0; i < one->face_count; i++) self->cut(i, plane, distances_too[j]), is_any |= self->is_left(i);
    }
    if (!is_any) return;
    for (int32_t j = 0; j < second; j++) self->put(first + j, corner(*other, j, 0), corner(*other, j, 1), corner(*other, j, 2));
    is_any = false;
    for (int32_t i = 0; i < first; i++) {
        Plane &plane = planes[i];
        const Point &at = corner(*one, i, 0);
        plane_across<false>(plane, at, corner(*one, i, 1), corner(*one, i, 2));
        made_one_long(plane, root(squared<XY_Z>(plane.x, plane.y, plane.z)));
        distances[i] = kept(dot<ZY_X>(plane, at));
        for (int32_t j = 0; j < other->face_count; j++) self->cut(first + j, plane, distances[i]), is_any |= self->is_left(first + j);
    }
    if (!is_any) return;

    Meeting met;
    for (int32_t i = 0; i < first; i++) met.counted<1>(*self, i, planes[i], one->faces[i], marks);
    for (int32_t j = 0; j < second; j++) met.counted<-1>(*self, first + j, planes_too[j], other->faces[j], marks_too);
    if (!(met.large > 0)) return;
    const Exact by = 1.0f / (Exact)met.large;
    const Point at = {kept(met.at.x * by), kept(met.at.y * by), kept(met.at.z * by)};
    Exact way_x = met.way_x;
    Plane way = {0, met.way_y, 1, 0};
    const Exact length = root(squared<XZ_Y>(met.way_x, met.way_y, met.way_z));
    if (length != 0) {
        const Exact scale = 1.0f / length;
        way_x = way_x * scale, way.y = kept(way.y * scale), way.z = kept(met.way_z * scale);
    }
    const Exact heavier = one->weight < other->weight ? (Exact)other->weight / one->weight : (Exact)one->weight / other->weight;
    Exact unlike = (heavier - 1.0f) * 0.01f;   // (how unlike their weights are)
    const float rounded_unlike = unlike > 1 ? 1 : kept(unlike);
    const Exact pulled = (Exact)rounded_unlike * 0.2f;
    way.x = kept(way_x + kept(together.x * pulled)), way.y = kept((Exact)kept(together.y * pulled) + way.y);
    const Exact way_z = (Exact)kept(pulled * together.z) + way.z, long_now = root(squared<XZ_Y>(way.x, way.y, way_z));
    if (long_now == 0) way.z = 1;
    else {
        const Exact scale = 1.0f / long_now;
        way.x = kept(way.x * scale), way.y = kept(way.y * scale), way.z = kept(way_z * scale);
    }
    const float deep = rounded_unlike > 0.1f ? deep_enough(*self, way, first + second) : deep_by_means(*self, way, first, first + second);

    // how much of it each node takes, by how near it is
    Exact before = 0;
    const auto shared = [&](const Body &body, int32_t i) {
        const Vector from = from_to(at, body.nodes[i]->at);
        const Exact near_it = 1.0f - root(squared<XZ_Y>(from.x, from.y, from.z)) / ((Exact)body.reach * 1.25f);
        return near_it < 0.05f ? 0.05f : kept(near_it);
    };
    for (int32_t i = 0; i < one->node_count; i++) {
        if (marks[i].is_met) marks[i].push = kept(-((Exact)one->weight * shared(*one, i)));
        before = speed_of<XZ_Y>(*one->nodes[i]) + before;
    }
    for (int32_t i = 0; i < other->node_count; i++) {
        if (marks_too[i].is_met) marks_too[i].push = shared(*other, i), marks[i].push = kept((Exact)other->weight * marks[i].push);   // (the first's again, as in the game)
        before = speed_of<XZ_Y>(*other->nodes[i]) + before;
    }
    Exact most = (Exact)rounded_unlike + 0.01f;
    if (most > 1) most = 1;
    const float push = kept(most * deep / ((Exact)other->weight + one->weight)), grip = one->grip < other->grip ? one->grip : other->grip, stiff = kept(((Exact)one->stiff + other->stiff) * 0.5f);
    const Exact after = all_pushed<SECOND>(all_pushed<FIRST>(0, *one, marks, way, at, push, grip, stiff), *other, marks_too, way, at, push, grip, stiff);
    if (after > before) {
        const float slower = kept(before / after);
        slowed<XZ_Y>(*one, slower), slowed<ZY_X>(*other, slower);
    }
}

// ---- 0xa73df0: a body pushed out of the faces found near it; false where it meets none of them, and `deepest` at least as deep as it lies -------------------
struct Face {
    Plane corners[3];
    uint32_t ways;   
    uint32_t unknown[3];
    enum : uint32_t { AS_IT_IS = 1, ONE_SIDED = 2 };   // (else it is turned to the side the body came from)

    const Point &at(int k) const { return (const Point &)corners[k]; }
};
static_assert(sizeof(Face) == 0x40);
Plane edge_plane(const Point &from, const Point &to, const Plane &normal, bool is_first, float &distance) {   // it stands on the edge
    const Vector along = from_to(from, to);
    const Point e = rounded(along);
    Vector v = {along.z * normal.y - (Exact)e.y * normal.z, (Exact)e.x * normal.z - (Exact)normal.x * e.z, (Exact)normal.x * e.y - (Exact)e.x * normal.y};
    const Exact length = root(is_first ? squared<ZY_X>(v.x, v.y, v.z) : squared<XZ_Y>(v.x, v.y, v.z));
    if (length == 0) v.z = 1;
    else {
        const Exact by = 1.0f / length;
        v = {v.x * by, v.y * by, v.z * by};
    }
    distance = kept(summed<ZY_X>(v.x * from.x, v.y * from.y, v.z * from.z));
    return {kept(v.x), kept(v.y), kept(v.z), 0};
}
float area_left(const Corner *all, int32_t count) {
    float area = 0;
    for (int32_t k = 2; k < count; k++) {
        const Vector one = from_to(all[0].at, all[k - 1].at), other = from_to(all[0].at, all[k].at);
        const Point o = rounded(other);
        const float x = kept(other.z * one.y - o.y * one.z), y = kept(o.x * one.z - one.x * other.z);
        area = kept(root(squared<ZY_X>(x, y, one.x * o.y - o.x * one.y)) + area);
    }
    return area;
}
uint32_t __fastcall body_off_faces(Cutter *self, uint32_t, Body *body, float *deepest) {
    g_repeats_zzf++;
    enum : uint32_t { MADE = 0x13cde40, WAYS = 0x13cdc40, PLACES = 0x13c9c40, DISTANCES = 0x13c9b38, PUSHES = 0x13c9bb8, AREAS = 0x13c8b38, FACES = 0x1342a00, FACE_COUNT = 0x13429e8 };
    *deepest = 0;
    body->box_found();
    uint32_t &made = *(uint32_t *)MADE;
    Plane *const planes = (Plane *)WAYS, *const places = (Plane *)PLACES;
    if (!(made & 1)) {
        made |= 1;
        for (int i = 0; i < 0x20; i++) planes[i].unknown = 3.40282347e38f;
    }
    if (!(made & 2)) {
        made |= 2;
        for (int i = 0; i < 0x400; i++) places[i].unknown = 3.40282347e38f;
    }
    float *const distances = (float *)DISTANCES, *const pushes = (float *)PUSHES, *const areas = (float *)AREAS;

    Vector sum = {0, 0, 0};
    for (int32_t i = 0; i < body->node_count; i++) {
        const Point &was = body->nodes[i]->was;
        sum = {sum.x + was.x, sum.y + was.y, kept(sum.z + was.z)}, pushes[i] = 0;
    }
    const Exact share = 1.0f / (Exact)body->node_count;
    const Point middle = {kept(share * sum.x), kept(kept(share) * sum.y), kept(kept(share) * sum.z)};
    const auto corner = [&](int32_t face, int k) -> const Point & { return body->nodes[body->faces[face][k]]->at; };
    for (int32_t j = 0; j < body->face_count; j++) {
        Plane &plane = planes[j];
        plane_across<false>(plane, corner(j, 0), corner(j, 1), corner(j, 2));
        made_one_long(plane, root(squared<XZ_Y>(plane.x, plane.y, plane.z)));
        distances[j] = kept(dot<ZY_X>(plane, corner(j, 0)));
    }

    // what of the faces lies in the body: each piece's middle, weighed by its area, and the way they all look
    int32_t pieces = 0;
    float large = 0;
    Point at = {0, 0, 0};
    Plane way = {0, 0, 0, 0};
    const Face *const faces = (const Face *)FACES;
    for (int32_t i = 0; i < *(const volatile int32_t *)FACE_COUNT; i++) {
        const Face &face = faces[i];
        self->put(pieces, face.at(0), face.at(1), face.at(2));
        for (int32_t j = 0; j < body->face_count; j++) self->cut(pieces, planes[j], distances[j]);
        if (!self->is_left(pieces)) continue;
        const Corner *const all = self->corners[pieces];
        areas[pieces] = area_left(all, self->counts[pieces]);
        const Exact area = (Exact)areas[pieces] * 0.5f;
        areas[pieces] = kept(area);
        const Vector one = {kept((Exact)face.at(1).x - face.at(0).x), kept((Exact)face.at(1).y - face.at(0).y), kept((Exact)face.at(1).z - face.at(0).z)}, other = from_to(face.at(0), face.at(2));
        const Point o = rounded(other);
        Exact x = other.z * one.y - o.y * one.z;
        float y = kept(o.x * one.z - one.x * o.z), z = 1;
        const Exact last = one.x * o.y - o.x * one.y, length = root(squared<ZY_X>(x, y, last));
        if (length != 0) {
            const Exact by = 1.0f / length;
            x = x * by, y = kept(y * by), z = kept(last * by);
        }
        const auto looks_away = [&](const Point &seen_from) {
            const Vector to = from_to(face.at(0), seen_from);
            return summed<ZY_X>(to.x * x, to.y * y, to.z * z) < 0;
        };
        if (face.ways & Face::ONE_SIDED) {
            if (looks_away(body->middle)) continue;
        } else if (!(face.ways & Face::AS_IT_IS) && looks_away(middle)) x = -x, y = -y, z = -z;
        const float by_area = kept(area);
        way = {kept(x * by_area + way.x), kept((Exact)by_area * y + way.y), kept((Exact)kept((Exact)by_area * z) + way.z), 0};
        Point &place = (Point &)places[pieces];
        const int32_t count = self->counts[pieces];
        place = all[0].at;
        for (int32_t k = 1; k < count; k++) place = {kept((Exact)all[k].at.x + place.x), kept((Exact)all[k].at.y + place.y), kept((Exact)all[k].at.z + place.z)};
        const Exact each = 1.0f / (Exact)count;
        place = {kept(each * place.x), kept(each * place.y), kept(each * place.z)};
        at = {kept(area * place.x + at.x), kept((Exact)kept(area * place.y) + at.y), kept((Exact)kept(area * place.z) + at.z)};
        large = kept(area + large);
        pieces++;
    }
    if (!(large > 0)) return 0;
    const Exact by = 1.0f / (Exact)large;
    body->flags |= 1;
    at = {kept(at.x * by), kept(at.y * by), kept(at.z * by)};
    made_one_long(way, root(squared<ZY_X>(way.x, way.y, way.z)));

    // how deep they lie behind each of the body's faces that looks against them, over that face only
    const Plane back = {-way.x, -way.y, -way.z, 0};
    bool is_against[0x20];
    for (int32_t j = 0; j < body->face_count; j++) is_against[j] = summed<XZ_Y>((Exact)way.x * planes[j].x, (Exact)way.y * planes[j].y, (Exact)way.z * planes[j].z) < -0.1f;
    float deep = 0;
    for (int32_t j = 0; j < body->face_count; j++) {
        if (!is_against[j]) continue;
        const Plane &plane = planes[j];
        float edge_at[3];
        Plane edges[3];
        for (int k = 0; k < 3; k++) edges[k] = edge_plane(corner(j, (k + 1) % 3), corner(j, (k + 2) % 3), way, k == 0, edge_at[k]);
        float deep_here = 0;
        for (int32_t piece = 0; piece < pieces; piece++) {
            for (int32_t k = 0; k < self->counts[piece]; k++) self->corners[pieces][k].at = self->corners[piece][k].at, self->corners[pieces][k].side = NO_SIDE;
            self->counts[pieces] = self->counts[piece];
            for (int k = 0; k < 3; k++) self->cut(pieces, edges[k], edge_at[k]);
            if (!self->is_left(pieces)) continue;
            const Exact scale = -1.0f / summed<ZY_X>((Exact)back.x * plane.x, (Exact)back.y * plane.y, (Exact)back.z * plane.z);
            for (int32_t k = 0; k < self->counts[pieces]; k++) {
                const Vector from = from_to(corner(j, 0), self->corners[pieces][k].at);
                const Exact distance = summed<ZY_X>(from.x * plane.x, from.y * plane.y, from.z * plane.z) * scale;
                const float rounded_distance = kept(distance);
                if (!(distance > deep_here) || !((Exact)body->reach + body->reach > rounded_distance)) continue;
                deep_here = rounded_distance;
                if (rounded_distance > deep) deep = rounded_distance;
            }
        }
        for (int32_t node : body->faces[j])
            if (deep_here > pushes[node]) pushes[node] = deep_here;
    }
    if (deep > *deepest) *deepest = deep;

    Exact before = 0, after = 0;
    for (int32_t i = 0; i < body->node_count; i++) before = speed_of<XZ_Y>(*body->nodes[i]) + before;
    const float grip = body->grip, stiff = body->stiff, by_depth = kept((Exact)deep - 0.05f);
    for (int32_t i = 0; i < body->node_count; i++) {
        Node &node = *body->nodes[i];
        node_pushed<OFF_FACES>(node, way, at, (Exact)(by_depth < 0 ? 0 : by_depth) * stiff, (Exact)grip * deep * 5.0f);
        after = speed_of<ZY_X>(node) + after, node.pushed = deep;
    }
    if (after > before) slowed<ZY_X>(*body, kept(before / after));
    // what holds on to a node that was pushed comes after it
    for (int32_t i = 0; i < body->link_count; i++) {
        const Link &link = *body->links[i];
        const bool is_one = !(link.one->pushed <= 0), is_other = !(link.other->pushed <= 0);
        if (is_one == is_other) continue;
        const Vector apart = from_to(link.one->at, link.other->at);
        const float x = kept(apart.x);
        const Exact length = root(squared<ZY_X>(x, apart.y, apart.z)), share = (length - link.length) / length;
        const Vector step = {kept(x * share), kept(apart.y * share), apart.z * share};
        Point &moves = is_one ? link.other->at : link.one->at;
        if (is_one) moves = {kept((Exact)moves.x - step.x), kept((Exact)moves.y - step.y), kept((Exact)moves.z - step.z)};
        else moves = {kept(step.x + moves.x), kept(step.y + moves.y), kept(step.z + moves.z)};
    }
    body->is_moved = true;
    return 1;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa705b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x9c, 0x36, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZF::BodiesApart", 0xa705b0, first_0xa705b0, (&bodies_apart), &g_repeats_zzf);
static const uint8_t first_0xa73df0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x0a, 0x00, 0x00, 0xa1, 0x34};
REWRITE("RepeatsZZF::BodyOffFaces", 0xa73df0, first_0xa73df0, (&body_off_faces), &g_repeats_zzf);
