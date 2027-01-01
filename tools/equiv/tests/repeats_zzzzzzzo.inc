// A water cannon and water dropped from a ride's cars (forever/src/rewrite/repeats_zzzzzzzo.cpp).
#if EQUIV_PART == 1
static U __thiscall sainfoin_pose(U self, float *to, U bone) { h6_note<0x70040c0>(self, bone); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static U *__thiscall sainfoin_white(U *to, U red, U green, U blue) { return h6_note<0x402bf0>(red, green, blue), *to = dev_next(), to; }
static U __thiscall sainfoin_fader(U *self, U a, U b, U which, const U *place, const U *still, U c) {
    h6_note<0x47d570>((U)(uintptr_t)self, a, b, which, c);
    for (U k = 0; k < 3; k++) dev_note(0x47d570, place[k]), dev_note(0x47d570, still[k]);
    return self[3] = ic_p(0x15800), *arena<U>(0x1580c) = ic_p(0x15900), *arena<U>(0x15844) = wordy_any(), (U)(uintptr_t)self;
}
static void sainfoin_ref(Rng &r, U at, U k, bool is_there) {   // to part k of the one object
    ic_self(at + 4) = is_there ? ic_p(0x14000) : ic_p(0x14040), ic_self(at + 0x14) = is_there ? ic_p(0x15000 + k * 0x200) : 0, apt_set(IC_SELF + at + 0x18, (uint8_t)r.range(0, 1));
}
// the cannon
static void sainfoin_cannon(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), nt_handles(), comfrey_loud(r), *arena<U>(0x60) = ic_p(0x14080), *arena<float>(0x1408c) = r.range(0, 9) ? r.real(0, 0.6f) : 0;
    *arena<U>(0x1400c) = ic_p(0x14200), *arena<U>(0x1404c) = 0, rpq_table(0x14200, swift_table(0), {AUV(4, 70040c1, AuAt<0x14100>, AuW)}), *arena<U>(0x14114) = ic_p(0x14140), *arena<U>(0x14118) = 3;
    rpv_global(0x130654c) = 1, rpv_global(0x1309020) = 2;
    for (U k = 1; k < 3; k++) *arena<U>(0x14140 + k * 4) = ic_p(0x14180 + k * 0x20), *arena<U>(0x14190 + k * 0x20) = 0x15000 + k * 0x200 - 0x14200;
    quick_link(0xb0, 0), quick_link(0x140, 1), sainfoin_ref(r, 0xb0, 1, r.range(0, 3)), sainfoin_ref(r, 0x140, 2, r.range(0, 3));
    *arena<U>(0x15390) = r.range(0, 3) ? 0x11 : (U)r.range(0x10, 0x12), *arena<U>(0x15394) = r.range(0, 4) ? 1 : (U)r.range(0, 2), au_floats(r, 0x15480, 0x1548c, 20);
    au_floats(r, self + 0x18, self + 0x34, 9), ic_self(0x38) = (U)r.range(0, 2), ic_self(0x3c) = r.range(0, 2) ? r.next() : ~0u, ic_self(0x40) = r.next(), *arena<float>(self + 0x48) = r.real(0, 2);
    for (U k = 0; k < 2; k++) {
        float &aimed = *arena<float>(self + 0x50 + k * 4);
        aimed = r.real(-1.2f, 1.2f), *arena<float>(self + 0xcc + k * 4) = r.range(0, 2) ? r.range(0, 1) ? aimed : aimed + r.real(-0.03f, 0.03f) : r.real(-1, 1);
    }
    *arena<float>(self + 0xe8) = r.range(0, 2) ? r.real(0, 1) : 0, au_floats(r, self + 0x168, self + 0x184, 20), ic_self(0x188) = (U)(r.range(0, 1) ? 3 : r.range(0, 4)), *arena<float>(self + 0x18c) = r.real(0, 1.3f), *arena<float>(self + 0x190) = r.real(0, 3);
    ic_self(0x194) = aspen_or_none(r, 0x15600), ic_self(0x198) = (U[]){2, 2, 2, 3, 1}[r.range(0, 4)], *arena<U>(0x1560c) = ic_p(0x15700), apt_set(0x15611, (uint8_t)r.range(0, 1)), rpq_table(0x15600, swift_table(3), {AUV(0, 70040c2, AuAny, AuW, AuW)});
    *arena<U>(0x16484) = ic_p(0x16600), rpq_table(0x16608, swift_table(1), {{8, (void *)sainfoin_pose}}), rpv_global(0x13429a8) = aspen_or_none(r, 0x16800), *arena<U>(0x16848) = aspen_or_none(r, 0x17000);
    const float wide = r.real(5, 250);
    au_floats(r, 0x16520, 0x1652c, wide), au_floats(r, 0x17160, 0x1716c, wide), au_floats(r, 0x16b60, 0x16b6c, wide);
    rpv_global(0x133a380) = r.next(), rpv_global(0x12ff65c) = r.next(), rpv_global(0x13112cc) = r.next() & ~1u | (U)r.range(0, 1), *(float *)&rpv_global(0x13112c8) = r.real(0.5f, 9);
}
// the drops
static void sainfoin_drops(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), comfrey_loud(r), *arena<float>(0x60) = r.real(0, 0.5f), ic_self(0x8c0) = (U)(r.range(0, 9) ? r.range(1, 4) : 0), ic_self(0x8c4) = ic_p(0x16c00), *arena<float>(self + 0x8cc) = r.real(-0.5f, 0.7f), *arena<float>(self + 0x880) = r.range(0, 9) ? r.real(0, 9) : -1;
    for (U k = 0; k < 4; k++) {
        const U its = 0x16c00 + k * 0x14;
        *arena<U>(its) = r.range(0, 2) ? ~0u : r.next(), *arena<U>(its + 4) = r.next(), *arena<float>(its + 8) = r.real(0, 1), *arena<U>(its + 0xc) = (U)r.range(r.range(0, 2) ? 0 : -1, 9), *arena<U>(its + 0x10) = (U)r.range(r.range(0, 2) ? 1 : 0, 3);
    }
    apt_set(self + 0x250, (uint8_t)(r.range(0, 9) ? 1 : 0)), apt_set(self + 0x8e8, (uint8_t)r.range(0, 1)), ic_self(0x424) = ic_p(0x16200), rpq_table(0x16200, swift_table(1), {{8, (void *)sainfoin_pose}});
    const U many = (U)r.range(0, 3);
    ic_self(0x8d0) = ic_p(0x16000);
    for (U k = 0; k <= many; k++) *arena<U>(0x16000 + k * 0x20) = k < many ? ic_p(0x16020 + k * 0x20) : 0, *arena<U>(0x16008 + k * 0x20) = aspen_or_none(r, 0x16f00 + k * 0x20);
    ic_self(0x8e0) = ic_p(0x16100), *arena<U>(0x16100) = ic_p(0x16120);
    rpq_table(0x16440, swift_table(2), {AUV(0x94, 70040c3, AuMaybe<0x16600>, AuW)}), *arena<U>(0x16610) = (U)(r.range(0, 5) ? 1 : 3), *arena<U>(0x16618) = r.range(0, 5) ? r.next() & ~0x42u : r.next();
    rpv_global(0x133a380) = r.next(), rpv_global(0x12ff65c) = r.next(), rpv_global(0x1302e5c) = r.range(0, 3) ? r.next() : 0;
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
            {0x8b8ea0, sainfoin_cannon, given, wordy_texts({odds, handle, let_go, no_handle, along, {0xbcdfc0, (void *)bistort_room}, {0xbedd30, (void *)&betony_twist<0xbedd30>}, AU(8b6e80, AuAny, AuW), AU(759800, AuAny, AuW), AU(8b6140, AuYes, AuW, AuIn<3>, AuOut<2>, AuOut<1>, AuW), AU(8b8ca0, AuAny, AuW, AuW), AU(7cf660, AuAny, AuW, AuW, AuW), AU(7cacb0, AuAny, AuW, AuW, AuW),
              AU(833850, AuAt<0x16400>, AuW), AU(8b6a80, AuAny, AuW), AU(94ef60, AuAny, AuW, AuW), AU(94ddd0, AuAny, AuW, AuW, AuIn<3>), AUC(a63450, AuAt<0x16800>), AU(94dcc0, AuAny, AuW, AuW, AuW), AU(8b7370, AuAny, AuW), {0x47d160, (void *)sweetflag_sound}, {0xbcf850, (void *)nb_text_from}, AU(ce4770, AuAny, AuW, AuW), AU(ce4780, AuAny, AuW, AuW)}),
             {0x130654c, 0x1309020, 0x13429a8, 0x133a380, 0x12ff65c, 0x13112c8, 0x13112cc}, 100000},
            {0x51a6b0, sainfoin_drops, given, wordy_texts({odds, {0xbcdfc0, (void *)bistort_room}, AU(5120f0, AuMaybe<0x16400>, AuW), AU(5c0040, AuAny, AuW), AU(5d4930, AuAny, AuW), AU(50c090, AuAny, AuW), AU(94ddd0, AuAny, AuW, AuW, AuIn<3>), {0x402bf0, (void *)sainfoin_white}, AU(94dd40, AuAny, AuW, AuW, AuW, AuIn<3>, AuW), AU(9c48e0, AuFirst, AuW, AuW, AuW, AuW),
              AU(9c52b0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(513160, AuFirst, AuW, AuW), AU(5aa650, AuAny, AuW, AuW), AUC(4751e0, AuUpTo<99>), AU(518390, AuUpTo<2>, AuW, AuW), AU(50dff0, AuYes, AuW, AuIn<3>, AuIn<3>), AU(50c0d0, AuAny, AuW, AuIn<3>, AuIn<3>), AU(50f0d0, AuAny, AuW), AU(40f730, AuAny, AuW),
              {0x47d160, (void *)sweetflag_sound}, {0x47d570, (void *)sainfoin_fader}, {0xbcf850, (void *)nb_text_from}, AU(ce4770, AuAny, AuW, AuW)}),
             {0x133a380, 0x12ff65c, 0x1302e5c}, 100000},
        });
    }
#endif
