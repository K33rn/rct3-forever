// One figure of many drawn with its picture or its shadow, and the water on each side of a tile (forever/src/rewrite/repeats_zzzzzzr.cpp).
#if EQUIV_PART == 1
// some of the game's own words put in place for a run, and what has become of them kept where it is compared
template <U FROM, U BYTES, U KEPT, class F> static U clematis_kept(F run) {
    static uint8_t before[BYTES];
    memcpy(before, &rpv_global(FROM), BYTES), memcpy(&rpv_global(FROM), arena<void>(KEPT), BYTES);
    const U given = run();
    memcpy(arena<void>(KEPT), &rpv_global(FROM), BYTES), memcpy(&rpv_global(FROM), before, BYTES);
    return given;
}
// a figure drawn
enum : U { CLEMATIS_CLOCKS = 0x130c010, CLEMATIS_CLOCK_BYTES = 0xd90, CLEMATIS_CLOCKS_KEPT = 0x15000 };
static U *__thiscall clematis_light(U *to, U a, U b, U c, U d) { h6_note<0xcd8a60>(a, b, c, d); for (U k = 0; k < 0x50; k++) to[k] = dev_next(); return to; }
static U __thiscall clematis_light_drawn(U *light, U device, U a, U b) { h6_note<0xcd8520>(device, a, b); for (U k = 0; k < 0x50; k++) dev_note(0xcd8521, light[k]); return dev_next(); }
static void __fastcall clematis_settings(U *to) { dev_note(0xcdb780, 1); for (U k = 0; k < 6; k++) to[k] = dev_next(); }
static void __thiscall clematis_set(U *settings, U a, U b) { dev_note(0xcdb7b0, a), dev_note(0xcdb7b0, b), settings[0] = dev_next(), settings[3] = dev_next(); }
static void __thiscall clematis_set_so(U *to, const U *settings) { for (U k = 0; k < 6; k++) dev_note(0xcd93a0, settings[k]); to[0] = dev_next(), to[4] = dev_next(); }
static U __thiscall clematis_pictured(U *, const U *picture, const U *stages, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(0x85b290, *picture), dev_note(0x85b291, *stages), dev_next(); }
static U __thiscall clematis_shadow(U self, const U *where, U wide, U high, U colour, const U *up, const U *edges) {
    h6_note<0x4093d0>(self, wide, high, colour);
    for (U k = 0; k < 3; k++) dev_note(0x4093d1, where[k]), dev_note(0x4093d2, up[k]);
    for (U k = 0; k < 4; k++) dev_note(0x4093d3, edges[k]);
    return dev_next();
}
static void clematis_figure(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14200), arena<U>(0x60)[2] = (U)r.range(0, 2), au_floats(r, 0x14000, 0x14040, 90), *arena<U>(0x14218) = ic_p(0x14300);
    for (U k = 0; k < 3; k++) *arena<U>(0x14300 + k * 4) = ic_p(0x14400 + k * 0x40), *arena<U>(0x14400 + k * 0x40) = (U)r.range(0, 5), au_floats(r, 0x1442c + k * 0x40, 0x14438 + k * 0x40, 30);
    for (U at : {0x130c378u, 0x130ca48u, 0x130c010u, 0x130c6e0u}) *arena<U>(CLEMATIS_CLOCKS_KEPT + at - CLEMATIS_CLOCKS + 0x328) = (U)r.range(0, 9), apt_byte(r, CLEMATIS_CLOCKS_KEPT + at - CLEMATIS_CLOCKS + 0x354, 1);
    rpv_global(0x13d0db8) = ic_p(0x14800), rpq_table(0x14800, swift_table(0), {AUV(0xac, 7003560, AuAny, AuW, AuW, AuW)}), *arena<U>(0x14c00) = ic_p(0x14d00);
    for (U at : {0x12f0058u, 0x13d0e34u, 0x13d0e04u, 0x10ec9e4u, 0x10ff9c4u, 0x130baccu}) rpv_global(at) = r.next();
}
// the water on each side
static U *clematis_side(U *to, U handle, U part, U known, U which) { return feels_joined(to, handle), to[0] = 0xf75b08, to[5] = part, to[6] = known, to[7] = which, to; }
static U *__fastcall clematis_no_side(U *to) { return dev_note(0x815ef0, 1), clematis_side(to, feels_none(), 0, 1, ~0u); }
static void __stdcall clematis_sides(U *all, U size, U many, U make, U unmake) { h6_note<0xddcf99>(size, many, make, unmake); for (U k = 0; k < many; k++) clematis_no_side(all + k * 8); }
static void __stdcall clematis_sides_gone(U *all, U size, U many, U unmake) { h6_note<0xddcf39>(size, many, unmake); for (U k = many; k--;) dev_note(0xddcf3a, all[k * 8 + 7]), nt_plain_gone(all + k * 8); }
static void __thiscall clematis_is(U *side, const U *other_one) { h6_note<0x8156c0>(side[0], side[7], other_one[0], other_one[5]), dev_note(0x8156c1, other_one[6] & 0xff), side[5] = other_one[5], side[6] = other_one[6] & 0xff; }
static U *__thiscall clematis_lent(U *to, U what) { return dev_note(0x815910, what), feels_joined(to, nt_handle(what)), to[0] = 0xf75b08, to[5] = what, to[6] = 1, to; }
static U *__thiscall clematis_copied(U *to, const U *from) { return dev_note(0x820b50, from[5]), clematis_side(to, from[1], from[5], from[6] & 0xff, from[7]); }
static U __thiscall clematis_beside(U self, U side, U level, U *to, U is_last) { return h6_note<0x821020>(self, side, level, is_last & 0xff), to[5] = ic_p(0x15000 + dev_next() % 3 * 0x200), to[6] = 1, to[7] = dev_next() % 4, dev_next() % 4 != 0; }
struct ClematisSide { U words[8]; };
static void clematis_side_seen(U at, ClematisSide &side) { dev_note(at, side.words[5]), dev_note(at, side.words[6] & 0xff), dev_note(at, side.words[7]), rpn_let_go(at, side.words); }
static void __thiscall clematis_starts(U self, ClematisSide own, U level) { h6_note<7003561>(self, level), clematis_side_seen(7003562, own); }
static void __thiscall clematis_turns(U self, ClematisSide own, U *corners, ClematisSide found, U level) {
    h6_note<7003563>(self, level), clematis_side_seen(7003564, own), clematis_side_seen(7003565, found);
    for (U k = 0; k < 4; k++) dev_note(7003566, corners[k * 8 + 5]), dev_note(7003567, corners[k * 8 + 7]);
}
static void clematis_water(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = ic_p(0x14f00), *arena<float>(0x14f0c) = r.range(0, 19) ? tarragon_float(r, 1) : 0, ic_self(0x58 + 0xc) = ic_p(0x14000);
    rpv_global(0x130b3d8) = 0, rpv_global(0x130b530) = 1, rpv_global(0x130b540) = 2, rpv_global(0x133a380) = r.next(), rpv_global(0x13429a8) = aspen_or_none(r, 0x16000), *(float *)&rpv_global(0x130b4e4) = tarragon_float(r, 3), *(float *)&rpv_global(0x130b4d4) = tarragon_float(r, 3);
    au_floats(r, 0x14d20, 0x14d2c, 120), au_floats(r, 0x16160, 0x1616c, 120), au_floats(r, 0x16360, 0x1636c, 120), au_floats(r, 0x16960, 0x1696c, 120), *arena<U>(0x16048) = aspen_or_none(r, 0x16800);
    swift_ref(r, IC_SELF + 0x58 + 0x84, 0x14, ic_p(0x14600), 1, 0), swift_ref(r, 0x14650, 0x14, ic_p(0x14800 + (U)r.range(0, 1) * 0x100), 0, 1);
    for (U s = 0; s < 4; s++) {
        *arena<U>(0x14004 + s * 12) = ic_p(0x14100 + s * 0xa0);
        for (U l = 0; l < 4; l++) {
            const U at = 0x14100 + s * 0xa0 + l * 0x28;
            *arena<U>(at) = r.range(0, 2) ? r.next() : ~0u, *arena<float>(at + 4) = r.real(-1, 4), *arena<U>(at + 0x24) = (U)r.range(0, 4), swift_ref(r, at + 8, 0x14, r.range(0, 9) ? ic_p(0x14800 + (U)r.range(0, 5) / 5 * 0x100) : 0, 0, 2 + s * 4 + l);
        }
    }
    if (r.range(0, 5) == 0) *arena<U>(0x14664) = 0, *arena<uint8_t>(0x14668) = 1;
    for (U k = 0; k < 2; k++) rpq_table(0x14800 + k * 0x100, swift_table(0), {{0x20, (void *)clematis_starts}, {0x1c, (void *)clematis_turns}});
    for (U k = 0; k < 3; k++) for (U s = 0; s < 4; s++) swift_ref(r, 0x15000 + k * 0x200 + 0x6c + s * 0x1c, 0x14, r.range(0, 1) ? ic_p(0x15000 + (U)r.range(0, 2) * 0x200) : 0, 2, 20 + k * 4 + s);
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
            {0x85b3c0, clematis_figure, [](void *fn) { return clematis_kept<CLEMATIS_CLOCKS, CLEMATIS_CLOCK_BYTES, CLEMATIS_CLOCKS_KEPT>([fn] { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }); }, wordy_texts({AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x4363d0, (void *)broom_time}, AUC(cec500, AuAny), AU(cec560, AuAny, AuW, AuW, AuW, AuW), AU(cf1290, AuAny, AuW, AuW, AuW), AUF(ccce30, AuAny, AuW, AuW), {0xcd8a60, (void *)clematis_light}, {0xbedac0, (void *)bright_along}, {0xcdb780, (void *)clematis_settings}, {0xcdb7b0, (void *)clematis_set}, {0xcd93a0, (void *)clematis_set_so}, {0x403f30, (void *)&bright_ref<0x403f30>}, {0xcd8520, (void *)clematis_light_drawn}, AU(bd1880, AuAny, AuW), AU(cd83b0, AuAny, AuW), {0x402c40, (void *)willow_colour}, AU(cc1a20, AuMaybe<0x14e00>, AuW), AU(cc1c60, AuAny, AuW), AU(4258f0, AuAt<0x14c00>, AuW, AuW), {0x85b290, (void *)clematis_pictured}, {0xbdf160, (void *)&h6_lookup<0xbdf160>}, AU(cc1f30, AuAt<0x14e80>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0x4093d0, (void *)clematis_shadow}, AU(cc2090, AuAny, AuW)}), {0x12f0058, 0x13d0db8, 0x13d0e34, 0x13d0e04, 0x10ec9e4, 0x10ff9c4, 0x130bacc}, 20000},
            {0x821e90, clematis_water, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF + 0x58), *arena<U>(0x60)), 0u; }, {handle, let_go, AU(833850, AuAt<0x14c00>, AuW), AUC(a63450, AuAt<0x16000>), AU(94dcc0, AuAny, AuW, AuW, AuW), AU(94eeb0, AuAny, AuW, AuW, AuW), AU(820ba0, AuUpTo<3>, AuW, AuW, AuW), {0x815ef0, (void *)clematis_no_side}, {0x8156c0, (void *)clematis_is}, {0x821020, (void *)clematis_beside}, {0xddcf99, (void *)clematis_sides}, {0xddcf39, (void *)clematis_sides_gone}, AU(81fa00, AuMaybe<0x15200>, AuW, AuW), {0x815910, (void *)clematis_lent}, {0x820b50, (void *)clematis_copied}, AU(8055c0, AuAny, AuW, AuW)}, {0x130b3d8, 0x130b530, 0x130b540, 0x133a380, 0x13429a8, 0x130b4e4, 0x130b4d4}, 40000},
        });
    }
#endif
