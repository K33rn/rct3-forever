// Nineteen more functions that ask what a thing refers to: windows made for what they are about, texts replaced in, a command line read, a shadow of the hills (forever/src/rewrite/repeats_zzzzm.cpp).
#if EQUIV_PART == 1
static U elm_letters(Rng &r) { static const char *const NAMES[] = {"Duck", "", "a long name of a thing", "Lion"}; return r.range(0, 4) ? (U)(uintptr_t)NAMES[r.range(0, 3)] : 0; }   // (in bytes)
template <U AT, class... A> static U __thiscall elm_titled(U self, U maker, U **name, A... a) { return h6_note<AT>(self, maker, a...), nb_note(AT, *name), self; }
template <U AT> static U *__thiscall elm_called(U *ref, const char *name, U from, U one) { return ra_letters(AT, name), dev_note(AT, from), dev_note(AT, one), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
// where each is
static void elm_places(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130b5c8) = 0, ic_self(0x40) = ic_p(AU_A), ic_self(0x44) = (U)r.range(-1, 3), *arena<U>(0x60) = ic_p(AU_B), *arena<U>(AU_B) = ic_p(AU_C), *arena<U>(AU_B + 4) = (U)r.range(-1, 5);
    for (U k = 0; k < 3; k++) swift_ref(r, AU_A + k * 0x28 + 8, 0x14, r.range(0, 5) ? brief_thing((U)r.range(0, 2)) : 0, 0, k), auc_link(AU_A + k * 0x28 + 8, 0x120 + k * 0x20);
    for (U k = 0; k < 5; k++) *arena<U>(AU_C + k * 4) = r.range(0, 7) ? brief_thing((U)r.range(0, 2)) : 0;
}
// skins
static U __thiscall elm_grown(U *all, U many) { return h6_note<0x4a61f0>((U)(uintptr_t)all, many), all[1] = many, dev_next(); }
template <U AT> static U __cdecl elm_far() { return dev_note(AT, 1), dev_next() % 3 * 0x40; }
static U __fastcall elm_version(U of) { return dev_note(0xbb3e70, of), ic_p(AU_C + dev_next() % 4 * 4); }
static void elm_skins(Rng &r) {
    brief_fresh(r), rpv_global(0x1303cfc) = r.next(), apt_byte(r, IC_SELF + 0x1cc, 4), ic_self(0xc8) = r.range(0, 9) ? ic_p(AU_A) : 0, ic_self(0x1c4) = ic_p(AU_D), ic_self(0x1c8) = (U)r.range(0, 2), nt_handles();
    if (r.range(0, 3)) arena<uint8_t>(IC_SELF + 0x1cc)[0] = 0;
    for (U k = 0; k < 5; k++) *arena<U>(AU_A + k * 0x40 + 0x24) = (U)r.range(-1, 3), *arena<U>(AU_A + k * 0x40 + 0x28) = ic_p(AU_B), *arena<uint8_t>(AU_C + k * 4 + 1) = (uint8_t)k, *arena<U>(AU_B + k * 8 + 4) = elm_letters(r);
}
// effects
static void elm_effects(Rng &r) {
    const U many = (U)r.range(0, 3);
    U *const a = arena<U>(0x60);
    brief_fresh(r), rpv_global(0x12f5264) = 0, broom_list(AU_A, AU_B, many), a[0] = r.next(), a[1] = ic_p(AU_A), a[2] = r.next(), a[3] = (U)r.range(many ? 0 : 1, 4), a[4] = (r.next() & ~0xffu) | (U)r.range(0, 1), *arena<U>(AU_A + 0x10) = ic_p(AU_B + (many ? many - 1 : 0) * 0x10);
    for (U k = 0; k < 3; k++) *arena<U>(AU_B + 8 + k * 0x10) = ic_p(AU_C + k * 0x20), swift_ref(r, AU_C + k * 0x20, 0x14, k + 1 == many || r.range(0, 5) ? brief_thing(k) : 0, 0, k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x40) = r.range(0, 4) ? r.next() | 1 : r.next() & ~1u;
}
static void elm_three(Rng &r) { brief_fresh(r); for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 4) = wordy_any(), gorse_loose(*arena<U>(AU_A + k * 4), r); }
// a marker
template <U AT> static float *__fastcall elm_matrix(float *to, U a, U b, U c, U d, U e, U f) { for (U v : {a, b, c, d, e, f}) dev_note(AT, v); for (U k = 0; k < 16; k++) ((U *)to)[k] = dev_next(); return to; }
static void elm_marker(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0), due_of(r, IC_SELF, 0x1310f90, 0, 0xbc, 0, true), ic_self(0xc4) = r.range(0, 9) ? ic_p(AU_A) : 0, ic_self(0x44) = ic_p(AU_B), *arena<U>(AU_B) = r.range(0, 7) ? r.next() | 1 : 0, ic_self(0x54) = ic_p(AU_B + 0x40), *arena<U>(AU_B + 0x44) = r.next() | 1, *arena<U>(AU_B + 0x48) = r.range(0, 7) ? ic_p(AU_C) : 0;
    *arena<uint8_t>(AU_C + 0xd0) = (uint8_t)r.range(0, 5), *arena<uint8_t>(AU_C + 0x88) = (uint8_t)r.range(0, 255), *arena<uint8_t>(AU_C + 0x89) = (uint8_t)r.range(0, 255), rpq_table(AU_C, swift_table(0), {AUV(0x30, 7002530, AuUpTo<5>, AuW)});
    ic_self(0xc8) = r.range(0, 7) ? *arena<uint8_t>(AU_C + 0x89) : r.next(), ic_self(0xcc) = r.range(0, 7) ? *arena<uint8_t>(AU_C + 0x88) : r.next(), ic_self(0xd0) = (U)r.range(0, 1), ic_self(0xd4) = r.range(0, 5) ? *(const uint8_t *)(uintptr_t)(0xf6a5ac + *arena<uint8_t>(AU_C + 0xd0)) : r.next();
}
// where a car is
static void __thiscall elm_point(U self, U *to, U which) { h6_note<0x58df20>(self, which); for (U k = 0; k < 4; k++) to[k] = dev_next() & 0xbfffffff; }
static U elm_bits(float v) { U bits; memcpy(&bits, &v, 4); return bits; }
static U __thiscall elm_hit(U all, U a, U b, U c, U *matrix, U d, float e, U f, U g, U h, U i, U j) { h6_note<0x5da220>(all, a, b, c, d, elm_bits(e), f, g, h, i, j); for (U k = 0; k < 13; k++) if (k % 4 != 3) dev_note(0x5da220, matrix[k]); for (U k = 0; k < 16; k++) if (k % 4 != 3) matrix[k] = dev_next() & 0xbfffffff; return dev_next(); }
static U *__fastcall elm_fallen(U *to, U self, U which) { dev_note(0x4c5460, self), dev_note(0x4c5460, which); for (U k = 0; k < 16; k++) to[k] = dev_next(); return to; }
static U *__thiscall elm_along(U track, U *to, U along) { h6_note<0x50e6a0>(track, along); for (U k = 0; k < 16; k++) to[k] = dev_next(); return to; }
static void elm_car(Rng &r) {
    static const U DOES[] = {9, 0xa, 0xd, 0xf, 0xa, 0, 0xb, 0xe};
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(AU_D), arena<U>(0x60)[1] = (U)r.range(0, 3), due_of(r, IC_SELF, 0x12f54e0, 0, 0x374, 0), ic_self(0x38c) = DOES[r.range(0, 7)], ic_self(0x3d0) = ic_p(AU_A);
}
static U *__thiscall elm_text_found(U *ref, const char *name, U from, U one) { ra_letters(0x4040f0, name), dev_note(0x4040f0, from), dev_note(0x4040f0, one); return ref[0] = dev_next(), ref[2] = re_text(re_one_of(RE_WORDS))[3], ref; }
static U **__thiscall elm_own_name(U **to, U own) { dev_note(0x41c740, own), *to = re_text(re_one_of(RE_WORDS)); return to; }
// a choice of views
static void elm_choice(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), nt_handles(), a[0] = r.range(0, 2) ? ic_p(AU_A) : 0, a[1] = r.next(), a[2] = r.next(), a[3] = ic_p(AU_D), *arena<U>(AU_D) = wordy_any(), rpv_global(0x12f0074) = r.range(0, 9) ? ic_p(AU_B) : ic_p(AU_A), rpv_global(0x130ac18) = 0, broom_kind(0x10e00, (U)(r.range(0, 5) != 0), 1, 1);
    for (U k = 4; k < 8; k++) a[k] = r.range(0, 4) ? brief_thing(k - 4) : 0;
    for (U at : {(U)AU_A, (U)AU_B}) rpq_table(at, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), *arena<U>(at + 4) = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0);
}
// an animal's name
static void elm_animal(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), a[0] = ic_p(BRIGHT_OUT), ic_self(0xa4) = (U)r.range(0, 4), apt_byte(r, IC_SELF + 0xfc, 1), *arena<U>(AU_A + 8) = r.range(0, 5) ? moor_letters() : 0;
    for (U k = 1; k < 4; k++) a[k] = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
// columns
static void elm_columns(Rng &r) {
    brief_fresh(r), rpv_global(0x134180c) = ic_p(AU_A), *arena<U>(AU_A + 0x14) = (U)r.range(-1, 5), rpv_global(0x1302120) = r.range(0, 4) ? moor_letters() : 0, rpv_global(0x12fa23c) = r.range(0, 4) ? moor_letters() : 0, ic_self(0xd4) = ic_p(AU_B), *arena<U>(AU_B + 0x114) = wordy_any();
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + 0x18 + k * 4) = r.range(0, 2) ? ic_p(AU_C + k * 0x20) : 0, ic_self(0xd8 + k * 4) = brief_thing(k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x114) = wordy_any();
    for (U k = 0; k < 3; k++) ic_self(0xec + k * 4) = brief_thing(4 + k);
}
static U __thiscall elm_space(U room, U many, const U *low, const U *high) { return h6_note<0xa0c410>(room, many, low[0], low[1], high[0], high[1]), room; }
static void elm_feathers(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.range(0, 1) ? ic_p(AU_A) : 0, apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_B + 4, 1), rpv_global(0x13422c8) = ic_p(AU_B), rpv_global(0x10ec9e4) = r.next(), rpv_global(0x13422b0) = ic_p(AU_C), rpv_global(0x13d0e04) = r.next(); }
// a model ended
static void elm_ended(Rng &r) {
    brief_fresh(r), nt_handles(), auc_link(IC_SELF + 0x140, 0x120), auc_link(IC_SELF + 0xb0, 0x160), ic_self(0xa8) = r.range(0, 1) ? ic_p(AU_A) : 0, ic_self(0xd0) = (U)r.range(-2, 2), ic_self(0xcc) = (U)r.range(-2, 2), ic_self(0xd4) = r.range(0, 1) ? ic_p(AU_C) : 0, *arena<U>(AU_C - 4) = (U)r.range(0, 5);
    if (r.range(0, 3) == 0) ic_self(0x148 + (U)r.range(0, 1) * 4) = 0;
}
// scenery's buttons
static void elm_scenery(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), a[0] = r.range(0, 3) ? 0x1ee3a64d + (U)r.range(-3, 12) : 0x11, a[1] = r.range(0, 3) ? ic_p(AU_B) : r.next(), ic_self(0x118) = ic_p(AU_B), ic_self(0x148) = ic_p(AU_A), apt_byte(r, IC_SELF + 0x14c, 1), *arena<U>(AU_B + 0x1a4) = (U)r.range(1, 3), ic_self(0x190) = (U)r.range(-1, 3), whin_object(r, 0x1306194, AU_D), whin_object(r, 0x13429a8, AU_B), rpq_table(AU_A, swift_table(0), {AUV(0xf8, 7002531, AuAny, AuW), AUV(0xfc, 7002532, AuAny, AuW)});
}
static U __thiscall elm_shape(U room, const U *low, const U *high, U one) { return h6_note<0x6a3b60>(room, low[0], low[1], high[0], high[1], one), room; }
static void elm_drawer(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.next(), rpv_global(0x10ec9e8) = r.next(), rpv_global(0x13d0e04) = r.next(), ic_self(0xc) = wordy_any(), ic_self(0x10) = wordy_any(); }
// a command line
static int __cdecl elm_said(const char *what) { return ra_letters(0xde073a, what), (int)dev_next(); }
static char *__cdecl elm_kept(char *to, const char *what, U many) { return dev_note(0xddef30, (U)(uintptr_t)to), ra_letters(0xddef30, what), dev_note(0xddef30, many), to; }
static U *__fastcall elm_option(U *to, U options, U *next, U words, U many, U how) { return dev_note(0x7002533, options), dev_note(0x7002533, *next), dev_note(0x7002533, words), dev_note(0x7002533, many), dev_note(0x7002533, how), *next += dev_next() % 2, to[0] = dev_next(), to[1] = dev_next() % 5 ? ~0u : dev_next(), to; }
static void elm_line(Rng &r) {
    static const char *const WORDS[] = {"-size", "-a", "/full", "park.dat", "", "-Size"};
    U *const a = arena<U>(0x60);
    brief_fresh(r), a[0] = ic_p(BRIGHT_OUT), a[1] = r.next(), a[2] = ic_p(AU_C), a[3] = ic_p(AU_A), a[4] = (U)r.range(0, 5), a[5] = ic_p(AU_B), *arena<U>(AU_C) = (U)r.range(0, 2), rpv_global(0x13d28c0) = r.next(), rpv_global(0x10f2e60) = r.next(), rpv_global(0x13d2944) = r.next();
    for (U k = 0; k < 8; k++) *arena<U>(AU_A + k * 4) = (U)(uintptr_t)WORDS[r.range(0, 5)];
    const U many = (U)r.range(0, 4);
    for (U k = 0; k <= many; k++) *arena<U>(AU_B + k * 0x18) = (U)(uintptr_t)WORDS[k], *arena<U>(AU_B + k * 0x18 + 4) = (U)r.range(0, 2), *arena<U>(AU_B + k * 0x18 + 8) = k < many ? (U)(uintptr_t)(void *)elm_option : 0;
}
static void elm_shadow(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.range(0, 1) ? ic_p(AU_A) : 0, apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_B + 4, 1), rpv_global(0x1313cb0) = ic_p(AU_B), rpv_global(0x13d0e04) = r.next(), rpv_global(0x13d0db8) = r.next(), rpv_global(0x10ed76c) = (U)r.range(-2, 4), rpv_global(0x10ed780) = (U)r.range(-1, 2); }
// what is chosen, shown
template <U AT> static U __thiscall elm_assigned(U *slot, const U *ref) { return auc_assigned<AT>(slot, ref), slot[5] = ref[5] ? ic_p(AU_A) : 0, dev_next(); }
static void elm_chosen(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13cdfc4) = 0, rpv_global(0x130b5c8) = 0, *arena<U>(0x60) = r.range(0, 9) ? ic_p(AU_B) : 0, ic_self(0x1b4) = r.range(0, 1) ? ic_p(AU_C) : 0, rpq_table(AU_C, swift_table(0), {AUV(0, 7002534, AuAny, AuW, AuW)}), rpq_table(AU_B + 0x40, swift_table(1), {AUV(0, 7002535, AuAny, AuW)}), *arena<U>(AU_A + 0x13c) = (U)r.range(-1, 4);
    broom_kind(0x10e00, (U)(r.range(0, 3) != 0), 1, 1);
    for (U k = 0; k < 3; k++) heath_linked(r, IC_SELF + 0x128 + k * 0x1c, 0x130b5c8, 0, k), *arena<U>(0x1c00c + k * 0x40) = r.range(0, 2) ? brief_thing(k + 3) : 0, rpq_table(BRIEF_THINGS + (k + 3) * 0x200, swift_table(2), {{4, (void *)&broom_class<0x10e00>}});
}
// a camera of a ride
static U __thiscall elm_attached(U self, U in, U a, U b, U c, U *text, U one) { return h6_note<0xb42f50>(self, in, a, b, c, one), nb_note(0xb42f50, text), dev_next(); }
static void elm_maker(Rng &r, U global) { rpv_global(global) = ic_p(AU_C), rpv_global(0x10ec9e8) = r.next(), *arena<U>(AU_C + 8) = elm_letters(r), *arena<U>(AU_A + 8) = elm_letters(r), *arena<U>(AU_D) = wordy_any(), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(AU_A) : 0, arena<U>(0x60)[1] = r.range(0, 3) ? ic_p(AU_D) : 0; }
static void whole_numbers(U at) { for (U k = 0; k < 3; k++) *arena<U>(at + k * 4) &= 0xbfffffff; }   // (floats copied quietly)
static void elm_camera(Rng &r) {
    const U about = BRIEF_THINGS;
    brief_fresh(r), elm_maker(r, 0x1106cf4), arena<U>(0x60)[2] = ic_p(about), rpv_global(0x12f5544) = 0, rpv_global(0x12f4b54) = 1, broom_kind(0x10e00, (U)(r.range(0, 3) != 0), (U)r.range(0, 1), 1);
    rpq_table(about, swift_table(0), {{4, (void *)&broom_class<0x10e00>}, AUV(0xac, 7002536, AuMaybe<AU_A>, AuW), AUV(0xa8, 7002537, AuAt<AU_T>, AuW, AuW), AUV(0x100, 7002538, AuUpTo<3>, AuW)});
    *arena<U>(about + 0x6f4) = ic_p(AU_B), *arena<U>(AU_B + 8) = (U)r.range(-1, 3), *arena<U>(about + 0x380) = (U)r.range(-2, 2), whole_numbers(about + 0x3b4), whole_numbers(AU_T), *arena<U>(about + 0x388) = (U)r.range(-2, 2), *arena<uint8_t>(AU_B + 0x49) = (uint8_t)r.range(0, 6), *arena<U>(AU_B + 0x40 + 0x13c) = r.range(0, 4) ? r.next() : 0;
}
// a path's arrows
static U *__thiscall elm_event(U *event, U what, U other, U a, U b) { return h6_note<0xbd1940>(0, what, other, a, b), event[0] = dev_next(), event; }
static void elm_arrows(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), elm_maker(r, 0x12f53cc), a[2] = r.range(0, 4) ? ic_p(BRIEF_THINGS + 0x40) : 0, a[3] = r.next(), a[4] = r.next(), a[5] = r.next(), rpv_global(0x12f5544) = 0, broom_kind(0x10e00, (U)r.range(0, 1), 1, 1), apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_C + 4, 1), rpq_table(BRIEF_THINGS, swift_table(0), {{4, (void *)&broom_class<0x10e00>}});
    rpv_global(0x10ee998) = ic_p(0x10900), *arena<U>(0x10900) = ic_p(0x10920), rpv_global(0x1103b6c) = brief_thing(3), rpv_global(0x13d0e04) = r.next();
    for (U at : {(U)AU_B, (U)(AU_B + 0x40)}) rpq_table(at, swift_table(1), {AUV(0, 7002539, AuAny, AuW, AuW), AUV(8, 7002540, AuAt<0x10a00>, AuW, AuW, AuW, AuW), AUV(0xc, 7002541, AuAny, AuW)}), *arena<U>(at + 4) = (r.next() & ~0xffffu) | (U)r.range(1, 2);
}
// a show after another
static int __cdecl elm_print(char *to, const char *how, U a, U b, U c, U d) {
    static const char SAYS[] = "line";
    ra_letters(0xddcdb5, how);
    if (how[0] == '"') ra_letters(0xddcdb6, (const char *)(uintptr_t)a), dev_note(0xddcdb5, b), dev_note(0xddcdb5, c);
    else for (U v : {a, b, c, d}) dev_note(0xddcdb5, v);
    for (U k = 0; k < sizeof SAYS; k++) to[k] = SAYS[k];
    return 4;
}
static U __thiscall elm_noted(U self, const char *line) { return h6_note<0x9eba70>(self), ra_letters(0x9eba70, line), dev_next(); }
static void elm_show(Rng &r) {
    brief_fresh(r), apt_byte(r, IC_SELF + 0x1f0, 1), *arena<float>(IC_SELF + 0x1e8) = r.real(0, 900), rpv_global(0x10f1f0c) = r.next(), rpv_global(0x1341c60) = (U)r.range(-1, 3), rpv_global(0x1341c54) = (U)r.range(1, 3), rpq_table(AU_A, WORDY_TABLES, {{4, (void *)re_more}, AUV(8, 7002542, AuAny, AuW), AUV(0x10, 7002543, AuNo, AuW)});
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
            {0x98fa60, elm_places, given, wordy_texts({handle, no_handle, let_go, {0x40f730, (void *)moor_gone}, {0x733a90, (void *)&auc_assigned<0x733a90>}}), {0x130b5c8}, 5000},
            {0x4a6d20, elm_skins, nothing, wordy_texts(with(joins, {alloc, room, handle, let_go, narrow, ref_gone, {0x410c90, (void *)&keen_ref<0x410c90>}, AU(bb5120, AuUpTo<2>, AuW), {0xbb3d70, (void *)&elm_far<0xbb3d70>}, {0xbb51b0, (void *)&elm_far<0xbb51b0>}, AU(bb5130, AuFirst, AuW), {0xbb3e70, (void *)elm_version}, {0x4a61f0, (void *)elm_grown}, {0x4a47b0, (void *)&auc_assigned<0x4a47b0>}, {0xaf19c0, (void *)flax_bar}})), {0x1303cfc}, 5000},
            {0x5516d0, elm_effects, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]), 0u; }, wordy_texts({all_there, known, AU(550470, AuFirst, AuW, AuW, AuW, AuW), AU(54e150, AuFirst, AuW, AuW), AU(54b3a0, AuAny, AuW), AU(54e640, AuAny, AuW, AuW)}), {0x12f5264}, 5000},
            {0xcd25c0, elm_three, [](void *fn) { return ((U(__fastcall *)(void *, void *, void *, void *))fn)(arena<void>(BRIGHT_OUT), arena<void>(AU_A), arena<void>(AU_A + 4), arena<void>(AU_A + 8)); }, wordy_texts(with(joins, {room, {0xbcee60, (void *)keen_found}, {0xbd0810, (void *)due_part}})), {}, 5000},
            {0x736a90, elm_marker, given, {AU(861050, AuAny, AuW, AuW), AU(8656e0, AuAny, AuW), AU(728d70, AuUpTo<2>, AuW, AuW), {0x85db30, (void *)&elm_matrix<0x85db30>}, {0x85cc50, (void *)&elm_matrix<0x85cc50>}, AU(869400, AuAny, AuW, AuIn<16>), AU(869860, AuAny, AuW, AuW)}, {0x1310f90}, 10000},
            {0x5a8e50, elm_car, given_two, {{0x843c30, (void *)&rh_where<0x843c30>}, {0x58df20, (void *)elm_point}, AU(59b030, AuAt<AU_B>, AuW), {0x5da220, (void *)elm_hit}, {0x4c5460, (void *)elm_fallen}, AU(5a7300, AuAt<AU_B>, AuW, AuW), AU(561240, AuAt<AU_C>, AuW, AuW), {0x50e6a0, (void *)elm_along}}, {0x12f54e0}, 5000},
            {0x472750, elm_choice, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]); }, wordy_texts({alloc, handle, no_handle, let_go, narrow, ref_gone, {0x410c90, (void *)&keen_ref<0x410c90>}, AU(61c7f0, AuFirst, AuW, AuW, AuW, AuW, AuX), {0x8088c0, (void *)rpk_field}, AU(8087e0, AuAny, AuW, AuW)}), {0x12f0074, 0x130ac18}, 5000},
            {0xb37f70, elm_animal, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, wordy_texts(with(joins, {room, {0x4040f0, (void *)elm_text_found}, ref_gone, AU(b44ef0, AuAt<AU_A>, AuW), {0x4420e0, (void *)h9h_before}, {0x442120, (void *)h9h_both}})), {}, 5000},
            {0x9dd650, elm_columns, nothing, wordy_texts({{0x9da640, (void *)&broom_writes<0x9da640, U>}, {0x4d7e70, (void *)&h9h_c_text<0x4d7e70>}}), {0x134180c, 0x1302120, 0x12fa23c}, 5000},
            {0xa0db30, elm_feathers, answers_of, wordy_texts(with(makers, {alloc, ref_gone, AU(cded30, AuAny, AuW, AuW, AuW), AU(a0ef70, AuFirst, AuW), {0xa0c410, (void *)elm_space}, {0x703a90, (void *)&elm_called<0x703a90>}, {0xbdf160, (void *)&h6_lookup<0xbdf160>}, AU(cc1f30, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW)})), {0x13422c8, 0x10ec9e4, 0x13422b0, 0x13d0e04}, 1000},
            {0xb4bca0, elm_ended, nothing, wordy_texts(with(libraries, {unlistened, gone, AU(86a0d0, AuAny, AuW), AUC(425920, AuAt<AU_B>), AU(9fb280, AuAny, AuW, AuW), AUC(8ea330, AuAt<AU_D>), AU(8eb6c0, AuAny, AuW, AuW), {0xddcf39, (void *)moor_each_gone}, AU(4749e0, AuAny, AuW), AU(800940, AuAny, AuW)})), {}, 3000},
            {0x70ed50, elm_scenery, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {AU(701f50, AuAny, AuW, AuW), AUC(708960, AuUpTo<4>), AU(708970, AuAt<AU_C>, AuW), AU(833850, AuAt<AU_B>, AuW), AU(a62ef0, AuAny, AuW, AuIn<3>), AUC(a63450, AuAt<AU_A>), AUC(708520, AuAt<AU_D>), AU(70ecc0, AuAny, AuW)}, {0x1306194, 0x13429a8}, 10000},
            {0x438c50, elm_drawer, answers_of, wordy_texts({alloc, listens, array, {0x6a3b60, (void *)elm_shape}, {0xbdf160, (void *)&h6_lookup<0xbdf160>}, AU(be6a60, AuFirst, AuW, AuW), AU(4368b0, AuAny, AuW)}), {0x10ec9e8, 0x13d0e04}, 1000},
            {0xc1b6d0, elm_line, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5]); }, wordy_texts({room, compares, {0xde073a, (void *)elm_said}, {0xddef30, (void *)elm_kept}}), {0x13d28c0, 0x10f2e60, 0x13d2944}, 5000},
            {0x8e96b0, elm_shadow, answers_of, wordy_texts(with(makers, {alloc, AU(8fb150, AuAny, AuW), {0xbdf180, (void *)&h6_lookup<0xbdf180>}, {0xbdf160, (void *)&h6_lookup<0xbdf160>}, AU(bfcf40, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW)})), {0x1313cb0, 0x13d0e04, 0x13d0db8, 0x10ed76c, 0x10ed780}, 1000},
            {0xa9b950, elm_chosen, given, wordy_texts({alloc, known, handle, no_handle, let_go, {0x40f730, (void *)moor_gone}, AU(a9b800, AuAny, AuW), AU(a9aa60, AuAny, AuW), {0x532a80, (void *)&auc_assigned<0x532a80>}, AU(830740, AuFirst, AuW, AuW, AuW, AuW), {0x733a90, (void *)&auc_assigned<0x733a90>}, AU(82a7b0, AuAny, AuW, AuW), AU(82fb30, AuAny, AuW, AuW, AuW), AU(6c3050, AuFirst, AuW, AuW, AuW, AuW), {0x664810, (void *)broom_made_one}, {0xa9a810, (void *)&elm_assigned<0xa9a810>}}), {0x13cdfc4, 0x130b5c8}, 5000},
            {0x448790, elm_camera, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, wordy_texts(with(joins, {all_there, listens, child, {0x4040f0, (void *)elm_text_found}, ref_gone, no_bytes, {0x6af7e0, (void *)&elm_titled<0x6af7e0>}, {0x41c740, (void *)elm_own_name}, AU(bcd1f0, AuMaybe<AU_B + 0x40>, AuW, AuW), {0xbd1430, (void *)&keen_told_bytes<0xbd1430>}, AU(b43e30, AuFirst, AuW, AuW, AuW), {0xb42f50, (void *)elm_attached}, AU(b42390, AuAny, AuW), AU(4873b0, AuFirst, AuW, AuW, AuW), AU(813fc0, AuFirst, AuW, AuW, AuW), AU(83f800, AuAny, AuW, AuW, AuW), AU(448410, AuAny, AuW, AuW, AuW, AuW), AU(839190, AuAny, AuW, AuW), AU(4c02f0, AuAny, AuW), AU(487b90, AuAny, AuW, AuW, AuW), AU(bd14e0, AuAny, AuW, AuIn<1>)})), {0x1106cf4, 0x10ec9e8, 0x12f5544, 0x12f4b54}, 10000},
            {0x583ef0, elm_arrows, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, wordy_texts(with(joins, with(makers, {alloc, {0x5f7c50, (void *)&elm_titled<0x5f7c50, U, U, U>}, {0x41c740, (void *)&broom_writes<0x41c740>}, AU(bd2740, AuAny, AuW), {0xbdf160, (void *)&h6_lookup<0xbdf160>}, {0xbd1940, (void *)elm_event}, AU(bd34e0, AuAny, AuW, AuIn<1>), AU(5826d0, AuUpTo<4>, AuW), AU(6c3050, AuFirst, AuW, AuW, AuW, AuW), AU(6c2e80, AuAny, AuW, AuW), AUF(bec340, AuAt<AU_B>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_B + 0x40>, AuW, AuW), AUF(be8fe0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(5f76f0, AuAny, AuW)}))), {0x12f53cc, 0x10ec9e8, 0x12f5544, 0x10ee998, 0x1103b6c, 0x13d0e04}, 5000},
            {0x9ebc70, elm_show, nothing, wordy_texts(with(joins, {room, same, search, searched, file_name, {0xc1a8c0, (void *)h9zb_now}, {0xddcdb5, (void *)elm_print}, {0x9eba70, (void *)elm_noted}, {0xc03a80, (void *)wordy_folder}, AUC(440fd0, AuAt<AU_C>), AU(440bf0, AuAny, AuW, AuW, AuW), AU(440e70, AuAny, AuW), AU(440ea0, AuAny, AuW), {0x7faf90, (void *)flax_loaded}})), {0x10f1f0c, 0x1341c60, 0x1341c54}, 5000},
        });
    }
#endif
