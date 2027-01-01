// A file of things loaded, people drawn together, a guest mended after loading, a ride that goes on (forever/src/rewrite/repeats_zzzzzzy.cpp).
#if EQUIV_PART == 1
// a file of things
static U *__thiscall oxlip_file(U *file, U **path) { return nb_note(0x809430, *path), file[0] = dev_next(), file[1] = dev_next() % 3, file[4] = dev_next() % 9 + 1, file; }
static U __fastcall oxlip_header(U *file, U dl, U a, U b, U c) { dev_note(0x801fe0, file[0]); for (U v : {dl & 0xff, a, b, c}) dev_note(0x801fe0, v); return dev_next() % 4; }
static U *__thiscall oxlip_all(U *all, U *file, U how) { return dev_note(0x801a00, file[0]), dev_note(0x801a00, how), all[0] = dev_next(), all; }
static U *__fastcall oxlip_names(U *names) { return dev_note(0x807d00, 1), names[0] = dev_next(), names; }
static U __thiscall oxlip_reads(U *all, U *file, U *things, U *many, U *names) {
    for (U v : {all[0], file[0], things[0], things[1], *many, names[0]}) dev_note(0x803400, v);
    return *many = dev_next() % 5, things[0] = *many || dev_next() % 2 ? ic_p(0x16004) : 0, things[1] = *many, dev_next();
}
static void __thiscall oxlip_shown(U bar, U **text, U share, U how) { h6_note<0x617eb0>(bar, share, how), nb_note(0x617eb0, *text); }
static void oxlip_loaded(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = wordy_any(), arena<U>(0x60)[1] = r.range(0, 3) ? ic_p(0x14000) : 0, rpv_global(0x1106e6c) = 0, rpv_global(0x1106e80) = 1, rpv_global(0x12f5770) = r.next();
    rpq_table(0x14000, swift_table(0), {AUV(4, 7003860, AuAny, AuW, AuW), AUV(8, 7003861, AuAny, AuW), AUV(0xc, 7003862, AuAny, AuW), AUV(0x10, 7003863, AuAny, AuW), AUV(0x14, 7003864, AuAny, AuW), AUV(0x18, 7003865, AuAny, AuW), AUV(0x1c, 7003866, AuAny, AuW), AUV(0x20, 7003867, AuAny, AuW)});
    woodruff_class<0x10e00>(r, 0x15000, 1, {}, 1), woodruff_class<0x10e80>(r, 0x15400, 2, {}, 2), woodruff_class<0x10f00>(r, 0x15800, 3, {}, 0);
    for (U k = 0; k < 4; k++) *arena<U>(0x16008 + k * 0x14) = ic_p(0x16100 + k * 0x10), *arena<U>(0x1610c + k * 0x10) = r.range(0, 5) ? ic_p(0x15000 + (U)r.range(0, 2) * 0x400) : 0;
}
// people drawn together
template <U AT, U GIVES> static U __fastcall oxlip_numbers(U a, U b) { return dev_note(AT, a), dev_note(AT, b), ic_p(GIVES); }
static U __thiscall oxlip_model(U self, U colour, U looks, U skins, U turn, U *to, U *numbers, U *before) {
    h6_note<0xbbe480>(self, colour, looks, skins, turn, *to, *numbers, *before);
    return *to += dev_next() % 3 * 32, *numbers += dev_next() % 3 * 6, *before += dev_next() % 5, dev_next();
}
static U __cdecl oxlip_shape(U shape, U to, U pose, const U *at) { return h6_note<0xbc9c70>(shape, to, pose, at[0], at[1]), dev_next(); }
static void oxlip_people(Rng &r) {
    strewn_args(r, 0);
    for (U its : {0x1307470u, 0x1307100u, 0x13077d8u, 0x1307b68u}) rpv_global(its + 0x354) = r.next(), rpv_global(its + 0x328) = (U)r.range(0, 1), rpv_global(its + 0x350) = r.next();
    rpv_global(0x13d0db8) = ic_p(0x14800), rpv_global(0x13d0e34) = r.next(), rpq_table(0x14800, swift_table(0), {AUV(0xb8, 7003868, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7003869, AuAny, AuW, AuW, AuW), AUV(0x44, 7003870, AuAny, AuW, AuW)});
    rpq_table(0x15000, swift_table(1), {AUV(0, 7003871, AuAny, AuW, AuW), AUV(8, 7003872, AuMaybe<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 7003873, AuAny, AuW)}), rpq_table(0x15040, swift_table(2), {AUV(0, 7003874, AuAny, AuW, AuW), AUV(8, 7003875, AuMaybe<0x17000>, AuW, AuW, AuW, AuW), AUV(0xc, 7003876, AuAny, AuW)}), rpq_table(0x15080, swift_table(3), {AUV(4, 7003877, AuAny, AuW)});
    for (U at : {0x15004u, 0x15044u, 0x15084u}) *arena<uint16_t>(at) = (uint16_t)r.range(1, 3);
    ic_self(0) = ic_p(0x14000), ic_self(0xc) = ic_p(0x14400), ic_self(0x18) = ic_p(0x14600), ic_self(0x20) = (U)r.range(0, 2);
    for (U k = 0; k < 2; k++) *arena<U>(0x14604 + k * 8) = (U)r.range(-1, 1) * 2;
    for (U k = 0; k < 4; k++) *arena<U>(0x14408 + k * 0x18) = k % 2 == 0 && r.range(0, 1) ? k + 1 : ~0u, *arena<U>(0x1440c + k * 0x18) = r.range(0, 9) ? k * 6 : ~0u;
    for (U k = 0; k < 4; k++) {   // how they look, and the meshes: some made already
        const U looks = 0x14c00 + k * 0x100;
        apt_byte(r, looks + 0x76, 3), *arena<U>(looks + 0x94) = (U)r.range(0, 3) - (*arena<uint8_t>(looks + 0x76) + 6u) * 6;
        *arena<U>(0x15400 + k * 4) = ic_p(0x15500 + k * 0x20), *arena<U>(0x1550c + k * 0x20) = (U)(r.range(0, 5) ? r.range(1, 5) : 0), *arena<U>(0x15510 + k * 0x20) = ic_p(0x15600), *arena<U>(0x15514 + k * 0x20) = (U)(r.range(0, 5) ? r.range(1, 12) : 0);
        const bool is_large = r.range(0, 1);
        *arena<U>(0x14a0c + k * 0x10) = ic_p(0x14a80 + k * 8), *arena<U>(0x14a80 + k * 8) = is_large ? 0x3ff8u + (U)r.range(-0x2000, 9) : (U)r.range(0, 9), *arena<U>(0x14a84 + k * 8) = is_large ? 0x7ff8u + (U)r.range(-0x3000, 9) : (U)r.range(0, 9);
    }
    for (U k = 0; k < 24; k++) *arena<U>(0x14000 + k * 0x10) = r.range(0, 1) ? ic_p(0x14a00 + (U)r.range(0, 3) * 0x10) : 0, *arena<U>(0x14004 + k * 0x10) = ic_p(0x15400), *arena<U>(0x14008 + k * 0x10) = ic_p(0x14c00 + (U)r.range(0, 3) * 0x100), *arena<U>(0x1400c + k * 0x10) = k % 6 < 5 && r.range(0, 5) ? k + 1 : ~0u;
}
// a guest mended
static U __thiscall oxlip_fits(U self, U part) { return h6_note<0x7c52b0>(self, part), part < 3 ? BasilMostly::out(0) : dev_next() | 1; }   // (only three have names to be missed by: the game itself ends at the others)
static void __fastcall oxlip_named(U *text, uint8_t look, U age) { dev_note(0x7c7de0, look), dev_note(0x7c7de0, age), nb_note(0x7c7de0, (U *)(uintptr_t)*text), *text = wordy_any(); }
static void oxlip_guest(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x133b4cc) = r.next(), rpv_global(0x13070cc) = aspen_or_none(r, 0x14080), rpv_global(0x1306cd0) = aspen_or_none(r, 0x14100), rpv_global(0x1103a88) = r.next(), rpv_global(0x130694c) = 1, rsr_ref(r, IC_SELF + 0x320, r.range(0, 2) ? ic_p(0x14700) : 0, 1, AU_D), rpq_table(IC_SELF, swift_table(0), {AUV(0, 7003878, AuAny, AuW, AuW)});
    *(float *)&ic_self(0x114) = r.real(-2, 13), *(float *)&ic_self(0x118) = r.real(-2, 5), *(float *)&ic_self(0xbc) = r.real(-2, 5), au_floats(r, IC_SELF + 0x100, IC_SELF + 0x10c, 2), *(float *)&ic_self(0x2e0) = r.range(0, 1) ? -1 : r.real(-2, 5);
    for (U k = 0; k < 3; k++) *(float *)&ic_self(0x80 + k * 4) = r.range(0, 1) ? r.real(-90, 90) : r.range(0, 1) ? 2e6f : -2e6f, apt_set(IC_SELF + 0xc3 + k, (uint8_t)(r.range(0, 1) ? 0xff : r.next()));
    apt_set(IC_SELF + 0x120, (uint8_t)r.range(0, 9)), apt_set(IC_SELF + 0x121, (uint8_t)r.range(0, 2)), apt_byte(r, IC_SELF + 0xc7, 1), ic_self(0xc8) = (U)r.range(-1, 9), ic_self(0x2a8) = r.range(0, 2) ? r.next() : ~0u, ic_self(0x90) = r.range(0, 1) ? ~0u : r.next(), ic_self(0x190) = r.range(0, 2) ? 0x102 : r.next(), ic_self(0x194) = (U)r.range(3, 10);
    for (U k = 0; k < 5; k++) {
        quick_link(0x124 + k * 0x14, k), ic_self(0x128 + k * 0x14) = ic_p(0x14200 + k * 0x10), *arena<U>(0x1420c + k * 0x10) = r.range(0, 2) ? ic_p(0x14300 + k * 0x40) : 0;
        ic_self(0xa4 + k * 4) = ic_p(0x14500 + k * 0x20), apt_set(0x1450f + k * 0x20, (uint8_t)r.range(0, 4)), *arena<U>(0x14514 + k * 0x20) = ic_p(0x14600 + k * 0x10);
        for (U i = 0; i < 4; i++) *arena<float>(0x14600 + k * 0x10 + i * 4) = tarragon_float(r, 1.1f);
    }
    if (~ic_self(0x90) && r.range(0, 1)) ic_self(0xa4) = 0;
}
// a ride that goes on
template <U AT> static U *__thiscall oxlip_said(U self, U *to) { return h6_note<AT>(self), *to = wordy_any(), to; }
static U __fastcall oxlip_item(U station) { return dev_note(0x558f80, station), *arena<U>(0x14400 + (h6_at((void *)(uintptr_t)station) - 0x14100) / 0xe0 * 4); }
static U __thiscall oxlip_holds(U self, const U *ref) { return h6_note<0x530f40>(self, ref[0]), dev_note(0x530f40, h6_at((void *)(uintptr_t)ref[1])), dev_note(0x530f40, ref[4] == (U)(uintptr_t)ref), dev_next(); }
static U __fastcall oxlip_low(const char *what, U how, FeelsOne whom) { return ra_letters(0x620470, what), dev_note(0x620470, how), nt_plain_gone(whom.words), dev_next(); }
static U __thiscall oxlip_sign(U item, U **text) { return h6_note<0x735fb0>(item), nb_note(0x735fb0, *text), dev_next(); }
static void oxlip_ride(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), rpv_global(0x12f5338) = rpv_global(0x130b5c8) = 1, rsr_ref(r, IC_SELF + 0x208, ic_p(0x14000), 1, AU_D), *arena<U>(0x14040) = ic_p(0x14100);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x138, 7003879, AuUpTo<4>, AuW), {0x50, (void *)&oxlip_said<7003880>}}), rpq_table(IC_SELF + 0x50, swift_table(2), {{0, (void *)&oxlip_said<7003881>}}), rpq_table(IC_SELF + 0x140, swift_table(3), {AUV(0x3c, 7003882, BasilSo, AuW), AUV(0x5c, 7003883, BasilSo, AuW)});
    for (U k = 0; k < 3; k++) {
        static const U BLOCKS[] = {AU_A, AU_B, AU_C};
        au_floats(r, 0x14168 + k * 0xe0, 0x14170 + k * 0xe0, 9), *arena<U>(0x14400 + k * 4) = r.range(0, 2) ? ic_p(0x14500 + k * 0x100) : 0, rsr_ref(r, 0x14598 + k * 0x100, ic_p(0x14f00 + k * 0x10), 1, BLOCKS[k]);
    }
    apt_byte(r, 0x14914, 0), *arena<uint8_t>(0x14914) = (uint8_t)(r.range(0, 4) ? 0 : r.range(1, 255));
    ic_self(0x70) = (U)(r.range(0, 4) ? 2 : r.range(0, 3)), ic_self(0xe4) = r.next(), ic_self(0xe4) &= r.range(0, 2) ? ~0x1cu : ~0u, ic_self(0xe4) &= r.range(0, 2) ? ~0x40u : ~0u;
    *(float *)&ic_self(0x268) = r.range(0, 3) ? r.real(0, 100) : 0, *(float *)&ic_self(0x250) = r.real(6.5f, 9), ic_self(0x254) = (U)r.range(0x11, 0x14), *(float *)&ic_self(0x26c) = (float)r.range(0, 9) * 5, ic_self(0x270) = ic_p(0x14a00), ic_self(0x274) = (U)r.range(r.range(0, 9) ? 1 : 0, 5), apt_byte(r, IC_SELF + 0x24c, 3), *(float *)&ic_self(0x248) = tarragon_float(r, 2000), ic_self(0x29c) = ic_p(0x14b00), *(float *)&ic_self(0x158) = tarragon_float(r, 300), ic_self(0x264) = (U)r.range(0, 5);
    for (U k = 0; k < 6; k++) *arena<U>(0x14a00 + k * 4) = (U)r.range(0, 6);
    const U listeners = (U)r.range(0, 3);
    for (U k = 0; k <= listeners; k++) *arena<U>(0x14b00 + k * 0x10) = k < listeners ? ic_p(0x14b10 + k * 0x10) : 0, *arena<U>(0x14b08 + k * 0x10) = ic_p(0x14c00 + k * 0x10), rpq_table(0x14c00 + k * 0x10, swift_table(1), {AUV(4, 7003884, AuAny, AuW, AuW)});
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
            {0x803560, oxlip_loaded, [](void *fn) { return ((void(__fastcall *)(U, U))fn)(ic_p(0x60), arena<U>(0x60)[1]), 0u; }, with(wordy_texts(joins), {all_there, room, called, ref_gone, known, {0x809430, (void *)oxlip_file}, {0x809410, (void *)&re_struct_gone<0x809410>}, {0x801fe0, (void *)oxlip_header}, {0xcd23a0, (void *)flax_put}, AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)nb_told}, AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), AUC(802f40, AuAny), {0x801a00, (void *)oxlip_all}, {0x8029a0, (void *)&re_struct_gone<0x8029a0>}, {0x807d00, (void *)oxlip_names}, {0x807d20, (void *)&re_struct_gone<0x807d20>}, {0x803400, (void *)oxlip_reads}, AU(800770, AuAny, AuW), {0x617eb0, (void *)oxlip_shown}, {0xddcf39, (void *)moor_each_gone}}), {0x1106e6c, 0x1106e80, 0x12f5770}, 40000},
            {0x7c0b80, oxlip_people, nothing, {time, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), AU(cd6480, AuAny, AuW), AUC(425920, AuAt<0x15700>), AU(9f8b40, AuAny, AuW, AuW, AuW), {0xbec340, (void *)alkanet_corners}, {0xbffb60, (void *)&oxlip_numbers<0xbffb60, 0x15040>}, {0xbe8fe0, (void *)alkanet_shape}, {0xbbe480, (void *)oxlip_model}, {0xbc9c70, (void *)oxlip_shape}, AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x13d0e34, 0x12f0058, 0x1307478, 0x130747c, 0x1307480, 0x1307484, 0x1307798, 0x13077a0, 0x13077a4, 0x13077c0, 0x13077c4, 0x1307108, 0x130710c, 0x1307110, 0x1307114, 0x1307428, 0x1307430, 0x1307434, 0x1307450, 0x1307454, 0x13077e0, 0x13077e4, 0x13077e8, 0x13077ec, 0x1307b00, 0x1307b08, 0x1307b0c, 0x1307b28, 0x1307b2c, 0x1307b70, 0x1307b74, 0x1307b78, 0x1307b7c, 0x1307e90, 0x1307e98, 0x1307e9c, 0x1307eb8, 0x1307ebc}, 60000},
            {0x7cd9b0, oxlip_guest, nothing, wordy_texts({all_there, room, known, handle, let_go, chance, any, prints, says_so, AU(964e40, AuAny, AuW, AuW, AuW), AU(7be2f0, AuAny, AuW), {0x7c52b0, (void *)oxlip_fits}, AU(7bbe50, AuAny, AuW, AuW, AuW, AuW), {0x7c7de0, (void *)oxlip_named}, AU(7bed80, AuAny, AuW, AuW), AU(7b6180, AuAny, AuW, AuW), AU(7b66b0, AuAny, AuW, AuW), AU(7859b0, AuFirst, AuW, AuW, AuW, AuW, AuW), {0x7c8a90, (void *)&auc_assigned<0x7c8a90>}, AU(783bf0, AuAny, AuW, AuW), AU(412ef0, AuAny, AuW, AuW, AuW), AU(7c6580, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AUC(425920, AuAt<0x15700>), AU(9fb360, AuAny, AuW, AuW, AuIn<3>, AuIn<3>)}), {0x133b4cc, 0x13070cc, 0x1306cd0, 0x1103a88, 0x130694c}, 60000},
            {0x5341d0, oxlip_ride, given, with(wordy_texts(joins), {handle, let_go, chance, WOODRUFF_ABOUT, AU(4c0450, AuAny, AuW, AuW), {0x558f80, (void *)oxlip_item}, AU(830210, AuAny, AuW), {0x530f40, (void *)oxlip_holds}, AU(4c3610, AuFloat, AuW), AU(4de250, AuAny, AuW, AuW), AUC(40e180, AuAt<0x14900>), AU(4bf0b0, AuUpTo<0x40>, AuW), {0x620470, (void *)oxlip_low}, AU(4de100, AuAny, AuW), AU(532930, AuMaybe<0x15000>, AuW, AuW), {0x735fb0, (void *)oxlip_sign}}), {0x12f5338, 0x130b5c8}, 100000},
        });
    }
#endif
