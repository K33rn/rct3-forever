// One thrown out of a car (forever/src/rewrite/repeats_zzv.cpp).
#if EQUIV_PART == 1
enum : U { THROWN_TABLES = 0x12800, THROWN_POINTS = 0x11000, THROWN_LISTED = 0x11800 };
static U __thiscall thrown_body(U self, float *to) {
    h6_note<0xa6d7b0>(self);
    for (int k = 0; k < 16; k++) to[k] = rpx_float() / (k < 12 ? 143 : 4);
    return dev_next();
}
static U __thiscall thrown_speed(U self, float *room) {
    h6_note<0xa6ed40>(self);
    float *const to = dev_next() % 2 ? room : arena<float>(0x100);
    for (int k = 0; k < 3; k++) to[k] = rpx_float();
    return (U)(uintptr_t)to;
}
static U __thiscall thrown_meets(U self, float *where, float *step, float *spin, U seconds) {
    h6_note<0x506a20>(self, seconds);
    const bool is_met = dev_next() % 2;
    for (int k = 0; k < 3; k++)
        for (float *it : {where, step, spin}) {
            dev_note(0x506a21, h6_v(it[k]));
            if (is_met || dev_next() % 5 == 0) it[k] = rpx_float() / 9;
        }
    return (dev_next() & ~0xffu) | is_met;
}
static U __thiscall thrown_told(U self, const float *where, U far_off, const U *message) {
    h6_note<0x7bb470>(self, far_off, message[0], message[0x41]);
    for (int k = 0; k < 3; k++) dev_note(0x7bb471, h6_v(where[k]));
    return dev_next();
}
static U __thiscall thrown_hit(U *hit, U whose) {
    h6_note<0x506130>(0, whose);
    for (int k = 0; k < 13; k++) hit[k] = dev_next();
    return hit[0xb] = 0, (U)(uintptr_t)hit;
}
static U __thiscall thrown_hits(U self, const float *where, U who, U *hit) {
    h6_note<0x48c8e0>(self, who, hit[0], hit[12]);
    for (int k = 0; k < 3; k++) dev_note(0x48c8e1, h6_v(where[k]));
    return hit[0xb] = dev_next() % 3, dev_next();
}
static U __fastcall thrown_hit_gone(const U *hit) { return dev_note(0x4882d0, hit[0]), dev_note(0x4882d0, hit[0xb]), dev_next(); }
static U __thiscall thrown_round(float *row, const float *about, U sine, U cosine) {
    dev_note(0xbfb1c0, sine), dev_note(0xbfb1c1, cosine);
    for (int k = 0; k < 3; k++) dev_note(0xbfb1c2, h6_v(row[k])), dev_note(0xbfb1c3, h6_v(about[k])), row[k] = rpx_float() / 143;
    return dev_next();
}
static U __fastcall thrown_box(U shape, float *low, float *high) {
    dev_note(0x864150, shape);
    for (int k = 0; k < 3; k++) low[k] = rpx_float() / 99, high[k] = rpx_float() / 99 + 1;
    return dev_next();
}
static U __thiscall thrown_made(U room, const float *where, U kind, const float *half, U much) {
    h6_note<0xa77740>(0, kind, much);
    for (int k = 0; k < 16; k++) dev_note(0xa77741, h6_v(where[k]));
    for (int k = 0; k < 3; k++) dev_note(0xa77742, h6_v(half[k]));
    return ic_p(AU_B);
}
static void thrown_scene(Rng &r) {
    au_fresh(r);
    for (U at : {0x1306cd0u, 0x12f4634u}) rpv_global(at) = r.range(0, 3) ? ic_p(0x300) : 0;
    for (U at : {0x1311650u, 0x133a270u}) rpv_global(at) = r.range(0, 3) ? ic_p(0x1000) : 0;
    rpv_global(0x12f50d4) = 0, rpv_global(0x12f5090) = r.range(0, 1) ? r.next() | 1 : r.next() & ~1u, (float &)rpv_global(0x1106d08) = r.real(0.1f, 5);
    for (U at : {0x12f5080u, 0x12f5084u, 0x12f5088u}) (float &)rpv_global(at) = r.real(-9, 9);
    *arena<U>(0x1054) = r.range(0, 3) ? ic_p(AU_C) : 0, *arena<float>(AU_C + 0x68) = r.real(-60, 60);
    rpq_table(IC_SELF, THROWN_TABLES, {AUV(0x20, 70016e0, AuAny, AuW, AuW)});
    rsr_ref(r, IC_SELF + 0xc4, ic_p(AU_A), 0, 0x13000);
    *arena<uint8_t>(AU_D) = (uint8_t)(r.range(0, 1) ? 0x13 : r.next());
    float *const self = arena<float>(IC_SELF);
    for (U at : {0x50u, 0x60u}) au_floats(r, IC_SELF + at, IC_SELF + at + 12, 60);
    au_floats(r, IC_SELF + 0x70, IC_SELF + 0xa0, 1), au_floats(r, IC_SELF + 0xb0, IC_SELF + 0xbc, r.range(0, 5) ? 9 : 0), au_floats(r, IC_SELF + 0x140, IC_SELF + 0x14c, 2);
    ic_self(0x40) = (r.next() & ~3u) | (U)r.range(0, 3), ic_self(0xa0) = (U)r.range(0, 1) * 90 + (U)r.range(5, 15), ic_self(0xe0) = (U)r.range(0, 4), self[0xec / 4] = r.real(0, 0.5f), self[0x154 / 4] = r.real(0, 0.5f);
    ic_self(0xf4) = r.range(0, 15) ? ic_p(0x200) : 0, *arena<uint8_t>(IC_SELF + 0x130) = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0), ic_self(0x134) = r.range(0, 5) ? ic_p(AU_B) : 0;
    ic_self(0x150) = r.range(0, 1) ? ic_p(0x600) : 0;
    *arena<float>(AU_B + 0x40) = r.real(0, 2), *arena<U>(AU_B + 0x44) = (r.next() & ~0xcu) | (U)r.range(0, 3) << 2;
    const U many = (U)r.range(0, 6);
    *arena<U>(AU_B + 0xc) = ic_p(THROWN_LISTED), *arena<U>(AU_B + 0x10) = many;
    for (U k = 0; k < many; k++) *arena<U>(THROWN_LISTED + k * 4) = ic_p(THROWN_POINTS + k * 0x50), au_floats(r, THROWN_POINTS + k * 0x50 + 0x10, THROWN_POINTS + k * 0x50 + 0x1c, 60);
    if (many && !r.range(0, 3)) for (U c = 0; c < 3; c++) *arena<U>(THROWN_POINTS + 0x10 + c * 4) = ic_self(0x50 + c * 4);
    *arena<float>(0x180) = r.range(0, 9) ? r.real(0, 0.6f) : r.real(-1, 0.01f);
}
#define THROWN_CAR AU(510d30, AuAny, AuW), AU(560f80, AuAt<0x140 - 0x6f4 + 0x1000>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_D>, AuW), AU(506dd0, AuYes, AuW), AU(51b350, AuYes, AuW), {0xbcdfc0, (void *)rpv_room}
#else
    au_tests({
        {0x508360, thrown_scene, [](void *fn) { return ((void(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x180)), (U)0; },
         {THROWN_CAR, {0xa6d7b0, (void *)thrown_body}, {0xbedac0, (void *)&comrade_turned<0xbedac0>}, {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, {0x7bb470, (void *)thrown_told}, AU(869400, AuAny, AuW, AuIn<16>), AU(868000, AuAny, AuW, AuW),
          {0xa6ed40, (void *)thrown_speed}, {0x947720, (void *)&rpv_new<0x947720, 0x133a270, 0x178, U, U, U>}, {0x8d63a0, (void *)&rpv_new<0x8d63a0, 0x1311650, 0x98, U, U, U>}, AU(8d41b0, AuAny, AuW, AuW, AuW), AU(800860, AuAny, AuW), AU(9024b0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW),
          {0x506a20, (void *)thrown_meets}, {0x506130, (void *)thrown_hit}, AU(48a400, AuFirst, AuW), {0x48c8e0, (void *)thrown_hits}, {0xbfb1c0, (void *)thrown_round}, {0x4882d0, (void *)thrown_hit_gone}},
         {0x1306cd0, 0x12f4634, 0x1311650, 0x133a270, 0x12f50d4, 0x12f5080, 0x12f5084, 0x12f5088, 0x12f5090, 0x1106d08}, 20000},
        {0x506ed0, [](Rng &r) { thrown_scene(r), ic_self(0xf4) = ic_p(0x200); }, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; },
         {THROWN_CAR, {0x864150, (void *)thrown_box}, {0xa77740, (void *)thrown_made}, AUC(475180, AuFloat), AU(a6b2a0, AuAny, AuW, AuIn<3>), AU(a7a000, AuAny, AuW, AuW), AU(a6c960, AuAny, AuW, AuW), AU(a6c9a0, AuAny, AuW, AuW)},
         {0x12f50d4}, 12000},
    });
#endif
