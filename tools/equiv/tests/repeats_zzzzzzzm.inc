// Whether a thing stands on a square, signs drawn, a guest's own step, a camera that rides along (forever/src/rewrite/repeats_zzzzzzzm.cpp).
#if EQUIV_PART == 1
// on a square
static void figwort_stands(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 5), arena<U>(0x60)[1] = (U)r.range(0, 5), *arena<U>(0x14a54) = ic_p(0x14c00), rpv_global(0x13d0168) = 1;
    ic_self(0x60) = ic_p(0x14000), *arena<U>(0x1400c) = ic_p(0x14100), rpq_table(0x14100, swift_table(0), {AUV(4, 700409d, AuAt<0x14400>, AuW)}), *arena<U>(0x14414) = ic_p(0x14440), *arena<U>(0x14418) = 2, *arena<U>(0x14444) = ic_p(0x14460), *arena<U>(0x14470) = 0x10;
    ic_self(0x70) = ic_p(0x14110), apt_set(IC_SELF + 0x74, (uint8_t)r.range(0, 1)), *arena<U>(0x141f4) = ic_p(0x14300), au_floats(r, 0x14308, 0x14314, 20), au_floats(r, 0x14160, 0x141a0, 3);
    if (r.range(0, 9) == 0) *arena<U>(0x14160 + (U)r.range(0, 15) * 4) = 0x7fc00000;
}
// signs
static void figwort_signs(Rng &r) {
    strewn_args(r, 0), ic_self(0x1bc) = ic_p(0x14000), *arena<U>(0x1400c) = aspen_or_none(r, 0x14100), rpq_table(0x14100, swift_table(0), {AUV(4, 700409e, AuMaybe<0x14400>, AuW)}), rpv_global(0x130b5c8) = 1, *arena<U>(0x14414) = ic_p(0x14440), *arena<U>(0x14418) = (U)r.range(r.range(0, 5) ? 2 : 1, 3), *arena<U>(0x14444) = r.range(0, 9) ? ic_p(0x14460) : 0, *arena<U>(0x14470) = 0x10;
    ic_self(0x224) = r.range(0, 5) ? 1 : (U)r.range(0, 3), rpv_global(0x1106c60) = r.next(), rpv_global(0x10f0d38) = r.next(), rpv_global(0x10f0d3c) = r.next();
}
static float *__thiscall figwort_pose(U self, float *to, U which, U how) {   // (at times straight up, or none at all)
    h6_note<0x82ddb0>(self, which, how);
    for (U k = 0; k < 16; k++) to[k] = rpx_float();
    const U odd = dev_next() % 8;
    if (odd < 3) to[4] = to[6] = 0;
    if (odd < 1) to[5] = 0;
    return to;
}
// a guest
static U __thiscall figwort_sees(U self, const U *low, const U *high, U *told) { h6_note<0x7bb4d0>(self, told[0], told[0x41], told[0x42]); for (U k = 0; k < 3; k++) dev_note(0x7bb4d0, low[k]), dev_note(0x7bb4d0, high[k]); return dev_next(); }
static void figwort_sound(Rng &r) { rc_noise(r, 0x15000, 0x15100); }
static U __thiscall figwort_thinks(U self) { h6_note<0x70040a0>(self); if (dev_next() % 3 == 0) *(uint8_t *)(uintptr_t)(self + 0x1e0) = 1; return dev_next(); }   // (it may move again)
static void figwort_guest(Rng &r) {
    static const U MOTIONS[] = {0x2a, 0x2a, 0x2a, 0x32, 0x1a};
    strewn_args(r, 1), nt_handles(), figwort_sound(r), *arena<float>(0x60) = r.range(0, 9) ? r.real(0, 2) : r.real(-1, 0), rpq_table(IC_SELF, swift_table(0), {AUV(0, 700409f, AuAny, AuW, AuW), {0xbc, (void *)figwort_thinks}, AUV(0x9c, 70040a1, AuAny, AuW, AuW), AUV(0xa0, 70040a2, AuAny, AuW, AuW)});
    apt_set(IC_SELF + 0x29e, (uint8_t)r.range(0, 1)), ic_self(0x2a0) = wordy_any(), au_floats(r, IC_SELF + 0x50, IC_SELF + 0x8c, 9);
    const U motion = r.range(0, 2) ? MOTIONS[r.range(0, 4)] : (U)r.range(0, 60);
    ic_self(0xb8) = motion, *arena<float>(IC_SELF + 0xbc) = r.range(0, 2) ? r.real(0, 3) : r.real(0, 30), *arena<float>(IC_SELF + 0x114) = r.real(0, 2);
    for (U at : {0x1e0u, 0x120u, 0x398u}) apt_set(IC_SELF + at, (uint8_t)r.range(0, 1));
    apt_set(IC_SELF + 0x121, (uint8_t)r.range(0, 2));
    *arena<float>(IC_SELF + 0x1dc) = r.real(-1, 2), *arena<float>(IC_SELF + 0x1e4) = r.real(-1, 3), ic_self(0x1e8) = r.range(0, 2) ? motion : (U)r.range(-1, 30), ic_self(0x11c) = r.range(0, 1) ? motion : (U)r.range(0, 30);
    ic_self(0x190) = (U[]){6, 7, 8, 8, 0x103, 5}[r.range(0, 5)], ic_self(0x194) = (U)(r.range(0, 1) ? 3 : r.range(-1, 13)), ic_self(0x30c) = (U)r.range(0, 1), ic_self(0x1a8) = (U)r.range(-1, 1) * 77;
    if (const int tie = r.range(0, 19); tie < 4) {   // (just at an end of something)
        *arena<float>(0x60) = tie ? 0.5f : 0, *arena<float>(IC_SELF + 0x114) = 1, *arena<float>(IC_SELF + 0x1dc) = tie == 3 ? 0.5f : 2, *arena<float>(IC_SELF + 0x1e4) = 0.5f;
        if (tie == 1) *arena<float>(IC_SELF + 0xbc) = 0.5f, ic_self(0xb8) = 0x2a, *arena<U>(IC_SELF + 0x398) &= ~0xffu;
        if (tie == 2) *arena<float>(IC_SELF + 0xbc) = ((const float *)0xfc35d8)[motion] * (motion == 0x32 || motion == 0x1a ? 4 : 1) - 0.5f;
    }
    // what it holds
    rpv_global(0x13417cc) = 1, quick_link(0x37c, 0), ic_self(0x380) = ic_p(0x14000), *arena<U>(0x1400c) = aspen_or_none(r, 0x14100), rpq_table(0x14100, swift_table(1), {AUV(4, 70040a3, AuAt<0x14400>, AuW)}), *arena<U>(0x14414) = ic_p(0x14440), *arena<U>(0x14418) = 2, *arena<U>(0x14444) = aspen_or_none(r, 0x14460), *arena<U>(0x14470) = 0x10;
    apt_set(IC_SELF + 0x394, (uint8_t)r.range(0, 1)), ic_self(0x390) = aspen_or_none(r, 0x14110);
    for (U at : {0x12f96f8u, 0x12fc9f4u, 0x12fae60u, 0x12ffc98u, 0x12ff4d4u, 0x12feafcu}) rpv_global(at) = r.next();
    rpv_global(0x1306cd0) = aspen_or_none(r, 0x14800), *(float *)&rpv_global(0x1307ee4) = r.range(0, 4) ? r.real(0, 0.2f) : 0, *(float *)&rpv_global(0x10efc80) = r.range(0, 2) ? -1 : r.real(0, 12);
    for (U k = 0; k < 3; k++) *(float *)&rpv_global(0x1307ef0 + k * 4) = r.real(-9, 9);
}
// a ride
static U __thiscall figwort_view(U self, float *to, U seat) {
    h6_note<0x70040a4>(self, seat);
    float *const its = dev_next() & 1 ? to : arena<float>(0x1d200);
    for (U k = 0; k < 16; k++) its[k] = rpx_float();
    return (U)(uintptr_t)its;
}
static void figwort_ride(Rng &r) {
    strewn_args(r, 1), rpv_global(0x12f4b54) = 1, rpv_global(0x12f4e4c) = r.next();
    const U self = IC_SELF, its = 0x14110;
    *arena<U>(0x60) = ic_p(0x14600), *arena<float>(0x1460c) = r.range(0, 9) ? r.range(0, 2) ? r.real(0.01f, 2) : r.real(1, 30) : 0;
    const bool is_there = r.range(0, 9);
    *arena<U>(self + 0x40) = ic_p(0x14000), *arena<U>(0x1400c) = is_there ? ic_p(0x14100) : 0, rpq_table(0x14100, swift_table(1), {AUV(4, 70040a5, AuAt<0x14400>, AuW)}), *arena<U>(0x14414) = ic_p(0x14440), *arena<U>(0x14418) = 2, *arena<U>(0x14444) = ic_p(0x14460), *arena<U>(0x14470) = 0x10;
    *arena<U>(self + 0x50) = is_there ? ic_p(its) : 0, apt_set(self + 0x54, (uint8_t)r.range(0, 1));
    *arena<U>(its + 0x43c) = ic_p(0x14700), rpq_table(0x14708, swift_table(2), {{8, (void *)figwort_view}}), *arena<U>(its + 0x37c) = ic_p(0x14800), *arena<U>(its + 0x384) = ic_p(0x14840), *arena<U>(self + 0x254) = (U)r.range(0, 9), *arena<U>(self + 0x258) = r.range(0, 1) ? r.next() : 0;
    const U how = (U)r.range(0, 6);
    *arena<float>(self + 0x30) = how < 2 ? r.real(0.1f, 9) : r.real(-1, 0), *arena<U>(self + 0x24) &= ~0xffu;
    if (how == 2) *arena<uint8_t>(self + 0x24) = 1, *arena<float>(self + 0x30) = r.range(0, 1) ? 0 : r.real(-1, 0);
    au_floats(r, self + 0x28, self + 0x30, 1), au_floats(r, self + 0x21c, self + 0x24c, 90), *arena<U>(self + 0x24c) = (U)r.range(0, 5);
    rpq_table(self + 8, swift_table(3), {AUV(0x20, 70040a6, AuAny, AuW)}), rpq_table(self - 4, swift_table(0), {AUV(0, 70040a7, AuAny, AuW, AuW)}), *arena<U>(self + 0x20) = aspen_or_none(r, 0x14a00), rpq_table(0x14a00, swift_table(0), {});
    *arena<U>(0x70) = how > 2 && is_there, *arena<U>(0x74) = *arena<U>(self + 0x24c);
}
static U figwort_ridden(void *fn) {   // (what it went by and was pushed by, when it did not look at them: whatever was on the stack)
    const bool is_free = *arena<U>(0x70), goes = *arena<float>(0x1460c) > 0;
    const int knows = (int)*arena<U>(0x74);
    ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60));
    if (is_free && !(goes && knows >= 2)) for (U k = 0; k < 3; k++) ic_self(0x21c + k * 4) = 0;
    if (is_free && !(goes && knows >= 3)) for (U k = 0; k < 3; k++) ic_self(0x23c + k * 4) = 0;
    return 0;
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
            {0xb3c420, figwort_stands, says_two, {AUC(40a090, AuAt<0x14a00>), known, {0x8bcc90, (void *)vetch_square}}, {0x13d0168}, 60000},
            {0x999310, figwort_signs, nothing, {{0x82ddb0, (void *)figwort_pose}, AU(445270, AuAny, AuW), AU(445750, AuAny, AuW), {0x445d40, (void *)savory_quad}, {0xc21230, (void *)fescue_turned}}, {0x130b5c8, 0x1106c60, 0x10f0d38, 0x10f0d3c}, 60000},
            {0x7d47d0, figwort_guest, given, wordy_texts({odds, handle, let_go, no_handle, along, {0xbcdfc0, (void *)bistort_room}, {0x7c9c60, (void *)&due_name<0x7c9c60>}, same, AU(6206f0, AuAny, AuW), {0x79d200, (void *)mild_dropped}, AU(9d5970, AuAny, AuW), {0x47d160, (void *)sweetflag_sound}, {0xbcf850, (void *)nb_text_from}, AU(ce4770, AuAny, AuW, AuW),
              {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, {0x7bb4d0, (void *)figwort_sees}, AU(7c7280, AuAny, AuW), AU(7ce720, AuAny, AuW), AU(7b6760, AuAny, AuW, AuW, AuIn<3>, AuIn<3>), AUC(8ea330, AuAt<0x14900>), AU(8eb6c0, AuAny, AuW, AuW), AU(8ea090, AuMaybe<0x14a00>, AuW, AuW),
              AU(8eb0f0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW, AuW, AuW, AuW), AU(8e8460, AuAny, AuW, AuW, AuW), AU(8e8140, AuAny, AuW, AuW, AuIn<3>, AuIn<3>), AU(8e81e0, AuAny, AuW, AuW, AuW), {0x403f30, (void *)&bright_ref<0x403f30>}, ref_gone, AUC(425920, AuAt<0x14b00>), AU(9fb360, AuAny, AuW, AuW, AuIn<3>, AuIn<3>)}),
             {0x13417cc, 0x12f96f8, 0x12fc9f4, 0x12fae60, 0x12ffc98, 0x12ff4d4, 0x12feafc, 0x1306cd0, 0x1307ee4, 0x10efc80, 0x1307ef0, 0x1307ef4, 0x1307ef8}, 200000},
            {0x4dfe40, figwort_ride, figwort_ridden, {odds, along, {0xbedd30, (void *)&betony_twist<0xbedd30>}, {0xbfb1c0, (void *)thrown_round}, AUC(40a090, AuAt<0x14b00>), AU(8f6760, AuFloat, AuW, AuW, AuW, AuW), {0x4ccf00, (void *)&au_this<0x4ccf00, AuMaybe<0x14c00>, AuW>}, AU(4dfb10, AuAny, AuW, AuW, AuW)}, {0x12f4b54, 0x12f4e4c}, 100000},
        });
    }
#endif
