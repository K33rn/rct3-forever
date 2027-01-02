// A stall's wares, and the waters drawn (forever/src/rewrite/repeats_zzzzzzzzn.cpp).
#if EQUIV_PART == 1
// wares
struct ChicoryWarmth { typedef float T; static float out(U) { return (float)(int)(dev_next() % 400) / 10; } };
template <U TOP, U OVER> struct ChicoryPart { typedef float T; static float out(U) { return (float)(int)(dev_next() % TOP) / OVER; } };
typedef ChicoryPart<40, 90> ChicoryBad;
typedef ChicoryPart<100, 100> ChicoryFills;
struct ChicoryNone { typedef U T; static U out(U) { return (dev_next() & ~0xffu) | (dev_next() % 9 == 0); } };
static U __thiscall chicory_ware(U self, U i) { return h6_note<0x591dd0>(self, i), ic_p(0x16000 + i % 5 * 0x100); }
static void __stdcall chicory_rows(U *all, U size, U many, U make) { dev_note(0x402b90, size), dev_note(0x402b90, many), dev_note(0x402b90, make); for (U k = 0; k < many * 3; k++) all[k] = 0; }
static long double __cdecl chicory_chance() { dev_note(0x475180, 1); const U v = dev_next(); return v % 5 == 0 ? (long double)(v >> 8 & 0xff) / 20000 : (long double)(v >> 8 & 0xffff) / 65536; }
static U __thiscall chicory_told(U *self, U which, BryonyRef who) { h6_note<7004227>((U)(uintptr_t)self, which), dev_note(7004227, h6_at((void *)(uintptr_t)who.words[1])); return nt_plain_gone(who.words), dev_next(); }
static void chicory_wares(Rng &r) {
    static const U WHAT[] = {3, 9, 9, 9, 9, 9, 9, 9, 0xa, 0xa, 0xb, 0xc, 4, 8, 0xd, 2}, FLAGS[] = {0, 1, 2, 3, 8, 0x40, 0x1040, 0x100, 0x200, 0x2000, 0x10000, 0x20000, 0x80000, 0x40000000};
    strewn_args(r, 2), nt_handles(), *arena<U>(0x34) = 0x8000;
    *arena<U>(0x60) = WHAT[r.range(0, 15)];
    rpv_global(0x12f4c64) = 0, rpv_global(0x12f5494) = 1, rpv_global(0x12f4e84) = 2, rpv_global(0x12f5484) = 1, rpv_global(0x130694c) = 0;
    rsr_ref(r, 0x14f00, ic_p(0x14200), 0, 0x15300), *arena<U>(0x15300 + 13 * 4) = *arena<U>(0x15300 + 12 * 4), ic_self(0x1c0) = ic_p(0x15300);
    rsr_ref(r, 0x14f20, ic_p(0x14f80), 1, 0x15400), rsr_ref(r, IC_SELF + 0x2c0, r.range(0, 4) ? ic_p(0x15410) : 0, 2, 0x15500), rsr_ref(r, IC_SELF + 0x320, ic_p(0x14600), 0, 0x15600);
    rpq_table(IC_SELF, swift_table(0), {{0xe0, (void *)bryony_says}}), rpq_table(0x14200, swift_table(1), {AUV(0x84, 7004228, AuUpTo<300>, AuW), AUV(0xe0, 7004229, AuAny, AuW, AuW)}), rpq_table(0x14340, swift_table(2), {AUV(0x3c, 7004230, AuNo, AuW)}), rpq_table(IC_SELF + 0x400, swift_table(3), {{0, (void *)chicory_told}});
    const U many = (U)r.range(0, 5);
    *arena<U>(0x14408) = ic_p(0x14700);
    for (U k = 0; k <= many; k++) *arena<U>(0x14700 + k * 8) = k < many ? ic_p(0x14708 + k * 8) : 0;
    for (U k = 0; k < 5; k++) {
        *arena<U>(0x1609c + k * 0x100) = ic_p(0x16800 + k * 0x80);
        *arena<U>(0x16828 + k * 0x80) = FLAGS[r.range(0, 13)] | FLAGS[r.range(0, 13)] | (r.range(0, 1) ? FLAGS[r.range(0, 13)] : 0), *arena<U>(0x1685c + k * 0x80) = (U)r.range(0, 9);
    }
    *arena<U>(IC_SELF + 0x120) = (U)r.range(0, 2) | (U)r.range(0, 1) << 8, ic_self(0x190) = (U)r.range(6, 9), ic_self(0x2e8) = (U)r.range(0, 5), ic_self(0x44c) = (U)(r.range(0, 1) ? r.range(0, 300) : r.range(0, 3000)), ic_self(0x464) = (U)r.range(0, 99), ic_self(0x478) = (U)r.range(0, 5), ic_self(0x558) = r.next() & ~0xff00u | (U)r.range(0, 1) << 8;
    for (U k = 0x41c; k < 0x430; k += 4) *arena<float>(IC_SELF + k) = (float)r.real(0, 1);
    *arena<float>(IC_SELF + 0x430) = (float)r.real(0, 1.5);
    rpv_global(0x1341930) = aspen_or_none(r, 0x14a00), *arena<float>(0x14a5c) = (float)r.real(9, 35), *arena<U>(0x14a6c) = (U)r.range(0, 5), rpv_global(0x1305dd8) = aspen_or_none(r, 0x14b00), *arena<U>(0x14b68) = r.next();
    *arena<U>(0x14c00) = r.range(0, 1) ? 0xe : r.next();
}
// waters
static U __thiscall chicory_light(U self, U *to, U which) { h6_note<7004231>(self, which); for (U k = 0; k < 0x1a; k++) to[k] = dev_next(); for (U k = 5; k < 0x17; k++) ((float *)to)[k] = rpx_float(); if (dev_next() % 6 == 0) to[20] = to[21] = to[22] = 0; return dev_next(); }
static U __thiscall chicory_turned(float *its, U angle) { dev_note(0xc20830, angle); for (U k = 0; k < 16; k++) dev_note(0xc20831, ((U *)its)[k]), its[k] = rpx_float() / 9; return dev_next(); }
static void __thiscall chicory_gone(U its) { dev_note(7004232, its); }
static void chicory_waters(Rng &r) {
    static const float LEVELS[] = {0, 1.5f, 3.3f};
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = r.next() & ~0xffu | (U)(r.range(0, 3) != 0);
    const U first = (U)r.range(0, 1), many = (U)r.range(0, 4), gone = (U)r.range(0, 2);
    ic_self(0x64) = ic_p(0x14000), ic_self(0x7c) = first, ic_self(0x80) = first + many, ic_self(0x74) = gone, ic_self(0x68) = gone + many;
    for (U k = 0; k < 6; k++) {
        const U its = 0x14200 + k * 0x80;
        *arena<U>(0x14000 + k * 4) = r.range(0, 5) ? ic_p(its) : 0;
        *arena<U>(its + 0x20) = r.range(0, 2) ? r.next() | 1 : 0, *arena<U>(its + 0x24) = ic_p(0x14600 + k * 0x40), *arena<U>(its + 0x28) = (U)r.range(0, 6), *arena<U>(its + 0x2c) = r.next() & ~(r.range(0, 1) ? 0 : 0xffu), *arena<float>(its + 0x30) = LEVELS[r.range(0, 2)];
    }
    ic_self(0xa8) = aspen_or_none(r, 0x14100), ic_self(0xac) = r.range(0, 1) ? ic_p(0x14140) : 0, ic_self(0xb0) = aspen_or_none(r, 0x14180), ic_self(0xb4) = (U)r.range(0, 4), ic_self(0xb8) = r.range(0, 5) ? ic_p(0x14200 + (U)r.range(0, 4) * 0x80) : 0;
    rpq_table(0x14b00, swift_table(0), {AUV(0x44, 7004233, AuAny, AuW, AuW), {0x7c, (void *)chicory_light}, AUV(0x88, 7004234, AuAny, AuW, AuW, AuIn<26>), AUV(0x8c, 7004235, AuAny, AuW, AuW, AuW), AUV(0xb0, 7004236, AuAny, AuW, AuW, AuW), AUV(0xb8, 7004237, AuAny, AuW, AuW, AuIn<16>)});
    rpq_table(0x15000, swift_table(1), {AUV(0, 7004238, AuAny, AuW, AuW), AUV(8, 7004239, AuMaybe<0x14c00>, AuW, AuW, AuW, AuW), AUV(0xc, 7004240, AuAny, AuW)}), rpq_table(0x15080, swift_table(2), {AUV(4, 7004232, AuAny, AuW)});
    *arena<U>(0x15004) = (U)r.range(1, 3), *arena<U>(0x15084) = (U)r.range(1, 3);
    rpv_global(0x13d0db8) = ic_p(0x14b00), rpv_global(0x12f018c) = ic_p(0x14840), *arena<U>(0x14864) = ic_p(0x14880), *arena<U>(0x1488c) = r.next() & ~0xffu | (U)(r.range(0, 5) == 0);
    for (const U its : {0x133b4cc, 0x13d0e34, 0x13d0e04}) rpv_global(its) = r.next();
    rpv_global(0x133a2c8) = (U)r.range(0, 1), rpv_global(0x10edb00) = (U)r.range(0, 1), rpv_global(0x133a26c) = (U)r.range(0, 1), rpv_global(0x133a174) = aspen_or_none(r, 0x14900), rpv_global(0x1103c58) = ic_p(0x15800), *arena<U>(0x15b1c) = ic_p(0x15c00);
    for (U k = 0; k < 12; k++) *(float *)(uintptr_t)(0x1400280 + k * 4) = (float)r.real(-1, 1);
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
            {0x764790, chicory_wares, [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]) & 0xff; }, {AUC(9ead70, AuAt<0x14a00>), AUC(6c1da0, AuAt<0x14b00>), {0x475180, (void *)chicory_chance}, {0xbcdfd0, (void *)campanula_room}, AUC(bce010, AuAny, AuW), {0x402b90, (void *)chicory_rows}, {0x591dd0, (void *)chicory_ware}, {0x40f6e0, (void *)feels_of}, {0x42e030, (void *)feels_empty}, {0x805700, (void *)nt_handle}, {0x805750, (void *)feels_none}, AU(8055c0, AuAny, AuW, AuW), AU(758b10, AuMaybe<0x14c40>, AuW), AU(772ef0, AuAny, AuW, AuW), AU(7cf180, AuAny, AuW, AuW), AU(7f4940, ChicoryBad, AuW), AU(784840, ChicoryNone, AuW, AuW), AU(783b30, ChicoryNone, AuW, AuW), AU(758880, AuYes, AuW, AuW), AU(a30550, AuUpTo<4>, AuW, AuW), AU(7837d0, ChicoryNone, AuW, AuW, AuW), AU(a32440, AuFloat, AuW), AU(a32200, ChicoryFills, AuW), AU(a32320, ChicoryFills, AuW), AU(bb5160, AuAt<0x14c00>, AuW), AU(49b610, AuYes, AuW, AuW, AuW), AU(a301b0, AuUpTo<100>, AuW), AU(a339e0, AuUpTo<220>, AuW, AuW), AU(a32910, AuUpTo<4>, AuW), AU(a329e0, AuUpTo<4>, AuW), AU(7c31e0, AuAny, AuW, AuW, AuW), AU(4bf150, AuAny, AuW, AuW), AU(595600, AuYes, AuW, AuW, AuW), AU(7cfee0, AuYes, AuW, AuW, AuW)}, {0x12f4c64, 0x12f5494, 0x12f4e84, 0x12f5484, 0x130694c, 0x1341930, 0x1305dd8}, 60000},
            {0x9493a0, chicory_waters, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, wordy_texts({AUC(425920, AuAny), AU(95dc50, AuMaybe<0x141c0>, AuW), AU(4548d0, AuAny, AuOut<32>), {0xc20830, (void *)chicory_turned}, AU(4377e0, AuAny, AuW, AuH, AuIn<16>), AU(9103a0, AuYes, AuW), {0xbec340, (void *)alkanet_corners}, {0xbe8fe0, (void *)alkanet_shape}, AU(bdf180, AuAny, AuW, AuX), AU(cd63a0, AuAny, AuW, AuW, AuW), AUF(9592d0, AuAny, AuW, AuW, AuW), AUF(959ae0, AuAny, AuW, AuW, AuW), AU(90d510, AuAny, AuW, AuW), AU(9640f0, AuAny, AuW, AuW), AU(90c7d0, AuAny, AuW, AuW, AuW, AuW), AU(90cae0, AuAny, AuW, AuW, AuW, AuW), {0x9288f0, (void *)&vervain_made<0x9288f0, 0x133a174, 0x14900, U, U, U>}, AU(910460, AuAny, AuW), AU(90dea0, AuAny, AuW), AU(949090, AuAny, AuW), AU(949120, AuAny, AuW), AU(9fcaf0, AuAny, AuW), AU(92c990, AuAny, AuW), AU(904170, AuAny, AuW), AU(800860, AuAny, AuW)}), {0x13d0db8, 0x12f018c, 0x133b4cc, 0x13d0e34, 0x13d0e04, 0x133a2c8, 0x10edb00, 0x133a26c, 0x133a174, 0x1103c58, 0x1400280, 0x1400284, 0x1400288, 0x140028c, 0x1400290, 0x1400294, 0x1400298, 0x140029c, 0x14002a0, 0x14002a4, 0x14002a8, 0x14002ac}, 60000},
        });
    }
#endif
