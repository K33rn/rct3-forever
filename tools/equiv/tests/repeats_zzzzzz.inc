// Thirty-one functions: a colour, emitters, guests timed, bodies, kinds, a flash, marks, words, layers, ratings, looks, designs, room for cars, vouchers, tips, stations four ways, tubes, events,
// strengths, pictures, riders, land, a dance, partners, words that fit, lists in order, streams, animals sent (forever/src/rewrite/repeats_zzzzzz.cpp).
#if EQUIV_PART == 1
static float tarragon_float(Rng &r, float most) { return (float)r.range(0, 1000) / 1000 * most; }
static void tarragon_ref(Rng &r, U at, U k, U object) { *arena<U>(at + 4) = ic_p(0x1c000 + k * 0x40), *arena<U>(at + 0x14) = object ? ic_p(object) : 0, apt_byte(r, at + 0x18, 1), *arena<U>(0x1c00c + k * 0x40) = object ? ic_p(object) : 0; }   // (looked at before, or not yet)
template <U AT> static U __thiscall tarragon_look(U *, const U *look, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(AT, *look), dev_next(); }
static int __cdecl tarragon_print(char *to, const char *how, ...) {
    va_list all;
    va_start(all, how);
    borage_note(0xddcdb5, how);
    const int n = vsnprintf(to, 0x80, how, all);
    va_end(all);
    return n;
}
static U __thiscall tarragon_colour(U writer, const U *where, U **words, const U *colour, U font, U a, U b, U c, U d, U e, U f) { h6_note<0x695220>(writer, font, a, b, c, d, e, f); for (U k = 0; k < 4; k++) dev_note(0x695221, where[k]); return nb_note(0x695222, *words), dev_note(0x695223, *colour), dev_next(); }
static void tarragon_chosen(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x13ce468) = 0, tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, r.range(0, 5) ? 1 : 0, 0), tarragon_ref(r, IC_SELF + 0xe8, 0, r.range(0, 9) ? 0x14000 : 0);
    rpv_global(0x12f84c8) = aspen_or_none(r, 0x15000), rpv_global(0x12f9cc4) = r.next(), rpv_global(0x1301978) = r.next(), *arena<float>(IC_SELF + 0x7c) = tarragon_float(r, 300), *arena<float>(IC_SELF + 0x84) = tarragon_float(r, 900);
}
static void tarragon_emitter(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1341548) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7, ic_self(0xc4) = (U)r.range(-2, 3), ic_self(0x54) = ic_p(0x14000), ic_self(0x58) = (U)r.range(0, 4), ic_self(0xcc) = aspen_or_none(r, 0x14a00), ic_self(0x94) = ic_p(0x14400), ic_self(0x9c) = (U)r.range(-1, 3), ic_self(0x5c) = ic_p(0x14b00), *arena<U>(0x14b04) = aspen_id(r);
    *arena<float>(IC_SELF + 0x4c) = tarragon_float(r, 0.1f);
    for (U k = 0; k < 4; k++) *arena<U>(0x14004 + k * 0x14) = ic_p(0x1c000 + r.range(0, 2) * 0x40), *arena<float>(0x14400 + k * 0x90) = (float)r.range(-200, 20), *arena<float>(0x14404 + k * 0x90) = tarragon_float(r, 0.1f);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = ic_p(0x15000 + k * 0x100), *arena<U>(0x15000 + k * 0x100) = ic_p(swift_table(0));
}
// a guest
static U __thiscall tarragon_searched(U finder, const U *search) { h6_note<0x7b5010>(finder, (U)(uintptr_t)search); if (search) for (U k = 0; k < 4; k++) dev_note(0x7b5011, k == 3 ? h6_at((void *)(uintptr_t)search[k]) : search[k]); return dev_next(); }
static void __fastcall tarragon_message(const char *name, U none, FeelsOne who) { borage_note(0x620470, name), dev_note(0x620471, none), dev_note(0x620472, h6_at((void *)(uintptr_t)who.words[1])), nt_plain_gone(who.words); }
static void tarragon_guest(Rng &r) {
    static const U STATES[] = {8, 9, 10, 11, 14, 14, 14, 15, 0x16, 0x101, 0x102, 0x105, 0x106, 7, 12, 0};
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), ic_self(0x5bc) = ic_p(0x14000), ic_self(0x5c0) = aspen_or_none(r, 0x14100), apt_byte(r, 0x14144, 1), ic_self(0x274) = r.range(0, 3) ? 0 : r.next(), ic_self(0x190) = STATES[r.range(0, 15)], ic_self(0x194) = (U)r.range(3, 4), rpv_global(0x1306cd0) = aspen_or_none(r, 0x14200);
    for (U at : {0x5c4u, 0x5a4u, 0x5a8u}) *arena<float>(IC_SELF + at) = tarragon_float(r, 5);
}
static void tarragon_body(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(0, 3), arena<U>(0x60)[2] = ic_p(0x14080), ic_self(0xd94) = ic_p(0x14100), ic_self(0xda0) = (U)r.range(0, 2), ic_self(0xda4) = ic_p(0x14200), ic_self(0xdb0) = (U)r.range(0, 2), ic_self(0xde4) = (U)r.range(0, 5), ic_self(0xde8) = r.next(), ic_self(0xef0) = r.next(), apt_byte(r, IC_SELF + 0xe20, 9);
    au_floats(r, IC_SELF + 0xdf4, IC_SELF + 0xdfc, 1);
    for (U k = 0; k < 6; k++) ic_self(0x2b0 + k * 8) = r.next();
    for (U k = 0; k < 3; k++) *arena<U>(0x14114 + k * 0x1c) = aspen_id(r), *arena<U>(0x14214 + k * 0x1c) = r.next();
}
static void tarragon_kinds(Rng &r) {
    strewn_args(r, 0), nt_handles(), ic_self(0x158) = ic_p(0x14000), ic_self(0x15c) = (U)r.range(-1, 3), rpv_global(0x12f4658) = aspen_or_none(r, 0x14100), *arena<U>(0x14140) = ic_p(0x14200), *arena<U>(0x14144) = (U)r.range(0, 4), rpv_global(0x12f4680) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, r.range(0, 5) ? 1 : 0, 0);
    for (U k = 0; k < 3; k++) *arena<U>(0x14000 + k * 4) = comfrey_thing(r, 0x14080 + k * 0x10);
    for (U k = 0; k < 4; k++) tarragon_ref(r, 0x14200 + k * 0x1c, k % 3, 0x15000);
}
static U *__thiscall tarragon_mixed(U *to, U a, U b, U c, U d) { for (U v : {a, b, c, d}) dev_note(0x402c40, v); return *to = dev_next(), to; }
static void tarragon_flash(Rng &r) {
    strewn_args(r, 0), rpv_global(0x1103c58) = ic_p(0x14000), *arena<U>(0x14050) = ic_p(0x14100), rpq_table(0x14100, swift_table(0), {AUV(0xac, 7003224, AuAny, AuW, AuW, AuW), AUV(0x44, 7003225, AuAny, AuW, AuW)}), rpv_global(0x13d0db8) = ic_p(0x14200), rpq_table(0x14200, swift_table(1), {AUV(0xb8, 7003226, AuAny, AuW, AuW, AuIn<16>)});
    ic_self(0x174) = (U)r.range(0, 4), *arena<float>(IC_SELF + 0x128) = (float)r.range(-3, 1), apt_byte(r, IC_SELF + 0x178, 2), apt_byte(r, IC_SELF + 0x179, 2), *arena<float>(IC_SELF + 0xc) = tarragon_float(r, 3), ic_self(0x14) = ic_p(0x14300), ic_self(0x20) = (U)r.range(-1, 3);
}
// a mark
static U *__thiscall tarragon_name(U *to, U a, U b, U c, U d) { for (U v : {a, b, c, d}) dev_note(0xbd1940, v); for (U k = 0; k < 5; k++) to[k] = a + k * 7; return to; }
static U __thiscall tarragon_keys(uint8_t *keys, const char *file, U line, U none, U self, const U *a, const U *b) { return borage_note(0x6b2ff0, file), h6_note<0x6b2ff1>(line, none, self, a[0], b[0], a[4], b[4]), keys[0x64] = (uint8_t)(dev_next() % 2), dev_next(); }
static U __thiscall tarragon_mover(U self, U none, U also, U box, U where, U one, const U *a, const U *b) { return h6_note<0x683060>(self, none, also, box, where, one, a[0], b[0], a[4], b[4]), self; }
static void tarragon_mark(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<float>(0x14000) = tarragon_float(r, 200), *arena<float>(IC_SELF + 0x7c) = tarragon_float(r, 50), *arena<float>(IC_SELF + 0x84) = 60 + tarragon_float(r, 300), *arena<float>(IC_SELF + 0xdc) = tarragon_float(r, 30), ic_self(0xf4) = (U)r.range(0, 5), ic_self(0xfc) = ic_p(0x14200);
}
// words
static U __thiscall tarragon_words(U self, U *to) { return h6_note<7003227>(self), *to = dev_next() % 5 ? wordy_any() : wordy_text(""), dev_next(); }
static U __thiscall tarragon_written(U writer, U to, const U *where, U **words, U font, U colour, U shadow, U across, U down, U is_cut) { h6_note<0x692950>(writer, to, font, colour, shadow, across, down, is_cut & 0xff); for (U k = 0; k < 4; k++) dev_note(0x692951, where[k]); return nb_note(0x692952, *words), dev_next(); }
static void tarragon_label(Rng &r) {
    strewn_args(r, 1), rpq_table(IC_SELF, swift_table(0), {{0xf4, (void *)tarragon_words}}), rpv_global(0x12f84c8) = aspen_or_none(r, 0x15000);
    for (U at : {0x7cu, 0x80u, 0x84u, 0x88u, 0x108u, 0x10cu}) *arena<float>(IC_SELF + at) = tarragon_float(r, 500);
}
static U __thiscall tarragon_more(U *list, U many) { return h6_note<0x4a61f0>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static void tarragon_layers(Rng &r) {
    strewn_args(r, 2), nt_handles(), rpv_global(0x13ce600) = 0, *arena<float>(0x60) = tarragon_float(r, 30), arena<U>(0x60)[1] = ic_p(0x15c00), ic_self(0x4c) = ic_p(0x14000), ic_self(0x50) = (U)r.range(0, 3), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7;
    for (U k = 0; k < 3; k++) tarragon_ref(r, 0x14000 + k * 0x1c, k, 0x15000 + k * 0x200), *arena<U>(0x15000 + k * 0x200) = ic_p(swift_table(0)), *arena<float>(0x150bc + k * 0x200) = tarragon_float(r, 15);
}
static U __thiscall tarragon_line(U line, const char *words) { return h6_note<0x4d7e70>(line), borage_note(0x4d7e70, words), dev_next(); }
static void tarragon_ratings(Rng &r) {
    strewn_args(r, 0), ic_self(0xec) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {AUV(0xc0, 7003228, AuMaybe<0x14100>, AuW)});
    rpq_table(0x14100, swift_table(1), {AUV(0, 7003229, BasilMostly, AuW), AUV(4, 7003230, AuFloat, AuW), AUV(8, 7003231, AuFloat, AuW, AuW, AuW, AuW, AuW), AUV(0xc, 7003232, AuFloat, AuW, AuW), AUV(0x10, 7003233, AuFloat, AuW), AUV(0x14, 7003234, AuFloat, AuW), AUV(0x18, 7003235, AuFloat, AuW), AUV(0x1c, 7003236, AuFloat, AuW)});
}
static void tarragon_looks(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14020), rpv_global(0x13d0db8) = ic_p(0x14200), rpv_global(0x12f4b0c) = aspen_or_none(r, 0x14300), rpv_global(0x1400304) = r.next(), rpv_global(0x14002fc) = r.next();
    rpq_table(0x14200, swift_table(0), {AUV(0xac, 7003237, AuAny, AuW, AuW, AuW), AUV(0xb8, 7003238, AuAny, AuW, AuW, AuIn<16>), AUV(0xbc, 7003239, AuAny, AuW, AuW, AuW, AuW), AUV(0xa4, 7003240, AuAny, AuW, AuW, AuW)});
    for (U k = 0; k < 4; k++) if (r.range(0, 1)) *arena<U>(0x14020 + k * 4) = *arena<U>(0x14000 + k * 4);
    *arena<U>(0x1402c) = r.range(0, 1) ? *arena<U>(0x1400c) : (U)r.range(-9999, 9999);
    for (U at : {0x14004u, 0x14010u, 0x14024u, 0x14030u}) apt_byte(r, at, 1);
}
// a design
struct TarragonRating { typedef float T; static float out(U) { return dev_next() % 6 ? 0.5f : 0.7f; } };
static U __thiscall tarragon_alike(U **one, U **other) { return nb_note(0xbce970, *one), nb_note(0xbce971, *other), dev_next() % 4 ? 0 : dev_next() | 1; }
static void tarragon_design(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = r.range(0, 9) ? ic_p(0x14000) : 0, *arena<U>(0x140a0) = r.range(0, 9) ? ic_self(0x9c) : r.next();
    for (U k = 0; k < 3; k++) *arena<float>(0x14058 + k * 4) = 0.5f;
    *arena<U>(0x14098) = r.range(0, 4) ? ic_self(0x68) : ic_self(0x68) ^ 0xff0000;
    if (r.range(0, 1)) *arena<U>(0x140a8) = arena<U>(0x60)[1];
}
// room for a car
struct TarragonLong { typedef float T; static float out(U) { return dev_next() % 25 ? 5 + (float)(dev_next() % 999) / 100 : 4; } };
static U __thiscall tarragon_car(U self, U a, U b, U c) { return h6_note<0x56bf80>(self, a, b, c), *(U *)(uintptr_t)self = ic_p(swift_table(6)), *(float *)(uintptr_t)(self + 0x6c) = 4.99f, self; }
struct TarragonNext { typedef U T; static U out(U) { return dev_next() % 2 ? ic_p(0x14000) : 0; } };
static void tarragon_room(Rng &r) {
    strewn_args(r, 1), nt_handles(), comfrey_ended(0x15f00, swift_table(6)), rpv_global(0x12f54e0) = 0, tarn_class<0x10e00>(r, 0x15c00, swift_table(0), {}, 1, 0), tarragon_ref(r, IC_SELF + 0x360, 0, 0x15c00), *arena<U>(0x14114) = (U)r.range(-1, 3), *arena<U>(0x14110) = ic_p(0x14400);
    ic_self(0x6f4) = ic_p(0x15000), *arena<U>(0x15000) = (U)r.range(0, 4), *arena<U>(0x15130) = (U)r.range(0, 4), *arena<U>(0x15004) = ic_p(0x15200), *arena<U>(0x15024) = aspen_id(r), *arena<float>(0x15144) = tarragon_float(r, 2), apt_set(0x15401, (uint8_t)r.range(0, 4));
    for (U k = 0; k < 4; k++) *arena<U>(0x15200 + k * 4) = ic_p(0x15300 + k * 0x20), *arena<U>(0x15310 + k * 0x20) = (U)r.range(0x17, 0x1a);
}
// a voucher
static U __thiscall tarragon_found(U self, U **name) { return h6_note<0xa2c580>(self), nb_note(0xa2c580, *name), ic_p(0x14100); }
static void tarragon_voucher(Rng &r) {
    strewn_args(r, 4), nt_handles(), arena<U>(0x60)[0] = (U)r.range(-3, 40), arena<U>(0x60)[1] = (U)r.range(0, 3), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7003241, AuAny, AuW, AuW)}), lovage_ref(IC_SELF + 0x5c, 0x1c000 + r.range(0, 2) * 0x40, 0), rpv_global(0x1305dd8) = aspen_or_none(r, 0x14200), rpv_global(0x1106c54) = aspen_or_none(r, 0x14000), rpv_global(0x1342788) = r.next(), rpv_global(0x1342768) = 0;
    *arena<float>(0x14048) = tarragon_float(r, 99999), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, r.range(0, 5) ? 1 : 0, 0);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 5) ? ic_p(0x15000) : 0;
}
// tips
static U __thiscall tarragon_tip(U self, U *to) { return h6_note<0x43ab10>(self), *to = wordy_any(), (U)(uintptr_t)to; }
static U __fastcall tarragon_tip_next(U before, U **words) { return h6_note<0x43abe0>(before), nb_note(0x43abe0, *words), dev_next(); }
static void tarragon_tips(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<float>(0x14000) = tarragon_float(r, 1), *arena<U>(0x14170) = (U)r.range(0, 4), *arena<U>(0x1418c) = r.range(0, 1) ? r.next() : 0, ic_self(0x38) = (U)r.range(0, 4), *arena<float>(IC_SELF + 0x34) = tarragon_float(r, 4), apt_byte(r, IC_SELF + 0x2c, 1), apt_byte(r, IC_SELF + 0x2d, 1), apt_byte(r, IC_SELF + 0x2e, 1);
    for (U k = 0; k < 2; k++) ic_self(0x14 + k * 4) = aspen_or_none(r, 0x14200 + k * 0x10), rpq_table(0x14200 + k * 0x10, swift_table(0), {AUV(0x4c, 7003242, AuAny, AuW)});
}
// stations
static U __thiscall tarragon_corners(U shape, float *a, float *b) { h6_note<0x48caf0>(shape), dev_note(0x48caf0, ((U *)a)[3]), dev_note(0x48caf0, ((U *)b)[3]); for (U k = 0; k < 3; k++) a[k] = rpx_float(), b[k] = rpx_float(); return dev_next(); }
static void tarragon_station(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = (U)r.range(-1, 4), *arena<U>(0x140bc) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 9) ? r.next() | 1 : 0, *arena<U>(0x1c04c) = aspen_id(r), *arena<U>(0x15098) = ic_p(0x1c040), apt_byte(r, 0x150ac, 1), apt_set(0x15a00, (uint8_t)(r.range(0, 9) ? 0x15 : 0x14)), apt_set(0x15a01, (uint8_t)(r.range(0, 9) ? r.range(3, 5) : r.range(0, 2)));
    ic_self(0x1b8) = r.range(0, 5) ? 0 : r.next();
    for (U at : {0x1bcu, 0x1c0u, 0x1c4u, 0x1c8u}) *arena<float>(IC_SELF + at) = (float)r.range(-140, 140);
    rpq_table(IC_SELF, swift_table(0), {AUV(0xc, 7003243, BasilMostly, AuW), AUV(8, 7003244, AuAny, AuW, AuIn<15>, AuW)});
}
static void tarragon_station_sought(Rng &r) { tarragon_station(r), apt_set(IC_SELF + 0x1c4, (uint8_t)r.range(0, 1)), apt_set(IC_SELF + 0x1c5, (uint8_t)r.range(0, 1)); }
static void tarragon_ways(Rng &r) {   // (things, those that are cars, and what they are on)
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = (U)r.range(-1, 4), rpv_global(0x130b5c8) = 0, rpv_global(0x12f464c) = 1, rpv_global(0x12f5608) = 0, apt_byte(r, IC_SELF + 0x428, 0), *arena<float>(IC_SELF + 0x434) = (float)r.range(-140, 140), apt_set(0x15a00, (uint8_t)(r.range(0, 9) ? 0x15 : 0x14)), apt_set(0x15a01, (uint8_t)(r.range(0, 9) ? r.range(3, 5) : r.range(0, 2)));
    tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, r.range(0, 9) ? 3 : 2, 0), tarn_class<0x10f00>(r, 0x15000, swift_table(1), {}, r.range(0, 9) ? 1 : 0, 0), rpq_table(0x15040, swift_table(2), {AUV(0x94, 7003245, AuAt<0x15400>, AuW)});
    if (r.range(0, 5)) apt_set(IC_SELF + 0x428, (uint8_t)0);
    for (U k = 0; k < 4; k++) ic_self(0x28 + k * 4) = r.range(0, 9) ? ic_p(0x14000 + k * 0x200) : 0, *arena<U>(0x14000 + k * 0x200) = ic_p(swift_table(0)), *arena<U>(0x140bc + k * 0x200) = ic_p(0x1c000 + r.range(0, 2) * 0x40);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 9) ? ic_p(0x15000) : 0;
}
static void tarragon_between(Rng &r) {
    tarragon_ways(r), *arena<float>(IC_SELF + 0x428) = (float)r.range(-140, 60), *arena<float>(IC_SELF + 0x42c) = (float)r.range(-60, 140), ic_self(0x434) = ic_p(0x15600), clover_ring(0x15600, 0x15610), *arena<U>(0x15410) = (U)r.range(2, 4), *arena<U>(0x15464) = (U)r.range(6, 7);
}
struct TarragonFar { typedef float T; static float out(U) { return (float)(dev_next() % 13) * 5; } };
static void tarragon_tubes(Rng &r) {
    strewn_args(r, 3), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14010), arena<U>(0x60)[2] = ic_p(0x14014), *arena<U>(0x14000) = ic_p(0x14100), *arena<U>(0x14008) = (U)r.range(-1, 4), rpv_global(0x10edb50) = (U)(r.range(0, 5) != 0), rpv_global(0x10f0c3c) = (rpv_global(0x10f0c3c) & ~0xffu) | (U)(r.range(0, 5) != 0), ic_self(0) = r.range(0, 5) ? r.next() | 1 : r.next() & ~1u;
    rpv_global(0x12f5608) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), rpq_table(0x15040, swift_table(1), {AUV(0x1c, 7003246, AuAny, AuW, AuInOut<6>)});
    for (U k = 0; k < 4; k++) *arena<U>(0x1412c + k * 0x40) = ic_p(0x1c000 + r.range(0, 2) * 0x40), *arena<U>(0x14100 + k * 0x40) = (U)r.range(-9, 400), *arena<U>(0x1410c + k * 0x40) = (U)r.range(0, 900);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 5) ? ic_p(0x15000) : 0;
}
static void tarragon_events(Rng &r) {
    strewn_args(r, 2), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 10), arena<U>(0x60)[1] = ic_p(0x15c00), ic_self(0x40) = ic_p(0x14000), ic_self(0x4c) = (U)r.range(0, 4), ic_self(0x44) = ic_self(0x4c) + (U)r.range(1, 3);
    for (U k = 0; k < 5; k++) *arena<float>(0x14000 + k * 0x20) = tarragon_float(r, 3) + (float)k * 2, lovage_ref(0x14004 + k * 0x20, 0x1c000 + r.range(0, 2) * 0x40, k);
}
struct TarragonKnown { typedef U T; static U out(U) { return dev_next() % 3 ? 0 : ic_p(0x14100); } };
static void tarragon_strength(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), *arena<float>(0x64) = (float)r.range(-3, 9) / 3, arena<U>(0x60)[2] = (U)r.range(-1, 5), ic_self(0xa0) = ic_p(0x14204), ic_self(0xa4) = r.range(0, 1) ? 0 : ic_p(r.range(0, 2) ? 0x14000 : 0x14010), ic_self(0xac) = r.range(0, 1) ? arena<U>(0x60)[2] : r.next(), ic_self(0xb0) = (U)r.range(1, 4), ic_self(0xb4) = (U)r.range(0, (int)ic_self(0xb0) - 1);
    for (U k = 0; k < 6; k++) *arena<float>(0x14208 + k * 0xc) = tarragon_float(r, 9);
}
// pictures
static void __fastcall tarragon_on_screen(U *to, const U *from) { dev_note(0x6acad0, from[0]), dev_note(0x6acad0, from[1]), to[0] = dev_next(), to[1] = dev_next(); }
static void tarragon_pictures(Rng &r) {
    strewn_args(r, 0), ic_self(0x124) = (U)r.range(0, 5), au_floats(r, IC_SELF, IC_SELF + 0x120, 300), rpv_global(0x13d0db8) = ic_p(0x14200), rpq_table(0x14200, swift_table(0), {AUV(0x44, 7003247, AuAny, AuW, AuW)});
    rpq_table(0x14000, swift_table(1), {AUV(8, 7003248, AuAt<0x15000>, AuW, AuW, AuW, AuW), AUV(0xc, 7003249, AuAny, AuW), AUV(0, 7003250, AuAny, AuW, AuW)}), rpq_table(0x14100, swift_table(2), {AUV(4, 7003251, AuAny, AuW)});
    for (U at : {0x14004u, 0x14104u}) *arena<uint16_t>(at) = (uint16_t)r.range(1, 2);
}
// riders
struct TarragonLuck { typedef float T; static float out(U) { return dev_next() % 5 ? 0.05f : 0.2f; } };
template <int HIGH> struct TarragonMood { typedef float T; static float out(U) { return dev_next() % 8 < HIGH ? 1.5f : (float)(dev_next() % 7) / 10; } };
struct TarragonOften { typedef U T; static U out(U) { return dev_next() % 2 ? ic_p(0x14300 + dev_next() % 2 * 0x100) : 0; } };
static void tarragon_riders(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1306194) = aspen_or_none(r, 0x14000), *arena<U>(0x141d4) = r.range(0, 9) ? r.next() | 1 : 0, rpq_table(IC_SELF + 0x40, swift_table(1), {AUV(0x54, 7003252, TarragonMood<7>, AuW), AUV(0x50, 7003253, TarragonMood<7>, AuW)}), rpv_global(0x12f4e4c) = ic_p(0x14600), *arena<U>(0x14664) = ic_p(0x14700), *arena<U>(0x14700) = r.range(0, 1) ? ic_p(0x14710) : 0, *arena<U>(0x14708) = ic_p(0x14300);
    for (U k = 0; k < 2; k++) *arena<U>(0x143a8 + k * 0x100) = ic_p(0x14720 + k * 4), apt_set(0x14720 + k * 4, (uint8_t)(r.range(0, 9) ? 0x11 : 0x12));
    ic_self(0x48) = (U)r.range(-1, 3), ic_self(0x60) = ic_p(0x14800), rpv_global(0x130654c) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {{0xe0, (void *)borage_rider}}, 1, 0), *arena<U>(0x10e18) = 7, rpq_table(0x15400, swift_table(2), {AUV(0x54, 7003254, TarragonMood<2>, AuW), AUV(0x50, 7003255, TarragonMood<2>, AuW)});
    for (U k = 0; k < 3; k++) *arena<U>(0x14804 + k * 0x14) = ic_p(0x1c000 + r.range(0, 2) * 0x40), *arena<U>(0x1c00c + k * 0x40) = ic_p(0x15000);
}
static void tarragon_land(Rng &r) {
    strewn_args(r, 2), rpv_global(0x13ce668) = aspen_id(r), ic_self(0x7c) = aspen_or_none(r, 0x14100), ic_self(0x54) = comfrey_thing(r, 0x14200), rpv_global(0x10edc58) = (U)r.range(0, 1) * r.next(), rpq_table(0x14000, swift_table(0), {AUV(0x10, 7003256, AuAny, AuW, AuW, AuW)});
    for (U at : {0x1103b6cu, 0x13ceee8u, 0x13cead8u}) rpv_global(at) = r.next();
    for (U at : {0x12f4634u, 0x1306cd0u}) rpv_global(at) = aspen_id(r);
}
static void tarragon_dance(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x1306520) = 0, ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 5) ? ic_p(0x14000) : 0, tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, 1, 0), ic_self(0xb8) = (U)r.range(0, 3), *arena<float>(IC_SELF + 0xbc) = tarragon_float(r, 3), ic_self(0x194) = r.range(0, 5) ? 1 : 2, apt_byte(r, IC_SELF + 0x4a4, 1), apt_byte(r, IC_SELF + 0x120, 1);
    au_floats(r, 0x14080, 0x1408c, 900), rpq_table(IC_SELF, swift_table(1), {AUV(0x13c, 7003257, AuAny, AuW), {0xe0, (void *)borage_rider}});
}
// partners
struct TarragonHouse { typedef U T; static U out(U) { return dev_next() % 9 ? dev_next() % 5 : ~0u; } };
static U __thiscall tarragon_search(U *to, U house, U self, U health) { h6_note<0xb1b490>(house, self, health); for (U k = 0; k < 6; k++) to[k] = dev_next(); return (U)(uintptr_t)to; }
static U __thiscall tarragon_searched_for(U guests, U *search) { h6_note<0xb6c2e0>(guests); for (U k = 0; k < 6; k++) dev_note(0xb6c2e0, search[k]); return search[5] = dev_next() % 6 ? dev_next() | 1 : 0, dev_next(); }
static U __thiscall tarragon_joined(U *to, U with) { h6_note<0xb1bbc0>(with); for (U k = 0; k < 7; k++) to[k] = dev_next(); return (U)(uintptr_t)to; }
static U __thiscall tarragon_joins(U to, const U *from) { h6_note<0xb1b930>(to); for (U k = 0; k < 7; k++) dev_note(0xb1b930, from[k]); return dev_next(); }
static void tarragon_partner(Rng &r) {
    strewn_args(r, 0), ic_self(0xa4) = r.range(0, 9) ? 0 : r.next(), *arena<U>(0x14008) = (U)r.range(-9, 100), *arena<U>(0x1400c) = (U)r.range(-99, 60), apt_byte(r, 0x14114, 5), *arena<float>(IC_SELF + 0x130) = tarragon_float(r, 2), rpv_global(0x13d01e8) = r.next(), rpv_global(0x13ceee8) = r.next();
}
static U __thiscall tarragon_size(U self, float *to, U left) { return h6_note<7003258>(self, left), to[0] = (float)(dev_next() % 5), to[2] = (float)(dev_next() % 60), (U)(uintptr_t)to; }
static void tarragon_fit(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14200), arena<U>(0x60)[1] = ic_p(0x14204), *arena<float>(0x14200) = (float)r.range(0, 9), *arena<float>(0x14204) = (float)r.range(20, 70), ic_self(0xf4) = wordy_any(), rpv_global(0x13e6d00) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {AUV(0xf4, 7003259, AuAny, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {{0x6c, (void *)tarragon_size}});
}
static void tarragon_lines(Rng &r) {
    strewn_args(r, 0), sumac_nodes(IC_SELF + 0x170, 0x14000, (U)r.range(0, 5), 0x14100, 0x200), ic_self(0x174) = 0, apt_byte(r, IC_SELF + 0x16d, 1), *arena<float>(IC_SELF + 0x7c) = tarragon_float(r, 300), *arena<float>(IC_SELF + 0x84) = tarragon_float(r, 900);
    for (U k = 0; k < 5; k++) apt_byte(r, 0x14254 + k * 0x200, 1);
}
static void tarragon_stream(Rng &r) {
    static const U WHAT[] = {1, 2, 5, 5, 5, 5, 5, 0, 3, 6};
    strewn_args(r, 1), arena<U>(0x60)[0] = WHAT[r.range(0, 9)], ic_self(0xec) = ic_p(0x14000), *arena<U>(0x1401c) = ic_p(0x14100), rpq_table(0x14100, swift_table(0), {AUV(8, 7003260, AuAny, AuW), AUV(4, 7003261, AuAny, AuW)}), ic_self(0x24) = r.range(0, 2) ? 0x3fc00000 : 0, ic_self(0x70) = aspen_id(r), rpv_global(0x10f3204) = r.range(0, 5) ? r.next() : ic_self(0x20);
    if (r.range(0, 2) == 0) ic_self(0x88) = ~0u;
}
static void tarragon_animals(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(-1, 4), ic_self(0x108) = ic_p(0x14100), ic_self(0x10c) = (U)r.range(0, 15), *arena<U>(0x14314) = aspen_id(r), rpv_global(0x13d0038) = aspen_or_none(r, 0x14600), *arena<U>(AU_A + 0x54) = r.next(), *arena<U>(AU_A + 0x2c) = r.next(), au_floats(r, 0x14200, 0x1420c, 900);
    rpq_table(0x14600, swift_table(0), {AUV(0x14, 7003262, AuAny, AuW, AuIn<4>), AUV(0x18, 7003263, AuAny, AuW, AuW), AUV(0x1c, 7003264, AuAny, AuW, AuW), AUV(4, 7003265, BasilMostly, AuW, AuB, AuB, AuW, AuW)});
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = aspen_or_none(r, 0x15000 + k * 0x200), *arena<U>(0x150d8 + k * 0x200) = (U)r.range(-3, 20), *arena<U>(0x150ec + k * 0x200) = (U)r.range(0, 12), *arena<float>(0x15130 + k * 0x200) = tarragon_float(r, 0.01f);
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
            {0xacad60, tarragon_chosen, nothing, wordy_texts({alloc, AU(6ace50, AuAny, AuW), AU(699ea0, AuAny, AuW), {0xddcdb5, (void *)rf_print}, {0xbcdfc0, (void *)re_alloc}, {0x695220, (void *)tarragon_colour}}), {0x13ce468, 0x12f84c8, 0x12f9cc4, 0x1301978}, 10000},
            {0x9c65b0, tarragon_emitter, nothing, {known, {0xbcdfd0, (void *)re_alloc}, AU(9cbc50, AuAny, AuW, AuW), AUC(477680, AuAny), AU(9cea90, AuAny, AuW, AuW), AU(9ceae0, AuAny, AuW, AuW)}, {0x1341548}, 20000},
            {0x7f9bc0, tarragon_guest, given, {alloc, handle, AU(7f8360, BasilSo, AuW), AU(7b6180, AuAny, AuW, AuW), {0x7b5010, (void *)tarragon_searched}, AU(7f88d0, AuAny, AuW), AU(76d890, AuAny, AuW, AuW), AU(7f83c0, AuAny, AuW, AuW), AU(6fd190, AuAny, AuW), AU(6fc880, AuAny, AuW), {0x620470, (void *)tarragon_message}}, {0x1306cd0}, 40000},
            {0x749810, tarragon_body, given_three, {AU(c208c0, AuAny, AuInOut<16>, AuW), AU(c20680, AuAny, AuInOut<16>, AuW), AU(7bedb0, AuAny, AuW, AuW, AuIn<16>, AuW, AuW, AuB), AU(7bf550, BasilSo, AuW, AuW, AuW, AuB, AuW, AuW, AuW, AuB)}, {}, 20000},
            {0x490a60, tarragon_kinds, nothing, {{0xbcdfc0, (void *)&lovage_alloc<0xe8>}, {0xbcdfd0, (void *)re_alloc}, AU(490530, AuAt<0x14100>, AuW, AuW, AuW, AuW), AU(48daa0, AuFirst, AuW, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>)}, {0x12f4658, 0x12f4680}, 20000},
            {0x416650, tarragon_flash, nothing, {{0x402c40, (void *)tarragon_mixed}, {0x4164c0, (void *)&tarragon_look<0x4164c0>}, AUF(bf7530, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x1103c58, 0x13d0db8}, 20000},
            {0x886620, tarragon_mark, given, {{0xbcdfc0, (void *)&lovage_alloc<0x268>}, AU(8847a0, AuUpTo<6>, AuW, AuW), AU(884890, BasilSo, AuW, AuW, AuW), AU(8849b0, AuUpTo<5>, AuW, AuW), AU(8860f0, AuAny, AuW), {0xbd1940, (void *)tarragon_name}, {0x6b2ff0, (void *)tarragon_keys}, AU(885ad0, AuFloat, AuW, AuW), AU(885c80, AuFloat, AuW, AuW), {0x683060, (void *)tarragon_mover}, AU(6b36d0, AuAny, AuX)}, {}, 20000},
            {0x6aaaa0, tarragon_label, answers_of, wordy_texts({AU(699ea0, AuAny, AuW), {0x692950, (void *)tarragon_written}}), {0x12f84c8}, 10000},
            {0xaf3640, tarragon_layers, given_two, {handle, let_go, unlinked, {0x4a61f0, (void *)tarragon_more}, {0x4a47b0, (void *)&auc_assigned<0x4a47b0>}, AU(af18c0, AuAny, AuW)}, {0x13ce600}, 20000},
            {0x4d7c50, tarragon_ratings, nothing, {{0x4d7e70, (void *)tarragon_line}, {0xddcdb5, (void *)tarragon_print}}, {}, 5000},
            {0x97a4f0, tarragon_looks, [](void *fn) { return ((void(__stdcall *)(U, U))fn)(arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; }, {{0x8534a0, (void *)&tarragon_look<0x8534a0>}, AU(cc1c60, AuAny, AuW), AU(cd75c0, AuAny, AuW)}, {0x13d0db8, 0x12f4b0c, 0x1400304, 0x14002fc}, 40000},
            {0xa33650, tarragon_design, says_two, wordy_texts({AU(a32200, TarragonRating, AuW), AU(a32320, TarragonRating, AuW), AU(a32440, TarragonRating, AuW), {0xa30980, (void *)&thyme_name<0xa30980>}, {0xa290d0, (void *)&thyme_name<0xa290d0>}, {0xbce970, (void *)tarragon_alike}}), {}, 10000},
            {0x5ae990, tarragon_room, says_of, {all_there, {0x56bf80, (void *)tarragon_car}, AU(56dc80, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(59b030, AuMaybe<0x14000>, AuW), AU(5d4970, TarragonNext, AuW), AU(5dbba0, TarragonLong, AuW, AuW, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x15400>, AuW), AU(5ae460, TarragonLong, AuW), AU(bb4230, BasilSo, AuW), AU(bc78f0, TarragonLong, AuW)}, {0x12f54e0}, 20000},
            {0x9d9f50, tarragon_voucher, says_four, wordy_texts({handle, let_go, unlinked, known, AUC(6c1da0, AuAny), AUF(9d9c40, AuUpTo<1000>, AuW, AuW), AU(6bce00, BasilMostly, AuW, AuW, AuW, AuW, AuW), AUC(444090, AuAt<0x14000>), AU(a29230, AuFirst, AuW, AuW, AuW, AuW), {0xa2c580, (void *)tarragon_found}, AU(a297d0, AuAny, AuW, AuW, AuW)}), {0x1305dd8, 0x1106c54, 0x1342788, 0x1342768}, 10000},
            {0x43a940, tarragon_tips, given, wordy_texts({AUC(440fd0, AuAt<0x14100>), {0x43ab10, (void *)tarragon_tip}, {0x43abe0, (void *)tarragon_tip_next}}), {}, 20000},
            {0xb369d0, tarragon_station_sought, given, {AU(41b040, AuMaybe<0x14000>, AuW), AU(491390, AuMaybe<0x15000>, AuW), AU(5bffe0, AuMaybe<0x15800>, AuW), AU(5d4950, AuMaybe<0x15900>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x15a00>, AuW), AU(bc51e0, AuAny, AuOut<15>), AU(847530, AuAny, AuW, AuB, AuOut<15>), {0x48caf0, (void *)tarragon_corners}, AU(bc5420, AuUpTo<2>, AuW), AU(bc5450, AuUpTo<2>, AuW)}, {}, 40000},
            {0xb9bc90, tarragon_station, given, {AU(41b040, AuMaybe<0x14000>, AuW), AU(491390, AuMaybe<0x15000>, AuW), AU(5bffe0, AuMaybe<0x15800>, AuW), AU(5d4950, AuMaybe<0x15900>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x15a00>, AuW), AU(bc51e0, AuAny, AuOut<15>), AU(847530, AuAny, AuW, AuB, AuOut<15>), {0x48caf0, (void *)tarragon_corners}}, {}, 40000},
            {0x4914f0, tarragon_ways, given, {AU(827530, BasilMostly, AuW, AuW, AuW, AuW, AuW), AU(5c0040, AuMaybe<0x15800>, AuW), AU(5d4950, AuMaybe<0x15900>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x15a00>, AuW), AU(bc51e0, AuAny, AuOut<15>), AU(847530, AuAny, AuW, AuB, AuOut<15>)}, {0x130b5c8, 0x12f464c, 0x12f5608}, 40000},
            {0xb9ce90, tarragon_between, given, {all_there, {0x48caf0, (void *)tarragon_corners}, AU(5bffe0, AuAny, AuW), AU(5d4950, AuAny, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x15a00>, AuW)}, {0x130b5c8, 0x12f464c, 0x12f5608}, 40000},
            {0x9328c0, tarragon_tubes, given_three, {{0x843900, (void *)comfrey_where}, AUC(47dc30, AuAny), AU(92e3f0, TarragonFar, AuW, AuIn<6>)}, {0x10edb50, 0x10f0c3c, 0x12f5608}, 40000},
            {0x991c30, tarragon_events, given_two, {handle, let_go, unlinked, AU(991910, AuAny, AuW, AuW), {0x98a550, (void *)&auc_assigned<0x98a550>}}, {}, 20000},
            {0xc36d80, tarragon_strength, given_three, {{0xbcdfd0, (void *)re_alloc}, array, {0xddcf39, (void *)moor_each_gone}, AU(cada40, AuUpTo<7>, AuW), AU(c35f10, TarragonKnown, AuW, AuW, AuW), AU(c36880, AuAny, AuW)}, {}, 40000},
            {0x46be00, tarragon_pictures, nothing, {AUF(bec340, AuAt<0x14000>, AuW, AuW, AuW), AUF(be8fe0, AuAt<0x14100>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0x6acad0, (void *)tarragon_on_screen}}, {0x13d0db8}, 10000},
            {0x779d20, tarragon_riders, nothing, {no_handle, let_go, AUC(708520, AuAt<0x14000>), AUC(475180, TarragonLuck), AU(4cce80, TarragonOften, AuW, AuW), AU(759690, AuAny, AuW, AuW, AuW)}, {0x1306194, 0x12f4e4c, 0x130654c}, 20000},
            {0x8d41b0, tarragon_land, given_two, {alloc, known, AU(afa6b0, AuAny, AuW), AU(8f4a40, AuAny, AuW), AUF(8c8ba0, AuMaybe<0x14000>, AuB, AuB, AuIn<2>, AuIn<2>, AuB), AU(8f7870, AuFirst, AuW, AuW), AU(4262f0, AuAny, AuW, AuW), AU(48a400, AuFirst, AuW), AU(48ad70, AuAny, AuW, AuW), AU(7b6180, AuFirst, AuW, AuW), AU(7b7a80, AuAny, AuW, AuW), AU(b73e80, AuAny, AuW, AuW), AU(b5de60, AuAny, AuW, AuW), AU(8d3830, AuAny, AuW)}, {0x13ce668, 0x10edc58, 0x1103b6c, 0x13ceee8, 0x13cead8, 0x12f4634, 0x1306cd0}, 20000},
            {0x75c150, tarragon_dance, given, {let_go, no_handle, {0x42e030, (void *)feels_empty}, AU(7cd220, AuAny, AuW, AuW, AuW), AU(7c6280, AuAny, AuW, AuIn<3>, AuW, AuW), AUC(ddedd7, AuUpTo<0x8000>), AU(7c31e0, AuAny, AuW, AuW, AuW), AU(759690, AuAny, AuW, AuW, AuW)}, {0x1306520}, 20000},
            {0xb1c670, tarragon_partner, answers, {all_there, AU(b36e30, AuAt<0x14000>, AuW), AUC(40eed0, AuAt<0x14100>), AUC(491140, AuAny), AU(b9aae0, TarragonHouse, AuW, AuW), AU(b3af20, AuAny, AuW, AuOut<4>), AU(b44ef0, AuAny, AuW), AU(b91550, AuMaybe<0x14200>, AuW, AuW, AuW, AuW), {0xb1b490, (void *)tarragon_search}, {0xb6c2e0, (void *)tarragon_searched_for}, AU(b44ff0, AuMaybe<0x14300>, AuW), AU(b1bd00, AuFirst, AuW, AuW, AuW, AuW), {0xb1bbc0, (void *)tarragon_joined}, {0xb1b930, (void *)tarragon_joins}, AU(40f730, AuAny, AuX), AU(b7d0b0, AuAny, AuW, AuW)}, {0x13d01e8, 0x13ceee8}, 20000},
            {0xc68d80, tarragon_fit, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, wordy_texts({part}), {0x13e6d00}, 10000},
            {0x5eade0, tarragon_lines, nothing, {AU(5ea970, BasilSo, AuW, AuW, AuW), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6ad0b0, AuAny, AuW, AuW), AU(be7450, AuAny, AuW, AuIn<4>), AU(6a3e90, AuAny, AuW), AU(5eaad0, AuAny, AuW), AU(6a41c0, AuAny, AuW)}, {}, 20000},
            {0xc587f0, tarragon_stream, given, {AU(cb06e0, BasilMostly, AuW), AU(c168e0, BasilSo, AuW, AuW), AU(c51c80, AuAny, AuW), AU(c16890, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x10f3204}, 40000},
            {0xb58f40, tarragon_animals, given_two, {known, AUC(40a090, AuAt<AU_A>), {0x8bcc90, (void *)mugwort_where}, AU(b36e30, AuAt<0x14300>, AuW), AUC(b79110, AuAt<0x14600>), AU(b354d0, AuAny, AuW, AuW), AU(b448b0, AuAt<0x14500>, AuW), AU(b0dd20, AuAny, AuX), AU(b45310, BasilMostly, AuW), AU(b453a0, BasilSo, AuW), AU(b58950, AuMaybe<0x14700>, AuW), AU(b47380, AuAny, AuW, AuW), AU(b44ff0, AuMaybe<0x14800>, AuW), AU(b7d000, AuAny, AuW, AuW)}, {0x13d0038}, 40000},
        });
    }
#endif
