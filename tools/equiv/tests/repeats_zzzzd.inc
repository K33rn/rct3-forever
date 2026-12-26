// Fifty-nine more functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzzd.cpp).
#if EQUIV_PART == 1
struct MossRef { U words[5]; };
static void moss_unlinked(const MossRef &one) { *(U *)(uintptr_t)one.words[3] = one.words[2], ((U *)(uintptr_t)one.words[2])[1] = one.words[3]; }
static void __fastcall moss_message(const char *name, U none, MossRef who) { ra_letters(0x620470, name), dev_note(0x620470, none), dev_note(0x620470, who.words[0]), dev_note(0x620470, h6_at((void *)(uintptr_t)who.words[1])), dev_note(0x620470, who.words[4] == (U)(uintptr_t)&who), moss_unlinked(who); }
static void moss_objects(U first) { for (U k = 0; k < 8; k++) steady_family(BRIEF_THINGS + k * 0x200, first, true); }

static void moss_view(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f5300, 0, 0x70, 0, true), due_of(r, IC_SELF, 0x12f5544, 1, 0x54, 1, true), *arena<U>(BRIEF_THINGS + 0x8f4) = ic_p(AU_A), *arena<U>(AU_A + 0x158) = (U)r.range(0, 5), apt_set(AU_B + 1, (uint8_t)(r.range(0, 5) ? r.range(2, 5) : r.range(0, 1)));
    rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0, 7002320, AuAny, AuW, AuW), AUV(0x44, 7002321, AuAny, AuW), AUV(0x48, 7002322, AuAny, AuW, AuIn<3>, AuIn<3>)}), au_floats(r, BRIEF_THINGS + 0xa0, BRIEF_THINGS + 0xac, 99);
}
static void moss_group(Rng &r) {   // (people are things 0 to 4, one seat is a thing of its own)
    brief_fresh(r), nt_handles(), rpv_global(0x12f4e84) = 0, rpv_global(0x1309020) = 0, rpv_global(0x130654c) = 1, arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = ic_p(AU_D), ic_self(0x310) = r.range(0, 5) ? 0 : r.next();
    swift_ref(r, IC_SELF, 0x2d0, r.range(0, 3) ? 0 : ic_p(AU_C), 0, 9), apt_byte(r, AU_C + 0xc0, 3), glad_list(IC_SELF + 0x30c, AU_A, (U)r.range(1, 4), AU_B, 0x20);
    for (U k = 0; k < 5; k++) steady_family(BRIEF_THINGS + k * 0x200, 1, r.range(0, 7) != 0), swift_ref(r, AU_B + k * 0x20, 0x14, brief_thing(k), 0, k), swift_ref(r, BRIEF_THINGS + k * 0x200, 0x2d0, r.range(0, 2) ? 0 : ic_p(AU_C), 0, k + 10);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x130, 7002323, AuAny, AuW, AuW)}), rpq_table(AU_C, swift_table(1), {AUV(0x40, 7002324, AuAny, AuW)}), rpq_table(AU_D, swift_table(2), {{0x74, (void *)&au_this<0x7002325, BrightFew, AuW, AuW>}, AUV(0x5c, 7002326, AuAny, AuW)});
}
static U __fastcall moss_leader(U what) { return dev_note(0x758b10, what), dev_next() % 6 ? ic_p(AU_D) : dev_next() % 2; }
static U *__thiscall moss_style(U *ref, const char *name, U from, U one) { return ra_letters(0x4040f0, name), dev_note(0x4040f0, from), dev_note(0x4040f0, one), ref[0] = dev_next(), ref[2] = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0, ref; }
static U __thiscall moss_may(U self, U **text) { return dev_note(0x620c20, self), nb_note(0x620c20, *text), (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static void moss_styles(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x1310f90, 0, 0x54, 0), rpv_global(0x12f57d0) = r.range(0, 1) ? ic_p(AU_B) : 0, apt_byte(r, AU_B + 4, 1), apt_args(r); }
static void moss_bones(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13ce3bc, 0, 0x74, 0), *arena<U>(AU_A + 0x84) = ic_p(AU_B), rpq_table(AU_B + 8, swift_table(0), {{0, (void *)fern_bone}}), ic_self(0x80) = ic_p(AU_C), ic_self(0x8c) = r.range(0, 4) ? 6 : 5, ic_self(0x88) = r.next() | (U)(r.range(0, 2) != 0);
}
static U __thiscall moss_put_right(U line, float *place) { return dev_note(0x5dbcd0, line), dev_note(0x5dbcd0, *(U *)place), *place += dev_next() % 3 ? 0 : 5, (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static void moss_passes(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f5638, 0, 0xec, 0, true), due_of(r, IC_SELF, 0x12f5544, 1, 0x58, 1, true), rpv_global(0x10ee8f0) = (U)r.range(0, 1), ic_self(0x60) = r.range(0, 19) ? 0xd : r.next(), *arena<U>(0x60) = ic_p(AU_C), *arena<U>(AU_C + 0xc) = (U)r.range(0, 4), *arena<U>(AU_C + 0x10) = (U)r.range(2, 14);
    *arena<U>(BRIEF_THINGS + 0x114) = (U)r.range(0, 4), *arena<U>(BRIEF_THINGS + 0x120) = r.next() % 99, *arena<U>(AU_A + 0x110) = ic_p(AU_B), *arena<U>(AU_A + 0x114) = (U)r.range(1, 5), au_floats(r, AU_B, AU_B + 0xf0, 99), au_floats(r, IC_SELF + 0x68, IC_SELF + 0x74, 99);
    *arena<float>(IC_SELF + 0x70) = (float)r.range(-1, 1), ic_self(0xbc) = (U)r.range(0, 4), ic_self(0x234) = (U)r.range(0, 4), ic_self(0x78) = (U)r.range(0, 3), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002327, AuAny, AuW, AuW)}), rpq_table(BRIEF_THINGS + 0x200, swift_table(1), {AUV(0x38, 7002328, AuNo, AuW)});
    if (r.range(0, 1)) *arena<float>(IC_SELF + 0x6c) = -999;
    *arena<U>(BRIEF_THINGS + 0x270) = (U)r.range(0, 2), *arena<U>(BRIEF_THINGS + 0x480) = (U)r.range(0, 5), apt_byte(r, BRIEF_THINGS + 0x5ab, 1), apt_byte(r, BRIEF_THINGS + 0x590, 1);
}
static float __thiscall moss_along(U piece, U at, float *across) { return dev_note(0x5c6610, piece), dev_note(0x5c6610, at), *across = (float)(int)(dev_next() % 9) - 4, dev_next() % 7 ? (float)(dev_next() % 50) : -1.0f; }
static float __fastcall moss_wide(U piece) { return dev_note(0x5bd740, piece), (float)(dev_next() % 9); }
static U __stdcall moss_between(U a, U b, U c, U d) { return h6_note<0x59a1e0>(a, b, c, d), (dev_next() & ~0xffu) | dev_next() % 2; }
static void moss_brakes(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f5638, 0, 0xec, 0, true), due_of(r, IC_SELF, 0x12f5544, 1, 0x58, 1, true), due_of(r, IC_SELF, 0x12f5608, 2, 0x94, 3), rpv_global(0x10ee8ec) = 0xc0000000, ic_self(0x60) = (U)(r.range(0, 5) ? r.range(0, 0x1f) : r.range(0x20, 0x46)), *arena<U>(0x60) = ic_p(AU_C), au_floats(r, AU_C, AU_C + 0x30, 99), au_floats(r, IC_SELF + 0x68, IC_SELF + 0x74, 99);
    ic_self(0xf4) = (U)r.range(0, 4), *arena<U>(AU_B + 0xf4) = (U)r.range(1, 4), ic_self(0xf8) = r.range(0, 2) ? ic_self(0xf8) & ~8u : ic_self(0xf8) | 8, *arena<float>(BRIEF_THINGS + 0x598) = r.real(-20, 99), *arena<float>(BRIEF_THINGS + 0xa70) = r.real(-2, 9);
}
static float __thiscall moss_turn(U self, U which) { return h6_note<0xaf4820>(self, which), dev_next() % 3 ? rpx_float() : 0.0f; }
static void moss_sound(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce628, 0, 0xd0, 0, true), rpv_global(0x133a380) = r.next(), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 99), ic_self(0xe4) = (U)r.range(-2, 3), ic_self(0xe8) = (U)r.range(0, 2), *arena<U>(BRIEF_THINGS + 0xb8) = (U)r.range(0, 2), apt_args(r); }
static U __thiscall moss_sounds_long(U self, U a, U b, U c, U d, U e, U f, U g, U h, U i, const U *way, U j, U k, U l, U m, U n, U o, U p) {
    return h6_note<0x950e10>(self, a, b, c, d, e, f, g), h6_note<0x950e11>(h, i, way[0], way[1], way[2], j, k, l), h6_note<0x950e12>(m, n, o, p), dev_next();
}
static U __fastcall moss_joined(U piece) { return dev_note(0x5c6e30, piece), dev_next() % 5 ? brief_thing(dev_next() % 4) : 0; }
template <U AT> static U __fastcall moss_piece_of(U what) { return dev_note(AT, what), brief_thing(dev_next() % 4); }
static void moss_loop(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5608) = 0, ic_self(0x18) = r.range(0, 19) ? 3 : r.next(), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = ic_p(AU_D), *arena<U>(AU_A + 0xbc) = ic_p(AU_A + 0x100), *arena<U>(AU_A + 0x10c) = r.range(0, 19) ? ic_p(AU_B) : 0, ic_self(0x4a0) = r.range(0, 9) ? ic_p(AU_A) : r.next(), apt_byte(r, IC_SELF + 0x53c, 1);
    rpq_table(AU_D, swift_table(0), {AUV(0x94, 7002329, AuAt<AU_C>, AuW)}), rpq_table(AU_B + 0x40, swift_table(1), {{0x88, (void *)&au_this<0x7002330, AuMaybe<BRIEF_THINGS>, AuW>}}), rpq_table(BRIEF_THINGS + 0x40, swift_table(2), {{0x94, (void *)&rpq_there<0x7002331, AU_D + 0x1f0>}}), *arena<U>(AU_D + 0x1f0) = r.range(0, 9) ? ic_p(AU_C + 0x180) : 0;
    for (U kind : {(U)AU_C, (U)AU_C + 0x180}) *arena<U>(kind + 0x18) = r.range(0, 19) ? r.next() | 0x400000 : r.next(), *arena<U>(kind + 0xe4) = (U)r.range(r.range(0, 9) ? 3 : 1, 5), *arena<U>(kind + 0x16c) = (U)(r.range(0, 9) != 0), *arena<U>(kind + 0x170) = (U)(r.range(0, 4) == 0);
    for (U k = 0; k < 4; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0x188, r.range(0, 3) ? brief_thing((U)r.range(0, 3)) : 0, 0, k), swift_ref(r, BRIEF_THINGS + k * 0x200, 0x16c, r.range(0, 3) ? brief_thing((U)r.range(0, 3)) : 0, 0, k + 4);
    for (U at : {0x34, 0x3c}) *arena<U>(AU_A + 0x180 + at) = r.range(0, 1) ? r.next() : 0;
}
static void moss_guard(Rng &r) {
    static const float SINCE[] = {0, 0.5f, 0.75f, 1, 1.5f}, FOR[] = {0, 59.5f, 59.75f, 60, 61};
    brief_fresh(r), due_of(r, IC_SELF, 0x13426cc, 0, 0x114, 0), rpv_global(0x133b4cc) = r.next(), ic_self(0x68) = r.range(0, 9) ? 0x201 : 0x200, ic_self(0x6c) = (U)r.range(0, 4), ic_self(0xc4) *= (U)r.range(0, 1), au_floats(r, IC_SELF + 0xb0, IC_SELF + 0xbc, 99);
    *arena<float>(0x60) = r.range(0, 1) ? 0.25f : r.real(0, 1), *arena<float>(IC_SELF + 0x160) = SINCE[r.range(0, 4)], *arena<float>(IC_SELF + 0x158) = FOR[r.range(0, 4)], rpq_table(BRIEF_THINGS, swift_table(0), {{0x20, (void *)&au_this<0x7002332, AuUpTo<2>, AuW, AuW, AuW>}});
}
static void moss_vendor(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x130bbec, 0, 0x200, 0, true), due_of(r, BRIEF_THINGS, 0x130b5c8, 1, 0xa8, 1), *arena<U>(0x60) = r.next(); }
static void moss_rebuilt(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f54e0, 0, 0x374, 0), rpq_table(IC_SELF, swift_table(0), {AUV(0xa8, 7002333, AuAny, AuW, AuW)}); }
static void moss_stand(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13d0218, 0, 0x94, 0), rpv_global(0x13d01e8) = r.next(), *arena<U>(0x60) = ic_p(BRIGHT_OUT); }
static void moss_more_track(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5608) = 0, rpv_global(0x1342708) = r.range(0, 3) ? ic_p(AU_A) : 0, *arena<U>(AU_A) = r.range(0, 3) ? ic_p(AU_B) : 0, apt_byte(r, AU_B + 0xa4, 1), arena<U>(0x60)[0] = brief_thing(0), arena<U>(0x60)[1] = r.range(0, 1) ? r.next() : r.next() & ~0xffu;
    ic_self(0x65c) = r.range(0, 1) ? ic_p(AU_C) : 0, ic_self(0x740) = r.range(0, 1) ? ic_p(AU_D) : 0, rpq_table(AU_C, swift_table(0), {AUV(0, 7002334, AuAny, AuW, AuW)}), swift_ref(r, BRIEF_THINGS, 0x16c, r.range(0, 1) ? brief_thing(1) : 0, 0, 0), swift_ref(r, BRIEF_THINGS, 0x188, r.range(0, 1) ? brief_thing(2) : 0, 0, 1);
}
static U **__thiscall moss_titled(U **to, U **area, U owner, U scope) { return nb_note(0x6a39d0, *area), h6_note<0x6a39d0>(owner, scope), *to = (U *)(uintptr_t)wordy_any(), to; }
static U __thiscall moss_window(U self, U none, U **title, U whom, U owner) { return h6_note<0x503f60>(self, none, whom, owner), nb_note(0x503f60, *title), dev_next(); }
static void __fastcall moss_text_gone(U **text) { nb_note(0x41cd50, *text), --(*text)[0]; }
static U __thiscall moss_pointers(U self, U none) { return h6_note<0x659770>(self, none), rpv_global(0x12f8084) = ic_p(AU_B), self; }
static void moss_page(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13ce968, 0, 0x11c, 0, true), rpv_global(0x13ceee8) = r.range(0, 5) ? ic_p(AU_C) : 0, rpv_global(0x13ce6bc) = r.next(), rpv_global(0x13429a8) = r.range(0, 1) ? r.next() : 0, rpv_global(0x12f8084) = r.range(0, 1) ? ic_p(AU_B) : 0;
    for (U k = 0; k < 5; k++) ic_self(0x128 + k * 4) = 0x100 + k;
    arena<U>(0x60)[0] = r.range(0, 9) ? 0x11 : r.next(), arena<U>(0x60)[1] = r.range(0, 9) ? (U)r.range(0xff, 0x105) : 0, rpq_table(BRIEF_THINGS + 0xb8, swift_table(0), {AUV(0x14, 7002335, AuAny, AuW, AuOut<4>, AuW)}), rpq_table(AU_A, swift_table(1), {AUV(0x30, 7002336, AuAny, AuW, AuW)});
}

static void moss_saved(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x1341408) = r.next(), *arena<U>(0x60) = wordy_any(), ic_self(0x108) = r.range(0, 5) ? ic_p(AU_A) : 0, due_of(r, AU_A, 0x13ce628, 0, 0xd0, 0); }
static void moss_visit(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x1306154, 0, 0x98, 0), *arena<U>(0x60) = r.range(0, 3) ? r.next() : r.next() & ~0xffu, rpv_global(0x1106c54) = r.range(0, 1) ? ic_p(AU_B) : 0, apt_byte(r, IC_SELF + 0x130, 1), ic_self(0x140) = (U)r.range(0, 999), au_floats(r, IC_SELF + 0xd8, IC_SELF + 0xe0, 9), au_floats(r, AU_B + 0x48, AU_B + 0x4c, 999);
    if (r.range(0, 3)) apt_set(IC_SELF + 0x130, (uint8_t)0);
}
static void moss_folder(Rng &r) { brief_fresh(r), mild_files(), ic_self(0) = wordy_any(); }
static void moss_uniforms(Rng &r) { brief_fresh(r), ic_self(0x40) = wordy_any(); }
static void moss_lit(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x130b5c8, 0, 0x68, 0), apt_args(r), apt_byte(r, 0x60, 1), apt_byte(r, IC_SELF + 0x94, 1), rpq_table(IC_SELF, swift_table(0), {AUV(0x10, 7002337, AuAny, AuW, AuW, AuW), AUV(0x24, 7002338, AuAny, AuW)}); }
static U *__thiscall moss_track(U *ref, U **name, const U *file) { return nb_note(0x5cdf30, *name), dev_note(0x5cdf30, file[0]), dev_note(0x5cdf30, file[12]), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
static void moss_track_text(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(); }
static void moss_at_station(Rng &r) { brief_fresh(r), due_of(r, BRIEF_THINGS, 0x130b5c8, 0, 0xa8, 1, true), au_floats(r, BRIEF_THINGS + 0x320, BRIEF_THINGS + 0x32c, 99), rpq_table(IC_SELF, swift_table(0), {AUV(0x68, 7002339, AuAny, AuW)}); }
static void moss_time(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5638, 0, 0x80, 0), *arena<U>(0x60) = ic_p(AU_B), *arena<float>(AU_B) = r.range(0, 3) ? r.real(-1, 1) : 0; }
static void moss_train_left(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f54e0, 0, 0x64, 0), *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A + 0x11c) = (U)r.range(0, 5), ic_self(0xe8) = (U)r.range(0, 6), ic_self(0xe4) = ic_p(AU_B); }
static void __thiscall moss_kept(U *to, const U *from) { dev_note(0xbd1800, from[0]), dev_note(0xbd1800, from[2] != 0), to[0] = dev_next(), to[1] = dev_next(); }
static void moss_called(Rng &r) { brief_fresh(r), rpv_global(0x133a274) = r.range(0, 1) ? r.next() : 0, arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(); }
static void moss_fenced(Rng &r) {
    brief_fresh(r), rpv_global(0x13d01dc) = 0, ic_self(0x510) = ic_p(AU_A), ic_self(0x518) = (U)r.range(0, 4), due_list(r, AU_A, 0, 4, 0), ic_self(0x52c) = (U)r.range(0, 2), *arena<U>(0x60) = r.range(0, 1) ? r.next() : r.next() & ~0xffu;
    for (U k = 0; k < 4; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x180) = (U)r.range(0, 2), apt_byte(r, BRIEF_THINGS + k * 0x200 + 0x70, 2);
}
static void moss_among(Rng &r) { moss_fenced(r), *arena<U>(0x60) = r.range(0, 5) ? brief_thing((U)r.range(0, 4)) : 0; }
static void moss_keepers(Rng &r) { brief_fresh(r), rpv_global(0x12f52bc) = 0, glad_list(IC_SELF + 0x78, AU_A, (U)r.range(0, 4), AU_C, 0x20), *arena<U>(0x60) = (U)r.range(0, 1); for (U k = 0; k < 5; k++) swift_ref(r, AU_C + k * 0x20, 0x14, brief_often(r) ? brief_thing(k) : 0, 0, k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x44) = (U)r.range(0, 1); }
static void moss_line(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5638, 0, 0x80, 0), *arena<U>(0x60) = r.next(); }
static void moss_box(Rng &r) { brief_fresh(r), ic_self(0x18) = r.range(0, 5) ? ic_p(AU_A) : 0, *arena<U>(0x60) = r.next(); }
static void moss_shop(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5494, 0, 0x54, 0), *arena<U>(0x60) = r.next(); }
static void moss_ones(Rng &r) { brief_fresh(r), rpv_global(0x13cde74) = 0, ic_self(0x8c) = ic_p(AU_A), due_list(r, AU_A, 0, 4, 0), *arena<U>(0x60) = (U)r.range(0, 3); }
static U __stdcall moss_free(U what) { return dev_note(0x7002340, what), dev_next(); }
static void moss_library(Rng &r) { brief_fresh(r), rpv_global(0xf260cc) = (U)(uintptr_t)moss_free, rpv_global(0x10f2f6c) = r.next(), ic_self(0x888) = r.range(0, 2) ? r.next() : 0; for (U at = 0x1106de4; at < 0x1106e38; at += 4) rpv_global(at) = r.next(); }
static void moss_way(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5608, 0, 0x114, 0, true), *arena<U>(AU_A) = (U)r.range(1, 6), *arena<U>(AU_A + 4) = ic_p(AU_B), apt_byte(r, BRIEF_THINGS + 0x190, 1); }
static void moss_leaves(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f537c, 0, 0x17c, 0), apt_byte(r, IC_SELF + 0x250, 5), ic_self(0x384) = r.range(0, 5) ? r.next() : 0x10, ic_self(0x414) = ic_p(AU_B), apt_set(AU_B + 9, (uint8_t)r.range(0, 3)), *arena<U>(AU_B + 0x110) = r.next(), *arena<U>(AU_A + 0x70) = (U)(r.range(0, 5) ? 1 : 2), ic_self(0x7b4) = (U)r.range(0, 3);
}
static U __thiscall moss_seller(U shop, U what) { return h6_note<0x591e60>(shop, what), ic_p(AU_C + dev_next() % 4 * 0x60); }
static void moss_sells(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5494, 0, 0x94, 0), ic_self(0x9c) = ic_p(AU_A), *arena<U>(AU_A + 0x5c) = (U)r.range(0, 6), *arena<U>(AU_A + 0x60) = ic_p(AU_B); for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 0x60 + 0x54) = (U)r.range(4, 5); }
static void moss_colours(Rng &r) { brief_fresh(r), rpv_global(0x130b5c8) = 0, ic_self(0x48) = (U)r.range(0, 4), ic_self(0x40) = ic_p(AU_A); for (U k = 0; k < 4; k++) swift_ref(r, AU_A + k * 0x28, 0x1c, brief_often(r) ? brief_thing(k) : 0, 0, k), au_floats(r, AU_A + k * 0x28 + 4, AU_A + k * 0x28 + 8, 99); }
static void moss_put_in(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13cee84, 0, 0x8c, 0), apt_byte(r, IC_SELF + 0x94, 1), *arena<U>(0x60) = r.next(); }
static void moss_stops(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f50d4, 0, 0xd4, 0, true), *arena<U>(BRIEF_THINGS + 0x414) = ic_p(AU_A), apt_set(AU_A + 9, (uint8_t)r.range(0, 3)), *arena<U>(AU_A + 0x3c) *= (U)(r.range(0, 2) == 0), *arena<U>(0x60) = ic_p(AU_B), rpq_table(AU_B + 0x40, swift_table(0), {AUV(0x94, 7002341, AuAt<AU_C>, AuW)}), *arena<U>(AU_C + 0xe4) = (U)r.range(0, 4);
}
static void moss_goes_on(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f54e0, 0, 0x374, 0), ic_self(0x6b0) = (U)r.range(0, 3), *arena<U>(0x60) = r.next(), rpq_table(IC_SELF, swift_table(0), {AUV(0x1a4, 7002342, AuAny, AuW, AuW)}), rpq_table(AU_A, swift_table(2), {AUV(0x20, 7002343, AuAny, AuW, AuW)}); }
static void moss_names(Rng &r) { brief_fresh(r), apt_args(r); for (U at = 0x10ec9e4; at <= 0x10eca04; at += 4) rpv_global(at) = r.next(); }
static void moss_two_words(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT + 0x20), arena<U>(0x60)[1] = wordy_any(), arena<U>(0x60)[2] = wordy_any(); }
static void moss_chain(Rng &r) { for (U k = 0; k < 4; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0x16c, k < 3 && r.range(0, 9) ? brief_thing(k + 1) : 0, 0, k); }
static void moss_lifts(Rng &r) { brief_fresh(r), rpv_global(0x12f5608) = 0, moss_chain(r), *arena<U>(AU_A + 0x6f4) = ic_p(AU_B), *arena<U>(0x60) = r.next(), apt_set(AU_C, (uint8_t)(r.range(0, 4) ? 0x15 : 0x14)), apt_set(AU_C + 1, (uint8_t)r.range(2, 5)); }
static void moss_speed(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5638, 0, 0x150, 0), *arena<U>(AU_A + 0x6f4) = ic_p(AU_B), au_floats(r, AU_B + 0x6c, AU_B + 0x78, 99), ic_self(0x194) = (U)r.range(-3, 3), rpq_table(IC_SELF + 0x40, swift_table(0), {AUV(0x94, 7002344, AuAt<AU_C>, AuW)}), *arena<U>(AU_C + 0x10) = (U)r.range(0, 3); }
static void moss_shown(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x130b5c8, 0, 0xa8, 0), *arena<U>(BRIEF_THINGS + 0x84) = r.range(0, 5) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0xc) = ic_p(AU_B), *arena<U>(AU_B + 0x18) = ic_p(AU_C), *arena<U>(AU_C) = ic_p(AU_D), *arena<U>(AU_D + 0x3c) = (U)r.range(0, 5), arena<U>(0x60)[0] = r.range(0, 1) ? r.next() : r.next() & ~0xffu, arena<U>(0x60)[1] = (U)r.range(-1, 5), ic_self(0x154) = (U)r.range(-1, 4), ic_self(0x158) = (U)r.range(-1, 4); }
static void moss_goes_back(Rng &r) { brief_fresh(r), ic_self(0xd4) = ic_p(AU_A), *arena<U>(AU_A + 0xe4) *= (U)r.range(0, 1), *arena<U>(AU_A + 0xf4) *= (U)r.range(0, 1); }
static void moss_platform(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5338, 0, 0x218, 0, true), *arena<U>(BRIEF_THINGS + 0x44) = (U)r.range(0, 4), *arena<U>(0x60) = ic_p(AU_C), rpq_table(IC_SELF, swift_table(0), {AUV(0x144, 7002345, AuAny, AuW)}); }
static void moss_fireworks(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce5ec) = 0, glad_list(AU_D, AU_A, (U)r.range(0, 5), BRIEF_THINGS, 0x200), rpv_global(0x10f0ce8) = ic_p(AU_A), *arena<U>(0x60) = (U)r.range(0, 1);
    for (U k = 0; k < 6; k++) apt_byte(r, BRIEF_THINGS + k * 0x200 + 0xfc, 3), *arena<float>(BRIEF_THINGS + k * 0x200 + 0x100) = (float)r.range(0, 5), swift_ref(r, BRIEF_THINGS + k * 0x200, 0xac, r.range(0, 2) ? 0 : ic_p(AU_B), 0, k);
}
static void moss_waits(Rng &r) { brief_fresh(r), nt_handles(), dawn_ref(IC_SELF + 0x1bc, 0, 0), ic_self(0x190) = r.range(0, 5) ? 0x11 : r.next(), rpq_table(IC_SELF, swift_table(1), {AUV(0x13c, 7002346, AuAny, AuW)}); }
static void moss_visitor(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x1306154, 1, 0x98, 0), rpv_global(0x130abd4) = 0, ic_self(0xa0) = r.range(0, 1) ? ic_p(AU_A) : 0, ic_self(0x74) = ic_p(AU_B), *arena<U>(AU_B + 0xc) = r.range(0, 5) ? ic_p(AU_C) : 0, steady_family(AU_C, 0, r.range(0, 3) != 0); }
static void moss_unlisted(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13ce968, 0, 0xcc, 0, true), *arena<U>(0x60) = brief_thing((U)r.range(0, 1)), rpq_table(IC_SELF + 0x18, swift_table(0), {AUV(0x20, 7002347, AuAny, AuW)}), ic_self(0x54) = ic_p(AU_A), ic_self(0x58) = ic_p(AU_D), ic_self(0x5c) = (U)r.range(1, 5), ic_self(0x60) = (U)r.range(5, 9), ic_self(0x64) = r.range(0, 3) ? ic_p(AU_B) : 0, *arena<U>(AU_B + 8) = ic_p(AU_C);
    for (U k = 0; k < 2; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0xa0) = (U)r.range(-1, 4);
    for (U k = 0; k < 5; k++) apt_byte(r, AU_A + k * 0xc, 3);
}
static U __thiscall moss_named(U self, U what, U **text) { return h6_note<0xae50f0>(self, what), nb_note(0xae50f0, *text), dev_next(); }
static void moss_nameless(Rng &r) { brief_fresh(r), rpv_global(0x13ce548) = r.next(); }
static void moss_list_page(Rng &r) { const U many = (U)r.range(0, 4); brief_fresh(r), glad_list(IC_SELF + 0x174, AU_A, many, AU_C, 0x20); for (U k = 0; k < many; k++) rpq_table(AU_C + k * 0x20, swift_table(0), {AUV(0, 7002348, AuAny, AuW, AuW)}); for (U k = 0; k < many; k++) if (r.range(0, 3) == 0) *arena<U>(AU_A + k * 0x10 + 8) = 0; }
static void moss_pointer(Rng &r) { brief_fresh(r), rpv_global(0x13ce968) = 0, ic_self(0x138) = ic_p(AU_A), *arena<U>(AU_A + 0xc) = r.range(0, 5) ? ic_p(AU_B) : 0, steady_family(AU_B, 0, r.range(0, 3) != 0), rpv_global(0x12f83f0) = ic_p(AU_C), *arena<U>(AU_C + 0xdc) = ic_p(AU_D), au_floats(r, AU_D + 0x7c, AU_D + 0xdc, 999), rpq_table(IC_SELF, swift_table(0), {AUV(0xfc, 7002349, AuAny, AuW)}); }
static U __fastcall moss_name_of(U **text) { return nb_note(0x982660, *text), dev_next(); }
static void moss_text(Rng &r) { brief_fresh(r), *arena<U>(0x60) = wordy_any(); }
static void moss_follows(Rng &r) { brief_fresh(r), nt_handles(), dawn_ref(IC_SELF + 0xa8, 0, 0), *arena<U>(0x60) = ic_p(AU_A), calm_from(AU_A + 4, (U)r.range(0, 2)); }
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
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)keen_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                                      handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW), no_handle = {0x805750, (void *)ra_no_handle}, is_there = {0xbd1420, (void *)glad_there}, chance = {0x475180, (void *)rpu_chance}, any = AUC(4751e0, AuUpTo<0x8000>), money = {0x6be770, (void *)quick_money}, same = {0xbce970, (void *)due_compared},
                                      room = {0xbcffe0, (void *)nb_room}, along = {0xbedac0, (void *)bright_along}, turned = {0xbeddc0, (void *)&dawn_turned<0xbeddc0>}, listens = AU(cd2b30, AuAny, AuW, AuW), found = {0x403f30, (void *)&bright_ref<0x403f30>}, unlistened = AU(cd2b50, AuAny, AuW), number = {0xcd23d0, (void *)&re_number<0xcd23d0>},
                                      lookup = {0xbdf160, (void *)&h6_lookup<0xbdf160>}, empty = {0xbd05b0, (void *)&rh_writes<0xbd05b0>}, column = {0xc661d0, (void *)quick_column}, side_kept = {0x8156c0, (void *)&auc_assigned<0x8156c0>}, side_of = {0x815910, (void *)&bright_given<0x815910>}, paths = AUC(40a010, AuAny), loads = {0x803d30, (void *)calm_loads}, row = AU(c69f00, AuAny, AuW, AuW);
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}}, makers = {{0xbeca40, (void *)makers_event}, {0xbecc10, (void *)makers_listens}, {0xbec5e0, (void *)&re_struct_gone<0xbec5e0>}, listens, found},
                       streams = {AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbdaa50, (void *)nh_opened}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)spelt_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), AU(bdbe60, AuAny, AuW, AuW), {0xbd9ba0, (void *)dawn_stream_from}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        const auto both = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]); };
        const auto by_first = [](void *fn) { return ((U(__fastcall *)(U))fn)(*arena<U>(0x60)); };
        const std::pair<U, void *> wrong = {0x468450, (void *)swift_said}, prints = {0xddcdb5, (void *)rf_print}, titled = {0xbdb590, (void *)&dawn_from<0xbdb590>}, narrows = {0xbd01c0, (void *)quick_narrowed}, hides = AU(6b0990, AuAny, AuW), shows = AU(6afc20, AuAny, AuW), line = AU(564420, AuAt<AU_A>, AuW), right = {0x5dbcd0, (void *)moss_put_right}, source_gone = {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>};
        au_tests({
            {0x4d50a0, moss_view, nothing, {handle, unlinked, {0x4c5240, (void *)&auc_assigned<0x4c5240>}, AU(4d1840, AuAny, AuW), AU(4d4460, AuAny, AuW, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_B>, AuW), AU(4d4520, AuAny, AuW, AuOut<16>), AU(7cfbe0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(7cfcc0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(7cfe30, AuAny, AuW)}, {0x12f5300, 0x12f5544}, 2000},
            {0x7ce8b0, moss_group, given_two, {AU(5351e0, AuAny, AuW, AuW, AuOut<16>), AU(7c6280, AuAny, AuW, AuIn<3>, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(7ce720, AuAny, AuW), AU(52f7f0, AuYes, AuW, AuW), AU(4712b0, AuMaybe<AU_B>, AuW), {0x758b10, (void *)moss_leader}, {0x762270, (void *)&bright_given<0x762270>}, {0x75cd70, (void *)&auc_assigned<0x75cd70>}, unlinked, AU(4d2540, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x12f4e84, 0x1309020, 0x130654c}, 5000},
            {0x836530, moss_styles, given_two, wordy_texts({AUC(440fd0, AuAny), AU(43ffb0, AuYes, AuW, AuW), hides, shows, AUC(620d30, AuAt<AU_B>), AU(981700, AuNo, AuW), AU(bd14b0, AuAny, AuW, AuOut<13>), {0x4040f0, (void *)moss_style}, source_gone, ref_gone, {0x620c20, (void *)moss_may}}), {0x1310f90, 0x12f57d0}, 3000},
            {0xa996c0, moss_bones, nothing, wordy_texts({known, prints, AU(833850, AuAt<AU_A>, AuW), AU(a98f40, AuAny, AuW, AuW), AU(833890, AuAny, AuW), AU(aaf360, AuAt<AU_A + 0x100>, AuW), AU(abca20, AuAny, AuW, AuW, AuW, AuW)}), {0x13ce3bc}, 1000},
            {0x565dc0, moss_passes, given, {line, right, AU(5d6e80, AuUpTo<9>, AuW, AuW), AU(5dbbf0, AuYes, AuW, AuW, AuW, AuW), AU(5dbba0, AuFloat, AuW, AuW, AuW), AU(532e30, AuAny, AuW, AuW), AU(559b90, AuYes, AuW)}, {0x12f5638, 0x12f5544, 0x10ee8f0}, 20000},
            {0x566e00, moss_brakes, given, {line, right, AU(5d9e80, AuMaybe<AU_A>, AuW, AuW, AuW, AuW, AuW, AuW), AU(5daa80, AuMaybe<AU_B>, AuW, AuW, AuW), {0x5c6610, (void *)moss_along}, {0x59a1e0, (void *)moss_between}, {0x5bd740, (void *)moss_wide}}, {0x12f5638, 0x12f5544, 0x12f5608, 0x10ee8ec}, 20000},
            {0xaf5360, moss_sound, nothing, {AU(94ddd0, AuAny, AuW, AuW, AuW), {0xaf4820, (void *)moss_turn}, AU(af49c0, AuFloat, AuW, AuW), AU(af48f0, AuFloat, AuW, AuW), AU(bfb0b0, AuAny, AuInOut<3>, AuW, AuW), AU(af4aa0, AuAny, AuW, AuOut<1>, AuW), AU(94dd40, AuAny, AuW, AuW, AuW, AuIn<3>, AuW)}, {0x13ce628, 0x133a380}, 3000},
            {0xaf55a0, moss_sound, given_two, {AU(94eeb0, AuAny, AuW, AuW, AuW), AU(94ef60, AuAny, AuW, AuW), AU(af49c0, AuFloat, AuW, AuW), AU(950c50, AuAny, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuW), {0x950e10, (void *)moss_sounds_long}, AU(af5360, AuAny, AuW), AU(94ddb0, AuAny, AuW, AuW, AuW)}, {0x13ce628, 0x133a380}, 3000},
            {0x4f2cb0, moss_loop, says_two, {AU(483ec0, AuMaybe<AU_B>, AuW), AU(4ed410, AuNoneMostly, AuW), AU(5bffe0, AuAny, AuW), AU(5d4940, AuAt<AU_A>, AuW), {0x5d5030, (void *)&moss_piece_of<0x5d5030>}, {0x5d4fd0, (void *)&moss_piece_of<0x5d4fd0>}, {0x5c6e30, (void *)moss_joined}, AU(4efd40, AuAt<AU_A + 0x180>, AuW), AU(4ee950, AuYes, AuX, AuB, AuW, AuW)}, {0x12f5608}, 20000},
            {0xa13850, moss_guard, given, {AUC(436770, AuAny), AU(9466b0, AuAny, AuW, AuIn<3>, AuW, AuW), AU(963fa0, AuAny, AuW, AuW, AuIn<3>, AuW), AU(a131c0, AuAny, AuW), AU(a10ab0, AuYes, AuW, AuW, AuW), AU(a10bc0, AuYes, AuW, AuW, AuW), AU(a10b10, AuAny, AuW)}, {0x13426cc, 0x133b4cc}, 10000},
            {0x592600, moss_vendor, answers_of, wordy_texts({AU(830210, AuNoneMostly, AuW), titled, room, prints, wrong}), {0x130bbec, 0x130b5c8}, 1000},
            {0x5a3b80, moss_rebuilt, nothing, {AU(5d06c0, AuAny, AuOut<4>, AuW), AU(59b030, AuAny, AuW), AU(5e8480, AuAny, AuW, AuIn<4>, AuW, AuX, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(5cfb20, AuAny, AuIn<4>, AuW), AU(5e7f50, AuAny, AuW, AuW, AuW, AuW, AuIn<4>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(59c270, AuAny, AuW, AuW, AuW), AU(5d0700, AuAny, AuIn<4>)}, {0x12f54e0}, 500},
            {0xb87cd0, moss_stand, answers_of, wordy_texts(with(joins, {AU(b91350, AuUpTo<30>, AuW, AuW), prints, {0xb92540, (void *)quick_words}})), {0x13d0218, 0x13d01e8}, 1000},
            {0x4f4b70, moss_more_track, given_two, wordy_texts({alloc, AU(4bb920, AuAny, AuW, AuW, AuW), AU(5a0000, AuAny, AuW), AU(4edf70, AuAny, AuW, AuW, AuW), AU(5ea110, AuAny, AuW, AuB, AuW), AU(5bffe0, AuAny, AuW), AU(59f520, AuFirst, AuW, AuW, AuW, AuW, AuB, AuW, AuW, AuW, AuW, AuW), AU(4f3cf0, AuAny, AuW, AuW)}), {0x12f5608, 0x1342708}, 3000},
            {0xb08e70, moss_page, says_two, wordy_texts({AUC(a63450, AuAny), AU(a62ef0, AuAny, AuW, AuIn<4>), AU(44c990, AuMaybe<AU_A>, AuW), AU(b6b650, AuNoneMostly, AuW), {0x6a39d0, (void *)moss_titled}, {0x503f60, (void *)moss_window}, {0x41cd50, (void *)moss_text_gone}, AU(b08c50, AuYes, AuW), AU(b71bc0, AuAny, AuW, AuW), AU(b71e30, AuAny, AuW, AuW), AU(b6b5c0, AuAny, AuW, AuW, AuW, AuW), {0x659770, (void *)moss_pointers}, hides}), {0x13ce968, 0x13ceee8, 0x13ce6bc, 0x13429a8, 0x12f8084}, 5000},
            {0xae9720, moss_saved, given, wordy_texts({{0x804d50, (void *)mild_written}, handle, AU(9b0890, AuAny, AuW, AuW, AuW)}), {0x13ce628, 0x1341408}, 500},
            {0x6f1e80, moss_visit, given, {AU(6fd260, AuAny, AuW), handle, {0x620470, (void *)moss_message}, AUC(444090, AuAt<AU_B>)}, {0x1306154, 0x1106c54}, 2000},
            {0x66fdf0, moss_folder, nothing, wordy_texts({narrows, {0xbe5570, (void *)wordy_search}, {0x4042d0, (void *)re_file_name}, {0xbcfef0, (void *)h9d_wide}, {0x66ddd0, (void *)&eve_two_texts<0x66ddd0>}, {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}}), {}, 1000},
            {0x7efb60, moss_uniforms, nothing, wordy_texts(with(joins, with(streams, {narrows}))), {}, 500},
            {0x8499a0, moss_lit, given_two, {AU(843d60, AuAny, AuW, AuW, AuW, AuW, AuIn<1>, AuIn<1>, AuW, AuW, AuW, AuW, AuB, AuW)}, {0x130b5c8}, 500},
            {0x5ce040, moss_track_text, answers_of, wordy_texts(with(streams, {{0x5a4a90, (void *)&due_name<0x5a4a90>}, narrows, AUC(496040, AuAny), {0x496610, (void *)re_file}, {0x5cdf30, (void *)moss_track}, AUC(8839b0, AuAny), {0x881f60, (void *)ng_text_given}, is_there, ref_gone})), {}, 500},
            {0x5ed820, moss_at_station, nothing, {AU(5316a0, AuAt<BRIEF_THINGS>, AuW, AuW), AU(5ec260, AuAny, AuW), AU(5f2560, AuFloat, AuW, AuIn<3>, AuW)}, {0x130b5c8}, 300},
            {0x59ad50, moss_time, given, {AU(5dc5b0, AuAny, AuW, AuW), AU(5d49d0, AuNoneMostly, AuW)}, {0x12f5638}, 500},
            {0x5d5730, moss_train_left, given, {AU(59acc0, AuAny, AuW), AU(5a7300, AuAt<AU_C>, AuW, AuW), AU(417c20, AuAny, AuW, AuW)}, {0x12f54e0}, 500},
            {0x946730, moss_called, both, wordy_texts({narrows, AUC(940ea0, AuAny), {0x403e50, (void *)&keen_ref<0x403e50>}, {0xbd1800, (void *)moss_kept}, ref_gone}), {0x133a274}, 300},
            {0x73e6b0, moss_fenced, answers_of, {AU(b885c0, AuAny, AuW, AuW)}, {0x13d01dc}, 2000},
            {0x73e600, moss_among, answers_of, {}, {0x13d01dc}, 1000},
            {0x54c410, moss_keepers, given, {AU(548c40, AuAny, AuW)}, {0x12f52bc}, 1000},
            {0x59b880, moss_line, answers_of, {alloc, AU(80b630, AuFirst, AuW), AU(5d9a00, AuAny, AuW, AuW, AuW), AU(5d4970, AuNoneMostly, AuW)}, {0x12f5638}, 500},
            {0x4ec920, moss_box, given, wordy_texts({{0x844220, (void *)&dawn_from<0x844220>}, {0x41bea0, (void *)&keen_told<0x41bea0>}}), {}, 300},
            {0xa32b20, moss_shop, writes_of, {{0x843c30, (void *)&rh_where<0x843c30>}}, {0x12f5494}, 300},
            {0xa89180, moss_ones, writes_of, {{0x843c30, (void *)&rh_where<0x843c30>}}, {0x13cde74}, 300},
            {0x45e0e0, moss_library, nothing, {AUC(dde54d, AuAny, AuW, AuW)}, {0xf260cc, 0x10f2f6c, 0x1106de4, 0x1106de8, 0x1106dec, 0x1106df0, 0x1106df4, 0x1106df8, 0x1106dfc, 0x1106e00, 0x1106e04, 0x1106e08, 0x1106e0c, 0x1106e10, 0x1106e14, 0x1106e18, 0x1106e1c, 0x1106e20, 0x1106e24, 0x1106e28, 0x1106e2c, 0x1106e30, 0x1106e34}, 300},
            {0x5ede30, moss_way, nothing, {AU(5ebeb0, AuAny, AuW), AU(5ec2c0, AuAny, AuW), AU(5f2460, AuAt<AU_A>, AuW, AuW, AuW), AU(5ebf30, AuYes, AuW, AuIn<3>, AuIn<3>)}, {0x12f5608}, 500},
            {0x51b350, moss_leaves, says, {AU(560f80, AuAt<AU_A>, AuW), AU(518390, AuNoneMostly, AuW, AuW)}, {0x12f537c}, 2000},
            {0xa329e0, moss_sells, answers, {{0x591e60, (void *)moss_seller}}, {0x12f5494}, 500},
            {0x98c880, moss_colours, nothing, {}, {0x130b5c8}, 500},
            {0xb7bf00, moss_put_in, says_of, {AU(b7a5a0, AuAny, AuW), AU(b44910, AuAny, AuW), AU(b61420, AuUpTo<3>, AuW, AuW, AuW)}, {0x13cee84}, 500},
            {0x529bd0, moss_stops, says_of, {}, {0x12f50d4}, 3000},
            {0x5adf90, moss_goes_on, given, {AU(5a7300, AuAt<AU_A>, AuW, AuW), line, AU(5d57f0, AuAny, AuW, AuW), AU(59b0f0, AuAny, AuW, AuIn<1>)}, {0x12f54e0}, 500},
            {0x475260, moss_names, both, {AU(cdb7b0, AuAny, AuW, AuW, AuW), AU(cdb970, AuAny, AuW, AuW)}, {0x10ec9e4, 0x10ec9e8, 0x10ec9ec, 0x10ec9f0, 0x10ec9f4, 0x10ec9f8, 0x10ec9fc, 0x10eca00, 0x10eca04}, 200},
            {0xb3a0b0, moss_two_words, row_of, wordy_texts(joins), {}, 300},
            {0x561420, moss_lifts, given, {AU(560f80, AuAt<AU_A>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_C>, AuW), AU(5610c0, AuMaybe<BRIEF_THINGS + 0x400>, AuW), AU(561120, AuMaybe<BRIEF_THINGS>, AuW), AU(5be100, AuAny, AuW, AuW)}, {0x12f5608}, 1000},
            {0x5c0120, moss_speed, answers, {AU(5d48d0, AuAny, AuW), AU(59acc0, AuAt<AU_A>, AuW)}, {0x12f5638}, 2000},
            {0x5cf2c0, moss_shown, given_two, {AU(869890, AuAny, AuW, AuW, AuW), AU(869950, AuAny, AuW, AuW, AuW)}, {0x130b5c8}, 2000},
            {0x63a9c0, moss_goes_back, nothing, {hides, shows, AU(6b0ea0, AuAny, AuW)}, {}, 300},
            {0x532b00, moss_platform, given, {AU(532930, AuMaybe<AU_B>, AuW, AuW), AU(737240, AuAny, AuW, AuW)}, {0x12f5338}, 500},
            {0x532ca0, moss_platform, given, {AU(532930, AuMaybe<AU_B>, AuW, AuW), AU(737270, AuAny, AuW, AuW)}, {0x12f5338}, 500},
            {0x98aec0, moss_fireworks, by_first, {}, {0x13ce5ec, 0x10f0ce8}, 2000},
            {0x58b9d0, fern_station, answers, {AU(5d4f10, AuMaybe<BRIEF_THINGS>, AuW), {0x5d4f70, (void *)fern_last}}, {0x12f5608}, 3000},
            {0x763380, moss_waits, nothing, {let_go, no_handle, AU(7cd220, AuAny, AuW, AuW, AuW), AU(760810, AuAny, AuW)}, {}, 300},
            {0x6f22f0, moss_visitor, nothing, {AU(6fef60, AuAny, AuW, AuW), AU(7f8530, AuAny, AuW)}, {0x1306154, 0x130abd4}, 500},
            {0xb6f5e0, moss_unlisted, given, {AU(b6b900, AuAny, AuW, AuW), AU(b6b880, AuAny, AuW, AuW)}, {0x13ce968}, 1000},
            {0xae7c50, moss_nameless, nothing, wordy_texts({{0xae50f0, (void *)moss_named}}), {0x13ce548}, 200},
            {0x887c90, moss_list_page, nothing, wordy_texts({AU(6a3df0, AuAny, AuW)}), {}, 500},
            {0xb52180, moss_pointer, given, {AU(b51ad0, AuAny, AuW, AuIn<2>), AU(b48240, AuAny, AuW, AuW, AuB)}, {0x13ce968, 0x12f83f0}, 500},
            {0x982860, moss_text, given, wordy_texts({{0x982660, (void *)moss_name_of}, AU(981dd0, AuAny, AuW, AuW)}), {}, 300},
            {0x71ded0, moss_follows, given, {AU(72caf0, AuAny, AuW), let_go}, {}, 300},
            {0x5fc4f0, [](Rng &r) { brief_fresh(r), apt_args(r); }, answers_two, wordy_texts({AU(6abd90, AuFirst, AuW, AuW, AuW)}), {}, 200},
        });
    }
#endif
