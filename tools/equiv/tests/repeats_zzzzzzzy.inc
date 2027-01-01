// Room ahead, a bird on its seat, a scene in a window, a leap, an animal's way (forever/src/rewrite/repeats_zzzzzzzy.cpp).
#if EQUIV_PART == 1
static void pimpernel_way(Rng &r, float *way) {   // (level most times, and about as long as one)
    const float angle = r.real(-3.1f, 3.1f);
    way[0] = sinf(angle), way[1] = r.range(0, 2) ? 0 : r.real(-1, 1), way[2] = cosf(angle);
}
static void pimpernel_ahead(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14010), arena<U>(0x60)[2] = ic_p(0x14020);
    float way[3];
    pimpernel_way(r, way), memcpy(arena<U>(0x14020), way, 12), au_floats(r, 0x14000, 0x1400c, 20);
    const float wide = r.real(0, 9), reach = r.real(0, 30), side[] = {-way[2], 0, way[0]}, *const place = arena<float>(0x14000);
    *(float *)&ic_self(0x320) = reach, ic_self(0x32c) = ic_p(0x14100), *arena<U>(0x14120) = ic_p(0x14200), *arena<U>(0x1420c) = ic_p(0x14300), *arena<U>(0x14214) = (U)r.range(0, 8);
    for (U k = 0; k < 3; k++) arena<float>(0x14010)[k] = place[k] - side[k] * wide;
    for (U n = 0; n < 8; n++) {
        const float along = r.real(-10, reach + 2), off = r.real(-1, wide + 1);
        for (U k = 0; k < 3; k++) arena<float>(0x14300 + n * 0x10)[k] = place[k] + way[k] * along - side[k] * off + (k == 1 ? r.real(-1, 1) : 0);
    }
}
// a bird
struct PimpernelSo { typedef U T; static U out(U) { const U v = dev_next(); return (v & ~0xffu) | (v >> 9 & 1); } };
static void pimpernel_bird(Rng &r) {
    const U self = IC_SELF, bird = 0x14000;
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(bird), *arena<float>(0x64) = r.real(0, 0.4f);
    rpq_table(bird, swift_table(1), {AUV(0x30, 7004130, AuUpTo<4>, AuW, AuW)});
    ic_self(0x50) = (U)r.range(0, 7), *(float *)&ic_self(0x54) = r.real(-0.2f, 1.2f), *(float *)&ic_self(0x58) = r.real(0, 9), *(float *)&ic_self(0x5c) = r.real(0.1f, 9), *(float *)&ic_self(0x60) = r.real(0, 2), apt_set(self + 0x90, (uint8_t)r.range(0, 1));
    au_floats(r, self + 0x40, self + 0x4c, 3), au_floats(r, bird + 0xa0, bird + 0xac, 1), au_floats(r, bird + 0xb0, bird + 0xbc, 3);
    if (r.range(0, 1)) for (U k = 0; k < 3; k++) *arena<float>(bird + 0xb0 + k * 4) = *arena<float>(self + 0x40 + k * 4) + r.real(-0.1f, 0.1f);
    *arena<U>(bird + 0xc4) = (U)r.range(0, 3), *arena<U>(bird + 0xc8) = r.next(), *arena<U>(bird + 0xcc) = r.next(), *arena<U>(bird + 0xd4) = (U)r.range(-1, 2);
}
// a scene
static void pimpernel_lens(Rng &r, U at) { au_floats(r, at, at + 0x40, 3); }
static U __thiscall pimpernel_scene(U self, float *to) { dev_note(0x7004131, self); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static U __thiscall pimpernel_screen(U self, U *to) { dev_note(0x7004132, self); for (U k = 0; k < 6; k++) to[k] = dev_next(); return dev_next(); }
static U __thiscall pimpernel_placed(U self, U which) { h6_note<0x7004133>(self, which); return ic_p(0x14500 + which * 0x40); }
static float *__thiscall pimpernel_corner(U self, float *to) { dev_note(0x6ad560, self), to[0] = (float)(int32_t)(dev_next() % 1200) - 200, to[1] = (float)(int32_t)(dev_next() % 1000) - 200; return to; }
static void pimpernel_window(Rng &r) {
    const U self = IC_SELF;
    rpv_global(0x13d0db8) = ic_p(0x14000), rpv_global(0x12f83f0) = ic_p(0x14300), apt_set(self + 0xd4, (uint8_t)r.range(0, 1));
    rpq_table(0x14000, swift_table(1), {AUV(0xcc, 7004134, AuAt<0x14100>, AuW), {0xb4, (void *)pimpernel_placed}, {0xc0, (void *)pimpernel_screen}, AUV(0x50, 7004135, AuAny, AuW), AUV(0xc4, 7004136, AuAny, AuW, AuIn<6>), AUV(0x34, 7004137, AuAny, AuW), AUV(0xb8, 7004138, AuAny, AuW, AuW, AuIn<16>)});
    rpq_table(0x14100, swift_table(2), {AUV(4, 7004139, AuUpTo<1600>, AuW), AUV(8, 700413a, AuUpTo<1200>, AuW)}), rpq_table(self, swift_table(3), {{0xf8, (void *)pimpernel_scene}, AUV(0xf4, 700413b, AuAny, AuW)});
    for (U w = 0; w < 3; w++) pimpernel_lens(r, 0x14500 + w * 0x40);
    for (U window : {self, 0x14300u}) *arena<float>(window + 0x7c) = r.real(-50, 50), *arena<float>(window + 0x80) = r.real(-50, 50), *arena<float>(window + 0x84) = r.real(window == self ? 51 : 400, 900), *arena<float>(window + 0x88) = r.real(window == self ? 51 : 400, 900);
}
// a leap
static U __thiscall pimpernel_water(U self, const U *from, const U *way, float *off) {
    h6_note<0x944250>(self, from[0], from[1], from[2], way[0], way[1], way[2]);
    if (dev_next() % 4 == 0) return 0;
    return *off = (float)(dev_next() % 1000) * 0.0021f, dev_next() | 1;
}
static void pimpernel_leap(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14010), arena<U>(0x60)[2] = ic_p(0x14020);
    *arena<float>(0x14000) = r.real(0, 12), *arena<U>(0x14010) = ic_p(0x15000), *arena<U>(0x14014) = (U)r.range(0, 60), *arena<U>(0x14020) = (U)r.range(0, 4), *(float *)&rpv_global(0x10f0bf8) = r.real(-12, -7);
    for (U at : {0xc0u, 0xd0u, 0x330u, 0x340u}) au_floats(r, self + at, self + at + 0xc, 3);
    pimpernel_way(r, arena<float>(self + 0xe0)), *(float *)&ic_self(0xf4) = r.real(-2, 2), *(float *)&ic_self(0x104) = r.real(-2, 2), *(float *)&ic_self(0x31c) = r.real(0, 20), ic_self(0x40) = r.next();
    ic_self(0x388) = ic_p(0x14100), ic_self(0x38c) = (U)r.range(0, 12), ic_self(0x390) = (U)r.range(0, 9);
}
// an animal
static U __thiscall pimpernel_near(U self, U thing, U how) { h6_note<0xb63260>(self, thing, how); for (U k = 0; k < 4; k++) *(float *)(uintptr_t)(self + 0x7c + k * 4) = rpx_float() * 0.2f; return dev_next() % 9; }
static void pimpernel_animal(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x14300), *arena<float>(0x64) = r.real(0, 1), arena<U>(0x60)[2] = ic_p(0x14000), au_floats(r, 0x14050, 0x14090, 50), *arena<U>(0x140e4) = ic_p(0x14200), *arena<U>(0x15f2c) = r.next();
    au_floats(r, 0x14300, 0x1430c, r.range(0, 7) ? 3 : 0);
    if (r.range(0, 7) == 0) au_floats(r, 0x14070, 0x1407c, 0);
    for (U at : {0xbdu, 0xbeu, 0xfdu}) apt_set(self + at, (uint8_t)r.range(0, 1));
    au_floats(r, self + 0x90, self + 0x9c, r.range(0, 5) ? 3 : 0), *arena<float>(self + 0x74) = r.real(0, 5);
    const float up[] = {0, 1, 0};
    for (U k = 0; k < 3; k++) *(float *)&rpv_global(0x10f2ea0 + k * 4) = r.range(0, 1) ? up[k] : r.real(-1, 1);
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
            {0x9278d0, pimpernel_ahead, [](void *fn) { const U *a = arena<U>(0x60); const float its = ((float(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); return *(const U *)&its; }, {}, {}, 200000},
            {0xa17a40, pimpernel_bird, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {any, AU(a0f990, PimpernelSo, AuW, AuIn<3>, AuW), {0xbfb0b0, (void *)samphire_swung}, AU(a176b0, AuAny, AuW, AuW, AuOut<3>, AuOut<3>, AuOut<3>), {0xbedac0, (void *)bright_along}}, {}, 200000},
            {0x6ac080, pimpernel_window, nothing, {AUC(402f70, AuAt<0x14200>), AU(694e90, AuAny, AuW, AuIn<4>, AuW), AU(697f90, AuAny, AuW), {0x6ad560, (void *)pimpernel_corner}}, {}, 200000},
            {0x91a5d0, pimpernel_leap, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {AU(417a20, AuAny, AuW, AuW), AUC(436770, AuAt<0x14400>), {0x944250, (void *)pimpernel_water}}, {}, 200000},
            {0xb66290, pimpernel_animal, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {known, AUC(40a090, AuAt<0x15f00>), {0xb63260, (void *)pimpernel_near}, AU(b61800, AuAny, AuW, AuInOut<3>, AuW, BugleRows, AuW), AU(b651d0, AuAny, AuW, AuIn<3>, AuIn<3>, BugleRows, AuIn<3>, AuIn<3>, AuW, AuW, AuW)}, {}, 200000},
        });
    }
#endif
