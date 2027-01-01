// A car kept moving, somebody who walks to a seat, an animal at its toy, a guest who goes to a famous one, riders who scream, rings drawn, a slide, the guest pointed at (forever/src/rewrite/repeats_zzzzzzx.cpp).
#if EQUIV_PART == 1
template <U AT, U GIVES> static U __thiscall osier_one(U self, U which) { return h6_note<AT>(self, which), *arena<U>(GIVES); }   // the same whenever it is asked
static U __thiscall osier_begins(U self, U none, float *at, float *ahead, U a, U b) { h6_note<0xbcc740>(self, none, a, b, ((U *)at)[3], ((U *)ahead)[3]); for (U k = 0; k < 3; k++) at[k] = rpx_float() / 30, ahead[k] = rpx_float(); return dev_next(); }
static U __thiscall osier_along(U *rows, U up, const U *ahead) { h6_note<0xbed6e0>(up, rows[3], rows[7], rows[11]); for (U k = 0; k < 4; k++) dev_note(0xbed6e0, ahead[k]); return dev_next(); }
// a car kept moving
static void osier_car(Rng &r) {
    strewn_args(r, 2), nt_handles(), rpv_global(0x12f5544) = 1, rsr_ref(r, IC_SELF + 0x48, ic_p(0x14000), 1, AU_D), ic_self(0x60) = r.range(0, 15) ? 0xd : r.next(), ic_self(0xf4) = r.range(0, 15) ? 0 : r.next(), ic_self(0x274) = (U)r.range(0, 2), apt_byte(r, IC_SELF + 0x278, 1);
    *arena<float>(0x143a4) = r.range(0, 9) ? tarragon_float(r, 20) : -1, *arena<float>(0x14394) = r.range(0, 9) ? tarragon_float(r, 20) : -1, *arena<U>(0x146f4) = ic_p(0x15000), *(float *)&ic_self(0x70) = r.real(-20, 20), *(float *)&ic_self(0x68) = r.real(0, 10);
    *arena<float>(0x15128) = r.range(0, 2) ? tarragon_float(r, 5) : -1, *arena<float>(0x150b8) = r.real(0, 4), *arena<float>(0x15194) = tarragon_float(r, 6);
    arena<U>(0x60)[0] = ic_p(0x15400), arena<U>(0x60)[1] = ic_p(0x15500), *arena<float>(0x15400) = tarragon_float(r, 2), *arena<U>(0x15410) = (U)(r.range(0, 5) ? r.range(5, 8) : r.range(0, 9)), *arena<float>(0x15414) = r.real(0, 16), *arena<U>(0x15518) = (U)r.range(-1, 1), *arena<U>(0x1551c) = (U)r.range(-1, 1);
}
// to a seat
static U __thiscall osier_step(U self, float *to, U step, U own) { h6_note<7003840>(self, step, own); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return (U)(uintptr_t)to; }
static U __thiscall osier_door(U self, float *to, U which) { h6_note<0x58df20>(self, which); for (U k = 0; k < 3; k++) to[k] = *arena<float>(IC_SELF + 0xa0 + k * 4) + rpx_float() / 60; return (U)(uintptr_t)to; }
static void osier_seat(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), rpv_global(0x130b5c8) = 1, rpq_table(IC_SELF, swift_table(0), {AUV(0x58, 7003841, AuUpTo<5>, AuW)}), au_floats(r, IC_SELF + 0xa0, IC_SELF + 0xac, 30);
    const U state = (U)(r.range(0, 20) ? r.range(1, 8) : r.range(0, 1) * 9);
    ic_self(0xb4) = (U)(r.range(0, 15) ? r.range(1, 5) : 0), ic_self(0x100) = state, ic_self(0x104) = (U)r.range(0, 3), ic_self(0x108) = (U)r.range(0, 3), ic_self(0x10c) = (U)r.range(-1, 3), apt_byte(r, IC_SELF + 0x114, 1), ic_self(0x118) = ic_p(0x14000);
    *arena<U>(0x14000) = ic_p(0x14100), *arena<float>(0x14008) = tarragon_float(r, 30), *arena<U>(0x1400c) = ic_p(0x14200), apt_byte(r, 0x14010, 2);
    for (U k = 0; k < 4; k++) *arena<U>(0x14100 + k * 0x14) = (U)r.range(-1, 3), apt_byte(r, 0x14110 + k * 0x14, 1);
    for (U k : {0u, 1u}) rpq_table(0x14500 + k * 0x80, swift_table(1), {{0x24, (void *)osier_step}, AUV(4, 7003842, AuUpTo<9>, AuW)});
    for (U k : {0u, 1u}) {   // the two that may be sat on
        const U seat = 0x15000 + k * 0x400;
        *arena<U>(0x14300 + k * 4) = r.range(0, 5) || (state == 8 && !k) ? ic_p(seat) : 0, rsr_ref(r, seat + 0x98, ic_p(seat + 0x200), 1, k ? AU_C : AU_D), au_floats(r, seat + 0x2f0, seat + 0x330, 30);
    }
}
// an animal at its toy
static U __fastcall osier_walk(const U *to, U, U by) { for (U k = 0; k < 3; k++) dev_note(0xb7e8a0, to[k]); return dev_note(0xb7e8a0, by), ic_p(0x14900); }
static void osier_toy(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x13d01dc) = 1, rsr_ref(r, IC_SELF + 0x84, r.range(0, 9) ? ic_p(0x14000) : 0, 1, AU_D), ic_self(0x78) = (U)(r.range(0, 9) ? r.range(1, 5) : r.range(0, 7)), ic_self(0x7c) = (U)r.range(0, 2);
    au_floats(r, 0x14760, 0x147a0, 1), au_floats(r, 0x14c30, 0x14c3c, 2);
}
// a guest who goes to a famous one
static U __thiscall osier_square(U self, const U *place, U none) { h6_note<0x71b370>(self, place[0], place[1], place[2], none); return dev_next() % 6 ? ic_p(AU_B + dev_next() % 2 * 0x40) : 0; }
struct OsierHow { typedef U T; static U out(U) { return dev_next() % 5 - 1; } };
static void osier_famous(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), rpv_global(0x130abd4) = 0, rpv_global(0x130694c) = 1, rpv_global(0x130625c) = aspen_or_none(r, 0x14080), woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), rsr_ref(r, IC_SELF + 0x320, ic_p(0x14f00), 1, AU_D), woodruff_does(r, 0x12, 3);
    rpq_table(IC_SELF, swift_table(1), {WOODRUFF_SAYS, AUV(0x13c, 7003843, AuAny, AuW)}), ic_self(0xb8) = (U)(r.range(0, 1) ? 0xc : r.range(0, 0xf0)), *(float *)&ic_self(0xbc) = tarragon_float(r, 9), *(float *)&ic_self(0x118) = tarragon_float(r, 3), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), au_floats(r, 0x15050, 0x15090, 9);
    ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = ic_self(0x190) != 0x12 && r.range(0, 2) == 0 ? 0 : ic_p(0x15000), *(float *)&ic_self(0x40c) = tarragon_float(r, 1.2f), *(float *)&ic_self(0x41c) = tarragon_float(r, 1.2f), rpv_global(0x10edbd8) = (U)r.range(0, 1);
}
// riders who scream
static U __thiscall osier_sound(U *self, U a, U b, U what, const U *place, const U *still, U c) {
    h6_note<0x47d160>((U)(uintptr_t)self, a, b, what, c);
    for (U k = 0; k < 3; k++) dev_note(0x47d160, place[k]), dev_note(0x47d160, still[k]);
    for (U k = 0; k < 17; k++) self[k] = dev_next();
    return self[3] = ic_p(0x1a100), self[4] = dev_next() & 0x00ff00ff, self[4] |= dev_next() % 2 << 8, self[6] = dev_next() % 4, *(float *)&self[10] = rpx_float(), *(float *)&self[13] = rpx_float(), self[17] = wordy_any(), (U)(uintptr_t)self;
}
static U __fastcall osier_rider(U one) { return dev_note(0x4d1840, one), one; }
static void osier_ride(Rng &r) {
    strewn_args(r, 1), nt_handles(), comfrey_loud(r), *arena<float>(0x60) = tarragon_float(r, 0.4f), rpv_global(0x13ce5ec) = 1, rpv_global(0x130654c) = 0, rsr_ref(r, IC_SELF + 0x41c, r.range(0, 15) ? 0 : ic_p(0x14f00), 1, AU_D), ic_self(0x354) = r.range(0, 15) ? 3 : r.next(), *(float *)&ic_self(0x234) = r.range(0, 9) ? r.real(0.6f, 1.5f) : r.real(0, 1);
    const U many = (U)(r.range(0, 1) ? r.range(0, 3) : 0), riders = (U)r.range(0, 7);
    ic_self(0x410) = many, ic_self(0x43c) = ic_p(0x14700), ic_self(0xcc) = ic_p(0x14400);
    for (U k = 0; k < 3; k++) ic_self(0x404 + k * 4) = ic_p(0x14000 + k * 0x80), apt_byte(r, 0x14010 + k * 0x80, 1), rpq_table(0x14000 + k * 0x80, swift_table(3), {AUV(0, 7003844, AuAny, AuW, AuW)});
    woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), woodruff_class<0x10e80>(r, 0x15400, 1, {}, 1), woodruff_class<0x10f00>(r, 0x15800, 2, {}, r.range(0, 1));
    for (U k = 0; k < 3; k++) *arena<U>(0x15308 + k * 0x400) = (U)r.range(r.range(0, 2) ? 1 : 0, 4), apt_byte(r, 0x15121 + k * 0x400, 1);
    for (U k = 0; k <= riders; k++) *arena<U>(0x14400 + k * 0x10) = k < riders ? ic_p(0x14410 + k * 0x10) : 0, *arena<U>(0x14408 + k * 0x10) = r.range(0, 7) ? ic_p(0x15000 + (U)r.range(0, 2) * 0x400) : 0;
    for (U at : {0x1301390u, 0x12f9308u, 0x12fd5fcu, 0x130363cu, 0x12fa958u, 0x12ff704u, 0x1303dacu, 0x12fcd04u, 0x12f9404u, 0x12fc118u}) rpv_global(at) = r.next();
}
// rings drawn
template <U AT, U GIVES> static U __fastcall osier_buffer(U a, U b) { return dev_note(AT, a), dev_note(AT, b), ic_p(GIVES); }
static void osier_rings(Rng &r) {
    strewn_args(r, 0), nt_handles();
    const U many = (U)r.range(0, 4);
    apt_set(IC_SELF + 0xc, (uint8_t)((U)r.range(0, 127) << 1 | (r.range(0, 9) == 0))), ic_self(0x14) = (U)r.range(r.range(0, 9) ? 1 : 0, 4), *(float *)&ic_self(0x18) = 0.1f + tarragon_float(r, 9), *(float *)&ic_self(0x1c) = r.real(-4, 4), ic_self(0x20) = ic_p(0x14000), ic_self(0x28) = many, *(float *)&ic_self(0x34) = r.real(-0.2f, 1.2f), rpv_global(0x13d0e34) = r.next();
    for (U k = 0, shown = 0; shown <= many; k++) { const bool is = k > 9 || r.range(0, 1); shown += is, apt_set(0x14000 + k * 0x30, (uint8_t)(is ? r.range(1, 255) : 0)), au_floats(r, 0x14010 + k * 0x30, 0x1401c + k * 0x30, 90); }
    rpv_global(0x13d0db8) = ic_p(0x14800), rpq_table(0x14800, swift_table(0), {AUV(0xb8, 7003845, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7003846, AuAny, AuW, AuW, AuW), AUV(0x44, 7003847, AuAny, AuW, AuW)});
    rpq_table(0x15000, swift_table(1), {AUV(0, 7003848, AuAny, AuW, AuW), AUV(8, 7003849, AuAt<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 7003850, AuAny, AuW)}), rpq_table(0x15040, swift_table(2), {AUV(0, 7003851, AuAny, AuW, AuW), AUV(8, 7003852, AuAt<0x17000>, AuW, AuW, AuW, AuW), AUV(0xc, 7003853, AuAny, AuW)}), rpq_table(0x15080, swift_table(3), {AUV(4, 7003854, AuAny, AuW)});
    for (U at : {0x15004u, 0x15044u, 0x15084u}) *arena<uint16_t>(at) = (uint16_t)r.range(1, 2);
}
// a slide
static void osier_slide(Rng &r) {
    strewn_args(r, 4), nt_handles(), comfrey_loud(r), rpv_global(0x12f5544) = rpv_global(0x12f5300) = 1, rsr_ref(r, IC_SELF + 0x44, ic_p(0x14000), 1, AU_D), rsr_ref(r, IC_SELF + 0x60, ic_p(0x14a00), 1, AU_C), *arena<U>(0x146f4) = ic_p(0x14800), *arena<U>(0x14958) = (U)r.range(0, 1);
    *arena<float>(0x60) = tarragon_float(r, 1), arena<U>(0x60)[1] = ic_p(0x15000), *arena<float>(0x68) = r.real(0, 12), arena<U>(0x60)[3] = ic_p(0x15300), rpq_table(0x15040, swift_table(0), {AUV(0x94, 7003855, AuAt<0x15200>, AuW)});
    *arena<U>(0x15210) = r.range(0, 1) ? 3 : 4, *arena<U>(0x15218) = (r.next() & ~0x40u) | (r.range(0, 1) ? 0x40 : 0), *arena<U>(0x15264) = (U)(r.range(0, 4) ? r.range(0, 6) : 7);
    au_floats(r, 0x14aa0, 0x14aac, 90);
    for (U k = 0; k < 16; k++) *arena<float>(0x15300 + k * 4) = r.real(-1, 1);
    if (r.range(0, 2)) *arena<float>(0x15314) = (r.range(0, 4) ? 1 : -1) * r.real(0.9f, 1);
    *(float *)&ic_self(0x78) = r.real(0, 12), *(float *)&ic_self(0x7c) = tarragon_float(r, 11), *(float *)&ic_self(0x80) = r.real(-1, 1), *(float *)&ic_self(0x84) = r.real(0, 2), rpv_global(0x1106c54) = aspen_or_none(r, 0x14500), *arena<float>(0x14548) = r.real(0, 3);
    rpv_global(0x12f4ed0) = (r.next() & ~1u) | (U)r.range(0, 1);
    for (U k = 0; k < 3; k++) *(float *)&rpv_global(0x12f4ec0 + k * 4) = r.real(-9, 9);
    for (U at : {0x13001d8u, 0x12f8ee0u, 0x13058e8u, 0x12fc8a4u}) rpv_global(at) = r.next();
}
// the guest pointed at
static U __thiscall osier_ray(U self, U x, U y, float *from, float *way) { h6_note<0xcd79c0>(self, x, y, ((U *)from)[3], ((U *)way)[3]); for (U k = 0; k < 3; k++) from[k] = rpx_float() / 9, way[k] = rpx_float() / 90; return dev_next(); }
static U __thiscall osier_hit(U self, const U *from, const U *way, float *distance, const U *flags, const U *also) { h6_note<0x48c300>(self, flags[0], flags[1], also[0], also[1]); for (U k = 0; k < 3; k++) dev_note(0x48c300, from[k]), dev_note(0x48c300, way[k]); return *distance = rpx_float() / 20, dev_next() % 9 ? ic_p(0x15000) : 0; }
static void osier_pointed(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14f00), arena<U>(0x60)[1] = ic_p(0x14a00), au_floats(r, 0x14f00, 0x14f08, 900), rpv_global(0x13429a8) = aspen_or_none(r, 0x14d00), *arena<U>(0x14d48) = r.range(0, 1) ? ic_p(0x14f40) : 0, rpv_global(0x12f83f0) = ic_p(0x14e00), au_floats(r, 0x14e7c, 0x14e8c, 900), betony_grid(r, 1), rpv_global(0x12f4634) = aspen_or_none(r, 0x14080);
    for (U k : {0x14c14u, 0x14c18u}) *arena<float>(k) = r.real(4, 30);
    rpv_global(0x130b5c8) = 0, rpv_global(0x130bbec) = 1, woodruff_class<0x10e00>(r, 0x15000, 0, {}, r.range(0, 9) ? 1 : 0), *arena<U>(0x150bc) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 15) ? ic_p(0x15400) : 0, woodruff_class<0x10e80>(r, 0x15400, 1, {}, r.range(0, 9) ? 2 : 0);
    *arena<U>(0x16120) = (U)r.range(r.range(0, 1) ? 2 : 0, 3), *arena<U>(0x16128) = (U)r.range(-1, 1), *arena<U>(0x1612c) = (U)r.range(-1, 1), *arena<U>(0x16138) = (U)r.range(-40, 40);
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
            {0x567720, osier_car, given_two, {AU(bb4280, AuAt<0x14900>, AuW), {0xbb3e70, (void *)rpj_sides}, AU(564420, AuAt<0x15600>, AuW), AU(5d7d20, BasilMostly, AuW, AuW), AU(5dbbf0, BasilMostly, AuW, AuW, AuW, AuW)}, {0x12f5544}, 60000},
            {0x58d400, osier_seat, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, {AU(552780, AuMaybe<0x14400>, AuW), AU(58ee80, AuAny, AuW), AU(58ecf0, AuAt<0x14500>, AuW), AU(58ecd0, AuAt<0x14580>, AuW, AuW), AU(58ca20, AuUpTo<4>, AuW, AuW, AuW, AuW), AU(58d200, AuUpTo<5>, AuW), AU(58c800, BasilMostly, AuW, AuW, AuIn<3>), {0x58df20, (void *)osier_door}, {0x5316a0, (void *)&osier_one<0x5316a0, 0x14300>}, {0x531730, (void *)&osier_one<0x531730, 0x14304>}, AU(5355b0, AuAny, AuW, AuW), AU(5355e0, AuAny, AuW, AuW), AU(58f7e0, AuUpTo<4>, AuW, AuIn<3>, AuW)}, {0x130b5c8}, 100000},
            {0xb31440, osier_toy, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {{0xbcdfc0, (void *)re_alloc}, handle, unlinked, AU(b856e0, AuMaybe<0x14600>, AuW, AuW), AU(b87eb0, AuAt<0x14700>, AuW), {0xbcc740, (void *)osier_begins}, {0xbed6e0, (void *)osier_along}, {0xb7e8a0, (void *)osier_walk}, AU(b7a5a0, AuAt<0x14a00>, AuW), AU(b47380, AuAny, AuW, AuW), AU(b448b0, AuAt<0x14c00>, AuW), AU(b1f040, AuFirst, AuW, AuW, AuW, AuW), AU(b169a0, AuAny, AuW, AuW, AuW, AuW), AU(b38f30, AuAny, AuW), AU(b8c070, BasilSo, AuW, AuW), AU(b30780, AuFirst, AuW, AuW, AuW, AuW), {0xb2fbc0, (void *)&auc_assigned<0xb2fbc0>}, AU(b88200, AuAny, AuW, AuW), AU(b8be80, AuAny, AuW, AuW), AU(b7aad0, AuAny, AuW, AuW)}, {0x13d01dc}, 60000},
            {0x75c3b0, osier_famous, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {{0xbcdfc0, (void *)re_alloc}, known, {0x805750, (void *)ra_no_handle}, AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), {0x71b370, (void *)osier_square}, AU(7f8360, BasilMostly, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(7f9110, BasilSo, AuW, AuW), AU(7c9e60, BasilSo, AuW, AuIn<3>), AU(7c4970, OsierHow, AuW, AuW), AU(7c2f40, BasilSo, AuW, AuIn<3>, AuIn<3>, AuW), AU(7f8f90, AuAny, AuW), AU(784b20, AuAny, AuW, AuW), AU(7cf180, AuAny, AuW, AuW)}, {0x130abd4, 0x130694c, 0x130625c, 0x10edbd8}, 60000},
            {0x4aae00, osier_ride, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({{0xbcdfc0, (void *)peony_alloc}, chance, {0x4d1840, (void *)osier_rider}, AU(865410, AuAny, AuW, AuOut<3>, AuOut<3>), {0x47d160, (void *)osier_sound}, AU(ce4770, AuAny, AuW, AuW)}), {0x13ce5ec, 0x130654c, 0x12f0168, 0x12f016c, 0x12f0170, 0x12f0174, 0x10edd40, 0x10edd44, 0x10edd48, 0x10edd4c, 0x1301390, 0x12f9308, 0x12fd5fc, 0x130363c, 0x12fa958, 0x12ff704, 0x1303dac, 0x12fcd04, 0x12f9404, 0x12fc118}, 60000},
            {0x49e670, osier_rings, nothing, wordy_texts({{0x403f30, (void *)&bright_ref<0x403f30>}, ends, {0xbec340, (void *)alkanet_corners}, {0xbffb60, (void *)&osier_buffer<0xbffb60, 0x15040>}, {0xbe8fe0, (void *)alkanet_shape}}), {0x13d0e34, 0x13d0db8}, 60000},
            {0x4d4650, osier_slide, given_four, wordy_texts({{0xbcdfc0, (void *)peony_alloc}, chance, any, AU(bb4280, AuAt<0x14900>, AuW), {0xbb3e70, (void *)rpj_sides}, AUC(444090, AuAt<0x14500>), {0x47d160, (void *)osier_sound}, AU(ce4770, AuAny, AuW, AuW)}), {0x12f5544, 0x12f5300, 0x1106c54, 0x12f4ed0, 0x12f4ec0, 0x12f4ec4, 0x12f4ec8, 0x12f0168, 0x12f016c, 0x12f0170, 0x12f0174, 0x10edd40, 0x10edd44, 0x10edd48, 0x10edd4c, 0x13001d8, 0x12f8ee0, 0x13058e8, 0x12fc8a4}, 60000},
            {0xaac670, osier_pointed, [](void *fn) { return ((U(__stdcall *)(U, U))fn)(arena<U>(0x60)[0], arena<U>(0x60)[1]) & 0xff; }, {{0xbcdfc0, (void *)re_alloc}, known, handle, unlinked, BETONY_LAND, AUC(a63450, AuAt<0x14d00>), {0xcd79c0, (void *)osier_ray}, AU(48a400, AuFirst, AuW), {0x48c300, (void *)osier_hit}, AU(849d20, AuMaybe<0x15800>, AuW), AU(7c1e00, AuMaybe<0x16000>, AuW), {0x7cbf50, (void *)&auc_assigned<0x7cbf50>}, AU(843c30, AuAny, AuW, AuOut<3>)}, {0x1311650, 0x13429a8, 0x12f83f0, 0x12f4634, 0x130b5c8, 0x130bbec}, 60000},
        });
    }
#endif
