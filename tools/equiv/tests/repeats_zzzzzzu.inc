// Land dealt in, guests made, shadows drawn, a shape cut, the land's shadow, heights changed, a row drawn out (forever/src/rewrite/repeats_zzzzzzu.cpp).
#if EQUIV_PART == 1
static void *__cdecl peony_alloc(U size) {   // the small things one after the other, all large ones in one place
    dev_note(0xbcdfc0, size);
    U &next = *arena<U>(0x2c);
    if (size > 0x400 || next + size > 0x1a000) return arena<void>(0x1a000);
    void *const p = arena<void>(next);
    return next += (size + 15) & ~15u, p;
}
// land dealt in
static U __thiscall peony_pointed(U grid, const U *from, const U *way, U *, U *, uint8_t *x, uint8_t *z, uint8_t *, U last) {
    dev_note(0x8c5360, grid), dev_note(0x8c5360, last);
    for (U k = 0; k < 4; k++) dev_note(0x8c5361, from[k]), dev_note(0x8c5362, way[k]);
    return *x = (uint8_t)(dev_next() % 7), *z = (uint8_t)(dev_next() % 7), dev_next() % 9 ? 1 : dev_next() << 8;
}
static U __thiscall peony_area(U self, U x, U z, int *left, int *top, int *right, int *bottom) {
    return h6_note<0x702110>(self, x, z), *left = (int)(dev_next() % 3), *top = (int)(dev_next() % 3), *right = *left + (int)(dev_next() % 4) - 1, *bottom = *top + (int)(dev_next() % 4) - 1, dev_next();
}
static void peony_deals(Rng &r) {
    strewn_args(r, 0), arena<U>(0x60)[0] = ic_p(0x14000), au_floats(r, 0x14000, 0x14008, 900), rpv_global(0x13429a8) = aspen_or_none(r, 0x14800), *arena<U>(0x14848) = r.range(0, 1) ? ic_p(0x14f00) : 0, rpv_global(0x12f83f0) = ic_p(0x14c00), au_floats(r, 0x14c7c, 0x14c8c, 900);
    *arena<U>(AU_A + 0x54) = ic_p(0x10100), apt_byte(r, AU_A + 0x2c, 1), *arena<uint8_t>(0x10104) = (uint8_t)r.range(5, 8), *arena<U>(0x10124) = ic_p(0x15400), ic_self(0x124) = (U)r.range(0, 12), rpv_global(0x1305dd8) = aspen_or_none(r, 0x14200), rpv_global(0x12f468c) = aspen_or_none(r, 0x14d00);
    for (U k = 0; k < 4; k++) *arena<U>(0x1426c + k * 4) = (U)r.range(-3, 9);
    for (U k = 0; k < 80; k++) *arena<uint8_t>(0x15412 + k * 0x18) = (uint8_t)(r.range(0, 7) | (r.range(0, 2) ? 0 : 0x20) | (r.next() & 0xd8));
}
// guests made
static U __fastcall peony_where(U *how) { return dev_note(0x758b50, how[0]), how[0] = dev_next() % 2 ? dev_next() : 0, dev_next() % 9 ? dev_next() | 1 : 0; }
static U __thiscall peony_chances(U room, U a, U b, U c) { return h6_note<0x771670>(room, a, b, c), rpv_global(0x1306568) = ic_p(0x14000), room; }
static U __fastcall peony_guest(uint8_t age, uint8_t look, U where, U how) { return h6_note<0x76d240>((U)age, (U)look, where, how), ic_p(0x15000 + (dev_next() % 6) * 0x100); }
static U __fastcall peony_dressed(uint8_t as) { return dev_note(0x772b90, as), dev_next(); }
static U __fastcall peony_mixed(uint8_t one, uint8_t other) { return dev_note(0x772bb0, one), dev_note(0x772bb0, other), dev_next(); }
template <U AT> static U __thiscall peony_member(U group, U who) { return h6_note<AT>(group, who), dev_note(AT, who ? *(uint8_t *)(uintptr_t)(who + 0xc0) : 0), dev_next(); }
static void peony_guests(Rng &r) {
    strewn_args(r, 0), nt_handles(), *arena<U>(0x2c) = 0x16000, arena<U>(0x60)[0] = (U)(r.range(0, 5) ? r.range(0, 7) : r.range(-2, 13)), rpv_global(0x1306568) = aspen_or_none(r, 0x14000), rpv_global(0x13064a4) = r.next(), rpv_global(0x1103a68) = (U)r.range(0, 1);
    apt_byte(r, 0x14194, 1), clover_ring(0x14780, 0x14870), *arena<U>(0x1482c) = r.next(), *arena<U>(0x14848) = r.range(0, 1) ? r.next() | 1 : 0, rpq_table(0x14800, swift_table(1), {AUV(0, 7003701, AuAny, AuW, AuW)}), rpq_table(0x14868, swift_table(2), {AUV(0, 7003702, AuAny, AuW)});
}
// shadows drawn
static U __thiscall peony_opened(U self, U from, U many, U how) { return h6_note<7003703>(self, from, many, how), many > 0x100 || dev_next() % 9 == 0 ? 0 : ic_p(self == ic_p(0x14400) ? 0x16000 : 0x19000); }
static void peony_shadows(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x14300), rpv_global(0x1340ba0) = r.range(0, 1) ? 0x100 : 0, ic_self(0x4c) = ic_p(0x14600), ic_self(0x50) = (U)r.range(-1, 3), *arena<U>(0x14284) = r.next();
    rpq_table(0x14300, swift_table(0), {AUV(0x44, 7003704, AuAny, AuW, AuW), AUV(0xac, 7003705, AuAny, AuW, AuW, AuW)});
    for (U at : {0x14400u, 0x14480u}) rpq_table(at, swift_table(at == 0x14400 ? 1 : 2), {AUV(0, 7003706, AuAny, AuW, AuW), {8, (void *)peony_opened}, AUV(0xc, 7003707, AuAny, AuW)}), *arena<uint16_t>(at + 4) = (uint16_t)r.range(1, 5);
    rpq_table(0x14500, swift_table(3), {AUV(4, 7003708, AuAny, AuW)}), *arena<uint16_t>(0x14504) = (uint16_t)r.range(1, 3);
    for (U k = 0; k < 4; k++) {   // shapes
        const U at = 0x15400 + k * 0x40;
        const bool is_large = r.range(0, 5) == 0;
        *arena<int>(at + 0x18) = is_large ? r.range(0x7000, 0x10000) : r.range(1, 4), *arena<int>(at + 0x1c) = r.range(0, 5) ? r.range(0, 6) : 0x10000 - r.range(0, 8), *arena<U>(at + 0x20) = ic_p(0x15600), *arena<U>(at + 0x24) = ic_p(0x15800);
        if (*arena<int>(at + 0x1c) > 6 && !is_large && r.range(0, 1)) *arena<int>(at + 0x1c) = 3;
    }
    au_floats(r, 0x15600, 0x15690, 20);
    for (U k = 0; k < 3; k++) {
        const U lot = 0x14600 + k * 0x58, many = (U)r.range(0, 4);
        int corners = 0, indices = 0;
        *arena<U>(lot) = (U)r.range(-1, 5), *arena<U>(lot + 0x34) = ic_p(0x14800 + k * 0x140), *arena<U>(lot + 0x38) = many;
        for (U i = 0; i < many; i++) {
            const U one = 0x14800 + k * 0x140 + i * 0x50, shape = 0x15400 + (U)r.range(0, 3) * 0x40;
            au_floats(r, one, one + 0x40, 9), *arena<float>(one + 0x40) = r.range(0, 2) ? r.real(0, 1) : (float)r.range(-1, 2), *arena<U>(one + 0x44) = r.range(0, 5) ? (U)r.range(0, 255) : r.next(), *arena<U>(one + 0x48) = ic_p(shape);
            corners += *arena<int>(shape + 0x18), indices += *arena<int>(shape + 0x1c);
        }
        const bool is_split = r.range(0, 2) == 0 || corners > 0x10000 || indices > 0x10000;
        *arena<int>(lot + 0x40) = is_split && r.range(0, 1) ? 0x10001 : corners, *arena<int>(lot + 0x44) = is_split ? 0x10000 + r.range(0, 2) : indices;
    }
}
// a shape cut
template <U AT, U THERE> static U __thiscall peony_longer(U *list, U room) { return h6_note<AT>((U)(uintptr_t)list, room), list[0] = ic_p(THERE), list[1] = list[2] + 1 + dev_next() % 3, dev_next(); }
template <U AT> static U __thiscall peony_between(U self, U one, U other, U many) { return h6_note<AT>(self, one & 0xffff, other & 0xffff, many), dev_next() % 9 ? dev_next() : dev_next() | 0xffff; }
template <U AT> static U __thiscall peony_level(U self, U one, U other, U third) { return h6_note<AT>(self, one & 0xffff, other & 0xffff, third & 0xffff), dev_next(); }
static U __thiscall peony_corner(U self, U one, U many) { return h6_note<0xce3160>(self, one & 0xffff, many), dev_next(); }
static void peony_cut(Rng &r) {
    strewn_args(r, 2), *arena<U>(0x2c) = 0x16000, arena<U>(0x60)[0] = ic_p(0x14000), *arena<float>(0x64) = (float)r.range(-1, 1), *arena<U>(0x14020) = (U)r.range(0, 9), *arena<U>(0x14024) = *arena<U>(0x14020) ? (U)r.range(0, 12) : 0, *arena<U>(0x14028) = ic_p(0x14100), *arena<U>(0x1402c) = ic_p(0x14400);
    for (U k = 0; k < 9; k++) *arena<float>(0x14104 + k * 0x10) = *arena<float>(0x64) + (float)r.range(-1, 1) * (r.range(0, 5) ? 1.0f : 0.00012f) + (r.range(0, 5) ? 0 : 0.00005f);
    for (U k = 0; k < 36; k++) *arena<uint16_t>(0x14400 + k * 2) = (uint16_t)(*arena<U>(0x14020) ? r.range(0, (int)*arena<U>(0x14020) - 1) : 0);
}
// the land's shadow
extern "C" __attribute__((used)) U __stdcall peony_order_of(U deep, U wide) { return dev_note(0x8be480, deep), dev_note(0x8be480, wide), ic_p(0x14400 + (dev_next() % 4) * 0x40); }
extern "C" __attribute__((naked)) void peony_order() { __asm__("pushl 4(%esp)\n\tpushl %eax\n\tcalll _peony_order_of@8\n\tret $4"); }
static U *__thiscall peony_thing(U *to, const char *name, U where, U how) { return ra_letters(0x403f30, name), dev_note(0x403f30, where), dev_note(0x403f30, how), to[2] = dev_next(), to; }
static void peony_shadow(Rng &r) {
    strewn_args(r, 5), *arena<U>(0x2c) = 0x16000, arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(1, 70), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(1, 70);
    rpv_global(0x1311618) = (U)r.range(1, 6), rpv_global(0x1311620) = (U)r.range(1, 6), rpv_global(0x1106dc0) = r.range(0, 1) ? 0x100 : 0, apt_byte(r, 0x70, 1), apt_set(IC_SELF + 4, (uint8_t)r.range(1, 6)), apt_set(IC_SELF + 5, (uint8_t)r.range(1, 6));
    for (U k = 0; k < 4; k++) rpq_table(0x14400 + k * 0x40, swift_table(1), {AUV(0, 7003709, AuAny, AuW, AuW)}), *arena<uint16_t>(0x14404 + k * 0x40) = (uint16_t)r.range(1, 4);
    rpq_table(0x14600, swift_table(1), {AUV(0, 7003709, AuAny, AuW, AuW)}), *arena<uint16_t>(0x14604) = (uint16_t)r.range(1, 30);
}
// heights changed
static void peony_heights(Rng &r) {
    strewn_args(r, 0), burdock_land(r, 0x14000), rpq_table(0x14000, swift_table(0), {AUV(0xc, 7003710, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}), apt_set(0x14004, (uint8_t)r.range(5, 9)), apt_set(0x14005, (uint8_t)r.range(5, 9)), *arena<U>(0x14024) = ic_p(0x14100), rpv_global(0x10f0ab4) = ic_p(0x14a00), clover_ring(0x14a00, 0x14a10);
    const int left = r.range(0, 4), top = r.range(0, 4);
    ic_self(4) = (U)left, ic_self(8) = (U)(left + (r.range(0, 9) ? r.range(0, 4 - left) : -1)), ic_self(0xc) = (U)top, ic_self(0x10) = (U)(top + (r.range(0, 9) ? r.range(0, 4 - top) : -1)), ic_self(0x14) = ic_p(0x15e00);
    for (U k = 0; k < 81; k++) *arena<U>(0x14114 + k * 0x18) = r.range(0, 2) ? 0 : ic_p(0x15000 + k * 0x20), au_floats(r, 0x14100 + k * 0x18, 0x14110 + k * 0x18, 9), au_floats(r, 0x15000 + k * 0x20, 0x15010 + k * 0x20, 9);
    const int dense = r.range(0, 4);
    for (U k = 0; k < 25; k++) {
        const U at = 0x15e00 + k * 6;
        *arena<int16_t>(at) = (int16_t)r.range(-9, 9), *arena<int16_t>(at + 2) = (int16_t)(r.range(0, 4) < dense ? r.range(-9, 9) : 0x7fff);
        if (r.range(0, 1)) *arena<int16_t>(at) = *arena<int16_t>(at + 2), *arena<uint8_t>(at + 5) = *arena<uint8_t>(at + 4);
    }
    for (U k = 0; k < 4; k++) *(float *)&rpv_global(0x10f0af4 + k * 4) = tarragon_float(r, 2);
}
// a row drawn out
static U __thiscall peony_square(U window, U at, uint8_t *x, uint8_t *z, uint8_t *, const U *met) { return h6_note<0xbaa5e0>(window, at, met[3]), *x = (uint8_t)(dev_next() % 10), *z = (uint8_t)(dev_next() % 10), dev_next() % 12 ? 1 : dev_next() << 8; }
static void peony_row(Rng &r) {
    strewn_args(r, 1), apt_byte(r, IC_SELF + 0x28, 9), ic_self(0x10) = r.range(0, 9) ? ic_p(0x14700) : 0, ic_self(0x18) = (U)r.range(0, 4), ic_self(0x1c) = (U)r.range(-1, 9), ic_self(0x20) = (U)r.range(-1, 9), ic_self(0x24) = (U)r.range(0, 2);
    *arena<U>(0x14564) = (U)r.range(6, 9), *arena<U>(0x14568) = (U)r.range(6, 9), *arena<U>(0x1456c) = ic_p(0x14800), rpq_table(0x14700, swift_table(1), {AUV(0xf8, 7003711, AuAny, AuW)});
    const int often = r.range(2, 20);
    for (U k = 0; k < 90; k++) *arena<U>(0x14800 + k * 0x18) = (U)(r.range(0, often) ? -1 : r.range(-3, 3));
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
            {0x702400, peony_deals, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {known, AUC(a63450, AuAt<0x14800>), AU(cd79c0, AuAny, AuW, AuW, AuW, AuOutW<3>, AuOutW<3>), AUC(40a090, AuAt<AU_A>), {0x8c5360, (void *)peony_pointed}, {0x702110, (void *)peony_area}, AUC(6c1da0, AuAt<0x14200>), AU(6bce00, BasilMostly, AuW, AuW, AuW, AuW, AuW), AUC(7048e0, AuAt<0x14f80>), AU(7036e0, AuAny, AuW, AuW, AuW, AuW, AuW), AUC(494470, AuAt<0x14d00>), AU(4944d0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(6c33c0, AuAny, AuW), AU(6bdf10, AuAny, AuW)}, {0x13429a8, 0x12f83f0, 0x1305dd8, 0x12f468c}, 60000},
            {0x781da0, peony_guests, [](void *fn) { return ((U(__fastcall *)(U))fn)(arena<U>(0x60)[0]); }, {{0xbcdfc0, (void *)peony_alloc}, known, chance, any, handle, let_go, {0x758b50, (void *)peony_where}, {0x771670, (void *)peony_chances}, AU(742280, AuMaybe<0x14100>, AuW), AUC(40ee10, AuAt<0x14180>), AU(7714d0, AuUpTo<11>, AuW), AU(77e690, AuAt<0x14800>, AuW, AuW, AuW, AuW), AU(771530, BasilSo, AuW, AuW), {0x76d240, (void *)peony_guest}, {0x77f960, (void *)&peony_member<0x77f960>}, {0x777180, (void *)&peony_member<0x777180>}, {0x772b90, (void *)peony_dressed}, {0x772bb0, (void *)peony_mixed}, AU(7453a0, BasilSo, AuW, AuW, AuW), AU(776da0, AuAny, AuW), AU(77dd90, AuAny, AuW), AU(773ad0, AuAny, AuW)}, {0x1306568, 0x13064a4, 0x1103a68}, 60000},
            {0x97bce0, peony_shadows, nothing, {AU(cc1c60, AuAny, AuW), {0x499160, (void *)tarn_begun}, AU(cd6480, AuAny, AuW), AUC(425920, AuAt<0x14200>), AU(9f8b40, AuAny, AuW, AuW, AuW), AUF(bec340, AuAt<0x14400>, AuW, AuW, AuW), AUF(bffb60, AuAt<0x14480>, AuW, AuW), AUF(be8fe0, AuAt<0x14500>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x1340ba0}, 60000},
            {0xce36a0, peony_cut, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {{0xbcdfd0, (void *)peony_alloc}, {0x46f560, (void *)&peony_longer<0x46f560, 0x17000>}, {0xce2ef0, (void *)&peony_longer<0xce2ef0, 0x17800>}, {0xce32b0, (void *)&peony_level<0xce32b0>}, {0xce3450, (void *)&peony_between<0xce3450>}, {0xce3160, (void *)peony_corner}}, {}, 60000},
            {0x8c7030, peony_shadow, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], arena<U>(0x70)[0]); }, {{0xbcdfd0, (void *)peony_alloc}, AU(8c5250, AuAny, AuW, AuW, AuW, AuW, AuW), AU(8bfb10, AuAny, AuW), {0x403f30, (void *)peony_thing}, found_gone, {0x8be480, (void *)peony_order}, AUF(bec340, AuAt<0x14600>, AuW, AuW, AuW), AUF(be8fe0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUC(bd1880, AuAny)}, {0x1311618, 0x1311620, 0x1106dc0}, 4000},
            {0x8e44a0, peony_heights, nothing, {known, AUC(40a090, AuAt<AU_A>), AU(8e4220, AuAny, AuW, AuW, AuW), AUF(8fb270, AuAny, AuB, AuB, AuW, AuW)}, {0x10f0ab4, 0x10f0af4, 0x10f0af8, 0x10f0afc, 0x10f0b00}, 40000},
            {0xbaa9f0, peony_row, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AU(bad4d0, BasilMostly, AuW), AUC(491140, AuAt<0x14500>), {0xbaa5e0, (void *)peony_square}, AU(bb0d30, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUC(436100, AuAt<0x14600>), AU(6c2e80, AuAny, AuW, AuW)}, {}, 100000},
        });
    }
#endif
