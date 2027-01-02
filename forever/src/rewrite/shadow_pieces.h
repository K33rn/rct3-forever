// The pieces of a shadow, as the repeats_*.cpp files from repeats_zzzzzzzzzw.cpp on know them.
#pragma once
#include "drawn_alike.h"
#include "references.h"

namespace {

struct ShadowPiece {
    float left, front, right, back;
    uint32_t height, square, side;
};
struct Shadow;
struct ShadowSquare {   // (what the land knows of a square: for each side of it, which piece of which shadow is there)
    struct Side { uint32_t unknown; Shadow *its; int32_t which; };
    uint32_t unknown, height;
    Side *sides;
    uint32_t unknown_too;
    static ShadowSquare *all() { return *called<ShadowSquare **>(0x436030); }
};
static_assert(sizeof(ShadowSquare) == 0x10 && sizeof(ShadowSquare::Side) == 0xc);
struct Shadow {
    uint32_t unknown[2];
    float left, front, right, back, on_sheet[4];
    void *sheet, *room;
    uint8_t is_new, is_to_be_drawn;
    uint32_t about[3];
    ShadowPiece *all;
    int32_t *order, many, room_for;

    void known(int32_t which) const {   // (the land knows which of them is its)
        const ShadowPiece &piece = all[which];
        const uint32_t square = piece.square;
        ShadowSquare::all()[square].sides[piece.side].which = which;
    }
    void listed(uint32_t list) {   // (a list to be gone through later)
        enum : int32_t { AT_FIRST = 0x20 };
        struct List { Shadow **all; int32_t room, many; };
        List &those = in<List>(called<void *>(0x436030), list);
        if (those.many >= those.room) tell(0x80ebb0, &those, those.many > 0 ? those.many * 2 : (int32_t)AT_FIRST);
        those.all[those.many] = this;
        those.many++;
    }
};
static_assert(sizeof(ShadowPiece) == 0x1c && __builtin_offsetof(Shadow, sheet) == 0x28 && __builtin_offsetof(Shadow, about) == 0x34 && __builtin_offsetof(Shadow, all) == 0x40 && sizeof(Shadow) == 0x50);
}   // namespace
