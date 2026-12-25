// Lights in sight (forever/src/rewrite/repeats_zp.cpp).
#if EQUIV_PART == 1
#define LMP_VIEW AU_C       // six planes, then the lamps' own
#define LMP_SQUARES 0x11000   // the tree: 21 squares
#define LMP_CELLS 0x11400
static void lmp_scene(Rng &r) {
    au_fresh(r, 0x12000);
    for (U p = 0; p < 6; p++) {
        au_floats(r, LMP_VIEW + p * 0x10, LMP_VIEW + p * 0x10 + 0xc, 1);
        *arena<float>(LMP_VIEW + p * 0x10 + 0xc) = r.real(-9, 1.5f);
        if (r.range(0, 5) == 0) *arena<float>(LMP_VIEW + p * 0x10 + (U)r.range(0, 2) * 4) = 0;
    }
    *arena<U>(LMP_VIEW + 0x60) = ic_p(AU_A);
    const auto lamps = [&](U at) { *arena<U>(at) = ic_p(0x10800), *arena<uint8_t>(at + 8) = (uint8_t)r.range(0, 1), *arena<uint8_t>(at + 9) = (uint8_t)r.range(0, 1), *arena<U>(at + 0xc) = ic_p(AU_B); };
    lamps(AU_A), lamps(IC_SELF);
    au_floats(r, AU_B + 0x140, AU_B + 0x14c, 1), au_floats(r, AU_B + 0x160, AU_B + 0x16c, 4), *arena<float>(AU_B + 0x198) = r.real(0, 8), *arena<uint8_t>(AU_B + 0x1a6) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
    if (r.range(0, 9) == 0) *arena<float>(AU_B + 0x140) = *arena<float>(AU_B + 0x148) = 0;
    for (U i = 0; i < 8; i++) {
        const U at = 0x10800 + i * 0x40;
        au_floats(r, at + 0x10, at + 0x1c, 4), *arena<uint8_t>(at + 0x21) = (uint8_t)(r.range(0, 2) ? 0 : r.range(1, 255)), *arena<float>(at + 0x28) = r.real(0, 14);
        *arena<U>(at + 0x2c) = (U)r.range(0, 2), *arena<U>(at + 0x30) = (U)r.range(0, 2) ? 1 : (U)r.range(0, 2), *arena<float>(at + 0x34) = r.real(-1, 1);
        if (r.range(0, 15) == 0) for (U k = 0; k < 12; k += 4) *arena<U>(at + 0x10 + k) = *arena<U>(AU_B + 0x160 + k);
    }
    for (U i = 0; i < 40; i++) {
        const U at = LMP_CELLS + i * 0x20;
        for (U k = 0; k < 3; k++) arena<float>(at)[k] = r.real(-3, 2), arena<float>(at)[k + 3] = arena<float>(at)[k] + r.real(0, 2);
        *arena<U>(at + 0x18) = (U)r.range(0, 7), *arena<U>(at + 0x1c) = r.range(0, 4) ? r.next() | 1 : 0;
    }
    for (U i = 0; i < 21; i++) {
        const U at = LMP_SQUARES + i * 0x1c;
        *arena<U>(at) = i < 5 ? r.next() : r.next() & ~0xfu, *arena<float>(at + 4) = r.real(-3, 0), *arena<float>(at + 8) = r.real(0, 3), *arena<U>(at + 0xc) = (U)r.range(0, 1), *arena<U>(at + 0x10) = (U)r.range(-1, 3), *arena<U>(at + 0x18) = ic_p(LMP_CELLS + (U)r.range(0, 36) * 0x20);
    }
    *arena<U>(IC_SELF + 0x108) = ic_p(LMP_SQUARES);
    au_floats(r, 0x60, 0x70, 4), *arena<U>(0x80) = (r.next() & ~0xffu) | (r.range(0, 3) ? (U)r.range(1, 255) : 0), *arena<U>(0x84) = (U)(r.range(0, 1) ? 0 : r.range(1, 4));
}
#define LMP_STUBS AU(44a120, AuAny, AuW, AuW, AuIn<3>)

// Things in layers: the sorter at AU_A, its lists after it, everything it calls real (the spare parts come from arrays there is room in).
#define LYR_THINGS 0x10100
#define LYR_NEEDS 0x10120
#define LYR_CHUNK 0x11000
#define LYR_SPARE 0x10f00
static U lyr_layer(U i) { return LYR_CHUNK + i * 0x5c; }
static void lyr_empty(U list) { *arena<U>(list) = ic_p(list + 0xc), *arena<U>(list + 4) = 0, *arena<U>(list + 0xc) = 0, *arena<U>(list + 0x10) = ic_p(list); }
static void lyr_add(U list, U node) {   // (to its end)
    const U last = *arena<U>(list + 0x10);
    *arena<U>(node) = ic_p(list + 0xc), *arena<U>(node + 4) = last, *(U *)(uintptr_t)last = ic_p(node), *arena<U>(list + 0x10) = ic_p(node);
}
template <bool IS_OLD> static void lyr_sorter(Rng &r) {
    au_fresh(r, 0x13000);
    const U order = AU_A + (IS_OLD ? 4 : 0);
    lyr_empty(order);
    *arena<int32_t>(order + 0x18) = r.range(0, 3) ? r.range(0, 5) : 0x40000001 - r.range(0, 3), *arena<U>(order + 0x1c) = 0, *arena<U>(order + 0x20) = (U)r.range(0, 9);
    for (U i = 0; i < 16; i++) *arena<U>(0x10800 + i * 4) = ic_p(0x10a00 + i * 0xc);
    for (U i = 0; i < 64; i++) *arena<U>(0x10880 + i * 4) = ic_p(0x10b00 + i * 0xc), *arena<U>(lyr_layer(i) + 0x58) = ic_p(lyr_layer(i));
    for (U i = 0; i < 16; i++) *arena<U>(0x10f80 + i * 4) = ic_p(lyr_layer(i));
    const auto spare = [&](U at, U all, U room) { *arena<U>(at) = ic_p(all), *arena<U>(at + 4) = (U)r.range(0, 2), *arena<U>(at + 8) = room; };
    spare(LYR_SPARE + 0xc, 0x10f80, 16), spare(LYR_SPARE + 0x18, 0x10880, 64), spare(LYR_SPARE + 0x24, 0x10800, 16);
    if (!IS_OLD) spare(AU_A + 0x3c, 0x10880, 64), spare(AU_A + 0x48, 0x10800, 16), *arena<U>(AU_A + 0x34) = *arena<U>(AU_A + 0x38) = ic_p(LYR_CHUNK);
    *arena<U>(LYR_CHUNK + 0x1700) = (U)r.range(0, 2), *arena<U>(LYR_CHUNK + 0x1704) = 0;
    rpv_global(0x133b4d4) = ic_p(LYR_SPARE), rpv_global(0x133b504) = (U)r.range(-1, 40), rpv_global(0x1103bd8) = (U)r.range(-1, 40);
}
template <bool IS_OLD> static void lyr_scene(Rng &r) {
    lyr_sorter<IS_OLD>(r);
    lyr_empty(LYR_THINGS), lyr_empty(LYR_NEEDS);
    const int things = r.range(0, 5) ? r.range(2, 10) : r.range(0, 2);
    int place[10];   // each comes after those before it here, however the list has them
    for (int i = 0; i < 10; i++) place[i] = i;
    for (int i = 9; i > 0; i--) std::swap(place[i], place[r.range(0, i)]);
    for (int i = 0; i < things; i++) {
        const U at = 0x10200 + (U)i * 0x20, node = at + (IS_OLD ? 0xc : 4);
        *arena<U>(node + 8) = ic_p(at), lyr_add(LYR_THINGS, node);
    }
    if (things < 2) return;
    const int needs = r.range(0, 7) ? r.range(1, 14) : 0;
    bool is_known[100] = {};   // (the game stops at a need that is there twice)
    for (int i = 0; i < needs; i++) {
        int a = r.range(0, things - 1), b = r.range(0, things - 2);
        if (b >= a) b++;
        if (r.range(0, 2) == 0) b = a + 1 < things ? a + 1 : a - 1;
        if (place[a] > place[b]) std::swap(a, b);
        if (std::exchange(is_known[a * 10 + b], true)) continue;
        const U at = 0x10600 + (U)i * 0xc;
        *arena<U>(0x10400 + (U)i * 8) = ic_p(0x10200 + (U)a * 0x20), *arena<U>(0x10404 + (U)i * 8) = ic_p(0x10200 + (U)b * 0x20);
        *arena<U>(at + 8) = ic_p(0x10400 + (U)i * 8), lyr_add(LYR_NEEDS, at);
    }
}
template <bool IS_OLD> static void lyr_layers(Rng &r) {   // layers already in some order
    lyr_sorter<IS_OLD>(r);
    const U count = (U)r.range(2, 9), order = AU_A + (IS_OLD ? 4 : 0);
    U spare = 0;
    for (U i = 0; i < count; i++) {
        const U at = lyr_layer(i);
        lyr_empty(at), lyr_empty(at + 0x20), lyr_empty(at + 0x38);
        *arena<int32_t>(at + 0x18) = *arena<int32_t>(order + 0x18) - r.range(0, 2), *arena<U>(at + 0x1c) = r.range(0, 5) ? i : (U)r.range(-1, 9);
        for (int k = r.range(0, 3); k > 0; k--) {
            const U node = 0x10b00 + spare++ * 0xc;
            *arena<U>(node + 8) = ic_p(lyr_layer((U)r.range(0, (int)count - 1))), lyr_add(at + 0x38, node);
        }
        lyr_add(order, at + 0x50);
    }
    const U it = (U)r.range(0, (int)count - 1), target = (it + (U)r.range(1, (int)count - 1)) % count;
    *arena<U>(0x60) = ic_p(lyr_layer(it)), *arena<U>(0x64) = ic_p(lyr_layer(target));
    if (r.range(0, 1)) *arena<U>(order + 0x1c) = ic_p(lyr_layer((U)r.range(0, (int)count - 1)));
}
static U lyr_sorted(void *fn) { return ((void(__thiscall *)(void *, void *, void *))fn)(arena<void>(AU_A), arena<void>(LYR_THINGS), arena<void>(LYR_NEEDS)), 0u; }
static U lyr_moved(void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(arena<void>(AU_A), *arena<U>(0x60), *arena<U>(0x64)) & 0xff; }
#define LYR_GLOBALS {0x133b4d4, 0x133b504, 0x1103bd8}
#else
    au_tests({
        {0x44a320, lmp_scene, [](void *fn) { return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, *arena<U>(0x84), 1, 2, 3), 0u; }, {LMP_STUBS}, {}, 20000},
        {0x44a750, lmp_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, void *, U))fn)(arena<void>(LMP_VIEW), arena<void>(0x84), arena<void>(LMP_CELLS), arena<void>(LMP_CELLS + 0xc), *arena<U>(0x80)), 0u; }, {LMP_STUBS}, {}, 20000},
        {0x44b360, lmp_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(arena<void>(LMP_SQUARES), arena<void>(LMP_VIEW), *arena<U>(0x80)), 0u; }, {LMP_STUBS}, {}, 12000},
        {0x44ba10, lmp_scene, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(arena<void>(IC_SELF + 0x100), *arena<U>(0x84), arena<void>(LMP_VIEW)), 0u; }, {LMP_STUBS}, {}, 5000},
        {0x44bd20, lmp_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, U, void *, void *))fn)(arena<void>(IC_SELF + 0x100), arena<void>(LMP_VIEW), *arena<U>(0x84), arena<void>(0x60), arena<void>(0x68)), 0u; },
         {LMP_STUBS, AU(44ba10, AuAny, AuW, AuW, AuW)}, {}, 20000},
        {0x965d90, lyr_scene<true>, lyr_sorted, {}, LYR_GLOBALS, 12000},
        {0x42ca70, lyr_scene<false>, lyr_sorted, {}, LYR_GLOBALS, 12000},
        {0x965bd0, lyr_layers<true>, lyr_moved, {}, LYR_GLOBALS, 12000},
        {0x42c610, lyr_layers<false>, lyr_moved, {}, LYR_GLOBALS, 12000},
    });
#endif
