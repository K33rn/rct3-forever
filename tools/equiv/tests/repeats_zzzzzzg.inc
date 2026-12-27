// Twenty-four functions: bodies carried, windows, lines that hit, cars, trails, sounds, averages, trains, herds, bones, crossings, speeds
// (forever/src/rewrite/repeats_zzzzzzg.cpp).
#if EQUIV_PART == 1
template <U AT, class... A> static float *__thiscall savory_point(U self, float *to, A... a) { h6_note<AT>(self, a...); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return to; }
static void savory_carried(Rng &r) { strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), au_floats(r, 0x14000, 0x14040, 9), samphire_part<0x12f5300, 0x15000>(r, 0, 0, IC_SELF + 0x5c, 0, true), au_floats(r, IC_SELF + 0x88, IC_SELF + 0x90, 9); }
static void savory_tabs(Rng &r) { strewn_args(r, 0), samphire_windows(r, 0x14000, {0xd4, 0xd8, 0xdc, 0xe0, 0xe4, 0xe8, 0xec, 0xf0, 0xf4, 0xf8, 0xfc}); }
// a line that hits
static void savory_hit(Rng &r) { strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14020), au_floats(r, 0x14000, 0x14030, 90), au_floats(r, IC_SELF + 0xd0, IC_SELF + 0x110, 9), ic_self(0x84) = ic_p(0x14100), *arena<float>(0x14118) = tarragon_float(r, 200) - 50; }
// a marker
static U __thiscall savory_ended(U self, U how) { return h6_note<7003373>(self, how), (dev_next() % 2 ? (void)(rpv_global(0x13429b4) = 0) : (void)0), dev_next(); }
static U __thiscall savory_seen(U self, U x, U y, float *from, float *way) { h6_note<0xcd79c0>(self, x, y); for (U k = 0; k < 3; k++) from[k] = rpx_float(), way[k] = rpx_float(); return dev_next(); }
static U __thiscall savory_met(U self, const U *from, const U *way, float *distance, float *place, uint8_t *x, uint8_t *z, uint8_t *side, U none) { h6_note<0x8c5360>(self, none); for (U k = 0; k < 3; k++) dev_note(0x8c5360, from[k]), dev_note(0x8c5360, way[k]), place[k] = rpx_float(); return *x = (uint8_t)dev_next(), *z = (uint8_t)dev_next(), *side = (uint8_t)dev_next(), *distance = rpx_float(), (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static void *__cdecl savory_room(U size) { return size == 0x110 && dev_next() % 4 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (the land always has its own)
static void savory_marker(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13429b4) = r.range(0, 2) ? 0 : ic_p(0x14000), rpq_table(0x14000, swift_table(0), {{0, (void *)savory_ended}}), rpv_global(0x12f83f0) = ic_p(0x14100), sweetflag_window(r, 0x14100), *arena<float>(0x14184) += 100, *arena<float>(0x14188) += 100, *arena<U>(0x141dc) = ic_p(0x14300), sweetflag_window(r, 0x14300), au_floats(r, 0x143d4, 0x143dc, 9);
    rpv_global(0x13429a8) = aspen_or_none(r, 0x14400), *arena<U>(0x14448) = aspen_or_none(r, 0x14500), *arena<U>(0x14648) = aspen_or_none(r, 0x14500), betony_grid(r, 1);
}
// seats, a table
static void savory_seats(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), rpq_table(IC_SELF + 0x40, swift_table(2), {AUV(0x94, 7003374, AuAt<0x14700>, AuW)}), rpq_table(0x14040, swift_table(3), {AUV(0x94, 7003375, AuAt<0x14800>, AuW)}), samphire_part<0x130b5c8, 0x15000>(r, 0, 0, IC_SELF + 0x94, 0, true), *arena<U>(0x15400) = ic_p(swift_table(0)), tarragon_ref(r, 0x14094, 1, 0x15400);
}
static float *__thiscall savory_seat(U self, float *to, U a, U row, U b) { h6_note<0xbc8500>(self, a, row, b); for (U k = 0; k < 3; k++) to[k] = rpx_float() / (dev_next() % 12 ? 1 : 3000); return to; }
static void savory_rows(Rng &r, U at, U rows) { *arena<U>(at) = ic_p(0x17000); for (U k = 0; k <= rows; k++) *arena<U>(0x17000 + k * 0x10) = k < rows ? ic_p(0x17010 + k * 0x10) : 0, *arena<U>(0x17008 + k * 0x10) = ic_p(0x17200 + k * 0x10), *arena<U>(0x17200 + k * 0x10) = (U)r.range(0, 1); }
static void savory_table(Rng &r) { strewn_args(r, 0), samphire_windows(r, 0x14000, {0x1c4, 0x1c8, 0x19c, 0x1cc, 0x1d0, 0xfc}), savory_rows(r, IC_SELF + 0xe0, (U)r.range(0, 5)), rpv_global(0x10f20c4) = r.next(), rpv_global(0x10f20cc) = r.next(); }
static void savory_chooser(Rng &r) {
    strewn_args(r, 0), samphire_windows(r, 0x14000, {0x140, 0x120, 0x128, 0x174}), savory_rows(r, IC_SELF + 0x14c, (U)r.range(0, 5)), au_floats(r, 0x14f00, 0x14f08, 300), rpq_table(0x14100, swift_table(3), {AUV(0x20, 7003376, AuAt<0x14f00>, AuW, AuX)}), rpq_table(0x14300, swift_table(4), {AUV(0xf4, 7003377, AuAt<0x14f00>, AuW, AuX)});
    if (r.range(0, 2) == 0) ic_self(0x174) = 0;
    ic_self(0x13c) = (U)r.range(0, 6), ic_self(0x138) = ic_p(0x15000), ic_self(0x11c) = ic_p(0x15100), *arena<U>(0x152cc) = ic_p(0x15400), *arena<U>(0x15404) = 6 + (U)r.range(0, 2), *arena<U>(0x15408) = ic_p(0x15500), *arena<float>(IC_SELF + 0x88) = *arena<float>(IC_SELF + 0x80) + tarragon_float(r, 90);
    for (U k = 0; k < 6; k++) *arena<U>(0x15000 + k * 8) = ic_p(0x16000 + k * 0x100), sweetflag_window(r, 0x16000 + k * 0x100), *arena<U>(0x15500 + k * 8) = ic_p(0x15600 + k * 0x80), *arena<U>(0x1566c + k * 0x80) = ic_p(0x15a00 + k * 0x20);
}
// carried on
static void savory_moves(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), au_floats(r, 0x14000, 0x14050, 1), *arena<float>(0x14000) = tarragon_float(r, 1), samphire_part<0x12f5300, 0x15000>(r, 0, 0, IC_SELF + 0x5c, 0, true), au_floats(r, 0x15070, 0x150b0, 3), au_floats(r, IC_SELF + 0x78, IC_SELF + 0x84, 90), *arena<float>(IC_SELF + 0x8c) = tarragon_float(r, 60) - 30, *arena<float>(IC_SELF + 0x90) = r.range(0, 5) ? tarragon_float(r, 0.2f) - 0.1f : 0, *arena<float>(IC_SELF + 0x98) = tarragon_float(r, 3), ic_self(0xc4) = (U)r.range(0, 3), *arena<float>(IC_SELF + 0xc8) = r.range(0, 1) ? tarragon_float(r, 1) : 0;
}
template <U ID, U HOLDER> static void savory_goes(Rng &r) {
    strewn_args(r, 2), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), arena<U>(0x60)[1] = ic_p(0x14000), samphire_part<ID, 0x15000>(r, 0, 0, 0x14700, 0, true), ic_self(HOLDER) = ic_p(0x1c000), *arena<float>(0x15118) = r.range(0, 5) ? tarragon_float(r, 90) - 10 : 0, au_floats(r, IC_SELF + 0xa0, IC_SELF + 0xac, 90);
    const float off = r.range(0, 5) ? 20 : 0;
    for (U k = 0; k < 3; k++) *arena<float>(0x14000 + k * 4) = *arena<float>(IC_SELF + 0xa0 + k * 4) + (off ? tarragon_float(r, off) - 10 : 0);
}
// a ribbon
static U __thiscall savory_quad(U self, const U *a, const U *b, const U *c, const U *d, U picture) { h6_note<0x445d40>(self, picture); for (U k = 0; k < 6; k++) dev_note(0x445d40, a[k]), dev_note(0x445d40, b[k]), dev_note(0x445d40, c[k]), dev_note(0x445d40, d[k]); return dev_next(); }
static void savory_ribbon(Rng &r) {
    strewn_args(r, 0), apt_byte(r, IC_SELF + 0x154, 9), rpv_global(0x1106c60) = r.next(), ic_self(0x15c) = (U)r.range(-1, 5), ic_self(0x158) = ic_p(0x14000), au_floats(r, 0x14000, 0x140c0, 9), ic_self(0x164) = ic_p(0x14200), rpv_global(0x13429a8) = aspen_or_none(r, 0x14400), *arena<U>(0x14448) = aspen_or_none(r, 0x14700), *arena<U>(0x14b48) = aspen_or_none(r, 0x14700), au_floats(r, 0x14860, 0x1486c, 90), au_floats(r, 0x14760, 0x1476c, 90), au_floats(r, 0x14e60, 0x14e6c, 90), au_floats(r, 0x14760, 0x1476c, 90);
}
// a sound, money
static void savory_swells(Rng &r) {
    strewn_args(r, 1), *arena<float>(0x60) = tarragon_float(r, 1), apt_byte(r, IC_SELF + 0xec, 1), *arena<float>(IC_SELF + 0x10c) = tarragon_float(r, 3);
    for (U k : {0xa0u, 0xbcu, 0xdcu, 0xe0u, 0xe4u}) *arena<float>(IC_SELF + k) = r.range(0, 4) ? tarragon_float(r, 1.2f) : (float)r.range(-1, 1);
    if (r.range(0, 3) == 0) ic_self(0xbc) = ic_self(0xa0);
}
static void savory_money(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = r.range(0, 1) ? 7 : (U)r.range(0, 8), samphire_windows(r, 0x14000, {0x120, 0x124, 0x128, 0x12c, 0x108, 0x104, 0x130, 0x110, 0x114, 0x118, 0xf8, 0xfc}), rpv_global(0x1305dd8) = aspen_or_none(r, 0x15000), apt_byte(r, 0x15068, 9), apt_byte(r, 0x15168, 9);
    for (U k = 0; k < 125; k++) ic_self(0x14c + k * 4) = r.range(0, 4) ? r.next() : 0;
}
// averages
static void savory_averages(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), au_floats(r, 0x14000, 0x14058, 9), *arena<U>(0x14058) = ic_p(0x14100), ic_self(0xb4) = (U)r.range(-1, 6), au_floats(r, 0x14100, 0x14118, 9), au_floats(r, IC_SELF + 0x58, IC_SELF + 0x70, 9), au_floats(r, IC_SELF + 0x74, IC_SELF + 0xb0, 9), ic_self(0xb0) = ic_p(0x14200), au_floats(r, 0x14200, 0x14218, 9);
    if (r.range(0, 1)) *arena<U>(0x14028) = *arena<U>(0x14030) = 0;
}
// where a train starts, a seat
static U *__thiscall savory_line(U self, U a, U b) { return h6_note<0x5f2460>(self, a, b), arena<U>(0x14000); }
static float __thiscall savory_along(U self, const U *place, float *off) { return h6_note<0x5f2560>(self, place[0], place[1], place[2]), *off = rpx_float(), rpx_float(); }
static void savory_starts(Rng &r) { strewn_args(r, 0), nt_handles(), samphire_part<0x12f5608, 0x15000>(r, 0, 0, IC_SELF + 0x100, 0, true), *arena<U>(0x14000) = (U)r.range(1, 5), *arena<U>(0x14004) = ic_p(0x14100), au_floats(r, 0x14100, 0x141b4, 9), *arena<float>(IC_SELF + 0x124) = tarragon_float(r, 200) - 100; }
static void savory_seat_of(Rng &r) { strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = (U)r.range(-1, 4), arena<U>(0x60)[1] = ic_p(0x17000), samphire_part<0x12f54e0, 0x15000>(r, 0, 0, IC_SELF + 0x30c, 0, true), *arena<U>(0x14008) = ic_p(0x14100), rpq_table(0x14140, swift_table(3), {AUV(0x94, 7003378, AuAt<0x14200>, AuW)}), au_floats(r, 0x142b0, 0x142bc, 9); }
static void savory_steps(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = aspen_or_none(r, 0x14100), ic_self(0x104) = aspen_or_none(r, 0x14200), *arena<U>(0x14314) = aspen_or_none(r, 0x14100), ic_self(0x134) = ic_p(0x14400), *arena<U>(0x144d4) = ic_p(0x4000);
    if (r.range(0, 1)) arena<U>(0x60)[0] = 0;
}
// a goal, choices
static void savory_goal(Rng &r) { strewn_args(r, 0), nt_handles(), ic_self(0xb4) = (U)r.range(0, 6), au_floats(r, IC_SELF + 0xa0, IC_SELF + 0xac, 9), rpq_table(0x14000, swift_table(3), {{0x94, (void *)&samphire_pose<7003379, U>}, {0x98, (void *)&samphire_pose_of<7003380>}}), samphire_part<0x130b5c8, 0x15000>(r, 0, 0, 0x14194, 0, true), au_floats(r, 0x15120, 0x1512c, 9); }
template <U AT> static U __thiscall savory_building(U self, U which) { return h6_note<AT>(self, which), *arena<U>(IC_SELF + 0xf4) & 7 ? ic_p(0x14100) : 0; }
static void savory_choices(Rng &r) {
    strewn_args(r, 0), samphire_windows(r, 0x14000, {0xdc, 0xe0, 0xe4, 0xe8}), au_floats(r, 0x14f00, 0x14f08, 300), rpq_table(0x14100, swift_table(3), {AUV(0x20, 7003381, AuAt<0x14f00>, AuW, AuX)}), ic_self(0xd8) = (U)r.range(-1, 4), ic_self(0xd4) = ic_p(0x15000);
    for (U k = 0; k < 16; k++) *arena<U>(0x15000 + k * 4) = k % 4 || r.range(0, 4) ? ic_p(0x16000 + k * 0x100) : 0, sweetflag_window(r, 0x16000 + k * 0x100);
}
// a herd, bones
static U __thiscall savory_joined(U self, const U *from, const U *to, U a, U b) { h6_note<0x481620>(self, a, b); for (U k = 0; k < 3; k++) dev_note(0x481620, from[k]), dev_note(0x481620, to[k]); return dev_next(); }
static void savory_herd(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), rpq_table(0x14008, swift_table(3), {{8, (void *)&samphire_pose<7003382, U>}}), samphire_part<0x13ce968, 0x15000>(r, 0, 0, 0x14100, 0), ic_self(0x4c) = (U)r.range(-1, 5), ic_self(0x48) = ic_p(0x14100), ic_self(0x54) = (U)r.range(1, 4), *arena<float>(IC_SELF + 0x50) = tarragon_float(r, 9), ic_self(0x40) = ic_p(0x14300), au_floats(r, 0x14430, 0x1443c, 90);
    for (U k = 1; k < 5; k++) tarragon_ref(r, 0x14100 + k * 0x1c, k % 3, r.range(0, 5) ? 0x15000 : 0);
}
static void savory_bends(Rng &r) { strewn_args(r, 1), *arena<float>(0x60) = tarragon_float(r, 1), ic_self(0x10) = (U)r.range(-1, 4), ic_self(0) = ic_p(0x14000), ic_self(8) = ic_p(0x14100), rpq_table(0x14108, swift_table(3), {{8, (void *)&samphire_pose<7003383, U>}}); }
static U __thiscall savory_bent(U self, float *way, const U *turn) { h6_note<0x581530>(self), dev_note(0x581530, turn[12]); for (U k = 0; k < 11; k++) if (k % 4 != 3) dev_note(0x581530, turn[k]); for (U k = 0; k < 3; k++) way[k] = rpx_float(); return dev_next(); }
static U __thiscall savory_points(U self, U *points) { return h6_note<0x5bf340>(self), *(uint8_t *)points = (uint8_t)dev_next(), points[1] = dev_next() % 4 ? ic_p(0x14200) : 0, dev_next(); }
// a crossing, what is held
static U __thiscall savory_square(U self, float x, float z, uint8_t *a, uint8_t *b) { return h6_note<0x8bcc90>(self), dev_note(0x8bcc90, *(U *)&x), dev_note(0x8bcc90, *(U *)&z), *a = (uint8_t)dev_next(), *b = (uint8_t)dev_next(), dev_next(); }
static U __thiscall savory_corner(U self, float *to, U x, U z, U which) { h6_note<0x8c0100>(self, x & 0xff, z & 0xff, which); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return dev_next(); }
static void savory_crossing(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = r.next(), *arena<U>(0x14b54) = r.next(), rpv_global(0x13d0038) = aspen_or_none(r, 0x14000), rpq_table(0x14000, swift_table(3), {AUV(0x18, 7003384, AuAny, AuW, AuW), AUV(0x1c, 7003385, AuAny, AuW, AuW), AUV(0, 7003386, BasilSo, AuW, AuW, AuW, AuW, AuW, AuW)}), *arena<U>(0x142e4) = ic_p(0x14300), *arena<float>(0x14310) = tarragon_float(r, 9) - 2, samphire_part<0x13ce968, 0x15000>(r, 0, 0, IC_SELF + 0xb4, 0), au_floats(r, 0x14430, 0x1443c, 90), ic_self(0xb0) = ic_p(0x14500), *arena<U>(0x1450c) = (U)r.range(1, 5), *arena<U>(0x14504) = ic_p(0x14600);
}
static void savory_held(Rng &r) {
    strewn_args(r, 0), rpv_global(0x10ffa14) = r.next(), au_floats(r, IC_SELF + 0x1b0, IC_SELF + 0x1f0, 3), apt_byte(r, IC_SELF + 0x220, 1), apt_byte(r, IC_SELF + 0x238, 1);
    for (U k = 0; k < 3; k++) { const U its = 0x14000 + k * 0x100; ic_self(k == 0 ? 0x1f4 : k == 1 ? 0x20c : 0x224) = r.range(0, k == 2 ? 3 : 9) ? ic_p(its) : 0, *arena<U>(its + 0x18) = ic_p(its + 0x40), *arena<U>(its + 0x40) = ic_p(its + 0x80), *arena<U>(its + 0x80) = r.range(0, 9) ? 3 : 2; }
}
template <class... A> static float *__thiscall savory_pivot(U self, float *to, const char *name) { h6_note<0x486da0>(self), dev_note(0x486da0, (U)(uintptr_t)name); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return to; }
// a train's speed
static void savory_speeds(Rng &r) {
    static const U KINDS[] = {0xd, 0x16, 0xf, 0x34, 0xa, 0x37, 0x22, 0x24, 0x3b, 0x3d, 0x2c, 0x28, 0x2d, 0x13, 0x1e, 0x45, 0x46, 0x2e, 0x2f, 0x30, 0x31, 0x44, 0x16, 0x16, 0x16, 0};
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14100), ic_self(0x60) = r.range(0, 9) ? KINDS[r.range(0, 25)] : (U)r.range(0, 0x48), au_floats(r, 0x14000, 0x14004, 1), *arena<U>(0x14010) = (U)r.range(4, 9), apt_byte(r, 0x14028, 1), apt_set<uint8_t>(0x14028, (uint8_t)(r.range(0, 4) ? 0 : 7)), *arena<float>(0x1402c) = tarragon_float(r, 9) - 4;
    *arena<U>(0x14104) = (U)r.range(0, 1), au_floats(r, 0x1410c, 0x14118, 9), *arena<float>(IC_SELF + 0x70) = r.range(0, 3) ? tarragon_float(r, 9) - 4 : tarragon_float(r, 0.002f) - 0.001f, au_floats(r, IC_SELF + 0xc8, IC_SELF + 0xd0, 3), ic_self(0x274) = (U)r.range(0, 2), apt_byte(r, IC_SELF + 0x278, 1), ic_self(0x29c) = ic_p(0x14200), *arena<float>(0x14234) = tarragon_float(r, 1), ic_self(0xf4) = (U)r.range(0, 3);
    apt_byte(r, 0x14314, 1), apt_byte(r, 0x14334, 1), samphire_part<0x12f5544, 0x15000>(r, 0, 0, IC_SELF + 0x44, 0, true), *arena<float>(0x153a4) = tarragon_float(r, 9) - 4, *arena<float>(0x156c0) = tarragon_float(r, 2);
    if (r.range(0, 9) == 0) *arena<float>(0x14110) = 0;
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
            {0x4c5620, savory_carried, given, {{0xbed440, (void *)&betony_square<0xbed440>}, SAMPHIRE_TURNS}, {0x12f5300}, 40000},
            {0x9de250, savory_tabs, nothing, {SAMPHIRE_PUT, AU(6afd40, AuAny, AuW, AuIn<4>), AU(6b0990, AuAny, AuW), AU(9d9c00, BasilSo, AuW), AU(9dd650, AuAny, AuW)}, {}, 20000},
            {0xb56510, savory_hit, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {AU(b55e90, AuFloat, AuW), AU(c1fc30, AuFirst, AuInOut<16>), AU(ceee80, BasilSo, AuW, AuIn<3>, AuIn<3>, AuW)}, {}, 40000},
            {0xa6c0e0, savory_marker, by_itself, {{0xbcdfc0, (void *)savory_room}, known, BETONY_LAND, AUC(a63450, AuAt<0x14600>), {0xcd79c0, (void *)savory_seen}, {0x8c5360, (void *)savory_met}, AU(a65730, AuAny, AuW, AuW, AuIn<16>)}, {0x13429b4, 0x12f83f0, 0x13429a8, 0x1311650}, 40000},
            {0x5c1a40, savory_seats, says_of, {AU(59a2d0, AuAny, AuW), {0xbc8500, (void *)savory_seat}}, {0x130b5c8}, 40000},
            {0xa55e40, savory_table, nothing, {SAMPHIRE_PUT, AU(6b0230, AuAny, AuW, AuW, AuW), AU(6ad0b0, AuAny, AuW, AuW), AU(be7450, AuAny, AuW, AuIn<4>), AU(6a3e90, AuAny, AuW)}, {0x10f20c4, 0x10f20cc}, 20000},
            {0x4c84e0, savory_moves, given, {AU(4c7420, AuAny, AuW), AU(5dbcd0, AuAny, AuW, AuW), AU(4c8360, AuAny, AuW, AuW, AuW)}, {0x12f5300}, 40000},
            {0xa367e0, savory_chooser, nothing, {SAMPHIRE_PUT, AU(6afd40, AuAny, AuW, AuIn<4>), AU(6b0990, AuAny, AuW), AU(981700, BasilSo, AuW), AU(be7450, AuAny, AuW, AuIn<4>), AU(6a3e90, AuAny, AuW)}, {}, 40000},
            {0x4d1c30, savory_goes<0x1309020, 0x58>, says_two, {{0xbed6e0, (void *)&betony_square<0xbed6e0>}}, {0x1309020}, 40000},
            {0x835050, savory_goes<0x1306c2c, 0x5c>, says_two, {{0xbed6e0, (void *)&betony_square<0xbed6e0>}}, {0x1306c2c}, 40000},
            {0x44d260, savory_ribbon, nothing, {AU(445270, AuAny, AuW), AU(445750, AuAny, AuW), AUC(a63450, AuAt<0x14b00>), {0x445d40, (void *)savory_quad}}, {0x1106c60, 0x13429a8}, 40000},
            {0xbf5d00, savory_swells, [](void *fn) { const float loud = ((float(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); return *(const U *)&loud; }, {AU(bf5280, AuAny, AuW), AU(bf5750, AuAny, AuW, AuW), AU(bf5240, AuAny, AuW, AuW)}, {}, 40000},
            {0x6ba290, savory_money, given, {SAMPHIRE_PUT, AU(6b0990, AuAny, AuW), AU(6afc20, AuAny, AuW), AUC(6c1da0, AuAt<0x15100>)}, {0x1305dd8}, 10000},
            {0x8ae570, savory_averages, given, {}, {}, 40000},
            {0x5ed900, savory_starts, nothing, {AU(5ec260, AuAny, AuW), {0x5f2460, (void *)savory_line}, {0x5c0720, (void *)&samphire_pose<0x5c0720>}, {0x5f2560, (void *)savory_along}, AU(5f1a80, AuFloat, AuW, AuW), AU(4d1840, AuMaybe<0x14800>, AuW)}, {0x12f5608}, 40000},
            {0x5a97b0, savory_seat_of, given_two, {AU(59c8a0, AuUpTo<5>, AuW), AU(4bf580, AuAny, AuW, AuW, AuW), AU(59c8d0, AuAt<0x14000>, AuW, AuW), {0x5c0720, (void *)&samphire_pose<0x5c0720>}}, {0x12f54e0}, 40000},
            {0x99c800, savory_steps, given, {AU(4756a0, AuFloat, AuW)}, {}, 300},
            {0x552dd0, savory_goal, answers, {AU(552780, AuAt<0x14000>, AuW), {0x5316a0, (void *)&savory_building<0x5316a0>}, {0x531730, (void *)&savory_building<0x531730>}}, {0x130b5c8}, 40000},
            {0x980160, savory_choices, nothing, {SAMPHIRE_PUT}, {}, 40000},
            {0xb88e20, savory_herd, given, {AU(b448b0, AuAt<0x14400>, AuW), SAMPHIRE_TURNS, AUC(481560, AuAny), {0x481620, (void *)savory_joined}}, {0x13ce968}, 20000},
            {0x582390, savory_bends, given, {AU(868000, AuAny, AuW, AuW), {0x581220, (void *)betony_none}, {0x5bf340, (void *)savory_points}, AU(581670, AuAny, AuW, AuW), SAMPHIRE_TURNS, {0x581530, (void *)savory_bent}, AUC(481560, AuAny), {0x481620, (void *)savory_joined}}, {}, 40000},
            {0xb17300, savory_crossing, given, {AUC(40a090, AuAt<0x14b00>), known, AUC(b79110, AuAt<0x14000>), {0xb354d0, (void *)&savory_point<0xb354d0>}, AU(b44910, AuAt<0x14200>, AuW), AU(b448b0, AuAt<0x14400>, AuW), {0x8bcc90, (void *)savory_square}, {0x8c0100, (void *)savory_corner}, AU(b7e710, AuAny, AuW, AuW)}, {0x13d0038, 0x13ce968}, 40000},
            {0x487750, savory_held, nothing, {{0x486da0, (void *)&savory_pivot<>}, AU(40c380, AuAny, AuW, AuW), AU(cc6200, AuAny, AuW, AuIn<16>)}, {0x10ffa14}, 40000},
            {0x567390, savory_speeds, given_two, {AUC(40e660, AuAt<0x14300>), AUC(40e590, AuAt<0x14320>)}, {0x12f5544}, 40000},
        });
    }
#endif
