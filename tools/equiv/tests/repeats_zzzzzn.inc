// Twenty-two larger functions: the best kept, grids cut and made larger, what is waiting shared, settings copied, drawing from pools, streams, walls that meet, squares chosen (forever/src/rewrite/repeats_zzzzzn.cpp).
#if EQUIV_PART == 1
struct BasilSo { typedef U T; static U out(U) { const U v = dev_next(); return (v & ~0xffu) | (v >> 9 & 1); } };   // (a truth value in a byte)
struct BasilMostly { typedef U T; static U out(U) { const U v = dev_next(); return (v & ~0xffu) | ((v >> 9) % 8 != 0); } };
template <U AT, class... A> static U __stdcall basil_com(A... a) { return (dev_note(AT, (U)a), ...), dev_next(); }
// the best kept
static U __thiscall basil_asked(U self, U one) { return h6_note<0x5cfb10>(self, one), (dev_next() & ~0xffu) | (one && dev_next() % 6); }
template <U AT> static U __fastcall basil_corner(U where) { return dev_note(AT, where), dev_next() % 12 ? 3 : dev_next() % 5; }
static void basil_best(Rng &r) {
    static const U SORTS[] = {0, 0x3b, 5, 5, 6};
    strewn_args(r, 2), arena<U>(0x60)[1] = r.range(0, 9) ? ic_p(0x14100) : 0, ic_self(4) = ic_p(0x14000), *arena<U>(0x14004) = (U)r.range(0, 9) * 4, ic_self(8) = 7, *arena<U>(0x141d0) = r.range(0, 9) ? 7 : 8;
    for (U k = 0; k < 4; k++) ic_self(0x14 + k * 4) = 3;
    ic_self(0xc) = SORTS[r.range(0, 4)], ic_self(0x10) = (U)r.range(0, 3), ic_self(0x24) = r.next() & 0x90000000 | (U)r.range(0, 1) * (r.next() & 0x4a), ic_self(0x40) = (const U[]){0, ic_p(0x14200), ic_p(0x14200), ic_p(0x14100)}[r.range(0, 9) ? r.range(0, 2) : 3];
    for (U k = 0; k < 2; k++) *arena<U>(0x14108 + k * 0x100) = ic_p(0x14300 + k * 0x40), apt_set(0x14130 + k * 0x100, (uint8_t)(r.range(0, 9) ? r.range(0, 1) : 2)), *arena<U>(0x14310 + k * 0x40) = r.range(0, 1) ? ic_self(0xc) : SORTS[r.range(0, 4)], *arena<U>(0x14314 + k * 0x40) = r.range(0, 2) ? ic_self(0x10) : (U)r.range(0, 4), *arena<U>(0x14318 + k * 0x40) = r.range(0, 5) ? (r.next() & ~0x4au) | (ic_self(0x24) & 0x4a) : r.next();
}
// a grid cut
static void basil_grid(Rng &r) {
    strewn_args(r, 1), apt_set(IC_SELF, (uint8_t)r.range(1, 5)), apt_set(IC_SELF + 1, (uint8_t)r.range(1, 5)), ic_self(4) = ic_p(0x14000), arena<U>(0x60)[0] = (U)(r.range(0, 9) ? r.range(1, 4) : r.range(-1, 6));
    for (U k = 0; k < 25; k++) *arena<U>(0x14000 + k * 4) = r.range(0, 2) ? ic_p(0x14100 + k * 0x20) : 0, *arena<uint16_t>(0x1410a + k * 0x20) = (uint16_t)r.range(0, 5);
}
// what is waiting shared
static void basil_trains(Rng &r) {
    const U many = (U)r.range(0, 4);
    strewn_args(r, 2), rpv_global(0x130654c) = 0, rpv_global(0x1306924) = ic_p(0x14800), rpv_global(0x1306928) = (U)r.range(0, 5), ic_self(0x48) = many, ic_self(0x60) = ic_p(0x14000);
    int total = 0;
    for (U k = 0; k < 4; k++) {
        const U train = 0x15000 + k * 0x800;
        const int has = r.range(0, 7);
        tarn_class<0x10e00>(r, train, swift_table(0), {}, 1, 0), *arena<U>(0x14004 + k * 0x14) = ic_p(0x1c200 + k * 0x10), *arena<U>(0x1c20c + k * 0x10) = ic_p(train), *arena<U>(train + 0x44c) = (U)has, total += k < many ? has : 0;
    }
    *arena<U>(0x10e18) = 7, arena<U>(0x60)[0] = (U)(r.range(0, 9) ? r.range(0, total) : total + r.range(0, 2));
}
// settings copied
static void basil_settings(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000);
    const U lists[] = {0x14, 0x1c, 0x70, 0x7c, 0x8c};
    for (U k = 0; k < 5; k++) *arena<U>(0x14000 + lists[k]) = ic_p(0x15000 + k * 0x100), *arena<U>(0x14004 + lists[k]) = (U)r.range(-1, 5), ic_self(lists[k]) = ic_p(0x16000 + k * 0x100);
}
// a step
static void basil_step(Rng &r) {
    strewn_args(r, 1), ic_self(0xb0) = r.range(0, 9) ? (const U[]){2, 2, 4, 5}[r.range(0, 3)] : (U)r.range(0, 7), ic_self(0xb4) = (U)r.range(0, 6), apt_byte(r, IC_SELF + 0xc0, 1), apt_byte(r, 0x140c7, 1), rpv_global(0xf2651c) = 0x3f000000;
    rpq_table(0x14000, swift_table(0), {AUV(0x104, 7003021, AuMaybe<0x14800>, AuW, AuW, AuW, AuOut<1>)});
}
// squares
static U __thiscall basil_vector(U *all, U many) { return dev_note(0x8e3250, many), all[0] = ic_p(0x16000), all[1] = many, dev_next(); }
static U __thiscall basil_vector_as(U *all, const U *from) { return h6_note<0x8e32e0>((U)(uintptr_t)all, from[0], from[1]), all[0] = from[0], all[1] = from[1], dev_next(); }
static void basil_squares(Rng &r) {
    strewn_args(r, 2);
    for (U k = 0; k < 2; k++) ic_self(4 + k * 8) = (U)r.range(-2, 2), ic_self(8 + k * 8) = ic_self(4 + k * 8) + (U)r.range(0, 3), arena<U>(0x60)[k] = ic_self(4 + k * 8) + (U)r.range(-3, 5);
    ic_self(0x14) = ic_p(0x14000), ic_self(0x18) = r.range(0, 5) ? (ic_self(8) - ic_self(4) + 1) * (ic_self(0x10) - ic_self(0xc) + 1) : 0;
}
// chunks
template <U AT, U THERE> static U __thiscall basil_lock(U self, U from, U many, U how) { return h6_note<AT>(self, from, many, how), many > 64 || dev_next() % 9 == 0 ? 0 : ic_p(THERE); }
static void basil_chunks(Rng &r) {
    rowan_args(r, 0), rc_noise(r, 0x13f80, 0x19000), alkanet_device(r), *arena<U>(0x15000 + 0) = ic_p(swift_table(1)), rpv_global(0x13d0e34) = r.next();
    rpq_table(0x15000, swift_table(1), {{8, (void *)&basil_lock<7003022, 0x16000>}}), rpq_table(0x15040, swift_table(2), {{8, (void *)&basil_lock<7003023, 0x18000>}});
    ic_self(0) = ic_p(0x10000), ic_self(8) = ic_p(0x14800), ic_self(0x14) = (U)r.range(0, 3);
    const bool large = r.range(0, 3) == 0;
    for (U k = 0; k < 3; k++) {
        const U chunk = 0x10000 + k * 0x1fb4;
        *arena<U>(chunk + 4) = k < 2 && r.range(0, 4) ? (U)r.range((int)k + 1, 2) : ~0u, *arena<U>(chunk + 8) = (U)(large ? r.range(0x7ffd, 0x8003) : r.range(0, 4)), *arena<U>(chunk + 0xc) = (U)r.range(0, 7), *arena<U>(0x14804 + k * 8) = (U)r.range(-1, 2);
    }
}
// a crossing
static U __thiscall basil_found(U self, U x, U z, U *place) { return h6_note<0x8ff150>(self, x, z), *place = dev_next() % 5, dev_next() % 8 ? ic_p(0x14800) : 0; }
static void basil_crossing(Rng &r) {
    const int few = r.range(0, 4);
    strewn_args(r, 4), arena<U>(0x60)[2] = (U)r.range(0, 3), arena<U>(0x60)[3] = r.range(0, 1) ? ic_p(0x14000 + (U)r.range(0, 3) * 0x100) : 0, ic_self(0x3c) = ic_p(0x14900), ic_self(0x40) = (U)r.range(1, 5), rpv_global(0x133a028) = r.next(), rpv_global(0x133a02c) = r.next();
    for (U k = 0; k < 4; k++) *arena<U>(0x14808 + k * 4) = r.range(0, 4) < few ? ic_p(0x14000 + (r.range(0, 9) ? k : 0) * 0x100) : 0, *arena<U>(0x1400c + k * 0x100) = aspen_or_none(r, 0x14400 + k * 0x40);
}
// a shape placed
static U __thiscall basil_pool_more(U *pool, U many) { return h6_note<0xce78e0>((U)(uintptr_t)pool, many), pool[3] = pool[2] + 1 + dev_next() % 3, dev_next(); }
static U *__fastcall basil_moved(U by, U look, const U *place, U a) { return h6_note<0xe03e90>(by, look, place[0], place[1], place[2], a), *arena<U>(0x14c00) = dev_next(), arena<U>(0x14c00); }
static U __thiscall basil_told(U kept, U number, U i) { return h6_note<0xce7ef0>(kept, number, i), *arena<U>(0x14928) = dev_next() % 3, dev_next(); }
static void basil_shape(Rng &r) {
    strewn_args(r, 10), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(0, 4), arena<U>(0x60)[2] = ic_p(0x14300), arena<U>(0x60)[4] = ic_p(0x14380), arena<U>(0x60)[9] = (U)r.range(0, 1), *arena<float>(0x6c) = (float)r.range(-9, 99) / 4, *arena<float>(0x7c) = (float)r.range(-9, 99) / 4;
    for (U k = 0; k < 3; k++) *arena<float>(0x14380 + k * 4) = (float)r.range(-99, 99) / 4;
    ic_self(4) = (U)r.range(0, 4), rpv_global(0x1310e60) = ic_p(0x14540), ic_self(0) = aspen_or_none(r, 0x14600), rpq_table(0x14600, swift_table(0), {AUV(0, 7003024, AuAny, AuW, AuW, AuW, AuW)}), *arena<U>(0x14928) = (U)r.range(0, 2);
    ic_self(8) = ic_p(0x16000), ic_self(0xc) = ic_p(0x14700), ic_self(0x14) = (U)r.range(-1, 6), ic_self(0x10) = (U)r.range(0, (int)ic_self(0x14) < 0 ? 0 : (int)ic_self(0x14));
    for (U k = 0; k < 16; k++) *arena<U>(0x14700 + k * 4) = (U)r.range(0, 7);
    for (U k = 0; k < 4; k++) {
        const U part = 0x14100 + k * 0x40;
        *arena<U>(0x14000 + k * 4) = ic_p(part), *arena<U>(part + 4) = aspen_or_none(r, 0x14500), *arena<U>(part + 0x1c) = (U)r.range(-4, 20), *arena<U>(part + 0x10) = (r.next() & ~0x9004u) | (const U[]){0, 0, 0, 0, 0x8000, 0x1000, 4}[r.range(0, 6)];
    }
}
static void basil_model(Rng &r) { basil_shape(r), *arena<U>(0x14f24) = arena<U>(0x60)[1], *arena<U>(0x14f28) = arena<U>(0x60)[0]; }
// windows ended
static void basil_window(Rng &r) {
    static const U ITS[] = {0x11c, 0x110, 0x114, 0x118, 0xec, 0xf0, 0xf4, 0xe0, 0xe4, 0xe8, 0xf8, 0xfc, 0x100, 0x104, 0x108, 0x120, 0x124, 0x10c};
    strewn_args(r, 0);
    for (U k = 0; k < 18; k++) ic_self(ITS[k]) = sumac_thing(r, 0x14100 + k * 0x40);
    ic_self(0x12c) = ic_p(0x14000), *arena<U>(0x1400c) = sumac_thing(r, 0x14800), ic_self(0x140) = aspen_id(r);
}
static void basil_window_too(Rng &r) {
    strewn_args(r, 0);
    for (U at = 0x1d4; at <= 0x248; at += 4) ic_self(at) = sumac_thing(r, 0x14100 + (at - 0x1d4) * 0x10);
    ic_self(0x19c) = aspen_id(r);
}
// what waits drawn
static void basil_waiting(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x15100), apt_byte(r, IC_SELF + 0x68, 1), sumac_nodes(IC_SELF + 0x34, 0x14000, (U)r.range(0, 3), 0x14000, 0x10), rpv_global(0x13e6df4) = r.next(), rpv_global(0x13e6dfc) = r.next();
    ic_self(0x60) = (U)r.range(0, 12), ic_self(0x50) = (U)r.range(0, 4), ic_self(0x5c) = ic_p(0x14200), ic_self(0x14) = ic_p(0x15000), ic_self(0x44) = ic_p(0x15020), willow_beside(0x15000, 0x15010), willow_beside(0x15020, 0x15030);
    sumac_nodes(IC_SELF + 0x1c, 0x14800, (U)r.range(0, 4), 0x14900, 0x100);
    for (U k = 0; k < 8; k++) rpq_table(0x14300 + k * 0x20, swift_table(0), {AUV(0, 7003025, AuAny, AuW, AuW)}), *arena<U>(0x14304 + k * 0x20) = (U)r.range(1, 2), *arena<U>(0x14200 + k * 4) = ic_p(0x14300 + k * 0x20);
    for (U k = 0; k < 4; k++) *arena<U>(0x149a8 + k * 0x100) = ic_p(0x14e00 + k * 0x10), *arena<U>(0x14e0c + k * 0x10) = (U)r.range(0, r.range(0, 1) ? 4 : 14);
    rpq_table(0x15100, swift_table(1), {AUV(0xc0, 7003026, AuAny, AuW, AuOut<6>), AUV(0xcc, 7003027, AuAny, AuW), AUV(0xc8, 7003028, AuAny, AuW, AuW), AUV(0x3c, 7003029, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0xc4, 7003030, AuAny, AuW, AuIn<6>), AUV(0xf0, 7003031, AuAny, AuW, AuW, AuW, AuW, AuW)});
}
// streams
static U __thiscall basil_begun(U self) { return h6_note<0xbe9040>(self), *(U *)(uintptr_t)(self + 0x40) = ic_p(0x14000), dev_next(); }
template <U AT> static U __thiscall basil_ready(U self, U from, U to) { return h6_note<AT>(self, from, to), dev_next() % 16 ? ic_p(0x15400 + dev_next() % 4 * 0x10) : 0; }
static void basil_streams(Rng &r) {
    const auto few = [&](U at) { *arena<U>(at) = (U)r.range(0, 3); };
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14800), ic_self(0x40) = aspen_or_none(r, 0x14000), *arena<U>(0x1400c) = r.range(0, 9) ? 5 : 0, *arena<U>(0x14bc8) = r.range(0, 1) ? 5 : r.next(), *arena<U>(0x14a4c) = ic_p(0x15000), ic_self(0x4c) = (U)r.range(r.range(0, 4) ? 1 : 0, 4), ic_self(0x1c) = aspen_or_none(r, 0x15300);
    rpq_table(0x15000, swift_table(0), {{0x15c, (void *)&basil_com<7003032, U, U>}, {0x1a0, (void *)&basil_com<7003034, U, U>}}), *arena<void *>(swift_table(0) + 0x190) = (void *)&basil_com<7003033, U, U, U, U, U>;
    for (U k = 0; k < 4; k++) rpq_table(0x15100 + k * 0x40, swift_table(2), {{0x18, (void *)&basil_ready<7003035>}}), ic_self(0x30 + k * 4) = ic_p(0x15100 + k * 0x40), few(0x1510c + k * 0x40), few(0x15400 + k * 0x10), *arena<U>(0x15404 + k * 0x10) = ic_p(0x15500 + k * 8), few(0x15504 + k * 8), few(0x14bd0 + k * 4), few(0x14be0 + k * 4), few(0x14bf0 + k * 4);
    rpq_table(0x15300, swift_table(3), {{0x18, (void *)&basil_ready<7003036>}}), few(0x14c00);
}
// a grid of fours
template <U AT, U THERE> static U __thiscall basil_room(U *all, U many) { return dev_note(AT, many), all[0] = (int32_t)many > 0 ? ic_p(THERE) : 0, dev_next(); }
static void basil_fours(Rng &r) {
    strewn_args(r, 9), arena<U>(0x60)[0] = ic_p(0x90), *arena<U>(0x90) = ic_p(0x14000);
    for (U k = 0; k < 2; k++) for (U j = 0; j < 2; j++) arena<U>(0x60)[1 + k * 4 + j] = (U)r.range(-1, 2), arena<U>(0x60)[3 + k * 4 + j] = arena<U>(0x60)[1 + k * 4 + j] + (U)r.range(0, 3);
}
// a folder
static void basil_folder(Rng &r) {
    static const char *const PATHS[] = {"C:\\Bob", "\\\\pc\\Bob", "//pc/Bob", "/\\Bob", "/Bob", "Bob", "\\", "", "\\/b", "a\\b", "\\bc"};
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x90), ic_self(0x188) = wordy_text(re_one_of(PATHS));
    if (r.range(0, 1)) *(U *)(uintptr_t)ic_self(0x188) = 2;
}
static const char *__cdecl basil_own() { return dev_note(0xc03a80, 1), re_one_of(RE_WORDS); }
// walls
static U __thiscall basil_place(U self, U x, U z, U *column, U *row) { return h6_note<0x827530>(self, x, z), *column = dev_next() % 3, *row = dev_next() % 2, (dev_next() & ~0xffu) | (dev_next() % 9 != 0); }
static void basil_walls(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14040), arena<U>(0x60)[2] = (U)(r.range(0, 9) ? r.range(0, 3) : r.range(4, 9));
    const int long_ = r.range(0, 3) ? 6 : 50, few = r.range(0, 4);
    for (U k = 0; k < 2; k++) {
        const U shape = 0x14100 + k * 0x40, sides = 0x14200 + k * 0x200;
        *arena<U>(0x14000 + k * 0x40) = ic_p(shape), *arena<U>(0x1400c + k * 0x40) = (U)r.range(-3, 3), *arena<U>(shape + 4) = r.range(0, 19) ? r.next() | 0x1000 : r.next(), *arena<U>(shape + 0x10) = (U)r.range(1, 3), *arena<U>(shape + 0x18) = ic_p(sides);
        for (U j = 0; j < 8; j++) {
            const U side = sides + j * 0x14, bits = 0x14800 + (k * 8 + j) * 0x10;
            const int low = r.range(-3, 3);
            *arena<U>(side) = r.range(0, 9) ? r.next() | 1 : r.next(), *arena<U>(side + 4) = (U)low, *arena<U>(side + 8) = (U)(low + r.range(0, long_)), *arena<U>(side + 0xc) = ic_p(bits);
            for (U n = 0; n < 4; n++) for (int m = 0; m < few; m++) *arena<U>(bits + n * 4) &= r.next();
        }
    }
}
// squares chosen
static U __thiscall basil_pointed(U self, U pointed, uint8_t *x, uint8_t *z, U where) { return h6_note<0xb94650>(self, pointed, where), *x = (uint8_t)(dev_next() % 4), *z = (uint8_t)(dev_next() % 4), (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static void basil_chosen(Rng &r) {
    strewn_args(r, 1), ic_self(0x15c) = (U)r.range(0, 2), ic_self(0x154) = aspen_id(r);
    for (U k = 0; k < 6; k++) apt_set(IC_SELF + 0x134 + k, (uint8_t)(r.range(0, 9) ? r.range(0, 4) : r.next()));
}
// walls counted
static U __fastcall basil_cut(U *corners, U *triangles, U level, U a, U b, U c, U d) { return h6_note<0x95e900>(*corners, *triangles, level, a, b, c, d), *corners += dev_next() % 7, *triangles += dev_next() % 5, dev_next(); }
static void basil_count(Rng &r) {
    const int wide = r.range(1, 4), high = r.range(1, 4);
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x90), arena<U>(0x60)[1] = ic_p(0x94), ic_self(0) = ic_p(0x14000), ic_self(4) = r.range(0, 9) ? 9 : 8, ic_self(0x10) = 8, ic_self(0x18) = (U)r.range(0, 2), ic_self(0x1c) = (U)r.range(1, 7), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(0x14400), apt_set(0x14404, (uint8_t)wide), apt_set(0x14405, (uint8_t)high), *arena<U>(0x14424) = ic_p(0x14500);
    for (U k = 0; k < 7; k++) *arena<U>(0x14000 + k * 4) = r.range(0, 5) ? ic_p(0x14100 + k * 0x20) : 0, apt_set(0x14100 + k * 0x20, (uint8_t)r.range(0, wide - 1)), apt_set(0x14101 + k * 0x20, (uint8_t)r.range(0, high - 1)), apt_byte(r, 0x14102 + k * 0x20, 1), *arena<U>(0x14114 + k * 0x20) = (U)(r.range(0, 9) ? r.range(0, 8) : r.next());
    for (U k = 0; k < 20; k++) apt_set(0x14513 + k * 0x18, (uint8_t)(r.next() & (r.range(0, 1) ? 0xff : 0xf0)));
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
            {0xa3d7a0, basil_best, answers_two, {{0x5cfb10, (void *)basil_asked}, {0xbc54b0, (void *)&basil_corner<0xbc54b0>}, {0xbc54e0, (void *)&basil_corner<0xbc54e0>}, AU(a3d970, BasilSo, AuW), AU(4ee120, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 40000},
            {0x72fc30, basil_grid, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, {alloc, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AU(72f310, AuAny, AuW, AuB, AuB, AuB, AuB), AU(72f480, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0x72f610, basil_grid, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, {alloc, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AU(72f310, AuAny, AuW, AuB, AuB, AuB, AuB), AU(72f480, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0x72fa20, basil_grid, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, {alloc, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AU(72f310, AuAny, AuW, AuB, AuB, AuB, AuB), AU(72f480, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0x72f820, basil_grid, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, {alloc, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AU(72f310, AuAny, AuW, AuB, AuB, AuB, AuB), AU(72f480, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0x774f30, basil_trains, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {AU(417c20, AuAny, AuW, AuW), AU(758590, AuAny, AuW, AuW, AuW)}, {0x130654c, 0x1306924, 0x1306928}, 30000},
            {0x913e10, basil_settings, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AU(46f560, AuAny, AuW, AuW), AU(9130a0, AuAny, AuW, AuW), AU(913ca0, AuAny, AuW, AuW)}, {}, 10000},
            {0xa7f870, basil_step, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, {AU(4d1840, AuAt<0x14000>, AuW), AU(a7eb40, AuAt<0x14400>, AuW), AU(a7f3b0, BasilMostly, AuW, AuW), AU(a7f570, BasilSo, AuW, AuW), AU(a7f6b0, BasilSo, AuW, AuW), AU(7cc770, AuAny, AuW, AuW), AU(4d2800, AuAny, AuW, AuW, AuW), AU(4bb540, AuAny, AuW, AuOut<4>), AU(4bf020, AuAny, AuW, AuW, AuW, AuW), AU(a7b4a0, AuFloat, AuW), AU(4a8770, AuUpTo<2>, AuW)}, {0xf2651c}, 20000},
            {0x8e33b0, basil_squares, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, {{0x8e3250, (void *)basil_vector}, {0x8e32e0, (void *)basil_vector_as}, AUC(bce010, AuAny, AuW)}, {}, 20000},
            {0x445750, basil_chunks, nothing, {{0xbec340, (void *)alkanet_corners}, AUF(bffb60, AuAt<0x15040>, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}}, {0x13d0db8, 0x13d0e34}, 20000},
            {0x8ff430, basil_crossing, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {AU(8ff000, AuAt<0x14800>, AuW, AuW, AuW, AuW), {0x8ff150, (void *)basil_found}, AU(8fdb30, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x133a028, 0x133a02c}, 20000},
            {0xce8d80, basil_shape, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]); }, {{0xce78e0, (void *)basil_pool_more}, AU(ce76b0, AuAt<0x17000>, AuW, AuW), {0xe03e90, (void *)basil_moved}, AU(ce7a90, AuAt<0x14900>, AuW, AuW, AuW, AuW, AuIn<3>, AuW, AuW), {0xce7ef0, (void *)basil_told}}, {0x1310e60}, 30000},
            {0xce8b00, basil_model, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, ic_p(0x14f00), a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]); }, {{0xce78e0, (void *)basil_pool_more}, AU(ce76b0, AuAt<0x17000>, AuW, AuW), {0xe03e90, (void *)basil_moved}, AU(ce7a90, AuAt<0x14900>, AuW, AuW, AuW, AuW, AuIn<3>, AuW, AuW), {0xce7ef0, (void *)basil_told}}, {0x1310e60}, 30000},
            {0x9c0b50, basil_window, nothing, {AU(9bfc80, AuAny, AuW), AUC(bce000, AuAny, AuW), {0x40f730, (void *)&re_struct_gone<0x40f730>}, AU(cd2b50, AuAny, AuW), AU(6b0ea0, AuAny, AuW)}, {}, 20000},
            {0xc9d280, basil_waiting, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AU(c9bab0, AuAny, AuW), AUF(bfcd30, AuAny, AuW, AuW, AuW, AuW, AuW), AU(c9bf70, AuAny, AuW, AuW)}, {0x13e6df4, 0x13e6dfc}, 30000},
            {0xbe90c0, basil_streams, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, {{0xbe9040, (void *)basil_begun}}, {}, 40000},
            {0x7a4170, basil_window_too, nothing, {AUC(bce010, AuAny, AuW), AU(6a3df0, AuAny, AuW)}, {}, 20000},
            {0xabce40, basil_fours, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]), 0u; }, {{0xabc4f0, (void *)&basil_room<0xabc4f0, 0x16000>}, {0xabc440, (void *)&basil_room<0xabc440, 0x18000>}, AUC(bce010, AuAny, AuW)}, {}, 20000},
            {0x687720, basil_folder, answers_of, wordy_texts({all_there, {0xbcf710, (void *)larch_copied}, {0xbd0960, (void *)h9za_find}, {0xc03a80, (void *)basil_own}}), {}, 20000},
            {0x85cfd0, basil_walls, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U))fn)(a[0], a[1], a[2]) & 0xff; }, {{0x827530, (void *)basil_place}}, {}, 40000},
            {0xb94970, basil_chosen, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AUC(491140, AuAt<AU_A>), {0xb94650, (void *)basil_pointed}, AU(ba3070, AuAny, AuW, AuW, AuW, AuW, AuW), AU(b98870, AuAny, AuW, AuW, AuW, AuW, AuW), AU(ba4030, AuAny, AuW, AuW, AuW, AuW, AuW), AU(b9ca60, AuAny, AuW), AU(6c2e80, AuAny, AuW, AuW)}, {}, 20000},
            {0x90f8f0, basil_count, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, {AUC(40a090, AuAt<AU_A>), AU(800860, AuAny, AuW), {0x95e900, (void *)basil_cut}}, {}, 30000},
        });
    }
#endif
