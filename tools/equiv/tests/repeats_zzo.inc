// An animal's line looked at, its next step, and its going along with another (forever/src/rewrite/repeats_zzo.cpp).
#if EQUIV_PART == 1
template <U AT> static U __thiscall comrade_turned(float *to, const U *ahead, const U *up) {
    rpx_words<AT, 3>(ahead), rpx_words<0x7001620, 3>(up);
    for (int i = 0; i < 11; i++) if (i % 4 < 3) dev_note(0x7001621, ((U *)to)[i]), to[i] = rpx_float() / 143;
    return dev_next();
}
static U __fastcall comrade_side(const U *a, const U *b) { return rpx_words<0xb2e900, 3>(a), rpx_words<0x7001622, 3>(b), dev_next() % 3 - 1; }
static void comrade_up(Rng &r) { for (U i = 0; i < 3; i++) (float &)rpv_global(0x10f2ea0 + i * 4) = r.range(0, 1) ? (float)(i == 1) : r.real(-1, 1); }
static void line_free_scene(Rng &r) {
    wall_scene(r), comrade_up(r);
    float *const p = arena<float>(0x100);
    for (int k = 0; k < 8; k++) p[k] = r.real(-30, 30);
    for (int k = 8; k < 12; k++) p[k] = r.range(0, 6) ? r.real(-1, 1) : 0;
    if (r.range(0, 9) == 0) p[8] = p[9] = p[10] = 0;
    for (int k = 12; k < 16; k++) p[k] = r.real(0.1f, 4);
    ic_self(0xb8) = (U)r.range(-1, 3), *arena<U>(0x60) = r.next();
}
static void next_step_scene(Rng &r) {
    line_free_scene(r);
    float *const p = arena<float>(0x100);
    for (int k = 16; k < 28; k++) p[k] = r.real(-1, 1);   // (how it is turned)
    for (int k = 28; k < 32; k++) p[k] = r.range(0, 3) ? r.real(-1, 1) : 0;
    if (r.range(0, 3) == 0) p[28] = p[29] = p[30] = 0;
    p[32] = r.real(0, 0.3f), *(U *)&p[33] = (U)r.range(0, 9);
    const U body = 0x200, sizes = AU_D;
    *arena<U>(body + 0xe4) = ic_p(sizes), *arena<U>(sizes + 4) = ic_p(sizes + 0x40), *arena<U>(sizes + 0x50) = ic_p(sizes + 0x80), *arena<U>(sizes + 0x54) = ic_p(sizes + 0xa0);
    for (U k = 2; k < 5; k++) arena<float>(sizes)[k] = r.real(0.2f, 6);
    *arena<float>(sizes + 0x88) = r.real(0, 4), *arena<float>(sizes + 0xa8) = r.real(0.5f, 2);
    (float &)rpv_global(0x10f2934) = r.real(0, 2), (float &)rpv_global(0x10f292c) = r.real(0, 2);
    for (U at : {0xbdu, 0xbeu, 0xc0u, 0xc8u, 0xc9u, 0xfdu}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, at == 0xfd ? 7 : 1) == 1 ? r.range(1, 255) : 0);
    for (U k = 0; k < 3; k++) arena<float>(IC_SELF + 0x90)[k] = r.real(-3, 3);
    if (r.range(0, 9) == 0) for (U k = 0; k < 3; k++) arena<float>(IC_SELF + 0x90)[k] = 0;
    *arena<float>(IC_SELF + 0x74) = r.real(0, 8), ic_self(0xc4) = (U)r.range(27, 33);
}
static U __thiscall comrade_found(U way, U along, float *where, float *ahead, U a, U b) {
    h6_note<0xbcc740>(way, along, a, b);
    for (int k = 0; k < 3; k++) where[k] = rpx_float() / 60, ahead[k] = rpx_float() / 143;
    return dev_next();
}
static U __thiscall comrade_own(U self, U after) { return h6_note<0xb9aae0>(self, after), dev_next() % 5 - 1; }
static void comrade_scene(Rng &r) {
    au_fresh(r);
    rpv_global(0x13ce968) = 0, rpv_global(0x13d01dc) = 1, rpv_global(0x13d01e8) = r.next();
    rsr_ref(r, IC_SELF + 0x118, ic_p(AU_A + 0x40), 0, AU_D), rsr_ref(r, IC_SELF + 0x134, r.range(0, 12) ? ic_p(AU_A) : 0, 0, AU_D + 0x40), rsr_ref(r, IC_SELF + 0x150, r.range(0, 5) ? ic_p(AU_B) : 0, 1, AU_D + 0x80);
    *arena<uint8_t>(IC_SELF + 0x1e4) = r.range(0, 20) == 0, ic_self(0x110) = r.range(0, 1) ? 0 : (U)r.range(0, 3);
    float *const self = arena<float>(IC_SELF);
    self[0x74 / 4] = r.real(0, 9), self[0x1e0 / 4] = r.real(0, 9), self[0x1e8 / 4] = r.real(0, 2), *arena<float>(AU_C + 0xc) = r.range(0, 3) ? r.real(9, 12) : r.real(0, 9);
    float *const body = arena<float>(0x200), *const its = arena<float>(AU_T), *const other = arena<float>(AU_C + 0x100);
    const float near_it = r.range(0, 1) ? 1.0f : 5.0f, far_off = r.range(0, 1) ? 12.0f : 30.0f;
    for (int k = 0; k < 3; k++) {
        body[0x20 + k] = r.real(-50, 50), body[0x1c + k] = r.real(-1, 1);
        other[0xc + k] = body[0x20 + k] + (r.range(0, 9) ? r.real(-far_off, far_off) : 0);
        for (int i = 0; i < 3; i++) its[0x18 + i * 4 + k] = r.real(-1, 1);
        its[0x18 + 12 + k] = body[0x20 + k] + r.real(-near_it, near_it);
    }
    if (r.range(0, 5) == 0) for (int k = 0; k < 3; k++) other[0xc + k] = body[0x20 + k];
    if (r.range(0, 9) == 0) for (int k = 0; k < 3; k++) its[0x18 + 12 + k] = body[0x20 + k];
    *arena<float>(0x100) = r.real(0, 0.4f);
}
#else
    au_tests({
        {0xb619b0, line_free_scene, [](void *fn) { return (U)((uint8_t(__thiscall *)(void *, void *, void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110), arena<void>(0x130), arena<void>(0x120), *arena<U>(0x60)); },
         {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), AUC(494470, AuAt<WALL_MAP>), {0x8bcc90, (void *)&wall_square}, AU(493200, AuYes, AuW, AuW, AuW, AuW, AuW), {0x494960, (void *)&rsr_says<0x494960, 12, U, U, U, U, U, U>}},
         {0x1311650, 0x12f4634, 0x12f468c, 0x10f2ea0, 0x10f2ea4, 0x10f2ea8}, 40000},
        {0xb651d0, next_step_scene, [](void *fn) {
             const float *p = arena<float>(0x100);
             return ((U(__thiscall *)(void *, const void *, const void *, const void *, const void *, const void *, void *, U, U))fn)(AU_SELF, p, p + 4, p + 16, p + 8, p + 28, arena<void>(0x200), *(const U *)&p[32], *(const U *)&p[33]);
         },
         {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), AUC(494470, AuAt<WALL_MAP>), AUC(491140, AuAt<WALL_PARK>), {0x8bcc90, (void *)&wall_square}, AU(b64800, AuAny, AuW, AuIn<3>, AuW, AuW), AU(b621b0, AuNo, AuW, AuIn<3>, AuIn<3>, AuIn<3>, AuIn<3>, AuW),
          AU(b619b0, AuNo, AuW, AuIn<3>, AuIn<3>, AuIn<3>, AuIn<3>, AuW), AU(b62ce0, AuYes, AuW, AuIn<3>, AuInOut<3>, AuIn<3>, AuIn<3>, AuW, AuW, AuW), AUF(b98d70, AuNo, AuW, AuW, AuW, AuW), {0xb2e900, (void *)&comrade_side},
          {0xbedac0, (void *)&comrade_turned<0xbedac0>}, {0xbed6e0, (void *)&wall_turned<0xbed6e0>}},
         {0x1311650, 0x12f4634, 0x12f468c, 0x10f2ea0, 0x10f2ea4, 0x10f2ea8, 0x10f2934, 0x10f292c}, 30000},
        {0xb277a0, comrade_scene, [](void *fn) { return ((U(__thiscall *)(void *, float, void *))fn)(AU_SELF, *arena<float>(0x100), arena<void>(0x200)); },
         {AU(b856e0, AuAt<AU_C>, AuW, AuW), AU(b87eb0, AuAt<AU_T>, AuW), {0xbcc740, (void *)&comrade_found}, {0xb1c940, (void *)&way_held}, {0x40b190, (void *)&comrade_turned<0x40b190>}, {0xbedac0, (void *)&comrade_turned<0xbedac0>}, AU(b848f0, AuAny, AuW, AuW, AuW), AU(b828d0, AuAny, AuW, AuW),
          AU(b448b0, AuAt<AU_C + 0x100>, AuW), {0xb9aae0, (void *)&comrade_own}, AUC(491140, AuAt<0x80>), AU(b44ef0, AuAny, AuW), AU(b91550, AuMaybe<AU_B + 0x100>, AuW, AuW, AuW, AuW), AU(73d7f0, AuAny, AuW), AU(40f730, AuAny, AuW), AU(b88260, AuYes, AuW),
          AU(b8dbd0, AuNo, AuW, AuW, AuW, AuW, AuW), AU(73e520, AuAny, AuW, AuW), AU(73ec20, AuAny, AuW, AuW), AU(73e100, AuAny, AuW, AuW), AU(b66290, AuAny, AuW, AuIn<3>, AuW, AuW, AuW)},
         {0x13ce968, 0x13d01dc, 0x13d01e8}, 30000},
    });
#endif
