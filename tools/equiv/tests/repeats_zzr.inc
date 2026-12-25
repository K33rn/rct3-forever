// Where one looks from in a seat, and a rail made of rings (forever/src/rewrite/repeats_zzr.cpp).
#if EQUIV_PART == 1
enum : U { RAIL_BLOCKS = 0x12c00, RAIL_TABLE = 0x12d00, RAIL_TRACKS = 0x12000, RAIL_PLACED = 0x12600, RAIL_CAR = 0x100 };
static U __thiscall seat_matrix(U self, float *to, const U *by) {
    h6_note<0x559d10>(self), rpx_words<0x70016a0, 16>(by);
    for (int k = 0; k < 16; k++) to[k] = dev_next() % 12 ? rpx_float() / (k < 12 ? 143 : 3) : 0;
    return dev_next();
}
static U __thiscall seat_part(U self, float *to) {
    dev_note(0x4c5ea0, self);
    if (dev_next() % 2) to = arena<float>(0x240);
    for (int k = 0; k < 3; k++) to[k] = rpx_float() / 30;
    return (U)(uintptr_t)to;
}
static U __thiscall seat_half(U self, float *to, U a) {
    h6_note<0x5c07f0>(self, a);
    if (dev_next() % 2) to = arena<float>(0x280);
    for (int k = 0; k < 11; k++) to[k] = rpx_float() / 30;
    return (U)(uintptr_t)to;
}
template <int LEAST> static int __thiscall seat_along(U self, U which) { return h6_note<0x5e1010>(self, which), (int)(dev_next() % 40) + LEAST; }
static void in_seat_scene(Rng &r) {
    au_fresh(r);
    rpv_global(0x12f5300) = 0, rpv_global(0x12f5544) = 1;
    rsr_ref(r, IC_SELF + 0x60, ic_p(AU_A), 0, RAIL_BLOCKS), rsr_ref(r, IC_SELF + 0x44, ic_p(AU_C), 1, RAIL_BLOCKS + 0x40);
    ic_self(0xdc) = ic_p(RAIL_CAR), *arena<U>(AU_D + 0x120) = (U)r.range(-6, 30);
    au_floats(r, AU_B + 0x50, AU_B + 0x90, 20), au_floats(r, AU_C + 0x848, AU_C + 0x850, 5);
}
static U __thiscall beside_spun(float *way, const U *about, U much) {
    rpx_words<0xbfb0b0, 3>((const U *)way), rpx_words<0x70016a2, 3>(about), dev_note(0x70016a3, much);
    for (int k = 0; k < 3; k++) way[k] = rpx_float() / 143;
    return dev_next();
}
static void rail_scene(Rng &r) {
    au_fresh(r, 0x18000);
    rpv_global(0x12f5608) = 0, rpv_global(0x130b5c8) = 1;
    const int its = r.range(0, 2);   // (the piece may come before those beside it in memory, or after)
    for (U k = 0; k < 3; k++) {
        const U it = RAIL_TRACKS + k * 0x200;
        rpq_table(it + 0x40, RAIL_TABLE, {AUV(0x94, 70016a1, AuAt<AU_D>, AuW)});
        *arena<uint8_t>(it + 0x190) = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0);
        rsr_ref(r, it + 0x98, ic_p(RAIL_PLACED + k * 0x140 - 0xf0), 1, RAIL_BLOCKS - 0x100 + k * 0x40);
        float *const placed = arena<float>(RAIL_PLACED + k * 0x140);
        for (int i = 0; i < 16; i++) placed[i] = i < 12 ? r.real(-0.6f, 0.6f) : r.real(-90, 90);
        if (r.range(0, 20) == 0) for (int i = 0; i < 12; i++) placed[i] = 0;
    }
    const U it = RAIL_TRACKS + (U)its * 0x200;
    for (U k = 0; k < 2; k++) {
        const int beside = r.range(0, 3);
        rsr_ref(r, it + 0x15c + k * 0x1c, beside < 3 ? ic_p(RAIL_TRACKS + (U)beside * 0x200) : 0, 0, RAIL_BLOCKS + k * 0x40);
    }
    *arena<float>(AU_A + 0xc) = r.real(0.5f, r.range(0, 5) ? 6 : 20), *arena<float>(AU_B + 0xc) = r.real(0.5f, r.range(0, 5) ? 6 : 20);
    if (r.range(0, 9) == 0) *arena<float>(AU_A + 0xc) = 0.6f;
    ic_self(0x14) = ic_p(0x14000), ic_self(0x18) = ic_p(0x17000), ic_self(0x1c) = (U)r.range(0, 6), ic_self(0x20) = (U)r.range(0, 9), ic_self(0x2c) = ic_p(0x100);
    *arena<U>(0x108) = ic_p(it), *arena<U>(0x10c) = r.range(0, 15) ? r.next() | 1 : r.next() & ~0xffu, *arena<U>(0x120) = r.range(0, 5) ? 0x5500 : 0x55aa;
}
#else
    au_tests({
        {0x4c6a40, in_seat_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), (U)0; },
         {AU(5c0040, AuAt<AU_D>, AuW), {0x5e1010, (void *)&seat_along<-3>}, AU(4c5890, AuAt<AU_B>, AuW), {0x5c07f0, (void *)&seat_half}, AU(532e30, AuAny, AuW, AuW), {0x559d10, (void *)&seat_matrix}, {0x4c5ea0, (void *)&seat_part}, AU(7c2950, AuAny, AuW)},
         {0x12f5300, 0x12f5544}, 20000},
        {0xaf7b50, rail_scene, [](void *fn) { return ((void(__thiscall *)(void *, U, U, void *, void *))fn)(AU_SELF, 1, *arena<U>(0x120), arena<void>(0x130), arena<void>(0x134)), (U)0; },
         {AU(bc5b40, AuAt<AU_A>, AuW, AuW), AU(bc5ab0, AuAt<AU_B>, AuW, AuW), AU(af7a10, AuAny, AuW), {0xbcc740, (void *)&comrade_found}, {0xbfb0b0, (void *)&beside_spun}},
         {0x12f5608, 0x130b5c8}, 8000},
    });
#endif
