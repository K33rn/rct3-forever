// Seventeen more functions that ask what a thing refers to: lists heard, movements, words put together, ways, lines, a device, libraries let go (forever/src/rewrite/repeats_zzzzr.cpp).
#if EQUIV_PART == 1
static void rowan_args(Rng &r, U many) { brief_fresh(r); for (U k = 0; k < many; k++) arena<U>(0x60)[k] = r.next(); }
// lists heard
template <U AT> static U *__thiscall rowan_named(U self, U *to) { return dev_note(AT, self), *to = wordy_any(), to; }
static U __thiscall rowan_maker(U all, U **name) { return dev_note(0xa2c580, all), nb_note(0xa2c580, *name), dev_next() % 3 ? 0 : dev_next() | 1; }
static U __thiscall rowan_maker_at(U all, U which) { return h6_note<0xa2af00>(all, which), dev_next() % 4 ? ic_p(0x10a00 + dev_next() % 4 * 0x80) : 0; }
static void rowan_choice(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(AU_A + (U)r.range(0, 3) * 0x200), arena<U>(0x60)[1] = r.next(), ic_self(8) = ic_p(AU_A - 0x104), ic_self(0x2c) = ic_p(AU_B - 0x104), ic_self(0x50) = ic_p(AU_C - 0x104), ic_self(0x78) = ic_p(AU_T), ic_self(0x7c) = ic_p(0x10900), ic_self(0x84) = (U)r.range(-1, 4), rpv_global(0x1342788) = ic_p(AU_T + 0x100), *arena<U>(AU_T + 0x11c) = (U)r.range(-1, 4), *arena<U>(AU_T + 0x78) = r.next();
    for (U at : {AU_A, AU_B, AU_C, AU_D}) *arena<U>(at + 0x174) = (U)r.range(0, 3), *arena<U>(at + 0x1c8) = ic_p(0x10800);
    for (U k = 0; k < 4; k++) *arena<U>(0x10800 + k * 4) = wordy_any(), *arena<U>(0x10900 + k * 4) = r.range(0, 4) ? ic_p(0x10a00 + k * 0x80) : 0, rpq_table(0x10a40 + k * 0x80, swift_table(0), {{8, (void *)&rowan_named<0x7002628>}});
    rpq_table(IC_SELF - 0x118, swift_table(1), {AUV(0xe4, 7002629, AuAny, AuW)});
}
// a movement begun
static U __thiscall rowan_let(U all, U piece) {   // (now and then the one after ends)
    h6_note<0x59dc20>(all, piece);
    for (U k = 0; k < 2; k++) {
        U *const watched = arena<U>(BRIEF_THINGS + k * 0x200 + 0x2b8);
        dev_note(0x59dc20, *watched != 0);
        if (*watched && dev_next() % 3 == 0) *(U *)(uintptr_t)*watched = 0, *watched = 0;
    }
    return dev_next();
}
static void rowan_movement(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5608) = 0, ic_self(0x144) = r.range(0, 1) ? 4 : (U)r.range(0, 5), ic_self(0x660) = r.range(0, 4) ? ic_p(0x10800) : 0, apt_byte(r, IC_SELF + 0x668, 1), rpq_table(0x10840, swift_table(0), {AUV(0x94, 7002630, AuMaybe<AU_C>, AuW)}), rpq_table(0x10e40, swift_table(1), {AUV(0x94, 7002631, AuMaybe<AU_C>, AuW)});
    swift_ref(r, 0x10800, 0x188, r.range(0, 4) ? brief_thing(0) : 0, 0, 0), swift_ref(r, 0x10800, 0x16c, r.range(0, 4) ? brief_thing(1) : 0, 0, 1);
    for (U k = 0; k < 2; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x2b8) = 0;
}
// words put together
static U *__fastcall rowan_what(U *to) { return dev_note(0x6df2f0, 1), *to = wordy_any(), to; }
static U *__fastcall rowan_money(U *to, U money) { return dev_note(0x6df770, money), *to = wordy_any(), to; }
static U *__thiscall rowan_kind(U all, U *to, U kind) { return h6_note<0x6f07f0>(all, kind), *to = wordy_any(), to; }
static void rowan_words(Rng &r) { brief_fresh(r), rpv_global(0x1304c54) = due_words(r), whin_object(r, 0x13060fc, AU_A), rpv_global(0x12f8e70) = re_text(re_one_of(RE_WORDS))[3], apt_byte(r, IC_SELF + 0x40, 1); }
// what one types with
static const U ROWAN_LAYOUTS[] = {0xe0080404, 0xe0090404, 0xe00e0804, 0x4090409};
static const U ROWAN_VERSIONS[] = {0x4020000, 0x4030000, 0x4040000, 0x5000000, 0x5010000, 0x5020000, 0x6000000, 0x4010000, 0x5030000, 0x7000000, 0x5010001};
static U __stdcall rowan_layout(U thread) { return dev_note(0xf2633c, thread), ROWAN_LAYOUTS[dev_next() % 8 ? *arena<U>(AU_T) : dev_next() % 4]; }
static U __stdcall rowan_file(U layout, char *to, U most) {
    static const char *const FILES[] = {"TINTLGNT.IME", "CINTLGNT.IME", "MSTCIPHA.IME", "PINTLGNT.IME", "MSSCIPYA.IME", "OTHER.IME"};
    return dev_note(0xbb258a, layout), dev_note(0xbb258a, most), strcpy(to, FILES[dev_next() % 6]), dev_next() % 6;
}
static int __cdecl rowan_compared(const char *one, const char *other) { return ra_letters(0xde22df, one), ra_letters(0xde22e0, other), strcmp(one, other); }
static U __stdcall rowan_about_size(const char *name, U *handle) { return ra_letters(0xbb256c, name), *handle = dev_next(), dev_next() % 6 ? dev_next() | 1 : 0; }
static U __fastcall rowan_room(U size, U file, U line) { return dev_note(0xbce020, size), dev_note(0xbce020, file), dev_note(0xbce020, line), dev_next() % 6 ? ic_p(AU_B) : 0; }
static U __stdcall rowan_about(const char *name, U handle, U size, U to) { return ra_letters(0xbb2566, name), dev_note(0xbb2566, handle), dev_note(0xbb2566, size), dev_note(0xbb2566, h6_at((void *)(uintptr_t)to)), dev_next() % 6; }
static U __stdcall rowan_fixed(U about, const char *what, U *to, U *length) { return dev_note(0xbb2560, h6_at((void *)(uintptr_t)about)), ra_letters(0xbb2560, what), *to = ic_p(AU_A), *length = dev_next(), dev_next() % 6; }
static void rowan_typing(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.range(0, 9) ? (U)r.range(0, 1) : (U)r.range(2, 3), *arena<U>(AU_T) = (U)r.range(0, 3), ic_self(0x34) = (U)r.range(0, 1), rpv_global(0x1305bec) = r.next(), rpv_global(0x1305bf0) = r.next(), rpv_global(0x1305bf4) = r.range(0, 4) ? r.next() : ROWAN_LAYOUTS[r.range(0, 3)], rpv_global(0xf2633c) = (U)(uintptr_t)&rowan_layout;
    const U version = ROWAN_VERSIONS[r.range(0, 10)];
    *arena<U>(AU_A + 8) = version >> 8 & 0xffff0000 | (r.range(0, 1) ? r.next() & 0xff00 : 0) | (version >> 16 & 0xff) | (version & 0xff) << 16;
}
// ways
static U __fastcall rowan_middle(U x, U z, U *a, U *b) { return dev_note(0xb66910, x), dev_note(0xb66910, z), *a = dev_next(), *b = dev_next(), dev_next(); }
static void rowan_smoothed(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = ic_p(AU_B), *arena<U>(AU_B + 0xe4) = ic_p(AU_C), *arena<U>(AU_C + 4) = ic_p(AU_D), *arena<U>(AU_D + 0x14) = ic_p(AU_D + 0x40), ic_self(0x17c) = ic_p(AU_A), *arena<U>(AU_A + 4) = ic_p(AU_T), *arena<U>(AU_A + 0xc) = (U)r.range(1, 5), rpq_table(IC_SELF, swift_table(0), {AUV(0x50, 7002632, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)});
    for (U k = 0; k < 5 * 0x1c; k++) *arena<U>(AU_T + k * 4) = r.next();
}
static U __thiscall rowan_steps(U *to, U many) { return h6_note<0xb0e0f0>((U)(uintptr_t)to, many), to[1] = ic_p(AU_T), dev_next(); }
static U __thiscall rowan_before(U self, const U *wanted, U *now) {
    h6_note<0x7002633>(self, wanted[3], wanted[4], wanted[8] & 0xff, wanted[0x4c / 4], wanted[0x5c / 4], wanted[0x60 / 4], wanted[0x64 / 4] == (U)(uintptr_t)wanted), dev_note(0x7002633, now[0x4c / 4]), dev_note(0x7002633, now[0x5c / 4]), dev_note(0x7002633, now[0x60 / 4]), dev_note(0x7002633, now[0x64 / 4] == (U)(uintptr_t)now);
    for (U k = 0; k < 0x17; k++) if (k != 8 && k != 14 && k != 15 && k != 0x13 && k != 0x16) dev_note(0x7002633, now[k]), now[k] = dev_next();
    return dev_note(0x7002633, now[8] & 0xff), dev_note(0x7002633, now[0x16] & 0xff), now[8] = dev_next(), now[0x16] = dev_next(), dev_next();
}
static void rowan_way(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = ic_p(AU_B), arena<U>(0x60)[2] = r.range(0, 1) ? r.next() : 0, *arena<U>(AU_A + 0x14) = (U)r.range(-1, 4), rpq_table(IC_SELF, swift_table(0), {{0x28, (void *)rowan_before}, AUV(0x20, 7002634, AuAny, AuW, AuW)});
    for (U k = 0; k < 5 * 0x1c; k++) *arena<U>(AU_T + k * 4) = r.next();
}
// a list written
template <U AT> static U __thiscall rowan_letters(U to, const char *letters, U length) { return h6_note<AT>(to, length), ra_letters(AT, letters), dev_next(); }
static void rowan_written(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.next(), ic_self(4) = ic_p(AU_A), *arena<U>(AU_A + 4) = ic_p(AU_B), *arena<U>(AU_A + 8) = (U)r.range(-1, 4), rpv_global(0x13e6b44) = 0, rpv_global(0x13e6b34) = 1, broom_kind(0x10e00, 1, 0, 1), broom_kind(0x10e80, 0, 1, 1), broom_kind(0x10f00, 0, 0, 1);
    for (U at : {0x10e00u, 0x10e80u, 0x10f00u}) *arena<U>(at + 0x40) = 0x10;
    rpq_table(AU_T, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), rpq_table(AU_T, swift_table(1), {{4, (void *)&broom_class<0x10e80>}}), rpq_table(AU_T, swift_table(2), {{4, (void *)&broom_class<0x10f00>}});
    for (U k = 0; k < 4; k++) { const U at = AU_C + k * 0x20; *arena<U>(AU_B + k * 4) = r.range(0, 5) ? ic_p(at) : 0, *arena<U>(at) = ic_p(swift_table((U)r.range(0, 2))), *arena<U>(at + 0x10) = wordy_any(); }
}
// what can be reached
static U __thiscall rowan_beside(U self, U *to, U from) { return h6_note<0x7a6a40>(self, from), *to = dev_next() % 3 ? dev_next() | 1 : 0, dev_next() % 3 ? dev_next() | 1 : 0; }
static U __thiscall rowan_reach(U self, const U *goal, U *way, U none, U most, float a, float b, U one) {
    h6_note<0x7e8e40>(self, goal[0], goal[1], goal[2] & 0xffffff, goal[3] & 0xffff, way[0], way[1], none, most, yew_bits(a), yew_bits(b), one);
    if (dev_next() % 3) way[0] = ic_p(AU_D + 0x10), way[1] = dev_next() % 9;
    return (dev_next() & ~0xffu) | dev_next() % 2;
}
static void rowan_reached(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {AUV(0x64, 7002635, AuUpTo<4>, AuW), AUV(0x68, 7002636, AuMaybe<AU_B>, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {{0xe0, (void *)rqa_thinks}}), whin_object(r, 0x130625c, AU_C), whin_object(r, 0x1309e20, AU_D), broom_list(IC_SELF + 0x50c, 0x10900, (U)r.range(0, 3)), *arena<U>(AU_D + 0xc) = r.next();
    for (U at : {0x80u, 0x84u, 0x88u}) ic_self(at) &= 0xbfffffff;
    for (U k = 0; k < 4; k++) *arena<U>(0x10908 + k * 0x10) = ic_p(0x10a00 + k * 0x20), *arena<U>(0x10a04 + k * 0x20) = r.range(0, 2) ? r.next() : ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
}
static void rowan_ends(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x130b530) = 0, rpv_global(0x130b540) = 0, swift_ref(r, IC_SELF, 0x5c, r.range(0, 3) ? brief_thing(0) : 0, 0, 0); }
// a scene ended
static std::vector<U> rowan_settings() { std::vector<U> all = {0x1103b6c, 0x12f8084, 0x13429a8, 0x1106c48}; for (U k = 0; k < 0x60; k++) all.push_back(0x10f07b8 + k * 4); return all; }
static void rowan_scene(Rng &r) {
    brief_fresh(r), rpv_global(0x1103b6c) = ic_p(0x14000), whin_object(r, 0x12f8084, AU_B), whin_object(r, 0x13429a8, AU_C), rpv_global(0x1106c48) = r.next(), ic_self(0xdc) = r.range(0, 1) ? ic_p(AU_A) : 0, rpq_table(AU_A + 0xc, swift_table(0), {AUV(0x20, 7002637, AuAny, AuW)}), rpq_table(AU_D, swift_table(1), {AUV(0, 7002638, AuAny, AuW, AuW)}), rpq_table(AU_D + 0x40, swift_table(2), {AUV(0, 7002639, AuAny, AuW, AuW)});
    for (U at = 0xe0; at < 0x13c; at += 4) ic_self(at) = r.range(0, 2) ? ic_p(AU_D + (U)r.range(0, 1) * 0x40) : 0;
    for (U k = 0; k < 0x60; k++) rpv_global(0x10f07b8 + k * 4) = r.next();
    apt_set(IC_SELF + 0x2d1, (uint8_t)(r.range(0, 5) == 0)), apt_byte(r, IC_SELF + 0x2e8, 1), *arena<uint32_t>(0x14668) = r.next(), *arena<U>(0x1466c) = r.next(), *arena<U>(0x14674) = r.next();
    if (r.range(0, 1)) ic_self(0x2e4) = 0x16;
}
// lamps
static U __fastcall rowan_looks(U *looks) { dev_note(0x827510, 1); for (U k = 0; k < 7; k++) looks[k] = 0; return dev_next(); }
static void rowan_lamps(Rng &r) {
    static const U KINDS[] = {0x2b, 0x12, 0x13, 0x14};
    static const char *const NAMES[] = {"Rock", "CapObjects", "Big CapObjects 2"};
    brief_fresh(r), arena<U>(0x60)[0] = (U)r.range(-1, 4), arena<U>(0x60)[1] = ic_p(AU_A), rpv_global(0x130b5c8) = 0, broom_kind(0x10e00, 1, 0, 1), broom_kind(0x10e80, 0, 1, 1), rpq_table(AU_T, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), rpq_table(AU_T, swift_table(1), {{4, (void *)&broom_class<0x10e80>}}), ic_self(0x16c) = ic_p(AU_C), *arena<U>(AU_C + 0x48) = KINDS[r.range(0, 5) ? 0 : 1], *arena<U>(AU_C + 0x64) = r.range(0, 5) ? (U)(uintptr_t)NAMES[r.range(0, 2)] : 0, *arena<U>(AU_C + 8) = (r.next() & 0xffff0000) | (U)r.range(0, 9), apt_byte(r, IC_SELF + 0x304, 9);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = r.range(0, 5) ? brief_thing(k) : 0, *arena<U>(BRIEF_THINGS + k * 0x200) = ic_p(swift_table(r.range(0, 5) == 0)), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x9c) = r.range(0, 5) ? ic_p(AU_D + k * 0x60) : 0, *arena<U>(AU_D + k * 0x60 + 0x48) = KINDS[r.range(0, 3)];
}
// a row that opens
static U __thiscall rowan_cell(U self, U **none, U column, U **heard, U wide, const U *place, float size, U a, U colour, U b, U one) {
    U *const its = *heard;
    h6_note<0xc69cf0>(self, column, its[0], its[1], its[2], wide, place[0], place[1], yew_bits(size), a, colour, b, one), nb_note(0xc69cf0, *none);
    if (dev_next() % 2) its[1]++;
    return dev_next();
}
static U __thiscall rowan_unheard(U *self, U how) { return h6_note<0xfb75bc>((U)(uintptr_t)self, how, self[1]), dev_next(); }
static void rowan_row(Rng &r) { rowan_args(r, 4), arena<U>(0x60)[0] = ic_p(AU_B), *arena<U>(AU_B) = wordy_any(), arena<U>(0x60)[3] = ic_p(AU_A), rpv_global(0xfb75bc) = (U)(uintptr_t)&rowan_unheard; }
// a device
static int __stdcall rowan_can(U maker, U card, U kind, U *can) {
    h6_note<0x7002640>(maker, card, kind);
    for (U k = 0; k < 0x130 / 4; k++) can[k] = dev_next();
    if (dev_next() % 2) can[0x9c / 4] |= 0x39;
    static const U SHADERS[] = {0xfffe0101, 0xfffe0100, 0xfffe0200, 0xffff0300, 0};
    can[0xc4 / 4] = SHADERS[dev_next() % 5], can[0xcc / 4] = SHADERS[dev_next() % 5];
    return dev_next() % 9 ? 0 : (int)dev_next();
}
static int __stdcall rowan_made(U maker, U card, U kind, U window, U how, const U *shows, U *to) {
    h6_note<0x7002641>(maker, card, kind, window, how, *to);
    for (U k = 0; k < 14; k++) dev_note(0x7002641, shows[k]);
    return *to = dev_next(), dev_next() % 9 ? 0 : (int)dev_next();
}
template <U AT> static U __thiscall rowan_shows(U self, U card, U window, U *asked, U *shows) {
    h6_note<AT>(self, card, window, asked[0], asked[1], asked[2], asked[3], asked[4], asked[5], asked[6] & 0xff);
    for (U k = 0; k < 14; k++) shows[k] = dev_next();
    return dev_next();
}
static void rowan_device(Rng &r) {
    rowan_args(r, 5), arena<U>(0x60)[0] = r.range(0, 2) ? ic_p(AU_B) : 0, *arena<U>(AU_B + 0xc) = (U)r.range(0, 6), ic_self(4) = ic_p(AU_A), rpv_global(0x13d3170) = r.next() & (r.range(0, 1) ? 0x0101u : 0x1u), rpv_global(0x13d3184) = (U)r.range(0, 4), rpv_global(0x10f2f6c) = r.next(), rpq_table(AU_A, swift_table(0), {{0x38, (void *)rowan_can}, {0x40, (void *)rowan_made}});
    if (r.range(0, 1)) arena<U>(0x60)[4] = 0;
}
// a line joined
static U __thiscall rowan_who(U who) { return dev_note(0x758b10, who), dev_next() % 4 ? ic_p(AU_B + 0x100 + dev_next() % 2 * 0x40) : 0; }
static U __thiscall rowan_leads(U group) { return dev_note(0x772b50, group), dev_next() % 2 ? ic_p(AU_A) : dev_next(); }
static void rowan_line(Rng &r) {
    U *const a = arena<U>(0x60), *const list = arena<U>(AU_C);
    brief_fresh(r), nt_handles(), a[0] = ic_p(AU_A), a[1] = r.next(), a[2] = ic_p(BRIGHT_OUT), rpv_global(0x130654c) = 0, rpv_global(0x130abd4) = 1, rpv_global(0x1309020) = 0, broom_kind(0x10e00, (U)(r.range(0, 5) != 0), (U)r.range(0, 1), 1), broom_kind(0x10e80, (U)(r.range(0, 5) != 0), 0, 1), ic_self(0xa8) = ic_p(AU_B), *arena<U>(AU_B + 0x30) = r.next(), apt_byte(r, AU_A + 0x120, 1);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x70, 7002642, AuYes, AuW, AuW, AuW), AUV(0x13c, 7002643, AuUpTo<2>, AuW)}), rpq_table(AU_A, swift_table(1), {{4, (void *)&broom_class<0x10e00>}});
    U *before = list;
    const U many = (U)r.range(0, 4);
    for (U k = 0; k < many; k++) {
        U *const node = arena<U>(AU_T + k * 0x10);
        before[0] = (U)ic_p(AU_T + k * 0x10), node[1] = before == list ? ic_p(AU_C) : ic_p(AU_T + (k - 1) * 0x10), node[2] = ic_p(0x10800 + k * 0x20), before = node;
        swift_ref(r, 0x10800 + k * 0x20, 0x14, r.range(0, 5) ? brief_thing(k) : 0, 0, k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(2), {{4, (void *)&broom_class<0x10e80>}});
    }
    before[0] = ic_p(AU_C + 0xc), list[3] = 0, list[4] = many ? ic_p(AU_T + (many - 1) * 0x10) : ic_p(AU_C), list[1] = 0;
}
// a hunt
static U __thiscall rowan_animal(U self) { return dev_note(0xb7a5a0, self), ic_self(0x78) == 5 && dev_next() % 5 == 0 ? 0 : ic_p(AU_B); }
static U __fastcall rowan_told(U name, U none, FeelsOne who, U text) { return dev_note(0x6205a0, name), dev_note(0x6205a0, none), nt_plain_gone(who.words), dev_note(0x6205a0, text), ic_p(AU_C); }
static U *__thiscall rowan_same(U *to, U from) { return dev_note(0x4caa70, from), feels_joined(to, nt_handle(from)); }
static U __thiscall rowan_look(U self, U a, U b, FeelsOne who, U c) { return h6_note<0x6456f0>(self, a, b, c), nt_plain_gone(who.words), self; }
static void rowan_hunt(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = r.next(), rpv_global(0x13ce74c) = 0, ic_self(0x78) = (U)r.range(0, 10), apt_byte(r, IC_SELF + 0x41, 9), apt_set(IC_SELF + 0x40, (uint8_t)(r.range(0, 9) == 0)), swift_ref(r, IC_SELF + 0x80, 0x14, r.range(0, 5) || ic_self(0x78) == 5 ? ic_p(AU_A) : 0, 0, 0);
    rpq_table(AU_A, swift_table(0), {AUV(0xc, 7002644, AuYes, AuW, AuW, AuW), AUV(0x10, 7002645, AuAny, AuW)}), rpq_table(AU_B + 0xb8, swift_table(1), {AUV(0, 7002646, AuAny, AuW, AuOutW<1>)});
}
// a pack of files ended
static void rowan_pack(Rng &r) {
    brief_fresh(r), rpq_table(IC_SELF + 0x38, swift_table(0), {AUV(8, 7002647, AuAny, AuW, AuW)}), ic_self(0xbc) = (U)r.range(-1, 3), ic_self(0xb4) = r.range(0, 5) ? ic_p(AU_A) : 0, ic_self(0xb8) = ic_self(0xb4) ? (U)r.range(-1, 3) : 0, ic_self(0xc0) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0x28) = wordy_any();
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 4) = r.range(0, 3) ? ic_p(AU_B + k * 4) : 0, *arena<U>(AU_B + k * 4) = wordy_any();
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
            {0x6e1b30, rowan_choice, given_two, wordy_texts({same, {0xa2c580, (void *)rowan_maker}, {0xa2af00, (void *)rowan_maker_at}, AU(6df9e0, AuAny, AuW, AuW), AU(6dfa50, AuAny, AuW, AuW)}), {0x1342788}, 5000},
            {0x4f6940, rowan_movement, nothing, {AU(4ee570, AuAny, AuW, AuW, AuW), AU(5bdd80, AuAny, AuW), AU(5bdd90, AuAny, AuW), {0x59dc20, (void *)rowan_let}, AU(5bffe0, AuAny, AuW), AU(59da80, AuAny, AuW, AuW), AU(4f3cf0, AuAny, AuW, AuW), AU(5d5030, AuMaybe<0x10e00>, AuW), AU(5d4fd0, AuMaybe<0x10e00>, AuW), AU(5d1590, AuAny, AuW), AU(5d15a0, AuAny, AuW), AU(5d15b0, AuAny, AuW), AU(5d15c0, AuAny, AuW), AU(4f5530, AuAny, AuW, AuW, AuW, AuW, AuW), AU(4edc80, AuAny, AuW, AuW, AuB, AuW, AuW), AU(4f5060, AuAny, AuW), AU(4f41c0, AuAny, AuW, AuW)}, {0x12f5608}, 10000},
            {0x6e7e10, rowan_words, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(BRIGHT_OUT)); }, wordy_texts({room, number, {0x6df2f0, (void *)rowan_what}, {0x6df770, (void *)rowan_money}}), {}, 1000},
            {0x69b230, rowan_typing, answers_of, {{0xbb258a, (void *)rowan_file}, {0xde22df, (void *)rowan_compared}, {0xbb256c, (void *)rowan_about_size}, {0xbce020, (void *)rowan_room}, {0xbb2566, (void *)rowan_about}, {0xbb2560, (void *)rowan_fixed}, AU(bce060, AuAny, AuW)}, {0x1305bec, 0x1305bf0, 0x1305bf4, 0xf2633c}, 20000},
            {0xb699d0, rowan_smoothed, given_two, {{0xb66910, (void *)rowan_middle}}, {}, 3000},
            {0x6d5c40, rowan_words, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(BRIGHT_OUT)); }, wordy_texts({room, all_there, AU(6ef4f0, AuFirst, AuW, AuW), {0x6f07f0, (void *)rowan_kind}}), {0x1304c54, 0x13060fc, 0x12f8e70}, 3000},
            {0xc39c30, rowan_written, given, wordy_texts({room, AU(ca55a0, AuAny, AuW, AuW), AU(ca5590, AuAny, AuW), AU(ca6460, AuAny, AuW, AuW), AU(ca55f0, AuAny, AuW, AuW), {0xca6050, (void *)&rowan_letters<0xca6050>}, {0xc38500, (void *)&rowan_named<0xc38500>}}), {0x13e6b44, 0x13e6b34}, 5000},
            {0xb77db0, rowan_way, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, {{0xb0e0f0, (void *)rowan_steps}}, {}, 3000},
            {0x7abef0, rowan_reached, answers_of, {all_there, known, handle, no_handle, let_go, AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), AU(71b370, AuMaybe<AU_T>, AuW, AuIn<3>, AuW), {0x7a6a40, (void *)rowan_beside}, AU(7e6ea0, AuFirst, AuW), {0x7e8e40, (void *)rowan_reach}, {0xddcf39, (void *)moor_each_gone}, AUC(bce010, AuAny, AuW)}, {0x130625c, 0x1309e20}, 10000},
            {0x817910, rowan_ends, nothing, {handle, let_go, side_kept, AU(81f040, AuAt<AU_B>, AuW), AUC(4751e0, AuAny), AU(81fb70, AuUpTo<2>, AuW, AuW), AU(8211f0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x130b530, 0x130b540}, 3000},
            {0xb00e70, rowan_scene, nothing, {all_there, {0x659770, (void *)&rpv_new<0x659770, 0x12f8084, 0x54, U>}, AU(6595a0, AuAny, AuW, AuW), AUC(642cb0, AuAny), AUF(4797b0, AuAny, AuW, AuB), AU(440bf0, AuAny, AuW, AuW, AuW), AUC(a63450, AuAt<AU_C>), AU(a62f30, AuAny, AuW, AuIn<3>), AU(cd2b50, AuAny, AuW), AU(6b0ea0, AuAny, AuW)}, rowan_settings(), 3000},
            {0x83a550, rowan_lamps, given_two, wordy_texts({{0xbd0960, (void *)gorse_looks}, {0x827510, (void *)rowan_looks}, AU(838ac0, AuAny, AuW), AU(838b60, AuAny, AuW), AUF(85eee0, AuYes, AuIn<7>, AuW, AuW, AuW)}), {0x130b5c8}, 10000},
            {0xc6bfe0, rowan_row, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, wordy_texts({all_there, AU(c65f20, AuAny, AuW, AuW, AuW), column, empty, {0xc69cf0, (void *)rowan_cell}, row}), {0xfb75bc}, 1000},
            {0xc045a0, rowan_device, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); }, {alloc, AUC(c34850, AuAny, AuW), AU(c03e00, AuYes, AuW, AuW), AUC(c08130, AuAny), {0xc03c60, (void *)&rowan_shows<0xc03c60>}, {0xc044e0, (void *)&rowan_shows<0xc044e0>}, AU(c03d90, AuAny, AuW, AuIn<6>, AuW), AU(c03d20, AuAny, AuW, AuIn<6>, AuW), AUC(dde54d, AuAny, AuW, AuW), AU(c03b90, AuMaybe<0x10800>, AuW), AU(c96960, AuAny, AuW, AuW, AuW, AuIn<14>, AuIn<6>), AU(c77890, AuAny, AuW, AuW, AuW, AuIn<14>, AuIn<6>), AU(c72410, AuAny, AuW, AuW, AuW, AuIn<14>, AuIn<6>)}, {0x13d3170, 0x13d3184, 0x10f2f6c}, 20000},
            {0x535cc0, rowan_line, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {all_there, {0x758b10, (void *)rowan_who}, AU(532e30, AuAny, AuW, AuW), AU(557bc0, AuAt<AU_C>, AuW), AU(533210, AuFirst, AuW), {0x772b50, (void *)rowan_leads}, AU(7f85f0, AuUpTo<2>, AuW, AuW), AU(7cae40, AuUpTo<2>, AuW), AU(7ce670, AuYes, AuW, AuW), AU(5304a0, AuAny, AuW), gone, AUC(bce000, AuAny, AuW)}, {0x130654c, 0x130abd4, 0x1309020}, 20000},
            {0xb14570, rowan_hunt, given, {alloc, {0xb7a5a0, (void *)rowan_animal}, AU(b47380, AuAny, AuW, AuW), AUF(b7e830, AuAny, AuW, AuB), AU(b13700, AuAny, AuW, AuW, AuW), AU(b7aad0, AuAny, AuW, AuW), AU(b1ae90, AuFirst, AuW, AuW, AuW, AuW), AU(b1b140, AuAny, AuW, AuW, AuW), AUC(ddedd7, AuAny), AU(b13ea0, AuAny, AuW), AU(b15a30, AuMaybe<AU_D>, AuW), AU(b12d40, AuYes, AuW, AuX), AU(b29210, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW), AU(b3c980, AuAny, AuW), {0x6205a0, (void *)rowan_told}, {0x40f6e0, (void *)&feels_of}, {0x4caa70, (void *)rowan_same}, {0x6456f0, (void *)rowan_look}, AU(44c990, AuMaybe<AU_D>, AuW), AU(b12b40, AuAny, AuW)}, {0x13ce74c}, 20000},
            {0x496690, rowan_pack, nothing, wordy_texts(with(streams, {AUC(496040, AuAny), AU(be8230, AuAny, AuW, AuW, AuW), {0xbd9ad0, (void *)rpl_no_source}, AU(be83b0, AuAny, AuW, AuW), AU(be88b0, AuAny, AuW), AU(c21040, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW)})), {}, 3000},
        });
    }
#endif
