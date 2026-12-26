// Twenty-six more functions: views ended, texts put together, what was kept read back, track read from its bytes, guests who ride together, textures given to the card (forever/src/rewrite/repeats_zzzzx.cpp).
#if EQUIV_PART == 1
static U aspen_many;
static U aspen_thing(Rng &r) { const U at = 0x14000 + aspen_many++ * 0x40; rpq_table(at, swift_table(2), {AUV(0, 7002736, AuAny, AuW, AuW), AUV(4, 7002737, AuAny, AuW, AuW)}); return r.range(0, 3) ? ic_p(at) : 0; }
static void aspen_things(Rng &r, std::vector<U> where) { aspen_many = 0; for (U at : where) ic_self(at) = aspen_thing(r); }
static U aspen_or_none(Rng &r, U at) { return r.range(0, 3) ? ic_p(at) : 0; }
static U aspen_id(Rng &r) { return r.range(0, 3) ? r.next() | 1 : 0; }
static U aspen_wide(bool may_be_none = false) { return may_be_none && dev_next() % 4 == 0 ? 0 : ((U *)(uintptr_t)wordy_any())[3]; }
static void aspen_holds(U at, U text) { ic_self(at) = ic_p(text), *arena<U>(text) = 1 + dev_next() % 2; }
static void aspen_class(U object, U table, std::vector<std::pair<U, void *>> more) { more.push_back({4, (void *)&broom_class<0x10e00>}), rpq_table(object, table, more); }
static void aspen_handles(Rng &r, U object) { nt_handles(); for (U k = 0; k < 3; k++) *arena<U>(0x1c000 + k * 0x40 + 0xc) = r.range(0, 5) ? ic_p(object) : 0; }
// a kind of file
static int __cdecl aspen_lower(int letter) { return letter >= 'A' && letter <= 'Z' ? letter + 32 : letter; }
static U aspen_two(U at, U **pair) { return dev_note(at, pair[0][0]), nb_note(at, pair[0]), nb_note(at, pair[1]), dev_next(); }
static U __thiscall aspen_kind_there(U self, U **pair) { return dev_note(0xbe82b0, self), aspen_two(0xbe82b0, pair) % 2; }
static U __thiscall aspen_pair_gone(U **pair) { return aspen_two(0x4a35b0, pair); }
static U __thiscall aspen_kind_put(U self, U **key, U node) { return h6_note<0xbe8230>(self, (U)(uintptr_t)key, node), key ? aspen_two(0xbe8230, key) : 0; }
static void aspen_kind(Rng &r) {
    static const char *const NAMES[] = {"One:anr", "Two:TRR", "x:sta", "Three:Sat", ":vtr", "Four:rst", "Five:chg", "Six:vwg", "Seven:vwx", "Eight.trr", "ab", "Nine:", "", "Ten:str"};
    rowan_args(r, 1), ic_self(0x18) = wordy_any(), arena<U>(0x60)[0] = (U)(uintptr_t)NAMES[r.range(0, 13)];
}
// what is written of one
template <U AT, class... A> static U __thiscall aspen_words(U self, U *to, A... a) { return h6_note<AT>(self, a...), *to = wordy_any(), (U)(uintptr_t)to; }
static void aspen_about(Rng &r) {
    rowan_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), ic_self(0x11c) = ic_p(0x1c000), *arena<U>(0x1c00c) = aspen_or_none(r, AU_B), ic_self(0x114) = (U)r.range(0, 5), *arena<U>(AU_C) = wordy_any();
    rpv_global(0x12f4c64) = 0, rpv_global(0x13cdf10) = 1, rpv_global(0x13ce968) = 2;
    const int which = r.range(0, 5);
    broom_kind(0x10e00, which == 0, which == 1, which >= 2 && which < 5), aspen_class(AU_B, swift_table(0), {{0x50, (void *)&aspen_words<7002738>}}), rpq_table(AU_B + 0xb8, swift_table(1), {{0, (void *)&aspen_words<7002739>}}), *arena<U>(AU_B + 0x234) = (U)r.range(-1, 1);
}
// a ride on tracks
static void aspen_nodes(Rng &r, U first, U nodes, U items, U k, bool are_things) {   // a list, each of it with something or nothing
    const U many = (U)r.range(0, 3);
    broom_list(first, nodes, many);
    for (U i = 0; i <= many; i++) {
        if (!are_things) quick_link(items + i * 0x20 - IC_SELF, k + i);
        *arena<U>(nodes + i * 0x10 + 8) = are_things ? aspen_thing(r) : aspen_or_none(r, items + i * 0x20);
    }
}
static void aspen_number(Rng &r, U at) { ic_self(at) = r.range(0, 1) ? (U)r.range(0, 1000) : ~0u; }
static void aspen_ride(Rng &r) {
    brief_fresh(r), aspen_nodes(r, IC_SELF + 0x208, 0x10800, AU_C, 0, false), aspen_nodes(r, IC_SELF + 0x220, 0x10880, AU_C + 0x80, 4, false), aspen_number(r, 0x240), aspen_number(r, 0x23c), ic_self(0x24c) = aspen_id(r), ic_self(0x1b8) = aspen_id(r), rpv_global(0x12f4e4c) = r.next();
    aspen_holds(0x1c4, AU_D), aspen_holds(0x1c0, AU_D + 0x10), quick_link(0x1ac - 8, 8);
}
// films
static U __thiscall aspen_film(U *self, const char *name, U how) {
    h6_note<0x46b750>((U)(uintptr_t)self, how), ra_letters(0x46b750, name);
    for (U k = 1; k < 13; k++) self[k] = dev_next();
    return self[0] = ic_p(swift_table(4)), self[4] = dev_next() % 5, self[5] = dev_next() % 5, self[6] = dev_next() % 3 ? self[6] & ~4u : self[6], (U)(uintptr_t)self;
}
static void aspen_films(Rng &r) {
    brief_fresh(r), aspen_things(r, {0x1b8}), rpv_global(0x13d0db8) = ic_p(AU_D), *arena<U>(AU_D + 0x31c) = r.range(0, 1) ? r.next() : r.next() & 0xffff00ff, rpq_table(0x10f80, swift_table(4), {AUV(0, 7002740, AuAny, AuW, AuW)}), ic_self(0x1bc) = ic_p(AU_A), ic_self(0x1c4) = (U)r.range(-1, 4), ic_self(0x1c8) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) {
        U *const film = arena<U>(AU_B + k * 0x20);
        *arena<U>(AU_A + k * 4) = ic_p(AU_B + k * 0x20), film[0] = r.range(0, 1) ? 640 : (U)r.range(300, 1000), film[1] = r.range(0, 1) ? 480 : (U)r.range(200, 700), film[2] = (U)r.range(10, 35), film[3] = (U)r.range(0, 4), film[4] = ic_p(AU_C + k * 0x20);
        for (U i = 0; i < 4; i++) *arena<U>(AU_C + k * 0x20 + i * 4) = wordy_any();
    }
}
// what is there of a file
static U __thiscall aspen_ready(U file) { return dev_note(0xc55050, file), *arena<U>(AU_A + 0x10) = dev_next(), dev_next(); }
static U __thiscall aspen_filled(U file, U at, U *to, U bytes, U a, U b, U c) { h6_note<0xc53340>(file, at, bytes, a, b, c); for (U k = 0; k < bytes / 4; k++) to[k] = dev_next(); return dev_next(); }
static void aspen_bits(Rng &r) { rowan_args(r, 3), arena<U>(0x60)[1] = (U)r.range(0, 3000), arena<U>(0x60)[2] = (U)r.range(1, 40), rpv_global(0x13e33ac) = r.next(); }
// typing
static U __stdcall aspen_layout(U thread) { return dev_note(7002741, thread), dev_next(); }
static U __stdcall aspen_version(U *to) { return dev_note(7002742, to[0]), to[1] = dev_next() % 8, to[4] = dev_next() % 4, dev_next() % 3; }
static U __stdcall aspen_library_gone(U library) { return dev_note(7002743, library), dev_next(); }
static U __stdcall aspen_library(const char *path) { return ra_letters(7002744, path), dev_next() % 4 ? dev_next() | 1 : 0; }
static U __stdcall aspen_place_of(U library, const char *name) { return dev_note(7002745, library), ra_letters(7002745, name), dev_next(); }
static U aspen_path(U at, char *to) { static const char *const PATHS[] = {"C:\\Sys", "", "D:\\A\\B.ime"}; const char *const from = re_one_of(PATHS); return strcpy(to, from), dev_note(at, 1), dev_next() % 4; }
static U __stdcall aspen_folder(char *to, U most) { return dev_note(7002746, most), aspen_path(7002746, to); }
static U __stdcall aspen_editor(U keys, char *to, U most) { return dev_note(0xbb258a, keys), dev_note(0xbb258a, most), aspen_path(0xbb258a, to); }
template <U AT> static U __thiscall aspen_letters(U self, const char *letters) { return dev_note(AT, self), ra_letters(AT, letters), dev_next(); }
static U __thiscall aspen_hidden(U card, U what, U window, U none) { return h6_note<7002747>(card, what, window, none), *arena<U>(AU_B + 0x1c) = dev_next(), dev_next(); }
static void aspen_typing(Rng &r) {
    rowan_args(r, 1), arena<U>(0x60)[0] = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu, rpv_global(0xf2633c) = (U)(uintptr_t)&aspen_layout, rpv_global(0xf26148) = (U)(uintptr_t)&aspen_version, rpv_global(0xf260cc) = (U)(uintptr_t)&aspen_library_gone, rpv_global(0xf260d0) = (U)(uintptr_t)&aspen_library, rpv_global(0xf260d4) = (U)(uintptr_t)&aspen_place_of, rpv_global(0xf26158) = (U)(uintptr_t)&aspen_folder;
    rpv_global(0x12f8420) = aspen_or_none(r, AU_A), rpq_table(AU_A, swift_table(0), {AUV(0xe4, 7002748, AuAny, AuW)}), rpv_global(0x13037e0) = aspen_or_none(r, AU_B), rpv_global(0x13d0db8) = ic_p(AU_C), rpq_table(AU_C, swift_table(1), {{0x78, (void *)aspen_hidden}}), rpv_global(0x10edbb0) = (U)r.range(0, 1) * r.next(), rpv_global(0x10f2f6c) = r.next(), ic_self(0x2c) = aspen_id(r), ic_self(0x30) = r.range(0, 2) ? 0 : r.next();
    for (U at : {0x1305bd4u, 0x1305bd8u, 0x1305bdcu, 0x1305be0u}) rpv_global(at) = r.next();
}
// a gate
static U __thiscall aspen_square_of(U *to, const U *from) { for (U k = 0; k < 6; k++) dev_note(0x8439b0, to[k] = from[k]); return (U)(uintptr_t)to; }
static void aspen_gate(Rng &r) { brief_fresh(r), rpv_global(0x12f4e4c) = r.next(), ic_self(0x1d8) = (U)r.range(-1, 4), ic_self(0x1e4) = (U)r.range(0, 4), aspen_number(r, 0x20c), aspen_number(r, 0x210), aspen_number(r, 0x214), rpq_table(IC_SELF + 0x40, swift_table(0), {AUV(0x1c, 7002749, AuAny, AuW, AuOutW<3>)}); }
// paths
static U __thiscall aspen_path_kind(U piece) { return dev_note(7002750, piece), *arena<U>(AU_D); }
static void aspen_paths(Rng &r) {
    U *const a = arena<U>(0x60);
    rowan_args(r, 2), nt_handles(), a[0] = ic_p(AU_A), a[1] = ic_p(AU_D + 0x10), rpv_global(0x12f4e4c) = r.next(), rpv_global(0x13063f0) = 0, *arena<U>(AU_D) = (U)r.range(0, 6), *arena<U>(AU_A + 0x78) = ic_p(0x1c000), *arena<U>(0x1c00c) = ic_p(AU_B);
    rpq_table(AU_A, swift_table(0), {{0x30, (void *)aspen_path_kind}}), broom_kind(0x10e00, 1, 0, 0), aspen_class(AU_B, swift_table(1), {}), *arena<U>(AU_B + 0xcc) = *arena<U>(AU_D) && r.range(0, 3) == 0 ? 0 : ic_p(AU_C), *arena<U>(AU_C) = r.next(), apt_set(AU_A + 0x8d, (uint8_t)r.range(0, 3));
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + 0x64 + k * 4) = r.range(0, 1) ? ic_p(0x10800 + k * 0x80) : 0;
    for (U k = 0; k < 4; k++) for (U i = 0; i < 4; i++) *arena<U>(0x10800 + k * 0x80 + 0x64 + i * 4) = r.range(0, 2) ? (U)r.range(1, 2) : 0;
}
// steps
static U __thiscall aspen_answer(U self, U size, U even) { return h6_note<0xbdd860>(self, size, even), ic_p(0x14000); }
static U __thiscall aspen_numbers(U *self, U given, U own, U from, U values, U answer) { return h6_note<0xbdeb50>(0, given, own, from, values, answer), self[2] = ic_p(0x14100), self[3] = ic_p(0x14300), dev_next(); }
static U __thiscall aspen_a_number(U self, U which) { return dev_note(0xbdd0d0, which), ic_p(0x14800 + which * 0x40); }
static void aspen_steps(Rng &r) {
    rowan_args(r, 2), arena<U>(0x60)[0] = ic_p(AU_D), ic_self(0xc) = ic_p(AU_A), ic_self(0x10) = ic_p(AU_B), ic_self(0x14) = ic_p(AU_C);
    for (U k = 0; k < 0x200; k++) *arena<U>(0x14000 + k * 4) = r.next();
    for (U k = 0; k < 16; k++) for (U i = 0; i < 16; i++) *arena<U>(0x14800 + k * 0x40 + i * 4) = r.next();
    *arena<U>(0x14800 + 8 * 0x40) = *arena<U>(0x14800 + 9 * 0x40) = r.next(), *arena<U>(0x14800 + 10 * 0x40) = 0, *arena<U>(0x14800 + 11 * 0x40) = ic_p(AU_T), *arena<U>(AU_T) = ic_p(AU_T + 0x40), *arena<U>(AU_T + 4) = (U)r.range(1, 8);
    for (U k = 0; k < 8; k++) *arena<U>(AU_T + 0x40 + k * 4) = r.next();
    uint16_t *to = arena<uint16_t>(AU_C), *jump = nullptr;
    const auto where = [&r] { return (uint16_t)(r.range(0, 60) * 4 | r.range(0, 1) * 0x4000); };
    for (int many = r.range(0, 8); many--;) {
        const uint16_t what = (uint16_t)r.range(1, 12);
        uint16_t *const from = to;
        *to++ = what;
        if (what == 1) *to++ = (uint16_t)r.range(0, 40), *to++ = where(), *to++ = (uint16_t)r.range(0, 9);
        else if (what < 9) *to++ = where(), *to++ = (uint16_t)r.range(0, 9);
        else if (what == 9) *to++ = (uint16_t)r.range(7, 10), *to++ = 3;
        else if (what == 10) *to++ = where(), *to++ = (uint16_t)r.range(7, 9), *to++ = (uint16_t)r.range(7, 9);
        else *to++ = where(), *to++ = (uint16_t)r.range(10, 11), *to++ = (uint16_t)r.range(0, 9);
        if (jump) *jump = (uint16_t)(3 + (to - from));   // (over this one)
        jump = what == 9 ? to - 1 : nullptr;
    }
    if (jump) *jump = 3;
    *to++ = r.range(0, 5) ? 14 : 0, *to++ = (uint16_t)r.next(), *to++ = (uint16_t)r.range(0, 9);
}
// shaders read back
static U __thiscall aspen_reader(U self, const char *name, U how) { return ra_letters(0xbe5b20, name), dev_note(0xbe5b20, how), dev_next(); }
static U __thiscall aspen_read(U self, U *to, U bytes) {
    dev_note(0xbe5020, bytes);
    for (U k = 0; k < bytes / 4; k++) to[k] = bytes == 4 && dev_next() % 20 ? 0x44534353 : dev_next();
    if (bytes == 0x28) {
        const U right[] = {0x435453, 0x10000, ic_self(0xc4), ic_self(0xc8)};
        for (U k = 0; k < 4; k++) if (dev_next() % 30) to[k] = right[k];
        for (U k = 4; k < 10; k++) to[k] = dev_next() % 4;
    }
    return dev_next() % 30 ? bytes : dev_next() % bytes;
}
template <U AT> static U __thiscall aspen_shape(U *self) { return dev_note(AT, (U)(uintptr_t)self), self[0] = ic_p(swift_table(0)), (U)(uintptr_t)self; }
static U aspen_mostly() { return (dev_next() & ~0xffu) | (dev_next() % 20 != 0); }
template <U AT> static U __thiscall aspen_shape_read(U self, U file) { return h6_note<AT>(self, 0), aspen_mostly(); }
static U __thiscall aspen_key_read(U *to, U file) { dev_note(0xc440c0, 1); for (U k = 0; k < 5; k++) dev_note(0xc440c0, to[k]), to[k] = dev_next(); return aspen_mostly(); }
template <U AT, U MANY> static U __thiscall aspen_mapped(U self, const U *key, const U *value) { dev_note(AT, self); for (U k = 0; k < MANY; k++) dev_note(AT, key[k]); return dev_note(AT, value[0]), dev_next(); }
static U __thiscall aspen_rest_read(U self, U file) { return dev_note(7002751, self), aspen_mostly(); }
static void aspen_cache(Rng &r) {
    brief_fresh(r), apt_set(IC_SELF + 4, (uint8_t)(r.range(0, 9) != 0)), ic_self(8) = ic_p(AU_D), rpq_table(AU_D, swift_table(1), {{4, (void *)aspen_rest_read}}), rpq_table(AU_D + 0x10, swift_table(0), {AUV(0, 7002752, AuAny, AuW, AuW)}), rpv_global(0xfb7160) = *arena<U>(swift_table(0));
    for (U k = 0; k < 3; k++) ic_self(0x4c + k * 0x10) = (U)r.range(0, 2), ic_self(0x58 + k * 0x10) = ic_p(AU_A + k * 0x40);
}
// windows
static void aspen_sandbox(Rng &r) {
    brief_fresh(r), aspen_things(r, {0x340, 0x32c, 0x314, 0x250, 0x2b4, 0x244, 0x230, 0x254, 0x2ac, 0x2b8, 0x2b0, 0x310, 0x318, 0x31c, 0x320, 0x328, 0x324, 0x330, 0x334, 0x338, 0x33c, 0x344, 0x350, 0x348, 0x354, 0x358, 0x34c, 0x35c, 0x100, 0x104, 0x108, 0x10c, 0x110, 0x18c});
    ic_self(0x240) = (U)r.range(-1, 3), apt_byte(r, IC_SELF + 0x39c, 1), rpv_global(0x1342900) = r.next();
    U k = 0;
    for (U at : {0x23cu, 0x248u, 0x234u, 0x228u}) {
        ic_self(at) = ic_p(AU_A + k * 0x10);
        for (U i = 0; i < 3; i++) *arena<U>(AU_A + k * 0x10 + i * 4) = aspen_thing(r);
        k++;
    }
    if ((int)ic_self(0x240) <= 0) for (U at : {0x23cu, 0x248u, 0x234u, 0x228u}) if (r.range(0, 1)) ic_self(at) = 0;
}
static void aspen_attraction(Rng &r) {
    brief_fresh(r), aspen_many = 0, aspen_nodes(r, IC_SELF + 0xcc, 0x10800, 0, 0, true), rpv_global(0x12f4e4c) = r.next(), aspen_holds(0x6c, AU_D), aspen_holds(0x68, AU_D + 0x10);
    for (U at : {0xacu, 0xb0u, 0x134u, 0x12cu, 0x9cu}) ic_self(at) = aspen_id(r);
}
static void aspen_scenery(Rng &r) {
    brief_fresh(r), aspen_things(r, {0x100, 0x104, 0x158, 0x160, 0x164, 0x168, 0x16c, 0x154, 0x14c, 0x150, 0x15c, 0x18c, 0x170, 0x174, 0x178, 0x17c, 0x180}), aspen_holds(0x19c, AU_D), quick_link(0x12c, 0), ic_self(0x128) = (U)r.range(-1, 4), ic_self(0x124) = ic_p(AU_A), ic_self(0x118) = aspen_or_none(r, AU_B + 4), ic_self(0xfc) = aspen_id(r), ic_self(0x110) = aspen_id(r), ic_self(0x108) = aspen_id(r);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = aspen_thing(r);
    if ((int)ic_self(0x128) <= 0 && r.range(0, 1)) ic_self(0x124) = 0;
}
static void aspen_songs(Rng &r) {
    brief_fresh(r), aspen_things(r, {0x98, 0x9c, 0xa0, 0xa4, 0xa8, 0x94}), rpv_global(0x13429b4) = aspen_thing(r), ic_self(0xac) = (U)r.range(-1, 5), ic_self(0x50) = (U)r.range(-1, 4), ic_self(0x4c) = ic_p(AU_A), ic_self(0x50c4) = (U)r.range(-1, 4), ic_self(0x50c0) = ic_p(AU_B), ic_self(0x50b0) = r.next();
    for (U at : {0x50d4u, 0x50ccu, 0x50b4u, 0x84u, 0x78u, 0x6cu, 0x60u, 0x54u, 0x40u}) ic_self(at) = aspen_id(r);
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 4) = aspen_id(r);
    if ((int)ic_self(0x50) <= 0 && r.range(0, 1)) ic_self(0x4c) = 0;
}
// a form filled in
static int __cdecl aspen_printed(char *to, const char *form, U a, U b) {
    static const char *const WRITTEN[] = {"1.50", "", "7", "-123.4567", "0"};
    ra_letters(0xddcdb5, form), dev_note(0xddcdb5, a), dev_note(0xddcdb5, b);
    const char *const words = re_one_of(WRITTEN);
    return strcpy(to, words), (int)strlen(words);
}
static void aspen_form(Rng &r) {
    static const struct { const char *form; int how; } PARTS[] = {{"a", 0}, {"word ", 0}, {"%d", 1}, {"%i", 1}, {"%5d", 1}, {"%-6d", 1}, {"%+d", 1}, {"%+u", 1}, {"%u", 1}, {"%lu", 1}, {"%12u", 1}, {"%x", 1}, {"%X", 1}, {"%o", 1}, {"%c", 4}, {"%C", 4}, {"%3c", 4}, {"%s", 2}, {"%9s", 2}, {"%-9s", 2}, {"%S", 3}, {"%7S", 3}, {"%f", 5}, {"%e", 5}, {"%5g", 5}, {"%.", 5}, {"%%", 0}, {"%z", 0}, {"%-4%", 0}, {"%6", 0}, {"!", 0}};
    static const char *const NARROW[] = {"", "Bytes", "x", "A longer one"};
    U *const a = arena<U>(0x60), *values = arena<U>(AU_B);
    rowan_args(r, 4), a[0] = ic_p(0x14000), a[1] = (U)(r.range(0, 5) ? r.range(20, 100) : r.range(1, 20)), a[2] = ic_p(0x14400), a[3] = ic_p(AU_A), *arena<U>(AU_A) = ic_p(AU_B);
    uint16_t *to = arena<uint16_t>(0x14400);
    for (int many = r.range(0, 5); many--;) {
        const auto &part = PARTS[many ? r.range(0, 28) : r.range(0, 30)];   // (one that is cut short comes last)
        for (const char *from = part.form; *from; from++) *to++ = (uint8_t)*from;
        switch (part.how) {
        case 1: *values++ = r.range(0, 1) ? (U)r.range(-500, 500) : r.next() >> 4; break;   // (the game itself never ends a larger one by 16)
        case 2: *values++ = aspen_wide(); break;
        case 3: *values++ = (U)(uintptr_t)NARROW[r.range(0, 3)]; break;
        case 4: *values++ = (r.next() & 0xffff0000) | (U)r.range(65, 90); break;
        case 5: *values++ = r.next(), *values++ = r.next() & 0xbfffffff;
        }
    }
    *to = 0;
    for (U k = 0; k < 0x80; k++) *arena<U>(0x14000 + k * 4) = r.next();
}
// guests who ride
static U __thiscall aspen_chosen(U self, U wishes, U *to) { return h6_note<0x76e140>(self, wishes), *to = ic_p(AU_B), (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __thiscall aspen_member(U group, U i) { return dev_note(0x773710, group), dev_note(0x773710, i), *(U *)(uintptr_t)(group + 0x80 + i * 4); }
static void aspen_guest(Rng &r) {
    rowan_args(r, 1), aspen_handles(r, AU_B), quick_link(0x1bc, 0), ic_self(0x1c0) = ic_p(0x1c040), rpv_global(0x1306194) = aspen_or_none(r, AU_D), rpv_global(0x1306920) = 0, *arena<U>(AU_D + 0x5c) = r.range(0, 3) ? r.next() | 1 : r.next() & ~1u, *arena<uint8_t>(IC_SELF + 0x4b4) = (uint8_t)(r.range(0, 2) == 0);
    ic_self(0x4f0) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 4) ? 0 : ic_p(AU_C), broom_kind(0x10e00, (U)r.range(0, 3) != 0, 0, 0), aspen_class(AU_C, swift_table(0), {}), *arena<U>(AU_C + 0xe4) = r.range(0, 2) ? r.next() | 1 : 0;
    ic_self(0x190) = r.range(0, 9) ? 0xe : r.next(), ic_self(0x194) = (U)r.range(0, 5), *arena<U>(0x10800 + 0x48) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) *arena<U>(0x10880 + k * 4) = r.range(0, 4) ? r.range(0, 3) ? brief_thing(k) : ic_p(IC_SELF) : 0, *arena<U>(BRIEF_THINGS + k * 0x200 + 0x190) = r.range(0, 9) ? 0xe : r.next(), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x194) = r.range(0, 5) ? 4 : (U)r.range(0, 5);
}
// a shelf
static U __thiscall aspen_unused(U self) { return dev_note(0xca6bc0, self), (dev_next() & 0xffff0000) | *arena<U>(AU_A); }
static void aspen_shelf(Rng &r) {
    rowan_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 40), ic_self(0) = ic_p(AU_T), ic_self(4) = ic_p(0x14000);
    const U many = (U)r.range(1, 6);
    U from = 8, last = 0;
    *arena<U>(AU_A) = r.range(0, 7) ? many + 2 : 0, *arena<U>(AU_T) = 1, *arena<U>(0x14000) = 0;
    for (U k = 1; k <= many + 1; k++) {
        const bool is_free = k <= many && r.range(0, 2);
        *arena<U>(AU_T + k * 8) = from | (is_free ? 0 : 1), *arena<uint16_t>(AU_T + k * 8 + 4) = (uint16_t)(k - 1), *arena<uint16_t>(AU_T + k * 8 + 6) = (uint16_t)(k <= many ? k + 1 : 0);
        if (is_free) *arena<uint16_t>(0x14000 + (*arena<U>(AU_T + last * 8) & ~1u) + 2) = (uint16_t)k, *arena<uint16_t>(0x14000 + from) = (uint16_t)last, last = k;
        from += (U)r.range(1, 12) * 4;
    }
    *arena<uint16_t>(0x14000 + (*arena<U>(AU_T + last * 8) & ~1u) + 2) = 0, *arena<uint16_t>(0x14000) = (uint16_t)last;
}
// a shore
static U __thiscall aspen_square(U land, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(land, x, z), *column = (uint8_t)(dev_next() % 5), *row = (uint8_t)(dev_next() % 5), dev_next(); }
static U __thiscall aspen_pool_at(U self, U x, U z) { return h6_note<0x4948d0>(self, x, z), dev_next() % 4 ? 1 : dev_next() % 3; }
static float __thiscall aspen_depth(U self, U x, U z) { return h6_note<0x492ed0>(self, x, z), dev_next() % 3 ? -rpx_float() * rpx_float() : rpx_float(); }
static void aspen_shore(Rng &r) {
    rowan_args(r, 2), arena<U>(0x60)[0] = ic_p(AU_A), rpv_global(0x12f468c) = aspen_or_none(r, AU_D), *arena<U>(AU_C + 0x64) = (U)r.range(3, 5), *arena<U>(AU_C + 0x68) = (U)r.range(3, 5), *arena<U>(AU_C + 0x6c) = ic_p(AU_T), *arena<U>(AU_D + 8) = 5, *arena<U>(AU_D + 0x10) = ic_p(0x14000), *arena<U>(AU_D + 0x30) = ic_p(0x14100);
    for (U k = 0; k < 25; k++) *arena<U>(AU_T + k * 0x18) = r.range(0, 5) ? 1 : (U)r.range(-1, 2), *arena<uint16_t>(0x14000 + k * 2) = (uint16_t)(r.range(0, 1) ? r.next() & 0x3f : (r.next() & 0x3f) | 0x600 | r.range(0, 1) * 0x100 | r.range(0, 3) * 0x40), *arena<U>(0x14100 + k * 4) = r.range(0, 2) ? r.range(0, 1) * 0xbf800000u : r.next() & 0xbfffffff;
}
// a line split
static int __cdecl aspen_is_space(int letter) { return letter == ' ' || letter == '\t' ? 8 : 0; }
static void __cdecl aspen_said(const char *words) { ra_letters(0xde073a, words); }
static void __cdecl aspen_kept(U to, const char *from, U most) { dev_note(0xddef30, to), ra_letters(0xddef30, from), dev_note(0xddef30, most); }
static void __fastcall aspen_words_given(U result, U options, const U *from, const char *const *words, U many, U with) { h6_note<0xc1b6d0>(result, options, *from, many, with); for (U k = 0; k < many; k++) ra_letters(0xc1b6d0, words[k]); }
static void aspen_line(Rng &r) {
    static const char *const LINES[] = {"", "one", " -a  b\tc ", "-x \"two words\" y", "\"\\a\\b\\f\\n\\r\\t\\v\\\\\\'\\\"\\?\\q\" z", "\"not closed", "\"ends \\", "a\"b c\"", "\"\" x", "   "};
    rowan_args(r, 4), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[2] = (U)(uintptr_t)LINES[r.range(0, 9)], rpv_global(0x13d28c0) = r.next(), rpv_global(0x10f2e60) = r.next(), rpv_global(0x13d2944) = r.next();
}
// a group of coasters
static U __thiscall aspen_next_piece(U one) { return dev_note(0x5d49d0, one), *(U *)(uintptr_t)(one + 0x40); }
static U __thiscall aspen_told(U self, const U *ref) { return dev_note(0x937420, self), dev_note(0x937420, ref[1]), dev_note(0x937420, (U)(ref[4] == (U)(uintptr_t)ref)), dev_next(); }
static void aspen_group(Rng &r) {
    brief_fresh(r), aspen_handles(r, AU_B), quick_link(0x6c, 0), quick_link(0x88, 1), quick_link(0x50, 2), broom_list(IC_SELF + 0xb8, 0x10800, (U)r.range(0, 3)), rpv_global(0x12f5638) = 0, broom_kind(0x10e00, (U)r.range(0, 3) != 0, 0, 0), aspen_class(AU_B, swift_table(3), {AUV(0, 7002753, AuAny, AuW, AuW)});
    ic_self(0x70) = ic_p(0x1c000), apt_byte(r, IC_SELF + 0x84, 1), ic_self(0x80) = aspen_or_none(r, AU_B), *arena<U>(AU_B + 0x40) = aspen_or_none(r, AU_C), *arena<U>(AU_C) = *arena<U>(AU_C + 0x80) = *arena<U>(AU_B), *arena<U>(AU_C + 0x40) = aspen_or_none(r, AU_C + 0x80), *arena<U>(AU_C + 0xc0) = 0;
    aspen_many = 0, ic_self(0xd4) = (U)r.range(-1, 4), ic_self(0xd0) = ic_p(AU_A), whin_object(r, 0x133a1d8, AU_D), apt_byte(r, AU_D + 0x2c, 1), apt_byte(r, IC_SELF + 0x2c, 1);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = aspen_thing(r);
    if ((int)ic_self(0xd4) <= 0 && r.range(0, 1)) ic_self(0xd0) = 0;
}
// rows
static void aspen_rows(Rng &r) {
    brief_fresh(r), nt_handles(), ic_self(0x108) = (U)r.range(0, 2), ic_self(0x104) = ic_p(AU_T);
    for (U k = 0; k < 0x48; k++) *arena<U>(AU_T + k * 4) = r.next();
    const U row = AU_T + ic_self(0x108) * 0x58;
    quick_link(row - IC_SELF, 0), quick_link(row + 0x1c - IC_SELF, 1), *arena<U>(row + 0x18) = ic_p(AU_D), *arena<U>(AU_D) = (U)r.range(1, 2);
}
// keys
static U __thiscall aspen_no_keys(U self, U a, U b, U c, U d) { return h6_note<0xbd1940>(0, a, b, c, d), dev_next(); }
static void aspen_keys(Rng &r) {
    static const U KEYS[] = {0x200001d, 0x209001d, 0x200002a, 0x2000036, 0x2010038, 0x200006b, 0x2000076, 0x200001e, 0x207001e, 0x200001f, 0x2000039, 0x300001d, 0x100001e, 0x4000020};
    rowan_args(r, 1), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), ic_self(0x134) = ic_p(AU_A), apt_byte(r, AU_A + 0x3c, 1), ic_self(0x130) = (U)r.range(-1, 4), *arena<U>(AU_A + 0x34) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) ic_self(0x120 + k * 4) = KEYS[r.range(0, 13)], *arena<U>(AU_A + 0x24 + k * 4) = KEYS[r.range(0, 13)];
    U k = 0;
    for (U key : {0x1eu, 0x1fu, 0x20u, 0x39u}) rpv_global(0x10eef0c + key * 4) = ic_p(AU_B + k * 0x10), *arena<U>(AU_B + k * 0x10 + 8) = aspen_wide(true), k++;
    rpv_global(0x12fef78) = aspen_wide(true), rpv_global(0x12fe300) = aspen_wide(), rpv_global(0x12faeec) = aspen_wide(), rpv_global(0x13043cc) = aspen_wide();
}
// things drawn
static U __thiscall aspen_more_drawn(U *self, U many) { return h6_note<0x87bee0>((U)(uintptr_t)self, many), self[3] = 8, dev_next(); }
static U __thiscall aspen_look(U self, U **name) { return dev_note(0xbdf160, self), re_note_bytes(0xbdf160, *name), dev_next(); }
static void aspen_drawn(Rng &r) {
    U *const a = arena<U>(0x60);
    rowan_args(r, 5), a[0] = ic_p(AU_D), a[1] = ic_p(AU_A), a[2] = ic_p(AU_D + 0x80), a[3] &= 0xbfffffff, ic_self(0xc) = ic_p(0x14000), ic_self(0x10) = ic_p(AU_B), ic_self(0x18) = (U)(r.range(0, 1) ? 4 : 0), ic_self(0x14) = ic_self(0x18) && r.range(0, 3) ? (U)r.range(0, 3) : ic_self(0x18);
    for (U k = 0; k < 16; k++) *arena<U>(AU_B + k * 4) = (U)r.range(0, 5);
    for (U k = 0; k < 3; k++) *arena<U>(AU_D + 0x80 + k * 4) &= 0xbfffffff;
    *arena<U>(AU_A) = (U)r.range(0, 5), *arena<U>(AU_A + 8) = aspen_or_none(r, AU_C), *arena<U>(AU_A + 0x14) = aspen_or_none(r, AU_C), *arena<U>(AU_A + 0x18) = aspen_id(r);
    *arena<U>(AU_C + 0x24) = (U)r.range(-1, 4), *arena<U>(AU_C + 0x38) = (U)r.range(-1, 4), *arena<U>(AU_C + 0x44) = (U)r.range(-1, 4), *arena<U>(AU_C + 0x28) = *arena<U>(AU_C + 0x48) = ic_p(0x10800), *arena<U>(AU_C + 0x3c) = ic_p(0x10810), rpv_global(0x1310e60) = r.next(), rpv_global(0x10ec9e4) = r.next(), rpv_global(0x13d0e04) = r.next();
    for (U k = 0; k < 8; k++) *arena<U>(0x10800 + k * 4) = ic_p(0x10900 + k * 0x20), *arena<U>(0x10904 + k * 0x20) = aspen_id(r), *arena<U>(0x10908 + k * 0x20) = aspen_id(r), *arena<U>(0x10910 + k * 0x20) = r.range(0, 1) ? r.next() & ~0x9000u : r.next();
}
// textures
template <U AT, class... A> static U __stdcall aspen_card(U card, A... a) { return h6_note<AT>(card, a...), dev_next(); }
static void aspen_textures(Rng &r) {
    rowan_args(r, 1), arena<U>(0x60)[0] = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu, ic_self(0x24c) = ic_p(AU_A), rpq_table(AU_A, 0x13c00, {{0x104, (void *)&aspen_card<7002754, U, U>}, {0x10c, (void *)&aspen_card<7002755, U, U, U>}, {0x114, (void *)&aspen_card<7002756, U, U, U>}});
    for (U k = 0; k < 0x50; k++) ic_self(0x2140 + k * 4) = r.next();
    ic_self(0x2140) = ic_p(AU_D), ic_self(0x2144) = r.range(0, 3) ? ic_p(AU_B) : 0, *arena<uint8_t>(IC_SELF + 0x4e8) = (uint8_t)(r.range(0, 3) != 0), ic_self(0x226c) = (U)r.range(0, 10), *arena<uint16_t>(AU_B + 0xca) = (uint16_t)r.range(0, 6);
    for (U k = 0; k < 11; k++) {
        ic_self(0x21ac + k * 12) = (U)r.range(0, 2);
        for (U i = 0; i < 8; i++) apt_set(IC_SELF + 0x21b0 + k * 12 + i, (uint8_t)r.range(0, 2));
    }
    for (U k = 0; k < 6; k++) {
        apt_set(AU_B + 0xc4 + k, (uint8_t)r.range(0, 3));
        for (U i = 0; i < 8; i++) apt_set(AU_B + 0xd0 + k * 0x14 + i, (uint8_t)r.range(0, 2));
        *arena<U>(AU_B + 0xd8 + k * 0x14) = r.range(0, 1) ? ic_p(AU_C + k * 0x40) : 0, *arena<U>(AU_B + 0xdc + k * 0x14) = r.range(0, 1) ? ic_p(AU_T + k * 0x40) : 0;
        *arena<U>(AU_C + k * 0x40 + 0x28) = aspen_or_none(r, 0x13e00), *arena<U>(AU_T + k * 0x40 + 0x24) = aspen_or_none(r, 0x13e00), *arena<U>(AU_C + k * 0x40 + 0x30) = *arena<U>(AU_T + k * 0x40 + 0x28) = ic_p(0x10800);
    }
    for (U k = 0; k < 16; k++) *arena<U>(0x13e00 + k * 4) = (U)r.range(0, 2);
}
// a queue
static U __thiscall aspen_queue_many(U self) { return dev_note(0x5636a0, self), *arena<U>(AU_A + 0x100); }
static U __thiscall aspen_queue_at(U self, U i) { return dev_note(0x56a0c0, self), dev_note(0x56a0c0, i), *arena<U>(AU_A + 0x104 + i * 4); }
static U __thiscall aspen_who(U place) { return dev_note(0x4d1840, place), *(U *)(uintptr_t)(place + 0x20); }
static U __thiscall aspen_ride_of(U one) { return dev_note(0x4d18c0, one), dev_next() % 3 ? ic_p(IC_SELF) : dev_next(); }
static U __thiscall aspen_waits(U one) { return dev_note(0x7cae40, one), dev_next() % 5 ? ic_p(0x14000 + dev_next() % 3 * 0x100) : 0; }
static void aspen_queue(Rng &r) {
    rowan_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = r.range(0, 3) ? r.next() & ~0xffu : r.next() | 1, ic_self(0x3d4) = 8, *arena<U>(AU_A + 0x100) = (U)r.range(0, 3), rpv_global(0x130654c) = 0, broom_kind(0x10e00, (U)r.range(0, 3) != 0, 0, 0), aspen_class(AU_B, swift_table(0), {}), rpq_table(IC_SELF, swift_table(1), {AUV(0x38, 7002757, AuAny, AuW)});
    for (U k = 0; k < 3; k++) {
        const U at = 0x14000 + k * 0x100;
        *arena<U>(AU_A + 0x104 + k * 4) = aspen_or_none(r, at), rpq_table(at, swift_table(2), {AUV(0x44, 7002758, AuAny, AuW)}), rpq_table(at + 0xe0, swift_table(3), {AUV(0x10, 7002759, AuUpTo<2>, AuW)}), *arena<U>(at + 0x20) = aspen_or_none(r, AU_B), *arena<U>(at + 0xbc) = (U)r.range(0, 7);
        const U one = BRIEF_THINGS + k * 0x200;
        *arena<U>(0x10880 + k * 4) = ic_p(one), *arena<U>(one + 0x190) = (U)r.range(6, 8), *arena<U>(one + 0x1c0) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), *arena<U>(0x1c00c + k * 0x40) = r.range(0, 1) ? ic_p(IC_SELF) : 0;
    }
    *arena<U>(0x10800 + 0x48) = (U)r.range(0, 3);
}
// a piece of track
static int __cdecl aspen_piece_said(char *to, const char *form, U which, const char *a, const char *b, const char *c, const char *d, const char *e, const char *f, const char *g, const char *h, const char *i, const char *j) {
    ra_letters(0xddcdb5, form), dev_note(0xddcdb5, which);
    if (form[0] == 'A') for (const char *one : {a, b, c, d, e, f, g, h, i, j}) ra_letters(0xddcdb5, one ? one : "none");
    return strcpy(to, "said"), 4;
}
static void *__cdecl aspen_dirty(U size) { void *const to = re_alloc(size); memset(to, 0xcd, size); return to; }
static void aspen_piece(Rng &r) {
    brief_fresh(r), ic_self(8) = ic_p(AU_A), rpv_global(0x13428d4) = aspen_id(r), ic_self(0x44) = (U)r.range(-1, 2) * (U)r.range(0, 30), apt_set(AU_A, (uint8_t)r.range(0, 255)), ic_self(0x40) = r.next() & 0xbfffffff;
    if (r.range(0, 9) == 0) apt_set(AU_A, (uint8_t)0xff);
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
            {0x4a5dc0, aspen_kind, given, wordy_texts({all_there, {0xdde005, (void *)aspen_lower}, {0xbcf770, (void *)alder_cut}, {0xbe82b0, (void *)aspen_kind_there}, {0xbe8230, (void *)aspen_kind_put}, {0x4a35b0, (void *)aspen_pair_gone}}), {}, 5000},
            {0x4d5d40, aspen_about, answers_of, wordy_texts({all_there, AU(4c0850, AuAt<AU_C>, AuW), {0xa8b8b0, (void *)&aspen_words<0xa8b8b0>}, AU(a89bf0, AuAt<AU_C>, AuW), {0xb37860, (void *)&aspen_words<0xb37860>}, {0xb37f70, (void *)&aspen_words<0xb37f70, U, U, U>}, {0x4040f0, (void *)moss_style}, ref_gone}), {0x12f4c64, 0x13cdf10, 0x13ce968}, 5000},
            {0x594f70, aspen_ride, nothing, {let_go, gone, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(4ad740, AuAny, AuW), AU(5937e0, AuAny, AuW), AU(593900, AuAny, AuW), AUC(47dbd0, AuAny), AU(734360, AuAny, AuW, AuW), AU(4cde30, AuAny, AuW, AuW), AU(4c48d0, AuAny, AuW)}, {0x12f4e4c}, 5000},
            {0x437de0, aspen_films, nothing, wordy_texts({all_there, room, {0x46b750, (void *)aspen_film}}), {0x13d0db8}, 10000},
            {0xc18a70, aspen_bits, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {{0xbcdfd0, (void *)aspen_dirty}, AU(c51580, AuAny, AuW, AuW, AuW, AuW), AU(c17070, AuAt<AU_A>, AuW, AuW, AuW), AU(c51600, AuAny, AuW), {0xc55050, (void *)aspen_ready}, AU(c501d0, AuAny, AuW, AuW), AUC(c53980, AuAny), AU(c502a0, AuAny, AuW, AuW), AU(c50aa0, AuAny, AuW), {0xc53340, (void *)aspen_filled}}, {0x13e33ac}, 5000},
            {0x69cac0, aspen_typing, given, {AU(69ba20, AuUpTo<2>, AuW, AuW, AuW), {0x40a6e0, (void *)&aspen_letters<0x40a6e0>}, {0x403c20, (void *)&aspen_letters<0x403c20>}, AUC(452d60, AuUpTo<4>), AUF(4797b0, AuAny, AuW, AuB), AU(69b690, AuAny, AuW), {0xbb258a, (void *)aspen_editor}, AUC(dde54d, AuAny, AuW, AuW), AUC(452e40, AuAny)}, {0xf2633c, 0xf26148, 0xf260cc, 0xf260d0, 0xf260d4, 0xf26158, 0x12f8420, 0x13037e0, 0x13d0db8, 0x10edbb0, 0x10f2f6c, 0x1305bd4, 0x1305bd8, 0x1305bdc, 0x1305be0}, 5000},
            {0xbad9e0, aspen_gate, nothing, {AUC(491140, AuAny), AU(b9a810, AuAny, AuW, AuW, AuW, AuW), AU(b98870, AuAny, AuW, AuW, AuW, AuW, AuW), AU(4cde30, AuAny, AuW, AuW), AU(bad550, AuMaybe<0x10200>, AuW), AU(bad5c0, AuMaybe<0x10400>, AuW), AU(4d0cb0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUC(47dbd0, AuAny), AU(734360, AuAny, AuW, AuW), {0x843900, (void *)rpg_place}, {0x8439b0, (void *)aspen_square_of}, AU(735d20, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(7359a0, AuAny, AuW, AuW, AuW, AuW)}, {0x12f4e4c}, 10000},
            {0x71b500, aspen_paths, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]); }, {AU(4cc880, AuUpTo<2>, AuW, AuW, AuW, AuW, AuW, AuW), AU(730770, AuUpTo<3>, AuW, AuW, AuW), AU(730720, AuAny, AuW, AuW, AuW)}, {0x12f4e4c, 0x13063f0}, 20000},
            {0xbded20, aspen_steps, answers_two, {{0xbdd860, (void *)aspen_answer}, {0xbdeb50, (void *)aspen_numbers}, {0xbdd0d0, (void *)aspen_a_number}, AU(bdc4f0, AuAny, AuW, AuW)}, {}, 20000},
            {0xc4e200, aspen_cache, says, {alloc, AUC(bce010, AuAny, AuW), AU(c48240, AuAny, AuW), {0xbe5b20, (void *)aspen_reader}, AU(be40d0, AuYes, AuW), {0xbe5020, (void *)aspen_read}, AU(c47c00, AuAny, AuW, AuW), AU(c48d50, AuAny, AuW, AuW), {0xc46de0, (void *)&aspen_shape<0xc46de0>}, {0xc46ec0, (void *)&aspen_shape_read<0xc46ec0>}, AU(c47c90, AuAny, AuW, AuW), AU(c48db0, AuAny, AuW, AuW), {0xc46f10, (void *)&aspen_shape<0xc46f10>}, {0xc470a0, (void *)&aspen_shape_read<0xc470a0>}, AU(c489c0, AuAny, AuW, AuW), {0xc440c0, (void *)aspen_key_read}, {0xc47380, (void *)&aspen_mapped<0xc47380, 5>}, AU(c48ac0, AuAny, AuW, AuW), {0xc47660, (void *)&aspen_mapped<0xc47660, 12>}, AU(be4f30, AuAny, AuW)}, {0xfb7160}, 20000},
            {0xa495e0, aspen_sandbox, nothing, {AUC(bce010, AuAny, AuW), AU(a46fa0, AuAny, AuW), AUC(bdadc0, AuAny), AU(bd9ad0, AuFirst, AuW), AU(bdbe60, AuAny, AuW, AuW), AU(bd9d20, AuAny, AuW, AuW), AU(bd99e0, AuAny, AuW), AUC(bd9fa0, AuAny), AU(a494f0, AuAny, AuW), AU(6a69d0, AuAny, AuW), AU(440ed0, AuAny, AuW), AU(a47070, AuAny, AuW)}, {0x1342900}, 5000},
            {0x4c23e0, aspen_attraction, nothing, {gone, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(443fe0, AuAny, AuW), AU(4cce20, AuAny, AuW, AuW), AU(4c2370, AuAny, AuW), AU(58ee00, AuAny, AuW), AU(58ea10, AuAny, AuW), AU(800940, AuAny, AuW)}, {0x12f4e4c}, 5000},
            {0xbce410, aspen_form, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); }, {{0xddcdb5, (void *)aspen_printed}}, {}, 20000},
            {0x75b690, aspen_guest, given, {handle, let_go, AUC(708520, AuAt<AU_D>), AU(758b10, AuMaybe<0x10800>, AuW), {0x773710, (void *)aspen_member}, AU(772ef0, AuAny, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(758e60, AuAny, AuW, AuW), AU(780b90, AuAny, AuW, AuW), AUC(757f50, AuAny), {0x76e140, (void *)aspen_chosen}, AU(758dc0, AuAny, AuW), AU(6f0c40, AuMaybe<0x10900>, AuW), AU(7089e0, AuAny, AuW), AU(726930, AuAny, AuW, AuW), AU(7c9e60, AuUpTo<2>, AuW, AuW), AU(7597d0, AuUpTo<2>, AuW, AuW), AU(7c3100, AuAny, AuW), AU(7c4970, AuUpTo<4>, AuW, AuW), AU(40a140, AuUpTo<3>, AuW), AU(708a30, AuUpTo<4>, AuW, AuW, AuW), AU(786a40, AuUpTo<4>, AuW)}, {0x1306194, 0x1306920}, 20000},
            {0xca6cc0, aspen_shelf, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xffff; }, {{0xca6bc0, (void *)aspen_unused}}, {}, 20000},
            {0x421160, aspen_scenery, nothing, {let_go, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(420da0, AuAny, AuW), AU(672160, AuAny, AuW, AuW), AU(cd2b50, AuAny, AuW), AU(6835a0, AuAny, AuW), AU(4676d0, AuAny, AuW)}, {}, 5000},
            {0xa7a3a0, aspen_songs, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(a7a100, AuAny, AuW), AU(a79ee0, AuAny, AuW), AUC(a7a9a0, AuAny), AU(440ed0, AuAny, AuW), AU(cd2b50, AuAny, AuW)}, {0x13429b4}, 1000},
            {0xb56ec0, aspen_shore, answers_two, {known, AUC(40a090, AuAt<AU_B>), {0x8bcc90, (void *)aspen_square}, AUC(491140, AuAt<AU_C>), AUC(494470, AuAt<AU_D>), AU(494920, AuYes, AuW, AuW, AuW), {0x4948d0, (void *)aspen_pool_at}, {0x492ed0, (void *)aspen_depth}, AU(492730, AuYes, AuW, AuW, AuW)}, {0x12f468c}, 20000},
            {0xc1bbb0, aspen_line, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); }, {{0xdde895, (void *)aspen_is_space}, {0xde073a, (void *)aspen_said}, {0xddef30, (void *)aspen_kept}, {0xc1b6d0, (void *)aspen_words_given}}, {0x13d28c0, 0x10f2e60, 0x13d2944}, 1000},
            {0x59a7d0, aspen_group, nothing, {all_there, known, handle, let_go, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0x5d49d0, (void *)aspen_next_piece}, {0x92f800, (void *)&rpv_new<0x92f800, 0x133a1d8, 0x1b8, U, U, U>}, {0x937420, (void *)aspen_told}, AU(800940, AuAny, AuW)}, {0x12f5638, 0x133a1d8}, 10000},
            {0x9911e0, aspen_rows, nothing, wordy_texts({all_there, no_handle, let_go, unlinked, AU(98fe90, AuAny, AuW, AuW)}), {}, 3000},
            {0x5fcce0, aspen_keys, answers_of, wordy_texts({all_there, room, {0xbd1940, (void *)aspen_no_keys}}), {0x10eef84, 0x10eef88, 0x10eef8c, 0x10eeff0, 0x12fef78, 0x12fe300, 0x12faeec, 0x13043cc}, 10000},
            {0x87ca90, aspen_drawn, answers_five, wordy_texts({alloc, {0x87bee0, (void *)aspen_more_drawn}, AU(87bcb0, AuAt<0x14800>, AuW, AuW), AU(cc1f30, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd8a60, AuFirst, AuW, AuW, AuW, AuW, AuW), {0xbdf160, (void *)aspen_look}, AU(87b910, AuAny, AuW, AuW, AuW)}), {0x1310e60, 0x10ec9e4, 0x13d0e04}, 10000},
            {0xc92db0, aspen_textures, given, {AU(c5c7f0, AuMaybe<0x13e00>, AuW, AuW), AU(c5c990, AuMaybe<0x13e00>, AuW, AuW), AU(bdcbd0, AuUpTo<5>, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0x5a2880, aspen_queue, given_two, {{0xbcdfd0, (void *)aspen_dirty}, AUC(bce010, AuAny, AuW), AU(564550, AuAny, AuW), AU(532e30, AuAny, AuW, AuW), AU(559bf0, AuYes, AuW), {0x5636a0, (void *)aspen_queue_many}, {0x56a0c0, (void *)aspen_queue_at}, {0x4d1840, (void *)aspen_who}, AU(7ded70, AuUpTo<2>, AuW, AuW, AuW), AU(758b10, AuMaybe<0x10800>, AuW), {0x773710, (void *)aspen_member}, {0x7cae40, (void *)aspen_waits}, {0x4d18c0, (void *)aspen_ride_of}, AU(5644e0, AuAny, AuW)}, {0x130654c}, 20000},
            {0xa3fc20, aspen_piece, nothing, {{0xddcdb5, (void *)aspen_piece_said}, {0xa3e960, (void *)&aspen_letters<0xa3e960>}, {0xa3e860, (void *)&aspen_letters<0xa3e860>}}, {0x13428d4}, 20000},
        });
    }
#endif
