// Still more pairs of functions that do the same for two kinds of things (forever/src/rewrite/repeats_zzzzzzzzzi.cpp).
#if EQUIV_PART == 1
enum : U { CUDWEED_A = 0x14000, CUDWEED_B = 0x14800, CUDWEED_C = 0x15000, CUDWEED_D = 0x15800, CUDWEED_E = 0x16000, CUDWEED_F = 0x17000 };
static void *__cdecl cudweed_alloc(U size) { return dev_next() % 6 ? re_alloc(size) : (dev_note(0xbcdfc0, size), nullptr); }
static U cudweed_text(Rng &r, U at) {   // a text of a few letters, where the test has put it
    U *const text = arena<U>(at);
    text[0] = (U)r.range(1, 3), text[1] = (U)r.range(0, 5), text[2] = 8, text[3] = ic_p(at + 0x10);
    return ic_p(at);
}
static U *__fastcall cudweed_language(U *to) { return dev_note(0x453630, 1), *to = ic_p(CUDWEED_A), to; }
// what a ray meets
static void cudweed_line(Rng &r) { *arena<U>(CUDWEED_B + 0x20) = r.next() & 0xf, *arena<U>(CUDWEED_B + 0x24) = r.range(0, 1) ? r.next() | 1 : 0, *arena<float>(CUDWEED_B + 0x28) = r.real(-50, 120); }
static void cudweed_ray(Rng &r) { strewn_args(r, 1), apt_byte(r, 0x60, 1), ic_self(8) = ic_p(CUDWEED_B), *arena<U>(0x100) = ic_p(CUDWEED_C), *arena<U>(CUDWEED_C + 0x2ac) = r.next() & r.next() & 0xf, cudweed_line(r); }
static void cudweed_quarters(Rng &r) {
    strewn_args(r, 0), ic_self(8) = ic_p(CUDWEED_A), *arena<U>(0x108) = ic_p(CUDWEED_B), cudweed_line(r), *arena<U>(0x60) = (U)(r.range(0, 5) ? 0 : r.range(1, 4));
    for (U k = 0; k < 21; k++) {
        U *const its = arena<U>(CUDWEED_A + k * 0x1c);
        its[0] = k < 5 ? r.range(0, 3) ? r.next() : r.next() & ~0xfu : r.next() & ~0xfu, its[3] = (U)r.range(0, 1), its[4] = (U)r.range(0, 3), its[6] = ic_p(CUDWEED_C + (U)r.range(0, 7) * 0x20);
    }
    for (U k = 0; k < 12; k++) *arena<U>(CUDWEED_C + k * 0x20 + 0x18) = ic_p(CUDWEED_D + k * 0x10), *arena<U>(CUDWEED_C + k * 0x20 + 0x1c) = (U)r.range(0, 4);
}
// a scene's lamps
static U __thiscall cudweed_lamp(float *to, U from) { dev_note(0x454930, from); for (U k = 0; k < 14; k++) to[k] = rpx_float(); return dev_next(); }
static void cudweed_lamps(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(CUDWEED_A), rpv_global(0x10edb90) = (U)r.range(0, 2), ic_self(0x54) = ic_p(CUDWEED_B), ic_self(0x64) = ic_p(CUDWEED_C), ic_self(0x6c) = (U)r.range(-1, 6), *arena<float>(IC_SELF + 0x74) = r.real(0, 2);
    for (U k = 0; k < 6; k++) *arena<U>(CUDWEED_C + k * 4) = (U)r.range(0, 9);
    rpq_table(CUDWEED_A, swift_table(0), {AUV(0x88, 7004302, AuAny, AuW, AuW, AuIn<14>), AUV(0x8c, 7004303, AuAny, AuW, AuW, AuW)});
}
// what the mouse does
static U __thiscall cudweed_next(U self, float *to, U a, U where, U before) {
    h6_note<7004304>(self, a, where, before);
    for (U k = 0; k < 4; k++) to[k] = rpx_float();
    return dev_next() % 5 ? ic_p(dev_next() % 2 ? CUDWEED_A : CUDWEED_B) : 0;
}
static void cudweed_mouse(Rng &r) {
    strewn_args(r, 3), au_floats(r, 0x100, 0x108, 200);
    rpq_table(IC_SELF, swift_table(0), {{0x74, (void *)cudweed_next}, AUV(0x2c, 7004305, AuNo, AuW, AuW, AuW), AUV(0x10, 7004306, AuNo, AuW, AuW, AuW), AUV(0xe0, 7004307, AuAny, AuW, AuW, AuW), AUV(0xd0, 7004308, AuAny, AuW, AuW, AuW)});
    for (U at : {CUDWEED_A, CUDWEED_B}) rpq_table(at, swift_table(1), {AUV(0x64, 7004309, AuNo, AuW, AuIn<4>, AuIn<2>), AUV(0x4c, 7004310, AuNo, AuW, AuIn<4>, AuIn<2>)});
}
// those that make things of a class: given, or the class's own
template <U OWN> static void cudweed_maker(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(CUDWEED_A) : 0, rpv_global(OWN) = ic_p(CUDWEED_B);
    for (U at : {CUDWEED_A, CUDWEED_B, CUDWEED_C}) apt_byte(r, at + 4, 1);
}
#define CUDWEED_MAKERS {0xbeca40, (void *)makers_event}, {0xbecc10, (void *)makers_listens}, AU(bec5e0, AuAny, AuW)
template <U OWN> static U __thiscall cudweed_played(U self, U maker, U by) { h6_note<0xbf5160>(self, maker, by); if (!rpv_global(OWN)) rpv_global(OWN) = ic_p(CUDWEED_B); return self; }
template <U OWN> static void cudweed_player(Rng &r) {
    cudweed_maker<OWN>(r), rpv_global(0x13e6fa8) = ic_p(CUDWEED_C);
    if (!r.range(0, 3)) rpv_global(OWN) = 0;
}
// a corner
static void cudweed_corner(Rng &r) { strewn_args(r, 2), *arena<U>(0x60) = (U)r.range(0, 9), ic_self(4) = ic_p(CUDWEED_A), *arena<U>(CUDWEED_A + 4) = ic_p(CUDWEED_B), au_floats(r, CUDWEED_B, CUDWEED_B + 0x200, 9), au_floats(r, IC_SELF + 0x10, IC_SELF + 0x50, 2); }
// an animal that turns
static void cudweed_animal(Rng &r) {
    strewn_args(r, 1), rpv_global(0x13ceedc) = r.range(0, 3) ? 0 : r.range(0, 1) ? 1 : 7, swift_ref(r, CUDWEED_A + 0x100, 0x30, ic_p(CUDWEED_B), 0, 0), rpq_table(IC_SELF, swift_table(0), {AUV(0x50, 7004311, AuAny, AuW)});
    au_floats(r, CUDWEED_A, CUDWEED_A + 0x40, 1), au_floats(r, IC_SELF + 0xa0, IC_SELF + 0xac, 2), *arena<float>(IC_SELF + 0xb4) = r.range(0, 5) ? r.real(-1, 1) : 0;
    if (!r.range(0, 4)) *arena<U>(CUDWEED_A + 0x28) = *arena<U>(CUDWEED_A + 0x20) = 0;
}
// a text in small letters
static U *__fastcall cudweed_empty(U which) {
    dev_note(0xbd0490, which & 0xff);
    U *const text = arena<U>(CUDWEED_B);
    return text[0] = 1 + dev_next() % 2, text[1] = 0, text[2] = 1, text[3] = ic_p(CUDWEED_B + 0x20), text;
}
static U __thiscall cudweed_longer(U **text, U many) { dev_note(0xbcffe0, (U)(uintptr_t)*text), dev_note(0xbcffe0, many); if (dev_next() % 3 == 0) { for (U k = 0; k < 16; k++) *arena<U>(CUDWEED_B + 0x80 + k * 4) = ((U *)(uintptr_t)(*text)[3])[k]; (*text)[3] = ic_p(CUDWEED_B + 0x80); } return dev_next(); }
// a table made larger
template <U AT> static U __thiscall cudweed_table(U *to, U many) { dev_note(AT, many); for (U k = 0; k < 6; k++) to[k] = dev_next(); return (U)(uintptr_t)to; }
template <U AT> static U __thiscall cudweed_added(U *to, U item, U sign) { dev_note(AT, item), dev_note(AT, sign), dev_note(AT, to[1]), to[2] += dev_next() % 3; return dev_next(); }
static void cudweed_full(Rng &r) { strewn_args(r, 0), ic_self(8) = (U)r.range(0, 6), ic_self(4) = r.range(0, 4) ? ic_self(8) : r.next(), ic_self(0x10) = ic_p(CUDWEED_A), ic_self(0x14) = ic_p(CUDWEED_B); }
static void cudweed_numbers(Rng &r) { strewn_args(r, 5), *arena<U>(0x2c) = 0x8000, ic_self(0x1c) = (U)r.range(0, 6), ic_self(0x28) = ic_p(CUDWEED_A); }
// on a path
static U __fastcall cudweed_place(float *to, U path, U a, U b, U c, U d, U e) { h6_note<0x85db30>(path, a, b, c, d, e); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static void cudweed_on_path(Rng &r) { strewn_args(r, 2), ic_self(0x9c) = ic_p(CUDWEED_A), apt_byte(r, IC_SELF + 0x130, 1), ic_self(0x84) = r.range(0, 2) ? r.next() | 1 : 0; }
// by name
static void cudweed_names(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, ic_self(0x1c) = (U)r.range(-1, 4), ic_self(0x20) = ic_p(CUDWEED_A), *arena<U>(0x100) = cudweed_text(r, CUDWEED_F);
    for (U k = 0; k < 4; k++) *arena<U>(CUDWEED_A + k * 4) = ic_p(CUDWEED_C + k * 0x100), *arena<U>(CUDWEED_C + k * 0x100 + 0x40) = cudweed_text(r, CUDWEED_E + k * 0x80), *arena<U>(CUDWEED_C + k * 0x100 + 0xb4) = cudweed_text(r, CUDWEED_E + k * 0x80 + 0x40);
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
#define CUDWEED_MET(at, ...) {0x##at, cudweed_ray, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110), arena<void>(0x120), *arena<U>(0x60)), 0u; }, {AUF(cda7f0, AuYes, AuW, AuW, AuIn<3>, AuIn<3>, AuOut<1>), __VA_ARGS__}, {}, 20000}
            CUDWEED_MET(7b3890, AU(7c24b0, AuYes, AuW, AuW, AuW, AuOut<1>)), CUDWEED_MET(b5bda0, AU(b56510, AuYes, AuW, AuW, AuW, AuOut<1>)), CUDWEED_MET(b6c100, AU(b44910, AuAny, AuW), AU(b81f20, AuYes, AuW, AuW, AuW, AuOut<1>)),
            {0xb5cda0, cudweed_quarters, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(0x100)), 0u; }, {AU(b56510, AuYes, AuW, AuW, AuW, AuOut<1>)}, {}, 20000},
            {0xb711a0, cudweed_quarters, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(0x100)), 0u; }, {AU(b44910, AuAny, AuW), AU(b81f20, AuYes, AuW, AuW, AuW, AuOut<1>)}, {}, 20000},
#define CUDWEED_SIZED(at) {0x##at, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, cudweed_text(r, CUDWEED_A); }, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); }, {{0xbcdfc0, (void *)re_alloc}, {0x453630, (void *)cudweed_language}, {0xbcf850, (void *)nb_text_from}, {0xbce970, (void *)due_compared}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 5000}
            CUDWEED_SIZED(605880), CUDWEED_SIZED(607570),
            {0x9fcaf0, cudweed_lamps, nothing, {{0x454930, (void *)cudweed_lamp}}, {0x13d0db8, 0x10edb90}, 20000},
            {0x9fcbf0, cudweed_lamps, nothing, {{0x454930, (void *)cudweed_lamp}}, {0x13d0db8, 0x10edb90}, 20000},
#define CUDWEED_MOUSE(at) {0x##at, cudweed_mouse, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, void *))fn)(AU_SELF, a[0], arena<void>(0x100)) & 0xff; }, {AU(be7780, AuYes, AuIn<4>, AuIn<2>)}, {}, 30000}
            CUDWEED_MOUSE(c5ee20), CUDWEED_MOUSE(c5ef20),
#define CUDWEED_HEARD(at, own) {0x##at, cudweed_maker<own>, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {CUDWEED_MAKERS, AU(685070, AuAny, AuW, AuW, AuW), AU(6af6c0, AuAny, AuW, AuW), AU(6af710, AuAny, AuW, AuW, AuW), AU(685160, AuAny, AuW)}, {own}, 5000}
            CUDWEED_HEARD(6b1f20, 0x1305d4c), CUDWEED_HEARD(6b21b0, 0x1305d48),
            {0x58ac50, cudweed_corner, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, void *, U, U))fn)(AU_SELF, arena<void>(0x100), a[0], a[1]); }, {AU(58a7a0, AuAny, AuW, AuW)}, {}, 30000},
            {0x58ad50, cudweed_corner, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, void *, U, U))fn)(AU_SELF, arena<void>(0x100), a[0], a[1]); }, {AU(58a7a0, AuAny, AuW, AuW)}, {}, 30000},
            {0xb2e570, cudweed_animal, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, {AU(b7a5a0, AuAny, AuW), AU(b448b0, AuAt<CUDWEED_A>, AuW), AU(b7bb70, AuMaybe<BRIEF_REFS + 0x10>, AuW), AU(b7aad0, AuAny, AuW, AuW), AU(b7cba0, AuAny, AuW, AuW)}, {0x13ceedc}, 40000},
            {0xb2e670, cudweed_animal, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, {AU(b7a5a0, AuAny, AuW), AU(b448b0, AuAt<CUDWEED_A>, AuW), AU(b7bb70, AuMaybe<BRIEF_REFS + 0x10>, AuW), AU(b7bbd0, AuAny, AuW), AU(b7bf00, AuAny, AuW, AuW)}, {0x13ceedc}, 40000},
#define CUDWEED_LETTERS(at) {0x##at, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x104) = cudweed_text(r, CUDWEED_A); }, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x104)); }, {{0xbd0490, (void *)cudweed_empty}, {0xbcffe0, (void *)cudweed_longer}, AUC(dde005, AuAny, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 10000}
            CUDWEED_LETTERS(cc91a0), CUDWEED_LETTERS(cef120),
            {0xc4cde0, cudweed_full, nothing, {AU(c478d0, AuAny, AuW), {0xc48950, (void *)&cudweed_table<0xc48950>}, {0xc47380, (void *)&cudweed_added<0xc47380>}, AUC(bce010, AuAny, AuW)}, {}, 10000},
            {0xc4ced0, cudweed_full, nothing, {AU(c47920, AuAny, AuW), {0xc48a50, (void *)&cudweed_table<0xc48a50>}, {0xc47660, (void *)&cudweed_added<0xc47660>}, AUC(bce010, AuAny, AuW)}, {}, 10000},
#define CUDWEED_NUMBER(at, is_it, maker) {0x##at, cudweed_numbers, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); }, {{0xbcdfc0, (void *)cudweed_alloc}, AU(is_it, AuNo, AuW, AuW, AuW, AuW, AuW, AuW), AU(maker, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW), AU(c48c30, AuAny, AuW, AuW)}, {}, 20000}
            CUDWEED_NUMBER(c4e040, c443c0, c48fc0), CUDWEED_NUMBER(c4e120, c44500, c49180),
            {0x82b060, cudweed_on_path, given_two, {AU(829b70, AuAny, AuW), {0x85db30, (void *)cudweed_place}, AU(85cae0, AuAny, AuX, AuW)}, {}, 20000},
            {0x82b220, cudweed_on_path, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {AU(829b70, AuAny, AuW), {0x85db30, (void *)cudweed_place}, AU(85cae0, AuAny, AuX, AuW), AU(869860, AuAny, AuW, AuW)}, {}, 20000},
#define CUDWEED_PLAYED(at, own) {0x##at, cudweed_player<own>, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {CUDWEED_MAKERS, {0xbf5160, (void *)&cudweed_played<own>}}, {own, 0x13e6fa8}, 5000}
            CUDWEED_PLAYED(cb8420, 0x13e6fa4), CUDWEED_PLAYED(cb8630, 0x13e6f98),
#define CUDWEED_NAMED(at) {0x##at, cudweed_names, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); }, {{0x403be0, (void *)brief_with_letters}, {0xbce970, (void *)due_compared}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 10000}
            CUDWEED_NAMED(a2acc0), CUDWEED_NAMED(a2c580),
        });
    }
#endif
