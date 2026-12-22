// What the game's language is called, and whether a text is one of some names.
#pragma once
#include "game_text.h"
#include "interfaces.h"

namespace {
inline bool same_text(TextBlock *const &a, const char *b) {
    const Text other(wide_text(b));
    return tell<int32_t>(0xbce970, (void *)&a, &other.block) == 0;
}
template <int N> bool any_of(TextBlock *const &text, const char *const (&names)[N]) {
    for (const char *const name : names)
        if (same_text(text, name)) return true;
    return false;
}
inline TextBlock *language() {
    TextBlock *now;
    ((void(__fastcall *)(TextBlock **))0x453630)(&now);
    return now;
}
}   // namespace
