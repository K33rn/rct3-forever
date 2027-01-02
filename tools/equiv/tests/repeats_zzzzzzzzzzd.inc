// More of the larger ones (forever/src/rewrite/repeats_zzzzzzzzzzd.cpp).
#if EQUIV_PART == 1
enum : U { B235_A = 0x14000, B235_B = 0x15000, B235_C = 0x16000, B235_D = 0x17000, B235_T = 0x17800, B235_L = 0x18000, B235_E = 0x18c00, B235_F = 0x19c00 };
#define B235_TEXTS {0xbcdfc0, (void *)re_alloc}, {0xbcdfd0, (void *)re_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}
// the land, made or not yet
static void __thiscall b235_land_made(U self, U a, U b, U c) { h6_note<0x8d63a0>(self, a, b, c), rpv_global(0x1311650) = ic_p(B235_L); }
#define B235_LAND {0x8d63a0, (void *)b235_land_made}, AU(8d41b0, AuAny, AuW, AuW, AuW), AU(800860, AuAny, AuW), AUC(40a090, AuAt<B235_L>)
static void b235_land(Rng &r) {
    const U grid = B235_L + 0x80;
    rpv_global(0x1311650) = r.range(0, 2) ? ic_p(B235_L) : 0, *arena<U>(B235_L + 0x54) = ic_p(grid), *arena<U>(grid + 0x24) = ic_p(B235_L + 0x100);
    *arena<uint8_t>(grid + 4) = (uint8_t)r.range(1, 8), *arena<uint8_t>(grid + 5) = (uint8_t)r.range(1, 8);
    for (U at : {0xcu, 0x10u}) *arena<float>(grid + at) = (float)r.range(-4, 4) / 2;
    for (U at : {0x14u, 0x18u}) *arena<float>(grid + at) = (float)r.range(1, 8) / 2;
    for (U at : {0x1cu, 0x20u}) *arena<float>(grid + at) = (float)r.range(1, 4) / 4;
    for (U k = 0; k < 64; k++) for (U n = 0; n < 4; n++) *arena<float>(B235_L + 0x100 + k * 0x18 + n * 4) = r.real(-9, 9);
}
// a line kept
static void b235_line(Rng &r) {
    b233_begin(r, 0), b235_land(r);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, 3), *(float *)&a[1] = (float)r.range(-8, 24) / 4, *(float *)&a[2] = (float)r.range(-8, 24) / 4;
    for (U k = 0; k < 4; k++) {
        const U many = (U)r.range(0, 7), list = IC_SELF + 0x10 + k * 12;
        *arena<U>(list) = ic_p(B235_A + k * 0x80), *arena<U>(list + 4) = many, *arena<U>(list + 8) = many + (U)r.range(0, 1);
        float at = (float)r.range(-4, 1);
        for (U i = 0; i < many; i++, at += (float)r.range(1, 4) / 2) *arena<U>(B235_A + k * 0x80 + i * 4) = ic_p(B235_B + k * 0x100 + i * 0x18), *arena<float>(B235_B + k * 0x100 + i * 0x18 + 4) = at + (r.range(0, 2) ? 0 : r.real(-0.2f, 0.2f));
    }
}
// the land's corners
static void b235_corners(Rng &r) {
    b233_begin(r, 0), b235_land(r), arena<U>(0x60)[0] = ic_p(0x100);
    *arena<U>(0x100) = ic_p(B235_L + 0x80), *arena<U>(0x108) = ic_p(B235_A);
    for (U k = 0; k < 2; k++) {
        const int size = *arena<uint8_t>(B235_L + 0x84 + k), from = r.range(0, size - 1);
        *arena<uint8_t>(0x104 + k) = (uint8_t)from, *arena<uint8_t>(0x106 + k) = (uint8_t)r.range(from ? from - 1 : 0, size - 1);
    }
}
// held by a bone
static U __thiscall b235_moves(U self, U when) { h6_note<0x868000>(self, when); if (dev_next() % 4 == 0) ic_self(0xac) ^= 1; return dev_next(); }
static void b235_bone(Rng &r) {
    b233_begin(r, 1), ic_self(0xa4) = ic_p(B235_A), ic_self(0xa8) = ic_p(B235_B), ic_self(0xac) = (U)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0xb8) = (uint8_t)(r.range(0, 4) == 0), ic_self(0xbc) = ic_p(B235_C);
    au_floats(r, B235_B, B235_B + 0x40, 9), au_floats(r, B235_A + 0x60, B235_A + 0xa0, 9);
}
// a pose at one of a ride's places
template <U AT> static U *__fastcall b235_place(U *to, U of, U which) { h6_note<AT>(of, which); U *const its = dev_next() % 2 ? to : arena<U>(B235_C); for (U k = 0; k < 16; k++) *(float *)&its[k] = rpx_float(); return its; }
static U *__thiscall b235_place_in(U self, U *to, U which) { return b235_place<0x50e6a0>(to, self, which); }
static void b235_pose(Rng &r) {
    b233_begin(r, 0), ic_self(0x38c) = (U)r.range(14, 15), ic_self(0x3d0) = ic_p(B235_A), au_floats(r, 0x100, 0x140, 9);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, 5), a[1] = ic_p(0x100), a[2] = r.range(0, 3) ? ic_p(0x180) : ic_p(0x100);
}
// an opening cut by pieces
static U __thiscall b235_cut(const U *by, U far_off) { for (U k = 0; k < 3; k++) dev_note(0x466b30, by[k]); dev_note(0x466b30, far_off); rpv_global(0x12dffe0) = dev_next() % 4 ? 3 + dev_next() % 4 : dev_next() % 3; return dev_next(); }
static void b235_opening(Rng &r) {
    b233_begin(r, 0);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[1] = (U)r.range(0, 2), a[2] = (U)r.range(0, 3), a[3] = (U)r.range(0, 3), a[4] = ic_p(B235_A), a[5] = ic_p(B235_A + 0x200), a[6] = (U)r.range(0, 11), a[7] = (U)r.range(0, 9);
    au_floats(r, 0x100, 0x140, 5), ic_self(4) = ic_p(B235_B), *arena<U>(B235_B + 4) = ic_p(B235_B + 0x40), *arena<U>(B235_B + 0x50) = 4;
    for (U k = 0; k < 3; k++) {
        ic_self(0x6c + k * 4) = ic_p(B235_C + k * 0x100), ic_self(0x7c + k * 4) = ic_p(B235_B + 0x100 + k * 0x40), ic_self(0x88 + k * 4) = ic_p(B235_B + 0x200 + k * 0x40);
        for (U n = 0; n < 16; n++) *arena<U>(B235_B + 0x100 + k * 0x40 + n * 4) = (U)r.range(0, 3), *arena<U>(B235_B + 0x200 + k * 0x40 + n * 4) = ic_p(B235_B + 0x300 + (U)r.range(0, 12) * 4);
        for (U n = 0; n < 4; n++) {
            const U piece = B235_C + k * 0x100 + n * 0x20;
            *arena<U>(piece + 0x10) = (U)r.range(0, 5), *arena<U>(piece + 0x14) = ic_p(B235_D + (U)r.range(0, 7) * 0x10), *arena<U>(piece + 0x18) = ic_p(B235_D + 0x200 + (U)r.range(0, 9) * 4);
        }
    }
    for (U n = 0; n < 16; n++) *arena<U>(B235_B + 0x300 + n * 4) = (U)r.range(0, 3);
    au_floats(r, B235_D, B235_D + 0x300, 3);
}
static std::vector<U> b235_opening_globals() {
    std::vector<U> all = {0x12dffe0, 0x12dffe4};
    for (U k = 0; k < 12; k++) for (U n = 0; n < 4; n++) all.push_back(0x12dfff0 + k * 0x10 + n * 4);
    for (U k = 0; k < 10; k++) all.push_back(0x12c7fe0 + k * 4);
    return all;
}
// a picture on a plate
static void b235_plate(Rng &r) {
    b233_begin(r, 0), rc_noise(r, 0x8000, 0x8080), rc_noise(r, 0xa000, 0xa020), rpv_global(0x13d0db8) = ic_p(B235_F), rpv_global(0x13d0e34) = r.next();
    rpq_table(B235_F, B235_T, {AUV(0xb8, 7004561, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7004562, AuAny, AuW, AuW, AuW), AUV(0x44, 7004563, AuAny, AuW, AuW)});
    U *const a = arena<U>(0x60);
    for (U k = 0; k < 5; k++) a[k] = ic_p(0x100 + k * 0x10);
    a[5] = r.range(0, 1) ? r.next() : 0, au_floats(r, 0x100, 0x110, 50), au_floats(r, 0x120, 0x150, 9);
}
// windows in a row
static void b235_row(Rng &r) {
    b233_begin(r, 0), rpv_global(0x12f81fc) = 0;
    U *const a = arena<U>(0x60);
    const U how = (U)r.next() & 0x1ef;
    const bool all_there = (!(how & 3) && (how & 0x60) == 0x40) || (how & 3 && (how & 0x180) == 0x100);
    a[0] = ic_p(0x100), a[1] = ic_p(0x110), a[2] = ic_p(0x120), a[5] = how, au_floats(r, 0x100, 0x130, 90), ic_self(0xf4) = r.next(), au_floats(r, IC_SELF + 0x11c, IC_SELF + 0x124, 9);
    const U many = (U)r.range(0, 5);
    for (U k = 0; k < 6; k++) {
        const U window = B235_B + k * 0x200;
        *arena<U>(B235_A + k * 0x10) = k < 5 ? ic_p(B235_A + k * 0x10 + 0x10) : 0, *arena<U>(B235_A + k * 0x10 + 8) = all_there || r.range(0, 5) ? ic_p(window) : 0;
        if (k % 2) tarn_class<0x10e00>(r, window, swift_table(0), {AUV(0, 7004564, AuYes, AuW)}, r.range(0, 1), 1);
        else tarn_class<0x10e80>(r, window, swift_table(1), {AUV(0, 7004564, AuYes, AuW)}, r.range(0, 1), 1);
        *arena<uint8_t>(window + 0x94) = (uint8_t)(r.range(0, 4) ? 1 : 0), au_floats(r, window + 0x7c, window + 0x8c, 60);
    }
    a[3] = many ? ic_p(B235_A + (5 - many) * 0x10) : 0, a[4] = many > 1 && r.range(0, 1) ? ic_p(B235_A + (5 - (U)r.range(1, (int)many - 1)) * 0x10) : 0;
    if (!many) a[4] = 0;
}
// a window opened beside another
static void b235_beside(Rng &r) {
    willow_window(r), *arena<U>(0x2c) = 0x8000;
    *arena<U>(0x60) = ic_p(B235_D), *arena<U>(B235_D + 0x140) = (U)r.next(), rpv_global(0x12f83f0) = ic_p(0x15000);
    for (U at : {(U)IC_SELF, 0x15000u}) {
        for (U k = 0; k < 2; k++) *arena<float>(at + 0x7c + k * 4) = (float)r.range(-9, 9), *arena<float>(at + 0x84 + k * 4) = *arena<float>(at + 0x7c + k * 4) + r.real(5, at == IC_SELF ? 60.0f : 250.0f);
    }
}
// a firework dragged
static U __thiscall b235_free(U self, U row, U x, U held, U *from) { return h6_note<0x99c360>(self, row, x, held), *(float *)from = rpx_float(), (dev_next() & ~0xffu) | (dev_next() % 4 == 0); }
static void b235_dragged(Rng &r) {
    b233_begin(r, 0), *arena<U>(0x60) = ic_p(B235_E);
    const U its = IC_SELF + 0xd4;
    *arena<U>(its + 0x1c) = ic_p(B235_A), *arena<U>(B235_A + 4) = ic_p(B235_B), *arena<U>(B235_B + 0x18c) = ic_p(B235_C), *arena<U>(B235_B + 0x194) = (U)r.range(0, 3), *arena<U>(its + 0x20) = ic_p(B235_D);
    au_floats(r, its - 0x54, its - 0x40, 60), au_floats(r, its + 0x28, its + 0x30, 60), au_floats(r, B235_C + 0x7c, B235_C + 0x8c, 40), au_floats(r, B235_E + 0xf8, B235_E + 0x100, 60);
    rpv_global(0x12f83f0) = ic_p(B235_F), *arena<U>(B235_F + 0xdc) = ic_p(B235_F + 0x100), au_floats(r, B235_F + 0x17c, B235_F + 0x1e0, 60), *(float *)0x13413b0 = r.real(6, 30);
}
// a scroll bar
static float *__thiscall b235_all_of_it(U self, float *to, const U *in) { h6_note<7004565>(self, in[0], in[1], in[2], in[3]); for (U k = 0; k < 4; k++) to[k] = rpx_float(); return to; }
static U __thiscall b235_filler(U, U **name, U colour, U how) { dev_note(0xc66d30, colour), dev_note(0xc66d30, how), nb_note(0xc66d30, *name); return dev_next(); }
static void b235_scroll(Rng &r) {
    b233_begin(r, 0), *arena<U>(0x60) = ic_p(0x100), rpv_global(0x13e6d00) = ic_p(B235_A), *arena<U>(B235_A + 0x108) = ic_p(B235_B), *arena<U>(B235_A + 0x190) = r.range(0, 1) ? ic_p(IC_SELF) : 0, *arena<float>(B235_A + 0x19c) = r.real(0, 9);
    au_floats(r, 0x100, 0x110, 90);
    if (r.range(0, 3)) *arena<float>(0x108) = *arena<float>(0x100) + r.real(1, 90), *arena<float>(0x10c) = *arena<float>(0x104) + r.real(1, 190);
    rpq_table(B235_B, B235_T, {AUV(0xcc, 7004566, AuAt<B235_C>, AuW)}), rpq_table(B235_C, B235_T + 0x100, {AUV(0x10, 7004567, AuAny, AuW, AuOut<2>)}), rpq_table(B235_D, B235_T + 0x200, {AUV(0x68, 7004568, AuAny, AuW, AuIn<4>)});
    rpq_table(IC_SELF, B235_T + 0x300, {{0x6c, (void *)b235_all_of_it}}), ic_self(0xd0) = ic_p(B235_D), *arena<uint8_t>(IC_SELF + 0x12) = (uint8_t)r.range(0, 1);
    ic_self(0x1c) = (r.next() & ~0x88000u) | (r.range(0, 9) ? 0 : 0x80000u) | (r.range(0, 1) ? 0x8000u : 0), *arena<float>(IC_SELF + 0xd8) = r.real(0, 20), *arena<float>(IC_SELF + 0xdc) = r.real(0, 1), *arena<float>(IC_SELF + 0xe0) = r.real(0, 1);
}
// one made of several
static U __thiscall b235_kind(U self, U i) { h6_note<0xaa0250>(self, i); return dev_next() % 6 ? ic_p(B235_B + i * 0x200) : 0; }
static U *__thiscall b235_named(U self, U **to) { h6_note<0xa8a040>(self), *to = re_text(dev_next() % 2 ? "a mix" : ""); return (U *)to; }
static void b235_mix(Rng &r) {
    b233_begin(r, 0), *arena<U>(0x60) = ic_p(0x100), rpv_global(0x13cdfe4) = r.next(), *arena<U>(0x100) = ic_p(B235_A), *arena<U>(0x104) = (U)r.range(0, 6);
    static const char *const NAMES[] = {"", "one", "another"};
    for (U k = 0; k < 6; k++) {
        const U kind = B235_B + k * 0x200;
        *arena<U>(B235_A + k * 4) = (U)(r.range(0, 3) ? r.range(1, 40) : 0), *arena<U>(kind + 0x4c) = (U)r.range(0, 300), *arena<U>(kind + 0x6c) = (U)r.range(1, 7), *arena<U>(kind + 0x68) = (U)(uintptr_t)re_text(NAMES[r.range(0, 2)]);
        for (U at : {0x50u, 0x54u, 0xdcu}) *arena<float>(kind + at) = r.real(0, 9);
        for (U at : {0x58u, 0x5cu, 0x60u, 0x64u}) *arena<float>(kind + at) = r.real(0, at < 0x60 ? 20.0f : 200.0f);
    }
    ic_self(0x68) = (U)(uintptr_t)re_text(NAMES[r.range(0, 2)]);
}
// whether a path fits
static float b235_near() { return (float)(int32_t)*arena<U>(0x68) + (float)((int32_t)(dev_next() % 13) - 6) / 2; }
template <U AT, U N> static U __thiscall b235_levels(U self, U a, U b, float *one, float *other) { h6_note<AT>(self, a, b), *one = b235_near() + (float)N, *other = b235_near() - (float)N; return (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static void __thiscall b235_edges(U self, float *to, U a, U b, U c) { h6_note<0x71da80>(self, a, b, c); for (U k = 0; k < 4; k++) to[k] = b235_near(); }
static void b235_path(Rng &r) {
    b233_begin(r, 9), b235_land(r);
    U *const a = arena<U>(0x60);
    for (U k : {0u, 1u}) a[k] = (r.next() & ~0xffu) | (U)r.range(0, 5), *arena<uint8_t>(IC_SELF + 0x5c + k) = (uint8_t)r.range(3, 7);
    a[2] = (U)r.range(-3, 18), a[3] = (U)r.range(0, 6), a[5] = (r.next() & ~0xffu) | (U)r.range(0, 1), a[6] = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0xa4) = (U)r.range(12, 20), ic_self(0xa8) = (U)r.range(-4, 2);
    *arena<uint8_t>(B235_L + 0x84) = 8, *arena<U>(B235_B + 0x70) = (U)r.range(6, 7), rpv_global(0x1306194) = r.range(0, 1) ? ic_p(B235_C) : 0;
}
// a button of the path tool
static void __thiscall b235_four(U self, float *to, U grid) { h6_note<7004569>(self, grid); for (U k = 0; k < 16; k++) { if (k % 4 == 3) dev_note(7004569, *(U *)&to[k]); else to[k] = rpx_float(); } }
static void b235_button(Rng &r) {
    b233_begin(r, 0), b235_land(r), rpv_global(0x13063bc) = 0, rpv_global(0x130638c) = 1, rpv_global(0x13063a0) = 2;
    tarn_class<0x10e00>(r, B235_A, swift_table(0), {AUV(0x30, 7004570, AuUpTo<8>, AuW), {0x24, (void *)b235_four}}, 7, 0), *arena<U>(0x10e18) = 7;
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, 12), a[1] = ic_p(B235_F), ic_self(0x214) = ic_p(B235_B), ic_self(0x23c) = ic_p(B235_B + 0x40), ic_self(0x228) = (U)r.range(0, 5), ic_self(0x22c) = (U)r.range(0, 5);
    if (r.range(0, 1)) a[0] = 8;
    *arena<U>(B235_B + 0xc) = aspen_or_none(r, B235_A), *arena<U>(B235_B + 0x4c) = r.range(0, 8) ? ic_p(B235_A) : 0;
    *arena<uint8_t>(B235_A + 0x8b) = (uint8_t)r.range(0, 3), *arena<U>(B235_A + 0x94) = r.range(0, 1) ? ic_p(B235_C) : 0, *arena<U>(B235_A + 0xac) = ic_p(B235_D), *arena<U>(B235_D + 0xc) = r.next();
    rpq_table(B235_C + 0x2c, B235_T, {AUV(0x10, 7004571, AuAny, AuW, AuIn<3>)}), rpq_table(B235_C + 0x164, B235_T + 0x100, {AUV(0x10, 7004572, AuAny, AuW, AuIn<3>)});
}
// sprays along a pool's edge
static void b235_sprays(Rng &r) {
    b233_begin(r, 1), b235_land(r), rpv_global(0x13cdfe4) = ic_p(B235_A), rpv_global(0x1106c54) = r.range(0, 1) ? ic_p(B235_B) : 0, rpv_global(0x1103b6c) = r.next();
    const U its = IC_SELF + 0x40;
    const int x = r.range(-4, 4) * 3, z = r.range(-4, 4) * 3, wide = r.range(0, 11), deep = r.range(0, 11);
    for (U at : {0x64u, 0x68u, 0x6cu, 0x70u}) ic_self(at) = (U)r.range(0, 3);
    *arena<U>(its + 8) = (U)r.range(-3, 20), *arena<float>(B235_B + 0x4c) = r.real(0, 1), *arena<U>(its + 0x34) = ic_p(B235_C), *arena<U>(its + 0x3c) = (U)x, *arena<U>(its + 0x40) = (U)z, *arena<uint8_t>(its + 0x54) = (uint8_t)r.range(0, 1);
    const U area[] = {(U)x, (U)z, (U)(x + wide), (U)(z + deep)};
    for (U k = 0; k < 4; k++) *arena<U>(its + 0xc + k * 4) = area[k];
    if (r.range(0, 4) == 0) *arena<U>(its + 0x44) = 0xff, *arena<U>(its + 0x48) = 0xff, *arena<U>(its + 0x4c) = 0, *arena<U>(its + 0x50) = 0;
    else {
        const int a = r.range(0, wide), b = r.range(0, deep);
        *arena<U>(its + 0x44) = (U)(x + a), *arena<U>(its + 0x48) = (U)(z + b), *arena<U>(its + 0x4c) = (U)(x + r.range(a, wide)), *arena<U>(its + 0x50) = (U)(z + r.range(b, deep));
    }
    for (U k = 0; k < 25; k++) *arena<float>(B235_C + k * 16) = (float)x + r.real(-2, 14), *arena<float>(B235_C + k * 16 + 4) = (float)z + r.real(-2, 14), *arena<U>(B235_C + k * 16 + 8) = (U)r.range(-1, 9), *arena<U>(B235_C + k * 16 + 12) = (U)r.range(-1, 2);
}
// which way to face in the water
static U __thiscall b235_over(U self, U x, U z, float *level, U how) { h6_note<0x93e7d0>(self, x, z, how), *level = dev_next() % 4 ? *arena<float>(IC_SELF + 0x3a4) : rpx_float(); return (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static void __thiscall b235_square_at(U self, U x, U z, uint8_t *column, uint8_t *row) { h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)dev_next(), *row = (uint8_t)dev_next(); }
static void __thiscall b235_around(U *self, U column, U row, U from, U to) { dev_note(0x7b03e0, column), dev_note(0x7b03e0, row), dev_note(0x7b03e0, from), dev_note(0x7b03e0, to), ((uint8_t *)self)[0x3c] = (uint8_t)(dev_next() % 4 == 0); }
static void __thiscall b235_waters(U self, U a, U b, U c) { h6_note<0x947720>(self, a, b, c), rpv_global(0x133a270) = ic_p(B235_A); }
static void b235_faces(Rng &r) {
    b233_begin(r, 0), b235_land(r), *arena<U>(0x60) = ic_p(0x100), au_floats(r, 0x100, 0x10c, 9), rpv_global(0x133a270) = aspen_or_none(r, B235_A), rpv_global(0x12f4634) = aspen_or_none(r, B235_B);
    au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 30), au_floats(r, IC_SELF + 0x3a4, IC_SELF + 0x3b4, 4);
}
// what a part covers
static uint8_t b235_kept[0x40000];
static U __cdecl b235_room(U size) { return dev_note(0xbcdfd0, size), (U)(uintptr_t)b235_kept; }
static void __thiscall b235_locked(U self, U *to, U a, U b, U c) { h6_note<7004573>(self, a, b, c), to[0] = *arena<U>(0x80), to[1] = ic_p(B235_C); }
static void __thiscall b235_cut_to(U *list, int many) { U all = 0; for (int k = 0; k < many; k++) all = all * 31 + ((const uint8_t *)(uintptr_t)list[0])[k]; dev_note(0x5b9b20, (U)many), dev_note(0x5b9b20, all), list[0] = dev_next(); }
static void __thiscall b235_box(U self, int *to) { h6_note<7004574>(self); for (U k = 0; k < 6; k++) dev_note(7004574, (U)to[k]), to[k] = (int)(dev_next() % 20) - 9; }
static U __fastcall b235_turned(float *to, U how) { dev_note(0x85cb30, how); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static void b235_cover(Rng &r) {
    b233_begin(r, 1), b235_land(r), arena<U>(0x60)[1] = ic_p(B235_A), *arena<U>(0x80) = (U)r.range(0, 3) * 4;
    rpq_table(B235_A + 0x40, B235_T, {{0x1c, (void *)b235_box}, AUV(0x80, 7004575, AuAny, AuW, AuIn<1>)}), rpv_global(0x13d0db8) = ic_p(B235_F);
    rpq_table(B235_F, B235_T + 0x100, {AUV(0xc8, 7004576, AuAny, AuW, AuW), AUV(0x2c, 7004577, AuAny, AuW), AUV(0x3c, 7004578, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x34, 7004579, AuAny, AuW), AUV(0xb8, 7004580, AuAny, AuW, AuW, AuIn<16>), AUV(0x50, 7004581, AuAny, AuW), AUV(0x30, 7004582, AuAny, AuW)});
    ic_self(0x40) = ic_p(B235_B), ic_self(0x54) = aspen_id(r), rpq_table(B235_B + 0x80, B235_T + 0x200, {{0x18, (void *)b235_locked}});
    for (U k = 0; k < 0x1000; k += 4) *arena<U>(B235_C + k) = r.range(0, 99) < 3 ? r.next() : 0x10000u * (U)r.range(0, 3);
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
            {0x80ef60, b235_line, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {B235_TEXTS, B235_LAND}, {0x1311650}, 60000},
            {0x8dbd00, b235_corners, b233_one, {}, {}, 20000},
            {0x7e45c0, b235_bone, b233_one, {{0x868000, (void *)b235_moves}, AU(861050, AuAny, AuW, AuW)}, {}, 20000},
            {0x5a85b0, b235_pose, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, {{0x4c5460, (void *)&b235_place<0x4c5460>}, AU(5a7300, AuAny, AuW, AuW), AU(561240, AuAny, AuW, AuW), {0x50e6a0, (void *)b235_place_in}}, {}, 20000},
            {0xcdca90, b235_opening, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]) & 0xff; }, {{0x466b30, (void *)b235_cut}}, b235_opening_globals(), 40000},
            {0x9e4e60, b235_plate, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U, U, U, U, U))fn)(0, 0, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, {B233_CARD}, {0x13d0db8, 0x13d0e34}, 20000},
            {0x678f10, b235_row, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, {AU(6afaf0, AuAny, AuW, AuIn<4>)}, {0x12f81fc}, 60000},
            {0x6b17b0, b235_beside, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF + 4), *arena<U>(0x60)), 0u; }, {AU(6adb60, AuAny, AuW, AuOut<4>), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6afc20, AuAny, AuW), AUF(68f640, AuUpTo<1>, AuW, AuW, AuW, AuW), {0x6b0d50, (void *)willow_into}, AU(6ad600, AuAny, AuW), {0x6af460, (void *)willow_resized}, AU(6ae130, AuAny, AuW), AU(6ae2f0, AuAny, AuW), AU(a1f860, AuAny, AuW, AuW)}, {0x1342708, 0x12f83f0}, 60000},
            {0x99e490, b235_dragged, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF + 0xd4), *arena<U>(0x60)), 0u; }, {AU(99c2a0, AuAny, AuW, AuOut<2>, AuIn<2>), AU(989080, AuUpTo<4>, AuW), AU(98a670, AuUpTo<4>, AuW), {0x99c360, (void *)b235_free}, AU(6b1330, AuAny, AuW, AuW, AuW), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(690b70, AuAny, AuW, AuIn<2>, AuW)}, {0x12f83f0, 0x13413b0}, 40000},
            {0xc66dd0, b235_scroll, b233_one, {B235_TEXTS, {0xbcf850, (void *)nb_text_from}, {0xc66d30, (void *)b235_filler}, AU(c62670, AuAny, AuW, AuIn<4>), AU(c66010, AuAny, AuW), AU(c5e270, AuAny, AuW, AuW), AU(c62700, AuAny, AuW, AuIn<2>, AuIn<4>), AU(c62290, AuAny, AuW, AuIn<4>)}, {0x13e6d00}, 40000},
            {0xa8a6c0, b235_mix, b233_one, {B235_TEXTS, {0xbd0490, (void *)re_empty}, {0xaa0250, (void *)b235_kind}, AU(a893b0, AuUpTo<4>, AuW), {0xa8a040, (void *)b235_named}, AU(a89f30, AuAny, AuW)}, {0x13cdfe4}, 40000},
            {0x71dfb0, b235_path, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]) & 0xff; }, {B235_LAND, AUC(440fd0, AuAt<B235_B>), AU(43ffb0, AuYes, AuW, AuW), AUC(708520, AuAt<B235_C>), AU(71be20, B233Seldom, AuW, AuW, AuW, AuW, AuW), {0x8bcf80, (void *)&b235_levels<0x8bcf80, 2>}, AUF(71c670, AuNo, AuB, AuB, AuW, AuW), AU(71c730, AuMaybe<B235_A>, AuW, AuW, AuW, AuW, AuW), {0x71da80, (void *)b235_edges}, AUC(436770, AuAt<B235_D>), {0x93da00, (void *)&b235_levels<0x93da00, 3>}, AU(71c040, B233Seldom, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUC(491140, AuAt<B235_E>), AU(b9a780, AuNo, AuW, AuW, AuW, AuW, AuW)}, {0x1306194, 0x1311650}, 100000},
            {0x717840, b235_button, b233_two, {B235_LAND, AU(716c30, AuAny, AuW, AuW), AU(717400, AuAny, AuW), AU(716290, AuAny, AuW, AuW), AU(715170, AuAny, AuW), AUC(40a010, AuAt<B235_E>), AU(7158f0, AuMaybe<B235_D>, AuW, AuW), AU(41b040, AuMaybe<B235_C + 0x100>, AuW), AU(717050, AuAny, AuW, AuW), AU(714f30, AuAny, AuW), AU(70f680, AuAny, AuW, AuW, AuW)}, {0x13063bc, 0x130638c, 0x13063a0, 0x1311650}, 60000},
            {0xac0b70, b235_sprays, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF + 0x40), *arena<U>(0x60)), 0u; }, {B235_LAND, AUC(425920, AuAt<B235_D>), AUC(444090, AuAt<B235_B>), AU(abf250, AuAny, AuW, AuW, AuW, AuW, AuW), AU(9fe2a0, AuAny, AuW, AuW), AU(9fea10, AuUpTo<9>, AuW, AuW, AuW), AU(9fc8f0, AuAt<B235_E>, AuW, AuW), AU(9fc910, AuAny, AuW, AuW, AuW), AU(9fc980, AuAny, AuW, AuW)}, {0x13cdfe4, 0x1106c54, 0x1103b6c, 0x1311650}, 40000},
            {0x7c53e0, b235_faces, [](void *fn) { const float f = ((float(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); return *(const U *)&f; }, {B235_TEXTS, B235_LAND, {0x93e7d0, (void *)b235_over}, {0x947720, (void *)b235_waters}, AUF(7b05e0, AuFloat, AuW, AuW, AuW), {0x8bcc90, (void *)b235_square_at}, {0x7b03e0, (void *)b235_around}, AU(48c5d0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW), AU(4882d0, AuAny, AuW), AU(48a400, AuFirst, AuW)}, {0x1311650, 0x133a270, 0x12f4634}, 60000},
            {0x5b9c60, b235_cover, b233_two, {B235_LAND, {0xbcdfd0, (void *)b235_room}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0x85cb30, (void *)b235_turned}, AU(bfc470, AuAt<B235_B + 0x80>, AuW), {0x5b9b20, (void *)b235_cut_to}, AU(be6970, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x1311650}, 150},
        });
    }
#endif
