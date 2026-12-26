// Fifteen larger functions: an archive, a guest's looks, pools, a file's sum, names, lines, money, fonts, a path, lamps, sides of a square, seats, copies (forever/src/rewrite/repeats_zzzzzh.cpp).
#if EQUIV_PART == 1
// an archive
static U **__fastcall sorrel_known(U **to, U named) { return dev_note(0xc3c260, named), *to = re_text(re_one_of(RE_WORDS), true), to; }
static void sorrel_archive(Rng &r) { strewn_args(r, 3), arena<U>(0x60)[1] = ic_p(0x90), *arena<U>(0x90) = wordy_any(); }
// looks
static U __thiscall sorrel_looks_to(U self, U *to) { return h6_note<0x51b7d0>(self), to[0] = dev_next(), to[1] = dev_next(), to[2] = dev_next(), to[3] = dev_next(), dev_next(); }
static void sorrel_looks(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x12f537c) = 1, rpv_global(0x12f539c) = 2, rpv_global(0x133a0f4) = r.next();
    tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, 2, 4), swift_ref(r, IC_SELF, 0x17c, r.range(0, 1) ? ic_p(0x14000) : 0, 1, 0);
    apt_byte(r, IC_SELF + 0x250, 2), apt_byte(r, IC_SELF + 0x19c, 2), apt_byte(r, IC_SELF + 0x940, 2);
}
// pools
static U __thiscall sorrel_depth(U tile, U x, U z, U *to) { return h6_note<0xaad870>(tile, x, z), *to = dev_next() % 2000 - 500, (dev_next() & ~0xffu) | (dev_next() % 4 == 0); }
static void sorrel_pools(Rng &r) {
    strewn_args(r, 4), nt_handles(), rpv_global(0x13ce3bc) = 1, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0);
    const int x = r.range(-1, 2), z = r.range(-1, 2), wide = r.range(1, 3), high = r.range(1, 3);
    ic_self(0x4c) = (U)x, ic_self(0x50) = (U)z, ic_self(0x54) = (U)(x + wide - 1), ic_self(0x58) = (U)(z + high - 1), ic_self(0x5c) = ic_p(0x14000);
    for (U k = 0; k < 9; k++) swift_ref(r, 0x14000 + k * 0x58, 0x30, r.range(0, 3) ? ic_p(0x15000) : 0, 1, k % 3);
    arena<U>(0x60)[0] = (U)r.range(-2, 2), arena<U>(0x60)[1] = (U)r.range(-2, 2), arena<U>(0x60)[2] = (U)r.range(-1, 4), arena<U>(0x60)[3] = (U)r.range(-1, 4);
}
// a file and its sum
static U __thiscall sorrel_opened(U *file, U **name, U how) { return h6_note<0xbe5fd0>(how), re_note_bytes(0xbe5fd1, *name), file[0] = 0, dev_next(); }
static U __thiscall sorrel_place(U *file) { return file[0]; }
static U __thiscall sorrel_size(U *) { return *arena<U>(0x90); }
static U __thiscall sorrel_read(U *file, uint8_t *to, U size) {
    dev_note(0xbe5020, size);
    if (dev_next() % 40 == 0) return 0;
    if (size == 4) return *(U *)to = dev_next() % 5 ? *arena<U>(0x94) : dev_next(), 4;
    U &key = *arena<U>(0x98), &sum = *arena<U>(0x94);
    for (U k = 0; k < size; k++) {
        const uint8_t its = to[k] = (uint8_t)(dev_next() >> 7), out = (uint8_t)(its ^ (key & 0xffff) >> 8);
        sum += out, key = 0x58bf - (out + (key & 0xffff)) * 0x3193;
    }
    return file[0] += size, size;
}
static void sorrel_sum(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x80), *arena<U>(0x80) = wordy_any(), *arena<U>(0x90) = r.range(0, 9) ? (U)r.range(0, 60) : (U)r.range(0x1002, 0x2010), *arena<U>(0x94) = 0, *arena<U>(0x98) = 0xd971; }
// names
static void sorrel_nodes(U head, U nodes, U many, U things, U step) {
    *arena<U>(head) = ic_p(nodes);
    for (U k = 0; k <= many; k++) *arena<U>(nodes + k * 0x10) = k < many ? ic_p(nodes + 0x10 + k * 0x10) : 0, *arena<U>(nodes + 4 + k * 0x10) = k ? ic_p(nodes - 0x10 + k * 0x10) : ic_p(head), *arena<U>(nodes + 8 + k * 0x10) = k < many ? ic_p(things + k * step) : 0;
}
static U **__thiscall sorrel_named(U self, U **to) { return h6_note<0x591170>(self), *to = re_text(dev_next() % 5 ? "%ME%" : re_one_of(RE_WORDS)), to; }
static U __thiscall sorrel_same(U *const *one, U *const *other) {
    const U *const a = *one, *const b = *other;
    return nb_note(0xbce970, a), nb_note(0xbce971, b), a[1] != b[1] || memcmp((const void *)(uintptr_t)a[3], (const void *)(uintptr_t)b[3], a[1] * 2) ? (dev_next() | 1) : 0;
}
static void sorrel_own(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x134288c) = 1, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0);
    for (U k = 0; k < 4; k++) swift_ref(r, 0x14200 + k * 0x40, 0x14, r.range(0, 5) ? ic_p(0x15000) : 0, 1, k % 3);
    sorrel_nodes(IC_SELF + 0x208, 0x14000, (U)r.range(0, 4), 0x14200, 0x40);
}
// lines
template <U AT> static U *__thiscall sorrel_says(U self, U *to) { return dev_note(AT, self), *to = (U)(uintptr_t)re_text(re_one_of(RE_WORDS)), to; }
struct SorrelRef { U words[5]; };
static U __thiscall sorrel_line(U self, U *const *name, SorrelRef who, U *none) { return h6_note<0x666ae0>(self, who.words[0], who.words[1]), nb_note(0x666ae2, *name), nb_note(0x666ae3, none), --none[0], nt_plain_gone(who.words), dev_next(); }
static void sorrel_lines(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x90), ic_self(0xe0) = r.next(), rpv_global(0x12f4c64) = 1;
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {{0x44, (void *)&sorrel_says<7002958>}}, 2, 0), tarn_class<0x10e80>(r, 0x15200, swift_table(1), {{0x44, (void *)&sorrel_says<7002958>}}, 0, 2);
    for (U k = 0; k < 3; k++) *arena<U>(0x14204 + k * 0x40) = ic_p(0x14220 + k * 0x40), *arena<U>(0x1422c + k * 0x40) = r.range(0, 4) ? ic_p(0x15000 + (U)r.range(0, 1) * 0x200) : 0;
    sorrel_nodes(0x90, 0x14000, (U)r.range(0, 3), 0x14200, 0x40);
}
// money
static U __thiscall sorrel_signed(U **digits, U **to, U sign) { return dev_note(0x4420e0, sign), nb_note(0x4420e1, *digits), *to = re_text(re_one_of(RE_WORDS)), dev_next(); }
static U **__fastcall sorrel_after(U **to, U sign, U *const *space) { return dev_note(0x442120, sign), nb_note(0x442121, *space), *to = re_text(re_one_of(RE_WORDS)), to; }
static void sorrel_money(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x90), arena<U>(0x60)[1] = (U)r.range(-5000, 5000), rpv_global(0x12f9944) = r.next(); }
// fonts
static U __thiscall sorrel_key(U *key, U *const *name, U size) { return dev_note(0xcadd90, size), re_note_bytes(0xcadd91, *name), key[0] = dev_next(), dev_next(); }
static U __thiscall sorrel_font(U self, U *const *name, U size) { return h6_note<0xc36b00>(self, size), nb_note(0xc36b01, *name), self; }
static void sorrel_fonts(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = r.range(0, 5) ? (U)(uintptr_t)re_one_of(RE_WORDS) : 0; }
// a path
static U __thiscall sorrel_found(U *const *text, U *const *what, U from) { return nb_note(0xbcee60, *text), nb_note(0xbcee61, *what), dev_note(0xbcee62, from), dev_next() % ((*text)[1] + 1); }
static void sorrel_path(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x90), arena<U>(0x60)[1] = ic_p(0x94), arena<U>(0x60)[2] = ic_p(0x14000), arena<U>(0x60)[3] = ic_p(0x14100);
    *arena<U>(0x94) = wordy_any(), *arena<U>(0x14020) = wordy_any(), *arena<U>(0x14108) = r.range(0, 4) ? (U)(uintptr_t)re_one_of(RE_WORDS) : 0;
}
// lamps
static U *__thiscall sorrel_kind(U *kind, U of, U at) { return dev_note(0xbeca40, of), dev_note(0xbeca41, at), kind[0] = of, kind[1] = at, kind; }
static void sorrel_lamp(Rng &r) {
    strewn_args(r, 7), arena<U>(0x60)[0] = r.range(0, 2) ? ic_p(0x14000) : 0, rpv_global(0x134274c) = rpv_global(0x1342748) = ic_p(0x14100), rpv_global(0x1342740) = ic_p(0x14200);
    apt_byte(r, 0x14004, 1), apt_byte(r, 0x14104, 1);
    for (U k : {0x1cu, 0x34u}) *arena<U>(0x14200 + k) = ic_p(0x14300 + k * 4), *arena<U>(0x14300 + k * 4) = ic_p(0x14310 + k * 4), *arena<U>(0x14314 + k * 4) = ic_p(0x14300 + k * 4);
}
static void sorrel_lamp_from(Rng &r) { sorrel_lamp(r), arena<U>(0x60)[1] = ic_p(0x15000); }
// sides
static U __thiscall sorrel_joined(U path, U way, U which, U *found, U how) { return h6_note<0x821020>(path, way, which, found[0], found[5], found[6] & 0xff, found[7], how), found[7] = dev_next(), (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static U __thiscall sorrel_kept(U *to, const U *from) { return h6_note<0x8156c0>((U)(uintptr_t)to, from[0], from[5], from[7]), dev_next(); }
static void sorrel_sides(Rng &r) {
    strewn_args(r, 4), nt_handles(), rpv_global(0x130b540) = 1, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0);
    arena<U>(0x60)[0] = ic_p(0x14080), arena<U>(0x60)[1] = (U)r.range(0, 3), arena<U>(0x60)[2] = (const U[]){1, 3, ~0u, 2}[r.range(0, 3)], arena<U>(0x60)[3] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 8; k++) swift_ref(r, 0x14000 + k * 0x20, 0x14, r.range(0, 5) ? ic_p(0x15000) : 0, 1, k % 3);
}
// seats
static U __thiscall sorrel_scenery(U all, U *asked) { return h6_note<0x87f320>(all, asked[0], asked[1], asked[2]), asked[2] = dev_next(), dev_next(); }
static U __thiscall sorrel_going(U who) { return h6_note<0x558f80>(who), *arena<U>(0x90); }
static void sorrel_seats(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x90) = r.range(0, 5) ? ic_p(0x14000) : 0, nt_handles(), rpv_global(0x130b5c8) = 1, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0), swift_ref(r, 0x14000, 0xa8, r.range(0, 4) ? ic_p(0x15000) : 0, 1, 0), rpq_table(IC_SELF, swift_table(1), {AUV(0x138, 7002959, AuUpTo<6>, AuW)});
}
// copies
static U **__thiscall sorrel_copy_name(U **to, U path, U self, U kind) { return h6_note<0x6a39d0>(path, self, kind), *to = re_text(re_one_of(RE_WORDS)), to; }
template <U AT> static U __thiscall sorrel_copy(U self, U none, U *const *name, U given) { return h6_note<AT>(self, none, given), nb_note(AT, *name), *(U *)(uintptr_t)self = ic_p(swift_table(2)), self; }
template <U AT> static U __thiscall sorrel_keeps(U to, const U *from) { return h6_note<AT>(to, from[0], from[1], from[5], from[6] & 0xff), dev_next(); }
template <U ID> static void sorrel_copies(Rng &r) {
    strewn_args(r, 2), nt_handles(), rpv_global(ID) = 1, rpv_global(0x13ce494) = r.next(), rpv_global(0x13ce4a0) = r.next(), arena<U>(0x60)[0] = r.range(0, 4) ? ic_p(0x15000) : 0;
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 0, 2), rpq_table(0x15400, swift_table(2), {AUV(0xe4, 7002960, AuAny, AuW)});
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
            {0xc3c3e0, sorrel_archive, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, wordy_texts({all_there, bytes_room, {0xbd0520, (void *)h9c_no_bytes}, {0xbcdfd0, (void *)re_alloc}, AU(c21020, AuAny, AuW), {0xddcf99, (void *)&h6sv<0xddcf99, U, U, U, U, U>}, {0xc3c260, (void *)sorrel_known}}), {}, 5000},
            {0x523790, sorrel_looks, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AU(5113f0, AuAny, AuW), AU(51e5d0, AuAny, AuW, AuW, AuW), {0x51b7d0, (void *)sorrel_looks_to}, AU(916280, AuAny, AuW, AuIn<4>)}, {0x12f537c, 0x12f539c, 0x133a0f4}, 20000},
            {0xabd790, sorrel_pools, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, {{0xaad870, (void *)sorrel_depth}}, {0x13ce3bc}, 20000},
            {0x7fab10, sorrel_sum, [](void *fn) { return ((U(__fastcall *)(U))fn)(arena<U>(0x60)[0]) & 0xff; }, wordy_texts({all_there, bytes_room, narrow, {0xbe5fd0, (void *)sorrel_opened}, AU(be40d0, AuYes, AuIn<1>), {0xbe4030, (void *)sorrel_size}, {0xbe40b0, (void *)sorrel_place}, {0xbe5020, (void *)sorrel_read}, AU(be5360, AuAny, AuIn<1>), AU(be4f30, AuAny, AuIn<1>)}), {}, 5000},
            {0x593370, sorrel_own, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; }, wordy_texts({all_there, {0x591170, (void *)sorrel_named}, {0xbce970, (void *)sorrel_same}}), {0x134288c}, 20000},
            {0x64aee0, sorrel_lines, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({all_there, handle, AU(665e90, AuAny, AuW), {0x666ae0, (void *)sorrel_line}}), {0x12f4c64}, 20000},
            {0x442af0, sorrel_money, both_fast, wordy_texts({all_there, AUC(4533c0, AuUpTo<2>), {0x4420e0, (void *)sorrel_signed}, {0x442120, (void *)sorrel_after}}), {0x12f9944}, 10000},
            {0xc36bd0, sorrel_fonts, answers_two, wordy_texts({all_there, bytes_room, {0xbd0520, (void *)h9c_no_bytes}, {0xcadd90, (void *)sorrel_key}, AU(be82b0, AuMaybe<0x15000>, AuW, AuIn<1>), {0xc36b00, (void *)sorrel_font}, AU(be8230, AuAny, AuW, AuW, AuW), AU(c36530, AuAny, AuIn<1>)}), {}, 10000},
            {0x6a39d0, sorrel_path, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); }, wordy_texts({all_there, {0xbcee60, (void *)sorrel_found}}), {}, 20000},
            {0xa283f0, sorrel_lamp, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); }, {AU(754670, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(4749d0, AuAny, AuW), AU(48c9c0, AuAny, AuW, AuW, AuIn<2>), {0xbeca40, (void *)sorrel_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>)}, {0x134274c, 0x1342748, 0x1342740}, 10000},
            {0xa28780, sorrel_lamp_from, answers_two, {AU(4749d0, AuAny, AuW), AU(48c9c0, AuAny, AuW, AuW, AuIn<2>), {0xbeca40, (void *)sorrel_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>), odds}, {0x134274c, 0x1342748, 0x1342740}, 10000},
            {0x817420, sorrel_sides, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {handle, unlinked, let_go, {0x821020, (void *)sorrel_joined}, AU(8151c0, AuAny, AuW, AuW, AuW, AuW), {0x8156c0, (void *)sorrel_kept}}, {0x130b540}, 20000},
            {0x534800, sorrel_seats, nothing, {AU(532930, AuMaybe<0x14800>, AuW, AuW), AU(532e30, AuAt<0x14900>, AuW, AuW), {0x558f80, (void *)sorrel_going}, AU(827eb0, AuAt<0x14a00>, AuW), AUC(8839b0, AuAt<AU_A>), {0x87f320, (void *)sorrel_scenery}, AU(737ce0, AuAny, AuW, AuW)}, {0x130b5c8}, 20000},
            {0xac9d60, sorrel_copies<0x13ce434>, answers_two, wordy_texts({all_there, handle, unlinked, let_go, {0x6a39d0, (void *)sorrel_copy_name}, {0xac9a00, (void *)&sorrel_copy<0xac9a00>}, {0xac8f00, (void *)&sorrel_keeps<0xac8f00>}}), {0x13ce434, 0x13ce494, 0x13ce4a0}, 10000},
            {0xac9880, sorrel_copies<0x13ce468>, answers_two, wordy_texts({all_there, handle, unlinked, let_go, {0x6a39d0, (void *)sorrel_copy_name}, {0xac94f0, (void *)&sorrel_copy<0xac94f0>}, {0xac8ca0, (void *)&sorrel_keeps<0xac8ca0>}}), {0x13ce468, 0x13ce494, 0x13ce4a0}, 10000},
        });
    }
#endif
