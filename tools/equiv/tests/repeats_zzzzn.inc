// Nineteen more functions that ask what a thing refers to: pieces of a track built, scenery tried where it may stand, coasters found by name, rows of a show's steps (forever/src/rewrite/repeats_zzzzn.cpp).
#if EQUIV_PART == 1
static U yew_bits(float v) { U bits; memcpy(&bits, &v, 4); return bits; }
template <U AT> static U __thiscall yew_two_named(U self, U **one, U **other) { return h6_note<AT>(self), nb_note(AT, *one), nb_note(AT + 1, *other), brief_thing(5); }
template <U AT> static U __thiscall yew_line(U self, const char *line) { return h6_note<AT>(self), ra_letters(AT, line), dev_next(); }
template <U AT> static U __thiscall yew_grown(U *all, U many) { return h6_note<AT>((U)(uintptr_t)all, many), all[1] = many, dev_next(); }
// herds
static U __thiscall yew_herd(U self, U *to, U one) { return h6_note<0xaa1d90>(self, one), *to = dev_next() % 4, dev_next(); }
static void yew_herds(Rng &r) {
    const U many = (U)r.range(0, 4);
    brief_fresh(r), broom_list(AU_D, AU_A, many), rpv_global(0x10f266c) = ic_p(AU_A), rpv_global(0x13cdf10) = 0, ic_self(0x30) = ic_p(AU_B), ic_self(0x34) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) {
        const U row = AU_B + k * 0x2c, animal = BRIEF_THINGS + k * 0x200;
        *arena<U>(AU_A + 8 + k * 0x10) = ic_p(animal), *arena<U>(animal + 0x13c) = (U)r.range(-2, 3), apt_byte(r, animal + 0x48, 2);
        *arena<U>(row) = r.range(0, 1) ? (U)r.range(-1, 3) : 0, apt_byte(r, row + 4, 1), apt_byte(r, row + 5, 1), *arena<U>(row + 8) = r.range(0, 1) ? r.next() : 0, swift_ref(r, row + 0x10, 0x14, r.range(0, 5) ? brief_thing(k + 1) : 0, 0, k);
    }
}
static void yew_shown(Rng &r) { brief_fresh(r), nt_handles(), ic_self(0x180) = r.range(0, 1) ? ~0u : (U)r.range(-3, 9), heath_linked(r, IC_SELF + 0x158, 0x1310f90, r.range(0, 3) ? brief_thing(0) : 0, 0), ic_self(0x2cc) = r.range(0, 1) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(1), {AUV(0, 7002550, AuAny, AuW, AuW)}), *arena<U>(0x60) = r.range(0, 3) ? ic_p(AU_B) : 0; }
// a piece of a track
static U __thiscall yew_fits(U self, U x, U z, U *y, U *turned, U a, U b, U c, U d, U e, U f, U g) { return h6_note<0x843b20>(self, x, z, *y, *turned, a, b, c, d, e, f, g), *y = dev_next(), *turned = dev_next(), (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static U __thiscall yew_lands(U self, U who, U x, U z, U *y, U *turned, U a, U b, U c, U d, U e, U f) { return h6_note<0x843d60>(self, who, x, z, *y, *turned, a, b, c, d, e, f), dev_next(); }
static void yew_piece(Rng &r) {
    U *const a = arena<U>(0x200);
    brief_fresh(r);
    for (U k = 0; k < 12; k++) a[k] = r.next();
    for (U k : {0u, 4u, 5u, 6u, 10u}) a[k] = (a[k] & ~0xffu) | (U)r.range(0, 1);
    a[1] = ic_p(AU_A), a[3] = ic_p(AU_T), a[7] = r.range(0, 1) ? r.next() : 0, *arena<U>(AU_A + 0x34) = r.range(0, 3) ? ic_p(AU_B) : 0, *arena<U>(AU_A + 0x3c) = r.range(0, 3) ? ic_p(AU_C) : 0, apt_byte(r, AU_D + 0x14, 1), rpv_global(0x12f5608) = 0;
    rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0, 7002551, AuAny, AuW, AuW)}), rpq_table(BRIEF_THINGS + 0x40, swift_table(1), {AUV(0x24, 7002552, AuAny, AuW)});
    for (U k = 0; k < 2; k++) swift_ref(r, BRIEF_THINGS + 0x158 + k * 0x1c, 0x14, r.range(0, 2) ? 0 : brief_thing(1), 0, k);
}
static void yew_view(Rng &r) { brief_fresh(r), apt_byte(r, IC_SELF + 0x148, 3), ic_self(0x150) = r.range(0, 1) ? ic_p(AU_A) : 0, ic_self(0x14c) = r.range(0, 3) ? ic_p(AU_B) : 0, rpv_global(0x12f4f08) = r.next(), rpv_global(0x12f4f48) = r.range(0, 2) ? ic_p(AU_C) : 0; }
static void yew_shell(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), a[0] = r.range(0, 1) ? ic_p(AU_A) : 0, a[1] = r.next(), a[2] = r.next(), rpv_global(0x130b480) = ic_p(AU_C), rpv_global(0x130b464) = r.next(), rpv_global(0x12f8084) = r.range(0, 1) ? ic_p(AU_B) : 0, rpv_global(0x130ac18) = 0, broom_kind(0x10e00, (U)(r.range(0, 5) != 0), 1, 1);
    for (U at : {(U)AU_A, (U)AU_C}) rpq_table(at, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), *arena<U>(at + 4) = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0);
}
// a line cut
static U __thiscall yew_wide(U self, U *to, U **text, U font, U a, U b, U c) { return h6_note<0x692710>(self, font, a, b, c), nb_note(0x692710, *text), ((float *)to)[0] = rpx_float(), ((float *)to)[1] = rpx_float(), dev_next(); }
static U __thiscall yew_line_fits(U self, U **text, U font, U size, float room, U *many) { return h6_note<0x6927f0>(self, font, size, yew_bits(room), *many), nb_note(0x6927f0, *text), *many = dev_next() % 9, (dev_next() & ~0xffu) | dev_next() % 2; }
static void yew_cut(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), a[0] = ic_p(BRIGHT_OUT + 0x20), a[1] = ic_p(AU_A), a[2] = r.next(), *arena<float>(0x6c) = r.real(0, 300), a[4] = ic_p(AU_B), *arena<U>(AU_A) = wordy_any(), rpv_global(0x12f84c8) = r.range(0, 1) ? ic_p(AU_C) : 0;
}
static void yew_train(Rng &r) {
    static const uint8_t DOES[] = {0xa, 0xd, 0xf, 0x13, 0x16, 0x1e, 0x22, 0x24, 0x28, 0x2c, 0x2d, 0x34, 0x37, 0x3b, 0x3d, 0x45, 0x46};
    const int how = r.range(0, 3);
    brief_fresh(r), *arena<U>(0x60) = r.next(), rpv_global(0x12f537c) = 0, ic_self(0x6ac) = ic_p(AU_A), ic_self(0x6b0) = (U)r.range(0, 3), ic_self(0x38c) = (U)r.range(3, 5);
    for (U k = 0; k < 3; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, brief_thing(k), 0, k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0x34, 7002553, AuAny, AuW, AuW)}), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x60) = how == 0 ? r.range(0, 9) ? 6 : 0x1a : how == 1 ? DOES[r.range(0, 16)] : how == 2 ? r.range(0, 1) ? 0x1a : (U)r.range(0, 9) : (U)r.range(0, 0x48);
}
// steps
template <U AT, U SIZE> static U __thiscall yew_row(U *self, U a, U b, U owner) { return h6_note<AT>((U)(uintptr_t)self, a, b, owner), self[SIZE / 4 - 3] = brief_thing(dev_next() % 3), (U)(uintptr_t)self; }
static U __thiscall yew_firework(U *self, U a, U b, U owner, U part) { return h6_note<0x9a3920>((U)(uintptr_t)self, a, b, owner, part), self[0x118 / 4] = brief_thing(dev_next() % 3), (U)(uintptr_t)self; }
static U __thiscall yew_step(U track, U which) { return h6_note<0x989090>(track, which), brief_thing(3 + which % 3); }
static void yew_steps(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = (U)r.range(-1, 3), ic_self(0xe8) = ic_p(AU_A), ic_self(0xec) = (U)r.range(0, 4), ic_self(0xf4) = r.range(0, 7) ? ic_p(AU_B) : 0, rpv_global(0x13ce628) = 0, rpv_global(0x13ce5ec) = 0, rpv_global(0x13ce600) = 0, rpq_table(IC_SELF, swift_table(0), {AUV(0xe4, 7002554, AuAny, AuW)});
    rpq_table(AU_C + 0x40, swift_table(1), {AUV(0, 7002555, AuAny, AuW, AuW)}), rpq_table(AU_C, swift_table(2), {AUV(0xf8, 7002556, AuAny, AuW, AuW)}), swift_ref(r, AU_B + 0x98, 0x14, r.range(0, 5) ? brief_thing(6) : 0, 0, 4), *arena<U>(BRIEF_THINGS + 0xc4c) = ic_p(AU_B + 0x100), *arena<U>(BRIEF_THINGS + 0xc50) = (U)r.range(0, 3), swift_ref(r, AU_D + 0xbc, 0x14, r.range(0, 5) ? brief_thing(1) : 0, 0, 3);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = r.range(0, 1) ? ic_p(AU_C + 0x40) : 0;
    for (U k = 0; k < 3; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x18c) = ic_p(AU_C), *arena<U>(BRIEF_THINGS + (k + 3) * 0x200 + 0x34) = (U)r.range(0, 2), *arena<U>(BRIEF_THINGS + (k + 3) * 0x200 + 0x50) = ic_p(AU_D), swift_ref(r, AU_B + 0x100 + k * 0x1c, 0x14, r.range(0, 5) ? brief_thing(k) : 0, 0, 5 + k);
}
static void yew_pictures(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.next(), rpv_global(0x10ec9e8) = r.next(); }
static void yew_look(Rng &r) {
    brief_fresh(r), apt_byte(r, IC_SELF + 0x2c, 1), ic_self(0x11c) = r.range(0, 5) ? ic_p(AU_A) : 0, ic_self(0x124) = r.range(0, 5) ? ic_p(AU_A + 0x40) : 0, ic_self(0x120) = ic_self(0x11c) ? (U)r.range(-1, 3) : 0, ic_self(0x128) = ic_self(0x124) ? (U)r.range(-1, 3) : 0, whin_object(r, 0x133a174, AU_T), apt_byte(r, AU_T + 0x2c, 1), rpv_global(0x133a380) = r.next(), *arena<U>(AU_D + 0x170) = r.range(0, 2) ? r.next() : 0x10;
    rpq_table(AU_B, swift_table(0), {AUV(0, 7002557, AuAny, AuW, AuW)}), ic_self(0x32c) = r.range(0, 1) ? ic_p(AU_B) : 0;
    for (U k = 0; k < 4; k++) rpq_table(AU_B + 0x40 + k * 0x20, swift_table(1), {AUV(4, 7002558, AuAny, AuW)}), *arena<U>(AU_B + 0x44 + k * 0x20) = (r.next() & ~0xffffu) | (U)r.range(1, 2), ic_self(0x13c + k * 4) = r.range(0, 2) ? ic_p(AU_B + 0x40 + k * 0x20) : 0;
    for (U at : {0x3acu, 0x3a4u, 0x39cu, 0x394u, 0x388u, 0x37cu, 0x370u, 0x310u, 0x1b0u, 0x130u, 0x110u}) if (r.range(0, 1)) ic_self(at) = 0;
    ic_self(0x15c) = r.range(0, 1) ? ic_p(AU_C + 0x10) : 0, ic_self(0x14c) = r.range(0, 1) ? ic_p(AU_D + 0x10) : 0;
}
static void yew_path(Rng &r) {
    brief_fresh(r), nt_handles(), arena<U>(0x60)[0] = r.range(0, 7) ? 0x11 : r.next(), arena<U>(0x60)[1] = r.next(), heath_linked(r, IC_SELF + 0x154, 0x1310f90, r.range(0, 1) ? brief_thing(0) : 0, 0), whin_object(r, 0x1306194, AU_D), whin_object(r, 0x1306cd0, AU_C);
    for (U k = 0; k < 5; k++) { const U at = 0x20 + k * 0x14; ic_self(at == 0x70 ? 0x70 : at) = ic_p(AU_A + k * 0x20), ic_self(at + 4) = (U)r.range(0, 7); }
}
// a platform
template <U AT, U SLOT> static U __thiscall yew_end(U station, U which) { return h6_note<AT>(station, which), *arena<U>(AU_C + SLOT); }
static U *__fastcall yew_nowhere(U *to) { dev_note(0x843900, 1); for (U k = 0; k < 6; k++) to[k] = dev_next(); return to; }
static U __thiscall yew_whereabouts(U self, U *to) { h6_note<0x7002559>(self); for (U k = 0; k < 6; k++) to[k] = dev_next(); return dev_next(); }
static U *__thiscall yew_copied(U *to, const U *from) { for (U k = 0; k < 6; k++) dev_note(0x8439b0, from[k]), to[k] = from[k] ^ 0x55; return to; }
static U *__thiscall yew_side(U pieces, U *room, U which) { return h6_note<0x7338d0>(pieces, which), room[0] = dev_next(), room[1] = dev_next(), room; }
struct YewPlaced { U words[6]; };
static U __thiscall yew_arrow(U pieces, YewPlaced placed, U x, U z, U design, U a, U b) { h6_note<0x735d20>(pieces, x, z, design, a, b); for (U v : placed.words) dev_note(0x735d20, v); return dev_next(); }
static void yew_platform(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = r.range(0, 3) ? r.next() : 0, arena<U>(0x60)[1] = r.next(), due_of(r, IC_SELF, 0x130b5c8, 0, 0xa8, 0), ic_self(0x334) = (U)r.range(-2, 5), rpq_table(IC_SELF + 0x40, swift_table(0), {AUV(0x94, 7002560, AuAt<AU_A>, AuW), {0x1c, (void *)yew_whereabouts}}), rpq_table(AU_B, swift_table(1), {AUV(0x138, 7002561, AuUpTo<4>, AuW)});
    *arena<U>(AU_A + 0x18) = r.range(0, 7) ? r.next() | 0x400000 : r.next(), *arena<U>(AU_A + 0xe4) = r.range(0, 7) ? (U)r.range(2, 3) : (U)r.range(-1, 2), *arena<U>(AU_A + 0x128) = r.range(0, 1) ? r.next() | 0x18 : r.next();
    for (U k = 0; k < 2; k++) *arena<U>(AU_C + k * 4) = r.range(0, 3) ? ic_p(AU_C + 0x40 + k * 0x80) : 0;
    for (U at : {0x84u, 0x80u}) *arena<U>(AU_D + at) = (U)r.range(-3, 3);
}
// scenery held
static U __thiscall yew_tile(U self, U x, U z, U *to_x, U *to_z) { return h6_note<0x838c00>(self, x, z), *to_x = dev_next() % 9 ? dev_next() % 3 : dev_next() % 0x100, *to_z = dev_next() % 9 ? dev_next() % 3 : dev_next() % 0x100, dev_next(); }
static float __fastcall yew_metres(int height) { return dev_note(0x85cb20, (U)height), (float)height * 0.25f; }
static U __thiscall yew_above(U all, float low, float high, U x, U z) { return h6_note<0x71be20>(all, yew_bits(low), yew_bits(high), x & 0xff, z & 0xff), (dev_next() & ~0xffu) | dev_next() % 2; }
static U __thiscall yew_free(U all, U shape, float low, float high, U x, U z, U a, U b) { return h6_note<0xb9e4f0>(all, shape, yew_bits(low), yew_bits(high), x, z, a, b), (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static U __thiscall yew_may(U self, uint8_t *may) { return h6_note<0x83c520>(self, *may), *may = (uint8_t)(dev_next() % 3), (dev_next() & ~0xffu) | dev_next() % 2; }
static void yew_held(Rng &r) {
    static const U CLASSES[] = {4, 0x22, 0x2b, 0, 0x22};
    brief_fresh(r), *arena<U>(0x60) = r.range(0, 3) ? ic_p(AU_T) : 0, ic_self(0x16c) = r.range(0, 30) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 8) = (r.next() & ~0xffffu) | (U)(r.range(0, 1) ? r.range(0, 9) : 5), *arena<U>(AU_A + 0x10) = (U)r.range(0, 3), *arena<U>(AU_A + 0x14) = (U)r.range(0, 3), *arena<U>(AU_A + 0x18) = ic_p(AU_B), *arena<U>(AU_A + 0x48) = CLASSES[r.range(0, 4)];
    apt_byte(r, IC_SELF + 0x184, 3), apt_byte(r, IC_SELF + 0x1e8, 1), apt_byte(r, IC_SELF + 0x214, 1), ic_self(0x1d8) = (U)r.range(0, 1), ic_self(0x210) = (U)r.range(0, 9), ic_self(0x1dc) = (U)r.range(0, 9), ic_self(0x20c) = (U)r.range(0, 3), rpv_global(0x13063bc) = 0, swift_ref(r, IC_SELF + 0x1ec, 0x14, r.range(0, 5) ? brief_thing(0) : 0, 0, 0);
    for (U k = 0; k < 9; k++) *arena<U>(AU_B + k * 0x14) = r.range(0, 5) ? r.next() | 1 : r.next(), *arena<U>(AU_B + k * 0x14 + 4) = (U)r.range(-2, 9), *arena<U>(AU_B + k * 0x14 + 8) = (U)r.range(0, 12);
    *arena<U>(AU_C + 0x70) = (U)r.range(5, 8), *arena<U>(AU_C + 0x12c) = (U)r.range(8, 30), *arena<U>(AU_C + 0x54) = ic_p(AU_D + 0x80), apt_byte(r, AU_C + 0x14, 3), apt_byte(r, AU_C + 0x2c, 1), *arena<uint8_t>(AU_D + 0x84) = (uint8_t)r.range(3, 5), *arena<uint8_t>(AU_D + 0x85) = (uint8_t)r.range(3, 5), *arena<U>(AU_D + 0xa4) = ic_p(0x10900), whin_object(r, 0x1306194, AU_D);
    for (U k = 0; k < 25; k++) if (r.range(0, 9)) *arena<uint8_t>(0x10912 + k * 0x18) |= 2;
}
// names
static int __cdecl yew_read(const char *from, const char *how, U *to) { return ra_letters(0xddd661, from), ra_letters(0xddd661, how), *to = dev_next(), (int)dev_next(); }
static U __thiscall yew_same(U **one, U **other) { return nb_note(0xbce970, *one), nb_note(0xbce971, *other), dev_next() % 2; }
static void yew_design(Rng &r) {
    static const char *const NAMES[] = {"Design(4d,61)", "Design(4d", "It's-a long ride", "Design()", "Design(,41,,)", "", "Design(4d,61) of 9", "- '"};
    brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), ic_self(0x10) = wordy_text(NAMES[r.range(0, 7)]), gorse_loose(ic_self(0x10), r);
}
// animations
static const U YEW_KINDS[] = {0, 7, 0x2a, 0x91, 0x15b, 3};
static U __thiscall yew_can(U shape, uint8_t *can, U all) { h6_note<0x7bed40>(shape, all); for (U k = 0; k < 0x15c; k += 0x57) dev_note(0x7bed40, can[k]); for (U kind : YEW_KINDS) can[kind] = (uint8_t)(dev_next() % 4); return dev_next(); }
static U __thiscall yew_ordered(U **one, U **other) { return nb_note(0xbce970, *one), nb_note(0xbce971, *other), dev_next() % 3 - 1; }
static void yew_animations(Rng &r) {
    brief_fresh(r);
    const U name = wordy_any();
    *(U *)(uintptr_t)name = 0x4000, ic_self(0xd90) = (U)r.range(0, 6), ic_self(0xde4) = (U)r.range(0, 7), ic_self(0xf8) = r.next() | 1, apt_byte(r, IC_SELF + 0xe49, 1), apt_byte(r, IC_SELF + 0xef0, 1), ic_self(0xd9c) = r.next() | 1;
    for (U k = 0; k < 0x15c; k++) ic_self(0x2b0 + k * 8) = k < 7 ? YEW_KINDS[r.range(0, 5)] : r.next(), ic_self(0x2b4 + k * 8) = name;
    for (U k = 0; k < 5; k++) ic_self(0xe68 + k * 0x1c) = k == 0 || r.range(0, 1) ? ic_p(AU_A) : 0, ic_self(0xd94 + k * 0x10) = ic_p(AU_B + k * 0x20), *arena<U>(AU_B + 0x14 + k * 0x20) = k == 0 || r.range(0, 1) ? ic_p(AU_C) : 0;
    ic_self(0xd9c) = r.next() | 1;
}
static void yew_menu(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = 0x15301a3d + (U)r.range(-1, 4), arena<U>(0x60)[1] = r.next(), rpv_global(0x1342708) = r.next(), ic_self(0x3c) = r.range(0, 2) ? ic_p(AU_B) : 0, rpq_table(AU_A, swift_table(0), {AUV(0, 7002562, AuAny, AuW, AuW)}), rpq_table(AU_B, swift_table(1), {AUV(0xec, 7002563, AuAny, AuW, AuW)}), rpq_table(IC_SELF, swift_table(2), {AUV(0xe4, 7002564, AuAny, AuW)}); }
static U __thiscall yew_looked(U **ref) { return dev_note(0x696130, (*ref)[2]), dev_next(); }
static void yew_person(Rng &r) {
    brief_fresh(r), rpv_global(0x13064e0) = ic_p(AU_C), rpv_global(0x10ec9e8) = r.next(), *arena<U>(AU_C + 8) = elm_letters(r), *arena<U>(AU_D) = wordy_any(), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(AU_A) : 0, arena<U>(0x60)[1] = r.range(0, 3) ? ic_p(AU_D) : 0, apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_C + 4, 1);
    rpq_table(AU_B, swift_table(1), {AUV(0, 7002565, AuAny, AuW, AuW), AUV(8, 7002566, AuMaybe<0x10a00>, AuW, AuW, AuW, AuW), AUV(0xc, 7002567, AuAny, AuW)}), *arena<U>(AU_B + 4) = (r.next() & ~0xffffu) | (U)r.range(1, 2);
}
// coasters
static U __thiscall yew_track(U all, U *asked) { return h6_note<0x4a1950>(all, asked[0], asked[2], asked[7], asked[8] & 0xff, asked[6] == (U)(uintptr_t)&asked[2]), nb_note(0x4a1950, *(U **)(uintptr_t)asked[1]), asked[7] = dev_next() % 5 ? ic_p(AU_C) : 0, dev_next(); }
static U __thiscall yew_vehicle(U *coaster, U which) { return h6_note<0x5b75a0>((U)(uintptr_t)coaster, which), coaster[0x700 / 4] = which && dev_next() % 4 == 0 ? 0 : ic_p(AU_D + dev_next() % 2 * 0x100), dev_next(); }
static U yew_name(Rng &r) { static const char *const NAMES[] = {"Duck", "duCK", "Lion", ""}; return (U)(uintptr_t)NAMES[r.range(0, 3)]; }
static void yew_coaster(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f4b1c) = r.next(), rpv_global(0x12f4b34) = 0, rpv_global(0x13428d4) = r.range(0, 1) ? ic_p(AU_T) : 0, *arena<U>(AU_A) = wordy_any(), *arena<U>(AU_B) = wordy_text((const char *)(uintptr_t)yew_name(r)), *arena<U>(AU_C + 0xb4) = wordy_any();
    for (U k = 0; k < 2; k++) *arena<U>(AU_D + k * 0x100) = r.range(0, 2) ? r.range(0, 5) ? yew_name(r) : 0 : ~0u, *arena<U>(AU_D + k * 0x100 + 0xbc) = *arena<U>(AU_D + k * 0x100) == ~0u ? (U)r.range(2, 4) : (U)r.range(0, 2), *arena<U>(AU_D + k * 0x100 + 0xc0) = r.range(0, 5) ? yew_name(r) : 0;
}
// a ride's animation
static U __fastcall yew_many(U self) { return dev_note(0x4a9430, self), 1 + dev_next() % 4; }
static void yew_animation(Rng &r) {
    const U people = (U)r.range(0, 6);
    brief_fresh(r), nt_handles(), arena<U>(0x60)[0] = (U)r.range(0, 7), arena<U>(0x60)[1] = r.next(), ic_self(0xa8) = ic_p(AU_A), *arena<U>(AU_A + 0x30) = r.range(0, 2) ? r.next() & ~0x10u : r.next() | 0x10, ic_self(0x414) = (U)r.range(0, 2), ic_self(0x3a8) = ic_p(AU_B), *arena<U>(AU_B + 0x20) = ic_p(AU_C), ic_self(0x398) = ic_p(AU_A + 0x80), *arena<U>(AU_A + 0x80) = (U)r.range(0, 4);
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + k * 0xc + 4) = (U)r.range(-1, 5), *arena<U>(AU_C + k * 0xc + 8) = ic_p(AU_C + 0x40 + k * 0x20);
    ic_self(0xe4) = (r.next() & ~0x4800u) | (r.range(0, 1) ? 0x4000 : 0) | (r.range(0, 5) ? 0x800 : 0), ic_self(0x3a4) = wordy_any(), ic_self(0x294) = ic_p(AU_A + 0x100), *arena<U>(AU_A + 0x104) = r.range(0, 1) ? 0x19 : (U)r.range(0x17, 0x1b), *arena<U>(AU_T) = wordy_any();
    *arena<U>(AU_B) = ic_p(AU_D), *arena<U>(AU_B + 0x18) = ic_p(AU_D + 0x100), *arena<U>(AU_T + 0x40) = ic_p(AU_T + 0x60), *arena<U>(AU_T + 0x78) = ic_p(AU_T + 0x80), *arena<U>(AU_T + 0x80) = ic_p(AU_T + 0xa0), *arena<U>(AU_T + 0xdc) = people;
    for (U at : {(U)AU_D, (U)(AU_D + 0x100)}) *arena<U>(at + 0x50) = (U)r.range(-1, 3), *arena<U>(at + 0x54) = ic_p(AU_T + 0x40), *arena<U>(at + 0xb8) = r.range(0, 1) ? people - 4 : r.next();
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
            {0xaa1ec0, yew_herds, nothing, {alloc, AUC(bce010, AuAny, AuW), AU(aae8d0, AuAny, AuW, AuW), {0xaa1d90, (void *)yew_herd}, AU(a8afb0, AuFirst, AuW, AuW, AuW, AuW), AU(a88320, AuAny, AuW, AuW), AU(aa0600, AuAny, AuW, AuW, AuW), AU(a8a6c0, AuAny, AuW, AuW), AU(aa0a20, AuAny, AuW), AU(aa17a0, AuAny, AuW, AuW)}, {0x10f266c, 0x13cdf10}, 5000},
            {0x839660, yew_shown, given, {alloc, handle, no_handle, let_go, AUC(87c930, AuAny), AU(87c330, AuAny, AuW, AuW), AU(880f60, AuAny, AuW), AU(8826f0, AuAny, AuW, AuW), AU(6c3050, AuFirst, AuW, AuW, AuW, AuW), AU(87eec0, AuAt<AU_C>, AuW)}, {0x1310f90}, 5000},
            {0x5e7f50, yew_piece, [](void *fn) { const U *a = arena<U>(0x200); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]); }, {AU(5d4fd0, AuMaybe<AU_D>, AuW), AU(5d5030, AuMaybe<AU_C>, AuW), AU(846a90, AuAny, AuW, AuW), AU(8499a0, AuAny, AuW, AuW, AuW), AU(5e6c30, AuMaybe<BRIEF_THINGS>, AuW, AuW, AuW, AuB, AuW, AuW, AuW), AU(5c95b0, AuAny, AuW, AuW, AuW), AU(5c95e0, AuAny, AuW, AuW, AuW), AU(846a50, AuAny, AuW, AuW), AU(5d78d0, AuAny, AuW, AuW), AU(5d7980, AuAny, AuW, AuW), AUC(40e0b0, AuAt<AU_D>), AU(5d48d0, AuAny, AuW), AU(59acc0, AuAt<AU_D>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_C>, AuW), {0x843b20, (void *)yew_fits}, {0x843d60, (void *)yew_lands}, AU(5e63f0, AuAny, AuW, AuW)}, {0x12f5608}, 10000},
            {0x4d7230, yew_view, nothing, wordy_texts({alloc, window_title, {0x41cd50, (void *)moss_text_gone}, {0x503f60, (void *)moss_window}, AU(67a3b0, AuAny, AuW), AU(5a20d0, AuAny, AuW)}), {0x12f4f08, 0x12f4f48}, 3000},
            {0x81abe0, yew_shell, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, wordy_texts(with(makers, {all_there, same, AU(833a40, AuFirst, AuW, AuW, AuW, AuW), {0x81ab10, (void *)&broom_writes<0x81ab10>}, {0x659770, (void *)moss_pointers}, AU(63c840, AuFirst, AuW, AuW, AuW), {0x8088c0, (void *)rpk_field}, AU(8087e0, AuAny, AuW, AuW)})), {0x130b480, 0x130b464, 0x12f8084, 0x130ac18}, 5000},
            {0x69a000, yew_cut, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); }, wordy_texts(with(joins, {all_there, {0xbd0810, (void *)due_part}, {0x692710, (void *)yew_wide}, {0x699ea0, (void *)&rpv_new<0x699ea0, 0x12f84c8, 0x38>}, {0x6927f0, (void *)yew_line_fits}})), {0x12f84c8}, 5000},
            {0x5a43e0, yew_train, given, {AU(55fb10, AuAny, AuW)}, {0x12f537c}, 10000},
            {0x9a43b0, yew_steps, given, {all_there, child, AU(989080, AuUpTo<4>, AuW), AU(98deb0, AuUpTo<6>, AuW, AuW), {0x99be90, (void *)&yew_grown<0x99be90>}, {0x989090, (void *)yew_step}, {0x9a31d0, (void *)&yew_row<0x9a31d0, 0x13c>}, {0x9a3440, (void *)&yew_row<0x9a3440, 0x124>}, {0x9a36b0, (void *)&yew_row<0x9a36b0, 0x124>}, {0x9a3920, (void *)yew_firework}, AU(adb340, AuAny, AuW), AU(ad7780, AuAny, AuW, AuW), AU(af07c0, AuAny, AuW, AuW), AU(99c070, AuAny, AuW), AU(9a3f10, AuAny, AuW, AuW)}, {0x13ce628, 0x13ce5ec, 0x13ce600}, 5000},
            {0x4052a0, yew_pictures, answers_of, wordy_texts(with(joins, {alloc, listens, narrow, number, {0xbdbd90, (void *)reed_library}, AU(403130, AuAny, AuW), {0x6a3b60, (void *)elm_shape}, {0x403e50, (void *)&keen_ref<0x403e50>}})), {0x10ec9e8}, 1000},
            {0x91f600, yew_look, nothing, {all_there, known, AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, {0x9288f0, (void *)&rpv_new<0x9288f0, 0x133a174, 0x3f0, U, U, U>}, AU(92c5c0, AuAny, AuW, AuW), AU(94ef60, AuAny, AuW, AuW), AUC(440fd0, AuAt<AU_D + 0x100>), AU(91e410, AuAny, AuW), AU(800940, AuAny, AuW)}, {0x133a174, 0x133a380}, 5000},
            {0x7085b0, yew_path, given_two, wordy_texts({all_there, handle, no_handle, let_go, AUC(8839b0, AuAny), {0x661660, (void *)&yew_two_named<0x661660>}, AUC(708520, AuAt<AU_D>), AU(709e10, AuAny, AuW, AuW), {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, AU(7b5010, AuAny, AuW, AuW)}), {0x1310f90, 0x1306194, 0x1306cd0}, 5000},
            {0x5c2220, yew_platform, given_two, {AU(52edd0, AuAny, AuW), AUC(47dbd0, AuAt<AU_T>), AU(734360, AuAny, AuW, AuW), AU(5bffe0, AuAny, AuW), AU(5d4940, AuMaybe<AU_B>, AuW), {0x5316a0, (void *)&yew_end<0x5316a0, 0>}, {0x531730, (void *)&yew_end<0x531730, 4>}, AU(52ee80, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0x843900, (void *)yew_nowhere}, AU(532e30, AuAt<AU_D>, AuW, AuW), {0x7338d0, (void *)yew_side}, {0x8439b0, (void *)yew_copied}, {0x735d20, (void *)yew_arrow}, AU(7359a0, AuAny, AuW, AuW, AuW, AuW)}, {0x130b5c8}, 5000},
            {0x83d1f0, yew_held, says_of, {known, AUC(440fd0, AuAt<AU_C>), AU(43ffb0, AuNo, AuW, AuW), AUC(708520, AuAt<AU_D>), AUC(40a090, AuAt<AU_C>), AU(838ac0, AuUpTo<3>, AuW), AU(838b60, AuUpTo<3>, AuW), AUC(841750, AuAt<AU_C>), {0x838c00, (void *)yew_tile}, {0x85cb20, (void *)yew_metres}, AUC(40a010, AuAny), {0x71be20, (void *)yew_above}, AUC(40ea40, AuAt<AU_C>), AUF(838e00, AuNo, AuW, AuW, AuW, AuW), AUC(491140, AuAny), {0xb9e4f0, (void *)yew_free}, AUC(44cc40, AuAny), AU(48c620, AuAny, AuW, AuW, AuW, AuW), {0x83c520, (void *)yew_may}}, {0x1306194, 0x13063bc}, 20000},
            {0x66ac40, yew_design, answers_of, wordy_texts({room, narrow, ref_gone, is_there, {0x410c90, (void *)&keen_ref<0x410c90>}, {0xbd0810, (void *)due_part}, {0xbce970, (void *)yew_same}, {0xddd661, (void *)yew_read}}), {0x1303cfc}, 5000},
            {0x7469d0, yew_animations, nothing, wordy_texts({called, ref_gone, looked_at, prints, {0xbce970, (void *)yew_ordered}, {0x7bed40, (void *)yew_can}}), {}, 1500},
            {0xa255b0, yew_menu, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, wordy_texts({all_there, known, pictured, ref_gone, AU(a1b380, AuFirst, AuW, AuW, AuW, AuW), AU(a1a7d0, AuAny, AuW), AU(a24e00, AuAny, AuW, AuW), AU(a1f810, AuMaybe<AU_A>, AuW), {0x45bb70, (void *)rpn_window}, AU(642910, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}), {0x1342708}, 1000},
            {0x7489d0, yew_person, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, wordy_texts(with(joins, with(makers, {all_there, array, ref_gone, {0xbcdfd0, (void *)moor_block}, {0x6ac730, (void *)&elm_titled<0x6ac730>}, {0x41c740, (void *)elm_own_name}, AU(cd7bb0, AuAny, AuW), AU(cc0f00, AuAny, AuW), {0x696130, (void *)yew_looked}, AU(7469d0, AuAny, AuW), AU(bedac0, AuAny, AuW, AuIn<3>, AuIn<3>), AUF(bec340, AuAt<AU_B>, AuW, AuW, AuW), AUF(be8fe0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}))), {0x13064e0, 0x10ec9e8}, 1000},
            {0xa3efe0, yew_coaster, [](void *fn) { return ((U(__fastcall *)(void *, void *))fn)(arena<void>(AU_A), arena<void>(AU_B)); }, wordy_texts({alloc, room, narrow, no_handle, let_go, prints, {0x4a1950, (void *)yew_track}, AUC(8839b0, AuAny), {0x881f60, (void *)ng_text_given}, AU(5b0970, AuFirst, AuW, AuW, AuW, AuW), AU(5ab770, AuAny, AuW, AuW), AU(5a1a10, AuUpTo<4>, AuW), {0x5b75a0, (void *)yew_vehicle}, {0xa3e960, (void *)&yew_line<0xa3e960>}, {0xa3e8e0, (void *)&yew_line<0xa3e8e0>}, {0xdde005, (void *)rpn_small}}), {0x12f4b1c, 0x12f4b34, 0x13428d4}, 5000},
            {0x4b0190, yew_animation, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, wordy_texts({room, prints, any, {0x468450, (void *)rpk_told}, AU(bb5120, AuUpTo<2>, AuW), AU(4afdd0, AuAny, AuW, AuW, AuW), {0x4a9430, (void *)yew_many}, AU(4acf80, AuAny, AuW, AuW, AuW), AU(4c0850, AuAt<AU_T>, AuW)}), {}, 5000},
        });
    }
#endif
