// Long functions of sums once more (forever/src/rewrite/repeats_zq.cpp).
#if EQUIV_PART == 1
static void sum_strip(Rng &r) {
    au_fresh(r);
    rpq_table(AU_A, AU_T, {AUV(0x24, 7000c00, AuAny, AuW, AuOut<16>, AuW), AUV(0x30, 7000c01, AuUpTo<4>, AuW)});
    *arena<uint8_t>(AU_A + 0x8b) = (uint8_t)r.range(0, 3);
    *arena<U>(IC_SELF) = ic_p(0x10800 - 0x200), *arena<U>(IC_SELF + 8) = (U)r.range(0, 5);
    U *const a = arena<U>(0x60);
    a[0] = r.next(), a[1] = (U)r.range(0, 3), a[2] = (U)r.range(0, 3);
}
static void sum_matrix(Rng &r, U at) {   // axes across each other, or anything
    au_floats(r, at, at + 0x40, 2);
    if (r.range(0, 1)) {
        const float turn = r.real(-3, 3);
        const float rows[9] = {cosf(turn), 0, sinf(turn), 0, 1, 0, -sinf(turn), 0, cosf(turn)};
        for (U i = 0; i < 9; i++) *arena<float>(at + i / 3 * 0x10 + i % 3 * 4) = rows[i];
    }
}
static void sum_handle(Rng &r) {
    au_fresh(r), sum_matrix(r, IC_SELF + 0x10), sum_matrix(r, AU_B);
    *arena<U>(IC_SELF + 0x58) = ic_p(AU_A), *arena<float>(AU_A + 0x198) = r.real(0.1f, 6), *arena<U>(AU_A + 0x1a0) = r.range(0, 7) ? 2 : 4;
    au_floats(r, 0x60, 0xc0, 3);
    // an eye some way off, and mostly a look at a point of the handle: near an arrow, on a square
    const U m = IC_SELF + 0x10;
    const int on = r.range(0, 2);
    float to[3], part[3];
    for (int k = 0; k < 3; k++) part[k] = r.range(0, 1) ? 0 : r.real(0, 0.6f);
    part[on] = r.range(0, 1) ? 0.875f + r.real(-0.15f, 0.15f) : r.real(0, 0.6f);
    float length = 0;
    for (U i = 0; i < 3; i++) {
        to[i] = *arena<float>(m + 0x30 + i * 4);
        for (U k = 0; k < 3; k++) to[i] += *arena<float>(m + k * 0x10 + i * 4) * part[k] * *arena<float>(AU_A + 0x198);
        *arena<float>(0x70 + i * 4) *= 3, to[i] -= *arena<float>(0x70 + i * 4), length += to[i] * to[i];
    }
    if (r.range(0, 5)) for (U i = 0; i < 3; i++) *arena<float>(0x60 + i * 4) = to[i] / sqrtf(length);
    if (r.range(0, 30) == 0) for (U i = 0; i < 3; i++) *arena<float>(0x60 + i * 4) = 0;
    *arena<U>(0xc0) = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
static void sum_square(Rng &r) {
    sum_handle(r);
    const U on = (U)r.range(0, 2);
    for (U i = 0; i < 3; i++) for (U k = 0; k < 3; k++) *arena<U>(0x80 + i * 0x10 + k * 4) = *arena<U>(IC_SELF + 0x10 + (on + i) % 3 * 0x10 + k * 4);
}
static void sum_axes(Rng &r) {
    au_fresh(r), au_floats(r, AU_A, AU_A + 0x40, 9);
    *arena<U>(IC_SELF + 0x1a0) = (U)r.range(0, 5);
    au_floats(r, AU_B, AU_C + 0x180, 9), *arena<U>(AU_B + 0x48) = r.range(0, 1) ? ic_p(AU_C) : 0;
    rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(AU_B) : 0;
}
static void sum_guide(Rng &r) {
    au_fresh(r), au_floats(r, IC_SELF + 0x2f0, IC_SELF + 0x370, 5);
    if (r.range(0, 1)) for (U p = 0; p < 8; p++) *arena<float>(IC_SELF + 0x2fc + p * 0x10) = 1;
    *arena<uint8_t>(IC_SELF + 0x370) = (uint8_t)r.range(0, 1), *arena<U>(IC_SELF + 0x39c) = (U)r.range(0, 5);
}
static void sum_thrown(Rng &r) {
    au_fresh(r), au_floats(r, AU_B, AU_B + 0x200, 3), au_floats(r, AU_D, AU_D + 0x40, 3);
    *arena<U>(IC_SELF + 0x4c) = r.range(0, 7) ? ic_p(0x60) : 0, *arena<U>(0x60) = ic_p(0x70), *arena<U>(0x68) = ic_p(AU_B), *arena<U>(0x70) = r.range(0, 1) ? ic_p(0x80) : 0;
    *arena<U>(AU_B + 0xc) = (U)r.range(0, 8), *arena<float>(AU_B + 0x10) = r.real(-0.5f, 1.5f);
    *arena<U>(IC_SELF + 0x5c) = ic_p(AU_C);
    rpq_table(AU_A, AU_T, {AUV(0xb0, 7000c02, AuAny, AuW, AuW, AuW), AUV(0xb4, 7000c03, AuAt<AU_D>, AuW, AuW)});
}
static U __thiscall sum_settings(U, const U *picture, const U *by, const U *shade, const U *on, const U *deep, U, U, U, U, U, U, U, U, U, U, U) {
    h6_note<0xc9d0f0>(*picture, *by, *shade), rpx_words<0xc9d0f0, 16>(on), rpx_words<0xc9d0f0, 16>(deep);
    return dev_next();
}
#else
    au_tests({
        {0x434070, sum_strip, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; },
         {AUC(40a010, AuAny), AU(71b370, AuMaybe<AU_A>, AuW, AuW, AuW), AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW)}, {}, 12000},
        {0x9eea50, sum_axes, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(AU_A), arena<void>(0x100)), 0u; }, {AUC(a63450, AuAt<AU_B>)}, {0x13429a8}, 5000},
        {0x9f1fa0, sum_square, [](void *fn) {
             return ((void(__thiscall *)(void *, void *, void *, void *, void *, void *, void *, void *, void *))fn)(AU_SELF, arena<void>(0x80), arena<void>(0x90), arena<void>(0xa0), arena<void>(IC_SELF + 0x10), arena<void>(0x60), arena<void>(0x70), arena<void>(0x100), arena<void>(0x110)), 0u;
         }, {}, {}, 20000},
        {0x9f21d0, sum_handle, [](void *fn) {
             return ((U(__thiscall *)(void *, void *, void *, void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x60), arena<void>(0x70), arena<void>(0x100), arena<void>(0x110), arena<void>(0x120), *arena<U>(0xc0));
         }, {}, {}, 30000},
        {0x4bc500, sum_guide, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {AU(843c30, AuAny, AuW, AuOut<3>), AUC(481560, AuAt<AU_A>), AU(481620, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW)}, {}, 8000},
        {0xc9d530, sum_thrown, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_A)) & 0xff; },
         {AU(bfc470, AuAny, AuW), {0xc9d0f0, (void *)sum_settings}}, {}, 8000},
    });
#endif
