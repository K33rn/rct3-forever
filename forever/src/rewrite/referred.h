// Going through what things refer to, for the repeats_*.cpp files from repeats_zzzt.cpp on: the parts by name, a coaster's pieces, members of a
// thing let go of when it ends.
#pragma once
#include "exact_math.h"
#include "references.h"

namespace {

enum Part : uint32_t {
    ATTRACTION = 0x130b5c8, PLACED = 0x130bbec, DISPLAY = 0x1310f90, TRAIN = 0x12f5544, RIDE = 0x12f54e0, PIECE = 0x12f5608, LINE = 0x12f5638, CAR = 0x12f537c, RIDER = 0x12f50d4,
    PERSON = 0x1309020, ANIMAL = 0x13ce968, SEAT = 0x12f4e84, POOL_TILE = 0x13ce3bc, MESH = 0x13ce450, GROUP = 0x13cee84
};
template <uint32_t ID> uint8_t *other(void *self, uint32_t at) { return reference(self, at).its<ID>(); }

uint8_t *piece_after(void *piece) { return other<PIECE>(piece, 0x174); }
uint8_t *piece_before(void *piece) { return other<PIECE>(piece, 0x158); }

// a part of an object that nothing refers to here
uint8_t *part_in(void *object, uint32_t id) {
    struct { uint32_t unknown[3]; void *object; } handle = {{}, object};
    return (uint8_t *)find_interface((uint8_t *)&handle, (const int32_t *)id);
}

void deleted(void *thing) { if (thing) ask(thing, 0, 1u); }
void reference_gone(void *self, uint32_t offset) { of(0x40f730, (uint8_t *)self + offset); }
void made_known(void *thing) { if (!(in(thing, 0x2c) & 1)) of(0x800860, thing); }   // (once)
template <uint32_t N> void tables_set(void *self, const uint32_t (&all)[N][2]) {   // a class's own, {where, which}
    for (uint32_t i = 0; i < N; i++) in(self, all[i][0]) = all[i][1];
}
}   // namespace
