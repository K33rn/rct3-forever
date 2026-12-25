// The land's squares and the heights on them, and what is built on each square: what the repeats_*.cpp files share from repeats_zzg.cpp on.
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
template <bool IS_FIRST> Exact height_at(const LandHeights &land, float x, float z) {
    const float across = kept(((Exact)x - land.left) * land.by_wide), down = kept(((Exact)z - land.top) * land.by_deep);
    const float column = kept(below(across)), row = kept(below(down));
    const int32_t c = whole(column), r = whole(row);
    if (c < 0 || r < 0 || c >= land.wide || r >= land.deep) return OFF_THE_LAND;
    const float *const corners = land.squares[land.wide * r + c];
    const Exact z_in = (Exact)down - row, x_in = (Exact)across - column, both = x_in + z_in;
    if (both > 1.0f) {
        const Exact one = (1.0f - x_in) * corners[2], other = (1.0f - z_in) * corners[1], last = (both - 1.0f) * corners[3];
        return IS_FIRST ? (one + other) + last : (last + one) + other;
    }
    return ((1.0f - both) * corners[0] + x_in * corners[1]) + z_in * corners[2];
}

// the land, made and given its size when there is none yet
uint8_t *land_there() {
    uint8_t *volatile &land = at<uint8_t *volatile>(0x1311650);
    if (!land) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        if (!(land[0x2c] & 1)) of(0x800860, land);
        tell(0x8d41b0, land, 90u, 90u);
    }
    return land;
}
const LandHeights &land_made() {
    uint8_t *const it = land_there();
    if (!(it[0x2c] & 1)) of(0x800860, it);
    return *field<const LandHeights *>(it, 0x54);
}
struct Square { uint8_t column, row; };
Square square_at(const LandHeights &land, const float &x, const float &z) {   // (the numbers handed on as they are)
    Square square;
    tell(0x8bcc90, (void *)&land, field((void *)&x, 0), field((void *)&z, 0), &square.column, &square.row);
    return square;
}
// what stands on a square of the park (-1 off it)
int32_t standing_at(int32_t column, int32_t row) {
    uint8_t *const park = singleton<uint8_t *>(0x491140);
    const int32_t wide = field<int32_t>(park, 0x64);
    return column < 0 || row < 0 || column >= wide || row >= field<int32_t>(park, 0x68) ? -1 : field<int32_t>(field<uint8_t *>(park, 0x6c), (uint32_t)(row * wide + column) * 0x18);
}

struct BuiltSquares {   // what is built on each square, found out when first asked for
    uint32_t unknown[2];
    int32_t wide, unknown_two;
    uint16_t *flags;
    uint32_t unknown_three[7];
    float *heights;
    enum : uint16_t { IS_SEEN_THROUGH = 0x40, FILLS = 0x80, IS_MEASURED = 0x100, IS_BUILT_ON = 0x200, IS_LOOKED_AT = 0x400 };

    static BuiltSquares *it() {
        BuiltSquares *const made = at<BuiltSquares *>(0x12f468c);
        return made ? made : singleton<BuiltSquares *>(0x494470);
    }
    // whether a square is filled by one's own, no higher than so
    bool filled_by(int32_t own, int32_t column, int32_t row, float height) {
        const int32_t square = wide * row + column;
        uint16_t &its = flags[square];
        if (!(its & IS_LOOKED_AT)) its |= tell<uint8_t>(0x494920, this, column, row) ? IS_LOOKED_AT | IS_BUILT_ON : IS_LOOKED_AT;
        if (!(its & IS_BUILT_ON) || tell<int32_t>(0x4948d0, this, column, row) != own) return false;
        if (!(its & IS_MEASURED)) its |= IS_MEASURED, heights[square] = kept(tell<Exact>(0x492ed0, this, column, row));
        if (heights[square] > height) return false;
        if (!(its & IS_SEEN_THROUGH)) its |= tell<uint8_t>(0x492730, this, column, row) ? IS_SEEN_THROUGH | FILLS : IS_SEEN_THROUGH;
        return (its & FILLS) != 0;
    }
    bool is_way(int32_t from_column, int32_t from_row, int32_t column, int32_t row) { return tell<uint8_t>(0x493200, this, from_column, from_row, column, row); }
};
static_assert(__builtin_offsetof(BuiltSquares, heights) == 0x30);
// how high something may stand and still be over: a third of a height, up to 1.5
float third_of(float height) {
    const float third = kept((Exact)height * 0.33333f), least = third <= 0 ? 0 : third;
    return 1.5f > least ? least : 1.5f;
}

}   // namespace
