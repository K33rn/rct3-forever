// What goes on in the park, and its waters (forever/src/rewrite/repeats_zzzzzzzzm.cpp).
#if EQUIV_PART == 1
// what goes on
template <U AT, class... A> static U __stdcall restharrow_told(A... a) { (dev_note(AT, a), ...); return dev_next(); }
static U __thiscall restharrow_tune_off(U *self) { dev_note(0x436df0, (U)(uintptr_t)self); if (dev_next() % 4) self[0x35c / 4] = 0; return dev_next(); }
static U __thiscall restharrow_tune_on(U *self, U sounds) { h6_note<0x439c90>((U)(uintptr_t)self, sounds); if (dev_next() % 4) self[0x35c / 4] = ic_p(0x14300 + dev_next() % 4 * 0x40); return dev_next(); }
static U __fastcall restharrow_rides(U self) { return dev_note(0x437a10, self), dev_next() % 40; }
static constexpr U RESTHARROW_TIMED[] = {0x11057d0, 0x1104a30, 0x1105ea8, 0x1103ff0, 0x1103c88, 0x1106578};
static void restharrow_time(Rng &r) {
    strewn_args(r, 1), nt_handles(), betony_grid(r, 1), *arena<float>(0x60) = r.range(0, 5) ? (float)r.real(0, 2) : 0.0f;
    for (const U its : RESTHARROW_TIMED) sainfoin_timed(r, its);
    *arena<U>(0x14070) = (U)r.range(0, 0x15), *arena<U>(0x1406c) = (U)(r.range(0, 3) == 0), *arena<float>(0x106e8) = 0;
    *arena<float>(IC_SELF + 0x2e8) = r.range(0, 1) ? (float)r.real(0, 9) : 0.0f, *(float *)0x10eda7c = (float)r.real(0, 9);
    ic_self(0x308) = aspen_or_none(r, 0x14100), ic_self(0x1a4) = (U)r.range(0, 1), ic_self(0xc8) = ic_p(0x14140), ic_self(0xcc) = ic_p(0x14178), ic_self(0x2dc) = (U)r.range(0, 3);
    rpq_table(0x14140, swift_table(0), {AUV(8, 7004218, AuAny, AuW, AuX)}), rpq_table(0x14180, swift_table(1), {AUV(8, 7004219, AuAny, AuW, AuX)}), rpq_table(0x14504, swift_table(2), {AUV(0, 7004220, AuAny, AuW, AuX)});
    ic_self(0x160) = (U)r.range(0, 31), ic_self(0x164) = ic_self(0x160) + (U)r.range(0, 4) & 31;
    for (U k = 0; k < 32; k++) ic_self(0xe0 + k * 4) = r.range(0, 7) ? r.next() | 1 : 0;
    ic_self(0x1b8) = aspen_or_none(r, 0x141a0), ic_self(0x1b0) = aspen_or_none(r, 0x141c0);
    const U many = (U)r.range(0, 4);
    ic_self(0x350) = ic_p(0x14200), ic_self(0x354) = many, ic_self(0x358) = many ? (U)r.range(0, (int)many - 1) : 0;
    for (U k = 0; k < 5; k++) *arena<U>(0x14200 + k * 4) = ic_p(0x14300 + k * 0x40), *arena<U>(0x14324 + k * 0x40) = (U)r.range(1, 3);
    if (r.range(0, 2) == 0) *arena<U>(0x14200 + (U)r.range(0, 3) * 4) = 0;
    ic_self(0x35c) = r.range(0, 2) ? ic_p(0x14300 + (U)r.range(0, 4) * 0x40) : 0, ic_self(0x360) = r.range(0, 2) ? ic_p(0x14300 + (U)r.range(0, 4) * 0x40) : 0;
    rpv_global(0x1103c78) = (U)r.range(0, 1), rpv_global(0x10ec73c) = (U)r.range(0, 1), rpv_global(0x1341c54) = (U)r.range(0, 1), rpv_global(0x10edca0) = (U)(r.range(0, 3) == 0), *(float *)0x10ec744 = (float)r.real(0, 30), *(float *)0x10ec740 = (float)r.real(0, 9), rpv_global(0x10edad0) = (U)(r.range(0, 4) == 0);
    rpv_global(0x13d0d84) = r.next(), rpv_global(0x12f83f0) = r.next(), rpv_global(0x12f5770) = r.next(), rpv_global(0x13d0db8) = ic_p(0x14580), rpv_global(0x13d321c) = 0;
    *arena<U>(0x14554) = (U)(r.range(0, 4) == 0), rpv_global(0x1306194) = aspen_or_none(r, 0x14600), *arena<U>(0x1465c) = r.next() | (U)(r.range(0, 4) != 0), *arena<U>(0x14660) = ic_p(0x14800), *arena<U>(0x14664) = (U)r.range(0, 3), *arena<U>(0x14714) = ic_p(0x14810), *arena<U>(0x14718) = (U)r.range(0, 3), *arena<U>(0x14750) = ic_p(0x14820), *arena<U>(0x14754) = (U)r.range(0, 3), *arena<float>(0x14778) = (float)r.real(0, 9);
    au_floats(r, 0x14800, 0x14810, 300), au_floats(r, 0x14810, 0x14820, 500), au_floats(r, 0x14820, 0x14830, 90);
    rpv_global(0x1306c68) = aspen_or_none(r, 0x14900), rpv_global(0x12f5798) = aspen_or_none(r, 0x14940);
    rpv_global(0x13429a8) = aspen_or_none(r, 0x15800), *arena<U>(0x15848) = r.range(0, 3) ? r.range(0, 1) ? ic_p(0x15a00) : 0 : ic_p(0x15000), au_floats(r, 0x15b60, 0x15b6c, r.range(0, 2) ? 250 : 20);
    rpq_table(0x14c00, swift_table(3), {AUV(0x3c, 7004221, AuAny, AuW, AuOut<1>, AuOut<1>)});
}
// waters
static void restharrow_all(U at, const void *from, U words) { U h = 0x811c9dc5; for (U k = 0; k < words; k++) h = (h ^ ((const U *)from)[k]) * 0x1000193, h ^= h >> 15; dev_note(at, h); }
static U __thiscall restharrow_seen(U *to, const U *from) {
    if ((U)(uintptr_t)from != 0x1400160) return restharrow_all(0xcd7d01, from, 0x6c), memcpy(to, from, 0x1b0), (U)(uintptr_t)to;
    dev_note(0xcd7d00, 0x1400160);
    for (U k = 0; k < 0x6c; k++) ((float *)to)[k] = rpx_float() / 40;
    to[0x69] = dev_next();
    return (U)(uintptr_t)to;
}
static U __thiscall restharrow_same(U *to, const U *from) { restharrow_all(0xcd6850, from, 0x6c); if ((U)(uintptr_t)to == 0x1400160) dev_note(0xcd6851, 1); else memcpy(to, from, 0x1b0); return dev_next(); }
static U __thiscall restharrow_pose(const U *camera, U) { return restharrow_all(0xcd78a0, camera + 0x48, 0x24), ic_p(0x14f00 + dev_next() % 2 * 0x40); }
static U __thiscall restharrow_ready(U *camera) { restharrow_all(0xcd75c0, camera, 0x6c); for (U k = 0; k < 16; k++) camera[0x38 + k] = dev_next(); return dev_next(); }
static U __thiscall restharrow_placed(U self, U which, const void *how) { h6_note<7004222>(self, which); if (which == 2) restharrow_all(7004222, how, 16); else dev_note(7004222, (U)(uintptr_t)how); return dev_next(); }
static U __thiscall restharrow_along(float *its, const float *along, const float *up) { dev_note(0xbedac0, (U)(along - its)), dev_note(0xbedac0, (U)(up - its)); for (U k = 0; k < 12; k++) dev_note(0xbedac1, ((U *)its)[k]); for (U k = 0; k < 12; k++) if (k % 4 != 3) its[k] = rpx_float(); return dev_next(); }
static void restharrow_side(U at, float *its, int way) { dev_note(at, *(U *)its), *its = (float)((int)(dev_next() % 48) - 12) * way / 24; }
static U __thiscall restharrow_falls_in(U self, const U *camera, float *a, float *b, float *c, float *d) { dev_note(0x941c00, self), restharrow_all(0x941c00, camera, 0x6c), restharrow_side(0x941c01, a, -1), restharrow_side(0x941c01, b, -1), restharrow_side(0x941c01, c, 1), restharrow_side(0x941c01, d, 1); return dev_next(); }
static U __thiscall restharrow_water_in(U self, U least, U most, U level, const U *camera, float *a, float *b, float *c, float *d) { h6_note<0x93df70>(self, least, most, level), restharrow_all(0x93df70, camera, 0x6c), restharrow_side(0x93df71, a, -1), restharrow_side(0x93df71, b, -1), restharrow_side(0x93df71, c, 1), restharrow_side(0x93df71, d, 1); return dev_next(); }
static U __thiscall restharrow_settings(U *to, U from) { dev_note(0x47de90, from); for (U k = 0; k < 6; k++) to[k] = dev_next(); ((float *)to)[6] = rpx_float(); return (U)(uintptr_t)to; }
static void restharrow_waters(Rng &r) {
    static const float LEVELS[] = {0, 1.5f, 3.3f, -2.7f};
    strewn_args(r, 0);
    const U first = (U)r.range(0, 1), many = (U)r.range(0, 4), gone = (U)r.range(0, 2);
    ic_self(0x64) = ic_p(0x14000), ic_self(0x7c) = first, ic_self(0x80) = first + many, ic_self(0x74) = gone, ic_self(0x68) = gone + many;
    for (U k = 0; k < 6; k++) {
        const U its = 0x14200 + k * 0x80;
        *arena<U>(0x14000 + k * 4) = r.range(0, 5) ? ic_p(its) : 0;
        *arena<U>(its + 0x20) = r.range(0, 2) ? r.next() | 1 : 0, *arena<U>(its + 0x2c) = r.next() & ~(r.range(0, 1) ? 0 : 0xffu), *arena<float>(its + 0x30) = LEVELS[r.range(0, 3)], *arena<float>(its + 0x74) = (float)r.real(-2, 9);
    }
    ic_self(0xa8) = aspen_or_none(r, 0x14100), ic_self(0xac) = aspen_or_none(r, 0x14140), ic_self(0xb0) = aspen_or_none(r, 0x14180);
    for (const U its : {0x14114, 0x14118, 0x14154, 0x14158}) *arena<float>(its) = (float)r.real(r.range(0, 9) ? 90 : -1, 900);
    rpq_table(0x14700, swift_table(0), {AUV(0x34, 7004223, AuAny, AuW), AUV(0x44, 7004224, AuAny, AuW, AuW), AUV(0x50, 7004225, AuAny, AuW), {0xb8, (void *)restharrow_placed}, AUV(0xc4, 7004226, AuAny, AuW, AuIn<6>)});
    rpv_global(0x13d0db8) = ic_p(0x14700), rpv_global(0x12f018c) = ic_p(0x14800), rpv_global(0x133b4cc) = r.next(), rpv_global(0x133a2c8) = r.next(), rpv_global(0x10edb00) = (U)(r.range(0, 2) != 0), rpv_global(0x10f0c68) = (U)r.range(0, 1);
    for (const U its : {0x10edb08, 0x10edb10, 0x10edb18, 0x10edb20, 0x10edd28}) rpv_global(its) = (U)r.range(0, 1);
    rpv_global(0x133a348) = r.next();
    for (U k = 0; k < 10; k++) rpv_global(0x133a320 + k * 4) = r.next();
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
            {0x43d940, restharrow_time, [](void *fn) { return ((void(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)), 0u; }, wordy_texts({BETONY_LAND, AUC(440fd0, AuAt<0x14000>), AUC(a63450, AuAt<0x15800>), AUC(708520, AuAt<0x14600>), AUC(40e800, AuAt<0x14540>), AUC(5435a0, AuAt<0x14500>), AUC(85bc70, AuAny), AUC(4571b0, AuNo), {0x4363d0, (void *)broom_time}, {0x475180, (void *)rpj_chance}, AUC(79c950, AuAny), AUC(79cb60, AuAny), AUC(47cdd0, AuAny), AUC(476a30, AuAny), AU(800860, AuAny, AuW), AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), AU(438140, AuAny, AuW), AU(440ea0, AuAny, AuW), AU(437de0, AuAny, AuW), AU(475d50, AuAny, AuW), AU(7a9a80, AuAny, AuW), AU(436eb0, AuAny, AuW, AuW), AU(bd2d70, AuAny, AuW, AuW), AU(46b8b0, AuAny, AuW, AuW), AU(438040, AuAny, AuW, AuW), AU(475cb0, AuAny, AuW, AuW), AU(475d00, AuAny, AuW, AuW), AU(4756e0, AuAny, AuW, AuW), AU(61fd30, AuAny, AuW, AuW), AU(85a550, AuAny, AuW, AuW), AU(440bf0, AuAny, AuW, AuW, AuW), AU(43ffb0, AuNo, AuW, AuW), AU(617f40, AuAny, AuW, AuW, AuW), AU(cdb780, AuAny, AuX), AU(cdb7b0, AuAny, AuX, AuW, AuW), AU(6af3e0, AuAny, AuW, AuIn<1>, AuW), AUF(4797b0, AuAny, AuW, AuB), AUF(639ec0, AuAny, AuW, AuB), AUF(781da0, AuAny, AuW, AuX), AUF(98ae10, AuNo, AuB, AuX), {0x437a10, (void *)restharrow_rides}, {0x436df0, (void *)restharrow_tune_off}, {0x439c90, (void *)restharrow_tune_on}, {0x475260, (void *)&restharrow_told<0x475260, U, U>}, {0xce5850, (void *)&restharrow_told<0xce5850, U>}, {0x476790, (void *)&restharrow_told<0x476790, U>}, {0x7a70a0, (void *)&vervain_made<0x7a70a0, 0x1306c68, 0x14900, U, U, U>}, {0x61e450, (void *)&vervain_made<0x61e450, 0x12f5798, 0x14940, U, U, U>}}), {0x13d321c, 0x1103c78, 0x10ec73c, 0x1341c54, 0x10edca0, 0x10ec744, 0x10ec740, 0x10edad0, 0x1306194, 0x1306c68, 0x12f5798, 0x13429a8, 0x1311650, 0x13d0db8, 0x13d0d84, 0x12f83f0, 0x12f5770, 0x10eda7c, 0x12f0058, 0x11057d8, 0x11057dc, 0x11057e0, 0x11057e4, 0x1105af8, 0x1105b00, 0x1105b04, 0x1105b20, 0x1105b24, 0x1104a38, 0x1104a3c, 0x1104a40, 0x1104a44, 0x1104d58, 0x1104d60, 0x1104d64, 0x1104d80, 0x1104d84, 0x1105eb0, 0x1105eb4, 0x1105eb8, 0x1105ebc, 0x11061d0, 0x11061d8, 0x11061dc, 0x11061f8, 0x11061fc, 0x1103ff8, 0x1103ffc, 0x1104000, 0x1104004, 0x1104318, 0x1104320, 0x1104324, 0x1104340, 0x1104344, 0x1103c90, 0x1103c94, 0x1103c98, 0x1103c9c, 0x1103fb0, 0x1103fb8, 0x1103fbc, 0x1103fd8, 0x1103fdc, 0x1106580, 0x1106584, 0x1106588, 0x110658c, 0x11068a0, 0x11068a8, 0x11068ac, 0x11068c8, 0x11068cc}, 60000},
            {0x9447b0, restharrow_waters, nothing, {AU(95dc50, AuMaybe<0x141c0>, AuW), AU(958c50, AuNo, AuW), AU(911be0, AuFloat, AuW), AU(912150, AuAny, AuW), AU(90dea0, AuAny, AuW), AU(910380, AuAny, AuW), AU(958940, AuAny, AuW), AU(9122a0, AuAny, AuW, AuW), AU(912340, AuAny, AuW, AuW), AU(9640f0, AuAny, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW), AU(90c7d0, AuAny, AuW, AuX, AuW, AuW), AU(90cae0, AuAny, AuW, AuX, AuW, AuW), AU(480f80, AuAny, AuW, AuX, AuIn<7>), AU(958c90, AuAny, AuW, AuX, AuW, AuIn<4>, AuW), {0xcd7d00, (void *)restharrow_seen}, {0xcd6850, (void *)restharrow_same}, {0xcd78a0, (void *)restharrow_pose}, {0xcd75c0, (void *)restharrow_ready}, {0xbedac0, (void *)restharrow_along}, {0x941c00, (void *)restharrow_falls_in}, {0x93df70, (void *)restharrow_water_in}, {0x47de90, (void *)restharrow_settings}}, {0x133a2c8, 0x10edb00, 0x10edb08, 0x10edb10, 0x10edb18, 0x10edb20, 0x10edd28, 0x10f0c68, 0x133a348, 0x133b4cc, 0x12f018c, 0x13d0db8, 0x133a320, 0x133a324, 0x133a328, 0x133a32c, 0x133a330, 0x133a334, 0x133a338, 0x133a33c, 0x133a340, 0x133a344}, 60000},
        });
    }
#endif
