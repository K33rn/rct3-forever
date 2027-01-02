// Bones turned by all that plays, a place on a piece of track (forever/src/rewrite/repeats_zzzzzzzzd.cpp).
#if EQUIV_PART == 1
// a turn into another
static void ragwort_blend(Rng &r) {
    strewn_args(r, 5), turned_some(r, arena<float>(0x14000)), turned_some(r, arena<float>(0x14010)), turned_some(r, arena<float>(IC_SELF));
    *arena<float>(0x60) = r.real(0, 1), *arena<float>(0x64) = r.range(0, 3) ? r.real(0, 1) : 0, *arena<U>(0x68) = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
// a bone
static void ragwort_bone(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = (U)r.range(0, 3);
    const U many = (U)r.range(0, 5);
    ic_self(0) = ic_p(0x14000), ic_self(0x1c) = ic_p(0x14680), *arena<U>(0x14690) = ic_p(0x15800);
    for (U k = 0; k < 4; k++) turned_some(r, arena<float>(0x15810 + k * 0x60));
    for (U k = 0; k <= many; k++) {
        const U its = 0x14100 + k * 0x40;
        arena<U>(0x14000 + k * 0x10)[0] = k == many ? 0 : ic_p(0x14010 + k * 0x10), arena<U>(0x14000 + k * 0x10)[2] = ic_p(its);
        *arena<U>(its + 0x10) = ic_p(0x14400 + (U)r.range(0, 1) * 0x60), *arena<U>(its + 0x20) = k ? *arena<U>(its - 0x20) - (U)(r.range(0, 2) == 0) : 9, *arena<float>(its + 0x30) = r.range(0, 5) ? r.real(0, 1) : r.range(0, 1) ? 0.01f : 1.0f;
        *arena<float>(its + 0x34) = r.range(0, 3) ? r.real(0, 1) : 0, *arena<uint16_t>(its + 0x3a) = (uint16_t)r.range(0, 4), *arena<U>(its + 0x3c) = ic_p(0x14600 + k % 2 * 0x20);
    }
    for (U k = 0; k < 2; k++) {
        const U motion = 0x14400 + k * 0x60;
        *arena<U>(motion + 0x1c) = (U)r.range(1, 6), *arena<U>(motion + 0x2c) = ic_p(0x15000 + k * 0x280), *arena<U>(motion + 0x3c) = r.range(0, 1) ? ic_p(0x14700) : 0, *arena<U>(motion + 0x4c) = ic_p(0x14740);
        *arena<U>(0x14614 + k * 0x20) = ic_p(0x14640 + k * 0x10);
        for (U b = 0; b < 4; b++) *arena<uint16_t>(0x14640 + k * 0x10 + b * 2) = (uint16_t)r.range(0, 6);
    }
    for (U k = 0; k < 80; k++) turned_some(r, arena<float>(0x15000 + k * 16));
    for (U k = 0; k < 8; k++) arena<uint16_t>(0x14700)[k * 2] = (uint16_t)r.range(1, 9), arena<uint16_t>(0x14700)[k * 2 + 1] = (uint16_t)r.range(0, 20);
}
// a place on a piece
static U __thiscall ragwort_there(U self, U along, float *place, float *turn, U back, U a, U how, float *b, float *c, float *d, float *e) {
    h6_note<0xbc7940>(self, along, back, a, how, (U)(uintptr_t)b, (U)(uintptr_t)c, (U)(uintptr_t)d), dev_note(0xbc7940, (U)(uintptr_t)e);
    for (float *const its : {place, b, d}) if (its) rpy_put(its);
    for (float *const its : {turn, c, e}) if (its) for (U k = 0; k < 12; k++) if (k % 4 != 3) its[k] = rpx_float() / 143;
    return BasilMostly::out(0);
}
static void ragwort_piece(Rng &r) {
    strewn_args(r, 9), *arena<float>(0x60) = r.real(0, 9), rpq_table(IC_SELF + 0x40, swift_table(0), {AUV(0x94, 7004176, AuAt<0x14400>, AuW)}), *arena<U>(0x14418) = (U)r.range(0, 1) * 0x10 | (U)r.range(0, 1) * 0x10000 | (r.next() & 0xffe0ffef);
    apt_set(IC_SELF + 0x190, (uint8_t)r.range(0, 2)), arena<U>(0x60)[4] = (U)r.range(0, 5), arena<U>(0x60)[1] = aspen_or_none(r, 0x14000), arena<U>(0x60)[2] = ic_p(0x14100), *(float *)&rpv_global(0x10ee9a0) = r.real(0, 2);
    arena<U>(0x60)[5] = aspen_or_none(r, 0x14020), arena<U>(0x60)[6] = aspen_or_none(r, 0x14140), arena<U>(0x60)[7] = aspen_or_none(r, 0x14040), arena<U>(0x60)[8] = aspen_or_none(r, 0x14180);
    for (U k = 0; k < 3; k++) *arena<U>(0x14130 + k * 0x40) = (U)(r.range(0, 1) ? r.range(0, 9) : r.range(97, 104));
    apt_set(0x14601, (uint8_t)r.range(0, 3)), *arena<float>(0x14754) = r.range(0, 3) ? r.real(-3, 3) : 0;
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
            {0xbb8430, ragwort_blend, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(void *, U, U, U, U, U))fn)(AU_SELF, ic_p(0x14000), a[0], ic_p(0x14010), a[1], a[2]), 0u; }, {{0xc2f650, (void *)&turned_between}}, {}, 50000},
            {0xbba430, ragwort_bone, [](void *fn) { return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, ic_p(0x16000), *arena<U>(0x60), ic_p(0x16100)), 0u; }, {{0xc2f650, (void *)&turned_between}, {0xbb69e0, (void *)&turned_when}}, {}, 100000},
            {0x5c4eb0, ragwort_piece, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]) & 0xff; }, {AU(5c1590, AuYes, AuW), {0xbc7940, (void *)ragwort_there}, AU(bc78f0, AuFloat, AuW), {0xbede50, (void *)&dawn_turned<0xbede50>}, along, AU(5c0200, AuAny, AuW, AuOut<16>, AuB),
              AU(5c0040, AuAny, AuW), AU(5d4950, AuAt<0x14600>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x14600>, AuW)}, {0x10ee9a0}, 60000},
        });
    }
#endif
