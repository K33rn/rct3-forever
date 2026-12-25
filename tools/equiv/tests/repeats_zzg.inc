// A reaching chain, the water's edges, a track's ends, and where a thing stands (forever/src/rewrite/repeats_zzg.cpp).
#if EQUIV_PART == 1
static void turned_rows(Rng &r, float *rows) {   // three rows of four, square to one another
    const float a = r.real(-3, 3), b = r.real(-3, 3), c = r.real(-3, 3), ca = cosf(a), sa = sinf(a), cb = cosf(b), sb = sinf(b), cc = cosf(c), sc = sinf(c);
    const float all[3][3] = {{ca * cb, ca * sb * sc - sa * cc, ca * sb * cc + sa * sc}, {sa * cb, sa * sb * sc + ca * cc, sa * sb * cc - ca * sc}, {-sb, cb * sc, cb * cc}};
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) rows[i * 4 + k] = all[i][k];
}
static void chain_scene(Rng &r) {
    au_fresh(r);
    const U count = (U)r.range(0, 5);
    *arena<U>(0x104) = count;
    float at[3] = {r.real(-20, 20), r.real(-20, 20), r.real(-20, 20)};
    for (U i = 0; i < 6; i++) {
        float *const joint = arena<float>(AU_A + i * 0xb0);
        turned_rows(r, joint + 4), turned_rows(r, joint + 0x14);
        for (int k = 0; k < 3; k++) joint[0x10 + k] = r.real(-3, 3), joint[0x20 + k] = at[k], at[k] += r.real(-3, 3);
    }
    const float *const first = arena<float>(AU_A + 0x80);
    const float far_off = r.range(0, 3) ? 6.0f : 20.0f;
    for (int k = 0; k < 3; k++) arena<float>(0x120)[k] = r.range(0, 1) ? at[k] : first[k] + r.real(-5, 5), arena<float>(0x130)[k] = first[k] + r.real(-far_off, far_off);
    if (r.range(0, 12) == 0) for (int k = 0; k < 3; k++) arena<float>(0x130)[k] = arena<float>(0x120)[k];
}
static void water_edges_scene(Rng &r) {
    au_fresh(r);
    for (U i = 0; i < 3; i++) (float &)rpv_global(0x14002c0 + i * 4) = r.real(-20, 20);
    float *const self = arena<float>(IC_SELF);
    *(U *)self = (U)r.range(0, 6), self[2] = r.real(-9, 0), self[3] = r.real(-9, 0), self[4] = r.real(1, 9), self[5] = r.real(1, 9), self[6] = r.real(-9, 9), self[9] = r.real(0, 2), self[0xb] = r.real(0.2f, 4);
    ((U *)self)[0x10] = ic_p(AU_A + 0x20), ((U *)self)[0x16] = ic_p(0x10800);
    au_floats(r, AU_A, AU_A + 0x100, 2);
}
static void track_piece(Rng &r, U piece) {
    U *const all = arena<U>(piece);
    all[1] = ic_p(AU_D), *arena<U>(AU_D + 0x10) = (U)r.range(1, 5), *arena<U>(AU_D + 0x14) = (U)r.range(1, 5);
    all[6] = r.range(0, 1) ? all[6] | 0x400000 : all[6] & ~0x400000u, all[0xe4 / 4] = (U)r.range(0, 4);
    for (U i = 0; i < 4; i++) {
        const U side = AU_D + 0x40 + i * 0x20, points = 0x10800 + i * 0x100;
        all[i < 2 ? 0xa + i : 0x43 + i - 2] = ic_p(side), *arena<U>(side) = (U)r.range(1, 5), *arena<U>(side + 4) = ic_p(points);
        au_floats(r, points, points + 0x100, 5);
    }
    for (U i = 0; i < 2; i++) {   // (now and then nothing between them)
        if (r.range(0, 9)) continue;
        for (U k = 0; k < 0x100; k += 4) *arena<U>(0x10900 + i * 0x200 + k) = *arena<U>(0x10800 + i * 0x200 + k);
        *arena<U>(AU_D + 0x40 + (i * 2 + 1) * 0x20) = *arena<U>(AU_D + 0x40 + i * 2 * 0x20);
    }
    (float &)rpv_global(0x10f2b30) = r.real(1, 9), (float &)rpv_global(0x10f2b38) = r.real(1, 9);
    U *const how = arena<U>(0x60);
    how[0] = (U)r.range(0, 1) * 0x31, how[1] = (U)r.range(-1, 5), how[2] = (U)r.range(0, 1) * 7, how[3] = (all[6] & 0x400000) && (int)all[0xe4 / 4] >= 2 ? (U)r.range(0, 1) * 3 : 0;
}
static U __thiscall path_heights(U self, float *to, U land) {
    h6_note<0x7001520>(self, land);
    for (int i = 0; i < 4; i++) to[i * 4 + 1] = rpx_float();
    return dev_next();
}
static void stands_scene(Rng &r) {
    au_fresh(r);
    rpq_table(AU_D, AU_T, {{0x24, (void *)&path_heights}});
    const U wide = (U)r.range(1, 6), deep = (U)r.range(1, 6), heights = 0x10800;
    *arena<U>(AU_C + 0x2c) = (U)r.range(0, 3), *arena<U>(AU_C + 0x54) = ic_p(AU_C + 0x80);
    float *const land = arena<float>(AU_C + 0x80);
    arena<uint8_t>(AU_C + 0x84)[0] = (uint8_t)wide, arena<uint8_t>(AU_C + 0x84)[1] = (uint8_t)deep;
    land[3] = r.real(-50, 50), land[4] = r.real(-50, 50), land[5] = 4, land[6] = r.range(0, 3) ? 4 : 5, land[7] = 0.25f, land[8] = 1 / land[6], ((U *)land)[9] = ic_p(heights);
    au_floats(r, heights, heights + 0x400, 9);
    (float &)rpv_global(0x1310e78) = r.range(0, 1) ? 1 : r.real(0.1f, 4);
    U *const thing = arena<U>(AU_A);
    thing[1] = (r.range(0, 4) ? 0x2000u : 0) | (r.range(0, 1) ? 0x800000u : 0) | (thing[1] & 0xff005fff), thing[2] = (U)r.range(0, 9) | (r.range(0, 3) == 0 ? 0xffff0000u : (U)r.range(0, 4) << 16);
    thing[4] = (U)r.range(1, 2), thing[5] = (U)r.range(1, 2);
    if (r.range(0, 1)) thing[4] = thing[5] = 1;
    U *const how = arena<U>(0x60);
    how[0] = (U)r.range(0, (int)wide - 1), how[1] = (U)r.range(0, (int)deep - 1), how[2] = (U)r.range(-9, 9), how[3] = r.range(0, 30) ? (U)r.range(0, 3) : (U)r.range(4, 6), how[4] = (U)r.range(0, 4);
}
#else
    au_tests({
        {0xc23870, chain_scene, [](void *fn) { return (U)(uintptr_t)((void *(__thiscall *)(void *, void *, void *, void *, void *, void *))fn)(AU_SELF, arena<void>(0x60), arena<void>(AU_A), arena<void>(0x100), arena<void>(0x120), arena<void>(0x130)); }, {}, {}, 60000},
        {0x908c00, water_edges_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, {}, {0x14002c0, 0x14002c4, 0x14002c8}, 40000},
        {0xbc8500, [](Rng &r) { au_fresh(r), track_piece(r, IC_SELF); }, [](void *fn) { const U *a = arena<U>(0x60); return (U)(uintptr_t)((void *(__thiscall *)(void *, void *, U, U, U))fn)(AU_SELF, arena<void>(0x100), a[0], a[1], a[3]); }, {}, {0x10f2b30, 0x10f2b38}, 60000},
        {0xbc8aa0, [](Rng &r) { au_fresh(r), track_piece(r, AU_A); }, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, void *, U, U, U, U))fn)(AU_SELF, arena<void>(AU_A), a[1], a[0], a[2], a[3]), 0u; }, {}, {0x10f2b30, 0x10f2b38}, 60000},
        {0x85db30, stands_scene, [](void *fn) { const U *a = arena<U>(0x60); return (U)(uintptr_t)((void *(__fastcall *)(void *, void *, U, U, U, U, U))fn)(arena<void>(0x100), arena<void>(AU_A), a[0], a[1], a[2], a[3], a[4]); },
         {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), AUC(40a010, AuAt<AU_B>), AU(71b370, AuMaybe<AU_D>, AuW, AuIn<3>, AuW)}, {0x1310e78}, 60000},
    });
#endif
