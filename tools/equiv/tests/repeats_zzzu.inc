// And fifty-odd more functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzu.cpp).
#if EQUIV_PART == 1
// what is kept at `kept` of the thing itself, or of another
static void due_of(Rng &r, U of, U id, U n, U kept, U k, bool always = false) { rpv_global(id) = n, swift_ref(r, of, kept, always || brief_often(r) ? brief_thing(k) : 0, n, k); }
static void due_list(Rng &r, U list, U n, U many, U first) { for (U k = 0; k < many; k++) swift_ref(r, list + k * 0x1c, 0x14, brief_often(r) ? brief_thing(k) : 0, n, first + k); }
static U due_words(Rng &r) { return r.range(0, 3) ? re_text(re_one_of(RE_WORDS))[3] : 0; }
static void due_letters(U at, const char *t) { do *arena<char>(at++) = *t; while (*t++); }
// a model's bones, by name
static U __thiscall due_bone(U self, U **name) { return dev_note(0x7002100, self), nb_note(0x7002100, *name), dev_next() % 4 ? dev_next() % 50 : ~0u; }
static U __thiscall due_bone_from(U self, U **name, U from) { return dev_note(0x7002101, from), due_bone(self, name); }
static void due_model(U at) { rpq_table(at, swift_table(10), {{4, (void *)due_bone_from}}), rpq_table(at + 8, swift_table(11), {{0, (void *)due_bone}, {8, (void *)apt_matrix}}); }
template <U AT> static U **__thiscall due_name(U self, U **to) { return dev_note(AT, self), *to = (U *)(uintptr_t)wordy_any(), to; }
static void __fastcall due_put(U **in, U **place, U **what) { nb_note(0xcd23a0, *in), nb_note(0xcd23a1, *place), nb_note(0xcd23a2, *what); }
static U **__fastcall due_after(U **to, const char *start, U **text) { return ra_letters(0x403ce0, start), nb_note(0x403ce0, *text), *to = (U *)(uintptr_t)wordy_any(), to; }
static U **__thiscall due_part(U **text, U **to, U from, U many) { return nb_note(0xbd0810, *text), dev_note(0xbd0810, from), dev_note(0xbd0810, many), *to = (U *)(uintptr_t)wordy_any(), to; }
static U __thiscall due_compared(U **one, U **other) { return nb_note(0xbce970, *one), nb_note(0xbce971, *other), dev_next() % 3 ? dev_next() | 1 : 0; }

static void due_greeting(Rng &r) { swift_one(r, 0x13d0680, 0xa8), apt_byte(r, IC_SELF + 0xb4, 1), apt_byte(r, IC_SELF + 0xb5, 1), apt_byte(r, IC_SELF + 0xb6, 1), apt_byte(r, IC_SELF + 0x41, 4), apt_set(IC_SELF + 0x40, (uint8_t)(r.range(0, 5) == 0)); }
static void due_hands(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1342768) = 1, rpv_global(0x1309020) = 0;
    for (U k = 0; k < 7; k++) {
        const U at = IC_SELF + 0x5c + k * 0x14, block = BRIEF_REFS + 0x40 * k;
        rsr_ref(r, 0x13f00, r.range(0, 2) ? brief_thing(k % 4) : 0, 1, block), quick_link(0x5c + k * 0x14, k), *arena<U>(at + 4) = ic_p(block);
    }
    for (U k = 0; k < 4; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0xa0) = ic_p(AU_A + k * 0x100), *arena<U>(AU_A + k * 0x100 + 0x28) = r.next() & (r.range(0, 2) ? ~0x80u : ~0u) | (r.range(0, 1) ? 0x60 : 0);
    swift_ref(r, IC_SELF, 0x134, brief_often(r) ? brief_thing(5) : 0, 1, 8), swift_ref(r, IC_SELF, 0x118, brief_thing(6), 0, 9);
}
static void due_long(Rng &r) { apt_first(r), arena<U>(0x60)[1] = (U)r.range(0, 4), arena<U>(0x60)[2] = (U)r.range(0, 1); }
static void due_inspected(Rng &r) {
    brief_fresh(r), rpv_global(0x130bbec) = 0, rpv_global(0x130b5c8) = 1, *arena<U>(0x60) = (U)r.range(0, 4) * 0x100, ic_self(0x1d4) = ic_p(AU_A), ic_self(0x1d8) = (U)r.range(0, 4), due_model(AU_B);
    for (U k = 0; k < 4; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, brief_thing(k), 0, k), swift_ref(r, BRIEF_THINGS + k * 0x200, 0xa8, brief_thing(4 + k % 2), 1, 4 + k), *arena<U>(BRIEF_THINGS + 0x800 + k % 2 * 0x200 + 0x84) = ic_p(AU_B);
}
static void due_inspected_beside(Rng &r) { brief_fresh(r), rpv_global(0x130b5c8) = 1, swift_ref(r, BRIEF_THINGS, 0xa8, brief_thing(1), 1, 1), *arena<U>(BRIEF_THINGS + 0x284) = ic_p(AU_B), due_model(AU_B), apt_args(r); }
static U __thiscall due_side(U self, uint8_t *is_left) { return dev_note(0x559fb0, self), dev_note(0x559fb0, *is_left), *is_left = (uint8_t)(dev_next() % 2 * 7), dev_next() % 6 ? dev_next() | 1 : 0; }
static void due_rows(Rng &r) {   // rows in rows
    brief_fresh(r), rpv_global(0x1341524) = 0, rpv_global(0x1341548) = 1, *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A + 0x154) = ic_p(AU_B), *arena<U>(AU_B + 0xfc) = brief_thing(6), *arena<U>(AU_B + 0x104) = brief_thing(7);
    for (U k = 0; k < 5; k++) {
        const U at = k ? BRIEF_THINGS + k * 0x200 : IC_SELF;
        swift_ref(r, at, 0x34, r.range(0, 1) ? brief_thing(6) : r.range(0, 1) ? brief_thing(5) : 0, 0, k * 2), swift_ref(r, at, 0x18, r.range(0, 1) ? brief_thing(7) : r.range(0, 1) ? brief_thing(5) : 0, 1, k * 2 + 1);
        *arena<U>(at + 0x50) = k == 0 ? (U)r.range(-1, 3) : k == 1 ? (U)r.range(0, 1) : 0, *arena<U>(at + 0x4c) = ic_p(AU_C + (k ? 0x20 : 0));
    }
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + k * 4) = brief_thing(1 + k), *arena<U>(AU_C + 0x20 + k * 4) = brief_thing(4);
}
static void due_visited(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_D), rpq_table(AU_D, swift_table(0), {AUV(0, 7002102, AuAny, AuW, AuW, AuW)}), due_of(r, IC_SELF, 0x130bbec, 1, 0x74, 5), due_of(r, IC_SELF, 0x130bbec, 1, 0x90, 6);
    ic_self(0x98) = ic_p(AU_A), ic_self(0x9c) = (U)r.range(-1, 4), due_list(r, AU_A, 1, 4, 0);
}
static void due_cost(Rng &r) { brief_fresh(r), rpv_global(0x13cde74) = 1, ic_self(0xcc) = ic_p(AU_A), ic_self(0xd0) = (U)r.range(-1, 4), due_list(r, AU_A, 1, 4, 0); }
static void due_riders(Rng &r) {
    static const float SPEEDS[] = {-0.1f, 0.1f, 0};
    brief_fresh(r), rpv_global(0x12f50d4) = 1, ic_self(0xc0) = ic_p(AU_A), ic_self(0xc4) = (U)r.range(-1, 4), *arena<float>(IC_SELF + 0x184) = r.range(0, 4) ? r.real(-0.3f, 0.3f) : SPEEDS[r.range(0, 2)];
    for (U k = 0; k < 4; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, brief_thing(k), 1, k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x388) = (U)r.range(1, 9);
}
static void due_skin(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = r.next(), *arena<U>(AU_A + 8) = r.range(0, 4) ? ic_p(AU_B) : 0, *arena<U>(AU_B + 4) *= (U)r.range(0, 1), *arena<U>(AU_A + 0x18) = wordy_text(re_one_of(RE_WORDS), true); }
static void __thiscall due_joined(U **text, U **more) { nb_note(0xbd0160, *text), re_note_bytes(0xbd0160, *more); }
static void due_people(Rng &r) { brief_fresh(r), rpv_global(0x13064a4) = r.next(); }
static void due_smoke(Rng &r) { swift_one(r, 0x1106e80, 0x38); }
static void due_tried(Rng &r) {
    apt_picked(r), *arena<U>(0x80) = (U)r.range(0, 8), *arena<U>(0x18000 + 0xa8) = (U)r.range(-3, 1);
    if (*arena<U>(0x80) == 2) *arena<U>(0x80) = 3;
}
static void due_seated(Rng &r) {
    static const U STATES[] = {8, 8, 0, 1};
    swift_one(r, 0x12f4e84, 0x2d0), ic_self(0x190) = STATES[r.range(0, 3)], ic_self(0x194) = (U)r.range(0xb, 0xd), ic_self(0x274) *= (U)r.range(0, 1);
    if (!*arena<U>(BRIEF_REFS + 0xc)) ic_self(0x190) = (U)r.range(0, 1);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x12c, 7002103, AuAny, AuW, AuW), AUV(0x13c, 7002104, AuAny, AuW)});
}
static void due_named(Rng &r) { brief_fresh(r), rpq_table(IC_SELF + 0x50, swift_table(0), {{0, (void *)&due_name<0x7002105>}}), arena<U>(0x60)[0] = ic_p(0x70), arena<U>(0x70)[0] = wordy_any(); }
static void due_pool_part(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x130bbec, 1, 0x1c0, 0), ic_self(0x1a8) = ic_p(AU_B), *arena<U>(AU_B + 4) = ic_p(AU_C), apt_args(r), rpq_table(IC_SELF, swift_table(0), {AUV(0x28, 7002106, AuAny, AuW)});
    for (U at : {BRIEF_THINGS + 0u, AU_A + 0u}) rpq_table(at + 0x40, swift_table(1), {AUV(0x80, 7002107, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)});
}
static void due_model_part(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f4b34, 1, 0xfc, 0), *arena<U>(AU_A + 0xb4) = wordy_any(), *arena<U>(AU_A + 0xb8) = wordy_any(), ic_self(0x3a0) = r.range(0, 1) ? wordy_any() : *arena<U>(AU_A + 0xb4), ic_self(0x3a4) = wordy_any();
    apt_args(r), rpq_table(IC_SELF, swift_table(0), {AUV(0x28, 7002108, AuAny, AuW)});
}
static void due_missing(Rng &r) {
    brief_fresh(r), rpq_table(AU_A, swift_table(0), {{0, (void *)due_bone}}), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = ic_p(0x70), arena<U>(0x70)[0] = wordy_any(), ic_self(0x414) = ic_p(AU_B), *arena<U>(AU_B) = ic_p(AU_C);
    due_letters(AU_C, re_one_of(RE_WORDS));
}
static U *__thiscall due_found(U *ref, U **name, U table, U one) {
    return re_note_bytes(0x410c90, *name), dev_note(0x410c90, table), dev_note(0x410c90, one), ref[0] = dev_next(), ref[2] = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0, ref;
}
static void due_title(Rng &r) { brief_fresh(r), *arena<U>(0x60) = (U)r.range(-1, 40); }
static U __fastcall due_group(U animal) { return dev_note(0xb37d00, animal), brief_thing(4 + dev_next() % 3); }
static U __fastcall due_animal(U group) { return dev_note(0xb53710, group), brief_thing(dev_next() % 4); }
static void due_room(Rng &r) {
    brief_fresh(r), rpv_global(0x13cea98) = 1, ic_self(0x54) = ic_p(AU_A), ic_self(0x60) = (U)r.range(-1, 4), *arena<U>(0x60) = brief_thing(3);
    const auto group = [&r] { return r.range(0, 3) ? brief_thing((U)r.range(4, 6)) : 0; };
    for (U k = 0; k < 4; k++) apt_byte(r, AU_A + k * 0xc, 4), *arena<U>(AU_A + k * 0xc + 4) = brief_thing((U)r.range(0, 2)), apt_byte(r, BRIEF_THINGS + k * 0x200 + 0xfc, 1), *arena<U>(BRIEF_THINGS + k * 0x200 + 0xa8) &= r.range(0, 5) ? ~8u : ~0u;
    for (U k = 0; k < 3; k++) swift_ref(r, BRIEF_THINGS + (4 + k) * 0x200, 0x70, group(), 1, k * 2), swift_ref(r, BRIEF_THINGS + (4 + k) * 0x200, 0x8c, group(), 1, k * 2 + 1);
    const U many = (U)r.range(1, 3);
    for (U k = 0; k <= many; k++) *arena<U>(AU_B + k * 0x10) = k < many ? ic_p(AU_B + k * 0x10 + 0x10) : 0, *arena<U>(AU_B + k * 0x10 + 8) = ic_p(AU_C + k * 0x20), swift_ref(r, AU_C + k * 0x20, 0x14, group(), 1, 6 + k);
}
static void __thiscall due_longer(U *rows, U room) { dev_note(0x4b6760, rows[0]), dev_note(0x4b6760, room), rows[0] = ic_p(dev_next() % 2 ? AU_A : AU_C), rows[1] = room; }
static void due_listed(Rng &r) {
    brief_fresh(r), swift_pieces(r, 0x12f5608, 0x200), due_of(r, IC_SELF, 0x12f5544, 0, 0x58, 5, true), rpv_global(0x12f54e0) = 2, swift_ref(r, BRIEF_THINGS + 0xa00, 0x374, brief_thing(6), 2, 6);
    if (r.range(0, 1)) swift_ref(r, BRIEF_THINGS + 0x800, 0x16c, brief_thing(1), 1, 4);
    ic_self(0x68) = ic_p(AU_A), ic_self(0x6c) = (U)r.range(0, 6), rpq_table(IC_SELF + 0xc, swift_table(0), {AUV(0x20, 7002109, AuAny, AuW)});
}
static void due_station(Rng &r) {
    apt_on_line(r), *arena<U>(BRIEF_THINGS + 0x200 + 0x128) = (U)r.range(-1, 4), *arena<U>(BRIEF_THINGS + 0x200 + 0x124) = ic_p(AU_B), *arena<U>(AU_A + 0x124) = ic_p(AU_C), ic_self(0x60) = r.range(0, 1) ? 0x16 : (U)r.range(0, 0x20);
    au_floats(r, AU_B, AU_B + 0x50, 90);
}
static void __thiscall due_nearest(U line, U part, U a, float *to, U b, U c, U d, U e, U f, U g, U h, U i) {
    h6_note<0x5da220>(line, part, a, b, c, d, e, f, g, h, i), dev_note(0x5da220, h6_v(to[3]));
    for (U k = 0; k < 3; k++) to[k] = rpx_float();
}
static void due_place(Rng &r) { swift_one(r, 0x12f54e0, 0x374, true); }
static void due_choice(Rng &r) {
    swift_one(r, 0x12f5544, 0x4c), *arena<U>(BRIEF_THINGS + 0x6b0) = (U)r.range(0, 4), ic_self(0x54) = (U)r.range(-1, 4), ic_self(0x58) = (U)r.range(-1, 4), *arena<U>(AU_A + 0xc4) = (U)r.range(0, 5);
    rpq_table(IC_SELF + 4, swift_table(0), {AUV(0x14, 7002110, AuAny, AuW), AUV(0x18, 7002111, AuAny, AuW, AuW)});
}
static void due_after_piece(Rng &r) {
    brief_fresh(r), swift_shapes(r), due_of(r, IC_SELF, 0x12f5608, 1, 0x16c, 1, true), apt_byte(r, IC_SELF + 0x190, 1), apt_byte(r, BRIEF_THINGS + 0x390, 1);
    for (U at : {IC_SELF + 0x40, BRIEF_THINGS + 0x240}) rpq_table(at, swift_table(2), {{0x94, (void *)swift_shape}});
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 0x200 + 0x14) = (U)r.range(0, 3), *arena<U>(AU_A + k * 0x200 + 8) = (U)r.range(0, 8), *arena<U>(AU_A + k * 0x200 + 0xc) = (U)r.range(0, 8);
}
static U __thiscall due_differ(const uint8_t *plain, U **one, U **other) { return dev_note(0xcd5150, *plain), nb_note(0xcd5150, *one), nb_note(0xcd5151, *other), dev_next(); }
static void due_choosing(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x1306920, 1, 0xec, 0), ic_self(0xf4) = ic_p(AU_D), rpq_table(AU_A, swift_table(0), {AUV(0, 7002112, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 0x200) = *arena<U>(AU_A), ic_self(0xf8 + k * 4) = k == 2 && *arena<U>(BRIEF_REFS + 0xc) || r.range(0, 2) ? ic_p(AU_A + k * 0x200) : 0;
}
static void due_dropped(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x130b5c8) = 1, brief_ref(r, IC_SELF + 0xac, brief_often(r) ? brief_thing(0) : 0, 1, 0), quick_link(0xa8, 0); }
static void due_ends(Rng &r) { brief_fresh(r), nt_handles(), swift_pieces(r, 0x12f5608, 0x80); }
static void due_sound(Rng &r) {
    brief_fresh(r), rpv_global(0x13412b8) = 0, brief_ref(r, IC_SELF + 0x80, brief_often(r) ? brief_thing(0) : 0, 0, 0), apt_byte(r, BRIEF_THINGS + 0x4d, 1), *arena<U>(BRIEF_THINGS + 0x48) = r.range(0, 2) ? ic_p(AU_A) : 0;
    rpv_global(0x13412fc) = 2, steady_family(AU_A, 2, r.range(0, 2) == 0), rpv_global(0x1305dd8) = (U)r.range(0, 1) * ic_p(AU_B), rpq_table(AU_C, swift_table(0), {AUV(0x10, 7002113, AuUpTo<40>, AuW), AUV(0xc, 7002114, AuAny, AuW)});
    ic_self(0x90) = (U)r.range(-20, 40), ic_self(0x98) = (U)r.range(-9, 9), *arena<U>(0x60) = (U)r.range(0, 20);
}
static void due_robot(Rng &r) { brief_fresh(r), ic_self(0) = ic_p(AU_A), ic_self(4) = (U)r.range(-1, 12), *arena<U>(0x60) = ic_p(AU_B), due_model(AU_B); }
static void due_walk(Rng &r) {
    apt_first(r), *arena<U>(0x60) = (U)r.range(0, 1), ic_self(0xb4) = brief_often(r) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x70) *= (U)(r.range(0, 5) != 0), ic_self(0xbc) *= (U)r.range(0, 1), ic_self(0xc4) = brief_thing((U)r.range(1, 4)), ic_self(0xc0) = brief_thing((U)r.range(1, 4));
    for (U k = 1; k <= 4; k++) apt_byte(r, BRIEF_THINGS + k * 0x200 + 0xd4, 1);
}
static void due_refund(Rng &r) {
    apt_line_pieces(r, 0x12f54e0, 5, 0x374);
    for (U k = 1; k <= 4; k++) apt_byte(r, BRIEF_THINGS + k * 0x200 + 0xd4, 1), rpq_table(BRIEF_THINGS + k * 0x200 + 0x40, swift_table(2), {AUV(0x6c, 7002115, AuUpTo<4000>, AuW, AuW)});
}
static void due_translations(Rng &r) { brief_fresh(r), ic_self(0xdc) *= (U)r.range(0, 1); }
static void __thiscall due_heard(U self, const U *what) { dev_note(0xbe83b0, self), dev_note(0xbe83b0, what[0]), dev_note(0xbe83b0, what[1]), nb_note(0xbe83b0, (const U *)(uintptr_t)what[2]); }
static void due_row(Rng &r) {
    brief_fresh(r), rpv_global(0x13d0634) = 1, ic_self(0x74) = ic_p(AU_A), ic_self(0x78) = (U)r.range(-1, 4), *arena<U>(0x60) = r.range(0, 5) ? brief_thing((U)r.range(0, 3)) : 0;
    for (U k = 0; k < 4; k++) apt_byte(r, AU_A + k * 0xb8, 4), swift_ref(r, AU_A + k * 0xb8, 0x70, brief_often(r) ? brief_thing((U)r.range(0, 3)) : 0, 1, k);
}
static void due_picture(Rng &r) { brief_fresh(r), nt_handles(), ic_self(0x74) = ic_p(AU_A), *arena<U>(AU_A + 0x3c) *= (U)(r.range(0, 3) != 0), due_of(r, IC_SELF, 0x13d0188, 1, 0xf4, 0), quick_link(0x300, 0), *arena<U>(0x60) = ic_p(IC_SELF + 0x300); }
static void due_pictures(Rng &r) {
    brief_fresh(r), ic_self(0xc) = ic_p(AU_A), ic_self(0x10) = (U)r.range(-1, 4), *arena<U>(0x60) = wordy_any();
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = brief_thing(k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0xe4) = wordy_any(), apt_byte(r, BRIEF_THINGS + k * 0x200 + 0xdc, 3), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x100) = ic_p(AU_B + k * 0x10);
}
static void due_wanted(Rng &r) { apt_design(r, 0x3c0), ic_self(0x398) = ic_p(AU_B), ic_self(0x38c) = ic_p(AU_A), ic_self(0x3ec) = (U)r.range(-1, 4), ic_self(0x354) = (U)r.range(2, 4); }
static void due_open_end(Rng &r) { apt_first(r), *arena<U>(0x80) = r.range(0, 5) ? brief_thing((U)r.range(1, 4)) : 0, arena<U>(0x60)[0] = r.next() & (r.range(0, 1) ? ~0xffu : ~0u); }
static void due_terrain(Rng &r) { swift_one(r, 0x13ce3d8, 0x30); }
static void due_ending(Rng &r) { brief_fresh(r), ic_self(0) = wordy_any(), *arena<U>(0x60) = wordy_any(); }
static void due_moves(Rng &r) {
    brief_fresh(r), ic_self(0xdc) = ic_p(AU_A), ic_self(0xe0) = (U)r.range(-1, 4), *arena<U>(0x60) = wordy_any(), ic_self(0x3ec) = ic_p(BRIEF_THINGS);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = ic_p(AU_B + k * 0x20), *arena<U>(AU_B + k * 0x20) = wordy_any(), *arena<float>(AU_B + k * 0x20 + 0xc) = r.real(-9, 9), apt_byte(r, AU_B + k * 0x20 + 0x10, 1);
}
static void due_entry(Rng &r) {
    brief_fresh(r), due_of(r, BRIEF_THINGS + 0x200, 0x13ce628, 1, 0xd0, 0), ic_self(0x20) = ic_p(AU_A), *arena<U>(AU_A + 0xc) *= (U)(r.range(0, 5) != 0), ic_self(0x48) = r.range(0, 1) ? ic_p(AU_B) : 0, *arena<U>(AU_B + 0xcc) = r.range(0, 1) ? ic_p(AU_C) : 0;
    ic_self(0x4c) *= (U)r.range(0, 1), *arena<U>(0x80) = r.range(0, 1) ? ic_p(AU_D) : 0, ic_self(0x50) = r.range(0, 2) ? brief_thing(1) : 0;
    for (U at : {IC_SELF + 0x30, AU_C + 0x4c, AU_D + 0x44, BRIEF_THINGS + 0x40}) *arena<float>(at) = r.real(-9, 9);
}
static void __thiscall due_fewer(U *entries, U many) { h6_note<0x98fe90>((U)(uintptr_t)entries, many), entries[1] = many; }
static void due_entries(Rng &r) {
    brief_fresh(r), rpv_global(0x13417cc) = 0, rpv_global(0x13ce53c) = 1, rpv_global(0x13ce638) = 2, due_of(r, IC_SELF, 0x13ce5ec, 1, 0xac, 6), ic_self(0x104) = ic_p(AU_A), ic_self(0x108) = (U)r.range(1, 4), *arena<U>(0x60) = (U)r.range(0, (int)ic_self(0x108) - 1);
    rpq_table(AU_D, swift_table(0), {AUV(0, 7002116, AuAny, AuW, AuW)}), *arena<U>(AU_D + 0x40) = *arena<U>(AU_D);
    for (U k = 0; k < 4; k++) brief_ref(r, AU_A + k * 0x58 + 0x20, brief_often(r) ? brief_thing(k) : 0, (U)r.range(0, 2), k), *arena<U>(AU_A + k * 0x58 + 0x4c) = r.range(0, 3) ? ic_p(AU_D) : 0, *arena<U>(AU_A + k * 0x58 + 0x50) = r.range(0, 3) ? ic_p(AU_D + 0x40) : 0;
}
static void due_attraction(Rng &r) { swift_one(r, 0x130bbcc, 0xc4), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x1c, 7002117, AuAny, AuW, AuW, AuW)}), apt_byte(r, IC_SELF + 0xd4, 1), rpv_global(0x12f919c) = due_words(r); }
static void due_sorted(Rng &r) { apt_trains(r), arena<U>(0x60)[0] = (U)r.range(0, 3), arena<U>(0x60)[1] = (U)r.range(0, 3); }
static void due_turns(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13064a0, 0, 0x1a4, 0, r.range(0, 1) != 0), due_of(r, IC_SELF, 0x13d0188, 1, 0xf4, 1), apt_byte(r, IC_SELF + 0x184, 5), ic_self(0x64) = (U)r.range(0, 4);
    if (r.range(0, 1)) swift_ref(r, IC_SELF, 0x1a4, 0, 0, 0);
    *arena<float>(0x60) = (float)r.range(0, 8) / 4, *arena<float>(IC_SELF + 0x68) = (float)r.range(0, 800), *arena<float>(IC_SELF + 0x6c) = (float)r.range(0, 8) / 4;
    if (r.range(0, 5) == 0) *arena<float>(0x60) = 1, *arena<float>(IC_SELF + 0x68) = 719 - 360 * (float)(ic_self(0x64) == 1) - 540 * (float)(ic_self(0x64) == 2);   // (just as far as it goes)
}
static void due_sign(Rng &r) {   // (for a part of it, 0xb8 in)
    brief_fresh(r), *arena<U>(0x60) = ic_p(0x70), *arena<U>(AU_A + 0x3c) = due_words(r);
    for (U at : {0x104u, 0x108u, 0x10cu}) ic_self(at) = wordy_any();
    if (r.range(0, 3) == 0) ic_self(0x108) = ic_self(0x104);
}
static void due_slide_end(Rng &r) { swift_one(r, 0x13ce3bc, 0x148); }
static void due_length(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f5638, 0, 0x80, 1), due_of(r, IC_SELF, 0x12f5544, 1, 0x64, 5, true);
    for (U k = 1; k <= 4; k++) *arena<float>(BRIEF_THINGS + k * 0x200 + 0x108) = r.real(-90, 90);
}
static void due_leave(Rng &r) { swift_one(r, 0x12f5544, 0x58, true), *arena<U>(BRIEF_THINGS + 0x70) = (U)r.range(0, 4), *arena<U>(0x60) = (U)r.range(-1, 5), *arena<U>(AU_A + 0x30) = r.next(); }
static void due_beside(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13cea98, 1, 0x70, 0), due_of(r, IC_SELF, 0x13cea98, 1, 0x8c, 1), apt_args(r); }
static void due_chosen(Rng &r) {
    swift_one(r, 0x1310f90, 0x3c), nt_handles(), *arena<U>(0x60) = r.range(0, 1) ? brief_thing(1) : 0, apt_byte(r, IC_SELF + 0x60, 1), ic_self(0x80) = ic_p(AU_B), rpq_table(AU_B, swift_table(0), {AUV(0xf8, 7002118, AuAny, AuW)}), rpv_global(0x1103b6c) = ic_p(BRIEF_THINGS + 0x800);
}
static void due_owner(Rng &r) { swift_one(r, 0x130bbcc, 0x84), nt_handles(), rpq_table(AU_A + 0x40, swift_table(0), {AUV(0x34, 7002119, AuAny, AuW, AuW), AUV(0x40, 7002120, AuAny, AuW)}); }
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_both = [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; };
        const auto given_this = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)); };
        const auto told_this = [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)), 0u; };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto exact = [](void *fn) { *arena<double>(0x68) = (double)((long double(__fastcall *)(void *))fn)(AU_SELF); return 0u; };
        const std::vector<U> places = {0x130bbec, 0x130b5c8};
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, gone = AU(40f730, AuAny, AuW), known = AU(800860, AuAny, AuW), shown = AU(8826f0, AuAny, AuW, AuW), kind = AU(59acc0, AuAny, AuW), owner = AU(b7a5a0, AuAny, AuW), next = AU(b47380, AuAny, AuW, AuW),
                                      lines = AU(59b030, AuMaybe<BRIEF_THINGS + 0x200>, AuW), said = {0x468450, (void *)swift_said}, narrow = {0xbd01c0, (void *)quick_narrowed}, low = {0xcd27d0, (void *)brief_plain}, put = {0xcd23a0, (void *)due_put}, number = {0xcd23d0, (void *)&rh_wrote<0xcd23d0, U>};
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        au_tests({
            {0xb2d3f0, due_greeting, given, {AU(bad230, AuAny, AuW, AuW), AU(b7aad0, AuAny, AuW, AuW), AU(b7e920, AuAny, AuW), owner, next, AUC(4751e0, AuAny), {0xb7e830, (void *)steady_wait}}, {0x13d0680}, 2000},
            {0x7855e0, due_hands, nothing, {AU(783e40, AuAny, AuW, AuW, AuW)}, {0x1342768, 0x1309020}, 2000},
            {0x7853a0, due_hands, says, {APT_LET_GO, AU(7838d0, AuAny, AuW, AuW), AU(7caf00, AuAny, AuW)}, {0x1342768, 0x1309020}, 2000},
            {0x5c7280, due_long, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(U, U, U))fn)(a[0], a[1], a[2]); }, {AU(bc51e0, AuAny, AuX), AU(847530, AuAny, AuW, AuW, AuOutW<2>), AU(bc6ec0, AuUpTo<6>, AuIn<2>), AU(5c6e30, AuMaybe<0>, AuW)}, SWIFT_TRAIN, 3000},
            {0xbaeb30, due_inspected, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(0x100)), 0u; }, wordy_texts({}), places, 2000},
            {0x5a3f50, due_inspected_beside, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)) & 0xff; },
             wordy_texts({AU(532dc0, AuAny, AuW, AuW), {0x559fb0, (void *)due_side}, AU(5c00c0, AuMaybe<BRIEF_THINGS>, AuW)}), {0x130b5c8}, 2000},
            {0x9bd260, due_rows, given, {AU(9bb8e0, AuAny, AuW, AuW), AU(9bb9f0, AuAny, AuW, AuW), AU(6b0990, AuAny, AuW)}, {0x1341524, 0x1341548}, 3000},
            {0xb87450, due_visited, given, {}, {0x130bbec}, 2000},
            {0xa894c0, due_cost, answers, {AU(4bfa20, AuAny, AuW)}, {0x13cde74}, 1000},
            {0x564270, due_riders, given, {AU(50b450, AuAny, AuW, AuW)}, {0x12f50d4}, 3000},
            {0x5636a0, due_riders, answers, {known}, {0x12f50d4}, 1000},
            {0x6b0230, due_skin, given_both, wordy_texts({{0xbd0160, (void *)due_joined}, said, AU(6b01e0, AuAny, AuW, AuW, AuW)}), {}, 1000},
            {0x743e10, due_people, answers, wordy_texts(with(joins, {{0x458150, (void *)&h9d_some_text<0x458150>}, {0x458130, (void *)&h9d_some_text<0x458130>}})), {0x13064a4}, 1000},
            {0x463530, due_smoke, given_both, {{0xbcdfc0, (void *)re_alloc}, AU(462280, AuAt<AU_A>, AuW, AuW, AuW, AuW), known, AU(462b40, AuAny, AuW, AuW, AuW)}, {0x1106e80}, 1000},
            {0x5eed40, due_tried, nothing, {AU(5ec260, AuAt<0x18000>, AuW), AU(5eba30, AuNo, AuW), AU(5f22f0, AuAny, AuW, AuW), AU(5ec2c0, AuAny, AuW), {0x5f17e0, (void *)&steady_same<0x5f17e0>}, AU(5eecb0, AuAny, AuW), AUC(4751e0, AuAny), AU(5ede30, AuAny, AuW), AU(5f21a0, AuAny, AuW, AuW)}, SWIFT_TRAIN, 5000},
            {0x7de330, due_seated, given, {AU(7cd220, AuAny, AuW, AuW, AuW), AU(7dc790, AuAny, AuW, AuW)}, {0x12f4e84}, 3000},
            {0x4c06c0, due_named, given, wordy_texts({put}), {}, 500},
            {0xa7d8a0, due_pool_part, given, {AUC_KEPT(0x4aa760), {0x4aa7e0, (void *)&auc_assigned<0x4aa7e0>}, known, alloc, AU(84cae0, AuFirst, AuW, AuW, AuW, AuW), AU(84b150, AuAny, AuW, AuW)}, {0x130bbec}, 2000},
            {0x4af1f0, due_model_part, given, wordy_texts(with(joins, {AUC_KEPT(0x4aa760), known})), {0x12f4b34}, 1000},
            {0x6e5a80, due_people, given_this, wordy_texts(with(joins, {number, {0x6e5860, (void *)&h9d_some_text<0x6e5860>}})), {0x13064a4}, 500},
            {0x5117e0, due_missing, [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]); }, wordy_texts(with(joins, {{0x403ce0, (void *)due_after}, said})), {}, 1000},
            {0xa85490, [](Rng &r) { swift_one(r, 0x13ce3f8, 0x44); }, answers, {AUC(477870, AuAny), AU(ac2c50, AuAny, AuW)}, {0x13ce3f8}, 1000},
            {0xa51d90, due_title, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(arena<void>(0x70), *arena<U>(0x60)); }, wordy_texts(with(joins, {{0xa51a80, (void *)&rh_writes<0xa51a80>}, narrow, {0x410c90, (void *)due_found}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}})), {}, 1000},
            {0xb70920, due_room, [](void *fn) { *arena<double>(0x68) = (double)((long double(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); return 0u; },
             {AUC(491140, AuAny), AU(b9aae0, AuUpTo<2>, AuW, AuW), {0xb37d00, (void *)due_group}, AU(b53830, AuMaybe<AU_B>, AuW), {0xb53710, (void *)due_animal}}, {0x13cea98}, 6000},
            {0x4b6b90, due_listed, nothing, {AU(4b51e0, AuYes, AuW), AU(59b030, AuAny, AuW), {0x5d4fd0, (void *)&swift_piece<0x5d4fd0, 9>}, {0x4b6760, (void *)due_longer}, AU(4b5060, AuAny, AuW, AuW)}, {0x12f5608, 0x12f5544, 0x12f54e0}, 3000},
            {0x56f5c0, due_station, told_this, {APT_SELDOM, AU(564420, AuAt<AU_A>, AuW), AU(56a530, AuYes, AuW)}, {0x12f5544, 0x12f5638}, 4000},
            {0x4c5340, due_place, [](void *fn) { return ((U(__fastcall *)(void *, void *, U))fn)(arena<void>(0x70), AU_SELF, *arena<U>(0x60)); }, {AU(59e1f0, AuAt<AU_A>, AuW, AuW), AU(59b030, AuAny, AuW), {0x5da220, (void *)due_nearest}}, {0x12f54e0}, 1000},
            {0x4cdf90, due_choice, says, {AU(5a7300, AuMaybe<AU_A>, AuW, AuW)}, {0x12f5544}, 3000},
            {0x5c1890, due_after_piece, exact, {AU(bc4810, AuUpTo<4>, AuW)}, {0x12f5608}, 4000},
            {0xb11270, due_ending, [](void *fn) { return ((U(__stdcall *)(U, U))fn)(*arena<U>(0x60), ic_self(0)); }, wordy_texts({{0xcd5150, (void *)due_differ}}), {}, 500},
            {0x64b400, due_choosing, nothing, {AU(773710, AuAny, AuW, AuW), gone, AU(63a9c0, AuAny, AuW)}, {0x1306920}, 2000},
            {0x72caf0, due_dropped, nothing, {AUC(841750, AuAny), AU(83fc50, AuAny, AuW, AuW), APT_LET_GO}, {0x130b5c8}, 1000},
            {0x5da330, due_ends, nothing, {{0x5d4fd0, (void *)&swift_piece<0x5d4fd0, 9>}, AU(5c5f80, AuAny, AuW, AuW), {0x5d5030, (void *)&swift_piece<0x5d5030, 9>}, AUC_KEPT(0x4e6410)}, SWIFT_TRAIN, 2000},
            {0x985ae0, due_sound, given, {AU(9857e0, AuAny, AuW), AUC(6c1da0, AuAny), AU(6bce00, AuYes, AuW, AuW, AuW, AuW, AuW), AU(984900, AuAt<AU_C>, AuW), AU(593700, AuAny, AuW), AU(9817b0, AuAny, AuW)}, {0x13412b8, 0x13412fc, 0x1305dd8}, 4000},
            {0x581750, due_robot, given, wordy_texts(with(joins, {number, AU(867c80, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)})), {}, 1000},
            {0x500d10, due_walk, given, {AU(4ff730, AuYes, AuW, AuB), AU(59ab70, AuAny, AuW, AuW)}, SWIFT_TRAIN, 4000},
            {0x5a38d0, due_refund, answers, {lines, {0x5d4f10, (void *)&swift_piece<0x5d4f10, 9>}, {0x5d4f70, (void *)&swift_piece<0x5d4f70, 9>}, {0x5d4970, (void *)&swift_piece<0x5d4970, 4>}}, {0x12f5608, 0x12f54e0}, 4000},
            {0x66cce0, due_translations, nothing, wordy_texts(with(joins, {{0x66bbb0, (void *)&due_name<0x66bbb0>}, {0xbe83b0, (void *)due_heard}, AU(66b360, AuAny, AuW)})), {}, 500},
            {0xb9f630, due_row, answers_of, {known}, {0x13d0634}, 3000},
            {0xb88110, due_picture, says_of, {AU(8055c0, AuAny, AuW, AuW), {0x805700, (void *)nt_handle}, AU(b87eb0, AuAny, AuW), AU(b85d90, AuAny, AuW, AuW, AuW)}, {0x13d0188}, 1000},
            {0x9acf50, due_pictures, answers_of, with({{0xbce970, (void *)due_compared}}, wordy_texts({low})), {}, 2000},
            {0x4b2510, due_wanted, given_both, {AU(4b0190, AuAny, AuW, AuW, AuW), AU(4b1d60, AuYes, AuW, AuW, AuW), AU(869950, AuAny, AuW, AuW, AuW)}, places, 1000},
            {0x5d9bd0, due_open_end, given_both, {{0x5d4f10, (void *)&steady_same<0x5d4f10>}, {0x5d4f70, (void *)&steady_same<0x5d4f70>}, AU(5c1ee0, AuAny, AuW, AuW, AuW)}, SWIFT_TRAIN, 3000},
            {0xa9fe50, due_terrain, nothing, {AU(abc2b0, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x13ce3d8}, 1000},
            {0x402550, due_ending, says_of, with({{0xbce970, (void *)apt_compared}}, wordy_texts({low, {0xbd0810, (void *)due_part}})), {}, 2000},
            {0x750190, due_moves, says_of, with({{0xbce970, (void *)due_compared}}, wordy_texts({low, AU(7469d0, AuAny, AuW), AU(750350, AuAny, AuW, AuW, AuW), AU(7455f0, AuAny, AuW, AuW, AuW), AU(74e710, AuAny, AuW, AuW)})), {}, 3000},
            {0x98bad0, due_entry, exact, {{0xadb340, (void *)&steady_same<0xadb340>}}, {0x13ce628}, 4000},
            {0x991430, due_entries, given, {AU(9d5970, AuAny, AuW), AU(98ab20, AuAny, AuW, AuW), {0x98fe90, (void *)due_fewer}, AU(af11a0, AuFloat, AuW), AU(98bad0, AuFloat, AuW)}, {0x13417cc, 0x13ce53c, 0x13ce638, 0x13ce5ec}, 4000},
            {0x84a750, due_attraction, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x70), *arena<U>(0x60)); }, wordy_texts({}), {0x130bbcc, 0x12f919c}, 1000},
            {0x5d5a40, due_sorted, given_both, {AU(5d48d0, AuAny, AuW), kind, {0x5a7300, (void *)apt_train}, AU(565850, AuUpTo<2>, AuW, AuW)}, {0x12f54e0, 0x12f537c}, 6000},
            {0xb8f420, due_turns, given, {AU(b8d9c0, AuAny, AuW), AU(b894e0, AuAny, AuW, AuW)}, {0x13064a0, 0x13d0188}, 6000},
            {0xb3b480, due_sign, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF + 0xb8), *arena<U>(0x60)); }, wordy_texts({put, AU(b44ef0, AuAt<AU_A>, AuW), {0xb38560, (void *)&due_name<0xb38560>}, AU(cd28c0, AuAny, AuW), AU(cd29f0, AuAny, AuW)}), {}, 1000},
            {0xabe230, apt_moved, nothing, {AU(ab5d30, AuAny, AuW)}, {0x13ce3bc}, 1000},
            {0xaa8e30, due_slide_end, nothing, {AU(ab57a0, AuAny, AuW, AuW), gone, AU(5bc610, AuAny, AuW)}, {0x13ce3bc}, 1000},
            {0x59ba50, due_length, exact, {AU(bb4280, AuAny, AuW), {0xbb3e70, (void *)&au_this<0xbb3e70, AuAt<AU_A>, AuW>}, {0x5d49d0, (void *)&apt_line<0x5d49d0>}}, {0x12f5638, 0x12f5544}, 3000},
            {0x569c60, due_leave, says_of, {AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_A>, AuW), AU(5636a0, AuUpTo<5>, AuW)}, {0x12f5544}, 3000},
            {0xb539b0, due_beside, given_both, {AU(b53a70, AuAny, AuW, AuW, AuW, AuW)}, {0x13cea98}, 1000},
            {0x9a7840, due_chosen, given, {AU(880f60, AuAny, AuW), APT_KEPT(0x532a80), shown, AU(83f800, AuAny, AuW, AuW, AuW), AU(839660, AuAny, AuW, AuW)}, {0x1310f90, 0x1103b6c}, 3000},
            {0x84b150, due_owner, given, {APT_KEPT(0x8487c0)}, {0x130bbcc}, 1000},
        });
    }
#endif
