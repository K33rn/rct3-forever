// Longer ones, each of its own (forever/src/rewrite/repeats_zzzzzzzzzo.cpp).
#if EQUIV_PART == 1
enum : U { BUGLOSS_A = 0x14000, BUGLOSS_B = 0x15000, BUGLOSS_C = 0x15800, BUGLOSS_D = 0x16000, BUGLOSS_E = 0x16800, BUGLOSS_F = 0x17000, BUGLOSS_G = 0x18000 };
// a place to stand
static U __thiscall bugloss_sought(U *self, U column, U row, U x, U z, const U *kinds, const U *none) {
    h6_note<0x491e30>(column, row, x, z, kinds[0], kinds[1], none[0], none[1]);
    return self[0] = dev_next(), self[0x228 / 4] = (dev_next() & ~0xffu) | (dev_next() % 5 == 0), dev_next();
}
static U __thiscall bugloss_within(U all, const U *least, const U *most, U *sought) {
    h6_note<0x48c5d0>(all, least[0], least[1], least[2], most[0], most[1], most[2], sought[0]);
    if (dev_next() % 5 == 0) *(uint8_t *)&sought[0x228 / 4] = 7;
    return dev_next();
}
static U __thiscall bugloss_in_park(U grid, const U *where) { return h6_note<0x493930>(grid, where[0], where[1]), (dev_next() & ~0xffu) | (dev_next() % 9 != 0); }
static U __thiscall bugloss_heights(U grid, U column, U row, float *low, float *high) { return h6_note<0x8bcf80>(grid, column, row), *low = rpx_float() / 40, *high = *low + (float)(int)(dev_next() % 1700) / 1000, dev_next(); }
static U __thiscall bugloss_path(U map, U column, U row) { h6_note<0x71b4a0>(map, column, row); const U which = dev_next() % 5; return which ? ic_p(BUGLOSS_E + which * 0x100) : 0; }
static U __thiscall bugloss_water(U *self, U a, U b, U c) { return h6_note<0x947720>((U)(uintptr_t)self, a, b, c), rpv_global(0x133a270) = (U)(uintptr_t)self, dev_next(); }
static U __thiscall bugloss_surface(U water, U column, U row, U *unused, float *surface) { return h6_note<0x93da00>(water, column, row), *unused = dev_next(), *surface = rpx_float() / 40, (dev_next() & ~0xffu) | (dev_next() % 2); }
static void bugloss_stand(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, betony_grid(r, 3), *arena<U>(0x14c24) = ic_p(BUGLOSS_G);
    U *const a = arena<U>(0x60);
    a[0] = r.next(), a[1] = r.next(), a[2] = (U)(r.range(0, 9) ? r.range(0, 4) : r.range(-1, 9)), a[3] = (U)(r.range(0, 9) ? r.range(0, 4) : r.range(-1, 9)), a[4] = (U)r.range(-1, 1), *(float *)&a[5] = r.real(0, 9);
    for (U at : {0x12f4634u, 0x130625cu, 0x133a270u}) rpv_global(at) = r.range(0, 1) ? ic_p(0x14d00 + (at & 0xf0)) : 0;
    for (U k = 0; k < 81; k++) *arena<uint8_t>(BUGLOSS_G + k * 0x18 + 0x12) = (uint8_t)(r.range(0, 7) ? r.next() | 2 : r.next() & ~2u), *arena<U>(BUGLOSS_C + k * 0x18) = (U)r.range(-1, 1);
    for (U k = 1; k < 5; k++) *arena<uint8_t>(BUGLOSS_E + k * 0x100 + 0x8b) = (uint8_t)k;
    *arena<U>(BUGLOSS_B + 0x64) = (U)r.range(2, 9), *arena<U>(BUGLOSS_B + 0x68) = (U)r.range(2, 9), *arena<U>(BUGLOSS_B + 0x6c) = ic_p(BUGLOSS_C);
}
// lights on both sides
static U __thiscall bugloss_here(U whose, float *to) { h6_note<0x548b40>(whose); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return dev_next(); }
static U __thiscall bugloss_turned(U *turn, U by) { dev_note(0xbeddc0, by); for (U k = 0; k < 13; k++) dev_note(0xbeddc0, turn[k]); for (U k = 0; k < 3; k++) for (U i = 0; i < 3; i++) ((float *)turn)[k * 4 + i] = rpx_float(); return dev_next(); }
static U __thiscall bugloss_squared(U *turn, U *along, U *up) { dev_note(0xbedac0, (U)(along - turn)), dev_note(0xbedac0, (U)(up - turn)); for (U k = 0; k < 13; k++) dev_note(0xbedac0, turn[k]); along[dev_next() % 3] = h6_v(rpx_float()); return dev_next(); }
static U __thiscall bugloss_faces(U light, const U *turn) { dev_note(0x9d5040, light); for (U k = 0; k < 13; k++) dev_note(0x9d5040, turn[k]); return dev_next(); }
static void bugloss_lights(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13417cc) = 1, betony_class<0x10e00>(r, BUGLOSS_C, 0, {}, r.range(0, 5) ? 2 : 0), betony_class<0x10e80>(r, BUGLOSS_D, 1, {}, 2);
    ic_self(0x44) = r.range(0, 9) ? ic_p(BUGLOSS_A) : 0, ic_self(0x4c) = ic_p(BUGLOSS_B), ic_self(0x60) = ic_p(BUGLOSS_B + 0x40), ic_self(0x70) = r.range(0, 2) ? ic_p(BUGLOSS_B + 0x80) : 0;
    *arena<U>(BUGLOSS_B + 0xc) = r.range(0, 5) ? ic_p(BUGLOSS_C) : 0, *arena<U>(BUGLOSS_B + 0x4c) = r.range(0, 5) ? ic_p(BUGLOSS_D) : 0, *arena<U>(BUGLOSS_B + 0x8c) = ic_p(BUGLOSS_E);
    apt_byte(r, BUGLOSS_A + 0x280, 1), *arena<uint8_t>(BUGLOSS_A + 0x250) = (uint8_t)r.range(1, 255), au_floats(r, BUGLOSS_A + 0x1c0, BUGLOSS_A + 0x1f0, 2), *arena<U>(BUGLOSS_A + 0x1f0) = (U)r.range(97, 102);
}
// buttons
static U __fastcall bugloss_all_kinds(U a, U b) { return dev_note(0x8749e0, a), dev_note(0x8749e0, b), ic_p(BUGLOSS_A); }
static U __fastcall bugloss_look(U wall, U which) { return dev_note(0xaadee0, wall), dev_note(0xaadee0, which), ic_p(BUGLOSS_D); }
static U *__thiscall bugloss_named(U *to, U name, U self, U names) { return h6_note<0x6a39d0>(name, self, names), to[0] = (U)(uintptr_t)re_text("Jets"), to; }
static U bugloss_button(U *room) { for (U k = 0; k < 4; k++) ((float *)room)[0x7c / 4 + k] = rpx_float(); return (U)(uintptr_t)room; }
static U __thiscall bugloss_made(U *room, U a, const U *name, U kind, U b) { return h6_note<0x837060>((U)(uintptr_t)room, a, kind, b), re_note_bytes(0x837060, (const U *)(uintptr_t)name[0]), bugloss_button(room); }
static U __thiscall bugloss_wall(U *room, U a, U b, U which, U wall, U owner) { return h6_note<0xa86820>((U)(uintptr_t)room, a, b, which, wall, owner), bugloss_button(room); }
static U __thiscall bugloss_more(U *list, U many) { return h6_note<0x5020f0>((U)(uintptr_t)list, list[0], many), list[0] = ic_p(BUGLOSS_E + dev_next() % 2 * 0x40), dev_next(); }
static void bugloss_buttons(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rpv_global(0x1310f90) = 1, rpv_global(0x13ce014) = r.next(), *arena<U>(BUGLOSS_A + 0x210) = ic_p(BUGLOSS_A + 0x300), *arena<U>(BUGLOSS_D + 0xcc) = ic_p(BUGLOSS_D + 0x100);
    const U many = (U)r.range(0, 5);
    for (U k = 0; k < 6; k++) {
        const U node = BUGLOSS_A + 0x300 + k * 0x10, thing = BUGLOSS_A + 0x400 + k * 0x10, handle = BUGLOSS_A + 0x500 + k * 0x20, kind = BUGLOSS_F + k * 0x200;
        *arena<U>(node) = k < many ? ic_p(node + 0x10) : 0, *arena<U>(node + 8) = ic_p(thing), *arena<U>(thing + 4) = ic_p(handle), *arena<U>(handle + 0xc) = r.range(0, 7) ? ic_p(kind) : 0;
        if (k & 1) betony_class<0x10e00>(r, kind, k, {}, 2);
        else betony_class<0x10e80>(r, kind, k, {}, r.range(0, 5) ? 2 : 0);
        *arena<U>(kind + 0xcc) = r.range(0, 7) ? ic_p(BUGLOSS_D + 0x200 + k * 0x60) : 0, *arena<U>(BUGLOSS_D + 0x200 + k * 0x60 + 0x5c) = r.range(0, 7) ? r.next() | 1 : 0;
    }
}
// a duck
static U __thiscall bugloss_found(U *to, const char *name, U from, U one) { return h6_note<0x5a3350>(from, one), ra_letters(0x5a3350, name), to[0] = dev_next(), to[2] = dev_next() % 6 ? dev_next() | 1 : 0, (U)(uintptr_t)to; }
static U __thiscall bugloss_sound(U *self, U a, U b, U what, const U *place, const U *still, U c) {
    h6_note<0x47d160>((U)(uintptr_t)self, a, b, what, c);
    for (U k = 0; k < 3; k++) dev_note(0x47d160, place[k]), dev_note(0x47d160, still[k]);
    for (U k = 0; k < 0x64 / 4; k++) self[k] = dev_next();
    self[3] = ic_p(BUGLOSS_B), self[4] = (dev_next() & 0x00ff00ff) | dev_next() % 2 << 8, self[6] = dev_next() % 3, ((float *)self)[0x28 / 4] = rpx_float(), ((float *)self)[0x34 / 4] = rpx_float(), self[0x44 / 4] = ic_p(BUGLOSS_C);
    return *arena<U>(BUGLOSS_C) = 1 + dev_next() % 2, *arena<U>(BUGLOSS_C + 0xc) = dev_next(), (U)(uintptr_t)self;
}
static U __thiscall bugloss_word(U *to, const char *words) { return ra_letters(0xbcf850, words), to[0] = 1, to[1] = 4, to[2] = 5, to[3] = dev_next(), (U)(uintptr_t)to; }
static void bugloss_duck(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, au_floats(r, IC_SELF + 0xb0, IC_SELF + 0xbc, 90), *arena<float>(0x60) = r.range(0, 3) ? r.real(0, 120) : r.real(-9, 900), ic_self(0x68) = r.range(0, 9) ? 0x200 + (U)r.range(-1, 2) : r.next();
    for (U k = 0; k < 3; k++) rpv_global(0x12f0168 + k * 4) = (U)r.range(0, 1), rpv_global(0x10edd40 + k * 4) = h6_v(r.real(0, 1));
}
// a tile
static U __fastcall bugloss_around(U sides, U by) { return dev_note(0x8438e0, sides), dev_note(0x8438e0, by), dev_next() & 0xf; }
static void bugloss_tile(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13cdfe4) = r.next(), ic_self(0x120) = r.range(0, 5) ? 0 : (U)r.range(0, 4);
    const U cuts = r.range(0, 2) ? 1 : (U)r.range(0, 4);   // (most often one alone, or the others hide what it does)
    for (U k = 0; k < 4; k++) *arena<uint8_t>(IC_SELF + 0x118 + k) = (uint8_t)(k < cuts ? (U)r.range(0, 7) << 3 | (U)r.range(1, 6) | (U)r.range(0, 3) << 6 : 0);
    ic_self(0x210) = r.range(0, 3) ? 0 : r.next() & 0xf;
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
            {0x494960, bugloss_stand, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5]) & 0xff; }, {{0xbcdfc0, (void *)re_alloc}, AU(800860, AuAny, AuW), {0x8d63a0, (void *)betony_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), {0x491e30, (void *)bugloss_sought}, {0x493930, (void *)bugloss_in_park}, {0x8bcf80, (void *)bugloss_heights}, AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), {0x71b4a0, (void *)bugloss_path}, AU(48a400, AuFirst, AuW), {0x48c5d0, (void *)bugloss_within}, AUC(491140, AuAt<BUGLOSS_B>), {0x947720, (void *)bugloss_water}, {0x93da00, (void *)bugloss_surface}, {0x4882d0, (void *)&hogweed_ended<0x4882d0>}}, {0x1311650, 0x12f4634, 0x130625c, 0x133a270}, 60000},
            {0x549c50, bugloss_lights, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, 0u), 0u; }, {{0x548b40, (void *)bugloss_here}, {0xbeddc0, (void *)bugloss_turned}, {0xbedac0, (void *)bugloss_squared}, AU(9d4fc0, AuAny, AuW, AuIn<3>), {0x9d5040, (void *)bugloss_faces}}, {0x13417cc}, 20000},
            {0xaa6d40, bugloss_buttons, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0xbcdfc0, (void *)re_alloc}, AU(a85490, AuMaybe<BUGLOSS_C>, AuW), {0x8749e0, (void *)bugloss_all_kinds}, {0xaadee0, (void *)bugloss_look}, {0x6a39d0, (void *)bugloss_named}, {0x837060, (void *)bugloss_made}, {0xa86820, (void *)bugloss_wall}, AU(8362d0, AuAny, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW), AU(67b710, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), {0x5020f0, (void *)bugloss_more}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x1310f90, 0x13ce014}, 20000},
            {0xa14040, bugloss_duck, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {{0xbcdfc0, (void *)re_alloc}, {0x475180, (void *)rpj_chance}, AUC(4751e0, AuUpTo<9>), {0x5a3350, (void *)bugloss_found}, AU(bd1880, AuAny, AuW), {0x47d160, (void *)bugloss_sound}, {0xbcf850, (void *)bugloss_word}, AU(ce4770, AuAny, AuW, AuW), AU(a13340, AuAny, AuW, AuW), AU(a13850, AuAny, AuW, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x12f0168, 0x12f016c, 0x12f0170, 0x10edd40, 0x10edd44, 0x10edd48}, 40000},
            {0xaad930, bugloss_tile, answers, {{0x8438e0, (void *)bugloss_around}, AU(a9f310, AuUpTo<2>, AuW, AuW, AuW, AuW, AuW)}, {0x13cdfe4}, 60000},
        });
    }
#endif
