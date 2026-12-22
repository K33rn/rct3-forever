// The game's shared texts: a 16-byte header counting who holds it, its length, its room and its characters (bytes or 16-bit
// ones), each in memory of its own. Text holds one and lets it go at the end of its scope, freeing it with the last holder.
#pragma once
#include "rewrite.h"
#include <stdint.h>

namespace {
struct TextBlock {
    int32_t holders;
    uint32_t length, room;
    union {
        char *bytes;
        uint16_t *wide;
    };
};
inline void let_go(TextBlock *t) {
    if (--t->holders) return;
    ((void(__cdecl *)(void *))0xbce010)(t->bytes);
    ((void(__cdecl *)(void *))0xbce000)(t);
}
// the text kept made another one, what it was let go
inline void text_shared(TextBlock *&text, TextBlock *const &with) {
    if (with == text) return;
    let_go(text);
    text = with;
    text->holders++;
}
// a new header filled in by one of the game's makers (none when there is no memory for it)
inline TextBlock *made_by(uint32_t maker, const void *from) {
    TextBlock *const t = (TextBlock *)((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x10);
    return t ? ((TextBlock * (__thiscall *)(TextBlock *, const void *))(uintptr_t)maker)(t, from) : nullptr;
}
inline TextBlock *wide_text(const char *from) { return made_by(0xbcf850, from); }       // (from C text, widened)
inline TextBlock *wide_text(const uint16_t *from) { return made_by(0xbcf7d0, from); }
inline TextBlock *no_wide_text() { return ((TextBlock * (__fastcall *)(uint8_t)) 0xbd0490)(1); }   // (the shared empty one)
inline TextBlock *wide_or_none(const uint16_t *from) { return from ? wide_text(from) : no_wide_text(); }

struct Text {
    TextBlock *block;
    Text() : block(nullptr) {}
    explicit Text(TextBlock *t) : block(t) {}
    Text(const Text &) = delete;
    Text &operator=(const Text &) = delete;
    ~Text() {
        if (block) let_go(block);
    }
    TextBlock *shared() const {   // for a function that takes the text itself and lets it go
        block->holders++;
        return block;
    }
    TextBlock *handed_over() {
        TextBlock *const t = block;
        block = nullptr;
        return t;
    }
};

// a letter of a text to change or read, the text made its own first (and longer when the letter is past its end)
inline uint16_t &own_letter(TextBlock *&text, uint32_t at) {
    if (text->holders > 1) {
        --text->holders;
        void *const room = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x10);
        text = room ? ((TextBlock * (__thiscall *)(void *, const uint16_t *, uint32_t))0xbcf710)(room, text->wide, text->length) : nullptr;
    }
    if (at >= text->length) {
        ((void(__thiscall *)(TextBlock **, uint32_t))0xbcffe0)(&text, at + 1);
        text->length = at + 1;
    }
    return text->wide[at];
}

// a reference to one of the game's own texts, found by name in the texts table (0x1303CFC)
struct GameTextRef {
    uint32_t room[16];
    const uint16_t *chars;         // (none when there is no such text)
    explicit GameTextRef(const char *name) {
        chars = kept(((void *(__thiscall *)(void *, const char *, uint32_t, uint32_t))0x4040f0)(this, name, 0x1303cfc, 1));
    }
    explicit GameTextRef(const Text &name) {   // (a byte text)
        chars = kept(((void *(__thiscall *)(void *, const Text *, uint32_t, uint32_t))0x410c90)(this, &name, 0x1303cfc, 1));
    }
    GameTextRef(const GameTextRef &) = delete;
    ~GameTextRef() { ((void(__thiscall *)(void *))0xbd1880)(this); }

private:
    static const uint16_t *kept(const void *ref) { return *(const uint16_t *const *)((const uint8_t *)ref + 8); }
};
}   // namespace
