// A firework show, litter picked up, a window's rows, light on the water, faces sorted, the sky's lights (forever/src/rewrite/repeats_zzzzzzza.cpp).
#if EQUIV_PART == 1
// a firework show gone through
static U __thiscall scabiosa_heard(U self, U *what) { h6_note<0x7b5010>(self, (U)(uintptr_t)what); if (!what) return 0; for (U k = 0; k < (what[0] == 0xf7fc84 ? 10u : 4u); k++) if (k != 7) dev_note(0x7b5010, k == 9 ? what[k] & 0xffffff : what[k]); return what[0] = ic_p(swift_table(3)), dev_next(); }
static U __thiscall scabiosa_people(U *self, U how) { return h6_note<0x7b6180>((U)(uintptr_t)self, how), rpv_global(0x1306cd0) = (U)(uintptr_t)self, dev_next(); }
static U __thiscall scabiosa_placed(U item, float *to) { h6_note<0x989440>(item); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static void scabiosa_show(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = ic_p(0x14000), *arena<float>(0x1400c) = r.real(0, 2), rpv_global(0x1106c54) = aspen_or_none(r, 0x14200), rpv_global(0x1306cd0) = aspen_or_none(r, 0x14280), rpv_global(0x13ce5ec) = 1;
    *arena<U>(0x14170) = r.range(0, 19) ? (U)r.range(0, 9) : 0x10, *arena<U>(0x14174) = r.range(0, 1) ? 0x16 : (U)r.range(0x15, 0x18), *arena<float>(0x14248) = r.real(0, 3000), *arena<float>(0x14254) = r.real(0, 300), *arena<float>(0x1424c) = r.real(0, 1);
    rpq_table(0x14f00, swift_table(3), {AUV(0, 7003897, AuAny, AuW, AuW)});
    rsr_ref(r, IC_SELF + 0x30, r.range(0, 1) ? ic_p(0x14300) : 0, 1, AU_D), apt_byte(r, 0x14395, 1), ic_self(0x20) = (U)r.range(0x15, 0x17);
    ic_self(0x8c) = r.next() | r.next(), apt_byte(r, IC_SELF + 0x90, 1), apt_byte(r, IC_SELF + 0x91, 0), apt_byte(r, IC_SELF + 0x92, 0), apt_byte(r, IC_SELF + 0x14, 1);
    if (r.range(0, 1)) *arena<uint8_t>(IC_SELF + 0x91) = 0;
    if (r.range(0, 1)) *arena<uint8_t>(IC_SELF + 0x92) = 0;
    for (U at : {0x18u, 0x1cu, 0x94u, 0xa4u, 0xb4u}) *(float *)&ic_self(at) = r.real(0, 4);
    *(float *)&ic_self(0xa0) = r.real(0, 1), ic_self(0x98) = ic_p(0x14400), ic_self(0x9c) = (U)r.range(0, 4), ic_self(0xb8) = (U)r.range(0, 1), ic_self(0xa8) = r.range(0, 4) ? ic_p(0x14800) : 0, ic_self(0xac) = aspen_or_none(r, 0x14880);
    for (U k = 0; k < 4; k++) {
        const U at = 0x14400 + k * 0x58;
        *arena<U>(at + 4) = ic_p(0x14900 + k * 0x10), *arena<U>(0x1490c + k * 0x10) = r.range(0, 3) ? 0 : r.next(), *arena<U>(at + 0x20) = ic_p(0x14980 + k * 0x10), *arena<U>(0x1498c + k * 0x10) = (U)r.range(0, 2), *arena<float>(at + 0x30) = r.real(0, 5), *arena<uint8_t>(at + 0x40) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
        for (U i = 0; i < 3; i++) *arena<U>(at + 0x48 + i * 4) = r.range(0, 1) ? ic_p(0x14a00 + (k * 3 + i) * 0x100) : 0;
    }
    for (U k = 0; k < 12; k++) for (U i : {0xb0u, 0xc8u}) *arena<uint8_t>(0x14a00 + k * 0x100 + i) = (uint8_t)(r.range(0, 9) ? 0 : r.range(1, 255));
}
// litter picked up
static U *__fastcall scabiosa_way(U *way) { return dev_note(0x7e50e0, 1), way[0] = dev_next(), way; }
static U __fastcall scabiosa_litter(const U *from, U who, U reach, U how, const U *way, U path) { for (U k = 0; k < 3; k++) dev_note(0x79b9f0, from[k]); for (U v : {who, reach, how, way[0], path}) dev_note(0x79b9f0, v); return dev_next() % 5 ? ic_p(0x14000) : 0; }
static U __thiscall scabiosa_square(U self, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)(dev_next() % 5), *row = (uint8_t)(dev_next() % 5), dev_next(); }
static void scabiosa_cleaner(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 2), rpv_global(0x1306bf8) = 1, rsr_ref(r, IC_SELF + 0x1c0, r.range(0, 3) ? ic_p(0x14000) : 0, 1, AU_D), quick_link(0x1bc, 1), ic_self(0x1c0) = ic_p(AU_D), rpq_table(0x14000, swift_table(3), {AUV(0, 7003898, AuAny, AuW, AuW)}), betony_grid(r, 2);
    ic_self(0x194) = (U)(r.range(0, 9) ? r.range(6, 10) : r.range(0, 12)), ic_self(0x51c) = (U)r.range(0, 3), ic_self(0xb8) = r.range(0, 5) ? (const U[]){0x149, 0x14a, 0x14b, 0x150, 0x14e, 0x158}[r.range(0, 5)] : (U)r.range(0x145, 0x159), *(float *)&ic_self(0xbc) = r.real(0, 12), *(float *)&ic_self(0x118) = r.real(0, 3), ic_self(0x414) = (U)r.range(0, 4), ic_self(0x518) = (U)r.range(-1, 2), ic_self(0x608) = (U)r.range(0, 2), apt_byte(r, IC_SELF + 0x408, 9);
    au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), au_floats(r, 0x14050, 0x1405c, 90), ic_self(0x52c) = (U)r.range(-1, 2);
    if (!r.range(0, 9)) memcpy(arena<void>(0x14050), &ic_self(0x80), 12);
    *arena<U>(0x15f64) = (U)r.range(3, 5), *arena<U>(0x15f68) = (U)r.range(3, 5), *arena<U>(0x15f6c) = ic_p(0x16000);
    for (U k = 0; k < 25; k++) *arena<U>(0x16000 + k * 0x18) = r.range(0, 3) ? ic_self(0x52c) : (U)r.range(-1, 2);
}
// a window's rows
static U **__thiscall scabiosa_named(U **to, U **name, U window, U own) { nb_note(0x6a39d0, *name), h6_note<0x6a39d0>(window, own), *to = (U *)(uintptr_t)wordy_any(); return to; }
static U scabiosa_window() { return ic_p(0x17000 + dev_next() % 4 * 0x200); }
static U __thiscall scabiosa_choice(U self, U a, U **name, U thing, U b) { return h6_note<0x837060>(self, a, thing, b), nb_note(0x837060, *name), scabiosa_window(); }
static U __thiscall scabiosa_kind(U self, U a, U **name, U kind, U hears, U heard) { return h6_note<0xa86820>(self, a, kind, hears, heard), nb_note(0xa86820, *name), scabiosa_window(); }
static U __thiscall scabiosa_base(U self, U scope, U **title, U look) { return h6_note<0x63b780>(self, scope, look), nb_note(0x63b780, *title), dev_next(); }
static U __thiscall scabiosa_looks(U *self, U how) { return h6_note<0x659770>((U)(uintptr_t)self, how), self[11] = dev_next(), rpv_global(0x12f8084) = (U)(uintptr_t)self, dev_next(); }
static void scabiosa_choices(Rng &r) {
    strewn_args(r, 5), nt_handles(), rpv_global(0x1310f90) = 1, rpv_global(0x12f8084) = aspen_or_none(r, 0x14e80), rpv_global(0x13cdfd4) = ic_p(0x14f00), *arena<U>(0x14f08) = r.range(0, 3) ? ic_p(0x14f20) : 0, strcpy(arena<char>(0x14f20), "Choices");
    U *const a = arena<U>(0x60);
    a[0] = r.range(0, 1) ? ic_p(0x14f40) : 0, a[1] = r.range(0, 1) ? ic_p(0x14f60) : 0, *arena<U>(0x14f60) = wordy_any(), a[2] = ic_p(0x14e00), a[3] = ic_p(0x14dc0), a[4] = ic_p(0x14dd0), *arena<U>(0x14dc0) = ic_p(0x14000), *arena<U>(0x14dd0) = ic_p(0x14de0), *arena<U>(0x14dd4) = (U)r.range(-1, 4);
    rpq_table(0x14e0c, swift_table(0), {AUV(0, 7003899, AuAny, AuW, AuW)}), au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 90);
    for (U k = 0; k < 4; k++) *arena<U>(0x14de0 + k * 4) = (U)r.range(2, 5), au_floats(r, 0x1707c + k * 0x200, 0x1708c + k * 0x200, 90);
    const U rows = (U)r.range(0, 4);
    static const U BLOCKS[] = {AU_A, AU_B, AU_C, AU_D};
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 0x10) = k < rows ? ic_p(0x14010 + k * 0x10) : 0, *arena<U>(0x14008 + k * 0x10) = ic_p(0x14100 + k * 0x40), rsr_ref(r, 0x14104 + k * 0x40, r.range(0, 4) ? ic_p(0x14400 + k * 0x200) : 0, 1, BLOCKS[k]), *arena<U>(0x144bc + k * 0x200) = wordy_any();
    *arena<U>(0x14040) = 0;
}
// light on the water
template <U AT, U... MANY> static U __thiscall scabiosa_paint(U, const U *a0, const U *a1, const U *a2, const U *a3, const U *a4, U, U, U, U, U, U, U, U, U, U, U) {
    const U *const all[] = {a0, a1, a2, a3, a4}, many[] = {MANY...};
    for (U k = 0; k < sizeof...(MANY); k++) for (U i = 0; i < many[k]; i++) dev_note(AT, all[k][i]);
    return dev_next();
}
template <U AT> static U __thiscall scabiosa_matrix(U self, U which) { return h6_note<AT>(self, which), ic_p(0x14100 + which * 0x40); }
static void scabiosa_matrices(Rng &r) { for (U k = 0; k < 4; k++) { au_floats(r, 0x14100 + k * 0x40, 0x14140 + k * 0x40, 9); if (!r.range(0, 3)) *arena<U>(0x14108 + k * 0x40) = *arena<U>(0x14128 + k * 0x40) = 0; } }
static void __thiscall scabiosa_view(U self, float *to) { h6_note<0xcd78a0>(self); const bool none = dev_next() % 4 == 0; for (U k = 0; k < 16; k++) to[k] = none && (k == 2 || k == 10) ? 0 : rpx_float(); }
static void scabiosa_water(Rng &r) {
    strewn_args(r, 1), rpv_global(0x13d0db8) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {AUV(0xa4, 7003900, AuAny, AuW, AuW, AuW), AUV(0xac, 7003901, AuAny, AuW, AuW, AuW), AUV(0xb0, 7003902, AuAny, AuW, AuW, AuW), {0xb4, (void *)&scabiosa_matrix<7003903>}}), scabiosa_matrices(r);
    *arena<U>(0x64) = (U)r.range(0, 14), *arena<U>(0x68) = r.range(0, 1) ? ic_p(0x14400) : 0, *arena<U>(0x60) = *arena<U>(0x68) || r.range(0, 1) ? ic_p(0x14500) : 0, rpv_global(0x1103c58) = ic_p(0x15000), rpv_global(0x1103b6c) = ic_p(0x15400), rpv_global(0x133a278) = r.next(), rpv_global(0x133b42c) = (U)r.range(0, 1), rpv_global(0x10f0c88) = r.next(), rpv_global(0x1400304) = r.next();
    for (U at : {0x10f0c84u, 0x14002f0u, 0x14002f4u, 0x1400268u, 0x1400278u}) *(float *)(uintptr_t)at = r.real(0.1f, 2.5f);
    *arena<U>(0x14404) = ic_p(0x14480), *arena<U>(0x14408) = (U)r.range(0, 11), au_floats(r, 0x14420, 0x14460, 9), au_floats(r, 0x155ac, 0x155b8, 2);
}
// faces sorted
static U *__thiscall scabiosa_sun(U self, float *to) { h6_note<0x4261f0>(self); for (U k = 0; k < 3; k++) to[k] = rpx_float() / 140; return (U *)to; }
static U __thiscall scabiosa_fogged(U self, const U *to, const U *what) { h6_note<0x9fbd30>(self); for (U k = 0; k < 4; k++) dev_note(0x9fbd30, to[k]), dev_note(0x9fbd30, what[k]); for (U k = 0; k < 4; k++) *arena<float>(0x14200 + k * 4) = (float)(dev_next() % 1400) / 1000; return ic_p(0x14200); }
static U __thiscall scabiosa_setting(U self, U **name) { h6_note<0xbdf1a0>(self), re_note_bytes(0xbdf1a0, *name); return ic_p(0x14800 + dev_next() % 3 * 0x20); }
static U __fastcall scabiosa_faces(U *self) { dev_note(0x9722b0, (U)(uintptr_t)self); for (U k = 0; k < 24; k++) dev_note(0x9722b0, *arena<U>(0x14900 + k * 4)); return dev_next(); }
static void scabiosa_sorted(Rng &r) {
    strewn_args(r, 1), *arena<float>(0x60) = r.real(0, 1.2f), rpv_global(0x13d0db8) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {{0xb4, (void *)&scabiosa_matrix<7003904>}}), scabiosa_matrices(r), rpv_global(0x1103b6c) = ic_p(0x15000), rpv_global(0x13d0e04) = r.next(), betony_grid(r, 0);
    for (U k = 0; k < 8; k++) *arena<float>(0x15130 + k * 4) = tarragon_float(r, 1.1f);
    ic_self(0) = ic_p(0x15400), ic_self(4) = (U)r.range(0, 4), ic_self(8) = (U)r.range(0, (int)ic_self(4)), ic_self(0x94) = (U)r.range(-1, 4), ic_self(0x90) = r.range(0, 2) || (int)ic_self(0x94) >= (int)ic_self(4) ? ic_p(0x14a00) : 0;
    for (U k = 0; k < 3; k++) *arena<U>(0x14800 + k * 0x20) = ic_p(0x14880 + k * 0x20), *arena<U>(0x14894 + k * 0x20) = ic_p(0x14900), *arena<uint8_t>(0x14808 + k * 0x20) = (uint8_t)(r.range(0, 9) ? r.range(0, 9) : 13), *arena<uint8_t>(0x14809 + k * 0x20) = (uint8_t)(r.range(0, 9) ? 0 : r.range(2, 0x7f)), *arena<uint16_t>(0x1480a + k * 0x20) = (uint16_t)(k * 8 + r.range(0, 3));
}
// the sky's lights
static U __thiscall scabiosa_area(U self, U *to) { return h6_note<7003905>(self), to[0] = dev_next() % 50, to[1] = dev_next() % 50, to[2] = dev_next() % 2000, to[3] = dev_next() % 2000, dev_next(); }
static void scabiosa_sky(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(0x14400) : 0, apt_byte(r, 0x64, 1), rpv_global(0x13d0db8) = ic_p(0x14000), rpv_global(0x1103b6c) = ic_p(0x14500 - 0x110), au_floats(r, 0x14410, 0x14440, 2), au_floats(r, 0x14510, 0x14540, 2), *arena<float>(0x14470) = tarragon_float(r, 1), *arena<float>(0x14570) = tarragon_float(r, 1), *arena<U>(0x14b54) = ic_p(0x14c00), au_floats(r, 0x14c0c, 0x14c1c, 9);
    rpq_table(0x14000, swift_table(0), {AUV(0xa4, 7003906, AuAny, AuW, AuW, AuW), AUV(0xac, 7003907, AuAny, AuW, AuW, AuW), AUV(0xb8, 7003908, AuAny, AuW, AuW, AuW), AUV(0x44, 7003909, AuAny, AuW, AuW), {0xc0, (void *)scabiosa_area}});
    rpq_table(0x15000, swift_table(1), {AUV(0, 7003910, AuAny, AuW, AuW), AUV(8, 7003911, AuMaybe<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 7003912, AuAny, AuW)}), rpq_table(0x15080, swift_table(2), {AUV(4, 7003913, AuAny, AuW)}), *arena<uint16_t>(0x15004) = (uint16_t)r.range(1, 2), *arena<uint16_t>(0x15084) = (uint16_t)r.range(1, 2);
    for (U k = 0x14002c0; k < 0x14002cc; k += 4) *(float *)(uintptr_t)k = r.real(-90, 90);
    *(float *)(uintptr_t)0x14002ec = r.real(1, 900), rpv_global(0x1400304) = r.next() & (r.range(0, 1) ? 0xffffffu : ~0u), rpv_global(0x1106dc0) = (U)r.range(0, 1) * 0x3700 | 5, rpv_global(0x10edb48) = (U)r.range(0, 3), rpv_global(0x1341868) = (U)r.range(0, 8), rpv_global(0x13004b0) = r.next(), rpv_global(0x13d0e34) = r.next(), ic_self(0x404) = (U)r.range(0, 8);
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
            {0x993fa0, scabiosa_show, given, {all_there, known, AUC(440fd0, AuAt<0x14100>), AUC(444090, AuAt<0x14200>), AU(4767d0, AuAny, AuW, AuW), AU(98d6f0, AuAny, AuW), AU(9891e0, AuAny, AuW), AU(993a50, AuAny, AuW, AuW), AU(988910, AuAny, AuW), AU(adf440, AuAny, AuW, AuW), {0x7b6180, (void *)scabiosa_people}, {0x7b5010, (void *)scabiosa_heard}, AU(475ba0, AuAny, AuW), AU(53b400, AuAny, AuW, AuW, AuW), {0x989440, (void *)scabiosa_placed}, AU(4756a0, AuFloat, AuW), AU(53dcc0, AuAny, AuW, AuW), AUC(5435a0, AuAt<0x14f80>), AU(53b3d0, AuUpTo<4>, AuW)}, {0x1106c54, 0x1306cd0, 0x13ce5ec}, 150000},
            {0x73da00, scabiosa_cleaner, given, {all_there, known, handle, let_go, no_handle, chance, BETONY_LAND, {0x7e50e0, (void *)scabiosa_way}, {0x7e5100, (void *)&re_struct_gone<0x7e5100>}, {0x79b9f0, (void *)scabiosa_litter}, {0x8bcc90, (void *)scabiosa_square}, AUC(491140, AuAt<0x15f00>), AU(7e5190, AuAny, AuW, AuIn<1>), AU(73c310, AuAny, AuW), AU(7c4970, AuUpTo<4>, AuW, AuW), AU(7c2f40, AuNo, AuW, AuIn<3>, AuIn<3>, AuW), AU(7cd220, AuAny, AuW, AuW, AuW)}, {0x1306bf8, 0x1311650}, 150000},
            {0xa9cca0, scabiosa_choices, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); }, wordy_texts(with(joins, {all_there, {0x41c740, (void *)rpr_own_name}, {0x659770, (void *)scabiosa_looks}, {0x63b780, (void *)scabiosa_base}, AU(981700, AuYes, AuW), {0x6a39d0, (void *)scabiosa_named}, {0x837060, (void *)scabiosa_choice}, AU(8362d0, AuAny, AuW, AuW), AU(a85490, AuAny, AuW), {0xa86820, (void *)scabiosa_kind}, AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(6afaf0, AuAny, AuW, AuIn<4>)})), {0x1310f90, 0x12f8084, 0x13cdfd4}, 60000},
            {0x9592d0, scabiosa_water, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U))fn)(a[1], a[2], a[0]), 0u; }, {known, AUC(40a090, AuAt<0x14b00>), AU(4377e0, AuAny, AuW, AuH, AuIn<16>), AUC(436770, AuAt<0x14c00>), AU(940fb0, AuAny, AuW, AuW), AU(bfc470, AuAny, AuW), {0x958ec0, (void *)&scabiosa_paint<0x958ec0, 1, 1, 1, 1, 4>}, {0x959020, (void *)&scabiosa_paint<0x959020, 1, 1, 1>}, {0x959160, (void *)&scabiosa_paint<0x959160, 1, 1, 4, 4, 1>}, {0xcd78a0, (void *)scabiosa_view}, AU(cd75c0, AuAny, AuW), AU(958a00, AuAny, AuW, AuW), AU(958b40, AuAny, AuW)}, {0x13d0db8, 0x1103c58, 0x1103b6c, 0x133a278, 0x133b42c, 0x10f0c84, 0x10f0c88, 0x1400304, 0x14002f0, 0x14002f4, 0x1400268, 0x1400278}, 60000},
            {0x9723e0, scabiosa_sorted, given, wordy_texts({all_there, known, BETONY_LAND, AUC(425920, AuAt<0x15700>), AU(9fbf10, AuAny, AuW), {0x4261f0, (void *)scabiosa_sun}, {0x9fbd30, (void *)scabiosa_fogged}, AU(8bdf80, AuAt<0x14140>, AuW, AuX), AU(971000, AuAny, AuW, AuW), {0xbdf1a0, (void *)scabiosa_setting}, {0x9722b0, (void *)scabiosa_faces}}), {0x13d0db8, 0x1103b6c, 0x13d0e04, 0x1311650}, 60000},
            {0x9e79e0, scabiosa_sky, given_two, {known, AUC(40a090, AuAt<0x14b00>), AU(cd75c0, AuAny, AuW), AU(9e66b0, AuAny, AuW, AuIn<16>, AuW, AuW, AuW), AU(9e6d60, AuAny, AuW, AuIn<16>, AuW, AuW, AuW), {0xbec340, (void *)alkanet_corners}, {0xbe8fe0, (void *)alkanet_shape}, AUC(425920, AuAt<0x15700>), AU(9fba50, AuAny, AuW, AuIn<4>), AUC(cec500, AuAt<0x15780>), AU(cec560, AuAny, AuW, AuW, AuW, AuW), AU(cf0c00, AuAny, AuW, AuIn<16>, AuW, AuW, AuW, AuW), AU(9fcaf0, AuAny, AuW)}, {0x13d0db8, 0x1103b6c, 0x14002c0, 0x14002c4, 0x14002c8, 0x14002ec, 0x1400304, 0x1106dc0, 0x10edb48, 0x1341868, 0x13004b0, 0x13d0e34}, 60000},
        });
    }
#endif
