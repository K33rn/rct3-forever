// Twenty-five more functions that ask what a thing refers to: people, pools and pieces ended, Windows' devices, fields to change made (forever/src/rewrite/repeats_zzzzj.cpp).
#if EQUIV_PART == 1
struct AuFails { typedef U T; static U out(U) { return dev_next() % 6 ? dev_next() >> 1 : dev_next() | 0x80000000; } };   // (as Windows says it: below nothing now and then)
template <U AT, class R, class... A> static typename R::T __stdcall heath_com(U self, au_u<A>... a) { AuW::in<AT>(self), (A::template in<AT>(a), ...); return R::out(self); }
#define HEATH_COM(slot, at, r, ...) {slot, (void *)&heath_com<0x##at, r, ##__VA_ARGS__>}
static void heath_words(Rng &r) { for (U k = 0; k < 6; k++) arena<U>(0x60)[k] = r.next(); }
static U heath_letters(Rng &r, U at) { return due_letters(at, re_one_of(RE_WORDS)), r.range(0, 3) ? ic_p(at) : 0; }
static void heath_linked(Rng &r, U at, U id, U part, U k) { rpv_global(id) = 0, swift_ref(r, at, 0x14, part, 0, k), quick_link(at - IC_SELF, k); }
// parts loaded
static U __fastcall heath_read(U **name, U none, U a, U b) { return nb_note(0x802330, *name), dev_note(0x802330, none), dev_note(0x802330, a), dev_note(0x802330, b), dev_next() % 6; }
static void __thiscall heath_told(U self, U *message, U *title, U a, U b) { h6_note<0x800340>(self, a, b); for (U *t : {message, title}) nb_note(0x800340, t), --t[0]; }
static void heath_loaded(Rng &r) { brief_fresh(r), *arena<U>(0x60) = wordy_any(), ic_self(8) = r.range(0, 9) ? wordy_any() : *arena<U>(0x60), rpq_table(IC_SELF, swift_table(0), {AUV(4, 7002470, AuAny, AuW, AuW, AuW, AuW)}); if (ic_self(8) == *arena<U>(0x60)) *(U *)(uintptr_t)ic_self(8) = 2; }
static U __thiscall heath_unlike(const uint8_t *how, U **one, U **other) { return dev_note(0xcd5640, how[0]), nb_note(0xcd5640, *one), nb_note(0xcd5641, *other), dev_next() % 3; }
static void heath_library(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_D), *arena<U>(AU_D) = wordy_any(), ic_self(0) = ic_p(AU_B), ic_self(4) = (U)r.range(0, 1), ic_self(0x10) = (U)r.range(0, 1), ic_self(0x18) = (U)r.range(0, 2), ic_self(0x1c) = (U)r.range(0, 5);
    for (U k = 0; k < 5; k++) *arena<U>(AU_B + k * 4) = r.range(0, 3) ? ic_p(AU_C + k * 0x44) : 0, *arena<U>(AU_C + k * 0x44 + 8) = wordy_any();
}
// people
static void heath_person(U at, U id, U n) { rpv_global(id) = n, rpq_table(at, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}); }   // (an object that is its own parts)
static void heath_news(Rng &r) {
    brief_fresh(r), nt_handles(), heath_words(r), broom_kind(0x10e00, (U)r.range(0, 4), (U)r.range(0, 4), 1), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(AU_A) : 0, rpv_global(0x12f57a4) = ic_p(AU_C), arena<U>(0x60)[4] = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
    for (U at : {AU_A, AU_B, AU_C}) heath_person(at, 0x1309020, 0);
    rpv_global(0x130ac18) = 1, apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_C + 4, 1);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 4) ? ic_p(AU_B) : 0;
}
static U __fastcall heath_gets_off(U person) {
    dev_note(0x7ce720, person);
    if (dev_next() % 2) return dev_next() & ~0xffu;
    U *const node = (U *)(uintptr_t)ic_self(0x38);
    *(U *)(uintptr_t)node[1] = node[0], ((U *)(uintptr_t)node[0])[1] = node[1];
    return dev_next() | 1;
}
static void heath_car(Rng &r) {
    brief_fresh(r), rpv_global(0x1309020) = 0, rpv_global(0x12f4e4c) = r.next(), glad_list(IC_SELF + 0x38, AU_A, (U)r.range(0, 4), AU_C, 0x20), ic_self(0x54) = ic_p(AU_B), *arena<U>(AU_B + 0xc) = r.range(0, 1) ? ic_p(AU_B + 0x40) : 0, rpq_table(AU_B + 0x40, swift_table(1), {AUV(0, 7002471, AuAny, AuW, AuW)}), ic_self(0x94) = r.range(0, 1) ? r.next() : 0;
    for (U k = 0; k < 4; k++) heath_linked(r, AU_C + k * 0x20, 0x1309020, r.range(0, 5) ? brief_thing(k) : 0, k), rpv_global(0x1309020) = 0;
    if (r.range(0, 7) == 0) *arena<U>(AU_A + 8) = 0;
    if (*arena<U>(AU_A + 8) == 0 && *arena<U>(AU_A)) *arena<U>(AU_A + 8) = ic_p(AU_C);
    for (U at : {0x80u, 0x84u, 0x88u, 0x8cu}) ic_self(at) = (U)r.range(-2, 3);
}
// windows
static void heath_radius(Rng &r) { brief_fresh(r), heath_words(r), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(AU_A) : 0, whin_object(r, 0x12f8084, AU_B), rpv_global(0x1306200) = ic_p(AU_C), *arena<U>(AU_C + 4) &= ~0xffu; }
// a shop's staff
static U __thiscall heath_seller(U shop, U sells, U many, U how) { h6_note<0x595dd0>(shop, sells, many, how); if (dev_next() % 3) broom_list(0x10a20, AU_T + 0x80, dev_next() % 4); return ic_p(AU_T); }
static U __thiscall heath_keeper(U shop, U which) { return h6_note<0x591f40>(shop, which), brief_thing(3 + which % 4); }
static void heath_staff(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(0x10800), rpv_global(0x134288c) = 0, rpv_global(0x13427cc) = 1, glad_list(IC_SELF + 0x208, AU_A, (U)r.range(0, 3), AU_C, 0x20), glad_list(IC_SELF + 0x220, AU_A + 0x80, (U)r.range(0, 3), AU_C + 0x60, 0x20), glad_list(0x10a08, AU_B, (U)r.range(0, 2), AU_D, 0x20), glad_list(0x10a20, AU_B + 0x80, (U)r.range(0, 2), AU_D + 0x40, 0x20);
    const bool all = r.range(0, 3) != 0;
    for (U k = 0; k < 8; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x58) = (U)r.range(1, 3), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x9c) = all || r.range(0, 3) ? r.next() | 1 : 0;
    for (U k = 0; k < 6; k++) swift_ref(r, AU_C + k * 0x20, 0x14, all || r.range(0, 5) ? brief_thing(k) : 0, k >= 3, k);
    if (!all && r.range(0, 2) == 0) *arena<U>(BRIEF_THINGS + (U)r.range(3, 5) * 0x200 + 0x58) = 0;
    for (U k = 0; k < 4; k++) swift_ref(r, AU_D + k * 0x20, 0x14, 0, 0, k + 6), quick_link(AU_D + k * 0x20 - IC_SELF, k);
}
// files
static U __fastcall heath_from(U **file, U **name) { return nb_note(0x803040, *file), re_note_bytes(0x803040, *name), dev_next() % 5 ? ic_p(dev_next() % 2 ? AU_B : AU_C) : 0; }
static void heath_save(Rng &r) {
    brief_fresh(r), broom_kind(0x10e00, (U)r.range(0, 3), (U)r.range(0, 3), 1), rpv_global(0x13cdf64) = 0, rpv_global(0x12f55bc) = 1, ic_self(0x154) = ic_p(AU_A), ic_self(0x158) = r.next();
    for (U at : {AU_B, AU_C}) rpq_table(at, swift_table(0), {{4, (void *)&broom_class<0x10e00>}, AUV(0, 7002472, AuAny, AuW, AuW)});
}
static void heath_completion(Rng &r) {
    brief_fresh(r), heath_words(r), apt_byte(r, 0x60, 1), ic_self(0x614) = ic_p(AU_A), *arena<U>(AU_A) = r.range(0, 2) ? r.next() : 0, apt_byte(r, AU_A + 4, 1), ic_self(0x5c4) = ic_p(AU_B), rpq_table(AU_B, swift_table(0), {AUV(0xa8, 7002473, AuAny, AuW, AuW)}), rpv_global(0x1313c88) = ic_p(AU_C), *arena<U>(AU_C + 0x20) = r.range(0, 1) ? r.next() : 0, ic_self(0x5d0) = r.range(0, 2) ? r.next() : 0, whin_object(r, 0x133a1d8, AU_D), *arena<U>(AU_T) = wordy_any();
}
static void *__cdecl heath_block(U size) { return dev_note(0xbcdfd0, size), dev_next() % 7 ? arena<void>(AU_T) : nullptr; }
static void heath_snow(Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.range(0, 1) ? ic_p(AU_A) : 0, apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_B + 4, 1), rpv_global(0x13c2a00) = ic_p(AU_B), rpv_global(0x10ec9fc) = r.next(), rpv_global(0x13429e4) = r.next(); }
static void heath_lines(Rng &r) {
    brief_fresh(r), broom_kind(0x10e00, (U)r.range(0, 3), 1, 1), broom_list(IC_SELF + 0x44, AU_A, (U)r.range(0, 4)), rpv_global(0x1342768) = 0, *arena<U>(0x60) = ic_p(BRIGHT_OUT);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + 8 + k * 0x10) = ic_p(AU_C + k * 8), *arena<U>(AU_C + k * 8 + 4) = ic_p(AU_D + k * 0x10), *arena<U>(AU_D + k * 0x10 + 0xc) = r.range(0, 5) ? ic_p(AU_B + k * 0x40) : 0, rpq_table(AU_B + k * 0x40, swift_table(0), {{4, (void *)&broom_class<0x10e00>}});
}
// a track's neighbours
static U __fastcall heath_ride(U place) { return dev_note(0x849cc0, place), brief_thing(dev_next() % 3 == 0); }
static void heath_neighbour(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), a[0] = ic_p(AU_B), a[1] = (U)r.range(-1, 8), a[2] = a[1] + (U)r.range(-1, 4), rpq_table(AU_B + 0x40, swift_table(0), {AUV(0x94, 7002474, AuMaybe<AU_C>, AuW)}), *arena<U>(AU_C + 0x10) = r.range(0, 2) ? (U)r.range(0, 15) : 3, *arena<U>(AU_C + 0x64) = (U)r.range(6, 9), rpv_global(0x12f54e0) = 0, ic_self(0xb8) = r.range(0, 5) ? ic_p(AU_D) : 0, swift_ref(r, AU_D, 0x374, r.range(0, 9) ? brief_thing(0) : 0, 0, 0);
    ic_self(0x100) = r.range(0, 1) ? 0 : (U)r.range(0, 3), ic_self(0xc4) = r.range(0, 9) ? r.next() : a[0], ic_self(0xd4) = r.range(0, 2) ? a[1] + (U)r.range(-7, 2) : (U)r.range(-1, 9), ic_self(0xd8) = r.range(0, 2) ? a[2] + (U)r.range(-1, 1) : (U)r.range(-1, 9);
}
// pictures
static U __stdcall heath_size(U wide, U high) { return dev_note(0x45e430, wide), dev_note(0x45e430, high), dev_next() % 7; }
static void __thiscall heath_more_rows(U *rows, U many) { h6_note<0x463060>((U)(uintptr_t)rows, many), ((U *)(uintptr_t)rows[0])[(many - 1) * 8] = (U)(uintptr_t)re_text("was"), rows[1] = many; }
static void __thiscall heath_more_words(U *all, U many) { h6_note<0x417c20>((U)(uintptr_t)all, many), all[1] = many; }
static void heath_picture_of(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = (U)r.range(-1, 3), rpv_global(0x1106e38) = ic_p(AU_A), *arena<U>(AU_A + 0x14) = ic_p(AU_B), *arena<U>(AU_A + 0x18) = 3, *arena<U>(AU_A + 0x1c) = ic_p(AU_C + 0x180), rpv_global(0x12f8194) = r.range(0, 1) ? r.next() : 0, ic_self(4) = ic_p(0x10900), ic_self(8) = (U)r.range(0, 3), ic_self(0xc) = ic_p(AU_D), ic_self(0x10) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 4) = ic_p(AU_C + k * 0x80), *arena<U>(AU_C + k * 0x80) = wordy_any(), *arena<U>(AU_C + k * 0x80 + 4) = (U)r.range(3, 9), *arena<U>(AU_C + k * 0x80 + 0x30) = r.range(0, 2) ? (U)r.range(0, 1) : 2, apt_byte(r, AU_C + k * 0x80 + 0x35, 1), *arena<U>(0x10900 + k * 0x20) = wordy_any(), *arena<U>(AU_D + k * 4) = (U)r.range(-1, 3);
}
// fields
static U __thiscall heath_opens(U room, U **title, U inside, U opens, U **changes, U much, const U *size, U a, U b, U colour, U c) {
    return h6_note<0xc6c530>(room, inside, opens, much, size[0], size[1]), h6_note<0xc6c531>(0, a, b, colour, c), nb_note(0xc6c530, *title), dev_note(0xc6c530, (*changes)[0]), dev_note(0xc6c530, (*changes)[1]), ++(*changes)[1], room;
}
static void heath_fields(Rng &r) { brief_fresh(r), heath_words(r), arena<U>(0x60)[0] = heath_letters(r, AU_A), rpv_global(0x10f3434) = r.next(); }
static void heath_switch(Rng &r) { heath_fields(r), arena<U>(0x60)[2] = ic_p(AU_B), apt_byte(r, AU_B, 1); }
// what an avatar has on
static U *__thiscall heath_picture_for(U wardrobe, U *ref, U its) { return h6_note<0x7bd4a0>(wardrobe, its), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
static void heath_outfit(Rng &r) {
    static const U KINDS[] = {3, 7, 0};
    brief_fresh(r), nt_handles(), arena<U>(0x60)[0] = KINDS[r.range(0, 2)], arena<U>(0x60)[1] = r.next(), apt_byte(r, IC_SELF + 0xe49, 1), whin_object(r, 0x13070cc, AU_B), rpv_global(0x1306530) = r.next(), rpv_global(0x130abd8) = r.next(), *arena<U>(AU_A + 0xc) = (U)r.range(0, 5), *arena<U>(AU_A + 0x10) = ic_p(AU_C);
    for (U k = 0; k < 5; k++) auc_link(IC_SELF + 0xe54 + k * 0x1c, 0x100 + k * 0x20), rpq_table(IC_SELF + 0xe54 + k * 0x1c, swift_table(0), {AUV(0, 7002475, AuAny, AuW)}), ic_self(0xe58 + k * 0x1c) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 1) ? r.next() : 0;
}
static void heath_listed(Rng &r) { brief_fresh(r), rpv_global(0x130b464) = ic_p(AU_A), *arena<U>(AU_A + 4) = (U)r.range(0, 99), *arena<U>(AU_A + 0x10) = (U)r.range(0, 99), ic_self(0x74) = wordy_any(); }
// a stable
static U __fastcall heath_mount(U object) { return dev_note(0x46c0a0, object), brief_thing(dev_next() % 3); }
static void heath_stable(Rng &r) {
    static const U HOW[] = {0, 0x40, 0x60, 0x20, 0x40};
    brief_fresh(r), nt_handles(), broom_kind(0x10e00, (U)r.range(0, 5), 1, 1), rpv_global(0x1342768) = 0, due_of(r, IC_SELF, 0x1309020, 1, 0x118, 5), ic_self(0x40) = (U)r.range(0, 7);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 5) ? ic_p(AU_B + k * 0x40) : 0, rpq_table(AU_B + k * 0x40, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), *arena<U>(AU_B + k * 0x40 + 0xa0) = ic_p(AU_D + k * 0x40), *arena<U>(AU_D + k * 0x40 + 0x28) = HOW[r.range(0, 4)] | (r.next() & ~0x60u), *arena<U>(BRIEF_THINGS + k * 0x200 + 0xa0) = ic_p(AU_D + 0x100 + k * 0x40), *arena<U>(AU_D + 0x130 + k * 0x40) = 1u << r.range(0, 3) | (U)r.range(0, 1) << 3, swift_ref(r, BRIEF_THINGS + k * 0x200, 0x7c, r.range(0, 5) ? brief_thing(4) : 0, 0, k);
    for (U k = 0; k < 7; k++) auc_link(IC_SELF + 0x5c + k * 0x14, 0x1c400 + k * 0x20), rpq_table(IC_SELF + 0x5c + k * 0x14, swift_table(1), {AUV(0, 7002476, AuAny, AuW)}), ic_self(0x60 + k * 0x14) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), rpv_global(0x10ef8d4 + k * 4) = r.next();
}
// Windows' devices
static void heath_screen(Rng &r) {
    brief_fresh(r), heath_words(r), arena<U>(0x60)[1] = ic_p(AU_B), arena<U>(0x60)[2] = ic_p(AU_C), rpv_global(0x13d0db8) = r.next();
    rpq_table(AU_B, 0x10a00, {HEATH_COM(0x1c, 7002477, AuAny, AuW), HEATH_COM(0x24, 7002478, AuAny, AuW), HEATH_COM(0x1d8, 7002479, AuUpTo<2>, AuW, AuW), HEATH_COM(0xc0, 7002480, AuAny, AuW)});
}
static U __stdcall heath_makes(U self, const U *which, U *to, U none) { dev_note(0x7002481, self); for (U k = 0; k < 4; k++) dev_note(0x7002481, which[k]); return dev_note(0x7002481, none), *to = ic_p(AU_C), AuFails::out(0); }
static void heath_device(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A);
    const U kind = r.range(0, 9) ? (U)r.range(0x12, 0x18) : (U)r.range(0x10, 0x1a);
    *arena<U>(AU_A + 0x24) = (r.next() & ~0xffu) | kind, rpv_global(0x10f2ec4) = (r.next() & ~0xffu) | (U)(r.range(0, 5) != 0), ic_self(0x124) = ic_p(AU_B), ic_self(0x128) = (U)r.range(0, 4), ic_self(0x164) = (U)r.range(0, 5), ic_self(0x13c) = r.range(0, 4) ? 0 : r.next(), ic_self(0x140) = r.range(0, 4) ? 0 : r.next();
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + 4 + k * 4) = *(const U *)(uintptr_t)((kind == 0x12 ? 0x1042574 : 0x1042564) + k * 4);
    if (r.range(0, 9) == 0) *arena<U>(AU_A + 4 + (U)r.range(0, 3) * 4) = r.next();
    rpq_table(AU_B, swift_table(0), {{0xc, (void *)heath_makes}}), rpq_table(AU_C, swift_table(1), {HEATH_COM(8, 7002482, AuAny), HEATH_COM(0x18, 7002483, AuFails, AuW, AuIn<5>), HEATH_COM(0x2c, 7002484, AuFails, AuW), HEATH_COM(0x34, 7002485, AuFails, AuW, AuW)});
}
// things ended
static void heath_animal(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1106d0c) = ic_p(AU_A), rpv_global(0x1106d10) = (U)r.range(-1, 4), ic_self(0x158) = r.range(0, 1) ? r.next() : 0, ic_self(0x1a4) = r.range(0, 1) ? r.next() : 0;
    for (U k = 0; k < 4; k++) if (r.range(0, 2) == 0) *arena<U>(AU_A + k * 4) = ic_p(IC_SELF);
    rpq_table(AU_B, swift_table(2), {AUV(0, 7002486, AuAny, AuW, AuW), AUV(4, 7002487, AuAny, AuW, AuW)}), rpq_table(BRIEF_THINGS, swift_table(3), {AUV(0, 7002488, AuAny, AuW, AuW)}), ic_self(0x1a8) = r.range(0, 1) ? ic_p(AU_B) : 0, ic_self(0x164) = r.range(0, 1) ? ic_p(AU_B) : 0;
    rpv_global(0x13ce9d0) = 0, heath_linked(r, IC_SELF + 0x64, 0x13ce9d0, r.range(0, 2) ? brief_thing(0) : 0, 0), rpv_global(0x13ce9d0) = 0, auc_link(IC_SELF + 0x80, 0x120), auc_link(IC_SELF + 0x48, 0x140);
}
static void heath_ride_ends(Rng &r) {
    brief_fresh(r), nt_handles(), auc_link(IC_SELF + 0x418, 0x120), auc_link(IC_SELF + 0x3ac, 0x140), ic_self(0x3a4) = wordy_any(), ic_self(0x3a0) = wordy_any(), ic_self(0x3d4) = (U)r.range(-2, 3), apt_byte(r, IC_SELF + 0x2c, 1), whin_object(r, 0x12f523c, AU_A), ic_self(0x410) = (U)r.range(-1, 3), rpq_table(AU_B, swift_table(0), {AUV(0, 7002489, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) ic_self(0x404 + k * 4) = r.range(0, 1) ? ic_p(AU_B) : 0;
    for (U at : {0x450u, 0x3f8u, 0x3f0u, 0x3c8u, 0x398u, 0x38cu, 0x384u, 0x37cu, 0x374u, 0x36cu, 0x364u, 0x358u}) ic_self(at) = r.range(0, 1) ? r.next() : 0;
    ic_self(0x410) = (U)r.range(0, 3);
}
static void __thiscall heath_looks(U self, const U *was, const U *is) { h6_note<0x9761b0>(self); for (const U *all : {was, is}) for (U k = 0; k < 6; k++) dev_note(0x9761b0, all[k]); }
// names
static U __thiscall heath_texture(U all, U **name) { return h6_note<0xbdf160>(all), re_note_bytes(0xbdf160, *name), dev_next() % 4 ? dev_next() : 0; }
static void heath_textures(Rng &r) {
    static const char *const NAMES[] = {"Grass:txs", "a:txs", ":txs", "txs", "", "Grass:tys", "Grass.txs", "Grass:txt", "Sad:a:txs", "Grass:sxs"};
    brief_fresh(r), heath_words(r), due_letters(AU_A, NAMES[r.range(0, 2) ? r.range(0, 2) : r.range(0, 9)]), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = r.range(0, 1) ? r.next() : 0, arena<U>(0x60)[2] = r.range(0, 1) ? ic_p(AU_B) : 0, ic_self(0x24) = r.range(0, 1) ? r.next() : 0, rpv_global(0x13d0e04) = r.range(0, 5) ? r.next() : 0;
}
static U __fastcall heath_nearest(U **track, U **vehicle) { return nb_note(0xa3efe0, *track), nb_note(0xa3efe1, *vehicle), dev_next(); }
static void heath_old_ride(Rng &r) {
    const uint8_t *const one = (const uint8_t *)(uintptr_t)(0xf8a420 + (U)r.range(0, 122) * 0x18);
    brief_fresh(r), arena<U>(0x60)[0] = (r.next() & ~0xffu) | one[0], arena<U>(0x60)[1] = ic_p(AU_A), arena<U>(0x60)[2] = ic_p(AU_B), rpv_global(0x13428d4) = r.range(0, 1) ? r.next() : 0;
    for (U k = 0; k < 8; k++) apt_set(AU_A + k, one[2 + k]);
    if (r.range(0, 5) == 0) apt_set(AU_A + (U)r.range(0, 7), (uint8_t)r.range(1, 126));
    if (r.range(0, 9) == 0) arena<U>(0x60)[0] ^= 1;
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
            {0x800460, heath_loaded, given, wordy_texts({called, ref_gone, puts, {0x802330, (void *)heath_read}, {0x800340, (void *)heath_told}}), {}, 5000},
            {0x7538b0, heath_library, answers_of, wordy_texts(with(libraries, {all_there, {0xcd5640, (void *)heath_unlike}, AU(cdee80, AuAny, AuW, AuW)})), {}, 5000},
            {0x61d310, heath_news, [](void *fn) { const U *a = arena<U>(0x60); WhinRef who; for (U k = 0; k < 5; k++) who.words[k] = a[3 + k]; return ((U(__thiscall *)(void *, U, U, U, WhinRef))fn)(AU_SELF, a[0], a[1], a[2], who); }, wordy_texts({alloc, gone, AU(61c7f0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(8088c0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(8087e0, AuAny, AuW, AuW), {0x7c8700, (void *)&broom_writes<0x7c8700>}, {0x7c9c60, (void *)&broom_writes<0x7c9c60>}}), {0x1309020, 0x130ac18, 0x12f57a4}, 5000},
            {0x55af30, heath_car, nothing, wordy_texts({gone, let_go, {0x7ce720, (void *)heath_gets_off}, AU(42e8b0, AuAny, AuW), AU(4cde30, AuAny, AuW, AuW), AUC(47dbd0, AuAt<AU_T>), AU(734360, AuAny, AuW, AuW), AU(4ad740, AuAny, AuW)}), {0x1309020, 0x12f4e4c}, 5000},
            {0x70ea00, heath_radius, answers_two, wordy_texts({all_there, {0x659770, (void *)&rpv_new<0x659770, 0x12f8084, 0x54, U>}, AU(63d060, AuAny, AuW, AuW), {0x4b7940, (void *)broom_wholly}, {0x8cd720, (void *)&broom_corner<0x8cd720>}, AU(63a8e0, AuAny, AuW, AuW)}), {0x12f8084, 0x1306200}, 1000},
            {0x595ff0, heath_staff, given, wordy_texts({let_go, AU(5937e0, AuAny, AuW), AU(593900, AuAny, AuW), {0x595dd0, (void *)heath_seller}, {0x591f40, (void *)heath_keeper}, AU(591170, AuAny, AuW, AuOutW<1>), AU(591190, AuAny, AuW, AuW), AU(a301b0, AuAny, AuW), AU(a301e0, AuUpTo<4>, AuW), AU(a304d0, AuAny, AuW, AuW, AuW), AU(a30510, AuAny, AuW, AuW, AuW, AuW)}), {0x134288c, 0x13427cc}, 5000},
            {0xa82700, heath_save, nothing, wordy_texts({{0xa820e0, (void *)&broom_writes<0xa820e0>}, {0x803040, (void *)heath_from}, AU(a82220, AuAny, AuW, AuW), AU(6787b0, AuAny, AuW, AuW)}), {0x13cdf64, 0x12f55bc}, 3000},
            {0x4f6200, heath_completion, given, wordy_texts({all_there, called, ref_gone, puts, box, asked, known, AU(844800, AuYes, AuW, AuW), AU(4ee530, AuFloat, AuW), AU(8e3f40, AuAny, AuW), AU(5d4870, AuAny, AuW), AU(59e490, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<4>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(5d0c80, AuAny, AuW), AU(5da330, AuAny, AuW), AU(59c270, AuAny, AuW, AuW, AuW), AU(4f3cf0, AuAny, AuW, AuW), AU(4f5530, AuAny, AuW, AuW, AuW, AuW, AuW), {0x92f800, (void *)&rpv_new<0x92f800, 0x133a1d8, 0x1b8, U, U, U>},
                AU(936ee0, AuAny, AuW, AuW), AU(4f41c0, AuAny, AuW, AuW), AU(4ee130, AuAny, AuW), AU(4c0850, AuAt<AU_T>, AuW)}), {0x1313c88, 0x133a1d8}, 5000},
            {0xa70180, heath_snow, answers_of, wordy_texts(with(makers, {alloc, starts, {0xbcdfd0, (void *)heath_block}, AU(413650, AuFirst, AuW, AuW)})), {0x13c2a00, 0x10ec9fc, 0x13429e4}, 100},
            {0xafd600, [](Rng &r) { brief_fresh(r), rpv_global(0x13d0e04) = r.next(); }, answers, wordy_texts({alloc, {0xbdf160, (void *)heath_texture}, AU(8fb150, AuAny, AuW), AU(be6a60, AuFirst, AuW, AuW), AU(af9d40, AuAny, AuW, AuW), AU(afd320, AuAny, AuW, AuW), AUC(af8d30, AuAny)}), {0x13d0e04}, 500},
            {0x784be0, heath_lines, writes, wordy_texts(with(joins, {room, {0xa29b60, (void *)&broom_writes<0xa29b60>}})), {0x1342768}, 3000},
            {0x4ffe20, heath_neighbour, given_three, {{0x849cc0, (void *)heath_ride}, AU(5c1a40, AuYes, AuW, AuW)}, {0x12f54e0}, 30000},
            {0x463a00, heath_picture_of, given, wordy_texts(with(joins, {same, part, AU(bd0ab0, AuUpTo<6>, AuW, AuW, AuW), {0x45e430, (void *)heath_size}, {0x463060, (void *)heath_more_rows}, {0x417c20, (void *)heath_more_words}, AU(677f30, AuAny, AuW, AuW)})), {0x1106e38, 0x12f8194}, 10000},
            {0xcab640, heath_fields, answers_two, wordy_texts({all_there, empty, column, row, {0xc69eb0, (void *)&h9u_titled<0xc69eb0, U, U, U>}, {0xc6c530, (void *)heath_opens}}), {0x10f3434}, 2000},
            {0x750350, heath_outfit, given_two, wordy_texts({all_there, handle, let_go, ref_gone, {0x7be2f0, (void *)&rpp_made<0x7be2f0, 0x13070cc>}, AU(746390, AuAny, AuW, AuW), AU(7578c0, AuMaybe<AU_A>, AuW, AuW), AU(7fa730, AuMaybe<AU_A>, AuW, AuW), AU(7bbde0, AuMaybe<AU_D>, AuW, AuW), {0x7bd4a0, (void *)heath_picture_for}, AU(749b60, AuAny, AuW), AU(7bc090, AuAny, AuW, AuW, AuW, AuW, AuW), AU(7469d0, AuAny, AuW)}), {0x13070cc, 0x1306530, 0x130abd8}, 3000},
            {0x81b850, heath_listed, nothing, wordy_texts(with(joins, {same, room, number, AU(833890, AuAny, AuW), AU(cdee80, AuAny, AuW, AuW), AU(81b260, AuAny, AuW)})), {0x130b464}, 3000},
            {0xcab070, heath_switch, answers_five, wordy_texts({all_there, empty, column, row, framed, {0xc69eb0, (void *)&h9u_titled<0xc69eb0, U, U, U>}, {0xc6c530, (void *)heath_opens}}), {0x10f3434}, 2000},
            {0x786340, heath_stable, says, wordy_texts({handle, no_handle, let_go, gone, {0x46c0a0, (void *)heath_mount}, {0x46d1b0, (void *)&auc_assigned<0x46d1b0>}, AU(783e40, AuAny, AuW, AuW, AuW), AU(7838d0, AuAny, AuW, AuW), AU(7caf00, AuAny, AuW)}), {0x1342768, 0x1309020, 0x10ef8d4, 0x10ef8d8, 0x10ef8dc, 0x10ef8e0, 0x10ef8e4, 0x10ef8e8, 0x10ef8ec}, 10000},
            {0xc07350, heath_screen, answers_four, wordy_texts({all_there, array, AU(bd6930, AuAny, AuW), AU(bd90d0, AuAny, AuW), AU(bd1550, AuAny, AuW), AU(bea150, AuAny, AuW, AuW), AU(bfe6e0, AuFirst, AuW, AuW), AU(beac90, AuFirst, AuW, AuW), AU(bfa820, AuFirst, AuW, AuW), AU(c2f190, AuFirst, AuW, AuW), AU(c060f0, AuFirst, AuW, AuW), AU(bfc710, AuFirst, AuW, AuW), AU(c9bfd0, AuFirst, AuW, AuW), AU(c09180, AuFirst, AuW), AU(bfcb60, AuFirst, AuW, AuW, AuW, AuW)}), {0x13d0db8}, 1000},
            {0xc01ba0, heath_device, given, wordy_texts({alloc, AUC(c08130, AuAny), AU(c01720, AuFirst, AuW, AuW, AuW), AU(c019a0, AuFirst, AuW, AuW, AuW), AU(c018f0, AuFirst, AuW, AuW, AuW)}), {0x10f2ec4}, 10000},
            {0x44e640, heath_animal, nothing, wordy_texts(with(libraries, {let_go, unlistened, AU(86a0d0, AuAny, AuW), AU(800940, AuAny, AuW)})), {0x1106d0c, 0x1106d10, 0x13ce9d0}, 3000},
            {0x4af4f0, heath_ride_ends, nothing, wordy_texts({all_there, handle, let_go, gone, AU(4ad740, AuAny, AuW), AU(4ad820, AuAny, AuW), AU(52edd0, AuAny, AuW), AUC(47dbd0, AuAt<AU_T>), AU(734360, AuAny, AuW, AuW), {0x54bc30, (void *)&rpv_new<0x54bc30, 0x12f523c, 0xf0, U, U, U>}, AU(54f5f0, AuAny, AuW, AuIn<2>), AU(539c40, AuAny, AuW)}), {0x12f523c}, 3000},
            {0x976360, [](Rng &r) { broom_drawn(r, 0x133d818), apt_byte(r, AU_D + 1, 1); }, given_two, {time, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x9761b0, (void *)heath_looks}, AU(9757d0, AuAny, AuW, AuW, AuW)}, {0x133d820, 0x133d824, 0x133d828, 0x133d82c, 0x133db40, 0x133db48, 0x133db4c, 0x133db68, 0x133db6c, 0x12f0058, 0x13d0db8, 0x14002e8, 0x1400304, 0x14002fc, 0x12f018c}, 5000},
            {0xbe0470, heath_textures, answers_five, wordy_texts({no_bytes, bytes_room, {0xbdf160, (void *)heath_texture}, AU(bd2e40, AuAny, AuW)}), {0x13d0e04}, 5000},
            {0xa3f770, heath_old_ride, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U))fn)(a[0], a[1], a[2]); }, wordy_texts({prints, AU(a3e960, AuAny, AuW, AuStr), AU(a3e860, AuAny, AuW, AuStr), {0xa3efe0, (void *)heath_nearest}}), {0x13428d4}, 5000},
        });
    }
#endif
