// Twenty-three functions: a gull, bars of colours, lines, icons and models lit, a counter, mounts, animals seen, guests who enter, watch, are made whole and buy, menders, nests, choices, what scenery costs,
// plants watered, litter, icons put, inspections, squares that are open, curves, steps (forever/src/rewrite/repeats_zzzzzzd.cpp).
#if EQUIV_PART == 1
template <U AT> static void __thiscall woodruff_square(U *rows, const U *a, const U *b) { for (U k = 0; k < 3; k++) dev_note(AT, a[k]), dev_note(AT, b[k]); for (U k = 0; k < 11; k++) if (k % 4 != 3) ((float *)rows)[k] = rpx_float(); }
static void __thiscall woodruff_turn(U *rows, U by) { dev_note(0xbedf70, by); for (U k = 0; k < 11; k++) if (k % 4 != 3) dev_note(0xbedf70, rows[k]), ((float *)rows)[k] = rpx_float(); }
template <U AT, U MANY, class... A> static float *__thiscall woodruff_point(U self, float *to, A... a) { h6_note<AT>(self, a...); for (U k = 0; k < MANY; k++) to[k] = rpx_float(); return to; }
static U *__thiscall woodruff_refers(U *ref, U object) { return feels_of(ref, object), ref[5] = object, ref[6] = 1, ref; }   // (and what it is to)
template <U AT> static void woodruff_class(Rng &r, U object, U table, std::vector<std::pair<U, void *>> more, U which) { tarn_class<AT>(r, object, swift_table(table), more, which, 0), *arena<U>(AT + 0x18) = 7; }
static void woodruff_known(U at, U object) { *arena<U>(at + 4) = ic_p(0x1c080), *arena<U>(at + 0x14) = object ? ic_p(object) : 0, apt_set<uint8_t>(at + 0x18, 1); }
static U __thiscall woodruff_land(U *self, U a, U b, U c) { return h6_note<0x8d63a0>((U)(uintptr_t)self, a, b, c), rpv_global(0x1311650) = (U)(uintptr_t)self, self[0x54 / 4] = ic_p(0x14c00), dev_next(); }
static void woodruff_lands(Rng &r) { rpv_global(0x1311650) = aspen_or_none(r, 0x14b00), *arena<U>(0x14b54) = ic_p(0x14c00); }
static U __thiscall woodruff_where(U self, U x, U z, uint8_t *a, uint8_t *b) { return h6_note<0x8bcc90>(self, x, z), *a = (uint8_t)(dev_next() % 6), *b = (uint8_t)(dev_next() % 6), dev_next(); }
struct WoodruffSome { typedef float T; static float out(U) { return dev_next() % 3 ? 0 : (float)((int)(dev_next() % 9) - 3); } };
static void woodruff_park(Rng &r) { rpv_global(0x1305dd8) = aspen_or_none(r, 0x15a00); for (U at : {0x15a00u, 0x15c00u}) *arena<U>(at + 0x114) = (U)r.range(0, 20), *arena<U>(at + 0x58) = (U)r.range(0, 9), *arena<U>(at + 0x68) = r.range(0, 1); }
static void woodruff_does(Rng &r, U state, int most) { ic_self(0x190) = r.range(0, 9) ? state : (U)r.range(0, 1) * 3, ic_self(0x194) = (U)r.range(0, most), ic_self(0xb8) = (U)r.range(0, 9), *arena<float>(IC_SELF + 0xbc) = tarragon_float(r, 9), *arena<float>(IC_SELF + 0x118) = tarragon_float(r, 3), *arena<float>(0x60) = tarragon_float(r, 1), au_floats(r, IC_SELF + 0x50, IC_SELF + 0x90, 9); }
#define WOODRUFF_SAYS {0xe0, (void *)borage_rider}
#define WOODRUFF_LAND {0x8d63a0, (void *)woodruff_land}, AU(8d41b0, AuAny, AuW, AuW, AuW)
#define WOODRUFF_ABOUT {0x40f6e0, (void *)feels_of}, {0x42e030, (void *)feels_empty}
// a gull, bars, lines
static void woodruff_gull(Rng &r) {
    static const U WINGS[] = {2, 8, 1};
    strewn_args(r, 1), *arena<float>(0x60) = tarragon_float(r, 1), nt_handles(), rpv_global(0x1306bf8) = 0, rpv_global(0x13426cc) = 1, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), woodruff_class<0x10e80>(r, 0x15400, 1, {AUV(0x1c, 7003321, AuAny, AuW, AuW), AUV(0x20, 7003322, BasilSo, AuW, AuW, AuW)}, 2);
    const U step = (U)r.range(0, 4);
    lovage_ref(IC_SELF + 0x120, 0x1c000, 0), *arena<U>(0x1c00c) = r.range(0, 5) ? ic_p(0x15000) : 0, tarragon_ref(r, IC_SELF + 0x100, 1, step == 1 && r.range(0, 5) == 0 ? 0 : 0x15400), au_floats(r, 0x15050, 0x1505c, 90), au_floats(r, IC_SELF + 0xa0, IC_SELF + 0xac, 9), ic_self(0x68) = r.range(0, 9) ? 0x201 : 0x200, ic_self(0x6c) = step, ic_self(0xc4) = WINGS[r.range(0, 2)], ic_self(0xd4) = (U)r.range(0, 6);
}
static U __thiscall woodruff_way(U *slot, const U *ref) { dev_note(0xa11790, ref[0]), dev_note(0xa11790, h6_at((void *)(uintptr_t)ref[1])), dev_note(0xa11790, ref[5]); return slot[5] = ic_p(0x15400), *(uint8_t *)&slot[6] = 1, dev_next(); }
static U __thiscall woodruff_picture(U self, const U *where, U picture, const U *colour, U how) { h6_note<0x6957f0>(self, picture, *colour, how); for (U k = 0; k < 4; k++) dev_note(0x6957f0, where[k]); return dev_next(); }
static void woodruff_bar(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x13ce508) = 0, rpv_global(0x13ce47c) = 1, rpv_global(0x13ce468) = 2, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), woodruff_class<0x10e80>(r, 0x15400, 1, {}, 6), tarragon_ref(r, IC_SELF + 0xf4, 0, r.range(0, 5) ? 0x15000 : 0), au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 90);
    ic_self(0x110) = ic_p(0x14000), *arena<U>(0x14008) = ic_p(0x14100), *arena<U>(0x1410c) = ic_p(0x14200), *arena<U>(0x14340) = ic_p(0x14400), *arena<float>(0x14348) = 1 + tarragon_float(r, 4), *arena<U>(0x1434c) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<U>(0x15400 + k * 0x80) = ic_p(swift_table(1)), *arena<float>(0x14400 + k * 0x20) = tarragon_float(r, 4), woodruff_known(0x14404 + k * 0x20, 0x15400 + (U)r.range(0, 3) * 0x80);
}
static void woodruff_lines(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x13ce570) = 0, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), ic_self(0x40) = ic_p(0x14000), ic_self(0x44) = (U)r.range(0, 3), apt_byte(r, IC_SELF + 0x60, 3), au_floats(r, 0x14400, 0x144c0, 90);
    for (U k = 0; k < 3; k++) *arena<U>(0x15000 + k * 0x100) = ic_p(swift_table(0)), *arena<U>(0x15040 + k * 0x100) = ic_p(0x14400 + k * 0x40), *arena<U>(0x15050 + k * 0x100) = (U)r.range(0, 4), tarragon_ref(r, 0x14000 + k * 0x1c, k, r.range(0, 4) ? 0x15000 + k * 0x100 : 0);
}
// an icon, a model
static U __thiscall woodruff_light(U self, U which, const U *light) { h6_note<7003323>(self, which); for (U k = 0; k < 31; k++) if (k != 14 && k != 15 && k != 19 && k != 23) dev_note(7003323, light[k]); return dev_next(); }
static void woodruff_device(U table) { rpv_global(0x13d0db8) = ic_p(0x14f00), rpq_table(0x14f00, swift_table(table), {AUV(0x38, 7003324, AuAny, AuW), AUV(0xb8, 7003325, AuAny, AuW, AuW, AuIn<16>), {0x88, (void *)woodruff_light}, AUV(0x8c, 7003326, AuAny, AuW, AuW, AuW)}); }
static void woodruff_icon(Rng &r) {
    static const U KINDS[] = {0, 3, 4, 1};
    strewn_args(r, 1), woodruff_device(0), arena<U>(0x60)[0] = ic_p(0x14100), *arena<U>(0x14100) = r.range(0, 9) ? ic_p(0x14200) : 0, *arena<U>(0x14218) = ic_p(0x14300), *arena<U>(0x14300) = ic_p(0x14400), *arena<U>(0x14400) = KINDS[r.range(0, 3)], *arena<U>(0x14104) = ic_p(0x14500), au_floats(r, IC_SELF + 0x1a0, IC_SELF + 0x1ac, 9), rpv_global(0x10ffa14) = r.next(), rpv_global(0x10ff9c4) = r.next();
}
static U __thiscall woodruff_together(U self, const U *how) { return h6_note<0xbc0d10>(self, how[0], how[2] - how[1]), dev_next(); }
static U __cdecl woodruff_lists() { return dev_note(0xbc0e70, 1), rpv_global(0x13d0944) = ic_p(0x14100), dev_next(); }
static U __thiscall woodruff_size(U self, U how) { static const U SIZES[] = {0, 0x100, 0x4000, 0x4001, 0x5000}; return h6_note<0xbc0cf0>(self, how), SIZES[dev_next() % 5]; }
static void woodruff_model(Rng &r) { strewn_args(r, 0), woodruff_device(0), ic_self(0x124) = r.range(0, 9) ? ic_p(0x14000) : 0, rpv_global(0x1106c84) = aspen_id(r), rpv_global(0x13d0944) = r.range(0, 1) ? ic_p(0x14200) : 0, au_floats(r, IC_SELF + 0x1d0, IC_SELF + 0x1dc, 9); }
template <U AT> static U *__fastcall woodruff_text(U *to) { return dev_note(AT, 1), *to = wordy_any(), to; }
static void woodruff_counter(Rng &r) { strewn_args(r, 0), ic_self(0xe8) = (U)r.range(-3, 9), ic_self(0xf8) = ic_p(0x14000), rpv_global(0x1342900) = r.next(), rpv_global(0x12f9570) = r.next(), rpv_global(0x12f93cc) = r.next(); }
// a mount
static void woodruff_mount(Rng &r) {
    static const U STATES[] = {0x30, 0x31, 0, 5, 7, 9, 0x44};
    strewn_args(r, 1), nt_handles(), rpv_global(0x12f5544) = 0, rpv_global(0x12f54e0) = 1, rpv_global(0x12f50d4) = 2, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), woodruff_class<0x10e80>(r, 0x15400, 1, {}, 2), woodruff_class<0x10f00>(r, 0x15800, 2, {}, 4);
    tarragon_ref(r, IC_SELF + 0x44, 0, 0x15000), tarragon_ref(r, 0x15360, 1, 0x15400), *arena<float>(0x60) = tarragon_float(r, 1), ic_self(0x29c) = ic_p(0x14100), au_floats(r, 0x14174, 0x14184, 4), *arena<float>(0x153a4) = tarragon_float(r, 9), *arena<float>(IC_SELF + 0x188) = tarragon_float(r, 2) - 1, *arena<float>(IC_SELF + 0x70) = tarragon_float(r, 9), *arena<float>(IC_SELF + 0x6c) = tarragon_float(r, 9);
    *arena<float>(0x14174) = tarragon_float(r, 9);
    ic_self(0x60) = STATES[r.range(0, 6)], ic_self(0xc0) = ic_p(0x14400), ic_self(0xc4) = (U)r.range(0, 3), ic_self(0x190) = (U)r.range(1, 5) << 16, ic_self(0x194) = (r.next() << 16) | (U)r.range(0, 4), au_floats(r, IC_SELF + 0x130, IC_SELF + 0x170, 9), au_floats(r, 0x14630, 0x1463c, 90);
    for (U k = 0; k < 3; k++) tarragon_ref(r, 0x14400 + k * 0x1c, 2, 0x15800);
}
// guests
static U __thiscall woodruff_seen(U self, const U *place, U reach, U *seeks) {
    h6_note<0xb75820>(self, reach, seeks[0], seeks[0x41], seeks[0x42], seeks[0x43], seeks[0x44]);
    for (U k = 0; k < 3; k++) dev_note(0xb75820, place[k]);
    return seeks[0x43] = dev_next() % 9 ? ic_p(0x14000) : 0, dev_next();
}
static U __thiscall woodruff_said(U self, U animal) { static const U SAID[] = {0, 0xfa, 0xfb, 0x20}; return h6_note<0x761b30>(self, animal), SAID[dev_next() % 4]; }
static void woodruff_animal(Rng &r) {
    strewn_args(r, 4), nt_handles(), rpv_global(0x1306c44) = 0, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), tarragon_ref(r, IC_SELF + 0x518, 0, 0x15000), rpq_table(IC_SELF, swift_table(1), {WOODRUFF_SAYS}), au_floats(r, IC_SELF + 0x50, IC_SELF + 0x90, 9), rpv_global(0x13ceee8) = r.next(), rpv_global(0x1106c54) = aspen_or_none(r, 0x14400);
    for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    *arena<U>(0x140dc) = (U)r.range(0, 25), apt_byte(r, 0x140fc, 1), apt_byte(r, 0x140fe, 1), *arena<float>(0x14130) = tarragon_float(r, 1), *arena<U>(0x141f0) = (U)r.range(0, 1200), *arena<float>(IC_SELF + 0x4b0) = tarragon_float(r, 3);
}
static void woodruff_entrance(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x130694c) = 6, woodruff_class<0x10f00>(r, 0x15800, 2, {}, 0x40), tarragon_ref(r, IC_SELF + 0x31c, 2, 0x15800), woodruff_does(r, 0xd, 5), woodruff_park(r), ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = aspen_or_none(r, 0x15000);
    rpq_table(IC_SELF, swift_table(1), {WOODRUFF_SAYS, AUV(0x13c, 7003327, AuAny, AuW)}), rpv_global(0x1306194) = aspen_or_none(r, 0x14000), ic_self(0x44c) = (U)r.range(0, 30), apt_set(IC_SELF + 0x120, (uint8_t)r.range(0, 3)), au_floats(r, 0x14600, 0x14640, 90);
    for (U at : {0x14000u, 0x14200u}) for (U k : {0x60u, 0x74u, 0x88u, 0x9cu, 0xb0u, 0x100u}) *arena<U>(at + k) = ic_p(0x14600), *arena<U>(at + k + 4) = (U)r.range(0, 15);
}
template <U AT, class... A> static U __thiscall woodruff_pose(U self, float *to, A... a) { h6_note<AT>(self, a...); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static void woodruff_show(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x130694c) = 6, rpv_global(0x12f0050) = 0, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), woodruff_class<0x10f00>(r, 0x15800, 2, {}, 0x40), tarragon_ref(r, IC_SELF + 0x31c, 2, 0x15800), woodruff_does(r, 0x200, 2), woodruff_park(r), ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = ic_self(0x194) != 1 && r.range(0, 5) == 0 ? 0 : ic_p(0x15000);
    rpq_table(IC_SELF, swift_table(1), {AUV(0x13c, 7003328, AuAny, AuW)}), ic_self(0x538) = ic_p(0x14000), ic_self(0x53c) = (U)r.range(0, 2), apt_byte(r, IC_SELF + 0x540, 0), *arena<U>(0x142a0) = ic_p(0x14300), *arena<U>(0x14330) = r.range(0, 1) ? r.next() : r.next() & ~0x18u, *arena<U>(0x14340) = (U)r.range(-1, 9), *arena<float>(IC_SELF + 0x40c) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0x41c) = tarragon_float(r, 1), rpv_global(0x10edbd8) = aspen_id(r);
    if (r.range(0, 3)) apt_set<uint8_t>(IC_SELF + 0x540, 0);
    for (U k = 0; k < 3; k++) lovage_ref(0x14000 + k * 0x20, 0x1c040, k);
}
static void woodruff_whole(Rng &r) {
    static const U STATES[] = {0x10, 0x10, 0x11, 0x15, 0xd, 0xe, 3};
    strewn_args(r, 0), nt_handles(), rpv_global(0x1306c44) = 0, rpv_global(0x1306920) = 1, rpv_global(0x13112f0) = 2, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), woodruff_class<0x10e80>(r, 0x15400, 1, {}, 2), woodruff_class<0x10f00>(r, 0x15800, 2, {}, 4), tarragon_ref(r, IC_SELF + 0x518, 2, r.range(0, 1) ? 0x15000 : 0);
    ic_self(0x4f0) = ic_p(0x1c000), *arena<U>(0x1c00c) = aspen_or_none(r, 0x15400), *arena<U>(0x154e4) = aspen_id(r), ic_self(0x1c0) = ic_p(0x1c040), *arena<U>(0x1c04c) = aspen_or_none(r, 0x15800), rpv_global(0x1341930) = aspen_or_none(r, 0x14000), *arena<float>(0x1405c) = tarragon_float(r, 90), *arena<float>(0x1415c) = tarragon_float(r, 90), rpv_global(0x1306cd0) = aspen_or_none(r, 0x14200);
    for (U k : {0x414u, 0x40cu, 0x41cu, 0x428u, 0x42cu, 0x430u, 0x43cu}) *arena<float>(IC_SELF + k) = r.range(0, 1) ? -1 : tarragon_float(r, 9);
    ic_self(0x190) = STATES[r.range(0, 6)], ic_self(0x194) = (U)r.range(0, 8), *arena<float>(IC_SELF + 0x4e8) = tarragon_float(r, 14) - 2, *arena<float>(IC_SELF + 0x438) = tarragon_float(r, 20), ic_self(0x440) = (U)r.range(-1, 3), apt_byte(r, IC_SELF + 0x444, 1), rpq_table(IC_SELF, swift_table(3), {AUV(0x150, 7003329, AuAny, AuW)});
    if (r.range(0, 1)) ic_self(0x580) = ~0u;
    if (r.range(0, 2) == 0) ic_self(0x2a8) = ~0u;
}
// a mender
static U __thiscall woodruff_body(U ride, U car) { return h6_note<0x531730>(ride, car), car & 1 ? ic_p(0x14300) : 0; }
static void woodruff_mender(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x12f51b4) = 0, rpv_global(0x12f4e84) = 1, woodruff_class<0x10e00>(r, 0x15000, 0, {AUV(0x13c, 7003330, BasilSo, AuW)}, 1), woodruff_class<0x10e80>(r, 0x15400, 1, {AUV(0x58, 7003331, AuAny, AuW)}, 2), tarragon_ref(r, IC_SELF + 0x2bc, 1, r.range(0, 5) ? 0x15400 : 0), au_floats(r, 0x15470, 0x154b0, 90), woodruff_does(r, 9, 3), ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 9) ? ic_p(0x15000) : 0;
    rpq_table(IC_SELF, swift_table(2), {AUV(0x134, 7003332, AuAny, AuW, AuW), AUV(0xf8, 7003333, AuAny, AuW)}), rpq_table(0x14340, swift_table(3), {AUV(0x24, 7003334, AuUpTo<4>, AuW)}), *arena<U>(0x14054) = ic_p(0x14100), *arena<float>(0x14114) = 1 + tarragon_float(r, 4), *arena<float>(0x14118) = 1 + tarragon_float(r, 4), au_floats(r, IC_SELF + 0x100, IC_SELF + 0x10c, 9);
    ic_self(0x198) = ic_p(0x14200), ic_self(0x1a0) = (r.next() << 16) | (U)r.range(0, 3), ic_self(0x270) = ic_p(0x14400), ic_self(0x274) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) *arena<U>(0x14404 + k * 0x1c) = ic_p(r.range(0, 2) ? 0x1c000 : 0x1c040);
}
// what is bought
static U __thiscall woodruff_wants(U self, U from, U stall, U sold, U *wants) {
    h6_note<0x75fa30>(self, from, stall, sold), *(uint8_t *)wants = (uint8_t)(dev_next() % 2), wants[1] = dev_next() % 2 ? dev_next() % 99 : 0, ((float *)wants)[2] = (float)((int)(dev_next() % 9) - 4) / 5, wants[3] = dev_next();
    return BasilMostly::out(0);
}
template <U AT> static U *__thiscall woodruff_worn(U self, U *to, U how) { return h6_note<AT>(self, how), *to = wordy_any(), to; }
static U __thiscall woodruff_wears(U self, U *one, U number, U *other, U also) { return h6_note<0x761610>(self, number, also), nb_note(0x761610, one), nb_note(0x761610, other), dev_next(); }
static void woodruff_buys(Rng &r) {
    strewn_args(r, 4), nt_handles(), rpv_global(0x130694c) = 6, woodruff_class<0x10f00>(r, 0x15800, 2, {}, 0x40), tarragon_ref(r, IC_SELF + 0x31c, 2, 0x15800), arena<U>(0x60)[1] = ic_p(0x14200), arena<U>(0x60)[2] = ic_p(0x14400), arena<U>(0x60)[3] = ic_p(0x14600), *arena<U>(0x1449c) = ic_p(0x14500), *arena<U>(0x147a0) = ic_p(0x14800), rpv_global(0x1341930) = aspen_or_none(r, 0x14000), rpv_global(0x10edbd8) = aspen_id(r);
    if (r.range(0, 1)) *arena<U>(0x14528) &= ~3u;
    rpq_table(IC_SELF, swift_table(0), {WOODRUFF_SAYS}), rpq_table(0x14340, swift_table(1), {AUV(0x3c, 7003335, BasilSo, AuW)}), *arena<float>(IC_SELF + 0x40c) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0x41c) = tarragon_float(r, 1);
}
// a nest
static U __fastcall woodruff_group(U group, U *number) { return h6_note<0xbaf790>(group), *number = dev_next(), ic_p(0x14d00); }
static U __thiscall woodruff_nested(U *slot, const U *ref) { dev_note(0xb2d370, ref[0]), dev_note(0xb2d370, h6_at((void *)(uintptr_t)ref[1])), dev_note(0xb2d370, ref[5]); return slot[5] = dev_next() % 5 ? ic_p(0x14e00) : 0, *(uint8_t *)&slot[6] = 1, dev_next(); }
static U __thiscall woodruff_its(U self, U number, U *x, U *z) { return h6_note<0xbad250>(self, number), *x = dev_next(), *z = dev_next(), dev_next(); }
static void woodruff_nest(Rng &r) {
    strewn_args(r, 1), nt_handles(), woodruff_lands(r), rpv_global(0x13d0680) = 0, arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14264) = (U)r.range(0, 5), *arena<U>(0x14268) = (U)r.range(0, 5), *arena<U>(0x1426c) = ic_p(0x14400), rpv_global(0x13d0038) = aspen_or_none(r, 0x14800), *arena<U>(0x14ae4) = ic_p(0x14a80), *arena<float>(0x14a90) = tarragon_float(r, 8) - 1, lovage_ref(IC_SELF + 0x94, 0x1c000, 0);
    rpq_table(0x14800, swift_table(0), {AUV(0, 7003336, BasilSo, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x14, 7003337, AuAny, AuW, AuIn<3>), AUV(0x18, 7003338, AuAny, AuW, AuIn<3>), AUV(0x1c, 7003339, AuAny, AuW, AuW)});
}
// choices
static U __thiscall woodruff_written(U writer, const U *where, U **words, const U *colour, U font, U a, U b, U c, U d, U e, U f) { h6_note<0x695220>(writer, font, a, b, c, d, e, f, *colour); for (U k = 0; k < 4; k++) dev_note(0x695220, where[k]); return nb_note(0x695220, *words), dev_next(); }
static void woodruff_choices(Rng &r) {
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), rpv_global(0x12f84c8) = aspen_or_none(r, 0x14200), rpv_global(0x12ff5ec) = r.next(), rpv_global(0x1301e2c) = r.next(), *arena<float>(IC_SELF + 0xf4) = tarragon_float(r, 4), ic_self(0xe8) = ic_p(0x14000), ic_self(0xec) = (U)r.range(0, 6), ic_self(0xf0) = (U)r.range(0, 5), ic_self(0x100) = (U)r.range(0, 4), ic_self(0x104) = (U)r.range(0, 3), ic_self(0x118) = (U)r.range(0, 1);
    for (U k = 0; k < 8; k++) *arena<U>(0x14000 + k * 4) = wordy_any();
}
// what scenery costs
static U __thiscall woodruff_cost(U self, U *name) { return h6_note<0xbb47d0>(self), nb_note(0xbb47d0, name), dev_next() % 900; }
static U __thiscall woodruff_there(U self, U x, U z, U *to_x, U *to_z) { return h6_note<0x828560>(self, x, z), *to_x = dev_next() % 6 - 1, *to_z = dev_next() % 6 - 1, dev_next(); }
static void woodruff_scenery(Rng &r) {
    strewn_args(r, 1), nt_handles(), woodruff_lands(r), rpv_global(0x1310f90) = 0, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), tarragon_ref(r, IC_SELF + 4, 0, r.range(0, 9) ? 0x15000 : 0), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), *arena<U>(0x146f4) = ic_p(0x14700), *arena<U>(0x14740) = r.range(0, 4) ? 0 : r.next(), *arena<U>(0x147cc) = (U)r.range(-1, 9), *arena<U>(0x150bc) = wordy_any(), *arena<U>(0x150cc) = ic_p(0x14800), *arena<U>(0x148c0) = (U)r.range(-1, 9);
    rpq_table(0x15040, swift_table(1), {AUV(0, 7003340, AuUpTo<900>, AuW)}), *arena<U>(0x14810) = (U)r.range(0, 3), *arena<U>(0x14814) = (U)r.range(0, 3), *arena<U>(0x14818) = ic_p(0x14900), ic_self(0x2c) = (U)r.range(-3, 9), apt_set(0x14c04, (uint8_t)r.range(1, 4)), apt_set(0x14c05, (uint8_t)r.range(1, 4)), *arena<U>(0x14c24) = ic_p(0x14d00);
    for (U k = 0; k < 9; k++) *arena<U>(0x14904 + k * 0x14) = (U)r.range(-2, 5);
    for (U k = 0; k < 16; k++) au_floats(r, 0x14d00 + k * 0x18, 0x14d10 + k * 0x18, 9);
}
// plants, litter
static U __fastcall woodruff_can(U **name) { return nb_note(0x754540, *name), dev_next(); }
static void woodruff_plants(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x13112c4) = 0, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), woodruff_does(r, 0x10, 7), ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 9) ? ic_p(0x15000) : 0, *arena<U>(0x15064) = r.range(0, 9) != 0, au_floats(r, 0x15070, 0x1507c, 90), au_floats(r, 0x14120, 0x1412c, 90), ic_self(0x51c) = comfrey_thing(r, 0x14200), rpq_table(IC_SELF, swift_table(1), {AUV(0xdc, 7003341, AuAny, AuW), AUV(0x13c, 7003342, AuAny, AuW)});
}
static U __thiscall woodruff_ground(U self, const U *place, float *high) { h6_note<0x71b370>(self); for (U k = 0; k < 3; k++) dev_note(0x71b370, place[k]); return *high = ((const float *)place)[1] + (float)((int)(dev_next() % 9) - 4) * 0.7f, dev_next() % 5 ? ic_p(0x14e00) : 0; }
static void woodruff_litter(Rng &r) {
    strewn_args(r, 0), nt_handles(), woodruff_lands(r), rpv_global(0x13063bc) = 0, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), tarragon_ref(r, IC_SELF + 0xd4, 0, r.range(0, 1) ? 0x15000 : 0), au_floats(r, IC_SELF + 0x50, IC_SELF + 0x90, 90), *arena<U>(0x14054) = ic_p(0x14100), rpv_global(0x130625c) = aspen_or_none(r, 0x14200), rpv_global(0x1306bb0) = aspen_or_none(r, 0x14300);
}
// icons put
static U *__thiscall woodruff_named(U *to, U **kind, U self, U names) { return nb_note(0x6a39d0, *kind), h6_note<0x6a39d0>(self, names), *to = wordy_any(), to; }
static U __thiscall woodruff_made(U room, U none, U **name) { return h6_note<0x6af7e0>(room, none), nb_note(0x6af7e0, *name), ic_p(0x14800); }
static U __thiscall woodruff_edges(U *to, U how, U a, U b, U c) { h6_note<0xbd1940>(how, a, b, c); for (U k = 0; k < 5; k++) to[k] = how + k; return dev_next(); }
static void woodruff_put(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), arena<U>(0x60)[1] = ic_p(0x14200), au_floats(r, 0x14200, 0x14208, 90), *arena<U>(0x14100) = ic_p(0x14300), *arena<U>(0x1439c) = ic_p(0x14400), *arena<float>(0x14080) = tarragon_float(r, 90), ic_self(0x128) = ic_p(0x14500), au_floats(r, 0x1458c, 0x14594, 90), au_floats(r, IC_SELF + 0x8c, IC_SELF + 0x94, 90), sweetflag_window(r, 0x14800);
    ic_self(0x11c) = ic_p(0x14600), *arena<U>(0x147cc) = ic_p(0x14700), *arena<U>(0x14704) = 3, ic_self(0x134) = (U)r.range(0, 2), *arena<U>(0x14708) = ic_p(0x14a00), rpv_global(0x13428a4) = r.next(), rpv_global(0x12f83f0) = r.next();
    for (U k = 0; k < 3; k++) *arena<U>(0x14a00 + k * 8) = ic_p(0x14b00 + k * 0x20);
}
// an inspection
template <U AT> static U __thiscall woodruff_told(U self, const U *ref, U how) { return h6_note<AT>(self, how), dev_note(AT, h6_at((void *)(uintptr_t)ref[1])), dev_next(); }
static void woodruff_inspects(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x130a8a0) = 0, rpv_global(0x13064a0) = 1, woodruff_class<0x10e00>(r, 0x15000, 0, {AUV(0x30, 7003343, AuFloat, AuW), AUV(0x34, 7003344, AuFloat, AuW)}, (U)r.range(0, 1) * 2 | 1), woodruff_does(r, 0xe, 3), ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = ic_self(0x190) != 0xe && r.range(0, 1) ? 0 : ic_p(0x15000), au_floats(r, 0x15080, 0x1508c, 9);
    if (r.range(0, 1)) *arena<U>(0x1552c) = ~0u;
    *arena<float>(IC_SELF + 0x528) = tarragon_float(r, 2), rpq_table(0x14000, swift_table(1), {AUV(0x68, 7003345, AuMaybe<0x14100>, AuW, AuW)}), rpq_table(IC_SELF, swift_table(2), {WOODRUFF_SAYS, AUV(0xdc, 7003346, AuAny, AuW), AUV(0x13c, 7003347, AuAny, AuW)});
}
// a square that is open
static U __thiscall woodruff_heights(U self, U x, U z, float *low, float *high) { return h6_note<0x8bcf80>(self, x, z), *low = (float)(dev_next() % 90) / 9, *high = *low + (float)(dev_next() % 50) / 9, dev_next(); }
static U __thiscall woodruff_standing(U *self, U rays, U *its, const U *how, const U *kinds) { h6_note<0x488290>(rays, (U)(its - self), how[0], how[1], kinds[0], kinds[1]); return self[0] = 1, self[0x10a] = ~0u, dev_next(); }
static U __thiscall woodruff_looked(U self, const U *from, const U *to, U *its) { h6_note<0x48c5d0>(self, its[0], its[0x10a] & 0xff, its[0x10b], its[0x10c]); for (U k = 0; k < 3; k++) dev_note(0x48c5d0, from[k]), dev_note(0x48c5d0, to[k]); return *(uint8_t *)&its[0x10a] = dev_next() % 4 == 0, dev_next(); }
static void woodruff_open(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(-3, 90), arena<U>(0x60)[1] = (U)r.range(-3, 90), woodruff_lands(r), au_floats(r, 0x14c0c, 0x14c1c, 9), rpv_global(0x12f4634) = aspen_or_none(r, 0x14200), rpv_global(0x133a270) = aspen_or_none(r, 0x14300); }
// curves, steps
static void woodruff_curves(Rng &r) {
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), ic_self(0x104) = r.range(0, 9) ? ic_p(0x14000) : 0, ic_self(0x108) = ic_p(0x14100), ic_self(0x10c) = ic_p(0x14200), ic_self(0x110) = ic_p(0x14300), apt_byte(r, IC_SELF + 0x114, 1), *arena<U>(0x14000) = ic_p(0x14400), *arena<U>(0x14004) = (U)r.range(0, 3), au_floats(r, 0x14400, 0x14410, 1);
    for (U k = 0; k < 5; k++) rpv_global(0x12f8230 + k * 4) = 0;
}
static U __fastcall woodruff_next(U one) { return h6_note<0x4bf970>(one), dev_next() % 3 == 0 ? ic_p(0x15000 + dev_next() % 2 * 0x800) : 0; }
static void woodruff_steps(Rng &r) {
    strewn_args(r, 0), rpv_global(0x12f5544) = 0, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), woodruff_class<0x10e80>(r, 0x15800, 1, {}, 0), rpv_global(0x12f4e4c) = ic_p(0x14000), *arena<U>(0x14064) = ic_p(0x14100), *arena<U>(0x14100) = r.range(0, 5) ? ic_p(0x14110) : 0, *arena<U>(0x14108) = ic_p(0x15000), *arena<U>(0x156b0) = (U)r.range(0, 2), *arena<U>(0x144c4) = (U)r.range(0, 2), *arena<U>(0x14c20) = aspen_or_none(r, 0x14600);
    rpq_table(0x14600, swift_table(2), {{8, (void *)&woodruff_pose<7003348, U>}, AUV(0xc, 7003349, AuUpTo<3>, AuW, AuW)}), au_floats(r, IC_SELF + 0x140, IC_SELF + 0x160, 90);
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
            {0xa19310, woodruff_gull, given, {all_there, AU(a181b0, AuFirst, AuW, AuW, AuW, AuW), AU(a17520, AuAny, AuW, AuIn<3>, AuW, AuW, AuW, AuW), AU(a103f0, AuAny, AuW), {0xa10390, (void *)woodruff_refers}, {0xa11790, (void *)woodruff_way}, {0x40f730, (void *)nt_plain_gone}, {0xbed6e0, (void *)&woodruff_square<0xbed6e0>}}, {0x1306bf8, 0x13426cc}, 40000},
            {0xad6ac0, woodruff_bar, nothing, {AUC(402f70, AuAt<0x14d00>), AU(accd60, AuAt<0x14300>, AuW), AU(6950b0, AuAny, AuW, AuIn<4>, AuW, AuW, AuW, AuIn<4>), {0x6957f0, (void *)woodruff_picture}, AU(6ad0b0, AuAny, AuW, AuW), AU(6ace50, AuAny, AuW)}, {0x13ce508, 0x13ce47c, 0x13ce468}, 40000},
            {0xae1850, woodruff_lines, answers, {{0xae0890, (void *)&woodruff_point<0xae0890, 4>}}, {0x13ce570}, 40000},
            {0x484f60, woodruff_icon, given, {{0xbedf70, (void *)woodruff_turn}, AUC(cec500, AuAt<0x14600>), AU(cec560, AuAt<0x14700>, AuW, AuW, AuW, AuW), AU(cf0740, AuAny, AuW, AuIn<16>, AuW, AuW, AuW, AuW), AU(40c300, AuAny, AuW, AuW), AU(40c380, AuAt<0x14800>, AuW, AuW), AUF(ccc720, AuAny, AuW, AuW, AuW, AuW, AuW), AU(409830, AuAny, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuIn<3>, AuIn<4>), AUC(425920, AuAt<0x14900>), AU(9fcaf0, AuAny, AuW)}, {0x13d0db8, 0x10ffa14, 0x10ff9c4}, 20000},
            {0xb42410, woodruff_model, nothing, {{0xbedf70, (void *)woodruff_turn}, AU(b83510, AuAny, AuW), {0xbc0e70, (void *)woodruff_lists}, {0xbc0cf0, (void *)woodruff_size}, {0xbc0d10, (void *)woodruff_together}, AU(b82a30, AuAny, AuW, AuW, AuW, AuW, AuW), AU(bc2070, AuAny, AuW), AUC(425920, AuAt<0x14900>), AU(9fcaf0, AuAny, AuW)}, {0x13d0db8, 0x1106c84, 0x13d0944}, 20000},
            {0xa4b1a0, woodruff_counter, nothing, wordy_texts({{0xa452e0, (void *)&woodruff_point<0xa452e0, 2>}, {0xbe7450, (void *)sweetflag_copied}, {0x453630, (void *)&woodruff_text<0x453630>}, {0xbce970, (void *)quick_same}, AUC(4533c0, BasilSo), AU(bd14e0, AuAny, AuW, AuW), AU(6b0990, AuAny, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(6ad0b0, AuAny, AuW, AuW)}), {0x1342900, 0x12f9570, 0x12f93cc}, 20000},
            {0x576270, woodruff_mount, given, {AUC(40a090, AuAt<0x14000>), known, AU(561240, AuAny, AuW, AuW), AU(50b310, AuAt<0x14600>, AuW, AuX), AU(560720, BasilSo, AuW, AuIn<3>, AuIn<3>, AuW), AU(56b040, AuAny, AuW, AuW), AU(563e20, AuMaybe<0x14700>, AuW, AuW), AU(526c40, AuAny, AuW, AuW, AuIn<3>, AuIn<3>, AuW, AuW, AuW), AU(573c00, AuAny, AuW, AuW), AU(573e60, AuAny, AuW, AuW), AU(573ef0, AuAny, AuW, AuW, AuW, AuIn<3>), AU(564270, AuAny, AuW, AuW)}, {0x12f5544, 0x12f54e0, 0x12f50d4}, 40000},
            {0x76a450, woodruff_animal, answers_four, {{0xb75820, (void *)woodruff_seen}, {0x761b30, (void *)woodruff_said}, WOODRUFF_ABOUT, AUC(444090, AuAt<0x14500>), AU(b35450, AuFloat, AuW), {0x475180, (void *)rpu_chance}, AU(759690, AuAny, AuW, AuW, AuW), AU(b3e440, AuAny, AuW, AuW), AU(b449d0, AuAny, AuW), AU(7a3970, AuAny, AuW, AuW), AU(758b10, AuAt<0x14700>, AuW), AU(773330, AuAny, AuW, AuW)}, {0x1306c44, 0x13ceee8, 0x1106c54}, 40000},
            {0x75b160, woodruff_entrance, given, {AU(40a140, AuMaybe<0x14e00>, AuW), AU(786ad0, AuMaybe<0x14e40>, AuW, AuW, AuW), AU(7089e0, AuMaybe<0x14e80>, AuW), {0x726930, (void *)&woodruff_point<0x726930, 3>}, AU(7c9e60, BasilMostly, AuW, AuIn<3>), AU(7c3100, AuAny, AuW), AU(7c4970, AuUpTo<3>, AuW, AuW), AUC(708520, AuAt<0x14200>), AU(784840, BasilSo, AuW, AuW), AU(784970, AuAny, AuW, AuW), AUC(6c1da0, AuAt<0x15c00>), {0x475180, (void *)rpu_chance}, WOODRUFF_ABOUT, AU(6bce00, AuAny, AuW, AuW, AuW, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(758b10, AuAt<0x14700>, AuW), AU(774dc0, BasilSo, AuW), AU(772b50, AuMaybe<IC_SELF>, AuW), AU(774e40, BasilMostly, AuW), AU(774ec0, AuAny, AuW), AU(77dec0, BasilSo, AuW), AU(783450, AuAny, AuW)}, {0x130694c, 0x1306194, 0x1305dd8}, 40000},
            {0x76b260, woodruff_show, given, {handle, let_go, unlinked, AU(46c7a0, AuAny, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(7c3100, AuAny, AuW), {0x46c7c0, (void *)&woodruff_pose<0x46c7c0, U>}, AU(7c2f40, BasilSo, AuW, AuIn<3>, AuIn<3>, AuW), AU(7c2f90, AuAny, AuW), AU(759c10, BasilSo, AuW, AuW), AU(76ad90, AuAny, AuW, AuW), {0x475180, (void *)rpu_chance}, AU(46c1c0, AuUpTo<4>, AuW), AU(46d850, AuMaybe<0x14200>, AuW), AUC(6c1da0, AuAt<0x15c00>), AU(7861d0, BasilMostly, AuW, AuW, AuW, AuW, AuW), AU(6bce00, AuAny, AuW, AuW, AuW, AuW, AuW), AU(783e40, AuAny, AuW, AuW, AuW)}, {0x130694c, 0x12f0050, 0x1305dd8, 0x10edbd8}, 40000},
            {0x762a10, woodruff_whole, nothing, {all_there, known, handle, AU(7a3b00, AuFirst, AuW, AuW, AuW, AuW), {0x75ab70, (void *)&auc_assigned<0x75ab70>}, {0x40f730, (void *)nt_plain_gone}, AUC(9ead70, AuAt<0x14100>), {0x475180, (void *)rpu_chance}, AU(7cd220, AuAny, AuW, AuW, AuW), AU(7cd9b0, AuAny, AuW), AU(7594e0, AuAny, AuW), AU(759570, AuAny, AuW), AU(7595f0, AuAny, AuW), AUC(4751e0, AuAny), AU(758500, AuAny, AuW), AU(8b6e60, AuAny, AuW), AU(758b10, AuAt<0x14700>, AuW), AU(7731c0, BasilSo, AuW, AuW), AU(772f40, BasilSo, AuW, AuW), AU(77fa10, AuAny, AuW), {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, AU(7b6790, AuAny, AuW, AuW), AU(7cadd0, AuAny, AuW)}, {0x1306c44, 0x1306920, 0x13112f0, 0x1341930, 0x1306cd0}, 40000},
            {0x7de4d0, woodruff_mender, given, {AU(7cd220, AuAny, AuW, AuW, AuW), AUC(40a090, AuAt<0x14000>), known, AU(7e5110, AuAny, AuW, AuW), {0x531730, (void *)woodruff_body}, AU(7c3100, AuAny, AuW), AU(7c2ac0, BasilSo, AuW, AuW, AuW), AU(7c2f90, AuAny, AuW), AU(7dc830, AuAny, AuW, AuW), AU(7dc790, AuAny, AuW, AuW), AUC(40a010, AuAny), AU(7c22e0, AuFloat, AuIn<3>, AuW), AU(4712b0, AuMaybe<0x14700>, AuW), AU(759690, AuAny, AuW, AuW, AuW)}, {0x12f51b4, 0x12f4e84}, 40000},
            {0x769780, woodruff_buys, says_four, wordy_texts({handle, WOODRUFF_ABOUT, {0x75fa30, (void *)woodruff_wants}, AU(a32200, WoodruffSome, AuW), AU(a32320, WoodruffSome, AuW), AU(7861d0, BasilMostly, AuW, AuW, AuW, AuB, AuW), AU(a33800, AuAt<0x14700>, AuW, AuW), {0x75a6a0, (void *)&woodruff_worn<0x75a6a0>}, {0x75a5d0, (void *)&woodruff_worn<0x75a5d0>}, {0x761610, (void *)woodruff_wears}, AU(783e40, AuAny, AuW, AuW, AuW), AU(784970, AuAny, AuW, AuW), AU(a301b0, AuUpTo<100>, AuW), AU(758590, AuAny, AuW, AuW, AuW), {0x475180, (void *)rpu_chance}, AUC(9ead70, AuAt<0x14100>), AU(a339e0, AuUpTo<50>, AuW, AuW), AU(4bf110, AuAny, AuW, AuW)}), {0x130694c, 0x1341930, 0x10edbd8}, 40000},
            {0xb2de20, woodruff_nest, given, {all_there, known, handle, WOODRUFF_LAND, AUC(491140, AuAt<0x14200>), AUC(b79110, AuAt<0x14800>), AU(b448b0, AuAt<0x14900>, AuW), {0x8bcc90, (void *)woodruff_where}, {0xbaf790, (void *)woodruff_group}, {0xb2d370, (void *)woodruff_nested}, {0x40f730, (void *)nt_plain_gone}, {0xbad250, (void *)woodruff_its}, {0x8c0100, (void *)&woodruff_point<0x8c0100, 3, U, U, U>}, {0xb354d0, (void *)&woodruff_point<0xb354d0, 3>}, AU(b44910, AuAt<0x14a00>, AuW), AU(bad230, AuAny, AuW, AuW)}, {0x1311650, 0x13d0680, 0x13d0038}, 40000},
            {0x68e3c0, woodruff_choices, nothing, wordy_texts({all_there, AU(6ad0b0, AuAny, AuW, AuW), AU(6ace50, AuAny, AuW), {0x699ea0, (void *)&rpv_new<0x699ea0, 0x12f84c8, 0x38>}, AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), {0x695220, (void *)woodruff_written}, AU(695e80, AuAt<0x14800>, AuW, AuIn<4>, AuW, AuIn<1>), {0xcd23d0, (void *)&re_number<0xcd23d0>}, {0x403be0, (void *)sweetflag_joined_letters}, {0x403bb0, (void *)sweetflag_joined}}), {0x12f84c8, 0x12ff5ec, 0x1301e2c}, 20000},
            {0x849f70, woodruff_scenery, answers_of, wordy_texts({all_there, known, WOODRUFF_LAND, {0xbb47d0, (void *)woodruff_cost}, {0x828560, (void *)woodruff_there}}), {0x1311650, 0x1310f90}, 40000},
            {0x798be0, woodruff_plants, given, wordy_texts({AU(7c9e60, BasilMostly, AuW, AuIn<3>), AU(7c4970, AuUpTo<3>, AuW, AuW), AU(7c6280, BasilSo, AuW, AuIn<3>, AuW, AuW), AU(7c2970, BasilSo, AuW, AuIn<3>, AuW, AuW), {0x754540, (void *)woodruff_can}, AU(7975c0, AuAny, AuW, AuW), AU(833850, AuAt<0x14000>, AuW), AU(8b4500, BasilSo, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW)}), {0x13112c4}, 40000},
            {0x79d920, woodruff_litter, nothing, {all_there, known, WOODRUFF_LAND, AU(cdee80, AuAny, AuW, AuW), AU(79d4f0, AuMaybe<0x14000>, AuW), AU(86d3a0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(869400, AuAny, AuW, AuIn<16>), AU(861050, AuAny, AuW, AuW), AU(86df00, AuFirst, AuW, AuW, AuW, AuW), {0x8bcc90, (void *)woodruff_where}, {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, {0x71b370, (void *)woodruff_ground}, {0x7623a0, (void *)woodruff_refers}, {0x75ae10, (void *)&auc_assigned<0x75ae10>}, {0x40f730, (void *)nt_plain_gone}, AU(79ae90, AuFirst, AuW, AuW, AuW, AuW), AU(79c2e0, AuAny, AuW), AU(79b340, AuFirst, AuW, AuW)}, {0x1311650, 0x13063bc, 0x130625c, 0x1306bb0}, 40000},
            {0xa36c90, woodruff_put, given_two, wordy_texts({all_there, AU(6b1670, AuAny, AuW), {0x6a39d0, (void *)woodruff_named}, {0x6af7e0, (void *)woodruff_made}, AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6b01e0, AuAny, AuW, AuW, AuW), {0xbd1940, (void *)woodruff_edges}, {0x6ad560, (void *)&woodruff_point<0x6ad560, 2>}, AU(683060, AuAny, AuW, AuW, AuW, AuW, AuIn<2>, AuW, AuIn<5>, AuIn<5>)}), {0x13428a4, 0x12f83f0}, 20000},
            {0x7aa230, woodruff_inspects, given, {AU(baf4d0, AuMaybe<0x14000>, AuW), AU(baf570, AuMaybe<0x14000>, AuW), {0x726930, (void *)&woodruff_point<0x726930, 3>}, AU(7c9e60, BasilSo, AuW, AuIn<3>), AU(7c3100, AuAny, AuW), AU(7c4970, AuUpTo<4>, AuW, AuW), AU(7c6280, AuAny, AuW, AuIn<3>, AuW, AuW), WOODRUFF_ABOUT, {0x40f730, (void *)nt_plain_gone}, {0x7a8f90, (void *)&woodruff_told<0x7a8f90>}, AU(7a6c70, AuAny, AuW)}, {0x130a8a0, 0x13064a0}, 40000},
            {0x492350, woodruff_open, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]) & 0xff; }, {all_there, known, WOODRUFF_LAND, {0x8bcf80, (void *)woodruff_heights}, {0x488290, (void *)woodruff_standing}, AU(48a400, AuFirst, AuW), {0x48c5d0, (void *)woodruff_looked}, {0x947720, (void *)&rpv_new<0x947720, 0x133a270, 0x178, U, U, U>}, AU(93da00, BasilSo, AuW, AuW, AuW, AuX, AuX), AU(4882d0, AuAny, AuX)}, {0x1311650, 0x12f4634, 0x133a270}, 40000},
            {0x67d550, woodruff_curves, nothing, {AUC(402f70, AuAt<0x14d00>), AU(67cdd0, AuFloat, AuW, AuW), AU(694fb0, AuAny, AuW, AuIn<4>, AuIn<4>), AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), AU(6ace50, AuAny, AuW)}, {0x12f8230, 0x12f8234, 0x12f8238, 0x12f823c, 0x12f8240}, 20000},
            {0x57b560, woodruff_steps, nothing, wordy_texts({AU(5a7300, AuMaybe<0x14400>, AuW, AuW), AU(561240, AuMaybe<0x14800>, AuW, AuW), {0x510910, (void *)&sweetflag_texted<0x510910>}, AUC(481560, AuAt<0x14a00>), AU(481620, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW), {0x4bf970, (void *)woodruff_next}}), {0x12f5544, 0x12f4e4c}, 20000},
        });
    }
#endif
