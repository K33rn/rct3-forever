// More larger ones on their own (forever/src/rewrite/repeats_zzzzzzzzzt.cpp).
#if EQUIV_PART == 1
enum : U { CENTAURY_A = 0x14000, CENTAURY_B = 0x15000, CENTAURY_C = 0x15800, CENTAURY_D = 0x16000, CENTAURY_E = 0x16800, CENTAURY_F = 0x17000, CENTAURY_G = 0x18000 };
static float centaury_luck() { return dev_note(0x475180, 1), (float)(dev_next() % 1000) / 1000; }
// water let out
static U __fastcall centaury_ordered(U *list) { return dev_note(0x940ae0, list[2]), *(uint8_t *)&list[3] = 1, dev_next(); }
static U __thiscall centaury_longer(U *list, U room) { return dev_note(0x940800, room), list[1] = room, dev_next(); }
static U __thiscall centaury_spread(U self, U at, U level, U whose) {
    h6_note<0x942a70>(self, at, level, whose);
    if (dev_next() % 4 == 0) *arena<U>(CENTAURY_C + dev_next() % 12 * 8 + 4) = 0;
    return dev_next() % 3;
}
static void centaury_water(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), *arena<U>(0x60) = (U)r.range(0, 3), au_floats(r, 0x100, 0x110, 5), *arena<U>(0x14c24) = ic_p(CENTAURY_D), au_floats(r, CENTAURY_D, CENTAURY_D + 81 * 0x18, 5);
    const U across = *arena<uint8_t>(0x14c04), along = *arena<uint8_t>(0x14c05), first = (U)r.range(0, 4), last = first + (U)r.range(0, 7);
    U *const body = arena<U>(CENTAURY_A);
    body[0] = ic_p(CENTAURY_B), body[4] = (U)r.range(0, 5), body[1] = body[4] + (U)r.range(0, 6), body[6] = first, body[7] = last, *(float *)&body[12] = r.real(-4, 6);
    for (U k = 0; k < 12; k++) {
        *arena<U>(CENTAURY_B + k * 4) = k == first || r.range(0, 5) ? ic_p(CENTAURY_C + k * 8) : 0;
        *arena<U>(CENTAURY_C + k * 8) = (U)r.range(0, (int)across - 1) | (U)r.range(0, (int)along - 1) << 8 | (U)r.range(0, 1) << 16 | (U)r.range(0, 9) << 24, *arena<U>(CENTAURY_C + k * 8 + 4) = r.range(0, 6) ? ic_p(CENTAURY_A) : r.next();
    }
    rpv_global(0x133a2e0) = ic_p(CENTAURY_G), rpv_global(0x133a2e4) = (U)r.range(0, 12), rpv_global(0x133a2e8) = r.next(), rpv_global(0x133a2ec) = r.next(), *(float *)(uintptr_t)0x1106d08 = r.real(1, 5);
}
// a land's corners
static U __thiscall centaury_corners(U its, float *to, U column, U row) { h6_note<7004415>(its, column & 0xff, row & 0xff); for (U k = 0; k < 16; k++) if (k % 4 != 3) to[k] = k % 4 == 1 ? (float)(dev_next() % 9) : rpx_float(); return dev_next(); }
static void centaury_edge(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x60) = (U)r.range(0, 9) << 16 | (U)(r.range(0, 2) ? r.range(1, 255) : 0) << 8 | (U)(r.range(0, 2) ? r.range(1, 255) : 0);
    if (r.range(0, 1)) *arena<U>(0x60) = (*arena<U>(0x60) & 0xffff) | 6 << 16;
    ic_self(0x50) = ic_p(CENTAURY_C), *arena<U>(CENTAURY_C + 0x54) = ic_p(CENTAURY_A), rpq_table(CENTAURY_A, swift_table(0), {{0x2c, (void *)centaury_corners}}), rpq_table(CENTAURY_B, swift_table(0), {});
}
// a shape
static U __thiscall centaury_open(U picture, U *held, U a, U b, U c, U d) { return h6_note<0xbe6920>(picture, a, b, c, d), held[0] = *arena<U>(0x7c), held[1] = ic_p(CENTAURY_G), (U)(uintptr_t)held; }
static U __thiscall centaury_size(U picture, float *to) { h6_note<0xbe68a0>(picture); for (U k = 0; k < 2; k++) to[k] = (float)(dev_next() % 120 + 7) / 10; return (U)(uintptr_t)to; }
static void centaury_shape(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(0x60) = r.range(0, 12) ? ic_p(CENTAURY_A) : 0, ic_self(0xe4) = r.range(0, 1) ? r.next() : 0, rpv_global(0x13d0e04) = r.next();
    U *const shape = arena<U>(CENTAURY_A + 0x44);
    const int big = r.range(0, 7);
    shape[0] = (U)(big == 0 ? r.range(0x1ff, 0x203) : big == 1 ? r.range(1, 2) : r.range(1, 9)), shape[1] = (U)(big == 1 ? r.range(0x1ff, 0x203) : big == 0 ? r.range(1, 2) : r.range(0, 9));
    *arena<U>(0x7c) = big == 0 ? 0x810 : big == 1 ? 8 : 0x28 + (U)r.range(0, 3) * 4;
    shape[2] = ic_p(CENTAURY_C), shape[3] = shape[0] * shape[1] + (U)(r.range(0, 7) == 0), shape[4] = ic_p(CENTAURY_E), shape[5] = (U)(r.range(0, 1) ? r.range(1, 60) : r.range(-1, 0));
    for (U k = 0; k < 0x420; k++) if (r.range(0, 3) == 0) *arena<uint8_t>(CENTAURY_C + k) = 0;
    for (U k = 0; k < 64; k++) *arena<uint8_t>(CENTAURY_E + k) = (uint8_t)(r.range(0, 7) ? r.range(1, 0x43) : r.range(0, 1) ? 0 : r.range(0x3e, 0xff));
}
// which ride
static U __thiscall centaury_another(U world, U its) { h6_note<0x4cce80>(world, its); const U which = dev_next() % 4; return which == 3 ? 0 : ic_p(CENTAURY_A + which * 0x400); }
static float __thiscall centaury_liked(U self, U guest, U ride, U one) { return h6_note<0x76e3a0>(self, guest, ride, one), dev_next() % 4 ? rpx_float() : 0; }
static U __thiscall centaury_way_at(U way, float *to) { h6_note<0x559e00>(way); const float times = dev_next() % 2 ? 1 : 100; for (U k = 0; k < 3; k++) to[k] = rpx_float() * times; return (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static void centaury_rides(Rng &r, std::vector<std::pair<U, void *>> does) {
    strewn_args(r, 0), rpv_global(0x12f4e4c) = r.next(), rpv_global(0x12f51b4) = 1;
    betony_class<0x10e00>(r, CENTAURY_A, 0, does, 2), betony_class<0x10e80>(r, CENTAURY_A + 0x400, 2, does, r.range(0, 1) ? 2 : 0), *arena<U>(CENTAURY_A + 0x800) = *arena<U>(CENTAURY_A);
    for (U k = 0; k < 3; k++) rpq_table(CENTAURY_A + k * 0x400 + 0x140, swift_table(4), {AUV(0x3c, 7004416, AuNo, AuW), AUV(0x5c, 7004417, AuNo, AuW)});
}
static void centaury_choice(Rng &r) {
    centaury_rides(r, {AUV(0x140, 7004418, AuYes, AuW), AUV(0x64, 7004419, AuUpTo<4>, AuW), AUV(0x138, 7004420, AuUpTo<4>, AuW), AUV(0x70, 7004421, AuYes, AuW, AuW, AuW), AUV(0xc0, 7004422, AuMaybe<CENTAURY_C>, AuW)});
    *arena<U>(0x60) = (r.next() & ~0xffu) | (U)r.range(0, 1), rpq_table(CENTAURY_B, swift_table(5), {AUV(0xc, 7004423, AuAny, AuW, AuOut<3>), AUV(0x6c, 7004424, AuAny, AuW)}), rpq_table(CENTAURY_C, swift_table(6), {AUV(0xc, 7004425, AuFloat, AuW, AuW)});
    *(float *)(uintptr_t)0x10ef890 = r.real(-2, 1), *(float *)(uintptr_t)0x10ef894 = r.real(-9, 60);
}
// along a path
static U __thiscall centaury_there(U path, U i, U since, U lies, float *place, float *way) {
    h6_note<7004426>(path, i, since, lies);
    for (U k = 0; k < 3; k++) place[k] = rpx_float(), way[k] = rpx_float();
    return (dev_next() & ~0xffu) | (dev_next() % 3 == 0);
}
static void centaury_path(Rng &r) {
    strewn_args(r, 0), *arena<float>(0x60) = r.real(0, 3), *arena<U>(0x100) = (U)r.range(-1, 4), *arena<float>(CENTAURY_A + 0x118) = r.range(0, 4) ? r.real(-1, 3) : 0, *arena<float>(IC_SELF + 0x110) = r.real(0, 9), *arena<uint8_t>(IC_SELF + 0x114) = (uint8_t)r.range(0, 1);
    rpq_table(CENTAURY_B, swift_table(0), {AUV(4, 7004427, AuUpTo<5>, AuW), AUV(8, 7004428, AuUpTo<2>, AuW), AUV(0x14, 7004429, AuFloat, AuW, AuW), {0x1c, (void *)centaury_there}}), rpq_table(IC_SELF, swift_table(1), {AUV(0x58, 7004430, AuAny, AuW)});
}
// a path's square
static U __thiscall centaury_square(U its, float *to, U grid) { h6_note<7004431>(its, grid); for (U k = 0; k < 16; k++) if (k % 4 != 3) to[k] = rpx_float(); return dev_next(); }
static void centaury_picture(Rng &r, U global, U at) { rpv_global(global) = ic_p(at), *arena<U>(at + 0x30) = (r.next() & ~0xffffu) | (U)r.range(1, 3), *arena<U>(at + 0x34) = ic_p(at + 0x40), *arena<U>(at + 0x40) = ic_p(at + 0x80), *arena<U>(at + 0x80) = ic_p(at + 0xc0), *arena<U>(at + 0xc0) = r.next(); }
static void centaury_laid(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), feverfew_screen(r), rpv_global(0x130638c) = 1, betony_class<0x10e00>(r, CENTAURY_F, 4, {{0x24, (void *)centaury_square}, AUV(0x30, 7004432, AuUpTo<7>, AuW)}, r.range(0, 4) ? 2 : 0);
    ic_self(0x7c) = ic_p(CENTAURY_F + 0x40), ic_self(0x80) = r.range(0, 7) ? ic_p(CENTAURY_F) : 0, ic_self(0x84) = (r.next() & ~0xffu) | (U)r.range(0, 3), ic_self(0x98) = (U)r.range(0, 2);
    rpq_table(CENTAURY_F + 0x40, swift_table(5), {AUV(0x10, 7004433, AuAt<CENTAURY_F + 0x80>, AuW, AuW)}), rpq_table(CENTAURY_F + 0x80, swift_table(6), {AUV(8, 7004434, AuAt<CENTAURY_C>, AuW, AuW, AuW, AuW), AUV(0xc, 7004435, AuAny, AuW)});
    centaury_picture(r, 0x1306268, CENTAURY_G), centaury_picture(r, 0x13062e8, CENTAURY_G + 0x100);
}
// how many guests
static void centaury_figures(Rng &r) {
    rpv_global(0x1306194) = r.range(0, 1) ? ic_p(CENTAURY_E) : 0;
    const U ALL[] = {0x60, 0x74, 0x114, 0x128, 0x13c, 0x150};
    for (U k = 0; k < 6; k++) *arena<U>(CENTAURY_E + ALL[k]) = ic_p(CENTAURY_F + k * 0x20), *arena<U>(CENTAURY_E + ALL[k] + 4) = (U)r.range(0, 7);
    au_floats(r, CENTAURY_F, CENTAURY_F + 0x40, 900), au_floats(r, CENTAURY_F + 0x40, CENTAURY_F + 0x60, 600), au_floats(r, CENTAURY_F + 0x60, CENTAURY_F + 0x80, 1000);
}
static U __thiscall centaury_others(U its, U *stand, U *hold) { return h6_note<0xb6cab0>(its, stand[0], hold[0]), stand[0] = dev_next() % 300, hold[0] = dev_next() % 9 ? dev_next() % 500 : 0xff00 + dev_next() % 0x200, dev_next(); }
static void centaury_most(Rng &r) {
    centaury_rides(r, {AUV(0x54, 7004436, AuUpTo<300>, AuW), AUV(0x84, 7004437, AuUpTo<60>, AuW)}), centaury_figures(r);
    for (U k = 0; k < 3; k++) {
        const U ride = CENTAURY_A + k * 0x400;
        *arena<U>(ride + 0x70) = (U)(r.range(0, 4) ? 2 : r.range(0, 3)), *arena<float>(ride + 0x240) = r.real(0, 90), *arena<uint8_t>(ride + 0x24c) = (uint8_t)(r.range(0, 3) != 0);
    }
    rpv_global(0x13cdfe4) = ic_p(CENTAURY_C), *arena<U>(CENTAURY_C + 0x34) = (U)r.range(0, 3), rpv_global(0x13ceee8) = r.next(), rpq_table(CENTAURY_D + 0x44, swift_table(5), {AUV(0, 7004438, AuYes, AuW), AUV(0x18, 7004439, AuFloat, AuW)});
    rpv_global(0x1305dd8) = r.range(0, 1) ? ic_p(CENTAURY_G) : 0, *arena<U>(CENTAURY_G + 0x68) = r.next() & ~(U)(r.range(0, 3) != 0), *arena<U>(CENTAURY_G + 0x114) = (U)r.range(0, 2500);
}
// what the file says
static U __thiscall centaury_picture_open(U its, U *held, U a, U b, U c) { return h6_note<7004440>(its, a, b, c), held[0] = 0x20 + dev_next() % 3 * 4, held[1] = ic_p(CENTAURY_G), dev_next(); }
static void centaury_file(Rng &r) {
    strewn_args(r, 0), centaury_figures(r), rpv_global(0x1106c54) = r.range(0, 1) ? ic_p(CENTAURY_A) : 0, *arena<float>(CENTAURY_A + 0x48) = r.real(0, 9000), *arena<float>(CENTAURY_A + 0x4c) = r.real(0, 1), *arena<float>(CENTAURY_A + 0x54) = r.real(0, 3000);
    ic_self(0x44) = ic_p(CENTAURY_B), *arena<U>(CENTAURY_B + 0xc) = ic_p(CENTAURY_C), rpv_global(0x12f7ecc) = 1, betony_class<0x10e00>(r, CENTAURY_C, 0, {}, 2), *arena<U>(CENTAURY_C + 0x40) = wordy_any(), *arena<U>(CENTAURY_C + 0x5c) = ic_p(CENTAURY_D);
    rpv_global(0x12f8434) = r.range(0, 7) ? ic_p(CENTAURY_B + 0x40) : 0, rpq_table(CENTAURY_B + 0x40, swift_table(1), {{0x18, (void *)centaury_picture_open}, AUV(0x1c, 7004441, AuAny, AuW)}), *(float *)(uintptr_t)0x10eeacc = r.real(0, 8), *(float *)(uintptr_t)0x10eead0 = r.real(0, 8);
}
// an animal goes
static U __thiscall centaury_where(U grid, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(grid, x, z), *column = (uint8_t)(dev_next() % 8 ? dev_next() % 2 : dev_next() % 5), *row = (uint8_t)(dev_next() % 8 ? dev_next() % 2 : dev_next() % 5), dev_next(); }
static void centaury_animal(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), *arena<U>(0x60) = r.next(), rpv_global(0x13d0038) = r.range(0, 1) ? ic_p(CENTAURY_A) : 0;
    rpq_table(CENTAURY_A, swift_table(0), {AUV(0x10, 7004442, AuAny, AuW, AuW, AuW), AUV(0x18, 7004443, AuAny, AuW, AuW), AUV(0x1c, 7004444, AuAny, AuW, AuW), AUV(0, 7004445, AuYes, AuW, AuW, AuW, AuW, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0x20, 7004446, AuAny, AuW, AuW), AUV(0x4c, 7004447, AuAny, AuW, AuW, AuW)});
    au_floats(r, CENTAURY_B + 0x80, CENTAURY_B + 0x8c, 50), au_floats(r, IC_SELF + 0x110, IC_SELF + 0x11c, 50), *arena<U>(CENTAURY_B + 0xe4) = ic_p(CENTAURY_E), *arena<float>(CENTAURY_E + 0x10) = r.real(-2, 7);
    ic_self(0x17c) = ic_p(CENTAURY_C), *arena<U>(CENTAURY_C + 4) = ic_p(CENTAURY_D), *arena<U>(CENTAURY_C + 0xc) = (U)r.range(-1, 4), ic_self(0x158) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) *arena<U>(CENTAURY_D + k * 0x70 + 0xc) = (U)r.range(0, 1), *arena<U>(CENTAURY_D + k * 0x70 + 0x10) = (U)r.range(0, 1);
    *arena<uint8_t>(IC_SELF + 0x184) = (uint8_t)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0xd4) = (uint8_t)(r.range(0, 4) == 0), ic_self(0xd8) = (U)r.range(-3, 10), *arena<uint8_t>(IC_SELF + 0xc2) = (uint8_t)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0xbf) = (uint8_t)r.range(0, 1);
    *arena<U>(CENTAURY_F + 0x64) = (U)r.range(0, 5), *arena<U>(CENTAURY_F + 0x68) = (U)r.range(0, 5), *arena<U>(CENTAURY_F + 0x6c) = ic_p(CENTAURY_F + 0x80);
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
            {0x9485c0, centaury_water, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, U))fn)(AU_SELF, arena<void>(CENTAURY_A), arena<void>(0x100), *arena<U>(0x60)), 0u; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), {0x940ae0, (void *)centaury_ordered}, {0x940800, (void *)centaury_longer}, {0x942a70, (void *)centaury_spread}, AU(943360, AuAny, AuW, AuW, AuW), AU(90dc10, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x1311650, 0x133a2e0, 0x133a2e4, 0x133a2e8, 0x133a2ec, 0x1106d08}, 40000},
            {0x417180, centaury_edge, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x120), *arena<U>(0x60)), 0u; }, {AU(800860, AuAny, AuW), AU(417140, AuAt<CENTAURY_B>, AuW)}, {}, 30000},
            {0x6787b0, centaury_shape, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {AU(be69d0, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xbcdfc0, (void *)lungwort_alloc}, {0xbcfb10, (void *)hogweed_bytes}, {0xbdf160, (void *)heath_texture}, {0xbe6d40, (void *)valerian_texture}, {0xbe6920, (void *)centaury_open}, {0xbe68a0, (void *)centaury_size}, AU(be6970, AuAny, AuW, AuW, AuW)}, {0x13d0e04}, 20000},
            {0x76f560, centaury_choice, [](void *fn) { return ((U(__thiscall *)(void *, void *, U, void *, void *, U))fn)(AU_SELF, arena<void>(CENTAURY_B), 77u, arena<void>(0x100), arena<void>(0x104), *arena<U>(0x60)) & 0xff; }, {{0x4cce80, (void *)centaury_another}, AU(a887b0, AuYes, AuW, AuW), {0x76e3a0, (void *)centaury_liked}, AU(532e30, AuAt<CENTAURY_D>, AuW, AuW), AU(559bc0, AuYes, AuW), {0x559e00, (void *)centaury_way_at}, AU(4bfc00, AuAny, AuW, AuW, AuW), {0x475180, (void *)centaury_luck}}, {0x12f4e4c, 0x12f51b4, 0x10ef890, 0x10ef894}, 40000},
            {0x58ca20, centaury_path, [](void *fn) { return ((U(__thiscall *)(void *, U, void *, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(CENTAURY_B), arena<void>(0x100)); }, {AU(4d1840, AuMaybe<CENTAURY_A>, AuW), {0xbed6e0, (void *)&betony_square<0xbed6e0>}}, {}, 40000},
            {0x720670, centaury_laid, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(cd75c0, AuAny, AuW), {0x431070, (void *)feverfew_picked}, AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x1311650, 0x13d0db8, 0x13d0e34, 0x1400304, 0x14002fc, 0x130638c, 0x1306268, 0x13062e8}, 20000},
            {0x437a10, centaury_most, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {{0x4cce80, (void *)centaury_another}, AU(aa0250, AuMaybe<CENTAURY_D>, AuW, AuW), AU(a88450, AuUpTo<400>, AuW), AU(a88340, AuUpTo<50>, AuW), {0xb6cab0, (void *)centaury_others}, AUC(708520, AuAt<CENTAURY_E>), AUC(6c1da0, AuAt<CENTAURY_G>)}, {0x12f4e4c, 0x12f51b4, 0x1306194, 0x13cdfe4, 0x13ceee8, 0x1305dd8}, 60000},
            {0x63f710, centaury_file, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, 0u), 0u; }, wordy_texts({AUC(444090, AuAt<CENTAURY_A>), AU(4414f0, AuAny, AuW), AUC(708520, AuAt<CENTAURY_E>), {0x707230, (void *)&rowan_named<0x707230>}}), {0x1306194, 0x1106c54, 0x12f7ecc, 0x12f8434, 0x10eeacc, 0x10eead0}, 20000},
            {0xb67960, centaury_animal, [](void *fn) { return ((U(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(CENTAURY_B)); }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), {0x8bcc90, (void *)centaury_where}, AUC(491140, AuAt<CENTAURY_F>), AUC(b79110, AuAt<CENTAURY_A>), AU(b16d60, AuFloat, AuW), AUC(4751e0, AuAny)}, {0x1311650, 0x13d0038}, 60000},
        });
    }
#endif
