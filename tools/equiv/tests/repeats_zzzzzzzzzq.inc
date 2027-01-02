// More groups of near-alike ones (forever/src/rewrite/repeats_zzzzzzzzzq.cpp).
#if EQUIV_PART == 1
enum : U { MILKWORT_A = 0x14000, MILKWORT_B = 0x15000, MILKWORT_C = 0x15800, MILKWORT_D = 0x16000, MILKWORT_E = 0x16800, MILKWORT_F = 0x17000, MILKWORT_G = 0x18000 };
// the one in sight
static void milkwort_sight(Rng &r, U sight) {
    rpv_global(0x130654c) = 1, betony_class<0x10e00>(r, MILKWORT_A, 0, {}, r.range(0, 3) ? 2 : 0), *arena<U>(0x100) = r.range(0, 9) ? ic_p(MILKWORT_A) : ic_p(MILKWORT_B);
    for (U its : {(U)MILKWORT_A, (U)MILKWORT_B}) *arena<uint8_t>(its + 0x120) = (uint8_t)r.range(0, 9), *arena<U>(its + 0x190) = (U)r.range(7, 9), au_floats(r, its + 0x80, its + 0x8c, 3);
    rpq_table(MILKWORT_B, swift_table(1), {{4, (void *)&broom_class<0x10e00>}});
    U *const s = arena<U>(sight);
    s[0] = r.range(0, 2) ? r.next() : 0, *(float *)&s[1] = r.real(-1, 1), s[2] = (U)r.range(0, 3), s[3] = ic_p(MILKWORT_B), s[4] = r.range(0, 2) ? ic_p(MILKWORT_C) : 0, s[5] = ic_p(MILKWORT_D), s[6] = ic_p(MILKWORT_D + 0x10), *(float *)&s[7] = r.real(0, 9), *(float *)&s[8] = r.real(-1, 0.7f);
    au_floats(r, MILKWORT_D, MILKWORT_D + 0xc, r.range(0, 5) ? 3 : 0.2f), au_floats(r, MILKWORT_D + 0x10, MILKWORT_D + 0x1c, 1);
}
static void milkwort_looked(Rng &r) { strewn_args(r, 0), milkwort_sight(r, IC_SELF); }
static void milkwort_within(Rng &r) {
    strewn_args(r, 0), milkwort_sight(r, MILKWORT_E), ic_self(0x18) = ic_p(MILKWORT_E), *arena<U>(0x60) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 3; k++) *arena<float>(IC_SELF + k * 4) = r.real(-4, 1), *arena<float>(IC_SELF + 0xc + k * 4) = r.real(-1, 4), *arena<float>(0x110 + k * 4) = r.real(-4, 2), *arena<float>(0x120 + k * 4) = r.real(-2, 4);
}
// a track's ends
template <U AT, bool BEGINS> static U __fastcall milkwort_end(U track) { dev_note(AT, track); const U which = dev_next() % 8; return which == 7 ? 0 : ic_p(MILKWORT_A + (BEGINS && which < 5 ? 0 : which % 4) * 0x400); }
static U __fastcall milkwort_kind(U part) { return h6_note<7004377>(part), part + 0x1c0; }
static U __thiscall milkwort_stands(U piece, float *room) { h6_note<0x5c0720>(piece); float *const to = dev_next() % 2 ? room : arena<float>(MILKWORT_F); for (U k = 0; k < 16; k++) to[k] = rpx_float() / 9; return (U)(uintptr_t)to; }
template <U KEPT> static void milkwort_track(Rng &r) {
    strewn_args(r, 0), rpv_global(0x12f5608) = 0, au_floats(r, MILKWORT_G, MILKWORT_G + 0x400, 9);
    for (U k = 0; k < 4; k++) {
        const U piece = MILKWORT_A + k * 0x400, kind = piece + 0x200, line = piece + 0x3a0;
        rpq_table(piece + 0x40, swift_table(0), {{0x94, (void *)milkwort_kind}}), swift_ref(r, piece, KEPT, k < 3 && r.range(0, 9) ? ic_p(piece + 0x400) : 0, 0, k);
        *arena<U>(kind + 0x18) = r.range(0, 1) ? r.next() | 0x400000 : r.next() & ~0x400000u, *arena<U>(kind + 0xe4) = (U)r.range(0, 4), *arena<U>(kind + 0xe8) = r.range(0, 3) ? ic_p(line) : 0, *arena<U>(line) = (U)r.range(1, 5), *arena<U>(line + 4) = ic_p(MILKWORT_G + k * 0x100);
    }
}
static U __thiscall milkwort_turned(float *line, U when) { dev_note(0x58a7a0, when); for (U k = 4; k < 20; k++) line[k] = rpx_float() / 9; return dev_next(); }
static void milkwort_line(Rng &r) { strewn_args(r, 0), *arena<U>(0x60) = r.next(), ic_self(4) = ic_p(MILKWORT_A), *arena<U>(MILKWORT_A) = (U)r.range(1, 5), *arena<U>(MILKWORT_A + 4) = ic_p(MILKWORT_B), au_floats(r, MILKWORT_B, MILKWORT_B + 0x100, 9); }
// shaders
static U __thiscall milkwort_longer(U **text, U length) { re_note_bytes(0xbd02b0, *text), dev_note(0xbd02b0, length); U *const t = *text; t[2] = length + 9, t[3] = ic_p(MILKWORT_B + dev_next() % 2 * 0x100); return dev_next(); }
static U milkwort_shader(U **made, U **says) { *made = dev_next() % 4 ? arena<U>(MILKWORT_C) : nullptr, *says = dev_next() % 2 ? arena<U>(MILKWORT_C + 0x40) : nullptr; return dev_next() % 3 ? 0 : dev_next(); }
static U __stdcall milkwort_put_together(const char *from, U length, U none, U finds, U flags, U **made, U **says) { return h6_note<0xcf6275>((U)(uintptr_t)from, length, none, finds, flags), dev_note(0xcf6275, (U)from[0]), milkwort_shader(made, says); }
static U __stdcall milkwort_compiled(const char *from, U length, U none, const U *finds, const char *main, U what, U flags, U **made, U **says, U none_too) { return h6_note<0xcf6822>((U)(uintptr_t)from, length, none, finds[0], finds[1], what, flags, none_too), ra_letters(0xcf6822, main), milkwort_shader(made, says); }
template <U AT> static U __stdcall milkwort_com(U its) { return h6_note<AT>(its), dev_next(); }
static void milkwort_text(Rng &r) {
    strewn_args(r, 0);
    U *const a = arena<U>(0x60);
    const U length = (U)r.range(0, 9);
    a[0] = ic_p(MILKWORT_A), a[1] = r.next(), a[2] = r.next(), *arena<U>(MILKWORT_A) = 1, *arena<U>(MILKWORT_A + 4) = length, *arena<U>(MILKWORT_A + 8) = length + (U)r.range(-1, 2), *arena<U>(MILKWORT_A + 0xc) = ic_p(MILKWORT_B), apt_byte(r, MILKWORT_B + length, 1);
    for (U k = 0; k < 2; k++) rpq_table(MILKWORT_C + k * 0x40, swift_table(k), {{8, (void *)&milkwort_com<7004378>}, {0xc, (void *)&milkwort_com<7004379>}});
}
// in water
static U __fastcall milkwort_box(U model, float *low, float *high, const U *pose) { h6_note<0x864620>(model); for (U k = 0; k < 16; k++) dev_note(0x864620, pose[k]); for (U k = 0; k < 3; k++) low[k] = rpx_float() / (k == 1 ? 30 : 9), high[k] = low[k] + (float)(dev_next() % 50) / 9; return dev_next(); }
static U __thiscall milkwort_water(U water, U column, U row, float *surface, uint8_t *is_all) { return h6_note<0x93dbf0>(water, column, row), *surface = rpx_float() / 30, *is_all = (uint8_t)dev_next(), dev_next() % 5 ? ic_p(MILKWORT_B) : 0; }
static void milkwort_drawn(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 2), *arena<U>(0x14c24) = ic_p(MILKWORT_G), *arena<float>(0x14c14) = r.real(0.5f, 4), *arena<float>(0x14c18) = r.real(0.5f, 4), *arena<float>(0x14c0c) = r.real(-20, 0), *arena<float>(0x14c10) = r.real(-20, 0);
    for (U k = 0; k < 81; k++) au_floats(r, MILKWORT_G + k * 0x18, MILKWORT_G + k * 0x18 + 0x10, 5);
    *arena<U>(MILKWORT_A) = r.next(), *arena<U>(MILKWORT_A + 8) = ic_p(MILKWORT_C), *arena<U>(MILKWORT_C + 0xc) = ic_p(MILKWORT_C + 0x100), *arena<U>(MILKWORT_C + 0x100) = r.range(0, 3) ? 0x01000000u + (U)r.range(-1, 1) * 0x20 + r.next() % 0x20 : r.next(), *arena<U>(MILKWORT_C + 0x134) = r.range(0, 3) ? r.next() : 0;
    *arena<float>(MILKWORT_B + 0x30) = (float)r.range(0, 2), *arena<float>(MILKWORT_A + 0x64) = (float)r.range(0, 1), *arena<float>(MILKWORT_A + 0x134) = (float)r.range(0, 2), *arena<U>(MILKWORT_A + 0x130) = r.range(0, 2) ? ic_p(MILKWORT_B) : 0;
}
// drawn at once
static U __fastcall milkwort_held(U many, U parts, U once) { return h6_note<0xbec340>(many, parts, once), ic_p(MILKWORT_A); }
static U __fastcall milkwort_shape(U many, U held, U a, U b, U c, U d, U e, U f, U g, U h) { return h6_note<0xbe8fe0>(many, held, a, b, c, d, e, f), dev_note(0xbe8fe0, g), dev_note(0xbe8fe0, h), ic_p(MILKWORT_B); }
static void milkwort_screen(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d28a0) = r.next(), rpv_global(0x13d0e34) = r.next(), *arena<U>(0x60) = r.next(), *arena<U>(0x64) = r.next();
    rpq_table(MILKWORT_A, swift_table(0), {AUV(0, 7004380, AuAny, AuW, AuW), AUV(8, 7004381, AuAt<MILKWORT_C>, AuW, AuW, AuW, AuW), AUV(0xc, 7004382, AuAny, AuW)}), rpq_table(MILKWORT_B, swift_table(1), {AUV(4, 7004383, AuAny, AuW)}), rpq_table(IC_SELF, swift_table(2), {AUV(0xac, 7004384, AuAny, AuW, AuW, AuW), AUV(0x44, 7004385, AuAny, AuW, AuW)});
    for (U its : {(U)MILKWORT_A, (U)MILKWORT_B}) *arena<U>(its + 4) = (r.next() & ~0xffffu) | (U)r.range(1, 2);
}
// a tree of squares
static U __thiscall milkwort_meets(U its, const U *low, const U *high, const U *from, const U *way, float *far_off) { h6_note<7004386>(its, low[0], high[0], from[0], way[0]); return *far_off = (float)(dev_next() % 50) / 9, (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __thiscall milkwort_guest_met(U its, const U *from, const U *way, float *far_off) { h6_note<0x7c24b0>(its, from[0], way[0]); return *far_off = (float)(dev_next() % 50) / 9, (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static void milkwort_tree(Rng &r) {
    strewn_args(r, 0), ic_self(8) = ic_p(MILKWORT_A), *arena<U>(0x60) = (U)(r.range(0, 3) ? 0 : r.range(1, 4)), *arena<U>(0x108) = ic_p(0x180), rc_noise(r, 0x180, 0x1c0);
    const U ray = 0x180;
    for (U k = 0; k < 4; k++) *arena<U>(ray + 0x20 + k * 4) = r.next() & r.next() & r.next() & r.next();
    for (U k = 0; k < 21; k++) *arena<U>(MILKWORT_A + k * 0x1c) = k < 5 ? r.next() : r.next() & ~0xfu, *arena<U>(MILKWORT_A + k * 0x1c + 0x10) = (U)r.range(-1, 3), *arena<U>(MILKWORT_A + k * 0x1c + 0x18) = ic_p(MILKWORT_B + k * 0x60);
    for (U k = 0; k < 64; k++) *arena<U>(MILKWORT_B + k * 0x20 + 0x18) = ic_p(MILKWORT_F + (U)r.range(0, 3) * 0x300), *arena<U>(MILKWORT_B + k * 0x20 + 0x1c) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<U>(MILKWORT_F + k * 0x300 + 0x18) = *arena<U>(ray + 0x28) ^ (r.range(0, 2) ? 0 : r.next() & r.next()), *arena<U>(MILKWORT_F + k * 0x300 + 0x1c) = *arena<U>(ray + 0x2c) ^ (r.range(0, 2) ? 0 : r.next() & r.next()), rpq_table(MILKWORT_F + k * 0x300, swift_table(0), {{4, (void *)milkwort_meets}});
}
static void milkwort_body_tree(Rng &r) { milkwort_tree(r), *arena<float>(0x180 + 0x34) = r.range(0, 1) ? 99.0f : r.real(0, 5); }
static void milkwort_guest_tree(Rng &r) { milkwort_tree(r), *arena<U>(0x180 + 0x24) = r.range(0, 1) ? r.next() : 0, *arena<float>(0x180 + 0x28) = r.real(0, 5); }
// corners
static void milkwort_corners(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), *arena<U>(0x14c24) = ic_p(MILKWORT_G), *arena<U>(0x60) = (U)r.range(-1, 9), *arena<U>(0x64) = (U)r.range(-1, 9), *arena<float>(IC_SELF + 0x68) = r.real(0, 50);
    for (U k = 0; k < 100; k++) au_floats(r, MILKWORT_G + k * 0x18, MILKWORT_G + k * 0x18 + 0x10, 50), *arena<U>(MILKWORT_G + k * 0x18 + 0x14) = r.range(0, 1) ? r.next() : 0;
}
// windows
static U __thiscall milkwort_titled(U *to, U scope) { return h6_note<0x41c740>(scope), to[0] = (U)(uintptr_t)re_text(re_one_of(RE_WORDS)), (U)(uintptr_t)to; }
static U __thiscall milkwort_window(U *self, U scope, U **title) { h6_note<0x6af7e0>((U)(uintptr_t)self, scope), re_note_bytes(0x6af7e0, *title); for (U k = 0; k < 0x100 / 4; k++) self[k] = dev_next(); return dev_next(); }
static void milkwort_named(Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rpv_global(0x1305cc4) = r.next(), *arena<U>(0x60) = r.next(), *arena<U>(0x100) = wordy_any(); }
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
            {0x7b2560, milkwort_looked, [](void *fn) { return ((void(__thiscall *)(void *, void *, U, U, U))fn)(AU_SELF, arena<void>(0x100), 0, 0, 0), 0u; }, {AU(758b10, AuMaybe<MILKWORT_C>, AuW)}, {0x130654c}, 60000},
            {0x7b3690, milkwort_within, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110), arena<void>(0x120), *arena<U>(0x60)), 0u; }, {AU(758b10, AuMaybe<MILKWORT_C>, AuW)}, {0x130654c}, 60000},
#define MILKWORT_TRACK(at, kept, begins) {0x##at, milkwort_track<kept>, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), 0u); }, {{0x5d4f10, (void *)&milkwort_end<0x5d4f10, begins>}, {0x5d4f70, (void *)&milkwort_end<0x5d4f70, !begins>}, {0x5c0720, (void *)milkwort_stands}}, {0x12f5608}, 30000}
            MILKWORT_TRACK(58be60, 0x16c, true), MILKWORT_TRACK(58bfd0, 0x188, false),
#define MILKWORT_LINE(at) {0x##at, milkwort_line, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)); }, {{0x58a7a0, (void *)milkwort_turned}}, {}, 20000}
            MILKWORT_LINE(58af90), MILKWORT_LINE(58b0a0),
            {0xcb1d50, milkwort_text, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(0x60), arena<void>(0x100)) & 0xff; }, {{0xbd02b0, (void *)milkwort_longer}, {0xcf6275, (void *)milkwort_put_together}, AU(cba1d0, AuAny, AuW, AuW, AuW)}, {}, 20000},
            {0xcb27c0, milkwort_text, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, void *, void *))fn)(AU_SELF, a[1], a[2], arena<void>(0x60), arena<void>(0x100)) & 0xff; }, {{0xbd02b0, (void *)milkwort_longer}, {0xcf6822, (void *)milkwort_compiled}, AU(cba1d0, AuAny, AuW, AuW, AuW)}, {}, 20000},
            {0x88dc60, milkwort_drawn, [](void *fn) { return ((U(__stdcall *)(void *))fn)(arena<void>(MILKWORT_A)) & 0xff; }, {{0x864620, (void *)milkwort_box}, AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AUC(436770, AuAny), {0x93dbf0, (void *)milkwort_water}}, {0x1311650}, 60000},
            {0x89edd0, milkwort_drawn, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(MILKWORT_A)), 0u; }, {{0x864620, (void *)milkwort_box}, AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AUC(436770, AuAny), {0x93dbf0, (void *)milkwort_water}, AU(89e620, AuAny, AuW, AuW), AU(89d190, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(88d700, AuAny, AuW, AuW)}, {0x1311650}, 60000},
            {0xbf8a50, milkwort_screen, [](void *fn) { return ((void(__fastcall *)(void *, void *, void *, U, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110), *arena<U>(0x60), *arena<U>(0x64)), 0u; }, {{0xbec340, (void *)milkwort_held}, {0xbe8fe0, (void *)milkwort_shape}}, {0x13d28a0, 0x13d0e34}, 5000},
            {0xbf8e00, milkwort_screen, [](void *fn) { return ((void(__fastcall *)(void *, void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110), arena<void>(0x120), *arena<U>(0x60)), 0u; }, {{0xbec340, (void *)milkwort_held}, {0xbe8fe0, (void *)milkwort_shape}}, {0x13d28a0, 0x13d0e34}, 5000},
            {0x489c50, milkwort_body_tree, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(0x100)), 0u; }, {}, {}, 20000},
            {0x7b5780, milkwort_guest_tree, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(0x100)), 0u; }, {{0x7c24b0, (void *)milkwort_guest_met}}, {}, 20000},
#define MILKWORT_CORNER(at) {0x##at, milkwort_corners, [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, *arena<U>(0x60), *arena<U>(0x64)), 0u; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(8dce20, AuUpTo<4>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(8dcde0, AuAny, AuW, AuW, AuW), AU(41cd80, AuAny, AuW, AuW)}, {0x1311650}, 20000}
            MILKWORT_CORNER(8ddda0), MILKWORT_CORNER(8de100), MILKWORT_CORNER(8dd9f0), MILKWORT_CORNER(8de000),
#define MILKWORT_WINDOW(at) {0x##at, milkwort_named, [](void *fn) { return ((U(__thiscall *)(void *, U, U, U, void *))fn)(AU_SELF, 0u, 0u, *arena<U>(0x60), arena<void>(0x100)); }, {{0x41c740, (void *)milkwort_titled}, {0x6af7e0, (void *)milkwort_window}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x1305cc4}, 5000}
            MILKWORT_WINDOW(9a00a0), MILKWORT_WINDOW(9a02f0),
        });
    }
#endif
