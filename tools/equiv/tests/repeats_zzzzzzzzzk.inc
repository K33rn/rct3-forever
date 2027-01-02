// One more lot of pairs of functions that do the same for two kinds of things (forever/src/rewrite/repeats_zzzzzzzzzk.cpp).
#if EQUIV_PART == 1
enum : U { GROMWELL_A = 0x14000, GROMWELL_B = 0x14800, GROMWELL_C = 0x15000, GROMWELL_D = 0x15800, GROMWELL_E = 0x16000, GROMWELL_F = 0x17000 };
static void *__cdecl gromwell_alloc(U size) { return dev_next() % 6 ? re_alloc(size) : (dev_note(0xbcdfc0, size), nullptr); }
static void *__cdecl gromwell_many(U size) { return dev_note(0xbcdfd0, size), re_alloc(size); }
static U gromwell_text(Rng &r, U at, bool is_narrow = false) {   // a text of a few letters, where the test has put it
    U *const text = arena<U>(at);
    const U length = (U)r.range(0, 5);
    text[0] = (U)r.range(1, 3), text[1] = length, text[2] = length + (U)r.range(0, 2), text[3] = ic_p(at + 0x10);
    for (U k = 0; k < 8; k++) {
        const U letter = k < length ? r.range(0, 9) ? (U)r.range('a', 'e') : 0 : r.range(0, 1) ? 0 : 'z';
        if (is_narrow) *arena<uint8_t>(at + 0x10 + k) = (uint8_t)letter;
        else *arena<uint16_t>(at + 0x10 + k * 2) = (uint16_t)letter;
    }
    return ic_p(at);
}
static void __thiscall gromwell_room(U **text, U room) { dev_note(0xbcffe0, room), (*text)[2] = room + 1; }
static U *__thiscall gromwell_copied(U *self, const void *from, U n) { dev_note(0xbcf710, n), dev_note(0xbcf710, h6_at(from)); for (U k = 0; k < 8; k++) *arena<U>(0x17800 + k * 4) = dev_next(); return self[0] = 1, self[1] = n, self[2] = n + dev_next() % 2, self[3] = ic_p(0x17800), self; }
static int __cdecl gromwell_printed(char *to, const char *how, U low, U high) { ra_letters(0xddcdb5, how), dev_note(0xddcdb5, low), dev_note(0xddcdb5, high); for (U k = 0; k < 6; k++) to[k] = (char)('a' + dev_next() % 26); return to[6] = 0, 6; }
static int __cdecl gromwell_printed_one(char *to, const char *how, U low) { ra_letters(0xddcdb5, how), dev_note(0xddcdb5, low); for (U k = 0; k < 6; k++) to[k] = (char)('a' + dev_next() % 26); return to[6] = 0, 6; }
static int __cdecl gromwell_compared(const char *one, const char *other) { ra_letters(0xde22df, one), ra_letters(0xde22df, other); return dev_next() % 6 ? (int)dev_next() | 1 : 0; }
template <U AT> static const char *__fastcall gromwell_name(U which) { dev_note(AT, which); char *const to = arena<char>(0x17900); for (U k = 0; k < 3; k++) to[k] = (char)('a' + dev_next() % 5); return to[3] = 0, to; }
// (they leave edx alone, which their callers count on)
#define GROMWELL_NAME_KEPT(at) static void *const gromwell_name_of_##at __asm__("gromwell_name_of_" #at) __attribute__((used)) = (void *)&gromwell_name<0x##at>; __attribute__((naked)) static void gromwell_name_##at() { __asm__("pushl %edx\n\tcall *gromwell_name_of_" #at "\n\tpopl %edx\n\tret"); }
GROMWELL_NAME_KEPT(bb5600)
GROMWELL_NAME_KEPT(bc4da0)
// room for two
static U *__thiscall gromwell_size(U self, float *to) { h6_note<7004321>(self); return to[0] = rpx_float(), to[1] = rpx_float(), (U *)to; }
static void gromwell_two(Rng &r) {
    strewn_args(r, 0), ic_self(0xf0) = ic_p(GROMWELL_A), rpq_table(GROMWELL_A, swift_table(0), {{0x20, (void *)gromwell_size}});
    for (U k = 0; k < 2; k++) {
        const U its = GROMWELL_B + k * 0x200;
        ic_self(k ? 0xf4 : 0xe8) = ic_p(its), *arena<U>(its + 0xcc) = ic_p(its + 0x100), *arena<U>(its + 0x10c) = ic_p(its + 0x140), *arena<float>(its + 0x148) = r.real(-50, 120), *arena<float>(its + 0x14c) = r.real(-50, 120);
    }
}
// a queue
template <U INSIDE> static void gromwell_queue(Rng &r) { strewn_args(r, 0), *arena<U>(0x60) = (r.next() & ~0xffu) | (U)r.range(0, 1), rpq_table(IC_SELF + INSIDE, swift_table(0), {AUV(0x3c, 7004322, AuNo, AuW), AUV(0x54, 7004323, AuMaybe<GROMWELL_A>, AuW)}); }
template <U INSIDE> static U __thiscall gromwell_first_of(U self) { h6_note<0x79f770>(self); return ic_p(dev_next() % 2 ? IC_SELF + INSIDE : GROMWELL_A); }
// tables
static U __fastcall gromwell_prime(U many) { dev_note(0xc478d0, many); return many + dev_next() % 3; }
static void gromwell_table(Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(0x60) = (U)r.range(0, 9); for (U k = 0; k < 0x80; k++) *arena<U>(0x8000 + k * 4) = r.next(); }
// things by name in a list
template <U LIST> static void gromwell_named(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rpv_global(LIST) = r.range(0, 2) ? ic_p(GROMWELL_A) : 0, *arena<U>(0x100) = gromwell_text(r, GROMWELL_C);
    *arena<U>(GROMWELL_A + 0x10) = ic_p(GROMWELL_B), *arena<U>(GROMWELL_B) = ic_p(GROMWELL_A + 0xc);
}
// lamps
static void gromwell_lamps(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(GROMWELL_A), ic_self(0) = ic_p(GROMWELL_B), ic_self(4) = (U)r.range(-1, 6), rpq_table(GROMWELL_A, swift_table(0), {AUV(0x14, 7004324, AuUpTo<7>, AuW, AuW), AUV(0x88, 7004325, AuAny, AuW, AuW, AuW), AUV(0x8c, 7004326, AuAny, AuW, AuW, AuW)});
    for (U k = 0; k < 6; k++) apt_byte(r, GROMWELL_B + k * 0x90 + 0x80, 1), apt_byte(r, GROMWELL_B + k * 0x90 + 0x82, 1);
}
static void gromwell_setting(Rng &r) { strewn_args(r, 0), ic_self(4) = ic_p(GROMWELL_A), *arena<U>(0x60) = (U)r.range(1, 20); }
template <U AT> static U __thiscall gromwell_choice(U self, const U *choice) {
    const uint8_t *const flags = (const uint8_t *)&choice[1];
    return h6_note<AT>(self, choice[0], flags[0], flags[1], choice[2], choice[3], choice[4] == (U)(uintptr_t)choice), dev_next();
}
static U __fastcall gromwell_choice_gone(const U *choice) { return dev_note(0xa1b2a0, choice[0]), dev_next(); }
static void gromwell_corner(Rng &r) { strewn_args(r, 2), *arena<U>(0x60) = (U)r.range(0, 9), ic_self(4) = ic_p(GROMWELL_A), *arena<U>(GROMWELL_A) = (U)r.range(1, 9), *arena<U>(GROMWELL_A + 4) = ic_p(GROMWELL_B), au_floats(r, GROMWELL_B, GROMWELL_B + 0x200, 9), au_floats(r, IC_SELF + 0x10, IC_SELF + 0x50, 2); }
// read from a stream
static U __thiscall gromwell_bytes(U self, U *to, U many) { h6_note<0x809210>(self, many); return to[0] = dev_next(), to[1] = dev_next(), dev_next(); }
static uint64_t __thiscall gromwell_known(U self, U low, U high) { h6_note<0x808840>(self, low, high); const U one = dev_next(); return (uint64_t)dev_next() << 32 | one; }
static void gromwell_stream(Rng &r) {
    strewn_args(r, 2), ic_self(0) = r.range(0, 3) ? ic_p(GROMWELL_A) : 0, *arena<U>(GROMWELL_A + 0x1c) = (U)(uintptr_t)(void *)&au_fast<7004327, AuAny, AuW, AuW>, *arena<U>(GROMWELL_A + 0x38) = (U)(uintptr_t)(void *)&au_this<7004328, AuAny, AuW, AuW, AuW>;
    ic_self(4) = ic_p(GROMWELL_B), ic_self(8) = (U)r.range(-1, 4);
    const int from = r.range(0, 99);
    U *const stream = arena<U>(0x100);
    stream[1] = (U)(from + r.range(-2, 9)), stream[2] = (U)from, stream[3] = (U)(from + r.range(0, 24));
    for (U k = 0; k < 4; k++) *arena<U>(GROMWELL_B + k * 4) = ic_p(GROMWELL_C + k * 0x10), rpq_table(GROMWELL_C + k * 0x10, swift_table(k), {AUV(4, 7004329, AuAny, AuW, AuW, AuW, AuW)});
}
template <U OWN> static void gromwell_maker(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(GROMWELL_A) : 0, rpv_global(OWN) = ic_p(GROMWELL_B);
    for (U at : {GROMWELL_A, GROMWELL_B}) apt_byte(r, at + 4, 1), rpq_table(at, swift_table(0), {AUV(4, 7004330, AuAny, AuW)});
}
static void gromwell_said(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13e3318) = ic_p(GROMWELL_A), ic_self(0x10) = r.range(0, 3) ? ic_p(GROMWELL_B) : 0;
    for (U k = 0; k < 2; k++) ic_self(0x14 + k * 4) = r.range(0, 3) ? ic_p(GROMWELL_C + k * 0x10) : 0, *arena<uint16_t>(GROMWELL_C + k * 0x10) = (uint16_t)r.range(1, 3);
}
template <bool IS_NARROW> static void gromwell_letter(Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, ic_self(0) = gromwell_text(r, GROMWELL_A, IS_NARROW), *arena<U>(0x60) = (U)r.range(0, 7); }
static float __thiscall gromwell_strength(U self, U which) { h6_note<0xc637c0>(self, which); return rpx_float(); }
static void gromwell_pose(Rng &r) {
    strewn_args(r, 2), ic_self(0xe0) = ic_p(GROMWELL_A), ic_self(0xe4) = ic_p(GROMWELL_B), rpq_table(GROMWELL_B, swift_table(0), {AUV(0xbc, 7004331, AuAny, AuW, AuW)});
    const U many = (U)r.range(0, 4);
    *arena<U>(GROMWELL_A + 0xb0) = ic_p(GROMWELL_C);
    for (U k = 0; k < 5; k++) *arena<U>(GROMWELL_C + k * 0x10) = k < many ? ic_p(GROMWELL_C + k * 0x10 + 0x10) : 0;
}
static void gromwell_opened(Rng &r) { strewn_args(r, 1), *arena<U>(0x2c) = 0x8000, ic_self(0x18) = r.range(0, 1) ? ic_p(GROMWELL_A) : 0; }
static void gromwell_backing(Rng &r) { strewn_args(r, 0), au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 300), rpv_global(0x12fa7b4) = r.next(); }
static void gromwell_links(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, ic_self(0x14) = r.range(0, 1) ? ic_p(GROMWELL_B) : 0;
    for (U k = 0; k < 4; k++) *arena<U>(GROMWELL_A + k * 0x10) = ic_p(GROMWELL_A + (k + 1) % 4 * 0x10), *arena<U>(GROMWELL_A + k * 0x10 + 4) = ic_p(GROMWELL_A + (k + 3) % 4 * 0x10);
    ic_self(0) = ic_p(GROMWELL_A), ic_self(4) = ic_p(GROMWELL_A + 0x30), *arena<U>(0x60) = r.range(0, 4) ? ic_p(GROMWELL_A + (U)r.range(0, 3) * 0x10) : 0;
}
static void gromwell_units(Rng &r) { strewn_args(r, 0), rpv_global(0x10ee248) = (U)r.range(0, 3), *arena<float>(0x60) = r.real(-99, 99); }
static U __stdcall gromwell_lock(U its, U from, U many, U *to, U how) { return h6_note<7004332>(its, from, many, *to, how), *to = dev_next(), dev_next() % 3 ? 0 : dev_next() % 2 ? 0x88760827 : dev_next() | 1; }
static void gromwell_buffer(Rng &r) { strewn_args(r, 0), ic_self(4) = ic_p(GROMWELL_A), apt_byte(r, IC_SELF + 0x24, 1), rpv_global(0x13d321c) = r.next(), rpq_table(GROMWELL_A, swift_table(0), {{0x2c, (void *)gromwell_lock}}); }
static void gromwell_alike(Rng &r) { strewn_args(r, 1), ic_self(0) = ic_p(GROMWELL_A), *arena<U>(0x100) = ic_p(GROMWELL_B), *arena<U>(GROMWELL_A + 0x10) = (U)r.range(0x1c, 0x20), *arena<U>(GROMWELL_A + 0x18) = r.range(0, 1) ? r.next() : r.next() & ~0x2000000u; }
template <U WHERE> static void gromwell_path(Rng &r) {
    strewn_args(r, 0), rpv_global(0x1310ef8) = ic_p(GROMWELL_A), *arena<U>(0x60) = (U)r.range(0, 1), ic_self(WHERE) = (U)r.range(0, 1);
    *arena<float>(0x64) = (float)r.range(0, 2) / 2, *arena<float>(IC_SELF + 0xb4) = (float)r.range(0, 2) / 2;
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
            {0x67ec90, gromwell_two, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); }, {}, {}, 30000},
            {0x6abbd0, gromwell_two, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); }, {}, {}, 30000},
#define GROMWELL_WHICH(at, name) {0x##at, [](Rng &r) { strewn_args(r, 0), ic_self(0) = gromwell_text(r, GROMWELL_A); }, nothing, {{0xbcffe0, (void *)gromwell_room}, {0x##name, (void *)gromwell_name_##name}, {0xde22df, (void *)gromwell_compared}}, {}, 10000}
            GROMWELL_WHICH(bb5a60, bb5600), GROMWELL_WHICH(bc6940, bc4da0),
#define GROMWELL_QUEUE(at, in) {0x##at, gromwell_queue<in>, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, {AUC(4de160, AuAny), {0x79f770, (void *)&gromwell_first_of<in>}, AU(79dff0, AuYes, AuW, AuW), AU(79de70, AuAny, AuW, AuW), AU(7a0b50, AuAny, AuW, AuW), AUF(7a2230, AuAny, AuW, AuW, AuW)}, {}, 20000}
            GROMWELL_QUEUE(4c3670, 0x140), GROMWELL_QUEUE(ba9390, 0x40),
#define GROMWELL_TABLE(at, size) {0x##at, gromwell_table, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {{0x##size, (void *)gromwell_prime}, {0xbcdfd0, (void *)gromwell_many}}, {}, 5000}
            GROMWELL_TABLE(bd74d0, bd6620), GROMWELL_TABLE(c48950, c478d0), GROMWELL_TABLE(c48a50, c47920),
#define GROMWELL_ANEW(at, size) {0x##at, gromwell_table, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {{0x##size, (void *)gromwell_prime}, {0xbcdfd0, (void *)gromwell_many}, AUC(bce010, AuAny, AuW)}, {}, 5000}
            GROMWELL_ANEW(c489c0, c478d0), GROMWELL_ANEW(c48ac0, c47920),
#define GROMWELL_NAMED(at, list) {0x##at, gromwell_named<list>, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); }, {{0xbcdfc0, (void *)re_alloc}}, {list}, 5000}
            GROMWELL_NAMED(c183f0, 0x13e33a8), GROMWELL_NAMED(c18550, 0x13e33a4),
            {0x454b50, gromwell_lamps, nothing, {}, {0x13d0db8}, 20000},
            {0x454c00, gromwell_lamps, nothing, {}, {0x13d0db8}, 20000},
            {0xcd2470, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, au_floats(r, 0x60, 0x64, 999); }, [](void *fn) { return ((U(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)); }, {{0xddcdb5, (void *)gromwell_printed}, {0xbcdfc0, (void *)gromwell_alloc}, {0xbcf850, (void *)nb_text_from}}, {}, 5000},
            {0xcd2520, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, au_floats(r, 0x60, 0x64, 999), *arena<U>(0x100) = 0x662e25; }, [](void *fn) { return ((U(__fastcall *)(void *, const char *, float))fn)(AU_SELF, arena<char>(0x100), *arena<float>(0x60)); }, {{0xddcdb5, (void *)gromwell_printed}, {0xbcdfc0, (void *)gromwell_alloc}, {0xbcf850, (void *)nb_text_from}}, {}, 5000},
#define GROMWELL_WHOLE(at) {0x##at, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000; }, [](void *fn) { return ((U(__fastcall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {{0xddcdb5, (void *)gromwell_printed_one}, {0xbcdfc0, (void *)gromwell_alloc}, {0xbcf850, (void *)nb_text_from}}, {}, 5000}
            GROMWELL_WHOLE(bd9c90), GROMWELL_WHOLE(c3c100),
#define GROMWELL_WRITTEN(at) {0x##at, gromwell_setting, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(GROMWELL_B), *arena<U>(0x60)), 0u; }, {{0xddcdb5, (void *)gromwell_printed_one}, AUC(ddef30, AuAny, AuW, AuStr, AuW)}, {}, 5000}
            GROMWELL_WRITTEN(ca7140), GROMWELL_WRITTEN(ca7260), GROMWELL_WRITTEN(ca72f0),
#define GROMWELL_CHOICE(at, told) {0x##at, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x120) = gromwell_text(r, GROMWELL_A); }, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, void *, U, U))fn)(AU_SELF, arena<void>(0x100), a[0], a[1]), 0u; }, {{0x##told, (void *)&gromwell_choice<0x##told>}, {0xa1b2a0, (void *)gromwell_choice_gone}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 5000}
            GROMWELL_CHOICE(a1edc0, a1e8b0), GROMWELL_CHOICE(a1ee70, a1e9b0),
            {0x58abb0, gromwell_corner, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, void *, U, U))fn)(AU_SELF, arena<void>(0x100), a[0], a[1]); }, {AU(58a7a0, AuAny, AuW, AuW)}, {}, 30000},
            {0x58aef0, gromwell_corner, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), a[1]); }, {AU(58a7a0, AuAny, AuW, AuW)}, {}, 30000},
            {0x7fbb50, gromwell_stream, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110), *arena<U>(0x60)); }, {{0x809210, (void *)gromwell_bytes}, {0x808840, (void *)gromwell_known}}, {}, 20000},
            {0x8018e0, gromwell_stream, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110)); }, {{0x809210, (void *)gromwell_bytes}, {0x808840, (void *)gromwell_known}}, {}, 20000},
#define GROMWELL_MADE(at, own, ...) {0x##at, gromwell_maker<own>, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {__VA_ARGS__}, {own}, 5000}
            GROMWELL_MADE(6d83c0, 0x1305fbc, AU(6d68c0, AuAny, AuW, AuW, AuW, AuW)), GROMWELL_MADE(6d8da0, 0x130606c, AU(6d7450, AuAny, AuW, AuW, AuW, AuW, AuW)),
            {0xc0dc80, gromwell_said, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, {AUC(c09bf0, AuAny), AU(ca1f80, AuAny, AuW, AuW), AU(c0dd30, AuAny, AuW)}, {0x13e3318}, 10000},
            {0xc0dde0, gromwell_said, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, {AUC(c09bf0, AuAny), AU(ca1f80, AuAny, AuW, AuW), AU(c0de70, AuAny, AuW)}, {0x13e3318}, 10000},
            {0x401110, gromwell_letter<false>, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {{0xbcdfc0, (void *)re_alloc}, {0xbcf710, (void *)gromwell_copied}, {0xbcffe0, (void *)gromwell_room}}, {}, 10000},
            {0x468590, gromwell_letter<true>, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {{0xbcdfc0, (void *)re_alloc}, {0xbcfa40, (void *)gromwell_copied}, {0xbd02b0, (void *)gromwell_room}}, {}, 10000},
            {0xc6b2a0, gromwell_pose, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {AU(c6adb0, AuAny, AuW, AuW), {0xc637c0, (void *)gromwell_strength}, AU(c64ce0, AuAny, AuW, AuW, AuW)}, {}, 5000},
            {0xc6b340, gromwell_pose, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(0x100)), 0u; }, {AU(c679e0, AuAny, AuW, AuW, AuW), AU(c6adb0, AuAny, AuW, AuW), {0xc637c0, (void *)gromwell_strength}, AU(c64ce0, AuAny, AuW, AuW, AuW)}, {}, 5000},
#define GROMWELL_OPENED(at) {0x##at, gromwell_opened, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0xbcdfc0, (void *)gromwell_alloc}, AU(bd1940, AuAny, AuOutW<5>, AuW, AuW, AuW, AuW), AU(683060, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<5>, AuIn<5>)}, {}, 5000}
            GROMWELL_OPENED(501fc0), GROMWELL_OPENED(8b04c0),
#define GROMWELL_BACKING(at) {0x##at, gromwell_backing, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, {AUC(402f70, AuAny), AU(6950b0, AuAny, AuW, AuIn<4>, AuW, AuIn<4>, AuIn<1>, AuW)}, {0x12fa7b4}, 20000}
            GROMWELL_BACKING(642d00), GROMWELL_BACKING(659c70), GROMWELL_BACKING(668cc0), GROMWELL_BACKING(6ba1e0),
#define GROMWELL_KEPT(at, assign) {0x##at, [](Rng &r) { strewn_args(r, 0), nt_handles(); }, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, {AUC_KEPT(assign)}, {}, 5000}
            GROMWELL_KEPT(5137f0, 0x4e6410), GROMWELL_KEPT(7ce810, 0x75cd70),
#define GROMWELL_LINKED(at) {0x##at, gromwell_links, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, {{0xbcdfc0, (void *)gromwell_alloc}, AU(e01c40, AuAny, AuW, AuW), AU(e01bd0, AuAny, AuW, AuW)}, {}, 10000}
            GROMWELL_LINKED(e01d50), GROMWELL_LINKED(e01e30),
            {0x49dd30, gromwell_units, [](void *fn) { return ((U(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)); }, {AU(49d7d0, AuAny, AuW, AuW)}, {0x10ee248}, 10000},
            {0x49ddb0, gromwell_units, [](void *fn) { return ((U(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)); }, {AU(49d950, AuAny, AuW, AuW)}, {0x10ee248}, 10000},
            {0xbdbfd0, [](Rng &r) { strewn_args(r, 0), *arena<U>(0x100) = gromwell_text(r, GROMWELL_A, true), *arena<U>(0x110) = gromwell_text(r, GROMWELL_B, true); }, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110)) & 0xff; }, {{0xbd02b0, (void *)gromwell_room}, {0xde22df, (void *)gromwell_compared}}, {}, 10000},
#define GROMWELL_BUFFER(at) {0x##at, gromwell_buffer, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, {}, {0x13d321c}, 20000}
            GROMWELL_BUFFER(be97a0), GROMWELL_BUFFER(bfd560),
#define GROMWELL_ALIKE(at) {0x##at, gromwell_alike, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)) & 0xff; }, {AU(bc3fe0, AuYes, AuW, AuW, AuW, AuW), AU(bc40a0, AuYes, AuW, AuW, AuW, AuW)}, {}, 20000}
            GROMWELL_ALIKE(bc5200), GROMWELL_ALIKE(bc52a0),
#define GROMWELL_PATH(at, where, set) {0x##at, gromwell_path<where>, [](void *fn) { return ((void(__thiscall *)(void *, U, float))fn)(AU_SELF, *arena<U>(0x60), *arena<float>(0x64)), 0u; }, {AU(82b350, AuAny, AuW), AU(876740, AuAny, AuW, AuW), AUC(841750, AuAny), AU(840660, AuAny, AuW, AuW), AU(set, AuAny, AuW, AuW, AuW), AU(82b5c0, AuAny, AuW)}, {0x1310ef8}, 20000}
            GROMWELL_PATH(82edd0, 0xa8, 82b140), GROMWELL_PATH(82ee40, 0xe8, 82b1b0),
#define GROMWELL_LAND(at) {0x##at, [](Rng &r) { strewn_args(r, 0), au_floats(r, GROMWELL_A + 0x120, GROMWELL_A + 0x12c, 99); }, [](void *fn) { return ((U(__thiscall *)(void *))fn)(AU_SELF); }, {AU(833850, AuAt<GROMWELL_A>, AuW), AUC(40a010, AuAny), AU(71b370, AuAny, AuW, AuIn<3>, AuW)}, {}, 5000}
            GROMWELL_LAND(46c170), GROMWELL_LAND(818fb0), GROMWELL_LAND(81ca60),
#define GROMWELL_SIZED(at) {0x##at, [](Rng &r) { strewn_args(r, 0), au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x84, 300), ic_self(0x158) = ic_p(GROMWELL_A), rpq_table(GROMWELL_A, swift_table(0), {{0x20, (void *)gromwell_size}}); }, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, {AU(6afaf0, AuAny, AuW, AuIn<4>), AU(642700, AuAny, AuW)}, {}, 20000}
            GROMWELL_SIZED(acd5a0), GROMWELL_SIZED(ae9580),
            {0xc2fd20, [](Rng &r) { strewn_args(r, 0), rpv_global(0x13e6990) = r.next(); }, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {AU(c2f910, AuAny, AuW, AuW, AuW, AuW, AuW), AUC(ddc870, AuAny, AuW)}, {0x13e6990}, 2000},
            {0xc374c0, [](Rng &r) { strewn_args(r, 0), rpv_global(0x13e6ae8) = r.next(); }, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {AU(c365a0, AuAny, AuW), AUC(ddc870, AuAny, AuW)}, {0x13e6ae8}, 2000},
        });
    }
#endif
