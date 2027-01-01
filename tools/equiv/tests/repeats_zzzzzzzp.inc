// A file in a list, a panel's pictures, a seller's model and all that flies from it (forever/src/rewrite/repeats_zzzzzzzp.cpp).
#if EQUIV_PART == 1
struct SpeedwellText { template <U AT> static void in(U v) { nb_note(AT, *(U **)(uintptr_t)v); } };   // (where a text is kept)
// a file
static U __thiscall speedwell_name(U self, U *to, U file) { return h6_note<0x420590>(self, file), *to = dev_next() % 3 ? wordy_any() : wordy_text(".."), dev_next(); }
static U **__thiscall speedwell_cut(U self, U **to, U **name, U font, U width, const U *size) {
    h6_note<0x69a000>(self, font, width, size[0], size[1]), nb_note(0x69a000, *name);
    if (dev_next() % 3) *to = (U *)(uintptr_t)wordy_any();
    else ++(*name)[0], *to = *name;
    return to;
}
static U *__thiscall speedwell_picture(U *ref, const char *name, U table, U one) { return ra_letters(0x41cb90, name), h6_note<0x41cb90>(table, one), ref[2] = ic_p(0x14800), ref; }
static void speedwell_letters(Rng &r) { rpv_global(0x12f84c8) = r.range(0, 2) ? ic_p(0x14900) : 0, *(float *)&rpv_global(0x1302bd8) = r.real(0.5f, 2), rpv_global(0x13037e0) = r.next(); }
static void speedwell_file(Rng &r) {
    strewn_args(r, 0), speedwell_letters(r), au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 300), ic_self(0xd4) = ic_p(0x14000), ic_self(0xd8) = (U)r.range(r.range(0, 9) ? 0 : -1, 3), apt_set(IC_SELF + 0xdc, (uint8_t)r.range(0, 1));
    *arena<U>(0x14110) = ic_p(0x14200), *arena<U>(0x14118) = ic_p(0x15000), arena<U>(0x1d1a0)[0] = 0x00700055, arena<U>(0x1d1a0)[1] = 0;
    for (U k = 0; k < 4; k++) {
        const U its = 0x15000 + k * 0x2c;
        *arena<U>(0x14200 + k * 4) = aspen_or_none(r, 0x14300 + k * 0x20), *arena<U>(its + 4) = (U)r.range(1, 200), *arena<U>(its + 8) = (U)r.range(1, 200), *arena<U>(its + 0xc) = (U)r.range(0, 3), au_floats(r, its + 0x10, its + 0x20, 1);
        apt_set(its + 0x20, (uint8_t)r.range(0, 2)), apt_set(its + 0x24, (uint8_t)(r.range(0, 2) ? 0 : 1));
    }
    *arena<U>(0x1480c) = ic_p(0x14840), *arena<U>(0x14844) = ic_p(0x14860), *arena<float>(0x14870) = r.real(1, 200), *arena<float>(0x14874) = r.real(1, 200);
}
// a panel
static U *__fastcall speedwell_language(U *to) { static const char *const LANGUAGES[] = {"English", "Chinese", "SChinese", "Korean"}; return dev_note(0x453630, 1), *to = wordy_text(re_one_of(LANGUAGES)), to; }
static float *__thiscall speedwell_sized(U self, float *to, const U *size) {
    h6_note<0xa455d0>(self, size[0], size[1]);
    float *const its = dev_next() & 1 ? to : arena<float>(0x1d200);
    return its[0] = rpx_float(), its[1] = rpx_float(), its;
}
static void speedwell_panel(Rng &r) {
    static const U PICTURES[] = {0x1300b5c, 0x13028ac, 0x12fca64, 0x12fd97c, 0x1304ebc, 0x1300f4c, 0x12fecbc, 0x12f9f10, 0x13029e0, 0x12fdb3c};
    strewn_args(r, 0), speedwell_letters(r), au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 900), apt_set(IC_SELF + 0x120, (uint8_t)(r.range(0, 3) ? 0 : 1));
    for (U k = 0; k < 12; k++) *arena<U>(0x1400c + k * 0x40) = ic_p(0x14400 + k * 0x20), au_floats(r, 0x14408 + k * 0x20, 0x14410 + k * 0x20, 500);
    for (U k = 0; k < 10; k++) rpv_global(PICTURES[k]) = ic_p(0x14000 + k * 0x40);
    for (U at : {0xfcu, 0xfdu, 0xfeu}) apt_set(IC_SELF + at, (uint8_t)(at == 0xfe ? r.range(0, 3) == 0 : r.range(0, 2)));
    ic_self(0x114) = aspen_or_none(r, 0x15000), ic_self(0x118) = r.range(0, 1) ? ic_p(0x15100) : 0, *arena<U>(0x15008) = ic_p(0x14280), *arena<U>(0x15108) = ic_p(0x142c0), *arena<float>(IC_SELF + 0x11c) = r.real(0, 0.6f), rpv_global(0x1103c58) = r.next();
}
// a seller
static U __thiscall speedwell_kind(U self, U design, U *which) { return h6_note<0x840070>(self, design, *which), *which = dev_next() % 4, dev_next(); }
static U __thiscall speedwell_bone(U self, U **name, U none) {   // (the last of each is known by its number)
    h6_note<0x70040d0>(self, none), nb_note(0x70040d0, *name);
    const U length = (*name)[1], last = *arena<U>(0x68);
    const uint16_t *const letters = (const uint16_t *)(uintptr_t)(*name)[3];
    const U n = length ? letters[length - 1] - '0' : 0, tens = length > 1 && letters[length - 2] == '1' ? 1 : 0;
    if (n < 10 && letters[0] != 'V' && tens * 10 + n >= last) return ~0u;
    return dev_next() % (last > 5 ? 40 : 5) ? dev_next() % 99 : ~0u;
}
static const char *__thiscall speedwell_bone_name(U self, U bone) {
    static const char *const NAMES[] = {"particlestart01_Smoke", "particleend01", "plain", "a_b_c", "_", ""};
    return h6_note<0x862480>(self, bone), dev_next() % 7 ? NAMES[dev_next() % 6] : nullptr;
}
template <U AT, U THERE> static U __thiscall speedwell_more(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), *list = ic_p(THERE), list[1] = many, dev_next(); }
static U *__thiscall speedwell_called(U self, U *to) { return h6_note<0x70040d1>(self), *to = wordy_any(), to; }
static U __thiscall speedwell_skin(U self, U name, U version) { return h6_note<0x45ef10>(self, name, version), dev_next() % 4 - 1; }
static void speedwell_seller(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = (U)r.range(0, 3), *arena<U>(0x68) = r.range(0, 5) ? 4 : 12, *arena<U>(self + 0x7c) = r.range(0, 9) ? r.next() & ~0x80u : r.next();
    ic_self(0x9c) = ic_p(0x14000), *arena<U>(0x14000) = ic_p(0x14200), rpq_table(0x14244, swift_table(0), {{8, (void *)speedwell_called}}), *arena<U>(0x14008) = (U)r.range(-1, 3) * 0x10000 + (U)r.range(0, 0xffff), *arena<U>(0x14048) = (U)r.range(2, 4), *arena<U>(0x14050) = (U)r.range(1, 3), *arena<U>(0x14054) = ic_p(0x14280);
    for (U k = 0; k < 4; k++) *arena<U>(0x14280 + k * 4) = ic_p(0x142c0 + k * 0x10);
    rpv_global(0x1106e38) = ic_p(0x14400), *arena<U>(0x150cc) = ic_p(0x15100), *arena<U>(0x15148) = (U)r.range(0x11, 0x13);
    for (U at : {0xccu, 0xd8u}) ic_self(at) = (U)r.range(0x1f, 0x21);
    for (U at : {0x130u, 0x131u}) apt_set(self + at, (uint8_t)r.range(0, 1));
    rpv_global(0x1103b60) = 1, rpv_global(0x130ab8c) = 2, ic_self(0x14c) = ic_p(0x15300), *arena<U>(0x1530c) = aspen_or_none(r, 0x15340), rpq_table(0x15340, swift_table(1), {AUV(4, 70040d2, AuAt<0x15400>, AuW)}), *arena<U>(0x15414) = ic_p(0x15440), *arena<U>(0x15418) = (U)(r.range(0, 5) ? 3 : 1);
    for (U k = 0; k < 3; k++) *arena<U>(0x15440 + k * 4) = k && r.range(0, 7) == 0 ? 0 : ic_p(0x15480 + k * 0x20), *arena<U>(0x15490 + k * 0x20) = 0x20;
    rpq_table(0x15360, swift_table(2), {AUV(0, 70040d3, AuAny, AuW)}), ic_self(0x178) = ic_p(0x15300), ic_self(0x188) = aspen_or_none(r, 0x15380), apt_set(self + 0x18c, (uint8_t)r.range(0, 1));
    rpq_table(0x15500, swift_table(3), {{4, (void *)speedwell_bone}});
    const U many = (U)r.range(0, 3);
    ic_self(0x194) = many || r.range(0, 1) ? ic_p(0x16004) : 0, ic_self(0x198) = many, *arena<U>(0x16000) = many;
    for (U k = 0; k < many; k++) *arena<U>(0x16008 + k * 0x28) = ic_p(0x16800 + k * 0x10), *arena<U>(0x1680c + k * 0x10) = aspen_or_none(r, 0x16900 + k * 0x40), rpq_table(0x16900 + k * 0x40, swift_table(4), {AUV(0, 70040d4, AuAny, AuW, AuW)});
    ic_self(0x19c) = aspen_or_none(r, 0x17800), ic_self(0x1a0) = r.next();
    for (U k = 0; k < 12; k++) quick_link(0x17000 - IC_SELF + k * 0x28, k);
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
            {0x41fca0, speedwell_file, nothing, wordy_texts({all_there, AU(6ace50, AuAny, AuW), {0x699ea0, (void *)nb_measurer_made}, AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), {0x420590, (void *)speedwell_name}, {0x4040f0, (void *)nb_found}, {0xbd1880, (void *)nb_found_gone}, tip, {0x69a000, (void *)speedwell_cut}, AU(692710, AuAny, AuW, AuOut<2>, SpeedwellText, AuW, AuW, AuW, AuW),
              AU(695220, AuAny, AuW, AuIn<4>, SpeedwellText, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0x41cb90, (void *)speedwell_picture}, AU(6950b0, AuAny, AuW, AuIn<4>, AuW, AuIn<4>, AuW, AuW)}), {0x12f84c8, 0x1302bd8, 0x13037e0}, 60000},
            {0xa45a20, speedwell_panel, nothing, wordy_texts({all_there, AU(6ace50, AuAny, AuW), {0x699ea0, (void *)nb_measurer_made}, AU(6957f0, AuAny, AuW, AuIn<4>, AuW, AuIn<1>, AuW), {0x453630, (void *)speedwell_language}, AU(a45310, AuAny, AuW, AuOut<2>, AuW, AuW), {0xa455d0, (void *)speedwell_sized}, AU(436d40, AuAny, AuW)}),
             {0x12f84c8, 0x1300b5c, 0x13028ac, 0x12fca64, 0x12fd97c, 0x1304ebc, 0x1300f4c, 0x12fecbc, 0x12f9f10, 0x13029e0, 0x12fdb3c, 0x1103c58}, 60000},
            {0x831d20, speedwell_seller, given, wordy_texts({all_there, known, handle, let_go, prints, says_so, arrays, {0x45ef10, (void *)speedwell_skin}, AU(827eb0, AuAt<0x15000>, AuW), AU(463530, AuAny, AuW, AuW, AuW), AU(82af50, AuAny, AuW, AuW), AUC(841750, AuAt<0x15200>), {0x840070, (void *)speedwell_kind}, AU(87eec0, AuAt<0x15240>, AuW),
              AUF(85cc50, AuFirst, AuOutW<16>, AuW, AuW, AuW, AuW, AuW, AuW), AUF(85db30, AuFirst, AuOutW<16>, AuW, AuW, AuW, AuW, AuW, AuW), AU(86d5e0, AuAt<0x15500>, AuW, AuW, AuW, AuIn<16>, AuW, AuIn<3>, AuIn<3>, AuB, AuW, AuW, AuW, AuW), AU(861050, AuAny, AuW, AuB), AU(860530, AuAny, AuW, AuW), AU(8659d0, AuAny, AuW, AuW), AU(82e1b0, AuAny, AuW), AU(82b5c0, AuAny, AuW),
              {0x862480, (void *)speedwell_bone_name}, {0x403be0, (void *)brief_with_letters}, AUC(9c5560, AuAt<0x18400>), AU(9c5d50, AuMaybe<0x18000>, AuW, SpeedwellText), {0x830630, (void *)&speedwell_more<0x830630, 0x17000>}, {0x82a2a0, (void *)&speedwell_more<0x82a2a0, 0x17800>}, AU(8619e0, AuAny, AuW, AuW, AuOutW<1>), AU(9d4e40, AuAny, AuW, AuW), AU(8295a0, AuAny, AuW, AuW), AUC(446440, AuMaybe<0x18100>), AU(86d370, AuAny, AuW, AuW, AuW)}),
             {0x1106e38, 0x1103b60, 0x130ab8c}, 60000},
        });
    }
#endif
