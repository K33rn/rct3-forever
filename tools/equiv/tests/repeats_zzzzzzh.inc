// Nineteen functions: a camera led, a gull, gauges, lines of time, trails, fog, slopes, poses, panels, clouds of particles, outlines
// (forever/src/rewrite/repeats_zzzzzzh.cpp).
#if EQUIV_PART == 1
#define MELILOT_HIDES AU(6b0990, AuAny, AuW)
#define MELILOT_PUT_SHOWN AU(6afd40, AuAny, AuW, AuIn<4>)
#define MELILOT_WRITER {0x699ea0, (void *)&rpv_new<0x699ea0, 0x12f84c8, 0x38>}
// a camera led, a gull
static void melilot_led(Rng &r) {
    strewn_args(r, 1), nt_handles(), samphire_part<0x13112f0, 0x15000>(r, 0, 0, IC_SELF + 0x3c, 0), *arena<U>(0x14084) = ic_p(0x14200), rpq_table(0x14208, swift_table(2), {{8, (void *)&samphire_pose<7003387, U>}}), rpq_table(IC_SELF + 8, swift_table(3), {AUV(0x18, 7003388, AuAny, AuW, AuW)}), au_floats(r, IC_SELF + 0x28, IC_SELF + 0x30, 2), *arena<float>(IC_SELF + 0x30) = tarragon_float(r, 9), apt_byte(r, IC_SELF + 0x203, 1);
}
static void melilot_gull(Rng &r) {
    static const U STAGES[] = {0, 0, 1, 1, 2, 3, 4, 5};
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), samphire_part<0x1342680, 0x15000>(r, 0, 0, IC_SELF + 0x120, 0), tarragon_ref(r, IC_SELF + 0x13c, 1, r.range(0, 3) ? 0x15000 : 0), au_floats(r, 0x15080, 0x150c0, 9), ic_self(0x68) = r.range(0, 9) ? 0x200 : 0x201, ic_self(0x6c) = STAGES[r.range(0, 7)], ic_self(0xc4) = (U)r.range(0, 3), *arena<float>(IC_SELF + 0x158) = tarragon_float(r, 20), apt_byte(r, IC_SELF + 0x15c, 1);
    rpv_global(0x1106c54) = aspen_or_none(r, 0x14000);
    for (U k : {0x14000u, 0x14400u}) *arena<float>(k + 0x48) = tarragon_float(r, 1500), *arena<float>(k + 0x54) = tarragon_float(r, 500);
}
static void melilot_gauge(Rng &r) { samphire_gauge(r), *arena<float>(0x15040) = tarragon_float(r, 3); }
// lines of time
static U __thiscall melilot_on_paper(U self, float *to, const U *from) { return h6_note<0x99c2a0>(self, from[0], from[1]), to[0] = rpx_float(), to[1] = rpx_float(), dev_next(); }
static void melilot_lines(Rng &r) {
    strewn_args(r, 0), nt_handles(), ic_self(0xf4) = r.range(0, 15) ? ic_p(0x14000) : 0, ic_self(0xe8) = ic_p(0x14800), *arena<float>(IC_SELF + 0xdc) = tarragon_float(r, 9), ic_self(0xec) = (U)r.range(0, 7), ic_self(0x104) = ic_p(0x14600), sweetflag_window(r, 0x14600), ic_self(0xe0) = ic_p(0x14a00), *arena<U>(0x14b58) = ic_p(0x14700), sweetflag_window(r, 0x14700), sweetflag_window(r, IC_SELF);
    for (U k = 0; k < 8; k++) *arena<U>(0x14800 + k * 4) = ic_p(0x14900 + k * 8), *arena<U>(0x14904 + k * 8) = ic_p(0x16000 + k * 0x200), *arena<U>(0x16194 + k * 0x200) = (U)r.range(-1, 3), *arena<U>(0x1618c + k * 0x200) = ic_p(0x17c00 + k * 0x10), rpq_table(0x17c00 + k * 0x10, swift_table(3), {AUV(0xfc, 7003389, AuAny, AuW, AuW), AUV(0xf4, 7003390, AuFloat, AuW)});
    *arena<U>(0x14c3c) = (U)r.range(0, 9), *arena<float>(0x14c30) = tarragon_float(r, 50), rpv_global(0x13413b0) = 0, *(float *)(uintptr_t)0x13413b0 = 9 + tarragon_float(r, 9), samphire_part<0x13ce5ec, 0x15000>(r, 0, 0, 0x14098, 0), *arena<U>(0x14d4c) = ic_p(0x14e00), samphire_part<0x13ce600, 0x15400>(r, 1, 1, 0x14e00, 1, true), *arena<float>(0x154bc) = tarragon_float(r, 9);
    for (U k = 1; k < 8; k++) tarragon_ref(r, 0x14e00 + k * 0x1c, k + 1, 0x15400);
}
// trails, fog
static void melilot_trails(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = r.next() & ~(r.range(0, 1) ? 0 : 0xffu), rpv_global(0x1106c60) = r.next(), rpv_global(0x13d0db8) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {AUV(0xb8, 7003391, AuAny, AuW, AuW, AuW)}), ic_self(8) = ic_p(0x15000), ic_self(0x10) = (U)r.range(-1, 3);
    const U none = (U)r.range(0, 6);
    for (U k = 0; k < 4; k++) {
        const U its = 0x15000 + k * 0x1018, first = (U)r.range(0, 300), many = (U)r.range(0, 5);
        apt_set<uint8_t>(its, k != none), *arena<U>(its + 8) = first, *arena<U>(its + 12) = first + many, *arena<float>(its + 0x10) = tarragon_float(r, 30);
        for (U i = first; i < first + many; i++) au_floats(r, its + 0x18 + (i & 127) * 0x20, its + 0x30 + (i & 127) * 0x20, 9), *arena<float>(its + 0x30 + (i & 127) * 0x20) = *arena<float>(its + 0x10) - tarragon_float(r, 6) + 0.5f;
    }
}
static U __thiscall melilot_fog(U self, U *fog) { h6_note<7003392>(self); for (U k = 0; k < 8; k++) fog[k] = dev_next(); return fog[0] = dev_next() % 8 ? 3 : 1, ((float *)fog)[3] = rpx_float() * 9, ((float *)fog)[4] = rpx_float() * 9, dev_next(); }
static U __thiscall melilot_cells(U self, U eye, U *first, U *last, U *starts, U *ends) { h6_note<0x8beef0>(self, eye), *first = dev_next() % 3, *last = *first + dev_next() % 4 - 1; for (U k = 0; k < 8; k++) starts[k] = dev_next() % 3, ends[k] = starts[k] + dev_next() % 4 - 1; return dev_next(); }
static U __thiscall melilot_state(U *, const U *look, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(0x4164c0, look[0]), dev_note(0x4164c0, look[1]), dev_next(); }
static void melilot_fogged(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {{0x90, (void *)melilot_fog}, AUV(0xb8, 7003393, AuAny, AuW, AuW, AuIn<16>), AUV(0xa0, 7003394, AuAny, AuW, AuW), AUV(0xa4, 7003395, AuAny, AuW, AuW, AuW), AUV(0xac, 7003396, AuAny, AuW, AuW, AuW), AUV(0x44, 7003397, AuAny, AuW, AuW)});
    rpv_global(0x1400304) = r.next(), rpv_global(0x1106dc1 & ~3u) = r.range(0, 1) ? 0 : r.next(), rpv_global(0x1103c58) = ic_p(0x14100), rpv_global(0x13115c4) = r.next(), apt_set<uint8_t>(IC_SELF + 0x3c, 5), ic_self(0x40) = ic_p(0x15000), au_floats(r, IC_SELF + 0xc, IC_SELF + 0x1c, 9);
    for (U k = 0; k < 3; k++) *(float *)(uintptr_t)(0x14002a0 + k * 4) = r.real(-1, 1), *(float *)(uintptr_t)(0x14002c0 + k * 4) = r.real(-9, 9);
    for (U k = 0; k < 40; k++) au_floats(r, 0x15004 + k * 0x34, 0x1500c + k * 0x34, 9), apt_byte(r, 0x15030 + k * 0x34, 1);
}
// slopes, a gate, a climber
static void melilot_ground(Rng &r) {
    static const U SIDES[] = {1, 2, 4, 8, 1, 2, 4, 8, 0, 3};
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14b54) = ic_p(0x14c00), au_floats(r, 0x14c0c, 0x14c14, 9), *arena<float>(0x14c14) = *arena<float>(0x14c18) = 4, ic_self(0x120) = (U)r.range(0, 11), ic_self(0x124) = (U)r.range(0, 9), ic_self(0x128) = (U)r.range(0, 9), ic_self(0x12c) = (U)r.range(0, 9), ic_self(0x130) = SIDES[r.range(0, 9)], ic_self(0x134) = (U)r.range(-3, 9);
    const float some = r.range(0, 1) ? 2 : 0.7f;
    for (U k = 0; k < 2; k++) *arena<float>(0x14000 + k * 8) = ((float)ic_self(0x128 + k * 4) + 0.5f) * 4 + *arena<float>(0x14c0c + k * 4) + r.real(-some, some);
    *arena<float>(0x14004) = tarragon_float(r, 14), *arena<U>(0x14dc0) = ic_p(0x14e00), *arena<float>(0x14fbc) = tarragon_float(r, 2), samphire_part<0x13ce3f8, 0x15000>(r, 0, 0, IC_SELF + 0x17c, 0, true), *arena<U>(0x150c0) = ic_p(0x14e00), savory_rows(r, IC_SELF + 0x1c4, (U)r.range(0, 4));
}
static void melilot_gate(Rng &r) { static const U SIDES[] = {1, 2, 4, 8, 0, 3, 5, 9}; strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14f00), arena<U>(0x60)[1] = r.next() & ~(r.range(0, 1) ? 0 : 0xffu), *arena<U>(0x14b54) = ic_p(0x14c00), au_floats(r, 0x14c0c, 0x14c1c, 9), ic_self(0x7c) = (U)r.range(0, 90), ic_self(0x80) = (U)r.range(0, 90), ic_self(0x84) = SIDES[r.range(0, 7)]; }
static U __fastcall melilot_between(float *way, const U *one, const U *other, U part) { for (U k = 0; k < 3; k++) dev_note(0xcc5c80, one[k]), dev_note(0xcc5c80, other[k]); dev_note(0xcc5c80, part); const bool none = dev_next() % 9 == 0; for (U k = 0; k < 3; k++) way[k] = none ? 0 : rpx_float(); return dev_next(); }
static void melilot_climber(Rng &r) { strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14040), au_floats(r, 0x14000, 0x14040, 1), *arena<float>(0x68) = tarragon_float(r, 1), apt_byte(r, IC_SELF + 0x120, 4); }
// a message, a strip of time
static U __thiscall melilot_measured(U writer, float *size, U **text, U kind, U a, U b, U across) { return h6_note<0x692710>(writer, kind, a, b, across), nb_note(0x692710, *text), size[0] = 9 * rpx_float(), size[1] = 9 * rpx_float(), dev_next(); }
static void melilot_message(Rng &r) {
    strewn_args(r, 0), samphire_windows(r, 0x14000, {0xd4, 0xd8, 0xdc, 0xe0, 0xe4, 0xe8, 0xec}), sweetflag_window(r, IC_SELF), rpq_table(IC_SELF, swift_table(3), {AUV(0x118, 7003398, BasilSo, AuW)}), rpq_table(0x14100, swift_table(4), {{0xf4, (void *)&thyme_name<7003399>}}), apt_byte(r, IC_SELF + 0xf0, 1), apt_byte(r, IC_SELF + 0xf1, 1), apt_byte(r, IC_SELF + 0xf2, 1);
    *arena<U>(0x140cc) = aspen_or_none(r, 0x14e00), *arena<U>(0x14e0c) = ic_p(0x14e80), *arena<float>(0x14e88) = tarragon_float(r, 90), *arena<float>(0x14e8c) = tarragon_float(r, 90), rpv_global(0x12f84c8) = aspen_or_none(r, 0x14f00);
    for (U at : {0x1302bd8u, 0x13037e0u, 0x12fec4cu, 0x10eed40u, 0x10eed48u}) rpv_global(at) = r.next();
}
static void melilot_strip(Rng &r) { strewn_args(r, 0), sweetflag_window(r, 0x14000), ic_self(0x104) = ic_p(0x14000), apt_byte(r, 0x14094, 1), *arena<float>(IC_SELF + 0x8c) = tarragon_float(r, 50) - 25, *arena<float>(IC_SELF + 0xdc) = 1 + tarragon_float(r, 90), *arena<float>(IC_SELF + 0x114) = r.range(0, 9) ? tarragon_float(r, 700) : -40, rpv_global(0x12f84c8) = aspen_or_none(r, 0x14f00), rpv_global(0x1301978) = r.next(), rpv_global(0x12f9cc4) = r.next(); }
// under the pointer
static U __thiscall melilot_hit(U self, const U *from, const U *way, float *distance, const U *flags, const U *also) { h6_note<0x48c300>(self, flags[0], flags[1], also[0], also[1]); for (U k = 0; k < 3; k++) dev_note(0x48c300, from[k]), dev_note(0x48c300, way[k]); return *distance = rpx_float(), dev_next() % 5 ? ic_p(0x15000) : 0; }
static void melilot_square(Rng &r) {
    strewn_args(r, 6), nt_handles();
    for (U k = 0; k < 6; k++) arena<U>(0x60)[k] = ic_p(0x14000 + k * 0x10);
    au_floats(r, 0x14000, 0x14008, 900), *arena<U>(0x14b54) = ic_p(0x14c00), au_floats(r, 0x14c0c, 0x14c1c, 4), rpv_global(0x12f83f0) = ic_p(0x14100), sweetflag_window(r, 0x14100), *arena<float>(0x14184) += 100, *arena<float>(0x14188) += 100, rpv_global(0x13429a8) = aspen_or_none(r, 0x14400), *arena<U>(0x14448) = aspen_or_none(r, 0x14500), *arena<U>(0x14648) = aspen_or_none(r, 0x14500), *(float *)(uintptr_t)0x1106d08 = 1;
    rpv_global(0x130b5c8) = 1, betony_class<0x10e00>(r, 0x15000, 0, {}, r.range(0, 5) ? 2 : 1), samphire_part<0x130bbec, 0x15400>(r, 0, 1, 0x150b8, 1), betony_class<0x10f80>(r, 0x15c00, 3, {}, 2), tarragon_ref(r, IC_SELF + 0x144, 0, r.range(0, 1) ? 0x15000 : 0x15c00), samphire_part<0x13ce3bc, 0x15800>(r, 0, 2, IC_SELF + 0x17c, 2);
}
// a view from anywhere
static void melilot_view(Rng &r) {
    static const U WHOSE[] = {0, 0x14600, 0x14800, 0x16000, 0x14a00};
    strewn_args(r, 0), rpv_global(0x13429a8) = aspen_or_none(r, 0x14400), ic_self(0x308) = r.range(0, 3) ? ic_p(0x14800) : 0, betony_grid(r, 1);
    for (U k : {0x14448u, 0x14648u}) { const U its = WHOSE[r.range(0, 4)]; *arena<U>(k) = its ? ic_p(its) : 0; }
    *arena<U>(0x14c24) = ic_p(0x16000), au_floats(r, 0x16000, 0x16800, 90);
    for (U k = 0; k < 2; k++) { const float each = 1 + tarragon_float(r, 9); *arena<float>(0x14c14 + k * 4) = each, *arena<float>(0x14c1c + k * 4) = (r.range(0, 9) ? 1 : -1) / each; }
}
// a look, a list
static U __fastcall melilot_turned_over(U *turn) { for (U k = 0; k < 11; k++) if (k % 4 != 3) dev_note(0xbee0c0, turn[k]); return betony_rows(turn), dev_next(); }
static void melilot_look(Rng &r) { strewn_args(r, 3), arena<U>(0x60)[1] = ic_p(0x14100), arena<U>(0x60)[2] = ic_p(0x14200), au_floats(r, 0x14000, 0x14300, 2); if (r.range(0, 9) == 0) for (U k = 0x14010; k < 0x14040; k += 4) *arena<U>(k) = 0; }
static void melilot_list(Rng &r) {
    strewn_args(r, 0), samphire_windows(r, 0x14000, {0xfc, 0x104, 0x108, 0x10c, 0x110, 0x114}), sweetflag_window(r, IC_SELF), rpq_table(0x14000, swift_table(3), {AUV(0xe4, 7003400, AuAny, AuW)}), ic_self(0x100) = ic_p(0x14800), *arena<U>(0x1489c) = ic_p(0x14900), *arena<U>(0x1495c) = (U)r.range(0, 4), *arena<U>(0x14960) = ic_p(0x14a00), ic_self(0x118) = ic_p(0x14b00), ic_self(0x11c) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) *arena<U>(0x14b00 + k * 4) = aspen_or_none(r, 0x14c00 + k * 0x100);
}
// a cloud
static U *__thiscall melilot_copy(U *to, const U *from) { for (U k = 0; k < 0x24; k++) to[k] = from[k]; return dev_note(0x9c60c0, from[0]), to; }
static U *__thiscall melilot_assigned(U *to, const U *from) { dev_note(0x9c6170, (U)(uintptr_t)to); for (U k = 0; k < 0x24; k++) to[k] = from[k]; return to; }
static U __thiscall melilot_mover(U self, U it, float *its, U world) { h6_note<0x9cbdf0>(self, it, world, ((U *)its)[0], ((U *)its)[0x1f]); for (U k = 4; k < 7; k++) its[k] = rpx_float(); return dev_next(); }
static void melilot_cloud(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), rpq_table(IC_SELF - 0x40, swift_table(0), {AUV(0, 7003401, AuAny, AuW, AuW)}), *arena<float>(0x14000) = tarragon_float(r, 1), *arena<float>(0x1400c) = tarragon_float(r, 1), ic_self(0x5c) = (U)r.range(-1, 4), ic_self(0x54) = ic_p(0x15000), ic_self(0x90) = (U)r.range(0, 2), ic_self(0x8c) = ic_p(0x14100), ic_self(0x94) = aspen_or_none(r, 0x14200), *arena<float>(IC_SELF + 0x20) = tarragon_float(r, 1), ic_self(8) = (U)r.range(-1, 1);
    for (U k = 0; k < 4; k++) *arena<float>(0x15000 + k * 0x90) = tarragon_float(r, 1), *arena<float>(0x15004 + k * 0x90) = 0.3f + tarragon_float(r, 3), au_floats(r, 0x15010 + k * 0x90, 0x1501c + k * 0x90, 90), apt_byte(r, 0x1507c + k * 0x90, 1), *arena<U>(0x15080 + k * 0x90) = (U)r.range(0, 1);
    for (U k = 0; k < 3; k++) *(float *)(uintptr_t)(0x13d29c0 + k * 4) = tarragon_float(r, 3);
}
// outlines
static void melilot_outlines(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x13d0db8) = ic_p(0x14f00), rpq_table(0x14f00, swift_table(0), {AUV(0xb8, 7003402, AuAny, AuW, AuW, AuW), AUV(0xac, 7003403, AuAny, AuW, AuW, AuW)}), rpv_global(0x1400304) = r.next(), rpv_global(0x13d0e34) = r.next(), samphire_part<0x130b5c8, 0x15000>(r, 0, 1, IC_SELF + 0x1b8, 0), ic_self(0x1cc) = (U)r.range(-1, 2), ic_self(0x1b4) = ic_p(0x14000), *arena<U>(0x140f4) = ic_p(0x14100), ic_self(0x1f4) = ic_p(0x14300), ic_self(0x1f8) = (U)r.range(-1, 9);
    for (U k = 0; k < 10; k++) *arena<float>(0x14308 + k * 0x10) = r.range(0, 5) ? tarragon_float(r, 5) : 2;
    *arena<float>(0x14200) = tarragon_float(r, 9), *arena<U>(0x14204) = ic_p(0x14500), *arena<U>(0x14208) = (U)r.range(0, 4), samphire_part<0x1341344, 0x15400>(r, 1, 2, 0x141d0, 1), *arena<U>(0x15440) = ic_p(0x17000), *arena<U>(0x15448) = (U)r.range(0, 3);
    for (U k = 0; k < 5; k++) *arena<float>(0x14530 + k * 0x58) = *arena<float>(0x14200) + tarragon_float(r, 3) - 1, tarragon_ref(r, 0x17008 + k * 0x28, k + 2, r.range(0, 5) ? 0x15000 : 0);
}
// a swinger, choices
static void melilot_swings(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), au_floats(r, 0x14000, 0x14040, 9), *arena<float>(0x14000) = tarragon_float(r, 1), *arena<float>(0x14004) = tarragon_float(r, 9), samphire_part<0x12f5300, 0x15000>(r, 0, 0, IC_SELF + 0x5c, 0, true), au_floats(r, 0x15090, 0x1509c, 1), *arena<float>(IC_SELF + 0x94) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0x88) = r.real(-4, 4), *arena<float>(IC_SELF + 0x98) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0x9c) = r.range(0, 4) ? r.real(-1, 1) : 0, ic_self(0xc0) = (U)r.range(0, 1), ic_self(0xc4) = (U)r.range(0, 3), *arena<float>(IC_SELF + 0xc8) = r.range(0, 1) ? r.real(-1, 1) : 0, *arena<float>(IC_SELF + 0xd0) = tarragon_float(r, 3);
}
static U melilot_helper() { return dev_note(0x436190, 1), rpv_global(0x1305be4) = ic_p(0x14f00), dev_next(); }
static void melilot_choices(Rng &r) {
    static const U WHO[] = {0, ~0u, 1};
    strewn_args(r, 1), arena<U>(0x60)[0] = r.next() & ~(r.range(0, 3) ? 0 : 0xffu), ic_self(0xe0) = r.range(0, 7) ? ic_p(0x14000) : 0, sweetflag_window(r, 0x14000), *arena<U>(0x14128) = (U)r.range(0, 9), ic_self(0xf8) = ic_p(0x14200), *arena<U>(0x14204) = (U)r.range(0, 9), ic_self(0xfc) = (U)r.range(0, 9), ic_self(0x100) = (U)r.range(0, 9), ic_self(0x104) = (U)r.range(0, 9), ic_self(0xec) = (U)r.range(0, 19), ic_self(0x118) = (U)r.range(0, 3), *arena<float>(IC_SELF + 0xf4) = tarragon_float(r, 4), apt_byte(r, IC_SELF + 0xe4, 3), rpv_global(0x10edbb0) = (U)r.range(0, 5), rpv_global(0x12f83f0) = ic_p(0x14300), sweetflag_window(r, 0x14300);
    if (const U who = WHO[r.range(0, 2)]; true) rpv_global(0x1305be4) = who == 1 ? ic_p(0x14f00) : who;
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
            {0x8b79c0, melilot_led, given, {AU(833850, AuAt<0x14000>, AuW), SAMPHIRE_TURNS, AUC(40a090, AuAt<0x14700>), AU(8f6760, AuFloat, AuW, AuW, AuW, AuW)}, {0x13112f0}, 40000},
            {0xa13340, melilot_gull, given, {chance, AU(a113d0, BasilSo, AuW), AU(a11680, AuAny, AuW), AU(a114a0, BasilSo, AuW), AU(a11570, AuAny, AuW), AUC(444090, AuAt<0x14400>), AUC(436770, AuAny), AU(944250, AuMaybe<0x14800>, AuW, AuIn<3>, AuIn<3>, AuX), AU(a12ee0, AuAny, AuW, AuW), AU(a0f990, BasilSo, AuW, AuIn<3>, AuW), AU(a12990, AuAny, AuW), AU(a123b0, AuAny, AuW), AU(a0ffe0, AuAny, AuW, AuIn<3>, AuW)}, {0x1342680, 0x1106c54}, 40000},
            {0xacef90, melilot_gauge, nothing, {AU(6ace50, AuAny, AuW), AUC(402f70, AuAny), {0x695e80, (void *)samphire_line}}, {0x13ce434}, 3000},
            {0x99e8e0, melilot_lines, nothing, {AU(989080, AuUpTo<5>, AuW), MELILOT_HIDES, AU(989090, AuAt<0x14c00>, AuW, AuW), {0x99c2a0, (void *)melilot_on_paper}, MELILOT_PUT_SHOWN, AU(98a670, AuAt<0x14d00>, AuW), SAMPHIRE_PUT, AU(6a4b10, AuAny, AuW, AuW, AuW, AuW)}, {0x13413b0, 0x13ce5ec, 0x13ce600}, 20000},
            {0x9640f0, melilot_trails, given, {AU(445270, AuAny, AuW), {0x445d40, (void *)savory_quad}, AU(445750, AuAny, AuW)}, {0x1106c60, 0x13d0db8}, 10000},
            {0x8cafd0, melilot_fogged, nothing, {AU(cd69c0, AuAny, AuW), {0x8beef0, (void *)melilot_cells}, AU(4377e0, AuAny, AuW, AuH, AuIn<16>), {0x4164c0, (void *)melilot_state}, AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x1400304, 0x1106dc0, 0x1103c58, 0x13115c4, 0x14002a0, 0x14002a4, 0x14002a8, 0x14002c0, 0x14002c4, 0x14002c8}, 20000},
            {0xab1f20, melilot_ground, [](void *fn) { const double high = ((long double(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); return dev_note(7003404, ((const U *)&high)[1]), ((const U *)&high)[0]; }, {AUC(40a090, AuAt<0x14b00>), known, AU(aaf3c0, AuAt<0x14d00>, AuW), AU(a96ee0, AuFloat, AuW, AuW, AuW)}, {0x13ce3f8}, 40000},
            {0xb16010, melilot_gate, says_two, {AUC(40a090, AuAt<0x14b00>), known, {0xbed6e0, (void *)&betony_square<0xbed6e0>}}, {}, 40000},
            {0x7c6e70, melilot_climber, given_three, {SAMPHIRE_TURNS, {0xcc5c80, (void *)melilot_between}, {0xbed6e0, (void *)&betony_square<0xbed6e0>}}, {}, 40000},
            {0x672df0, melilot_message, nothing, wordy_texts({all_there, MELILOT_WRITER, AU(6ad0b0, AuAny, AuW, AuW), MELILOT_HIDES, MELILOT_PUT_SHOWN, AU(6a9e50, AuAny, AuW, AuW, AuW), SAMPHIRE_PUT, {0x692710, (void *)melilot_measured}, tipped}), {0x12f84c8, 0x1302bd8, 0x13037e0, 0x12fec4c, 0x10eed40, 0x10eed48}, 20000},
            {0x99efe0, melilot_strip, nothing, wordy_texts({all_there, MELILOT_WRITER, pictured, ref_gone, AU(6957f0, AuAny, AuW, AuIn<4>, AuW, AuW, AuW), {0x695220, (void *)woodruff_written}, prints, AU(6ace50, AuAny, AuW)}), {0x12f84c8, 0x1301978, 0x12f9cc4}, 10000},
            {0xa9a030, melilot_square, given_six, {AUC(40a090, AuAt<0x14b00>), known, AUC(a63450, AuAt<0x14600>), {0xcd79c0, (void *)savory_seen}, AUC(44cc40, AuAny), {0x48c300, (void *)melilot_hit}, AU(849d20, AuMaybe<0x14800>, AuW), AU(7c1e00, AuMaybe<0x15800>, AuW), {0x8c5360, (void *)savory_met}}, {0x12f83f0, 0x13429a8, 0x1106d08, 0x130b5c8, 0x130bbec, 0x13ce3bc}, 40000},
            {0x438140, melilot_view, nothing, {all_there, known, BETONY_LAND, AUC(a63450, AuAt<0x14600>), AU(cd7bb0, AuFirst, AuW), AU(cd6850, AuAny, AuW, AuW), chance, {0xbed970, (void *)&betony_square<0xbed970>}}, {0x13429a8, 0x1311650}, 40000},
            {0xbbd970, melilot_look, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U, U))fn)(0, ic_p(0x14000), a[0], a[1], a[2]), 0u; }, {{0xbed970, (void *)&betony_square<0xbed970>}, {0xbee0c0, (void *)melilot_turned_over}}, {}, 40000},
            {0xa35890, melilot_list, nothing, {SAMPHIRE_PUT, AU(a35440, AuAny, AuW, AuOut<4>, AuW)}, {}, 40000},
            {0x9c75e0, melilot_cloud, given, {{0x9c60c0, (void *)melilot_copy}, {0x9cbdf0, (void *)melilot_mover}, AU(9d26f0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW), {0x9c6170, (void *)melilot_assigned}, AU(9c6b90, AuAny, AuW), AU(9c69d0, BasilSo, AuW)}, {0x13d29c0, 0x13d29c4, 0x13d29c8}, 40000},
            {0x99a270, melilot_outlines, nothing, {camera, AU(998ef0, AuAny, AuW, AuW, AuW, AuW), AU(9888f0, AuMaybe<0x14800>, AuW), AU(999310, AuAny, AuW)}, {0x13d0db8, 0x1400304, 0x14002fc, 0x13d0e34, 0x130b5c8, 0x1341344}, 20000},
            {0x4c8740, melilot_swings, given, {AU(4c8110, AuAny, AuW, AuW, AuW), AU(4c58f0, AuAny, AuW), chance, AU(4c4c00, AuAny, AuW)}, {0x12f5300}, 40000},
            {0x68d840, melilot_choices, given, {AU(68d750, AuAny, AuW), {0x436190, (void *)melilot_helper}, AU(69b140, AuAny, AuW), AU(69b150, AuAny, AuW), {0x6aac50, (void *)&betony_point<0x6aac50, 2, U>}, {0x6ad560, (void *)&betony_point<0x6ad560, 2>}, AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), MELILOT_HIDES}, {0x1305be4, 0x10edbb0, 0x12f83f0}, 40000},
        });
    }
#endif
