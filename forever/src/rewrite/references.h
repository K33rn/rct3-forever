// What a thing keeps to refer to a part of another object, for the repeats_*.cpp files from repeats_zzzq.cpp on.
#pragma once
#include "interfaces.h"
#include "repeats.h"

namespace {

template <class T = uint32_t> T &in(void *of, uint32_t offset) { return *(T *)((uint8_t *)of + offset); }
const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }

struct Reference {   // the part is found once
    uint32_t kind;
    uint8_t *handle;
    uint8_t unknown8[0xc];
    uint8_t *part;
    uint8_t is_known, unknown19[3];

    template <uint32_t ID> uint8_t *its() { return (uint8_t *)ref_interface<ID>((uint8_t *)this); }
    void let_go() {   // (it refers to nothing from here on)
        forget((uint8_t *)this);
        refer((uint8_t *)this, singleton<uint8_t *>(0x805750));
    }
};
static_assert(sizeof(Reference) == 0x1c);
Reference &reference(void *of, uint32_t offset) { return in<Reference>(of, offset); }

// a piece of a ride, and its design, by what refers to the piece
uint8_t *piece_of(void *of, uint32_t offset) { return reference(of, offset).its<0x130bbec>(); }
uint8_t *design_of(uint8_t *piece) { return reference(piece, 0x94).its<0x130b5c8>(); }

bool is_same(const Text &one, const Text &other) { return tell<int32_t>(0xbce970, (void *)&one, &other) == 0; }
}   // namespace
