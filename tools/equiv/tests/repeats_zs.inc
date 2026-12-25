// Matrices put together (forever/src/rewrite/repeats_zs.cpp).
#if EQUIV_PART == 1
// A skeleton at IC_SELF with bones at 0x11000, each after its parent, and motions that move some of them.
static void put_bones(Rng &r) {
    au_fresh(r, 0x12000);
    U *const self = arena<U>(IC_SELF);
    self[1] = (U)r.range(0, 2), self[2] = ic_p(AU_A), self[4] = ic_p(0x11000);
    au_floats(r, 0x11000, 0x11000 + 6 * 0x60, 2);
    for (U i = 0; i < 6; i++) {
        *arena<int>(0x11050 + i * 0x60) = r.range(0, 5) ? r.range(0, (int)i) - 1 + (i > 1 && r.range(0, 1)) : -1;
        if (*arena<int>(0x11050 + i * 0x60) >= (int)i) *arena<int>(0x11050 + i * 0x60) = (int)i - 1;
        *arena<U>(0x11054 + i * 0x60) = (r.range(0, 1) ? 0 : (U)r.range(0, 2)) | (r.range(0, 4) ? 0 : 1u << r.range(8, 14));
    }
    for (U m = 0; m < 2; m++) {
        *arena<U>(AU_A + m * 4) = ic_p(AU_A + 0x20 + m * 0x10), *arena<U>(AU_A + 0x24 + m * 0x10) = (U)r.range(0, 3), *arena<U>(AU_A + 0x2c + m * 0x10) = ic_p(AU_B + m * 0x40);
        for (U t = 0; t < 3; t++) {
            U *const track = arena<U>(AU_B + m * 0x40 + t * 0x14);
            const U keys = AU_C + (m * 3 + t) * 0x60;
            track[0] = (U)r.range(1, 5), track[1] = (U)r.range(0, 3), track[2] = ic_p(keys), track[3] = (U)r.range(0, 3), track[4] = ic_p(keys + 0x30);
            au_floats(r, keys, keys + 0x60, 3);
        }
    }
    *arena<U>(0x60) = (U)r.range(1, 5);
}
// A device at IC_SELF, its views at AU_A, up to eight wishes at 0x10a00, its numbers at 0x11000.
static void put_shader(Rng &r) {
    au_fresh(r, 0x12000);
    const auto at = [](U where) { return arena<U>(IC_SELF + where); };
    for (U k : {0x1cacu, 0x1cb0u, 0x1cb4u, 0x1cb8u, 0x1cbcu, 0x1cc0u}) *at(k) = r.range(0, 2) ? 0 : r.range(0, 1) ? 1u << r.range(0, 4) : (U)r.range(0, 15);
    *arena<uint8_t>(IC_SELF + 0x4e8) = r.range(0, 2) == 0;
    *at(0x2138) = ic_p(AU_A), *at(0x2140) = ic_p(0x10800), *at(0x2134) = ic_p(0x10840), *at(0x2144) = ic_p(0x10880), *at(0x2198) = ic_p(0x11000), *at(0x1cc8) = ic_p(0x109c0), *at(0x24c) = ic_p(0x10b00);
    au_floats(r, AU_A, AU_A + 0x1d0, 2), au_floats(r, 0x10880, 0x10880 + 0xc0, 9);
    for (U i = 0; i < 8; i++) *at(0x2100 + i * 4) = ic_p(0x10c00 + (i & 3) * 0x80);
    for (U i = 0; i < 4; i++) au_floats(r, 0x10c08 + i * 0x80, 0x10c80 + i * 0x80, 9), *arena<U>(0x10c00 + i * 0x80) = (U)r.range(0, 2);
    au_floats(r, IC_SELF + 0x6bc, IC_SELF + 0x6f0, 9), *at(0x6b0) = r.range(0, 1) ? 5 : 3;
    *arena<uint8_t>(0x10811) = (uint8_t)r.range(0, 1), *arena<U>(0x10830) = r.range(0, 1) ? ic_p(AU_D) : 0;
    *arena<float>(0x10824) = r.real(0, 50), *arena<float>(0x10848) = r.real(0, 1);
    U *const shader = arena<U>(0x109c0);
    shader[4] = (U)r.range(0, 8), shader[5] = ic_p(0x10a00), shader[6] = (U)r.range(0, 60) | (U)r.range(0, 70) << 16;
    for (U i = 0; i < 8; i++) {
        uint16_t *const wish = arena<uint16_t>(0x10a00 + i * 8);
        wish[0] = (uint16_t)r.range(0, 19), wish[1] = (uint16_t)r.range(0, 3), wish[2] = (uint16_t)r.range(0, 60), wish[3] = (uint16_t)r.range(0, 4);
    }
    rpq_table(0x10b00, AU_T, {AUV(0x178, 7000e00, AuAny, AuX, AuW, AuW, AuW, AuW)});
    *arena<U>(0x60) = (r.next() & ~0xffu) | (U)(r.range(0, 2) == 0);
    (float &)rpv_global(0x10f3440) = r.real(0.5f, 900);
}
#else
    au_tests({
        {0xcc76c0, put_bones, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {}, {}, 20000},
        {0xc91780, put_shader, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {AU(bddc00, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x10f3440}, 40000},
    });
#endif
