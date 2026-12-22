// Arithmetic as the game's compiler left it in the FPU: Exact is the FPU's own precision, kept() is where a step is rounded
// to a float, and sums are added in a given order (the last bit depends on both).
#pragma once
#include "rewrite.h"

namespace {
using Exact = long double;

inline float kept(Exact v) {
    volatile float f = (float)v;
    return f;
}
inline Exact root(Exact v) { return __builtin_sqrtl(v); }
inline int32_t whole(Exact v) {   // as the FPU rounds
    int64_t n;
    __asm__("fistpll %0" : "=m"(n) : "t"(v) : "st");
    return (int32_t)n;
}
inline Exact below(float v) {   // the whole number at or below
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v >= r ? r : r - 1.0f;
}
// (a[i] + a[j]) + a[k], the order written as three digits: 102 is (y + x) + z
template <int ORDER> inline Exact summed(Exact x, Exact y, Exact z) {
    static_assert(ORDER / 100 < 3 && ORDER / 10 % 10 < 3 && ORDER % 10 < 3, "three axes");
    const Exact a[3] = {x, y, z};
    return (a[ORDER / 100] + a[ORDER / 10 % 10]) + a[ORDER % 10];
}
template <int ORDER> inline Exact squared(Exact x, Exact y, Exact z) { return summed<ORDER>(x * x, y * y, z * z); }

// What to multiply a vector by to make it a unit, from its squared length: one step of Newton's method on the bit trick's
// guess. 1 for next to no length.
inline Exact quick_scale(float squared_length, bool length_first = false) {
    if (!(squared_length > 1e-6f)) return 1;
    const union {
        int32_t bits;
        float value;
    } length = {.value = squared_length}, guess = {.bits = 0x5f3759df - (length.bits >> 1)};
    const Exact g = guess.value;
    const Exact off = length_first ? squared_length * g * g : g * g * squared_length;
    return (1.5f - off * 0.5f) * g;
}
}   // namespace
