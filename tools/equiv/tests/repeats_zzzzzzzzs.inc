// An outline drawn along two paths, and pools over changed land (forever/src/rewrite/repeats_zzzzzzzzs.cpp).
#if EQUIV_PART == 1
enum : U { SPURGE_PATHS = 0x14000, SPURGE_OUTLINE = 0x14080, SPURGE_SPOTS = 0x14100, SPURGE_PARTS = 0x14400, SPURGE_SOLIDS = 0x14800, SPURGE_OUT = 0x14c00, SPURGE_POOLS = 0x14000, SPURGE_HALVES = 0x15000, SPURGE_GRID = 0x15400, SPURGE_LIST = 0x15900 };
static float spurge_part() { return dev_next() % 3 ? rpx_float() : (float)((int)(dev_next() % 3) - 1); }
static U __thiscall spurge_path(void *path, U along, float *at, float *way, U a, U b) {
    h6_note<0xbcc740>(h6_at(path), along, a, b);
    const bool is_plain = *arena<U>(SPURGE_OUTLINE + 0x10) != 0;   // (one on the other, and both straight on)
    for (U k = 0; k < 3; k++) at[k] = is_plain ? 1.0f : spurge_part(), way[k] = is_plain ? (float)(k == 2) : spurge_part();
    return 1;
}
static U __thiscall spurge_plane(void *self, const U *a, const U *b, const U *c, float *plane, float *off) {
    dev_note(0xcdce20, h6_at(self)), rpx_words<0xcdce21, 3>(a), rpx_words<0xcdce22, 3>(b), rpx_words<0xcdce23, 3>(c);
    for (U k = 0; k < 3; k++) plane[k] = rpx_float();
    return *off = rpx_float(), dev_next();
}
static void spurge_sweep(Rng &r) {
    *arena<U>(0x2c) = 0x8000;
    const U rim = (U)r.range(3, 6), steps = (U)r.range(0, 9) ? (U)r.range(1, 4) : 0;
    for (U k = 0; k < 2; k++) *arena<float>(SPURGE_PATHS + k * 0x40 + 0xc) = r.real(1, 40);
    *arena<U>(SPURGE_OUTLINE) = rim, *arena<U>(SPURGE_OUTLINE + 4) = ic_p(SPURGE_SPOTS), *arena<U>(SPURGE_OUTLINE + 8) = steps, *arena<U>(SPURGE_OUTLINE + 12) = (U)r.range(0, 2);
    for (U i = 0; i < rim; i++) for (U k = 0; k < 9; k++) *arena<float>(SPURGE_SPOTS + i * 0x24 + k * 4) = r.range(0, 5) ? r.real(-3, 3) : 0;
    *arena<U>(SPURGE_OUTLINE + 0x10) = r.range(0, 5) == 0;
    const bool is_plain = r.range(0, 1);   // the spots in order
    for (U p = 0; p < 3; p++) {
        U *const part = arena<U>(SPURGE_PARTS + p * 0x84);
        part[0] = (U)r.range(3, (int)rim);
        for (U i = 0; i < 0x20; i++) part[1 + i] = is_plain ? i % rim : (U)r.range(0, (int)rim - 1);
    }
}
static U spurge_sweep_run(void *fn) {
    typedef void(__thiscall * F)(void *, U, U, U, U, U, U, U, U, U, U, U, U, U, U);
    const U *const o = arena<U>(SPURGE_OUTLINE);
    ((F)fn)(AU_SELF, ic_p(SPURGE_PATHS), ic_p(SPURGE_PATHS + 0x40), ic_p(SPURGE_OUTLINE), o[2], ic_p(SPURGE_OUT), ic_p(SPURGE_OUT + 4), ic_p(SPURGE_OUT + 8), ic_p(SPURGE_OUT + 12), ic_p(SPURGE_OUT + 16), ic_p(SPURGE_OUT + 20), ic_p(SPURGE_PARTS), o[3], ic_p(SPURGE_SOLIDS), ic_p(SPURGE_OUT + 24));
    return 0;
}
static U __thiscall spurge_level(U *half, U grid) { h6_note<0x93cc50>(h6_at(half), grid), half[5] = dev_next() % 8; if (dev_next() % 4 == 0) half[1] = ic_p(SPURGE_POOLS + dev_next() % 4 * 0x80); return dev_next(); }
static U __thiscall spurge_flood(U *list, U pool) {
    h6_note<0x947680>((U)(uintptr_t)list, pool);
    U *const one = arena<U>(SPURGE_LIST + dev_next() % 4 * 0x10);
    one[0] = pool;
    if (list[2] < 4) list[2]++;
    return (U)(uintptr_t)one;
}
static U __thiscall spurge_filled(U self, U pool, const U *levels, U count) {
    h6_note<0x9485c0>(self, pool, (U)(uintptr_t)levels, count);
    if (dev_next() % 6 == 0) rpv_global(0x133a2b4)++;
    return dev_next();
}
static U __thiscall spurge_room(U *levels, U room) { return h6_note<0x423de0>(h6_at(levels), room), levels[1] = room; }
static void spurge_pools(Rng &r) {
    rc_noise(r, 0x14000, 0x16000);
    ic_self(0x58) = (ic_self(0x58) & ~0xffffu) | (U)r.range(3, 4) | (U)r.range(3, 4) << 8, ic_self(0x5c) = ic_p(SPURGE_HALVES), ic_self(0x160) = ic_p(0x15800);
    for (U i = 0; i < 4; i++) *arena<float>(SPURGE_POOLS + i * 0x80 + 0x30) = (float)r.range(-4, 4) / 2, *arena<U>(SPURGE_POOLS + i * 0x80 + 0x3c) = i;
    const U across = ic_self(0x58) & 0xff, along = ic_self(0x58) >> 8 & 0xff;
    for (U row = 0; row < along; row++) for (U column = 0; column < across; column++) for (U k = 0; k < 2; k++) {
        U *const half = arena<U>(SPURGE_HALVES + ((row * across + column) * 2 + k) * 0x18);
        half[0] = column | row << 8 | k << 16 | r.next() << 24, half[1] = r.range(0, 1) ? ic_p(SPURGE_POOLS + (U)r.range(0, 3) * 0x80) : 0, half[5] = (U)r.range(0, 7);
    }
    *arena<U>(0x15e54) = ic_p(SPURGE_GRID), *arena<uint8_t>(SPURGE_GRID + 4) = (uint8_t)(across + (U)r.range(0, 1)), *arena<U>(SPURGE_GRID + 0x24) = ic_p(0x15500);
    for (U i = 0; i < 20; i++) for (U k = 0; k < 4; k++) *arena<float>(0x15500 + i * 0x18 + k * 4) = r.range(0, 2) ? (float)r.range(-4, 4) / 2 : r.real(-2, 2);
    for (U i = 0; i < 8; i++) *arena<U>(SPURGE_LIST + i * 0x10 + 4) = ic_p(0x15b00 + i * 0x40), *arena<U>(SPURGE_LIST + i * 0x10 + 8) = (U)r.range(0, 3) * 2, *arena<U>(SPURGE_LIST + i * 0x10 + 12) = (U)r.range(0, 4);
    rpv_global(0x133a2ac) = ic_p(SPURGE_LIST), rpv_global(0x133a2b4) = r.next();
    const U heard = (U)r.range(0, 3);
    rpv_global(0x10f0c6c) = ic_p(0x15a00);
    for (U i = 0; i <= heard; i++) *arena<U>(0x15a00 + i * 0x10) = i < heard ? ic_p(0x15a10 + i * 0x10) : 0, *arena<U>(0x15a08 + i * 0x10) = ic_p(0x15a80 + i * 4), rpq_table(0x15a80 + i * 4, swift_table(0), {AUV(4, 7004254, AuAny, AuW)});
    uint8_t *const args = arena<uint8_t>(0x60);
    args[0] = (uint8_t)r.range(0, (int)across - 1), args[1] = (uint8_t)r.range(0, (int)along - 1), args[2] = (uint8_t)r.range((int)args[0] - 1 + (args[0] == 0), (int)across - 1), args[3] = (uint8_t)r.range((int)args[1] - 1 + (args[1] == 0), (int)along - 1);
}
static U spurge_pools_run(void *fn) {
    const uint8_t *const a = arena<uint8_t>(0x60);
    return ((void(__thiscall *)(void *, U, U, U, U))fn)(arena<U>(IC_SELF + 0x40), a[0] | 0x5500u, a[1] | 0x6600u, a[2] | 0x7700u, a[3] | 0x8800u), 0u;
}
static void *__cdecl spurge_aligned(U size) { return dev_note(0xbcdfd0, size), re_alloc(size); }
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
            {0xcdcf50, spurge_sweep, spurge_sweep_run, {{0xbcc740, (void *)spurge_path}, {0xbcdfd0, (void *)spurge_aligned}, {0xcdce20, (void *)spurge_plane}, {0x475180, (void *)rpj_chance}}, {}, 40000},
            {0x94a5f0, spurge_pools, spurge_pools_run, {AU(800860, AuAny, AuW), AUC(40a090, AuAt<0x15e00>), {0x93cc50, (void *)spurge_level}, {0x947680, (void *)spurge_flood}, AU(93cbe0, AuAny, AuW), {0x423de0, (void *)spurge_room}, {0x9485c0, (void *)spurge_filled}, AU(9489a0, AuAny, AuW)}, {0x133a2ac, 0x133a2b4, 0x10f0c6c}, 60000},
        });
    }
#endif
