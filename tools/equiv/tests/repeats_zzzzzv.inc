// Thirty-four functions: squares changed, paths, a pointer's thing, a shader's constants, sides closed, texts joined, kinds copied, cars and bursts ended, deeds, a ghost, a finder, parts read, tiles,
// columns, shapes, fields, an animal watched, runs of points, squares put, letters, things put down (forever/src/rewrite/repeats_zzzzzv.cpp).
#if EQUIV_PART == 1
static void burdock_ended(U at, U table) { rpq_table(at, table, {AUV(0, 7003163, AuAny, AuW, AuW)}); }
static void *__cdecl burdock_alloc(U size) { return size > 0x90 && dev_next() % 5 == 0 ? (dev_note(0xbcdfc1, size), nullptr) : re_alloc(size); }   // (none at times for the larger things only)
static void burdock_maker(Rng &r, U global) {   // the maker given, or none and the class's own
    arena<U>(0x60)[0] = aspen_or_none(r, 0x15000), rpv_global(global) = ic_p(0x15100), apt_set(0x15004, (uint8_t)(r.range(0, 1) ? r.next() : 0)), apt_set(0x15104, (uint8_t)(r.range(0, 1) ? r.next() : 0));
    for (U at : {0x15000u, 0x15100u}) rpq_table(at, swift_table(7), {AUV(4, 7003164, AuAny, AuW)});
}
static void burdock_land(Rng &r, U squares) { *arena<U>(AU_A + 0x54) = ic_p(squares), *arena<U>(AU_A + 0x2c) = r.next(); }
// squares changed
static void burdock_changes(Rng &r) {
    strewn_args(r, 0), burdock_land(r, 0x14000), rpq_table(0x14000, swift_table(0), {AUV(0xc, 7003165, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}), apt_set(0x14004, (uint8_t)r.range(4, 9)), apt_set(0x14005, (uint8_t)r.range(4, 9)), *arena<U>(0x14024) = ic_p(0x14100), rpv_global(0x10f0ab4) = ic_p(0x14a00), clover_ring(0x14a00, 0x14a10);
    const int left = r.range(-1, 7), top = r.range(-1, 7);
    ic_self(4) = (U)left, ic_self(8) = (U)(left + r.range(-1, 3)), ic_self(0xc) = (U)top, ic_self(0x10) = (U)(top + r.range(-1, 3));
    for (U k = 0; k < 81; k++) *arena<U>(0x14114 + k * 0x18) = r.range(0, 2) ? 0 : ic_p(0x15000 + k * 0x20);
}
// paths
static U __thiscall burdock_rows(U *list, U many) { return h6_note<0xb9baf0>((U)(uintptr_t)list, many), list[0] = ic_p(0x14000), list[1] = many, dev_next(); }
static void burdock_paths(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 4), ic_self(0x2c) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 8) = r.range(0, 1) ? ic_p(0x14100 + k * 0x20) : 0;
}
// what is pointed at
static void burdock_pointed(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = aspen_or_none(r, 0x15000), quick_link(0x238, 0), ic_self(0x23c) = ic_p(0x1c000), rpv_global(0x130638c) = 0, burdock_land(r, 0x14000), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, (U)r.range(0, 1), 1), *arena<U>(0x10efc) = r.next();
}
// a shader's constants
static void burdock_constants(Rng &r) {
    static const uint8_t KINDS[] = {2, 4, 8, 9, 10, 11, 12, 8, 2, 11, 12};
    strewn_args(r, 4);
    for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = ic_p((const U[]){0x14100, 0x14400, 0x14600, 0x15000}[k]), *arena<U>(0x14604 + k * 4) = ic_p(0x14700 + k * 0x100), apt_set(0x14000 + k * 2, (uint16_t)(r.range(0, 3) << 14 | r.range(0, 8) * 4));
    ic_self(8) = ic_p(0x14000), ic_self(0xc) = (r.next() & ~0xffffu) | (U)r.range(0, 2), *arena<U>(0x14138) = ic_p(0x14200), *arena<U>(0x14404) = (U)r.range(0, 5), *arena<U>(0x14408) = ic_p(0x14500);
    for (U k = 0; k < 3; k++) *arena<U>(0x14200 + k * 4) = ic_p(0x14210 + k * 0x10), *arena<U>(0x14214 + k * 0x10) = ic_p(0x14300 + k * 0x10);
    for (U k = 0; k < 0x30; k++) apt_set(0x14300 + k, KINDS[r.range(0, 10)]);
    for (U k = 0; k < 5; k++) apt_set(0x14500 + k * 8, (uint16_t)r.range(0, 3)), apt_set(0x14502 + k * 8, (uint16_t)r.range(0, 3)), apt_set(0x14504 + k * 8, (uint16_t)r.range(0, 7));
    for (U at = 0x14700; at < 0x14b00; at += 4) *arena<float>(at) = r.range(0, 9) ? (float)r.range(-500, 1500) / 1000 : 0.f;
}
// sides
static U __thiscall burdock_beside(U self, U *corners, U x, U z) { h6_note<7003166>(self, x, z); for (U k = 0; k < 4; k++) for (U i = 0; i < 3; i++) corners[k * 4 + i] = dev_next(); return dev_next(); }
static void burdock_side(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x14100), arena<U>(0x60)[1] = (U)r.range(-1, 200), arena<U>(0x60)[2] = (U)r.range(-1, 200), ic_self(0x50) = ic_p(AU_A), burdock_land(r, 0x14000), rpq_table(0x14000, swift_table(0), {{0x2c, (void *)burdock_beside}});
    if (r.range(0, 5) == 0) arena<U>(0x60)[r.range(1, 2)] = 0;
}
// names
static void burdock_names(Rng &r) {
    strewn_args(r, 0), ic_self(0x1c) = (U)r.range(-1, 3), ic_self(0x20) = ic_p(0x14000);
    for (U k = 0; k < 3; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x80), *arena<U>(0x14140 + k * 0x80) = wordy_any(), *arena<U>(0x14148 + k * 0x80) = r.range(0, 2) ? 0 : r.next() | 1;
}
static U __thiscall burdock_things(U *list, U many) { return h6_note<0xae4f40>((U)(uintptr_t)list, many), list[0] = ic_p(0x14200), list[1] = many, dev_next(); }
static U __thiscall burdock_texts(U *list, U many) { return h6_note<0x460e80>((U)(uintptr_t)list, many), list[0] = ic_p(0x14300), list[1] = many, dev_next(); }
static void burdock_copied(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14040) = ic_p(0x14100), *arena<U>(0x14044) = *arena<U>(0x1404c) = (U)r.range(0, 3), *arena<U>(0x14048) = ic_p(0x14180), rpv_global(0x13ce570) = 0, rpv_global(0x13ce590) = r.next();
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7;
    for (U k = 0; k < 3; k++) {
        *arena<U>(0x14204 + k * 0x1c) = ic_p(0x1c000 + k * 0x40), *arena<U>(0x1c00c + k * 0x40) = ic_p(0x15000), *arena<U>(0x14214 + k * 0x1c) = ic_p(0x14600 + k * 0x80), apt_byte(r, 0x14218 + k * 0x1c, 1);
        *arena<U>(0x14180 + k * 4) = wordy_any(), *arena<U>(0x14300 + k * 4) = r.range(0, 3) ? wordy_any() : *arena<U>(0x14180 + k * 4);
    }
}
static const U BURDOCK_DIRT[] = {0x1304d88, 0x12fbe08, 0x12ff090, 0x1304da4, 0x12f8e38, 0x13005c8};
static void burdock_dirt(Rng &r) {
    strewn_args(r, 1);
    for (U k = 0; k < 6; k++) rpv_global(BURDOCK_DIRT[k]) = aspen_or_none(r, 0x14000 + k * 0x20), spelt_words(0x14000 + k * 0x20, re_one_of(RE_WORDS));
}
// a car
static void burdock_car(Rng &r) {
    strewn_args(r, 0), nt_handles(), quick_link(0x1d4, 0), ic_self(0x1d8) = ic_p(0x1c000), ic_self(0x1c8) = wordy_any(), ic_self(0x1cc) = r.range(0, 5) ? wordy_any() : ic_self(0x1c8), ic_self(0x20c) = r.range(0, 1) ? ~0u : (U)r.range(0, 9), rpv_global(0x12f4e4c) = r.next();
    if (ic_self(0x1c8) == ic_self(0x1cc)) ++*(U *)(uintptr_t)ic_self(0x1c8);
    for (U k = 0; k < 4; k++) ic_self(0x1fc + k * 4) = (U)r.range(-2, 5);
}
// who is watched
static void burdock_watched(Rng &r) {
    strewn_args(r, 0), ic_self(0x114) = (U)r.range(0, 5), ic_self(0x118) = ic_p(0x14000), *arena<U>(0x14200) = wordy_any(), rpv_global(0x1302ba0) = aspen_or_none(r, 0x14400), spelt_words(0x14400, "None");
    rpq_table(0x14000, swift_table(0), {AUV(0x90, 7003167, AuAny, AuW, AuW), AUV(0x84, 7003168, AuMaybe<0x14300>, AuW)}), rpq_table(0x14048, swift_table(1), {AUV(0, 7003169, AuAny, AuW, AuW)});
}
// a window
static U __thiscall burdock_window(U self, U none, U **title, U whom, U owner) { return h6_note<0x4237f0>(self, none, whom, owner), nb_note(0x4237f0, *title), ic_p(0x15000); }
static void burdock_custom(Rng &r) { strewn_args(r, 0), rpv_global(0x12f81ac) = r.next(), rpq_table(0x15000, swift_table(0), {AUV(0xf4, 7003170, AuAny, AuW)}); }
// deeds
static void burdock_deed(Rng &r) {
    strewn_args(r, 6);
    const U first = arena<U>(0x60)[0];
    burdock_maker(r, 0x1305d6c), arena<U>(0x60)[2] = arena<U>(0x60)[0], arena<U>(0x60)[0] = first, arena<U>(0x60)[3] = ic_p(0x14000), arena<U>(0x60)[4] = ic_p(0x14200), arena<U>(0x60)[5] = ic_p(0x14280), rpv_global(0x1305d5c) = ic_p(0x14400), *arena<U>(0x14434) = ic_p(0x14500), clover_ring(0x14500, 0x14510);
}
static void burdock_ghost(Rng &r) { strewn_args(r, 3), nt_handles(), burdock_maker(r, 0x13414e8), rpv_global(0x10ec9e4) = r.next(); }
static void burdock_finder(Rng &r) {
    strewn_args(r, 3);
    const U first = arena<U>(0x60)[0];
    burdock_maker(r, 0x1310ea0), arena<U>(0x60)[1] = arena<U>(0x60)[0], arena<U>(0x60)[0] = first;
}
// a link placed
static void burdock_link(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14008) = ic_p(0x14100), clover_ring(0x14000, 0x14010), burdock_land(r, 0x14080), ic_self(0x64) = (U)r.range(3, 7), ic_self(0x68) = (U)r.range(3, 7), ic_self(0x6c) = ic_p(0x14200), ic_self(0x74) = ic_p(0x15000), rpv_global(0x13d0634) = 0;
    if (r.range(0, 1)) *arena<U>(0x14000) = *arena<U>(0x14004) = 0;
    tarn_class<0x10e00>(r, 0x15f00, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7, *arena<U>(0x1c00c) = ic_p(0x15f00), *arena<U>(0x15fc4) = ic_p(0x15e00), clover_ring(0x15e00, 0x15e10);
    for (U k = 0; k < 49; k++) *arena<U>(0x14200 + k * 0x18) = (U)r.range(0, 3);
    for (U k = 0; k < 5; k++) {
        const U ref = 0x15000 + k * 0xb8 + 0x5c - 0xb8, held = 0x15400 + k * 0x100;
        *arena<U>(ref + 4) = ic_p(0x1c000), *arena<U>(ref + 0x14) = ic_p(held), apt_byte(r, ref + 0x18, 1), *arena<U>(held + 0xc4) = ic_p(held + 0xd0), clover_ring(held + 0xd0, held + 0xe0);
    }
}
// parts of cars
static void burdock_parts(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1341614) = 0, *arena<U>(0x1c00c) = 0, *arena<U>(0x1c04c) = ic_p(0x15000), *arena<U>(0x1c08c) = ic_p(0x15400), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), tarn_class<0x11000>(r, 0x15400, swift_table(1), {}, 0, 1);
}
static void burdock_chase(Rng &r) { strewn_args(r, 0), ic_self(0x78) = (U)r.range(3, 11); }
// a tile
static U __thiscall burdock_tile_of(U self, U **name) { return h6_note<0x878090>(self), nb_note(0x878090, *name), dev_next(); }
static void burdock_tile(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(0, 4), arena<U>(0x60)[2] = (U)r.range(0, 4), arena<U>(0x60)[3] = ic_p(0x14080), *arena<U>(0x1409c) = ic_p(0x14100), *arena<U>(0x140ac) = (U)r.range(0, 3), *arena<U>(0x14110) = 5, *arena<U>(0x14118) = ic_p(0x14200), strcpy(arena<char>(0x14800), re_one_of(RE_WORDS));
    for (U k = 0; k < 25; k++) *arena<U>(0x14200 + k * 0x14) = r.range(0, 3) ? r.next() | 2 : r.next() & ~2u, *arena<U>(0x14210 + k * 0x14) = (U)r.range(0, 8);
}
// columns
static void burdock_columns(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 5), ic_self(0x164) = (U)r.range(0, 4), ic_self(0x168) = (U)r.range(-1, 5), ic_self(0x190) = ic_p(0x14000);
    for (U k = 0; k < 6; k++) *arena<U>(0x14000 + k * 8) = aspen_or_none(r, 0x14200 + k * 0x10), burdock_ended(0x14200 + k * 0x10, swift_table(0));
}
// a shape
static U __thiscall burdock_shape_named(U self, U, U which) { return h6_note<7003171>(self, which), dev_next(); }
static U __thiscall burdock_shape_kept(U *slot, const U *ref) { return dev_note(0x82e010, ref[0]), slot[1] = ic_p(0x1c000 + dev_next() % 3 * 0x40), slot[5] = dev_next(), apt_set(IC_SELF + 0x18c, (uint8_t)(dev_next() % 2)), dev_next(); }
static U *__thiscall burdock_shape_of(U *ref, U from) { return dev_note(0x82e160, from), ref[0] = dev_next(), ref; }
static U __thiscall burdock_shape_gone(U *ref) { return dev_note(0x40f730, ref[0]), dev_next(); }
static void burdock_shape(Rng &r) {
    strewn_args(r, 0), ic_self(0x178) = ic_p(0x1c000), ic_self(0x188) = aspen_or_none(r, 0x14800), apt_byte(r, IC_SELF + 0x18c, 1), ic_self(0x190) = (U)r.range(-1, 5), ic_self(0x84) = ic_p(0x14000), rpq_table(0x14008, swift_table(2), {{8, (void *)burdock_shape_named}}), rpv_global(0x130ab8c) = 0;
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 2) ? ic_p(0x15000) : 0;
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 0, 1);
}
// fields
static U __fastcall burdock_field(U stream, U *field) { static const char *const NAMES[] = {"Age", "x", "Colour"}; return dev_note(0x806610, stream), field[0] = dev_next(), field[1] = dev_next(), strcpy((char *)(field + 4), NAMES[dev_next() % 3]), dev_next(); }
static U __fastcall burdock_field_kind(const char *const *name, U look, U many, U *which, uint8_t *) { return ra_letters(0x807970, *name), dev_note(0x807970, look), dev_note(0x807970, many), *which = dev_next() % 3, dev_next() % 4 ? 1 : 0; }
static void burdock_fields(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), arena<U>(0x60)[2] = (U)r.range(0, 4), *arena<U>(0x1400c) = ic_p(0x14100);
    for (U k = 0; k < 3; k++) *arena<U>(0x14100 + k * 4) = aspen_or_none(r, 0x14200 + k * 0x10), rpq_table(0x14200 + k * 0x10, swift_table(0), {AUV(4, 7003172, AuAny, AuW, AuX, AuW, AuW, AuW)});
}
// an animal
static void burdock_animal(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), apt_byte(r, IC_SELF + 0xd4, 1), apt_byte(r, 0x140fd, 1), *arena<U>(0x14294) = ic_p(0x14300), *arena<U>(0x14300) = r.range(0, 3) ? ic_p(0x14310) : 0, *arena<U>(0x14310) = r.range(0, 1) ? ic_p(0x14320) : 0, *arena<U>(0x14320) = 0;
}
// runs of points
static void burdock_runs(Rng &r) {
    const U many = (U)r.range(1, 6);
    strewn_args(r, 3), arena<U>(0x60)[1] = (U)r.range(0, 50), arena<U>(0x60)[2] = ic_p(0x18200), rpv_global(0x12f84cc) = ic_p(0x14000), rpv_global(0x12f84d0) = many, rpv_global(0x12f84bc) = (U)r.range(0, 100), rpv_global(0x12f85ec) = r.next(), rpv_global(0x12f85f0) = (U)r.range(0, 150), rpv_global(0x12f8614) = ic_p(0x18400), rpv_global(0x12f861c) = (U)r.range(1, 3);
    rpv_global(0x10eedb4) = (rpv_global(0x10eedb4) & ~0xffffu) | (r.range(0, 1) ? 0xffffu : (U)r.range(0, (int)many - 1)), rpv_global(0x10eedcc) = (U)r.range(0, (int)many - 1) << 16 | (r.range(0, 1) ? 0xffffu : (U)r.range(0, (int)many - 1));
}
// a square put
static void burdock_square(Rng &r) {
    strewn_args(r, 5), ic_self(0) = ic_p(0x14000);
    for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = ic_p(0x18000 + k * 0x20);
    for (U k = 0; k < 2; k++) *arena<U>(0x14008 + k * 0x1fb4) = (U)r.range(0, 60), *arena<U>(0x1400c + k * 0x1fb4) = (U)r.range(0, 90);
}
static void burdock_letter(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 6), ic_self(0x124) = ic_p(0x14000), *arena<U>(0x14000) = wordy_any(); }
// things put down
static void burdock_put_down(Rng &r) {
    strewn_args(r, 4), burdock_maker(r, 0x12f4f78), rpv_global(0x13ce6b0) = ic_p(0x15100), arena<U>(0x60)[1] = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {AUV(0xa8, 7003173, AuAt<0x14100>, AuW, AuW)}), rpv_global(0x12f8084) = aspen_or_none(r, AU_B), rpv_global(0x1302d7c) = r.next();
}
static void burdock_asker(Rng &r) { strewn_args(r, 3), burdock_maker(r, 0x12f56ec); }
static void burdock_advert(Rng &r) { strewn_args(r, 5), burdock_maker(r, 0x1103a80), rpv_global(0x10ec9e8) = r.next(), arena<U>(0x60)[3] = wordy_any(), arena<U>(0x60)[4] = wordy_any(); }
// a visitor
static void burdock_visitor(Rng &r) {
    strewn_args(r, 0), *arena<float>(IC_SELF + 0x7c) = (float)r.range(-3, 3), ic_self(0xa0) = (U)r.range(9, 11), ic_self(0x6c) = wordy_text(r.range(0, 1) ? "" : "Rock"), rpv_global(0x1106c54) = aspen_or_none(r, 0x14000), rpv_global(0x12f4e4c) = r.next();
}
// a burst
static void burdock_burst(Rng &r) {
    strewn_args(r, 0), clover_ring(IC_SELF + 0xd8, 0x14f00), ic_self(0xe4) = (U)r.range(-2, 2), ic_self(0xe8) = (U)r.range(0, 2), rpv_global(0x133a380) = r.next(), rpv_global(0x13ce628) = 0, ic_self(0x4c) = ic_p(0x14000), *arena<U>(0x1400c) = aspen_or_none(r, 0x15000), apt_byte(r, IC_SELF + 0x10c, 1);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0x1c, 7003174, AuAny, AuW)}, 1, 0), *arena<U>(0x10e18) = 7;
}
// a pair
static U __thiscall burdock_title(U *self, U a, U b, U how) { return h6_note<0x6ab2a0>((U)(uintptr_t)self, a, b, how), self[0x45] = wordy_any(), (U)(uintptr_t)self; }
static void burdock_pair(Rng &r) {
    static const U WHERE[] = {0x14000, 0x14100, 0x14010, 0, 0x14020, 0x14030};
    strewn_args(r, 9), *arena<U>(0x14000) = wordy_any(), *arena<U>(0x14010) = wordy_any();
    for (U k = 0; k < 6; k++) if (WHERE[k]) arena<U>(0x60)[k] = ic_p(WHERE[k]);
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
            {0x8e4070, burdock_changes, nothing, {known, AUC(40a090, AuAt<AU_A>), AUF(8fb270, AuAny, AuB, AuB, AuW, AuW), AU(8e3250, AuAny, AuW, AuW)}, {0x10f0ab4}, 20000},
            {0xb9e690, burdock_paths, answers_of, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AU(6c3be0, AuAny, AuW), {0xb9baf0, (void *)burdock_rows}}, {}, 10000},
            {0x717050, burdock_pointed, given, {known, handle, no_handle, let_go, AU(716d20, BasilMostly, AuW, AuW), AU(716da0, AuAny, AuW, AuW), AUC(40a010, AuAt<0x14100>), AUC(40a090, AuAt<AU_A>), AU(8bc450, AuAny, AuW, AuB)}, {0x130638c}, 20000},
            {0xbde370, burdock_constants, given_four, {AU(b96f90, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 40000},
            {0x419d90, burdock_side, given_four, {known, AU(419920, AuAny, AuW, AuIn<16>, AuIn<5>, AuW)}, {}, 20000},
            {0x419f10, burdock_side, given_four, {known, AU(419920, AuAny, AuW, AuIn<16>, AuIn<5>, AuW)}, {}, 20000},
            {0xa2ab50, burdock_names, writes, wordy_texts({room, {0x403be0, (void *)brief_with_letters}}), {}, 10000},
            {0xae6130, burdock_copied, answers_of, wordy_texts({AU(800a80, AuAny, AuW, AuW, AuW, AuW), {0xae4f40, (void *)burdock_things}, {0x460e80, (void *)burdock_texts}, AU(ae1620, AuAny, AuW, AuW)}), {0x13ce570, 0x13ce590}, 10000},
            {0xa89220, burdock_dirt, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(arena<void>(BRIGHT_OUT), *arena<U>(0x60)); }, wordy_texts({AU(a883a0, AuUpTo<8>, AuW, AuW)}), {0x1304d88, 0x12fbe08, 0x12ff090, 0x1304da4, 0x12f8e38, 0x13005c8}, 10000},
            {0x5880e0, burdock_car, nothing, wordy_texts({let_go, AU(4ad740, AuAny, AuW), AUC(47dbd0, AuAny), AU(734360, AuAny, AuW, AuW), AU(4cde30, AuAny, AuW, AuW), AU(4c48d0, AuAny, AuW)}), {0x12f4e4c}, 10000},
            {0x7e3ae0, burdock_watched, writes, wordy_texts({AUF(444f10, AuAny, AuW, AuB, AuW), AU(4c0850, AuAt<0x14200>, AuW)}), {0x1302ba0}, 10000},
            {0x674180, burdock_custom, nothing, wordy_texts({{0xbcdfc0, (void *)burdock_alloc}, {0x6a39d0, (void *)moss_titled}, {0x4237f0, (void *)burdock_window}, AU(6728b0, AuAny, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW)}), {0x12f81ac}, 5000},
            {0x6b3190, burdock_deed, answers_five, with(makers, {AU(6af6c0, AuAny, AuW, AuW), AU(bd2740, AuAny, AuW), AU(6af710, AuAny, AuW, AuW, AuW), AU(6b2880, AuAny, AuW), AU(bd3750, AuAny, AuW, AuW)}), {0x1305d6c, 0x1305d5c}, 20000},
            {0x6b2ff0, burdock_deed, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, with(makers, {AU(6af6c0, AuAny, AuW, AuW), AU(bd2740, AuAny, AuW), AU(6af710, AuAny, AuW, AuW, AuW), AU(bd34e0, AuAny, AuW, AuW), AU(bd3750, AuAny, AuW, AuW)}), {0x1305d6c, 0x1305d5c}, 20000},
            {0x9c48e0, burdock_ghost, answers_three, with(makers, {no_handle, AU(cd2b30, AuAny, AuW, AuW), AU(800a80, AuAny, AuW, AuW, AuW, AuW), AU(cdee80, AuAny, AuW, AuW)}), {0x13414e8, 0x10ec9e4}, 20000},
            {0xb9f740, burdock_link, given, {known, AUC(40a090, AuAt<AU_A>), AU(843c30, AuAny, AuW, AuOut<3>), {0x8bcc90, (void *)mugwort_where}}, {0x13d0634}, 20000},
            {0x86df00, burdock_finder, answers_three, with(makers, {AU(48c9c0, AuAny, AuW, AuW, AuIn<2>), AU(4749d0, AuAny, AuW), AU(86d880, AuAny, AuW)}), {0x1310ea0}, 20000},
            {0x9d4800, burdock_parts, [](void *fn) { return ((U(__cdecl *)())fn)(); }, wordy_texts({alloc, narrow, unlinked, let_go, AU(be45e0, BasilMostly, AuX), {0x803d30, (void *)yucca_found}, AU(9d4420, AuFirst, AuW, AuW, AuW, AuW)}), {0x1341614}, 5000},
            {0xb13c50, burdock_chase, writes, wordy_texts({called, ref_gone}), {}, 5000},
            {0x8781c0, burdock_tile, answers_four, wordy_texts({AU(827ef0, AuMaybe<0x14800>, AuW), {0x878090, (void *)burdock_tile_of}}), {}, 10000},
            {0x690150, burdock_columns, given, {all_there, AU(6b0e30, AuAny, AuW), AU(68f810, AuAny, AuW, AuW), AU(67be80, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW), AU(67ab70, AuAny, AuW), AU(67a940, AuAny, AuW, AuW), AU(68faf0, AuAny, AuW, AuW), AU(68f990, AuAny, AuW)}, {}, 20000},
            {0x830210, burdock_shape, answers, {AUC(4751e0, AuAny), AUF(7f4f10, AuAny, AuW, AuW, AuW), {0x82e160, (void *)burdock_shape_of}, {0x82e010, (void *)burdock_shape_kept}, {0x40f730, (void *)burdock_shape_gone}}, {0x130ab8c}, 20000},
            {0x808bf0, burdock_fields, answers_four, {alloc, {0xbcdfd0, (void *)re_alloc}, {0x806610, (void *)burdock_field}, {0x807970, (void *)burdock_field_kind}, AU(806960, AuFirst, AuW, AuW, AuW, AuW)}, {}, 10000},
            {0xb7e990, burdock_animal, given, {handle, unlinked, let_go, AU(b7a5a0, AuAny, AuW), AU(b34b80, AuUpTo<10>, AuW), AU(b34b10, AuUpTo<10>, AuW), AU(b37ca0, AuAt<0x14200>, AuW), AU(b354d0, AuAt<0x14400>, AuW, AuX), {0x44e540, (void *)&auc_assigned<0x44e540>}, AU(b7c9a0, AuAny, AuW, AuW)}, {}, 20000},
            {0x695e80, burdock_runs, row_of, {AU(6930b0, AuAny, AuW, AuW), AU(691d80, BasilMostly, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(46f560, AuAny, AuW, AuW)}, {0x10eedb4, 0x10eedcc, 0x12f84cc, 0x12f84d0, 0x12f84bc, 0x12f85ec, 0x12f85f0, 0x12f8614, 0x12f861c}, 10000},
            {0x445d40, burdock_square, given_five, {AU(445af0, AuUpTo<2>, AuW, AuW, AuW, AuW)}, {}, 10000},
            {0x6841a0, burdock_letter, given_two, wordy_texts({room, part}), {}, 10000},
            {0x4e2630, burdock_put_down, answers_three, {{0xbcdfc0, (void *)burdock_alloc}, AU(4e1ca0, AuAny, AuW, AuW, AuW, AuW), AU(813fc0, AuFirst, AuW, AuW, AuW), {0x659770, (void *)moss_pointers}, AU(63a8e0, AuAny, AuW, AuW), AU(83f800, AuAny, AuW, AuW, AuW), AU(83dbc0, AuAny, AuW, AuW, AuW, AuW), AU(839170, AuAny, AuW, AuW, AuW), AU(839190, AuAny, AuW, AuW)}, {0x12f4f78, 0x13ce6b0, 0x12f8084, 0x1302d7c}, 20000},
            {0x5f8290, burdock_asker, answers_three, with(makers, {{0xbcdfc0, (void *)burdock_alloc}, AU(6af6c0, AuAny, AuW, AuW), AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), AU(6af710, AuAny, AuW, AuW, AuW)}), {0x12f56ec}, 20000},
            {0x40fb70, burdock_advert, answers_five, wordy_texts(with(makers, {AU(413650, AuAny, AuW, AuW), AU(cd2b30, AuAny, AuW, AuW)})), {0x1103a80, 0x10ec9e8}, 10000},
            {0x4c1d20, burdock_visitor, nothing, wordy_texts({alloc, AUC(444090, AuAt<0x14100>), AU(845e40, AuAny, AuW), AU(4bf730, AuAny, AuW, AuW), AU(4ccde0, AuAny, AuW, AuW), {0x4c0db0, (void *)&wordy_in<0x4c0db0>}, AU(4c0c90, AuAny, AuW), AU(443ee0, AuAny, AuW, AuW, AuW)}), {0x1106c54, 0x12f4e4c}, 10000},
            {0xaf3d80, burdock_burst, nothing, {AU(94eeb0, AuAny, AuW, AuW, AuW), AU(94ef60, AuAny, AuW, AuW), AU(40f730, AuAny, AuW), AU(cd2b50, AuAny, AuW), AU(800940, AuAny, AuW)}, {0x133a380, 0x13ce628}, 20000},
            {0xb08ab0, burdock_put_down, answers_four, {all_there, {0x659770, (void *)moss_pointers}, AU(63d060, AuAny, AuW, AuW), AU(b433a0, AuFirst, AuW, AuW, AuW), AU(b437b0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(b42390, AuAny, AuW), AU(b42380, AuAny, AuW, AuW), AU(63a8e0, AuAny, AuW, AuW)}, {0x12f4f78, 0x13ce6b0, 0x12f8084, 0x1302d7c}, 20000},
            {0x615b60, burdock_pair, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]); }, wordy_texts({all_there, AU(6af7e0, AuAny, AuW, AuW, AuW), {0x6ab2a0, (void *)burdock_title}, {0x403bb0, (void *)brief_with}}), {}, 10000},
        });
    }
#endif
