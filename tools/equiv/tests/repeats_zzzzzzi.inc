// Twenty-four functions: panels laid out, a ruler, a picture framed, looks weighed, a loose car, a sweeper, a keeper, gulls, a train that
// waits, squares in sight, clips, views, a slider (forever/src/rewrite/repeats_zzzzzzi.cpp).
#if EQUIV_PART == 1
#define VALERIAN_SHOW AUC(a63450, AuAt<0x14400>)
template <U AT, U MANY> static U __thiscall valerian_point(U self, U a, U b, float *one, float *other) { h6_note<AT>(self, a, b); for (U k = 0; k < MANY; k++) one[k] = rpx_float(), other[k] = rpx_float(); return dev_next(); }
// a tip, a frame, a ruler
static void valerian_tip(Rng &r) { strewn_args(r, 0), samphire_windows(r, 0x14000, {0xd8, 0xdc, 0xe0}), sweetflag_window(r, IC_SELF), rpq_table(0x14000, swift_table(2), {{0x20, (void *)&betony_point<7003405, 2>}}), apt_byte(r, 0x140d8, 1), *arena<float>(IC_SELF + 0xe4) = tarragon_float(r, 300) - 50, *arena<float>(IC_SELF + 0xe8) = tarragon_float(r, 300) - 50; }
static void valerian_frame(Rng &r) { strewn_args(r, 0), sweetflag_window(r, IC_SELF), ic_self(0xdc) = aspen_or_none(r, 0x14000); }
static void valerian_ruler(Rng &r) {
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), *arena<float>(IC_SELF + 0xd4) = r.range(0, 4) ? 0.1f + tarragon_float(r, 60) : (float)r.range(1, 9) * 5, ic_self(0xd8) = aspen_or_none(r, 0x14000), *arena<float>(0x14000) = tarragon_float(r, 60);
    rpv_global(0x12f84c8) = aspen_or_none(r, 0x14f00), rpv_global(0x1301978) = r.next(), rpv_global(0x12f9cc4) = r.next();
}
// a rider's view
static U __thiscall valerian_ahead(U self, U along, U track, U a, U b, float *more, U part, U c, float *first, U d, float *second, U e) { h6_note<0x5da220>(self, along, track, a, b, part, c), dev_note(0x5da220, d), dev_note(0x5da220, e), *more = rpx_float(); for (U k = 0; k < 3; k++) first[k] = rpx_float(), second[k] = rpx_float(); return BasilMostly::out(0); }
static void valerian_seen(Rng &r) {
    static const U SEATED[] = {1, 3, 1, 3, 1, 0, 2};
    strewn_args(r, 8), nt_handles(), arena<U>(0x60)[1] = ic_p(0x14000), arena<U>(0x60)[4] = ic_p(0x14100), arena<float>(0x60)[6] = tarragon_float(r, 9), arena<U>(0x60)[7] = ic_p(0x14200), au_floats(r, 0x14000, 0x1400c, 9), apt_byte(r, IC_SELF + 0x1c0, 9), samphire_part<0x12f50d4, 0x15000>(r, 0, 0, IC_SELF + 0xc0, 0, true);
    *arena<float>(0x15768) = tarragon_float(r, 9), *arena<U>(0x15414) = ic_p(0x14300), apt_set(0x14309, (uint8_t)(r.range(0, 9) ? 2 : r.range(0, 3))), *arena<U>(0x14410) = r.next() | (r.range(0, 9) ? 0x200 : 0), ic_self(0x164) = SEATED[r.range(0, 6)], au_floats(r, IC_SELF + 0x220, IC_SELF + 0x250, 1), *arena<float>(IC_SELF + 0x2a0) = r.real(-3, 3);
    *arena<U>(0x14218) = r.next() & ~(r.range(0, 9) ? 8u : 0), *arena<U>(0x142e4) = (U)r.range(0, 4);
}
// looks
static void valerian_looks(Rng &r) {
    strewn_args(r, 0), rpv_global(0x130654c) = 0, betony_class<0x10e00>(r, 0x15000, 0, {}, 1), ic_self(0x60) = ic_p(0x14000), ic_self(0x48) = (U)r.range(-1, 5), rpv_global(0x13068f8) = ic_p(0x16800), rpv_global(0x13068fc) = (U)r.range(0, 6);
    for (U k = 0; k < 5; k++) {
        const U its = 0x15000 + k * 0x500;
        *arena<U>(its) = ic_p(swift_table(0)), *arena<U>(0x14004 + k * 0x14) = ic_p(0x1c000 + k * 0x40), *arena<U>(0x1c00c + k * 0x40) = ic_p(its);
        for (U at = its + 0x418; at < its + 0x440; at += 4) *arena<float>(at) = tarragon_float(r, 1.5f);
    }
    if (r.range(0, 9) == 0) for (U k = 0; k < 5; k++) for (U at : {0x43cu, 0x438u}) *arena<float>(0x15000 + k * 0x500 + at) = 5;
}
// a loose car
static void valerian_loose(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), *arena<U>(0x14b54) = ic_p(0x14c00), ic_self(0x60) = (U)r.range(0x2d, 0x32), au_floats(r, IC_SELF + 0x70, IC_SELF + 0x74, 9), au_floats(r, IC_SELF + 0x130, IC_SELF + 0x170, 2), ic_self(0x170) = (U)r.range(97, 101), au_floats(r, IC_SELF + 0x184, IC_SELF + 0x188, 3), au_floats(r, IC_SELF + 0x19c, IC_SELF + 0x1a4, 2), *arena<float>(IC_SELF + 0x1a4) = tarragon_float(r, 4);
    ic_self(0x29c) = ic_p(0x14000), *arena<U>(0x14000) = r.range(0, 5) ? ~0u : 3, *arena<U>(0x140bc) = (U)r.range(1, 6), au_floats(r, 0x140d0, 0x140d8, 1), au_floats(r, 0x14084, 0x1408c, 1);
    ic_self(0xc0) = ic_p(0x14200), ic_self(0xc4) = (U)r.range(-1, 3), samphire_part<0x12f50d4, 0x15000>(r, 0, 0, 0x14200, 0, true), rpq_table(0x15000, swift_table(0), {AUV(0x20, 7003406, AuAny, AuW, AuW)});
    for (U k = 1; k < 3; k++) tarragon_ref(r, 0x14200 + k * 0x1c, 0, 0x15000);
}
// a sweeper
static void valerian_sweeps(Rng &r) {
    static const U WORK[] = {0xe, 0xe, 0xe, 0xe, 0xe, 0xe, 0xe, 0, 3};
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), samphire_part<0x1306bf8, 0x15000>(r, 0, 0, IC_SELF + 0x1bc, 0), rpq_table(0x15000, swift_table(0), {AUV(0, 7003407, AuAny, AuW, AuW)}), au_floats(r, 0x15050, 0x1505c, 9), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 9), rpq_table(IC_SELF, swift_table(2), {AUV(0xdc, 7003408, AuAny, AuW), AUV(0x13c, 7003409, AuAny, AuW)});
    ic_self(0x190) = WORK[r.range(0, 8)], ic_self(0x194) = (U)r.range(0, 8), *arena<float>(IC_SELF + 0x118) = tarragon_float(r, 3), *arena<float>(IC_SELF + 0xbc) = tarragon_float(r, 6), ic_self(0x414) = r.range(0, 9) ? (U)r.range(0, 5) : r.next(), au_floats(r, IC_SELF + 0x520, IC_SELF + 0x52c, 9), ic_self(0x198) = ic_p(0x14200), ic_self(0x1a0) = (r.next() << 16) | (U)r.range(0, 9), ic_self(0x51c) = aspen_or_none(r, 0x14000), rpq_table(0x14000, swift_table(3), {AUV(0, 7003410, AuAny, AuW, AuW)}), rpv_global(0x130625c) = aspen_or_none(r, 0x14100);
}
// a keeper
static U __thiscall valerian_before(U self, U a, U b, float *place, float *way) { return valerian_point<7003411, 3>(self, a, b, place, way); }
static void valerian_keeper(Rng &r) {
    static const U KINDS[][2] = {{0, 1}, {0, 1}, {1, 0}, {1, 0}, {2, 3}};
    const auto &kind = KINDS[r.range(0, 4)];
    strewn_args(r, 0), nt_handles(), samphire_part<0x13d01dc, 0x15000>(r, 0, 0, IC_SELF + 0x60, 0), rpv_global(0x13d01dc) = kind[0], rpv_global(0x1103b50) = kind[1], apt_byte(r, IC_SELF + 0xc1, 3), apt_byte(r, IC_SELF + 0xd8, 2), ic_self(0xe0) = r.range(0, 5) ? 0 : ic_p(0x14800), au_floats(r, IC_SELF + 0xb0, IC_SELF + 0xbc, 9);
    if (r.range(0, 5) == 0) apt_set(IC_SELF + 0xc1, (uint8_t)1);
    rpq_table(0x14800, swift_table(3), {{0x34, (void *)&betony_point<7003412, 3, U>}, AUV(0xc, 7003413, AuFloat, AuW), {0x18, (void *)valerian_before}}), *arena<U>(0x15040) = ic_p(swift_table(3));
}
static U __thiscall valerian_door(U self, U square, U pose) { return h6_note<0x58a6c0>(self, square, pose), ic_p(0x14800); }
// a gull
static U __fastcall valerian_leader(U self) { return h6_note<0xa151f0>(self), *arena<U>(0x14010); }
static void valerian_gull(Rng &r) {
    strewn_args(r, 1), *arena<float>(0x60) = tarragon_float(r, 1), *arena<U>(0x14010) = aspen_or_none(r, 0x15000), au_floats(r, 0x15080, 0x150c0, 2), ic_self(0x68) = r.range(0, 3) ? 0x100 : 0x102, au_floats(r, IC_SELF + 0xf0, IC_SELF + 0xfc, 9), *arena<float>(IC_SELF + 0x148) = r.range(0, 5) ? tarragon_float(r, 90) : 314.5f, apt_byte(r, IC_SELF + 0x14c, 1), au_floats(r, IC_SELF + 0x150, IC_SELF + 0x160, 5), ic_self(0x160) = (U)r.range(0, 3), ic_self(0x164) = ic_p(0x14100), ic_self(0x16c) = (U)r.range(-2, 5), rpv_global(0x133b4cc) = r.next();
}
// a train that waits
static void valerian_waits(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpq_table(IC_SELF, swift_table(3), {AUV(0x68, 7003414, AuAt<0x14200>, AuW)}), samphire_part<0x130b5c8, 0x15000>(r, 0, 0, 0x14394, 0, true), au_floats(r, 0x150f0, 0x15130, 9);
}
// light, a herd
static U __thiscall valerian_locked(U picture, U *held, U a, U b, U c, U d) { return h6_note<0xbe6920>(picture, a, b, c, d), held[1] = ic_p(0x15000), (U)(uintptr_t)held; }
static U __thiscall valerian_texture(U self, U named, U a, U b, U c, U d, U e, U f, U g) { return h6_note<0xbe6d40>(self, named, a, b, c, d), dev_note(0xbe6d40, e), dev_note(0xbe6d40, f), dev_note(0xbe6d40, g), self; }
static U __thiscall valerian_library(U self, U **name) { return h6_note<0xbdf160>(self), nb_note(0xbdf160, *name), dev_next(); }
static void valerian_light(Rng &r) { strewn_args(r, 0), rpv_global(0x13d0e04) = r.next(); }
static void valerian_herd(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[1] = ic_p(0x14000), arena<U>(0x60)[2] = ic_p(0x14200), arena<U>(0x60)[3] = r.next() & ~(r.range(0, 1) ? 0 : 0xffu), *arena<float>(0x60) = tarragon_float(r, 1), au_floats(r, 0x14050, 0x14090, 3), *arena<U>(0x140e4) = ic_p(0x14100), au_floats(r, 0x14108, 0x14114, 6), au_floats(r, 0x14200, 0x1420c, 2), *arena<U>(0x14b54) = ic_p(0x14c00), au_floats(r, IC_SELF + 0x74, IC_SELF + 0x78, 5);
    if (r.range(0, 9) == 0) *arena<U>(0x14200) = *arena<U>(0x14208) = 0;
}
// squares in sight
static U __thiscall valerian_sight(U self, const U *from, const U *to, const U *step, float *first, float *last) {
    h6_note<7003415>(self);
    for (U k = 0; k < 3; k++) dev_note(7003415, from[k]), dev_note(7003415, to[k]), dev_note(7003415, step[k]);
    dev_note(7003415, ((U *)first)[0]), dev_note(7003415, ((U *)last)[0]);
    if (*last < 32000) *first = (float)(dev_next() % 9) / 4, *last = *first + (float)(dev_next() % 13) / 4 - 0.5f;
    else *first = rpx_float(), *last = *first + 9;
    return dev_next();
}
static void valerian_squares(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {{0x20, (void *)valerian_sight}}), *arena<U>(0x14b54) = ic_p(0x14c00), rpq_table(0x14c00, swift_table(1), {AUV(0x2c, 7003416, AuAny, AuW, AuW, AuW, AuW)}), apt_set(0x14c04, (uint8_t)r.range(0, 9)), apt_set(0x14c05, (uint8_t)r.range(0, 9)), au_floats(r, 0x14c0c, 0x14c1c, 9); }
static std::vector<U> valerian_order() { std::vector<U> all = {0x12dffe0, 0x12dffe4}; for (U k = 0; k < 96; k++) all.push_back(0x12c7fe0 + k * 4); return all; }
// clips
static void valerian_clips(Rng &r) {
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), ic_self(0x3c) = aspen_or_none(r, 0x15000), *arena<float>(IC_SELF + 0xc4) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0xdc) = 1 + tarragon_float(r, 60), ic_self(0xe0) = (U)r.range(-1, 4), ic_self(0xe8) = ic_p(0x14b00), ic_self(0xf4) = (U)r.range(-1, 3), ic_self(0xfc) = ic_p(0x14c00), au_floats(r, 0x14b00, 0x14b20, 9), au_floats(r, 0x14c00, 0x14c20, 60);
    ic_self(0xf0) = ic_p(0x14000), *arena<U>(0x140e0) = ic_p(0x14200), *arena<U>(0x14370) = ic_p(0x14400), *arena<U>(0x14558) = aspen_or_none(r, 0x14600), *arena<U>(0x14684) = ic_p(0x14800), *arena<U>(0x148f4) = ic_p(0x14a00), *arena<U>(0x14a00) = ic_p(0x14a10), *arena<U>(0x14a10) = r.range(0, 5) ? r.next() | 1 : 0, *arena<U>(0x14a18) = ic_p(0x14a40), *arena<float>(0x14a44) = tarragon_float(r, 9);
}
// views, times kept, walking
static void valerian_behind(Rng &r) {
    strewn_args(r, 0), ic_self(0xec) = r.range(0, 9) ? 0 : 1, rpv_global(0x13429a8) = aspen_or_none(r, 0x14600), *arena<U>(0x14448) = aspen_or_none(r, 0x14a00), *arena<U>(0x14648) = aspen_or_none(r, 0x14a00), au_floats(r, IC_SELF + 0xf0, IC_SELF + 0xfc, 90), *arena<float>(IC_SELF + 0x100) = tarragon_float(r, 90), *arena<float>(IC_SELF + 0x104) = r.range(0, 5) ? r.real(-3, 3) : 0, apt_byte(r, IC_SELF + 0x2b7, 1);
    for (U k : {0x14788u, 0x14b88u, 0x14988u, 0x14d88u}) *arena<float>(k) = tarragon_float(r, 9);
}
static void valerian_times(Rng &r) {
    const float most = r.range(0, 1) ? 1 : 0.01f;
    strewn_args(r, 1), *arena<float>(0x60) = tarragon_float(r, most);
    for (U k = 0; k < 64; k++) *arena<float>(IC_SELF + 0x1d0 + k * 4) = tarragon_float(r, most);
    ic_self(0x2d0) = r.range(0, 5) ? (U)r.range(0, 63) : 63, ic_self(0x2d4) = r.range(0, 1) ? ic_self(0x2d0) : (U)r.range(0, 63), ic_self(0x2d8) = r.range(0, 1) ? ic_self(0x2d0) : (U)r.range(0, 63);
}
static void valerian_walks(Rng &r) { strewn_args(r, 2), *arena<float>(0x60) = tarragon_float(r, 1), arena<U>(0x60)[1] = ic_p(0x14000), au_floats(r, IC_SELF + 0xa0, IC_SELF + 0xac, 5), *arena<float>(0x14918) = r.real(-2, 9); const float off = r.range(0, 1) ? 9 : 0.3f; for (U k = 0; k < 12; k += 4) *arena<float>(0x14000 + k) = *arena<float>(IC_SELF + 0xa0 + k) + r.real(-off, off); }
// buttons, panels
static void valerian_buttons(Rng &r) { strewn_args(r, 0), sweetflag_window(r, IC_SELF), au_floats(r, IC_SELF + 0x8c, IC_SELF + 0x94, 50), *arena<float>(IC_SELF + 0x168) = r.real(-4, 4), ic_self(0x16c) = (U)r.range(0, 3), ic_self(0x170) = (U)r.range(0, 4), ic_self(0x174) = aspen_or_none(r, 0x14000), ic_self(0x178) = aspen_or_none(r, 0x14100), rpv_global(0x12f83f0) = r.next(); }
static void valerian_panel(Rng &r) { strewn_args(r, 0), samphire_windows(r, 0x14000, {0xf4, 0x18c, 0x168, 0x120, 0x144}), rpq_table(0x14000, swift_table(2), {{0x20, (void *)&betony_point<7003417, 2>}, {0xf4, (void *)&betony_point<7003418, 2>}}), ic_self(0x190) = ic_p(0x14800), *arena<U>(0x14878) = (U)r.range(0, 3); }
// a link
static void valerian_link(Rng &r) {
    static const U AT[] = {0x74, 0x90, 0xac, 0xc8};
    strewn_args(r, 1), au_floats(r, 0x14880, 0x1488c, 90), au_floats(r, 0x14980, 0x1498c, 90), rpv_global(0x13429a8) = aspen_or_none(r, 0x14600), ic_self(0xe0) = (U)r.range(0, 4), arena<U>(0x60)[0] = r.range(0, 9) ? ic_self(r.range(0, 1) ? 0x64 : 0x68) : r.next();
    for (U k = 0; k < 4; k++) ic_self(AT[k]) = ic_p(0x14000 + k * 0x40), *arena<U>(0x1400c + k * 0x40) = r.range(0, 9) ? ic_p(0x14200 + k * 0x40) : 0, ic_self(AT[k] + 0x10) = r.range(0, 5) ? ic_p(0x14800) : 0, apt_byte(r, IC_SELF + AT[k] + 0x14, 1);
    rpq_table(0x14840, swift_table(0), {AUV(0xc, 7003419, AuAny, AuW, AuIn<3>)}), rpq_table(0x14850, swift_table(1), {AUV(8, 7003420, AuAny, AuW, AuW, AuW)});
}
static U __thiscall valerian_where(U self, U *to) { return h6_note<0x8b0320>(self), to[0] = dev_next(), to[1] = dev_next(), to[2] = dev_next(), (U)(uintptr_t)to; }
// by hand
static U __thiscall valerian_ground(U self, U *there) { return h6_note<0x7143c0>(self, there[4], there[5]), there[11] = dev_next() % 90, dev_next(); }
static void valerian_hand(Rng &r) {
    strewn_args(r, 1), nt_handles(), apt_byte(r, IC_SELF + 0x114, 1), rpv_global(0x12f56d8) = (U)r.range(-9, 20), apt_byte(r, IC_SELF + 0x298, 1), apt_byte(r, IC_SELF + 0x2dc, 1), ic_self(0x2f0) = (U)r.range(-20, 90), apt_byte(r, IC_SELF + 0x2f9, 1), au_floats(r, IC_SELF + 0x300, IC_SELF + 0x30c, 9), rpv_global(0x12f83f0) = ic_p(0x14100), sweetflag_window(r, 0x14100), *arena<float>(0x14184) += 100, *arena<float>(0x14188) += 100, *arena<U>(0x141dc) = ic_p(0x14200), au_floats(r, 0x1427c, 0x14284, 90), au_floats(r, 0x142d4, 0x142dc, 9);
    rpv_global(0x13429a8) = aspen_or_none(r, 0x14600), *arena<U>(0x14448) = aspen_or_none(r, 0x14a00), *arena<U>(0x14648) = aspen_or_none(r, 0x14a00), betony_grid(r, 1);
    for (U k : {0x14740u, 0x14b40u, 0x14940u, 0x14d40u}) au_floats(r, k, k + 12, 1);
    if (r.range(0, 9) == 0) for (U k : {0x14740u, 0x14b40u, 0x14940u, 0x14d40u}) *arena<U>(k) = *arena<U>(k + 8) = 0;
}
// bars, a slider, a gull that keeps off the ground
static U __thiscall valerian_inside(U self, float *to) { h6_note<7003421>(self); for (U k = 0; k < 4; k++) to[k] = rpx_float() * 9; return dev_next(); }
static U __thiscall valerian_about(U self, float *to, U how) { h6_note<7003422>(self, how); for (U k = 0; k < 4; k++) to[k] = rpx_float() * 9; return dev_next(); }
static void valerian_bars(Rng &r) { strewn_args(r, 0), samphire_windows(r, 0x14000, {0x164, 0x168}), rpq_table(IC_SELF, swift_table(3), {{0xf4, (void *)valerian_inside}}), au_floats(r, IC_SELF + 0x154, IC_SELF + 0x164, r.range(0, 1) ? 30 : 9), au_floats(r, IC_SELF + 0x8c, IC_SELF + 0x94, 30); }
static void valerian_slider(Rng &r) {
    strewn_args(r, 1), rpv_global(0x13e6d00) = ic_p(0x14000), au_floats(r, 0x14194, 0x141a0, 5), *arena<U>(0x14190) = r.range(0, 1) ? ic_p(IC_SELF) : r.next(), ic_self(0x1c) = r.next() & ~(r.range(0, 9) ? 0x80000u : 0), ic_self(0xbc) = ic_p(0x14200), ic_self(0xc4) = ic_p(0x14300), ic_self(0xc8) = ic_p(0x14400), *arena<float>(IC_SELF + 0xc0) = tarragon_float(r, 20);
    rpq_table(IC_SELF, swift_table(3), {{0x70, (void *)valerian_about}}), rpq_table(0x14200, swift_table(2), {AUV(0x14, 7003423, AuFloat, AuW), AUV(0x68, 7003424, AuAny, AuW, AuIn<4>)}), *arena<U>(0x14300) = *arena<U>(0x14400) = ic_p(swift_table(2));
}
static void valerian_off(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<float>(0x60)[1] = tarragon_float(r, 1), au_floats(r, 0x14000, 0x1400c, 1), au_floats(r, IC_SELF + 0x80, IC_SELF + 0xb0, 1), *arena<float>(IC_SELF + 0xb4) = tarragon_float(r, 5) - 1; }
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
            {0x6a9600, valerian_tip, nothing, {SAMPHIRE_PUT}, {}, 40000},
            {0x52d5d0, valerian_seen, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]) & 0xff; }, {AU(5c0040, AuAt<0x14700>, AuW), AU(5dbcd0, BasilMostly, AuW, AuInOut<1>), {0x5da220, (void *)valerian_ahead}, AUC(4e4670, AuMaybe<0x14800>), AU(4e4a00, AuFloat, AuW, AuW), {0xbfb0b0, (void *)samphire_swung}, AUC(481560, AuAt<0x14900>), AU(481620, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW)}, {0x12f50d4}, 40000},
            {0x9aa2d0, valerian_frame, nothing, {AUC(402f70, AuAny), AU(6950b0, AuAny, AuW, AuIn<4>, AuW, AuW, AuW, AuW), {0x695e80, (void *)samphire_line}}, {}, 40000},
            {0xac8ff0, valerian_ruler, nothing, wordy_texts({all_there, MELILOT_WRITER, AU(6ace50, AuAny, AuW), prints, {0x695e80, (void *)samphire_line}, {0x695220, (void *)woodruff_written}}), {0x12f84c8, 0x1301978, 0x12f9cc4}, 20000},
            {0x773ad0, valerian_looks, nothing, {{0x773510, (void *)&betony_grown<0x773510, 0x17000>}}, {0x130654c, 0x13068f8, 0x13068fc}, 40000},
            {0x563e20, valerian_loose, answers_of, {AUC(40a090, AuAt<0x14b00>), known, SAMPHIRE_TURNS, {0x8bcc90, (void *)savory_square}, AUC(436770, AuAny), AU(93dbf0, AuMaybe<0x14800>, AuW, AuW, AuW, AuOut<1>, AuX), AU(525a50, AuAny, AuW, AuW)}, {0x12f50d4}, 40000},
            {0x798650, valerian_sweeps, given, wordy_texts({all_there, known, AU(7c9e60, BasilMostly, AuW, AuW), AU(7c4970, AuUpTo<4>, AuW, AuW), AU(7c3100, AuAny, AuW), AU(7c2f40, BasilSo, AuW, AuIn<3>, AuIn<3>, AuW), {0x754540, (void *)woodruff_can}, AU(7975c0, AuAny, AuW, AuW), {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, AU(71b370, AuUpTo<3>, AuW, AuIn<3>, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(7c2ac0, BasilSo, AuW, AuW, AuW)}), {0x1306bf8, 0x130625c}, 40000},
            {0xb1ca90, valerian_keeper, nothing, {alloc, known, AU(b5f790, AuAny, AuW), AU(b856e0, AuMaybe<0x14700>, AuW, AuW), {0x58a6c0, (void *)valerian_door}, AU(b87eb0, AuAt<0x14600>, AuW), {0xbed6e0, (void *)&betony_square<0xbed6e0>}}, {0x13d01dc, 0x1103b50}, 40000},
            {0xa16740, valerian_gull, given, {AUC(436770, AuAny), AU(941d00, AuMaybe<0x14800>, AuW, AuW, AuW), AU(a15ea0, AuAny, AuW), {0xa151f0, (void *)valerian_leader}, AU(a14660, BasilMostly, AuW, AuIn<3>, AuW, AuW, AuW), AU(a16210, BasilSo, AuW, AuW), AU(a15050, AuAny, AuW, AuW), AU(a19e30, BasilSo, AuW, AuIn<3>, AuW, AuW), AU(a158d0, AuMaybe<0x15400>, AuW), chance, AU(963fa0, AuAny, AuW, AuW, AuIn<3>, AuW), {0xbedac0, (void *)&betony_square<0xbedac0>}}, {0x133b4cc}, 40000},
            {0x5edbe0, valerian_waits, nothing, {AU(5ec260, AuAt<0x14600>, AuW), AU(5f2560, AuFloat, AuW, AuIn<3>, AuW), AU(531730, AuAt<0x14300>, AuW, AuW), AU(5f1a80, AuFloat, AuW, AuW), AU(4d1840, AuMaybe<0x14800>, AuW)}, {0x130b5c8}, 40000},
            {0x9fe380, valerian_light, nothing, wordy_texts({{0xbcdfc0, (void *)&lovage_alloc<0x44>}, {0xbdf160, (void *)valerian_library}, {0xbe6d40, (void *)valerian_texture}, {0xbe6920, (void *)valerian_locked}, AU(be6970, AuAny, AuW, AuW, AuW)}), {0x13d0e04}, 300},
            {0xb66ad0, valerian_herd, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, {AUC(40a090, AuAt<0x14b00>), known, {0x8bcc90, (void *)savory_square}, AU(b621b0, BasilSo, AuW, AuIn<3>, AuIn<3>, AuIn<3>, AuW, AuW), {0xbed6e0, (void *)&betony_square<0xbed6e0>}}, {}, 40000},
            {0x8e7260, valerian_squares, [](void *fn) { return ((void(__stdcall *)(U))fn)(*arena<U>(0x60)), 0u; }, {AUC(40a090, AuAt<0x14b00>), known, AU(8bcf80, AuAny, AuW, AuW, AuW, AuOut<1>, AuOut<1>)}, valerian_order(), 10000},
            {0x88b0a0, valerian_clips, nothing, {AUC(402f70, AuAny), AU(484c70, AuFloat, AuW), AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), {0x695e80, (void *)samphire_line}, AU(884680, AuFloat, AuW, AuW)}, {}, 40000},
            {0x6304a0, valerian_behind, nothing, {VALERIAN_SHOW, {0xbfb0b0, (void *)samphire_swung}, {0xbedac0, (void *)&betony_square<0xbedac0>}}, {0x13429a8}, 40000},
            {0x436eb0, valerian_times, given, {}, {}, 40000},
            {0x58c800, valerian_walks, says_two, {AU(4d1840, AuMaybe<0x14800>, AuW), {0xbed6e0, (void *)&betony_square<0xbed6e0>}}, {}, 40000},
            {0x667990, valerian_buttons, nothing, {alloc, {0x6ad560, (void *)&betony_point<0x6ad560, 2>}, AU(667710, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>)}, {0x12f83f0}, 40000},
            {0x6daec0, valerian_panel, nothing, {AU(6d4870, AuAny, AuW), SAMPHIRE_PUT, MELILOT_HIDES, shows}, {}, 40000},
            {0x473320, valerian_link, given, {alloc, VALERIAN_SHOW, AU(4712b0, AuMaybe<0x14800>, AuW), AU(4719f0, AuMaybe<0x14800>, AuW), AU(448200, AuMaybe<0x14800>, AuW), AU(471be0, AuMaybe<0x14800>, AuW), AU(772b50, AuAt<0x14900>, AuW), AU(a62ef0, AuAny, AuW, AuIn<3>), AU(652c50, AuAny, AuW, AuW, AuW, AuW), AU(843c30, AuAny, AuW, AuOut<3>), AU(833850, AuAny, AuW), AU(664da0, AuAny, AuW, AuW, AuW), {0x8b0320, (void *)valerian_where}}, {0x13429a8}, 40000},
            {0x719080, valerian_hand, given, {{0xbcdfc0, (void *)savory_room}, known, BETONY_LAND, VALERIAN_SHOW, AU(5f79d0, AuAny, AuW), AU(717260, AuAny, AuW), AU(718d90, AuAny, AuW, AuW), {0xcd79c0, (void *)savory_seen}, no_handle, gone, {0x7143c0, (void *)valerian_ground}}, {0x12f56d8, 0x12f83f0, 0x13429a8, 0x1311650}, 40000},
            {0x6a3e90, valerian_bars, nothing, {AU(6a4ab0, AuFloat, AuW), AU(6a4b10, AuAny, AuW, AuW, AuW, AuW), MELILOT_HIDES, MELILOT_PUT_SHOWN}, {}, 40000},
            {0xc603a0, valerian_slider, given, {}, {0x13e6d00}, 40000},
            {0xa0f6f0, valerian_off, given_two, {AU(a0f590, AuFloat, AuW, AuIn<3>)}, {}, 40000},
        });
    }
#endif
