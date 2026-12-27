// Fourteen functions: how high it is free over a square, squares that are taken, the nearest with a place, what stands in the way, windows and their rows,
// something that hangs, a ring of fog, music, looks taken at random, which way a camera goes, a figure put in (forever/src/rewrite/repeats_zzzzzzk.cpp).
#if EQUIV_PART == 1
// squares of the land and what is over them
static U __thiscall gentian_looked(U self, const U *least, const U *most, U *it) {   // (it: the thing that asks, of the size of all its kinds)
    h6_note<0x48c5d0>(self, it[0]);
    for (U k = 0; k < 3; k++) dev_note(0x48c5d0, least[k]), dev_note(0x48c5d0, most[k]);
    for (U k = 0x8a; k < 0x8d; k++) dev_note(0x48c5d0, it[k]);
    dev_note(0x48c5d0, *(uint8_t *)(it + 0x8d)), *(float *)(it + 0x8c) = rpx_float(), *(uint8_t *)(it + 0x8d) = dev_next() % 3 != 0;
    return dev_next();
}
static U __thiscall gentian_herds(U self, const U *least, const U *most, U *it) {
    h6_note<0x48c5d0>(self, it[0]);
    for (U k = 0; k < 3; k++) dev_note(0x48c5d0, least[k]), dev_note(0x48c5d0, most[k]);
    return dev_note(0x48c5d0, *(uint8_t *)(it + 0x1a)), *(uint8_t *)(it + 0x1a) = dev_next() % 4 == 0, dev_next();
}
static U __thiscall gentian_asked(U self, U x, U z, U *asked) { return h6_note<0xb758e0>(self, x, z, asked[0], asked[0x41], asked[0x42], asked[0x44]), asked[0x42] = dev_next() % 5, dev_next(); }
static U *__thiscall gentian_over(U *self, U x, U z, const U *a, const U *b) { return h6_note<0x491db0>(0, x, z, a[0], a[1], b[0], b[1]), self[0] = 0xf2e9bc, self[0x8a] = x, self[0x8b] = z, self[0x8c] = 0x477de800, *(uint8_t *)(self + 0x8d) = 0, self; }
static U __thiscall gentian_water(U self, U x, U z, float *level, uint8_t *is) { return h6_note<0x93dbf0>(self, x, z), *level = rpx_float(), *is = dev_next() % 6 != 0, dev_next() % 6 ? dev_next() | 1 : 0; }
static void gentian_square(Rng &r) {
    strewn_args(r, 4), betony_grid(r, 5), rpv_global(0x12f4634) = aspen_or_none(r, 0x14e00), rpv_global(0x133a270) = aspen_or_none(r, 0x14600), rpv_global(0x13ceee8) = r.next(), ic_self(8) = (U)r.range(1, 9), ic_self(0x40) = ic_p(0x15000);
    for (U k = 0; k < 2; k++) arena<U>(0x60)[k] = (U)r.range(0, 6);
    if (r.range(0, 5) == 0) arena<U>(0x60)[r.range(0, 1)] = (U)r.range(-1, 9);
    arena<U>(0x60)[2] = (U)r.range(0, 5);
}
static void gentian_over_water(Rng &r) { gentian_square(r); for (U k = 0; k < 2; k++) arena<U>(0x60)[k] = (U)r.range(0, 8); }
// the nearest with a place
static void gentian_nearest(Rng &r) {
    marjoram_menders(r), arena<U>(0x60)[1] = r.range(0, 1) ? ic_p(0x14900) : 0, rpv_global(0x1311290) = ic_p(0x14000);
    rpv_global(0x13112a8) = rpv_global(0x130b438), rpv_global(0x13112ac) = rpv_global(0x130b43c), rpv_global(0x13112a0) = r.next(), rpv_global(0x1311294) = rpv_global(0x13112a0) + (r.range(0, 9) ? 4 : 0);
    for (U k = 0; k < 8; k++) *arena<U>(0x14264 + k * 0x80) = r.range(0, 4) ? 0 : r.next(), *arena<float>(0x1426c + k * 0x80) = r.range(0, 4) ? 0 : tarragon_float(r, 5);
}
// what is in the way
static U __thiscall gentian_starts(U self, const U *from, const U *way, float *off_x, float *off_z, uint8_t *x, uint8_t *z) {
    h6_note<0x8bc700>(self, (U)(uintptr_t)from, (U)(uintptr_t)way), *off_x = (float)(dev_next() % 1000) / 200, *off_z = (float)(dev_next() % 1000) / 200, *x = (uint8_t)(dev_next() % 6), *z = (uint8_t)(dev_next() % 6);
    return BasilMostly::out(0);
}
static U __thiscall gentian_things(U self, U *all) { return h6_note<0x72f060>(self, *all), *all = ic_p(0x15000), dev_next() % 5; }
static U __thiscall gentian_corners(U self, float *corners, U grid) {
    h6_note<7003440>(self, grid);
    for (U k = 0; k < 16; k++) if (k % 4 == 3) dev_note(7003440, ((U *)corners)[k]); else corners[k] = rpx_float();
    return dev_next();
}
static U __fastcall gentian_hit(const U *pivot, const U *one, const U *other, U from, U way, U *nearest) {
    h6_note<0x71c470>(from, way, *nearest);
    for (U k = 0; k < 3; k++) dev_note(0x71c470, pivot[k]), dev_note(0x71c470, one[k]), dev_note(0x71c470, other[k]);
    const U is = dev_next() % 7 == 0;
    if (is) *(float *)nearest = rpx_float();
    return (dev_next() & ~0xffu) | is;
}
static void gentian_way(Rng &r) {
    strewn_args(r, 4), betony_grid(r, 1), au_floats(r, 0x14700, 0x1470c, 5), arena<U>(0x60)[0] = ic_p(0x14720), arena<U>(0x60)[1] = ic_p(0x14700), arena<U>(0x60)[2] = ic_p(0x14740), apt_byte(r, 0x6c, 1), *arena<float>(0x14c14) = 1 + tarragon_float(r, 6), *arena<float>(0x14c18) = 1 + tarragon_float(r, 6);
    apt_set(IC_SELF + 0x54, (uint8_t)8), ic_self(0x58) = ic_p(0x14100), apt_set(IC_SELF + 0x5c, (uint8_t)r.range(2, 7)), apt_set(IC_SELF + 0x5d, (uint8_t)r.range(2, 7));
    for (U k = 0; k < 64; k++) *arena<U>(0x14100 + k * 4) = r.range(0, 1) ? ic_p(0x14300 + k * 4) : 0;
    for (U k = 0; k < 5; k++) *arena<U>(0x15000 + k * 4) = ic_p(0x15100 + k * 0x100), rpq_table(0x15100 + k * 0x100, swift_table(0), {{0x24, (void *)gentian_corners}}), apt_byte(r, 0x1518c + k * 0x100, 1);
}
// windows
static float *__thiscall gentian_size(U self, float *room) { return h6_note<7003441>(self), room[0] = rpx_float(), room[1] = rpx_float(), room; }
static void gentian_rows(Rng &r) {
    strewn_args(r, 0), ic_self(0xe8) = ic_p(0x14000), ic_self(0xf0) = ic_p(0x14100), ic_self(0xf4) = (U)r.range(0, 4), *arena<float>(IC_SELF + 0xf8) = tarragon_float(r, 250);
    for (U k = 0; k < 5; k++) *arena<U>(0x14100 + k * 4) = ic_p(0x14400 + k * 0x200);
    for (U at : {IC_SELF, 0x14000u, 0x14400u, 0x14600u, 0x14800u, 0x14a00u, 0x14c00u}) sweetflag_window(r, at), rpq_table(at, swift_table(0), {{0x20, (void *)gentian_size}});
}
static void gentian_table(Rng &r) {
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), rpv_global(0x13037e0) = ic_p(0x14000), au_floats(r, 0x14004, 0x1400c, 20), au_floats(r, IC_SELF + 0x8c, IC_SELF + 0x94, 90), au_floats(r, IC_SELF + 0x154, IC_SELF + 0x164, 150), au_floats(r, IC_SELF + 0x1a0, IC_SELF + 0x1b0, 5);
    ic_self(0x170) = (U)r.range(0, 5), ic_self(0x174) = (U)r.range(-1, 5), ic_self(0x1c8) = ic_p(0x14200);
}
static void gentian_sized(Rng &r) {
    strewn_args(r, 2), sweetflag_window(r, IC_SELF), rpq_table(IC_SELF, swift_table(0), {AUV(0xe4, 7003442, AuAny, AuW)});
    for (U k = 0; k < 2; k++) {
        const float was = *arena<float>(IC_SELF + 0x84 + k * 4) - *arena<float>(IC_SELF + 0x7c + k * 4);
        arena<float>(0x60)[k] = r.range(0, 5) ? was - tarragon_float(r, 150) + (r.range(0, 3) ? 0.0f : 150.0f) : was;
        const U first = 0x14000 + k * 0x100, many = (U)r.range(0, 5);
        ic_self(k ? 0x64 : 0x4c) = ic_p(first);
        for (U i = 0; i < many; i++) *arena<U>(first + i * 0x10) = ic_p(first + (i + 1) * 0x10), *arena<U>(first + i * 0x10 + 8) = r.range(0, 6) ? ic_p(0x14400 + (k * 8 + i) * 0x100) : 0;
        *arena<U>(first + many * 0x10) = 0;
        for (U i = 0; i < 8; i++) sweetflag_window(r, 0x14400 + (k * 8 + i) * 0x100);
    }
}
// something that hangs
static U __fastcall gentian_wind(float *to, U which, U seconds, U x, U z, U clock) { h6_note<0xa27260>(which & 0xff, seconds, x, z, clock); for (U k = 0; k < 3; k++) to[k] = rpx_float() / 50; return dev_next(); }
static void gentian_hangs(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<float>(0x60)[1] = r.range(0, 9) ? r.real(0, 1) / 8 : 0, *arena<U>(0x14190) = r.range(0, 3) ? 0xa : (U)r.range(0, 12), *arena<U>(0x141c0) = ic_p(0x14200), *arena<U>(0x1420c) = aspen_or_none(r, 0x14300);
    au_floats(r, IC_SELF + 0x50, IC_SELF + 0x5c, 90), *arena<float>(IC_SELF + 0xf0) = r.real(0, 310), *arena<float>(IC_SELF + 0xf4) = r.real(1, 2), apt_byte(r, IC_SELF + 0xe0, 7), ic_self(0x90) = ic_p(0x14400), au_floats(r, 0x1440c, 0x14414, 3);
    for (U k = 0; k < 3; k++) *arena<float>(IC_SELF + 0xd0 + k * 4) = *arena<float>(IC_SELF + 0x50 + k * 4) + r.real(-2, 2);
}
// a ring of fog
static U *__thiscall gentian_placed(U self, U which) { h6_note<7003443>(self, which); for (U k = 0; k < 16; k++) *arena<U>(0x14400 + k * 4) = dev_next(); return arena<U>(0x14400); }
static void gentian_ring(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x14000), rpv_global(0x13d0e34) = r.next(), ic_self(0x418) = ic_p(0x14800), ic_self(0x41c) = (U)r.range(0, 5) ? (U)r.range(0, 2) : (U)r.range(-1, 4);
    for (U k = 0x130; k < 0x14c; k += 4) *arena<float>(IC_SELF + k) = tarragon_float(r, 1);
    rpq_table(0x14000, swift_table(0), {{0xb4, (void *)gentian_placed}, AUV(0x6c, 7003444, AuAny, AuW, AuW, AuW), AUV(0xc8, 7003445, AuAny, AuW, AuW), AUV(0x34, 7003446, AuAny, AuW), AUV(0xac, 7003447, AuAny, AuW, AuW, AuW), AUV(0x50, 7003448, AuAny, AuW), AUV(0xb8, 7003449, AuAny, AuW, AuW, AuIn<16>)});
}
// music
static void gentian_music(Rng &r) {
    strewn_args(r, 1), betony_grid(r, 1), rpq_table(0x14c00, swift_table(0), {AUV(0x3c, 7003450, AuAny, AuW, AuOut<1>, AuOut<1>)}), arena<float>(0x60)[0] = tarragon_float(r, 1), *(float *)(uintptr_t)0x14002c4 = r.real(-150, 250);
    *(float *)(uintptr_t)0x10f0ec4 = tarragon_float(r, 1), rpv_global(0x12f0168) = (U)r.range(0, 1), rpv_global(0x12f016c) = 0, rpv_global(0x1341934) = aspen_or_none(r, 0x14000), rpv_global(0x1341938) = aspen_or_none(r, 0x14100);
    for (U k = 0; k < 2; k++) *arena<U>(0x1400c + k * 0x100) = ic_p(0x14200 + k * 0x100), *arena<U>(0x14018 + k * 0x100) = (U)r.range(0, 1), rpq_table(0x14000 + k * 0x100, swift_table(1), {AUV(0, 7003451, AuAny, AuW, AuW)});
    ic_self(0x64) = (U)r.range(0, 1) ? 2 : (U)r.range(0, 4), *arena<float>(IC_SELF + 0x8c) = r.range(0, 3) ? tarragon_float(r, 2) : 1, *arena<float>(IC_SELF + 0x90) = r.range(0, 3) ? tarragon_float(r, 1.2f) : 0, *arena<float>(IC_SELF + 0x94) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0x98) = tarragon_float(r, 2), ic_self(0x9c) = aspen_or_none(r, 0x14400);
}
// looks taken at random
static U __thiscall gentian_seen(U self, const U *place, const U *way, U *out) {
    h6_note<0x8af980>(self, out[0x16], out[0x17]);
    for (U k = 0; k < 3; k++) dev_note(0x8af980, place[k]), dev_note(0x8af980, way[k]);
    return *(float *)out = rpx_float(), out[0x16] = dev_next() % 3 ? ic_p(0x14600) : 0, out[0x17] = dev_next() % 9, dev_next();
}
static U __thiscall gentian_averaged(U self, const U *out) { return h6_note<0x8ae570>(self, out[0], out[4], out[0x16], out[0x17]), dev_next(); }
static void gentian_looks(Rng &r) { strewn_args(r, 0), arena<U>(0x60)[0] = ic_p(0x14000), *arena<float>(0x1400c) = tarragon_float(r, 1), au_floats(r, IC_SELF + 8, IC_SELF + 0x54, 3); }
// which way a camera goes
static void gentian_tilt(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), au_floats(r, 0x14000, 0x1400c, 3), apt_byte(r, 0x64, 1), au_floats(r, IC_SELF + 0xb0, IC_SELF + 0xbc, 0.5f);
    if (r.range(0, 7) == 0) *arena<U>(0x14000) = *arena<U>(0x14008) = 0;
    if (r.range(0, 15) == 0) *arena<U>(0x14000) = *arena<U>(0x14004) = *arena<U>(0x14008) = 0;
}
// a figure put in
static void gentian_figure(Rng &r) {
    strewn_args(r, 6), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(0, 3), arena<U>(0x60)[3] = aspen_or_none(r, 0x14100), *arena<U>(0x14014) = r.range(0, 1) ? ic_p(0x14200) : 0, apt_set(0x14205, (uint8_t)0);
    for (U k = 0; k < 5; k++) apt_set(0x14200 + k, (uint8_t)('a' + r.range(0, 9)));
    const U text = nb_text();
    arena<U>(0x60)[4] = text;
    if (r.range(0, 1)) ((U *)(uintptr_t)text)[1] = 0;
    for (U k = 0; k < 4; k++) *arena<U>(0x14018 + k * 4) = ic_p(0x14300 + k * 0x40), *arena<U>(0x14304 + k * 0x40) = ic_p(0x14500 + k * 0x40), au_floats(r, 0x14308 + k * 0x40, 0x14314 + k * 0x40, 9), *arena<U>(0x14514 + k * 0x40) = ic_p(0x14700 + k * 0x40), *arena<float>(0x14528 + k * 0x40) = r.real(-5, 5), *arena<float>(0x1452c + k * 0x40) = r.real(-5, 5), au_floats(r, 0x14700 + k * 0x40, 0x1470c + k * 0x40, 9);
    ic_self(0x124) = aspen_or_none(r, 0x14800), rpq_table(0x14800, swift_table(0), {AUV(0x14, 7003452, AuAny, AuW, AuW)});
}
static U *__fastcall gentian_drawn(U *self) { return dev_note(0xb82750, 1), rpq_table((U)(uintptr_t)self - ic_p(0), swift_table(1), {AUV(0x18, 7003453, AuAny, AuW)}), self; }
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
            {0x492f40, gentian_square, [](void *fn) { const U *a = arena<U>(0x60); return *arena<float>(BRIGHT_OUT) = ((float(__stdcall *)(U, U))fn)(a[0], a[1]), 0u; }, {all_there, known, BETONY_LAND, over, finds, {0x48c5d0, (void *)gentian_looked}, ways_made, found_gone}, {0x1311650, 0x12f4634}, 40000},
            {0x494590, gentian_over_water, says_two, {all_there, known, BETONY_LAND, {0x947720, (void *)&rpv_new<0x947720, 0x133a270, 0x178, U, U, U>}, {0x93dbf0, (void *)gentian_water}, {0x491db0, (void *)gentian_over}, {0x48c5d0, (void *)gentian_looked}, ways_made, found_gone}, {0x1311650, 0x12f4634, 0x133a270}, 40000},
            {0xb98d70, gentian_square, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]) & 0xff; }, {all_there, known, BETONY_LAND, over, finds, {0xb758e0, (void *)gentian_asked}, {0x48c5d0, (void *)gentian_herds}, ways_made, found_gone}, {0x1311650, 0x12f4634, 0x13ceee8}, 40000},
            {0x8b4b70, gentian_nearest, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U))fn)(a[0], a[1], a[2]); }, {all_there, known, BETONY_LAND, {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, AU(71b370, AuMaybe<0x14d00>, AuW, AuIn<3>, AuW), {0x8bcc90, (void *)marjoram_cell}, AU(8b4530, BasilSo, AuW, AuB), AU(7ae680, BasilMostly, AuW, AuB, AuB), {0x7e50e0, (void *)marjoram_ways}, AU(7e5100, AuAny, AuX), AU(7e6ea0, AuFirst, AuW), {0x7e8ca0, (void *)marjoram_way}}, {0x1311650, 0x130625c, 0x1309e20, 0x1311290, 0x1311294, 0x13112a0, 0x13112a8, 0x13112ac}, 60000},
            {0x71cc40, gentian_way, answers_four, {AUC(40a090, AuAt<0x14b00>), known, {0x8bc700, (void *)gentian_starts}, {0x72f060, (void *)gentian_things}, {0x71c470, (void *)gentian_hit}}, {}, 40000},
            {0x6218d0, gentian_rows, nothing, {AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>)}, {}, 40000},
            {0x6a0100, gentian_table, nothing, {AUC(402f70, AuAny), AU(6948f0, BasilMostly, AuW, AuIn<4>, AuIn<2>, AuW, AuW, AuW, AuW), AU(6a4260, AuAny, AuW), AU(694c10, AuAny, AuW), AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), AU(695220, AuAny, AuW, AuIn<4>, AuIn<1>, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13037e0}, 40000},
            {0xa27600, gentian_hangs, given_two, {AU(752680, AuAny, AuW, AuW, AuW), AU(4bd9d0, AuUpTo<2>, AuW), {0xa27260, (void *)gentian_wind}, AU(48ca20, AuAny, AuW, AuIn<3>, AuIn<3>)}, {}, 60000},
            {0x425d40, gentian_ring, nothing, {AUC(425920, AuAny), AU(9fbed0, AuFloat, AuW), AU(6a3c00, AuAny, AuW)}, {0x13d0db8, 0x13d0e34}, 40000},
            {0x9eb030, gentian_music, given, {AUC(40a090, AuAt<0x14b00>), known, AUC(6243d0, AuAny), AU(9e3190, AuAny, AuW), AU(9eafa0, AuAny, AuW), AUC(ddedd7, AuUpTo<0x8000>)}, {0x14002c4, 0x10f0ec4, 0x12f0168, 0x12f016c, 0x1341934, 0x1341938}, 60000},
            {0x8b0000, gentian_looks, given, {chance, {0x8af980, (void *)gentian_seen}, {0x8ae570, (void *)gentian_averaged}, AUC(bce010, AuAny, AuW)}, {}, 20000},
            {0x8c4730, gentian_tilt, given_two, {AU(8bfb10, AuAny, AuW)}, {}, 60000},
            {0x681810, gentian_sized, given_two, {AU(6ae7c0, AuAny, AuW, AuIn<2>), AU(6afaf0, AuAny, AuW, AuIn<4>)}, {}, 60000},
            {0xb42f50, gentian_figure, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, wordy_texts({all_there, known, AU(b849b0, AuFirst, AuW, AuW, AuW, AuW), {0xb82750, (void *)gentian_drawn}, {0xb84390, (void *)rpu_dressed}, AU(b81c80, AuAny, AuW, AuW), AU(b80330, AuAny, AuW, AuW, AuW)}), {}, 40000},
        });
    }
#endif
