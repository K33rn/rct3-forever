// Twenty-nine more functions that ask what a thing refers to: windows and controls, thoughts, pools and animals ended (forever/src/rewrite/repeats_zzzzh.cpp).
#if EQUIV_PART == 1
struct WhinRef { U words[5]; };
template <U AT> static U **__fastcall whin_number(U **to, U number) { return dev_note(AT, number), *to = (U *)(uintptr_t)wordy_any(), to; }
static void whin_object(Rng &r, U global, U at) { rpv_global(global) = r.range(0, 1) ? ic_p(at) : 0; }
static void whin_packs(Rng &r) { rpv_global(0x130ac24) = (U)(r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x130ac28) = r.next(); }
static void whin_blocks(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x130bbec, 0, 0x3c0, 0, true), ic_self(0x294) = ic_p(AU_A), *arena<U>(AU_A + 0x20) = (U)r.range(-1, 4), *arena<U>(AU_A + 0x24) = ic_p(AU_B), apt_set(AU_C + 1, (uint8_t)r.range(0, 4)), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    rpq_table(BRIEF_THINGS + 0x40, swift_table(0), {AUV(0x1c, 7002419, AuAny, AuW, AuIn<6>)}), rpq_table(IC_SELF + 0x40, swift_table(1), {AUV(0x24, 7002420, AuAny, AuW)});
}
static void whin_family(Rng &r) {
    const U many = (U)r.range(0, 3);
    brief_fresh(r), rpv_global(0x13064bc) = 0, ic_self(0xd4) = r.range(0, 7) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 4) = ic_p(AU_B), *arena<U>(AU_A + 0xc) = many, ic_self(0xdc) = ic_p(AU_C), ic_self(0xec) = ic_p(0x10a00), *arena<U>(AU_C + 0x2cc) = ic_p(0x10900);
    if (r.range(0, 2) == 0) *arena<U>(AU_A + 0x18) = 0;
    if (r.range(0, 1)) *arena<U>(AU_A + 0x20) = *arena<U>(AU_A + 0x1c);
    for (U k = 0; k < many; k++) swift_ref(r, AU_B + k * 0x14, 0x14, brief_thing(k), 0, k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x40) = wordy_any(), *arena<U>(0x10900 + k * 4) = r.range(0, 3) ? wordy_any() : *arena<U>(BRIEF_THINGS + k * 0x200 + 0x40);
}
static void whin_pool(Rng &r) {
    brief_fresh(r), ic_self(0x198) = r.range(0, 2) ? ic_p(AU_A) : 0, ic_self(0x214) = r.range(0, 1) ? ic_p(AU_B) : 0, whin_object(r, 0x1313c60, AU_C), rpv_global(0x1313c64) = r.next(), rpv_global(0x13cdfe4) = r.next(), rpq_table(AU_B, swift_table(0), {AUV(0, 7002421, AuAny, AuW, AuW)});
}
static void whin_fences(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13d05fc, 0, 0xc4, 0, true), ic_self(0x64) = (U)r.range(0, 4), ic_self(0x68) = (U)r.range(0, 4), ic_self(0x6c) = ic_p(AU_A), ic_self(0x74) = ic_p(AU_C), ic_self(0xac) = (U)r.range(-1, 2), *arena<U>(BRIEF_THINGS + 0x50) = ic_p(0x10900);
    for (U k = 0; k < 16; k++) *arena<U>(AU_A + k * 0x18) = (U)r.range(-1, 2);
    const U *const own = (const U *)(uintptr_t)ic_self(0xb4);
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + k * 0xb8 + 8) = ic_p(0x10a00 + k * 8), arena<U>(0x10a00 + k * 8)[0] = own[0] + (U)(r.range(0, 3) == 0), arena<U>(0x10a00 + k * 8)[1] = own[1] + (U)(r.range(0, 3) == 0);
}
static U whin_letters(Rng &r) { return r.range(0, 2) ? ((U *)(uintptr_t)wordy_any())[3] : 0; }
static void whin_heights(Rng &r) { brief_fresh(r), rpv_global(0x1301a58) = whin_letters(r), rpv_global(0x1303a2c) = whin_letters(r), rpv_global(0x1106cf8) = ic_p(AU_A), apt_byte(r, AU_A + 0x30, 1), apt_byte(r, AU_A + 0x34, 1); }
static void __fastcall whin_tidied(const char *letters) { ra_letters(0x49d480, letters); }
static void whin_amount(Rng &r) { brief_fresh(r), *arena<float>(IC_SELF + 0x78) = r.range(0, 5) ? r.real(-1000, 1000) : r.real(-1e12f, 1e12f), rpq_table(IC_SELF, swift_table(0), {{0x34, (void *)&gorse_says<0x7002422>}}); }
static void whin_missing(Rng &r) {
    brief_fresh(r), whin_packs(r), ic_self(0xd4) = r.range(0, 5) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0xd4) = ic_p(AU_B), *arena<U>(AU_A + 0xd8) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 0x1c + 0x14) = wordy_any(), *arena<U>(AU_B + k * 0x1c + 0x18) = (U)r.range(-1, 3);
}
static void __thiscall whin_bytes_room(U **text, U room) { dev_note(0xbd02b0, room), (*text)[2] = room + 1; }
static void __cdecl whin_error(const char *how, const char *one, const char *other) { ra_letters(0xc34850, how), ra_letters(0xc34851, one), ra_letters(0xc34852, other); }
static void whin_kinds(Rng &r) {
    const U many = (U)r.range(0, 4);
    brief_fresh(r), ic_self(0x6c) = ic_p(AU_A), *arena<U>(AU_A + 0x30) = (U)r.range(1, 6), *arena<U>(AU_A + 0x3c) = ic_p(AU_B), *arena<U>(AU_B + 0x10) = many * 0x14 + (U)r.range(0, 0x13), *arena<U>(AU_B + 0x18) = ic_p(AU_C), ic_self(0xa8) = (U)r.range(0, 8), ic_self(0xac) = ic_p(AU_D), rpv_global(0x10f3058) = (r.next() & ~0xffu) | (U)(r.range(0, 4) != 0), ic_self(0x24) = wordy_text(r.range(0, 1) ? "main" : "Style", true), gorse_loose(ic_self(0x24), r);
    for (U k = 0; k < 5; k++) *arena<U>(AU_C + k * 0x14) = (U)r.range(0, 7);
}
static void whin_avatar(Rng &r) { brief_fresh(r), ic_self(0xe40) = ic_p(AU_A), *arena<uint16_t>(AU_A + 4) = (uint16_t)r.range(0, 2), rpq_table(AU_A, swift_table(0), {AUV(4, 7002423, AuAny, AuW)}); for (U at : {0xf8u, 0xee4u, 0xee8u, 0xe28u}) ic_self(at) = r.range(0, 1) ? r.next() : 0; }
static void whin_shade(Rng &r) {
    brief_fresh(r), rpv_global(0x10ed76c) = (U)r.range(-2, 5), rpv_global(0x10ed780) = (U)(r.range(0, 3) != 0), rpv_global(0x13d0e04) = r.next(), rpv_global(0x13d0db8) = r.next(), ic_self(0x170) = (U)r.range(10, 11), ic_self(0x178) = r.range(0, 1) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 4) = (U)r.range(0, 3), ic_self(0x1c0) = r.range(0, 1) ? ic_p(AU_B) : 0;
    rpq_table(AU_A, swift_table(0), {AUV(0, 7002424, AuAny, AuW, AuW)}), rpq_table(AU_B, swift_table(1), {AUV(0xc, 7002425, AuAny, AuW)}), rpq_table(AU_D, swift_table(2), {AUV(0x28, 7002426, AuYes, AuW)});
}
static U __thiscall whin_picture_found(U all, U **name) { return h6_note<0xbdf160>(all), re_note_bytes(0xbdf160, *name), dev_next(); }
static U __fastcall whin_park(U things) { dev_note(0x7a66b0, things); return dev_next() % 2 ? ((U *)(uintptr_t)*arena<U>(AU_A + 4))[3] : dev_next(); }
static U __thiscall whin_thought(U room, U a, U b, U c, const char *name, WhinRef who, U how) { return h6_note<0x7adc90>(room, a, b, c, how), name ? ra_letters(0x7adc90, name) : (void)0, dev_note(0x7adc90, ((U *)(uintptr_t)who.words[1])[2]), nt_plain_gone(who.words), room; }
static void whin_listed(U k) { *arena<U>(BRIEF_REFS + k * 0x40 + 0x20) = ic_p(0x1c100 + k * 0x10); }   // (what refers to it can be put in its list)
static void whin_thinks(Rng &r) { brief_fresh(r), nt_handles(), swift_ref(r, AU_A, 0x14, brief_thing(0)), whin_listed(0), whin_object(r, 0x1306c68, AU_B), whin_object(r, 0x12f5798, AU_C), arena<U>(0x60)[0] = (U)r.range(0, 9) ? (U)r.range(0, 0x37) : r.next(); }
static U __thiscall whin_bone(U self, U **name) { return h6_note<0x7002427>(self), nb_note(0x7002427, *name), dev_next(); }
static void whin_claw(Rng &r) { brief_fresh(r), rpv_global(0x10f05e4) = r.next(), rpq_table(AU_A + 8, swift_table(0), {{0, (void *)whin_bone}}); }
static void whin_members(Rng &r) {
    const U many = (U)r.range(0, 3);
    brief_fresh(r), nt_handles(), rpv_global(0x130654c) = 0, rpv_global(0x12fd810) = r.next(), arena<U>(0x60)[0] = ic_p(AU_A);
    for (U k = 0, before = AU_A; k <= many; k++, before = AU_B + (k - 1) * 0x10) *arena<U>(before) = k == many ? ic_p(AU_A + 0xc) : ic_p(AU_B + k * 0x10);
    for (U k = 0; k < many; k++) *arena<U>(AU_B + k * 0x10 + 8) = ic_p(AU_C + k * 0x40), swift_ref(r, AU_C + k * 0x40, 0x1c, r.range(0, 2) ? brief_thing(k) : 0, 0, k), whin_listed(k);
}
static U __thiscall whin_shown(U rows, U whose, WhinRef who, U *says) { return h6_note<0x666ae0>(rows, whose), nt_plain_gone(who.words), nb_note(0x666ae0, says), --says[0], dev_next(); }
static U __thiscall whin_plain(U rows, U whose, U what, U *says) { return h6_note<0x666870>(rows, whose, what), nb_note(0x666870, says), --says[0], dev_next(); }
static void whin_face(Rng &r) { brief_fresh(r), rpv_global(0x1309020) = 0, swift_ref(r, IC_SELF, 0x68, brief_thing(0)), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x108, 7002428, AuYes, AuW, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7002429, AuAny, AuW, AuW)}); }
static void whin_group(Rng &r) { brief_fresh(r), *arena<U>(AU_A) = r.range(0, 1) ? wordy_any() : wordy_text(""), rpv_global(0x1304b90) = whin_letters(r), rpq_table(IC_SELF, swift_table(0), {{0x50, (void *)&gorse_says<0x7002430>}}); }
static void whin_message(Rng &r) {
    static const U MESSAGES[] = {7, 8, 0x100, 0x100, 0x100, 0x102, 0x102, 0x101, 5, 0x103}, KEYS[] = {8, 9, 0xa, 0xd, 0x10, 0x11, 0x12, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x2d, 0x2e, 0x2f, 0x70, 0x7b, 0x7c, 0x6f};
    brief_fresh(r);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(BRIGHT_OUT + 0x10), a[1] = r.next(), a[2] = MESSAGES[r.range(0, 9)], a[3] = r.range(0, 1) ? KEYS[r.range(0, 23)] : r.range(0, 1) ? (U)r.range(0, 0x90) : r.next(), a[4] = r.next();
    rpv_global(0x13d0d84) = (a[2] == 0x100 || a[2] == 0x102 || r.range(0, 2)) ? ic_p(AU_A) : 0, rpv_global(0x10f2ec3) = (r.next() & ~0xffu) | (U)(r.range(0, 5) != 0), *arena<U>(AU_A + 0x140) = ic_p(AU_B), *arena<U>(AU_A + 0x144) = r.range(0, 1) ? r.next() : 0, *arena<U>(AU_B + 0x320) = (U)(r.range(0, 1) ? r.range(0, 5) : r.range(60, 65));
}
static void whin_pieces(Rng &r) {
    const U many = (U)r.range(0, 3);
    brief_fresh(r), due_of(r, IC_SELF, 0x12f54e0, 1, 0x64, 5), rpv_global(0x12f5608) = 0;
    U *const a = arena<U>(0x60), *const from = arena<U>(AU_A);
    for (U k = 0; k <= many; k++) *arena<U>(AU_B + k * 0x10) = k == many ? 0 : ic_p(AU_B + (k + 1) * 0x10);
    for (U k = 0; k < 4; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0x16c, k < 3 && r.range(0, 5) ? brief_thing(k + 1) : 0, 0, k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002431, AuAny, AuW, AuW)});
    a[0] = ic_p(AU_A), a[1] = r.range(0, 1) ? ic_p(BRIGHT_OUT + 0x10) : 0, from[0] = ic_p(AU_B), from[6] = r.range(0, 4) ? *arena<U>(AU_B + (U)r.range(0, 2) * 0x10 + 8) : r.next(), from[7] = brief_thing(0), from[8] = r.range(0, 1) ? brief_thing((U)r.range(0, 3)) : 0;
    rpq_table(AU_C + 0x40, swift_table(1), {AUV(0x24, 7002432, AuAny, AuW)}), apt_byte(r, AU_D + 0x14, 1);
}
static void whin_code(Rng &r) { brief_fresh(r), ic_self(0) = ic_p(AU_A), ic_self(0x10) = (U)(r.range(0, 9) == 0), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)(r.range(0, 5) ? r.range(0, 0x6a) : r.range(0, 1) ? 0x64 : r.range(0, 0xff)), ic_self(8) = (U)r.range(-3, 20), *arena<U>(AU_A + 0x24) = (U)r.range(-3, 20); }
static U __thiscall whin_where(U **text, U letter, U from) { return nb_note(0xbced70, *text), dev_note(0xbced70, letter & 0xff), dev_note(0xbced70, from), dev_next() % 3 ? dev_next() % 6 : ~0u; }
static U *__thiscall whin_sound(U *ref, U **name, U library, U one) { return re_note_bytes(0x7be680, *name), dev_note(0x7be680, library), dev_note(0x7be680, one & 0xff), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
static U __thiscall whin_put_on(U sounds, const char *name, U how, U what) { return h6_note<0x7be220>(sounds, how, what), ra_letters(0x7be220, name), dev_next(); }
static void whin_sounds(Rng &r) { static const char *const NAMES[] = {"Ride:Loop", "", "Music", "a:b:c", ":x"}; brief_fresh(r), due_letters(AU_A, NAMES[r.range(0, 4)]), arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(AU_A) : 0, whin_object(r, 0x13070cc, AU_B); }
static void whin_tools(Rng &r) {
    static const float WIDE[] = {600, 699.99994f, 700, 700.00006f, 1024};
    brief_fresh(r), whin_packs(r), rpv_global(0x12f83f0) = ic_p(AU_A), rpv_global(0x12f5318) = r.next(), *arena<float>(AU_A + 0x80) = r.range(0, 1) ? 0 : r.real(-9, 9), *arena<float>(AU_A + 0x88) = *arena<float>(AU_A + 0x80) + WIDE[r.range(0, 4)], *arena<U>(AU_B + 0x70) = r.range(0, 3) ? r.next() : 9;
}
static void whin_page(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = (U)r.range(0, 11), ic_self(0x15c) = (U)r.range(0, 11), ic_self(0x158) = r.range(0, 1) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(0), {AUV(0, 7002433, AuAny, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0x100, 7002434, AuAny, AuW, AuW), AUV(0xec, 7002435, AuAny, AuW, AuW)}), rpv_global(0x10eecb0) = ic_p(AU_B);
    const U many = (U)r.range(0, 3);
    for (U k = 0; k <= many; k++) *arena<U>(AU_B + k * 0x10) = k == many ? 0 : ic_p(AU_B + (k + 1) * 0x10);
}
static U *__thiscall whin_look(U *look, U **text, U colour, U much) { nb_note(0xc66d30, *text), dev_note(0xc66d30, colour), dev_note(0xc66d30, much); for (U k : {0u, 7u, 0x28u, 0x2cu}) look[k] = dev_next(); return look; }
static U __thiscall whin_within_says(U self, U other) { return h6_note<0xc60f10>(self, other), (dev_next() & ~0xffu) | (dev_next() % 2); }
__attribute__((naked)) static void whin_within() { __asm__("pushl %%edx\n\tpushl 8(%%esp)\n\tcall %c0\n\tpopl %%edx\n\tret $4" : : "i"(whin_within_says)); }   // (it leaves edx alone, which its caller counts on)
static void whin_field(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(AU_A), ic_self(0x18) = ic_p(AU_B), rpv_global(0x13e6d00) = ic_p(AU_C), *arena<U>(AU_C + 0x190) = r.range(0, 4) ? ic_p(AU_D) : 0, *arena<U>(AU_D + 0x18) = r.range(0, 5) ? r.range(0, 1) ? *arena<U>(AU_B + 0x18) : r.next() : 0, *arena<U>(AU_C + 0x108) = ic_p(AU_A + 0x80);
    rpq_table(AU_A + 0x80, swift_table(0), {AUV(0xa4, 7002436, AuAny, AuW, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0x70, 7002437, AuAny, AuW, AuW, AuIn<4>)});
}
static void whin_animal(Rng &r) {
    brief_fresh(r), apt_linked(IC_SELF + 0x170), rpv_global(0x13d01e8) = r.next(), ic_self(0x78) = r.range(0, 2) ? r.next() : 0, ic_self(0x17c) = r.range(0, 2) ? r.next() : ~0u, ic_self(0xd8) = r.range(0, 2) ? ic_p(AU_A + 4) : 0;
    const int how = r.range(0, 7);
    if (how < 2) ic_self(0x170 + (U)how * 4) = 0;
    if (how == 2) *arena<U>(0x1c344) = 0;
    if (how == 3) *arena<U>(0x1c350) = 0;
    for (U at : {0x16cu, 0x5cu, 0x58u}) ic_self(at) = wordy_any();
}
static void whin_paths(Rng &r) { brief_fresh(r), rpv_global(0x1306224) = r.range(0, 1) ? r.next() : r.next() & ~0xffu, arena<U>(0x60)[0] = r.range(0, 9) ? ic_self(0x258 + (U)(r.range(0, 3) ? r.range(0, 9) : 9) * 4) : r.range(0, 1) ? r.next() : 0; }
static void whin_slider(Rng &r) { brief_fresh(r); U *const a = arena<U>(0x60); a[0] = ic_p(BRIGHT_OUT + 0x10), *arena<U>(BRIGHT_OUT + 0x10) = wordy_any(), a[1] = r.next(), a[2] = ic_p(AU_A), a[3] = r.next(), a[4] = r.next(); }
static void whin_run(Rng &r) {
    brief_fresh(r);
    U *const a = arena<U>(0x60);
    for (U k = 0; k < 12; k++) a[k] = r.next();
    a[1] = a[0] + (U)(r.range(0, 1) ? r.range(-9, 0xe4) : r.range(0xe2, 0xe7)), *arena<float>(0x68) = r.real(-99, 99), a[6] = ic_p(AU_B), ic_self(0xc8) = ic_p(AU_A), ic_self(0xcc) = (U)r.range(0, 4), ic_self(0xd0) = ic_self(0xcc) + (U)r.range(0, 1);
}
static void whin_herds(Rng &r) {
    brief_fresh(r), rpv_global(0x130bbec) = 0, rpv_global(0x13d064c) = ic_p(AU_A), rpv_global(0x13d0650) = r.next(), rpv_global(0x13d065c) = r.range(0, 5) ? r.next() : rpv_global(0x13d0650), rpv_global(0x13d0664) = (U)r.range(0, 2), rpv_global(0x13d0668) = (U)r.range(0, 5);
    *arena<U>(AU_D + 0x64) = (U)r.range(1, 3), *arena<U>(AU_D + 0x68) = (U)r.range(1, 3), *arena<U>(AU_D + 0x6c) = ic_p(0x10900), *arena<U>(AU_D + 0x78) = r.range(0, 9) ? 3 : 0;
    const bool is_any = *arena<U>(AU_D + 0x78) != 0;
    for (U k = 0; k < 9; k++) *arena<U>(0x10900 + k * 0x18) = is_any ? (U)r.range(-1, 2) : ~0u;
    for (U k = 0; k < 5; k++) {
        const U its = 0xa000 + k * 0x200;
        *arena<U>(AU_A + k * 4) = r.range(0, 7) ? ic_p(its) : 0, *arena<U>(its + 0x1d8) = (U)r.range(0, 5), *arena<U>(its + 0x1d4) = ic_p(AU_C + k * 0x20), *arena<U>(its + 0x1d0) = r.range(0, 5) ? r.next() & 0xffff : r.next();
        swift_ref(r, AU_C + k * 0x20, 0x14, r.range(0, 7) ? brief_thing(k) : 0, 0, k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x64) = (U)(r.range(0, 4) ? r.range(0, 1) : r.range(-1, 3)), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x68) = (U)(r.range(0, 4) ? r.range(0, 1) : r.range(-1, 3));
    }
}
static U __thiscall whin_placed(U device, U which, const U *place) { h6_note<0x7002438>(device, which); if (which) dev_note(0x7002438, (U)(uintptr_t)place); else for (U k = 0; k < 16; k++) dev_note(0x7002438, place[k]); return dev_next(); }
static void whin_shadows(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = (U)r.range(-1, 4), rpv_global(0x12f018c) = ic_p(AU_C), *arena<U>(AU_C + 0x24) = ic_p(AU_D), apt_byte(r, AU_D + 2, 1), rpv_global(0x13d0db8) = ic_p(AU_C + 0x80), rpv_global(0x14002e8) = r.next(), rpv_global(0x1400304) = r.next(), rpv_global(0x14002fc) = r.next();
    rpq_table(AU_C + 0x80, swift_table(0), {AUV(0xa4, 7002439, AuAny, AuW, AuW, AuW), {0xb8, (void *)whin_placed}});
    for (U k = 0; k < 3; k++) *arena<U>(AU_B + k * 0x40 + 0x28) = (U)r.range(0, 1), *arena<U>(AU_B + k * 0x40 + 0x18) = (U)r.range(-1, 0), *arena<U>(AU_B + k * 0x40 + 0x1c) = (U)r.range(0, 1);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = ic_p(0x10900 + k * 0x40), *arena<U>(0x10920 + k * 0x40) = ic_p(AU_B + (U)r.range(0, 2) * 0x40), *arena<U>(0x1091c + k * 0x40) = (U)r.range(0, 2);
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
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)keen_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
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
        au_tests({
            {0x4abdf0, whin_blocks, answers_of, {alloc, AU(80b630, AuAt<AU_D>, AuW), AU(bb3e70, AuAt<AU_C>, AuW), {0x843900, (void *)rpg_place}, AU(80b940, AuAny, AuW, AuIn<6>, AuW, AuW, AuW, AuW, AuW), AU(80b670, AuAny, AuW, AuW), AU(846ff0, AuAny, AuW, AuIn<6>, AuW, AuW), AU(59a2d0, AuAny, AuW), AUF(8438e0, AuAny, AuW, AuW)}, {0x130bbec}, 3000},
            {0x7485b0, whin_family, nothing, wordy_texts({AU(6a0b20, AuAny, AuW, AuW), AU(6a0560, AuAny, AuW), AU(6a0040, AuAny, AuW, AuW), AU(660d50, AuAny, AuW, AuW), AU(7461b0, AuAny, AuW), called, looked_at, tip, ref_gone, pictured, icon}), {0x13064bc}, 3000},
            {0xa91a90, whin_pool, nothing, {all_there, known, ends, unlistened, part_gone, AU(abff60, AuAny, AuW, AuW, AuW, AuW, AuW), AU(ac0a50, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(aa15a0, AuAny, AuW), {0x8dd190, (void *)&rpv_new<0x8dd190, 0x1313c60, 0x88, U, U, U>}, AU(8dd710, AuAny, AuW), AU(bd36c0, AuAny, AuW), AU(5f7b70, AuAny, AuW)}, {0x1313c60, 0x1313c64, 0x13cdfe4}, 2000},
            {0xb9ca60, whin_fences, answers, {}, {0x13d05fc}, 5000},
            {0xa4aec0, [](Rng &r) { brief_fresh(r), rpv_global(0x12f9570) = r.next(); for (U k = 0; k < 3; k++) arena<U>(0x60)[k] = r.next(); }, answers_three, {all_there, child, tipped, AU(6af7e0, AuAny, AuW, AuW, AuW), AU(4535c0, AuAny, AuW), AU(69a280, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(6ab2a0, AuFirst, AuW, AuW, AuW, AuW)}, {0x12f9570}, 500},
            {0x4f1a70, whin_heights, nothing, wordy_texts({tip, pictured, icon, ends}), {0x1301a58, 0x1303a2c, 0x1106cf8}, 2000},
            {0x6d1260, whin_amount, writes, wordy_texts(with(joins, {prints, {0x49d480, (void *)whin_tidied}, {0x430be0, (void *)&rh_writes<0x430be0>}, {0x49dd30, (void *)&rh_writes<0x49dd30>}, {0x442fd0, (void *)&whin_number<0x442fd0>}})), {}, 5000},
            {0x686c70, whin_missing, given, wordy_texts(with(joins, {alloc, called, ref_gone, packs, room, AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)rpg_asked}})), {0x130ac24, 0x130ac28}, 3000},
            {0xc3d1d0, whin_kinds, nothing, wordy_texts({room, bytes_room, {0xc3c100, (void *)&whin_number<0xc3c100>}, {0xc34850, (void *)whin_error}}), {0x10f3058}, 3000},
            {0x74e110, whin_avatar, nothing, wordy_texts({arrays, part_gone, unlistened, AU(746390, AuAny, AuW, AuW), AU(7469d0, AuAny, AuW), AU(74e290, AuAny, AuW), AU(6ac050, AuAny, AuW)}), {}, 1000},
            {0x8ee760, whin_shade, nothing, wordy_texts({{0xbcdfc0, (void *)steady_alloc}, AUC(85bc70, AuAny), AU(85b250, AuAny, AuW), {0xbdf160, (void *)whin_picture_found}, AU(bfcf40, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(bfc470, AuAt<AU_D>, AuW), AUC(8ea330, AuAny), AU(8e84d0, AuAny, AuW, AuW, AuW), AU(8e88e0, AuAny, AuW), AU(8ed250, AuAny, AuW)}), {0x10ed76c, 0x10ed780, 0x13d0e04, 0x13d0db8}, 5000},
            {0x7adde0, whin_thinks, thinks, {all_there, known, {0x7a70a0, (void *)&rpv_new<0x7a70a0, 0x1306c68, 0x58, U, U, U>}, {0x61e450, (void *)&rpv_new<0x61e450, 0x12f5798, 0x58, U, U, U>}, {0x7a66b0, (void *)whin_park}, {0x7adc90, (void *)whin_thought}, AU(61ffe0, AuAny, AuW, AuW)}, {0x1306c68, 0x12f5798}, 5000},
            {0x7e4940, whin_claw, answers, wordy_texts(with(libraries, {all_there, {0x44e2a0, (void *)&reed_in_library<0x44e2a0>}, AU(49e530, AuFirst, AuW, AuW), AU(86d3a0, AuAt<AU_A>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(8619e0, AuAny, AuW, AuW, AuW), AU(869890, AuAny, AuW, AuW, AuW), AU(860530, AuAny, AuW, AuW), AU(49ed70, AuAny, AuW, AuIn<3>, AuW)})), {0x10f05e4}, 1000},
            {0xb4fa70, whin_members, given, wordy_texts({let_go, AU(665e90, AuAny, AuW), {0x666ae0, (void *)whin_shown}, {0x666870, (void *)whin_plain}}), {0x130654c, 0x12fd810}, 3000},
            {0x4d28a0, whin_face, nothing, {}, {0x1309020}, 1000},
            {0x4c1f70, whin_group, writes_of, wordy_texts(with(joins, {AU(4c0850, AuAt<AU_A>, AuW)})), {0x1304b90}, 1000},
            {0xc01120, whin_message, message, {AU(c00680, AuAny, AuW, AuW, AuW, AuW, AuW), AU(c00970, AuAny, AuW, AuW)}, {0x13d0d84, 0x10f2ec3}, 10000},
            {0x5e6a40, whin_pieces, says_two, {AU(5dba20, AuAt<AU_C>, AuW, AuW, AuW, AuW), AUC(40e0b0, AuAt<AU_D>), AU(59acc0, AuAt<AU_T>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_D>, AuW), {0x843d60, (void *)rpp_way_of}, AU(5e63f0, AuAny, AuW, AuW)}, {0x12f54e0, 0x12f5608}, 5000},
            {0xca49f0, whin_code, given, {AU(ca4970, AuAny, AuW, AuW)}, {}, 20000},
            {0x7be430, whin_sounds, given, wordy_texts({{0xbced70, (void *)whin_where}, part, narrow, room, ref_gone, {0x7be680, (void *)whin_sound}, {0x7be2f0, (void *)&rpp_made<0x7be2f0, 0x13070cc>}, {0x7be220, (void *)whin_put_on}}), {0x13070cc}, 2000},
            {0x5551c0, whin_tools, nothing, {packs, child, hides, AU(679450, AuAny, AuW), AUC(440fd0, AuAt<AU_B>)}, {0x130ac24, 0x130ac28, 0x12f83f0, 0x12f5318}, 3000},
            {0x65f830, whin_page, given, {alloc, child, tipped, AU(70c330, AuAny, AuW, AuW, AuW), AU(6149d0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(9ddc20, AuAny, AuW, AuW, AuW), AU(a5e480, AuAny, AuW, AuW, AuW), AU(a5e8a0, AuAny, AuW, AuW, AuW), AU(78a960, AuAny, AuW, AuW, AuW), AU(70a6f0, AuAny, AuW, AuW, AuW), AU(9dfba0, AuAny, AuW, AuW, AuW), AU(45d090, AuAny, AuW, AuW, AuW, AuW), AU(aff060, AuAny, AuW, AuW, AuW), AU(6a1e20, AuAny, AuW)}, {0x10eecb0}, 5000},
            {0xc67cf0, whin_field, given, wordy_texts({empty, AU(be7450, AuAny, AuIn<4>, AuW), {0xc66d30, (void *)whin_look}, {0xc60f10, (void *)whin_within}, AU(c62610, AuAny, AuIn<4>, AuW), AU(c63840, AuAny, AuW, AuIn<4>, AuIn<1>), {0xc66010, (void *)&re_struct_gone<0xc66010>}}), {0x13e6d00}, 3000},
            {0xb8f1a0, whin_animal, nothing, wordy_texts({gone, arrays, AU(b91280, AuAny, AuW, AuW), AU(cdede0, AuAny, AuW, AuW), AU(b898d0, AuAny, AuW), AU(b899f0, AuAny, AuW), AU(4ad740, AuAny, AuW), AU(b8df10, AuAny, AuW), AU(800940, AuAny, AuW)}), {0x13d01e8}, 2000},
            {0x70f870, whin_paths, given, {AU(717840, AuAny, AuW, AuW, AuW), pictured, AU(67b3c0, AuAny, AuW, AuW, AuW), ref_gone}, {0x1306224}, 3000},
            {0xc6b400, whin_slider, answers_five, wordy_texts({alloc, empty, {0xc65f20, (void *)&dawn_told<0xc65f20, U>}, {0xc66d30, (void *)&h9u_titled<0xc66d30, U, U>}, {0xc699c0, (void *)gorse_framed}}), {}, 2000},
            {0x875630, whin_run, says_twelve, wordy_texts({{0x402b90, (void *)gorse_array}}), {}, 3000},
            {0xbaf5f0, whin_herds, by_itself, wordy_texts({AUC(491140, AuAt<AU_D>)}), {0x130bbec, 0x13d064c, 0x13d0650, 0x13d065c, 0x13d0664, 0x13d0668}, 5000},
            {0x978000, whin_shadows, given_two, {AU(977f00, AuAny, AuW, AuIn<3>, AuIn<3>), AU(96a630, AuAny, AuW), AU(96a940, AuAny, AuW), AU(cd75c0, AuAny, AuW)}, {0x12f018c, 0x13d0db8, 0x14002e8, 0x1400304, 0x14002fc}, 3000},
        });
    }
#endif
