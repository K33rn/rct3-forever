// And sixty-one more functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzx.cpp).
#if EQUIV_PART == 1
// the same each time it is asked in a case, by what the scene has at `KEPT`
template <U AT, U KEPT, class... A> static U __thiscall mild_same(U self, A... a) { return h6_note<AT>(self, a...), *arena<U>(KEPT); }
// one of the things, or none
template <U AT, U FROM, class... A> static U __thiscall mild_thing(U self, A... a) { return h6_note<AT>(self, a...), dev_next() % 5 ? brief_thing(FROM + dev_next() % 3) : 0; }
template <U AT> static U __thiscall mild_index(U self, U a) { return h6_note<AT>(self, a), brief_thing(1 + a % 3); }
// the only one of its class comes to be
template <U AT, U GLOBAL, U THERE, class... A> static U __thiscall mild_makes(U self, A... a) { return h6_note<AT>(self, a...), rpv_global(GLOBAL) = ic_p(THERE), self; }
// a text given for good
template <U AT, class... A> static U __thiscall mild_given(U self, U *text, A... a) { return h6_note<AT>(self, a...), nb_note(AT, text), --text[0], dev_next(); }
template <U AT> static U __fastcall mild_told(U **text, U how) { return dev_note(AT, how & 0xff), nb_note(AT, *text), dev_next(); }
template <U AT> static U **__thiscall mild_bytes(U self, U **to) { return dev_note(AT, self), *to = re_text(re_one_of(RE_WORDS), true), to; }
template <U AT> static U *__fastcall mild_refers(U *ref, U what) { return dev_note(AT, what), feels_joined(ref, nt_handle(what)); }
template <U AT> static U **__thiscall mild_name_by(U self, U **to, U which) { return h6_note<AT>(self, which), *to = (U *)(uintptr_t)wordy_any(), to; }
static U __thiscall mild_photo_told(U all, U photo, U **name) { return h6_note<0xae50f0>(all, photo), nb_note(0xae50f0, *name), dev_next(); }
static void __fastcall mild_button_begun(U button, U does, U **name) { h6_note<0x61b7a0>(button, does), nb_note(0x61b7a0, *name); }
struct AuNoneMostly { typedef U T; static U out(U) { return dev_next() % 5 ? 0 : ic_p(AU_A); } };
struct AuSign { typedef U T; static U out(U) { return dev_next() % 4 ? ~0u : dev_next() % 3; } };
static void mild_files() { rpq_table(AU_A, swift_table(9), {{4, (void *)re_more}, AUV(8, 7002180, AuAny, AuW), AUV(0x10, 7002181, AuNo, AuW)}); }
static void mild_refs(Rng &r, U list, U n, U many, U first) { for (U k = 0; k < many; k++) swift_ref(r, list + k * 0x1c, 0x14, brief_thing(k), n, first + k); }   // (all there)
static void mild_part(U at, U first, U second, bool is_first, bool is_second, U table) {   // (what lets it go: both as a whole and as its part)
    keen_family(at, first, second, is_first, is_second), rpq_table(at, swift_table(table), {AUV(0, 7002182, AuAny, AuW, AuW), {4, (void *)rsr_class}}), rpq_table(at + 0x30, swift_table(table + 1), {AUV(0, 7002183, AuAny, AuW, AuW)});
}

static void mild_pool_piece(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13ce3bc, 1, 0x74, 0), apt_linked(IC_SELF + 0x94), ic_self(0x8c) = (U)(r.range(0, 2) ? 6 : r.range(5, 7)), ic_self(0x80) = r.range(0, 2) ? ic_p(AU_A + 4) : 0;
}
static U __fastcall mild_disk(U **kind) { return re_note_bytes(0xc16d10, *kind), dev_next() % 5 ? ic_p(AU_B) : 0; }
static U __thiscall mild_looks_in(U self, U **folder) { return h6_note<0x7002184>(self), re_note_bytes(0x7002184, *folder), dev_next(); }
static U __thiscall mild_dot(U **text, U letter, U from) { return dev_note(0xbcf540, letter & 0xffff), dev_note(0xbcf540, from), re_note_bytes(0xbcf540, *text), dev_next() % 6 - 1; }
static void mild_names(Rng &r) {
    brief_fresh(r), mild_files(), rpq_table(AU_B, swift_table(0), {{0x34, (void *)mild_looks_in}}), glad_list(IC_SELF + 4, AU_D, (U)r.range(0, 4), BRIEF_THINGS, 0x200);
    for (U k = 0; k < 4; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x2c) = r.next();
}
static void mild_pool(Rng &r) {   // a square of a pool, and those beside it
    brief_fresh(r), due_of(r, IC_SELF, 0x13ce3d8, 1, 0x174, 0), rpv_global(0x13cdfe4) = ic_p(AU_A), apt_byte(r, AU_A + 0x2c, 1), ic_self(0x128) = (U)r.range(0, 9), ic_self(0x12c) = (U)r.range(0, 9);
    ic_self(0x140) = r.next() & ~(U)(r.range(0, 1) ? 0x1000 : 0) & ~(U)(r.range(0, 1) ? 1 : 0), ic_self(0x120) = (U)(r.range(0, 3) ? 0 : r.range(0, 1) ? 5 : r.range(1, 7)), arena<U>(0x60)[0] = (U)r.range(-9, 9), arena<U>(0x60)[1] = (U)r.range(-9, 9);
    for (U k = 1; k < 4; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x138) = r.range(0, 3) ? ic_self(0x138) : r.next(), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x140) &= r.range(0, 1) ? ~0u : ~0x1c00u;
    if (r.range(0, 1)) apt_set(IC_SELF + 0x288 + (U)r.range(0, 3), (uint8_t)0);
}
static U __fastcall mild_corner(U corner, U beside) { return h6_note<0xaad1b0>(corner & 0xff, beside & 0xff), dev_next() % 3 ? dev_next() : dev_next() & ~0xffu; }
static void mild_sounds(Rng &r) {
    brief_fresh(r), rpv_global(0x13417cc) = 1, ic_self(0x95c) = ic_p(AU_A), ic_self(0x960) = (U)r.range(-1, 4), ic_self(0x420) = ic_p(AU_B), rpq_table(AU_B, swift_table(0), {{8, (void *)apt_matrix}}), apt_set(IC_SELF + 0x250, (uint8_t)r.range(1, 255));
    *arena<float>(IC_SELF + 0x1a0) = (float)r.range(-4, 9);
    for (U k = 0; k < 4; k++) {
        const U at = AU_A + k * 0x28;
        swift_ref(r, at, 0x18, brief_often(r) ? brief_thing(k) : 0, 1, k), *arena<U>(at) = (U)r.range(-1, 6), *arena<float>(at + 0x20) = (float)r.range(-4, 4), *arena<float>(at + 0x24) = (float)r.range(-1, 9), apt_set(BRIEF_THINGS + k * 0x200 + 0xc8, (uint8_t)(r.range(0, 3) == 0));
    }
}
static U __thiscall mild_says_over(U self, const U *where, U *text, U who, U none) { return h6_note<0x7516e0>(self, who, none), rpx_words<0x7516e0, 4>(where), nb_note(0x7516e0, text), --text[0], dev_next(); }
static U __thiscall mild_name_over(U self, const U *where, U *text) { return h6_note<0x751db0>(self), rpx_words<0x751db0, 4>(where), nb_note(0x751db0, text), --text[0], dev_next(); }
static void mild_person(Rng &r) {
    brief_fresh(r), rpv_global(0x12f4e84) = 1, rpv_global(0x130694c) = 1, swift_ref(r, IC_SELF, 0x2d0, r.range(0, 1) ? brief_thing(0) : 0, 1, 0), swift_ref(r, IC_SELF, 0x330, brief_often(r) ? brief_thing(1) : 0, 1, 1);
    rpv_global(0x13064e8) = r.range(0, 3) ? ic_p(AU_A) : 0, rpv_global(0x1306cd0) = r.range(0, 1) ? ic_p(AU_B) : 0, apt_byte(r, IC_SELF + 0x2b0, 5), apt_byte(r, IC_SELF + 0x2a4, 3), apt_byte(r, IC_SELF + 0x3f0, 1), ic_self(0x3ec) &= r.range(0, 5) ? ~0u : 0x1ffffff;
    ic_self(0x190) = (U)(r.range(0, 1) ? 0x11 : r.range(0, 1) ? 0x102 : r.next()), ic_self(0x1c0) = ic_p(AU_D), *arena<U>(AU_D + 0xc) *= (U)(r.range(0, 4) != 0), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 900);
    rpq_table(IC_SELF, swift_table(0), {{0x90, (void *)&due_name<0x7002185>}}), rpq_table(IC_SELF + 0x48, swift_table(1), {{0, (void *)&due_name<0x7002186>}}), rpq_table(BRIEF_THINGS, swift_table(2), {AUV(0x60, 7002187, AuUpTo<2>, AuW)});
}
static void mild_water_view(Rng &r) { brief_fresh(r), rpv_global(0x13d0e04) = r.next(), rpv_global(0x13d3184) = (U)r.range(-1, 6), rpv_global(0x1106dc0) = r.next() & (r.range(0, 1) ? ~0u : ~0xff0000u), rpv_global(0x1341838) = r.next(); }
static U __thiscall mild_line_has(U line, uint8_t *a, uint8_t *b, uint8_t *c, uint8_t *d, uint8_t *e, uint8_t *f, U kept, U blocks, U length) {
    h6_note<0x5e92a0>(line, kept & 0xff, blocks, length);
    for (uint8_t *one : {a, b, c, d, e, f}) dev_note(0x5e92a0, *one), *one = (uint8_t)(dev_next() % 3);
    return dev_next();
}
static void mild_trains(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5638, 0, 0x80, 1), due_of(r, IC_SELF, 0x12f5544, 1, 0x64, 0, true), apt_args(r), apt_byte(r, 0x64, 1), rpq_table(AU_A, swift_table(0), {AUV(0, 7002188, AuAny, AuW, AuW)}); }
static void mild_track_ride(Rng &r) {
    brief_fresh(r), rpv_global(0x1310f90) = 1, swift_ref(r, IC_SELF, 0x1e0, brief_often(r) ? brief_thing(0) : 0, 1, 0), swift_ref(r, IC_SELF, 0x1fc, brief_often(r) ? brief_thing(1) : 0, 1, 1), apt_byte(r, IC_SELF + 0x2b4), apt_byte(r, IC_SELF + 0x2b5);
    glad_list(IC_SELF + 0x29c, AU_B, (U)r.range(0, 3), AU_C, 0x10), ic_self(0x2b8) = r.range(0, 2) ? ic_p(AU_A + 4) : 0, ic_self(0x270) *= (U)r.range(0, 1), ic_self(0x220) = wordy_any();
}
static void mild_line_moves(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f54e0, 0, 0x64, 0), rpv_global(0x12f537c) = 1, ic_self(0xe4) = ic_p(AU_D), ic_self(0xe8) = (U)r.range(-1, 4), *arena<U>(0x60) = ic_p(0x70), *arena<float>(0x70) = r.real(-9, 9);
    for (U k = 0; k < 3; k++) {
        ic_self(0xec + k * 8) = ic_p(AU_A + k * 0x40), ic_self(0xf0 + k * 8) = (U)r.range(-1, 2);
        for (U i = 0; i < 2; i++) swift_ref(r, AU_A + k * 0x40 + i * 0x1c, 0x14, brief_thing(1 + k * 2 + i), 1, 1 + k * 2 + i), rpq_table(BRIEF_THINGS + (1 + k * 2 + i) * 0x200, swift_table(0), {AUV(0x20, 7002189, AuAny, AuW, AuW)});
    }
    ic_self(0x110) = ic_p(AU_C), ic_self(0x114) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) *arena<float>(AU_C + k * 0x30 + 0x24) = r.range(0, 3) ? r.real(-9, 90) : 0.f;
}
static void mild_members(Rng &r) { brief_fresh(r), rpv_global(0x130654c) = 1, ic_self(0xc) = ic_p(AU_A), ic_self(0x14) = (U)r.range(-1, 4), due_list(r, AU_A, 1, 4, 0), apt_args(r), apt_byte(r, 0x60, 1); }
static void mild_profit(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x134288c, 1, 0x2c, 0), rpv_global(0x1305dd8) = r.range(0, 1) ? ic_p(AU_A) : 0; }
static void mild_car_let_go(Rng &r) {
    brief_fresh(r), rpv_global(0x12f537c) = 0, rpv_global(0x12f5544) = 1, swift_ref(r, IC_SELF, 0x250, brief_often(r) ? brief_thing(0) : 0, 0, 0), swift_ref(r, IC_SELF, 0x58, brief_thing(1), 1, 1), apt_byte(r, BRIEF_THINGS + 0x5a8, 1);
    *arena<U>(0x60) = r.range(0, 4) ? brief_thing(0) : 0, ic_self(0x60) = (U)(r.range(0, 1) ? 8 : r.range(0, 1) ? 0x11 : r.range(0, 0x12)), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002190, AuAny, AuW, AuW)});
}
static U *__fastcall mild_loads(U *ref, U which) { return dev_note(0x803d30, which), feels_joined(ref, ic_p(0x1c000)), ref; }
static void mild_chosen(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f5564) = 0, rpv_global(0x12f5544) = 1, rpv_global(0x1341dc4) = 2, *arena<U>(0x60) = r.next(), *arena<U>(0x1c00c) = r.range(0, 6) ? ic_p(AU_A) : 0;
    mild_part(AU_A, 0, 1, r.range(0, 2) != 0, r.range(0, 4) != 0, 0), swift_ref(r, AU_A + 0x30, 0x114, brief_often(r) ? brief_thing(0) : 0, 1, 0), swift_ref(r, AU_A + 0x30, 0x170, brief_often(r) ? brief_thing(1) : 0, 2, 1);
    ic_self(0x188) = ic_p(AU_B), rpv_global(0x12f8084) = r.range(0, 1) ? ic_p(AU_C) : 0, rpq_table(IC_SELF, swift_table(2), {AUV(0, 7002191, AuAny, AuW, AuW)});
}
static void mild_supports(Rng &r) {
    brief_fresh(r), rpv_global(0x12f52bc) = 0, rpv_global(0x12f5284) = 1, *arena<U>(0x60) = r.next(), glad_list(IC_SELF + 0x78, AU_A, (U)r.range(0, 3), AU_B, 0x20), glad_list(IC_SELF + 0xc0, AU_A + 0x80, (U)r.range(0, 3), AU_B + 0x60, 0x20);
    for (U k = 0; k < 6; k++) swift_ref(r, AU_B + k * 0x20, 0x14, brief_often(r) ? brief_thing(k) : 0, k / 3, k);
}
static U __thiscall mild_line_put(U lines, U i, U **folder, U **name, U one) { return h6_note<0x68c370>(lines, i, one), nb_note(0x68c370, *folder), nb_note(0x68c371, *name), dev_next(); }
static void mild_file_list(Rng &r) { brief_fresh(r), mild_files(), ic_self(0x168) = ic_p(AU_B), ic_self(0x198) = wordy_any(), rpq_table(AU_B, swift_table(0), {AUV(0xe4, 7002192, AuAny, AuW)}); }
static U __thiscall mild_picture_made(U self, U a, U b, U shown, U *path, U how) { return h6_note<0x9abd00>(self, a, b, shown, how), nb_note(0x9abd00, path), --path[0], self; }
static void mild_pictures(Rng &r) { brief_fresh(r), mild_files(), arena<U>(0x60)[0] = wordy_any(), arena<U>(0x60)[1] = wordy_any(), arena<U>(0x60)[2] = r.next(), ic_self(0xc) = ic_p(AU_B), ic_self(0x10) = (U)r.range(0, 4), ic_self(0x18) *= (U)r.range(0, 1); }
static void __fastcall mild_dropped(U which, const U *where, const U *way) { dev_note(0x79d200, which), rpx_words<0x79d200, 3>(where), rpx_words<0x79d200, 13>(way); }
static void mild_hands(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1309020) = 1, swift_ref(r, IC_SELF, 0x118, brief_thing(0), 1, 0), au_floats(r, BRIEF_THINGS + 0x50, BRIEF_THINGS + 0x8c, 9);
    const U i = (U)r.range(0, 6);
    for (U k = 0; k < 7; k++) ic_self(0x60 + k * 0x14) = ic_p(AU_D + k * 0x20), *arena<U>(AU_D + k * 0x20 + 0xc) = r.range(0, 5) ? ic_p(AU_C + k * 0x10) : 0;
    quick_link(0x5c + i * 0x14, 0), arena<U>(0x60)[0] = i, arena<U>(0x60)[1] = brief_thing(2), ic_self(0x40) = (U)(r.range(0, 1) ? i : (U)r.range(-1, 6)), *arena<U>(0x80) = r.range(0, 5) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0xa0) = ic_p(AU_B), *arena<U>(AU_B + 0x54) = (U)r.range(-1, 5);
    for (U k = 0; k < 7; k++) ic_self(0xe8 + k * 4) = r.range(0, 3) ? ic_p(AU_B + 0x100 + k * 0x10) : 0, rpq_table(AU_B + 0x100 + k * 0x10, swift_table(0), {AUV(0x10, 7002193, AuMaybe<AU_C>, AuW)});
}
static U *__thiscall mild_line_refers(U line, U *ref) { return dev_note(0x825b20, line), feels_joined(ref, nt_handle(line)), ref; }
static void mild_put_down(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130bbec) = 0, rpv_global(0x12f5608) = 1, rpv_global(0x130b5c8) = 2, *arena<U>(0x60) = r.next(), swift_ref(r, IC_SELF, 0x130, r.range(0, 5) ? brief_thing(0) : 0, 0, 0), quick_link(0x11c, 0);
    U *const b = arena<U>(BRIEF_REFS);
    b[13] = r.range(0, 1) ? b[12] : 0, b[12] = r.range(0, 3) ? b[12] : 0, swift_ref(r, BRIEF_THINGS, 0xa8, brief_often(r) ? brief_thing(1) : 0, 2, 1), swift_ref(r, AU_A, 0xa8, brief_often(r) ? brief_thing(2) : 0, 2, 2), steady_family(AU_B, r.range(0, 1) ? 1 : 2, true);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 2) ? ic_p(AU_B) : 0;
}
static void __thiscall mild_area(U *area, const U *taken) { dev_note(0x8439b0, 1); for (U i = 0; i < 6; i++) dev_note(0x8439b0, taken[i]), area[i] = taken[i]; }
struct MildArea { U words[11]; };
static U __thiscall mild_put_on_map(U map, MildArea its) { return dev_note(0x735d20, map), rpx_words<0x735d20, 11>(its.words), dev_next(); }
static U *__thiscall mild_square(U map, U *to, U which) { return h6_note<0x7338d0>(map, which), to[0] = dev_next(), to[1] = dev_next(), to; }
static void mild_footprint(Rng &r) {
    apt_design(r, 0x3c0), ic_self(0x3a8) = ic_p(AU_A), ic_self(0x3d4) = (U)r.range(-1, 9), rpq_table(BRIEF_THINGS + 0x40, swift_table(0), {{0x1c, (void *)rpg_placed}}), rpq_table(IC_SELF, swift_table(1), {AUV(0x138, 7002194, AuUpTo<3>, AuW)});
    if (r.range(0, 7) == 0) swift_ref(r, IC_SELF, 0x3c0, 0, 0, 0);
    for (U k = 0; k < 2; k++) *arena<U>(AU_A + k * 0x18) = ic_p(AU_B + k * 0x40), *arena<U>(AU_B + k * 0x40 + 4) &= r.range(0, 5) ? ~0x10000u : ~0u, *arena<U>(0x80 + k * 4) = r.range(0, 3) ? ic_p(AU_D + k * 0x80) : 0, *arena<U>(AU_C + 0x80 + k * 4) = (U)r.range(-1, 3);
}
static void __thiscall mild_shown_at(U drawing, const U *at, const U *way, float size) {
    h6_note<0x481ef0>(drawing, (U)(uintptr_t)at), dev_note(0x481ef0, rh_bits(size)), dev_note(0x481ef0, way[12]);
    for (U i = 0; i < 12; i++) if (i % 4 < 3) dev_note(0x481ef0, way[i]);
}
static void mild_light(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f565c, 1, 0x54, 0, true), *arena<float>(0x60) = (float)r.range(0, 8) / 4, *arena<U>(AU_A + 0x70) = (U)(r.range(0, 6) ? 2 : r.range(0, 4)), *arena<U>(BRIEF_THINGS + 0x134) = (U)r.range(3, 7), rpv_global(0x12f54c0) = (U)r.range(0, 3) * r.next();
    *arena<float>(IC_SELF + 0x64) = (float)r.range(0, 20) / 4, *arena<float>(IC_SELF + 0x70) = (float)r.range(0, 12) / 4, *arena<float>(IC_SELF + 0x68) = r.real(-9, 9), ic_self(0x6c) = (U)r.range(-1, 2), ic_self(0x90) = ic_p(AU_C), ic_self(0x94) = (U)r.range(-1, 4), au_floats(r, AU_B + 0x30, AU_B + 0x40, 90);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x2c, 7002195, AuAny, AuW)}), rpq_table(BRIEF_THINGS + 0xe0, swift_table(1), {AUV(0x1c, 7002196, AuAt<AU_B>, AuW)});
}
static void mild_view(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x13112f0, 1, 0x54, 0), arena<U>(0x60)[0] = r.range(0, 9) ? ic_p(AU_D) : 0, apt_byte(r, 0x64, 1), rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(AU_C) : 0, *arena<U>(AU_C + 0x48) *= (U)r.range(0, 1);
    apt_byte(r, IC_SELF + 0x60 + 0x1a7, 1), *arena<U>(AU_A + 0x84) = ic_p(AU_B), due_model(AU_B), rpq_table(IC_SELF + 0xc, swift_table(0), {AUV(0x14, 7002197, AuAny, AuW)});
}
template <U AT> static U __thiscall mild_frame_of(U self, U time) { return h6_note<AT>(self, time), dev_next() % 5 - 1; }
static U __thiscall mild_frame_near(U self, U bone, U from, U way, U *how) { return h6_note<0x98e4f0>(self, bone, from, way), *how = dev_next(), dev_next() % 4 - 1; }
static void __thiscall mild_frame_put(U pose, U bone, U from, U how, U to, U how_to, U part) { au_note<0x9933f0>(pose), h6_note<0x9933f0>(bone, from, how, to, how_to, part); }
static void mild_pose(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x13ce450, 1, 0xc8, 0, true), *arena<U>(BRIEF_THINGS + 0x40) = ic_p(AU_A), *arena<float>(0x60) = (float)r.range(-4, 20) / 2, ic_self(0x104) = ic_p(AU_B), ic_self(0x108) = (U)r.range(-1, 4);
    float when = (float)r.range(-2, 2);
    for (U k = 0; k < 6; k++) *arena<float>(AU_A + k * 0x20) = when, when += r.real(0.1f, 5);
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 0x58 + 4) = ic_p(AU_D + k * 0x10), *arena<U>(AU_D + k * 0x10 + 0xc) *= (U)(r.range(0, 2) != 0);
}
static void mild_renderer(Rng &r) { brief_fresh(r), apt_args(r), ic_self(0x2f0) = (U)(r.range(0, 9) ? r.range(0, 7) : -1); }
static void mild_piece_copied(Rng &r) {
    const U from = BRIEF_THINGS + 0x800;
    brief_fresh(r), nt_handles(), arena<U>(0x60)[0] = brief_thing(0), arena<U>(0x60)[1] = ic_p(from), ic_self(0x138) = wordy_any(), *arena<U>(from + 0x138) = r.range(0, 4) ? wordy_any() : ic_self(0x138);
    rpv_global(0x12f561c) = 1, swift_ref(r, from, 0x1b0, r.range(0, 2) ? brief_thing(1) : 0, 1, 1), swift_ref(r, IC_SELF, 0x1b0, brief_thing(2), 1, 2);
}
static void mild_ride_begun(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = ic_p(AU_A), ic_self(0x37c) = wordy_any(), ic_self(0x380) = wordy_any(), *arena<U>(AU_A + 0xb4) = wordy_any(), *arena<U>(AU_A + 0xb8) = wordy_any(), ic_self(0x6f4) = ic_p(AU_B), *arena<U>(AU_B + 0x1b4) *= (U)r.range(0, 1);
    apt_set(AU_C + 1, (uint8_t)r.range(1, 5)), rpq_table(IC_SELF, swift_table(0), {AUV(0x28, 7002198, AuAny, AuW)});
}
static void mild_structures(Rng &r) { brief_fresh(r), rpv_global(0x1341dcc) = 0, rpq_table(AU_B, swift_table(0), {{0x34, (void *)mild_looks_in}}); }
static U __thiscall mild_ride_read(U file, U *name) { return dev_note(0xa54e10, file), nb_note(0xa54e10, name), --name[0], dev_next() % 4 ? ic_p(AU_A) : 0; }
static U __fastcall mild_described(U **path, U **kind) { return nb_note(0x803040, *path), re_note_bytes(0x803040, *kind), dev_next() % 5 ? ic_p(AU_B) : 0; }
static void mild_saved_ride(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.next(), ic_self(0xe4) = wordy_any(), ic_self(0xe8) = r.range(0, 1) ? ic_p(AU_A) : 0, ic_self(0x10c) = wordy_any(), rpv_global(0x12f7ecc) = 0, mild_part(AU_B, 0, 1, true, false, 0), rpq_table(IC_SELF, swift_table(2), {AUV(0, 7002199, AuAny, AuW, AuW)});
    U k = 0;
    for (U at : {0xfc, 0x100, 0x104, 0x110}) ic_self(at) = ic_p(AU_C + k++ * 8);
}
static void mild_firework(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.range(0, 6) ? ic_p(AU_A) : 0, ic_self(0xf0) = r.range(0, 2) ? ic_p(AU_A + 0x20) : 0, *arena<U>(AU_A + 4) = ic_p(AU_B), *arena<U>(AU_A + 0x24) = ic_p(AU_B + 0x40), *arena<U>(AU_B + 0x18c) = ic_p(AU_D), *arena<U>(AU_B + 0x1cc) = ic_p(AU_D + 0x10);
    *arena<U>(AU_B + 0x194) = (U)r.range(-1, 4), ic_self(0xf4) *= (U)(r.range(0, 5) != 0), *arena<U>(0x80) = r.range(0, 5) ? ic_p(AU_C) : 0, *arena<U>(AU_C + 0x48) = r.range(0, 5) ? ic_p(AU_C + 0x80) : 0, *arena<U>(AU_C + 0x80 + 0xcc) *= (U)(r.range(0, 5) != 0);
    for (U k = 0; k < 2; k++) rpq_table(AU_D + k * 0x10, swift_table(0), {AUV(0xf8, 7002200, AuAny, AuW, AuW)});
}
static void mild_structure_names(Rng &r) {
    brief_fresh(r), mild_files(), ic_self(0) = wordy_any(), ic_self(4) = ic_p(AU_B), ic_self(8) = (U)r.range(0, 5), ic_self(0xc) = (U)r.range(0, 5), glad_list(IC_SELF + 0x10, AU_C, (U)r.range(0, 3), AU_D, 0x10);
    for (U k = 0; k < 24; k++) *arena<U>(AU_B + k * 4) = wordy_any();
    for (U k = 0; k < 4; k++) rpq_table(AU_D + k * 0x10, swift_table(0), {AUV(4, 7002201, AuAny, AuW)});
}
static U __thiscall mild_known(U self, U **name) { return dev_note(0xa03df0, self), nb_note(0xa03df0, *name), dev_next() % 3 ? ~0u : dev_next() % 9; }
static float __thiscall mild_along(U self, U from, U to) { return h6_note<0x5dbba0>(self, from, to), rpx_float(); }
static void __fastcall mild_levels(const U *a, const U *b, U part, U *to) {
    dev_note(0x581490, a[1]), dev_note(0x581490, b[1]), dev_note(0x581490, part), to[2] = dev_next();
}
static U __thiscall mild_levels_of(U self, U *levels) { return h6_note<0x5bf340>(self, levels[1], levels[2]), levels[2] = dev_next(); }
static U __thiscall mild_levels_put(U self, const U *levels) { return h6_note<0x5bf3e0>(self, levels[1], levels[2]), dev_next(); }
static void mild_rows(Rng &r) { brief_fresh(r), swift_pieces(r, 0x12f5608), arena<U>(0x60)[0] = brief_thing(1), arena<U>(0x60)[1] = r.range(0, 5) ? brief_thing((U)r.range(1, 4)) : 0, *arena<float>(IC_SELF + 0x108) = r.real(0, 400); }
static U __thiscall mild_named(U self, U *text) { return dev_note(0x98e690, self), nb_note(0x98e690, text), --text[0], dev_next() % 4 ? 1 : 0; }
static U __thiscall mild_named_in(U self, U *text, U colour) { return h6_note<0x98b4c0>(self, colour), nb_note(0x98b4c0, text), --text[0], dev_next() % 4 ? 1 : 0; }
static void mild_show(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce450) = 1, rpv_global(0x13ce47c) = 1, rpv_global(0x1341344) = 2, *arena<U>(0x60) = ic_p(0x70), *arena<U>(0x70) = ic_p(AU_C), ic_self(0x2c) = ic_p(AU_A), ic_self(0x30) = (U)r.range(-1, 5);
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = r.range(0, 5) ? ic_p(AU_D + k * 0x10) : 0, *arena<U>(AU_D + k * 0x10 + 0x1a0) = (U)r.range(0, 9);
    for (U k = 0; k < 5; k++) {
        U *const row = arena<U>(AU_A + k * 0x28);
        row[0] = (U)r.range(0, 3), row[1] = (U)r.range(-1, 8), row[2] = wordy_any(), row[4] = ic_p(AU_C + 0x80 + k * 0x10), *arena<U>(AU_C + 0x8c + k * 0x10) *= (U)r.range(0, 1);
    }
    swift_ref(r, IC_SELF, 0x24, brief_often(r) ? brief_thing(0) : 0, 1, 0), *arena<U>(BRIEF_THINGS + 0x4c) = (U)r.range(-1, 3), *arena<U>(BRIEF_THINGS + 0x40) = ic_p(AU_B);
    for (U k = 0; k < 3; k++) swift_ref(r, AU_B + k * 0x20, 0x18, brief_often(r) ? brief_thing(1 + k) : 0, 1, 1 + k), steady_family(BRIEF_THINGS + (1 + k) * 0x200, 2, r.range(0, 3) != 0);
}
static void mild_middle(Rng &r) {
    brief_fresh(r), rpv_global(0x130b540) = 1, ic_self(0x48) = ic_p(AU_A);
    const int many = r.range(1, 5);
    mild_refs(r, AU_A, 1, 5, 0), ic_self(0x6c) = (U)many, ic_self(0x88) = (U)r.range(0, many - 1), arena<U>(0x60)[0] = (U)r.range(0, 1), arena<U>(0x60)[1] = (U)r.range(-1, many - 1);
    const int most = r.range(0, 1) ? 5 : 255;
    for (U k = 0; k < 5; k++) apt_set(BRIEF_THINGS + k * 0x200 + 0xf8, (uint8_t)r.range(0, most)), apt_set(BRIEF_THINGS + k * 0x200 + 0xf9, (uint8_t)r.range(0, most));
}
static void __thiscall mild_kinds(U *all, U many) { h6_note<0x5d3c50>(0, all[0], all[1], many), all[0] = (U)(uintptr_t)re_alloc(many * 4), all[1] = many; }
static U __thiscall mild_laid(U line, U kind, U piece, const U *as) { return h6_note<0x5e6910>(line, kind, piece), rpx_words<0x5e6910, 4>(as), brief_thing(1 + dev_next() % 4); }
static void mild_course(Rng &r) {
    brief_fresh(r), swift_pieces(r, 0x12f5608), rpv_global(0x12f54e0) = 0, swift_ref(r, IC_SELF, 0x64, brief_often(r) ? brief_thing(0) : 0, 0, 0), arena<U>(0x60)[0] = ic_p(AU_B), arena<U>(0x60)[1] = brief_thing((U)r.range(1, 3)), *arena<U>(AU_B) = (U)r.range(-1, 4), *arena<U>(AU_B + 4) = ic_p(AU_C);
    for (U k = 1; k <= 4; k++) apt_set(BRIEF_THINGS + k * 0x200 + 0x190, (uint8_t)r.range(0, 1));
}
static void mild_animal(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13cea98, 1, 0x128, 5), rpv_global(0x13ceee8) = r.next(), ic_self(0x1fc) = r.range(0, 1) ? ic_p(AU_C) : 0, rpq_table(AU_C, swift_table(1), {AUV(0, 7002202, AuAny, AuW, AuW)});
    const U many = (U)r.range(0, 4);
    glad_list(IC_SELF + 0x1d4, AU_A, many, AU_B, 0x40);
    for (U k = 0; k < 4; k++) quick_link(AU_B + k * 0x40 + 8 - IC_SELF, k), *arena<U>(AU_B + k * 0x40) = wordy_any();
    if (many && r.range(0, 3) == 0) *arena<U>(AU_A + (many - 1) * 0x10 + 8) = 0;
    for (U at : {0x10c, 0x108, 0x104}) ic_self(at) = wordy_any();
}
static U __thiscall mild_effect(U all, U many, U a, U b, U spread, U c, U d, U e, U f, U g, const U *from, U speed, U below, U h, U i, U j, U k, U l) {
    return h6_note<0x950e10>(all, many, a, b, spread, c, d, e, f, g, speed, below, h, i, j, k, l), rpx_words<0x950e10, 3>(from), dev_next();
}
static U __thiscall mild_does(U self, MildArea what) { return h6_note<0x7002203>(self, what.words[0]), dev_next(); }
static U __fastcall mild_word_none(U *what) { return au_note<0x42e030>((U)(uintptr_t)what), dev_next(); }
static void mild_sick(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x130694c, 1, 0x330, 0), rpv_global(0x133a380) = r.next(), rpv_global(0x13417d0) = r.next(), ic_self(0x504) = (U)r.range(-1, 4), *arena<U>(0x60) = (U)(r.range(0, 1) ? 4 : r.range(-1, 6));
    rpq_table(IC_SELF, swift_table(0), {AUV(0xcc, 7002204, AuYes, AuW, AuW), {0xe0, (void *)mild_does}});
}
static U *__fastcall mild_whole_path(U **to, const char *folder, U **name) { return folder ? ra_letters(0x438960, folder) : dev_note(0x438960, 0), re_note_bytes(0x438960, *name), *to = re_text(re_one_of(RE_WORDS), true), (U *)to; }
static U __thiscall mild_read(const U *reader, U **path) { return dev_note(0x7faf90, reader[0]), nb_note(0x7faf90, *path), dev_next(); }
static U __fastcall mild_read_none(const U *reader) { return dev_note(0x7fafb0, reader[0]), dev_next(); }
static void mild_startup(Rng &r) { brief_fresh(r), mild_files(), rpv_global(0x10edac0) = (U)r.range(0, 1) * r.next(), rpv_global(0x134297c) = (U)r.range(0, 1) * r.next(); }
static U **__thiscall mild_archive(U all, U **to, U **file) { return dev_note(0xc3d0e0, all), re_note_bytes(0xc3d0e0, *file), *to = re_text(re_one_of(RE_WORDS), true), to; }
static U **__thiscall mild_inside(U **start, U **to, U **rest) { return re_note_bytes(0x7fbff0, *start), re_note_bytes(0x7fbff1, *rest), *to = re_text(re_one_of(RE_WORDS), true), to; }
static void mild_path(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = ic_p(0x70), arena<U>(0x60)[1] = ic_p(0x74), *arena<U>(0x74) = wordy_text(re_one_of(RE_WORDS), true), ic_self(0x24) = wordy_text(re_one_of(RE_WORDS), true), ic_self(0x5c) *= (U)r.range(0, 1), ic_self(0x60) *= (U)r.range(0, 1); }
static U __thiscall mild_leaves(U one, U to) { return h6_note<0xa97f70>(one, to), ic_self(0x1c4) = *(U *)(uintptr_t)ic_self(0x1c4); }
static void mild_tile(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13cde74) = 1, *arena<U>(0x60) = ic_p(AU_D), glad_list(IC_SELF + 0x1c4, AU_A, (U)r.range(0, 4), AU_B, 0x10);
    for (U k = 0; k < 4; k++) swift_ref(r, IC_SELF, 0x228 + k * 0x1c, r.range(0, 1) ? brief_thing(k) : 0, 1, k), quick_link(0x214 + k * 0x1c, k);
}
template <U WHO, U NAME, U SAYS> static void mild_own_name(Rng &r) { brief_fresh(r), ic_self(WHO) = r.range(0, 4) ? ic_p(AU_A) : 0, *arena<U>(AU_A + NAME) = due_words(r), ic_self(SAYS) = wordy_any(); }
static void __thiscall mild_drawn(U square, U how, U x, U y, const U *high, const U *low, U a, U sides, U picture, U b, U c, U d) { h6_note<0x843d60>(square, how & 0xff, x, y, high[0], low[0], a, sides, picture, b, c, d); }
static void mild_tile_shown(Rng &r) {
    brief_fresh(r), apt_args(r), arena<U>(0x60)[0] = (U)r.range(0, 2), arena<U>(0x60)[1] = (U)r.range(0, 1), rpv_global(0x13ce028) = 1, rpv_global(0x130b5c8) = 0, rpv_global(0x13cdfe4) = ic_p(AU_D), apt_byte(r, AU_D + 0x2c, 1);
    apt_byte(r, IC_SELF + 0x20c, 1), apt_byte(r, IC_SELF + 0x20d, 1), apt_byte(r, IC_SELF + 0x144, 1), apt_set(IC_SELF + 0x48, (uint8_t)r.range(0, 2)), apt_set(IC_SELF + 0x20f, (uint8_t)r.range(0, 1)), ic_self(0x128) = (U)r.range(0, 3), ic_self(0x12c) = (U)r.range(0, 1) + (r.next() & ~0xffu);
    glad_list(IC_SELF + 0x1c4, AU_A, (U)r.range(0, 3), BRIEF_THINGS, 0x200), swift_ref(r, IC_SELF, 0x1ac, r.range(0, 3) ? brief_thing(3) : 0, 1, 3), swift_ref(r, BRIEF_THINGS + 0x600, 0x164, r.range(0, 2) ? brief_thing(4) : 0, 1, 4), swift_ref(r, BRIEF_THINGS + 0x800, 0x164, r.range(0, 2) ? brief_thing(5) : 0, 1, 5), swift_ref(r, BRIEF_THINGS + 0xa00, 0x164, 0, 1, 6);
    for (U k = 3; k < 6; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0xa8, brief_often(r) ? brief_thing(k - 3) : 0, 0, k + 4);
    rpq_table(IC_SELF + 0x40, swift_table(0), {AUV(0x18, 7002205, AuAny, AuW), AUV(0x10, 7002206, AuAny, AuW, AuW, AuW), {0x1c, (void *)rpg_placed}});
    *arena<U>(AU_B + 0x54) = ic_p(AU_B + 0x80), *arena<U>(AU_B + 0xa4) = ic_p(AU_C), apt_set(AU_B + 0x84, (uint8_t)r.range(0, 3)), au_floats(r, AU_C, AU_C + 0x180, 90);
    for (U k = 0; k < 8; k++) *arena<U>(AU_C + k * 0x18 + 0x14) = r.range(0, 1) ? ic_p(AU_C + 0x100 + k * 0x10) : 0;
}
static void mild_group(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.next(), *arena<U>(AU_A + 0x48) = (U)r.range(-1, 4);
    for (U k = 1; k < 4; k++) rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {{0x90, (void *)&due_name<0x7002207>}}), au_floats(r, BRIEF_THINGS + k * 0x200 + 0x80, BRIEF_THINGS + k * 0x200 + 0x8c, 900);
}
static U **__stdcall mild_plain(U **to, U **from) { return nb_note(0xcef120, *from), *to = (U *)(uintptr_t)wordy_any(), to; }
static void mild_find(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(0x70), *arena<U>(0x70) = wordy_any(), arena<U>(0x60)[1] = (U)r.range(-1, 2), ic_self(0x2c) = (U)r.range(-1, 5), ic_self(0x34) = ic_p(AU_A);
    for (U k = 0; k < 5; k++) *arena<U>(AU_A + k * 4) = glad_letters(r, AU_B + k * 0x20);
}
static void mild_particles(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x1341524, 1, 0x2c, 0), *arena<U>(0x60) = r.next(); }
static void mild_photos(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13ce570) = 1, rpv_global(0x13ce548) = r.next(), ic_self(0x40) = ic_p(AU_B), ic_self(0x44) = (U)r.range(-1, 4), ic_self(0x48) = ic_p(AU_C);
    for (U k = 0; k < 4; k++) swift_ref(r, AU_B + k * 0x1c, 0x14, r.range(0, 1) ? brief_thing(k) : 0, 1, k), *arena<U>(AU_C + k * 4) = wordy_any();
}
static void __stdcall mild_ended(U **items, U size, U many, U by) { h6_note<0xddcf39>(0, size, many, by); for (U k = 0; k < many; k++) nb_note(0xddcf39, items[k]); }
static void mild_found(Rng &r) {
    brief_fresh(r), mild_files(), arena<U>(0x60)[0] = wordy_any(), arena<U>(0x60)[1] = (U)r.range(0, 1), ic_self(0x24) = ic_p(AU_B), ic_self(0x28) = (U)r.range(-1, 6), ic_self(0x3c) = (U)(r.range(0, 1) ? 2 : r.range(0, 4));
}
static void mild_waits(Rng &r) {
    apt_design(r, 0x3c0), ic_self(0xa8) = ic_p(AU_A), *arena<U>(AU_A + 0x30) &= r.range(0, 4) ? ~0x10u : ~0u, ic_self(0xe4) = (r.next() & ~0x4000u) | (r.range(0, 1) ? 0x4000 : 0), ic_self(0x294) = ic_p(AU_B), *arena<U>(AU_B + 4) = r.range(0, 1) ? 0x19 : r.next();
}
static U __thiscall mild_button_is(U self, U **says) { return h6_note<0x7002208>(self), nb_note(0x7002208, *says), *says = (U *)(uintptr_t)wordy_any(), (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __thiscall mild_button_is_too(U self, U **says) { return h6_note<0x7002209>(self), nb_note(0x7002209, *says), *says = (U *)(uintptr_t)wordy_any(), (dev_next() & ~0xffu) | (dev_next() % 2); }
static void mild_buttons(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = (U)(r.range(0, 2) == 0), ic_self(0xf8) = r.range(0, 7) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(0), {{0x17c, (void *)mild_button_is}, {0x180, (void *)mild_button_is_too}, {0x184, (void *)mild_button_is}});
    U k = 0;
    for (U at : {0x12c, 0x110, 0x118}) {
        const U button = AU_B + k++ * 0x200;
        ic_self(at) = r.range(0, 7) ? ic_p(button) : 0, *arena<U>(button + 0x124) = wordy_any(), rpq_table(button, swift_table(1), {AUV(0x108, 7002210, AuAny, AuW), AUV(0x10c, 7002211, AuAny, AuW)});
    }
}
static void mild_clear(Rng &r) {
    brief_fresh(r), swift_pieces(r, 0x12f5608, 0x94), swift_ref(r, IC_SELF, 0x94, brief_thing((U)r.range(1, 4)), 1, 5), arena<U>(0x60)[0] = ic_p(AU_B), ic_self(0xa0) = (U)r.range(0, 6), *arena<U>(AU_B + 0x11c) = (U)r.range(-3, 2), *arena<float>(AU_A + 0x128) = r.real(0, 90), *arena<float>(AU_B + 0x128) = r.real(0, 90);
    *arena<float>(0x64) = r.real(0, 120), *arena<float>(0x68) = (float)r.range(0, 1) * 30 + r.real(0, 40);
}
struct MildRef { U words[5]; };
static U __fastcall mild_handle(U object) { return au_note<0x805700>(object), ic_p(0x1c000 + dev_next() % 3 * 0x40); }
static U __thiscall mild_written(U **path, MildRef its) {
    nb_note(0x804d50, *path), dev_note(0x804d50, its.words[0]), dev_note(0x804d50, h6_at((void *)(uintptr_t)its.words[1])), dev_note(0x804d50, its.words[4] == (U)(uintptr_t)&its);
    ((U *)(uintptr_t)its.words[3])[0] = its.words[2], ((U *)(uintptr_t)its.words[2])[1] = its.words[3];
    return dev_next();
}
static void mild_pool_written(Rng &r) { brief_fresh(r), nt_handles(), *arena<U>(0x60) = wordy_any(), rpv_global(0x13cdfe4) = r.next(); }
static void mild_photo_name(Rng &r) { brief_fresh(r), *arena<U>(AU_A + 0x40) = wordy_any(), ic_self(0x1d4) *= (U)r.range(0, 1); }
static void mild_pays(Rng &r) {
    brief_fresh(r), rpv_global(0x130654c) = 0, rpv_global(0x130694c) = 1, rpv_global(0x1306194) = (U)r.range(0, 1) * r.next(), rpv_global(0x1305dd8) = r.range(0, 1) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x114) = (U)r.range(0, 50), ic_self(0x48) = (U)r.range(-1, 4), ic_self(0x60) = ic_p(AU_B);
    for (U k = 0; k < 4; k++) rsr_ref(r, AU_B + k * 0x14 + 4, brief_thing(k), 0, BRIEF_REFS + k * 0x40), swift_ref(r, BRIEF_THINGS + k * 0x200, 0x330, brief_often(r) ? brief_thing(7) : 0, 1, 4 + k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x44c) = (U)r.range(0, 120);
}
static void mild_shelters(Rng &r) { brief_fresh(r); }
static void mild_car_looks(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5338) = 1, rpv_global(0x130b5c8) = 0, swift_ref(r, IC_SELF + 0x1a8, 0x70, brief_thing(0), 1, 0), *arena<U>(BRIEF_THINGS + 0x40) = ic_p(AU_A), arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(AU_D) : r.next(), arena<U>(0x60)[1] = (U)r.range(-1, 5);
    for (U k = 0; k < 2; k++) *arena<U>(0x80 + k * 4) = r.range(0, 5) ? brief_thing(1 + k) : 0, swift_ref(r, BRIEF_THINGS + (1 + k) * 0x200, 0xa8, brief_thing(3 + k), 0, 1 + k), *arena<U>(BRIEF_THINGS + (3 + k) * 0x200 + 0x84) = r.range(0, 3) ? ic_p(AU_D) : r.next(), rpq_table(BRIEF_THINGS + (3 + k) * 0x200 + 0x68, swift_table(1), {AUV(4, 7002212, AuAny, AuW, AuW, AuW)});
    for (U k = 0; k < 4; k++) *arena<float>(AU_A + k * 0xe0 + 0x68) = (float)r.range(-1, 2), *arena<float>(AU_A + k * 0xe0 + 0x6c) = (float)r.range(-1, 2);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x138, 7002213, AuUpTo<4>, AuW)});
}
static void mild_car(Rng &r) {
    brief_fresh(r), nt_handles(), arena<U>(0x60)[0] = ic_p(AU_B), arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = r.next(), arena<U>(0x60)[3] = r.next(), arena<U>(0x60)[4] = r.next(), *arena<U>(AU_A + 0x290) = 0, *arena<U>(AU_C + 0x290) = (U)r.range(0, 1);
    *arena<U>(AU_B) = ic_p(AU_D), due_letters(AU_D, re_one_of(RE_WORDS)), apt_set(AU_B + 9, (uint8_t)r.range(1, 5)), *arena<U>(AU_B + 0xc) *= (U)r.range(0, 1), *arena<U>(AU_B + 0x128) *= (U)r.range(0, 1), *arena<U>(AU_B + 0x13c) *= (U)r.range(0, 1);
    *arena<U>(AU_B + 0x78) = (U)r.range(-1, 4), *arena<U>(AU_B + 0x68) = (U)r.range(-1, 4), ic_self(0x390) = (U)r.range(-1, 4), ic_self(0x394) = (U)r.range(-1, 4), rpv_global(0x10ee438) = (U)(r.range(0, 2) ? -1 : r.range(0, 4)), ic_self(0x42c) *= (U)(r.range(0, 5) != 0), ic_self(0x404) *= (U)(r.range(0, 3) != 0);
}
static U __thiscall mild_ground(U land, U x, U y, uint8_t *steep, uint8_t *water) { return h6_note<0x8bcc90>(land, x, y), *steep = (uint8_t)dev_next(), *water = (uint8_t)dev_next(), dev_next(); }
static void mild_looked_for(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x13d01dc, 1, 0x94, 0), quick_link(0x80, 0), quick_link(0x110, 1), ic_self(0x7c) = (U)(r.range(0, 1) ? 3 : r.range(0, 5));
}
static void mild_firework_ends(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x1310f90, 1, 0x16c, 0), quick_link(0x158, 0), ic_self(0x180) = r.range(0, 2) ? r.next() : ~0u, rpv_global(0x130b62c) = r.next(), rpv_global(0x1313c60) = r.range(0, 1) ? ic_p(AU_C) : 0;
    ic_self(0x2cc) = r.range(0, 1) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(1), {AUV(0, 7002214, AuAny, AuW, AuW)});
}
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_two = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; };
        const auto given_three = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); };
        const auto answers_two = [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]); };
        const auto answers_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto says_two = [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]) & 0xff; };
        const auto says_three = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; };
        const auto writes = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x70)); };
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)keen_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, wide = {0xbcfef0, (void *)h9d_wide}, put = {0xcd23a0, (void *)due_put}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                                      ref_by = {0x410c90, (void *)&keen_ref<0x410c90>}, handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW), no_handle = {0x805750, (void *)ra_no_handle}, wrong = {0x468450, (void *)glad_wrong}, no_bytes = {0xbd0520, (void *)glad_no_bytes}, writes_on = {0x6ae070, (void *)&keen_told<0x6ae070>},
                                      looks = AU(833850, AuAny, AuW), looks_as = AU(82fc00, AuAny, AuW, AuW), along = {0xbedac0, (void *)glad_along}, search = {0xbe5570, (void *)wordy_search}, searched = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, file_name = {0x4042d0, (void *)re_file_name}, with_bytes = {0xbd12c0, (void *)glad_with_bytes}, tidied = AU(cd2b50, AuAny, AuW),
                                      water = {0xabd1c0, (void *)&mild_thing<0xabd1c0, 1, U, U>}, folder = {0xc03a80, (void *)glad_folder}, disk = {0xc16d10, (void *)mild_disk}, part = {0xbd0e90, (void *)ruu_part}, ended = {0xddcf39, (void *)keen_each_ended}, chance = {0x475180, (void *)rpu_chance}, found = {0xbcee60, (void *)keen_found}, money = {0x6be770, (void *)quick_money},
                                      picture_goes = AU(869950, AuAny, AuW, AuW, AuW), hidden = AU(880f60, AuAny, AuW), placed = {0x843900, (void *)rpg_place};
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}}, files = {narrow, search, searched, file_name};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        std::vector<U> depths = {0x13d0e04, 0x13d3184, 0x1106dc0, 0x1341838};
        for (U k = 0; k < 5; k++) depths.push_back(0x133a010 + k * 4), depths.push_back(0x1339ffc + k * 4);
        au_tests({
            {0xa993d0, mild_pool_piece, nothing, wordy_texts({AU(8338b0, AuAny, AuW), AU(ab5130, AuAny, AuW, AuW), AU(aae290, AuAny, AuW), AU(aaf360, AuAny, AuW), AU(abcbb0, AuAny, AuW, AuW, AuW, AuW), ended, gone, tidied, AU(833c50, AuAny, AuW)}), {0x13ce3bc}, 2000},
            {0x744a90, mild_names, nothing, wordy_texts(with(files, {disk, {0x742360, (void *)&due_name<0x742360>}, known, {0xbcf540, (void *)mild_dot}, part, wide, {0x744550, (void *)&mild_told<0x744550>}})), {}, 1000},
            {0xaaf680, mild_pool, nothing, {water}, {0x13ce3d8, 0x13cdfe4}, 4000},
            {0x5114b0, mild_sounds, given, {AU(9d4fc0, AuAny, AuW, AuIn<3>), along, AU(9d5040, AuAny, AuW, AuIn<13>), AU(9d4e50, AuAny, AuW, AuW, AuW), AU(9d4ea0, AuAny, AuW)}, {0x13417cc}, 3000},
            {0x7cd380, mild_person, nothing, wordy_texts(with(joins, {{0x7516e0, (void *)mild_says_over}, AU(7cb120, AuAny, AuW), {0x7b6180, (void *)&mild_makes<0x7b6180, 0x1306cd0, AU_C, U>}, AU(7c08e0, AuAny, AuW, AuW), AU(4712b0, AuUpTo<2>, AuW), AU(6647e0, AuUpTo<2>, AuW), AU(783710, AuAny, AuW)})), {0x12f4e84, 0x130694c, 0x13064e8, 0x1306cd0}, 3000},
            {0x8ffc90, mild_water_view, answers, wordy_texts({{0xbdf160, (void *)&h6_lookup<0xbdf160>}, AU(9de570, AuAny, AuW)}), depths, 300},
            {0x59c270, mild_trains, given_two, {alloc, {0x5d49d0, (void *)&apt_line<0x5d49d0>}, {0x5e92a0, (void *)mild_line_has}, AU(532f10, AuMaybe<AU_A>, AuW), AU(55b870, AuFirst, AuW, AuW, AuW, AuW), AU(4aa270, AuAny, AuW, AuW), AU(536ee0, AuAny, AuW, AuW), AU(5dbd70, AuAny, AuW, AuW, AuW, AuW), AU(59ade0, AuAny, AuW, AuW, AuB, AuB), AU(532ea0, AuUpTo<4>, AuW), AU(532e30, AuAny, AuW, AuW), AU(558da0, AuAny, AuW)}, {0x12f5638, 0x12f5544}, 2000},
            {0x539c40, mild_track_ride, nothing, wordy_texts({hidden, AU(4c1740, AuAny, AuW, AuW), AUC(5435a0, AuAny), AU(53dcc0, AuAny, AuW, AuW), AU(533190, AuAny, AuW), AU(533dc0, AuAny, AuW), ended, gone, AU(4c48d0, AuAny, AuW)}), {0x1310f90}, 1000},
            {0x5e40d0, mild_line_moves, given, {AU(59acc0, AuAny, AuW), AU(5a7300, AuAny, AuW, AuW), AU(5da510, AuAny, AuW, AuW)}, {0x12f54e0, 0x12f537c}, 2000},
            {0x771f90, mild_members, given, {AU(759c50, AuAny, AuW), AU(7587f0, AuAny, AuW)}, {0x130654c}, 1000},
            {0xa2de90, mild_profit, nothing, wordy_texts({{0x4040f0, (void *)rpr_free_word}, ref_gone, {0xa30980, (void *)&due_name<0xa30980>}, put, AUC(6c1da0, AuAt<AU_A>), AU(a326a0, AuAny, AuW), AU(a301b0, AuAny, AuW), money, writes_on}), {0x134288c, 0x1305dd8}, 1000},
            {0xaaf900, mild_pool, given_two, {water, AU(aa0ce0, AuUpTo<47>, AuW, AuW, AuW, AuW, AuW), {0xaad1b0, (void *)mild_corner}}, {0x13ce3d8, 0x13cdfe4}, 6000},
            {0x563a30, mild_car_let_go, says_of, {}, {0x12f537c, 0x12f5544}, 2000},
            {0x66c250, mild_chosen, given, with({alloc}, wordy_texts({{0x803d30, (void *)mild_loads}, unlinked, AU(a067b0, AuFirst, AuW, AuW), AU(66a770, AuMaybe<AU_D>, AuW), {0x66ac40, (void *)&due_name<0x66ac40>}, {0x4c2100, (void *)&keen_told<0x4c2100>}, AU(5b75a0, AuAny, AuW, AuW), AU(4e1ca0, AuAny, AuW, AuW, AuW, AuW), {0x659770, (void *)&mild_makes<0x659770, 0x12f8084, AU_D, U>}, AU(659630, AuAny, AuW)})), {0x12f5564, 0x12f5544, 0x1341dc4, 0x12f8084}, 4000},
            {0x54c290, mild_supports, given, {AU(548ea0, AuAny, AuW, AuW), AU(549f20, AuAny, AuW, AuW)}, {0x12f52bc, 0x12f5284}, 1000},
            {0x6a8f90, mild_file_list, nothing, wordy_texts(with(files, {AU(687df0, AuAny, AuW), AU(685ac0, AuAny, AuW), {0x6879a0, (void *)&due_name<0x6879a0>}, AU(685a20, AuAny, AuW, AuW), wide, {0x68c370, (void *)mild_line_put}})), {}, 1000},
            {0x9ad0f0, mild_pictures, given_three, with({alloc}, wordy_texts(with(files, {AU(9a9f10, AuAny, AuW, AuW), with_bytes, {0x9abd00, (void *)mild_picture_made}, AU(9aa0a0, AuAny, AuW)}))), {}, 1000},
            {0x784320, mild_hands, says_of, {{0x46c0a0, (void *)&mild_same<0x46c0a0, 0x80>}, along, {0x79d200, (void *)mild_dropped}, AU(a28ce0, AuAny, AuW), let_go, no_handle, AU(7838d0, AuAny, AuW, AuW), AU(7caf00, AuAny, AuW)}, {0x1309020}, 3000},
            {0x783e40, mild_hands, given_two, {{0x46c0a0, (void *)&mild_same<0x46c0a0, 0x80>}, handle, unlinked, let_go, no_handle, AU(7838d0, AuAny, AuW, AuW), AU(7caf00, AuAny, AuW)}, {0x1309020}, 1000},
            {0x8260b0, mild_put_down, given, {AU(825a00, AuMaybe<AU_A>, AuW, AuW), looks_as, {0x825b20, (void *)mild_line_refers}, AU(5c0f80, AuAny, AuW, AuW), unlinked, AU(825b60, AuAny, AuW), handle, let_go, looks, AU(5c0e30, AuAny, AuW, AuW, AuW, AuW), AU(824670, AuAny, AuW)}, {0x130bbec, 0x12f5608, 0x130b5c8}, 4000},
            {0x4aa8e0, mild_footprint, nothing, {AU(bb5120, AuUpTo<2>, AuW), AUC(47dbd0, AuAny), AU(734360, AuAny, AuW, AuW), placed, AU(532e30, AuAt<AU_C>, AuW, AuW), {0x7338d0, (void *)mild_square}, {0x8439b0, (void *)mild_area}, {0x735d20, (void *)mild_put_on_map}, {0x5316a0, (void *)&mild_same<0x5316a0, 0x80, U>}, {0x531730, (void *)&mild_same<0x531730, 0x84, U>}, AU(7359a0, AuAny, AuW, AuW, AuW, AuW)}, {0x130bbec, 0x130b5c8}, 3000},
            {0x5f1250, mild_light, says_of, {AU(4d18c0, AuAt<AU_A>, AuW), AU(5f0b70, AuAny, AuW, AuW), AU(5f0670, AuAny, AuW, AuW), AUC(481560, AuAny), {0x402c40, (void *)glad_colour}, AU(481620, AuAny, AuW, AuIn<3>, AuW, AuW, AuW), {0x481ef0, (void *)mild_shown_at}}, {0x12f565c, 0x12f54c0}, 4000},
            {0x8b9fe0, mild_view, says_two, {AUC_KEPT(0x8b7700), AU(8b6e80, AuAny, AuW), AU(8b70f0, AuAny, AuW), AUC(a63450, AuAt<AU_C>), AU(833850, AuAt<AU_A>, AuW), along, AU(8b6a80, AuAny, AuW)}, {0x13112f0, 0x13429a8}, 1000},
            {0x993a50, mild_pose, given, {AU(992b60, AuFirst, AuW, AuW, AuW, AuW), AU(992e60, AuAny, AuW), {0x988f60, (void *)&mild_frame_of<0x988f60>}, AU(98c7f0, AuSign, AuW, AuW), {0x98e4f0, (void *)mild_frame_near}, {0x9933f0, (void *)mild_frame_put}, AU(98c880, AuAny, AuW)}, {0x13ce450}, 4000},
            {0x993dd0, mild_pose, given, {alloc, AU(993a50, AuAny, AuW, AuW), AU(992b60, AuFirst, AuW, AuW, AuW, AuW), AUC_KEPT(0x98a6e0), AU(991c30, AuAny, AuW, AuW, AuW)}, {0x13ce450}, 500},
            {0xc72410, mild_renderer, answers_four, {alloc, AU(c07350, AuAny, AuW, AuW, AuW, AuW, AuW), AU(c71b30, AuAny, AuW), AU(c09090, AuAny, AuW, AuW, AuW, AuW, AuW), AU(c6fd50, AuAny, AuW, AuW), AU(be2030, AuFirst, AuW, AuW), AU(c061d0, AuAny, AuW)}, {}, 500},
            {0x5c42b0, mild_piece_copied, given_two, with({alloc}, wordy_texts({AU(84bb60, AuAny, AuW, AuW, AuW), AUC_KEPT(0x560f00), {0x5bff60, (void *)&auc_assigned<0x5bff60>}, AU(5cf390, AuFirst, AuW, AuW, AuW, AuW), AU(5cdec0, AuAny, AuW, AuW, AuW), AU(423fb0, AuAny, AuW, AuW)})), {0x12f561c}, 1000},
            {0x5ab770, mild_ride_begun, given, with({alloc}, wordy_texts(with(joins, {AUC_KEPT(0x4aa760), {0x5a3a30, (void *)&auc_assigned<0x5a3a30>}, AU(59ca00, AuFirst, AuW, AuW, AuW, AuW), AU(59e270, AuAny, AuW, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_C>, AuW), AU(5a1ad0, AuAny, AuW), known, AU(532f10, AuAt<AU_D>, AuW), AU(4aa270, AuAny, AuW, AuW)}))), {0x12f4b34, 0x12f54e0}, 1000},
            {0xa048f0, mild_structures, answers, wordy_texts(with(joins, {{0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, disk, narrow, AU(a045c0, AuAny, AuW)})), {0x1341dcc}, 500},
            {0xa565d0, mild_saved_ride, says_of, wordy_texts(with(joins, {{0xa54e10, (void *)mild_ride_read}, AU(a517a0, AuAny, AuW, AuW), {0xa561b0, (void *)&due_name<0xa561b0>}, AU(a51870, AuFloat, AuW), {0xa53580, (void *)&mild_name_by<0xa53580>}, {0xa53a90, (void *)&mild_name_by<0xa53a90>}, {0x803040, (void *)mild_described}, AU(63e310, AuAny, AuW, AuW)})), {0x12f7ecc}, 1000},
            {0x9a3f10, mild_firework, given, wordy_texts({AU(9a0af0, AuAny, AuW, AuW), {0x989090, (void *)&mild_same<0x989090, 0x80, U>}, AU(9888f0, AuAny, AuW, AuW), AU(99a080, AuAny, AuW, AuW), {0x99cc10, (void *)&due_name<0x99cc10>}, found, {0xbd0810, (void *)due_part}}), {}, 3000},
            {0xa045c0, mild_structure_names, nothing, wordy_texts(with(files, {{0xa03df0, (void *)mild_known}, wide, {0x460f20, (void *)glad_roomier}, part})), {}, 1000},
            {0x5dfba0, mild_rows, given_two, {{0x581220, (void *)steady_level}, {0xbce000, (void *)&h6cv<0xbce000, U>}, AU(5bd760, AuFloat, AuW, AuW), {0x5dbba0, (void *)mild_along}, {0x5bf340, (void *)mild_levels_of}, {0x581490, (void *)mild_levels}, {0x5bf3e0, (void *)mild_levels_put}, AU(5d97a0, AuUpTo<2>, AuW)}, {0x12f5608}, 4000},
            {0x9d7b00, mild_show, answers_of, wordy_texts({AU(9905e0, AuFirst, AuW, AuW, AuW, AuW), AU(98d860, AuAny, AuW, AuW), AU(991000, AuAny, AuW, AuW), AU(9887a0, AuAny, AuW, AuW), AU(9911e0, AuAny, AuW), AU(989090, AuAny, AuW, AuW), {0x98b4c0, (void *)mild_named_in}, {0x98e690, (void *)mild_named}, AU(991430, AuAny, AuW, AuW), AU(991680, AuAny, AuW, AuW, AuW), AU(9888e0, AuAny, AuW, AuW), AU(98b9f0, AuAny, AuW, AuW, AuW), AU(98deb0, AuAny, AuW, AuW), AU(98fd00, AuAny, AuW, AuW), AU(9d7a50, AuAny, AuW, AuW), known}), {0x13ce450, 0x13ce47c, 0x1341344}, 2000},
            {0x81f120, mild_middle, given_two, {}, {0x130b540}, 4000},
            {0x5e7240, mild_course, answers_two, {{0xbcdfc0, (void *)re_alloc}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0x5d3c50, (void *)mild_kinds}, AU(59b200, AuUpTo<6>, AuW), AU(59a550, AuAny, AuW, AuW), AUF(5bf240, AuYes, AuW, AuW), AU(5c1dd0, AuUpTo<2>, AuW, AuW), AU(5c0120, AuAny, AuW), {0x5e6910, (void *)mild_laid}, AU(5c6160, AuAny, AuW)}, {0x12f5608, 0x12f54e0}, 4000},
            {0xb3e540, mild_animal, nothing, wordy_texts({AU(b6f5e0, AuAny, AuW, AuW), AU(b54910, AuAny, AuW), let_go, AU(b45bb0, AuAny, AuW), gone, AU(4c2370, AuAny, AuW), AU(443fe0, AuAny, AuW), AU(4749e0, AuAny, AuW), AU(b46ef0, AuAny, AuW)}), {0x13cea98, 0x13ceee8}, 1000},
            {0x762f60, mild_sick, given, {alloc, AU(7cc440, AuAny, AuW, AuW), AU(783780, AuNo, AuW, AuW, AuW, AuW), chance, {0x950e10, (void *)mild_effect}, AU(9d5de0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW), AU(9d5cb0, AuAny, AuW, AuW), {0x42e030, (void *)mild_word_none}, AU(786340, AuUpTo<2>, AuW), AU(75e0d0, AuAny, AuW)}, {0x130694c, 0x133a380, 0x13417d0}, 4000},
            {0x438f70, mild_startup, nothing, wordy_texts(with(files, {folder, no_bytes, {0x7fafb0, (void *)mild_read_none}, AUC(440fd0, AuAny), AU(440bf0, AuAny, AuW, AuW, AuW), AU(440e70, AuAny, AuW), {0x438960, (void *)mild_whole_path}, wide, {0x7faf90, (void *)mild_read}, AUC(a5de40, AuAny), AU(a5c1a0, AuAny, AuW), AUC(4366e0, AuAny), AU(985050, AuAny, AuW)})), {0x10edac0, 0x134297c}, 1000},
            {0xcaf330, mild_path, answers_two, wordy_texts({no_bytes, {0xc3d0e0, (void *)mild_archive}, {0x403e10, (void *)glad_bytes_with}, {0x7fbff0, (void *)mild_inside}}), {}, 1000},
            {0xab4f90, mild_tile, given, {{0xa97f70, (void *)mild_leaves}, AU(a7b900, AuAny, AuW, AuW), AU(a7e700, AuAny, AuW, AuW), let_go, no_handle}, {0x13cde74}, 1000},
            {0x7c8870, (mild_own_name<0x200, 8, 0x1b0>), nothing, wordy_texts({put}), {}, 300},
            {0x4c0c90, (mild_own_name<0xa8, 4, 0x6c>), nothing, wordy_texts({put}), {}, 300},
            {0xabb3c0, mild_tile_shown, given_two, {AU(ab5e10, AuAny, AuW, AuW), AU(aafc00, AuAny, AuW, AuW, AuW), AU(aba180, AuAny, AuW), looks, AU(a972c0, AuUpTo<2>, AuW, AuW, AuW), looks_as, AU(82bdd0, AuAny, AuW), placed, {0x843d60, (void *)mild_drawn}, AUC(40a090, AuAt<AU_B>), known}, {0x13ce028, 0x130b5c8, 0x13cdfe4}, 4000},
            {0x752130, mild_group, given, wordy_texts(with(joins, {AU(741fb0, AuMaybe<AU_A>, AuW), {0x773710, (void *)&mild_index<0x773710>}, {0x7c8700, (void *)&due_name<0x7c8700>}, {0x751db0, (void *)mild_name_over}})), {}, 500},
            {0xcef460, mild_find, answers_two, wordy_texts({{0xcef120, (void *)mild_plain}, found}), {}, 1000},
            {0x9c5a80, mild_particles, given, {AUC_KEPT(0x9bd8f0), AU(9c60a0, AuAny, AuW), AU(9c7310, AuAny, AuW)}, {0x1341524}, 500},
            {0xae6780, mild_photos, nothing, wordy_texts({AU(ae4fe0, AuAny, AuW, AuW), {0xae5400, (void *)&keen_told<0xae5400>}, handle, let_go, {0xae1620, (void *)&apt_assigned<0xae1620>}, {0xae50f0, (void *)mild_photo_told}}), {0x13ce570, 0x13ce548}, 1000},
            {0x43e790, mild_found, given_two, wordy_texts(with(with(files, joins), {AU(43b030, AuAny, AuW), with_bytes, {0x438e90, (void *)&mild_given<0x438e90>}, AUC(4751e0, AuUpTo<0x8000>), {0xddcf39, (void *)mild_ended}})), {}, 500},
            {0x4b00a0, mild_waits, answers_of, {AU(4acf80, AuAny, AuW, AuW, AuW), AU(4afdd0, AuAny, AuW, AuW, AuW), AU(846ae0, AuAt<AU_C>, AuW)}, {0x130bbec, 0x130b5c8}, 2000},
            {0x57ce30, mild_buttons, given, wordy_texts({AU(5a1a10, AuUpTo<4>, AuW), AU(6b0990, AuAny, AuW), AU(67a8c0, AuAny, AuW, AuW), writes_on}), {}, 3000},
            {0x5f1fd0, mild_clear, says_three, {AU(5eb8f0, AuNoneMostly, AuW), AU(5f19c0, AuYes, AuW, AuW, AuW), AU(5c6c80, AuAny, AuW)}, {0x12f5608}, 6000},
            {0xa7c510, mild_pool_written, says_of, wordy_texts({AU(a7c3e0, AuAt<AU_A>, AuW), AU(a9ef10, AuAny, AuW, AuW), AU(aa1ec0, AuAny, AuW), AU(a8f6f0, AuFirst, AuW, AuW, AuW, AuW), AU(aa0250, AuAny, AuW, AuW), AU(a8fcb0, AuAny, AuW, AuW), {0x805700, (void *)mild_handle}, {0x804d50, (void *)mild_written}, AU(a902a0, AuAny, AuW), AU(a902e0, AuAny, AuW)}), {0x13cdfe4}, 500},
            {0x472000, mild_photo_name, writes, wordy_texts(with(joins, {AU(772c00, AuAt<AU_A>, AuW), {0x401310, (void *)rpg_is_bad}, {0x8b1330, (void *)&due_name<0x8b1330>}})), {}, 1000},
            {0x77dec0, mild_pays, says, {AUC(708520, AuAny), AUC(6c1da0, AuAt<AU_A>), AU(784840, AuUpTo<2>, AuW, AuW), AU(784970, AuAny, AuW, AuW), AU(6bce00, AuAny, AuW, AuW, AuW, AuW, AuW), AU(758590, AuAny, AuW, AuW, AuW), AU(774f30, AuAny, AuW, AuW, AuW)}, {0x130654c, 0x130694c, 0x1306194, 0x1305dd8}, 4000},
            {0xb94080, mild_shelters, answers, wordy_texts(with(joins, {AU(be79b0, AuAny, AuW, AuW, AuW), folder, {0xb936d0, (void *)&keen_told<0xb936d0>}})), {}, 200},
            {0x535610, mild_car_looks, [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(arena<void>(IC_SELF + 0x1a8), arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; }, {{0x558f80, (void *)&mild_same<0x558f80, 0x80>}, {0x559040, (void *)&mild_same<0x559040, 0x84>}, picture_goes}, {0x12f5338, 0x130b5c8}, 4000},
            {0x519b30, mild_car, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; }, wordy_texts(with(joins, {AU(508280, AuAny, AuW, AuW, AuW), AUC_KEPT(0x510800), AU(510d30, AuAt<AU_C>, AuW), wrong, AU(519540, AuAny, AuW), known, AU(5173d0, AuAny, AuW), AU(869890, AuAny, AuW, AuW, AuW), AU(860530, AuAny, AuW, AuW), AU(865610, AuAny, AuW, AuW), picture_goes, chance, AU(510f90, AuAny, AuW, AuW), AU(50d2b0, AuAny, AuW, AuW), AU(50c290, AuAny, AuW, AuW), AU(b83510, AuAny, AuW)})), {0x10ee438}, 4000},
            {0xb30090, mild_looked_for, nothing, {AU(b7a5a0, AuAt<AU_A>, AuW), AU(b448b0, AuAt<AU_B>, AuW), AUC(40a090, AuAt<AU_C>), known, {0x8bcc90, (void *)mild_ground}, AUC(491140, AuAny), AU(b7a600, AuMaybe<AU_D>, AuW), AU(b8be80, AuAny, AuW, AuW), let_go, no_handle}, {0x13d01dc}, 1000},
            {0x83c290, mild_firework_ends, nothing, {{0xbcdfc0, (void *)re_alloc}, AU(83a7b0, AuAny, AuW), AUC(87c930, AuAny), AU(87c330, AuAny, AuW, AuW), hidden, let_go, no_handle, {0x8dd190, (void *)&mild_makes<0x8dd190, 0x1313c60, AU_D, U, U, U>}, known, AU(8dd710, AuAny, AuW), gone, AU(bd36c0, AuAny, AuW), tidied, AU(4882d0, AuAny, AuW), AU(5f7b70, AuAny, AuW)}, {0x1310f90, 0x130b62c, 0x1313c60}, 2000},
            {0x61b970, glad_button, [](void *fn) { return ((void(__fastcall *)(void *, U, void *))fn)(AU_SELF, arena<U>(0x60)[0], arena<void>(0x70)), 0u; }, wordy_texts({{0x61b7a0, (void *)mild_button_begun}, narrow, ref_by, ref_gone, {0x67b4f0, (void *)&keen_told<0x67b4f0>}}), {0x12fdef4, 0x12fc0c4, 0x13038dc}, 300},
        });
    }
#endif
