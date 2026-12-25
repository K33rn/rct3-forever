// Chains of bones that reach for a place or point at one (forever/src/rewrite/repeats_zzw.cpp).
#if EQUIV_PART == 1
enum : U { CHAIN_BONES = 0x12000, CHAIN_JOINTS = 0x14000, CHAIN_MARKS = 0x11000, CHAIN_ALL = 0x11200 };
static void *__cdecl chain_room(U size) { return dev_note(0xbcdfd0, size), arena<void>(CHAIN_JOINTS); }
static U __thiscall chain_known_at_last(U all, U which, U after, U many) {   // (the second time it is there)
    h6_note<0xc22b60>(all, which, after, many);
    return which == *arena<U>(0x100) && dev_next() % 2 ? ~0u : dev_next() % 4;
}
static U __thiscall chain_first_turn(const float *rows, float *to) {   // (the first time its answer is not looked at)
    for (int i = 0; i < 11; i++) if (i % 4 < 3) dev_note(0xbee5b1, h6_v(rows[i]));
    for (int i = 0; i < 4; i++) to[i] = rpx_float() / 143;
    return (U)(uintptr_t)to;
}
static U __thiscall chain_way(float *way, const float *about, U much) {
    for (int k = 0; k < 3; k++) dev_note(0xbfb0b1, h6_v(way[k])), dev_note(0xbfb0b2, h6_v(about[k]));
    dev_note(0xbfb0b3, much);
    if (dev_next() % 3 == 0) way = arena<float>(0x190);
    for (int k = 0; k < 3; k++) way[k] = rpx_float() / 143;
    return (U)(uintptr_t)way;
}
static U __thiscall chain_given(U turns, const U *turn, U from, U share) { return h6_note<0xc21520>(turns, turn[0], turn[1], turn[2], turn[3], from, share), dev_next(); }
static void bones_scene(Rng &r) {
    au_fresh(r, 0x18000);
    rpv_global(0x13e4924) = ic_p(0x1c0), *arena<U>(0x1c0) = ic_p(CHAIN_JOINTS);
    const int size = r.range(0, 1) ? 1 : 30;
    for (U k = 0; k < 15; k++) {
        const U it = CHAIN_BONES + k * 0x200;
        *arena<U>(it + 0x54) = k < 14 ? ic_p(it + 0x200) : 0, *arena<U>(it + 0x50) = r.next() & (r.range(0, 9) ? ~0x32u : ~0u);
        for (U at : {0x10u, 0xc0u}) au_floats(r, it + at, it + at + 0x30, 1), au_floats(r, it + at + 0x30, it + at + 0x40, size);
    }
    U *const reach = arena<U>(0x100);
    const int up = r.range(0, 3);
    reach[0] = (U)r.range(0, 4), reach[1] = (U)up, reach[2] = (U)r.range(1, 5), reach[3] = (U)r.range(0, 3), ((float *)reach)[4] = r.range(0, 2) ? r.real(0, 0.2f) : r.real(0, 2), reach[5] = (U)r.range(0, 2);
    if (!r.range(0, 3)) reach[0] |= 0x5000;
    au_floats(r, 0x120, 0x12c, r.range(0, 9) ? size : 0);
    *arena<U>(0x130) = r.next(), *arena<float>(0x134) = r.range(0, 15) ? r.real(0, 1) : r.real(-1, 0);
    ic_self(0xc) = 4, ic_self(0x10) = ic_p(CHAIN_ALL), ic_self(0x24) = ic_p(CHAIN_MARKS);
    for (U k = 0; k < 4; k++) {
        *arena<U>(CHAIN_ALL + k * 4) = ic_p(CHAIN_BONES + k * 0x200);
        const U mark = CHAIN_MARKS + k * 0x30;
        *arena<U>(mark + 0x10) = k, au_floats(r, mark + 0x20, mark + 0x2c, size);
    }
}
static void bones_pointing_scene(Rng &r) {
    bones_scene(r);
    if (!r.range(0, 7)) *arena<U>(CHAIN_ALL + (U)r.range(0, 3) * 4) = 0;
    if (!r.range(0, 9)) for (U k = 0; k < 3; k++) *arena<U>(0x120 + k * 4) = *arena<U>(CHAIN_BONES + *arena<U>(0x100) % 4 * 0x200 + 0xf0 + k * 4);
}
#define CHAIN_CALL [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, U, float))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x120), *arena<U>(0x130), *arena<float>(0x134)), (U)0; }
#define CHAIN_BOTH {0xbee5b0, (void *)chain_first_turn}, {0xbfb0b0, (void *)chain_way}, {0xbfb1c0, (void *)thrown_round}, {0xc21520, (void *)chain_given}, AU(c23470, AuUpTo<6>, AuW, AuW)
#else
    au_tests({
        {0xc29300, [](Rng &r) { bones_scene(r), *arena<U>(0x100) |= 0x5000; }, CHAIN_CALL, {CHAIN_BOTH, {0xbcdfd0, (void *)chain_room}, {0x402b90, (void *)&shade_corners}, {0xc22b60, (void *)chain_known_at_last}, AUC(bce010, AuAny, AuW)}, {}, 12000},
        {0xc29ed0, bones_pointing_scene, CHAIN_CALL, {CHAIN_BOTH, AU(c21380, AuAny, AuW, AuW), AU(c220e0, AuAny, AuW), AU(c258a0, AuAny, AuW, AuW)}, {0x13e4924}, 12000},
    });
#endif
