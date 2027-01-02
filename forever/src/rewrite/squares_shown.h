// Small squares drawn all about whoever looks, each two triangles: corners in the card's memory, a box that goes along with the one who looks (for repeats_zzzzzzzzz.cpp on).
#pragma once
#include "card_buffers.h"
#include "drawn_alike.h"
#include "exact_math.h"

namespace {
struct Point { float x, y, z; };
struct SquareCorner {
    float x, y, z;
    uint32_t colour, u, v;
    enum : uint32_t { KIND = 0x1201 };
};
inline float halfway(float v) { return kept((Exact)v * 0.5f); }
inline float box_at(Exact place, float size) { return kept(below(kept(place / size)) * size); }   // where the box begins that it is in
// what has gone out at one side of the box comes in at the other
inline Exact back_in(Exact v, float from, float to) { return v < from ? to - (from - v) : v > to ? v - to + from : v; }
inline uint32_t colour_bytes(uint32_t shows, Exact red, Exact green, Exact blue) {
    const auto channel = [](Exact v) { return (uint32_t)whole(v * 255.0f); };
    return ((shows << 8 | channel(red)) << 8 | channel(green)) << 8 | channel(blue);
}
// the numbers of a square's corners, from this one on
inline uint16_t *square_numbers(uint16_t *to, int32_t first) {
    static constexpr uint8_t TWO_TRIANGLES[] = {0, 1, 2, 2, 1, 3};
    for (const uint8_t corner : TWO_TRIANGLES) *to++ = (uint16_t)(first + corner);
    return to;
}
void squares_drawn(void *corners, void *numbers) {
    enum : uint32_t { ALL_THERE_IS = 0x40000000 };
    void *const shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, corners, numbers, ALL_THERE_IS, 0, 0, 0, 0, 0, 0);
    ask(at<void *>(SCREEN), 0x44, shape);
    if (!--field<uint16_t>(shape, 4)) ask(shape, 4);
}
inline void plainly_pictured(uint32_t picture) {
    enum : uint32_t { HOW_SHOWN = 0x13d0e34 };
    ask(at<void *>(SCREEN), 0xac, picture, at<uint32_t>(HOW_SHOWN));
}
}   // namespace
