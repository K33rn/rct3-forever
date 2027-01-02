// More larger ones on their own (forever/src/rewrite/repeats_zzzzzzzzzs.cpp).
#if EQUIV_PART == 1
enum : U { FEVERFEW_A = 0x14000, FEVERFEW_B = 0x15000, FEVERFEW_C = 0x15800, FEVERFEW_D = 0x16000, FEVERFEW_E = 0x16800, FEVERFEW_F = 0x17000, FEVERFEW_G = 0x18000 };
static void feverfew_screen(Rng &r) {
    rpv_global(0x13d0db8) = ic_p(FEVERFEW_E), rpv_global(0x13d0e34) = r.next(), rpv_global(0x1400304) = r.next(), rpv_global(0x14002fc) = r.next();
    rpq_table(FEVERFEW_E, swift_table(0), {AUV(0xac, 7004391, AuAny, AuW, AuW, AuW), AUV(0xb8, 7004392, AuAny, AuW, AuW, AuW), AUV(0x44, 7004393, AuAny, AuW, AuW), AUV(0xb0, 7004394, AuAny, AuW, AuW, AuIn<1>)});
    rpq_table(FEVERFEW_A, swift_table(1), {AUV(0, 7004395, AuAny, AuW, AuW), AUV(8, 7004396, AuAt<FEVERFEW_C>, AuW, AuW, AuW, AuW), AUV(0xc, 7004397, AuAny, AuW)}), rpq_table(FEVERFEW_D, swift_table(2), {AUV(0, 7004398, AuAny, AuW, AuW), AUV(8, 7004399, AuAt<FEVERFEW_C + 0x100>, AuW, AuW, AuW, AuW), AUV(0xc, 7004400, AuAny, AuW)}), rpq_table(FEVERFEW_B, swift_table(3), {AUV(4, 7004401, AuAny, AuW)});
    for (U its : {(U)FEVERFEW_A, (U)FEVERFEW_B, (U)FEVERFEW_D}) *arena<U>(its + 4) = (r.next() & ~0xffffu) | (U)r.range(1, 2);
}
static U __fastcall feverfew_held(U many, U parts, U once) { return h6_note<0xbec340>(many, parts, once), ic_p(FEVERFEW_A); }
static U __fastcall feverfew_order(U many, U how) { return h6_note<0xbffb60>(many, how), ic_p(FEVERFEW_D); }
static U __fastcall feverfew_shape(U many, U held, U a, U b, U c, U d, U e, U f, U g, U h) { return h6_note<0xbe8fe0>(many, held, a, b, c, d, e, f), dev_note(0xbe8fe0, g), dev_note(0xbe8fe0, h), ic_p(FEVERFEW_B); }
static void feverfew_edge(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), feverfew_screen(r), *arena<U>(0x60) = r.next();
    U *const tile = arena<U>(0x100);
    tile[0] = (r.next() & ~0xffu) | (U)(r.range(0, 4) != 0), tile[6] = (U)r.range(-2, 9), tile[7] = (U)r.range(-2, 9), tile[8] = (U)r.range(0, 9), tile[11] = r.next();
    for (U k = 12; k < 28; k++) tile[k] = (U)r.range(-9, 9);
}
// may go on
template <U AT> static U __thiscall feverfew_next(U its, U a) { h6_note<AT>(its, a); const U which = dev_next() % 6; return which == 5 ? 0 : ic_p(FEVERFEW_B + which * 0x100); }
static U __thiscall feverfew_led(U its, U which) { h6_note<0x5d6860>(its, which); return which % 5 ? ic_p(FEVERFEW_B + which % 4 * 0x100) : 0; }   // (the same each time)
static void feverfew_goes(Rng &r) {
    strewn_args(r, 0), rpv_global(0x12f54e0) = 0, swift_ref(r, IC_SELF, 0x64, ic_p(FEVERFEW_F), 0, 0);
    *arena<U>(0x60) = (U)r.range(0, 1);
    *arena<U>(FEVERFEW_A + 0x70) = (U)(r.range(0, 7) != 0), *arena<U>(FEVERFEW_A + 0x38c) = (U)(r.range(0, 4) ? r.range(1, 5) : 4), rc_noise(r, FEVERFEW_A + 0x3a8, FEVERFEW_A + 0x3ac), *arena<U>(FEVERFEW_A + 0x390) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 5; k++) *arena<U>(FEVERFEW_B + k * 0x100 + 0xbc) = (U)(r.range(0, 5) == 0), *arena<U>(FEVERFEW_B + k * 0x100 + 0x60) = (U)(r.range(0, 4) ? r.range(9, 0x47) : 0x26);
    ic_self(0xe4) = ic_p(FEVERFEW_C), ic_self(0xe8) = (U)r.range(-1, 4), rc_noise(r, FEVERFEW_C, FEVERFEW_C + 0x20), ic_self(0x154) = ic_p(FEVERFEW_D), ic_self(0x158) = (U)r.range(0, 5);
    for (U k = 0; k < 6; k++) *arena<U>(FEVERFEW_D + k * 0x24 + 0x18) = (U)r.range(3, 4), *arena<U>(FEVERFEW_D + k * 0x24 + 0x1c) = r.next();
    U *const stretch = arena<U>(0x100);
    stretch[0] = ic_p(FEVERFEW_E), *arena<U>(FEVERFEW_E + 4) = 0x30, stretch[12] = r.next(), *(float *)&stretch[1] = r.real(-50, 50), *(float *)&stretch[4] = r.real(-50, 50), stretch[8] = (U)r.range(-2, 5);
}
// the small map
static U __thiscall feverfew_squares(U its, U *to) { return h6_note<7004402>(its), to[0] = dev_next() % 60, to[1] = dev_next() % 12, to[2] = to[0] + dev_next() % 5 - 1, to[3] = to[1] + dev_next() % 4 - 1, dev_next(); }
static U __thiscall feverfew_another(U world, U its) { h6_note<0x4cce80>(world, its); const U which = dev_next() % 6; return which > 3 ? 0 : ic_p(FEVERFEW_A + which * 0x200); }
template <U AT> static U __fastcall feverfew_painted(U column, U row) { return h6_note<AT>(column, row), dev_next(); }
static U __thiscall feverfew_crowds(U guests, const U *shows) { dev_note(0x7b5010, guests), dev_note(0x7b5010, h6_at(shows)); for (U k = 0; k < 20; k++) *arena<U>(IC_SELF + 0x40f8 + dev_next() % 128 * 4) |= dev_next(); return dev_next(); }
static void feverfew_map(Rng &r) {
    strewn_args(r, 4), betony_grid(r, 1), rpv_global(0x12f5544) = 1, rc_noise(r, 0x500 - 8, 0x6500), *arena<uint8_t>(0x14c04) = (uint8_t)(r.range(0, 2) ? r.range(1, 70) : 32 * r.range(1, 2)), *arena<uint8_t>(0x14c05) = (uint8_t)r.range(0, 16);
    ic_self(0xf0) = ic_p(FEVERFEW_C), ic_self(0xf4) = ic_p(FEVERFEW_G), *arena<U>(FEVERFEW_C + 0xd4) = (U)r.range(0, 3), rpv_global(0x12f4e4c) = ic_p(FEVERFEW_C + 0x100), *arena<U>(FEVERFEW_C + 0x164) = ic_p(FEVERFEW_C + 0x200), *arena<U>(FEVERFEW_C + 0x200) = r.range(0, 9) ? r.next() | 1 : 0, *arena<U>(FEVERFEW_C + 0x208) = ic_p(FEVERFEW_A);
    for (U k = 0; k < 0x2000; k += 4) if (r.range(0, 2)) *arena<U>(IC_SELF + 0xf8 + k) = 0;
    for (U k = 0; k < 4; k++) {
        const U its = FEVERFEW_A + k * 0x200;
        rpq_table(its, swift_table(k < 2 ? k : 1), {{4, (void *)&broom_class<0x10e00>}}), rpq_table(its + 0x40, swift_table(3), {{0x1c, (void *)feverfew_squares}}), *arena<U>(its + 0xa8) = ic_p(its + 0x180), *arena<uint8_t>(its + 0x180) = (uint8_t)r.range(5, 16);
    }
    betony_class<0x10e00>(r, FEVERFEW_A, 0, {}, r.range(0, 3) ? 0 : 2), *arena<U>(FEVERFEW_A + 0xa8) = ic_p(FEVERFEW_A + 0x180);
    for (U k = 1; k < 4; k++) *arena<U>(FEVERFEW_A + k * 0x200) = *arena<U>(FEVERFEW_A);
}
// comes out
static U __thiscall feverfew_grid(U *grid, U a, U b, U c) { return h6_note<0x8d63a0>(a, b, c), rpv_global(0x1311650) = ic_p(0x14b00), (U)(uintptr_t)grid; }
static U __thiscall feverfew_ways(U *ways, U building) {
    dev_note(0xb18de0, building);
    for (U k = 0; k < 0x510 / 4; k++) ways[k] = 0;
    ways[0x108 / 4] = dev_next() % 7 - 1;
    for (U k = 0; k < 6; k++) { ways[0x440 / 4 + k] = dev_next() % 3; for (U i = 0; i < 3; i++) ((float *)ways)[0x110 / 4 + k * 4 + i] = rpx_float(); }
    for (U i = 0; i < 3; i++) ((float *)ways)[0x430 / 4 + i] = rpx_float();
    return (U)(uintptr_t)ways;
}
static U __thiscall feverfew_told(U self, float *to) { h6_note<7004403>(self); for (U k = 0; k < 3; k++) dev_note(7004403, h6_v(to[k])), to[k] = dev_next() % 2 ? rpx_float() : to[k]; return dev_next(); }
static U __thiscall feverfew_leads(U self, U column, U row, U most, U which, U one) { return h6_note<7004404>(self, column & 0xff, row & 0xff, most, which, one), (dev_next() & ~0xffu) | dev_next() % 2; }
static void feverfew_comes(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), *arena<U>(0x2c) = 0x8000, rpv_global(0x1311650) = r.range(0, 4) ? ic_p(0x14b00) : 0, rpv_global(0x13ceee8) = r.next(), rpv_global(0x13d0038) = r.range(0, 2) ? ic_p(FEVERFEW_A) : 0;
    rpq_table(FEVERFEW_A, swift_table(0), {{0x14, (void *)feverfew_told}, {0, (void *)feverfew_leads}}), au_floats(r, FEVERFEW_B + 0x30, FEVERFEW_B + 0x3c, r.range(0, 1) ? 5 : 50);
}
// the way in
static void feverfew_way(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), feverfew_screen(r), *arena<uint8_t>(IC_SELF + 0x250) = (uint8_t)(r.range(0, 7) != 0), ic_self(0x1e8) = (U)r.range(-9, 30), ic_self(0x1fc) = (U)r.range(0, 4), ic_self(0x23c) = r.next(), ic_self(0x24c) = ic_p(FEVERFEW_F), ic_self(0x1b8) = ic_p(FEVERFEW_F + 0x40);
    rpq_table(FEVERFEW_F, swift_table(4), {AUV(0x10, 7004405, AuAt<FEVERFEW_A>, AuW, AuW)}), rpq_table(FEVERFEW_F + 0x40, swift_table(5), {{0x1c, (void *)feverfew_squares}});
    rpv_global(0x13062e8) = ic_p(FEVERFEW_G), *arena<U>(FEVERFEW_G + 0x30) = (r.next() & ~0xffffu) | (U)r.range(1, 3), *arena<U>(FEVERFEW_G + 0x34) = ic_p(FEVERFEW_G + 0x40), *arena<U>(FEVERFEW_G + 0x40) = ic_p(FEVERFEW_G + 0x80), *arena<U>(FEVERFEW_G + 0x80) = ic_p(FEVERFEW_G + 0xc0), *arena<U>(FEVERFEW_G + 0xc0) = r.next();
}
static U *__thiscall feverfew_picked(U *room, const U *picture, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(0x431070, *picture), room[0] = dev_next(), room; }
// a picture written
static U __stdcall feverfew_plain(U device, U across, U along, U format, U where, U *to, U none) { return h6_note<7004406>(device, across, along, format, where, none), *to = ic_p(FEVERFEW_C), dev_next() % 9 ? 0 : dev_next() | 1; }
static U __stdcall feverfew_locked(U its, U *to, U none, U how) { return h6_note<7004407>(its, none, how), to[0] = 20 + dev_next() % 3 * 4, to[1] = ic_p(FEVERFEW_G), dev_next() % 9 ? 0 : dev_next() | 1; }
template <U AT> static U __stdcall feverfew_com(U its) { return h6_note<AT>(its), dev_next(); }
static U __stdcall feverfew_copied(U to, U a, U b, U from, U c, U d, U how, U e) { return h6_note<0xcf40a3>(to, a, b, from, c, d, how, e), dev_next() % 9 ? 0 : dev_next() | 1; }
static U __thiscall feverfew_written(U file, const uint8_t *from, U bytes) { h6_note<0xbe4060>(file, bytes); for (U k = 0; k < bytes; k++) dev_note(0xbe4060, from[k]); return dev_next(); }
template <U SLOT> static U __fastcall feverfew_is(U its) { return h6_note<7004408 + SLOT / 4>(its), *arena<U>(0x80 + SLOT); }
static void feverfew_picture(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, ic_self(0x14) = ic_p(FEVERFEW_A), *arena<U>(FEVERFEW_A + 0x24c) = ic_p(FEVERFEW_B), rc_noise(r, FEVERFEW_G, FEVERFEW_G + 0x200);
    rpq_table(FEVERFEW_B, swift_table(0), {{0x90, (void *)feverfew_plain}}), rpq_table(FEVERFEW_C, swift_table(1), {{8, (void *)&feverfew_com<7004412>}, {0x34, (void *)feverfew_locked}, {0x38, (void *)&feverfew_com<7004413>}});
    rpq_table(IC_SELF, swift_table(2), {AUV(0x4c, 7004414, AuMaybe<FEVERFEW_D>, AuW), {4, (void *)&feverfew_is<4>}, {8, (void *)&feverfew_is<8>}, {0xc, (void *)&feverfew_is<12>}});
    *arena<U>(0x84) = (U)r.range(0, 5), *arena<U>(0x88) = (U)r.range(0, 5), *arena<U>(0x8c) = (const U[]){1, 2, 3, 4, 5, 8, 9, 10, 21}[r.range(0, 8)];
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
            {0xaa3680, feverfew_edge, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)), 0u; }, {{0xbec340, (void *)feverfew_held}, {0xbffb60, (void *)feverfew_order}, {0xbe8fe0, (void *)feverfew_shape}, AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(cd75c0, AuAny, AuW)}, {0x1311650, 0x13d0db8, 0x13d0e34, 0x1400304, 0x14002fc}, 20000},
            {0x5e43b0, feverfew_goes, [](void *fn) { return ((U(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(0x100)) & 0xff; }, {AU(5d48d0, AuAny, AuW), AU(59acc0, AuAt<FEVERFEW_A>, AuW), {0x5a7300, (void *)&feverfew_next<0x5a7300>}, {0x569da0, (void *)&feverfew_next<0x569da0>}, {0x5d6860, (void *)feverfew_led}, AU(55f590, AuFloat, AuW), AU(5657b0, AuFloat, AuW), AU(5dbc60, AuUpTo<2>, AuW, AuW, AuW, AuW, AuW), AU(5dbbf0, AuUpTo<2>, AuW, AuW, AuW, AuW), AU(5d97a0, AuUpTo<2>, AuW), AU(5d67e0, AuUpTo<2>, AuW, AuW)}, {0x12f54e0}, 60000},
            {0x6b6fc0, feverfew_map, [](void *fn) { return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, 0u, 0u, 0u, 0u), 0u; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AUC(44cc40, AuAny), AUC(40a010, AuAny), AUC(40da80, AuAny), {0x7b5010, (void *)feverfew_crowds}, {0x4cce80, (void *)feverfew_another}, AU(843900, AuAny, AuX), {0x6b67a0, (void *)&feverfew_painted<0x6b67a0>}, {0x6b6df0, (void *)&feverfew_painted<0x6b6df0>}, {0x6b64b0, (void *)&feverfew_painted<0x6b64b0>}}, {0x1311650, 0x12f5544, 0x12f4e4c}, 6000},
            {0xb19170, feverfew_comes, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0xbcdfc0, (void *)re_alloc}, {0x8d63a0, (void *)feverfew_grid}, AU(800860, AuAny, AuW), AU(8d41b0, AuAny, AuW, AuW, AuW), {0xb18de0, (void *)feverfew_ways}, AU(b448b0, AuAt<FEVERFEW_B>, AuW), AU(b75820, AuAny, AuW, AuIn<3>, AuW, AuW), AUC(b79110, AuAt<FEVERFEW_A>), {0x8bcc90, (void *)lungwort_square}, AUC(475180, AuFloat)}, {0x1311650, 0x13ceee8, 0x13d0038}, 30000},
            {0x5844a0, feverfew_way, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(843900, AuAny, AuX), AU(cd75c0, AuAny, AuW), AU(bd1420, AuUpTo<3>, AuW, AuW), {0x431070, (void *)feverfew_picked}}, {0x1311650, 0x13d0db8, 0x13d0e34, 0x1400304, 0x14002fc, 0x13062e8}, 20000},
            {0xbfb7b0, feverfew_picture, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)) & 0xff; }, {AU(be40d0, AuUpTo<9>, AuW), AU(bd3c60, AuAny, AuW), {0xcf40a3, (void *)feverfew_copied}, {0xbe4060, (void *)feverfew_written}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {}, 20000},
        });
    }
#endif
