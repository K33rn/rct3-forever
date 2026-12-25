// A path kept as it is travelled, a file gone past, and pools of light (forever/src/rewrite/repeats_zzd.cpp).
#if EQUIV_PART == 1
enum : U { PATH_WHO = AU_A, PATH_TRACK = AU_B, PATH_SHAPE = AU_C, PATH_STANDS = 0x10800, PATH_RAILS = 0x10a00, PATH_POINTS = 0x11000 };
template <U AT> static U __thiscall path_near(U who, float *to) { dev_note(AT, who); for (int i = 0; i < 3; i++) to[i] = rpx_float() / 40; return dev_next(); }
template <U AT> static float __fastcall path_leans(U who) { dev_note(AT, who); return dev_next() % 3 ? rpx_float() / 100 : 0; }
static U __thiscall path_shape(U self) { dev_note(0x7001500, self); return *arena<U>(0x78) % 16 ? ic_p(PATH_SHAPE) : 0; }
static void path_scene(Rng &r) {
    au_fresh(r, 0x12000), rpv_global(0x130b5c8) = 0, rpv_global(0x12f5608) = 1, *(float *)&rpv_global(0x10f0c5c) = 50;
    U *const self = arena<U>(IC_SELF);
    self[0xd] = (U)(r.range(0, 9) ? r.range(0, 6) : r.range(48, 52)), self[8] = r.range(0, 4) ? 60 : self[0xd], self[7] = ic_p(PATH_POINTS);
    *arena<uint8_t>(IC_SELF + 8) = (uint8_t)(r.range(0, 2) ? r.next() & ~2u : r.next());
    au_floats(r, IC_SELF + 0x50, IC_SELF + 0x5c, 3), *arena<float>(IC_SELF + 0x68) = r.range(0, 5) ? 60 : r.real(0, 30), self[0x1b] = r.range(0, 2) ? ic_p(PATH_TRACK) : r.next();
    const float turns = r.range(0, 1) ? 1.0f : r.real(-2, 2);
    for (U i = 0; i < 8; i++) {   // (now and then straight, or going round)
        const U at = PATH_POINTS + i * 0x50;
        au_floats(r, at, at + 0xc, 3), *arena<float>(at + 0x44) = r.real(0, 20);
        if (i > 0 && r.range(0, 2) == 0) for (U k = 0; k < 3; k++) arena<float>(at)[k] = arena<float>(at - 0x50)[k] + turns * r.real(0, 0.2f);
    }
    rpq_table(PATH_TRACK + 0x40, AU_T, {{0x94, (void *)&path_shape}});
    const int kind = r.range(0, 3);
    *arena<U>(PATH_SHAPE + 0x10) = kind == 0 ? 0x55 : kind == 1 ? 0x56 : r.range(0x54, 0x57);
    *arena<U>(PATH_SHAPE + 0x20) = r.range(0, 15) ? ic_p(PATH_RAILS) : 0, *arena<U>(PATH_SHAPE + 0x24) = r.range(0, 15) ? ic_p(PATH_RAILS + 8) : 0;
    const U count = (U)r.range(1, 5);
    arena<U>(PATH_RAILS)[0] = arena<U>(PATH_RAILS)[2] = count, arena<U>(PATH_RAILS)[1] = ic_p(PATH_RAILS + 0x40), arena<U>(PATH_RAILS)[3] = ic_p(PATH_RAILS + 0x140);
    au_floats(r, PATH_RAILS + 0x40, PATH_RAILS + 0x240, 2), *arena<uint8_t>(PATH_TRACK + 0x190) = r.range(0, 1);
    if (r.range(0, 9) == 0) for (U i = 0; i < 0x200; i += 4) *arena<float>(PATH_RAILS + 0x40 + i) = 1;   // (no length)
    round_turn(r, arena<float>(PATH_STANDS + 0xf0)), au_floats(r, PATH_STANDS + 0x120, PATH_STANDS + 0x12c, 1);
    rsr_ref(r, PATH_TRACK + 0x98, r.range(0, 15) ? ic_p(PATH_STANDS) : 0, 0, 0x10d00), rsr_ref(r, PATH_TRACK + 0x15c, r.range(0, 5) ? 0 : ic_p(PATH_STANDS), 1, 0x10d80);
}
// ---- a file: 0x70 which way round its numbers are, 0x74 whether its version is next ----
static U __thiscall file_read(U file, uint8_t *to, U many) {
    h6_note<0xbe5020>(file, many);
    if (many == 1) return *to = dev_next() % 3 ? (uint8_t)(dev_next() & 3) : (uint8_t)dev_next(), *arena<U>(0x70) = *to & 0xfd, *arena<U>(0x74) += 1, dev_next();
    U it = many == 2 ? dev_next() % 7 - 2 : dev_next() % 6 ? dev_next() % 5 - 1 : dev_next() % 60;
    if (many == 4 && *arena<U>(0x74) == 1) it = dev_next() % 12 ? dev_next() % 5 + 1 : dev_next() % 2 * 6, *arena<U>(0x74) = 2;
    if (many == 2 && *arena<U>(0x74) == 2) it = dev_next() % 5, *arena<U>(0x74) = 3;   // (how many more: never below 0)
    if (*arena<U>(0x70)) it = many == 2 ? __builtin_bswap16((uint16_t)it) : __builtin_bswap32(it);
    memcpy(to, &it, many);
    return dev_next();
}
static U file_call(void *fn) {
    U got = ic_p(0x60);
    const U file = ic_p(AU_A);
    __asm__ volatile("pushl %%eax\n\tcall *%%ebx" : "+a"(got) : "b"(fn), "S"(file) : "ecx", "edx", "memory", "cc");
    return got & 0xff;
}
// ---- pools of light ----
enum : U { LAMPS_GROUND = AU_B, LAMPS_HELD = 0x10800, LAMPS_EACH = 0x10a00, LAMPS_SQUARES = 0x11800, LAMPS_CORNERS = 0x12000, LAMPS_ORDER = 0x12800 };
static U __thiscall lamps_opened(U self, U from, U many, U how) {
    h6_note<0x7001510>(self, from, many, how);
    return dev_next() % 12 == 0 ? 0 : self == ic_p(AU_C) ? ic_p(LAMPS_CORNERS) : ic_p(LAMPS_ORDER);
}
static void lamps_scene(Rng &r) {
    au_fresh(r, 0x12c00);
    rpv_global(0x13d0db8) = ic_p(AU_A), rpv_global(0x13d0e34) = r.next(), rpv_global(0x10edb90) = r.range(0, 1);
    rpq_table(AU_A, AU_T, {AUV(0xc8, 7001511, AuAny, AuW, AuW), AUV(0x3c, 7001512, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x34, 7001513, AuAny, AuW), AUV(0xb8, 7001514, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7001515, AuAny, AuW, AuW, AuW),
                           AUV(0x44, 7001516, AuAny, AuW, AuW), AUV(0x50, 7001517, AuAny, AuW)});
    rpq_table(AU_C, AU_T + 0x100, {AUV(0, 7001518, AuAny, AuW, AuW), {8, (void *)&lamps_opened}, AUV(0xc, 7001519, AuAny, AuW)});
    *arena<U>(AU_C + 0x20) = *arena<U>(AU_C);
    rpq_table(AU_C + 0x40, AU_T + 0x140, {AUV(4, 700151a, AuAny, AuW)});
    for (U at : {0x4u, 0x24u, 0x44u}) *arena<uint16_t>(AU_C + at) = (uint16_t)r.range(1, 2);
    *arena<U>(AU_D + 0x54) = ic_p(LAMPS_GROUND), *arena<U>(LAMPS_GROUND + 0x24) = ic_p(LAMPS_SQUARES);
    const U wide = (U)r.range(1, 6), high = (U)r.range(1, 6);
    *arena<uint8_t>(LAMPS_GROUND + 4) = (uint8_t)wide, *arena<uint8_t>(LAMPS_GROUND + 5) = (uint8_t)high;
    float *const from = arena<float>(LAMPS_GROUND + 0xc);
    from[0] = r.real(-9, 9), from[1] = r.real(-9, 9), from[2] = r.real(1, 5), from[3] = r.real(1, 5), from[4] = 1 / from[2], from[5] = 1 / from[3];
    au_floats(r, LAMPS_SQUARES, LAMPS_SQUARES + 36 * 0x18, 4);
    U *const self = arena<U>(IC_SELF);
    self[0x15] = ic_p(LAMPS_HELD), self[0x18] = (U)r.range(-1, 6), *arena<float>(IC_SELF + 0x74) = r.real(0, 1.5f);
    for (U i = 0; i < 6; i++) {
        const U held = LAMPS_HELD + i * 0x30, lamp = LAMPS_EACH + i * 0x80;
        *arena<uint8_t>(held) = r.range(0, 5) != 0, *arena<U>(held + 4) = (U)(r.range(0, 3) ? r.range(3, 5) : r.range(-1, 2)), *arena<U>(held + 8) = ic_p(lamp), *arena<U>(lamp) = r.range(0, 5) ? 1 : 2;
        au_floats(r, lamp + 8, lamp + 0x38, 1), *arena<float>(lamp + 0x14) = r.real(0, 1);
        *arena<float>(lamp + 0x40) = from[0] + r.real(-0.2f, 1.2f) * (float)wide * from[2], *arena<float>(lamp + 0x44) = r.real(-4, 4), *arena<float>(lamp + 0x48) = from[1] + r.real(-0.2f, 1.2f) * (float)high * from[3], *arena<float>(lamp + 0x60) = r.real(0.5f, 6);
    }
}
#else
    au_tests({
        {0x939ee0, path_scene, [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, *arena<U>(0x60) % 16 ? ic_p(PATH_WHO) : 0, *arena<U>(0x64) % 2 ? *arena<U>(0x64) | 1 : *arena<U>(0x64) & ~0xffu) & 0xff; },
         {{0x5779b0, (void *)&path_near<0x5779b0>}, {0x5779f0, (void *)&path_near<0x5779f0>}, {0x577a70, (void *)&path_leans<0x577a70>}, AU(561180, AuMaybe<PATH_TRACK>, AuW), AU(939340, AuMaybe<PATH_TRACK>, AuW), AUC(47dcb0, AuAny), AU(93ca20, AuYes, AuW, AuW),
          AU(939e40, AuAny, AuW), AU(939ac0, AuAny, AuW, AuW), AU(417a20, AuAny, AuW, AuW)},
         {0x130b5c8, 0x12f5608, 0x10f0c5c}, 60000},
        {0xc41460, [](Rng &r) { au_fresh(r), *arena<U>(0x70) = *arena<U>(0x74) = 0; }, file_call,
         {{0xbe5020, (void *)&file_read}, AU(be40b0, AuUpTo<0x10000>, AuW), AU(be4090, AuAny, AuW, AuW), AUC(bcdfd0, AuAt<AU_B>, AuW), AUC(bce010, AuAny, AuW), AUC(bdab30, AuAny, AuW)}, {}, 10000},
        {0x9fcda0, lamps_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {AUC(40a090, AuAt<AU_D>), AU(800860, AuAny, AuW), AU(4664e0, AuAny, AuOut<16>, AuW, AuW, AuW, AuW), AUF(466660, AuAny, AuOut<16>, AuIn<3>, AuIn<3>, AuIn<3>), AUF(bec340, AuAt<AU_C>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_C + 0x20>, AuW, AuW),
          AUF(be8fe0, AuAt<AU_C + 0x40>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13d0db8, 0x13d0e34, 0x10edb90}, 30000},
    });
#endif
