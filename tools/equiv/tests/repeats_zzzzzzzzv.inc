// A patch of land joined to what is round it, and a skeleton read (forever/src/rewrite/repeats_zzzzzzzzv.cpp).
#if EQUIV_PART == 1
enum : U { VETCHLING_MANY = 0x14000, VETCHLING_FOUND = 0x14100, VETCHLING_BONES = 0x14400, VETCHLING_GIVEN = 0x15000, VETCHLING_EACH = 0x16800 };
static U __thiscall vetchling_same(float *all, U near_enough) {
    dev_note(0x8e0c30, near_enough);
    for (U k = 0; k < 4; k++) dev_note(0x8e0c30, ((U *)all)[k]), all[k] += (float)(dev_next() % 3) / 64;
    return dev_next();
}
static void vetchling_patch(Rng &r) {
    rc_noise(r, 0x14000, 0x16000), *arena<U>(0x14b54) = ic_p(0x14000);
    const U wide = (U)r.range(1, 6), deep = (U)r.range(1, 6), left = (U)r.range(0, (int)wide - 1), top = (U)r.range(0, (int)deep - 1);
    *arena<uint8_t>(0x14004) = (uint8_t)wide, *arena<uint8_t>(0x14005) = (uint8_t)deep, *arena<U>(0x14024) = ic_p(0x14100);
    ic_self(0x194) = left | top << 8 | (U)r.range((int)left, (int)wide - 1) << 16 | (U)r.range((int)top, (int)deep - 1) << 24, ic_self(0x1ac) = ic_p(0x15000);
    const int apart = r.range(0, 2);
    const auto height = [&] { return (float)r.range(-apart, apart) / 2 + r.real(-0.007f, 0.007f); };
    for (U i = 0; i < 36; i++) for (U k = 0; k < 4; k++) *arena<float>(0x14100 + i * 0x18 + k * 4) = height(), *arena<float>(0x15000 + i * 0x10 + k * 4) = height();
}
// chunks of six kinds, a few of each
static U __thiscall vetchling_chunk(U self, U kind, U which) {
    h6_note<0xc2ca20>(self, kind, which);
    const U k = kind - 0x100;
    return k < 6 && which < *arena<U>(VETCHLING_MANY + k * 4) ? ic_p(VETCHLING_FOUND + (k * 4 + which) * 12) : 0;
}
static U __thiscall vetchling_bone(U *bones, U which) {
    dev_note(0xc256f0, h6_at(bones)), dev_note(0xc256f0, which);
    if (which >= bones[0]) bones[0] = which + 1;
    arena<U>(VETCHLING_BONES)[which & 7] = ic_p(VETCHLING_EACH + (which & 7) * 0x180);
    return dev_next();
}
static U __thiscall vetchling_name(U self, U *to) { dev_note(7004261, self); return to[0] = wordy_any(), (U)(uintptr_t)to; }
static U __thiscall vetchling_turn(const float *rows, float *to) {
    for (U i = 0; i < 11; i++) if (i % 4 < 3) dev_note(0xbee5b0, ((const U *)rows)[i]);
    for (U k = 0; k < 3; k++) to[k] = rpx_float();
    return (U)(uintptr_t)to;
}
static U __thiscall vetchling_square(float *rows, const U *ahead, const U *up) {
    rpx_words<0xbedac0, 3>((const U *)rows), rpx_words<0xbedac1, 3>(ahead), rpx_words<0xbedac2, 3>(up);
    for (U i = 0; i < 11; i++) if (i % 4 < 3) rows[i] = rpx_float();
    return dev_next();
}
static void vetchling_skeleton(Rng &r) {
    rc_noise(r, 0x14000, 0x17400), *arena<U>(0x2c) = 0x8000;
    for (U k : {0x18u, 0x1cu, 0x24u, 0x28u}) ic_self(k) = r.range(0, 1) ? ic_p(0x14700) : 0;
    ic_self(0xc) = (U)r.range(2, 5), ic_self(0x10) = ic_p(VETCHLING_BONES);
    for (U i = 0; i < 8; i++) {
        U *const bone = arena<U>(VETCHLING_EACH + i * 0x180);
        arena<U>(VETCHLING_BONES)[i] = i < 2 || (i < ic_self(0xc) && r.range(0, 1)) ? ic_p(VETCHLING_EACH + i * 0x180) : 0;
        bone[0x15] = i ? ic_p(VETCHLING_EACH + (U)r.range(0, (int)i - 1) * 0x180) : 0, bone[0x14] = i == 0 ? 0x90 : i == 1 ? 0xa0 : (r.next() & ~0x72u) | (r.range(0, 1) ? 0x40 : 0) | (r.range(0, 5) ? 0 : 2);
    }
    arena<U>(0x60)[0] = ic_p(0x14600), *arena<U>(0x14604) = ic_p(0x14640), *arena<U>(0x14648) = r.next();
    rpq_table(0x14600, swift_table(0), {{0x14, (void *)vetchling_name}});
    for (U k = 0; k < 6; k++) {
        *arena<U>(VETCHLING_MANY + k * 4) = (U)r.range(0, k == 0 || k == 5 ? 4 : 2);
        for (U i = 0; i < 4; i++) {
            const U its = VETCHLING_GIVEN + (k * 4 + i) * 0x40;
            float *const f = arena<float>(its);
            arena<U>(VETCHLING_FOUND)[(k * 4 + i) * 3 + 1] = ic_p(its);
            au_floats(r, its, its + 0x40, 9);
            if (k == 0) {
                const U number = (U)r.range(2, 7), most = (U)r.range(0, 2);
                arena<U>(its)[0] = number, arena<U>(its)[1] = (U)r.range(0, (int)number - 1), arena<U>(its)[14] = (U)r.range(0, 3) << 16 | (U)r.range(0, 0xffff);
                if (most) for (U n = 0; n < 9; n++) f[2 + n] = (n % 4 ? 0 : 1) + r.real(-0.04f, 0.04f);
            } else {
                f[0] = (float)r.range(0, 6) / 2;
                if (k == 5) f[4] = (float)r.range(0, 14) / 2;
                else for (U n = 0; n < 4; n++) f[4 + n * 2] = (float)r.range(0, 14) / 2, f[5 + n * 2] = r.real(0, 0.5f);
            }
        }
    }
    for (U k = 0; k < 4; k++) if (k != 2) *arena<U>(0x14640 + k * 4) = ic_p(0x10000 + k * 0x100);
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
            {0x8e16e0, vetchling_patch, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), {0x8e0c30, (void *)vetchling_same}}, {}, 200000},
            {0xc2bac0, vetchling_skeleton, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({AU(c2b950, AuAny, AuW), {0xc2ca20, (void *)vetchling_chunk}, {0xc256f0, (void *)vetchling_bone}, {0xbedac0, (void *)vetchling_square}, {0xbee5b0, (void *)vetchling_turn}, AU(c21380, AuAny, AuW, AuW), {0xbcdfd0, (void *)spurge_aligned}, AUC(bce010, AuAny, AuW), AU(c21df0, AuAny, AuW, AuIn<16>)}), {}, 60000},
        });
    }
#endif
