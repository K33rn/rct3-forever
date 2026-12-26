// Twenty-three more functions that ask what a thing refers to: things made whole and others (forever/src/rewrite/repeats_zzzzf.cpp).
#if EQUIV_PART == 1
extern "C" uint32_t __cdecl call_in_place(uintptr_t fn, void *self, uint32_t bytes, void(__cdecl *fill)(uint8_t *area, void *context), void *context);
// what is always there, and what may not be
static void *__cdecl flax_alloc(U size) { return size == 0x44 || size == 0x90 ? re_alloc(size) : steady_alloc(size); }
static U *__fastcall flax_library(U *to) { reed_library(to); if (h6_at(to) < 0x20000) to[0] = ic_p(swift_table(0)); return to; }
static void __stdcall flax_array(U all, U size, U many, U make, U unmake) { for (U v : {all, size, many, make, unmake}) dev_note(0xddcf99, v); }
static U **__fastcall flax_put(U **in, U **mark, U **with) { return nb_note(0xcd23a0, *in), nb_note(0xcd23a1, *mark), nb_note(0xcd23a2, *with), in; }
static U *__thiscall flax_text(U *ref, const char *name, U from, U one) { moss_style(ref, name, from, one); if (!ref[2]) ref[2] = strstr(name, "Rescued") ? 0 : re_text("Text")[3]; return ref; }
static void flax_maker(Rng &r, U global) { *arena<U>(0x60) = r.range(0, 1) ? ic_p(AU_A) : 0, rpv_global(global) = ic_p(AU_B), apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_B + 4, 1), rpv_global(0x10ec9e4) = r.next(), rpv_global(0x10ec9e8) = r.next(), rpv_global(0x13d0e04) = r.next(); }

static void flax_stub(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A + 0x14) = (U)r.range(0, 2), ic_self(0x5c) = ic_p(AU_B), ic_self(0x4c) = ic_p(AU_C) - 2, ic_self(0x10) = ic_p(AU_D);
    static const char *const NAMES[] = {"Rock", "", "Own\\Tree"};
    for (U k = 0; k < 3; k++) *arena<U>(AU_B + k * 4) = k * 0x20, due_letters(AU_C + k * 0x20, NAMES[k]);
    rpq_table(AU_D + 0x100, swift_table(0), {AUV(0, 7002378, AuAny, AuW, AuW)});
}
// two corners given by value, each in a list by where it is
static void __cdecl flax_corners(uint8_t *area, void *) {
    U *const w = (U *)area;
    for (U k = 0; k < 18; k++) w[k] = *arena<U>(0x100 + k * 4);
    for (U k = 0; k < 2; k++) {
        U *const ref = w + k * 9, next = 0x1c340 + k * 0x20, before = next + 0x10;
        ref[2] = ic_p(next), ref[3] = ic_p(before), *arena<U>(next + 4) = *arena<U>(before) = (U)(uintptr_t)&ref[2];
    }
}
static void flax_joints(Rng &r) {
    brief_fresh(r), rpv_global(0x130b540) = 0;
    for (U k = 0; k < 18; k++) *arena<U>(0x100 + k * 4) = r.next();
    *arena<U>(0x120) = ic_p(AU_B), *arena<U>(0x144) = (U)r.range(0, 7);
    for (U k = 0; k < 4; k++) swift_ref(r, AU_B + k * 0x20, 0x14, brief_thing((U)r.range(0, 2)), 0, k), *arena<U>(AU_B + k * 0x20 + 0x1c) = (U)r.range(0, 3);
}
static void flax_counted(Rng &r) {
    flax_joints(r), ic_self(0x70) = ic_p(AU_A), ic_self(0x74) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) swift_ref(r, AU_A + k * 0x2c, 0x14, brief_thing((U)r.range(0, 2)), 0, 4 + k);
}
static void flax_fence(Rng &r) { flax_joints(r), nt_handles(), *arena<U>(0x144) = (U)r.range(-3, 3) & 3, ic_self(0x70) = (U)r.range(0, 2); }
static U __thiscall flax_fits(U self, U which, U corner, const U *held, U one) { return h6_note<0x821020>(self, which, corner, held[0], held[5]), dev_note(0x821020, held[6] & 0xff), dev_note(0x821020, held[7]), dev_note(0x821020, one), (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static U __thiscall flax_told(const U *library, const U *what) { return dev_note(0xbd9a90, (U)(uintptr_t)library), dev_note(0xbd9a90, what[0]), dev_note(0xbd9a90, what[1]), dev_next(); }
template <U AT> static U *__thiscall flax_made(U *ref, U of) { return reed_made<AT>(ref, of), ref[1] = 0, ref[4] = 0, ref; }
static U *__thiscall flax_source(U self, U *to) { dev_note(0x8fc950, self); for (U k = 0; k < 13; k++) to[k] = dev_next(); return to; }
static U *__thiscall flax_bubble(U *ref, U **name, const U *from, U one) { return re_note_bytes(0x9868d0, *name), dev_note(0x9868d0, from[0]), dev_note(0x9868d0, one), ref[0] = dev_next(), ref[2] = ic_p(AU_C), ref; }
static void flax_bubbles(Rng &r) { brief_fresh(r), flax_maker(r, 0x1341318), *arena<U>(AU_C + 4) = ic_p(AU_D); }
static U __fastcall flax_choice(U) { return dev_note(0xaa3530, 1), ic_p(dev_next() % 2 ? IC_SELF : AU_A); }
static void flax_tile(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x13ce3f8, 0, 0x190, 0, true), due_of(r, IC_SELF, 0x13ce3d8, 1, 0x174, 1), *arena<U>(BRIEF_THINGS + 0xc0) = ic_p(AU_A), ic_self(0x120) = (U)r.range(0, 6), ic_self(0x124) = (U)r.range(-1, 7), ic_self(0x138) = (U)r.range(-1, 3), ic_self(0x134) = (U)r.range(0, 9);
    ic_self(0x284) = r.range(0, 1) ? ic_p(AU_B) : 0, rpv_global(0x13cdfe4) = ic_p(AU_C), rpv_global(0x13cdffc) = r.range(0, 2) ? ic_p(AU_D) : 0, rpv_global(0x1305dd8) = r.range(0, 1) ? r.next() | 1 : 0;
    rpq_table(AU_B, swift_table(0), {AUV(0, 7002379, AuAny, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7002380, AuAny, AuW, AuW)});
}
static U __fastcall flax_moves(U many) { return dev_note(0xcc9050, many), ic_p(AU_D + 0x100); }
static void flax_model(Rng &r) {
    const U which = (U)r.range(0, 2);
    brief_fresh(r), *arena<U>(0x60) = which, ic_self(0x18) = ic_p(AU_A), *arena<U>(AU_A + which * 4) = ic_p(AU_B), *arena<U>(AU_B + 0x3c) = (U)r.range(0, 4), *arena<U>(AU_B + 0x44) = ic_p(AU_C), *arena<U>(AU_B + 0x10) *= (U)(r.range(0, 2) != 0), *arena<U>(AU_B + 0x14) *= (U)(r.range(0, 9) == 0);
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = ic_p(AU_D + k * 8), *arena<U>(AU_D + k * 8) *= (U)(r.range(0, 2) != 0);
}
static void __fastcall flax_parts(U *to, const U *parts, U many) { dev_note(0xbd95b0, many); for (U k = 0; k < 5; k++) dev_note(0xbd95b0, parts[k]); *to = dev_next(); }
static U __thiscall flax_face(U self, U *held, U which, U from, U size, U how) { return h6_note<0x7002381>(self, which, from, size, how), held[0] = dev_next(), held[1] = dev_next() % 4 ? ic_p(AU_B + which * 8) : 0, dev_next(); }
static void flax_glare(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.next(), rpv_global(0x13d0e04) = r.next(), rpq_table(AU_A, swift_table(0), {{4, (void *)flax_face}, AUV(8, 7002382, AuAny, AuW)}); }
static U **__fastcall flax_line(U **to, const uint16_t *words, U **gap) { for (U k = 0; words && words[k]; k++) dev_note(0x442120, words[k]); return nb_note(0x442120, *gap), *to = (U *)(uintptr_t)wordy_any(), to; }
static U __thiscall flax_counts(U self, U *what) { return h6_note<0xb6c2e0>(self, what[0], what[1], what[2]), what[1] = dev_next() % 1000, dev_next(); }
static float __thiscall flax_worth(U self) { return dev_note(0x7002383, self), (float)(int32_t)(dev_next() % 200001 - 100000) / 8; }
static void flax_sales(Rng &r) { brief_fresh(r), *arena<U>(0x60) = (U)r.range(0, 3), ic_self(0x7c) = ic_p(AU_A), ic_self(0x84) = (U)r.range(-1, 5), rpv_global(0x13ceee8) = r.next(), rpq_table(IC_SELF, swift_table(0), {{0x68, (void *)flax_worth}}); }
static U __fastcall flax_is_on(U self) { return dev_note(0x4cdf90, self), *arena<U>(0x64); }
static U __thiscall flax_car(U train, U which) { return h6_note<0x5a7300>(train, which), brief_thing(4 + dev_next() % 3); }
static void flax_next_seat(Rng &r) {
    static const U KINDS[] = {0x44, 0x33, 0x2d, 0x2d, 0, 1, 2, 3};
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f5544, 0, 0x48, 0, true), *arena<U>(0x64) = (r.next() & ~0xffu) | (U)(r.range(0, 9) != 0), ic_self(0x50) = (U)r.range(0, 3), ic_self(0x54) = (U)r.range(0, 3), ic_self(0x58) = (U)r.range(-1, 3);
    for (U k = 4; k < 7; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x60) = KINDS[r.range(0, 7)], *arena<U>(BRIEF_THINGS + k * 0x200 + 0xc4) = (U)r.range(0, 3);
    *arena<U>(BRIEF_THINGS + 0x6b0) = ic_self(0x50) + (U)r.range(1, 3), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x13c, 7002384, AuNo, AuW)}), rpq_table(AU_A, swift_table(2), {AUV(0x30, 7002385, AuAny, AuW, AuW, AuW)}), rpq_table(IC_SELF, swift_table(3), {AUV(0x14, 7002386, AuAny, AuW)});
}
static U __fastcall flax_called(U asked) { return dev_note(0x749b60, asked), ic_p(AU_C); }
static U __thiscall flax_fine(U self, U **why) { return dev_note(0x7bfff0, self), nb_note(0x7bfff0, *why), *why = (U *)(uintptr_t)wordy_any(), (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __thiscall flax_moved(U *to, const U *from) { return dev_note(0xbd1800, from[0]), dev_note(0xbd1800, from[2]), to[2] = from[2], dev_next(); }
static void flax_found(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = ic_p(AU_A), ic_self(0x14) = ic_p(AU_B), *arena<U>(AU_A + 0x54) = (U)r.range(0, 2), *arena<U>(AU_A + 0x48) = (U)(r.range(0, 4) == 0), due_letters(AU_C, r.range(0, 1) ? "Head" : "");
    for (U k = 0; k < 3; k++) apt_byte(r, AU_B + k * 0x24 + 0x1f, 1);
}
static void flax_weather(Rng &r) { brief_fresh(r), nt_handles(), flax_maker(r, 0x1341600), rpv_global(0x1341850) = r.range(0, 1) ? r.next() | 1 : 0, rpv_global(0x1341550) = r.next(); }
static U __thiscall flax_next_ride(U all, U before) { return h6_note<0x4cce80>(all, before), dev_next() % 6 ? brief_thing(dev_next() % 3) : 0; }
static void __thiscall flax_path(U *path, const U *from) { for (U k = 0; k < 3; k++) dev_note(0xac6870, from[k]); path[1] = REED_LOOSE | dev_next() >> 8; }
static U __thiscall flax_walk(U *walk, U found) { return dev_note(0x7a94f0, found), walk[0] = REED_LOOSE | dev_next() >> 8, (U)(uintptr_t)walk; }
static void flax_ride(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f51b4) = 0, rpv_global(0x12f4e4c) = r.next(), due_of(r, IC_SELF, 0x13ce41c, 1, 0x21c, 3), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 99), apt_linked(IC_SELF + 0x1c4);
    for (U k = 0; k < 3; k++) steady_family(BRIEF_THINGS + k * 0x200, 0, r.range(0, 5) != 0), rpq_table(BRIEF_THINGS + k * 0x200 + 0x30, swift_table(1), {AUV(0x13c, 7002387, AuYes, AuW), AUV(0x138, 7002388, AuUpTo<4>, AuW), AUV(0x140, 7002389, AuYes, AuW), AUV(0x70, 7002390, AuYes, AuW, AuW, AuW)});
    rpq_table(IC_SELF, swift_table(3), {AUV(0x144, 7002391, AuNo, AuW)}), rpq_table(IC_SELF + 0x1bc, swift_table(5), {AUV(0, 7002392, AuAny, AuW)});
}
static U *__thiscall flax_words(U *ref, U **name, U from, U one) { return re_note_bytes(0x410c90, *name), dev_note(0x410c90, from), dev_note(0x410c90, one), ref[0] = dev_next(), ref[2] = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0, ref; }
static void flax_name(Rng &r) { static const char *const NAMES[] = {"%%Cloud", "##Fog", "Red Smoke", "It's  so", "", "ab", "a"}; brief_fresh(r), ic_self(0xc8) = wordy_text(NAMES[r.range(0, 6)]); }
static int32_t __stdcall flax_asks(U input, U size, uint16_t *letters, U *error, U *vertical, U *most) {
    h6_note<0x7002393>(input, size, letters != nullptr), *error = dev_next(), *vertical = dev_next(), *most = dev_next();
    if (!letters) return (int32_t)(dev_next() % 5 * 4);
    for (U k = 0; k < size / 2; k++) letters[k] = (uint16_t)(0x61 + dev_next() % 26);
    return dev_next() % 5 ? (int32_t)size : (int32_t)(dev_next() % 2) - 1;
}
static U __stdcall flax_opens(U input) { return dev_note(0x7002394, input), ic_p(AU_B); }
static U __stdcall flax_part(U part) { return dev_note(0x7002395, part), ic_p(AU_C); }
static U __thiscall flax_version(U self, U how) {
    static const U ALL[] = {0x4010804, 0x4010804, 0x4020804, 0x4030404, 0x4040404, 0x4020404, 0x5010404, 0x5020404, 0x5030804, 0x4030804, 0x4010000, 0x6000000, 0};
    return h6_note<0x69b230>(self, how), how ? dev_next() % 5 - 1 : ALL[dev_next() % 13];
}
static void *__fastcall flax_letters(U size, const char *file, U line) { return ra_letters(0xbce020, file), dev_note(0xbce020, line), re_alloc(size); }
static void flax_reading(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), ic_self(0x34) = r.range(0, 2) ? 0 : (U)(uintptr_t)flax_asks, rpv_global(0x1305bd4) = r.range(0, 19) ? (U)(uintptr_t)flax_opens : 0, rpv_global(0x1305bdc) = r.range(0, 19) ? (U)(uintptr_t)flax_part : 0, rpv_global(0x1305bd8) = (U)(r.range(0, 19) != 0), rpv_global(0x1305be0) = (U)(r.range(0, 19) != 0);
    for (U at : {4u, 0x18u, 0x1cu, 0x20u}) *arena<U>(AU_C + at) = r.range(0, 7) ? ic_p(AU_D + at * 2) : 0;
    for (U at : {0x18u, 0x1cu, 0x20u}) *arena<U>(AU_D + at * 2 + 0x9c) = (U)r.range(-1, 8);
    *arena<U>(AU_D + 8 + 0x18) = r.range(0, 7) ? ic_p(AU_A + 0x40) : 0, *arena<U>(AU_A + 0x40 + 0x60) = (U)r.range(-1, 8);
}
static U **__fastcall flax_own(U **to, U what, U which) { return dev_note(0xa51f80, what), dev_note(0xa51f80, which), *to = (U *)(uintptr_t)wordy_any(), to; }
static U __thiscall flax_loaded(const U *listener, U **path) { return dev_note(0x7faf90, listener[0]), nb_note(0x7faf90, *path), dev_next(); }
static void flax_career(Rng &r) { brief_fresh(r), *arena<U>(0x60) = (U)r.range(0, 7), rpv_global(0x134292c) = ic_p(AU_A), rpv_global(0x12f83f0) = r.next(), rpv_global(0x1306cd0) = r.range(0, 1) ? ic_p(AU_D) : 0, rpv_global(0x13ceee8) = r.next(), rpv_global(0x1306194) = r.range(0, 1) ? r.next() | 1 : 0; }
static U __thiscall flax_bone(U names, const char *name, U hash) { return ra_letters(0xc2fa90, name), h6_note<0xc2fa90>(names, hash), dev_next(); }
static U __thiscall flax_room_for(U *all, U many) { return dev_note(0xb82650, h6_at(all)), dev_note(0xb82650, many), *all = ic_p(AU_D), dev_next(); }
static void flax_animal(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(AU_A) : 0, arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), *arena<U>(AU_A) = r.range(0, 5) ? ic_p(AU_B) : 0, *arena<U>(AU_A + 4) = ic_p(AU_C), *arena<U>(AU_A + 0x1c) = ((U *)(uintptr_t)wordy_any())[3], *arena<uint16_t>(AU_B + 6) = (uint16_t)r.range(0, 6), rpv_global(0x13e6998) = r.next();
}
static U __thiscall flax_bar_is(U bar, U **name, U what) { return h6_note<0xaf09b0>(bar, what), nb_note(0xaf09b0, *name), dev_next(); }
static U __thiscall flax_bar(U room, U a, U b, U c, U **name, U d, U what, U **title) { return h6_note<0xaf19c0>(room, a, b, c, d, what), nb_note(0xaf19c0, *name), nb_note(0xaf19c1, *title), room; }
static void flax_bars(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), rpv_global(0x13ce600) = 0, rpq_table(AU_B, swift_table(0), {AUV(0, 7002396, AuAny, AuW, AuW)}), *arena<U>(AU_B + 0x1c4) = ic_p(AU_D + 4), *arena<U>(AU_B + 0x1c8) = (U)r.range(0, 4), *arena<uint8_t>(AU_B + 0x1cc) = (uint8_t)(r.range(0, 5) != 0), *arena<U>(AU_A + 0x1c4) = ic_p(AU_C), *arena<U>(AU_A + 0xc8) = r.range(0, 9) ? brief_thing(4) : 0;
    for (U k = 0; k < 4; k++) swift_ref(r, AU_D + 4 + k * 0x1c, 0x14, r.range(0, 4) ? brief_thing((U)r.range(0, 2)) : 0, 0, k), swift_ref(r, AU_C + k * 0x1c, 0x14, r.range(0, 4) ? brief_thing((U)r.range(0, 2)) : 0, 0, 4 + k);
    if (r.range(0, 9) == 0) *arena<U>(AU_B + 0x1c4) = *arena<U>(AU_B + 0x1c8) = 0;
    for (U k = 4; k < 6; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x24) = (U)r.range(-1, 4), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x28) = brief_thing(6) + (k - 4) * 0x40;
    for (U k = 0; k < 16; k++) *arena<U>(BRIEF_THINGS + 0xc00 + k * 8 + 4) = r.range(0, 4) ? ic_p(AU_T) : 0;
    due_letters(AU_T, "Red"), *arena<uint8_t>(AU_A + 0x101) = (uint8_t)(r.range(0, 5) ? r.range(2, 255) : r.range(0, 1));
}
static void flax_state(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce968, 0, 0x104, 0), apt_byte(r, BRIEF_THINGS + 0xfe, 1), *arena<U>(BRIEF_THINGS + 0x234) = (U)r.range(-1, 2), *arena<float>(BRIEF_THINGS + 0x230) = r.real(-999, 999), *arena<U>(0x60) = r.next(); }
static void flax_lights(Rng &r) {
    brief_fresh(r), flax_maker(r, 0x1341d50), rpv_global(0x1341d48) = r.next(), rpv_global(0x13d0db8) = r.next(), *arena<U>(AU_D + 0x40) = ic_p(AU_C), *arena<uint16_t>(AU_C + 0x30) = (uint16_t)r.range(1, 0xffff), *arena<U>(AU_C + 0x34) = ic_p(AU_C + 0x80), *arena<U>(AU_C + 0x80) = ic_p(AU_C + 0x90), *arena<U>(AU_C + 0x90) = ic_p(AU_C + 0xa0);
}
static U *__thiscall flax_amount(U **to, float much) { return au_note<0xcd2470>(*(U *)&much), *to = (U *)(uintptr_t)wordy_any(), (U *)to; }
static void flax_eaten(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = (U)r.range(0, 9), ic_self(0) = (U)r.range(-1, 3), ic_self(4) = ic_p(AU_A), ic_self(0x14) = (U)r.range(0, 4), *arena<float>(IC_SELF + 0x10) = r.real(-9, 9);
    if (r.range(0, 1)) arena<U>(0x60)[1] = 1;
    static const char *const NAMES[] = {"Hay", "", "Fish"};
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 4) = r.range(0, 4) ? ic_p(AU_B + k * 0x20) : 0, due_letters(AU_B + k * 0x20, NAMES[k]);
}
template <U AT, class... A> static U *__thiscall flax_gives(U self, U *ref, A... a) {   // a reference in its handle's list
    h6_note<AT>(self, (U)a...);
    const U handle = ic_p(0x1c000 + dev_next() % 3 * 0x40);
    U *const head = *(U **)(uintptr_t)(handle + 0x20);
    return ref[0] = dev_next(), ref[1] = handle, ref[2] = head[0], ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)&ref[2], ref[3] = (U)(uintptr_t)head, head[0] = (U)(uintptr_t)&ref[2], ref;
}
template <U AT> static U __fastcall flax_piece(U line) { return dev_note(AT, line), brief_thing(dev_next() % 3) + 0x30; }
template <U AT, U NONE> static U __fastcall flax_of_line(U of) { const U n = dev_next() % 4; return dev_note(AT, of), n < NONE ? 0 : ic_p(AU_C + (n & 1) * 0x40); }
static void flax_design(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130b588) = 0, rpv_global(0x12f5608) = 1, rpv_global(0x12f54e0) = 2, ic_self(0x64) = (U)r.range(0, 3), ic_self(0x68) = ic_p(AU_A), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = r.range(0, 5) ? ic_p(AU_D) : 0, *arena<U>(BRIGHT_OUT) = ic_p(AU_B);
    swift_ref(r, AU_D, 0x374, r.range(0, 5) ? brief_thing(3) : 0, 2, 0), rpq_table(AU_D + 0x100, swift_table(0), {AUV(0, 7002398, AuAny, AuW)});
    for (U k = 0; k < 3; k++) {
        const U thing = BRIEF_THINGS + 0x800 + k * 0x200, link = AU_B + k * 0x38 + 8, next = 0x1c340 + k * 0x20, before = next + 0x10, piece = BRIEF_THINGS + k * 0x200;
        *arena<U>(AU_A + k * 4) = ic_p(thing), *arena<U>(thing + 0x9c) = ic_p(AU_A + 0x40 + k * 0x50), *arena<U>(AU_A + 0x88 + k * 0x50) = r.range(0, 5) ? 0x1c : r.next(), *arena<U>(thing + 0x13c) = (U)r.range(-1, 3);
        *arena<U>(AU_B + k * 0x38) = ic_p(swift_table(0)), *arena<U>(link) = ic_p(next), *arena<U>(link + 4) = ic_p(before), *arena<U>(next + 4) = *arena<U>(before) = ic_p(link);
        *arena<U>(0x1c00c + k * 0x40) = r.range(0, 5) ? brief_thing((U)r.range(0, 2)) : 0;
        steady_family(piece, 0, r.range(0, 2) != 0), *arena<U>(piece + 0x44) = r.range(0, 5) ? ic_p(piece + 0x60) : 0, swift_ref(r, piece + 0x30, 0x16c, r.range(0, 5) ? brief_thing((U)r.range(0, 2)) + 0x30 : 0, 1, 1 + k);
    }
}
static void flax_waiting(Rng &r) {
    brief_fresh(r), rpv_global(0x13d0058) = 0, rpv_global(0x13ce760) = 1, rpv_global(0x13d0084) = 2, arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0x78) = (U)r.range(0, 4), ic_self(0x7c) = ic_p(AU_A), apt_set(IC_SELF + 0x1d0, (uint8_t)(r.range(0, 19) == 0));
    if (r.range(0, 19)) ic_self(0xa8) &= ~8u;
    for (U k = 0; k < 5; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, r.range(0, 4) ? brief_thing(k) : 0, 0, k), steady_family(BRIEF_THINGS + k * 0x200, 1, r.range(0, 2) == 0), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x40) = r.range(0, 1) ? ic_p(BRIEF_THINGS + k * 0x200 + 0x60) : 0, rpq_table(BRIEF_THINGS + k * 0x200 + 0x30, swift_table(0), {AUV(0x28, 7002399, AuAny, AuW)});
    swift_ref(r, IC_SELF, 0x98, brief_thing(5), 0, 6), steady_family(AU_C, 2, r.range(0, 1) != 0), rpq_table(AU_B, swift_table(1), {AUV(0, 7002400, AuAny, AuW, AuW)}), rpq_table(BRIEF_THINGS + 0xc00, RSR_TABLES, {AUV(0, 7002401, AuAny, AuW, AuW)});
}
static U __thiscall flax_named(U program, U **name, U type, U first) { return h6_note<0xbe0190>(program, type & 0xffff, first), re_note_bytes(0xbe0190, *name), *arena<U>(AU_T + 8) = dev_next(), ic_p(AU_T); }
static void flax_shader(Rng &r) {
    static const uint8_t SHAPES[] = {0, 0, 1, 0x7f, 0x80, 0x82, 5};
    brief_fresh(r), ic_self(8) = ic_p(AU_D + 0x40), *arena<U>(0x60) = ic_p(AU_A + (U)r.range(4, 9) * 0x10);
    for (U k = 0; k < 10; k++) {
        const U at = AU_A + k * 0x10, kind = r.range(0, 1) && k ? (U)r.range(3, 4) : (U)r.range(0, 5);
        *arena<U>(at) = r.next(), *arena<uint8_t>(at + 2) = (uint8_t)r.range(0, 5), *arena<uint8_t>(at + 3) = SHAPES[r.range(0, 6)], *arena<U>(at + 4) = !k && kind > 2 ? 0 : kind;
        if (r.range(0, 1)) *arena<uint16_t>(at + 2) = r.range(0, 1) ? 8 : 0x1d;
        if (kind == 3 || kind == 4) { if (k) *arena<U>(at + 8) = ic_p(AU_B + k * 8), *arena<U>(AU_B + k * 8) = ic_p(AU_A + (U)r.range(0, (int)k - 1) * 0x10), *arena<U>(AU_B + k * 8 + 4) = ic_p(AU_A + (U)r.range(0, (int)k - 1) * 0x10); }
        else if (kind == 1) *arena<U>(at + 8) = ic_p(AU_C + k * 0x20), *arena<U>(AU_C + k * 0x20 + 0x10) = r.range(0, 3) ? ic_p(AU_T + 0x40) : 0, *arena<U>(AU_C + k * 0x20 + 0x18) = r.range(0, 1) ? ic_p(AU_D) : 0;
    }
    due_letters(AU_T + 0x40, "Light");
    for (U k = 0; k < 2; k++) *arena<U>(AU_D + 0x48 + k * 8) = ic_p(AU_D + 0x80 + k * 0x20), *arena<U>(AU_D + 0x4c + k * 8) = (U)r.range(0, 8);
    for (U k = 0; k < 16; k++) *arena<U>(AU_D + 0x80 + k * 4) = ic_p(AU_A + (U)r.range(0, 9) * 0x10);
    ic_self(0xa10) = (U)r.range(0, 9), ic_self(0xc14) = (U)r.range(0, 3), ic_self(0xc18) = (U)r.range(0, 99), ic_self(0xc1c) = (U)r.range(0, 120), ic_self(0x2420) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) ic_self(0xc20 + k * 4) = ic_p(AU_A + (U)r.range(0, 9) * 0x10), ic_self(0x1c20 + k * 4) = r.next();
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
        au_tests({
            {0x7bcf20, flax_stub, given, wordy_texts(with(libraries, with(joins, {all_there, {0xbdbd90, (void *)flax_library}, {0xbd9a90, (void *)flax_told}, AUC(bda9b0, AuYes)}))), {}, 1000},
            {0x8167e0, flax_counted, cornered, {AU(8211f0, AuNo, AuW, AuW, AuW, AuW, AuW, AuW), let_go}, {0x130b540}, 5000},
            {0x986990, flax_bubbles, answers_of, wordy_texts(with(libraries, with(makers, {lookup, array, AU(985fe0, AuAny, AuW), AUC(477680, AuAny), {0x8fc950, (void *)flax_source}, {0x9868d0, (void *)flax_bubble}, AU(be7450, AuAny, AuW, AuW), AU(986750, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), chance}))), {0x1341318, 0x10ec9e4, 0x10ec9e8, 0x13d0e04}, 500},
            {0xabbc00, flax_tile, says, {AU(6bce00, AuYes, AuW, AuW, AuW, AuW, AuW), AUC(6c1da0, AuAt<AU_A>), AU(aae430, AuAny, AuW, AuW), AUF(6c34e0, AuAny, AuW, AuW), AU(aaf4e0, AuAny, AuW), AU(aaf680, AuAny, AuW), AU(aaf900, AuAny, AuW, AuW, AuW), AU(abb3c0, AuAny, AuW, AuW, AuW), AU(abaef0, AuAny, AuW), AU(a9ef10, AuAny, AuW, AuW), AU(a9f090, AuMaybe<AU_D + 0x100>, AuW, AuW), AU(abf250, AuAny, AuW, AuW, AuW, AuW, AuW), AU(abc990, AuNo, AuW, AuW, AuW), AU(ab1020, AuAny, AuW, AuW), AU(6bdf10, AuAny, AuW), {0xaa3530, (void *)flax_choice}, AU(aa52b0, AuAny, AuW)}, {0x13ce3f8, 0x13ce3d8, 0x13cdfe4, 0x13cdffc, 0x1305dd8}, 5000},
            {0xce24d0, flax_model, given, wordy_texts({{0xcc9050, (void *)flax_moves}, {0xbdb590, (void *)&dawn_from<0xbdb590>}, room, prints, says_so, AU(cc96b0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(ccb260, AuAny, AuW, AuW, AuW)}), {}, 2000},
            {0xc1c4b0, flax_glare, answers_of, wordy_texts({{0xbd95b0, (void *)flax_parts}, AUF(bec370, AuAny, AuW, AuW, AuW), AUF(be8fe0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0xbdf180, (void *)&h6_lookup<0xbdf180>}, AUF(c2f5d0, AuAt<AU_A>, AuW, AuW, AuW, AuW)}), {0x13d0e04}, 1000},
            {0x6e3ec0, flax_sales, writes_of, wordy_texts({called, ref_gone, {0x442120, (void *)flax_line}, money, {0xb6c2e0, (void *)flax_counts}, {0xcd23a0, (void *)flax_put}, AU(6d6ca0, AuAny, AuW, AuW, AuW)}), {0x13ceee8}, 3000},
            {0x4cf8a0, flax_next_seat, nothing, {{0x4cdf90, (void *)flax_is_on}, AU(4cf190, AuMaybe<AU_C>, AuW, AuW, AuW), handle, unlinked, {0x4b52d0, (void *)&reed_kept_same<0x4b52d0>}, {0x5a7300, (void *)flax_car}, AU(561240, AuAt<AU_A>, AuW, AuW), AU(50e6d0, AuUpTo<5>, AuW), AU(4ce0e0, AuAt<AU_B>, AuW), AU(503b80, AuAny, AuW)}, {0x12f5544}, 5000},
            {0x7bd4a0, flax_found, answers_two, wordy_texts({{0x749b60, (void *)flax_called}, AU(7bcf20, AuAny, AuW, AuW), {0x7bc1b0, (void *)&bright_ref<0x7bc1b0>}, {0x7bfff0, (void *)flax_fine}, room, prints, says_so, {0xbd1800, (void *)flax_moved}, ref_gone}), {}, 2000},
            {0x9d2d40, flax_weather, answers_of, wordy_texts(with(libraries, with(makers, {array, starts, handle, some_there, AU(9e2070, AuAny, AuW, AuW)}))), {0x1341600, 0x1341850, 0x1341550, 0x10ec9e4, 0x10ec9e8, 0x13d0e04}, 500},
            {0x7ad360, flax_ride, says, {{0x4cce80, (void *)flax_next_ride}, AU(7aad50, AuUpTo<3>, AuW, AuW), AU(7ab810, AuUpTo<3>, AuW, AuW), AU(532e30, AuAny, AuW, AuW), AU(559bc0, AuNo, AuW), {0xac6870, (void *)flax_path}, AU(ac5fa0, AuMaybe<AU_A>, AuW), AU(aa9ab0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(aabc60, AuAny, AuW, AuW, AuW), {0x7a94f0, (void *)flax_walk}, AU(7a8670, AuAny, AuW, AuIn<1>), AU(7a9550, AuAny, AuW), gone_any, handle, let_go}, {0x12f51b4, 0x12f4e4c, 0x13ce41c}, 5000},
            {0x9c7b00, flax_name, writes, wordy_texts({{0xbd0810, (void *)due_part}, same, narrows, room, {0x410c90, (void *)flax_words}, is_there, ref_gone}), {}, 3000},
            {0x69d5a0, flax_reading, given, wordy_texts({{0xbce020, (void *)flax_letters}, AU(bce060, AuAny, AuW), {0xbd0810, (void *)due_part}, {0x68ee40, (void *)&keen_told<0x68ee40>}, {0x69b230, (void *)flax_version}, room}), {0x1305bd4, 0x1305bdc, 0x1305bd8, 0x1305be0}, 5000},
            {0xa41870, flax_career, given, wordy_texts(with(joins, {alloc, AU(6b1330, AuAny, AuW, AuW, AuW), AUC(440fd0, AuAt<AU_C>), AU(440bf0, AuAny, AuW, AuW, AuW), AU(440e70, AuAny, AuW), {0xa51f80, (void *)flax_own}, {0x7faf90, (void *)flax_loaded}, {0x57ac20, (void *)&rpq_with_text<0x57ac20>}, {0xa53580, (void *)&dawn_named<0xa53580, U>}, {0xa53a90, (void *)&dawn_named<0xa53a90, U>}, {0x7b6180, (void *)reed_people}, AU(7b5190, AuAny, AuW), AU(b6f920, AuAny, AuW), AUC(708520, AuAt<AU_B>), AU(705200, AuAny, AuW)})), {0x134292c, 0x12f83f0, 0x1306cd0, 0x13ceee8, 0x1306194}, 2000},
            {0xb84390, flax_animal, given_three, wordy_texts({alloc, narrows, AUC(496040, AuAny), {0x496610, (void *)re_file}, AU(bd9d20, AuAny, AuW, AuIn<1>), source_gone, AU(b83380, AuAny, AuW), prints, says_so, AU(b82fd0, AuAny, AuW, AuW, AuW), {0xb82650, (void *)flax_room_for}, AU(c1ab10, AuAny, AuW, AuW), AU(b83140, AuAny, AuW), AU(bbcac0, AuAny, AuW), {0xc2fa90, (void *)flax_bone}, AU(bbde40, AuAny, AuW, AuW, AuH, AuW, AuH, AuW, AuW, AuW)}), {0x13e6998}, 2000},
            {0x4a7380, flax_bars, given, wordy_texts({alloc, AU(be82b0, AuMaybe<AU_B>, AuW, AuW), AU(be8230, AuAny, AuW, AuW, AuW), AUF(8057d0, AuAny, AuW, AuW), AU(bb5120, AuYes, AuW), {0xbb3d70, (void *)+[]() -> U { return dev_note(0xbb3d70, 1), 0x80u; }}, {0xbb51b0, (void *)+[]() -> U { return dev_note(0xbb51b0, 1), 0x180u; }}, AU(bb5130, AuAny, AuW), AU(bb3e70, AuAt<AU_A + 0x100>, AuW), AU(4a6150, AuAny, AuW, AuW), {0x4a5620, (void *)&flax_made<0x4a5620>}, {0x4a47b0, (void *)&reed_kept_same<0x4a47b0>}, gone_any, {0xaf09b0, (void *)flax_bar_is}, {0xaf19c0, (void *)flax_bar}, {0xddcf39, (void *)rpm_array_gone}}), {0x13ce600}, 3000},
            {0xb0c1b0, flax_state, writes, wordy_texts({{0x4040f0, (void *)flax_text}, ref_gone, room, {0x4420e0, (void *)reed_in_words}, {0x4436b0, (void *)&dawn_from<0x4436b0>}, {0xcd23a0, (void *)flax_put}}), {0x13ce968}, 3000},
            {0x9fe5a0, flax_lights, answers_of, wordy_texts(with(libraries, with(makers, {lookup, {0xbdf1a0, (void *)&h6_lookup<0xbdf1a0>}, starts, some_there, AU(9f7240, AuAny, AuW, AuW), AU(9f8130, AuAny, AuW, AuW), AU(9fac60, AuAny, AuW, AuW), AU(9fe380, AuAny, AuW), AU(bfcf40, AuAt<AU_D>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(4377e0, AuAny, AuW, AuW, AuIn<1>)}))), {0x1341d50, 0x1341d48, 0x13d0db8, 0x10ec9e4, 0x10ec9e8, 0x13d0e04}, 500},
            {0x816320, flax_fence, cornered, {handle, gone_any, chance, any, {0x821020, (void *)flax_fits}, AU(8151c0, AuAny, AuW, AuW, AuW, AuW)}, {0x130b540}, 5000},
            {0xbbf1d0, flax_eaten, answers_two, wordy_texts(with(joins, {number, {0xcd2470, (void *)flax_amount}, room})), {}, 3000},
            {0xa02a00, flax_design, given_two, {AU(a028f0, AuAny, AuW, AuW), AU(827eb0, AuAny, AuW), handle, let_go, {0x664810, (void *)&flax_gives<0x664810, U>}, {0x825b20, (void *)&flax_gives<0x825b20>}, {0x59b030, (void *)&flax_of_line<0x59b030, 1>}, {0x59b090, (void *)&flax_of_line<0x59b090, 0>}, {0x5d49d0, (void *)&flax_of_line<0x5d49d0, 1>}, {0x5d4fd0, (void *)&flax_piece<0x5d4fd0>}, {0x5d5030, (void *)&flax_piece<0x5d5030>}}, {0x130b588, 0x12f5608, 0x12f54e0}, 5000},
            {0xb38a30, flax_waiting, inside, {{0xbcdfc0, (void *)flax_alloc}, AU(b13700, AuYes, AuW, AuW, AuW), AU(b344e0, AuNoneMostly, AuW), AU(b37d60, AuAny, AuW, AuW), AU(b44da0, AuMaybe<AU_C>, AuW), AU(b12e10, AuAt<AU_B>, AuW, AuW, AuW, AuW), AU(b47380, AuYes, AuW, AuW)}, {0x13d0058, 0x13ce760, 0x13d0084}, 5000},
            {0xbe1bd0, flax_shader, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xffff; }, wordy_texts({AU(be03a0, AuAny, AuW, AuH, AuW), {0xbe0190, (void *)flax_named}, {0xbd0520, (void *)rf_empty}}), {}, 5000},
        });
    }
#endif
