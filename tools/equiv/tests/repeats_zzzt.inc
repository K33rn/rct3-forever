// Still more functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzt.cpp).
#if EQUIV_PART == 1
template <class T> static void apt_set(U at, T v) { *arena<T>(at) = v; }
static void apt_byte(Rng &r, U at, int often = 2) { apt_set(at, (uint8_t)(r.range(0, often) ? r.range(1, 255) : 0)); }
// what the thing itself refers to
static void apt_its(Rng &r, U id, U n, U kept, U k, bool always = false) { rpv_global(id) = n, swift_ref(r, IC_SELF, kept, always || brief_often(r) ? brief_thing(k) : 0, n, k); }
static void apt_args(Rng &r) { for (U i = 0; i < 4; i++) arena<U>(0x60)[i] = r.next(); }
static void apt_design(Rng &r, U kept, bool always = true) {   // (thing 1, thing 0's: a piece)
    brief_fresh(r), apt_its(r, 0x130bbec, 0, kept, 0, true), rpv_global(0x130b5c8) = 1, swift_ref(r, BRIEF_THINGS, 0xa8, always || brief_often(r) ? brief_thing(1) : 0, 1, 1), apt_args(r);
}
template <U AT> static U __thiscall apt_assigned(U *slot, const U *ref) { return auc_assigned<AT>(slot, ref), slot[5] = dev_next() % 4 ? ic_p(AU_A) : 0; }
#define APT_KEPT(at) {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {at, (void *)&apt_assigned<at>}
#define APT_LET_GO AU(8055c0, AuAny, AuW, AuW), {0x805750, (void *)ra_no_handle}
static void apt_linked(U link) { const U next = 0x1c340, before = next + 0x10; *arena<U>(link) = ic_p(next), *arena<U>(link + 4) = ic_p(before), *arena<U>(next + 4) = *arena<U>(before) = ic_p(link); }

static void apt_offered(Rng &r) {
    brief_fresh(r), rpv_global(0x130694c) = 0, swift_ref(r, BRIEF_THINGS, 0x330, brief_thing(1)), ic_self(0x7c) = r.range(0, 5) ? 0xb : r.next(), ic_self(0x9c) = ic_p(AU_A), *arena<U>(0x60) = brief_thing(0);
}
static void apt_stepped(Rng &r) { brief_fresh(r), nt_handles(), swift_pieces(r, 0x12f5608, 0x114), quick_link(0x100, 0); }
static void apt_down(Rng &r) { swift_one(r, 0x130b5c8, 0x68), *arena<U>(0x60) = (U)r.range(0, 1) * r.next(); }
static void apt_file(Rng &r) { brief_fresh(r); for (U i = 0; i < 2; i++) arena<U>(0x60)[i] = wordy_any(); }
static U __thiscall apt_opened(U self, U *file, U **path) { return dev_note(0x496610, self), re_note_bytes(0x496610, *path), file[0] = dev_next(), dev_next(); }
static void __thiscall apt_told(U self, U **name, U opened, U how) { dev_note(0x560c60, self), re_note_bytes(0x560c60, *name), dev_note(0x560c60, opened), dev_note(0x560c60, how); }
static void apt_forgotten(Rng &r) { brief_fresh(r), nt_handles(), apt_its(r, 0x13064a0, 1, 0x1a4, 0), quick_link(0x190, 0), *arena<U>(0x60) = r.range(0, 2) ? brief_thing(0) : r.range(0, 1) ? 0 : r.next(); }
static void apt_closed(Rng &r) { swift_one(r, 0x1341354, 0x70), ic_self(0x50) *= (U)(r.range(0, 4) == 0); }
static void apt_ride(Rng &r) { brief_fresh(r), nt_handles(), apt_its(r, 0x12f561c, 1, 0x1b0, 0), quick_link(0x13c, 0), *arena<U>(0x60) = r.next(); }
static void apt_picked(Rng &r) {
    brief_fresh(r), swift_shapes(r), swift_pieces(r, 0x12f5608, 0x114);
    for (U k = 0; k < 8; k++) {
        U *const shape = arena<U>(AU_A + k * 0x200);
        shape[4] = r.range(0, 1) ? 3 : (U)r.range(1, 5), shape[6] = r.next() & (r.range(0, 1) ? ~0x40u : ~0u), shape[0x19] = r.range(0, 3) ? (U)r.range(0, 9) : 7;
    }
    apt_byte(r, IC_SELF + 0x125);
}
static float *__thiscall apt_matrix(U self, float *to, U which) { h6_note<0x7002060>(self, which); for (U i = 0; i < 16; i++) to[i] = rpx_float(); return to; }
static void apt_seat(Rng &r) {
    apt_design(r, 0x36c), *arena<U>(BRIEF_THINGS + 0x284) = ic_p(AU_A), rpq_table(AU_A + 8, swift_table(0), {{8, (void *)apt_matrix}});
    ic_self(0x318) = ic_p(AU_B), ic_self(0x320) = ic_p(AU_C), ic_self(0x31c) = (U)r.range(0, 4), *arena<U>(0x60) = (U)r.range(0, 8);
}
static void apt_pool_part(Rng &r) {
    brief_fresh(r), apt_its(r, 0x130bbec, 0, 0x1c0, 0, true), apt_its(r, 0x13ce3bc, 1, 0x1dc, 1), rpv_global(0x12f4e4c) = r.next();
    rpq_table(BRIEF_THINGS + 0x40, swift_table(0), {AUV(0x24, 7002061, AuUpTo<5>, AuW)});
    for (U at : {0x1f4u, 0x1f8u}) ic_self(at) = (U)r.range(-2, 2);
}
static void apt_put_down(Rng &r) {   // (told by a part of it, 0x40 in)
    brief_fresh(r), rpv_global(0x12f54e0) = 0, swift_ref(r, IC_SELF + 0x40, 0x334, brief_often(r) ? brief_thing(0) : 0), rpv_global(0x13cdfe4) = r.next(), *arena<U>(0x60) = r.next() & (r.range(0, 1) ? ~0xffu : ~0u);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x13c, 7002062, AuYes, AuW)}), rpq_table(BRIEF_THINGS + 0x40, swift_table(1), {AUV(0x30, 7002063, AuAny, AuW, AuW)}), ic_self(0xc4) = ic_p(AU_B);
}
static void apt_visitors(Rng &r) {
    brief_fresh(r), rpv_global(0x130654c) = 1, ic_self(0x14) = (U)r.range(-1, 4), ic_self(0xc) = ic_p(AU_A), *arena<U>(0x60) = (U)r.range(0, 1) * r.next();
    for (U k = 0; k < 4; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, brief_often(r) ? brief_thing(k) : 0, 1, k);
}
static void apt_driven(Rng &r) {
    brief_fresh(r), apt_its(r, 0x12f537c, 0, 0x17c, 0, true), au_floats(r, IC_SELF + 0x3b4, IC_SELF + 0x3bc, 90), au_floats(r, IC_SELF + 0x74c, IC_SELF + 0x754, 9), apt_set(BRIEF_THINGS + 0xb8, (uint8_t)r.range(0, 1));
    if (r.range(0, 9) == 0) ic_self(0x3b8) = ic_self(0x3b4);
    *arena<float>(0x60) = r.range(0, 4) ? r.real(-9, 9) : 0;
}
static void apt_lights(Rng &r) {
    brief_fresh(r), rpv_global(0x133a380) = r.next(), ic_self(0x64) = ic_p(AU_A), apt_its(r, 0x130b530, 0, 0xf0, 0), rpv_global(0x130b540) = 1, rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0, 7002064, AuAny, AuW, AuW)});
    for (U row = 0; row < 4; row++) {
        *arena<U>(AU_A + row * 0xc + 4) = ic_p(AU_B + row * 0xa0), swift_ref(r, IC_SELF, 0x80 + row * 0x1c, brief_often(r) ? brief_thing(1 + row) : 0, 1, 1 + row);
        for (U i = 0; i < 4; i++) *arena<U>(AU_B + row * 0xa0 + i * 0x28) = r.range(0, 1) ? r.next() : ~0u;
    }
}
static U __thiscall apt_train(U self, U which) { return h6_note<0x5a7300>(self, which), brief_thing(1 + which % 4); }
static void apt_trains(Rng &r) {   // in some order
    brief_fresh(r), apt_its(r, 0x12f54e0, 0, 0x64, 0, true), rpv_global(0x12f537c) = 1, ic_self(0xe4) = ic_p(AU_A);
    const U many = (U)r.range(0, 4);
    ic_self(0xe8) = many;
    for (U i = 0; i < 4; i++) *arena<U>(AU_A + i * 4) = i;
    for (U i = 3; i > 0; i--) std::swap(*arena<U>(AU_A + i * 4), *arena<U>(AU_A + (U)r.range(0, (int)i) * 4));
    for (U i = 0; i < 4; i++) {
        const U at = BRIEF_THINGS + 0x200 * (1 + *arena<U>(AU_A + i * 4));
        *arena<U>(at + 0x11c) = i, swift_ref(r, at, 0x250, r.range(0, 3) ? brief_thing(5 + (U)r.range(0, 1)) : 0, 1, 1 + i);
    }
}
static void apt_behind(Rng &r) { apt_trains(r), *arena<U>(0x60) = brief_thing(5); }
static void apt_ordered(Rng &r) { apt_trains(r), *arena<U>(0x60) = brief_thing(1 + *arena<U>(AU_A + (U)r.range(0, 3) * 4)); }
static void apt_pose(Rng &r) { apt_design(r, 0xd0); }
static void apt_ended(Rng &r, U id, U kept) { swift_one(r, id, kept), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0, 7002065, AuAny, AuW, AuW)}); }
static void apt_seats(Rng &r) { swift_one(r, 0x12f5338, 0x218, true), *arena<U>(BRIEF_THINGS + 0x44) = (U)r.range(-1, 4), *arena<U>(BRIEF_THINGS + 0x40) = ic_p(AU_A); }
static void apt_choices(Rng &r) { swift_one(r, 0x12f5544, 0x48), *arena<U>(AU_B + 0x8c0) = (U)r.range(-1, 2); }
template <U AT> static U __thiscall apt_line(U self) { return dev_note(AT, self), dev_next() % 3 ? brief_thing(1 + dev_next() % 4) : 0; }
static void apt_model(Rng &r) {
    brief_fresh(r), apt_its(r, 0x12f5638, 0, 0x80, 1), apt_its(r, 0x12f5544, 1, 0x64, 5, true), rpq_table(AU_A, swift_table(0), {AUV(0, 7002066, AuAny, AuW, AuW)}), apt_args(r);
}
static void apt_tile_refs(Rng &r, U tile, U k) { for (U i = 0; i < 2; i++) swift_ref(r, tile, 0x14 + i * 0x1c, r.range(0, 2) ? brief_thing((k + i) % 5) : 0, 1, k * 2 + i); }
static void apt_moved(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce3bc) = 1, ic_self(0x5c) = ic_p(AU_A), ic_self(0x60) = (U)r.range(-1, 4), apt_args(r);
    for (U k = 0; k < 4; k++) apt_tile_refs(r, AU_A + k * 0x58, k);
}
static void apt_fight(Rng &r) { brief_fresh(r), apt_its(r, 0x13ce968, 0, 0xac, 0), apt_its(r, 0x13ce968, 0, 0xc8, 1); }
template <U AT> static U __thiscall apt_piece(U self, U which) { return h6_note<AT>(self, which), dev_note(AT, which), *arena<U>(0x80 + (AT & 0x10) + which % 4 * 4); }
static void apt_model_told(Rng &r) {   // (told by a part of it, 0x1a8 in)
    brief_fresh(r), rpv_global(0x130b5c8) = 1, rpq_table(IC_SELF, swift_table(0), {AUV(0x138, 7002067, AuUpTo<4>, AuW)}), apt_args(r);
    for (U k = 0; k < 8; k++) *arena<U>((k < 4 ? 0x80 : 0x90) + k % 4 * 4) = brief_often(r) ? brief_thing((U)r.range(0, 2)) : 0;
    for (U k = 0; k < 3; k++) {
        const U design = BRIEF_THINGS + (3 + k) * 0x200;
        swift_ref(r, BRIEF_THINGS + k * 0x200, 0xa8, brief_thing(3 + k), 1, k), *arena<U>(design + 0x84) = r.range(0, 2) ? *arena<U>(0x60) : r.next();
        rpq_table(design + 0x68, swift_table(1), {AUV(0, 7002068, AuAny, AuW, AuW, AuW)});
    }
}
static void apt_waited(Rng &r) {
    swift_one(r, 0x12f4e84, 0x2d0, r.range(0, 1) != 0), ic_self(0x190) = r.range(0, 1) ? 0xa : (U)r.range(0, 1), ic_self(0x194) = (U)r.range(0, 8);
    if (!*arena<U>(BRIEF_REFS + 0xc) && ic_self(0x194)) ic_self(0x190) = (U)r.range(0, 1);   // (there is a seat to sit on)
    rpq_table(IC_SELF, swift_table(0), {AUV(0x13c, 7002069, AuAny, AuW)}), rpq_table(BRIEF_THINGS, swift_table(1), {AUV(0x44, 7002070, AuAny, AuW)});
}
static void apt_way(Rng &r) {   // a car, and how far it goes
    au_floats(r, 0x60, 0x78, 90), au_floats(r, IC_SELF + 0x68, IC_SELF + 0x74, 30), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002071, AuAny, AuW, AuW)});
    if (r.range(0, 5) == 0) ic_self(0x70) = 0;
}
static const std::pair<U, void *> APT_PASSED = AU(59a1e0, AuYes, AuX, AuW, AuW, AuW, AuW), APT_SELDOM = AU(59a1e0, AuNo, AuX, AuW, AuW, AuW, AuW);
static void apt_lap(Rng &r) {
    brief_fresh(r), apt_way(r), apt_its(r, 0x12f5544, 0, 0x58, 0, true), *arena<U>(AU_A + 0x110) = ic_p(AU_B), au_floats(r, AU_B, AU_B + 0xc0, 90), ic_self(0x234) = (U)r.range(0, 3), ic_self(0x78) = (U)r.range(-1, 4), *arena<U>(BRIEF_THINGS + 0x280) = (U)r.range(-1, 4);
    apt_set(BRIEF_THINGS + 0x3ab, (uint8_t)(r.range(0, 3) == 0));
}
static void apt_on_line(Rng &r) { brief_fresh(r), apt_way(r), apt_its(r, 0x12f5544, 0, 0x58, 0, true), apt_its(r, 0x12f5638, 1, 0xec, 1, true); }
static void apt_stop(Rng &r) {
    apt_on_line(r), *arena<U>(BRIEF_THINGS + 0x6f4) = ic_p(AU_A), au_floats(r, AU_A + 0x18, AU_A + 0x1c, 90), au_floats(r, AU_B, AU_B + 0x90, 90), *arena<U>(BRIEF_THINGS + 0x200 + 0x158) = (U)r.range(-1, 4), *arena<U>(BRIEF_THINGS + 0x354) = ic_p(AU_B);
    if (r.range(0, 9) == 0) { *arena<float>(AU_A + 0x18) = -4; for (U i = 0; i < 4; i++) *arena<float>(AU_B + i * 0x24 + 0x10) = 4; }   // (right at the start)
}
static void apt_lift(Rng &r) {
    apt_on_line(r), au_floats(r, AU_B, AU_D, 90), *arena<U>(BRIEF_THINGS + 0x338) = (U)r.range(-1, 4), *arena<U>(BRIEF_THINGS + 0x334) = ic_p(AU_B), *arena<U>(AU_A + 0x134) = ic_p(AU_C);
}
static void apt_part_changed(Rng &r) {
    apt_design(r, 0x3c0), ic_self(0x38c) = ic_p(AU_A), rpv_global(0x12f4b64) = (U)r.range(0, 5), rpv_global(0x12f4b68) = r.range(0, 2) ? r.next() : *arena<U>(AU_A + rpv_global(0x12f4b64) * 4);
    rpv_global(0x12f4b5c) = r.next(), rpv_global(0x12f4b60) = (U)r.range(0, 1);
}
static void apt_track(Rng &r) { brief_fresh(r), apt_its(r, 0x12f5544, 0, 0x54, 0, true), rpv_global(0x12f54e0) = 1, swift_ref(r, BRIEF_THINGS, 0x374, brief_thing(3), 1, 1); }
static void apt_is_design(Rng &r) { brief_fresh(r), apt_its(r, 0x12f5608, 0, 0x104, 0, true), rpv_global(0x130b5c8) = 1, swift_ref(r, BRIEF_THINGS, 0xa8, brief_often(r) ? brief_thing(1) : 0, 1, 1), *arena<U>(0x60) = r.range(0, 1) ? brief_thing(1) : (U)r.range(0, 1) * r.next(); }
static void apt_stands(Rng &r) { apt_design(r, 0x1c0, false), au_floats(r, BRIEF_THINGS + 0x2f0, BRIEF_THINGS + 0x330, 9); }
static void apt_beside(Rng &r) { apt_design(r, 0x200, false), *arena<U>(BRIEF_THINGS + 0x2ac) = (U)r.range(0, 5); }
static U __fastcall apt_files(U **none) { return nb_note(0xc16d10, *none), dev_next() % 5 ? ic_p(AU_A) : 0; }
static void __thiscall apt_deleted(U self, U **path) { dev_note(0x7002072, self), re_note_bytes(0x7002072, *path); }
static void apt_saved(Rng &r) { brief_fresh(r), rpv_global(0x13064a4) = r.next(), rpq_table(AU_A, swift_table(0), {{0x30, (void *)apt_deleted}}), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7002073, AuAny, AuW, AuW)}); }
static void apt_let_off(Rng &r) {
    brief_fresh(r), apt_its(r, 0x12f537c, 0, 0x250, 0), apt_its(r, 0x12f5544, 1, 0x58, 1, true), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002074, AuAny, AuW, AuW)});
    *arena<U>(0x60) = r.range(0, 4) ? brief_thing(0) : r.next(), ic_self(0x60) = r.range(0, 3) ? 0x35 : (U)r.range(0, 0x40), apt_byte(r, BRIEF_THINGS + 0x200 + 0x3a8, 1);
}
static void apt_animal_window(Rng &r) {
    brief_fresh(r), nt_handles(), apt_its(r, 0x13ce94c, 1, 0x114, 0), quick_link(0x100, 0), ic_self(0x270) *= (U)r.range(0, 1);
    for (U k = 0; k < 2; k++) ic_self(0x124 + k * 8) = r.range(0, 1) ? ic_p(AU_A + k * 0x200) : 0, rpq_table(AU_A + k * 0x200, swift_table(k + 1), {AUV(0, 7002075, AuAny, AuW, AuW), AUV(0x14, 7002076, AuAny, AuW, AuW)});
}
static void apt_meshes(Rng &r) {
    brief_fresh(r), ic_self(0x44) = wordy_any();
    for (U k = 0; k < 4; k++) apt_its(r, 0x13ce450, 1, 0x5c + k * 0x1c, k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002077, AuAny, AuW, AuW)});
}
static void apt_placed(Rng &r) { swift_one(r, 0x1310f90, 0x2c); }
static void __fastcall apt_forgot(U keys) { dev_note(0xbe8870, keys), dev_note(0xbe8870, ic_self(0)), dev_note(0xbe8870, ic_self(4)); }   // (and what the thing is by then)
static U __thiscall apt_terrain(U self, U a, U b, U c) { return h6_note<0x8d63a0>(self, a, b, c), rpv_global(0x1311650) = ic_p(AU_B); }
static void apt_placing(Rng &r) {
    swift_one(r, 0x1310f90, 0x2c), nt_handles(), quick_link(0x18, 0), rpv_global(0x1311650) = r.range(0, 2) ? ic_p(AU_C) : 0, *arena<U>(0x60) = r.range(0, 3) ? r.next() : *arena<U>(BRIEF_REFS + 0xc) ? brief_thing(0) : 0;
    for (U at : {AU_B, AU_C}) *arena<U>(at + 0x54) = ic_p(AU_D);
}
static void apt_turned(Rng &r) { swift_one(r, 0x13ce434, 0x1c), au_floats(r, BRIEF_THINGS + 0x40, BRIEF_THINGS + 0x44, 9), au_floats(r, IC_SELF + 0x30, IC_SELF + 0x34, 90), au_floats(r, 0x60, 0x64, 9); }
template <U AT> static void __thiscall apt_into(U self, U **to) { dev_note(AT, self), *to = (U *)(uintptr_t)wordy_any(); }
static U **__thiscall apt_with_wide(U **text, U **to, const uint16_t *more) {
    nb_note(0x4420e0, *text);
    do dev_note(0x4420e0, *more);
    while (*more++);
    return *to = (U *)(uintptr_t)wordy_any(), to;
}
template <U AT> static void __thiscall apt_text_told(U self, U **text) { dev_note(AT, self), nb_note(AT, *text); }
static void apt_price(Rng &r) { brief_fresh(r), rpq_table(IC_SELF, swift_table(0), {{0x100, (void *)&apt_into<0x7002078>}, AUV(0x104, 7002079, AuAny, AuW)}); }
static void apt_staff(Rng &r) { swift_one(r, 0x1309020, 0x118, true), rpv_global(0x1342788) = r.next(), apt_set(BRIEF_THINGS + 0x120, (uint8_t)r.range(0, 3)); }
static void apt_opened_view(Rng &r) { swift_one(r, 0x1341354, 0x84); }
static U __thiscall apt_where(U part, U what) { return h6_note<0x98c7f0>(part, what), dev_next() % 3 ? (U)-1 - dev_next() % 2 : dev_next() % 5; }
static void apt_next(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce450) = 0, rpv_global(0x13ce47c) = 1, rpv_global(0x1341344) = 2, swift_ref(r, IC_SELF, 0xc8, brief_thing(5), 0, 7);
    *arena<U>(BRIEF_THINGS + 0xa4c) = (U)r.range(0, 5), *arena<U>(BRIEF_THINGS + 0xa40) = ic_p(AU_A), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = (U)r.range(-1, 5), arena<U>(0x60)[2] = r.range(0, 1) ? 1 : ~0u;
    for (U k = 0; k < 5; k++) swift_ref(r, AU_A + k * 0x20, 0x18, brief_often(r) ? brief_thing(k) : 0, 1, k), steady_family(BRIEF_THINGS + k * 0x200, 2, r.range(0, 4) != 0);
}
static void apt_view(Rng &r) { swift_one(r, 0x1310f90, 0x50), apt_byte(r, IC_SELF + 0x58, 3); }
static void apt_such(Rng &r) {
    brief_fresh(r), apt_its(r, 0x12f5608, 1, 0x188, 0, r.range(0, 1) != 0), apt_its(r, 0x12f5608, 1, 0x16c, 1, r.range(0, 1) != 0), *arena<U>(0x60) = r.next() & (r.range(0, 1) ? ~0xffffu : ~0u);
    if (r.range(0, 1)) *arena<U>(0x60) = 0x200u << r.range(0, 3);
    for (U k = 0; k < 2; k++) if (r.range(0, 1)) swift_ref(r, IC_SELF, k ? 0x16c : 0x188, 0, 1, k);
    apt_byte(r, IC_SELF + 0x190, 1);
}
static void apt_group(Rng &r) {   // things 0 to 3 and itself, each with others beside it
    brief_fresh(r), rpv_global(0x13cea98) = 1, *arena<U>(0x60) = r.next(), *arena<U>(0x64) = ic_p(AU_D), rpq_table(AU_D, swift_table(0), {AUV(0, 7002080, AuAny, AuW, AuW)});
    for (U k = 0; k < 5; k++) {
        const U at = k < 4 ? BRIEF_THINGS + k * 0x200 : IC_SELF, list = AU_A + k * 0x40, many = (U)r.range(0, 2);
        const auto some = [&r] { return r.range(0, 2) ? r.range(0, 5) ? brief_thing((U)r.range(0, 3)) : ic_p(IC_SELF) : 0; };
        swift_ref(r, at, 0x8c, some(), 1, k * 4), swift_ref(r, at, 0x70, some(), 1, k * 4 + 1), *arena<U>(at + 0x94) = ic_p(list), *arena<U>(at + 0xc8) = r.range(0, 7) ? r.next() : *arena<U>(0x60);
        for (U i = 0; i <= many; i++) *arena<U>(list + i * 0x10) = i < many ? ic_p(list + i * 0x10 + 0x10) : 0, *arena<U>(list + i * 0x10 + 8) = ic_p(AU_B + 0x20 * (k * 2 + i % 2));
        for (U i = 0; i < 2; i++) swift_ref(r, AU_B + 0x20 * (k * 2 + i), 0x14, some(), 1, k * 4 + 2 + i);
    }
}
static void apt_scenery_left(Rng &r) {
    swift_one(r, 0x1310f90, 0x118), nt_handles(), rpv_global(0x1306424) = 2, ic_self(0xd8) = ic_p(AU_A), *arena<U>(AU_A + 0xc) = brief_often(r) ? ic_p(AU_B) : 0, steady_family(AU_B, 2, true), apt_linked(IC_SELF + 0xe8);
}
static void apt_line_pieces(Rng &r, U id, U n, U kept) { brief_fresh(r), swift_pieces(r, 0x12f5608), rpv_global(id) = 0, swift_ref(r, IC_SELF, kept, n < 9 ? brief_thing(n) : 0); }
static void apt_coloured(Rng &r) { apt_line_pieces(r, 0x12f5638, (U)r.range(1, 5), 0x9c); }
static void apt_photo(Rng &r) {
    apt_line_pieces(r, 0x12f54e0, brief_often(r) ? 5 : 9, 0x374);
    if (r.range(0, 1)) swift_ref(r, BRIEF_THINGS + 0x800, 0x16c, brief_thing(1), 1, 4);   // (all the way around)
}
static void apt_first(Rng &r) {   // pieces both ways, around or not
    brief_fresh(r), rpv_global(0x12f5608) = 1, *arena<U>(0x60) = brief_often(r) ? brief_thing((U)r.range(1, 4)) : 0, *arena<U>(0x64) = (U)r.range(0, 1);
    const bool is_around = r.range(0, 1) != 0;
    for (U k = 1; k <= 4; k++) {
        swift_ref(r, BRIEF_THINGS + k * 0x200, 0x16c, k < 4 ? brief_thing(k + 1) : is_around ? brief_thing(1) : 0, 1, k);
        swift_ref(r, BRIEF_THINGS + k * 0x200, 0x188, k > 1 ? brief_thing(k - 1) : is_around ? brief_thing(4) : 0, 1, k + 4);
    }
}
static void __thiscall apt_leaned(U self, const U *angles) { dev_note(0x5bf340, self), dev_note(0x5bf340, angles[0] & 0xff), dev_note(0x5bf340, angles[1]), dev_note(0x5bf340, angles[2]); }
static void apt_group_ended(Rng &r) { brief_fresh(r), nt_handles(), apt_its(r, 0x13cee84, 1, 0x8c, 0), quick_link(0x78, 0), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0, 7002081, AuAny, AuW, AuW)}); }
static void apt_look_around(Rng &r) {
    static const U STATES[] = {0xd, 0x16, 0xf, 0x34, 0xa, 0x37, 0x22, 0x24, 0x3b, 0x3d, 0x2c, 0x28, 0x2d, 0x13, 0x1e, 0x45, 0x46};
    swift_one(r, 0x12f50d4, 0xd4, true), *arena<U>(BRIEF_THINGS + 0x414) = ic_p(AU_B), *arena<U>(AU_A + 0x60) = r.range(0, 1) ? STATES[r.range(0, 16)] : (U)r.range(0, 0x50), *arena<U>(0x60) = brief_thing(1);
    apt_set(AU_B + 9, (uint8_t)r.range(0, 5)), *arena<U>(AU_B + 0x14c) *= (U)(r.range(0, 2) == 0), rpq_table(BRIEF_THINGS + 0x240, swift_table(0), {AUV(0x94, 7002082, AuAt<AU_C>, AuW)});
    *arena<U>(AU_C + 0x10) = (U)r.range(0, 5), *arena<U>(AU_C + 0x18) = r.next() & (r.range(0, 1) ? ~0x42u : ~0u), *arena<U>(AU_C + 0xe4) = (U)r.range(1, 3);
}
static void apt_tile(Rng &r) { swift_one(r, 0x13ce3bc, 0x18, true), *arena<U>(BRIEF_THINGS + 0x134) = r.range(0, 5) ? (U)r.range(-99, 99) : r.next(); }
static void apt_mixed(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce47c) = 1, ic_self(0x40) = ic_p(AU_A), ic_self(0x4c) = (U)r.range(1, 5), *arena<U>(0x64) = ic_p(AU_D), rpq_table(AU_D, swift_table(0), {AUV(0x20, 7002083, AuAny, AuW, AuW, AuW, AuW)});
    float time = r.real(0, 3);
    *arena<float>(0x60) = r.range(0, 5) ? r.real(0, 9) : time;
    for (U k = 0; k < 7; k++) *arena<float>(AU_A + k * 0x20) = time, time += r.real(0.1f, 3), swift_ref(r, AU_A + k * 0x20, 0x18, brief_often(r) ? brief_thing(k) : 0, 1, k);
}
static U __thiscall apt_key(U self, U time) { return h6_note<0x988f60>(self, time), dev_next() % 6 ? dev_next() % 2 ? 0 : dev_next() % ic_self(0x4c) : ~0u - dev_next() % 2; }
static void apt_map(Rng &r) {   // tiles, three by three
    brief_fresh(r), rpv_global(0x13ce3bc) = 1, rpv_global(0x13cdfe4) = r.next(), ic_self(0x5c) = ic_p(AU_A);
    const U left = (U)r.range(-3, 3), top = (U)r.range(-3, 3);
    ic_self(0x4c) = left, ic_self(0x50) = top, ic_self(0x54) = left + 2, ic_self(0x58) = top + 2, ic_self(0x48) = (U)r.range(-3, 9);
    for (U k = 0; k < 9; k++) apt_tile_refs(r, AU_A + k * 0x58, k), apt_byte(r, AU_A + k * 0x58 + 0x54, 1), apt_byte(r, AU_A + k * 0x58 + 0x55, 3);
    for (U k = 0; k < 5; k++) for (U at : {0x138u, 0x124u}) *arena<U>(BRIEF_THINGS + k * 0x200 + at) = (U)r.range(-1, 5);
    arena<U>(0x60)[0] = left + (U)r.range(-1, 3), arena<U>(0x60)[1] = top + (U)r.range(-1, 3), arena<U>(0x60)[2] = arena<U>(0x60)[0] + (U)r.range(-1, 3), arena<U>(0x60)[3] = arena<U>(0x60)[1] + (U)r.range(-1, 3);
}
static void apt_food(Rng &r) { swift_one(r, 0x13ce714, 0xac), apt_byte(r, IC_SELF + 0x95, 0), apt_set(IC_SELF + 0x95, (uint8_t)(r.range(0, 5) == 0)), apt_byte(r, IC_SELF + 0x94, 1), apt_byte(r, IC_SELF + 0x41, 4), apt_set(IC_SELF + 0x40, (uint8_t)(r.range(0, 5) == 0)); }
static void apt_smoke(Rng &r) {
    brief_fresh(r), nt_handles(), apt_its(r, 0x13ce450, 0, 0x64, 0), apt_its(r, 0x12f7ecc, 1, 0x98, 1), quick_link(0x84, 0);
    for (U k = 0; k < 2; k++) rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002084, AuAny, AuW, AuW)});
}
static U **__thiscall apt_named(U self, U **to, U a, U b, U c) { return h6_note<0xb37f70>(self, a, b, c), *to = (U *)(uintptr_t)wordy_any(), to; }
static U __thiscall apt_compared(U **one, U **other) { return nb_note(0xbce970, *one), nb_note(0xbce971, *other), dev_next() % 5 ? 0 : dev_next(); }
static void apt_together(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = brief_thing(0), arena<U>(0x60)[1] = brief_thing(1), apt_byte(r, BRIEF_THINGS + 0xfd, 1), apt_byte(r, BRIEF_THINGS + 0x2fd, 1); }
static void apt_mix(Rng &r) { swift_one(r, 0x1341354, 0x84); }
static U **__fastcall apt_replaced(U **to, U **from, U **mark, U with) { return nb_note(0xcd25c0, *from), nb_note(0xcd25c1, *mark), dev_note(0xcd25c0, with), *to = (U *)(uintptr_t)wordy_any(), to; }
static void apt_made(Rng &r) {
    brief_fresh(r), nt_handles(), apt_its(r, 0x1310f90, 0, 0x18, 0), apt_its(r, 0x130b5c8, 1, 0x68, 1), quick_link(0x54, 0), apt_byte(r, IC_SELF + 0xec, 1), apt_args(r);
    rpq_table(IC_SELF, swift_table(0), {AUV(0xa8, 7002085, AuAny, AuW), AUV(0x8c, 7002086, AuAny, AuW)});
}
static void apt_first_beside(Rng &r) {
    brief_fresh(r), rpv_global(0x13d0634) = 1, ic_self(0x74) = ic_p(AU_A), *arena<U>(0x60) = (U)r.range(-1, 3);
    for (U k = 0; k < 4; k++) apt_byte(r, AU_A + k * 0xb8, 5), swift_ref(r, AU_A + k * 0xb8, 0x70, brief_often(r) ? brief_thing(k) : 0, 1, k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0xb4) = ic_p(0x10800 + k * 0x10), *arena<U>(0x10800 + k * 0x10) *= (U)(r.range(0, 3) != 0);
}
static void apt_lamp(Rng &r) {
    brief_fresh(r), rpv_global(0x13412c8) = 1;
    for (U k = 0; k < 4; k++) swift_ref(r, k ? BRIEF_THINGS + k * 0x200 + 0x40 : IC_SELF, 0x3c, k < 3 && brief_often(r) ? brief_thing(k + 1) : 0, 1, k);
}
static void apt_icon(Rng &r) {
    brief_fresh(r), ic_self(0x68) = brief_often(r) ? ic_p(AU_A) : 0, ic_self(0x64) = wordy_text(re_one_of(RE_WORDS), true), *arena<U>(AU_A) = ic_p(AU_B), *arena<U>(AU_B + 0x58) = brief_often(r) ? ic_p(AU_C) : 0, *arena<U>(AU_C + 4) *= (U)r.range(0, 1);
}
static void apt_started(Rng &r) {
    brief_fresh(r), apt_its(r, 0x12f5544, 0, 0x58, 0, true), rpv_global(0x12f50d4) = 1, *arena<U>(BRIEF_THINGS + 0x6f4) = ic_p(AU_A), au_floats(r, IC_SELF + 0x6c, IC_SELF + 0x70, 90), ic_self(0xc4) = (U)r.range(-1, 4), ic_self(0xc0) = ic_p(AU_B);
    for (U k = 0; k < 4; k++) swift_ref(r, AU_B + k * 0x1c, 0x14, brief_often(r) ? brief_thing(1 + k) : 0, 1, 1 + k);
}
static void apt_leaves(Rng &r) {
    static const float EDGES[] = {0.6666666865348816f, 0.3921568691730499f, 0.5f, 0.5f};
    swift_one(r, 0x130694c, 0x330, true), apt_set(IC_SELF + 0x404, (uint8_t)(r.range(0, 5) == 0)), apt_set(IC_SELF + 0x120, (uint8_t)r.range(1, 4));
    static const U PLACES[] = {0x420, 0x418, 0x428, 0x42c};
    for (U i = 0; i < 4; i++) {
        *arena<float>(IC_SELF + PLACES[i]) = r.range(0, 6) == 0 ? EDGES[i] : r.real(0, 1);
        if (i < 2 && r.range(0, 1)) *arena<float>(IC_SELF + PLACES[i]) = 0.5f;
    }
}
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
        const auto says_both = [](void *fn) { return ((U(__stdcall *)(U, U))fn)(arena<U>(0x60)[0], arena<U>(0x60)[1]) & 0xff; };
        const auto on_part = [](U at) { return [at](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(arena<void>(IC_SELF + at), arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; }; };
        const auto ended = [](U id, U kept) { return [id, kept](Rng &r) { apt_ended(r, id, kept); }; };
        const std::vector<U> places = {0x130bbec, 0x130b5c8};
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, gone = AU(40f730, AuAny, AuW), known = AU(800860, AuAny, AuW), shown = AU(8826f0, AuAny, AuW, AuW), kind = AU(59acc0, AuAny, AuW),
                                      world = AUC(40a010, AuAt<AU_B>);
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}}, called = {{0x4040f0, (void *)rh_word}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        au_tests({
            {0x77be30, apt_offered, says_of, {AU(7837d0, AuNo, AuW, AuW, AuW), AU(483f00, AuAny, AuW), AU(7589f0, AuYes, AuW, AuW, AuW)}, {0x130694c}, 2000},
            {0x5ee9a0, apt_stepped, nothing, {AU(5f22f0, AuAny, AuW, AuW), AU(5ec260, AuAny, AuW), AUC_KEPT(0x4e6410), AU(4d1840, AuMaybe<AU_B>, AuW), AU(5ede30, AuAny, AuW), AU(5f21a0, AuAny, AuW, AuW), {0x805750, (void *)ra_no_handle}, AU(8055c0, AuAny, AuW, AuW)}, SWIFT_TRAIN, 2000},
            {0x848c90, apt_down, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(0x64)), 0u; }, {AU(82fb30, AuAny, AuW, AuW, AuIn<3>)}, {0x130b5c8}, 1000},
            {0x5a6bd0, apt_file, [](void *fn) { return ((U(__fastcall *)(void *, void *, void *))fn)(arena<void>(0x60), arena<void>(0x64), arena<void>(0x68)); },
             wordy_texts(with(joins, {{0xbd01c0, (void *)quick_narrowed}, AUC(496040, AuAny), {0x496610, (void *)apt_opened}, AU(bd99e0, AuAny, AuX), {0x560c60, (void *)apt_told}})), {}, 1000},
            {0xb885c0, apt_forgotten, given, {APT_LET_GO}, {0x13064a0}, 1000},
            {0xaf0ef0, apt_closed, says, {AU(989080, AuUpTo<2>, AuW)}, {0x1341354}, 1000},
            {0x5c45e0, apt_ride, given, {AUC_KEPT(0x560f00), AU(84b150, AuAny, AuW, AuW)}, {0x12f561c}, 1000},
            {0x4eb1f0, apt_picked, nothing, {AU(4e7380, AuNo, AuW, AuW), AU(4e9e50, AuYes, AuW, AuW, AuW), AUC(4751e0, AuAny), AU(4ea3c0, AuAny, AuW), AU(4e9060, AuAny, AuW, AuW, AuW), AU(4d1840, AuMaybe<AU_B>, AuW)}, SWIFT_TRAIN, 6000},
            {0x4ac090, apt_seat, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x70), *arena<U>(0x60)); }, {}, places, 2000},
            {0xa7db10, apt_pool_part, nothing, {AU(abb910, AuAny, AuW, AuW), AU(4ad740, AuAny, AuW), AUC(47dbd0, AuAny), AU(734360, AuAny, AuW, AuW), AU(4cde30, AuAny, AuW, AuW), gone, AU(4c48d0, AuAny, AuW)}, {0x130bbec, 0x13ce3bc, 0x12f4e4c}, 2000},
            {0x5abae0, apt_put_down, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF + 0x40), *arena<U>(0x60)), 0u; },
             {AU(52f710, AuAny, AuW, AuW), AU(532a20, AuAny, AuW), AU(5329c0, AuAny, AuW), world, AU(aa0e00, AuAny, AuW, AuW), AU(5a52f0, AuAny, AuW)}, {0x12f54e0, 0x13cdfe4}, 2000},
            {0x771e50, apt_visitors, given, {AU(758850, AuAny, AuW, AuW), AU(7587f0, AuAny, AuW)}, {0x130654c}, 1000},
            {0x511130, apt_driven, given, {AU(564420, AuAny, AuW), AU(5d97a0, AuNo, AuW), AU(5dbba0, AuFloat, AuW, AuW, AuW), AU(563870, AuAny, AuW), AU(55f4f0, AuAny, AuW, AuW)}, {0x12f537c}, 4000},
            {0x823260, apt_lights, nothing, {AU(94eeb0, AuAny, AuW, AuW, AuW), AU(822db0, AuAny, AuW), AU(8338b0, AuAny, AuW)}, {0x133a380, 0x130b530, 0x130b540}, 2000},
            {0x5d4e20, apt_behind, answers_of, {kind, {0x5a7300, (void *)apt_train}}, {0x12f54e0, 0x12f537c}, 2000},
            {0x5d57f0, apt_ordered, given, {kind, {0x5a7300, (void *)apt_train}, AU(565850, AuYes, AuW, AuW)}, {0x12f54e0, 0x12f537c}, 4000},
            {0xb88390, apt_pose, nothing, {AU(869890, AuAny, AuW, AuW, AuW)}, places, 1000},
            {0xb1a8c0, ended(0x13ceedc, 0xf4), nothing, {gone, AU(b5f760, AuAny, AuW)}, {0x13ceedc}, 1000},
            {0xb171b0, ended(0x13ceec4, 0xe8), nothing, {gone, AU(b0e0d0, AuAny, AuW), AU(b7b9d0, AuAny, AuW)}, {0x13ceec4}, 1000},
            {0x536c90, apt_seats, nothing, {known, AU(558f80, AuUpTo<4>, AuW), AU(557b30, AuUpTo<2>, AuW), AUF(737a70, AuAny, AuW, AuW), AU(559af0, AuAny, AuW, AuW)}, {0x12f5338}, 2000},
            {0x4ce890, apt_choices, answers, {AU(5a7300, AuAt<AU_A>, AuW, AuW), AU(561240, AuAt<AU_B>, AuW, AuW), AU(5aa810, AuYes, AuW)}, {0x12f5544}, 1000},
            {0x59c580, apt_model, given, {{0x5d49d0, (void *)&apt_line<0x5d49d0>}, AU(532f10, AuMaybe<AU_A>, AuW), alloc, AU(55b870, AuFirst, AuW, AuW, AuW, AuW), AU(4aa270, AuAny, AuW, AuW), AU(536ee0, AuAny, AuW, AuW), AU(5dbd70, AuAny, AuW, AuW, AuW, AuW)}, {0x12f5638, 0x12f5544}, 2000},
            {0xabe060, apt_moved, given_both, {AU(aae080, AuAny, AuW, AuW, AuW)}, {0x13ce3bc}, 1000},
            {0xb294d0, apt_fight, answers, {alloc, AU(b27000, AuFirst, AuW, AuW, AuW, AuW), AU(b27680, AuAny, AuW, AuW, AuW)}, {0x13ce968}, 1000},
            {0x531c30, apt_model_told, on_part(0x1a8), {{0x5316a0, (void *)&apt_piece<0x5316a0>}, {0x531730, (void *)&apt_piece<0x531730>}}, {0x130b5c8}, 2000},
            {0x7cef60, apt_waited, given, {AU(7cd220, AuAny, AuW, AuW, AuW)}, {0x12f4e84}, 4000},
            {0x566b50, apt_lap, told_this, {AU(564420, AuAt<AU_A>, AuW), AU(5dbcd0, AuAny, AuW, AuInOut<1>), APT_PASSED}, {0x12f5544}, 4000},
            {0x567fa0, apt_stop, told_this, {APT_SELDOM, AU(561c00, AuAny, AuW, AuW, AuW)}, {0x12f5544, 0x12f5638}, 4000},
            {0x567c60, apt_lift, told_this, {APT_SELDOM, AU(564420, AuAt<AU_A>, AuW), AU(5dbcd0, AuAny, AuW, AuInOut<1>), AU(5d6d40, AuAny, AuW, AuW), AU(561c00, AuAny, AuW, AuW, AuW)}, {0x12f5544, 0x12f5638}, 4000},
            {0x4acd60, apt_part_changed, nothing, {AU(869950, AuAny, AuW, AuW, AuW)}, {0x130bbec, 0x130b5c8, 0x12f4b64, 0x12f4b68, 0x12f4b5c, 0x12f4b60}, 1000},
            {0x4acc70, apt_part_changed, nothing, {AU(4ab750, AuAny, AuW), AU(869950, AuAny, AuW, AuW, AuW)}, {0x130bbec, 0x130b5c8, 0x12f4b64, 0x12f4b68, 0x12f4b5c, 0x12f4b60}, 1000},
            {0x4c7420, apt_track, answers, {AU(59b030, AuAny, AuW)}, {0x12f5544, 0x12f54e0}, 1000},
            {0x5bc660, apt_is_design, says_of, {AU(849d80, AuYes, AuW, AuW)}, {0x12f5608, 0x130b5c8}, 1000},
            {0xa7c280, apt_stands, answers_of, {world, AU(71b370, AuAny, AuW, AuIn<3>, AuW)}, places, 4000},
            {0x592130, apt_beside, answers_of, {world, AU(71c730, AuAny, AuW, AuW, AuW, AuW, AuW)}, places, 1000},
            {0x743c20, apt_saved, nothing, wordy_texts(with(joins, {{0xc16d10, (void *)apt_files}, {0x742dc0, (void *)&wordy_in<0x742dc0>}, {0x742360, (void *)&wordy_in<0x742360>}, {0xbd01c0, (void *)quick_narrowed}, AU(741ff0, AuAny, AuW)})), {0x13064a4}, 1000},
            {0x563cc0, apt_let_off, says_of, {}, {0x12f537c, 0x12f5544}, 1000},
            {0xb42ce0, apt_animal_window, nothing, {AU(b33390, AuAny, AuW), APT_LET_GO, AUC(bce010, AuAny, AuW), AU(6b2db0, AuAny, AuW), gone, AU(cd2b50, AuAny, AuW), AU(6835a0, AuAny, AuW), AU(6ac050, AuAny, AuW)}, {0x13ce94c}, 2000},
            {0xaf3f10, apt_meshes, nothing, wordy_texts({gone, AU(800940, AuAny, AuW)}), {0x13ce450}, 1000},
            {0x709c50, apt_placed, nothing, {AU(be83b0, AuAny, AuW, AuIn<1>), {0xbe8870, (void *)apt_forgot}, AU(880f60, AuAny, AuW), gone, AU(be88b0, AuAny, AuW), AU(8fb110, AuAny, AuW)}, {0x1310f90}, 1000},
            {0x709e10, apt_placing, given, {AU(be83b0, AuAny, AuW, AuIn<1>), AU(be8870, AuAny, AuW), AU(880f60, AuAny, AuW), APT_KEPT(0x532a80), shown, {0xbcdfc0, (void *)re_alloc}, {0x8d63a0, (void *)apt_terrain}, known, AU(8d41b0, AuAny, AuW, AuW, AuW), AU(7096e0, AuAny, AuW, AuW, AuW, AuW, AuW)},
             {0x1310f90, 0x1311650}, 3000},
            {0xad0630, apt_turned, told_this, {{0xddcdb5, (void *)rf_print}, AU(4d7e70, AuAny, AuW, AuStr)}, {0x13ce434}, 2000},
            {0x9b26b0, apt_price, given, wordy_texts(with(with(joins, called), {{0x6be770, (void *)&rh_wrote<0x6be770, U, U>}, {0x4420e0, (void *)apt_with_wide}, {0x6ae070, (void *)&apt_text_told<0x6ae070>}})), {}, 1000},
            {0x786870, apt_staff, nothing, {AU(7861d0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(783e40, AuAny, AuW, AuW, AuW), AU(a2ccf0, AuAny, AuW), AU(a2cea0, AuAny, AuW), AU(a2d050, AuAny, AuW)}, {0x1309020, 0x1342788}, 1000},
            {0x993920, apt_opened_view, nothing, {alloc, AUC(98e940, AuMaybe<AU_A>), AU(503f60, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x1341354}, 1000},
            {0x98e4f0, apt_next, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, void *))fn)(AU_SELF, a[0], a[1], a[2], arena<void>(0x70)); }, {{0x98c7f0, (void *)apt_where}}, {0x13ce450, 0x13ce47c, 0x1341344}, 4000},
            {0x6620e0, apt_view, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x60), 0u); }, {AU(87eec0, AuAt<AU_A>, AuW), AU(838a00, AuAny, AuW, AuOutW<3>)}, {0x1310f90}, 1000},
            {0x5c1dd0, apt_such, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)) & 0xff; }, {AUF(5bf180, AuYes, AuW, AuW)}, {0x12f5608}, 6000},
            {0xb53850, apt_group, given_both, {}, {0x13cea98}, 4000},
            {0x72d090, apt_scenery_left, nothing, {known, shown, AU(72ca50, AuAny, AuW), AU(736830, AuAny, AuW, AuW)}, {0x1310f90, 0x1306424}, 2000},
            {0x59be00, apt_coloured, nothing, {AU(59b030, AuAt<BRIEF_THINGS + 0x200>, AuW), known, {0x5d4fd0, (void *)&swift_piece<0x5d4fd0, 9>}, AU(5bd860, AuAny, AuW, AuW), {0x5d5030, (void *)&swift_piece<0x5d5030, 9>}, {0x5d49d0, (void *)&swift_piece<0x5d49d0, 4>}}, {0x12f5638, 0x12f5608}, 4000},
            {0x5aa810, apt_photo, says, {AU(59b030, AuMaybe<BRIEF_THINGS + 0x200>, AuW), {0x5d4fd0, (void *)&swift_piece<0x5d4fd0, 9>}, AU(5c1010, AuNo, AuW), {0x5d49d0, (void *)&swift_piece<0x5d49d0, 4>}}, {0x12f54e0, 0x12f5608}, 4000},
            {0x5d6500, apt_first, [](void *fn) { return ((void(__stdcall *)(U, U))fn)(arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; }, {{0x581220, (void *)steady_level}, {0x5bf340, (void *)apt_leaned}, {0x5bf3e0, (void *)steady_turned}, AUC(bce010, AuAny, AuW)}, SWIFT_TRAIN, 2000},
            {0xb7be40, apt_group_ended, nothing, {APT_LET_GO}, {0x13cee84}, 1000},
            {0xb7bc40, apt_group_ended, nothing, {APT_LET_GO}, {0x13cee84}, 1000},
            {0x52d390, apt_look_around, says_of, {AU(510d30, AuAt<AU_A>, AuW)}, {0x12f50d4}, 8000},
            {0xac6320, apt_tile, given_this, {AU(ab23c0, AuAny, AuW, AuOut<3>, AuW, AuW)}, {0x13ce3bc}, 2000},
            {0xad7b80, apt_mixed, given_both, {{0x988f60, (void *)apt_key}}, {0x13ce47c}, 6000},
            {0xabd1c0, apt_map, [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]); }, {}, {0x13ce3bc, 0x13cdfe4}, 4000},
            {0xac02b0, apt_map, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {AU(abeac0, AuAny, AuW), AU(a9f090, AuMaybe<AU_D>, AuW, AuW), AU(abf250, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x13ce3bc, 0x13cdfe4}, 4000},
            {0xb15430, apt_food, given, {AU(b7e8a0, AuAny, AuIn<3>, AuW), AU(b7a5a0, AuAny, AuW), AU(b47380, AuAny, AuW, AuW), alloc, AU(b14c80, AuFirst, AuW, AuW, AuW, AuW), AU(b14a70, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(b7aad0, AuAny, AuW, AuW)}, {0x13ce714}, 3000},
            {0x9d7e70, apt_smoke, nothing, {APT_KEPT(0x9d7430)}, {0x13ce450, 0x12f7ecc}, 1000},
            {0xb223d0, apt_together, says_both, with({{0xbce970, (void *)apt_compared}}, wordy_texts(with(called, {{0xb37f70, (void *)apt_named}}))), {}, 3000},
            {0x990400, apt_mix, given_this, wordy_texts({{0x61cb70, (void *)&wordy_in<0x61cb70>}, AU(98da70, AuAny, AuW), {0xcd25c0, (void *)apt_replaced}}), {0x1341354}, 1000},
            {0x84b430, apt_made, given, {AUC(841750, AuAny), AU(840d90, AuAny, AuW, AuW, AuW, AuW, AuB), APT_KEPT(0x733a90), AU(8335e0, AuAny, AuW, AuW)}, {0x1310f90, 0x130b5c8}, 2000},
            {0xb9f8a0, apt_first_beside, answers_of, {}, {0x13d0634}, 2000},
            {0x981b10, apt_lamp, nothing, {AU(981700, AuNo, AuW), AU(9814b0, AuAny, AuW), AU(981500, AuAny, AuW), AU(9817b0, AuAny, AuW)}, {0x13412c8}, 2000},
            {0xb93330, apt_icon, answers, wordy_texts({{0xbd12c0, (void *)rpm_with}, {0x468450, (void *)swift_said}}), {}, 1000},
            {0x573af0, apt_started, given, {AU(56a530, AuYes, AuW), AU(56b290, AuAny, AuW), AU(5173d0, AuAny, AuW)}, {0x12f5544, 0x12f50d4}, 2000},
            {0x75ee40, apt_leaves, says, {AU(7837d0, AuNo, AuW, AuW, AuW)}, {0x130694c}, 6000},
        });
    }
#endif
