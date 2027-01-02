// More of the larger ones: a triangle cut by walls, the horizon as the light comes, a skirt around a square of water, lamps handed to the shaders, a
// way between keys, waves that go on into the next square, what the edges of two lands have of each ground, a curve's place and lean, what a guest
// does on a ride, the source text of a shader.
#include "growing_text.h"
#include "repeats.h"
#include "whereabouts.h"

namespace {
volatile long g_repeats_zzzzzzzzzzh;

// ---- 0xc1e970 ----
// Whether any of a triangle is inside all the walls of a shape: it is cut by each of them in turn.
struct Spot4 { float x, y, z; uint32_t unknown; };
struct Wall { Place out; uint32_t unknownc; float far_off; uint32_t unknown14[3]; };
static_assert(sizeof(Wall) == 0x20 && sizeof(Spot4) == 0x10);
bool __thiscall is_any_within(uint8_t *self, const Place *a, const Place *b, const Place *c) {
    g_repeats_zzzzzzzzzzh++;
    enum At : uint32_t { WALLS = 0x10, WALLS_MANY = 0xd0 };
    enum : int32_t { MOST = 9 };
    Spot4 room[2][MOST] = {{{a->x, a->y, a->z}, {b->x, b->y, b->z}, {c->x, c->y, c->z}}};
    int32_t many = 3;
    for (int32_t w = 0; w < in<int32_t>(self, WALLS_MANY); w++) {
        const Wall &wall = (&in<const Wall>(self, WALLS))[w];
        const Spot4 *const from = room[w & 1];
        Spot4 *to = room[~w & 1];
        float outside[MOST + 3];   // how far outside each corner is
        for (int32_t i = 0; i < many; i++) {
            const Exact x = (Exact)from[i].x * wall.out.x, y = (Exact)from[i].y * wall.out.y, z = (Exact)from[i].z * wall.out.z;
            const int32_t of_four = i < (many & ~3) ? i & 3 : 1;
            outside[i] = kept((of_four == 0 ? summed<12>(x, y, z) : of_four == 1 ? summed<21>(x, y, z) : summed<210>(x, y, z)) - wall.far_off);
        }
        int32_t first = 0;
        while (first < many && !(outside[first] < 0)) first++;
        if (first >= many) return false;
        int32_t before = (first > 0 ? first : many) - 1, now = first, made = 0;
        bool was_in = outside[before] < 0;
        do {
            const bool is_in = outside[now] < 0;
            if (is_in != was_in) {   // the edge goes through the wall here
                const Spot4 &p = from[before], &q = from[now];
                const Exact by_y = ((Exact)q.y - p.y) * outside[before];
                const float by_x = kept(((Exact)q.x - p.x) * outside[before]), off_z = kept((Exact)q.z - p.z);
                const Exact scale = 1.0f / ((Exact)outside[now] - outside[before]);
                to[made].x = kept((Exact)p.x - kept(by_x * scale));
                to[made].y = kept((Exact)p.y - kept(by_y * scale));
                to[made++].z = kept((Exact)p.z - (Exact)off_z * outside[before] * scale);
            }
            if (is_in) to[made].x = from[now].x, to[made].y = from[now].y, to[made++].z = from[now].z;
            was_in = is_in;
            before = now;
            now = now < many - 1 ? now + 1 : 0;
        } while (now != first);
        many = made;
    }
    return true;
}

// ---- 0x8c4ac0 ----
// From a corner of a square of land the way the light goes: what stands highest against it, and how far off that is.
void __thiscall horizon_found(uint8_t *self, float *to, int32_t column, int32_t row, uint32_t corner, uint32_t is_along) {
    g_repeats_zzzzzzzzzzh++;
    enum At : uint32_t { SQUARES = 0x24, WAY_X = 0xc0, WAY_Z = 0xc8 };
    struct Square { float corners[4]; uint32_t unknown[2]; };
    const float unit = 4.0f, next_to_none = 1e-6f, longest = 999999.875f;
    float way_x = in<float>(self, WAY_X), way_z = in<float>(self, WAY_Z);
    if (!(uint8_t)is_along) way_x = kept((Exact)way_x * -1.0f), way_z = kept((Exact)way_z * -1.0f);
    const bool goes_up_x = way_x > 0, goes_up_z = way_z > 0;
    const float fast_x = kept(__builtin_fabsl(way_x)), fast_z = kept(__builtin_fabsl(way_z));
    const auto time_of = [&](float fast) { return fast > next_to_none ? kept(1.0f / (Exact)fast) : longest; };
    const float time_x = time_of(fast_x), time_z = time_of(fast_z);
    const auto end_of = [](bool goes_up) { return goes_up ? 1.0f : 0.0f; };
    float left_x = corner & 1 ? kept(1.0f - (Exact)end_of(goes_up_x)) : end_of(goes_up_z);   // (by the other way, as the game has it)
    float left_z = corner & 2 ? kept(1.0f - (Exact)end_of(goes_up_z)) : end_of(goes_up_z);
    const int32_t across = self[ACROSS];
    const Square *const squares = in<const Square *>(self, SQUARES);
    const float eye = kept((Exact)((const float *)&squares[(uint8_t)row * across + (uint8_t)column])[(int8_t)corner] + unit);
    float far_off = 1e-8f, steepest = 0, its_far = 1, its_rise = 0;
    Exact near_by;
    const auto looked = [&](Exact height, Exact scale) {
        const float rise = kept(height - eye);
        const Exact steep = scale * rise;
        if (steep > steepest) steepest = kept(steep), its_rise = rise, its_far = far_off;
    };
    const auto here = [&] { return squares[row * across + column].corners; };
    for (;;) {
        const Exact until_x = (Exact)left_x * time_x;
        const float until_z = kept((Exact)left_z * time_z);
        if (until_x < until_z) {   // over the edge to the next column
            const Exact moved = until_x * fast_z;
            far_off = kept(root(moved * moved + (Exact)left_x * left_x) * unit + far_off);
            left_x = 1;
            left_z = kept(left_z - moved);
            const float share = goes_up_z ? kept(1.0f - (Exact)left_z) : left_z;
            const Exact others = 1.0f - (Exact)share;
            const float other = kept(others);
            near_by = 1.0f / (Exact)far_off;
            const float scale = kept(near_by);
            const auto left_side = [&](const float *h) { return (Exact)share * h[2] + (Exact)other * h[0]; };
            if (way_x < 0) {
                looked(left_side(here()), near_by);
                if (--column < 0) break;
                looked((Exact)other * here()[1] + (Exact)share * here()[3], scale);
            } else {
                looked(others * here()[1] + (Exact)share * here()[3], near_by);
                if (++column >= across) break;
                looked(left_side(here()), scale);
            }
        } else {   // to the next row
            const Exact moved = (Exact)until_z * fast_x;
            far_off = kept(root(moved * moved + (Exact)left_z * left_z) + far_off);   // (not in units, as the game has it)
            left_z = 1;
            left_x = kept(left_x - moved);
            const float share = goes_up_x ? kept(1.0f - (Exact)left_x) : left_x;
            const Exact others = 1.0f - (Exact)share;
            const float other = kept(others);
            near_by = 1.0f / (Exact)far_off;
            const float scale = kept(near_by);
            const auto front_side = [&](const float *h) { return (Exact)share * h[1] + (Exact)other * h[0]; };
            if (way_z < 0) {
                looked(front_side(here()), near_by);
                if (--row < 0) break;
                looked((Exact)other * here()[2] + (Exact)share * here()[3], scale);
            } else {
                looked(others * here()[2] + (Exact)share * here()[3], near_by);
                if (++row >= self[ALONG]) break;
                looked(front_side(here()), scale);
            }
        }
    }
    to[0] = its_far, to[1] = its_rise;
}

// ---- 0x9095b0 ----
// The edge of a square of water, once around and back to where it began: each corner as high as the water there, and facing as it slopes.
struct WaterCorner { Place at, faces; uint32_t colour; float u, v; };
static_assert(sizeof(WaterCorner) == 0x24);
void __fastcall water_edged(uint8_t *self) {
    g_repeats_zzzzzzzzzzh++;
    enum At : uint32_t { MANY = 0, LEFT_AT = 8, FRONT_AT = 0xc, RIGHT_AT = 0x10, BACK_AT = 0x14, LEVEL = 0x18, INSET = 0x24, HIGH = 0x2c, HEIGHTS = 0x40, CORNERS = 0x58 };
    const uint32_t nearly_black = 0xff0c0c0c;
    const int32_t many = in<int32_t>(self, MANY), last = many - 1;
    WaterCorner *const all = in<WaterCorner *>(self, CORNERS);
    const float *const heights = in<const float *>(self, HEIGHTS);
    const float left = in<float>(self, LEFT_AT), right = in<float>(self, RIGHT_AT), front = in<float>(self, FRONT_AT), back = in<float>(self, BACK_AT), high = in<float>(self, HIGH);
    const auto level = [&](float its) {
        const Exact over = (Exact)its * high;
        return kept((over < 0.5f ? (Exact)0.5f : over) + in<float>(self, LEVEL));
    };
    if (many <= 1) {
        const Exact x = ((Exact)right + left) * 0.5f, z = ((Exact)back + front) * 0.5f;
        *all = {{kept(x), level(heights[0]), kept(z)}, {0, 1, 0}, nearly_black, kept(x), kept(z)};
        return;
    }
    const float slope = kept(((Exact)right - left) / many * 6.0f / high);
    const Exact inset = (Exact)in<float>(self, INSET) * 0.5f, to_right = right - inset;
    const float from_x = kept(inset + left), to_x = kept(to_right), long_ = kept(to_right - from_x), from_z = kept(inset + front), to_z = kept(back - inset);
    const auto corner = [&](WaterCorner &to, float x, float z, float height, Exact down_x, Exact down_z) {
        const Exact length = root((down_x * down_x + down_z * down_z) + (Exact)slope * slope);
        float up = slope;
        Exact scale = 1;
        if (length == 0) down_z = 1;
        else {
            scale = 1.0f / length;
            up = kept(slope * scale);
            down_x = down_x * scale, down_z = down_z * scale;
        }
        to = {{x, level(height), z}, {kept(down_x), up, kept(down_z)}, nearly_black, x, z};
    };
    const auto at = [&](int32_t row, int32_t column) { return heights[many * row + column]; };
    for (int32_t i = 0; i < last; i++) {
        const float along = kept((Exact)i / last * long_);
        const int32_t before = i > 0 ? i - 1 : 0, back_from = last - i, after = back_from < last ? back_from + 1 : last;
        corner(all[i], kept((Exact)along + from_x), from_z, at(0, i), (Exact)at(0, before) - at(0, i + 1), (Exact)at(0, i) - at(1, i));
        corner(all[last + i], to_x, kept((Exact)along + from_z), at(i, last), (Exact)at(i, last - 1) - at(i, last), (Exact)at(before, last) - at(i + 1, last));
        corner(all[2 * last + i], kept((Exact)to_x - along), to_z, at(last, back_from), (Exact)at(last, back_from - 1) - at(last, after), (Exact)at(last - 1, back_from) - at(last, back_from));
        corner(all[3 * last + i], from_x, kept((Exact)to_z - along), at(back_from, 0), (Exact)at(back_from, 0) - at(back_from, 1), (Exact)at(back_from - 1, 0) - at(after, 0));
    }
    all[4 * last] = all[0];
}

// ---- 0xc74ac0 ----
// The lamps that changed, or all of them when the camera did, set out as the shaders read them: colours, and where they are as the camera sees them.
struct Lamp {
    uint32_t kind, unknown4;
    float colour[4], second[4], third[4];
    uint32_t unknown38[2];
    Place at;
    uint32_t unknown4c;
    Place ahead;
    uint32_t unknown5c;
    float reaches;
    uint32_t unknown64;
    float fades[3];
    uint32_t unknown74[3];
    uint8_t is_on, unknown81[0xf];
};
struct LampList { uint32_t many, unknown[3]; Lamp all[1]; };
struct LampShown { float colour[4], second[4], third[4], fades[4], at[4], ahead[4]; };
static_assert(sizeof(Lamp) == 0x90 && offsetof(Lamp, is_on) == 0x80 && offsetof(Lamp, at) == 0x40 && offsetof(Lamp, fades) == 0x68 && sizeof(LampShown) == 0x60);
void __thiscall lamps_shown(uint8_t *self, const LampList *lamps, const uint8_t *camera, uint32_t changed, uint32_t how) {
    g_repeats_zzzzzzzzzzh++;
    enum At : uint32_t { SHOWN = 0x1ad0, FIRST_ROW = 0x2080, LAST_ROW = 0x2084, IS_CHANGED = 0x2088, MANY = 0x20d4, KINDS = 0x20d8, HAS_THIRD = 0x20e8, HAS_COLOUR = 0x20ec, HAS_SECOND = 0x20f0, AS_SEEN = 0x50 };
    enum : uint32_t { CAMERA_MOVED = 2, LAMP = 1, ROWS = 6, FIRST_SEEN_ROW = 4 };
    if (changed) self[IS_CHANGED] = 1;
    else if (!((uint8_t)how & CAMERA_MOVED)) return;
    const Matrix &seen = *(const Matrix *)(camera + AS_SEEN);
    for (uint32_t i = 0; i < lamps->many; i++) {
        const Lamp &lamp = lamps->all[i];
        LampShown &shown = (&in<LampShown>(self, SHOWN))[i];
        uint32_t &kind = (&in(self, KINDS))[i];
        if (!lamp.is_on) {
            kind = 0;
            continue;
        }
        const bool is_changed = changed >> (i & 31) & 1;
        if (!is_changed && !((uint8_t)how & CAMERA_MOVED)) continue;
        if (is_changed) {
            const auto copied = [](float (&to)[4], const float (&from)[4]) { to[0] = from[0], to[1] = from[1], to[2] = from[2], to[3] = 0; };
            const auto is_any = [](const float (&its)[4]) { return !(its[0] == 0 && its[1] == 0 && its[2] == 0); };
            copied(shown.colour, lamp.colour), copied(shown.second, lamp.second), copied(shown.third, lamp.third);
            self[HAS_THIRD + i] = is_any(lamp.third), self[HAS_COLOUR + i] = is_any(lamp.colour), self[HAS_SECOND + i] = is_any(lamp.second);
            kind = lamp.kind;
            if (lamp.kind == LAMP) shown.fades[0] = lamp.fades[0], shown.fades[1] = lamp.fades[1], shown.fades[2] = lamp.fades[2], shown.fades[3] = kept((Exact)lamp.reaches * lamp.reaches);
        }
        const auto part = [&](const Place &its, uint32_t to, bool is_x_last) {
            const Exact x = (Exact)its.x * seen[to], y = (Exact)its.y * seen[4 + to], z = (Exact)its.z * seen[8 + to];
            return is_x_last ? summed<210>(x, y, z) : summed<21>(x, y, z);
        };
        if (lamp.kind == LAMP) for (uint32_t k = 0; k < 4; k++) shown.at[k] = kept(part(lamp.at, k, k == 0) + seen[12 + k]);
        for (uint32_t k = 0; k < 4; k++) shown.ahead[k] = kept(part(lamp.ahead, k, k == 0 || !is_changed) + (Exact)seen[12 + k] * 0.0f);
        const uint32_t end = (i + 2) * ROWS, begin = end - (is_changed ? ROWS : ROWS - FIRST_SEEN_ROW);
        if (in(self, FIRST_ROW) > begin) in(self, FIRST_ROW) = begin;
        if (in(self, LAST_ROW) < end) in(self, LAST_ROW) = end;
    }
    in(self, MANY) = lamps->many;
}

// ---- 0x9f4e10 ----
// Where a way is between one of its keys and the next, and which way up: a curve through the keys, turned evenly or in a curve of its own.
struct KeyPose { uint32_t unknown[4]; Spot4 at, up, lean; };
struct Key { Key *next, *before; KeyPose *its; };
static_assert(offsetof(KeyPose, up) == 0x20 && offsetof(KeyPose, lean) == 0x30);
void __thiscall way_between(uint8_t *self, Place *place, Place *upright, Key *key, float t) {
    g_repeats_zzzzzzzzzzh++;
    enum At : uint32_t { HOW = 0x48 };
    enum : uint8_t { IS_CURVED = 1 };
    const auto one_before = [](const Key *its) -> Key * { return its->before && its->before->before ? its->before : nullptr; };
    Key *const last = one_before(key);
    const KeyPose &p = *last->its, &q = *key->its;
    {
        const Exact u = 1.0f - (Exact)t, ttt = (Exact)t * t * t, utt = u * t * t * 3.0f, uu = u * u;
        const float uu_ = kept(uu), uut = kept(uu * t * 3.0f);
        const Exact uuu = uu_ * u;
        const float by_q_x = kept(ttt * q.at.x), by_q_y = kept(ttt * q.at.y), by_q_z = kept(ttt * q.at.z);
        const float in_x = kept((Exact)q.lean.x * -1.0f + q.at.x), in_z = kept((Exact)q.lean.z * -1.0f), out_z = kept((Exact)p.at.z + p.lean.z);
        const float to_x = kept(in_x * utt), to_y = kept(((Exact)q.lean.y * -1.0f + q.at.y) * utt), by_out_x = kept(((Exact)p.lean.x + p.at.x) * uut), by_p_y = kept(uuu * p.at.y), by_p_z = kept(uuu * p.at.z);
        const Exact to_z = ((Exact)in_z + q.at.z) * utt, by_out_y = ((Exact)p.at.y + p.lean.y) * uut, by_out_z = (Exact)out_z * uut;
        const float from_x = kept(uuu * p.at.x + by_out_x), from_y = kept(by_p_y + by_out_y);
        const Exact from_z = by_p_z + by_out_z;
        const float x = kept((Exact)from_x + to_x), y = kept((Exact)from_y + to_y), z = kept(from_z + to_z);
        *place = {kept((Exact)x + by_q_x), kept((Exact)y + by_q_y), kept((Exact)z + by_q_z)};
    }
    if (!(self[HOW] & IS_CURVED)) {
        const Exact f = (1.5f - (Exact)t) * t * t * 2.0f, g = 1.0f - f;
        const Exact x = f * q.up.x;
        const float y = kept(f * q.up.y), z = kept(f * q.up.z), from_x = kept(g * p.up.x), from_y = kept(g * p.up.y), from_z = kept(g * p.up.z);
        *upright = {kept(from_x + x), kept((Exact)from_y + y), kept((Exact)from_z + z)};
        return;
    }
    // (from halfway before a key to halfway after it, by way of the key)
    struct Ups { Exact x, y; float z; };
    Ups from, to;
    Place by;
    float s;
    const auto half = [](const Spot4 &a, const Spot4 &b) -> Ups { return {((Exact)a.x + b.x) * 0.5f, kept((Exact)kept((Exact)a.y + b.y) * 0.5f), kept((Exact)kept((Exact)a.z + b.z) * 0.5f)}; };
    const auto rounded = [](const Spot4 &a, const Spot4 &b) -> Ups { return {kept(((Exact)a.x + b.x) * 0.5f), kept(((Exact)a.y + b.y) * 0.5f), kept((Exact)kept((Exact)a.z + b.z) * 0.5f)}; };
    const auto mixed = [](const Ups &a, const Spot4 &b) -> Place { return {kept((a.x + b.x) * 0.5f), kept((Exact)kept(a.y + b.y) * 0.5f), kept((Exact)kept((Exact)a.z + b.z) * 0.5f)}; };
    const auto as_it_is = [](const Spot4 &a) -> Ups { return {a.x, a.y, a.z}; };
    if (t > 0.5f) {
        if (key->next->next) {
            from = half(p.up, q.up), by = {q.up.x, q.up.y, q.up.z}, to = half(key->next->its->up, q.up);
            s = kept((Exact)t - 0.5f);
        } else {
            from = rounded(p.up, q.up), by = mixed(from, q.up), to = as_it_is(q.up);
            s = kept(((Exact)t - 0.5f) * 2.0f);
        }
    } else if (const Key *const first = one_before(last)) {
        from = half(first->its->up, p.up), by = {p.up.x, p.up.y, p.up.z}, to = half(q.up, p.up);
        s = kept((Exact)t + 0.5f);
    } else {
        from = as_it_is(p.up), to = rounded(q.up, p.up), by = mixed(to, p.up);
        s = kept((Exact)t + t);
    }
    const Exact ss = (Exact)s * s, v = 1.0f - (Exact)s, sv = (Exact)s * v * 2.0f;
    const float ss_ = kept(ss), vv = kept(v * v);
    const float to_x = kept(ss * to.x), to_y = kept(to.y * ss_), to_z = kept((Exact)to.z * ss_), by_x = kept(by.x * sv), by_y = kept(by.y * sv), by_z = kept(by.z * sv), from_x = kept(vv * from.x);
    const float x = kept((Exact)from_x + by_x), y = kept(from.y * vv + by_y), z = kept((Exact)from.z * vv + by_z);
    *upright = {kept((Exact)x + to_x), kept((Exact)y + to_y), kept((Exact)z + to_z)};
}

// ---- 0x906300 ----
// The waves of two squares of water side by side and ahead of each other, pulled together where they meet; one may have several points to each of the other's.
struct Waves {
    int32_t many, rows;
    uint32_t unknown08[10];
    float pull, side_pull;
    uint32_t unknown38[2];
    float *heights, *moves;
    uint32_t unknown48;
    float *side_moves, *other_moves;
};
static_assert(offsetof(Waves, pull) == 0x30 && offsetof(Waves, heights) == 0x40 && offsetof(Waves, side_moves) == 0x4c);
void __thiscall waves_joined(Waves *self, Waves *next) {
    g_repeats_zzzzzzzzzzh++;
    const float less = 0.9999f;
    const int32_t many = self->many, others = next->many;
    const float *const edge = self->heights + (many - 1) * many, *const next_edge = next->heights;
    float *const moves = self->moves + many * many, *const side = self->side_moves + self->rows * many, *const other = self->other_moves + self->rows * many;
    if (many == others) {
        for (int32_t i = 0; i < many; i++) moves[i] = next->moves[i] = kept((((Exact)edge[i] - next_edge[i]) * self->pull + moves[i]) * less);
        for (int32_t i = 1; i < many; i++) side[i] = next->side_moves[i] = kept((((Exact)edge[i] - next_edge[i - 1]) * self->side_pull + side[i]) * less);
        for (int32_t i = 1; i < many; i++) other[i] = next->other_moves[i] = kept((((Exact)edge[i - 1] - next_edge[i]) * self->side_pull + other[i]) * less);
    } else if (many > others) {
        const int32_t each = many / others;
        const float each_ = (float)each, squared = kept((Exact)(each * each));
        const Exact share = 1.0f / ((Exact)each_ * each_), one_share = 1.0f / (Exact)each_;
        for (int32_t i = 0; i < others; i++) {
            const float *const its = edge + i * each;
            float *const its_moves = moves + i * each;
            Exact height = 0;
            float moved = 0;
            int32_t k = 0;
            for (; k + 4 <= each; k += 4) {
                for (int32_t n = k; n < k + 4; n++) height = height + its[n];
                moved = kept(((((Exact)moved + its_moves[k]) + its_moves[k + 1]) + its_moves[k + 2]) + its_moves[k + 3]);
            }
            for (; k < each; k++) height = height + its[k], moved = kept((Exact)moved + its_moves[k]);
            const Exact now = ((height * each_ - next_edge[i]) * next->pull + ((Exact)moved * each_ + next->moves[i]) * 0.5f) * less;
            next->moves[i] = kept(now);
            const float spread = kept(now * share);
            for (k = 0; k < each; k++) its_moves[k] = spread;
        }
        float *to_side = side + 1, *to_other = other + 1;
        for (int32_t i = 1; i < others; i++) {
            for (int32_t k = 1; k < each; k++) *to_side++ = 0, *to_other++ = 0;
            const Exact now = (((Exact)squared * edge[i * each] - next_edge[i - 1]) * next->side_pull + ((Exact)each_ * *to_side + next->side_moves[i]) * 0.5f) * less;
            next->side_moves[i] = kept(now);
            *to_side++ = kept(now * one_share);
            const Exact too = (((Exact)squared * edge[i * each - 1] - next_edge[i]) * next->side_pull + ((Exact)each_ * *to_other + next->other_moves[i]) * 0.5f) * less;
            next->other_moves[i] = kept(too);
            *to_other++ = kept(too * one_share);
        }
    } else {
        const int32_t each = others / many;
        const float each_ = (float)each, squared = kept((Exact)(each * each));
        const Exact share = 1.0f / ((Exact)each_ * each_), one_share = 1.0f / (Exact)each_;
        for (int32_t i = 0; i < many; i++) {
            const float *const its = next_edge + i * each;
            float *const its_moves = next->moves + i * each;
            Exact height = 0, moved = 0;
            for (int32_t k = 0; k < each; k++) height = height + its[k], moved = moved + its_moves[k];
            const Exact now = ((edge[i] - height * each_) * self->pull + (moved * each_ + moves[i]) * 0.5f) * less;
            moves[i] = kept(now);
            const float spread = kept(now * share);
            for (int32_t k = 0; k < each; k++) its_moves[k] = spread;
        }
        float *to_side = next->side_moves + 1, *to_other = next->other_moves + 1;
        for (int32_t i = 1; i < many; i++) {
            for (int32_t k = 1; k < each; k++) *to_side++ = 0, *to_other++ = 0;
            const Exact now = ((edge[i] - (Exact)squared * next_edge[i * each - 1]) * self->side_pull + ((Exact)each_ * *to_side + side[i]) * 0.5f) * less;
            side[i] = kept(now);
            *to_side++ = kept(now * one_share);
            const Exact too = ((edge[i - 1] - (Exact)squared * next_edge[i * each]) * self->side_pull + ((Exact)each_ * *to_other + other[i]) * 0.5f) * less;
            other[i] = kept(too);
            *to_other++ = kept(too * one_share);
        }
    }
}

// ---- 0x8f6cb0 ----
// How much of each ground there is at the points along the edge of the land, all the way around: two to a square, shared with the squares beside it.
void __fastcall grounds_shared(uint8_t *self) {
    g_repeats_zzzzzzzzzzh++;
    enum At : uint32_t { ITS_LAND = 0, SHARES = 0xc, SQUARES = 0x24 };
    enum : uint32_t { KINDS = 0x1311614, KINDS_MANY = 0x1311618 };
    enum Beside : uint8_t { TO_LEFT = 1, TO_RIGHT = 2, TO_FRONT = 4, TO_BACK = 8 };
    struct Square { uint32_t unknown[4]; uint8_t ground, unknown11[2], goes_on, unknown14[4]; };
    struct Ground { uint32_t unknown[4]; uint8_t is_mixed, unknown11[3]; };
    const int32_t grounds = at<int32_t>(KINDS_MANY);
    const uint8_t *const land = in<const uint8_t *>(self, ITS_LAND);
    float *const all = in<float *>(self, SHARES);
    const int32_t across = land[ACROSS], along = land[ALONG], points = (along + across) * 4;
    for (int32_t i = 0; i < points * grounds; i++) all[i] = 0;
    const Square *const squares = *(const Square *const *)(land + SQUARES);
    const auto is_mixed = [](uint32_t ground) { return at<const Ground *>(KINDS)[ground].is_mixed != 0; };
    float *to = all;
    const auto added = [](float &its, float more) { its = kept((Exact)its + more); };
    const auto square = [&](const Square &its, const Square *before, uint8_t is_before, const Square *after, uint8_t is_after) {
        float *const first = to, *const second = to + grounds;
        to = second + grounds;
        const uint32_t ground = its.ground;
        added(first[ground], 1);
        added(second[ground], 1);
        const auto shared = [&](const Square *other, uint8_t how, float *with) {
            if (other && its.goes_on & how && is_mixed(ground)) added(with[ground], is_mixed(other->ground) ? 1 : 0);
        };
        shared(before, is_before, first - grounds);
        shared(after, is_after, to);
    };
    for (int32_t x = 0; x < across; x++) {
        const Square *const its = squares + x;
        square(*its, x > 0 ? its - 1 : nullptr, TO_LEFT, x < across - 1 ? its + 1 : nullptr, TO_RIGHT);
    }
    for (int32_t z = 0; z < along; z++) {
        const Square *const its = squares + z * across + across - 1;
        square(*its, z > 0 ? its - across : nullptr, TO_FRONT, z < along - 1 ? its + across : nullptr, TO_BACK);
    }
    for (int32_t x = across; x-- > 0;) {
        const Square *const its = squares + (along - 1) * across + x;
        square(*its, x < across - 1 ? its + 1 : nullptr, TO_RIGHT, x > 0 ? its - 1 : nullptr, TO_LEFT);
    }
    for (int32_t z = along; z-- > 0;) {
        const Square *const its = squares + z * across;
        square(*its, z < along - 1 ? its + across : nullptr, TO_BACK, z > 0 ? its - across : nullptr, TO_FRONT);
    }
    for (int32_t i = 0; i < points; i++) {   // (one in all at each)
        float *const its = all + i * grounds;
        Exact sum = 0;
        for (int32_t k = 0; k < grounds; k++) sum = sum + its[k];
        const float share = kept(1.0f / sum);
        for (int32_t k = 0; k < grounds; k++) its[k] = kept((Exact)share * its[k]);
    }
}

// ---- 0xa176b0 ----
// Along a curve that begins upright: the place on it, the way it goes and which way it leans there.
void __thiscall curve_at(uint8_t *self, float t, Place *place, Place *ahead, Place *leans) {
    g_repeats_zzzzzzzzzzh++;
    enum At : uint32_t { FROM = 0x40, HIGH = 0x58, FIRST = 0x70, SECOND = 0x80 };
    const float high = in<float>(self, HIGH);
    const Place &from = in<Place>(self, FROM), &a = in<Place>(self, FIRST), &b = in<Place>(self, SECOND);
    const float u = kept(1.0f - (Exact)t), tt = kept((Exact)t * t);
    {
        const Exact ttt = (Exact)t * 3.0f, rises = u + ttt, aside = rises * 0.0f, k = (Exact)t * t * -3.0f;
        const float up = kept((Exact)high * kept(rises)), a_y = kept(ttt * a.y), a_z = kept(ttt * a.z), b_x = kept(k * b.x), b_y = kept(k * b.y), b_z = kept(k * b.z);
        const float x = kept(ttt * a.x + kept(aside)), y = kept((Exact)a_y + up);
        const float y_ = kept((Exact)y * u), z_ = kept((aside + a_z) * u), z = kept((Exact)b_z + z_);
        const float off_x = kept(((Exact)x * u + b_x) * u), off_z = kept((Exact)z * u);
        *place = {kept(kept((Exact)off_x + from.x)), kept(((Exact)b_y + y_) * u + from.y), kept((Exact)off_z + from.z)};
    }
    const Exact ut = (Exact)u * t * 2.0f, t2 = (Exact)t + t, u2 = (Exact)u + u;
    {
        const Exact aside = (Exact)kept(ut) * 0.0f, by_a = (t2 - u) * u, by_b = (u2 - t) * t;
        const float up = kept((Exact)high * kept(ut)), a_y = kept(by_a * a.y), a_z = kept(by_a * a.z), b_x = kept(by_b * b.x), b_y = kept(by_b * b.y), b_z = kept(by_b * b.z);
        const float y = kept((Exact)b_y + a_y), z = kept((Exact)b_z + a_z), y_ = kept((Exact)y + up), z_ = kept((Exact)z + kept(aside));
        *ahead = {kept(((by_a * a.x + b_x) + aside) * -3.0f), kept((Exact)y_ * -3.0f), kept((Exact)z_ * -3.0f)};
    }
    const Exact flat = (Exact)t - u, aside = flat * 0.0f, by_a = (Exact)t - kept(u2), by_b = -((Exact)u - kept(t2));
    const float up = kept((Exact)high * kept(flat)), a_y = kept(by_a * a.y), a_z = kept(by_a * a.z), b_x = kept(by_b * b.x), b_y = kept(by_b * b.y), b_z = kept(by_b * b.z);
    const float y_ = kept((Exact)b_y + a_y), z_ = kept((Exact)b_z + a_z), z__ = kept((Exact)z_ + kept(aside));
    const float x = kept(((by_a * a.x + b_x) + aside) * 6.0f);
    const Exact y = ((Exact)y_ + up) * 6.0f, z = (Exact)z__ * 6.0f;
    *leans = {x, kept(y), kept(z)};
    const Exact length = root(squared<210>(x, y, z));
    if (length == 0) leans->z = 1;
    else {
        const Exact scale = 1.0f / length;
        *leans = {kept(x * scale), kept(y * scale), kept(z * scale)};
    }
    const float by_x = kept(ut * leans->x), by_y = kept(ut * leans->y);
    const Exact by_z = ut * leans->z, rest = (Exact)u * u + tt, none = rest * 0.0f;
    *leans = {kept((Exact)kept(none) + by_x), kept((Exact)kept(rest) + by_y), kept(kept(none) + by_z)};
}

// ---- 0x75d9e0 ----
// What a guest on a ride does now with their arms and face: chosen from how the ride moves and how thrilled and sick they are, a little by luck.
struct RideFeel {
    float eager;
    uint8_t is_first, does_scream, is_calm, unknown7;
    float turns, falls;
    uint32_t unknown10[4];
    float leans, rises;
    uint32_t unknown28[2];
    uint8_t is_moving, unknown31[3];
    uint32_t is_fast;
    uint8_t is_upside_down, may_laugh, may_be_sick, may_frown, is_seen;
    uint8_t unknown3d[3];
    float waits;
};
static_assert(offsetof(RideFeel, leans) == 0x20 && offsetof(RideFeel, is_upside_down) == 0x38 && offsetof(RideFeel, waits) == 0x40);
void __thiscall feels_ride(uint8_t *self, const RideFeel *feel) {
    g_repeats_zzzzzzzzzzh++;
    enum At : uint32_t { MOOD = 0x74, RIDES = 0x194, ITS_SEAT = 0x2c0, DOES = 0x304, DID = 0x308, THRILL = 0x418, FEAR = 0x41c, LUCK = 0x420, WAITED = 0x438, WAITS = 0x43c, SICK = 0x504 };
    enum : uint32_t { CAR_OF = 0x4d18c0, BRAVE = 0x758c30, DOES_NEXT = 0x7d6560, SPRAYS = 0x133a380, SPRAY_MADE = 0x950e10, LASTS = 0xfc36a8, SOUNDS = 0x13417d0, SPRAY_KEPT = 0x9d5de0, SPRAY_ADDED = 0x9d5cb0 };
    enum : int32_t { SICK_ENOUGH = 4 };
    enum Does : uint32_t { NOTHING, LAUGHS, IS_SICK, FROWNS, LOOKS, WAVES = 10 };
    if (in(self, RIDES) == ~0u) return;
    static const uint8_t BUSY[] = {0x14, 0x15, 0x11, 0x1c, 0x19, 0x18};
    for (const uint8_t busy : BUSY) if (in(self, DOES) == busy) return;
    const auto seat = [&] { return kept_part<SEAT>(self + ITS_SEAT); };
    if (seat() && (uint8_t)ask(of<void *>(CAR_OF, seat()), 0x38)) return;
    const auto f = [&](uint32_t which) { return in<float>(self, which); };
    const float thrill = f(THRILL), fear = f(FEAR);
    const float all = kept((((Exact)f(LUCK) + f(WAITED)) + fear) + thrill);
    const int32_t any_bits = whole(((Exact)all - kept(below(all))) * 33554432.0f);   // (by luck, but the same as long as they feel the same)
    const auto any_of = [&](uint32_t which) { return kept((Exact)(any_bits >> which * 5 & 31) * 0.032258064f); };
    const auto brave = [&] { return of<Exact>(BRAVE, self); };
    const auto with_luck = [&](Exact share) {
        const Exact its = luck();
        return share > its;
    };
    bool laughs = in(self, DID) == 1, is_sick = false, frowns = false, waves = false;
    float mood = f(MOOD);
    if (feel->is_moving) {
        if (!laughs) {
            if ((feel->is_first && brave() * 1.3f + 2.0f < feel->falls) || thrill > 0.9f || fear > 0.9f) laughs = with_luck((Exact)kept((Exact)thrill * 0.8f + 1.6f) * feel->eager);
            if (!laughs && -1.0 - brave() * 0.2 > feel->rises) laughs = with_luck((Exact)kept((Exact)thrill * 0.4f + 0.8f) * feel->eager);
        }
        if (brave() < 5.0f && brave() * 1.9f + 2.0f < feel->falls && mood < -0.1f) is_sick = true;
        const float most = kept((brave() * 0.2f + thrill) + 1.0f);
        if (feel->rises > most || feel->leans > most || feel->leans < -(Exact)most) frowns = true;
        const Exact twice = (Exact)thrill + thrill;
        if (feel->rises > (Exact)thrill + 10.0f || feel->leans > twice + 20.0f || feel->leans < -20.0f - (Exact)kept(twice)) laughs = false;
        if (feel->is_upside_down && __builtin_fabsl(feel->leans) < 5.0f) laughs = true;
        if (!feel->is_calm && (feel->does_scream || with_luck((Exact)any_of(3) * feel->eager * 0.5f)) && thrill > 0.2f && fear > 0.2f && __builtin_fabsl(mood) > 0.4f) waves = true;
        if (__builtin_fabsl(feel->turns) < 0.001f) waves = laughs = is_sick = frowns = false;
    } else {
        mood = kept((Exact)f(WAITS) + f(WAITED));
        const auto by_wait = [&] { return with_luck((Exact)feel->waits / f(WAITED) * feel->eager); };
        if (mood * (Exact)0.75 > feel->waits) laughs = by_wait();
        if ((Exact)mood * 0.5f < feel->waits) is_sick = by_wait();
        if (feel->waits > 4.0f) frowns = with_luck((Exact)feel->eager * 0.25f);
        if (feel->waits < f(WAITS)) laughs = is_sick = frowns = false;
    }
    uint32_t does = NOTHING;
    int32_t &sick = in<int32_t>(self, SICK);
    if (!feel->is_seen) does = LOOKS;
    else if (feel->may_frown && frowns && any_of(0) > 0.3f) does = FROWNS;
    else if (feel->may_be_sick && ((is_sick && any_of(1) > 0.5f) || sick >= SICK_ENOUGH)) {
        if (sick >= SICK_ENOUGH) {
            sick = 3;
            const Place ahead = {0, 1, 0};
            const float lasts = at<float>(LASTS);
            void *const spray = tell<void *>(SPRAY_MADE, at<void *>(SPRAYS), 15u, 0.1f, lasts, 0.3f, 0.1f, 0.1f, 1.0f, 0u, 0.5f, &ahead, 0.3f, 0.5f, 0u, 0.15f, 2e30f, 0u, 0u);
            void *const its = made_new(0x40, SPRAY_KEPT, self, 1.0f, 0u, spray, at<float>(LASTS));
            tell(SPRAY_ADDED, at<void *>(SOUNDS), its);
        }
        does = IS_SICK;
    } else if (feel->may_laugh && laughs && (any_of(2) > (feel->is_fast ? 0.25f : 0.5f) || feel->is_upside_down)) does = LAUGHS;
    else if (waves && any_of(3) > 0.25f) does = WAVES;
    tell(DOES_NEXT, self, does, 0u);
}

// ---- 0xc4c570 ----
// The source text of one of a pair of shaders: what it is for, what goes in and comes out, and what it does, or all the text of its own that it has.
struct ShaderPair { uint16_t unknown0, main, ins, outs, room, first, second, unknowne; uint32_t bits; };
static_assert(offsetof(ShaderPair, bits) == 0x10);
TextBlock **__thiscall shader_written(uint8_t *self, TextBlock **to, const ShaderPair *its, const char *kind) {
    g_repeats_zzzzzzzzzzh++;
    enum At : uint32_t { NAMED = 8, MAINS = 0x18, LAYOUTS = 0x28, CHOICES = 0x38, ROOMS = 0x48, ITS_BITS = 0x18, ITS_TEXT = 4 };
    enum : uint32_t { DEFINE = 0xfb7184, AS_ONE = 0xfb724c, AS_ONE_MORE = 0xfb7248, CORNERS = 0xfb7244, CORNERS_IN = 0xfb7238, CORNERS_OUT = 0xfb722c, DOTS_IN = 0xfb7220, DOTS_OUT = 0xfb7214, MAIN = 0xfb71fc, CORNERS_MAIN = 0xfb71e4, DOTS_MAIN = 0xfb71cc };
    enum : uint32_t { NO_TEXT = 0xbd0520, TEXT_FROM = 0xbcfb10, FOUND_IN = 0xde03e0, IN_CAPITALS = 0xdded5c, CHOICES_SHOWN = 0xc44720, CHOICES_SET = 0xc4a710, LAYOUT_SHOWN = 0xc49300, ROOM_SHOWN = 0xc464d0 };
    GrowingBytes text(((TextBlock * (__fastcall *)(uint8_t)) NO_TEXT)(1));
    const auto says = [&](uint32_t literal) { add_c_text(text, words(literal)); };
    const auto one_of = [&](uint32_t list, uint32_t which) { return in<void **>(self, list)[which]; };
    says(DEFINE);
    add_c_text(text, ask<const char *>(in<void *>(self, NAMED), 8));
    says(AS_ONE);
    if (kind) {
        says(DEFINE);
        Text name(made_by(TEXT_FROM, kind));
        for (uint32_t i = 0; i < name.block->length; i++) {
            const char small_one = own_byte((Text &&)name, i);
            char &letter = own_byte((Text &&)name, i);
            letter = (char)((int(__cdecl *)(int))IN_CAPITALS)(small_one);
        }
        text.add(name);
    }
    if (kind) says(AS_ONE_MORE);
    uint32_t used = 0;
    const auto choices = [&](uint32_t which, uint32_t bits) {
        if (kind) tell(CHOICES_SHOWN, one_of(CHOICES, which), &text.block, bits);
        tell(CHOICES_SET, one_of(CHOICES, which), &text.block, bits);
    };
    if (its->first) {
        choices(its->first, its->bits);
        used = in(one_of(CHOICES, its->first), ITS_BITS);
    }
    if (its->second) choices(its->second, its->bits + used);
    const auto own_text = [&] { text.add(*(const Text *)((uint8_t *)one_of(MAINS, its->main) + ITS_TEXT)); };
    if (!kind) own_text();
    else {
        const auto is_corners = [&] { return ((const char *(__cdecl *)(const char *, const char *))FOUND_IN)(kind, words(CORNERS)) != nullptr; };
        const auto layout = [&](uint32_t which, uint32_t name, uint32_t is_in) { tell(LAYOUT_SHOWN, one_of(LAYOUTS, which), in<void *>(self, NAMED), &text.block, words(name), is_in); };
        if (is_corners()) layout(its->ins, CORNERS_IN, 1), layout(its->outs, CORNERS_OUT, 0);
        else layout(its->ins, DOTS_IN, 0), layout(its->outs, DOTS_OUT, 0), tell(ROOM_SHOWN, one_of(ROOMS, its->room), &text.block);
        if (its->main) own_text();
        else says(MAIN), says(is_corners() ? CORNERS_MAIN : DOTS_MAIN);
    }
    *to = text.handed_over();
    return to;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc1e970[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZZH::AnyWithin", 0xc1e970, first_0xc1e970, (&is_any_within), &g_repeats_zzzzzzzzzzh);
static const uint8_t first_0x8c4ac0[] = {0x83, 0xec, 0x48, 0x8b, 0x81, 0xc0, 0x00, 0x00, 0x00, 0x8b, 0x91, 0xc8, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZZH::HorizonFound", 0x8c4ac0, first_0x8c4ac0, (&horizon_found), &g_repeats_zzzzzzzzzzh);
static const uint8_t first_0x9095b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x01};
REWRITE("RepeatsZZZZZZZZZZH::WaterEdged", 0x9095b0, first_0x9095b0, (&water_edged), &g_repeats_zzzzzzzzzzh);
static const uint8_t first_0xc74ac0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZZZZH::LampsShown", 0xc74ac0, first_0xc74ac0, (&lamps_shown), &g_repeats_zzzzzzzzzzh);
static const uint8_t first_0x9f4e10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0xd9, 0x05, 0xdc, 0x64, 0xf2};
REWRITE("RepeatsZZZZZZZZZZH::WayBetween", 0x9f4e10, first_0x9f4e10, (&way_between), &g_repeats_zzzzzzzzzzh);
static const uint8_t first_0x906300[] = {0x83, 0xec, 0x18, 0x53, 0x8b, 0x5c, 0x24, 0x20, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x0e};
REWRITE("RepeatsZZZZZZZZZZH::WavesJoined", 0x906300, first_0x906300, (&waves_joined), &g_repeats_zzzzzzzzzzh);
static const uint8_t first_0x8f6cb0[] = {0x83, 0xec, 0x24, 0x8b, 0xd1, 0x8b, 0x02, 0x0f, 0xb6, 0x48, 0x05, 0x0f, 0xb6, 0x40};
REWRITE("RepeatsZZZZZZZZZZH::GroundsShared", 0x8f6cb0, first_0x8f6cb0, (&grounds_shared), &g_repeats_zzzzzzzzzzh);
static const uint8_t first_0xa176b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x70, 0xd9, 0x05, 0xdc, 0x64, 0xf2};
REWRITE("RepeatsZZZZZZZZZZH::CurveAt", 0xa176b0, first_0xa176b0, (&curve_at), &g_repeats_zzzzzzzzzzh);
static const uint8_t first_0x75d9e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x4b, 0x06, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZH::FeelsRide", 0x75d9e0, first_0x75d9e0, (&feels_ride), &g_repeats_zzzzzzzzzzh);
static const uint8_t first_0xc4c570[] = {0x6a, 0xff, 0x68, 0xba, 0x1a, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZH::ShaderWritten", 0xc4c570, first_0xc4c570, (&shader_written), &g_repeats_zzzzzzzzzzh);
