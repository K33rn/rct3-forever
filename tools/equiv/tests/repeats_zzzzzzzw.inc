// What a window hears of the mouse, those who put on an act (forever/src/rewrite/repeats_zzzzzzzw.cpp).
#if EQUIV_PART == 1
// the mouse
static U __thiscall sanicle_moved(U self, const U *spot) {
    h6_note<0x681050>(self, spot[0], spot[1]);
    if (dev_next() % 4 == 0) *arena<float>(IC_SELF + 0x28c + dev_next() % 2 * 4) += dev_next() % 2 ? 0.0078125f : 0.015625f;
    return dev_next();
}
static U sanicle_word() { return dev_next() % 3 ? wordy_any() : wordy_text(""); }
template <U AT> static U *__thiscall sanicle_text(U self, U *to) { return h6_note<AT>(self), *to = sanicle_word(), to; }
static U *__thiscall sanicle_hint(U *its, U a, U b, U *const *text) {
    h6_note<0x681cc0>(a, b), nb_note(0x681cc0, *text);
    for (U k = 0; k < 4; k++) ((float *)its)[0x1f + k] = (float)(dev_next() % 50) + (k > 1 ? 40.0f : 0);
    return its;
}
static void sanicle_mouse(Rng &r) {
    const U self = IC_SELF;
    wordy_fresh(r), strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14600), *arena<float>(0x14600) = r.range(0, 9) ? r.real(0, 0.3f) : 0;
    *arena<float>(self + 0x278) = r.range(0, 1) ? 0 : r.real(0, 1), *arena<float>(self + 0x27c) = r.real(0, 0.3f), au_floats(r, self + 0x28c, self + 0x294, 90);
    ic_self(8) = ic_p(0x14000), au_floats(r, 0x1407c, 0x14084, 90), au_floats(r, 0x140d4, 0x140dc, 40);
    for (U k = 0; k < 2; k++) *arena<float>(self - 0x58 + k * 4) = r.real(-20, 20), *arena<float>(self - 0x50 + k * 4) = *arena<float>(self - 0x58 + k * 4) + r.real(30, 200);
    const U room = (U)r.range(1, 5);
    ic_self(0x294) = ic_p(0x14200), ic_self(0x298) = room, ic_self(0x29c) = (U)r.range(0, (int)room - 1), ic_self(0x2a0) = (U)r.range(0, (int)room < 3 ? (int)room : 3);
    for (U k = 0; k < 5; k++) *arena<U>(0x14200 + k * 0xc) = (U)r.range(0, 9);
    for (U at : {0x64u, 0x11cu}) *arena<float>(self + at) = r.range(0, 7) ? 0 : r.real(-1, 1);
    *arena<float>(self + 0x244) = r.real(-90, 90), ic_self(0x270) = r.range(0, 2) ? 0 : ic_p(0x14400), rpq_table(0x14400, swift_table(1), {AUV(0, 7004125, AuAny, AuW, AuW)});
    *(float *)&rpv_global(0x12f8400) = r.range(0, 2) ? r.real(0.3f, 0.9f) : r.range(0, 1) ? 0.5f : 0;
    ic_self(0x280) = (U)r.range(0, 4), *arena<float>(self + 0x284) = r.real(0, 0.4f), *arena<float>(self + 0x288) = r.real(0, 0.4f);
}
// an act
static U __thiscall sanicle_says(U self, U what, FeelsOne whom, FeelsOne none) { return h6_note<0x7004126>(self, what), nt_plain_gone(whom.words), nt_plain_gone(none.words), dev_next(); }
static U __thiscall sanicle_usual(U self, U member) { return h6_note<0x772fb0>(self, member), *(U *)(uintptr_t)(member + 0xb8) = dev_next(); }
static void sanicle_whole(Rng &r, U handle, U object, U table, U id) { bugle_object(r, handle, object, table, id, 0x100, true), *arena<U>(object + 0x1c) = 6; }
static U __thiscall sanicle_sights(U self) { return dev_note(0x7004127, self), *arena<U>(0x14e40); }
static void sanicle_act(Rng &r) {
    const U self = IC_SELF, stage = (U)r.range(0, 1) ? 1 : (U)r.range(1, 5);
    strewn_args(r, 1), *arena<U>(0x60) = (r.next() & ~0xffu) | (U)r.range(0, 1), nt_handles();
    rpv_global(0x130654c) = 1, rpv_global(0x12f4c64) = 2, rpv_global(0x130694c) = 3;
    for (U k = 0; k < 3; k++) {
        const U object = 0x15000 + k * 0x400;
        sanicle_whole(r, 0x1c000 + k * 0x40, object, 0, 1), rpq_table(object + 0x100, swift_table(1), {{0xe0, (void *)sanicle_says}});
        *arena<float>(object + 0x1bc) = r.real(0, 9), apt_set(object + 0x220, (uint8_t)r.range(1, 3)), *arena<U>(0x1c008 + k * 0x40) = (U)r.range(1, 5);
    }
    ic_self(0xe4) = stage, ic_self(0xe8) = (U)(r.range(0, 2) ? r.range(0, 1) * 5 : r.range(1, 6)), ic_self(0x44) = (U)r.range(1, 4), ic_self(0x48) = (U)r.range(0, 4);
    quick_link(0x114, 0), quick_link(0x128, 1), ic_self(0x118) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), ic_self(0x12c) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
    *arena<U>(0x14e0c) = 0, *arena<U>(0x14e40) = (U)r.range(0, 4);
    if (stage == 4 || ((stage == 3 || stage == 5) && r.range(0, 5) == 0)) ic_self(0x12c) = ic_p(0x14e00);
    if (stage > 2 && r.range(0, 5) == 0) ic_self(0x118) = ic_p(0x14e00);
    ic_self(0x50) = r.range(0, 5) ? ic_p(0x1c000 + (U)r.range(0, 2) * 0x40) : ic_p(0x14e00), ic_self(0x60) = ic_p(0x14f00);
    for (U k = 0; k < 4; k++) *arena<U>(0x14f04 + k * 0x14) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
    sanicle_whole(r, 0x14000, 0x14100, 2, 2), rpq_table(0x14200, swift_table(3), {{0x58, (void *)sanicle_sights}});
    if (r.range(0, 2) == 0) *arena<U>(0x1400c) = 0;
    ic_self(0x1a8) = ic_p(0x14000), ic_self(0x1b8) = aspen_or_none(r, 0x14200), apt_set(self + 0x1bc, (uint8_t)r.range(0, 1));
    sanicle_whole(r, 0x14400, 0x14500, 4, 3), *arena<U>(0x14b20) = ic_p(0x14400), *arena<U>(0x14b30) = ic_p(0x14600), apt_set(0x14b34, (uint8_t)r.range(0, 1));
    au_floats(r, 0x14880, 0x1488c, 90), au_floats(r, 0x14c80, 0x14c8c, 90);
    if (r.range(0, 3) == 0) *arena<float>(0x14880 + (U)r.range(0, 2) * 4) = r.range(0, 1) ? 9999.9f : -12000.0f;
    *(float *)&rpv_global(0x10ef8b8) = r.range(0, 5) ? 12.0f : r.real(0, 9), rpv_global(0x1306cd0) = aspen_or_none(r, 0x14d00), rpv_global(0x12f4e4c) = r.next();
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
            {0x6820f0, sanicle_mouse, given, wordy_texts({{0xbcdfc0, (void *)bistort_room}, same, {0x681050, (void *)sanicle_moved}, AU(6af100, AuAny, AuW, AuIn<2>), AU(6b0b50, AuAny, AuW, AuIn<2>), AU(6af080, AuAny, AuW, AuIn<2>), AU(6af0a0, AuAny, AuW, AuIn<2>), AU(6b0bd0, AuAny, AuW, AuIn<2>), AU(6b0c50, AuAny, AuW, AuIn<2>),
              AU(6af0c0, AuAny, AuW, AuIn<2>), AU(6af0e0, AuAny, AuW, AuIn<2>), AU(6b0cd0, AuAny, AuW, AuIn<2>), {0x6af120, (void *)&sanicle_text<0x6af120>}, {0x681330, (void *)&sanicle_text<0x681330>}, {0x681cc0, (void *)sanicle_hint}, AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>)}), {0x12f8400}, 200000},
            {0x77c090, sanicle_act, given, {{0xbcdfc0, (void *)bistort_room}, handle, let_go, no_handle, {0x475180, (void *)rpj_chance}, any, {0x40f730, (void *)nt_plain_gone}, AU(7742b0, AuUpTo<5>, AuW), AU(778fc0, AuAny, AuW, AuW), AU(774060, AuAt<0x14c00>, AuW), AU(774620, AuAny, AuW, AuW), AU(7b6180, AuAny, AuW, AuW), AU(7b9aa0, AuMaybe<0x14d00>, AuW, AuW, AuW, AuW, AuW),
              AU(4cdd10, AuMaybe<0x14200>, AuW, AuIn<3>, AuW, AuW), AU(774700, AuAny, AuW, AuW, AuW), AU(7743d0, AuMaybe<0x14800>, AuW), AU(774440, AuMaybe<0x14a00>, AuW), AU(7744b0, AuMaybe<0x14a00>, AuW), AU(7837d0, AuUpTo<2>, AuW, AuW, AuW), AU(4712b0, AuMaybe<0x14a00>, AuW), {0x772fb0, (void *)sanicle_usual}},
             {0x130654c, 0x12f4c64, 0x130694c, 0x10ef8b8, 0x1306cd0, 0x12f4e4c}, 60000},
        });
    }
#endif
