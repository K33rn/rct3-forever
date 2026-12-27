// Nineteen more functions that ask what a thing refers to: robot arms told, layouts of keys listed, sounds and lights begun, worlds ended (forever/src/rewrite/repeats_zzzzk.cpp).
#if EQUIV_PART == 1
template <U AT> static U __thiscall moor_two(U self, U what, WhinRef one, WhinRef other) { return h6_note<AT>(self, what), nt_plain_gone(other.words), nt_plain_gone(one.words), dev_next(); }
static void __stdcall moor_each_gone(U items, U size, U count, U gone) { h6_note<0xddcf39>(items, size, count, gone); }
static void __thiscall moor_gone(U *ref) {   // (one in a handle's own list leaves it, wherever it is kept)
    dev_note(0x40f730, 1);
    const U head = h6_at((void *)(uintptr_t)ref[3]);
    if (head == 0x1c100 || head == 0x1c110 || head == 0x1c120) ((U *)(uintptr_t)ref[3])[0] = ref[2], ((U *)(uintptr_t)ref[2])[1] = ref[3];
}
static U moor_letters() { return *(U *)(uintptr_t)(wordy_any() + 12); }   // (wide ones, without their text)
static void *__cdecl moor_block(U size) { return dev_note(0xbcdfd0, size), arena<void>(AU_T); }
static void moor_words(Rng &r) { for (U k = 0; k < 7; k++) arena<U>(0x60)[k] = r.next(); }
static void moor_ends(U at, U n, U tag) { (void)tag; rpq_table(at, swift_table(n), {AUV(0, 7002490, AuAny, AuW, AuW), AUV(4, 7002491, AuAny, AuW, AuW)}); }
// robot arms
static U __thiscall moor_opens(U ride, U how) { h6_note<0x52f560>(ride, how); if (dev_next() % 5) ic_self(0x70) = 2; return dev_next() & 0xff; }
static U __fastcall moor_kind(U ride) { return dev_note(0x4c02f0, ride), *arena<U>(0x10eb8) = dev_next() % 2 ? wordy_text("RobotArm") : wordy_any(), ic_p(0x10e00); }
static U __fastcall moor_next(U ride) { dev_note(0x4bf970, ride); const U n = dev_next() % 5; return n < 3 ? brief_thing(n) : n == 3 ? ic_p(IC_SELF) : 0; }
static float __cdecl moor_excited() { dev_note(0x475180, 1); return dev_next() % 5 ? rpx_float() : 0; }
static void moor_opened(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = (U)r.range(0, 3), ic_self(0x70) = (U)r.range(0, 3), ic_self(0x3a8) = ic_p(AU_A), *arena<U>(AU_A) = ic_p(AU_B), *arena<U>(AU_A + 0x18) = ic_p(AU_C), *arena<U>(AU_B + 0xc8) = (U)r.range(-1, 4), *arena<U>(AU_C + 0xc8) = (U)r.range(-1, 4), ic_self(0x364) = ic_p(AU_D), rpv_global(0x12f4e4c) = ic_p(AU_D + 0x100), broom_list(AU_D + 0x164, AU_D + 0x180, (U)r.range(0, 2)), broom_kind(0x10f00, (U)r.range(0, 3), 1, 1), rpv_global(0x12f51b4) = 0;
    for (U k = 0; k < 2; k++) *arena<U>(AU_D + 0x188 + k * 0x10) = brief_thing(k);
    for (U k = 0; k < 3; k++) rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {{4, (void *)&broom_class<0x10f00>}});
}
// names
template <U AT> static U **__fastcall moor_named(U **to, U which) { return dev_note(AT, which), *to = (U *)(uintptr_t)wordy_any(), to; }
static U **__fastcall moor_named_too(U **to, U which, U none) { return dev_note(0x6be770, which), dev_note(0x6be770, none), *to = (U *)(uintptr_t)wordy_any(), to; }
static U *__fastcall moor_picture(U *to, U which) { return dev_note(0xa5c8a0, which), to[0] = dev_next(), to; }
static void moor_scenery(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), ic_self(0x114) = (U)r.range(0, 3), ic_self(0x118) = r.next(), rpv_global(0x13037fc) = r.range(0, 2) ? moor_letters() : 0, whin_object(r, 0x134297c, AU_A), *arena<U>(AU_A + 0x6c) = ic_p(AU_B); }
static U __thiscall moor_is_used(U park, U **name) { return h6_note<0x4cdb30>(park), nb_note(0x4cdb30, *name), (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static void moor_first_name(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), ic_self(0xa8) = ic_p(AU_A), *arena<U>(AU_A + 4) = moor_letters(), rpv_global(0x12f4e4c) = r.next(); }
static void moor_place(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f4b54, 0, 0x48, 0), *arena<U>(AU_T) = wordy_any(), rpv_global(0x12fb858) = moor_letters(), rpv_global(0x1301208) = moor_letters(), ic_self(0x250) = (U)r.range(0, 3), ic_self(0x24c) = (U)r.range(-1, 99); }
// files
static U *__fastcall moor_none(U *to) { dev_note(0xbd9ad0, 1); for (U k = 0; k < 13; k++) to[k] = dev_next(); return to; }
static U *__fastcall moor_library(U *to) { return reed_library(to), to[0] = ic_p(swift_table(0)), to; }
static U **__thiscall moor_part(U **text, U **to, U from, U many) {
    char part[0x40];
    U n = 0;
    re_note_bytes(0xbd0e90, *text), dev_note(0xbd0e90, from), dev_note(0xbd0e90, many);
    for (U i = from; i < (*text)[1] && n < many && n < 0x3f; i++) part[n++] = ((const char *)(uintptr_t)(*text)[3])[i];
    part[n] = 0;
    return *to = re_text(part, true), to;
}
template <U AT> static U *__thiscall moor_source(U self, U *to) { h6_note<AT>(self); for (U k = 0; k < 13; k++) to[k] = dev_next(); return to; }
static void moor_file(Rng &r) {
    static const char *const PATHS[] = {"Things\\Duck", "Things\\DuckDemo", "Demo", "aDemo", "Duckdemo", "Things\\DuckDemo", "", "Demon"};
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A) = wordy_text(PATHS[r.range(0, 7)], true), gorse_loose(*arena<U>(AU_A), r), rpv_global(0x1342788) = r.next(), rpv_global(0x13412dc) = r.next(), rpq_table(AU_B, swift_table(0), {AUV(4, 7002492, AuAny, AuW, AuW)});
}
static U __thiscall moor_reads(U library, const U *how) {
    h6_note<0xbd9a90>(h6_at((void *)(uintptr_t)library), how[0], how[1], how[2], how[3], how[4], how[5] & 0xff);
    return *(U *)(uintptr_t)how[3] = ic_p(how[5] & 0xff ? AU_B : AU_A), *(U *)(uintptr_t)how[4] = dev_next() % 4 - 1, dev_next();
}
static void moor_grounds(Rng &r) {
    brief_fresh(r), rpv_global(0x1311614) = ic_p(AU_D), rpv_global(0x131161c) = ic_p(AU_D + 0x100);
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + 8 + k * 0x1c) = r.range(0, 3) ? ic_p(AU_C + k * 0x40) : 0, *arena<U>(AU_B + 8 + k * 0x1c) = r.range(0, 3) ? ic_p(AU_C + 0x20 + k * 0x40) : 0;
}
// things ended
static void moor_scenery_ends(Rng &r) {
    brief_fresh(r), auc_link(IC_SELF + 0x154, 0x120), ic_self(0xcc) = r.range(0, 1) ? r.next() : 0, apt_byte(r, IC_SELF + 0x2c, 1), apt_byte(r, IC_SELF + 0x168, 1), whin_object(r, 0x1306450, AU_A), ic_self(0xc0) = wordy_any(), moor_ends(AU_B, 0, 0), moor_ends(AU_C, 0, 0), ic_self(0xc4) = r.range(0, 3) ? ic_p(AU_B) : 0, ic_self(0xc8) = r.range(0, 1) ? ic_p(AU_C) : 0;
}
static void moor_water(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1341850) = r.range(0, 1) ? ic_p(AU_A) : 0, moor_ends(AU_A, 0, 0), ic_self(0xa0) = r.range(0, 5) ? ic_p(AU_C) : 0, ic_self(0xa4) = ic_self(0xa0) ? (U)r.range(-1, 3) : 0, ic_self(0xa8) = ic_p(AU_D), ic_self(0xb8) = (U)r.range(-1, 3);
    for (U k = 0; k < 20; k++) ic_self(0xc0 + k * 0x10) = ic_p(AU_B), ic_self(0xcc + k * 0x10) = r.range(0, 3) ? 0 : (U)r.range(-1, 2);
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + k * 4) = r.range(0, 3) ? ic_p(AU_C + 0x40 + k * 4) : 0, *arena<U>(AU_C + 0x40 + k * 4) = wordy_any(), *arena<U>(AU_D + k * 4) = r.range(0, 3) ? r.next() : 0;
    for (U at : {0x214u, 0x20cu, 0x204u, 0x90u, 0x88u, 0x7cu, 0x70u}) if (r.range(0, 1)) ic_self(at) = 0;
    heath_linked(r, IC_SELF + 0x21c, 0x1341614, r.range(0, 2) ? brief_thing(0) : 0, 0), moor_ends(BRIEF_THINGS, 1, 0);
}
// what is unlocked
static U __fastcall moor_looks(const char *const *name, U names, U many, U *at, U *before) { return ra_letters(0x982c70, *name), dev_note(0x982c70, names), dev_note(0x982c70, many), *at = dev_next() % 3, *before = 0, (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static void moor_unlocks(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = (U)r.range(0, 3), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0xc) = ic_p(AU_A), rpv_global(0x13412dc) = ic_p(AU_B), *arena<U>(AU_B + 0x4c) = ic_p(AU_C);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 8) = (U)r.range(2, 6);
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + k * 4) = r.range(0, 7) ? brief_thing(k) : 0, *arena<U>(BRIEF_THINGS + k * 0x200 + 0x1c) = r.range(0, 7) ? ic_p(AU_D + k * 0x100) : 0;
    for (U k = 0; k < 2; k++) *arena<float>(AU_D + k * 0x100 + 0xbc) = r.range(0, 1) ? r.real(0, 110) : 33;
    *arena<U>(BRIEF_THINGS + 0x41c) = ic_p(AU_D);
}
// sounds
static void moor_sound(Rng &r) {
    brief_fresh(r), moor_words(r), apt_byte(r, 0x64, 1), rpv_global(0x12f52bc) = 0, rpv_global(0x10ee890) = (U)r.range(0, 4), broom_list(IC_SELF + 0x78, AU_A, (U)r.range(0, 3)), ic_self(0x88) = ic_p(AU_B);
    for (U k = 0; k < 4; k++) swift_ref(r, AU_C + k * 0x20, 0x14, k == 3 || r.range(0, 7) ? brief_thing(k) : 0, 0, k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x40) = r.range(0, 3) ? r.next() | 1 : r.next() & ~1u, *arena<U>(AU_B + 8) = ic_p(AU_C + 0x60);
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + 8 + k * 0x10) = ic_p(AU_C + k * 0x20);
    *arena<U>(AU_B + 4) |= 1;
}
// needs
static U __thiscall moor_need(U all, U which) { h6_note<0x591e60>(all, which); const U one = 0x10900 + (h6_at((void *)(uintptr_t)which) - AU_C) / 0x10 * 0x60; *arena<U>(one + 0x58) = which; return ic_p(one); }
static U __thiscall moor_box(U room, U none, U **title) { return h6_note<0x6af7e0>(room, none), nb_note(0x6af7e0, *title), dev_next(); }
static void moor_needs(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A + 0x5c) = (U)r.range(-1, 7), *arena<U>(AU_A + 0x60) = ic_p(AU_B), ic_self(0x108) = (U)(r.range(0, 1) ? 0 : r.range(0, 5)), ic_self(0xd4) = r.next(), rpv_global(0x13428a0) = r.next();
    for (U k = 0; k < 8; k++) {
        *arena<U>(AU_B + k * 4) = ic_p(AU_C + (U)r.range(0, 7) * 0x10), *arena<U>(AU_C + k * 0x10) = ic_p(AU_D + k * 4), *arena<U>(AU_C + k * 0x10 + 4) = r.range(0, 3) ? moor_letters() : 0, *arena<U>(0x10954 + k * 0x60) = (U)r.range(0, 5), *arena<U>(AU_D + 0x40 + k * 4) = wordy_any();
        if (k < 6) ic_self(0xf0 + k * 4) = ic_p(AU_C + (U)r.range(0, 7) * 0x10);
    }
    for (U k = 1; k < 5; k++) rpv_global(0x10ef154 + k * 4) = ic_p(AU_D + 0x80 + k * 0x10), *arena<U>(AU_D + 0x88 + k * 0x10) = moor_letters();
}
// drawn
static U __thiscall moor_looked(U self, const U *was, const U *is) { h6_note<0x978e80>(self); for (const U *all : {was, is}) for (U k = 0; k < 14; k++) if (k != 11) dev_note(0x978e80, k == 6 ? all[k] & 0xffffff : all[k]); if (dev_next() % 4 == 0) ic_self(0x74) = dev_next(); return dev_next(); }
static void moor_drawn(Rng &r) {
    broom_drawn(r, 0x133f708), ic_self(0x74) = r.next();
    rpq_table(AU_C + 0x80, swift_table(0), {AUV(0xa4, 7002493, AuAny, AuW, AuW, AuW), {0xb8, (void *)whin_placed}, AUV(0xbc, 7002494, AuAny, AuW, AuW, AuW, AuW)});
    for (U k = 0; k < 6; k++) {
        const U one = 0x10800 + k * 0xa0;
        *arena<U>(one + 0x74) = r.range(0, 1) ? ~0u : (U)r.range(0, 1), *arena<U>(one + 0x98) = r.range(0, 9) == 0, *arena<U>(one + 0x9c) = r.range(0, 9) == 0, *arena<U>(one + 0x88) = (r.next() & ~0xffffu) | (U)(r.range(0, 9) == 0) | (U)(r.range(0, 2) != 0) << 8;
    }
}
// scenery
static void moor_put_down(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = r.next(), broom_kind(0x10e00, (U)r.range(0, 3), (U)r.range(0, 3), 1), rpv_global(0x130b5c8) = 0, rpv_global(0x130647c) = 1, ic_self(0xac) = ic_p(AU_A), ic_self(0x78) = ic_p(AU_A + 0x40), whin_object(r, 0x130625c, AU_D), auc_link(IC_SELF + 0x74, 0x120), rpq_table(IC_SELF + 0x74, swift_table(1), {AUV(0, 7002495, AuAny, AuW)});
    for (U k = 0; k < 2; k++) *arena<U>(AU_A + k * 0x40 + 0xc) = r.range(0, 4) ? ic_p(AU_B + k * 0x40) : 0, rpq_table(AU_B + k * 0x40, swift_table(0), {{4, (void *)&broom_class<0x10e00>}});
}
static void moor_group(Rng &r) {
    brief_fresh(r), nt_handles(), broom_kind(0x10e00, 0, 1, 1), rpv_global(0x130654c) = 0, *arena<U>(0x10e00 + 0x18) = (U)(r.range(0, 9) != 0), ic_self(0x48) = (U)r.range(0, 3), ic_self(0x60) = ic_p(AU_B), *arena<U>(0x60) = ic_p(AU_D + (U)r.range(0, 2) * 0x40), ic_self(0x20) = (U)r.range(0, 1), ic_self(0x24) = (U)r.range(0, 1);
    rpq_table(IC_SELF, swift_table(1), {AUV(0, 7002496, AuAny, AuW, AuW)}), ic_self(0x50) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), auc_link(IC_SELF + 0x4c, 0x160), rpq_table(IC_SELF + 0x4c, swift_table(2), {AUV(0, 7002497, AuAny, AuW)});
    for (U k = 0; k < 3; k++) {
        const U obj = AU_D + k * 0x40, h = 0x1c000 + k * 0x40;
        *arena<U>(h) = (U)r.range(0, 1), *arena<U>(h + 4) = (U)r.range(0, 1), *arena<U>(h + 0xc) = r.range(0, 5) ? ic_p(obj) : 0, rpq_table(obj, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), *arena<U>(obj + 0x20) = (U)r.range(0, 1), *arena<U>(obj + 0x24) = (U)r.range(0, 1);
        *arena<U>(AU_B + k * 0x14 + 4) = ic_p(h), auc_link(AU_B + k * 0x14, 0x100 + k * 0x20), *arena<U>(AU_B + k * 0x14) = ic_p(swift_table(2));
    }
    for (U k = 0; k < 3; k++) *arena<U>(AU_D + k * 0x40 + 0x4f0) = ic_p(AU_C), *arena<U>(AU_C) = (U)r.range(0, 1), *arena<U>(AU_C + 4) = (U)r.range(0, 1);
}
// what is told
static void __thiscall moor_tint(U *to, U a, U b, U c) { h6_note<0x402bf0>(0, a, b, c), *to = dev_next(); }
static U __thiscall moor_line(U room, U **says, U colour, U none) { return h6_note<0xc66380>(room, colour, none), nb_note(0xc66380, *says), dev_next(); }
static void moor_log(Rng &r) { brief_fresh(r), *arena<U>(AU_A + 0x34) = (U)r.range(-1, 3), ic_self(0x134) = ic_p(AU_B), rpq_table(AU_B, swift_table(0), {AUV(0xbc, 7002498, AuAny, AuW, AuW)}); }
// lights
static U __thiscall moor_more_lights(U *all, U many) { return h6_note<0x8e9330>((U)(uintptr_t)all, many), all[3] = all[2] + 1 + dev_next() % 2, all[1] = ic_p(AU_B), all[0] = ic_p(0x10800), dev_next(); }
static void moor_light(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), moor_words(r), a[0] = ic_p(AU_A), a[1] = ic_p(AU_A + 0x10), apt_byte(r, 0x6c, 1), apt_byte(r, 0x70, 1), ic_self(0x118) = ic_p(0x10800), ic_self(0x11c) = ic_p(AU_B), ic_self(0x124) = (U)r.range(0, 4), ic_self(0x120) = (U)r.range(0, (int)ic_self(0x124)), ic_self(0x12c) = ic_p(AU_C), ic_self(0x138) = ic_p(AU_D), *arena<float>(IC_SELF + 0x110) = r.real(0, 9), *arena<float>(IC_SELF + 0x114) = r.real(0, 9);
    for (U k = 0; k < 8; k++) *arena<U>(AU_B + k * 4) = (U)r.range(0, 2);
}
// keys
static U __stdcall moor_described(U layout, uint16_t *to, U many) {
    static const char NAME[] = "Pinyin";
    dev_note(0xbb25c0, layout), dev_note(0xbb25c0, to != nullptr), dev_note(0xbb25c0, many);
    if (!to) return dev_next() % 2 ? dev_next() % 6 : 0;
    for (U k = 0; k < many; k++) to[k] = k == 3 && dev_next() % 5 == 0 ? 0 : (uint16_t)NAME[k % 6];
    return dev_next();
}
static U __stdcall moor_writes_too(U layout) { return dev_note(0xbb2572, layout), dev_next() % 3 ? 0 : dev_next(); }
static U __thiscall moor_is_fit(U self, U layout, U **name) { return h6_note<0x69ba20>(self, layout), nb_note(0x69ba20, *name), (dev_next() & ~0xffu) | dev_next() % 2; }
static U __thiscall moor_hears(U self, U **what) { return h6_note<0x7002499>(self, (U)(uintptr_t)what[2], (U)(uintptr_t)what[1] & 0xffff), nb_note(0x7002499, what[0]), dev_next(); }
static U __stdcall moor_keys_now(U of) { return dev_note(0xf2633c, of), *arena<U>(AU_B + dev_next() % 3 * 4); }
static void moor_keyboards(Rng &r) {
    static const U LAYOUTS[] = {0x4090409, 0x8090809, 0x4110411, 0x8040804, 0xe0010411};
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {{0, (void *)moor_hears}}), ic_self(0x18) = ic_p(AU_B), ic_self(0x1c) = (U)r.range(-1, 3), rpv_global(0xf2633c) = (U)(uintptr_t)(void *)moor_keys_now;
    for (U k = 0; k < 3; k++) *arena<U>(AU_B + k * 4) = LAYOUTS[r.range(0, 4)];
}
// a show's step
static U *__thiscall moor_step_kept(U *ref, U step) { return dev_note(0xb3a6d0, step), ref[0] = dev_next(), ref[3] = 0, ref; }
static U __thiscall moor_listed(U all, U who) { return h6_note<0xb9aae0>(all, who), dev_next() % 5 ? dev_next() % 9 : ~0u; }
static void moor_step(Rng &r) {
    brief_fresh(r), nt_handles(), ic_self(0x78) = (U)r.range(-1, 1), ic_self(0x7c) = ic_p(AU_A), due_of(r, AU_A, 0x13d0058, 0, 0x14, 0), rpq_table(IC_SELF, swift_table(0), {AUV(0x28, 7002500, AuAny, AuW)}), *arena<U>(AU_B + 0x50) = r.range(0, 5) ? ic_p(AU_C) : 0, *arena<float>(AU_C + 0x50) = (float)r.range(0, 5), *arena<float>(AU_D + 0x38) = (float)r.range(0, 9), whin_object(r, 0x1306c68, 0x10900), rpq_table(AU_T, swift_table(1), {{0xe0, (void *)&moor_two<0x7002501>}});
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
            {0x4ad2f0, moor_opened, says_of, wordy_texts({all_there, handle, same, {0x52f560, (void *)moor_opens}, AU(bb5120, AuYes, AuW), {0x4c02f0, (void *)moor_kind}, {0x4bf970, (void *)moor_next}, {0x475180, (void *)moor_excited}, {0x49c4a0, (void *)&moor_two<0x49c4a0>}}), {0x12f4e4c, 0x12f51b4}, 5000},
            {0xa5e120, moor_scenery, writes, wordy_texts({alloc, room, ref_gone, hides, shows, AUC(a5de40, AuAt<AU_A>), AU(a5b900, AuUpTo<4>, AuW), AU(a5b920, AuUpTo<4>, AuW, AuW), {0xa5c260, (void *)&moor_named<0xa5c260>}, {0x6be770, (void *)moor_named_too}, {0xa5c8a0, (void *)moor_picture}, AU(6b0230, AuAny, AuW, AuIn<1>, AuW)}), {0x134297c, 0x13037fc}, 5000},
            {0x4c0db0, moor_first_name, writes, wordy_texts(with(joins, {prints, AU(4cdae0, AuUpTo<9>, AuW, AuW), {0x4cdb30, (void *)moor_is_used}, {0x442120, (void *)h9h_both}})), {0x12f4e4c}, 2000},
            {0x496130, moor_file, answers_of, wordy_texts(with(libraries, {bytes_room, compares, AU(c21020, AuAny, AuW), {0xbdbd90, (void *)moor_library}, {0xbd9ad0, (void *)moor_none}, AU(be79b0, AuAny, AuW, AuW, AuW), AUC(496040, AuAny), AU(be8230, AuAny, AuW, AuW, AuW), {0xbd0e90, (void *)moor_part}, AUC(454800, AuAt<AU_T>), {0x495bf0, (void *)&moor_source<0x495bf0>}, {0x982a10, (void *)&moor_source<0x982a10>}})), {0x1342788, 0x13412dc}, 5000},
            {0x73acd0, moor_scenery_ends, nothing, wordy_texts(with(libraries, {all_there, unlistened, {0xddcf39, (void *)moor_each_gone}, AU(981350, AuAny, AuW), AU(739ad0, AuAny, AuW, AuW), AU(7382c0, AuAny, AuW), AU(be88b0, AuAny, AuW), AU(981fd0, AuAny, AuW), AU(800940, AuAny, AuW)})), {0x1306450}, 3000},
            {0xa533a0, moor_unlocks, given_two, wordy_texts(with(joins, {room, {0xa51d60, (void *)&broom_writes<0xa51d60, U>}, {0x982c70, (void *)moor_looks}, AU(9839d0, AuAny, AuW, AuW, AuW)})), {0x13412dc}, 5000},
            {0x54f670, moor_sound, given_three, wordy_texts({all_there, known, AU(54b420, AuFirst, AuW, AuW, AuW, AuW), AU(54d6f0, AuFirst, AuW, AuW), AU(548c40, AuAny, AuW), AU(54ed80, AuAny, AuW, AuW, AuW)}), {0x12f52bc, 0x10ee890}, 5000},
            {0x8f8f10, moor_grounds, answers, wordy_texts(with(libraries, {{0xbd9a90, (void *)moor_reads}, AUF(8cb6f0, AuAny, AuB, AuX), AUF(8cb700, AuAny, AuB, AuX)})), {0x1311614, 0x131161c}, 3000},
            {0x4df1c0, moor_place, writes, wordy_texts(with(joins, {room, number, AU(4c0850, AuAt<AU_T>, AuW)})), {0x12f4b54, 0x12fb858, 0x1301208}, 5000},
            {0xa364a0, moor_needs, says_of, wordy_texts(with(joins, {window_title, child, {0x591e60, (void *)moor_need}, {0x6af7e0, (void *)moor_box}, AU(6b01e0, AuAny, AuW, AuW, AuW), {0x4420e0, (void *)h9h_before}, {0x6ae070, (void *)&keen_told<0x6ae070>}})), {0x13428a0, 0x10ef158, 0x10ef15c, 0x10ef160, 0x10ef164}, 5000},
            {0x979220, moor_drawn, [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint8_t>(IC_SELF + 0x37) = 0, ic_self(0x48) = 0; return 0u; }, {camera, time, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), AUC(bce000, AuAny, AuW), {0x978e80, (void *)moor_looked}, AU(978810, AuAny, AuW, AuW, AuW), AU(978970, AuAny, AuW, AuW, AuW), AU(9788a0, AuAny, AuW, AuW, AuW), AU(cc2090, AuAny, AuW), AUC(425920, AuAny), AU(9fcaf0, AuAny, AuW)}, {0x133f710, 0x133f714, 0x133f718, 0x133f71c, 0x133fa30, 0x133fa38, 0x133fa3c, 0x133fa58, 0x133fa5c, 0x12f0058, 0x13d0db8, 0x14002e8, 0x1400304, 0x14002fc, 0x12f018c}, 10000},
            {0x9d3d70, moor_water, nothing, wordy_texts(with(libraries, {let_go, unlistened, {0xddcf39, (void *)moor_each_gone}, AU(9d1370, AuAny, AuW), AU(440ed0, AuAny, AuW)})), {0x1341850, 0x1341614}, 3000},
            {0x72cde0, moor_put_down, given, wordy_texts({all_there, known, handle, let_go, {0x40f730, (void *)moor_gone}, AU(82fb30, AuAny, AuW, AuW, AuW), {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, AU(71d9d0, AuAny, AuW, AuIn<2>), AU(71df50, AuAny, AuW, AuW), AU(73a5e0, AuAny, AuW), AU(724050, AuAny, AuW, AuIn<2>), AUC(47dbd0, AuAt<AU_T>), AU(735a20, AuAny, AuW, AuW, AuW, AuW, AuW)}), {0x130b5c8, 0x130647c, 0x130625c}, 3000},
            {0x77a9e0, moor_group, given, wordy_texts({let_go, no_handle, AU(777180, AuAny, AuW, AuW), AU(760790, AuAny, AuW, AuW)}), {0x130654c}, 10000},
            {0xc35a20, moor_log, nothing, wordy_texts({alloc, AUC(c345e0, AuAt<AU_A>), AU(c63700, AuAny, AuW), AU(c32a70, AuAny, AuW), {0x402bf0, (void *)moor_tint}, {0xc66380, (void *)moor_line}, AU(c5e410, AuAny, AuW, AuW)}), {}, 500},
            {0x8eb0f0, moor_light, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); }, wordy_texts({{0xbcdfd0, (void *)moor_block}, {0x8e9330, (void *)moor_more_lights}, AU(8e90e0, AuUpTo<4>, AuW, AuW), AU(8e6980, AuAny, AuW, AuW, AuW, AuW, AuB), AU(8e6d20, AuAny, AuW, AuW, AuW, AuW, AuW), AU(8ea430, AuAny, AuW, AuW)}), {}, 5000},
            {0x69e5a0, moor_keyboards, given, wordy_texts(with(joins, {room, {0xbcdfd0, (void *)moor_block}, {0x69ba20, (void *)moor_is_fit}, {0xbb25c0, (void *)moor_described}, {0xbb2572, (void *)moor_writes_too}})), {0xf2633c}, 5000},
            {0xb46080, moor_step, nothing, wordy_texts({all_there, {0x40f730, (void *)moor_gone}, {0x40f6e0, (void *)feels_of}, {0x42e030, (void *)feels_empty}, AU(b44da0, AuAny, AuW), AU(b7aad0, AuAny, AuW, AuW), AU(b7cd30, AuFirst, AuW, AuW, AuW, AuW), {0xb3a6d0, (void *)moor_step_kept}, AU(b37d60, AuAny, AuW, AuIn<1>), AU(b7aa10, AuAny, AuW, AuW), AUC(491140, AuAt<AU_D>), {0xb9aae0, (void *)moor_listed}, AU(b9c990, AuMaybe<AU_B>, AuW, AuW), AU(b44ef0, AuAt<AU_D>, AuW),
                {0x7a70a0, (void *)&rpv_new<0x7a70a0, 0x1306c68, 0x58, U, U, U>}, AU(7a66b0, AuMaybe<AU_T>, AuW)}), {0x13d0058, 0x1306c68}, 5000},
        });
    }
#endif
