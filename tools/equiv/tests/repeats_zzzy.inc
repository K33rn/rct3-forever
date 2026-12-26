// And fifty-nine more functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzy.cpp).
#if EQUIV_PART == 1
enum : U { CALM_OUT = 0x70, CALM_MORE = 0x100 };   // where what is given back goes, and more of what is given
template <U AT> static U __stdcall calm_told_windows(U window, U is) { return dev_note(AT, window), dev_note(AT, is), dev_next(); }
// what is given, given back
template <U AT, class... A> static U *__thiscall calm_second(U self, U *to, A... a) { return h6_note<AT>(self, a...), to[0] = dev_next(), to; }
// one of the game's texts found by another in bytes
template <U AT> static U *__thiscall calm_found(U *ref, U **name, U from, U one) { return re_note_bytes(AT, *name), au_note<AT>(from), dev_note(AT, one), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
template <U AT> static U __thiscall calm_ref_told(U self, const U *ref, U none) { return h6_note<AT>(self, none), dev_note(AT, ref[0]), dev_next(); }
static U __thiscall calm_ref_is(const U *ref, U none) { return dev_note(0xbd1420, ref[0]), dev_note(0xbd1420, none), (dev_next() & ~0xffu) | (dev_next() % 2); }
template <U AT> static U __thiscall calm_letters(U self, const char *words) { return dev_note(AT, self), ra_letters(AT, words), dev_next(); }
template <U AT> static U **__fastcall calm_text_of(U self) { return dev_note(AT, self), *arena<U>(0x90) = wordy_any(), arena<U *>(0x90); }
static void __fastcall calm_after_letters(U **to, const uint16_t *letters, U **with) {
    for (; letters && *letters; letters++) dev_note(0x442120, *letters);
    dev_note(0x442120, 0), nb_note(0x442120, *with), *to = (U *)(uintptr_t)wordy_any();
}
static void __thiscall calm_roomier(U *all, U many) { h6_note<0x417c20>((U)(uintptr_t)all, many), all[1] = many; }
static void __thiscall calm_boxed(U box, U *message, U *title, U over, U buttons, U *start, U how) { h6_note<0x6a6ac0>(box, over, buttons, how); for (U *text : {message, title, start}) nb_note(0x6a6ac0, text), --text[0]; }
static void calm_from(U at, U k) { *arena<U>(at) = ic_p(0x1c000 + k * 0x40); }   // (what a reference has already)

static void calm_window(Rng &r) { brief_fresh(r), ic_self(0x14) *= (U)(r.range(0, 4) != 0), rpv_global(0x10edbb0) = r.range(0, 4) ? r.next() : 0; }
static void calm_group(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x13064a0, 1, 0x1a4, 0), apt_byte(r, 0x60, 1); if (r.range(0, 1)) swift_ref(r, IC_SELF, 0x1a4, 0, 1, 0); }
static void calm_rated(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f54e0, 1, 0x374, 0), ic_self(0x6f4) = ic_p(AU_A), ic_self(0x66c) *= (U)(r.range(0, 5) != 0), *arena<float>(IC_SELF + 0x6c0) = r.range(0, 5) ? r.real(0, 2) : 0.9f, *arena<float>(IC_SELF + 0x5dc) = r.real(-9e4f, 9e4f);
    for (U k = 0x90; k <= 0xac; k += 4) *arena<U>(AU_A + k) = (U)r.range(-50, 50);
    for (U k : {0x668, 0x664, 0x660, 0x5fc, 0x3d8, 0x6b0}) ic_self(k) = (U)r.range(-900, 900);
}
static void calm_numbered(Rng &r) { brief_fresh(r), ic_self(0xd8) = wordy_any(), ic_self(0xec) = ic_p(AU_A), *arena<U>(AU_A + 0x114) = wordy_any(); }
static void calm_plays(Rng &r) {
    brief_fresh(r), ic_self(0x190) = (U)(r.range(0, 4) ? 0xf : r.range(0, 1) * 3), ic_self(0x194) = (U)r.range(0, 3), ic_self(0x53c) = (U)r.range(0, 4), ic_self(0x540) = (U)r.range(0, 3), *arena<float>(IC_SELF + 0x534) = r.real(-1, 3), *arena<float>(0x60) = r.real(0, 3);
    for (U k = 0; k < 5; k++) {
        rpv_global(0x10efc20 + k * 4) = ic_p(AU_B + k * 0x40), *arena<U>(AU_B + k * 0x40) = (U)r.range(0, 4);
        for (U i = 1; i < 6; i++) *arena<U>(AU_B + k * 0x40 + i * 4) = (U)r.range(0, 0x140);
    }
    rpq_table(IC_SELF, swift_table(0), {AUV(0x13c, 7002220, AuAny, AuW)});
}
static void calm_time(Rng &r) { brief_fresh(r), ic_self(0x74) = ic_p(AU_A), *arena<U>(AU_A + 8) = due_words(r); }
static void calm_current(Rng &r) { brief_fresh(r), *arena<U>(0x60) = (U)(r.range(0, 1) ? 0 : r.range(0, 4)), ic_self(0x90) *= (U)r.range(0, 1), rpq_table(IC_SELF, swift_table(0), {AUV(0x68, 7002221, AuFloat, AuW)}); }
static void calm_file(Rng &r) { brief_fresh(r), ic_self(8) = wordy_any(), rpv_global(0x1342788) = r.next(); }
static void calm_keys(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = (U)r.range(0, 3), arena<U>(0x60)[1] = (U)(r.range(0, 9) ? r.range(0, 2) : r.range(3, 5));
    for (U k = 0; k < 4; k++) ic_self(0x258 + k * 4) = ic_p(AU_A + k * 0xa0);
}
static void calm_placed(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x1103b60) = 1, quick_link(0x148, 0), calm_from(IC_SELF + 0x14c, 0), steady_family(AU_A, 1, r.range(0, 2) != 0), *arena<U>(0x60) = r.range(0, 4) ? ic_p(AU_A) : 0; }
static void calm_water_told(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x133a158, 1, 0x4c, 0), quick_link(0x38, 0), ic_self(0x34) = ic_p(AU_A), arena<U>(0x60)[0] = r.range(0, 7) ? ic_p(AU_A) : ic_p(AU_B), arena<U>(0x60)[1] = (U)(r.range(0, 7) ? r.range(1, 2) * 4 : r.range(0, 9));
    for (U at : {AU_A, AU_B}) *arena<U>(at + 0x20) = r.range(0, 7) ? r.range(0, 1) ? 0xd32435 : 0x16cbbe9 : r.next();
}
static void calm_name_plain(Rng &r) { brief_fresh(r), *arena<U>(0x60) = (U)r.range(0, 3), ic_self(0x20) = ic_p(AU_D); for (U k = 0; k < 4; k++) *arena<U>(AU_D + k * 4) = ic_p(AU_A + k * 0xc0), *arena<U>(AU_A + k * 0xc0 + 0xb4) = wordy_any(); }
static void calm_more_keys(Rng &r) { brief_fresh(r), apt_set(IC_SELF + 0x14c, (uint8_t)r.range(0, 1)), ic_self(0x148) = ic_p(AU_A), rpv_global(0x12f56d4) = r.range(0, 3) ? ic_p(AU_A) : r.next(), rpq_table(AU_A, swift_table(0), {AUV(0xfc, 7002222, AuAny, AuW)}); }
static void calm_saved(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(CALM_OUT), *arena<U>(CALM_OUT) = wordy_any(), rpv_global(0x12f7ecc) = 0, mild_part(AU_B, 0, 1, true, false, 0), *arena<U>(AU_B + 0x40) = ic_p(AU_B + 0x160), *arena<U>(AU_B + 0x170) = 0x30, *arena<U>(AU_B + 0x70) = wordy_any(), ic_self(0xfc) = ic_p(BRIEF_THINGS), apt_byte(r, BRIEF_THINGS + 0x2e4, 1), rpv_global(0x1103ba0) = r.next() & (r.range(0, 1) ? ~0u : ~0xffu), ic_self(0xd4) = ic_p(AU_D);
    au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 900);
}
static U __thiscall calm_colour(U *to, U is) { return dev_note(0xb97150, is), *to = dev_next(), dev_next(); }
static void calm_animal(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), ic_self(0xe4) = ic_p(AU_B), ic_self(0xf0) = ic_p(AU_C), *arena<float>(AU_A + 0xa0) = r.real(0, 1), *arena<float>(AU_A + 0xa4) = r.real(0, 1), *arena<float>(AU_A + 0x58) = r.range(0, 1) ? r.real(-900, 90000) : (float)r.range(-9, 9) * 60;
}
static void calm_hands(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x130694c, 1, 0x330, 0), *arena<U>(0x60) = ic_p(CALM_OUT), *arena<U>(CALM_OUT) = (U)(r.range(0, 3) ? r.range(0, 0x50) : r.range(0, 2) == 0 ? 9 : r.range(0, 1) ? 0x2b : 0x3a), apt_set(IC_SELF + 0xc7, (uint8_t)(r.range(0, 9) == 0)); }
static U __fastcall calm_design(U self) { return dev_note(0x7002223, self), ic_p(AU_A + dev_next() % 2 * 0x40); }
static void calm_sleepers(Rng &r) {
    brief_fresh(r), swift_pieces(r, 0x12f5608), arena<U>(0x60)[0] = ic_p(CALM_OUT), arena<U>(0x60)[1] = r.range(0, 9) ? brief_thing((U)r.range(1, 2)) : 0, arena<U>(0x60)[2] = r.next(), arena<U>(0x60)[3] = (U)r.range(0, 3), arena<U>(0x100)[0] = (U)r.range(4, 6), arena<U>(0x100)[1] = (U)r.range(0, 1) * r.next();
    for (U k = 1; k <= 4; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0x188, k < 4 && r.range(0, 14) ? brief_thing(k + 1) : 0, 1, 8 + k), rpq_table(BRIEF_THINGS + k * 0x200 + 0x40, swift_table(2), {{0x94, (void *)calm_design}}), apt_set(BRIEF_THINGS + k * 0x200 + 0x190, (uint8_t)(r.range(0, 7) == 0));
    for (U k = 2; k <= 4; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0x16c, brief_thing(k - 1), 1, k);
    for (U k = 0; k < 2; k++) *arena<U>(AU_A + k * 0x40 + 0x18) |= r.range(0, 9) ? 0x8000 : 0;
    ic_self(0x58) = ic_p(AU_B), au_floats(r, AU_B, AU_B + 0x80, 9);
}
static void calm_seat(Rng &r) {
    brief_fresh(r), rpv_global(0x130bbec) = 1, rpv_global(0x130b5c8) = 0, *arena<U>(0x60) = (U)r.range(0, 3), ic_self(0x22c) = ic_p(AU_A), ic_self(0x224) = ic_p(AU_B), ic_self(0x1d4) = ic_p(AU_C), due_model(AU_D);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = (U)r.range(0, 3), *arena<U>(AU_B + k * 12) = (U)r.range(0, 3), swift_ref(r, AU_C + k * 0x1c, 0x14, brief_thing(k), 1, k), swift_ref(r, BRIEF_THINGS + k * 0x200, 0xa8, brief_thing(4 + k % 2), 0, 4 + k);
    for (U k = 4; k < 6; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x84) = ic_p(AU_D);
}
static void calm_ride(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f5638, 1, 0x9c, 0), arena<U>(0x60)[0] = brief_thing(2), arena<U>(0x60)[1] = ic_p(AU_B); }
static void calm_train(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x12f5338) = 1, *arena<U>(0x60) = ic_p(BRIEF_THINGS), apt_byte(r, BRIEF_THINGS + 0x24c, 1); }
static void calm_my_name(Rng &r) { brief_fresh(r), rpv_global(0x12fdc8c) = due_words(r), ic_self(0x68) = wordy_any(); }
static void calm_pool(Rng &r) { brief_fresh(r), rpv_global(0x13cdfe4) = r.next(), apt_args(r); }
static void calm_display(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x1310f90) = 1, *arena<U>(0x60) = brief_thing(0); for (U k = 1; k < 4; k++) arena<U>(0x60)[k] = r.next(); for (U k = 0; k < 4; k++) arena<U>(CALM_MORE)[k] = r.next(); rpq_table(IC_SELF, swift_table(0), {AUV(0x60, 7002224, AuAny, AuW)}); }
static U __stdcall calm_key_is(U key, U how, U layout) { return dev_note(0xf2636c, key), dev_note(0xf2636c, how), dev_note(0xf2636c, layout), dev_next() % 0x100; }
static U __stdcall calm_key_types(U is, U key, const uint8_t *down, U *to, U how, U layout) {
    for (U v : {is, key, how, layout, *to, h6_at((void *)down), (U)down[is]}) dev_note(0xf26368, v);
    return *(uint16_t *)to = (uint16_t)dev_next(), dev_next() % 4 ? 1 : dev_next() % 3 - 1;
}
static void calm_key(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(CALM_OUT), arena<U>(CALM_OUT)[0] = (U)r.range(0, 7), arena<U>(CALM_OUT)[1] = r.range(0, 3) ? r.next() | 0x80 : r.next(), ic_self(4) = ic_p(AU_A), rpv_global(0x10f2ec0) = r.range(0, 7) ? r.next() & 0xffffff : r.next();
    for (U k = 0; k < 8; k++) rpv_global(0x13d2a98 + k * 4) = (U)r.range(0, 0x83);
    rpv_global(0xf2636c) = (U)(uintptr_t)(void *)calm_key_is, rpv_global(0xf26368) = (U)(uintptr_t)(void *)calm_key_types;
}
static void calm_said(Rng &r) { brief_fresh(r), apt_args(r), *arena<U>(0x60) = wordy_any(), arena<U>(CALM_MORE)[0] = r.next(); }
static U __thiscall calm_sound_made(U *self, U a, U b, U c) { return dev_note(0x9ca7c0, a), dev_note(0x9ca7c0, b), dev_note(0x9ca7c0, c), self[0] = *arena<U>(AU_A), (U)(uintptr_t)self; }
static U __thiscall calm_sound_put(U self, U *made) { return h6_note<0x9ca400>(self, (U)(uintptr_t)made), made[0x120 / 4] = wordy_any(), dev_next(); }
static void calm_sound(Rng &r) { brief_fresh(r), ic_self(0x120) = wordy_any(), rpq_table(AU_A, swift_table(0), {AUV(0xc, 7002225, AuAny, AuW)}); }
static void calm_piece(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x130b5c8, 1, 0xa8, 0), *arena<U>(BRIEF_THINGS + 0x84) *= (U)(r.range(0, 3) != 0), ic_self(0x268) = wordy_text(re_one_of(RE_WORDS), true), ic_self(0x138) = wordy_any(), ic_self(0x258) *= (U)r.range(0, 1), *arena<U>(AU_D + 0x70) *= (U)r.range(0, 1);
    for (U k = 0; k < 10; k++) arena<U>(CALM_MORE)[k] = r.next();
    arena<U>(CALM_MORE)[0] = brief_thing(1), arena<U>(CALM_MORE)[1] = ic_p(AU_A), *arena<U>(AU_A + 8) = ic_p(AU_B), *arena<U>(AU_B + 4) = ic_p(AU_C);
    if (r.range(0, 1)) arena<U>(CALM_MORE)[9] &= ~0xffu;
}
static U **__fastcall calm_slashed(U **to, U **from) { return re_note_bytes(0xcaddf0, *from), *to = (U *)(uintptr_t)wordy_text(re_one_of(RE_WORDS), true), to; }
static U __fastcall calm_whole(U **path) { return re_note_bytes(0xcad810, *path), (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static void calm_beside(Rng &r) { brief_fresh(r), ic_self(0) = wordy_text(re_one_of(RE_WORDS), true), arena<U>(CALM_OUT)[1] = wordy_text(re_one_of(RE_WORDS), true); }
static void calm_doors(Rng &r) {
    brief_fresh(r), rpv_global(0x130b5c8) = 1, *arena<U>(0x60) = r.range(0, 7) ? brief_thing(0) : 0, swift_ref(r, BRIEF_THINGS, 0xa8, brief_thing(1), 1, 1), *arena<U>(BRIEF_THINGS + 0x284) = ic_p(AU_A), due_model(AU_A), rpv_global(0x12f4b7c) = wordy_any(), rpv_global(0x12f4b80) = wordy_any(), ic_self(0xc) = ic_p(AU_B), ic_self(0x10) = (U)r.range(0, 5);
}
template <U AT> static U *__thiscall calm_refers(U *ref, U what) { return dev_note(AT, what), feels_joined(ref, nt_handle(what)); }
static void calm_tile(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x13ce3d8, 1, 0x174, 0), rpv_global(0x13cdfe4) = r.next(), arena<U>(0x60)[0] = r.range(0, 5) ? 1u << r.range(0, 3) : (U)r.range(0, 12), arena<U>(0x60)[1] = brief_thing(1), ic_self(0x210) &= r.next(); }
static void calm_shader(Rng &r) { brief_fresh(r), ic_self(0x44) = wordy_any(), ic_self(0x48) = wordy_any(), ic_self(0x54) *= (U)r.range(0, 1); }
static U __thiscall calm_meets(U all, U where, U *found) { return h6_note<0x76e140>(all, where), *found = brief_thing(dev_next() % 3), (dev_next() & ~0xffu) | (dev_next() % 2); }
static void calm_meeting(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130654c) = 0, rpv_global(0x1306194) = r.range(0, 1) ? ic_p(AU_A) : 0, apt_set(AU_A + 0x5c, (uint8_t)r.next()), apt_byte(r, 0x60, 1), ic_self(0x48) = (U)r.range(0, 4), ic_self(0x60) = ic_p(AU_B), ic_self(0x50) = ic_p(0x1c080);
    for (U k = 0; k < 4; k++) rsr_ref(r, AU_B + k * 0x14 + 4, brief_thing(k * 2 % 7), 0, BRIEF_REFS + k * 0x40);
    for (U k = 0; k < 7; k++) apt_byte(r, BRIEF_THINGS + k * 0x200 + 0x404, 1);
    quick_link(0x84, 0), quick_link(0x98, 1), calm_from(IC_SELF + 0x88, 0), calm_from(IC_SELF + 0x9c, 1);
}
static U __thiscall calm_words(U *words, U **text) { return nb_note(0x834180, *text), words[0] = wordy_any(), words[1] = 0, (U)(uintptr_t)words; }
static U __thiscall calm_word(U **words, U **word) { return nb_note(0x834540, words[0]), nb_note(0x834541, *word), --(*word)[0], *word = (U *)(uintptr_t)(dev_next() % 6 ? wordy_any() : wordy_text("enablenoentry")), dev_next() % 4 == 0; }
static void calm_entry(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(CALM_OUT), *arena<U>(CALM_OUT) = wordy_any(), ic_self(0x58) = (U)(r.range(0, 1) ? 1 : r.range(0, 3)); }
static void calm_photos(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13ce570) = 1, rpv_global(0x13ce548) = r.next(), ic_self(0x40) = ic_p(AU_B), ic_self(0x44) = (U)r.range(0, 3), ic_self(0x48) = ic_p(AU_C);
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = wordy_any();
}
static void calm_counted(Rng &r) {
    brief_fresh(r), rpv_global(0x13cdf10) = 1, arena<U>(0x60)[0] = (U)r.range(-1, 3), arena<U>(0x60)[1] = (U)(r.range(0, 5) ? r.range(0, 5) : -1), arena<U>(0x60)[2] = r.range(0, 3) ? r.next() : 0, ic_self(0x30) = ic_p(AU_A), ic_self(0x34) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) swift_ref(r, AU_A + k * 0x2c, 0x24, brief_often(r) ? brief_thing(k) : 0, 1, k), *arena<U>(AU_A + k * 0x2c + 8) = ic_p(AU_B + k * 0x40), *arena<U>(AU_A + k * 0x2c + 0xc) = (U)r.range(0, 5);
}
static void calm_page(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.range(0, 1) ? 7 : r.next(), ic_self(0x130) = ic_p(BRIEF_THINGS), *arena<U>(BRIEF_THINGS + 0x15c) = (U)r.range(-1, 10), rpv_global(0x130ac24) = r.range(0, 1) ? r.next() : 0, rpv_global(0x130ac28) = r.next(), rpv_global(0x1306194) = r.range(0, 1) ? ic_p(BRIEF_THINGS + 0x200) : 0;
    for (U k = 0; k < 10; k++) ic_self(0x134 + k * 4) = ic_p(AU_A + k * 0xa0);
    rpq_table(IC_SELF, swift_table(0), {AUV(0xe4, 7002226, AuAny, AuW)});
}
static void calm_asks(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = brief_thing(0), ic_self(0x60) *= (U)r.range(0, 1), ic_self(0xd0) = ic_p(AU_A), *arena<U>(AU_A + 0x3c) = ic_p(AU_B), ic_self(0xdc) = due_words(r), ic_self(0xf8) = due_words(r), au_floats(r, AU_B + 0x7c, AU_B + 0x8c, 900);
}
static U __thiscall calm_item(U all, U **name) { return dev_note(0xa2c580, all), nb_note(0xa2c580, *name), ic_p(AU_A); }
static void calm_autographs(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1342788) = r.next(), quick_link(0x590, 0), calm_from(IC_SELF + 0x594, (U)r.range(0, 2));
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 1) ? ic_p(AU_B + k * 0x40) : 0;
}
static void calm_measured(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = (U)r.range(0, 3), arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = r.next() & (r.range(0, 1) ? ~0u : ~0xffu);
    for (U k = 0; k < 8; k++) rpv_global(0x10eee50 + k * 4 + (k > 3) * 0x10) = ic_p(AU_A + k * 0x10), *arena<U>(AU_A + k * 0x10 + 8) = due_words(r);
}
static void calm_amounts(Rng &r) { brief_fresh(r), ic_self(0xec) = ic_p(AU_A), rpv_global(0x1305e20) = r.next(), rpq_table(AU_B, swift_table(0), {AUV(0x54, 7002227, AuAny, AuW)}); }
static void calm_fences(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13d05fc) = 0, rpv_global(0x13d0634) = 1, ic_self(0x64) = (U)r.range(0, 3), ic_self(0x68) = (U)r.range(0, 3), ic_self(0x6c) = ic_p(AU_D), ic_self(0x74) = ic_p(AU_B), ic_self(0x78) = (U)r.range(0, 4), rpq_table(AU_A, swift_table(0), {AUV(0, 7002228, AuAny, AuW, AuW)});
    for (U k = 0; k < 9; k++) *arena<U>(AU_D + k * 0x18) = (U)r.range(-1, 3);
    for (U k = 0; k < 4; k++) {
        const U at = AU_B + k * 0xb8;
        swift_ref(r, at, 0x18, brief_often(r) ? brief_thing(k) : 0, 0, k), swift_ref(r, at + 0x5c, 0x14, r.range(0, 1) ? brief_thing(4 + k % 3) : 0, 1, 4 + k), apt_set(at + 0x79, (uint8_t)(r.range(0, 1) * r.range(1, 9)));
    }
    for (U k = 4; k < 7; k++) rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002228, AuAny, AuW, AuW)});
}
static U __thiscall calm_ref_made(U room, const char *name, U files, U one) { return h6_note<0x403f30>(room, files, one), ra_letters(0x403f30, name), room; }
static void calm_water(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.next(), rpv_global(0x13d0e04) = r.next(); }
static void calm_squares(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce3bc) = 1, ic_self(0x4c) = (U)r.range(-1, 1), ic_self(0x50) = (U)r.range(-1, 1), ic_self(0x54) = ic_self(0x4c) + (U)r.range(0, 2), ic_self(0x58) = ic_self(0x50) + (U)r.range(0, 2), ic_self(0x5c) = ic_p(AU_A);
    for (U k = 0; k < 9; k++) swift_ref(r, AU_A + k * 0x58, 0x14, brief_often(r) ? brief_thing(k % 5) : 0, 1, k);
    for (U k = 0; k < 5; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x120) *= (U)(r.range(0, 4) == 0), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x138) = r.range(0, 1) ? 3 : (U)r.range(-4, 9);
    arena<U>(0x60)[0] = (U)r.range(-2, 1), arena<U>(0x60)[1] = (U)r.range(-2, 1), arena<U>(0x60)[2] = arena<U>(0x60)[0] + (U)r.range(-1, 3), arena<U>(0x60)[3] = arena<U>(0x60)[1] + (U)r.range(-1, 3);
}
static const U CALM_COUNTED[] = {0x1313890, 0x1312788, 0x13119c8, 0x13131c0};
static void calm_frame(Rng &r) {
    brief_fresh(r), rpv_global(0x12f0058) = r.next(), rpv_global(0x13d0db8) = ic_p(AU_B), rpv_global(0x1103b6c) = r.next(), rpv_global(0x13ce668) = r.next(), ic_self(0x54) = ic_p(AU_A);
    for (U which : CALM_COUNTED) {
        for (U k = 0; k < 6; k++) rpv_global(which + 8 + k * 4) = r.next();
        rpv_global(which + 0x328) = (U)r.range(0, 2), rpv_global(which + 0x350) = r.next(), rpv_global(which + 0x354) = r.next();
    }
    rpq_table(AU_A, swift_table(0), {AUV(0x10, 7002229, AuAny, AuW, AuW, AuW), AUV(0x18, 7002230, AuAny, AuW)}), rpq_table(AU_B, swift_table(1), {AUV(0xa4, 7002231, AuAny, AuW, AuW, AuW)});
}
static void calm_left(Rng &r) {
    brief_fresh(r), rpv_global(0x12f4f30) = 1, glad_list(IC_SELF + 0x540, AU_A, (U)r.range(0, 4), AU_C, 0x20), *arena<U>(0x60) = r.range(0, 7) ? brief_thing((U)r.range(0, 3)) : 0, ic_self(0x190) = (U)r.range(0xe, 0x17);
    for (U k = 0; k < 4; k++) rsr_ref(r, AU_C + k * 0x20 + 0x18, brief_often(r) ? brief_thing(k) : 0, 1, BRIEF_REFS + k * 0x40);
    if (r.range(0, 5) == 0) *arena<U>(AU_A + (U)r.range(0, 3) * 0x10 + 8) = 0;
}
static U __thiscall calm_compares(uint8_t *how, U **one, U other) { return dev_note(0xcd5370, *how), nb_note(0xcd5370, *one), dev_note(0xcd5370, other), dev_next() % 8; }
static void calm_flag(Rng &r) { brief_fresh(r), *arena<U>(CALM_OUT) = wordy_any(); }
static void calm_replaced(Rng &r) { brief_fresh(r), *arena<U>(0x60) = (U)r.range(0, 5); for (U k = 0; k < 3; k++) arena<U>(CALM_OUT)[k] = wordy_any(); if (r.range(0, 7) == 0) arena<U>(CALM_OUT)[0] = wordy_text(""); }
static void calm_bones(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = (U)r.range(0, 6), arena<U>(0x60)[1] = ic_p(AU_A), arena<U>(0x60)[2] = r.next(), arena<U>(0x60)[3] = (U)r.range(0, 3), due_model(AU_A), ic_self(0x40) = ic_p(AU_B), ic_self(0x44) = (U)r.range(0, 5), ic_self(0x4c) = (U)r.range(0, 6);
}
static void calm_person(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x130694c, 1, 0x330, 0), *arena<U>(0x60) = r.next(), ic_self(0xb8) = (U)(r.range(0, 2) ? r.range(0, 0x14a) : r.range(0x13d, 0x146)), *arena<float>(IC_SELF + 0xbc) = r.range(0, 1) ? r.real(0, 3) : r.real(0, 60), ic_self(0x190) = (U)(r.range(0, 1) ? 8 : r.next()), ic_self(0xec) *= (U)(r.range(0, 3) != 0), apt_byte(r, IC_SELF + 0xc7, 1);
    if (r.range(0, 1)) ic_self(0x3ec) &= 0x1ffffff;
    rpq_table(IC_SELF, swift_table(0), {AUV(0xdc, 7002232, AuAny, AuW)});
}
static U *__fastcall calm_loads(U *ref, U **name) { return nb_note(0x803d30, *name), feels_joined(ref, ic_p(0x1c000)), ref; }
static U __thiscall calm_pool_put(U self, U pool, U *path) { return h6_note<0xa85540>(self, pool), nb_note(0xa85540, path), --path[0], dev_next(); }
static void calm_pool_chosen(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13cdf64) = 0, rpv_global(0x13cdf50) = 1, rpv_global(0x12f5544) = 2, *arena<U>(0x1c00c) = r.range(0, 6) ? ic_p(AU_A) : 0, mild_part(AU_A, 0, 1, r.range(0, 5) != 0, false, 0), swift_ref(r, AU_A + 0x30, 0x74, brief_often(r) ? brief_thing(5) : 0, 1, 5);
    *arena<U>(AU_A + 0x30 + 0x7c) = ic_p(AU_B), *arena<U>(AU_A + 0x30 + 0x80) = (U)r.range(-1, 4), due_list(r, AU_B, 2, 4, 0), rpq_table(IC_SELF, swift_table(2), {AUV(0, 7002233, AuAny, AuW, AuW)});
}
static void calm_car(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x12f50d4) = 1, ic_self(0xc0) = ic_p(AU_A), ic_self(0xc4) = (U)r.range(-1, 4), due_list(r, AU_A, 1, 4, 0); }
static void calm_about(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13063f0) = 1, steady_family(AU_A, 1, r.range(0, 1) != 0), *arena<U>(0x60) = r.range(0, 7) ? ic_p(AU_A) : 0, quick_link(4, 0), quick_link(0x18, 1), calm_from(IC_SELF + 8, 0), calm_from(IC_SELF + 0x1c, 1);
}
static void calm_stall(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f55bc) = 1, *arena<U>(BRIEF_THINGS + 0x380) = wordy_any(), ic_self(0x11c) = r.range(0, 4) ? wordy_any() : *arena<U>(BRIEF_THINGS + 0x380), arena<U>(0x60)[0] = ic_p(BRIEF_THINGS), arena<U>(0x60)[1] = ic_p(AU_D), arena<U>(0x60)[2] = r.range(0, 2) ? ic_p(AU_C) : 0, arena<U>(0x60)[3] = r.next(), arena<U>(CALM_MORE)[0] = r.next(), arena<U>(CALM_MORE)[1] = r.next();
    apt_byte(r, BRIEF_THINGS + 0x24c, 1), *arena<U>(BRIEF_THINGS + 0x66c) *= (U)r.range(0, 1), rpq_table(BRIEF_THINGS + 0x40, swift_table(0), {{0x1c, (void *)rpg_placed}}), rpq_table(AU_D + 0x40, swift_table(1), {AUV(0x6c, 7002234, AuAny, AuW, AuW)});
}
static void calm_moved(Rng &r) { brief_fresh(r), rpv_global(0x13ce3d8) = 1, ic_self(0x24) = ic_p(AU_A), ic_self(0x28) = (U)r.range(-1, 4), due_list(r, AU_A, 1, 4, 0), apt_args(r), glad_list(0x90, AU_B, (U)r.range(0, 4), AU_C, 0x50), rpv_global(0x10f253c) = *arena<U>(0x90); }
static void calm_colours(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce47c) = 1, rpv_global(0x13ce468) = 2, rpv_global(0x13049ec) = ic_p(AU_D), ic_self(0xe0) = ic_p(AU_B), au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 900), *arena<U>(AU_B + 0x40) = ic_p(AU_A), *arena<float>(AU_B + 0x48) = r.real(1, 90), *arena<U>(AU_B + 0x4c) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<float>(AU_A + k * 0x20) = r.real(0, 90), swift_ref(r, AU_A + k * 0x20, 0x18, brief_thing(k), 1, k), steady_family(BRIEF_THINGS + k * 0x200, 2, true);
}
static void calm_lists(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f4b54, 1, 0x48, 0, true), ic_self(0x250) = (U)r.range(-1, 1), *arena<U>(BRIEF_THINGS + 0x380) = (U)r.range(-1, 2), *arena<U>(BRIEF_THINGS + 0x388) = (U)(*arena<int32_t>(BRIEF_THINGS + 0x380) > 0 ? r.range(-1, 2) : r.range(1, 3)), rpv_global(0x10ee2f0) = r.next(), rpv_global(0x10ee2f4) = r.next();
    rpq_table(IC_SELF, swift_table(0), {AUV(0x14, 7002235, AuAny, AuW)});
}
static void calm_walks(Rng &r) {
    brief_fresh(r), rpv_global(0x130b5c8) = 0, ic_self(0xb4) = (U)r.range(0, 6), au_floats(r, BRIEF_THINGS + 0x400 + 0x120, BRIEF_THINGS + 0x400 + 0x12c, 900), rpq_table(IC_SELF, swift_table(0), {AUV(0x58, 7002236, AuAny, AuW)});
    for (U k = 0; k < 2; k++) *arena<U>(0x80 + k * 4) = r.range(0, 5) ? brief_thing(k) : 0, swift_ref(r, BRIEF_THINGS + k * 0x200, 0xa8, brief_thing(2), 0, k);
}
static void calm_items(Rng &r) { brief_fresh(r), rpv_global(0x134288c) = 1, glad_list(IC_SELF + 0x208, AU_A, (U)r.range(0, 4), AU_B, 0x20); for (U k = 0; k < 4; k++) swift_ref(r, AU_B + k * 0x20, 0x14, brief_often(r) ? brief_thing(k) : 0, 1, k); }
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_two = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; };
        const auto given_three = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; };
        const auto given_four = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; };
        const auto given_six = [](void *fn) { const U *a = arena<U>(0x60), *b = arena<U>(CALM_MORE); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], b[0], b[1]), 0u; };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); };
        const auto answers_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto writes = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(CALM_OUT)); };
        const auto writes_of = [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(CALM_OUT), *arena<U>(0x60)); };
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, wide = {0xbcfef0, (void *)h9d_wide}, put = {0xcd23a0, (void *)due_put}, put_with = {0xcd25c0, (void *)glad_replaced}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                                      ref = {0x4040f0, (void *)keen_ref_called}, handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW), no_handle = {0x805750, (void *)ra_no_handle}, number = {0xcd23d0, (void *)&rh_wrote<0xcd23d0, U>}, print = {0xddcdb5, (void *)rf_print}, after_letters = {0x442120, (void *)calm_after_letters},
                                      hidden = AU(6b0990, AuAny, AuW), shown = AU(6afc20, AuAny, AuW), roomier = {0x417c20, (void *)calm_roomier}, stream_gone = AU(bd99e0, AuAny, AuX), taken = AU(bd14e0, AuAny, AuW, AuW), pool = AU(aa0250, AuMaybe<AU_A>, AuW, AuW), chance = {0x475180, (void *)rpu_chance}, named = {0xa89bf0, (void *)&calm_text_of<0xa89bf0>},
                                      other_says = AU(6d6ca0, AuAny, AuW, AuW, AuW), shader = {0xbdf160, (void *)&h6_lookup<0xbdf160>};
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        std::vector<U> counted = {0x12f0058, 0x13d0db8, 0x1103b6c, 0x13ce668}, lists, keys = {0x10f2ec0, 0xf2636c, 0xf26368}, units;
        for (U which : CALM_COUNTED) {
            for (U k = 0; k < 6; k++) counted.push_back(which + 8 + k * 4);
            for (U k : {0x328, 0x330, 0x334, 0x350, 0x354}) counted.push_back(which + k);
        }
        for (U k = 0; k < 5; k++) lists.push_back(0x10efc20 + k * 4);
        for (U k = 0; k < 8; k++) keys.push_back(0x13d2a98 + k * 4), units.push_back(0x10eee50 + k * 4 + (k > 3) * 0x10);
        au_tests({
            {0x69b690, calm_window, nothing, wordy_texts(with(joins, {{0xbb259c, (void *)&calm_told_windows<0xbb259c>}})), {0x10edbb0}, 500},
            {0xb8a850, calm_group, given, {AU(b851b0, AuMaybe<AU_A>, AuW), AUC_KEPT(0xb872f0), AU(741a30, AuAny, AuW, AuW), AU(73ba10, AuAny, AuW)}, {0x13064a0}, 1000},
            {0x5a90e0, calm_rated, answers, {AU(4bf190, AuAny, AuW), AU(59c8a0, AuUpTo<40>, AuW)}, {0x12f54e0}, 4000},
            {0x789ca0, calm_numbered, nothing, wordy_texts(with(joins, {number})), {}, 500},
            {0x7a6790, calm_plays, given, {AUC(4751e0, AuUpTo<0x8000>)}, lists, 6000},
            {0x42b850, calm_time, writes, wordy_texts({{0x442c60, (void *)&rh_wrote<0x442c60, U>}, put}), {}, 500},
            {0x6e7190, calm_current, writes_of, wordy_texts({ref, ref_gone, after_letters, number, put, other_says}), {}, 1000},
            {0x6e28c0, calm_current, writes_of, wordy_texts({ref, ref_gone, after_letters, print, put, other_says}), {}, 2000},
            {0x7fc8e0, calm_file, says, wordy_texts({{0xbd0810, (void *)due_part}, AU(bdbd90, AuAny, AuW), stream_gone, AU(bdbe60, AuFirst, AuW, AuW), AU(bd9d20, AuAny, AuW, AuW), AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), AU(bd9ad0, AuFirst, AuW), {0x495bf0, (void *)&calm_second<0x495bf0>}, narrow, {0x7fcaa0, (void *)&calm_found<0x7fcaa0>}, {0xbd1420, (void *)calm_ref_is}, ref_gone}), {0x1342788}, 500},
            {0x70f680, calm_keys, given_two, {{0x4f06b0, (void *)&calm_second<0x4f06b0>}, {0x4f07f0, (void *)&calm_second<0x4f07f0>}, {0x4f0930, (void *)&calm_second<0x4f0930>}, {0x67b4b0, (void *)&calm_ref_told<0x67b4b0>}, {0xbd1420, (void *)calm_ref_is}, ref_gone, AU(67a7a0, AuAny, AuW, AuW)}, {}, 2000},
            {0x82af50, calm_placed, given, {let_go, no_handle, handle}, {0x1103b60}, 1000},
            {0x925540, calm_water_told, given_two, {AUC(624440, AuAt<AU_C>), AU(925bc0, AuAny, AuW, AuW, AuX), AU(929420, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), let_go, no_handle, AU(9260b0, AuAny, AuW), AU(9251d0, AuAny, AuW), AU(928770, AuAny, AuW)}, {0x133a158}, 3000},
            {0xa2c660, calm_name_plain, writes_of, wordy_texts({put_with}), {}, 300},
            {0x70b750, calm_more_keys, given, {AUC(440fd0, AuAny), AU(43ffb0, AuYes, AuW, AuW), hidden, shown, AU(701f50, AuAny, AuW, AuW)}, {0x12f56d4}, 1000},
            {0x68be70, calm_saved, given, wordy_texts({{0x803040, (void *)mild_described}, {0x41bea0, (void *)&keen_told<0x41bea0>}, {0x63f310, (void *)&due_name<0x63f310>}, {0x63eed0, (void *)&due_name<0x63eed0>}, AU(63e310, AuAny, AuW, AuW), AU(68b6a0, AuAny, AuW, AuW, AuW), AU(6857f0, AuUpTo<2>, AuW, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), hidden, shown, {0x4d7e70, (void *)&calm_letters<0x4d7e70>}}), {0x12f7ecc, 0x1103ba0}, 2000},
            {0xb97250, calm_animal, given, wordy_texts({{0xb97150, (void *)calm_colour}, AU(6a0040, AuAny, AuW, AuW), number, {0x615d70, (void *)&keen_told<0x615d70>}, AU(ba9350, AuSign, AuW), {0x616260, (void *)&calm_letters<0x616260>}}), {}, 1000},
            {0x7cafc0, calm_hands, given, {AU(7855e0, AuAny, AuW)}, {0x130694c}, 6000},
            {0x92f510, calm_sleepers, given_six, {AU(92e8b0, AuAny, AuW, AuW), AU(bc4200, AuYes, AuW), AU(5d4fd0, AuAt<BRIEF_THINGS + 0x800>, AuW)}, {0x12f5608}, 6000},
            {0xbae9d0, calm_seat, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(CALM_MORE), *arena<U>(0x60)), 0u; }, {}, {0x130bbec, 0x130b5c8}, 1000},
            {0x59e330, calm_ride, given_two, {AUC_KEPT(0x4b52d0), AU(59b030, AuMaybe<AU_C>, AuW), {0x5d4970, (void *)&apt_line<0x5d4970>}, AU(59dc60, AuAny, AuW, AuW), AU(5e2550, AuAny, AuW, AuW, AuW)}, {0x12f5638}, 1000},
            {0x533e20, calm_train, given, {alloc, AU(4c1cd0, AuAny, AuW, AuW), AU(501c80, AuAny, AuW, AuW, AuW, AuW, AuW), AU(55b870, AuFirst, AuW, AuW, AuW, AuW), AUC_KEPT(0x530fe0), AU(532f70, AuAny, AuW), AU(55bc70, AuAny, AuW, AuW, AuW)}, {0x12f5338}, 500},
            {0xa89f30, calm_my_name, nothing, wordy_texts({put}), {0x12fdc8c}, 300},
            {0xab1450, calm_pool, writes_of, wordy_texts(with(joins, {pool, {0xa8b8b0, (void *)&due_name<0xa8b8b0>}, named})), {0x13cdfe4}, 500},
            {0x84afe0, calm_display, [](void *fn) { const U *a = arena<U>(0x60), *b = arena<U>(CALM_MORE); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], b[0], b[1], b[2]), 0u; }, {AUC_KEPT(0x532a80), AU(87eec0, AuAt<AU_C>, AuW)}, {0x1310f90}, 300},
            {0xc002a0, calm_key, given, {AU(c00280, AuAny, AuW, AuW)}, keys, 9000},
            {0x746590, calm_said, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], *arena<U>(CALM_MORE)); }, wordy_texts({narrow, {0x410c90, (void *)&keen_ref<0x410c90>}, ref_gone, {0xcd27d0, (void *)brief_plain}}), {}, 500},
            {0x9cb730, calm_sound, answers, wordy_texts({{0x9ca7c0, (void *)calm_sound_made}, {0x9ca400, (void *)calm_sound_put}, AU(9c6f70, AuAny, AuW, AuW), narrow, AUC(477680, AuAny), {0x8fc950, (void *)&calm_second<0x8fc950>}, {0x9868d0, (void *)&calm_found<0x9868d0>}, stream_gone, ref_gone}), {}, 300},
            {0x5cdb00, calm_piece, [](void *fn) { const U *a = arena<U>(CALM_MORE); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]), 0u; }, wordy_texts({AUC_KEPT(0x560f00), taken, AU(84bb20, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), wide, AU(84b880, AuAny, AuW, AuW), known, AU(5bffe0, AuAny, AuW), AU(5d4870, AuAny, AuW), AU(59acc0, AuAt<AU_D>, AuW), AU(5cbe70, AuAny, AuW, AuW), AU(bc9280, AuAny, AuW), AU(84ba40, AuAny, AuW, AuW), AU(865580, AuAny, AuW, AuW, AuW)}), {0x130b5c8}, 1000},
            {0xcadf80, calm_beside, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(CALM_OUT), arena<void>(CALM_OUT + 4)); }, wordy_texts({{0xcaddf0, (void *)calm_slashed}, {0xcad810, (void *)calm_whole}, {0xbcf540, (void *)mild_dot}, {0xbd0e90, (void *)ruu_part}, {0x7fbff0, (void *)mild_inside}}), {}, 1000},
            {0x4b5060, calm_doors, says_of, wordy_texts(with(joins, {number, roomier})), {0x130b5c8, 0x12f4b7c, 0x12f4b80}, 1000},
            {0xab5b70, calm_tile, given_two, {{0xa7caf0, (void *)&calm_refers<0xa7caf0>}, AU(a7b900, AuAny, AuW, AuW), unlinked, AU(abc2b0, AuAny, AuW, AuW, AuW, AuW, AuW), pool, AU(a8b690, AuAny, AuW, AuW)}, {0x13ce3d8, 0x13cdfe4}, 2000},
            {0xb930b0, calm_shader, says, wordy_texts({narrow, AUC(496040, AuAny), {0x496610, (void *)apt_opened}, {0xb92910, (void *)&calm_found<0xb92910>}, taken, ref_gone, stream_gone}), {}, 300},
            {0x778580, calm_meeting, says_of, {AUC(708520, AuAt<AU_A>), chance, let_go, no_handle, handle, AUC(757f50, AuAny), {0x76e140, (void *)calm_meets}}, {0x130654c, 0x1306194}, 4000},
            {0x88c780, calm_entry, given, wordy_texts({{0x834180, (void *)calm_words}, {0x834540, (void *)calm_word}, {0xbce970, (void *)due_compared}}), {}, 1000},
            {0xae6460, calm_photos, answers, wordy_texts({AU(ae4fe0, AuAny, AuW, AuW), AU(460f20, AuAny, AuW, AuW), {0xae5400, (void *)&keen_told<0xae5400>}, AUC_KEPT(0xae1620)}), {0x13ce570, 0x13ce548}, 300},
            {0xaa1c40, calm_counted, given_three, {AU(aa17a0, AuAny, AuW, AuW), AU(a8bb10, AuAny, AuW, AuW), roomier}, {0x13cdf10}, 4000},
            {0x65ffe0, calm_page, given, {AU(80a7f0, AuAny, AuW), AUC(708520, AuAt<BRIEF_THINGS + 0x200>), AU(65f830, AuAny, AuW, AuW)}, {0x130ac24, 0x130ac28, 0x1306194}, 3000},
            {0xa7cea0, calm_asks, given, wordy_texts({AU(6a65b0, AuAny, AuW), hidden, AUC_KEPT(0xa7b900), AU(6afd40, AuAny, AuW, AuIn<4>), AU(6b1670, AuAny, AuW), AU(a7c440, AuMaybe<AU_C>, AuW), {0x4c0850, (void *)&calm_text_of<0x4c0850>}, put_with, named, put, {0x6a6ac0, (void *)calm_boxed}}), {}, 1000},
            {0x7f8f90, calm_autographs, answers, wordy_texts(with({alloc}, {AU(a29230, AuFirst, AuW, AuW, AuW, AuW), {0xa2c580, (void *)calm_item}, AU(a297d0, AuAny, AuW, AuW, AuW), let_go, handle})), {0x1342788}, 1000},
            {0x444890, calm_measured, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, U, U, U))fn)(arena<void>(CALM_OUT), a[0], a[1], a[2]); }, wordy_texts(with(joins, {AUC(4533c0, AuUpTo<2>), {0x442af0, (void *)&rh_wrote<0x442af0, U>}})), units, 1000},
            {0x6cd750, calm_amounts, writes, wordy_texts({{0x6c5e50, (void *)&due_name<0x6c5e50>}, AU(6c8180, AuMaybe<AU_B>, AuW, AuW, AuW), print, number, put}), {0x1305e20}, 300},
            {0xba4550, calm_fences, nothing, {AU(ba3f20, AuUpTo<4>, AuW, AuW), AU(ba1e90, AuAny, AuW, AuW, AuW, AuW), AU(baa2e0, AuMaybe<AU_A>, AuW), handle, let_go, {0xb9bfa0, (void *)&auc_assigned<0xb9bfa0>}, AUC(baf5f0, AuAny), AUC(b8c0f0, AuAny), AUC(73d9d0, AuAny)}, {0x13d05fc, 0x13d0634}, 3000},
            {0x911d30, calm_water, answers_of, wordy_texts(with({alloc}, {{0x403f30, (void *)calm_ref_made}, shader, AU(be6a60, AuFirst, AuW, AuW), AU(910270, AuAny, AuW), AU(910490, AuAny, AuW), AU(910ff0, AuAny, AuW)})), {0x13d0e04}, 500},
            {0xabdbb0, calm_squares, given_four, {AUC(436770, AuAt<AU_D>), AU(9051d0, AuAny, AuW, AuW, AuW, AuW), {0xabd360, (void *)&mild_thing<0xabd360, 0, U, U>}, AU(aae2b0, AuAny, AuW), AU(905dc0, AuAny, AuW, AuW, AuW, AuW, AuB, AuB, AuB, AuB, AuW, AuW)}, {0x13ce3bc}, 3000},
            {0x8d3140, calm_frame, nothing, {AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x4363d0, (void *)&rpw_ticks}, AUC(425920, AuAny), AU(9fcbf0, AuAny, AuW), AU(8f7c00, AuAny, AuW), AU(9fcaf0, AuAny, AuW), AU(8bc480, AuYes, AuW), AU(afdfa0, AuAny, AuW, AuW), AUC(40a010, AuAny), AU(71f4c0, AuAny, AuW), AU(afdc60, AuAny, AuW), AU(417160, AuAny, AuW)}, counted, 1000},
            {0x7a0b50, calm_left, given, {{0xbce000, (void *)&h6cv<0xbce000, U>}, AU(79fa30, AuAny, AuW), AU(7a0000, AuAny, AuW), AU(7a0480, AuAny, AuW)}, {0x12f4f30}, 4000},
            {0xbb5470, calm_flag, [](void *fn) { return ((U(__fastcall *)(void *))fn)(arena<void>(CALM_OUT)); }, wordy_texts(with(joins, {AU(bb5310, AuAny, AuW), {0xcd5370, (void *)calm_compares}})), {}, 1000},
            {0xcd21e0, calm_replaced, [](void *fn) { return ((U(__fastcall *)(U, void *, void *, void *))fn)(*arena<U>(0x60), arena<void>(CALM_OUT), arena<void>(CALM_OUT + 4), arena<void>(CALM_OUT + 8)); }, wordy_texts(with(joins, {{0xbcee60, (void *)keen_found}, {0xbd0810, (void *)due_part}})), {}, 1000},
            {0xb8e240, calm_bones, answers_four, wordy_texts(with(joins, {number, roomier, AU(b8cc30, AuAny, AuW, AuW)})), {}, 1000},
            {0x7d63e0, calm_person, given, {AU(7cf350, AuAny, AuW), AU(783da0, AuAny, AuW, AuW)}, {0x130694c}, 6000},
            {0xa83890, calm_pool_chosen, nothing, wordy_texts(with({alloc}, {{0xa820e0, (void *)&due_name<0xa820e0>}, {0x803d30, (void *)calm_loads}, unlinked, AU(a8d8b0, AuAny, AuW), AU(a8c210, AuAny, AuW, AuW), AU(a857e0, AuFirst, AuW, AuW, AuW), {0xa82180, (void *)&due_name<0xa82180>}, {0xa85540, (void *)calm_pool_put}})), {0x13cdf64, 0x13cdf50, 0x12f5544}, 2000},
            {0x569f10, calm_car, nothing, {AUC_KEPT(0x4e6410), AU(517500, AuAny, AuW)}, {0x12f50d4}, 500},
            {0x725f30, calm_about, given, {let_go, handle}, {0x13063f0}, 1000},
            {0x5b8c40, calm_stall, given_six, wordy_texts(with({alloc}, {AUC_KEPT(0x4b52d0), {0x5b7ad0, (void *)&auc_assigned<0x5b7ad0>}, {0x5b7b50, (void *)&auc_assigned<0x5b7b50>}, {0x843900, (void *)rpg_place}, AU(a01550, AuAny, AuW), AU(5bbfd0, AuAny, AuW, AuW), AU(5bc310, AuAny, AuW), AU(5ba2d0, AuFirst, AuW, AuW, AuW, AuW), AU(5b9c60, AuAny, AuW, AuW, AuW), known})), {0x12f55bc}, 1000},
            {0xa9f570, calm_moved, given_two, {AU(abe060, AuAny, AuW, AuW, AuW)}, {0x13ce3d8, 0x10f253c}, 1000},
            {0xac8a30, calm_colours, nothing, {AU(ac86e0, AuAny, AuW), AUC(402f70, AuAny), AU(6950b0, AuAny, AuW, AuIn<4>, AuW, AuIn<4>, AuW, AuIn<4>), AU(6957f0, AuAny, AuW, AuIn<4>, AuW, AuIn<1>, AuW)}, {0x13ce47c, 0x13ce468, 0x13049ec}, 2000},
            {0x4df040, calm_lists, nothing, {AU(503860, AuAny, AuW)}, {0x12f4b54, 0x10ee2f0, 0x10ee2f4}, 1000},
            {0x58d200, calm_walks, answers, {AU(58f560, AuAny, AuW, AuW, AuW), AU(552780, AuAny, AuW, AuW), {0x5316a0, (void *)&mild_same<0x5316a0, 0x80>}, {0x531730, (void *)&mild_same<0x531730, 0x84>}, AU(58f7e0, AuAny, AuW, AuIn<3>, AuW), AU(58d100, AuAny, AuW, AuW)}, {0x130b5c8}, 2000},
            {0x593280, calm_items, nothing, wordy_texts({{0x591190, (void *)&mild_given<0x591190>}}), {0x134288c}, 500},
        });
    }
#endif
