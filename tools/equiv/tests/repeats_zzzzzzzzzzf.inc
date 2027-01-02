// More of the larger ones (forever/src/rewrite/repeats_zzzzzzzzzzf.cpp).
#if EQUIV_PART == 1
static void b237_near_land(Rng &r, U x, U z) { const U grid = B235_L + 0x80; *arena<float>(x) = *arena<float>(grid + 0xc) + r.real(-1, 9) * *arena<float>(grid + 0x14), *arena<float>(z) = *arena<float>(grid + 0x10) + r.real(-1, 9) * *arena<float>(grid + 0x18); }
static void b237_land(Rng &r) {   // (its squares as many to a unit as they are wide)
    b235_land(r);
    const U grid = B235_L + 0x80;
    for (U k = 0; k < 2; k++) *arena<float>(grid + 0x1c + k * 4) = 1 / *arena<float>(grid + 0x14 + k * 4);
    for (U k = 0; k < 64; k++) *arena<U>(B235_L + 0x100 + k * 0x18 + 0x14) = r.range(0, 1) ? 0 : ic_p(B235_L + 0x100 + (U)r.range(0, 63) * 0x18);
}
// trails
static void b237_trails(Rng &r) {
    b233_begin(r, 1), arena<U>(0x60)[0] = ic_p(0x100), *arena<float>(0x10c) = r.real(0, 0.5f), ic_self(8) = ic_p(B235_A);
    U there = 0;
    for (U k = 0; k < 3; k++) {
        const U trail = B235_A + k * 0x1018;
        const int first = r.range(0, 300);
        *arena<uint8_t>(trail) = (uint8_t)r.range(0, 2), there += *arena<uint8_t>(trail) != 0, *arena<int>(trail + 8) = first, *arena<int>(trail + 0xc) = first + r.range(0, 7), *arena<float>(trail + 0x10) = r.real(5, 9), *arena<float>(trail + 0x14) = r.real(0, 2);
        for (int i = first - 1; i < first + 8; i++) { const U at = trail + 0x18 + (U)(i & 0x7f) * 0x20; au_floats(r, at, at + 0x18, 9), *arena<float>(at + 0x18) = *arena<float>(trail + 0x10) - r.real(0, 6); }
    }
    ic_self(0x10) = there;
}
// a skeleton
static void b237_bones(Rng &r) {
    b233_begin(r, 0), au_floats(r, B235_A, B235_A + 0x180, 3), au_floats(r, 0x100, 0x140, 3), ic_self(0) = (U)r.range(0, 6), ic_self(8) = ic_p(B235_B);
    for (U k = 0; k < 6; k++) *arena<U>(B235_B + k * 4) = (U)r.range(-2, 5);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(B235_A), a[1] = ic_p(0x100), a[2] = (U)r.range(0, 4), a[3] = (U)r.range(0, 2);
}
// something laid on the land
static void b237_laid(Rng &r) {
    b233_begin(r, 1), b237_land(r), au_floats(r, B235_A, B235_A + 0x100, 9), au_floats(r, 0x100, 0x140, 9), b237_near_land(r, 0x130, 0x138);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(B235_A), a[1] = ic_p(B235_B), a[2] = (U)r.range(-1, 6), a[4] = ic_p(0x100);
    for (U k = 0; k < 6; k++) *arena<float>(B235_A + k * 0x24) = *arena<float>(0x130) + r.real(-1, 1), *arena<float>(B235_A + k * 0x24 + 8) = *arena<float>(0x138) + r.real(-1, 1);
}
// things settled
static U b237_many;
static void __thiscall b237_found(U tree, U *) { h6_note<0x7b91d0>(tree), rpv_global(0x1306d50) = ic_p(B235_B), rpv_global(0x1306d58) = b237_many; for (U k = 0; k < 5; k++) dev_note(0x7b91d0, rpv_global(0x1306d40 + k * 4)); }
static U __thiscall b237_path(U self, const U *there, float *height) { h6_note<0x71b370>(self, there[0], there[1], there[2], *(U *)height); return dev_next() % 3 ? 0 : (*height = rpx_float(), 1 + dev_next() % 3); }
static void b237_settle(Rng &r) {
    b233_begin(r, 9), b237_land(r), b237_many = (U)r.range(0, 5);
    for (U k = 0; k < 5; k++) {
        const U thing = B235_A + k * 0x100;
        *arena<U>(B235_B + k * 4) = ic_p(thing), rpq_table(thing, B235_T, {AUV(0xd0, 7004593, AuYes, AuW), AUV(0xcc, 7004594, B236Half, AuW, AuW)}), b237_near_land(r, thing + 0x80, thing + 0x88), *arena<float>(thing + 0x84) = r.range(0, 3) ? r.real(-9, 9) : -32768.0f;
        if (k == 3) rpq_table(thing, B235_T + 0x100, {AUV(0xd0, 7004595, AuNo, AuW), AUV(0xcc, 7004600, AuNo, AuW, AuW)});
    }
    for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = (r.next() & ~0xffu) | (U)r.range(0, 7);
}
// a way planned
static void __fastcall b237_begun(U *plan) { for (U k = 0; k < 3; k++) dev_note(0x46f230, plan[k]); plan[3] = 0; }
static U __thiscall b237_planned(U *plan, const U *from, U to) { h6_note<0x46f8e0>(from[0], from[1], to); if (dev_next() % 5) plan[1] = ic_p(B235_C), plan[3] = b237_many; return (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static void __thiscall b237_longer(U *way, U many) { h6_note<0x7e5110>((U)(uintptr_t)way, many), way[0] = ic_p(B235_D); }
static void b237_way(Rng &r) {
    b233_begin(r, 1), b237_land(r), b237_many = (U)r.range(0, 6), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 50), rc_noise(r, B235_D, B235_D + 0x80);
    for (U k = 0; k < 6; k++) b237_near_land(r, B235_C + k * 8, B235_C + k * 8 + 4);
}
// a triangle filled
static void b237_triangle(Rng &r) {
    b233_begin(r, 9), au_floats(r, 0x100, 0x130, 50);
    if (r.range(0, 1)) for (U k = 0; k < 3; k++) *arena<float>(0x104 + k * 0x10) = (float)r.range(-6, 6) * 8;
    if (r.range(0, 9) == 0) for (U k = 0; k < 3; k++) *arena<U>(0x120 + k * 4) = *arena<U>(0x110 + k * 4);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[1] = ic_p(B235_A), a[2] = ic_p(B235_B), a[3] = r.next();
}
// a page moved
static void b237_page(Rng &r) {
    b233_begin(r, 1), rpv_global(0x13e6d00) = ic_p(B235_A), *arena<U>(B235_A + 0x108) = ic_p(B235_B), au_floats(r, B235_C, B235_C + 0x40, 9), au_floats(r, 0x100, 0x108, 50), *arena<U>(0x60) = ic_p(0x100);
    if (r.range(0, 1)) for (U k = 0; k < 16; k++) if (r.range(0, 1)) *arena<U>(B235_C + k * 4) = r.range(0, 1) ? 0 : 0x80000000;
    rpq_table(B235_B, B235_T, {AUV(0xb4, 7004596, AuAt<B235_C>, AuW, AuW), AUV(0xb8, 7004597, AuAny, AuW, AuW, AuIn<16>)});
}
// a mesh changing shape
static void __thiscall b237_time(U self, U times, U many, U *found, float *part) { h6_note<0xbb69e0>(self, times, many), *found = dev_next() % 3, *part = dev_next() % 3 ? (float)(dev_next() % 100) / 99 : 0; }
static void b237_shape(Rng &r) {
    b233_begin(r, 0), ic_self(0x10) = ic_p(B235_A), *arena<U>(B235_A + 0x18) = (U)r.range(0, 7), *arena<U>(B235_A + 0x28) = ic_p(B235_E), *arena<U>(B235_A + 0x38) = r.range(0, 1) ? ic_p(B235_A + 0x100) : 0, *arena<U>(B235_A + 0x48) = ic_p(B235_A + 0x180);
    ic_self(0x3c) = ic_p(B235_A + 0x200), *arena<U>(B235_A + 0x200) = ic_p(B235_A + 0x210), *arena<uint16_t>(IC_SELF + 0x3a) = (uint16_t)r.range(0, 2), *arena<float>(IC_SELF + 0x34) = r.range(0, 2) ? r.real(0, 1) : 0, *arena<float>(IC_SELF + 0x30) = r.range(0, 5) ? r.real(0, 1) : r.range(0, 1) ? 0.01f : 0.0f;
    for (U k = 0; k < 8; k++) *arena<uint16_t>(B235_A + 0x210 + k * 2) = (uint16_t)r.range(0, 9), *arena<uint16_t>(B235_A + 0x100 + k * 4) = (uint16_t)r.range(0, 9), *arena<uint16_t>(B235_A + 0x102 + k * 4) = (uint16_t)r.range(0, 9);
    au_floats(r, B235_E, B235_E + 0x200, 9), au_floats(r, B235_B, B235_B + 0x100, 9);
    for (U k = 0; k < 10; k++) *arena<float>(B235_C + k * 4) = r.range(0, 1) ? r.real(0, 1) : 0, *arena<uint8_t>(B235_D + k) = (uint8_t)r.range(0, 3);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(B235_B), a[1] = ic_p(B235_C), a[2] = ic_p(B235_D);
}
// swingers
static void __thiscall b237_turned(float *v, U axis, U angle) { for (U k = 0; k < 3; k++) dev_note(0xbfb0b0, *(U *)&v[k]); dev_note(0xbfb0b0, axis), dev_note(0xbfb0b0, angle); for (U k = 0; k < 3; k++) v[k] = rpx_float(); }
static void b237_swing(Rng &r) {
    b233_begin(r, 0), *arena<float>(0x60) = r.real(0, 1), rpv_global(0x12f5608) = 0, rpv_global(0x133a380) = r.next(), ic_self(0x3c) = ic_p(B235_A), *arena<U>(B235_A + 0xc) = ic_p(B235_B), tarn_class<0x10e00>(r, B235_B, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7;
    *arena<uint8_t>(B235_B + 0xd4) = (uint8_t)r.range(0, 1), *arena<uint8_t>(B235_C + 0x10) = (uint8_t)(r.range(0, 7) ? 2 | r.next() : 0xfd & r.next()), ic_self(8) = r.next(), *arena<float>(IC_SELF + 0x60) = r.real(0, 8), au_floats(r, IC_SELF + 0x50, IC_SELF + 0x5c, 3);
    ic_self(0x1c) = ic_p(B235_D), ic_self(0x34) = (U)r.range(0, 4), ic_self(0x24) = ic_p(B235_E), ic_self(0x2c) = ic_p(B235_E + 0x100), ic_self(0xc) = ic_p(B235_E + 0x200), ic_self(0x14) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) au_floats(r, B235_D + k * 0x50, B235_D + k * 0x50 + 0x50, 9), *arena<float>(B235_D + k * 0x50 + 0x40) = r.range(0, 4) ? r.real(-2, 2) : 0;
    for (U k = 0; k < 3; k++) *arena<U>(B235_E + 0x200 + k * 12) = (U)r.range(0, 3), *arena<U>(B235_E + 0x204 + k * 12) = (U)r.range(0, 5);
}
// something held
static U __thiscall b237_nearest(U self, const U *from, const U *ahead, float *far_off, const U *kinds, const U *none) {
    h6_note<0x48c300>(self, kinds[0], kinds[1], none[0], none[1]);
    for (U k = 0; k < 4; k++) dev_note(0x48c300, from[k]), dev_note(0x48c300, ahead[k]);
    return *far_off = (float)(dev_next() % 9) / 10, dev_next() % 2 ? ic_p(B235_C) : 0;
}
static U __thiscall b237_on_land(U self, const U *from, const U *ahead, float *far_off, float *to, uint8_t *column, uint8_t *row, uint8_t *more, U how) {
    h6_note<0x8c5360>(self, how & 0xff, *(U *)&to[3]);
    for (U k = 0; k < 4; k++) dev_note(0x8c5360, from[k]), dev_note(0x8c5360, ahead[k]);
    *far_off = (float)(dev_next() % 9) / 10;
    for (U k = 0; k < 3; k++) to[k] = rpx_float();
    return *column = (uint8_t)dev_next(), *row = (uint8_t)dev_next(), *more = (uint8_t)dev_next(), (dev_next() & ~0xffu) | (dev_next() % 2);
}
static void b237_held(Rng &r) {
    b233_begin(r, 1), b235_land(r), *arena<U>(0x60) = ic_p(0x100), rpv_global(0x12f83f0) = ic_p(B235_D), rpv_global(0x10edb60) = (U)r.range(0, 1), rpv_global(0x10edb58) = (U)(r.range(0, 3) == 0);
    au_floats(r, B235_D + 0x7c, B235_D + 0x8c, 90), au_floats(r, 0x100, 0x108, 90), ic_self(8) = ic_p(0x180), *arena<float>(0x180) = r.range(0, 5) ? r.real(0, 2) : 0, au_floats(r, IC_SELF + 0x50, IC_SELF + 0xe0, 9);
}
// a place by an edge
static void __thiscall b237_corners(U self, float *to, U grid) { h6_note<7004598>(self, grid); for (U k = 0; k < 4; k++) { const bool same = dev_next() % 4 == 0; dev_note(7004598, *(U *)&to[k * 4 + 3]); for (U n = 0; n < 3; n++) to[k * 4 + n] = same ? *arena<float>(0x100 + n * 4) : rpx_float(); } }
static U __thiscall b237_middle(U self, float *to) { dev_note(0x726930, self); float *const its = dev_next() % 2 ? to : arena<float>(0x140); for (U k = 0; k < 3; k++) its[k] = rpx_float(); return (U)(uintptr_t)its; }
static void b237_edge(Rng &r) {
    b233_begin(r, 0), b235_land(r), rpq_table(IC_SELF, B235_T, {{0x24, (void *)b237_corners}}), au_floats(r, 0x100, 0x10c, 9);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), *(float *)&a[1] = r.real(-2, 2), a[2] = (U)r.range(0, 3), a[3] = (U)r.range(0, 3);
    if (r.range(0, 9) == 0) a[2 + r.range(0, 1)] = (U)(r.range(0, 1) ? r.range(-2, -1) : r.range(4, 5));
}
// an animal let down
static U __fastcall b237_mixed(U a, U b, U part, float *to) { dev_note(0xb47a30, a), dev_note(0xb47a30, b), dev_note(0xb47a30, part); const U kind = dev_next() % 4; for (U k = 0; k < 3; k++) to[k] = kind ? rpx_float() : 0; if (kind == 1) to[1] = to[2] = 0; return dev_next(); }
static void b237_down(Rng &r) {
    b233_begin(r, 0), *arena<float>(0x60) = r.real(0, 0.3f), rpv_global(0x13ce968) = 0, ic_self(0xa8) = ic_p(B235_A), ic_self(0xb4) = ic_p(B235_B), *arena<U>(B235_B + 0xc) = r.range(0, 5) ? ic_p(B235_C) : 0;
    au_floats(r, B235_A + 0x60, B235_A + 0xa0, 9), au_floats(r, IC_SELF + 0xf0, IC_SELF + 0xfc, 30), *arena<float>(IC_SELF + 0x110) = r.real(0, 20), *arena<float>(IC_SELF + 0x118) = r.real(-20, 20), *arena<float>(IC_SELF + 0x114) = *arena<float>(IC_SELF + 0x118) + r.real(0, 20);
    tarn_class<0x10e00>(r, B235_C, swift_table(0), {AUV(0x20, 7004599, AuAny, AuW, AuW)}, (U)r.range(0, 1), 1);
}
// one taken out
static void __thiscall b237_group(U self, U shape, U clear, U *at) { h6_note<0x88fa10>(self, shape, clear & 0xff), *at = b237_many; }
static void __thiscall b237_taken(U *to, const U *from) { h6_note<0x88d160>((U)(uintptr_t)to, (U)(uintptr_t)from); memcpy(to, from, 0x70); }
static void b237_out(Rng &r) {
    b233_begin(r, 0), ic_self(0x10) = ic_p(B235_A), *arena<U>(B235_A + 0x3b0) = ic_p(B235_B), *arena<U>(B235_A + 0x3b4) = ic_p(B235_B + 0x80), ic_self(0x14) = ic_p(B235_C), ic_self(0x50) = ic_p(B235_D);
    const int many = r.range(1, 5), groups = r.range(1, 5);
    arena<U>(0x60)[0] = (U)r.range(0, many - 1), ic_self(0x18) = (U)many, ic_self(0x54) = (U)groups, b237_many = (U)r.range(0, groups - 1);
    for (U k = 0; k < 5; k++) *arena<uint8_t>(B235_C + k * 0x150) = (uint8_t)r.next(), *arena<U>(B235_C + k * 0x150 + 4) = (U)r.range(0, 9), au_floats(r, B235_C + k * 0x150 + 0x30, B235_C + k * 0x150 + 0x70, 3);
    int end = 0;
    for (U k = 0; k < 6; k++) *arena<U>(B235_D + k * 12 + 8) = (U)(end += r.range(1, 2));
}
// a label
static void __fastcall b237_writer(U room) { dev_note(0x699ea0, room), rpv_global(0x12f84c8) = ic_p(B235_E); }
static void __thiscall b237_more(U *list, U room) { h6_note<0x7518a0>((U)(uintptr_t)list, room), list[0] = ic_p(B235_D), list[1] = room; }
static void b237_label(Rng &r) {
    b233_begin(r, 0), rpv_global(0x12f84c8) = aspen_or_none(r, B235_E), au_floats(r, IC_SELF + 0x10, IC_SELF + 0x58, 9), au_floats(r, 0x100, 0x110, 9), ic_self(0x58) = ic_p(B235_A), *arena<float>(B235_A + 0x188) = r.real(-90, 30), ic_self(0x60) = ic_p(B235_B), *arena<U>(B235_B + 0xc) = ic_p(B235_C), au_floats(r, B235_C + 8, B235_C + 0x10, 40);
    rpv_global(0x13064ec) = (U)r.range(0, 4), rpv_global(0x13064f8) = (U)r.range(0, 4), rpv_global(0x13064f4) = ic_p(B235_D);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[1] = (U)(uintptr_t)re_text("a label");
    for (U k = 0; k < 5; k++) *arena<U>(B235_D + k * 0x40 + 4) = r.range(0, 4) ? (U)(uintptr_t)re_text("before") : (++*(U *)(uintptr_t)a[1], a[1]);
}
// strings of lights
static void __thiscall b237_places(U *list, U many) { h6_note<0x417a20>(many, list[0], list[1]); if (many) list[0] = ic_p(B235_D); list[1] = many; }
static U __thiscall b237_place(U self, float *to, U which, U height) { h6_note<0x417570>(self, which, height); const bool is_small = dev_next() % 5 == 0; for (U k = 0; k < 3; k++) to[k] = is_small ? 0 : rpx_float() / 3; return (U)(uintptr_t)to; }
static void __thiscall b237_lights(U *list, U room) { h6_note<0x417c20>((U)(uintptr_t)list, room), list[1] = room; }
static void b237_strings(Rng &r) {
    b233_begin(r, 0), rpv_global(0x1103c1c) = aspen_or_none(r, B235_E);
    const auto link = [](U a, U b) { *arena<U>(a) = ic_p(b), *arena<U>(b + 4) = ic_p(a); };
    const U many = (U)r.range(0, 3);
    U last = IC_SELF + 0x38;
    for (U k = 0; k < many; k++) {
        const U node = 0x200 + k * 0x10, its = B235_A + k * 0x40;
        link(last, node), last = node, *arena<U>(node + 8) = ic_p(its);
        *arena<U>(its + 0xc) = (U)r.range(0, 4), *arena<U>(its + 0x10) = ic_p(B235_A + 0x200 + k * 0x20), *arena<U>(its + 0x18) = ic_p(B235_B + k * 0x80), *arena<U>(its + 0x20) = (U)r.range(0, 3), *arena<U>(its + 0x24) = ic_p(B235_C + k * 0x600), *arena<U>(its + 0x28) = (U)r.range(0, 20), *arena<U>(its + 0x2c) = (U)r.range(-3, 30);
    }
    link(last, 0x280), *arena<U>(0x280) = 0, link(0x290, 0x2a0), ic_self(0x30) = ic_p(0x290);
}
// sparks
static void __thiscall b237_around(U self, U *to, U how) { h6_note<0x9f7370>(self, how & 0xff); for (U k = 0; k < 4; k++) { dev_note(0x9f7370, to[k * 4 + 3]); for (U n = 0; n < 3; n++) to[k * 4 + n] = dev_next(); } }
static void b237_sparks(Rng &r) {
    b233_begin(r, 0), b233_screen(), rc_noise(r, 0x8000, 0x8200), rc_noise(r, 0xa000, 0xa080), ic_self(0xc) = ic_p(B235_A), ic_self(0x18) = (U)r.range(0, 5);
    for (U k = 0; k < 3; k++) *(float *)(uintptr_t)(0x14002c0 + k * 4) = r.real(-9, 9);
    for (U k = 0; k < 5; k++) {
        const U its = B235_A + k * 0x40;
        *arena<uint8_t>(its) = (uint8_t)r.range(0, 2), au_floats(r, its + 0x10, its + 0x1c, 9);
        if (r.range(0, 6) == 0) for (U n = 0; n < 3; n++) *arena<U>(its + 0x10 + n * 4) = rpv_global(0x14002c0 + n * 4);
        for (U n = 0; n < 4; n++) *arena<float>(its + 0x24 + n * 4) = r.real(0, 1);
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
            {0x9645d0, b237_trails, b233_one, {}, {}, 20000},
            {0xe02b70, b237_bones, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {}, {}, 20000},
            {0x446080, b237_laid, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, {B235_LAND}, {0x1311650}, 40000},
            {0x7bb180, b237_settle, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {B235_LAND, AUC(40a010, AuAt<B235_C>), AU(7b2c80, AuAny, AuW, AuIn<3>, AuIn<3>, AuW), {0x7b91d0, (void *)b237_found}, {0x71b370, (void *)b237_path}, AU(7c31e0, AuAny, AuW, AuW, AuW)}, {0x1306d40, 0x1306d44, 0x1306d48, 0x1306d4c, 0x1306d50, 0x1306d58, 0x1311650}, 40000},
            {0x7cc820, b237_way, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, {B235_TEXTS, B235_LAND, {0x46f230, (void *)b237_begun}, {0x46f8e0, (void *)b237_planned}, {0x7e5110, (void *)b237_longer}}, {0x1311650}, 40000},
            {0x419100, b237_triangle, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {AU(418da0, AuAny, AuW, AuW, AuW, AuW, AuIn<3>, AuW)}, {}, 60000},
            {0xc5df60, b237_page, b233_one, {}, {0x13e6d00}, 20000},
            {0xbb7140, b237_shape, b236_any3, {{0xbb69e0, (void *)b237_time}}, {}, 60000},
            {0x93bd50, b237_swing, b233_one, {AU(93b5f0, AuAny, AuW, AuW), AUC(47dcb0, AuAt<B235_C>), {0xbfb0b0, (void *)b237_turned}, AU(94dec0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x12f5608, 0x133a380}, 30000},
            {0xa606c0, b237_held, b233_one, {B235_LAND, AU(cd79c0, AuAny, AuW, AuW, AuW, AuOut<3>, AuOut<3>), AUC(44cc40, AuAt<B235_E>), {0x48c300, (void *)b237_nearest}, {0x8c5360, (void *)b237_on_land}}, {0x12f83f0, 0x10edb60, 0x10edb58, 0x1311650}, 60000},
            {0x727050, b237_edge, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; }, {B235_LAND, {0x726930, (void *)b237_middle}}, {0x1311650}, 60000},
            {0xb487b0, b237_down, b233_one, {AU(b47ad0, AuAny, AuW), AU(b48060, AuAny, AuW), AU(b44910, AuAt<B235_D>, AuW), AU(b45270, AuAny, AuW, AuW), AU(b81c80, AuAny, AuW, AuW), AU(b46080, AuAny, AuW), AU(869890, AuAny, AuW, AuW, AuW), {0xb47a30, (void *)b237_mixed}, AU(869400, AuAny, AuW, AuIn<16>)}, {0x13ce968}, 40000},
            {0x89f8f0, b237_out, b233_one, {AU(89e620, AuAny, AuW, AuW), {0x88fa10, (void *)b237_group}, {0x88d160, (void *)b237_taken}, AUF(8645c0, AuAny, AuW, AuOut<3>, AuOut<3>)}, {}, 30000},
            {0x751db0, b237_label, b233_two, {B235_TEXTS, {0x699ea0, (void *)b237_writer}, {0x7518a0, (void *)b237_more}, AU(692710, AuAny, AuW, AuOut<2>, AuIn<1>, AuW, AuW, AuW, AuW)}, {0x12f84c8, 0x13064ec, 0x13064f4, 0x13064f8}, 30000},
            {0x4189a0, b237_strings, b233_alone, {B235_TEXTS, AU(800860, AuAny, AuW), {0x417a20, (void *)b237_places}, {0x417570, (void *)b237_place}, {0x417c20, (void *)b237_lights}, AU(430010, AuAt<B235_E>, AuW, AuW, AuW, AuW), AU(431e30, AuAny, AuW), AU(431f00, AuAny, AuW, AuW, AuIn<3>), AU(4300f0, AuAny, AuW, AuW, AuW), AU(430f70, AuAny, AuW, AuW)}, {0x1103c1c}, 15000},
            {0x9f79f0, b237_sparks, b233_alone, {B233_CARD, {0x9f7370, (void *)b237_around}, AU(435a40, AuAny, AuOutW<4>, AuW), AUF(9f75f0, AuAny, AuW, AuIn<4>, AuIn<3>, AuW, AuIn<4>, AuW)}, {0x13d0db8, 0x14002c0, 0x14002c4, 0x14002c8}, 30000},
        });
    }
#endif
