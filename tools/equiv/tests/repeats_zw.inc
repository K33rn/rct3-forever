// Turns read from matrices, a car on its way, a dial's buttons, a skeleton's lines (forever/src/rewrite/repeats_zw.cpp).
#if EQUIV_PART == 1
static long double __cdecl round_chance() { dev_note(0x475180, 1); return (long double)(float)(dev_next() % 1001 / 1000.0); }
// a turn, or as good as: any of the four ways of reading it
static void round_turn(Rng &r, float *m) {
    for (int i = 0; i < 3; i++) for (int c = 0; c < 3; c++) m[i * 4 + c] = r.real(-1, 1);
    const int which = r.range(0, 5);
    for (int i = 0; i < 3; i++) if (which < 4) m[i * 5] = which == 3 || which == i ? r.real(0.1f, 1) : -r.real(0.05f, 1) / 3;
    if (which == 4) m[0] = m[5] = m[10] = r.range(0, 1) ? -0.3f : 0;
}
static U __thiscall round_turned(float *to, const float *way, const float *up) {
    rpx_words<0xbedac0, 3>((const U *)way), rpx_words<0xbedac0, 3>((const U *)up);
    for (int i = 0; i < 12; i++) if (i % 4 != 3) to[i] = ((float)(dev_next() % 2001) - 1000) / 1000;
    return 0;
}
static void round_scene(Rng &r) {
    au_fresh(r, 0x11000), rpv_global(0x13ce968) = 1;
    round_turn(r, arena<float>(IC_SELF + 0x170));
    au_floats(r, IC_SELF + 0x1b0, IC_SELF + 0x1bc, 50), *arena<float>(IC_SELF + 0x204) = r.range(0, 3) ? r.real(-7, 7) : r.real(0, 90);
    rsr_ref(r, IC_SELF + 0x2e8, r.range(0, 7) ? ic_p(AU_A) : 0, 1, AU_D);
}
static void waits_scene(Rng &r) {
    au_fresh(r, 0x12000), rpv_global(0x130654c) = 2;
    const U many = (U)r.range(-1, 4);
    *arena<U>(IC_SELF + 0x44) = (U)r.range(0, 10), *arena<U>(IC_SELF + 0x48) = many, *arena<U>(IC_SELF + 0x60) = ic_p(0x10800);
    for (U i = 0; i < 4; i++) rsr_ref(r, 0x10804 + i * 0x14, r.range(0, 7) ? ic_p(0x11000 + i * 0x40) : 0, 2, 0x10a00 + i * 0x40);
}
static void taken_scene(Rng &r) {
    au_fresh(r, 0x11000);
    const auto at = [](U where) { return arena<float>(IC_SELF + where); };
    *arena<U>(IC_SELF + 0x194) = (U)r.range(9, 17), *arena<uint8_t>(IC_SELF + 0x5a1) = r.range(0, 9) != 0, *arena<uint8_t>(IC_SELF + 0x5b4) = r.range(0, 1);
    *at(0x118) = r.real(0, 4), *arena<float>(0x60) = r.range(0, 9) ? r.real(0, 1) : 0;
    au_floats(r, IC_SELF + 0x580, IC_SELF + 0x59c, 9), au_floats(r, IC_SELF + 0x5c0, IC_SELF + 0x600, 3);
    *at(0x600) = r.range(0, 5) ? r.real(0, 6) : r.range(0, 1) ? -1 : 0, *at(0x5b0) = r.range(0, 3) ? r.real(0, 6) : *at(0x600);
    if (r.range(0, 7) == 0) *arena<U>(IC_SELF + 0x5b8) = 0;
}
// ---- the dial ----
static U *__thiscall dial_text(U *self, const char *name) { h9c_note(0xbcf850, name), self[0] = 1 + (dev_next() & 1), self[3] = 0xf4000000u | dev_next() >> 8; return self; }
static U **__thiscall dial_name(U **to, U **text, U window, U what) {
    dev_note(0x6a39d0, (*text)[3]), h6_note<0x6a39d0>(window, what);
    U *const made = (U *)dev_take(0x10);
    made[0] = 1 + (dev_next() & 1), made[3] = dev_next(), *to = made;
    return to;
}
static U __thiscall dial_button(U room, U none, U **name, U window, U kind, U ride, U pictures, U pressed) {
    h6_note<0x598a10>(room, none, window, kind, ride, pictures, pressed), dev_note(0x598a10, (*name)[3]);
    return ic_p(0x11000 + kind * 0x200);
}
static void dial_scene(Rng &r) {
    au_fresh(r, 0x11800);
    enum : U { DIAL = 0x10800, RIDE = 0x10c00 };
    rpv_global(0x12f51b4) = 0, rpv_global(0x12f5544) = 1, rpv_global(0x12f83f0) = r.next();
    *arena<U>(IC_SELF + 0x1c) = ic_p(DIAL);
    rpq_table(DIAL, AU_T, {AUV(4, 7001000, AuAny, AuW)});
    *arena<U>(DIAL + 0x198) = r.range(0, 15) == 0 ? r.next() : 0, *arena<float>(DIAL + 0x174) = r.real(-4, 4);
    rsr_ref(r, AU_A, ic_p(AU_B), 0, RIDE);
    *arena<U>(DIAL + 0x16c) = r.range(0, 9) ? ic_p(RIDE + 0x10) : 0;
    if (r.range(0, 3)) *arena<U>(RIDE + 0x34) = ic_p(RIDE + 0x80), *arena<U>(RIDE + 0x90) = 0x100;
    if (r.range(0, 3) == 0) *arena<U>(RIDE + 0x30) = 0;
    for (U at : {0x11000u, 0x11200u, 0x11400u, (U)AU_C}) {
        float *const area = arena<float>(at + 0x7c);
        area[0] = r.real(0, 500), area[1] = r.real(0, 500), area[2] = area[0] + r.real(1, 200), area[3] = area[1] + r.real(1, 200);
    }
}
static U __thiscall before_near(U self, U away, float *place, float *turned, U part, U a, U b, U c, U d, U e) {
    h6_note<0x5c4eb0>(self, away, part, a, b, c, d, e);
    for (int i = 0; i < 12; i++) if (i % 4 != 3) dev_note(0x5c4eb0, ((U *)turned)[i]), turned[i] = rpx_float() / 9;
    dev_note(0x5c4eb0, ((U *)turned)[12]);
    for (int i = 0; i < 3; i++) place[i] = rpx_float();
    return 1;
}
static void lines_scene(Rng &r) {
    au_fresh(r, 0x12000);
    enum : U { BONES = 0x10c00 };
    rpq_table(AU_A, AU_T, {AUV(0xb8, 7001001, AuAny, AuW, AuW, AuIn<16>)});
    *arena<U>(IC_SELF + 0x10) = ic_p(AU_B), *arena<U>(AU_B + 4) = ic_p(BONES);
    const U many = (U)r.range(0, 4);
    for (U i = 0; i <= many; i++) {
        const U bone = BONES + i * 0x100;
        *arena<U>(bone + 0x54) = ic_p(BONES + (U)r.range(0, i ? (int)i - 1 : 0) * 0x100), *arena<U>(bone + 0x58) = i < many ? ic_p(bone + 0x100) : 0;
        au_floats(r, bone + 0x80, bone + 0x100, 4);
    }
    *arena<float>(0x60) = r.real(0, 2), *arena<U>(0x64) = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
#else
    au_tests({
        {0xb024b0, round_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {{0x475180, (void *)&round_chance}, AU(b01420, AuAny, AuW, AuW, AuW, AuOut<3>, AuOut<3>), {0xbedac0, (void *)&round_turned}}, {0x13ce968}, 40000},
        {0x776da0, waits_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {{0x475180, (void *)&round_chance}, AU(758ef0, AuAny, AuW, AuIn<4>), AU(758bb0, AuAny, AuW, AuW, AuW)}, {0x130654c}, 40000},
        {0x73cc10, taken_scene, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; },
         {AU(7cd220, AuAny, AuW, AuW, AuW), AU(73bbd0, AuAny, AuW), AU(bcc740, AuAny, AuW, AuW, AuOut<3>, AuOut<3>, AuW, AuW), AU(7c2f40, AuNo, AuW, AuIn<3>, AuIn<3>, AuW), AU(bed6e0, AuAny, AuOut<12>, AuW, AuIn<3>)}, {}, 40000},
        {0x598d10, dial_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_C)), 0u; },
         {{0xbcdfc0, (void *)h6_alloc}, {0xbcf850, (void *)&dial_text}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, AU(6ad560, AuAt<AU_D>, AuW, AuW), {0x6a39d0, (void *)&dial_name},
          {0x598a10, (void *)&dial_button}, AU(6afaf0, AuAny, AuW, AuIn<4>), AU(67a8a0, AuAny, AuW, AuW), AU(5a1920, AuNo, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>)}, {0x12f51b4, 0x12f5544, 0x12f83f0}, 20000},
        {0x581f20, [](Rng &r) { au_fresh(r), *arena<U>(0x60) = r.next(); }, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); },
         {{0xbcdfc0, (void *)h6_alloc}, AU(581660, AuAny, AuW), AU(5c0040, AuAny, AuW), AU(5d4930, AuAt<AU_A>, AuW), AU(bcd1f0, AuAt<AU_B>, AuW, AuW), AU(86d3a0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(86d130, AuAny, AuW, AuW),
          AU(581750, AuAny, AuW, AuW), AU(868000, AuAny, AuW, AuW), AUF(5819e0, AuAny, AuOut<16>, AuW), AUF(c1fc30, AuAny, AuInOut<16>, AuX), AU(5bd740, AuFloat, AuW), {0x5c4eb0, (void *)&before_near}, AU(869400, AuAny, AuW, AuIn<16>),
          AU(865500, AuAny, AuW)}, {}, 20000},
        {0xc2adf0, lines_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, U, U))fn)(AU_SELF, arena<void>(AU_A), *arena<U>(0x60), *arena<U>(0x64)), 0u; },
         {AU(c256f0, AuAny, AuW, AuW), AUF(c1fc30, AuAny, AuInOut<16>, AuX), AUF(bf6e70, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW)}, {}, 20000},
    });
#endif
