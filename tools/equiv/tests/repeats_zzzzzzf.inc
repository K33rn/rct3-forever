// Sixteen functions: gauges, a lamp, the screen's numbers, the nearest piece, cameras, colours, animals, cars, brakes, sparks, lights, doors, a balloon, a list
// (forever/src/rewrite/repeats_zzzzzzf.cpp).
#if EQUIV_PART == 1
template <U AT, class... A> static float *__thiscall samphire_pose(U self, float *to, A... a) { h6_note<AT>(self, a...); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return to; }
template <U AT> static U __thiscall samphire_pose_of(U self, U which, float *to) { h6_note<AT>(self, which); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static float *__thiscall samphire_line(U self, const U *all, U two, const U *colour) { h6_note<0x695e80>(self, all[0], all[1], all[2], all[3], two, *colour); return arena<float>(0x18000 + dev_next() % 200 * 0x10); }
template <U ID, U AT> static void samphire_part(Rng &r, U which, U table, U refers, U k, bool always = false) { rpv_global(ID) = which, betony_class<0x10e00 + (AT >> 10 & 15) * 0x80>(r, AT, table, {}, which + 1), tarragon_ref(r, refers, k, always || r.range(0, 9) ? AT : 0); }   // (a thing with one part, and what refers to it)
static void samphire_windows(Rng &r, U from, std::initializer_list<U> children) { sweetflag_window(r, IC_SELF); U k = 0; for (const U at : children) sweetflag_window(r, from + k * 0x100), *arena<U>(from + k * 0x100) = ic_p(swift_table(2)), ic_self(at) = ic_p(from + k++ * 0x100); }
#define SAMPHIRE_PUT AU(6afaf0, AuAny, AuW, AuIn<4>)
// gauges, a lamp
__attribute__((naked)) static void samphire_root() { __asm__ volatile("fmulp\n\tret"); }   // (in place of the library's power, which ends the test when it is given a number just under none)
static void samphire_gauge(Rng &r) {
    strewn_args(r, 0), nt_handles(), samphire_part<0x13ce434, 0x15000>(r, 0, 0, IC_SELF + 0xe8, 0), *arena<float>(0x15040) = tarragon_float(r, 8);
    for (U k : {0x7cu, 0x80u, 0x84u, 0x88u}) *arena<float>(IC_SELF + k) = tarragon_float(r, 10) + (k >= 0x84 ? r.range(0, 9) ? 30 : 5 : 0);
}
static void samphire_lamp(Rng &r) { strewn_args(r, 0), nt_handles(), samphire_part<0x13417cc, 0x15000>(r, 0, 0, IC_SELF + 0x37c, 0); }
#define SAMPHIRE_TURNS {0xbedac0, (void *)&betony_square<0xbedac0>}, {0xbedd30, (void *)&betony_twist<0xbedd30>}, {0xbeddc0, (void *)&betony_twist<0xbeddc0>}
// the screen's numbers
static U __thiscall samphire_view(U self, U *view) { return h6_note<7003362>(self), view[0] = dev_next(), view[1] = dev_next(), view[2] = 640 + dev_next() % 900, view[3] = 480 + dev_next() % 900, view[4] = view[5] = 0, dev_next(); }
static void samphire_flat(Rng &r) { strewn_args(r, 0), arena<float>(0x60)[0] = 1 + tarragon_float(r, 900), arena<float>(0x60)[1] = 1 + tarragon_float(r, 900), au_floats(r, 0x14000, 0x14040, 9), rpq_table(IC_SELF, swift_table(0), {AUV(0xb8, 7003363, AuAny, AuW, AuW, AuIn<16>), AUV(0xb4, 7003364, AuAt<0x14000>, AuW, AuW), {0xc0, (void *)samphire_view}}); }
// the nearest piece
static void samphire_nearest(Rng &r) {
    strewn_args(r, 4), nt_handles(), samphire_part<0x12f5300, 0x16000>(r, 0, 0, IC_SELF + 0x5c, 0, true), samphire_part<0x12f5608, 0x15000>(r, 1, 1, 0x15158, 1), au_floats(r, 0x160a0, 0x160ac, 90);
    *arena<U>(0x15400) = *arena<U>(0x15800) = ic_p(swift_table(1)), tarragon_ref(r, 0x15158, 1, r.range(0, 5) ? 0x15400 : 0), tarragon_ref(r, 0x15558, 2, r.range(0, 5) ? 0x15800 : 0x15000), tarragon_ref(r, 0x15958, 3, r.range(0, 1) ? 0x15000 : 0);
    arena<U>(0x60)[0] = ic_p(0x15000);
    for (U k = 1; k < 4; k++) arena<U>(0x60)[k] = r.range(0, 5) ? ic_p(0x17000 + k * 4) : 0;
    for (U k = 0; k < 3; k++) *arena<float>(0x151c0 + k * 0x400) = tarragon_float(r, 90);
}
// cameras
static void samphire_faces(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = r.next() & ~(r.range(0, 2) ? 0 : 0xffu), samphire_part<0x12f565c, 0x15000>(r, 0, 0, IC_SELF + 0x40, 0, true), rpq_table(0x150e0, swift_table(3), {AUV(0x1c, 7003365, AuAt<0x14000>, AuW)}), au_floats(r, 0x14000, 0x14040, 9), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 9);
    if (r.range(0, 5) == 0) *arena<float>(IC_SELF + 0x80) = *arena<float>(0x14030) + 0.1f, *arena<float>(IC_SELF + 0x88) = *arena<float>(0x14038) + 0.2f;
}
static void samphire_colours(Rng &r) { strewn_args(r, 0), samphire_windows(r, 0x14000, {0x118, 0x11c, 0x120, 0x124, 0x128, 0x12c, 0x130}); }
static void samphire_animal(Rng &r) {
    strewn_args(r, 0), nt_handles(), samphire_part<0x13cea98, 0x15000>(r, 0, 0, IC_SELF + 0x114, 0), rpv_global(0x13ceee8) = r.next(), au_floats(r, 0x14030, 0x1403c, 900), ic_self(0x10c) = ic_p(0x14100), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7003366, AuAny, AuW, AuW)});
    if (r.range(0, 1)) *arena<U>(0x14104) = 0;
    if (r.range(0, 2) == 0) { static const float ODD[] = {1e6f, -1e6f, 999999.875f, -999999.875f, 32767, -32768, 32766.9f, -32767.9f}; *arena<float>(0x14030 + (U)r.range(0, 2) * 4) = ODD[r.range(0, 7)]; }
    if (r.range(0, 7) == 0) *arena<U>(0x14030 + (U)r.range(0, 2) * 4) = 0x7fc00000;
}
static void samphire_car(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14040), au_floats(r, 0x14000, 0x14080, 9), ic_self(0x384) = (U)r.range(0, 7), au_floats(r, IC_SELF + 0x790, IC_SELF + 0x79c, 9), au_floats(r, IC_SELF + 0x7a0, IC_SELF + 0x7ac, 9); }
// brakes, sparks
static void samphire_brakes(Rng &r) {
    static const U KINDS[] = {0, 6, 7, 0xe, 0xe, 3, 0xf};
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14100), *arena<U>(0x14010) = KINDS[r.range(0, 6)], ic_self(0x60) = r.range(0, 9) ? 0xd : 3, apt_byte(r, IC_SELF + 0x1c0, 0), ic_self(0x78) = (U)r.range(0, 4), *arena<U>(0x14104) = (U)r.range(-1, 2), *arena<U>(0x14108) = (U)r.range(-1, 2), au_floats(r, 0x1410c, 0x14118, 9), samphire_part<0x12f5544, 0x15000>(r, 0, 0, IC_SELF + 0x44, 0, true);
    if (r.range(0, 9)) apt_set<uint8_t>(IC_SELF + 0x1c0, 0);
    for (U k : {0x70u, 0x288u, 0x28cu}) *arena<float>(IC_SELF + k) = r.range(0, 9) ? tarragon_float(r, 200) - 100 : 0;
}
static U __thiscall samphire_told(U self, const U *place, U reach, const U *news) { return h6_note<0xb75820>(self, place[0], place[1], place[2], reach, news[0]), h6_note<0xb75820>(news[0x41], news[0x42], news[0x43]), dev_next(); }
static void samphire_sparks(Rng &r) { strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0x220) = 13.5f + tarragon_float(r, 3), samphire_part<0x1306c44, 0x15000>(r, 0, 0, IC_SELF + 0x1f0, 0), rpv_global(0x13ceee8) = r.next(); }
// lights
static U __thiscall samphire_light(U self, U which, const U *light) { h6_note<7003367>(self, which); for (U k = 0; k < 0x1f; k++) if (k != 0xe && k != 0xf && k != 0x13 && k != 0x17) dev_note(7003367, light[k]); return dev_note(7003367, *(const uint8_t *)&light[0x1f]), dev_next(); }
static void samphire_lights(Rng &r) { strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x14f00), rpq_table(0x14f00, swift_table(0), {AUV(0x14, 7003368, AuUpTo<6>, AuW, AuW), {0x88, (void *)samphire_light}, AUV(0x8c, 7003369, AuAny, AuW, AuW, AuW)}); }
// a door, a balloon
static void samphire_door(Rng &r) { strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = (U)r.range(0, 5), samphire_part<0x130bbec, 0x15000>(r, 0, 0, IC_SELF + 0x1d4, 0, true), samphire_part<0x130b5c8, 0x15400>(r, 1, 1, 0x15094, 1), au_floats(r, 0x154f0, 0x15530, 9); }
static U __thiscall samphire_swung(float *way, const U *axis, U much) { dev_note(0xbfb0b0, axis[0]), dev_note(0xbfb0b0, axis[1]), dev_note(0xbfb0b0, axis[2]), dev_note(0xbfb0b0, much); for (U k = 0; k < 3; k++) dev_note(0xbfb0b0, ((U *)way)[k]), way[k] = rpx_float(); return dev_next(); }
static U __thiscall samphire_over(U self, U x, U z, float *over, U none) { return h6_note<0x93e7d0>(self, x, z, none), *over = rpx_float(), (dev_next() & ~0xffu) | (dev_next() % 2); }
static void samphire_balloon(Rng &r) {
    strewn_args(r, 0), nt_handles(), samphire_part<0x1341354, 0x15000>(r, 0, 0, IC_SELF + 0x40, 0, true), au_floats(r, 0x15130, 0x1513c, 90), *arena<float>(IC_SELF + 0x230) = r.range(0, 5) ? tarragon_float(r, 6) - 3 : 0, apt_byte(r, IC_SELF + 0x215, 1), rpv_global(0x10edcf8) = (U)r.range(0, 1) * r.next(), rpq_table(IC_SELF + 0xc, swift_table(1), {AUV(0x14, 7003370, AuAny, AuW)});
}
static void samphire_list(Rng &r) { strewn_args(r, 0), samphire_windows(r, 0x14000, {0xfc, 0x124, 0x128, 0x12c, 0x130, 0x134, 0x158}), sweetflag_window(r, IC_SELF), *arena<float>(IC_SELF + 0x84) += 300, au_floats(r, 0x14f00, 0x14f08, 300), rpq_table(0x14000, swift_table(3), {AUV(0xf4, 7003371, AuAt<0x14f00>, AuW, AuX)}); }
// before a car
static U __thiscall samphire_where(U self, U along, U none, float *place, U *turn, U *more, U half, U a, U b, U c, U d, U e) { h6_note<0x5da220>(self, along, none, half, a, b, c, d, e); for (U k = 0; k < 3; k++) place[k] = rpx_float(); return betony_rows(turn), *more = dev_next(), (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __thiscall samphire_first(U self, U one, float *place, U *turn) { h6_note<0x5c58b0>(self, one); for (U k = 0; k < 3; k++) place[k] = rpx_float(); return betony_rows(turn), dev_next(); }
static U __thiscall samphire_ahead(U self, U part, float *place, U *turn, U half, U a, U b, U c, U d, U e) { h6_note<0x5c4eb0>(self, part, half, a, b, c, d, e); for (U k = 0; k < 3; k++) place[k] = rpx_float(); return betony_rows(turn), dev_next(); }
static void samphire_before(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), rpq_table(0x14040, swift_table(0), {AUV(0x94, 7003372, AuAny, AuW)}), ic_self(0x5d4) = ic_p(0x14100), *arena<float>(0x14208) = tarragon_float(r, 12); }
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
            {0xaebd40, samphire_gauge, nothing, {AU(6ace50, AuAny, AuW), AUC(402f70, AuAny), {0x695e80, (void *)samphire_line}, {0xddd040, (void *)samphire_root}}, {0x13ce434}, 3000},
            {0xaea080, samphire_gauge, nothing, {AU(6ace50, AuAny, AuW), AUC(402f70, AuAny), {0x695e80, (void *)samphire_line}, {0xddd040, (void *)samphire_root}}, {0x13ce434}, 3000},
            {0x7d4450, samphire_lamp, nothing, {{0x7ce320, (void *)&samphire_pose<0x7ce320, U>}, SAMPHIRE_TURNS, AU(9d4fc0, AuAny, AuW, AuIn<3>), {0x9d5040, (void *)betony_turned}}, {0x13417cc}, 40000},
            {0xbd6bb0, samphire_flat, given_two, {}, {}, 40000},
            {0x4c5b60, samphire_nearest, given_four, {{0x5beb30, (void *)&betony_point<0x5beb30, 3, U>}, {0x5c07f0, (void *)&samphire_pose<0x5c07f0, U>}}, {0x12f5300, 0x12f5608}, 40000},
            {0x5f07b0, samphire_faces, given, {SAMPHIRE_TURNS, {0xbed820, (void *)&betony_square<0xbed820>}, AU(5eb1b0, AuAny, AuW, AuIn<16>)}, {0x12f565c}, 40000},
            {0xacb270, samphire_colours, nothing, {AU(acb0e0, AuAny, AuW), SAMPHIRE_PUT, {0x41cb90, (void *)brief_picture}, ref_gone, AU(6b0230, AuAny, AuW, AuX, AuW)}, {}, 20000},
            {0xb3ea20, samphire_animal, nothing, {AU(b45c30, AuAny, AuW), known, AU(b448b0, AuAt<0x14000>, AuW), AU(b718a0, AuAny, AuW, AuW), AU(b3d8b0, AuAny, AuW), chance}, {0x13cea98, 0x13ceee8}, 40000},
            {0x50e210, samphire_car, given_two, {SAMPHIRE_TURNS, AU(869400, AuAny, AuW, AuIn<16>), AU(868000, AuAny, AuW, AuW)}, {}, 40000},
            {0x5703e0, samphire_brakes, given_two, {AU(56b690, AuAny, AuW), AU(5a15c0, AuFloat, AuW)}, {0x12f5544}, 40000},
            {0xbafef0, samphire_sparks, given, {AU(4c0450, AuAny, AuW, AuW), AU(4c3610, AuFloat, AuW), AU(4de250, AuAny, AuW, AuW), AU(baef20, AuAny, AuW), {0xbae8e0, (void *)&samphire_pose_of<0xbae8e0>}, {0xb75820, (void *)samphire_told}}, {0x1306c44, 0x13ceee8}, 20000},
            {0x454cb0, samphire_lights, by_itself, {}, {0x13d0db8}, 4000},
            {0x5864e0, samphire_door, answers_of, {{0x585870, (void *)&samphire_pose<0x585870, U>}, AUC(40a010, AuAt<0x14700>), AU(71b370, AuAny, AuW, AuIn<3>, AuW), AU(71c730, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x130bbec, 0x130b5c8}, 40000},
            {0x98bc80, samphire_balloon, nothing, {{0xbfb0b0, (void *)samphire_swung}, AUC(40a090, AuAt<0x14b00>), AU(8f6760, AuFloat, AuW, AuW, AuW, AuW), AUC(436770, AuAny), {0x93e7d0, (void *)samphire_over}, AUF(4797b0, AuAny, AuW, AuB)}, {0x1341354, 0x10edcf8}, 40000},
            {0x4b7360, samphire_list, nothing, {SAMPHIRE_PUT}, {}, 40000},
            {0x4ef6c0, samphire_before, given, {{0x5da220, (void *)samphire_where}, {0x5c58b0, (void *)samphire_first}, AU(bc78f0, AuFloat, AuW), {0x5c4eb0, (void *)samphire_ahead}, SAMPHIRE_TURNS}, {}, 40000},
        });
    }
#endif
