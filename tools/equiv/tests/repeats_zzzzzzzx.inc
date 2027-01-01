// Groups of models in view, the view of an area, a shadow's shape (forever/src/rewrite/repeats_zzzzzzzx.cpp).
#if EQUIV_PART == 1
// what is in view
static float spurrey_between(float least, float most) { return least + (most - least) * (float)(dev_next() % 1025) / 1024; }
static U __thiscall spurrey_sight(float *to, U place, U camera, U how) {
    h6_note<0x9cd960>(place, camera, how);
    for (U k = 0; k < 3; k++) to[k] = spurrey_between(-900, 900);
    to[4] = spurrey_between(0, 0.9f);
    for (U p = 0; p < 6; p++) {
        for (U k = 0; k < 3; k++) to[8 + p * 4 + k] = dev_next() % 7 ? spurrey_between(-1, 1) : 0;
        to[8 + p * 4 + 3] = spurrey_between(-3000, 300);
    }
    return dev_next();
}
static U __fastcall spurrey_trail(U its) {
    dev_note(0x9cdba0, its);
    if (dev_next() % 3 == 0) *(uint8_t *)(uintptr_t)(its + 1) = 1;
    return *(U *)(uintptr_t)(its + 0x38) += dev_next() % 2, dev_next();
}
static void spurrey_groups(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 3), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[1] = aspen_or_none(r, 0x14700), arena<U>(0x60)[2] = aspen_or_none(r, 0x14800);
    rpv_global(0x13d0db8) = ic_p(0x14780), rpq_table(0x14780, swift_table(1), {AUV(0xb8, 7004128, AuAny, AuW, AuW, AuIn<16>)});
    ic_self(0x7c) = ic_p(0x14000), ic_self(0x88) = ic_p(0x14040), ic_self(0x90) = ic_p(0x14080), ic_self(0xa8) = ic_p(0x140c0), ic_self(0x84) = (U)r.range(-1, 6), ic_self(0xb8) = (U)r.range(-1, 3);
    for (U k = 0; k < 6; k++) {
        const U its = 0x15000 + k * 0x200;
        *arena<U>(0x14000 + k * 4) = ic_p(its), *arena<U>(0x14040 + k * 4) = (U)r.range(0, 5), *arena<U>(0x140c0 + k * 4) = ic_p(0x14600 + k * 0x10);
        for (U n = 0; n < 3; n++) {
            const float middle = r.real(-900, 900), half = r.real(0, 90);
            *arena<float>(its + 0xe0 + n * 4) = middle + half, *arena<float>(its + 0xf0 + n * 4) = middle - half, *arena<float>(its + 0x100 + n * 4) = middle;
        }
        *arena<U>(its + 0x9c) = (U)(r.range(0, 7) ? r.range(1, 99) : r.range(-1, 0)), *arena<float>(its + 0x110) = r.range(0, 3) ? r.real(0, 9) : r.real(0, 30), au_floats(r, its + 0x130, its + 0x138, 40);
        *arena<U>(its + 0x1b0) = r.range(0, 4) ? ic_p(0x14500 + (U)r.range(0, 2) * 0x10) : 0, *arena<U>(0x14508 + k * 0x10) = k;
    }
    *arena<U>(0x14500 + 0x18) = (U)r.range(0, 2);
    for (U l = 0; l < 20; l++) {
        const U list = self + 0xc0 + l * 0x10, all = 0x16000 + l * 0xc0, many = (U)(r.range(0, 1) ? 0 : r.range(-1, 3));
        *arena<U>(list) = ic_p(all), *arena<U>(list + 4) = ic_p(0x14200 + l * 0x20), *arena<U>(list + 8) = (U)r.range(0, 3), *arena<U>(list + 0xc) = many;
        for (U k = 0; k < 3; k++) apt_set(all + k * 0x40, (uint8_t)(r.range(0, 3) != 0)), apt_set(all + k * 0x40 + 1, (uint8_t)(r.range(0, 2) == 0)), *arena<U>(all + k * 0x40 + 4) = (U)r.range(0, 9), *arena<U>(all + k * 0x40 + 0x38) = (U)r.range(-1, 9);
    }
    au_floats(r, 0x14800 + 0x120, 0x14800 + 0x170, 1);
}
// an area
static void spurrey_area(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14000), au_floats(r, 0x14000, 0x14010, 1), rpv_global(0x13d0db8) = ic_p(0x14780);
    rpq_table(0x14780, swift_table(1), {AUV(0xb8, 7004129, AuAny, AuW, AuW, AuIn<16>), AUV(0xcc, 700412a, AuAt<0x14700>, AuW), AUV(0xc4, 700412b, AuAny, AuW, AuIn<6>)}), rpq_table(0x14700, swift_table(2), {AUV(4, 700412c, AuUpTo<900>, AuW), AUV(8, 700412d, AuUpTo<900>, AuW)});
    *arena<U>(0x1582c) = r.next(), *arena<U>(0x15854) = ic_p(0x15900), apt_set(0x15904, (uint8_t)r.range(1, 90)), apt_set(0x15905, (uint8_t)r.range(1, 90));
    *arena<float>(0x1590c) = r.real(-90, 9), *arena<float>(0x15910) = r.real(-90, 9), *arena<float>(0x15914) = r.real(1, 5), *arena<float>(0x15918) = r.real(1, 5);
    for (U at = 0; at < 16; at += 4) *arena<float>(0x14000 + at) = r.real(-120, 300);
}
// a shadow
static U __thiscall spurrey_corners(U self, float *to, U grid) {
    h6_note<0x700412e>(self, grid);
    const bool is_flat = dev_next() % 8 == 0;
    for (U k = 0; k < 16; k++) to[k] = is_flat ? 2.0f : (float)(dev_next() % 9) * 0.37f;
    return dev_next();
}
static U __thiscall spurrey_up(U self, U x, U z, float *to) { h6_note<0x8bc4a0>(self, x, z); for (U k = 0; k < 3; k++) to[k] = dev_next() % 5 ? spurrey_between(-1, 1) : 0; return dev_next(); }
static U __thiscall spurrey_sides(U its, const U *corner, U farthest, U planes, float *off) {
    h6_note<0x8e6e10>(its, farthest, planes);
    for (U k = 0; k < 12; k++) if (k % 4 != 3) dev_note(0x8e6e10, corner[k]);
    for (U k = 0; k < 6; k++) off[k] = rpx_float();
    return dev_next();
}
static void spurrey_shadow(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x15000), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)(r.range(0, 3) != 0);
    for (U k = 1; k < 5; k++) apt_set(0x15000 + k, (uint8_t)r.range(0, 1));
    if (r.range(0, 1)) apt_set(0x15002, 1);
    *arena<float>(0x15010) = r.range(0, 1) ? r.real(0, 90) : 30000.0f, au_floats(r, 0x15020, 0x15040, 9), au_floats(r, 0x15050, 0x1507c, 9), au_floats(r, 0x15110, 0x1511c, 1), au_floats(r, 0x146e0, 0x146ec, 1);
    if (r.range(0, 7) == 0) for (U at : {0x15110u, 0x15114u, 0x15118u, 0x146e0u, 0x146e4u, 0x146e8u}) *arena<float>(at) = 0;
    rpv_global(0x130625c) = aspen_or_none(r, 0x14900), rpv_global(0x1311650) = aspen_or_none(r, 0x15800), *arena<U>(0x1582c) = r.next(), *arena<U>(0x15854) = ic_p(0x15900);
    apt_set(0x15904, (uint8_t)r.range(1, 6)), apt_set(0x15905, (uint8_t)r.range(1, 6)), *arena<float>(0x1590c) = r.real(-9, 0), *arena<float>(0x15910) = r.real(-9, 0), *arena<float>(0x1591c) = r.real(0.1f, 0.6f), *arena<float>(0x15920) = r.real(0.1f, 0.6f);
    *arena<U>(0x15924) = ic_p(0x15a00), au_floats(r, 0x15a00, 0x15d60, 9);
    rpq_table(0x14400, swift_table(1), {{0x24, (void *)spurrey_corners}, AUV(0x30, 700412f, AuUpTo<7>, AuW)}), rpv_global(0x1317e30) = (U)r.range(0, 3);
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
            {0x9d30e0, spurrey_groups, given_three, {{0x9cd960, (void *)spurrey_sight}, AU(9d0c10, AuAny, AuW), AU(cd69c0, AuAny, AuW), AU(9d1580, AuAny, AuW, AuW, AuW, AuW, AuW), AUF(c1fc30, AuAt<0x14600>, AuIn<16>, AuX), {0x9cdba0, (void *)spurrey_trail}, AU(9d0200, AuAny, AuW, AuW, AuW), AUC(6243d0, AuAt<0x14700>), AU(9e3640, AuAny, AuW)},
             {0x1341580, 0x1341584, 0x1341588, 0x134158c, 0x1341590, 0x1341594, 0x1341598, 0x134159c, 0x13415a0, 0x13415a4, 0x13415a8, 0x13415ac, 0x13415b0, 0x13415b4, 0x13415b8, 0x13415bc, 0x13415c0, 0x13415c4, 0x13415c8, 0x13415cc, 0x13415d0, 0x13415d4, 0x13415d8, 0x13415dc, 0x13415e0, 0x13415e4, 0x13415e8, 0x13415ec, 0x13415f0, 0x13415f4, 0x13415f8, 0x13415fc, 0x13d0db8}, 100000},
            {0x8e6330, spurrey_area, given, {known, AUC(40a090, AuAt<0x15800>), AU(4664e0, AuAny, AuOutW<16>, AuW, AuW, AuW, AuW), AUF(466660, AuAny, AuOutW<16>, AuIn<3>, AuIn<3>, AuIn<3>)}, {0x13d0db8}, 200000},
            {0x8eb860, spurrey_shadow, given_two, {{0xbcdfc0, (void *)bistort_room}, known, {0x8d63a0, (void *)tormentil_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), AU(7232c0, AuAt<0x14900>, AuW, AuW, AuW, AuW), AU(71b370, AuMaybe<0x14400>, AuW, AuIn<3>, AuOut<1>), {0x8bc4a0, (void *)spurrey_up}, AUC(8ea330, AuAt<0x14600>), {0x8e6e10, (void *)spurrey_sides},
              AU(8ea650, AuAny, AuW, AuIn<12>, AuW), AUC(466960, AuAny), AU(466b30, AuAny, AuW, AuW)}, {0x12dffe0, 0x12dffe4, 0x12dfff0, 0x12dfff4, 0x12dfff8, 0x12dfffc, 0x12e0000, 0x12e0004, 0x12e0008, 0x12e000c, 0x12e0010, 0x12e0014, 0x12e0018, 0x12e001c, 0x12e0020, 0x12e0024, 0x12e0028, 0x12e002c, 0x12c7fe0, 0x12c7fe4, 0x12c7fe8, 0x12c7fec, 0x12c7ff0, 0x12c7ff4, 0x1317cd0, 0x1317cd4, 0x1317cd8, 0x1317cdc, 0x1317ce0, 0x1317ce4, 0x1317ce8, 0x1317cec, 0x1317cf0, 0x1317cf4, 0x1317cf8, 0x1317cfc, 0x1317d00, 0x1317d04, 0x1317d08, 0x1317d0c, 0x1317d10, 0x1317d14, 0x1317d18, 0x1317d1c, 0x1317d20, 0x1317d24, 0x1317d28, 0x1317d2c, 0x1317d30, 0x1317d34, 0x1317d38, 0x1317d3c, 0x1317d40, 0x1317d44, 0x1317d48, 0x1317d4c, 0x1317d50, 0x1317d54, 0x1317d58, 0x1317d5c, 0x1317d60, 0x1317d64, 0x1317d68, 0x1317d6c, 0x1317d70, 0x1317d74, 0x1317d78, 0x1317d7c, 0x1317d80, 0x1317d84, 0x1317d88, 0x1317d8c, 0x1317d90, 0x1317d94, 0x1317d98, 0x1317d9c, 0x1317da0, 0x1317da4, 0x1317da8, 0x1317dac, 0x1317db0, 0x1317db4, 0x1317db8, 0x1317dbc, 0x1317dc0, 0x1317dc4, 0x1317dc8, 0x1317dcc, 0x1317dd0, 0x1317dd4, 0x1317dd8, 0x1317ddc, 0x1317de0, 0x1317de4, 0x1317de8, 0x1317dec, 0x1317df0, 0x1317df4, 0x1317df8, 0x1317dfc, 0x1317e00, 0x1317e04, 0x1317e08, 0x1317e0c, 0x1317e10, 0x1317e14, 0x1317e18, 0x1317e1c, 0x1317e20, 0x1317e24, 0x1317e28, 0x1317e2c, 0x1317e30, 0x130625c, 0x1311650}, 200000},
        });
    }
#endif
