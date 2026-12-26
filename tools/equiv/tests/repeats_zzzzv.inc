// Seventeen more functions: bodies' groups, looks and windows ended, a park begun, water spread, textures and shaders kept, files by a pattern (forever/src/rewrite/repeats_zzzzv.cpp).
#if EQUIV_PART == 1
static U linden_or_none(Rng &r, U at) { return r.range(0, 3) ? ic_p(at) : 0; }
template <U SIZE> static void *__cdecl linden_alloc(U size) { return size == SIZE && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (none only of that size)
static U linden_many;
static U linden_thing(Rng &r) { const U at = 0x14000 + linden_many++ * 4; rpq_table(at, swift_table(0), {AUV(0, 7002699, AuAny, AuW, AuW)}); return r.range(0, 3) ? ic_p(at) : 0; }   // (one that can be deleted)
template <U N> static void linden_things(Rng &r, const uint16_t (&where)[N]) { for (U at : where) ic_self(at) = linden_thing(r); }
static U linden_id(Rng &r) { return r.range(0, 2) ? r.next() : ~0u; }
static void linden_land(Rng &r) { whin_object(r, 0x1311650, AU_A), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(AU_B), apt_set(AU_B + 4, (uint8_t)r.range(1, 8)), apt_set(AU_B + 5, (uint8_t)r.range(1, 8)); }
// a look
static void linden_look(Rng &r) {
    brief_fresh(r), rpv_global(0x12f018c) = ic_p(AU_T), *arena<U>(AU_T + 0xbc) = r.next(), *arena<U>(AU_T + 0xc0) = r.next();
    for (U at : {0x133a380u, 0x12f46a4u, 0x1103be0u, 0x133b4ccu}) rpv_global(at) = r.next();
    for (U at : {0x100u, 0x28u, 0x2cu, 0xa0u, 0x144u, 0x14cu}) ic_self(at) = r.range(0, 5) ? linden_id(r) : (U)r.range(-1, 1);
    ic_self(0x11c) = (U)r.range(-1, 3), ic_self(0x118) = ic_p(AU_A), ic_self(0x108) = (U)r.range(-1, 3), ic_self(0x104) = ic_p(AU_B + 4), *arena<U>(AU_B) = r.next(), ic_self(0x124) = (U)r.range(-1, 4), ic_self(0x120) = ic_p(AU_C);
    if ((int)ic_self(0x108) <= 0 && r.range(0, 1)) ic_self(0x104) = 0;
    if ((int)ic_self(0x124) <= 0 && r.range(0, 1)) ic_self(0x120) = 0;
    for (U at : {0x180u, 0x128u, 0x110u}) ic_self(at) = r.range(0, 2) ? r.next() | 1 : 0;
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 0x20 + 0x18) = linden_id(r), *arena<U>(AU_A + k * 0x20 + 0x1c) = linden_id(r), *arena<U>(AU_B + 4 + k * 0x48 + 0x30) = linden_id(r);
    apt_byte(r, IC_SELF + 0xf8, 2), ic_self(0xf4) = ic_p(AU_D);
    const U many = (U)r.range(0, 4);
    for (U k = 0; k <= many; k++) {
        const U node = AU_D + 0x40 + k * 0x10, before = k ? node - 0x10 : AU_D;
        *arena<U>(before) = ic_p(node), *arena<U>(node) = 0, *arena<U>(node + 4) = ic_p(before);
    }
}
// options
static void linden_options(Rng &r) {
    static const uint16_t OWN[] = {0xe0, 0xe4, 0xe8, 0xec, 0xf0, 0xf4, 0xfc, 0xf8, 0x118, 0x114};
    brief_fresh(r), linden_many = 0, linden_things(r, OWN), rpq_table(AU_A, swift_table(1), {AUV(0x20, 7002700, AuAny, AuW)}), ic_self(0x11c) = linden_or_none(r, AU_A), ic_self(0x108) = (U)r.range(-1, 4), ic_self(0x100) = ic_p(AU_C), whin_object(r, 0x12f8084, AU_D), rpv_global(0x1106c48) = r.next(), rpv_global(0x13429a8) = r.range(0, 1) ? r.next() | 1 : 0;
    if ((int)ic_self(0x108) <= 0 && r.range(0, 1)) ic_self(0x100) = 0;
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = linden_thing(r);
    apt_byte(r, IC_SELF + 0x121, 2), apt_byte(r, IC_SELF + 0xdc, 1), apt_byte(r, IC_SELF + 0x2c2, 1);
    if (r.range(0, 1)) apt_set(IC_SELF + 0x121, (uint8_t)0);
}
// water that spreads
static U __thiscall linden_tried(U self, U x, U z, U way, U what) { return h6_note<0x92b9e0>(self, x & 0xff, z & 0xff, way, what), *arena<U>(IC_SELF + 0x2fc) += dev_next() % 5 == 0, dev_next(); }
static void linden_spreads(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), linden_land(r), rpv_global(0x133a158) = 0, apt_byte(r, IC_SELF + 0xc, 4), broom_list(IC_SELF + 0x10, AU_C, (U)r.range(0, 4)), ic_self(0x2f4) = ic_p(AU_D);
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 0x10 + 8) = ic_p(AU_T + k * 0x20), swift_ref(r, AU_T + k * 0x20, 0x14, brief_thing(k), 0, k);
    a[0] = (r.next() & ~0xffu) | (U)r.range(0, 7), a[1] = (r.next() & ~0xffu) | (U)r.range(0, 7);
    if (r.range(0, 2)) *arena<uint8_t>(IC_SELF + 0xc) |= 2;
}
// a big window
static void linden_window(Rng &r) {
    static const uint16_t OWN[] = {0xf4, 0xfc, 0xf8, 0x100, 0x104, 0x108, 0x10c, 0x110, 0x290, 0x294, 0x3e0, 0x3e4, 0x3e8, 0x3ec, 0x3f0, 0x3f4, 0x488};
    brief_fresh(r), linden_many = 0, linden_things(r, OWN), ic_self(0xe0) = (U)r.range(-1, 4), ic_self(0xdc) = ic_p(AU_A), *arena<U>(AU_B + 0x8c) = (U)r.range(-4, 3), ic_self(0x400) = ic_p(AU_D), *arena<U>(AU_D) = (U)r.range(1, 3), ic_self(0xec) = r.range(0, 2) ? r.next() | 1 : 0;
    if ((int)ic_self(0xe0) <= 0 && r.range(0, 1)) ic_self(0xdc) = 0;
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = r.range(0, 3) ? r.next() | 1 : 0;
    for (U i = 0; i < 5; i++) {
        const U page = 0x150 + i * 0x4c;
        ic_self(page) = linden_thing(r), ic_self(page + 4) = linden_thing(r), ic_self(page + 0xc) = (U)r.range(-1, 3), ic_self(page + 8) = (int)ic_self(page + 0xc) <= 0 && r.range(0, 1) ? 0 : ic_p(AU_C + i * 0x10);
        for (U k = 0; k < 4; k++) *arena<U>(AU_C + i * 0x10 + k * 4) = linden_thing(r);
    }
}
// an editor
static void linden_editor(Rng &r) {
    static const uint16_t OWN[] = {0x80, 0x90, 0x94, 0x98, 0x8c, 0x84, 0x88, 0x9c, 0xa8, 0xa0, 0xa4};
    brief_fresh(r), linden_land(r), linden_many = 0, linden_things(r, OWN), ic_self(0x2c) = linden_or_none(r, AU_T), apt_byte(r, AU_T + 0x874, 1);
}
// files by a pattern
static const char *const LINDEN_PATHS[] = {"Data/x.tex", "Data/Own/y.tex", "Data/", "Data", "Other/x", "Data/Own/Deep/z", "Data//", "Data/a"};
static U **__thiscall linden_whole(U **folder, U **to, U **name) { return re_note_bytes(0x7fbff0, *folder), re_note_bytes(0x7fbff0, *name), *to = re_text(re_one_of(LINDEN_PATHS), true), (*to)[0] = 1 + dev_next() % 2, to; }
static U **__thiscall linden_after(U **text, U **to, const char *more) { return re_note_bytes(0x403e10, *text), ra_letters(0x403e10, more), *to = re_text(re_one_of(LINDEN_PATHS), true), (*to)[0] = 1 + dev_next() % 2, to; }
template <U AT> static U *__thiscall linden_entry(U all, const char *path) {
    const U which = dev_next() % 10;
    U *const one = arena<U>(AU_A + which * 0x10);
    return dev_note(AT, all), ra_letters(AT, path), which > 7 ? nullptr : (one[3] = (U)(uintptr_t)LINDEN_PATHS[which], one);
}
static int __cdecl linden_alike(const char *one, const char *other, U many) { return ra_letters(0xde0910, one), ra_letters(0xde0910, other), dev_note(0xde0910, many), strncmp(one, other, many); }
static U __thiscall linden_matches(U self, const char *pattern, const char *name) { return dev_note(0xbe41c0, self), ra_letters(0xbe41c0, pattern), ra_letters(0xbe41c0, name), (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static void linden_pattern(Rng &r) {
    static const char *const PATTERNS[] = {"*.tex", "*", "?.*"}, *const NAMES[] = {"", "Own", "x.tex", "a"};
    brief_fresh(r), ic_self(8) = (U)(uintptr_t)re_text("Data/", true), ic_self(0xc) = (U)(uintptr_t)re_text(PATTERNS[r.range(0, 2)], true), ic_self(0x10) = (U)(uintptr_t)re_text(NAMES[r.range(0, 3)], true), apt_byte(r, IC_SELF + 0x14, 1);
    for (U at : {8u, 0xcu, 0x10u}) *(U *)(uintptr_t)ic_self(at) = (U)r.range(1, 2);
}
// textures
static void linden_textures(Rng &r) {
    brief_fresh(r), rpq_table(AU_D, swift_table(0), {AUV(0xc, 7002701, AuAny, AuW), AUV(0x14, 7002702, AuAny, AuW, AuX)}), ic_self(8) = ic_p(AU_D);
    U k = 0;
    for (U at : {0x4cu, 0x5cu, 0x6cu, 0x84u, 0x9cu, 0xb4u}) ic_self(at) = (U)r.range(0, 4), ic_self(at + 8) = ic_p(AU_T + k * 0x200), ic_self(at + 0xc) = ic_p(AU_A + k++ * 0x20);
    for (U i = 0; i < 4; i++) *arena<U>(AU_A + i * 4) = ic_p(AU_B + i * 0x30), *arena<U>(AU_B + i * 0x30 + 8) = linden_or_none(r, AU_C + i * 8);
    for (U i = 0; i < 0x300; i++) *arena<U>(AU_T + i * 4) = r.next();
}
// lists of shaders
static void __stdcall linden_lists(U *all, U size, U many, U make, U unmake) { h6_note<0xddcf99>((U)(uintptr_t)all, size, many, make, unmake), all[0] = all[1] = all[2] = all[3] = 0; }
static void *__thiscall linden_room(U rooms, U each, U size) { return h6_note<0xca1eb0>(rooms, each, size), re_alloc(size); }
static void linden_shaders(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(AU_A), rpv_global(0x13e3318) = r.next() & 0xfffffff0;
    for (U k = 0; k < 2; k++) *arena<U>(AU_A + 8 + k * 8) = ic_p(AU_A + 0x40 + k * 0x20), *arena<U>(AU_A + 0xc + k * 8) = (U)r.range(0, 5);
    for (U k = 0; k < 16; k++) *arena<U>(AU_A + 0x40 + k * 4) = ic_p(AU_B + k * 0x10), apt_set(AU_B + k * 0x10 + 2, (uint16_t)r.range(-1, 1)), *arena<U>(AU_B + k * 0x10 + 8) = linden_or_none(r, AU_C + k * 8), apt_set(AU_C + k * 8 + 2, (uint16_t)r.range(-1, 1)), *arena<U>(AU_C + k * 8 + 4) = (U)r.range(-1, 4);
}
// a park
static U __thiscall linden_reached(U land, U what) { return h6_note<0x8d3a90>(land, what), dev_next(); }
__attribute__((naked)) static void linden_reach() { __asm__("movl %%esi, %%ecx\n\tjmp %P0" ::"i"(linden_reached)); }   // (it is given the land in esi)
static void linden_park(Rng &r) {
    brief_fresh(r), rpq_table(AU_B, swift_table(0), {AUV(0x10, 7002703, AuAny, AuW, AuW, AuW)}), ic_self(0x54) = linden_or_none(r, AU_B), apt_byte(r, IC_SELF + 0x5d, 1), ic_self(0x80) = r.range(0, 1) ? r.next() | 1 : 0, whin_object(r, 0x1103c1c, AU_C), whin_object(r, 0x1306cd0, AU_D);
    for (U at : {0x10ed71cu, 0x1103b6cu, 0x1310ef8u, 0x1106cf8u, 0x12f018cu, 0x1103be0u, 0x13ceee8u, 0x13cead8u}) rpv_global(at) = r.next();
    for (U at : {0x12f468cu, 0x12f4634u}) rpv_global(at) = r.range(0, 1) ? r.next() | 1 : 0;
}
// a builder
static void linden_builder(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = (U)r.range(0, 7), ic_self(0x144) = r.range(0, 1) ? r.range(0, 1) ? 3 : 6 : (U)r.range(0, 7), ic_self(0x740) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0x5c4) = ic_p(AU_C), *arena<U>(AU_C + 0xa8) = ic_p(AU_D), ic_self(0x60c) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0x65c) = ic_p(AU_B), apt_byte(r, AU_T + 0x14, 1);
    rpq_table(AU_B, swift_table(0), {AUV(0x1c, 7002704, AuAny, AuW, AuInOut<6>), AUV(0x24, 7002705, AuAny, AuW)});
    if (!r.range(0, 4)) arena<U>(0x60)[0] = ic_self(0x144);
}
// outlines
static void linden_outlines(Rng &r) {
    static const uint16_t OWN[] = {0x98, 0x9c, 0xa0, 0xa4};
    brief_fresh(r), linden_many = 0, linden_things(r, OWN), arena<U>(0x60)[0] = (U)r.range(0, 6), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 7; k++) apt_byte(r, IC_SELF + 0x64 + k, 1);
    U k = 0;
    for (U at : {0xb0u, 0xccu, 0xe8u}) ic_self(at) = ic_p(AU_A + k * 0x40), apt_set(AU_A + k * 0x40 + 0x30, (uint16_t)r.range(1, 0xffff)), *arena<U>(AU_A + k * 0x40 + 0x34) = ic_p(AU_B + k * 0x10), *arena<U>(AU_B + k * 0x10) = ic_p(AU_B + k * 0x10 + 4), *arena<U>(AU_B + k * 0x10 + 4) = ic_p(AU_B + k * 0x10 + 8), k++;
}
// a way to the nearest
static U __thiscall linden_square(U land, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(land, x, z), *column = (uint8_t)(dev_next() % 9), *row = (uint8_t)(dev_next() % 9), dev_next(); }
static U __thiscall linden_finds(U self, U column, U row, U steps, U *way) { return h6_note<7002706>(self, column, row, steps, way[8] & 0xff, way[0x13], way[0x17], way[0x18], (U)(way[0x19] == (U)(uintptr_t)way)), (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static void linden_nearest(Rng &r) {
    brief_fresh(r), linden_land(r), whin_object(r, 0x13d0038, 0x10e00), rpv_global(0x13ceee8) = r.next(), rpq_table(0x10e00, swift_table(0), {{4, (void *)linden_finds}, AUV(0x14, 7002707, AuAny, AuW, AuIn<3>), AUV(0x18, 7002708, AuAny, AuW, AuW), AUV(0x1c, 7002709, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + 0x30 + k * 4) &= 0xbfffffff, *arena<U>(AU_D + 0x40 + k * 4) &= 0xbfffffff;
    *arena<U>(0x10a00 + 0x64) = (U)r.range(1, 8), *arena<U>(0x10a00 + 0x68) = (U)r.range(1, 8), *arena<U>(0x10a00 + 0x6c) = ic_p(0x14000);
    for (U k = 0; k < 64; k++) *arena<U>(0x14000 + k * 0x18) = r.next();
}
// pictures made smaller
static void linden_blur(Rng &r) { rowan_args(r, 2), arena<U>(0x60)[0] = (U)r.range(-9, 3000), arena<U>(0x60)[1] = (U)r.range(-9, 3000), ic_self(0x24) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {AUV(8, 7002710, AuAt<AU_T>, AuW, AuW, AuW, AuW), AUV(0xc, 7002711, AuAny, AuW)}); }
// a station
static const char *const LINDEN_NAMES[] = {"Station 12", "Ride", "7", "a1b22", "Own 999", "", "12:", "5/08", "Gate 0"};
static U __fastcall linden_opened(U self) { dev_note(0x7cd9b0, self); for (U k = 0; k < 3; k++) *arena<U>(0x1c000 + k * 0x40 + 0xc) = dev_next() % 5 ? dev_next() | 1 : 0; return dev_next(); }
static U __thiscall linden_shader_of(U its, U number) { return h6_note<0xc0cff0>(its, number & 0xffff), dev_next(); }
static void linden_station(Rng &r) {
    brief_fresh(r), nt_handles(), rpq_table(IC_SELF, swift_table(0), {AUV(0x170, 7002712, AuMaybe<AU_B>, AuW)}), whin_object(r, 0x1305dd8, AU_C), apt_byte(r, AU_C + 0x68, 1), apt_byte(r, AU_D + 0x14, 1);
    ic_self(0x4fc) = r.range(0, 2) ? (U)r.range(-9, -1) : (U)r.range(0, 30), *arena<U>(AU_B) = (U)r.range(-1, 30), ic_self(0x1b0) = (U)(uintptr_t)re_text(LINDEN_NAMES[r.range(0, 8)]);
    if (r.range(0, 1)) apt_set(IC_SELF + 0x120, (uint8_t)5);
    if (!r.range(0, 3)) ic_self(0x2a8) = ~0u;
}
// water drawn
static void __cdecl linden_shading() { dev_note(0x940ea0, 0), rpv_global(0x133a274) = dev_next(); }
static U __fastcall linden_option(U which, U to) { return h6_note<0x4797b0>(which, to & 0xff), rpv_global(0x10edaf0) = dev_next() % 2, dev_next(); }
static void linden_water(Rng &r) {
    brief_fresh(r), linden_land(r), ic_self(0x5c) = linden_or_none(r, AU_C + 4), *arena<U>(AU_C) = r.next(), ic_self(0x64) = ic_p(AU_D), ic_self(0x7c) = (U)r.range(0, 4), ic_self(0x80) = (U)r.range(0, 4);
    if (r.range(0, 2)) apt_set(IC_SELF + 0x58, *arena<uint8_t>(AU_B + 4));
    if (r.range(0, 2)) apt_set(IC_SELF + 0x59, *arena<uint8_t>(AU_B + 5));
    if (!r.range(0, 2)) ic_self(0x68) = ic_self(0x74);
    for (U k = 0; k < 5; k++) *arena<U>(AU_D + k * 4) = r.range(0, 3) ? r.next() | 1 : 0;
    for (U at : {0x133a2c0u, 0x10edaf0u, 0x10edaf8u, 0x133a274u}) rpv_global(at) = r.range(0, 1) ? r.next() | 1 : 0;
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
            {0x7fec50, [](Rng &r) { brief_fresh(r); }, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {alloc, AU(808700, AuAny, AuW), AU(8088c0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(8087e0, AuAny, AuW, AuW)}, {}, 1000},
            {0x86a0d0, linden_look, nothing, {AU(94ef60, AuAny, AuW, AuW), AUC(425920, AuAt<0x10e00>), AU(9fb280, AuAny, AuW, AuW), AU(9fe2a0, AuAny, AuW, AuW), AU(8a0530, AuAny, AuW, AuW), AU(860550, AuAny, AuW, AuW), AUC(87c930, AuAny), AU(87c330, AuAny, AuW, AuW), AUC(8ea330, AuAny), AU(8eb6c0, AuAny, AuW, AuW), AU(4996a0, AuAny, AuW, AuW), AU(42d8b0, AuAny, AuW, AuW), AU(964b80, AuAny, AuW, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}}, {0x12f018c, 0x133a380, 0x12f46a4, 0x1103be0, 0x133b4cc}, 10000},
            {0x5021b0, linden_options, nothing, {{0xbcdfc0, (void *)&linden_alloc<0x54>}, AUC(bce010, AuAny, AuW), {0x659770, (void *)&rpv_new<0x659770, 0x12f8084, 0x54, U>}, AU(6595a0, AuAny, AuW, AuW), AUC(642cb0, AuAny), AUF(4797b0, AuAny, AuW, AuB), AU(440bf0, AuAny, AuW, AuW, AuW), AUC(a63450, AuAny), AU(a62f30, AuAny, AuW, AuIn<3>), AU(cd2b50, AuAny, AuW), AU(6b0ea0, AuAny, AuW)}, {0x12f8084, 0x1106c48, 0x13429a8, 0x10f07b8, 0x10f0854, 0x10f0934}, 5000},
            {0x92db40, linden_spreads, says_four, {known, AUC(40a090, AuAt<AU_A>), AU(91c1d0, AuAny, AuW, AuW, AuW), {0x92b9e0, (void *)linden_tried}, AU(919510, AuUpTo<2>, AuW, AuW)}, {0x133a158, 0x1311650}, 10000},
            {0x74d8a0, linden_window, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(7467c0, AuAny, AuW), AUC(440fd0, AuAt<AU_B>), AU(6b2db0, AuAny, AuW), AU(6b36d0, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(cd2b50, AuAny, AuW), AU(6b0ea0, AuAny, AuW)}, {}, 5000},
            {0x4e29f0, linden_editor, nothing, {all_there, known, ground, ground_ready, AU(8bc450, AuAny, AuW, AuW), AU(5a3d60, AuUpTo<2>, AuW), AU(7fae60, AuAny, AuW), AU(63ab90, AuAny, AuW), AU(7fae20, AuAny, AuW), AU(4e4110, AuAny, AuW)}, {0x1311650}, 5000},
            {0xc59170, linden_pattern, nothing, wordy_texts({all_there, bytes_room, {0x7fbff0, (void *)linden_whole}, {0x403e10, (void *)linden_after}, {0xc58620, (void *)&linden_entry<0xc58620>}, {0xc586b0, (void *)&linden_entry<0xc586b0>}, {0xde0910, (void *)linden_alike}, {0xbcfa40, (void *)h9c_byte_copy}, {0xbe41c0, (void *)linden_matches}}), {}, 20000},
            {0xc48640, linden_textures, nothing, {AU(ca58b0, AuAny, AuX, AuW, AuW, AuW, AuW), AU(ca55f0, AuAny, AuX, AuW), AU(ca6460, AuAny, AuX, AuW), AU(ca6050, AuAny, AuX, AuW, AuW), AU(ca5550, AuAny, AuX, AuW), AU(c46770, AuAny, AuW, AuX), AU(c47010, AuAny, AuW, AuX), AU(c44020, AuAny, AuW, AuX), AU(ca6150, AuAny, AuX)}, {}, 5000},
            {0xc102d0, linden_shaders, answers_of, {AU(c0a670, AuAny, AuW, AuW), {0xddcf99, (void *)linden_lists}, {0xc0cff0, (void *)linden_shader_of}, {0xca1eb0, (void *)linden_room}, AU(ca1f80, AuAny, AuW, AuW)}, {0x13e3318}, 10000},
            {0x8d4390, linden_park, nothing, {all_there, known, AU(417130, AuAny, AuW, AuW), {0x8d3a90, (void *)linden_reach}, AU(4262f0, AuAny, AuW, AuOutW<1>), AU(876fa0, AuAny, AuW), AUC(7048e0, AuAny), AU(703950, AuAny, AuW), AUC(425920, AuAny), AU(9fba20, AuAny, AuW), AU(44aec0, AuAny, AuW, AuW), AU(430010, AuFirst, AuW, AuW, AuW, AuW), AU(431b80, AuAny, AuW, AuW), AU(47e1a0, AuAny, AuW), AU(8f7870, AuFirst, AuW, AuW), AU(41a8e0, AuAny, AuW), AUC(494470, AuAny), AU(494f10, AuAny, AuW, AuW, AuW), AU(42db10, AuAny, AuW, AuW, AuW, AuW, AuW), ways_made, AU(48ad70, AuAny, AuW, AuW), {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, AU(7b7a80, AuAny, AuW, AuW), AU(b73e80, AuAny, AuW, AuW), AU(b5de60, AuAny, AuW, AuW), AU(8d9c70, AuFirst, AuW), AU(8d3740, AuAny, AuW)}, {0x1103c1c, 0x1306cd0, 0x10ed71c, 0x1103b6c, 0x1310ef8, 0x1106cf8, 0x12f018c, 0x1103be0, 0x13ceee8, 0x13cead8, 0x12f468c, 0x12f4634}, 5000},
            {0x4f3cf0, linden_builder, given, {AU(5a0000, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(59da80, AuAny, AuW, AuW), AU(4bbde0, AuAny, AuW, AuW), AUC(40e0b0, AuAt<AU_T>), AU(4bb990, AuAny, AuW, AuW, AuW, AuW, AuB, AuW), AU(4bbae0, AuAny, AuW, AuW), {0x843900, (void *)rpg_place}, AU(4bbc80, AuAny, AuW, AuW, AuW, AuW), AU(4bbce0, AuAny, AuW, AuW), AU(4f3150, AuAny, AuW), AU(4f1050, AuAny, AuW)}, {}, 10000},
            {0x703e90, linden_outlines, given_two, {{0xbcdfc0, (void *)&linden_alloc<0x218>}, AU(7036e0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(447530, AuAny, AuW, AuW)}, {}, 10000},
            {0xb15a30, linden_nearest, answers, {{0xbcdfc0, (void *)&linden_alloc<0xc0>}, known, ground, ground_ready, AUC(491140, AuAt<0x10a00>), AUC(b79110, AuAt<0x10e00>), AU(b448b0, AuAt<AU_C>, AuW), {0x8bcc90, (void *)linden_square}, AU(b6f6d0, AuMaybe<AU_D>, AuW, AuIn<3>, AuW), AU(b354d0, AuAny, AuW, AuOutW<4>), AU(b158b0, AuFirst, AuW, AuW, AuW, AuW)}, {0x1311650, 0x13d0038, 0x13ceee8}, 10000},
            {0xcb1480, linden_blur, given_two, {AU(cb1360, AuAny, AuW), AUF(bfcd30, AuAny, AuW, AuW, AuW, AuW, AuW), AU(c1c2e0, AuAny, AuOut<6>, AuIn<2>, AuIn<2>, AuIn<2>)}, {}, 5000},
            {0x7eb590, linden_station, nothing, wordy_texts({{0xbcdfc0, (void *)&linden_alloc<0x14>}, room, handle, let_go, unlinked, {0x7cd9b0, (void *)linden_opened}, AU(6c3650, AuFirst, AuW, AuW), AUC(6c1da0, AuAt<AU_C>), AUC(40e8c0, AuAt<AU_D>), AU(7ea1e0, AuAny, AuW), AU(7ea4e0, AuAny, AuW)}), {0x1305dd8}, 10000},
            {0x94ae40, linden_water, nothing, {all_there, known, ground, ground_ready, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(90dc10, AuAny, AuW), AUF(93d870, AuAny, AuB, AuB), AU(93d990, AuAny, AuW), {0x4797b0, (void *)linden_option}, {0x940ea0, (void *)linden_shading}, AU(958dc0, AuAny, AuW, AuW), AU(911d30, AuAny, AuW, AuW), AU(93e840, AuAny, AuW), AU(93f4f0, AuAny, AuW), AU(95a3d0, AuFirst, AuW), AU(959fb0, AuAny, AuW, AuB), AU(94ad30, AuAny, AuW), AU(90b640, AuFirst, AuW)}, {0x1311650, 0x133a2c0, 0x10edaf0, 0x10edaf8, 0x133a274}, 10000},
        });
    }
#endif
