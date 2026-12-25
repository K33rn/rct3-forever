// The surface between two edges of a slide, and what stands between two ends of a track (forever/src/rewrite/repeats_zzq.cpp).
#if EQUIV_PART == 1
enum : U { WAVE_SLIDE = 0x12000, WAVE_NEXT = 0x12200, WAVE_PLACED = 0x12400, WAVE_OTHER = 0x12600, WAVE_TABLES = 0x12800, WAVE_BLOCKS = 0x12900 };
static void wave_scene(Rng &r) {
    au_fresh(r, 0x18000);
    rpv_global(0x130b5c8) = 0, rpv_global(0x12f5608) = 1;
    for (U it : {WAVE_SLIDE, WAVE_NEXT}) rpq_table(it + 0x40, WAVE_TABLES, {AUV(0x94, 7001660, AuAt<AU_D>, AuW)}), *arena<uint8_t>(it + 0x190) = (uint8_t)r.range(0, 1);
    rsr_ref(r, WAVE_SLIDE + 0x98, ic_p(WAVE_PLACED), 0, WAVE_BLOCKS), rsr_ref(r, WAVE_SLIDE + 0x178, r.range(0, 5) ? ic_p(WAVE_NEXT) : 0, 1, WAVE_BLOCKS + 0x40);
    au_floats(r, WAVE_PLACED + 0xf0, WAVE_PLACED + 0x120, 1), au_floats(r, WAVE_PLACED + 0x120, WAVE_PLACED + 0x130, 90);
    if (r.range(0, 3)) *arena<U>(AU_D + 0x18) |= 0x8000;
    const U many = (U)r.range(1, 6);
    ic_self(0x20) = ic_p(AU_A), ic_self(0x58) = ic_p(0x15400), ic_self(0x5c) = (U)r.range(0, 24), ic_self(0x238) = ic_p(0x15800), ic_self(0x23c) = (U)r.range(0, 24), *arena<float>(IC_SELF + 0x54) = r.real(0, 9);
    U *const surface = arena<U>(AU_A);
    surface[0] = many * 2, surface[1] = ic_p(0x14000), surface[4] = ic_p(0x14800), surface[6] = ic_p(0x14c00), surface[8] = ic_p(0x15000);
    *arena<U>(0x100) = many, *arena<U>(0x104) = ic_p(0x11000), *arena<U>(0x108) = r.next(), *arena<U>(0x10c) = ic_p(0x11400);
    au_floats(r, 0x11000, 0x11000 + 6 * 0x24, 20), au_floats(r, 0x11400, 0x11400 + 6 * 0x24, 20);
    *arena<U>(0x110) = (U)r.range(1, 4), *arena<uint8_t>(AU_C + 0x1b1) = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0);
}
static U __thiscall wave_spot(U self, U *room, U slide, U of_all, U which, U many, U moment) {
    h6_note<0x92f510>(self, slide, of_all, which, many, moment);
    U *const to = dev_next() % 2 ? room : arena<U>(0x140);
    return to[0] = dev_next(), to[1] = dev_next(), (U)(uintptr_t)to;
}
static void beside_ends_scene(Rng &r) {
    au_fresh(r);
    rpv_global(0x130b5c8) = 0, rpv_global(0x12f5608) = 1;
    for (U it : {(U)IC_SELF, (U)WAVE_NEXT, (U)WAVE_OTHER}) rpq_table(it + 0x40, WAVE_TABLES, {AUV(0x94, 7001661, AuAt<AU_D>, AuW)});
    U block = WAVE_BLOCKS;
    for (U it : {(U)IC_SELF, (U)WAVE_SLIDE}) for (U at : {0x15cu, 0x178u}) rsr_ref(r, it + at, r.range(0, 2) ? ic_p(r.range(0, 1) ? WAVE_NEXT : WAVE_OTHER) : 0, 1, block), block += 0x40;
    rsr_ref(r, IC_SELF + 0x98, ic_p(WAVE_PLACED), 0, block), *arena<U>(WAVE_PLACED + 0x84) = ic_p(AU_B);
    U *const kind = arena<U>(AU_D);
    kind[6] = r.range(0, 15) ? r.next() | 0x400000 : r.next(), kind[0xe4 / 4] = (U)(r.range(0, 9) ? r.range(3, 9) : r.range(-1, 2)), kind[0x16c / 4] = r.range(0, 9) != 0, kind[0x170 / 4] = r.range(0, 9) ? r.next() : 0;
    *arena<U>(AU_A + 0x19c) = r.range(0, 9) ? r.next() : 0, *arena<uint8_t>(AU_C + 1) = (uint8_t)(r.range(0, 9) ? r.range(3, 255) : r.range(0, 2));
    *arena<U>(0x100) = r.range(0, 1) ? 0 : ic_p(0x200), *arena<U>(0x104) = (r.next() & ~0xffu) | (r.range(0, 1) ? r.range(1, 255) : 0);
}
static U __thiscall beside_end_of(U self, U is_start, float *place, float *turned) {
    h6_note<0x5c58b0>(self, is_start & 0xff, turned != nullptr);
    for (int i = 0; i < 3; i++) place[i] = rpx_float() / 3;
    if (turned) for (int i = 0; i < 11; i++) if (i % 4 < 3) dev_note(0x7001662, h6_v(turned[i])), turned[i] = rpx_float() / 143;
    if (turned) dev_note(0x7001663, ((U *)turned)[12]), ((U *)turned)[12] = 97 + dev_next() % 6;
    return dev_next();
}
static U __thiscall beside_quarter(float *turned, U much) {
    dev_note(0xbeddc0, much);
    for (int i = 0; i < 11; i++) if (i % 4 < 3) dev_note(0x7001664, h6_v(turned[i])), turned[i] = rpx_float() / 143;
    return dev_next();
}
enum : U { SHOWN_PIECES = 0x12000, SHOWN_PLACED = 0x12800, SHOWN_KIND = 0x12a00, SHOWN_TABLE = 0x12c00, SHOWN_BLOCKS = 0x12d00, SHOWN_EDGES = 0x13100 };
static U __fastcall shown_first(U slide) { return dev_note(0x5d4fd0, slide), *arena<U>(0x150); }
static U __fastcall shown_next(U slide) { return dev_note(0x5d49d0, slide), dev_next() % 3 ? 0 : ic_p(0x160); }
static U __thiscall shown_slides(U self, U *reference) { return dev_note(0x92ecd0, self), reference[1] = ic_p(SHOWN_BLOCKS), (U)(uintptr_t)reference; }
static void slides_scene(Rng &r) {
    au_fresh(r);
    rpv_global(0x130b5c8) = 0, rpv_global(0x12f5608) = 1, rpv_global(0x12f54e0) = 2;
    *arena<uint8_t>(IC_SELF + 0x1b1) = (uint8_t)(r.range(0, 12) ? r.range(1, 255) : 0);
    rsr_ref(r, 0x180, r.range(0, 9) ? ic_p(0x1c0) : 0, 2, SHOWN_BLOCKS);
    const int many = r.range(1, 3);
    *arena<U>(0x150) = r.range(0, 9) ? ic_p(SHOWN_PIECES) : 0;
    for (int k = 0; k < many; k++) {
        const U it = SHOWN_PIECES + (U)k * 0x200, placed = SHOWN_PLACED;
        rpq_table(it + 0x40, SHOWN_TABLE, {AUV(0x94, 7001670, AuAt<SHOWN_KIND>, AuW)});
        rsr_ref(r, it + 0x98, r.range(0, 9) ? ic_p(placed) : 0, 0, SHOWN_BLOCKS + 0x40 + (U)k * 0x80);
        rsr_ref(r, it + 0x15c, k + 1 < many ? ic_p(it + 0x200) : r.range(0, 1) ? ic_p(SHOWN_PIECES) : 0, 1, SHOWN_BLOCKS + 0x80 + (U)k * 0x80);
        *arena<uint8_t>(it + 0x190) = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0);
    }
    au_floats(r, SHOWN_PLACED + 0xf0, SHOWN_PLACED + 0x120, 1), au_floats(r, SHOWN_PLACED + 0x120, SHOWN_PLACED + 0x130, 90);
    for (U k = 0; k < 2; k++) {
        *arena<U>(SHOWN_KIND + 0xd8 + k * 4) = r.range(0, 9) ? ic_p(SHOWN_EDGES + k * 8) : 0;
        *arena<U>(SHOWN_EDGES + k * 8) = (U)(r.range(0, 3) ? r.range(1, 4) : r.range(0, 12)), *arena<U>(SHOWN_EDGES + k * 8 + 4) = ic_p(0x11000 + k * 0x400);
        au_floats(r, 0x11000 + k * 0x400, 0x11200 + k * 0x400, 20);
    }
    const U shown = AU_A;
    *arena<U>(shown + 0x1f8) = r.range(0, 1) ? r.next() : 0, au_floats(r, shown + 0x250, shown + 0x280, 90), *arena<U>(shown + 0x280) = ic_p(AU_C), *arena<U>(shown + 0x288) = (U)r.range(-1, 4);
}
static U __thiscall shade_place(U self, float *to) {
    dev_note(0x7001680, self), to[0] = rpx_float() / 9, to[1] = rpx_float() / 9, to[2] = rpx_float() / 9;
    return dev_next();
}
static float __thiscall shade_size(U self) { return dev_note(0x7001681, self), (float)(dev_next() % 1000) / 200 + 0.01f; }
static U __thiscall shade_bounds(U self, const U *seen, float *least, float *most) {
    dev_note(0x7001682, self), rpx_words<0x7001683, 16>(seen);
    for (int k = 0; k < 2; k++) least[k] = rpx_float() / 30, most[k] = least[k] + (float)(dev_next() % 1000 + 1) / 90;
    return dev_next();
}
static U __fastcall shade_back(U *it) {
    rpx_words<0xc1fc30, 16>(it);
    for (int k = 0; k < 16; k++) ((float *)it)[k] = rpx_float() / 143;
    return dev_next();
}
static U __stdcall shade_corners(U, U size, U many, U made) { return dev_note(0x402b90, size), dev_note(many, made), dev_next(); }
static U __thiscall shade_turned(float *to, const U *ahead, const U *up) {   // (nothing is there before)
    rpx_words<0xbedac0, 3>(ahead), rpx_words<0x7001684, 3>(up);
    for (int i = 0; i < 11; i++) if (i % 4 < 3) to[i] = rpx_float() / 143;
    return dev_next();
}
static void shade_scene(Rng &r) {
    au_fresh(r);
    rpv_global(0x13e6df4) = r.next(), rpv_global(0x13e6dfc) = r.next();
    rpq_table(AU_B, AU_T, {{8, (void *)&shade_place}, {0xc, (void *)&shade_size}, {0x10, (void *)&shade_bounds}});
    ic_self(0) = ic_p(0x100), *arena<U>(0x100 + 0x2c) = ic_p(0x200), *arena<U>(0x200) = ic_p(0x220), ic_self(0xa8) = r.range(0, 2) ? ic_p(AU_C) : 0;
    float *const view = arena<float>(0x240);
    for (int k = 0; k < 16; k++) view[k] = r.real(-1, 1);
    view[14] = r.real(-5, 65);
    float *const light = arena<float>(0x280);
    for (int k = 0; k < 3; k++) light[k] = r.real(-40, 40);
    *arena<float>(0x290) = r.range(0, 1) ? r.real(0, 3) : r.real(0, 0.6f), *arena<float>(0x294) = r.real(0, 9), *arena<float>(0x298) = r.real(0, 1);
}
#else
    au_tests({
        {0x930f30, wave_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, void *, void *, U, U, U))fn)(AU_SELF, arena<void>(WAVE_SLIDE), arena<void>(0x180), arena<void>(0x100), arena<void>(0x108), *arena<U>(0x110), 7, 0x5a5a), (U)0; },
         {AU(92e7f0, AuAny, AuW, AuW, AuW, AuW), {0xbedac0, (void *)&comrade_turned<0xbedac0>}, AU(5d5030, AuUpTo<2>, AuW), AU(92e190, AuYes, AuW, AuW), AU(bc4200, AuYes, AuW), AU(92e8b0, AuYes, AuW, AuW), {0x92f510, (void *)&wave_spot},
          AU(92e070, AuFloat, AuW, AuW, AuW, AuW, AuB, AuW), AU(46f560, AuAny, AuW, AuW), AUC(47dc30, AuAt<AU_C>)},
         {0x130b5c8, 0x12f5608}, 20000},
        {0x5c83a0, beside_ends_scene, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x104), arena<void>(0x100)), (U)0; },
         {AU(5bffe0, AuAny, AuW), AU(5d4950, AuAt<AU_A>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_C>, AuW), AU(5c6e30, AuMaybe<WAVE_SLIDE>, AuW), AU(4ed410, AuUpTo<2>, AuW), AU(86a0d0, AuAny, AuW), {0xbce000, (void *)&h6cv<0xbce000, U>},
          AUC(bcdfc0, AuMaybe<0x300>, AuW), AU(86d3a0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(846a90, AuAny, AuW, AuW), AU(86d0a0, AuAny, AuW, AuW, AuW), {0x5c58b0, (void *)&beside_end_of}, {0xbeddc0, (void *)&beside_quarter},
          {0xbedac0, (void *)&comrade_turned<0xbedac0>}, AU(869400, AuAny, AuW, AuIn<16>), AU(86d130, AuAny, AuW, AuW)},
         {0x130b5c8, 0x12f5608}, 20000},
        {0x92fcb0, slides_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_A)), (U)0; },
         {{0x92ecd0, (void *)&shown_slides}, AU(40f730, AuAny, AuW), AU(59b030, AuMaybe<0x168>, AuW), {0x5d4fd0, (void *)&shown_first}, {0x5d49d0, (void *)&shown_next}, {0xbedac0, (void *)&comrade_turned<0xbedac0>}, AUC(481560, AuAt<AU_B>),
          AU(481620, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW), AU(482160, AuAny, AuW, AuIn<3>, AuW, AuIn<1>)},
         {0x130b5c8, 0x12f5608, 0x12f54e0}, 3000},
        {0xc9c490, shade_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, void *, void *, float, float))fn)(AU_SELF, arena<void>(AU_B), arena<void>(0x240), arena<void>(0x290), arena<void>(0x280), *arena<float>(0x294), *arena<float>(0x298)), (U)0; },
         {AU(c9be80, AuAny, AuW), AU(c9bda0, AuAt<0x10800>, AuW), AU(c9bd60, AuFirst, AuW), {0xbedac0, (void *)&shade_turned}, {0xc1fc30, (void *)&shade_back}, AU(c9b970, AuAny, AuW, AuIn<3>, AuIn<3>, AuIn<3>),
          {0x402b90, (void *)&shade_corners}},
         {0x13e6df4, 0x13e6dfc}, 20000},
    });
#endif
