// More pairs of functions that do the same for two kinds of things (forever/src/rewrite/repeats_zzzzzzzzzh.cpp).
#if EQUIV_PART == 1
enum : U { WOUNDWORT_A = 0x14000, WOUNDWORT_B = 0x14800, WOUNDWORT_C = 0x15000, WOUNDWORT_D = 0x15800, WOUNDWORT_E = 0x16000, WOUNDWORT_F = 0x17000 };
static void *__cdecl woundwort_alloc(U size) { return dev_next() % 6 ? re_alloc(size) : (dev_note(0xbcdfc0, size), nullptr); }
static void *__cdecl woundwort_many(U size) { return dev_note(0xbcdfd0, size), re_alloc(size); }
static U woundwort_text(Rng &r, U at) {   // a text of a few letters, where the test has put it
    const U length = (U)r.range(0, 5);
    U *const text = arena<U>(at);
    text[0] = (U)r.range(1, 3), text[1] = length, text[2] = 8, text[3] = ic_p(at + 0x10);
    return ic_p(at);
}
// rows one after the other: `many` of them at `at`, each of `its` things from `things` on, SIZE apart
static void woundwort_list(U head, U at, int many, U things, U size) {   // (the head's two markers as well)
    U *const all = arena<U>(head);
    U before = ic_p(head);
    all[0] = ic_p(head + 0xc), all[1] = 0, all[2] = 0, all[3] = 0, all[5] = 0;
    for (int k = 0; k < many; k++) {
        U *const row = arena<U>(at + (U)k * 0x10);
        *(U *)(uintptr_t)before = ic_p(at + (U)k * 0x10), row[0] = ic_p(head + 0xc), row[1] = before, row[2] = ic_p(things + (U)k * size), before = ic_p(at + (U)k * 0x10);
    }
    all[4] = before;
}
// an effect's object
static void *__thiscall woundwort_pooled(U pool, U four, U size) { return h6_note<0xca1eb0>(pool, four, size), re_alloc(size); }
static void woundwort_effect(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x2c) = 0x8000, rpv_global(0x13e3318) = ic_p(WOUNDWORT_F), woundwort_list(WOUNDWORT_A + 0x28, WOUNDWORT_A + 0x100, r.range(0, 3), WOUNDWORT_B, 0x40);
    *arena<U>(WOUNDWORT_A + 0x24) = r.range(0, 2) ? ic_p(WOUNDWORT_C) : 0;
    for (U k = 0; k < 3; k++) {
        const U its = WOUNDWORT_B + k * 0x40, length = (U)r.range(0, 9);
        *arena<U>(its + 0x10) = ic_p(its + 0x20), *arena<uint8_t>(its + 0x20 + length) = 0, *arena<U>(its + 0x14) = r.range(0, 2) ? ic_p(WOUNDWORT_D + k * 8) : 0;
        for (U i = 0; i < length; i++) *arena<uint8_t>(its + 0x20 + i) = (uint8_t)r.range(1, 255);
    }
}
// an object from its parts
static U __thiscall woundwort_parts(U self, U a, U b, U *to) {
    h6_note<0xbd70b0>(self, a, b, (U)(uintptr_t)to);
    const U many = *arena<U>(0x80);
    if (!to) return many;
    for (U i = 0; i < many; i++) { dev_note(0xbd70b1, to[i]); if (dev_next() % 2) to[i] = dev_next(); }
    return dev_next() % 2 ? many : dev_next() % 9;
}
static void woundwort_of_parts(Rng &r) { strewn_args(r, 2), rc_noise(r, 0x8000, 0x8200), *arena<U>(0x2c) = 0x8000, *arena<U>(0x80) = (U)r.range(0, 7); }
// stretches of a buffer
static U __stdcall woundwort_lock(U self, U from, U length, U *to, U how) {
    h6_note<0x7004282>(self, from, length, how);
    const U which = dev_next() % 6;
    return *to = dev_next(), which == 0 ? 0x88760827 : which == 1 ? dev_next() | 1 : 0;
}
static U __stdcall woundwort_unlock(U self) { return dev_note(7004283, self), dev_next(); }
static void woundwort_buffer(Rng &r) {
    strewn_args(r, 0), ic_self(4) = ic_p(WOUNDWORT_B), rpq_table(WOUNDWORT_B, swift_table(0), {{0x2c, (void *)woundwort_lock}, {0x30, (void *)woundwort_unlock}});
    *arena<uint16_t>(IC_SELF + 0xc) = (uint16_t)r.range(0, 1), *arena<uint16_t>(IC_SELF + 0xe) = (uint16_t)r.range(0, 2), ic_self(0x20) = r.range(0, 9) ? ic_p(WOUNDWORT_A) : 0;
    const int many = r.range(1, 5);
    for (int k = 0; k < many; k++) {
        U *const one = arena<U>(WOUNDWORT_A + (U)k * 0x20);
        one[2] = r.range(0, 1) ? (U)r.range(1, 40) : 0, one[3] = (U)r.range(0, 5000), one[4] = (U)r.range(0, 900), one[6] = k + 1 < many ? ic_p(WOUNDWORT_A + (U)k * 0x20 + 0x20) : 0;
    }
    rpv_global(0x13d3178) = r.range(0, 1) ? r.next() : r.next() & 0xffffu, rpv_global(0x13d3220) = 0, rpv_global(0x13d321c) = 0;
}
// what guests have left
static void woundwort_guests(Rng &r) {
    strewn_args(r, 0), rpv_global(0x130654c) = 0, rpv_global(0x130694c) = 1, betony_class<0x10e00>(r, 0x15000, 0, {}, 1), ic_self(8) = (U)r.range(-1, 5), ic_self(0x20) = ic_p(WOUNDWORT_A);
    for (U k = 0; k < 5; k++) {
        const U its = 0x15000 + k * 0x500;
        *arena<U>(its) = ic_p(swift_table(0)), *arena<U>(WOUNDWORT_A + 4 + k * 0x14) = ic_p(0x1c200 + k * 0x40), *arena<U>(0x1c20c + k * 0x40) = ic_p(its), swift_ref(r, its, 0x330, ic_p(WOUNDWORT_B + k * 0x10), 1, k);
        *arena<float>(its + 0x428) = r.real(-0.2f, 1.3f), *arena<float>(its + 0x42c) = r.real(-0.2f, 1.3f);
    }
}
// those a name begins
static void woundwort_names(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, apt_byte(r, IC_SELF + 0xa4, 4), ic_self(0x84) = r.range(0, 9) ? ic_p(WOUNDWORT_A) : 0, *arena<U>(WOUNDWORT_A + 8) = ic_p(WOUNDWORT_B);
    woundwort_list(WOUNDWORT_B + 0x24, WOUNDWORT_A + 0x100, r.range(0, 4), WOUNDWORT_C, 8), *arena<U>(0x120) = woundwort_text(r, WOUNDWORT_D);
    for (U k = 0; k < 4; k++) *arena<U>(WOUNDWORT_C + k * 8) = (U)r.range(1, 4), *arena<U>(WOUNDWORT_C + k * 8 + 4) = woundwort_text(r, WOUNDWORT_E + k * 0x40);
}
// room in a buffer
template <U AT> static U __stdcall woundwort_made(U device, U size, U how, U format, U pool, U *to, U shared) { return h6_note<AT>(device, size, how, format, pool, shared), *to = dev_next(), dev_next() % 5 ? 0 : dev_next() | 1; }
template <U HEAD> static void woundwort_room(Rng &r) {
    strewn_args(r, 2), *arena<U>(0x2c) = 0x8000, ic_self(4) = ic_p(WOUNDWORT_C), *arena<U>(WOUNDWORT_C + 0x24c) = ic_p(WOUNDWORT_D), woundwort_list(IC_SELF + HEAD, WOUNDWORT_A, r.range(0, 3), WOUNDWORT_B, 0x40);
    rpq_table(WOUNDWORT_D, swift_table(0), {{0x68, (void *)&woundwort_made<7004284>}, {0x6c, (void *)&woundwort_made<7004285>}});
    arena<U>(0x60)[0] = (U)r.range(0, 60000), arena<U>(0x60)[1] = (U)r.range(0, 90);
    if (!r.range(0, 9)) arena<U>(0x60)[0] = 0x8000, arena<U>(0x60)[1] = 0x20u << r.range(0, 2);
}
// what an attribute is read by
static U __thiscall woundwort_field(U *self, const char *name, const char *as, U size, U place) { h6_note<0x8088c0>((U)(uintptr_t)self, size, place), ra_letters(0x8088c0, name), ra_letters(0x8088c0, as); return *self = 0, (U)(uintptr_t)self; }
// a bone's point
template <U AT> static U __thiscall woundwort_point(U self, float *to, U thing, U which) { h6_note<AT>(self, thing, which); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return (U)(uintptr_t)to; }
static void woundwort_bone(Rng &r) {
    strewn_args(r, 0), ic_self(4) = ic_p(WOUNDWORT_C), ic_self(0xc) = ic_p(WOUNDWORT_D), ic_self(0x18) = ic_p(WOUNDWORT_A), au_floats(r, WOUNDWORT_A, WOUNDWORT_A + 0x40, 2), *arena<float>(WOUNDWORT_C + 0xe8) = r.range(0, 5) ? r.real(0, 5) : r.range(0, 1) ? 0 : -1.0f;
}
// a queue's rides
static U __thiscall woundwort_path(U self, const U *place, U a) { h6_note<0x71b370>(self, place[0], place[1], place[2], a); return dev_next() % 4 ? ic_p(IC_SELF) : dev_next(); }
static void woundwort_rides(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = (U)r.range(-1, 4), *arena<U>(0x64) = r.range(0, 9) != 0;
    const U first = (U)r.range(0, 2);
    rpv_global(0x130b49c) = ic_p(WOUNDWORT_A), rpv_global(0x130b4a0) = 5, rpv_global(0x130b4ac) = (U)r.range(5, 14), rpv_global(0x130b4b4) = first, rpv_global(0x130b4b8) = first + (U)r.range(0, 4);
    for (U k = 0; k < 7; k++) {
        const U its = 0x15000 + k * 0x200, seats = WOUNDWORT_F + k * 0x200;
        *arena<U>(WOUNDWORT_A + k * 4) = r.range(0, 5) ? ic_p(its) : 0, au_floats(r, its + 0x120, its + 0x12c, 99), *arena<U>(its + 0x64) = ic_p(seats), *arena<U>(its + 0x68) = (U)r.range(0, 4);
        for (U i = 0; i < 4; i++) *arena<U>(seats + i * 0x60 + 0x44) = ic_p(WOUNDWORT_B + i * 0x10 + k * 0x40), *arena<U>(WOUNDWORT_B + i * 0x10 + k * 0x40 + 0xc) = r.range(0, 2) ? 0 : r.next();
    }
}
#define WOUNDWORT_RIDES {0x130b49c, 0x130b4a0, 0x130b4ac, 0x130b4b4, 0x130b4b8}
// squares as a picture
static void woundwort_squares(Rng &r) {
    strewn_args(r, 0), *arena<U>(WOUNDWORT_F + 0x2c) = r.next(), *arena<U>(WOUNDWORT_F + 0x54) = ic_p(WOUNDWORT_F + 0x100), *arena<uint8_t>(WOUNDWORT_F + 0x104) = (uint8_t)r.range(1, 12), *arena<U>(WOUNDWORT_F + 0x124) = ic_p(WOUNDWORT_C);
    *arena<uint8_t>(IC_SELF + 0x14) = (uint8_t)r.range(0, 4), *arena<uint8_t>(IC_SELF + 0x15) = (uint8_t)r.range(0, 7), *arena<U>(0x60) = (U)r.range(0, 12);
    for (U k = 0; k < 8; k++) *arena<uint8_t>(IC_SELF + 0x16 + k) = (uint8_t)r.range(0, 9), *arena<uint8_t>(IC_SELF + 0x116 + k) = (uint8_t)r.range(0, 11);
}
// rows put in order
template <U AT> static int __fastcall woundwort_compared(U by, U is_down, U how, U one, U other) { h6_note<AT>(by, is_down & 0xff, how, one, other); const int its = (int)(one & 15) - (int)(other & 15); return is_down & 1 ? -its : its; }
template <U ROWS> static void woundwort_rows(Rng &r) { strewn_args(r, 5), ic_self(ROWS) = ic_p(WOUNDWORT_A), arena<U>(0x60)[0] = (U)r.range(0, 3), arena<U>(0x60)[1] = (U)r.range(0, 14); }
// what the mouse does
static U __thiscall woundwort_next(U self, float *to, U a, U where, U before) {
    h6_note<0x7004286>(self, a, where, before);
    for (U k = 0; k < 4; k++) to[k] = rpx_float();
    return dev_next() % 5 ? ic_p(dev_next() % 2 ? WOUNDWORT_A : WOUNDWORT_B) : 0;
}
static void woundwort_mouse(Rng &r) {
    strewn_args(r, 3), au_floats(r, 0x100, 0x108, 200);
    rpq_table(IC_SELF, swift_table(0), {{0x74, (void *)woundwort_next}, AUV(0x14, 7004287, AuNo, AuW, AuW, AuW, AuW), AUV(0x24, 7004288, AuNo, AuW, AuW, AuW, AuW), AUV(0xd4, 7004289, AuAny, AuW, AuW, AuW, AuW), AUV(0xdc, 7004290, AuAny, AuW, AuW, AuW, AuW),
                                        AUV(0x18, 7004291, AuNo, AuW, AuW, AuW), AUV(0x1c, 7004292, AuNo, AuW, AuW, AuW), AUV(0xe4, 7004293, AuAny, AuW, AuW, AuW), AUV(0xe8, 7004294, AuAny, AuW, AuW, AuW)});
    for (U at : {WOUNDWORT_A, WOUNDWORT_B}) rpq_table(at, swift_table(1), {AUV(0x50, 7004295, AuNo, AuW, AuIn<4>, AuIn<2>, AuW), AUV(0x60, 7004296, AuNo, AuW, AuIn<4>, AuIn<2>, AuW), AUV(0x54, 7004297, AuNo, AuW, AuIn<4>, AuIn<2>), AUV(0x58, 7004298, AuNo, AuW, AuIn<4>, AuIn<2>)});
}
// shapes in one colour
static void woundwort_shapes(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(WOUNDWORT_C), ic_self(0) = ic_p(WOUNDWORT_A), ic_self(4) = (U)r.range(-1, 4), ic_self(8) = ic_p(WOUNDWORT_B), rpv_global(0x130bb34) = r.next(), rpv_global(0x130bb08) = r.next();
    for (U k = 0; k < 4; k++) *arena<U>(WOUNDWORT_A + k * 4) = ic_p(WOUNDWORT_D + k * 0x20);
    rpq_table(WOUNDWORT_C, swift_table(0), {AUV(0xb8, 7004299, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7004300, AuAny, AuW, AuW, AuW), AUV(0x44, 7004301, AuAny, AuW, AuW)});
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
            {0xc0eab0, woundwort_effect, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(WOUNDWORT_A), *arena<U>(0x60)); }, {{0xca1eb0, (void *)woundwort_pooled}, AU(c0d530, AuAny, AuW, AuW), AU(c0d640, AuAny, AuW, AuW, AuW)}, {0x13e3318}, 20000},
            {0xc109c0, woundwort_effect, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(WOUNDWORT_A)); }, {{0xca1eb0, (void *)woundwort_pooled}, AU(c102d0, AuAny, AuW, AuW), AU(c0d640, AuAny, AuW, AuW, AuW)}, {0x13e3318}, 20000},
#define WOUNDWORT_PARTS(at, maker) {0x##at, woundwort_of_parts, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {{0xbcdfc0, (void *)woundwort_alloc}, {0xbcdfd0, (void *)woundwort_many}, AUC(bce010, AuAny, AuW), {0xbd70b0, (void *)woundwort_parts}, AU(maker, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 10000}
            WOUNDWORT_PARTS(c6fc70, c05bc0), WOUNDWORT_PARTS(c751b0, c73a70), WOUNDWORT_PARTS(c96610, c934b0),
            {0xbe9630, woundwort_buffer, nothing, {AUC(ddf260, AuAny, AuW, AuW, AuW), AU(be9590, AuAny, AuW, AuW)}, {0x13d3178, 0x13d3220, 0x13d321c}, 30000},
            {0xbfd310, woundwort_buffer, nothing, {AUC(ddf260, AuAny, AuW, AuW, AuW), AU(bfd270, AuAny, AuW, AuW)}, {0x13d3178, 0x13d3220, 0x13d321c}, 30000},
            {0x77db50, woundwort_guests, [](void *fn) { *arena<double>(0x68) = (double)((long double(__fastcall *)(void *))fn)(AU_SELF); return 0u; }, {AU(7837d0, AuNo, AuW, AuW, AuW)}, {0x130654c, 0x130694c}, 20000},
            {0x77dc70, woundwort_guests, [](void *fn) { *arena<double>(0x68) = (double)((long double(__fastcall *)(void *))fn)(AU_SELF); return 0u; }, {AU(7837d0, AuNo, AuW, AuW, AuW)}, {0x130654c, 0x130694c}, 20000},
            {0xa1e410, woundwort_names, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0xbd0810, (void *)due_part}, {0xbce970, (void *)due_compared}, AU(a1e060, AuAny, AuW, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 20000},
            {0xa1e530, woundwort_names, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0xbd0810, (void *)due_part}, {0xbce970, (void *)due_compared}, AU(a1e060, AuAny, AuW, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 20000},
            {0xbeb270, woundwort_room<0x1bc>, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {all_there, AU(bea3b0, AuNoneMostly, AuW, AuW, AuW), AU(bea2d0, AuFirst, AuW, AuW, AuW)}, {}, 20000},
            {0xbfec60, woundwort_room<0x3c>, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {all_there, AU(bfdfd0, AuNoneMostly, AuW, AuW, AuW), AU(bfdef0, AuFirst, AuW, AuW, AuW)}, {}, 20000},
            {0x7fd5b0, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000; }, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {{0xbcdfc0, (void *)woundwort_alloc}, AU(808700, AuAny, AuW), {0x8088c0, (void *)woundwort_field}, AU(8087e0, AuAny, AuW, AuW)}, {}, 3000},
            {0x7ff060, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000; }, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {{0xbcdfc0, (void *)woundwort_alloc}, AU(808700, AuAny, AuW), {0x8088c0, (void *)woundwort_field}, AU(8087e0, AuAny, AuW, AuW)}, {}, 3000},
            {0xca38d0, woundwort_bone, nothing, {{0xc5abc0, (void *)&woundwort_point<0xc5abc0>}, AU(c213b0, AuAny, AuW, AuIn<3>, AuW, AuW)}, {}, 30000},
            {0xca3c10, woundwort_bone, nothing, {{0xc5b220, (void *)&woundwort_point<0xc5b220>}, AU(c213b0, AuAny, AuW, AuIn<3>, AuW, AuW)}, {}, 30000},
            {0x81d4a0, woundwort_rides, [](void *fn) { return ((U(__fastcall *)(void *, U))fn)(*arena<U>(0x64) ? AU_SELF : nullptr, *arena<U>(0x60)); }, {AU(833850, AuFirst, AuW), AUC(40a010, AuAny), {0x71b370, (void *)woundwort_path}}, WOUNDWORT_RIDES, 30000},
            {0x81d5c0, woundwort_rides, [](void *fn) { return ((U(__fastcall *)(void *, U))fn)(*arena<U>(0x64) ? AU_SELF : nullptr, *arena<U>(0x60)); }, {AU(833850, AuFirst, AuW), AUC(40a010, AuAny), {0x71b370, (void *)woundwort_path}}, WOUNDWORT_RIDES, 30000},
#define WOUNDWORT_PICTURE(at) {0x##at, woundwort_squares, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(WOUNDWORT_A), *arena<U>(0x60)), 0u; }, {AUC(40a090, AuAt<WOUNDWORT_F>), known}, {}, 20000}
            WOUNDWORT_PICTURE(703320), WOUNDWORT_PICTURE(703400), WOUNDWORT_PICTURE(7035d0),
#define WOUNDWORT_WINDOW(at) {0x##at, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000; }, nothing, {{0xbcdfc0, (void *)woundwort_alloc}, AU(65fb30, AuFirst, AuW, AuW), AU(6a2620, AuFirst, AuW, AuW, AuW, AuW, AuW), called, ref_gone, AU(bd14e0, AuAny, AuW, AuX), AU(67b4b0, AuAny, AuW, AuW, AuW), AU(67a8a0, AuAny, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW)}, {}, 3000}
            WOUNDWORT_WINDOW(9db1c0), WOUNDWORT_WINDOW(a5c090),
#define WOUNDWORT_SORTED(at, rows, compared) {0x##at, woundwort_rows<rows>, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; }, {{0x##compared, (void *)&woundwort_compared<0x##compared>}}, {}, 20000}
            WOUNDWORT_SORTED(4c9f20, 0x174, 4cc090), WOUNDWORT_SORTED(788030, 0x180, 78a210),
#define WOUNDWORT_TOLD(at) {0x##at, woundwort_mouse, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, void *, U))fn)(AU_SELF, a[0], arena<void>(0x100), a[1]) & 0xff; }, {AU(be7780, AuYes, AuIn<4>, AuIn<2>)}, {}, 30000}
            WOUNDWORT_TOLD(c5f020), WOUNDWORT_TOLD(c5f260),
#define WOUNDWORT_OVER(at) {0x##at, woundwort_mouse, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, void *))fn)(AU_SELF, a[0], arena<void>(0x100)) & 0xff; }, {AU(be7780, AuYes, AuIn<4>, AuIn<2>)}, {}, 30000}
            WOUNDWORT_OVER(c5ec10), WOUNDWORT_OVER(c5ed20),
            {0xcf1080, woundwort_shapes, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x180)), 0u; }, {AU(5bab50, AuAny, AuW, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX), AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x130bb34, 0x130bb08}, 10000},
            {0xcf1190, woundwort_shapes, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x180)), 0u; }, {AU(8c8a70, AuAny, AuW, AuIn<1>, AuIn<1>, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX), AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x130bb34, 0x130bb08}, 10000},
        });
    }
#endif
