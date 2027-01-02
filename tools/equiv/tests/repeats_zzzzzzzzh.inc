// Pieces of land sewn together, a chain bent, how high the land goes, faces in order (forever/src/rewrite/repeats_zzzzzzzzh.cpp).
#if EQUIV_PART == 1
// pieces of land
static U __thiscall fumitory_edge(U edge, U side) { return h6_note<0x908470>(edge, side), ic_p(0x10000 + dev_next() % 16 * 0x90); }
template <U AT> static U __thiscall fumitory_land(U land, U *to) { const U many = *(const U *)(uintptr_t)land; h6_note<AT>(land, (U)(uintptr_t)to); for (U k = 0; k < many * many * 9; k++) to[k] = dev_next(); return (U)(uintptr_t)(to + many * many * 9); }
static void fumitory_pieces(Rng &r) {
    strewn_args(r, 3), rpv_global(0x13d0db8) = ic_p(0x14c80), rpq_table(0x14c80, swift_table(0), {AUV(0x44, 7004188, AuAny, AuW, AuW)}), ic_self(0x1c) = (U)r.range(0, 3) == 3 ? r.next() : (U)r.range(0, 2), ic_self(0x48) = ic_p(0x14000);
    const U many = (U)r.range(0, 4);
    *arena<U>(0x60) = many;
    for (U k = 0; k < 8; k++) *arena<U>(0x1420c + k * 0x10) = ic_p(0x14300 + k * 4), *arena<U>(0x14300 + k * 4) = (U)r.range(2, 6);
    for (U k = 0; k <= many; k++) {   // (one more than it has)
        const U kind = (U)r.range(0, 2), its = 0x14400 + k * 0x20;
        *arena<U>(0x14000 + k * 8) = kind, *arena<U>(0x14004 + k * 8) = kind ? ic_p(its) : ic_p(0x14300 + (U)r.range(0, 7) * 4);
        if (kind == 1) *arena<U>(its + 8) = (r.next() & ~0xffu) | (U)r.range(0, 1);
        for (U w = kind == 1 ? 0xc : 8; w < 0x18; w += 4) *arena<U>(its + w) = ic_p(0x14200 + (U)r.range(0, 7) * 0x10);
    }
    rpq_table(0x15000, swift_table(1), {AUV(0, 7004189, AuAny, AuW, AuW), AUV(8, 7004190, AuMaybe<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 7004191, AuAny, AuW)});
    rpq_table(0x15040, swift_table(2), {AUV(0, 7004192, AuAny, AuW, AuW), AUV(8, 7004193, AuMaybe<0x18000>, AuW, AuW, AuW, AuW), AUV(0xc, 7004194, AuAny, AuW)});
    rpq_table(0x15080, swift_table(3), {AUV(4, 7004195, AuAny, AuW)});
    for (U at : {0x15004u, 0x15044u, 0x15084u}) *arena<uint16_t>(at) = (uint16_t)r.range(1, 9);
}
// a chain
static void fumitory_chain(Rng &r) {
    strewn_args(r, 5), *arena<U>(0x60) = ic_p(0x14000), *arena<U>(0x64) = ic_p(0x15000), *arena<U>(0x68) = ic_p(0x14040), *arena<U>(0x6c) = ic_p(0x14080), *arena<U>(0x70) = ic_p(0x140c0);
    *arena<U>(0x14044) = (U)r.range(1, 4), *arena<U>(0x14048) = (U)r.range(0, 3), *arena<float>(0x1404c) = r.real(0, r.range(0, 1) ? 1 : 9);
    au_floats(r, 0x14080, 0x1408c, 5), au_floats(r, 0x140c0, 0x140cc, 5), au_floats(r, 0x15000, 0x15400, 2);
    if (r.range(0, 9) == 0) for (U k = 0; k < 3; k++) *arena<U>(0x140c0 + k * 4) = *arena<U>(0x15080 + (*arena<U>(0x14044) - 1) * 0xb0 + k * 4);
}
// how high the land goes
static void fumitory_heights(Rng &r) {
    strewn_args(r, 4);
    const U across = (U)r.range(2, 9), along = (U)r.range(2, 9);   // (regions smaller than the game's: each says itself what is in it)
    apt_set(IC_SELF + 4, (uint8_t)across), apt_set(IC_SELF + 5, (uint8_t)along), ic_self(0x24) = ic_p(0x15000), ic_self(0x40) = ic_p(0x14000), ic_self(0x60) = ic_p(0x14300), ic_self(0x64) = ic_p(0x14340);
    const U wide = (U)r.range(1, 3), deep = (U)r.range(1, 3);
    apt_set(IC_SELF + 0x3c, (uint8_t)wide), apt_set(IC_SELF + 0x3d, (uint8_t)deep);
    au_floats(r, 0x15000, 0x15000 + 81 * 0x18, 9), au_floats(r, 0x14300, 0x14380, 9);
    for (U k = 0; k < 9; k++) {
        const U left = (U)r.range(0, (int)across - 1), front = (U)r.range(0, (int)along - 1), its = 0x14000 + k * 0x34;
        const U ends[] = {left, front, (U)r.range((int)left, (int)across - 1), (U)r.range((int)front, (int)along - 1)};
        for (U e = 0; e < 4; e++) apt_set(its + e, (uint8_t)ends[e]);
        *arena<float>(its + 4) = r.real(-9, 0), *arena<float>(its + 8) = r.real(0, 9);
    }
    const U a = (U)r.range(0, (int)wide - 1), b = (U)r.range(0, (int)deep - 1);
    const U parts[] = {a, b, (U)r.range((int)a, (int)wide - 1), (U)r.range((int)b - (r.range(0, 9) == 0 && b), (int)deep - 1)};
    for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = (r.next() & ~0xffu) | (parts[k] * 32 + (U)r.range(0, 31));
}
// faces in order
static U __fastcall fumitory_order(U many, U *faces, const U *points, const U *axis) {
    dev_note(0xcdf690, many), h6_note<0xcdf690>((U)(uintptr_t)faces, (U)(uintptr_t)points, axis[0], axis[1]), dev_note(0xcdf691, axis[2]);
    for (U k = 0; k < many * 8; k++) if (k % 8 != 3) dev_note(0xcdf692, faces[k]);
    if (many > 1) for (U k = 0, a = dev_next() % many * 8, b = dev_next() % many * 8; k < 8; k++) { const U its = faces[a + k]; faces[a + k] = faces[b + k], faces[b + k] = its; }
    return dev_next();
}
static void fumitory_faces(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x34) = 0x16000;
    const U points = (U)r.range(1, 9), numbers = (U)r.range(0, 5) * 3 + (U)r.range(0, 2);
    ic_self(0x18) = points, ic_self(0x1c) = numbers, ic_self(0x20) = ic_p(0x14000), ic_self(0x24) = ic_p(0x14400), au_floats(r, 0x14000, 0x14000 + 9 * 0x24, 9);
    for (U k = 0; k < 18; k++) *arena<U>(0x14400 + k * 4) = (U)r.range(0, (int)points - 1);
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
            {0x902b80, fumitory_pieces, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, {all_there, {0xbec340, (void *)alkanet_corners}, AUF(bffb60, AuAt<0x15040>, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}, {0x908470, (void *)fumitory_edge}, {0x908940, (void *)&fumitory_land<0x908940>}, {0x9084e0, (void *)&fumitory_land<0x9084e0>}, AU(9026f0, AuAny, AuW, AuW)}, {0x13d0db8}, 60000},
            {0xc248e0, fumitory_chain, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]), 0u; }, {{0xbfb0b0, (void *)chain_way}, {0xbfb1c0, (void *)thrown_round}}, {}, 60000},
            {0x8bea40, fumitory_heights, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {}, {}, 60000},
            {0xcdf840, fumitory_faces, nothing, {{0xbcdfd0, (void *)campanula_room}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xcdf690, (void *)fumitory_order}}, {}, 60000},
        });
    }
#endif
