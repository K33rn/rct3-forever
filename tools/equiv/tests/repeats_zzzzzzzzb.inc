// The light at a time, a tumbling car, how finely a thing is drawn, a runabout (forever/src/rewrite/repeats_zzzzzzzzb.cpp).
#if EQUIV_PART == 1
// the light
static void bedstraw_light(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14000), au_floats(r, 0x14000, 0x140f0, 90), *arena<float>(0x14004) = (float)r.range(0, 24);
    au_floats(r, IC_SELF + 0x660, IC_SELF + 0x6d8, 9), *arena<float>(IC_SELF + 0x660) = (float)r.range(0, 24), *arena<float>(IC_SELF + 0x664) = (float)r.range(0, 24);
    ic_self(0x678) = ic_p(0x14200), ic_self(0x680) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<U>(0x14200 + k * 4) = ic_p(0x14300 + k * 0x10), rpq_table(0x14300 + k * 0x10, swift_table(k), {AUV(4, 7004147, AuAny, AuW, AuW)});
    rpv_global(0x1341930) = aspen_or_none(r, 0x14400), au_floats(r, 0x144a8, 0x144d8, 90), *arena<float>(0x144f0) = r.real(0, 1), rpv_global(0x10ed780) = (U)r.range(1, 3);
    rpv_global(0x12f018c) = aspen_or_none(r, 0x14500), apt_set(0x14511, (uint8_t)r.range(0, 1));
}
// a car
static const float *__thiscall bedstraw_pose(U self, U room, U when) {
    h6_note<0x7004148>(self, when), dev_note(0x7004148, au_on_stack(room));
    float *const pose = arena<float>(0x15800);
    for (U k = 0; k < 16; k++) pose[k] = rpx_float() / 10;
    return pose;
}
static U __fastcall bedstraw_is_off(U self) { return dev_note(0x4b51e0, self), (dev_next() & ~0xffu) | (dev_next() % 8 != 0); }
static void bedstraw_car(Rng &r) {
    strewn_args(r, 1), ic_self(0x64) = ic_p(0x14000), ic_self(0x5c) = (U)r.range(0, 3), ic_self(0x6c) = (U)r.range(0, 3), ic_self(0x234) = (U)r.range(0, 2);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 0x14) = ic_p(0x14100 + k * 0x20), *arena<U>(0x1400c + k * 0x14) = ic_p(0x14200 + k * 0x10), rpq_table(0x14108 + k * 0x20, swift_table(0), {{8, (void *)bedstraw_pose}});
    apt_set(IC_SELF + 0x24, (uint8_t)r.range(0, 1)), apt_set(IC_SELF + 0x223, (uint8_t)r.range(0, 1)), *arena<float>(IC_SELF + 0x28) = r.range(0, 4) ? r.real(-3, 3) : 0, *arena<float>(IC_SELF + 0x2c) = r.real(-3, 3), *arena<float>(IC_SELF + 0x30) = r.range(0, 2) ? r.real(0, 4) : (float)-r.range(0, 1);
}
// how finely
static void __thiscall bedstraw_sides(U self, float *least, float *most, U *sides) {
    dev_note(0x863140, self), dev_note(0x863140, sides[0]), dev_note(0x863140, sides[1]), rpy_put(least), rpy_put(most);
    const U many = dev_next() % 5;
    for (U k = 0; k < many * 4; k++) *arena<float>(0x14800 + k * 4) = rpx_float() / 100;
    sides[0] = many ? ic_p(0x14800) : 0, sides[1] = many;
}
static U __thiscall bedstraw_seen(U camera, float *dot, const U *place, const U *size) {
    dev_note(0xcd7dc0, camera);
    for (U k = 0; k < 3; k++) dev_note(0xcd7dc0, place[k]);
    dev_note(0xcd7dc0, size[0]), dev_note(0xcd7dc0, size[1]), dot[0] = rpx_float(), dot[1] = rpx_float();
    return (dev_next() & ~0xffu) | (dev_next() % 30 == 0);
}
static U __thiscall bedstraw_theme(U themes, U what) { return h6_note<0x45e4f0>(themes, what), dev_next() % 7 - 1; }
static void bedstraw_drawn(Rng &r) {
    strewn_args(r, 0), au_floats(r, IC_SELF + 0x60, IC_SELF + 0xa0, 9), rpv_global(0x12f83f0) = ic_p(0x14100), au_floats(r, 0x1417c, 0x1418c, 900), rpv_global(0x1106e38) = ic_p(0x14000), *arena<U>(0x14014) = ic_p(0x14040), *arena<U>(0x14018) = (U)r.range(0, 5);
    rpv_global(0x13429a8) = aspen_or_none(r, 0x14400), *arena<U>(0x14448) = aspen_or_none(r, 0x15000), au_floats(r, 0x14740, 0x1474c, 1), au_floats(r, 0x15140, 0x1514c, 1);
}
// a runabout
static U __thiscall bedstraw_body(U body, float *pose) {
    dev_note(0xa6d7b0, body);
    for (U k = 0; k < 16; k++) pose[k] = rpx_float() / 9;
    return dev_next();
}
static void bedstraw_runabout(Rng &r) {
    strewn_args(r, 1), comfrey_loud(r), *arena<U>(0x60) = ic_p(0x14000), *arena<float>(0x1400c) = r.real(0, 1) * (r.range(0, 1) ? 1.0f : 0.1f), ic_self(0x48) = ic_p(0x14100), ic_self(0xdc) = ic_p(0x14600), ic_self(0xf0) = r.range(0, 1) ? ~0u : (U)r.range(0, 9);
    *arena<U>(0x1410c) = ic_p(0x14120), *arena<U>(0x14110) = (U)r.range(1, 6);
    for (U k = 0; k < 6; k++) *arena<U>(0x14120 + k * 4) = ic_p(0x14200 + k * 0x20), au_floats(r, 0x14210 + k * 0x20, 0x1421c + k * 0x20, 90);
    ic_self(0x5c) = (U)r.range(0, 4), *arena<float>(IC_SELF + 0x84) = r.range(0, 1) ? r.real(-3, 3) : r.range(0, 1) ? 0.01f : -0.005f, au_floats(r, IC_SELF + 0xcc, IC_SELF + 0xd8, 9);
    *arena<float>(IC_SELF + 0x100) = r.real(0, 1), *arena<float>(IC_SELF + 0x104) = r.real(0, 1);
    for (U k = 0; k < 3; k++) {
        const U sound = 0x14700 + k * 0x80;
        ic_self(0xf4 + k * 4) = ic_p(sound), *arena<U>(sound + 0xc) = ic_p(0x14900 + k * 0x80), *arena<U>(sound + 0x18) = (U)r.range(0, 3), *arena<float>(sound + 0x28) = r.real(0, 2), *arena<float>(sound + 0x34) = r.real(0, 9);
    }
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
            {0x426f40, bedstraw_light, given, {AU(426950, AuFloat, AuW, AuW, AuW), AUC(9ead70, AuAt<0x14400>), AU(426560, AuAt<0x14600>, AuW, AuX, AuW), AU(4266a0, AuAt<0x14610>, AuW, AuX, AuW), AUC(425920, AuAny), AU(9fbd30, AuAny, AuW, AuOut<4>, AuIn<4>)}, {0x1341930, 0x10ed780, 0x12f018c}, 20000},
            {0x4b5350, bedstraw_car, given, {{0x4b51e0, (void *)bedstraw_is_off}, along, {0xbedd30, (void *)&dawn_turned<0xbedd30>}, {0xbfb1c0, (void *)thrown_round}, AUC(40a090, AuAt<0x14b00>), AU(8f6760, AuFloat, AuW, AuW, AuW, AuW)}, {}, 60000},
            {0x864da0, bedstraw_drawn, nothing, {{0x863140, (void *)bedstraw_sides}, AUC(a63450, AuAt<0x14400>), {0xcd7dc0, (void *)bedstraw_seen}, {0x45e4f0, (void *)bedstraw_theme}, AU(45e510, AuAny, AuW, AuB, AuW, AuW, AuIn<2>), AUC(bce010, AuAny, AuW)}, {0x12f83f0, 0x1106e38, 0x13429a8}, 10000},
            {0xa673d0, bedstraw_runabout, given, {{0xa6d7b0, (void *)bedstraw_body}, AU(869400, AuAny, AuW, AuIn<16>), AUC(8ea330, AuAt<0x14c00>), {0x403f30, (void *)&loose_key}, {0xbd1880, (void *)&loose_key_gone}, AU(8ea090, AuMaybe<0x14d00>, AuW, AuW), AU(8eb0f0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW, AuW, AuW, AuW), AU(8e83b0, AuAny, AuW, AuW, AuW),
              AU(8e8140, AuAny, AuW, AuW, AuIn<3>, AuIn<3>), {0x864620, (void *)rpy_box}, AU(48ca20, AuAny, AuW, AuIn<4>, AuIn<4>), AU(868000, AuAny, AuW, AuW)}, {COMFREY_LOUD}, 30000},
        });
    }
#endif
