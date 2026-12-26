// Fifteen larger functions: rows and columns of a list, a line by its first letter, an effect's stages, a group shown, watches, a coat moved, meshes and ground drawn, a mesh made simpler, windows put, things ended (forever/src/rewrite/repeats_zzzzzg.cpp).
#if EQUIV_PART == 1
template <class F> static void willow_list(U head, U nodes, U many, F thing) {   // {next, before, its thing}, with an end that has no next
    *arena<U>(head) = ic_p(nodes);
    for (U k = 0; k <= many; k++) {
        const U at = nodes + k * 0x10;
        *arena<U>(at) = k < many ? ic_p(at + 0x10) : 0, *arena<U>(at + 4) = k ? ic_p(at - 0x10) : ic_p(head), *arena<U>(at + 8) = k < many ? thing(k) : 0;
    }
}
static void willow_beside(U one, U other) { *arena<U>(one) = *arena<U>(one + 4) = ic_p(other), *arena<U>(other) = *arena<U>(other + 4) = ic_p(one); }
static const char *const WILLOW_NAMES[] = {"apple", "Bank", "zebra", "1st", "Zoo", "bank", "\xe1rbol", ""};
// a list's rows
static const char *__thiscall willow_name(U *self) { return dev_note(7002946, h6_at(self)), WILLOW_NAMES[self[1]]; }
static U __thiscall willow_row(U self, U **text, U colour, U high) { return h6_note<0xc661d0>(self, colour, high), nb_note(0xc661d1, *text), self; }
static void willow_rows(Rng &r) {
    const U many = (U)r.range(0, 5);
    ic_self(0xf8) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {AUV(0xbc, 7002947, AuAny, AuW, AuW)});
    for (U k = 0; k < 5; k++) rpq_table(0x14100 + k * 0x20, swift_table(1), {{0, (void *)&willow_name}}), *arena<U>(0x14104 + k * 0x20) = (U)r.range(0, 7), *arena<U>(0x15074 + k * 0x80) = ic_p(0x14000 + k * 0x10);
    willow_list(AU_A + 0xb0, 0x14000, many, [](U k) { return ic_p(0x14100 + k * 0x20); }), ic_self(0xf4) = (U)r.range(-1, (int)many - 1);
}
static void willow_added(Rng &r) {
    strewn_args(r, 4), willow_rows(r), arena<U>(0x60)[0] = (U)(uintptr_t)re_one_of(RE_WORDS), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)(r.range(0, 3) != 0), arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[3] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    if (r.range(0, 5) == 0) arena<U>(0x60)[0] = 0, arena<U>(0x60)[1] &= ~0xffu;
}
static U __thiscall willow_row_at(U rows, U which) { return h6_note<0xc62240>(rows, which), ic_p(0x15000 + which * 0x80); }
static void willow_key(Rng &r) {
    static const U KEYS[] = {'A', 'B', 'Z', 'a', 'b', 'z', '1', '@', '[', '`', '{', 0x10003, 0x10004, 0x1000a, 0x1000b, 0x10005, 0x10009, 0x1000c, 0x10002};
    strewn_args(r, 1), willow_rows(r), arena<U>(0x60)[0] = ic_p(0x14f00), *arena<U>(0x14f00) = r.range(0, 9) ? 8 : r.next(), *arena<U>(0x14f04) = KEYS[r.range(0, r.range(0, 1) ? 18 : 5)];
}
// columns
static U __thiscall willow_wider(U *list, U many) {
    h6_note<0xa53b80>((U)(uintptr_t)list, many), list[0] = (U)(uintptr_t)re_alloc(many * 8 + 8), list[1] = many;
    for (U k = 0; k < many; k++) ((U *)(uintptr_t)list[0])[k * 2] = dev_next(), ((U *)(uintptr_t)list[0])[k * 2 + 1] = (U)(uintptr_t)re_text(re_one_of(RE_WORDS));
    return dev_next();
}
static void willow_columns(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), *arena<U>(0x14004) = wordy_any(), *arena<U>(0x14008) = (U)r.range(-1, 4), *arena<U>(0x1400c) = ic_p(0x14100), *arena<U>(0x14010) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<U>(0x14104 + k * 8) = wordy_any();
}
// an effect
static U *__thiscall willow_colour(U *to, U a, U b, U c, U d) { return h6_note<0x402c40>(a, b, c, d), to[0] = dev_next(), to; }
static void willow_effect(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 6), ic_self(0x4c) = (U)(r.range(0, 1) ? 0 : r.range(0, 5)), ic_self(0xc) = ic_p(0x14000), *arena<U>(0x14018) = ic_p(0x14100), *arena<float>(0x14004) = (float)r.range(-1, 2), ic_self(0x28) = r.range(0, 1) ? ~0u : r.next(), ic_self(0x2c) = (U)r.range(-1, 3), ic_self(0x100) = (U)r.range(-1, 2);
    rpv_global(0x12f018c) = ic_p(AU_A), *arena<U>(AU_B + 0x78) = ic_p(AU_C), *arena<U>(AU_C + 0x10) = ic_p(0x15000), *arena<U>(AU_D + 0xc) = ic_p(0x15400), rpv_global(0x1106e38) = r.next(), rpv_global(0x10f0a18) = r.next(), rpv_global(0x10f0a1c) = r.next(), rpv_global(0x13d3184) = (U)r.range(0, 2), rpv_global(0x10edc30) = (U)r.range(0, 2);
}
// a group
static U __thiscall willow_box(U self, U a, U b, U group, U listed, const U *ways) {
    h6_note<0xa9cca0>(self, a, b, group, listed, ways[1]);
    for (U k = 0; k < ways[1]; k++) dev_note(0xa9cca1, ((const U *)(uintptr_t)ways[0])[k]);
    return dev_next();
}
static void willow_group(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1310f90) = 1, rpv_global(0x13ce3dc) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0x50) = r.range(0, 5) ? ic_p(0x14400) : 0, ic_self(0x64) = ic_p(0x14480), willow_list(0x14480, 0x14490, 0, [](U) { return 0u; });
    for (U k = 0; k < 3; k++) quick_link(0x14100 + k * 0x20 - IC_SELF, k);
    willow_list(IC_SELF + 0x54, 0x14000, (U)r.range(0, 3), [&](U k) { return r.range(0, 5) ? ic_p(0x14100 + k * 0x20) : 0; });
    tarn_class<0x10e00>(r, 0x14800, swift_table(0), {}, r.range(0, 4) ? 2 : 0, 0), tarn_class<0x10e80>(r, 0x14a00, swift_table(1), {}, r.range(0, 4) ? 2 : 0, 0);
    for (U k = 0; k < 2; k++) *arena<U>(0x148cc + k * 0x200) = aspen_or_none(r, 0x14c00 + k * 0x80), *arena<U>(0x14c5c + k * 0x80) = r.range(0, 2) ? 0 : r.next();
    for (U k = 0; k < 3; k++) *arena<U>(0x14504 + k * 0x20) = ic_p(0x14600 + k * 0x20), *arena<U>(0x1460c + k * 0x20) = r.range(0, 5) ? ic_p(0x14800 + (U)r.range(0, 1) * 0x200) : 0;
    willow_list(0x14400, 0x14410, (U)r.range(0, 3), [](U k) { return ic_p(0x14500 + k * 0x20); });
}
// watches
template <U AT> static U __thiscall willow_more(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static U __thiscall willow_moved(U *to, const U *from) { return h6_note<0x8760c0>((U)(uintptr_t)to, h6_at(from)), to[5] = from[5], dev_next(); }
static void willow_watched(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(AU_A), *arena<U>(AU_A + 0xcc) = ic_p(AU_B), *arena<U>(AU_B + 4) = r.next(), *arena<U>(AU_B + 0x18) = ic_p(0x14800), *arena<U>(AU_B + 0x48) = r.range(0, 1) ? (U)r.range(0xc, 0xf) : (U)r.range(0xa, 0x12), *arena<U>(0x14804) = (U)r.range(0, 5), *arena<U>(0x14808) = (U)r.range(0, 12);
    const U kind = *arena<U>(AU_B + 0x48), list = kind == 0x10 ? 0x38 : 4 + (kind - 0xc) * 0xc;
    if (kind == 0x11) quick_link(0x44, 0);
    else if (kind >= 0xc && kind <= 0x10) {
        const U many = (U)r.range(0, 4);
        ic_self(list) = ic_p(0x14000), ic_self(list + 4) = many + (U)r.range(0, 1), ic_self(list + 8) = many;
        for (U k = 0, when = (U)r.range(-3, 1); k < 5; k++, when += (U)r.range(0, 3)) quick_link(0x14000 + k * 0x18 - IC_SELF, k), *arena<U>(0x14014 + k * 0x18) = when;
    }
}
// a coat
static U **__thiscall willow_named(const U *its, U **to) { return dev_note(0x53cb80, h6_at(its)), *to = re_text(WILLOW_NAMES[*its]), to; }
static U __thiscall willow_same(U *const *one, U *const *other) {
    const U *const a = *one, *const b = *other;
    return nb_note(0xbce970, a), nb_note(0xbce971, b), a[1] != b[1] || memcmp((const void *)(uintptr_t)a[3], (const void *)(uintptr_t)b[3], a[1] * 2) ? (dev_next() | 1) : 0;
}
static void willow_coat(Rng &r) {
    strewn_args(r, 2);
    const U many = (U)r.range(1, 4), from = (U)r.range(0, (int)many - 1), to = (U)r.range(0, (int)many - 1), first = (U)r.range(0, 3), here = (U)r.range(0, 2);
    arena<U>(0x60)[0] = ic_p(0x15000), arena<U>(0x60)[1] = ic_p(0x15100), ic_self(0x30) = ic_p(0x14000), ic_self(0x34) = many;
    *arena<U>(0x1505c) = ic_p(0x14100 + from * 0x10), *arena<U>(0x15060) = wordy_text("the coat"), *arena<U>(0x15100) = wordy_text(WILLOW_NAMES[first + to]);
    for (U k = 0; k < many; k++) {
        const U group = 0x14200 + k * 0x20;
        *arena<U>(0x14000 + k * 4) = ic_p(group), *arena<U>(group) = ic_p(0x14100 + k * 0x10), *arena<U>(0x14100 + k * 0x10) = first + k, *arena<U>(group + 0x14) = ic_p(0x14300 + k * 0x20), willow_beside(0x14300 + k * 0x20, 0x14310 + k * 0x20);
        willow_list(group + 4, 0x14400 + k * 0x80, 3, [=](U j) { return ic_p(0x14800 + (k * 4 + j) * 0x10); });
        for (U j = 0; j < 3; j++) *arena<U>(0x14800 + (k * 4 + j) * 0x10) = wordy_text(j == here ? "the coat" : j ? "Coat" : "a coat");
    }
}
// a mesh with its look
static U __thiscall willow_tinted(U colours, U *to, U how) { return h6_note<0x42dd30>(colours, how), to[0] = dev_next() % 4, dev_next(); }
static void willow_mesh(Rng &r) {
    strewn_args(r, 6), arena<U>(0x60)[1] = (U)r.range(0, 3), arena<U>(0x60)[2] = ic_p(0x15000), arena<float>(0x60)[4] = (float)r.range(0, 9) / 9.0f, arena<U>(0x60)[5] = (U)r.range(-1, 4), ic_self(0) = ic_p(0x14000), ic_self(8) = ic_p(0x14040);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x20), *arena<U>(0x14110 + k * 0x20) = (r.next() & ~0x9000u) | (U)r.range(0, 1) * 0x1000 | (U)r.range(0, 1) * 0x8000;
    if (!(*arena<U>(0x14110 + arena<U>(0x60)[1] * 0x20) & 0x9000) && r.range(0, 3) == 0) arena<U>(0x60)[2] = 0;
    rpv_global(0x1106e38) = ic_p(AU_B), *arena<U>(AU_B + 0x14) = ic_p(0x14060), *arena<U>(AU_B + 0x18) = (U)r.range(0, 4), rpv_global(0x1103be0) = r.next(), rpv_global(0x13d0db8) = ic_p(0x14f00);
    rpq_table(0x14f00, swift_table(3), {AUV(0x44, 7002948, AuAny, AuW, AuW), AUV(0xac, 7002949, AuAny, AuW, AuW, AuW), AUV(0xb8, 7002950, AuAny, AuW, AuW, AuW)});
}
// the ground
static U __thiscall willow_begun(U *, const U *look, const U *a, const U *b, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(0x499160, *look), dev_note(0x499161, *a), dev_note(0x499162, *b), dev_next(); }
static void willow_ground(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x15000), ic_self(0xc) = r.next(), ic_self(0x14) = (U)r.range(0, 2), ic_self(0x10) = (U)r.range(0, 1), ic_self(0x18) = (U)r.range(0, 1), ic_self(0x28) = ic_p(0x14000), ic_self(0x2c) = (U)r.range(-1, 4), ic_self(0x34) = (U)(r.range(0, 1) ? 0 : r.range(0, 3)), *arena<U>(0x15028) = (U)r.range(0, 1), *arena<U>(0x1502c) = r.range(0, 4) ? 3 : 2, *arena<U>(0x15030) = (U)r.range(0, 1), *arena<U>(AU_A + 0x78) = r.next();
    const int few = r.range(1, 6);
    for (U k = 0; k < 4; k++) {
        const U its = 0x14000 + k * 0x130;
        for (U at : {0x48u, 0x68u, 0xa0u, 0xe0u, 0x120u}) *arena<U>(its + at) = r.range(0, few) ? (U)r.range(-1, 0) : (U)r.range(1, 5);
        *arena<U>(its) = (U)r.range(r.range(0, 1), 3), *arena<U>(its + 8) = (U)r.range(0, 1), *arena<U>(its + 0xc) = (U)r.range(0, 1);
    }
    *arena<U>(0x15040) = (U)r.range(0, 1), *arena<U>(0x15044) = (U)r.range(0, 1);
    rpv_global(0x13d0db8) = ic_p(0x14f00), rpq_table(0x14f00, swift_table(3), {AUV(0xac, 7002951, AuAny, AuW, AuW, AuW)});
}
// what is under a building
static U __fastcall willow_square(U at_x, U at_z, U x, U z, U *to_x, U *to_z, U way, U plan) { return h6_note<0x8275d0>(at_x, at_z, x, z, way, plan), *to_x = dev_next() % 9 - 1, *to_z = dev_next() % 9 - 1, dev_next(); }
static void willow_under(Rng &r) {
    strewn_args(r, 0), ic_self(0x9c) = ic_p(0x14000), rpv_global(0x1310ef8) = ic_p(AU_A), *arena<U>(AU_A + 0x48) = (U)r.range(3, 8), *arena<U>(AU_A + 0x4c) = (U)r.range(3, 8), *arena<U>(0x14010) = (U)r.range(1, 9), *arena<U>(0x14014) = (U)r.range(1, 9), *arena<U>(0x14034) = (U)r.range(-1, 4), *arena<U>(0x14038) = ic_p(0x14100);
    for (U k = 0; k < 4; k++)
        for (U at : {0u, 4u, 0x1cu, 0x20u}) *arena<U>(0x14100 + k * 0x58 + at) = (U)r.range(0, 1);
}
// a mesh made simpler
static U __thiscall willow_inside(const U *self, U corner, int x, int z, int x_to, int z_to) {
    h6_note<0x9375c0>((U)(uintptr_t)self, corner, x, z, x_to, z_to);
    if (corner == 0xffff) return (dev_next() & ~0xffu) | (dev_next() % 3 == 0);
    const int wide = (int)self[0xc], its_x = (int)corner % wide, its_z = (int)corner / wide;
    return (dev_next() & ~0xffu) | (its_x >= x && its_x <= x_to && its_z >= z && its_z <= z_to);
}
static U __thiscall willow_longer(U *list, U many) {
    h6_note<0x493860>((U)(uintptr_t)list, many);
    void *const to = re_alloc(many * 2);
    return memcpy(to, (const void *)(uintptr_t)list[0], list[1] * 2), list[0] = (U)(uintptr_t)to, list[1] = many, dev_next();
}
static void willow_simpler(Rng &r) {
    strewn_args(r, 1);
    const U wide = (U)r.range(2, 6), high = (U)r.range(2, 6), many = (U)r.range(0, 12);
    arena<U>(0x60)[0] = (U)r.range(0, 2), ic_self(8) = (U)r.range(3, 30), ic_self(0x18) = many * 3, ic_self(0x1c) = ic_p(0x14200), ic_self(0x20) = many * 3 + (U)r.range(0, 9), ic_self(0x30) = wide, ic_self(0x34) = high, ic_self(0x38) = ic_p(0x14000);
    for (U k = 0; k < wide * high; k++) *arena<uint16_t>(0x14000 + k * 2) = (uint16_t)k;
    for (U k = 0; k < many; k++) {
        const U at = (U)r.range(0, (int)high - 2) * wide + (U)r.range(0, (int)wide - 2);
        *arena<uint16_t>(0x14200 + k * 6) = (uint16_t)at, *arena<uint16_t>(0x14202 + k * 6) = (uint16_t)(at + wide), *arena<uint16_t>(0x14204 + k * 6) = (uint16_t)(at + 1);
    }
}
// a path's squares
static U __thiscall willow_sets(U self, U a, U b, U c) { return h6_note<0x947720>(self, a, b, c), rpv_global(0x133a270) = ic_p(AU_A), dev_next(); }
static void willow_squares(Rng &r) {
    strewn_args(r, 0), ic_self(0) = ic_p(0x14000), ic_self(4) = (U)r.range(0, 3), ic_self(0x10) = (U)r.range(0, 3), ic_self(0x18) = (U)r.range(0, 2), ic_self(0x1c) = (U)r.range(0, 6), willow_list(IC_SELF + 0x58, 0x14200, (U)r.range(0, 3), [&](U) { return r.next(); });
    const int few = r.range(0, 3);
    for (U k = 0; k < 6; k++) *arena<U>(0x14000 + k * 4) = r.range(0, few) ? 0 : ic_p(0x14100 + k * 4);
    rpv_global(0x12f468c) = r.range(0, 1) ? ic_p(AU_B) : 0, rpv_global(0x133a270) = r.range(0, 2) ? ic_p(AU_A) : 0, apt_byte(r, AU_A + 0x2c, 1), ic_self(0x20) = aspen_or_none(r, 0x14300), *arena<U>(0x14304) = (r.next() & ~0xffffu) | (U)r.range(1, 2), rpq_table(0x14300, swift_table(0), {AUV(4, 7002952, AuAny, AuW)});
    for (U at : {0x90u, 0x84u, 0x78u, 0x4cu, 0x40u}) ic_self(at) = aspen_id(r);
}
// a view
static void willow_view(Rng &r) {
    strewn_args(r, 0), nt_handles(), ic_self(0x54) = aspen_or_none(r, 0x14000), ic_self(0x60) = ic_self(0x54) ? (U)r.range(-1, 4) : 0, ic_self(0x64) = aspen_or_none(r, 0x14100), *arena<U>(0x14108) = aspen_or_none(r, 0x14204), *arena<U>(0x14200) = (U)r.range(0, 5), ic_self(0x50) = aspen_id(r), ic_self(0x58) = aspen_id(r), ic_self(0x2b4) = aspen_id(r), ic_self(0xb0) = aspen_or_none(r, 0x14304), *arena<U>(0x14300) = (U)r.range(0, 5);
    quick_link(0xb8, 0), quick_link(0x94, 1), quick_link(0x78, 2);
    for (U k = 0; k < 4; k++) apt_byte(r, 0x14000 + k * 0xc, 1), *arena<U>(0x14004 + k * 0xc) = aspen_or_none(r, 0x15000 + k * 0x20);
    ic_self(0x68) = aspen_or_none(r, 0x15080), ic_self(0x6c) = aspen_or_none(r, 0x150a0), ic_self(0x30) = aspen_or_none(r, 0x150c0);
    for (U k = 0; k < 7; k++) rpq_table(0x15000 + k * 0x20, swift_table(0), {AUV(0, 7002953, AuAny, AuW, AuW), AUV(4, 7002954, AuAny, AuW, AuW)});
}
// kinds of shaders
static void willow_kinds(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x13e6cf8) = (r.next() & ~0xffu) | (*arena<U>(0x60) & 0xff ? 0 : 1), rpv_global(0x13e6bb0) = ic_p(0x14000);
    for (U k = 0; k < 15; k++) *arena<U>(0x14000 + k * 4) = aspen_id(r);
}
// windows
static U __thiscall willow_into(U *self, U owner) { return h6_note<0x6b0d50>((U)(uintptr_t)self, owner), self[0x3c / 4] = owner, dev_next(); }
static U __fastcall willow_resized(U window, U how, U, U) { return dev_note(0x6af460, window), dev_note(0x6af461, how & 0xff), dev_next(); }
static void willow_window(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 8), arena<U>(0x60)[1] = ic_p(0x15000);
    if (arena<U>(0x60)[0] == 8 && r.range(0, 1)) arena<U>(0x60)[1] = 0;
    const U owners[] = {0x15000, 0x15200, 0x15400};   // (the other, which may be the owner itself; its own; another)
    for (U k = 0; k < 3; k++) {
        rpq_table(owners[k], swift_table(0), {AUV(0x18, 7002955, AuAny, AuW, AuW), AUV(0x1c, 7002956, AuAny, AuW, AuW)}), *arena<U>(owners[k] + 0x94) = r.next();
        for (U j = 0; j < 4; j++) {
            const U list = 0x14000 + (k * 4 + j) * 0x20;
            willow_beside(list, list + 0x10), *arena<U>(owners[k] + (const U[]){0x4c, 0x5c, 0x64, 0x74}[j]) = ic_p(list);
        }
    }
    *arena<U>(0x1503c) = ic_p(0x15200), willow_beside(0x15040, 0x14400), willow_beside(IC_SELF + 0x40, 0x14410);
    ic_self(0x3c) = r.range(0, 3) ? ic_p(owners[r.range(0, 2)]) : 0, rpv_global(0x1342708) = aspen_id(r), rpq_table(IC_SELF, swift_table(1), {AUV(0x10, 7002957, AuAny, AuW)});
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
            {0xc69190, willow_added, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; }, wordy_texts({all_there, {0xc661d0, (void *)willow_row}, {0xde22df, (void *)broom_compared}, AU(c679e0, AuAny, AuW, AuW, AuW)}), {}, 20000},
            {0xa54220, willow_columns, answers_of, wordy_texts({all_there, AU(a532a0, AuUpTo<5>, AuW), {0xa53b80, (void *)willow_wider}, AU(a517c0, AuAny, AuW)}), {}, 20000},
            {0x86d130, willow_effect, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AU(860790, AuAny, AuW, AuOutW<16>), AU(8a0530, AuAny, AuW, AuW), AU(860550, AuAny, AuW, AuW), AU(45e4f0, AuAny, AuW, AuW), AUC(87c930, AuAt<AU_D>), AU(87ca90, AuUpTo<4>, AuW, AuIn<16>, AuW, AuW, AuW, AuW), AU(87b8f0, AuAny, AuW, AuW, AuW), AU(87bac0, AuAny, AuW, AuW, AuW), AU(87c330, AuAny, AuW, AuW), AU(869bf0, AuAny, AuW), AUC(425920, AuAt<AU_B>), AU(89fef0, AuAny, AuW, AuW, AuW, AuW, AuIn<16>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuB), AU(87bb00, AuAny, AuW, AuW), {0x402c40, (void *)willow_colour}, AU(87bae0, AuAny, AuW, AuW, AuIn<1>), AU(8656e0, AuAny, AuW)}, {0x12f018c, 0x1106e38, 0x10f0a18, 0x10f0a1c, 0x13d3184, 0x10edc30}, 30000},
            {0xc65490, willow_key, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, {{0xc62240, (void *)willow_row_at}, AU(c65160, AuAny, AuW, AuW), AU(c32ee0, AuUpTo<9>, AuW), AU(c62da0, AuAny, AuW, AuW)}, {}, 50000},
            {0xa9d4a0, willow_group, answers, {all_there, let_go, {0xbcdfd0, (void *)re_alloc}, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(a85490, AuUpTo<2>, AuW), AU(ac3e30, AuFirst, AuW), AU(ac2c50, AuUpTo<2>, AuW), AU(40f6e0, AuFirst, AuW, AuW), {0xa9cca0, (void *)willow_box}}, {0x1310f90, 0x13ce3dc, 0x10f2190}, 20000},
            {0x877cd0, willow_watched, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {handle, let_go, {0x877ab0, (void *)&willow_more<0x877ab0>}, {0x876dd0, (void *)&willow_more<0x876dd0>}, {0x8760c0, (void *)willow_moved}}, {}, 30000},
            {0x53d8f0, willow_coat, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, wordy_texts({all_there, {0x53cb80, (void *)willow_named}, {0xbce970, (void *)willow_same}}), {}, 10000},
            {0xcf09b0, willow_mesh, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, {AU(42d200, AuAny, AuOutW<4>), {0x42dd30, (void *)willow_tinted}, AU(465860, AuUpTo<4>, AuW), AU(cc1c60, AuUpTo<4>, AuW), {0x402c40, (void *)willow_colour}, {0x5bab50, (void *)kelp_begun}, AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x1106e38, 0x1103be0, 0x13d0db8}, 20000},
            {0x853dc0, willow_ground, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AU(cc1c60, AuUpTo<2>, AuW), AU(84d3a0, AuAny, AuW, AuW, AuW), AU(84d470, AuAny, AuW, AuW), AUC(425920, AuAt<AU_A>), AU(9f8b40, AuAny, AuW, AuW, AuW), {0x499160, (void *)willow_begun}, AU(cd6480, AuAny, AuW), AU(8583e0, AuAny, AuW, AuW), AU(858bb0, AuAny, AuW, AuW), AU(8595a0, AuAny, AuW, AuW), AU(85a060, AuAny, AuW, AuW), AU(8588d0, AuAny, AuW, AuW, AuW)}, {0x13d0db8}, 30000},
            {0x82b350, willow_under, nothing, {{0x8275d0, (void *)willow_square}, AU(874cf0, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x1310ef8}, 20000},
            {0x937b20, willow_simpler, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x9375c0, (void *)willow_inside}, {0x493860, (void *)willow_longer}}, {}, 20000},
            {0x90dc10, willow_squares, nothing, {all_there, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(9421a0, AuAny, AuW), AUC(494470, AuAt<AU_C>), AU(4944d0, AuAny, AuW, AuW, AuW, AuW, AuW), {0x947720, (void *)willow_sets}, AU(800860, AuAny, AuW), AU(9454e0, AuAny, AuW, AuW), AU(478360, AuAny, AuW)}, {0x12f468c, 0x133a270}, 20000},
            {0xb74ae0, willow_view, nothing, {let_go, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(b75d10, AuAny, AuW), AUC(b4af50, AuAny), AU(440ed0, AuAny, AuW), AU(6835a0, AuAny, AuW), AU(8fb110, AuAny, AuW), AU(cd2b50, AuAny, AuW)}, {}, 20000},
            {0xc55580, willow_kinds, [](void *fn) { return ((void(__fastcall *)(U))fn)(arena<U>(0x60)[0]), 0u; }, {all_there, {0xbcdfd0, (void *)re_alloc}, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AUF(c553e0, AuAny, AuB, AuX)}, {0x13e6cf8, 0x13e6bb0}, 5000},
            {0x6b1330, willow_window, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, {AUF(68f640, AuUpTo<1>, AuW, AuW, AuW, AuW), {0x6b0d50, (void *)willow_into}, AU(6ad600, AuAny, AuW), {0x6af460, (void *)willow_resized}, AU(6ae130, AuAny, AuW), AU(6ae2f0, AuAny, AuW), AU(a1f860, AuAny, AuW, AuW)}, {0x1342708}, 50000},
        });
    }
#endif
