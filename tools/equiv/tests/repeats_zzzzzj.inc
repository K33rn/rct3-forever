// Nineteen larger functions: shadows, names given, screens ended, designs, a lamp, the desktop, a splash, clothes, a flare, windows and their tabs, a ride opened, a herd, a camera, texts (forever/src/rewrite/repeats_zzzzzj.cpp).
#if EQUIV_PART == 1
// what is found by name
template <U AT> static U __thiscall tansy_found(U self, U *const *name) { return h6_note<AT>(self), re_note_bytes(AT, *name), dev_next(); }
static void tansy_plain(Rng &r) { strewn_args(r, 3), rpv_global(0x13d0e04) = r.next(), rpv_global(0x13cea2c) = r.next(), rpv_global(0x13ceee8) = r.range(0, 2) ? r.next() : 0; }
// names given
static U __thiscall tansy_same(U *const *one, U *const *other) {
    const U *const a = *one, *const b = *other;
    return nb_note(0xbce970, a), nb_note(0xbce971, b), a[1] != b[1] || memcmp((const void *)(uintptr_t)a[3], (const void *)(uintptr_t)b[3], a[1] * 2) ? (dev_next() | 1) : 0;
}
static void tansy_names(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(0x14000) : 0, ic_self(0x16c) = ic_p(0x14100), *arena<U>(0x14100) = ic_p(0x14110), *arena<U>(0x14114) = ic_p(0x14100);
    const U many = (U)r.range(0, 3);
    for (U k = 0; k <= many; k++) *arena<U *>(0x14000 + k * 4) = re_text(k < many ? RE_WORDS[1 + r.range(0, 2)] : "");
}
// screens
static void tansy_screens(Rng &r) {
    strewn_args(r, 0);
    U k = 0;
    for (U at : {0x20u, 0x110u, 0x114u, 0x108u, 0x10cu}) ic_self(at) = aspen_or_none(r, 0x14000 + k * 0x20), rpq_table(0x14000 + k++ * 0x20, swift_table(0), {AUV(0, 7002976, AuAny, AuW, AuW), AUV(4, 7002977, AuAny, AuW, AuW)});
}
// a design
static void tansy_design(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), *arena<U>(AU_A + 0xa8) = ic_p(0x14200), *arena<U>(AU_A + 0xb8) = (U)r.range(-1, 4); }
// a lamp
static void tansy_lamp(Rng &r) {
    strewn_args(r, 0), ic_self(0x138) = (U)r.range(0, 2), ic_self(0x84) = ic_p(0x14000), *arena<U>(0x14028) = r.range(0, 9) ? (U)r.range(0, 4) : r.next();
    for (U k = 0; k < 3; k++) *arena<float>(0x1402c + k * 4) = (float)r.range(-90, 90) / 4;
}
static U __thiscall tansy_desktop(U self, U *const *name, U flags) { return h6_note<0xc65f20>(self, flags), nb_note(0xc65f21, *name), dev_next(); }
// a splash
static U __thiscall tansy_drops(U self, U a, U b, U c) { return h6_note<0xa181b0>(self, a, b, c), *(U *)(uintptr_t)self = ic_p(swift_table(0)), self; }
template <U AT> static U __thiscall tansy_keeps(U to, const U *from) { return h6_note<AT>(to, from[0], from[1], from[5], from[6] & 0xff), dev_next(); }
static void tansy_splash(Rng &r) {
    strewn_args(r, 0), nt_handles(), ic_self(0x68) = r.range(0, 3) ? (U)r.range(0x1fe, 0x202) : 0x200, rpq_table(0x15400, swift_table(0), {AUV(0x1c, 7002978, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) *arena<float>(IC_SELF + 0xb0 + k * 4) = (float)r.range(-90, 90) / 4;
}
// clothes
static void tansy_clothes(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1306530) = r.next(), *arena<U>(0x1400c) = (U)r.range(0, 6), *arena<U>(0x14010) = ic_p(0x14104);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 2) ? 0 : r.next() | 1;
    for (U k = 0; k < 7; k++) *arena<U>(0x14100 + k * 4) = r.next();
    for (U k = 0; k < 5; k++) quick_link(0x124 + k * 0x14, k), ic_self(0x128 + k * 0x14) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
    ic_self(0x190) = (U)r.range(0xc, 0xe), ic_self(0x194) = (U)r.range(-1, 6);
}
// a flare
static U *__thiscall tansy_flare(U *ref, const char *name, U place, U how) { return dev_note(0x8fcd50, how), dev_note(0x8fcd51, place != 0), h9c_note(0x8fcd52, name), ref[2] = ic_p(0x14000), ref[0] = dev_next(), ref; }
static U __thiscall tansy_place(U self, U *to) { return h6_note<0x8fc950>(self), to[0] = dev_next(), (U)(uintptr_t)to; }
static U *__thiscall tansy_kind(U *kind, U of, U at) { return dev_note(0xbeca40, of), dev_note(0xbeca41, at), kind[0] = of, kind[1] = at, kind; }
static void tansy_flares(Rng &r) { strewn_args(r, 1), rpv_global(0x10ec9e4) = r.next(), arena<U>(0x60)[0] = r.range(0, 2) ? ic_p(0x14200) : 0, rpv_global(0x1341d30) = ic_p(0x14300), apt_byte(r, 0x14204, 1), apt_byte(r, 0x14304, 1), *arena<U>(0x14004) = ic_p(0x14100); }
// windows
static U **__thiscall tansy_path(U *const *before, U **to, U kind, U entry) { return h6_note<0x6a39d0>(kind, entry), nb_note(0x6a39d1, *before), *to = re_text(re_one_of(RE_WORDS)), to; }
template <U AT> static U __thiscall tansy_window(U self, U none, U *const *name, U a, U b) { return h6_note<AT>(self, none, a, b), nb_note(AT, *name), self; }
static U **__thiscall tansy_path_to(U **to, U *const *before, U kind, U entry) { return tansy_path(before, to, kind, entry); }
static void tansy_tabs(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 5), arena<U>(0x60)[1] = wordy_any(), rpv_global(0x13069b4) = r.next(), rpv_global(0x12f4cac) = r.next(); }
// a ride opened
static void tansy_ride(Rng &r) {
    strewn_args(r, 0), rpv_global(0x1309020) = 1, ic_self(0x58) = ic_p(0x14000), *arena<U>(0x1400c) = ic_p(0x15000);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0x108, 7002979, AuUpTo<3>, AuW, AuW, AuW)}, 2, 0), *arena<U>(0x10e18) = 7, rpq_table(IC_SELF, swift_table(1), {AUV(0x5c, 7002980, AuUpTo<3>, AuW), AUV(0, 7002981, AuAny, AuW, AuW)});
}
// a name typed
static U __thiscall tansy_typed(U self, U **name) { return h6_note<0x5a49a0>(self), nb_note(0x5a49a1, *name), --(*name)[0], *name = re_text(re_one_of(RE_WORDS)), (dev_next() & ~0xffu) | (dev_next() % 2); }
static void tansy_name(Rng &r) { strewn_args(r, 0), ic_self(0x150) = wordy_any(); }
// a herd
static float __fastcall tansy_far(U self) { return dev_note(0xb55e90, self), (float)(dev_next() % 5); }
static void tansy_herd(Rng &r) {
    strewn_args(r, 1), ic_self(0x84) = ic_p(0x14000), *arena<float>(0x14018) = (float)r.range(0, 5), ic_self(0xbc) = ic_p(0x14100), *arena<U>(0x14124) = (U)r.range(-1, 3), *arena<U>(0x14128) = ic_p(0x14200), ic_self(0xc0) = ic_p(0x14240), ic_self(0xc8) = ic_p(0x14280);
    for (U k = 0; k < 3; k++) *arena<U>(0x14200 + k * 4) = ic_p(0x14300 + k * 0x40), *arena<U>(0x14240 + k * 4) = ic_p(0x14400 + (U)r.range(0, 1) * 0x40), *arena<U>(0x14280 + k * 4) = (U)r.range(0, 1);
    for (U k = 0; k < 2; k++) *arena<U>(0x14428 + k * 0x40) = ic_p(0x15000 + k * 0x260);
    for (U k = 0; k < 4; k++) *arena<U>(0x1503c + k * 0x130) = ic_p(0x16000 + k * 0x400), *arena<U>(0x15048 + k * 0x130) = (U)r.range(0, 3);
}
// a camera
static void tansy_camera(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(0x15000), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x48) = r.range(0, 1) ? r.next() : 0;
    rpq_table(IC_SELF + 0x18, swift_table(0), {AUV(0x14, 7002982, AuAny, AuW)}), rpq_table(IC_SELF + 4, swift_table(1), {AUV(0, 7002983, AuAny, AuW, AuIn<6>)}), rpq_table(AU_A + 0x40, swift_table(2), {AUV(0, 7002984, AuAny, AuW, AuIn<6>)});
}
// texts by what is chosen
static void tansy_said(Rng &r, std::vector<U> names) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x90);
    U k = 0;
    for (U name : names) rpv_global(name) = r.range(0, 3) ? ic_p(0x14800 + k * 0x20) : 0, *arena<uint16_t>(0x14800 + k * 0x20) = (uint16_t)('a' + k), *arena<uint16_t>(0x14802 + k * 0x20) = (uint16_t)r.range('a', 'z'), *arena<uint16_t>(0x14804 + k++ * 0x20) = 0;
}
static void tansy_tab(Rng &r) {
    tansy_said(r, {0x12fff00, 0x1304a24, 0x13044ac, 0x12ff3f4}), ic_self(0x114) = ic_p(0x14000);
    U k = 0;
    for (U at : {0x19cu, 0x1c4u, 0x1c8u, 0x1ccu}) *arena<U>(0x14000 + at) = ic_p(0x15000 + k * 0x100), *arena<U>(0x15094 + k++ * 0x100) = r.range(0, 2) ? r.next() & ~0x20u : r.next() | 0x20;
}
static void tansy_doing(Rng &r) { tansy_said(r, {0x12fd7f4, 0x12fb4f0, 0x1302dec, 0x12fee60}), ic_self(0x190) = (U)r.range(0xb, 0x12); }
static U __thiscall tansy_does(U self, U **to) { return h6_note<0x7c8b10>(self), *to = re_text(re_one_of(RE_WORDS)), dev_next(); }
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
            {0x85b060, tansy_plain, answers, wordy_texts({all_there, bytes_room, AU(441030, AuAny, AuW), {0xbdf180, (void *)&tansy_found<0xbdf180>}, {0xbdf160, (void *)&tansy_found<0xbdf160>}}), {0x13d0e04}, 5000},
            {0xa3c530, tansy_names, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({all_there, AU(a3c1c0, AuAny, AuW), {0xbce970, (void *)tansy_same}}), {}, 20000},
            {0x403610, tansy_screens, nothing, {all_there, AU(403020, AuAny, AuW), AU(6a3bf0, AuAny, AuW), AU(bd36c0, AuAny, AuW), AU(bd1880, AuAny, AuW), AU(bd99e0, AuAny, AuW), AU(cd2b50, AuAny, AuW)}, {}, 10000},
            {0x9b5560, tansy_design, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AU(6a8300, AuAny, AuW, AuW), AU(6a0040, AuAny, AuW, AuW), AUC(477680, AuAt<AU_A>), AU(bce970, AuUpTo<2>, AuW, AuW)}, {}, 10000},
            {0xb587e0, tansy_lamp, nothing, {all_there, AU(b567a0, AuAny, AuW), AU(a77740, AuFirst, AuW, AuW, AuW, AuIn<4>, AuW), AU(a6c9e0, AuAny, AuW, AuW), AU(a6c960, AuAny, AuW, AuW), AU(a6c9a0, AuAny, AuW, AuW), AU(a7a000, AuAny, AuW, AuW)}, {}, 10000},
            {0xc6c280, tansy_plain, answers, wordy_texts({all_there, {0xc65f20, (void *)tansy_desktop}, AU(bd1550, AuAny, AuW)}), {0x13e6d00}, 5000},
            {0xa13070, tansy_splash, nothing, {all_there, handle, unlinked, let_go, {0xa181b0, (void *)tansy_drops}, AU(a17520, AuAny, AuW, AuIn<3>, AuW, AuW, AuW, AuW), AU(a103f0, AuAny, AuW), {0xa11790, (void *)&tansy_keeps<0xa11790>}}, {}, 10000},
            {0x756170, tansy_clothes, nothing, {handle, let_go, AU(7578c0, AuMaybe<0x14000>, AuW, AuW), AUC(741e60, AuAt<AU_B>), AU(7bbde0, AuMaybe<0x15000>, AuW, AuW), AU(7eb590, AuAny, AuW)}, {0x1306530}, 20000},
            {0x9f8130, tansy_flares, answers_of, {{0xbeca40, (void *)tansy_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>), AU(cd2b30, AuAny, AuW, AuW), AUC(477680, AuAt<AU_A>), {0x8fc950, (void *)tansy_place}, {0x8fcd50, (void *)tansy_flare}, AU(bd99e0, AuAny, AuIn<1>), AU(be7450, AuAny, AuW, AuW), AU(bd1880, AuAny, AuIn<1>)}, {0x10ec9e4, 0x1341d30}, 10000},
            {0xb4f7c0, tansy_plain, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({all_there, {0x6a39d0, (void *)tansy_path_to}, {0x503f60, (void *)&tansy_window<0x503f60>}}), {0x13cea2c, 0x13ceee8}, 10000},
            {0x7573e0, tansy_plain, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, wordy_texts({all_there, {0x6a39d0, (void *)tansy_path_to}, {0x756d60, (void *)&tansy_window<0x756d60>}}), {}, 5000},
            {0x7873d0, tansy_tabs, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, wordy_texts({all_there, {0x6a39d0, (void *)tansy_path_to}, {0x67be80, (void *)&tansy_window<0x67be80>}, AU(67b4b0, AuAny, AuW, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW), AU(67a8a0, AuAny, AuW, AuW), AU(bd14e0, AuAny, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW)}), {0x13069b4}, 10000},
            {0x4c8f40, tansy_tabs, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, wordy_texts({all_there, {0x6a39d0, (void *)tansy_path_to}, {0x67be80, (void *)&tansy_window<0x67be80>}, AU(67b4b0, AuAny, AuW, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW), AU(67a8a0, AuAny, AuW, AuW), AU(bd14e0, AuAny, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW)}), {0x12f4cac}, 10000},
            {0x4d29d0, tansy_ride, nothing, {AU(4d2800, AuAny, AuW, AuW, AuW)}, {0x1309020}, 10000},
            {0x633ff0, tansy_name, nothing, wordy_texts({all_there, {0x5a49a0, (void *)tansy_typed}}), {}, 10000},
            {0xb563b0, tansy_herd, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {{0xb55e90, (void *)tansy_far}}, {}, 20000},
            {0xb72120, tansy_camera, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {handle, unlinked, let_go, {0x44e540, (void *)&tansy_keeps<0x44e540>}, AUC(a63450, AuAt<AU_A>), AU(cdb780, AuAny, AuOutW<6>), AU(cdb7b0, AuAny, AuIn<6>, AuW, AuW)}, {0x13429a8}, 10000},
            {0xa57530, tansy_tab, answers_of, wordy_texts({all_there}), {0x12fff00, 0x1304a24, 0x13044ac, 0x12ff3f4}, 10000},
            {0x798210, tansy_doing, answers_of, wordy_texts({all_there, {0x7c8b10, (void *)tansy_does}}), {0x12fd7f4, 0x12fb4f0, 0x1302dec, 0x12fee60}, 10000},
        });
    }
#endif
