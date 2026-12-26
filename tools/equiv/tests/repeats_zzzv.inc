// And fifty more functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzv.cpp).
#if EQUIV_PART == 1
static void __fastcall keen_gone(U at) { dev_note(0x40f730, at >= ic_p(0) && at < ic_p(0x20000) ? at : 1); }   // (one on the stack is just that)
static void keen_family(U at, U first, U second, bool is_first, bool is_second) { steady_family(at, first, is_first), arena<U>(at)[0x10 + second] = is_second ? ic_p(at + 0x60) : 0; }   // (its part 0x30 in)
static void keen_slot(U at, U k) { quick_link(at - IC_SELF, k), *arena<U>(at + 4) = ic_p(0x1c040); }
// what takes texts
static U __thiscall keen_found(U **text, U **what, U from) { return nb_note(0xbcee60, *text), nb_note(0xbcee61, *what), dev_note(0xbcee60, from), dev_next() % 2 ? dev_next() % 5 : ~0u; }
template <U AT> static U __thiscall keen_told(U self, U **text) { return dev_note(AT, self), nb_note(AT, *text), dev_next(); }
template <U AT> static U __thiscall keen_told_bytes(U self, U **text) { return dev_note(AT, self), re_note_bytes(AT, *text), dev_next(); }
template <U AT> static U *__thiscall keen_ref(U *ref, U **name, U table, U one) { return re_note_bytes(AT, *name), dev_note(AT, table), dev_note(AT, one), ref[0] = dev_next(), ref[2] = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0, ref; }
static U *__thiscall keen_ref_called(U *ref, const char *name, U table, U one) { return ra_letters(0x4040f0, name), dev_note(0x4040f0, table), dev_note(0x4040f0, one), ref[0] = dev_next(), ref[2] = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0, ref; }

static U *__fastcall keen_gates_of(U self) { return dev_note(0xbb5190, self), arena<U>(AU_A); }
static void keen_gate(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x130bbec, 1, 0x1e8, 0, true), rpv_global(0x130b5c8) = 1, swift_ref(r, BRIEF_THINGS, 0xa8, brief_thing(1), 1, 1), *arena<U>(0x60) = (U)r.range(0, 3);
    apt_set(AU_A, (uint8_t)(r.range(0, 5) ? 0xb : r.range(0, 20)));
    for (U k = 0; k < 4; k++) apt_byte(r, IC_SELF + 0x1ac + k * 8, 1), *arena<float>(IC_SELF + 0x1a8 + k * 8) = (float)r.range(-1, 1);
}
static void keen_dropped(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1309020) = 0, rpv_global(0x130abd4) = 1, rpv_global(0x10ffa08) = 2, swift_ref(r, IC_SELF, 0x118, brief_often(r) ? brief_thing(0) : 0);
    keen_family(BRIEF_THINGS, 1, 2, r.range(0, 4) == 0, r.range(0, 4) == 0), *arena<U>(AU_B + 8) = ic_p(AU_C), keen_slot(AU_C, 0), apt_args(r);
}
static void keen_owner(Rng &r) {
    brief_fresh(r), rpv_global(0x130b530) = 1, rpv_global(0x130b540) = 0, swift_ref(r, IC_SELF, 0xf0, r.range(0, 5) ? 0 : brief_thing(6), 1, 8);
    for (U k = 0; k < 4; k++) {
        const U at = BRIEF_THINGS + k * 0x200;
        swift_ref(r, IC_SELF, 0x80 + k * 0x1c, r.range(0, 3) ? brief_thing(k) : 0, 0, k), swift_ref(r, at, 0xf0, r.range(0, 2) ? brief_thing((U)(r.range(0, 5) ? 4 : 5)) : 0, 1, 4 + k), *arena<U>(at + 0x100) = (U)r.range(0, 5);
    }
    for (U k = 4; k < 6; k++) rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002130, AuAny, AuW, AuW)});
}
static void keen_ride_window(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x130654c, 1, 0x11c, 0), rpv_global(0x133a380) = r.next(), ic_self(0x144) = wordy_any(), ic_self(0x1ec) = r.range(0, 1) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(0), {AUV(0, 7002131, AuAny, AuW, AuW)});
    for (U at : {0x94u, 0xdcu}) if (r.range(0, 1)) ic_self(at) = ~0u;
    if (r.range(0, 3) == 0) ic_self(0xa4) = 0;
}
static void __stdcall keen_each_ended(U items, U size, U many, U by) { h6_note<0xddcf39>(items, size, many, by); }
static void __thiscall keen_glyph(U self, U **name, U picture, U i) { h6_note<0x640a90>(self, picture, i), nb_note(0x640a90, *name); }
static void keen_glyphs(Rng &r) { brief_fresh(r), ic_self(0x64) = r.range(0, 1) ? ic_p(AU_B) : 0, *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A + 0xc) = (U)r.range(0, 7), *arena<U>(AU_A + 0x10) = (U)r.range(0, 7); }
static void __thiscall keen_none(U *ref, U from) { dev_note(0x5330a0, from), ref[0] = 1, ref[1] = 2; }
static void __thiscall keen_given(U slot, const U *ref) { h6_note<0x532a80>(slot, ref[0], ref[1]); }
static void keen_design_window(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x1310f90, 1, 0x118, 0), quick_link(0xe0, 0); }
static void keen_place(Rng &r) {
    brief_fresh(r), rpv_global(0x130b5c8) = 1, swift_ref(r, BRIEF_THINGS, 0xa8, brief_thing(1), 1, 1), *arena<U>(BRIEF_THINGS + 0x284) = ic_p(AU_B), due_model(AU_B), arena<U>(0x60)[0] = (U)r.range(-1, 3), arena<U>(0x60)[1] = ic_p(0x100 + 0x1000);
    *arena<U>(0x80) = brief_often(r) ? brief_thing(0) : 0, rpq_table(IC_SELF, swift_table(0), {AUV(0x138, 7002132, AuUpTo<5>, AuW)});
}
static void keen_marked(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x130bbec, 1, 0x200, 0, true), rpv_global(0x130b5c8) = 1, swift_ref(r, BRIEF_THINGS, 0xa8, brief_thing(1), 1, 1), *arena<U>(BRIEF_THINGS + 0x284) = ic_p(AU_B), due_model(AU_B);
    ic_self(0x1b8) = ic_p(AU_A), ic_self(0x1bc) = (U)r.range(-1, 5), arena<U>(0x60)[0] = ic_p(0x1100), arena<U>(0x60)[1] = (U)r.range(0, 4);
}
static U **__stdcall keen_column(U **to, U what) { return dev_note(0xcc91a0, what), *to = (U *)(uintptr_t)wordy_any(), to; }
static void keen_columns(Rng &r) { brief_fresh(r), ic_self(0xc) = (U)r.range(-1, 5), arena<U>(0x60)[1] = (U)r.range(-1, 2); }
static void keen_scenario(Rng &r) { brief_fresh(r), rpv_global(0x13428dc) = r.range(0, 4) ? ic_p(AU_A) : 0, rpv_global(0x134292c) = (U)(r.range(0, 4) != 0), *arena<U>(AU_A + 0x248) = (U)r.range(-1, 40); }
static void keen_invention(Rng &r) { brief_fresh(r), ic_self(0x88) = wordy_any(); }
static void keen_group(Rng &r) { swift_one(r, 0x1341524, 0x124); }
static void __thiscall keen_moved(U *to, const U *from) { h6_note<0xae1620>((U)(uintptr_t)to, (U)(uintptr_t)from), to[0] = from[0]; }
static void __thiscall keen_fewer(U *all, U many) { h6_note<0xae4fe0>((U)(uintptr_t)all, many), all[1] = many; }
static void keen_unused(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce570) = 1, ic_self(0) = ic_p(AU_A), ic_self(4) = (U)r.range(-1, 4), due_list(r, AU_A, 1, 4, 0);
    for (U k = 0; k < 4; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x78) = (U)r.range(-1, 2), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002133, AuAny, AuW, AuW)});
}
static void keen_sign(Rng &r) { brief_fresh(r), *arena<U>(AU_A + 0x84) = brief_often(r) ? ic_p(AU_B) : 0, ic_self(0x58) = (U)r.range(0, 2), ic_self(0x5c) = wordy_any(); }
static void keen_player(Rng &r) {
    brief_fresh(r), nt_handles(), brief_ref(r, IC_SELF + 0x74, r.range(0, 2) ? 0 : brief_thing(1), 0, 1), due_of(r, IC_SELF, 0x1306154, 1, 0x98, 0), rpv_global(0x130abd4) = 0, quick_link(0x70, 0), ic_self(0xc8) = (U)r.range(-1, 3);
    if (r.range(0, 1)) *arena<U>(BRIEF_THINGS + 0x5a0) = 0;
}
static void keen_team(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x1306154) = 1, rpv_global(0x130abd4) = 0, brief_ref(r, IC_SELF + 0x74, r.range(0, 1) ? 0 : brief_thing(1), 0, 1), swift_ref(r, IC_SELF, 0x98, r.range(0, 3) ? 0 : brief_thing(0), 1, 0); }
static U __thiscall keen_on_side(U self, U i, U row, U place) { return h6_note<0x6e9a40>(self, i, row, place), dev_next() % 3 ? 0 : brief_thing(1 + dev_next() % 3); }
static void keen_take_over(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x1306154, 1, 0x98, 0), rpv_global(0x1306124) = 2, ic_self(0x44) = (U)r.range(-1, 3), apt_byte(r, IC_SELF + 0x6c, 1);
    for (U k = 1; k < 4; k++) {
        const U at = BRIEF_THINGS + k * 0x200, its = at + 0x30;
        steady_family(at, 2, brief_often(r)), swift_ref(r, its, 0x98, r.range(0, 1) ? brief_thing(4) : 0, 1, k), quick_link(its + 0x84 - IC_SELF, k), apt_set(its + 0x6c, (uint8_t)(*arena<uint8_t>(IC_SELF + 0x6c) + (r.range(0, 2) == 0)));
        *arena<U>(its + 0xa0) = r.range(0, 1) ? ic_p(AU_A) : 0;
    }
    rpq_table(AU_A, swift_table(0), {AUV(0, 7002134, AuAny, AuW, AuW)});
}
static void keen_side(Rng &r) { brief_fresh(r), rpv_global(0x130abd8) = r.next(), *arena<U>(AU_A + 0x1c) = re_text(re_one_of(RE_WORDS))[3]; }
static void keen_folder(Rng &r) { brief_fresh(r), ic_self(0x6b4) = wordy_any(), ic_self(0x6b8) = wordy_any(); }
static void keen_joined(Rng &r) {   // (not around)
    apt_first(r), swift_ref(r, BRIEF_THINGS + 0x800, 0x16c, 0, 1, 4), swift_ref(r, BRIEF_THINGS + 0x200, 0x188, 0, 1, 5);
    arena<U>(0x60)[1] = arena<U>(0x60)[0], arena<U>(0x60)[0] = (U)r.range(0, 1), arena<U>(0x60)[2] = (U)r.range(0, 1);
}
static void keen_turned(Rng &r) {
    apt_first(r), nt_handles(), swift_shapes(r), rpq_table(IC_SELF + 0x40, swift_table(2), {{0x94, (void *)swift_shape}}), *arena<U>(0x60) = (U)r.range(0, 1), apt_byte(r, IC_SELF + 0x190, 1);
    for (U at : {0x16cu, 0x188u}) swift_ref(r, IC_SELF, at, brief_often(r) ? brief_thing(5) : 0, 1, 9 + (at > 0x170));
}
static void keen_between(Rng &r) { apt_first(r), arena<U>(0x60)[1] = brief_thing((U)r.range(1, 4)), arena<U>(0x60)[0] = r.next(); }
static void keen_forgotten(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f5608) = 1, rpv_global(0x130b5c8) = 0, brief_ref(r, IC_SELF + 0x2a8, brief_often(r) ? brief_thing(0) : 0, 1, 0), quick_link(0x2a4, 0), swift_ref(r, BRIEF_THINGS, 0xa8, brief_often(r) ? brief_thing(1) : 0, 0, 1);
    if (r.range(0, 3) == 0 && *arena<U>(BRIEF_REFS + 0xc)) *arena<U>(BRIEF_REFS + 0x34) = 0;   // (of another kind)
}
template <U ONE, U TWO> static void keen_from(Rng &r) { brief_fresh(r), nt_handles(), keen_slot(IC_SELF + ONE, 0), keen_slot(IC_SELF + TWO, 1), apt_args(r), rpq_table(IC_SELF, swift_table(0), {AUV(0x1c, 7002135, AuAny, AuW)}); }
static void keen_shut(Rng &r) { swift_one(r, 0x1341354, 0x48), nt_handles(), rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(AU_B) : 0, ic_self(0x204) = r.range(0, 1) ? ic_p(AU_B + 0x200) : r.next(), apt_byte(r, IC_SELF + 0x208, 1); }
static void __thiscall keen_set(U self, U what, const U *to) {
    h6_note<0x4377e0>(self, what & 0xffff);
    for (U i = 0; i < ((what & 0xff) == 5 ? 1u : 4u); i++) dev_note(0x4377e0, to[i]);
}
static void keen_sky(Rng &r) { brief_fresh(r), rpv_global(0x1341868) = r.next(), rpv_global(0x13d3184) = (U)r.range(0, 2), rpv_global(0x13d0e04) = r.next(); }
static void keen_camera(Rng &r) { swift_one(r, 0x12f5300, 0x70), *arena<float>(IC_SELF + 0x98) = r.real(-9, 9), *arena<float>(0x60) = r.real(0, 1), ic_self(0xc4) = (U)r.range(4, 6); }
static void __thiscall keen_more(U *all, U many) { h6_note<0x461260>((U)(uintptr_t)all, many), all[1] = many; }
static U *__thiscall keen_refers(U *ref, U object) { return dev_note(0x460c00, object), ref[0] = 5, ref[1] = object, ref; }
static void __thiscall keen_assigned(U *slot, const U *ref) { h6_note<0x4603c0>((U)(uintptr_t)slot, ref[0], ref[1]), slot[5] = ic_p(AU_D), *(uint8_t *)&slot[6] = 1; }
static void keen_smoke(Rng &r) {
    brief_fresh(r), rpv_global(0x1106e4c) = 1, ic_self(0x48) = ic_p(AU_A), ic_self(0x4c) = (U)r.range(0, 4), ic_self(0x50) = ic_p(AU_B), due_list(r, AU_A, 1, 4, 0), due_list(r, AU_B, 1, 7, 4);
    arena<U>(0x60)[0] = (U)r.range(-2, 3), arena<U>(0x60)[1] = (U)r.range(-1, 7);
}
static void keen_terrain(Rng &r) { brief_fresh(r), rpv_global(0x13ce3d8) = 1, ic_self(0x24) = ic_p(AU_A), ic_self(0x28) = (U)r.range(-1, 4), due_list(r, AU_A, 1, 4, 0); }
static void keen_circuit(Rng &r) {
    swift_one(r, 0x12f5544, 0x64), apt_byte(r, IC_SELF + 0xd8, 0), apt_set(IC_SELF + 0xd8, (uint8_t)(r.range(0, 4) == 0)), ic_self(0xb8) = ic_p(AU_A);
    const U many = (U)r.range(0, 4);
    for (U k = 0; k < 3; k++) arena<U>(0x60)[k] = (U)r.range(0, 1);
    for (U k = 0; k <= many; k++) *arena<U>(AU_A + k * 0x10) = k < many ? ic_p(AU_A + k * 0x10 + 0x10) : 0, *arena<U>(AU_A + k * 0x10 + 8) = ic_p(AU_C + k * 0x10), rpq_table(AU_C + k * 0x10, swift_table(0), {AUV(0, 7002136, AuAny, AuW, AuW), AUV(4, 7002137, AuAny, AuW, AuW), AUV(8, 7002138, AuAny, AuW, AuW)});
}
static void keen_round(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5638, 0, 0x80, 1), due_of(r, IC_SELF, 0x12f5544, 1, 0x64, 5), apt_byte(r, IC_SELF + 0xb4, 1), *arena<U>(AU_A + 0x30) = r.next(); }
static void keen_clothes(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13070dc) = 1, apt_byte(r, IC_SELF + 0xe49, 1), *arena<U>(0x60) = (U)r.range(-1, 2);
    for (U k = 0; k < 5; k++) brief_ref(r, IC_SELF + 0xe58 + k * 0x1c, brief_often(r) ? brief_thing(k) : 0, 1, k), quick_link(0xe54 + k * 0x1c, k);
    for (U k = 0; k < 3; k++) ic_self(0xd94 + k * 0x10) = ic_p(AU_A), ic_self(0xd9c + k * 0x10) = (U)r.range(-1, 4);
    due_list(r, AU_A, 1, 4, 5);
}
static U *__thiscall keen_sound(U *self, U **name, U how) { return re_note_bytes(0xbd15a0, *name), h6_note<0xbd15a0>((U)(uintptr_t)self, how), self[1] = dev_next(), self; }
static void keen_called(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = r.range(0, 3) ? ic_p(AU_A) : 0, due_letters(AU_A, re_one_of(RE_WORDS)); }
static void keen_choice(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = r.range(0, 5) ? 0x13 : (U)r.range(0, 0x20), ic_self(0x100) = ic_p(AU_A), *arena<U>(AU_A + 0x278) = (U)r.range(0, 3), ic_self(0xd4) *= (U)(r.range(0, 4) != 0), *arena<U>(AU_C + 0xa8) = ic_p(AU_D);
    for (U k = 0; k < 3; k++) *arena<U>(AU_D + k * 4) = ic_p(0x70 + k * 4), *arena<U>(0x70 + k * 4) = wordy_any();
}
static void __thiscall keen_nearest(U line, U part, U a, float *to, U b, U c, U d, U e, U f, U g, U h, U i) {
    h6_note<0x5da220>(line, part, a, b, c, d, e, f, g, h, i), dev_note(0x5da220, h6_v(to[3])), dev_note(0x5da220, h6_v(to[16]));
    for (U k = 0; k < 3; k++) to[k] = rpx_float();
    for (U k = 4; k < 16; k++)
        if (k % 4 < 3) dev_note(0x5da221, h6_v(to[k])), to[k] = rpx_float();
}
static void keen_kinds(Rng &r) { brief_fresh(r), *arena<U>(0x60) = wordy_any(); }
static U __thiscall keen_said(U self, const U *what) { return h6_note<0x7002121>(self, what[0]), nb_note(0x7002121, (const U *)(uintptr_t)what[1]), dev_next(); }
static void keen_thought(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(0x70), *arena<U>(0x70) = wordy_any(), ic_self(0x6c) = r.range(0, 1) ? wordy_any() : *arena<U>(0x70), rpq_table(IC_SELF + 0x40, swift_table(0), {{0x80, (void *)keen_said}}); }
static void keen_replaced(Rng &r) { brief_fresh(r), *arena<U>(0x70) = wordy_any(), *arena<U>(0x60) = wordy_any(), *arena<U>(0x64) = wordy_any(); }
static void keen_chosen(Rng &r) { brief_fresh(r), ic_self(0x18c) = ic_p(AU_A), ic_self(0x190) = (U)r.range(-1, 4), ic_self(0x2d0) = (U)r.range(0, 3), *arena<U>(0x60) = ic_p(0x70); for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = wordy_any(); }
static void keen_riders(Rng &r) {
    brief_fresh(r), rpv_global(0x12f50d4) = 1, ic_self(0xc0) = ic_p(AU_A), ic_self(0xc4) = (U)r.range(-1, 4), apt_args(r);
    for (U k = 0; k < 4; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, brief_thing(k), 1, k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0x30, 7002139, AuUpTo<2>, AuW, AuW, AuW)});
}
static void keen_sits(Rng &r) {
    static const U DOES[] = {7, 7, 0xa, 0xa, 8}, STEPS[] = {5, 5, 1, 1, 0, 2};
    swift_one(r, 0x12f4e84, 0x2d0), rpv_global(0x12f51b4) = 1, rpv_global(0x13cde74) = 2, keen_family(AU_A, 1, 2, r.range(0, 1) != 0, r.range(0, 2) == 0), ic_self(0x1c0) = ic_p(AU_B), *arena<U>(AU_B + 0xc) = r.range(0, 5) ? ic_p(AU_A) : 0;
    arena<U>(0x60)[1] = r.range(0, 9) ? ic_p(AU_A) : 0, ic_self(0x190) = DOES[r.range(0, 4)], ic_self(0x194) = STEPS[r.range(0, 5)];
}
static U __thiscall keen_child(U folders, U **path) { return dev_note(0xbe84f0, folders), re_note_bytes(0xbe84f0, *path), dev_next() % 2 ? brief_thing(dev_next() % 4) : 0; }
static U __thiscall keen_usual(U folders, U **path) { return dev_note(0xbe82b0, folders), re_note_bytes(0xbe82b0, *path), dev_next() % 2 ? brief_thing(dev_next() % 4) : 0; }
static U __fastcall keen_differs(U **one, U **other) { return re_note_bytes(0xc167c0, *one), re_note_bytes(0xc167c1, *other), dev_next() % 2; }
static U **__thiscall keen_part(U **text, U **to, U from, U many) { return re_note_bytes(0xbd0e90, *text), h6_note<0xbd0e90>(from, many), *to = re_text(re_one_of(RE_WORDS), true), to; }
static void keen_path(Rng &r) {
    brief_fresh(r), *arena<U>(0x70) = wordy_text(re_one_of(RE_WORDS), true);
    for (U k = 0; k < 5; k++) {
        const U at = k < 4 ? BRIEF_THINGS + k * 0x200 : IC_SELF, lock = AU_A + k * 0x10;
        *arena<U>(at + 0x14) = wordy_text(re_one_of(RE_WORDS), true), *arena<U>(at + 0x18) = ic_p(lock), rpq_table(lock, swift_table(0), {AUV(4, 7002140, AuAny, AuW), AUV(8, 7002141, AuAny, AuW)});
    }
}
static U __thiscall keen_next(U park, U thing) { return h6_note<0x4cce80>(park, thing), dev_next() % 4 ? brief_thing(dev_next() % 4) : 0; }
static void keen_alike(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5494) = 2, rpv_global(0x12f4e4c) = ic_p(AU_A), *arena<U>(AU_A + 0x64) = ic_p(AU_B), *arena<U>(AU_B) *= (U)(r.range(0, 5) != 0), *arena<U>(AU_B + 8) = brief_thing(0), ic_self(0x100) *= (U)r.range(0, 1), *arena<U>(0x60) = (U)r.range(0, 1);
    for (U k = 0; k < 4; k++) steady_family(BRIEF_THINGS + k * 0x200, 2, r.range(0, 5) != 0), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x1f8) = (U)r.range(0, 1);
    swift_ref(r, IC_SELF, 0xf4, brief_thing((U)r.range(0, 3)) + 0x30, 2, 0);
}
static void __thiscall keen_picture(U self, U **name, U how, U one) { h6_note<0x617eb0>(self, how, one), nb_note(0x617eb0, *name); }
static void __thiscall keen_loaded(U self, U **name, U **path) { dev_note(0x496a40, self), re_note_bytes(0x496a40, *name), re_note_bytes(0x496a41, *path); }
static void keen_shown(Rng &r) {
    brief_fresh(r), ic_self(0xcc) = brief_often(r) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x64) = brief_often(r) ? ic_p(AU_B) : 0, due_letters(AU_B, re_one_of(RE_WORDS)), ic_self(0xe0) = (U)(r.range(0, 4) == 0), ic_self(0xe4) = (U)r.range(-2, 1), ic_self(0xb8) = wordy_any(), rpv_global(0x12f5770) = r.next();
    rpq_table(IC_SELF + 0x44, swift_table(0), {{8, (void *)&due_name<0x7002142>}});
}
static void keen_fence(Rng &r) {
    brief_fresh(r), rpv_global(0x13d05fc) = 1, ic_self(0) = ic_p(AU_A), ic_self(8) = (U)r.range(-1, 4), arena<U>(0x60)[0] = ic_p(0x70), arena<float>(0x60)[1] = (float)r.range(0, 5);
    for (U k = 0; k < 4; k++) brief_ref(r, AU_C, brief_thing(k), 1, k), *arena<U>(AU_A + k * 0x14 + 4) = ic_p(BRIEF_REFS + k * 0x40), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x50) = ic_p(AU_D + k * 0x60), *arena<U>(AU_D + k * 0x60 + 4) = re_text(re_one_of(RE_WORDS))[3], *arena<float>(AU_D + k * 0x60 + 0x50) = (float)r.range(-2, 9);
}
static void keen_person(Rng &r) { brief_fresh(r), rpv_global(0x1309020) = 1, brief_ref(r, IC_SELF + 0x74, r.range(0, 1) ? brief_thing(0) : 0, 1, 0), ic_self(0x84) = wordy_any(), ic_self(0x88) = wordy_any(), *arena<U>(0x60) = ic_p(0x70); }
static void keen_moves(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x130b5c8, 1, 0xa8, 0), *arena<U>(BRIEF_THINGS + 0x84) = brief_often(r) ? ic_p(0x10a00) : 0, swift_shapes(r), rpq_table(IC_SELF + 0x40, swift_table(2), {{0x94, (void *)swift_shape}}), *arena<U>(AU_A + 0xe4) = (U)r.range(1, 2);
    const bool are_nine = !(*arena<U>(AU_A + 0x18) & 0x400000) || *arena<U>(AU_A + 0xe4) == 1;
    ic_self(0x220) = (U)r.range(-1, 1), ic_self(0x21c) = (U)r.range(0, are_nine ? 10 : 4);
    for (U k = 0; k < 9; k++) *arena<U>(AU_A + 0x8c + k * 4) = (U)r.range(-1, 5), *arena<U>(AU_B + k * 4) = (U)r.range(-1, 5);
    if (!are_nine) *arena<U>(AU_A + 0x8c) = (U)r.range(0, 4), *arena<U>(AU_A + 0x90) = ic_p(AU_B);
}
static void keen_typed(Rng &r) {
    brief_fresh(r), apt_byte(r, IC_SELF + 0xe8, 1), rpv_global(0x12f80d4) = r.range(0, 1) ? ic_p(AU_B) : 0, ic_self(0xe4) = ic_p(AU_C), *arena<U>(AU_C + 0x114) = wordy_any(), ic_self(0x3c) = r.range(0, 1) ? ic_p(AU_B) : 0;
    rpq_table(AU_B, swift_table(0), {AUV(0, 7002143, AuAny, AuW, AuW), AUV(0xec, 7002144, AuAny, AuW, AuW)});
}
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_both = [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; };
        const auto given_three = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_both = [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]); };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto says_both = [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]) & 0xff; };
        const auto writes = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x70)); };
        const std::vector<U> places = {0x130bbec, 0x130b5c8};
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)keen_gone}, number = {0xcd23d0, (void *)&rh_wrote<0xcd23d0, U>}, narrow = {0xbd01c0, (void *)quick_narrowed}, put = {0xcd23a0, (void *)due_put},
                                      ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, ref_by = {0x410c90, (void *)&keen_ref<0x410c90>}, handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW), no_handle = {0x805750, (void *)ra_no_handle}, state = AU(7cd220, AuAny, AuW, AuW, AuW),
                                      with_wide = {0x4420e0, (void *)apt_with_wide}, team_told = AU(6f22f0, AuAny, AuW), told = AU(6b0990, AuAny, AuW), move_ends = AU(865580, AuAny, AuW, AuW, AuW), move_starts = AU(869890, AuAny, AuW, AuW, AuW), kind = AU(bb4280, AuAny, AuW), flags = AU(bb3e70, AuAt<AU_A>, AuW);
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        au_tests({
            {0x586880, keen_gate, says_of, {{0xbb5190, (void *)keen_gates_of}, move_ends, move_starts}, places, 2000},
            {0x586750, keen_gate, says_of, {{0xbb5190, (void *)keen_gates_of}, move_ends, move_starts}, places, 2000},
            {0x784970, keen_dropped, given, {AU(7847b0, AuMaybe<AU_B>, AuW, AuW), AU(40a890, AuAny, AuW), let_go, no_handle, gone, AUC(bce000, AuAny, AuW)}, {0x1309020, 0x130abd4, 0x10ffa08}, 2000},
            {0x822db0, keen_owner, nothing, {AU(821ae0, AuAny, AuW, AuW, AuW), AU(822cb0, AuAny, AuW)}, {0x130b530, 0x130b540}, 4000},
            {0x8b8940, keen_ride_window, nothing, wordy_texts({AU(8b6730, AuAny, AuW), AU(cdede0, AuAny, AuW, AuW), AU(94ef60, AuAny, AuW, AuW), AU(763380, AuAny, AuW), AU(94eeb0, AuAny, AuW, AuW, AuW), gone, AU(63ab90, AuAny, AuW), AU(cd2b50, AuAny, AuW), AU(833c50, AuAny, AuW)}), {0x130654c, 0x133a380}, 1000},
            {0x640b20, keen_glyphs, given, wordy_texts(with(joins, {number, narrow, ref_by, {0x403e50, (void *)&keen_ref<0x403e50>}, ref_gone, {0x640a90, (void *)keen_glyph}, {0xddcf39, (void *)keen_each_ended}})), {}, 1000},
            {0x72dd90, keen_design_window, nothing, {AU(42e8b0, AuAny, AuW), AU(880f60, AuAny, AuW), {0x5330a0, (void *)keen_none}, {0x532a80, (void *)keen_given}, gone, AU(72d2d0, AuAny, AuW), AU(72d750, AuAny, AuW)}, {0x1310f90}, 1000},
            {0x5351e0, keen_place, says_both, wordy_texts({AU(532e30, AuAny, AuW, AuW), {0x558f80, (void *)&steady_same<0x558f80>}}), {0x130b5c8}, 2000},
            {0x592980, keen_marked, given_both, {}, places, 1000},
            {0xcc94e0, keen_columns, answers_both, wordy_texts({{0xcc91a0, (void *)keen_column}, {0xbcee60, (void *)keen_found}}), {}, 2000},
            {0xa41620, keen_scenario, [](void *fn) { return ((U(__fastcall *)(void *))fn)(arena<void>(0x70)); }, wordy_texts(with(joins, {{0xa415f0, (void *)&rh_wrote<0xa415f0, U>}, narrow, ref_by, ref_gone})), {0x13428dc, 0x134292c}, 1000},
            {0x9823e0, keen_invention, writes, wordy_texts(with(joins, {narrow, ref_by, ref_gone})), {}, 500},
            {0x9c1870, keen_group, writes, wordy_texts({{0x9c7b00, (void *)&due_name<0x9c7b00>}}), {0x1341524}, 500},
            {0xae5d40, keen_unused, nothing, {{0xae1620, (void *)keen_moved}, {0xae4fe0, (void *)keen_fewer}}, {0x13ce570}, 3000},
            {0x88c4c0, keen_sign, nothing, wordy_texts({AU(833850, AuAt<AU_A>, AuW), {0x862f00, (void *)&keen_told<0x862f00>}, {0x4040f0, (void *)keen_ref_called}, ref_gone}), {}, 1000},
            {0x6f7330, keen_player, nothing, {AUF(7f95b0, AuMaybe<BRIEF_THINGS + 0x400>, AuB, AuW), AU(6f2830, AuAny, AuW), AU(6f5a50, AuAny, AuW), AU(7f8530, AuAny, AuW), handle, {0x40f730, (void *)nt_plain_gone}, let_go, AU(781da0, AuAny, AuW), AU(40aa60, AuAny, AuW), AU(77f960, AuAny, AuW, AuW), AU(777180, AuAny, AuW, AuW)}, {0x1306154, 0x130abd4}, 2000},
            {0x6f5680, keen_team, nothing, {alloc, AU(6fcbc0, AuFirst, AuW, AuW, AuW, AuW), AUC_KEPT(0x6f2270), AU(7f8530, AuAny, AuW), team_told}, {0x1306154, 0x130abd4}, 1000},
            {0x6f2830, keen_take_over, nothing, {AUC(6d56d0, AuAny), {0x6e9a40, (void *)keen_on_side}, {0x6f2270, (void *)&auc_assigned<0x6f2270>}, let_go, no_handle, team_told}, {0x1306154, 0x1306124}, 4000},
            {0x6f2010, keen_side, writes, wordy_texts(with(joins, {{0x6f19c0, (void *)&h9d_some_text<0x6f19c0>}, AU(7fa730, AuAt<AU_A>, AuW, AuW), with_wide})), {0x130abd8}, 500},
            {0x5a4a90, keen_folder, writes, wordy_texts(joins), {}, 500},
            {0x5e67d0, keen_joined, given_three, {AU(5bffe0, AuAny, AuW), AU(5c5f80, AuAny, AuW, AuW), AU(5e5a90, AuAny, AuW, AuW, AuW), AU(5d89c0, AuAny, AuW, AuW, AuB, AuW), AU(5d8ce0, AuAny, AuW, AuW, AuB, AuW)}, SWIFT_TRAIN, 3000},
            {0x5c5f80, keen_turned, given, {AU(5c5ee0, AuAny, AuW), AUC_KEPT(0x4e6410)}, SWIFT_TRAIN, 2000},
            {0x5e29d0, keen_between, given_both, {AU(bc51e0, AuAny, AuX), AU(847530, AuAny, AuW, AuW, AuOutW<2>), AU(5dad90, AuAny, AuW, AuW, AuIn<2>, AuIn<2>, AuW, AuW, AuW, AuW)}, SWIFT_TRAIN, 2000},
            {0x83a7b0, keen_forgotten, nothing, {AU(82fc00, AuAny, AuW, AuW), let_go, no_handle}, {0x12f5608, 0x130b5c8}, 1000},
            {0x835910, keen_from<0x44, 0x58>, given_three, {let_go, handle, AU(834a90, AuAny, AuW)}, {}, 500},
            {0x4d2700, keen_from<0x40, 0x54>, given_three, {let_go, handle}, {}, 500},
            {0x7f5490, keen_from<0x53c, 0x514>, given_both, {let_go, handle, state, AU(7ec730, AuAny, AuW, AuW)}, {}, 500},
            {0x98eb30, keen_shut, nothing, {AU(501fb0, AuAny, AuW), APT_KEPT(0x98bc00), AUF(4797b0, AuAny, AuW, AuB), AUC(a63450, AuAt<AU_B>), alloc, AU(9a8460, AuFirst, AuW, AuW), AU(9a7f80, AuAny, AuW, AuW)}, {0x1341354, 0x13429a8}, 3000},
            {0x9de680, keen_sky, answers, wordy_texts({{0xbdf1a0, (void *)&keen_told_bytes<0xbdf1a0>}, {0x4377e0, (void *)keen_set}}), {0x1341868, 0x13d3184, 0x13d0e04}, 500},
            {0x4c7e40, keen_camera, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)), 0u; }, {AU(4d1e80, AuUpTo<2>, AuW, AuW, AuW, AuW), AU(4d1fa0, AuUpTo<2>, AuW, AuW, AuW, AuW), AU(4c5890, AuAny, AuW), AU(7d6560, AuAny, AuW, AuW, AuW)}, {0x12f5300}, 2000},
            {0x462b40, keen_smoke, answers_both, {alloc, {0x461260, (void *)keen_more}, AU(45efb0, AuFirst, AuW, AuW, AuW, AuW), {0x460c00, (void *)keen_refers}, {0x4603c0, (void *)keen_assigned}, gone, known}, {0x1106e4c}, 4000},
            {0xa9f8c0, keen_terrain, answers, {alloc, AU(80b630, AuFirst, AuW), AU(abe3c0, AuAny, AuW, AuW)}, {0x13ce3d8}, 1000},
            {0x59ade0, keen_circuit, given_three, {AU(5a7ea0, AuAny, AuW, AuW), AU(5b04e0, AuAny, AuW, AuW), AU(5b0530, AuAny, AuW, AuW)}, {0x12f5544}, 3000},
            {0x59d7b0, keen_round, nothing, {AU(59ac60, AuAt<AU_B>, AuW), kind, flags, AU(5e6550, AuAny, AuW), {0x5d49d0, (void *)&apt_line<0x5d49d0>}, AU(59c270, AuAny, AuW, AuW, AuW), AU(4c1740, AuAny, AuW, AuW)}, {0x12f5638, 0x12f5544}, 1000},
            {0x746390, keen_clothes, given, {AUC(741e60, AuAny), AU(7bc060, AuAny, AuW, AuW), let_go, no_handle}, {0x13070dc}, 1000},
            {0x87f420, keen_called, answers_both, wordy_texts(with(joins, {narrow, {0xbd15a0, (void *)keen_sound}})), {}, 500},
            {0x9b93a0, keen_choice, says_both, wordy_texts({AUC(477680, AuAt<AU_C>), {0x9c6ad0, (void *)&keen_told<0x9c6ad0>}}), {}, 1000},
            {0x4c5460, due_place, [](void *fn) { return ((U(__fastcall *)(void *, void *, U))fn)(arena<void>(0x1100), AU_SELF, *arena<U>(0x60)); }, {AU(59e1f0, AuAt<AU_A>, AuW, AuW), AU(59b030, AuAny, AuW), {0x5da220, (void *)keen_nearest}}, {0x12f54e0}, 1000},
            {0xa52b40, keen_kinds, [](void *fn) { return ((U(__fastcall *)(void *, U, U))fn)(arena<void>(0x70), 5, *arena<U>(0x60)); }, wordy_texts(with(joins, {{0xa52ac0, (void *)&h9d_some_text<0xa52ac0>}, {0xa52740, (void *)&rh_wrote<0xa52740, U>}})), {}, 500},
            {0x4c2100, keen_thought, given, wordy_texts({put, {0x4c0db0, (void *)&due_name<0x4c0db0>}, {0x4c1000, (void *)&due_name<0x4c1000>}, AU(4c0c90, AuAny, AuW)}), {}, 2000},
            {0xa1be00, keen_replaced, [](void *fn) { return ((void(__stdcall *)(void *, U, U))fn)(arena<void>(0x70), arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; }, wordy_texts(with(joins, {{0xbcee60, (void *)keen_found}, {0xbd0810, (void *)due_part}})), {}, 1000},
            {0x6879a0, keen_chosen, writes, wordy_texts(with(joins, {{0x687720, (void *)&due_name<0x687720>}})), {}, 1000},
            {0x563300, keen_riders, says_both, {AU(50e6d0, AuAny, AuW)}, {0x12f50d4}, 1000},
            {0x7a8490, keen_sits, [](void *fn) { return ((U(__thiscall *)(void *, U, U, void *))fn)(AU_SELF, 0, arena<U>(0x60)[1], arena<void>(0x70)); }, {state}, {0x12f4e84, 0x12f51b4, 0x13cde74}, 6000},
            {0xc18700, keen_path, writes, wordy_texts({{0xbe84f0, (void *)keen_child}, {0xbe82b0, (void *)keen_usual}, {0xc167c0, (void *)keen_differs}, {0xbd0e90, (void *)keen_part}}), {}, 2000},
            {0xa2d9e0, keen_alike, given, {{0x4cce80, (void *)keen_next}, AU(595ff0, AuAny, AuW, AuW)}, {0x12f5494, 0x12f4e4c}, 3000},
            {0x8826f0, keen_shown, given, wordy_texts({AU(87f3b0, AuAny, AuW), {0x617eb0, (void *)keen_picture}, narrow, AUC(496040, AuAny), {0x496a40, (void *)keen_loaded}, AU(880fb0, AuAny, AuW, AuW)}), {0x12f5770}, 2000},
            {0xba5820, keen_fence, answers_both, wordy_texts(with(joins, {with_wide})), {0x13d05fc}, 3000},
            {0x61d7f0, keen_person, writes, wordy_texts({put, {0x7c8700, (void *)&due_name<0x7c8700>}, {0x61cb70, (void *)&due_name<0x61cb70>}, {0xcd25c0, (void *)apt_replaced}}), {0x1309020}, 1000},
            {0x5c1070, keen_moves, nothing, {AU(860530, AuAny, AuW, AuW), move_ends, move_starts, AU(869950, AuAny, AuW, AuW, AuW)}, {0x130b5c8}, 4000},
            {0xa26330, keen_typed, nothing, wordy_texts({put, AU(a1a840, AuAny, AuW), {0xa26270, (void *)&due_name<0xa26270>}, AU(a1d3c0, AuUpTo<2>, AuW), AU(6afc20, AuAny, AuW), told, AU(a1ad40, AuAny, AuW)}), {0x12f80d4}, 1000},
        });
    }
#endif
