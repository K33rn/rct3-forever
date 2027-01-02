// More of the larger ones (forever/src/rewrite/repeats_zzzzzzzzzzi.cpp).
#if EQUIV_PART == 1
static U b240_small(Rng &r, int most) { return (U)r.range(0, most); }
// paths drawn
static void __thiscall b240_counted(U self, U *a, U *b, U *c) { dev_note(0x727b00, self); for (U *its : {a, b, c}) if (dev_next() % 3 == 0) ++*(uint16_t *)its; }
static void b240_on(U tag, U *to) { dev_note(tag, *to); if (dev_next() % 3 == 0) *(U *)(uintptr_t)*to = dev_next(), *to += 0x80; }
static void __thiscall b240_written(U self, U *a, U *b, U *c, U grid) { h6_note<0x72a4d0>(self, grid), b240_on(0x72a4d0, a), b240_on(0x72a4d0, b), b240_on(0x72a4d0, c); }
static void __fastcall b240_corner(U x, U z, U corner, U grid, U *to) { dev_note(0x728120, x & 0xff), dev_note(0x728120, z & 0xff), dev_note(0x728120, corner), dev_note(0x728120, grid), b240_on(0x728120, to); }
static U __stdcall b240_card(U many, U from) { dev_note(0x724e60, many), dev_note(0x724e60, from); return dev_next(); }
static void b240_paths(Rng &r) {
    b233_begin(r, 0), b235_land(r), rpv_global(0x1306334) = ic_p(B235_E), rpv_global(0x1306338) = (U)r.range(0, 60);
    const U grid = B235_L + 0x80, wide = 5;
    *arena<uint8_t>(grid + 4) = *arena<uint8_t>(grid + 5) = (uint8_t)wide, *arena<uint8_t>(B235_A + 0x54) = (uint8_t)wide, *arena<U>(B235_A + 0x58) = ic_p(B235_A + 0x80), ic_self(4) = 3;
    const int x0 = r.range(0, 4), z0 = r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<uint8_t>(IC_SELF + 0x14 + k) = (uint8_t)(k & 1 ? z0 : x0);
    *arena<uint8_t>(IC_SELF + 0x16) = (uint8_t)r.range(x0 - 1 < 0 ? 0 : x0 - 1, 4 < x0 + 2 ? 4 : x0 + 2), *arena<uint8_t>(IC_SELF + 0x17) = (uint8_t)r.range(z0, 4 < z0 + 1 ? 4 : z0 + 1);
    for (U k = 0; k < 3; k++) {
        const U card = 0x200 + k * 0x20, kept = IC_SELF + 0x28 + k * 12;
        ic_self(0x1c + k * 4) = r.range(0, 1) ? ic_p(card) : 0, rpq_table(card, B235_T, {AUV(4, 7004610, AuAny, AuW)}), *arena<uint16_t>(card + 4) = (uint16_t)r.range(1, 3);
        *arena<U>(kept) = ic_p(B235_D + k * 0x200), *arena<U>(kept + 4) = (U)r.range(0, 4);
    }
    for (U k = 0; k < 25; k++) {
        const U square = B235_B + k * 0x20, path = B235_C + k * 0x98, other = B235_B + 0x400 + k * 0x20;
        *arena<U>(B235_A + 0x80 + k * 4) = r.range(0, 5) ? ic_p(square) : 0;
        *arena<U>(square) = ic_p(square + 0x10), *arena<U>(square + 0x10) = r.range(0, 7) ? ic_p(path) : 0, *arena<uint8_t>(square + 6) = (uint8_t)(r.range(0, 2) ? 0 : r.range(1, 4)), *arena<U>(square + 0xc) = r.range(0, 2) ? 0 : ic_p(other);
        rpq_table(path, B235_T + 0x80, {AUV(0x4c, 7004611, AuYes, AuW, AuW)}), *arena<U>(path + 0x78) = (U)r.range(0, 5) ? 3 : 4, *arena<uint8_t>(path + 0x8c) = (uint8_t)(r.range(0, 2) == 0), *arena<U>(other + 0x1c) = r.range(0, 3) ? 3 : 4;
    }
}
// an archive's head
static void __thiscall b240_read(U file, U place, uint8_t *to, U size, U a, U b, U c) {
    h6_note<0xc53340>(file, place, size, a, b, c);
    *(U *)(uintptr_t)(file + 0x40) += size + (dev_next() % 9 == 0);
    const bool is_turned = (rpv_global(0x13d0df2 & ~3u) >> 16 & 0xff) != 0;
    if (size == 4) { const U its = dev_next() % 4; *(U *)to = is_turned ? its << 24 : its; }
    else if (size == 2) { const U its = dev_next() % 3; *(uint16_t *)to = (uint16_t)(is_turned ? its << 8 : its); }
    else for (U k = 0; k < size; k++) to[k] = (uint8_t)dev_next();
}
static void __stdcall b240_each(U all, U size, U many, U begun, U ended) { for (U its : {all, size, many, begun, ended}) dev_note(0xddcf99, its); if (size == 0x10) for (U k = 0; k < (many < 32 ? many : 32) * 4; k++) ((U *)(uintptr_t)all)[k] = 0; }
static void __thiscall b240_place(U self, U *what, U *to) { h6_note<0xc3b0b0>(self, *what), *to = dev_next(); }
static void __cdecl b240_warned(const char *what, const char *name) { h9c_note(0xc34850, what), h9c_note(0xc34850, name); }
static void __thiscall b240_longer(U **held, U many) { re_note_bytes(0xbd02b0, *held), dev_note(0xbd02b0, many); }
static void b240_head(Rng &r) {
    static const U VERSIONS[] = {1, 2, 5, 0, 5};
    b233_begin(r, 1), *arena<U>(0x60) = r.range(0, 2) ? ic_p(B235_F) : 0, rpv_global(0x13d0df2 & ~3u) = r.range(0, 1) ? 0x10000 : 0, rpv_global(0x10f3058) = (U)(r.range(0, 3) != 0);
    ic_self(0x60) = VERSIONS[r.range(0, 4)], ic_self(0x2c) = b240_small(r, 3), ic_self(0x28) = ic_p(B235_B), *arena<U>(B235_B + 8) = ic_p(B235_C), ic_self(0x6c) = ic_p(B235_A), ic_self(0xa8) = b240_small(r, 2), ic_self(0xb0) = aspen_or_none(r, B235_E);
    *arena<uint8_t>(IC_SELF + 0x65) = (uint8_t)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0x64) = (uint8_t)r.range(0, 1);
    for (U k = 0; k < 9; k++) *arena<U>(B235_A + k * 0x18) = b240_small(r, 3), *arena<U>(B235_A + k * 0x18 + 8) = aspen_or_none(r, B235_A + 0x200 + k * 0x20);
    rpq_table(B235_D, B235_T, {AUV(8, 7004612, AuMaybe<B235_F>, AuW, AuW, AuW)});
    U *const name = re_text("park.common", true);
    name[0] = 1, ic_self(0x24) = (U)(uintptr_t)name;
    if (r.range(0, 1)) name[2] = name[1];
    if (r.range(0, 3) == 0) name[1] = 4;
}
// where a way goes on
static U __thiscall b240_list(U self, U *to) { dev_note(0x72f060, self), *to = ic_p(B235_D); return dev_next() % 4; }
static U __thiscall b240_tile(U self) { dev_note(0x712f80, self); return ic_p(B235_A + dev_next() % 4 * 0x200); }
static U __thiscall b240_from(U self, U gate) { h6_note<7004613>(self, gate); return dev_next() % 3 ? *arena<U>(0x100) : 0; }
static U __thiscall b240_gate(U self, U from) { h6_note<0x4bf3f0>(self, from); return dev_next() % 5 - 1; }
static void b240_way(Rng &r) {
    b233_begin(r, 9), b235_land(r);
    const U grid = B235_L + 0x80, across = (U)*arena<uint8_t>(grid + 4), along = (U)*arena<uint8_t>(grid + 5), wide = 10;
    for (U k = 0; k < 64; k++) *arena<uint8_t>(B235_L + 0x100 + k * 0x18 + 0x12) = (uint8_t)(r.range(0, 1) * 0x20), *arena<uint8_t>(B235_L + 0x100 + k * 0x18 + 0x13) = (uint8_t)(r.next() | r.next());
    for (U k = 0; k < 4; k++) {
        const U tile = B235_A + k * 0x200;
        rpq_table(tile, B235_T, {AUV(0x84, 7004614, AuUpTo<4>, AuW), AUV(0x30, 7004615, AuUpTo<7>, AuW), AUV(0x24, 7004616, AuAny, AuW, AuOut<15>, AuW)});
        for (U n = 0; n < 5; n++) *arena<U>(tile + 0x64 + n * 4) = r.range(0, 1) ? ic_p(B235_A + (U)r.range(0, 3) * 0x200) : 0;
        *arena<uint8_t>(tile + 0x88) = (uint8_t)r.range(0, (int)across - 1), *arena<uint8_t>(tile + 0x89) = (uint8_t)r.range(0, (int)along - 1), *arena<uint8_t>(tile + 0x8b) = (uint8_t)(r.range(0, 1) * 2), *arena<uint8_t>(tile + 0x8c) = (uint8_t)(r.range(0, 5) == 0), *arena<uint8_t>(tile + 0x8d) = (uint8_t)r.range(0, 3), *arena<uint8_t>(tile + 0x8e) = (uint8_t)(r.next() & r.next()), *arena<U>(tile + 0xa4) = r.range(0, 9) ? (U)r.range(-3, 9) : 0xeeeeeeee;
    }
    rpq_table(B235_B, B235_T + 0x100, {AUV(0x38, 7004617, AuYes, AuW), {0x68, (void *)b240_from}, AUV(0x70, 7004618, AuYes, AuW, AuW, AuW)}), *arena<U>(B235_B + 0x70) = r.range(0, 7) ? 2 : 1, rpq_table(B235_B + 0x140, B235_T + 0x200, {AUV(0x3c, 7004619, AuNo, AuW), AUV(0x5c, 7004620, AuNo, AuW)}), *arena<U>(B235_B + 0x800 + 0xa4) = (U)r.range(-1, 4);
    *arena<uint8_t>(B235_C + 0x54) = (uint8_t)wide, *arena<U>(B235_C + 0x58) = ic_p(B235_C + 0x80);
    for (U k = 0; k < 100; k++) *arena<U>(B235_C + 0x80 + k * 4) = r.range(0, 2) ? ic_p(B235_C + 0x400 + (k & 7) * 0x20) : 0;
    for (U k = 0; k < 8; k++) *arena<U>(B235_C + 0x400 + k * 0x20) = ic_p(B235_C + 0x410 + k * 0x20), *arena<U>(B235_C + 0x410 + k * 0x20) = r.range(0, 5) ? ic_p(B235_A + (U)r.range(0, 3) * 0x200) : 0, *arena<uint8_t>(B235_C + 0x406 + k * 0x20) = (uint8_t)r.range(0, 1);
    *arena<U>(B235_F + 0x64) = (U)r.range(7, 10), *arena<U>(B235_F + 0x68) = (U)r.range(7, 10), *arena<U>(B235_F + 0x6c) = ic_p(0x200 + 0);
    for (U k = 0; k < 100; k++) *arena<U>(0x10000 + k * 0x18) = (U)(r.range(0, 5) == 0);
    *arena<U>(B235_F + 0x6c) = ic_p(0x10000);
    rpv_global(0x12f468c) = aspen_or_none(r, B235_E), *arena<U>(B235_E + 8) = wide, *arena<U>(B235_E + 0x10) = ic_p(B235_E + 0x80), *arena<U>(B235_E + 0x40) = ic_p(B235_E + 0x200), au_floats(r, B235_E + 0x200, B235_E + 0x400, 1), *(float *)&rpv_global(0x10f0604) = r.real(-1, 0.5f), rpv_global(0x10f05f8) = (U)(r.range(0, 4) ? r.range(0, 3) : 4), *(float *)&rpv_global(0x1106d08) = (float)r.range(1, 3), rpv_global(0x12f4e4c) = r.next();
    static const uint8_t HOW[] = {0, 2, 2, 4, 6, 0, 2, 2};
    const uint8_t how = HOW[r.range(0, 7)];
    if (how) *arena<U>(0x100) = ic_p(B235_A + (U)r.range(0, 3) * 0x200);
    else *arena<U>(0x100) = (r.next() & 0xffff0000) | (U)r.range(0, (int)along - 1) << 8 | (U)r.range(0, (int)across - 1);
    *arena<uint16_t>(0x10c) = (uint16_t)r.range(0, 4), *arena<uint8_t>(0x10e) = (uint8_t)r.range(0, 7), *arena<uint8_t>(0x10f) = (uint8_t)((r.next() & 0xf9) | how), *arena<U>(0x110) = (U)r.range(0, 9);
    *arena<uint8_t>(0x124) = (uint8_t)r.range(0, 1), *arena<uint8_t>(0x128) = (uint8_t)r.range(0, 1), *arena<uint8_t>(0x12c) = (uint8_t)(r.range(0, 5) ? r.range(0, 3) : r.range(4, 9));
    const bool has_grid = r.range(0, 4) != 0;
    if (!has_grid) {   // (nothing keeps it in then)
        for (U k = 0; k < 4; k++) *arena<uint8_t>(B235_A + k * 0x200 + 0x88) = (uint8_t)r.range(1, 6), *arena<uint8_t>(B235_A + k * 0x200 + 0x89) = (uint8_t)r.range(1, 6);
        if (!how) *arena<U>(0x100) = (r.next() & 0xffff0000) | (U)r.range(1, 6) << 8 | (U)r.range(1, 6);
    }
    U *const a = arena<U>(0x60);
    for (U k = 0; k < 4; k++) a[k] = ic_p(0x120 + k * 4);
    a[4] = has_grid ? ic_p(grid) : 0, a[5] = r.range(0, 1) ? r.next() | 1 : 0, a[6] = (r.next() & ~0xffu) | (U)r.range(0, 1), a[7] = (U)r.range(0, 12), a[8] = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
// a letter on its page
static void *__cdecl b240_room(U size) { if (size < 0x1000) return re_alloc(size); dev_note(0xbcdfd0, size); return dev_next() % 9 ? arena<void>(B235_C - 4) : arena<void>(B235_C - 4); }
static U __thiscall b240_maker(U *room, U **name, const U *looks) { h6_note<0xca1b10>((U)(uintptr_t)room, looks[1], looks[2], looks[3], looks[4], looks[5], looks[6], looks[7]), nb_note(0xca1b10, *name), room[15] = dev_next() % 4 != 0; return (U)(uintptr_t)room; }
static U __thiscall b240_size(U) { return 64; }
static void __thiscall b240_open(U self, U *to, U a, const U *place, U how) { h6_note<7004621>(self, a, place[0], place[1], place[2], place[3], how), to[0] = 0x40, to[1] = ic_p(B235_E); }
static void __thiscall b240_looks(U self, U *to) { h6_note<7004622>(self); for (U k = 0; k < 4; k++) to[k] = dev_next(); }
static void __thiscall b240_drawn(U self, U letter, U *dots, U *wide, U *high, U *spaces, U page) { h6_note<0xca1530>(self, letter, *dots, page), *dots = ic_p(B235_F), *wide = dev_next() % 7, *high = dev_next() % 7, spaces[0] = dev_next(), spaces[1] = dev_next(); }
static void __thiscall b240_measured(U self, U, U *size, U letter) { h6_note<0xca1940>(self, letter); for (U k = 0; k < 3; k++) size[k] = dev_next() % 30; if (dev_next() % 9 == 0) size[0] = ~0u - dev_next() % 99; }
static U __fastcall b240_page(U a, U wide, U high, U b, U kind, U c) { for (U its : {a, wide, high, b, kind, c}) dev_note(0xbfacb0, its); return dev_next() % 4 ? ic_p(B235_D + 0x100) : 0; }
static void b240_glyph(Rng &r) {
    b233_begin(r, 3), rpq_table(IC_SELF, B235_T + 0x100, {AUV(0x78, 7004623, AuAny, AuW, AuW, AuW, AuW)}), *arena<uint16_t>(IC_SELF + 0x664) = (uint16_t)r.range(0, 200), *arena<uint16_t>(IC_SELF + 0x666) = (uint16_t)r.range(0, 60);
    U *const a = arena<U>(0x60);
    a[0] = (U)(r.range(0, 1) * 0x500 + r.range(0, 6)), a[1] = ic_p(B235_A), a[2] = (r.next() & ~0xffu) | (U)(r.range(0, 4) == 0);
    const int many = r.range(0, 6);
    *arena<float>(B235_A) = 1 / (float)r.range(5, 16), *arena<U>(B235_A + 0xc) = (U)many, *arena<U>(B235_A + 0x10) = (U)r.range(0, 90), *arena<U>(B235_A + 0x14) = ic_p(B235_D), *arena<U>(B235_A + 0x1c) = (r.next() & ~3u) | (U)(r.range(0, 9) == 0 ? 1 : r.range(0, 3) ? 2 : 0), *arena<U>(B235_A + 0x20) = r.range(0, 3) ? ic_p(B235_B + 0x800) : 0, *arena<U>(B235_A + 0x68) = ic_p(B235_B), *arena<U>(B235_A + 0x6c) = ic_p(B235_C), *arena<U>(B235_B + 0x83c) = (U)(r.range(0, 3) != 0);
    if (!(*arena<U>(B235_A + 0x1c) & 2)) *arena<U>(B235_A + 0x6c) = 0;
    else *arena<U>(B235_A + 0x20) = ic_p(B235_B + 0x800);
    strcpy(arena<char>(B235_A + 0x28), "Arial");
    *arena<uint16_t>(B235_D + 0x30) = 1, *arena<U>(B235_D + 0x34) = ic_p(B235_D + 0x40), *arena<U>(B235_D + 0x40) = ic_p(B235_D + 0x50), *arena<U>(B235_D + 0x50) = ic_p(B235_D + 0x60), *arena<U>(B235_D + 0x54) = (U)r.range(0, 5);
    for (U k = 0; k < 32; k++) *arena<U>(B235_D + 0x60 + k * 4) = ic_p(B235_D + 0x100);
    rpq_table(B235_D + 0x100, B235_T, {{0x44, (void *)b240_looks}, AUV(0x4c, 7004624, AuAny, AuW), {0x34, (void *)b240_size}, AUV(0x30, 7004625, AuAny, AuW), AUV(0x3c, 7004626, AuAny, AuW), AUV(0x38, 7004627, AuAny, AuW), AUV(0x40, 7004628, AuAny, AuW), {0x18, (void *)b240_open}, AUV(0x1c, 7004629, AuAny, AuW)});
    for (U k = 0; k < 6; k++) { const U its = B235_B + k * 0x24; *arena<uint16_t>(its + 8) = (uint16_t)r.range(0, 200), *arena<uint16_t>(its + 0xa) = (uint16_t)(r.range(0, 2) ? r.range(0, 4) : 0xffff); for (U n = 0; n < 4; n++) *arena<float>(its + 0xc + n * 4) = (float)r.range(0, 7) / 8; }
    for (U k = 0; k < 8; k++) {
        const U slot = B235_C + k * 0x10, more = B235_C + 0x100 + k * 0x10;
        *arena<U>(slot) = r.range(0, 1) ? ic_p(more) : 0, *arena<U>(slot + 8) = k + (U)r.range(0, 1) * 0x500, *arena<U>(slot + 0xc) = many && r.range(0, 3) ? ic_p(0x200 + k * 8) : 0, *arena<U>(more) = 0, *arena<U>(more + 8) = k + (U)r.range(0, 1) * 0x500, *arena<U>(more + 0xc) = many ? ic_p(0x204 + k * 8) : 0;
        for (U n = 0; n < 2; n++) *arena<U>(0x200 + k * 8 + n * 4) = many ? (U)r.range(0, many - 1) : 0;
    }
}
// strings of lights: the kinds in a small table of the test's own, at 0x200
static U __thiscall b240_found(U, const U *kind) { dev_note(0xbe82b0, *kind); for (U k = 0; k < 6; k++) { const U its = *arena<U>(0x200 + k * 4); if (its && *(U *)(uintptr_t)its == *kind) return its; } return 0; }
static void __thiscall b240_put(U, const U *kind, U what) {
    dev_note(0xbe8230, *kind), dev_note(0xbe8230, what);
    for (U k = 0; k < 6; k++) { U &its = *arena<U>(0x200 + k * 4); if (what ? !its : its && *(U *)(uintptr_t)its == *kind) { its = what; return; } }
}
static U __thiscall b240_first(U) { dev_note(0xbe8400, 1); for (U k = 0; k < 6; k++) if (*arena<U>(0x200 + k * 4)) return *arena<U>(0x200 + k * 4); return 0; }
static U *__thiscall b240_string(U *to, U kind) {
    dev_note(0x417d70, kind);
    U *const room = (U *)re_alloc(0x90);
    for (U k = 0; k < 18; k++) to[k] = 0;
    to[2] = (U)(uintptr_t)to, to[6] = (U)(uintptr_t)room, to[11] = kind;
    return to;
}
static void __thiscall b240_edge(U *self, U edge) { dev_note(0x417e40, edge), self[3]++; }
template <U AT> static void __thiscall b240_strung(U self, const U *corners, U x, U z, U) { h6_note<AT>(self, x, z); for (U k = 0; k < 16; k++) dev_note(AT, corners[k]); }
static void __thiscall b240_corners(U self, U *to, U x, U z) { h6_note<7004630>(self, x, z); for (U k = 0; k < 4; k++) for (U n = 0; n < 3; n++) to[k * 4 + n] = dev_next(); }
static void b240_lights(Rng &r) {
    b233_begin(r, 4);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, 4), a[1] = a[0] + (U)r.range(0, 2), a[2] = (U)r.range(0, 4), a[3] = a[2] + (U)r.range(0, 2);
    for (U k = 0; k < 6; k++) *arena<U>(0x200 + k * 4) = 0;
    const U many = (U)r.range(0, 4);
    U before = IC_SELF + 0x20;
    for (U k = 0; k < many; k++) {
        const U its = B235_A + k * 0x100;
        *arena<U>(before) = ic_p(its), *arena<U>(its + 4) = ic_p(before), *arena<U>(its + 8) = ic_p(its), before = its;
        const int edges = r.range(0, 7), x = r.range(0, 4), z = r.range(0, 4);
        *arena<U>(its + 0xc) = (U)edges, *arena<U>(its + 0x10) = ic_p(its + 0x50), *arena<U>(its + 0x18) = ic_p(B235_B + k * 0x100), *arena<U>(its + 0x2c) = (U)r.range(0, 2);
        *arena<U>(its + 0x38) = (U)r.range(z - 1, z), *arena<U>(its + 0x3c) = (U)r.range(z + 1, z + 4), *arena<U>(its + 0x40) = (U)r.range(x - 1, x), *arena<U>(its + 0x44) = (U)r.range(x + 1, x + 4);
        for (U n = 0; n < 8; n++) *arena<U>(its + 0x50 + n * 4) = (U)r.range(0, 9) << 16 | (U)r.range(z, z + 3) << 8 | (U)r.range(x, x + 3);
    }
    *arena<U>(before) = ic_p(IC_SELF + 0x2c), ic_self(0x24) = 0, ic_self(0x2c) = 0, ic_self(0x30) = ic_p(before);
    ic_self(0x50) = ic_p(B235_D), *arena<U>(B235_D + 0x54) = ic_p(B235_E), *arena<uint8_t>(B235_E + 4) = (uint8_t)r.range(3, 9), *arena<uint8_t>(B235_E + 5) = (uint8_t)r.range(3, 9), rpq_table(B235_E, B235_T, {{0x2c, (void *)b240_corners}});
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
            {0x725150, b240_paths, b233_alone, {B235_TEXTS, B235_LAND, AUC(40a010, AuAt<B235_A>), {0x727b00, (void *)b240_counted}, {0x72a4d0, (void *)b240_written}, {0x728120, (void *)b240_corner}, {0x724e60, (void *)b240_card}, AU(7250a0, AuAny, AuW, AuW)}, {0x1306334, 0x1306338, 0x1311650}, 60000},
            {0xc40730, b240_head, b233_one, {B235_TEXTS, AU(c3e840, AuNo, AuW, AuW), AU(c50b70, AuAny, AuW, AuW), {0xc3b0b0, (void *)b240_place}, AU(c3b860, AuUpTo<4>, AuW), AU(c51360, AuAny, AuW), {0xc53340, (void *)b240_read}, AU(c569b0, AuAny, AuW), {0xddcf99, (void *)b240_each}, AUC(bce1d0, AuAt<B235_D>), {0xbd02b0, (void *)b240_longer}, {0xc34850, (void *)b240_warned}}, {0x13d0df0, 0x10f3058}, 30000},
            {0x7e55d0, b240_way, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(U, U, U, U, U, U, U, U, U, U))fn)(ic_p(0x100), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]) & 0xff; }, {AU(531ba0, AuMaybe<B235_B>, AuW, AuW), AUC(491140, AuAt<B235_F>), AU(7ae680, AuYes, AuW, AuB, AuB), AUC(494470, AuAt<B235_E>), AU(494590, AuYes, AuW, AuB, AuB), AU(492350, AuYes, AuW, AuB, AuB), AUC(40a010, AuAt<B235_C>), {0x72f060, (void *)b240_list}, {0x712f80, (void *)b240_tile}, AU(71d6e0, AuNo, AuW, AuB, AuB, AuW, AuW), AU(4cc880, AuMaybe<B235_D>, AuW, AuW, AuB, AuB, AuW, AuW), AU(436660, AuMaybe<B235_B>, AuW), {0x4bf3f0, (void *)b240_gate}, AU(52f2f0, AuAny, AuW), AU(7291a0, AuMaybe<0x15800>, AuW), AU(735fd0, AuMaybe<B235_B>, AuW)}, {0x12f468c, 0x10f05f8, 0x10f0604, 0x1106d08, 0x12f4e4c, 0x1311650}, 120000},
            {0xc06910, b240_glyph, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {{0xbcdfc0, (void *)re_alloc}, {0xbcdfd0, (void *)b240_room}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbcf850, (void *)nb_text_from}, AU(bd51c0, AuAny, AuW, AuW, AuW, AuW), {0xca1b10, (void *)b240_maker}, AU(ca14f0, AuAny, AuW), {0xddcf99, (void *)b240_each}, AU(be6730, AuAny, AuW), AU(be6780, AuAny, AuW, AuW, AuW), {0xbfacb0, (void *)b240_page}, {0xca1940, (void *)b240_measured}, {0xca1530, (void *)b240_drawn}}, {}, 60000},
            {0x41a090, b240_lights, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; }, {B235_TEXTS, AU(4188f0, AuAny, AuW), {0x417d70, (void *)b240_string}, {0x417e40, (void *)b240_edge}, AU(419410, AuAny, AuW), AU(be79b0, AuAny, AuW, AuW, AuW), AU(be88b0, AuAny, AuW), {0xbe82b0, (void *)b240_found}, {0xbe8230, (void *)b240_put}, AU(be83b0, AuAny, AuW, AuW), {0xbe8400, (void *)b240_first}, AU(800860, AuAny, AuW), {0x419bb0, (void *)&b240_strung<0x419bb0>}, {0x419d90, (void *)&b240_strung<0x419d90>}, {0x419f10, (void *)&b240_strung<0x419f10>}, AU(4189a0, AuAny, AuW)}, {}, 40000},
        });
    }
#endif
