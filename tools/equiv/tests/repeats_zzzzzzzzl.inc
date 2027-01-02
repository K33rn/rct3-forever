// A frame, and the way from goal to goal (forever/src/rewrite/repeats_zzzzzzzzl.cpp).
#if EQUIV_PART == 1
// a frame
template <U AT, U KEEPS, U THERE, class... A> static U __thiscall vervain_made(U room, A... a) { h6_note<AT>(room), (dev_note(AT, a), ...), rpv_global(KEEPS) = ic_p(THERE); return room; }
static U __thiscall vervain_camera(uint8_t *to, U from) { h6_note<0xcd7d00>(from); for (U k = 0; k < 0x1b0; k += 4) *(U *)(to + k) = dev_next(); return (U)(uintptr_t)to; }
static U __thiscall vervain_ready(uint8_t *camera) { dev_note(0xcd75c0, camera[0x1a4]), dev_note(0xcd75c1, camera[0x1a6]), dev_note(0xcd75c2, camera[0x1a5]); for (U k = 0xe0; k < 0x120; k += 4) *(U *)(camera + k) = dev_next(); return dev_next(); }
static constexpr U VERVAIN_TIMED[] = {0x1104d98, 0x1105b40, 0x1104358, 0x11068e0, 0x1105100, 0x1106210, 0x11046c0};
static constexpr U VERVAIN_THINGS[] = {0x12f46a4, 0x13064e8, 0x1106cf8, 0x12f4e4c, 0x1305e20, 0x13d01e8, 0x1341838, 0x13422c0, 0x13d0e34, 0x13070f8, 0x13d316c, 0x13d3210, 0x13d3214, 0x13d3190, 0x13d320c, 0x10ec710};
static void vervain_frame(Rng &r) {
    static const U STATES[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa, 0xb, 0xd, 0xf, 0x12, 0x13, 0x14, 6, 7, 9};
    strewn_args(r, 0), nt_handles(), betony_grid(r, 1);
    for (const U its : VERVAIN_TIMED) sainfoin_timed(r, its);
    for (const U its : VERVAIN_THINGS) rpv_global(its) = r.next();
    *arena<U>(0x15600) = 0x00656d61;
    *arena<U>(0x14070) = STATES[r.range(0, 19)];
    ic_self(0x50) = ic_p(0x14100), ic_self(0xc8) = ic_p(0x14340), ic_self(0x1b8) = r.range(0, 3) ? 0 : ic_p(0x14400), ic_self(0x1b0) = r.range(0, 3) ? 0 : ic_p(0x14440), ic_self(0x1cc) = ic_p(0x14480), ic_self(0x2e4) = aspen_or_none(r, 0x14300);
    ic_self(0x2d4) = (U)r.range(0, 64), ic_self(0x2d8) = (U)r.range(0, 64), au_floats(r, IC_SELF + 0x1d0, IC_SELF + 0x2d4, 90);
    rpq_table(0x14100, swift_table(0), {AUV(0x2c, 7004201, AuAny, AuW), AUV(0x30, 7004202, AuAny, AuW), AUV(0x34, 7004203, AuAny, AuW), AUV(0x50, 7004204, AuAny, AuW), AUV(0x54, 7004205, AuAny, AuW), AUV(0x58, 7004206, AuAny, AuW, AuW), AUV(0x6c, 7004207, AuAny, AuW, AuW, AuW), AUV(0xa4, 7004208, AuAny, AuW, AuW, AuW), AUV(0xac, 7004209, AuAny, AuW, AuW, AuW), AUV(0xb8, 7004210, AuAny, AuW, AuW, AuIn<16>), AUV(0xc0, 7004211, AuAny, AuW, AuOutW<4>)});
    rpq_table(0x14200, swift_table(1), {AUV(0xf4, 7004212, AuAny, AuW)}), rpq_table(0x14300, swift_table(2), {AUV(0, 7004213, AuAny, AuW, AuW)}), rpq_table(0x14340, swift_table(3), {AUV(4, 7004214, AuAny, AuW)}), rpq_table(0x14a00, swift_table(4), {AUV(0x1c, 7004215, AuAny, AuW)});
    *arena<U>(0x14304) = r.next() & ~0xffu | (U)r.range(0, 1), *arena<U>(0x1a880) = (U)r.range(0, 1), *arena<U>(0x1a7dc) = (U)r.range(0, 1), rpv_global(0x12f83f0) = ic_p(0x14200);
    rpv_global(0x12f4618) = ic_p(0x144c0), *arena<U>(0x144cc) = (U)r.range(0, 1), rpv_global(0x12f018c) = ic_p(0x14500), rpv_global(0x13d2ebc) = ic_p(0x14580), au_floats(r, 0x145a4, 0x145ac, 9);
    rpv_global(0x1306cd0) = aspen_or_none(r, 0x14600), *arena<U>(0x1463c) = (U)r.range(0, 1), rpv_global(0x133a270) = aspen_or_none(r, 0x14700), rpv_global(0x1313c60) = aspen_or_none(r, 0x148c0), rpv_global(0x1103c1c) = aspen_or_none(r, 0x14980), rpv_global(0x1106d8c) = aspen_or_none(r, 0x14940);
    rpv_global(0x1341930) = aspen_or_none(r, 0x14a00), rpv_global(0x13429a8) = aspen_or_none(r, 0x14a40), *arena<U>(0x14a88) = aspen_or_none(r, 0x15400), rpv_global(0x1103b6c) = ic_p(0x15000);
    rpv_global(0x1103c80) = (U)r.range(0, 2);
    for (U k = 0; k < 3; k++) rpv_global(0x10ec714 + k * 4) = r.next();
    rpv_global(0x10ec70c) = (U)r.range(0, 1) | (U)r.range(0, 1) << 8, rpv_global(0x12f8438) = (U)r.range(0, 1), rpv_global(0x1103c7c) = r.next(), rpv_global(0x1103c64) = (U)r.range(0, 1), rpv_global(0x1103c60) = (U)r.range(0, 1) | (U)r.range(0, 1) << 8, rpv_global(0x1103c5c) = (U)r.range(0, 1);
    rpv_global(0x12f503c) = r.range(0, 3) == 0, rpv_global(0x12f4654) = r.range(0, 1) ? r.next() | 1 : 0, rpv_global(0x13fe0f4) = (U)r.range(0, 4);
}
// a way
static U __thiscall vervain_piece(U self, U which) { return h6_note<0x5316a0>(self, which), which == 2 ? 0 : ic_p(0x14c00); }   // (the same when asked again)
struct VervainWhich { typedef U T; static U out(U) { const U v = dev_next(); return v % 4 ? v % 3 : ~0u; } };
template <U AT> static U __thiscall vervain_stood(U self, U) { h6_note<AT>(self); float *const to = arena<float>(0x14f00 + dev_next() % 2 * 0x10); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return (U)(uintptr_t)to; }
static void vervain_ends(U at, const U *ends) { dev_note(at, ends[0]), dev_note(at, ends[1]), dev_note(at, ends[2] & 0xffffff), dev_note(at, ends[3] & 0xffff); }
static U __thiscall vervain_walk(U self, const U *ends, U, U how, U a, U b) { h6_note<0x7e8ca0>(self, how, a, b), vervain_ends(0x7e8ca0, ends); const U v = dev_next(); return (v & ~0xffu) | (v >> 9 & 1); }
static U __thiscall vervain_rides(U self, const U *ends, U *list, U a, U b, U c, U d, U e) {
    h6_note<0x7e8e40>(self, a, b, c, d, e), vervain_ends(0x7e8e40, ends), dev_note(0x7e8e41, list[0]), dev_note(0x7e8e41, list[1]);
    const U v = dev_next();
    if (v % 8) *arena<U>(0x15000) = list[1] = dev_next() % 5, list[0] = ic_p(0x15004);
    return (v & ~0xffu) | (v % 7 != 0);
}
static void vervain_route(Rng &r) {
    static const U KINDS[] = {1, 1, 2, 3, 5, 6, 7, 8, 9, 9, 0, 4, 10};
    strewn_args(r, 1), nt_handles(), ic_self(0x64) = aspen_or_none(r, 0x14280), ic_self(0x68) = aspen_or_none(r, 0x14300), rpq_table(0x14300, swift_table(0), {AUV(0, 7004216, AuAny, AuW, AuW)}), rpq_table(0x14b00, swift_table(1), {AUV(0x68, 7004217, AuMaybe<0x14b40>, AuW, AuW)});
    const U many = (U)r.range(0, 5);
    *arena<U>(0x60) = (U)r.range(-1, 5), ic_self(0x40) = (U)((int)many + r.range(-2, 1)), ic_self(0x4c) = ic_p(0x14000);
    for (U k = 0; k <= many; k++) {
        *arena<U>(0x14000 + k * 0x10) = k < many ? ic_p(0x14010 + k * 0x10) : 0, *arena<U>(0x14008 + k * 0x10) = ic_p(0x14100 + k * 0x20);
        *arena<U>(0x14104 + k * 0x20) = ic_p(0x14200 + k * 0x10), *arena<U>(0x14114 + k * 0x20) = KINDS[r.range(0, 12)];
    }
    rpv_global(0x130b5c8) = 1, rsr_ref(r, 0x14c98, ic_p(0x14d00), 1, 0x15300), au_floats(r, 0x14e20, 0x14e2c, 9), au_floats(r, 0x14f20, 0x14f2c, 9);
    for (U k = 0; k < 3; k++) rpv_global(0x13d29c0 + k * 4) = h6_v(r.real(-9, 9));
    rpv_global(0x10ef604) = r.next(), rpv_global(0x10ef608) = r.next(), rpv_global(0x1309e20) = aspen_or_none(r, 0x14f80);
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
            {0x43caa0, vervain_frame, nothing, wordy_texts({BETONY_LAND, AUC(440fd0, AuAt<0x14000>), AUC(9ead70, AuAt<0x14a00>), AUC(a63450, AuAt<0x14a40>), {0x4363d0, (void *)broom_time}, AUC(512410, AuAny), AUC(471d10, AuAny), AUC(425920, AuAny), AUC(8ea330, AuAny), AUC(cc2360, AuAny), AUC(882660, AuAny), AUC(7048e0, AuAny), AUC(436030, AuAny), AUC(5435a0, AuAny), AUC(481560, AuAny), AUC(5f78e0, AuAny), AUC(435850, AuAny), AUC(49ed40, AuAny), AUC(685530, AuAny), AUC(496ba0, AuAny), AUC(cd6560, AuAny), AUC(841750, AuAny), AUC(47c840, AuAny), AUC(5106f0, AuAny), AUC(496b30, AuAny), AU(800860, AuAny, AuW), AU(512550, AuAny, AuW), AU(473f30, AuAny, AuW), AU(425d40, AuAny, AuW), AU(47e0d0, AuAny, AuW), AU(9df140, AuAny, AuW), AU(8ee760, AuAny, AuW), AU(454ee0, AuAny, AuW), AU(9fe290, AuAny, AuW), AU(704160, AuAny, AuW), AU(436c00, AuAny, AuW), AU(6a3c00, AuAny, AuW), AU(43aeb0, AuAny, AuW), AU(9fcaf0, AuAny, AuW), AU(436d50, AuAny, AuW), AU(9447b0, AuAny, AuW), AU(4988c0, AuAny, AuW), AU(812650, AuAny, AuW), AU(426130, AuAny, AuW), AU(480e40, AuAny, AuW), AU(53c550, AuAny, AuW), AU(4824b0, AuAny, AuW), AU(7523e0, AuAny, AuW), AU(429fc0, AuAny, AuW), AU(a62ea0, AuAny, AuW), AU(44c5f0, AuAny, AuW), AU(433dd0, AuAny, AuW), AU(43a7e0, AuAny, AuW), AU(48d9b0, AuAny, AuW), AU(cd65a0, AuAny, AuW), AU(9e88b0, AuAny, AuW), AU(4cd2b0, AuAny, AuW), AU(7b5260, AuAny, AuW), AU(8417e0, AuAny, AuW), AU(427950, AuAny, AuW), AU(8dca40, AuAny, AuW), AU(6c85f0, AuAny, AuW), AU(8fd240, AuAny, AuW), AU(b91490, AuAny, AuW), AU(470160, AuAny, AuW), AU(437960, AuAny, AuW), AU(468850, AuAny, AuW), AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), AU(440010, AuAt<0x15600>, AuW), AU(454b20, AuAt<0x15500>, AuW, AuW), AU(4261f0, AuAt<0x15200>, AuW, AuX), AU(9fc8f0, AuAny, AuW, AuW), AU(436b40, AuAny, AuW, AuW), AU(9fc960, AuAny, AuW, AuW, AuW), AU(9fc980, AuAny, AuW, AuW), AU(7b28e0, AuAny, AuW, AuW), AU(a0bd80, AuAny, AuW, AuW), {0xcd7d00, (void *)vervain_camera}, {0xcd75c0, (void *)vervain_ready}, AU(cd6850, AuAny, AuW, AuW), AU(8bc480, AuNo, AuW), AU(430010, AuFirst, AuW, AuW, AuW, AuW), AU(626b90, AuAny, AuW, AuW), {0x496c60, (void *)eyebright_line}, {0x7b6180, (void *)&vervain_made<0x7b6180, 0x1306cd0, 0x14600, U>}, {0x947720, (void *)&vervain_made<0x947720, 0x133a270, 0x14700, U, U, U>}, {0x8dd190, (void *)&vervain_made<0x8dd190, 0x1313c60, 0x148c0, U, U, U>}}), {0x12f46a4, 0x13064e8, 0x1106cf8, 0x12f4e4c, 0x1305e20, 0x13d01e8, 0x1341838, 0x13422c0, 0x13d0e34, 0x13070f8, 0x13d316c, 0x13d3210, 0x13d3214, 0x13d3190, 0x13d320c, 0x10ec710, 0x12f83f0, 0x12f4618, 0x12f018c, 0x13d2ebc, 0x1306cd0, 0x133a270, 0x1313c60, 0x1103c1c, 0x1106d8c, 0x1341930, 0x13429a8, 0x1103b6c, 0x1103c80, 0x10ec714, 0x10ec718, 0x10ec71c, 0x10ec70c, 0x12f8438, 0x1103c7c, 0x1103c64, 0x1103c60, 0x1103c5c, 0x12f503c, 0x12f4654, 0x13fe0f4, 0x1311650, 0x12f0058, 0x1104da0, 0x1104da4, 0x1104da8, 0x1104dac, 0x11050c0, 0x11050c8, 0x11050cc, 0x11050e8, 0x11050ec, 0x1105b48, 0x1105b4c, 0x1105b50, 0x1105b54, 0x1105e68, 0x1105e70, 0x1105e74, 0x1105e90, 0x1105e94, 0x1104360, 0x1104364, 0x1104368, 0x110436c, 0x1104680, 0x1104688, 0x110468c, 0x11046a8, 0x11046ac, 0x11068e8, 0x11068ec, 0x11068f0, 0x11068f4, 0x1106c08, 0x1106c10, 0x1106c14, 0x1106c30, 0x1106c34, 0x1105108, 0x110510c, 0x1105110, 0x1105114, 0x1105428, 0x1105430, 0x1105434, 0x1105450, 0x1105454, 0x1106218, 0x110621c, 0x1106220, 0x1106224, 0x1106538, 0x1106540, 0x1106544, 0x1106560, 0x1106564, 0x11046c8, 0x11046cc, 0x11046d0, 0x11046d4, 0x11049e8, 0x11049f0, 0x11049f4, 0x1104a10, 0x1104a14}, 60000},
            {0x6fe280, vervain_route, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, wordy_texts({AU(435790, AuAny, AuW), AU(435140, AuFirst, AuW), AU(6fdf10, AuAny, AuW), AU(6f2740, AuMaybe<0x14b80>, AuW), AU(786a40, AuAny, AuW), AU(4bd9d0, AuAt<0x14b00>, AuW), AU(436660, AuAny, AuW), AU(49ac80, AuAny, AuW), AU(6fc810, AuMaybe<0x14bc0>, AuW), AU(6f0c40, AuAny, AuW), AU(7089e0, AuMaybe<0x14be0>, AuW), AU(827f40, AuMaybe<0x14c40>, AuW), AU(7e6ea0, AuFirst, AuW), AU(49e530, AuFirst, AuW, AuW), AUC(786ed0, AuMaybe<0x14ba0>), {0x726930, (void *)&vervain_stood<0x726930>}, {0x4bb540, (void *)&vervain_stood<0x4bb540>}, AU(bae8e0, AuAny, AuW, AuW, AuInOut<16>), AU(49ed70, AuAny, AuW, AuIn<3>, AuW), AU(4bf1f0, VervainWhich, AuW, AuIn<3>, AuW), {0x5316a0, (void *)vervain_piece}, AU(843c30, AuAny, AuW, AuOut<3>), AU(41b040, AuAt<0x14d00>, AuW), AU(531ba0, AuMaybe<0x14c60>, AuW, AuW), AU(531a80, AuMaybe<0x14c80>, AuW, AuW), AU(483f00, AuAt<0x14b00>, AuW), AU(7e50e0, AuAny, AuX), AU(7e5100, AuAny, AuX), {0x7e8ca0, (void *)vervain_walk}, {0x7e8e40, (void *)vervain_rides}, AU(4355e0, AuAny, AuW, AuX, AuB, AuB), AU(7e5280, AuMaybe<0x14e80>, AuW), AU(7e52d0, AuMaybe<0x14ec0>, AuW), {0xddcf39, (void *)keen_each_ended}}), {0x130b5c8, 0x13d29c0, 0x13d29c4, 0x13d29c8, 0x10ef604, 0x10ef608, 0x1309e20}, 60000},
        });
    }
#endif
