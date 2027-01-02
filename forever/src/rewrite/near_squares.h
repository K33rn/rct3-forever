// Squares drawn close over the ground: what they are drawn of, and how near (for the repeats_*.cpp files from repeats_zzzzzzzzzs.cpp on).
#pragma once
#include "drawn_alike.h"
#include "references.h"
#include "whereabouts.h"

namespace {

enum : uint32_t { NO_SHADE = 0x13d0e34, OPENED = 8, CLOSED = 0xc, LOOKS = 0xac, LOOKS_PICKED = 0xb0, DRAWS = 0x44 };
void drawn_nearer(uint32_t by) {   // (all that is drawn next, by so much)
    enum : uint32_t { VIEW = 0x1400240, CAMERA = 0x1400160, IS_OLD = 0x1400304, NEARER = 0x14002fc, CAMERA_MADE = 0xcd75c0, SETS = 0xb8, PROJECTION = 2 };
    at<uint8_t>(IS_OLD) |= 1;
    at(NEARER) = by;
    of(CAMERA_MADE, (void *)CAMERA);
    ask(at<void *>(SCREEN), SETS, (uint32_t)PROJECTION, (uint32_t)VIEW);
}
struct Spot { float u, v; };
struct Corner { Place at; Spot on; };
static_assert(sizeof(Corner) == 0x14);

uint32_t first_picture(void *look) {
    enum : uint32_t { PARTS_MANY = 0x30, PARTS = 0x34 };
    const uint32_t *const *const pictures = in<uint16_t>(look, PARTS_MANY) ? *in<const uint32_t *const *const *>(look, PARTS) : nullptr;
    return **pictures;
}
struct PictureLooks {   // (a picture drawn as it is, by whichever way the card has of it)
    uint32_t room[16];
    void *picked;
    explicit PictureLooks(void *look) : PictureLooks(first_picture(look)) {}
    explicit PictureLooks(uint32_t picture) {
        const uint8_t none = 0, *const n = &none;
        picked = tell<void *>(0x431070, room, &picture, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n);
    }
};
}   // namespace
