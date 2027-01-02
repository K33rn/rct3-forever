// How high the land is at a place (for land_heights.h, and for what includes whereabouts.h, which has its own way to the land).
#pragma once
#include "exact_math.h"
#include "repeats.h"

namespace {
struct LandHeights {
    uint8_t unknown[4], wide, deep, unknown_two[6];
    float left, top, square_wide, square_deep, by_wide, by_deep;
    const float (*squares)[6];   // the heights of each one's four corners first
};
static_assert(__builtin_offsetof(LandHeights, squares) == 0x24);
const LandHeights *land_heights() {
    uint8_t *const land = singleton<uint8_t *>(0x40a090);
    if (!(land[0x2c] & 1)) of(0x800860, land);
    return *(const LandHeights **)(land + 0x54);
}
const float OFF_THE_LAND = -32768.0f;
template <bool IS_FIRST, bool HAS_OWN = false> Exact height_at(const LandHeights &land, float x, float z) {
    const float across = kept(((Exact)x - land.left) * land.by_wide), down = kept(((Exact)z - land.top) * land.by_deep);
    const float column = kept(below(across)), row = kept(below(down));
    const int32_t c = whole(column), r = whole(row);
    if (c < 0 || r < 0 || c >= land.wide || r >= land.deep) return OFF_THE_LAND;
    const float *corners = land.squares[land.wide * r + c];
    if (HAS_OWN)   // (a square may have others instead of its own)
        if (const float *const others = ((const float *const *)corners)[5]) corners = others;
    const Exact z_in = (Exact)down - row, x_in = (Exact)across - column, both = x_in + z_in;
    if (both > 1.0f) {
        const Exact one = (1.0f - x_in) * corners[2], other = (1.0f - z_in) * corners[1], last = (both - 1.0f) * corners[3];
        return IS_FIRST ? (one + other) + last : (last + one) + other;
    }
    return ((1.0f - both) * corners[0] + x_in * corners[1]) + z_in * corners[2];
}
}   // namespace
