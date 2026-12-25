// Where a line meets the water of a square, light bent through a wavy pane, specks thrown out along a way, and how a thing stands by the markers on it.
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zze;

struct Point { float x, y, z; };
Exact unit() { return ((Exact(__cdecl *)())0x475180)(); }   // by chance, from 0 to 1

// ---- 0x941090: the water of half a square, cut to where it is above the ground: does a line meet it, and how far off ------------------------------------
struct Ground {
    struct Square { float heights[4], unknown[2]; };
    uint8_t unknown[4], wide, high, unknown_two[6];
    float from[2], size[2], squares_by[2];
    const Square *squares;

    static const Ground &it() {
        uint8_t *const all = singleton<uint8_t *>(0x40a090);
        if (!(all[0x2c] & 1)) of(0x800860, all);
        return *field<const Ground *>(all, 0x54);
    }
    Exact x(Exact at) const { return at * size[0] + from[0]; }
    Exact z(Exact at) const { return at * size[1] + from[1]; }
};
struct WaterHalf {
    uint32_t unknown;
    uint8_t *water;
    uint32_t unknown_two[3];
    int32_t shape;   // which of its corners the water covers
};
struct WaterSquares {
    uint8_t unknown[0x58], wide, unknown_two[3];
    const WaterHalf *halves;
};
static_assert(sizeof(WaterHalf) == 0x18 && __builtin_offsetof(WaterSquares, halves) == 0x5c);
struct Place {
    uint8_t column, row, is_far, unknown;
};
// where a side of the half is cut, or one of its corners: the one at right angles, the next along x, the next along z
enum Spot : uint8_t { ON_X, ON_Z, ON_SLANT, OWN, ALONG_X, ALONG_Z };
struct Piece { Spot one, base, other; };
struct Shape { uint8_t pieces; Piece all[2]; };
constexpr Shape NEAR_SHAPES[7] = {
    {1, {{ON_Z, OWN, ON_X}}}, {1, {{ON_SLANT, ON_X, ALONG_X}}}, {2, {{ON_Z, OWN, ON_SLANT}, {ON_SLANT, OWN, ALONG_X}}}, {1, {{ALONG_Z, ON_Z, ON_SLANT}}},
    {2, {{ON_SLANT, OWN, ON_X}, {ALONG_Z, OWN, ON_SLANT}}}, {2, {{ALONG_Z, ON_Z, ON_X}, {ALONG_Z, ON_X, ALONG_X}}}, {1, {{ALONG_Z, OWN, ALONG_X}}}};
constexpr Shape FAR_SHAPES[7] = {
    {1, {{OWN, ON_X, ON_Z}}}, {1, {{ON_X, ALONG_Z, ON_SLANT}}}, {2, {{ON_Z, OWN, ON_SLANT}, {OWN, ALONG_Z, ON_SLANT}}}, {1, {{ON_Z, ON_SLANT, ALONG_X}}},
    {2, {{ON_SLANT, OWN, ON_X}, {ALONG_X, OWN, ON_SLANT}}}, {2, {{ON_X, ALONG_Z, ON_Z}, {ON_Z, ALONG_Z, ALONG_X}}}, {1, {{ALONG_X, OWN, ALONG_Z}}}};
struct HalfCut {
    const Ground &ground;
    const float *heights;
    float level;
    int32_t column, row;
    bool is_far;

    struct Seen { float x; Exact z; };
    Seen spot(Spot at) const {
        const auto up_to = [&](int a, int b) { return ((Exact)level - heights[a]) / ((Exact)heights[b] - heights[a]); };
        const Exact column = this->column + is_far, row = this->row + is_far;
        const auto where = [&](Exact x, Exact z) { return Seen{kept(ground.x(x)), ground.z(z)}; };
        switch (at) {
        case ON_X: return is_far ? where(column - up_to(3, 2), row) : where(up_to(0, 1) + column, row);
        case ON_Z: return is_far ? where(column, row - up_to(3, 1)) : where(column, up_to(0, 2) + row);
        case ON_SLANT: {
            const Exact by = up_to(1, 2);
            return where((Exact)(this->column + 1) - by, by + this->row);
        }
        case OWN: return where(column, row);
        case ALONG_X: return where(this->column + 1, this->row);
        default: return where(this->column, this->row + 1);
        }
    }
    bool is_met(const Piece &piece, bool is_first, const Point *from, const Point *way, float *how_far) const {
        const Seen one = spot(piece.one), base = spot(piece.base), other = spot(piece.other);
        // a corner's place is not rounded when the first piece uses it, but for one that lies level with the base
        const bool is_one_exact = is_first && piece.one >= OWN, is_other_exact = is_first && piece.other >= OWN && !is_one_exact;
        const Point corner = {base.x, level, kept(base.z)};
        const auto side = [&](const Seen &to, bool is_exact) {
            return Point{kept((Exact)to.x - corner.x), kept((Exact)level - corner.y), kept((is_exact ? to.z : (Exact)kept(to.z)) - corner.z)};
        };
        const Point a = side(one, is_one_exact), b = side(other, is_other_exact);
        const void *const stacked[2] = {&a, how_far};
        uint32_t met = (uint32_t)from, two = (uint32_t)&b, edx = (uint32_t)stacked;
        __asm__ volatile("pushl 4(%%edx)\n\tpushl (%%edx)\n\tmovl $0x93d140, %%edx\n\tcalll *%%edx" : "+a"(met), "+c"(two), "+d"(edx) : "D"(&corner), "S"(way) : "memory", "cc");
        return met & 0xff;
    }
};
uint8_t *__fastcall water_met(const WaterSquares *self, uint32_t, const Point *from, const Point *way, float *how_far, Place place) {
    g_repeats_zze++;
    const WaterHalf &half = self->halves[(self->wide * place.row + place.column) * 2 + place.is_far];
    if (!half.water) return nullptr;
    const Ground &ground = Ground::it();
    const HalfCut cut = {ground, ground.squares[ground.wide * place.row + place.column].heights, field<float>(half.water, 0x30), place.column, place.row, place.is_far != 0};
    const Shape &shape = (place.is_far ? FAR_SHAPES : NEAR_SHAPES)[half.shape - 1];
    uint8_t *found = cut.is_met(shape.all[0], true, from, way, how_far) ? half.water : nullptr;
    float too;
    if (shape.pieces == 2 && cut.is_met(shape.all[1], false, from, way, &too) && (!found || too < *how_far)) *how_far = too, found = half.water;
    return found;
}

// ---- 0x9619f0: a picture of how light goes through a pane: each dot the mean of many lines sent through it, bent in and out ----------------------------------
// makes p one long; its x is given back as it was before it was rounded
Exact made_one_long(Point &p, Exact x, Exact y, Exact z) {
    const Exact length = root((x * x + z * z) + y * y);
    if (length == 0) {
        p = {kept(x), kept(y), 1};
        return x;
    }
    const Exact by = 1.0f / length;
    p = {kept(x * by), kept(y * by), kept(z * by)};
    return x * by;
}
struct Line {
    Point at, way = {0, 0, 1};
    int32_t turns = 0;

    // through what is in its way, by chance a little off
    void sent(void *through, float rough, float bends) {
        bool is_outside = true;
        for (; turns < 3; turns++, is_outside = !is_outside) {
            float distance = 1e10f;
            Point face;
            if (!(tell(0x960e90, through, &at, &way, &distance, &face) & 0xff)) return;
            made_one_long(face, face.x, face.y, face.z);
            const Point next = {kept((Exact)way.x * distance + at.x), kept((Exact)way.y * distance + at.y), kept((Exact)kept((Exact)way.z * distance) + at.z)};
            const auto shaken = [&](float v) { return (unit() - 0.5f) * rough + v; };
            face.x = kept(shaken(face.x)), face.y = kept(shaken(face.y));
            made_one_long(face, face.x, face.y, shaken(face.z));
            bent(face, is_outside ? bends : kept(1.0f / (Exact)bends));
            at = next;
        }
    }
    void bent(const Point &face, float bends) {
        const Exact along = ((Exact)way.x * face.x + (Exact)face.z * way.z) + (Exact)face.y * way.y;
        Point side;
        const Exact side_x = made_one_long(side, (Exact)way.x - kept(face.x * along), kept((Exact)way.y - kept(face.y * along)), (Exact)way.z - kept(face.z * along));
        const Exact slant = ((way.x * side_x + (Exact)side.z * way.z) + (Exact)side.y * way.y) / bends;
        if (slant < 1) {
            const float by = kept(slant);
            Exact straight = root(1.0f - (Exact)by * by);
            if (kept(along) < 0) straight = straight * -1.0f;
            way = {kept(side_x * by + kept(face.x * straight)), kept((Exact)kept((Exact)side.y * by) + kept(face.y * straight)), kept((Exact)kept((Exact)side.z * by) + kept(face.z * straight))};
        } else {   // it stays inside
            way = {kept(side_x + kept((Exact)face.x * 0.0f)), kept((Exact)side.y + kept((Exact)face.y * 0.0f)), kept((Exact)side.z + kept((Exact)face.z * 0.0f))};
        }
        made_one_long(way, way.x, way.y, way.z);
    }
};
void __fastcall light_bent(void *self, uint32_t *to, int32_t wide, int32_t parts, int32_t left, int32_t right, int32_t top, int32_t bottom, float rough, float bends) {
    g_repeats_zze++;
    const float share = kept(1.0f / (Exact)(parts * parts)), all_x = (float)((right - left) * parts), all_y = (float)((bottom - top) * parts);
    for (int32_t row = top; row < bottom; row++) {
        for (int32_t column = left; column < right; column++) {
            float sums[4] = {};
            for (int32_t j = 0; j < parts; j++) {
                const float y = kept(((Exact)((row - top) * parts + j) + 0.5f) / all_y);
                for (int32_t i = 0; i < parts; i++) {
                    const float x = kept(((Exact)((column - left) * parts + i) + 0.5f) / all_x);
                    Line line = {{x, y, 0}};
                    line.sent(self, rough, bends);
                    if (line.turns < 2) continue;   // it did not go through
                    Exact off = 1;
                    if (line.way.z > 0) {   // how far from where it would have gone, at a wall behind
                        const Exact by = (1.5f - (Exact)line.at.z) / line.way.z;
                        const float off_x = kept((line.way.x * by + line.at.x) - x);
                        const Exact off_y = ((Exact)kept(line.way.y * by) + line.at.y) - y;
                        off = root(off_y * off_y + (Exact)off_x * off_x);
                        if (off > 1) off = 1;
                    }
                    for (int k = 0; k < 3; k++) sums[k] = kept((Exact)sums[k] + 1.0f);
                    sums[3] = kept((Exact)sums[3] + kept(off));
                }
            }
            const auto part = [&](Exact v) {
                if (v > 1) v = 1;
                else if (v < 0) v = 0;
                return (uint32_t)whole(v * 255.0f);
            };
            uint32_t made = part((Exact)sums[3] * share);
            for (int k = 0; k < 3; k++) made = made << 8 | part(kept((Exact)sums[k] * share));
            to[wide * row + column] = made;
        }
    }
}

// ---- 0x9cbdf0: the specks thrown out between two moments, each from its own place on the way, turned and pushed by chance -----------------------------------
struct Moment {
    float when;
    uint32_t unknown[3];
    float at[4], speed[4], rows[3][4];
    uint8_t unknown_two[0x20];
    uint32_t passed_on;
};
static_assert(__builtin_offsetof(Moment, passed_on) == 0x80);
struct Thrower {
    uint8_t unknown[0x58];
    float from, to, uneven;
    uint8_t unknown_two[8];
    float off_all_round, off_level, push, push_all_round, push_level, carried;
    uint32_t is_turned_with;
    float turned[3], turning[3];
    void *specks;
    uint32_t unknown_three;
    float lasts;
    uint8_t unknown_four[0x10];
    int32_t many;
    float apart;

    // how many have been thrown by then
    int32_t by_then(float when) const { return whole(kept(below(kept((((Exact)when - from) / lasts) * many)))) + 1; }
};
static_assert(__builtin_offsetof(Thrower, off_all_round) == 0x6c && __builtin_offsetof(Thrower, is_turned_with) == 0x84 && __builtin_offsetof(Thrower, specks) == 0xa0 && __builtin_offsetof(Thrower, lasts) == 0xa8 &&
              __builtin_offsetof(Thrower, many) == 0xbc);
struct Rows {
    float rows[3][4];

    void squared(const float *ahead, const float *up) { tell(0xbedac0, this, ahead, up); }
};
Exact off_middle() { return unit() - 0.5f; }
struct Speck {
    float at[3], speed[3];
    Rows rows;

    void between(const Moment &a, const Moment &b, float by) {
        const float rest = kept(1.0f - (Exact)by);
        const auto mixed = [&](const float *one, const float *two, float *to) {
            to[0] = kept((Exact)two[0] * by + kept((Exact)one[0] * rest));
            to[1] = kept((Exact)two[1] * by + (Exact)one[1] * rest);
            to[2] = kept((Exact)kept((Exact)two[2] * by) + (Exact)one[2] * rest);
        };
        mixed(a.at, b.at, at), mixed(a.speed, b.speed, speed);
    }
    void turned_between(const Moment &a, const Moment &b, float by) {
        const float rest = kept(1.0f - (Exact)by);
        Rows mixed;
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                mixed.rows[r][c] = kept((Exact)kept((Exact)b.rows[r][c] * by) + kept((Exact)a.rows[r][c] * rest));   // (the first row is made anew from the others)
        mixed.squared(mixed.rows[2], mixed.rows[1]);
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++) rows.rows[r][c] = mixed.rows[r][c];
    }
    void set_off(float all_round, float level) {
        if (all_round > 0) {
            float a, b, c;
            do a = kept(off_middle()), b = kept(off_middle()), c = kept(off_middle());
            while (((Exact)b * b + (Exact)a * a) + (Exact)c * c > 0.25f);
            at[0] = kept((Exact)c * all_round + at[0]);
            at[1] = kept((Exact)kept((Exact)b * all_round) + at[1]);
            at[2] = kept((Exact)kept((Exact)a * all_round) + at[2]);
        }
        if (level > 0) {
            float a, b;
            do a = kept(off_middle()), b = kept(off_middle());
            while ((Exact)a * a + (Exact)b * b > 0.25f);
            const Exact one = (Exact)a * level, two = (Exact)b * level;
            const float(&x)[4] = rows.rows[0], (&z)[4] = rows.rows[2];
            at[0] = kept(z[0] * two + (x[0] * one + at[0]));
            at[1] = kept(kept(z[1] * two) + ((Exact)kept(x[1] * one) + at[1]));
            at[2] = kept((Exact)kept(z[2] * two) + kept((Exact)kept(x[2] * one) + at[2]));
        }
    }
    void pushed(const Thrower &by) {
        const float(&x)[4] = rows.rows[0], (&y)[4] = rows.rows[1], (&z)[4] = rows.rows[2];
        for (int k = 0; k < 3; k++) {
            const Exact on = (Exact)y[k] * by.push;
            speed[k] = kept((Exact)kept((Exact)speed[k] * by.carried) + (k ? (Exact)kept(on) : on));
        }
        const auto as_long_as = [](float want, Exact length) { return kept(want / length); };
        {
            const float a = kept(off_middle()), b = kept(off_middle());
            const Exact c = off_middle(), length = root((c * c + (Exact)b * b) + (Exact)a * a);
            Exact off[3] = {by.push_all_round, 0, 0};
            if (length > 0) {
                const float to = as_long_as(by.push_all_round, length);
                off[0] = c * to, off[1] = (Exact)to * b, off[2] = kept((Exact)to * a);
            }
            for (int k = 0; k < 3; k++) speed[k] = kept(off[k] + speed[k]);
        }
        const float a = kept(off_middle());
        const Exact b = off_middle(), length = root((Exact)a * a + b * b);
        Exact along = by.push_level, across = 0;
        if (length > 0) {
            const float to = as_long_as(by.push_level, length);
            along = b * to, across = (Exact)to * a;
        }
        for (int k = 0; k < 3; k++) {
            const Exact one = along * x[k], two = z[k] * across;
            speed[k] = kept((k == 2 ? (Exact)kept(one) : one) + speed[k]);
            speed[k] = kept((k == 2 ? two : (Exact)kept(two)) + speed[k]);
        }
    }
};
void __fastcall specks_thrown(const Thrower *self, uint32_t, const Moment *a, const Moment *b, float speed) {
    g_repeats_zze++;
    if (!(a->when < self->to) || !(b->when >= self->from)) return;
    float when = self->from;
    int32_t first = 0, last = self->many;
    if (self->many > 0 && a->when > self->from) first = self->by_then(a->when), when = kept((Exact)first * self->apart + when);
    if (self->many > 0 && b->when < self->to) last = self->by_then(b->when);
    for (int32_t left = last - first; left > 0; left--, when = kept((Exact)when + self->apart)) {
        float by = kept(((Exact)when - a->when) / ((Exact)b->when - a->when));
        by = kept(off_middle() * self->uneven + by);
        Speck speck = {{}, {}, {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}}};
        speck.between(*a, *b, by);
        if (self->is_turned_with) speck.turned_between(*a, *b, by);
        static const uint32_t TURNS[2][3] = {{0xbedee0, 0xbedf70, 0xbee000}, {0xbedd30, 0xbeddc0, 0xbede50}};   // about the park's ways; about its own
        for (int k = 0; k < 3; k++) tell(TURNS[self->is_turned_with != 0][k], &speck.rows, kept(((Exact)when * self->turning[k]) * speed + self->turned[k]));
        speck.set_off(self->off_all_round, self->off_level);
        speck.pushed(*self);
        tell(0x9c7340, self->specks, speck.at, speck.speed, &speck.rows, 0u, a->passed_on);
    }
}

// ---- 0xa6ca10: how a thing stands, found from the markers on it: as Placing::ByMarkers (0xa6d7b0), where they are now rather than between two ticks -----------
struct Vector { Exact x, y, z; };
struct Marker {
    float unknown[4];
    Point at;
};
struct Marked {
    enum Kind : uint32_t { BOX = 1, THREE_WHEELS, LONG, FOUR_WHEELS, LONG_TOO };
    uint32_t kind, unknown[2];
    const Marker *const *markers;

    const Point &at(int k) const { return markers[k]->at; }
};
Vector less(const Point &a, const Point &b) { return {(Exact)a.x - b.x, (Exact)a.y - b.y, (Exact)a.z - b.z}; }
Vector across(const Vector &a, const Vector &b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
Vector one_long(const Vector &v, Exact squared) {
    const Exact length = root(squared);
    if (length == 0) return {v.x, v.y, 1};
    const Exact by = 1.0f / length;
    return {v.x * by, v.y * by, kept(v.z * by)};
}
Exact squared_back(const Vector &v) { return (v.z * v.z + v.y * v.y) + v.x * v.x; }
Point rounded(const Vector &v) { return {kept(v.x), kept(v.y), kept(v.z)}; }
Vector exactly(const Point &p) { return {p.x, p.y, p.z}; }
Vector mean_of_four(const Point &a, const Point &b, const Point &c, const Point &d) {
    const Exact x = (Exact)kept(((Exact)a.x + b.x) + c.x) + d.x, y = (((Exact)a.y + b.y) + c.y) + d.y, z = ((Exact)kept((Exact)a.z + b.z) + c.z) + d.z;
    return {kept(x) * (Exact)0.25f, kept(y) * (Exact)0.25f, z * 0.25f};
}
struct Stands {
    Vector right, up, ahead, at;

    Stands(const Vector &side, const Vector &ahead, const Vector &at) : ahead(ahead), at(at) {
        Vector high = across(ahead, side);
        high.y = ahead.z * side.x - ahead.x * kept(side.z);   // (only here is it rounded)
        up = one_long(high, squared_back(high)), right = across(up, ahead);
    }
    Stands(const Vector &right, const Vector &up, const Vector &ahead, const Vector &at) : right(right), up(up), ahead(ahead), at(at) {}
    void put(Matrix4 &to) const {
        const Vector *const rows[4] = {&right, &up, &ahead, &at};
        for (int r = 0; r < 4; r++) {
            const Point its = rounded(*rows[r]);
            to.m[r][0] = its.x, to.m[r][1] = its.y, to.m[r][2] = its.z, to.m[r][3] = r == 3;
        }
    }
};
Stands on_four_wheels(const Marked &on) {
    const Vector ahead = less(on.at(1), on.at(3)), sum = {(Exact)on.at(1).x + on.at(3).x, kept((Exact)on.at(3).y + on.at(1).y), kept((Exact)on.at(3).z + on.at(1).z)};
    return {exactly(rounded(less(on.at(0), on.at(2)))), one_long(ahead, squared_back(ahead)), {sum.x * 0.5f, sum.y * 0.5f, sum.z * 0.5f}};
}
Stands by_box(const Marked &on) {
    const Point behind = rounded(mean_of_four(on.at(0), on.at(1), on.at(2), on.at(3))), front = rounded(mean_of_four(on.at(5), on.at(4), on.at(6), on.at(7)));
    const Vector ahead = less(front, behind), left = mean_of_four(on.at(0), on.at(2), on.at(4), on.at(6));
    const Point right = rounded(mean_of_four(on.at(3), on.at(1), on.at(5), on.at(7)));
    const Vector side = {kept(right.x - left.x), kept((Exact)right.y - kept(left.y)), (Exact)right.z - kept(left.z)};
    const auto half_way = [](float a, float b) { return kept(((Exact)a + b) * 0.5f); };
    const Vector at = {half_way(front.x, behind.x), half_way(front.y, behind.y), kept((Exact)kept((Exact)front.z + behind.z) * 0.5f)};
    return {side, one_long(ahead, squared_back(ahead)), at};
}
Stands on_three_wheels(const Marked &on) {   // flat on the first three, its front towards the fourth
    const Point &a = on.at(0), &b = on.at(1), &c = on.at(2);
    const float third = 0.33333334f;
    const Vector at = {(Exact)kept((Exact)kept((Exact)b.x + a.x) + c.x) * third, kept((Exact)kept(((Exact)b.y + a.y) + c.y) * third), kept((Exact)kept(((Exact)b.z + a.z) + c.z) * third)};
    const Point &front = on.at(3);
    const Vector to_front = {front.x - at.x, kept(front.y - at.y), front.z - at.z};
    Vector up = one_long(to_front, (to_front.x * to_front.x + to_front.z * to_front.z) + to_front.y * to_front.y);
    up.y = kept(up.y);
    const Vector flat = across(exactly(rounded(less(b, c))), up), ahead = one_long(flat, (flat.x * flat.x + flat.z * flat.z) + flat.y * flat.y);
    return {across(up, ahead), up, ahead, at};
}
Stands by_length(const Marked &on) {   // markers in pairs: at its middle, its two ends, and its two sides
    const auto sum = [&](int k) { return Vector{(Exact)on.at(k).x + on.at(k + 1).x, (Exact)on.at(k).y + on.at(k + 1).y, (Exact)on.at(k).z + on.at(k + 1).z}; };
    const auto half = [](const Vector &v) { return Vector{v.x * 0.5f, v.y * 0.5f, v.z * 0.5f}; };
    const Vector at = half(exactly(rounded(sum(16))));
    Vector one = sum(0), two = sum(8);
    one.x = kept(one.x), two.z = kept(two.z);
    Vector side = less(rounded(half(one)), rounded(half(two)));
    side.z = kept(side.z);
    Vector back = sum(4);
    back.x = kept(back.x), back = half(back), back.x = kept(back.x), back.y = kept(back.y);
    const Point front = rounded(half(exactly(rounded(sum(12)))));
    const Vector along = {front.x - back.x, kept(front.y - back.y), kept(front.z - back.z)}, high = exactly(rounded(across(along, side)));
    const Vector up = exactly(rounded(one_long(high, squared_back(high)))), right = one_long(side, squared_back(side));
    return {right, up, across(right, up), at};
}
void __fastcall stands_by_markers(const Marked *self, uint32_t, Matrix4 *to) {
    g_repeats_zze++;
    switch (self->kind) {
    case Marked::BOX: return by_box(*self).put(*to);
    case Marked::THREE_WHEELS: return on_three_wheels(*self).put(*to);
    case Marked::FOUR_WHEELS: return on_four_wheels(*self).put(*to);
    case Marked::LONG: case Marked::LONG_TOO: return by_length(*self).put(*to);
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x941090[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZE::WaterMet", 0x941090, first_0x941090, (&water_met), &g_repeats_zze);
static const uint8_t first_0x9619f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x01, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZE::LightBent", 0x9619f0, first_0x9619f0, (&light_bent), &g_repeats_zze);
static const uint8_t first_0x9cbdf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZE::SpecksThrown", 0x9cbdf0, first_0x9cbdf0, (&specks_thrown), &g_repeats_zze);
static const uint8_t first_0xa6ca10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x8b, 0x01};
REWRITE("RepeatsZZE::StandsByMarkers", 0xa6ca10, first_0xa6ca10, (&stands_by_markers), &g_repeats_zze);
