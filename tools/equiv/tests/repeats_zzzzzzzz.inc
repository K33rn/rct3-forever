// A swimmer, what is in the way, a picture's corners, upright again, the wet ones, an animal's errand (forever/src/rewrite/repeats_zzzzzzzz.cpp).
#if EQUIV_PART == 1
// a swimmer
static float __thiscall saxifrage_clear(U self, const U *place) {
    h6_note<0x7c53e0>(self, place[0], place[1], place[2]);
    const U how = *arena<U>(0x14100);
    return how == 0 || (how == 1 && dev_next() % 3 == 0) ? 0.0f : 1.5f;
}
static void saxifrage_swims(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 2), *arena<float>(0x60) = r.range(0, 5) ? r.real(0.1f, 1) : r.real(0.1f, 9), *arena<U>(0x64) = ic_p(0x14000), au_floats(r, 0x14000, 0x1400c, 90), *arena<U>(0x14100) = (U)r.range(0, 2);
    rpq_table(self, swift_table(1), {AUV(0x98, 700413c, PimpernelSo, AuW)}), rpv_global(0x133b4cc) = r.next();
    *(float *)&ic_self(0x3a0) = r.real(0, 181), *(float *)&ic_self(0x3a4) = r.real(-9, 9), *(float *)&ic_self(0x3a8) = r.real(0, 9), *(float *)&ic_self(0x3bc) = r.real(0, 0.9f);
    const float is = r.real(-3.1f, 3.1f), to = is + (r.range(0, 2) ? r.real(-3, 3) : r.real(-0.2f, 0.2f));   // (never quite the opposite way: the library would report an angle of less than -1)
    *(float *)&ic_self(0x3ac) = sinf(is), *(float *)&ic_self(0x3b0) = cosf(is), *(float *)&ic_self(0x3b4) = sinf(to), *(float *)&ic_self(0x3b8) = cosf(to);
}
// what is in the way
static U __thiscall saxifrage_box(U model, float *least, float *most) {
    dev_note(0x865410, model);
    for (U k = 0; k < 3; k++) least[k] = (float)(dev_next() % 100) * 0.1f - 9, most[k] = least[k] + (float)(dev_next() % 100) * 0.2f;
    return dev_next();
}
static U __thiscall saxifrage_pose(U self, U end, float *pose) { h6_note<0x847530>(self, end & 0xff), pose[5] = rpx_float(); return dev_next(); }
static void saxifrage_taken(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 2), au_floats(r, 0x60, 0x68, 6), nt_handles(), rpv_global(0x130b5c8) = 1;
    ic_self(0x23c) = (U)r.range(0, 4), *(float *)&ic_self(0x240) = r.real(-9, 9), ic_self(0x22c) = r.next(), ic_self(0x230) = r.next();
    for (U k = 0; k < 4; k++) {
        const U object = 0x15000 + k * 0x400;
        sanicle_whole(r, 0x1c000 + k * 0x40, object, 0, 1);
        if (r.range(0, 5) == 0) *arena<U>(object + 0x1c) = 1;
        const U built = object + 0x100;
        *arena<U>(built + 0x84) = r.next(), *arena<U>(built + 0x9c) = ic_p(0x14100 + k * 0x80), *arena<U>(0x14148 + k * 0x80) = (U)(r.range(0, 2) != 0), *arena<U>(built + 0xbc) = ic_p(0x14300), au_floats(r, built + 0x120, built + 0x12c, 9);
        ic_self(0x28 + k * 4) = r.range(0, 5) ? ic_p(object) : 0;
    }
    *arena<U>(0x1430c) = r.next(), apt_set(0x14400, (uint8_t)(r.range(0, 3) ? 0x15 : r.range(0, 0x16))), apt_set(0x14401, (uint8_t)(r.range(0, 3) ? r.range(3, 9) : r.range(0, 3)));
}
// a picture
static U __fastcall saxifrage_emptied(U self) { dev_note(0xbd48f0, self); if (dev_next() % 2) *(U *)(uintptr_t)(self + 0x50) = *(U *)(uintptr_t)(self + 0x54) = 0; return dev_next(); }
static void saxifrage_picture(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 3), au_floats(r, 0x60, 0x68, 90), *arena<U>(0x68) = aspen_or_none(r, 0x14000), au_floats(r, 0x14000, 0x14010, 1), au_floats(r, self + 0x50, self + 0x58, 90);
    if (r.range(0, 2) == 0) ic_self(0x50) = *arena<U>(0x60);
    if (r.range(0, 2) == 0) ic_self(0x54) = *arena<U>(0x64);
    ic_self(0xb0) = aspen_or_none(r, 0x15000), ic_self(0xb4) = aspen_or_none(r, 0x15080), ic_self(0xb8) = (U)r.range(3, 10) * 4, apt_set(self + 0x1a8, (uint8_t)r.range(0, 1)), apt_set(self + 0x1a9, (uint8_t)r.range(0, 1));
    rpq_table(self, swift_table(1), {AUV(0x44, 700413d, AuAny, AuW, AuW)}), rpq_table(0x15000, swift_table(2), {AUV(8, 700413e, AuAt<0x14400>, AuW, AuW, AuW, AuW), AUV(0xc, 700413f, AuAny, AuW)});
}
static void saxifrage_no_room(Rng &r) { saxifrage_picture(r); if (r.range(0, 5) == 0) ic_self(0xb0) = 0, rpq_table(0x15000, swift_table(2), {AUV(8, 7004140, AuUpTo<1>, AuW, AuW, AuW, AuW), AUV(0xc, 7004141, AuAny, AuW)}); }
// upright again
static U __stdcall saxifrage_own(U x, U z) { h6_note<0x492350>(x, z); const U v = dev_next(); return (v & ~0xffu) | (v >> 9 & 1); }
static U __thiscall saxifrage_cell(U grid, U x, U z, uint8_t *to_x, uint8_t *to_z) { h6_note<0x8bcc90>(grid, x, z), *to_x = (uint8_t)(dev_next() % 9), *to_z = (uint8_t)(dev_next() % 9); return dev_next(); }
static void saxifrage_ground(Rng &r) {
    *arena<U>(0x15f2c) = r.next(), *arena<U>(0x15f54) = r.next(), rpv_global(0x12f468c) = aspen_or_none(r, 0x14800), *arena<U>(0x14808) = 9, *arena<U>(0x14810) = ic_p(0x14900);
    *arena<U>(0x14664) = (U)r.range(4, 9), *arena<U>(0x14668) = (U)r.range(4, 9), *arena<U>(0x1466c) = ic_p(0x15000);
    for (U k = 0; k < 81; k++) *arena<uint16_t>(0x14900 + k * 2) = (uint16_t)r.next(), *arena<U>(0x15000 + k * 0x18) = r.range(0, 2) ? r.next() >> 1 : ~0u;
}
static void saxifrage_upright(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), *arena<float>(0x60) = r.real(0, 2), saxifrage_ground(r), rpq_table(self, swift_table(1), {AUV(0x13c, 7004142, AuAny, AuW)});
    ic_self(0xb8) = (U)r.range(0, 9), ic_self(0x318) = r.range(0, 3) ? ic_self(0xb8) : (U)r.range(0, 9), *(float *)&ic_self(0xbc) = r.real(0, 9), *(float *)&ic_self(0x1a4) = r.real(0, 3);
    au_floats(r, self + 0x50, self + 0x90, 9), rpv_global(0x13cdfe4) = r.next();
}
// the wet ones
static void saxifrage_wet(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), comfrey_loud(r), *arena<float>(0x60) = r.real(0, 1), au_floats(r, self + 0x80, self + 0x8c, 90), apt_set(self + 0x120, (uint8_t)r.range(0, 3)), apt_set(self + 0x121, (uint8_t)r.range(0, 2));
    rpv_global(0x1106c54) = aspen_or_none(r, 0x14700), *arena<float>(0x14748) = r.real(0, 20), *(float *)&ic_self(0x3e4) = r.range(0, 2) ? r.real(0, 9) : *arena<float>(0x14748) - 5.0f;
    for (U at : {0x1304e14u, 0x12f8f18u, 0x12fc1f8u, 0x1305098u, 0x1301a3cu, 0x1301454u, 0x1300884u, 0x12fc754u, 0x1300d70u, 0x12ffe58u, 0x1304650u}) rpv_global(at) = r.range(0, 9) ? r.next() : 0;
}
// an errand
struct SaxifrageKept { template <U AT> static void in(U v) { const U *w = (const U *)(uintptr_t)v; dev_note(AT, w[0]), dev_note(AT, w[1]), dev_note(AT, w[5]), dev_note(AT, w[6] & 0xff); } };
static void saxifrage_errand(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14000), saxifrage_ground(r), nt_handles();
    rpv_global(0x1311650) = aspen_or_none(r, 0x15f00), rpv_global(0x13d0038) = aspen_or_none(r, 0x14200), rpv_global(0x13ceee8) = r.next(), ic_self(0x90) = r.next();
    au_floats(r, 0x14300, 0x14340, 9), au_floats(r, 0x14540, 0x1454c, 90);
    rpq_table(0x14200, swift_table(1), {AUV(0, 7004143, PimpernelSo, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x14, 7004144, AuAny, AuW, AuIn<3>), AUV(0x18, 7004145, AuAny, AuW, AuW), AUV(0x1c, 7004146, AuAny, AuW, AuW)});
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
            {0x7c5cb0, saxifrage_swims, given_two, {AUF(7c3480, PimpernelSo, AuW, AuX), {0x475180, (void *)rpj_chance}, AUF(7b05e0, AuFloat, AuW, AuW, AuW), {0x7c53e0, (void *)saxifrage_clear}, AU(963fa0, AuAny, AuW, AuW, AuIn<3>, AuW)}, {0x133b4cc}, 150000},
            {0x491fa0, saxifrage_taken, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {{0x865410, (void *)saxifrage_box}, AU(838800, AuFloat, AuW), AU(827530, PimpernelSo, AuW, AuW, AuW, AuOutW<1>, AuOutW<1>), AU(491390, AuMaybe<0x14380>, AuW), AU(5c0040, AuMaybe<0x143a0>, AuW), AU(5d4950, AuMaybe<0x143c0>, AuW), AU(bb4280, AuAt<0x143e0>, AuW), AU(bb3e70, AuAt<0x14400>, AuW), {0x847530, (void *)saxifrage_pose}}, {0x130b5c8}, 200000},
            {0xbd4940, saxifrage_no_room, given_three, {{0xbd48f0, (void *)saxifrage_emptied}, {0xbec340, (void *)alkanet_corners}, {0xbe8fe0, (void *)alkanet_shape}}, {}, 100000},
            {0x7d65f0, saxifrage_upright, given, {known, AUC(40a090, AuAt<0x15f00>), AU(7d3ea0, AuUpTo<2>, AuW), AU(7c2f90, AuAny, AuW), {0xbed6e0, (void *)&betony_square<0xbed6e0>}, AU(7cd220, AuAny, AuW, AuW, AuW), {0x8bcc90, (void *)saxifrage_cell}, AUC(494470, AuAt<0x14800>), {0x492350, (void *)saxifrage_own}, AU(a9f170, AuUpTo<2>, AuW, AuIn<3>),
              AUC(491140, AuAt<0x14600>), AUC(436350, AuMaybe<0x14680>), AU(7a66b0, AuMaybe<0x146c0>, AuW), AU(7a9400, AuAny, AuW, AuW)}, {0x12f468c, 0x13cdfe4}, 200000},
            {0x7cc440, saxifrage_wet, given, wordy_texts({{0x475180, (void *)rpj_chance}, any, AUC(444090, AuAt<0x14700>), {0x47d160, (void *)sweetflag_sound}, AU(ce4770, AuAny, AuW, AuW)}), {COMFREY_LOUD, 0x1106c54}, 100000},
            {0xb15c80, saxifrage_errand, given, {{0xbcdfc0, (void *)bistort_room}, known, {0x8d63a0, (void *)tormentil_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), handle, let_go, no_handle, AUC(491140, AuAt<0x14600>), AUC(b79110, AuAt<0x14200>), AU(b448b0, AuAt<0x14300>, AuW), {0x8bcc90, (void *)saxifrage_cell}, AU(b6f6d0, AuMaybe<0x14500>, AuW, AuIn<3>, AuW),
              AU(b153b0, AuAny, AuW, SaxifrageKept), {0x40f730, (void *)nt_plain_gone}, AU(b354d0, AuAt<0x14780>, AuW, AuX)}, {0x1311650, 0x13d0038, 0x13ceee8}, 100000},
        });
    }
#endif
