// Seven functions: a ride's own camera, a group's next square, a track pointed at, a camera that hangs, a car's lines, a show's camera, a figure put
// (forever/src/rewrite/repeats_zzzzzzn.cpp).
#if EQUIV_PART == 1
// a ride's own camera
static void yarrowby_view(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<float>(0x60)[1] = tarragon_float(r, 1), rpv_global(0x130bbec) = 0, rpv_global(0x130b5c8) = 0;
    swift_ref(r, IC_SELF + 0x1d4, 0x14, ic_p(0x14400), 0, 0), swift_ref(r, 0x14400 + 0x94, 0x14, ic_p(0x14800), 0, 1), au_floats(r, 0x148f0, 0x14930, 3), au_floats(r, 0x15000, 0x15050, 9), au_floats(r, 0x140a0, 0x140ac, 90);
    static const U KINDS[] = {0, 1, 5};
    *arena<U>(0x140b4) = KINDS[r.range(0, 2)], *arena<U>(0x140b8) = (U)r.range(0, 4), *arena<U>(0x140bc) = (U)r.range(0, 4), *arena<U>(0x140f0) = (U)r.range(0, 4), *arena<U>(0x140f4) = (U)r.range(0, 3), *arena<U>(0x140f8) = (U)r.range(0, 2);
    if (r.range(0, 9) == 0) for (U k = 0; k < 3; k++) *arena<U>(0x140a0 + k * 4) = *arena<U>(0x14920 + k * 4);
}
// a group's next square
static U __thiscall yarrowby_square(U map, const U *place, float *height) { h6_note<0x71b370>(map, place[0], place[1], place[2]); if (height) *height = dev_next() % 2 ? ((const float *)place)[1] + rpx_float() / 40 : rpx_float(); return dev_next() % 4 ? ic_p(0x14200) : 0; }
static U __thiscall yarrowby_nearest(U self, const uint8_t *cell, U none, U way, U *looked, U a, U b, U c, U d) {
    h6_note<0x7e8100>(self, cell[0], cell[1], none, way, a, b, c, d), h6_note<0x7e8101>(looked[0], looked[4], looked[5], looked[6], looked[8], looked[9] & 0xff, looked[10]);
    return looked[8] = dev_next() % 2 ? ic_p(0x14280) : 0, dev_next();
}
static U __stdcall yarrowby_by(U it) { return dev_note(0x7c3080, it), dev_next(); }
static U __thiscall yarrowby_guest(U self, U which) { return h6_note<0x773710>(self, which), ic_p(0x15800 + which % 4 * 0x800); }
static U __thiscall yarrowby_leads(U self, U part) { h6_note<7003480>(self, part); const U way = dev_next() % 5; return way < 3 ? ic_p(0x14200) : way == 3 ? 0 : ic_p(0x14240); }
static void yarrowby_group(Rng &r) {
    strewn_args(r, 1), betony_grid(r, 1), nt_handles(), arena<float>(0x60)[0] = tarragon_float(r, 3), *arena<float>(0x14c14) = 0.05f + tarragon_float(r, 1), rpv_global(0x130654c) = 0, rpv_global(0x12f4c64) = 1;
    const int many = r.range(1, 4);
    rpv_global(0x130692c) = ic_p(0x14d00), rpv_global(0x1306930) = (U)r.range(1, 9) << 16;
    brief_ref(r, IC_SELF + 0x50, ic_p(0x15800), 0, 0), *arena<U>(BRIEF_REFS + 0x20) = ic_p(0x1c120), ic_self(0x48) = (U)many, ic_self(0x60) = ic_p(0x15000);
    for (int k = 0; k < many; k++) {
        const U guest = 0x15800 + (U)k * 0x800;
        brief_ref(r, 0x15004 + (U)k * 0x14, ic_p(guest), 0, 1 + (U)k), swift_ref(r, guest + 0x55c, 0x14, r.range(0, 2) ? ic_p(0x14400) : r.range(0, 1) ? ic_p(0x14700) : 0, 1, 6 + (U)k), auc_link(guest + 0x55c, 0x15100 + (U)k * 0x10);
        rpq_table(guest + 0x55c, swift_table(1), {AUV(0, 7003481, AuAny, AuW)}), *arena<float>(guest + 0x1d0) = r.range(0, 2) ? 1 : tarragon_float(r, 2), au_floats(r, guest + 0x1d4, guest + 0x1dc, 9);
    }
    au_floats(r, 0x15880, 0x1588c, 9), swift_ref(r, IC_SELF + 0x1a4, 0x14, r.range(0, 3) ? ic_p(0x14400) : 0, 1, 11);
    for (U slot : {0x84u, 0x98u, 0x1a4u}) auc_link(IC_SELF + slot, 0x15180 + slot), rpq_table(IC_SELF + slot, swift_table(1), {AUV(0, 7003481, AuAny, AuW)});
    *arena<U>(0x14470) = r.range(0, 4) ? 2 : 1, *arena<U>(0x144e4) = r.range(0, 4) ? r.next() & ~0x14u : r.next(), rpq_table(0x14400, swift_table(2), {{0x68, (void *)yarrowby_leads}});
}
// a track pointed at
static U __fastcall yarrowby_track(U piece) { return dev_note(0x5bffe0, piece), dev_next() % 3 ? ic_p(0x14000) : ic_p(0x14040); }
template <U AT> static U __fastcall yarrowby_end(U track) { return dev_note(AT, track), dev_next() % 3 ? ic_p(0x14400) : ic_p(0x14600); }
static void yarrowby_pointed(Rng &r) {
    strewn_args(r, 2), betony_grid(r, 1), rpv_global(0x12f5608) = 0, rpv_global(0x12f561c) = 1;
    U unused[] = {0x15f00};
    brief_ref(r, unused[0], ic_p(0x14100), (U)r.range(0, 2), 9), arena<U>(0x60)[0] = r.range(0, 4) ? ic_p(BRIEF_REFS + 9 * 0x40 + 0x10) : 0, arena<U>(0x60)[1] = ic_p(0x14180), au_floats(r, 0x14180, 0x1418c, 90);
    ic_self(0x10) = r.range(0, 1) ? 3 : (U)r.range(4, 5), ic_self(0x14) = ic_p(0x15200), apt_byte(r, 0x15448, 1), ic_self(0x498) = ic_p(0x14800), *arena<U>(0x14ef4) = ic_p(0x15100), *arena<U>(0x151e8) = r.range(0, 4) ? r.next() : 0;
    ic_self(0x49c) = r.range(0, 9) ? r.next() : 0, ic_self(0x4a0) = r.range(0, 9) ? ic_p(0x14000) : 0, ic_self(0x4e0) = (U)r.range(0, 1), ic_self(0x52c) = r.range(0, 9) ? ic_p(0x14400) : 0, apt_set(IC_SELF + 0x534, (uint8_t)r.range(0, 1)), apt_byte(r, 0x144d4, 1);
    for (U piece = 0; piece < 2; piece++) for (U end = 0; end < 2; end++) swift_ref(r, 0x14400 + piece * 0x200 + (end ? 0x174 : 0x158), 0x14, r.range(0, 2) ? ic_p(0x14a00) : 0, 0, piece * 2 + end);
}
// a camera that hangs
static void yarrowby_hangs(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14600), *arena<float>(0x14600) = tarragon_float(r, 1), rpv_global(0x1341354) = 0, swift_ref(r, IC_SELF + 0x3c, 0x14, r.range(0, 5) ? ic_p(0x14400) : 0);
    rpq_table(IC_SELF - 4, swift_table(0), {AUV(0, 7003482, AuAny, AuW, AuW)}), rpq_table(IC_SELF + 8, swift_table(1), {AUV(0x20, 7003483, AuAny, AuW)}), rpq_table(0x14000, swift_table(2), {AUV(0, 7003484, AuAny, AuW, AuW)});
    ic_self(0x20) = aspen_or_none(r, 0x14000), au_floats(r, IC_SELF + 0x28, IC_SELF + 0x30, 3), apt_byte(r, IC_SELF + 0x211, 1), apt_byte(r, IC_SELF + 0x212, 1), au_floats(r, IC_SELF + 0x21c, IC_SELF + 0x230, 3), au_floats(r, IC_SELF + 0x23c, IC_SELF + 0x260, 90), *arena<float>(IC_SELF + 0x25c) = r.real(-0.3, 1);
    *arena<float>(0x14534) = r.real(-90, 90), apt_byte(r, 0x144fc, 1);
    if (r.range(0, 9) == 0) *arena<float>(IC_SELF + 0x22c) = -*arena<float>(IC_SELF + 0x28);
}
// a car's lines
static float __thiscall yarrowby_part(U piece, U along, float *steep) { return h6_note<0x5c6610>(piece, along), *steep = rpx_float() / 9, dev_next() % 5 ? (float)(dev_next() % 90) / 9 : -0.5f; }
static U __thiscall yarrowby_where(U self, U along, U piece, float *place, U *turn, U *more, U half, U a, U b, U c, U d, U e) { h6_note<0x5da220>(self, along, piece, more != 0, half, a, b, c), h6_note<0x5da221>(d, e); for (U k = 0; k < 3; k++) place[k] = rpx_float(); return betony_rows(turn), BasilMostly::out(0); }
static U *__thiscall yarrowby_colour(U *, U a, U b, U c, U d) { return h6_note<0x402c40>(a, b, c, d), *arena<U>(0x14040) = dev_next(), arena<U>(0x14040); }
static U __thiscall yarrowby_wheel(U self, U which) { return h6_note<0x569dc0>(self, which), *arena<U>(0x68); }
static void yarrowby_lines(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x68) = aspen_or_none(r, 0x14a00), apt_byte(r, 0x14ac0, 4), au_floats(r, 0x14a20, 0x14a2c, 90), rpv_global(0x12f50d4) = 0, rpv_global(0x12f5638) = 0, rpv_global(0x12f5608) = 0;
    rpv_global(0x12f54c0) = r.range(0, 2) ? 3 : (U)r.range(0, 2), rpv_global(0x12f5384) = (r.range(0, 2) ? 1u : 0u) | (r.range(0, 2) ? 0x100u : 0u), *arena<float>(IC_SELF + 0x68) = r.real(-9, 90);
    swift_ref(r, IC_SELF + 0x80, 0x14, ic_p(0x14100), 0, 0), swift_ref(r, IC_SELF + 0xd8, 0x14, ic_p(0x14140), 0, 1), ic_self(0xc0) = ic_p(0x14200), ic_self(0xc4) = (U)r.range(-1, 2), swift_ref(r, 0x14200, 0x14, ic_p(0x14240), 0, 2);
    ic_self(0x11c) = (U)r.range(-1, 3), ic_self(0x18c) = ic_p(0x14300), au_floats(r, 0x14300, 0x14350, 90), ic_self(0x190) = (U)r.range(-1, 5) << 16 | 7, *arena<U>(IC_SELF + 0x194) = (U)r.range(0, 5) | 0x50000, ic_self(0x29c) = ic_p(0x14400), *arena<U>(0x144b0) = aspen_or_none(r, 0x14500), *arena<U>(0x144b4) = aspen_or_none(r, 0x14540);
}
// a show's camera
static U __thiscall yarrowby_looks(U self, U who, U how, float *part, float *to) { h6_note<0xb01420>(self, who, how, ((U *)to)[3]); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return *part = rpx_float(), dev_next(); }
static U __fastcall yarrowby_along(U path, const U *to, U by, float *its) { h6_note<0xb47a30>(path, to[0], to[1], to[2], by, ((U *)its)[0], ((U *)its)[1], ((U *)its)[2]); for (U k = 0; k < 3; k++) its[k] = rpx_float(); return dev_next(); }
static U __thiscall yarrowby_told(U self, const U *place, const U *turn) { h6_note<0xb015e0>(self, place[0], place[1], place[2], turn[12]); for (U k = 0; k < 11; k++) if (k % 4 != 3) dev_note(0xb015e0, turn[k]); return dev_next(); }
static float __thiscall yarrowby_land(U ground, U x, U z, const U *slope) { return h6_note<0x8f6760>(ground, x, z, slope[3]), rpx_float() - 20; }
static void yarrowby_show(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<float>(0x60)[0] = tarragon_float(r, 0.4f), *arena<U>(0x14b7c) = r.next(), rpv_global(0x13ce968) = 0;
    for (U k = 0; k < 3; k++) *(float *)&rpv_global(0x13d29c0 + k * 4) = tarragon_float(r, 9);
    swift_ref(r, IC_SELF + 0x2e4, 0x14, r.range(0, 9) ? ic_p(0x14000) : 0), auc_link(IC_SELF + 0x2e4, 0x14100), rpq_table(IC_SELF + 0x2e4, swift_table(0), {AUV(0, 7003485, AuAny, AuW)}), *arena<float>(IC_SELF + 0x304) = tarragon_float(r, 1.6f);
}
// a figure put
static U __thiscall yarrowby_height(U grid, float *one, float *high) { return h6_note<7003486>(grid), *one = rpx_float(), *high = rpx_float(), dev_next(); }
static U *__thiscall yarrowby_referred(U *to, U object) { return dev_note(0x44ec30, object), to[0] = dev_next(), to[1] = 0, to[4] = (U)(uintptr_t)to, to[5] = object, to[6] = 1, to; }
static void yarrowby_figure(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), rpv_global(0x13ce968) = 0, rpv_global(0x1103b50) = 0, rpq_table(0x14c00, swift_table(0), {{0x3c, (void *)yarrowby_height}}), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7003487, AuAny, AuW, AuW)});
    au_floats(r, IC_SELF + 0xa0, IC_SELF + 0xe0, r.range(0, 5) ? 900 : 14000), swift_ref(r, IC_SELF + 0x48, 0x14, r.range(0, 4) ? ic_p(0x14000) : 0, 0, 0), swift_ref(r, IC_SELF + 0x80, 0x14, r.range(0, 1) ? ic_p(0x14100) : 0, 0, 1), rpq_table(0x14100, swift_table(2), {AUV(0, 7003488, AuAny, AuW, AuW)});
    ic_self(0x150) = r.range(0, 4) == 0, ic_self(0x1a4) = r.range(0, 1) ? ic_p(0x14e00) : 0, au_floats(r, 0x15000, 0x15040, 90);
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
            {0x588260, yarrowby_view, says_two, {AU(585870, AuAt<0x15000>, AuW, AuOutW<16>, AuW), AU(585920, AuAt<0x15040>, AuW, AuOutW<4>, AuW), AU(4d1c30, BasilMostly, AuW, AuW, AuIn<3>), AU(586880, BasilSo, AuW, AuW), AU(586750, BasilSo, AuW, AuW), AU(5859f0, AuFloat, AuW)}, {0x130bbec, 0x130b5c8}, 40000},
            {0x777990, yarrowby_group, says_of, {known, handle, let_go, no_handle, AUC(40a090, AuAt<0x14b00>), AUC(40a010, AuAny), {0x71b370, (void *)yarrowby_square}, {0x8bcc90, (void *)&wall_square}, AUC(4751e0, AuUpTo<0x8000>), AUC(4becf0, AuAny), {0x7e8100, (void *)yarrowby_nearest}, {0x773710, (void *)yarrowby_guest}, {0x7c3080, (void *)yarrowby_by}, AU(7e6950, BasilSo, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUF(7c3370, AuAny, AuW, AuOut<1>, AuW, AuW, AuOut<1>), AU(71ef40, AuMaybe<0x142c0>, AuW, AuB, AuB, AuB, AuB, AuW)}, {0x1311650, 0x130654c, 0x12f4c64, 0x130692c, 0x1306930}, 40000},
            {0x4f7140, yarrowby_pointed, given_two, {known, AUC(40a090, AuAt<0x14b00>), AU(4f0020, AuAny, AuW), AU(4edf70, AuAny, AuW, AuW, AuW), AU(4f6200, AuAny, AuW, AuW), AU(5beb30, AuAny, AuW, AuOut<3>, AuW), AU(5c6e30, AuMaybe<0x14600>, AuW), {0x5bffe0, (void *)yarrowby_track}, {0x5d4fd0, (void *)&yarrowby_end<0x5d4fd0>}, {0x5d5030, (void *)&yarrowby_end<0x5d5030>}, AU(4f4b70, AuAny, AuW, AuW, AuB), AU(59da80, AuAny, AuW, AuW), AU(8bc450, AuAny, AuW, AuW), AU(4f3cf0, AuAny, AuW, AuW), AU(5dfe40, AuAny, AuW), AU(4f5530, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x1311650, 0x12f5608, 0x12f561c}, 40000},
            {0x98ed30, yarrowby_hangs, given, {AU(98e350, AuAny, AuW, AuOut<3>), AUF(98aec0, AuMaybe<0x14700>, AuB, AuX), AU(98e9a0, AuAny, AuW, AuW, AuW), {0xbedd30, (void *)&betony_twist<0xbedd30>}, {0xbfb1c0, (void *)thrown_round}, {0xbedac0, (void *)bright_along}}, {0x1341354}, 40000},
            {0x5725d0, yarrowby_lines, given, {AUC(481560, AuAny), AU(481620, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW), AU(4cc210, AuAny, AuW, AuOutW<16>), AUF(5d2ab0, AuAny, AuW, AuIn<16>, AuW), AU(5dbcd0, BasilMostly, AuW, AuInOut<1>), AU(564420, AuAt<0x14180>, AuW), AU(5d9e80, AuMaybe<0x14800>, AuW, AuW, AuW, AuW, AuW, AuW), {0x5c6610, (void *)yarrowby_part}, {0x5da220, (void *)yarrowby_where}, {0x402c40, (void *)yarrowby_colour}, {0x569dc0, (void *)yarrowby_wheel}}, {0x12f50d4, 0x12f5638, 0x12f5608, 0x12f54c0, 0x12f5384}, 30000},
            {0xb02a00, yarrowby_show, given, {let_go, no_handle, AUC(40a090, AuAt<0x14b00>), {0xb01420, (void *)yarrowby_looks}, {0xc2f650, (void *)&turned_between}, {0xb47a30, (void *)yarrowby_along}, {0x8f6760, (void *)yarrowby_land}, {0xbedac0, (void *)bright_along}, {0xb015e0, (void *)yarrowby_told}, {0x44e540, (void *)&auc_assigned<0x44e540>}}, {0x13ce968, 0x13d29c0, 0x13d29c4, 0x13d29c8}, 40000},
            {0x44fc80, yarrowby_figure, nothing, {all_there, known, BETONY_LAND, AU(44e930, AuMaybe<0x14200>, AuW), AU(86d3a0, AuAt<0x14e00>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(869890, AuAny, AuW, AuW, AuW), AU(869400, AuAny, AuW, AuIn<16>), AU(861050, AuAny, AuW, AuW), AU(44ea10, AuFloat, AuW), AU(b448b0, AuAt<0x15000>, AuW), {0xbfb0b0, (void *)samphire_swung}, {0xbedac0, (void *)bright_along}, AU(424650, AuFirst, AuW, AuW, AuW, AuW), {0x44ec30, (void *)yarrowby_referred}, {0x44e5c0, (void *)&auc_assigned<0x44e5c0>}, AU(40f730, AuAny, AuIn<2>), AU(4251c0, AuAny, AuW, AuIn<3>, AuIn<3>), {0xbeddc0, (void *)&dawn_turned<0xbeddc0>}}, {0x1311650, 0x13ce968, 0x1103b50}, 40000},
        });
    }
#endif
