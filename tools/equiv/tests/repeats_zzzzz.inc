// Twelve larger functions: trains and what they carry, a piece tried, the track designer, effects by name, squares joined, rows placed, things put down, files over others, parks written (forever/src/rewrite/repeats_zzzzz.cpp).
#if EQUIV_PART == 1
static void strewn_args(Rng &r, U many) { rowan_args(r, many), rc_noise(r, 0x14000, 0x1a000); }   // (nothing empty where the test's own things are put)
template <U AT> static U *__thiscall thyme_name(U self, U *to) { return dev_note(AT, self), *to = wordy_any(), to; }
template <U AT> static U *__thiscall thyme_bytes(U self, U *to) { return dev_note(AT, self), *to = wordy_text(re_one_of(RE_WORDS), true), to; }
static U __thiscall thyme_half(U self) { return dev_note(0xbb4230, self), (dev_next() & ~0xffu) | (*(U *)(uintptr_t)self & 1); }
// a train's cars
static U *__thiscall thyme_from(U library, U *to, U **name) { return h6_note<0x496610>(library), re_note_bytes(0x496610, *name), to[0] = dev_next(), to; }
static U __thiscall thyme_car(U self, U i) { return h6_note<0x59b230>(self, i), ic_p(0x15000 + i % 6 * 0x40); }
static void thyme_cars(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5544) = 0, rpv_global(0x12f5638) = 1, swift_ref(r, IC_SELF, 0x64, ic_p(0x14000), 0, 0), swift_ref(r, IC_SELF, 0x80, ic_p(0x14800), 1, 1);
    rpq_table(0x14000, swift_table(0), {{0x40, (void *)&thyme_name<7002783>}}), apt_byte(r, 0x1402c, 1), apt_byte(r, 0x1482c, 1), *arena<U>(0x146f4) = ic_p(AU_A);
    const U many = (U)r.range(-1, 5);
    *arena<U>(AU_A) = many, *arena<U>(AU_A + 0x130) = many, ic_self(0xd0) = ic_p(AU_C), ic_self(0xa4) = r.range(0, 4) ? 0x20 : r.next();
    for (U k = 0; k < 6; k++) *arena<U>(0x15004 + k * 0x40) = ic_p(0x15300 + k * 8), *arena<U>(0x15300 + k * 8) = r.next();
}
// lift trains
static U __thiscall thyme_found(U self, U *to, U **name) { h6_note<0x5ab230>(self), nb_note(0x5ab230, *name); for (U k = 0; k < 7; k++) to[k] = dev_next(); return to[2] = ic_p(AU_C), dev_next(); }
static U *__thiscall thyme_train(U *self, U a, U b, U c) { return h6_note<0x56bf80>((U)(uintptr_t)self, a, b, c), self[0] = ic_p(swift_table(1)), *(float *)&self[0x6c / 4] = rpx_float(), self; }
static void thyme_lifts(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f54e0) = 0, swift_ref(r, IC_SELF, 0x64, brief_thing(0), 0, 0);
    ic_self(0x100) = r.range(0, 9) ? (U)r.range(-1, 0) : r.next(), ic_self(0x140) = (U)r.range(0, 3), ic_self(0xfc) = ic_p(0x16000), ic_self(0x13c) = ic_p(AU_T);
    for (U k = 0; k < 4; k++) *arena<float>(AU_T + k * 0x20 + 4) = (float)r.range(-10000, 10000) / 37;
    rpq_table(0x14000, swift_table(0), {{0x3c, (void *)&thyme_name<7002784>}}), *arena<U>(0x146f4) = ic_p(AU_B), *arena<U>(AU_B + 0x24) = r.range(0, 2) ? (U)(uintptr_t)re_one_of(RE_WORDS) : 0;
    *arena<U>(AU_C + 0xb0) = aspen_id(r), *arena<U>(AU_C + 0xb4) = aspen_id(r), rpq_table(0x14700, swift_table(1), {AUV(0x34, 7002785, AuAny, AuW, AuW), AUV(0x20, 7002786, AuAny, AuW, AuW), AUV(0x24, 7002787, AuAny, AuW, AuW)});
}
// what cars carry
static U __thiscall thyme_kind(U self, U kind) { return h6_note<0xa31340>(self, kind), *(U *)(uintptr_t)(self + 0x58) = kind, dev_next(); }
static void thyme_carried(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x134288c) = 0, rpv_global(0x13427cc) = 1;
    const U cars = (U)r.range(0, 3), carried = (U)r.range(0, 4);
    broom_list(IC_SELF + 0x208, 0x10800, cars);
    U before = IC_SELF + 0x220;
    for (U k = 0; k <= carried; k++) {
        const U node = k < carried ? 0x10880 + k * 0x10 : IC_SELF + 0x22c, its = 0x17000 + k * 0x40;
        *arena<U>(before) = ic_p(node), *arena<U>(node + 4) = ic_p(before), *arena<U>(node) = 0, before = node;
        if (k < carried) *arena<U>(node + 8) = ic_p(its), swift_ref(r, its, 0x14, ic_p(0x17800 + k * 0x80), 1, 8 + k), quick_link(its - IC_SELF, k), *arena<U>(0x17858 + k * 0x80) = (U)r.range(1, 5) * 0x100;
    }
    for (U k = 0; k < 3; k++) {
        const U its = 0x15000 + k * 0x100, carries = 0x16000 + k * 0x80;
        *arena<U>(0x10808 + k * 0x10) = ic_p(0x15800 + k * 0x20), swift_ref(r, 0x15800 + k * 0x20, 0x14, ic_p(its), 0, k), *arena<U>(its + 0x9c) = r.range(0, 3) ? ic_p(carries) : 0, rpq_table(its + 0x40, swift_table(2), {{0, (void *)&thyme_name<7002788>}});
        *arena<U>(carries + 0x5c) = (U)r.range(0, 3), *arena<U>(carries + 0x60) = ic_p(carries + 0x68), *arena<U>(carries + 0xc) = aspen_wide();
        for (U j = 0; j < 3; j++) *arena<U>(carries + 0x68 + j * 4) = r.range(0, 5) ? (U)r.range(1, 5) * 0x100 : 0;
    }
}
// a piece tried
static U __thiscall thyme_fits(U squares, U shape, U design, U slope, U from_end, U turned, U other_way, U *x, U *y, U *z, U ends) {
    h6_note<0xbc9570>(squares, shape, design, slope, from_end, turned, other_way & 0xff, ends);
    for (U *one : {x, y, z}) *one = dev_next() % 100;
    return (dev_next() & ~0xffu) | (dev_next() % 5 != 0);
}
static U __thiscall thyme_near(U ride, U x, U y, U z, U from_end, U design, U slope, U other_way, U joins, U also, uint8_t *fits) {
    return h6_note<0x59af70>(ride, x, y, z, from_end, design, slope, other_way & 0xff, joins, also), *fits = (uint8_t)(dev_next() % 2), dev_next() % 3 ? ic_p(BRIEF_THINGS + 0x200 + dev_next() % 2 * 0x200) : 0;
}
static U __thiscall thyme_made(U self, U from_end, U design, U slope, U x, U y, U z, U other_way, U near_one, U fits, U near_other, U fits_other) {
    return h6_note<0x5d08a0>(self, from_end, design, slope, x, y, z, other_way & 0xff, near_one, fits & 0xff, near_other, fits_other & 0xff), *(U *)(uintptr_t)self = 1, self;
}
static void thyme_tried(Rng &r) {
    U *const a = arena<U>(0x60);
    strewn_args(r, 17), nt_handles(), rpv_global(0x12f54e0) = 0, rpv_global(0x12f5608) = 1, swift_ref(r, IC_SELF, 0x64, brief_thing(0), 0, 0);
    a[6] = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu, a[7] = ic_p(AU_A), a[9] = ic_p(AU_B), a[10] = r.range(0, 3) ? r.next() | 1 : r.next() & ~0xffu, a[11] = aspen_id(r), a[12] = r.range(0, 3) ? 0 : brief_thing((U)r.range(1, 2)), a[13] = r.range(0, 9) ? (U)r.range(0, 2) : r.next();
    swift_ref(r, 0x14000, 0x16c, r.range(0, 1) ? ic_p(AU_D) : 0, 1, 1), swift_ref(r, 0x14000, 0x188, r.range(0, 1) ? ic_p(AU_D) : 0, 1, 2);
    rpq_table(0x14000, swift_table(0), {AUV(0, 7002789, AuAny, AuW, AuW)}), rpq_table(0x14040, swift_table(1), {AUV(0x24, 7002790, AuAny, AuW)}), rpq_table(AU_B, swift_table(2), {AUV(0, 7002791, AuUpTo<2>, AuW, AuW, AuW)});
    *arena<U>(0x156f4) = ic_p(0x16000), *arena<U>(0x161a8) = aspen_id(r), apt_set(AU_C + 1, (uint8_t)r.range(0, 5)), apt_byte(r, AU_C + 0x94, 1);
}
// the track designer
static U __thiscall thyme_chosen(U self, uint8_t *to) { return dev_note(0x59d940, self), to[0x25] = (uint8_t)(dev_next() % 2), dev_next(); }
static void thyme_designer(Rng &r) {
    strewn_args(r, 2), rpv_global(0x12f51b4) = 0, rpv_global(0x12f5544) = 1, rpv_global(0x12f54e0) = 2, broom_kind(0x10e00, (U)r.range(0, 3) != 0, (U)r.range(0, 5) != 0, 0);
    arena<U>(0x60)[0] = r.range(0, 4) ? ic_p(0x14000) : 0, aspen_class(0x14000, swift_table(0), {}), swift_ref(r, 0x14000, 0x374, r.range(0, 5) ? ic_p(AU_A) : 0, 2, 0), *arena<U>(0x146f4) = ic_p(AU_B);
    *arena<U>(AU_B + 0xb0) = aspen_id(r), *arena<U>(AU_B + 0xe4) = aspen_id(r), *arena<U>(AU_B + 0x1a4) = aspen_id(r), apt_set(AU_C + 1, (uint8_t)r.range(0, 5));
    ic_self(0x5cc) = aspen_id(r), ic_self(0x5d0) = aspen_id(r), ic_self(0x65c) = aspen_or_none(r, AU_D), rpq_table(AU_D, swift_table(1), {AUV(0, 7002792, AuAny, AuW, AuW)});
}
// effects by name
static U __thiscall thyme_which(U shape, U **name, U from) { return h6_note<7002793>(shape, from), nb_note(7002793, *name), dev_next() % 4 && ic_self(0xd8) < 10 ? dev_next() % 100 : ~0u; }
static const char *__thiscall thyme_where(U shape, U which) { return h6_note<0x862480>(shape, which), dev_next() % 6 ? re_one_of(RE_WORDS) : nullptr; }
static U __thiscall thyme_place(U shape, U which, U *more) { return h6_note<0x8619e0>(shape, which), au_note<0x8619e0>((U)(uintptr_t)more), *more = dev_next(), dev_next(); }
static U __thiscall thyme_letter(U **text, U letter, U from) { return nb_note(0xbced70, *text), dev_note(0xbced70, letter & 0xffff), dev_note(0xbced70, from), dev_next() % 5 ? dev_next() % 3 : ~0u; }
static U __fastcall thyme_library() { return dev_note(0x9c5560, 1), ic_p(AU_C); }
static U __thiscall thyme_effect(U library, U **path) { return h6_note<0x9c5d50>(library), nb_note(0x9c5d50, *path), dev_next() % 5 ? ic_p(AU_D) : 0; }
static U __thiscall thyme_more(U *list, U many) { return h6_note<0xb4b690>((U)(uintptr_t)list, many), list[0] = ic_p(0x14000), list[1] = many, dev_next(); }
static void thyme_effects(Rng &r) {
    brief_fresh(r), nt_handles(), ic_self(0xa8) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {{4, (void *)thyme_which}}), ic_self(0xd8) = (U)r.range(0, 3), ic_self(0xd4) = ic_self(0xd8) || r.range(0, 1) ? ic_p(0x14000) : 0;
    for (U k = 0; k < 12; k++) quick_link(0x14000 + k * 0x28 - IC_SELF, k), *arena<U>(0x14004 + k * 0x28) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = aspen_or_none(r, AU_B + k * 0x40), rpq_table(AU_B + k * 0x40, swift_table(1), {AUV(0, 7002794, AuAny, AuW, AuW)}), apt_byte(r, AU_B + k * 0x40 + 0x2c, 1);
}
// squares joined
static U __thiscall thyme_wider(U *list, U room) { return h6_note<0xb995d0>((U)(uintptr_t)list, room), list[1] = room, dev_next(); }
static void thyme_squares(Rng &r) {
    U *const a = arena<U>(0x60);
    const int wide = r.range(0, 5) ? r.range(1, 4) : 14, high = r.range(0, 5) ? r.range(1, 4) : 14;
    strewn_args(r, 3), nt_handles(), rpv_global(0x13d05fc) = 0, rpv_global(0x13d0634) = 1, a[0] = (U)r.range(0, wide - 1), a[1] = (U)r.range(0, high - 1), a[2] = (U)r.range(0, 3);
    ic_self(0x64) = (U)wide, ic_self(0x68) = (U)high, ic_self(0x6c) = ic_p(0x14000), ic_self(0x74) = ic_p(0x15800), ic_self(0x78) = 4;
    const int often = r.range(0, 8);
    for (int k = 0; k < wide * high; k++) *arena<U>(0x14000 + k * 0x18) = (U)(r.range(0, often) ? r.range(0, 3) : -1);
    for (U k = 0; k < 4; k++) {
        const U at = 0x15800 + k * 0xb8, held = 0x16400 + k * 0x100;
        swift_ref(r, at, 0x18, ic_p(0x16000 + (r.range(0, 3) ? 0 : 0x40)), 0, k), swift_ref(r, at, 0x70, r.range(0, 2) ? ic_p(held) : 0, 1, k + 4), quick_link(at + 0x5c - IC_SELF, k);
        const U many = (U)r.range(0, 2);
        U before = 0x16800 + k * 0x80;
        *arena<U>(before + 4) = 0;
        for (U j = 0; j <= many; j++) { const U node = 0x16810 + k * 0x80 + j * 0x10; *arena<U>(before) = ic_p(node), *arena<U>(node + 4) = ic_p(before), *arena<U>(node) = 0, before = node; }
        *arena<U>(held + 0xc4) = *arena<U>(before + 4);
    }
}
// a row placed
template <U AT> static U __thiscall thyme_next(U one) { static const U NEXT[] = {0, 0, IC_SELF, IC_SELF, IC_SELF, AU_C}; dev_note(AT, one); const U at = NEXT[dev_next() % 6]; return at ? ic_p(at) : 0; }
static U __thiscall thyme_pieces(U *list, U many) { return h6_note<0xbb0370>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static void thyme_row(Rng &r) {
    U *const a = arena<U>(0x60);
    strewn_args(r, 6), nt_handles(), rpv_global(0x13d05fc) = 0, rpv_global(0x130bbec) = 1, whin_object(r, 0x1313c60, AU_D), swift_ref(r, IC_SELF, 0x1c4, brief_thing((U)r.range(0, 1)), 0, 0);
    a[0] = (U)r.range(0, 3), a[1] = (U)r.range(0, 5), a[2] = (U)r.range(0, 5), a[3] = (U)(r.range(0, 5) ? r.range(2, 5) : r.range(-1, 1)), a[4] = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu, a[5] = r.range(0, 2) ? 0 : brief_thing((U)r.range(0, 1));
    ic_self(0x1d4) = ic_p(0x14000), ic_self(0x1d8) = r.range(0, 2) ? a[3] & 7 : (U)r.range(0, 5), ic_self(0x1e4) = r.range(0, 2) ? a[0] : (U)r.range(0, 3), ic_self(0x1dc) = r.range(0, 2) ? a[1] : (U)r.range(-1, 5), ic_self(0x1e0) = r.range(0, 2) ? a[2] : (U)r.range(-1, 5), ic_self(0x1e8) = aspen_or_none(r, 0x14800);
    if (ic_self(0x1d8) > 5) ic_self(0x1d8) = 5;
    rpq_table(IC_SELF + 0x40, swift_table(0), {AUV(0x1c, 7002795, AuAny, AuW, AuOutW<6>)}), rpq_table(AU_A + 0x40, swift_table(1), {AUV(0x80, 7002796, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}), *arena<U>(0x15040) = *arena<U>(AU_A + 0x40);
    for (U k = 0; k < 5; k++) swift_ref(r, 0x14000 + k * 0x1c, 0x14, ic_p(0x15000), 1, k + 1);
    for (U at : {(U)AU_A, 0x15000u}) *arena<U>(at + 0x64) = (U)r.range(-1, 4), *arena<U>(at + 0x68) = (U)r.range(-1, 4);
    *arena<U>(0x16064) = (U)r.range(1, 4), *arena<U>(0x16068) = (U)r.range(1, 4), *arena<U>(0x1606c) = ic_p(0x16100);
    for (U k = 0; k < 16; k++) *arena<U>(0x16100 + k * 0x18) = (U)r.range(-1, 9);
}
// a thing put down
static U *__thiscall thyme_thing(U *self, U a, U b, U c) { return h6_note<0x830740>((U)(uintptr_t)self, a, b, c), self[0] = ic_p(swift_table(0)), self[0x9c / 4] = ic_p(0x15000), self[0x2c / 4] = dev_next(), self; }
static U __thiscall thyme_well(U self, U thing) { return h6_note<0x83fab0>(self, thing), dev_next() | 1; }
static void thyme_put(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x1310f90) = 0, rpv_global(0x13063bc) = 1, broom_kind(0x10e00, (U)r.range(0, 5) != 0, 0, 0), aspen_class(AU_C, swift_table(2), {});
    whin_object(r, 0x1311650, AU_A), apt_byte(r, AU_A + 0x2c, 1), whin_object(r, 0x1305dd8, AU_B), whin_object(r, 0x1313c60, AU_D), rpv_global(0x10edc38) = (U)r.range(0, 1), rpv_global(0x1313c64) = r.next(), rpv_global(0x1342708) = aspen_id(r), rpv_global(0x1106e38) = ic_p(0x14000);
    apt_byte(r, IC_SELF + 0x184, 2), apt_byte(r, IC_SELF + 0x1e8, 1), apt_byte(r, IC_SELF + 0x154, 5), apt_byte(r, IC_SELF + 0x114, 1), ic_self(0x16c) = r.range(0, 9) ? ic_p(AU_C + 0x80) : 0, *arena<U>(AU_C + 0x88) = (r.next() & 0xffff0000) | (U)r.range(0, 8);
    ic_self(0x15c) = ic_p(0x1c000), *arena<U>(0x1c00c) = aspen_or_none(r, AU_C), ic_self(0x2cc) = ic_p(BRIEF_THINGS), *arena<U>(BRIEF_THINGS + 0x104) = (U)r.range(-1, 100), *arena<U>(AU_B + 0x58) = (U)r.range(0, 150), *arena<U>(AU_B + 0x68) = r.range(0, 2) ? r.next() & ~1u : r.next();
    swift_ref(r, IC_SELF, 0x200, r.range(0, 4) ? ic_p(0x16000) : 0, 1, 0), rpq_table(0x16000, swift_table(1), {AUV(0x30, 7002797, AuUpTo<5>, AuW)}), apt_set(0x1608b, (uint8_t)r.range(0, 3)), ic_self(0x218) &= 0xbfffffff;
    rpq_table(0x14f00, swift_table(0), {AUV(0, 7002798, AuAny, AuW, AuW)});
    static const U WHAT[] = {0, 0x1c, 0x1c, 5};
    *arena<U>(0x15004) = r.range(0, 2) ? r.next() | (1u << 25) : r.next() & ~(1u << 25), *arena<U>(0x15048) = WHAT[r.range(0, 3)], *arena<U>(0x15050) = (U)r.range(-1, 2), *arena<U>(0x15054) = ic_p(0x15100), *arena<U>(0x15100) = ic_p(0x15120), *arena<U>(0x15138) = ic_p(0x15160), *arena<U>(0x15160) = aspen_or_none(r, 0x15170), *arena<U>(0x15170) = (U)r.range(-1, 5);
    *arena<U>(0x14844) = (U)r.range(-1, 4), *arena<U>(0x14018) = 3, *arena<U>(0x14014) = ic_p(0x14100), *arena<U>(0x1401c) = ic_p(0x14200);
    for (U k = 0; k < 4; k++) *arena<U>(0x14100 + k * 4) = ic_p(0x14200 + k * 0x80), apt_byte(r, 0x1425c + k * 0x80, 2);
    ic_self(0x2a8) = ic_p(0x16100), *arena<U>(0x1610c) = aspen_id(r);
}
// a file over others
static U *__thiscall thyme_opened(U *self, U **file, U **name, U is_shared) { return h6_note<0xc3c3e0>((U)(uintptr_t)self, is_shared), re_note_bytes(0xc3c3e0, *file), re_note_bytes(0xc3c3e0, *name), self[0] = ic_p(swift_table(1)), self; }
static U __cdecl thyme_missing(const char *form, const char *a, const char *b) { ra_letters(0xbdab30, form), ra_letters(0xbdab30, a); if (strstr(form, "no%s")) ra_letters(0xbdab30, b); return dev_next(); }
static U *__thiscall thyme_entry(U self, U *to, U i) { return h6_note<0xc3c6d0>(self, i), *to = wordy_text(re_one_of(RE_WORDS), true), to; }
static U *__thiscall thyme_path(U **name, U *to, U **entry) { return re_note_bytes(0xcae390, *name), re_note_bytes(0xcae390, *entry), *to = wordy_text(re_one_of(RE_WORDS), true), to; }
static U *__thiscall thyme_widened(U *to, U **from) { return re_note_bytes(0xbcfef0, *from), *to = wordy_any(), to; }
static U *__fastcall thyme_looks(U *to, U **own, U folder, U **file) { nb_note(0xc07a90, *own), dev_note(0xc07a90, folder), nb_note(0xc07a90, *file); for (U k = 0; k < 13; k++) to[k] = dev_next(); return to; }
static void thyme_overlay(Rng &r) {
    brief_fresh(r), apt_set(IC_SELF + 0xf8, (uint8_t)(r.range(0, 9) == 0)), apt_byte(r, IC_SELF + 0x108, 1), ic_self(0x24) = wordy_text(re_one_of(RE_WORDS), true), ic_self(0x100) = aspen_id(r), ic_self(0xfc) = aspen_id(r), quick_link(0xe4, 0);
    rpq_table(IC_SELF + 0xa8, swift_table(0), {AUV(4, 7002799, AuAny, AuW, AuW)}), rpq_table(0x14f00, swift_table(1), {AUV(0, 7002800, AuAny, AuW, AuW)}), *arena<U>(AU_C + 0x74) = ic_p(AU_C + 0x80), *arena<U>(AU_C + 0x80) = ic_p(AU_C + 0x90), *arena<U>(AU_C + 0x94) = ic_p(AU_C + 0x80);
}
// a park written
static U __thiscall thyme_is_file(U **name) { return re_note_bytes(0xbe45e0, *name), (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U *__thiscall thyme_file(U *self, U **name) { nb_note(0x7faa80, *name); for (U k = 0; k < 6; k++) self[k] = dev_next(); return self; }
static U *__thiscall thyme_kinds(U *self, U how) { dev_note(0x804590, how); for (U k = 0; k < 10; k++) self[k] = dev_next(); return self[6] = ic_p(AU_D), self; }
static U __fastcall thyme_kind_of(const U *id, U many, U ids, U *which, uint8_t *there) { return dev_note(0x801450, *id), dev_note(0x801450, many), dev_note(0x801450, ids), *which = dev_next() % 4, *there = 1, (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
template <U AT> static U __thiscall thyme_to_file(const U *kinds, const U *file) { return dev_note(AT, kinds[4]), dev_note(AT, file[4]), dev_note(AT, file[5]), dev_next(); }
static U __thiscall thyme_part(const U *kinds, U writer, const U *file) { return h6_note<0x802e30>(writer, kinds[4], file[4], file[5]), dev_next(); }
static U __thiscall thyme_wrote(const U *file, const U *from, U bytes) { return dev_note(0xbe4060, file[4]), dev_note(0xbe4060, *from), dev_note(0xbe4060, bytes), dev_next(); }
static U __fastcall thyme_headed(const U *heading, const U *file) { return dev_note(0x801d50, heading[0]), dev_note(0x801d50, file[4]), dev_next(); }
static U __thiscall thyme_is_well(const U *file) { return dev_note(0xbe40d0, file[4]), (dev_next() & ~0xffu) | (dev_next() % 6 != 0); }
static void thyme_park(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(AU_A), *arena<U>(AU_A) = wordy_any(), arena<U>(0x60)[1] = aspen_or_none(r, AU_B), rpq_table(AU_B, swift_table(0), {AUV(0x24, 7002801, AuAny, AuW, AuIn<1>), AUV(0x28, 7002802, AuAny, AuW, AuIn<1>), AUV(0x2c, 7002803, AuAny, AuW)});
    broom_list(AU_C, 0x10800, (U)r.range(0, 4)), rpv_global(0x10f06d0) = *arena<U>(AU_C);
    for (U k = 0; k < 4; k++) *arena<U>(0x10808 + k * 0x10) = ic_p(0x10900 + k * 0x10), rpq_table(0x10900 + k * 0x10, swift_table(1), {AUV(4, 7002804, AuAny, AuW), AUV(0x18, 7002805, AuAny, AuW, AuIn<1>)}), *arena<U>(AU_D + k * 4) = aspen_or_none(r, AU_D + 0x40 + k * 0x20);
}
// a thing written
extern "C" uint32_t __cdecl call_in_place_fast(uintptr_t fn, uint32_t first, uint32_t second, uint32_t bytes, void(__cdecl *fill)(uint8_t *area, void *context), void *context);
static void __cdecl thyme_given(uint8_t *area, void *) {   // (a reference made where it is given)
    U *const ref = (U *)area, *const head = arena<U>(0x1c100);
    ref[0] = 0xf26ae0, ref[1] = ic_p(0x1c000), ref[2] = head[0], ref[3] = ic_p(0x1c100), ref[4] = (U)(uintptr_t)ref, ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)&ref[2], head[0] = (U)(uintptr_t)&ref[2];
}
static U __thiscall thyme_needs(U self, U *list, U *many) {
    h6_note<0x800a00>(self, list[1], *many), list[0] = ic_p(0x15000), *many = dev_next() % 5;
    for (U k = 0; k < *many; k++) *arena<U>(0x15000 + k * 4) = ic_p(0x10900 + dev_next() % 5 * 0x10);
    return dev_next();
}
static void thyme_writing(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = wordy_any(), *arena<U>(0x1c00c) = r.range(0, 9) ? ic_p(0x10900) : 0;
    for (U k = 0; k < 5; k++) rpq_table(0x10900 + k * 0x10, swift_table(1), {AUV(4, 7002829, AuAny, AuW), AUV(0x18, 7002830, AuAny, AuW, AuIn<1>)});
    for (U k = 0; k < 4; k++) *arena<U>(AU_D + k * 4) = aspen_or_none(r, AU_D + 0x40 + k * 0x20);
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
            {0x59cf00, thyme_cars, nothing, wordy_texts({alloc, known, narrow, source_gone, {0xbce970, (void *)due_compared}, AU(845e40, AuAny, AuW), AU(59ac60, AuAt<0x14000>, AuW), {0xbb4230, (void *)thyme_half}, AU(59a430, AuAny, AuW, AuW), {0x59b230, (void *)thyme_car}, AUC(496040, AuAt<AU_D>), {0x496610, (void *)thyme_from}, AU(59a5f0, AuFirst, AuW, AuW, AuIn<1>, AuW), AU(5d49d0, AuMaybe<0x14800>, AuW), AU(5e1f20, AuAny, AuW, AuW), AU(5d5030, AuMaybe<AU_D>, AuW), AU(846a90, AuAt<AU_D + 0x80>, AuW, AuW), AU(87eec0, AuAt<AU_D + 0xc0>, AuW), AU(59be00, AuAny, AuW), AU(59c270, AuAny, AuW, AuW, AuW)}), {0x12f5544, 0x12f5638}, 5000},
            {0x5df4a0, thyme_lifts, nothing, with(wordy_texts(joins), {all_there, says_so, ref_gone, handle, let_go, AU(5aec30, AuAny, AuW, AuW), AU(5d48d0, AuAny, AuW), AU(5d4870, AuAny, AuW), AU(59acc0, AuAt<0x14000>, AuW), {0x5ab230, (void *)thyme_found}, {0x56bf80, (void *)thyme_train}, AU(56dc80, AuAny, AuW, AuIn<3>, AuW, AuW, AuW, AuW, AuW, AuW), AU(59a100, AuAny, AuW, AuW), AU(563420, AuAny, AuW, AuW, AuW), AU(55f4f0, AuAny, AuW, AuW), {0x510800, (void *)&auc_assigned<0x510800>}}), {0x12f54e0}, 5000},
            {0x5956c0, thyme_carried, nothing, with(wordy_texts(joins), {all_there, says_so, prints, handle, let_go, no_handle, AU(a31150, AuFirst, AuW, AuW, AuW, AuW), {0x591fd0, (void *)&auc_assigned<0x591fd0>}, {0xa31340, (void *)thyme_kind}, AU(593900, AuAny, AuW)}), {0x134288c, 0x13427cc}, 5000},
            {0x5e77c0, thyme_tried, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13], a[14], a[15], a[16]) & 0xff; }, {alloc, handle, unlinked, let_go, AUC(bce000, AuAny, AuW), AU(59ac60, AuAny, AuW), AU(59a2d0, AuAny, AuW), AU(59acc0, AuAt<0x15000>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_C>, AuW), {0xbc9570, (void *)thyme_fits}, AU(5d5550, AuYes, AuW, AuW), {0x59af70, (void *)thyme_near}, {0x5d08a0, (void *)thyme_made}, AU(5e6c30, AuAt<0x14000>, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuW), {0x4e6410, (void *)&auc_assigned<0x4e6410>}, AU(846a50, AuAny, AuW, AuW), AUC(40e0b0, AuAt<AU_C + 0x80>), AU(5d48d0, AuAny, AuW), AU(843b20, AuYes, AuW, AuW, AuW, AuIn<1>, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(bd1880, AuAny, AuW)}, {0x12f54e0, 0x12f5608}, 20000},
            {0x4f8100, thyme_designer, given_two, wordy_texts({all_there, called, ref_gone, tip, hides, shows, AU(5b56c0, AuAny, AuW, AuW), AU(59ab70, AuAny, AuW, AuW), AU(8450f0, AuAny, AuW, AuW), AU(4bb920, AuAny, AuW, AuW, AuW), AU(4bbae0, AuAny, AuW, AuW), AU(5d1f20, AuAny, AuW, AuW), AU(4f1df0, AuAny, AuW), AU(4f3cf0, AuAny, AuW, AuW), AU(59ab30, AuAny, AuW, AuW), AU(6a8350, AuAny, AuW, AuW, AuW, AuW), AU(5d1e60, AuAny, AuW, AuW), {0x59d940, (void *)thyme_chosen}, AU(4f1e60, AuYes, AuW, AuW, AuW, AuW, AuIn<2>), AU(4ee3a0, AuAny, AuW, AuW, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_C>, AuW), AU(5d2020, AuMaybe<AU_A>, AuW, AuW), AU(5d0630, AuAny, AuW), AU(5d0640, AuAny, AuW), AU(5d24b0, AuAny, AuW), AU(59b030, AuAny, AuW), AU(4f5530, AuAny, AuW, AuW, AuW, AuW, AuW), AU(4f5060, AuAny, AuW), AU(4f41c0, AuAny, AuW, AuW)}), {0x12f51b4, 0x12f5544, 0x12f54e0}, 10000},
            {0xb4bfc0, thyme_effects, nothing, with(wordy_texts(joins), {all_there, known, prints, handle, let_go, {0xddcf39, (void *)moor_each_gone}, {0x862480, (void *)thyme_where}, {0x8619e0, (void *)thyme_place}, {0xbced70, (void *)thyme_letter}, {0xbd0810, (void *)due_part}, {0x9c5560, (void *)thyme_library}, {0x9c5d50, (void *)thyme_effect}, {0xb4b690, (void *)thyme_more}, AU(9d4e40, AuAny, AuW, AuW), AU(b48c10, AuAny, AuW, AuW, AuW)}), {}, 5000},
            {0xba1e90, thyme_squares, given_three, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), handle, let_go, no_handle, {0xb995d0, (void *)thyme_wider}, AU(ba9490, AuAny, AuW), {0xb9bfa0, (void *)&auc_assigned<0xb9bfa0>}}, {0x13d05fc, 0x13d0634}, 10000},
            {0xbb0d30, thyme_row, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, {all_there, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), known, handle, let_go, AU(843900, AuAny, AuOutW<6>), AU(4ad740, AuAny, AuW), {0xbb0370, (void *)thyme_pieces}, {0xb956f0, (void *)&auc_assigned<0xb956f0>}, {0x4aa7e0, (void *)&auc_assigned<0x4aa7e0>}, AU(ba4b90, AuAny, AuW, AuW), AU(84cae0, AuFirst, AuW, AuW, AuW, AuW), AU(84b150, AuAny, AuW, AuW), AU(843980, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0x8dd190, (void *)&rpv_new<0x8dd190, 0x1313c60, 0x88, U, U, U>}, AU(8dcee0, AuAny, AuW, AuIn<6>), AU(8dee80, AuAny, AuW, AuIn<6>, AuW, AuW), AU(843d60, AuAny, AuW, AuW, AuW, AuW, AuIn<1>, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW), AUC(491140, AuAt<0x16000>), {0xbaf4d0, (void *)&thyme_next<0xbaf4d0>}, {0xbaf570, (void *)&thyme_next<0xbaf570>}, AU(b9f470, AuAny, AuW, AuW), AU(ba94c0, AuAny, AuW, AuW)}, {0x13d05fc, 0x130bbec, 0x1313c60}, 10000},
            {0x839870, thyme_put, given, {all_there, known, ground, AU(8d41b0, AuAny, AuW, AuW, AuW), AUC(6c1da0, AuAt<AU_B>), AU(41b160, AuYes, AuW), AU(a1f8c0, AuAny, AuW), AU(6b8a00, AuAny, AuW, AuW), AU(6bce00, AuAny, AuW, AuW, AuW, AuW, AuW), {0x8dd190, (void *)&rpv_new<0x8dd190, 0x1313c60, 0x88, U, U, U>}, AU(6c2090, AuAny, AuW), AU(6c3050, AuFirst, AuW, AuW, AuW, AuW), AU(838ac0, AuAny, AuW), AU(838b60, AuAny, AuW), {0x830740, (void *)thyme_thing}, AU(82abf0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<3>, AuW), AU(82ada0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<3>, AuW), AU(827990, AuAny, AuW, AuW), AU(45eea0, AuAny, AuW, AuW), AU(41bf20, AuAny, AuW), AU(463530, AuAny, AuW, AuW, AuW), AU(82af50, AuAny, AuW, AuW), AUC(841750, AuAny), {0x83fab0, (void *)thyme_well}, AUC(85c890, AuAny), AU(8294a0, AuAny, AuW, AuIn<1>), AU(8d3590, AuAny, AuW, AuW), AU(491390, AuAny, AuW), AU(40f6e0, AuAny, AuOutW<1>, AuW), AU(5c0e30, AuAny, AuW, AuIn<1>, AuW, AuW), {0x40f730, (void *)&re_struct_gone<0x40f730>}, AU(6bdf10, AuAny, AuW), AU(8de200, AuAny, AuW)}, {0x1310f90, 0x13063bc, 0x1311650, 0x1305dd8, 0x1313c60, 0x10edc38, 0x1313c64, 0x1342708, 0x1106e38, 0x12f56d8}, 20000},
            {0xcaea60, thyme_overlay, nothing, wordy_texts({alloc, narrow, source_gone, bytes_room, AUC(bda0a0, AuAny), {0xc3c3e0, (void *)thyme_opened}, {0x403e10, (void *)glad_bytes_with}, AU(c41060, AuYes, AuW, AuW, AuW), {0xbdab30, (void *)thyme_missing}, AU(bdbe60, AuAny, AuW, AuW), AU(bd9d20, AuAny, AuW, AuIn<1>), AU(c3abe0, AuUpTo<4>, AuW), {0xc3c6d0, (void *)thyme_entry}, {0xcae390, (void *)thyme_path}, {0xbcfef0, (void *)thyme_widened}, {0xc07a90, (void *)thyme_looks}, {0xbd9f00, (void *)spelt_library}, AU(bd9b20, AuFirst, AuOutW<1>, AuW), AU(c3abf0, AuUpTo<5>, AuW), AUC(c374c0, AuAt<AU_C>), AU(c20f60, AuAny, AuW)}), {}, 5000},
            {0x804650, thyme_park, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U))fn)(a[0], a[1]) & 0xff; }, with(wordy_texts(joins), {all_there, narrow, called, ref_gone, {0xbe45e0, (void *)thyme_is_file}, {0xbe4650, (void *)wordy_gone}, {0xbe46c0, (void *)wordy_moved}, {0x7faa80, (void *)thyme_file}, {0xbe40d0, (void *)thyme_is_well}, AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)nb_told}, AU(80a5d0, AuAny, AuOutW<7>), {0x801d50, (void *)thyme_headed}, {0x804590, (void *)thyme_kinds}, {0x801450, (void *)thyme_kind_of}, AU(801c90, AuAny, AuIn<1>), {0x802ce0, (void *)&thyme_to_file<0x802ce0>}, {0xbe4060, (void *)thyme_wrote}, {0x802e30, (void *)thyme_part}, AU(802bb0, AuAny, AuIn<1>), {0x7faa20, (void *)&re_struct_gone<0x7faa20>}}), {0x10f06d0}, 10000},
            {0x804d50, thyme_writing, [](void *fn) { return call_in_place_fast((uintptr_t)fn, ic_p(0x60), 0, 0x14, thyme_given, nullptr) & 0xff; }, wordy_texts({all_there, {0xbcdfd0, (void *)re_alloc}, called, ref_gone, unlinked, let_go, {0x7faa80, (void *)thyme_file}, {0xbe40d0, (void *)thyme_is_well}, AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)nb_told}, AU(80a5d0, AuAny, AuOutW<7>), {0x801d50, (void *)thyme_headed}, {0x804590, (void *)thyme_kinds}, {0x800a00, (void *)thyme_needs}, {0x801450, (void *)thyme_kind_of}, AU(801c90, AuAny, AuIn<1>), {0x802ce0, (void *)&thyme_to_file<0x802ce0>}, {0xbe4060, (void *)thyme_wrote}, {0x802e30, (void *)thyme_part}, AU(802bb0, AuAny, AuIn<1>), {0x7faa20, (void *)&re_struct_gone<0x7faa20>}}), {}, 10000},
        });
    }
#endif
