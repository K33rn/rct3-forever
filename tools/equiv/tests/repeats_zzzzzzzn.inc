// A ride's sprays, a cloud of specks, a small scene shown with a camera and lights of its own (forever/src/rewrite/repeats_zzzzzzzn.cpp).
#if EQUIV_PART == 1
// sprays
static void celandine_sprays(Rng &r) {
    strewn_args(r, 0), *arena<float>(0x60) = r.real(0, 1), ic_self(0x44) = ic_p(0x14000), *arena<U>(0x1400c) = aspen_or_none(r, 0x14100), rpv_global(0x12f54e0) = 1, rpq_table(0x14100, swift_table(0), {AUV(4, 70040b0, AuMaybe<0x14400>, AuW)}), *arena<U>(0x14414) = ic_p(0x14440), *arena<U>(0x14418) = (U)r.range(r.range(0, 5) ? 2 : 1, 3), *arena<U>(0x14444) = aspen_or_none(r, 0x14460), *arena<U>(0x14470) = 0x10;
    *arena<U>(0x14500 + 0x6f4) = ic_p(0x15000), *arena<float>(0x15170) = r.real(-1, 3), *arena<float>(0x15174) = r.real(-1, 3), apt_set(0x15301, (uint8_t)r.range(0, 3)), apt_set(0x155b0, (uint8_t)r.range(0, 1));
    *arena<float>(IC_SELF + 0x64) = r.real(-3, 3), *arena<float>(IC_SELF + 0x68) = r.real(-3, 3), *arena<float>(IC_SELF + 0x208) = r.real(0, 0.8f), *arena<float>(IC_SELF + 0x218) = r.range(0, 1) ? r.real(0, 0.5f) : -1, ic_self(0x1fc) = ic_p(0x16000), ic_self(0x204) = (U)r.range(0, 3), ic_self(0x20c) = ic_p(0x16100), ic_self(0x214) = (U)r.range(0, 3);
    au_floats(r, 0x16000, 0x16200, 50), *(float *)&rpv_global(0x1106d08) = r.real(0, 3), rpv_global(0x133a0f4) = r.next();
    if (r.range(0, 9) == 0) *arena<float>(0x16004) = 0;
    for (U k = 0; k < 3; k++) *(float *)&rpv_global(0x14002c0 + k * 4) = r.real(-50, 50);
    if (r.range(0, 5) == 0) for (U k = 0; k < 3; k++) rpv_global(0x14002c0 + k * 4) = *arena<U>(0x16100 + k * 4);
}
// specks
static U __thiscall celandine_taken(U *to, const U *from) { dev_note(0x9c60c0, (U)(uintptr_t)from); for (U k = 0; k < 0x24; k++) to[k] = from[k]; return (U)(uintptr_t)to; }
static U __thiscall celandine_put(U *to, const U *from) { dev_note(0x9c6170, (U)(uintptr_t)to); for (U k = 0; k < 0x24; k++) if (k != 3 && k != 2) dev_note(0x9c6170, from[k]), to[k] = from[k]; return (U)(uintptr_t)to; }
static U __thiscall celandine_along(U *turn, const U *ahead, const U *up) { for (U k = 0; k < 3; k++) dev_note(0xbed6e0, ahead[k]), dev_note(0xbed6e0, up[k]); return betony_rows(turn), turn[12] = dev_next(), dev_next(); }
static U __thiscall celandine_changed(U self, const U *from, float *speck, U how) {
    h6_note<0x9cbdf0>(self, (U)(uintptr_t)from, how);
    for (U k = 4; k < 11; k++) if (k != 7) dev_note(0x9cbdf0, ((U *)speck)[k]), speck[k] = rpx_float();
    return dev_next();
}
static float __thiscall celandine_at_age(U self, float age) { return h6_note<0x67cdd0>(self, *(U *)&age), (float)(dev_next() % 300) / 256; }
static void celandine_specks(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14000), *arena<float>(0x14000) = r.range(0, 4) ? r.real(0, 1) : 0, *arena<float>(0x1400c) = r.range(0, 4) ? r.real(0, 1) : 0;
    const U self = IC_SELF;
    ic_self(0x5c) = (U)r.range(0, 5), ic_self(0x54) = ic_p(0x15000), ic_self(0x90) = (U)r.range(0, 2), ic_self(0x8c) = ic_p(0x14100), ic_self(0x94) = aspen_or_none(r, 0x14200), ic_self(0x98) = ic_p(0x14300), au_floats(r, 0x1437c, 0x1438c, 2), *arena<float>(self + 0x20) = r.real(0, 1);
    ic_self(0x100) = (U)r.range(0, 2), ic_self(0x10c) = (U)r.range(0, 1), ic_self(0x158) = (U)r.range(0, 1), ic_self(0x170) = ic_p(0x14400), *arena<U>(0x1440c) = (U)r.range(0, 2), au_floats(r, self + 0x15c, self + 0x170, 3), *arena<U>(self + 8) = (U)r.range(-1, 1), rpq_table(self - 0x40, swift_table(0), {AUV(0, 70040b1, AuAny, AuW, AuW)});
    for (U k = 0; k < 6; k++) {
        const U its = 0x15000 + k * 0x90;
        au_floats(r, its, its + 0x64, 9), *arena<float>(its) = r.real(0, 1), *arena<float>(its + 4) = r.real(0.2f, 9), *arena<U>(its + 0x60) = (U)r.range(97, 100), *arena<U>(its + 0x78) = (U)r.range(-1, 2), apt_set(its + 0x7c, (uint8_t)r.range(0, 1)), *arena<U>(its + 0x80) = (U)r.range(0, 1);
    }
    for (U k = 0; k < 3; k++) *(float *)&rpv_global(0x13d29c0 + k * 4) = r.real(-9, 9);
}
// a scene
static U __thiscall celandine_body(U *to) {
    dev_note(0x83b2e0, 1);
    for (U k = 0; k < 13; k++) to[k] = dev_next();
    to[7] = dev_next() % 4 ? ic_p(0x14b00) : 0, to[8] = dev_next() & 1, to[9] = dev_next() % 4 ? dev_next() % 99 : ~0u, to[10] = ic_p(0x14900);
    return dev_next();
}
static U __thiscall celandine_bodied(U *to, U model, U none) { h6_note<0x83b480>(0, model, none); return dev_next(); }
static U __thiscall celandine_body_gone(const U *its) { dev_note(0x83b340, its[7]), dev_note(0x83b340, its[9]); return dev_next(); }
static U __thiscall celandine_light(U self, U i, const U *its) {
    h6_note<0x70040b2>(self, i);
    for (U k = 0; k < 0x1f; k++) if (k != 14 && k != 15 && k != 19 && k != 23) dev_note(0x70040b2, its[k]);
    return dev_note(0x70040b2, its[31] & 0xff), dev_next();
}
static U __thiscall celandine_as_colour(float *to, U colour) { dev_note(0x454850, colour); for (U k = 0; k < 4; k++) to[k] = rpx_float(); return dev_next(); }
static U *__thiscall celandine_lens(U self, U *to) { dev_note(0xcd78a0, self); for (U k = 0; k < 16; k++) to[k] = dev_next(); return dev_next() & 1 ? to : arena<U>(0x1d200); }
static U __fastcall celandine_bent(U self, U shown, U one, float share, U last) { return h6_note<0xccc720>(self, shown, one, *(U *)&share, last), dev_next(); }
static void celandine_ref(Rng &r, U at, U k, bool always) {   // to part k of the one object
    const bool is_there = always || r.range(0, 1);
    ic_self(at + 4) = is_there ? ic_p(0x14000) : ic_p(0x14040), ic_self(at + 0x14) = is_there ? ic_p(0x15000 + k * 0x200) : 0, apt_set(IC_SELF + at + 0x18, (uint8_t)r.range(0, 1));
}
static void celandine_scene(Rng &r) {
    static const U IDS[] = {0x13ce600, 0x12f4b54, 0x13417cc, 0x13ce53c, 0x13ce638};
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14080), *arena<float>(0x14080) = r.real(0, 2), *arena<float>(0x1408c) = r.real(0, 2), *arena<U>(0x1400c) = ic_p(0x15000), *arena<U>(0x1404c) = 0, rpq_table(0x15000, swift_table(0), {AUV(4, 70040b3, AuAt<0x14100>, AuW)}), *arena<U>(0x14114) = ic_p(0x14140), *arena<U>(0x14118) = 6;
    for (U k = 0; k < 5; k++) rpv_global(IDS[k]) = k + 1, *arena<U>(0x14144 + k * 4) = ic_p(0x14180 + k * 0x20), *arena<U>(0x14190 + k * 0x20) = (k + 1) * 0x200;
    celandine_ref(r, 0x88, 1, true), celandine_ref(r, 0xa4, 2, true), celandine_ref(r, 0x10, 3, false), celandine_ref(r, 0x2c, 4, false), celandine_ref(r, 0x48, 5, false);
    for (U at : {0x156c8u, 0x158b0u, 0x15ab0u}) apt_set(at, (uint8_t)r.range(0, 2));
    *arena<U>(IC_SELF - 0x40) = (r.next() & ~2u) | (r.range(0, 9) ? 2 : 0), apt_set(IC_SELF + 0xc0, (uint8_t)r.range(0, 2)), apt_set(IC_SELF + 0x6c, (uint8_t)r.range(0, 2)), au_floats(r, IC_SELF + 0x70, IC_SELF + 0x80, 5), *arena<float>(IC_SELF + 0x84) = r.real(0, 9), *arena<float>(0x152bc) = r.real(0, 12);
    ic_self(0x64) = ic_p(0x16000), rpv_global(0x13d0db8) = ic_p(0x14a00), rpq_table(0x14a00, swift_table(1), {AUV(0xc8, 70040b4, AuAny, AuW, AuW), AUV(0x2c, 70040b5, AuAny, AuW), AUV(0x3c, 70040b6, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x34, 70040b7, AuAny, AuW), AUV(0xb8, 70040b8, AuAny, AuW, AuW, AuW), AUV(0x14, 70040b9, AuUpTo<5>, AuW, AuW), {0x88, (void *)celandine_light}, AUV(0x8c, 70040ba, AuAny, AuW, AuW, AuW), AUV(0x50, 70040bb, AuAny, AuW), AUV(0x30, 70040bc, AuAny, AuW)});
    *arena<U>(0x146cc) = ic_p(0x14700), *arena<U>(0x14750) = (U)r.range(0, 1), *arena<U>(0x14754) = ic_p(0x14780), *arena<U>(0x14780) = ic_p(0x147c0), *arena<U>(0x147d8) = ic_p(0x14800), *arena<U>(0x14800) = ic_p(0x14840), *arena<U>(0x14840) = (U)r.range(0, 5);
    for (U at : {0x10ffa14u, 0x10ff9c4u, 0x13ce524u, 0x133a380u}) rpv_global(at) = r.next();
    rpv_global(0x133a270) = aspen_or_none(r, 0x14c00), au_floats(r, 0x15000 + 0x4cc, 0x15000 + 0x4d8, 3);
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
            {0x932160, celandine_sprays, given, {odds, AU(59acc0, AuAt<0x14500>, AuW), AU(bb4280, AuAt<0x15200>, AuW), AU(bb3e70, AuAt<0x15300>, AuW), AUC(47dc30, AuAt<0x15400>), AU(c207a0, AuAny, AuW, AuW), AUC(436770, AuAt<0x15600>), AU(9024b0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(9466b0, AuAny, AuW, AuIn<3>, AuW, AuW), AU(916070, AuAny, AuW, AuIn<3>, AuIn<3>, AuW)},
             {0x12f54e0, 0x1106d08, 0x133a0f4, 0x14002c0, 0x14002c4, 0x14002c8}, 60000},
            {0x9c8390, celandine_specks, given, {{0x9c60c0, (void *)celandine_taken}, {0x9c6170, (void *)celandine_put}, {0xbedd30, (void *)&betony_twist<0xbedd30>}, {0xbeddc0, (void *)&betony_twist<0xbeddc0>}, along, {0xbed6e0, (void *)celandine_along}, {0x9cbdf0, (void *)celandine_changed}, AU(9d26f0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW), AUC(477680, AuAt<0x14500>),
              AU(9ced80, AuAny, AuW, AuW), {0x67cdd0, (void *)celandine_at_age}, AU(9d3a60, AuUpTo<9>, AuW, AuW, AuW), AU(9cedb0, AuAny, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuW), AU(9c6b90, AuAny, AuW), AU(9c69d0, AuYes, AuW)}, {0x13d29c0, 0x13d29c4, 0x13d29c8}, 60000},
            {0x9af4f0, celandine_scene, given, {{0xbcdfc0, (void *)bistort_room}, known, along, {0x402c40, (void *)h9d_colour}, AU(4aa5b0, AuAt<0x15400>, AuW), {0x48caf0, (void *)vetch_sized}, AU(cd75c0, AuAny, AuW), {0xcd78a0, (void *)celandine_lens}, {0x454850, (void *)celandine_as_colour}, AU(827eb0, AuAt<0x14600>, AuW), {0x83b2e0, (void *)celandine_body}, {0x83b480, (void *)celandine_bodied}, {0x83b340, (void *)celandine_body_gone},
              AU(40c1b0, AuAny, AuW, AuW, AuIn<16>, AuW, AuIn<3>, AuW, AuW), AU(40d010, AuFloat, AuW, AuW, AuW, AuW), AU(40c260, AuAny, AuW, AuW, AuW, AuW), AU(40c380, AuAny, AuW, AuW), AU(cc6310, AuAny, AuW, AuW), AU(83b8a0, AuAny, AuW, AuW, AuW, AuW), AUC(cec500, AuAny), AU(cec560, AuAny, AuW, AuW, AuW, AuW), AU(cf0740, AuAny, AuW, AuIn<16>, AuW, AuW, AuW, AuW), AU(40c300, AuAny, AuW, AuW),
              {0xccc720, (void *)celandine_bent}, AU(409830, AuAny, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuIn<3>, AuIn<4>), AU(cd87a0, AuAny, AuW, AuIn<16>), AU(cd8520, AuAny, AuW, AuW, AuW, AuW), AU(9aa4a0, AuAny, AuW), AU(ada8d0, AuAny, AuW, AuW, AuW), AUC(477680, AuAt<0x14500>), AU(9d30e0, AuAny, AuW, AuW, AuW, AuW),
              {0x947720, (void *)&rpv_new<0x947720, 0x133a270, 0x178, U, U, U>}, AU(941030, AuAny, AuW), AU(941010, AuAny, AuW), AU(955970, AuAny, AuW, AuW, AuW, AuW), AU(955a10, AuAny, AuW, AuW, AuW, AuW, AuW), AU(9ac930, AuAny, AuW)},
             {0x13ce600, 0x12f4b54, 0x13417cc, 0x13ce53c, 0x13ce638, 0x13d0db8, 0x10ffa14, 0x10ff9c4, 0x13ce524, 0x133a380, 0x133a270}, 100000},
        });
    }
#endif
