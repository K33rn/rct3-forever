// Drops of water drawn, and the strip of pages on the screen (forever/src/rewrite/repeats_zzzzzzzzp.cpp).
#if EQUIV_PART == 1
enum : U { YARROW_CARD = 0x14b00, YARROW_CORNERS = 0x15000, YARROW_NUMBERS = 0x15040, YARROW_SHAPE = 0x15080 };
static U __thiscall yarrow_screen(U self, int *to) { h6_note<7004241>(self); for (int k = 0; k < 4; k++) to[k] = (int)(dev_next() % 2000) - 100; return dev_next(); }
static void yarrow_card(Rng &r) {   // what is asked of the card, and what is put into its memory
    rpq_table(YARROW_CARD, swift_table(0), {AUV(0x44, 7004242, AuAny, AuW, AuW), AUV(0xa4, 7004243, AuAny, AuW, AuW, AuW), AUV(0xb0, 7004244, AuAny, AuW, AuW, AuW), {0xc0, (void *)yarrow_screen}});
    rpq_table(YARROW_CORNERS, swift_table(1), {AUV(0, 7004245, AuAny, AuW, AuW), AUV(8, 7004246, AuMaybe<0x8000>, AuW, AuW, AuW, AuW), AUV(0xc, 7004247, AuAny, AuW)});
    rpq_table(YARROW_NUMBERS, swift_table(2), {AUV(0, 7004248, AuAny, AuW, AuW), AUV(8, 7004249, AuMaybe<0x9000>, AuW, AuW, AuW, AuW), AUV(0xc, 7004250, AuAny, AuW)});
    rpq_table(YARROW_SHAPE, swift_table(3), {AUV(4, 7004251, AuAny, AuW)});
    for (U its : {(U)YARROW_CORNERS, (U)YARROW_NUMBERS, (U)YARROW_SHAPE}) *arena<U>(its + 4) = (U)r.range(1, 3) | 0x70000;
    rpv_global(0x13d0db8) = ic_p(YARROW_CARD);
}
// drops
static uint8_t g_yarrow_many[0x4008][0x80];   // (more than are drawn at once)
static void yarrow_drop(Rng &r, uint8_t *its, int most_kind, U what) {
    U *const w = (U *)its;
    float *const f = (float *)its;
    for (int k = 0; k < 0x20; k++) w[k] = r.next();
    for (int k = 0; k < 3; k++) f[k] = r.real(-9, 9), f[4 + k] = r.range(0, 4) ? r.real(-3, 3) : 0;
    if (r.range(0, 9) == 0) f[4] = f[5] = f[6] = 0;
    f[0xa] = r.real(0.05f, 2), f[0xc] = r.real(-7, 7), f[0xe] = r.real(0.5f, 3), f[0xf] = f[0xe] * r.real(0, 1.1f), w[0x10] = (U)r.range(0, most_kind);
    f[0x11] = r.range(0, 1) ? 0 : r.range(0, 5) ? r.real(-3, 3) : r.real(-3e-6f, 3e-6f), w[0x12] = (U)r.range(0, 1) * r.next(), f[0x13] = r.range(0, 1) ? (float)r.range(-1, 0) : r.real(0.01f, 0.5f);
    f[0x14] = f[1] + r.real(-2, 2), f[0x15] = r.real(0.5f, 3), w[0x1c] = what, its[0x74] = r.range(0, 1) ? (uint8_t)r.range(1, 255) : 0;
}
static void yarrow_drops(Rng &r) {
    strewn_args(r, 4), yarrow_card(r);
    U *const args = arena<U>(0x60);
    float *const look = arena<float>(0x14d00), *const weather = arena<float>(0x14e00);
    args[0] = ic_p(0x14cc0), args[2] = ic_p(0x14d00), args[3] = (U)r.range(0, 2);
    for (U k = 0; k < 80; k++) *arena<float>(IC_SELF + 0x10 + k * 4) = r.real(0, 1);
    for (U k = 0; k < 3; k++) *arena<float>(IC_SELF + 0x1e8 + k * 4) = r.real(0, 1), look[k] = r.range(0, 5) ? r.real(-1, 1) : 0;
    for (U k = 0; k < 4; k++) weather[0x4c + k] = r.real(0, 1);
    rpv_global(0x1103b6c) = ic_p(0x14e00);
    const int count = r.range(-1, 6);
    arena<U>(0x14cc0)[0] = ic_p(0x14200), arena<U>(0x14cc0)[1] = (U)count;
    for (int k = 0; k < 6; k++) yarrow_drop(r, arena<uint8_t>(0x14200 + (U)k * 0x80), 0x13, r.range(0, 3) ? args[3] : (U)r.range(0, 2));
    if (r.range(0, 5) == 0) memcpy(arena<U>(0x14210), look, 12);
    if (r.range(0, 400) == 0) {
        memset(g_yarrow_many, 0xff, sizeof g_yarrow_many);
        arena<U>(0x14cc0)[0] = (U)(uintptr_t)g_yarrow_many, arena<U>(0x14cc0)[1] = (U)r.range(0x3ffd, 0x4008);
        for (const int k : {0, 5, 0x3ffd, 0x3ffe, 0x3fff, 0x4000, 0x4001, 0x4003, 0x4007}) yarrow_drop(r, g_yarrow_many[k], 0x12, args[3]);
    }
}
// pages
static void yarrow_strip(Rng &r) {
    strewn_args(r, 3), yarrow_card(r);
    U *const args = arena<U>(0x60);
    args[0] = ic_p(0x14cc0), args[1] = (U)r.range(-1, 4), args[2] = (U)r.range(0, 2), *arena<U>(0x14cc0) = ic_p(0x14200);
    const float starts = r.real(0, 1), takes = r.real(0.1f, 2);
    rpv_global(0x10f0b40) = (U)(r.range(0, 3) ? 4 : r.range(2, 6)), *(float *)0x10f0b44 = starts, *(float *)0x10f0b48 = takes, *(float *)0x10f0b8c = r.real(0.01f, 1);
    ic_self(0x24) = (U)r.range(0, 2), ic_self(0x2c) = (U)r.range(0, 2), ic_self(0x30) = ic_p(0x14c00), ic_self(0x38) = ic_p(0x14c40);
    au_floats(r, 0x14c00, 0x14c80, 1);
    for (U k = 0; k < 4; k++) {
        const U its = 0x14200 + k * 0x98, points = 0x14600 + k * 0x80;
        float *const f = arena<float>(its);
        au_floats(r, points, points + 0x80, 1);
        f[1] = r.real(-1, 1), f[2] = r.real(-1, 1), f[0xa] = starts + takes * r.real(-0.3f, 1.2f), f[0x10] = r.real(-1, 1), f[0x11] = r.real(-1, 1), f[0x13] = r.real(0, 1), f[0x14] = r.real(0, 1);
        *arena<U>(its + 0x14) = ic_p(points + 0x48), *arena<U>(its + 0x84) = (U)r.range(0, 1) * r.next(), *arena<U>(its + 0x8c) = ic_p(points), *arena<U>(its + 0x94) = (U)r.range(0, 9);
    }
    rpv_global(0x12f018c) = ic_p(0x14900), rpv_global(0x133a380) = ic_p(0x14d00);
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
            {0x950f30, yarrow_drops, [](void *fn) { const U *const a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {AUF(bec340, AuAt<YARROW_CORNERS>, AuW, AuW, AuW), AUF(bffb60, AuAt<YARROW_NUMBERS>, AuW, AuW), AUF(be8fe0, AuAt<YARROW_SHAPE>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(402c40, AuFirst, AuOutW<1>, AuW, AuW, AuW, AuW), AU(431070, AuAny, AuW, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13d0db8, 0x1103b6c}, 60000},
            {0x9148a0, yarrow_strip, [](void *fn) { const U *const a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, {AUF(bd95b0, AuFirst, AuOutW<1>, AuIn<6>, AuW), AUF(bec370, AuAt<YARROW_CORNERS>, AuW, AuW, AuW), AUF(bffb60, AuAt<YARROW_NUMBERS>, AuW, AuW), AUF(be8fe0, AuAt<YARROW_SHAPE>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUC(481560, AuAny), AU(4823c0, AuAny, AuW), AUC(436770, AuAny), AU(941010, AuAny, AuW), AU(4828b0, AuAny, AuW), AU(9143c0, AuAny, AuW, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<16>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13d0db8, 0x12f018c, 0x133a380, 0x10f0b40, 0x10f0b44, 0x10f0b48, 0x10f0b8c}, 60000},
        });
    }
#endif
