// Larger ones on their own (forever/src/rewrite/repeats_zzzzzzzzzv.cpp).
#if EQUIV_PART == 1
enum : U { KNAPWEED_A = 0x16000, KNAPWEED_B = 0x17000, KNAPWEED_C = 0x18000, KNAPWEED_D = 0x19000 };
template <U AT, class... A> static U __stdcall knapweed_com(U its, A... rest) { return h6_note<AT>(its, rest...), dev_next(); }
template <U AT, class... A> static U __stdcall knapweed_works(U its, A... rest) { return h6_note<AT>(its, rest...), dev_next() % 5 ? 0 : dev_next() | 1; }
// a film
static U __stdcall knapweed_placed(U its, const U *place, U how, U none, U none_too) { return h6_note<7004458>(its, place[0], place[1], how, none, none_too), dev_next(); }
static U __stdcall knapweed_happened(U its, U *what, U *one, U *two, U none) { return h6_note<7004459>(its, none), *what = dev_next() % 3, *one = dev_next(), *two = dev_next(), dev_next() % 3 ? dev_next() % 2 * 0x40001 : dev_next() | 0x80000000; }
static U __thiscall knapweed_longer(U *list, U room) { return h6_note<0x475a30>((U)(uintptr_t)list, room), list[1] = room, dev_next(); }
static void knapweed_film(Rng &r) {
    strewn_args(r, 0), au_floats(r, IC_SELF + 0x1c, IC_SELF + 0x20, 1), *arena<float>(IC_SELF + 0x20) = (const float[]){0, 1, -1, 0.9995f, -0.9995f, r.real(-1.3f, 1.3f), r.real(-1, 1), r.real(-1, 1)}[r.range(0, 7)];
    *(float *)(uintptr_t)0x10eca08 = r.range(0, 5) ? r.real(0, 1.2f) : 1;
    if (!r.range(0, 5)) *arena<float>(IC_SELF + 0x1c) = 0.001f;
    for (U k = 0; k < 4; k++) ic_self(0x30 + k * 4) = k == 3 || r.range(0, 7) ? ic_p(KNAPWEED_A + k * 0x40) : 0;
    rpq_table(IC_SELF, swift_table(0), {AUV(8, 7004460, AuAny, AuW), AUV(0xc, 7004461, AuAny, AuW)});
    rpq_table(KNAPWEED_A, swift_table(1), {{0x1c, (void *)&knapweed_com<7004462>}, {0x20, (void *)&knapweed_com<7004463>}}), rpq_table(KNAPWEED_A + 0x40, swift_table(2), {{0x1c, (void *)&knapweed_com<7004464, U>}, {0x24, (void *)&knapweed_com<7004465, U>}});
    rpq_table(KNAPWEED_A + 0x80, swift_table(3), {{0x38, (void *)knapweed_placed}}), rpq_table(KNAPWEED_A + 0xc0, swift_table(4), {{0x20, (void *)knapweed_happened}, {0x30, (void *)&knapweed_com<7004466, U, U, U>}});
    *arena<uint8_t>(IC_SELF + 0x50) = (uint8_t)(r.range(0, 4) == 0), ic_self(0x7c) = ic_p(KNAPWEED_B), ic_self(0x84) = (U)r.range(0, 5), ic_self(0x80) = ic_self(0x84) + (U)r.range(0, 2);
    for (U k = 0; k < 5; k++) *arena<U>(KNAPWEED_B + k * 8) = (U)r.range(0, 5), *arena<U>(KNAPWEED_B + 4 + k * 8) = *arena<U>(KNAPWEED_B + k * 8) == 4 ? h6_v(r.real(-3, 900)) : r.next();
}
// spots
static U __stdcall knapweed_question(U card, U what, U *to) { return h6_note<7004467>(card, what), *to = ic_p(KNAPWEED_D), dev_next() % 5 ? 0 : dev_next() | 1; }
static U __thiscall knapweed_held(U held, U from, U many, U how) { return h6_note<7004468>(held, from, many, how), dev_next() % 6 ? ic_p(KNAPWEED_C) : 0; }
static void knapweed_spots(Rng &r) {
    strewn_args(r, 0), feverfew_screen(r), *arena<U>(0x2c) = 0x8000, *arena<U>(swift_table(1) + 8) = (U)(uintptr_t)&knapweed_held;
    rpq_table(IC_SELF, swift_table(4), {AUV(0x34, 7004469, AuAny, AuW), AUV(0x44, 7004470, AuAny, AuW, AuW), AUV(0x50, 7004471, AuAny, AuW), AUV(0xb0, 7004472, AuAny, AuW, AuW, AuW)});
    *arena<U>(KNAPWEED_A) = ic_p(KNAPWEED_A + 0x100), *arena<U>(KNAPWEED_A + 0x100 + 0x1d8) = (U)(uintptr_t)&knapweed_question, rpq_table(KNAPWEED_D, swift_table(5), {{0x18, (void *)&knapweed_works<7004473, U>}});
    *arena<uint8_t>(IC_SELF + 0x4c1) = (uint8_t)(r.range(0, 9) == 0), *arena<uint8_t>(IC_SELF + 0x4c3) = (uint8_t)(r.range(0, 9) == 0), ic_self(0x24c) = ic_p(KNAPWEED_A), ic_self(0x4d0) = (U)r.range(1, 900), ic_self(0x4d4) = (U)r.range(1, 900);
    for (U k = 0; k < 4; k++) {
        const U spot = IC_SELF + 0x514 + k * 0x54, at = KNAPWEED_B + k * 0x100;
        au_floats(r, spot + 8, spot + 0x14, 1), *arena<uint8_t>(spot + 0x1c) = (uint8_t)(r.range(0, 5) != 0);
        for (U i = 0; i < 3; i++) *arena<U>(spot + 0x34 + (i == 2 ? 0x18 : i * 8)) = ic_p(at + i * 0x10), *arena<U>(at + i * 0x10) = ic_p(at + 0x40 + i * 0x20), *arena<U>(at + 0x48 + i * 0x20) = ic_p(at + 0x40 + i * 0x20), *arena<U>(at + 0x4c + i * 0x20) = ic_p(KNAPWEED_D);
        *arena<U>(at + 0x18) = ic_p(at + 0x60);
        if (r.range(0, 1)) *arena<U>(at + 0x10) = 0;
    }
}
// stepping over
static U __thiscall knapweed_whose(U squares, U column, U row) { return h6_note<0x4948d0>(squares, column, row), dev_next() % 12 == 0 ? dev_next() % 3 : column == *arena<U>(0x60) && row == *arena<U>(0x64) ? *arena<U>(0x80) : ~0u; }
template <U AT> static U __thiscall knapweed_so(U squares, U column, U row) { return h6_note<AT>(squares, column, row), (dev_next() & ~0xffu) | (dev_next() % 9 != 0); }
static float __thiscall knapweed_height(U squares, U column, U row) { return h6_note<0x492ed0>(squares, column, row), dev_next() % 3 ? -fabsf(rpx_float()) : dev_next() % 2 ? 0 : rpx_float(); }
static void knapweed_step(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 6), rpv_global(0x12f468c) = r.range(0, 5) ? ic_p(KNAPWEED_A) : 0;
    const U across = (U)r.range(3, 6), along = (U)r.range(3, 6), column = (U)r.range(r.range(0, 5) ? 1 : 0, (int)across - 2 + (r.range(0, 5) == 0)), row = (U)r.range(r.range(0, 5) ? 1 : 0, (int)along - 2 + (r.range(0, 5) == 0));
    U *const a = arena<U>(0x60);
    a[0] = column, a[1] = row, a[2] = r.range(0, 7) ? 1u << r.range(0, 3) : (U)r.range(0, 10), *arena<U>(0x80) = (U)r.range(r.range(0, 5) ? 0 : -1, 2);
    ic_self(0x64) = across, ic_self(0x68) = along, ic_self(0x6c) = ic_p(KNAPWEED_B), *arena<U>(KNAPWEED_A + 8) = 6, *arena<U>(KNAPWEED_A + 0x10) = ic_p(KNAPWEED_A + 0x100), *arena<U>(KNAPWEED_A + 0x30) = ic_p(KNAPWEED_A + 0x200);
    for (U k = 0; k < 36; k++) {
        *arena<U>(KNAPWEED_B + k * 0x18) = r.range(0, 7) ? ~0u : (U)r.range(0, 1), *arena<U>(KNAPWEED_B + k * 0x18 + 4) = r.range(0, 9) ? 2 : (U)r.range(0, 3);
        *arena<uint16_t>(KNAPWEED_A + 0x100 + k * 2) = (uint16_t)((r.range(0, 5) ? 0x280 : r.range(0, 0x3ff)) | (r.next() & 0xfd7f & (r.range(0, 1) ? 0xfd7f : 0))), *arena<float>(KNAPWEED_A + 0x200 + k * 4) = r.range(0, 7) ? 0 : r.real(-1, 1);
    }
    *arena<U>(KNAPWEED_B + (across * row + column) * 0x18) = *arena<U>(0x80);
    *arena<U>(0x14c24) = ic_p(KNAPWEED_C);
    for (U k = 0; k < 81; k++) for (U i = 0; i < 4; i++) *arena<float>(KNAPWEED_C + k * 0x18 + i * 4) = r.real(1, 1.09f) + (r.range(0, 19) ? 0 : 1);
}
// pictures on another sheet
static U __stdcall knapweed_each(U all, U size, U many, U what) { return h6_note<0x402b90>(all, size, many, what), dev_next(); }
static U __thiscall knapweed_sheet(U sheet, U in, const U *from, const U *to) { h6_note<0x7b3e60>(sheet, in); for (U k = 0; k < 2; k++) dev_note(0x7b3e60, from[k]), dev_note(0x7b3e60, to[k]); return sheet; }
static void knapweed_pictures(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000;
    corydalis_list(r, arena<U>(IC_SELF + 0x1c), KNAPWEED_A, KNAPWEED_B, 0x200, 4), ic_self(0x20) = ic_self(0x2c) + (r.range(0, 7) ? (U)r.range(9, 12) : 0);
    for (U k = 0; k < 4; k++) *arena<U>(KNAPWEED_B + k * 0x200 + 0x18c) = (U)r.range(0, 2) << 16 | (U)r.range(0, 7);
    ic_self(0x4c) = r.range(0, 5) ? ic_p(KNAPWEED_C) : 0, *arena<U>(KNAPWEED_C + 8) = ic_p(KNAPWEED_C + 0x24), *arena<U>(KNAPWEED_C + 0x20) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) *arena<U>(KNAPWEED_C + 0x24 + k * 0x1c + 0x18) = ic_p(KNAPWEED_C + 0x100 + k * 0x100);
    if (!r.range(0, 7)) *arena<U>(KNAPWEED_C + 8) = 0, ic_self(0x20) = ic_self(0x2c);
    au_floats(r, 0x10c, 0x118, 9);
}
// the land written
static void knapweed_squares(Rng &r) { *arena<U>(0x14c24) = ic_p(KNAPWEED_C), rc_noise(r, KNAPWEED_C, KNAPWEED_C + 0x1800); for (U k = 0; k < 81; k++) au_floats(r, KNAPWEED_C + k * 0x18, KNAPWEED_C + k * 0x18 + 0xc, 90); }
static U __thiscall knapweed_written(U file, uint8_t *from, U bytes) { if (bytes == 0x18) from[0x16] = from[0x17] = 0; return feverfew_written(file, from, bytes); }   // (two bytes of each square are whatever lay there)
static void knapweed_land(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 0), *arena<uint8_t>(0x14c04) %= 4, *arena<uint8_t>(0x14c05) %= 4, knapweed_squares(r), ic_self(0x28) = ic_p(KNAPWEED_A), *arena<U>(0x60) = (U)r.range(0, 3) * 4;
    for (U k = 0; k < 4; k++) *arena<U>(KNAPWEED_A + k * 4) = ic_p(0x14c00);
}
// the mesh at the edge
static U __thiscall knapweed_edge(U mesh, U from, U to) { return h6_note<0x95a570>(mesh, from, to), (dev_next() & 0xffff0000) | dev_next() % 8; }
static void knapweed_edges(Rng &r) {
    corydalis_mesh(r), betony_grid(r, 0), *arena<uint8_t>(0x14c04) %= 5, *arena<uint8_t>(0x14c05) %= 5, *arena<float>(0x60) = (const float[]){0.005f, 0.0099f, 0.01f, 0.5f}[r.range(0, 3)];
    for (U k = 0; k < 8; k++) arena<uint16_t>(CORYDALIS_F + 0x100 + k * 0x10)[2] = (uint16_t)r.range(0, 7), *arena<uint8_t>(CORYDALIS_F + 0x20a + k * 0x10) |= r.range(0, 4) ? 0x20 : 0;
}
// painted
static U __thiscall knapweed_square(U grid, float x, float z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(grid, h6_v(x), h6_v(z)), *column = (uint8_t)(dev_next() % *arena<uint8_t>(0x14c04)), *row = (uint8_t)(dev_next() % *arena<uint8_t>(0x14c05)), dev_next(); }
static U __thiscall knapweed_corners(U grid, float *to, U column, U row) {
    h6_note<7004474>(grid, column & 0xff, row & 0xff);
    for (U k = 0; k < 4; k++) dev_note(7004474, ((U *)to)[k * 4 + 3]), to[k * 4] = (float)((k & 1) * 4) - 2 + (float)(dev_next() % 100) / 50, to[k * 4 + 1] = rpx_float(), to[k * 4 + 2] = (float)((k >> 1) * 4) - 2 + (float)(dev_next() % 100) / 50;
    return dev_next();
}
static void knapweed_paint(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), knapweed_squares(r), *arena<U>(0x14c00) = ic_p(swift_table(3)), *arena<U>(swift_table(3) + 0x2c) = (U)(uintptr_t)&knapweed_corners, *arena<U>(swift_table(3) + 0xc) = (U)(uintptr_t)(void *)&au_this<7004475, AuAny, AuW, AuW, AuW, AuW, AuW, AuW>;
    au_floats(r, IC_SELF + 0x130, IC_SELF + 0x138, 3), ic_self(0x140) = ic_p(0x180), *arena<float>(0x180) = r.real(0, 3), *arena<uint8_t>(IC_SELF + 0x144) = (uint8_t)r.range(0, 1), rpv_global(0x1313c94) = (U)r.range(0, 3), rpv_global(0x1103be0) = r.next();
}
// a window
static U __thiscall knapweed_area(U writer, const U *area, const U *from, const U *scale, U how, U none, float deep) {
    h6_note<0x6948f0>(writer, how, none, h6_v(deep));
    for (U k = 0; k < 4; k++) dev_note(0x6948f0, area[k]);
    for (U k = 0; k < 2; k++) dev_note(0x6948f0, from[k]), dev_note(0x6948f0, scale ? scale[k] : 0);
    return (dev_next() & ~0xffu) | (dev_next() % 7 != 0);
}
static void knapweed_rows(Rng &r, U list, U at, U first) {   // (from its end: the last of them is no window's)
    const U many = (U)r.range(0, 2);
    *arena<U>(list) = ic_p(at);
    for (U k = 0; k <= many; k++) *arena<U>(at + k * 0x10 + 4) = k < many ? ic_p(at + (k + 1) * 0x10) : 0, *arena<U>(at + k * 0x10 + 8) = r.range(0, 5) ? ic_p(KNAPWEED_A + (first + k) * 0x200) : 0;
}
static void knapweed_window(Rng &r) {
    strewn_args(r, 0);
    for (U its : {(U)IC_SELF, (U)KNAPWEED_A, KNAPWEED_A + 0x200, KNAPWEED_A + 0x400, KNAPWEED_A + 0x600}) {
        rpq_table(its, swift_table(0), {AUV(0x2c, 7004476, AuUpTo<3>, AuW), AUV(0x34, 7004477, AuAny, AuW), AUV(0x38, 7004478, AuAny, AuW), AUV(0xb4, 7004479, AuNo, AuW)}), au_floats(r, its + 0x7c, its + 0x88, 300);
        U &flags = *arena<U>(its + 0x94);
        flags = r.next() | (its == IC_SELF || r.range(0, 1) ? 1 : 0);
        if (r.range(0, 2)) flags &= ~8u;
        if (r.range(0, 2)) flags &= ~(1u << 21);
        if (r.range(0, 1)) flags &= ~(1u << 20);
        if (its != IC_SELF) for (U list : {0x5cu, 0x74u}) *arena<U>(its + list) = ic_p(its + 0x180), *arena<U>(its + 0x184) = 0;
    }
    knapweed_rows(r, IC_SELF + 0x5c, KNAPWEED_B, 0), knapweed_rows(r, IC_SELF + 0x74, KNAPWEED_B + 0x80, 2);
    rpv_global(0x1342708) = r.range(0, 3) ? ic_p(KNAPWEED_C) : 0, *arena<U>(KNAPWEED_C) = r.range(0, 5) ? ic_p(KNAPWEED_C + 0x100) : 0, *arena<uint8_t>(KNAPWEED_C + 0x1a4) = (uint8_t)(r.range(0, 3) != 0);
    rpv_global(0x1103c74) = r.range(0, 1) ? r.next() : 0, rpv_global(0x12f83f0) = ic_p(r.range(0, 2) ? KNAPWEED_A : IC_SELF), rpv_global(0x12f84a4) = r.next();
}
// fences
static U __thiscall knapweed_ended(U *list) { return h6_note<0x52edd0>((U)(uintptr_t)list, list[2]), list[2] = 0, dev_next(); }
static U __thiscall knapweed_more(U *list, U room) { return h6_note<0x417c20>((U)(uintptr_t)list, room), list[1] = room, dev_next(); }
static U __thiscall knapweed_there(U piece, U column, U row, U *x, U *z) { return h6_note<0x828560>(piece, column, row), *x = dev_next() % 3, *z = dev_next() % 3, dev_next(); }
static void knapweed_fences(Rng &r) {
    strewn_args(r, 0), ic_self(0) = ic_p(KNAPWEED_B), ic_self(8) = (U)r.range(0, 3), ic_self(4) = (U)r.range(0, 9), *arena<U>(0x100) = ic_p(KNAPWEED_A), *arena<U>(0x10c) = (U)r.range(-20, 20);
    U *const kind = arena<U>(KNAPWEED_A), *const a = arena<U>(0x60);
    kind[4] = (U)r.range(0, 4), kind[5] = (U)r.range(0, 4), kind[6] = ic_p(KNAPWEED_A + 0x200);
    for (U k = 0; k < 40; k++) *arena<uint8_t>(KNAPWEED_A + 0x100 + k * 0x14) = (uint8_t)(r.next() << 1 | (r.range(0, 3) != 0)), *arena<U>(KNAPWEED_A + 0x104 + k * 0x14) = (U)r.range(-3, 1);
    a[0] = r.next(), a[1] = r.next(), a[2] = (U)r.range(0, 1);
    for (U k = 0; k < 4; k++) a[3 + k] = (U)r.range(-1, 3);
}
// put in order
static U __thiscall knapweed_order(U self, U group, U apart) { return h6_note<0x88f9a0>(self, group, apart), dev_next() % (ic_self(0x18) + 1); }
static U __thiscall knapweed_group(U self, U group, U apart, U *to) { return h6_note<0x88fa10>(self, group, apart), *to = dev_next() % (ic_self(0x54) + 1), (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static U __thiscall knapweed_copied(U *to, const U *from) { h6_note<0x88d160>((U)(uintptr_t)to, (U)(uintptr_t)from); for (U k = 0; k < 6; k++) to[k] = from[k]; return dev_next(); }
static void knapweed_order_of(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, au_floats(r, IC_SELF + 0x30, IC_SELF + 0x48, 9), au_floats(r, 0x110, 0x128, 12), rc_noise(r, 0x8000, 0x8800);
    ic_self(0x10) = ic_p(KNAPWEED_A), *arena<U>(KNAPWEED_A + 0x3b4) = ic_p(KNAPWEED_A + 0x400), ic_self(0x14) = ic_p(KNAPWEED_B), ic_self(0x18) = (U)r.range(0, 5), ic_self(0x1c) = ic_self(0x18) + (U)r.range(0, 2);
    ic_self(0x50) = ic_p(KNAPWEED_C), ic_self(0x54) = (U)r.range(0, 5), ic_self(0x58) = ic_self(0x54) + (U)r.range(0, 2);
    for (U k = 0; k < 8; k++) *arena<U>(KNAPWEED_B + 4 + k * 0x150) = (U)r.range(0, 20);
    *arena<U>(KNAPWEED_D + 4) = (U)r.range(0, 20);
}
// the water
static U __fastcall knapweed_side(U *corners, U *triangles, float level, float a, float b, float c, float d) { return h6_note<0x95e900>(*corners, *triangles, h6_v(level), h6_v(a), h6_v(b), h6_v(c), h6_v(d)), *corners += dev_next() % 5, *triangles += dev_next() % 5, dev_next(); }
template <U AT> static U __fastcall knapweed_wet(U corners, U numbers, U many, float level, const U *a, const U *b, const U *c, U all, U low) {
    h6_note<AT>(corners, numbers, many, h6_v(level), all, low);
    for (U k = 0; k < 3; k++) dev_note(AT, a[k]), dev_note(AT, b[k]), dev_note(AT, c[k]);
    return dev_next();
}
static U __fastcall knapweed_whole(U corners, U numbers, U many, const U *a, const U *b, const U *c, U all, U low) { return knapweed_wet<0x95dd10>(corners, numbers, many, 0, a, b, c, all, low); }
static U __fastcall knapweed_beside(U corners, U numbers, U many, float level, const U *a, const U *b, float c, float d, U all, U low) { return dev_note(0x95ec30, h6_v(c)), dev_note(0x95ec30, h6_v(d)), knapweed_wet<0x95ec30>(corners, numbers, many, level, a, b, a, all, low); }
static void knapweed_water(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), knapweed_squares(r), *arena<U>(0x14c00) = ic_p(swift_table(3)), *arena<U>(swift_table(3) + 0x2c) = (U)(uintptr_t)&knapweed_corners, *arena<float>(IC_SELF + 0x30) = r.real(-9, 9);
    const int across = *arena<uint8_t>(0x14c04), along = *arena<uint8_t>(0x14c05);
    corydalis_list(r, arena<U>(IC_SELF), KNAPWEED_A, KNAPWEED_A + 0x100, 0x40, 6);
    for (U k = 0; k < 6; k++) {
        uint8_t *const half = arena<uint8_t>(KNAPWEED_A + 0x100 + k * 0x40);
        half[0] = (uint8_t)(r.range(0, 1) ? r.range(0, across - 1) : r.range(0, 1) ? 0 : across - 1), half[1] = (uint8_t)(r.range(0, 1) ? r.range(0, along - 1) : r.range(0, 1) ? 0 : along - 1), half[2] = (uint8_t)(r.range(0, 1) ? 0 : r.next());
        *(U *)(half + 0x14) = (U)r.range(0, 8);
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
            {0x476450, knapweed_film, given, {{0x475a30, (void *)knapweed_longer}}, {0x10eca08}, 40000},
            {0xc06630, knapweed_spots, nothing, {AU(c06500, AuFloat, AuW), {0xbcdfc0, (void *)re_alloc}, AU(c064a0, AuAny, AuW, AuW), AU(c06050, AuAny, AuW), {0xbec340, (void *)feverfew_held}, {0xbe8fe0, (void *)feverfew_shape}}, {0x13d0db8, 0x13d0e34, 0x1400304, 0x14002fc}, 30000},
            {0xb9ac20, knapweed_step, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {AUC(494470, AuAt<KNAPWEED_A>), {0x494920, (void *)&knapweed_so<0x494920>}, {0x4948d0, (void *)knapweed_whose}, {0x492ed0, (void *)knapweed_height}, {0x492730, (void *)&knapweed_so<0x492730>}, AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW)}, {0x1311650, 0x12f468c}, 60000},
            {0x7b7a80, knapweed_pictures, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, *arena<U>(0x60) % 6 ? arena<void>(0x100) : nullptr), 0u; }, {{0xbcdfd0, (void *)re_alloc}, {0xbcdfc0, (void *)tutsan_alloc}, {0x402b90, (void *)knapweed_each}, {0xddcf39, (void *)knapweed_each}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW), {0x7b3e60, (void *)knapweed_sheet}, AU(7b53a0, AuAny, AuW, AuW, AuIn<3>, AuIn<3>)}, {}, 30000},
            {0x8d3ce0, knapweed_land, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(0x100)), 0u; }, {{0xbe4060, (void *)knapweed_written}}, {0x1311650}, 10000},
            {0x95b320, knapweed_edges, [](void *fn) { return ((U(__thiscall *)(void *, float, void *))fn)(AU_SELF, *arena<float>(0x60), arena<void>(KNAPWEED_A)); }, {{0x95a570, (void *)knapweed_edge}, AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW)}, {0x1311650}, 20000},
            {0x8e5170, knapweed_paint, nothing, {AUC(440fd0, AuAny), AU(43ffb0, AuUpTo<2>, AuW, AuW), {0x8bcc90, (void *)knapweed_square}, AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(8d3500, AuAny, AuW), AU(42db10, AuAny, AuW, AuB, AuB, AuB, AuB)}, {0x1311650, 0x1313c94, 0x1103be0}, 30000},
            {0x6afe60, knapweed_window, nothing, {AUC(402f70, AuAny), AU(a1f810, AuMaybe<KNAPWEED_D>, AuW), AU(a1d240, AuFloat, AuW, AuW), {0x6948f0, (void *)knapweed_area}, AU(694c10, AuAny, AuW), AU(6ae890, AuAny, AuW, AuW), AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>)}, {0x1342708, 0x1103c74, 0x12f83f0, 0x12f84a4}, 60000},
            {0x52ee80, knapweed_fences, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, void *, U, U, U, U, U, U, U))fn)(AU_SELF, arena<void>(0x100), a[0], a[1], a[2], a[3], a[4], a[5], a[6]), 0u; }, {{0x52edd0, (void *)knapweed_ended}, {0x417c20, (void *)knapweed_more}, {0x828560, (void *)knapweed_there}, AUF(42eb40, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(42e720, AuAny, AuW)}, {}, 40000},
            {0x891a20, knapweed_order_of, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, void *))fn)(AU_SELF, arena<void>(KNAPWEED_D), arena<void>(0x110), arena<void>(0x11c)), 0u; }, {{0x88f9a0, (void *)knapweed_order}, {0x88fa10, (void *)knapweed_group}, {0x88d160, (void *)knapweed_copied}, {0x402b90, (void *)knapweed_each}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {}, 30000},
            {0x90fbb0, knapweed_water, [](void *fn) { return ((void(__thiscall *)(void *, U, U, U, void *, void *))fn)(AU_SELF, 0x11u, 0x22u, 0x33u, arena<void>(0x100), arena<void>(0x104)), 0u; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), {0x95dd10, (void *)knapweed_whole}, {0x95df40, (void *)&knapweed_wet<0x95df40>}, {0x95e160, (void *)&knapweed_wet<0x95e160>}, {0x95ec30, (void *)knapweed_beside}}, {0x1311650}, 30000},
        });
    }
#endif
