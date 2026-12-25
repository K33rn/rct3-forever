// Squares that face the camera, cells beside edges, joints (forever/src/rewrite/repeats_zu.cpp).
#if EQUIV_PART == 1
static void beside_scene(Rng &r) {
    au_fresh(r, 0x13000);
    const auto at = [](U where) { return arena<U>(IC_SELF + where); };
    // a grid that says where a cell's corners are, by its own class
    rpq_table(AU_A, AU_T, {AUV(0x2c, 7000e02, AuAny, AuW, AuOut<16>, AuW, AuW)});
    arena<float>(AU_A)[5] = r.real(1, 30), arena<float>(AU_A)[6] = r.real(1, 30), *arena<uint8_t>(AU_A + 4) = (uint8_t)r.range(0, 9);
    *arena<U>(AU_B + 0x54) = ic_p(AU_A);
    *at(0x1b0) = ic_p(AU_C), *at(0x1b4) = (U)r.range(0, 9), *at(0x130) = ic_p(0x10800), *at(0x138) = (U)r.range(1, 5);
    for (U i = 0; i < 6; i++) {
        *arena<U>(0x10800 + i * 0x2c + 0x18) = (U)r.range(0, 9) % 6;
        for (U k = 0; k < 4; k++) *arena<U>(0x10800 + i * 0x2c + k * 4) = (U)r.range(0, 15);
    }
    for (U k = 0x60; k < 0xa0; k += 4) *arena<float>(k) = r.real(-20, 20);
    if (r.range(0, 9) == 0) for (U k = 0x70; k < 0x90; k += 4) *arena<U>(k) = *arena<U>(0x60 + (k & 0xf));
}
// (says which cells there are: as many as before, which the start sets to none)
static U __thiscall beside_edge(U self, float *a, float *b, U side) {
    for (int k = 0; k < 3; k++) dev_note(0x91df50, ((U *)a)[k]), dev_note(0x91df50, ((U *)b)[k]);
    dev_note(0x91df50, side);
    *(U *)(uintptr_t)(self + 0x138) = *(U *)(uintptr_t)(self + 0x138) + dev_next() % 2;
    for (U i = 0; i < *(U *)(uintptr_t)(self + 0x1b4); i++) if (dev_next() % 3 == 0) arena<U>(AU_C)[i * 2 + dev_next() % 2] = dev_next() % 12;
    return 0;
}
static U __thiscall beside_cell(U self, U x, U z, uint8_t *u, uint8_t *v) { return dev_note(0x8bcc90, self), dev_note(0x8bcc90, x), dev_note(0x8bcc90, z), *u = (uint8_t)dev_next(), *v = (uint8_t)dev_next(), 0; }

static void specks_scene(Rng &r) {
    au_fresh(r, 0x13000);
    const auto at = [](U where) { return arena<U>(IC_SELF + where); };
    rpq_table(AU_A, AU_T, {AUV(0xb4, 7000e03, AuAt<AU_A + 0x40>, AuW, AuW), AUV(0xac, 7000e04, AuAny, AuW, AuW, AuW)});
    au_floats(r, AU_A + 0x40, AU_A + 0x80, 1);
    if (r.range(0, 9) == 0) for (U k : {8u, 0x18u, 0x28u}) if (r.range(0, 3)) *arena<U>(AU_A + 0x40 + k) = 0;
    rpv_global(0x13d0db8) = ic_p(AU_A), rpv_global(0x13d0e34) = r.next();
    *at(0x208) = (U)r.range(5, 40), *at(0x204) = ic_p(0x12000), *at(0x20c) = ic_p(0x12c00), *at(0x7c) = ic_p(AU_B), *at(0x90) = ic_p(AU_B + 0x40);
    for (U i = 0; i < 4; i++) *arena<U>(AU_B + 0x40 + i * 4) = (U)r.range(0, 2);
    for (U i = 0; i < 3; i++) {
        const U source = 0x10800 + i * 0x200, picture = AU_C + i * 0x40;
        *arena<U>(AU_B + i * 4) = ic_p(source), *arena<U>(source + 0x94) = ic_p(0x11000 + i * 0x400), *arena<U>(source + 0x9c) = (U)r.range(0, 6), *arena<U>(source + 0x1b0) = ic_p(picture);
        *arena<float>(source + 0x4c) = r.real(-3, 3), au_floats(r, source + 0x128, source + 0x140, 3), *arena<float>(source + 0x128) = r.real(0.1f, 3);
        U *const it = arena<U>(picture);
        it[0] = (U)r.range(0, 4), it[1] = ic_p(AU_D), it[2] = (U)r.range(1, 999), it[4] = (U)r.range(0, 2), arena<float>(picture)[5] = r.real(0.1f, 2);
        for (U s = 0; s < 6; s++) {
            const U speck = 0x11000 + i * 0x400 + s * 0x90;
            au_floats(r, speck + 0x10, speck + 0x80, 9), *arena<float>(speck) = r.real(0, 0.99f), *arena<float>(speck + 4) = r.real(0, 20), *arena<U>(speck + 0x80) = (U)(r.range(0, 3) == 0);
        }
    }
    au_floats(r, AU_D + 0x40, AU_D + 0x90, 1);
    for (U i = 0; i < 5; i++) *arena<U>(AU_D + i * 4) = ic_p(AU_D + 0x40 + i * 0x10);
    arena<U>(0x60)[0] = (U)r.range(0, 1), arena<U>(0x60)[1] = (U)r.range(0, 4), arena<U>(0x60)[2] = (U)r.range(0, 30), arena<U>(0x60)[3] = (U)(r.range(0, 5) == 0);
}
// the card's rooms: for corners at 0x10e00, for their order at 0x10e40, what is drawn at 0x10e80
static void specks_rooms(Rng &r) {
    rpq_table(AU_A, AU_T, {AUV(0xb4, 7000e03, AuAt<AU_A + 0x40>, AuW, AuW), AUV(0xac, 7000e04, AuAny, AuW, AuW, AuW), AUV(0x44, 7000e06, AuAny, AuW, AuW)});
    rpq_table(0x10e00, AU_T + 0x100, {AUV(8, 7000e07, AuMaybe<0x12000>, AuW, AuW, AuW, AuW), AUV(0xc, 7000e08, AuAny, AuW), AUV(0, 7000e09, AuAny, AuW, AuW)});
    rpq_table(0x10e40, AU_T + 0x120, {AUV(8, 7000e0a, AuMaybe<0x12c00>, AuW, AuW, AuW, AuW), AUV(0xc, 7000e0b, AuAny, AuW), AUV(0, 7000e0c, AuAny, AuW, AuW)});
    rpq_table(0x10e80, AU_T + 0x140, {AUV(4, 7000e0d, AuAny, AuW)});
    for (U at : {0x10e04u, 0x10e44u, 0x10e84u}) *arena<uint16_t>(at) = (uint16_t)r.range(1, 2);
}
static void specks_unsorted(Rng &r) {
    specks_scene(r), specks_rooms(r);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, 1), a[1] = (U)r.range(0, 3), a[2] = a[0] + (U)r.range(0, 2) - (r.range(0, 9) == 0), a[3] = (U)r.range(0, 6), a[4] = (U)r.range(0, 20);
}
static void specks_sorted(Rng &r) {
    au_fresh(r, 0x13000), specks_rooms(r);
    rpv_global(0x13d0db8) = ic_p(AU_A), rpv_global(0x13d0e34) = r.next();
    *arena<U>(IC_SELF + 0x204) = ic_p(0x11000), *arena<U>(IC_SELF + 0x20c) = ic_p(AU_C);
    au_floats(r, 0x11000, 0x11000 + 24 * 0x44, 5);
    for (U i = 0; i < 24; i++) *arena<U>(AU_C + i * 8) = (U)r.range(0, 23);
    arena<U>(0x60)[0] = (U)r.range(0, 8), arena<U>(0x60)[1] = (U)r.range(0, 12);
}
static void edge_scene(Rng &r) {
    au_fresh(r, 0x13000);
    *arena<U>(AU_B + 0x54) = ic_p(AU_A);
    float *const grid = arena<float>(AU_A);
    grid[3] = r.real(-9, 9), grid[4] = r.real(-9, 9), grid[5] = r.range(0, 1) ? 4 : r.real(1, 9), grid[6] = r.range(0, 1) ? 4 : r.real(1, 9);
    *arena<U>(IC_SELF + 0x1b0) = ic_p(0x11000);
    for (U i = 0; i < 0x200; i++) *arena<U>(0x10c00 + i * 4) = (U)r.range(-3, 8);
    float *const from = arena<float>(0x60), *const to = arena<float>(0x70);
    for (int i = 0; i < 3; i++) from[i] = r.real(-15, 25), to[i] = r.range(0, 5) ? r.real(-15, 25) : from[i];
    if (r.range(0, 3) == 0) {   // through corners (and into the middle of a cell: one that misses its last cell is followed for ever)
        const float in = r.real(0.2f, 0.8f), cells = (float)r.range(1, 5);
        for (int i : {0, 2}) {
            const float size = grid[i ? 6 : 5], way = r.range(0, 1) ? 1.0f : -1.0f;
            from[i] = grid[i ? 4 : 3] + ((float)r.range(0, 4) + (way > 0 ? in : 1 - in)) * size, to[i] = from[i] + way * cells * size;
        }
    }
    if (r.range(0, 7) == 0) {   // nearly along an axis
        const int i = r.range(0, 1) ? 0 : 2;
        from[i] = grid[i ? 4 : 3] + ((float)r.range(0, 4) + r.real(0.2f, 0.8f)) * grid[i ? 6 : 5];
        to[i] = from[i] + (to[2 - i] - from[2 - i]) * r.real(-2e-4f, 2e-4f);
    }
    *arena<U>(0x80) = (U)r.range(1, 4);
}
static void joint_scene(Rng &r) {
    au_fresh(r, 0x11000);
    U *const self = arena<U>(IC_SELF);
    self[1] = ic_p(AU_A), au_floats(r, IC_SELF + 0x58, IC_SELF + 0x98, 2);
    *arena<U>(AU_A + 0x14) = (U)r.range(0, 6), *arena<U>(AU_A + 0x18) = ic_p(AU_A + 0x40), *arena<U>(AU_A + 0x40) = ic_p(AU_A + 0x60);
    *arena<U>(AU_A + 0x60) = (U)r.range(0, 9) % 5;
    au_floats(r, AU_B, AU_B + 0x40, 2);
    rpq_table(AU_C + 0x34, AU_T, {AUV(0, 7000e05, AuAt<AU_C>, AuW)}), *arena<U>(AU_C + 0xc) = (U)r.range(1, 4), *arena<U>(AU_C + 0x10) = ic_p(AU_C + 0x80);
    for (U i = 0; i < 4; i++) {
        const U joint = 0x10800 + i * 0x180;
        *arena<U>(AU_C + 0x80 + i * 4) = r.range(0, 7) ? ic_p(joint) : 0, *arena<U>(joint + 0x54) = i && r.range(0, 5) ? ic_p(joint - 0x180) : 0, *arena<uint8_t>(joint + 0x50) = (uint8_t)(r.range(0, 1) ? 0 : 1u << r.range(0, 6));
    }
    rpv_global(0x10ffa14) = r.next(), *arena<U>(0x60) = (U)r.range(0, 4);
}
static U __thiscall joint_moved(U self, U which, uint8_t *is_whole) { return dev_note(0xcc68c0, self), dev_note(0xcc68c0, which), *is_whole = (uint8_t)(dev_next() % 3 == 0), ic_p(AU_B); }
#else
    au_tests({
        {0x9d1580, specks_scene, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; },
         {AU(9d1120, AuAny, AuW, AuW), AU(9ce490, AuAny, AuW, AuW), AU(cd6480, AuAny, AuW), AU(9cee10, AuAny, AuW, AuW, AuW), AUF(9d11b0, AuAny, AuW, AuW)}, {0x13d0db8, 0x13d0e34}, 30000},
        {0x9cf070, specks_unsorted, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; },
         {AUF(bec340, AuAt<0x10e00>, AuW, AuW, AuW), AUF(bffb60, AuAt<0x10e40>, AuW, AuW), AUF(be8fe0, AuAt<0x10e80>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW), AU(cd6480, AuAny, AuW)},
         {0x13d0db8, 0x13d0e34}, 30000},
        {0x9cee10, specks_sorted, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; },
         {AUF(bec340, AuAt<0x10e00>, AuW, AuW, AuW), AUF(bffb60, AuAt<0x10e40>, AuW, AuW), AUF(be8fe0, AuAt<0x10e80>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW), AU(cd6480, AuAny, AuW)},
         {0x13d0db8, 0x13d0e34}, 20000},
        {0x9d11b0, [](Rng &r) { au_fresh(r), au_floats(r, AU_A, AU_A + 0x140, 9), *arena<U>(0x60) = (U)(r.range(0, 1) ? r.range(2, 4) : r.range(2, 39)); if (r.range(0, 1)) for (U i = 0; i < 40; i++) *arena<float>(AU_A + 4 + i * 8) = (float)r.range(0, 5); rpv_global(0x10ec9e0) = r.next() & 0x7fffffff; },
         [](void *fn) { return ((void(__fastcall *)(void *, U))fn)(arena<void>(AU_A), *arena<U>(0x60)), 0u; }, {}, {0x10ec9e0}, 20000},
        {0x91df50, edge_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x60), arena<void>(0x70), *arena<U>(0x80)), 0u; },
         {AUC(40a090, AuAt<AU_B>), AU(800860, AuAny, AuW), AU(91bf90, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(91c040, AuAny, AuW, AuW, AuW, AuW), AU(91d7d0, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 40000},
        {0x91fa80, beside_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, void *, void *))fn)(AU_SELF, arena<void>(0x60), arena<void>(0x70), arena<void>(0x80), arena<void>(0x90)), 0u; },
         {AUC(40a090, AuAt<AU_B>), AU(800860, AuAny, AuW), AU(91a1c0, AuAny, AuW, AuW), {0x8bcc90, (void *)&beside_cell}, {0x91df50, (void *)&beside_edge}}, {}, 40000},
        {0x861ae0, joint_scene, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)); },
         {AU(cef080, AuAt<AU_B>, AuW, AuW), AU(40be00, AuAt<AU_C>, AuW, AuW), AU(40c380, AuAny, AuW, AuW), {0xcc68c0, (void *)&joint_moved}, AU(c21380, AuAny, AuW, AuW)}, {0x10ffa14}, 30000},
    });
#endif
