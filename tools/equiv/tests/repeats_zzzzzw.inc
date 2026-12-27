// Thirty-six functions: names said and found, a watcher, a file of particles, places taken, sounds, groups by number, windows ended, deeds, a stick's axes, a shop, a loader, constants bound,
// pairs in order, squares drawn, signs, fields, a film loaded, kinds numbered, fences, a picture, a mesh sized, a piece looked for (forever/src/rewrite/repeats_zzzzzw.cpp).
#if EQUIV_PART == 1
static void comfrey_ended(U at, U table) { rpq_table(at, table, {AUV(0, 7003176, AuAny, AuW, AuW)}); }
static U comfrey_thing(Rng &r, U at) { return comfrey_ended(at, swift_table(6)), aspen_or_none(r, at); }   // (or none) that is ended by its table
static U __fastcall comfrey_said(U box, U **text, U how) { return h6_note<0xc211c0>(box, how), nb_note(0xc211c0, *text), dev_next(); }
static void comfrey_missed(Rng &r) { strewn_args(r, 0), ic_self(0x74) = wordy_any(); }
// pieces
static void comfrey_pieces(Rng &r) {
    strewn_args(r, 1), nt_handles(), ic_self(0x78) = (U)r.range(-2, 2), ic_self(0x7c) = ic_p(0x14000), rpv_global(0x13d0058) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7, comfrey_ended(0x14800, swift_table(1)), apt_set(0x60, (uint8_t)r.range(0, 1));
    for (U k = 0; k < 3; k++) *arena<U>(0x14004 + k * 0x1c) = ic_p(0x1c000 + k * 0x40), *arena<U>(0x1c00c + k * 0x40) = ic_p(0x15000), *arena<U>(0x14014 + k * 0x1c) = ic_p(0x14100 + k * 0x100), apt_byte(r, 0x14018 + k * 0x1c, 1);
}
// a watcher
static U __thiscall comfrey_event(U *event, U a, U b) { dev_note(0xcdb7b0, a), dev_note(0xcdb7b0, b); for (U k = 0; k < 6; k++) event[k] = dev_next(); return dev_next(); }
static void comfrey_watch(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = aspen_or_none(r, 0x15000), apt_set(0x64, (uint8_t)r.range(0, 1)), rpv_global(0x13429a8) = aspen_or_none(r, 0x14000), rpv_global(0x1306ca4) = r.next();
    for (U at : {0x14000u, 0x14400u}) *arena<U>(at + 0x48) = aspen_id(r), rpq_table(at + 0x40, swift_table(0), {AUV(0, 7003177, AuAny, AuW, AuIn<6>)});
    rpq_table(IC_SELF + 4, swift_table(1), {AUV(0, 7003178, AuAny, AuW, AuIn<6>)}), rpq_table(IC_SELF + 0xc, swift_table(2), {AUV(0x14, 7003179, AuAny, AuW)});
}
static const U COMFREY_STATES[] = {0x12faa38, 0x130585c, 0x12ff368, 0x130221c, 0x1300494};
static void comfrey_state(Rng &r) {
    strewn_args(r, 0), ic_self(0x78) = (U)r.range(-1, 18);
    for (U k = 0; k < 5; k++) rpv_global(COMFREY_STATES[k]) = aspen_or_none(r, 0x14000 + k * 0x20), spelt_words(0x14000 + k * 0x20, re_one_of(RE_WORDS));
}
// a file of particles
static U __cdecl comfrey_small(U letter) { return dev_note(0xdde005, letter), (int)letter >= 'A' && (int)letter <= 'Z' ? letter + 32 : letter; }
static U __thiscall comfrey_found(U *to, const char *name, U table, U how) { h6_note<0x7bc4d0>(table, how), ra_letters(0x7bc4d0, name); for (U k = 0; k < 7; k++) to[k] = dev_next(); return to[2] = ic_p(0x14100), (U)(uintptr_t)to; }
static U __thiscall comfrey_is_found(U *ref, U a) { return dev_note(0xbd1420, ref[0]), dev_note(0xbd1420, a), BasilSo::out(0); }
static U __thiscall comfrey_found_gone(U *ref) { return dev_note(0xbd1880, ref[1]), dev_next(); }
static void comfrey_particles(Rng &r) {
    static const char *const PATHS[] = {"Fire.prt", "Fire.PRT", "smoke.PrT", ".prt", "prt", "aprt", "abprt", "Fire.prx", "Fire.xrt", "Fire.pt", "", "a\\b\\Water.prt", "Fire.prt2"};
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), strcpy(arena<char>(0x14000), PATHS[r.range(0, 12)]), *arena<U>(0x14104) = r.range(0, 1) ? r.next() | 1 : 0;
}
// places
static void comfrey_place(Rng &r) {
    strewn_args(r, 5), nt_handles(), arena<U>(0x60)[0] = (U)r.range(0, 2), arena<U>(0x60)[1] = (U)r.range(0, 2), arena<U>(0x60)[2] = ic_p(0x15000), *arena<float>(0x6c) = (float)r.range(-500, 500) / 30, apt_byte(r, 0x70, 1), ic_self(0x64) = ic_p(0x14000), rpv_global(0x133a380) = r.next();
    for (U i = 0; i < 3; i++) {
        *arena<U>(0x14004 + i * 0xc) = ic_p(0x14100 + i * 0x100);
        for (U k = 0; k < 3; k++) *arena<U>(0x14100 + i * 0x100 + k * 0x28) = (U)r.range(-1, 2), *arena<U>(0x14124 + i * 0x100 + k * 0x28) = (U)r.range(0, 1);
    }
}
// sounds
#define COMFREY_LOUD 0x12f0168, 0x12f016c, 0x12f0170, 0x12f0174, 0x10edd40, 0x10edd44, 0x10edd48, 0x10edd4c
static U __thiscall comfrey_sound(U *self, U a, U b, U c, U d) { return h6_note<0x47cee0>((U)(uintptr_t)self, a, b, c, d), self[3] = ic_p(0x15000), self[4] = dev_next() & 0x00ff00ff, self[4] |= dev_next() % 2 << 8, self[6] = dev_next() % 4, (U)(uintptr_t)self; }
static void comfrey_loud(Rng &r) { for (U k = 0; k < 4; k++) rpv_global(0x12f0168 + k * 4) = (U)r.range(0, 1), *(float *)(uintptr_t)(0x10edd40 + k * 4) = (float)r.range(0, 1000) / 700; }
static void comfrey_wind(Rng &r) { strewn_args(r, 0), comfrey_loud(r), arena<U>(0x60)[0] = (U)(r.range(0, 3) != 0), rpv_global(0x10f0b20) = (rpv_global(0x10f0b20) & ~0xffu) | (r.range(0, 9) != 0), rpv_global(0x1339f58) = r.range(0, 1) ? 0 : ic_p(0x14000), comfrey_ended(0x14000, swift_table(0)), rpv_global(0x1339f84) = r.next(), rpv_global(0x1339fa0) = r.next(), rpv_global(0x1339f64) = r.next(); }
static void comfrey_faded(Rng &r) { strewn_args(r, 4), comfrey_loud(r), burdock_maker(r, 0x12f017c), rpv_global(0x10ec9e8) = r.next(); }
// groups by their number
static U __fastcall comfrey_group_known(U **key, U all, U many, U *where, uint8_t *) { const U *k = *key; for (U v : {k[0], k[1], k[2], k[4], k[5], k[14], k[15], k[24], all, many}) dev_note(0xa90980, v); return *where = dev_next() % (many + 1), many && *where < many ? BasilSo::out(0) : dev_next() & ~0xffu; }
static U __thiscall comfrey_group_room(U *list, U many) { return h6_note<0xa90840>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static U __thiscall comfrey_group_gone(U *key) { return dev_note(0xa90a30, key[2]), dev_next(); }
static void comfrey_group(Rng &r) { strewn_args(r, 0), ic_self(0x120) = r.range(0, 4) ? 0 : r.next(), ic_self(0x288) = r.range(0, 1) ? ~0u : (U)r.range(-3, 9), rpv_global(0x13cdf80) = ic_p(0x14000), rpv_global(0x13cdf84) = (U)r.range(0, 5); }
// a splash
static U __thiscall comfrey_splash_told(U self, U where, float far_off, U *event) { return h6_note<0xb75820>(self), AuIn<3>::in<0xb75820>(where), dev_note(0xb75821, *(U *)&far_off), dev_note(0xb75822, event[0]), dev_note(0xb75822, event[65]), dev_note(0xb75822, event[66]), dev_next(); }
static void comfrey_splash(Rng &r) {
    strewn_args(r, 0), apt_set(IC_SELF + 0x120, (uint8_t)r.range(3, 14)), *arena<U>(AU_A + 0x54) = r.next(), *arena<U>(AU_A + 0x2c) = r.next(), rpv_global(0x13ceee8) = r.next();
    for (U k = 0; k < 3; k++) *arena<float>(IC_SELF + 0x80 + k * 4) = (float)r.range(-900, 900);
    rpq_table(0x14400, swift_table(0), {AUV(0x30, 7003180, AuUpTo<4>, AuW)}), *arena<U>(0x14064) = (U)r.range(2, 7), *arena<U>(0x14068) = (U)r.range(2, 7), *arena<U>(0x1406c) = ic_p(0x14500);
    for (U k = 0; k < 49; k++) *arena<U>(0x14500 + k * 0x18) = (U)r.range(-1, 3);
}
// windows ended
static void comfrey_research(Rng &r) {
    strewn_args(r, 0), apt_byte(r, 0x14215, 1), ic_self(0xf4) = aspen_id(r), ic_self(0xf0) = aspen_or_none(r, 0x14300), *arena<U>(0x14304) = ic_p(0x14320), ic_self(0xec) = (U)r.range(-1, 4), ic_self(0xe8) = ic_self(0xec) && (int)ic_self(0xec) > 0 ? ic_p(0x14600) : aspen_or_none(r, 0x14600), ic_self(0xe4) = comfrey_thing(r, 0x14640), ic_self(0x104) = comfrey_thing(r, 0x14650), ic_self(0xf8) = comfrey_thing(r, 0x14660);
    for (U k = 0; k < 4; k++) *arena<U>(0x14600 + k * 4) = comfrey_thing(r, 0x14700 + k * 0x10);
}
static void comfrey_rides(Rng &r) {
    strewn_args(r, 0), ic_self(0xfc) = (U)r.range(-1, 4), ic_self(0xf8) = (int)ic_self(0xfc) > 0 ? ic_p(0x14600) : aspen_or_none(r, 0x14600), ic_self(0x104) = aspen_id(r);
    for (U k = 0; k < 4; k++) *arena<U>(0x14600 + k * 0xc) = comfrey_thing(r, 0x14700 + k * 0x10), *arena<U>(0x14608 + k * 0xc) = aspen_id(r), ic_self((const U[]){0x10c, 0x114, 0x118, 0x11c}[k]) = comfrey_thing(r, 0x14800 + k * 0x10);
}
static void comfrey_deed(Rng &r) {
    strewn_args(r, 5);
    const U first = arena<U>(0x60)[0];
    burdock_maker(r, 0x1305d6c), arena<U>(0x60)[2] = arena<U>(0x60)[0], arena<U>(0x60)[0] = first, arena<U>(0x60)[3] = ic_p(0x14000), rpv_global(0x1305d5c) = ic_p(0x14400), *arena<U>(0x14434) = ic_p(0x14500), clover_ring(0x14500, 0x14510);
}
// the next of the same name
static U comfrey_name() { return wordy_text((const char *[]){"One", "Two", "One", "Three"}[dev_next() % 4]); }
template <U AT> static U *__thiscall comfrey_named(U self, U *to) { return dev_note(AT, self), *to = comfrey_name(), to; }
static void comfrey_next(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[2] = aspen_or_none(r, 0x15000);
    const U many = (U)r.range(1, 5);
    for (U k = 0; k <= many; k++) *arena<U>(0x15170 + k * 0x200) = ic_p(0x15180 + k * 0x200), *arena<U>(0x15180 + k * 0x200) = k < many ? ic_p(0x15380 + k * 0x200) : 0, *arena<U>(0x15188 + k * 0x200) = k < many ? ic_p(0x15000 + k * 0x200) : 0;
    if (r.range(0, 9) == 0) *arena<U>(0x15180) = 0;
}
// a stick
static U __stdcall comfrey_set(U device, U which, const U *what) { dev_note(7003181, device), dev_note(7003181, which); for (U k = 0; k < 6; k++) dev_note(7003181, what[k]); return dev_next(); }
static void comfrey_stick(Rng &r) { strewn_args(r, 2), ic_self(0xc) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {{0x18, (void *)comfrey_set}}); }
// a car
static void comfrey_car(Rng &r) { strewn_args(r, 0), nt_handles(), quick_link(0x128, 0), ic_self(0x12c) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 2) ? 0 : r.next() | 1, ic_self(0x13c) = ic_p(0x14000), *arena<U>(0x1402c) = r.next(), apt_byte(r, IC_SELF + 0x148, 1); }
static void comfrey_shop(Rng &r) {
    strewn_args(r, 3), burdock_maker(r, 0x130a888), rpv_global(0x10f0620) = ic_p(0x14000), *arena<U>(0x14000) = r.range(0, 1) ? ic_p(0x14010) : 0, *arena<U>(0x14010) = r.range(0, 1) ? ic_p(0x14020) : 0, *arena<U>(0x14020) = 0, rpv_global(0x130a870) = r.next(), rpv_global(0x10f0630) = ic_p(0x14100), clover_ring(0x14100, 0x14110);
}
// names of choices
static void comfrey_choices(Rng &r) {
    strewn_args(r, 0), ic_self(0x11c) = ic_p(0x14000), *arena<U>(0x142cc) = ic_p(0x14400), rpq_table(IC_SELF + 0xc, swift_table(0), {AUV(0xe4, 7003182, AuAny, AuW)});
    for (U k = 0; k < 5; k++) *arena<U>(0x14400 + k * 4) = wordy_any();
}
static void comfrey_scenario(Rng &r) { strewn_args(r, 0), ic_self(0x1dc) = wordy_any(), ic_self(0x1e0) = wordy_any(); }
// constants
static U __thiscall comfrey_same_name(U one, U other) { return h6_note<0xbcf040>(one, other), dev_next() % 3; }
static U __thiscall comfrey_bound(U out, const U *list) { h6_note<0xc480f0>(out, list[0], list[1], list[2]); for (U k = 0; k < list[0] * 2; k++) dev_note(0xc480f0, ((const U *)(uintptr_t)list[3])[k]); return dev_next(); }
static U __thiscall comfrey_bound_room(U *list, U many) { return dev_note(0xcb29a0, list[0]), dev_note(0xcb29a0, many), dev_next(); }
static U __thiscall comfrey_bound_kept(U *list) { return dev_note(0xcb2a00, list[0]), dev_next(); }
static void comfrey_constants(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[1] = aspen_or_none(r, 0x14000), arena<U>(0x60)[2] = ic_p(0x14100), *arena<U>(0x1400c) = ic_p(0x14040), *arena<U>(0x14014) = (U)r.range(0, 4), *arena<U>(0x14100) = (U)r.range(0, 6), *arena<U>(0x1410c) = ic_p(0x14200);
    for (U k = 0; k < 6; k++) apt_set(0x14204 + k * 0x10, (uint8_t)(r.range(0, 3) ? 'c' : r.range(0x60, 0x65)));
}
// pairs in order
static void comfrey_pairs(Rng &r) {
    const U many = (U)r.range(0, 12);
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(-3, 5), arena<U>(0x60)[1] = (U)r.range(-2, 3), ic_self(0x1f4) = ic_p(0x14000), ic_self(0x1f8) = many, ic_self(0x1fc) = r.range(0, 1) ? many : many + (U)r.range(1, 5);
    for (int k = 0, at = r.range(0, 5); k < (int)many; k++, at += r.range(1, 5)) *arena<U>(0x14000 + k * 8) = (U)(at / 6 - 3), *arena<U>(0x14004 + k * 8) = (U)(at % 6 - 2);
}
// a square to be drawn
static void comfrey_square(Rng &r) {
    const U many = (U)r.range(1, 6);
    strewn_args(r, 5), arena<U>(0x60)[2] = aspen_id(r), arena<U>(0x60)[3] = aspen_or_none(r, 0x18200), arena<U>(0x60)[4] = r.range(0, 1) ? r.next() : 0, rpv_global(0x12f84cc) = ic_p(0x14000), rpv_global(0x12f84d0) = many;
    rpv_global(0x10eedb4) = (rpv_global(0x10eedb4) & ~0xffffu) | (r.range(0, 1) ? 0xffffu : (U)r.range(0, (int)many - 1)), rpv_global(0x10eedcc) = (U)r.range(0, (int)many - 1) << 16 | (r.range(0, 1) ? 0xffffu : (U)r.range(0, (int)many - 1));
}
// signs
struct ComfreyNone { typedef U T; static U out(U) { return 0; } };
static U __thiscall comfrey_where(U *to) { dev_note(0x843900, 0); for (U k = 0; k < 6; k++) to[k] = dev_next(); return (U)(uintptr_t)to; }
static U __thiscall comfrey_along(U track, U *to, U a, U b) { h6_note<0x846ff0>(track, a, b); for (U k = 0; k < 4; k++) to[k] ^= dev_next(); return dev_next(); }
static U __thiscall comfrey_sign(U *self, U *where, U look, U a, U b, U c, U sign) { h6_note<0x80b940>((U)(uintptr_t)self, look, a, b, c, sign); for (U k = 0; k < 6; k++) dev_note(0x80b941, where[k]); return (U)(uintptr_t)self; }
static void comfrey_signs(Rng &r) {
    strewn_args(r, 1), rpq_table(IC_SELF + 0x40, swift_table(0), {r.range(0, 9) ? std::pair<U, void *>AUV(0x94, 7003183, AuAt<0x14000>, AuW) : std::pair<U, void *>AUV(0x94, 7003184, ComfreyNone, AuW), AUV(0x24, 7003185, AuAny, AuW)});
    *arena<U>(0x14018) = r.range(0, 5) ? r.next() | 0x400000 : r.next() & ~0x400000u, *arena<U>(0x140e4) = (U)r.range(1, 5), *arena<U>(0x140f4) = (U)r.range(-1, 5), *arena<U>(0x140f8) = ic_p(0x14200);
    for (U k = 0; k < 5; k++) *arena<U>(0x1420c + k * 0x10) = r.range(0, 2) ? r.next() : r.next() & ~0x600u;
}
// a film
static void comfrey_film(Rng &r) {
    strewn_args(r, 0), ic_self(0xc) = ic_p(0x14000), apt_byte(r, IC_SELF + 0x10, 0), apt_set(IC_SELF + 0x10, (uint8_t)(r.range(0, 5) ? 0 : r.range(1, 255))), ic_self(0x14) = (U)r.range(0, 4), *arena<U>(0x14014) = r.range(0, 3) ? 0 : r.next(), *arena<U>(0x14044) = r.range(0, 5) ? (U)r.range(0x10, 0x15) : ~0u, ic_self(0x18) = ic_p(0x14200), *arena<U>(0x1423c) = ic_p(0x14300), *arena<U>(0x14308) = (U)r.range(0, 9), rpq_table(0x14200, swift_table(0), {AUV(0x14, 7003186, AuAny, AuW, AuW)});
}
static U __thiscall comfrey_film_made(U *self, U a, U b) { return h6_note<0xca29c0>((U)(uintptr_t)self, a, b), rpq_table((U)((uint8_t *)self - arena<uint8_t>(0)), swift_table(0), {AUV(0x14, 7003186, AuAny, AuW, AuW)}), self[15] = ic_p(0x14300), (U)(uintptr_t)self; }
// kinds by their numbers
static U __cdecl comfrey_warned(const char *words, U most, U many) { return ra_letters(0xc34850, words), dev_note(0xc34850, most), dev_note(0xc34850, many), dev_next(); }
static void comfrey_kind(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = aspen_id(r), rpv_global(0x13d23bc) = r.range(0, 3) ? (U)r.range(0, 3) : (U)r.range(298, 302), rpv_global(0x13d23c0) = r.next(); }
static void comfrey_lights(Rng &r) {
    strewn_args(r, 0), ic_self(0x1fc) = (U)r.range(-1, 4), ic_self(0x200) = ic_p(0x14000), ic_self(0x204) = (U)r.range(-1, 4), ic_self(0x208) = ic_p(0x14040), ic_self(0x1f8) = aspen_or_none(r, 0x14100), rpq_table(0x14100, swift_table(0), {AUV(0x4c, 7003187, AuAny, AuW)});
    for (U k = 0; k < 4; k++) *arena<U>(0x14040 + k * 4) = (U)r.range(-1, 2), ic_self(0x1a4 + k * 4) = aspen_id(r), ic_self(0x1b4 + k * 4) = aspen_id(r);
}
// fences
static U __thiscall comfrey_beside(U self, uint8_t *x, uint8_t *z, U side) { return h6_note<0x71bf70>(self, *x, *z, side), *x = (uint8_t)(dev_next() % 3), *z = (uint8_t)(dev_next() % 3), BasilMostly::out(0); }
static U __thiscall comfrey_all(U square, U *list) { return dev_note(0x72f060, square), *list = ic_p(0x14100), dev_next() % 5; }
static void comfrey_fences(Rng &r) {
    strewn_args(r, 1), apt_set(0x14054, (uint8_t)3), *arena<U>(0x14058) = ic_p(0x14080), ic_self(0xd8) = ic_p(0x14300), rpv_global(0x13063a0) = 0, rpv_global(0x1306444) = 1, tarn_class<0x10f00>(r, 0x15e00, swift_table(2), {}, 0, 3), *arena<U>(0x10f18) = 7;
    for (U k = 0; k < 9; k++) *arena<U>(0x14080 + k * 4) = aspen_or_none(r, 0x14900);
    for (U k = 0; k < 4; k++) {
        const U one = 0x15000 + k * 0x200;
        *arena<U>(0x14100 + k * 4) = ic_p(one), tarn_class<0x10e00>(r, one, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7, *arena<U>(0x10e50) = 0, apt_set(one + 0x8b, (uint8_t)(r.range(0, 5) ? 2 : 1));
        *arena<U>(one + 0xd8) = ic_p(0x14300 + r.range(0, 3) * 0x10), *arena<U>(one + 0xe8) = ic_p(0x14400 + k * 0x20), *arena<U>(one + 0xec) = ic_p(0x14410 + k * 0x20), *arena<U>(0x14400 + k * 0x20) = (U)r.range(0, 1), *arena<U>(0x14414 + k * 0x20) = (U)r.range(0, 1);
    }
    for (U k = 0; k < 4; k++) *arena<U>(0x14300 + k * 0x10) = (U)r.range(0, 1), *arena<U>(0x14304 + k * 0x10) = (U)r.range(0, 1), *arena<U>(0x1430c + k * 0x10) = aspen_or_none(r, 0x15e00);
}
// a picture
static U *__fastcall comfrey_path(U *to, U path) { return dev_note(0x404ba0, path), *to = wordy_any(), to; }
static U __thiscall comfrey_picture_read(U *self, const char *path, U a) { return dev_note(0x46b750, a), ra_letters(0x46b750, path), rpq_table((U)((uint8_t *)self - arena<uint8_t>(0)), swift_table(0), {AUV(0, 7003188, AuAny, AuW, AuW)}), self[4] = dev_next() % 5, self[5] = dev_next() % 5, self[6] = dev_next() % 3 ? dev_next() & ~4u : dev_next(), (U)(uintptr_t)self; }
static void comfrey_picture(Rng &r) { strewn_args(r, 1); }
static void comfrey_waterfall(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = (U)(r.range(0, 3) ? 1 : r.range(0, 3)), ic_self(0x150) = ic_p(0x14000), *arena<U>(0x14028) = r.range(0, 4) ? 0 : r.next(); }
static void comfrey_scene(Rng &r) {
    strewn_args(r, 0), ic_self(0x390) = ic_p(0x14000), ic_self(0x394) = (U)r.range(-1, 4), ic_self(0x3d4) = ic_p(0x14100), ic_self(0x3d8) = (U)r.range(-1, 4), ic_self(0x3d0) = aspen_id(r);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = aspen_id(r), *arena<U>(0x14118 + k * 0x20) = aspen_id(r);
}
static void *__cdecl comfrey_many(U size) { return dev_next() % 5 ? re_alloc(size) : (dev_note(0xbcdfd1, size), nullptr); }
static void comfrey_mesh(Rng &r) { strewn_args(r, 4); for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = (U)(r.range(0, 3) ? r.range(1, 40) : 0); }
static void comfrey_flat(Rng &r) {
    strewn_args(r, 0), ic_self(0x90) = ic_p(0x14000), *arena<U>(0x14024) = (U)r.range(-1, 4), *arena<U>(0x14028) = ic_p(0x14100), rpv_global(0x12f018c) = ic_p(0x14200), rpv_global(0x130bbf8) = r.next(), rpv_global(0x1310e60) = ic_p(0x14500), ic_self(0x9c) = ic_p(0x14600), ic_self(0x94) = ic_p(0x14640), clover_ring(IC_SELF + 0x70, 0x14700);
    for (U k = 0; k < 4; k++) *arena<U>(0x14100 + k * 4) = ic_p(0x14300 + k * 0x10), *arena<U>(0x14304 + k * 0x10) = aspen_or_none(r, 0x14400 + k * 0x20);
    if (r.range(0, 5) == 0) ic_self(0x70 + r.range(0, 1) * 4) = 0;
}
static void comfrey_piece(Rng &r) {
    strewn_args(r, 0), ic_self(0x80c) = r.range(0, 9) ? r.next() | 1 : 0, ic_self(0x144) = (U)r.range(2, 5), ic_self(0x660) = aspen_or_none(r, 0x14000), apt_byte(r, IC_SELF + 0x668, 1), rpq_table(0x14040, swift_table(0), {AUV(0x94, 7003189, AuAt<0x14200>, AuW)});
    *arena<U>(0x14218) = r.range(0, 3) ? r.next() | 0x400000 : r.next() & ~0x400000u, *arena<U>(0x142e4) = (U)r.range(1, 5), *arena<U>(0x14370) = r.range(0, 1) ? r.next() | 1 : 0;
}
static void comfrey_shape(Rng &r) {
    strewn_args(r, 0), ic_self(0xa0) = r.range(0, 5) ? 0 : r.next() | 1, *arena<U>(0x14050) = (U)r.range(-1, 2), *arena<U>(0x14054) = ic_p(0x14100);
    for (U k : {0x40u, 0x44u, 0x48u, 0x50u, 0x54u, 0x58u, 0x60u, 0x64u, 0x68u, 0x70u, 0x74u, 0x78u}) *arena<float>(IC_SELF + k) = (float)r.range(-900, 900) / 7;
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
            {0x9843e0, comfrey_missed, nothing, wordy_texts({room, {0xc211c0, (void *)comfrey_said}}), {}, 5000},
            {0xb47770, comfrey_pieces, given, {alloc, AU(b7cd30, AuMaybe<0x14800>, AuW, AuW, AuW, AuW), AUF(b7d640, AuMaybe<0x14800>, AuB, AuX), AU(b47380, BasilSo, AuW, AuW)}, {0x13d0058}, 20000},
            {0x7afc90, comfrey_watch, given_two, {handle, {0x410100, (void *)&auc_assigned<0x410100>}, unlinked, AUC(a63450, AuAt<0x14400>), AU(cdb780, AuAny, AuW), {0xcdb7b0, (void *)comfrey_event}}, {0x13429a8, 0x1306ca4}, 20000},
            {0xb21280, comfrey_state, writes, wordy_texts({}), {0x12faa38, 0x130585c, 0x12ff368, 0x130221c, 0x1300494}, 10000},
            {0x7bc370, comfrey_particles, given, {{0xdde005, (void *)comfrey_small}, {0x7bc4d0, (void *)comfrey_found}, {0xbd1420, (void *)comfrey_is_found}, AU(bbe6d0, AuAny, AuW), {0xbd1880, (void *)comfrey_found_gone}}, {}, 10000},
            {0x8211f0, comfrey_place, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, float, U))fn)(AU_SELF, a[0], a[1], a[2], *arena<float>(0x6c), a[4]) & 0xff; }, {handle, let_go, unlinked, AU(81faf0, BasilMostly, AuW, AuW, AuW), AU(94eeb0, AuAny, AuW, AuW, AuW), {0x81f530, (void *)&auc_assigned<0x81f530>}}, {0x133a380}, 20000},
            {0x8f86f0, comfrey_wind, [](void *fn) { return ((void(__fastcall *)(U))fn)(*arena<U>(0x60)), 0u; }, {all_there, AUC(ddedd7, AuAny), {0x47cee0, (void *)comfrey_sound}, AU(ce4770, AuAny, AuW, AuW)}, {0x10f0b20, 0x1339f58, 0x1339f84, 0x1339fa0, 0x1339f64, COMFREY_LOUD}, 20000},
            {0xa91880, comfrey_group, answers, {alloc, {0xa90980, (void *)comfrey_group_known}, AU(a915f0, AuFirst, AuW, AuW), {0xa90840, (void *)comfrey_group_room}, {0xa90a30, (void *)comfrey_group_gone}}, {0x13cdf80, 0x13cdf84}, 20000},
            {0x7c7280, comfrey_splash, nothing, {known, AUC(40a010, AuAt<0x14200>), AU(71b370, AuMaybe<0x14400>, AuW, AuIn<3>, AuW), AUC(40a090, AuAt<AU_A>), {0x8bcc90, (void *)mugwort_where}, AUC(491140, AuAt<0x14000>), AUF(cdf060, AuFloat, AuW, AuX), {0xb75820, (void *)comfrey_splash_told}}, {0x13ceee8}, 20000},
            {0x9a4f50, comfrey_research, nothing, {AUC(98e940, AuAt<0x14000>), AU(9890c0, AuAny, AuW), AU(991190, AuAny, AuW, AuW), AU(9a43b0, AuAny, AuW, AuW), AU(6835a0, AuAny, AuW), AU(6b0ea0, AuAny, AuW), AUC(bce010, AuAny, AuW)}, {}, 20000},
            {0x6b3570, comfrey_deed, answers_five, with(makers, {AU(6af6c0, AuAny, AuW, AuW), AU(bd2740, AuAny, AuW), AU(6af710, AuAny, AuW, AuW, AuW), AU(bd34e0, AuAny, AuW, AuW), AU(bd3750, AuAny, AuW, AuW)}), {0x1305d6c, 0x1305d5c}, 20000},
            {0xb91550, comfrey_next, row_of, wordy_texts({AUC(491140, AuAny), AU(b9f8a0, AuMaybe<0x15000>, AuW, AuW), {0xb0abc0, (void *)&comfrey_named<0xb0abc0>}, {0xb870a0, (void *)&comfrey_named<0xb870a0>}, {0xbce970, (void *)quick_same}}), {}, 5000},
            {0xc01720, comfrey_stick, answers_two, {AU(c01600, AuAny, AuW, AuW, AuW, AuW)}, {}, 5000},
            {0x9bce00, comfrey_car, nothing, {all_there, handle, let_go, known, unlinked, AU(9d50c0, AuFirst, AuW, AuW, AuW, AuW), AU(9d4e40, AuAny, AuW, AuW)}, {}, 20000},
            {0x57feb0, comfrey_rides, nothing, {AU(6af760, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(6b0150, AuAny, AuW), AU(6b0ea0, AuAny, AuW)}, {}, 20000},
            {0x7e91e0, comfrey_shop, answers_three, with(makers, {AU(7eac20, AuAny, AuW, AuW, AuW, AuW)}), {0x130a888, 0x10f0620, 0x130a870, 0x10f0630}, 20000},
            {0x639d70, comfrey_choices, [](void *fn) { return ((void(__fastcall *)(void *))fn)(arena<void>(IC_SELF + 0x100)), 0u; }, wordy_texts({called, ref_gone, AU(6a0560, AuAny, AuW)}), {}, 5000},
            {0x707530, comfrey_scenario, nothing, wordy_texts({called, ref_gone}), {}, 5000},
            {0xc365a0, comfrey_picture, answers, {{0xbcdfc0, (void *)flax_alloc}, AU(be86f0, AuAny, AuW, AuW), AU(be79b0, AuAny, AuW, AuW, AuW), AU(c31000, AuFirst, AuW), AU(c312c0, AuFirst, AuW)}, {}, 5000},
            {0xcba4e0, comfrey_constants, row_of, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AU(c46720, AuAny, AuW), {0xbcf040, (void *)comfrey_same_name}, {0xcb29a0, (void *)comfrey_bound_room}, {0xcb2a00, (void *)comfrey_bound_kept}, {0xc480f0, (void *)comfrey_bound}}, {}, 20000},
            {0x994ac0, comfrey_pairs, given_two, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {}, 40000},
            {0x6950b0, comfrey_square, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]), 0u; }, {AU(6930b0, AuAny, AuW, AuW), AU(691d80, BasilMostly, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x10eedb4, 0x10eedcc, 0x12f84cc, 0x12f84d0}, 10000},
            {0x5bdc00, comfrey_signs, given, {alloc, {0x843900, (void *)comfrey_where}, {0x846ff0, (void *)comfrey_along}, AU(59a2d0, AuAny, AuW), AUF(8438e0, AuAny, AuW, AuW), {0x80b940, (void *)comfrey_sign}, AU(80b670, AuAny, AuW, AuW)}, {}, 20000},
            {0x7fd9d0, comfrey_picture, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {{0xbcdfc0, (void *)flax_alloc}, AU(808700, AuAny, AuW), {0x8088c0, (void *)rpk_field}, AU(8087e0, AuAny, AuW, AuW)}, {}, 3000},
            {0xca2cf0, comfrey_film, nothing, {all_there, {0xbcdfd0, (void *)re_alloc}, AU(c50250, AuAny, AuW), AU(c55040, AuAny, AuW), {0xca29c0, (void *)comfrey_film_made}, AU(cb7880, AuAny, AuW, AuW), AU(cb7d30, BasilSo, AuW), AU(cb7970, BasilSo, AuW), AUF(cb81b0, AuAny, AuW, AuW)}, {}, 20000},
            {0xbecd70, comfrey_kind, answers_two, {alloc, AU(bec4b0, AuAny, AuW, AuW, AuW), {0xc34850, (void *)comfrey_warned}, AU(be79b0, AuFirst, AuW, AuW, AuW), AU(be82b0, AuMaybe<0x14000>, AuW, AuW), AU(bec570, AuFirst, AuW, AuW), AU(be8230, AuAny, AuW, AuW, AuW)}, {0x13d23bc, 0x13d23c0, 0x13d23c8, 0x13d23cc, 0x13d23d0, 0x13d23d4, 0x13d2870, 0x13d2874, 0x13d2878, 0x13d287c, 0x13d2880}, 5000},
            {0x950b00, comfrey_lights, nothing, {AU(94eeb0, AuAny, AuW, AuW, AuW), AU(94ef60, AuAny, AuW, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(cd2b50, AuAny, AuW)}, {}, 20000},
            {0x72b1c0, comfrey_fences, answers_of, {AUC(40a010, AuAt<0x14000>), {0x71bf70, (void *)comfrey_beside}, {0x72f060, (void *)comfrey_all}, AU(7230b0, BasilSo, AuW, AuW, AuW)}, {0x13063a0, 0x1306444}, 20000},
            {0x406d70, comfrey_picture, says_of, wordy_texts({all_there, room, {0x404ba0, (void *)comfrey_path}, {0x46b750, (void *)comfrey_picture_read}}), {}, 5000},
            {0x924f60, comfrey_waterfall, given_two, wordy_texts({called, ref_gone, asked}), {}, 5000},
            {0x89fda0, comfrey_scene, nothing, {AU(89ca70, AuAny, AuW), AU(cc2090, AuAny, AuW), AU(87a7d0, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(946f80, AuAny, AuW)}, {}, 20000},
            {0xcb6270, comfrey_mesh, given_four, {{0xbcdfd0, (void *)comfrey_many}, array, AU(cb61e0, AuAny, AuW)}, {}, 20000},
            {0x753ce0, comfrey_flat, nothing, {AU(89c9d0, AuAny, AuW, AuW, AuW, AuIn<3>, AuW), AU(855a20, AuAny, AuW, AuW, AuW), AU(8536c0, AuAny, AuW, AuW), AU(8915d0, AuAny, AuW, AuW, AuW)}, {0x12f018c, 0x130bbf8, 0x1310e60}, 20000},
            {0x4f3980, comfrey_piece, nothing, {AU(5d5030, AuMaybe<0x14000>, AuW), AU(5d4fd0, AuMaybe<0x14000>, AuW), AU(4ef1d0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(5be0c0, AuUpTo<3>, AuW), AU(5d1600, AuAny, AuW), AUF(5d15f0, AuAny, AuB, AuX)}, {}, 20000},
            {0x47d3f0, comfrey_faded, answers_four, with(makers, {alloc, AU(cd2b30, AuAny, AuW, AuW), {0x47cee0, (void *)comfrey_sound}, AU(ce4770, AuAny, AuW, AuW)}), {0x12f017c, 0x10ec9e8, COMFREY_LOUD}, 20000},
            {0xb10780, comfrey_shape, nothing, {all_there, AU(b105f0, AuMaybe<0x14000>, AuW), AU(86d3a0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(869400, AuAny, AuW, AuIn<16>), AU(861050, AuAny, AuW, AuW), AU(86df00, AuFirst, AuW, AuW, AuW, AuW)}, {}, 20000},
        });
    }
#endif
