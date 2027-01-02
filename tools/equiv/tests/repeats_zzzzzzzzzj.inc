// And still more pairs of functions that do the same for two kinds of things (forever/src/rewrite/repeats_zzzzzzzzzj.cpp).
#if EQUIV_PART == 1
enum : U { FLEABANE_A = 0x14000, FLEABANE_B = 0x14800, FLEABANE_C = 0x15000, FLEABANE_D = 0x15800, FLEABANE_E = 0x16000 };
static void *__cdecl fleabane_alloc(U size) { return dev_next() % 6 ? re_alloc(size) : (dev_note(0xbcdfc0, size), nullptr); }
static void *__cdecl fleabane_many(U size) { return dev_note(0xbcdfd0, size), re_alloc(size); }
static U fleabane_text(Rng &r, U at) {   // a text of a few letters, where the test has put it
    U *const text = arena<U>(at);
    text[0] = (U)r.range(1, 3), text[1] = (U)r.range(0, 5), text[2] = 8, text[3] = ic_p(at + 0x10);
    return ic_p(at);
}
static void fleabane_numbers(Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, ic_self(0) = (U)r.range(0, 6), ic_self(4) = ic_self(0) || r.range(0, 1) ? ic_p(FLEABANE_A) : 0, *arena<U>(0x60) = (U)r.range(0, 8); for (U k = 0; k < 6; k++) if (r.range(0, 1)) *arena<U>(FLEABANE_A + k * 4) = 0; }
// those that make things of a class: given, or the class's own
template <U OWN> static void fleabane_maker(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(FLEABANE_A) : 0, rpv_global(OWN) = ic_p(FLEABANE_B);
    for (U at : {FLEABANE_A, FLEABANE_B}) apt_byte(r, at + 4, 1), rpq_table(at, swift_table(0), {AUV(4, 7004312, AuAny, AuW)});
}
#define FLEABANE_MAKERS {0xbeca40, (void *)makers_event}, {0xbecc10, (void *)makers_listens}, AU(bec5e0, AuAny, AuW)
// turned about a way
static void fleabane_turn(Rng &r) { strewn_args(r, 0), ic_self(0x30) = (U)r.range(97, 101), au_floats(r, 0x100, 0x10c, r.range(0, 3) ? 3 : 1e-20f); if (!r.range(0, 9)) for (U k = 0; k < 3; k++) *arena<U>(0x100 + k * 4) = 0; }
// one behind another
static void fleabane_behind(Rng &r) {
    strewn_args(r, 0), rpq_table(IC_SELF, swift_table(0), {AUV(0x54, 7004313, AuMaybe<FLEABANE_A>, AuW), AUV(0x3c, 7004314, AuYes, AuW), AUV(0x40, 7004315, AuYes, AuW), AUV(0x78, 7004316, AuAny, AuW), AUV(0x88, 7004317, AuAny, AuW), AUV(0x8c, 7004318, AuAny, AuW)});
    *arena<U>(0x60) = ic_p(r.range(0, 1) ? FLEABANE_A : FLEABANE_B);
}
// a setting
static void fleabane_setting(Rng &r) {
    strewn_args(r, 1), ic_self(4) = ic_p(FLEABANE_A), *arena<float>(IC_SELF + 8) = r.real(-80, 60), *arena<float>(IC_SELF + 0xc) = r.real(-60, 80), *arena<U>(0x60) = (U)r.range(1, 20), au_floats(r, FLEABANE_A, FLEABANE_A + 0x10, 99);
    for (U k = 0; k < 8; k++) *arena<uint8_t>(0x100 + k) = (uint8_t)(k < 7 ? r.range('0', '9') : 0);
}
static int __cdecl fleabane_printed(char *to, const char *how, U low, U high) { ra_letters(0xddcdb5, how), dev_note(0xddcdb5, low), dev_note(0xddcdb5, high); for (U k = 0; k < 6; k++) to[k] = (char)('a' + dev_next() % 26); return to[6] = 0, 6; }
// what a ray meets
template <U AT> static U __thiscall fleabane_meets(U self, U *ray) {
    const U *const from = (const U *)(uintptr_t)ray[0], *const way = (const U *)(uintptr_t)ray[1];
    U *const line = (U *)(uintptr_t)ray[2];
    h6_note<AT>(self, from[0], from[1], from[2], way[0], way[1], way[2], from == line, ray[1], line[8], line[9], line[10]);
    for (U k = 0; k < 7; k++) if (k != 3) dev_note(AT, line[k]);
    return line[9] = dev_next(), *(float *)&line[10] = rpx_float(), dev_next();
}
// a thing's point
template <U AT> static U __thiscall fleabane_point(U self, float *to, U thing, U which) { h6_note<AT>(self, thing, which); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return (U)(uintptr_t)to; }
static void fleabane_bone(Rng &r) { strewn_args(r, 0), ic_self(4) = ic_p(FLEABANE_C), ic_self(0xc) = ic_p(FLEABANE_D), *arena<float>(FLEABANE_C + 0xe8) = r.range(0, 5) ? r.real(0, 5) : r.range(0, 1) ? 0 : -1.0f; }
// words by name
static U *__thiscall fleabane_found(U *to, const char *name, U where, U a) { if (name) ra_letters(0x4040f0, name); else dev_note(0x4040f0, 0); dev_note(0x4040f0, where), dev_note(0x4040f0, a); for (U k = 0; k < 7; k++) to[k] = dev_next(); return to[2] = dev_next() % 4 ? ic_p(FLEABANE_A) : 0, to; }
// those on the seats
static void fleabane_seats(Rng &r) {
    strewn_args(r, 0), rpv_global(0x1309020) = r.range(0, 9) ? 0 : 7, ic_self(0x64) = ic_p(FLEABANE_C), ic_self(0x68) = (U)r.range(-1, 5), *arena<U>(0x60) = (U)r.range(0, 4);
    for (U k = 0; k < 5; k++) swift_ref(r, FLEABANE_C + k * 0x60, 0x54, r.range(0, 2) ? ic_p(FLEABANE_A + k * 0x40) : 0, 0, k), *arena<float>(FLEABANE_C + k * 0x60 + 0x38) = (float)r.range(0, 4) / 3;
}
static void fleabane_chosen(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, ic_self(0x84) = r.range(0, 1) ? ic_p(FLEABANE_A) : 0, *arena<U>(FLEABANE_A + 8) = ic_p(FLEABANE_B);
    for (U k = 0; k < 2; k++) *arena<U>(FLEABANE_B + k * 4) = fleabane_text(r, FLEABANE_C + k * 0x40);
}
static U __thiscall fleabane_piece(U self, U a, U b, float *to) { h6_note<0x58bab0>(self, a, b); for (U k = 0; k < 16; k++) to[k] = rpx_float() / 50; return ic_p(FLEABANE_A); }
// a buffer of one's own
template <U AT> static U __stdcall fleabane_made(U device, U size, U how, U format, U pool, U *to, U shared) { return h6_note<AT>(device, size, how, format, pool, shared), *to = dev_next(), dev_next() % 5 ? 0 : dev_next() | 1; }
template <U LAST> static void fleabane_own(Rng &r) {
    strewn_args(r, 2), *arena<U>(0x2c) = 0x8000, ic_self(4) = ic_p(FLEABANE_C), *arena<U>(FLEABANE_C + 0x24c) = ic_p(FLEABANE_D), apt_byte(r, 0x68, 1);
    rpq_table(FLEABANE_D, swift_table(0), {{0x68, (void *)&fleabane_made<7004319>}, {0x6c, (void *)&fleabane_made<7004320>}});
    ic_self(LAST) = ic_p(FLEABANE_A), *arena<U>(FLEABANE_A) = ic_p(FLEABANE_B);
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
            {0xc256f0, fleabane_numbers, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {{0xbcdfc0, (void *)fleabane_alloc}, {0xbcdfd0, (void *)fleabane_many}, AUC(bce010, AuAny, AuW), AU(c21d60, AuAny, AuW)}, {}, 20000},
            {0xc43840, fleabane_numbers, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {{0xbcdfc0, (void *)fleabane_alloc}, {0xbcdfd0, (void *)fleabane_many}, AUC(bce010, AuAny, AuW), AU(bd9ad0, AuAny, AuW)}, {}, 20000},
#define FLEABANE_PART_3(at, own, ...) {0x##at, fleabane_maker<own>, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {FLEABANE_MAKERS, __VA_ARGS__}, {own}, 5000}
#define FLEABANE_PART_2(at, own, ...) {0x##at, fleabane_maker<own>, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {FLEABANE_MAKERS, __VA_ARGS__}, {own}, 5000}
#define FLEABANE_PART_1(at, own, ...) {0x##at, fleabane_maker<own>, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U))fn)(AU_SELF, a[0]); }, {FLEABANE_MAKERS, __VA_ARGS__}, {own}, 5000}
            FLEABANE_PART_3(7372c0, 0x1306448, AU(7362f0, AuAny, AuW, AuW, AuW, AuW, AuW)), FLEABANE_PART_3(786bc0, 0x1306998, AU(833a40, AuAny, AuW, AuW, AuW, AuW)), FLEABANE_PART_1(577ac0, 0x12f538c, AU(56bf80, AuAny, AuW, AuW, AuW, AuW)),
            FLEABANE_PART_1(641440, 0x12f7ef0, AU(8e5df0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)), FLEABANE_PART_2(cb81f0, 0x13e6fa0, AU(bf5160, AuAny, AuW, AuW, AuW)), FLEABANE_PART_2(cb8860, 0x13e6f9c, AU(bf5160, AuAny, AuW, AuW, AuW)),
#define FLEABANE_LISTENER(at, listens) {0x##at, [](Rng &r) { fleabane_maker<0x1342938>(r), fleabane_text(r, FLEABANE_C); }, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, void *))fn)(AU_SELF, a[0], a[1], arena<void>(FLEABANE_C)); }, {AU(441030, AuAny, AuW), AU(listens, AuAny, AuW, AuW), AUC(440fd0, AuAt<FLEABANE_D>), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x1342938}, 5000}
            FLEABANE_LISTENER(a54ba0, a544a0), FLEABANE_LISTENER(a54c90, a54220),
            {0x44c7e0, fleabane_turn, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); }, {AU(bfb1c0, AuAny, AuW, AuIn<3>, AuW, AuW)}, {}, 30000},
            {0x44d180, fleabane_turn, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); }, {AU(bfb1c0, AuAny, AuW, AuIn<3>, AuW, AuW), AU(bedac0, AuAny, AuW, AuW, AuW)}, {}, 30000},
#define FLEABANE_BEHIND(at) {0x##at, fleabane_behind, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, {AU(7a0b50, AuAny, AuW, AuW), AU(4de780, AuAny, AuOutW<7>, AuW), AU(4de510, AuAny, AuW, AuIn<7>), AU(40f730, AuAny, AuIn<7>)}, {}, 20000}
            FLEABANE_BEHIND(4dea30), FLEABANE_BEHIND(4deb00),
#define FLEABANE_READ(at) {0x##at, fleabane_setting, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {AUC(de0466, AuFloat, AuStr)}, {}, 20000}
            FLEABANE_READ(ca7020), FLEABANE_READ(ca7a90), FLEABANE_READ(ca7c60), FLEABANE_READ(ca7e30),
#define FLEABANE_WRITTEN(at) {0x##at, fleabane_setting, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(FLEABANE_B), *arena<U>(0x60)), 0u; }, {{0xddcdb5, (void *)fleabane_printed}, AUC(ddef30, AuAny, AuW, AuStr, AuW)}, {}, 5000}
            FLEABANE_WRITTEN(ca70b0), FLEABANE_WRITTEN(ca7b20), FLEABANE_WRITTEN(ca7cf0), FLEABANE_WRITTEN(ca7ec0),
#define FLEABANE_BETWEEN(at, meets) {0x##at, [](Rng &r) { strewn_args(r, 1); }, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110), arena<void>(0x120), *arena<U>(0x60)); }, {{0x##meets, (void *)&fleabane_meets<0x##meets>}}, {}, 5000}
            FLEABANE_BETWEEN(7b9bb0, 7b7e70), FLEABANE_BETWEEN(b5f270, b5e100), FLEABANE_BETWEEN(b75570, b74190),
#define FLEABANE_POINT(at, point, to) {0x##at, fleabane_bone, nothing, {{0x##point, (void *)&fleabane_point<0x##point>}, AU(to, AuAny, AuW, AuIn<3>, AuW, AuW)}, {}, 10000}
            FLEABANE_POINT(ca3a50, c5abc0, c213b0), FLEABANE_POINT(ca3b10, c5af00, c21520), FLEABANE_POINT(ca3dd0, c5b220, c213b0), FLEABANE_POINT(ca3ed0, c5b710, c21520),
#define FLEABANE_WORDS(at) {0x##at, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(0x60) = (U)r.range(-1, 2); }, [](void *fn) { return ((U(__fastcall *)(void *, U))fn)(arena<void>(0x100), *arena<U>(0x60)); }, {{0xbcdfc0, (void *)fleabane_alloc}, {0x4040f0, (void *)fleabane_found}, {0xbcf7d0, (void *)nb_text_from_wide}, {0xbd0490, (void *)nb_empty}, AU(bd1880, AuAny, AuIn<7>)}, {}, 5000}
            FLEABANE_WORDS(7894e0), FLEABANE_WORDS(789be0),
            {0x81ce40, fleabane_seats, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {}, {0x1309020}, 30000},
            {0x81cf00, fleabane_seats, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {}, {0x1309020}, 30000},
#define FLEABANE_ABOUT(at) {0x##at, [](Rng &r) { strewn_args(r, 1), *arena<U>(0x2c) = 0x8000, ic_self(0xd4) = ic_p(FLEABANE_A); }, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {{0xbcdfc0, (void *)fleabane_alloc}, AU(bd1940, AuAny, AuOutW<5>, AuW, AuW, AuW, AuW), AU(683060, AuAny, AuW, AuW, AuW, AuW, AuIn<2>, AuW, AuIn<5>, AuIn<5>)}, {}, 5000}
            FLEABANE_ABOUT(643a10), FLEABANE_ABOUT(65a1d0),
#define FLEABANE_CHOSEN(at) {0x##at, fleabane_chosen, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); }, {{0xbcdfc0, (void *)re_alloc}, {0xbcf850, (void *)nb_text_from}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 5000}
            FLEABANE_CHOSEN(a261b0), FLEABANE_CHOSEN(a26270),
#define FLEABANE_PIECE(at) {0x##at, [](Rng &r) { strewn_args(r, 2), au_floats(r, FLEABANE_A, FLEABANE_A + 0x40, 9); }, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, void *, U, U))fn)(AU_SELF, arena<void>(0x100), a[0], a[1]); }, {{0x58bab0, (void *)fleabane_piece}}, {}, 30000}
            FLEABANE_PIECE(58bce0), FLEABANE_PIECE(58bda0),
#define FLEABANE_OWN(at, last) {0x##at, fleabane_own<last>, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {{0xbcdfc0, (void *)re_alloc}}, {}, 10000}
            FLEABANE_OWN(beb390, 0x1e4), FLEABANE_OWN(bfed80, 0x64),
        });
    }
#endif
