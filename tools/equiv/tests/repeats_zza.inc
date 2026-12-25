// What flies after a place, what goes between two, how a body lies and falls, a loose piece (forever/src/rewrite/repeats_zza.cpp).
#if EQUIV_PART == 1
static void flier_scene(Rng &r) {
    au_fresh(r, 0x11800);
    const auto at = [](U where) { return arena<float>(IC_SELF + where); };
    round_turn(r, at(0x80)), au_floats(r, IC_SELF + 0xb0, IC_SELF + 0xbc, 20);
    *at(0x100) = r.real(0, 2), *at(0x104) = r.real(0, 3), *arena<uint8_t>(IC_SELF + 0x108) = r.range(0, 1), *at(0x10c) = r.range(0, 5) ? r.real(0, 1) : r.real(0, 9);
    for (U i = 0; i < 3; i++) arena<float>(0x60)[i] = *at(0xb0 + i * 4) + (r.range(0, 9) ? r.real(-4, 4) : 0);
    if (r.range(0, 5) == 0) for (U i = 0; i < 3; i++) arena<float>(0x60)[i] = *at(0xb0 + i * 4) + *at(0xa0 + i * 4) * 2;   // (just ahead)
    *arena<float>(0x6c) = r.real(0, 1), *arena<float>(AU_A + 0x30) = r.real(-9, 20);
    enum : U { SHEET = AU_C + 0x100 };
    *arena<U>(AU_C + 0x54) = ic_p(SHEET), *arena<U>(SHEET + 0x24) = ic_p(0x10800);
    *arena<uint8_t>(SHEET + 4) = (uint8_t)r.range(1, 6), *arena<uint8_t>(SHEET + 5) = (uint8_t)r.range(1, 6), au_floats(r, SHEET + 0xc, SHEET + 0x14, 1), au_floats(r, 0x10800, 0x10800 + 36 * 0x18, 20);
    for (U i = 0; i < 2; i++) *arena<float>(SHEET + 0xc + i * 4) = *at(0xb0 + i * 8) - r.real(-4, 9), *arena<float>(SHEET + 0x1c + i * 4) = r.real(0.1f, 1);
}
static U __cdecl between_chance() { dev_note(0x4751e0, 1); return dev_next(); }
static void between_scene(Rng &r) {
    au_fresh(r, 0x11000), rpv_global(0x130654c) = 2;
    *arena<U>(IC_SELF + 4) = ic_p(AU_D);
    rsr_ref(r, IC_SELF + 0xc, r.range(0, 7) ? ic_p(AU_A) : 0, 2, AU_C), rsr_ref(r, IC_SELF + 0x28, r.range(0, 7) ? ic_p(AU_B) : 0, 2, AU_C + 0x40);
    const auto at = [](U where) { return arena<float>(IC_SELF + where); };
    *at(0x40) = r.range(0, 3) ? r.real(0, 1.6f) : r.real(0.4f, 0.51f), *at(0x44) = r.range(0, 1) ? r.real(-0.5f, 0.5f) : r.real(5.5f, 7), *at(0x48) = r.range(0, 1) ? 3 : -3;
    au_floats(r, IC_SELF + 0x50, IC_SELF + 0x5c, 9), au_floats(r, IC_SELF + 0x60, IC_SELF + 0x6c, 9), *arena<float>(0x60) = r.real(0, 0.7f);
    for (U i = 0; i < 3; i++) *arena<float>(AU_A + 0x80 + i * 4) = *at(0x50 + i * 4) + r.real(-3, 3), *arena<float>(AU_B + 0x80 + i * 4) = *at(0x60 + i * 4) + r.real(-3, 3), *(float *)&rpv_global(0x10f1f10 + i * 4) = r.real(-3, 3);
    *arena<uint8_t>(AU_D + 0x1a7) = (uint8_t)(r.range(0, 1) ? r.next() : 0);
}
// ---- how one lies ----
#define LIES_GLOBALS {0x10f2e90, 0x10f2e94, 0x10f2e98, 0x10f2ea0, 0x10f2ea4, 0x10f2ea8, 0x10f2eb0, 0x10f2eb4, 0x10f2eb8}
static void lies_scene(Rng &r) {
    au_fresh(r, 0x11000);
    for (U at : std::vector<U> LIES_GLOBALS) *(float *)&rpv_global(at) = r.real(-2, 2);
    static const int32_t DID[] = {0x112, 0x11f, 0x132, 0x133, 0x134, 0x13c, 0x13d, 0x13e, 0x113, 0x13b, 0x13f, 0x111, 0x120, 0x131, 0};
    const auto some = [&] { return (U)DID[r.range(0, 14)]; };
    *arena<U>(IC_SELF + 0xb8) = some(), *arena<uint8_t>(IC_SELF + 0x120) = (uint8_t)r.range(0, 3), *arena<uint8_t>(IC_SELF + 0x121) = (uint8_t)r.range(0, 2);
    au_floats(r, IC_SELF + 0x50, IC_SELF + 0x90, 5), *arena<U>(0x60) = r.range(0, 2) ? some() : r.next() | 0x80000000;
    *arena<float>(0x64) = r.real(-9, 9), *arena<float>(0x68) = r.real(-9, 9);
    *arena<U>(AU_A + 0xc) = ic_p(AU_A + 0x100), *arena<U>(AU_A + 0x10) = (U)r.range(-1, 4);
    for (U i = 0; i < 4; i++) *arena<U>(AU_A + 0x100 + i * 4) = ic_p(AU_B + i * 0x40), au_floats(r, AU_B + i * 0x40 + 0x10, AU_B + i * 0x40 + 0x1c, 9);
}
// ---- a loose piece ----
static U __fastcall loose_followed(U camera) { dev_note(0xb59d50, camera); return dev_next() % 2 ? ic_p(IC_SELF) : ic_p(AU_A); }
static U __thiscall loose_seen(uint8_t *to, U self, U made) { h6_note<0xb56ec0>(self, made); to[0x110] = dev_next() % 3 != 0; return dev_next(); }
template <U TAG, U MANY, U AT> static U __thiscall loose_told(U body, U room) {
    dev_note(TAG, body), dev_note(TAG, au_on_stack(room));
    for (U i = 0; i < MANY; i++) arena<float>(AT)[i] = rpx_float() / (MANY == 3 ? 4 : 1);
    return ic_p(AT);
}
static U *__thiscall loose_key(U *key, U name, U kinds, U a) { h6_note<0x403f30>(name, kinds, a); for (int i = 0; i < 7; i++) key[i] = dev_next(); return key; }
static void __fastcall loose_key_gone(const U *key) { for (int i = 0; i < 7; i++) dev_note(0xbd1880, key[i]); }
static void loose_scene(Rng &r) {
    au_fresh(r, 0x12000);
    const auto at = [](U where) { return arena<float>(IC_SELF + where); };
    const auto yes = [&](int one_in) { return (uint8_t)(r.range(0, one_in - 1) == 0); };
    rpq_table(IC_SELF, AU_T, {AUV(0, 7001400, AuAny, AuW, AuW)});
    rpv_global(0x13ce864) = 1, rpv_global(0x13ce730) = 2, rpv_global(0x13ceaa4) = r.range(0, 3) ? ic_p(0x11300) : 0, rpv_global(0x13ceee8) = r.next(), rpv_global(0x13cead8) = r.next(), *(float *)&rpv_global(0x10f2920) = r.real(1, 9);
    *at(0x110) = r.range(0, 15) ? r.real(0, 3) : 0.00005f, *at(0x114) = r.real(0, 1), *arena<float>(0x60) = r.range(0, 5) ? r.real(0, 1.5f) : 0;
    const uint8_t quiet = yes(3);
    *arena<uint8_t>(IC_SELF + 0x134) = quiet, *arena<uint8_t>(IC_SELF + 0x135) = yes(2), *arena<U>(IC_SELF + 0x138) = (U)r.range(0, 2);
    if (r.range(0, 2)) *arena<U>(IC_SELF + 0x13c) = (U)-1;
    *arena<U>(IC_SELF + 0x140) = (U)r.range(-1, 2), au_floats(r, IC_SELF + 0xd0, IC_SELF + 0x110, 9);
    rsr_ref(r, IC_SELF + 0x11c, quiet && r.range(0, 2) == 0 ? 0 : ic_p(AU_C), 1, 0x10800), rsr_ref(r, IC_SELF + 0x6c, ic_p(AU_D), 2, 0x10840);
    *arena<uint8_t>(AU_C + 0x41) = yes(2), *arena<U>(AU_D + 0x48) = ic_p(AU_D + 0x80), au_floats(r, AU_D + 0xac, AU_D + 0xb8, 4);
    *arena<U>(IC_SELF + 0x84) = ic_p(AU_A), *arena<U>(AU_A + 0x28) = (U)r.range(0, 1), *arena<U>(IC_SELF + 0x98) = ic_p(AU_B), *arena<float>(AU_B + 0x40) = r.real(0, 1.5f), *arena<U>(0x11200 + 0x78) = r.next();
}
#else
    {
        const auto lies = [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(AU_A), *arena<U>(0x60)), 0u; };
        au_tests({
            {0xa19e30, flier_scene, [](void *fn) { return ((U(__thiscall *)(void *, void *, U, void *))fn)(AU_SELF, arena<void>(0x60), *arena<U>(0x6c), arena<void>(AU_A)) & 0xff; }, {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW)}, {}, 40000},
            {0x9ecc50, between_scene, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {{0x4751e0, (void *)&between_chance}, AU(9ec8b0, AuAny, AuW)}, {0x130654c, 0x10f1f10, 0x10f1f14, 0x10f1f18}, 40000},
            {0x7c38d0, lies_scene, lies, {}, LIES_GLOBALS, 40000},
            {0x7c6580, lies_scene, [](void *fn) { return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, *arena<U>(0x64), *arena<U>(0x68), *arena<U>(0x70), *arena<U>(0x74), *arena<U>(0x78)), 0u; },
             {{0xbcdfc0, (void *)h6_alloc}, AU(a77740, AuAt<AU_A>, AuW, AuIn<16>, AuW, AuIn<3>, AuW), AU(a6c960, AuAny, AuW, AuW), AU(a6c9a0, AuAny, AuW, AuW), AU(a7a000, AuAny, AuW, AuW), AU(a6b2a0, AuAny, AuW, AuW)}, LIES_GLOBALS, 40000},
            {0xb57590, loose_scene, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; },
             {{0xb59d50, (void *)&loose_followed}, AU(b55960, AuNo, AuW), {0xb56ec0, (void *)&loose_seen}, AU(b75820, AuAny, AuW, AuIn<3>, AuW, AuW), {0xa6d7b0, (void *)&loose_told<0xa6d7b0, 16, 0x11000>}, {0xa6ed40, (void *)&loose_told<0xa6ed40, 3, 0x11100>},
              AU(b247e0, AuAny, AuW, AuIn<3>), AU(b5d670, AuAny, AuW, AuW, AuIn<3>, AuIn<3>), AUC(8ea330, AuAt<0x11400>), {0x403f30, (void *)&loose_key}, {0xbd1880, (void *)&loose_key_gone}, AU(8ea090, AuMaybe<0x11500>, AuW, AuW),
              AU(8eb0f0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW, AuW, AuW, AuW), AU(8e8460, AuAny, AuW, AuW, AuW), AU(8e83b0, AuAny, AuW, AuW, AuW), AU(8e81e0, AuAny, AuW, AuW, AuW), AU(8e8140, AuAny, AuW, AuW, AuIn<3>, AuIn<3>),
              AUC(425920, AuAt<0x11200>), AU(9fb360, AuAny, AuW, AuW, AuIn<3>, AuIn<3>), AU(b567a0, AuAny, AuW)}, {0x13ce864, 0x13ce730, 0x13ceaa4, 0x13ceee8, 0x13cead8, 0x10f2920}, 30000},
        });
    }
#endif
