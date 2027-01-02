// The land round the park, and the land's pieces filled in for the card (forever/src/rewrite/repeats_zzzzzzzzu.cpp).
#if EQUIV_PART == 1
enum : U { MILFOIL_WAYS = 0x15000, MILFOIL_FACES = 0x16000, MILFOIL_RINGS = 0x14100, MILFOIL_CORNERS = 0x14400, MILFOIL_PIECES = 0x14600, MILFOIL_STALE = 0x14800, MILFOIL_SQUARES = 0x14900 };
static U __thiscall milfoil_ways(U *land, float *to, U column, U row) {
    dev_note(7004257, h6_at(land)), dev_note(7004257, column & 0xff), dev_note(7004257, row & 0xff);
    for (U i = 0; i < 4; i++) for (U k = 0; k < 3; k++) to[i * 4 + k] = rpx_float();
    return dev_next();
}
static void milfoil_rings(Rng &r) {
    rc_noise(r, 0x14000, 0x14100), rc_noise(r, MILFOIL_WAYS, 0x19000);
    const U count = (U)r.range(1, 3), wide = (U)r.range(1, 3), deep = (U)r.range(1, 3);
    ic_self(0) = ic_p(0x14000), ic_self(4) = count, ic_self(8) = ic_p(MILFOIL_RINGS), ic_self(0x1c) = ic_p(MILFOIL_WAYS);
    rpq_table(0x14000, swift_table(0), {{0x30, (void *)milfoil_ways}}), *arena<uint8_t>(0x14004) = (uint8_t)wide, *arena<uint8_t>(0x14005) = (uint8_t)deep;
    U next = (wide + deep) * 4;   // (two for each of the land's squares at its edge, then the rings')
    for (U i = 0; i < 3; i++) {
        U *const ring = arena<U>(MILFOIL_RINGS + i * 0x30);
        ring[0] = (U)r.range(0, 2), ring[1] = (U)r.range(0, 2), ring[2] = (U)r.range(1, 3), ring[3] = (U)r.range(1, 3), ring[6] = ic_p(MILFOIL_WAYS + next * 0x10), ring[8] = ic_p(MILFOIL_CORNERS + i * 0xa0);
        next += (ring[2] + ring[3]) * 2;
        arena<U>(0x60)[i] = ic_p(MILFOIL_FACES + i * 0x400), arena<U>(0x70)[i] = ic_p(MILFOIL_FACES + 0xc00 + i * 0x400);
    }
    for (U i = 0; i < 0x100; i++) *arena<uint16_t>(MILFOIL_CORNERS + i * 2) = (uint16_t)r.range(0, (int)next - 1);
    au_floats(r, MILFOIL_FACES, MILFOIL_FACES + 0x1800, 1);
    if (r.range(0, 3) == 0) for (U at = MILFOIL_FACES; at < MILFOIL_FACES + 0x1800; at += 4) *arena<float>(at) = (float)r.range(-1, 1);   // (so that some come to nothing)
}
static U __thiscall milfoil_slope(U self, float *to, U column, U row, U corner, U across) {
    h6_note<0x8c4ac0>(self, column, row, corner, across);
    for (U k = 0; k < 3; k++) to[k] = rpx_float();
    if (to[0] == 0) to[0] = 1;
    return dev_next();
}
struct MilfoilRoom { typedef U T; static U out(U) { return dev_next() % 8 ? ic_p(MILFOIL_WAYS) : 0; } };
static void milfoil_land(Rng &r) {
    rc_noise(r, 0x14000, 0x19000), rpv_global(0x10edae8) = r.range(0, 15) ? 0 : r.next();
    const U wide = (U)r.range(1, 9), deep = (U)r.range(1, 9);
    rpq_table(IC_SELF, swift_table(0), {{0x30, (void *)milfoil_ways}}), ic_self(4) = wide | deep << 8 | r.next() << 16;
    for (U at : {0xcu, 0x10u}) *(float *)&ic_self(at) = r.real(-90, 90);
    for (U at : {0x14u, 0x18u}) *(float *)&ic_self(at) = r.real(1, 5);
    const U count = (U)r.range(r.range(0, 5) ? 1 : -1, 5), pieces = 4;
    ic_self(0x24) = ic_p(MILFOIL_SQUARES), ic_self(0x3c) = (r.next() & ~0xffu) | 2, ic_self(0x40) = ic_p(MILFOIL_PIECES), ic_self(0x74) = ic_p(MILFOIL_STALE), ic_self(0x78) = ic_p(MILFOIL_STALE + 0x40), ic_self(0x7c) = count, apt_set(IC_SELF + 0x84, (uint8_t)(r.range(0, 1) ? 0 : r.range(1, 255))), apt_set(IC_SELF + 0xe4, (uint8_t)r.range(0, 1));
    for (U i = 0; i < 6; i++) *arena<U>(MILFOIL_STALE + i * 4) = (U)r.range(0, (int)pieces - 1) | (U)r.range(0, 1) << 28;
    for (U i = 0; i < pieces; i++) {
        uint8_t *const piece = arena<uint8_t>(MILFOIL_PIECES + i * 0x34);
        piece[0] = (uint8_t)r.range(0, (int)wide - 1), piece[1] = (uint8_t)r.range(0, (int)deep - 1);
        piece[2] = (uint8_t)std::min<U>(piece[0] + (U)r.range(0, 3), wide - 1), piece[3] = (uint8_t)std::min<U>(piece[1] + (U)r.range(0, 3), deep - 1);
        U *const w = (U *)piece;
        w[6] = ic_p(0x14700), w[7] = ic_p(0x14720), w[9] = ic_p(0x18000), w[10] = ic_p(0x18400);
    }
    for (U k = 0; k < 2; k++) rpq_table(0x14700 + k * 0x20, swift_table(1), {AUV(0x10, 7004258, AuAt<0x14740>, AuW, AuW)});
    rpq_table(0x14740, swift_table(2), {AUV(8, 7004259, MilfoilRoom, AuW, AuW, AuW, AuW), AUV(0xc, 7004260, AuAny, AuW)});
    for (U i = 0; i < 81; i++) for (U k = 0; k < 4; k++) *arena<float>(MILFOIL_SQUARES + i * 0x18 + k * 4) = r.real(-9, 9);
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
            {0x8f28b0, milfoil_rings, [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, ic_p(0x60), ic_p(0x70)), 0u; }, {}, {}, 60000},
            {0x8c8100, milfoil_land, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; }, {{0x8c4ac0, (void *)milfoil_slope}, AUC(440fd0, AuAt<0x14780>)}, {0x10edae8}, 60000},
        });
    }
#endif
