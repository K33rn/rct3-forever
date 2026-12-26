// And sixty more functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzz.cpp).
#if EQUIV_PART == 1
enum : U { BRIGHT_OUT = 0x70, BRIGHT_MORE = 0x100, BRIGHT_KEPT = 0x80, BRIGHT_WHOSE = BRIEF_REFS + 0x1c * 0x40 };
static const char *const BRIGHT_PATHS[] = {"a\\b\\..\\c.txt", "\\x", "ab\\", "plain", "", "\\..\\up", "long\\way\\to\\..\\..\\it", "a\\..", "x\\y\\z.tga"};
static U bright_path() { return wordy_text(re_one_of(BRIGHT_PATHS), true); }
struct BrightFew { typedef U T; static U out(U) { return dev_next() % 4 - 1; } };   // -1 to 2
static U bright_at(const void *at) { return (U)(uintptr_t)at - ic_p(0); }
template <U AT, class... A> static U __stdcall bright_called(A... a) { return (dev_note(AT, (U)a), ...), dev_next(); }
template <U SIZE> static void *__cdecl bright_alloc(U size) { return size == SIZE && dev_next() % 4 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (none only of that size)
// references by name, given back, made
template <U AT> static U *__thiscall bright_ref(U *ref, const char *name, U from, U one) { return ra_letters(AT, name), au_note<AT>(from), dev_note(AT, one), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
template <U AT> static U *__thiscall bright_given(U *ref, U what) { return dev_note(AT, what), feels_joined(ref, nt_handle(what)), ref[5] = dev_next(), ref[6] = 1, ref; }
static U *__thiscall bright_whose(U self, U *ref) { return h6_note<0x98a5f0>(self), feels_joined(ref, ic_p(BRIGHT_WHOSE + dev_next() % 3 * 0x40)); }
static void bright_whose_all(Rng &r, U n) {   // of nothing, of something, of something that is not that
    for (U k = 0; k < 3; k++) {
        const U block = BRIGHT_WHOSE + k * 0x40;
        rsr_ref(r, 0xa0, k ? brief_thing(4 + k) : 0, n, block), *arena<U>(block + 0x20) = ic_p(0x1c100 + k * 0x10);
        if (k == 2) *arena<U>(block + 0x30 + n * 4) = 0;
    }
}
template <U AT, class... A> static U __thiscall bright_bytes(U self, U **text, A... a) { return h6_note<AT>(self, a...), re_note_bytes(AT, *text), dev_next(); }
template <U AT> static U **__thiscall bright_said_by(U *, U **to) { return dev_note(AT, 1), *to = (U *)(uintptr_t)wordy_any(), to; }
static U **__thiscall bright_part(U **text, U **to, U from, U count) { return re_note_bytes(0xbd0e90, *text), dev_note(0xbd0e90, from), dev_note(0xbd0e90, count), *to = (U *)(uintptr_t)bright_path(), to; }
static U **__thiscall bright_whole(U **start, U **to, U **rest) { return re_note_bytes(0x7fbff0, *start), re_note_bytes(0x7fbff1, *rest), *to = (U *)(uintptr_t)bright_path(), to; }
static U **__fastcall bright_tidy(U **to, U **from) { return re_note_bytes(0xcaddf0, *from), *to = (U *)(uintptr_t)bright_path(), to; }
static int32_t __thiscall bright_up(U **text, const char *what, U from) {
    ra_letters(0xbcf460, what), dev_note(0xbcf460, from);
    const char *const all = (const char *)(uintptr_t)(*text)[3];
    for (U i = from; i + 2 < (*text)[1]; i++) if (all[i] == what[0] && all[i + 1] == what[1] && all[i + 2] == what[2]) return (int32_t)i;
    return -1;
}
template <U AT> static U __thiscall bright_two(U self, U **one, U **two) { return h6_note<AT>(self), re_note_bytes(AT, *one), re_note_bytes(AT, *two), dev_next(); }
static U __fastcall bright_begins(U **one, U **two) { return re_note_bytes(0xc167c0, *one), re_note_bytes(0xc167c1, *two), dev_next() % 2; }
static void __thiscall bright_along(float *to, const float *one, const float *two) {   // (what was there before is not looked at)
    for (int i = 0; i < 3; i++) dev_note(0xbedac0, h6_v(one[i])), dev_note(0xbedac1, h6_v(two[i]));
    for (int i = 0; i < 11; i++) if (i % 4 < 3) to[i] = rpx_float();
}
static void __thiscall bright_turned(U *ways, U much) { dev_note(0xbeddc0, much), dev_note(0xbeddc0, ways[12]); for (int i = 0; i < 11; i++) if (i % 4 < 3) ((float *)ways)[i] = rpx_float(); ways[12] = 97 + dev_next() % 5; }

static U __thiscall bright_does(U self, U how, MildRef one, MildRef two) {
    h6_note<0x7002240>(self, how);
    for (MildRef *its : {&one, &two}) {
        dev_note(0x7002240, its->words[0]), dev_note(0x7002240, h6_at((void *)(uintptr_t)its->words[1])), dev_note(0x7002240, its->words[4] == (U)(uintptr_t)its);
        ((U *)(uintptr_t)its->words[3])[0] = its->words[2], ((U *)(uintptr_t)its->words[2])[1] = its->words[3];
    }
    return dev_next();
}
static void bright_person(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x130694c, 1, 0x330, 0), rpq_table(IC_SELF, swift_table(0), {{0xe0, (void *)bright_does}}); }
static U __fastcall bright_kind(U animal) { return dev_note(0xb449d0, animal), ic_p(AU_B + dev_next() % 2 * 0x80); }
static void bright_animals(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x13ce968, 1, 0xb4, 0, true), ic_self(0x3c) = ic_p(AU_A), ic_self(0x48) = (U)r.range(-1, 6), rpq_table(IC_SELF, swift_table(0), {AUV(0x14, 7002241, AuAny, AuW)});
    const U is = (U)r.range(0, 5);
    for (U k = 0; k < 6; k++) apt_byte(r, AU_A + k * 12, 3), *arena<U>(AU_A + k * 12 + 4) = k == is ? brief_thing(0) : r.range(0, 5) ? brief_thing((U)r.range(1, 5)) : 0;
}
static void bright_trains(Rng &r) {
    brief_fresh(r), rpv_global(0x12f537c) = 1, ic_self(0x6b0) = (U)r.range(-1, 4), ic_self(0x3d4) = (U)r.range(0, 4), ic_self(0x3d0) = ic_p(AU_B), ic_self(0x6ac) = ic_p(AU_A), due_list(r, AU_A, 1, 4, 0);
    const U from = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 0x28) = (k + from) % 4;
}
static void bright_maker(Rng &r, U global) {   // (the one given, or the class's own)
    brief_fresh(r), rpv_global(0x10ec9e4) = r.next(), rpv_global(global) = ic_p(AU_B), *arena<U>(0x60) = r.range(0, 1) ? ic_p(AU_A) : 0, apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_B + 4, 1);
}
static void bright_lights(Rng &r) { bright_maker(r, 0x1341db0), rpv_global(0x1341da8) = r.next(); }
static U __thiscall bright_opens(U self, U **path, U how) { return h6_note<0x7002242>(self, how), re_note_bytes(0x7002242, *path), dev_next() % 3 ? 0 : dev_next(); }
static void bright_disks(Rng &r) {
    brief_fresh(r), rpv_global(0x13e33a8) = (U)r.range(0, 2), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = r.next(), *arena<U>(BRIGHT_OUT) = bright_path(), *arena<U>(AU_C + 8) = ic_p(AU_D), *arena<U>(AU_A + 0x14) = bright_path();
    for (U at : {(U)IC_SELF, (U)AU_A}) *arena<U>(at + 0x18) = ic_p(AU_B), rpq_table(at, swift_table(0), {{4, (void *)bright_opens}});
    rpq_table(AU_B, swift_table(1), {AUV(4, 7002243, AuAny, AuW), AUV(8, 7002244, AuAny, AuW)});
}
static void bright_firework(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x13ce600) = 0, rpv_global(0x12f4b54) = 1, bright_whose_all(r, 1), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = (U)r.range(0, 3), *arena<U>(AU_A + 0x54) = ic_p(AU_B), due_list(r, AU_B, 0, 4, 0); }
static void bright_proxy(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = bright_path(), ic_self(0x28) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {AUV(4, 7002243, AuAny, AuW), AUV(8, 7002244, AuAny, AuW)}); }
static U bright_letters(Rng &r) { return r.range(0, 3) ? re_text(re_one_of(RE_WORDS), true)[3] : 0; }
static void bright_named(Rng &r) { brief_fresh(r), ic_self(0x104) = r.range(0, 7) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x18) = ic_p(AU_B), *arena<U>(AU_B + 8) = ic_p(AU_C), *arena<U>(AU_C) = bright_letters(r), ic_self(0x150) = ic_p(AU_D), *arena<U>(AU_D + 0x114) = wordy_any(); }
static void bright_animal_ends(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13ce864, 1, 0x12c, 0), rpv_global(0x13cead8) = r.next(), rpv_global(0x13ceaa4) = r.range(0, 2) ? ic_p(AU_A) : 0, ic_self(0x2c) = r.next() | (U)(r.range(0, 2) != 0), ic_self(0xbc) *= (U)r.range(0, 1), ic_self(0x138) = (U)r.range(0, 2), ic_self(0x140) = (U)r.range(-2, 2), ic_self(0x13c) = (U)r.range(-1, 1);
    apt_byte(r, BRIEF_THINGS + 0x41, 1), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)});
}
static void bright_scenery(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130b5c8) = 0, rpv_global(0x130bbec) = 1, rpv_global(0x12f4c64) = 2, *arena<U>(0x60) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) {
        rsr_ref(r, 0xa0, brief_thing(k), 0, BRIEF_REFS + k * 0x40), ic_self(0x28 + k * 4) = r.range(0, 5) ? ic_p(BRIEF_REFS + k * 0x40 + 0x10) : 0, quick_link(0x128 + k * 0x14, k), calm_from(IC_SELF + 0x12c + k * 0x14, k % 3);
        rsr_ref(r, BRIEF_THINGS + k * 0x200 + 0xbc, brief_often(r) ? brief_thing(4 + k % 2) : 0, 1, BRIEF_REFS + (8 + k) * 0x40);
    }
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = ic_p(BRIEF_REFS + k * 0x40 + 0x10);
    rsr_ref(r, 0xa0, brief_thing(7), 2, BRIEF_REFS + 0x10 * 0x40), rpq_table(BRIEF_THINGS + 0xe00, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)});
    if (r.range(0, 5) == 0) *arena<U>(BRIEF_REFS + 0x10 * 0x40 + 0x38) = 0;
}
static void __stdcall bright_refs_made(U *all, U size, U many, U begun, U ended) {
    h6_note<0xddcf99>(0, size, many, begun, ended);
    for (U k = 0; k < many; k++) all[k * 5 + 2] = all[k * 5 + 3] = (U)(uintptr_t)&all[k * 5 + 2], all[k * 5 + 1] = dev_next(), rpq_table(bright_at(all + k * 5), WORDY_TABLES + 0x40, {AUV(0, 7001050, AuAny, AuW)});
}
static void bright_displays(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1310f90) = 1, *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A + 0x6c) = (U)r.range(0, 4), *arena<U>(AU_A + 0x68) = ic_p(AU_B), *arena<U>(AU_C + 0x2c) = r.next();
    for (U k = 0; k < 4; k++) rsr_ref(r, AU_B + k * 0x38 + 4, brief_often(r) ? brief_thing(k) : 0, 1, BRIEF_REFS + k * 0x40);
}
static U __thiscall bright_flown(U self, U time, float *where, float *ahead) { h6_note<0x9f5db0>(self, time); for (int i = 0; i < 3; i++) where[i] = rpx_float(), ahead[i] = rpx_float(); return AuYes::out(0); }
static void bright_flies(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), *arena<float>(BRIGHT_OUT) = r.real(0, 1), *arena<float>(IC_SELF + 0x8c) = r.real(0, 90), *arena<float>(IC_SELF + 0x1c) = r.real(-90, 90), ic_self(0x14) = ic_p(AU_A), *arena<float>(AU_A) = r.real(-9, 9), ic_self(8) *= (U)(r.range(0, 5) != 0);
    rpv_global(0x1341cfc) = ic_p(AU_B), rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(AU_C) : 0, rpv_global(0x10ec70c) = r.next(), apt_byte(r, IC_SELF + 0x9c + 0x1a7, 1), ic_self(0x9c + 0x1a4) &= r.range(0, 1) ? 0xff000000 : ~0u;
}
static void bright_camera(Rng &r) {
    brief_fresh(r), ic_self(8) = r.range(0, 2) ? ic_p(IC_SELF + 0x10) : r.range(0, 1) ? ic_p(AU_A) : 0, rpv_global(0x12f4e4c) = ic_p(AU_D), rpq_table(AU_D, swift_table(0), {AUV(0x10, 7002246, AuNo, AuW, AuW)}), rpq_table(AU_C, swift_table(1), {AUV(0x18, 7002247, AuAny, AuW, AuW, AuW)}), *arena<U>(0x60) = ic_p(BRIGHT_OUT);
    ic_self(0x374) = (U)r.range(0, 2);
    for (U k = 0; k < 3; k++) ic_self(0x378 + k * 4) = ic_p(AU_C);
    ic_self(0x374) = (U)r.range(0, 2), ic_self(0x364) &= r.range(0, 1) ? 0xffff0000 : ~0u;
}
static U __thiscall bright_doing(U *self, U a, U b, U c) {
    h6_note<0xb30f30>((U)(uintptr_t)self, a, b, c);
    for (U k = 0; k < 0x4c; k++) self[k] = 0;
    self[0x46] = self[0x47] = (U)(uintptr_t)&self[0x46];   // (in a list of its own)
    return rpq_table(bright_at(self + 0x44), WORDY_TABLES + 0x40, {AUV(0, 7001050, AuAny, AuW)}), (U)(uintptr_t)self;
}
static void bright_again(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, AU_A, 0x13d01dc, 1, 0x94, 0); }
static void bright_breaks(Rng &r) { brief_fresh(r), *arena<U>(AU_A + 0x9c) = ic_p(AU_B), *arena<U>(AU_B + 0x50) = (U)r.range(-1, 3), *arena<U>(AU_B + 0x78) = due_words(r), au_floats(r, AU_A + 0x120, AU_A + 0x12c, 900), rpv_global(0x12f523c) = r.range(0, 1) ? ic_p(AU_C) : 0; }
static void bright_on_track(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5608, 1, 0x114, 0); }
static void __thiscall bright_square(U land, U x, U z, uint8_t *to_x, uint8_t *to_z) { h6_note<0x8bcc90>(land, x, z), *to_x = (uint8_t)(dev_next() % 4), *to_z = (uint8_t)(dev_next() % 4); }
static void bright_looked_after(Rng &r) {
    const U first = (U)r.range(0, 2);
    brief_fresh(r), rpv_global(0x1306bd8) = r.next(), rpv_global(0x1306bcc) = r.range(0, 9) ? r.next() : rpv_global(0x1306bd8), rpv_global(0x1306be0) = first, rpv_global(0x1306be4) = first + (U)r.range(1, 3), rpv_global(0x1306bb4) = (U)r.range(-1, 4), rpv_global(0x1306bc8) = ic_p(AU_A), rpv_global(0x13063bc) = 0;
    for (U k = 0; k < 6; k++) {
        const U at = BRIEF_THINGS + k * 0x200;
        *arena<U>(AU_A + k * 4) = r.range(0, 9) ? brief_thing(k) : 0, swift_ref(r, at, 0xe8, brief_often(r) ? brief_thing(7) : 0, 0, k), rpq_table(at, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)}), *arena<U>(at + 0xb4) |= r.range(0, 2) ? 0x40 : 0;
    }
    *arena<U>(AU_C + 0x64) = (U)r.range(2, 4), *arena<U>(AU_C + 0x68) = (U)r.range(2, 4), *arena<U>(AU_C + 0x6c) = ic_p(AU_D), rpv_global(0x12f468c) = r.range(0, 1) ? ic_p(BRIGHT_MORE) : 0, *arena<U>(BRIGHT_MORE + 8) = 4, *arena<U>(BRIGHT_MORE + 0x10) = ic_p(BRIGHT_MORE + 0x40);
    for (U k = 0; k < 16; k++) *arena<U>(AU_D + k * 0x18) = r.range(0, 4) ? r.next() : ~0u, *arena<uint16_t>(BRIGHT_MORE + 0x40 + k * 2) = (uint16_t)r.next();
}
static U __fastcall bright_found(U *ref, U **name, U one, U two) { return nb_note(0x5a6db0, *name), dev_note(0x5a6db0, one), dev_note(0x5a6db0, two), ref[0] = dev_next(), dev_next(); }
static void bright_pictures(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = (U)r.range(-1, 5), *arena<U>(AU_A + 8) = (U)r.range(0, 4), *arena<U>(AU_A + 0xc) = ic_p(AU_B);
    for (U k = 0; k < 5; k++) *arena<U>(AU_B + k * 4) = bright_letters(r);
}
static void __thiscall bright_looked(U space, U *it) {
    h6_note<0x7b5010>(space);
    for (U k : {0, 1, 2, 3, 4, 5, 6, 8, 10, 11}) dev_note(0x7b5010, it[k]);
    it[11] = dev_next() % 4;
    for (U k = 0; k < 3; k++) ((U *)(uintptr_t)it[9])[k] = dev_next() % 6 ? ic_p(AU_C + k * 0x20) : 0;
}
static void __thiscall bright_look_ended(const U *it) { dev_note(0x8b5810, it[0]), dev_note(0x8b5810, it[11]); }
static void bright_looks(Rng &r) { brief_fresh(r), nt_handles(), au_floats(r, AU_A + 0x120, AU_A + 0x12c, 900), rpv_global(0x1306cd0) = r.range(0, 1) ? ic_p(AU_B) : 0, apt_byte(r, 0x60, 1); }
static void bright_born(Rng &r) {
    brief_fresh(r), nt_handles(), ic_self(0x60) = ic_p(AU_A), ic_self(0x68) = ic_p(AU_B), ic_self(0x40) = ic_p(AU_C), rpq_table(AU_D + 8, swift_table(0), {{8, (void *)apt_matrix}}), arena<U>(0x60)[0] = ic_p(AU_D), arena<U>(0x60)[1] = ic_p(BRIEF_THINGS), arena<U>(0x60)[2] = (U)r.range(0, 3), arena<U>(0x60)[3] = (U)r.range(-1, 2);
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 4) = r.range(0, 1) ? (U)r.range(0, 9) : ~0u;
}
static void bright_still(Rng &r) {
    brief_fresh(r), rpv_global(0x12f515c) = 1, ic_self(0x310) = ic_p(AU_A), ic_self(0x314) = (U)r.range(-1, 4), ic_self(0x414) = ic_p(AU_B), apt_set(AU_B + 9, (uint8_t)r.range(0, 4));
    for (U k = 0; k < 4; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, brief_thing(k), 1, k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0x38, 7002248, AuAny, AuW)});
}
static U **__fastcall bright_fact(U **to, U of, U about, U how) { return h6_note<0x7002249>(of, about, how), *to = (U *)(uintptr_t)(dev_next() % 4 ? wordy_any() : wordy_text("")), to; }
static void bright_facts(Rng &r) {
    brief_fresh(r);
    const U many = (U)r.range(0, 4);
    for (U k = 0; k < 5; k++) *arena<U>(AU_A + k * 0x18 + 8) = k < many ? r.next() | 1 : 0, *arena<U>(AU_A + k * 0x18 + 0x14) = r.range(0, 4) ? (U)(uintptr_t)(void *)bright_fact : 0;
}
static void bright_gone_from(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13d01dc) = 1, rsr_ref(r, IC_SELF + 0x1c0, brief_often(r) ? brief_thing(0) : 0, 1, BRIEF_REFS), quick_link(0x1bc, 0), *arena<U>(0x60) = r.range(0, 5) ? brief_thing(1) : brief_thing(0), ic_self(0x510) = ic_p(AU_A), ic_self(0x51c) = (U)r.range(1, 2);
    ic_self(0x190) = (U)(r.range(0, 5) ? r.range(0xd, 0xe) : r.range(0xc, 0xf)), ic_self(0x194) = (U)(ic_self(0x190) == 0xe ? r.range(5, 8) : r.range(-1, 2));
    for (U k = 0; k < 3; k++) quick_link(AU_A - IC_SELF + k * 0x1c, 1 + k), calm_from(AU_A + k * 0x1c + 4, k);
}
static void bright_ring(Rng &r) {
    const U many = (U)r.range(1, 5);
    brief_fresh(r), nt_handles(), rpv_global(0x12f57bc) = 0, ic_self(0x40) = ic_p(AU_A), ic_self(0x44) = many, ic_self(0x48) = (U)r.range(0, (int)many - 1);
    for (U k = 0; k < 5; k++) {
        const U block = BRIEF_REFS + k * 0x40;
        rsr_ref(r, AU_A + k * 0x14 + 4, r.range(0, 7) ? brief_thing(k) : 0, 0, block), rpq_table(block + 0x10, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW), {4, (void *)rsr_class}});
        if (r.range(0, 3) == 0) *arena<U>(block + 0x30) = 0;
    }
    for (U k = 0; k < 5; k++) quick_link(AU_A - IC_SELF + k * 0x14, k);
}
static U __thiscall bright_riders(U self, U **all) {
    h6_note<0x51bbb0>(self);
    const U first = dev_next() % 2;
    for (U k = 0; k < 4; k++) (*all)[k] = k || first ? brief_thing(k) : 0;
    if (dev_next() % 3 == 0) ic_self(0x7d4) = 0;
    return dev_next() % 5;
}
static void bright_speaks(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f537c, 1, 0x17c, 0), ic_self(0x7d4) *= (U)(r.range(0, 9) != 0), *arena<U>(AU_A + 0x3d0) = ic_p(AU_D), ic_self(0x7b4) = (U)r.range(4, 6), ic_self(0x38c) = (U)r.range(0, 5), ic_self(0x398) = (U)r.range(-1, 2), ic_self(0x42c) = r.range(0, 7) ? r.next() : 0, rpv_global(0x10ee438) = (U)(r.range(0, 2) ? -1 : r.range(0, 1)), ic_self(0x414) = ic_p(AU_C), ic_self(0x7d0) *= (U)(r.range(0, 2) == 0);
    for (U k = 0; k < 4; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0xbc) = (U)r.range(0, 3), *arena<U>(AU_D + k * 0x28 + 8) *= (U)r.range(0, 1), *arena<U>(AU_C + 0x88 + k * 4) = (U)r.range(-1, 2);
}
static void bright_straightened(Rng &r) { brief_fresh(r), *arena<U>(BRIGHT_OUT + 4) = bright_path(); }
static void bright_held(Rng &r) { brief_fresh(r), ic_self(0x54) = r.range(0, 5) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x14) = bright_letters(r), ic_self(0x68) = (U)(r.range(0, 3) == 0), ic_self(0x6c) = (U)r.range(-1, 1), ic_self(0x44) = wordy_any(); }
static void bright_set_off(Rng &r) {
    brief_fresh(r), due_of(r, AU_A, 0x12f5608, 1, 0x188, 0), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = r.next(), *arena<float>(0x68) = r.range(0, 1) ? r.real(-1, 1) : r.real(0, 30), *arena<float>(AU_A + 0x1c0) = r.real(-9, 9), *arena<float>(AU_B + 0x190) = r.real(-9, 9);
    if (r.range(0, 1)) swift_ref(r, AU_A, 0x188, 0, 1, 0);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002250, AuAny, AuW, AuW), AUV(0x44, 7002251, AuAny, AuW, AuW)});
}
static U __thiscall bright_food(U all, U from, U group, U *food, U *place, U is_hungry) { return h6_note<0x76ffe0>(all, from, group, is_hungry & 0xff), *food = ic_p(AU_C), *place = dev_next(), AuYes::out(0); }
static void bright_eats(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130654c) = 0, due_of(r, IC_SELF, 0x12f4c64, 1, 0x1b8, 6), ic_self(0x7c) = (U)(r.range(0, 7) ? 0x10 : r.range(0xf, 0x11)), ic_self(0x48) = (U)r.range(0, 4), ic_self(0x60) = ic_p(AU_B), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.next();
    if (r.range(0, 1)) swift_ref(r, IC_SELF, 0x1b8, 0, 1, 6);
    for (U k = 0; k < 4; k++) rsr_ref(r, AU_B + k * 0x14 + 4, brief_thing(k), 0, BRIEF_REFS + k * 0x40), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x190) = r.range(0, 19) ? 0x10 : 0xf, *arena<U>(BRIEF_THINGS + k * 0x200 + 0x194) = (U)(r.range(0, 19) ? 2 : r.range(0, 3));
    ic_self(0x50) = ic_p(BRIEF_REFS + 0x40), ic_self(0x148) = ic_p(BRIGHT_MORE), *arena<U>(BRIGHT_MORE + 0xc) = r.range(0, 1) ? ic_p(AU_D) : 0, rpq_table(AU_D, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)});
    *arena<U>(AU_C + 0xa8) = ic_p(0x90), apt_set(0x90, (uint8_t)(r.range(0, 5) ? r.next() : 0x12)), rpq_table(AU_C, swift_table(1), {AUV(0x38, 7002252, AuNo, AuW)});
    quick_link(0x84, 0), quick_link(0x98, 1), calm_from(IC_SELF + 0x88, 0), calm_from(IC_SELF + 0x9c, 1);
}
static void bright_show(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13ce5ec) = 1, rpv_global(0x12f4c64) = 2, swift_ref(r, IC_SELF, 0xac, brief_often(r) ? brief_thing(0) : 0, 1, 0), steady_family(BRIEF_THINGS, 1, r.range(0, 7) != 0), bright_whose_all(r, 2);
}
static void bright_follows(Rng &r) { brief_fresh(r), nt_handles(), quick_link(0x130, 0), calm_from(IC_SELF + 0x134, 0), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.range(0, 2) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(0), {AUV(0x18, 7002253, AuAny, AuW)}); }
static void bright_goes_to(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f4c64, 1, 0x1b8, 0), steady_family(BRIEF_THINGS, 1, r.range(0, 7) != 0), rpv_global(0x12f95fc) = re_text(re_one_of(RE_WORDS))[3]; if (r.range(0, 1)) swift_ref(r, IC_SELF, 0x1b8, 0, 1, 0); }
static void bright_profit(Rng &r) { brief_fresh(r), rpv_global(0x1305dd8) = (U)r.range(0, 1) * r.next(); }
static void bright_emptied(Rng &r) { brief_fresh(r), nt_handles(); }
static U __thiscall bright_looks_made(U *self, U a, U b, U c) { return h6_note<0x84cae0>((U)(uintptr_t)self, a, b, c), rpq_table(bright_at(self + 0x10), swift_table(1), {AUV(0x80, 7002254, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}), (U)(uintptr_t)self; }
static void bright_lamps(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5338) = 0, rpv_global(0x130b5c8) = 1, *arena<U>(0x60) = r.range(0, 9) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0xcc) = ic_p(AU_B), *arena<U>(AU_B + 0x48) = (U)(r.range(0, 7) ? r.range(0x18, 0x19) : r.range(0x17, 0x1a)), swift_ref(r, IC_SELF, 0x218, brief_thing(0), 0, 0), *arena<U>(BRIEF_THINGS + 0x44) = (U)r.range(-1, 3);
    for (U k = 0; k < 2; k++) *arena<U>(BRIGHT_KEPT + k * 4) = r.range(0, 5) ? brief_thing(1 + k) : 0, swift_ref(r, BRIEF_THINGS + (1 + k) * 0x200, 0xa8, brief_thing(3 + k), 1, 1 + k), rpq_table(BRIEF_THINGS + (1 + k) * 0x200, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)});
}
static void bright_sale(Rng &r) { brief_fresh(r), nt_handles(), *arena<U>(0x60) = r.next(); }
static void bright_shape(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A) = r.range(0, 7) ? ic_p(AU_B) : 0, *arena<U>(AU_A + 0x10) = (U)r.range(-1, 2), *arena<U>(AU_B + 0x18) = ic_p(AU_C), *arena<U>(AU_C) = ic_p(AU_D), *arena<U>(AU_D) = (U)(r.range(0, 4) ? 3 : r.range(0, 1) * 4), *arena<U>(AU_D + 4) = bright_letters(r), *arena<U>(AU_D + 0x3c) = (U)r.range(3, 6), *arena<U>(AU_D + 0x44) = ic_p(BRIEF_THINGS), *arena<U>(BRIEF_THINGS + 0xc) = ic_p(0x90), *arena<U>(0x90) *= (U)r.range(0, 1);
    au_floats(r, IC_SELF + 0x100, IC_SELF + 0x10c, 900), rpv_global(0x10ffa14) = r.next();
}
static void __fastcall bright_reader(U *it) { dev_note(0xcbe430, 1), it[5] = dev_next(); }
static U __thiscall bright_reads(U *it, U a, U b, U c, U d, U e) { for (U v : {it[5], a, b, c, d, e}) dev_note(0xcc0400, v); return it[5] = dev_next() % 2, dev_next(); }
static void __fastcall bright_reader_gone(U *it) { dev_note(0xcbe500, it[5]); }
static void bright_script(Rng &r) { brief_fresh(r), apt_args(r), *arena<U>(BRIGHT_OUT) = wordy_any(), *arena<U>(BRIGHT_OUT + 4) = wordy_any(), *arena<U>(BRIGHT_MORE) = r.next(); }
static U __thiscall bright_word(U **words, U **word) { return nb_note(0x834540, words[0]), nb_note(0x834541, *word), --(*word)[0], *word = (U *)(uintptr_t)(dev_next() % 3 ? wordy_text("capacity") : wordy_any()), dev_next() % 4 == 0; }
static U __thiscall bright_number(U **words, float *to) { return nb_note(0x8345a0, words[0]), h6_note<0x8345a0>((U)(uintptr_t)to), *to = rpx_float(), dev_next() % 4 ? dev_next() | 1 : 0; }
static void bright_capacity(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), au_floats(r, IC_SELF + 0x68, IC_SELF + 0x70, 99); }
static void bright_asked(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f0020) = 0, *arena<U>(0x60) = r.range(0, 9) ? ic_p(AU_A) : 0, steady_family(AU_A, 0, true), rpq_table(AU_A + 0x30, swift_table(0), {{0, (void *)&due_name<0x7002255>}}), quick_link(0x1c, 0), calm_from(IC_SELF + 0x20, 1), ic_self(0x58) *= (U)r.range(0, 1), ic_self(0xc8) = ic_p(AU_B), *arena<U>(AU_B + 0x3c) = ic_p(AU_C), ic_self(0xd4) = due_words(r), ic_self(0xf0) = due_words(r), au_floats(r, AU_C + 0x7c, AU_C + 0x8c, 900);
}
static void bright_ends(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.next(); }
static void bright_shapes(Rng &r) { bright_maker(r, 0x1310f10), rpv_global(0x13d0e04) = r.next(); }
static void bright_marks(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce47c) = 1, ic_self(0xe0) = ic_p(AU_A), *arena<U>(AU_A + 0x4c) = (U)r.range(0, 4), *arena<U>(AU_A + 0x40) = ic_p(AU_B), ic_self(0xe8) = r.range(0, 1) ? ic_p(AU_D) : 0, ic_self(0xe4) = ic_p(AU_C), rpq_table(AU_C, swift_table(0), {AUV(0xf4, 7002256, AuAny, AuW, AuW, AuW)});
    for (U k = 0; k < 4; k++) swift_ref(r, AU_B + k * 0x20, 0x18, brief_often(r) ? brief_thing(k) : 0, 1, k);
}
static void bright_album(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce570) = 1, ic_self(0x44) = (U)r.range(0, 4), ic_self(0x40) = ic_self(0x44) || r.range(0, 1) ? ic_p(AU_A + 4) : 0, *arena<U>(AU_A) = 4, ic_self(0x48) = r.range(0, 2) ? ic_p(AU_B + 4) : 0, *arena<U>(AU_B) = 3, due_list(r, AU_A + 4, 1, 4, 0);
}
static void bright_first(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f537c, 1, 0x250, 0), *arena<U>(0x60) = r.range(0, 2) ? brief_thing(0) : 0, ic_self(0x60) = (U)r.range(0x34, 0x36), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002257, AuAny, AuW, AuW)}); }
static void bright_fence(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x13d05fc, 1, 0xc4, 0), rpv_global(0x13d05e0) = r.range(0, 1) ? ic_p(AU_D) : 0, ic_self(0xac) = (U)r.range(-1, 3), ic_self(0x74) = ic_p(AU_A), ic_self(0x6c) = ic_p(BRIEF_THINGS + 0xa00), ic_self(0x64) = 4;
    if (r.range(0, 1)) swift_ref(r, IC_SELF, 0xc4, 0, 1, 0);
    U *const at = arena<U>(0x60);
    at[0] = (U)r.range(0, 2), at[1] = (U)r.range(0, 2), at[2] = (U)r.range((int)at[0] - 1, 3), at[3] = (U)r.range((int)at[1] - 1, 3);
    for (U k = 0; k < 16; k++) *arena<U>(BRIEF_THINGS + 0xa00 + k * 0x18) = (U)r.range(-1, 3);
}
static void bright_photo(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13ce570) = 1, ic_self(0) = ic_p(AU_A), ic_self(4) = (U)r.range(0, 4), ic_self(8) = ic_p(AU_B), arena<U>(0x60)[0] = r.range(0, 7) ? r.next() : 0, arena<U>(0x60)[1] = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), due_list(r, AU_A, 1, 4, 0);
    for (U k = 0; k < 5; k++) *arena<U>(AU_B + k * 4) = r.range(0, 4) ? wordy_any() : *arena<U>(BRIGHT_OUT);
}
static void bright_coloured(Rng &r) { brief_fresh(r), apt_byte(r, BRIGHT_MORE + (U)r.range(0, 5), 1), arena<U>(0x60)[0] = (U)r.range(0, 6), arena<U>(0x60)[1] = r.range(0, 1) ? ic_p(BRIGHT_MORE + 0x40) : 0, arena<U>(0x60)[2] = (U)r.range(0, 7); }
static void __fastcall bright_straight(float *to) { dev_note(0xbc51e0, 1); for (int i = 0; i < 16; i++) to[i] = rpx_float(); }
static void bright_joint(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5608) = 1, arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = brief_thing(0), apt_byte(r, 0x6c, 1), *arena<U>(BRIGHT_MORE) = (U)r.range(0, 1) * r.next();
    U k = 0;
    for (U kept : {0x188, 0x16c}) k++, swift_ref(r, BRIEF_THINGS, kept, brief_often(r) ? brief_thing(r.range(0, 3) ? k : 0) : 0, 1, k);
}
static void bright_closed(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1306154) = 1, rpv_global(0x130abd4) = 0, rsr_ref(r, IC_SELF + 0x74, r.range(0, 1) ? brief_thing(1) : 0, 0, BRIEF_REFS + 0x40), swift_ref(r, IC_SELF, 0x98, brief_often(r) ? brief_thing(0) : 0, 1, 0), quick_link(0x84, 0), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)});
}
static void bright_show_ends(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce600) = 1, rpv_global(0x12f4b1c) = ic_p(AU_B), apt_linked(IC_SELF + 0x1d0), ic_self(0x1c8) = (U)r.range(0, 4), ic_self(0x1c4) = ic_self(0x1c8) || r.range(0, 1) ? ic_p(AU_A + 4) : 0, *arena<U>(AU_A) = 4, due_list(r, AU_A + 4, 1, 4, 0);
    for (U k = 0; k < 4; k++) rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)});
}
static void bright_between(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13ce47c) = 1, rpv_global(0x1341344) = 0, ic_self(0x40) = ic_p(AU_C), ic_self(0x48) = (U)r.range(0, 4), ic_self(0x44) = (U)r.range(1, 5), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = ic_p(AU_A), arena<U>(0x60)[2] = (U)r.range(0, 2), arena<U>(0x60)[3] = ic_p(AU_A + 0x40), arena<U>(BRIGHT_MORE)[0] = (U)r.range(0, 2), *arena<float>(BRIGHT_MORE + 4) = r.real(0, 1);
    for (U k = 0; k < 2; k++) {
        const U at = BRIEF_THINGS + k * 0x200;
        swift_ref(r, AU_A + k * 0x40, 0x18, brief_often(r) ? brief_thing(k) : 0, 1, k), steady_family(at, 0, true), *arena<U>(at + 0x40) = r.range(0, 7) ? ic_p(at + 0x160) : 0, *arena<U>(at + 0x170) = 0x30, *arena<U>(at + 0x70) = ic_p(AU_B + k * 0x80);
        for (U i = 0; i < 3; i++) *arena<float>(AU_B + k * 0x80 + i * 0x28) = r.real(0, 9), *arena<float>(AU_B + k * 0x80 + i * 0x28 + 4) = r.real(0, 9);
    }
}
static U __thiscall bright_line(U self, U maker, U **name, U how) { return h6_note<0x63b780>(self, maker, how), nb_note(0x63b780, *name), self; }
static void bright_text_line(Rng &r) { brief_fresh(r), rpv_global(0x130b59c) = ic_p(AU_A); }
static void bright_glow(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = bright_path(); }
template <U AT> static U __fastcall bright_both(U **one, U **two) { return nb_note(AT, *one), nb_note(AT + 1, *two), dev_next(); }
static void bright_old(Rng &r) {
    brief_fresh(r), rpv_global(0x13428d4) = (U)r.range(0, 1) * r.next();
    const uint8_t *const one = (const uint8_t *)(uintptr_t)(0xf8a420 + 0x18 * (U)r.range(0, (0xf8afa8 - 0xf8a420) / 0x18 - 1));
    arena<U>(0x60)[0] = r.range(0, 9) ? one[0] : (U)r.range(0, 255), arena<U>(0x60)[1] = r.range(0, 9) ? one[1] : (U)r.range(0, 255);
}
static void bright_pool_thing(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x13cde74) = 1, ic_self(0xcc) = ic_p(AU_A), ic_self(0xd0) = (U)r.range(0, 4), due_list(r, AU_A, 1, 4, 0), *arena<U>(0x60) = r.range(0, 9) ? brief_thing((U)r.range(0, 7)) : 0; }
static void bright_escaped(Rng &r) { brief_fresh(r), *arena<U>(0x60) = (U)(r.range(0, 2) ? 0 : r.range(-1, 3)), apt_byte(r, IC_SELF + 0x80, 1), apt_byte(r, IC_SELF + 0x54, 1), rpq_table(IC_SELF, swift_table(0), {AUV(0x68, 7002221, AuFloat, AuW)}); }
static void __thiscall bright_measured(U self, float *size, U **words, U a, U b, U c, U d) { h6_note<0x692710>(self, a, b, c, d), nb_note(0x692710, *words), size[0] = (float)(dev_next() % 200), size[1] = rpx_float(); }
static void bright_smaller(Rng &r) {
    brief_fresh(r), rpv_global(0x12f84c8) = r.range(0, 1) ? ic_p(AU_A) : 0, *arena<float>(IC_SELF + 0x84) = (float)r.range(0, 200), *arena<float>(IC_SELF + 0x7c) = (float)r.range(0, 60), rpq_table(IC_SELF, swift_table(0), {{0xf4, (void *)&due_name<0x7002258>}});
    for (U at : {0x1301cf8, 0x1303914, 0x12ff5ec, 0x1301e2c, 0x1302bd8}) rpv_global(at) = r.next();
}
static void bright_does_says(Rng &r) { brief_fresh(r), apt_args(r), apt_byte(r, IC_SELF + 0x29e), ic_self(0x2a0) = wordy_any(); }
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_two = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; };
        const auto given_three = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; };
        const auto given_four = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); };
        const auto answers_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto says_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; };
        const auto writes = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(BRIGHT_OUT)); };
        const auto writes_of = [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(BRIGHT_OUT), *arena<U>(0x60)); };
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)keen_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, put = {0xcd23a0, (void *)due_put}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                                      own_gone = AU(bd1880, AuAny, AuW), ref = {0x4040f0, (void *)keen_ref_called}, handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW), no_handle = {0x805750, (void *)ra_no_handle}, print = {0xddcdb5, (void *)rf_print}, after_letters = {0x442120, (void *)calm_after_letters},
                                      is_there = {0xbd1420, (void *)glad_there}, wrong = {0x468450, (void *)glad_wrong}, no_bytes = {0xbd0520, (void *)glad_no_bytes}, ended = {0xddcf39, (void *)keen_each_ended}, chance = {0x475180, (void *)rpu_chance}, any = AUC(4751e0, AuUpTo<0x8000>), money = {0x6be770, (void *)quick_money}, same = {0xbce970, (void *)due_compared},
                                      room = {0xbcffe0, (void *)nb_room}, along = {0xbedac0, (void *)bright_along}, whose = {0x98a5f0, (void *)bright_whose}, named = {0x4c0850, (void *)&calm_text_of<0x4c0850>}, place = AU(833850, AuAt<AU_A>, AuW), kept_animal = {0x44e540, (void *)&auc_assigned<0x44e540>}, box = {0x6a6ac0, (void *)calm_boxed}, base_gone = AU(800940, AuAny, AuW),
                                      other_says = AU(6d6ca0, AuAny, AuW, AuW, AuW), listens = AU(cd2b30, AuAny, AuW, AuW), found = {0x403f30, (void *)&bright_ref<0x403f30>};
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}}, makers = {{0xbeca40, (void *)makers_event}, {0xbecc10, (void *)makers_listens}, {0xbec5e0, (void *)&re_struct_gone<0xbec5e0>}, listens, found};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        const std::vector<U> camera = {0x12f4e4c, 0x10f4640, 0x10f4644, 0x10f4648, 0x10f4650, 0x10f4654, 0x10f4658, 0x10f4660, 0x10f4664, 0x10f4668, 0x10f4670, 0x10f4620, 0x10f4624, 0x10f4628};
        au_tests({
            {0x760650, bright_person, says, {AU(7857c0, AuYes, AuW), AU(7c31e0, AuAny, AuW, AuW, AuW), no_handle}, {0x130694c}, 500},
            {0xb72370, bright_animals, nothing, {{0xb449d0, (void *)bright_kind}, handle, let_go, kept_animal, AU(503930, AuAny, AuW)}, {0x13ce968}, 3000},
            {0xb725a0, bright_animals, nothing, {{0xb449d0, (void *)bright_kind}, handle, let_go, kept_animal, AU(5039f0, AuAny, AuW)}, {0x13ce968}, 3000},
            {0x5a8a80, bright_trains, nothing, {AUC(ddedd7, AuUpTo<0x8000>), AU(55fb90, AuAny, AuW, AuW)}, {0x12f537c}, 1000},
            {0x9ffff0, bright_lights, answers_of, wordy_texts(with({alloc}, with(makers, {AUC(425920, AuAny), {0x9ffb70, (void *)&calm_second<0x9ffb70>}, AU(bd99e0, AuAny, AuX), {0x69ae70, (void *)&bright_ref<0x69ae70>}, AU(cf01e0, AuFirst, AuW, AuW, AuW, AuW), ref_gone}))), {0x10ec9e4, 0x1341db0, 0x1341da8}, 500},
            {0xc17ec0, bright_disks, answers_two, wordy_texts({AU(be84f0, AuMaybe<AU_A>, AuW, AuW), {0xbd0e90, (void *)bright_part}, {0xc167c0, (void *)bright_begins}, AU(c56fb0, AuAt<AU_C>, AuW, AuIn<1>, AuW, AuW, AuW, AuW, AuW), AU(c569b0, AuAny, AuW), {0xbcf040, (void *)&keen_told_bytes<0xbcf040>}}), {0x13e33a8}, 3000},
            {0x9af320, bright_firework, given_two, {AUC_KEPT(0x4a47b0), {0x4defc0, (void *)&auc_assigned<0x4defc0>}, whose}, {0x13ce600, 0x12f4b54}, 1000},
            {0xc55800, bright_proxy, answers_of, wordy_texts({{0x7fbff0, (void *)bright_whole}, {0xc54dc0, (void *)&bright_bytes<0xc54dc0, U, U>}}), {}, 300},
            {0x589440, bright_named, nothing, wordy_texts({{0x4efb90, (void *)&due_name<0x4efb90>}, narrow, {0x410c90, (void *)&keen_ref<0x410c90>}, is_there, {0x6ae070, (void *)&keen_told<0x6ae070>}, ref_gone}), {}, 1000},
            {0xb570b0, bright_animal_ends, nothing, {AU(b5d5d0, AuAny, AuW, AuW), AU(b562e0, AuAny, AuW), AU(b567a0, AuAny, AuW), AU(b59d50, AuMaybe<IC_SELF>, AuW), AU(b55d60, AuAny, AuW, AuW), AUC(425920, AuAt<AU_B>), AU(9fb280, AuAny, AuW, AuW), AUC(8ea330, AuAny), AU(8eb6c0, AuAny, AuW, AuW), gone, own_gone, AU(6835a0, AuAny, AuW), AU(8fb110, AuAny, AuW), AU(4749e0, AuAny, AuW), base_gone}, {0x13ce864, 0x13cead8, 0x13ceaa4}, 2000},
            {0x6419f0, bright_scenery, given, {let_go, handle, AU(849d20, AuMaybe<BRIEF_REFS + 0x10 * 0x40 + 0x10>, AuW)}, {0x130b5c8, 0x130bbec, 0x12f4c64}, 2000},
            {0xa067b0, bright_displays, answers_of, wordy_texts(with({{0xbcdfc0, (void *)&bright_alloc<0x120>}}, {{0xddcf99, (void *)bright_refs_made}, AU(6c3050, AuFirst, AuW, AuW, AuW, AuW), let_go, no_handle, handle, AUC(841750, AuAny), AU(840d90, AuMaybe<AU_C>, AuW, AuW, AuW, AuW, AuW), AU(82fb30, AuAny, AuW, AuW, AuIn<3>), known, AU(a06560, AuAny, AuW)})), {0x1310f90}, 1000},
            {0x9f02f0, bright_flies, given, {AU(9f5fe0, AuFloat, AuW), {0x9f5db0, (void *)bright_flown}, AU(9f6c90, AuAny, AuW, AuIn<3>, AuIn<3>), along, AUC(a63450, AuAt<AU_C>), AU(cd6850, AuAny, AuW, AuW), AU(9eec20, AuAny, AuW, AuW)}, {0x1341cfc, 0x13429a8, 0x10ec70c}, 4000},
            {0xa62f90, bright_camera, given, {}, camera, 1000},
            {0xb32420, bright_again, [](void *fn) { return ((U(__fastcall *)(U, void *))fn)(0, arena<void>(AU_A)); }, wordy_texts({{0xb30f30, (void *)bright_doing}, AUC_KEPT(0x73e100), AU(73e520, AuAny, AuW, AuW), let_go, no_handle}), {0x13d01dc}, 300},
            {0x81d1c0, bright_breaks, nothing, wordy_texts(with({alloc}, {place, wrong, AU(8335e0, AuAny, AuW, AuW), {0x54bc30, (void *)&mild_makes<0x54bc30, 0x12f523c, AU_C, U, U, U>}, AU(54f610, AuAny, AuW, AuIn<3>)})), {0x12f523c}, 1000},
            {0x5eced0, bright_on_track, nothing, {AU(5ec480, AuAny, AuW), AU(5ec260, AuAny, AuW), AU(5f22f0, AuAny, AuW, AuW), gone, AU(552b40, AuAny, AuW)}, {0x12f5608}, 300},
            {0x79c950, bright_looked_after, [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; }, {AU(7295e0, AuYes, AuW), AUC(40a090, AuAt<AU_B>), known, {0x8bcc90, (void *)bright_square}, AUC(491140, AuAt<AU_C>), AUC(494470, AuAt<BRIGHT_MORE>), AU(492350, AuNo, AuW, AuW, AuW)}, {0x1306bd8, 0x1306bcc, 0x1306be0, 0x1306be4, 0x1306bb4, 0x1306bc8, 0x13063bc, 0x12f468c}, 6000},
            {0x66ce00, bright_pictures, given, wordy_texts({{0x4d7e70, (void *)&calm_letters<0x4d7e70>}, AU(66bb50, AuAt<AU_A>, AuW), AU(66baf0, AuAny, AuW), AU(487b90, AuAny, AuW, AuW, AuW), same, {0x5a6db0, (void *)bright_found}, AU(bd14e0, AuAny, AuW, AuW), ref_gone, is_there, {0x5a7380, (void *)&rh_wrote<0x5a7380, U>}, {0x41bea0, (void *)&keen_told<0x41bea0>}}), {}, 1000},
            {0x8b8ca0, bright_looks, given, wordy_texts(with({alloc}, {place, {0x7b6180, (void *)&mild_makes<0x7b6180, 0x1306cd0, AU_B, U>}, {0x7b5010, (void *)bright_looked}, any, chance, AUC_KEPT(0x410100), {0x8b5810, (void *)bright_look_ended}})), {0x1306cd0}, 3000},
            {0xb8c730, bright_born, given_four, {AU(b891a0, AuAny, AuW, AuW), AUC_KEPT(0xb89460), along, AUF(6c34e0, AuAny, AuW, AuIn<3>), chance, any, {0xbeddc0, (void *)bright_turned}, known}, {}, 3000},
            {0x5173d0, bright_still, nothing, {AU(513740, AuAny, AuW), AU(5122f0, AuAny, AuW, AuW)}, {0x12f515c}, 1000},
            {0xc1bff0, bright_facts, [](void *fn) { return ((U(__fastcall *)(void *, U, void *))fn)(arena<void>(BRIGHT_OUT), 0x1234, arena<void>(AU_A)); }, wordy_texts(with(joins, {room})), {}, 1000},
            {0x741a30, bright_gone_from, given, {AU(73e600, BrightFew, AuW, AuW), let_go, no_handle, AU(483fd0, AuMaybe<AU_B>, AuW), {0x73ec20, (void *)&bright_given<0x73ec20>}, {0x73e100, (void *)&auc_assigned<0x73e100>}, unlinked, AU(741940, AuAny, AuW, AuW)}, {0x13d01dc}, 3000},
            {0x61fc00, bright_ring, nothing, {known, let_go, no_handle, AU(61f3f0, AuAny, AuW), AU(61ef90, AuAny, AuW, AuW)}, {0x12f57bc}, 3000},
            {0x51e990, bright_speaks, nothing, wordy_texts({AU(560f80, AuAt<AU_A>, AuW), {0x51bbb0, (void *)bright_riders}, AU(4d1840, AuAny, AuW), AU(7d6560, AuAny, AuW, AuW, AuW), {0x869890, (void *)&bright_called<0x869890, U, U>}, AU(860530, AuAny, AuW, AuW), {0x869950, (void *)&bright_called<0x869950, U, U>}, {0x865610, (void *)&bright_called<0x865610, U>}}), {0x12f537c, 0x10ee438}, 6000},
            {0xcae150, bright_straightened, [](void *fn) { return ((U(__fastcall *)(void *, void *))fn)(arena<void>(BRIGHT_OUT), arena<void>(BRIGHT_OUT + 4)); }, wordy_texts({{0xcaddf0, (void *)bright_tidy}, {0xbcf460, (void *)bright_up}, {0xbd0e90, (void *)bright_part}, {0x7fbff0, (void *)bright_whole}}), {}, 2000},
            {0xb33d10, bright_held, given, wordy_texts({AU(b32a00, AuAny, AuW), no_bytes, narrow, AUC(496040, AuAny), {0x496a40, (void *)&bright_two<0x496a40>}}), {}, 500},
            {0x577bd0, bright_set_off, given_three, {AU(5bffe0, AuAny, AuW), AU(5d4940, AuAny, AuW), AU(56dc80, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(561240, AuAt<AU_B>, AuW, AuW), AU(55f4f0, AuAny, AuW, AuW)}, {0x12f5608}, 1000},
            {0x781910, bright_eats, says_two, {AUC(757f50, AuAny), {0x76ffe0, (void *)bright_food}, AU(77d970, AuAny, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), let_go, handle, AU(bb52b0, AuUpTo<2>, AuW), chance, AU(7778e0, AuYes, AuW, AuW), AU(77b750, AuAny, AuW, AuW)}, {0x130654c, 0x12f4c64}, 4000},
            {0x98a870, bright_show, writes, wordy_texts({ref, ref_gone, whose, unlinked, named}), {0x13ce5ec, 0x12f4c64}, 1000},
            {0xb1ad70, bright_follows, given_two, {AUC_KEPT(0x44e540), let_go}, {}, 300},
            {0x7816f0, bright_goes_to, writes, wordy_texts(with(joins, {after_letters, named, ref, ref_gone, AU(49b9f0, AuAny, AuX)})), {0x12f4c64, 0x12f95fc}, 500},
            {0xa35f80, bright_profit, nothing, wordy_texts({{0x4040f0, (void *)rpr_free_word}, ref_gone, room, {0xa30980, (void *)&due_name<0xa30980>}, put, AUC(6c1da0, AuAny), AU(a301b0, AuAny, AuW), AU(a326a0, AuAny, AuW), money, {0x6ae070, (void *)&keen_told<0x6ae070>}}), {0x1305dd8}, 1000},
            {0x5bb860, bright_emptied, nothing, {AU(5bc310, AuAny, AuW), AUC_KEPT(0x4e6410)}, {}, 200},
            {0x537840, bright_lamps, given, wordy_texts({AU(532e30, AuAny, AuW, AuW), {0x558f80, (void *)&mild_same<0x558f80, BRIGHT_KEPT>}, {0x559040, (void *)&mild_same<0x559040, BRIGHT_KEPT + 4>}, {0x84cae0, (void *)bright_looks_made}, AU(55ac90, AuAny, AuW, AuW), AU(55ad30, AuAny, AuW, AuW), AU(843d60, AuAny, AuW, AuW, AuW, AuW, AuIn<1>, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW), AU(534970, AuAny, AuW, AuW, AuW, AuW), AU(534c00, AuAny, AuW, AuW, AuW, AuW)}), {0x12f5338, 0x130b5c8}, 1000},
            {0xb71bc0, bright_sale, given, wordy_texts({ref, ref_gone, AU(b35560, AuAny, AuW), money, put, AU(6a65b0, AuAny, AuW), box, AUC_KEPT(0x44e540)}), {}, 500},
            {0x485c10, bright_shape, given, wordy_texts({{0xce24d0, (void *)&bright_called<0xce24d0, U>}, AU(40d840, BrightFew, AuW, AuIn<16>, AuW, AuW, AuIn<3>, AuW, AuW, AuW), AU(40d010, AuFloat, AuW, AuW, AuW, AuW), wrong, AU(40c260, AuAny, AuW, AuW, AuW, AuW), AU(40c300, AuAny, AuW, AuW)}), {0x10ffa14}, 2000},
            {0xcc04e0, bright_script, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U, void *, void *, U))fn)(a[0], a[1], a[2], a[3], arena<void>(BRIGHT_OUT), arena<void>(BRIGHT_OUT + 4), *arena<U>(BRIGHT_MORE)) & 0xff; }, wordy_texts({{0xcbe430, (void *)bright_reader}, {0xcc0400, (void *)bright_reads}, {0xcbd010, (void *)&bright_said_by<0xcbd010>}, {0xcbd030, (void *)&bright_said_by<0xcbd030>}, {0xcbe500, (void *)bright_reader_gone}}), {}, 300},
            {0x8b4f90, bright_capacity, given, wordy_texts({{0x834180, (void *)calm_words}, {0x834540, (void *)bright_word}, {0x8345a0, (void *)bright_number}, same}), {}, 1000},
            {0x4842e0, bright_asked, given, wordy_texts({AU(6a65b0, AuAny, AuW), AU(6b0990, AuAny, AuW), let_go, handle, AU(6afd40, AuAny, AuW, AuIn<4>), AU(6b1670, AuAny, AuW), put, box}), {0x12f0020}, 1000},
            {0x92e910, bright_ends, says_of, {AU(5c4eb0, AuYes, AuW, AuW, AuW, AuOut<11>, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 2000},
            {0x87c130, bright_shapes, answers_of, wordy_texts(with(makers, {{0xbdf160, (void *)&h6_lookup<0xbdf160>}})), {0x10ec9e4, 0x1310f10, 0x13d0e04}, 300},
            {0xac8900, bright_marks, nothing, wordy_texts({AU(ac7d90, AuAny, AuW), AU(6b1330, AuAny, AuW, AuW, AuW), AU(ac7b20, AuAny, AuW)}), {0x13ce47c}, 1000},
            {0xae62a0, bright_album, nothing, wordy_texts({ended, base_gone}), {0x13ce570}, 500},
            {0x56a400, bright_first, given, {AUC_KEPT(0x510800)}, {0x12f537c}, 500},
            {0xba4030, bright_fence, given_four, wordy_texts(with({alloc}, {AU(ba5e40, AuFirst, AuW), AU(ba4d80, AuAny, AuW), AUC_KEPT(0xb956f0), AU(ba3f20, AuUpTo<4>, AuW, AuW), AU(b9d510, AuAny, AuW, AuW, AuW, AuW, AuW), AU(b9c920, AuAny, AuW, AuW), AU(b98870, AuAny, AuW, AuW, AuW, AuW, AuW)})), {0x13d05fc, 0x13d05e0}, 3000},
            {0xae50f0, bright_photo, given_two, wordy_texts({AU(ae0980, AuNo, AuW, AuW), same, AU(ae4fe0, AuAny, AuW, AuW), AU(460f20, AuAny, AuW, AuW), handle, let_go, {0xae1620, (void *)&auc_assigned<0xae1620>}}), {0x13ce570}, 2000},
            {0xcc3160, bright_coloured, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(void *, U, void *, U, void *, U, U, U, U))fn)(arena<void>(AU_D), a[0], arena<void>(BRIGHT_MORE), a[1], arena<void>(AU_A), 0x101, 0x202, 0x303, a[2]), 0u; }, {AUF(cc4d20, AuAt<AU_B + 0x100>, AuW, AuW)}, {}, 500},
            {0x5db080, bright_joint, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], *arena<U>(BRIGHT_MORE)); }, {{0xbc51e0, (void *)bright_straight}, AU(847530, AuAny, AuW, AuW, AuOut<16>), AU(5dad90, AuAny, AuW, AuW, AuIn<16>, AuIn<16>, AuW, AuW, AuW, AuW)}, {0x12f5608}, 1000},
            {0x6f5880, bright_closed, nothing, {let_go, no_handle, AUC(7f8530, AuAny), AU(6f22f0, AuAny, AuW)}, {0x1306154, 0x130abd4}, 500},
            {0x4a6ac0, bright_show_ends, nothing, wordy_texts({AU(981350, AuAny, AuW), AU(be8230, AuAny, AuW, AuW, AuW), ended, own_gone, AU(4a35b0, AuAny, AuW), AU(981fd0, AuAny, AuW), base_gone}), {0x13ce600, 0x12f4b1c}, 500},
            {0x9933f0, bright_between, [](void *fn) { const U *a = arena<U>(0x60), *b = arena<U>(BRIGHT_MORE); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], b[0], b[1]), 0u; }, {AU(991af0, AuAny, AuW, AuW), {0x41f760, (void *)&bright_given<0x41f760>}, {0x733a90, (void *)&auc_assigned<0x733a90>}, unlinked}, {0x13ce47c, 0x1341344}, 2000},
            {0x8250f0, bright_text_line, answers, wordy_texts(with({alloc}, {{0x41c740, (void *)rpp_own_name}, {0x63b780, (void *)bright_line}})), {0x130b59c}, 300},
            {0xc6ac40, bright_glow, answers_of, wordy_texts(with({alloc}, {{0xc65f20, (void *)&bright_bytes<0xc65f20, U>}, {0xbd05b0, (void *)&rh_writes<0xbd05b0>}, AU(c67710, AuAny, AuW, AuW)})), {}, 300},
            {0xa3f580, bright_old, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, void *))fn)(a[0], a[1], arena<void>(BRIGHT_OUT)); }, wordy_texts({print, {0xa3e960, (void *)&calm_letters<0xa3e960>}, {0xa3e860, (void *)&calm_letters<0xa3e860>}, {0xa3efe0, (void *)&bright_both<0xa3efe0>}}), {0x13428d4}, 2000},
            {0xa8b690, bright_pool_thing, given, {AU(a8aea0, AuAny, AuW, AuW), handle, let_go, {0xa7b900, (void *)&auc_assigned<0xa7b900>}}, {0x13cde74}, 1000},
            {0x6e4cd0, bright_escaped, writes_of, wordy_texts({other_says, ref, ref_gone, after_letters, print, put}), {}, 1000},
            {0x6435f0, bright_smaller, nothing, wordy_texts(with({alloc}, {{0x699ea0, (void *)&mild_makes<0x699ea0, 0x12f84c8, AU_A>}, {0x692710, (void *)bright_measured}, AU(bd14e0, AuAny, AuW, AuW)})), {0x12f84c8, 0x1301cf8, 0x1303914, 0x12ff5ec, 0x1301e2c, 0x1302bd8}, 2000},
            {0x7cd220, bright_does_says, given_two, wordy_texts({{0x7c9c60, (void *)&due_name<0x7c9c60>}, same, AU(6206f0, AuAny, AuW)}), {}, 1000},
        });
    }
#endif
