// A body pushed out of another that stays where it is (tested by tools/equiv/tests/repeats_zzzzzzzzo.inc).
#include "bodies_apart.h"

namespace {

volatile long g_repeats_zzzzzzzzo;

// ---- 0xa720b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pushed {   // by the faces left, each along its own plane by how large it is
    Point way = {0, 0, 0};
    Exact large = 0;

    template <int SIGN> void counted(const Cutter &cutter, int32_t slot, const Plane &plane, const int32_t (&face)[3], Mark *marks) {
        if (!cutter.is_left(slot)) return;
        const Corner *const all = cutter.corners[slot];
        const int32_t count = cutter.counts[slot];
        Exact twice = 0;
        for (int32_t k = 1; k + 1 < count; k++) {
            const Vector one = from_to(all[0].at, all[k].at), other = from_to(all[0].at, all[k + 1].at);
            const Point a = rounded(one), b = rounded(other);
            const float x = kept(other.z * a.y - (Exact)b.y * a.z), y = kept((Exact)a.z * b.x - b.z * one.x), z = kept(b.y * one.x - (Exact)a.y * b.x);
            twice = twice + root(squared<XZ_Y>(x, y, z));
        }
        const Exact area = twice * 0.5f;
        const float rounded_area = kept(area);
        way.x = kept(way.x + area * plane.x * SIGN);
        way.y = kept(way.y + (Exact)rounded_area * plane.y * SIGN);
        way.z = kept(way.z + (Exact)kept((Exact)rounded_area * plane.z) * SIGN);
        large = large + rounded_area;
        bool is_cut = false;
        for (int32_t k = 0; k < count; k++) is_cut |= all[k].side == NO_SIDE;
        if (is_cut)
            for (const int32_t node : face) marks[node].is_met = true;
    }
};
float half_as_deep(const Cutter &cutter, const Vector &way, int32_t all) {   // by how far out the corners reach
    Exact most = -1e10f;
    float least = 1e10f;
    for (int32_t slot = 0; slot < all; slot++) {
        if (!cutter.is_left(slot)) continue;
        for (int32_t k = 0; k < cutter.counts[slot]; k++) {
            const Point &at = cutter.corners[slot][k].at;
            const Exact distance = summed<ZY_X>(way.x * at.x, way.y * at.y, way.z * at.z);
            const float rounded_far = kept(distance);
            if (distance < least) least = rounded_far;
            if (distance > most) most = rounded_far;
        }
    }
    return kept((most - least) * 0.5f);
}
void __fastcall body_off_other(Cutter *self, uint32_t, Body *one, Body *other) {
    g_repeats_zzzzzzzzo++;
    one->box_found(), other->box_found();
    for (int k = 0; k < 3; k++)
        if (!(one->high[k] > other->low[k]) || !(one->low[k] < other->high[k])) return;

    enum : uint32_t { MADE = 0x13c3820, WAYS = 0x13c3620, WAYS_TOO = 0x13c3420, MARKS = 0x13c3318, MARKS_TOO = 0x13c3218, DISTANCES = 0x13c3198, DISTANCES_TOO = 0x13c3118, MAKE = 0x407490 };
    uint32_t &made = *(uint32_t *)MADE;
    Plane *const planes = (Plane *)WAYS, *const planes_too = (Plane *)WAYS_TOO;
    for (int k = 0; k < 2; k++)
        if (!(made & 1u << k)) made |= 1u << k, ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0x402b90)(k ? planes_too : planes, sizeof(Plane), 0x20, MAKE);
    Mark *const marks = (Mark *)MARKS, *const marks_too = (Mark *)MARKS_TOO;
    float *const distances = (float *)DISTANCES, *const distances_too = (float *)DISTANCES_TOO;
    for (int32_t i = 0; i < one->node_count; i++) marks[i].is = true, marks[i].is_met = true, marks[i].push = -1;   // (all of them, met or not)
    for (int32_t i = 0; i < other->node_count; i++) marks_too[i].is = true, marks_too[i].is_met = false, marks_too[i].push = 0;

    // each face cut by the planes of the other's
    const int32_t first = one->face_count, second = other->face_count;
    const auto corner = [](const Body &body, int32_t face, int k) -> const Point & { return body.nodes[body.faces[face][k]]->at; };
    for (int32_t i = 0; i < first; i++) {
        const Point &at = corner(*one, i, 0);
        self->put(i, at, corner(*one, i, 1), corner(*one, i, 2));
        plane_across<false>(planes[i], at, corner(*one, i, 1), corner(*one, i, 2));
        made_one_long(planes[i], root(squared<XY_Z>(planes[i].x, planes[i].y, planes[i].z)));
        distances[i] = kept(dot<ZY_X>(planes[i], at));
    }
    for (int32_t j = 0; j < second; j++) {
        const Point &at = corner(*other, j, 0);
        plane_across<true>(planes_too[j], at, corner(*other, j, 1), corner(*other, j, 2));
        made_one_long(planes_too[j], kept(root(squared<XY_Z>(planes_too[j].x, planes_too[j].y, planes_too[j].z))));
        distances_too[j] = kept(dot<XZ_Y>(planes_too[j], at));
        for (int32_t i = 0; i < first; i++) self->cut(i, planes_too[j], distances_too[j]);
    }
    for (int32_t j = 0; j < second; j++) self->put(first + j, corner(*other, j, 0), corner(*other, j, 1), corner(*other, j, 2));
    for (int32_t i = 0; i < first; i++)
        for (int32_t j = 0; j < second; j++) self->cut(first + j, planes[i], distances[i]);

    Pushed pushed;
    for (int32_t i = 0; i < first; i++) pushed.counted<1>(*self, i, planes[i], one->faces[i], marks);
    for (int32_t j = 0; j < second; j++) pushed.counted<-1>(*self, first + j, planes_too[j], other->faces[j], marks_too);
    if (!(pushed.large > 0)) return;
    Vector way = {pushed.way.x, pushed.way.y, 1};
    const Exact length = root(squared<XZ_Y>(pushed.way.x, pushed.way.y, pushed.way.z));
    if (length != 0) {
        const Exact by = 1.0f / length;
        way = {kept(way.x * by), kept(way.y * by), pushed.way.z * by};
    }
    const float half = half_as_deep(*self, way, first + second);
    bool is_any = false;
    for (int32_t i = 0; i < one->node_count; i++) {
        if (!marks[i].is_met) continue;
        const Exact by = (Exact)half * marks[i].push;
        const Vector move = {way.x * by, kept(way.y * by), kept(way.z * by)};
        Node &node = *one->nodes[i];
        const auto moved = [&move](Point &its) { its = {kept(move.x + its.x), kept(move.y + its.y), kept(move.z + its.z)}; };
        moved(node.at), moved(node.was);   // (so it gets no faster)
        is_any = true;
    }
    if (is_any) one->is_moved = true;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa720b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xcc, 0x36, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZO::BodyOffOther", 0xa720b0, first_0xa720b0, (&body_off_other), &g_repeats_zzzzzzzzo);
