// Thirty-four functions: a mix, water, a slide's end, animals named, the nearest in a yard, a camera, colours, trains, a camera on a ride, shadows, climbers, people dried, dialogs, notices, riders let off,
// money, tours, bars, toggles, units, land brushed, thieves, trees, buttons, tables, splashes, bones, gulls, meshes (forever/src/rewrite/repeats_zzzzzza.cpp).
#if EQUIV_PART == 1
struct SweetflagChance { typedef float T; static float out(U) { return (float)(dev_next() % 1000) / 1000; } };
template <U MOST> struct SweetflagUpTo { typedef float T; static float out(U) { return (float)(dev_next() % 1000) / 1000 * MOST; } };
template <U AT> static U __thiscall sweetflag_worded(U self, U **words) { return h6_note<AT>(self), nb_note(AT, *words), dev_next(); }
template <U AT> static U *__thiscall sweetflag_texted(U self, U *to) { return h6_note<AT>(self), *to = wordy_any(), to; }
template <U AT> static U __thiscall sweetflag_lettered(U self, const char *words) { return h6_note<AT>(self), borage_note(AT, words), dev_next(); }
static U __thiscall sweetflag_picture(U self, const U *where, U picture, const U *colour, U how) { h6_note<0x6957f0>(self, picture, colour ? *colour : 1, how); for (U k = 0; k < 4; k++) dev_note(0x6957f0, where[k]); return dev_next(); }
static U *__thiscall sweetflag_named(U *to, const char *name, U where, U how) { return borage_note(0x41cb90, name), h6_note<0x41cb90>(where, how), to[2] = ic_p(0x14000 + (U)strlen(name) % 3 * 0x40), to; }
static void __thiscall sweetflag_turned(U *rows, U by) { h6_note<0xbeddc0>(by, rows[12]); for (U k = 0; k < 11; k++) if (k % 4 != 3) dev_note(0xbeddc0, rows[k]), ((float *)rows)[k] = rpx_float(); }
static void __thiscall sweetflag_squared(U *rows, const U *a, const U *b) { for (U k = 0; k < 3; k++) dev_note(0xbedac0, a[k]), dev_note(0xbedac0, b[k]), dev_note(0xbedac0, rows[k * 4 + 3]); for (U k = 0; k < 11; k++) if (k % 4 != 3) ((float *)rows)[k] = rpx_float(); }
template <U AT> static U __thiscall sweetflag_box(U self, const U *where) { h6_note<AT>(self); for (U k = 0; k < 4; k++) dev_note(AT, where[k]); return dev_next(); }
static U *__thiscall sweetflag_copied(U *to, const U *from) { for (U k = 0; k < 4; k++) dev_note(0xbe7450, from[k]), to[k] = from[k]; return to; }
static void sweetflag_kind(Rng &r, U id, U object, U always = 1) { rpv_global(id) = 0, tarn_class<0x10e00>(r, object, swift_table(0), {}, always, 0); if (always) *arena<U>(0x10e18) = 7; }
static void sweetflag_window(Rng &r, U at) { *arena<float>(at + 0x7c) = tarragon_float(r, 50), *arena<float>(at + 0x80) = tarragon_float(r, 50), *arena<float>(at + 0x84) = tarragon_float(r, 250), *arena<float>(at + 0x88) = tarragon_float(r, 250); }
// the mix, water, a slide's end
static void sweetflag_mix(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1341354) = 0, rpv_global(0x13ce600) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), tarragon_ref(r, IC_SELF + 0x5c, 0, 0x15000), ic_self(0x4c) = ic_p(0x14000), ic_self(0x50) = (U)r.range(-1, 6);
    for (U k = 0; k < 6; k++) tarragon_ref(r, 0x14000 + k * 0x1c, k % 3, 0x15000 + r.range(0, 2) * 0x200), *arena<U>(0x14014 + k * 0x1c) = ic_p(0x15000 + r.range(0, 2) * 0x200), apt_set(0x14018 + k * 0x1c, (uint8_t)1);
    for (U k = 1; k < 3; k++) *arena<U>(0x15000 + k * 0x200) = ic_p(swift_table(0));
}
static void sweetflag_water(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<float>(0x14004) = tarragon_float(r, 9), *arena<float>(IC_SELF + 0x1d4) = tarragon_float(r, 9), *arena<float>(IC_SELF + 0x1d8) = r.range(0, 1) ? 1 : tarragon_float(r, 2), *(float *)(uintptr_t)0x1106d08 = 0.5f;
    sweetflag_kind(r, 0x13ce3d8, 0x15000), tarragon_ref(r, IC_SELF + 0x198, 0, r.range(0, 9) ? 0x15000 : 0), ic_self(0x1b4) = aspen_or_none(r, 0x14200), ic_self(0x1bc) = (U)r.range(-3, 9), rpv_global(0x13cdfe4) = r.next(), *arena<U>(0x14224) = (U)r.range(-2, 3);
}
static void __thiscall sweetflag_where(U self, float *to) { h6_note<0x843c30>(self), dev_note(0x843c30, ((U *)to)[3]); for (U k = 0; k < 3; k++) to[k] = rpx_float(); }
static void sweetflag_slide(Rng &r) { strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), sweetflag_kind(r, 0x13ce3bc, 0x15000), tarragon_ref(r, IC_SELF + 4, 0, 0x15000), *arena<U>(0x15124) = (U)r.range(-9, 9), *arena<U>(0x15138) = (U)r.range(-9, 9), apt_byte(r, IC_SELF + 0x20, 9), apt_set(IC_SELF + 0x21, (uint8_t)r.range(0, 10)); }
// animals named
static U *__thiscall sweetflag_joined(U **one, U *to, U **other) { return nb_note(0x403bb0, *one), nb_note(0x403bb0, *other), *to = wordy_any(), to; }
static U *__thiscall sweetflag_joined_letters(U **one, U *to, const char *other) { return nb_note(0x403be0, *one), borage_note(0x403be0, other), *to = wordy_any(), to; }
static float *__thiscall sweetflag_head(U self, float *to) { h6_note<0xb354d0>(self); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return to; }
static U __thiscall sweetflag_noted(U self, const U *where, U *words, U who, U how) { h6_note<0x7516e0>(self, who, how), nb_note(0x7516e0, words), words[0]--; for (U k = 0; k < 4; k++) dev_note(0x7516e0, where[k]); return dev_next(); }
static void sweetflag_animal(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x13d0168) = 0, rpv_global(0x13ce968) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7, tarn_class<0x10f00>(r, IC_SELF, swift_table(1), {}, r.range(0, 5) ? 1 : 0, 0), tarragon_ref(r, IC_SELF + 0x5c, 0, 0x15000);
    rpq_table(IC_SELF + 0xb8, swift_table(2), {{0, (void *)&sweetflag_texted<7003266>}}), rpv_global(0x13ceee8) = ic_p(0x14000), rpv_global(0x1103b9c) = aspen_id(r), rpv_global(0x13064e8) = aspen_or_none(r, 0x14100), au_floats(r, 0x15080, 0x15090, 90);
}
static U __thiscall sweetflag_square(U self, U x, U z, uint8_t *a, uint8_t *b) { return h6_note<0x8bcc90>(self, x, z), *a = (uint8_t)(dev_next() % 4), *b = (uint8_t)(dev_next() % 4), dev_next(); }
static void sweetflag_yard(Rng &r) {
    strewn_args(r, 2), nt_handles(), sweetflag_kind(r, 0x13ce714, 0x15000), arena<U>(0x60)[0] = ic_p(0x14200), arena<U>(0x60)[1] = (U)r.range(-1, 1), au_floats(r, 0x14200, 0x1420c, 9), ic_self(0xb0) = ic_p(0x14000), ic_self(0xb4) = (U)r.range(-1, 5), *arena<U>(AU_A + 0x54) = r.next(), *arena<U>(AU_A + 0x2c) = r.next(), *arena<U>(0x14364) = (U)r.range(2, 4), *arena<U>(0x14368) = (U)r.range(2, 4), *arena<U>(0x1436c) = ic_p(0x14400);
    for (U k = 0; k < 16; k++) *arena<U>(0x14400 + k * 0x18) = (U)r.range(-1, 1);
    for (U k = 0; k < 5; k++) tarragon_ref(r, 0x14000 + k * 0x1c, k % 3, 0x15000 + k % 3 * 0x200), *arena<U>(0x14014 + k * 0x1c) = r.range(0, 5) ? ic_p(0x15000 + k * 0x200) : 0, apt_set(0x14018 + k * 0x1c, (uint8_t)1), au_floats(r, 0x15040 + k * 0x200, 0x1504c + k * 0x200, 9);
}
static void sweetflag_camera(Rng &r) { strewn_args(r, 0), ic_self(0x158) = ic_p(0x14000), au_floats(r, IC_SELF + 0xe0, IC_SELF + 0x130, 90), ic_self(0x130) = (U)r.range(97, 101), apt_byte(r, 0x141a7, 1); }
static void sweetflag_colours(Rng &r) {
    strewn_args(r, 0), nt_handles(), sweetflag_kind(r, 0x13ce570, 0x15000), sweetflag_window(r, IC_SELF), ic_self(0xf0) = aspen_or_none(r, 0x14000), *arena<U>(0x14040) = ic_p(0x14100), *arena<U>(0x1404c) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) tarragon_ref(r, 0x14100 + k * 0x1c, k % 3, 0x15000);
}
// trains
static U __fastcall sweetflag_piece(U its) { return h6_note<0x4d1840>(its), *(U *)(uintptr_t)(its + 0x1f0) ? ic_p(0x15800) : 0; }
static void sweetflag_train(Rng &r) {
    const U many = (U)r.range(0, 3);
    strewn_args(r, 0), nt_handles(), ic_self(0xcc) = ic_p(0x14000), *arena<U>(0x14000 + many * 0x10) = 0, *arena<U>(0x14084) = 0, ic_self(0xe4) = r.next(), ic_self(0x3a8) = ic_p(0x14200), *arena<U>(0x14200) = ic_p(0x14300), *arena<U>(0x14218) = ic_p(0x14400), *arena<U>(0x14304) = r.range(0, 5) ? ~0u : ~0x80000u, *arena<U>(0x14404) = r.range(0, 5) ? 0x80000 : 0;
    for (U k = 0; k < many; k++) *arena<U>(0x14000 + k * 0x10) = ic_p(0x14010 + k * 0x10), *arena<U>(0x14004 + k * 0x10) = k ? ic_p(0x14000 + k * 0x10 - 0x10) : ic_p(0x14080), *arena<U>(0x14008 + k * 0x10) = ic_p(0x15000 + k * 0x200);
    *arena<U>(0x14004 + many * 0x10) = many ? ic_p(0x14000 + many * 0x10 - 0x10) : ic_p(0x14080);
    ic_self(0xdc) = ic_p(many && r.range(0, 5) ? 0x14000 + many * 0x10 - 0x10 : 0x14080);
    if (many > 1 && r.range(0, 3) == 0) *arena<U>(0x14014) = ic_p(0x14080);
    for (U k = 0; k < 3; k++) rpq_table(0x15000 + k * 0x200, swift_table(1), {AUV(0x44, 7003267, AuAny, AuW), AUV(0x48, 7003268, AuAny, AuW, AuIn<3>, AuIn<3>)}), *arena<U>(0x150b0 + k * 0x200) = r.range(0, 4) ? 3 : 2, *arena<U>(0x151f0 + k * 0x200) = (U)r.range(0, 9);
    au_floats(r, 0x15850, 0x15890, 90), ic_self(0x358) = ic_p(0x14500), ic_self(0x364) = ic_p(0x14520), ic_self(0x38c) = ic_p(0x14540), ic_self(0x394) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) *arena<U>(0x14500 + k * 4) = aspen_id(r);
    rpv_global(0x130bbec) = 0, rpv_global(0x130b5c8) = 1, tarn_class<0x10e00>(r, 0x15a00, swift_table(0), {}, 3, 0), *arena<U>(0x10e18) = 7, *arena<U>(0x15c00) = ic_p(swift_table(0)), tarragon_ref(r, IC_SELF + 0x3ac, 0, 0x15a00), tarragon_ref(r, 0x15a94, 1, 0x15c00);
}
// a camera on a ride
static U __thiscall sweetflag_stepped(U self, U *step) { h6_note<0x4c7600>(self, step[0]); for (U k = 0; k < 4; k++) dev_note(0x4c7600, step[7 + k * 4]); for (U k = 0; k < 11; k++) if (k % 4 != 3) ((float *)step)[4 + k] = rpx_float(); return (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
template <U AT> static U __thiscall sweetflag_way(U *self, const U *step) { h6_note<AT>((U)(uintptr_t)self, step[0]); for (U k = 0; k < 15; k++) if (k % 4 != 3) dev_note(AT, step[4 + k]); if (AT == 0x4c4ba0 && dev_next() % 2) self[0x37]++; return dev_next(); }
static void sweetflag_ride(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0x7c) = tarragon_float(r, 30), ic_self(0xc4) = (U)r.range(0, 8), ic_self(0xdc) = (U)r.range(0, 3);
    rpv_global(0x12f5300) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0, 7003269, AuAny, AuW, AuW)}, 1, 0), tarragon_ref(r, IC_SELF + 0x5c, 0, r.range(0, 5) ? 0x15000 : 0);
}
static U __fastcall sweetflag_rows(U a, U b, float *rows) { h6_note<0x864760>(a, b); for (U k = 0; k < 11; k++) if (k % 4 != 3) rows[k] = rpx_float() / 10; return dev_next(); }
static U __thiscall sweetflag_shader(U self, const U *const *name) { return h6_note<0xbdf160>(self), nb_note(0xbdf160, *name), dev_next(); }
static void sweetflag_shadow(Rng &r) { strewn_args(r, 3), *arena<float>(0x14174) = tarragon_float(r, 30), apt_byte(r, 0x14010, 1), rpv_global(0x1106dc0) = r.range(0, 1) ? 0x100 : 0, rpv_global(0x13d0e04) = r.next(); }
// climbers
static void __thiscall sweetflag_placed(U self, float *rows, U side) { h6_note<0xaae4a0>(self, side); for (U k = 0; k < 15; k++) if (k % 4 != 3) rows[k] = rpx_float(); }
static void sweetflag_climber(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), sweetflag_kind(r, 0x13ce3bc, 0x15000, r.range(0, 9) ? 1 : 0), *arena<U>(0x15120) = r.range(0, 9) ? 4 : 3, ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 9) ? ic_p(0x15000) : 0, ic_self(0x190) = r.range(0, 9) ? 0x105 : 0x103, ic_self(0x194) = (U)r.range(0, 3), ic_self(0xb8) = (U)r.range(0x44, 0x47);
    *arena<float>(IC_SELF + 0xbc) = tarragon_float(r, 6), *arena<float>(IC_SELF + 0x118) = tarragon_float(r, 6), *arena<float>(IC_SELF + 0x1a4) = tarragon_float(r, 2);
}
static U __thiscall sweetflag_near(U self, const U *low, const U *high, U *told) { h6_note<0x7bb4d0>(self, told[0], told[0x41], told[0x42], told[0x44]); for (U k = 0; k < 3; k++) dev_note(0x7bb4d0, low[k]), dev_note(0x7bb4d0, high[k]); return told[0x41] = dev_next() % 9, dev_next(); }
static U __fastcall sweetflag_told(const U *told) { return h6_note<0x7d4410>(told[0], told[0x41], told[0x42], told[0x44]), dev_next(); }
static void sweetflag_dried(Rng &r) { strewn_args(r, 0), ic_self(0x3dc) = aspen_or_none(r, 0x14000), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), rpv_global(0x1306cd0) = aspen_or_none(r, 0x14100), rpq_table(IC_SELF, swift_table(0), {AUV(0xa4, 7003270, AuAny, AuW, AuW, AuW)}); }
static void sweetflag_dialog(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = r.next() & ~0xffu, apt_byte(r, 0x60, 1), sweetflag_window(r, IC_SELF), rpv_global(0x12f84c8) = aspen_or_none(r, 0x15000), rpq_table(IC_SELF, swift_table(0), {AUV(0x2c, 7003271, AuUpTo<5>, AuW)}); }
// notices
static void sweetflag_notices(Rng &r) {
    const U many = (U)r.range(1, 5);
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 9), rpv_global(0x12f57bc) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0, 7003272, AuAny, AuW, AuW), AUV(0x20, 7003273, BasilMostly, AuW)}, r.range(0, 5) ? 1 : 0, 0), ic_self(0x40) = ic_p(0x14000), ic_self(0x44) = many, ic_self(0x48) = (U)r.range(0, (int)many - 1);
    for (U k = 0; k < 3; k++) *arena<U>(0x15000 + k * 0x200) = ic_p(swift_table(0)), *arena<float>(0x1505c + k * 0x200) = r.range(0, 2) ? tarragon_float(r, 1100) : 1199 + tarragon_float(r, 9), *arena<U>(0x1c00c + k * 0x40) = r.range(0, 9) ? ic_p(0x15000 + k * 0x200) : 0;
    for (U k = 0; k < 5; k++) lovage_ref(0x14000 + k * 0x14, 0x1c000 + r.range(0, 2) * 0x40, k);
}
static void sweetflag_let_off(Rng &r) {
    strewn_args(r, 0), nt_handles(), sweetflag_kind(r, 0x1309020, 0x15000), *arena<U>(swift_table(0) + 0xe4) = (U)(uintptr_t)&au_this<7003274, AuAny, AuW>, lovage_ref(IC_SELF + 0x134, 0x1c000, 0), *arena<U>(0x1c00c) = ic_p(0x15000), apt_set(0x15120, (uint8_t)r.range(6, 8)), au_floats(r, 0x15060, 0x1508c, 90), apt_byte(r, IC_SELF + 0x175, 1), rpv_global(0x10edcd8) = aspen_id(r);
}
static void sweetflag_money(Rng &r) {
    static const int WORTH[] = {0, 100, 101, 120, 121, 250, 251, 400, 401, 618, 619, -5};
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), ic_self(0xec) = ic_p(0x14000), *arena<float>(0x14080) = tarragon_float(r, 50), ic_self(0xdc) = (U)WORTH[r.range(0, 11)], ic_self(0xe0) = ic_p(0x14100), ic_self(0xe8) = (U)r.range(-1, 20);
    for (U k = 0; k < 20; k++) *arena<U>(0x14100 + k * 4) = (U)r.range(0, 3);
    for (U at : {0x12fd810u, 0x1302facu, 0x1301dd8u}) rpv_global(at) = r.next();
}
static void sweetflag_tours(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<float>(0x1400c) = tarragon_float(r, 2), *arena<float>(IC_SELF + 0x9c) = tarragon_float(r, 3), rpv_global(0x1306194) = aspen_or_none(r, 0x14100), rpv_global(0x10ffa14) = r.next(), rpv_global(0x10f07a4) = r.next(), ic_self(0x30) = ic_p(0x14400), ic_self(0x34) = (U)r.range(-1, 3), ic_self(0xf8) = aspen_id(r), rpv_global(0x10edc28) = aspen_id(r);
    rpv_global(0x130ba94) = r.next(), rpv_global(0x130ba68) = (U)r.range(0, 1), rpv_global(0x130ba90) = r.next(), rpv_global(0x130b748) = r.next(), rpv_global(0x130b74c) = 0, rpv_global(0x130b750) = r.next(), rpv_global(0x130b754) = 0, rpv_global(0x130ba70) = 0, rpv_global(0x130ba74) = 0, rpv_global(0x12f0058) = 0;
    for (U at : {0x14100u, 0x14200u}) *arena<U>(at + 0x60) = ic_p(0x14300), *arena<U>(at + 0x64) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<float>(0x14300 + k * 4) = tarragon_float(r, 3), *arena<U>(0x14400 + k * 4) = ic_p(0x14500 + k * 0x100), *arena<U>(0x1459c + k * 0x100) = aspen_id(r);
}
static void sweetflag_bar(Rng &r) {
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), rpv_global(0x12f84c8) = aspen_or_none(r, 0x15000);
    for (U k = 0; k < 3; k++) *arena<U>(0x1400c + k * 0x40) = ic_p(0x14200 + k * 0x20), *arena<U>(0x14204 + k * 0x20) = ic_p(0x14300 + k * 0x20), au_floats(r, 0x14310 + k * 0x20, 0x14318 + k * 0x20, 40);
}
static void sweetflag_cameras(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000); for (U k = 0; k < 3; k++) *arena<U>(0x14040 + k * 4) = r.range(0, 3) ? r.range(0, 1) << 31 : r.next(); }
// a train that goes to and fro
static U __thiscall sweetflag_within(U self, float *where) { return h6_note<0x5dbcd0>(self), dev_note(0x5dbcd0, *(U *)where), *where = rpx_float(), dev_next(); }
static void sweetflag_shuttle(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), au_floats(r, 0x14000, 0x1400c, 90), ic_self(0xbc) = (U)r.range(-1, 3), *arena<U>(0x14210) = ic_p(0x14300), *arena<U>(0x14214) = (U)r.range(0, 4), au_floats(r, 0x14300, 0x143c0, 90), au_floats(r, IC_SELF + 0x68, IC_SELF + 0x74, 90);
    if (r.range(0, 2)) ic_self(0x70) = 0;
    rpv_global(0x12f5544) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7, tarragon_ref(r, IC_SELF + 0x44, 0, 0x15000), *arena<U>(0x15070) = r.range(0, 2) ? 0 : r.next(), rpq_table(IC_SELF, swift_table(1), {AUV(0x34, 7003275, AuAny, AuW, AuW)});
}
static void sweetflag_particle(Rng &r) { strewn_args(r, 5), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14010), arena<U>(0x60)[2] = ic_p(0x14020), *arena<float>(0x6c) = tarragon_float(r, 9), ic_self(0x94) = ic_p(0x14800), ic_self(0x98) = (U)r.range(0, 4), ic_self(0x9c) = (U)r.range(0, 4), *arena<float>(IC_SELF + 0x4c) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0x50) = tarragon_float(r, 2); }
static U __thiscall sweetflag_toggle(U self, U a, U b, U bits, U bit, U c, U d) { h6_note<0x68cd80>(self, a, b, bits, bit, c, d); for (U k = 0; k < 4; k++) ((float *)(uintptr_t)self)[0x1f + k] = rpx_float(); return self; }
static const U SWEETFLAG_LOOKS[] = {0x12fa194, 0x12fc738, 0x12fe4c0, 0x1304634, 0x1300638, 0x12fc24c, 0x1305370, 0x130355c, 0x13038c0, 0x1304a40, 0x12fd9d0, 0x1302f90, 0x12fce38, 0x1301ed4, 0x1301320, 0x12f8b60, 0x12f997c, 0x1300e6c, 0x12fa85c, 0x1300654, 0x1301d84, 0x12fd864, 0x12fe9ac, 0x12f8700, 0x12fd3e8};
static void sweetflag_toggles(Rng &r) { strewn_args(r, 2); for (U at : SWEETFLAG_LOOKS) rpv_global(at) = r.next(); }
static void sweetflag_units(Rng &r) { strewn_args(r, 2), ic_self(0xf8) = ic_p(0x14000), sweetflag_window(r, 0x14000); for (U at : {0x12f9570u, 0x12f93ccu, 0x1302388u}) rpv_global(at) = r.next(); }
// land brushed
static U __thiscall sweetflag_brush(U self, const U *brush, U weights) { h6_note<7003276>(self, weights); for (U k = 0; k < 6; k++) dev_note(7003276, k == 1 || k == 3 ? brush[k] : h6_at((void *)(uintptr_t)brush[k])); return dev_next(); }
static void sweetflag_land(Rng &r) {
    strewn_args(r, 0), *arena<U>(AU_A + 0x54) = ic_p(0x14000), *arena<U>(AU_A + 0x2c) = r.next(), *arena<float>(AU_A + 0x84) = -tarragon_float(r, 9), *arena<float>(AU_A + 0x88) = tarragon_float(r, 9), apt_set(0x14004, (uint8_t)r.range(4, 6)), *arena<U>(0x14024) = ic_p(0x14800);
    for (U k = 0; k < 4; k++) apt_set(IC_SELF + 0x194 + k, (uint8_t)(k < 2 ? r.range(0, 2) : r.range(0, 3)));
    ic_self(0x19c) = ic_p(0x15000), ic_self(0x1a0) = ic_p(0x15200), ic_self(0x1a8) = ic_p(0x15400), ic_self(0x12c) = ic_p(0x15600), ic_self(0x13c) = ic_p(0x15700), *arena<float>(0x15600) = tarragon_float(r, 9), rpq_table(0x15700, swift_table(0), {{0xc, (void *)sweetflag_brush}});
    au_floats(r, 0x14800, 0x14c00, 12), au_floats(r, 0x15200, 0x15500, 12);
}
// a thief
static U __thiscall sweetflag_round(U self, const U *place, U far_off, U *all) { h6_note<0x7bb470>(self, far_off, all[0], all[0x41], all[0x142], all[0x143], all[0x144]); for (U k = 0; k < 3; k++) dev_note(0x7bb470, place[k]); return all[0x142] = dev_next() % 3 ? ic_p(0x14200) : 0, all[0x144] = dev_next() % 4, dev_next(); }
static U __thiscall sweetflag_chosen(const U *all, const U *place) { h6_note<0x7554c0>(all[0x142], all[0x144]); for (U k = 0; k < 3; k++) dev_note(0x7554c0, place[k]); return dev_next() % 5 ? ic_p(0x14300) : 0; }
static void sweetflag_thief(Rng &r) { strewn_args(r, 0), nt_handles(), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), rpv_global(0x1306cd0) = aspen_or_none(r, 0x14100), *arena<float>(IC_SELF + 0x500) = (float)r.range(-3, 1), lovage_ref(IC_SELF + 0x1bc, 0x1c000, 0), ic_self(0x194) = (U)r.range(0, 5), ic_self(0x190) = aspen_id(r); }
static U __thiscall sweetflag_side(U *to, const U *from) { h6_note<0x8156c0>(to[0], to[5], to[7], from[0], from[5], from[6] & 0xff); return to[5] = dev_next() % 5 ? ic_p(0x15000) : 0, dev_next(); }
static void sweetflag_trees(Rng &r) { strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x1406c) = (U)r.range(-3, 20); }
// a button
static float *__thiscall sweetflag_at(U self, float *to) { return h6_note<0x6ad560>(self), to[0] = rpx_float(), to[1] = rpx_float(), to; }
static U __thiscall sweetflag_mover(U self, U none, U also, U box, const U *where, U one, const U *a, const U *b) { return h6_note<0x683060>(self, none, also, box, where[0], where[1], one, a[0], b[0], a[4], b[4]), self; }
static void sweetflag_button(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), au_floats(r, 0x14000, 0x14008, 90), au_floats(r, IC_SELF + 0x8c, IC_SELF + 0x94, 90), ic_self(0x94) = r.range(0, 5) ? r.next() & ~0x400000u : r.next(), ic_self(0xf4) = aspen_or_none(r, 0x14200), rpv_global(0x12f83f0) = aspen_or_none(r, 0x14100), rpv_global(0x1342708) = r.next(), rpq_table(IC_SELF, swift_table(0), {AUV(0xfc, 7003277, BasilSo, AuW), AUV(0xf8, 7003278, AuAny, AuW, AuW)});
}
static void sweetflag_list(Rng &r) {
    strewn_args(r, 0), ic_self(0x114) = ic_p(0x14200), *arena<U>(0x142ec) = ic_p(0x14300), *arena<U>(0x142f4) = (U)r.range(-1, 4), apt_byte(r, 0x142f8, 2), au_floats(r, 0x14300, 0x14340, 90), rpv_global(0x12f9a24) = ic_p(0x14000), rpv_global(0x1300948) = ic_p(0x14020), rpv_global(0x130084c) = ic_p(0x14040);
    for (U k = 0; k < 3; k++) *arena<U>(0x1400c + k * 0x20) = ic_p(0x14100 + k * 0x20), *arena<float>(0x1410c + k * 0x20) = 45 + tarragon_float(r, 200);
    if (r.range(0, 3) == 0) *arena<float>(0x1414c) = 105;
}
static void sweetflag_table(Rng &r) {
    strewn_args(r, 9), ic_self(0x19c) = ic_p(0x14000), *arena<U>(0x140f8) = (U)r.range(0, 2), ic_self(0x180) = ic_p(0x14100), ic_self(0x188) = (U)r.range(-1, 4), ic_self(0x18c) = ic_p(0x14110), ic_self(0x194) = (U)r.range(-1, 4), rpv_global(0x10ef948) = r.next(), rpv_global(0x10ef940) = r.next();
    for (U k = 0; k < 6; k++) *arena<float>(0x60 + k * 4) = tarragon_float(r, 90);
    for (U k = 0; k < 8; k++) *arena<U>(0x14100 + k * 4) = ic_p(0x15000 + k * 0x100);
}
// sounds
static U __thiscall sweetflag_sound(U *self, U a, U b, U which, const U *place, const U *still, U c) {
    h6_note<0x47d160>((U)(uintptr_t)self, a, b, which, c);
    for (U k = 0; k < 3; k++) dev_note(0x47d160, place[k]), dev_note(0x47d160, still[k]);
    self[3] = ic_p(0x15000), self[4] = dev_next() & 0x00ff00ff, self[4] |= dev_next() % 2 << 8, self[6] = dev_next() % 4, self[17] = wordy_any();
    return (U)(uintptr_t)self;
}
static void sweetflag_splash(Rng &r) { strewn_args(r, 1), comfrey_loud(r), *arena<float>(0x60) = tarragon_float(r, 1), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), apt_set(IC_SELF + 0x120, (uint8_t)r.range(0, 2)), apt_set(IC_SELF + 0x121, (uint8_t)r.range(0, 2)), rpv_global(0x1303348) = r.next(), rpv_global(0x13017b8) = r.next(); }
static U *__thiscall sweetflag_heard(U *to, const char *name, U where, U how) { return borage_note(0x5a3350, name), h6_note<0x5a3350>(where, how), to[2] = dev_next() % 5 ? dev_next() | 1 : 0, to; }
static void sweetflag_gull(Rng &r) { strewn_args(r, 1), comfrey_loud(r), *arena<float>(0x60) = tarragon_float(r, 200), au_floats(r, IC_SELF + 0xb0, IC_SELF + 0xbc, 90), ic_self(0x68) = (U)r.range(0x1ff, 0x203); }
static void sweetflag_bones(Rng &r) {
    const U many = (U)r.range(0, 3);
    strewn_args(r, 1), arena<U>(0x60)[0] = r.next() & ~0xffu, apt_byte(r, 0x60, 2), au_floats(r, 0x14000, 0x14040, 9), ic_self(0x50) = aspen_or_none(r, 0x14000), ic_self(0x54) = (U)r.range(0, 3), ic_self(0x60) = ic_p(0x14100);
    for (U k = 0; k <= many; k++) *arena<U>(0x14100 + k * 0x10) = k < many ? ic_p(0x14110 + k * 0x10) : 0, *arena<U>(0x14108 + k * 0x10) = ic_p(0x15000 + k * 0x200), *arena<U>(0x15050 + k * 0x200) = aspen_or_none(r, 0x14000), *arena<U>(0x15054 + k * 0x200) = (U)r.range(0, 3);
}
// a mesh
static U __thiscall sweetflag_passed(U self, U *to, U effect) { return h6_note<0xbdcf60>(self, (U)(uintptr_t)to, effect), to[0x29c] = ic_p(0x14400 + dev_next() % 3 * 0x100), dev_next(); }
static void sweetflag_mesh(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[1] = ic_p(0x14a00), *arena<float>(0x14a08) = tarragon_float(r, 2), ic_self(0x24c) = ic_p(0x14000), *arena<U>(0x14000) = ic_p(swift_table(0)), *arena<void *>(swift_table(0) + 0xc4) = (void *)&basil_com<7003279, U, U>, *arena<void *>(swift_table(0) + 0xe4) = (void *)&basil_com<7003280, U, U, U>, *arena<U>(0x14900) = ic_p(swift_table(1)), *arena<void *>(swift_table(1) + 0x14) = (void *)&basil_com<7003281, U>;
    ic_self(0x4ec) = ic_p(0x14100), *arena<U>(0x1410c) = ic_p(0x14200), *arena<U>(0x14200) = ic_p(0x14300), *arena<uint16_t>(0x14204) = (uint16_t)r.range(0, 3), ic_self(0xa70) = ic_p(0x14400 + r.range(0, 2) * 0x100), ic_self(0xa74) = r.range(0, 2) ? ic_self(0xa70) : 0, apt_byte(r, IC_SELF + 0x4e8, 1), rpv_global(0x10f2f00) = aspen_id(r), rpv_global(0x13d3170) = r.range(0, 1) ? r.next() | 0x1000000 : 0;
    for (U k = 0; k < 3; k++) *arena<U>(0x14414 + k * 0x100) = ic_p(0x14900), *arena<float>(0x14424 + k * 0x100) = tarragon_float(r, 9), apt_byte(r, 0x14460 + k * 0x100, 1), apt_byte(r, 0x1445f + k * 0x100, 1), *arena<U>(0x1446c + k * 0x100) = (U)r.range(0, 3), *arena<U>(0x14470 + k * 0x100) = aspen_id(r);
    ic_self(0x6a4) = (U)r.range(0, 3), ic_self(0x6a8) = aspen_id(r), ic_self(0xa30) = aspen_id(r), ic_self(0x420) = (U)r.range(0, 3), ic_self(0x424) = (U)r.range(0, 1), ic_self(0x404) = (U)r.range(0, 1);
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
            {0xaf1290, sweetflag_mix, [](void *fn) { *arena<double>(0x68) = (double)((long double(__fastcall *)(void *))fn)(AU_SELF); return 0u; }, {AU(989080, AuUpTo<50>, AuW)}, {0x1341354, 0x13ce600}, 40000},
            {0xa9a4c0, sweetflag_water, given, {AU(abd410, AuMaybe<0x14100>, AuW, AuW, AuW), AU(abaef0, AuAny, AuW), AU(aaf4e0, AuAny, AuW), AU(aaf680, AuAny, AuW), AU(ab51b0, AuAny, AuW), AU(abb3c0, AuAny, AuW, AuW, AuW), AU(a9f090, AuMaybe<0x14300>, AuW, AuW), AU(abf250, AuAny, AuW, AuW, AuW, AuW, AuW), AU(abd910, AuAny, AuW, AuW, AuW, AuW, AuW), AU(6c2e80, AuAny, AuW, AuW)}, {0x13ce3d8, 0x1106d08, 0x13cdfe4}, 40000},
            {0xac6000, sweetflag_slide, answers_of, {{0x843c30, (void *)sweetflag_where}, AU(aba650, AuUpTo<9>, AuW, AuW)}, {0x13ce3bc}, 40000},
            {0xb44a30, sweetflag_animal, nothing, wordy_texts({AU(b76290, AuAny, AuW, AuW), {0xb37860, (void *)&sweetflag_texted<0xb37860>}, {0x403be0, (void *)sweetflag_joined_letters}, {0x403bb0, (void *)sweetflag_joined}, {0xb354d0, (void *)sweetflag_head}, {0x7516e0, (void *)sweetflag_noted}}), {0x13d0168, 0x13ce968, 0x13ceee8, 0x1103b9c, 0x13064e8}, 20000},
            {0xb6f6d0, sweetflag_yard, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {known, AUC(40a090, AuAt<AU_A>), AUC(491140, AuAt<0x14300>), {0x8bcc90, (void *)sweetflag_square}}, {0x13ce714}, 40000},
            {0x8b07b0, sweetflag_camera, nothing, {{0xbeddc0, (void *)sweetflag_turned}, {0xbedac0, (void *)sweetflag_squared}}, {}, 40000},
            {0xae2670, sweetflag_colours, nothing, {AU(6ace50, AuAny, AuW), AUC(402f70, AuAny), AU(45b400, AuUpTo<4>, AuW), AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), AU(6950b0, AuAny, AuW, AuIn<4>, AuW, AuW, AuW, AuW)}, {0x13ce570}, 20000},
            {0x4b0760, sweetflag_train, nothing, {AU(bb5120, BasilSo, AuW), {0x4d1840, (void *)sweetflag_piece}, AU(4d1880, AuNoneMostly, AuW), AU(4afef0, AuAny, AuW, AuW), AU(869950, AuAny, AuW, AuW, AuW)}, {0x130bbec, 0x130b5c8}, 40000},
            {0x4c89b0, sweetflag_ride, says_of, {handle, let_go, unlinked, {0x4c7600, (void *)sweetflag_stepped}, {0x4c5240, (void *)&auc_assigned<0x4c5240>}, {0x4c59f0, (void *)&sweetflag_way<0x4c59f0>}, {0x4c7e40, (void *)&sweetflag_way<0x4c7e40>}, {0x4c5a90, (void *)&sweetflag_way<0x4c5a90>}, {0x4c84e0, (void *)&sweetflag_way<0x4c84e0>}, {0x4c8740, (void *)&sweetflag_way<0x4c8740>}, {0x4c5620, (void *)&sweetflag_way<0x4c5620>}, {0x4c4ba0, (void *)&sweetflag_way<0x4c4ba0>}, {0x4c82f0, (void *)&sweetflag_way<0x4c82f0>}, {0x4c8230, (void *)&sweetflag_way<0x4c8230>}}, {0x12f5300}, 40000},
            {0x85ae60, sweetflag_shadow, given_three, wordy_texts({AUC(8ea330, AuAt<0x14000>), {0x864760, (void *)sweetflag_rows}, {0xbdf160, (void *)sweetflag_shader}}), {0x1106dc0, 0x13d0e04}, 20000},
            {0x7d2d00, sweetflag_climber, given, {AU(7cd220, AuAny, AuW, AuW, AuW), AU(ab3a80, BasilMostly, AuW, AuW, AuW), {0xaae4a0, (void *)sweetflag_placed}, AU(7c2f40, BasilSo, AuW, AuIn<3>, AuIn<3>, AuW), AU(7c3ec0, AuAny, AuW), AUC(475180, SweetflagChance)}, {0x13ce3bc}, 40000},
            {0x7d56d0, sweetflag_dried, nothing, {alloc, {0xbcdfd0, (void *)re_alloc}, AU(7d3fb0, AuAny, AuW, AuW), AU(a7a100, AuAny, AuW), AU(a79ee0, AuAny, AuW), AU(7b6180, AuAny, AuW, AuW), {0x7bb4d0, (void *)sweetflag_near}, {0x7d4410, (void *)sweetflag_told}}, {0x1306cd0}, 20000},
            {0x6ae890, sweetflag_dialog, given, {alloc, AU(699ea0, AuAny, AuW), AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), {0x41cb90, (void *)sweetflag_named}, {0x6957f0, (void *)sweetflag_picture}, AU(bd1880, AuAny, AuX)}, {0x12f84c8}, 20000},
            {0x61fd30, sweetflag_notices, given, {known, let_go, no_handle, AU(61f3f0, AuAny, AuW), AU(61ef90, AuAny, AuW, AuW)}, {0x12f57bc}, 40000},
            {0x7b1750, sweetflag_let_off, nothing, {let_go, no_handle, AU(7e4180, AuAny, AuW), AUF(7b05e0, AuFloat, AuW, AuW, AuW), AU(7c3c60, AuAny, AuW), AU(7cfa20, AuAny, AuW, AuW, AuW)}, {0x1309020, 0x10edcd8}, 40000},
            {0x7891e0, sweetflag_money, nothing, {AU(6ace50, AuAny, AuW), AUC(402f70, AuAny), {0x6957f0, (void *)sweetflag_picture}}, {0x12fd810, 0x1302fac, 0x1301dd8}, 20000},
            {0x8436d0, sweetflag_tours, given, {AU(842870, AuAny, AuW, AuW), AUC(7e9130, SweetflagUpTo<50>), AUC(708520, AuAt<0x14200>), AU(40d430, AuAny, AuW), AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x4363d0, (void *)broom_time}, AU(82f710, AuAny, AuW, AuW), AU(840860, AuAny, AuW, AuB)}, {0x1306194, 0x10ffa14, 0x10f07a4, 0x10edc28, 0x130ba94, 0x130ba68, 0x130ba90, 0x130b748, 0x130b74c, 0x130b750, 0x130b754, 0x130ba70, 0x130ba74, 0x12f0058}, 40000},
            {0xac86e0, sweetflag_bar, nothing, {alloc, AU(6ace50, AuAny, AuW), AU(699ea0, AuAny, AuW), {0x41cb90, (void *)sweetflag_named}, {0x6957f0, (void *)sweetflag_picture}, AU(bd1880, AuAny, AuX)}, {0x12f84c8}, 20000},
            {0x48daa0, sweetflag_cameras, answers_of, {all_there, AU(6af7e0, AuAny, AuW, AuW, AuW), AU(67be80, AuFirst, AuW, AuW, AuW, AuW, AuW), {0x67bb20, (void *)&sweetflag_lettered<0x67bb20>}, AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(6846f0, AuFirst, AuW, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0x574740, sweetflag_shuttle, given, {AU(564420, AuAt<0x14100>, AuW), AU(5d37d0, AuFloat, AuW), AU(5d37b0, AuUpTo<3>, AuW), {0x5dbcd0, (void *)sweetflag_within}, AU(5657b0, AuFloat, AuW), AU(59a1e0, BasilSo, AuX, AuW, AuW, AuW, AuW), AU(572570, AuUpTo<2>, AuW)}, {0x12f5544}, 40000},
            {0x9c7340, sweetflag_particle, given_five, {AUC(475180, SweetflagChance), AU(9c71d0, AuAny, AuW, AuW)}, {}, 40000},
            {0x798fd0, sweetflag_toggles, given_two, {all_there, {0x68cd80, (void *)sweetflag_toggle}, AU(67b710, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(bd14e0, AuAny, AuW, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>)}, {SWEETFLAG_LOOKS, SWEETFLAG_LOOKS + 25}, 10000},
            {0x73e790, sweetflag_toggles, given_two, {all_there, {0x68cd80, (void *)sweetflag_toggle}, AU(67b710, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(67a580, AuAny, AuW, AuB), AU(bd14e0, AuAny, AuW, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>)}, {SWEETFLAG_LOOKS, SWEETFLAG_LOOKS + 25}, 10000},
            {0xa4b8f0, sweetflag_units, given_two, wordy_texts({{0x453630, (void *)sold_language}, {0xbce970, (void *)quick_same}, AUC(4533c0, AuNo), AU(a4b4d0, BasilSo, AuW, AuW, AuW, AuW, AuIn<2>), {0x6afaf0, (void *)&sweetflag_box<0x6afaf0>}, AU(bd14e0, AuAny, AuW, AuW)}), {0x12f9570, 0x12f93cc, 0x1302388}, 20000},
            {0x8e1480, sweetflag_land, nothing, {known, AUC(40a090, AuAt<AU_A>)}, {}, 40000},
            {0x756550, sweetflag_thief, nothing, {alloc, let_go, handle, AU(7b6180, AuAny, AuW, AuW), {0x7bb470, (void *)sweetflag_round}, AUC(475180, SweetflagChance), AU(754b40, SweetflagChance, AuW), {0x7554c0, (void *)sweetflag_chosen}, AU(754d90, AuAny, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(7ec730, AuAny, AuW, AuW), AU(754f80, AuAny, AuW), AU(7ec830, AuAny, AuW)}, {0x1306cd0}, 40000},
            {0x8164f0, sweetflag_trees, given, {handle, let_go, AU(816100, AuAny, AuW, AuW), AU(81f040, AuMaybe<0x14100>, AuW), {0x8156c0, (void *)sweetflag_side}, AUC(4751e0, AuUpTo<0x8000>), AUC(475180, SweetflagChance), AU(8211f0, BasilSo, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0x67b0e0, sweetflag_button, given, {alloc, AU(a1f8b0, AuAny, AuW, AuW), AU(67a410, AuAny, AuW), AUC(69a830, AuAny), {0xbd1940, (void *)tarragon_name}, {0x6ad560, (void *)sweetflag_at}, {0x683060, (void *)sweetflag_mover}, AU(6b01e0, AuAny, AuW, AuW, AuW), AU(67aff0, AuAny, AuW)}, {0x12f83f0, 0x1342708}, 40000},
            {0x61f220, sweetflag_list, nothing, {AU(6ace50, AuAny, AuW), AU(61ef90, AuAny, AuW, AuW), AUC(402f70, AuAny), {0x6957f0, (void *)sweetflag_picture}, AU(61ea40, AuAny, AuW), {0xbe7450, (void *)sweetflag_copied}, AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>)}, {0x12f9a24, 0x1300948, 0x130084c}, 20000},
            {0x7888d0, sweetflag_table, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]), 0u; }, {AU(7881b0, AuAny, AuW), AU(788030, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(788140, AuAny, AuW, AuW, AuW), AU(6ad0b0, AuAny, AuW, AuW), AU(789000, AuAny, AuW, AuIn<4>, AuIn<4>), AU(78a530, AuAny, AuW, AuIn<4>), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), {0xbe7450, (void *)&sweetflag_box<0xbe7450>}, AU(6a3e90, AuAny, AuW)}, {0x10ef948, 0x10ef940}, 20000},
            {0x7cbfd0, sweetflag_splash, given, wordy_texts({AUC(475180, SweetflagChance), {0x47d160, (void *)sweetflag_sound}, AU(ce4770, AuAny, AuW, AuW)}), {COMFREY_LOUD, 0x1303348, 0x13017b8}, 20000},
            {0x9f3b30, sweetflag_bones, given, {{0xbedac0, (void *)sweetflag_squared}}, {}, 40000},
            {0xa19830, sweetflag_gull, given, wordy_texts({AUC(475180, SweetflagChance), AUC(4751e0, AuUpTo<0x8000>), {0x5a3350, (void *)sweetflag_heard}, AU(bd1880, AuAny, AuX), {0x47d160, (void *)sweetflag_sound}, AU(ce4770, AuAny, AuW, AuW), AU(a18e20, AuAny, AuW, AuW), AU(a19310, AuAny, AuW, AuW), AU(a187b0, AuAny, AuW, AuW)}), {COMFREY_LOUD}, 20000},
            {0xc6f8e0, sweetflag_mesh, given_two, {AU(be90c0, BasilMostly, AuW, AuW), {0xbdcf60, (void *)sweetflag_passed}, AU(be8db0, AuAny, AuW, AuW)}, {0x10f2f00, 0x13d3170}, 40000},
        });
    }
#endif
