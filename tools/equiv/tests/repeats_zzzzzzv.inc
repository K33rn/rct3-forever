// A guest who comes, somewhere to look, a camera seat pointed at, a text put in its box, the nearest one asked, places taken (forever/src/rewrite/repeats_zzzzzzv.cpp).
#if EQUIV_PART == 1
template <U AT, U THERE, U EACH, U MANY> static U *__thiscall orache_pose(U self, U *to, U which) {   // one of several, as it was put there
    h6_note<AT>(self, which);
    return (U *)memcpy(to, arena<U>(THERE + which % MANY * EACH), 0x40);
}
// a guest who comes
static U __fastcall orache_looks(uint8_t age, uint8_t look, U *to) {
    dev_note(0x7c2ff0, age), dev_note(0x7c2ff0, look);
    for (U k = 0; k < 3; k++) to[k] = dev_next();
    return dev_next() % 9 ? dev_next() | 1 : dev_next() << 8;
}
static U __fastcall orache_gate(U *from) { return dev_note(0x758b50, *from), *from = dev_next() % 2 ? ic_p(0x14100) : 0, dev_next() % 5 ? ic_p(0x14000) : 0; }
static float *__thiscall orache_middle(U self, float *to) { dev_note(0x726930, self); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return to; }
static void orache_guest(Rng &r) {
    strewn_args(r, 4), nt_handles(), arena<U>(0x60)[0] = (U)r.range(0, 5), arena<U>(0x60)[1] = (U)r.range(0, 3), arena<U>(0x60)[2] = aspen_or_none(r, 0x14000), arena<U>(0x60)[3] = r.range(0, 1) ? ic_p(0x14100) : 0;
    rpv_global(0x1311650) = aspen_or_none(r, AU_A), *arena<U>(AU_A + 0x54) = ic_p(0x10100), apt_byte(r, AU_A + 0x2c, 1), rpv_global(0x130694c) = 1, rsr_ref(r, 0x14b20, ic_p(0x14f00), 1, AU_D), rpv_global(0x134180c) = r.next(), rpv_global(0x1306a64) = r.range(0, 1) ? r.next() | 1 : 0, rpv_global(0x10edc08) = (U)r.range(0, 1), rpv_global(0x10edc10) = (U)r.range(0, 1);
    for (U k = 0; k < 3; k++) quick_link(0x14800 + 0x124 + k * 0x14 - IC_SELF, k);
    quick_link(0x14800 + 0x1bc - IC_SELF, 5), *arena<U>(0x14998) = ic_p(0x15600), apt_byte(r, 0x1482c, 1), au_floats(r, 0x14900, 0x1490c, 9), rpv_global(0x1306194) = aspen_or_none(r, 0x15700);
    for (U k = 0; k < 6; k++) {
        static const U AT[] = {0x60, 0x74, 0x88, 0x9c, 0xb0, 0x100};
        *arena<U>(0x15700 + AT[k]) = ic_p(0x15900 + k * 0x10), *arena<U>(0x15704 + AT[k]) = (U)r.range(0, 3), au_floats(r, 0x15900 + k * 0x10, 0x15910 + k * 0x10, 90);
    }
}
// somewhere to look
static U __thiscall orache_told(U self, FeelsOne who, U how, U much) { return dev_note(0x7cf7e0, self), nt_plain_gone(who.words), dev_note(0x7cf7e0, how), dev_note(0x7cf7e0, much), dev_next(); }
static U __thiscall orache_same(uint8_t *how, U **one, const char *other) { return dev_note(0xcd5370, *how), nb_note(0xcd5370, *one), ra_letters(0xcd5370, other), dev_next() % 4 == 0 ? dev_next() | 1 : 0; }
static U __thiscall orache_many(U self, U how) { return h6_note<7003802>(self, how), *arena<U>(0x14900); }
static void orache_look(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x130b5c8) = rpv_global(0x12f565c) = 1, rsr_ref(r, 0x14098, ic_p(0x14300), 1, AU_D), rsr_ref(r, IC_SELF + 0x44, ic_p(0x15000), 1, AU_C);
    const U many = (U)r.range(0, 7);
    *arena<U>(0x14384) = ic_p(0x14400), *arena<U>(0x1440c) = r.range(0, 12) ? ic_p(0x14600) : 0, *arena<U>(0x14614) = (U)r.range(0, 9) ? 1 : 0, *arena<U>(0x14618) = ic_p(0x14640), *arena<U>(0x14640) = ic_p(0x14680), *arena<U>(0x14680) = r.range(0, 12) ? 3 : 2, *arena<U>(0x14694) = ic_p(0x146c0), *arena<U>(0x146d0) = ic_p(0x14c00), *arena<U>(0x14900) = many;
    rpq_table(0x14408, swift_table(0), {{8, (void *)&orache_pose<7003801, 0x15400, 0x40, 8>}, {0xc, (void *)orache_many}}), rpq_table(0x14040, swift_table(1), {AUV(0x94, 7003803, AuAt<0x14200>, AuW)}), rpq_table(0x150e0, swift_table(2), {AUV(0x1c, 7003804, AuAt<0x15200>, AuW)});
    static const char *const NAMES[] = {"LookAt01", "LookAt", "Look", "lookatme", "Seat01"};
    for (U k = 0; k < 8; k++) *arena<U>(0x14c00 + k * 0x60) = wordy_text(NAMES[r.range(0, 5) ? r.range(0, 1) : r.range(2, 4)]), *arena<uint8_t>(0x14c54 + k * 0x60) = (uint8_t)r.range(0, 9), au_floats(r, 0x15430 + k * 0x40, 0x1543c + k * 0x40, r.range(0, 2) ? 4.0f : 30.0f);
    au_floats(r, 0x15230, 0x1523c, 4), *arena<U>(0x14210) = r.range(0, 2) ? 0x49 : r.range(0, 1) ? 0x47 : r.next(), *arena<U>(0x142e4) = (U)r.range(2, 4), *arena<float>(0x14378) = r.real(-4, 12), rpv_global(0x12f54c0) = r.range(0, 2) == 0, ic_self(0x90) = ic_p(0x15a00), ic_self(0x94) = (U)r.range(0, 3), *(float *)&rpv_global(0x10eea00) = tarragon_float(r, 3);
}
// a camera seat pointed at
static U *__thiscall orache_camera(U self, U *to, U which, U how) { return h6_note<7003805>(self, which, how), *to = wordy_any(), to; }
static U __thiscall orache_ray(U self, U x, U y, float *from, float *way) { h6_note<0xcd79c0>(self, x, y); for (U k = 0; k < 3; k++) from[k] = rpx_float() / 9, way[k] = rpx_float() / 90; return dev_next(); }
static void orache_seat(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14f00), au_floats(r, 0x14f00, 0x14f08, 900), rpv_global(0x13429a8) = aspen_or_none(r, 0x14d00), *arena<U>(0x14d48) = r.range(0, 1) ? ic_p(0x14f40) : 0, rpv_global(0x12f83f0) = ic_p(0x14e00), au_floats(r, 0x14e7c, 0x14e8c, 900);
    rpv_global(0x12f5544) = 0, woodruff_class<0x10e00>(r, 0x15000, 0, {}, 1), woodruff_class<0x10e80>(r, 0x15800, 1, {}, r.range(0, 1)), rpv_global(0x12f4e4c) = ic_p(0x14000), *arena<U>(0x14064) = ic_p(0x14100), *arena<U>(0x14100) = r.range(0, 5) ? ic_p(0x14110) : 0, *arena<U>(0x14108) = ic_p(0x15000), *arena<U>(0x156b0) = (U)r.range(0, 2), *arena<U>(0x15eb0) = (U)r.range(0, 2), *arena<U>(0x144c4) = (U)r.range(0, 2), *arena<U>(0x14c20) = aspen_or_none(r, 0x14600);
    rpq_table(0x14600, swift_table(3), {{4, (void *)orache_camera}, {8, (void *)&orache_pose<7003806, 0x16000, 0x40, 5>}, AUV(0xc, 7003807, AuUpTo<5>, AuW, AuW)}), rpq_table(0x14700, swift_table(4), {AUV(0xe4, 7003808, AuAny, AuW)}), ic_self(0x11c) = ic_p(0x14700), *arena<U>(0x1485c) = wordy_any(), *arena<U>(0x14860) = wordy_any();
    for (U k = 0; k < 5; k++) au_floats(r, 0x16030 + k * 0x40, 0x1603c + k * 0x40, r.range(0, 1) ? 20.0f : 90.0f);
}
// a text put in its box
static U orache_letter(U most) { return dev_next() % 9 ? ic_p(0x14200 + dev_next() % most * 8) : 0; }
static U __thiscall orache_drawn(U self, U letter, U font, U how) { return h6_note<7003809>(self, letter, font, how), orache_letter(8); }
static U __thiscall orache_picture(U self, const char *name) { return dev_note(0xbd5110, self), ra_letters(0xbd5110, name), orache_letter(8); }
static U **__fastcall orache_tag(U **to, U **text) {   // what is between braces, a second brace, or nothing when there is no end
    nb_note(0xbd77c0, *text);
    char name[32];
    U many = 0;
    const uint16_t *from = (const uint16_t *)(uintptr_t)(*text)[3] + 1;
    const uint16_t *const end = from + (*text)[1] - 1;
    if (from < end && *from == '{') name[many++] = '{';
    else {
        while (from < end && *from != '}' && many < 30) name[many++] = (char)*from++;
        if (from >= end) many = 0;
    }
    return name[many] = 0, *to = (U *)(uintptr_t)wordy_text(name), to;
}
static U __thiscall orache_line(U self, const U *at, U **text, U many, U colour, U gap, U space, U how) { return dev_note(7003810, self), dev_note(7003810, at[0]), dev_note(7003810, at[1]), nb_note(7003810, *text), h6_note<7003810>(many, colour, gap, space, how), dev_next(); }
static void orache_text(Rng &r) {
    static const char *const WORDS[] = {"Hello big wide world\nand more of it", "a {star} b", "{{x {{", "{C0}red {C9}blue {x", " ", "  two  spaces here ", "{star} {star}x{CC}{C10}", "abcdefghijklmnop", "", "\n\n a\n"};
    strewn_args(r, 7), *arena<U>(0x14100) = wordy_text(WORDS[r.range(0, 9)]), arena<U>(0x60)[1] = ic_p(0x14100), arena<U>(0x60)[2] = arena<U>(0x14100)[0] ? ((U *)(uintptr_t)*arena<U>(0x14100))[1] + (U)r.range(r.range(0, 2) ? 0 : -3, 1) : 0;
    for (U k : {0u, 4u, 5u}) arena<float>(0x60)[k] = r.range(0, 4) ? r.real(-2, 2) : 0;
    if ((int)arena<U>(0x60)[2] < 0) arena<U>(0x60)[2] = 0;
    ic_self(0x7c) = ic_p(0x14000), au_floats(r, 0x14004, 0x1400c, 9), *(float *)&ic_self(0x90) = r.real(0, 4), *(float *)&ic_self(0x94) = r.range(0, 2) ? r.real(0, 4) : 0, ic_self(0x98) = (U)r.range(0, 3), *(float *)&ic_self(0x9c) = r.real(-4, 9), *(float *)&ic_self(0xa0) = r.range(0, 2) ? r.real(5, 60) : 300;
    for (U k = 0; k < 16; k++) *arena<float>(0x14200 + k * 4) = r.real(0, 3);
    rpv_global(0x13d0db8) = ic_p(0x14300), rpq_table(0x14300, swift_table(0), {{0x78, (void *)orache_drawn}}), rpq_table(IC_SELF, swift_table(1), {{0x68, (void *)orache_line}});
}
// the nearest one asked
static U __thiscall orache_way(U self, const U *ends, U *way, U how, U much, U half) { return h6_note<0x7e8ca0>(self, ends[0], ends[1], ends[2] & 0xffffff, ends[3] & 0xffff, how, much, half), way[1] = (dev_next() & 0xffff) | (dev_next() % 30 - 2) << 16, dev_next() % 7 ? dev_next() | 1 : dev_next() << 8; }
static void orache_asked(Rng &r) {
    strewn_args(r, 1), rpv_global(0x130625c) = aspen_or_none(r, 0x14200), apt_byte(r, 0x1422c, 1), rpv_global(0x1309e20) = aspen_or_none(r, 0x14300);
    *arena<U>(0x14c08) = (r.next() & ~3u) | (U)(r.range(0, 2) ? 3 : r.range(0, 3)), *arena<U>(0x14408) = (r.next() & ~3u) | (U)r.range(0, 3);
    *arena<U>(0x14ce0) = r.range(0, 1) ? ic_p(0x14f00) : 0, *arena<U>(0x14d40) = ic_p(0x15000);
    const U many = (U)r.range(0, 4);
    for (U k = 0; k <= many; k++) *arena<U>(0x15000 + k * 0x10) = k < many ? ic_p(0x15010 + k * 0x10) : 0;
    ic_self(0x10) = r.range(0, 3) ? ic_p(0x14700) : 0, rpq_table(0x14700, swift_table(0), {AUV(0x64, 7003811, AuUpTo<5>, AuW)}), ic_self(0x30) = r.range(0, 2) ? ic_p(0x14000 + (U)r.range(0, 1) * 0x800) : 0, ic_self(0x34) = (U)(r.range(0, 5) ? r.range(0, 9) : -1), *(float *)&ic_self(0x3c) = r.real(0, 90), apt_byte(r, IC_SELF + 0x40, 1), ic_self(0x44) = (U)r.range(-1, 2), ic_self(0x48) = (r.next() & ~3u) | (U)r.range(0, 3);
}
// places taken
static U __fastcall orache_kind(U self) { return dev_note(7003814, self), *arena<U>(0x14fe0) ? ic_p(0x14000) : 0; }
static void orache_places(Rng &r) {
    strewn_args(r, 2), *arena<U>(0x14fe0) = (U)r.range(0, 30), apt_byte(r, 0x60, 1), rpv_global(0x130b5c8) = rpv_global(0x12f5638) = 1, rsr_ref(r, IC_SELF + 0x98, ic_p(0x14e00), 1, AU_D), rsr_ref(r, IC_SELF + 0x140, ic_p(0x14240), 1, AU_C);
    const U many = (U)r.range(0, 4);
    *arena<U>(0x14310) = ic_p(0x15000), *arena<U>(0x14314) = many, *arena<U>(0x14354) = r.range(0, 5) ? 9 : many;
    *arena<U>(0x14010) = r.range(0, 1) ? 3 : 4, *arena<U>(0x14018) = (r.next() & ~0x400040u) | (r.range(0, 1) ? 0x400000 : 0) | (r.range(0, 3) ? 0x40 : 0), *arena<U>(0x14064) = (U)(r.range(0, 9) ? 2 : 7), au_floats(r, 0x140b0, 0x140bc, 90), *arena<U>(0x140e4) = (U)r.range(1, 3), *arena<U>(0x140f4) = (U)r.range(0, 3), *arena<U>(0x140f8) = ic_p(0x15400), *arena<U>(0x14af4) = ic_p(0x14b80);
    *(float *)&ic_self(0x1c0) = r.real(-9, 9);
    rpq_table(IC_SELF + 0x40, swift_table(0), {AUV(0x1c, 7003812, AuAny, AuW, AuOutW<6>), AUV(0x24, 7003813, AuAt<0x14f80>, AuW), {0x94, (void *)orache_kind}});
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
            {0x76d240, orache_guest, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); }, {{0xbcdfc0, (void *)re_alloc}, known, chance, any, handle, let_go, ground, ground_ready, {0x7c2ff0, (void *)orache_looks}, {0x758b50, (void *)orache_gate}, AU(76b880, AuAt<0x14800>, AuW, AuW, AuW, AuW), AU(75a800, AuAny, AuW), {0x726930, (void *)orache_middle}, AU(7e5110, AuAny, AuW, AuW), AUC(708520, AuAt<0x15700>), AU(786a90, AuUpTo<4>, AuW), AUF(7c3050, AuFloat, AuB, AuX), AU(7cd220, AuAny, AuW, AuW, AuW), AU(9dad30, AuMaybe<0x14f80>, AuW, AuW), AU(9d9bc0, AuAny, AuW), AU(784b20, AuAny, AuW, AuW), AU(786800, AuAny, AuW), AU(786830, AuAny, AuW), AU(7884b0, AuAny, AuW, AuW)}, {0x1311650, 0x130694c, 0x134180c, 0x1306a64, 0x10edc08, 0x10edc10, 0x1306194}, 60000},
            {0x5f0b70, orache_look, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({{0xbcdfd0, (void *)peony_alloc}, chance, any, handle, AU(5f0600, AuAny, AuW), AU(5efd60, AuAt<0x14000>, AuW), {0xcd5370, (void *)orache_same}, AU(5f02b0, AuAny, AuW, AuW), AU(4d1840, AuAt<0x14f80>, AuW), {0x7cf7e0, (void *)orache_told}, AU(5f07b0, AuAny, AuW, AuW)}), {0x130b5c8, 0x12f565c, 0x12f54c0, 0x10eea00}, 60000},
            {0x57afb0, orache_seat, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({AUC(a63450, AuAt<0x14d00>), {0xcd79c0, (void *)orache_ray}, AU(5a7300, AuMaybe<0x14400>, AuW, AuW), AU(561240, AuMaybe<0x14800>, AuW, AuW), {0x510910, (void *)&sweetflag_texted<0x510910>}, {0x4bf970, (void *)woodruff_next}}), {0x13429a8, 0x12f83f0, 0x12f5544, 0x12f4e4c}, 40000},
            {0xbd78a0, orache_text, [](void *fn) { const U *a = arena<U>(0x60); const float *f = arena<float>(0x60); const float got = ((float(__thiscall *)(void *, float, U, U, U, float, float, U))fn)(AU_SELF, f[0], a[1], a[2], a[3], f[4], f[5], a[6]); return *(const U *)&got; }, wordy_texts({AU(bd1420, BasilMostly, AuW, AuW), {0xbd77c0, (void *)orache_tag}, {0xbd5110, (void *)orache_picture}}), {0x13d0db8}, 60000},
            {0x7a2710, orache_asked, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {{0xbcdfc0, (void *)re_alloc}, known, paths_made, AU(4c4110, AuMaybe<0x14800>, AuW), AU(7a06d0, AuAny, AuW, AuOut<3>), AU(71b370, AuMaybe<0x14a00>, AuW, AuIn<3>, AuW), AU(7e50e0, AuAny, AuW), AU(7e5100, AuAny, AuW), AU(7e6ea0, AuFirst, AuW), {0x7e8ca0, (void *)orache_way}, AU(7ae680, BasilSo, AuW, AuB, AuB), AU(536400, BasilMostly, AuW, AuW, AuOut<3>, AuW)}, {0x130625c, 0x1309e20}, 100000},
            {0x5ca360, orache_places, [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; }, {{0xbcdfc0, (void *)re_alloc}, AU(5c0040, AuAt<0x14200>, AuW), AU(bc78f0, AuFloat, AuW), AU(5dbbf0, TormentilSeldom, AuW, AuW, AuW, AuW), AU(5d6e80, AuAny, AuW, AuW), AU(843900, AuAny, AuOutW<6>), AU(5d48d0, AuAt<0x14f40>, AuW), AU(59acc0, AuAt<0x14400>, AuW), AU(bc51e0, AuAny, AuW), AU(59a2d0, AuAny, AuW), AU(bc9430, AuAny, AuW, AuW, AuW, AuB, AuW, AuW), AU(bc9280, BasilSo, AuW), AU(bc53b0, AuUpTo<9>, AuW), AU(80b940, AuMaybe<0x14fc0>, AuW, AuIn<6>, AuW, AuW, AuW, AuW, AuW), AU(80b670, AuAny, AuW, AuW), AU(846ff0, AuAny, AuW, AuIn<6>, AuW, AuW), AUF(8438e0, AuAny, AuW, AuW), AU(80ba20, AuAny, AuW, AuW), AU(5c00c0, AuMaybe<0x14c00>, AuW), AU(5c6e30, AuMaybe<0x14d00>, AuW)}, {0x130b5c8, 0x12f5638}, 60000},
        });
    }
#endif
