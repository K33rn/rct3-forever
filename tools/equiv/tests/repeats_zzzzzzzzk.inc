// What an animal does next, ground levelled (forever/src/rewrite/repeats_zzzzzzzzk.cpp).
#if EQUIV_PART == 1
// an animal
static U __thiscall teal_place(U self) { h6_note<0xb448b0>(self); for (U k = 0; k < 3; k++) arena<float>(0x14830)[k] = (float)(dev_next() % 2001) / 500 - 2; return ic_p(0x14800); }
static U __thiscall teal_many(U self) { return h6_note<0xb17c50>(self), *arena<U>(0x14700); }
static U __thiscall teal_bone(U self, U **name) { h6_note<0xb44910>(self), nb_note(0xb44910, *name); const U v = dev_next(); return v % 8 == 0 ? ~0u : v % 4; }
static U __thiscall teal_member(U self) { h6_note<0xb53710>(self); const U v = dev_next(); return v % 8 == 0 ? 0 : ic_p(v & 8 ? 0x15000 : 0x15100); }
static void teal_animal(Rng &r) {
    strewn_args(r, 1), *arena<float>(0x60) = r.real(0, 2), nt_handles(), betony_grid(r, 1);
    rpv_global(0x13ceabc) = 1, rpv_global(0x13ce7e0) = 2, rpv_global(0x13cea98) = 0;
    rsr_ref(r, IC_SELF + 0x9c, r.range(0, 3) ? 0 : ic_p(0x15240), 1, 0x15300), quick_link(0x98, 0), rsr_ref(r, IC_SELF + 0xb8, r.range(0, 3) ? 0 : ic_p(0x15280), 2, 0x15340), quick_link(0xb4, 1);
    *arena<float>(IC_SELF + 0x64) = r.range(0, 3) ? r.real(0, 90) : r.real(0, 6), ic_self(0x68) = r.range(0, 5) ? 0 : 1, *arena<float>(IC_SELF + 0xd0) = r.real(0, 9);
    *arena<U>(0x140a8) = r.next(), *arena<float>(0x14230) = r.range(0, 2) ? 0 : r.real(-1, 3), *arena<U>(0x14234) = (U)r.range(-1, 2), *arena<U>(0x14260) = (U)r.range(0, 7);
    for (U at : {0x140acu, 0x140fcu, 0x140fdu, 0x150fcu, 0x151fcu, 0x14eb4u}) apt_set(at, (uint8_t)(r.range(0, 2) == 0));
    for (U k = 0; k < 10; k++) *arena<float>(0x14600 + k * 4) = r.real(0, 1);
    const U many = *arena<U>(0x14700) = (U)r.range(0, 4);
    for (U k = 0; k <= many; k++) *arena<U>(0x14500 + k * 0x10) = k < many ? ic_p(0x14510 + k * 0x10) : 0, *arena<U>(0x14508 + k * 0x10) = ic_p(0x14400 + k * 0x20), rsr_ref(r, 0x14404 + k * 0x20, r.range(0, 5) ? ic_p(0x15200) : 0, 0, 0x15880 + k * 0x40);
    rpv_global(0x1103b6c) = ic_p(0x14a00), *arena<float>(0x14b14) = r.real(-3, 3), rpv_global(0x1106c54) = aspen_or_none(r, 0x14e00), *arena<float>(0x14e48) = r.real(0, 20);
    *arena<U>(0x14e94) = r.range(0, 1) ? 0 : r.next(), rpq_table(0x14ec0, swift_table(0), {AUV(0x4c, 7004198, AuAny, AuW, AuW)});
    rpq_table(0x15440, swift_table(1), {{0, (void *)teal_bone}}), au_floats(r, 0x15450, 0x15480, 2), *arena<U>(0x154f0) = ic_p(0x15600), *arena<U>(0x154e4) = ic_p(0x15640), *arena<U>(0x15620) = ic_p(0x15700), au_floats(r, 0x15700, 0x15800, 9);
    rpv_global(0x12f468c) = aspen_or_none(r, 0x14f00), *arena<U>(0x14f08) = 9, *arena<U>(0x14f10) = ic_p(0x14d00);
}
// ground
static U __fastcall teal_allowed(U x, U z, const float *before, const float *after) { h6_note<0x8fb1f0>(x & 0xff, z & 0xff); for (U k = 0; k < 4; k++) dev_note(0x8fb1f0, h6_v(before[k])), dev_note(0x8fb1f1, h6_v(after[k])); const U v = dev_next(); return (v & ~0xffu) | (v % 32 != 0); }
static void teal_ground(Rng &r) {
    strewn_args(r, 1), *arena<float>(0x60) = r.real(-9, 9), betony_grid(r, 1), rpq_table(0x14c00, swift_table(0), {AUV(0xc, 7004199, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x2c, 7004200, AuAny, AuW, AuOut<16>, AuW, AuW)});
    const U across = (U)r.range(5, 9);
    apt_set(0x14c04, (uint8_t)across), apt_set(0x14c05, 9), *arena<U>(0x14c24) = ic_p(0x15000), au_floats(r, 0x15000, 0x15798, 9), au_floats(r, 0x15800, 0x15900, 9);
    for (U k = 0; k < 81; k++) *arena<U>(0x15014 + k * 0x18) = r.range(0, 2) ? 0 : ic_p(0x15800 + (U)r.range(0, 15) * 0x10);
    ic_self(0x40) = r.range(0, 7) ? r.next() & ~1u : r.next() | 1, rpv_global(0x10f0bc0) = h6_v(r.real(0, 1)), *arena<float>(IC_SELF + 0xf4) = r.real(-9, 9);
    ic_self(0x1b0) = ic_p(0x14000), ic_self(0x1b4) = (U)r.range(0, 5), ic_self(0x130) = ic_p(0x14100), ic_self(0x138) = (U)r.range(0, 4);
    for (U k = 0; k < 5; k++) { const int from = r.range(0, 8), to = from + r.range(-1, 2); arena<int>(0x14000)[k * 2] = from, arena<int>(0x14000)[k * 2 + 1] = to > 8 ? 8 : to; }
    for (U k = 0; k < 4; k++) *arena<U>(0x14110 + k * 0x2c) = (U)r.range(0, (int)across - 1), *arena<U>(0x14114 + k * 0x2c) = (U)r.range(0, 8), au_floats(r, 0x1411c + k * 0x2c, 0x1412c + k * 0x2c, 9);
    au_floats(r, IC_SELF + 0xc0, IC_SELF + 0xf0, 5), au_floats(r, IC_SELF + 0x1c0, IC_SELF + 0x200, 9);
    for (U k = 0; k < 2; k++) if (r.range(0, 9) == 0) for (U c = 0; c < 3; c++) ic_self(0x1d0 + k * 0x20 + c * 4) = ic_self(0x1c0 + k * 0x20 + c * 4);
    if (r.range(0, 9) == 0) for (U c = 0; c < 3; c++) ic_self(0xe0 + c * 4) = 0;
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
            {0xb7ef80, teal_animal, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, wordy_texts({BETONY_LAND, AU(800860, AuAny, AuW), AU(b7a5a0, AuAt<0x14000>, AuW), AU(b35770, AuAny, AuW), AUF(b31c90, AuNoneMostly, AuW, AuW), {0x40f6e0, (void *)feels_of}, {0x620470, (void *)feels_message}, AU(8055c0, AuAny, AuW, AuW), {0x805750, (void *)ra_no_handle}, AU(b12d00, AuNo, AuW), AU(b12e10, AuFirst, AuW, AuW, AuW, AuW),
                AU(b7a600, AuMaybe<0x14600>, AuW), AU(4261d0, AuFloat, AuW), AU(4261e0, AuFloat, AuW), {0x475180, (void *)rpj_chance}, AU(b36e30, AuAt<0x14e80>, AuW), AU(b15a30, AuNoneMostly, AuW), AU(b7ecf0, AuNoneMostly, AuW), AU(b58950, AuNoneMostly, AuW), AUC(491140, AuAny), AU(b9f120, AuNo, AuW, AuW, AuOutW<1>, AuOutW<1>, AuOutW<1>), AUF(b16780, AuNoneMostly, AuW, AuW, AuW), AUC(40eed0, AuAt<0x14ea0>), AU(b1c670, AuNoneMostly, AuW),
                {0xb448b0, (void *)teal_place}, AUF(b1fce0, AuNoneMostly, AuW, AuIn<3>, AuIn<3>), AUF(b23700, AuAt<0x14ec0>, AuW, AuW, AuW), AU(b34d50, AuAny, AuW, AuW, AuW), AU(b37ca0, AuAny, AuW), AU(b7b8f0, AuAny, AuW), {0xb53710, (void *)teal_member}, AUF(b18aa0, AuNoneMostly, AuW, AuW, AuW), AU(b2da50, AuNoneMostly, AuW), AU(b2ae80, AuFirst, AuW, AuW, AuW, AuW), AU(b7d160, AuFirst, AuW, AuW, AuW, AuW),
                {0xb17c50, (void *)teal_many}, AU(b53830, AuAt<0x14500>, AuW), AU(b45310, AuYes, AuW), AU(b34d90, AuAny, AuW, AuW, AuW), AU(b47380, AuAny, AuW, AuW), AUC(444090, AuAt<0x14e00>), AU(b41ee0, AuAny, AuW, AuW), AU(b7bb70, AuAny, AuW), AU(b7b010, AuMaybe<0x15240>, AuW), AU(b44910, AuAt<0x15400>, AuW), {0x8bcc90, (void *)saxifrage_cell}, AUC(494470, AuAt<0x14f00>), {0x492350, (void *)saxifrage_own}, AU(b609c0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW), AU(b7cba0, AuAny, AuW, AuW)}),
                {0x13ceabc, 0x13ce7e0, 0x13cea98, 0x1103b6c, 0x1106c54, 0x12f468c, 0x1311650}, 120000},
            {0x9225b0, teal_ground, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(920910, AuAny, AuW), AU(91d8c0, AuAny, AuW, AuW, AuW, AuInOut<4>), {0x8fb1f0, (void *)teal_allowed}, AUC(624440, AuAny), AU(925dd0, AuAny, AuW, AuW, AuW, AuW), {0x454850, (void *)celandine_as_colour}, AU(919b20, AuAny, AuW, AuInOut<1>, AuInOut<1>, AuInOut<1>, AuInOut<1>), AUF(8fb270, AuAny, AuB, AuB, AuW, AuW), AU(92d210, AuAny, AuW)}, {0x1311650, 0x10f0bc0}, 60000},
        });
    }
#endif
