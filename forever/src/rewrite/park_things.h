// What the park has one of (its money, and what tells all the guests) and the messages the player is told things in. Shared by
// hand9k.cpp and after.
#pragma once
#include "window_layout.h"

namespace {
Window *new_message() {
    void *const p = memory(0x98);
    return p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6a5e20, p, 0, 1, 0) : nullptr;
}
uint8_t *money() {
    const uint32_t m = game(0x1305dd8);
    return m ? (uint8_t *)(uintptr_t)m : ((uint8_t * (__cdecl *)())0x6c1da0)();
}
// what all the guests are told of, made when it is first asked for
uint8_t *everyone() {
    if (!game(0x1306cd0))
        if (void *const p = memory(0xe4)) call<void, uint32_t>(0x7b6180, p, 0);
    return (uint8_t *)(uintptr_t)game(0x1306cd0);
}
}   // namespace
