// A train's length, its stops, what is seen from it, and a thing shown by itself (forever/src/rewrite/repeats_zx.cpp).
#if EQUIV_PART == 1
enum : U { TRAIN_CARS = 0x10800, TRAIN_REFS = 0x10900, TRAIN_ITS = 0x11000, TRAIN_SHAPES = 0x13800 };
// five cars, from the second on theirs: the one before is there as well
static void train_cars(Rng &r, U many) {
    *arena<U>(IC_SELF + 0xc0) = ic_p(TRAIN_CARS), *arena<U>(IC_SELF + 0xc4) = many;
    for (U i = 0; i < 5; i++) {
        const U car = TRAIN_ITS + i * 0x500, shape = TRAIN_SHAPES + i * 0x40;
        rsr_ref(r, TRAIN_CARS + i * 0x1c + 4, ic_p(car), 0, TRAIN_REFS + i * 0x40);
        *arena<U>(car + 0x164) = r.range(0, 2) ? 5 : (U)r.range(3, 6), *arena<U>(car + 0x414) = ic_p(shape), *arena<U>(shape + 0xd4 - 0xc0) = 0;
        *arena<U>(shape + 0x3c) = 0, *arena<float>(car + 0x190) = r.real(0, 20);
    }
}
static U __thiscall train_kept(U slot, const U *reference) {
    h6_note<0x560f00>(slot, reference[0], reference[1], reference[5], reference[6] & 0xff), dev_note(0x560f00, reference[2]);
    return dev_next();
}
static void length_scene(Rng &r) {
    au_fresh(r, 0x13000), rc_noise(r, 0x14000, 0x15000), au_floats(r, 0x15000, 0x15080, 9), *arena<U>(0x2c) = 0x16000;
    for (U g : {0x12f50d4u, 0x12f5638u, 0x12f5544u, 0x12f54e0u}) rpv_global(g) = 0;
    train_cars(r, (U)r.range(-1, 5));
    for (U i = 0; i < 5; i++) {
        const U holder = 0x14000 + i * 0x200, shape = holder + 0x100;
        *arena<U>(TRAIN_ITS + i * 0x500 + 0x414) = ic_p(holder), *arena<U>(holder + 0xd4) = ic_p(shape);
        for (U k = 0xc; k < 0x1c; k += 4) *arena<float>(shape + k) = k >= 0x14 && r.range(0, 5) == 0 ? (r.range(0, 1) ? -999.0f : -1000.0f) : r.real(-1, 4);
    }
    rsr_ref(r, IC_SELF + 0xdc, r.range(0, 1) ? ic_p(AU_A) : 0, 0, AU_D), rsr_ref(r, IC_SELF + 0x48, ic_p(0x14c00), 0, AU_D + 0x40);
    rsr_ref(r, 0x14c00 + 0x364, r.range(0, 5) ? ic_p(AU_B) : 0, 0, AU_D + 0x80);
    *arena<U>(AU_C + 0x20) = ic_p(AU_C + 0x40), *arena<U>(AU_C + 0x40) = *arena<U>(AU_C + 0x44) = ic_p(AU_C + 0x40);
}
static void stops_scene(Rng &r) {
    au_fresh(r, 0x13000), *arena<U>(0x2c) = 0x16000;
    rpv_global(0x12f50d4) = 0, rpv_global(0x12f5608) = 1, rpv_global(0x12f5544) = 2;
    train_cars(r, (U)r.range(-1, 4));
    enum : U { NEXT = AU_A };
    rsr_ref(r, IC_SELF + 0x84, r.range(0, 9) ? ic_p(0x10a80) : 0, 1, AU_D), rsr_ref(r, 0x10a80 + 0x15c, r.range(0, 1) ? ic_p(AU_B) : 0, 1, AU_D + 0x40);
    rsr_ref(r, IC_SELF + 0x104, ic_p(NEXT), 1, AU_D + 0x80), rsr_ref(r, IC_SELF + 0x48, ic_p(AU_B), 2, AU_D + 0xc0);
    rpq_table(NEXT + 0x40, AU_T, {AUV(0x94, 7001100, AuAt<AU_C>, AuW)}), *arena<float>(NEXT + 0x1c0) = r.real(0, 90);
    rpq_table(IC_SELF, AU_T + 0x100, {AUV(0x34, 7001101, AuAny, AuW, AuW)});
    static const U KINDS[] = {0x25, 0x5d, 0x5e, 0x5f, 0x24, 0x60};
    *arena<U>(AU_C + 0x10) = KINDS[r.range(0, 5)], *arena<float>(IC_SELF + 0x6c) = r.real(0, 60), *arena<float>(IC_SELF + 0x68) = r.real(0, 60);
    *arena<float>(IC_SELF + 0x70) = r.range(0, 1) ? r.real(-30, 30) : (float)r.range(-6, 6) * 2.5f, au_floats(r, 0x60, 0xa0, 9);
}
static void seen_scene(Rng &r) {
    au_fresh(r, 0x13000);
    rpv_global(0x12f50d4) = 0, rpv_global(0x10edcd8) = r.range(0, 1) ? r.next() : 0;
    enum : U { CAR = 0x10800, FROM = 0x10c00, SEAT = 0x10e00 };
    rsr_ref(r, IC_SELF + 0xc4, ic_p(CAR), 0, AU_D), au_floats(r, CAR + 0x190, CAR + 0x310, 5), au_floats(r, FROM + 0x60, FROM + 0xa0, 5), au_floats(r, SEAT + 0x1e0, SEAT + 0x1ec, 5);
    for (U k : {0x250u, 0x280u}) *arena<uint8_t>(CAR + k) = r.range(0, 1);
    *arena<U>(IC_SELF + 0xdc) = (U)r.range(-3, 5), *arena<U>(IC_SELF + 0xf4) = ic_p(FROM), *arena<U>(SEAT + 0x1c8) = (U)r.range(1, 4);
    *arena<uint8_t>(IC_SELF + 0xf8) = r.range(0, 3) == 0, *arena<uint8_t>(IC_SELF + 0x110) = r.range(0, 3) == 0, au_floats(r, IC_SELF + 0x50, IC_SELF + 0xbc, 5);
    *arena<U>(0x12000 + 0x6f4) = ic_p(AU_A), *arena<U>(AU_A + 0x158) = (U)(r.range(0, 3) ? 2 : r.range(1, 3)), *arena<uint8_t>(AU_B + 1) = (uint8_t)(r.range(0, 5) ? r.range(0, 4) : 0x80);
}
static void itself_scene(Rng &r) {
    au_fresh(r, 0x11000), *arena<U>(0x2c) = 0x16000;
    rpv_global(0x13d3170) = r.next(), rpv_global(0x1341840) = r.next(), rpv_global(0x1103b6c) = r.next(), rpv_global(0x13d0e04) = r.next();
    rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(0x10800) : 0, rpv_global(0x1106d8c) = r.range(0, 1) ? r.next() | 1 : 0;
    *arena<U>(IC_SELF + 0x50) = ic_p(AU_A);
    rpq_table(AU_A, AU_T, {AUV(0xcc, 7001102, AuAt<AU_B>, AuW), AUV(0xa4, 7001103, AuAny, AuW, AuW, AuW)}), rpq_table(AU_B, AU_T + 0x100, {AUV(4, 7001104, AuUpTo<3000>, AuW), AUV(8, 7001105, AuUpTo<3000>, AuW)});
}
#else
    au_tests({
        {0x565030, length_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {AU(50b330, AuAt<0x15000>, AuW, AuOut<16>), AU(50b310, AuAt<0x15040>, AuW, AuOut<16>), AU(59b030, AuAny, AuW), AU(805700, AuAt<AU_C>, AuW), {0x560f00, (void *)&train_kept}, AU(8055c0, AuAny, AuW, AuW)},
         {0x12f50d4, 0x12f5638, 0x12f5544, 0x12f54e0}, 20000},
        {0x5665f0, stops_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(0x60), arena<void>(0x90)), 0u; },
         {AU(bc78f0, AuFloat, AuW), AU(564420, AuAny, AuW), {0x5dbcd0, (void *)&rsr_stop}, {0x59a1e0, (void *)&rsr_passes}, AU(525a50, AuAny, AuW, AuW), AU(5cbe70, AuAny, AuW, AuW), AU(5a1600, AuFloat, AuW)},
         {0x12f50d4, 0x12f5608, 0x12f5544}, 30000},
        {0x5094b0, seen_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {{0xbedac0, (void *)&round_turned}, AU(510d90, AuAt<0x10e00>, AuW, AuW), AU(510d30, AuAny, AuW), AU(560f80, AuAt<0x12000>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_B>, AuW), AU(518400, AuUpTo<4>, AuW), AU(506ed0, AuAny, AuW)},
         {0x12f50d4, 0x10edcd8}, 40000},
        {0x43a0c0, itself_scene, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; },
         {{0xbcdfc0, (void *)h6_alloc}, {0xbcfb10, (void *)&splash_text}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbdf1a0, (void *)&h6_lookup<0xbdf1a0>}, AU(9df950, AuAny, AuW),
          AUC(a63450, AuAt<0x10800>), AU(454b20, AuAt<0x10c00>, AuW, AuW), AUC(8ea330, AuAny), AU(8e6150, AuAny, AuW, AuIn<3>), AU(428090, AuAny, AuW, AuIn<3>)},
         {0x13d3170, 0x1341840, 0x1103b6c, 0x13d0e04, 0x13429a8, 0x1106d8c}, 5000},
    });
#endif
