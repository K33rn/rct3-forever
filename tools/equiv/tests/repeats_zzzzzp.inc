// Twenty-three larger functions: copies of a mesh made, listed, drawn and ended, a tree of threes, room in a page, looks set, an #if worked out, surfaces, files asked for, shaders read, effects, plans, choices, places by name, corners in order, sums, squares, followers (forever/src/rewrite/repeats_zzzzzp.cpp).
#if EQUIV_PART == 1
// copies of a mesh
static U __thiscall fennel_more_copies(U *self, U many) { return h6_note<0xcebe40>((U)(uintptr_t)self, many), self[3] = self[2] + 1 + dev_next() % 3, dev_next(); }
static void fennel_copy(Rng &r) {
    strewn_args(r, 6), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14100), arena<U>(0x60)[2] = ic_p(0x14200), rpv_global(0x1310e60) = ic_p(0x14240);
    ic_self(0) = ic_p(0x14400), ic_self(4) = ic_p(0x14300), ic_self(8) = (U)r.range(0, 4), ic_self(0xc) = (U)r.range(0, 5), ic_self(0x58) = ic_p(0x14800), *arena<U>(0x14124) = (U)r.range(0, 4), *arena<U>(0x14128) = ic_p(0x14140);
    for (U k = 0; k < 3; k++) *arena<U>(0x14200 + k * 4) = (U)r.range(0, 31);
    for (U k = 0; k < 8; k++) *arena<U>(0x14300 + k * 4) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<U>(0x14140 + k * 4) = ic_p(0x14160 + k * 8), *arena<U>(0x14164 + k * 8) = r.range(0, 3) ? ic_p(0x14260 + k * 0x20) : 0, *arena<U>(0x14464 + k * 0x70) = ic_p(0x14600 + k * 0x40), *arena<U>(0x1446c + k * 0x70) = (U)r.range(0, 4);
}
static void *__cdecl fennel_numbers(U size) {   // (some of what is read from it was never put there)
    U *const p = (U *)re_alloc(size);
    for (U k = 0; k < size / 4; k++) p[k] = dev_next() % 16;
    return p;
}
static U __thiscall fennel_pages(U *self, U many) { return h6_note<0xcebc50>((U)(uintptr_t)self, many), self[0xf] = many, dev_next(); }
static void fennel_list(Rng &r) {   // what a list of copies has
    const int at_once = r.range(1, 4), shapes = r.range(1, 4);
    ic_self(8) = (U)r.range(0, 1), ic_self(0x1c) = ic_p(0x14100), *arena<U>(0x14100) = ic_p(0x14120), *arena<U>(0x14104) = (U)shapes, ic_self(0x20) = (U)at_once, ic_self(0x44) = ic_p(0x14200), ic_self(0x48) = (U)r.range(0, shapes - 1), ic_self(0x54) = ic_p(0x14400);
    for (int k = 0; k < shapes; k++) *arena<U>(0x14128 + (U)k * 0x10) = (U)(k == shapes - 1 ? at_once : r.range(0, at_once));
    for (U k = 0; k < 16; k++) *arena<U>(0x14200 + k * 4) = ic_p(0x14240 + k * 0x10), *arena<U>(0x14240 + k * 0x10) = (U)r.range(0, 3);
    for (U k = 0; k < 40; k++) *arena<U>(0x14400 + k * 4) = (U)r.range(0, 15);
    *arena<U>(0x14f00) = ic_p(0x16000);
    for (U k = 0; k < 16; k++) apt_byte(r, 0x16058 + k * 0x70, 2), *arena<U>(0x16064 + k * 0x70) = ic_p(0x16800 + k * 0x20);
}
static void fennel_listed(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 15), fennel_list(r), ic_self(0x4c) = (U)r.range(0, 8), ic_self(0x50) = ic_self(0x4c) + (U)r.range(0, 1), ic_self(0x3c) = (ic_self(0x4c) + ic_self(0x20) - 1) / ic_self(0x20);
    for (U k = 0; k < 16; k++) for (U j = 0; j < 2; j++) *arena<U>(0x16804 + k * 0x20 + j * 0xc) = (U)r.range(0, 3) ? 1 : r.next(), *arena<U>(0x16808 + k * 0x20 + j * 0xc) = (U)r.range(0, 15);
}
static void fennel_paged(Rng &r) {
    strewn_args(r, 0), alkanet_device(r), fennel_list(r), ic_self(0x4c) = (U)r.range(-1, 9), ic_self(0x3c) = (U)r.range(0, 3), ic_self(0x10) = ic_p(0x14000), ic_self(0xc) = ic_p(0x14040), *arena<U>(0x14058) = (U)r.range(0, 5), *arena<U>(0x1405c) = (U)r.range(0, 4), *arena<U>(0x14064) = ic_p(0x14080);
    for (U k = 0; k < 4; k++) rpv_global(0x10f4688 + k * 4) = r.next();
}
static void fennel_pool(Rng &r) {
    strewn_args(r, 0), ic_self(0) = aspen_or_none(r, 0x14020), ic_self(0xc) = ic_self(0) ? (U)r.range(-1, 4) : 0, ic_self(4) = aspen_id(r);
    const U lists[4] = {0x10, 0x28, 0x40, 0x58}, many[4] = {0x20, 0x38, 0x50, 0x70};
    for (U k = 0; k < 4; k++) {
        ic_self(lists[k]) = ic_p(0x14200 + k * 0x40), ic_self(many[k]) = (U)r.range(-1, 4);
        for (U j = 0; j < 4; j++) *arena<U>(0x14200 + k * 0x40 + j * 4) = aspen_or_none(r, 0x14400 + k * 0x40 + j * 8);
    }
    for (U j = 0; j < 4; j++) *arena<U>(0x14480 + j * 8) = aspen_or_none(r, 0x14604 + j * 0x20);
}
// a tree
static U __thiscall fennel_node(U self, U tree, U above) {
    h6_note<0xbe7950>(self, tree, above);
    U *const p = (U *)re_alloc(0x2c);
    p[0] = tree, p[1] = above;
    for (U k = 2; k < 11; k++) p[k] = dev_next();
    return (U)(uintptr_t)p;
}
static void fennel_tree(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = (U)r.range(0, 3) * 2, arena<U>(0x60)[3] = r.range(0, 3) ? ic_p(0x14300) : 0;
    const U nodes[4] = {IC_SELF, 0x14000, 0x14040, 0x14080};
    const int high = r.range(1, 3);
    for (int n = 0; n <= 3; n++) {
        const U at = nodes[n];
        *arena<U>(at) = ic_p(0x14f00), *arena<U>(at + 4) = n < high ? ic_p(nodes[n + 1]) : 0;
        for (U k = 0; k < 3; k++) *arena<U>(at + 8 + k * 12) = k < 2 || r.range(0, 3) ? r.next() | 1 : 0, *arena<U>(at + 16 + k * 12) = aspen_or_none(r, 0x14400 + (U)n * 0x100 + k * 0x40);
        if (n) *arena<U>(at + 16 + (U)r.range(0, 2) * 12) = ic_p(nodes[n - 1]);
    }
}
// room in a page
static void fennel_page(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] |= 1, arena<U>(0x60)[1] = (U)r.range(1, 8), arena<U>(0x60)[2] = (U)r.range(1, 8), arena<U>(0x60)[3] = (U)r.range(0, 9);
    const bool is_cut = r.range(0, 3) == 0;
    for (U at : {IC_SELF, 0x14000u, 0x14040u}) *arena<U>(at + 0x14) = (U)r.range(1, 12), *arena<U>(at + 0x18) = (U)r.range(1, 12), *arena<U>(at + 0x20) = (U)r.range(0, 9), *arena<U>(at + 0x28) = r.range(0, 5) ? 0 : r.next(), apt_set(at + 0x24, (uint8_t)(at == IC_SELF && is_cut ? 0 : r.range(1, 255)));
    ic_self(4) = ic_p(0x14000), ic_self(8) = ic_p(0x14040);
    if (r.range(0, 2) == 0) ic_self(0x14) = arena<U>(0x60)[1];
    if (r.range(0, 2) == 0) ic_self(0x18) = arena<U>(0x60)[2];
}
// a look set
template <U AT> static U __thiscall fennel_look(U *, const U *look, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(AT, *look), dev_next(); }
static U __thiscall fennel_coloured(U *, const U *look, const U *one, const U *other, const U *colour, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(0x5bab50, *look), dev_note(0x5bab51, *one), dev_note(0x5bab52, *other), dev_note(0x5bab53, *colour), dev_next(); }
static void fennel_looks(Rng &r) {
    strewn_args(r, 4), alkanet_device(r), arena<U>(0x60)[1] = (U)r.range(0, 5), arena<U>(0x60)[3] = ic_p(0x14000);
    for (U k = 0; k < 3; k++) if (r.range(0, 4)) ic_self(0x28 + k * 4) = arena<U>(0x60)[k];
}
// an #if
static void fennel_condition(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)(r.range(0, 2) ? r.range(2, 5) : r.range(-1, 0x11)), arena<U>(0x60)[1] = (U)r.range(-2, 2), ic_self(0x44) = (U)r.range(0, 5), ic_self(0x50) = ic_p(0x14008), *arena<U>(0x14000) = 0;
    for (U k = 0; k < 8; k++) *arena<U>(0x14008 + k * 8) = (U)(r.range(0, 2) ? r.range(5, 0xf) : r.range(0, 0xf)), *arena<U>(0x1400c + k * 8) = (U)r.range(-2, 2);
    if (ic_self(0x44) && r.range(0, 1)) *arena<U>(0x14000 + ic_self(0x44) * 8) = 2;
    if (ic_self(0x44) && r.range(0, 3) == 0) *arena<U>(0x14000 + ic_self(0x44) * 8) = 5;
}
// surfaces
struct FennelSome { typedef U T; static U out(U) { return dev_next() % 4 ? dev_next() | 1 : 0; } };
static U __stdcall fennel_described(U surface, U *to) {
    dev_note(7003050, surface);
    for (U k = 0; k < 8; k++) to[k] = dev_next();
    return to[0] = dev_next() % 0x60 + 0x14, dev_next();
}
static void fennel_surfaces(Rng &r) {
    strewn_args(r, 0), ic_self(0x14) = ic_p(0x14000), *arena<U>(0x1424c) = ic_p(0x14600), ic_self(0x48) = ic_p(0x14700);
    rpq_table(0x14600, swift_table(0), {{0x98, (void *)&basil_com<7003051, U, U, U>}}), rpq_table(0x14700, swift_table(1), {{0x30, (void *)fennel_described}});
}
// a file asked for
static U __thiscall fennel_asked(U self, U all, U to, U size, U from, U timed, const U *when, U after, U told) { return h6_note<0xc51870>(self, all, to, size, from, timed), dev_note(0xc51871, *when), h6_note<0xc51872>(after, told), ic_p(0x14200); }
static U __thiscall fennel_begun(U *self, U *to) {
    h6_note<0xc51e00>((U)(uintptr_t)self, (U)(uintptr_t)to);
    if (dev_next() % 2) ic_self(0x64) = ic_self(0x60);
    ic_self(0x6c) = (ic_self(0x6c) & ~0xffu) | dev_next() % 2, ic_self(0x80) = dev_next() % 9, ic_self(0x84) = ic_self(0x80) + dev_next() % 3, ic_self(0x78) = dev_next() % 3;
    return dev_next();
}
static void fennel_ask(Rng &r) {
    strewn_args(r, 6), arena<U>(0x60)[1] |= 1, arena<U>(0x60)[2] = (U)r.range(0, 0x4000), arena<float>(0x60)[3] = (float)r.range(-9, 900) / 700, apt_byte(r, 0x70, 1), arena<U>(0x60)[5] = r.range(0, 1) ? r.next() : 0, ic_self(0x28) = ic_p(0x14000), ic_self(0xb0) = aspen_id(r);
    rpq_table(0x14000, swift_table(0), {AUV(8, 7003052, AuAny, AuW), AUV(4, 7003053, AuAny, AuW)});
    ic_self(0x10) = r.next() & (r.range(0, 5) ? ~0x2000u : ~0u), ic_self(0x14) = r.range(0, 3) ? 0 : r.next(), ic_self(0xe4) = r.range(0, 2) ? 0 : r.next(), ic_self(0x64) = ic_self(0x60) + 1 + (U)r.range(0, 9);
    rpv_global(0x10f3204) = r.range(0, 3) ? r.next() : 0, rpv_global(0x13e6c90) = r.next();
}
// shaders
static U __thiscall fennel_reads(U file, U *to, U size) {
    dev_note(0xbe5020, file), dev_note(0xbe5020, size);
    if (size == 12) to[0] = dev_next() % 12 ? 0x54443344 : dev_next(), to[1] = dev_next() % 5, to[2] = dev_next() % 5;
    else if (size == 4) to[0] = 5 + dev_next() % 0x20;
    else for (U k = 0; k < size; k++) ((uint8_t *)to)[k] = (uint8_t)dev_next();
    return dev_next() % 16 ? size : dev_next() % 4;
}
template <U AT> static U __thiscall fennel_longer(U *self, U many) { h6_note<AT>((U)(uintptr_t)self, many); if (!self[3]) self[3] = ic_p(0x14100); return dev_next(); }
template <U AT> static U __stdcall fennel_shader(U card, const uint8_t *code, U *made) { return dev_note(AT, card), dev_note(AT, h6_at(code)), dev_note(AT, code[0]), dev_note(AT, *made), *made = dev_next(), dev_next(); }
static void fennel_shaders(Rng &r) {
    strewn_args(r, 1), ic_self(0x14) = (U)r.range(0, 2), ic_self(0x20) = ic_p(0x14000), ic_self(0x30) = aspen_id(r), ic_self(0x34) = aspen_or_none(r, 0x14200);
    rpq_table(0x14200, swift_table(0), {{0x16c, (void *)&fennel_shader<7003054>}, {0x1a8, (void *)&fennel_shader<7003055>}});
}
// an effect
static void fennel_effect(Rng &r) {
    strewn_args(r, 0), ic_self(0x4c) = r.range(0, 9) ? 0 : r.next(), ic_self(0xc) = ic_p(0x14000), *arena<float>(0x14004) = (float)r.range(0, 9) / 400, *arena<U>(0x14014) = (U)r.range(-1, 4), *arena<U>(0x14018) = ic_p(0x14040);
    for (U k = 0; k < 4; k++) *arena<U>(0x14040 + k * 4) = ic_p(0x14080 + k * 0x10), *arena<U>(0x14080 + k * 0x10) = (U)(r.range(0, 7) ? (const U[]){0, 3, 2}[r.range(0, k ? 1 : 2)] : 1), ic_self(0x18 + k * 4) = r.range(0, 4) ? r.next() : ~0u;
    if (*arena<U>(0x14080) == 2) ic_self(0x14) |= 0x10;   // (without it the original stops at an int3)
    if (r.range(0, 2) == 0) ic_self(0x28) = ~0u;
    ic_self(0x100) = r.range(0, 2) ? (U)r.range(0, 3) : ~0u, rpv_global(0x12f018c) = ic_p(0x14200), rpv_global(0x10ffa14) = r.next(), rpv_global(0x13d3184) = (U)r.range(0, 2), rpv_global(0x10edc30) = (U)r.range(0, 2), *arena<U>(0x14378) = ic_p(0x14400), *arena<U>(0x14410) = ic_p(0x14500);
}
// a plan
static void fennel_plan(Rng &r) {
    strewn_args(r, 1), apt_byte(r, 0x60, 1), ic_self(0) = ic_p(0x14000), *arena<U>(0x14068) = ic_p(0x14100), *arena<U>(0x1406c) = (U)r.range(0, 3), ic_self(4) = (U)r.range(0, 2), ic_self(0x14) = (U)r.range(0, 4), ic_self(0x44) = ic_p(0x14300);
    for (U k = 0; k < 6; k++) ic_self(0x18 + k * 4) = (U)r.range(-2, 2);
    ic_self(0x18) = (U)r.range(-1, 5), ic_self(0x1c) = (U)r.range(-1, 5), rpv_global(0x130b5c8) = 0, rpv_global(0x1305dd8) = aspen_or_none(r, 0x14d80), *arena<U>(0x14c54) = ic_p(0x14d00), *arena<U>(0x14c2c) = r.next(), apt_set(0x14d04, (uint8_t)r.range(4, 12)), apt_set(0x14d05, (uint8_t)r.range(4, 12));
    for (U k = 0; k < 3; k++) {
        const U entry = 0x14100 + k * 0x38, its = 0x15000 + k * 0x200;
        *arena<U>(entry + 0x14) = (U)r.range(-1, 4), *arena<U>(entry + 0x18) = (U)r.range(-1, 4), *arena<U>(entry + 0x20) = (U)r.range(0, 3), *arena<U>(entry + 0x24) = (U)r.range(0, 3);
        *arena<U>(0x14304 + k * 0x14) = ic_p(0x1c240 + k * 0x10), *arena<U>(0x1c24c + k * 0x10) = r.range(0, 6) ? ic_p(its) : 0, *arena<U>(its + 0x9c) = ic_p(0x14700 + k * 0x20), *arena<U>(0x14710 + k * 0x20) = (U)r.range(1, 4), *arena<U>(0x14714 + k * 0x20) = (U)r.range(1, 4), apt_byte(r, its + 0x131, 1);
    }
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), tarn_class<0x10e80>(r, 0x15200, swift_table(1), {}, 1, 0), tarn_class<0x10f00>(r, 0x15400, swift_table(2), {}, 1, 0);
    for (U at : {0x10e18u, 0x10e98u, 0x10f18u}) *arena<U>(at) = 7;
}
// a choice
static void fennel_choice(Rng &r) {
    const U on = 0xd4;   // (it is a part of what is shown)
    strewn_args(r, 1), ic_self(0x144) = (U)r.range(0, 5), arena<U>(0x60)[0] = r.range(0, 9) ? ic_p(0x14000 + (U)r.range(0, 31) * 0xa0) : r.range(0, 1) ? 0 : ic_p(0x15800), *arena<U>(0x15918) = ic_p(0x15940);
    if (r.range(0, 1)) ic_self(0x144) = 3;
    for (U k = 0; k < 32; k++) ic_self(on + 0x674 + k * 4) = r.range(0, 30) ? ic_p(0x14000 + k * 0xa0) : 0, *arena<U>(0x14094 + k * 0xa0) = r.next() & (r.range(0, 5) ? ~0x400000u : ~0u);
    for (U k = 0; k < 10; k++) ic_self(on + 0x510 + k * 4) = (U)r.range(0, 2);
}
// a place by a letter
static U __cdecl fennel_warned(U self, const char *form, const char *name, U number) { return dev_note(0xcbc140, self), h9c_note(0xcbc141, form), h9c_note(0xcbc142, name), dev_note(0xcbc143, number), dev_next(); }
static void fennel_place(Rng &r) {
    strewn_args(r, 4), ic_self(0) = r.range(0, 9) ? ic_p(0x14000) : 0, *arena<U>(0x14000) = (U)r.range(0, 5), *arena<U>(0x1400c) = ic_p(0x14100), strcpy(arena<char>(0x14200), r.range(0, 1) ? "it" : ""), arena<U>(0x60)[0] = r.range(0, 3) ? ic_p(0x14200) : 0;
    apt_set(0x64, (uint8_t)r.range('a', 'b')), arena<U>(0x60)[2] = (U)r.range(-3, 6), arena<U>(0x60)[3] = (U)r.range(-1, 4);
    for (U k = 0; k < 6; k++) *arena<U>(0x14100 + k * 0x10) = wordy_text(re_one_of(RE_WORDS), true), apt_set(0x14104 + k * 0x10, (uint8_t)r.range('a', 'b')), *arena<U>(0x14108 + k * 0x10) = (U)r.range(0, 5), *arena<U>(0x1410c + k * 0x10) = (U)r.range(1, 3);
}
// corners in order
static U __thiscall fennel_other_place(U self, U x, U z, U *to) { return h6_note<0x8feda0>(self, x, z), *to = dev_next() % (ic_self(0x18) + 1), dev_next(); }
static U __thiscall fennel_lands(U room, U a, U b, U c) { return h6_note<0x8d63a0>(room, a, b, c), rpv_global(0x1311650) = ic_p(0x14c00), room; }
static void fennel_corner(Rng &r) {
    const int many = r.range(0, 6);
    strewn_args(r, 3), arena<U>(0x60)[0] = (U)r.range(-3, 3), arena<U>(0x60)[1] = (U)r.range(-2, 2), arena<U>(0x60)[2] = r.range(0, 1) ? ic_p(0x14e00) : 0;
    ic_self(0x10) = ic_p(0x14000), ic_self(0x14) = ic_p(0x14040), ic_self(0x18) = (U)many, ic_self(0x1c) = (U)(many + r.range(0, 2)), rpv_global(0x1311650) = aspen_or_none(r, 0x14c00), *arena<U>(0x14c54) = ic_p(0x14d00), *arena<U>(0x14c2c) = r.next();
    int x = r.range(-3, 0), z = r.range(-2, 0);
    for (U k = 0; k < 6; k++) {
        *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x40), *arena<U>(0x14040 + k * 4) = ic_p(0x14100 + (U)r.range(0, 5) * 0x40), *arena<U>(0x14100 + k * 0x40) = (U)x, *arena<U>(0x14104 + k * 0x40) = (U)z;
        if (r.range(0, 1)) x += r.range(1, 2); else z++, x = r.range(-3, 1);
    }
}
// lines of rooms
static void fennel_lines(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(-1, 3), ic_self(0x50) = (U)r.range(0, 3), ic_self(0x28) = ic_p(0x14000), ic_self(0x2c) = (U)r.range(-1, 3);
    for (U k = 0; k < 3; k++) *arena<U>(0x14000 + k * 0x130) = (U)r.range(-1, 4), *arena<U>(0x14010 + k * 0x130) = ic_p(0x14400 + k * 0xc0), *arena<U>(0x14014 + k * 0x130) = (U)r.range(-1, 4);
    for (U k = 0; k < 4 * 6; k++) {
        const U line = k < 12 ? 0x14400 + k * 0x30 : 0x14800 + (k - 12) * 0x30;
        for (U at : {line, line + 0x14}) *arena<U>(at + 4) = (U)r.range(-1, 3), *arena<U>(at + 0xc) = (U)r.range(-1, 3), *arena<U>(at + 0x10) = (U)r.range(0, 5);
    }
}
// looks moved
static void fennel_moved(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x1400c) = ic_p(0x14200), *arena<U>(0x14214) = (U)r.range(-1, 3), *arena<U>(0x14218) = ic_p(0x14240), *arena<U>(0x14324) = (U)r.range(-1, 4), *arena<U>(0x14328) = ic_p(0x14340);
    *arena<U>(0x143b8) = (U)r.range(-1, 4), *arena<U>(0x143bc) = ic_p(0x143d0), *arena<U>(0x143c4) = (U)r.range(-1, 4), *arena<U>(0x143c8) = ic_p(0x143e0);
    for (U k = 0; k < 3; k++) {
        *arena<U>(0x14240 + k * 4) = ic_p(0x14280 + k * 0x20), *arena<U>(0x14280 + k * 0x20) = (U)(r.range(0, 5) ? r.range(0, 1) * 3 : r.range(1, 2)), *arena<U>(0x14288 + k * 0x20) = ic_p(0x14300), *arena<U>(0x14294 + k * 0x20) = ic_p(0x14380);
        *arena<U>(0x14080 + k * 4) = ic_p(0x14600 + k * 0x40), *arena<U>(0x140a0 + k * 4) = ic_p(0x14700 + k * 0x40), *arena<U>(0x140c0 + k * 4) = ic_p(0x14800 + k * 0x40);
        for (U j = 0; j < 8; j++) if (r.range(0, 1)) *arena<U>(0x14700 + k * 0x40 + j * 4) = ~0u;
    }
    for (U at : {0x14340u, 0x143d0u, 0x143e0u}) for (U k = 0; k < 4; k++) *arena<U>(at + k * 4) = ic_p(0x14400 + (U)r.range(0, 7) * 0x20);
    for (U k = 0; k < 8; k++) *arena<U>(0x1440c + k * 0x20) = (U)r.range(0, 3), *arena<U>(0x14410 + k * 0x20) = r.next() & (r.range(0, 1) ? ~0x9004u : r.range(0, 1) ? ~0x9000u : ~0x4u);
}
// sums
static void fennel_sums(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), rpv_global(0x13ce934) = r.next();
    for (U at : {IC_SELF, 0x14000u}) *arena<U>(at + 0x6c) = ic_p(at == IC_SELF ? 0x14100 : 0x14200), *arena<U>(at + 0x70) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) *arena<U>(0x14100 + k * 0x18) = wordy_any(), *arena<U>(0x14200 + k * 0x18) = wordy_any();
}
// squares
static U __thiscall fennel_things(U square, U *to) { return dev_note(0x72f060, square), *to = ic_p(0x16000), dev_next() % 5 - 1; }
static void fennel_squares(Rng &r) {
    strewn_args(r, 4);
    const int x = r.range(0, 30), z = r.range(0, 30);
    apt_set(0x60, (uint8_t)x), apt_set(0x64, (uint8_t)z), apt_set(0x68, (uint8_t)(x + r.range(x ? -1 : 0, 3))), apt_set(0x6c, (uint8_t)(z + r.range(z ? -1 : 0, 3)));
    apt_set(IC_SELF + 0x54, (uint8_t)34), ic_self(0x58) = ic_p(0x14000), ic_self(0x60) = 3, ic_self(0x68) = ic_p(0x17000), ic_self(0x70) = (U)r.range(-1, 2), *arena<U>(0x17014) = ic_p(0x17100), *arena<U>(0x17034) = ic_p(0x17500);
    for (U k = 0; k < 34 * 34; k++) if (r.range(0, 2) == 0) *arena<U>(0x14000 + k * 4) = 0;
}
// followers
static U __thiscall fennel_grown(U *self, U many) { return h6_note<0x417c20>((U)(uintptr_t)self, many), self[1] = many, dev_next(); }
static uint64_t __thiscall fennel_from(U self, U which) { h6_note<0x9f91b0>(self, which); const U low = dev_next() % 2, high = dev_next() % 2; return low | (uint64_t)high << 32; }
static U *__thiscall fennel_placed(U self, U *to, const U *ends, U low, U high, uint8_t turn) {
    h6_note<0x9f8d80>(self, ends[0], ends[1], ends[2], low, high, turn);
    for (U k = 0; k < 3; k++) to[k] = dev_next();
    return to;
}
static U fennel_mark(Rng &r) { return r.range(0, 3) ? 2 : 0x40000000 + (U)r.range(0, 1); }
static void fennel_followers(Rng &r) {
    strewn_args(r, 0), ic_self(0x10) = ic_p(0x14000), ic_self(0x1c) = (U)r.range(-1, 6), ic_self(0x20) = fennel_mark(r), ic_self(0x24) = ic_p(0x14820), ic_self(0x2c) = (U)r.range(-1, 4), ic_self(0x58) = ic_p(0x14400), ic_self(0x5c) = (U)r.range(-1, 3), ic_self(0x68) = fennel_mark(r), ic_self(0x6c) = ic_p(0x14600), ic_self(0x74) = (U)r.range(-1, 3), ic_self(0x78) = ic_p(0x14640), ic_self(0x7c) = (U)(r.range(0, 1) ? 16 : r.range(0, 3)), ic_self(0x80) = (U)r.range(0, 2), ic_self(0x84) = ic_p(0x14700), ic_self(0x8c) = (U)r.range(-1, 2);
    for (U k = 0; k < 6; k++) {
        const U one = 0x14000 + k * 0x90;
        for (U j = 0; j < 4; j++) *arena<U>(one + 0x10 + j * 4) = (U)r.range(0, 1);
        *arena<U>(one + 0x60) = aspen_or_none(r, 0x14900), *arena<U>(one + 0x64) = aspen_or_none(r, 0x14940), *arena<U>(one + 0x6c) = ic_self(0x20) - (U)r.range(-1, 2), apt_byte(r, one + 0x80, 1);
    }
    for (U k = 0; k < 6; k++) *arena<U>(0x14820 + k * 4) = (U)r.range(0, 5), *arena<U>(0x14640 + k * 4) = (U)r.range(0, 5), *arena<U>(0x14600 + k * 4) = (U)r.range(0, 2);
    for (U k = 0; k < 5; k++) {
        const U group = k < 3 ? 0x14400 + k * 0x48 : 0x14740 + (k - 3) * 0x48;
        *arena<U>(group + 8) = (U)r.range(0, 1), *arena<U>(group + 0xc) = (U)r.range(0, 1), apt_byte(r, group + 0x10, 2), *arena<U>(group + 0x1c) = ic_p(0x14a00 + k * 0x20), *arena<U>(group + 0x24) = (U)r.range(-1, 4);
        for (U j = 0; j < 4; j++) *arena<U>(0x14a00 + k * 0x20 + j * 4) = (U)r.range(0, 5);
    }
    *arena<U>(0x14700) = ic_p(0x14740), *arena<U>(0x14704) = ic_p(0x14788), *arena<U>(0x14948) = (U)r.range(0, 1), *arena<U>(0x1494c) = (U)r.range(0, 1);
    rpq_table(0x14900, swift_table(0), {AUV(0, 7003056, AuAny, AuW, AuW, AuW, AuW)});
}
// what is most used
static U __fastcall fennel_told(U which, U with) { return dev_note(7003057, which), dev_note(7003057, with), dev_next(); }
static void fennel_area(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 2), ic_self(0) = ic_p(0x14000), *arena<U>(0x14c54) = ic_p(0x14d00), *arena<U>(0x14c2c) = r.next(), apt_set(0x14d04, (uint8_t)r.range(3, 6)), apt_set(0x14d05, (uint8_t)r.range(3, 6)), *arena<U>(0x14d24) = ic_p(0x15000);
    for (U k = 0; k < 3; k++) {
        const U area = 0x14000 + k * 0x10;
        for (U j = 0; j < 4; j++) apt_set(area + 4 + j, (uint8_t)r.range(0, 8));
        apt_set(area + 2, (uint8_t)r.range(0, 3)), apt_set(area + 3, (uint8_t)r.range(0, 3)), *arena<U>(area + 8) = r.range(0, 3) ? (U)(uintptr_t)&fennel_told : 0;
    }
    for (U k = 0; k < 36; k++) apt_set(0x15010 + k * 0x18, (uint8_t)r.range(0, 4)), apt_set(0x15011 + k * 0x18, (uint8_t)r.range(0, 4));
    rpv_global(0x1311618) = (U)r.range(1, 5), rpv_global(0x1311620) = (U)r.range(1, 5), rpv_global(0x1103be8) = ic_p(0x14200), rpv_global(0x1103bec) = (U)r.range(0, 5), rpv_global(0x1103bf0) = ic_p(0x14240), rpv_global(0x1103bf4) = (U)r.range(0, 5);
}
// names by their hash
static void fennel_names(Rng &r) {
    const U rows = (U)r.range(1, 3), many = (U)r.range(0, 6);
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14100), *arena<U>(0x14100) = wordy_text(re_one_of(RE_WORDS), true), ic_self(4) = rows, ic_self(8) = many, ic_self(0xc) = ic_p(0x14000), ic_self(0x10) = ic_p(0x14040), ic_self(0x14) = ic_p(0x14080);
    U at = 0;
    for (U k = 0; k <= rows; k++) *arena<U>(0x14000 + k * 4) = at, at = k + 1 == rows ? many : (U)r.range((int)at, (int)many);
    for (U k = 0; k < 9; k++) *arena<U>(0x14040 + k * 4) = wordy_text(re_one_of(RE_WORDS), true), *arena<U>(0x14080 + k * 4) = wordy_text(re_one_of(RE_WORDS), true);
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
            {0xcedf80, fennel_copy, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, {{0xcebe40, (void *)fennel_more_copies}, AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)re_alloc}, AU(cec590, AuUpTo<4>, AuW, AuW, AuW, AuW), AU(cedb50, AuAny, AuW, AuW)}, {0x1310e60}, 20000},
            {0xcecee0, fennel_listed, given, {AUC(cec500, AuAt<0x14f00>), AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)fennel_numbers}, AU(ce9710, AuAny, AuW, AuW), AU(e04540, AuAny, AuW, AuW), {0xcebc50, (void *)fennel_pages}}, {}, 40000},
            {0xcec9b0, fennel_paged, nothing, {AU(cec7c0, AuAny, AuW), AU(cc1c60, AuAny, AuW), {0x8534a0, (void *)alkanet_look}, AU(cd6480, AuAny, AuW), AUC(cec500, AuAt<0x14f00>), AUF(bffb60, AuAt<0x15040>, AuW, AuW), AUC(cefbb0, AuAny), AU(cef8d0, AuAt<0x14f40>, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}, AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x10f4688, 0x10f468c, 0x10f4690, 0x10f4694}, 30000},
            {0xced240, fennel_pool, nothing, {AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(ceff10, AuAny, AuW), AU(cec270, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}}, {}, 20000},
            {0xbe7e00, fennel_tree, given_four, {{0xbe7950, (void *)fennel_node}, AU(be7a90, AuAny, AuW)}, {}, 30000},
            {0x80e650, fennel_page, answers_four, {all_there}, {}, 30000},
            {0x853800, fennel_looks, given_four, {{0x431070, (void *)&fennel_look<0x431070>}, {0x8534a0, (void *)&fennel_look<0x8534a0>}, {0x499160, (void *)tarn_begun}, {0x5bab50, (void *)fennel_coloured}, AU(cd6480, AuAny, AuW)}, {0x13d0db8}, 20000},
            {0xcbdd20, fennel_condition, [](void *fn) {   // (what is left above the last is not cleared by the original)
                 const U *a = arena<U>(0x60);
                 ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]);
                 for (U k = ic_self(0x44); k < 8; k++) *arena<U>(0x14008 + k * 8) = *arena<U>(0x1400c + k * 8) = 0;
                 return 0u;
             }, {AU(cbcf50, AuAny, AuW, AuW)}, {}, 40000},
            {0xbfbee0, fennel_surfaces, nothing, {AU(c04060, FennelSome, AuW, AuW, AuW, AuW), AU(c5c670, AuAny, AuW, AuIn<5>)}, {}, 30000},
            {0xc53340, fennel_ask, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, {AUF(c50920, AuAt<0x14100>, AuW, AuX), {0xc51870, (void *)fennel_asked}, AU(c51b10, AuAny, AuW), AU(c50490, AuAny, AuW), {0xc51e00, (void *)fennel_begun}, AU(c51c80, AuAny, AuW)}, {0x10f3204, 0x13e6c90}, 40000},
            {0xcb2c60, fennel_shaders, says_of, {{0xbe5020, (void *)fennel_reads}, AU(cb2660, AuAny, AuW), AU(cb22a0, AuAny, AuW, AuW), {0xcb28e0, (void *)&fennel_longer<0xcb28e0>}, {0xcb2940, (void *)&fennel_longer<0xcb2940>}, {0xbcdfc0, (void *)re_alloc}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {}, 20000},
            {0x8699c0, fennel_effect, nothing, {AU(860790, AuAny, AuW, AuOutW<16>), AU(8a0530, AuAny, AuW, AuW), AU(40be00, AuAny, AuW, AuW), AU(cd88e0, AuAny, AuW, AuW), AU(40cbc0, AuAny, AuW, AuW), AU(40d540, AuAny, AuW, AuIn<16>, AuW, AuW, AuW), AU(40c1b0, AuAny, AuW, AuW, AuIn<16>, AuW, AuW, AuW, AuW), AUC(ce7cc0, AuAny), AU(ce9000, AuAny, AuW, AuW), AU(ce8b00, AuAny, AuW, AuW, AuIn<16>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUC(425920, AuAt<0x14300>), AU(89fef0, AuAny, AuW, AuW, AuW, AuW, AuIn<16>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x12f018c, 0x10ffa14, 0x13d3184, 0x10edc30}, 30000},
            {0xa06b10, fennel_plan, given, {AU(841750, AuAny, AuW), AU(a06380, AuAny, AuW), AU(6bce00, AuAny, AuW, AuW, AuW, AuW, AuW), AUC(6c1da0, AuAt<0x14d90>), AUC(40a090, AuAt<0x14c00>), known, AU(828860, AuAny, AuW, AuW), AU(82bce0, AuAny, AuW), AU(82ed70, AuAny, AuW, AuW, AuW), AU(82edd0, AuAny, AuW, AuW, AuW), AU(82eeb0, AuAny, AuW, AuW), AU(82ef00, AuAny, AuW, AuW), AU(82b5c0, AuAny, AuW), AU(82fc00, AuAny, AuW, AuW)}, {0x130b5c8, 0x1305dd8}, 30000},
            {0x4f3f40, fennel_choice, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)((uint8_t *)AU_SELF + 0xd4, *arena<U>(0x60)), 0u; }, {AU(5d1370, BasilMostly, AuIn<10>), AU(5d1d30, AuMaybe<0x15900>, AuW, AuIn<10>), AU(5d24e0, AuMaybe<0x15900>, AuW, AuW, AuW, AuIn<10>), AU(4f1050, AuAny, AuW)}, {}, 60000},
            {0xcbea90, fennel_place, given_four, wordy_texts({AU(cbe6a0, AuAny, AuW, AuW), {0xcbc140, (void *)fennel_warned}, {0xbd0520, (void *)h9c_no_bytes}}), {}, 30000},
            {0x904e30, fennel_corner, answers_three, {{0x8feda0, (void *)fennel_other_place}, all_there, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x8d63a0, (void *)fennel_lands}, known, AU(8d41b0, AuAny, AuW, AuW, AuW), AU(901c20, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x1311650}, 30000},
            {0x855b90, fennel_lines, given, {AU(8501c0, AuAny, AuW, AuW, AuW), AU(8552b0, AuAny, AuW, AuW, AuW), AU(854330, AuAt<0x14800>, AuW, AuW), AU(850030, AuAny, AuW, AuW)}, {}, 30000},
            {0x88d460, fennel_moved, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U))fn)(a[0], a[1], a[2]), 0u; }, {AU(855a20, AuAny, AuW, AuW, AuW), AU(854a20, AuAny, AuW, AuW, AuW, AuW)}, {}, 30000},
            {0x6bc920, fennel_sums, given, wordy_texts({AU(b329f0, AuAny, AuW, AuW)}), {0x13ce934}, 20000},
            {0x724580, fennel_squares, given_four, {AUC(40a090, AuAt<0x18000>), known, {0x72f060, (void *)fennel_things}, AU(723b70, AuAny, AuW, AuW), AU(71b010, AuAny, AuW, AuW), AUC(47dbd0, AuAny), AU(735a20, AuAny, AuW, AuB, AuB, AuB, AuB)}, {}, 20000},
            {0x9fb600, fennel_followers, nothing, {{0x417c20, (void *)fennel_grown}, {0x9f91b0, (void *)fennel_from}, AU(9fa210, AuAny, AuW, AuW, AuW), AU(9fa0e0, AuAt<0x14940>, AuW, AuW, AuW, AuW), {0x9f8d80, (void *)fennel_placed}}, {}, 40000},
            {0x42d4e0, fennel_area, given, {AUC(40a090, AuAt<0x14c00>), known, {0x417c20, (void *)fennel_grown}}, {0x1311618, 0x1311620, 0x1103be8, 0x1103bec, 0x1103bf0, 0x1103bf4}, 30000},
            {0xcbd5e0, fennel_names, given, wordy_texts({AU(cbbb00, AuAny, AuW, AuW), {0xbd0520, (void *)h9c_no_bytes}}), {}, 30000},
        });
    }
#endif
