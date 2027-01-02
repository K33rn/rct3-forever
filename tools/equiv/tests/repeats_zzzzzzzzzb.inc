// Specks and trails in the air (forever/src/rewrite/repeats_zzzzzzzzzb.cpp).
#if EQUIV_PART == 1
enum : U { HAWKBIT_SPECKS = 0x14000, HAWKBIT_SPRINGS = 0x15800, HAWKBIT_TRAILS = 0x15b00, HAWKBIT_FREE = 0x15e00, HAWKBIT_POINTS = 0x16000, HAWKBIT_PATHS = 0x17000, HAWKBIT_ELAPSED = 0x17200, HAWKBIT_WEATHER = 0x17300, HAWKBIT_SHOW = 0x17500, HAWKBIT_CAMERA = 0x17900 };
static U __fastcall hawkbit_next(U *its) { h6_note<0x94e090>((U)(uintptr_t)its); const U which = its[1]; return which < 16 ? its[1]++, which : 15; }
static U __thiscall hawkbit_moved(U *to, const U *from) { h6_note<0x94ccd0>((U)(uintptr_t)to, (U)(uintptr_t)from); return memmove(to, from, 0x80), dev_next(); }
static float *__thiscall hawkbit_blown(U self, float *to, const U *speck) {
    h6_note<0x94cd80>(self, (U)(uintptr_t)speck, speck[0], speck[5]);
    for (int k = 0; k < 3; k++) to[k] = (float)(dev_next() % 1000) / 100 - 5;
    return to;
}
static float *__thiscall hawkbit_lit(U self, float *to, const U *from) {
    h6_note<0x9fbd30>(self, from[0], from[1], from[2], from[3]);
    for (int k = 0; k < 4; k++) to[k] = (float)(dev_next() % 1000) / 600 - 0.3f;
    return to;
}
static U __thiscall hawkbit_sun(U self, float *to) { h6_note<0x4261f0>(self); for (int k = 0; k < 3; k++) to[k] = (float)(dev_next() % 1000) / 500 - 1; return dev_next(); }
static void hawkbit_reals(Rng &r, U at, int many, float most) { for (int k = 0; k < many; k++) *arena<float>(at + (U)k * 4) = r.real(-most, most); }
static void hawkbit_air(Rng &r) {
    strewn_args(r, 1);
    *arena<U>(0x60) = ic_p(HAWKBIT_ELAPSED);
    for (U k = 0; k < 4; k++) *arena<float>(HAWKBIT_ELAPSED + k * 4) = r.range(0, 7) ? r.real(0.01f, 0.4f) : r.range(0, 1) ? 0 : r.real(0.5f, 3);
    hawkbit_reals(r, HAWKBIT_WEATHER + 0x130, 8, 1), hawkbit_reals(r, HAWKBIT_SHOW + 0x360, 3, 20), hawkbit_reals(r, HAWKBIT_CAMERA + 0x160, 3, 20), hawkbit_reals(r, HAWKBIT_PATHS, 0x80, 9);
    *arena<U>(HAWKBIT_SHOW + 0x48) = r.range(0, 1) ? ic_p(HAWKBIT_CAMERA) : 0;
    rpv_global(0x1103b6c) = ic_p(HAWKBIT_WEATHER), rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(HAWKBIT_SHOW) : 0;
    const float step = r.real(0.04f, 0.2f);
    *arena<float>(IC_SELF + 8) = step, *arena<float>(IC_SELF + 0xc) = r.real(-1, 1);
    for (U k = 0; k < 3; k++) {
        U *const its = arena<U>(IC_SELF + 0x150 + k * 0x1c);
        its[0] = ic_p(HAWKBIT_SPECKS + k * 0x800), its[1] = (U)r.range(-0, 6);
        for (U n = 0; n < 16; n++) {
            const U speck = HAWKBIT_SPECKS + k * 0x800 + n * 0x80;
            float *const f = arena<float>(speck);
            U *const w = arena<U>(speck);
            hawkbit_reals(r, speck, 3, 9), hawkbit_reals(r, speck + 0x10, 3, 3);
            f[8] = r.real(0, 2), f[9] = r.range(0, 1) ? r.real(0, 2) : 0, f[10] = r.real(0.1f, 2), f[11] = r.real(-1, 1), f[12] = r.real(0, 6.28f), f[13] = r.real(-9, 9), f[14] = r.real(1, 5), f[15] = f[14] * r.real(0, 1);
            w[0x12] = (U)r.range(0, 2), w[0x16] = 0, w[0x17] = 0;
            if (r.range(0, 2) == 0) w[0x16] = ic_p(HAWKBIT_PATHS), w[0x17] = ic_p(HAWKBIT_PATHS + 0x100), w[0x18] = (U)r.range(1, 8), f[0x19] = r.real(0, 4), f[0x1a] = r.real(0, 1);
            w[0x1c] = (U)r.range(0, 1) * r.next();
        }
    }
    ic_self(0x1a4) = ic_p(HAWKBIT_SPRINGS), ic_self(0x1b0) = (U)r.range(-1, 3);
    for (U k = 0; k < 3; k++) {
        const U its = HAWKBIT_SPRINGS + k * 0xd0;
        U *const w = arena<U>(its);
        float *const f = arena<float>(its);
        apt_byte(r, its, 3), w[1] = (U)r.range(0, 0x12), f[2] = r.range(0, 3) ? r.real(0.08f, 0.9f) : r.real(1, 3), f[4] = r.real(0.5f, 5), f[5] = r.real(0.1f, 2), f[6] = r.real(-1, 1), f[7] = r.real(0, 1), f[8] = r.real(-3, 3), f[9] = r.real(0, 3);
        f[0xa] = r.real(-0.1f, 0.5f), f[0xb] = r.real(0, 2), hawkbit_reals(r, its + 0x30, 8, 9), f[0x14] = r.real(0, 2), f[0x15] = r.real(0, 2), f[0x16] = r.range(0, 1) ? r.real(0, 2) : r.real(-1, 0);
        w[0x18] = (U)(r.range(0, 7) ? r.range(1, 4) : r.range(0, 5)), hawkbit_reals(r, its + 0x70, 12, 9);
        float *const facing = &f[0x24];
        const float a = facing[0], b = facing[1], c = facing[2], by = 1 / sqrtf(a * a + b * b + c * c + 0.01f);
        facing[0] = a * by, facing[1] = b * by, facing[2] = c * by;
        f[0x28] = r.real(0, 5), w[0x29] = ic_p(HAWKBIT_PATHS), w[0x2a] = ic_p(HAWKBIT_PATHS + 0x100), w[0x2b] = (U)r.range(1, 8), f[0x2c] = r.real(0, 4), apt_byte(r, its + 0xb4, 1), w[0x2e] = (U)r.range(0, 1) * r.next(), w[0x2f] = (U)r.range(0, 2);
    }
    ic_self(0x1b4) = ic_p(HAWKBIT_TRAILS), ic_self(0x1b8) = ic_p(HAWKBIT_FREE), ic_self(0x1bc) = (U)r.range(1, 3), ic_self(0x1c0) = (U)r.range(-1, 3);
    if ((int)ic_self(0x1c0) > 0) ic_self(0x1bc) = ic_self(0x1c0);
    for (U k = 0; k < 3; k++) {
        const U its = HAWKBIT_TRAILS + k * 0x60;
        U *const w = arena<U>(its);
        float *const f = arena<float>(its);
        apt_byte(r, its, 3), hawkbit_reals(r, its + 0x10, 8, 9), f[0xc] = r.real(0, 3), f[0xd] = r.real(-3, 3), w[0xe] = ic_p(HAWKBIT_POINTS + k * 0x400), w[0xf] = (U)r.range(1, 6), w[0x10] = (U)r.range(0, (int)w[0xf] - 1);
        f[0x11] = step * r.real(0, 1), f[0x12] = r.real(-0.1f, 0.5f), f[0x13] = r.range(0, 2) ? r.real(-0.5f, 2) : r.real(-9, -7), w[0x14] = (U)r.range(0, 1) * r.next();
        hawkbit_reals(r, HAWKBIT_POINTS + k * 0x400, 0x90, 5);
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
            {0x94f250, hawkbit_air, given, {{0x4261f0, (void *)hawkbit_sun}, AUC(425920, AuAny), {0x9fbd30, (void *)hawkbit_lit}, AUC(a63450, AuAt<HAWKBIT_SHOW>), {0x94e090, (void *)hawkbit_next}, {0x475180, (void *)chicory_chance}, {0x94cd80, (void *)hawkbit_blown}, {0x94ccd0, (void *)hawkbit_moved}, {0xddd040, (void *)samphire_root}, AUC(bce010, AuAny, AuW)}, {0x1103b6c, 0x13429a8}, 60000},
        });
    }
#endif
