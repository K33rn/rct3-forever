// Twenty-eight larger functions: a graph's ride, pages drawn, windows begun, sounds and music changed, what a person does, places opened, icons and films made when asked for, a map packed, an engine ended, bursts ended, pools, a skin, sprites, thoughts (forever/src/rewrite/repeats_zzzzzr.cpp).
#if EQUIV_PART == 1
struct ThistleLow { typedef U T; static U out(U) { return dev_next() % 5 - 1; } };   // (none at times)
template <U AT> static U *__thiscall thistle_refer(U *slot, const U *ref) { return dev_note(AT, slot[0]), dev_note(AT, ref[0]), dev_note(AT, ref[5]), dev_note(AT, ref[6] & 0xff), dev_note(AT, h6_at((void *)(uintptr_t)ref[1])), slot; }
// a graph
static U *__fastcall thistle_event(U *event) {
    dev_note(0xcdb780, 1);
    for (U k = 0; k < 6; k++) event[k] = dev_next();
    return event;
}
static U __cdecl thistle_keeper() { return dev_note(0xa63450, 1), ic_p(0x14200); }
static void thistle_graph(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14600), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0x25c) = (U)r.range(0, 3);
    *arena<U>(0x14980) = (U)r.range(-1, 3), *arena<U>(0x14988) = (U)r.range(-1, 3), rpv_global(0x13429a8) = aspen_or_none(r, 0x14000), *arena<U>(0x14048) = aspen_id(r), *arena<U>(0x14248) = aspen_id(r);
    rpq_table(IC_SELF + 0xc, swift_table(0), {AUV(0x14, 7003080, AuAny, AuW)}), rpq_table(IC_SELF + 4, swift_table(1), {AUV(0, 7003081, AuAny, AuW, AuIn<6>)});
    for (U at : {0x14040u, 0x14240u}) rpq_table(at, swift_table(2), {AUV(0, 7003082, AuAny, AuW, AuIn<6>)});
}
// pages
static void thistle_pages(Rng &r) {
    strewn_args(r, 5), apt_set(IC_SELF + 0x3c, (uint8_t)3), ic_self(0x40) = ic_p(0x14000), ic_self(0x48) = (U)r.range(-1, 3), rpv_global(0x13d0db8) = ic_p(0x15200), rpq_table(0x15200, swift_table(0), {AUV(0x44, 7003083, AuAny, AuW, AuW), AUV(0xb8, 7003084, AuAny, AuW, AuW, AuIn<16>)});
    for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = (r.next() & ~0xffu) | (U)r.range(0, 95);
    arena<U>(0x60)[4] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 9; k++) {
        *arena<U>(0x1400c + k * 0x34) = r.next(), *arena<U>(0x14014 + k * 0x34) = ic_p(0x14800 + k * 0x10);
        for (U j = 0; j < 3; j++) *arena<U>(0x14800 + k * 0x10 + j * 4) = aspen_id(r);
    }
}
// two windows
static U __thiscall thistle_window(U room, U a, U b, U c) { return h6_note<0x6ab2a0>(room, a, b, c), *(U *)(uintptr_t)(room + 0x114) = wordy_any(), room; }
static U *__thiscall thistle_joined(U **name, U *to, U with) { return nb_note(0x403bb0, *name), dev_note(0x403bb0, with), *to = wordy_any(), to; }
static void thistle_pair(Rng &r) { strewn_args(r, 8), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14000) = wordy_any(), arena<U>(0x60)[3] = ic_p(0x14010), arena<U>(0x60)[4] = ic_p(0x14020); }
// a sheet
static void thistle_sheet(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 3), ic_self(0x1b8) = (U)r.range(-1, 3), ic_self(0x9c) = ic_p(0x14000), *arena<U>(0x14008) = (U)r.range(-1, 3) << 16 | (r.next() & 0xffff), ic_self(0x1ac) = aspen_or_none(r, 0x14100), rpq_table(0x14100, swift_table(0), {AUV(0, 7003085, AuAny, AuW, AuW)});
    ic_self(0x84) = aspen_or_none(r, 0x14200), rpv_global(0x1106e38) = ic_p(0x15000), *arena<U>(0x15014) = ic_p(0x14300), *arena<U>(0x15018) = (U)r.range(0, 3);
}
// one of three sounds
static void thistle_sound(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = r.range(0, 9) ? (U)r.range(0, 0x13) : (U)r.range(-1, 0x16), ic_self(0x42c) = r.range(0, 7) ? ic_p(0x14000) : 0, ic_self(0x414) = ic_p(0x14100), rpv_global(0x10ee438) = r.range(0, 5) ? ~0u : (U)r.range(0, 9);
    for (U k = 0; k < 0x14; k++) *arena<U>(0x1414c + k * 4) = (U)r.range(-3, 3);
    for (U k = 0; k < 3; k++) ic_self(0x390 + k * 4) = (U)r.range(-2, 3);
    for (U k = 0; k < 2; k++) ic_self(0x7d0 + k * 4) = (U)(r.range(0, 3) == 0);
}
static void thistle_listens(Rng &r) { strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = r.next() & (r.range(0, 1) ? ~0u : 0), rpv_global(0x12f4e54) = ic_p(0x14000); }
// what a person does
static void thistle_doing(Rng &r) {
    strewn_args(r, 0), ic_self(0x190) = (U)r.range(0xc, 0xe), ic_self(0x194) = (U)r.range(3, 10), ic_self(0x1c0) = ic_p(0x14000), *arena<U>(0x1400c) = aspen_id(r);
    U n = 0;
    for (U at : {0x12fe3c4u, 0x12fdcfcu, 0x12fe610u, 0x12fc310u, 0x12f8fc0u}) rpv_global(at) = r.range(0, 4) ? ic_p(0x14100 + n * 0x20) : 0, *arena<U>(0x14100 + n * 0x20) = 'a' + n, n++;
}
// places by chance
static float __thiscall thistle_chance(U self, U which) { return h6_note<0xb9c020>(self, which), (float)(dev_next() & 0xffff) / 65536.0f; }
static U __thiscall thistle_opened(U self, const U *which, const U *chances, U many) {
    h6_note<0xb9c230>(self, many);
    for (U k = 0; k < many; k++) dev_note(0xb9c231, which[k]), dev_note(0xb9c232, chances[k]);
    return dev_next();
}
static void thistle_places(Rng &r) {
    strewn_args(r, 1), rpv_global(0x1342708) = ic_p(0x14000), *arena<U>(0x14000) = r.range(0, 1) ? ic_p(0x14010) : 0, apt_set(0x140b4, (uint8_t)(r.range(0, 5) == 0)), ic_self(0x74) = ic_p(0x15000), ic_self(0x78) = (U)r.range(-1, 4), rpv_global(0x13d0634) = 1;
    if ((int)ic_self(0x78) < 0) ic_self(0x78) = 0;
    for (U k = 0; k < 4; k++) apt_byte(r, 0x15000 + k * 0xb8, 4), swift_ref(r, 0x15000 + k * 0xb8, 0x70, r.range(0, 5) ? ic_p(0x15400 + k * 0x100) : 0, 1, k), rpq_table(0x15440 + k * 0x100, swift_table(0), {AUV(0x14, 7003086, AuMaybe<0x15800>, AuW)});
}
// icons
static U __thiscall thistle_lookup(U library, U **name) { return h6_note<0xbdf160>(library), re_note_bytes(0xbdf160, *name), dev_next(); }
static U __thiscall thistle_find(U **text, const char *what, U from) {
    nb_note(0xbd0960, *text), dev_note(0xbd0960, from);
    for (; *what; what++) dev_note(0xbd0961, (U)*what);
    return dev_next() % 2 ? ~0u : dev_next() % 9;
}
static U __thiscall thistle_icons(U *list, U many) { return h6_note<0x41ba40>((U)(uintptr_t)list, many), list[0] = ic_p(0x15400), list[1] = many, dev_next(); }
static void thistle_film(U film, U k) { apt_set(film + 0x30, (uint16_t)(k + 1)), *arena<U>(film + 0x34) = ic_p(film + 0x40), *arena<U>(film + 0x40) = ic_p(film + 0x44), *arena<U>(film + 0x44) = ic_p(film + 0x48); }
static void thistle_icon(Rng &r) {
    const U built = (U)r.range(0, 3), grown = (U)r.range(0, 3);
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 9) % 4, rpv_global(0x1311614) = ic_p(0x14000), rpv_global(0x1311618) = built, rpv_global(0x131161c) = ic_p(0x14100), rpv_global(0x1311620) = grown;
    arena<U>(0x60)[1] = (U)r.range(arena<U>(0x60)[0] == 1 ? -1 : 0, 3), ic_self(0x10) = ic_p(0x15400), ic_self(0x14) = r.range(0, 2) ? built + grown : 0;
    for (U k = 0; k < 8; k++) *arena<U>(0x15400 + k * 4) = r.range(0, 2) ? 0 : r.next() | 1, *arena<U>(0x14000 + k * 0x14) = ic_p(0x14800 + k * 0x80), *arena<U>(0x14100 + k * 0x14) = ic_p(0x14c00 + k * 0x80), thistle_film(0x14800 + k * 0x80, k), thistle_film(0x14c00 + k * 0x80, k);
}
// told once what it is
static U *__thiscall thistle_kind(U *kind, U of, U at) { return dev_note(0xbeca40, of), dev_note(0xbeca41, at), kind[0] = of, kind[1] = at, kind; }
static void thistle_maker(Rng &r, U global, U arg) {
    if (arg != ~0u) arena<U>(0x60)[arg] = aspen_or_none(r, 0x14800);
    rpv_global(global) = ic_p(0x14900);
    for (U at : {0x14800u, 0x14900u}) rpq_table(at, swift_table(3), {AUV(4, 7003087, AuAny, AuW)}), apt_set(at + 4, (uint8_t)(r.range(0, 2) == 0));
}
static void thistle_numbered(Rng &r) { strewn_args(r, 3), thistle_maker(r, 0x13061dc, 0), rpv_global(0x13061a0) = (U)r.range(0, r.range(0, 4) ? 3 : 12), rpv_global(0x13061a4) = ic_p(0x15000), rpv_global(0x13061a8) = rpv_global(0x13061a0) ? rpv_global(0x13061a0) - (U)r.range(0, 1) : 0, rpv_global(0x10ec9e8) = r.next(); }
static void thistle_piece(Rng &r) {
    strewn_args(r, 2), thistle_maker(r, 0x13063ac, 0), arena<U>(0x60)[1] = ic_p(0x14000), apt_byte(r, 0x14008, 1), *arena<U>(0x1400c) = (U)r.range(-1, 4), *arena<U>(0x14010) = (U)r.range(-1, 4), rpv_global(0x12f468c) = aspen_or_none(r, 0x14100);
    for (U at : {0x14100u, 0x10000u}) *arena<U>(at + 8) = (U)r.range(1, 4), *arena<U>(at + 0xc) = (U)r.range(1, 4), *arena<U>(at + 0x10) = ic_p(0x15000);
}
static void thistle_charts(Rng &r) { strewn_args(r, 1), thistle_maker(r, 0x1305e28, 0), rpv_global(0x1305e20) = aspen_or_none(r, 0x14100), rpq_table(0x14100, swift_table(0), {AUV(0, 7003088, AuAny, AuW, AuW)}), rpv_global(0x10ec9e4) = r.next(); }
// a person stopped
static void thistle_stops(Rng &r) {
    strewn_args(r, 0), apt_byte(r, IC_SELF + 0x444, 9), ic_self(0x190) = (U)(r.range(0, 5) ? r.range(0xc, 0x11) : r.range(0, 0x18)), ic_self(0x194) = (U)r.range(-1, 8), ic_self(0x1c0) = ic_p(0x14000), *arena<U>(0x1400c) = r.range(0, 7) ? ic_p(0x14100) : 0, ic_self(0x4f0) = ic_p(0x14020), *arena<U>(0x1402c) = r.range(0, 7) ? r.next() | 1 : 0;
    ic_self(0x4ac) = aspen_or_none(r, 0x14300), rpq_table(0x14300, swift_table(0), {AUV(0, 7003089, AuAny, AuW, AuW)}), *arena<U>(0x1447c) = r.next(), *arena<U>(0x14458) = r.next();
}
// tools
static void thistle_tools(Rng &r) {
    static const U ALL[] = {7, 0x10, 0x11, 0x12};
    strewn_args(r, 2), arena<U>(0x60)[0] = r.range(0, 5) ? ALL[r.range(0, 3)] : (U)r.range(0, 0x20), rpv_global(0x13060fc) = aspen_or_none(r, 0x14000), rpv_global(0x13060d0) = aspen_or_none(r, 0x14100);
    for (U k = 0; k < 3; k++) ic_self(0x18 + k * 4) = r.range(0, 1) ? aspen_id(r) : 0;
}
// a map
static void thistle_step(U self, U *way, uint8_t *z, uint8_t *x, uint8_t *high, uint8_t *wide) {
    h6_note<0x7e9dd0>(self), dev_note(0x7e9dd1, *way), dev_note(0x7e9dd2, *z | *x << 8 | *high << 16 | *wide << 24), *way = dev_next();
    if (dev_next() % 4 == 0 || (*x + 1 >= *wide && *z + 1 >= *high)) return;
    if (++*z >= *high) *z = 0, ++*x;
}
static U __thiscall thistle_next(U self, U *way, uint8_t *z, uint8_t *x, uint8_t *high, uint8_t *wide) { return thistle_step(self, way, z, x, high, wide), dev_next(); }
static U __thiscall thistle_longer(U *list, U many) { return h6_note<0x417c20>((U)(uintptr_t)list, many), list[0] = ic_p(0x15000), list[1] = many, dev_next(); }
static void thistle_map(Rng &r) {
    const int wide = r.range(1, 6), high = r.range(1, 6);
    strewn_args(r, 0), ic_self(0x4e0) = r.range(0, 15) ? ic_p(0x14000) : 0, ic_self(0x4ec) = aspen_id(r), ic_self(0x4f0) = (U)r.range(0, 1), apt_set(0x14006, (uint8_t)wide), apt_set(0x14007, (uint8_t)high), *arena<U>(0x14008) = ic_p(0x14100), *arena<U>(0x1400c) = (U)(r.range(0, 3) ? wide * high : r.range(0, wide * high));
    for (U k = 0; k < 40; k++) apt_set(0x14100 + k, (uint8_t)(k && r.range(0, 2) ? *arena<uint8_t>(0x140ff + k) : r.range(0, 2)));
}
// an engine
static U __thiscall thistle_out(U self, U how) { return h6_note<7003090>(self, how), ic_self(0x1a48) = *(U *)(uintptr_t)ic_self(0x1a48), dev_next(); }
static void thistle_engine(Rng &r) {
    strewn_args(r, 0), ic_self(0x1a60) = ic_p(0x14000), ic_self(0x1a64) = (U)r.range(0, 4), ic_self(0x478) = aspen_id(r), ic_self(0x248c) = ic_p(0x14100), ic_self(0x448) = aspen_id(r), sumac_nodes(IC_SELF + 0x1a48, 0x14400, (U)r.range(0, 3), 0x14500, 0x20);
    if (r.range(0, 4) == 0) ic_self(0x1a60) = ic_self(0x1a64) = 0;
    for (U k = 0; k < 0xe3; k++) ic_self(0x20f4 + k * 4) = r.range(0, 20) ? 0 : ic_p(0x14200 + k % 4 * 0x10);
    for (U k = 0; k < 4; k++) rpq_table(0x14200 + k * 0x10, swift_table(0), {AUV(0, 7003091, AuAny, AuW, AuW)}), rpq_table(0x14300 + k * 0x10, swift_table(1), {{8, (void *)&basil_com<7003092, U>}}), rpq_table(0x14500 + k * 0x20, swift_table(2), {{0, (void *)thistle_out}});
    for (U k = 0; k < 0x12; k++) *arena<U>(0x14100 + k * 4) = r.range(0, 2) ? 0 : ic_p(0x14300 + k % 4 * 0x10);
}
// squares of a thing's own
static U __thiscall thistle_scenes(U *list, U many) { return h6_note<0x8402b0>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static void thistle_scene(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = r.range(0, 9) ? ic_p(0x14000) : 0, *arena<U>(0x1409c) = r.range(0, 9) ? ic_p(0x14100) : 0, *arena<U>(0x14100) = ic_p(0x14110), *arena<U>(0x141d0) = (U)r.range(-1, 5), ic_self(0xc4) = ic_p(0x14200), ic_self(0xc8) = (U)r.range(0, 5);
    rpv_global(0x1311650) = aspen_or_none(r, 0x15000), *arena<U>(0x15054) = ic_p(0x15100), *arena<U>(0x1502c) = r.next(), rpv_global(0x1103c58) = ic_p(0x15800);
    for (U k = 0; k < 6; k++) *arena<U>(0x14200 + k * 4) = r.range(0, 1) ? r.next() | 1 : 0;
}
// a burst
static void thistle_burst(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 2), ic_self(0x118) = ic_p(0x14000), ic_self(0x11c) = ic_p(0x15000), ic_self(0x120) = (U)r.range(1, 3), ic_self(0x124) = (U)r.range(3, 6), ic_self(0x138) = ic_p(0x15100), ic_self(0x1c0) = r.range(0, 1) ? ic_p(0x15300) : aspen_or_none(r, 0x15310);
    for (U k = 0; k < 2; k++) rpq_table(0x15300 + k * 0x10, swift_table(0), {AUV(0xc, 7003093, AuAny, AuW)}), *arena<U>(0x15200 + k * 0x40) = ic_p(0x15300 + k * 0x10), *arena<U>(0x15208 + k * 0x40) = (U)r.range(-1, 1), *arena<U>(0x15214 + k * 0x40) = (U)r.range(-1, 1);
    for (U k = 0; k < 3; k++) {
        for (U at : {0u, 1u, 0xacu, 0xadu}) apt_byte(r, 0x14000 + k * 0x130 + at, 1);
        *arena<U>(0x140a0 + k * 0x130) = ic_p(0x15200 + (U)r.range(0, 1) * 0x40);
    }
}
// a thing's pools
static U __thiscall thistle_numbers(U rooms, U many, U *to) { return h6_note<0x89c760>(rooms, many, (U)(uintptr_t)to), *to = dev_next(), ic_p((U)(uintptr_t)to == ic_p(IC_SELF + 0x98) ? 0x15000 : 0x15080); }
static uint64_t __fastcall thistle_time(U clock) { return dev_note(0x9fccf0, clock), (uint64_t)dev_next() << 32 | dev_next(); }
static void thistle_pooled(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x14000), clover_ring(0x14f00, 0x14f10), rpv_global(0x10ef7d8) = ic_p(0x14f00), *arena<U>(0x14024) = (U)r.range(-1, 3), *arena<U>(0x14028) = ic_p(0x14100), rpv_global(0x12f018c) = ic_p(0x14200), rpv_global(0x130bbf8) = r.next(), rpv_global(0x1310e60) = ic_p(0x14600);
    for (U k = 0; k < 3; k++) *arena<U>(0x14100 + k * 4) = ic_p(0x14400 + k * 0x40), *arena<U>(0x14404 + k * 0x40) = aspen_or_none(r, 0x14700 + k * 0x20);
}
// music
static void thistle_music(Rng &r) {
    strewn_args(r, 1), apt_byte(r, IC_SELF + 0xfc, 1), ic_self(0xf0) = wordy_any(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14000) = r.range(0, 4) ? wordy_any() : ic_self(0xf0), ic_self(0x114) = aspen_or_none(r, 0x14100), ic_self(0x118) = aspen_or_none(r, 0x14200), ic_self(0x94) = aspen_id(r);
}
// a copy list
static void thistle_copies(Rng &r) {
    const U many = (U)r.range(1, 3);
    strewn_args(r, 6), arena<U>(0x60)[1] = ic_p(0x14000), arena<U>(0x60)[2] = (U)r.range(0, 2), arena<U>(0x60)[3] = ic_p(0x14040), arena<U>(0x60)[5] = ic_p(0x14060), *arena<U>(0x14028) = ic_p(0x14080), *arena<U>(0x14060) = ic_p(0x14300), *arena<U>(0x14064) = many, rpv_global(0x1310e60) = r.next();
    for (U k = 0; k < 3; k++) *arena<U>(0x14080 + k * 4) = ic_p(0x14100 + k * 0x40), *arena<U>(0x14104 + k * 0x40) = aspen_id(r), *arena<U>(0x14108 + k * 0x40) = ic_p(0x14400 + k * 0x20), *arena<U>(0x1411c + k * 0x40) = (U)(r.range(0, 2) ? r.range(220, 235) : r.range(-9, 900));
}
// where it ends
static void thistle_end(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), ic_self(0x140) = r.range(0, 2) ? 0 : ic_p(0x14100), ic_self(0x104) = ic_p(0x15000), ic_self(0x108) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) {
        apt_byte(r, 0x15040 + k * 0x58, 1), *arena<U>(0x15048 + k * 0x58) = r.range(0, 1) ? ic_p(0x14200 + k * 0x20) : 0;
        for (U j = 0; j < 2; j++) *arena<U>(0x1504c + k * 0x58 + j * 4) = r.range(0, 1) ? r.next() | 1 : 0;
    }
}
// a film followed
static void thistle_follows(Rng &r) {
    strewn_args(r, 0), ic_self(0x1c) = r.range(0, 7) ? ic_p(0x14000) : 0, ic_self(0x20) = aspen_or_none(r, 0x14100), thistle_film(0x14100, 0), *arena<U>(0x14148) = r.range(0, 1) ? ic_p(0x14600) : r.next(), rpv_global(0x13d0e04) = ic_p(0x14300);
    rpq_table(0x14000, swift_table(0), {AUV(0x1c, 7003094, AuUpTo<4>, AuW), AUV(0x18, 7003095, AuMaybe<0x14600>, AuW), AUV(8, 7003096, AuAny, AuW), AUV(0x2c, 7003097, AuAny, AuW, AuW)});
}
static void thistle_act(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x1400c) = (U)r.range(0, 3), *arena<U>(0x14024) = (U)r.range(0, r.range(0, 5) ? 5 : 7), *arena<U>(0x14028) = (U)r.range(0, 4), rpv_global(0x1306224) = (r.next() & ~0xffu) | (U)r.range(0, 1); }
// a skin
static U __thiscall thistle_wanted(U self, U) { return dev_note(0xcd8060, self), dev_next(); }
static void thistle_skin(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = aspen_id(r), arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x13d0db8) = r.next(), rpv_global(0x1400160) = ic_p(swift_table(0)), rpv_global(0x1400304) = r.next(), rpq_table(0x14f00, swift_table(0), {AUV(0xc, 7003098, BasilMostly, AuW, AuW, AuW)});
    ic_self(8) = r.range(0, 9) ? ic_p(0x14000) : 0, *arena<U>(0x14010) = ic_p(0x14100), ic_self(0x10) = ic_p(0x14200), ic_self(0xbc) = (U)r.range(2, 4), ic_self(0xc0) = ic_p(0x14300);
    for (U k = 0; k < 4; k++) *arena<U>(0x14300 + k * 4) = ic_p(0x15000 + k * 0x200), apt_set(0x15050 + k * 0x200, (uint8_t)(r.range(0, 2) ? r.next() & ~0x32u : r.next())), *arena<U>(0x15054 + k * 0x200) = k < 3 && r.range(0, 3) ? ic_p(0x15200 + k * 0x200) : 0;
}
// sprites
static U __thiscall thistle_together(U self, const U *meshes, const U *places, U many) {
    h6_note<0xce91c0>(self, many);
    for (U k = 0; k < many; k++) dev_note(0xce91c1, meshes[k]), dev_note(0xce91c2, places[k]);
    return dev_next();
}
static void thistle_sprites(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 3), arena<U>(0x60)[1] = arena<U>(0x60)[0] + (U)r.range(0, 5), alkanet_device(r), ic_self(0) = ic_p(0x14000), ic_self(0x90) = ic_p(0x14400), arena<float>(IC_SELF + 0xc)[0] = (float)r.range(0, 1000) / 1000.0f, ic_self(0x98) = ic_p(0x14600), ic_self(0x9c) = ic_p(0x14700), ic_self(0xa0) = (U)r.range(0, 6);
    for (U k = 0; k < 9; k++) *arena<U>(0x14400 + k * 8) = (U)r.range(0, 3);
}
// a thought
static U __fastcall thistle_told(U which, U *ref) { return dev_note(0x7adde0, which), dev_note(0x7adde0, h6_at((void *)(uintptr_t)ref[1])), dev_next(); }
static void thistle_thought(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = r.range(0, 9) ? (U)r.range(0, 0x37) : 0x38, apt_byte(r, IC_SELF + 0x29c, 9), *arena<U>(0x14004) = ic_p(0x1c240), *arena<U>(0x1c24c) = r.range(0, 5) ? r.next() | 1 : 0;
    sumac_nodes(IC_SELF + 0x50c, 0x14100, (U)r.range(0, 3), 0x15000, 0x100);
    for (U k = 0; k < 3; k++) *arena<U>(0x15004 + k * 0x100) = r.range(0, 2) ? r.next() : ic_p(0x1c240), *arena<U>(0x15014 + k * 0x100) = r.next() & r.next();
}
// a scene
static U __thiscall thistle_gone(U self, U **name, U a, U b) { return h6_note<0xbe0190>(self, a & 0xffff, b), re_note_bytes(0xbe0190, *name), dev_next(); }
static void thistle_taken(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), ic_self(4) = aspen_id(r), sumac_nodes(0x14064, 0x14200, (U)r.range(0, 3), 0x14300, 0x20), sumac_nodes(0x1407c, 0x14400, (U)r.range(0, 3), 0x14500, 0x20), sumac_nodes(0x1413c, 0x14600, (U)r.range(0, 3), 0x14700, 0x20);
    static const char *const NAMES[] = {"a", "park", ""};
    for (U k = 0; k < 3; k++) *arena<U>(0x14510 + k * 0x20) = aspen_or_none(r, 0x14800 + k * 0x10), strcpy(arena<char>(0x14800 + k * 0x10), NAMES[k]), *arena<U>(0x14514 + k * 0x20) = ic_p(0x14900), *arena<U>(0x14518 + k * 0x20) = aspen_or_none(r, 0x14a00 + k * 0x10);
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
                                      lookup = {0xbdf160, (void *)thistle_lookup}, empty = {0xbd05b0, (void *)&rh_writes<0xbd05b0>}, column = {0xc661d0, (void *)quick_column}, side_kept = {0x8156c0, (void *)&auc_assigned<0x8156c0>}, side_of = {0x815910, (void *)&bright_given<0x815910>}, paths = AUC(40a010, AuAny), loads = {0x803d30, (void *)calm_loads}, row = AU(c69f00, AuAny, AuW, AuW);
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
            {0x4dfb10, thistle_graph, given_two, {{0x805700, (void *)nt_handle}, unlinked, {0x4defc0, (void *)&thistle_refer<0x4defc0>}, {0xa63450, (void *)thistle_keeper}, {0xcdb780, (void *)thistle_event}, AU(cdb7b0, AuAny, AuIn<6>, AuW, AuW)}, {0x13429a8}, 20000},
            {0x8be890, thistle_pages, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; }, {AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8}, 20000},
            {0x6160d0, thistle_pair, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]); }, wordy_texts({AU(6af7e0, AuAny, AuW, AuW, AuW), {0x6ab2a0, (void *)thistle_window}, {0x403bb0, (void *)thistle_joined}}), {}, 20000},
            {0x833650, thistle_sheet, given, {alloc, AU(45ef10, ThistleLow, AuW, AuW, AuW), AU(463530, AuAny, AuW, AuW, AuW), AU(82af50, AuAny, AuW, AuW), AU(8335e0, AuAny, AuW, AuW), AU(828640, AuFirst, AuW, AuW, AuW), AU(465860, AuAny, AuW), AU(8655d0, BasilSo, AuW, AuW), AU(869890, AuAny, AuW, AuW, AuW)}, {0x1106e38}, 30000},
            {0x50e980, thistle_sound, given, {AU(869890, AuAny, AuW, AuW, AuW), AU(860530, AuAny, AuW, AuW), AU(869950, AuAny, AuW, AuW, AuW), AU(865610, AuAny, AuW, AuW)}, {0x10ee438}, 40000},
            {0x4d09c0, thistle_listens, answers_of, {alloc, {0x805700, (void *)nt_handle}, no_handle, AU(4b4740, AuAny, AuW), AU(4ccc10, AuFirst, AuW, AuW, AuW), AU(501a90, AuFirst, AuW), AUC(66ffa0, AuAny)}, {0x12f4e54}, 10000},
            {0x73d830, thistle_doing, writes, wordy_texts({{0x7c8b10, (void *)&wordy_in<0x7c8b10>}}), {0x12fe3c4, 0x12fdcfc, 0x12fe610, 0x12fc310, 0x12f8fc0}, 20000},
            {0xba26d0, thistle_places, given, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), known, AU(ba92f0, BasilMostly, AuW, AuW), {0xb9c020, (void *)thistle_chance}, AU(baf4d0, AuUpTo<2>, AuW), AU(ba94c0, AuAny, AuW, AuW), {0x475180, (void *)rpu_chance}, {0xb9c230, (void *)thistle_opened}}, {0x1342708, 0x13d0634}, 30000},
            {0x42db70, thistle_icon, answers_two, wordy_texts({all_there, {0x41ba40, (void *)thistle_icons}, {0xbdf160, (void *)thistle_lookup}, AU(be6b70, AuFirst, AuW, AuW, AuW)}), {0x1311614, 0x1311618, 0x131161c, 0x1311620}, 30000},
            {0x708ac0, thistle_numbered, answers_three, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AU(833a40, AuAny, AuW, AuW, AuW, AuW), AU(cd2b30, AuAny, AuW, AuW), {0xbeca40, (void *)thistle_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>)}, {0x13061dc, 0x13061a0, 0x13061a4, 0x13061a8, 0x10ec9e8}, 20000},
            {0x761440, thistle_stops, says, {AU(758150, AuMaybe<0x14200>, AuW), AU(833850, AuAt<0x14400>, AuW), AU(75a550, AuAny, AuW, AuW), AU(758110, AuMaybe<0x14500>, AuW), AU(758b10, AuAny, AuW), AU(772c40, AuAny, AuW, AuW), AU(774340, AuAny, AuW), AU(471be0, AuMaybe<0x14600>, AuW), AU(6647e0, AuMaybe<0x14700>, AuW), AU(8b24f0, AuAny, AuW, AuW), AU(8b6fb0, AuAny, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(7cf960, BasilSo, AuW)}, {}, 40000},
            {0x6e9b80, thistle_tools, given_two, {all_there, known, {0x6ef4f0, (void *)&sumac_only<0x6ef4f0, 0x13060fc>}, AU(6ef470, AuAny, AuW), AU(6e9af0, AuAny, AuW), AU(6d59b0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW), AU(6ed2e0, AuAny, AuW, AuW)}, {0x13060fc, 0x13060d0}, 20000},
            {0x7ea320, thistle_map, nothing, {AUC(bce010, AuAny, AuW), {0x417c20, (void *)thistle_longer}, {0x7e9dd0, (void *)thistle_next}}, {}, 20000},
            {0xc8b8e0, thistle_engine, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(c051f0, AuAny, AuW), AU(c09020, AuAny, AuW), AU(be83b0, AuAny, AuW, AuIn<1>), AU(be8870, AuAny, AuW), AU(c072b0, AuAny, AuW), AU(be20e0, AuAny, AuW), AU(c73bd0, AuAny, AuW), AU(c07750, AuAny, AuW)}, {}, 10000},
            {0x729850, thistle_piece, answers_two, {AU(48c9c0, AuAny, AuW, AuW, AuIn<2>), AU(4749d0, AuAny, AuW), {0xbeca40, (void *)thistle_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>), AU(7286f0, AuAny, AuW), AUC(494470, AuAt<AU_A>)}, {0x13063ac, 0x12f468c}, 20000},
            {0x840450, thistle_scene, says_of, {all_there, known, {0x8d63a0, (void *)sumac_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), {0x8402b0, (void *)thistle_scenes}, AU(86f730, AuFirst, AuW, AuW), AU(86f810, AuAny, AuW, AuW, AuW, AuW), AU(6b3d60, AuAny, AuW)}, {0x1311650, 0x1103c58}, 20000},
            {0x6c8460, thistle_charts, answers_of, {alloc, AU(441030, AuAny, AuW), AU(cd2b30, AuAny, AuW, AuW), AU(63a5b0, AuFirst, AuW, AuW), {0xbeca40, (void *)thistle_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>)}, {0x1305e28, 0x1305e20, 0x10ec9e4}, 10000},
            {0x8eb6c0, thistle_burst, given, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(8e7130, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(8ea590, AuAny, AuW, AuW), AU(8e90e0, AuUpTo<8>, AuW, AuW), AU(8e79f0, AuAny, AuW)}, {}, 40000},
            {0x753b10, thistle_pooled, answers_four, {{0x89c760, (void *)thistle_numbers}, {0x9fccf0, (void *)thistle_time}, AUC(425920, AuAny), AU(89c780, AuAt<0x14800>, AuW, AuW, AuW, AuIn<3>, AuW), AU(856350, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(854a20, AuAny, AuW, AuW, AuW, AuW)}, {0x10ef7d8, 0x12f018c, 0x130bbf8, 0x1310e60}, 20000},
            {0x991000, thistle_music, given, wordy_texts({AU(475ba0, AuAny, AuW), AU(53dcc0, AuAny, AuW, AuW), AUC(5435a0, AuAny), AU(9890c0, AuAny, AuW), AU(98e070, AuAny, AuW), AU(5405c0, AuMaybe<0x14400>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(476320, AuAny, AuW, AuW), AU(99c800, AuAny, AuW, AuW), AU(991190, AuAny, AuW, AuW)}), {}, 20000},
            {0xcec310, thistle_copies, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, wordy_texts({all_there, AU(cc1f30, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0xbcfef0, (void *)dune_widened}, {0xbd0960, (void *)thistle_find}}), {0x1310e60}, 20000},
            {0x98e350, thistle_end, says_of, {alloc, AUC(bce000, AuAny, AuW), AU(98b000, AuFirst, AuW, AuW), AU(98b0e0, AuFirst, AuW, AuW), AU(98b1b0, AuFirst, AuW, AuW), AU(98b280, BasilSo, AuW, AuW), AU(40f730, AuAny, AuW)}, {}, 30000},
            {0x46b5a0, thistle_follows, nothing, wordy_texts({all_there, AU(be69d0, AuAny, AuW), {0xbdf160, (void *)thistle_lookup}, AU(be6b70, AuFirst, AuW, AuW, AuW)}), {0x13d0e04}, 20000},
            {0x713f10, thistle_act, says_of, {AU(713180, BasilSo, AuW, AuB), AU(713810, BasilSo, AuW, AuW)}, {0x1306224}, 40000},
            {0xcd8520, thistle_skin, given_three, {AU(cd69c0, AuAny, AuW), {0xcd8060, (void *)thistle_wanted}, AU(c21380, AuAny, AuW, AuW), AU(c2cb20, AuAny, AuW), AU(c2e8c0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(cd6470, AuAny, AuW, AuW)}, {0x13d0db8, 0x1400160, 0x1400304}, 20000},
            {0x971700, thistle_sprites, given_two, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x5bab50, (void *)fennel_coloured}, AU(cd6480, AuAny, AuW), AUC(ce7cc0, AuAny), {0xce91c0, (void *)thistle_together}}, {0x13d0db8}, 20000},
            {0x7a8da0, thistle_thought, says_two, {all_there, {0x40f6e0, (void *)feels_of}, unlinked, {0x7adde0, (void *)thistle_told}, AU(7a7040, AuFirst, AuW, AuW, AuW)}, {}, 30000},
            {0xbe3820, thistle_taken, given_two, wordy_texts({{0xbd0520, (void *)h9c_no_bytes}, AUC(bcdf80, AuAny), AU(c4da10, AuAny, AuW, AuW, AuW), {0xbe0190, (void *)thistle_gone}, AU(be3740, AuAny, AuW, AuW, AuW)}), {}, 20000},
        });
    }
#endif
