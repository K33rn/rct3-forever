// Whether a piece of advice is to be said, an animal that goes up to another, how a car moves (forever/src/rewrite/repeats_zzzzzzzr.cpp).
#if EQUIV_PART == 1
// advice
static float __fastcall mullein_share(U what) {
    static const float SHARES[] = {0, 0.0078125f, 0.015625f, 0.03125f, 0.0625f, 0.05f, 0.1f, 0.25f, 0.3f, 0.5f};
    return dev_note(0x49ade0, what), SHARES[dev_next() % 10];
}
static U __fastcall mullein_many(U what) { return dev_note(0x49ad30, what), dev_next() % (what == 0xb4 ? 32 : what == 0xe ? 4 : 8); }
static U __thiscall mullein_older(U self, U age) { return h6_note<0x4cd660>(self, age), dev_next() % 3 ? dev_next() % 9 : 0; }
static float __fastcall mullein_good(U self) { return dev_note(0x4cd6e0, self), (float)(dev_next() % 25 * 5); }
static U __thiscall mullein_asked(U self, U *news) { h6_note<0x7b5010>(self, news[0]); for (U k = 3; k < 7; k++) news[k] = dev_next() % 9 ? dev_next() % 25 + 1 : 0; return dev_next(); }
static U *__fastcall mullein_question(U *news) { dev_note(0xa5a730, 1); for (U k = 0; k < 7; k++) news[k] = k < 3 ? dev_next() : 0; return news; }
static void mullein_advice(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = (U)r.range(0, 0x20), ic_self(0x68) = r.range(0, 2) ? 0 : r.next() & r.next() & r.next(), ic_self(0x7c) = (U)r.range(0, 12), ic_self(0x80) = (U)(r.range(0, 1) ? r.range(0, 2) : r.range(3, 17));
    if (r.range(0, 1)) ic_self(0x7c) = (U)r.range(0, 2);
    rpv_global(0x12f4e4c) = r.next(), rpv_global(0x13ceee8) = r.next(), rpv_global(0x1306194) = aspen_or_none(r, 0x14000), rpv_global(0x1106c54) = aspen_or_none(r, 0x14800), rpv_global(0x1305dd8) = aspen_or_none(r, 0x14900), rpv_global(0x1306cd0) = aspen_or_none(r, 0x14c00);
    for (U at : {0x60u, 0x128u, 0x13cu}) *arena<U>(0x14000 + at) = ic_p(0x14400 + at), *arena<U>(0x14004 + at) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) {
        *arena<float>(0x14460 + k * 4) = r.range(0, 2) ? r.real(0, 3000) : (float)(128 * r.range(0, 12)), *arena<float>(0x14528 + k * 4) = r.range(0, 4) ? r.real(200, 600) : 500, *arena<float>(0x1453c + k * 4) = r.range(0, 4) ? r.real(50, 300) : (float)(r.range(5, 15) * 10);
    }
    *arena<U>(0x14968) = r.range(0, 1) ? r.next() & ~3u : r.next(), *arena<U>(0x14a14) = (U)(r.range(0, 1) ? r.range(0, 30) * 5 : r.range(0, 300));
}
// an animal
static float *__thiscall mullein_place(U self, float *to) {   // (before it, mostly)
    h6_note<0x70040e3>(self);
    float *const its = dev_next() & 1 ? to : arena<float>(0x1d200);
    const float far_off = (float)(dev_next() % 100) / 9, off = dev_next() % 8 ? 0.01f : 0.05f;
    for (U k = 0; k < 3; k++) its[k] = *arena<float>(0x14080 + k * 4) + (*arena<U>(0x74) ? *arena<float>(0x14070 + k * 4) * far_off + rpx_float() * off : 0);
    return its;
}
static U __thiscall mullein_owner(U self, U column, U row) { return h6_note<0x4948d0>(self, column, row), dev_next() % 3 - 1; }
static float __thiscall mullein_height(U self, U column, U row) { return h6_note<0x492ed0>(self, column, row), dev_next() % 5 ? -(float)(dev_next() % 9) : 1.0f; }
static U __fastcall mullein_turned(const U *from, float *to, U time) {
    for (U k = 0; k < 3; k++) dev_note(0xb1c940, from[k]), dev_note(0xb1c940, ((U *)to)[k]);
    const U none = dev_next() % 8;
    for (U k = 0; k < 3; k++) to[k] = none ? rpx_float() : 0;
    return dev_note(0xb1c940, time), dev_next();
}
static void mullein_animal(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), rpv_global(0x13ce968) = 1, rpv_global(0x13ce74c) = 2, *arena<float>(0x60) = r.real(0, 0.5f), *arena<U>(0x64) = ic_p(0x14000), *arena<U>(0x74) = (U)r.range(0, 19);
    au_floats(r, 0x14050, 0x14090, 1), *arena<U>(0x140e4) = ic_p(0x14200), *arena<U>(0x14204) = ic_p(0x14240), *arena<U>(0x14250) = ic_p(0x14280), au_floats(r, 0x14080, 0x1408c, 30);
    const float x = r.real(-1, 1), y = r.real(-1, 1), z = r.real(-1, 1), by = 1 / sqrtf(x * x + y * y + z * z + 0.0001f);
    *arena<float>(0x14070) = x * by, *arena<float>(0x14074) = y * by, *arena<float>(0x14078) = z * by;
    ic_self(0x134) = ic_p(0x14300), bugle_object(r, 0x14300, 0x14400, 0, 1, 0x200, true), *arena<U>(0x14448) = ic_p(0x14480), *arena<U>(0x14490) = 0x400, *arena<U>(0x1441c) = 6, *arena<U>(0x14444) = aspen_or_none(r, 0x14460);
    if (r.range(0, 19) == 0) *arena<U>(0x1430c) = 0;
    apt_set(0x146ac, (uint8_t)(r.range(0, 9) == 0)), apt_set(0x14cac, (uint8_t)(r.range(0, 9) == 0));
    rpq_table(0x14800, swift_table(1), {{8, (void *)mullein_place}, AUV(0x10, 70040e4, AuAny, AuW), {0xc, (void *)&au_this<0x70040e5, AuYes, AuW, AuW, AuW>}});
    const bool waits = r.range(0, 3) == 0;
    *arena<U>(self + 0x118) = ic_p(0x14340), *arena<U>(0x1434c) = ic_p(0x14400), *arena<U>(self + 0x128) = waits || r.range(0, 2) ? ic_p(0x14c00) : 0, apt_set(self + 0x12c, (uint8_t)(waits || r.range(0, 2)));
    *arena<float>(self + 0x148) = waits ? r.range(0, 3) ? r.real(5, 7) : 5.5f : r.real(0, 5), ic_self(0x60) = (U)r.range(0, 3), ic_self(0x110) = (U)(r.range(0, 9) ? r.range(0, 1) : r.range(0, 3));
    if (waits && r.range(0, 3) == 0) *arena<float>(0x60) = 0.5f;
    *arena<float>(self + 0x144) = r.range(0, 3) ? r.real(0, 100) : r.real(170, 190), apt_set(self + 0xc1, (uint8_t)r.range(0, 1)), *arena<float>(self + 0x68) = r.real(0, 2), *arena<float>(0x1428c) = r.range(0, 5) ? r.real(1, 4) : *arena<float>(self + 0x68);
    rpv_global(0x12f468c) = aspen_or_none(r, 0x15000), *arena<U>(0x15008) = 6, *arena<U>(0x15010) = ic_p(0x15100), *arena<U>(0x15030) = ic_p(0x15200);
    for (U k = 0; k < 36; k++) *arena<uint16_t>(0x15100 + k * 2) = (uint16_t)(r.range(0, 2) ? r.next() | 0x280 : r.next()), *arena<float>(0x15200 + k * 4) = r.range(0, 3) ? r.real(-2, 0) : (float)r.range(0, 1);
    *arena<U>(0x15f54) = ic_p(0x15400), apt_set(0x15404, (uint8_t)r.range(4, 6)), apt_set(0x15405, (uint8_t)r.range(4, 6));
    *arena<U>(0x15564) = (U)r.range(4, 6), *arena<U>(0x15568) = (U)r.range(4, 6), *arena<U>(0x1556c) = ic_p(0x16000);
    for (U k = 0; k < 40; k++) *arena<U>(0x16000 + k * 0x18) = (U)r.range(-1, 1);
}
// a car
static void mullein_car(Rng &r) {
    const U self = IC_SELF;
    U *const a = arena<U>(0x60);
    strewn_args(r, 10), nt_handles(), a[0] = ic_p(0x14000), *arena<float>(0x64) = r.range(0, 7) ? r.real(0.001f, 1) : r.real(-1, 0), a[3] = r.next(), *arena<float>(0x70) = r.real(-50, 50), a[5] = ic_p(0x15000), a[6] = ic_p(0x15100), a[7] = ic_p(0x15200);
    if (r.range(0, 19) == 0) a[1] = 0;
    au_floats(r, 0x15100, 0x15130, 1), *arena<U>(0x15130) = (U)r.range(0, 100), *arena<U>(0x147b4) = (U)r.range(-1, 2);
    for (U at : {0xcu, 0xc0u, 0xf0u}) apt_set(self + at, (uint8_t)(r.range(0, 3) != 0));
    au_floats(r, self + 0xd0, self + 0xf0, 50);
    rpv_global(0x10ee444) = r.range(0, 2) ? r.next() : a[1], *(float *)&rpv_global(0x10ee440) = r.real(1, 20);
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
            {0xa5a840, mullein_advice, says_of, {odds, {0xbcdfc0, (void *)bistort_room}, AU(4cd590, AuUpTo<11>, AuW, AuW), AUF(4cd820, AuUpTo<8>, AuW, AuX), AUC(708520, AuAt<0x14000>), AU(4ce790, AuUpTo<9>, AuW), AU(4ce800, AuUpTo<9>, AuW), {0x49ade0, (void *)mullein_share}, {0x49ad30, (void *)mullein_many}, AUC(444090, AuAt<0x14800>), AUF(79c1a0, AuUpTo<300>, AuB, AuX, AuW),
              AUC(6c1da0, AuAt<0x14900>), AU(4cd600, AuUpTo<2>, AuW), {0x4cd6e0, (void *)mullein_good}, {0x4cd660, (void *)mullein_older}, {0xa5a730, (void *)mullein_question}, {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, {0x7b5010, (void *)mullein_asked}, AU(4cd910, AuUpTo<12>, AuW, AuW, AuW), AU(4cd9a0, AuUpTo<12>, AuW, AuW, AuW, AuW),
              AU(b6cd90, AuYes, AuW), AU(b6ce40, AuYes, AuW), AU(b6cbd0, AuUpTo<9>, AuW, AuW, AuW)},
             {0x12f4e4c, 0x13ceee8, 0x1306194, 0x1106c54, 0x1305dd8, 0x1306cd0}, 300000},
            {0xb19e20, mullein_animal, answers_two, {known, along, AU(b66290, AuAny, AuW, AuIn<3>, AuW, AuW, AuW), AUC(40a090, AuAt<0x15f00>), {0x8bcc90, (void *)scabiosa_square}, AUC(491140, AuAt<0x15500>), AUC(494470, AuAt<0x15000>), AU(494920, AuYes, AuW, AuW, AuW), {0x4948d0, (void *)mullein_owner}, {0x492ed0, (void *)mullein_height}, AU(492730, AuYes, AuW, AuW, AuW),
              AU(493200, AuYes, AuW, AuW, AuW, AuW, AuW), {0xb1c940, (void *)mullein_turned}}, {0x13ce968, 0x13ce74c, 0x12f468c}, 150000},
            {0x516e90, mullein_car, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]), 0u; },
             {handle, along, AU(50e6a0, AuAt<0x15400>, AuW, AuX, AuW), {0x4e6410, (void *)escallonia_to}, {0x40f730, (void *)escallonia_unlinked}}, {0x10ee444, 0x10ee440}, 100000},
        });
    }
#endif
