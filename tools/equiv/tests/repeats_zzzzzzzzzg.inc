// Pairs of functions that do the same for two kinds of things (forever/src/rewrite/repeats_zzzzzzzzzg.cpp).
#if EQUIV_PART == 1
enum : U { TUTSAN_A = 0x14000, TUTSAN_B = 0x14800, TUTSAN_C = 0x15000, TUTSAN_D = 0x15400, TUTSAN_TEXT = 0x16000, TUTSAN_LETTERS = 0x16200, TUTSAN_CAMERA = 0x17000, TUTSAN_LAND = 0x17400, TUTSAN_PAGE = 0x17600 };
static void *__cdecl tutsan_alloc(U size) { return dev_next() % 6 ? re_alloc(size) : (dev_note(0xbcdfc0, size), nullptr); }
// rows in a pool's rooms
static void tutsan_rows(Rng &r) {
    strewn_args(r, 1), apt_byte(r, 0x60, 1), ic_self(4) = (U)r.range(0, 3), ic_self(8) = ic_p(TUTSAN_A);
    const int room = r.range(-1, 4);
    ic_self(0xc) = (U)room, ic_self(0x10) = (U)(room < 0 ? r.range(0, 1) : r.range(0, 1) ? 1 << room : r.range(0, 1) ? (1 << room) / 2 + 1 : r.range(0, 1 << room));
}
template <U AT> static U __thiscall tutsan_room(U pools, U which) { h6_note<AT>(pools, which); return ic_p(TUTSAN_B + (dev_next() % 2) * 0x200); }
// a turned body
static void tutsan_body(Rng &r) { strewn_args(r, 3), au_floats(r, IC_SELF + 0x10, IC_SELF + 0x50, 2); }
// how water is lit
static U __thiscall tutsan_way(U self, float *to) { h6_note<0x4261f0>(self); for (U k = 0; k < 3; k++) to[k] = (float)(int)(dev_next() % 2001 - 1000) / 1000; return dev_next(); }
static void tutsan_water(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(TUTSAN_A), rpv_global(0x1103b6c) = ic_p(TUTSAN_B);
    rpq_table(TUTSAN_A, swift_table(0), {AUV(0xb4, 7004277, AuAt<TUTSAN_C>, AuW, AuW)});
    for (U at = TUTSAN_B + 0x130; at < TUTSAN_B + 0x14c; at += 4) *arena<float>(at) = r.real(0, 0.9f);
}
// a sky's squares
static void tutsan_sky(Rng &r) {
    strewn_args(r, 1), rpq_table(TUTSAN_A, swift_table(0), {AUV(0x28, 7004278, AuAny, AuW)});
    const U sheets = (U)r.range(1, 3);
    ic_self(0x390) = ic_p(TUTSAN_B), ic_self(0x394) = sheets, ic_self(0x3c4) = ic_p(TUTSAN_C), ic_self(0x3c8) = (U)r.range(-1, 3);
    for (U k = 0; k < 3; k++) *arena<U>(TUTSAN_B + k * 4) = ic_p(TUTSAN_D + k * 8), *arena<U>(TUTSAN_D + k * 8) = (U)r.range(-1, 3), *arena<U>(TUTSAN_D + k * 8 + 4) = (U)r.range(-1, 3);
    for (U k = 0; k < 3; k++) rpv_global(0x14002c0 + k * 4) = r.next();
    *(float *)&rpv_global(0x14002f8) = r.real(0, 900), rpv_global(0x1400304) = r.range(0, 1) ? r.next() : r.next() & ~0xff0000u, rpv_global(0x10edb80) = (U)r.range(0, 2), rpv_global(0x1310e84) = r.range(0, 2) ? r.next() & ~0xffu : r.next();
}
#define TUTSAN_SKY_GLOBALS {0x14002c0, 0x14002c4, 0x14002c8, 0x14002f8, 0x1400304, 0x10edb80, 0x1310e84}
// what a ray meets
static void tutsan_ray_through(Rng &r) {
    strewn_args(r, 1), apt_byte(r, 0x60, 1), ic_self(0x10) = (U)r.range(0, 4), ic_self(0x18) = ic_p(TUTSAN_A);
    for (U k = 0; k < 4; k++) {
        const U at = TUTSAN_A + k * 0x20, its = TUTSAN_C + k * 0x10;
        au_floats(r, at, at + 0x18, 50), *arena<U>(at + 0x18) = ic_p(its), *arena<U>(at + 0x1c) = (U)r.range(0, 4), *arena<U>(its + 0x2ac) = r.next() & r.next() & 0xf;
    }
    *arena<U>(0x108) = ic_p(TUTSAN_B), *arena<U>(TUTSAN_B + 0x20) = r.next() & 0xf, *arena<U>(TUTSAN_B + 0x24) = r.range(0, 1) ? r.next() | 1 : 0, *arena<float>(TUTSAN_B + 0x28) = r.real(-50, 120);
}
// a square of the land
static void tutsan_square(Rng &r) { strewn_args(r, 2), *arena<U>(TUTSAN_LAND + 0x2c) = r.next(); }
// shapes
template <U AT> static U __thiscall tutsan_sized(U *self, U many) { h6_note<AT>((U)(uintptr_t)self, many); self[0] = ic_p(TUTSAN_B + ((U)(uintptr_t)self & 0x1f) * 0x40 + dev_next() % 2 * 0x80); return dev_next(); }
static void tutsan_shape(Rng &r) { strewn_args(r, 0), *arena<U>(0x100) = ic_p(TUTSAN_A), *arena<U>(0x104) = (U)r.range(0, 9), *arena<U>(0x108) = ic_p(TUTSAN_A + 0x100), *arena<U>(0x10c) = (U)r.range(-1, 9), *arena<U>(0x110) = ic_p(TUTSAN_A + 0x200), *arena<U>(0x114) = (U)r.range(-1, 9); }
// one of two sounds
static U __thiscall tutsan_sound(U *self, U a, U b, U what, const U *place, const U *still, U c) {
    h6_note<0x47d160>((U)(uintptr_t)self, a, b, what, c);
    for (U k = 0; k < 3; k++) dev_note(0x47d160, place[k]), dev_note(0x47d160, still[k]);
    for (U k = 0; k < 17; k++) self[k] = dev_next();
    return self[3] = ic_p(TUTSAN_B), self[4] = dev_next() & 0x00ff00ff, self[4] |= dev_next() % 2 << 8, self[6] = dev_next() % 3, (U)(uintptr_t)self;
}
static void tutsan_heard(Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, au_floats(r, IC_SELF + 0xb0, IC_SELF + 0xbc, 90), rpv_global(0x13422c0) = ic_p(TUTSAN_C), *arena<U>(TUTSAN_C + 0xc) = ic_p(TUTSAN_D); }
// words kept
template <U A, U B, U C> static void tutsan_words(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x2c) = 0x8000, *arena<U>(0x60) = r.range(0, 9) ? (U)r.range(0, 3) : r.next();
    for (U at : {A, B, C}) rpv_global(at) = r.range(0, 3) ? ic_p(TUTSAN_A + (U)r.range(0, 9) * 2) : 0;
}
// pieces of a page
static U __thiscall tutsan_fits(U self, U where, U a, U within, U *piece, U b, U *colours, U *sheet) {
    h6_note<0x691d80>(self, where, a, within, (U)(uintptr_t)piece, b, (U)(uintptr_t)colours, (U)(uintptr_t)sheet);
    for (U k = 0; k < 4; k++) { piece[k] = dev_next(); if (colours) colours[k] = dev_next(); }
    return *sheet = dev_next(), (dev_next() & ~0xffu) | (dev_next() % 6 != 0);
}
static void tutsan_piece(Rng &r) {
    comfrey_square(r);
    au_floats(r, 0x100, 0x110, 300), au_floats(r, TUTSAN_C, TUTSAN_C + 0x100, 2), rpv_global(0x12f8614) = ic_p(TUTSAN_C), rpv_global(0x12f861c) = (U)r.range(1, 4);
    const U length = (U)r.range(0, 12);
    *arena<U>(0x140) = ic_p(TUTSAN_TEXT), *arena<U>(TUTSAN_TEXT + 4) = length, *arena<U>(TUTSAN_TEXT + 8) = 16, *arena<U>(TUTSAN_TEXT + 0xc) = ic_p(TUTSAN_TEXT + 0x40);
    rpv_global(0x12f84c0) = (U)r.range(0, 60), rpv_global(0x12f8600) = (U)r.range(20, 90), rpv_global(0x12f85fc) = ic_p(TUTSAN_LETTERS), *arena<float>(IC_SELF + 0x24) = r.real(1, 40);
    U *const a = arena<U>(0x60);
    a[0] = r.range(0, 1) ? r.next() : 0;
    for (U k = 1; k < 3; k++) *(float *)&a[k] = r.range(0, 4) ? r.real(-5, 30) : 0;
}
#define TUTSAN_PIECES {0x10eedb4, 0x10eedcc, 0x12f84cc, 0x12f84d0, 0x12f8614, 0x12f861c, 0x12f84c0, 0x12f8600, 0x12f85fc}
static void tutsan_words_in(Rng &r) { tutsan_piece(r); U *const a = arena<U>(0x60); a[3] = r.range(0, 1) ? r.next() : (U)r.range(0, 3), a[4] = r.range(0, 3) ? (U)r.range(0, 3) : r.next(), apt_byte(r, 0x74, 1), a[6] = (U)r.range(0, 5); }
static void tutsan_words_along(Rng &r) { tutsan_piece(r); U *const a = arena<U>(0x60); *(float *)&a[3] = r.real(0, 300), a[4] = r.range(0, 3) ? (U)r.range(0, 3) : r.next(), apt_byte(r, 0x74, 1), a[6] = (U)r.range(0, 5); }
// how much higher for a step
static U __thiscall tutsan_ray(U self, U x, U y, float *from, float *way) {
    h6_note<0xcd79c0>(self, x, y);
    for (U k = 0; k < 3; k++) from[k] = rpx_float(), way[k] = rpx_float() / 100;
    if (dev_next() % 5) way[1] = -(way[1] < 0 ? -way[1] : way[1]), from[1] = from[1] < 0 ? -from[1] : from[1];
    if (dev_next() % 8 == 0) way[1] = -0.001f;
    return dev_next();
}
static U __thiscall tutsan_on_page(U self, float *to, const float *above, const float *size) {
    h6_note<0xcd7dc0>(self, rh_bits(above[0]), rh_bits(above[1]), rh_bits(above[2]), rh_bits(size[0]), rh_bits(size[1]));
    to[0] = rpx_float(), to[1] = dev_next() % 3 ? *arena<float>(0x104) + rpx_float() / 5 : rpx_float() * 4;
    return (dev_next() & ~0xffu) | (dev_next() % 5 != 0);
}
static void tutsan_step(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13429a8) = r.range(0, 3) ? ic_p(TUTSAN_CAMERA) : 0, rpv_global(0x12f83f0) = ic_p(TUTSAN_PAGE), rpv_global(0x13cdf88) = (U)r.range(-9, 50), ic_self(0x1bc) = (U)r.range(-9, 50);
    *arena<U>(TUTSAN_CAMERA + 0x48) = r.range(0, 1) ? ic_p(TUTSAN_A) : 0, *arena<U>(TUTSAN_CAMERA + 0x848) = ic_p(TUTSAN_B), *arena<U>(TUTSAN_LAND + 0x2c) = r.next();
    *arena<float>(TUTSAN_PAGE + 0x7c) = r.real(0, 50), *arena<float>(TUTSAN_PAGE + 0x80) = r.real(0, 50), *arena<float>(TUTSAN_PAGE + 0x84) = r.real(600, 1900), *arena<float>(TUTSAN_PAGE + 0x88) = r.real(500, 1100), *arena<float>(0x100) = r.real(0, 900), *arena<float>(0x104) = r.real(0, 700);
}
// rings
static void tutsan_rings(Rng &r) {
    strewn_args(r, 5), au_floats(r, 0x100, 0x130, 2), *arena<float>(0x60) = r.real(0, 9);
    for (U k = 0; k < 4; k++) apt_byte(r, 0x64 + k * 4, 1);
    rpq_table(IC_SELF, swift_table(0), {AUV(0xb8, 7004279, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7004280, AuAny, AuW, AuW, AuW)}), rpq_table(TUTSAN_A, swift_table(1), {AUV(0xc, 7004281, AuYes, AuW, AuW, AuW)});
}
// turns between
static U __fastcall tutsan_slow(float *to, U from, U other, U time) { h6_note<0xc2f650>((U)(uintptr_t)to, from, other, time); for (U k = 0; k < 4; k++) to[k] = rpx_float(); return dev_next(); }
static void tutsan_turns(Rng &r) {
    strewn_args(r, 0), au_floats(r, 0x110, 0x120, 1);
    for (U k = 0; k < 4; k++) *arena<float>(0x120 + k * 4) = r.range(0, 9) ? *arena<float>(0x110 + k * 4) + r.real(-0.6f, 0.6f) : r.real(-1, 1);
    if (!r.range(0, 19)) for (U k = 0; k < 8; k++) *arena<U>(0x110 + k * 4) = 0;
    *arena<float>(0x60) = r.range(0, 9) ? r.real(0, 1) : r.range(0, 1) ? (float)r.range(-1, 2) : 1.17549435e-38f;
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
#define TUTSAN_ROWS(n, take, give, at) {0x##at, tutsan_rows, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {{0x##take, (void *)&tutsan_room<0x##take>}, AU(give, AuAny, AuW, AuW, AuW)}, {}, 20000}
            TUTSAN_ROWS(1, 850030, 8501c0, 851c90), TUTSAN_ROWS(2, 850870, 850a00, 852480), TUTSAN_ROWS(3, 850a80, 850c10, 852650), TUTSAN_ROWS(5, 8510b0, 851240, 852c60), TUTSAN_ROWS(6, 8512c0, 851450, 852e90), TUTSAN_ROWS(3, 850a80, 850c10, 852740), TUTSAN_ROWS(5, 8510b0, 851240, 852d60), TUTSAN_ROWS(6, 8512c0, 851450, 852f90),
            {0x58a8b0, tutsan_body, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, void *, void *))fn)(AU_SELF, a[0], a[1], arena<void>(0x100), arena<void>(0x110)) & 0xff; }, {AU(58a7a0, AuAny, AuW, AuW), AU(bcc740, AuYes, AuW, AuW, AuOut<3>, AuOut<3>, AuW, AuW)}, {}, 30000},
            {0x58aa30, tutsan_body, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, void *, void *))fn)(AU_SELF, a[0], a[1], a[2], arena<void>(0x100), arena<void>(0x110)) & 0xff; }, {AU(58a7a0, AuAny, AuW, AuW), AU(bcc4c0, AuYes, AuW, AuW, AuW, AuOut<3>, AuOut<3>)}, {}, 30000},
            {0x974140, tutsan_water, nothing, {{0x4261f0, (void *)tutsan_way}}, {0x13d0db8, 0x1103b6c}, 30000},
            {0x975660, tutsan_water, nothing, {{0x4261f0, (void *)tutsan_way}}, {0x13d0db8, 0x1103b6c}, 30000},
            {0x89c480, tutsan_sky, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(TUTSAN_A)), 0u; }, {AU(8905d0, AuAny, AuW, AuW, AuW, AuW, AuW, AuIn<3>, AuW), AU(88e7b0, AuAny, AuX, AuW, AuIn<3>, AuW, AuW), AU(88e200, AuAny, AuX, AuW, AuIn<3>, AuW, AuW)}, TUTSAN_SKY_GLOBALS, 20000},
            {0x89c5f0, tutsan_sky, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(TUTSAN_A), *arena<U>(0x60)), 0u; }, {AU(890b50, AuAny, AuW, AuW, AuW, AuW, AuW, AuIn<3>, AuW, AuW), AU(88e7b0, AuAny, AuX, AuW, AuIn<3>, AuW, AuW), AU(88e200, AuAny, AuX, AuW, AuIn<3>, AuW, AuW)}, TUTSAN_SKY_GLOBALS, 20000},
            {0x7b4570, tutsan_ray_through, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)), 0u; }, {AUF(cda7f0, AuYes, AuW, AuW, AuIn<3>, AuIn<3>, AuOut<1>), AU(7c24b0, AuYes, AuW, AuW, AuW, AuOut<1>)}, {}, 30000},
            {0xb5c450, tutsan_ray_through, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)), 0u; }, {AUF(cda7f0, AuYes, AuW, AuW, AuIn<3>, AuIn<3>, AuOut<1>), AU(b56510, AuYes, AuW, AuW, AuW, AuOut<1>)}, {}, 30000},
            {0xb6d680, tutsan_ray_through, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)), 0u; }, {AUF(cda7f0, AuYes, AuW, AuW, AuIn<3>, AuIn<3>, AuOut<1>), AU(b44910, AuAny, AuW), AU(b81f20, AuYes, AuW, AuW, AuW, AuOut<1>)}, {}, 30000},
            {0xb76560, tutsan_square, given_two, {AUC(40a090, AuAt<TUTSAN_LAND>), known, AU(8c0100, AuAny, AuW, AuOut<3>, AuW, AuW, AuW)}, {}, 20000},
            {0xb766d0, tutsan_square, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, void *))fn)(AU_SELF, a[0], a[1], arena<void>(0x100)), 0u; }, {AUC(40a090, AuAt<TUTSAN_LAND>), known, AU(8c0100, AuAny, AuW, AuOut<3>, AuW, AuW, AuW)}, {}, 20000},
            {0x70f4f0, [](Rng &r) { strewn_args(r, 0), au_floats(r, IC_SELF + 0x84, IC_SELF + 0x8c, 900); }, nothing, {AUC(402f70, AuAny), AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), AU(6ace50, AuAny, AuW)}, {}, 3000},
            {0xaa6280, [](Rng &r) { strewn_args(r, 0), au_floats(r, IC_SELF + 0x84, IC_SELF + 0x8c, 900); }, nothing, {AUC(402f70, AuAny), AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), AU(6ace50, AuAny, AuW)}, {}, 3000},
            {0x91a330, tutsan_shape, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0x417a20, (void *)&tutsan_sized<0x417a20>}, {0x46f560, (void *)&tutsan_sized<0x46f560>}}, {}, 20000},
            {0x91a4a0, tutsan_shape, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0x417a20, (void *)&tutsan_sized<0x417a20>}, {0x46f560, (void *)&tutsan_sized<0x46f560>}}, {}, 20000},
            {0xa11810, tutsan_heard, nothing, {all_there, {0x475180, (void *)rpj_chance}, AU(5a3350, AuAt<TUTSAN_A>, AuW, AuStr, AuW, AuW), AU(bd1880, AuAny, AuW), {0x47d160, (void *)tutsan_sound}, AU(ce4770, AuAny, AuW, AuW)}, {0x13422c0}, 20000},
            {0xa19140, tutsan_heard, nothing, {all_there, {0x475180, (void *)rpj_chance}, AU(5a3350, AuAt<TUTSAN_A>, AuW, AuStr, AuW, AuW), AU(bd1880, AuAny, AuW), {0x47d160, (void *)tutsan_sound}, AU(ce4770, AuAny, AuW, AuW)}, {0x13422c0}, 20000},
            {0x9da260, tutsan_words<0x1305808, 0x1305798, 0x12f935c>, [](void *fn) { return ((U(__fastcall *)(void *, U))fn)(arena<void>(0x100), *arena<U>(0x60)); }, {{0xbcdfc0, (void *)tutsan_alloc}, {0xbcf850, (void *)nb_text_from}, {0xbcf7d0, (void *)nb_text_from_wide}, {0xbd0490, (void *)nb_empty}}, {0x1305808, 0x1305798, 0x12f935c}, 10000},
            {0x9da430, tutsan_words<0x12fca10, 0x1300718, 0x13006c4>, [](void *fn) { return ((U(__fastcall *)(void *, U))fn)(arena<void>(0x100), *arena<U>(0x60)); }, {{0xbcdfc0, (void *)tutsan_alloc}, {0xbcf850, (void *)nb_text_from}, {0xbcf7d0, (void *)nb_text_from_wide}, {0xbd0490, (void *)nb_empty}}, {0x12fca10, 0x1300718, 0x13006c4}, 10000},
            {0x694e90, tutsan_piece, [](void *fn) { return ((void(__stdcall *)(void *, void *))fn)(arena<void>(0x100), arena<void>(0x120)), 0u; }, {AU(6930b0, AuAny, AuW, AuW), {0x691d80, (void *)tutsan_fits}}, TUTSAN_PIECES, 20000},
            {0x694fb0, tutsan_piece, [](void *fn) { return ((void(__stdcall *)(void *, void *))fn)(arena<void>(0x100), arena<void>(0x120)), 0u; }, {AU(6930b0, AuAny, AuW, AuW), {0x691d80, (void *)tutsan_fits}}, TUTSAN_PIECES, 20000},
            {0x695220, tutsan_words_in, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, void *, void *, void *, U, U, U, U, U, U, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x140), arena<void>(0x120), a[0], a[1], a[2], a[3], a[4], a[5], a[6]), 0u; }, {AU(6930b0, AuAny, AuW, AuW), {0x691d80, (void *)tutsan_fits}, AU(493860, AuAny, AuW, AuW)}, TUTSAN_PIECES, 30000},
            {0x6954f0, tutsan_words_along, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, void *, void *, void *, U, U, U, U, U, U, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x140), arena<void>(0x120), a[0], a[1], a[2], a[3], a[4], a[5], a[6]), 0u; }, {AU(6930b0, AuAny, AuW, AuW), {0x691d80, (void *)tutsan_fits}, AU(493860, AuAny, AuW, AuW)}, TUTSAN_PIECES, 30000},
            {0xa92360, tutsan_step, [](void *fn) { *arena<double>(0x68) = (double)((long double(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); return 0u; }, {AUC(a63450, AuAt<TUTSAN_CAMERA + 0x800>), AUC(40a090, AuAt<TUTSAN_LAND>), known, {0xcd79c0, (void *)tutsan_ray}, {0xcd7dc0, (void *)tutsan_on_page}}, {0x13429a8, 0x12f83f0, 0x13cdf88}, 40000},
            {0xa99c10, tutsan_step, [](void *fn) { *arena<double>(0x68) = (double)((long double(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); return 0u; }, {AUC(a63450, AuAt<TUTSAN_CAMERA + 0x800>), AUC(40a090, AuAt<TUTSAN_LAND>), known, {0xcd79c0, (void *)tutsan_ray}, {0xcd7dc0, (void *)tutsan_on_page}}, {0x13429a8, 0x12f83f0, 0x13cdf88}, 40000},
            {0xbf7200, tutsan_rings, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(void *, void *, void *, U, U, U, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x140), a[0], a[1], a[2], a[3]), 0u; }, {AU(bd6e10, AuAt<TUTSAN_A>, AuW), AUF(bf6ff0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW)}, {}, 20000},
            {0xbf73a0, tutsan_rings, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(void *, void *, void *, U, U, U, U, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x140), a[0], a[4], a[1], a[2], a[3]), 0u; }, {AU(bd6e10, AuAt<TUTSAN_A>, AuW), AUF(bf6ff0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW)}, {}, 20000},
            {0xbb7ea0, tutsan_turns, [](void *fn) { return ((U(__fastcall *)(void *, void *, void *, U))fn)(arena<void>(0x100), arena<void>(0x110), arena<void>(0x120), *arena<U>(0x60)); }, {{0xc2f650, (void *)tutsan_slow}}, {}, 60000},
            {0xbb8000, tutsan_turns, [](void *fn) { return ((U(__fastcall *)(void *, void *, void *, U))fn)(arena<void>(0x100), arena<void>(0x110), arena<void>(0x120), *arena<U>(0x60)); }, {{0xc2f650, (void *)tutsan_slow}}, {}, 60000},
        });
    }
#endif
