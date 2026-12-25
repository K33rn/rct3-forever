// How an animal goes from square to square: what a step costs, whether the straight way is open, and what it leaves behind.
#include "land_heights.h"

namespace {

volatile long g_repeats_zzk;

struct Point { float x, y, z; };
struct Vector { Exact x, y, z; };
struct WaySquare {   // a square on the way, and the one after it
    uint8_t unknown[0xc];
    int32_t column, row;
    uint32_t unknown_two;
    int32_t to_column, to_row;
};
struct Walker {
    uint8_t unknown[0x40];
    Point at;
    uint32_t unknown_two;
    Point way;
    uint32_t unknown_three;
    float wide;
    uint32_t unknown_four[3];
    float height;
};
static_assert(__builtin_offsetof(Walker, way) == 0x50 && __builtin_offsetof(Walker, height) == 0x70 && __builtin_offsetof(WaySquare, to_column) == 0x18);
const float LEAST_LENGTH = 1.17549435e-38f;

struct Corners { Point at[4]; };
Corners corners_of(const LandHeights &land, uint32_t column, uint32_t row) {
    Corners corners;
    for (uint32_t i = 0; i < 4; i++) {
        struct { Point at; float unknown = 3.40282347e+38f; } corner;
        tell(0x8c0100, (void *)&land, &corner, column, row, i);
        corners.at[i] = corner.at;
    }
    return corners;
}
// ---- 0xb76970: what a step costs an animal: more uphill, much more past a corner that is not free, and more when it would have to turn round ----------------------
Exact __thiscall step_cost(Walker *self, const WaySquare *step) {
    g_repeats_zzk++;
    const LandHeights &land = *land_heights();
    BuiltSquares *const map = BuiltSquares::it();
    const float height = self->height;
    const int32_t own = standing_at(step->column, step->row);
    float lowest, highest;
    tell(0x8bcf80, (void *)&land, (uint32_t)(uint8_t)step->column, (uint32_t)(uint8_t)step->row, &lowest, &highest);
    float cost = kept(((Exact)highest - lowest) + 1.0f);
    const int32_t across = step->to_column - step->column, down = step->to_row - step->row;
    if ((across == 1 || across == -1) && (down == 1 || down == -1)) {
        const auto is_free = [&](bool is_across) { return is_across ? map->filled_by(own, step->to_column, step->row, height) : map->filled_by(own, step->column, step->to_row, height); };
        const auto is_way = [&](bool is_across) { return map->is_way(step->column, step->row, is_across ? step->to_column : step->column, is_across ? step->row : step->to_row); };
        const bool first = down < 0;   // (which of the two is looked at first)
        if (!(is_free(first) && is_free(!first) && is_way(first) && is_way(!first))) cost = kept((Exact)cost + 20.0f);
    }
    const Square here = square_at(land, self->at.x, self->at.z);
    const Point &way = self->way;
    if (step->column != here.column || step->row != here.row || !(root(((Exact)way.x * way.x + (Exact)way.y * way.y) + (Exact)way.z * way.z) > 9.99999997e-07f)) return cost;
    const Corners to = corners_of(land, (uint32_t)step->to_column, (uint32_t)step->to_row);
    const auto half = [&](int i) -> Vector { return {kept(((Exact)to.at[i + 1].x + to.at[i].x) * 0.5f), 0, ((Exact)to.at[i + 1].z + to.at[i].z) * 0.5f}; };
    const Vector one = half(0), other = half(2);
    const Point left = {kept(self->at.x - (Exact)kept(other.x + one.x) * 0.5f), 0, kept((Exact)self->at.z - kept((other.z + one.z) * 0.5f))};
    const float far_off = kept(root((Exact)left.x * left.x + (Exact)left.z * left.z));
    if (far_off == 0) return cost;
    const Exact length = root(((Exact)way.x * way.x + (Exact)way.y * way.y) + (Exact)way.z * way.z);
    Exact turn = (((Exact)left.z * way.z + (Exact)left.x * way.x) + (Exact)way.y * 0.0f) / (length * far_off);
    uint32_t function = 0xddebc0;   // (its arc cosine, by the game's library)
    __asm__ volatile("call *%1" : "+t"(turn), "+a"(function) : : "ecx", "edx", "memory", "cc");
    return turn >= 0.785398185f ? (Exact)cost + 50.0f : (Exact)cost;
}

// ---- 0xb774b0: whether the straight way from one square to another is open to an animal, on both sides of it, in steps of a fifth of a square ---------------------
Point middle_of(const Corners &corners) {
    const auto half = [&](int i, bool is_kept) -> Vector {
        const Point &a = corners.at[i + 1], &b = corners.at[i];
        const Exact z = (Exact)kept((Exact)a.z + b.z) * 0.5f;
        return {kept(((Exact)a.x + b.x) * 0.5f), ((Exact)a.y + b.y) * 0.5f, is_kept ? (Exact)kept(z) : z};
    };
    const Vector one = half(0, false), other = half(2, true);
    return {kept((Exact)kept(other.x + one.x) * 0.5f), kept((Exact)kept(other.y + one.y) * 0.5f), kept((other.z + one.z) * 0.5f)};
}
bool __thiscall way_open(Walker *self, const WaySquare *from, const WaySquare *to) {
    g_repeats_zzk++;
    BuiltSquares *const map = BuiltSquares::it();
    const int32_t own = standing_at(from->column, from->row);
    const uint32_t height = field(&self->height, 0);
    const LandHeights &land = *land_heights();
    const Point start = middle_of(corners_of(land, (uint8_t)from->column, (uint8_t)from->row)), end = middle_of(corners_of(land, (uint8_t)to->column, (uint8_t)to->row));
    const float step = kept((Exact)land.square_wide * 0.2f);
    const Point &up = at<Point>(0x10f2ea0);
    Point last = start, at = start;
    float left_x, left_z;
    const auto goes_on = [&](Exact x, Exact y, Exact z, float z_kept) {   // a step nearer to the end
        const Exact by = step / (root((z * z_kept + y * y) + x * x) + LEAST_LENGTH);
        const float by_kept = kept(by);
        at = {kept((Exact)kept(by * x) + at.x), kept(y * by_kept + at.y), kept((Exact)z_kept * by_kept + at.z)};
    };
    const auto is_far = [&] {
        const Exact x = (Exact)end.x - at.x, z = (Exact)end.z - at.z;
        left_x = kept(x), left_z = kept(z);
        return root(z * z + x * x) > step;
    };
    const auto is_free = [&](const Point &place, const Square &square) { return !tell<uint8_t>(0x494960, map, field((void *)&place.x, 0), field((void *)&place.z, 0), (uint32_t)square.column, (uint32_t)square.row, own, height); };
    const auto is_way = [&](const Square &a, const Square &b) { return map->is_way(a.column, a.row, b.column, b.row); };
    bool is_open = true;
    const Exact x = (Exact)end.x - at.x, z = (Exact)end.z - at.z;
    goes_on(x, (Exact)end.y - at.y, z, kept(z));
    while (is_far()) {
        const Square before = square_at(land, last.x, last.z), now = square_at(land, at.x, at.z);
        is_open = is_free(at, now) && is_way(before, now);
        if (!is_open) break;
        const Square here = square_at(land, at.x, at.z);
        for (int side = 0; side < 2 && is_open; side++) {   // (across from where it is, not from where it goes)
            const Vector turned = {(Exact)at.y * up.z - (Exact)at.z * up.y, (Exact)at.z * up.x - (Exact)at.x * up.z, (Exact)at.x * up.y - (Exact)at.y * up.x};
            const Vector across = side ? Vector{-turned.x, -turned.y, -turned.z} : turned;
            const float across_z = kept(across.z);
            const Exact by = (Exact)self->wide * 0.6f / (root(((Exact)across_z * across_z + across.y * across.y) + across.x * across.x) + LEAST_LENGTH);
            const Point beside = {kept((Exact)kept(by * across.x) + at.x), 0, kept(by * across_z + at.z)};
            const Square there = square_at(land, beside.x, beside.z);
            is_open = is_free(beside, there) && is_way(here, there);
        }
        if (!is_open) break;
        last = at;
        goes_on(left_x, (Exact)end.y - at.y, left_z, left_z);
    }
    const Square before = square_at(land, last.x, last.z);
    return map->is_way(before.column, before.row, to->column, to->row) && is_open;
}

// ---- 0xb7ecf0: something left on the ground, where it is level and nothing is there yet ---------------------------------------------------------------------------
void *__fastcall left_on_ground(void *animal) {
    g_repeats_zzk++;
    const float &z = field<float>(of<void *>(0xb448b0, animal), 0x38), &x = field<float>(of<void *>(0xb448b0, animal), 0x30);
    const Square square = square_at(land_made(), x, z);
    if (tell<uint8_t>(0xb9d990, singleton<void *>(0x491140), (uint32_t)square.column, (uint32_t)square.row)) return nullptr;
    float lowest, highest;
    tell(0x8bcf80, (void *)&land_made(), (uint32_t)square.column, (uint32_t)square.row, &lowest, &highest);
    if ((Exact)highest - lowest > 0.5f) return nullptr;
    void *&scenery = at<void *>(0x133a270);
    if (!scenery) {
        if (void *const room = memory(0x178)) tell(0x947720, room, 0u, 0u, 0u);
        if (!(field(scenery, 0x2c) & 1)) of(0x800860, scenery);
    }
    uint32_t found, which;
    if (tell<uint8_t>(0x93da00, scenery, (uint32_t)square.column, (uint32_t)square.row, &found, &which)) return nullptr;
    if (animal) {
        of(0xb44cd0, animal), of(0xb448b0, animal), of(0xb448b0, animal);
        const Point place = *(const Point *)(of<uint8_t *>(0xb448b0, animal) + 0x30);
        if (of(0xb34950, &place)) return nullptr;
    }
    void *const room = memory(0x98);
    return room ? tell<void *>(0xb7e580, room, 0u, 0u, 0u) : nullptr;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb76970[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZK::StepCost", 0xb76970, first_0xb76970, (&step_cost), &g_repeats_zzk);
static const uint8_t first_0xb774b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x01, 0x00, 0x00, 0xa1, 0x8c};
REWRITE("RepeatsZZK::WayOpen", 0xb774b0, first_0xb774b0, (&way_open), &g_repeats_zzk);
static const uint8_t first_0xb7ecf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x8c, 0x82, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZK::LeftOnGround", 0xb7ecf0, first_0xb7ecf0, (&left_on_ground), &g_repeats_zzk);
