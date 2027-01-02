// What a ray meets first of several things, for the repeats_*.cpp files from repeats_zzzzzzzzzg.cpp on.
#pragma once
#include "whereabouts.h"

namespace {

struct Shown { Place least, most; void *its; uint32_t is_shown; };
struct ShownAll { uint32_t unknown[4]; int32_t count; uint32_t unknown_two; const Shown *all; };
static_assert(__builtin_offsetof(ShownAll, all) == 0x18);
struct Line { uint32_t from[4], to[4], looked_for; void *met; float far_off; };   // (with what it met first so far)
static_assert(__builtin_offsetof(Line, met) == 0x24);
struct Ray { const void *from, *way; Line *line; };

bool box_met(const Ray &ray, const Place &least, const Place &most) {
    const Place lower = least, upper = most;
    float unused;
    return ((uint8_t(__fastcall *)(const void *, const void *, const Place *, const Place *, float *))0xcda7f0)(ray.from, ray.way, &lower, &upper, &unused) != 0;
}
template <class F> void met_by(const Ray &ray, void *its, F is_met) {   // (nearer than what it met before)
    Line &line = *ray.line;
    float far_off;
    if (!is_met(its, line, &far_off) || (line.met && !(far_off < line.far_off))) return;
    line.met = its, *(uint32_t *)&line.far_off = *(const uint32_t *)&far_off;
}
template <class F> void first_met(const ShownAll &self, const Ray &ray, uint8_t is_box_first, F is_met) {
    for (int32_t i = 0; i < self.count; i++) {
        const Shown &one = self.all[i];
        if (one.is_shown && (!is_box_first || box_met(ray, one.least, one.most))) met_by(ray, one.its, is_met);
    }
}
uint8_t person_met(void *its, Line &line, float *far_off) {
    enum : uint32_t { KINDS = 0x2ac };
    return line.looked_for & in(its, KINDS) ? tell<uint8_t>(0x7c24b0, its, line.from, line.to, far_off) : 0;
}
uint8_t animal_met(void *its, Line &line, float *far_off) { return tell<uint8_t>(0xb56510, its, line.from, line.to, far_off); }
uint8_t wild_one_met(void *its, Line &line, float *far_off) {   // (by its shape)
    enum : uint32_t { SHAPE = 0x40 };
    return tell<uint8_t>(0xb81f20, of<uint8_t *>(0xb44910, its) + SHAPE, line.from, line.to, far_off);
}
}   // namespace
