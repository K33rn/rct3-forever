// Packed values and the C source text they are written out as: shared by DataExport::WriteArrays (hand9.cpp, which explains
// the layout) and DataExport::WriteDefines (hand9c.cpp).
#pragma once
#include "rewrite.h"

namespace {
struct Text9 {
    uint32_t pad0, length, pad8;
    char *chars;
};
struct Export9 {
    const uint16_t *kinds, *declared_kinds;
    const Text9 *const *names, *const *declared_names;
    uint32_t count, declared_count;
};
struct SourceText9 {   // the text being written, one piece after another
    Text9 **out;
    // up to n characters added, made room for first (0xBD02B0: the text may move); a 0 among them ends them early, but the
    // length still grows by n
    void add(const char *s, uint32_t n) {
        ((void(__thiscall *)(void *, uint32_t))0xbd02b0)(out, (*out)->length + n + 1);
        char *const to = (*out)->chars + (*out)->length;
        uint32_t i = 0;
        for (; i < n && s[i]; i++) to[i] = s[i];
        to[i] = 0;
        (*out)->length += n;
    }
    SourceText9 &operator<<(const char *s) {
        uint32_t n = 0;
        while (s[n]) n++;
        add(s, n);
        return *this;
    }
    SourceText9 &operator<<(const Text9 *t) {
        add(t->chars, t->length);
        return *this;
    }
    SourceText9 &operator<<(int32_t number) {   // in the game's way (its _itoa)
        char digits[36];
        return *this << (const char *)((char *(__cdecl *)(int32_t, char *, int))0xde07de)(number, digits, 10);
    }
};
struct Bits9 {   // where the data has been read up to, in bits
    const uint8_t *data;
    uint32_t at;
    void align(uint32_t bits) { at = (at + bits - 1) & ~(bits - 1); }
    int32_t take(uint32_t bits) {
        const uint32_t from = at;
        at += bits;
        if (bits == 1) return (int8_t)data[from >> 3] >> (from & 7) & 1;
        return bits == 8 ? (int8_t)data[from >> 3] : ((const int32_t *)data)[from >> 5];
    }
};
}   // namespace
