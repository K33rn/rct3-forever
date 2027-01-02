// A film's picture, thunder, a sheet of springs, a thing put, times shown, a land made larger, people in order, how water is drawn (forever/src/rewrite/repeats_zzzzzzzj.cpp).
#if EQUIV_PART == 1
static void *__cdecl pignut_room(U size) { return dev_note(0xbcdfc0, size), nk_full(size); }   // (always some)
// a film
static U __thiscall pignut_bits(U self, U *bits, U a, U b, U how) { return h6_note<7004040>(self, a, b, how), bits[0] = 0x40 + dev_next() % 2 * 0x10, bits[1] = *arena<uint8_t>(IC_SELF + 0x16c) || dev_next() % 3 ? ic_p(0x17000) : 0, dev_next(); }
static U __thiscall pignut_size(U self) { return dev_note(7004041, self), 1u << dev_next() % 6; }
static U __thiscall pignut_kind(U self) { return dev_note(7004042, self), dev_next() % 5 ? 2 : dev_next() % 5; }
static U __fastcall pignut_texture(U kind, U wide, U high, U a, U b, U c) { return h6_note<0xbfacb0>(kind, wide, high, a, b, c), dev_next() % 8 ? ic_p(0x14040) : 0; }
static void pignut_film(Rng &r) {
    strewn_args(r, 0), ic_self(0x160) = ic_p(0x14400), ic_self(0x168) = ic_p(0x15000), apt_set(IC_SELF + 0x16c, (uint8_t)r.range(0, 2));
    for (U at : {0x14000u, 0x14040u}) rpq_table(at, swift_table(0), {AUV(0x4c, 7004043, AuAny, AuW), AUV(0x1c, 7004044, AuAny, AuW), {0x18, (void *)pignut_bits}, {0x34, (void *)pignut_size}, {0x38, (void *)pignut_size}, {0x40, (void *)pignut_kind}});
    ic_self(0x17c) = (U)r.range(1, 8) * 2, ic_self(0x180) = (U)r.range(1, 8) * 2;
    if (!(ic_self(0x16c) & 0xff)) ic_self(0x17c) = (U)r.range(0, 16), ic_self(0x180) = (U)r.range(0, 16);
    for (U k = 0; k < 12; k += 4) ic_self(0x170 + k) = ic_self(0x17c + k);
    if (r.range(0, 1)) ic_self(0x170 + (U)r.range(0, 2) * 4) ^= (U)r.range(1, 9), ic_self(0x164) = r.range(0, 1) ? ic_p(0x14000) : 0;
    else ic_self(0x164) = ic_p(0x14000);
    const bool is_real = r.range(0, 2) != 0;
    for (U k = 0; k < 256; k++) {
        const U light = k * 1164 / 1000, each[] = {light << 20 | light << 10 | light, k * 2018 / 1000 << 20, k * 391 / 1000 << 10, k * 813 / 1000 << 10, k * 1596 / 1000};
        for (U t = 0; t < 5; t++) ((U *)0x13e33c0)[t * 0x100 + k] = is_real ? each[t] : r.next();
    }
}
// thunder
static U __thiscall pignut_sound(U *sound, U a, U b, U sample, U c) {
    h6_note<0x47cee0>((U)(uintptr_t)sound, a, b, sample, c);
    U *const settings = (U *)dev_take(0x80), *const name = (U *)dev_take(0x10);
    for (U k = 0; k < 0x20; k++) settings[k] = dev_next();
    name[0] = 1 + dev_next() % 2, name[1] = name[2] = 0, name[3] = (U)(uintptr_t)dev_take(4);
    sound[3] = (U)(uintptr_t)settings, sound[4] = dev_next() % 2 << 8, sound[6] = dev_next() % 4, sound[0x11] = (U)(uintptr_t)name;
    return (U)(uintptr_t)sound;
}
static void pignut_thunder(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x60) = (U)r.range(0, 9) ? (U)r.range(1, 3) : (U)r.range(-1, 5), rpv_global(0x1341944) = r.next(), rpv_global(0x1341984) = r.next(), *(float *)&rpv_global(0x10f0ec8) = r.real(0, 1);
    for (U k = 0; k < 4; k++) rpv_global(0x12f0168 + k * 4) = (U)r.range(0, 1), *(float *)&rpv_global(0x10edd40 + k * 4) = r.real(0, 1);
}
// a sheet of springs
static void pignut_sheet(Rng &r) {
    const U wide = (U)r.range(0, 6);
    strewn_args(r, 0), *arena<float>(0x60) = r.real(0, 0.5f), *arena<U>(0x64) = ic_p(0x14000), ic_self(0) = wide, ic_self(4) = wide + 1, au_floats(r, IC_SELF + 0x1c, IC_SELF + 0x20, 9), au_floats(r, IC_SELF + 0x2c, IC_SELF + 0x38, 2), apt_set(IC_SELF + 0x20, (uint8_t)(r.next() | (r.range(0, 3) ? 0 : r.next())));
    for (U k = 0; k < 5; k++) ic_self(0x40 + k * 4) = ic_p(0x15000 + k * 0x200);
    au_floats(r, 0x15000, 0x15a00, 3);
    for (U k = 0; k < 40; k++) *arena<U>(0x14000 + k * 8) = (U)r.range(0, 4), *arena<U>(0x14004 + k * 8) = (U)r.range(k ? 1 : 0, 4);
}
// a thing put to another
static U *__fastcall pignut_joint(U *out, U its, U where, U how, U *moved, uint8_t *has_none) {
    h6_note<0x7a2090>(its, where, how);
    out[0] = dev_next() % 3 || !its ? 0 : ic_p(0x14900 + dev_next() % 3 * 0x10), out[1] = dev_next(), out[2] = dev_next(), *(float *)&out[3] = (float)(dev_next() % 5), out[4] = (dev_next() & ~0xffu) | dev_next() % 2;
    return *moved = dev_next(), *has_none = dev_next() % 5 != 0, out;
}
template <U AT> static U *__thiscall pignut_reference(U *room) { for (U k = 0; k < 5; k++) room[k] = dev_next(); return dev_note(AT, 1), room; }
static U *__thiscall pignut_reference_to(U *room, U its) { return dev_note(0x40f6e0, its), pignut_reference<0x40f6e0>(room); }
static U __thiscall pignut_member(U self, U i) { return h6_note<0xa89450>(self, i), dev_next() % 6 ? ic_p(0x15000 + i % 6 * 0x40) : 0; }
static U __thiscall pignut_next(U self) { return dev_note(0xbaf570, self), dev_next() % 3 ? ic_p(0x15000 + dev_next() % 6 * 0x40) : 0; }
static void pignut_put(Rng &r) {
    strewn_args(r, 2), rpv_global(0x13cdfe4) = r.next(), rpv_global(0x12f4f30) = (U)r.range(0, 2), rpv_global(0x1306c68) = r.range(0, 1) ? r.next() | 1 : 0;
    if (r.range(0, 1)) rpq_table(IC_SELF, swift_table(0), {AUV(0xc, 7004045, AuMaybe<0x14c00>, AuW), AUV(0x14, 7004046, AuMaybe<0x14c40>, AuW), AUV(4, 7004047, AuAny, AuW), AUV(0x2c, 7004048, AuAny, AuW, AuW)});
    else rpq_table(IC_SELF, swift_table(0), {AUV(0xc, 7004045, AuMaybe<0x14c00>, AuW), AUV(0x14, 7004046, AuUpTo<1>, AuW), AUV(4, 7004047, AuAny, AuW), AUV(0x2c, 7004048, AuAny, AuW, AuW)});
    rpq_table(0x14c00, swift_table(1), {AUV(0x13c, 7004049, AuYes, AuW)}), rpq_table(0x14c80, swift_table(2), {AUV(0xe0, 7004050, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)});
    for (U k = 0; k < 6; k++)
        for (U part = 0; part < 0x40; part += 0x10) rpq_table(0x15000 + k * 0x40 + part, swift_table(3), {AUV(4, 7004051, AuMaybe<0x14d00>, AuW), AUV(0x2c, 7004052, AuAny, AuW, AuW)});
    *arena<U>(0x14d14) = ic_p(0x14d40), *arena<U>(0x14d18) = (U)r.range(2, 3);
    for (U k = 0; k < 3; k++) *arena<U>(0x14d40 + k * 4) = r.range(0, 9) ? ic_p(0x14d80 + k * 0x20) : 0, *arena<U>(0x14d90 + k * 0x20) = k * 0x10;
}
// times
static uint64_t __cdecl pignut_now() { return dev_note(0xc1a8c0, 1), (uint64_t)(dev_next() % 3) << 32 | dev_next(); }
static void __cdecl pignut_line(U line, U a, U colour, const char *text) { h6_note<0x496c90>(line, a, colour), h9c_note(0x496c90, text); }
static void pignut_times(Rng &r) {
    strewn_args(r, 3), toadflax_meshes(r, false), rpv_global(0x13d0db8) = ic_p(0x14f00), rpq_table(0x14f00, swift_table(0), {AUV(0x44, 7004053, AuAny, AuW, AuW)}), rpq_table(0x15080, swift_table(3), {AUV(4, 7004054, AuAny, AuW)});
    const U line = (U)r.range(0, 70);
    arena<U>(0x60)[0] = line, arena<U>(0x60)[1] = (U)r.range(-1, 3), arena<U>(0x60)[2] = (U)r.range(-1, 9), arena<U>(0x60)[3] = line + (U)r.range(0, 3);
    for (U k = 0; k < 6; k++) {   // (the last three are in the others, one each)
        const U its = 0x1a000 + k * 0x400, name = 0x14000 + k * 0x80, node = 0x14800 + k * 0x40, length = (U)r.range(0, 9);
        *arena<U>(its) = ic_p(name), *arena<U>(name + 4) = length, *arena<U>(name + 8) = length + (U)r.range(0, 2), *arena<U>(name + 0xc) = ic_p(name + 0x10);
        for (U i = 0; i < length; i++) *arena<uint16_t>(name + 0x10 + i * 2) = (uint16_t)(r.range(0, 30) ? r.range('a', 'z') : 0);
        *arena<uint16_t>(name + 0x10 + length * 2) = (uint16_t)(r.range(0, 1) ? 0 : 7);
        for (U i = 0; i < 100; i++) *arena<U>(its + 8 + i * 8) = r.next(), *arena<U>(its + 0xc + i * 8) = (U)r.range(0, 1);
        *arena<U>(its + 0x328) = (U)r.range(0, 99), *arena<U>(its + 0x354) = r.range(0, 3) ? r.next() & ~8u : r.next();
        const bool is_last = k % 3 == 2 || k >= 3 || r.range(0, 4) == 0;
        *arena<U>(node) = is_last ? ic_p(node + 0x10) : ic_p(node + 0x40), *arena<U>(node + 8) = ic_p(its), *arena<U>(node + 0x10) = 0;
        *arena<U>(its + 0x338) = k < 3 && r.range(0, 1) ? ic_p(0x14800 + (k + 3) * 0x40) : ic_p(node + 0x10);
    }
    ic_self(0) = r.range(0, 9) ? ic_p(0x14800) : ic_p(0x14810);
}
// a land made larger
static const std::vector<U> pignut_ones = {0x130625c, 0x12f4634, 0x1306cd0, 0x133a270, 0x13ce668, 0x10edc58, 0x1306194, 0x12f4e4c, 0x13cdfe4, 0x1103be0, 0x13ceee8, 0x13cead8, 0x13063f4};
template <bool ACROSS> static void pignut_land(Rng &r) {
    strewn_args(r, 1), nk_lands(r), rpv_global(0x13063f4) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0, *arena<U>(0x1c024) = ic_p(0xc000), *arena<U>(0x1c0a4) = ic_p(0x14000), au_floats(r, 0xc000, 0x11000, 90);
    apt_set(0x1c004, (uint8_t)r.range(1, 7)), apt_set(0x1c005, (uint8_t)r.range(1, 7));
    if (r.range(0, 9) == 0) apt_set(0x1c005 - ACROSS, (uint8_t)r.range(244, 255)), apt_set(0x1c004 + ACROSS, 2);
    if ((int)*arena<U>(0x60) > 12) apt_set(0x1c004 + ACROSS, (uint8_t)r.range(1, 2));   // (so that the larger land has room)
}
#define PIGNUT_LANDS {{0xbcdfc0, (void *)pignut_room}, {0x8d67a0, (void *)nk_square}, {0x8c8ba0, (void *)nk_land}, AU(800860, AuAny, AuW), {0x7232c0, (void *)&nk_made<0x7232c0, 0, U, U, U>}, {0x48a400, (void *)&nk_made<0x48a400, 0>}, \
    {0x7b6180, (void *)&nk_made<0x7b6180, 0x1306cd0, U>}, {0x947720, (void *)&nk_made<0x947720, 0x133a270, U, U, U>}, {0x735b70, (void *)&nk_made<0x735b70, 0x13063f4, U>}, AU(afa6b0, AuAny, AuW), AU(724420, AuAny, AuW, AuW), \
    AU(7244d0, AuAny, AuW, AuW), {0x708520, (void *)&ic_single<0x708520>}, AU(709560, AuAny, AuW), {0x42e680, (void *)nk_moved_on}, {0x47dbd0, (void *)&ic_single<0x47dbd0>}, {0x491140, (void *)&ic_single<0x491140>}, \
    AU(ba2ac0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(733b10, AuAny, AuW, AuW, AuW), {0x841750, (void *)&ic_single<0x841750>}, AU(83fe80, AuAny, AuW, AuW, AuW), AU(4cc830, AuAny, AuW, AuW, AuW), AU(a9f570, AuAny, AuW, AuW, AuW), \
    AU(42d400, AuAny, AuW, AuW, AuW), {0x846590, (void *)&ic_single<0x846590>}, AU(846530, AuAny, AuW, AuW, AuW), AU(7b5310, AuAny, AuW, AuW, AuW), AU(8f4a40, AuAny, AuW), {0xbce000, (void *)&h6cv<0xbce000, U>}, \
    AU(8f7870, AuFirst, AuW, AuW), AU(94c2f0, AuAny, AuW, AuW), AU(94c610, AuAny, AuW, AuW), AU(94c480, AuAny, AuW, AuW), AU(94c790, AuAny, AuW, AuW), AU(724490, AuAny, AuW, AuW), AU(724540, AuAny, AuW, AuW), AU(48ad70, AuAny, AuW, AuW), AU(7b7a80, AuAny, AuW, AuW), AU(b73e80, AuAny, AuW, AuW), AU(b5de60, AuAny, AuW, AuW), {0x724580, (void *)nk_whole}, AU(8d3830, AuAny, AuW)}
// people in order
template <U AT, U WORD> static int32_t __fastcall pignut_order(const U *one, const U *other) { return dev_note(AT, (U)(uintptr_t)one), dev_note(AT, (U)(uintptr_t)other), (int32_t)(one[WORD] - other[WORD]); }
static U __thiscall pignut_found(U *self) {
    for (U k = 0x38; k <= 0x40; k += 4) dev_note(0x7ea190, self[k / 4]);
    const U many = dev_next() % 7;
    self[0x38 / 4] = ic_p(0x14000), self[0x40 / 4] = many;
    return dev_note(0x7ea190, (U)(uintptr_t)self), dev_next();
}
static void pignut_people(Rng &r) {
    strewn_args(r, 1), *arena<U>(IC_SELF + 0x44) = (U)r.range(-2, 5), *arena<U>(IC_SELF + 0x40) = r.range(0, 2) ? ic_p(0x14000) : 0;
    const U orders[] = {(U)(uintptr_t)&pignut_order<7004055, 0>, (U)(uintptr_t)&pignut_order<7004056, 1>, (U)(uintptr_t)&pignut_order<7004057, 2>};
    for (U k = 0; k < 3; k++) *arena<U>(0x14400 + k * 4) = orders[k];
    for (U k = 0; k < 12; k++) ic_self(0x10 + k * 4) = (ic_p(0x14400) - 0x10f0668) / 4 + (U)r.range(0, 2);
    for (U k = 0; k < 8; k++) {
        *arena<U>(0x14000 + k * 4) = ic_p(0x15000 + (U)r.range(0, 7) * 0x20);
        for (U i = 0; i < 3; i++) *arena<U>(0x15000 + k * 0x20 + i * 4) = (U)r.range(0, 2);
    }
    au_floats(r, 0x1607c, 0x1608c, 90), au_floats(r, 0x1617c, 0x1618c, 90);
}
// how water is drawn
template <U AT, U... WORDS> static U __thiscall pignut_paint(U *, const U *a, const U *b, const U *c, const U *d, U, U, U, U, U, U, U, U, U, U, U, U) {
    const U *const all[] = {a, b, c, d};
    const U words[] = {WORDS...};
    for (U k = 0; k < sizeof...(WORDS); k++) for (U i = 0; i < words[k]; i++) dev_note(AT, all[k][i]);
    return dev_next();
}
static void pignut_water(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = r.range(0, 9) ? (U)r.range(1, 4) : (U)r.range(-1, 6), ic_self(0x40) = (U)r.range(0, 9), ic_self(0x3c) = ic_p(0x14200), au_floats(r, 0x14200, 0x14210, 9);
    rpv_global(0x13d0db8) = ic_p(0x14f00), rpv_global(0x13d0e34) = r.next(), rpv_global(0x133a278) = r.next(), rpv_global(0x1103b6c) = ic_p(0x14400), au_floats(r, 0x14590, 0x145b0, 9);
    for (U k = 0; k < 12; k += 4) *(float *)&rpv_global(0x14002c0 + k) = r.real(-9, 9);
    rpq_table(0x14f00, swift_table(0), {AUV(0xb0, 7004058, AuAny, AuW, AuW, AuW), AUV(0xa4, 7004059, AuAny, AuW, AuW, AuW)});
}
template <U AT> static U __thiscall pignut_way(U self, float *to) { dev_note(AT, self); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return dev_next(); }
static U __thiscall pignut_colour(U self, float *to, U from) { return dev_note(0x9fbd30, from), pignut_way<0x9fbd30>(self, to); }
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
            {0xc199b0, pignut_film, nothing, {{0xbfacb0, (void *)pignut_texture}, {0xbcdfd0, (void *)nk_many}, {0xbce010, (void *)&h6cv<0xbce010, U>}}, {}, 60000},
            {0x9ea840, pignut_thunder, [](void *fn) { return ((void(__stdcall *)(U))fn)(*arena<U>(0x60)), 0u; }, {{0xbcdfc0, (void *)pignut_room}, {0x47cee0, (void *)pignut_sound}, {0xbcf850, (void *)h9c_widened}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, AU(ce4770, AuAny, AuW, AuW)},
             {0x1341944, 0x1341984, 0x10f0ec8, 0x12f0168, 0x12f016c, 0x12f0170, 0x12f0174, 0x10edd40, 0x10edd44, 0x10edd48, 0x10edd4c}, 30000},
            {0x907600, pignut_sheet, [](void *fn) { return ((void(__thiscall *)(void *, float, U))fn)(AU_SELF, *arena<float>(0x60), *arena<U>(0x64)), 0u; }, {}, {}, 60000},
            {0x7a2230, pignut_put, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {{0xbcdfc0, (void *)pignut_room}, AU(aa0840, AuMaybe<0x14e00>, AuW, AuW), AUC(491140, AuAt<0x14e40>), AU(b98d50, AuMaybe<0x15000>, AuW, AuW), AU(7a70a0, AuAny, AuW, AuW, AuW, AuW),
              AU(7a66b0, AuMaybe<0x14c80>, AuW), {0x42e030, (void *)&pignut_reference<0x42e030>}, {0x40f6e0, (void *)pignut_reference_to}, AU(483f00, AuAny, AuW), AU(a893b0, AuUpTo<6>, AuW), {0xa89450, (void *)pignut_member}, {0xbaf570, (void *)pignut_next}, {0x7a2090, (void *)pignut_joint}, AU(7a13c0, AuYes, AuW, AuW, AuW, AuW, AuW)},
             {0x13cdfe4, 0x12f4f30, 0x1306c68}, 200000},
            {0x46fca0, pignut_times, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, {{0xc1a8c0, (void *)pignut_now}, AU(bcffe0, AuAny, AuW, AuW), {0x496c90, (void *)pignut_line}, {0xbec340, (void *)alkanet_corners}, {0xbe8fe0, (void *)alkanet_shape}}, {0x13d0db8}, 20000},
            {0x8d85c0, pignut_land<true>, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, PIGNUT_LANDS, pignut_ones, 40000},
            {0x8d9060, pignut_land<false>, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, PIGNUT_LANDS, pignut_ones, 40000},
            {0x7f1a20, pignut_people, given, {{0xbce010, (void *)&h6cv<0xbce010, U>}, {0x7ea190, (void *)pignut_found}, AU(7eb8d0, AuMaybe<0x16000>, AuW, AuW), AU(7eea60, AuAt<0x16100>, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(be7450, AuAny, AuW, AuIn<4>), AU(6a3e90, AuAny, AuW)}, {}, 60000},
            {0x9026f0, pignut_water, given, {AUC(436770, AuAt<0x14b00>), AU(940fb0, AuAny, AuW, AuW), {0x431070, (void *)&pignut_paint<0x431070, 1>}, {0x901da0, (void *)&pignut_paint<0x901da0, 1, 3, 3, 1>}, {0x901f00, (void *)&pignut_paint<0x901f00, 3, 3, 1>}, {0x4261f0, (void *)&pignut_way<0x4261f0>}, AUC(425920, AuAt<0x14b40>), {0x9fbd30, (void *)pignut_colour}},
             {0x13d0db8, 0x13d0e34, 0x133a278, 0x1103b6c, 0x14002c0, 0x14002c4, 0x14002c8}, 60000},
            {0x8d8b40, pignut_land<true>, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, PIGNUT_LANDS, pignut_ones, 40000},
            {0x8d9600, pignut_land<false>, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, PIGNUT_LANDS, pignut_ones, 40000},
        });
    }
#endif
