// A thing carried along behind what it follows, and the spots of light along slides (forever/src/rewrite/repeats_zzu.cpp).
#if EQUIV_PART == 1
enum : U { LIT_SLIDES = 0x11000, LIT_SLIDE = 0x11200, LIT_PIECES = 0x12000, LIT_PLACED = 0x12800, LIT_TABLES = 0x12c00, LIT_BLOCKS = 0x12d00, LIT_LAND = 0x13400, LIT_ALL = 0x13500, LIT_SQUARES = 0x14000 };
static U __thiscall carried_on(U self, U *to) {
    h6_note<0xa637e0>(self);
    for (U k = 0; k < 16; k++) to[k] = *arena<U>(0x100 + k * 4);
    return dev_next();
}
static U __thiscall carried_turn(const float *rows, float *to) {
    for (int i = 0; i < 11; i++) if (i % 4 < 3) dev_note(0xbee5b0, h6_v(rows[i]));
    for (int i = 0; i < 4; i++) to[i] = rpx_float() / 143;
    return dev_next();
}
static U __fastcall carried_between(float *to, const float *from, const float *there, float much) {
    for (int i = 0; i < 4; i++) dev_note(0xcc5c80, h6_v(from[i])), dev_note(0xcc5c81, h6_v(there[i])), to[i] = rpx_float() / 143;
    return dev_note(0xcc5c82, h6_v(much)), (U)(uintptr_t)to;
}
static U __thiscall carried_turned(float *rows, const float *turn) {
    for (int i = 0; i < 4; i++) dev_note(0xbee460, h6_v(turn[i]));
    for (int i = 0; i < 11; i++) if (i % 4 < 3) rows[i] = rpx_float() / 143;
    return dev_next();
}
static void carried_scene(Rng &r) {
    au_fresh(r);
    au_floats(r, 0x100, 0x140, 1), au_floats(r, 0x130, 0x13c, 90), *arena<float>(0x13c) = 1;
    if (!r.range(0, 5)) au_floats(r, 0x120, 0x12c, 0);
    if (!r.range(0, 3)) *arena<float>(0x118) = 0, *arena<float>(0x114) = r.real(0.9f, 1);
    if (!r.range(0, 19)) au_floats(r, 0x110, 0x12c, 0);
    au_floats(r, IC_SELF + 0x1fc, IC_SELF + 0x23c, 2), au_floats(r, IC_SELF + 0x24c, IC_SELF + 0x28c, 60);
    uint8_t *const self = arena<uint8_t>(IC_SELF);
    for (U at : {0x1e3u, 0x23cu, 0x248u, 0x1f4u}) self[at] = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0);
    arena<float>(IC_SELF)[0x240 / 4] = r.real(0, 1), arena<float>(IC_SELF)[0x244 / 4] = r.real(0, 1), *arena<float>(0x180) = r.real(0, 0.1f);
    ic_self(0x1f0) = r.range(0, 9) ? r.next() | 1 : 0, ic_self(0x20) = r.range(0, 1) ? ic_p(AU_A) : 0;
    rpq_table(AU_A, LIT_TABLES, {AUV(0, 70016d0, AuAny, AuW, AuW)}), rpq_table(IC_SELF - 4, LIT_TABLES + 0x40, {AUV(0, 70016d1, AuAny, AuW, AuW)}), rpq_table(IC_SELF + 8, LIT_TABLES + 0x80, {AUV(0x20, 70016d2, AuAny, AuW)});
}
static U __thiscall lit_found(U way, U along, float *where, float *ahead, U a, U b) {
    h6_note<0xbcc740>(way, along, a, b);
    const bool is_one = dev_next() % 3 == 0;   // (both edges in one place)
    for (int k = 0; k < 3; k++) where[k] = is_one ? 0 : rpx_float() / 30, ahead[k] = dev_next() % 5 ? rpx_float() / 143 : 0;
    return dev_next() % 8 ? dev_next() | 1 : dev_next() & ~0xffu;
}
static U __thiscall lit_light(U self, U id) { return h6_note<0x9fc8f0>(self, id), ic_p(0x18000 + id % 32 * 0x80); }
static U __fastcall lit_next(U slide) { return dev_note(0x5d49d0, slide), dev_next() % 3 ? 0 : ic_p(LIT_SLIDE + 0x100); }
static U __fastcall lit_last(U slide) { return dev_note(0x59b090, slide), ic_p(LIT_SLIDE + dev_next() % 3 * 0x100); }
static U __fastcall lit_last_piece(U slide) { return dev_note(0x5d5030, slide), ic_p(LIT_PIECES + dev_next() % 4 * 0x200); }
static void lights_scene(Rng &r) {
    au_fresh(r);
    rpv_global(0x130b5c8) = 0, rpv_global(0x12f5608) = 1, rpv_global(0x12f54e0) = 2;
    rsr_ref(r, IC_SELF + 0x364, ic_p(LIT_SLIDES), 2, LIT_BLOCKS);
    const auto part = [&r] { return (U)(r.range(0, 1) ? r.range(70, 80) : r.range(0, 255)); };
    *arena<U>(LIT_SLIDES + 0xb0) = r.range(0, 7) ? r.next() : part() << 16 | part() << 8 | part() | r.next() << 24;
    if (!r.range(0, 9)) *arena<U>(LIT_SLIDES + 0xb0) = 0x4c4c4c;
    ic_self(0x354) = ic_p(0x16000), ic_self(0x358) = (U)r.range(0, 20), ic_self(0x35c) = (U)r.range(0, 9);
    const int many = r.range(1, 3);
    for (int k = 0; k < 4; k++) {
        const U it = LIT_PIECES + (U)k * 0x200;
        rpq_table(it + 0x40, LIT_TABLES, {AUV(0x94, 70016d3, AuAny, AuW, AuW)});
        rsr_ref(r, it + 0x98, ic_p(LIT_PLACED), 0, LIT_BLOCKS + 0x40 + (U)k * 0x80), rsr_ref(r, it + 0x15c, k + 1 < many ? ic_p(it + 0x200) : 0, 1, LIT_BLOCKS + 0x80 + (U)k * 0x80);
        *arena<uint8_t>(it + 0x190) = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0);
    }
    au_floats(r, LIT_PLACED + 0xf0, LIT_PLACED + 0x120, 1), au_floats(r, LIT_PLACED + 0x120, LIT_PLACED + 0x130, 9);
    *arena<float>(AU_A + 0xc) = r.real(0.5f, 12), *arena<float>(AU_B + 0xc) = r.real(0.5f, 12);
    *arena<U>(LIT_ALL + 0x2c) = r.next(), *arena<U>(LIT_ALL + 0x54) = ic_p(LIT_LAND);
    uint8_t *const land = arena<uint8_t>(LIT_LAND);
    land[4] = (uint8_t)r.range(5, 8), land[5] = (uint8_t)r.range(5, 8);
    float *const sizes = arena<float>(LIT_LAND);
    sizes[3] = r.real(-14, -9), sizes[4] = r.real(-14, -9), sizes[5] = r.real(3, 5), sizes[6] = r.real(3, 5), *arena<U>(LIT_LAND + 0x24) = ic_p(LIT_SQUARES);
    au_floats(r, LIT_SQUARES, LIT_SQUARES + 64 * 24, 9);
    for (U k = 0; k < 64; k++) for (U c = 0; c < 4; c++) *arena<float>(LIT_SQUARES + k * 24 + c * 4) += 8;
}
#else
    au_tests({
        {0xa64800, carried_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x180)), (U)0; },
         {{0xa637e0, (void *)carried_on}, {0xbee5b0, (void *)carried_turn}, {0xcc5c80, (void *)carried_between}, {0xbee460, (void *)carried_turned}, {0xbedac0, (void *)&shade_turned}}, {}, 12000},
        {0x5a52f0, lights_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), (U)0; },
         {AU(59be00, AuAny, AuW), AUC(425920, AuAny), AU(9fe2a0, AuAny, AuW, AuW), AU(59b030, AuMaybe<LIT_SLIDE>, AuW), {0x5d49d0, (void *)lit_next}, {0x59b090, (void *)lit_last}, {0x5d5030, (void *)lit_last_piece}, AU(5d4fd0, AuMaybe<LIT_PIECES>, AuW),
          AU(bc5ab0, AuAt<AU_A>, AuW), AU(bc5b40, AuAt<AU_B>, AuW), {0xbcc740, (void *)lit_found}, AUC(40a090, AuAt<LIT_ALL>), AU(800860, AuAny, AuW), AU(5a23f0, AuAny, AuW, AuW), AU(9fea10, AuAny, AuW, AuW, AuW), {0x9fc8f0, (void *)lit_light}, AU(9fc980, AuAny, AuW, AuW)},
         {0x130b5c8, 0x12f5608, 0x12f54e0}, 6000},
    });
#endif
