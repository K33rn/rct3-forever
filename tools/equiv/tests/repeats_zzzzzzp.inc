// Ten functions: tabs, a scenario's page, challenges, whether a guest would do a thing, a guest at a stall, cameras passed and that follow, a figure in its
// editor, a train that goes on, an animal that looks for its way (forever/src/rewrite/repeats_zzzzzzp.cpp).
#if EQUIV_PART == 1
static float *__thiscall zinnia_size(U self, float *to) { return dev_note(7003520, self), to[0] = rpx_float(), to[1] = rpx_float(), to; }
static U **__thiscall zinnia_scoped(U **to, U **name, U scope) { return nb_note(0x4b7940, *name), dev_note(0x4b7940, scope), *to = (U *)(uintptr_t)wordy_any(), to; }
static U **__fastcall zinnia_after(U **to, const uint16_t *letters, U **with) { for (U k = 0; letters && letters[k]; k++) dev_note(0x442120, letters[k]); return nb_note(0x442121, *with), *to = (U *)(uintptr_t)wordy_any(), to; }
static U **__thiscall zinnia_before(U **text, U **to, const uint16_t *letters) { nb_note(0x4420e0, *text); for (U k = 0; letters && letters[k]; k++) dev_note(0x4420e1, letters[k]); return *to = (U *)(uintptr_t)wordy_any(), to; }
static U *__fastcall zinnia_about(U *to) { return dev_note(0xa41620, 1), *to = wordy_any(), to; }
static void zinnia_windows(Rng &r, U first, U many, U step) { for (U k = 0; k < many; k++) sweetflag_window(r, first + k * step); }
static const std::pair<U, void *> ZINNIA_PUT[] = {AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6b0990, AuAny, AuW)};
static RprStubs zinnia_put(RprStubs more) { for (const auto &s : ZINNIA_PUT) more.push_back(s); return more; }
// tabs
static U __thiscall zinnia_button(U self, U in_it, U **name, U which, U looks) { return h6_note<0x67be80>(self, in_it, which, looks), nb_note(0x67be80, *name), ic_p(0x14400 + dev_next() % 4 * 0x100); }
static U __thiscall zinnia_said(U self, U *to, U which) { return h6_note<7003521>(self, which), *to = wordy_any(), (U)(uintptr_t)to; }
static void zinnia_tabs(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1), sweetflag_window(r, IC_SELF), rpv_global(0x12f5048) = r.next(), rpv_global(0x13038dc) = r.next(), rpv_global(0x12f83f0) = ic_p(0x14900), zinnia_windows(r, 0x14400, 6, 0x100);
    rpq_table(IC_SELF, swift_table(0), {{0x20, (void *)zinnia_size}}), ic_self(0x11c) = ic_p(0x14000), rpq_table(0x14000, swift_table(1), {AUV(0x70, 7003522, AuUpTo<4>, AuW), AUV(0x78, 7003523, AuAny, AuW, AuW), {0x74, (void *)zinnia_said}});
    ic_self(0x100) = ic_p(0x15000), ic_self(0x108) = (U)r.range(0, 3), rpq_table(0x15100, swift_table(2), {AUV(0, 7003524, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) *arena<U>(0x15000 + k * 4) = aspen_or_none(r, 0x15100);
}
// a scenario's page
static float __thiscall zinnia_high_for(U self, U by) { return h6_note<7003525>(self, by), rpx_float(); }
static void zinnia_page(Rng &r) {
    strewn_args(r, 0), rpv_global(0x134292c) = (U)r.range(0, 1), rpv_global(0x1306194) = aspen_or_none(r, 0x14800), rpv_global(0x12f9570) = r.next(), rpv_global(0x13060fc) = aspen_or_none(r, 0x14700);
    *arena<U>(0x149dc) = wordy_any(), *arena<U>(0x149e0) = wordy_any(), zinnia_windows(r, 0x15000, 16, 0x100), sweetflag_window(r, IC_SELF);
    for (U k = 0; k < 9; k++) ic_self(0xdc + k * 4) = ic_p(0x15000 + k * 0x100);
    ic_self(0x100) = (U)r.range(0, 3), ic_self(0x104) = ic_p(0x16000), ic_self(0x108) = (U)r.range(0, 2), ic_self(0x110) = ic_p(0x15900), ic_self(0x114) = ic_p(0x15a00), ic_self(0x118) = ic_p(0x15b00);
    for (U at : {IC_SELF + 0u, 0x15900u, 0x15a00u}) rpq_table(at, swift_table(0), {{0x20, (void *)zinnia_size}, {0x24, (void *)zinnia_high_for}});
    for (U i = 0; i < 2; i++)
        for (U k = 0; k < 0x14; k++) *arena<U>(0x16000 + i * 0x50 + k * 4) = k < 3 || r.range(0, 1) ? ic_p(0x15000 + (U)r.range(0, 15) * 0x100) : 0;
}
// whether a guest would do a thing
static float __fastcall zinnia_worse(U self) { return dev_note(0x7f4940, self), (float)(dev_next() % 1000) / 900; }
static float __cdecl zinnia_luck() { return dev_note(0x475180, 1), dev_next() % 3 ? (float)(dev_next() & 0xffff) / 65536.0f : (float)(dev_next() % 100) / 700; }
static void zinnia_would(Rng &r) {
    strewn_args(r, 4), nt_handles(), arena<U>(0x60)[2] = ic_p(0x14000), arena<U>(0x60)[3] = r.range(0, 9) ? ic_p(0x14100) : 0, *arena<U>(0x1409c) = ic_p(0x14200), rpv_global(0x130694c) = 0, swift_ref(r, IC_SELF + 0x31c, 0x14, ic_p(0x14300)), rpv_global(0x1341930) = aspen_or_none(r, 0x14400), rpv_global(0x1305dd8) = aspen_or_none(r, 0x14500);
    U what = 0;
    for (U bit : {0u, 1u, 5u, 6u, 8u, 13u, 17u}) if (r.range(0, 3) == 0) what |= 1u << bit;
    *arena<U>(0x14228) = what, *arena<U>(0x14230) = r.range(0, 4) ? 1u << r.range(1, 5) : r.next(), *arena<U>(0x1425c) = (U)r.range(0, 12), *arena<U>(0x1446c) = (U)r.range(0, 5), *arena<U>(0x1445c) = r.next(), apt_byte(r, 0x14568, 1);
    for (U at : {0x41cu, 0x420u, 0x428u, 0x42cu}) *arena<float>(IC_SELF + at) = tarragon_float(r, 2.2f);
    ic_self(0x44c) = (U)r.range(0, 900);
}
// a guest at a stall
static void __thiscall zinnia_says(U self, U what, RpnReference one, RpnReference other_one) { h6_note<7003526>(self, what), rpn_let_go(7003526, one.words), rpn_let_go(7003527, other_one.words); }
template <U AT> static U __thiscall zinnia_kept(U *slot, const U *ref) { return h6_note<AT>((U)(uintptr_t)slot, ref[0], ref[5], ref[6] & 0xff), dev_next(); }
static U __thiscall zinnia_where(U self, U which) { const U v = dev_next(); return h6_note<7003528>(self, which), v % 4 ? v % 5 : ~0u; }
static U __thiscall zinnia_turned_to(U self, U what, U step) { return h6_note<0x7cd220>(self, what, step), ic_self(0x190) = what, ic_self(0x194) = step, dev_next(); }   // (what it does from now on)
static void zinnia_stall(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<float>(0x60)[0] = tarragon_float(r, 3), rpv_global(0x12f4c64) = 0, rpv_global(0x12f53f0) = 1, rpv_global(0x12f5494) = 2, rpv_global(0x12f4e84) = 3, rpv_global(0x10edbd8) = r.range(0, 4) == 0;
    ic_self(0x190) = r.range(0, 7) ? 0xa : (U)r.range(0, 1), ic_self(0x194) = (U)r.range(0, 7), ic_self(0xb8) = (U)r.range(0, 20), *arena<float>(IC_SELF + 0xbc) = tarragon_float(r, 9);
    ic_self(0x468) = (U)r.range(0, 4000), *arena<float>(IC_SELF + 0x40c) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0x420) = tarragon_float(r, 0.5f), *arena<float>(IC_SELF + 0x430) = tarragon_float(r, 0.4f);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {{0x74, (void *)zinnia_where}, AUV(0x5c, 7003529, AuAny, AuW)}, 0, r.range(0, 1) ? 0x77 : 7), hyssop_class<0x10e80>(r, 0x15400, 1, {AUV(0x40, 7003530, AuAny, AuW), AUV(0x44, 7003531, AuAny, AuW)}, 8);
    if (r.range(0, 3) || ic_self(0x194) == 4) for (U k = 0; k < 3; k++) *arena<U>(0x10e20 + k * 4) = ic_p(0x10e40), *arena<U>(0x10e18) = 7;
    tarragon_ref(r, IC_SELF + 0x1bc, 0, r.range(0, 9) ? 0x15000 : 0), tarragon_ref(r, IC_SELF + 0x2bc, 1, 0x15400), *arena<U>(0x15070) = r.range(0, 4) ? 2 : 1, rpq_table(0x15140, swift_table(2), {AUV(0x3c, 7003532, BasilSo, AuW)});
    rpq_table(IC_SELF, swift_table(3), {{0xe0, (void *)zinnia_says}, AUV(0x13c, 7003533, AuAny, AuW)});
}
// challenges
static void zinnia_challenges(Rng &r) {
    strewn_args(r, 0), nt_handles(), sweetflag_window(r, IC_SELF), rpv_global(0x1341408) = ic_p(0x14000), *arena<U>(0x1400c) = ic_p(0x14100), *arena<U>(0x14010) = (U)r.range(0, 4), rpv_global(0x130ac24) = (U)r.range(0, 1), rpv_global(0x130ac28) = r.next(), rpv_global(0x1103b9c) = (U)r.range(0, 1), rpv_global(0x13ce5ec) = 0;
    ic_self(0xf0) = ic_p(0x14200), ic_self(0xf4) = (U)r.range(1, 4), ic_self(0xf8) = ic_p(0x14240), ic_self(0x120) = ic_p(0x14280), ic_self(0x124) = (U)r.range(0, 3), ic_self(0xe8) = ic_p(0x14800), ic_self(0xe4) = aspen_or_none(r, 0x14400), *arena<U>(0x144f4) = aspen_or_none(r, 0x14600), swift_ref(r, 0x14698, 0x14, aspen_or_none(r, 0x14700)), apt_byte(r, 0x14a14, 1);
    ic_self(0x104) = ic_p(0x14b00), ic_self(0x108) = ic_p(0x14c00), ic_self(0x10c) = ic_p(0x14d00), zinnia_windows(r, 0x14800, 1, 0x100), zinnia_windows(r, 0x14b00, 3, 0x100), au_floats(r, 0x14954, 0x14960, 90);
    for (U k = 0; k < 4; k++) {
        const U head = 0x16000 + k * 0x200, item = 0x17000 + k * 0x100;
        *arena<U>(0x14200 + k * 4) = ic_p(head), rpq_table(head, swift_table(0), {AUV(0xe4, 7003534, AuAny, AuW)}), apt_byte(r, head + 0xe0, 1), *arena<U>(0x14240 + k * 4) = aspen_or_none(r, 0x15000 + k * 0x100), *arena<U>(0x14280 + k * 4) = ic_p(0x15800 + k * 0x100);
        *arena<U>(0x14100 + k * 4) = ic_p(item), *arena<U>(item + 0xe8) = r.range(0, 1) ? ic_p(0x17000 + (U)r.range(0, 3) * 0x100) : 0, *arena<U>(item + 0xf0) = (U)r.range(0, 3);
    }
}
// cameras passed
static U __thiscall zinnia_point(U self, U **name) { const U v = dev_next(); return dev_note(7003535, self), nb_note(7003535, *name), v % 3 ? v % 7 : ~0u; }
static float *__thiscall zinnia_posed(U self, float *room, U which) { h6_note<7003536>(self, which); for (U k = 0; k < 16; k++) room[k] = rpx_float(); return room; }
static void zinnia_passed(Rng &r) {
    strewn_args(r, 5), nt_handles(), arena<U>(0x60)[1] = r.range(0, 9) ? ic_p(0x14000) : 0, arena<float>(0x60)[2] = r.range(0, 9) ? tarragon_float(r, 9) : -1, arena<float>(0x60)[3] = tarragon_float(r, 9), rpv_global(0x10edbc0) = r.range(0, 9) != 0, rpv_global(0x10edbc8) = r.range(0, 9) != 0, rpv_global(0x130b5c8) = 0;
    rpq_table(0x14040, swift_table(0), {AUV(0x94, 7003537, AuMaybe<0x14200>, AuW)}), *arena<U>(0x14210) = r.range(0, 9) ? 4 : 3, swift_ref(r, 0x14094, 0x14, ic_p(0x14300)), *arena<U>(0x14384) = ic_p(0x14400), rpq_table(0x14408, swift_table(1), {{0, (void *)zinnia_point}, {8, (void *)zinnia_posed}}), *arena<float>(0x141c0) = tarragon_float(r, 9);
    rpq_table(0x14648, swift_table(2), {{0, (void *)&thyme_name<7003538>}}), apt_byte(r, 0x14b44, 4), apt_byte(r, IC_SELF + 0x250, 9), ic_self(0x7b4) = (U)r.range(0, 3), ic_self(0x7b8) = ic_p(0x15000), au_floats(r, 0x15000, 0x1500c, 9), au_floats(r, IC_SELF + 0x7e0, IC_SELF + 0x81c, 9);
}
// a camera that follows
static void zinnia_follows(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x1309020) = 0, rpv_global(0x13ce668) = r.next(), swift_ref(r, IC_SELF + 0x3c, 0x14, r.range(0, 9) ? ic_p(0x14000) : 0), au_floats(r, 0x14050, 0x14090, 9), apt_byte(r, IC_SELF + 0x24, 1), au_floats(r, IC_SELF + 0x28, IC_SELF + 0x34, 4), ic_self(0x210) = (U)r.range(0, 2), apt_byte(r, IC_SELF + 0x203, 1), *arena<U>(0x14b7c) = r.next();
    if (r.range(0, 5) == 0) for (U k = 0; k < 3; k++) *arena<U>(0x14060 + k * 4) = 0;
    rpq_table(IC_SELF + 8, swift_table(0), {AUV(0x18, 7003539, AuAny, AuW, AuW)});
}
// a figure in its editor
static float *__thiscall zinnia_viewed(U self, float *room) { dev_note(0xcd78a0, self); for (U k = 0; k < 16; k++) room[k] = rpx_float(); return room; }
static U __thiscall zinnia_figure(U self, U a, U b, const U *pose, U c, const uint8_t *colours, U d, U e, U f) { h6_note<0x7c0240>(self, a, b, c, d, e, f); for (U k = 0; k < 16; k++) dev_note(0x7c0240, pose[k]); for (U k = 0; k < 5; k++) dev_note(0x7c0240, colours[k]); return dev_next(); }
static void zinnia_editor(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x14100), rpv_global(0x13d0e34) = r.next(), ic_self(0xf8) = r.range(0, 9) ? ic_p(0x14200) : 0, ic_self(0xf0) = (U)r.range(0, 1), ic_self(0xde4) = (U)r.range(0, 4), au_floats(r, IC_SELF + 0xdf4, IC_SELF + 0xdfc, 1), apt_byte(r, IC_SELF + 0xe49, 1), apt_byte(r, IC_SELF + 0xef0, 1);
    rpq_table(0x14100, swift_table(0), {AUV(0x38, 7003540, AuAny, AuW), {0xb8, (void *)&escallonia_matrix<7003541>}, {0x88, (void *)escallonia_lit}, AUV(0x8c, 7003542, AuAny, AuW, AuW, AuW), AUV(0x14, 7003543, AuUpTo<4>, AuW, AuW), AUV(0xac, 7003544, AuAny, AuW, AuW, AuW), AUV(0x44, 7003545, AuAny, AuW, AuW)});
    for (U k = 0; k < 5; k++) ic_self(0xd94 + k * 0x10) = ic_p(0x15000 + k * 0x100), ic_self(0xda0 + k * 0x10) = (U)r.range(0, 3);
    if (r.range(0, 4) == 0) for (U k = 0; k < 4; k++) *arena<U>(0x15014 + k * 0x1c) = 0, ic_self(0xe68) = 0;
    ic_self(0xee4) = aspen_or_none(r, 0x14400), *arena<U>(0x144bc) = ic_p(0x14500), *arena<U>(0x14530) = r.range(0, 5) ? 1u << r.range(0, 5) : r.next(), ic_self(0xee8) = ic_p(0x14600), ic_self(0xeec) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) *arena<U>(0x14600 + k * 4) = ic_p(0x14700 + k * 0x20), *arena<U>(0x14704 + k * 0x20) = ic_p(0x14800 + k * 0x20);
}
// a train that goes on
static U __thiscall zinnia_car(U self, U which) { return h6_note<0x561240>(self, which), ic_p(0x15000 + (which < 3 ? which : 0) * 0x900); }
static U __thiscall zinnia_goes(U self, U step, U place, U back, U speed, U share, float *a, float *b, U *c) { return h6_note<0x5274b0>(self, step, place, back, speed, share), *a = rpx_float(), *b = rpx_float(), *c = dev_next(), dev_next(); }
static U __thiscall zinnia_rider(U self, U which) { return h6_note<0x510d90>(self, which), ((self >> 8) + which) % 3 ? ic_p(0x14900) : 0; }   // (asked three times over: the same each time)
static void zinnia_train(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14600), arena<U>(0x60)[1] = ic_p(0x14700), rpv_global(0x12f5544) = 0, rpv_global(0x12f50d4) = 1, rpv_global(0x134297c) = aspen_or_none(r, 0x14a00), au_floats(r, 0x14600, 0x14620, 30), au_floats(r, 0x1470c, 0x14718, 30);
    static const U STATES[] = {0x2c, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x44}, DOES[] = {6, 6, 7, 7, 0x10, 1};
    rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7003546, AuAny, AuW, AuW)}), ic_self(0x60) = STATES[r.range(0, 7)], au_floats(r, IC_SELF + 0x68, IC_SELF + 0x74, 30), apt_byte(r, IC_SELF + 0xb8, 1), ic_self(0xc0) = ic_p(0x17000), ic_self(0xc4) = (U)r.range(0, 3), apt_byte(r, IC_SELF + 0x1c0, 1), apt_byte(r, IC_SELF + 0x20c, 1), *arena<float>(IC_SELF + 0x210) = tarragon_float(r, 1);
    swift_ref(r, IC_SELF + 0x44, 0x14, ic_p(0x14000), 0, 0), *arena<U>(0x14070) = (U)r.range(1, 2), apt_set(0x14800, (uint8_t)(r.range(0, 1) ? 0x13 : 0x12)), rpq_table(0x14900, swift_table(1), {AUV(0x1c, 7003547, AuAny, AuW, AuW)}), apt_byte(r, 0x14ac1, 1);
    for (U k = 0; k < 3; k++) {
        const U car = 0x15000 + k * 0x900;
        rpq_table(car, swift_table(2), {AUV(0x1c, 7003548, AuAny, AuW, AuW)}), *arena<U>(car + 0x384) = DOES[r.range(0, 5)], *arena<U>(car + 0x164) = (U)r.range(4, 5), *arena<U>(car + 0xe0) = (U)r.range(2, 3), *arena<U>(car + 0x314) = (U)r.range(0, 2), au_floats(r, car + 0x190, car + 0x198, 9), au_floats(r, car + 0x1b0, car + 0x1f0, 9), apt_byte(r, car + 0x250, 1), apt_byte(r, car + 0x744, 1), au_floats(r, car + 0x74c, car + 0x758, 30);
        swift_ref(r, 0x17000 + k * 0x1c, 0x14, ic_p(car), 1, k + 1);
    }
}
// an animal that looks for its way
static U __fastcall zinnia_found(U self) { return dev_note(0x90f5a0, self), dev_next() % 12 ? ic_p(0x14100 + dev_next() % 4 * 4) : 0; }
static float *__thiscall zinnia_pose(U self, float *room, U how) { h6_note<0x5c07f0>(self, how); for (U k = 0; k < 16; k++) room[k] = rpx_float(); return room; }
static U __thiscall zinnia_way(U self, const U *ends, U *way, U a, U b, U c) {
    h6_note<0x7e8ca0>(self, a, b, c), dev_note(0x7e8ca0, ends[0] & 0xffff), dev_note(0x7e8ca0, ends[1] & 0xffff), dev_note(0x7e8ca0, ends[2] & 0xffffff), dev_note(0x7e8ca0, ends[3] & 0xffff), dev_note(0x7e8ca0, ends[4]), dev_note(0x7e8ca0, ends[5]);
    return way[0] = ic_p(0x18010 + dev_next() % 4 * 0x100), way[1] = dev_next() % 6 << 16 | 0x1234, way[2] = dev_next(), BasilMostly::out(0);
}
static void zinnia_looks(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[1] = ic_p(0x14000), rpv_global(0x12f5544) = 0, rpv_global(0x1309e20) = aspen_or_none(r, 0x14e00), betony_grid(r, 5), swift_ref(r, IC_SELF + 0x44, 0x14, ic_p(0x14200)), *arena<U>(0x1458c) = r.range(0, 1) ? 0xc : 3, *arena<float>(0x14030) = tarragon_float(r, 9);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7003549, AuAny, AuW, AuW)}), ic_self(0x60) = *arena<U>(0x1458c) == 0xc || r.range(0, 1) ? 0x2f : 0x2e, *arena<float>(IC_SELF + 0x64) = tarragon_float(r, 80), *arena<float>(IC_SELF + 0x6c) = r.real(-9, 9), au_floats(r, IC_SELF + 0x130, IC_SELF + 0x16c, 9), apt_byte(r, IC_SELF + 0x198, 1), *arena<float>(0x14300 + 0x748) = r.real(-9, 9);
    ic_self(0x29c) = ic_p(0x14600), *arena<U>(0x14600) = r.range(0, 2) ? ~0u : 1, *arena<U>(0x146bc) = (U)r.range(2, 4), *arena<float>(0x146e4) = tarragon_float(r, 9);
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
            {0x5027d0, zinnia_tabs, given, zinnia_put(wordy_texts({all_there, AU(5020f0, AuAny, AuW, AuW), {0xcd23d0, (void *)&re_number<0xcd23d0>}, {0x403bb0, (void *)brief_with}, {0x4b7940, (void *)zinnia_scoped}, {0x67be80, (void *)zinnia_button}, AU(67a8c0, AuAny, AuW, AuW), AU(67a8a0, AuAny, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW), AU(67b3c0, AuAny, AuW, AuW, AuW), AU(67b4c0, AuAny, AuW, AuW), AU(67b800, AuAny, AuW, AuW, AuW), {0x6ae070, (void *)&keen_told<0x6ae070>}})), {0x12f5048, 0x13038dc, 0x12f83f0}, 6000},
            {0x6ee3b0, zinnia_page, nothing, zinnia_put(wordy_texts({all_there, AU(6acd70, AuAny, AuW, AuIn<2>), {0xa41540, (void *)spelt_system}, {0xa41620, (void *)zinnia_about}, {0x41bea0, (void *)&keen_told<0x41bea0>}, AUC(708520, AuAt<0x14800>), {0xbce970, (void *)due_compared}, called, ref_gone, AU(bd14e0, AuAny, AuW, AuW), AU(6b0230, AuAny, AuW, AuW, AuW), {0x6ef4f0, (void *)&h9k_kept<0x6ef4f0, 0x13060fc, U>}, AU(6ef460, AuUpTo<2>, AuW, AuW)})), {0x134292c, 0x1306194, 0x12f9570, 0x13060fc}, 10000},
            {0x9ad530, zinnia_challenges, nothing, zinnia_put(wordy_texts({all_there, AU(80a7f0, AuAny, AuW), AU(9aa0a0, AuAny, AuW), called, ref_gone, {0x442120, (void *)zinnia_after}, {0x4420e0, (void *)zinnia_before}, {0x6ae070, (void *)&keen_told<0x6ae070>}, AUC(40dfe0, AuAt<0x14a00>), AU(9ab8b0, AuAny, AuW)})), {0x1341408, 0x130ac24, 0x130ac28, 0x1103b9c, 0x13ce5ec}, 10000},
            {0x75fa30, zinnia_would, says_four, {{0x475180, (void *)zinnia_luck}, AU(784840, BasilSo, AuW, AuW), AU(783b30, TormentilSeldom, AuW, AuW), AU(758880, BasilMostly, AuW, AuW), AU(a30550, AuUpTo<5>, AuW, AuW), {0x7f4940, (void *)zinnia_worse}, AU(7837d0, TormentilSeldom, AuW, AuW, AuW), AU(a32440, AuFloat, AuW), AUC(9ead70, AuAt<0x14400>), AU(49b610, BasilMostly, AuW, AuW, AuW), AU(a301b0, AuUpTo<400>, AuW), AU(a339e0, AuUpTo<600>, AuW, AuW), AUC(6c1da0, AuAt<0x14500>), AU(a32910, AuUpTo<4>, AuW), AU(a329e0, AuUpTo<4>, AuW)}, {0x130694c, 0x1341930, 0x1305dd8}, 40000},
            {0x763f80, zinnia_stall, given, {let_go, handle, no_handle, {0x40f730, (void *)escallonia_unlinked}, {0x7cd220, (void *)zinnia_turned_to}, {0x762270, (void *)&escallonia_referred<0x762270>}, {0x75cd70, (void *)&zinnia_kept<0x75cd70>}, AU(4d2540, AuAny, AuW, AuW, AuW, AuW, AuW), {0x42e030, (void *)feels_empty}, {0x40f6e0, (void *)feels_of}, {0x49c740, (void *)rpp_told}, AU(4bf150, AuAny, AuW, AuW), AU(4bf110, AuAny, AuW, AuW), AU(585a60, AuAny, AuW), AU(585a90, AuAny, AuW), any, AU(585aa0, AuAny, AuW, AuW)}, {0x12f4c64, 0x12f53f0, 0x12f5494, 0x12f4e84, 0x10edbd8}, 100000},
            {0x519ef0, zinnia_passed, given_five, wordy_texts({all_there, AU(5c0040, AuAny, AuW), AU(5d4930, AuAny, AuW), AU(5bd740, AuFloat, AuW), AU(518390, AuMaybe<0x600>, AuW, AuW), AU(4d1840, AuMaybe<0x700>, AuW), AU(4712b0, AuMaybe<0x14600>, AuW), AU(59a1e0, BasilMostly, AuX, AuW, AuW, AuW, AuW), AUC(512410, AuAt<0x800>), AU(5124b0, AuAny, AuW, AuIn<4>, AuIn<4>, AuW, AuW, AuW, AuW)}), {0x10edbc0, 0x10edbc8, 0x130b5c8}, 20000},
            {0x7af0a0, zinnia_follows, given, {along, turned, {0xbedd30, (void *)&dawn_turned<0xbedd30>}, {0xbfb1c0, (void *)thrown_round}, AUC(40a090, AuAt<0x14b00>), AU(8f6760, AuFloat, AuW, AuW, AuW, AuW), AU(afaed0, BasilSo, AuW, AuIn<3>)}, {0x1309020, 0x13ce668}, 60000},
            {0x7491e0, zinnia_editor, nothing, {AU(c208c0, AuAny, AuInOut<16>, AuW), AU(c20680, AuAny, AuInOut<16>, AuW), AU(7bed80, AuAny, AuW, AuW), AU(7bedb0, AuAny, AuW, AuW, AuIn<16>, AuW, AuW, AuW), {0xcd78a0, (void *)zinnia_viewed}, AUF(4548d0, AuAny, AuOut<32>, AuX), AU(454850, AuAny, AuOut<4>, AuW), {0x7c0240, (void *)zinnia_figure}, AU(749810, AuAny, AuW, AuInOut<16>, AuW, AuIn<16>), AU(cc1c60, AuAny, AuW), AU(ccbbf0, AuAny, AuW)}, {0x13d0db8, 0x13d0e34}, 30000},
            {0x56fb20, zinnia_train, [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; }, {{0x561240, (void *)zinnia_car}, AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x14800>, AuW), AUC(a5de40, AuAt<0x14a00>), {0x510d90, (void *)zinnia_rider}, AU(513a60, AuAny, AuW, AuW, AuW), AU(525a50, AuAny, AuW, AuW), AU(5240b0, AuAny, AuW, AuW, AuW, AuW), along, AU(526c40, AuAny, AuW, AuW, AuIn<3>, AuIn<12>, AuW, AuW, AuW), AU(5112f0, AuAny, AuW, AuW), AU(576ac0, AuFloat, AuW), {0x5274b0, (void *)zinnia_goes}, AU(568b80, AuAny, AuW, AuW, AuW, AuW, AuB, AuB, AuW)}, {0x12f5544, 0x12f50d4, 0x134297c}, 60000},
            {0x56a660, zinnia_looks, [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; }, {all_there, known, BETONY_LAND, AU(56a530, BasilSo, AuW), {0x8bcc90, (void *)mugwort_where}, AU(564420, AuAt<0x500>, AuW), AU(5d4fd0, AuAt<0x600>, AuW), AU(5d5030, AuAt<0x700>, AuW), AU(561240, AuAt<0x14300>, AuW, AuW), AU(5da220, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0x5beb30, (void *)&hyssop_point<0x5beb30, U>}, {0x5c07f0, (void *)zinnia_pose}, {0x90f5a0, (void *)zinnia_found}, AU(7e6ea0, AuMaybe<0x14e00>, AuW), {0x7e8ca0, (void *)zinnia_way}, {0x7e50e0, (void *)chervil_ways}, AU(7e5100, AuAny, AuX), {0x7e5190, (void *)chervil_kept}, AU(5a92f0, AuAny, AuW)}, {0x1311650, 0x12f5544, 0x1309e20}, 40000},
        });
    }
#endif
