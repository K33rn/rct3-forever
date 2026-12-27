// Thirty larger functions: a model's rooms given back, triangles given to the card, groups joined, a film's frame written, buffers, a carcass, thunder, shaders kept, land asked for, takings, paths,
// adverts, windows, keys, particles ordered, persons and prizes made from what is saved, layers, trails, sounds, and what is said on the screen (forever/src/rewrite/repeats_zzzzzu.cpp).
#if EQUIV_PART == 1
static void yucca_ended(U at, U table) { rpq_table(at, table, {AUV(0, 7003142, AuAny, AuW, AuW)}); }
// a model's rooms
static void yucca_model(Rng &r) {
    strewn_args(r, 0), apt_set(IC_SELF + 4, (uint8_t)r.range(0, 3)), apt_set(IC_SELF + 5, (uint8_t)r.range(0, 3)), ic_self(0x38) = ic_p(0x14000), ic_self(0x3c) = ic_p(0x14300), ic_self(0x34) = aspen_or_none(r, 0x14400), ic_self(0x44) = aspen_id(r), ic_self(0x48) = aspen_id(r);
    for (U k = 0; k < 3; k++) apt_set(0x14002 + k * 0x14, (uint16_t)r.range(0, 3)), *arena<U>(0x1400c + k * 0x14) = ic_p(0x14100 + k * 0x80), *arena<U>(0x14300 + k * 4) = aspen_or_none(r, 0x14340 + k * 0x20);
    for (U k = 0; k < 4; k++) *arena<U>(0x14400 + k * 4) = (U)r.range(0, 3), *arena<U>(0x1441c + k * 4) = ic_p(0x14500 + k * 0x20);
    rpq_table(0x15000, swift_table(0), {AUV(4, 7003143, AuAny, AuW, AuW)});
}
// what is drawn by the card
static void yucca_card(Rng &r) {
    rpq_table(0x15000, swift_table(0), {AUV(8, 7003144, AuAt<0x15800>, AuW, AuW, AuW, AuW), AUV(0xc, 7003145, AuAny, AuW), AUV(0, 7003146, AuAny, AuW, AuW)});
    rpq_table(0x15040, swift_table(1), {AUV(8, 7003147, AuMaybe<0x15c00>, AuW, AuW, AuW, AuW), AUV(0xc, 7003148, AuAny, AuW), AUV(0, 7003149, AuAny, AuW, AuW)});
    rpq_table(0x15080, swift_table(2), {AUV(4, 7003150, AuAny, AuW)}), rpq_table(0x150c0, swift_table(3), {AUV(0x44, 7003151, AuAny, AuW, AuW), AUV(0xac, 7003152, AuAny, AuW, AuW, AuW)}), rpv_global(0x13d0db8) = ic_p(0x150c0);
    for (U at : {0x15004u, 0x15044u, 0x15084u}) apt_set(at, (uint16_t)r.range(1, 2));
}
static void yucca_batch(Rng &r) {
    strewn_args(r, 0), yucca_card(r), ic_self(0) = ic_p(0x14000), ic_self(8) = ic_p(0x14400), ic_self(0x10) = (U)r.range(0, 1), ic_self(0x1c) = (U)r.range(r.range(0, 5) ? 1 : -1, 6), ic_self(0x20) = (U)r.range(r.range(0, 5) ? 1 : -1, 12), apt_byte(r, IC_SELF + 0x28, 1);
}
static void yucca_outline(Rng &r) { strewn_args(r, 5), yucca_card(r), rpq_table(IC_SELF, swift_table(3), {}); for (U k = 0; k < 3; k++) arena<U>(0x60)[k] = ic_p(0x14000 + k * 0x20); }
// groups
static void yucca_groups(Rng &r) {
    const U many = (U)r.range(2, 4), one = (U)r.range(0, (int)many - 1);
    strewn_args(r, 5), arena<U>(0x60)[0] = one, arena<U>(0x60)[1] = (one + (U)r.range(1, (int)many - 1)) % many, ic_self(8) = ic_p(0x14000), ic_self(0xc) = ic_p(0x14020), ic_self(0x10) = many;
    U order[4] = {0, 1, 2, 3};
    for (U k = many - 1; k > 0; k--) std::swap(order[k], order[(U)r.range(0, (int)k)]);
    for (U k = 0; k < 4; k++) {
        const U group = 0x14100 + k * 0x80;
        *arena<U>(0x14000 + k * 4) = ic_p(group), *arena<U>(0x14020 + k * 4) = order[k], *arena<U>(group + 0x28) = aspen_id(r), *arena<U>(group + 0x2c) = aspen_id(r), *arena<U>(group + 0x40) = ic_p(0x14600 + k * 0x80), *arena<U>(group + 0x48) = (U)r.range(0, 3);
        apt_byte(r, group + 0x30, 1), apt_byte(r, group + 0x31, 1);
        for (U i = 0; i < 3; i++) *arena<U>(0x14614 + k * 0x80 + i * 0x1c) = (U)r.range(0, 1), *arena<U>(0x14618 + k * 0x80 + i * 0x1c) = (U)r.range(0, 2);
        *arena<U>(0x15400 + k * 4) = ic_p(0x14100 + (U)r.range(0, 3) * 0x80), *arena<U>(0x15440 + k * 4) = ic_p(0x14100 + (U)r.range(0, 3) * 0x80);
    }
    *arena<U>(0x15000) = ic_p(0x15200), *arena<U>(0x15208) = ic_p(0x15300), *arena<U>(0x15218) = ic_p(0x15340);
    *arena<U>(0x1505c) = ic_p(0x15400), *arena<U>(0x15064) = (U)r.range(0, 4), *arena<U>(0x1508c) = ic_p(0x15440), *arena<U>(0x15094) = (U)r.range(0, 4);
}
// a film's frame
static U yucca_fails() { return dev_next() % 8 ? 0 : 0x80004005; }
static U __stdcall yucca_sample(U self, U size, U *to) { dev_note(7003153, self), dev_note(7003153, size); const U failed = yucca_fails(); if (!failed) *to = ic_p(0x15040); return failed; }
static U __stdcall yucca_room(U self, U *to) { return dev_note(7003154, self), *to = dev_next() % 6 ? 0x1000 : dev_next() % 100, yucca_fails(); }
static U __stdcall yucca_opened(U self, U *to) { return dev_note(7003155, self), *to = ic_p(0x16000), yucca_fails(); }
static U __stdcall yucca_used(U self, U size) { return dev_note(7003156, self), dev_note(7003156, size), yucca_fails(); }
static U __stdcall yucca_put(U self, U stream, U low, U high, U one, U sample) { for (U v : {self, stream, low, high, one, sample}) dev_note(7003157, v); return yucca_fails(); }
static void yucca_frame(Rng &r) {
    strewn_args(r, 1);
    const U wide = ic_self(0xc) = (U)r.range(0, 11), high = ic_self(0x10) = (U)r.range(0, 5);
    const bool is_down = r.range(0, 1);
    arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14000) = is_down ? -(wide * 4) : wide * 4, *arena<U>(0x14004) = ic_p(0x14100 + (is_down && high ? (high - 1) * wide * 4 : 0)), ic_self(0x50) = ic_p(0x15000);
    rpq_table(0x15000, swift_table(0), {{0x34, (void *)yucca_sample}, {0x38, (void *)yucca_put}}), rpq_table(0x15040, swift_table(1), {{8, (void *)&basil_com<7003158, U>}, {0x14, (void *)yucca_room}, {0x18, (void *)yucca_opened}, {0x10, (void *)yucca_used}});
}
// buffers
static void yucca_list(Rng &r, U head, U at) {
    U before = head;
    for (U k = 0, many = (U)r.range(0, 2); k <= many; k++) {
        const U node = at + k * 0x20 + 0x10;
        *arena<U>(before) = ic_p(node), *arena<U>(node) = 0, *arena<U>(node + 4) = ic_p(before), *arena<U>(node + 8) = ic_p(at + k * 0x20), yucca_ended(at + k * 0x20, swift_table(0)), before = node;
    }
}
static void yucca_buffers(Rng &r) {
    strewn_args(r, 0);
    for (U k = 0; k < 16; k++) yucca_list(r, IC_SELF + 0x24 + k * 0x18, 0x14000 + k * 0x80);
    yucca_list(r, IC_SELF + 0x1bc, 0x14800), yucca_list(r, IC_SELF + 0x1a4, 0x14880), yucca_list(r, IC_SELF + 0x1d4, 0x14900);
}
// a carcass
static U __thiscall yucca_animal(U self, U maker, U a, U b, U how, U *name) { return h6_note<0xb0fd40>(self, maker, a, b, how), nb_note(0xb0fd40, name), --name[0], self; }
static void yucca_carcass(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = aspen_or_none(r, 0x15000), rpv_global(0x13ce6ec) = ic_p(0x15800), rpv_global(0x13ceee8) = r.next(), rpv_global(0x130ac18) = 0;
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, (U)r.range(0, 1), 1), tarn_class<0x10f00>(r, 0x15800, swift_table(1), {}, (U)r.range(0, 1), 1), apt_byte(r, 0x15004, 0), apt_byte(r, 0x15804, 0);
    if (r.range(0, 2)) apt_set(0x15004, (uint8_t)0), apt_set(0x15804, (uint8_t)0);
}
// thunder
static U __thiscall yucca_sound(U *self, U a, U b, U design, U c) {
    h6_note<0x47cee0>((U)(uintptr_t)self, a, b, design, c), self[3] = ic_p(0x15000), self[4] = dev_next(), self[6] = dev_next() % 4, self[12] = dev_next(), self[0x11] = wordy_any();
    if (dev_next() % 2) ((uint8_t *)self)[0x11] = 0;
    return (U)(uintptr_t)self;
}
static void yucca_thunder(Rng &r) {
    strewn_args(r, 0), rpv_global(0x10f07a9) = (rpv_global(0x10f07a9) & ~0xffu) | (r.range(0, 9) != 0), rpv_global(0x1106c48) = r.range(0, 9) != 0, *arena<U>(0x14070) = (U)(r.range(0, 1) ? r.range(6, 12) : r.range(0, 22)), rpv_global(0x1310ddc) = (U)r.range(0, 700), rpv_global(0x1310e08) = r.next(), rpv_global(0x1310dec) = r.next();
    for (U k = 0; k < 4; k++) rpv_global(0x12f0168 + k * 4) = (U)r.range(0, 1), *(float *)(uintptr_t)(0x10edd40 + k * 4) = (float)r.range(0, 1000) / 700;
}
// shaders kept
static void yucca_shaders(Rng &r) {
    strewn_args(r, 0), ic_self(8) = ic_p(0x15000), rpq_table(0x15000, swift_table(0), {AUV(0xc, 7003159, AuAny, AuW)});
    for (U k = 0; k < 4; k++) ic_self(0xc + k * 0x10) = (U)r.range(0, 4), ic_self(0x18 + k * 0x10) = ic_p(0x14000 + k * 0x40);
    for (U i = 0; i < 4; i++) *arena<U>(0x14000 + i * 4) = ic_p(0x14200 + i * 8), *arena<U>(0x14200 + i * 8) = wordy_text(re_one_of(RE_WORDS), true), *arena<U>(0x14204 + i * 8) = wordy_text(re_one_of(RE_WORDS), true);
}
// land
static U *__thiscall yucca_keys(U *to, U a, U b, U c, U d) { h6_note<0xbd1940>(0u, a, b, c, d); for (U k = 0; k < 5; k++) to[k] = dev_next(); return to; }
static U __thiscall yucca_window(U self, U a, U b, U hears, U place, U one, const U *keys, const U *none) { h6_note<0x683060>(self, a, b, hears, place, one); for (U k = 0; k < 5; k++) dev_note(0x683061, keys[k]), dev_note(0x683062, none[k]); return self; }
static void *__cdecl yucca_alloc(U size) { return size == 0x268 && dev_next() % 5 == 0 ? nullptr : re_alloc(size); }   // (none at times, for the window only)
static void yucca_land(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), rpv_global(0x1311650) = r.range(0, 3) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x54) = ic_p(0x14100), *arena<U>(0x14124) = ic_p(0x14200), *arena<U>(AU_A + 0x2c) = r.next(), ic_self(0x128) = (U)r.range(0, 40);
    apt_set(0x14104, (uint8_t)r.range(4, 9)), apt_set(0x14105, (uint8_t)r.range(4, 9));
}
// takings
static U __thiscall yucca_next(U object) { static const U THINGS[] = {0, 0x15000, 0x15400, 0x15800}; dev_note(0x4bf970, object); const U which = THINGS[dev_next() % 4]; return which ? ic_p(which) : 0; }
static U __thiscall yucca_more(U *list, U many) { return h6_note<0x6e88e0>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static void yucca_takings(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x13d0680) = 0, rpv_global(0x12f4e4c) = ic_p(0x14000), *arena<U>(0x14064) = ic_p(0x14100), *arena<U>(0x14100) = r.range(0, 7) ? ic_p(0x14110) : 0, *arena<U>(0x14108) = r.range(0, 9) ? ic_p(0x15000) : 0;
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, (U)r.range(0, 3) != 0, 0), tarn_class<0x10f00>(r, 0x15400, swift_table(1), {}, (U)r.range(0, 3) != 0, 0), tarn_class<0x11000>(r, 0x15800, swift_table(2), {}, (U)r.range(0, 3) != 0, 0);
    ic_self(0x78) = ic_p(0x18000), ic_self(0x7c) = (U)r.range(0, 4);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = ic_p(0x10e40 + k * 0x100), *arena<U>(0x10eb4 + k * 0x100) = (U)r.range(-3000, 3000);
    for (U k = 0; k < 64; k++) *arena<U>(0x18004 + k * 0x18) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), *arena<U>(0x18014 + k * 0x18) = (U)r.range(-3000, 3000), clover_ring(0x18008 + k * 0x18, 0x18800 + k * 0x10), rpq_table(0x18000 + k * 0x18, swift_table(5), {AUV(0, 7003175, AuAny, AuW)});
}
// a path
static U **__fastcall yucca_folder(U **to, const char *path) { return ra_letters(0xc03a90, path), *to = (U *)(uintptr_t)wordy_text(re_one_of(RE_WORDS), true), to; }
static void yucca_path(Rng &r) {
    static const char *const PATHS[] = {"C:\\a", "\\\\x", "abc", "C:", "C:x", "", "\\", "\\\\", "a:bc", "\\a", "Rock"};
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14010), *arena<U>(0x14010) = wordy_text(PATHS[r.range(0, 10)], true);
}
// a row
static void yucca_row(Rng &r) {
    const U many = (U)r.range(0, 3);
    strewn_args(r, 3), nt_handles(), arena<U>(0x60)[2] = (U)r.range(-1, 4), sumac_nodes(IC_SELF + 0x208, 0x14000, many, 0x14100, 0x20), ic_self(0x218) = many ? ic_p(0x13ff0 + many * 0x10) : ic_p(IC_SELF + 0x208);
}
// adverts
static U __cdecl yucca_begins(const U *settings) { ra_letters(7003160, (const char *)(uintptr_t)settings[0]); for (U k = 1; k < 5; k++) dev_note(7003160, settings[k]); return dev_next() % 3 ? 0 : dev_next(); }
static void yucca_adverts(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14000) = wordy_any(), apt_byte(r, IC_SELF + 0x884, 0), ic_self(0x888) = aspen_id(r), rpv_global(0x10edd38) = (U)r.range(0, 1), rpv_global(0x1106de4) = (U)(uintptr_t)(void *)yucca_begins;
    if (r.range(0, 5)) apt_set(IC_SELF + 0x884, (uint8_t)0);
}
// shown instead
static void yucca_shown(Rng &r) { strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), ic_self(0xcc) = aspen_or_none(r, 0x14100), quick_link(0x48, 0), ic_self(0x4c) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40); }
// the main bar
static void yucca_bar(Rng &r) {
    strewn_args(r, 0);
    for (U k = 0; k < 15; k++) ic_self(0xec + k * 4) = aspen_or_none(r, 0x14000 + k * 0x10), yucca_ended(0x14000 + k * 0x10, swift_table(0));
    ic_self(0xec) = aspen_or_none(r, 0x14800), *arena<U>(0x14844) = (U)r.range(0, 2), *arena<U>(0x14878) = (U)r.range(0, 20), rpv_global(0x10ef3b4) = (U)r.range(5, 15), rpv_global(0x1305e20) = ic_p(0x14900);
}
// numbers by name
static const char *const YUCCA_NAMES[] = {"", "a", "ab", "abc", "b", "Rock"};
static void yucca_named(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = wordy_text(YUCCA_NAMES[r.range(0, 5)]), ic_self(0x100) = (U)r.range(0, 4), ic_self(0x104) = ic_p(0x14000);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 8) = ic_p(0x14100 + k * 0x10), strcpy(arena<char>(0x14100 + k * 0x10), YUCCA_NAMES[r.range(0, 5)]);
}
// a view
static void yucca_view(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = aspen_or_none(r, 0x15000), arena<U>(0x60)[1] = ic_p(0x14000), rpv_global(0x1311224) = ic_p(0x15100), apt_byte(r, 0x15004, 0), apt_byte(r, 0x15104, 0);
    if (r.range(0, 1)) apt_set(0x15004, (uint8_t)0), apt_set(0x15104, (uint8_t)0);
    rpv_global(0x131122c) = (U)(r.range(0, 2) ? 0 : r.range(-1, 2)), rpv_global(0x1311228) = ic_p(0x14600), rpv_global(0x1339fb4) = ic_p(0x14100), *arena<U>(0x14140) = (U)r.range(-1, 3), *arena<U>(0x14138) = ic_p(0x14200);
    for (U k = 0; k < 4; k++) *arena<U>(0x14208 + k * 0x1c) = aspen_or_none(r, 0x14300 + k * 0x40);
}
// what is said on the screen
static U *__fastcall yucca_spelt(U *to, U from) { return dev_note(0xbdb590, from), *to = wordy_any(), to; }
static void yucca_design(Rng &r) {
    strewn_args(r, 0), ic_self(0xd0) = (U)r.range(r.range(0, 5) ? 1 : -1, 2), ic_self(0xe4) = ic_p(0x1c000), ic_self(0xfc) = ic_p(0x1c040), *arena<U>(0x1c00c) = r.range(0, 5) ? ic_p(0x15000) : 0, *arena<U>(0x1c04c) = r.range(0, 5) ? ic_p(0x15400) : 0, rpv_global(0x1310f90) = 0, rpv_global(0x130b5c8) = 1;
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, (U)r.range(0, 3), 3), tarn_class<0x11000>(r, 0x15400, swift_table(1), {}, (U)r.range(0, 3), 3), *arena<U>(0x10f0c) = r.next();
}
static void yucca_challenges(Rng &r) {
    strewn_args(r, 0), rpv_global(0x1305e1c) = (rpv_global(0x1305e1c) & ~0xffu) | (r.range(0, 9) != 0), *arena<float>(IC_SELF + 0xd0) = (float)r.range(-1000, 1000) / 7;
    for (U k = 0; k < 5; k++) ic_self(0x1c + k * 4) = r.range(0, 1) ? r.next() | 1 : 0;
}
static void yucca_sounds(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = (U)r.range(0, 3);
    for (U k = 1; k < 4; k++) arena<U>(0x60)[k] = ic_p(0x14000 + k * 4), *arena<U>(0x14000 + k * 4) = (U)r.range(0, 60);
    *arena<U>(0x14008) = (U)r.range(30, 41);
    for (U k = 0; k < 4; k++) rpv_global(0x12f0168 + k * 4) = (U)r.range(0, 1), sumac_nodes(0x14100 + k * 4, 0x14200 + k * 0x40, (U)r.range(0, 3), 0x14400, 0x80), rpv_global(0x10edd60 + k * 0x18) = *arena<U>(0x14100 + k * 4);
    for (U k = 0; k < 3; k++) apt_byte(r, 0x14410 + k * 0x80, 1), apt_byte(r, 0x14411 + k * 0x80, 1), *arena<float>(0x14414 + k * 0x80) = (float)r.range(0, 1000) / 7, *arena<U>(0x14444 + k * 0x80) = wordy_any();
}
// keys
static U yucca_key(U *to) {
    static const U KEYS[] = {0x200001d, 0x200002a, 0x2000036, 0x2000038, 0x200006d, 0x2000078};
    U &left = *arena<U>(0x1a100);
    if (!left) return dev_next() & ~0xffu;
    left--;
    U &plain = *arena<U>(0x1a104);
    if (!plain && dev_next() % 3 == 0) plain = 1, *to = dev_next() % 2 ? dev_next() & 0xf000000 : (dev_next() % 0x90) | 0x2000000 | (dev_next() & 0x7f0000);
    else *to = KEYS[dev_next() % 6] | (dev_next() & 0x7f0000);
    return (dev_next() & ~0xffu) | 1;
}
static U __thiscall yucca_first_key(U self, U *to) { return dev_note(0xbd2260, self), *arena<U>(0x1a100) = dev_next() % 5, *arena<U>(0x1a104) = 0, yucca_key(to); }
static U __thiscall yucca_next_key(U self, U *to) { return dev_note(0xbd1bd0, self), yucca_key(to); }
static void yucca_deeds(Rng &r) {
    strewn_args(r, 1), ic_self(0x80) = r.range(0, 9) ? ic_self(0x80) | 4 : ic_self(0x80) & ~4u, apt_byte(r, IC_SELF + 0x108, 4), ic_self(0x238) = aspen_id(r), rpv_global(0x1305d54) = ic_p(0x14000), rpv_global(0x1305d58) = (U)r.range(-1, 3);
    for (U k = 0; k < 3; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x80);
}
// particles
static void yucca_orders(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14018) = (U)(r.range(0, 1) ? r.range(1, 300) : r.range(1, 30000)), *arena<U>(0x1401c) = (U)(r.range(0, 1) ? r.range(1, 300) : r.range(1, 30000)); }
// a person
static U __thiscall yucca_worn(U self, const char *name) { return dev_note(0x7bbde0, self), ra_letters(0x7bbde0, name), dev_next() % 3 ? dev_next() | 1 : 0; }
static void yucca_person(Rng &r) {
    strewn_args(r, 2), ic_self(0) = wordy_any(), rpv_global(0x13070cc) = aspen_or_none(r, 0x14000);
    for (U k = 0; k < 5; k++) ic_self(0xc + k * 4) = wordy_any();
}
// a prize
static U *__fastcall yucca_prize_path(U *to, U self, U *name) { return dev_note(0xa52b40, self), nb_note(0xa52b40, name), --name[0], *to = wordy_any(), to; }
static U *__fastcall yucca_found(U *ref, U *const *path) { return nb_note(0x803d30, *path), feels_joined(ref, ic_p(0x1c000 + dev_next() % 3 * 0x40)); }
static U __thiscall yucca_given(U self, U none, U what, U *name) { return h6_note<0xa54c90>(self, none, what), nb_note(0xa54c90, name), --name[0], self; }
static void yucca_prize(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = wordy_any(), rpv_global(0x134294c) = 0, *arena<U>(0x1c00c) = 0, *arena<U>(0x1c04c) = ic_p(0x15000), *arena<U>(0x1c08c) = ic_p(0x15400);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0, 7003161, AuAny, AuW, AuW)}, 1, 0), tarn_class<0x11000>(r, 0x15400, swift_table(1), {AUV(0, 7003162, AuAny, AuW, AuW)}, 0, 1), yucca_ended(0x10e40, swift_table(2)), yucca_ended(0x11040, swift_table(2));
}
// a layer
static void yucca_layer(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(-1, 2), ic_self(0x30) = ic_p(0x15000), rpv_global(0x1305dd8) = aspen_or_none(r, 0x15800), rpv_global(0x10f266c) = ic_p(0x14000), sumac_nodes(0x140f0, 0x14000, (U)r.range(0, 5), 0x14200, 0x200);
    for (U k = 0; k < 5; k++) {
        const U its = 0x14200 + k * 0x200;
        yucca_ended(its, swift_table(0)), *arena<U>(its + 0x13c) = r.range(0, 2) ? arena<U>(0x60)[0] : (U)r.range(-1, 2), *arena<U>(its + 0x124) = (U)r.range(0, 3), *arena<U>(its + 0x138) = (U)r.range(0, 2), *arena<U>(its + 0x134) = (U)r.range(-1, 5);
        *arena<U>(its + 0x128) = (U)r.range(0, 0x100), *arena<U>(its + 0x12c) = (U)r.range(0, 0x100);
    }
}
// trails
static void yucca_trails(Rng &r) {
    strewn_args(r, 0), yucca_card(r), ic_self(0x4c) = ic_p(0x14000), ic_self(0x50) = (U)r.range(-1, 3);
    for (U k = 0; k < 3; k++) {
        *arena<U>(0x14000 + k * 0x58) = (U)r.range(r.range(0, 3) ? 1 : -1, 5), *arena<U>(0x14048 + k * 0x58) = ic_p(0x14200 + k * 0x100), *arena<U>(0x1404c + k * 0x58) = (U)r.range(-1, 3);
        for (U i = 0; i < 3; i++) *arena<float>(0x14240 + k * 0x100 + i * 0x50) = (float)r.range(0, 1000) / 1000;
    }
}
// sounds put again
static void yucca_again(Rng &r) {
    strewn_args(r, 0), ic_self(0x390) = ic_p(0x14000), ic_self(0x394) = (U)r.range(0, 2);
    U left = 6;
    for (U k = 0; k < 2; k++) {
        const U grid = 0x14020 + k * 0x20;
        *arena<U>(0x14000 + k * 4) = ic_p(grid), *arena<U>(grid) = (U)r.range(0, 2), *arena<U>(grid + 4) = (U)r.range(0, 2), *arena<U>(grid + 8) = ic_p(0x14100 + k * 0x100);
        for (U i = 0; i < 16; i++) {
            const U list = 0x14400 + (k * 16 + i) * 0x20, many = left && r.range(0, 2) == 0 ? (U)r.range(0, left < 2 ? (int)left : 2) : 0;
            *arena<U>(0x14100 + k * 0x100 + i / 4 * 0x40 + i % 4 * 4) = many || r.range(0, 2) == 0 ? ic_p(list) : 0, *arena<U>(list + 0x14) = ic_p(0x15000 + i * 0x300), *arena<U>(list + 0x18) = many, left -= many;
        }
    }
    ic_self(0x3ac) = 6 + (U)r.range(0, 2);
}
// an animal sold
static void yucca_animal_sold(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), ic_self(0x6c) = r.next(), *arena<float>(0x14334) = (float)r.range(-900, 900), *arena<float>(0x14338) = (float)r.range(-900, 900), rpv_global(0x1305dd8) = aspen_or_none(r, 0x14100), yucca_ended(0x14000, swift_table(0)); }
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
            {0xbc31d0, yucca_model, nothing, {AU(bc30f0, AuAny, AuW), AU(bce060, AuAny, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(c2fc30, AuAny, AuW, AuW), AUC(bce1d0, AuAt<0x15000>)}, {}, 20000},
            {0x955750, yucca_batch, nothing, {AU(950830, AuAny, AuW), AUF(bec340, AuAt<0x15000>, AuW, AuW, AuW), AUF(bffb60, AuAt<0x15040>, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}, AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8}, 20000},
            {0x812f50, yucca_groups, answers_five, {AUC(436030, AuAt<0x15000>), AU(811be0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(80f610, AuAny, AuW, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 20000},
            {0x812d40, yucca_groups, answers_two, {AUC(436030, AuAt<0x15000>), AU(80fcc0, AuAny, AuW, AuW, AuOutW<1>, AuOutW<1>, AuOutW<1>), AU(811be0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(80f610, AuAny, AuW, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 20000},
            {0x4698e0, yucca_frame, says_of, {}, {}, 20000},
            {0xbeadd0, yucca_buffers, nothing, {AU(bea1c0, AuAny, AuW)}, {}, 5000},
            {0xb10140, yucca_carcass, answers_three, wordy_texts(with(makers, {alloc, {0xb0fd40, (void *)yucca_animal}, {0x8088c0, (void *)rpk_field}, AU(8087e0, AuAny, AuW, AuW), AU(b73cf0, AuAny, AuW, AuW)})), {0x13ce6ec, 0x13ceee8, 0x130ac18}, 5000},
            {0x85c890, yucca_thunder, by_itself, wordy_texts({all_there, AUC(440fd0, AuAt<0x14000>), AUC(ddd307, AuUpTo<2000>), AUC(ddedd7, AuAny), {0x47cee0, (void *)yucca_sound}, AU(ce4770, AuAny, AuW, AuW)}), {0x10f07a9, 0x1106c48, 0x1310ddc, 0x1310e08, 0x1310dec, 0x12f0168, 0x12f016c, 0x12f0170, 0x12f0174, 0x10edd40, 0x10edd44, 0x10edd48, 0x10edd4c}, 10000},
            {0xc484a0, yucca_shaders, nothing, {AU(ca58b0, AuAny, AuX, AuW, AuW, AuW, AuW), AU(ca55f0, AuAny, AuX, AuW), AU(ca6020, AuAny, AuX, AuW), AU(ca5550, AuAny, AuX, AuW), AU(c44660, AuAny, AuW, AuX), AU(c46300, AuAny, AuW, AuX), AU(c466a0, AuAny, AuW, AuX), AU(ca6150, AuAny, AuX)}, {}, 5000},
            {0x8e5bb0, yucca_land, given, {{0xbcdfc0, (void *)yucca_alloc}, known, ground, ground_ready, AU(8d6e90, BasilMostly, AuW, AuW, AuOut<3>, AuW), {0x8bcc90, (void *)mugwort_where}, {0xbd1940, (void *)yucca_keys}, {0x683060, (void *)yucca_window}}, {0x1311650}, 20000},
            {0x6e8e70, yucca_takings, [](void *fn) { return *arena<double>(0x1a200) = (double)((long double(__fastcall *)(void *))fn)(AU_SELF), 0u; }, {let_go, handle, {0x4bf970, (void *)yucca_next}, {0x6e88e0, (void *)yucca_more}}, {0x13d0680, 0x12f4e4c}, 20000},
            {0xc3c260, yucca_path, both_fast, wordy_texts({bytes_room, {0x403e10, (void *)glad_bytes_with}, {0xc03a90, (void *)yucca_folder}}), {}, 10000},
            {0x595dd0, yucca_row, answers_three, {all_there, handle, let_go, unlinked, AU(a32d10, AuFirst, AuW, AuW, AuW, AuW), AU(a33350, AuAny, AuW, AuW, AuW, AuW), AU(5947f0, AuFirst, AuW), {0x591cc0, (void *)&auc_assigned<0x591cc0>}, AU(5956c0, AuAny, AuW)}, {}, 20000},
            {0x45ec70, yucca_adverts, given, wordy_texts({all_there, room}), {0x10edd38, 0x1106de4}, 5000},
            {0x9d5510, yucca_shown, given, {handle, no_handle, let_go, unlinked, AU(9c60a0, AuAny, AuW), AU(9c7310, AuAny, AuW)}, {}, 20000},
            {0x6cc580, yucca_bar, nothing, {AU(6c3970, AuAny, AuW), AU(6c3870, AuAny, AuW, AuW), AU(cd2b50, AuAny, AuW), AU(6b0ea0, AuAny, AuW)}, {0x1305e3c, 0x10ef3b4, 0x1305e20}, 20000},
            {0xbb4460, yucca_named, answers_of, wordy_texts({room}), {}, 10000},
            {0x8aee00, yucca_view, answers_four, with(makers, {AU(cd2b30, AuAny, AuW, AuW), AU(8aed60, AuAny, AuW), AU(8ae3e0, AuAny, AuW, AuW)}), {0x1311224, 0x131122c, 0x1311228, 0x1339fb4}, 20000},
            {0x840f50, yucca_design, nothing, wordy_texts({room, {0xbdb590, (void *)yucca_spelt}, {0x496c60, (void *)birch_line}}), {0x1310f90, 0x130b5c8}, 10000},
            {0xbf8c50, yucca_outline, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {AUF(bec340, AuAt<0x15000>, AuW, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}}, {0x13d0db8}, 20000},
            {0x5fb250, yucca_deeds, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF + 0x100), *arena<U>(0x60)), 0u; }, {{0xbd2260, (void *)yucca_first_key}, {0xbd1bd0, (void *)yucca_next_key}, {0xbd1940, (void *)yucca_keys}, AU(bd19c0, BasilSo, AuW, AuW), AU(6b2fc0, AuAny, AuW, AuIn<5>), AU(6b0740, AuAny, AuW)}, {0x1305d54, 0x1305d58}, 20000},
            {0xceb980, yucca_orders, answers_of, {{0xbcdfd0, (void *)re_alloc}, array}, {0x141aaf0, 0x141aaf4, 0x141aaf8, 0x141aafc, 0x141ab00}, 20000},
            {0x743a70, yucca_person, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, wordy_texts({alloc, room, AUF(76d240, AuMaybe<0x15000>, AuB, AuB, AuW, AuW), {0x7cd6e0, (void *)&rpq_with_text<0x7cd6e0>}, AU(7be2f0, AuFirst, AuW), {0x7bbde0, (void *)yucca_worn}, AU(7ca650, AuAny, AuW, AuW, AuW), AU(758bb0, AuAny, AuW, AuW, AuW)}), {0x13070cc}, 5000},
            {0xa54e10, yucca_prize, answers_of, wordy_texts({alloc, let_go, unlinked, {0xa52b40, (void *)yucca_prize_path}, {0x803d30, (void *)yucca_found}, {0xa54c90, (void *)yucca_given}}), {0x134294c}, 10000},
            {0xaa0040, yucca_layer, given, {AU(ab1020, AuAny, AuW, AuW), AUC(6c1da0, AuAt<0x15900>), AU(6bce00, AuAny, AuW, AuW, AuW, AuW, AuW), AU(6c33c0, AuAny, AuW), AU(a9f090, AuMaybe<0x15400>, AuW, AuW), AU(abc2b0, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x10f266c, 0x1305dd8}, 20000},
            {0x97c2f0, yucca_trails, nothing, {AU(cc1c60, AuAny, AuW), AUC(425920, AuAt<0x15100>), AU(9f8b40, AuAny, AuW, AuW, AuW), {0x5bab50, (void *)fennel_coloured}, AU(cd6480, AuAny, AuW), AU(ceff50, AuAny, AuW, AuW, AuW)}, {0x13d0db8}, 10000},
            {0x8a0710, yucca_again, nothing, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AU(88d160, AuAny, AuW, AuW), AU(89f200, AuAny, AuW), AU(89cc00, AuAny, AuW, AuW)}, {}, 5000},
            {0xb6fa30, yucca_animal_sold, given, wordy_texts({called, ref_gone, asked, AU(b35560, AuAny, AuW), AU(b44ef0, AuAny, AuW), AUC(6c1da0, AuAt<0x14200>), AU(6bce00, AuAny, AuW, AuW, AuW, AuW, AuW), AU(b448b0, AuAt<0x14300>, AuW), AUF(6c34e0, AuAny, AuW, AuIn<3>), AU(b6c610, AuAny, AuW, AuW), AU(6a65b0, AuAny, AuW)}), {0x1305dd8}, 5000},
            {0x6c85f0, yucca_challenges, nothing, wordy_texts({room, {0x496c60, (void *)birch_line}, {0x6c4d80, (void *)&wordy_in<0x6c4d80>}, AU(6c3940, AuFloat, AuW)}), {0x1305e1c}, 5000},
            {0x47c550, yucca_sounds, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]), 0u; }, wordy_texts({room, {0x496c60, (void *)birch_line}}), {0x10edd60, 0x10edd78, 0x10edd90, 0x10edda8, 0x12f0168, 0x12f016c, 0x12f0170, 0x12f0174}, 5000},
        });
    }
#endif
