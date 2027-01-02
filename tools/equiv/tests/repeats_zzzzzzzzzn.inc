// Longer ones, each of its own (forever/src/rewrite/repeats_zzzzzzzzzn.cpp).
#if EQUIV_PART == 1
enum : U { STITCHWORT_A = 0x14000, STITCHWORT_B = 0x15000, STITCHWORT_C = 0x15800, STITCHWORT_D = 0x16000, STITCHWORT_E = 0x16800, STITCHWORT_F = 0x17000, STITCHWORT_G = 0x18000 };
// a list
static U __fastcall stitchwort_row(U *unused, const U *row) { return dev_note(0x6acbd0, row[0]), dev_note(0x6acbd0, row[1]), unused[0] = 0, dev_next(); }
static void stitchwort_list(Rng &r) {
    strewn_args(r, 0), au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 300), au_floats(r, IC_SELF + 0x16c, IC_SELF + 0x174, 300), ic_self(0x174) = ic_p(STITCHWORT_A), ic_self(0x178) = (U)r.range(0, 5);
    if (r.range(0, 1)) *arena<float>(IC_SELF + 0x170) = r.real(-120, 20);
    for (U k = 0; k < 6; k++) *arena<U>(STITCHWORT_A + k * 4) = r.range(0, 9) ? ic_p(STITCHWORT_B + k * 0x100) : 0, au_floats(r, STITCHWORT_B + k * 0x100 + 0x80, STITCHWORT_B + k * 0x100 + 0x8c, 200);
}
// pictures
static U __fastcall stitchwort_plain(U *to) { return dev_note(0x42d200, 1), to[0] = dev_next(), to[1] = dev_next(), dev_next(); }
static U __thiscall stitchwort_coloured(U all, U *to, U flags) { return h6_note<0x42dd30>(all, to[0], to[1], flags), to[0] = dev_next(), dev_next(); }
static U *__thiscall stitchwort_faded(U *to, const U *how, const U *yes, const U *yes_too, const U *colour, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *) { for (const U *its : {how, yes, yes_too, colour}) dev_note(0x5bab50, *its); return to[0] = dev_next(), to; }
static U *__thiscall stitchwort_set(U *to, const U *how, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *) { return dev_note(0x8534a0, *how), to[0] = dev_next(), to; }
static U *__thiscall stitchwort_made(U *to, U kind, U maker, U red, U green, U blue, U none) { return h6_note<0xcc1f30>((U)(uintptr_t)to, kind, maker, red, green, blue, none), to[0] = dev_next(), to; }
static void stitchwort_meshes(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rpv_global(0x13d0db8) = ic_p(STITCHWORT_F), rpv_global(0x1103be0) = r.next(), rpv_global(0x1310e60) = r.next(), rpv_global(0x1106e38) = ic_p(STITCHWORT_A), *arena<U>(STITCHWORT_A + 0x14) = ic_p(STITCHWORT_B), *arena<U>(STITCHWORT_A + 0x18) = (U)r.range(0, 4);
    rpq_table(STITCHWORT_F, swift_table(0), {AUV(0xb8, 7004364, AuAny, AuW, AuW, AuW), AUV(0xac, 7004365, AuAny, AuW, AuW, AuIn<1>), AUV(0x44, 7004366, AuAny, AuW, AuW)});
    U *const a = arena<U>(0x60);
    a[0] = r.next(), a[1] = ic_p(0x100), a[2] = (r.next() & ~0xffu) | (U)r.range(0, 1), *(float *)&a[3] = r.real(0, 1.2f), a[4] = (U)r.range(-1, 5), ic_self(0) = ic_p(STITCHWORT_C), ic_self(4) = (U)r.range(0, 4), ic_self(8) = ic_p(STITCHWORT_D);
    for (U k = 0; k < 4; k++) *arena<U>(STITCHWORT_C + k * 4) = ic_p(STITCHWORT_E + k * 0x20), *arena<U>(STITCHWORT_E + k * 0x20 + 0x10) = (r.next() & ~0x9000u) | (U)ic_one_of(r, 0u, 0x1000u, 0x8000u, 0u, 0x9000u), *arena<U>(STITCHWORT_E + k * 0x20 + 4) = r.range(0, 1) ? r.next() : 0;
}
// the map
static U __thiscall stitchwort_sought(U *self, U many, U *room, const U *kinds, const U *none) { dev_note(0x488290, many), dev_note(0x488290, kinds[0]), dev_note(0x488290, kinds[1]), dev_note(0x488290, none[0]), dev_note(0x488290, none[1]), dev_note(0x488290, room == self + 12); for (U k = 0; k < 10; k++) self[k] = dev_next(); return dev_next(); }
static U __thiscall stitchwort_stands(U all, U column, U row, U *sought) {
    h6_note<0x48c620>(all, column, row);
    for (U k = 0; k < 12; k++) dev_note(0x48c620, sought[k]);
    if (dev_next() % 4 == 0) sought[10] = dev_next(), sought[11] = dev_next();
    return dev_next();
}
static U __fastcall stitchwort_sought_ended(const U *self) { return dev_note(0x4882d0, self[0]), dev_note(0x4882d0, self[10]), dev_next(); }
static void stitchwort_map(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, betony_grid(r, 1), *arena<U>(0x14c24) = ic_p(STITCHWORT_G), *arena<U>(0x60) = (r.next() & ~0xffu) | (U)r.range(0, 8), *arena<U>(0x64) = (r.next() & ~0xffu) | (U)r.range(0, 8);
    rpv_global(0x12f4634) = r.range(0, 1) ? ic_p(0x14e00) : 0, rpv_global(0x130625c) = r.range(0, 1) ? ic_p(STITCHWORT_A) : 0, rpv_global(0x1339fb4) = ic_p(0x14d00), *arena<U>(0x14d38) = ic_p(STITCHWORT_B);
    *arena<uint8_t>(STITCHWORT_A + 0x54) = (uint8_t)r.range(1, 9), *arena<U>(STITCHWORT_A + 0x58) = ic_p(STITCHWORT_C);
    for (U k = 0; k < 90; k++) *arena<U>(STITCHWORT_C + k * 4) = r.range(0, 1) ? ic_p(STITCHWORT_E + (U)r.range(0, 7) * 0x10) : 0, *arena<float>(STITCHWORT_G + k * 0x18) = r.real(-4, 4), *arena<float>(STITCHWORT_G + k * 0x18 + 0xc) = r.real(-4, 4), *arena<U>(STITCHWORT_G + k * 0x18 + 0x10) = (r.next() & ~0xffu) | (U)r.range(0, 3);
    for (U k = 0; k < 8; k++) { const U its = STITCHWORT_E + k * 0x10; *arena<uint16_t>(its + 0xa) = r.range(0, 3) == 0, *arena<uint8_t>(its + 6) = r.range(0, 3) == 0, *arena<U>(its + 0xc) = r.range(0, 3) == 0; }
    for (U k = 0; k < 4; k++) *arena<U>(STITCHWORT_B + k * 0x1c + 8) = ic_p(STITCHWORT_F + k * 0x40);
}
static U __thiscall stitchwort_map_made(U room, U a, U b, U c) { return h6_note<0x7232c0>(room, a, b, c), memcpy(arena<U>(room - ic_p(0) + 0x54), arena<U>(STITCHWORT_A + 0x54), 8), room; }
// an animal
static U __thiscall stitchwort_about(U *places, U whose) {
    dev_note(0xb18de0, whose), places[0x108 / 4] = dev_next() % 5;
    for (U k = 0; k < 5; k++) { for (U i = 0; i < 4; i++) ((float *)places)[0x110 / 4 + k * 4 + i] = rpx_float() / 9; places[0x440 / 4 + k] = dev_next() % 4; }
    for (U i = 0; i < 3; i++) ((float *)places)[0x430 / 4 + i] = rpx_float() / 9;
    return (U)(uintptr_t)places;
}
static U __thiscall stitchwort_wanted(U ways, float *to) { h6_note<7004367>(ways, h6_v(to[0]), h6_v(to[1]), h6_v(to[2])); if (dev_next() % 2) to[dev_next() % 3] = rpx_float() / 9; return dev_next(); }
static U __thiscall stitchwort_way(U ways, U column, U row, U most, const U *way) { h6_note<7004368>(ways, column, row, most, way[8] & 0xff, way[0x13], way[0x17]); return dev_note(7004368, way[0x18]), dev_note(7004368, way[0x19] == (U)(uintptr_t)way), (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __thiscall stitchwort_square(U grid, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(grid, x, z), *column = (uint8_t)dev_next(), *row = (uint8_t)dev_next(), dev_next(); }
static void stitchwort_animal(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, betony_grid(r, 1), rpv_global(0x13d0038) = r.range(0, 1) ? ic_p(STITCHWORT_A) : 0, rpv_global(0x13ceee8) = r.next(), au_floats(r, STITCHWORT_B + 0x30, STITCHWORT_B + 0x3c, 9);
    rpq_table(STITCHWORT_A, swift_table(0), {{0x14, (void *)stitchwort_wanted}, {4, (void *)stitchwort_way}});
}
// a herd
enum : U { HERD_ANIMALS = 0x17000, HERD_AREAS = 0x17200, HERD_LIST = 0x18000 };
static U *__thiscall stitchwort_kind_of(U animal, U *to, U a, U b, U c) { h6_note<0xb37f70>(animal, a, b, c); return to[0] = (U)(uintptr_t)re_text(dev_next() % *arena<U>(0x68) ? "Lion" : "Zebra"), to; }
static U __thiscall stitchwort_same(const U *one, const U *other) { return re_note_bytes(0xbce970, (const U *)(uintptr_t)one[0]), re_note_bytes(0xbce970, (const U *)(uintptr_t)other[0]), ((const uint8_t *)(uintptr_t)((const U *)(uintptr_t)one[0])[3])[0] != ((const uint8_t *)(uintptr_t)((const U *)(uintptr_t)other[0])[3])[0] ? dev_next() | 1 : 0; }
static U __fastcall stitchwort_turn(U animal) { return dev_note(0xb448b0, animal), ic_p(STITCHWORT_B + dev_next() % 3 * 0x40); }
static U __thiscall stitchwort_near_square(U grid, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(grid, x, z), *column = (uint8_t)(dev_next() % 5), *row = (uint8_t)(dev_next() % 5), dev_next(); }
static void stitchwort_herd(Rng &r) {
    const bool is_many = r.range(0, 9) == 0;
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, betony_grid(r, 1), *arena<U>(0x60) = ic_p(HERD_ANIMALS), *arena<U>(0x64) = (U)(is_many ? 70 : r.range(-1, 9)), *arena<U>(0x68) = is_many ? 40 : (U)r.range(2, 6);
    for (U k = 0; k < 3; k++) au_floats(r, STITCHWORT_B + k * 0x40 + 0x30, STITCHWORT_B + k * 0x40 + 0x3c, 90);
    au_floats(r, IC_SELF + 0x430, IC_SELF + 0x43c, r.range(0, 1) ? 9 : 0), ic_self(0x508) = ic_p(0x19000);
    for (U k = 0; k < 70; k++) *arena<U>(HERD_ANIMALS + k * 4) = ic_p(0x19000 + (U)r.range(0, 5) * 0x20);
    *arena<U>(HERD_AREAS + 0x64) = (U)(is_many ? 5 : r.range(3, 6)), *arena<U>(HERD_AREAS + 0x68) = (U)(is_many ? 5 : r.range(3, 6)), *arena<U>(HERD_AREAS + 0x6c) = ic_p(HERD_LIST);
    for (U k = 0; k < 36; k++) *arena<U>(HERD_LIST + k * 0x18) = is_many ? 1 : (U)r.range(-1, 1);
}
// lights
static U __thiscall stitchwort_seen(U device, U *to) { h6_note<7004369>(device); for (U k = 0; k < 6; k++) to[k] = 1 + dev_next() % 999; return dev_next(); }
static U __thiscall stitchwort_near(U *list, U many) { return h6_note<0x9130a0>((U)(uintptr_t)list, list[0], list[1], many), list[1] = many, dev_next(); }
static void stitchwort_lights(Rng &r) {
    strewn_args(r, 0), rpv_global(0x10edba0) = (U)r.range(0, 9), rpv_global(0x10edd08) = (U)r.range(0, 9), rpv_global(0x13d0db8) = ic_p(STITCHWORT_F), rpq_table(STITCHWORT_F, swift_table(0), {{0xc0, (void *)stitchwort_seen}}), *arena<U>(0x60) = ic_p(0x100);
    for (U at : {0x10f0bb4u, 0x10f0bb0u, 0x10f0bacu, 0x10f0ba8u}) rpv_global(at) = r.range(0, 2) ? 1 : 0;
    rpv_global(0x10f0b38) = h6_v(r.real(1, 3)), rpv_global(0x10f0b3c) = h6_v(r.real(0, 2)), rpv_global(0x10f0b88) = h6_v(r.real(0, 9));
    ic_self(0xc) = ic_p(STITCHWORT_A), ic_self(0x14) = (U)r.range(0, 5), ic_self(0x18) = ic_p(STITCHWORT_B), ic_self(0x20) = (U)r.range(0, 3);
    for (U k = 0; k < 5; k++) {
        const U its = STITCHWORT_A + k * 0x98;
        *arena<float>(its + 4) = r.real(-5, 5), *arena<float>(its + 8) = r.range(0, 4) ? r.real(-5, 5) : 1, *arena<float>(its + 0x28) = r.real(0, 4), *arena<float>(its + 0x48) = r.range(0, 4) ? r.real(0, 9) : 1, *arena<U>(its + 0x38) = (U)r.range(0, 2);
        *arena<U>(its + 0x70) = ic_p(STITCHWORT_C + k * 0x80), *arena<U>(its + 0x78) = (U)r.range(0, 4), *arena<U>(its + 0x74) = (U)r.range(2, 8);
    }
}
// a sound
static U __thiscall stitchwort_opening(U *its, U **path, U how, U one) { return re_note_bytes(0xc51580, *path), dev_note(0xc51580, how), dev_note(0xc51580, one), its[0] = dev_next(), dev_next(); }
static U __thiscall stitchwort_opened(U all, U **path, const U *how) { h6_note<0xc17070>(all, how[0]), re_note_bytes(0xc17070, *path); const U its = STITCHWORT_A + dev_next() % 4 * 0x100; *arena<U>(its + 0x10) = dev_next() % 2 ? dev_next() | 2 : dev_next() & ~2u; return ic_p(its); }
static U __fastcall stitchwort_empty(U how) { return dev_note(0xbd0520, how & 0xff), (U)(uintptr_t)re_text("", true); }
static U __thiscall stitchwort_copied(U *to, const char *from, U many) {
    dev_note(0xbcfa40, many);
    U &next = *arena<U>(0x2c);
    char *const room = arena<char>(next);
    next += 0x40;
    for (U k = 0; k < many; k++) dev_note(0xbcfa40, (U)(uint8_t)from[k]), room[k] = from[k];
    return room[many] = 0, to[0] = 1, to[1] = many, to[2] = many + 1, to[3] = (U)(uintptr_t)room, (U)(uintptr_t)to;
}
static U __thiscall stitchwort_half(U *to, U **name, U size, U room) { h6_note<0xc18a70>((U)(uintptr_t)to, size, room), re_note_bytes(0xc18a70, *name); for (U k = 0; k < 9; k++) to[k] = dev_next(); *(uint8_t *)&to[7] = dev_next() % 2; return (U)(uintptr_t)to; }
static U __cdecl stitchwort_freed(U what) { return dev_note(0xbce010, what), dev_next(); }
static void stitchwort_sound(Rng &r) {
    static const char *const NAMES[] = {"Rides\\Loud.wav", "a.ogg", "ab", "", "abc", "Sound.Z@[", "music.WMA", "x{`.az"};
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(0x60) = wordy_text(NAMES[r.range(0, 7)], true), rpv_global(0x13e33ac) = r.next();
    ic_self(0x20) = ic_p(STITCHWORT_B), *arena<U>(STITCHWORT_B + 0x44) = r.range(0, 2) ? r.next() : ~0u, ic_self(0x2c) = r.range(0, 1) ? ic_p(STITCHWORT_C) : 0;
    for (U k = 0; k < 4; k++) if (r.range(0, 2) == 0) *arena<U>(STITCHWORT_A + k * 0x100 + 0x44) = ~0u;
}
// a track
static U __fastcall stitchwort_watches(U *its) { for (U k = 0; k < 11; k++) its[k] = k; return dev_note(0x5d10b0, 1), dev_next(); }
static U __thiscall stitchwort_watched(U self, const U *who) { h6_note<0x4ee440>(self, who[0], who[1], who[11]); return dev_next(); }
static U stitchwort_who() { const U *const who = (const U *)(uintptr_t)*arena<U>(STITCHWORT_A + 0x24); return who ? who[0] : 0; }
static U __thiscall stitchwort_finds_from(U found, U what) { h6_note<0x5d1f20>(found, what, stitchwort_who()); if (dev_next() % 2) *arena<U>(STITCHWORT_A + 0x28) = 0; return dev_next(); }
static U __thiscall stitchwort_finds(U track, U found, U at_start, U changed, U a, U b, U c, U d, U e, U f, U g, U h, U i, U j) {
    h6_note<0x5e8480>(track, found, at_start, changed, a, b, c, d), h6_note<0x5e8481>(e, f, g, h, i, j, stitchwort_who());
    return *arena<U>(STITCHWORT_A + 0x28) = dev_next() % 3 == 0, dev_next();
}
static U __thiscall stitchwort_finds_piece(U track, U found, U piece, U at_start) { h6_note<0x5db9f0>(track, found, piece, at_start, stitchwort_who()); return dev_next(); }
static U __thiscall stitchwort_shows(U self, U found) { h6_note<0x4ef940>(self, found, stitchwort_who(), ic_self(0x144)); return dev_next(); }
static U __thiscall stitchwort_kind(U part) { return h6_note<7004370>(part), ic_p(STITCHWORT_C); }
static void stitchwort_track(Rng &r) {
    strewn_args(r, 0);
    U *const a = arena<U>(0x60);
    a[0] = r.range(0, 1) ? r.next() : 0, a[1] = r.range(0, 1) ? r.next() : 0, a[2] = (r.next() & ~0xffu) | (U)r.range(0, 1), a[3] = r.next();
    ic_self(0x5d0) = (U)r.range(0, 9), ic_self(0x5d4) = ic_p(STITCHWORT_D), ic_self(0x5d8) = ic_p(STITCHWORT_A), *arena<U>(STITCHWORT_A + 4) = ic_p(STITCHWORT_A + 0x100), *arena<U>(STITCHWORT_A + 0x104) = 0x1c, *arena<U>(STITCHWORT_A + 0x24) = 0;
    ic_self(0x144) = (U)r.range(3, 4), ic_self(0x660) = r.range(0, 4) ? ic_p(STITCHWORT_B) : 0, *arena<uint8_t>(IC_SELF + 0x668) = (uint8_t)r.range(0, 1), ic_self(0x5cc) = ic_p(STITCHWORT_E), *arena<U>(STITCHWORT_E + 0x6f4) = ic_p(STITCHWORT_F), *arena<U>(STITCHWORT_F + 0xe8) = (U)r.range(0, 1);
    rpq_table(STITCHWORT_B + 0x40, swift_table(0), {{0x94, (void *)stitchwort_kind}});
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
            {0x666020, stitchwort_list, nothing, {AUC(402f70, AuAt<STITCHWORT_F>), {0x6acbd0, (void *)stitchwort_row}, AU(694e90, AuAny, AuW, AuIn<4>, AuW), AU(be7450, AuAny, AuW, AuIn<4>), AU(6a3e90, AuAny, AuW), AU(6a41c0, AuAny, AuW), AU(6a4260, AuAny, AuW)}, {}, 20000},
            {0xcf0400, stitchwort_meshes, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; }, {{0xbcdfc0, (void *)re_alloc}, {0x42d200, (void *)stitchwort_plain}, {0x42dd30, (void *)stitchwort_coloured}, AU(465860, AuAny, AuW), AU(ce1390, AuMaybe<STITCHWORT_B>, AuW), {0xcc1f30, (void *)stitchwort_made}, AU(cc1c60, AuAny, AuW), {0x5bab50, (void *)stitchwort_faded}, {0x8534a0, (void *)stitchwort_set}, AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW), AU(cc2090, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x13d0db8, 0x1103be0, 0x1310e60, 0x1106e38}, 20000},
            {0x6b64b0, stitchwort_map, [](void *fn) { return ((U(__fastcall *)(U, U))fn)(*arena<U>(0x60), *arena<U>(0x64)); }, {{0xbcdfc0, (void *)re_alloc}, AU(48a400, AuFirst, AuW), {0x488290, (void *)stitchwort_sought}, {0x48c620, (void *)stitchwort_stands}, {0x4882d0, (void *)stitchwort_sought_ended}, {0x7232c0, (void *)stitchwort_map_made}, AU(800860, AuAny, AuW), {0x8d63a0, (void *)betony_land}, AU(8d41b0, AuAny, AuW, AuW, AuW)}, {0x12f4634, 0x130625c, 0x1339fb4, 0x1311650}, 40000},
            {0xb198b0, stitchwort_herd, [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, *arena<U>(0x60), *arena<U>(0x64)); }, {{0xbcdfc0, (void *)re_alloc}, AU(800860, AuAny, AuW), {0x8d63a0, (void *)betony_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), {0xb448b0, (void *)stitchwort_turn}, {0x8bcc90, (void *)stitchwort_near_square}, AUC(491140, AuAt<HERD_AREAS>), {0xb37f70, (void *)stitchwort_kind_of}, {0xbce970, (void *)stitchwort_same}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x1311650}, 40000},
            {0xb19570, stitchwort_animal, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); }, {{0xbcdfc0, (void *)re_alloc}, AU(800860, AuAny, AuW), {0x8d63a0, (void *)betony_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), {0xb18de0, (void *)stitchwort_about}, AU(b448b0, AuAt<STITCHWORT_B>, AuW), AU(b75820, AuAny, AuW, AuIn<3>, AuW, AuW), AUC(b79110, AuAt<STITCHWORT_A>), {0x8bcc90, (void *)stitchwort_square}, AUC(475180, AuFloat), AU(b18f40, AuFirst, AuW, AuW, AuW, AuW), AUC(bce000, AuAny, AuW)}, {0x1311650, 0x13d0038, 0x13ceee8}, 40000},
            {0x916620, stitchwort_lights, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {AU(916580, AuAny, AuW), AU(916310, AuAny, AuW, AuW), {0x9130a0, (void *)stitchwort_near}}, {0x10edba0, 0x10edd08, 0x13d0db8, 0x10f0bb4, 0x10f0bb0, 0x10f0bac, 0x10f0ba8, 0x10f0b38, 0x10f0b3c, 0x10f0b88}, 40000},
            {0xc18df0, stitchwort_sound, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)); }, {{0xbcdfc0, (void *)re_alloc}, {0xc51580, (void *)stitchwort_opening}, {0xc17070, (void *)stitchwort_opened}, {0xc51600, (void *)&hogweed_ended<0xc51600>}, AU(c55050, AuAny, AuW), AU(c501d0, AuAny, AuW, AuW), AUC(c53980, AuAny), AU(c502a0, AuAny, AuW, AuW), AU(c50aa0, AuAny, AuW), {0xbd0520, (void *)stitchwort_empty}, {0xbcfa40, (void *)stitchwort_copied}, {0xc18a70, (void *)stitchwort_half}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x13e33ac}, 20000},
            {0x4f5530, stitchwort_track, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {{0x5d1f20, (void *)stitchwort_finds_from}, AU(4f3980, AuAny, AuW), {0x5d10b0, (void *)stitchwort_watches}, {0x4ee440, (void *)stitchwort_watched}, {0x5db9f0, (void *)stitchwort_finds_piece}, AU(5d1590, AuAny, AuW), AU(5d15a0, AuAny, AuW), AU(5d15b0, AuAny, AuW), AU(5d15c0, AuAny, AuW), {0x4ef940, (void *)stitchwort_shows}, AU(5bdd90, AuAny, AuW), AU(5bdd80, AuAny, AuW), AU(4edc80, AuAny, AuW, AuW, AuW, AuW, AuW), AU(5ea110, AuAny, AuW, AuB, AuW), {0x5e8480, (void *)stitchwort_finds}, AU(5d4fd0, AuMaybe<STITCHWORT_B>, AuW), AU(5d5030, AuMaybe<STITCHWORT_B>, AuW), AU(4edf70, AuAny, AuW, AuW, AuW), AU(4edcd0, AuAny, AuW, AuW), AU(4f1740, AuAny, AuW, AuW), AU(4f5060, AuAny, AuW), AU(4f41c0, AuAny, AuW, AuB)}, {}, 40000},
        });
    }
#endif
