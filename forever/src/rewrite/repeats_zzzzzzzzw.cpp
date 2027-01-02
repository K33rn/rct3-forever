// A body pushed out of the faces near it, each node by how near it is, and the box round a body
// (tested by tools/equiv/tests/repeats_zzzzzzzzw.inc).
#include "bodies_apart.h"

namespace {

volatile long g_repeats_zzzzzzzzw;

// ---- 0xa72f80: like body_off_faces, but the body is as deep as the way out through it is long -----------------------------------------------------------
float way_out(const Body &body, const Plane *planes, const Plane &way, const Point &at) {
    const Plane back = {-way.x, -way.y, -way.z, 0};
    float nearest = 1e9f;
    bool is_any = false;
    for (int32_t j = 0; j < body.face_count; j++) {
        const Plane &plane = planes[j];
        const Exact facing = summed<ZY_X>((Exact)back.x * plane.x, (Exact)back.y * plane.y, (Exact)back.z * plane.z);
        if (facing == 0) continue;
        const Exact its_own = dot<ZY_X>(plane, body.nodes[body.faces[j][0]]->at);
        const Exact distance = -((((Exact)at.x * plane.x - its_own) + (Exact)at.z * plane.z + (Exact)at.y * plane.y) / facing);
        if (distance >= 0 && distance < nearest) nearest = kept(distance), is_any = true;
    }
    return is_any ? nearest : 0;
}
uint32_t __fastcall body_off_faces_simply(Cutter *self, uint32_t, Body *body, float *how_deep) {
    g_repeats_zzzzzzzzw++;
    enum : uint32_t { MADE = 0x13c8b30, WAYS = 0x13c8930, PLACES = 0x13c4930, DISTANCES = 0x13c48a8, AREAS = 0x13c38a8, SHARES = 0x13c3828 };
    body->box_found();
    Inside met;
    if (!met.found<XY_Z, XZ_Y, XZ_Y>(*self, *body, {MADE, WAYS, PLACES, DISTANCES, AREAS})) return 0;
    const Exact past = (Exact)way_out(*body, (const Plane *)WAYS, met.way, met.at) - 0.05f;
    const float deep = past < 0 ? 0 : kept(past);
    *how_deep = deep;

    // the nearest node takes all of it, and one as far as the body reaches a sixth
    float *const shares = (float *)SHARES;
    float nearest = 1e12f;
    for (int32_t i = 0; i < body->node_count; i++) {
        const Vector from = from_to(met.at, body->nodes[i]->at);
        const Exact far_off = root(squared<XZ_Y>(from.x, from.y, from.z));
        shares[i] = kept(far_off);
        if (far_off < nearest) nearest = kept(far_off);
    }
    const Exact by = 1.0f / (((Exact)body->reach + body->reach) - nearest);
    Exact before = 0, after = 0;
    for (int32_t i = 0; i < body->node_count; i++) {
        const Exact share = 1.0f / (((Exact)shares[i] - nearest) * by * 5.0f + 1.0f);
        shares[i] = share < 0 ? 0 : kept(share);
        if (shares[i] > 1) shares[i] = 1;
        before = speed_of<XZ_Y>(*body->nodes[i]) + before;
    }
    const float grip = body->grip, stiff = body->stiff;
    for (int32_t i = 0; i < body->node_count; i++) {
        Node &node = *body->nodes[i];
        const Exact push = (Exact)deep * shares[i];
        node_pushed<OFF_FACES_SIMPLY>(node, met.way, met.at, push * stiff, (Exact)kept(push) * grip);
        after = speed_of<ZY_X>(node) + after;
    }
    if (after > before) slowed<ZY_X>(*body, kept(before / after));
    body->is_moved = true;
    return 1;
}

// ---- 0xa6f3a0: where a body is: its middle, and its lowest and highest corner; each of its quads is cut in two again along the lower of its diagonals ---
void quad_halved(const Body &body, const Quad &quad) {
    const auto at = [&](int k) -> const Point & { return body.nodes[quad.corners[k]]->at; };
    const Vector one = from_to(at(0), at(2)), other = from_to(at(1), at(3));
    const float one_x = kept(one.x);
    const Point o = rounded(other);
    const Plane way = {kept(other.z * one.y - o.y * one.z), kept(o.x * one.z - (Exact)o.z * one_x), kept((Exact)o.y * one_x - one.y * o.x), 0};
    const Point half = {kept(one_x * (Exact)0.5f), kept(one.y * 0.5f), kept(one.z * 0.5f)};
    const auto height = [&](Exact x, Exact y, Exact z) { return summed<XZ_Y>(kept(x) * (Exact)way.x, y * way.y, z * way.z); };
    const Exact first = height((Exact)half.x + at(0).x, (Exact)half.y + at(0).y, (Exact)half.z + at(0).z);
    const Exact second = height(o.x * (Exact)0.5f + at(1).x, o.y * (Exact)0.5f + at(1).y, (Exact)kept(o.z * (Exact)0.5f) + at(1).z);
    static const uint8_t ALONG_FIRST[6] = {1, 2, 0, 0, 2, 3}, ALONG_SECOND[6] = {0, 1, 3, 3, 1, 2};
    const uint8_t *const which = second > first ? ALONG_SECOND : ALONG_FIRST;
    int32_t *const to = (int32_t *)body.faces + quad.first;
    for (int k = 0; k < 6; k++) to[k] = quad.corners[which[k]];
}
void __fastcall body_box_found(Body *self) {
    g_repeats_zzzzzzzzw++;
    enum : uint32_t { IS_SWEPT = 0x200 };   // where it was counts too
    for (int32_t i = 0; i < self->quad_count; i++) quad_halved(*self, self->quads[i]);
    self->middle = {0, 0, 0};
    for (int k = 0; k < 3; k++) self->low[k] = 1e10f, self->high[k] = -1e10f;
    const auto holds = [&](const Point &at) {
        const float all[3] = {at.x, at.y, at.z};
        for (int k = 0; k < 3; k++) {
            if (all[k] < self->low[k]) self->low[k] = all[k];
            if (all[k] > self->high[k]) self->high[k] = all[k];
        }
    };
    const bool is_swept = self->flags & IS_SWEPT;
    Point &middle = self->middle;
    for (int32_t i = 0; i < self->node_count; i++) {
        const Node &node = *self->nodes[i];
        middle = {kept((Exact)middle.x + node.at.x), kept((Exact)middle.y + node.at.y), kept((Exact)middle.z + node.at.z)};
        holds(node.at);
        if (is_swept) holds(node.was);
    }
    const Exact share = 1.0f / (Exact)self->node_count;
    middle = {kept(share * middle.x), kept(share * middle.y), kept(share * middle.z)};
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa72f80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZZZW::BodyOffFacesSimply", 0xa72f80, first_0xa72f80, (&body_off_faces_simply), &g_repeats_zzzzzzzzw);
static const uint8_t first_0xa6f3a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x8b, 0x51};
REWRITE("RepeatsZZZZZZZZW::BodyBoxFound", 0xa6f3a0, first_0xa6f3a0, (&body_box_found), &g_repeats_zzzzzzzzw);
