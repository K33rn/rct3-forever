// The squares chosen shown, and streaks of light drawn (forever/src/rewrite/repeats_zzs.cpp).
#if EQUIV_PART == 1
enum : U { CHOSEN_TABLES = 0x12800, CHOSEN_LAND = 0x12000, CHOSEN_ALL = 0x12100 };
static U __thiscall chosen_square(U self, float *to, U column, U row) {
    h6_note<0x70016b0>(self, column, row);
    for (int k = 0; k < 16; k++) if (k % 4 < 3) to[k] = rpx_float();
    return dev_next();
}
static void chosen_scene(Rng &r) {
    au_fresh(r, 0x18000);
    for (U at : {0x1400304u, 0x14002fcu, 0x13d0e34u, 0x10f2514u, 0x10f2518u}) rpv_global(at) = r.next();
    rpv_global(0x13d0db8) = ic_p(AU_D), rpv_global(0x13cdf88) = (U)r.range(0, 0x7fffff), rpv_global(0x10f2500) = (U)r.range(0, 0x7fffff), rpv_global(0x10edcd0) = r.range(0, 2) ? r.next() : 0;
    rpq_table(AU_D, CHOSEN_TABLES, {AUV(0xb8, 70016b1, AuAny, AuW, AuW, AuW), AUV(0xac, 70016b2, AuAny, AuW, AuW, AuW), AUV(0x44, 70016b3, AuAny, AuW, AuW)});
    rpq_table(AU_A, CHOSEN_TABLES + 0x100, {AUV(0, 70016b4, AuAny, AuW, AuW), AUV(8, 70016b5, AuAt<0x14000>, AuW, AuW, AuW, AuW), AUV(0xc, 70016b6, AuAny, AuW)});
    rpq_table(AU_B, CHOSEN_TABLES + 0x140, {AUV(0, 70016b7, AuAny, AuW, AuW), AUV(8, 70016b8, AuAt<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 70016b9, AuAny, AuW)});
    rpq_table(AU_C, CHOSEN_TABLES + 0x180, {AUV(4, 70016ba, AuAny, AuW)});
    for (U it : {(U)AU_A, (U)AU_B, (U)AU_C}) *arena<uint16_t>(it + 4) = (uint16_t)r.range(1, 3);
    rpq_table(CHOSEN_LAND, CHOSEN_TABLES + 0x200, {{0x2c, (void *)&chosen_square}});
    *arena<U>(CHOSEN_ALL + 0x2c) = r.next(), *arena<U>(CHOSEN_ALL + 0x54) = ic_p(CHOSEN_LAND);
    au_floats(r, CHOSEN_LAND + 0xc, CHOSEN_LAND + 0x1c, 60), au_floats(r, IC_SELF + 0x200, IC_SELF + 0x20c, 90);
    uint8_t *const self = arena<uint8_t>(IC_SELF);
    const int left = r.range(0, 250), top = r.range(0, 250);
    self[0x15c] = (uint8_t)(left + r.range(0, 4)), self[0x15d] = (uint8_t)(top + r.range(0, 4)), self[0x15e] = (uint8_t)(left + r.range(0, 4)), self[0x15f] = (uint8_t)(top + r.range(0, 4));
    self[0x211] = (uint8_t)(r.range(0, 3) ? r.range(1, 255) : 0), ic_self(0x198) = r.range(0, 1) ? r.next() : 0;
}
static void streaks_scene(Rng &r) {
    au_fresh(r, 0x18000);
    for (U k = 0; k < 24; k++) (float &)rpv_global(0x13e4880 + k * 4) = r.real(-1, 1);
    rpv_global(0x13e48d0) = r.next();
    rpq_table(AU_A, CHOSEN_TABLES, {AUV(8, 70016c0, AuAt<0x14000>, AuW, AuW, AuW, AuW), AUV(0xc, 70016c1, AuAny, AuW), AUV(0x14, 70016c2, AuAny, AuW)});
    rpq_table(AU_D, CHOSEN_TABLES + 0x100, {AUV(0xb0, 70016c3, AuAny, AuW, AuW, AuW), AUV(0xc8, 70016c4, AuAny, AuW, AuW), AUV(0x34, 70016c5, AuAny, AuW), AUV(0x44, 70016c6, AuAny, AuW, AuW), AUV(0x50, 70016c7, AuAny, AuW)});
    ic_self(8) = r.range(0, 7) ? (U)r.range(1, 2048) : r.next() | 1, ic_self(0xc) = r.range(0, 7) ? (U)r.range(1, 2048) : r.next() | 1, ic_self(0x34) = ic_p(AU_A);
    ic_self(0x84) = (U)r.range(0, 3), ic_self(0x88) = (U)r.range(0, 4), *arena<uint8_t>(IC_SELF + 0x64) = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0);
    float *const self = arena<float>(IC_SELF);
    self[0x8c / 4] = r.real(0.5f, 1), self[0x90 / 4] = r.range(0, 5) ? r.real(0, 1.2f) : r.real(0, 9), self[0x94 / 4] = r.real(-3, 3);
}
#else
    au_tests({
        {0xa93a50, chosen_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), (U)0; },
         {AU(cd75c0, AuAny, AuW), AUF(bec340, AuAt<AU_A>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_B>, AuW, AuW), AUC(40a090, AuAt<CHOSEN_ALL>), AU(800860, AuAny, AuW), AU(a91d70, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW),
          AUF(be8fe0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(abe230, AuAny, AuW)},
         {0x1400304, 0x14002fc, 0x13d0db8, 0x13d0e34, 0x13cdf88, 0x10f2500, 0x10edcd0, 0x10f2514, 0x10f2518}, 6000},
        {0xc1d7e0, streaks_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_D)), (U)0; },
         {AU(bfc470, AuAny, AuW), AU(c1cd50, AuAny, AuW, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)},
         {0x13e4880, 0x13e4884, 0x13e4888, 0x13e488c, 0x13e4890, 0x13e4894, 0x13e4898, 0x13e489c, 0x13e48a0, 0x13e48a4, 0x13e48a8, 0x13e48ac, 0x13e48b0, 0x13e48b4, 0x13e48b8, 0x13e48bc, 0x13e48c0, 0x13e48c4, 0x13e48c8, 0x13e48cc, 0x13e48d0, 0x13e48d4, 0x13e48d8, 0x13e48dc},
         4000},
    });
#endif
