// A puddle made finer or coarser, and the park's water shown (forever/src/rewrite/repeats_zzzzzzzzy.cpp).
#if EQUIV_PART == 1
static U __thiscall tormentil_taken(U pool, U count) { return h6_note<0x909c10>(pool, count), *arena<U>(0x2c) += 0x800, ic_p(*arena<U>(0x2c) - 0x800); }
static void tormentil_puddle(Rng &r) {
    strewn_args(r, 9), rc_noise(r, 0x8000, 0xb000), *arena<U>(0x2c) = 0x8000;
    U *const a = arena<U>(0x60);
    const U many = r.range(0, 3) ? (U)r.range(1, 8) : (U)r.range(1, 3);
    ic_self(0) = (U)r.range(-1, 9), ic_self(4) = ic_self(0) + 1;
    a[0] = many, au_floats(r, 0x64, 0x74, 50), *arena<float>(0x78) = r.real(0, 3), *arena<float>(0x7c) = r.real(0.01f, 2), a[8] = r.range(0, 4) ? ic_p(0x14000) : 0;
    const U by = (U)r.range(1, 3), was = r.range(0, 1) ? (many / by ? many / by : 1) : many * (by + 2 * (U)(many < 3));
    *arena<U>(0x14000) = was, *arena<U>(0x14004) = was + 1, *arena<float>(0x14030) = r.real(1, 9), *arena<float>(0x14034) = r.real(1, 9);
    for (U k = 0; k < 5; k++) *arena<U>(0x14040 + k * 4) = ic_p(0x15000 + k * 0x800), au_floats(r, 0x15000 + k * 0x800, 0x15800 + k * 0x800, 4);
}
static U __thiscall tormentil_sees(U self, const U *from, const U *to, const U *step, float *first, float *last) {
    h6_note<7004263>(self, *(U *)first, *(U *)last);
    for (U k = 0; k < 3; k++) dev_note(7004263, from[k]), dev_note(7004263, to[k]), dev_note(7004263, step[k]);
    return *first = (float)(dev_next() % 7) / 4, *last = (float)(dev_next() % 9 + 7) / 4, dev_next();
}
static U __thiscall tormentil_shows(U *self, U many, U points, U numbers) { h6_note<0x902b80>((U)(uintptr_t)self, many, points, numbers); for (U k = 0; k < many * 2; k++) dev_note(0x902b80, ((U *)(uintptr_t)self[0x12])[k]); if (dev_next() % 3 == 0) self[0x10] = dev_next() % 2 + 3, self[0x11] = dev_next() % 3 + 0x7c; return dev_next(); }
static U __fastcall tormentil_splash(U *self) { dev_note(0x8fd690, self[0x21]); if (dev_next() % 2) self[0x29] = dev_next() % 9; return dev_next(); }
static void tormentil_waters(Rng &r) {
    enum : U { POOLS = 0x14000, LISTS = 0x14400, TILES = 0x15000, SURFACES = 0x16000, SEAMS = 0x17000, KNOTS = 0x17200, SPRITES = 0x17400, CORNERS = 0x17500 };
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, betony_grid(r, 3);
    const U pools = (U)r.range(-1, 2);
    ic_self(0) = ic_p(POOLS), ic_self(4) = pools, apt_byte(r, IC_SELF + 0x10, 1), ic_self(0x14) = aspen_or_none(r, 0x17600), apt_byte(r, IC_SELF + 0x18, 1), apt_byte(r, IC_SELF + 0x19, 1), *arena<float>(0x17604) = r.real(-9, 9);
    ic_self(0x40) = (U)r.range(3, 4), ic_self(0x44) = (U)r.range(0x7c, 0x7f), ic_self(0x48) = aspen_or_none(r, 0x17700), ic_self(0x4c) = ic_self(0x48) ? (U)r.range(0, 200) : 0, ic_self(0x50) = ic_p(CORNERS), ic_self(0x58) = (U)r.range(0, 4);
    if (ic_self(0x48)) ic_self(0x4c) &= ~0u >> 1;
    apt_byte(r, IC_SELF + 0x7c, 1), ic_self(0x84) = (U)r.range(3, 9), ic_self(0xa4) = r.range(0, 1) ? ~0u : r.next();
    const bool is_large = r.range(0, 3) == 0;
    for (U i = 0; i < 2; i++) {
        U *const pool = arena<U>(POOLS + 0x100 + i * 0x80), rows = LISTS + i * 0x80, columns = rows + 0x40, tiles = TILES + i * 0x400, wide = (U)r.range(1, 4);
        arena<U>(POOLS)[i] = ic_p(POOLS + 0x100 + i * 0x80), *(float *)&pool[1] = r.real(-9, 9), pool[4] = ic_p(rows), pool[5] = ic_p(columns), pool[8] = ic_p(SPRITES), pool[9] = (U)r.range(-1, 3), pool[13] = (U)r.range(0, 20), pool[16] = (U)r.range(0, 20);
        U many = 0;
        bool is[16];
        for (U k = 0; k < 16; k++) is[k] = k % 4 < wide && r.range(0, 3) != 0;
        is[0] = true;
        for (U k = 0; k < 16; k++) {
            U *const tile = arena<U>(tiles + k * 0x40);
            tile[0] = k % 4, tile[1] = k / 4, tile[3] = ic_p(SURFACES + i * 0x800 + k * 0x60), *arena<U>(SURFACES + i * 0x800 + k * 0x60) = is_large ? (U)r.range(100, 220) : (U)r.range(2, 9);
            apt_byte(r, SURFACES + i * 0x800 + k * 0x60 + 0x54, 1);
            for (U s = 0; s < 4; s++) tile[4 + s] = r.range(0, 2) ? ic_p(SEAMS + (U)r.range(0, 7) * 0x20) : 0, tile[8 + s] = r.range(0, 3) ? ic_p(KNOTS + (U)r.range(0, 7) * 0x20) : 0;
            if (is[k]) arena<U>(rows)[many++] = ic_p(tiles + k * 0x40);
        }
        pool[6] = many, many = 0;
        for (U k = 0; k < 16; k++) if (is[k / 4 + k % 4 * 4]) arena<U>(columns)[many++] = ic_p(tiles + (k / 4 + k % 4 * 4) * 0x40);
    }
    const auto some = [&] { return ic_p(TILES + (U)r.range(0, 15) * 0x40); };
    for (U k = 0; k < 8; k++) {
        U *const seam = arena<U>(SEAMS + k * 0x20), *const knot = arena<U>(KNOTS + k * 0x20);
        seam[3] = some(), seam[4] = some(), knot[6] = (U)r.range(-1, 6);
        for (U s = 0; s < 4; s++) knot[2 + s] = some();
    }
    rpv_global(0x13d3184) = (U)r.range(1, 5), *(uint8_t *)(uintptr_t)0x1106dc2 = (uint8_t)r.range(0, 1), rpv_global(0x1400304) = r.next(), rpv_global(0x133a380) = r.next(), rpv_global(0x13d0db8) = ic_p(0x17a00), rpv_global(0x1400160) = ic_p(0x17b00), *arena<void *>(0x17b20) = (void *)tormentil_sees;
    for (U at : {0x14002a0u, 0x14002a8u}) *(float *)(uintptr_t)at = r.range(0, 9) ? r.real(-1, 1) : 0;
    rpq_table(0x17a00, swift_table(0), {AUV(0xa4, 7004264, AuAny, AuW, AuW, AuW)});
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
            {0x90a290, tormentil_puddle, [](void *fn) { const U *const a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]), 0u; }, {AU(909dc0, AuAny, AuW, AuW, AuW), AU(90a0d0, AuAny, AuW, AuW, AuW), {0x909c10, (void *)tormentil_taken}, AU(909f10, AuAny, AuW, AuW), AU(9060f0, AuFloat, AuW, AuW, AuW, AuW), AU(9061c0, AuFloat, AuW, AuW, AuW, AuW)}, {}, 100000},
            {0x904170, tormentil_waters, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; }, {AUC(481560, AuAny), AU(481620, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW), {0x8fd690, (void *)tormentil_splash}, AU(94de60, AuAny, AuW, AuW, AuIn<3>, AuIn<3>, AuW), AU(94de10, AuAny, AuW, AuW, AuIn<3>, AuIn<3>), AU(94ef60, AuAny, AuW, AuW), AU(cd69c0, AuAny, AuW), AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(9026f0, AuAny, AuW, AuW), AU(8fd290, AuAny, AuW, AuW, AuW, AuW), AU(9095b0, AuAny, AuW), AU(908c00, AuAny, AuW), {0x902b80, (void *)tormentil_shows}, AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)spurge_aligned}}, {0x13d3184, 0x1106dc2, 0x1400304, 0x133a380, 0x13d0db8, 0x1400160, 0x14002a0, 0x14002a8}, 60000},
        });
    }
#endif
