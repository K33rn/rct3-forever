// More of the larger ones (forever/src/rewrite/repeats_zzzzzzzzzzb.cpp).
#if EQUIV_PART == 1
enum : U { B233_A = 0x14000, B233_B = 0x15000, B233_C = 0x16000, B233_D = 0x17000, B233_T = 0x17800, B233_E = 0x18000, B233_F = 0x19000 };
static void b233_begin(Rng &r, U args) { strewn_args(r, args), *arena<U>(0x2c) = 0x8000; }
static U b233_one(void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }
static U b233_two(void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }
static U b233_alone(void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; }
static void b233_small(Rng &r, U from, U to, int most) { for (U at = from; at < to; at += 4) *arena<float>(at) = (float)r.range(-most, most); }   // (often the same as another)
// what the card draws from: buffers and a shape, opened or not
static void b233_card(U at, U opens) {
    rpq_table(at, B233_T, {AUV(0, 7004535, AuAny, AuW, AuW), {8, (void *)opens}, AUV(0xc, 7004536, AuAny, AuW)}), *arena<uint16_t>(at + 4) = (uint16_t)(1 + dev_next() % 2);
}
struct B233Seldom { typedef U T; static U out(U) { return dev_next() % 12 == 0; } };
struct B233Seldom4 { typedef U T; static U out(U) { return dev_next() % 4 ? 0 : dev_next() | 1; } };
static U __thiscall b233_opened(U self, U from, U many, U how) { return h6_note<7004537>(self, from, many, how), dev_next() % 9 || *arena<U>(0x74) ? self - ic_p(0) == B233_E ? ic_p(0x8000) : ic_p(0xa000) : 0; }
static U __fastcall b233_vertices(U many, U format, U how) { return h6_note<0xbec340>(many, format, how), b233_card(B233_E, (U)(uintptr_t)b233_opened), ic_p(B233_E); }
static U __fastcall b233_numbers(U many, U how) { return h6_note<0xbffb60>(many, how), b233_card(B233_E + 0x40, (U)(uintptr_t)b233_opened), ic_p(B233_E + 0x40); }
static U __fastcall b233_shape(U what, U corners, U numbers, U many, U a, U b, U c, U d, U e, U f) {
    for (U v : {what, corners, numbers, many, a, b, c, d, e, f}) dev_note(0xbe8fe0, v);
    return rpq_table(B233_E + 0x80, B233_T + 0x100, {AUV(4, 7004538, AuAny, AuW)}), *arena<uint16_t>(B233_E + 0x84) = (uint16_t)(1 + dev_next() % 2), ic_p(B233_E + 0x80);
}
#define B233_CARD {0xbec340, (void *)b233_vertices}, {0xbffb60, (void *)b233_numbers}, {0xbe8fe0, (void *)b233_shape}, AU(cd63a0, AuAny, AuW, AuW, AuB)
static void b233_screen() { rpv_global(0x13d0db8) = ic_p(B233_F), rpq_table(B233_F, B233_T + 0x200, {AUV(0x44, 7004539, AuAny, AuW, AuW), AUV(0xb0, 7004540, AuAny, AuW, AuW, AuW)}); }
// a tile's outline
static void b233_outlined(Rng &r) {
    b233_begin(r, 0), nt_handles(), arena<U>(0x60)[0] = ic_p(B233_D), sweetflag_kind(r, 0x13ce3f8, B233_A), tarragon_ref(r, IC_SELF + 0x17c, 0, B233_A);
    ic_self(0x120) = (U)(r.range(0, 9) == 0), *arena<uint8_t>(IC_SELF + 0x20c) = (uint8_t)(r.range(0, 9) == 0), *arena<U>(B233_A + 0xc0) = ic_p(B233_B);
    for (U k = 0; k < 0x140; k++) *arena<U>(B233_B + k * 4) = r.range(0, 7) ? ic_p(B233_C + (U)r.range(0, 5) * 8) : 0;
    for (U k = 0; k < 6; k++) *arena<U>(B233_C + k * 8) = (U)r.range(0, 4), *arena<U>(B233_C + k * 8 + 4) = ic_p(B233_C + 0x100 + k * 0x90);
    au_floats(r, B233_C + 0x100, B233_C + 0x500, 3);
    for (U k = 0; k < 4; k++) *arena<uint8_t>(IC_SELF + 0x118 + k) = (uint8_t)(r.range(0, 5) ? r.range(0, 3) << 6 | r.range(0, 4) << 3 | r.range(r.range(0, 9) ? 1 : 0, r.range(0, 9) ? 6 : 7) : 0);
    if (r.range(0, 7) == 0) ic_self(0x118) = 0;
}
// ways on
static void b233_ways(Rng &r) {
    b233_begin(r, 0), nt_handles(), arena<U>(0x60)[0] = ic_p(B233_D), arena<U>(0x60)[1] = ic_p(B233_C);
    sweetflag_kind(r, 0x13ce3bc, B233_A), *arena<U>(B233_B) = *arena<U>(B233_A);
    *arena<uint8_t>(B233_C + 0x20) = (uint8_t)(r.range(0, 1) | (r.next() & 0xf0)), *arena<uint8_t>(B233_C + 0x21) = (uint8_t)(r.range(0, 2) ? r.range(0, 8) : 4);
    for (U at : {(U)IC_SELF, (U)B233_A, (U)B233_B}) {
        apt_byte(r, at + 0xe8, 1), apt_byte(r, at + 0x110, 1), *arena<U>(at + 0x120) = (U)r.range(1, 2), *arena<U>(at + 0x124) = (U)r.range(0, 3), *arena<U>(at + 0x134) = (U)r.range(0, 2);
        for (U k = 0; k < 14; k++) *arena<int8_t>(at + 0xfd + k) = (int8_t)r.range(r.range(0, 3) ? 0 : -2, 1);
        for (U k = 0; k < 20; k++) *arena<uint8_t>(at + 0xe9 + k) = (uint8_t)r.next();
    }
    for (U k = 0; k < 14; k++) *arena<int8_t>(IC_SELF + 0xfd + k) = (int8_t)r.range(-2, 1);
    ic_self(0x108) = ic_p(B233_F), ic_self(0x10c) = (U)r.range(0, 5) * 3, *arena<U>(0x60) = ic_p(B233_D);
    for (U k = 0; k < 18; k++) {
        const U object = r.range(0, 5) ? r.range(0, 1) ? B233_A : B233_B : 0;
        tarragon_ref(r, B233_F + k * 0x1c, object == B233_A ? 0 : object ? 1 : 2, object);
    }
}
static void __thiscall b233_reached(U self, GermanderPlace place, U way, U is_apart, U cost) {
    h6_note<0xaab930>(self, place.words[0], place.words[1], place.words[2], place.words[6], place.words[7] & 0xff, place.words[8] & 0xffff, way, is_apart & 0xff, cost);
    dev_note(0xaab930, place.words[5] == (U)(uintptr_t)&place.words[1]), germander_unlink(&place.words[3]);
}
// a piece of track drawn
static U __fastcall b233_slope(const U *place) { for (U k : {0u, 1u, 4u, 5u, 6u, 8u, 9u, 10u, 12u, 13u, 14u}) dev_note(0xbc54e0, place[k]); return dev_next() % 3 ? dev_next() % 2 * 4 : 5; }
static U *__thiscall b233_stands(U piece, U *to, U which) { h6_note<0x5cfd40>(piece, which & 0xff); for (U k = 0; k < 3; k++) *(float *)&to[k] = rpx_float(); return to; }
static U *__thiscall b233_kind(U *its, const U *place, U further, U distance, U light, const U *at, U more) {
    h6_note<0x59f270>(h6_at(its), further, distance, light, at[0], at[1], at[2], more & 0xff);
    for (U k : {0u, 1u, 4u, 5u, 6u, 8u, 9u, 10u, 12u, 13u, 14u}) dev_note(0x59f270, place[k]);
    return its[0] = ic_p(B233_T + 0x300), *(float *)&its[0x14] = (float)(dev_next() % 6), *(float *)&its[0x15] = (float)(dev_next() % 6), its;
}
static void b233_piece(Rng &r) {
    b233_begin(r, 1), arena<U>(0x60)[1] = r.range(0, 9) ? ic_p(B233_A) : ic_p(B233_A), ic_self(4) = ic_p(B233_C), *arena<U>(B233_C + 4) = (U)r.range(0, 9) * 4, apt_byte(r, IC_SELF + 0xc, 1), ic_self(0x24) = ic_p(B233_C + 0x40), ic_self(0x28) = ic_p(B233_C + 0x80);
    au_floats(r, IC_SELF + 0x30, IC_SELF + 0x3c, 50), ic_self(0x54) = r.range(0, 1) ? ic_p(B233_D) : 0, au_floats(r, B233_D + 0x50, B233_D + 0x54, 9), apt_byte(r, IC_SELF + 0x58, 1), ic_self(0x9c) = ic_p(B233_C + 0xc0);
    for (U k = 0; k < 10; k++) *arena<U>(B233_C + 0xc0 + k * 4) = (U)r.range(0, 2);
    *arena<U>(B233_A + 8) = ic_p(B233_B), *arena<U>(B233_A + 0x34) = (U)r.range(0, 1) * r.next(), *arena<U>(B233_A + 0x3c) = (U)r.range(0, 1) * r.next();
    *arena<U>(B233_B + 0x10) = r.range(0, 3) ? r.next() : 0x52, *arena<U>(B233_B + 0xe4) = (U)r.range(2, 4), *arena<U>(B233_B + 0x170) = (U)r.range(0, 1) * r.next();
    if (r.range(0, 5)) {   // (most are as they are wanted)
        const U *const want = arena<U>(B233_C + 0xc0);
        U &ways = *arena<U>(B233_B + 0x1c);
        const auto set = [&](U bit, U from) { ways = (ways & ~(1u << bit)) | (U)(want[from] == 1) << bit; };
        set(1, 3), set(3, 4), set(12, 5), set(24, 6);
        *arena<U>(B233_C + 0xe0) = !(*arena<U>(B233_B + 0x18) & 0x400000 && *arena<U>(B233_B + 0xe4) >= 3 && *arena<U>(B233_B + 0x170));
    }
    U *const list = arena<U>(B233_C + 0x80);
    const U many = (U)r.range(0, 7);
    list[0] = (U)r.range(1, 5), list[1] = ic_p(B233_E), list[2] = 0x20, list[3] = many;
    float total = 0;
    for (U k = 0; k < many; k++) *arena<U>(B233_E + k * 4) = ic_p(B233_E + 0x100 + k * 0x90), total += (float)r.range(0, 3), *arena<float>(B233_E + 0x150 + k * 0x90) = total - 1, *arena<float>(B233_E + 0x154 + k * 0x90) = 1;
    *arena<void *>(B233_T + 0x300) = (void *)&au_this<7004541, AuAny, AuW, AuW>;
}
// the line around points
static void b233_points(Rng &r) {
    b233_begin(r, 0), arena<U>(0x60)[0] = ic_p(B233_D), ic_self(0xc) = (U)r.range(0, 11), ic_self(0x10) = ic_p(B233_A);
    if (r.range(0, 1)) b233_small(r, B233_A, B233_A + 0xc0, 4);
    else au_floats(r, B233_A, B233_A + 0xc0, 50);
}
// a side divided
static void b233_side(Rng &r) {
    b233_begin(r, 0), b233_small(r, B233_A, B233_A + 0x40, 9), rpv_global(0x13113b8) = ic_p(B233_B), b233_small(r, B233_B, B233_B + 0x40, 9);
    for (U k = 0; k < 10; k++) arena<U>(0x60)[k] = r.next();
}
static U b233_divided(void *fn) {
    const U *a = arena<U>(0x60);
    return ((void(__fastcall *)(void *, void *, void *, void *, U, U, U, U, U, U, U, U, U, U))fn)(arena<void>(B233_A), arena<void>(B233_A + 0x10), arena<void>(B233_A + 0x20), arena<void>(B233_A + 0x30), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]), 0u;
}
static void b233_marks(U at, std::vector<const U *> all) { for (const U *one : all) for (U k = 0; k < 3; k++) dev_note(at, one[k]); }
static U __fastcall b233_square(const U *p, const U *q, const U *s, const U *t, U a, U b, U c, U d, U e, U f, U g, U h, U i) { b233_marks(0x8be610, {p, q, s, t}); for (U v : {a, b, c, d, e, f, g, h, i}) dev_note(0x8be610, v); return dev_next(); }
static U __fastcall b233_triangle(const U *p, const U *q, const U *s, U a, U b, U c, U d, U e, U f, U g, U h, U i, U j) { b233_marks(0x8be510, {p, q, s}); for (U v : {a, b, c, d, e, f, g, h, i, j}) dev_note(0x8be510, v); return dev_next(); }
struct B233Some { typedef U T; static U out(U) { return 1 + dev_next() % 4; } };
// a line
static void b233_line(Rng &r) {
    b233_begin(r, 0), *arena<U>(0x74) = 1, rc_noise(r, 0x8000, 0x8200), au_floats(r, IC_SELF + 0x50, IC_SELF + 0x58, 9), *arena<float>(0x60) = r.range(0, 2) ? r.real(-9, 9) : *arena<float>(IC_SELF + 0x50), *arena<float>(0x64) = r.range(0, 2) ? r.real(-9, 9) : *arena<float>(IC_SELF + 0x54);
    *arena<float>(IC_SELF + 0x70) = r.range(0, 2) ? r.real(0, 4) : (float)r.range(-1, 0), apt_byte(r, IC_SELF + 0x1a8, 2), apt_byte(r, IC_SELF + 0x1a9, 1), rpq_table(IC_SELF, B233_T + 0x280, {AUV(0x44, 7004542, AuAny, AuW, AuW)});
}
// the land asked
static U __thiscall b233_squares(U self, U *to) { h6_note<7004543>(self); for (U k = 0; k < 4; k++) dev_note(7004543, to[k]); return to[0] = dev_next() % 6 - 1, to[1] = dev_next() % 6 - 1, to[2] = to[0] + dev_next() % 4, to[3] = to[1] + dev_next() % 4, dev_next(); }
static U __thiscall b233_heights(U self, U x, U z, float *low, float *high) { return h6_note<7004544>(self, x, z), *low = (float)(dev_next() % 9) / 4, *high = *low + (float)(dev_next() % 5) / 4 - 0.25f, (dev_next() & ~0xffu) | (dev_next() % 7 != 0); }
static void b233_land(Rng &r) {
    b233_begin(r, 0), rpv_global(0x10edc68) = (U)(r.range(0, 15) != 0) * r.next(), rpv_global(0x13ce668) = ic_p(0x1a000);
    rpq_table(IC_SELF, B233_T, {{0x44, (void *)&au_this<7004545, B233Seldom, AuW>}, {0x1c, (void *)b233_squares}, {0x20, (void *)b233_heights}});
    *arena<U>(B233_A + 0x2c) = r.next(), *arena<U>(B233_A + 0x54) = ic_p(B233_B), *arena<uint8_t>(B233_B + 4) = (uint8_t)r.range(1, 6), *arena<uint8_t>(B233_B + 5) = (uint8_t)r.range(1, 6), *arena<U>(B233_B + 0x24) = ic_p(B233_C);
    for (U k = 0; k < 36; k++) for (U n = 0; n < 6; n++) { const U at = B233_C + k * 0x18 + n * 4; if (n < 4) *arena<float>(at) = (float)r.range(0, 9) / 4; else *arena<U>(at) = r.range(0, 3) ? 0 : ic_p(B233_D + (U)r.range(0, 9) * 0x10); }
    for (U k = 0; k < 40; k++) *arena<float>(B233_D + k * 4) = (float)r.range(0, 9) / 4;
}
static U __fastcall b233_may(U x, U z, const U *was, const U *is) { h6_note<0x8fb1f0>(x & 0xff, z & 0xff, *arena<uint8_t>(0x1b079)); for (U k = 0; k < 4; k++) dev_note(0x8fb1f0, was[k]), dev_note(0x8fb1f0, is[k]); return (dev_next() & ~0xffu) | (dev_next() % 9 != 0); }
static U __thiscall b233_water(U self, U x, U z, float *level, uint8_t *is) { return h6_note<0x93dbf0>(self, x, z, *arena<uint8_t>(0x1b079)), *level = rpx_float(), *is = (uint8_t)dev_next(), dev_next() % 9 == 0; }
// a shadow's rectangles
static void b233_shadow(Rng &r) {
    b233_begin(r, 0);
    const U many = (U)r.range(1, 7), which = (U)r.range(0, (int)many - 1);
    ic_self(0x40) = ic_p(B233_A), ic_self(0x44) = ic_p(B233_B), ic_self(0x48) = many;
    b233_small(r, IC_SELF + 8, IC_SELF + 0x18, 9);
    if (r.range(0, 1)) *arena<float>(IC_SELF + 8) = *arena<float>(IC_SELF + 0xc) = 9, *arena<float>(IC_SELF + 0x10) = *arena<float>(IC_SELF + 0x14) = -9;
    au_floats(r, IC_SELF + 0x34, IC_SELF + 0x40, 90), apt_byte(r, IC_SELF + 0x30, 1), apt_byte(r, IC_SELF + 0x31, 1), ic_self(0x28) = aspen_or_none(r, B233_F), ic_self(0x2c) = aspen_or_none(r, B233_F + 0x40);
    for (U k = 0; k < many; k++) {
        b233_small(r, B233_A + k * 0x1c, B233_A + k * 0x1c + 0x10, 9), *arena<U>(B233_A + k * 0x1c + 0x14) = k & 1, *arena<U>(B233_A + k * 0x1c + 0x18) = k >> 1, *arena<U>(B233_B + k * 4) = k;
        *arena<U>(B233_D + (k & 1) * 0x100 + (k >> 1) * 12 + 8) = k;
    }
    for (U k = many; --k;) std::swap(*arena<U>(B233_B + k * 4), *arena<U>(B233_B + (U)r.range(0, (int)k) * 4));
    if (r.range(0, 9) == 0) *arena<U>(B233_B + (U)r.range(0, (int)many - 1) * 4) = which + 20;
    arena<U>(0x60)[0] = which & 1, arena<U>(0x60)[1] = which >> 1;
    *arena<U>(B233_C) = ic_p(B233_C + 0x200);
    for (U k = 0; k < 2; k++) *arena<U>(B233_C + 0x208 + k * 0x10) = ic_p(B233_D + k * 0x100);
    for (U at : {0x8cu, 0x5cu}) *arena<U>(B233_C + at) = ic_p(B233_E + at * 8), *arena<U>(B233_C + at + 8) = (U)r.range(0, 4), *arena<U>(B233_C + at + 4) = (U)r.range(0, 5);
}
// things in one shape
static void b233_together(Rng &r) {
    b233_begin(r, 0), b233_screen(), *arena<U>(0x74) = (U)r.range(0, 1), rc_noise(r, 0x8000, 0xc000);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(B233_A), a[1] = (U)r.range(0, 5), ic_self(0x58) = r.next(), ic_self(0x5c) = r.next();
    for (U k = 0; k < 5; k++) {
        const U thing = B233_A + 0x100 + k * 0x100, mesh = B233_C + k % 3 * 0x40;
        *arena<U>(B233_A + k * 4) = ic_p(thing), au_floats(r, thing + 0x20, thing + 0x60, 9), *arena<U>(thing + 0x6c) = ic_p(mesh), *arena<float>(thing + 0x8c) = r.range(0, 2) ? r.real(0, 1) : (float)r.range(-1, 2), *arena<U>(thing + 0xa0) = (U)r.range(0, 5);
        *arena<U>(mesh + 0x18) = (U)r.range(0, 5), *arena<U>(mesh + 0x1c) = (U)r.range(0, 4) * 3 + (U)(r.range(0, 4) == 0), *arena<U>(mesh + 0x20) = ic_p(B233_D + k % 3 * 0x100), *arena<U>(mesh + 0x24) = ic_p(B233_C + 0x200 + k % 3 * 0x100);
    }
    for (U k = 0; k < 0x600; k += 0x24) if (k / 0x100 * 0x100 + 0x24 <= 0x600) au_floats(r, B233_D + k, B233_D + k + 0x18, 9);
    for (U k = 0; k < 3; k++) au_floats(r, B233_D + k * 0x100, B233_D + k * 0x100 + 0xb4, 9);
}
// a sound's script
static U __thiscall b233_sound(U *its, U sound, U whose, U near_by, U far_off, U more) {
    h6_note<0x82a3d0>(h6_at(its), sound, whose, near_by, far_off, more);
    for (U k = 0; k < 0x1c; k++) its[k] = dev_next();
    its[2] = (U)(uintptr_t)its, its[6] = ic_p(B233_F), its[9] = dev_next() % 4, *(float *)&its[0xd] = rpx_float(), *(float *)&its[0x10] = rpx_float(), ((uint8_t *)its)[0x1d] = (uint8_t)(dev_next() % 2);
    return (U)(uintptr_t)its;
}
static float __cdecl b233_luck() { dev_note(0x475180, 1); return (float)(dev_next() % 1000) / 1000; }
static void __thiscall b233_stopped(U *self) { dev_note(0x82a6e0, h6_at(self)); }
static void b233_script(Rng &r) {
    b233_begin(r, 0), *arena<float>(0x60) = r.range(0, 5) ? r.real(0, 2) : 0;
    ic_self(0) = ic_p(B233_A), *arena<U>(B233_A) = 4, *arena<U>(B233_A + 4) = ic_p(B233_A + 0x40), ic_self(4) = aspen_or_none(r, B233_A + 0x80), b233_small(r, B233_A + 0x80, B233_A + 0x88, 2), ic_self(8) = (U)r.range(0, 3);
    for (U k = 0; k < 5; k++) *arena<U>(B233_A + 0x40 + k * 4) = r.range(0, 3) ? r.next() : 0;
    b233_small(r, IC_SELF + 0xc, IC_SELF + 0x28, 4), b233_small(r, 0x1a000, 0x1a100, 4);
    const U many = (U)r.range(0, 3), head = IC_SELF + 0x28, tail = IC_SELF + 0x34;   // (the list: its start, its things, its end)
    U before = head;
    *arena<U>(head) = ic_p(tail), *arena<U>(head + 4) = 0, *arena<U>(tail) = 0;
    for (U k = 0; k < many; k++) {
        const U its = B233_B + k * 0x80;
        *arena<U>(before) = ic_p(its), *arena<U>(its + 4) = ic_p(before), *arena<U>(its + 8) = ic_p(its), *arena<uint8_t>(its + 0x1c) = (uint8_t)r.range(0, 2), *arena<U>(its + 0x18) = ic_p(B233_F + k * 0x80), *arena<U>(its + 0x24) = (U)r.range(0, 3), au_floats(r, its + 0x30, its + 0x50, 4);
        before = its;
    }
    *arena<U>(before) = ic_p(tail), *arena<U>(tail + 4) = ic_p(before);
    for (U k = 0; k < 4; k++) rpv_global(0x12f0168 + k * 4) = (U)(r.range(0, 2) == 0), *(float *)(uintptr_t)(0x10edd40 + k * 4) = r.real(0, 2);
    *(float *)0x10f079c = r.real(0, 9), *(float *)0x10f07a0 = r.real(0, 9);
    U *to = arena<U>(B233_C);
    ic_self(0x40) = r.range(0, 7) ? ic_p(B233_C) : 0;
    float time = *arena<float>(IC_SELF + 0xc) - 1;
    for (U k = 0; k < 6; k++) {
        *(float *)to++ = time += (float)r.range(0, 2) / 2;
        const U does = k == 5 ? 0 : (U)r.range(k < 2 ? 1 : 0, 5);
        *to++ = does;
        if (does == 3 || does == 4) *(float *)to++ = (float)r.range(0, 4), *(float *)to++ = time + (float)r.range(-2, 2);
    }
}
static const std::vector<U> B233_SOUNDS = {0x12f0168, 0x12f016c, 0x12f0170, 0x12f0174, 0x10edd40, 0x10edd44, 0x10edd48, 0x10edd4c, 0x10f079c, 0x10f07a0};
// squares laid on the land
template <U AT> static U __thiscall b233_corners(U self, float *to, U x, U z) { h6_note<AT>(self, x & 0xff, z & 0xff); for (U k = 0; k < 16; k++) if (k % 4 != 3) to[k] = rpx_float(); return dev_next(); }
static void b233_laid(Rng &r) {
    b233_begin(r, 0), b233_screen(), *arena<U>(0x74) = (U)r.range(0, 1), rc_noise(r, 0x8000, 0xc000);
    const U many = (U)r.range(-1, 6);
    ic_self(4) = ic_p(B233_A), ic_self(0xc) = many, ic_self(0x18) = r.range(0, 9) ? ic_p(B233_B) : 0;
    for (U k = 0; k < 6; k++) *arena<U>(B233_A + k * 0x14) = (U)r.range(-1, 4), *arena<U>(B233_A + k * 0x14 + 4) = (U)r.range(-1, 4), au_floats(r, B233_A + k * 0x14 + 8, B233_A + k * 0x14 + 0x10, 9), *arena<float>(B233_A + k * 0x14 + 0x10) = r.real(0.5f, 4);
    *arena<uint16_t>(B233_B + 0x30) = 1, *arena<U>(B233_B + 0x34) = ic_p(B233_B + 0x40), *arena<U>(B233_B + 0x40) = ic_p(B233_B + 0x50), *arena<U>(B233_B + 0x50) = ic_p(B233_B + 0x60);
    *arena<U>(B233_C + 0x2c) = r.next(), *arena<U>(B233_C + 0x54) = ic_p(B233_D), rpq_table(B233_D, B233_T + 0x300, {{0x2c, (void *)&b233_corners<7004546>}, {0x30, (void *)&b233_corners<7004547>}}), *arena<uint8_t>(B233_D + 4) = (uint8_t)r.range(1, 5), *arena<uint8_t>(B233_D + 5) = (uint8_t)r.range(1, 5);
}
static U __thiscall b233_looks(U, const U *picture, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *, const uint8_t *) { return dev_note(0x431070, *picture), dev_next(); }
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
            {0xab16c0, b233_outlined, b233_one, {AU(a90b00, AuAny, AuW, AuW, AuW, AuB)}, {0x13ce3f8}, 40000},
            {0xaba730, b233_ways, b233_two, {AU(ab6050, AuAny, AuW), AU(ab8210, AuAny, AuW), {0x805750, (void *)ra_no_handle}, {0x805700, (void *)nt_handle}, AU(8055c0, AuAny, AuW, AuB), {0xaab930, (void *)b233_reached}}, {0x13ce3bc}, 40000},
            {0x5a05c0, b233_piece, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {AU(5cfb10, AuYes, AuW, AuW), AU(bd1880, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(bc4760, AuYes, AuW), {0xbc54e0, (void *)b233_slope}, {0x5cfd40, (void *)b233_stands}, {0x59f270, (void *)b233_kind}, {0xbcdfc0, (void *)re_alloc}, AU(be82b0, B233Seldom4, AuW, AuW), AU(59f320, AuAny, AuW, AuW, AuW, AuW), AU(5a0380, AuAny, AuW, AuW, AuW, AuW, AuW), AU(be8230, AuAny, AuW, AuW, AuW), AUF(59eca0, AuAny, AuW, AuW, AuW, AuW), AU(59ffa0, AuAny, AuW, AuW)}, {}, 60000},
            {0x938030, b233_points, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {}, 40000},
            {0x8c0680, b233_side, b233_divided, {AUF(8c0170, B233Some, AuW, AuX), {0x8be610, (void *)b233_square}, {0x8be510, (void *)b233_triangle}}, {0x13113b8}, 30000},
            {0xbd44d0, b233_line, [](void *fn) { return ((void(__thiscall *)(void *, float, float))fn)(AU_SELF, *arena<float>(0x60), *arena<float>(0x64)), 0u; }, {B233_CARD}, {}, 30000},
            {0x847870, b233_land, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; }, {AUC(40a090, AuAt<B233_A>), AU(800860, AuAny, AuW), {0x8fb1f0, (void *)b233_may}, AUC(436770, AuAny), {0x93dbf0, (void *)b233_water}}, {0x10edc68, 0x13ce668}, 40000},
            {0x812110, b233_shadow, b233_two, {AUC(436030, AuAt<B233_C>), AU(80ff10, AuFloat, AuW, AuW, AuW), AU(80ebb0, AuAny, AuW, AuW), AU(80f610, AuAny, AuW, AuW)}, {}, 40000},
            {0x978970, b233_together, b233_two, {B233_CARD}, {0x13d0db8}, 20000},
            {0x82e8f0, b233_script, [](void *fn) { return ((void(__thiscall *)(void *, float, U))fn)(AU_SELF, *arena<float>(0x60), *arena<U>(0x64)), 0u; }, {AU(47cba0, AuAny, AuW), AUC(bce000, AuAny, AuW), {0x82a6e0, (void *)b233_stopped}, {0x82a3d0, (void *)b233_sound}, {0xbcdfc0, (void *)re_alloc}, AU(ce4770, AuAny, AuW, AuW), {0x475180, (void *)b233_luck}}, B233_SOUNDS, 40000},
            {0x90ba10, b233_laid, b233_alone, {B233_CARD, AUC(40a090, AuAt<B233_C>), AU(800860, AuAny, AuW), {0x431070, (void *)b233_looks}}, {0x13d0db8}, 20000},
        });
    }
#endif
