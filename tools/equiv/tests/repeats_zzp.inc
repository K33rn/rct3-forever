// An animal's window seen into, a ball of glass drawn, and a motion played (forever/src/rewrite/repeats_zzp.cpp).
#if EQUIV_PART == 1
enum : U { PANE_BODY = 0x11000, PANE_PLACE = 0x11200, PANE_BONES = 0x11400, PANE_MEMBERS = 0x12000, PANE_IT = 0x12080, PANE_OTHERS = 0x12200, PANE_BLOCKS = 0x12280, PANE_PARTS = 0x12500, PANE_MOVER = 0x12600, PANE_PICTURE = 0x12640, PANE_TABLES = 0x12800 };
static U *__thiscall pane_name(U *self, U name) { return dev_note(0xbcf850, name), self[0] = 1 + dev_next() % 2, self[3] = 0xf4000000u | dev_next() >> 8, self; }
static U __thiscall pane_bone(void *self, U **name) { return h6_note<0x7001630>((U)(uintptr_t)self, name[0][0], name[0][3]), dev_next() % 6 - 1; }
static U __thiscall pane_tilted(float *rows, float much) {
    rpx_words<0xbedd30, 3>((const U *)rows), dev_note(0xbedd30, h6_v(much));
    return rows[dev_next() % 3 * 4 + dev_next() % 3] = rpx_float() / 143, dev_next();
}
static U __thiscall pane_spun(float *row, const U *about, float sine, float cosine) {
    rpx_words<0xbfb1c0, 3>((const U *)row), rpx_words<0x7001631, 3>(about), dev_note(0x7001632, h6_v(sine)), dev_note(0x7001633, h6_v(cosine));
    for (int i = 0; i < 3; i++) row[i] = rpx_float() / 143;
    return dev_next();
}
static void eyes_scene(Rng &r) {
    wall_scene(r);
    rpv_global(0x13ce968) = 0, rpv_global(0x13ce714) = 1, rpv_global(0x13cf24c) = r.next(), rpv_global(0x12f0058) = r.next(), rpv_global(0x13cf228) = r.next(), rpv_global(0x13cf22c) = r.next();
    rpv_global(0x13ce9a0) = r.next(), (float &)rpv_global(0x10ec7c8) = r.real(0, 9);
    rpq_table(PANE_MOVER, PANE_TABLES, {AUV(0x114, 7001634, AuNo, AuW)}), rpq_table(PANE_PICTURE, PANE_TABLES + 0x120, {AUV(0, 7001635, AuAny, AuW, AuW)}), rpq_table(IC_SELF + 0x14, PANE_TABLES + 0x140, {AUV(0x20, 7001636, AuAny, AuW)});
    rpq_table(PANE_BODY + 0x40, PANE_TABLES + 0x180, {{0, (void *)&pane_bone}});
    for (U k = 0; k < 4; k++) {
        U *const member = arena<U>(PANE_MEMBERS + k * 12);
        member[0] = r.next() & (r.range(0, 1) ? ~0u : ~0xffu), member[1] = ic_p(PANE_IT + k * 0x20);
        rpq_table(PANE_IT + k * 0x20, PANE_TABLES + 0x1a0, {AUV(0x20, 7001637, AuAny, AuW, AuW)});
        rsr_ref(r, PANE_OTHERS + k * 0x1c + 4, r.range(0, 3) ? ic_p(PANE_PARTS + k * 0x20) : 0, 1, PANE_BLOCKS + k * 0x40);
        rpq_table(PANE_PARTS + k * 0x20, PANE_TABLES + 0x200, {AUV(0x1c, 7001638, AuAny, AuW, AuW)});
    }
    rsr_ref(r, IC_SELF + 0xb8, r.range(0, 9) ? ic_p(AU_A) : 0, 0, PANE_BLOCKS + 0x100);
    *arena<float>(0x10c) = r.range(0, 4) ? r.real(0, 1) : 0;
    ic_self(0x2c) = r.range(0, 1) ? ic_p(PANE_PICTURE) : 0, ic_self(0x50) = ic_p(PANE_MEMBERS), ic_self(0x5c) = (U)r.range(-1, 4), ic_self(0x64) = ic_p(PANE_MOVER), ic_self(0x6c) = (U)r.range(-2, 2);
    ic_self(0xac) = ic_p(PANE_OTHERS), ic_self(0xb0) = (U)r.range(-1, 4), ic_self(0x2ac) = (U)r.range(0, 8) / 2 - 1;
    *arena<float>(IC_SELF + 0x70) = r.real(0, 25), *arena<float>(IC_SELF + 0x34) = r.range(0, 4) ? r.real(-3, 3) : 0, *arena<float>(IC_SELF + 0x38) = r.real(-1, 1), *arena<float>(IC_SELF + 0x3c) = r.range(0, 4) ? r.real(0, 5) : 0;
    for (U at : {0x283u, 0x290u}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0);
    au_floats(r, PANE_BONES, PANE_BONES + 0x180, 1), au_floats(r, PANE_BODY + 0x50, PANE_BODY + 0x80, 1), au_floats(r, PANE_BODY + 0x80, PANE_BODY + 0x90, 60), au_floats(r, PANE_PLACE, PANE_PLACE + 0x30, 1), au_floats(r, PANE_PLACE + 0x30, PANE_PLACE + 0x40, 60);
    *arena<U>(PANE_BODY + 0xf0) = ic_p(PANE_BONES + 0x200), *arena<U>(PANE_BONES + 0x220) = ic_p(PANE_BONES);
    float *const beside = arena<float>(IC_SELF + 0x29c);
    const int how = r.range(0, 5);
    for (int k = 0; k < 3; k++) beside[k] = how == 0 ? 0 : arena<float>(PANE_PLACE + 0x30)[k] + r.real(-16, 16);
    if (how == 1) beside[r.range(0, 2)] = 0;
    const int same = r.range(0, 9);   // (what is seen just where it is seen from, or straight above it)
    if (same == 0) for (int k = 0; k < 3; k++) beside[k] = arena<float>(PANE_PLACE + 0x30)[k];
    if (same == 1) beside[0] = arena<float>(PANE_PLACE + 0x30)[0], beside[2] = arena<float>(PANE_PLACE + 0x30)[2];
    if (same == 2) for (U k = 0; k < 0x40; k += 4) *arena<float>(PANE_BODY + 0x50 + k) = 0;
    if (same == 3) for (U k = 0; k < 0x40; k += 4) if (k != 0x34) *arena<float>(PANE_BODY + 0x50 + k) = 0;
}
static U __thiscall ball_opened(void *self, U *open, U a, U b, U c) { return h6_note<0x7001640>((U)(uintptr_t)self, a, b, c), open[0] = 0x100, open[1] = ic_p(0x14000), dev_next(); }
static void glass_scene(Rng &r) { au_fresh(r, 0x18000), rpq_table(AU_B, AU_T, {{0x18, (void *)&ball_opened}, AUV(0x1c, 7001641, AuAny, AuW), AUV(0x20, 7001642, AuAny, AuW, AuW)}); }
static U __fastcall ball_crossed(const U *from, const U *way, const U *middle, float round, float *at) {
    rpx_words<0xcdb2a0, 3>(from), rpx_words<0x7001643, 3>(way), rpx_words<0x7001644, 3>(middle), dev_note(0x7001645, h6_v(round));
    return *at = (float)(dev_next() % 1000) / 700, dev_next();
}
static void turned_some(Rng &r, float *to) {
    float all = 0;
    for (int k = 0; k < 4; k++) to[k] = r.real(-1, 1), all += to[k] * to[k];
    for (int k = 0; k < 4; k++) to[k] /= sqrtf(all);
    if (r.range(0, 30) == 0) to[0] = to[1] = to[2] = to[3] = 0;
}
static U __fastcall turned_between(float *to, const U *a, const U *b, U much) {
    rpx_words<0xc2f650, 4>(a), rpx_words<0x7001650, 4>(b), dev_note(0x7001651, much);
    for (int k = 0; k < 4; k++) to[k] = rpx_float() / 143;
    return dev_next();
}
static U __thiscall turned_when(U self, U moments, U many, U *which, float *along) { return h6_note<0xbb69e0>(self, moments, many), *which = dev_next() % 4, *along = dev_next() % 4 ? (float)(dev_next() % 1000) / 1000 : 0, dev_next(); }
static void motion_scene(Rng &r) {
    au_fresh(r);
    const U motion = AU_A, many = (U)r.range(0, 6);
    U *const its = arena<U>(motion);
    its[7] = many, its[11] = ic_p(0x11000), its[15] = r.range(0, 1) ? ic_p(AU_B) : 0, its[19] = ic_p(AU_C);
    for (U k = 0; k < 40; k++) turned_some(r, arena<float>(0x11000 + k * 16));
    for (U k = 0; k < 8; k++) arena<uint16_t>(AU_B)[k * 2] = (uint16_t)r.range(1, 9), arena<uint16_t>(AU_B)[k * 2 + 1] = (uint16_t)r.range(0, 20), arena<uint16_t>(AU_D)[k] = (uint16_t)((k * 3 + 1) % 8), *arena<uint8_t>(0x200 + k) = (uint8_t)(r.range(0, 4) ? r.range(1, 255) : 0);
    for (U k = 0; k < 8; k++) turned_some(r, arena<float>(0x100 + k * 16)), *arena<float>(0x220 + k * 4) = r.range(0, 2) ? r.real(0, 1) : r.range(0, 1) ? 0 : -1;
    ic_self(0x10) = ic_p(motion), *arena<float>(IC_SELF + 0x30) = r.range(0, 9) ? r.real(0.01f, 1) : r.range(0, 1) ? 0.01f : 0, *arena<float>(IC_SELF + 0x34) = r.range(0, 3) ? r.real(0, 1) : 0;
    *arena<uint16_t>(IC_SELF + 0x3a) = (uint16_t)r.range(0, 4), ic_self(0x3c) = ic_p(0x240), *arena<U>(0x244) = ic_p(AU_D);
}
#else
    au_tests({
        {0xb6dd50, eyes_scene, [](void *fn) { ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); return (U)0; },
         {AU(46fc00, AuAny, AuW), {0x4363d0, (void *)&rpw_ticks}, AU(4364d0, AuAny, AuIn<1>), AU(b52180, AuAny, AuW, AuW), AUC(bcdfc0, AuAt<0x60>, AuW), {0xbcf850, (void *)&pane_name}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>},
          AU(b44910, AuAt<PANE_BODY>, AuW), AU(b448b0, AuAt<PANE_PLACE>, AuW), {0xbed970, (void *)&comrade_turned<0xbed970>}, {0xbedac0, (void *)&comrade_turned<0xbedac0>}, {0xbedd30, (void *)&pane_tilted}, {0xbfb1c0, (void *)&pane_spun},
          AU(8f6760, AuFloat, AuW, AuW, AuW, AuW), {0x8d63a0, (void *)&wall_land_made}, AU(800860, AuAny, AuW), AU(8d41b0, AuAny, AuW, AuW, AuW)},
         {0x13ce968, 0x13ce714, 0x13cf24c, 0x12f0058, 0x13cf228, 0x13cf22c, 0x13ce9a0, 0x10ec7c8, 0x1311650, 0x12f4634, 0x12f468c}, 30000},
        {0x94ce10, glass_scene, [](void *fn) { ((void(__fastcall *)(void *))fn)(AU_SELF); return (U)0; },
         {AUF(bfacb0, AuAt<AU_B>, AuW, AuW, AuW, AuW, AuW, AuW), {0xcdb2a0, (void *)&ball_crossed}}, {}, 30},
        {0xbb9410, motion_scene, [](void *fn) { ((void(__thiscall *)(void *, void *, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x220), arena<void>(0x200)); return (U)0; },
         {{0xc2f650, (void *)&turned_between}, {0xbb69e0, (void *)&turned_when}}, {}, 30000},
    });
#endif
