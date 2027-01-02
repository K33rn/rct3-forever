// The map of what kind of ground each square is of (for the repeats_*.cpp files from repeats_zzzzzzzzzr.cpp on).
#pragma once
#include "drawn_alike.h"
#include "references.h"

namespace {

struct SquareAt { uint8_t column, row; };
SquareAt square_at(uint8_t *grid, float x, float z) {
    SquareAt its;
    tell(0x8bcc90, grid, x, z, &its.column, &its.row);
    return its;
}
int32_t ground_kind(SquareAt its) {   // (less than none outside the map)
    enum : uint32_t { KINDS = 0x491140, MANY_ACROSS = 0x64, MANY_ALONG = 0x68, ALL = 0x6c, SQUARE = 0x18 };
    uint8_t *const kinds = called<uint8_t *>(KINDS);
    if (its.column >= in<int32_t>(kinds, MANY_ACROSS) || its.row >= in<int32_t>(kinds, MANY_ALONG)) return -1;
    return in<int32_t>(in<uint8_t *>(kinds, ALL), (in(kinds, MANY_ACROSS) * its.row + its.column) * SQUARE);
}
}   // namespace
