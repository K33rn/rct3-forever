// What is heard of a train (forever/src/rewrite/repeats_zzzzzzzzt.cpp).
#if EQUIV_PART == 1
struct MedickSeat { typedef U T; static U out(U) { return dev_next() % 8 ? ic_p(0x15100 + dev_next() % 2 * 0x40) : 0; } };
struct MedickGuest { typedef U T; static U out(U) { return dev_next() % 8 ? ic_p(0x17000 + dev_next() % 2 * 0x200) : 0; } };
static U __fastcall medick_looks(U its) { dev_note(0xbb3e70, its); return ic_p(0x14900); }
static void medick_train(Rng &r) {
    strewn_args(r, 1), nt_handles(), comfrey_loud(r), rc_noise(r, 0x15000, 0x19000), rpv_global(0x12f5544) = 1, rsr_ref(r, IC_SELF + 0x48, ic_p(0x14000), 1, AU_D);
    *arena<float>(0x60) = r.range(0, 1) ? r.real(0, 0.1f) : r.real(0, 0.8f);
    rpq_table(0x14000, swift_table(0), {AUV(0x38, 7004255, AuUpTo<2>, AuW)}), *arena<U>(0x1438c) = (U)(r.range(0, 7) ? 3 : 8), *arena<U>(0x146f4) = ic_p(0x14800), *arena<uint8_t>(0x14900) = (uint8_t)(r.range(0, 3) ? 1 : 0x13);
    // how it moves
    for (U at : {0xc0u, 0xf0u, 0x130u}) *arena<uint8_t>(0x15000 + at) = (uint8_t)(r.range(0, 19) ? r.range(1, 255) : 0);
    au_floats(r, 0x15020, 0x15040, 90);
    const float fast = r.range(0, 1) ? 3.0f : 12.0f;
    au_floats(r, 0x150d0, 0x150dc, fast), *arena<float>(0x15110) = r.range(0, 1) ? r.real(-5, 10) : r.real(10, 60);
    // the sounds there are
    const U screams = (U)(r.range(0, 1) ? r.range(0, 3) : 0);
    for (U k = 0; k < 3; k++) ic_self(0x2e8 + k * 4) = ic_p(0x15e00 + k * 0x80), rpq_table(0x15e00 + k * 0x80, swift_table(3), {AUV(0, 7004256, AuAny, AuW, AuW)});
    for (U at : {0x15c00u, 0x15d00u, 0x15e00u, 0x15e80u, 0x15f00u}) *arena<U>(at + 0xc) = ic_p(0x18000 + (at & 0xf80)), *arena<U>(at + 0x10) = (U)r.range(0, 4) * 64 & 0xff, *arena<uint8_t>(at + 0x11) = (uint8_t)r.range(0, 1), *arena<U>(at + 0x18) = (U)r.range(0, 3), *arena<float>(at + 0x28) = r.real(0.5f, 2), *arena<float>(at + 0x34) = r.real(0.5f, 9);
    ic_self(0x2f4) = screams;
    for (U k = 0; k < 8; k++) *arena<U>(0x15804 + k * 0x40) = r.range(0, 5) ? ic_p(0x15c00) : 0;
    const bool has_all = r.range(0, 2);
    for (U k = 0; k < 6; k++) ic_self(0x2b0 + k * 4) = has_all || r.range(0, 1) ? ic_p(0x15800 + k * 0x40) : 0;
    ic_self(0x2c8) = r.range(0, 4) ? ic_p(0x15980) : 0, ic_self(0x2cc) = r.range(0, 4) ? ic_p(0x159c0) : 0, ic_self(0x2dc) = r.range(0, 1) ? ic_p(0x15d00) : 0;
    // what it does
    ic_self(0x60) = ic_one_of(r, 1, 3, 0x12, 0x2d, 0xd), ic_self(0xc4) = (U)r.range(-1, 4), ic_self(0x26c) = (U)(r.range(0, 9) ? r.range(0, 3) : r.range(-1, 5)), *(float *)&ic_self(0x270) = r.real(0, 1.1f), ic_self(0x300) = (U)r.range(-1, 4), ic_self(0x304) = (U)r.range(0, 1);
    *(float *)&ic_self(0x70) = r.range(0, 1) ? r.real(-0.02f, 0.02f) : r.real(-9, 9), *(float *)&ic_self(0x2d0) = r.real(-0.2f, 3), *(float *)&ic_self(0x2d4) = r.real(0, 1), *(float *)&ic_self(0x2e4) = r.real(0, 1.1f), *(float *)&ic_self(0x2f8) = r.range(0, 3) ? r.real(0, 1) : 0;
    for (U at : {0x1c0u, 0x2d8u, 0x2d9u, 0x2e0u, 0x2fcu}) apt_set(IC_SELF + at, (uint8_t)(r.range(0, 1) ? 0 : r.range(1, 255)));
    *arena<U>(0x1559c) = r.next(), *arena<U>(0x15614) = ic_p(0x15700), *arena<U>(0x1573c) = (U)r.range(0, 1);
    for (U k = 0; k < 2; k++) apt_byte(r, 0x17121 + k * 0x200, 1);
    for (U at : {0x1301390u, 0x12f9308u, 0x12fd5fcu, 0x130363cu, 0x12fa958u, 0x12ff704u, 0x1303dacu, 0x12fcd04u, 0x12f9404u, 0x12fc118u}) rpv_global(at) = r.next();
    for (U at : {0x1303348u, 0x13017b8u, 0x12ff1c4u, 0x12f8bd0u, 0x1302e5cu}) rpv_global(at) = r.range(0, 3) ? r.next() | 1 : 0;
}
#define MEDICK_SAYS 0x12f5544, 0x12f5358, 0x12f535c, 0x12f5364, 0x1303348, 0x13017b8, 0x12ff1c4, 0x12f8bd0, 0x1302e5c, 0x1301390, 0x12f9308, 0x12fd5fc, 0x130363c, 0x12fa958, 0x12ff704, 0x1303dac, 0x12fcd04, 0x12f9404, 0x12fc118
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
            {0x570bd0, medick_train, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({{0xbcdfc0, (void *)peony_alloc}, {0x475180, (void *)rpj_chance}, AU(569dc0, AuAt<0x15000>, AuW, AuW), AU(5636a0, AuUpTo<7>, AuW), AU(56a0c0, MedickSeat, AuW, AuW), AU(4d1840, MedickSeat, AuW), AU(4712b0, MedickGuest, AuW), {0x47d160, (void *)osier_sound}, AU(ce4770, AuAny, AuW, AuW), AU(ce4780, AuAny, AuW, AuW), AU(bb4280, AuAny, AuW), {0xbb3e70, (void *)medick_looks}, AU(561240, AuAt<0x15200>, AuW, AuW), AU(579b90, AuAny, AuW, AuIn<3>), AU(579bd0, AuAny, AuW, AuIn<3>), AU(579c10, AuAny, AuW, AuW), AU(579c50, AuAny, AuW, AuB), AU(579d40, AuAny, AuW, AuW)}), {COMFREY_LOUD, MEDICK_SAYS}, 60000},
        });
    }
#endif
