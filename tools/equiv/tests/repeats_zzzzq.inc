// Nineteen more functions that ask what a thing refers to: screens, a park begun, lights, waterfalls, billboards, places exchanged, windows ended (forever/src/rewrite/repeats_zzzzq.cpp).
#if EQUIV_PART == 1
static void birch_args(Rng &r, U many) { brief_fresh(r); for (U k = 0; k < many; k++) arena<U>(0x60)[k] = r.next(); }
// the screens
static const U BIRCH_SIZES[][2] = {{800, 600}, {1024, 768}, {1280, 960}, {1600, 1200}, {1280, 768}, {1280, 800}, {1440, 900}, {640, 480}, {800, 768}};
static U __thiscall birch_mode(U card, U which, U *mode, U none) {
    h6_note<0x7002612>(card, which, none), dev_note(0x7002612, mode[2] | mode[3] | mode[4] | mode[5]), dev_note(0x7002612, mode[6] & 0xff);
    const U *const size = BIRCH_SIZES[dev_next() % 9];
    return mode[0] = size[0], mode[1] = size[1], dev_next();
}
static int __stdcall birch_change(U name, const uint8_t *mode, U window, U how, U more) {
    U rest = 0;
    for (U k = 0; k < 0x9c; k += 4) if (k != 0x24 && k != 0x28 && k != 0x6c && k != 0x70) rest |= *(const U *)(mode + k);
    h6_note<0xf263e4>(name, window, how, more, rest);
    for (U k : {0x24u, 0x28u, 0x6cu, 0x70u}) dev_note(0xf263e4, *(const U *)(mode + k));
    return dev_next() % 3 ? 0 : (int)dev_next();
}
static U __thiscall birch_sizes(U *all, U many) { return h6_note<0x483340>((U)(uintptr_t)all, many), all[0] = ic_p(AU_T), dev_next(); }
static void birch_screens(Rng &r) { birch_args(r, 6), rpv_global(0x13d0db4) = ic_p(AU_A), rpv_global(0xf263e4) = (U)(uintptr_t)&birch_change, rpq_table(AU_A, swift_table(0), {AUV(0xc, 7002613, AuUpTo<9>, AuW, AuW), {0x10, (void *)birch_mode}}); }
// a park begun
static uint64_t __cdecl birch_now() { dev_note(0x4363d0, 1); const uint64_t high = dev_next(); return high << 32 | dev_next(); }
static U *__thiscall birch_looks(U camera, U *to) { dev_note(0x4261f0, camera); for (U k = 0; k < 3; k++) to[k] = dev_next(); return to; }
static U __thiscall birch_lamps(U self, U a, U b, U c) { return h6_note<0x947720>(self, a, b, c), apt_set(AU_D + 0x2c, (uint8_t)(dev_next() % 2)), rpv_global(0x133a270) = ic_p(AU_D), self; }
static U __thiscall birch_letters(U views, const char *name) { return dev_note(0x626b90, views), ra_letters(0x626b90, name), dev_next(); }
static const U BIRCH_WORDS[] = {0x12f0058, 0x1105798, 0x110579c, 0x10ec710, 0x13070f8, 0x1306cd0, 0x13422c0, 0x13d316c, 0x10ec714, 0x10ec718, 0x10ec71c, 0x12f83f0};
static void birch_park(Rng &r) {
    brief_fresh(r);
    for (U at : BIRCH_WORDS) rpv_global(at) = r.next();
    if (r.range(0, 1)) rpv_global(0x1306cd0) = 0;
    rpv_global(0x11057bc) = r.next(), rpv_global(0x1106d8c) = r.range(0, 1) ? ic_p(AU_D + 0x80) : 0, rpv_global(0x1103b6c) = ic_p(AU_A), rpv_global(0x12f018c) = ic_p(AU_B), rpv_global(0x1103c80) = (U)r.range(0, 2), rpv_global(0x10ec70c) = (U)r.range(0, 1);
    whin_object(r, 0x13429a8, AU_C), whin_object(r, 0x133a270, AU_D), whin_object(r, 0x1341930, AU_T), apt_byte(r, AU_D + 0x2c, 1), *arena<U>(AU_C + 0x48) = r.range(0, 1) ? r.next() : 0, ic_self(0x50) = ic_p(BRIEF_THINGS), *arena<U>(AU_T + 0x100) = wordy_any();
    rpq_table(AU_T, swift_table(0), {AUV(0x1c, 7002614, AuAny, AuW)});
    rpq_table(BRIEF_THINGS, swift_table(1), {AUV(0x2c, 7002615, AuAny, AuW), AUV(0x30, 7002616, AuAny, AuW), AUV(0x34, 7002617, AuAny, AuW), AUV(0x50, 7002618, AuAny, AuW), AUV(0xa4, 7002619, AuAny, AuW, AuW, AuW)});
}
// what a thing is painted with
static void birch_painted(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.range(0, 9) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x50) = (U)r.range(-1, 3), *arena<U>(AU_A + 0x54) = ic_p(AU_A + 0x80);
    for (U k = 0; k < 4; k++) {
        const U lod = 0x10800 + k * 0x20, mesh = 0x10900 + k * 0x20;
        *arena<U>(AU_A + 0x80 + k * 4) = ic_p(lod), *arena<U>(lod) = r.next(), *arena<U>(lod + 0x14) = (U)r.range(-1, 4), *arena<U>(lod + 0x18) = ic_p(lod + 0x1c), *arena<U>(lod + 0x1c) = ic_p(mesh);
        for (U at : {8u, 0x10u}) *arena<U>(mesh + at) = r.range(0, 2) ? ic_p(AU_B + (U)r.range(0, 1) * 0x40) : 0;
        *arena<U>(mesh + 0xc) = r.range(0, 2) ? ic_p(AU_C) : 0, *arena<U>(mesh + 0x18) = r.range(0, 2) ? ic_p(AU_D + 0x100) : 0;
    }
    *arena<U>(AU_C + 0x10) = ic_p(AU_C + 0x20), *arena<U>(AU_C + 0x50) = (U)r.range(-1, 3), *arena<U>(AU_C + 0x54) = ic_p(AU_C + 0x80);
    for (U k = 0; k < 2; k++) *arena<U>(AU_B + k * 0x40 + 0x24) = (U)r.range(-1, 3), *arena<U>(AU_B + k * 0x40 + 0x28) = ic_p(AU_B + 0x80 + k * 0xc);
    for (U k = 0; k < 6; k++) *arena<U>(AU_B + 0x80 + k * 4) = ic_p(AU_D + k * 0x20), *arena<U>(AU_D + k * 0x20 + 4) = r.range(0, 3) ? ic_p(AU_D + 0x100 + k * 0x18) : 0, *arena<U>(AU_D + 0x110 + k * 0x18) = r.next() & r.next();
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + 0x84 + k * 8) = r.range(0, 3) ? ic_p(AU_D + 0x100 + k * 0x18) : 0;
}
// riders
static U *__cdecl birch_named_bone(U *to, U which) { return dev_note(0x81d120, which), *to = wordy_any(), to; }
__attribute__((naked)) static void birch_bone() { __asm__("pushl 4(%%esp)\n\tpushl %%esi\n\tcall %P0\n\taddl $8, %%esp\n\tretl $4" : : "i"(birch_named_bone)); }
static U __thiscall birch_has_bone(U all, U **name) { return dev_note(0xcef210, all), nb_note(0xcef210, *name), dev_next() % 3 ? dev_next() % 50 : ~0u; }
static U __thiscall birch_riders(U *all, U many) { return h6_note<0x81dc30>((U)(uintptr_t)all, many), all[0] = ic_p(AU_T), all[1] = many, dev_next(); }
static U *__thiscall birch_matrix_of(U all, U *to, U **name) { dev_note(0xcef610, all), nb_note(0xcef610, *name); for (U k = 0; k < 16; k++) to[k] = dev_next(); return to; }
static void birch_rides(Rng &r) {
    brief_fresh(r), *arena<U>(AU_A + 0x84) = ic_p(AU_B), *arena<U>(AU_B + 0xc) = ic_p(AU_B + 0x40), *arena<U>(AU_B + 0x58) = ic_p(AU_B + 0x60), *arena<U>(AU_B + 0x60) = ic_p(AU_C), *arena<U>(AU_C + 8) = r.range(0, 4) ? ic_p(AU_D) : 0, *arena<U>(AU_A + 0x7c) = r.next(), *arena<U>(AU_A + 0x58) = r.next();
}
static U __thiscall birch_is_named(U all, U **name) { return dev_note(0xbe82b0, all), nb_note(0xbe82b0, *name), dev_next() % 3 ? dev_next() | 1 : 0; }
// a window with a bar
static U *__thiscall birch_grey(U *to, float a, float b, float c) { return dev_note(0x402bf0, yew_bits(a)), dev_note(0x402bf0, yew_bits(b)), dev_note(0x402bf0, yew_bits(c)), *to = dev_next(), to; }
static U __thiscall birch_picture(U self, U **name, AshColour colour, float size) { return h6_note<0xc66d30>(self, colour.all, yew_bits(size)), nb_note(0xc66d30, *name), self; }
static U __thiscall birch_bar(U self, U **name, U picture, const U *place, U how, float size, U a, AshColour colour, U b) { return h6_note<0xc699c0>(self, picture, place[0], place[1], how, yew_bits(size), a, colour.all, b), nb_note(0xc699c0, *name), self; }
static void birch_scrolled(Rng &r) { birch_args(r, 6); if (r.range(0, 3)) arena<U>(0x60)[3] = 0; }
static const U BIRCH_TABS[] = {0x1305b34, 0x13046f8, 0x13054a4, 0x1300b94, 0x12fb4b8, 0x12fcf34, 0x12fd7d8};
static void birch_help(Rng &r) { brief_fresh(r), *arena<U>(0x60) = (U)r.range(-1, 8); for (U at : BIRCH_TABS) rpv_global(at) = due_words(r); }
// a lamp
static U __thiscall birch_lod(U all, U model, U *lod) { return h6_note<0x840070>(all, model, *lod), *lod = dev_next() % 4, dev_next(); }
static U *__thiscall birch_turned(U self, U *to) { dev_note(0x83a160, self); for (U k = 0; k < 16; k++) to[k] = dev_next(); return to; }
static void birch_lamp(Rng &r) {
    brief_fresh(r), apt_byte(r, IC_SELF + 0x184, 1), apt_byte(r, IC_SELF + 0x1e8, 1), apt_byte(r, IC_SELF + 0x154, 1), ic_self(0x16c) = r.range(0, 5) ? ic_p(AU_A) : 0, rpv_global(0x1106e38) = ic_p(AU_T), rpv_global(0x10f0a18) = r.next(), rpv_global(0x10f0a1c) = r.next(), *arena<U>(AU_A + 0x50) = (U)r.range(0, 3), *arena<U>(AU_A + 0x54) = ic_p(AU_B);
    if (r.range(0, 1)) ic_self(0x180) = ~0u;
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 4) = ic_p(AU_B + 0x20 + k * 0x20), *arena<U>(AU_B + 0x38 + k * 0x20) = ic_p(AU_C + k * 4);
}
// places exchanged
static void birch_places(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1309020) = 0, *arena<U>(0x60) = (U)r.range(-1, 7), *arena<U>(0x64) = (U)r.range(-1, 7), swift_ref(r, IC_SELF + 0x104, 0x14, r.range(0, 3) ? brief_thing(0) : 0, 0, 0);
    for (U k = 0; k < 9; k++) swift_ref(r, IC_SELF + 0x48 + k * 0x14, 0x14, r.range(0, 4) ? brief_thing(k % 2) : 0, 0, 1 + k % 2), quick_link(0x48 + k * 0x14, k);
    for (U k = 1; k < 3; k++) *arena<U>(BRIEF_REFS + k * 0x40 + 0x20) = ic_p(0x1c100 + k * 0x10);
    swift_ref(r, IC_SELF + 0x104, 0x14, r.range(0, 3) ? brief_thing(0) : 0, 0, 0);
    ic_self(0x40) = r.range(0, 1) ? *arena<U>(0x60 + 4 * (U)r.range(0, 1)) : (U)r.range(0, 6);
    for (U k = 0; k < 2; k++) *arena<U>(AU_A + 0xa0 + k * 0x100) = ic_p(AU_B + k * 0x100), *arena<U>(AU_B + 0x30 + k * 0x100) = r.next() | r.next();
}
static U __thiscall birch_held(U thing) { static const U WHERE[] = {0, AU_A, AU_A + 0x100}; dev_note(0x46c0a0, thing); const U at = WHERE[dev_next() % 3]; return at ? ic_p(at) : 0; }
// tools ended
static U __thiscall birch_sounds(U self, U a, U b, U c) { return h6_note<0x8dd190>(self, a, b, c), rpv_global(0x1313c60) = ic_p(AU_B), self; }
static void birch_tools(Rng &r) {
    brief_fresh(r), whin_object(r, 0x1313c60, AU_B), apt_byte(r, AU_B + 0x2c, 1), rpv_global(0x1313c64) = r.next(), rpv_global(0x10edc40) = r.range(0, 1) ? r.next() : 0, rpv_global(0x12f4f54) = r.next();
    rpq_table(AU_D, swift_table(0), {AUV(0, 7002620, AuAny, AuW, AuW)}), rpq_table(AU_A + 0x40, swift_table(1), {AUV(0x70, 7002621, AuYes, AuW)});
    for (U at : {0x9cu, 0x94u, 0x40u, 0x98u, 0xa0u, 0xa4u}) ic_self(at) = r.range(0, 1) ? ic_p(AU_D) : 0;
    ic_self(0x3c) = r.range(0, 1) ? ic_p(AU_C) : 0, ic_self(0x38) = r.range(0, 4) ? ic_p(AU_A) : 0;
}
// batches
static void birch_batches(Rng &r) {
    brief_fresh(r);
    for (U at = AU_T; at < 0x16200; at += 4) *arena<U>(at) = r.next();
    for (U k = 0; k < 3; k++) ic_self(k * 12) = ic_p(AU_A + k * 0x10), ic_self(k * 12 + 4) = (U)r.range(-1, 3);
    for (U k = 0; k < 12; k++) *arena<U>(AU_A + k * 4) = ic_p(0x10900 + (U)r.range(0, 5) * 0x20);
    for (U k = 0; k < 6; k++) *arena<U>(0x10904 + k * 0x20) = ic_p(AU_B + k * 0xc), *arena<U>(0x10908 + k * 0x20) = (U)r.range(-1, 3), apt_byte(r, 0x1091c + k * 0x20, 1);
    for (U k = 0; k < 18; k++) *arena<U>(AU_B + k * 4) = ic_p(0x10a00 + (U)r.range(0, 3) * 0x80);
    for (U k = 0; k < 4; k++) *arena<U>(0x10a28 + k * 0x80) = ic_p(AU_T + k * 0x400), *arena<U>(0x10a2c + k * 0x80) = (U)r.range(-1, 3), *arena<U>(0x10a50 + k * 0x80) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) for (U p = 0; p < 3; p++) *arena<U>(AU_T + k * 0x400 + p * 0x130) = (U)r.range(-1, 3), *arena<U>(AU_T + k * 0x400 + p * 0x130 + 0x10) = ic_p(0x14200 + (k * 3 + p) * 0xc0);
    ic_self(0x130) = r.range(0, 2) ? ic_p(0x15000) : 0, ic_self(0x138) = r.range(0, 2) ? ic_p(0x15100) : 0;
}
// a car's effects
static U *__thiscall birch_kind(U self, U *to) { return dev_note(0x510910, self), *to = wordy_any(), to; }
static U __thiscall birch_effect_room(U *all, U many) { return h6_note<0x51be40>((U)(uintptr_t)all, many), all[0] = ic_p(AU_T), all[1] = many, dev_next(); }
static U __thiscall birch_other(U **one, U **other) { return nb_note(0xbce9d0, *one), nb_note(0xbce9d1, *other), dev_next() % 2 ? dev_next() | 1 : 0; }
static U __thiscall birch_effect(U all, U **name) { return dev_note(0x9c5d50, all), nb_note(0x9c5d50, *name), dev_next() % 5 ? brief_thing(dev_next() % 3) : 0; }
static void birch_effects(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13417cc) = 0, ic_self(0x95c) = r.range(0, 5) ? ic_p(AU_B + 4) : 0, ic_self(0x960) = ic_self(0x95c) ? (U)r.range(-1, 3) : 0, *arena<U>(AU_B) = r.next(), ic_self(0x420) = ic_p(AU_D), rpq_table(AU_D, swift_table(3), {AUV(0, 7002622, AuAny, AuW, AuIn<1>)}), *arena<U>(AU_A + 0x40) = ic_p(AU_C), *arena<U>(AU_A + 0x44) = (U)r.range(-1, 4);
    for (U k = 0; k < 3; k++) swift_ref(r, AU_B + 8 + k * 0x28, 0x14, r.range(0, 3) ? brief_thing(k) : 0, 0, k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(k), {AUV(0, 7002623, AuAny, AuW, AuW)});
    for (U k = 0; k < 20; k++) *arena<U>(AU_C + k * 4) = k % 5 < 3 ? wordy_any() : r.next();
}
// a movement
static U __thiscall birch_moves(U all, U kind, U way, const U *key) { h6_note<0x5d1d80>(all, kind, way); for (U k = 0; k < 10; k++) dev_note(0x5d1d80, key[k]); return dev_next() % *arena<U>(AU_T) ? 0 : ic_p(AU_B); }
static U __thiscall birch_has(U all, const U *key) { dev_note(0x5d1d30, all); for (U k = 0; k < 10; k++) dev_note(0x5d1d30, key[k]); return dev_next() % 5 ? 0 : dev_next(); }
static U __thiscall birch_key(U *key) { dev_note(0x5d10b0, 1); for (U k = 0; k < 10; k++) key[k] = dev_next(); return (U)(uintptr_t)key; }
static U __thiscall birch_nearest(U *key, U without, U *search) {
    dev_note(0x5d1840, without), dev_note(0x5d1840, search[0]), dev_note(0x5d1840, search[1]), dev_note(0x5d1840, search[2]), dev_note(0x5d1840, h6_at((void *)(uintptr_t)search[13]));
    for (U k = 0; k < 10; k++) dev_note(0x5d1840, key[k]), dev_note(0x5d1841, search[3 + k]);
    if (dev_next() % 3 == 0) { search[2] = dev_next() & 0x7fffffff; for (U k = 0; k < 10; k++) search[3 + k] = dev_next(); }
    return dev_next();
}
static void birch_movement(Rng &r) {
    static const U OFTEN[] = {2, 50, 700, 3000, 9000};
    brief_fresh(r), *arena<U>(0x60) = r.next(), *arena<U>(AU_T) = OFTEN[r.range(0, 4)], ic_self(0x5d8) = r.next(), ic_self(0x5dc) = r.range(0, 1) ? r.next() : 0;
    for (U k = 0; k < 10; k++) ic_self(0x5e4 + k * 4) = r.range(0, 1) ? r.next() : 0;
}
// a resource's own files
static void __cdecl birch_told(const char *how, const char *a, const char *b) { ra_letters(0xbdab30, how), ra_letters(0xbdab30, a); if (strstr(how, "no %s")) ra_letters(0xbdab30, b); }
static void birch_overlay(Rng &r) {
    static const U FILES[] = {0, AU_C, AU_D};
    brief_fresh(r), *arena<U>(0x60) = (U)r.range(-1, 4), *arena<U>(AU_A + 0x9c) = ic_p(AU_B), ic_self(0x24) = wordy_text(re_one_of(RE_WORDS), true), ic_self(0x100) = ic_p(AU_T), ic_self(0xfc) = ic_p(AU_T + 0x40), rpq_table(AU_B, swift_table(0), {AUV(8, 7002624, AuAny, AuW), AUV(0xc, 7002625, AuAny, AuW)});
    const auto file = [&] { const U at = FILES[r.range(0, 2)]; return at ? ic_p(at) : 0; };
    ic_self(0x5c) = r.range(0, 4) ? ic_p(AU_C) : 0, ic_self(0x60) = file(), ic_self(0x104) = file();
    for (U k = 0; k < 5; k++) *arena<U>(AU_T + k * 4) = (U)r.range(-1, 3);
}
static const U BIRCH_ENDED[] = {0x11c, 0x120, 0x124, 0x128, 0x12c, 0x130, 0x134, 0x138, 0x144, 0x274, 0x278, 0x13c, 0x140, 0x114, 0x118, 0x10c, 0x110};
static void birch_options(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce008) = r.next(), rpq_table(AU_D, swift_table(0), {AUV(0, 7002626, AuAny, AuW, AuW)}), rpq_table(AU_D + 0x40, swift_table(0), {});
    for (U at : BIRCH_ENDED) ic_self(at) = r.range(0, 2) ? ic_p(AU_D + (U)r.range(0, 1) * 0x40) : 0;
    ic_self(0x14c) = r.range(0, 4) ? ic_p(AU_A) : 0, ic_self(0x150) = ic_self(0x14c) ? (U)r.range(-1, 3) : 0;
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 4) = r.range(0, 2) ? ic_p(AU_D) : 0;
}
// an animal picked
static U __thiscall birch_far(U run) { return dev_note(0x4eeef0, run), dev_next() % 6 - 1; }
static U __thiscall birch_low(U run) { return dev_note(0x4eef10, run), dev_next() % 6 - 1; }
static void birch_picked(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), a[0] = (U)r.range(0, 3), a[1] = (U)r.range(0, 3), a[2] = r.next(), a[3] = r.next(), a[4] = r.next(), ic_self(0x50) = r.range(0, 9) ? 1 : r.next(), ic_self(0x4d8) = ic_p(AU_D + 0x100), rpq_table(AU_D + 0x100, swift_table(0), {AUV(0x144, 7002627, AuAny, AuW)}), ic_self(0x4cc) = ic_p(0x10800), apt_byte(r, 0x10894, 1);
    rpv_global(0x1342708) = r.range(0, 5) ? ic_p(AU_A) : 0, *arena<U>(AU_A) = r.range(0, 5) ? ic_p(AU_B) : 0, apt_byte(r, AU_B + 0xa4, 3), *arena<U>(AU_C + 0x84) = r.range(0, 5) ? ic_p(AU_D) : 0, *arena<U>(AU_D + 8) = ic_p(AU_D + 0x40), *arena<U>(AU_D + 0x88) = (U)r.range(-1, 3), *arena<U>(AU_D + 0x8c) = (U)r.range(-1, 3);
    rpv_global(0x12f83f0) = ic_p(AU_T), *arena<float>(AU_T + 0x84) = r.real(0, 300), *arena<float>(AU_T + 0x7c) = r.range(0, 1) ? *arena<float>(AU_T + 0x84) : r.real(0, 300), rpv_global(0x12f8084) = r.range(0, 1) ? ic_p(AU_T + 0x100) : 0;
    if (r.range(0, 1)) apt_set(0x10894, 1);
}
// a balloon
static U __thiscall birch_sound(U *self, U a, U b, U c, U d, const U *still, U f) { return h6_note<0x47d160>((U)(uintptr_t)self, a, b, c, d, still[0], still[1], still[2], f), self[0xc / 4] = ic_p(AU_B), self[0x18 / 4] = dev_next() % 3, self[0x30 / 4] = dev_next(), self[0x44 / 4] = wordy_any(), ((uint8_t *)self)[0x11] = (uint8_t)(dev_next() % 2), (U)(uintptr_t)self; }
static U *__thiscall birch_shot(U *ref, const char *name, U from, U one) { return ra_letters(0x5a3350, name), dev_note(0x5a3350, from), dev_note(0x5a3350, one), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
static void birch_balloon(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.next(), ic_self(0x4c) = ic_p(AU_A), broom_list(AU_A, AU_T, (U)r.range(1, 2)); }
// pictures placed
static U __cdecl birch_block(U size) { return dev_note(0xbcdfd0, size), ic_p(0x14000); }
static void birch_pictures(Rng &r) {
    static const U KINDS[] = {0, 3, 4, 2, 1, 0, 3};
    U *const a = arena<U>(0x60);
    birch_args(r, 3), a[0] = 0x3f800000, a[1] &= 0xbfffffff, a[2] &= 0xbfffffff, ic_self(0) = r.range(0, 9) ? ic_p(AU_A) : 0, ic_self(4) = (U)r.range(0, 3), *arena<U>(AU_A + 0x50) = (U)r.range(0, 3), *arena<U>(AU_A + 0x54) = ic_p(AU_B), ic_self(0x28) = ic_p(AU_T), ic_self(0x2c) = (U)r.range(-1, 5), ic_self(0x30) = (U)r.range(0, 8), ic_self(0x1c) = r.range(0, 2) ? r.next() : 0, rpv_global(0x1310e60) = r.next(), rpv_global(0x13d0e04) = r.next();
    for (U k = 0; k < 8; k++) *arena<U>(AU_T + k * 4) = r.range(0, 4) ? r.next() : 0;
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 4) = ic_p(AU_B + 0x20 + k * 0x20), *arena<U>(AU_B + 0x38 + k * 0x20) = ic_p(AU_B + 0x100 + k * 4), *arena<U>(AU_B + 0x100 + k * 4) = ic_p(AU_C + k * 0x20), *arena<U>(AU_C + k * 0x20) = KINDS[r.range(0, 6)], *arena<U>(AU_C + k * 0x20 + 8) = ic_p(AU_D), *arena<U>(AU_C + k * 0x20 + 0x14) = ic_p(AU_D + 0x40);
    *arena<U>(AU_D + 0x24) = (U)r.range(-1, 4), *arena<U>(AU_D + 0x28) = ic_p(AU_D + 0x100), *arena<U>(AU_D + 0x40 + 0x44) = (U)r.range(0, 3), *arena<U>(AU_D + 0x40 + 0x48) = ic_p(AU_D + 0x100), *arena<U>(AU_D + 0x40 + 0x38) = (U)r.range(0, 3), *arena<U>(AU_D + 0x40 + 0x3c) = ic_p(AU_D + 0x110);
    for (U k = 0; k < 8; k++) *arena<U>(AU_D + 0x100 + k * 4) = ic_p(0x10a00 + k * 0x10), *arena<U>(0x10a04 + k * 0x10) = r.range(0, 2) ? r.next() : 0;
}
// waterfalls
static int __cdecl birch_line(U row, U column, const char *how, ...) {
    char line[200];
    va_list all;
    va_start(all, how), vsnprintf(line, sizeof line, how, all), va_end(all);
    return dev_note(0x496c60, row), dev_note(0x496c60, column), ra_letters(0x496c60, line), (int)dev_next();
}
static void birch_falls(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x133a158) = 0, rpv_global(0x1103b9c) = r.range(0, 9) ? r.next() : 0, apt_byte(r, IC_SELF + 0x315, 9), ic_self(0x6c) = ic_p(AU_A), broom_list(AU_A, AU_A + 0x20, (U)r.range(0, 3)), *arena<U>(AU_A) = r.range(0, 4) ? *arena<U>(AU_A) : 0, *arena<U>(AU_A + 8) = ic_p(AU_B), ic_self(0x310) = (U)r.range(0, 11), ic_self(0x318) = (U)r.range(0, 2), apt_byte(r, IC_SELF + 0x324, 1), ic_self(0x328) = ic_p(AU_C), ic_self(0x32c) = ic_p(AU_C + 0x40), *arena<U>(AU_C + 0x20) = ic_p(AU_D), *arena<U>(AU_C + 0x60) = ic_p(AU_D + 0x40);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + 0x28 + k * 0x10) = ic_p(AU_B + (k + 1) * 0x20);
    for (U k = 0; k < 5; k++) swift_ref(r, AU_B + k * 0x20, 0x14, brief_thing(k % 3), 0, k), *arena<float>(BRIEF_THINGS + k % 3 * 0x200 + 0xf4) = r.real(-100, 100), *arena<float>(BRIEF_THINGS + k % 3 * 0x200 + 0x12c) = r.real(-100, 100);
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
            {0x4833d0, birch_screens, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, {{0x483340, (void *)birch_sizes}, AU(4831f0, AuAny, AuW)}, {0x12f4618, 0x13d0db4, 0xf263e4}, 5000},
            {0x439280, birch_park, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_T + 0x100)), 0u; }, wordy_texts({all_there, known, room, AU(46fc00, AuAny, AuW), {0x4363d0, (void *)birch_now}, AU(454b20, AuAt<0x10800>, AuW, AuW), {0x4261f0, (void *)birch_looks}, AUC(425920, AuAny), AU(9fc8f0, AuAny, AuW, AuW), AU(436b40, AuAny, AuW, AuW), AU(9fc960, AuAny, AuW, AuW, AuW), AU(9fc980, AuAny, AuW, AuW), AU(425d40, AuAny, AuW), AU(47e0d0, AuAny, AuW), AUC(8ea330, AuAny), AU(8ee760, AuAny, AuW), AU(454ee0, AuAny, AuW), AU(9fe290, AuAny, AuW), AUC(cc2360, AuAny), AUC(882660, AuAny), AUC(7048e0, AuAny), AU(704160, AuAny, AuW), AU(7b6180, AuFirst, AuW, AuW), AU(7b28e0, AuAny, AuW, AuW), AU(a0bd80, AuAny, AuW, AuW), AU(436c00, AuAny, AuW), AU(9fcaf0, AuAny, AuW), AUC(a63450, AuAt<AU_C>), AU(cd6850, AuAny, AuW, AuW), {0x947720, (void *)birch_lamps}, AU(9447b0, AuAny, AuW), AU(426130, AuAny, AuW), AU(480e40, AuAny, AuW), AU(a62ea0, AuAny, AuW), AUC(9ead70, AuAt<AU_T>), {0x626b90, (void *)birch_letters}, AU(4364d0, AuAny, AuIn<1>)}), {0x11057bc, 0x1106d8c, 0x1103b6c, 0x12f018c, 0x1103c80, 0x10ec70c, 0x13429a8, 0x133a270, 0x1341930, 0x12f0058, 0x1105798, 0x110579c, 0x10ec710, 0x13070f8, 0x1306cd0, 0x13422c0, 0x13d316c, 0x10ec714, 0x10ec718, 0x10ec71c, 0x12f83f0}, 3000},
            {0x644fc0, birch_painted, answers_of, {}, {}, 10000},
            {0x81e050, birch_rides, nothing, wordy_texts({AU(cdee80, AuAny, AuW, AuW), AU(833850, AuAt<AU_A>, AuW), {0x81d120, (void *)birch_bone}, {0xcef210, (void *)birch_has_bone}, {0x81dc30, (void *)birch_riders}, {0xcef610, (void *)birch_matrix_of}, AU(8335e0, AuAny, AuW, AuW), AU(833890, AuAny, AuW)}), {}, 3000},
            {0x9c5dc0, brief_fresh, nothing, wordy_texts({all_there, known, prints, {0xbe82b0, (void *)birch_is_named}, {0x9c5660, (void *)&ash_titled<0x9c5660>}, AU(9c9220, AuFirst, AuW, AuW, AuW, AuW), AU(9c6b40, AuAny, AuW, AuW), AU(9c5a80, AuAny, AuW, AuW), AU(9c5b80, AuAny, AuW)}), {}, 500},
            {0xc69ab0, birch_scrolled, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, wordy_texts({all_there, AU(c69910, AuAny, AuW, AuW, AuW, AuW), {0x402bf0, (void *)birch_grey}, {0xc66d30, (void *)birch_picture}, {0xc699c0, (void *)birch_bar}}), {}, 1000},
            {0x4c3eb0, birch_help, [](void *fn) { return ((U(__fastcall *)(void *, U))fn)(arena<void>(BRIGHT_OUT), *arena<U>(0x60)); }, wordy_texts({}), {0x1305b34, 0x13046f8, 0x13054a4, 0x1300b94, 0x12fb4b8, 0x12fcf34, 0x12fd7d8}, 1000},
            {0x83cfb0, birch_lamp, nothing, {AUC(841750, AuAny), {0x840070, (void *)birch_lod}, {0x83a160, (void *)birch_turned}, AUC(87c930, AuAny), AU(87ca90, AuAny, AuW, AuIn<16>, AuW, AuIn<3>, AuW, AuW), AU(87b910, AuAny, AuW, AuW, AuIn<16>), AU(87bae0, AuAny, AuW, AuW, AuIn<1>), AU(83cd30, AuAny, AuW), AU(87c330, AuAny, AuW, AuW)}, {0x1106e38, 0x10f0a18, 0x10f0a1c}, 5000},
            {0x784030, birch_places, says_two, {no_handle, let_go, {0x46c0a0, (void *)birch_held}, AU(7838d0, AuAny, AuW, AuW), AU(7caf00, AuAny, AuW), {0x40f730, (void *)nt_plain_gone}}, {0x1309020}, 10000},
            {0x4e1a30, birch_tools, nothing, {all_there, known, AU(a06a30, AuAny, AuW), AUC(bce000, AuAny, AuW), {0x8dd190, (void *)birch_sounds}, AUF(4797b0, AuAny, AuW, AuB), AU(8dd710, AuAny, AuW), AU(8dd380, AuAny, AuW, AuW), AU(7fae60, AuAny, AuW), AU(63ab90, AuAny, AuW), AU(8dd6d0, AuAny, AuW), AU(7fae20, AuAny, AuW), AU(63d010, AuAny, AuW)}, {0x1313c60, 0x1313c64, 0x10edc40, 0x12f4f54}, 5000},
            {0x84edc0, birch_batches, nothing, {}, {}, 5000},
            {0x51dbd0, birch_effects, nothing, wordy_texts({handle, let_go, AUC(477680, AuAny), AU(9d4c70, AuAt<AU_A>, AuW), {0x510910, (void *)birch_kind}, {0xddcf39, (void *)moor_each_gone}, AU(513620, AuAny, AuW), {0xbce9d0, (void *)birch_other}, {0x51be40, (void *)birch_effect_room}, AUC(9c5560, AuAny), {0x9c5d50, (void *)birch_effect}, {0x510890, (void *)&auc_assigned<0x510890>}}), {0x13417cc}, 5000},
            {0x4f1740, birch_movement, given, {{0x5d1d80, (void *)birch_moves}, AU(5d0630, AuAny, AuW), AU(5d0640, AuAny, AuW), AU(5d13c0, AuAny, AuW), {0x5d1d30, (void *)birch_has}, {0x5d10b0, (void *)birch_key}, {0x5d1840, (void *)birch_nearest}}, {}, 500},
            {0xcaf090, birch_overlay, given, wordy_texts({AU(c3abf0, AuUpTo<6>, AuW), AUC(c374c0, AuAt<AU_A>), AU(c3b7c0, AuAny, AuW), AU(c3b790, AuNo, AuW), AU(c3c0d0, AuAny, AuW), AU(c3ad30, AuUpTo<3>, AuW, AuW), AU(c40280, AuAny, AuW, AuW, AuW, AuW), AU(cadca0, AuAny, AuW, AuW, AuIn<1>, AuIn<1>), AU(c20f60, AuAny, AuW), AU(c3e840, AuYes, AuW, AuW), AU(c3ff60, AuYes, AuW, AuW, AuW, AuW, AuW), AUC(bda0a0, AuYes), {0xbd02b0, (void *)whin_bytes_room}, {0xbdab30, (void *)birch_told}}), {}, 10000},
            {0xaa5c80, birch_options, nothing, {AUC(607d00, AuAny), AU(6af760, AuAny, AuW), AUC(bce010, AuAny, AuW), unlistened, AU(6b0150, AuAny, AuW), AU(63a9c0, AuAny, AuW)}, {0x13ce008}, 3000},
            {0x4f6cd0, birch_picked, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; }, {all_there, AU(a1f810, AuAt<AU_C>, AuW), {0x4eeef0, (void *)birch_far}, {0x4eef10, (void *)birch_low}, AU(4f5950, AuAny, AuW, AuW, AuW, AuW, AuW), AU(638790, AuFirst, AuW, AuW, AuW), AU(659770, AuFirst, AuW, AuW), AU(6595d0, AuAny, AuW, AuW)}, {0x1342708, 0x12f83f0, 0x12f8084}, 10000},
            {0xa280a0, birch_balloon, given, wordy_texts({all_there, ref_gone, AUC(9c5560, AuAny), {0x9c5d50, (void *)birch_effect}, AU(9d4fc0, AuAny, AuW, AuW), AU(9d4e50, AuAny, AuW, AuW, AuW), {0x5a3350, (void *)birch_shot}, {0x47d160, (void *)birch_sound}, AU(ce4770, AuAny, AuW, AuW)}), {}, 1000},
            {0x83b8a0, birch_pictures, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, wordy_texts({alloc, lookup, {0xbcdfd0, (void *)birch_block}, AU(cc1f30, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd88e0, AuAny, AuW, AuIn<3>), AU(cc2090, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW)}), {0x1310e60, 0x13d0e04}, 10000},
            {0x929700, birch_falls, nothing, {{0x496c60, (void *)birch_line}}, {0x133a158, 0x1103b9c}, 5000},
        });
    }
#endif
