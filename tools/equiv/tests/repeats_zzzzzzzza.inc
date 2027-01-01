// A piece laid, a lesson shown, four layers that fall, a guard (forever/src/rewrite/repeats_zzzzzzzza.cpp).
#if EQUIV_PART == 1
// a piece
static U __thiscall saffron_land(U self, const U *from, const U *way, float *far_off, U *face, uint8_t *column, uint8_t *row, uint8_t *side, U more) {
    h6_note<0x8c5360>(self, more);
    for (U k = 0; k < 3; k++) dev_note(0x8c5360, from[k]), dev_note(0x8c5360, way[k]);
    *column = (uint8_t)(dev_next() % 9), *row = (uint8_t)(dev_next() % 9), *side = (uint8_t)dev_next(), *far_off = rpx_float(), face[0] = face[1] = face[2] = dev_next();
    return (dev_next() & ~0xffu) | (dev_next() % 8 != 0);
}
static void saffron_page(Rng &r, U window, float least) { for (U k = 0; k < 2; k++) *arena<float>(window + 0x7c + k * 4) = r.real(-50, 50), *arena<float>(window + 0x84 + k * 4) = r.real(least, 1600); }
static void saffron_piece(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14000), au_floats(r, 0x14000, 0x14008, 900), rpv_global(0x12f83f0) = ic_p(0x14100), saffron_page(r, 0x14100, 400);
    rpv_global(0x13429a8) = aspen_or_none(r, 0x14200), *arena<U>(0x14248) = aspen_or_none(r, 0x14300), rpv_global(0x1311650) = aspen_or_none(r, 0x15f00), *arena<U>(0x15f2c) = r.next(), *arena<U>(0x15f54) = r.next();
    rpv_global(0x130625c) = aspen_or_none(r, 0x15c00), *arena<U>(0x15c2c) = r.next(), apt_set(0x15c54, 9), *arena<U>(0x15c58) = ic_p(0x15000);
    for (U k = 0; k < 81; k++) *arena<U>(0x15000 + k * 4) = r.range(0, 1) ? ic_p(0x15200 + (U)r.range(0, 7) * 0x10) : 0;
    for (U k = 0; k < 8; k++) *arena<U>(0x15200 + k * 0x10) = ic_p(0x15300 + (k & 1) * 4), apt_set(0x15206 + k * 0x10, (uint8_t)r.range(0, 1)), *arena<U>(0x1520c + k * 0x10) = r.range(0, 3) ? 0 : r.next();
    *arena<U>(0x15300) = 0, *arena<U>(0x15304) = r.next() | 1;
    rpv_global(0x1305dd8) = aspen_or_none(r, 0x14400), rpv_global(0x10ef718) = r.next(), rpv_global(0x1306224) = r.next(), rpv_global(0x1310ef8) = r.next(), ic_self(0x224) = aspen_or_none(r, 0x14500), *arena<U>(0x14604) = r.next();
}
// a lesson
static U __thiscall saffron_area(U self, const U *area) { return dev_note(0xa1e8b0, h6_v(self)), hazel_area(0xa1e8b0, area), dev_next(); }
static void saffron_lesson(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[1] = (U)r.range(-1, 4), rpv_global(0x12f83f0) = ic_p(0x14100), saffron_page(r, 0x14100, 400), saffron_page(r, 0x14200, 51), *arena<U>(0x14194) = r.next();
    ic_self(0xa8) = ic_p(0x14200), *arena<U>(0x14374) = (U)r.range(0x13, 0x16), rpv_global(0x10eeaac) = r.next();
    if (r.range(0, 2) == 0) ic_self(0xa8) = 0;
}
// layers
static U __cdecl saffron_room(U size) {
    U &many = *arena<U>(0x13f00);
    dev_note(0xbcdfd0, size);
    return many++ ? ic_p(0x14000 + many * 0x1300 - 0x1300) : ic_p(0x14000);
}
static void __stdcall saffron_each(U *first, U size, U many, U made, U ended) { h6_note<0xddcf99>((U)(uintptr_t)first, size, many, made, ended); for (U k = 0; k < many * size / 4; k++) first[k] = dev_next(); }
static void saffron_layers(Rng &r) { strewn_args(r, 0), *arena<U>(0x13f00) = 0, ic_self(8) = aspen_or_none(r, 0x13f14), *arena<U>(0x13f10) = (U)r.range(0, 9); }
// a guard
static U __thiscall saffron_guard(U *self, U a, U b, U c) { return made_person<0x40a770>(self, a, b, c), self[0x1b0 / 4] = ic_p(0x14a00), (U)(uintptr_t)self; }
static void saffron_guards(Rng &r) {
    people_scene(r), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), ic_self(0x1c0) = ic_p(0x14900), *arena<U>(0x1490c) = aspen_or_none(r, 0x14940), rpq_table(0x14940, swift_table(1), {AUV(4, 7004147, AuAny, AuW)});
    *arena<U>(0x14a00) = (U)r.range(1, 2), *arena<U>(0x14a0c) = ic_p(0x14a20), rpv_global(0x1306194) = aspen_or_none(r, 0x14b00), *arena<U>(0x14b60) = ic_p(0x14b80), *arena<U>(0x14b64) = (U)r.range(0, 3), au_floats(r, 0x14b80, 0x14b90, 90);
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
            {0x714910, saffron_piece, given, {{0xbcdfc0, (void *)bistort_room}, known, {0x8d63a0, (void *)tormentil_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), AU(7232c0, AuAt<0x15c00>, AuW, AuW, AuW, AuW), AU(713460, AuMaybe<0x14700>, AuW), AUC(a63450, AuAt<0x14200>), AU(cd79c0, AuAny, AuW, AuW, AuW, AuOut<3>, AuOut<3>), {0x8c5360, (void *)saffron_land}, AUC(6c1da0, AuAt<0x14400>),
              AU(713080, AuUpTo<2>, AuW), AU(721fb0, PimpernelSo, AuW, AuB, AuB, AuW), AU(6bce00, PimpernelSo, AuW, AuW, AuW, AuW, AuW), AU(6c2e80, AuAny, AuW, AuW), AU(40f6e0, AuAny, AuX, AuW), AU(40f730, AuAny, AuX), AU(720e10, AuAny, AuW, AuB, AuB, AuX, AuW, AuW, AuW), AU(722190, PimpernelSo, AuW, AuB, AuB, AuW, AuW, AuW, AuW),
              AU(71e570, AuAny, AuW, AuB, AuB, AuX, AuW, AuW, AuW, AuW, AuW, AuW), AU(713900, AuAny, AuW), AU(874cf0, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x12f83f0, 0x13429a8, 0x1311650, 0x130625c, 0x1305dd8, 0x10ef718, 0x1306224, 0x1310ef8}, 200000},
            {0xa1f060, saffron_lesson, given_two, wordy_texts({{0xbcdfc0, (void *)bistort_room}, AUC(440fd0, AuAt<0x14300>), AU(440bf0, AuAny, AuW, AuW, AuW), AUC(4366e0, AuAny), AU(985050, AuAny, AuW), AU(a26da0, AuAt<0x14200>, AuW, AuW, AuW, AuW), AU(a1cda0, AuAny, AuW), AU(a1edc0, AuAny, AuW, AuW, AuW, AuW), {0xa1e8b0, (void *)saffron_area}, {0xa1b2a0, (void *)hazel_area_gone},
              AU(a1e060, AuAny, AuW, AuW), AU(a1cf10, AuAny, AuW, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW), AU(6afaf0, AuAny, AuW, AuIn<4>), AUF(4797b0, AuAny, AuW, AuB)}), {0x12f83f0, 0x10eeaac}, 20000},
            {0x8fc9d0, saffron_layers, nothing, {{0xbcdfd0, (void *)saffron_room}, {0xddcf39, (void *)h9zn_array_ended}, {0xddcf99, (void *)saffron_each}, AUC(bce010, AuAny, AuW), {0x475180, (void *)rpj_chance}}, {}, 1000},
            {0x40aa60, saffron_guards, answers, {{0x40a770, (void *)saffron_guard}, AU(71b370, AuMaybe<0x12100>, AuW, AuIn<3>, AuW), AUC(708520, AuAt<0x14b00>), MADE_STUBS}, {0x1311650, 0x130625c, 0x1106c54, 0x13070cc, 0x1306530, 0x1306504, 0x1306508, 0x1306af8, 0x1306194}, 50000},
        });
    }
#endif
