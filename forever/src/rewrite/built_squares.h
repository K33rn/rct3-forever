// What is built on each square of the land (for the repeats_*.cpp files that ask it).
#pragma once
#include "exact_math.h"
#include "references.h"

namespace {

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
}   // namespace
