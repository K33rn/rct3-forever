// More functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzs.cpp).
#if EQUIV_PART == 1
template <U AT> static U __fastcall steady_same(U self) { return dev_note(AT, self), *arena<U>(0x80); }   // (the same each time it is asked)
static void steady_made(Rng &r, U id, U kept) { swift_one(r, id, kept, true), *arena<U>(0x60) = r.next(); }
static void steady_next(Rng &r) { swift_only<0x13ce94c, 0x16c>(r), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(4, 7002030, AuAny, AuW)}), rpv_global(0x13ceee8) = r.next(); }
static void steady_row(Rng &r) { swift_only<0x130b5c8, 0x68>(r), ic_self(0x20) = ic_p(AU_A), *arena<U>(AU_A + 0x50) = (U)r.range(0, 5), ic_self(0x90) = (U)r.range(-1, 4), *arena<U>(0x60) = (U)r.range(-1, 5); }
static U __thiscall steady_train(U self, U train, U one) { return h6_note<0x4cf190>(self, train, one), dev_next() % 3 == 0 ? 0 : dev_next() % 2 ? train : dev_next(); }
static void steady_trains(Rng &r) { swift_only<0x12f5544, 0x48>(r), *arena<U>(BRIEF_THINGS + 0x6b0) = (U)r.range(-1, 2); }
static void steady_time(Rng &r) { steady_made(r, 0x13ce3bc, 0x18); }
// pieces side by side
static U __thiscall steady_piece(U self, U which) { return h6_note<0x531730>(self, which), *arena<U>(0x80); }
static void steady_nexts(Rng &r) {
    static const int WAYS[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    brief_fresh(r), rpv_global(0x130b5c8) = 1, *arena<U>(0x80) = brief_often(r) ? brief_thing(0) : 0, *arena<U>(0x60) = brief_thing(1), rpq_table(IC_SELF, swift_table(0), {AUV(0x68, 7002031, AuAny, AuW)});
    for (U k = 0; k < 2; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0xa8, brief_thing(2 + k), 1, k);
    const U one = BRIEF_THINGS + 0x4a0, other = BRIEF_THINGS + 0x6a0, way = (U)r.range(0, 4);
    *arena<U>(one + 0xc) = way;
    for (U i = 0; i < 3; i++) *arena<U>(one + i * 4) = (U)r.range(0, 9), *arena<U>(other + i * 4) = *arena<U>(one + i * 4) + (U)(way < 4 && i < 2 ? WAYS[way][i] : 0);
    if (r.range(0, 2) == 0) *arena<U>(other + (U)r.range(0, 2) * 4) += (U)r.range(-1, 1);
}
static void steady_station(Rng &r) {
    brief_fresh(r), swift_shapes(r), swift_pieces(r, 0x12f5608), *arena<U>(0x60) = brief_thing(1), swift_ref(r, BRIEF_THINGS + 0x200, 0x188, brief_often(r) ? brief_thing(2) : 0, 1, 7);
    *arena<U>(AU_A + 0x410) = r.range(0, 3) ? 0x1d : r.next();
}
static void *__cdecl steady_alloc(U size) { return size != 0x10 && dev_next() % 4 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static void steady_timing(Rng &r) {
    brief_fresh(r), swift_shapes(r), swift_pieces(r, 0x12f5608), rpv_global(0x12f54e0) = 0, swift_ref(r, IC_SELF, 0x320, brief_thing(0)), *arena<U>(0x80) = brief_often(r) ? brief_thing((U)r.range(1, 4)) : 0;
    for (U k = 0; k < 8; k++) *arena<U>(AU_A + k * 0x200 + 0xe8) = r.range(0, 5) ? r.next() : 0;
}
static void steady_design(Rng &r) { swift_only<0x130b5c8, 0x68>(r), nt_handles(), quick_link(0, 0), rpq_table(BRIEF_THINGS + 0xb8, swift_table(0), {AUV(0, 7002032, AuAny, AuW)}); 
    const U link = BRIEF_THINGS + 0xc0, next = 0x1c340, before = next + 0x10; *arena<U>(link) = ic_p(next), *arena<U>(link + 4) = ic_p(before), *arena<U>(next + 4) = *arena<U>(before) = ic_p(link); }
static void steady_watcher(Rng &r) { swift_only<0x1306ba8, 0x7c>(r), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0, 7002033, AuAny, AuW, AuW)}); }
static void steady_chosen(Rng &r) {
    swift_only<0x1310f90, 0x190>(r), ic_self(0x1a0) = r.range(0, 1) ? ic_p(AU_A) : 0, ic_self(0x198) = r.range(0, 1) ? r.next() : 0;
    rpq_table(AU_A, swift_table(0), {AUV(0, 7002034, AuAny, AuW, AuW), AUV(0xc, 7002035, AuYes, AuW, AuW)});
}
static void __fastcall steady_display(U self) { dev_note(0x836bd0, self), ic_self(0x198) = dev_next() % 2; }
static void steady_opened(Rng &r) { steady_made(r, 0x12f54e0, 0x374), ic_self(0x70) = (U)r.range(0, 1), ic_self(0x3d8) = (U)r.range(-1, 3), *arena<uint8_t>(IC_SELF + 0x861) = (uint8_t)(r.range(0, 1) * r.range(1, 255)); }
static void steady_group(Rng &r) {
    swift_only<0x13cee84, 0x8c>(r), *arena<U>(BRIEF_THINGS + 0x4c) = (U)r.range(0, 2), *arena<uint8_t>(IC_SELF + 0x94) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
    rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x20, 7002036, AuAny, AuW, AuW)});
}
static void steady_list(Rng &r) { steady_made(r, 0x12f5338, 0x218), *arena<U>(BRIEF_THINGS + 0x44) = (U)r.range(-1, 3); }
static void steady_piece_of(Rng &r, U kept) { steady_made(r, 0x130bbec, kept), rpv_global(0x130b5c8) = 1, swift_ref(r, BRIEF_THINGS, 0xa8, brief_often(r) ? brief_thing(1) : 0, 1, 1); }
static void steady_train_on(Rng &r) { steady_made(r, 0x12f5544, 0x58), *arena<U>(BRIEF_THINGS + 0x70) *= (U)r.range(0, 1); }
static void steady_markers(Rng &r) {
    steady_made(r, 0x12f5544, 0x58), rpv_global(0x12f5638) = 1, swift_ref(r, IC_SELF, 0xec, brief_thing(6), 1, 1), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002037, AuAny, AuW, AuW)});
    *arena<U>(BRIEF_THINGS + 0x6f4) = ic_p(AU_A), au_floats(r, AU_A + 0x18, AU_A + 0x1c, 90), *arena<U>(BRIEF_THINGS + 0xc00 + 0x114) = (U)r.range(-1, 4), *arena<U>(BRIEF_THINGS + 0xc00 + 0x110) = ic_p(AU_B);
    au_floats(r, AU_B, AU_B + 0xc0, 90), au_floats(r, IC_SELF + 0x68, IC_SELF + 0x74, 30), au_floats(r, 0x60, 0x70, 90);
    if (r.range(0, 5) == 0) ic_self(0x70) = 0;
}
static void steady_sound(Rng &r) { swift_only<0x1306154, 0x98>(r), *arena<U>(AU_A + 0x14) = r.range(0, 3) ? 6 : (U)r.range(0, 9), *arena<U>(AU_A + 4) = ic_p(AU_B); }
static void steady_rider(Rng &r) {
    steady_made(r, 0x12f50d4, 0xd4), rpq_table(IC_SELF, swift_table(0), {AUV(0x28, 7002038, AuAny, AuW, AuW)}), *arena<U>(BRIEF_THINGS + 0x414) = ic_p(AU_A);
    *arena<uint8_t>(IC_SELF + 0x1c1) = (uint8_t)(r.range(0, 5) == 0), ic_self(0x1c4) *= (U)r.range(0, 1), ic_self(0x160) *= (U)r.range(0, 1);
}
static void steady_leaving(Rng &r) {
    static const U STATES[] = {5, 2, 3};
    steady_made(r, 0x12f5544, 0x58), *arena<U>(BRIEF_THINGS + 0x38c) = STATES[r.range(0, 2)], ic_self(0x60) = (U)r.range(4, 5), ic_self(0x274) *= (U)r.range(0, 1);
}
template <U KEPT> static void steady_page(Rng &r) { swift_only<0x1310f90, KEPT>(r); }
static void steady_ended(Rng &r) {
    swift_only<0x130bbcc, 0xc4>(r), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x24, 7002039, AuAny, AuW, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7002040, AuAny, AuW, AuW)});
    *arena<uint8_t>(IC_SELF + 0xd4) = (uint8_t)r.range(0, 1);
}
static void steady_left(Rng &r) {
    brief_fresh(r), rpv_global(0x13d0634) = 1, ic_self(0x74) = ic_p(AU_A), ic_self(0x78) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) {
        *arena<uint8_t>(AU_A + k * 0xb8) = (uint8_t)(brief_often(r) ? r.range(1, 255) : 0), swift_ref(r, AU_A + k * 0xb8, 0x70, brief_often(r) ? brief_thing(k) : 0, 1, k);
        rpq_table(BRIEF_THINGS + k * 0x200 + 0x40, swift_table(0), {AUV(0x88, 7002041, AuAny, AuW), AUV(0x8c, 7002042, AuAny, AuW)});
    }
}
static void steady_pieces(Rng &r) { swift_train(r), swift_ref(r, IC_SELF, 0x9c, brief_often(r) ? brief_thing((U)r.range(1, 4)) : 0, 1, 6); }
static void __thiscall steady_level(U *angles) { dev_note(0x581220, 1), *(uint8_t *)angles = 0, angles[1] = dev_next() % 4 ? dev_next() | 1 : 0, angles[2] = 4; }
static void __thiscall steady_angle(U *angles, U which, float turn) { dev_note(0x581300, angles[1]), dev_note(0x581300, which), dev_note(0x581300, h6_v(turn)), *(uint8_t *)angles = 1; }
static void __thiscall steady_turned(U self, const U *angles) { dev_note(0x5bf3e0, self), dev_note(0x5bf3e0, angles[0] & 0xff), dev_note(0x5bf3e0, angles[1]), dev_note(0x5bf3e0, angles[2]); }
static void steady_friends(Rng &r) {
    brief_fresh(r), rpv_global(0x1309020) = 0, ic_self(0x30c) = r.range(0, 7) ? ic_p(AU_A) : 0;
    const U many = (U)r.range(0, 4);
    for (U k = 0; k <= many; k++) {
        U *const one = arena<U>(AU_A + k * 0x10);   // (the first is the list's own)
        one[1] = ic_p(AU_A + (k + 1) * 0x10), one[2] = ic_p(AU_B + k * 0x20), swift_ref(r, AU_B + k * 0x20, 0x14, brief_thing(k), 0, k);
        *arena<U>(BRIEF_THINGS + k * 0x200 + 0x190) = r.range(0, 2) ? 7 : (U)r.range(0, 9), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x194) = (U)r.range(0, 4);
    }
    arena<U>(AU_A + (many + 1) * 0x10)[1] = 0;
}
static void steady_family(U at, U id, bool has) {   // an object that is of a class, with its part
    U *const b = arena<U>(at);
    b[0] = ic_p(RSR_TABLES), b[6] = ic_p(at + 0x40), b[7] = 3, b[0x10] = b[0x11] = b[0x12] = 0, b[0x10 + id] = has ? ic_p(at + 0x60) : 0, b[0x1c] = 0x30;
}
static void steady_partner(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce834) = 0, rpv_global(0x13ce968) = 1, rpv_global(0x13d00a4) = 2, swift_ref(r, IC_SELF, 0xac, brief_often(r) ? brief_thing(0) : 0), swift_ref(r, IC_SELF, 0x90, brief_thing(1), 1, 1);
    *arena<uint8_t>(BRIEF_THINGS + 0xe1) = (uint8_t)(r.range(0, 2) ? r.range(1, 255) : 0), steady_family(AU_A, 2, r.range(0, 3) != 0), rpq_table(AU_B, swift_table(0), {AUV(0x50, 7002043, AuAny, AuW, AuW)});
}
static U __fastcall steady_wait(U which, U low) { return dev_note(0xb7e830, which), dev_note(0xb7e830, low & 0xff), ic_p(AU_B); }
static void steady_may(Rng &r) { swift_only<0x12f537c, 0x210>(r), ic_self(0x198) = (U)r.range(-3, 9), *arena<float>(IC_SELF + 0x22c) = (float)r.range(-3, 9); }
// places
static void steady_followed(Rng &r) {
    swift_only<0x13ce968, 0xc8>(r), rpv_global(0x13ceec4) = 1, swift_ref(r, IC_SELF, 0xe8, brief_often(r) ? brief_thing(1) : 0, 1, 1), rpq_table(BRIEF_THINGS + 0x200, swift_table(0), {AUV(0x38, 7002044, AuAny, AuW, AuIn<3>, AuW)});
    au_floats(r, IC_SELF + 0xa0, IC_SELF + 0xac, 4), au_floats(r, AU_A + 0x30, AU_A + 0x3c, 4), *arena<float>(IC_SELF + 0xd0) = r.real(0, 9), *arena<float>(0x60) = r.real(0, 1);
    for (U at : {0x40u, 0x41u}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)r.range(0, 1);
    if (r.range(0, 9) == 0) for (U i = 0; i < 3; i++) *arena<float>(AU_A + 0x30 + i * 4) = i == 0 ? 4 : 0, ic_self(0xa0 + i * 4) = 0;   // (just as far as it may be)
}
template <U AT> static void __fastcall steady_listed(U **text) { nb_note(AT, *text); }
static void __thiscall steady_filled(U self, U *text) { dev_note(0x9bfb70, self), nb_note(0x9bfb70, text), --text[0]; }
static void steady_folders(Rng &r) { brief_fresh(r), rpv_global(0x1103c58) = ic_p(AU_A), *arena<U>(AU_A + 0x34c) = ic_p(AU_C), rpv_global(0x12f8150) = r.range(0, 1) ? ic_p(AU_B) : 0; }
static void __thiscall steady_search(U *self, U **folder, U **kind) { re_note_bytes(0xbe5570, *folder), re_note_bytes(0xbe5571, *kind), self[0] = dev_next(), self[1] = ic_p(AU_A); }
static void __fastcall steady_searched(U *self) { dev_note(0xbe47b0, self[0]), dev_note(0xbe47b0, self[1]); }
static void steady_files(Rng &r) { brief_fresh(r), rpq_table(AU_A, swift_table(0), {AUV(4, 7002045, AuYes, AuW), AUV(8, 7002046, AuAny, AuW), AUV(0x10, 7002047, AuYes, AuW)}), arena<U>(0x60)[0] = wordy_any(), arena<U>(0x60)[1] = wordy_any(); }
static void steady_shape(Rng &r) {
    brief_fresh(r), rpv_global(0x130bbec) = 0, rpv_global(0x130b5c8) = 1, swift_ref(r, IC_SELF, 0x218, brief_thing(0)), swift_ref(r, BRIEF_THINGS, 0xa8, brief_thing(1), 1, 1);
    ic_self(0x200) = ic_p(AU_A), *arena<U>(AU_A + 0x24) = (U)r.range(-1, 2), *arena<uint8_t>(AU_B + 1) = (uint8_t)r.range(0, 3), arena<U>(0x60)[0] = r.range(0, 3) ? *arena<U>(BRIEF_THINGS + 0x284) : r.next(), arena<U>(0x60)[1] = r.next();
    rpq_table(BRIEF_THINGS + 0x268, swift_table(0), {AUV(4, 7002048, AuAny, AuW, AuW, AuW)}), rpv_global(0x12f4b6c) = (r.next() & 0xffff) | (U)(r.range(0, 1) * r.range(1, 255)) << 8 | (U)(r.range(0, 1) * r.range(1, 255)) << 16;
    if (r.range(0, 1)) rpv_global(0x12f4b6c) &= 0xff;
}
static void steady_coloured(Rng &r) {
    steady_made(r, 0x130b5c8, 0x68), ic_self(0x98) = (U)r.range(-2, 5), ic_self(0x9c) = (U)r.range(-2, 5);
    for (U at : {0x94u, 0xecu}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, 2) ? r.range(1, 255) : 0);
    arena<U>(0x60)[0] = (U)r.range(0, 1), arena<U>(0x60)[1] = (U)r.range(0, 1);
}
static void steady_moved(Rng &r) { steady_made(r, 0x130b5c8, 0xa8), *arena<U>(BRIEF_THINGS + 0x84) *= (U)r.range(0, 3) != 0, *arena<float>(0x60) = r.range(0, 9) ? r.real(-9, 90) : 0; }
static void steady_doors(Rng &r) {
    steady_made(r, 0x12f5544, 0x58), ic_self(0x60) = r.range(0, 4) ? 2 : (U)r.range(0, 4), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002049, AuAny, AuW, AuW)});
    rpq_table(BRIEF_THINGS + 0x140, swift_table(1), {AUV(0x3c, 7002050, AuNo, AuW), AUV(0x5c, 7002051, AuNo, AuW)});
}
static void steady_longest(Rng &r) { swift_only<0x13ce5ec, 0xac>(r), ic_self(0x108) = (U)r.range(-1, 4); }
static void steady_filled_by(Rng &r) { steady_made(r, 0x1341524, 0x34), rpv_global(0x1341548) = 1, swift_ref(r, IC_SELF, 0x18, brief_often(r) ? brief_thing(1) : 0, 1, 1), *arena<U>(0x60) = ic_p(AU_A), rpv_global(0x12f83f0) = r.next(); }
static void steady_duel(Rng &r) {
    static const float TIMES[] = {4, 5, 6, 14, 15, 16, 20};
    brief_fresh(r), *arena<U>(0x80) = r.range(0, 1) ? ic_p(AU_C) : 0, rpv_global(0x13ce90c) = 0, rpv_global(0x13ce7e0) = 1, swift_ref(r, IC_SELF, 0xac, brief_often(r) || r.range(0, 1) ? brief_thing(0) : 0), swift_ref(r, BRIEF_THINGS, 0x124, brief_thing(1), 1, 1);
    swift_ref(r, BRIEF_THINGS + 0x400, 0xac, brief_thing(3), 0, 2), *arena<U>(BRIEF_THINGS + 0x67c) = (U)r.range(3, 4), *arena<U>(BRIEF_THINGS + 0x7c) = (U)r.range(0, 6), ic_self(0x68) = r.range(0, 4) ? 0 : r.next();
    *arena<float>(IC_SELF + 0x60) = TIMES[r.range(0, 6)], *arena<float>(IC_SELF + 0xb4) = r.real(8, 11), *arena<float>(0x60) = r.real(0, 1), *arena<uint8_t>(IC_SELF + 0xb8) = (uint8_t)r.range(0, 1);
    if (r.range(0, 9) == 0) *arena<float>(IC_SELF + 0xb4) = 9.5f, *arena<float>(0x60) = 0.5f;   // (just as long as a round)
}
static U __fastcall steady_leads(U self) { return dev_note(0xb8c150, self), dev_next() % 3 - 1; }
static U __fastcall steady_owner(U self) { return dev_note(0xb7a5a0, self), *arena<U>(AU_A + 0x234) = dev_next() % 3 - 1, ic_p(AU_A); }
static void __thiscall steady_refers(U *to, U made) {
    dev_note(0xb456b0, made), to[0] = dev_next(), to[1] = ic_p(0x1c000), to[2] = ic_p(0x1c300), to[3] = ic_p(0x1c310), to[4] = (U)(uintptr_t)to, to[5] = made, *(uint8_t *)&to[6] = 1;
}
static void steady_sign(Rng &r) {
    swift_only<0x13ce94c, 0x54>(r), nt_handles(), rpv_global(0x13d0168) = 1, swift_ref(r, IC_SELF, 0x70, r.range(0, 1) ? brief_thing(1) : 0, 1, 1), rpq_table(IC_SELF, swift_table(0), {AUV(0, 7002052, AuAny, AuW, AuW)});
    *arena<U>(BRIEF_THINGS + 0x54) = ic_p(AU_B), *arena<U>(AU_B + 0x14) = r.range(0, 2) ? ic_p(AU_C) : 0, ic_self(0xa4) = r.range(0, 9) ? (U)r.range(0, 4) : r.next();
    for (U i = 0; i < 5; i++) arena<char>(AU_C)[i] = i < 4 ? (char)('a' + r.range(0, 25)) : 0;
}
static void steady_model(Rng &r) {
    swift_only<0x1310f90, 0xbc>(r), nt_handles(), *arena<U>(0x1c04c) = 0, quick_link(0xa8, 0), ic_self(0xc4) *= (U)r.range(0, 1);
    for (U k = 0; k < 2; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0xcc) = ic_p(AU_A + k * 0x100), arena<U>(AU_A + k * 0x100)[0x15] = ic_p(AU_B + k * 0x40), arena<U>(AU_A + k * 0x100)[0x14] = (U)r.range(-1, 2);
}
static void steady_added(Rng &r) {
    swift_only<0x13ce3bc, 0x74>(r), *arena<U>(BRIEF_THINGS + 0x1c4) = ic_p(AU_B), *arena<U>(AU_B + 4) = ic_p(AU_C);
}
static void steady_behind(Rng &r) { steady_piece_of(r, 0x14), swift_ref(r, IC_SELF, 0x14, brief_often(r) ? brief_thing(0) : 0), au_floats(r, BRIEF_THINGS + 0x2f0, BRIEF_THINGS + 0x330, 9); }
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_both = [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto alone = [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; };
        const auto part_of = [](U kept) { return [kept](Rng &r) { steady_piece_of(r, kept); }; };
        const std::vector<U> places = {0x130bbec, 0x130b5c8};
        const RprStubs folders = {{0x458150, (void *)&h9d_some_text<0x458150>}, {0x458130, (void *)&h9d_some_text<0x458130>}, {0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0xc03a80, (void *)wordy_folder}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        au_tests({
            {0xafe3c0, steady_next, given, {AUF(b415f0, AuAt<AU_A>, AuW, AuW, AuW, AuW, AuW), AU(b6b670, AuAny, AuW), AU(b6b5c0, AuAny, AuW, AuW, AuW, AuW)}, {0x13ce94c, 0x13ceee8}, 1000},
            {0x849ea0, steady_row, given, {AU(8335e0, AuAny, AuW, AuW)}, {0x130b5c8}, 2000},
            {0x4cffe0, steady_trains, answers, {{0x4cf190, (void *)steady_train}}, {0x12f5544}, 2000},
            {0xac5d80, steady_time, answers, {AU(aba650, AuAny, AuW, AuW)}, {0x13ce3bc}, 1000},
            {0x4e7380, steady_nexts, says_of, {{0x531730, (void *)steady_piece}}, {0x130b5c8}, 4000},
            {0x5e63f0, steady_station, given, {AU(5e3f00, AuAny, AuW, AuW, AuIn<1>, AuIn<1>, AuW)}, {0x12f5608}, 2000},
            {0x5a9ec0, steady_timing, answers, {{0x5d4fd0, (void *)&steady_same<0x5d4fd0>}, AU(59b030, AuAny, AuW), {0xbcdfc0, (void *)steady_alloc}, AU(58c500, AuAny, AuW, AuW), AU(4bf500, AuAny, AuW)}, {0x12f54e0, 0x12f5608}, 4000},
            {0x84aa80, steady_design, nothing, {AU(8055c0, AuAny, AuW, AuW), {0x805700, (void *)nt_handle}}, {0x130b5c8}, 1000},
            {0xa873a0, steady_watcher, nothing, {AU(8338b0, AuAny, AuW)}, {0x1306ba8}, 1000},
            {0x8378f0, steady_chosen, nothing, {AUC(440fd0, AuAny), AU(43ffb0, AuYes, AuW, AuW), {0x836bd0, (void *)steady_display}, AUC(41b0b0, AuAny), AU(662fe0, AuAny, AuW, AuW), AU(6b0990, AuAny, AuW), AU(67a580, AuAny, AuW, AuW)}, {0x1310f90}, 3000},
            {0x5b55c0, steady_opened, nothing, {AU(530140, AuAny, AuW), AU(5b0370, AuAny, AuW), AU(5aebb0, AuUpTo<4>, AuW), AU(5b0460, AuAny, AuW, AuW), AU(5af800, AuAny, AuW, AuW), AU(59c780, AuAny, AuW), AU(59c7e0, AuAny, AuW)}, {0x12f54e0}, 2000},
            {0xb7bd00, steady_group, says, {AU(b7a5a0, AuAny, AuW), AU(b44910, AuAny, AuW)}, {0x13cee84}, 2000},
            {0x532bb0, steady_list, nothing, {AU(4aa3e0, AuAny, AuW), AU(558380, AuAny, AuW, AuW, AuW)}, {0x12f5338}, 1000},
            {0x5928c0, part_of(0x200), given, {AU(82e090, AuAny, AuW)}, places, 1000},
            {0x4aa5b0, part_of(0x3c0), answers, {}, places, 1000},
            {0x573a40, steady_train_on, nothing, {AU(5a1b50, AuAny, AuW), AU(569e50, AuAny, AuW), AU(56b290, AuAny, AuW)}, {0x12f5544}, 1000},
            {0x568150, steady_markers, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)), 0u; }, {AU(5dbcd0, AuAny, AuW, AuInOut<1>), AU(59a1e0, AuNo, AuX, AuW, AuW, AuW, AuW), AU(561c00, AuAny, AuW, AuW, AuW)}, {0x12f5544, 0x12f5638}, 3000},
            {0x6f2740, steady_sound, answers, {AU(6fd6d0, AuMaybe<AU_A>, AuW, AuW), AU(6f0c40, AuMaybe<AU_C>, AuW), AU(708a30, AuAny, AuW, AuW, AuW)}, {0x1306154}, 2000},
            {0x52c4c0, steady_rider, nothing, {AU(506320, AuAny, AuW), {0xbcdfc0, (void *)steady_alloc}, AU(510d30, AuAny, AuW), AU(5138a0, AuUpTo<2>, AuW), AU(86d3a0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuB, AuW), AU(560fe0, AuAny, AuW, AuW), AU(869400, AuAny, AuW, AuIn<16>), AU(868000, AuAny, AuW, AuW), AU(508330, AuAny, AuW)}, {0x12f50d4}, 3000},
            {0x56a530, steady_leaving, answers, {AU(564420, AuAny, AuW), AU(5e0c10, AuAny, AuW, AuW, AuW, AuB, AuB)}, {0x12f5544}, 2000},
            {0x9a6ed0, steady_page<0x3c>, nothing, {AU(83f800, AuAny, AuW, AuW, AuW)}, {0x1310f90}, 1000},
            {0x663560, steady_page<0x28>, nothing, {AU(83f800, AuAny, AuW, AuW, AuW)}, {0x1310f90}, 1000},
            {0x84a9a0, steady_ended, [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]) & 0xff; }, {}, {0x130bbcc}, 1000},
            {0xb9f4e0, steady_left, nothing, {}, {0x13d0634}, 2000},
            {0x5d9920, steady_pieces, answers, {{0x5d4f10, (void *)&swift_piece<0x5d4f10, 9>}}, SWIFT_TRAIN, 2000},
            {0x5d5450, steady_pieces, says, {{0x5d4f10, (void *)&swift_piece<0x5d4f10, 9>}, AU(5bd710, AuYes, AuW)}, SWIFT_TRAIN, 3000},
            {0x5d6650, steady_pieces, nothing, {{0x581220, (void *)steady_level}, {0x581300, (void *)steady_angle}, {0x5bf3e0, (void *)steady_turned}, AUC(bce010, AuAny, AuW)}, SWIFT_TRAIN, 2000},
            {0x7ca7b0, steady_friends, answers, {}, {0x1309020}, 3000},
            {0xb21b90, steady_partner, given, {AU(b44da0, AuMaybe<AU_A>, AuW), AU(b7bc40, AuAny, AuW), {0xb7e830, (void *)steady_wait}, AU(b7a5a0, AuAny, AuW), AU(b47380, AuAny, AuW, AuW)}, {0x13ce834, 0x13ce968, 0x13d00a4}, 2000},
            {0x5c1330, steady_may, says, {AU(56a530, AuYes, AuW)}, {0x12f537c}, 2000},
            {0xb17710, steady_followed, given, {AU(b448b0, AuAt<AU_A>, AuW), AU(b7a5a0, AuAny, AuW), AU(b7aad0, AuAny, AuW, AuW), AU(b7cba0, AuAny, AuW, AuW)}, {0x13ce968, 0x13ceec4}, 4000},
            {0x99f6b0, steady_folders, alone, wordy_texts(with(folders, {AUC(477680, AuAny), AU(9d0ac0, AuAny, AuW, AuW), {0x9bfb70, (void *)steady_filled}, AU(6afc20, AuAny, AuW)})), {0x1103c58, 0x12f8150}, 1000},
            {0x66ffa0, steady_folders, alone, wordy_texts(with(folders, {{0x66fdf0, (void *)&steady_listed<0x66fdf0>}, AU(66cce0, AuAny, AuW)})), {0x1103c58, 0x12f8150}, 1000},
            {0x53d720, steady_files, [](void *fn) { return ((U(__stdcall *)(U, U))fn)(arena<U>(0x60)[0], arena<U>(0x60)[1]) & 0xff; }, wordy_texts({{0xbd01c0, (void *)quick_narrowed}, {0xbe5570, (void *)steady_search}, {0xbe47b0, (void *)steady_searched}}), {}, 2000},
            {0x4b4480, steady_shape, given_both, {AU(bb5130, AuAny, AuW), AU(bb3e70, AuAt<AU_B>, AuW), AU(4b1920, AuAny, AuW, AuW, AuW), AU(535610, AuAny, AuW, AuW, AuW), AU(4acc70, AuAny, AuW), AU(4acd60, AuAny, AuW), AU(4b3920, AuAny, AuW, AuW, AuW), AU(4b2f50, AuAny, AuW, AuW, AuW)}, {0x130bbec, 0x130b5c8, 0x12f4b6c}, 4000},
            {0x849ab0, steady_coloured, given_both, {AU(82fb30, AuAny, AuW, AuW, AuW), AU(82fc00, AuAny, AuW, AuW), AU(827990, AuAny, AuW, AuW), AU(82ef60, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x130b5c8}, 4000},
            {0x5c3ca0, steady_moved, given, {AU(5c17f0, AuFloat, AuW), AU(5c1770, AuFloat, AuW), AU(868000, AuAny, AuW, AuW)}, {0x130b5c8}, 4000},
            {0x562b70, steady_doors, nothing, {}, {0x12f5544}, 1000},
            {0x98dda0, steady_longest, nothing, {AU(af11a0, AuFloat, AuW), AU(98bad0, AuFloat, AuW)}, {0x13ce5ec}, 2000},
            {0x9bd0a0, steady_filled_by, says_of, {AU(9bb8e0, AuAny, AuW, AuW), AU(9bb9f0, AuAny, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW)}, {0x1341524, 0x1341548, 0x12f83f0}, 1000},
            {0xb30a40, steady_duel, given, {AU(b30030, AuMaybe<AU_B>, AuW), {0xb7bb70, (void *)&steady_same<0xb7bb70>}, AU(b7aad0, AuAny, AuW, AuW), AU(b7a600, AuMaybe<AU_D>, AuW), {0xb7a5a0, (void *)steady_owner}, AU(b34fa0, AuAny, AuW, AuW), {0xb8c150, (void *)steady_leads},
             AU(b2f730, AuAny, AuW), AU(b2f770, AuAny, AuW), AU(b34ef0, AuNo, AuW, AuW), AU(b34e60, AuYes, AuW, AuW), AU(b1bb50, AuMaybe<AU_B + 0x40>, AuW), AU(b44da0, AuAny, AuW), AU(b2f800, AuMaybe<BRIEF_THINGS + 0x400>, AuW), AU(b41ee0, AuAny, AuW, AuW), AU(b7cba0, AuAny, AuW, AuW)},
             {0x13ce90c, 0x13ce7e0}, 12000},
            {0xb45c30, steady_sign, nothing, wordy_texts({{0xbcdfc0, (void *)steady_alloc}, AU(b33d10, AuAny, AuW, AuW), AU(b849b0, AuAny, AuW, AuW, AuW, AuW), {0xb456b0, (void *)steady_refers}, {0xb44830, (void *)&auc_assigned<0xb44830>}, {0x40f730, (void *)nt_plain_gone}, AU(800860, AuAny, AuW), AU(b84390, AuAny, AuW, AuW, AuW, AuX)}),
             {0x13ce94c, 0x13d0168}, 3000},
            {0x737ce0, steady_model, given, {AU(86a0d0, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(880f60, AuAny, AuW), AU(8055c0, AuAny, AuW, AuW), {0x805750, (void *)ra_no_handle}, {0x805700, (void *)nt_handle}, {0x532a80, (void *)quick_refers}, {0x40f730, (void *)nt_plain_gone}, AU(8826f0, AuAny, AuW, AuW),
             {0xbcdfc0, (void *)steady_alloc}, AU(86d3a0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(736a90, AuAny, AuW, AuW), AU(736010, AuAny, AuW), AU(86d0a0, AuAny, AuW, AuW, AuW)}, {0x1310f90}, 3000},
            {0xa97640, steady_added, nothing, {AU(833d30, AuAny, AuW), AU(833850, AuAt<AU_A>, AuW), AU(865500, AuAny, AuW)}, {0x13ce3bc}, 1000},
            {0x5591e0, steady_behind, answers, {AUC(40a010, AuAny), AU(71b370, AuAny, AuW, AuIn<3>, AuW)}, places, 4000},
        });
    }
#endif
