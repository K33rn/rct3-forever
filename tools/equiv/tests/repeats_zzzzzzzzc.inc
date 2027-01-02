// Sparks, a portrait, a seat on its line (forever/src/rewrite/repeats_zzzzzzzzc.cpp).
#if EQUIV_PART == 1
// sparks
static const float *__thiscall moneywort_view(U self, U which) { return h6_note<0x7004149>(self, which), arena<float>(0x14100); }
static U __thiscall moneywort_put(U self, U which, const U *matrix) { h6_note<0x7004150>(self, which); for (U k = 0; k < 16; k++) dev_note(0x7004150, matrix[k]); return dev_next(); }
static U __thiscall moneywort_opened(U self, U none, U many, U how) { return h6_note<0x7004151>(self, none, many, how), ic_p(0x16000); }
static U __thiscall moneywort_mesh(U self, U a) { return h6_note<0x7004152>(self, a), ic_p(0x15000); }
static void moneywort_sparks(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x15200), rpv_global(0x13d0e34) = r.next(), rpv_global(0x1103b6c) = ic_p(0x14400);
    rpq_table(0x15200, swift_table(0), {{0xb4, (void *)moneywort_view}, {0xb8, (void *)moneywort_put}, AUV(0xac, 7004153, AuAny, AuW, AuW, AuW), AUV(0x44, 7004154, AuAny, AuW, AuW)});
    rpq_table(0x15000, swift_table(1), {{8, (void *)moneywort_opened}, AUV(0xc, 7004155, AuAny, AuW)}), au_floats(r, 0x14100, 0x14140, 1), au_floats(r, 0x14530, 0x14550, 1), au_floats(r, 0x14540, 0x1454c, 1);
    ic_self(0) = ic_p(0x14000), ic_self(0x10) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) {
        const U kind = 0x14040 + k * 0x20, all = 0x14800 + k * 0x200;
        *arena<U>(0x14000 + k * 4) = r.range(0, 6) ? ic_p(kind) : 0, *arena<U>(kind + 4) = ic_p(0x14180 + k * 0x10), *arena<U>(kind + 0xc) = ic_p(all), *arena<U>(kind + 0x14) = (U)r.range(r.range(0, 3) ? 1 : 0, 4), *arena<U>(kind + 0x18) = (U)r.range(0, 4);
        rpq_table(0x14180 + k * 0x10, swift_table(2), {{0x10, (void *)moneywort_mesh}, AUV(8, 7004156, AuAny, AuW, AuW)});
        for (U n = 0; n < 4; n++) {
            const U one = all + n * 0x70;
            apt_set(one, (uint8_t)r.range(0, 4)), apt_set(one + 0x60, (uint8_t)r.range(0, 4)), au_floats(r, one + 0x10, one + 0x1c, 90), au_floats(r, one + 0x20, one + 0x40, 2), *arena<U>(one + 0x40) = r.next(), au_floats(r, one + 0x50, one + 0x5c, 1);
            if (r.range(0, 5) == 0) for (U c = 0; c < 3; c++) *arena<float>(one + 0x50 + c * 4) = r.range(0, 1) ? 0 : *arena<float>(0x14108 + c * 0x10);
        }
    }
}
// a portrait
static void __fastcall moneywort_box(U model, U turned, float *rows) {
    dev_note(0x864760, model), dev_note(0x864760, turned);
    for (U k = 0; k < 3; k++) dev_note(0x864760, ((U *)rows)[k * 4 + 3]);
    for (U k = 0; k < 3; k++) for (U c = 0; c < 3; c++) rows[k * 4 + c] = rpx_float() / 9;
    const U how = dev_next() % 8;
    if (how < 2) for (U c = 0; c < 3; c++) rows[8 + c] = how ? 0 : rows[4 + c];
}
static U __thiscall moneywort_area(U self, const U *area) { dev_note(0x7004157, self); for (U k = 0; k < 6; k++) dev_note(0x7004157, area[k]); return dev_next(); }
static void __thiscall moneywort_drawn(U self, const U *pose, U model, U none) { h6_note<0x85b3c0>(self, model, none); for (U k = 0; k < 16; k++) dev_note(0x85b3c0, pose[k]); }
static uint64_t __cdecl moneywort_now() { dev_note(0x4363d0, 1); const uint64_t now = dev_next(); return now << 24 | dev_next(); }
static void moneywort_portrait(Rng &r) {
    strewn_args(r, 1), rpv_global(0x12f46dc) = r.next(), rpv_global(0x13d0e34) = r.next(), rpv_global(0x13d0db8) = ic_p(0x15200), *arena<U>(0x14004) = ic_p(0x14040), *arena<uint16_t>(0x15004) = (uint16_t)r.range(1, 3), *arena<uint16_t>(0x15084) = (uint16_t)r.range(1, 3);
    rpv_global(0x130bff4) = r.next(), rpv_global(0x130bfc8) = (U)r.range(0, 3), rpv_global(0x130bff0) = r.next(), rpv_global(0x12f0058) = r.next();
    for (U k = 0; k < 4; k++) rpv_global(0x130bca8 + k * 8) = r.next(), rpv_global(0x130bcac + k * 8) = r.next();
    rpq_table(0x14040, swift_table(0), {AUV(4, 7004158, AuUpTo<300>, AuW), AUV(8, 7004159, AuUpTo<300>, AuW)}), rpq_table(0x14080, swift_table(1), {AUV(4, 7004160, AuUpTo<900>, AuW), AUV(8, 7004161, AuUpTo<900>, AuW)});
    rpq_table(0x15200, swift_table(2), {{0xb8, (void *)moneywort_put}, AUV(0xc8, 7004162, AuAny, AuW, AuW), AUV(0xcc, 7004163, AuAt<0x14080>, AuW), {0xc4, (void *)moneywort_area}, AUV(0x3c, 7004164, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x34, 7004165, AuAny, AuW), AUV(0x50, 7004166, AuAny, AuW),
                                        AUV(0xa4, 7004167, AuAny, AuW, AuW, AuW), AUV(0xb0, 7004168, AuAny, AuW, AuW, AuW), AUV(0x44, 7004169, AuAny, AuW, AuW), AUV(0xac, 7004170, AuAny, AuW, AuW, AuW)});
    rpq_table(0x15000, swift_table(3), {AUV(0, 7004171, AuAny, AuW, AuW), AUV(8, 7004172, AuMaybe<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 7004173, AuAny, AuW)}), rpq_table(0x15080, swift_table(4), {AUV(4, 7004174, AuAny, AuW)});
}
// a seat
static U __thiscall moneywort_rail(U self, U far_off, float *at, float *up, U a, U b) {
    h6_note<0xbcc740>(self, far_off, a, b, ((U *)at)[3], ((U *)up)[3]);
    const bool is_flat = dev_next() % 8 == 0, is_same = dev_next() % 8 == 0;
    for (U k = 0; k < 3; k++) at[k] = is_same ? 2.5f : rpx_float() / 9, up[k] = is_flat ? 0 : rpx_float() / 90;
    return (dev_next() & ~0xffu) | (dev_next() % 12 != 0);
}
static U __thiscall moneywort_turned(U *turn, const U *up, const U *side) {
    dev_note(0xbed970, 1);
    for (U k = 0; k < 3; k++) dev_note(0xbed970, up[k]), dev_note(0xbed970, side[k]);
    for (U k = 0; k < 13; k++) ((float *)turn)[k] = rpx_float() / 90;
    return dev_next();
}
static U __thiscall moneywort_pose(U self, float *pose) { dev_note(0x4cc210, self); for (U k = 0; k < 16; k++) pose[k] = rpx_float() / 9; return dev_next(); }
static U __thiscall moneywort_between(U self, U its, U from, U until) { return h6_note<0x5dbbf0>(self, its, from, until), (dev_next() & ~0xffu) | (dev_next() % 2); }
static void moneywort_seat(Rng &r) {
    static const U STAGES[] = {0x1e, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x32, 0x25, 0x2d, 0x1e, 0x1e, 0x1e, 3};
    strewn_args(r, 5), nt_handles(), rpv_global(0x12f537c) = 1, arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14400), arena<float>(0x60)[2] = r.real(0, 9), arena<U>(0x60)[3] = ic_p(0x14480), arena<U>(0x60)[4] = ic_p(0x14500);
    au_floats(r, 0x14480, 0x14490, 9), au_floats(r, 0x14500, 0x14538, 9);
    rpq_table(0x14440, swift_table(0), {AUV(0x94, 7004175, AuAt<0x14600>, AuW)}), *arena<U>(0x14618) = r.next() & ~0xe00u, *arena<U>(0x14618) |= r.range(0, 9) ? (U)r.range(1, 7) << 9 : 0;
    apt_set(0x14250, (uint8_t)r.range(0, 1)), *arena<float>(0x141a0) = r.range(0, 3) ? r.real(0, 2) : -1.0f, *arena<U>(0x14760) = STAGES[r.range(0, 1) ? 14 : r.range(0, 14)], *arena<U>(0x1497c) = (U)r.range(0, 2);
    ic_self(0x13c) = ic_p(0x14a00), ic_self(0x140) = (U)r.range(0, 4), ic_self(0xfc) = ic_p(0x14b00), au_floats(r, 0x14a00, 0x14a80, 9);
    for (U k = 0; k < 4; k++) rsr_ref(r, 0x14b04 + k * 0x1c, ic_p(0x15000), 1, AU_D);
    *arena<U>(0x15060) = STAGES[r.range(0, 14)], *arena<U>(0x1529c) = ic_p(0x14c00), *arena<U>(0x14cb0) = ic_p(0x14d00), *arena<U>(0x14cb4) = ic_p(0x14d40), *arena<float>(0x14d0c) = r.real(1, 9), *arena<float>(0x14d4c) = r.real(1, 9);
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
            {0x408a90, moneywort_sparks, nothing, {AU(4261f0, AuAny, AuW, AuOut<3>), AU(cc1c60, AuAny, AuW), AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x13d0e34, 0x1103b6c}, 30000},
            {0x85bd40, moneywort_portrait, given, {AU(49a4a0, AuAt<0x14000>, AuW, AuW), AUF(85cb30, AuAny, AuOut<16>, AuW), {0x864760, (void *)moneywort_box}, AU(4664e0, AuAny, AuOut<16>, AuW, AuW, AuW, AuW), AUF(466660, AuAny, AuOut<16>, AuIn<3>, AuIn<3>, AuIn<3>), AUC(85bc70, AuAt<0x14300>), AU(85a560, AuAt<0x14400>, AuW), AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW),
              {0x4363d0, (void *)moneywort_now}, {0x85b3c0, (void *)moneywort_drawn}, {0xbec340, (void *)alkanet_corners}, {0xbe8fe0, (void *)alkanet_shape}, {0x8534a0, (void *)&sedum_effect<0x8534a0, 1>}}, {0x12f46dc, 0x13d0e34, 0x13d0db8, 0x130bff4, 0x130bfc8, 0x130bff0, 0x12f0058, 0x130bfd0, 0x130bfd4, 0x130bca8, 0x130bcac, 0x130bcb0, 0x130bcb4, 0x130bcb8, 0x130bcbc, 0x130bcc0, 0x130bcc4}, 30000},
            {0x5e0350, moneywort_seat, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]) & 0xff; }, {AU(510d30, AuAt<0x14700>, AuW), {0x5dbbf0, (void *)moneywort_between}, AU(5d48d0, AuAny, AuW), AU(59acc0, AuAny, AuW), AU(5a1dc0, AuFloat, AuW), AU(55f590, AuFloat, AuW),
              {0xbcc740, (void *)moneywort_rail}, {0xbed970, (void *)moneywort_turned}, AU(561240, AuAny, AuW, AuW), {0x4cc210, (void *)moneywort_pose}, along}, {0x12f537c}, 100000},
        });
    }
#endif
