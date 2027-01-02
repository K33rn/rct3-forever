// More of the larger ones (forever/src/rewrite/repeats_zzzzzzzzzzg.cpp).
#if EQUIV_PART == 1
// one of the game's pictures or files by its name, and its end
template <U AT> static U *__thiscall b238_named(U *room, U name, U kinds, U how) { h6_note<AT>(name, kinds, how & 0xff); room[2] = name == 0xf43078 ? ic_p(B235_B) : name == 0xf4308c ? ic_p(B235_A) : ic_p(B235_C); return room; }
static void __fastcall b238_ended(void *) { dev_note(0xbd1880, 1); }
#define B238_NAMED {0x41cb90, (void *)&b238_named<0x41cb90>}, {0x403f30, (void *)&b238_named<0x403f30>}, {0xbd1880, (void *)b238_ended}
static U b238_hash(long double v) { U w[3] = {}; __builtin_memcpy(w, &v, 10); return w[0] ^ w[1] * 31 ^ (w[2] & 0xffff) * 977; }
// two shares
static void __fastcall b238_writer(U room) { dev_note(0x699ea0, room), rpv_global(0x12f84c8) = ic_p(B235_E); }
static U __thiscall b238_line(U self, const U *from, U many, const U *colour) { h6_note<0x695e80>(self, from[0], from[1], many, colour[0]); return ic_p(0x200 + (*arena<U>(0x1f0))++ * 0x10); }
static void b238_shares(Rng &r) {
    b233_begin(r, 0), rpv_global(0x12f84c8) = aspen_or_none(r, B235_E), *arena<U>(0x1f0) = 0, au_floats(r, 0x100, 0x110, 50), *arena<U>(B235_A + 0xc) = ic_p(B235_D), *arena<U>(B235_B + 0xc) = ic_p(B235_D + 0x40), au_floats(r, B235_D, B235_D + 0x80, 20);
    U *const a = arena<U>(0x60);
    *(float *)&a[0] = r.real(-0.3f, 1.3f), *(float *)&a[1] = r.range(0, 3) ? r.real(-0.3f, 1.3f) : *(float *)&a[0], a[3] = ic_p(0x100), a[4] = ic_p(0x108);
}
// a guest falling
static float b238_near(float off) { return *arena<float>(0x1f0) + (float)((int)(dev_next() % 41) - 20) * off; }
static void b238_stands() { if (dev_next() % 4 == 0) ic_self(0x190) = dev_next() % 3; }
static U __thiscall b238_path(U self, const U *there, float *height) { h6_note<0x71b370>(self, there[0], there[1], there[2]); return dev_next() % 3 ? (*height = b238_near(0.02f), 1 + dev_next() % 3) : 0; }
static void __thiscall b238_next(U self, U what, U more) { h6_note<0x7cd220>(self, what, more), b238_stands(); }
static void __fastcall b238_up(U self) { dev_note(0x7d56d0, self), b238_stands(); }
static float __thiscall b238_top(U self, const U *there) { h6_note<0xab1f20>(self, there[0], there[1], there[2]); return b238_near(0.03f); }
static U __thiscall b238_water(U self, U x, U z, float *height, U how) { h6_note<0x93e7d0>(self, x, z, how); *height = b238_near(0.03f); return (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static float __fastcall b238_stand_in(U a, U b, U c) { dev_note(0x7b05e0, a), dev_note(0x7b05e0, b), dev_note(0x7b05e0, c); return (float)(dev_next() % 9) / 20; }
static void b238_falls(Rng &r) {
    b233_begin(r, 0), b237_land(r), *arena<float>(0x60) = r.real(0, 0.15f), b237_near_land(r, IC_SELF + 0x80, IC_SELF + 0x88), *arena<float>(IC_SELF + 0x84) = *arena<float>(0x1f0) = r.real(-0.3f, 0.3f);
    for (U k = 0; k < 64; k++) for (U n = 0; n < 4; n++) *arena<float>(B235_L + 0x100 + k * 0x18 + n * 4) = r.real(-0.4f, 0.4f);
    ic_self(0x194) = (U)r.range(0, 1), ic_self(0x190) = r.range(0, 5) ? 2 : 1, *arena<float>(IC_SELF + 0x39c) = r.real(0, 5.2f), ic_self(0x3d4) = (U)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0x120) = (uint8_t)r.range(0, 2);
    rpv_global(0x13cdfe4) = r.next(), *arena<U>(B235_D + 0x134) = (U)r.range(-1, 1);
}
// a tool moved
static void __thiscall b238_under(U self, U pointer, uint8_t *x, uint8_t *z, U *level, U *colour, U found, U is_kept) {
    h6_note<0xa91e70>(self, pointer, *x, *z, *level, *colour, found, is_kept & 0xff);
    if (dev_next() % 3 == 0) *x = (uint8_t)(dev_next() % 9);
    if (dev_next() % 3 == 0) *z = (uint8_t)(dev_next() % 9);
    if (dev_next() % 3 == 0) *level = dev_next() % 30;
    if (dev_next() % 3 == 0) *colour = dev_next() % 3;
}
static void b238_tool(Rng &r) {
    b233_begin(r, 1), b237_land(r), *arena<U>(0x60) = ic_p(0x100), au_floats(r, 0x100, 0x108, 90), rpv_global(0x13429a8) = ic_p(B235_C), *arena<U>(B235_C + 0x48) = aspen_or_none(r, B235_D), rpv_global(0x12f83f0) = ic_p(B235_E), au_floats(r, B235_E + 0x7c, B235_E + 0x8c, 90);
    for (U at : {B235_C + 0x200u, (U)B235_D}) { au_floats(r, at + 0x140, at + 0x14c, 1); if (r.range(0, 6) == 0) *arena<U>(at + 0x140) = *arena<U>(at + 0x148) = 0; }
    rpv_global(0x13cdf88) = (U)r.range(-9, 30), rpv_global(0x13cdfe4) = r.next(), rpv_global(0x12f56d8) = (U)r.range(-9, 30), rpv_global(0x10f24fc) = r.next(), rpv_global(0x10f2500) = (U)r.range(0, 4);
    for (U at : {0x1dcu, 0x1e0u, 0x114u, 0x211u, 0x12cu}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)r.range(0, 1);
    *arena<uint8_t>(IC_SELF + 0x1f0) = (uint8_t)r.range(0, 9), *arena<uint8_t>(IC_SELF + 0x1f1) = (uint8_t)r.range(0, 9), au_floats(r, IC_SELF + 0x130, IC_SELF + 0x13c, 30), ic_self(0x140) = (U)r.range(0, 4), ic_self(0x144) = (U)r.range(-1, 3), ic_self(0x148) = (U)r.range(0, 3), ic_self(0x198) = aspen_or_none(r, B235_A), ic_self(0x1e8) = (U)r.range(-9, 30);
    ic_self(0x218) = ic_p(B235_B), rpq_table(B235_B + 0x10, B235_T, {AUV(4, 7004601, AuAny, AuW, AuOutW<3>, AuW)});
}
static void __thiscall b238_line_from(U self, U x, U y, float *from, float *ahead) {
    h6_note<0xcd79c0>(self, x, y, *(U *)&from[3], *(U *)&ahead[3]);
    for (U k = 0; k < 3; k++) from[k] = rpx_float(), ahead[k] = rpx_float();
    if (dev_next() % 5 == 0) ahead[1] = 0;
}
// a path joined on
static void __thiscall b238_ends(U self, float *to, U row, U column, U side) { h6_note<0x71da80>(self, row & 0xff, column & 0xff, side & 0xff); const float level = (float)(int)*arena<U>(B235_F + 0x2c); for (U k = 0; k < 4; k++) to[k] = level + (float)((int)(dev_next() % 17) - 8) / 4; }
static void __thiscall b238_levels(U self, U x, U z, float *low, float *high) { h6_note<0x8bcf80>(self, x & 0xff, z & 0xff), *low = (float)(dev_next() % 9) / 4, *high = *low + (float)(dev_next() % 13) / 4; }
static void __fastcall b238_not_there(U its) { dev_note(0x714120, its), *arena<uint8_t>(its - ic_p(0)) = 0; }
static void b238_joint(Rng &r) {
    b233_begin(r, 1), b237_land(r), *arena<U>(0x60) = ic_p(B235_F), rpv_global(0x13063f0) = 0, rpv_global(0x1306224) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    const auto link = [](U a, U b) { *arena<U>(a) = ic_p(b), *arena<U>(b + 4) = ic_p(a); };
    link(B235_F + 0x18, 0x140), link(0x140, B235_F + 0x18), link(0x160, 0x170), link(0x170, 0x160), *arena<U>(B235_B + 0x20) = ic_p(0x160);
    rpq_table(B235_F + 0x10, B235_T, {AUV(0, 7004602, AuAny, AuW)}), *arena<U>(B235_F + 0x14) = ic_p(B235_B + 0x40), *arena<uint8_t>(B235_F) = (uint8_t)r.range(0, 1), *arena<U>(B235_F + 0x2c) = (U)r.range(-5, 9);
    tarn_class<0x10e00>(r, B235_A, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7;
    ic_self(0x150) = (U)r.range(0, 6), ic_self(0x160) = (r.next() & 0x3ffff00) | (U)r.range(0, 7), ic_self(0x164) = (r.next() & 0x3ffff00) | (U)r.range(0, 7), *arena<float>(IC_SELF + 0x20c) = r.real(-60, 60), ic_self(0x2f0) = (U)r.range(-3, 5);
    for (U k = 0; k < 4; k++) *arena<uint8_t>(IC_SELF + 0x168 + k * 12) = (uint8_t)(r.range(0, 1) * 7), ic_self(0x16c + k * 12) = (U)r.range(-5, 9), ic_self(0x170 + k * 12) = (U)r.range(0, 5);
}
// a piece of music
static void b238_music(Rng &r) {
    b233_begin(r, 0), ic_self(0xd4) = ic_p(B235_A), ic_self(0xe0) = ic_p(B235_A + 0x100), *arena<U>(B235_A + 0x270) = ic_p(B235_A + 0x300), *arena<U>(B235_A + 0x458) = ic_p(B235_A + 0x500);
    const U tracks[4] = {B235_C, B235_C + 0x200, B235_C + 0x400, B235_C + 0x600};
    const U where[4] = {0xfc, 0x108, 0x110, 0x11c};
    const int bars = r.range(1, 5), many = r.range(1, 6);
    float all = 0;
    for (U k = 0; k < 6; k++) *arena<float>(B235_B + k * 4) = r.real(0.3f, 2), all += (int)k < bars ? *arena<float>(B235_B + k * 4) : 0;
    *arena<U>(B235_A + 8) = (U)many, *arena<U>(B235_A + 0xc) = ic_p(B235_A + 0x20);
    for (U k = 0; k < 8; k++) *arena<U>(B235_A + 0x20 + k * 4) = ic_p(B235_E + k * 0x200);
    for (U k = 0; k < 4; k++) {
        ic_self(where[k]) = ic_p(tracks[k]);
        *arena<float>(tracks[k] + 0xdc) = all, *arena<U>(tracks[k] + 0xe0) = (U)bars, *arena<U>(tracks[k] + 0xe8) = ic_p(B235_B), *arena<U>(tracks[k] + 0xf4) = (U)r.range(0, 4), *arena<U>(tracks[k] + 0xf8) = (U)r.range(0, 4);
        *arena<U>(tracks[k] + 0xfc) = ic_p(B235_D + k * 0x80), *arena<U>(tracks[k] + 0x100) = ic_p(B235_D + k * 0x80 + 0x40);
        float beat = 0, event = 0;
        for (U n = 0; n < 4; n++) *arena<float>(B235_D + k * 0x80 + n * 4) = beat += r.real(0, all / 3), *arena<float>(B235_D + k * 0x80 + 0x40 + n * 8) = event += r.range(0, 3) ? r.real(0, all / 3) : 0;
    }
}
// a model kept up
static void __thiscall b238_animated(U self, U *to, U its, const U *how) { h6_note<0xbbd140>(self, its, how[0] & 0xffff, how[1], how[2], how[3], how[4], how[5]); if (to) *to = dev_next() % 4 ? ic_p(B235_E) : 0; }
static void b238_model(Rng &r) {
    b233_begin(r, 0), ic_self(0xa8) = r.range(0, 9) ? 1 : 0, ic_self(4) = ic_p(B235_A), ic_self(8) = (U)r.range(0, 4), ic_self(0xa4) = ic_p(B235_B), *arena<U>(B235_B + 4) = ic_p(B235_B + 0x40), *arena<U>(B235_B + 0x48) = (U)r.range(2, 5), *arena<U>(B235_B + 0x4c) = ic_p(B235_B + 0x80), *arena<U>(B235_B + 0x50) = ic_p(B235_B + 0xc0);
    au_floats(r, B235_B + 8, B235_B + 0x14, 3), au_floats(r, IC_SELF + 0x40, IC_SELF + 0x4c, 50), *arena<uint8_t>(IC_SELF + 0x51) = (uint8_t)r.range(0, 2), ic_self(0xa0) = (U)r.range(-1, 3), rpv_global(0x10f2958) = (r.next() & ~0xffu) | (U)r.range(0, 1), *arena<U>(B235_D + 0x78) = r.next();
    for (U k = 0; k < 6; k++) *arena<U>(B235_B + 0x80 + k * 4) = r.range(0, 3) ? r.next() | 1 : 0, *arena<float>(B235_B + 0xc0 + k * 4) = r.real(0.5f, 9);
    for (U k = 0; k < 4; k++) {
        const U its = B235_A + k * 0x14, holder = B235_A + 0x100 + k * 4;
        *arena<U>(its) = (U)r.range(0, 5), *arena<float>(its + 4) = r.real(0, 9), *arena<float>(its + 8) = r.range(0, 1) ? r.real(0, 1) : 0, *arena<U>(its + 0xc) = (U)r.range(0, 1), *arena<U>(holder) = r.range(0, 2) ? ic_p(B235_E + 0x100) : 0;
        *arena<U>(its + 0x10) = *arena<float>(its + 8) > 0 && r.range(0, 1) ? 0 : ic_p(holder);
    }
}
// squares made level
static void __fastcall b238_turned(U x, U z, U a, U b, U *column, U *row, U way, U plan) { for (U its : {x, z, a, b, way, plan}) dev_note(0x8275d0, its); const U grid = B235_L + 0x80; *column = dev_next() % (*arena<uint8_t>(grid + 4) + 1u), *row = dev_next() % (*arena<uint8_t>(grid + 5) + 1u); }
static void __thiscall b238_widened(U self, uint8_t *a, uint8_t *b, uint8_t *c, uint8_t *d) { h6_note<0x8bcff0>(self, *a, *b, *c, *d), *a = (uint8_t)dev_next(), *b = (uint8_t)dev_next(), *c = (uint8_t)dev_next(), *d = (uint8_t)dev_next(); }
static void b238_level(Rng &r) {
    b233_begin(r, 9), b237_land(r);
    U *const a = arena<U>(0x60);
    a[0] = r.next(), a[1] = r.next(), a[2] = (U)r.range(0, 3), *(float *)&a[3] = r.real(-9, 9), a[4] = ic_p(B235_A), a[5] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    *arena<U>(B235_A + 4) = r.next(), *arena<U>(B235_A + 0x10) = (U)r.range(0, 4), *arena<U>(B235_A + 0x14) = (U)r.range(0, 4), *arena<U>(B235_A + 0x18) = ic_p(B235_B);
    rpq_table(B235_L + 0x80, B235_T, {AUV(0xc, 7004603, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)});
}
// a way wandered
static void __thiscall b238_room(U *list, U many) { h6_note<0x7e5350>((U)(uintptr_t)list, many), list[0] = ic_p(B235_D), list[1] = 2; }
static void __thiscall b238_longer(U *list, U many) { h6_note<0x417a20>((U)(uintptr_t)list, many), list[1] = many > 64 ? 3 : many; }
static U __thiscall b238_can_go(const U *step, U *next, uint8_t *kind, uint8_t *b, uint8_t *turn, U grid, U within, U who, U how, U more) {
    for (U k = 0; k < 5; k++) dev_note(0x7e55d0, step[k]);
    h6_note<0x7e55d0>(*kind, *b, *turn, grid, within, who, how, more);
    *kind = (uint8_t)(dev_next() % 2), *next = *kind ? (dev_next() & 0xffff0000u) | dev_next() % *arena<uint8_t>(B235_L + 0x85) << 8 | dev_next() % *arena<uint8_t>(B235_L + 0x84) : ic_p(B235_A + dev_next() % 4 * 0x100);
    return (dev_next() & ~0xffu) | (dev_next() % 4 != 0);
}
static float __cdecl b238_chance() { dev_note(0x475180, 1); return (float)(dev_next() % 100) / 100; }
static void __thiscall b238_way_longer(U *way, U many) { h6_note<0x7e5110>((U)(uintptr_t)way, many), way[0] = ic_p(B235_E); }
static void b238_wander(Rng &r) {
    b233_begin(r, 10), b237_land(r), rc_noise(r, B235_E, B235_E + 0x100), rc_noise(r, B235_D, B235_D + 0x100), rpv_global(0x130a4c8) = (U)r.range(0, 5), rpv_global(0x130a4f4) = r.next(), rpv_global(0x130a4f0) = r.next();
    for (U k = 0; k < 4; k++) *arena<uint8_t>(B235_A + k * 0x100 + 0x88) = (uint8_t)r.range(0, *arena<uint8_t>(B235_L + 0x84) - 1), *arena<uint8_t>(B235_A + k * 0x100 + 0x89) = (uint8_t)r.range(0, *arena<uint8_t>(B235_L + 0x85) - 1), *arena<uint8_t>(B235_A + k * 0x100 + 0x8b) = (uint8_t)r.range(1, 2);
    const bool on_piece = r.range(0, 1);
    *arena<U>(0x100) = on_piece ? ic_p(B235_A) : (r.next() & 0xffff0000u) | (U)r.range(0, *arena<uint8_t>(B235_L + 0x85) - 1) << 8 | (U)r.range(0, *arena<uint8_t>(B235_L + 0x84) - 1);
    *arena<float>(0x108) = r.real(0, 9), *arena<uint8_t>(0x10e) = (uint8_t)r.range(0, 7), *arena<uint8_t>(0x10f) = on_piece ? 2 : 0;
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x180), a[1] = aspen_or_none(r, B235_B), a[3] = ic_p(0x100), a[4] = (r.next() & ~0xffu) | (U)r.range(0, 1), a[5] = (U)r.range(0, 4), a[6] = (U)r.range(0, 8), *(float *)&a[7] = r.real(0.1f, 2), *(float *)&a[8] = r.real(0, 2), a[9] = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
// ways and stops
static U __thiscall b238_many(U self) { dev_note(7004604, self); return *(U *)(uintptr_t)(self + 4); }
template <U AT> static U __thiscall b238_point(U self, float *to, U i, U how) { h6_note<AT>(self, i, how); for (U k = 0; k < 3; k++) to[k] = (float)(dev_next() % 5) / 4; return (U)(uintptr_t)to; }
static U __thiscall b238_place(U self, float *to, U i) { h6_note<7004606>(self, i); for (U k = 0; k < 3; k++) to[k] = (float)(dev_next() % 5) / 4; return (U)(uintptr_t)to; }
static void b238_ways(Rng &r) {
    b233_begin(r, 0), ic_self(0) = ic_p(B235_B), ic_self(0xc) = ic_p(B235_A), *arena<U>(B235_A + 4) = ic_p(B235_A + 0x40), *arena<U>(B235_A + 8) = (U)r.range(0, 4), *arena<U>(B235_A + 0xc) = ic_p(B235_A + 0x200), *arena<U>(B235_A + 0x10) = (U)(r.range(0, 9) ? r.range(0, 5) : r.range(30, 40));
    rpq_table(B235_A, B235_T, {AUV(8, 7004605, AuAny, AuW), {0xc, (void *)b238_place}}), *arena<void *>(B235_T + 8) = (void *)+[](U) -> U { return *arena<U>(B235_A + 0x10); };
    for (U k = 0; k < 5; k++) {
        const U its = k == 4 ? B235_A + 0x200 : B235_A + 0x100 + k * 0x10;
        rpq_table(its, B235_T + 0x80, {{0x20, (void *)b238_many}, {0x24, (void *)&b238_point<7004607>}}), *arena<U>(its + 4) = (U)r.range(0, k == 4 ? 4 : 3);
        if (k < 4) *arena<U>(B235_A + 0x40 + k * 4) = ic_p(its);
        const U stop = B235_B + k * 0x14;
        *arena<U>(stop + 4) = (U)r.range(0, 60), *arena<U>(stop + 0xc) = r.range(0, 3) ? ic_p(B235_C + k * 0x20) : 0;
    }
    rc_noise(r, B235_C, B235_C + 0xa0);
}
// rings of squares
static void b238_rings(Rng &r) {
    b233_begin(r, 0), b237_land(r), ic_self(0) = ic_p(B235_L + 0x80), ic_self(4) = (U)r.range(0, 4), ic_self(8) = ic_p(B235_A);
    const float far_off = r.range(0, 1) ? 12.0f : 60.0f;
    au_floats(r, 0x60, 0x68, far_off);
    if (r.range(0, 9) == 0) *arena<U>(0x60 + (U)r.range(0, 1) * 4) = *arena<U>(B235_L + 0x8c);
    for (U k = 0; k < 4; k++) for (U n = 0; n < 2; n++) { const U many = (U)r.range(1, 9); *arena<U>(B235_A + k * 0x30 + n * 4) = many, *arena<U>(B235_A + k * 0x30 + n * 4 + 8) = r.range(0, 1) ? many : (U)r.range(1, 9); }
    for (U k = 0; k < 4; k++) arena<U>(0x60)[2 + k] = ic_p(0x100 + k * 4);
}
// bytes turned
static void b238_bytes(Rng &r) { b233_begin(r, 0), *arena<U>(0x60) = (U)r.range(0, 9), *arena<float>(0x64) = r.real(0, 1), au_floats(r, B235_A, B235_A + 0x40, 2); }
// a skin
static void b238_skin(Rng &r) {
    b233_begin(r, 0), ic_self(0x10) = ic_p(B235_A), ic_self(0x18) = ic_p(B235_C), ic_self(0x20) = (U)r.range(0, 3), ic_self(0x24) = ic_p(B235_D), ic_self(0x2c) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<U>(B235_A + k * 4) = ic_p(B235_A + 0x100 + k * 0x80), *arena<U>(B235_A + 0x164 + k * 0x80) = ic_p(B235_B + k * 0x40);
    au_floats(r, B235_B, B235_B + 0x100, 3);
    for (U k = 0; k < 3; k++) {
        const U its = B235_C + k * 0x50;
        au_floats(r, its, its + 0xc, 9), *arena<U>(its + 0x10) = (U)r.range(-1, 4), au_floats(r, B235_D + k * 0x30, B235_D + k * 0x30 + 0xc, 1), *arena<U>(B235_D + k * 0x30 + 0x10) = (U)r.range(0, 3);
        for (U n = 0; n < 5; n++) *arena<U>(its + 0x14 + n * 8) = (U)r.range(0, 3), *arena<float>(its + 0x18 + n * 8) = r.real(0, 1);
    }
}
// a place by its keys
static void b238_keys(Rng &r) {
    b233_begin(r, 2);
    const int many = r.range(0, 9);
    const bool is_small = r.range(0, 1);
    ic_self(0) = (U)many | (is_small ? 0x80000000u : 0), ic_self(4) = ic_p(B235_A), *arena<float>(B235_B + 0xf0) = r.range(0, 9) ? r.real(1, 9) : 0;
    float when = r.range(0, 1) ? 0 : r.real(0, 2);
    for (U k = 0; k < 10; k++, when += r.real(0.01f, 1.2f)) {
        if (!is_small) *arena<float>(B235_A + k * 0x10 + 0xc) = when, au_floats(r, B235_A + k * 0x10, B235_A + k * 0x10 + 0xc, 9);
        else *arena<uint16_t>(B235_A + k * 8 + 6) = (uint16_t)(when * 4096);
    }
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[1] = ic_p(B235_B), *(float *)&a[2] = r.real(-3, 20);
}
// a cloth
static void b238_cloth(Rng &r) {
    b233_begin(r, 0), ic_self(0x14) = ic_p(B235_A), ic_self(0x18) = (U)r.range(0, 4), ic_self(0x1c) = (U)r.range(0, 4), ic_self(0x94) = ic_p(B235_C + 0x200);
    au_floats(r, B235_C, B235_C + 0x800, 1);
    if (r.range(0, 9) == 0) for (U k = 0; k < 0x200; k++) *arena<U>(B235_C + k * 4) = 0;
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
            {0x617a00, b238_shares, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]), 0u; }, {B235_TEXTS, B238_NAMED, {0x699ea0, (void *)b238_writer}, AU(6957f0, AuAny, AuW, AuIn<4>, AuW, AuIn<1>, AuW), AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), {0x695e80, (void *)b238_line}}, {0x12f84c8}, 30000},
            {0x7d5f80, b238_falls, b233_one, {B235_LAND, AUC(40a010, AuAt<B235_C>), {0x71b370, (void *)b238_path}, AU(a9f170, AuMaybe<B235_D>, AuW, AuIn<3>), {0xab1f20, (void *)b238_top}, {0x7cd220, (void *)b238_next}, {0x7d56d0, (void *)b238_up}, AUC(436770, AuAt<B235_E>), {0x93e7d0, (void *)b238_water}, {0x7b05e0, (void *)b238_stand_in}}, {0x1311650, 0x13cdfe4}, 60000},
            {0xa92520, b238_tool, b233_one, {B235_LAND, AU(a92360, AuFloat, AuW, AuIn<2>), AU(5f79d0, AuAny, AuW), {0xcd79c0, (void *)b238_line_from}, {0xa91e70, (void *)b238_under}, AU(abff60, AuAny, AuW, AuW, AuW, AuW, AuW), AU(ac0a50, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AUC(436100, AuAt<B235_F>), AU(8dd710, AuAny, AuW), AU(a9f290, AuMaybe<B235_A>, AuW, AuW), AU(843920, AuAny, AuOutW<6>, AuW, AuW, AuW, AuW, AuW, AuW), AU(8dee80, AuAny, AuW, AuIn<6>, AuW, AuW), AU(ac2830, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<3>)}, {0x13429a8, 0x12f83f0, 0x13cdf88, 0x13cdfe4, 0x12f56d8, 0x10f24fc, 0x10f2500, 0x1311650}, 60000},
            {0x7143c0, b238_joint, b233_one, {B235_LAND, {0x714120, (void *)b238_not_there}, AU(713460, AuMaybe<B235_A>, AuW), AU(8055c0, AuAny, AuW, AuW), AU(805700, AuAt<B235_B>, AuW), AU(713080, AuUpTo<2>, AuW), AU(713520, AuUpTo<4>, AuW), AU(713650, AuAny, AuW, AuW), {0x8bcf80, (void *)b238_levels}, AUC(40a010, AuAt<B235_C>), {0x71da80, (void *)b238_ends}, AU(713180, B236Half, AuW, AuB), AU(713f10, AuAny, AuW, AuW)}, {0x13063f0, 0x1306224, 0x1311650}, 60000},
            {0x8854b0, b238_music, b233_alone, {AU(82b320, AuAny, AuW, AuW), AU(8278b0, AuAny, AuW, AuW), AU(8278f0, AuAny, AuW, AuW)}, {}, 60000},
            {0xb83510, b238_model, b233_alone, {B235_TEXTS, B238_NAMED, {0xbbd140, (void *)b238_animated}, AU(bb7650, AuAny, AuW, AuW), AU(bb7630, AuAny, AuW, AuB), AU(bb7670, AuAny, AuW, AuW), AU(bb7660, AuAny, AuW, AuW), AU(bbcf90, AuAny, AuW), AU(bbd020, AuAny, AuW, AuW, AuW), AU(bbbfe0, AuAny, AuW, AuW), AUC(8ea330, AuAt<B235_F>), AU(8ea090, AuMaybe<B235_C>, AuW, AuW), AU(8eb0f0, AuUpTo<9>, AuW, AuIn<4>, AuIn<4>, AuW, AuW, AuW, AuW, AuW), AU(8e8460, AuAny, AuW, AuW, AuW), AU(8e83b0, AuAny, AuW, AuW, AuW), AU(8e81e0, AuAny, AuW, AuW, AuW), AU(8e8140, AuAny, AuW, AuW, AuIn<4>, AuIn<4>), AUC(425920, AuAt<B235_D>), AU(9fb360, AuAny, AuW, AuW, AuIn<4>, AuIn<4>)}, {0x10f2958}, 30000},
            {0x82f120, b238_level, [](void *fn) { const U *a = arena<U>(0x60); return b238_hash(((long double(__fastcall *)(U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5])); }, {B235_LAND, {0x8275d0, (void *)b238_turned}, {0x8bcff0, (void *)b238_widened}, AUF(8fb270, AuAny, AuB, AuB, AuW, AuW)}, {0x1311650}, 30000},
            {0x7e5fa0, b238_wander, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U, U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]) & 0xff; }, {B235_TEXTS, B235_LAND, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x4363d0, (void *)broom_time}, {0x7e5350, (void *)b238_room}, {0x417a20, (void *)b238_longer}, {0x726930, (void *)b237_middle}, AU(7ae680, B236Half, AuW, AuB, AuB), {0x7e55d0, (void *)b238_can_go}, {0x475180, (void *)b238_chance}, {0x7e5110, (void *)b238_way_longer}}, {0x1311650, 0x12f0058, 0x130a194, 0x130a198, 0x130a4c8, 0x130a4d0, 0x130a4d4, 0x130a4f0, 0x130a4f4, 0x130a1a8, 0x130a1b0, 0x130a1b8, 0x130a1c0, 0x130a1c8, 0x130a1d0}, 60000},
            {0x58ee80, b238_ways, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); }, {B235_TEXTS, AU(58ea70, AuAny, AuW), AU(58eb20, AuAny, AuW, AuW)}, {}, 20000},
            {0x8f3750, b238_rings, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, {}, {0x1311650}, 80000},
            {0xccf100, b238_bytes, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U, U, U))fn)(a[0], ic_p(B235_A), a[1], ic_p(B235_B), ic_p(B235_B + 0x40), ic_p(B235_C)), 0u; }, {}, {}, 30000},
            {0xc25b50, b238_skin, b233_alone, {}, {}, 60000},
            {0xc5b220, b238_keys, b236_any3, {}, {}, 80000},
            {0x414770, b238_cloth, b233_alone, {}, {}, 40000},
        });
    }
#endif
