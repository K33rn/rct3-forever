// Bodies made of points, pushed apart and out of the faces they run into (forever/src/rewrite/repeats_zzf.cpp).
#if EQUIV_PART == 1
enum : U { SOFT_ONE = AU_A, SOFT_TWO = AU_B, SOFT_NODES = 0x10800, SOFT_CORNERS = 0x14000, SOFT_FACES = 0x1342a00 };
static void soft_body(Rng &r, U body, U which, const float *middle, float large) {
    const U nodes = SOFT_NODES + which * 0x800, pointers = nodes + 0x600, faces = nodes + 0x680, links = nodes + 0x700;
    const int count = r.range(4, 7);
    float low[3] = {1e9f, 1e9f, 1e9f}, high[3] = {-1e9f, -1e9f, -1e9f}, mean[3] = {};
    const float moved[3] = {r.real(-0.5f, 0.5f), r.real(-0.5f, 0.5f), r.real(-0.5f, 0.5f)};
    for (int i = 0; i < count; i++) {
        static const float SIGNS[4][3] = {{1, 1, 1}, {1, -1, -1}, {-1, 1, -1}, {-1, -1, 1}};
        float *const node = arena<float>(nodes + (U)i * 0x80);
        arena<U>(pointers)[i] = ic_p(nodes + (U)i * 0x80), node[0] = r.real(0.5f, 3), node[0x10] = 0;
        for (int k = 0; k < 3; k++) {
            node[4 + k] = middle[k] + (i < 4 ? SIGNS[i][k] : r.real(-1, 1)) * large * r.real(0.7f, 1.3f), node[8 + k] = r.range(0, 30) ? node[4 + k] - moved[k] + r.real(-0.1f, 0.1f) : node[4 + k];
            if (node[4 + k] < low[k]) low[k] = node[4 + k];
            if (node[4 + k] > high[k]) high[k] = node[4 + k];
            mean[k] += node[4 + k] / (float)count;
        }
    }
    static const U FACES[4][3] = {{0, 1, 2}, {0, 3, 1}, {0, 2, 3}, {1, 3, 2}};
    const U turned = r.range(0, 12) ? 0 : 1, start = (U)r.range(0, 2);
    for (U j = 0; j < 4; j++) for (U k = 0; k < 3; k++) arena<U>(faces)[j * 3 + (turned ? 2 - k : k)] = FACES[j][(k + start) % 3];
    float *const f = arena<float>(body);
    U *const w = arena<U>(body);
    f[1] = r.range(0, 3) == 0 ? 1 : r.range(0, 2) ? r.real(0.5f, 3) : r.real(3, 400), f[2] = large * r.real(0.8f, 2.5f), w[3] = ic_p(pointers), w[4] = (U)count, w[0x44 / 4] &= ~1u, w[0x48 / 4] = ic_p(faces), w[0x50 / 4] = r.range(0, 20) ? 4 : (U)r.range(0, 3), w[0x60 / 4] = 0;
    f[0x28 / 4] = r.range(0, 1) ? r.real(0, 0.3f) : r.real(0, 3), f[0x2c / 4] = r.real(0, 2), w[0xa0 / 4] = (U)r.range(0, 1);
    for (U k = 0; k < 3; k++) f[0x1c + k] = low[k], f[0x20 + k] = high[k], f[0x24 + k] = mean[k];
    w[0x14 / 4] = ic_p(links), w[0x18 / 4] = (U)r.range(-1, 4);
    for (U i = 0; i < 4; i++) {
        U *const link = arena<U>(links + 0x20 + i * 0xc);
        arena<U>(links)[i] = ic_p(links + 0x20 + i * 0xc), link[0] = arena<U>(pointers)[r.range(0, count - 1)], link[1] = arena<U>(pointers)[r.range(0, count - 1)], ((float *)link)[2] = r.real(0, 2 * large);
    }
}
static void soft_cutter() {
    U *const all = arena<U>(IC_SELF + 0x30b0);
    for (U i = 0; i < 24; i++) all[i] = ic_p(SOFT_CORNERS + i * 0x300);
    *arena<U>(IC_SELF + 0x50b0) = ic_p(SOFT_CORNERS + 24 * 0x300);
}
static void soft_two(Rng &r) {
    au_fresh(r, 0x19000), soft_cutter();
    const float one[3] = {r.real(-9, 9), r.real(-9, 9), r.real(-9, 9)}, two[3] = {one[0] + r.real(-1.3f, 1.3f), one[1] + r.real(-1.3f, 1.3f), one[2] + r.real(-1.3f, 1.3f)};
    soft_body(r, SOFT_ONE, 0, one, r.real(0.5f, 1.5f)), soft_body(r, SOFT_TWO, 1, two, r.real(0.5f, 1.5f));
    rpv_global(0x13c3110) = (U)r.range(0, 3);
}
static void soft_off_faces(Rng &r) {
    au_fresh(r, 0x19000), soft_cutter();
    const float one[3] = {r.real(-9, 9), r.real(-9, 9), r.real(-9, 9)};
    soft_body(r, SOFT_TWO, 1, one, 1), soft_body(r, SOFT_ONE, 0, one, 1);
    for (U i = 0; i < 4; i++) {   // (some hold on to another body's)
        arena<float>(SOFT_NODES + 0x800 + i * 0x80)[0x10] = r.range(0, 2) ? 0 : r.real(-1, 1);
        if (r.range(0, 2)) arena<U>(SOFT_NODES + 0x720 + i * 0xc)[r.range(0, 1)] = ic_p(SOFT_NODES + 0x800 + (U)r.range(0, 3) * 0x80);
    }
    const U count = (U)r.range(-1, 5);
    rpv_global(0x13cde40) = (U)r.range(0, 3), rpv_global(0x13429e8) = count;
    const bool is_flat = r.range(0, 1);   // all much one way, as the ground is
    for (U i = 0; i < 5; i++) {
        float *const face = (float *)(uintptr_t)(SOFT_FACES + i * 0x40);
        const float turn = r.real(0, 2);
        for (int k = 0; k < 3; k++) {
            const float round = turn + (float)k * 2.1f;
            face[k * 4] = one[0] + sinf(round) * 1.5f + r.real(-0.5f, 0.5f), face[k * 4 + 2] = one[2] + cosf(round) * 1.5f + r.real(-0.5f, 0.5f), face[k * 4 + 1] = one[1] + (is_flat ? r.real(-0.6f, -0.2f) : r.real(-1.5f, 1.5f));
        }
        ((U *)face)[12] = (U)r.range(0, 3);
    }
    *arena<float>(0x60) = r.real(0, 1);
}
#else
    au_tests({
        {0xa705b0, soft_two, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(SOFT_ONE), arena<void>(SOFT_TWO)), 0u; }, {}, {0x13c3110}, 20000},
        {0xa73df0, soft_off_faces, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(SOFT_ONE), arena<void>(0x60)) & 0xff; }, {}, {0x13cde40, 0x13429e8}, 20000},
    });
#endif
