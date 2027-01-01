// A wish watched, the next piece shown, a line with pictures, a file looked for, an animal put in, a dance, a shader's colours (forever/src/rewrite/repeats_zzzzzzzc.cpp).
#if EQUIV_PART == 1
// a famous guest's wish
struct BryonyRef { U words[5]; };
static U __thiscall bryony_square(U self, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)dev_next(), *row = (uint8_t)dev_next(), dev_next(); }
static U __thiscall bryony_wishes(U *self, U none) { return dev_note(0x6ef4f0, none), rpv_global(0x13060fc) = (U)(uintptr_t)self, dev_next(); }
static U __thiscall bryony_says(U self, U which, BryonyRef who, BryonyRef other) { h6_note<7003918>(self, which); for (const BryonyRef *one : {&who, &other}) dev_note(7003918, h6_at((void *)(uintptr_t)one->words[1])); return nt_plain_gone(who.words), nt_plain_gone(other.words), dev_next(); }
static U __fastcall bryony_told(const char *name, U none, BryonyRef who) { return ra_letters(0x620470, name), dev_note(0x620470, none), dev_note(0x620470, h6_at((void *)(uintptr_t)who.words[1])), nt_plain_gone(who.words), dev_next(); }
static U __fastcall bryony_litter(const U *place, U *kinds, U reach) { for (U k = 0; k < 3; k++) dev_note(0x79c0a0, place[k]); dev_note(0x79c0a0, kinds ? 1 : 0), dev_note(0x79c0a0, reach); if (kinds) for (U k = 0; k < 6; k++) dev_note(0x79c0a0, kinds[k]), kinds[k] = dev_next() % 5; return dev_next() % 7; }
static U *__thiscall bryony_seeks(U *self, U far_off, const U *place, U what, U seen, U ride) { dev_note(0x6f2490, far_off); for (U k = 0; k < 3; k++) dev_note(0x6f2490, place[k]); h6_note<0x6f2490>(what, seen, ride); for (U k = 0; k < 11; k++) self[k] = dev_next(); return self; }
static U __thiscall bryony_sought(U self, const U *search) { h6_note<0xb6c2e0>(self), dev_note(0xb6c2e0, search[0]); const U found = dev_next() % 2; for (U k = 0; k < 4; k++) *arena<U>(0x1470c + k * 0x10) = found; return dev_next(); }
static U __thiscall bryony_rated(U *to, U what) { dev_note(0x6f0f60, what), *(float *)to = rpx_float(); for (U k = 1; k < 7; k++) to[k] = dev_next(); *(uint8_t *)&to[7] = (uint8_t)(dev_next() % 3); return dev_next(); }
static void bryony_wish(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = ic_p(0x14000), *arena<float>(0x1400c) = r.real(0, 2), rpv_global(0x13060fc) = aspen_or_none(r, 0x14100), rpv_global(0x1106c54) = aspen_or_none(r, 0x14200), *arena<float>(0x14248) = r.real(0, 500), rpv_global(0x130abd4) = 1, betony_grid(r, 2);
    U *const self = &ic_self(0);
    self[-8] = (U)(r.range(0, 5) ? r.range(0, 1) : 5);
    rsr_ref(r, IC_SELF + 0x10, r.range(0, 3) ? ic_p(0x14300) : 0, 1, AU_D);
    if (!r.range(0, 2)) *arena<U>(AU_D + 0xc) = 0;
    rpq_table(0x14300, swift_table(3), {AUV(0x34, 7003919, AuFloat, AuW), {0xe0, (void *)bryony_says}}), *arena<U>(0x14490) = (const U[]){8, 0x13, 0xa, 0x103, 7}[r.range(0, 4)], *arena<U>(0x144c0) = ic_p(0x14f00), *arena<U>(0x14f0c) = aspen_or_none(r, 0x14f40);
    for (U at : {0x60u, 0x61u, 0xccu}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, 2) ? 0 : r.range(1, 255));
    for (U at : {0x80u, 0x8cu, 0xa8u}) *arena<uint8_t>(IC_SELF + at) = 0;
    *(float *)&ic_self(0xd8) = r.real(0, 700), *(float *)&ic_self(0x68) = r.real(-4, 2), ic_self(0x6c) = r.next();
    for (U at : {0x70u, 0xacu, 0xa0u, 0x78u, 0x7cu, 0x94u}) *(float *)&ic_self(at) = r.real(0.1f, 5);
    ic_self(0x88) = (U)r.range(-40, 90), ic_self(0xb0) = ic_p(0x14600), ic_self(0xb4) = (U)r.range(1, 4);
    const U found = (U)r.range(0, 1) * r.next();
    for (U k = 0; k < 4; k++) *arena<U>(0x14604 + k * 0x14) = ic_p(0x14700 + k * 0x10), *arena<U>(0x1470c + k * 0x10) = k + 1 == ic_self(0xb4) ? found : r.next();
    rpq_table(0x15140, swift_table(4), {AUV(0x3c, 7003920, AuYes, AuW), AUV(0x5c, 7003921, AuYes, AuW)});
}
// the next piece shown
static U __thiscall bryony_ghost(U *self, U piece, uint8_t ends, U from, U ride, U one) { h6_note<0x844c40>(piece, ends, from, ride, one); for (U k = 1; k < 17; k++) self[k] = dev_next(); self[0] = ic_p(swift_table(3)), self[13] = ic_p(0x16c00), self[15] = dev_next() % 2 ? ic_p(0x16c40) : 0; return (U)(uintptr_t)self; }
static U *bryony_turned(U *to) { for (U r = 0; r < 3; r++) for (U k = 0; k < 3; k++) ((float *)to)[r * 4 + k] = rpx_float(); return to; }
static U __thiscall bryony_middle(U self, U high, float *place, U *turn) { h6_note<0x5d0420>(self, high); for (U k = 0; k < 3; k++) place[k] = rpx_float(); return bryony_turned(turn), turn[12] = 0, dev_next(); }
static U __thiscall bryony_origin(U self, float *to) { h6_note<0x843c30>(self, ((U *)to)[3]); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return dev_next(); }
static U __thiscall bryony_end(U self, float *to, uint8_t how) { h6_note<0x5cfd40>(self, how); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return (U)(uintptr_t)to; }
static U *__thiscall bryony_turn(U self, U *to, uint8_t how) { return h6_note<0x5d00f0>(self, how), to[12] = dev_next(), bryony_turned(to); }
static void bryony_shown(Rng &r) {
    strewn_args(r, 1), nt_handles(), apt_byte(r, 0x60, 1), ic_self(0x148) = ic_p(0x14000), rpv_global(0x12f54e0) = 1, rpq_table(0x14400, swift_table(3), {AUV(0, 7003922, AuAny, AuW, AuW), AUV(0x14, 7003923, AuAny, AuW, AuW, AuW)}), ic_self(0x65c) = aspen_or_none(r, 0x14400);
    ic_self(0x144) = (const U[]){1, 3, 3, 3, 4, 6, (U)r.range(0, 7)}[r.range(0, 6)], ic_self(0x5cc) = ic_p(0x15800), ic_self(0x5dc) = r.range(0, 1) ? 0 : r.next(), ic_self(0x60c) = r.range(0, 1) ? 0 : ic_p(0x15000), ic_self(0x614) = ic_p(0x14080), *arena<U>(0x14080) = r.range(0, 3) ? ic_p(0x15000) : 0, apt_byte(r, IC_SELF + 0x610, 1), apt_byte(r, IC_SELF + 0x668, 1), apt_byte(r, IC_SELF + 0x658, 1);
    const U pieces = (U)r.range(0, 3);
    ic_self(0x7c8) = ic_p(0x14800);
    for (U k = 0; k < 4; k++) *arena<U>(0x14800 + k * 0x10) = k < pieces ? ic_p(0x14810 + k * 0x10) : 0;
    for (U k = 0; k < 3; k++) {   // pieces that may be next, with the node that each has first and last
        const U at = 0x15000 + k * 0x100;
        *arena<U>(at) = ic_p(at + 0x40), *arena<U>(at + 0x10) = ic_p(at + 0x50), *arena<U>(at + 0x18) = ic_p(0x16600), *arena<U>(at + 0x40) = ic_p(at + 0x50), *arena<U>(at + 0x48) = ic_p(at + 0x80), *arena<U>(at + 0x54) = ic_p(at + 0x40), *arena<U>(at + 0x58) = ic_p(at + 0x80);
        for (U i : {0x34u, 0x3cu}) *arena<U>(at + 0x80 + i) = r.range(0, 1) ? 0 : r.next();
        for (U i : {0x38u, 0x40u}) apt_byte(r, at + 0x80 + i, 1);
    }
    rsr_ref(r, 0x15b64, r.range(0, 1) ? ic_p(0x15f00) : 0, 1, AU_D), *arena<U>(0x15b78) = 0, *arena<U>(0x15ef4) = ic_p(0x16000), *arena<U>(0x16040) = aspen_id(r) * (U)r.range(0, 1), *arena<U>(0x160b0) = aspen_id(r) * (U)r.range(0, 1), *arena<float>(0x16198) = r.real(-2, 9), *arena<uint8_t>(0x16401) = (uint8_t)r.range(0, 3);
    *arena<U>(0x16608) = ic_p(0x16700), *arena<U>(0x16710) = (U)r.range(0, 4);
    static const U WINDOWS[] = {0x1d8, 0x204, 0x1f4, 0x1e4, 0x214, 0x1cc};
    for (U k = 0; k < 6; k++) ic_self(WINDOWS[k]) = ic_p(0x17000 + k * 0x100), sweetflag_window(r, 0x17000 + k * 0x100);
}
// a line with pictures in it
static U __thiscall bryony_glyph(U self, U letter, U font, U none) { return h6_note<7003924>(self, letter, font, none), dev_next() % 9 == 0 ? 0 : ic_p(0x14800 + letter % 4 * 0x40); }
static U *__thiscall bryony_rest(U **text, U *to, U from, U many) { return nb_note(0xbd0810, *text), dev_note(0xbd0810, from), dev_note(0xbd0810, many), *to = wordy_any(), to; }
static U __fastcall bryony_braced(U **to, U **text) { static const char *const NAMES[] = {"{", "", "C3", "C9", "Cx", "Coin", "C", "{C", "D1", "C0"}; return nb_note(0xbd77c0, *text), *to = re_text(NAMES[dev_next() % 10]), dev_next(); }
static U __thiscall bryony_clear(U *colour, U clear) { return dev_note(0x413cc0, *colour), dev_note(0x413cc0, clear), *colour = dev_next(); }
static U __thiscall bryony_picture(U self, const char *name) { return h6_note<0xbd5110>(self), ra_letters(0xbd5110, name), dev_next() % 3 == 0 ? 0 : ic_p(0x14a00); }
static float *__thiscall bryony_size(U self, float *to) { return h6_note<0xbe68a0>(self), to[0] = rpx_float(), to[1] = rpx_float(), to; }
struct BryonySettings { const U *each[16]; };
static U *__thiscall bryony_paint(U *room, BryonySettings all) { return dev_note(0xbd80a0, *all.each[0]), room[0] = dev_next(), room; }
static U __thiscall bryony_textured(U self, U picture, const U *paint) { return h6_note<7003925>(self, picture, *paint), dev_next(); }
struct BryonyRect { U words[4]; };
static U __thiscall bryony_drawn(U self, BryonyRect to, BryonyRect from, uint8_t how) { h6_note<7003926>(self, how); for (U k = 0; k < 4; k++) dev_note(7003926, to.words[k]), dev_note(7003926, from.words[k]); return dev_next(); }
static void bryony_line(Rng &r) {
    static const char *const LINES[] = {"{a}b c", "a {{ b", "{C1}x y", "ab", "{x}{y}{z}q ", ""};
    strewn_args(r, 7), arena<U>(0x60)[0] = ic_p(0x14000), au_floats(r, 0x14000, 0x14008, 50), arena<U>(0x60)[1] = ic_p(0x14010), *arena<U>(0x14010) = (U)(uintptr_t)re_text(LINES[r.range(0, 5)]), arena<U>(0x60)[2] = (U)r.range(0, 9), apt_byte(r, 0x6c, 2), arena<float>(0x60)[4] = r.real(-1, 2), arena<float>(0x60)[5] = r.real(-1, 9), apt_byte(r, 0x78, 1);
    rpv_global(0x13d0db8) = ic_p(0x14080), rpq_table(0x14080, swift_table(0), {{0x78, (void *)bryony_glyph}}), rpq_table(IC_SELF, swift_table(1), {{4, (void *)bryony_drawn}, AUV(8, 7003927, AuAny, AuW), {0xac, (void *)bryony_textured}});
    au_floats(r, IC_SELF + 0x58, IC_SELF + 0x70, 90), ic_self(0x7c) = ic_p(0x14100), *arena<float>(0x14100) = r.real(0.1f, 3), *arena<U>(0x1410c) = (U)r.range(0, 0x20), *arena<U>(0x14168) = ic_p(0x15000), *(float *)&ic_self(0x90) = r.real(0.2f, 3), *(float *)&ic_self(0x94) = r.range(0, 1) ? 0 : r.real(0.2f, 3);
    const auto glyph = [&](U at) { au_floats(r, at, at + 8, 20), *arena<uint16_t>(at + 0xa) = (uint16_t)r.range(-1, 2), au_floats(r, at + 0xc, at + 0x24, 1); };
    for (U k = 0; k < 4; k++) glyph(0x14800 + k * 0x40);
    for (U k = 0; k <= 0x20; k++) glyph(0x15000 + k * 0x24);
    glyph(0x14a00), *arena<U>(0x14a28) = aspen_or_none(r, 0x14f00), *arena<float>(0x14a2c) = r.real(0.1f, 2);
}
// a file looked for
static U bryony_bytes() { static const char *const NAMES[] = {"", "dir/sub\\file.x", "c:/a", "plain", "a/b", "/x"}; return (U)(uintptr_t)re_text(NAMES[dev_next() % 6], true); }
static U __fastcall bryony_opener(U **name) { return re_note_bytes(0xc192e0, *name), ic_p(0x14000); }
static U __thiscall bryony_opens(U self, U **name, const U *how) { return h6_note<7003928>(self), re_note_bytes(7003928, *name), dev_note(7003928, how[0]), dev_next() % 5 == 0 ? 0 : ic_p(0x14100); }
static U *__thiscall bryony_cut(U **text, U *to, U from, U many) { return re_note_bytes(0xbd0e90, *text), dev_note(0xbd0e90, from), dev_note(0xbd0e90, many), *to = bryony_bytes(), to; }
static U *__thiscall bryony_ended(U **text, U *to, const char *more) { return re_note_bytes(0x403e10, *text), ra_letters(0x403e10, more), *to = bryony_bytes(), to; }
static U *__thiscall bryony_how(U *room, U **what, U a, U b) { re_note_bytes(0xc51580, *what), dev_note(0xc51580, a), dev_note(0xc51580, b); for (U k = 0; k < 15; k++) room[k] = dev_next(); return room; }
template <U AT> static U __fastcall bryony_lists(U opener, U **text, U step) { return dev_note(AT, opener), re_note_bytes(AT, *text), dev_note(AT, step), ic_p(0x14300); }
static uint64_t __cdecl bryony_time() { dev_note(0xc1a8c0, 1); const U low = dev_next(); return (uint64_t)dev_next() << 32 | low; }
static U __fastcall bryony_step(uint8_t which) { dev_note(0xc52570, which); if (dev_next() % 6 == 0) *arena<U>(0x14114) = dev_next() % 2; if (dev_next() % 9 == 0) rpv_global(0x10f3204) += 0x1000; return dev_next(); }
static int __cdecl bryony_says_block(const char *form, U count) { return ra_letters(0xde073a, form), dev_note(0xde073a, count), 1; }
static void bryony_file(Rng &r) {
    strewn_args(r, 0), ic_self(4) = bryony_bytes(), ic_self(0x20) = bryony_bytes(), ic_self(0x30) = r.range(0, 3) ? bryony_bytes() : (++*(U *)(uintptr_t)ic_self(4), ic_self(4)), ic_self(8) = (U)(r.range(0, 2) == 0);
    const U state = ic_self(0x1c) = (U)r.range(0, 8), length = ((U *)(uintptr_t)ic_self(4))[1];
    ic_self(0x24) = (U)r.range(0, state == 5 ? 1 : 2), ic_self(0x28) = (U)r.range(1, (int)length + 1), ic_self(0x2c) = ic_p(0x14300), ic_self(0x34) = state == 2 || state == 5 ? ic_p(0x14100) : 0, ic_self(0x38) = ic_p(0x14000);
    rpq_table(0x14000, swift_table(0), {{0, (void *)bryony_opens}}), rpq_table(0x14200, swift_table(1), {AUV(4, 7003929, AuAny, AuW), AUV(8, 7003930, AuAny, AuW)}), rpq_table(0x14300, swift_table(2), {AUV(4, 7003931, AuMaybe<0x14000>, AuW), AUV(8, 7003932, AuAny, AuW)}), apt_byte(r, 0x14310, 5), *arena<U>(0x14114) = (U)(r.range(0, 3) == 0), *arena<U>(0x14128) = ic_p(0x14200);
    rpv_global(0x13e6cd8) = ic_p(0x14200), rpv_global(0x13e6cf4) = r.next(), rpv_global(0x13e6cf0) = r.next(), rpv_global(0x13e6c54) = r.next(), rpv_global(0x13e6ce0) = r.next(), rpv_global(0x13e6ce4) = r.next(), rpv_global(0x10f3204) = r.next(), *(float *)(uintptr_t)0x13e6cec = r.real(0, 0.5f), rpv_global(0x13e6ce8) = r.next(), rpv_global(0x13e6c38) = r.next(), rpv_global(0x13e6c3c) = r.next();
    *(float *)(uintptr_t)0x10f31fc = r.real(0, 900), rpv_global(0x10f32bc) = r.range(0, 4) ? 0xff : (U)r.range(0, 31), rpv_global(0x10f32c0) = (U)r.range(0, 2);
    const int few = r.range(0, 2) ? 3 : 31;
    for (U k = 0; k < 32; k++) {
        const U at = 0x14400 + k * 0x40;
        rpv_global(0x13e6bb8 + k * 4) = ic_p(at), *arena<U>(at + 8) = (U)r.range(-1, 1), *arena<float>(at + 0xc) = (float)r.range(0, 2), *arena<U>(at + 0x14) = r.range(0, 3) ? 5 : (U)r.range(0, 6), *arena<float>(at + 0x24) = (float)r.range(0, 3);
        *arena<U>(at + 0x10) = (int)k > few ? r.next() | 0x2000 : r.next() & ~0x2020u;
    }
}
// an animal put in
static U __fastcall bryony_rows(U what, U none, U *to) { dev_note(0x7c2ff0, what & 0xff), dev_note(0x7c2ff0, none & 0xff); for (U k = 0; k < 5; k++) to[k] = ic_p(0x14800 + k * 0x40); return (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
template <U AT, U SIZE> static U __thiscall bryony_animal(U *self, U a, U b, U c) {
    dev_note(AT, a), dev_note(AT, b), dev_note(AT, c);
    for (U k = 0; k < SIZE / 4; k++) self[k] = k * 0x1234567;
    for (U k = 0; k < 5; k++) { U *const link = self + (0x12c + k * 0x14) / 4, *const ring = arena<U>(0x15000 + k * 0x10); link[0] = link[1] = (U)(uintptr_t)ring, ring[0] = ring[1] = (U)(uintptr_t)link, link[-1] = ic_p(0x15100), link[-2] = ic_p(swift_table(3)); }
    return *(uint8_t *)&self[11] = (uint8_t)dev_next(), (U)(uintptr_t)self;
}
static U __thiscall bryony_called(U self, U *name) { return h6_note<0x7cd6e0>(self), nb_note(0x7cd6e0, name), --name[0], dev_next(); }
static void bryony_put(Rng &r) { strewn_args(r, 0), nt_handles(), betony_grid(r, 2), rpq_table(0x15200, swift_table(3), {AUV(0, 7003933, AuAny, AuW)}), rpv_global(0x1106c54) = aspen_or_none(r, 0x14200), rpv_global(0x1306488) = (U)r.range(0, 1000), rpv_global(0x1306b94) = (U)r.range(0, 1000), *arena<U>(0x60) = (U)r.range(-2, 3); }
struct BryonySeldom { typedef U T; static U out(U) { return dev_next() % 4 ? dev_next() & 0xffff : ~0u; } };
// a dance
static U __fastcall bryony_sparks(U of) { return dev_note(0x471be0, of), of ? ic_p(0x14600) : 0; }
static U __thiscall bryony_pose(U self, float *to, U how) { h6_note<0x7ce320>(self, how); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static void bryony_dance(Rng &r) {
    static const U MOVES[] = {0x20, 0x21, 0xaf, 0xb0, 0x2b, 0x22, 0xb1, 0x23, 0x30, 1, 0xa};
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), arena<float>(0x60)[1] = r.real(0, 2), quick_link(0x16c, 1), rpv_global(0x10edbc0) = (U)r.range(0, 1), rpv_global(0x10edbd0) = (U)r.range(0, 1);
    const int who = r.range(0, 2);
    ic_self(0x118) = ic_p(0x14300), ic_self(0x12c) = ic_p(0x14310), ic_self(0x104) = ic_p(0x14320), ic_self(0x170) = ic_p(0x14330), *arena<U>(0x1430c) = who == 0 ? ic_p(0x14000) : r.range(0, 1) ? 0 : 7, *arena<U>(0x1431c) = who == 1 ? ic_p(0x14000) : 9, *arena<U>(0x1432c) = aspen_id(r), *arena<U>(0x1433c) = r.range(0, 1) ? 0 : ic_p(0x14600);
    ic_self(0x48) = (U)r.range(1, 5), ic_self(0x168) = (U)r.range(0, 5), ic_self(0xe4) = (U)r.range(0, 6), ic_self(0xe8) = (U)r.range(0, 7), ic_self(0x158) = MOVES[r.range(0, 10)], apt_byte(r, IC_SELF + 0x180, 1), *(float *)&ic_self(0x184) = r.real(-1, 3);
    *arena<U>(0x140b8) = MOVES[r.range(0, 10)], *arena<float>(0x140bc) = r.real(0, 9), *arena<U>(0x140ec) = aspen_id(r) * (U)r.range(0, 1), apt_byte(r, 0x14500, 1), *arena<U>(0x14318) = ic_p(0x14300), au_floats(r, 0x14864, 0x14868, 9), au_floats(r, 0x14884, 0x14888, 9);
}
// a shader's colours
static U __stdcall bryony_sent(U device, U first, const U *from, U many) { h6_note<7003934>(device, first, many); for (U k = 0; k < many * 4 && k < 64; k++) dev_note(7003934, from[k]); return dev_next(); }
static void bryony_colours(Rng &r) {
    strewn_args(r, 1), apt_byte(r, 0x60, 2), apt_byte(r, IC_SELF + 0x4e8, 1), ic_self(0x1cbc) = r.range(0, 1) ? 0 : r.next(), ic_self(0x1cb4) = (U)r.range(0, 2), ic_self(0x1ccc) = ic_p(0x14000), ic_self(0x2144) = aspen_or_none(r, 0x14100), ic_self(0x2140) = ic_p(0x14300), ic_self(0x24c) = ic_p(0x14380), ic_self(0x21a0) = ic_p(0x15000);
    rpq_table(0x14380, 0x16000, {{0x1b4, (void *)bryony_sent}}), *arena<U>(0x14010) = (U)r.range(0, 4), *arena<U>(0x14014) = ic_p(0x14040), *arena<uint16_t>(0x14018) = (uint16_t)r.range(0, 12), *arena<uint16_t>(0x1401a) = (uint16_t)r.range(0, 14);
    for (U k = 0; k < 4; k++) {
        uint16_t *const given = arena<uint16_t>(0x14040 + k * 8);
        given[0] = (uint16_t)r.range(0, 3), given[1] = (uint16_t)r.range(0, 3), given[2] = (uint16_t)r.range(0, 12), given[3] = (uint16_t)r.range(0, 3);
        ic_self(0x2100 + k * 4) = ic_p(0x14400 + k * 0x40), au_floats(r, 0x14400 + k * 0x40, 0x14440 + k * 0x40, 1);
    }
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
            {0x6f7ac0, bryony_wish, given, {all_there, known, handle, let_go, no_handle, BETONY_LAND, {0x6ef4f0, (void *)bryony_wishes}, AU(6ef4a0, AuUpTo<2>, AuW), AUC(444090, AuAt<0x14200>), {0x620470, (void *)bryony_told}, AU(6f7330, AuAny, AuW), AU(7f8620, AuAny, AuW, AuW), AU(7f8660, AuAny, AuW, AuW), {0x79c0a0, (void *)bryony_litter}, AU(4bd9d0, AuMaybe<0x15000>, AuW), AU(baef20, AuAny, AuW), {0x6f2490, (void *)bryony_seeks}, {0xb6c2e0, (void *)bryony_sought}, {0x6f2640, (void *)&re_struct_gone<0x6f2640>}, AU(7f8350, AuFloat, AuW), {0x8bcc90, (void *)bryony_square}, AUC(841750, AuAt<0x15f00>), AU(840740, AuFloat, AuW, AuB, AuB, AuW), AU(448200, AuMaybe<0x15000>, AuW), {0x6f0f60, (void *)bryony_rated}, AU(6f7840, AuAny, AuW, AuW), AU(6f7900, AuAny, AuW, AuW), AU(436660, AuMaybe<0x15000>, AuW), AU(7f86d0, AuAny, AuW)}, {0x13060fc, 0x1106c54, 0x130abd4, 0x1311650}, 150000},
            {0x4f41c0, bryony_shown, given, {all_there, known, AU(4bb920, AuAny, AuW, AuW, AuW), AU(4bbae0, AuAny, AuW, AuW), AU(5890f0, AuYes, AuW, AuW, AuW, AuW), AU(588f70, AuMaybe<0x15100>, AuW), AU(5d04a0, AuAny, AuW, AuW), AU(5d1370, AuYes, AuW), AU(5d1d30, AuMaybe<0x15200>, AuW, AuW), {0x844c40, (void *)bryony_ghost}, AU(844760, AuAny, AuW, AuW), AU(4ef0e0, AuAny, AuW, AuW), AU(5d03d0, AuFloat, AuW), {0x5d0420, (void *)bryony_middle}, {0x843c30, (void *)bryony_origin}, AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x16400>, AuW), {0x5cfd40, (void *)bryony_end}, {0x5d00f0, (void *)bryony_turn}, AU(846a50, AuAny, AuW, AuW), AU(5d1080, AuMaybe<0x15100>, AuW, AuW), AU(4efd40, AuAt<0x15180>, AuW), AU(5bffe0, AuAny, AuW), AU(5ea110, AuAny, AuW, AuB, AuW), AU(59db10, AuAny, AuW, AuW, AuB, AuW), AU(4f3cf0, AuAny, AuW, AuW), AU(4ee8f0, AuAny, AuW, AuW), AU(6afc20, AuAny, AuW), AU(6b0990, AuAny, AuW), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(4f1050, AuAny, AuW)}, {0x12f54e0}, 150000},
            {0xbd82a0, bryony_line, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]), 0u; }, wordy_texts({AU(bd1420, AuYes, AuW, AuW), {0xbd0810, (void *)bryony_rest}, {0xbd77c0, (void *)bryony_braced}, {0x413cc0, (void *)bryony_clear}, AU(bd6b10, AuAny, AuW, AuW), {0xbd5110, (void *)bryony_picture}, {0xbe68a0, (void *)bryony_size}, {0xbd80a0, (void *)bryony_paint}}), {0x13d0db8}, 60000},
            {0xc55910, bryony_file, nothing, wordy_texts({{0xc192e0, (void *)bryony_opener}, {0xbd0e90, (void *)bryony_cut}, {0x403e10, (void *)bryony_ended}, {0xc51580, (void *)bryony_how}, {0xc51600, (void *)&re_struct_gone<0xc51600>}, {0xca2c50, (void *)&bryony_lists<0xca2c50>}, {0xc58aa0, (void *)&bryony_lists<0xc58aa0>}, {0xc1a8c0, (void *)bryony_time}, {0xc52570, (void *)bryony_step}, {0xde073a, (void *)bryony_says_block}}), {0x13e6cd8, 0x13e6cf4, 0x13e6cf0, 0x13e6c54, 0x13e6ce0, 0x13e6ce4, 0x10f3204, 0x13e6cec, 0x13e6ce8, 0x13e6c38, 0x13e6c3c, 0x10f31fc, 0x10f32bc, 0x10f32c0}, 60000},
            {0x741280, bryony_put, [](void *fn) { return ((U(__cdecl *)())fn)(); }, wordy_texts(with(joins, {all_there, known, handle, let_go, BETONY_LAND, chance, any, AUC(491140, AuAt<0x15f00>), AU(b99d60, BryonySeldom, AuW), AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)rpg_asked}, {0x4040f0, (void *)moss_style}, AU(bd1880, AuAny, AuW), {0x7c2ff0, (void *)bryony_rows}, {0x7406b0, (void *)&bryony_animal<0x7406b0, 0x610>}, AUC(444090, AuAt<0x14200>), {0xddcdb5, (void *)rf_print}, {0x7cd6e0, (void *)bryony_called}})), {0x1311650, 0x1106c54, 0x1306488}, 60000},
            {0x79a6b0, bryony_put, [](void *fn) { return ((U(__fastcall *)(U))fn)(*arena<U>(0x60)); }, wordy_texts(with(joins, {all_there, known, handle, let_go, BETONY_LAND, chance, any, AUC(491140, AuAt<0x15f00>), AU(b99d60, BryonySeldom, AuW), AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)rpg_asked}, {0x4040f0, (void *)moss_style}, AU(bd1880, AuAny, AuW), {0x7c2ff0, (void *)bryony_rows}, {0x79a440, (void *)&bryony_animal<0x79a440, 0x530>}, AUC(444090, AuAt<0x14200>), {0xddcdb5, (void *)rf_print}, {0x7cd6e0, (void *)bryony_called}})), {0x1311650, 0x1106c54, 0x1306b94}, 60000},
            {0x77faf0, bryony_dance, given_two, {all_there, handle, let_go, no_handle, chance, AU(7c6280, AuYes, AuW, AuW, AuW, AuW), AU(77c090, AuAny, AuW, AuW), AU(778fc0, AuAny, AuW, AuW), AU(772fb0, AuAny, AuW, AuW), AU(7c2f90, AuAny, AuW), {0x471be0, (void *)bryony_sparks}, AU(772b50, AuAt<0x14800>, AuW), {0x7ce320, (void *)bryony_pose}, AU(6fc810, AuAny, AuW), AUC(471d10, AuAt<0x14f00>), AU(473e60, AuAny, AuW, AuIn<3>, AuW, AuW, AuW, AuW, AuW)}, {0x10edbc0, 0x10edbd0}, 150000},
            {0xc912c0, bryony_colours, given, {AU(bddc00, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 60000},
        });
    }
#endif
