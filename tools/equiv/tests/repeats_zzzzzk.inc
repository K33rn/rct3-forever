// Sixteen larger functions: a pool's tool, a message about an animal, places in mind, sources, a seat's square, a text box, what waits to be drawn, plots, copies, a shadow, litter, letters, symbols (forever/src/rewrite/repeats_zzzzzk.cpp).
#if EQUIV_PART == 1
// a pool's tool
static void lupin_pool(Rng &r) {
    strewn_args(r, 2), nt_handles(), rpv_global(0x13ce3d8) = 1, rpv_global(0x13cdfe4) = r.next(), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0), swift_ref(r, IC_SELF, 0x174, r.range(0, 5) ? ic_p(0x15000) : 0, 1, 0);
    arena<U>(0x60)[0] = r.range(0, 9) ? (U)r.range(4, 11) : r.next(), ic_self(0x284) = aspen_or_none(r, 0x14000), rpq_table(0x14000, swift_table(1), {AUV(0, 7002985, AuAny, AuW, AuW)});
}
// a message
struct LupinRef { U words[5]; };
static U __fastcall lupin_told(const char *name, U kind, LupinRef who) { return h9c_note(0x620470, name), dev_note(0x620471, kind), dev_note(0x620472, who.words[0]), dev_note(0x620473, who.words[1]), nt_plain_gone(who.words), ic_p(0x14000); }
static void lupin_message(Rng &r) { strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = wordy_any(); }
// places in mind
static void lupin_places(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x12f51b4) = 1, ic_self(0x270) = ic_p(0x14000), ic_self(0x274) = (U)r.range(r.range(0, 5) ? 1 : 0, 3), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0x138, 7002986, AuUpTo<5>, AuW)}, 2, 0), quick_link(0x1bc, 3), ic_self(0x1c0) = ic_p(0x1c040);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 5) ? ic_p(0x15000) : 0, *arena<U>(0x14004 + k * 0x1c) = ic_p(0x1c000 + k * 0x40), *arena<U>(0x14014 + k * 0x1c) = (U)r.range(r.range(0, 5) ? 0 : -1, 3), *arena<U>(0x14018 + k * 0x1c) = (U)r.range(r.range(0, 5) ? 0 : -1, 3);
}
// sources
static U **__fastcall lupin_source(U **to, U source) { return dev_note(0xbd9c90, source), *to = re_text(re_one_of(RE_WORDS)), to; }
static U __cdecl lupin_warned(U message, const char *name) { return dev_note(0xc34850, message), h9c_note(0xc34851, name), dev_next(); }
static void lupin_sources(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), ic_self(0x24) = r.range(0, 2) ? ic_p(0x15000 + (U)r.range(0, 1) * 0x100) : 0, *arena<U>(0x14024) = r.range(0, 2) ? ic_p(0x15000 + (U)r.range(0, 1) * 0x100) : 0;
    for (U k = 0; k < 2; k++) rpq_table(0x15000 + k * 0x100, swift_table(0), {AUV(8, 7002987, AuAny, AuW, AuW), AUV(4, 7002988, AuAny, AuW, AuW), AUV(0x14, 7002989, AuUpTo<2>, AuW, AuW)});
}
// a seat
static U __thiscall lupin_sitter(U seat) { return h6_note<0x558f20>(seat), *arena<U>(0x90); }
static void lupin_seat(Rng &r) {
    strewn_args(r, 5), nt_handles(), rpv_global(0x130b5c8) = 1, *arena<U>(0x90) = r.range(0, 7) ? ic_p(0x14000) : 0, arena<U>(0x60)[0] = (U)r.range(-1, 4), rpq_table(IC_SELF, swift_table(1), {AUV(0x138, 7002990, AuUpTo<9>, AuW)}), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0), swift_ref(r, 0x14000, 0xa8, r.range(0, 7) ? ic_p(0x15000) : 0, 1, 0);
    for (U k = 1; k < 5; k++) arena<U>(0x60)[k] = ic_p(0x100 + k * 8);
    apt_byte(r, 0x150a0, 4), apt_byte(r, 0x150a4, 4), *arena<U>(0x150ac) = (U)r.range(0, 4), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(0x15800), apt_set(0x15804, (uint8_t)r.range(1, 6)), apt_set(0x15805, (uint8_t)r.range(1, 6));
}
// a text box
static void lupin_box(Rng &r) { strewn_args(r, 0), ic_self(0x10c) = aspen_or_none(r, 0x14000), rpq_table(0x14000, swift_table(0), {AUV(0, 7002991, AuAny, AuW, AuW)}), ic_self(0x114) = wordy_any(), ic_self(0xf8) = wordy_any(), ic_self(0xe8) = aspen_or_none(r, 0x14204), *arena<U>(0x14200) = (U)r.range(0, 5); }
// what waits to be drawn
static void lupin_waiting(Rng &r) {
    strewn_args(r, 0), ic_self(0x48) = (U)r.range(-1, 3), ic_self(0x4c) = ic_p(0x14000), ic_self(0x50) = (U)r.range(-1, 3);
    for (U clock : {0x1340f18u, 0x1340ba8u}) {
        rpv_global(clock + 0x328) = (U)r.range(0, 1), rpv_global(clock + 0x354) = r.next(), rpv_global(clock + 0x350) = r.next(), rpv_global(clock + 0x330) = r.next(), rpv_global(clock + 0x334) = r.next();
        for (U k = 0; k < 4; k++) rpv_global(clock + 8 + k * 4) = r.next();
    }
    rpv_global(0x12f0058) = r.next();
    for (U k = 0; k < 3; k++) {
        *arena<U>(0x14000 + k * 0x58) = (U)r.range(r.range(0, 5) ? 1 : -1, 3), *arena<U>(0x14024 + k * 0x58) = (U)r.range(r.range(0, 5) ? 1 : -1, 3);
        U n = 0;
        for (U at : {0x10u, 0x14u, 0x18u, 0x20u}) *arena<U>(0x14000 + k * 0x58 + at) = ic_p(0x15000 + k * 0x100 + n++ * 0x20);
        for (U j = 0; j < 3; j++) *arena<U>(0x15040 + k * 0x100 + j * 4) = (U)r.range(-1, 3);
    }
}
// plots
static void lupin_plot(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 3), ic_self(0x94) = ic_p(0x14000), ic_self(0x98) = ic_p(0x14200), ic_self(0xa0) = 4, ic_self(0x9c) = (U)r.range(0, 4), apt_set(AU_A + 0x5c, (uint8_t)r.range(0, 9)), apt_set(AU_A + 0x5d, (uint8_t)r.range(0, 9));
    for (U k = 0; k < 4; k++) apt_byte(r, 0x14000 + k * 0x2c, 1), *arena<U>(0x14008 + k * 0x2c) = (U)r.range(-3, 11), *arena<U>(0x1400c + k * 0x2c) = (U)r.range(-3, 11);
}
// a sound copied
static void lupin_sound(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), rpv_global(0x13e3318) = r.next(), *arena<U>(0x140bc) = aspen_id(r), *arena<U>(0x140c0) = aspen_id(r); }
// made once known
static U *__thiscall lupin_kind(U *kind, U of, U at) { return dev_note(0xbeca40, of), dev_note(0xbeca41, at), kind[0] = of, kind[1] = at, kind; }
static void lupin_made(Rng &r) { strewn_args(r, 3), arena<U>(0x60)[0] = r.range(0, 2) ? ic_p(0x14000) : 0, rpv_global(0x1310f00) = rpv_global(0x13428bc) = ic_p(0x14100), apt_byte(r, 0x14004, 1), apt_byte(r, 0x14104, 1); }
// a shadow
static void lupin_shadow(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = r.range(0, 9) ? (U)r.range(0, 3) : r.next(), apt_byte(r, IC_SELF + 0x34, 1), apt_byte(r, AU_A + 0x14, 1), rpv_global(0x13d0db8) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {AUV(0xb8, 7002992, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7002993, AuAny, AuW, AuW, AuW)});
    for (U at : {0x13d0e34u, 0x131158cu, 0x13114acu, 0x1311474u, 0x13115fcu}) rpv_global(at) = r.next();
    for (U k = 0; k < 16; k++) rpv_global(0x10f2fa0 + k * 4) = r.next();
}
// litter
static U __thiscall lupin_litter(U self, U a, U b, U c) { return h6_note<0x7232c0>(self, a, b, c), *(U *)(uintptr_t)(self + 0x2c) = dev_next(), self; }
template <U AT> static U __thiscall lupin_keeps(U to, const U *from) { return h6_note<AT>(to, from[0], from[1], from[5], from[6] & 0xff), dev_next(); }
static void lupin_sweeps(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x130625c) = r.range(0, 1) ? ic_p(AU_B) : 0;
    for (U k = 0; k < 3; k++) *arena<float>(IC_SELF + 0x80 + k * 4) = (float)r.range(-90, 90) / 4;
}
// an effect
static void lupin_effect(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x133a158) = 1, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0), tarn_class<0x10e80>(r, 0x15200, swift_table(1), {}, 2, 0), arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(0x15000) : 0;
    ic_self(0x328) = ic_p(0x14300), ic_self(0x32c) = ic_p(0x14304), *arena<U>(0x14300) = aspen_id(r), *arena<U>(0x14304) = aspen_id(r), ic_self(0x6c) = ic_p(0x14000);
    const U many = (U)r.range(0, 3);
    for (U k = 0; k <= many; k++) *arena<U>(0x14000 + k * 0x10) = k < many ? ic_p(0x14010 + k * 0x10) : 0, *arena<U>(0x14004 + k * 0x10) = k ? ic_p(0x14000 + (k - 1) * 0x10) : ic_p(0x142f0), *arena<U>(0x14008 + k * 0x10) = k < many ? ic_p(0x14100 + k * 0x40) : 0;
    *arena<U>(0x142f0) = ic_p(0x14000);
    for (U k = 0; k < 3; k++) swift_ref(r, 0x14100 + k * 0x40, 0x14, ic_p(0x15000 + (U)(r.range(0, 2) != 0) * 0x200), 1, k);
}
// letters
static U **__thiscall lupin_letter(U **to, U letter) { return h6_note<0xbd05b0>((U)(uintptr_t)to), dev_note(0xbd05b1, letter), *to = re_text(re_one_of(RE_WORDS)), to; }
static U __thiscall lupin_same(U *const *one, U *const *other) { return nb_note(0xbce970, *one), nb_note(0xbce971, *other), dev_next() % 4 ? 0 : dev_next() | 1; }
static U __cdecl lupin_language() { return dev_note(0x436190, 0), rpv_global(0x1305be4) = ic_p(0x14000), dev_next(); }
static U __thiscall lupin_typed(U self, U *const *letter, U from, U to) { return h6_note<0x68d7d0>(self, from, to), nb_note(0x68d7d1, *letter), dev_next(); }
static void lupin_letters(Rng &r) {
    strewn_args(r, 0), rpv_global(0x1305be4) = r.range(0, 2) ? ic_p(0x14000) : 0, *arena<U>(0x14024) = wordy_any(), ic_self(0xe0) = ic_p(0x14100), *arena<U>(0x14224) = ic_p(0x14300), *arena<U>(0x14300) = wordy_any(), *arena<U>(0x14228) = (U)r.range(-1, 4);
    if (r.range(0, 4) == 0) ++*(U *)(uintptr_t)*arena<U>(0x14300);
}
// symbols
static U __fastcall lupin_find(U with, U which, U **name) { return dev_note(7002994, with), dev_note(7002994, which), re_note_bytes(7002994, *name), --(*name)[0], *name = re_text(re_one_of(RE_WORDS), true), (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static U __fastcall lupin_symbol(const char *name, U length) { return h9c_note(0xcbc870, name), dev_note(0xcbc871, length), dev_next(); }
static void lupin_symbols(Rng &r) {
    strewn_args(r, 1), ic_self(4) = (U)(uintptr_t)&lupin_find, ic_self(0x10) = (U)(uintptr_t)re_text(re_one_of(RE_WORDS), true), ic_self(0x24) = (U)r.range(0, 3), ic_self(0x30) = ic_p(0x14000), rpv_global(0x10f45c8) = r.next(), rpv_global(0x13f7014) = r.next();
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 0xc) = r.range(0, 5) ? (U)(uintptr_t)re_text(re_one_of(RE_WORDS), true) : ic_self(0x10);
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
            {0xabbab0, lupin_pool, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, {AU(abf250, AuAny, AuW, AuW, AuW, AuW, AuW), AU(a9f090, AuMaybe<0x15800>, AuW, AuW), AU(aaf4e0, AuAny, AuW), AU(aaf680, AuAny, AuW), AU(aaf900, AuAny, AuW, AuW, AuW), AU(abb3c0, AuAny, AuW, AuW, AuW), AU(abaef0, AuAny, AuW), AU(a9ef10, AuAny, AuW, AuW)}, {0x13ce3d8, 0x13cdfe4}, 20000},
            {0xba9700, lupin_message, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({all_there, handle, AU(baf4d0, AuMaybe<0x15000>, AuW), {0x620470, (void *)lupin_told}}), {}, 10000},
            {0x7df090, lupin_places, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; }, {handle, let_go, AU(7cd220, AuAny, AuW, AuW, AuW), AU(7dc790, AuAny, AuW, AuW)}, {0x12f51b4}, 20000},
            {0xbd9d20, lupin_sources, answers_of, wordy_texts({all_there, narrow, bytes_room, {0xbd9c90, (void *)lupin_source}, {0xc34850, (void *)lupin_warned}, AU(c20f60, AuAny, AuW)}), {}, 20000},
            {0x5362b0, lupin_seat, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]) & 0xff; }, {AU(532dc0, AuMaybe<0x14800>, AuW, AuW), {0x558f20, (void *)lupin_sitter}, AUC(40a090, AuAt<AU_A>), AU(800860, AuAny, AuW)}, {0x130b5c8}, 30000},
            {0x68ec00, lupin_box, nothing, wordy_texts({all_there, {0xddcf39, (void *)moor_each_gone}, AU(6b08f0, AuAny, AuW), AU(cd2b50, AuAny, AuW), AU(6b0ea0, AuAny, AuW)}), {}, 10000},
            {0x97adf0, lupin_waiting, nothing, {AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x4363d0, (void *)rpw_ticks}, AUC(425920, AuAt<AU_A>), AU(9f8b40, AuAny, AuW, AuW, AuW), AUC(ce7cc0, AuAt<AU_B>), AU(ce9200, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x12f0058, 0x1340f20, 0x1340f24, 0x1340f28, 0x1340f2c, 0x1341240, 0x1341248, 0x134124c, 0x1341268, 0x134126c, 0x1340bb0, 0x1340bb4, 0x1340bb8, 0x1340bbc, 0x1340ed0, 0x1340ed8, 0x1340edc, 0x1340ef8, 0x1340efc}, 20000},
            {0x4cde30, lupin_plot, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AUC(40a010, AuAt<AU_A>), AU(724580, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 30000},
            {0xc10b30, lupin_sound, answers_two, {AU(ca1eb0, AuMaybe<0x15000>, AuW, AuW, AuW), AU(c0d530, AuAny, AuW, AuW), AU(c0a110, AuAny, AuW, AuW), AU(c106b0, AuAny, AuW, AuW), AU(c10730, AuFirst, AuW, AuW), AU(c109c0, AuFirst, AuW, AuW), AU(c0d640, AuAny, AuW, AuW, AuW)}, {0x13e3318}, 10000},
            {0x875ce0, lupin_made, answers_of, {{0xbeca40, (void *)lupin_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>), AU(8fb150, AuAny, AuW), AU(488290, AuAny, AuW, AuW, AuW, AuIn<2>, AuIn<2>), AU(be79b0, AuAny, AuW, AuW, AuW)}, {0x1310f00, 0x13428bc}, 10000},
            {0xafdfa0, lupin_shadow, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AU(afdec0, AuAny, AuW), AUC(438c10, AuAt<AU_B>), AU(454cb0, AuAny, AuW), AU(454c00, AuAny, AuW), AUC(40e980, AuAt<AU_A>), AU(afa5b0, AuAny, AuW)}, {0x13d0db8, 0x13d0e34, 0x131158c, 0x13114ac, 0x1311474, 0x13115fc, 0x10f2fa0, 0x10f2fa4, 0x10f2fa8, 0x10f2fac, 0x10f2fb0, 0x10f2fb4, 0x10f2fb8, 0x10f2fbc, 0x10f2fc0, 0x10f2fc4, 0x10f2fc8, 0x10f2fcc, 0x10f2fd0, 0x10f2fd4, 0x10f2fd8, 0x10f2fdc}, 10000},
            {0xa39c90, lupin_made, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {{0xbeca40, (void *)lupin_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>), AU(800a80, AuAny, AuW, AuW, AuW, AuW), AU(981ee0, AuAny, AuW, AuW), AU(bd05b0, AuAny, AuW, AuW)}, {0x1310f00, 0x13428bc}, 10000},
            {0x769cb0, lupin_sweeps, nothing, {all_there, handle, unlinked, let_go, {0x7232c0, (void *)lupin_litter}, AU(800860, AuAny, AuW), AU(71b370, AuMaybe<0x15000>, AuW, AuIn<3>, AuW), AU(7c32f0, AuAny, AuW, AuW), {0x75ae10, (void *)&lupin_keeps<0x75ae10>}}, {0x130625c}, 10000},
            {0x92c5c0, lupin_effect, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {all_there, AU(90f880, AuAny, AuW, AuW), AU(923e00, AuAny, AuW)}, {0x133a158}, 20000},
            {0x68e200, lupin_letters, nothing, wordy_texts({all_there, {0x436190, (void *)lupin_language}, {0xbce970, (void *)lupin_same}, {0xbd05b0, (void *)lupin_letter}, {0x68d7d0, (void *)lupin_typed}}), {0x1305be4}, 20000},
            {0xcbe870, lupin_symbols, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, wordy_texts({all_there, bytes_room, {0xbd0520, (void *)h9c_no_bytes}, AU(cbe170, AuAny, AuW, AuW), {0xcbc870, (void *)lupin_symbol}}), {0x10f45c8, 0x13f7014}, 10000},
        });
    }
#endif
