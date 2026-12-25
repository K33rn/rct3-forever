// How a piece of a slide is turned, and the points of its two edges put where they are.
#pragma once
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"

namespace {

template <class T, uint32_t ID> T *part(void *holder) { return (T *)kept_part<ID>(holder); }
struct Point { float x, y, z; };
struct Turned { float rows[3][4]; int32_t turns; };   // (and how often it was turned since its rows were last made square to each other)
void squared(Turned &its, const void *ahead, const void *up) { tell(0xbedac0, &its, ahead, up); }
struct Edge {
    int32_t many;
    struct Bit { Point at; uint8_t unknown[0x18]; } *bits;
};
Turned turned_as(const uint8_t *placed) {
    Turned turned = {};
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) turned.rows[r][c] = field<const float>((void *)placed, 0xf0 + r * 16 + c * 4);
    squared(turned, turned.rows[2], turned.rows[1]);
    return turned;
}
struct Exactly { Exact x, y, z; };
Exactly turned_by(const Turned &its, const Point &by) {
    const auto &[a, b, c] = its.rows;
    const Point last = {kept((Exact)c[0] * by.z), kept((Exact)c[1] * by.z), kept((Exact)c[2] * by.z)};
    const float x = kept((Exact)by.x * a[0] + kept((Exact)b[0] * by.y)), y = kept((Exact)a[1] * by.x + kept((Exact)b[1] * by.y));
    return {(Exact)x + last.x, (Exact)y + last.y, ((Exact)kept((Exact)a[2] * by.x) + (Exact)by.y * b[2]) + last.z};
}

}   // namespace
