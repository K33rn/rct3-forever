// Twenty-seven larger functions: sounds that follow, colours by name, squares drawn together, lists and effects ended, a grid, a heap, pools, textures and overlays read, shaders, what is chosen next,
// particles, combinations, a category of filters (forever/src/rewrite/repeats_zzzzzt.cpp).
#if EQUIV_PART == 1
static void mugwort_table(U at, U table) { rpq_table(at, table, {AUV(0, 7003115, AuAny, AuW, AuW)}); }
// sounds
static void mugwort_sounds(Rng &r) {
    static const U WHAT[] = {1, 1, 4, 2};
    strewn_args(r, 2), arena<U>(0x60)[1] = WHAT[r.range(0, 3)], nt_handles(), ic_self(0x18) = ic_p(0x1c000), quick_link(0x14, 0), *arena<U>(0x1c00c) = r.range(0, 5) ? ic_p(0x15000) : 0, rpv_global(0x12f4c64) = 0, rpv_global(0x13d01dc) = 1, rpv_global(0x1305dd8) = aspen_or_none(r, 0x14000);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0xf0, 7003116, AuAny, AuW), AUV(0x2c, 7003117, AuAny, AuW)}, (U)r.range(0, 3), 3), rpq_table(0x15050, swift_table(1), {AUV(0x14, 7003118, AuAny, AuW, AuX, AuW)});
}
// colours
static void __stdcall mugwort_texts(U *all, U size, U many, U make, U unmake) { flax_array((U)(uintptr_t)all, size, many, make, unmake); for (U k = 0; k < many; k++) all[k] = wordy_text("a", true); }
static void mugwort_colours(Rng &r) {
    strewn_args(r, 0);
    for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = ic_p(0x14000 + k * 0x40);
    arena<U>(0x60)[4] = (U)r.range(0, 5);
    for (U k = 0; k < 5; k++) *arena<U>(0x14000 + k * 4) = aspen_or_none(r, 0x14100 + k * 8), *arena<U>(0x14100 + k * 8) = 'a' + k * 0x101;
}
// a square
static void mugwort_square(Rng &r) {
    strewn_args(r, 9), arena<U>(0x60)[8] = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0x200) = (U)(r.range(0, 3) ? r.range(0, 40) : r.range(0xfe, 0x100)), ic_self(0x208) = r.range(0, 1) ? ic_p(0x14000) : 0, ic_self(0x1f8) = ic_self(0x208) ? aspen_or_none(r, AU_A) : ic_p(AU_A);
    rpq_table(IC_SELF, swift_table(0), {AUV(8, 7003119, AuAny, AuW), AUV(0, 7003120, AuAny, AuW)}), rpq_table(AU_A, swift_table(1), {AUV(8, 7003121, AuMaybe<0x14800>, AuW, AuW, AuW, AuW)});
}
// a sight
static void mugwort_sight(Rng &r) {
    strewn_args(r, 0), nt_handles(), ic_self(0x138) = ic_p(0x1c000), quick_link(0x134, 0), *arena<U>(0x1c00c) = r.range(0, 5) ? ic_p(0x15000) : 0, rpv_global(0x13ce968) = 0, rpv_global(0x1305dd8) = aspen_or_none(r, 0x14000), ic_self(0x14c) = aspen_or_none(r, 0x14200);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, (U)r.range(0, 1), 1), rpq_table(IC_SELF, swift_table(1), {AUV(0xfc, 7003122, AuAny, AuW)});
}
// surfaces
static void mugwort_surfaces(Rng &r) {
    strewn_args(r, 0), ic_self(0x30) = ic_p(0x14000), ic_self(0x3c) = (U)r.range(-1, 3), ic_self(0x84) = ic_p(0x14100), ic_self(0x8c) = (U)r.range(-1, 3), ic_self(0x58) = aspen_or_none(r, 0x14400);
    for (U at : {0x78u, 0x6cu, 0x44u, 0x34u, 0x24u, 0x10u, 0x14u}) ic_self(at) = aspen_id(r);
    for (U k = 0; k < 3; k++) *arena<U>(0x14004 + k * 0x24) = aspen_id(r), *arena<U>(0x14100 + k * 4) = aspen_or_none(r, 0x14200 + k * 0x40), *arena<U>(0x14220 + k * 0x40) = (U)r.range(-2, 3);
}
// films
static void mugwort_films(Rng &r) {
    strewn_args(r, 0), sumac_nodes(IC_SELF + 0x38, 0x14000, (U)r.range(0, 3), 0x14100, 0x10), ic_self(0x30) = ic_p(0x14200), ic_self(0x34) = (U)r.range(-1, 3), ic_self(0x2c) = wordy_any(), apt_byte(r, IC_SELF + 0x50, 1);
    if (r.range(0, 1)) *arena<U>(0x14008) = 0;
    for (U k = 0; k < 3; k++) *arena<U>(0x14200 + k * 4) = ic_p(0x14240 + k * 0x10), *arena<U>(0x14240 + k * 0x10) = aspen_id(r), sumac_nodes(0x14244 + k * 0x10, 0x14300 + k * 0x80, (U)r.range(0, 3), 0x14100, 0x10);
}
// squares marked
static U __thiscall mugwort_where(U self, U x, U z, uint8_t *a, uint8_t *b) { return h6_note<0x8bcc90>(self, x, z), *a = (uint8_t)(dev_next() % 6), *b = (uint8_t)(dev_next() % 6), dev_next(); }
static void mugwort_marks(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), apt_byte(r, IC_SELF + 8, 1), ic_self(0xc) = (r.next() & ~0xffu) | (U)r.range(0, 9), *arena<U>(0x14454) = ic_p(0x14500), *arena<U>(0x14524) = ic_p(0x14600);
    apt_set(0x14504, (uint8_t)r.range(3, 7)), apt_set(0x14505, (uint8_t)r.range(3, 7));
}
// an effect
static void mugwort_effect(Rng &r) {
    strewn_args(r, 0), ic_self(4) = ic_p(0x14000), clover_ring(IC_SELF + 0x100, 0x14080), ic_self(0x94) = ic_p(0x14100), ic_self(0x8c) = (U)r.range(0, 3), ic_self(0x98) = aspen_or_none(r, 0x14300), ic_self(0x18) = aspen_id(r);
    for (U at : {0xedu, 0xd4u, 0xb8u}) apt_byte(r, IC_SELF + at, 1);
    *arena<U>(0x14300) = aspen_or_none(r, 0x14310), *arena<U>(0x14310) = 0, sumac_nodes(IC_SELF + 0x1c, 0x14400, (U)r.range(0, 3), 0x14500, 0x10), sumac_nodes(IC_SELF + 0x34, 0x14600, (U)r.range(0, 3), 0x14700, 0x20);
    for (U k = 0; k < 3; k++) *arena<U>(0x14100 + k * 4) = ic_p(0x14200 + k * 0x10), mugwort_table(0x14200 + k * 0x10, swift_table(0)), mugwort_table(0x14500 + k * 0x10, swift_table(0)), mugwort_table(0x14700 + k * 0x20, swift_table(0)), apt_byte(r, 0x14715 + k * 0x20, 1);
}
// columns
static void mugwort_columns(Rng &r) {
    strewn_args(r, 1);
    const U across = ic_self(0x10) = (U)r.range(0, 4), many = ic_self(0x14) = (U)r.range(0, 3);
    arena<U>(0x60)[0] = (U)(across * many ? r.range(1, 5) : r.range(-1, 5)), ic_self(0x18) = across * many ? ic_p(0x14000) : aspen_or_none(r, 0x14000);
    for (U k = 0; k < 12; k++) *arena<U>(0x1400c + k * 0x14) = aspen_id(r);
}
// a heap
static void mugwort_heap(Rng &r) {
    strewn_args(r, 3);
    const U many = (U)r.range(1, 12), from = (U)r.range(0, 1);
    arena<U>(0x60)[0] = (U)r.range(0, 1) ? 0 : (U)r.range(0, (int)many - 1), arena<U>(0x60)[1] = many, arena<U>(0x60)[2] = ic_p(0x14000), *arena<U>(0x14000) = ic_p(0x14040), ic_self(0) = ic_p(0x14100);
    for (U k = 0; k < 12; k++) *arena<U>(0x14040 + k * 4) = (U)r.range((int)from, 2);
}
// a texture
static U __stdcall mugwort_opened(U self, U which, U *to, U a, U b) {
    h6_note<7003123>(self, which, a, b);
    static const U EACH[] = {4, 8, 16, 16};
    const U kind = ic_self(0x18), wide = ic_self(8) >> (kind == 2 ? 0 : 2) >> which;
    return to[0] = (wide ? wide : 1) * EACH[kind == 2 ? 0 : kind - 0x11], to[1] = dev_next() % 3 ? dev_next() : 0, dev_next() % 3 ? 0 : dev_next() | 1;
}
static U __thiscall mugwort_sizes(U self) { return h6_note<7003124>(self), *arena<U>(0x1a100); }
static void mugwort_texture(Rng &r) {
    strewn_args(r, 1), rpq_table(IC_SELF, swift_table(0), {AUV(0x10, 7003125, AuAny, AuW), {0x3c, (void *)mugwort_sizes}}), *arena<U>(0x1a100) = (U)r.range(0, 5), ic_self(0x10) = (U)r.range(0, (int)*arena<U>(0x1a100)), ic_self(8) = 1u << r.range(0, 9), ic_self(0xc) = 1u << r.range(0, 9);
    ic_self(0x18) = (U)(r.range(0, 1) ? 2 : r.range(0x12, 0x14)), ic_self(0x30) = ic_p(0x14200), *arena<U>(0x14428) = ic_p(0x14500), ic_self(0x50) = aspen_id(r), rpq_table(0x14500, swift_table(1), {{0x4c, (void *)mugwort_opened}});
}
// those met
static void *__cdecl mugwort_rooms(U size) { return size == 0x14 && dev_next() % 6 == 0 ? (dev_note(0xbcdfc1, size), nullptr) : re_alloc(size); }
static void mugwort_met(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14600 + (U)r.range(0, 2) * 0x10), sumac_nodes(IC_SELF + 0x2ec, 0x14000, (U)r.range(0, 4), 0x14200, 0x20);
    for (U k = 0; k < 4; k++) clover_ring(0x14208 + k * 0x20, 0x14400 + k * 0x10), *arena<U>(0x14204 + k * 0x20) = ic_p(0x14500 + k * 0x10), *arena<U>(0x1450c + k * 0x10) = r.range(0, 2) ? ic_p(0x14600 + (U)r.range(0, 4) * 0x10) : 0;
}
// a shader's parts
static U __fastcall mugwort_put_together(U shader) {
    dev_note(0xbe0a50, shader);
    const U many = dev_next() % 9, still = dev_next() % (many + 1);
    for (U k = 0; k < still; k++) *arena<uint16_t>(0x1400e + k * 4) &= 0x3fff;
    return *arena<U>(0x1420c) = many * 4 + dev_next() % 2, dev_next();
}
static void mugwort_parts(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14400), *arena<U>(0x144bc) = r.range(0, 2) ? 0 : r.next() | 1, *arena<U>(0x144c0) = aspen_id(r), sumac_nodes(0x14498, 0x14500, (U)r.range(0, 3), 0x14600, 0x100); }
// an overlay
static U __thiscall mugwort_at(U stream, U to) { return dev_note(0xc51360, stream), to; }
static U __thiscall mugwort_read(U stream, U *to, U size, U a, U b, U c) {
    h6_note<0xc53340>(stream, size, a, b, c);
    const U word = dev_next() % 4;
    if (size == 4) return *to = rpv_global(0x13d0df2) & 0xff ? word << 24 : word, dev_next();
    for (U k = 0; k < size / 4; k++) to[k] = dev_next();
    return dev_next();
}
static void mugwort_overlay(Rng &r) {
    strewn_args(r, 1), apt_byte(r, IC_SELF + 0x65, 1), ic_self(0x28) = ic_p(0x14000), ic_self(0x2c) = (U)r.range(0, 3), ic_self(0x78) = ic_p(0x14100), ic_self(0x7c) = aspen_or_none(r, 0x14200), rpv_global(0x13d0df2) = (rpv_global(0x13d0df2) & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 3; k++) *arena<U>(0x14200 + k * 4) = aspen_id(r);
}
// a flock
static void mugwort_flock(Rng &r) {
    strewn_args(r, 0), nt_handles(), quick_link(0xe8, 0);
    for (U k = 0; k < 5; k++) {
        sumac_nodes(IC_SELF + 0x70 + k * 0x18, 0x14000 + k * 0x40, (U)r.range(0, 2), 0x14200 + k * 0x80, 0x40);
        for (U i = 0; i < 2; i++) clover_ring(0x14208 + k * 0x80 + i * 0x40, 0x14220 + k * 0x80 + i * 0x40);
        if (r.range(0, 3) == 0) *arena<U>(0x14008 + k * 0x40) = 0;
    }
}
// what is chosen next
static void mugwort_next(Rng &r) {
    static const U FROM[] = {0, IC_SELF, 0x14000, 0x14000};
    const U from = FROM[r.range(0, 3)], many = (U)r.range(0, 3), node = (U)r.range(0, (int)many);
    strewn_args(r, 2), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[1] = from ? ic_p(from) : 0, sumac_nodes(IC_SELF + 0xb0, 0x14100, many, 0x14200, 0x10), ic_self(0xb4) = 0, ic_self(0xc0) = many ? ic_p(0x140f0 + many * 0x10) : ic_p(IC_SELF + 0xb0);
    for (U at : {IC_SELF, 0x14000u}) *arena<U>(at + 0x74) = ic_p(0x14100 + node * 0x10), *arena<U>(at + 0x78) = node ? ic_p(0x140f0 + node * 0x10) : ic_p(IC_SELF + 0xb0);
    for (U k = 0; k < 3; k++) rpq_table(0x14200 + k * 0x10, swift_table(0), {AUV(0x9c, 7003126, BasilSo, AuW, AuW, AuW)});
    rpq_table(IC_SELF, swift_table(1), {AUV(0xa0, 7003127, BasilSo, AuW)}), rpq_table(0x14800, swift_table(2), {AUV(0xf4, 7003128, AuAny, AuW, AuW)}), rpv_global(0x13e6d00) = ic_p(0x14800);
    *arena<U>(0x14990) = ic_p(0x14a00), *arena<U>(0x14a18) = aspen_or_none(r, 0x14b00), ic_self(0x10c) = r.range(0, 2) ? r.next() : ic_p(0x14a00);
}
// a shader's sides
static void mugwort_sides(Rng &r) {
    strewn_args(r, 0), ic_self(0) = ic_p(0x14000), *arena<U>(0x14024) = ic_p(0x14100);
    const U many = (U)r.range(0, 7);
    ic_self(0x20c) = many * 4;
    U none = 0;
    for (U k = 0; k < many; k++) {
        const U what = (U)r.range(2, 7), flags = r.range(0, 5) ? 0 : (U)r.range(1, 3) << 14;
        ic_self(0xc + k * 4) = what | (k * 4 | flags) << 16, *arena<U>(0x14100 + k * 4) = r.range(0, 1) ? 0 : r.next() | 1;
        if ((what == 3 || what == 4) && *arena<U>(0x14100 + k * 4) == 0) {   // (both none is left out: the original gives back whatever was there)
            if (none && none != what) *arena<U>(0x14100 + k * 4) = 1;
            else none = what;
        }
    }
}
// corners
static void *__cdecl mugwort_blocks(U size) { return size >= 240 && dev_next() % 6 == 0 ? (dev_note(0xbcdfd1, size), nullptr) : re_alloc(size); }
static void mugwort_pools(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 4), ic_self(0) = ic_p(0x14000), ic_self(4) = (U)r.range(0, 5);
    for (U k = 0; k < 5; k++) {
        U *const kind = arena<U>(0x14000 + k * 0x14);
        kind[0] = (U)r.range(1, 3), kind[1] = ic_p(0x14100 + k * 0x20), kind[2] = (U)r.range(0, 3), kind[3] = ic_p(0x14200 + k * 0x20), kind[4] = (U)r.range(-1, 4);
        if ((int)kind[4] < 0) kind[4] = 0;
    }
}
// a queue
static void mugwort_queue(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14200), ic_self(0x28) = 0x10, *arena<U>(0x14010) = ic_p(0x14100), *arena<U>(0x14014) = (U)r.range(0, 9), *arena<U>(0x14018) = (U)r.range(1, 7), *arena<U>(0x1401c) = (U)r.range(-1, 8), rpq_table(IC_SELF, swift_table(0), {AUV(8, 7003129, AuAny, AuW, AuW)}); }
// particles
static U __thiscall mugwort_one_less(U *group, U at) { return h6_note<0xce7d30>((U)(uintptr_t)group, at), group[7]--, dev_next(); }
static U __thiscall mugwort_group_gone(U self, U which) { return h6_note<0xce7450>(self, which), ic_self(0x28)--, dev_next(); }
static void mugwort_particles(Rng &r) {
    const U many = (U)r.range(1, 4);
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 2), arena<U>(0x60)[1] = (U)r.range(0, 7), ic_self(0x20) = ic_p(0x14000), ic_self(0x28) = many, *arena<U>(0x14108) = ic_p(0x14200);
    for (U k = 0; k < 4; k++) {
        U *const group = arena<U>(0x14020 + k * 0x20);
        *arena<U>(0x14000 + k * 4) = ic_p(0x14020 + k * 0x20), group[0] = (U)r.range(0, 8), group[3] = (U)r.range(0, 6000), group[4] = (U)r.range(0, 40), group[5] = ic_p(0x14700 + k * 0x80), group[7] = (U)r.range(1, 3);
        for (U i = 0; i < 4; i++) *arena<U>(0x14700 + k * 0x80 + i * 0x10) = (U)r.range(0, 2), *arena<U>(0x14704 + k * 0x80 + i * 0x10) = (U)r.range(0, 7), *arena<U>(0x1470c + k * 0x80 + i * 0x10) = (U)r.range(0, 30);
    }
    rpq_table(0x14600, swift_table(0), {AUV(0, 7003130, AuAny, AuW, AuW, AuW)});
    for (U k = 0; k < 3; k++) {
        *arena<U>(0x14258 + k * 0x70) = aspen_or_none(r, 0x14600), *arena<U>(0x14260 + k * 0x70) = ic_p(0x14400 + k * 0x80);
        for (U i = 0; i < 8; i++) *arena<U>(0x14408 + k * 0x80 + i * 0x10) = (U)r.range(0, (int)many - 1);
    }
}
// a glow
static U __thiscall mugwort_glow(U self, U *a, U *b, U c, U d) { return h6_note<0xaf8fb0>(self, c, d), *a = ic_p(0x14000), *b = ic_p(0x14100), dev_next(); }
static void mugwort_glows(Rng &r) {
    strewn_args(r, 2), rpv_global(0x13d0db8) = ic_p(0x14800), rpv_global(0x13d0e34) = r.next(), rpv_global(0x1311438) = r.next();
    for (U at : {0x14000u, 0x14100u, 0x15080u}) rpq_table(at, swift_table(0), {AUV(0, 7003131, AuAny, AuW, AuW), AUV(4, 7003132, AuAny, AuW)}), *arena<uint16_t>(at + 4) = (uint16_t)r.range(1, 2);
    rpq_table(0x14800, swift_table(1), {AUV(0xa4, 7003133, AuAny, AuW, AuW, AuW), AUV(0xac, 7003134, AuAny, AuW, AuW, AuW), AUV(0x44, 7003135, AuAny, AuW, AuW), AUV(0x3c, 7003136, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)});
}
// rings
static void mugwort_rings(Rng &r) {
    const U many = (U)r.range(1, 6);
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, (int)many - 1), arena<U>(0x60)[1] = (U)r.range(0, 70), ic_self(0) = ic_p(0x14000), ic_self(4) = many, ic_self(0xc) = ic_p(0x14200), *arena<U>(0x1420c) = ic_p(0x14300), rpq_table(0x14300, swift_table(0), {AUV(8, 7003137, BasilSo, AuW)});
    for (U k = 0; k < 6; k++) {
        U *const row = arena<U>(0x14000 + k * 0x14);
        row[0] = (U)r.range(-1, 1), row[1] = (U)(r.range(0, 5) ? 96 : r.range(0, 70)), row[3] = ic_p(0x14100 + k * 0x10);
        for (U i = 0; i < 3; i++) *arena<U>(0x14100 + k * 0x10 + i * 4) = r.next() & r.next();
    }
}
// settings
static void mugwort_settings(Rng &r) {
    static const char *const NAMES[] = {"", "a", "Colour", "World Matrix"};
    strewn_args(r, 1), ic_self(0) = ic_p(0x14000), ic_self(4) = ic_p(0x14040), ic_self(8) = (U)r.range(0, 4), arena<U>(0x60)[0] = ic_p(0x14080), *arena<U>(0x14080) = wordy_text(NAMES[r.range(0, 3)], true);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = wordy_text(NAMES[r.range(0, 3)], true), apt_set(0x14040 + k, (uint8_t)r.range(0, 4));
}
// those of two kinds
static void mugwort_kinds(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x14000) = ic_p(0x14100), ic_self(8) = (U)r.range(0, 2), ic_self(0x28) = (U)r.range(-1, 6), ic_self(0x30) = ic_p(0x14600), ic_self(0x20) = (U)r.range(1, 9), ic_self(0x4c) = (U)r.range(-3, 12), ic_self(0x58) = (U)r.range(-3, 12), ic_self(0x3c) = (U)r.range(0, 9), apt_set(IC_SELF + 0x24, (uint8_t)(r.range(0, 5) == 0));
    for (U k = 0; k < 4; k++) apt_set(0x14150 + k * 0x70, (uint8_t)r.range(0, 1)), *arena<U>(0x14164 + k * 0x70) = ic_p(0x14400 + k * 0x40);
    for (U k = 0; k < 6; k++) *arena<U>(0x14600 + k * 4) = (U)r.range(0, 3);
}
// two together
static void mugwort_two(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x15000), arena<U>(0x60)[1] = ic_p(0x15400), apt_set(0x1508b, (uint8_t)r.range(0, r.range(0, 5) ? 2 : 4)), apt_set(0x1548b, (uint8_t)r.range(0, r.range(0, 5) ? 2 : 4)), rpv_global(0x130638c) = 0, rpv_global(0x13063a0) = 1;
    if (r.range(0, 1)) arena<U>(0x60)[2] = (U)r.range(0, 1);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, (U)r.range(0, 3), 3);
}
// filters
template <U AT, class... A> static U __stdcall mugwort_done(A... a) { return (dev_note(AT, (U)a), ...), dev_next() % 12 ? dev_next() & 0x7fffffff : dev_next() % 2 ? 0x80070002 : dev_next() | 0x80000000; }
static void mugwort_filters(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = r.range(0, 9) ? ic_p(0x14000) : 0, arena<U>(0x60)[1] = ic_p(0x14100), arena<U>(0x60)[2] = r.range(0, 3) ? r.next() | 1 : 0, *arena<U>(0x14000) = ic_p(0x14200), *arena<U>(0x1400c) = (U)r.range(0, 3), *arena<U>(0x14010) = ic_p(0x14300);
    for (U k = 0; k < 3; k++) *arena<U>(0x14314 + k * 0x24) = ic_p(0x14210 + k * 0x10), *arena<U>(0x1431c + k * 0x24) = (U)r.range(0, 3), *arena<U>(0x14320 + k * 0x24) = ic_p(0x14400 + k * 0x20);
    for (U k = 0; k < 24; k++) *arena<U>(0x14400 + k * 4) = ic_p(0x14500 + k * 0x10);
    rpq_table(0x14100, swift_table(0), {{0x1c, (void *)&mugwort_done<7003138, U, U, U, U, U>}, {0xc, (void *)&mugwort_done<7003139, U, U, U, U, U, U, U>}, {0x14, (void *)&mugwort_done<7003140, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U>}, {0x18, (void *)&mugwort_done<7003141, U, U, U, U, U, U, U, U, U, U, U, U, U, U>}});
}
// matches
static void *__cdecl mugwort_lists(U size) { return size == 0xd8 && dev_next() % 5 == 0 ? (dev_note(0xbcdfd1, size), nullptr) : re_alloc(size); }
static void mugwort_matches(Rng &r) { strewn_args(r, 0); }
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
            {0x4845c0, mugwort_sounds, given_two, {let_go, no_handle, AU(6bce00, BasilSo, AuW, AuW, AuW, AuW, AuW), AUC(6c1da0, AuAt<0x14100>), AUF(6c34e0, AuAny, AuW, AuW), AU(6bdf10, AuAny, AuW), hides}, {0x12f4c64, 0x13d01dc, 0x1305dd8}, 20000},
            {0xc48fc0, mugwort_colours, answers_five, wordy_texts({all_there, {0xddcf99, (void *)mugwort_texts}, {0xbd0520, (void *)h9c_no_bytes}}), {}, 10000},
            {0xbd4e20, mugwort_square, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]), 0u; }, {}, {}, 20000},
            {0xb529b0, mugwort_sight, answers, {let_go, no_handle, AU(b44ef0, AuAny, AuW), AU(6bce00, BasilSo, AuW, AuW, AuW, AuW, AuW), AUC(6c1da0, AuAt<0x14100>), AU(b4ac70, AuAny, AuW), AU(b51a40, AuAt<0x14400>, AuW), AU(6c2090, AuAny, AuW), AU(6bdf10, AuAny, AuW)}, {0x13ce968, 0x1305dd8}, 20000},
            {0x9fadc0, mugwort_surfaces, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(8501c0, AuAny, AuW, AuW, AuW), AU(cd2b50, AuAny, AuW)}, {}, 20000},
            {0x53ecb0, mugwort_films, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(53cd30, AuAny, AuW), AU(53b6a0, AuAny, AuW), AU(53cbd0, AuAny, AuW), AU(53cc60, AuAny, AuW), AU(478360, AuAny, AuW), AU(cd2b50, AuAny, AuW)}, {}, 20000},
            {0x8e59c0, mugwort_marks, given, {known, AUC(40a090, AuAt<0x14400>), AU(8d6e90, BasilMostly, AuW, AuW, AuOut<3>, AuW), {0x8bcc90, (void *)mugwort_where}, AUC(7048e0, AuAny), AU(7036e0, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0xbf6bc0, mugwort_effect, nothing, {AUC(bce010, AuAny, AuW), AU(bf4b20, AuAny, AuW), AU(bce060, AuAny, AuW), AU(bf5bf0, AuAny, AuW, AuW)}, {}, 20000},
            {0x837c30, mugwort_columns, given, {AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)re_alloc}}, {}, 20000},
            {0x7f06f0, mugwort_heap, given_three, {AUF(7f00f0, ThistleLow, AuW, AuW), AUF(7f10e0, AuNoneMostly, AuW, AuW), AUF(7f0110, ThistleLow, AuW, AuW)}, {}, 20000},
            {0xbfa640, mugwort_texture, given, {AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)re_alloc}, AU(c5c7f0, AuAt<0x14400>, AuW, AuIn<2>), AU(c31480, AuAny, AuW, AuW, AuW)}, {}, 20000},
            {0x7cf180, mugwort_met, given, {{0xbcdfc0, (void *)mugwort_rooms}, AUC(bce000, AuAny, AuW), let_go, {0x40f6e0, (void *)feels_of}, AU(762860, AuAny, AuW, AuIn<2>)}, {}, 20000},
            {0xbe2d30, mugwort_parts, answers_two, {alloc, {0xbcdfd0, (void *)re_alloc}, AU(be29e0, AuFirst, AuW, AuW, AuW), AU(be27b0, AuFirst, AuW, AuW, AuW), AU(be2250, AuAny, AuW, AuW), AU(bdc800, AuAny, AuW, AuW, AuW), {0xbe0a50, (void *)mugwort_put_together}}, {}, 10000},
            {0xc40480, mugwort_overlay, given, {AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)re_alloc}, AU(c3e840, BasilSo, AuW, AuW), AU(c50b70, AuAny, AuW, AuW), AUC(c374c0, AuAt<0x14300>), AU(c30290, AuAny, AuX, AuW, AuW, AuW), {0xc51360, (void *)mugwort_at}, {0xc53340, (void *)mugwort_read}, AU(c569b0, AuAny, AuW), AU(c3b860, AuAny, AuW), AU(c3c850, AuAny, AuW, AuW, AuW), AU(c3ad70, AuAny, AuW, AuX, AuW, AuW), AU(c3b130, AuMaybe<0x14400>, AuW, AuW), AU(c3d1d0, AuAny, AuW), AU(c30c80, AuAny, AuX)}, {0x13d0df2}, 20000},
            {0x872770, mugwort_flock, nothing, {AUC(bce000, AuAny, AuW), let_go, no_handle, AU(6710b0, AuAny, AuW), AUC(8839b0, AuAny), AU(87f320, AuAny, AuW, AuW)}, {}, 20000},
            {0xc62ff0, mugwort_next, says_two, {AU(c5d6c0, BasilMostly, AuW, AuW)}, {0x13e6d00}, 40000},
            {0xbe1a00, mugwort_sides, answers, {AU(bdc770, AuAny, AuW, AuW), AU(bdc800, AuAny, AuW, AuW, AuW), AU(be03a0, AuAny, AuW, AuH, AuIn<1>)}, {}, 40000},
            {0x8514d0, mugwort_pools, answers_of, {AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)mugwort_blocks}, AU(84ec40, AuAny, AuW, AuW)}, {}, 10000},
            {0x621100, mugwort_queue, given_two, {{0xbe4060, (void *)sedge_wrote}}, {}, 20000},
            {0xce80a0, mugwort_particles, given_two, {AUC(ce7cc0, AuAt<0x14100>), {0xce7d30, (void *)mugwort_one_less}, {0xce7450, (void *)mugwort_group_gone}, AU(ce7370, AuAny, AuW, AuW, AuW, AuW), AU(ce6820, AuAny, AuW, AuW)}, {}, 40000},
            {0xafd160, mugwort_glows, given_two, {{0xaf8fb0, (void *)mugwort_glow}, AUC(425920, AuAny), AU(9fcaf0, AuAny, AuW), {0xbe8fe0, (void *)alkanet_shape}}, {0x13d0db8, 0x13d0e34, 0x1311438}, 5000},
            {0x58f560, mugwort_rings, answers_two, {AU(58ea70, AuAny, AuW)}, {}, 40000},
            {0xc464d0, mugwort_settings, given, wordy_texts({bytes_room}), {}, 10000},
            {0xcedd90, mugwort_kinds, nothing, {AUC(cec500, AuAt<0x14000>), AU(ced190, AuAny, AuW, AuW), AU(cecee0, AuAny, AuW, AuW), AU(cebc50, AuAny, AuW, AuW)}, {}, 40000},
            {0x721d80, mugwort_two, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {AU(71a8d0, AuAny, AuW), AU(71a900, AuAny, AuW), AU(7214a0, BasilSo, AuW, AuW, AuW, AuW, AuW), AU(721100, BasilSo, AuW, AuW, AuW, AuW, AuW), AU(721020, BasilSo, AuW, AuW, AuW, AuW, AuW), AU(71e6c0, BasilSo, AuW, AuW, AuW, AuW), AU(720f70, BasilSo, AuW, AuW, AuW, AuW), AU(71cfa0, BasilSo, AuW, AuW, AuW, AuW)}, {0x130638c, 0x13063a0}, 40000},
            {0xdfd630, mugwort_filters, row_of, {}, {}, 20000},
            {0x966ec0, mugwort_matches, answers, {{0xbcdfd0, (void *)mugwort_lists}, AU(9659e0, AuAny, AuW)}, {}, 2000},
        });
    }
#endif
