// Letters on a line, a picture made smaller, how far triangles reach, a seat's camera, and a dial (forever/src/rewrite/repeats_zy.cpp).
#if EQUIV_PART == 1
// ---- letters ----
static U __fastcall letter_known(U letter, U style, U which) {
    dev_note(0x690ee0, letter), h6_note<0x690ee0>(style, which);
    const U n = dev_next();
    return n % 9 == 0 ? 0 : ic_p(0x11000 + n % 8 * 0x40);
}
static void letters_scene(Rng &r) {
    au_fresh(r, 0x13000);
    enum : U { STYLE = AU_A, LOOKS = AU_B, TEXT = 0x10800, BOXES = 0x11800, PICTURES = 0x12c00 };
    rpv_global(0x12f84cc) = ic_p(LOOKS), rpv_global(0x12f8648) = ic_p(BOXES), rpv_global(0x12f8604) = ic_p(PICTURES), rpv_global(0x12f864c) = (U)r.range(0, 20);
    au_floats(r, IC_SELF, IC_SELF + 0x10, 3), *arena<U>(IC_SELF + 0x10) = (U)r.range(0, 2), *arena<U>(IC_SELF + 0x14) = ic_p(TEXT), *arena<float>(IC_SELF + 0x1c) = r.real(-0.1f, 0.3f);
    const int length = r.range(0, 24);
    *arena<U>(IC_SELF + 0x18) = (r.next() << 16) | (U)(r.range(0, 2) ? length + 1 : r.range(0, 24));
    for (int i = 0; i < length; i++) *arena<uint16_t>(TEXT + i * 2) = (uint16_t)r.range(1, 0xffff);
    *arena<uint16_t>(TEXT + length * 2) = 0;
    *arena<float>(STYLE) = r.real(0.5f, 1.5f), *arena<float>(STYLE + 8) = r.real(-1, 1);
    for (U i = 0; i < 3; i++) {
        const U look = LOOKS + i * 0x40;
        *arena<float>(look) = r.real(-3, 1), *arena<float>(look + 4) = r.real(-2, 0.5f), *arena<float>(look + 8) = r.real(1, 7), *arena<float>(look + 0xc) = r.real(0, 4);
        *arena<float>(look + 0x24) = r.real(0.5f, 1.5f), *arena<float>(look + 0x28) = r.real(0.5f, 1.5f);
    }
    for (U i = 0; i < 8; i++) {
        const U letter = 0x11000 + i * 0x40;
        *arena<float>(letter) = r.real(r.range(0, 9) ? 0.0f : -0.5f, 1.5f), *arena<float>(letter + 4) = r.real(-0.1f, 0.2f);
        for (U k = 0; k < 2; k++) *arena<float>(letter + 0xc + k * 4) = r.real(0, 1), *arena<float>(letter + 0x14 + k * 4) = *arena<float>(letter + 0xc + k * 4) + r.real(0, 0.01f);
        *arena<float>(letter + 0x1c) = r.real(-0.4f, 0.4f), *arena<float>(letter + 0x20) = r.real(-1.5f, 1.5f);
    }
}
// ---- pictures ----
static U __fastcall smaller_set(U run, U set) {
    dev_note(0xcc4d20, run), dev_note(0xcc4d20, set);
    return ic_p(0x11400 + run * 0x154);
}
static void smaller_scene(Rng &r) {
    au_fresh(r, 0x11800);
    *arena<U>(0x60) = (U)r.range(0, 6), *arena<U>(0x64) = (U)r.range(1, 4), *arena<U>(0x68) = r.range(0, 1) ? ic_p(0x10c00) : 0, *arena<U>(0x6c) = (U)r.range(0, 7) | (r.next() << 3);
}
// ---- triangles ----
static U __thiscall reach_shape(U all, U looks, U track) {
    h6_note<0xcdeb10>(all, looks, track);
    return ic_p(0x11400 + dev_next() % 2 * 0x100);
}
static void reach_scene(Rng &r) {
    au_fresh(r, 0x13000);
    rpv_global(0x12f5544) = 0, rpv_global(0x12f54e0) = 1, rpv_global(0x130b5c8) = 2;
    const U kind = (U)(r.range(0, 8) ? r.range(0, 1) : 2);
    rsr_ref(r, 0x10900, ic_p(AU_A), kind, 0x10940);
    for (U i = 0; i < 2; i++) {
        const U self = i ? 0x12000u : (U)IC_SELF, placed = 0x11000 + i * 0x200, shape = 0x11400 + i * 0x100;
        rpq_table(self + 0x40, AU_T + i * 0x100, {{0x48, (void *)&au_this<0x7001200, AuMaybe<0x10950>, AuW>}, AUV(0x94, 7001201, AuAny, AuW)});
        rsr_ref(r, self + 0x98, r.range(0, 9) ? ic_p(placed) : 0, 2, 0x10a00 + i * 0x40), au_floats(r, placed + 0xf0, placed + 0x130, 3);
        *arena<uint8_t>(shape + 8) = r.range(0, 9) != 0;
        for (U k = 0; k < 3; k++) *arena<U>(shape + 0x20 + k * 4) = (U)r.range(-4, 14), *arena<U>(shape + 0x2c + k * 4) = ic_p(0x11800 + (i * 3 + k) * 0x40), *arena<U>(shape + 0x38 + k * 4) = ic_p(0x11c00 + (i * 3 + k) * 0x20);
    }
    au_floats(r, 0x11800, 0x11c00, 20);
    for (U k = 0; k < 0x60; k++) *arena<uint16_t>(0x11c00 + k * 2) = (uint16_t)r.range(0, 9);
}
// ---- a seat ----
static void seat_scene(Rng &r) {
    au_fresh(r), rpv_global(0x12f51b4) = 1;
    rsr_ref(r, IC_SELF + 0x44, r.range(0, 9) ? ic_p(AU_A) : 0, 1, AU_D), rpq_table(IC_SELF, AU_T, {AUV(0x58, 7001202, AuUpTo<3>, AuW)});
}
// ---- a dial ----
static void turned_scene(Rng &r) {
    au_fresh(r);
    static const int32_t SCALES[] = {1, 100, 10000};
    static const float TURNS[] = {0.02f, 2, 60, 900};
    rpv_global(0x1305dd8) = r.range(0, 2) ? ic_p(AU_A) : 0, rpv_global(0x1306194) = r.range(0, 2) ? ic_p(AU_B) : 0, rpv_global(0x1106c54) = r.range(0, 2) ? ic_p(AU_C) : 0;
    for (U i = 0; i < 8; i++) rpv_global(0x10ec748 + i * 4) = (U)r.range(28, 31);
    const float most = TURNS[r.range(0, 3)];
    *arena<U>(IC_SELF + 0xf0) = (U)r.range(0, 19), *arena<int32_t>(IC_SELF + 0xf4) = r.range(-50, 1600) * SCALES[r.range(0, 2)], *arena<float>(IC_SELF + 0xf8) = r.real(-1, 32);
    *arena<float>(0x60) = r.range(0, 5) ? r.real(-most, most) : (float)r.range(-3, 3) * 0.5f;
    *arena<int32_t>(AU_A + 0x5c) = r.range(0, 40) * 50000, *arena<int32_t>(AU_A + 0x60) = r.range(0, 40) * 50000;
    if (r.range(0, 3) == 0) *arena<int32_t>(IC_SELF + 0xf4) = r.range(-2, 22) * 100000;
    *arena<float>(AU_C + 0x48) = r.real(0, 9000), *arena<float>(AU_C + 0x54) = r.real(-100, 100);
}
#else
    au_tests({
        {0x693460, letters_scene, [](void *fn) { return ((U(__fastcall *)(void *, void *, U))fn)(AU_SELF, arena<void>(AU_A), *arena<U>(0x60) % 2 ? *(U *)0x12f864c : *(U *)0x12f864c / 2); },
         {{0x690ee0, (void *)&letter_known}, AU(6931f0, AuAny, AuW, AuW), AU(417c20, AuAny, AuW, AuW)}, {0x12f84cc, 0x12f8648, 0x12f8604, 0x12f864c}, 40000},
        {0xcc3470, smaller_scene, [](void *fn) {
             ((void(__fastcall *)(void *, U, U, void *, U, void *, U, U, U, U))fn)(arena<void>(0x10000), *arena<U>(0x60), *arena<U>(0x64), arena<void>(0x10800), *arena<U>(0x68), arena<void>(0x11000), 0x11, 0x22, 0x33, *arena<U>(0x6c));
             return 0u; }, {{0xcc4d20, (void *)&smaller_set}}, {}, 6000},
        {0x5c79a0, reach_scene, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *, U, U))fn)(AU_SELF, arena<void>(0x60), arena<void>(0x70), *arena<U>(0x10c00), *arena<U>(0x10c04) & 0xffffff01) & 0xff; },
         {AU(59acc0, AuAt<0x10040>, AuW), AUC(5bd2f0, AuAny), {0xcdeb10, (void *)&reach_shape}, AU(5c6e30, AuMaybe<0x12000>, AuW)}, {0x12f5544, 0x12f54e0, 0x130b5c8}, 40000},
        {0x553060, seat_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {AU(532ea0, AuUpTo<5>, AuW), AU(532e30, AuAt<AU_B>, AuW, AuW), AU(559d10, AuAny, AuW, AuOut<16>, AuW), AU(558fe0, AuUpTo<2>, AuW), AU(552bc0, AuAny, AuW), AU(4d2800, AuAny, AuW, AuW, AuW)}, {0x12f51b4}, 20000},
        {0x5fa250, turned_scene, [](void *fn) { return ((void(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)), 0u; },
         {AU(6a7cb0, AuAny, AuW, AuW), AU(6a7c70, AuAny, AuW, AuW), AUC(6c1da0, AuAt<AU_A>), AUC(708520, AuAt<AU_B>), AUC(444090, AuAt<AU_C>), AU(6bc4d0, AuAny, AuW, AuW), AU(704c50, AuAny, AuW, AuW), AU(704c70, AuAny, AuW, AuW), AU(4414f0, AuUpTo<32>, AuW)},
         {0x1305dd8, 0x1306194, 0x1106c54, 0x10ec748, 0x10ec74c, 0x10ec750, 0x10ec754, 0x10ec758, 0x10ec75c, 0x10ec760, 0x10ec764}, 30000},
    });
#endif
