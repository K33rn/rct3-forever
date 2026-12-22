// Triangles put into the card's memory and shown: vertices of 0x24 bytes and numbers of them, three for each triangle.
#pragma once
#include "interfaces.h"

namespace {
inline void *card_vertices(uint32_t count, uint32_t format = 0x1205) { return ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(count, format, 3); }
inline void *card_numbers(uint32_t count) { return ((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(count, 3); }
// (none when it cannot be written to)
template <class T> T *card_opened(void *buffer, uint32_t count) { return ask<T *>(buffer, 8, 0u, count, 0u); }
inline void card_closed(void *buffer) { ask(buffer, 0xc); }
inline void card_dropped(void *buffer) {
    if (!--field<uint16_t>(buffer, 4)) ask(buffer, 0, 1u);
}
// MARKED: it may be marked so while the card is told, when the game does that
template <bool MARKED = false> void card_shown(void *vertices, void *numbers, uint32_t count, uint32_t list) {
    void *const shown = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, vertices, numbers, count, 0, 0, 0, 0, 0, 0);
    if (MARKED && *(uint32_t *)0x1106c88) *(volatile uint8_t *)0x13d3173 = 1;
    ask(*(void **)0x13d0db8, 0x44, shown);
    if (MARKED) *(volatile uint8_t *)0x13d3173 = 0;
    tell(0xcd63a0, (void *)(uintptr_t)list, shown, 1u);
    if (!--field<uint16_t>(shown, 4)) ask(shown, 4);
}
}   // namespace
