// More of the larger ones (forever/src/rewrite/repeats_zzzzzzzzzze.cpp).
#if EQUIV_PART == 1
struct B236Half { typedef U T; static U out(U) { const U junk = dev_next() & ~0xffu; return junk | (dev_next() % 2); } };
static float b236_small() { return (float)((int)(dev_next() % 13) - 6) / 4; }
static U b236_any3(void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }
static U b236_shape3(void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }
// a curve measured
static void __thiscall b236_piece(U self, U i, float *a, float *b, float *c, float *d) { h6_note<0xbcbe20>(self, i); for (float *to : {a, b, c, d}) { dev_note(0xbcbe20, *(U *)&to[3]); for (U k = 0; k < 3; k++) to[k] = rpx_float(); } }
static void __fastcall b236_on_piece(float *to, const U *a, const U *b, const U *c, const U *d, U t) { for (const U *p : {a, b, c, d}) for (U k = 0; k < 3; k++) dev_note(0xbcbf90, p[k]); dev_note(0xbcbf90, t); for (U k = 0; k < 3; k++) to[k] = b236_small(); }
static void b236_curve(Rng &r) {
    b233_begin(r, 0), ic_self(0) = (U)r.range(1, 3), ic_self(4) = ic_p(B235_A), au_floats(r, B235_A, B235_A + 0x100, 5);
    const U last = B235_A + (ic_self(0) - 1) * 0x24;
    for (U at : {B235_A + 0xcu, last + 0x18u}) for (U k = 0; k < 3; k++) if (r.range(0, 3)) *arena<float>(at + k * 4) = 0;
}
// a flat piece
static void b236_flat(Rng &r) {
    b233_begin(r, 1), ic_self(0x18) = ic_p(B235_B), *arena<U>(B235_B) = ic_p(B235_A), *arena<U>(B235_A) = (U)(r.range(0, 1) ? 4 : r.range(0, 6)), au_floats(r, B235_A + 0x20, B235_A + 0x28, 9), au_floats(r, B235_C + 0xe0, B235_C + 0x110, 3);
}
// a box around corners
static void __thiscall b236_corners(U self, float *to, U grid) { h6_note<7004583>(self, grid); for (U k = 0; k < 16; k++) { if (k % 4 == 3) dev_note(7004583, *(U *)&to[k]); else to[k] = b236_small(); } }
static void b236_box(Rng &r) { b233_begin(r, 0), b235_land(r), ic_self(0x38) = r.range(0, 6) ? ic_p(B235_A) : 0, rpq_table(B235_A, B235_T, {{0x24, (void *)b236_corners}}), rpv_global(0x1106cf8) = r.range(0, 5) ? ic_p(B235_D) : 0; }
// where sounds come from
template <bool BOTH> static void __thiscall b236_sound(U self, U sound, float *to, float *moves, U how) { h6_note<0x51b590>(self, sound, how), dev_note(0x51b590, *(U *)&to[3]); if (BOTH) dev_note(0x51b590, *(U *)&moves[3]); for (U k = 0; k < 3; k++) to[k] = rpx_float(), moves[k] = rpx_float(); }
static void b236_sounds(Rng &r) {
    b233_begin(r, 0), arena<U>(0x60)[0] = ic_p(0x100);
    for (U at : {0x924u, 0x940u}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, 2) ? r.range(1, 255) : 0);
    U k = 0;
    for (U at : {0x90cu, 0x914u, 0x91cu, 0x928u, 0x930u, 0x938u}) ic_self(at) = ic_p(B235_A + k++ * 0x100), ic_self(at + 4) = (U)r.range(0, 4);
}
// a calendar
static void b236_calendar(Rng &r) {
    b233_begin(r, 0), au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 90), ic_self(0x16c) = (U)r.range(0, 7), ic_self(0xe0) = ic_p(B235_D), ic_self(0xe4) = ic_p(B235_D + 0x200), ic_self(0xe8) = ic_p(B235_D + 0x400);
    for (U k = 0; k < 31; k++) ic_self(0xec + k * 4) = ic_p(B235_A + k * 0x90), au_floats(r, B235_A + k * 0x90 + 0x7c, B235_A + k * 0x90 + 0x8c, 30);
    for (U at : {0u, 0x200u, 0x400u}) au_floats(r, B235_D + at + 0x7c, B235_D + at + 0x8c, 90);
    *arena<U>(B235_D + 0x514) = (U)(uintptr_t)re_text("a month");
    for (U k = 0; k < 8; k++) rpv_global(0x10eee50 + k * 4) = ic_p(B235_E + k * 0x10), *arena<U>(B235_E + k * 0x10 + 8) = r.range(0, 3) ? ic_p(B235_F + k * 0x10) : 0;
}
// what the pointer is over
static U __thiscall b236_nearest(U self, const U *from, const U *ahead, float *far_off, const U *kinds, const U *none) {
    h6_note<0x48c300>(self, kinds[0], kinds[1], none[0], none[1]);
    for (U k = 0; k < 4; k++) dev_note(0x48c300, from[k]), dev_note(0x48c300, ahead[k]);
    return dev_note(0x48c300, *(U *)far_off), *far_off = (float)(dev_next() % 6), dev_next() % 4 ? ic_p(B235_C) : 0;
}
static U __thiscall b236_on_land(U self, const U *from, const U *ahead, float *far_off, float *to, uint8_t *column, uint8_t *row, uint8_t *more, U how) {
    h6_note<0x8c5360>(self, how & 0xff, *(U *)far_off, *(U *)&to[3]);
    for (U k = 0; k < 4; k++) dev_note(0x8c5360, from[k]), dev_note(0x8c5360, ahead[k]);
    *far_off = (float)(dev_next() % 6);
    for (U k = 0; k < 3; k++) to[k] = rpx_float();
    return *column = (uint8_t)dev_next(), *row = (uint8_t)dev_next(), *more = (uint8_t)dev_next(), (dev_next() & ~0xffu) | (dev_next() % 3 != 0);
}
static void b236_pointed(Rng &r) {
    b233_begin(r, 0), b235_land(r), rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(B235_A) : 0, *arena<U>(B235_A + 0x48) = aspen_or_none(r, B235_B), rpv_global(0x12f83f0) = ic_p(B235_D), rpv_global(0x130b5c8) = 0;
    au_floats(r, B235_D + 0x7c, B235_D + 0x8c, 90), au_floats(r, 0x100, 0x108, 90), tarn_class<0x10e00>(r, B235_C, swift_table(0), {}, (U)r.range(0, 1), 1);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[1] = ic_p(0x110), a[2] = ic_p(0x114), a[3] = ic_p(0x118), a[4] = ic_p(0x120);
}
// a paragraph more
static void __thiscall b236_longer(U *list, U room) { h6_note<0x665780>((U)(uintptr_t)list, room), list[2] = room; }
static U __thiscall b236_label(U self, U a, U b, U how) {
    h6_note<0x6ab2a0>(self, a, b, how), rpq_table(B235_E, B235_T, {AUV(0x24, 7004584, AuFloat, AuW, AuW)});
    for (U k = 0; k < 4; k++) *arena<float>(B235_E + 0x7c + k * 4) = rpx_float();
    return *arena<U>(B235_E + 0x114) = (U)(uintptr_t)re_text("before"), ic_p(B235_E);
}
static void b236_paragraph(Rng &r) {
    b233_begin(r, 0), arena<U>(0x60)[0] = ic_p(0x100), *arena<U>(0x100) = (U)(uintptr_t)re_text("its words"), ic_self(0x174) = ic_p(B235_A), ic_self(0x178) = (U)r.range(0, 6), ic_self(0x17c) = ic_self(0x178) + (U)r.range(0, 2), ic_self(0x180) = (U)(r.range(0, 1) ? r.range(1, 9) : 0);
    au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 300), *arena<float>(IC_SELF + 0x16c) = r.real(0, 30);
    for (U k = 0; k < 8; k++) *arena<U>(B235_A + k * 4) = ic_p(B235_B + k * 0x100), au_floats(r, B235_B + k * 0x100 + 0x7c, B235_B + k * 0x100 + 0x8c, 90);
}
// glows
static void b236_glows(Rng &r) {
    b233_begin(r, 1), b233_screen(), rc_noise(r, 0x8000, 0x8200), rc_noise(r, 0xa000, 0xa080), ic_self(0x40) = ic_p(B235_A), ic_self(0x48) = (U)r.range(-1, 5);
    for (U k = 0; k < 5; k++) au_floats(r, B235_A + k * 0x20, B235_A + k * 0x20 + 0xc, 9), *arena<float>(B235_A + k * 0x20 + 0x10) = r.real(1, 9), *arena<float>(B235_A + k * 0x20 + 0x14) = r.real(0, 1.5f), *arena<float>(B235_A + k * 0x20 + 0x18) = r.real(0, 1) * *arena<float>(B235_A + k * 0x20 + 0x10);
    au_floats(r, B235_B + 0x160, B235_B + 0x16c, 9);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(B235_B), *(float *)&a[1] = r.real(0, 4), a[2] = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
// a car's sounds
static void b236_car(Rng &r) {
    b233_begin(r, 1), rpv_global(0x133a380) = ic_p(B235_D), *arena<U>(0x100) = ic_p(B235_A), *arena<U>(0x104) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<U>(B235_A + k * 0x20 + 4) = (U)r.range(r.range(0, 3) ? 0 : -2, 40), *arena<U>(B235_A + k * 0x20 + 8) = (U)r.range(r.range(0, 1) ? 0 : -2, 40), au_floats(r, B235_A + k * 0x20 + 0x10, B235_A + k * 0x20 + 0x1c, 90);
    *arena<uint8_t>(IC_SELF + 0x250) = (uint8_t)r.range(0, 3), *arena<uint8_t>(IC_SELF + 0x280) = (uint8_t)r.range(0, 2), *arena<float>(IC_SELF + 0x1a0) = r.real(-3, 35), *arena<float>(IC_SELF + 0x264) = (float)r.range(-2, 2);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), *(float *)&a[1] = r.range(0, 9) ? r.real(0.01f, 1) : (float)r.range(-1, 0), a[2] = (U)r.range(-1, 4);
}
// the widest room
static void __thiscall b236_taken(U self, float *low, float *high) { h6_note<0x48caf0>(self, *(U *)&low[3], *(U *)&high[3]); for (U k = 0; k < 3; k++) low[k] = b236_small() * 4, high[k] = low[k] + (float)(dev_next() % 5) / 2; }
static void b236_room(Rng &r) {
    b233_begin(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 7), rpv_global(0x12f464c) = 0, *arena<float>(IC_SELF + 0x28) = (float)r.range(-9, 2), *arena<float>(IC_SELF + 0x2c) = (float)r.range(-9, 0), *arena<float>(IC_SELF + 0x30) = (float)r.range(0, 12);
    tarn_class<0x10e00>(r, B235_A, swift_table(0), {}, 1, 0), tarn_class<0x10e80>(r, B235_A + 0x40, swift_table(1), {}, 0, 1), *arena<U>(0x10e18) = 7;
    for (U k = 0; k < 7; k++) ic_self(0x40 + k * 4) = r.range(0, 6) ? ic_p(B235_A + (r.range(0, 3) ? 0 : 0x40)) : 0;
}
// things far off
static void __thiscall b236_together(U self, const U *all, U many, U a, U b) { h6_note<0x8ec9d0>(self, many, a, b); U sum = 0; for (U k = 0; k < many; k++) sum = sum * 31 + all[k]; dev_note(0x8ec9d0, sum); }
static void b236_far(Rng &r) {
    b233_begin(r, 0), rpv_global(0x13d0db8) = ic_p(B235_F), rpv_global(0x13d0e34) = r.next(), rpv_global(0x1106dc1) = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x1400304) = r.next(), rpv_global(0x1400160) = ic_p(B235_T);
    const bool are_many = r.range(0, 60) == 0;
    ic_self(0) = ic_p(B235_A), ic_self(0x14) = (U)(are_many ? r.range(1001, 1020) : r.range(-1, 6)), ic_self(0x1c) = ic_p(0x8000);
    rpq_table(B235_A, B235_T + 0x100, {AUV(0, 7004585, AuAny, AuW, AuW)}), rpq_table(B235_F, B235_T + 0x200, {AUV(0xac, 7004586, AuAny, AuW, AuW, AuW), AUV(0xa4, 7004587, AuAny, AuW, AuW, AuW)});
    rpq_table(B235_A + 0x10, B235_T, {AUV(0xc, 7004588, AuYes, AuW, AuIn<3>, AuW)});
    if (!are_many) rpq_table(B235_A + 0x10, B235_T, {AUV(0xc, 7004588, B236Half, AuW, AuIn<3>, AuW)});
    for (U k = 0; k < (are_many ? 1020u : 6u); k++) *arena<U>(0x8000 + k * 4) = (U)r.range(0, 5);
    au_floats(r, B235_C + 0xb0, B235_C + 0x110, 9), *arena<U>(B235_C + 0x118) = ic_p(B235_E), *arena<U>(B235_B + 0x78) = ic_p(B235_B + 0x100), *arena<U>(B235_B + 0x110) = ic_p(B235_B + 0x200);
    const float most = r.range(0, 4) ? 9.0f : 0.0f;
    for (U k = 0; k < 4; k++) au_floats(r, B235_B + 0x200 + k * 0x90, B235_B + 0x20c + k * 0x90, most);
    for (U k = 0; k < 6; k++) {
        const U thing = B235_E + k * 0x130;
        au_floats(r, thing, thing + 0x120, 9), *arena<float>(thing + 8) = (float)r.range(are_many ? 1 : -1, 4), *arena<U>(thing + 0x120) = (U)r.range(-1, 3), au_floats(r, thing + 0x20, thing + 0x3c, most);
    }
}
// corners lit
static void b236_lit(Rng &r) {
    b233_begin(r, 0), ic_self(0) = ic_p(0x100), *arena<uint8_t>(0x104) = (uint8_t)r.range(0, 2), *arena<uint8_t>(0x105) = (uint8_t)r.range(0, 1), ic_self(0xc) = ic_p(B235_A), ic_self(0x20) = ic_p(B235_C), ic_self(8) = ic_p(B235_D), ic_self(4) = (U)r.range(0, 4);
    rpv_global(0x1311614) = ic_p(B235_B), rpv_global(0x1311618) = (U)r.range(0, 11);
    for (U k = 0; k < 0x100; k++) *arena<float>(B235_A + k * 4) = r.real(0, 0.4f);
}
// a thing moving by itself
static void b236_going_over() { rpq_table(B235_E, B235_T, {AUV(0, 7004589, AuAny, AuW, AuW), AUV(0x1c, 7004590, AuAny, AuW, AuW)}); }
static U __thiscall b236_blend(U self, U a, U b, U c) { return h6_note<0xb43250>(self, a, b, c), b236_going_over(), ic_p(B235_E); }
static void b236_moving(Rng &r) {
    b233_begin(r, 0), b236_going_over(), arena<U>(0x60)[0] = ic_p(0x100), *arena<float>(0x100) = r.real(0, 2);
    const U its = IC_SELF + 0x100;
    *arena<U>(its + 0x40) = r.range(0, 9) ? ic_p(B235_A) : 0, *arena<U>(B235_A + 0xa4) = ic_p(B235_B), *arena<U>(B235_B + 4) = ic_p(B235_C), *arena<U>(B235_C + 0x10) = ic_p(B235_D), *arena<U>(its + 0x4c) = (U)r.range(0x15, 0x22);
    for (U k = 0; k < 0x30; k++) *arena<float>(B235_D + k * 4) = r.real(0.5f, 9);
    *arena<float>(its + 0x15c) = (float)r.range(-2, 2), *arena<float>(its + 0x184) = *arena<float>(its + 0x15c) + (r.range(0, 2) ? r.real(-1, 1) : r.real(-0.0002f, 0.0002f)), *arena<uint8_t>(its + 0x188) = (uint8_t)r.range(0, 1), *arena<float>(its + 0x64) = r.real(0, 1);
    *arena<uint8_t>(its + 8) = (uint8_t)r.range(0, 3), *arena<uint8_t>(its + 0x10) = (uint8_t)r.range(0, 1), *arena<float>(its + 0xc) = r.real(-4, 20), *arena<float>(its + 0x50) = r.real(-2, 9), *arena<float>(its + 0x54) = r.real(-3, 3);
    *arena<U>(its + 0x44) = aspen_or_none(r, B235_F), *arena<U>(its + 0x48) = r.range(0, 1) ? ic_p(B235_E) : 0, *arena<U>(its + 0x18c) = ic_p(B235_B + 0x100), *arena<U>(its + 0x190) = (U)(r.range(0, 1) ? r.range(1, 4) : r.range(-1, 0)), *arena<U>(its + 0x194) = (U)r.range(0, 3);
}
// a line made thick
static void __thiscall b236_more_points(U *list, U room) { h6_note<0x46f560>((U)(uintptr_t)list, room), list[0] = ic_p(B235_C), list[1] = room; }
static void b236_line(Rng &r) {
    b233_begin(r, 0), ic_self(0x84) = (U)r.range(0, 10), ic_self(0x8c) = ic_p(B235_B), ic_self(0x90) = (U)r.range(0, 40), ic_self(0x1c) = ic_p(B235_D), ic_self(0x7c) = ic_p(B235_A);
    au_floats(r, IC_SELF + 4, IC_SELF + 0xc, 90), au_floats(r, B235_D + 0x10, B235_D + 0x20, 30), au_floats(r, B235_A, B235_A + 0x100, 90);
}
// a ribbon
static void b236_ribbon(Rng &r) {
    b233_begin(r, 1), b233_screen(), rc_noise(r, 0x8000, 0x8200), rc_noise(r, 0xa000, 0xa080), ic_self(0x154) = (U)r.range(r.range(0, 5) ? 2 : 0, 4), ic_self(0x158) = (U)r.range(r.range(0, 5) ? 2 : 0, 4), ic_self(0x15c) = ic_p(B235_A), ic_self(0x164) = (U)r.range(1, 6);
    au_floats(r, IC_SELF + 0xe0, IC_SELF + 0xec, 3), au_floats(r, B235_B, B235_B + 0x200, 40), *arena<U>(B235_D + 0x310) = (U)r.range(0, 2), *(float *)0x10f0bcc = r.real(0.1f, 3);
    U *const a = arena<U>(0x60);
    for (U k = 0; k < 6; k++) *arena<U>(B235_A + k * 0x10) = ic_p(B235_B + k * 0x40);
    *(float *)&a[0] = r.real(-3, 3), a[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), *(float *)&a[2] = r.real(-3, 3);
}
// the land made level with a path
static void __thiscall b236_levels(U self, U a, U b, float *one, float *other) { h6_note<0x8bcf80>(self, a, b), *one = b236_small(), *other = rpx_float(); }
static void __thiscall b236_widened(U self, uint8_t *a, uint8_t *b, uint8_t *c, uint8_t *d) { h6_note<0x8bcff0>(self, *a, *b, *c, *d); for (uint8_t *p : {a, b, c, d}) *p = (uint8_t)dev_next(); }
static void b236_levelled(Rng &r) {
    b233_begin(r, 0), b235_land(r), *(float *)0x1106d08 = (float)r.range(1, 4) / 2;
    const U grid = B235_L + 0x80;
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, *arena<uint8_t>(grid + 4) - 1), a[1] = (U)r.range(0, *arena<uint8_t>(grid + 5) - 1), a[2] = (r.next() & ~0xffu) | (U)(r.range(0, 2) == 0);
    for (U k = 0; k < 64; k++) { for (U n = 0; n < 4; n++) *arena<float>(B235_L + 0x100 + k * 0x18 + n * 4) = (float)r.range(-8, 8) / 2; *arena<U>(B235_L + 0x100 + k * 0x18 + 0x14) = r.range(0, 2) ? 0 : ic_p(B235_D); }
    au_floats(r, B235_D, B235_D + 0x10, 5);
    rpq_table(grid, B235_T, {AUV(0xc, 7004591, AuAny, AuW, AuB, AuB, AuB, AuB, AuW)}), rpq_table(B235_A, B235_T + 0x100, {{0x24, (void *)b236_corners}, AUV(0x48, 7004592, B236Half, AuW, AuW, AuW)});
}
// triangles made thick
static void b236_thick(Rng &r) {
    b233_begin(r, 0), b233_screen(), rc_noise(r, 0x8000, 0x8400), rc_noise(r, 0xa000, 0xa100), *(float *)arena<U>(0x60) = r.real(-3, 3), ic_self(0x1c) = (U)r.range(0, 11), ic_self(0x20) = ic_p(B235_A), ic_self(0x24) = ic_p(B235_B), au_floats(r, B235_A, B235_A + 0x100, 9);
    for (U k = 0; k < 12; k++) *arena<U>(B235_B + k * 4) = (U)r.range(0, 5);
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
            {0xbcc1f0, b236_curve, b233_alone, {B235_TEXTS, {0xbcbe20, (void *)b236_piece}, {0xbcbf90, (void *)b236_on_piece}}, {}, 1500},
            {0x864760, b236_flat, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(void *, U, U))fn)(AU_SELF, a[1], ic_p(0x100)), 0u; }, {AUC(8ea330, AuAt<B235_C>), AUF(864150, AuAny, AuW, AuOut<3>, AuOut<3>), {0x85cb30, (void *)b235_turned}, AU(8e6980, AuAny, AuW, AuIn<4>, AuIn<4>, AuW, AuW)}, {}, 20000},
            {0x7286f0, b236_box, b233_alone, {B235_LAND, AU(48ca20, AuAny, AuW, AuIn<3>, AuIn<3>), AU(44b2a0, AuAny, AuW, AuW, AuW, AuIn<3>), AU(4499e0, AuAny, AuW, AuW, AuB), AU(449a00, AuAny, AuW, AuW, AuW)}, {0x1106cf8, 0x1311650}, 30000},
            {0x51b7d0, b236_sounds, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {{0x51b590, (void *)b236_sound<false>}}, {}, 20000},
            {0x67f7f0, b236_calendar, b233_alone, {B235_TEXTS, {0xbcf7d0, (void *)nb_text_from_wide}, {0xbd0490, (void *)re_empty}, AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6afc20, AuAny, AuW), AU(6b0990, AuAny, AuW)}, {0x10eee50, 0x10eee54, 0x10eee58, 0x10eee5c, 0x10eee60, 0x10eee64, 0x10eee68, 0x10eee6c}, 10000},
            {0xbaa5e0, b236_pointed, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]) & 0xff; }, {B235_LAND, AUC(a63450, AuAt<B235_A>), AU(cd79c0, AuAny, AuW, AuW, AuW, AuOut<3>, AuOut<3>), AUC(44cc40, AuAt<B235_E>), {0x48c300, (void *)b236_nearest}, {0x8c5360, (void *)b236_on_land}, {0x8bcc90, (void *)b235_square_at}}, {0x13429a8, 0x12f83f0, 0x130b5c8, 0x1311650}, 60000},
            {0x666570, b236_paragraph, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {B235_TEXTS, AU(6663d0, AuUpTo<7>, AuW), {0x665780, (void *)b236_longer}, {0x6ab2a0, (void *)b236_label}, AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>)}, {}, 20000},
            {0x90c7d0, b236_glows, b236_any3, {B233_CARD}, {0x13d0db8}, 30000},
            {0x51e150, b236_car, b236_any3, {{0x51b590, (void *)b236_sound<true>}, AU(94ddd0, AuAny, AuW, AuW, AuIn<4>), AU(94df40, AuAny, AuW, AuW, AuIn<3>), AU(94dfa0, AuAny, AuW, AuW, AuW), AU(94dfc0, AuAny, AuW, AuW, AuW), AU(94dfe0, AuAny, AuW, AuW, AuB)}, {0x133a380}, 30000},
            {0x493b60, b236_room, b233_one, {B235_TEXTS, {0x48caf0, (void *)b236_taken}}, {0x12f464c}, 60000},
            {0x8ee400, b236_far, b233_alone, {AUC(8ea330, AuAt<B235_C>), AUC(425920, AuAt<B235_B>), AU(cd69c0, AuAny, AuW), AU(8e6150, AuAny, AuW, AuIn<3>), AU(8ea3c0, AuAny, AuW), {0x8ec9d0, (void *)b236_together}}, {0x13d0db8, 0x13d0e34, 0x1106dc1, 0x1400304, 0x1400160}, 8000},
            {0x8f6920, b236_lit, b233_alone, {AU(8f1060, AuAny, AuW, AuW, AuB)}, {0x1311614, 0x1311618}, 20000},
            {0xb43a90, b236_moving, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF + 0x100), *arena<U>(0x60)), 0u; }, {B235_TEXTS, AU(b84800, AuUpTo<3>, AuW, AuW, AuW), AU(b83ac0, AuAny, AuW, AuW, AuW), AU(b83aa0, AuAny, AuW, AuW, AuW), AU(b83a20, AuFloat, AuW, AuW), AU(b82870, AuAny, AuW), AU(b83510, AuAny, AuW), {0xb43250, (void *)b236_blend}, AU(b61420, AuUpTo<2>, AuW, AuW, AuW), AU(b42910, AuAny, AuW)}, {}, 60000},
            {0x9138f0, b236_line, b233_alone, {{0x46f560, (void *)b236_more_points}}, {}, 20000},
            {0x91b6b0, b236_ribbon, b236_shape3, {B233_CARD, AUC(624440, AuAt<B235_D>)}, {0x13d0db8, 0x10f0bcc}, 30000},
            {0x720a20, b236_levelled, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {B235_LAND, {0x8bcf80, (void *)b236_levels}, AU(71b370, AuMaybe<B235_A>, AuW, AuIn<3>, AuW), AUF(8fb1f0, B236Half, AuB, AuB, AuIn<4>, AuIn<4>), {0x8bcff0, (void *)b236_widened}, AUF(8fb270, AuAny, AuB, AuB, AuB, AuB)}, {0x1106d08, 0x1311650}, 60000},
            {0xccbda0, b236_thick, b233_one, {B233_CARD}, {0x13d0db8}, 20000},
        });
    }
#endif
