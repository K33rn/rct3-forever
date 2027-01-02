// The sun's rays as they go down through a pool's water (tested by tools/equiv/tests/repeats_zzzzzzzzza.inc).
#include "squares_shown.h"
#include "references.h"

namespace {

volatile long g_repeats_zzzzzzzzza;

// ---- 0x8fb360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Ray { float x, z, when; };   // it comes and goes, each in its time
struct RayKind {   // they fill a box, again and again across and along
    float box_x, box_z;
    uint8_t is_about_what_is_seen;   // (where the one who looks sees the surface along the sun's way, not above)
    uint8_t has_light_on_top;
    uint8_t unknown[2];
    float length, width, middle, strong, strong_above;
    const Ray *all;
    int32_t count;
};
static_assert(sizeof(RayKind) == 0x28 && __builtin_offsetof(RayKind, all) == 0x20);
struct Rays {
    float time, lasts;
    const RayKind *kinds;
    int32_t kind_count, corner_count, number_count;
    uint32_t picture, square[4];   // left, top, right, bottom
};
struct Seen { Point from, way; };
struct Vec { Exact x, y, z; };
Exact dot(const Vec &a, const Point &b) { return summed<210>(a.x * b.x, a.y * b.y, a.z * b.z); }
// The sun's way bent as it goes into the water.
Point way_in_water(const Point &sun) {
    const Exact upright = ((Exact)sun.z + sun.x) * 0.0f + sun.y, aside = upright * 0.0f;
    const Vec level = {kept((Exact)sun.x - kept(aside)), kept((Exact)sun.y - kept(upright)), sun.z - aside};
    const Exact bent = dot(level, sun) * 0.751879692f, down = root(1.0f - bent * bent);
    const float none = kept(down * 0.0f);
    const Point way = {kept((Exact)kept(level.x * bent) - none), kept((Exact)kept(level.y * bent) - kept(down)), 0};
    const Exact z = level.z * bent - none, length = root(squared<210>(way.x, way.y, z));
    if (length == 0) return {way.x, way.y, 1};
    const Exact by = 1.0f / length;
    return {kept(way.x * by), kept(way.y * by), kept(z * by)};
}
struct Colour {
    float red, green, blue;
    Colour by(Exact v) const { return {kept(red * v), kept(green * v), kept(blue * v)}; }
    uint32_t bytes(Exact v) const { return colour_bytes(0xff, red * v, green * v, blue * v); }
};
Colour mixed(const Colour &a, const Colour &b, float part) {
    const Exact rest = 1.0f - (Exact)part;
    return {kept(a.red * rest + (Exact)b.red * part), kept(a.green * rest + (Exact)b.green * part), kept(a.blue * rest + (Exact)b.blue * part)};
}
Exact not_below_none(Exact v) { return v < 0 ? 0 : v; }
Exact at_most(Exact v, float most) { return v > most ? most : v; }
struct RaysDrawn {
    const uint32_t *square;
    uint32_t halfway_down;
    const Seen *seen;
    Point way, about;   // (the sun's way in the water, and where the one who looks sees the surface along it)
    float surface, nearness, now;

    static SquareCorner corner(Exact x, Exact y, Exact z, uint32_t colour, uint32_t u, uint32_t v) { return {kept(x), kept(y), kept(z), colour, u, v}; }
    // which way one goes: those about what is seen are spread from it
    Exact spread(Point &its, Exact shows, float x, Exact z) const {
        const Vec off = {(Exact)x - about.x, (Exact)surface - about.y, z - about.z};
        const Exact along = summed<210>(off.x * way.x, off.y * way.y, off.z * way.z);
        const Vec aside = {kept(off.x - way.x * along), off.y - kept(way.y * along), (Exact)kept(off.z) - kept(way.z * along)};
        const Exact by = 1.0f / root(squared<210>(aside.x, aside.y, aside.z)), much = at_most((Exact)kept(by) * nearness, 0.5f);
        its = {kept((Exact)kept(kept(aside.x * by) * much) + way.x), kept((Exact)kept(kept(aside.y * by) * much) + way.y), 0};
        const Exact deep = aside.z * by * much + way.z, length = root(squared<210>(its.x, its.y, deep));
        if (length == 0) its.z = 1;
        else {
            const Exact one = 1.0f / length;
            its = {kept(its.x * one), kept(its.y * one), kept(deep * one)};
        }
        return (much + much) * shows;
    }
    SquareCorner *ray(SquareCorner *to, const RayKind &kind, const Ray &one, const Point &least, const Point &most, const Point &from, float width, const Colour &high, const Colour &mid, const Colour &low) const {
        const float x = kept(back_in(kept((Exact)from.x + one.x), least.x, most.x));
        const Exact z = back_in((Exact)from.z + one.z, least.z, most.z), since = __builtin_fabsl((Exact)one.when - now);
        Exact shows = since > 0.5f ? (since - 0.5f) * 2 : 1.0f - since * 2;
        Point its = way;
        if (kind.is_about_what_is_seen) shows = spread(its, shows, x, z);
        else {
            const Exact over = (Exact)x - seen->from.x, along = z - seen->from.z, away = root(along * along + over * over);
            if (away < 20.0f) shows = away * shows * 0.0500000007f;
        }
        const Colour top = high.by(shows);
        const uint32_t colours[3] = {top.bytes(1), mid.bytes(shows), low.bytes(shows)};
        // as wide as it can be seen, whichever way one looks
        const Point &look = seen->way;
        Vec side = {(Exact)its.z * look.y - (Exact)its.y * look.z, (Exact)look.z * its.x - (Exact)its.z * look.x, (Exact)its.y * look.x - (Exact)look.y * its.x};
        const Exact length = root(squared<201>(side.x, side.y, side.z));
        if (length == 0) side.z = 1;
        else {
            const Exact by = 1.0f / length;
            side = {side.x * by, side.y * by, kept(side.z * by)};
        }
        Point wide = {kept(side.x * width), kept(side.y * width), kept(side.z * width)};
        const Point deep = {kept((Exact)its.x * kind.length), kept((Exact)its.y * kind.length), kept((Exact)its.z * kind.length)};
        const Point middle = {kept((Exact)deep.x * kind.middle), kept((Exact)deep.y * kind.middle), kept((Exact)deep.z * kind.middle)};
        const Exact left_x = (Exact)x - wide.x, right_x = (Exact)wide.x + x;
        const float left_y = kept((Exact)surface - wide.y), left_z = kept(z - wide.z), right_y = kept((Exact)wide.y + surface), right_z = kept(wide.z + z);
        const uint32_t left = square[0], top_edge = square[1], right = square[2], bottom = square[3];
        to[0] = corner(left_x, left_y, left_z, colours[0], left, top_edge);
        to[1] = corner(right_x, right_y, right_z, colours[0], right, top_edge);
        to[2] = corner(left_x + middle.x, (Exact)left_y + middle.y, (Exact)left_z + middle.z, colours[1], left, halfway_down);
        to[3] = corner(right_x + middle.x, (Exact)right_y + middle.y, (Exact)right_z + middle.z, colours[1], right, halfway_down);
        to[4] = corner(left_x + deep.x, (Exact)left_y + deep.y, (Exact)left_z + deep.z, colours[2], left, bottom);
        to[5] = corner(right_x + deep.x, (Exact)right_y + deep.y, (Exact)right_z + deep.z, colours[2], right, bottom);
        to += 6;
        return kind.has_light_on_top ? light_on_top(to, {x, surface, 0}, z, its, wide, width, top) : to;
    }
    // where it comes in, a little way down it
    SquareCorner *light_on_top(SquareCorner *to, const Point &place, Exact z, const Point &its, const Point &wide, float width, const Colour &top) const {
        const Point &look = seen->way;
        const Point at = {kept((Exact)its.x * 0.600000024f + place.x), kept((Exact)its.y * 0.600000024f + place.y), kept(kept((Exact)its.z * 0.600000024f) + z)};
        Vec up = {(Exact)wide.y * look.z - (Exact)wide.z * look.y, kept((Exact)wide.z * look.x - (Exact)look.z * wide.x), (Exact)look.y * wide.x - (Exact)wide.y * look.x};
        const Exact length = root(squared<210>(up.x, up.y, up.z));
        if (length == 0) up = {kept(up.x), up.y, 1};
        else {
            const Exact by = 1.0f / length;
            up = {kept(up.x * by), kept(up.y * by), up.z * by};
        }
        const Exact high = (Exact)width + width;
        up = {kept(up.x * high), kept(up.y * high), up.z * high};
        const Point over = {kept((Exact)wide.x + wide.x), kept((Exact)wide.y + wide.y), kept((Exact)wide.z + wide.z)};
        const uint32_t colour = Colour{kept(at_most(top.red, 1)), kept(at_most(top.green, 1)), kept(at_most(top.blue, 1))}.bytes(1);
        const Exact left_x = (Exact)at.x - over.x, left_z = (Exact)at.z - over.z, right_x = (Exact)over.x + at.x;
        const float left_y = kept((Exact)at.y - over.y), right_y = kept((Exact)over.y + at.y), right_z = kept((Exact)over.z + at.z);
        to[0] = corner((Exact)kept(left_x) - up.x, (Exact)left_y - up.y, left_z - up.z, colour, square[0], square[1]);
        to[1] = corner(right_x - up.x, (Exact)right_y - up.y, (Exact)right_z - up.z, colour, square[2], square[1]);
        to[2] = corner((Exact)kept(left_x) + up.x, (Exact)left_y + up.y, (Exact)kept(left_z) + up.z, colour, square[0], square[3]);
        to[3] = corner((Exact)kept(right_x) + up.x, (Exact)right_y + up.y, (Exact)right_z + up.z, colour, square[2], square[3]);
        return to + 4;
    }
};
SquareCorner *kind_drawn(SquareCorner *to, const Rays &self, const RayKind &kind, const Seen &seen, float surface, float now) {
    enum : uint32_t { WEATHER = 0x1103b6c, SUN = 0x140, SUN_STRONG = 0x18c };
    RaysDrawn drawn;
    float sun[4];
    tell(0x4261f0, at<void *>(WEATHER), sun);
    drawn.way = way_in_water({sun[0], sun[1], sun[2]});
    const Point &way = drawn.way, &eye = seen.from;
    const Exact depth = (Exact)surface - eye.y, along = depth / way.y;
    drawn.about = {kept(way.x * along + eye.x), kept(way.y * along + eye.y), kept((Exact)kept(way.z * along) + eye.z)};
    drawn.nearness = kept(along * -0.100000001f);
    const Point &about = kind.is_about_what_is_seen ? drawn.about : eye;
    const Exact half_x = (Exact)kind.box_x * 0.5f, half_z = (Exact)kind.box_z * 0.5f;
    const Point least = {kept(about.x - half_x), 0, kept(about.z - half_z)}, most = {kept(about.x + half_x), 0, kept(about.z + half_z)};
    const Point from = {box_at(about.x, kind.box_x), 0, box_at(about.z, kind.box_z)};
    uint32_t square[4];
    for (int i = 0; i < 4; i++) square[i] = self.square[i];
    drawn.square = square, drawn.surface = surface, drawn.now = now, drawn.seen = &seen;
    *(float *)&drawn.halfway_down = kept(((Exact) * (const float *)&square[3] + *(const float *)&square[1]) * 0.5f);
    // less of it the deeper the one who looks is
    enum : int32_t { DEEP = 15 };
    const float deep = kept(depth), near_top = kept(not_below_none(1.0f - deep * (Exact)0.0250000004f));
    const float near_deep = kept(not_below_none(1.0f - not_below_none((Exact)kept((Exact)surface - (float)DEEP) - eye.y) * 0.0199999996f));
    const uint8_t *const weather = at<const uint8_t *>(WEATHER);
    const float strong = kept((Exact) * (const float *)(weather + SUN_STRONG) * kind.strong);
    uint32_t its[4];
    for (int i = 0; i < 4; i++) its[i] = ((const uint32_t *)(weather + SUN))[i];
    Colour shown[2];
    const Colour light = tell<const Colour *>(0x9fbd30, called<void *>(0x425920), shown, its)->by(strong);
    const Colour high = light.by((Exact)near_top * kind.strong_above), low = light.by(near_deep), mid = mixed(high, low, kind.middle);
    float width = kind.width;
    if (kind.is_about_what_is_seen) width = kept(at_most((Exact)deep * 0.111111112f, 1) * width);
    for (const Ray *one = kind.all; one < kind.all + kind.count; one++) to = drawn.ray(to, kind, *one, least, most, from, width, high, mid, low);
    return to;
}
void __fastcall rays_drawn(const Rays *self, uint32_t, uint32_t which, const uint8_t *camera) {
    g_repeats_zzzzzzzzza++;
    enum : uint32_t { LOOKS = 0x140, FROM = 0x160 };
    const float *const pool = tell<const float *>(0x949210, called<void *>(0x436770), which);
    if (!pool) return;
    const float surface = pool[1], now = kept((Exact)self->time / self->lasts);
    const int32_t number_count = self->number_count;
    void *const corners = card_vertices(self->corner_count, SquareCorner::KIND);
    SquareCorner *const memory = card_opened<SquareCorner>(corners, self->corner_count);
    if (memory) {
        SquareCorner *to = memory;
        for (int32_t i = 0; i < self->kind_count; i++) {
            const Seen seen = {*(const Point *)(camera + FROM), *(const Point *)(camera + LOOKS)};
            to = kind_drawn(to, *self, self->kinds[i], seen, surface, now);
        }
        card_closed(corners);
    }
    void *const numbers = card_numbers(number_count);
    if (uint16_t *to = card_opened<uint16_t>(numbers, number_count)) {
        int32_t first = 0;
        for (const RayKind *kind = self->kinds; kind < self->kinds + self->kind_count; kind++)
            for (int32_t i = 0; i < kind->count; i++) {
                to = square_numbers(square_numbers(to, first), first + 2), first += 6;
                if (kind->has_light_on_top) to = square_numbers(to, first), first += 4;
            }
        card_closed(numbers);
        if (memory) plainly_pictured(self->picture), squares_drawn(corners, numbers);
    }
    card_dropped(corners), card_dropped(numbers);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8fb360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x03, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZZZA::RaysDrawn", 0x8fb360, first_0x8fb360, (&rays_drawn), &g_repeats_zzzzzzzzza);
