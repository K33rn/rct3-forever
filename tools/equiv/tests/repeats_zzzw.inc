// And sixty-five more functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzw.cpp).
#if EQUIV_PART == 1
// what is given back whole, or as bytes
static U *__fastcall glad_no_bytes(U which) { return dev_note(0xbd0520, which & 0xff), re_text("", true); }
template <U AT> static U __thiscall glad_ref_told(U self, const U *ref, U how) { return h6_note<AT>(self, ref[0], how), dev_next(); }
template <U AT> static U __thiscall glad_ref_given(U self, const U *ref) { return h6_note<AT>(self, ref[0]), dev_next(); }
static U __thiscall glad_there(const U *ref, U how) { return h6_note<0xbd1420>(0, ref[0], how), dev_next() % 2; }
static void __fastcall glad_wrong(U **message, U **title) { nb_note(0x468450, *message), nb_note(0x468451, *title); }
static int __cdecl glad_print(char *to, const char *form, U a, U b) {
    ra_letters(0xddcdb5, form), dev_note(0xddcdb5, b);
    if (form[1] == 's') ra_letters(0xddcdb5, (const char *)(uintptr_t)a);
    else dev_note(0xddcdb5, a);
    return to[0] = 'n', to[1] = (char)('0' + b % 10), to[2] = 0, 2;
}
static U glad_letters(Rng &r, U at) { return due_letters(at, re_one_of(RE_WORDS)), r.range(0, 3) ? ic_p(at) : 0; }
static void glad_pages(Rng &r, std::vector<U> pages) {   // (each may be there)
    U k = 0;
    for (U page : pages) ic_self(page) = r.range(0, 2) ? ic_p(AU_A + k * 0x10) : 0, rpq_table(AU_A + k++ * 0x10, swift_table(0), {AUV(0, 7002150, AuAny, AuW, AuW)});
}
static void glad_list(U head, U at, U many, U values, U apart) {   // `many` of them and the end, from what is at `head` on
    for (U k = 0; k <= many; k++) *arena<U>(at + k * 0x10) = k < many ? ic_p(at + k * 0x10 + 0x10) : 0, *arena<U>(at + k * 0x10 + 4) = k ? ic_p(at + k * 0x10 - 0x10) : ic_p(head), *arena<U>(at + k * 0x10 + 8) = ic_p(values + k * apart);
    *arena<U>(head) = ic_p(at);
}

static U **__fastcall glad_replaced(U **to, U **from, U **mark, U **what) { return nb_note(0xcd25c0, *from), nb_note(0xcd25c1, *mark), nb_note(0xcd25c2, *what), *to = (U *)(uintptr_t)wordy_any(), to; }
static void glad_thought(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f0020) = 0, brief_ref(r, IC_SELF + 0xac, brief_often(r) ? brief_thing(0) : 0, 0, 0), *arena<U>(BRIEF_REFS + 0x20) = ic_p(0x1c100), ic_self(0x74) = ic_p(0x1c040), ic_self(0xbc) = (U)r.range(-2, 5);
    rpq_table(BRIEF_THINGS, swift_table(0), {{0, (void *)&due_name<0x7002151>}});
}
static U __thiscall glad_label_says(U self, U what, U **text) { return h6_note<0x7002152>(self, what), nb_note(0x7002152, *text), dev_next() % 2; }
static void glad_label(Rng &r) { brief_fresh(r), ic_self(0x144) = r.range(0, 3) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(0), {{0x4c, (void *)glad_label_says}}); }
static U **__fastcall glad_path(U **to, U **from) { return re_note_bytes(0xc3c260, *from), *to = re_text(re_one_of(RE_WORDS), true), to; }
static U **__thiscall glad_bytes_with(U **text, U **to, const char *more) { return re_note_bytes(0x403e10, *text), ra_letters(0x403e10, more), *to = re_text(re_one_of(RE_WORDS), true), to; }
static void __thiscall glad_opened(U *file, U **path, U how) { re_note_bytes(0xbe5fd0, *path), dev_note(0xbe5fd0, how), file[0] = dev_next(); }
static U __thiscall glad_is_open(const U *file) { return dev_note(0xbe40d0, file[0]), dev_next(); }
static void glad_library(Rng &r) { brief_fresh(r), rpv_global(0x13d0df0) = (U)r.range(0, 1) * 0x100, *arena<U>(0x70) = wordy_text(re_one_of(RE_WORDS), true); }
static void glad_named(Rng &r) { brief_fresh(r), *arena<U>(0x60) = wordy_any(), *arena<U>(0x64) = r.next(); }
static U __stdcall glad_passed(U from, U where, U speed, U to) { return h6_note<0x59a1e0>(0, from, where, speed, to), dev_next() % 2; }
static void glad_stands(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f5544, 1, 0x58, 0, true), ic_self(0x27c) = (U)r.range(0, 3), *arena<U>(AU_A + 0x13c) = ic_p(AU_C), *arena<U>(0x60) = ic_p(AU_D), *arena<U>(AU_B + 0x60) = (U)(r.range(0, 1) ? 0x32 : r.range(0x30, 0x34));
    au_floats(r, AU_C, AU_C + 0x80, 90), *arena<float>(IC_SELF + 0x68) = r.real(-90, 90), *arena<float>(IC_SELF + 0x70) = (float)r.range(-3, 3) / 2;
    rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002153, AuAny, AuW, AuW)}), rpq_table(AU_B, swift_table(1), {AUV(0x34, 7002154, AuAny, AuW, AuW)});
}
static void glad_meets(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f5638, 1, 0xec, 0, true), ic_self(0x60) = r.range(0, 5) ? 0xd : r.next(), *arena<U>(BRIEF_THINGS + 0x14c) = ic_p(AU_A), *arena<U>(BRIEF_THINGS + 0x150) = (U)r.range(-1, 4), *arena<U>(0x60) = ic_p(AU_D);
    *arena<float>(IC_SELF + 0x68) = r.real(-90, 90), *arena<float>(IC_SELF + 0x6c) = r.real(-9, 9), *arena<float>(IC_SELF + 0x70) = (float)r.range(-1, 1), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002153, AuAny, AuW, AuW)});
}
static void glad_water(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce3d8) = 1, ic_self(0x24) = ic_p(AU_A), ic_self(0x28) = (U)r.range(0, 4), due_list(r, AU_A, 1, 4, 0), *arena<U>(AU_C + 0x54) = ic_p(AU_D);
    for (U k = 0; k < 4; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x60) = (U)r.range(0, 1) * r.next();
}
static U __thiscall glad_effects(U self, U a, U b, U c) { return h6_note<0x92f800>(self, a, b, c), rpv_global(0x133a1d8) = self; }
static void __thiscall glad_effect_for(U all, const U *ref) { h6_note<0x936d70>(all, ref[0], ref[4] == (U)(uintptr_t)ref), dev_note(0x936d70, h6_at((void *)(uintptr_t)ref[1])); }
static void glad_circuit(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f5638, 0, 0x80, 1), due_of(r, IC_SELF, 0x12f5544, 1, 0x64, 0, true), *arena<U>(BRIEF_THINGS + 0x6f4) = ic_p(AU_D), *arena<U>(AU_D) = (U)r.range(-1, 3), *arena<U>(AU_D + 0x130) = (U)r.range(-1, 3);
    rpv_global(0x133a1d8) = r.range(0, 1) ? ic_p(AU_C) : 0, apt_set(AU_B + 0x48, (uint8_t)(r.range(0, 2) == 0));
}
static U __cdecl glad_device() { return dev_note(0xc04430, 1), *arena<U>(0x80); }
static U __stdcall glad_identity(U self, U card, U flags, U *to) { return h6_note<0x7002155>(self, card, flags), to[0] = dev_next(); }
static void __thiscall glad_fixes(U *self, const char *file, U many, const char **names) {
    ra_letters(0x446b80, file), dev_note(0x446b80, many);
    for (U i = 0; i < many; i++) ra_letters(0x446b80, names[i]);
    self[0] = dev_next() % 2 ? ic_p(AU_D) : 0;
}
static void __fastcall glad_logged(U **name, const U *what) { nb_note(0x446a10, *name), dev_note(0x446a10, what[0]); }
static U __thiscall glad_fix(const U *self, const U *what, U i) { return h6_note<0x446910>(self[0], what[0], i), dev_next(); }
static void glad_card(Rng &r) {
    brief_fresh(r), rpv_global(0x13d3180) = r.range(0, 1) ? ic_p(AU_A) : 0, *arena<U>(0x80) = r.range(0, 2) ? ic_p(AU_B) : 0, *arena<U>(AU_A + 4) = *arena<U>(AU_B + 4) = ic_p(AU_C), rpq_table(AU_C, swift_table(0), {{0x14, (void *)glad_identity}});
}
static void glad_number(Rng &r) { brief_fresh(r), rpv_global(0x13038dc) = r.next(), rpv_global(0x12ffa30) = due_words(r), ic_self(0x11c) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {AUV(0x48, 7002156, AuAny, AuW), {0x50, (void *)&due_name<0x7002157>}}); }
static void glad_drawing(Rng &r) { brief_fresh(r), rpv_global(0x13d0e04) = r.next(), rpv_global(0x10f07b0) = (U)r.range(0, 1), rpv_global(0x10ed794) = r.next(), rpv_global(0x1106c94) = (U)r.range(0, 1) * r.next(); }
static void glad_date(Rng &r) { brief_fresh(r), ic_self(0x58) *= (U)(r.range(0, 4) == 0), ic_self(0x44) *= (U)r.range(0, 1); }
static void glad_state(Rng &r) { brief_fresh(r), ic_self(0) = glad_letters(r, AU_A), arena<U>(0x60)[0] = ic_p(AU_D), arena<U>(0x60)[1] = (U)r.range(-1, 40); }
static void glad_animal_window(Rng &r) { brief_fresh(r), rpv_global(0x10f2900) = r.next(), rpv_global(0x10f2904) = r.next(), due_of(r, IC_SELF, 0x13ce968, 1, 0xf8, 0), glad_pages(r, {0xd8, 0xdc, 0xe0, 0x108, 0x104, 0x100}); }
static void glad_feeder(Rng &r) {
    brief_fresh(r), apt_args(r), arena<U>(0x60)[1] = ic_p(AU_A), due_model(AU_A), ic_self(0x44) = (U)r.range(0, 4), ic_self(0x64) = (U)r.range(0, 4), ic_self(0x6c) = (U)r.range(0, 4), ic_self(0x68) = ic_p(AU_B);
}
static U __thiscall glad_said(U self, U how, U *text) { return h6_note<0x617f40>(self, how), nb_note(0x617f40, text), dev_next(); }
static U __thiscall glad_words(U self, U *text) { return dev_note(0x8098f0, self), nb_note(0x8098f0, text), dev_next(); }
static void glad_loading(Rng &r) { brief_fresh(r), rpv_global(0x12f5770) = r.next(), rpv_global(0x130b464) = r.next(); }
static void glad_eats(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13ceabc, 1, 0xb4, 0), *arena<float>(IC_SELF + 0xbc) = r.range(0, 4) ? (float)r.range(-2, 3) : -1.f, *arena<float>(AU_A + 0x40) = (float)r.range(-2, 5), *arena<U>(0x60) = r.next();
    au_floats(r, IC_SELF + 0xd0, IC_SELF + 0xdc, 900);
}
static void glad_mouse(Rng &r) { brief_fresh(r), apt_args(r), ic_self(0x10c) = (U)(r.range(0, 1) ? r.range(0, 5) : r.range(0x1c, 0x20)), arena<U>(0x60)[1] = (U)(0x200 + r.range(-1, 12)), rpv_global(0x13d2e9c) = (U)r.range(-900, 900); }
static void glad_first(Rng &r) { brief_fresh(r), ic_self(0x20) = ic_p(AU_A), *arena<U>(AU_A) = ic_p(AU_B), due_of(r, AU_B, 0x134288c, 1, 0x2c, 0, true), ic_self(0x2c) = wordy_any(); }
static void glad_member(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x130646c, 1, 0x5c, 0, true), ic_self(0x70) = r.range(0, 1) ? ic_p(AU_A) : 0, *arena<U>(BRIEF_THINGS + 0x16c) = (U)r.range(0, 2); }
static U *__thiscall glad_colour(U *to, U a, U b, U c, U d) { return h6_note<0x402c40>(0, a, b, c, d), *to = dev_next(), to; }
static void glad_special(Rng &r) {
    brief_fresh(r), ic_self(0x108) = ic_p(AU_A), ic_self(0x148) = ic_p(AU_B), ic_self(0x14c) = ic_p(AU_C), ic_self(0x150) = ic_p(AU_D), ic_self(0x100) = (U)r.range(-1, 6), ic_self(0x104) *= (U)(r.range(0, 3) != 0), ic_self(0x114) *= (U)r.range(0, 1);
    apt_byte(r, IC_SELF + 0x154, 1), ic_self(0x158) = r.range(0, 1) ? brief_thing(0) : 0;
}
static void glad_looks(Rng &r) {
    apt_design(r, 0x3c0), ic_self(0xe4) |= r.range(0, 5) ? 0x1000 : 0, ic_self(0x370) = (U)r.range(6, 14), ic_self(0x394) = (U)r.range(1, 3), ic_self(0x3f0) = ic_p(AU_B), ic_self(0x38c) = ic_p(AU_C);
    glad_list(IC_SELF + 0xcc, AU_A, (U)r.range(0, 3), BRIEF_THINGS + 0x400, 0x200), apt_set(AU_D + 0x120, (uint8_t)r.range(0, 12));
    for (U k = 2; k < 5; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0xb0) = (U)(r.range(0, 4) ? 3 : r.range(0, 5)), *arena<U>(BRIEF_THINGS + k * 0x200 + 0xbc) = (U)r.range(0, 16);
    for (U k = 0; k < 0x10; k++) *arena<U>(AU_B + k * 4) = (U)r.range(0, 3);
}
static void glad_next_place(Rng &r) {
    apt_design(r, 0x3c0), arena<U>(0x60)[0] = (U)r.range(-1, 3), arena<U>(0x60)[1] = (U)r.range(0, 3), ic_self(0x3a8) = ic_p(AU_A), ic_self(0x358) = ic_p(AU_D), ic_self(0x364) = ic_p(AU_D + 0x40), ic_self(0x38c) = ic_p(AU_D + 0x80);
    for (U k = 0; k < 2; k++) {
        const U design = AU_B + k * 0x100, row = AU_C + k * 0x100;
        *arena<U>(AU_A + k * 0x18) = ic_p(design), *arena<U>(design + 0x54) = ic_p(row), *arena<U>(row) = ic_p(row + 0x20), *arena<U>(row + 0x38) = ic_p(row + 0x60), *arena<U>(row + 0x60) = ic_p(row + 0x80), *arena<U>(row + 0xbc) = (U)r.range(-1, 3);
    }
    for (U k = 0; k < 4; k++) *arena<U>(AU_D + k * 4) *= (U)r.range(0, 1);
}
static void glad_goes(Rng &r) { apt_design(r, 0x3c0), ic_self(0x354) = (U)r.range(0, 5), *arena<U>(0x60) = (U)(r.range(0, 3) ? r.range(0, 1) * 5 : r.range(0, 6)), *arena<U>(AU_A + 0xa0) = (U)r.range(0, 5), ic_self(0x3d8) = (U)r.range(-9, 50), ic_self(0x3dc) = (U)r.range(0, 50); }
template <U ID, U KEPT, U AT, U WAS, U NOW> static void glad_name_window(Rng &r) {   // what it names has the name now, or another
    brief_fresh(r), due_of(r, IC_SELF, ID, 1, KEPT, 0), ic_self(NOW) = wordy_any(), ic_self(WAS) = wordy_any(), *arena<U>(BRIEF_THINGS + AT) = r.range(0, 3) ? wordy_any() : ic_self(NOW);
    if (AT == 0x144) glad_pages(r, {0xf4});
    if (AT == 0x74) glad_pages(r, {0xf8, 0x104, 0x108, 0x110, 0x10c});
    if (AT == 0x84) glad_pages(r, {0xf4, 0xf8, 0x100}), apt_byte(r, IC_SELF + 0x108, 1);
}
static void glad_lost(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13ce968) = 1, ic_self(0x48) = ic_p(AU_A), ic_self(0x4c) = (U)r.range(-1, 4), due_list(r, AU_A, 1, 4, 0);
    for (U k = 0; k < 4; k++) quick_link(AU_A + k * 0x1c - IC_SELF, k);
}
static void glad_lamp(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x1306ba8, 1, 0x24, 0), *arena<U>(AU_A + 0x84) = ic_p(AU_B), due_model(AU_B), apt_byte(r, IC_SELF + 0xc, 1), rpq_table(AU_A, swift_table(0), {AUV(0, 7002158, AuAny, AuW, AuW)}); }
static void glad_lit(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x1306ba8) = 1, *arena<U>(AU_C + 0x84) = ic_p(AU_B), due_model(AU_B); }
static void glad_button(Rng &r) { brief_fresh(r), apt_args(r), *arena<U>(0x70) = wordy_any(), rpv_global(0x12fdef4) = r.next(), rpv_global(0x12fc0c4) = r.next(), rpv_global(0x13038dc) = r.next(); }
static void glad_station(Rng &r) {
    brief_fresh(r), rpv_global(0x12f515c) = 1, ic_self(0x310) = ic_p(AU_A), ic_self(0x314) = (U)r.range(-1, 4), due_list(r, AU_A, 1, 4, 0), *arena<U>(0x60) = (U)(r.range(0, 3) != 0);
    for (U k = 0; k < 4; k++) rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0x24, 7002159, AuAny, AuW, AuB)});
    for (U k = 0; k < 6; k++) ic_self(k < 4 ? 0x438 + k * 0x90 : 0x674 + (k - 4) * 0x50) = r.range(0, 3) ? ic_p(AU_B + k * 0x20) : 0;
}
static void glad_lake(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x13ce3f8, 1, 0x44, 0), *arena<U>(0x60) = r.range(0, 1) ? brief_thing(0) : r.range(0, 1) ? 0 : brief_thing(1), rpv_global(0x10f2190) = r.next(); }
static U __thiscall glad_mark_at(U **text, const char *mark, U from) { return nb_note(0xbd0960, *text), ra_letters(0xbd0960, mark), dev_note(0xbd0960, from), dev_next() % 2 ? ~0u : dev_next() % 5; }
static void glad_amount(Rng &r) { brief_fresh(r), ic_self(4) = wordy_any(), arena<U>(0x60)[0] = ic_p(0x70), arena<U>(0x60)[1] = r.next(); }
static void glad_descendant(Rng &r) { brief_fresh(r), ic_self(0x110) = (U)r.range(-1, 4); }
static U *__thiscall glad_look(U *ref, U **name, const U *file, U one) { return re_note_bytes(0xb32a80, *name), h6_note<0xb32a80>(0, file[0], one), ref[0] = dev_next(), ref; }
static void glad_animal_look(Rng &r) { brief_fresh(r), ic_self(0x44) = wordy_any(), ic_self(0x48) = wordy_any(); }
static void glad_does(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13d0058) = 1, due_of(r, IC_SELF, 0x13d0168, 0, 0x70, 5, true), ic_self(0x78) = (U)r.range(-2, 1), ic_self(0x7c) = ic_p(AU_A), ic_self(0x80) = (U)r.range(0, 4), due_list(r, AU_A, 1, 4, 0), *arena<U>(0x60) = r.next();
    for (U k = 0; k < 4; k++) rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002160, AuAny, AuW, AuW)});
    rpq_table(IC_SELF, swift_table(1), {AUV(0x34, 7002161, AuAny, AuW)});
}
static U *__thiscall glad_made(U *ref, U object) { return dev_note(0xb3a6d0, object), feels_joined(ref, nt_handle(object)), ref[0] = 7, ref[5] = object, ref[6] = 1, ref; }
static void glad_does_next(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13d0058) = 1, ic_self(0x78) = (U)r.range(0, 3), ic_self(0x7c) = ic_p(AU_A);
    for (U k = 0; k < 4; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, r.range(0, 1) ? brief_thing(k) : 0, 1, k), quick_link(AU_A + k * 0x1c - IC_SELF, k);
    rpq_table(IC_SELF, swift_table(1), {AUV(0x34, 7002161, AuAny, AuW), AUV(0x28, 7002162, AuAny, AuW)});
}
static void glad_first_does(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x13d0058) = 1, swift_ref(r, IC_SELF, 0x184, r.range(0, 1) ? brief_thing(0) : 0, 1, 0), quick_link(0x170, 0); }
static void glad_view(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f5544, 1, 0x48, 0), quick_link(0x34, 0), rpv_global(0x13429a8) = r.range(0, 1) ? r.next() | 1 : 0, rpq_table(AU_A, swift_table(0), {AUV(0x30, 7002163, AuAny, AuW, AuW, AuW)}); }
static void glad_photo(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13ce570, 1, 0x15c, 0), swift_ref(r, IC_SELF, 0x10c, brief_thing(1), 1, 1), glad_pages(r, {0x120, 0x124, 0x128, 0x12c, 0x130, 0x118, 0x11c}), ic_self(0x140) = wordy_any(), ic_self(0x144) *= (U)r.range(0, 1);
    rpq_table(BRIEF_THINGS, swift_table(1), {AUV(0, 7002164, AuAny, AuW, AuW)});
}
static void glad_pieces(Rng &r) {   // (not around), with their shapes
    apt_first(r), swift_ref(r, BRIEF_THINGS + 0x800, 0x16c, 0, 1, 4), swift_ref(r, BRIEF_THINGS + 0x200, 0x188, 0, 1, 5), swift_shapes(r);
    for (U k = 1; k <= 4; k++) {
        const U shape = AU_A + (k + 1) * 0x200;
        rpq_table(BRIEF_THINGS + k * 0x200 + 0x40, swift_table(2), {{0x94, (void *)swift_shape}}), *arena<U>(shape + 0xec) = (U)r.range(0, 3), *arena<U>(shape + 0xf0) = ic_p(0x10e00 + k * 0x10), *arena<U>(shape + 0x10) = (U)r.range(2, 4), *arena<U>(shape + 0x64) = (U)(r.range(0, 2) ? 7 : r.range(5, 8));
    }
}
static U __fastcall glad_last(U lines) { return dev_note(0x5d5030, lines), dev_next() % 3 ? 0 : swift_some(); }
static void glad_place(Rng &r) { glad_pieces(r), rpv_global(0x12f54e0) = 0, swift_ref(r, IC_SELF, 0x320, brief_often(r) ? brief_thing(6) : 0, 0, 12), *arena<U>(0x60) = (U)r.range(-1, 8); }
static const char *__cdecl glad_folder() { return dev_note(0xc03a80, 1), dev_next() % 4 ? "C:\\Game\\" : nullptr; }
static void __fastcall glad_loaded(U **path) { re_note_bytes(0x7fcc30, *path); }
static void glad_hands(Rng &r) {
    brief_fresh(r), rpv_global(0x1342768) = 1, rpv_global(0x1309020) = 0, *arena<U>(0x60) = ic_p(AU_D), *arena<float>(AU_D + 0x60) = (float)r.range(0, 20), *arena<float>(AU_D + 0x64) = (float)r.range(0, 5);
    for (U k = 0; k < 7; k++) {
        const U block = BRIEF_REFS + k * 0x40;
        brief_ref(r, AU_C, r.range(0, 3) ? brief_thing(k) : 0, 1, k), ic_self(0x60 + k * 0x14) = ic_p(block), *arena<U>(BRIEF_THINGS + k * 0x200 + 0xa0) = ic_p(AU_A + k * 0x40), *arena<float>(AU_A + k * 0x40 + 0x50) = (float)r.range(0, 9);
        if (r.range(0, 5) == 0) *arena<U>(block + 0x34) = 0;   // (of another kind)
    }
}
static void glad_hands_of(Rng &r) { glad_hands(r), swift_ref(r, IC_SELF, 0x118, brief_often(r) ? brief_thing(7) : 0, 0, 7), rpq_table(IC_SELF, swift_table(0), {AUV(0, 7002165, AuAny, AuW, AuW)}); }
static U __thiscall glad_particle_gone(U self, U how) { return h6_note<0x7002166>(self, how), ic_self(0) = *(U *)(uintptr_t)ic_self(0); }
static void glad_particles(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x1341524, 1, 0x2c, 0), ic_self(0x34) = wordy_any(), glad_list(IC_SELF, AU_A, (U)r.range(0, 4), AU_B, 0x10);
    for (U k = 0; k < 5; k++) rpq_table(AU_B + k * 0x10, swift_table(0), {{0, (void *)glad_particle_gone}});
}
static void glad_ways(U at, const U *ways, U first, U last) { for (U i = first; i < last; i++) if (i % 4 < 3) dev_note(at, ways[i]); }
static void glad_new_ways(float *ways) { for (U i = 0; i < 11; i++) if (i % 4 < 3) ways[i] = rpx_float(); }
static void __thiscall glad_along(U *ways, const U *one, const U *other) { glad_ways(0xbedac0, ways, 0, 11), glad_ways(0xbedac1, one, 0, 3), glad_ways(0xbedac2, other, 0, 3), glad_new_ways((float *)ways), ways[12] = dev_next(); }
static void __thiscall glad_turned(U *ways, U much) { glad_ways(0xbedd30, ways, 0, 11), dev_note(0xbedd30, much), dev_note(0xbedd30, ways[12]), glad_new_ways((float *)ways); }
static void glad_squirt(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x130654c, 1, 0x11c, 0), *arena<U>(AU_A + 0x84) = ic_p(AU_B), due_model(AU_B), rpv_global(0x13112f8) = r.next(); }
static void glad_bought(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = ic_p(0x70), arena<U>(0x60)[1] = (U)(r.range(0, 2) ? 0 : r.range(-1, 3)); }
static U **__thiscall glad_with_bytes(U **text, U **to, U **more) { return nb_note(0xbd12c0, *text), re_note_bytes(0xbd12c0, *more), *to = (U *)(uintptr_t)wordy_any(), to; }
static void __thiscall glad_roomier(U *all, U many) { h6_note<0x460f20>((U)(uintptr_t)all, many), all[1] = many < 24 ? many : 24; }
static void glad_pools(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(0x70), *arena<U>(0x70) = wordy_any(), ic_self(0xdc) = ic_p(AU_B), ic_self(0xe0) = (U)r.range(1, 4), rpq_table(AU_A, swift_table(0), {AUV(4, 7002167, AuUpTo<4>, AuW), AUV(8, 7002168, AuAny, AuW), AUV(0x10, 7002169, AuUpTo<2>, AuW)});
    for (U k = 0; k < 24; k++) *arena<U>(AU_B + k * 4) = wordy_any();
}
static void glad_mesh(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(AU_B), *arena<U>(AU_B + 4) = glad_letters(r, AU_A); }
static void glad_slot(Rng &r) {
    brief_fresh(r), ic_self(0x19c) = ic_p(AU_A), ic_self(0x1a0) = (U)r.range(0, 3), ic_self(0x9c) = ic_p(AU_C), *arena<U>(AU_C) = ic_p(AU_D), rpq_table(AU_D + 0x44, swift_table(0), {{8, (void *)&due_name<0x7002170>}});
    arena<U>(0x60)[0] = ic_p(AU_B), arena<U>(0x60)[1] = (U)r.range(-1, 3), arena<U>(0x60)[2] = (U)r.range(0, 1);
}
static U __thiscall glad_last_of(U **text, U letter, U from) { return nb_note(0xbcef20, *text), h6_note<0xbcef20>(0, letter, from), dev_next(); }
static void glad_sound(Rng &r) { brief_fresh(r), *arena<U>(0x60) = glad_letters(r, AU_A); }
static void glad_rain(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = (U)r.range(0, 4), ic_self(0x20) = ic_p(AU_A), ic_self(0x24) = (U)r.range(0, 5), ic_self(0x28) = (U)r.range(-1, 5), ic_self(0x3c) = (U)r.range(1, 90), *arena<float>(IC_SELF + 0x14) = r.real(0, 90), *arena<float>(IC_SELF + 0x5c) = r.real(1, 40);
    for (U k = 0; k < 3; k++) rpv_global(0x10f0e60 + k * 4) = (U)r.range(0, 5), rpv_global(0x10f0e6c + k * 4) = (U)r.range(1, 90);
}
static void glad_in_way(Rng &r) {
    brief_fresh(r), ic_self(0x64) = (U)r.range(1, 3), ic_self(0x68) = (U)r.range(1, 3), ic_self(0x6c) = ic_p(AU_A), ic_self(0x74) = ic_p(AU_B), arena<U>(0x60)[0] = (U)r.range(r.range(-4, 0) < 0 ? 0 : -1, 3), arena<U>(0x60)[1] = (U)r.range(r.range(-4, 0) < 0 ? 0 : -1, 3);
    for (U k = 0; k < 9; k++) *arena<U>(AU_A + k * 0x18) = (U)(r.range(0, 5) ? r.range(0, 1) : -1);
    for (U k = 0; k < 2; k++) {
        due_of(r, AU_B + k * 0xb8, 0x13d0634, 1, 0x70, k), apt_byte(r, AU_B + k * 0xb8, 5), glad_list(BRIEF_THINGS + k * 0x200 + 0xb4, AU_C + k * 0x80, (U)r.range(0, 3), AU_D, 0x10);
    }
}
static void glad_hose(Rng &r) {
    brief_fresh(r), rpv_global(0x130654c) = 1, ic_self(0x7c) = ic_p(AU_A + 0x10), due_list(r, AU_A + 0x10, 1, 4, 0), ic_self(0x60) = (U)r.range(-2, 2), ic_self(0x84) = wordy_any(), ic_self(0x158) = r.range(0, 1) ? ic_p(AU_D) : 0;
    const U many = (U)r.range(0, 3);
    glad_list(IC_SELF + 0x64, AU_B, many, AU_C, 0x40);
    for (U k = 0; k < many; k++) {
        quick_link(AU_C + k * 0x40 - IC_SELF, k);
        if (r.range(0, 4) == 0) *arena<U>(AU_B + k * 0x10 + 8) = 0;
    }
}
static void __thiscall glad_owned(U owner, U its, U how) { h6_note<0x821ae0>(owner, its, how), ((U *)(uintptr_t)its)[0xf0 / 4] = owner, ((uint8_t *)(uintptr_t)its)[0xf4] = 1; }
static void glad_spreads(Rng &r) {
    enum : U { HEAD = 0x10f0784, TAIL = 0x10f0790 };
    brief_fresh(r), rpv_global(0x130b530) = 1, rpv_global(0x130b540) = 0;
    const U many = (U)r.range(0, 3);
    rpv_global(HEAD) = many ? ic_p(AU_A) : TAIL, rpv_global(HEAD + 4) = 0, rpv_global(TAIL) = 0, rpv_global(TAIL + 4) = many ? ic_p(AU_A + many * 0x10 - 0x10) : HEAD;
    for (U k = 0; k < many; k++) *arena<U>(AU_A + k * 0x10) = k + 1 < many ? ic_p(AU_A + k * 0x10 + 0x10) : TAIL, *arena<U>(AU_A + k * 0x10 + 4) = k ? ic_p(AU_A + k * 0x10 - 0x10) : HEAD, *arena<U>(AU_A + k * 0x10 + 8) = r.range(0, 9) ? brief_thing((U)r.range(0, 2)) : 0;
    for (U k = 0; k < 3; k++) {
        const U at = BRIEF_THINGS + k * 0x200;
        swift_ref(r, at, 0xf0, r.range(0, 3) == 0 ? ic_p(IC_SELF) : r.range(0, 1) ? brief_thing((U)r.range(4, 5)) : 0, 1, k), *arena<U>(at + 0x100) = (U)r.range(0, 3);
        for (U i = 0; i < 4; i++) swift_ref(r, at, 0x80 + i * 0x1c, r.range(0, 2) ? brief_thing((U)r.range(0, 2)) : 0, 0, 3 + k * 4 + i);
    }
    for (U k = 4; k < 6; k++) rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002171, AuAny, AuW, AuW)});
}
static void __thiscall glad_room_for(U *bones, U many) { h6_note<0x50ff10>((U)(uintptr_t)bones, many), bones[1] = many; }
static void glad_bones(Rng &r) {
    brief_fresh(r), ic_self(0x420) = ic_p(AU_A), ic_self(0x424) = ic_p(AU_B), rpq_table(AU_A, swift_table(0), {{0, (void *)due_bone}}), rpq_table(AU_B, swift_table(0), {{0, (void *)due_bone}}), *arena<U>(AU_C) = ic_p(AU_D), *arena<U>(AU_C + 4) = (U)r.range(0, 4);
    arena<U>(0x60)[0] = ic_p(AU_C), arena<U>(0x60)[1] = wordy_any(), arena<U>(0x60)[2] = (U)r.range(-1, 4);
}
static void glad_ride_photo(Rng &r) {
    glad_pieces(r), rpv_global(0x12f54e0) = 0, rpv_global(0x12f5544) = 2, steady_family(AU_A, 2, r.range(0, 7) != 0), swift_ref(r, AU_A + 0x30, 0x374, brief_often(r) ? brief_thing(6) : 0, 0, 12), *arena<U>(AU_A + 0x69c) = (U)r.range(0, 1);
    ic_self(0xb4) = r.range(0, 9) ? ic_p(AU_A) : 0, ic_self(0xbc) = r.range(0, 1) ? ic_p(AU_B) : 0, *arena<U>(0x60) = (U)r.range(0, 1);
    if (r.range(0, 9) == 0) *arena<U>(AU_A + 0x70) = 0;
}
static U __thiscall glad_kind(U all, U **path, U **kind) { return dev_note(0x661660, all), nb_note(0x661660, *path), nb_note(0x661661, *kind), dev_next() % 2 ? ic_p(AU_B) : 0; }
static void __thiscall glad_load(U all, U *path) { dev_note(0x881f60, all), nb_note(0x881f60, path), path[0]--; }
static void glad_carcass(Rng &r) { brief_fresh(r), ic_self(0x98) = wordy_any(); }
static U __thiscall glad_line(U self, U **to) {
    h6_note<0x497300>(self), nb_note(0x497300, *to);
    if (dev_next() % 4 == 0) ic_self(0x818) = 2;
    return dev_next() % 2 ? (*arena<U *>(0x70))[1] : dev_next() % 9;
}
static void glad_ahead(Rng &r) { brief_fresh(r), ic_self(0x818) = (U)r.range(0, 2), *arena<U>(0x60) = ic_p(0x70), *arena<U>(0x70) = wordy_any(); }
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_three = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; };
        const auto given_four = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); };
        const auto answers_both = [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]); };
        const auto answers_three = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); };
        const auto answers_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto says_both = [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]) & 0xff; };
        const auto writes = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x70)); };
        const auto of_button = [](void *fn) { return ((void(__fastcall *)(void *, U, void *))fn)(AU_SELF, arena<U>(0x60)[0], arena<void>(0x70)), 0u; };
        const std::vector<U> places = {0x130bbec, 0x130b5c8};
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)keen_gone}, number = {0xcd23d0, (void *)&rh_wrote<0xcd23d0, U>}, narrow = {0xbd01c0, (void *)quick_narrowed}, put = {0xcd23a0, (void *)due_put}, put_with = {0xcd25c0, (void *)glad_replaced},
                                      ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, ref_by = {0x410c90, (void *)&keen_ref<0x410c90>}, called = {0x4040f0, (void *)keen_ref_called}, picture = {0x41cab0, (void *)&keen_ref<0x41cab0>}, handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW),
                                      no_handle = {0x805750, (void *)ra_no_handle}, is_there = {0xbd1420, (void *)glad_there}, wrong = {0x468450, (void *)glad_wrong}, printed = {0xddcdb5, (void *)glad_print}, no_bytes = {0xbd0520, (void *)glad_no_bytes}, bytes_with = {0x403e10, (void *)glad_bytes_with},
                                      writes_on = {0x6ae070, (void *)&keen_told<0x6ae070>}, compared = {0xbce970, (void *)due_compared}, window_gone = AU(63a9c0, AuAny, AuW), shape_goes = AU(869950, AuAny, AuW, AuW, AuW), passed = {0x59a1e0, (void *)glad_passed}, looks = AU(833850, AuAt<AU_A>, AuW), kept_text = {0xbd14e0, (void *)&glad_ref_given<0xbd14e0>},
                                      button_does = AU(6b1330, AuAny, AuW, AuW, AuW), first_piece = AU(5d4fd0, AuMaybe<BRIEF_THINGS + 0x200>, AuW), lines = AU(59b030, AuAny, AuW), button_shown = AU(67a7a0, AuAny, AuW, AuW), button_picture = {0x67b4b0, (void *)&glad_ref_told<0x67b4b0>}, light_at = AU(799780, AuAny, AuW, AuIn<16>);
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        std::vector<U> fixes = {0x13d3180};
        for (U k = 0; k < 16; k++) fixes.push_back(0x1106c80 + k * 4);
        au_tests({
            {0x7e16d0, glad_thought, writes, wordy_texts(with(joins, {{0x49bd10, (void *)pondered_told}, {0x61d000, (void *)&due_name<0x61d000>}})), {0x12f0020}, 2000},
            {0x598910, glad_label, nothing, wordy_texts({writes_on}), {}, 500},
            {0xbdac20, glad_library, [](void *fn) { return ((U(__fastcall *)(void *))fn)(arena<void>(0x70)) & 0xff; }, wordy_texts({no_bytes, bytes_with, {0xc3c260, (void *)glad_path}, {0xbe5fd0, (void *)glad_opened}, {0xbe40d0, (void *)glad_is_open}, {0xbe4f30, (void *)&re_struct_gone<0xbe4f30>}}), {0x13d0df0}, 500},
            {0x544740, glad_named, [](void *fn) { return ((U(__stdcall *)(void *, void *))fn)(arena<void>(0x70), arena<void>(0x60)); }, wordy_texts(with(joins, {narrow, ref_by, ref_gone, is_there, wrong})), {}, 1000},
            {0x567e40, glad_stands, given, {AU(564420, AuAt<AU_A>, AuW), AU(5d6860, AuAt<AU_B>, AuW, AuW), AU(5ae460, AuFloat, AuW), AU(5a1dc0, AuFloat, AuW), passed}, {0x12f5544}, 3000},
            {0x56f410, glad_meets, given, {AU(564420, AuAny, AuW), {0x5dbcd0, (void *)rsr_stop}, AU(56a530, AuUpTo<2>, AuW), passed}, {0x12f5638}, 4000},
            {0xa9f6a0, glad_water, nothing, {AUC(436770, AuAt<AU_B>), AU(905140, AuAny, AuW), AUC(40a090, AuAt<AU_C>), known, AU(ac1fe0, AuAny, AuW, AuW, AuW)}, {0x13ce3d8}, 1000},
            {0xaa15a0, glad_water, nothing, {AU(ac2570, AuAny, AuW), AU(aa0aa0, AuAny, AuW), AU(aa1000, AuAny, AuW, AuW), AU(a9a440, AuAny, AuW, AuW), AU(aa10a0, AuAny, AuW, AuW)}, {0x13ce3d8}, 4000},
            {0x59d540, glad_circuit, nothing, wordy_texts({AU(59c270, AuAny, AuW, AuW, AuW), AU(59acc0, AuAt<AU_B>, AuW), handle, {0x92f800, (void *)glad_effects}, known, {0x936d70, (void *)glad_effect_for}, {0x40f730, (void *)nt_plain_gone}, AU(bb4230, AuUpTo<2>, AuW), AU(59b230, AuAny, AuW, AuW), AU(5d46e0, AuAny, AuW), {0x5d49d0, (void *)&apt_line<0x5d49d0>}}), {0x12f5638, 0x12f5544, 0x133a1d8}, 2000},
            {0x4470b0, glad_card, [](void *fn) { return ((void(__fastcall *)(U))fn)(5), 0u; }, wordy_texts({{0xc04430, (void *)glad_device}, {0x446b80, (void *)glad_fixes}, {0x446a10, (void *)glad_logged}, {0x446910, (void *)glad_fix}}), fixes, 500},
            {0x5036d0, glad_number, nothing, wordy_texts({AU(67b3c0, AuAny, AuW, AuW, AuW), AU(67b800, AuAny, AuW, AuW, AuW), put, writes_on}), {0x13038dc, 0x12ffa30}, 500},
            {0x47e700, glad_drawing, answers, wordy_texts(with({alloc}, {{0xbdf1a0, (void *)&keen_told_bytes<0xbdf1a0>}, AU(89fc80, AuFirst, AuW), AUC(ce7cc0, AuAt<AU_B>), AUC(c1c2d0, AuUpTo<2>), AU(47e260, AuAny, AuW), AU(482b70, AuFirst, AuW, AuW), AU(986990, AuFirst, AuW, AuW)})), {0x13d0e04, 0x10f07b0, 0x10ed794, 0x1106c94}, 1000},
            {0x63f310, glad_date, writes, wordy_texts(with(joins, {{0x444b10, (void *)&rh_wrote<0x444b10, U>}, {0x444890, (void *)&rh_wrote<0x444890, U, U, U>}, {0x444c30, (void *)&rh_wrote<0x444c30, U, U, U, U>}})), {}, 1000},
            {0x4f0a70, glad_state, answers_both, wordy_texts(with(joins, {number, narrow, picture})), {}, 500},
            {0xb4d6c0, glad_animal_window, nothing, {gone, window_gone}, {0x13ce968, 0x10f2900, 0x10f2904}, 1000},
            {0xb8e820, glad_feeder, answers_four, wordy_texts(with(joins, {number, AU(b8e240, AuAny, AuW, AuW, AuW, AuW, AuW), AU(b8cdf0, AuAny, AuW, AuW), AU(417c20, AuAny, AuW, AuW)})), {}, 1000},
            {0x8099c0, glad_loading, nothing, wordy_texts({AU(555a60, AuAny, AuW), {0x617eb0, (void *)keen_picture}, {0x617f40, (void *)glad_said}, {0x8098f0, (void *)glad_words}}), {0x12f5770, 0x130b464}, 300},
            {0xb242b0, glad_eats, given, {AU(b7bb70, AuAt<AU_A>, AuW), AU(b7aad0, AuAny, AuW, AuW), AU(b589c0, AuAny, AuW, AuIn<3>, AuW, AuW), AU(b7cba0, AuAny, AuW, AuW)}, {0x13ceabc}, 2000},
            {0xc00680, glad_mouse, given_four, {}, {0x13d2e9c}, 3000},
            {0xa2e720, glad_first, given, wordy_texts({{0xa30980, (void *)&due_name<0xa30980>}}), {0x134288c}, 300},
            {0x738b40, glad_member, nothing, {AU(cc2090, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(be8230, AuAny, AuW, AuW, AuW), gone, AU(cd2b50, AuAny, AuW), AU(800940, AuAny, AuW)}, {0x130646c}, 1000},
            {0x589180, glad_special, nothing, {button_shown, button_picture, {0x402c40, (void *)glad_colour}, AU(67a8e0, AuAny, AuW, AuW), {0x41cb90, (void *)keen_ref_called}, {0x6b0230, (void *)&glad_ref_told<0x6b0230>}, AU(6b01e0, AuAny, AuW, AuW, AuW), ref_gone}, {}, 3000},
            {0x4b0a20, glad_looks, nothing, {AU(4d1840, AuMaybe<AU_D>, AuW), AU(4afef0, AuAny, AuW, AuW), shape_goes}, places, 4000},
            {0x4b1d60, glad_next_place, says_both, {AU(bb5120, AuUpTo<2>, AuW), AU(4b0760, AuAny, AuW), AU(4ace60, AuAny, AuW, AuW), shape_goes}, places, 2000},
            {0x4ace60, glad_goes, given, {AU(846ae0, AuAt<AU_A>, AuW)}, places, 3000},
            {0x8b7e90, (glad_name_window<0x13112f0, 0xec, 0x144, 0xfc, 0xf8>), nothing, wordy_texts({compared, gone, window_gone}), {0x13112f0}, 1000},
            {0x81b360, (glad_name_window<0x130b478, 0xf0, 0x74, 0x100, 0xfc>), nothing, wordy_texts({compared, gone, window_gone}), {0x130b478}, 1000},
            {0x8b2dd0, (glad_name_window<0x1311260, 0xec, 0x84, 0x110, 0x10c>), nothing, wordy_texts({compared, gone, window_gone, AU(8b1690, AuAny, AuW)}), {0x1311260}, 1000},
            {0xa5d3c0, brief_fresh, writes, wordy_texts({{0xa5c260, (void *)&rh_wrote<0xa5c260, U>}, {0x61cb70, (void *)&due_name<0x61cb70>}, put_with}), {}, 300},
            {0x9db2d0, brief_fresh, writes, wordy_texts({{0x9da260, (void *)&rh_wrote<0x9da260, U>}, {0x61cb70, (void *)&due_name<0x61cb70>}, put_with}), {}, 300},
            {0xb890a0, glad_lost, nothing, {AU(b45460, AuUpTo<2>, AuW), let_go, no_handle}, {0x13ce968}, 1000},
            {0xa874d0, glad_lamp, given, {looks, light_at}, {0x1306ba8}, 1000},
            {0xa87a50, glad_lit, nothing, {AU(79a6b0, AuAny, AuW), AUC_KEPT(0xa87450), AU(79aad0, AuAny, AuW, AuW), AU(833850, AuAt<AU_C>, AuW), light_at}, {0x1306ba8}, 500},
            {0x8dc760, glad_button, of_button, wordy_texts(with(joins, {button_shown, narrow, picture, button_picture, ref_gone, ref_by, kept_text, button_does, AU(67b710, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)})), {0x12fdef4, 0x12fc0c4}, 500},
            {0x61b7a0, glad_button, of_button, wordy_texts(with(joins, {narrow, ref_gone, ref_by, kept_text, button_does, AU(67b800, AuAny, AuW, AuW, AuW)})), {0x13038dc}, 500},
            {0x511e90, glad_station, given, {AU(506dd0, AuUpTo<2>, AuW), AU(861050, AuAny, AuW, AuB), AU(5064b0, AuAny, AuW, AuB)}, {0x12f515c}, 3000},
            {0xa86710, glad_lake, given, {AUC_KEPT(0xa85410), AU(aa3d60, AuAny, AuW, AuW), AU(a84ac0, AuAny, AuW, AuW)}, {0x13ce3f8, 0x10f2190}, 1000},
            {0x48cf20, glad_amount, answers_both, wordy_texts(with(joins, {{0xbd0960, (void *)glad_mark_at}, {0x6be770, (void *)quick_money}, put_with})), {}, 1000},
            {0xb38560, glad_descendant, writes, wordy_texts(with(joins, {number, narrow, ref_by, ref_gone, is_there})), {}, 1000},
            {0xb33290, glad_animal_look, nothing, wordy_texts({narrow, AUC(496040, AuAny), {0x496610, (void *)apt_opened}, {0xb32a80, (void *)glad_look}, kept_text, ref_gone, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}}), {}, 500},
            {0xb462f0, glad_does, given, {AUC_KEPT(0xb37d60), let_go, AU(b44da0, AuAny, AuW), AU(b7aba0, AuAny, AuW, AuW), AU(b83510, AuAny, AuW)}, {0x13d0058, 0x13d0168}, 2000},
            {0xb46530, glad_does_next, answers, {AUC_KEPT(0xb37d60), let_go, no_handle, AU(b7aa10, AuAny, AuW, AuW), {0xb3a6d0, (void *)glad_made}, AU(b7a3f0, AuAny, AuW)}, {0x13d0058}, 3000},
            {0xb36bd0, glad_first_does, answers, {alloc, AU(b7aa10, AuAny, AuW, AuW), let_go, no_handle, AU(b7cd30, AuFirst, AuW, AuW, AuW, AuW)}, {0x13d0058}, 1000},
            {0x4cf470, glad_view, nothing, {AU(501fb0, AuAny, AuW), AUC(a63450, AuAny), AU(a62d60, AuAny, AuW, AuW), AU(4cdf90, AuUpTo<2>, AuW), AU(4ce0e0, AuAny, AuW), AU(561240, AuMaybe<AU_A>, AuW, AuW), let_go, no_handle}, {0x12f5544, 0x13429a8}, 1000},
            {0xae1e60, glad_photo, nothing, wordy_texts({AU(ae11a0, AuAny, AuW), gone, AU(67d000, AuAny, AuW), AU(6835a0, AuAny, AuW), AU(6b0ea0, AuAny, AuW)}), {0x13ce570}, 1000},
            {0x5a9cc0, glad_place, answers_of, {alloc, lines, first_piece, {0x5d5030, (void *)glad_last}, AU(4bf480, AuAny, AuW, AuW), AU(5c0720, AuAny, AuW, AuW), AU(58a6c0, AuFirst, AuW, AuW, AuW)}, {0x12f5608, 0x12f54e0}, 6000},
            {0x6bd2a0, brief_fresh, answers, wordy_texts(with(joins, {{0x453630, (void *)&h9d_some_text<0x453630>}, narrow, ref_by, ref_gone})), {}, 500},
            {0x7feac0, brief_fresh, nothing, wordy_texts(with({alloc}, {AU(bdbd90, AuFirst, AuW), AUC(bdadc0, AuAny), {0xc03a80, (void *)glad_folder}, no_bytes, bytes_with, {0x7fcc30, (void *)glad_loaded}, AUC(bd9fa0, AuAny)})), {0x130abe0}, 500},
            {0x7856c0, glad_hands, says_of, {AU(783e40, AuAny, AuW, AuW, AuW)}, {0x1342768, 0x1309020}, 3000},
            {0x783c60, glad_hands_of, nothing, {known, AU(46c0a0, AuUpTo<2>, AuW), AU(7838d0, AuAny, AuW, AuW), AU(7caf00, AuAny, AuW)}, {0x1342768, 0x1309020}, 2000},
            {0x9c5710, glad_particles, nothing, wordy_texts({AU(9c5560, AuAny, AuW), AU(be8230, AuAny, AuW, AuW, AuW), AU(9c7310, AuAny, AuW), gone}), {0x1341524}, 1000},
            {0x8b7370, glad_squirt, nothing, {alloc, AU(9c48e0, AuFirst, AuW, AuW, AuW, AuW), looks, {0xbedac0, (void *)glad_along}, {0xbedd30, (void *)glad_turned}, AU(9c52b0, AuAny, AuW, AuIn<4>, AuIn<4>, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x130654c, 0x13112f8}, 1000},
            {0x6e0870, glad_bought, answers_both, wordy_texts({called, ref_gone, number, put, AU(6d6ca0, AuAny, AuW, AuW, AuW)}), {}, 500},
            {0xa83bb0, glad_pools, given, wordy_texts({narrow, {0xbe5570, (void *)wordy_search}, {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, {0x4042d0, (void *)re_file_name}, {0xbd12c0, (void *)glad_with_bytes}, {0x460f20, (void *)glad_roomier}}), {}, 1000},
            {0x87f5b0, glad_mesh, given, wordy_texts({wrong}), {}, 300},
            {0x82ddb0, glad_slot, answers_three, wordy_texts({wrong, printed}), {}, 1000},
            {0x983450, glad_sound, given, wordy_texts({{0xbcef20, (void *)glad_last_of}, {0xbd0810, (void *)due_part}, narrow, {0x9835e0, (void *)&keen_ref<0x9835e0>}, {0x983230, (void *)&glad_ref_given<0x983230>}, ref_gone}), {}, 500},
            {0x9e4530, glad_rain, given, {AU(9e2e60, AuAny, AuW), AU(9e30f0, AuAny, AuW, AuW), AU(9e2640, AuAny, AuW)}, {0x10f0e60, 0x10f0e64, 0x10f0e68, 0x10f0e6c, 0x10f0e70, 0x10f0e74}, 2000},
            {0xb9d990, glad_in_way, says_both, {AU(b888c0, AuUpTo<2>, AuW, AuW, AuW)}, {0x13d0634}, 6000},
            {0x8b4160, glad_hose, nothing, wordy_texts({AU(8b3a50, AuAny, AuW), AU(763380, AuAny, AuW), AU(cdede0, AuAny, AuW, AuW), let_go, AU(63ab90, AuAny, AuW), {0xddcf39, (void *)keen_each_ended}, AU(cd2b50, AuAny, AuW), AU(833c50, AuAny, AuW)}), {0x130654c}, 1000},
            {0x822880, glad_spreads, nothing, wordy_texts({{0x821ae0, (void *)glad_owned}}), {0x130b530, 0x130b540, 0x10f0784, 0x10f0788, 0x10f078c, 0x10f0790, 0x10f0794, 0x10f0798}, 4000},
            {0x510990, glad_bones, given_three, wordy_texts({{0x50ff10, (void *)glad_room_for}, printed}), {}, 2000},
            {0x500ab0, glad_ride_photo, given, {AU(59ab70, AuAny, AuW, AuW), AU(59ab30, AuAny, AuW, AuW), AU(500860, AuAny, AuW), AU(5a1b70, AuUpTo<2>, AuW), AU(4fe5d0, AuAny, AuW, AuW), lines, first_piece}, {0x12f5608, 0x12f54e0, 0x12f5544}, 6000},
            {0xb105f0, glad_carcass, answers, wordy_texts(with(joins, {AUC(8839b0, AuAt<AU_A>), {0x661660, (void *)glad_kind}, {0x881f60, (void *)glad_load}})), {}, 500},
            {0x497890, glad_ahead, says_of, wordy_texts({{0x497300, (void *)glad_line}, compared}), {}, 2000},
        });
    }
#endif
