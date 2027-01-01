// Water run in, pieces drawn, the nearest to go to, paths joined, looks drawn, waters, a mender's work, a path's next piece, clothes (forever/src/rewrite/repeats_zzzzzzzg.cpp).
#if EQUIV_PART == 1
// water
static U __thiscall arnica_edge(U self, U one, U other) { return h6_note<0x95a570>(self, one, other), (dev_next() & ~0xffffu) | dev_next() % 6; }
static U __thiscall arnica_more(U *all, U many) { return h6_note<0x95a2c0>((U)(uintptr_t)all, many), all[1] = many, dev_next(); }
static void arnica_water(Rng &r) {
    strewn_args(r, 1), betony_grid(r, 2), *arena<U>(0x60) = ic_p(0x14000), *arena<U>(0x14000) = (U)r.range(0, 9), *arena<U>(0x14004) = (U)r.range(0, 9), *arena<uint16_t>(0x14008) = (uint16_t)r.range(0, 3), *arena<float>(0x1400c) = (float)r.range(-1, 5);
    ic_self(0) = ic_p(0x15000), ic_self(8) = ic_p(0x15100), ic_self(0x10) = 4, ic_self(0x14) = ic_p(0x15200), ic_self(0x1c) = (U)r.range(3, 8);
    rpv_global(0x133b4b8) = 0, rpv_global(0x133b4c0) = ic_p(0x15400), rpv_global(0x133b4c4) = (U)r.range(0, 20);
    for (U k = 0; k < 8; k++) {
        const U face = 0x15200 + k * 0x10;
        *arena<float>(0x15004 + k * 0x10) = (float)r.range(-2, 5);
        for (U i = 0; i < 4; i++) *arena<uint16_t>(face + i * 2) = (uint16_t)r.range(0, 7);
        apt_set(face + 0xa, (uint8_t)(r.range(0, 3) ? r.next() & 0xdf : r.next())), apt_set(face + 0xb, (uint8_t)r.range(1, 3));
        *arena<uint16_t>(0x15104 + k * 0x10) = (uint16_t)r.range(0, 7), *arena<uint16_t>(0x15106 + k * 0x10) = (uint16_t)r.range(0, 7);
    }
}
// pieces
static void arnica_pieces(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x14d00), rpv_global(0x13d0e34) = r.next(), rpv_global(0x1106e38) = ic_p(0x14500), *arena<U>(0x14514) = ic_p(0x14540), *arena<U>(0x14518) = 3;
    rpq_table(0x14d00, swift_table(0), {AUV(0xac, 7003991, AuAny, AuW, AuW, AuW), AUV(0xb8, 7003992, AuAny, AuW, AuW, AuIn<16>)});
    ic_self(0) = ic_p(0x14000), *arena<U>(0x14044) = (U)r.range(0, 3), *arena<U>(0x14048) = ic_p(0x14080), *arena<U>(0x14038) = (U)r.range(0, 3), *arena<U>(0x1403c) = ic_p(0x140a0);
    for (U k = 0; k < 6; k++) *arena<U>(0x14100 + k * 4) = aspen_or_none(r, 0x14140 + k * 4);
    for (U k = 0; k < 8; k++) *arena<U>(0x14080 + k * 4) = ic_p(0x14300 + k * 0x20), *arena<U>(0x140a0 + k * 4) = ic_p(0x14340 + k * 0x20);
    for (U k = 0; k < 10; k++) if (r.range(0, 2)) *arena<U>(0x14310 + k * 0x20) &= ~0x8000u;
    *arena<U>(0x60) = (U)r.range(0, 1), *arena<float>(0x64) = r.real(0, 1), *arena<U>(0x68) = (U)r.range(-1, 4);
}
// the nearest
static U __thiscall arnica_reaches(U self, const U *ends, U way, U how, U a, U b) {
    const U cells = ends[2] & 0xff;
    return h6_note<0x7e8ca0>(self, cells & 2 ? ends[0] & 0xffff : ends[0], cells & 1 ? ends[1] & 0xffff : ends[1], ends[2] & 0xffffff, ends[3] & 0xffff, way, how, a, b), (dev_next() & ~0xffu) | (dev_next() % 3 != 0);
}
#define ARNICA_WAYS AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), AU(7e50e0, AuAny, AuW), AU(7e5100, AuAny, AuW), AU(7e6ea0, AuFirst, AuW), {0x7e8ca0, (void *)arnica_reaches}
static void arnica_near(Rng &r) {
    strewn_args(r, 4), betony_grid(r, 2), rpv_global(0x130625c) = aspen_or_none(r, 0x15e00), rpv_global(0x1309e20) = aspen_or_none(r, 0x15f00), au_floats(r, 0x14000, 0x1400c, 9);
    *arena<float>(0x60) = r.real(1, 20), *arena<U>(0x64) = r.range(0, 1) ? 0 : (U)r.range(1, 7), *arena<U>(0x68) = r.range(0, 1) ? ic_p(0x14080) : 0, *arena<U>(0x6c) = (U)r.range(-1, 0), *arena<U>(0x70) = r.range(0, 1) ? ic_p(0x14040) : 0;
    const U first = (U)r.range(0, 2);
    rpv_global(0x1306bc8) = ic_p(0x14100), rpv_global(0x1306bd8) = 0, rpv_global(0x1306bcc) = r.range(0, 9) ? 3 : 0, rpv_global(0x1306be0) = first, rpv_global(0x1306be4) = first + (U)r.range(0, 5);
    for (U k = 0; k < 8; k++) {
        const U its = 0x14400 + k * 0xc0;
        *arena<U>(0x14100 + k * 4) = aspen_or_none(r, its), au_floats(r, its + 0x50, its + 0x5c, 20), *arena<U>(its + 0xa8) = r.range(0, 5) == 0, apt_set(its + 0xb8, (uint8_t)r.range(0, 9)), apt_set(its + 0xb9, (uint8_t)r.range(0, 9));
    }
    *arena<U>(0x14264) = (U)r.range(3, 8), *arena<U>(0x14268) = (U)r.range(3, 8), *arena<U>(0x1426c) = ic_p(0x15000);
    for (U k = 0; k < 64; k++) *arena<U>(0x15000 + k * 0x18) = r.range(0, 4) ? 0 : 1;
}
static U __thiscall arnica_tile(U self, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)(dev_next() % 8), *row = (uint8_t)(dev_next() % 8), dev_next(); }
// paths joined
static U __thiscall arnica_joint(U *joint, U on) {
    h6_note<0x7141a0>((U)(uintptr_t)joint, on), *(uint8_t *)joint = dev_next() % 5 != 0, ((uint8_t *)joint)[1] = (uint8_t)dev_next(), joint[1] = dev_next(), joint[2] = dev_next(), joint[3] = dev_next() % 3;
    return dev_next();
}
template <U AT> static U __thiscall arnica_told(U self, const U *joint) {
    h6_note<AT>(self, joint[0] & 0xffff, joint[1], joint[2], joint[3], h6_at((void *)(uintptr_t)joint[5]), joint[9], joint[10]);
    if (joint[0] & 0xff) dev_note(AT, joint[11]);
    return dev_next();
}
static U __thiscall arnica_begun(U self, const U *joint) { return h6_note<0x713650>(self, joint[0] & 0xffff, joint[1], joint[2], joint[3], joint[10]), dev_next(); }
static U __thiscall arnica_levels(U self, U x, U z, float *a, float *b) { return h6_note<0x8bcf80>(self, x, z), *a = (float)(dev_next() % 7), *b = (float)(dev_next() % 7), dev_next(); }
static U __thiscall arnica_heights(U self, float *to, U b, U a, U side) { h6_note<0x71da80>(self, b, a, side); for (U k = 0; k < 4; k++) to[k] = (float)(dev_next() % 13) * (dev_next() % 2 ? 0.25f : 0.5f); return dev_next(); }
static void arnica_ids(Rng &r) { rpv_global(0x13063bc) = (U)(r.range(0, 7) ? 1 : 0), rpv_global(0x13063f0) = rpv_global(0x130638c) = 2, rpv_global(0x1306224) = (r.next() & ~0xffu) | (U)r.range(0, 1); }
static void arnica_path(Rng &r) {
    strewn_args(r, 0), nt_handles(), betony_grid(r, 2), arnica_ids(r), rpv_global(0x130625c) = aspen_or_none(r, 0x15e00);
    rsr_ref(r, IC_SELF + 0x23c, r.range(0, 7) ? ic_p(0x15000) : 0, 1, 0x15100), rsr_ref(r, 0x15200, ic_p(0x15240), 2, 0x15280);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = k ? ic_p(0x15290) : 0;
    ic_self(0x228) = (U)r.range(0, 3), ic_self(0x22c) = r.range(0, 1) ? 0 : (U)r.range(1, 3);
    for (U k = 0; k < 4; k++) apt_byte(r, IC_SELF + 0x168 + k * 12, 5), ic_self(0x16c + k * 12) = (U)r.range(0, 4), ic_self(0x170 + k * 12) = r.range(0, 4) ? (U)r.range(0, 1) * 3 : (U)r.range(1, 2);
}
// looks
static U *__fastcall arnica_entry(U rooms) { dev_note(0x42c9a0, rooms); const U at = 0x14800 + (*arena<U>(0x34))++ * 0x10; *arena<U>(at + 0xc) = ic_p(at); return arena<U>(at); }
static U __thiscall arnica_alike(U self, U many) { h6_note<0x854820>(self, many); for (U k = 0; k < many && k < 9; k++) dev_note(0x854820, ic_self(0x140) ? ((U *)(uintptr_t)ic_self(0x140))[many - 1 - k] : 0); return dev_next(); }
static U __thiscall arnica_light(U, const U *its) { for (U k = 0; k < 16; k++) dev_note(7003993, k == 1 ? its[k] & 0xffff : its[k]); return dev_next(); }
static void arnica_looks(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x34) = 0, *arena<U>(0x60) = ic_p(0x14000), rpv_global(0x13d0db8) = ic_p(0x14040), rpv_global(0x12f018c) = ic_p(0x14100), rpv_global(0x1103b6c) = ic_p(0x14300), apt_byte(r, 0x141b0, 3);
    rpq_table(0x14040, swift_table(0), {AUV(0x34, 7003994, AuAny, AuW), AUV(0x50, 7003995, AuAny, AuW), AUV(0x90, 7003996, AuAny, AuW, AuOut<16>), {0x94, (void *)arnica_light}});
    *arena<U>(0x14000) = aspen_or_none(r, 0x14060), *arena<float>(0x14204) = r.real(-9, 9), au_floats(r, 0x144d4, 0x144f4, 2);
    *arena<U>(0x14004) = ic_p(0x14020), *arena<U>(0x14008) = (U)r.range(0, 2), *arena<U>(0x14018) = (U)r.range(-1, 2), *arena<U>(0x14020) = ic_p(0x15300), *arena<U>(0x14024) = ic_p(0x15380);
    for (U at : {0x24u, 0x3cu}) ic_self(at) = ic_p(IC_SELF + at + 0xc), ic_self(at + 4) = (U)r.range(0, 1) * 0x77, ic_self(at + 0xc) = 0, ic_self(at + 0x10) = ic_p(IC_SELF + at);
    const bool is_large = r.range(0, 9) == 0;
    *arena<U>(0x1535c) = ic_p(is_large ? 0x16800 : 0x15400), *arena<U>(0x15368) = is_large ? (U)r.range(127, 131) : (U)r.range(0, 4), *arena<U>(0x153dc) = ic_p(0x15600), *arena<U>(0x153e8) = (U)r.range(0, 4);
    const auto look = [&](U at, int often) { for (U k : {0u, 0x40u, 0x48u, 0x4cu, 0x54u}) *arena<U>(at + k) = r.range(0, often) ? 1 : (U)r.range(0, 2) * 3; if (!r.range(0, 2)) *arena<U>(at + 0x40) = 0; };
    for (U k = 0; k < 4; k++) look(0x15400 + k * 0x60, 3), look(0x15600 + k * 0x60, 3);
    if (is_large) for (U k = 0; k < 131; k++) look(0x16800 + k * 0x60, 9999), *arena<U>(0x16840 + k * 0x60) = 1;
    ic_self(0x144) = r.range(0, 1) ? 0x80 : (U)r.range(0, 0x7f), ic_self(0x140) = ic_self(0x144) == 0x80 ? ic_p(0x15a00) : aspen_or_none(r, 0x15a00);
}
// waters
static U __thiscall arnica_waters(U self, U x, U z, U *levels, U *many) { return h6_note<0xafb160>(self, x, z), *levels = ic_p(0x15800), *many = dev_next() % 5, dev_next(); }
static U __thiscall arnica_colour(U self, U x, U z, U level, U *colour) { return h6_note<0xafa0e0>(self, x, z, level), *colour = dev_next(), dev_next(); }
static void arnica_square(Rng &r) {
    strewn_args(r, 5), betony_grid(r, 2), *arena<U>(0x14c24) = ic_p(0x15000), *arena<U>(0x60) = (U)r.range(0, 1), *arena<U>(0x64) = (U)r.range(0, 4), *arena<U>(0x68) = r.range(0, 3) == 0, *arena<U>(0x6c) = ic_p(0x14000), *arena<U>(0x70) = ic_p(0x14004);
    for (U k = 0; k < 64; k++) for (U i = 0; i < 4; i++) *arena<float>(0x15000 + k * 0x18 + i * 4) = r.real(0, 9);
    for (U k = 0; k < 5; k++) *arena<float>(0x15800 + k * 4) = r.real(-3, 5);
    ic_self(0x4c) = ic_p(0x16000), ic_self(0x50) = ic_p(0x16800), ic_self(0x54) = (U)r.range(0, 9), ic_self(0x58) = (U)r.range(0, 9);
}
// a mender
static U __thiscall arnica_stands(U self, float *to, U one) { h6_note<7003997>(self, one), dev_note(7003997, ((U *)to)[3]); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return (dev_next() & ~0xffu) | (dev_next() % 6 != 0); }
static U __thiscall arnica_on(U self, const U *place, U none) { return h6_note<0x71b370>(self, place[0], place[1], place[2], none), dev_next() % 5 ? ic_p(0x15110) : 0; }
static U __fastcall arnica_whose(U of) { return dev_note(0x436660, of), dev_next() % 2 ? ic_p(0x15210) : 0; }
static void arnica_mender(Rng &r) {
    static const U STATES[] = {0, 4, 0xe, 0xf, 0x13, 0x14, 1, 0x10, 0x11, 0x12, 0x15, 0x16, 0x17, 5};
    strewn_args(r, 0), rpv_global(0x130625c) = aspen_or_none(r, 0x15e00), rpv_global(0x1309e20) = aspen_or_none(r, 0x15f00), rpv_global(0x13063a0) = (U)(r.range(0, 7) ? 1 : 0), rpv_global(0x12f4f30) = 2;
    rsr_ref(r, 0x15000, ic_p(0x15040), 1, 0x15100), rsr_ref(r, 0x15000, ic_p(0x15a00), 2, 0x15200);
    for (U at : {0x15350u, 0x15a00u, 0x15a40u}) rpq_table(at, swift_table(0), {{0x30, (void *)arnica_stands}, AUV(0x3c, 7003998, AuYes, AuW), AUV(0x40, 7003999, AuYes, AuW), AUV(0x54, 7004000, AuMaybe<0x15b00>, AuW)});
    *arena<U>(0x15b00 + 0x1c0) = ic_p(0x15d00), *arena<U>(0x15b00 + 0x190) = STATES[r.range(0, 13)], ic_self(0x190) = STATES[r.range(0, 8)], ic_self(0x408) = r.next(), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), ic_self(0x540) = ic_p(0x15d20);
    const U many = (U)r.range(0, 3);
    *arena<U>(0x15d10) = ic_p(0x15d20);
    for (U k = 0; k < 4; k++) {
        const U node = 0x15d20 + k * 0x10, work = 0x16000 + k * 0x80;
        *arena<U>(node) = k < many ? ic_p(node + 0x10) : 0, *arena<U>(node + 4) = ic_p(node - 0x10), *arena<U>(node + 8) = ic_p(work);
        rsr_ref(r, work + 4, r.range(0, 7) ? ic_p(0x15a40) : 0, 2, 0x16400 + k * 0x80), rsr_ref(r, work + 0x18, r.range(0, 7) ? ic_p(0x15a00) : 0, 2, 0x16440 + k * 0x80), *arena<U>(work + 0x28) = r.next();
    }
}
// the next piece
static float __thiscall arnica_high(U self, U x, U z) { return h6_note<7004001>(self, x, z), (float)(int32_t)(dev_next() % 19 - 9) / 2; }
static U __fastcall arnica_shown(U self) { return dev_note(0x7136d0, self), ic_self(0x224) = dev_next() % 3 ? ic_p(0x14000) : 0, dev_next(); }
static U __thiscall arnica_sold(U prices, U kind, U a, U b, U c) { return h6_note<0x6bce00>(prices, kind, a, b, c), dev_note(0x6bce00, rpv_global(0x12f56d8)), dev_next(); }
static void arnica_piece(Rng &r) {
    strewn_args(r, 0), nt_handles(), betony_grid(r, 2), arnica_ids(r), rpv_global(0x13063bc) = 1, rpv_global(0x1305dd8) = aspen_or_none(r, 0x15f00), rpv_global(0x12f56d8) = r.next();
    rsr_ref(r, IC_SELF + 0x214, r.range(0, 9) ? ic_p(0x15010) : 0, 1, 0x15800), rsr_ref(r, 0x15400, ic_p(0x15300), 2, 0x15000);
    if (r.range(0, 1)) *arena<U>(0x15038) = 0;
    rpq_table(0x15010, swift_table(0), {{4, (void *)rsr_class}, {0x1c, (void *)arnica_high}, AUV(0x30, 7004002, AuUpTo<6>, AuW)}), rpq_table(0x14000, swift_table(1), {AUV(0, 7004003, AuAny, AuW, AuW)});
    apt_set(0x1509d, (uint8_t)r.range(0, 4)), *arena<U>(0x153a4) = (U)r.range(-9, 9), ic_self(0x224) = aspen_or_none(r, 0x14000), *(float *)&ic_self(0x154) = r.real(-1, 1), *(float *)&ic_self(0x158) = r.real(-1, 1), *(float *)&ic_self(0x15c) = (float)r.range(-5, 5) / 2;
}
// clothes
static const char *const ARNICA_WEAR[] = {"Hat", "Coat", "Boots"};
static U __stdcall arnica_texts(U **to, U size, U many, U made, U ended) { dev_note(0xddcf99, size), dev_note(0xddcf99, many), dev_note(made, ended); for (U k = 0; k < many; k++) to[k] = re_text("x"); return dev_next(); }
static U __stdcall arnica_texts_gone(U **to, U size, U many, U ended) { dev_note(0xddcf39, size), dev_note(0xddcf39, many), dev_note(0xddcf39, ended); for (U k = 0; k < many; k++) nb_note(0xddcf39, to[k]); return dev_next(); }
static U __thiscall arnica_same(U **one, U **other) { nb_note(0xbce970, *one), nb_note(0xbce970, *other); const U *a = *one, *b = *other; U k = 0; if (a[1] != b[1]) return 1; for (; k < a[1]; k++) if (((uint16_t *)(uintptr_t)a[3])[k] != ((uint16_t *)(uintptr_t)b[3])[k]) return ~0u; return 0; }
static void arnica_clothes(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = aspen_or_none(r, 0x14000), rpq_table(IC_SELF, swift_table(0), {AUV(0xe4, 7004004, AuAny, AuW)});
    const auto text = [&](const char *words) { U *const it = re_text(words); it[0] = (U)r.range(1, 3); return (U)(uintptr_t)it; };
    *arena<U>(0x14000) = text("Ann"), ic_self(0x400) = r.range(0, 2) ? text("Bob") : *arena<U>(0x14000);
    for (U k = 0; k < 5; k++) *arena<U>(0x1400c + k * 4) = text(ARNICA_WEAR[r.range(0, 2)]);
    *arena<U>(0x14004) = (U)r.range(0, 1), *arena<U>(0x14008) = (U)r.range(0, 1), *arena<U>(0x1404c) = (U)r.range(-1, 4);
    ic_self(0xf8) = ic_p(0x14100), ic_self(0xec) = ic_p(0x14400), ic_self(0xf0) = (U)r.range(0, 4), ic_self(0x10c) = ic_p(0x14500), ic_self(0x3ec) = ic_p(0x15000), ic_self(0x3f4) = ic_p(0x14700), *arena<U>(0x14974) = (U)r.range(0, 4), *arena<U>(0x150f8) = aspen_or_none(r, 0x14000);
    for (U k = 0; k < 4; k++) *arena<U>(0x14400 + k * 0x10) = (U)r.range(0, 1), *arena<U>(0x14404 + k * 0x10) = (U)r.range(0, 1), *arena<float>(0x14408 + k * 0x10) = r.real(-3, 3);
    for (U k = 0; k < 5; k++) {
        *arena<U>(0x15d94 + k * 0x10) = ic_p(0x16000 + k * 0x60), *arena<U>(0x15d9c + k * 0x10) = (U)r.range(0, 3);
        for (U i = 0; i < 3; i++) *arena<U>(0x16018 + k * 0x60 + i * 0x1c) = r.range(0, 5) ? (U)(uintptr_t)ARNICA_WEAR[r.range(0, 2)] : 0;
    }
}
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_two = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; };
        const auto given_three = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; };
        const auto answers_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); };
        const auto row_of = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U))fn)(a[0], a[1], a[2]); };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); };
        const auto answers_three = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto says_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; };
        const auto says_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; };
        const auto writes = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(BRIGHT_OUT)); };
        const auto writes_of = [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(BRIGHT_OUT), *arena<U>(0x60)); };
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)broom_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                                      handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW), no_handle = {0x805750, (void *)ra_no_handle}, is_there = {0xbd1420, (void *)glad_there}, chance = {0x475180, (void *)rpu_chance}, any = AUC(4751e0, AuUpTo<0x8000>), money = {0x6be770, (void *)quick_money}, same = {0xbce970, (void *)due_compared},
                                      room = {0xbcffe0, (void *)nb_room}, along = {0xbedac0, (void *)bright_along}, turned = {0xbeddc0, (void *)&dawn_turned<0xbeddc0>}, listens = AU(cd2b30, AuAny, AuW, AuW), found = {0x403f30, (void *)&bright_ref<0x403f30>}, unlistened = AU(cd2b50, AuAny, AuW), number = {0xcd23d0, (void *)&re_number<0xcd23d0>},
                                      lookup = {0xbdf160, (void *)&h6_lookup<0xbdf160>}, empty = {0xbd05b0, (void *)&rh_writes<0xbd05b0>}, column = {0xc661d0, (void *)quick_column}, side_kept = {0x8156c0, (void *)&auc_assigned<0x8156c0>}, side_of = {0x815910, (void *)&bright_given<0x815910>}, paths = AUC(40a010, AuAny), loads = {0x803d30, (void *)calm_loads}, row = AU(c69f00, AuAny, AuW, AuW);
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}}, makers = {{0xbeca40, (void *)makers_event}, {0xbecc10, (void *)makers_listens}, {0xbec5e0, (void *)&re_struct_gone<0xbec5e0>}, listens, found},
                       streams = {AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbdaa50, (void *)nh_opened}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)spelt_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), AU(bdbe60, AuAny, AuW, AuW), {0xbd9ba0, (void *)dawn_stream_from}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        const std::pair<U, void *> gone_any = {0x40f730, (void *)reed_gone}, narrows = {0xbd01c0, (void *)quick_narrowed}, hides = AU(6b0990, AuAny, AuW), shows = AU(6afc20, AuAny, AuW), ends = AU(bd1880, AuAny, AuW), source_gone = {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, prints = {0xddcdb5, (void *)rf_print}, says_so = {0x468450, (void *)swift_said}, file_is = {0xbdac20, (void *)re_is_file},
                                   lights = AUC(a63450, AuAt<AU_A>), search = {0xbe5570, (void *)wordy_search}, searched = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, file_name = {0x4042d0, (void *)re_file_name}, train_leaves = AU(5b0370, AuAny, AuW), called = {0x4040f0, (void *)moss_style};
        const RprStubs libraries = {{0xbdbd90, (void *)reed_library}, AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbd9ad0, (void *)spelt_none}, {0xbdaa50, (void *)reed_file}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)reed_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), {0xbdbe60, (void *)reed_place}, {0xbd9ba0, (void *)dawn_stream_from}, source_gone, {0xbd9a90, (void *)reed_told}, narrows, file_is, ref_gone, is_there};
        const auto given_six = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]) & 0xff; };
        const auto given_eleven = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]), 0u; };
        const auto given_four = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; };
        const auto answers_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); };
        const auto inside = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)((uint8_t *)AU_SELF + 0xd4, a[0], a[1]) & 0xff; };
        const auto cornered = [](void *fn) { return call_in_place((uintptr_t)fn, AU_SELF, 0x48, flax_corners, nullptr), 0u; };
        const std::pair<U, void *> all_there = {0xbcdfc0, (void *)re_alloc}, some_there = {0xbcdfc0, (void *)flax_alloc}, array = {0xddcf99, (void *)flax_array}, starts = AU(441030, AuAny, AuW);
        const auto sixteen = [](void *fn) { const U a = ic_p(AU_A), n = 0x1234; return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a, a + 4, a + 8, a + 12, n, n, n, n, n, n, n, n, n, n, n, n); };
        const auto read_two = [](void *fn) { return ((U(__fastcall *)(void *, void *))fn)(arena<void>(BRIGHT_OUT), arena<void>(BRIGHT_OUT + 4)); };
        const auto pair_of = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]); };
        const auto row_with = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); };
        const auto given_five = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; };
        const RprStubs rows = with(joins, {alloc, AUC(ddc870, AuAny, AuW), narrow, {0x410c90, (void *)&keen_ref<0x410c90>}, ref_gone, handle, {0x4d14b0, (void *)rpr_sign}, AU(6159a0, AuAny, AuW, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuB, AuW, AuW)});
        const std::pair<U, void *> window_title = {0x6a39d0, (void *)moss_titled}, child = AU(6b1330, AuAny, AuW, AuW, AuW), puts = {0xcd23a0, (void *)flax_put}, no_bytes = {0xbd0520, (void *)rf_empty};
        const auto thinks = [](void *fn) { return ((void(__fastcall *)(U, U))fn)(*arena<U>(0x60), ic_p(AU_A)), 0u; };
        const auto message = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]) & 0xff; };
        const auto answers_five = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); };
        const auto says_twelve = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]) & 0xff; };
        const auto by_itself = [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; };
        const std::pair<U, void *> tip = {0x6ae070, (void *)rpq_named}, pictured = {0x41cb90, (void *)brief_picture}, icon = AU(67b4b0, AuAny, AuW, AuW, AuW), looked_at = {0x49b9f0, (void *)rd_looked_at}, packs = AU(80a7f0, AuAny, AuW), arrays = {0xddcf39, (void *)keen_each_ended}, part_gone = AU(6835a0, AuAny, AuW), tipped = AU(bd14e0, AuAny, AuW, AuW), part = {0xbd0810, (void *)due_part}, bytes_room = {0xbd02b0, (void *)whin_bytes_room};
        const std::pair<U, void *> odds = {0x475180, (void *)broom_chance}, way = {0x48c620, (void *)broom_way}, finds = {0x488290, (void *)broom_finder}, found_gone = {0x4882d0, (void *)&re_struct_gone<0x4882d0>}, ways_made = AU(48a400, AuFirst, AuW), ground = {0x8d63a0, (void *)gorse_land}, ground_ready = AU(8d41b0, AuAny, AuW, AuW, AuW), over = AU(8bcf80, AuAny, AuW, AuW, AuW, AuOut<1>, AuOut<1>), paths_made = AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), path_free = AU(71be20, AuYes, AuW, AuW, AuW, AuW, AuW),
                                   time = {0x4363d0, (void *)broom_time}, camera = AU(cd75c0, AuAny, AuW), kept_part = {0x4aa7e0, (void *)&auc_assigned<0x4aa7e0>}, number_read = {0xdde5eb, (void *)broom_number}, asked = {0x6a6ac0, (void *)rpg_asked}, box = AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), framed = {0xc699c0, (void *)gorse_framed}, compares = {0xde22df, (void *)broom_compared};
        const auto shown_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint16_t>(IC_SELF + 0x32) = 0; return 0u; };
        const auto boards_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint8_t>(IC_SELF + 0x6f) = 0; return 0u; };
        const auto glows_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint16_t>(IC_SELF + 0x1e) = 0; return 0u; };
        const auto given_seven = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]), 0u; };
        const auto from_part = [](void *fn) { return ((void(__fastcall *)(void *))fn)(arena<void>(0x10d78)), 0u; };
        const auto both_fast = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U))fn)(a[0], a[1]); };
        const auto four_said = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]) & 0xff; };
        const auto four_done = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]), 0u; };
        au_tests({
            {0x95ad40, arnica_water, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, {known, AUC(40a090, AuAt<0x14b00>), {0x95a570, (void *)arnica_edge}, {0x95a2c0, (void *)arnica_more}}, {0x1311650, 0x133b4b8, 0x133b4c0, 0x133b4c4}, 200000},
            {0xccc720, arnica_pieces, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(void *, U, U, U, U))fn)(AU_SELF, ic_p(0x14100), a[0], a[1], a[2]), 0u; }, {AU(cc6270, AuAt<0x14600>, AuW), AU(cc1c60, AuAny, AuW), AU(465860, AuAny, AuW), AU(ccbbf0, AuAny, AuW), AUF(ccc5d0, AuAny, AuW, AuW), AU(cd6480, AuAny, AuW), {0x5bab50, (void *)&sedum_effect<0x5bab50, 4>}, {0x8534a0, (void *)&sedum_effect<0x8534a0, 1>}}, {0x13d0db8, 0x13d0e34, 0x1106e38}, 60000},
            {0x79b9f0, arnica_near, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U, U, U))fn)(ic_p(0x14000), a[4], a[0], a[1], a[2], a[3]); }, {all_there, known, BETONY_LAND, ARNICA_WAYS, chance, {0x71b370, (void *)clary_square}, {0x8bcc90, (void *)arnica_tile}, AUC(491140, AuAt<0x14200>), AU(7ae680, AuYes, AuW, AuB, AuB), AU(7e5190, AuAny, AuW, AuW)}, {0x1311650, 0x130625c, 0x1309e20, 0x1306bc8, 0x1306bcc, 0x1306bd8, 0x1306be0, 0x1306be4}, 200000},
            {0x715170, arnica_path, nothing, {all_there, known, handle, let_go, no_handle, unlinked, BETONY_LAND, AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), {0x7141a0, (void *)arnica_joint}, AU(7134c0, AuAt<0x15300>, AuW), {0x713650, (void *)arnica_begun}, AU(713960, AuAny, AuW, AuW, AuW), {0x8bcf80, (void *)arnica_levels}, {0x71da80, (void *)arnica_heights}, AU(713180, AuYes, AuW, AuW), {0x713f10, (void *)&arnica_told<0x713f10>}, AU(713110, AuUpTo<2>, AuW, AuW), {0x714ce0, (void *)&arnica_told<0x714ce0>}, AU(714f30, AuAny, AuW), AU(714e40, AuAny, AuW)}, {0x1311650, 0x130625c, 0x13063bc, 0x13063f0, 0x130638c, 0x1306224}, 250000},
            {0x855560, arnica_looks, given, {{0xbcdfd0, (void *)re_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, AUC(436770, AuAny), AU(949210, AuMaybe<0x14200>, AuW, AuW), AU(912c20, AuAny, AuW, AuOut<1>, AuOut<1>, AuW), AU(912a30, AuAny, AuOut<4>), {0x42c9a0, (void *)arnica_entry}, AU(80ce90, AuAny, AuW, AuW, AuW, AuW, AuW), AU(42ca70, AuAny, AuW, AuW, AuW), {0x84e370, (void *)&arnica_more}, {0x854820, (void *)arnica_alike}, AU(42bf10, AuAny, AuW)}, {0x13d0db8, 0x12f018c, 0x1103b6c}, 60000},
            {0xafb2d0, arnica_square, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; }, {known, AUC(40a090, AuAt<0x14b00>), {0xafb160, (void *)arnica_waters}, AU(afb0a0, AuAny, AuW), {0xafa0e0, (void *)arnica_colour}}, {0x1311650}, 100000},
            {0x7a1970, arnica_mender, nothing, {all_there, known, ARNICA_WAYS, {0x71b370, (void *)arnica_on}, AU(7291a0, AuMaybe<0x15100>, AuW), AU(735fd0, AuMaybe<0x15210>, AuW), {0x436660, (void *)arnica_whose}, AU(7a0b50, AuAny, AuW, AuW), AU(7a13c0, AuYes, AuW, AuW, AuW, AuW, AuW), AU(7a0930, AuYes, AuW, AuW), AU(7ec830, AuAny, AuW), AU(40f730, AuAny, AuW), {0xbce000, (void *)&h6cv<0xbce000, U>}}, {0x130625c, 0x1309e20, 0x13063a0, 0x12f4f30}, 250000},
            {0x717400, arnica_piece, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); }, {all_there, known, handle, let_go, no_handle, unlinked, BETONY_LAND, {0x7141a0, (void *)arnica_joint}, AU(714f30, AuAny, AuW), AU(713c40, AuAny, AuW), {0x7136d0, (void *)arnica_shown}, AU(6c2e80, AuAny, AuW, AuW), AU(7140a0, AuYes, AuW), AUC(6c1da0, AuAny), {0x6bce00, (void *)arnica_sold}, AU(713240, AuMaybe<0x15400>, AuW, AuW), AU(7162e0, AuAny, AuW, AuW), AU(713880, AuAny, AuW, AuIn<4>), AU(713560, AuAny, AuW), AU(717050, AuAny, AuW, AuW)}, {0x1311650, 0x13063bc, 0x13063f0, 0x130638c, 0x1306224, 0x1305dd8, 0x12f56d8}, 200000},
            {0x74e710, arnica_clothes, given, wordy_texts({all_there, {0xddcf99, (void *)arnica_texts}, {0xddcf39, (void *)arnica_texts_gone}, {0xbce970, (void *)arnica_same}, AU(746390, AuAny, AuW, AuW), AU(745730, AuAny, AuW, AuW), AU(7469d0, AuAny, AuW), AU(7455f0, AuAny, AuW, AuW, AuW), AU(74dc30, AuAny, AuW, AuW, AuW, AuW, AuW), AU(745e40, AuAny, AuW, AuW, AuW), AU(69e940, AuAny, AuW, AuW), AU(6a0040, AuAny, AuW, AuW)}), {}, 100000},
        });
    }
#endif
