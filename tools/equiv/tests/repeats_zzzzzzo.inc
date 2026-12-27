// Seven functions: the sky all round, a camera on a train, a tool's help made small, models in a window, a guest on the way, how a guest is moved, a car's parts
// (forever/src/rewrite/repeats_zzzzzzo.cpp).
#if EQUIV_PART == 1
template <U AT> static U *__thiscall escallonia_referred(U *to, U object) { return dev_note(AT, object), to[0] = dev_next(), to[1] = 0, to[4] = (U)(uintptr_t)to, to[5] = object, to[6] = 1, to; }
static void __thiscall escallonia_gone(U *ref) { dev_note(0x40f730, ref[0]), dev_note(0x40f730, ref[4] == (U)(uintptr_t)ref); }
static void __thiscall escallonia_unlinked(U *ref) {   // one that is in a list is out of it
    if (ref[1]) nt_plain_gone(ref);
    else escallonia_gone(ref);
}
static U __thiscall escallonia_to(U *slot, const U *ref) { return h6_note<0x4e6410>((U)(uintptr_t)slot, ref[0], ref[5], ref[6] & 0xff), dev_next(); }
template <U AT> static U __thiscall escallonia_seven(U self, U a, U b, U c, U d, U e, U f) { return h6_note<AT>(self, a, b, c, d, e, f), dev_next(); }
template <U AT> static U __thiscall escallonia_matrix(U self, U which, const U *its) { h6_note<AT>(self, which); for (U k = 0; k < 16; k++) dev_note(AT, its[k]); return dev_next(); }
// the sky all round
static U __thiscall escallonia_fog(U self, U *fog) { dev_note(7003490, self); for (U k = 0; k < 14; k++) fog[k] = dev_next(); return dev_next(); }
static U __thiscall escallonia_fogged(U self, const U *fog) { h6_note<7003491>(self, fog[1] & 0xffff); for (U k = 0; k < 14; k++) if (k != 1) dev_note(7003491, fog[k]); return dev_next(); }
static U __thiscall escallonia_sky(U self, const U *look, U how) { h6_note<0x9e79e0>(self, how, look[28], look[29]); for (U k = 0; k < 16; k++) if (k != 3 && k != 7) dev_note(0x9e79e0, look[k]); return dev_next(); }
static void escallonia_round(Rng &r) {
    strewn_args(r, 0), ic_self(0xc) = ic_p(0x14000), apt_byte(r, IC_SELF + 0x1c, 1), rpv_global(0x13d0db8) = ic_p(0x14100), rpv_global(0x1341840) = ic_p(0x14300), *arena<U>(0x14308) = r.next() | 0x400000, rpv_global(0x1103b6c) = ic_p(0x15000), rpv_global(0x1341864) = aspen_or_none(r, 0x14500);
    rpq_table(0x14000, swift_table(0), {AUV(0xc, 7003492, AuAny, AuW, AuW)}), rpq_table(0x14200, swift_table(1), {AUV(0, 7003493, AuAny, AuW, AuW), AUV(0x28, 7003494, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}), *arena<U>(0x14204) = (U)r.range(1, 2);
    rpq_table(0x14100, swift_table(2), {AUV(0xc8, 7003495, AuAny, AuW, AuW), {0x90, (void *)escallonia_fog}, {0x94, (void *)escallonia_fogged}, {0xb8, (void *)&escallonia_matrix<7003496>}, {0x3c, (void *)&escallonia_seven<7003497>}, AUV(0x34, 7003498, AuAny, AuW), AUV(0x50, 7003499, AuAny, AuW), AUV(0xa4, 7003500, AuAny, AuW, AuW, AuW)});
}
// a camera on a train
static U __fastcall escallonia_box(const U *least, const U *most, float *from, const U *way) { for (U k = 0; k < 4; k++) dev_note(0x85d520, least[k]), dev_note(0x85d521, most[k]); for (U k = 0; k < 3; k++) dev_note(0x85d522, ((U *)from)[k]), dev_note(0x85d523, way[k]), from[k] = rpx_float() / 5; return BasilMostly::out(0); }
static void escallonia_seat(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = (U)r.range(-1, 3), arena<U>(0x60)[1] = r.range(0, 9) ? ic_p(0x14000) : 0, ic_self(0x318) = r.range(0, 4) ? arena<U>(0x60)[0] : (U)r.range(-1, 3), apt_byte(r, IC_SELF + 0x31c, 5), apt_byte(r, 0x141a7, 1);
    betony_grid(r, 5), *arena<float>(0x14c14) = 1 + tarragon_float(r, 3), *arena<float>(0x14c18) = 1 + tarragon_float(r, 3), *arena<float>(0x14c0c) = -tarragon_float(r, 9), *arena<float>(0x14c10) = -tarragon_float(r, 9), *arena<U>(0x14c24) = ic_p(0x15000), au_floats(r, 0x15000, 0x16000, 9), rpv_global(0x12f5608) = 0, rpv_global(0x13ce668) = r.next(), rpv_global(0x12f50b0) = 0;
    au_floats(r, IC_SELF + 0x320, IC_SELF + 0x32c, 4), au_floats(r, IC_SELF + 0x370, IC_SELF + 0x37c, 4), *arena<float>(IC_SELF + 0x324) = r.real(-15, 4);
    const int many = r.range(1, 4);
    const bool is_round = r.range(0, 1);
    for (int k = 0; k < many; k++) {
        const U its = 0x16000 + (U)k * 0x400, after = k + 1 < many ? ic_p(its + 0x400) : is_round ? ic_p(0x16000) : 0, before = k ? ic_p(its - 0x400) : is_round ? ic_p(0x16000 + (U)(many - 1) * 0x400) : 0;
        swift_ref(r, its + 0x174, 0x14, after, 0, (U)k), swift_ref(r, its + 0x158, 0x14, before, 0, (U)k + 5), rpq_table(its + 0x40, swift_table(0), {{0x20, (void *)tormentil_tile}});
    }
}
// a tool's help made small
static U __thiscall escallonia_held(U self, U *held, U a, U b, U c) { return h6_note<7003501>(self, a, b, c), held[0] = 0x20 + dev_next() % 8 * 4, held[1] = ic_p(0x18000 + dev_next() % 16 * 4), dev_next(); }
static U __thiscall escallonia_picture(U self, U on, U across, U down, U bits, U named, U how) { return h6_note<0xbfcf40>(self, on, across, down, bits, named, how), dev_next() % 8 ? ic_p(0x14800) : 0; }
static void escallonia_help(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x12f7ecc) = 0, rpv_global(0x13d0e04) = r.next(), rpv_global(0x13d0db8) = r.next(), *arena<U>(AU_A + 0x40) = wordy_any(), *arena<U>(AU_A + 0x5c) = ic_p(0x15000);
    *(float *)&rpv_global(0x10f1f40) = (float)r.range(1, 80), *(float *)&rpv_global(0x10f1f44) = (float)r.range(1, 60);
    rpq_table(0x14800, swift_table(0), {AUV(0, 7003502, AuAny, AuW, AuW)}), *arena<U>(0x14804) = (U)r.range(1, 3), rpq_table(0x14900, swift_table(1), {{0x18, (void *)escallonia_held}, AUV(0x34, 7003503, AuUpTo<200>, AuW), AUV(0x1c, 7003504, AuAny, AuW)});
}
// models in a window
static U __thiscall escallonia_lit(U self, U which, const U *light) { h6_note<7003505>(self, which, light[0], light[1], light[24]); for (U k = 2; k < 23; k++) if (k < 14 || k > 19) dev_note(7003505, light[k]); return dev_next(); }
static U __thiscall escallonia_half(U *rows, U by) { dev_note(0xbedf70, by); for (U k = 0; k < 11; k++) if (k % 4 != 3) dev_note(0xbedf70, rows[k]), ((float *)rows)[k] = rpx_float() / 143; return dev_next(); }
static U __thiscall escallonia_bones(U self, U times, U which) { return h6_note<0x463530>(self, times, which), dev_next() % 5 ? ic_p(BRIEF_REFS + 0x10) : 0; }
static U __thiscall escallonia_quoted(U text, const char *with) { return dev_note(0x403c20, text), h9c_note(0x403c20, with), BasilSo::out(0); }
static void escallonia_models(Rng &r) {
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), rpv_global(0x13d0db8) = ic_p(0x14100), rpv_global(0x1106c84) = (U)r.range(0, 1), rpv_global(0x1106e38) = ic_p(0x17000), rpv_global(0x1103b60) = (U)r.range(0, 1), rpv_global(0x10ffa14) = r.next(), rpv_global(0x10ff9c4) = r.next();
    rpq_table(0x14100, swift_table(0), {AUV(0x38, 7003506, AuAny, AuW), {0xb8, (void *)&escallonia_matrix<7003507>}, {0x88, (void *)escallonia_lit}, AUV(0x8c, 7003508, AuAny, AuW, AuW, AuW)});
    ic_self(0x3c) = aspen_or_none(r, 0x14200), *arena<float>(IC_SELF + 0xc4) = tarragon_float(r, 1), ic_self(0xe4) = ic_p(0x15000), ic_self(0xe8) = (U)r.range(0, 4), au_floats(r, IC_SELF + 0x190, IC_SELF + 0x19c, 9);
    U unused = 0x15f00;
    brief_ref(r, unused, ic_p(0x14300), 0, 0), rpq_table(0x14300, swift_table(1), {AUV(0, 7003509, AuAt<0x14400>, AuW)});
    static const U KINDS[] = {0, 0, 2, 3, 4, 5};
    for (U k = 0; k < 4; k++) {
        const U model = 0x15000 + k * 0x34, its = 0x15200 + k * 0x100, look = 0x16000 + k * 0x100;
        *arena<U>(model) = k || r.range(0, 9) ? ic_p(its) : 0, *arena<U>(model + 4) = (U)r.range(0, 3), *arena<U>(model + 0x1c) = aspen_or_none(r, 0x14500), *arena<U>(model + 0x28) = ic_p(0x14600 + k * 0x20);
        *arena<U>(its + 0x50) = (U)r.range(1, 3), *arena<U>(its + 0x54) = ic_p(its + 0x80);
        for (U n = 0; n < 3; n++) *arena<U>(its + 0x80 + n * 4) = ic_p(look + n * 0x40);
        for (U n = 0; n < 3; n++) *arena<U>(look + n * 0x40) = (U)r.range(-1, 4) << 24 | (r.next() & 0xffffff), *arena<U>(look + n * 0x40 + 0x38) = (U)r.range(-1, 9), *arena<U>(look + n * 0x40 + 0x18) = ic_p(0x16800 + (k * 3 + n) * 4), *arena<U>(0x16800 + (k * 3 + n) * 4) = ic_p(0x16900 + (k * 3 + n) * 0x40), *arena<U>(0x16900 + (k * 3 + n) * 0x40) = KINDS[r.range(0, 5)];
    }
}
// a guest on the way
static U __thiscall escallonia_looks(U self, U a, U b, U c, U d) { return h6_note<0x76a450>(self, a & 0xff, b & 0xff, c, d), dev_next(); }
static void escallonia_guest(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<float>(0x60)[0] = tarragon_float(r, 1), rpv_global(0x13063bc) = 0, rpv_global(0x1306920) = 1;
    ic_self(0x190) = r.range(0, 5) ? (U)r.range(0xb, 0x16) : r.range(0, 1) ? 0x200 : 0x201, *arena<float>(IC_SELF + 0x4a0) = r.real(-1, 2), *arena<float>(IC_SELF + 0x514) = r.real(-1, 2);
    swift_ref(r, IC_SELF + 0x4b8, 0x14, r.range(0, 5) ? ic_p(0x14000) : 0, 0, 0), brief_ref(r, IC_SELF + 0x4f0, r.range(0, 1) ? ic_p(0x14100) : 0, r.range(0, 5) ? 1 : 2, 1), auc_link(IC_SELF + 0x1bc, 0x14200), rpq_table(IC_SELF + 0x1bc, swift_table(1), {AUV(0, 7003510, AuAny, AuW)});
    rpq_table(IC_SELF, swift_table(0), {AUV(0x94, 7003511, BasilMostly, AuW), AUV(0x14c, 7003512, AuAny, AuW, AuW)});
}
// how a guest is moved
static U __fastcall escallonia_class(U self) { return dev_note(7003513, self), ic_p(0x15000); }
static U __fastcall escallonia_known(U self) { return dev_note(0x4ab6f0, self), *arena<U>(0x68); }
static U __fastcall escallonia_value(U which) { return dev_note(0xbb5940, which), dev_next() % 3 ? dev_next() % 36 : 0; }
static U __fastcall escallonia_way(U which) { return dev_note(0xbb5970, which), dev_next() % 2 ? dev_next() % 4 : ~0u; }
static U __fastcall escallonia_number(U which) { return dev_note(0xbb59a0, which), dev_next() % 3 ? dev_next() % 8 : ~0u; }
static void escallonia_rules(Rng &r) {
    strewn_args(r, 0), rpv_global(0x12f4b54) = 1, rpv_global(0x12f54e0) = 0, *(float *)&rpv_global(0x12f5034) = tarragon_float(r, 4), *arena<U>(0x68) = r.range(0, 1) ? ic_p(0x14f00) : 0;
    ic_self(0xb4) = r.range(0, 19) ? ic_p(0x14000) : 0, ic_self(0xb8) = r.range(0, 4) ? ic_p(0x16000) : 0, ic_self(0xbc) = aspen_or_none(r, 0x14e00), ic_self(0x170) = (U)r.range(-99, 99), ic_self(0x178) = ic_p(0x15400);
    for (U k = 0; k < 8; k++) *arena<U>(0x15400 + k * 4) = (U)r.range(-9, 9);
    rpq_table(0x14000, swift_table(0), {{4, (void *)escallonia_class}, AUV(0x11c, 7003514, AuUpTo<100>, AuW), AUV(0x110, 7003515, AuSign, AuW), AUV(0x114, 7003516, AuFloat, AuW)});
    *arena<U>(0x15014) = ic_p(0x15040), *arena<U>(0x15018) = r.range(0, 5) ? 3 : 1, *arena<U>(0x15044) = r.range(0, 5) ? ic_p(0x15060) : 0, *arena<U>(0x15070) = 0x1800;
    *arena<U>(0x14070) = (U)r.range(0, 9), *arena<U>(0x14294) = ic_p(0x15100), *arena<U>(0x15108) = ic_p(0x15140), *arena<U>(0x14298) = r.range(0, 2) ? ic_p(0x14a00) : 0, *arena<U>(0x14a5c) = aspen_or_none(r, 0x14b00), *arena<float>(0x14b04) = r.range(0, 3) ? r.real(-2, 2) : 0;
    const U many = (U)r.range(0, 8);
    for (U k = 0; k < 9; k++) {
        const U rule = 0x15200 + k * 0x20;
        *arena<U>(0x15140 + k * 4) = k < many ? ic_p(rule) : 0, *arena<U>(rule) = r.range(0, 2) ? (U)r.range(8, 12) : (U)r.range(0, 13), au_floats(r, rule + 4, rule + 0x18, 3);
        if (*arena<U>(rule) == 1) *arena<U>(rule + 4) = (U)r.range(0, 2);
    }
    *arena<U>(0x1666c) = (U)r.range(0, 1), *arena<U>(0x1638c) = (U)r.range(0, 2), au_floats(r, 0x165d0, 0x16614, 9), au_floats(r, 0x16394, 0x163a8, 9), swift_ref(r, 0x16360, 0x14, ic_p(0x14d00), 0, 0);
}
// a car's parts
static U __thiscall escallonia_many(U *all, U many) { return dev_note(0x518650, (U)(uintptr_t)all), dev_note(0x518650, many), all[1] = many, dev_next(); }
static U __thiscall escallonia_part(U *slot, const U *ref) { const U answer = auc_assigned<0x510780>(slot, ref); return slot[5] = ref[5], answer; }
static void __thiscall escallonia_message(U **first, U **to, const char *name) { nb_note(0x403be0, *first), h9c_note(0x403be0, name), *to = (U *)(uintptr_t)wordy_any(); }
static void escallonia_car(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x12f515c) = 0, rpv_global(0x12f537c) = 0;
    ic_self(0x414) = ic_p(0x14000), ic_self(0x164) = r.range(0, 2) ? 5 : 4, swift_ref(r, IC_SELF + 0x168, 0x14, ic_p(0x14900), 0, 2), *arena<U>(0x14b90) = (U)r.range(0, 1), ic_self(0x310) = ic_p(0x15000), ic_self(0x314) = (U)r.range(0, 2);
    *arena<U>(0x14000) = ic_p(0x14300), *arena<U>(0x14300) = 0x646f6f57, *arena<U>(0x14304) = 0, apt_set(0x14009, (uint8_t)r.range(0, 3)), *arena<U>(0x14018) = (U)r.range(0, 5), *arena<U>(0x140dc) = (U)r.range(0, 5);
    for (U at : {0x14010u, 0x1401cu, 0x140e0u}) *arena<float>(at) = tarragon_float(r, 9);
    for (U at : {0x14014u, 0x1412cu, 0x140d8u, 0x14130u}) *arena<U>(at) = (U)r.range(0, 1);
    for (U k = 0; k < 2; k++) swift_ref(r, 0x15000 + k * 0x1c, 0x14, r.range(0, 1) ? ic_p(0x15800 + k * 0x400) : 0, 0, k);
    rpq_table(0x14800, swift_table(0), {{0x2c, (void *)&escallonia_seven<7003517>}});
}
static void __thiscall escallonia_named(U self, U *name) { dev_note(0x9dede0, self), nb_note(0x9dede0, name); }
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
            {0x9df240, escallonia_round, nothing, wordy_texts({all_there, known, AUF(bfcd30, AuAt<0x14200>, AuW, AuW, AuW, AuW, AuW), AU(426560, AuAt<0x14600>, AuW, AuOut<3>, AuW), AUC(425920, AuAny), AU(9fbed0, AuFloat, AuW), AU(9fbef0, AuAny, AuW, AuW), {0x9e51d0, (void *)&h9k_kept<0x9e51d0, 0x1341864, U, U, U>}, {0x9e79e0, (void *)escallonia_sky}, {0x9dede0, (void *)escallonia_named}}), {0x13d0db8, 0x1341840, 0x1103b6c, 0x1341864}, 20000},
            {0x517c10, escallonia_seat, says_two, {all_there, known, handle, BETONY_LAND, AU(50e6d0, AuUpTo<9>, AuW), {0x4ea450, (void *)&escallonia_referred<0x4ea450>}, {0x4e6410, (void *)escallonia_to}, {0x40f730, (void *)escallonia_unlinked}, AU(afaed0, TormentilSeldom, AuW, AuIn<3>), AU(512080, AuMaybe<0x16000>, AuW), {0x85d520, (void *)escallonia_box}}, {0x1311650, 0x12f5608, 0x13ce668, 0x12f50b0}, 20000},
            {0xa021f0, escallonia_help, given, wordy_texts({{0xbcdfc0, (void *)&lovage_alloc<0x44>}, handle, {0x40f730, (void *)escallonia_unlinked}, AU(6404d0, AuFirst, AuW, AuW, AuW, AuW), {0x9d7430, (void *)&auc_assigned<0x9d7430>}, AU(640b20, AuAny, AuW, AuW), called, ref_gone, lookup, {0xbfcf40, (void *)escallonia_picture}, AU(a00bf0, AuAny, AuW, AuW), AU(bfc470, AuAt<0x14900>, AuW)}), {0x12f7ecc, 0x13d0e04, 0x13d0db8, 0x10f1f40, 0x10f1f44}, 3000},
            {0x83a8c0, escallonia_models, nothing, {{0xbedf70, (void *)escallonia_half}, {0x463530, (void *)escallonia_bones}, AUC(cec500, AuAny), AU(cec560, AuAny, AuW, AuW, AuW, AuIn<16>), AU(cf0740, AuAny, AuW, AuIn<16>, AuW, AuW, AuW, AuW), AU(40c300, AuAny, AuW, AuW), AU(40c380, AuAny, AuW, AuW), AUF(ccc720, AuAny, AuW, AuW, AuW, AuW, AuW), AU(409830, AuAny, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuIn<3>, AuIn<4>), AU(cd87a0, AuAny, AuW, AuIn<16>), AU(cd8520, AuAny, AuW, AuW, AuW, AuW), AUC(425920, AuAny), AU(9fcaf0, AuAny, AuW), {0x403c20, (void *)escallonia_quoted}, AUC(402f70, AuAt<0x14c00>), AU(484c70, AuFloat, AuW), AU(692710, AuAny, AuW, AuOut<2>, AuW, AuW, AuW, AuW, AuW), AU(695220, AuAny, AuW, AuIn<4>, AuW, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13d0db8, 0x1106c84, 0x1106e38, 0x1103b60, 0x10ffa14, 0x10ff9c4}, 30000},
            {0x76d890, escallonia_guest, given, {let_go, handle, chance, {0x40f730, (void *)escallonia_unlinked}, AU(772b50, AuMaybe<0x400>, AuW), AU(772f40, BasilSo, AuW, AuW), AUF(8b3af0, AuMaybe<0x14300>, AuW, AuW), AUF(8b71b0, AuMaybe<0x14400>, AuW, AuW), AU(77d630, AuAny, AuW, AuW), AU(8b2210, BasilMostly, AuW, AuW), AU(8b9dd0, BasilMostly, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), {0x7623a0, (void *)&escallonia_referred<0x7623a0>}, {0x75ae10, (void *)&auc_assigned<0x75ae10>}, AU(760000, AuAny, AuW, AuW), {0x475230, (void *)hyssop_between}, {0x76a450, (void *)escallonia_looks}, AU(75ca40, AuAny, AuW, AuW), AU(75b160, AuAny, AuW, AuW), AU(75b690, AuAny, AuW, AuW), AU(75ba90, AuAny, AuW, AuW), AU(769df0, AuAny, AuW, AuW), AU(763440, AuAny, AuW, AuW), AU(75c3b0, AuAny, AuW, AuW), AU(75bdd0, AuAny, AuW, AuW), AU(75c150, AuAny, AuW, AuW), AU(76b260, AuAny, AuW, AuW), AU(7e1490, AuAny, AuW, AuW)}, {0x13063bc, 0x1306920}, 60000},
            {0x500e90, escallonia_rules, nothing, {AU(5003f0, AuFloat, AuW), AU(4a8af0, AuUpTo<100>, AuW), {0x4ab6f0, (void *)escallonia_known}, AU(af1290, AuFloat, AuW), AU(5a1b70, BasilSo, AuW), AU(5a1b40, AuSign, AuW), AU(59b030, AuAny, AuW), AU(5d97a0, BasilSo, AuW), AU(4fe8f0, BasilMostly, AuW, AuOut<3>), AU(4fea70, BasilMostly, AuW, AuOut<3>), AU(4fedf0, BasilMostly, AuW, AuOut<3>), AU(4feeb0, BasilMostly, AuW, AuOut<3>), AU(4fefc0, AuFloat, AuW), AU(59ba50, AuFloat, AuW), {0xbb5940, (void *)escallonia_value}, {0xbb5970, (void *)escallonia_way}, {0xbb59a0, (void *)escallonia_number}, AU(bb5880, BasilMostly, AuW, AuW), AU(af0ef0, BasilSo, AuW), AU(500780, BasilSo, AuW, AuOut<3>), AU(531170, AuAny, AuW, AuIn<3>, AuW, AuW, AuW), AU(59ab70, AuAny, AuW, AuW)}, {0x12f4b54, 0x12f54e0, 0x12f5034}, 60000},
            {0x519540, escallonia_car, nothing, wordy_texts({all_there, handle, let_go, {0x518650, (void *)escallonia_many}, AU(52cf40, AuMaybe<0x14800>, AuW, AuW, AuW, AuW), AU(529570, AuMaybe<0x14800>, AuW, AuW, AuW, AuW), AU(510d30, AuAt<0x14900>, AuW), {0x510780, (void *)escallonia_part}, {0x403be0, (void *)escallonia_message}, says_so}), {0x12f515c, 0x12f537c}, 30000},
        });
    }
#endif
