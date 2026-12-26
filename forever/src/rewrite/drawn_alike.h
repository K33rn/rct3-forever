// Drawing many things of a kind: how long it takes, those that look alike together (for the repeats_*.cpp files from repeats_zzzzi.cpp on).
#pragma once
#include "references.h"

namespace {

enum : uint32_t { SCREEN = 0x13d0db8 };
template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }

// how long the drawing of a kind of thing takes
struct Timed {
    uint32_t its;
    enum : uint32_t { NOW = 0x12f0058, TIMES = 8, WHICH = 0x328, SINCE = 0x330, BEFORE = 0x350, IS_ON = 0x354 };
    static uint64_t time() { return called<uint64_t>(0x4363d0); }
    explicit Timed(uint32_t which) : its(which) {
        if (!(at<uint8_t>(its + IS_ON) & 1)) of(0x46fc00, &at(its));
        at(NOW) = its;
        at<uint64_t>(its + SINCE) = time();
    }
    ~Timed() {
        uint64_t &all = at<uint64_t[]>(its + TIMES)[at(its + WHICH)];
        const uint64_t now = time();
        all += now - at<uint64_t>(its + SINCE);
        if (!(at<uint8_t>(its + IS_ON) & 1)) of(0x46f990, &at(its));
        at(NOW) = at(its + BEFORE);
    }
};
enum Placed : uint32_t { OF_WORLD = 0, OF_VIEW = 2 };
void placed_as(void *device, uint32_t which, const void *how) { ask(device, 0xb8, which, how); }
void not_moved() {   // (drawn where it is)
    alignas(16) float still[16];
    for (uint32_t i = 0; i < 16; i++) still[i] = i % 5 ? 0 : 1;
    placed_as(at<void *>(SCREEN), OF_WORLD, still);
}
void view_as_before(uint32_t how) {
    enum : uint32_t { VIEW = 0x1400240, CAMERA = 0x1400160, IS_OLD = 0x1400304, IS_KNOWN = 0x14002fc };
    at<uint8_t>(IS_OLD) |= how;
    void *const device = at<void *>(SCREEN);
    at(IS_KNOWN) = 0;
    of(0xcd75c0, &at(CAMERA));
    placed_as(device, OF_VIEW, &at(VIEW));
}

enum : int32_t { MOST_POINTS = 0x2710, MOST_CORNERS = 0x3a98 };   // (what is drawn at once)
struct Meshes {   // what is to be drawn, those that look alike together
    uint8_t *drawer;
    uint8_t *const *all;
    int32_t start, i;
    template <class F> void drawn(F draws) {   // those from the first not drawn yet to the one before this
        if (i > start) draws(all + start, i - start);
        start = i;
    }
};
}   // namespace
