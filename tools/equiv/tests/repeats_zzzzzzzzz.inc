// The light on the land's corners, and what falls from the sky (forever/src/rewrite/repeats_zzzzzzzzz.cpp).
#if EQUIV_PART == 1
enum : U { SKULLCAP_SQUARES = 0x11000, SKULLCAP_FACED = 0x14000, SKULLCAP_CHUNKS = 0x17800, SKULLCAP_SHAPE = 0x17900, SKULLCAP_CORNERS = 0x17a00, SKULLCAP_MEMORY = 0x17a40 };
static U __thiscall skullcap_opened(U self, int first, int many, U how) {
    h6_note<7004265>(self, first), h6_note<7004265>(many, how);
    U &next = *arena<U>(SKULLCAP_MEMORY);
    return next += (U)many * 0x1c, ic_p(next - (U)many * 0x1c);
}
static void skullcap_land(Rng &r) {
    strewn_args(r, 4), rc_noise(r, 0x8000, 0xb000);
    const bool is_long = r.range(0, 3) == 0, is_deep = r.range(0, 1);
    const int most = r.range(1, 5), other = is_long ? r.range(33, 40) : r.range(1, 6), wide = is_deep ? most : other, deep = is_deep ? other : most;
    uint8_t *const self = arena<uint8_t>(IC_SELF);
    self[4] = (uint8_t)wide, self[5] = (uint8_t)deep, self[0x3c] = (uint8_t)((wide + 31) / 32), self[0x70] = (uint8_t)(r.range(0, 1) * r.range(1, 255));
    *(float *)(self + 0x14) = r.range(0, 7) ? r.real(0.5f, 5) : 0, *(float *)(self + 0x18) = r.range(0, 7) ? r.real(0.5f, 5) : 0;
    ic_self(0x24) = ic_p(SKULLCAP_SQUARES), ic_self(0x40) = ic_p(SKULLCAP_CHUNKS), ic_self(0x5c) = ic_p(SKULLCAP_FACED);
    const int lies = r.range(0, 3);
    for (int k = 0; k < wide * deep; k++) {
        const U its = SKULLCAP_SQUARES + (U)k * 0x18;
        const float level = r.real(-5, 5);
        for (U n = 0; n < 4; n++) *arena<float>(its + n * 4) = lies ? level + (r.range(0, 2) ? r.real(-2, 2) : 0) : 1.5f;
        *arena<uint8_t>(its + 0x13) = (uint8_t)(r.range(0, 1) ? r.next() : r.range(0, 3) ? 0 : 0xff);
    }
    for (int z = 0; z * 32 < deep; z++)
        for (int x = 0; x * 32 < wide; x++) {
            uint8_t *const its = arena<uint8_t>(SKULLCAP_CHUNKS + (U)(z * self[0x3c] + x) * 0x34);
            its[0] = (uint8_t)(x * 32), its[1] = (uint8_t)(z * 32), its[2] = (uint8_t)std::min(wide - 1, x * 32 + 31), its[3] = (uint8_t)std::min(deep - 1, z * 32 + 31), *(U *)(its + 0xc) = ic_p(SKULLCAP_SHAPE);
        }
    U *const args = arena<U>(0x60);
    const int left = r.range(0, wide - 1), top = r.range(0, deep - 1), ends[4] = {left, top, r.range(left, wide - 1), r.range(top, deep - 1)};
    for (int k = 0; k < 4; k++) args[k] = (args[k] & ~0xffu) | (U)ends[k];
    *arena<U>(0x2c) = 0x8000, *arena<U>(SKULLCAP_MEMORY) = 0xb000;
    rpq_table(SKULLCAP_SHAPE, swift_table(0), {AUV(0x10, 7004266, AuAt<SKULLCAP_CORNERS>, AuW, AuW)});
    rpq_table(SKULLCAP_CORNERS, swift_table(1), {{8, (void *)skullcap_opened}, AUV(0xc, 7004267, AuAny, AuW)});
}
// what falls
enum : U { SKULLCAP_TURNED = 0x15100, SKULLCAP_LAND = 0x15200, SKULLCAP_GRID = 0x15300, SKULLCAP_HEIGHTS = 0x15400, SKULLCAP_WEATHER = 0x14e00 };
static void skullcap_falls(Rng &r, U its, float x, float y, float z) {
    float *const f = arena<float>(its);
    f[0] = x * r.real(-0.2f, 1.2f), f[1] = y * r.real(-0.2f, 1.2f), f[2] = z * r.real(-0.2f, 1.2f), f[8] = r.real(0.05f, 2), f[9] = r.real(-7, 7);
}
static void skullcap_sky(Rng &r) {
    strewn_args(r, 2), yarrow_card(r);
    rpq_table(YARROW_CARD, swift_table(0), {AUV(0x44, 7004268, AuAny, AuW, AuW), AUV(0xac, 7004269, AuAny, AuW, AuW, AuW), AUV(0xb0, 7004270, AuAny, AuW, AuW, AuW), AUV(0xb4, 7004271, AuAt<SKULLCAP_TURNED>, AuW, AuW)});
    U *const args = arena<U>(0x60);
    args[0] = (U)r.range(-0, 1), args[1] = (U)r.range(0, 1);
    if (r.range(0, 9) == 0) args[1] = (U)-1;
    au_floats(r, SKULLCAP_TURNED, SKULLCAP_TURNED + 0x40, 1);
    for (U k = 0; k < 3; k++) rpv_global(0x14002c0 + k * 4) = 0, *(float *)(uintptr_t)(0x14002c0 + k * 4) = r.real(-20, 20), *arena<float>(SKULLCAP_WEATHER + 0x1e8 + k * 4) = r.real(0, 1.2f);
    for (U k = 0; k < 4; k++) *arena<float>(SKULLCAP_WEATHER + 0xb0 + k * 4) = r.real(0, 1);
    rpv_global(0x133a380) = ic_p(SKULLCAP_WEATHER), rpv_global(0x13d0e34) = ic_p(0x14120);
    for (U k = 0; k < 3; k++) {
        const U kind = IC_SELF + 0x10 + k * 0x30;
        float *const box = arena<float>(kind);
        for (int n = 0; n < 3; n++) box[n] = r.real(1, 12);
        *arena<U>(kind + 0x18) = (U)r.range(-1, 4), *arena<U>(kind + 0x1c) = ic_p(0x14200 + k * 0xc0);
        for (U n = 0; n < 4; n++) skullcap_falls(r, 0x14200 + k * 0xc0 + n * 0x30, box[0], box[1], box[2]);
    }
    int all = 0;
    const float box = r.real(2, 15);
    for (U k = 0; k < 8; k++) {
        const U group = IC_SELF + 0xb0 + k * 0x330;
        const int count = r.range(-1, 3);
        *arena<U>(group + 0x300) = (U)count, all += count > 0 ? count : 0;
        for (U n = 0; n < 3; n++) skullcap_falls(r, group + n * 0x30, 1, 1, 1);
        *arena<float>(group + 0x310) = box * r.real(-0.2f, 1.2f), *arena<float>(group + 0x318) = box * r.real(-0.2f, 1.2f);
    }
    ic_self(0xa4) = ic_p(0x14100), ic_self(0x1a38) = ic_p(0x14110), ic_self(0x1a30) = (U)(r.range(0, 5) ? all : r.range(-1, 0)), *arena<float>(IC_SELF + 0x1a34) = box;
    *arena<uint8_t>(SKULLCAP_LAND + 0x2c) = (uint8_t)r.next(), *arena<U>(SKULLCAP_LAND + 0x54) = ic_p(SKULLCAP_GRID);
    *arena<uint8_t>(SKULLCAP_GRID + 4) = (uint8_t)r.range(3, 6), *arena<uint8_t>(SKULLCAP_GRID + 5) = (uint8_t)r.range(3, 6), *arena<U>(SKULLCAP_GRID + 0x24) = ic_p(SKULLCAP_HEIGHTS);
    for (U k = 0; k < 2; k++) *arena<float>(SKULLCAP_GRID + 0xc + k * 4) = r.real(-30, -15), *arena<float>(SKULLCAP_GRID + 0x1c + k * 4) = r.real(0.08f, 0.2f);
    for (U k = 0; k < 36; k++) au_floats(r, SKULLCAP_HEIGHTS + k * 0x18, SKULLCAP_HEIGHTS + k * 0x18 + 0x10, 5);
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
            {0x8c1990, skullcap_land, [](void *fn) { const U *const a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {{0xbcdfd0, (void *)spurge_aligned}, {0xbce010, (void *)cheat_free_aligned}}, {}, 20000},
            {0x986d40, skullcap_sky, [](void *fn) { const U *const a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, {AUC(40a090, AuAt<SKULLCAP_LAND>), known, AUF(bec340, AuAt<YARROW_CORNERS>, AuW, AuW, AuW), AUF(bffb60, AuAt<YARROW_NUMBERS>, AuW, AuW), AUF(be8fe0, AuAt<YARROW_SHAPE>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(be7450, AuAny, AuOutW<4>, AuIn<4>), AUC(436770, AuAny), AU(941010, AuAt<SKULLCAP_WEATHER>, AuW), AU(431070, AuAny, AuW, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13d0db8, 0x13d0e34, 0x133a380, 0x14002c0, 0x14002c4, 0x14002c8}, 60000},
        });
    }
#endif
