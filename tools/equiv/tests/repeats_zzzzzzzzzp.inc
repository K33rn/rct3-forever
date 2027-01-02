// Groups of near-alike ones (forever/src/rewrite/repeats_zzzzzzzzzp.cpp).
#if EQUIV_PART == 1
enum : U { RAMSONS_A = 0x14000, RAMSONS_B = 0x15000, RAMSONS_C = 0x15800, RAMSONS_D = 0x16000, RAMSONS_E = 0x16800, RAMSONS_F = 0x17000, RAMSONS_G = 0x18000 };
static void ramsons_refers(Rng &r) { strewn_args(r, 0), nt_handles(), *arena<U>(0x60) = r.next(), *arena<U>(0x64) = (U)r.range(0, 4), ic_self(0xc) = ic_p(RAMSONS_A), ic_self(0x14) = (U)r.range(0, 5); }
// drops
static U __thiscall ramsons_more(U *list, U many) { return h6_note<0x914550>((U)(uintptr_t)list, list[0], list[1], many), list[0] = ic_p(dev_next() % 2 ? RAMSONS_A : RAMSONS_E), list[1] = many, dev_next(); }
static U __thiscall ramsons_corners(U *list, U many) { return h6_note<0x46f560>((U)(uintptr_t)list, many), list[0] = (U)(uintptr_t)re_alloc(0x20), list[1] = many, dev_next(); }
static U __thiscall ramsons_dropped(U self, U most) { return h6_note<0x915bb0>(self, most), dev_next() % 3 ? 0 : ic_self(8) ^= 0x40, dev_next(); }
static void ramsons_spray(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rpv_global(0x10f0b40) = 4, rpv_global(0x10f0b58) = r.next(), rpv_global(0x133a0f4) = ic_p(RAMSONS_D), *arena<float>(RAMSONS_D + 0x40) = r.real(0, 3);
    for (U at : {0x10f0b44u, 0x10f0b48u, 0x10f0b4cu, 0x10f0b50u, 0x10f0b54u, 0x10f0b5cu}) rpv_global(at) = h6_v(r.real(0, at == 0x10f0b54 ? 1 : 5));
    for (U at : {0x10f0ba0u, 0x10f0ba4u}) rpv_global(at) = (U)r.range(-1, 6);
    ic_self(8) = (r.next() & ~0x48u) | (r.range(0, 4) ? 0 : 8) | (r.range(0, 4) ? 0x40 : 0), *arena<U>(0x60) = (U)r.range(-1, 5);
    for (U at : {0xcu, 0x18u}) ic_self(at) = ic_p(at == 0xc ? RAMSONS_A : RAMSONS_E), ic_self(at + 4) = (U)r.range(0, 7), ic_self(at + 8) = (U)r.range(0, 6);
}
// what goes to a place
static U __thiscall ramsons_spun(float *pose, U by) { dev_note(0xc208c0, by); for (U k = 0; k < 16; k++) dev_note(0xc208c0, h6_v(pose[k])); for (U k = 0; k < 12; k++) pose[k] = rpx_float(); return dev_next(); }
template <U POSE> static void ramsons_goes(Rng &r) {
    strewn_args(r, 0), au_floats(r, IC_SELF + POSE, IC_SELF + POSE + 0x40, 9), *arena<float>(IC_SELF + 0x110) = r.real(0, 6.283f), *arena<float>(0x60) = r.range(0, 3) ? r.real(0, 9) : r.real(0, 0.5f);
    for (U k = 0; k < 3; k++) *arena<float>(0x100 + k * 4) = *arena<float>(IC_SELF + POSE + 0x30 + k * 4) + (r.range(0, 9) ? r.real(-12, 12) : 0);
    if (r.range(0, 9) == 0) memcpy(arena<void>(0x100), arena<void>(IC_SELF + POSE + 0x30), 12);
}
// letters
static int __cdecl ramsons_small(int letter) { return dev_note(0xdde005, (U)letter), letter >= 'A' && letter <= 'Z' ? letter + 32 : letter; }
template <class T> static U ramsons_word(Rng &r, U at, const char *words) {
    T *const to = arena<T>(at);
    U n = 0;
    for (; words[n]; n++) to[n] = (T)(words[n] ^ (r.range(0, 2) == 0 && words[n] >= 'A' ? 0x20 : 0)), to[n] = r.range(0, 30) ? to[n] : (T)(int8_t)r.range(-128, 127);
    return to[n] = 0, r.range(0, 12) ? ic_p(at) : 0;
}
template <class A, class B> static void ramsons_letters(Rng &r) {
    static const char *const WORDS[] = {"Coaster", "Coast", "COASTING", "", "zoo", "Coaster", "1st"};
    const int which = r.range(0, 6);
    strewn_args(r, 0), *arena<U>(0x60) = ramsons_word<A>(r, RAMSONS_A, WORDS[which]), *arena<U>(0x64) = ramsons_word<B>(r, RAMSONS_B, WORDS[r.range(0, 1) ? which : r.range(0, 6)]);
}
// a tree of boxes
enum : U { RAMSONS_LEVELS = 0x14000, RAMSONS_BOXES = 0x14100, RAMSONS_THINGS = 0x17000, RAMSONS_SIDES = 0x17800 };
static void ramsons_tree(Rng &r) {
    strewn_args(r, 0), ic_self(0x390) = ic_p(RAMSONS_LEVELS);
    U box = RAMSONS_BOXES;
    for (int level = 2; level >= 0; level--) {
        const U wide = 1u << (2 - level), its = RAMSONS_LEVELS + 0x20 + (U)level * 0x10;
        *arena<U>(RAMSONS_LEVELS + (U)level * 4) = ic_p(its), *arena<U>(its) = wide, *arena<U>(its + 8) = ic_p(box);
        for (U k = 0; k < wide * wide; k++, box += 0x40) {
            for (U i = 0; i < 4; i++) *arena<U>(box + i * 4) = r.range(0, 1) ? ic_p(RAMSONS_THINGS + (U)r.range(0, 3) * 0x20) : 0;
            for (U i = 0; i < 3; i++) *arena<float>(box + 0x10 + i * 4) = r.real(-9, 5), *arena<float>(box + 0x20 + i * 4) = *arena<float>(box + 0x10 + i * 4) + r.real(0, 5);
            *arena<U>(box + 0x30) = (U)(r.range(0, 5) ? r.range(1, 9) : r.range(-1, 0));
        }
    }
    for (U k = 0; k < 4; k++) rpq_table(RAMSONS_THINGS + k * 0x20, swift_table(0), {AUV(0, 7004371, AuAny, AuW, AuW), AUV(4, 7004372, AuAny, AuW, AuW, AuW)});
    U *const a = arena<U>(0x60);
    const U level = (U)(r.range(0, 2) ? 2 : r.range(0, 2)), most = (1u << (2 - level)) - 1;
    a[0] = level, a[1] = (U)r.range(0, (int)most), a[2] = (U)r.range(0, (int)most), *(float *)&a[3] = r.range(0, 1) ? r.real(0, 9) : r.real(-9, 0), a[4] = r.next();
    au_floats(r, 0x100, 0x10c, 12);
    const int how = r.range(0, 3);
    for (U k = 0; k < 6; k++) au_floats(r, RAMSONS_SIDES + 0x10 + k * 0x20, RAMSONS_SIDES + 0x1c + k * 0x20, 1), *arena<float>(RAMSONS_SIDES + 0x20 + k * 0x20) = how ? how == 1 ? 40.f : r.real(0, 24) : r.real(-6, 12);
}
// how high
static U __fastcall ramsons_squares(U *to) { dev_note(0x843900, 1); for (U k = 0; k < 6; k++) to[k] = 0; return (U)(uintptr_t)to; }
static U __thiscall ramsons_its_squares(U design, U *to) { h6_note<7004373>(design, to[0], to[1], to[2], to[3]); to[0] = dev_next() % 3, to[1] = dev_next() % 3, to[2] = to[0] + dev_next() % 3, to[3] = to[1] + dev_next() % 3; return dev_next(); }
static int __stdcall ramsons_steps(U high) { return dev_note(0x85cae0, high), (int)(dev_next() % 40) - 20; }
static long double __fastcall ramsons_high(U steps) { return dev_note(0x85cb20, steps), (long double)(int)steps * 0.25f; }
static U __thiscall ramsons_water(U water, U column, U row, U *unused, float *surface) { return h6_note<0x93da00>(water, column, row), *unused = dev_next(), *surface = rpx_float(), (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static U __thiscall ramsons_may_be(U design, int *wanted) { h6_note<7004376>(design, (U)*wanted); if (dev_next() % 2) *wanted += (int)(dev_next() % 9) - 4; return (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __fastcall ramsons_keys() { if (dev_next() % 7 == 0) rpv_global(0x10edc40) ^= 1; return dev_note(0x436100, 1), dev_next(); }
template <U DESIGN, U SQUARE, U RAISED> static void ramsons_building(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 2), *arena<U>(0x14c24) = ic_p(RAMSONS_G), rpv_global(0x1313c64) = r.range(0, 2) ? r.next() & ~2u : r.next() | 2, rpv_global(0x10edc40) = (U)r.range(0, 1);
    *arena<float>(0x14c14) = r.real(0.5f, 4), *arena<float>(0x14c18) = r.real(0.5f, 4), *arena<float>(0x14c1c) = 1 / *arena<float>(0x14c14), *arena<float>(0x14c20) = 1 / *arena<float>(0x14c18);
    for (U k = 0; k < 81; k++) au_floats(r, RAMSONS_G + k * 0x18, RAMSONS_G + k * 0x18 + 0x10, 50), *arena<U>(RAMSONS_G + k * 0x18 + 0x14) = r.range(0, 2) ? 0 : ic_p(RAMSONS_F + (U)r.range(0, 7) * 0x10);
    au_floats(r, RAMSONS_F, RAMSONS_F + 0x80, 50);
    *arena<uint8_t>(IC_SELF + SQUARE) = (uint8_t)r.range(0, 6), *arena<uint8_t>(IC_SELF + SQUARE + 1) = (uint8_t)r.range(0, 6), ic_self(RAISED) = (U)r.range(-5, 5), ic_self(DESIGN) = ic_p(RAMSONS_A), ic_self(0x1ec) = (U)r.range(-5, 5), apt_byte(r, IC_SELF + 0x16c, 1);
    rpq_table(RAMSONS_A, swift_table(0), {{0x1c, (void *)ramsons_its_squares}, AUV(0x28, 7004374, AuAny, AuW), AUV(0x2c, 7004375, AuUpTo<5>, AuW), {0x78, (void *)ramsons_may_be}});
}
static U *__thiscall ramsons_picture(U *ref, const char *name, U table, U one) { return ra_letters(0x41cb90, name), dev_note(0x41cb90, table), dev_note(0x41cb90, one), ref[0] = dev_next(), ref; }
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
#define RAMSONS_REFERS(at, assign) {0x##at, ramsons_refers, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, {AUC_KEPT(assign)}, {}, 5000}
#define RAMSONS_REFERS_ONE(at, assign, ...) {0x##at, ramsons_refers, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {AUC_KEPT(assign), ##__VA_ARGS__}, {}, 5000}
            RAMSONS_REFERS(508280, 0x5068d0), RAMSONS_REFERS(55add0, 0x4e6410), RAMSONS_REFERS(55ae80, 0x4e6410), RAMSONS_REFERS(820aa0, 0x8156c0),
            RAMSONS_REFERS_ONE(4d3390, 0x4d2460, AU(4d2c10, AuAny, AuW)), RAMSONS_REFERS_ONE(55ac90, 0x4aa7e0), RAMSONS_REFERS_ONE(7722b0, 0x771dd0), RAMSONS_REFERS_ONE(79aad0, 0x79a280), RAMSONS_REFERS_ONE(aa97d0, 0x7cbf50, AU(84b150, AuAny, AuW, AuW)),
#define RAMSONS_SPRAY(at, ...) {0x##at, ramsons_spray, __VA_ARGS__, {{0x475180, (void *)rpj_chance}, {0x914550, (void *)ramsons_more}, {0x46f560, (void *)ramsons_corners}, {0x##at == 0x915df0 ? 0x915bb0 : 0x914550, 0x##at == 0x915df0 ? (void *)ramsons_dropped : (void *)ramsons_more}}, {0x10f0b40, 0x10f0b58, 0x133a0f4, 0x10f0b44, 0x10f0b48, 0x10f0b4c, 0x10f0b50, 0x10f0b54, 0x10f0b5c, 0x10f0ba0, 0x10f0ba4}, 15000}
            RAMSONS_SPRAY(915780, nothing), RAMSONS_SPRAY(915990, nothing), RAMSONS_SPRAY(915df0, nothing), RAMSONS_SPRAY(915bb0, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }),
#define RAMSONS_GOES(at, pose) {0x##at, ramsons_goes<pose>, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)) & 0xff; }, {{0xc208c0, (void *)ramsons_spun}}, {}, 60000}
            RAMSONS_GOES(7c2ac0, 0x50), RAMSONS_GOES(a10bc0, 0x80),
#define RAMSONS_BUTTON(at) {0x##at, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000; }, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0xbcdfc0, (void *)tutsan_alloc}, AU(6a2620, AuFirst, AuW, AuW, AuW, AuW, AuW), {0x41cb90, (void *)ramsons_picture}, AU(6649b0, AuAny, AuW, AuW, AuW), {0xbd1880, (void *)&hogweed_ended<0xbd1880>}, {0x4040f0, (void *)keen_ref_called}, AU(bd14e0, AuAny, AuW, AuIn<1>)}, {}, 5000}
            RAMSONS_BUTTON(88c3d0), RAMSONS_BUTTON(8b14b0), RAMSONS_BUTTON(8b6810),
#define RAMSONS_LETTERS(at, a, b) {0x##at, ramsons_letters<a, b>, [](void *fn) { return ((U(__fastcall *)(void *, void *))fn)(arena<void>(0x60), arena<void>(0x64)); }, {{0xdde005, (void *)ramsons_small}}, {}, 30000}
            RAMSONS_LETTERS(cd2f10, char, char), RAMSONS_LETTERS(cd2fc0, char, uint16_t), RAMSONS_LETTERS(cd3230, uint16_t, char), RAMSONS_LETTERS(cd32e0, uint16_t, uint16_t),
            {0x8905d0, ramsons_tree, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, void *, void *, U))fn)(AU_SELF, a[0], a[1], a[2], arena<void>(RAMSONS_SIDES), arena<void>(0x100), a[3]), 0u; }, {AU(88efe0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 60000},
            {0x890b50, ramsons_tree, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, void *, void *, U, U))fn)(AU_SELF, a[0], a[1], a[2], arena<void>(RAMSONS_SIDES), arena<void>(0x100), a[3], a[4]), 0u; }, {AU(88f1e0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 60000},
#define RAMSONS_HIGH(at, ...) {0x##at, ramsons_building<__VA_ARGS__>, [](void *fn) { *arena<double>(0x68) = (double)((long double(__fastcall *)(void *))fn)(AU_SELF); return 0u; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), {0x843900, (void *)ramsons_squares}, AUC(436770, AuAny), {0x93da00, (void *)ramsons_water}, {0x85cae0, (void *)ramsons_steps}, {0x85cb20, (void *)ramsons_high}, {0x436100, (void *)ramsons_keys}}, {0x1311650, 0x1313c64, 0x10edc40}, 60000}
            RAMSONS_HIGH(4bc130, 0x2e0, 0x390, 0x394), RAMSONS_HIGH(582e70, 0x1b8, 0x1e0, 0x1e4),
        });
    }
#endif
