// Pictures that slide, squares in view, clips by the time (forever/src/rewrite/repeats_zv.cpp).
#if EQUIV_PART == 1
enum : U { SLIDE_DEVICE = AU_A, SLIDE_TOLD = 0x10800 };
static void slide_device(Rng &r) {
    rpv_global(0x13d0db8) = ic_p(SLIDE_DEVICE), rpv_global(0x1103c58) = ic_p(SLIDE_TOLD - 0x300);
    for (U i = 0; i < 3; i++) {
        const U at = SLIDE_TOLD + 0x100 + i * 0x10;
        *arena<U>(SLIDE_TOLD + (i == 0 ? 0x10 : i == 1 ? 0x20 : 0x24)) = ic_p(at);
        *arena<U>(at) = ic_p(SLIDE_TOLD + 0x140), *arena<U>(SLIDE_TOLD + 0x154) = ic_p(SLIDE_TOLD + 0x180);
        static const uint8_t KINDS[] = {0x1c, 0x1c, 0x0a, 0x10, 0x04}, MANY[] = {0, 0, 1, 0x7f, 0x80};
        const int which = r.range(0, 4);
        *arena<uint8_t>(at + 8) = MANY[which] > 0x7f ? 0x10 : KINDS[r.range(0, 4)], *arena<uint8_t>(at + 9) = MANY[which], *arena<uint16_t>(at + 0xa) = (uint16_t)(r.range(0, 8) * 4);
    }
}
static void slide_scene(Rng &r) {
    au_fresh(r, 0x11000), slide_device(r);
    rpq_table(SLIDE_DEVICE, AU_T, {AUV(0xb0, 7000f00, AuAny, AuW, AuW, AuW)});
    rpv_global(0x10edb38) = r.range(0, 15) != 0, rpv_global(0x1106dc1) = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu;
    for (U k : {0x164u, 0x180u}) {
        const U its = AU_B + (k & 0xf0);
        *arena<U>(IC_SELF + k) = ic_p(its), *arena<uint16_t>(its + 0x30) = (uint16_t)r.range(1, 3), *arena<U>(its + 0x34) = ic_p(its + 0x40), *arena<U>(its + 0x40) = ic_p(its + 0x48), *arena<U>(its + 0x48) = ic_p(its + 0x50);
    }
    for (U k = 0x1b4; k < 0x1c4; k += 4) *arena<float>(IC_SELF + k) = r.range(0, 5) ? r.real(-9, 9) : (float)r.range(-3, 3);
    *arena<U>(0x60) = r.next(), *arena<float>(0x64) = r.real(0, 1), *arena<float>(0x68) = r.real(0, 1), au_floats(r, 0x80, 0xa0, 5);
}
static void places_scene(Rng &r) {
    au_fresh(r, 0x12000);
    const auto at = [](U where) { return arena<float>(IC_SELF + where); };
    for (U k : {0x1f0u, 0x1f4u, 0x280u, 0x284u}) *at(k) = r.range(0, 4) ? r.real(-3, 3) : (float)r.range(-2, 2);
    *arena<float>(0x6c) = r.range(0, 5) ? r.real(0, 1) : 0, *at(0x31c) = r.range(0, 3) ? r.real(-0.5f, 0.5f) : *arena<float>(0x6c);
    *arena<U>(AU_A + 0x314) = r.range(0, 3) ? r.next() | 1 : r.next() & ~0xffu;
    rpv_global(0x133a0f4) = r.next(), rpv_global(0x133a158) = 1;
    for (U i = 0; i < 3; i++) *(float *)(uintptr_t)(0x14002c0 + i * 4) = r.real(-6, 12);
    const U many = (U)r.range(0, 4);
    *arena<U>(IC_SELF + 0x2c) = ic_p(0x10a00);
    for (U i = 0; i <= many; i++) {
        const U node = 0x10a00 + i * 0x10, place = 0x10b00 + i * 0x20, part = 0x11000 + i * 0x400;
        *arena<U>(node) = i < many ? ic_p(node + 0x10) : 0, *arena<U>(node + 8) = ic_p(place);
        rsr_ref(r, place + 4, ic_p(part), 1, 0x10c00 + i * 0x40);
        for (U c = 0; c < 4; c++) {
            const float low = *arena<float>(part + 0x350 + c * 4) = r.real(-20, 2);
            *arena<float>(part + 0x360 + c * 4) = low + r.real(1, 40);
            if (c < 3 && r.range(0, 30) == 0) *arena<float>(part + (r.range(0, 1) ? 0x350 : 0x360) + c * 4) = *(float *)(uintptr_t)(0x14002c0 + c * 4);
        }
    }
}
static void clip_scene(Rng &r) {
    au_fresh(r, 0x12000);
    rpv_global(0x1341354) = 0, rpv_global(0x13ce600) = 1;
    const U many = (U)r.range(0, 4);
    *arena<U>(IC_SELF + 0x4c) = ic_p(0x10800), *arena<U>(IC_SELF + 0x50) = many;
    *arena<U>(IC_SELF + 0x54) = ic_p(0x10800 + (many && r.range(0, 3) ? many - 1 : 5) * 0x1c);
    float all = 0;
    for (U i = 0; i < 6; i++) {
        rsr_ref(r, 0x10800 + i * 0x1c + 4, ic_p(0x11000 + i * 0x100), 1, 0x10a00 + i * 0x40);
        const float length = *arena<float>(0x11000 + i * 0x100 + 0xbc) = r.range(0, 1) ? (float)r.range(1, 6) : r.real(0.1f, 6);
        if (i < many) all += length;
    }
    rsr_ref(r, IC_SELF + 0x60, r.range(0, 3) ? ic_p(AU_A) : 0, 0, AU_D);
    const auto when = [&] { return r.range(0, 7) == 0 ? -r.real(0, 9) : r.range(0, 2) ? r.real(0, all * 1.2f + 1) : (float)r.range(0, 30); };
    *arena<float>(IC_SELF + 0x48) = when(), *arena<float>(AU_A + 0x100) = r.range(0, 2) ? when() : 0, *arena<uint8_t>(AU_A + 0xfc) = r.range(0, 1);
    *arena<uint8_t>(IC_SELF + 0x94) = r.range(0, 1), *arena<U>(IC_SELF + 0x98) = (U)r.range(-1, 5);
}
static void __thiscall field_seen(U self, U camera, int *first, int *last, int *left, int *right) {
    h6_note<0x8beef0>(self, camera);
    *first = (int)(dev_next() % 3), *last = *first + (int)(dev_next() % 4) - 1;
    for (int i = 0; i < 6; i++) left[i] = (int)(dev_next() % 3), right[i] = left[i] + (int)(dev_next() % 4) - 1;
}
static void field_scene(Rng &r) {
    au_fresh(r, 0x12000), slide_device(r), au_floats(r, AU_B, AU_B + 0x40, 3);
    rpq_table(SLIDE_DEVICE, AU_T, {AUV(0xb4, 7000f01, AuAt<AU_B>, AuW, AuW), AUV(0xb8, 7000f02, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7000f03, AuAny, AuW, AuW, AuW), AUV(0x44, 7000f04, AuAny, AuW, AuW)});
    *arena<uint8_t>(IC_SELF + 0x38) = r.range(0, 2) != 0, *arena<uint8_t>(IC_SELF + 0x3c) = (uint8_t)r.range(1, 6), *arena<U>(IC_SELF + 0x40) = ic_p(0x10c00), *arena<U>(IC_SELF + 0x48) = (U)r.range(-1, 3);
    rpv_global(0x12f018c) = r.range(0, 3) ? ic_p(AU_C) : 0, *arena<uint8_t>(AU_C + 0x12) = r.range(0, 1), rpv_global(0x1400304) = r.next();
    for (U i = 0; i < 40; i++) {
        const U square = 0x10c00 + i * 0x34;
        *arena<U>(square + 0x14) = ic_p(0x11800 + i * 0x10), *arena<uint8_t>(square + 0x30) = r.range(0, 3) != 0;
        for (U k = 0; k < 4; k++) if (r.range(0, 2) == 0) *arena<U>(0x11800 + i * 0x10 + k * 4) = 0;
    }
}
static void __thiscall layered_counted(U self) { h6_note<0xcd6480>(self), rpx_words<0xcd6481, 16>((const void *)(uintptr_t)(*arena<U>(SLIDE_TOLD + 0x154) + *arena<uint16_t>(SLIDE_TOLD + 0x10a))); }   // (what was told at once, as it is when it is drawn)
static void layered_scene(Rng &r) {
    field_scene(r);
    for (U i = 0; i < 0xc00; i += 4) *arena<U>(0x12400 + i) = r.next();
    *arena<U>(SLIDE_TOLD + 0x14) = *arena<U>(SLIDE_TOLD + 0x20), *arena<uint8_t>(IC_SELF + 0x38) = r.range(0, 5) == 0, *arena<uint8_t>(IC_SELF + 0x70) = r.range(0, 1), *arena<uint8_t>(AU_C + 0x12) = r.range(0, 4) == 0;
    *arena<uint8_t>(IC_SELF + 4) = (uint8_t)r.range(1, 200), *arena<uint8_t>(IC_SELF + 5) = (uint8_t)r.range(1, 200), au_floats(r, IC_SELF + 0xc, IC_SELF + 0x14, 9), *arena<float>(IC_SELF + 0x14) = r.real(0.1f, 9), *arena<float>(IC_SELF + 0x18) = r.real(0.1f, 9);
    *arena<U>(IC_SELF + 0x44) = (U)r.range(-1, 3), *arena<U>(IC_SELF + 0x4c) = ic_p(0x12400), *arena<U>(IC_SELF + 0x50) = ic_p(0x12500), rpv_global(0x1311614) = ic_p(0x12600), rpv_global(0x131161c) = ic_p(0x12700);
    au_floats(r, 0x12400, 0x12600, 3), au_floats(r, 0x12600, 0x12650, 3);
    for (U i = 0; i < 40; i++) {
        *arena<U>(0x10c00 + i * 0x34 + 0x10) = ic_p(0x11b00 + i * 0x10);
        for (U k = 0; k < 4; k++) if (r.range(0, 3)) *arena<U>(0x11b00 + i * 0x10 + k * 4) = 0;
    }
    *arena<U>(0x12888) = ic_p(0x12900), *arena<U>(0x12940) = ic_p(0x12a00), rpv_global(0x1311490) = ic_p(0x12b00);
    for (U at : {0x12a00u, 0x12b00u}) *arena<uint16_t>(at + 0x30) = (uint16_t)r.range(1, 3), *arena<U>(at + 0x34) = ic_p(at + 0x80), *arena<U>(at + 0x80) = ic_p(at + 0x90), *arena<U>(at + 0x90) = ic_p(at + 0xa0);
    for (U at : {0x1311554u, 0x1311474u, 0x13114e4u}) rpv_global(at) = r.next();
}
static void splash_name(U *self, const char *name) { h9c_note(0xbcfb10, name), self[0] = 1 + (dev_next() & 1), self[3] = 0xf4000000u | dev_next() >> 8; }
static U *__thiscall splash_text(U *self, const char *name) { return splash_name(self, name), self; }
static long double __cdecl splash_random() {
    dev_note(0x475180, 1);
    const U n = dev_next();
    return *arena<U>(0x60) ? (n % 2 ? -1.5L : 0.5L) : (long double)(float)((n >> 8) / 16777216.0);   // (one near none at all)
}
static void splash_scene(Rng &r) { au_fresh(r), rpv_global(0x10ec9e4) = r.next(), rpv_global(0x13d0e04) = r.next(), *arena<U>(0x60) = r.range(0, 2) == 0; }
static U splash_call(void *fn) {   // (what it makes at 0x133a388: seen, then as it was)
    enum : U { MADE = 0x133a388, SIZE = 0x1078 };
    static uint8_t was[SIZE];
    memcpy(was, (void *)(uintptr_t)MADE, SIZE), memset((void *)(uintptr_t)MADE, 0x3c, SIZE);
    const U got = ((U(__fastcall *)(void *))fn)(AU_SELF);
    memcpy(arena<void>(0x18000), (void *)(uintptr_t)MADE, SIZE), memcpy((void *)(uintptr_t)MADE, was, SIZE);
    return got;
}
#else
    au_tests({
        {0x9e66b0, slide_scene, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, void *))fn)(AU_SELF, a[0], a[1], a[2], arena<void>(0x80)), 0u; },
         {{0x4377e0, (void *)aua_given}, AUF(4548d0, AuAny, AuOut<32>, AuX), AUC(425920, AuAny), AU(9fbc60, AuAny, AuW, AuIn<32>), AU(402c40, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW),
          AU(9e6290, AuAny, AuX, AuIn<1>, AuIn<1>, AuIn<1>, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX),
          AU(9e63c0, AuAny, AuX, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX), AU(ceff50, AuAny, AuW, AuW, AuW), AU(cf0c00, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)},
         {0x13d0db8, 0x1103c58, 0x10edb38, 0x1106dc1}, 20000},
        {0x92d560, places_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)), 0u; },
         {AU(92c710, AuAny, AuW), AU(92bf40, AuAny, AuW), AUC(624440, AuAt<AU_A>), AU(912f30, AuYes, AuW), AU(915bb0, AuAny, AuW, AuW)}, {0x133a0f4, 0x133a158, 0x14002c0, 0x14002c4, 0x14002c8}, 40000},
        {0xaf1460, clip_scene, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)); }, {}, {0x1341354, 0x13ce600}, 40000},
        {0x8c0cf0, field_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {{0x4377e0, (void *)aua_given}, AUC(425920, AuAny), AU(9fcaf0, AuAny, AuW), AUF(c1fc30, AuAny, AuInOut<16>, AuX), AU(cd69c0, AuAny, AuW), {0x8beef0, (void *)&field_seen}, AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW),
          AUF(4668d0, AuAny, AuOut<16>, AuW, AuIn<2>)},
         {0x13d0db8, 0x1103c58, 0x12f018c, 0x1400304}, 20000},
        {0x8c8d30, layered_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {{0x4377e0, (void *)aua_given}, AUC(425920, AuAt<0x12800>), AU(9fcaf0, AuAny, AuW), AUF(c1fc30, AuAny, AuInOut<16>, AuX), AU(cd69c0, AuAny, AuW), {0x8beef0, (void *)&field_seen}, {0xcd6480, (void *)&layered_counted}, AU(cd63a0, AuAny, AuW, AuW, AuW),
          AUF(4668d0, AuAny, AuOut<16>, AuW, AuIn<2>), {0x447610, (void *)aua_paint}},
         {0x13d0db8, 0x1103c58, 0x12f018c, 0x1400304, 0x1311614, 0x131161c, 0x1311490, 0x1311554, 0x1311474, 0x13114e4}, 20000},
        {0x94e790, splash_scene, splash_call,
         {{0xbcdfc0, (void *)h6_alloc}, {0xbcfb10, (void *)&splash_text}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbdf160, (void *)&h6_lookup<0xbdf160>}, AU(cd2b30, AuAny, AuW, AuW),
          {0xddcf99, (void *)&h6sv<0xddcf99, U, U, U, U, U>}, {0x475180, (void *)&splash_random}, AU(94ce10, AuAny, AuW), AUF(bd95b0, AuAt<AU_C>, AuW, AuIn<6>, AuW)},
         {0x10ec9e4, 0x13d0e04}, 3000},
    });
#endif
