// And sixty-one more functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzza.cpp).
#if EQUIV_PART == 1
template <U A, U B> struct DawnEither { typedef U T; static U out(U) { return ic_p(dev_next() % 2 ? A : B); } };
template <U A> struct DawnHalf { typedef U T; static U out(U) { return dev_next() % 2 ? ic_p(A) : 0; } };   // (as often nothing)
template <U CELL> struct DawnSame { typedef U T; static U out(U) { return *arena<U>(CELL); } };   // the same each time in a case
template <int32_t VALUE> struct DawnMostly { typedef U T; static U out(U) { return dev_next() % 4 ? (U)VALUE : dev_next() % 4; } };
template <U AT, class... A> static U __thiscall dawn_told(U self, U **text, A... a) { return h6_note<AT>(self, a...), nb_note(AT, *text), dev_next(); }
template <U AT, class... A> static U **__thiscall dawn_named(U self, U **to, A... a) { return h6_note<AT>(self, a...), *to = (U *)(uintptr_t)wordy_any(), to; }
template <U AT> static U **__fastcall dawn_from(U **to, U what) { return dev_note(AT, what), *to = (U *)(uintptr_t)wordy_any(), to; }
template <U AT> static void __thiscall dawn_turned(U *ways, U much) { dev_note(AT, much), dev_note(AT, ways[12]); for (int i = 0; i < 11; i++) if (i % 4 < 3) dev_note(AT, ways[i]), ((float *)ways)[i] = rpx_float(); ways[12] = 97 + dev_next() % 5; }
template <U AT> static U __thiscall dawn_way(U self, const U *ways) { h6_note<AT>(self); for (int i = 0; i < 11; i++) if (i % 4 < 3) dev_note(AT, ways[i]); return dev_note(AT, ways[12]), dev_next(); }
static U __fastcall dawn_handle(U object) { return h6_note<0x805700>(object), ic_p(0x1c000 + dev_next() % 3 * 0x40); }   // (of what may be on the stack)
static void dawn_ref(U at, U k, U of) { quick_link(at - IC_SELF, k), calm_from(at + 4, of); }   // a reference that will be let go and made anew

static void dawn_queue(Rng &r) {
    const U many = (U)(r.range(0, 2) ? r.range(0, 5) : r.range(6, 24));
    brief_fresh(r), rpv_global(0x1309020) = 1, rpv_global(0x13063a0) = 0, ic_self(0x70) = r.range(0, 19) ? 2 : (U)r.range(0, 3), arena<U>(0x60)[0] = (U)(r.range(0, 9) ? r.range(-1, 2) : 9), arena<U>(0x60)[1] = r.range(0, 1) ? ic_p(AU_D + 0x140) : 0;
    rpq_table(IC_SELF, swift_table(0), {AUV(0x138, 7002260, AuUpTo<9>, AuW), AUV(0x13c, 7002261, AuUpTo<2>, AuW)}), rpq_table(IC_SELF + 0x140, swift_table(3), {AUV(0x3c, 7002262, AuNo, AuW), AUV(0x5c, 7002263, AuNo, AuW)}), steady_family(AU_D, 0, r.range(0, 7) != 0);
    for (U k = 0; k < 8; k++) swift_ref(r, AU_C + k * 0x1c, 0x14, brief_thing(k), 1, k), au_floats(r, BRIEF_THINGS + k * 0x200 + 0x80, BRIEF_THINGS + k * 0x200 + 0x8c, 99);
    U *const line = arena<U>(AU_B), last = ic_p(AU_B + 0xc);   // (its beginning and its end are nodes themselves)
    line[0] = many ? ic_p(AU_A) : last, line[1] = 0, line[3] = 0, line[4] = many ? ic_p(AU_A + (many - 1) * 0x10) : ic_p(AU_B);
    for (U k = 0; k < many; k++) arena<U>(AU_A + k * 0x10)[0] = k + 1 < many ? ic_p(AU_A + (k + 1) * 0x10) : last, arena<U>(AU_A + k * 0x10)[1] = k ? ic_p(AU_A + (k - 1) * 0x10) : ic_p(AU_B), arena<U>(AU_A + k * 0x10)[2] = ic_p(AU_C + k % 8 * 0x1c);
}
static void dawn_tile(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x130b540) = 1, *arena<U>(0x60) = r.next(); }
static U __thiscall dawn_beside(U self, U **to, U **given) { return h6_note<0xcadf80>(self), re_note_bytes(0xcadf80, *given), *to = (U *)(uintptr_t)bright_path(), dev_next(); }
static U **__fastcall dawn_tidy(U **to, U **from) { return re_note_bytes(0xcae150, *from), *to = (U *)(uintptr_t)bright_path(), to; }
static void dawn_path(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT + 4), *arena<U>(BRIGHT_OUT + 4) = bright_path(); }
static void dawn_costs(Rng &r) {
    brief_fresh(r), rpv_global(0x1305dd8) = (U)r.range(0, 1) * r.next(), rpv_global(0x12f8af0) = due_words(r), rpv_global(0x12fb170) = due_words(r), ic_self(0xf0) = ic_p(AU_A), *arena<U>(AU_A + 0x278) = (U)r.range(0, 5), ic_self(0x11c) = ic_p(AU_B), ic_self(0x120) = ic_p(AU_C);
    for (U at : {AU_B, AU_C}) *arena<U>(at + 0x114) = wordy_any();
}
static void dawn_vet(Rng &r) { brief_fresh(r), nt_handles(), rpq_table(AU_A, swift_table(0), {AUV(0x9c, 7002264, AuAny, AuW, AuW)}), dawn_ref(AU_A + 0x1bc, 0, 0); }
static void dawn_tiles(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130b514) = r.next(), rpv_global(0x130b508) = r.range(0, 9) ? r.next() : rpv_global(0x130b514), rpv_global(0x130b504) = ic_p(AU_A), rpv_global(0x130b51c) = (U)r.range(0, 2), rpv_global(0x130b520) = (U)r.range(1, 12), *arena<float>(IC_SELF + 0xfc) = 5;
    for (U k = 0; k < 4; k++) dawn_ref(IC_SELF + 0x6c + k * 0x1c, k, k % 3);
    const int x = r.range(0, 5), y = r.range(0, 5);
    apt_set(IC_SELF + 0xf8, (uint8_t)x), apt_set(IC_SELF + 0xf9, (uint8_t)y);
    for (U k = 0; k < 12; k++) *arena<U>(AU_A + k * 4) = r.range(0, 9) ? brief_thing(k % 8) : 0;
    for (U k = 0; k < 8; k++) *arena<float>(BRIEF_THINGS + k * 0x200 + 0xfc) = r.range(0, 7) ? 5 : 6, apt_set(BRIEF_THINGS + k * 0x200 + 0xf8, (uint8_t)(x + r.range(-1, 1))), apt_set(BRIEF_THINGS + k * 0x200 + 0xf9, (uint8_t)(y + (r.range(0, 1) ? 0 : r.range(-1, 1))));
}
static U __thiscall dawn_says(U self, char *to, U size) { h6_note<0x7002265>(self, size); const char *const words = re_one_of(RE_WORDS); U i = 0; for (; words[i]; i++) to[i] = words[i]; return to[i] = 0, dev_next(); }
static U __thiscall dawn_letters(U self, U letters, U **text, const U *from, U size, U colour, U none) { return h6_note<0xc5dae0>(self, letters, from[0], from[1], size, colour, none), nb_note(0xc5dae0, *text), dev_next(); }
static void dawn_value(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.next(), ic_self(0x1c) = r.range(0, 4) ? ic_self(0x1c) & ~0x80000u : ic_self(0x1c) | 0x80000, *arena<float>(IC_SELF + 0xd0) = r.range(0, 1) ? r.real(0, 9) : 0, ic_self(0xf0) = ic_p(AU_A), ic_self(0xbc) = ic_p(AU_B), *arena<float>(AU_B + 4) = r.real(-9, 9), rpv_global(0x13e6d00) = ic_p(AU_C), *(float *)0x13e6d08 = r.real(0, 9);
    rpq_table(AU_A, swift_table(1), {{0, (void *)dawn_says}}), rpq_table(IC_SELF, swift_table(0), {AUV(0x70, 7002266, AuAny, AuW, AuOut<4>, AuW)});
}
static void dawn_line(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = bright_letters(r), arena<U>(0x60)[1] = (U)r.range(0, 1) * r.next(), arena<U>(0x60)[2] = r.next(); }
static void dawn_near(Rng &r) {
    const int many = r.range(1, 9);
    brief_fresh(r), nt_handles(), rpv_global(0x12f4c64) = 1, rpv_global(0x130654c) = 0, rpv_global(0x130625c) = r.range(0, 1) ? ic_p(AU_B) : 0, swift_ref(r, IC_SELF, 0x1b8, brief_often(r) ? brief_thing(1) : 0, 1, 1), ic_self(0x48) = (U)r.range(1, 3), rsr_ref(r, IC_SELF + 0x50, brief_thing(0), 0, BRIEF_REFS), dawn_ref(IC_SELF + 0x1c4, 0, 0);
    *arena<U>(BRIEF_THINGS + 0x198) = ic_p(AU_A), *arena<uint16_t>(BRIEF_THINGS + 0x19e) = (uint16_t)many, *arena<uint16_t>(BRIEF_THINGS + 0x1a0) = (uint16_t)r.range(0, many);
}
static void dawn_shot(Rng &r) { brief_fresh(r), *(float *)0x10f0cdc = r.real(0, 1), apt_byte(r, IC_SELF + 0x20a, 1), apt_byte(r, IC_SELF + 0x1fb, 1), ic_self(0x1f8) &= r.range(0, 1) ? 0xff000000 : ~0u, ic_self(0x1a4) = (U)r.range(97, 101), au_floats(r, IC_SELF + 0x174, IC_SELF + 0x1a4, 9), *arena<float>(IC_SELF + 0x224) = r.real(-9, 9); }
static void dawn_page_ends(Rng &r) {
    brief_fresh(r);
    U k = 0;
    for (U at : {0x164, 0x168, 0x16c, 0x170, 0x174, 0x178, 0x17c, 0x160}) ic_self(at) = r.range(0, 3) ? brief_thing(k) : 0, rpq_table(BRIEF_THINGS + k++ * 0x200, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)});
}
static U *__thiscall dawn_stream_from(U *self, U from) { dev_note(0xbd9ba0, from), self[0] = dev_next(); return self; }
static void dawn_dart(Rng &r) { bright_maker(r, 0x13ce694), nt_handles(), *arena<U>(0x60) = ic_p(AU_A), rpv_global(0x10ec9f8) = r.next(), rpv_global(0x13ce688) = r.next(); }
static void __thiscall dawn_fitted(float *box, const float *here) { h6_note<0xbe7450>(0); for (int i = 0; i < 4; i++) dev_note(0xbe7450, h6_v(here[i])), box[i] = rpx_float(); }
static void dawn_size(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.next(), rpv_global(0x1342900) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {{0xf8, (void *)&dawn_named<0x7002267, U>}}), ic_self(0xf8) = ic_p(AU_B), *arena<U>(AU_B + 0x114) = wordy_any(); }
static U __stdcall dawn_mouse() { return dev_note(0xf26350, 1), dev_next(); }
static void dawn_drag(Rng &r) { brief_fresh(r), rpv_global(0xf26350) = (U)(uintptr_t)(void *)dawn_mouse, rpv_global(0x12f8404) = r.next(), rpv_global(0x12f83f0) = ic_p(AU_B), ic_self(0xdc) = r.range(0, 2) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(0), {AUV(0x10, 7002268, AuAny, AuW, AuW)}), apt_byte(r, IC_SELF + 0x258, 1); }
static void dawn_loaded(Rng &r, U id) { brief_fresh(r), nt_handles(), rpv_global(id) = 0, *arena<U>(0x1c00c) = r.range(0, 5) ? ic_p(AU_A) : 0, steady_family(AU_A, 0, r.range(0, 5) != 0); }
static void dawn_show(Rng &r) { dawn_loaded(r, 0x1341dc4), *arena<U>(0x60) = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), ic_self(0) = wordy_any(); }
static void dawn_search(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x1106e6c) = 1, dawn_ref(IC_SELF + 0x14, 0, 0); }
static void dawn_thrust(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f537c, 1, 0x17c, 0), rpv_global(0x12f539c) = 0, steady_family(BRIEF_THINGS, 0, r.range(0, 3) == 0), *arena<U>(0x60) = (r.next() & ~0xffu) | (U)r.range(0, 1); }
static void dawn_seat(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f5544, 1, 0x48, 0), *arena<U>(0x60) = (U)r.range(0, 3), *arena<U>(AU_B + 0x8c0) = (U)r.range(-1, 2), apt_byte(r, IC_SELF + 0x5c, 1), apt_byte(r, IC_SELF + 0x5d, 1);
    for (U at : {0x1303284, 0x13002b8, 0x12fae98, 0x12fc2f4, 0x13000f8}) rpv_global(at) = due_words(r);
}
static void dawn_mask(Rng &r) { brief_fresh(r), rpv_global(0x13d0e04) = r.next(); }
static U __thiscall dawn_saved(U *self, U a, U b, U c) { return h6_note<0x4564d0>((U)(uintptr_t)self, a, b, c), self[0xb] = dev_next() % 2, dev_next(); }
static void dawn_friends(Rng &r) { brief_fresh(r), nt_handles(), ic_self(8) = wordy_any(); }
static void dawn_piece(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f5638, 1, 0x80, 0), dawn_ref(IC_SELF + 0x88, 1, 1), quick_link(0x6c, 0), *arena<U>(0x60) = r.range(0, 1) ? ic_p(AU_C) : 0; }
static void __thiscall dawn_jet(U self, U place, float *one, float *other, U how) { h6_note<0x51b590>(self, place, how); for (int i = 0; i < 3; i++) one[i] = rpx_float(), other[i] = rpx_float(); }
static U __thiscall dawn_effect_made(U all, U many, U a, U b, U spread, U c, U d, U e, U f, U g, const U *from, U speed, U below, U h, U i, U j, U k, U is_last) { return mild_effect(all, many, a, b, spread, c, d, e, f, g, from, speed, below, h, i, j, k, is_last & 0xff); }   // (its last is a byte)
static void dawn_jets(Rng &r) { brief_fresh(r), rpv_global(0x133a380) = ic_p(AU_C), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = (U)r.range(0, 7), *arena<U>(AU_A) = ic_p(AU_B), *arena<U>(AU_A + 4) = (U)r.range(-1, 4); }
static U __thiscall dawn_design(U paths, U self, uint8_t *to) { return h6_note<0x71ec30>(paths, self), *to = (uint8_t)(dev_next() % 2), dev_next() % 6 || *arena<U>(BRIGHT_KEPT) ? ic_p(AU_A) : 0; }   // (always there for one that is shown)
static void dawn_path_shown(Rng &r) {
    const U thing = BRIEF_THINGS;
    brief_fresh(r), nt_handles(), rpv_global(0x130b5c8) = 1, rpv_global(0x1306444) = 0, *arena<U>(BRIGHT_KEPT) = r.range(0, 3) != 0, rsr_ref(r, IC_SELF + 0xac, *arena<U>(BRIGHT_KEPT) ? brief_thing(0) : 0, 1, BRIEF_REFS), quick_link(0xa8, 0), rsr_ref(r, IC_SELF + 0xd8, r.range(0, 1) ? brief_thing(1) : 0, 0, BRIEF_REFS + 0x40), dawn_ref(AU_B + 0xb8, 1, 1);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x30, 7002269, AuUpTo<9>, AuW)}), apt_set(IC_SELF + 0x60, (uint8_t)r.range(0, 5)), ic_self(0xa4) = (U)r.range(0, 9);
    const uint8_t kind = *arena<uint8_t>(IC_SELF + 0x60);
    *arena<U>(thing + 0x9c) = *arena<U>(AU_A + 0xcc), *arena<U>(thing + 0xac) = (U)r.range(0, 1), *arena<U>(thing + 0xa8) = ic_self(0xa4) - (kind == 2 ? 2 : kind == 5 ? 1 : 0), *arena<U>(thing + 0xa0) = *arena<uint8_t>(IC_SELF + 0x88), *arena<U>(thing + 0xa4) = *arena<uint8_t>(IC_SELF + 0x89);
    if (r.range(0, 1)) *arena<U>(thing + (const U[]){0x9c, 0xa0, 0xa4, 0xa8}[r.range(0, 3)]) += (U)r.range(1, 2);
}
static void dawn_item(Rng &r) { brief_fresh(r), rpv_global(0x1310f90) = 1, rsr_ref(r, IC_SELF - 0x28, brief_thing(0), 1, BRIEF_REFS), ic_self(-0x14) = ic_p(AU_A), rpq_table(BRIEF_THINGS + 0x40, swift_table(0), {AUV(0, 7002270, BrightFew, AuW)}), rpq_table(BRIEF_THINGS + 0x44, swift_table(1), {{8, (void *)&due_name<0x7002271>}}); }
static void dawn_buttons(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce600) = 1, rpv_global(0x1341408) = ic_p(AU_A), *arena<U>(AU_A + 0xc) = ic_p(AU_B), *arena<U>(AU_A + 0x10) = (U)r.range(0, 6), ic_self(0x110) = wordy_any(), ic_self(0xe4) = r.range(0, 5) ? ic_p(AU_C) : 0, *arena<U>(AU_C + 0xf4) = r.range(0, 5) ? ic_p(AU_C) : 0, *arena<U>(AU_D + 0x54) = ic_p(BRIGHT_MORE), ic_self(0x124) = (U)r.range(0, 4), ic_self(0x120) = ic_p(BRIGHT_KEPT);
    for (U at : {0x10f0d94, 0x10f0d9c, 0x10f0da8}) rpv_global(at) = r.next();
    for (U k = 0; k < 8; k++) *arena<U>(AU_B + k * 4) = brief_thing(k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0xe4) = wordy_any(), *arena<U>(BRIEF_THINGS + k * 0x200 + 0xe8) = r.range(0, 1) ? brief_thing((U)r.range(0, 7)) : 0, *arena<U>(BRIEF_THINGS + k * 0x200 + 0xf0) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<U>(BRIGHT_KEPT + k * 4) = brief_thing(k), swift_ref(r, BRIGHT_MORE + k * 0x1c, 0x14, brief_thing(4 + k), 1, k);
}
static U __fastcall dawn_opened(U self, U **path) { return h6_note<0xbdae70>(self), re_note_bytes(0xbdae70, *path), dev_next(); }
static void dawn_file(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(); }
static void dawn_waits(Rng &r) {
    brief_fresh(r), rpv_global(0x130654c) = 0, ic_self(0x48) = (U)r.range(0, 4), ic_self(0x60) = ic_p(AU_B);
    for (U k = 0; k < 4; k++) rsr_ref(r, AU_B + k * 0x14 + 4, brief_thing(k), 0, BRIEF_REFS + k * 0x40), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x190) = r.range(0, 3) ? 0x10 : 0xf, *arena<U>(BRIEF_THINGS + k * 0x200 + 0x194) = (U)(r.range(0, 3) ? 6 : r.range(5, 7));
}
static void __fastcall dawn_pops(U it) { h6_note<0x72d2d0>(it), ic_self(0x44) = *(U *)(uintptr_t)ic_self(0x44); }
static void dawn_path_ends(Rng &r) {
    const U many = (U)r.range(0, 3);
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x1310f90, 1, 0xbc, 0), quick_link(0xa8, 0), ic_self(0xc4) = r.range(0, 1) ? ic_p(AU_C) : 0, apt_linked(IC_SELF + 0x78), ic_self(0x44) = ic_p(AU_A);
    for (U k = 0; k <= many; k++) *arena<U>(AU_A + k * 0x10) = k < many ? ic_p(AU_A + (k + 1) * 0x10) : 0;
}
static void dawn_effect(Rng &r) { brief_fresh(r), due_of(r, AU_A, 0x13ce628, 1, 0xd0, 0), ic_self(0x50) = r.range(0, 2) ? 0 : ic_p(AU_A), ic_self(0x4c) *= (U)r.range(0, 1), ic_self(0x48) *= (U)(r.range(0, 2) != 0); }
static void dawn_solid(Rng &r) { brief_fresh(r), rpv_global(0x13d0db8) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {AUV(0xb0, 7002272, AuAny, AuW, AuW, AuW), AUV(0xac, 7002273, AuAny, AuW, AuW, AuW)}); for (U at : {0x13d0e04, 0x13d0e34, 0x12f958c}) rpv_global(at) = r.next(); }
static void dawn_scenery(Rng &r) { bright_maker(r, 0x130bb28), nt_handles(), rpv_global(0x10ec9f0) = r.next(); }
static U __thiscall dawn_way_made(const U *plan, const U *where, U other) { h6_note<0xaabc60>(0, plan[0], plan[1] & 0xff, plan[2], plan[3] & 0xff, plan[4], plan[6], plan[7], where[2], where[8], other); return dev_next() % 5 ? ic_p(AU_C) : 0; }
static U __thiscall dawn_way_over(U way, const U *where) { return h6_note<0xac6d70>(way, where[2], where[8]), dev_next(); }
static void dawn_edge(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x13cdfe4) = r.next(), ic_self(0x7c) = (const U[]){0, 1, 2, 3, 4, 5, 8, 9}[r.range(0, 7)]; }
static void dawn_off(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f537c, 1, 0x250, 0), *arena<U>(0x60) = r.range(0, 2) ? brief_thing(0) : 0, quick_link(0x23c, 0), ic_self(0x60) = (const U[]){8, 0x11, 0x38, 0x10, 0x39}[r.range(0, 4)], rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002274, AuAny, AuW, AuW)}); }
static void dawn_head(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = (U)r.range(0, 2), arena<U>(0x60)[1] = r.range(0, 9) ? ic_p(IC_SELF) : 0, ic_self(0x104) = (U)r.range(0, 1), ic_self(0x100) = (U)r.range(1, 2), au_floats(r, AU_A, AU_A + 0x40, 9), au_floats(r, IC_SELF + 0xa8, IC_SELF + 0xbc, 9); }
static void dawn_seen(Rng &r) {
    brief_fresh(r), rpv_global(0x1103b6c) = ic_p(AU_A), *arena<float>(AU_A + 0x180) = r.real(0, 1), rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(AU_B) : 0, *arena<U>(AU_B + 0x48) = r.range(0, 1) ? ic_p(AU_D) : 0, *arena<float>(AU_D + 0x188) = r.real(0, 9), *arena<float>(AU_B + 0x388) = r.real(0, 9), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = ic_p(BRIGHT_OUT + 0x20), apt_byte(r, IC_SELF + 0xe0 + 0x1a7, 1), au_floats(r, BRIGHT_OUT + 0x20, BRIGHT_OUT + 0x2c, 9);
    ic_self(0xe0 + 0x1a4) &= r.range(0, 1) ? 0xff000000 : ~0u;
}
static void dawn_sweeps(Rng &r) { brief_fresh(r), rpv_global(0x12f51b4) = 0, ic_self(0x194) = (U)r.range(-1, 17), ic_self(0x308) = (U)r.range(-1, 11), rsr_ref(r, IC_SELF + 0x1c0, brief_often(r) ? brief_thing(0) : 0, 0, BRIEF_REFS), *arena<U>(BRIGHT_KEPT) = r.range(0, 4) ? ic_p(AU_A) : 0, rpq_table(IC_SELF, swift_table(0), {AUV(0x140, 7002275, AuAny, AuW, AuW, AuW)}), rpq_table(AU_A, swift_table(3), {AUV(0x64, 7002276, AuAny, AuW)}); }
static void dawn_beside_found(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130b540) = 1, arena<U>(0x60)[0] = (U)r.range(0, 3), arena<U>(0x60)[1] = (U)r.range(0, 3), arena<U>(0x60)[2] = ic_p(AU_A), arena<U>(0x60)[3] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    U k = 0;
    for (U of : {(U)IC_SELF, (U)BRIEF_THINGS, (U)BRIEF_THINGS + 0x200}) for (U i = 0; i < 4; i++) swift_ref(r, of, 0x6c + i * 0x1c + 0x14, brief_often(r) ? brief_thing(i % 2) : 0, 1, k++);
}
static void dawn_mate(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x13d0188, 1, 0xf4, 0), ic_self(0x180) = (U)r.range(0, 1), *arena<U>(AU_A + 0x74) = ic_p(AU_B), dawn_ref(IC_SELF + 0x190, 0, 0);
    for (U k = 0; k < 2; k++) {
        U *const all = arena<U>(AU_B + k * 0xb8 + 0x20);
        all[0xd] = ic_p(AU_C + k * 0x40), all[0xe] = (U)r.range(-1, 4);
        for (U i = 0; i < 4; i++) *arena<U>(AU_C + k * 0x40 + i * 8 + 4) = (U)r.range(0, 1);
    }
}
static void dawn_pool(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x130654c) = 0, ic_self(0x48) = (U)r.range(1, 3), rsr_ref(r, IC_SELF + 0x50, brief_thing(0), 0, BRIEF_REFS), *arena<U>(BRIEF_REFS + 0x20) = ic_p(0x1c100), dawn_ref(IC_SELF + 0x84, 0, 0), dawn_ref(IC_SELF + 0x98, 1, 1), au_floats(r, BRIEF_THINGS + 0x80, BRIEF_THINGS + 0x8c, 99); }
static void dawn_taken(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1342768) = 1, dawn_ref(IC_SELF + 0x44, 0, 0), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = r.range(0, 1) ? ic_p(AU_D) : 0, *arena<U>(AU_A + 0x9c) = ic_p(AU_B), ic_self(0xa0) = ic_p(AU_C), *arena<U>(AU_C + 0x24) *= (U)(r.range(0, 3) != 0), ic_self(0x64) = wordy_any();
    if (r.range(0, 1)) ic_self(0xa8) = ~0u;
}
static U __thiscall dawn_wears(U self, U kept, const char *name) { return h6_note<0x7efc60>(self, kept), ra_letters(0x7efc60, name), dev_next(); }
static void dawn_uniforms(Rng &r) { bright_maker(r, 0x130ab18), rpv_global(0x130ac18) = 0, steady_family(AU_A, 0, r.range(0, 5) != 0), steady_family(AU_B, 0, r.range(0, 5) != 0), arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = r.next(), rpv_global(0x130aad8) = r.next(), rpv_global(0x1303cfc) = r.next(); }
static void dawn_animal(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(AU_A + 0x54) = ic_p(AU_B), *arena<U>(AU_B + 0x28) = ic_p(AU_C), rpv_global(0x1106c54) = r.range(0, 1) ? ic_p(AU_D) : 0, *arena<float>(AU_D + 0x48) = r.real(0, 9000), rpv_global(0x1306194) = r.range(0, 1) ? ic_p(BRIEF_THINGS) : 0, apt_byte(r, BRIEF_THINGS + 0x18a, 1), arena<U>(0x60)[0] = (U)r.range(0, 4), apt_args(r), arena<U>(0x60)[0] = (U)r.range(0, 4);
    for (U k = 1; k < 4; k++) apt_byte(r, 0x60 + k * 4, 1);
}
static void dawn_edits(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.range(0, 2) ? ic_p(AU_A) : 0; }
static void dawn_friends_read(Rng &r) { dawn_loaded(r, 0x1106db4), ic_self(0) = wordy_any(), rpq_table(AU_A + 0x30, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)}); }
static void dawn_visitor(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130654c) = 0, *arena<U>(0x60) = (U)r.range(0, 2), rsr_ref(r, IC_SELF + 0xdc, brief_often(r) ? brief_thing(0) : 0, 0, BRIEF_REFS), rpq_table(BRIEF_THINGS, swift_table(0), {{0x90, (void *)&due_name<0x7002277>}}), *arena<U>(BRIEF_THINGS + 0x278) = ic_p(AU_C), *arena<U>(BRIEF_THINGS + 0x27c) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 0x34) *= (U)(r.range(0, 4) != 0), *arena<float>(AU_C + k * 0x34 + 8) = (float)r.range(-1, 4), *arena<U>(AU_C + k * 0x34 + 0x10) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
}
static void dawn_item_named(Rng &r) {
    brief_fresh(r), rpv_global(0x12f0020) = 0, ic_self(0xa0) = ic_p(AU_C), ic_self(0x88) = ic_p(AU_A), rpv_global(0x1306194) = r.range(0, 1) ? ic_p(AU_B) : 0, *arena<U>(AU_A + 0xc) = (const U[]){0, ic_p(AU_B), ic_p(AU_D), ic_p(AU_D)}[r.range(0, 3)], steady_family(AU_B, 0, false), steady_family(AU_D, 0, r.range(0, 3) != 0), rpq_table(AU_D + 0x30, swift_table(0), {{0, (void *)&due_name<0x7002278>}});
    *arena<U>(AU_C + 0x28) |= r.range(0, 5) ? 0x10 : 0;
}
static void dawn_moved(Rng &r) { brief_fresh(r), ic_self(4) = ic_p(AU_A), *arena<U>(AU_A + 0xc) *= (U)(r.range(0, 7) != 0), ic_self(0x48) = r.range(0, 3) ? 0 : ic_p(AU_B), ic_self(0x4c) = r.range(0, 2) ? 0 : ic_p(AU_C), ic_self(0x50) = r.range(0, 3) ? ic_p(AU_D) : 0, *arena<U>(0x60) = r.range(0, 1) ? ic_p(BRIGHT_OUT) : 0; }
static void dawn_marker(Rng &r) { brief_fresh(r), rpv_global(0x1106cf8) = ic_p(AU_C), ic_self(0x7f8) = r.range(0, 7) ? (U)r.range(0, 9) : ~0u, ic_self(0x144) = (U)(r.range(0, 1) ? 3 : r.range(0, 4)), ic_self(0x65c) = r.range(0, 5) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x34) = ic_p(AU_B), due_of(r, AU_B, 0x130b5c8, 1, 0x68, 0), *arena<float>(BRIEF_THINGS + 0x124) = r.real(-9, 9), *arena<float>(IC_SELF + 0x7f4) = r.real(-9, 9); }
static void dawn_task(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13d0058) = 1, rpv_global(0x13d0120) = 0, *arena<U>(0x60) = r.range(0, 9) ? ic_p(AU_D) : 0, steady_family(AU_D, 0, r.range(0, 1) != 0), apt_byte(r, IC_SELF + 0xad, 1), ic_self(0x78) = (U)r.range(-1, 3), ic_self(0x80) = (U)r.range(0, 6), ic_self(0x7c) = ic_p(AU_A), due_list(r, AU_A, 1, 5, 0), swift_ref(r, IC_SELF, 0x98, brief_often(r) ? brief_thing(5) : 0, 1, 5), quick_link(0x84, 0), rpq_table(IC_SELF, swift_table(0), {AUV(0x28, 7002279, AuAny, AuW)});
}
static void dawn_button(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = (U)(r.range(0, 1) ? r.range(0xc, 0x13) : r.range(0, 0x13)), arena<U>(0x60)[1] = (U)r.range(-1, 3), ic_self(0x748 + arena<U>(0x60)[0] * 4) = ic_p(AU_A); }
static U __thiscall dawn_words(U *words, U **text) { return nb_note(0x834180, *text), words[0] = wordy_any(), (U)(uintptr_t)words; }
static U __thiscall dawn_word(U **words, U **word) { return nb_note(0x834540, words[0]), nb_note(0x834541, *word), --(*word)[0], *word = (U *)(uintptr_t)(dev_next() % 3 ? wordy_text("queuesign") : wordy_any()), dev_next() % 3 == 0; }
static void dawn_sign(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A + 0xc0) = r.range(0, 7) ? ic_self(4) : r.next(), *arena<U>(AU_A + 0xcc) = ic_p(AU_B), *arena<U>(AU_B + 0x48) = (U)(r.range(0, 7) ? 0x20 : r.range(0x1f, 0x21)), *arena<U>(AU_B + 0x68) = (U)r.range(-1, 3), *arena<U>(AU_B + 0x6c) = ic_p(BRIGHT_KEPT);
    for (U k = 0; k < 6; k++) *arena<U>(BRIGHT_KEPT + k * 4) = bright_letters(r);
}
static void dawn_design_name(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.next(), ic_self(0x584) = wordy_any(), rpv_global(0x12fe69c) = due_words(r); }
static void dawn_window(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[2] = r.next(); }
static U __thiscall dawn_fills(U self, U **to) { return h6_note<0x836aa0>(self), nb_note(0x836aa0, *to), --(*to)[0], *to = (U *)(uintptr_t)wordy_any(), dev_next(); }
static U __thiscall dawn_buys(U self, U **text) { return h6_note<0x620c20>(self), nb_note(0x620c20, *text), (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static void dawn_buy(Rng &r) {   // (three groups, two of them in the first)
    brief_fresh(r), rpv_global(0x12f57d0) = r.range(0, 1) ? ic_p(AU_C) : 0, apt_byte(r, AU_C + 4, 5);
    U node = AU_A;
    const U groups[] = {IC_SELF, BRIEF_THINGS + 0x800, BRIEF_THINGS + 0xa00};
    for (U g = 0; g < 3; g++) {
        const auto list = [&](U at, U many, auto value) {
            *arena<U>(groups[g] + at) = ic_p(node);
            for (U k = 0; k <= many; k++, node += 0x10) *arena<U>(node) = k < many ? ic_p(node + 0x10) : 0, *arena<U>(node + 8) = value(k);
        };
        list(0x130, (U)r.range(0, 2), [&](U k) { return brief_thing((g + k) % 4); }), list(0x148, g ? 0 : (U)r.range(0, 2), [&](U k) { return *arena<U>(AU_D + k * 4) = ic_p(groups[1 + k]), ic_p(AU_D + k * 4); });
    }
    for (U k = 0; k < 4; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x198) *= (U)r.range(0, 1);
}
static U *__fastcall dawn_key(U *to, U lock) { return dev_note(0xbcde60, lock), to[0] = dev_next(), to[1] = dev_next(), to; }
static U __thiscall dawn_locks(U *self, U one, U two) { return dev_note(0xbcdf40, one), dev_note(0xbcdf40, two), self[0] = dev_next(), (U)(uintptr_t)self; }
static void dawn_copies(Rng &r) { brief_fresh(r), rpv_global(0x13e33ac) = r.next(), arena<U>(0x60)[0] = bright_letters(r), arena<U>(0x60)[1] = bright_letters(r); }
static void dawn_track(Rng &r) { brief_fresh(r), ic_self(0xe4) = r.range(0, 1) ? ic_p(AU_A) : 0, ic_self(0xe8) = wordy_any(); }
static void dawn_fences(Rng &r) {
    brief_fresh(r), rpv_global(0x13d05fc) = 1, rpv_global(0x13d0634) = 2, ic_self(0x64) = (U)r.range(0, 2), ic_self(0x68) = (U)r.range(0, 2), ic_self(0x6c) = ic_p(AU_A), ic_self(0x74) = ic_p(AU_B);
    for (U k = 0; k < 2; k++) swift_ref(r, AU_B + k * 0xb8, 0x18, brief_often(r) ? brief_thing(4) : 0, 1, k), swift_ref(r, AU_B + k * 0xb8, 0x70, brief_thing(k), 2, 2 + k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0x1c, 7002280, AuAny, AuW)});
    for (U k = 0; k < 4; k++) {
        const U at = AU_A + k * 0x18;
        *arena<U>(at) = (U)r.range(-1, 1), *arena<U>(at + 0xc) = ic_p(AU_C), *arena<U>(AU_C + k * 4) = ic_p(AU_D + k * 0x40), *arena<U>(AU_D + k * 0x40 + 0x30) = brief_thing(5 + k % 3), au_floats(r, BRIEF_THINGS + (5 + k % 3) * 0x200 + 0x90, BRIEF_THINGS + (5 + k % 3) * 0x200 + 0x9c, 99);
        for (U i = 0; i < 4; i++) apt_set(at + 8 + i, (uint8_t)((r.next() & 0xe3) | (r.range(0, 3) ? r.range(0, 7) * 4 : 4)));
    }
}
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_two = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; };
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
        au_tests({
            {0x5359d0, dawn_queue, says_two, {AU(532dc0, AuAt<AU_D + 0x100>, AuW, AuW), AU(557bb0, AuAt<AU_B>, AuW), AU(4712b0, AuMaybe<AU_D + 0x120>, AuW), AU(758b10, DawnEither<AU_D + 0x140, AU_D + 0x150>, AuW), AU(557b70, AuMaybe<AU_D + 0x160>, AuW), paths, AU(71b370, AuMaybe<AU_D>, AuW, AuIn<3>, AuW), AU(7291a0, DawnEither<AU_D + 0x160, AU_D + 0x170>, AuW)}, {0x1309020, 0x13063a0}, 4000},
            {0x8175a0, dawn_tile, given, {AU(816100, AuAny, AuW, AuW), AU(81f040, AuMaybe<AU_B>, AuW), handle, unlinked, side_kept, any, chance, AU(8211f0, AuNo, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x130b540}, 1000},
            {0xcae420, dawn_path, writes_of, wordy_texts({{0xcadf80, (void *)dawn_beside}, AU(cad810, AuUpTo<2>, AuW), {0xc03a80, (void *)glad_folder}, {0x438960, (void *)mild_whole_path}, {0xcae150, (void *)dawn_tidy}}), {}, 500},
            {0x9dbb10, dawn_costs, nothing, wordy_texts({AUF(9d9c40, AuUpTo<1000>, AuW, AuW), AUC(6c1da0, AuAny), money, room, AU(659c70, AuAny, AuW)}), {0x1305dd8, 0x12f8af0, 0x12fb170}, 2000},
            {0x741740, dawn_vet, answers, {AU(741280, AuAt<AU_A>, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), handle, let_go, AU(b88300, AuAny, AuW, AuW)}, {}, 300},
            {0x820740, dawn_tiles, nothing, {handle, let_go, unlinked, side_kept, side_of}, {0x130b508, 0x130b514, 0x130b504, 0x130b51c, 0x130b520}, 4000},
            {0xc66730, dawn_value, given, wordy_texts({is_there, {0xc5dae0, (void *)dawn_letters}}), {0x13e6d00, 0x13e6d08}, 1000},
            {0xc33730, dawn_line, answers_three, wordy_texts({alloc, {0xc6ac40, (void *)&dawn_told<0xc6ac40>}, empty, column, {0xc686c0, (void *)&dawn_told<0xc686c0, U, U, U, U>}}), {}, 1000},
            {0x77d970, dawn_near, nothing, {{0xbcdfc0, (void *)re_alloc}, any, AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), known, AU(71b370, AuAny, AuW, AuIn<3>, AuX), handle, unlinked, {0x75ae10, (void *)&auc_assigned<0x75ae10>}}, {0x12f4c64, 0x130654c, 0x130625c}, 2000},
            {0x98bf10, dawn_shot, nothing, {turned, along, AU(98bc80, AuAny, AuW), AU(503930, AuAny, AuW)}, {0x10f0cdc}, 1000},
            {0x98c090, dawn_shot, nothing, {turned, along, AU(98bc80, AuAny, AuW), AU(5039f0, AuAny, AuW)}, {0x10f0cdc}, 1000},
            {0x4c8cc0, dawn_page_ends, nothing, {unlistened, AU(63a030, AuAny, AuW)}, {}, 500},
            {0xb04200, dawn_dart, answers_of, wordy_texts(with(with(makers, streams), {AU(4b4740, AuAny, AuW), AU(cd7bb0, AuAny, AuW), AU(bdbd90, AuAny, AuW), AU(bd1550, AuAny, AuW), no_handle, {0x44e2a0, (void *)&bright_ref<0x44e2a0>}, AU(bd14e0, AuAny, AuW, AuW), ref_gone, AU(86d3a0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(86d130, AuAny, AuW, AuW), AU(860320, AuAny, AuW, AuW), AU(861050, AuAny, AuW, AuW)})), {0x10ec9e4, 0x13ce694, 0x10ec9f8, 0x13ce688}, 500},
            {0xa4bb00, dawn_size, given, wordy_texts({AU(6b0990, AuAny, AuW), AU(a452e0, AuAny, AuW, AuOut<2>), {0xbe7450, (void *)dawn_fitted}, AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), {0xa4b8f0, (void *)&dawn_told<0xa4b8f0, float>}}), {0x1342900}, 1000},
            {0x682a20, dawn_drag, nothing, {AU(680a40, AuAny, AuW, AuW), AU(6afc20, AuAny, AuW), AU(6b36d0, AuAny, AuW), unlistened, AU(6b0ea0, AuAny, AuW)}, {0xf26350, 0x12f8404, 0x12f83f0}, 500},
            {0xa03ef0, dawn_show, answers_of, wordy_texts(with(joins, {loads, unlinked})), {0x1341dc4}, 500},
            {0x4659b0, dawn_search, nothing, {alloc, AU(463ca0, AuFirst, AuW, AuW, AuW, AuW, AuW), handle, unlinked, {0x460200, (void *)&auc_assigned<0x460200>}, known}, {0x1106e6c}, 300},
            {0x523910, dawn_thrust, given, {AU(51e5d0, AuAny, AuW, AuW, AuW), AU(511470, AuAny, AuW)}, {0x12f537c, 0x12f539c}, 1000},
            {0x4ce9b0, dawn_seat, writes_of, wordy_texts({AU(5a7300, AuAny, AuW, AuW), AU(561240, AuAt<AU_B>, AuW, AuW), AU(5aa810, AuUpTo<2>, AuW)}), {0x12f5544, 0x1303284, 0x13002b8, 0x12fae98, 0x12fc2f4, 0x13000f8}, 3000},
            {0x811860, dawn_mask, answers, wordy_texts({{0xddcf99, (void *)&bright_called<0xddcf99, U, U, U, U, U>}, lookup, AU(80df00, AuAny, AuW)}), {0x13d0e04}, 300},
            {0x456aa0, dawn_friends, nothing, wordy_texts(with(joins, {{0x4564d0, (void *)dawn_saved}, known, AU(4569e0, AuAny, AuW, AuW), {0x805700, (void *)dawn_handle}, {0x804d50, (void *)mild_written}, AU(456980, AuAny, AuW)})), {}, 300},
            {0x59dc60, dawn_piece, answers_of, {alloc, AU(5e1750, AuFirst, AuW, AuW, AuW, AuW), AU(5d7b10, AuAny, AuW, AuW), AU(5d49d0, DawnHalf<AU_B>, AuW), AU(5d4a90, DawnHalf<AU_B>, AuW), AU(5d7c70, AuAny, AuW, AuW), AU(5d7bc0, AuAny, AuW, AuW), handle, unlinked, {0x560f00, (void *)&auc_assigned<0x560f00>}}, {0x12f5638}, 1000},
            {0x51e5d0, dawn_jets, given_two, {{0x51b590, (void *)dawn_jet}, {0x950e10, (void *)dawn_effect_made}, AU(94ddd0, AuAny, AuW, AuW, AuIn<3>)}, {0x133a380}, 2000},
            {0x72ed10, dawn_path_shown, nothing, {paths, {0x71ec30, (void *)dawn_design}, known, AU(72caf0, AuAny, AuW), AU(7291a0, AuAt<AU_C>, AuW), AU(736010, AuAt<AU_D>, AuW), AU(71bb40, AuMaybe<AU_B>, AuW, AuW, AuW, AuB), handle, let_go, AU(82fb30, AuAny, AuW, AuW, AuIn<3>), AU(72e7c0, AuAny, AuW, AuW)}, {0x130b5c8, 0x1306444}, 4000},
            {0x870010, dawn_item, nothing, wordy_texts(with(joins, {{0x6bef60, (void *)&dawn_from<0x6bef60>}, {0x6ae070, (void *)&keen_told<0x6ae070>}, {0x41bea0, (void *)&keen_told<0x41bea0>}})), {0x1310f90}, 1000},
            {0x9ab8b0, dawn_buttons, nothing, wordy_texts(with(joins, {same, number, AU(6ad0b0, AuAny, AuW, AuW), AU(98a670, AuMaybe<AU_D>, AuW), AU(981700, AuUpTo<2>, AuW)})), {0x13ce600, 0x1341408, 0x10f0d94, 0x10f0d9c, 0x10f0da8}, 2000},
            {0xb32e20, dawn_file, answers_of, wordy_texts({narrow, AUC(496040, AuAny), {0x496610, (void *)re_file}, {0xbdae70, (void *)dawn_opened}}), {}, 300},
            {0x87f7b0, dawn_file, answers_of, wordy_texts({narrow, AUC(496040, AuAny), {0x496610, (void *)re_file}, {0xbdae70, (void *)dawn_opened}}), {}, 300},
            {0x774060, dawn_waits, answers, {any}, {0x130654c}, 1000},
            {0x736860, dawn_path_ends, nothing, wordy_texts({AU(86a0d0, AuAny, AuW), AU(880f60, AuAny, AuW), no_handle, let_go, {0x72d2d0, (void *)dawn_pops}, gone, unlistened, AU(736510, AuAny, AuW)}), {0x1310f90}, 1000},
            {0x98b850, dawn_effect, answers, {alloc, AU(af6480, AuFirst, AuW, AuW), AUF(af6050, AuAny, AuW, AuB), AU(ad95a0, AuFirst, AuW, AuW), AU(adb340, AuAny, AuW), AUF(adfed0, AuAny, AuW, AuB), AU(9d50c0, AuFirst, AuW, AuW, AuW, AuW), AU(9d58d0, AuAny, AuW, AuW)}, {0x13ce628}, 1000},
            {0x4823c0, dawn_solid, nothing, wordy_texts({lookup}), {0x13d0db8, 0x13d0e04, 0x13d0e34, 0x12f958c}, 300},
            {0x840900, dawn_scenery, answers_of, with(makers, {{0x488290, (void *)&wall_sorts}, AU(8fb150, AuAny, AuW), AU(441030, AuAny, AuW), no_handle}), {0x10ec9e4, 0x130bb28, 0x10ec9f0}, 300},
            {0xa98c60, dawn_edge, answers, {AU(a97710, AuAt<AU_A>, AuW), AU(a9f110, AuMaybe<AU_B>, AuW, AuW, AuW, AuW), AU(aba650, DawnMostly<-2>, AuW, AuW), {0xac6810, (void *)rpw_place_beside}, {0xaabc60, (void *)dawn_way_made}, {0xac6d70, (void *)dawn_way_over}, unlinked}, {0x13cdfe4}, 2000},
            {0x56a2e0, dawn_off, says_two, {handle, unlinked, {0x510800, (void *)&auc_assigned<0x510800>}}, {0x12f537c}, 1000},
            {0x56a1b0, dawn_off, given, {handle, unlinked, {0x510800, (void *)&auc_assigned<0x510800>}}, {0x12f537c}, 1000},
            {0x8b5cc0, dawn_head, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, void *, U))fn)(a[0], a[1], arena<void>(AU_A), 0x1234), 0u; }, {along, turned, {0xbede50, (void *)&dawn_turned<0xbede50>}}, {}, 2000},
            {0x9f6c90, dawn_seen, given_two, {AUC(a63450, AuAt<AU_B>), AU(cd6850, AuAny, AuW, AuW), along}, {0x1103b6c, 0x13429a8}, 1000},
            {0x7cf350, dawn_sweeps, nothing, {AU(7cae40, DawnSame<BRIGHT_KEPT>, AuW), AU(7cab60, AuAny, AuW)}, {0x12f51b4}, 6000},
            {0x821020, dawn_beside_found, says_four, {handle, unlinked, side_kept, side_of}, {0x130b540}, 3000},
            {0xb8d9c0, dawn_mate, nothing, wordy_texts({AU(b89570, AuYes, AuW), AUC(491140, AuAt<AU_A>), {0xb0abc0, (void *)&due_name<0xb0abc0>}, {0xb870a0, (void *)&due_name<0xb870a0>}, same, no_handle, let_go, AU(b8a850, AuAny, AuW, AuW)}), {0x13d0188}, 2000},
            {0x778b00, dawn_pool, says, {AU(81d370, AuMaybe<AU_A>, AuIn<3>, AuW, AuW), handle, let_go}, {0x130654c}, 500},
            {0xa29e80, dawn_taken, given_two, wordy_texts({alloc, handle, let_go, known, unlinked, {0x46d1b0, (void *)&auc_assigned<0x46d1b0>}, {0x46d9d0, (void *)&bright_given<0x46d9d0>}, AU(a29230, AuFirst, AuW, AuW, AuW, AuW), AU(a297d0, AuAny, AuW, AuW, AuW), {0x591170, (void *)&due_name<0x591170>}, AU(a32200, AuFloat, AuW), AU(a32320, AuFloat, AuW), AU(a32440, AuFloat, AuW)}), {0x1342768}, 2000},
            {0x7efce0, dawn_uniforms, answers_three, wordy_texts(with(with(joins, streams), {alloc, AU(800a80, AuAny, AuW, AuW, AuW, AuW), {0x8088c0, (void *)rpk_field}, {0x8087e0, (void *)rpk_put}, narrow, {0x7efc60, (void *)dawn_wears}})), {0x10ec9e4, 0x130ab18, 0x130ac18, 0x130aad8, 0x1303cfc}, 500},
            {0xb415f0, dawn_animal, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, U, U, U, U))fn)(arena<void>(AU_A), a[0], a[1], a[2], a[3]); }, wordy_texts({AU(b40000, AuFirst, AuW, AuW, AuW, AuW), handle, unlinked, {0xb368d0, (void *)&auc_assigned<0xb368d0>}, {0xb36950, (void *)&auc_assigned<0xb36950>}, AU(b34740, AuUpTo<100>, AuW), AU(b346b0, AuUpTo<100>, AuW), AU(b556f0, AuAny, AuW), AUC(444090, AuAt<AU_D>), AUC(708520, AuAt<BRIEF_THINGS>), AU(b39260, AuAny, AuW), known}), {0x1106c54, 0x1306194}, 2000},
            {0xc9c210, dawn_tile, given, wordy_texts({{0xbdf180, (void *)&h6_lookup<0xbdf180>}}), {}, 200},
            {0x9b37b0, dawn_edits, given, {AU(6a8300, AuAny, AuW, AuW), AU(6abd60, AuAny, AuW, AuW, AuW)}, {}, 300},
            {0x456200, dawn_friends_read, answers, wordy_texts(with(joins, {narrow, {0xbe45e0, (void *)spelt_is_file}, loads, unlinked, AU(455fd0, AuFirst, AuW, AuW)})), {0x1106db4}, 1000},
            {0x7897e0, dawn_visitor, given, wordy_texts(with(joins, {{0x7c8700, (void *)&due_name<0x7c8700>}, {0x41bea0, (void *)&keen_told<0x41bea0>}, {0x4d7e70, (void *)&calm_letters<0x4d7e70>}, handle, {0x49bd10, (void *)pondered_told}})), {0x130654c}, 3000},
            {0xa29b60, dawn_item_named, writes, wordy_texts(with(joins, {room, {0xa290d0, (void *)&due_name<0xa290d0>}, {0x707230, (void *)&due_name<0x707230>}, AUC(708520, AuAt<AU_B>)})), {0x12f0020, 0x1306194}, 2000},
            {0x989440, dawn_moved, says_of, {AU(82d7f0, AuAny, AuW, AuOut<16>, AuW, AuW), along, AU(9d4fc0, AuAny, AuW, AuIn<3>), {0x9d5040, (void *)&dawn_way<0x9d5040>}, {0x9885e0, (void *)&dawn_way<0x9885e0>}, {0x988500, (void *)&dawn_way<0x988500>}}, {}, 2000},
            {0x4f0f30, dawn_marker, nothing, {AU(44a690, AuAny, AuW, AuW), AU(84a3a0, AuAny, AuW, AuOut<4>, AuOutW<1>), AU(4499c0, AuAny, AuW, AuW, AuW), AU(4499e0, AuAny, AuW, AuW, AuB), AU(44b2a0, AuAny, AuW, AuW, AuW, AuIn<3>)}, {0x1106cf8, 0x130b5c8}, 2000},
            {0xb47380, dawn_task, says_of, {AU(b46850, AuAny, AuW, AuW), AU(b7a480, AuUpTo<2>, AuW), AU(b7a440, AuAny, AuW), no_handle, let_go, handle, unlinked, {0xb3a6d0, (void *)&bright_given<0xb3a6d0>}, {0xb37d60, (void *)&auc_assigned<0xb37d60>}, AU(b7aa10, AuAny, AuW, AuW)}, {0x13d0058, 0x13d0120}, 3000},
            {0x4f0c70, dawn_button, given_two, {{0x4f06b0, (void *)&calm_second<0x4f06b0>}, {0x4f07f0, (void *)&calm_second<0x4f07f0>}, {0x4f0930, (void *)&calm_second<0x4f0930>}, AU(67b4b0, AuAny, AuW, AuIn<1>, AuW), AU(67a7a0, AuAny, AuW, AuW), ref_gone, is_there, AU(6afc20, AuAny, AuW), AU(6b0990, AuAny, AuW)}, {}, 2000},
            {0x533ab0, dawn_sign, given, wordy_texts({{0x46d630, (void *)&due_name<0x46d630>}, same, {0x834180, (void *)dawn_words}, {0x834540, (void *)dawn_word}, AU(533d90, AuAny, AuW)}), {}, 3000},
            {0x686550, dawn_design_name, given, wordy_texts(with(joins, {{0x53b850, (void *)&due_name<0x53b850>}, same, AU(6afc20, AuAny, AuW), AU(6b0740, AuAny, AuW)})), {0x12fe69c}, 500},
            {0xc6af40, dawn_window, answers_three, wordy_texts({alloc, {0xc65f20, (void *)&dawn_told<0xc65f20, U>}, empty, {0xc69f90, (void *)&dawn_told<0xc69f90, U, U>}, {0xc69ab0, (void *)&dawn_told<0xc69ab0, U, U, U, U, U>}, row}), {}, 1000},
            {0x86ebb0, dawn_buy, says, wordy_texts({{0x836aa0, (void *)dawn_fills}, {0x620c20, (void *)dawn_buys}, AUC(620d30, AuAt<AU_C>)}), {0x12f57d0}, 3000},
            {0xbe5220, dawn_copies, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U))fn)(a[0], a[1]) & 0xff; }, wordy_texts({{0xbd0520, (void *)glad_no_bytes}, {0xbcde60, (void *)dawn_key}, {0xbcdf40, (void *)dawn_locks}, {0xc17bb0, (void *)&bright_two<0xc17bb0>}, AU(bcddf0, AuAny, AuW)}), {0x13e33ac}, 500},
            {0x68c770, dawn_track, nothing, wordy_texts(with(joins, {{0x685ba0, (void *)&due_name<0x685ba0>}, {0x685b70, (void *)&due_name<0x685b70>}, {0x6879a0, (void *)&due_name<0x6879a0>}, {0x68be70, (void *)&keen_told<0x68be70>}})), {}, 500},
            {0xb9c5f0, dawn_fences, nothing, {AUC(4779c0, AuAny), AU(54f610, AuAny, AuW, AuIn<3>), AU(b98870, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x13d05fc, 0x13d0634}, 3000},
        });
    }
#endif
