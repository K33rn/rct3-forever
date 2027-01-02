// One who falls, and a rough pebble of glass (forever/src/rewrite/repeats_zzzzzzzzq.cpp).
#if EQUIV_PART == 1
struct ThymePiece { typedef U T; static U out(U) { return dev_next() % 2 ? ic_p(0x14100) : 0; } };
struct ThymeStill { typedef float T; static float out(U) { return (float)(int)(dev_next() % 200) / 130; } };
template <U AT> static U __thiscall thyme_turned(float *rows, const float *a, const float *b) {   // (what is fourth in each row is nobody's)
    for (U r = 0; r < 3; r++) for (U k = 0; k < 3; k++) dev_note(AT, rows[r * 4 + k]);
    for (const float *one : {a, b}) for (U k = 0; k < 3; k++) dev_note(AT, one[k]);
    for (U r = 0; r < 3; r++) for (U k = 0; k < 3; k++) rows[r * 4 + k] = rpx_float();
    return dev_next();
}
static void thyme_falls(Rng &r) {
    static const U DID[] = {0x112, 0x11f, 0x132, 0x133, 0x134, 0x13c, 0x13d, 0x13e, 0x113, 0x13b, 0x111, 0x120}, NEXT[] = {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 4, 5, 6, 7, 7, 8, 9, 0xa, 0xb};
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = r.real(0, 1);
    au_floats(r, IC_SELF + 0x50, IC_SELF + 0x90, 5), ic_self(0xb8) = DID[r.range(0, 11)], *arena<float>(IC_SELF + 0xbc) = r.range(0, 2) ? r.real(0, 4) : r.real(0, 0.3f), *arena<float>(IC_SELF + 0x118) = r.real(0, 3);
    *arena<uint8_t>(IC_SELF + 0x120) = (uint8_t)r.range(0, 3), *arena<uint8_t>(IC_SELF + 0x121) = (uint8_t)r.range(0, 2), ic_self(0x194) = NEXT[r.range(0, 18)], *arena<float>(IC_SELF + 0x3f4) = r.real(-5, 25);
    lovage_ref(IC_SELF + 0x1bc, 0x1c000, 0), *arena<U>(0x1c00c) = aspen_or_none(r, 0x14000), ic_self(0x3dc) = r.range(0, 9) ? ic_p(0x14200) : 0;
    *arena<U>(0x14134) = (U)r.range(-20, 20);
    *arena<float>(0x14240) = r.range(0, 3) ? r.real(-0.2f, 0.5f) : 0, *arena<U>(0x14244) = (r.next() & ~0xcu) | (r.range(0, 2) ? 0 : (U)r.range(0, 3) << 2);
    *arena<U>(0x14b54) = ic_p(0x14c00), apt_set(0x14c04, (uint8_t)r.range(1, 9)), apt_set(0x14c05, (uint8_t)r.range(1, 9)), *arena<U>(0x14c24) = ic_p(0x16000), au_floats(r, 0x16000, 0x16800, 90);
    for (U at : {0x14c0cu, 0x14c10u}) *arena<float>(at) = r.real(-6, -3), *arena<float>(at + 0x10) = r.real(0.2f, 1);
    for (U at = 0x10f2e90; at < 0x10f2ec0; at += 4) if ((at & 15) != 12 && at != 0x10f2ea0) *(float *)(uintptr_t)at = r.real(-2, 2);
}
static void __fastcall thyme_light(const U *pebble, U picture, U a, U b, U c, U d, U e, U f, U g, U h) {
    h6_note<0x9619f0>(pebble[0], pebble[1], pebble[2], pebble[3], pebble[4], picture, a, b, c, d, e, f, g, h), dev_note(0x9619f0, pebble[5] & 0xffff), dev_note(0x9619f0, pebble[0x2c / 4]), dev_note(0x9619f0, pebble[0x3c / 4]), dev_note(0x9619f0, pebble[0x4c / 4]);
    restharrow_all(0x9619f0, (const void *)(uintptr_t)pebble[1], pebble[0] * 4), restharrow_all(0x9619f0, (const void *)(uintptr_t)pebble[2], pebble[0] * 4), restharrow_all(0x9619f0, (const void *)(uintptr_t)pebble[3], pebble[4] * 3);
}
static U __fastcall thyme_sorted(U *pebble) { dev_note(0x960810, pebble[0]), dev_note(0x960810, pebble[4]); for (U at : {0x50u, 0x60u, 0x64u}) pebble[at / 4] = dev_next(); return dev_next(); }
static void thyme_pebble(Rng &r) {
    strewn_args(r, 12), *arena<U>(0x2c) = 0x8000, arena<U>(0x60)[7] = (U)r.range(-1, 2), *arena<float>(0x80) = r.range(0, 5) ? r.real(0, 1) : 0;
}
static U __thiscall thyme_up(float *rows, U up, const float *way) { dev_note(0xbed6e0, up); for (U k = 0; k < 3; k++) dev_note(0xbed6e0, way[k]); for (U r = 0; r < 3; r++) for (U k = 0; k < 3; k++) rows[r * 4 + k] = rpx_float(); return dev_next(); }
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
            {0x7d68e0, thyme_falls, [](void *fn) { return ((void(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)), 0u; }, {AU(a6d7b0, AuAny, AuW, AuOut<16>), {0xbed6e0, (void *)&thyme_up}, {0xbedac0, (void *)&thyme_turned<0xbedac0>}, {0x548a70, (void *)&thyme_turned<0x548a70>}, AU(7c6e70, AuAny, AuW, AuIn<16>, AuIn<16>, AuW), AU(7c2970, AuAny, AuW, AuIn<3>, AuW, AuW), AU(7c1e00, AuMaybe<0x14100>, AuW), AU(a9f170, ThymePiece, AuW, AuIn<3>), AU(7cd220, AuAny, AuW, AuW, AuW), AU(7d3fb0, AuAny, AuW, AuW), {0x475180, (void *)rpj_chance}, AU(a7a100, AuAny, AuW), AU(a79ee0, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(436350, AuMaybe<0x14040>), AU(7a66b0, AuMaybe<0x14060>, AuW), AU(7a9340, AuAny, AuW), AU(448200, AuMaybe<0x14080>, AuW), AU(5b5b00, AuAny, AuW, AuW), AU(5b5b60, AuAny, AuW, AuW), AU(4712b0, AuMaybe<0x140a0>, AuW), AU(759690, AuAny, AuW, AuW, AuW), AU(7cc220, AuAny, AuW, AuW, AuW), AU(a6ed40, AuAny, AuW, AuOut<3>), AU(a6f0a0, ThymeStill, AuW, AuW), AUF(a87e00, AuFirst, AuOut<3>, AuW, AuW, AuW), AUC(436770, AuAt<0x14300>), AU(9024b0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(9d6110, AuAny, AuW, AuIn<3>, AuW), AU(7cbfd0, AuAny, AuW, AuW), AU(7c3ff0, AuAny, AuW, AuIn<3>, AuW), AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(93e7d0, AuYes, AuW, AuW, AuW, AuOut<1>, AuW), AUF(7b05e0, AuFloat, AuW, AuW, AuW), AU(7c2f90, AuAny, AuW), {0x805700, (void *)nt_handle}, AU(8055c0, AuAny, AuW, AuW)}, {0x10f2e90, 0x10f2e94, 0x10f2e98, 0x10f2ea4, 0x10f2ea8, 0x10f2eb0, 0x10f2eb4, 0x10f2eb8}, 150000},
            {0x962c90, thyme_pebble, [](void *fn) { const U *const a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U, U, U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]), 0u; }, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x475180, (void *)rpj_chance}, {0x960810, (void *)thyme_sorted}, {0x9619f0, (void *)thyme_light}}, {}, 8000},
        });
    }
#endif
