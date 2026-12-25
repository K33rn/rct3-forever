// The land's paints, its changes, where a ball meets it, and water between two patches (forever/src/rewrite/repeats_zzm.cpp).
#if EQUIV_PART == 1
static void ground_scene(Rng &r) {   // a land of one, two or four patches
    au_fresh(r);
    const bool is_long = r.range(0, 2) == 0, is_deep = is_long && r.range(0, 1);
    const int wide = is_long && !is_deep ? r.range(31, 38) : r.range(1, 6), deep = is_deep ? r.range(31, 38) : r.range(1, 5);
    U *const self = arena<U>(IC_SELF);
    uint8_t *const bytes = arena<uint8_t>(IC_SELF);
    float *const its = arena<float>(IC_SELF);
    rpq_table(IC_SELF, AU_T, {AUV(0x30, 7001600, AuAny, AuW, AuOut<16>, AuW, AuW)});
    bytes[4] = (uint8_t)wide, bytes[5] = (uint8_t)deep;
    its[3] = r.real(-20, 20), its[4] = r.real(-20, 20), its[5] = r.range(0, 1) ? 4 : r.real(3, 5), its[6] = r.range(0, 1) ? 4 : r.real(3, 5);
    self[9] = ic_p(0x10800);
    for (int i = 0; i < wide * deep; i++) {
        float *const square = arena<float>(0x10800 + (U)i * 0x18);
        for (int k = 0; k < 4; k++) square[k] = r.range(0, 2) ? (float)r.range(0, 3) * 1.5f : r.real(0, 6);
        ((uint8_t *)square)[0x10] = (uint8_t)r.range(0, 4), ((uint8_t *)square)[0x13] = (uint8_t)(r.range(0, 255) | (r.range(0, 1) ? 0xf0 : 0));
    }
    const int patches_wide = (wide + 31) / 32, patches_deep = (deep + 31) / 32;
    bytes[0x3c] = (uint8_t)patches_wide, bytes[0x3d] = (uint8_t)patches_deep, self[0x10] = ic_p(AU_B), self[0x11] = (U)r.range(1, 5), self[0x15] = ic_p(0x12000), self[0x16] = ic_p(AU_D);
    for (int i = 0; i < wide * deep; i++) ((uint8_t *)arena<U>(0x10800 + (U)i * 0x18))[0x10] %= self[0x11];
    for (int j = 0; j < patches_deep; j++)
        for (int i = 0; i < patches_wide; i++) {
            const U n = (U)(j * patches_wide + i), at = AU_B + n * 0x34;
            uint8_t *const patch = arena<uint8_t>(at);
            patch[0] = (uint8_t)(i * 32), patch[1] = (uint8_t)(j * 32), patch[2] = (uint8_t)std::min(i * 32 + 31, wide - 1), patch[3] = (uint8_t)std::min(j * 32 + 31, deep - 1);
            for (U k = 0; k < 2; k++) *arena<U>(at + 0x18 + k * 4) = ic_p(AU_C + k * 0x40), *arena<U>(at + 0x24 + k * 4) = ic_p(0x14000 + k * 0x1800 + n * 0x100);
            *arena<U>(at + 0x2c) = ic_p(0x17000 + n * 0x400);
        }
    for (U k = 0; k < 2; k++) rpq_table(AU_C + k * 0x40, AU_T + 0x100 + k * 0x100, {{0x10, k ? (void *)&au_this<0x7001601, AuAt<AU_C + 0x80>, AuW, AuW> : (void *)&au_this<0x7001602, AuAt<AU_C + 0xc0>, AuW, AuW>}});
    rpq_table(AU_C + 0x80, AU_T + 0x300, {AUV(8, 7001603, AuMaybe<0x18000>, AuW, AuW, AuW, AuW), AUV(0xc, 7001604, AuAny, AuW)});
    rpq_table(AU_C + 0xc0, AU_T + 0x400, {AUV(8, 7001605, AuMaybe<0x1c000>, AuW, AuW, AuW, AuW), AUV(0xc, 7001606, AuAny, AuW)});
    for (U i = 0x14000; i < 0x17800; i += 4) *arena<U>(i) = i * 0x9e3779b1u;
    rpv_global(0x1311614) = ic_p(AU_A);
    for (U i = 0; i < 5; i++) *arena<uint8_t>(AU_A + i * 0x14 + 0x10) = (uint8_t)(r.range(0, 3) ? r.range(1, 255) : 0);
    for (int k = 0; k < 4; k++) its[0x24 + k] = r.real(-1, 1), its[0x2c + k] = r.real(-1, 1);
    U *const a = arena<U>(0x60);
    const int left = r.range(0, wide - 1), top = r.range(0, deep - 1);
    a[0] = (U)left, a[1] = (U)top, a[2] = (U)std::min(wide - 1, std::max(0, left + r.range(-1, 3))), a[3] = (U)std::min(deep - 1, top + r.range(0, 3));
    for (int k = 0; k < 4; k++) a[k] = (a[k] & 0xff) | (U)r.range(0, 0xffff) << 8;
    float *const ball = arena<float>(0x100);
    ball[0] = its[3] + r.real(-3, (float)wide * 4 + 3), ball[1] = r.real(-2, 8), ball[2] = its[4] + r.real(-3, (float)deep * 4 + 3);
    for (int k = 0; k < 3; k++) ball[4 + k] = r.range(0, 6) ? r.real(-6, 6) : 0;
    ball[8] = r.real(0.1f, 2);
}
static U __thiscall ground_square(U land, float x, float z, uint8_t *column, uint8_t *row) {
    U words[2];
    memcpy(words, &x, 4), memcpy(words + 1, &z, 4), h6_note<0x8bcc90>(land, words[0], words[1]);
    const float *const its = arena<float>(IC_SELF);
    const uint8_t *const bytes = arena<uint8_t>(IC_SELF);
    const auto kept_in = [](float v, int most) { return (uint8_t)std::max(0, std::min(most - 1, (int)v)); };
    return *column = kept_in((x - its[3]) / its[5], bytes[4]), *row = kept_in((z - its[4]) / its[6], bytes[5]), dev_next();
}
static U __fastcall ground_touched(const U *start, const U *way, U size, const U *corner, const U *one, const U *other, float *upright, float *when) {
    for (const U *point : {start, way, corner, one, other}) for (int k = 0; k < 3; k++) dev_note(0xcd9840, point[k]);
    dev_note(0xcd9840, size);
    for (int k = 0; k < 3; k++) upright[k] = rpx_float() / 200;
    *when = rpx_float() / 150;
    return (dev_next() & ~0xffu) | (dev_next() % 2);
}
static void waters_scene(Rng &r) {
    au_fresh(r);
    const U few = (U)r.range(1, r.range(0, 1) ? 2 : 4), many = few == 1 ? (U)r.range(1, 17) : few == 2 ? few * (U)r.range(1, 8) + (U)(r.range(0, 9) == 0) : few * (U)r.range(1, 4) + (U)(r.range(0, 9) == 0);
    const bool is_first = r.range(0, 1);
    for (U n = 0; n < 2; n++) {
        const U at = n ? AU_A : IC_SELF, across = is_first == (n == 0) ? many : few;
        U *const water = arena<U>(at);
        water[0] = across, water[1] = across + (U)r.range(0, 2);
        arena<float>(at)[0xc] = r.real(0, 1), arena<float>(at)[0xd] = r.real(0, 1);
        for (U k = 0; k < 4; k++) {
            const U there = 0x10800 + (n * 4 + k) * 0x600;
            water[k ? 0x11 + k : 0x10] = ic_p(there), au_floats(r, there, there + (across * across + across * 5) * 4, 9);
        }
    }
}
#else
    au_tests({
        {0x8c2e10, ground_scene, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {}, {0x1311614}, 10000},
        {0x8c3a10, ground_scene, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {AU(8bfa60, AuAny, AuW, AuW)}, {0x1311614}, 10000},
        {0x8bd5b0, ground_scene, [](void *fn) { return (U)((uint8_t(__thiscall *)(void *, void *, void *, float, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110), *arena<float>(0x120), arena<void>(0x130), arena<void>(0x140)); },
         {{0x8bcc90, (void *)&ground_square}, {0xcd9840, (void *)&ground_touched}}, {0x1311614}, 10000},
        {0x906950, waters_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_A)), 0u; }, {}, {}, 10000},
    });
#endif
