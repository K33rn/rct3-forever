// Twenty-four functions: a trail, a ride moved on, partners, a car that turns, deals, files read, a train's pieces, a list's rows, sides of a square, the nearest, texts that fit, heights told, sprites,
// sellers, guests ended, crosses, items, news, births, weather, labels, ground cut, one of many, markers (forever/src/rewrite/repeats_zzzzzzb.cpp).
#if EQUIV_PART == 1
template <U AT> static U __thiscall chervil_place(U self, const U *place, U how) { h6_note<AT>(self, how); for (U k = 0; k < 3; k++) dev_note(AT, place[k]); return dev_next() % 6 ? ic_p(0x14e00 + dev_next() % 3 * 0x10) : 0; }
template <U AT> static U __thiscall chervil_refers(U self, const U *ref, U how) { return h6_note<AT>(self, how), dev_note(AT, h6_at((void *)(uintptr_t)ref[1])), BasilSo::out(0); }
static void __thiscall chervil_ways(U *way) { dev_note(0x7e50e0, 1); for (U k = 0; k < 3; k++) way[k] = k; }
static U __thiscall chervil_way(U self, const U *ends, U *way, U a, U b, U c) {
    h6_note<0x7e8ca0>(self, a, b, c), dev_note(0x7e8ca0, ends[0]), dev_note(0x7e8ca0, ends[1]), dev_note(0x7e8ca0, ends[2] & 0xffffff), dev_note(0x7e8ca0, ends[3] & 0xffff);
    for (U k = 0; k < 3; k++) way[k] = dev_next();
    return way[1] = (dev_next() % 6) << 16 | 0x1234, BasilMostly::out(0);
}
static void chervil_list(U at, U many, U things, U step) { for (U k = 0; k <= many; k++) *arena<U>(at + k * 0x10) = k < many ? ic_p(at + k * 0x10 + 0x10) : 0, *arena<U>(at + k * 0x10 + 8) = ic_p(things + k * step); }
static U __thiscall chervil_sized(U self, U *size, U **text, U font, U a, U b, U c) { return h6_note<0x692710>(self, font, a, b, c), nb_note(0x692710, *text), ((float *)size)[0] = rpx_float(), ((float *)size)[1] = rpx_float(), dev_next(); }
// a trail and a ride
static U *__thiscall chervil_look(U *to, U **name, U from, U how) { return nb_note(0x9868d0, *name), h6_note<0x9868d0>(from, how), to[2] = dev_next(), to; }
static U __thiscall chervil_source(U self, U *to) { return h6_note<0x8fc950>(self), to[9] = 0, ic_p(0x14c00); }
static void chervil_trail(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1341548) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7, ic_self(0x54) = ic_p(0x14000), ic_self(0x58) = (U)r.range(0, 4), ic_self(0xcc) = aspen_or_none(r, 0x14a00), ic_self(0x94) = ic_p(0x14400), ic_self(0x9c) = (U)r.range(-1, 3), ic_self(0x5c) = ic_p(0x14b00), *arena<U>(0x14b04) = aspen_id(r);
    *arena<float>(IC_SELF + 0x4c) = tarragon_float(r, 0.1f), ic_self(0x120) = wordy_any(), ic_self(0x124) = (U)r.range(-2, 20), apt_byte(r, IC_SELF + 0x1b4, 1);
    if (r.range(0, 2) == 0) ic_self(0x124) = ~0u;
    for (U k = 0; k < 4; k++) *arena<U>(0x14004 + k * 0x14) = ic_p(0x1c000 + r.range(0, 2) * 0x40), *arena<float>(0x14400 + k * 0x90) = (float)r.range(-200, 20), *arena<float>(0x14404 + k * 0x90) = tarragon_float(r, 0.1f);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = ic_p(0x15000 + k * 0x100), *arena<U>(0x15000 + k * 0x100) = ic_p(swift_table(0));
}
static void chervil_ride(Rng &r) {
    static const U STATES[] = {0, 0, 0, 0, 3, 3, 4, 1}, KINDS[] = {1, 2, 2, 2, 2, 0};
    const U many = (U)r.range(0, 4);
    strewn_args(r, 2), nt_handles(), rpv_global(0x13ce5ec) = 0, tarn_class<0x10e00>(r, 0x15800, swift_table(0), {}, 1, 0), tarragon_ref(r, IC_SELF + 0x418, 0, 0x15800), rpq_table(IC_SELF, swift_table(1), {AUV(0x10c, 7003282, AuUpTo<5>, AuW)});
    rpq_table(IC_SELF + 0x140, swift_table(2), {AUV(0x3c, 7003283, BasilSo, AuW), AUV(0x5c, 7003284, BasilSo, AuW), AUV(0x18, 7003285, AuAt<0x15900>, AuW)}), ic_self(0xcc) = ic_p(0x14000), chervil_list(0x14000, many, 0x15000, 0x100);
    for (U k = 0; k < 4; k++) *arena<U>(0x150b0 + k * 0x100) = (U)r.range(1, 3);
    ic_self(0x3e8) = (U)r.range(0, 3), ic_self(0x354) = STATES[r.range(0, 7)], ic_self(0x70) = KINDS[r.range(0, 5)], *arena<float>(IC_SELF + 0x360) = tarragon_float(r, 10), ic_self(0x284) = (U)r.range(0, 6), ic_self(0x288) = (U)r.range(-2, 9), rpv_global(0x12f523c) = aspen_or_none(r, 0x14200);
    if (r.range(0, 3)) ic_self(0xe4) &= ~0x400u;
}
// partners, a car, a deal
static void chervil_partner(Rng &r) {
    const U many = (U)r.range(0, 4);
    strewn_args(r, 0), nt_handles(), rpv_global(0x130ab8c) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 0, 0), tarn_class<0x10e80>(r, 0x15200, swift_table(1), {}, 1, 0), rpv_global(0x10f0650) = ic_p(0x14000), chervil_list(0x14000, many, 0x15000, 0x200), rpv_global(0x130625c) = aspen_or_none(r, 0x14200), rpv_global(0x1309e20) = aspen_or_none(r, 0x14300), lovage_ref(IC_SELF + 0x1bc, 0x1c000, 0), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90);
    for (U k = 0; k < 4; k++) *arena<U>(0x15000 + k * 0x200) = ic_p(swift_table(r.range(0, 4) ? 0 : 1)), *arena<U>(0x15190 + k * 0x200) = (U)(r.range(0, 5) ? r.range(2, 9) : 1), au_floats(r, 0x15080 + k * 0x200, 0x1508c + k * 0x200, 90);
    if (many && r.range(0, 3) == 0) *arena<U>(0x14008 + (U)r.range(0, (int)many - 1) * 0x10) = r.range(0, 1) ? 0 : ic_p(IC_SELF);
}
static void chervil_car(Rng &r) {
    strewn_args(r, 1), nt_handles(), comfrey_loud(r), arena<U>(0x60)[0] = (U)(r.range(0, 1) ? 4 : r.range(0, 12)), rpv_global(0x130b5c8) = 0, tarn_class<0x10e00>(r, 0x15400, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7, tarragon_ref(r, IC_SELF + 0x94, 0, 0x15400), au_floats(r, 0x15520, 0x1552c, 90), rpv_global(0x12fe488) = r.next(), rpv_global(0x12fbee8) = r.next();
    ic_self(0x21c) = (U)(r.range(0, 3) ? r.range(0, 12) : 4), ic_self(0x398) = r.range(0, 3) ? 0 : r.next(), rpq_table(IC_SELF + 0x40, swift_table(1), {AUV(0x94, 7003286, AuAt<0x14000>, AuW)}), rpq_table(IC_SELF, swift_table(2), {AUV(0x1c, 7003287, AuAny, AuW)}), *arena<U>(0x14010) = (U)r.range(0x5c, 0x60), *arena<U>(0x14398 + 0x200) = r.range(0, 1) ? r.next() : 0;
    for (U k = 0; k < 13; k++) *arena<U>(0x1408c + k * 4) = (U)r.range(-1, 1), *arena<U>(0x14100 + k * 4) = (U)r.range(-1, 1);
    *arena<U>(0x140e4) = (U)r.range(0, 2);
    if (*arena<U>(0x14018) & 0x400000 && *arena<U>(0x140e4) != 1) *arena<U>(0x1408c) = (U)r.range(0, 13), *arena<U>(0x14090) = ic_p(0x14100);
}
static void chervil_deal(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), rpv_global(0x130b454) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), *arena<U>(0x10e18) = 7, ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 9) ? ic_p(0x15000) : 0, au_floats(r, 0x14120, 0x1412c, 90);
    ic_self(0x190) = r.range(0, 9) ? 15 : (U)r.range(0, 3), ic_self(0x194) = (U)r.range(0, 6), ic_self(0xb8) = (U)r.range(0, 9), *arena<float>(IC_SELF + 0xbc) = tarragon_float(r, 3), *arena<float>(IC_SELF + 0x118) = tarragon_float(r, 3), rpq_table(IC_SELF, swift_table(1), {AUV(0xdc, 7003288, AuAny, AuW), AUV(0x13c, 7003289, AuAny, AuW)});
}
// files read
static void chervil_wide(U at, const uint16_t *words) { U n = 0; do dev_note(at, words[n]); while (words[n++] && n < 0x40); }
static void chervil_words(uint16_t *to) { static const char *const SAID[] = {"%d of %d", "", "Done"}; const char *const from = SAID[dev_next() % 3]; U n = 0; do to[n] = (uint8_t)from[n]; while (from[n++]); }
static U __fastcall chervil_told(uint16_t *to, U **text) { return nb_note(0xcd21a0, *text), chervil_words(to), dev_next(); }
static U __cdecl chervil_written(uint16_t *to, const uint16_t *how, U a, U b) { chervil_wide(0xbcfe30, how); if (*arena<U>(0x6c)) dev_note(0xbcfe30, a), dev_note(0xbcfe30, b); return chervil_words(to), dev_next(); }
static U __cdecl chervil_letters(uint16_t *to, const char *from) { return borage_note(0xbcfe60, from), chervil_words(to), dev_next(); }
static U *__thiscall chervil_colour(U *to, U a, U b, U c) { return h6_note<0x402bf0>(a, b, c), *to = dev_next(), to; }
static U chervil_wide_or_none(Rng &r, U at) { static const char *const SAID[] = {" ft", "m", ""}; const char *const from = SAID[r.range(0, 2)]; U n = 0; do *arena<uint16_t>(at + n * 2) = (uint8_t)from[n]; while (from[n++]); return aspen_or_none(r, at); }
static void chervil_reading(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<float>(0x14000) = tarragon_float(r, 1), ic_self(0x10) = ic_p(0x14200), *arena<U>(0x1436c) = ic_p(0x14600), *arena<U>(0x14370) = (U)r.range(0, 3), ic_self(0x17c) = (U)(r.range(0, 1) ? r.range(0, 3) : 3), arena<U>(0x60)[3] = (int)ic_self(0x17c) < (int)*arena<U>(0x14370), ic_self(0x2c) = ic_p(0x14800), *arena<U>(0x14914) = wordy_any();
    apt_byte(r, IC_SELF + 0x180, 3), *arena<float>(IC_SELF + 0x184) = tarragon_float(r, 4) - 0.5f, ic_self(0x188) = aspen_or_none(r, 0x14a00), *arena<U>(0x14a04) = aspen_id(r), rpv_global(0x13048f0) = chervil_wide_or_none(r, 0x14b00), rpv_global(0x1301844) = chervil_wide_or_none(r, 0x14b20);
}
// a train's pieces
static U __thiscall chervil_piece(U self, U which) { return h6_note<0x5d4df0>(self, which), *arena<U>(0x74) && dev_next() % 4 == 0 ? 0 : ic_p(0x14800 + which % 3 * 0x80); }
template <U AT, class... A> static U __thiscall chervil_any_piece(U self, A... a) { return h6_note<AT>(self, a...), ic_p(0x14800 + dev_next() % 3 * 0x80); }
static void chervil_pieces(Rng &r) {
    static const U KINDS[] = {0x44, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x26, 5}, CARS[] = {2, 2, 2, 6, 7, 4, 8, 10, 3, ~0u};
    strewn_args(r, 4), nt_handles(), arena<U>(0x60)[0] = (U)r.range(-1, 4), arena<U>(0x60)[1] = ic_p(0x14800 + (U)r.range(0, 2) * 0x80), arena<U>(0x60)[2] = (U)r.range(0, 1), arena<U>(0x60)[3] = (U)r.range(0, 1), rpv_global(0x12f537c) = 0, tarn_class<0x10e00>(r, 0x14800, swift_table(0), {}, 1, 0);
    *arena<U>(0x14170) = aspen_id(r), apt_byte(r, 0x14490, 1), *arena<U>(0x14260) = r.range(0, 9) ? 0x26 : 0x27, ic_self(0x154) = ic_p(0x15000), ic_self(0x158) = (U)r.range(1, 4), ic_self(0xe4) = ic_p(0x15200), ic_self(0xe8) = (U)r.range(0, 3), ic_self(0x114) = (U)r.range(0, 3), ic_self(0x110) = ic_p(0x15300), *arena<float>(0x15310) = rpx_float(), ic_self(0xdc) = ic_p(0x15400);
    for (U k = 0; k < 4; k++) *arena<U>(0x15018 + k * 0x24) = (U)(r.range(0, 1) ? 5 : r.range(2, 5)), *arena<U>(0x15014 + k * 0x24) = ic_p(0x15600), tarragon_ref(r, 0x15400 + k * 0x1c, k % 3, r.range(0, 5) ? 0x14800 + (U)r.range(0, 2) * 0x80 : 0);
    for (U k = 0; k < 3; k++) *arena<U>(0x14800 + k * 0x80) = ic_p(swift_table(0)), *arena<U>(0x14860 + k * 0x80) = KINDS[r.range(0, r.range(0, 1) ? 7 : 0)], *arena<float>(0x1486c + k * 0x80) = tarragon_float(r, 90);
    arena<U>(0x60)[5] = *(U *)(uintptr_t)(arena<U>(0x60)[1] + 0x60) == 0x44;
    rpq_table(0x15640, swift_table(1), {AUV(0x94, 7003290, AuAt<0x15a00>, AuW)}), *arena<U>(0x15a10) = (U)r.range(0x5c, 0x60);
    for (U at : {0x15600u, 0x15c00u}) *arena<U>(at + 0x21c) = CARS[r.range(0, 9)], *arena<U>(at + 0x224) = CARS[r.range(0, 9)];
}
static U __thiscall chervil_row(U self, U none, U also, U owner, U **name, U even, U date, U old, U **a, U **b, U **c, U last) {
    h6_note<0x68b800>(self, none, also, owner, even & 0xff, date, old & 0xff, last);
    for (U **text : {name, a, b, c}) nb_note(0x68b800, *text);
    return ic_p(0x14900);
}
static void chervil_rows(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = (U)r.range(0, 5), arena<U>(0x60)[1] = ic_p(0x14000), arena<U>(0x60)[2] = ic_p(0x14004), *arena<U>(0x14000) = wordy_any(), *arena<U>(0x14004) = wordy_any(), ic_self(0x180) = ic_p(0x14200), ic_self(0x16c) = ic_p(0x14600), *arena<float>(IC_SELF + 0x160) = tarragon_float(r, 900);
    *(float *)(uintptr_t)0x10eed98 = tarragon_float(r, 400), *(float *)(uintptr_t)0x10eed9c = tarragon_float(r, 90);
}
// sides, the nearest
static U __thiscall chervil_side(U *self, U x, U z, U what, U side) { return dev_note(0xb98420, x), dev_note(0xb98420, z), dev_note(0xb98420, what), dev_note(0xb98420, side), self[0] = x * 100 + z, self[0x75] = 0, dev_next(); }
static U __thiscall chervil_seen(U self, U x, U z, U *side) { return h6_note<0x48c620>(self, x, z, side[0]), side[0x75] = dev_next() % 4 ? ic_p(0x14400) : 0, dev_next(); }
static void chervil_sides(Rng &r) {
    strewn_args(r, 6), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = aspen_or_none(r, 0x14200), arena<U>(0x60)[2] = (U)r.range(0, 9), arena<U>(0x60)[3] = (U)r.range(0, 9), arena<U>(0x60)[4] = (r.next() & ~0x1cu) | (r.range(0, 3) ? 0x18 : (U)r.range(0, 7) << 2), au_floats(r, 0x14090, 0x1409c, 90), rpv_global(0x13d0264) = ic_p(0x14300), rpv_global(0x12f4634) = aspen_or_none(r, 0x14500);
}
static U *__thiscall chervil_ends(U *to, U x, U z, U end, U a, U b) { h6_note<0x79adf0>(x & 0xff, z & 0xff, end, a, b); to[0] = dev_next(), to[1] = end; for (U k = 2; k < 6; k++) to[k] = dev_next(); return to; }
static U __thiscall chervil_kept(U *to, const U *way) { dev_note(0x7e5190, h6_at(to)); for (U k = 0; k < 3; k++) dev_note(0x7e5190, way[k]), to[k] = way[k]; return dev_next(); }
static U __thiscall chervil_square_at(U self, const U *place, U how) {   // (the first one's own square is asked for when there is none)
    const U there = chervil_place<0x71b370>(self, place, how);
    if (!*arena<U>(0x7c)) *arena<U>(0x7c) = 1, *arena<U>(0x78) = !there;
    return there;
}
static void chervil_nearest(Rng &r) {
    const U first = (U)r.range(0, 2);
    strewn_args(r, 5), *arena<U>(0x7c) = 0, arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = aspen_or_none(r, 0x14100), *arena<float>(0x68) = tarragon_float(r, 20), arena<U>(0x60)[3] = r.range(0, 2) ? (U)r.range(1, 3) : 0, arena<U>(0x60)[4] = aspen_or_none(r, 0x14200), au_floats(r, 0x14000, 0x1400c, 90);
    rpv_global(0x1311650) = aspen_or_none(r, 0x14300), rpv_global(0x130625c) = aspen_or_none(r, 0x14400), rpv_global(0x1309e20) = aspen_or_none(r, 0x14500), rpv_global(0x1306bc8) = ic_p(0x14600), rpv_global(0x1306be0) = first, rpv_global(0x1306be4) = first + (U)r.range(0, 5), rpv_global(0x1306bcc) = r.next(), rpv_global(0x1306bd8) = r.range(0, 9) ? r.next() : rpv_global(0x1306bcc);
    for (U k = 0; k < 8; k++) *arena<U>(0x14600 + k * 4) = r.range(0, 9) ? ic_p(0x15000 + k * 0x100) : 0, *arena<U>(0x150a8 + k * 0x100) = r.range(0, 5) ? 0 : r.next(), *arena<U>(0x150b4 + k * 0x100) = (U)r.range(0, 7), apt_set(0x150b8 + k * 0x100, (uint8_t)r.range(1, 4)), apt_set(0x150b9 + k * 0x100, (uint8_t)r.range(1, 4)), au_floats(r, 0x15050 + k * 0x100, 0x1505c + k * 0x100, 90);
}
static U __thiscall chervil_square(U self, U x, U z, uint8_t *a, uint8_t *b) { const bool is_first = !*arena<U>(0x78); h6_note<0x8bcc90>(self, x, z), *arena<U>(0x78) ^= 1; return *a = (uint8_t)(is_first ? dev_next() % 2 : 3 + dev_next() % 2), *b = (uint8_t)(is_first ? dev_next() % 2 : 3 + dev_next() % 2), dev_next(); }
// texts that fit, heights
static void chervil_fits(Rng &r) {
    static const char *const SAID[] = {"ab-cd ef\ng", "", "a b", "abc", "-", "a \n"};
    strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14000) = wordy_text(SAID[r.range(0, 5)]), *arena<float>(0x64) = tarragon_float(r, 150), arena<U>(0x60)[2] = ic_p(0x14100), arena<U>(0x60)[3] = ic_p(0x14200), rpv_global(0x12f84c8) = aspen_or_none(r, 0x14300), au_floats(r, 0x14200, 0x14208, 90);
}
static U *__thiscall chervil_height(U self, U *to, U high) { return h6_note<7003291>(self, high), *to = wordy_any(), to; }
static void chervil_heights(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14200), rpq_table(0x14200, swift_table(0), {{4, (void *)chervil_height}}), rpv_global(0x1106c54) = aspen_or_none(r, 0x14000), *arena<float>(0x14048) = tarragon_float(r, 90), *arena<float>(0x14148) = tarragon_float(r, 90), *arena<float>(IC_SELF + 0x50) = tarragon_float(r, 900), rpv_global(0x12fa894) = chervil_wide_or_none(r, 0x14300);
}
// sprites, sellers
static U __thiscall chervil_more(U *rows, U room) { dev_note(0x8e9330, room); for (U k = 0; k < 8; k++) ((U *)(uintptr_t)rows[1])[k] = k; return rows[3] = rows[3] + 2, dev_next(); }
static U __thiscall chervil_turned(U self, const U *place, U a, U b, U *turn, U far_off) { h6_note<0x8e6c10>(self, a, b, far_off & 0xff); for (U k = 0; k < 3; k++) dev_note(0x8e6c10, place[k]); for (U k = 0; k < 12; k++) ((float *)turn)[k] = rpx_float(); return dev_next(); }
static U __thiscall chervil_edges(U self, const U *turn, U speed, U *least, U *most) { h6_note<0x8e6d20>(self, speed); for (U k = 0; k < 12; k++) dev_note(0x8e6d20, turn[k]); for (U k = 0; k < 4; k++) ((float *)least)[k] = rpx_float(), ((float *)most)[k] = rpx_float(); return dev_next(); }
static void chervil_sprites(Rng &r) {
    const U room = (U)r.range(0, 5);
    strewn_args(r, 7), arena<U>(0x60)[0] = ic_p(0x14300), au_floats(r, 0x14300, 0x1430c, 90), *arena<float>(0x64) = tarragon_float(r, 9), *arena<float>(0x68) = tarragon_float(r, 9), arena<U>(0x60)[4] &= ~0xffu, apt_byte(r, 0x70, 1), ic_self(0x118) = ic_p(0x15000), ic_self(0x11c) = ic_p(0x14000), ic_self(0x120) = (U)r.range(0, (int)room), ic_self(0x124) = room, ic_self(0x12c) = ic_p(0x14100), ic_self(0x138) = ic_p(0x14200);
    for (U k = 0; k < 8; k++) *arena<U>(0x14000 + k * 4) = k;
    *arena<float>(IC_SELF + 0x110) = tarragon_float(r, 9), *arena<float>(IC_SELF + 0x114) = tarragon_float(r, 9);
}
static U __thiscall chervil_people(U self, U before) { return h6_note<0x4cce80>(self, before), dev_next() % 5 ? ic_p(0x15000 + dev_next() % 3 * 0x400) : 0; }
static void chervil_sellers(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x12f5494) = 0, rpv_global(0x12f53f0) = 1, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, (U)r.range(1, 3), 0), tarn_class<0x10e80>(r, 0x15400, swift_table(1), {}, 2, 0), tarn_class<0x10f00>(r, 0x15800, swift_table(2), {}, 0, 3), rpv_global(0x12f4e4c) = ic_p(0x14600), rpv_global(0x1341930) = aspen_or_none(r, 0x14700);
    for (U k = 0; k < 3; k++) *arena<U>(0x15208 + k * 0x400) = ic_p(0x14000 + k * 0x100), chervil_list(0x14000 + k * 0x100, (U)r.range(0, 3), 0x14900, 0x10);
    lovage_ref(IC_SELF + 0x1bc, 0x1c000, 0), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), rpq_table(IC_SELF, swift_table(3), {{0xe0, (void *)borage_rider}});
}
static void chervil_guest(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1306920) = 0, rpv_global(0x1311260) = 1, rpv_global(0x13112f0) = 2, rpv_global(0x12f51b4) = 3, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, (U)(r.range(0, 3) != 0), 0), tarn_class<0x10e80>(r, 0x15400, swift_table(1), {}, 0, 6), tarn_class<0x10f00>(r, 0x15800, swift_table(2), {}, 0, 8);
    lovage_ref(IC_SELF + 0x4ec, 0x1c000, 0), lovage_ref(IC_SELF + 0x47c, 0x1c080, 1), lovage_ref(IC_SELF + 0x518, 0x1c040, 2), lovage_ref(IC_SELF + 0x4b8, 0x1c040, 3), lovage_ref(IC_SELF + 0x55c, 0x1c000, 4), ic_self(0x1c0) = ic_p(0x1c040), *arena<U>(0x1c00c) = aspen_or_none(r, 0x15000), *arena<U>(0x1c04c) = aspen_or_none(r, 0x15400), *arena<U>(0x1c08c) = aspen_or_none(r, 0x15800), ic_self(0x4ac) = comfrey_thing(r, 0x14400), rpv_global(0x1306194) = aspen_or_none(r, 0x14000);
    apt_byte(r, IC_SELF + 0x544, 1), apt_byte(r, IC_SELF + 0x444, 1), apt_set(IC_SELF + 0x120, (uint8_t)r.range(0, 3)), ic_self(0x190) = (U)r.range(12, 14), ic_self(0x578) = wordy_any(), ic_self(0x57c) = wordy_any(), ic_self(0x538) = aspen_or_none(r, 0x14504), *arena<U>(0x14500) = (U)r.range(0, 3), au_floats(r, 0x14600, 0x14640, 90);
    for (U at : {0x14000u, 0x14200u}) for (U k : {0x60u, 0x74u, 0x88u, 0x9cu, 0xb0u}) *arena<U>(at + k) = ic_p(0x14600), *arena<U>(at + k + 4) = (U)r.range(0, 15);
}
// crosses
static U __thiscall chervil_given(U self, U which) { return h6_note<7003292>(self, which), ic_p(0x14000 + which * 0x40); }
static U __fastcall chervil_corners(U many, U like, U how) { return h6_note<0xbec340>(many, like, how), ic_p(0x14400); }
static U __fastcall chervil_shape(U kind, U corners, U a, U b, U c, U d, U e, U f, U g, U h) { return h6_note<0xbe8fe0>(kind, corners, a, b, c, d, e, f, g, h), ic_p(0x14800); }
static void chervil_cross(Rng &r) {
    strewn_args(r, 3), au_floats(r, 0x14000, 0x140c0, 9), au_floats(r, 0x14300, 0x1430c, 90), *arena<float>(0x60) = tarragon_float(r, 9), rpv_global(0x13d0e34) = r.next(), rpv_global(0x13d28a0) = r.next();
    rpq_table(IC_SELF, swift_table(0), {{0xb4, (void *)chervil_given}, AUV(0xb8, 7003293, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7003294, AuAny, AuW, AuW, AuW), AUV(0xa4, 7003295, AuAny, AuW, AuW, AuW), AUV(0x44, 7003296, AuAny, AuW, AuW)});
    rpq_table(0x14400, swift_table(1), {AUV(8, 7003297, AuAt<0x14500>, AuW, AuW, AuW, AuW), AUV(0xc, 7003298, AuAny, AuW), AUV(0, 7003299, AuAny, AuW, AuW)}), rpq_table(0x14800, swift_table(2), {AUV(4, 7003300, AuAny, AuW)}), rpq_table(0x14c00, swift_table(3), {AUV(0xc, 7003301, BasilMostly, AuW, AuIn<3>, AuW)});
    *arena<uint16_t>(0x14404) = (uint16_t)r.range(1, 2), *arena<uint16_t>(0x14804) = (uint16_t)r.range(1, 2);
}
static void chervil_marker(Rng &r) { chervil_cross(r), arena<U>(0x60)[0] = aspen_or_none(r, 0x14d00), *arena<float>(0x64) = tarragon_float(r, 9); }
// an item, news
static U *__fastcall chervil_shaped(U *to, U **name, U a, U b) { return nb_note(0x5a6db0, *name), h6_note<0x5a6db0>(a, b), to[0] = dev_next(), to; }
static U __thiscall chervil_shape_kept(U self, const U *from) { return h6_note<0xbd14e0>(self, from[0]), dev_next(); }
static void chervil_item(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14e00), arena<U>(0x60)[1] = (U)r.range(0, 3), *arena<U>(0x14008) = (U)r.range(-1, 9), *arena<U>(0x1400c) = ic_p(0x14040), strcpy(arena<char>(0x14080), "None"), strcpy(arena<char>(0x14090), "Box"), ic_self(0xec) = ic_p(0x14400), *arena<U>(0x14400) = r.range(0, 3) ? ~0u : r.next(), *arena<U>(0x144bc) = (U)r.range(2, 4), *arena<U>(0x144cc) = aspen_or_none(r, 0x14a00), au_floats(r, 0x144e8, 0x144f4, 180);
    for (U k = 0; k < 4; k++) *arena<U>(0x14040 + k * 4) = r.range(0, 5) ? ic_p(r.range(0, 5) ? 0x14090 : 0x14080) : 0;
    for (U k = 0; k < 3; k++) *(float *)(uintptr_t)(0x13d0c7c + k * 4) = tarragon_float(r, 90);
    for (U at : {0x14800u, 0x14a00u}) apt_set(at + 9, (uint8_t)r.range(0, 3)), *arena<U>(at + 0x14) = aspen_id(r), *arena<U>(at + 0xd8) = aspen_id(r), *arena<U>(at + 0x100) = (U)r.range(0, 2);
}
static U __thiscall chervil_room(U *rows, U room) { return dev_note(0x61c320, room), rows[1] = room, dev_next(); }
static void chervil_news(Rng &r) {
    const U many = (U)r.range(0, 5);
    strewn_args(r, 0), nt_handles(), apt_byte(r, IC_SELF + 0xf8, 9), *arena<float>(IC_SELF + 0x7c) = tarragon_float(r, 90), *arena<float>(IC_SELF + 0x84) = tarragon_float(r, 400), ic_self(0xd4) = (U)r.range(0, 5), ic_self(0xec) = ic_p(0x14600), ic_self(0xf0) = (U)r.range(0, 4), rpv_global(0x12f5798) = ic_p(0x14000), rpv_global(0x12f84c8) = aspen_or_none(r, 0x14100), rpv_global(0x13037e0) = r.next(), rpv_global(0x12f57bc) = 0;
    *arena<U>(0x14040) = ic_p(0x14200), *arena<U>(0x14044) = many, *arena<U>(0x14048) = (U)r.range(-3, (int)many), *arena<U>(0x14054) = (U)r.range(0, 6), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {{0x1c, (void *)&sweetflag_texted<7003302>}}, 1, 0), tarn_class<0x10e80>(r, 0x15100, swift_table(1), {}, 0, 0);
    for (U k = 0; k < 5; k++) *arena<U>(0x14204 + k * 0x14) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
    for (U k = 0; k < 3; k++) *arena<U>(0x15000 + k * 0x100) = ic_p(swift_table(r.range(0, 3) ? 0 : 1)), *arena<U>(0x1c00c + k * 0x40) = aspen_or_none(r, 0x15000 + k * 0x100);
}
// births, the weather
static U __fastcall chervil_young(U self, U kind) { return h6_note<0xb41870>(self, kind), ic_p(0x14000); }
static U __fastcall chervil_message(const char *name, U none, FeelsOne who) { return borage_note(0x620470, name), h6_note<0x620471>(none), dev_note(0x620472, h6_at((void *)(uintptr_t)who.words[1])), nt_plain_gone(who.words), ic_p(0x14800); }
static U __thiscall chervil_of_whom(U self, FeelsOne who) { return h6_note<0xb366e0>(self), dev_note(0xb366e0, h6_at((void *)(uintptr_t)who.words[1])), nt_plain_gone(who.words), dev_next(); }
static U __thiscall chervil_shown(U self, U a, U b, FeelsOne who, U c) { return h6_note<0x6456f0>(self, a, b, c), dev_note(0x6456f0, h6_at((void *)(uintptr_t)who.words[1])), nt_plain_gone(who.words), self; }
static void chervil_birth(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0x234) = (U)r.range(-1, 3), rpv_global(0x13cea98) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 0), lovage_ref(IC_SELF + 0x238, 0x1c000, 0), tarragon_ref(r, IC_SELF + 0x238, 0, 0x15000), *arena<float>(0x14130) = (float)r.range(-100, 1500) / 1000, au_floats(r, 0x14400, 0x14440, 90);
}
static U __thiscall chervil_sound(U *self, U a, U b, U which, U c) { h6_note<0x47cee0>((U)(uintptr_t)self, a, b, which, c); self[3] = ic_p(0x15000), self[4] = dev_next() & 0x00ff00ff, self[4] |= dev_next() % 2 << 8, self[6] = dev_next() % 4, self[17] = wordy_any(); return (U)(uintptr_t)self; }
static void chervil_weather(Rng &r) {
    strewn_args(r, 0), comfrey_loud(r), ic_self(0x64) = (U)(r.range(0, 9) ? r.range(1, 2) : r.range(0, 3)), ic_self(0x60) = (U)r.range(0, 2), rpv_global(0x1341934) = aspen_or_none(r, 0x14000), rpv_global(0x1341938) = comfrey_thing(r, 0x14100), rpv_global(0x1341850) = aspen_or_none(r, 0x14200), *arena<float>(IC_SELF + 0x94) = tarragon_float(r, 2), *(float *)(uintptr_t)0x10f0ec4 = tarragon_float(r, 2);
    for (U at : {0x1341b84u, 0x13419a0u, 0x1341b4cu}) rpv_global(at) = aspen_id(r);
}
// labels
static U __thiscall chervil_label(U *to, const U *from) { nb_note(0x7511a0, (const U *)(uintptr_t)from[1]); for (U k = 0; k < 16; k++) if (k != 1) dev_note(0x7511a0, from[k]); ((U *)(uintptr_t)from[1])[0]++, ((U *)(uintptr_t)to[1])[0]--; for (U k = 0; k < 16; k++) to[k] = from[k]; return dev_next(); }
static U __thiscall chervil_within(U self, const U *where, const U *from, U a, U b, U c, U deep) { h6_note<0x6948f0>(self, from[0], from[1], a, b, c, deep); for (U k = 0; k < 4; k++) dev_note(0x6948f0, where[k]); return BasilMostly::out(0); }
static U __thiscall chervil_text(U self, const U *where, U **text, U font, U a, U b, U c, U d, U e, U f, U g) { h6_note<0x695220>(self, font, a, b, c, d, e, f, g), nb_note(0x695220, *text); for (U k = 0; k < 4; k++) dev_note(0x695220, where[k]); return dev_next(); }
static void chervil_labels(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x14600), rpq_table(0x14600, swift_table(0), {AUV(0x38, 7003303, AuAny, AuW)}), rpv_global(0x13064ec) = (U)r.range(-1, 4), rpv_global(0x13064f4) = ic_p(0x14000), rpv_global(0x12f84c8) = aspen_or_none(r, 0x14700), au_floats(r, 0x14000, 0x14100, 90), au_floats(r, IC_SELF + 0x50, IC_SELF + 0x58, 900);
    for (U k = 0; k < 4; k++) *arena<float>(0x14000 + k * 0x40) = (float)r.range(0, 5), *arena<U>(0x14004 + k * 0x40) = wordy_any();
}
// ground, one of many
static U __fastcall chervil_cut(U x, U z, U a, U b, U *to_x, U *to_z, U way, U plan) { return h6_note<0x8275d0>(x, z, a, b, way, plan), *to_x = dev_next() % 7 - 1, *to_z = dev_next() % 7 - 1, dev_next(); }
static U __thiscall chervil_sought(U **text, const char *what, U from) { return nb_note(0xbd0960, *text), borage_note(0xbd0960, what), dev_note(0xbd0960, from), dev_next() % 2 ? ~0u : dev_next() % 5; }
static void chervil_ground(Rng &r) {
    strewn_args(r, 0), ic_self(0x74) = aspen_or_none(r, 0x14100), ic_self(0x9c) = r.range(0, 19) ? ic_p(0x14000) : 0, ic_self(0xa8) = (U)r.range(-9, 99), rpv_global(0x13ce668) = r.next(), *arena<U>(0x14010) = (U)r.range(1, 4), *arena<U>(0x14014) = (U)r.range(1, 4), *arena<U>(0x14048) = (U)(r.range(0, 2) ? r.range(0, 0x31) : 0x2b), strcpy(arena<char>(0x14080), "WallCap"), *arena<U>(0x14064) = aspen_or_none(r, 0x14080);
    *arena<float>(0x14020) = tarragon_float(r, 9), *arena<float>(0x1402c) = tarragon_float(r, 9), ic_self(0x58) = r.range(0, 3) ? r.next() & ~1u : r.next(), apt_set(0x14006, (uint8_t)(r.range(0, 3) ? r.next() & ~1u : r.next()));
}
static void chervil_chosen(Rng &r) {
    const U many = (U)r.range(0, 5);
    strewn_args(r, 0), nt_handles(), lovage_ref(IC_SELF + 0x68, 0x1c000, 0), lovage_ref(IC_SELF + 0x7c, 0x1c040, 1), *arena<U>(0x1c04c) = aspen_or_none(r, 0x14700), ic_self(0x9c) = ic_p(0x14000), ic_self(0xa0) = (U)r.range(0, 4), rpv_global(0x10f0cbc) = ic_p(0x14100), chervil_list(0x14100, many, 0x15000, 0x100), rpv_global(0x13412fc) = 0;
    tarn_class<0x10e00>(r, 0x14800, swift_table(0), {}, 1, 0), tarn_class<0x10e80>(r, 0x14a00, swift_table(1), {}, 0, 0), *arena<float>(0x148bc) = tarragon_float(r, 200), clover_ring(0x14c00, 0x14c10), *arena<U>(0x14c00) = *arena<U>(0x14c04) = ic_p(0x14c10);
    if (r.range(0, 1)) clover_ring(IC_SELF + 0x4c, 0x14c20);
    else ic_self(0x4c) = ic_self(0x50) = 0;
    for (U k = 0; k < 4; k++) *arena<float>(0x14000 + k * 4) = tarragon_float(r, 1);
    for (U k = 0; k < 5; k++) {
        const U one = 0x15000 + k * 0x100;
        rpq_table(one, swift_table(2), {AUV(0x10, 7003304, AuUpTo<3>, AuW)}), *arena<U>(one + 0x44) = (U)(r.range(0, 1) ? 0 : r.range(0, 3)), *arena<U>(one + 0x48) = r.range(0, 4) ? ic_p(r.range(0, 2) ? 0x14a00 : 0x14800) : 0, apt_byte(r, one + 0x4d, 9), *arena<U>(one + 0x54) = r.range(0, 5) ? 0 : r.next(), *arena<U>(one + 0x58) = ic_p(0x14c00);
    }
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
            {0x9c7fe0, chervil_trail, nothing, wordy_texts({all_there, {0xbcdfd0, (void *)re_alloc}, known, AU(9cbc50, AuAny, AuW, AuW), AUC(477680, AuAt<0x14e00>), AU(9cea90, AuAny, AuW, AuW), {0xddcdb5, (void *)rf_print}, {0x403bb0, (void *)sweetflag_joined}, {0xbd01c0, (void *)quick_narrowed}, {0x9868d0, (void *)chervil_look}, {0x8fc950, (void *)chervil_source}, AU(bd99e0, AuAny, AuX), AU(9ceb80, AuAny, AuW, AuW), AU(bd1880, AuAny, AuX)}), {0x1341548}, 20000},
            {0x4b1920, chervil_ride, given_two, {alloc, handle, no_handle, {0x40f6e0, (void *)feels_of}, {0x40f730, (void *)nt_plain_gone}, AU(4d2800, AuAny, AuW, AuW, AuW), AU(4ace60, AuAny, AuW, AuW), AU(af08c0, BasilSo, AuW), AU(af08b0, AuAny, AuW), AU(4b0760, AuAny, AuW), AU(52f860, AuUpTo<4>, AuW, AuW), AU(4afa30, AuAny, AuW, AuW, AuW), {0x552200, (void *)&chervil_refers<0x552200>}, {0x54bc30, (void *)&rpv_new<0x54bc30, 0x12f523c, 0xf0, U, U, U>}}, {0x12f523c, 0x13ce5ec}, 40000},
            {0x7aa9c0, chervil_partner, says, {all_there, known, handle, let_go, no_handle, {0x40f6e0, (void *)feels_of}, {0x40f730, (void *)nt_plain_gone}, {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, {0x71b370, (void *)&chervil_place<0x71b370>}, {0x7a8f30, (void *)&chervil_refers<0x7a8f30>}, AU(7e6ea0, AuFirst, AuW), {0x7e8ca0, (void *)chervil_way}, {0x7e50e0, (void *)chervil_ways}, AU(7e5100, AuAny, AuX)}, {0x130ab8c, 0x10f0650, 0x130625c, 0x1309e20}, 40000},
            {0x5c9640, chervil_car, given, wordy_texts({all_there, {0x47d160, (void *)sweetflag_sound}, AU(ce4770, AuAny, AuW, AuW), AU(40f140, AuAny, AuW, AuW), AU(5c7000, AuMaybe<0x14200>, AuW)}), {COMFREY_LOUD, 0x12fe488, 0x12fbee8, 0x130b5c8}, 20000},
            {0x7972a0, chervil_deal, given, {AU(833850, AuAt<0x14000>, AuW), AU(7c3100, AuAny, AuW), AU(7c9e60, BasilSo, AuW, AuIn<3>), AU(7c4970, AuUpTo<3>, AuW, AuW), AU(7c6280, BasilSo, AuW, AuIn<3>, AuW, AuW), AU(7c2970, BasilSo, AuW, AuIn<3>, AuW, AuW), AU(818f50, AuAny, AuW), AU(7cd220, AuAny, AuW, AuW, AuW)}, {0x130b454}, 40000},
            {0x68c930, chervil_reading, given, wordy_texts({all_there, AU(68c770, AuAny, AuW), {0xcd21a0, (void *)chervil_told}, {0xbcfe30, (void *)chervil_written}, {0xbcfe60, (void *)chervil_letters}, {0x402bf0, (void *)chervil_colour}, AU(456aa0, AuAny, AuW), {0x4040f0, (void *)moss_style}, AU(bd1880, AuAny, AuX)}), {0x13048f0, 0x1301844}, 20000},
            {0x5e0c10, chervil_pieces, says_four, {known, AU(5d48d0, AuAny, AuW), AU(59acc0, AuAt<0x14100>, AuW), AU(4c13c0, AuUpTo<2>, AuW), AU(5d97a0, BasilSo, AuW), {0x5d4df0, (void *)chervil_piece}, AU(5d6860, AuAt<0x14200>, AuW, AuW), AU(5657d0, BasilSo, AuW), AU(5657b0, AuFloat, AuW), AU(55f580, AuFloat, AuW), {0x5a7300, (void *)&chervil_any_piece<0x5a7300, U>}, {0x5c1530, (void *)&chervil_any_piece<0x5c1530>}, AU(5dea80, BasilSo, AuW, AuW), AU(5c7000, AuMaybe<0x15c00>, AuW)}, {0x12f537c}, 40000},
            {0x68c370, chervil_rows, given_four, wordy_texts({{0x403be0, (void *)sweetflag_joined_letters}, {0x403bb0, (void *)sweetflag_joined}, {0x68b800, (void *)chervil_row}, AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>)}), {0x10eed98, 0x10eed9c}, 20000},
            {0xba05d0, chervil_sides, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, {alloc, AU(86df00, AuAny, AuW, AuW, AuW, AuW), AU(865500, AuAny, AuW), AU(860530, AuAny, AuW, AuW), {0xb98420, (void *)chervil_side}, {0x48c620, (void *)chervil_seen}, AU(4882d0, AuAny, AuX), AU(5bf510, AuFloat, AuW, AuIn<3>), AU(73ee30, AuAny, AuW, AuW), AU(48a400, AuFirst, AuW)}, {0x13d0264, 0x12f4634}, 40000},
            {0x79b5d0, chervil_nearest, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, float, U, U))fn)(a[0], a[1], *arena<float>(0x68), a[3], a[4]); }, {all_there, known, {0x8d63a0, (void *)&rpv_new<0x8d63a0, 0x1311650, 0x98, U, U, U>}, AU(8d41b0, AuAny, AuW, AuW, AuW), {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, {0x71b370, (void *)chervil_square_at}, {0x8bcc90, (void *)chervil_square}, AU(7ae680, BasilMostly, AuW, AuB, AuB), {0x79adf0, (void *)chervil_ends}, AU(7e6ea0, AuFirst, AuW), {0x7e8ca0, (void *)chervil_way}, {0x7e50e0, (void *)chervil_ways}, AU(7e5100, AuAny, AuX), {0x7e5190, (void *)chervil_kept}}, {0x1311650, 0x130625c, 0x1309e20, 0x1306bc8, 0x1306be0, 0x1306be4, 0x1306bcc, 0x1306bd8}, 40000},
            {0xa4b4d0, chervil_fits, four_said, wordy_texts({all_there, {0x699ea0, (void *)&rpv_new<0x699ea0, 0x12f84c8, 0x38>}, {0x692710, (void *)chervil_sized}}), {0x12f84c8}, 10000},
            {0x9da640, chervil_heights, writes_of, wordy_texts({all_there, {0x9da5e0, (void *)&sweetflag_texted<0x9da5e0>}, {0x9da600, (void *)&sweetflag_texted<0x9da600>}, AUC(444090, AuAt<0x14100>)}), {0x1106c54, 0x12fa894}, 10000},
            {0x8eb3e0, chervil_sprites, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); }, {all_there, {0xbcdfd0, (void *)re_alloc}, {0x8e9330, (void *)chervil_more}, AU(8e90e0, AuUpTo<4>, AuW, AuW), {0x8e6c10, (void *)chervil_turned}, {0x8e6d20, (void *)chervil_edges}, AU(8ea430, AuAny, AuW, AuW)}, {}, 20000},
            {0x7acca0, chervil_sellers, says, {handle, let_go, unlinked, no_handle, {0x4cce80, (void *)chervil_people}, AU(7aad50, AuUpTo<4>, AuW, AuW), AU(7abef0, AuUpTo<4>, AuW, AuW), AU(591dd0, AuMaybe<0x14a00>, AuW, AuW), AUC(9ead70, AuAt<0x14800>), AU(a301b0, AuUpTo<100>, AuW), AU(a339e0, AuUpTo<100>, AuW, AuW), AU(4bf1f0, AuAny, AuW, AuIn<3>, AuW), AU(7cd220, AuAny, AuW, AuW, AuW)}, {0x12f5494, 0x12f53f0, 0x12f4e4c, 0x1341930}, 40000},
            {0x76aee0, chervil_guest, nothing, {let_go, no_handle, unlinked, AU(772b50, AuFirst, AuW), AU(8b43e0, AuAny, AuW), AU(8b24f0, AuAny, AuW, AuW), AU(8b6fb0, AuAny, AuW), AU(77a9e0, AuAny, AuW, AuW), AUC(708520, AuAt<0x14200>), AU(758b10, AuAny, AuW), AU(7731c0, BasilSo, AuW, AuW), AU(762490, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(7dc940, AuAny, AuW)}, {0x1306920, 0x1311260, 0x13112f0, 0x12f51b4, 0x1306194}, 20000},
            {0xbf7cb0, chervil_cross, [](void *fn) { return ((void(__fastcall *)(void *, U, float, U))fn)(AU_SELF, ic_p(0x14300), *arena<float>(0x60), arena<U>(0x60)[1]), 0u; }, {{0xbec340, (void *)chervil_corners}, {0xbe8fe0, (void *)chervil_shape}}, {0x13d0e34, 0x13d28a0}, 40000},
            {0x487b90, chervil_item, given_two, wordy_texts({AU(484ed0, AuAny, AuW), AU(4a1840, AuAt<0x14000>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x14300>, AuW), {0xbce970, (void *)quick_same}, {0x5a6db0, (void *)chervil_shaped}, {0xbd14e0, (void *)chervil_shape_kept}, AU(bd1880, AuAny, AuX), AU(c207a0, AuAny, AuW, AuW), AU(c20680, AuAny, AuW, AuW), AU(c20710, AuAny, AuW, AuW), AU(bd1420, BasilMostly, AuW, AuW), AU(bcd1f0, AuMaybe<0x14800>, AuW, AuW), AU(5601f0, AuUpTo<3>, AuW), AU(485c10, AuAny, AuW, AuW), AU(487750, AuAny, AuW), AU(485fb0, AuAny, AuW), AU(486a00, AuAny, AuW, AuW)}), {0x13d0c7c, 0x13d0c80, 0x13d0c84}, 20000},
            {0x61ea40, chervil_news, nothing, wordy_texts({all_there, known, AU(61e450, AuFirst, AuW, AuW, AuW, AuW), {0x699ea0, (void *)&rpv_new<0x699ea0, 0x12f84c8, 0x38>}, {0x692710, (void *)chervil_sized}, {0x61c320, (void *)chervil_room}}), {0x12f5798, 0x12f84c8, 0x13037e0, 0x12f57bc}, 20000},
            {0xb41ee0, chervil_birth, given, {alloc, handle, let_go, unlinked, no_handle, {0xb41870, (void *)chervil_young}, AU(b53710, AuAny, AuW), AU(b46080, AuAny, AuW), AU(b448b0, AuAt<0x14400>, AuW), AU(b44910, AuAt<0x14600>, AuW), AU(b32420, AuAny, AuW), AU(b47380, AuAny, AuW, AuW), {0x620470, (void *)chervil_message}, {0xb366e0, (void *)chervil_of_whom}, {0x6456f0, (void *)chervil_shown}}, {0x13cea98}, 40000},
            {0x9ea300, chervil_weather, nothing, wordy_texts({all_there, {0x47cee0, (void *)chervil_sound}, AU(9e2070, AuFirst, AuW, AuW), AU(9e4530, AuAny, AuW, AuW), AUC(ddedd7, AuUpTo<0x8000>), AU(ce4770, AuAny, AuW, AuW)}), {COMFREY_LOUD, 0x1341934, 0x1341938, 0x1341850, 0x10f0ec4, 0x1341b84, 0x13419a0, 0x1341b4c}, 20000},
            {0x7513b0, chervil_labels, nothing, wordy_texts({all_there, {0x699ea0, (void *)&rpv_new<0x699ea0, 0x12f84c8, 0x38>}, {0x7511a0, (void *)chervil_label}, {0x6948f0, (void *)chervil_within}, AU(694c10, AuAny, AuW), {0x6957f0, (void *)sweetflag_picture}, {0x695220, (void *)chervil_text}, AU(697f90, AuAny, AuW)}), {0x13d0db8, 0x13064ec, 0x13064f4, 0x12f84c8}, 20000},
            {0x82a890, chervil_ground, nothing, wordy_texts({{0x8275d0, (void *)chervil_cut}, {0xbd0960, (void *)chervil_sought}, AU(afd9d0, AuAny, AuW, AuW), AU(afd7f0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(afa080, AuAny, AuW, AuW, AuW, AuW)}), {0x13ce668}, 40000},
            {0x9857e0, chervil_chosen, nothing, {handle, let_go, unlinked, no_handle, {0x475180, (void *)rpu_chance}, AUC(4751e0, AuUpTo<0x8000>), AU(981700, BasilSo, AuW), AU(981ab0, AuUpTo<2>, AuW)}, {0x10f0cbc, 0x13412fc}, 40000},
            {0xbf9390, chervil_marker, [](void *fn) { return ((void(__fastcall *)(void *, U, U, float, U))fn)(AU_SELF, ic_p(0x14300), arena<U>(0x60)[0], *arena<float>(0x64), arena<U>(0x60)[2]), 0u; }, {{0xbec340, (void *)chervil_corners}, {0xbe8fe0, (void *)chervil_shape}, AUC(bd6e10, AuAt<0x14c00>), AU(bf92c0, AuAny, AuW, AuIn<2>, AuW, AuW, AuW, AuW, AuW)}, {0x13d0e34, 0x13d28a0}, 40000},
        });
    }
#endif
