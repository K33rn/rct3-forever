// One of the game's texts, with more and more added at its end.
#pragma once
#include "game_text.h"

namespace {
template <class C, uint32_t MAKER, uint32_t ROOM> struct GrowingText : Text {
    using Text::Text;
    const C *chars() const { return (const C *)block->bytes; }
    uint32_t length() const { return block->length; }
    // (copied up to the first zero, but counted whole)
    void add(const C *from, uint32_t count) {
        ((void(__thiscall *)(TextBlock **, uint32_t))ROOM)(&block, block->length + count + 1);   // its own, with room for them
        C *to = (C *)block->bytes + block->length;
        uint32_t k = 0;
        for (; k < count && from[k]; k++) to[k] = from[k];
        to[k] = 0;
        block->length += count;
    }
    void add(const Text &text) { add((const C *)text.block->bytes, text.block->length); }
    void add_made(const char *from) { add(Text(made_by(MAKER, from))); }   // made a text first
    void add_made(uint32_t literal) { add_made((const char *)literal); }     // (one of the game's own)
};
typedef GrowingText<uint16_t, 0xbcf850, 0xbcffe0> GrowingWide;
typedef GrowingText<char, 0xbcfb10, 0xbd02b0> GrowingBytes;
inline void add_c_text(GrowingBytes &to, const char *from) {
    uint32_t n = 0;
    while (from[n]) n++;
    to.add(from, n);
}
}   // namespace
