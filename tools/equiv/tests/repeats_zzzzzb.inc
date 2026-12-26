// Twelve larger functions: scenery ended, fireworks loaded, a shader's values, a piece of track changed and put, a car put, designs of older games, a font's characters, pools, models drawn, archives (forever/src/rewrite/repeats_zzzzzb.cpp).
#if EQUIV_PART == 1
template <U AT> static void __thiscall reef_text(U self, U **text) { dev_note(AT, h6_at((void *)(uintptr_t)self)), nb_note(AT, *text); }
// scenery ended
static void reef_ends(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130ab8c) = 0, rpv_global(0x1310f90) = 1, broom_kind(0x10e00, (U)r.range(0, 4), 1, 0), rpv_global(0x1310ef8) = r.next(), rpv_global(0x13ce668) = r.next(), whin_object(r, 0x1311650, AU_A);
    aspen_class(AU_A, swift_table(0), {}), aspen_class(AU_D, swift_table(1), {}), rpq_table(AU_B, swift_table(2), {AUV(0, 7002840, AuAny, AuW, AuW)}), apt_byte(r, AU_A + 0x2c, 1);
    swift_ref(r, IC_SELF, 0x174 + 0x14, aspen_or_none(r, AU_A), 0, 0), quick_link(0x174, 0), quick_link(0x148, 1), quick_link(0xb8, 2), quick_link(0x88, 3);
    const U effects = (U)r.range(0, 3), parts = (U)r.range(0, 3);
    ic_self(0x194) = effects || r.range(0, 1) ? ic_p(0x15004) : 0, ic_self(0x198) = *arena<U>(0x15000) = effects, ic_self(0x138) = parts || r.range(0, 1) ? ic_p(0x15204) : 0, ic_self(0x13c) = *arena<U>(0x15200) = parts;
    for (U k = 0; k < 3; k++) {
        const U effect = 0x15004 + k * 0x28, part = 0x15204 + k * 0x14;
        quick_link(effect - IC_SELF, 4 + k), *arena<U>(effect + 4) = ic_p(0x1c200 + k * 0x10), *arena<U>(0x1c20c + k * 0x10) = aspen_id(r), *arena<U>(effect + 0x14) = aspen_id(r);
        *arena<U>(part + 4) = ic_p(0x1c240 + k * 0x10), *arena<U>(0x1c24c + k * 0x10) = aspen_or_none(r, AU_B);
    }
    broom_list(IC_SELF + 0x15c, 0x10800, (U)r.range(0, 3)), ic_self(0x6c) = wordy_any(), ic_self(0x1ac) = aspen_or_none(r, AU_B), ic_self(0x9c) = aspen_id(r), ic_self(0x84) = aspen_id(r), ic_self(0x74) = aspen_id(r), ic_self(0x19c) = aspen_id(r);
    ic_self(0x140) = r.range(0, 2) ? ic_p(0x15404) : 0, *arena<U>(0x15400) = r.next(), ic_self(0x8c) = ic_p(0x1c280), *arena<U>(0x1c28c) = aspen_or_none(r, AU_D), *arena<U>(AU_D + 0xcc) = aspen_id(r), apt_byte(r, IC_SELF + 0x78, 1), apt_byte(r, IC_SELF + 0x2c, 1);
}
// a show of fireworks
static U *__fastcall reef_loads(U *to, U **path) {
    nb_note(0x803d30, *path), to[0] = dev_next(), to[1] = ic_p(0x1c290), to[2] = ic_p(0x1c600), to[3] = ic_p(0x1c610), to[4] = (U)(uintptr_t)to;
    return *arena<U>(0x1c604) = *arena<U>(0x1c610) = (U)(uintptr_t)&to[2], to;
}
static U __thiscall reef_thing(U all, U kind, U a, U b, U c) { return h6_note<0x840d90>(all, kind, a, b, c), ic_p(0x16000 + dev_next() % 3 * 0x100); }
static void reef_show(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = ic_p(0x70), *arena<U>(0x70) = wordy_any(), rpv_global(0x13417fc) = 0, rpv_global(0x1310f90) = 1, broom_kind(0x10e00, 1, (U)r.range(0, 4), 0), whin_object(r, 0x1311650, AU_A);
    aspen_class(AU_B, swift_table(0), {AUV(0, 7002841, AuAny, AuW, AuW)}), *arena<U>(0x1c29c) = ic_p(AU_B), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(AU_C), rpq_table(IC_SELF, swift_table(1), {AUV(0xfc, 7002842, AuAny, AuW)});
    apt_set(AU_C + 4, (uint8_t)(r.range(0, 9) ? r.range(3, 6) : 200)), apt_set(AU_C + 5, (uint8_t)r.range(3, 6)), *arena<U>(AU_B + 0x7c) = (U)r.range(-1, 4), *arena<U>(AU_B + 0x80) = (U)r.range(0, 4);
    const U before = (U)r.range(0, 3);
    ic_self(0x194) = before, ic_self(0x190) = before || r.range(0, 1) ? ic_p(0x15000) : 0, ic_self(0x188) = aspen_id(r), ic_self(0x1f0) = aspen_or_none(r, AU_D), aspen_class(AU_D, swift_table(2), {AUV(0, 7002843, AuAny, AuW, AuW)});
    *arena<U>(0x15838) = (U)r.range(0, 3), *arena<U>(0x15834) = ic_p(0x15900);
    for (U k = 0; k < 3; k++) {
        *arena<U>(0x15000 + k * 4) = aspen_or_none(r, AU_D), *arena<U>(0x15904 + k * 0x34) = ic_p(0x1c200 + k * 0x10), *arena<U>(0x1c20c + k * 0x10) = aspen_or_none(r, AU_D);
        for (U j = 0x14; j < 0x34; j += 4) *arena<U>(0x15900 + k * 0x34 + j) = r.next();
        apt_byte(r, 0x1602c + k * 0x100, 1), *arena<U>(0x1609c + k * 0x100) = ic_p(0x16800 + k * 0x40), *arena<U>(0x1683c + k * 0x40) = r.next();
    }
}
// a shader
static void __stdcall reef_names(U *all, U size, U many, U make, U unmake) { h6_note<0xddcf99>((U)(uintptr_t)all, size, many, make, unmake); for (U k = 0; k < many; k++) all[k] = wordy_text(re_one_of(RE_WORDS), true); }
static U __thiscall reef_shader(U program, U **names, const U *sizes, const U *sources, const U *numbers, U many) {
    h6_note<0xc4e120>(program, many);
    for (U k = 0; k < many && k < 9; k++) {
        if (h6_at(names[k]) < 0x20000) re_note_bytes(0xc4e120, names[k]);
        if (k + 1 < many) dev_note(0xc4e121, sizes[k]), dev_note(0xc4e122, sources[k]), dev_note(0xc4e123, numbers[k]);
    }
    return dev_next();
}
static void reef_values(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[2] = ic_p(0x14000);
    for (U k = 0; k < 9; k++) rpv_global(0x13e6b8c + k * 4) = wordy_text(re_one_of(RE_WORDS), true);
    for (U k = 0; k < 4; k++) apt_set(0x1400d + k * 0xb, (uint8_t)r.range(0, 6)), apt_set(0x1400e + k * 0xb, (uint8_t)(r.range(0, 2) == 0));
}
// a piece changed
static U __thiscall reef_kind(U self) { return h6_note<7002844>(self), 0x100 + dev_next() % 3; }
static U __thiscall reef_joins(U self, const U *all, U end, uint8_t *is_moved, U a, U b, U c, U d, U e, U f, U g, U h, U i, U j) {
    h6_note<0x5e8480>(self, end & 0xff, a, b, c, d, e, f, g, h, i, j);
    for (U k = 0; k < 4; k++) dev_note(0x5e8480, all[k]);
    return *is_moved = (uint8_t)(dev_next() % 3), (dev_next() & ~0xffu) | (dev_next() % 5 != 0);
}
static void reef_changed(Rng &r) {
    strewn_args(r, 5), rpv_global(0x12f54e0) = 0, broom_kind(0x10e00, 1, 0, 0);
    arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[1] = r.range(0, 9) ? 0x100 + (U)r.range(0, 1) : 0, arena<U>(0x60)[2] = r.range(0, 9) ? 0x100 + (U)r.range(0, 2) : 0, arena<U>(0x60)[3] = aspen_or_none(r, AU_C), arena<U>(0x60)[4] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    rpq_table(AU_A, swift_table(0), {AUV(0, 7002845, AuAny, AuW, AuW)}), rpq_table(AU_A + 0x40, swift_table(1), {{0x94, (void *)&reef_kind}, AUV(0x24, 7002846, AuAny, AuW)}), rpq_table(AU_C, swift_table(2), {AUV(0, 7002847, AuAny, AuW, AuW, AuW)}), rpq_table(0x14000, swift_table(3), {AUV(0xa8, 7002848, AuAny, AuW, AuW)});
    swift_ref(r, IC_SELF, 0x50 + 0x14, ic_p(AU_D), 0, 0);
}
// a car put
template <U AT> static U __thiscall reef_square(U grid, const U *from, U *x, U *z, U *y, U steps) {
    h6_note<AT>(grid, steps);
    for (U k = 0; k < 16; k++) dev_note(AT, from[k]);
    return *x = dev_next() % 9 == 0, *z = dev_next() % 9 == 0, *y = dev_next() % 9 == 0, (dev_next() & ~0xffu) | (dev_next() % 9 != 0);
}
static U *__thiscall reef_car(U *room, U a, U b, U c, U d, U e, U f, U back, U g, U h, U i, U j) { return h6_note<0x5d08a0>((U)(uintptr_t)room, a, b, c, d, e, f, back & 0xff, g, h, i, j), room[2] = ic_p(0x14000), room[0xc] = dev_next(), room; }
static void reef_put(Rng &r) {
    strewn_args(r, 9), arena<U>(0x60)[2] = ic_p(AU_A), arena<U>(0x60)[3] = (U)r.range(-1, 4), arena<U>(0x60)[4] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[5] = (U)r.range(0, 4), arena<U>(0x60)[6] = (U)r.range(0, 4), arena<U>(0x60)[7] = ic_p(AU_B), arena<U>(0x60)[8] = aspen_or_none(r, AU_C);
    rpq_table(AU_B, swift_table(0), {AUV(0, 7002849, AuUpTo<2>, AuW, AuW, AuW)}), rpq_table(AU_C + 0x40, swift_table(1), {AUV(0x24, 7002850, AuAny, AuW)}), *arena<U>(0x14004) = ic_p(0x14010), *arena<U>(0x14010) = r.next(), apt_byte(r, AU_D + 0x14, 1), *arena<U>(0x14134) = r.next();
}
// a design of an older game
static void __thiscall reef_wide_room(U **text, U many) { nb_note(0xbd0080, *text), dev_note(0xbd0080, many); }
static int __cdecl reef_lower(int c) { return dev_note(0xdde005, (U)c), c >= 'A' && c <= 'Z' ? c + 0x20 : c; }
static U *__thiscall reef_file(U *file, const char *path) { return h9c_note(0xa3d4c0, path), file[0] = dev_next() % 6 ? dev_next() | 1 : 0, file[1] = dev_next(), file[2] = dev_next() % 6 ? dev_next() | 1 : 0, file; }
static void reef_design(Rng &r) {
    static const char *const PATHS[] = {"C:\\tracks\\Big One.td4", "a/B.TD6", "x.td6", ".td4", "noending", "", "dir.x\\file", "\\a.b.td4", "\xe9t\xe9.TD4", "a\\.td6"};
    brief_fresh(r), nt_handles(), quick_link(0, 0), rpv_global(0x12f5544) = 0, broom_kind(0x10e00, (U)r.range(0, 5), 0, 0), rpv_global(0x13428d4) = r.range(0, 2) ? 0 : r.next();
    memcpy(arena<char>(0x14800), "zyxw", 4), strcpy(arena<char>(0x14804), PATHS[r.range(0, 9)]);
    rpq_table(AU_A, swift_table(0), {AUV(0, 7002851, AuAny, AuW, AuW), AUV(4, 7002852, AuAt<AU_B>, AuW), AUV(8, 7002853, AuMaybe<0x15000>, AuW, AuW)}), apt_byte(r, AU_A + 0xc, 4), aspen_class(AU_C, swift_table(1), {AUV(0, 7002854, AuAny, AuW, AuW)}), *arena<U>(AU_C + 0x6f4) = ic_p(AU_D);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = aspen_or_none(r, AU_C);
}
// a font's characters
static U *__thiscall reef_layers(U *to, U font, U what) { return h6_note<0xc31770>(font, what), to[0] = 8, to[1] = *arena<U>(0x90), to[2] = *arena<U>(0x94), to[5] = ic_p(0x15000), to; }
static void reef_font(Rng &r) {
    static const U FORMS[] = {0x40, 0xc0, 0x100, 0x100, 0x40, 0xc0, 0x80, 0};
    strewn_args(r, 7);
    const U most = r.range(0, 1) ? 40 : 200;
    const bool is_large = r.range(0, 40) == 0;
    arena<U>(0x60)[1] = is_large ? 0x3ffe + (U)r.range(0, 5) : (U)r.range(0, 70), arena<U>(0x60)[2] = is_large || r.range(0, 3) == 0 ? 0 : ic_p(0x14000), arena<U>(0x60)[3] = (U)r.range(0, 40);
    arena<U>(0x60)[4] = (r.next() & 0xfffffe3f) | FORMS[r.range(0, 7)] | (r.range(0, 9) ? 5 : 0), arena<U>(0x60)[5] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[6] = r.range(0, 5) ? ic_p(0x17000) : 0;
    *arena<U>(0x90) = is_large ? 0 : (U)r.range(0, 3), *arena<U>(0x94) = (U)r.range(0, 6);
    U c = (U)r.range(0, 3) * 33;
    for (U k = 0; k < 40; k++) arena<uint16_t>(0x14000)[k] = (uint16_t)(c = r.range(0, 2) ? (c + 1) % most : (U)r.range(0, (int)most - 1));
    for (U k = 0; k < 201; k++) for (U j = 0; j < 8; j++) apt_set(0x15000 + k * 8 + j, (uint8_t)(j == 1 + (k / 5) % 6));
}
// what is drawn with
static void __stdcall reef_slots(U *all, U size, U many, U make, U unmake) { h6_note<0xddcf99>((U)(uintptr_t)all, size, many, make, unmake); for (U k = 0; k < many * size / 4; k++) all[k] = dev_next() % 5 - 1; }
static U __thiscall reef_parts(U from, U many) { h6_note<0x854330>(from, many); for (U k = 0; k < many * 12; k++) arena<U>(0x14800)[k] = dev_next() % 5 - 1; return ic_p(0x14800); }
static void reef_drawn(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = (U)r.range(1, 2), arena<U>(0x60)[1] = (U)r.range(1, 2), arena<U>(0x60)[2] = (U)r.range(0, 5);
    const U many = (U)r.range(0, 3);
    ic_self(0x28) = many || r.range(0, 1) ? ic_p(0x15004) : 0, *arena<U>(0x15000) = many, ic_self(0x2c) = many, ic_self(0x30) = ic_p(0x14000), ic_self(0x34) = many ? (U)r.range(0, 2) : 0, ic_self(0x50) = (U)r.range(-1, 3);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = many ? (U)r.range(0, (int)many - 1) : 0;
    for (U k = 0; k < 3; k++) {
        const U slot = 0x15004 + k * 0x130;
        for (U j = 0; j < 0x130; j += 4) *arena<U>(slot + j) = (U)r.range(-1, 4);
        *arena<U>(slot) = (U)r.range(0, 2), *arena<U>(slot + 8) = (U)r.range(1, 2), *arena<U>(slot + 0xc) = (U)r.range(1, 2), *arena<U>(slot + 0x10) = ic_p(0x14400 + k * 0x100);
    }
}
// models drawn
static void reef_model(Rng &r) {
    static const U KINDS[] = {0, 0, 3, 3, 4, 1}, FLAGS[] = {0, 0, 4, 0xc, 8, 0x1000, 0x8004, 0x9000, 4, 0x6000}, HIGHS[] = {0, 0x1000000, 0x5000000, 0x80000000, 0x2000000};
    brief_fresh(r), *arena<U>(0x60) = ic_p(0x14000), rpv_global(0x130bbf8) = r.next(), rpv_global(0x1310e60) = ic_p(0x17200), ic_self(0x3d0) = r.next();
    for (U at = 0x14000; at < 0x14300; at += 4) *arena<U>(at) = r.next();
    *arena<U>(0x14008) = ic_p(0x14200), *arena<U>(0x1400c) = ic_p(0x14240), *arena<U>(0x14254) = (U)r.range(0, 3), *arena<U>(0x14258) = ic_p(0x14260), *arena<U>(0x1420c) = ic_p(0x14800), *arena<U>(0x14800) = (r.next() & 0xffffff) | HIGHS[r.range(0, 4)], *arena<U>(0x14834) = aspen_id(r);
    if (r.range(0, 1)) *arena<U>(0x14140) = ~0u;
    for (U k = 0; k < 3; k++) {
        const U shape = 0x14300 + k * 0x40, its = 0x14400 + k * 0x80;
        *arena<U>(0x14260 + k * 4) = ic_p(shape), *arena<U>(shape) = KINDS[r.range(0, 5)], *arena<U>(shape + 8) = *arena<U>(shape + 0x14) = ic_p(its), *arena<U>(shape + 0x18) = ic_p(0x17200), *arena<U>(shape + 0x1c) = r.next();
        *arena<U>(its + 0x24) = (U)r.range(0, 4), *arena<U>(its + 0x28) = *arena<U>(its + 0x3c) = *arena<U>(its + 0x48) = ic_p(0x14700 + k * 4), *arena<U>(its + 0x38) = (U)r.range(0, 2), *arena<U>(its + 0x44) = (U)r.range(0, 2);
        for (U i = 0; i < 4; i++) *arena<U>(0x15000 + k * 0x100 + i * 4) = ic_p(0x16000 + (k + i) * 0x80), *arena<U>(0x15040 + k * 0x100 + i * 4) = r.range(0, 2) ? r.next() : r.range(0, 1) ? 0 : ~0u, *arena<U>(0x15080 + k * 0x100 + i * 4) = r.next();
        *arena<U>(0x14080 + k * 4) = ic_p(0x15000 + k * 0x100), *arena<U>(0x140a0 + k * 4) = ic_p(0x15040 + k * 0x100), *arena<U>(0x140c0 + k * 4) = ic_p(0x15080 + k * 0x100);
    }
    for (U k = 0; k < 8; k++) *arena<U>(0x14700 + k * 4) = ic_p(0x17000 + (U)r.range(0, 5) * 0x20), *arena<U>(0x1606c + k * 0x80) = r.next();
    for (U k = 0; k < 6; k++) *arena<U>(0x17004 + k * 0x20) = r.range(0, 2) ? ic_p(0x17220) : 0, *arena<U>(0x17008 + k * 0x20) = r.next(), *arena<U>(0x1700c + k * 0x20) = (U)r.range(1, 3), *arena<U>(0x17010 + k * 0x20) = FLAGS[r.range(0, 9)];
    *arena<U>(0x17210) = r.next(), *arena<U>(0x17230) = r.next();
}
// an archive
static U *__fastcall reef_ending(U *to, const char *path) { return h9c_note(0xc03a90, path), *to = wordy_text(re_one_of(RE_WORDS), true), to; }
static U *__thiscall reef_named(U self, U *to, U which) { return h6_note<0xc3c790>(self, which), *to = wordy_text(re_one_of(RE_WORDS), true), to; }
static U *__thiscall reef_opened(U *room, U **path, U a, U b, U c, U d, U e) { return h6_note<0xc56fb0>((U)(uintptr_t)room, a, b, c, d & 0xff, e), re_note_bytes(0xc56fb0, *path), room[2] = ic_p(AU_A), room; }
static int __cdecl reef_warned(const char *form, const char *name) { return h9c_note(0xc34850, form), h9c_note(0xc34850, name), 0; }
static void reef_archive(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = r.range(0, 3) ? r.next() : ~0u, ic_self(0x20) = wordy_text(re_one_of(RE_WORDS), true), ic_self(0x24) = wordy_text(re_one_of(RE_WORDS), true), ic_self(0x28) = aspen_id(r), ic_self(0xb4) = aspen_id(r), apt_byte(r, IC_SELF + 0x30, 5);
    static const char *const ROOTS[] = {"", "C:\\Game\\", "D:", "x", "Style"};
    *arena<U>(0x70) = wordy_text(ROOTS[r.range(0, 4)], true), *arena<U>(0x74) = wordy_text(r.range(0, 1) ? "" : ROOTS[r.range(0, 4)], true), rpv_global(0x10f3058) = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x13e6b48) = aspen_id(r), *arena<U>(AU_A + 0x10) = r.next();
}
// a piece put
static void __thiscall reef_watch(U *watch, U *slot) { dev_note(0x4ed600, h6_at(slot)), watch[0] = (U)(uintptr_t)slot; if (*slot) ((U *)(uintptr_t)*slot)[0x2b8 / 4] = watch[0]; }
static U __thiscall reef_again(U track, U last, U pieces, U a) { h6_note<0x59dbb0>(track, last, pieces, a); if (dev_next() % 2) ic_self(0x660) = ic_p(0x15400); return dev_next(); }
static U __thiscall reef_steps(U self, U piece, U a) { h6_note<0x4edf70>(self, piece, a); if (dev_next() % 2) ic_self(0x660) = 0; return dev_next(); }
static void reef_piece(Rng &r) {
    strewn_args(r, 4), rpv_global(0x12f5608) = 0, broom_kind(0x10e00, 1, 0, 0), strcpy(arena<char>(0x12100), "Straight"), whin_object(r, 0x1305dd8, AU_D), rpv_global(0x12f8bec) = r.range(0, 1) ? ic_p(0x12100) : 0, rpv_global(0x1313c88) = ic_p(0x14400), *arena<U>(0x14420) = aspen_id(r);
    static const U STATES[] = {4, 4, 4, 4, 1, 1, 0};
    ic_self(0x144) = STATES[r.range(0, 6)], ic_self(0x60c) = r.range(0, 9) ? ic_p(AU_A) : 0, ic_self(0x660) = r.range(0, 4) ? ic_p(0x15600) : 0, ic_self(0x65c) = ic_p(AU_B), ic_self(0x614) = aspen_id(r), ic_self(0x7ec) = aspen_id(r), ic_self(0x5c4) = ic_p(0x14000), ic_self(0x5cc) = ic_p(0x14100), *arena<U>(0x141a8) = ic_p(0x14200), *arena<U>(0x14234) = r.next();
    apt_byte(r, IC_SELF + 0x658, 1), apt_byte(r, IC_SELF + 0x668, 1), apt_byte(r, 0x14314, 1);
    for (U k = 0; k < 4; k++) swift_ref(r, 0x15000 + k * 0x200, 0x158 + 0x14, k < 2 || k == 3 ? ic_p(0x15000 + (k + 1) % 4 * 0x200) : 0, 0, k * 2), swift_ref(r, 0x15000 + k * 0x200, 0x174 + 0x14, r.range(0, 1) ? ic_p(0x15000 + (k + 2) % 4 * 0x200) : 0, 0, k * 2 + 1);
    *arena<U>(AU_A + 0x1c) = r.range(0, 5) ? ic_p(0x15000) : 0, *arena<U>(AU_A + 0x20) = ic_p(0x15000 + (U)r.range(0, 3) * 0x200), *arena<U>(AU_B + 0x2c) = (U)r.range(-20, 150), *arena<U>(AU_B + 0x34) = aspen_or_none(r, AU_C), *arena<U>(AU_D + 0x58) = (U)r.range(0, 90), apt_set(AU_D + 0x68, (uint8_t)(r.next() & ~1u) | (r.range(0, 3) == 0));
    rpq_table(AU_B, swift_table(0), {AUV(0x1c, 7002855, AuAny, AuW, AuInOut<6>), AUV(0x24, 7002856, AuAny, AuW)}), rpq_table(AU_C, swift_table(1), {AUV(0x94, 7002857, AuAt<0x78>, AuW)}), *arena<U>(0x78) = r.range(0, 1) ? ic_p(0x12100) : 0, rpq_table(0x14000, swift_table(2), {AUV(0xa8, 7002858, AuAny, AuW, AuW)});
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
            {0x831700, reef_ends, nothing, wordy_texts({all_there, known, let_go, no_handle, ground, ground_ready, {0xddcf39, (void *)moor_each_gone}, AU(8294a0, AuAny, AuW, AuIn<1>), AU(82e1b0, AuAny, AuW), AU(829b70, AuAny, AuW), AU(9d5970, AuAny, AuW), AU(82b350, AuAny, AuW), AU(876740, AuAny, AuW, AuW), AUC(841750, AuAny), AU(840660, AuAny, AuW, AuW), AU(83fbc0, AuAny, AuW, AuW), AU(86a0d0, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(880f60, AuAny, AuW), AU(8bc450, AuAny, AuW, AuW), AU(afd9d0, AuAny, AuW, AuW), AU(4749e0, AuAny, AuW), AU(48ca00, AuAny, AuW), AU(800940, AuAny, AuW)}), {0x130ab8c, 0x1310f90, 0x1311650, 0x1310ef8, 0x13ce668}, 10000},
            {0x995810, reef_show, says_of, wordy_texts({all_there, {0xbcdfd0, (void *)re_alloc}, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), known, let_go, ground, ground_ready, called, ref_gone, box, {0x6a6ac0, (void *)nb_told}, {0x803d30, (void *)reef_loads}, AU(995700, AuAny, AuW), AU(9d84f0, AuAt<0x15800>, AuW, AuW), AU(9d7200, AuAny, AuW), AUC(841750, AuAny), {0x840d90, (void *)reef_thing}, AU(82fb30, AuAny, AuW, AuW, AuIn<3>), AU(82ed70, AuAny, AuW, AuW, AuW), AU(82eeb0, AuAny, AuW, AuW), AU(82ef00, AuAny, AuW, AuW), AU(82ee40, AuAny, AuW, AuW, AuW), AU(82b5c0, AuAny, AuW), AU(82fc00, AuAny, AuW, AuW), AU(6c3050, AuFirst, AuW, AuW, AuW, AuW), AU(6c2e80, AuAny, AuW, AuW)}), {0x13417fc, 0x1310f90, 0x1311650}, 10000},
            {0xc4ea20, reef_values, answers_four, wordy_texts({all_there, {0xbcdfd0, (void *)aspen_dirty}, {0xddcf99, (void *)reef_names}, {0xddcf39, (void *)moor_each_gone}, {0xc4e120, (void *)reef_shader}}), {0x13e6b8c, 0x13e6b90, 0x13e6b94, 0x13e6b98, 0x13e6b9c, 0x13e6ba0, 0x13e6ba4, 0x13e6ba8, 0x13e6bac}, 10000},
            {0x5e9d60, reef_changed, given_five, {AU(5d9720, AuNo, AuW), AU(5d5030, AuMaybe<AU_A>, AuW), AU(5d4fd0, AuMaybe<AU_A>, AuW), AU(5d4870, AuAny, AuW), AU(59acc0, AuAt<0x14000>, AuW), AU(8499a0, AuAny, AuW, AuW, AuW), AU(846a90, AuAny, AuW, AuW), AU(4ed550, AuAny, AuOutW<4>), AU(5d3810, AuAny, AuIn<4>, AuW), AU(5e5a90, AuAny, AuW, AuW, AuW), AU(5d4f10, AuUpTo<2>, AuW), AU(5d06c0, AuAny, AuOutW<4>, AuW), AU(5d0780, AuAny, AuOutW<4>, AuW, AuW, AuW), AU(5d0700, AuAny, AuIn<4>), AU(5cfb20, AuMaybe<AU_B>, AuIn<4>, AuW), {0x5e8480, (void *)reef_joins}, AU(5d1040, AuAny, AuOutW<11>, AuW), AU(5d0c80, AuAny, AuIn<11>), AU(5e9220, AuAny, AuW, AuB, AuIn<11>, AuW, AuIn<4>, AuW, AuW, AuW, AuW, AuB, AuW, AuW, AuW)}, {0x12f54e0}, 20000},
            {0x5d8610, reef_put, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]) & 0xff; }, {all_there, AUC(bce000, AuAny, AuW), AU(bc51e0, AuAny, AuOutW<16>), AU(bc9430, AuAny, AuW, AuW, AuB, AuB, AuInOut<16>, AuW), {0xbc5900, (void *)&reef_square<0xbc5900>}, {0xbc6f00, (void *)&reef_square<0xbc6f00>}, AU(5d6ee0, AuAny, AuW), AU(59a290, AuAny, AuW), {0x5d08a0, (void *)reef_car}, AU(84ae30, AuAny, AuOutW<13>), AU(84afe0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(5d4950, AuAny, AuW), AU(846af0, AuAny, AuW, AuW, AuW, AuW), AU(846a50, AuAny, AuW, AuIn<2>), AUC(40e0b0, AuAt<AU_D>), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x14100>, AuW), AU(843b20, AuYes, AuW, AuW, AuW, AuIn<1>, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(bd1880, AuAny, AuW), AU(84c320, AuAny, AuW), AU(5d48d0, AuAny, AuW)}, {}, 20000},
            {0xa3dc00, reef_design, [](void *fn) { return ((U(__fastcall *)(U, void *))fn)(ic_p(0x14804), AU_SELF); }, wordy_texts({all_there, room, handle, let_go, no_handle, same, AUC(bce000, AuAny, AuW), {0xdde005, (void *)reef_lower}, AU(a3ebd0, AuFirst, AuW), AU(a3e830, AuAny, AuW), {0xbd0080, (void *)reef_wide_room}, {0xa3d4c0, (void *)reef_file}, AU(a3e2f0, AuMaybe<AU_A>, AuW, AuW, AuW), AU(a3e580, AuMaybe<AU_A>, AuW, AuW, AuW), {0x4c2100, (void *)&reef_text<0x4c2100>}, AUF(a3d9d0, AuUpTo<4>, AuW, AuW)}), {0x12f5544, 0x13428d4}, 20000},
            {0xbf3ba0, reef_font, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6]); }, {{0xc31770, (void *)reef_layers}, AU(bd4060, AuAny, AuW)}, {}, 20000},
            {0x854a20, reef_drawn, answers_three, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0xddcf99, (void *)reef_slots}, {0xddcf39, (void *)moor_each_gone}, AU(84f2f0, AuAny, AuW, AuW), {0x854330, (void *)reef_parts}, AU(851c90, AuAny, AuW, AuW), AU(852080, AuAny, AuW, AuW), AU(851e80, AuAny, AuW, AuW), AU(852280, AuAny, AuW, AuW), AU(852480, AuAny, AuW, AuW), AU(852650, AuAny, AuW, AuW), AU(852860, AuAny, AuW, AuW), AU(852a60, AuAny, AuW, AuW), AU(852c60, AuAny, AuW, AuW), AU(852e90, AuAny, AuW, AuW),
                                                  AU(8501c0, AuAny, AuW, AuW, AuW), AU(850030, AuAny, AuW, AuW), AU(8505e0, AuAny, AuW, AuW, AuW), AU(850450, AuAny, AuW, AuW), AU(8503d0, AuAny, AuW, AuW, AuW), AU(850240, AuAny, AuW, AuW), AU(8507f0, AuAny, AuW, AuW, AuW), AU(850660, AuAny, AuW, AuW), AU(850a00, AuAny, AuW, AuW, AuW), AU(850870, AuAny, AuW, AuW), AU(850c10, AuAny, AuW, AuW, AuW), AU(850a80, AuAny, AuW, AuW), AU(850e20, AuAny, AuW, AuW, AuW), AU(850c90, AuAny, AuW, AuW), AU(851030, AuAny, AuW, AuW, AuW), AU(850ea0, AuAny, AuW, AuW)}, {}, 10000},
            {0x89e620, reef_model, given, {AU(8536c0, AuAny, AuW, AuW), AU(89c9d0, AuAny, AuW, AuW, AuW, AuIn<3>, AuW), AU(855a20, AuAny, AuW, AuW, AuW), AU(853ae0, AuAny, AuW), AU(853ac0, AuAny, AuW), AU(88f830, AuAny, AuW, AuW), AU(87b480, AuAny, AuW, AuW), AUC(436030, AuAny), AU(8131f0, AuAny, AuW, AuW), AU(90d380, AuAny, AuW, AuW)}, {0x130bbf8, 0x1310e60}, 20000},
            {0xc3e840, reef_archive, says_of, wordy_texts({all_there, bytes_room, AUC(bce000, AuAny, AuW), {0xbcfa40, (void *)h9c_byte_copy}, {0xbd0e90, (void *)dune_bytes_part}, AUC(bda0b0, AuAt<0x70>), AUC(bda0c0, AuAt<0x74>), {0xc03a90, (void *)reef_ending}, {0xc3c790, (void *)reef_named}, {0xc56fb0, (void *)reef_opened}, {0xc34850, (void *)reef_warned}, AU(c569b0, AuAny, AuW), AU(c51040, AuAny, AuW)}), {0x10f3058, 0x13e6b48}, 20000},
            {0x4f5950, reef_piece, given_four, wordy_texts({all_there, ref_gone, same, part, box, {0x6a6ac0, (void *)nb_told}, {0x4e63e0, (void *)&rowan_named<0x4e63e0>}, AU(4ee570, AuUpTo<50>, AuW, AuW, AuW), AUC(6c1da0, AuAt<AU_D>), AU(6bdf10, AuAny, AuW), AU(844800, AuAny, AuW, AuW), {0x4ed600, (void *)reef_watch}, {0x59dbb0, (void *)reef_again}, AU(5c95b0, AuAny, AuW, AuW, AuW), AU(5c95e0, AuAny, AuW, AuW, AuW), AU(4ee530, AuFloat, AuW), AU(581220, AuAny, AuOutW<13>), AU(581120, AuAny, AuW, AuInOut<13>), AU(5bf360, AuAny, AuW, AuIn<13>), AU(4ef1b0, AuAny, AuIn<13>), {0x4edf70, (void *)reef_steps}, AU(4f3cf0, AuAny, AuW, AuW),
                                                  AU(5d0950, AuAny, AuOutW<56>, AuW), AU(5d4f10, AuUpTo<2>, AuW), AU(59dc60, AuAny, AuW, AuW), AU(843900, AuAny, AuOutW<6>), AU(4bbc80, AuAny, AuW, AuW, AuW, AuW), AU(4bbce0, AuAny, AuW, AuW), AUC(40e0b0, AuAt<0x14300>), AU(843b20, AuYes, AuW, AuW, AuW, AuIn<1>, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(59e600, AuMaybe<0x15000>, AuW, AuW, AuW, AuB, AuIn<56>, AuW, AuIn<4>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(8e3f40, AuAny, AuW), AU(5d04a0, AuAny, AuW, AuW), AU(59da80, AuAny, AuW, AuW), AU(4f5530, AuAny, AuW, AuW, AuW, AuW, AuW), AU(4ee130, AuAny, AuW)}), {0x12f5608, 0x1305dd8, 0x12f8bec, 0x1313c88}, 20000},
        });
    }
#endif
