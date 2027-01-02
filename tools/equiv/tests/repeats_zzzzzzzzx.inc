// The way back to a path from what is feared, and a person held over the park (forever/src/rewrite/repeats_zzzzzzzzx.cpp).
#if EQUIV_PART == 1
static U __thiscall sundew_walks(U self, const U *to, const U *faces, U step) { h6_note<0x7c2f40>(self, step); for (U k = 0; k < 3; k++) dev_note(0x7c2f40, to[k]), dev_note(0x7c2f40, faces[k]); return (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __thiscall sundew_ends(U self) { return dev_note(7004262, self), dev_next() % 3 ? 3 : dev_next() % 3; }
static void sundew_park(Rng &r) {
    *arena<U>(0x14c24) = ic_p(0x15000), *arena<U>(0x15f64) = (U)r.range(6, 9), *arena<U>(0x15f68) = (U)r.range(6, 9), *arena<U>(0x15f6c) = ic_p(0x16000);
    const int many = r.range(1, 3), rough = r.range(0, 2);
    for (U k = 0; k < 81; k++) {
        *arena<U>(0x16000 + k * 0x18) = (U)r.range(-1, many - 2), apt_set(0x15012 + k * 0x18, (uint8_t)(r.range(0, 6) ? 2 : 0));
        for (U c = 0; c < 4; c++) *arena<float>(0x15000 + k * 0x18 + c * 4) = (float)r.range(0, rough) * 0.07f;
    }
    for (U k = 0; k < 2; k++) *arena<float>(0x14c14 + k * 4) = r.real(2, 5), *arena<float>(0x14c1c + k * 4) = 1 / *arena<float>(0x14c14 + k * 4);
}
static void sundew_flees(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = r.real(0, 2), rpv_global(0x13ce968) = 1, rsr_ref(r, IC_SELF + 0x1c0, r.range(0, 15) ? ic_p(0x14000) : 0, 1, AU_D), betony_grid(r, 6), sundew_park(r);
    apt_set(0x141f4, (uint8_t)(r.range(0, 15) == 0)), apt_set(0x140ac, (uint8_t)(r.range(0, 15) == 0)), *arena<U>(0x1444c) = (U)r.range(-1, 4);
    for (U k = 0; k < 3; k++) {
        const float at = k == 1 ? r.real(0, 9) : *arena<float>(0x14c0c + k * 2) + r.real(0, 7) * *arena<float>(0x14c14 + k * 2);
        *arena<float>(IC_SELF + 0x80 + k * 4) = at, *arena<float>(0x14430 + k * 4) = at - (r.range(0, 3) ? r.real(-7, 7) : r.real(-0.012f, 0.012f)), *arena<float>(IC_SELF + 0x100 + k * 4) = r.real(-2, 2);
    }
    *arena<float>(IC_SELF + 0x118) = r.real(0, 3), apt_set(IC_SELF + 0x120, (uint8_t)r.range(0, 13));
    rpq_table(0x14500, swift_table(0), {{0x30, (void *)sundew_ends}});
    for (U k = 0; k < 4; k++) *arena<U>(0x14564 + k * 4) = r.range(0, 4) ? 0 : r.next();
    rpv_global(0x12f468c) = aspen_or_none(r, 0x14b00 + 0x80), *arena<U>(0x14b88) = 9, *arena<U>(0x14b90) = ic_p(0x17000);
}
static U __thiscall sundew_way(U self, const U *from, const U *way, float *away, U none) { h6_note<0x71cc40>(self, none); for (U k = 0; k < 3; k++) dev_note(0x71cc40, from[k]), dev_note(0x71cc40, way[k]); return *away = rpx_float() + 60, dev_next() % 3 ? 0 : ic_p(0x14500); }
static U __thiscall sundew_bars(U self, const U *from, const U *way, float *away) { h6_note<0x900b40>(self); for (U k = 0; k < 3; k++) dev_note(0x900b40, from[k]), dev_note(0x900b40, way[k]); return *away = rpx_float() + 60, (dev_next() & ~0xffu) | (dev_next() % 4 == 0); }
static U __thiscall sundew_hit(U self, const U *from, const U *way, float *away, const U *kinds, const U *but) { h6_note<0x48c300>(self, kinds[0], kinds[1], but[0], but[1]); for (U k = 0; k < 3; k++) dev_note(0x48c300, from[k]), dev_note(0x48c300, way[k]); return *away = rpx_float() + 60, dev_next() % 2 ? ic_p(0x14f10) : 0; }
static U __thiscall sundew_steep(U self, U column, U row, float *lowest, float *highest) { h6_note<0x8bcf80>(self, column & 0xff, row & 0xff); return *lowest = rpx_float() / 20, *highest = *lowest + (dev_next() % 2 ? 1 : 3), dev_next(); }
static U __thiscall sundew_surface(U self, U x, U z, float *level, U none) { h6_note<0x93e7d0>(self, x, z, none); return *level = rpx_float() / 20 + 1, (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static float __fastcall sundew_stands(U who, U which, U none) { return h6_note<0x7b05e0>(who, which, none), rpx_float() / 20 + 1; }
static U __fastcall sundew_sort(U self) { return dev_note(0xaa8f90, self), *arena<U>(0x14700 + 0xf0); }
static void sundew_held(Rng &r) {
    yarrow_held(r, IC_SELF + 0x138, 0x1309020), sundew_park(r), rpv_global(0x130625c) = aspen_or_none(r, 0x14a00), rpv_global(0x10edcd8) = (U)r.range(0, 1);
    for (U k = 0; k < 2; k++) *arena<float>(0x14c0c + k * 4) = r.real(-60, -40), *arena<float>(0x14c14 + k * 4) = r.real(20, 30), *arena<float>(0x14c1c + k * 4) = 1 / *arena<float>(0x14c14 + k * 4);
    apt_set(0x14120, (uint8_t)r.range(0, 15)), apt_set(0x14121, (uint8_t)r.range(0, 1)), apt_byte(r, IC_SELF + 0x176, 1), *arena<float>(IC_SELF + 0x14c) = r.real(0, 3);
    for (U k = 0; k < 5; k++) *arena<float>(IC_SELF + 0x15c + k * 4) = r.real(0, 900);
    rpv_global(0x130b5c8) = r.range(0, 9) ? 2 : 3, rsr_ref(r, 0x18000, ic_p(0x14d80), 2, 0x14f00), *arena<U>(0x14e3c) = ic_p(0x14e80), *arena<U>(0x14e8c) = r.range(0, 9) ? ic_p(0x14ec0) : 0, *arena<U>(0x14620) = (U)r.range(0, 6), *arena<U>(0x147f0) = r.range(0, 9) ? ic_p(0x14500) : 0;
}
#define SUNDEW_LAND AU(800860, AuAny, AuW), BETONY_LAND, {0xbcdfc0, (void *)re_alloc}, {0x8bcc90, (void *)yarrow_square}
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
            {0x7d32d0, sundew_flees, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {SUNDEW_LAND, AUC(40a090, AuAt<0x14b00>), AUC(491140, AuAt<0x15f00>), AU(b9aae0, AuAny, AuW, AuW), AU(b448b0, AuAt<0x14400>, AuW), AU(b44cd0, AuAt<0x14400>, AuW), AUC(40a010, AuAny), AU(71b370, AuMaybe<0x14500>, AuW, AuIn<3>, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(b9abf0, AuYes, AuW, AuW, AuW), AU(71b4a0, AuUpTo<2>, AuW, AuW, AuW), AUC(494470, AuAt<0x14b80>), AU(492350, AuYes, AuW, AuW, AuW), {0x7c2f40, (void *)sundew_walks}, AUF(7c22e0, AuFloat, AuIn<3>, AuW, AuW), AU(7c2f90, AuAny, AuW)}, {0x13ce968, 0x12f468c}, 100000},
            {0x7b0af0, sundew_held, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {SUNDEW_LAND, YARROW_HELD, AUC(a63450, AuAt<0x14600>), AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), {0x71cc40, (void *)sundew_way}, {0x900b40, (void *)sundew_bars}, AU(48a400, AuFirst, AuW), {0x48c300, (void *)sundew_hit}, AU(7b03a0, AuMaybe<0x14400>, AuW), {0xaa8f90, (void *)sundew_sort}, {0x8bcf80, (void *)sundew_steep}, {0x93e7d0, (void *)sundew_surface}, {0x7b05e0, (void *)sundew_stands}}, {0x12f83f0, 0x13429a8, 0x12f4634, 0x133a270, 0x130625c, 0x1309020, 0x130b5c8, 0x10edcd8, 0x1311650}, 100000},
        });
    }
#endif
