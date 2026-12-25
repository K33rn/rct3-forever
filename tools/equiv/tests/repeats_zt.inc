// Before a mesh is drawn, and turns between keys (forever/src/rewrite/repeats_zt.cpp).
#if EQUIV_PART == 1
// room from the arena, a new piece each time (how many so far at 0x44)
static U ready_piece() { return ic_p(0x11000 + (*arena<U>(0x44))++ * 0x200); }
static U __thiscall ready_room(U self, U size, U step) { return dev_note(0xbdd860, self), dev_note(0xbdd860, size), dev_note(0xbdd860, step), ready_piece(); }
static U __cdecl ready_made(U size) { return dev_note(0xbcdfc0, size), ready_piece(); }   // (never none: the game goes on as if there was some)
static U __thiscall ready_longer(U self, U many) { return dev_note(0xc774e0, self), dev_note(0xc774e0, many), *(U *)(uintptr_t)(self + 4) = many; }
static U __thiscall ready_key(U self, U times, U count, U *key, float *share) {
    return dev_note(0xbb69e0, self), dev_note(0xbb69e0, times), dev_note(0xbb69e0, count), *key = dev_next() % 3, *share = dev_next() % 4 ? (float)(dev_next() % 1000) / 999.0f : 0, 0;
}
// A device at IC_SELF, a mesh at AU_C.
static void ready_mesh(Rng &r) {
    au_fresh(r, 0x13000);
    const auto at = [](U where) { return arena<U>(IC_SELF + where); };
    *arena<U>(0x44) = 0;
    *arena<uint8_t>(IC_SELF + 0x4c1) = r.range(0, 30) != 0, *at(0x4ec) = r.range(0, 30) ? ic_p(AU_D) : 0;
    U *const mesh = arena<U>(AU_C);
    mesh[0x48 / 4] = r.range(0, 30) != 0, mesh[0x40 / 4] = ic_p(AU_C + 0x80), *arena<uint8_t>(AU_C + 0x90) = r.range(0, 2) ? 0 : 0xff;
    *at(0x20d0) = (U)r.range(0, 4), *at(0x6d0) = r.range(0, 1) ? *at(0x20d0) : (U)r.range(0, 4);
    for (U k = 0x670; k < 0x688; k += 4) *at(k) = r.range(0, 1) ? 0 : r.range(0, 1) ? 1u << r.range(0, 4) : (U)r.range(0, 31) | (U)r.range(0, 1) << 16;
    for (U k = 0x19f0; k < 0x19fc; k += 4) *at(k) = r.range(0, 1) ? ic_p(AU_D + 0x100) : 0;
    // shadows, and layers
    *at(0x510) = r.range(0, 2) ? 0 : ic_p(AU_A), *arena<U>(AU_A + 0xa0) = ic_p(AU_B), *arena<U>(AU_B) = ic_p(AU_B + 0x10), *at(0x1a40) = ic_p(AU_B + 0x20);
    *arena<U>(AU_D + 0xc) = ic_p(AU_D + 0x20), *arena<U>(AU_D + 0x20) = ic_p(AU_D + 0x30);
    *at(0x4f0) = (U)r.range(-1, 3), *at(0x4f4) = (U)r.range(1, 3), *arena<float>(IC_SELF + 0x68c) = r.range(0, 1) ? 1 : r.real(0, 2);
    *at(0x1a60) = ic_p(0x10900), *at(0x1a64) = (U)r.range(0, 8);
    for (U i = 0; i < 10; i++) *arena<U>(0x10900 + i * 4) = ic_p(0x10a00 + i * 0x20), *arena<U>(0x10a10 + i * 0x20) = ic_p(0x10a00 + i * 0x20), *arena<U>(0x10a00 + i * 0x20) = ic_p(0x10a08 + i * 0x20);
    // what the card is told
    *at(0x24c) = ic_p(0x10800), rpq_table(0x10800, AU_T, {AUV(0xe4, 7000e01, AuAny, AuX, AuW, AuW, AuW)});
    for (U k = 0; k < 10; k++) {
        static const U NOW[10] = {0x414, 0x410, 0x428, 0x42c, 0x430, 0x434, 0x438, 0x43c, 0x440, 0x444}, WANTED[10] = {0x690, 0x694, 0x6a4, 0x6a8, 0x6ac, 0x6b0, 0x6b4, 0x6b8, 0x6bc, 0x6c0};
        *at(WANTED[k]) = (U)r.range(0, 9), *at(NOW[k]) = r.range(0, 1) ? *at(WANTED[k]) : (U)r.range(0, 9);
    }
    *at(0x2080) = (U)r.range(0, 60), *at(0x2084) = (U)r.range(0, 60);
    au_floats(r, IC_SELF + 0x6e0, IC_SELF + 0x6d0 + 0x1d0, 2);
    *at(0x17a0) = (U)r.range(0, 4);
    for (U i = 0; i < 4; i++) {
        const U light = IC_SELF + 0x17b0 + i * 0x90;
        au_floats(r, light + 8, light + 0x80, 5), *arena<U>(light) = (U)r.range(0, 2), *arena<uint8_t>(light + 0x80) = r.range(0, 3) != 0;
        for (U k : {8u, 0x18u, 0x28u}) for (U c = 0; c < 3; c++) if (r.range(0, 4)) *arena<float>(light + k + c * 4) = 0;
    }
    rpv_global(0x10f2f04) = r.range(0, 30) != 0, rpv_global(0x10f2f0c) = (U)r.range(0, 1), rpv_global(0x13d3160) = (U)r.range(-1, 4);
}
// A player at IC_SELF of turns at AU_A, all of them at 0x10800, sixteen.
static void ready_turns(Rng &r) {
    au_fresh(r, 0x11000);
    const auto turn = [&](U where) { au_floats(r, where, where + 0x10, 1); };
    for (U i = 0; i < 40; i++) turn(0x10800 + i * 0x10);
    turn(0x60);
    *arena<U>(IC_SELF + 0x10) = ic_p(AU_A), *arena<float>(IC_SELF + 0x34) = r.range(0, 3) ? r.real(0, 1) : 0, *arena<uint16_t>(IC_SELF + 0x3a) = (uint16_t)r.range(0, 4);
    U *const turns = arena<U>(AU_A);
    turns[7] = (U)r.range(3, 5), turns[11] = ic_p(0x10800), turns[15] = r.range(0, 1) ? ic_p(AU_B) : 0, turns[19] = ic_p(AU_C);
    for (U i = 0; i < 3; i++) *arena<uint16_t>(AU_B + i * 4) = (uint16_t)r.range(1, 9), *arena<uint16_t>(AU_B + i * 4 + 2) = (uint16_t)r.range(0, 30);
    if (r.range(0, 7) == 0) for (U i = 1; i < 40; i++) for (U c = 0; c < 4; c++) arena<float>(0x10800 + i * 0x10)[c] = *arena<float>(0x10800 + c * 4) * (i & 1 ? 1 : 0.001f);   // (nearly none at all)
    if (r.range(0, 7) == 0) for (U i = 0; i < 160; i++) *arena<U>(0x10800 + i * 4) = 0;   // (none)
    if (r.range(0, 15) == 0) for (U k = 0x60; k < 0x70; k += 4) *arena<U>(k) = 0;
    *arena<U>(0x70) = (U)r.range(0, 2), *arena<float>(0x74) = r.real(0, 1), *arena<U>(0x78) = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
#else
    au_tests({
        {0xbb88a0, ready_turns, [](void *fn) { return ((void(__thiscall *)(void *, void *, U, U, U))fn)(AU_SELF, arena<void>(0x60), *arena<U>(0x70), *arena<U>(0x74), *arena<U>(0x78)), 0u; }, {{0xbb69e0, (void *)&ready_key}}, {}, 40000},
        {0xc8e800, ready_mesh, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_C)), 0u; },
         {{0xbdd860, (void *)&ready_room}, {0xbcdfc0, (void *)&ready_made}, {0xc774e0, (void *)&ready_longer}, AU(bdcf60, AuAny, AuW, AuW, AuW), AU(c71aa0, AuAt<0x10700>, AuW), AU(c760f0, AuAny, AuW, AuW),
          AU(c77570, AuAny, AuW, AuW), AU(c775a0, AuAny, AuW, AuW), AU(c8ba70, AuAny, AuW, AuW, AuW, AuW, AuW)},
         {0x10f2f04, 0x10f2f0c, 0x13d3160}, 40000},
    });
#endif
