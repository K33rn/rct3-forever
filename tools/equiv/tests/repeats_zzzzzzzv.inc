// Boxes that things fly in, words in the scene, a message opened (forever/src/rewrite/repeats_zzzzzzzv.cpp).
#if EQUIV_PART == 1
// the boxes
static U costmary_entry() { return dev_next() % 3 ? ic_p(0x14b00) : 0; }
static U __thiscall costmary_found(void *, U picture) { return dev_note(0xbe82b0, picture), costmary_entry(); }
static U __thiscall costmary_put(void *, U picture, const U *group) { h6_note<0xbe8230>(picture, group[0], group[2], group[3]); return dev_next(); }
static U __thiscall costmary_grown(U *all, U room) { dev_note(0x42f920, room); return all[0] = ic_p(0x14d00 + dev_next() % 3 * 0x40), all[1] = room, dev_next(); }
static U __thiscall costmary_folder(U self, U *const *text) { return dev_note(0xbdf160, self), nb_note(0xbdf160, *text), dev_next(); }
template <U AT> static U __fastcall costmary_buffer(U many, U what, U once) { return h6_note<AT>(many, what, once), ic_p(0x16800); }
static void costmary_buffers(Rng &r, U room) {
    (void)room;
    rpq_table(0x16800, swift_table(3), {AUV(0, 7004110, AuAny, AuW, AuW), AUV(8, 7004111, AuMaybe<0x16a00>, AuW, AuW, AuW, AuW), AUV(0xc, 7004112, AuAny, AuW)}), rpq_table(0x16880, swift_table(4), {AUV(4, 7004113, AuAny, AuW)});
    rpq_table(0x16900, swift_table(5), {AUV(0, 7004114, AuAny, AuW, AuW), AUV(8, 7004115, AuMaybe<0x17000>, AuW, AuW, AuW, AuW), AUV(0xc, 7004116, AuAny, AuW)});
    for (U at : {0x16804u, 0x16884u, 0x16904u}) *arena<U>(at) = (r.next() & 0xffff0000) | (U)r.range(1, 2);
}
static void costmary_beams(Rng &r) {
    const U many = (U)r.range(0, 3);
    strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x14800), arena<U>(0x60)[3] = r.range(0, 19) ? many : (U)r.range(-2, 0);
    rpv_global(0x12f46a4) = r.next(), rpv_global(0x13d0e04) = r.next(), rpv_global(0x13d0e34) = r.next(), rpv_global(0x13d0db8) = ic_p(0x14700);
    rpq_table(0x14700, swift_table(1), {AUV(0x44, 7004117, AuAny, AuW, AuW), AUV(0xac, 7004118, AuAny, AuW, AuW, AuW), AUV(0xb8, 7004119, AuAny, AuW, AuW, AuIn<16>)});
    *arena<U>(0x1480c) = ic_p(0x14900), *arena<U>(0x14904) = ic_p(0x14a00), *arena<U>(0x14b04) = ic_p(0x14c00), *arena<U>(0x14b08) = (U)r.range(0, 4), *arena<U>(0x14b0c) = (U)r.range(0, 1) ? *arena<U>(0x14b08) : (U)r.range(0, 4);
    ic_self(0x64) = ic_p(0x14000), ic_self(0x6c) = many + (U)r.range(0, 2);
    for (U k = 0; k < 6; k++) {
        const U its = 0x15000 + k * 0x80;
        *arena<U>(0x14000 + k * 4) = ic_p(its), au_floats(r, its + 0x10, its + 0x1c, 3), au_floats(r, its + 0x40, its + 0x4c, 60);
        if (r.range(0, 5) == 0) *arena<float>(its + 0x10) = *arena<float>(its + 0x18) = 0;
        if (r.range(0, 9) == 0) *arena<float>(its + 0x14) = 0;
    }
    costmary_buffers(r, 0);
}
// words
static U __thiscall costmary_page(void *, const U *page) { return dev_note(0xbd80a0, *page), dev_next(); }
static U __fastcall costmary_shape(U kind, U corners, U numbers, U order, U a, U b, U c, U d, U e, U f) {
    h6_note<0xbe8fe0>(kind, corners, numbers, order), h6_note<0xbe8fe0>(a | b | c | d | e | f);
    return ic_p(0x16880);
}
static void costmary_words(Rng &r) {
    strewn_args(r, 6), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14010), *arena<U>(0x14010) = ic_p(0x14020), arena<U>(0x60)[2] = (U)r.range(-1, 4), arena<U>(0x60)[3] = (r.next() & ~0xffu) | (U)(r.range(0, 3) != 0), au_floats(r, 0x70, 0x78, 3);
    *arena<U>(0x14024) = (U)r.range(0, 5), *arena<U>(0x1402c) = ic_p(0x14040), au_floats(r, 0x14000, 0x1400c, 30);
    for (U k = 0; k < 6; k++) *arena<uint16_t>(0x14040 + k * 2) = (uint16_t)(r.range(0, 2) ? r.range(0x21, 0x7f) : 0x20);
    au_floats(r, IC_SELF + 0x90, IC_SELF + 0x98, 2), ic_self(0x7c) = ic_p(0x14100), *arena<float>(0x14100) = r.real(0, 3);
    if (r.range(0, 1)) *arena<float>(IC_SELF + 0x94) = r.range(0, 1) ? 0.0f : -0.0f;
    au_floats(r, 0x14200, 0x14240, 2), rpv_global(0x13d0db8) = ic_p(0x14700);
    rpq_table(IC_SELF, swift_table(0), {AUV(0xb4, 700411a, AuAt<0x14200>, AuW, AuW), AUV(0xc0, 700411b, AuAny, AuW, AuOutW<4>), AUV(0xac, 700411c, AuAny, AuW, AuW, AuW), AUV(0x44, 700411d, AuAny, AuW, AuW)});
    rpq_table(0x14700, swift_table(1), {AUV(0x78, 700411e, AuMaybe<0x14800>, AuW, AuW, AuW, AuW)}), au_floats(r, 0x14800, 0x14808, 20), *arena<U>(0x14808) = r.next(), au_floats(r, 0x1480c, 0x1481c, 1), au_floats(r, 0x1481c, 0x14824, 9);
    costmary_buffers(r, 0), rpq_table(0x16800, swift_table(3), {AUV(0, 700411f, AuAny, AuW, AuW), AUV(8, 7004120, AuAt<0x16a00>, AuW, AuW, AuW, AuW), AUV(0xc, 7004121, AuAny, AuW)}), *arena<U>(0x16804) = (r.next() & 0xffff0000) | (U)r.range(1, 2);
}
// a message
static void costmary_sides(U *its) { float *const sides = (float *)(its + 0x1f); for (U k = 0; k < 4; k++) sides[k] = rpx_float() / 9; }
template <U AT, U TAG> static U *__thiscall costmary_made(U *its, U a, U b, U c, U d) { return h6_note<AT>(a, b, c, d), costmary_sides(its), its; }
template <U AT> static U *__thiscall costmary_named(U *its, U scope, U *const *name) { return dev_note(AT, scope), nb_note(AT, *name), costmary_sides(its), its[0x39] = dev_next(), its[0xf] = ic_p(0x14400), its; }
static U *__thiscall costmary_bar(U *its, U scope, U *const *name, U look) { return dev_note(0x6aae60, look), costmary_named<0x6aae60>(its, scope, name); }
static U *__thiscall costmary_button(U *its, U a, U *const *name, U b) { return h6_note<0x67c370>(a, b), nb_note(0x67c370, *name), costmary_sides(its), its[0x25] = dev_next(), its; }
static U *__thiscall costmary_field(U *its, U a, U b, U style, U how) { return h6_note<0x6846f0>(a, b, style, how), costmary_sides(its), its[0] = *arena<U>(0x14300), its; }
static U *__thiscall costmary_words_made(U *its, U a, U b, U look) { return h6_note<0x6ab2a0>(a, b, look), costmary_sides(its), its[0] = *arena<U>(0x14300), its[0x45] = wordy_any(), its; }
static U *__thiscall costmary_copy(U **to, U scope) { return dev_note(0x41c740, scope), *to = (U *)(uintptr_t)wordy_any(), (U *)to; }
static U *__thiscall costmary_look_up(U **to, U *const *text, U window, U scope) { return h6_note<0x6a39d0>(window, scope), nb_note(0x6a39d0, *text), *to = (U *)(uintptr_t)wordy_any(), (U *)to; }
static U __thiscall costmary_size(U self, float *size, U *text) { return h6_note<0x6aa4d0>(self), nb_note(0x6aa4d0, text), --text[0], size[0] = (float)(dev_next() % 400), size[1] = rpx_float(), dev_next(); }
static U __thiscall costmary_row(U self, U *row, U a, U b, U c, U its) { h6_note<0x6a60b0>(self, a, b, c, its); for (U k = 0; k < 3; k++) row[k] = dev_next(); return dev_next(); }
static U __thiscall costmary_put_in(U window, U how, U scope, const U *sides) { h6_note<0x6b1640>(window, how, scope); for (U k = 0; k < 4; k++) dev_note(0x6b1640, sides[k]); return costmary_sides((U *)(uintptr_t)window), dev_next(); }
static float __thiscall costmary_high(U self, U wide) { return h6_note<0x7004124>(self, wide), rpx_float(); }
static void costmary_message(Rng &r) {
    const U self = IC_SELF;
    wordy_fresh(r), strewn_args(r, 6);
    arena<U>(0x60)[0] = wordy_any(), arena<U>(0x60)[1] = wordy_any(), arena<U>(0x60)[4] = wordy_any();
    arena<U>(0x60)[3] = r.range(0, 2) ? 1u << r.range(0, 11) : r.next();
    if ((arena<U>(0x60)[3] & 0xfff) == 0) arena<U>(0x60)[3] |= 2;
    if (r.range(0, 2) == 0) arena<U>(0x60)[3] |= 0x402;
    ic_self(0x78) = r.range(0, 4) ? wordy_any() : arena<U>(0x60)[0], ic_self(0x68) = r.range(0, 4) ? wordy_any() : arena<U>(0x60)[4];
    for (U at : {0x60u, 0x64u, 0x70u}) if (r.range(0, 1)) ++*(U *)(uintptr_t)*arena<U>(at);
    rpq_table(self, swift_table(0), {AUV(4, 7004122, AuAny, AuW, AuW)}), ic_self(0x20) = (U)(r.range(0, 1) ? r.range(0, 3) : 99), apt_set(self + 0x25, (uint8_t)r.range(0, 1)), ic_self(0x6c) = aspen_or_none(r, 0x14c00), ic_self(0x7c) = aspen_or_none(r, 0x14d00);
    const U rows = (U)r.range(0, 2);
    rpv_global(0x10ef210) = rows ? ic_p(0x14000) : 0x10ef21c;
    for (U k = 0; k < rows; k++) *arena<U>(0x14000 + k * 0x10) = k + 1 < rows ? ic_p(0x14010 + k * 0x10) : 0x10ef21c, *arena<U>(0x14008 + k * 0x10) = ic_p(0x14100 + k * 0x40), *arena<U>(0x14120 + k * 0x40) = (U)r.range(1, 3);
    rpv_global(0x1342708) = aspen_or_none(r, 0x14200), *arena<U>(0x14200) = aspen_or_none(r, 0x14800), apt_set(0x148a4, (uint8_t)(r.range(0, 3) == 0));
    rpv_global(0x1305c9c) = r.next(), rpv_global(0x1305ca0) = r.next(), rpv_global(0x12f87c4) = r.next(), rpv_global(0x10ef20c) = r.next(), rpv_global(0x1305c90) = r.next(), rpv_global(0x12f83f0) = ic_p(0x14500), au_floats(r, 0x1457c, 0x1458c, 90), au_floats(r, 0x1447c, 0x1448c, 90);
    rpq_table(0x14300, swift_table(9), {AUV(0x20, 7004123, AuAt<0x14600>, AuW, AuX), {0x24, (void *)costmary_high}}), *arena<float>(0x14604) = r.real(0, 90);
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
            {0x4323f0, costmary_beams, [](void *fn) { return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1], arena<U>(0x60)[2], arena<U>(0x60)[3]), 0u; }, wordy_texts({{0xbcdfc0, (void *)bistort_room}, {0xbcfb10, (void *)nb_text_from}, AU(be79b0, AuAny, AuX, AuW, AuW), {0xbe82b0, (void *)costmary_found},
              {0xbe8230, (void *)costmary_put}, AU(be88b0, AuAny, AuX), {0x42f920, (void *)costmary_grown}, {0xbdf160, (void *)costmary_folder}, AU(4983b0, AuAny, AuW, AuW, AuW), AU(4987c0, AuAny, AuW, AuW, AuOut<2>, AuOut<2>), AU(42fe40, AuAny, AuW, AuW), AU(42f320, AuAny, AuW, AuW, AuIn<3>, AuIn<3>, AuIn<3>, AuW, AuW),
              {0xbec340, (void *)&costmary_buffer<0xbec340>}, AUF(bffb60, AuAt<0x16900>, AuW, AuW), {0xbe8fe0, (void *)costmary_shape}, AU(431810, AuAny, AuW, AuX, AuW)}), {0x12f46a4, 0x13d0e04, 0x13d0e34, 0x13d0db8}, 60000},
            {0xbd89e0, costmary_words, [](void *fn) { return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1], arena<U>(0x60)[2], arena<U>(0x60)[3], arena<U>(0x60)[4], arena<U>(0x60)[5]), 0u; },
             {AU(bd1420, AuYes, AuW, AuW), AU(bd80a0, AuAny, AuX, AuIn<1>, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX), {0xbec340, (void *)&costmary_buffer<0xbec340>}, {0xbe8fe0, (void *)costmary_shape}}, {0x13d0db8}, 200000},
            {0x6a6ac0, costmary_message, [](void *fn) { return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1], arena<U>(0x60)[2], arena<U>(0x60)[3], arena<U>(0x60)[4], arena<U>(0x60)[5]), 0u; },
             wordy_texts({{0xbcdfc0, (void *)bistort_room}, {0xbcf850, (void *)nb_text_from}, same, prints, {0x6a60b0, (void *)costmary_row}, {0x41c740, (void *)costmary_copy}, {0x65a2d0, (void *)&costmary_named<0x65a2d0>}, {0x6a39d0, (void *)costmary_look_up}, {0x67c370, (void *)costmary_button}, AU(67a7a0, AuAny, AuW, AuW), AU(67b4b0, AuAny, AuW, AuW, AuW),
              AU(67a8a0, AuAny, AuW, AuW), AU(67b800, AuAny, AuW, AuW, AuW), {0x6b1640, (void *)costmary_put_in}, {0x6846f0, (void *)costmary_field}, {0x6ab2a0, (void *)costmary_words_made}, AU(6afaf0, AuAny, AuW, AuIn<4>), {0x6aa4d0, (void *)costmary_size}, AU(6a9e50, AuAny, AuW, AuW, AuW), {0x6aae60, (void *)costmary_bar}, AU(6a6300, AuAny, AuW), AU(659d10, AuAny, AuW, AuW),
              AU(6a0bb0, AuAny, AuW), AU(6b1330, AuAny, AuW, AuW, AuW), AU(6b0740, AuAny, AuW)}), {0x10ef210, 0x1342708, 0x1305c9c, 0x1305ca0, 0x12f87c4, 0x10ef20c, 0x1305c90, 0x12f83f0}, 40000},
        });
    }
#endif
