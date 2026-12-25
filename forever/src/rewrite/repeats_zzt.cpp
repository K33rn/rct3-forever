// Two of a group of guests brought together at a place, and the water thrown up where a slide ends.
#include "land_heights.h"
#include "slide_edges.h"

namespace {

volatile long g_repeats_zzt;

Exact square(float v) { return (Exact)v * v; }
void now_of(uint8_t *reference, void *object) { forget(reference), refer(reference, of<uint8_t *>(0x805700, object)); }
void now_of_none(uint8_t *reference) { forget(reference), refer(reference, singleton<uint8_t *>(0x805750)); }
// an array of the game's: made bigger by its own function
template <class T> struct Many {
    T *its;
    int32_t room, many;
};

// ---- 0x780070 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spot { Point at; uint32_t unknown; };
struct Group {
    uint8_t unknown[0x44];
    int32_t kind, many;
    uint8_t unknown_two[0x14];
    struct Member { uint32_t functions; void *handle; uint32_t unknown[3]; } *members;
    uint8_t unknown_three[0x80];
    int32_t doing, is_doing;
    uint8_t unknown_four[4];
    Point middle;
    uint8_t unknown_five[4];
    uint8_t path[0x14], one[0x14], other[0x14];
    Many<Spot> spots;
};
static_assert(__builtin_offsetof(Group, members) == 0x60 && __builtin_offsetof(Group, doing) == 0xe4 && __builtin_offsetof(Group, middle) == 0xf0 && __builtin_offsetof(Group, path) == 0x100 && __builtin_offsetof(Group, spots) == 0x13c);
const Point &place_of(const uint8_t *guest) { return *(const Point *)(guest + 0x80); }
// the path between two places, when none is on it yet
void *path_between(const Point &a, const Point &b, Point &middle) {
    const float z = kept((Exact)a.z + b.z);
    middle = {kept(((Exact)a.x + b.x) * 0.5f), kept(((Exact)a.y + b.y) * 0.5f), kept((Exact)z * 0.5f)};
    void *const path = tell<void *>(0x71b370, singleton<void *>(0x40a010), &middle, 0u);
    return path && !of<uint8_t>(0x774520, path) ? path : nullptr;
}
// so far to both sides of the middle, on the way from one to the other
template <bool IS_KEPT> void set_apart(const Point &a, const Point &b, const Point &middle, float far_off, Spot &first, Spot &second) {
    Exact x = (Exact)a.x - b.x;
    const Exact z_off = (Exact)a.z - b.z;
    float y = kept((Exact)a.y - b.y), z = kept(z_off);
    Exact length = root(IS_KEPT ? (x * x + square(z)) + square(y) : (z_off * z + square(y)) + x * x);
    if (length < 9.99999997e-07f) x = 0.707000017f, y = 0, z = 0.707000017f, length = 1.0f;
    const float by = kept(far_off / length);
    x *= by, y = kept((Exact)y * by), z = kept((Exact)z * by);
    first.at = {kept(middle.x + x), kept((Exact)y + middle.y), kept((Exact)z + middle.z)};
    second.at = {kept(middle.x - x), kept((Exact)middle.y - y), kept((Exact)middle.z - z)};
}
bool two_brought(Group *self) {   // the only two of a group, before what they are at is done
    const auto guest = [self](uint32_t which) { return tell<uint8_t *>(0x773710, self, which); };
    if (self->many == 2) now_of(self->one, guest(0)), now_of(self->other, guest(1));
    else now_of_none(self->one), now_of_none(self->other);
    const auto is_any = [](uint8_t *reference) { return field<void *>(field<void *>(reference, 4), 0xc) != nullptr; };
    if (!is_any(self->one) || !is_any(self->other)) return false;
    const Point one = place_of(guest(0)), other = place_of(guest(1));
    Point middle;
    void *const path = path_between(other, one, middle);
    if (!path) return false;
    const bool is_second = self->kind == 2, is_close = is_second && singleton<Exact>(0x475180) < 0.300000012f;
    self->is_doing = 1, self->doing = is_close ? 5 : 2;
    now_of(self->path, path);
    tell(0x774800, self, &middle);
    Spot *const spots = self->spots.its;
    if (is_close) set_apart<true>(one, other, middle, 0.2f, spots[0], spots[1]);
    else set_apart<false>(one, other, middle, is_second ? 0.300000012f : 0.2f, spots[0], spots[1]);
    return true;
}
bool some_brought(Group *self) {   // one of each of two kinds, any of them, the rest told to go to them
    if (self->many > 1 && singleton<Exact>(0x475180) < 0.150000006f && tell<uint8_t>(0x77cc80, self, 0u, 0u)) return true;
    const auto guest = [self](int32_t which) { return (uint8_t *)find_interface((uint8_t *)self->members[which].handle, (const int32_t *)0x130654c); };
    enum { FIRST = 0, SECOND = 2 };
    const auto kind = [](uint8_t *guest) { return guest[0x120]; };
    int32_t firsts = 0, seconds = 0;
    for (int32_t i = 0; i < self->many; i++) {
        const uint8_t its = kind(guest(i));
        if (its == FIRST) firsts++;
        else if (its == SECOND) seconds++;
    }
    if (!firsts || !seconds) return false;
    const auto any_of = [](int32_t many) { return singleton<int32_t>(0x4751e0) % many; };
    int32_t to_first = any_of(firsts), to_second = any_of(seconds), first = -1, second = -1;
    for (int32_t i = 0; i < self->many; i++) {
        uint8_t *const its = guest(i);
        if (kind(its) == FIRST) {
            if (!to_first--) now_of(self->one, its), first = i;
        } else if (kind(its) == SECOND) {
            if (!to_second--) now_of(self->other, its), second = i;
        }
    }
    const Point one = place_of(guest(first)), other = place_of(guest(second));
    Point middle;
    void *const path = path_between(other, one, middle);
    if (!path) return false;
    self->doing = 3, self->is_doing = 1;
    now_of(self->path, path);
    of(0x7745b0, self);
    self->middle = middle;
    Spot *const spots = self->spots.its;
    set_apart<false>(one, other, middle, 0.5f, spots[first], spots[second]);
    for (int32_t i = 0; i < self->many; i++)
        if (i != first && i != second) tell(0x773040, self, i, &self->spots.its[i]);
    return true;
}
uint8_t __fastcall group_brought(Group *self) {
    g_repeats_zzt++;
    if (self->many != self->spots.room) tell(0x417a20, &self->spots, self->many);
    switch (self->kind) {
    case 2: case 3: return two_brought(self);
    case 6: case 7: case 10: return some_brought(self);
    }
    return false;
}

// ---- 0x9344d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct End {
    uint8_t unknown[0x1f0];
    Many<uint32_t> drops;
    Many<Spot> hits;   // where the water thrown up comes down: on something, or in water
    uint32_t unknown_two;
    Many<Spot> waters;
    uint8_t unknown_three[0x14];
    Many<uint8_t[0x14]> slides;
    uint8_t unknown_four[0x18];
    Spot left, right, way;
    Many<Spot> flight;
};
static_assert(__builtin_offsetof(End, waters) == 0x20c && __builtin_offsetof(End, slides) == 0x22c && __builtin_offsetof(End, left) == 0x250 && __builtin_offsetof(End, flight) == 0x280);
struct Slide {
    uint8_t unknown[0x40], kind[0x58], placed[0x1c];
    uint8_t unknown_two[0xdc], is_other_way;
};
static_assert(__builtin_offsetof(Slide, placed) == 0x98 && __builtin_offsetof(Slide, is_other_way) == 0x190);
template <class T> void room_for_one(Many<T> &many, uint32_t bigger, int32_t more) {
    if (many.many >= many.room) tell(bigger, &many, many.many + more);
}
void put(Many<Spot> &many, const Point &at) {
    Spot *const it = &many.its[many.many++];
    it->at = at;
}
// a way made one long, of the sum of its squares; straight on when it had none
Exactly one_long(Exact x, Exact y, float z, Exact squares) {
    const Exact length = root(squares);
    if (length == 0) return {0, 0, 1};
    const float by = kept(1.0f / length);
    return {x * by, y * by, kept((Exact)by * z)};
}
// the way the water flies from the end, a moment at a time, until it comes down
void flown(End *self, Point at, const Point &speed, float &lasting) {
    const float MOMENT = 0.25f;
    const float by_x = kept((Exact)speed.x * MOMENT), by_z = kept((Exact)speed.z * MOMENT);
    float up = speed.y;
    lasting = 0;
    for (int32_t moments = 10; moments >= 0;) {
        const Point before = at;
        up = kept((Exact)up - 2.45000005f);
        at = {kept((Exact)by_x + at.x), kept((Exact)up * MOMENT + at.y), kept((Exact)by_z + at.z)};
        const float x = kept((Exact)at.x - before.x), z = kept((Exact)at.z - before.z);
        const Exact y = (Exact)at.y - before.y, z_off = (Exact)at.z - before.z;
        const Exact length = root(((Exact)x * x + z_off * z_off) + y * y);
        Point way = {0, 0, 1};
        if (length != 0) {
            const Exact by = 1.0f / length;
            way = {kept(by * x), kept(by * y), kept(by * z_off)};
        }
        moments--;
        const float far_off = kept(root(((Exact)x * x + (Exact)z * z) + y * y));
        lasting = kept((Exact)lasting + MOMENT);
        room_for_one(self->flight, 0x417a20, 11);
        put(self->flight, at);
        float away;
        if (tell<uint8_t>(0x900b40, field<void *>(singleton<void *>(0x436770), 0x154), &before, &way, &away) && away < far_off) {
            room_for_one(self->hits, 0x417a20, 8);
            put(self->hits, {kept((Exact)way.x * away + before.x), kept((Exact)away * way.y + before.y), kept((Exact)kept((Exact)away * way.z) + before.z)});
            return;
        }
        void *const land = (void *)land_heights();
        Spot normal;
        uint8_t column, row, side, is_water;
        if (tell<uint8_t>(0x8c5360, land, &before, &way, &away, &normal, &column, &row, &side, 0u) && away < far_off) return;
        tell(0x8bcc90, land, at.x, at.z, &column, &row);
        float height;
        if (tell(0x93dbf0, singleton<void *>(0x436770), (uint32_t)column, (uint32_t)row, &height, &is_water) && is_water && height > at.y) {
            room_for_one(self->waters, 0x417a20, 8);
            put(self->waters, {at.x, height, at.z});
            return;
        }
    }
}
void __thiscall end_splashed(End *self, Slide *slide) {
    g_repeats_zzt++;
    const uint8_t *const all = of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, field<void *>(of<void *>(0x5d4940, of<void *>(0x5bffe0, slide)), 0x6f4)));
    if (!(field<const uint32_t>((void *)all, 0x30) & 0x8000)) return;
    const Edge *const left_edge = field<const Edge *>(ask<void *>(slide->kind, 0x94), 0xd8), *const right_edge = field<const Edge *>(ask<void *>(slide->kind, 0x94), 0xdc);
    const uint8_t *const placed = part<uint8_t, 0x130b5c8>(slide->placed);
    const Point where = field<const Point>((void *)placed, 0x120);
    const Turned turned = turned_as(placed);
    of(0xbc4200, field<void *>(ask<void *>(slide->kind, 0x94), slide->is_other_way ? 0xc : 8));
    bool is_start = slide->is_other_way;
    if (tell<uint8_t>(0x92e910, self, slide)) is_start = !is_start;
    const int32_t inner = is_start ? 1 : left_edge->many - 2, last = is_start ? 0 : inner + 1;

    const auto put_there = [&](const Edge *edge, int32_t which) -> Exactly {
        const Exactly it = turned_by(turned, edge->bits[which].at);
        return {it.x + where.x, (Exact)kept(it.y) + where.y, (Exact)kept(it.z) + where.z};
    };
    const auto rounded = [](const Exactly &it) -> Point { return {kept(it.x), kept(it.y), kept(it.z)}; };
    // a little in from each edge's end, and the middle of the two
    const float INWARD = 0.300000012f;
    const Exactly left_inner = put_there(left_edge, inner), left_last = put_there(left_edge, last);
    const Point left_end = rounded(left_last), right_inner = rounded(put_there(right_edge, inner));
    const Exactly right_last = put_there(right_edge, last);
    const Point right_end = rounded(right_last);
    const Point a = {kept(left_inner.x - left_end.x), kept(left_inner.y - left_end.y), kept((Exact)kept(left_inner.z) - left_end.z)};
    const Exactly a_way = one_long(a.x, a.y, a.z, (square(a.x) + square(a.z)) + square(a.y));
    const Point left = {kept((Exact)kept(a_way.x * INWARD) + left_end.x), kept(a_way.y * INWARD + left_end.y), kept(a_way.z * INWARD + left_end.z)};
    const Exact b_x = (Exact)right_inner.x - right_end.x;
    const float b_y = kept((Exact)right_inner.y - right_end.y), b_z = kept((Exact)right_inner.z - right_end.z);
    const Exactly b_way = one_long(b_x, b_y, b_z, (b_x * b_x + square(b_z)) + square(b_y));
    const Exact right_z = b_way.z * INWARD + right_end.z;
    const Point right = {kept((Exact)kept(b_way.x * INWARD) + right_end.x), kept(b_way.y * INWARD + right_end.y), kept(right_z)};
    const Point middle = {kept(((Exact)right.x + left.x) * 0.5f), kept(((Exact)right.y + left.y) * 0.5f), kept((Exact)kept(right_z + left.z) * 0.5f)};
    const Point ends = {kept((Exact)kept(right_last.x + left_last.x) * 0.5f), kept(((Exact)right_end.y + left_last.y) * 0.5f), kept(((Exact)right_end.z + left_end.z) * 0.5f)};
    // out over the end, and up
    const Exact out_y = (Exact)ends.y - middle.y, out_z = (Exact)ends.z - middle.z;
    const Point out = {kept((Exact)ends.x - middle.x), kept(out_y), kept(out_z)};
    const float lift = kept(root((out_z * out_z + out_y * out_y) + square(out.x)) * 0.2f);
    const float up = kept((Exact)out.y + lift);
    const Exactly way = one_long(out.x, up, out.z, (square(out.z) + square(out.x)) + square(up));
    const Point speed = {kept(way.x * 4.0f), kept(way.y * 4.0f), kept(way.z * 4.0f)};
    self->left.at = left, self->right.at = right, self->way.at = rounded(way);
    if (self->drops.many >= self->drops.room - 1) tell(0x417c20, &self->drops, self->drops.many + 4);
    float lasting;
    flown(self, middle, speed, lasting);

    void *const maker = at<void *>(0x133a380);
    const Exact w = (Exact)left.x - right.x, h = (Exact)left.y - right.y, d = (Exact)left.z - right.z;
    const Exact wide = root((w * w + d * d) + h * h);
    const float big = wide < 1.0f ? 0.200000003f : kept(wide * 0.100000001f), bigger = wide < 1.0f ? 0.400000006f : kept(wide * 0.200000003f);
    const uint32_t PICTURE = 0x71c9f2ca;
    const auto drop = [&](uint32_t made, const Point &from, const Point &to) {
        self->drops.its[self->drops.many] = made;
        tell(0x94de10, maker, self->drops.its[self->drops.many], &from, &to);
        self->drops.many++;
    };
    drop(tell(0x950e10, maker, 5u, 0.1f, lasting, big, 1.0f, 0.1f, 0u, 4.0f, 0u, &speed, 0.1f, 1.5f, 0u, 0u, PICTURE, 0u, 0u), left, right);
    const uint32_t mist = tell(0x950e10, maker, 10u, 0.1f, lasting, bigger, 0.5f, 0.1f, 0u, 2.0f, 0u, &speed, 0.2f, 1.5f, 0u, 0.1f, PICTURE, 0u, 1u);
    const float across_y = kept((Exact)right.y - left.y), across_z = kept((Exact)right.z - left.z);
    const Exact in_x = ((Exact)right.x - left.x) * 0.25f, in_y = (Exact)across_y * 0.25f, in_z = (Exact)across_z * 0.25f;
    const Point near_right = {kept((Exact)right.x - kept(in_x)), kept(right.y - in_y), kept(right.z - in_z)};
    const Point near_left = {kept((Exact)kept(in_x) + left.x), kept(in_y + left.y), kept((Exact)kept(in_z) + left.z)};
    drop(mist, near_left, near_right);
    room_for_one(self->slides, 0x5501e0, 2);
    now_of(self->slides.its[self->slides.many++], slide);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x780070[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZT::GroupBrought", 0x780070, first_0x780070, (&group_brought), &g_repeats_zzt);
static const uint8_t first_0x9344d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZT::EndSplashed", 0x9344d0, first_0x9344d0, (&end_splashed), &g_repeats_zzt);
