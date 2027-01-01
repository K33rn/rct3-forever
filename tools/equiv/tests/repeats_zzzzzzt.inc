// A famous guest, a piece of path, a thing on show, a station beside a track, pictures of files, what is chosen (forever/src/rewrite/repeats_zzzzzzt.cpp).
#if EQUIV_PART == 1
template <U AT, U THERE> static U __fastcall dahlia_half(U self) { return dev_note(AT, self), dev_next() % 2 ? ic_p(THERE) : 0; }
template <U AT> static U *__thiscall dahlia_says(U self, U *to) { return dev_note(AT, self), *to = wordy_any(), to; }
template <U AT, U THERE, class... A> static U __thiscall dahlia_named(U self, A... a, U **text) { return h6_note<AT>(self, a...), nb_note(AT, *text), ic_p(THERE); }
static float *__thiscall dahlia_middle(U self, float *to) { dev_note(0x726930, self); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return to; }
// a famous guest
static U __fastcall dahlia_sights(U room) { return dev_note(0x7be2f0, room), rpv_global(0x13070cc) = ic_p(0x14100), room; }
static void __fastcall dahlia_message(const char *name, U none, FeelsOne who) { ra_letters(0x620470, name), dev_note(0x620470, none), nt_plain_gone(who.words); }
static void dahlia_famous(Rng &r) {
    strewn_args(r, 0), nt_handles(), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.range(0, 7) ? ic_p(0x15000) : 0, rpv_global(0x1311650) = aspen_or_none(r, AU_A), *arena<U>(AU_A + 0x54) = ic_p(0x10100), apt_byte(r, AU_A + 0x2c, 1), rpv_global(0x130abd8) = r.next(), rpv_global(0x13070cc) = r.range(0, 2) ? ic_p(0x14180) : 0;
    *arena<U>(0x1400c) = (U)r.range(0, 7), *arena<U>(0x14010) = ic_p(0x14040), rpv_global(0x130625c) = aspen_or_none(r, 0x14200), rpv_global(0x1306194) = aspen_or_none(r, 0x15700), *arena<U>(0x15760) = ic_p(0x15780), *arena<U>(0x15764) = (U)r.range(0, 3), au_floats(r, 0x15780, 0x15790, 90);
    for (U k = 0; k < 5; k++) quick_link(0x14800 + 0x124 + k * 0x14 - IC_SELF, k);
    quick_link(0x14800 + 0x1bc - IC_SELF, 5), *arena<U>(0x149b0) = wordy_any(), *arena<U>(0x14998) = ic_p(0x15600), au_floats(r, 0x14900, 0x1490c, 9), apt_byte(r, 0x1482c, 1), au_floats(r, 0x150a8, 0x150bc, 90), *arena<U>(0x150b0) = r.next();
}
// a piece of path
static U __thiscall dahlia_what(U self) { return dev_note(7003600, self), dev_next() % 2 ? 3 : dev_next() % 6; }
static void __thiscall dahlia_corners(U self, U *to, U grid) {
    h6_note<7003601>(self, grid);
    for (U k = 0; k < 4; k++) dev_note(7003602, to[k * 4 + 3]), ((float *)to)[k * 4] = rpx_float(), ((float *)to)[k * 4 + 1] = dev_next() % 3 ? rpx_float() : -1, ((float *)to)[k * 4 + 2] = rpx_float();
}
static void dahlia_path(Rng &r) {
    strewn_args(r, 0), nt_handles(), quick_link(0x74, 0), rpq_table(IC_SELF, swift_table(1), {{0x30, (void *)dahlia_what}, {0x24, (void *)dahlia_corners}}), rpv_global(0x130625c) = aspen_or_none(r, 0x14000), rpv_global(0x1311650) = aspen_or_none(r, AU_A), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(0x10100);
    *arena<uint8_t>(IC_SELF + 0x8a) = (uint8_t)r.range(0, 3), *arena<uint8_t>(IC_SELF + 0x8b) = (uint8_t)r.range(1, 3), apt_byte(r, IC_SELF + 0x8c, 1), ic_self(0x90) = r.range(0, 1) ? ~0u : r.next(), ic_self(0x78) = ic_p(0x1c000), rpv_global(0x130646c) = 0, rpv_global(0x1106cf8) = r.next(), rpv_global(0x1306350) = r.next();
    rpv_global(0x13063d8) = aspen_or_none(r, 0x14100), rpv_global(0x1306450) = aspen_or_none(r, 0x14180), hyssop_class<0x10e80>(r, 0x14400, 2, {}, r.range(0, 3) ? 1 : 0);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 1) ? ic_p(0x14400) : 0;
}
// a thing on show
static U __thiscall dahlia_many(U *all, U many) { return dev_note(0x5501e0, many), all[1] = many, dev_next(); }
static U __thiscall dahlia_same(uint8_t *how, U **one, const char *other) { return dev_note(0xcd5370, *how), nb_note(0xcd5370, *one), ra_letters(0xcd5370, other ? other : "none"), dev_next() % 3; }
static U __stdcall dahlia_height(U height) { return dev_note(0x85cae0, height), dev_next() % 200; }
static void dahlia_shown(Rng &r) {
    static const U VERSIONS[] = {0, 0xffff, 0x10000, 0x20007, 0x80000001}, NAMES[] = {0, 0xf752d8, 0xf58e38, 0xf2799c};
    strewn_args(r, 0), nt_handles(), ic_self(0x8c) = ic_p(0x1c080), rpv_global(0x1310f90) = 0, rpv_global(0x130b5e8) = 0, rpv_global(0x130b5d0) = aspen_or_none(r, 0x14100), hyssop_class<0x10e80>(r, 0x14400, 2, {AUV(0, 7003603, AuAny, AuW, AuW), {0x1c, (void *)&dahlia_says<7003604>}}, 1), apt_byte(r, 0x1442c, 1);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = k == 2 || r.range(0, 1) ? ic_p(0x14400) : 0;
    *arena<U>(0x144cc) = r.range(0, 5) ? ic_p(0x15000) : 0, ic_self(0x9c) = r.range(0, 1) ? ic_p(0x15000) : 0, ic_self(0x138) = ic_p(0x15800), ic_self(0x13c) = (U)r.range(0, 4), apt_byte(r, IC_SELF + 0x130, 1), ic_self(0xa8) = (U)r.range(-99, 99), ic_self(0xe8) = (U)r.range(-99, 99);
    *arena<U>(0x15008) = VERSIONS[r.range(0, 4)], *arena<U>(0x15048) = r.range(0, 1) ? 0x1b : (U)r.range(0, 60), *arena<U>(0x15068) = (U)r.range(0, 4), *arena<U>(0x1506c) = ic_p(0x15700), *arena<U>(0x15070) = (U)r.range(-1, 3), *arena<U>(0x15084) = r.range(0, 1) ? (U)r.range(1, 9000) : 0, *arena<U>(0x15088) = r.range(0, 1) ? (U)r.range(1, 9000) : 0;
    for (U k = 0; k < 5; k++) *arena<U>(0x15700 + k * 8) = NAMES[r.range(0, 3)], quick_link(0x15800 + k * 0x14 - IC_SELF, k), *arena<U>(0x15804 + k * 0x14) = ic_p(0x1c000 + r.range(0, 2) * 0x40);
}
// a station beside a track
static U __fastcall dahlia_none_yet(U *found) { return found[0] = dev_next(), found[0x68 / 4] = dev_next() % 5, dev_note(0x8388d0, 1), (U)(uintptr_t)found; }
static U *__thiscall dahlia_piece(U *found, U *to, U which) { return dev_note(0x5cf980, found[0]), dev_note(0x5cf980, which), feels_joined(to, ic_p(0x1c000 + dev_next() % 3 * 0x40)); }
static void dahlia_station(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = ic_p(0x14000), rpv_global(0x1311650) = aspen_or_none(r, AU_A), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(0x10100), au_floats(r, 0x1010c, 0x1011c, 9), rpv_global(0x12f4634) = aspen_or_none(r, 0x14100), rpv_global(0x12f5608) = 0, rpv_global(0x130b5c8) = 1;
    ic_self(0x16c) = ic_p(0x15000), *arena<U>(0x15048) = r.range(0, 9) ? 0x1c : (U)r.range(0, 40), *arena<U>(0x15010) = (U)r.range(1, 6), *arena<U>(0x15014) = (U)r.range(1, 6), ic_self(0x17c) = (U)r.range(0, 5), ic_self(0x1dc) = (U)r.range(-20, 300), quick_link(0x2a4, 0);
    hyssop_class<0x10e80>(r, 0x14400, 2, {}, 1);
    for (U k = 0; k < 3; k++) {
        const U at = 0x14400 + k * 0x400;
        *arena<U>(at) = *arena<U>(0x14400), *arena<U>(0x1c00c + k * 0x40) = r.range(0, 4) ? ic_p(at) : 0;
        swift_ref(r, at + 0x174, 0x14, r.range(0, 5) ? ic_p(0x14400 + r.range(0, 2) * 0x400) : 0, 0, k * 2), swift_ref(r, at + 0x94, 0x14, ic_p(0x15400), 1, k * 2 + 1);
    }
}
// pictures of files
enum : U { DAHLIA_LIST = IC_SELF + 0x100 };
static void __thiscall dahlia_held(U self, U *to, U a, U b, U c) { h6_note<7003605>(self, a, b, c), to[0] = dev_next() % 0x200, to[1] = dev_next() % 6 ? dev_next() | 1 : 0; }
static U __stdcall dahlia_from_file(const U *shown, U a, U area, const char *path, U b, U c, U d, U *its) {
    for (U k = 0; k < 12; k++) dev_note(0xcf478b, shown[k]);
    for (U v : {a, area, b, c, d}) dev_note(0xcf478b, v);
    return its[0] = dev_next(), its[1] = dev_next(), ra_letters(0xcf478b, path), dev_next() % 3 ? dev_next() | 1 : 0;
}
template <U AT> static U __thiscall dahlia_film(const U *self, U **path, U texture, U wide, U high, const U *file, U *its_wide, U *its_high, U a, U b) {
    return h6_note<AT>(0, self[0], texture, wide, high, file[0], file[1], a, b), nb_note(AT, *path), *its_wide = dev_next(), *its_high = dev_next(), (dev_next() & ~0xffu) | (dev_next() % 2);
}
static void dahlia_pictures(Rng &r) {
    strewn_args(r, 0), nt_handles(), *arena<uint8_t>(DAHLIA_LIST - 0x5c) = (uint8_t)(r.next() | (r.range(0, 9) != 0)), rpq_table(DAHLIA_LIST - 0xf0, swift_table(1), {AUV(0xe4, 7003606, AuAny, AuW)}), rpv_global(0x130b5c8) = 0, swift_ref(r, DAHLIA_LIST + 0x3c, 0x14, r.range(0, 1) ? ic_p(0x14000) : 0, 0, 0), apt_byte(r, DAHLIA_LIST + 0x58, 1), apt_byte(r, DAHLIA_LIST + 0x59, 3);
    const auto its = [](U at) -> U & { return *arena<U>(DAHLIA_LIST + at); };
    its(0x18) = ic_p(0x15400), its(0x1c) = (U)r.range(0, 4), its(0x20) = ic_p(0x15a00), its(0x28) = ic_p(0x15000), its(0x2c) = (U)r.range(0, 5), its(0x30) = (U)r.range(-1, 4), its(0x6c) = ic_p(0x16400);
    for (U k = 0; k < 0x108; k++) *arena<U>(0x15400 + k * 4) = r.range(0, 5) ? ic_p(0x16000) : 0;
    for (U k = 0; k < 5; k++) *arena<U>(0x15000 + k * 0x2c) = wordy_any(), *arena<U>(0x1500c + k * 0x2c) = r.range(0, 12) ? (U)r.range(-3, 5) : (U)r.range(0xfd, 0x101), apt_byte(r, 0x15020 + k * 0x2c, 1), apt_byte(r, 0x15021 + k * 0x2c, 1);
    rpq_table(0x16000, swift_table(2), {{0x18, (void *)dahlia_held}, AUV(0x1c, 7003607, AuAny, AuW), AUV(0x20, 7003608, AuAny, AuW, AuW)}), rpq_table(0x16400, swift_table(3), {{0xf4, (void *)&dahlia_says<7003609>}}), sweetflag_window(r, 0x16400);
    for (U at : {0x1302bd8u, 0x13037e0u, 0x12fec4cu, 0x13d0e04u}) rpv_global(at) = r.next();
    rpv_global(0x12f84c8) = aspen_or_none(r, 0x14100);
}
// what is chosen
static U __thiscall dahlia_room(U *all, U many) { return dev_note(0x4eed70, all[1]), dev_note(0x4eed70, many), all[0] = ic_p(0x16000), all[1] = many, dev_next(); }
static U __thiscall dahlia_price(U self, U *text) { return dev_note(0xbb47d0, self), nb_note(0xbb47d0, text), dev_next() % 3 * (dev_next() % 400); }   // (the text is given for good)
static void dahlia_chosen(Rng &r) {
    const auto kind = [&r] { return r.range(0, 4) ? ic_p(0x15000 + r.range(0, 1) * 0x200) : 0; };
    strewn_args(r, 0), ic_self(0x14c) = ic_p(0x14000), *arena<U>(0x1400c) = ic_p(0x14100), *arena<U>(0x142a0) = wordy_any(), ic_self(0x620) = kind(), ic_self(0x618) = kind(), apt_byte(r, IC_SELF + 0x624, 1), *arena<uint8_t>(IC_SELF + 0x61c) = r.range(0, 1) ? *arena<uint8_t>(IC_SELF + 0x624) : 1, ic_self(0x60c) = r.range(0, 2) ? ic_p(0x15400) : 0;
    *arena<U>(0x15418) = ic_p(0x15440), *arena<U>(0x15448) = kind(), apt_byte(r, 0x15470, 1), ic_self(0x144) = (U)r.range(0, 5), ic_self(0x5cc) = ic_p(0x15500), ic_self(0x5c4) = ic_p(0x14c00), rpq_table(0x14c00, swift_table(0), {AUV(0xa8, 7003610, AuAt<0x15d00>, AuW, AuW)}), ic_self(0x5d0) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0x660) = ic_p(0x15e00);
    for (U at : {0x15000u, 0x15200u}) *arena<U>(at) = r.range(0, 4) ? 0xf58e38 : 0, *arena<U>(at + 0xe4) = (U)r.range(1, 5), *arena<U>(at + 0x170) = (U)(r.range(0, 3) != 0), *arena<U>(at + 0x18) = r.range(0, 2) ? r.next() | 0x400000 : r.next();
    *arena<U>(0x15f04) = r.range(0, 3) ? r.next() | 1 : 0, rpv_global(0x10edc90) = (U)(r.range(0, 3) == 0);
}
// the water in numbers
static void __cdecl dahlia_line(U line, U how, const char *form, ...) {   // (as many as the form has)
    dev_note(0x496c60, line), dev_note(0x496c60, how), ra_letters(0x496c60, form);
    const U *more = (const U *)(&form + 1);
    U many = 3;
    if (*form >= 'A' && *form <= 'Z' && strstr(form, "%.3f")) many = 1;
    for (U k = 0; k < many * 2; k++) dev_note(0x496c61, more[k]);
}
static void dahlia_numbers(Rng &r) {
    static const float TIMES[] = {0, 9.99999975e-05f, 0.0002f, 3};
    strewn_args(r, 0), *(float *)&ic_self(0x670) = TIMES[r.range(0, 3)], *(float *)&ic_self(0x72c) = TIMES[r.range(0, 3)], ic_self(0x688) = (U)r.range(0, 20), au_floats(r, IC_SELF + 0x68c, IC_SELF + 0x68c + 80, 9);
    for (U k = 0; k < 3; k++) *(float *)&rpv_global(0x1103b78 + k * 4) = tarragon_float(r, 1);
}
// whether a thing may be put
static void __thiscall dahlia_area(U self, int *to) { dev_note(7003611, self), to[0] = (int)(dev_next() % 3) - 1, to[1] = (int)(dev_next() % 3) - 1, to[2] = (int)(dev_next() % 2), to[3] = (int)(dev_next() % 2); }
static U __fastcall dahlia_square(U a, U b, U across, U along, U *x, U *z, U turn, U design) { return h6_note<0x8275d0>(a, b, across, along, turn, design), *x = dev_next() % 3 | (dev_next() & 0xffffff00), *z = dev_next() % 3 | (dev_next() & 0xffffff00), dev_next(); }
static U *__thiscall dahlia_hit(U *hit, U self, U place, U how, U also) { return h6_note<0x8467c0>(self, place, how, also), hit[0] = dev_next(), hit; }
static U __thiscall dahlia_looked(U self, U x, U z, U *hit) { return h6_note<0x48c620>(self, x, z, hit[13], hit[14], hit[15] & 0xff), *(uint8_t *)(hit + 15) = dev_next() % 9 != 0, dev_next(); }
static U __thiscall dahlia_water(U room, U a, U b, U c) { return h6_note<0x947720>(room, a, b, c), rpv_global(0x133a270) = ic_p(0x14100), room; }
static U __thiscall dahlia_level(U self, U x, U z, float *level, uint8_t *is) { return h6_note<0x93dbf0>(self, x, z), *level = rpx_float(), *is = dev_next() % 7 ? 1 : 0, dev_next() % 3; }
static void dahlia_may(Rng &r) {
    strewn_args(r, 11), arena<U>(0x60)[5] = (U)r.range(-1, 60), arena<U>(0x60)[7] = r.range(0, 3) ? ic_p(0x14080) : 0, arena<U>(0x60)[10] = ic_p(0x14000), rpv_global(0x1311650) = aspen_or_none(r, AU_A), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(0x10100);
    rpq_table(IC_SELF, swift_table(1), {{0x1c, (void *)dahlia_area}, AUV(0x28, 7003612, TormentilSeldom, AuW), AUV(0x2c, 7003613, AuUpTo<9>, AuW), {0x48, (void *)&sedge_number_at<7003614, 0x14200>}, {0x88, (void *)&sedge_number_at<7003615, 0x14204>}, {0x94, (void *)&sedge_number_at<7003616, 0x14208>}, {0x9c, (void *)&sedge_number_at<7003617, 0x1420c>}});
    for (U k = 0; k < 4; k++) *arena<U>(0x14200 + k * 4) = r.range(0, 1 + (k == 2)) ? ic_p(0x14400) : 0;
    rpq_table(0x14440, swift_table(2), {AUV(0x94, 7003618, AuAny, AuW)}), *arena<uint8_t>(0x10104) = (uint8_t)r.range(5, 12), *arena<uint8_t>(0x10105) = (uint8_t)r.range(5, 12), *arena<U>(0x10124) = ic_p(0x15400), *arena<uint8_t>(0x14600) = r.range(0, 1) ? 0x15 : 3, *arena<uint8_t>(0x14601) = (uint8_t)r.range(0, 5);
    for (U k = 0; k < 200; k++) if (r.range(0, 20)) *arena<uint8_t>(0x15412 + k * 0x18) |= 2;
    *arena<U>(0x14004) = (U)(r.range(0, 9) ? r.range(1, 4) : r.range(-1, 12)), *arena<U>(0x14008) = (U)(r.range(0, 9) ? r.range(1, 4) : r.range(-1, 12)), *arena<U>(0x1400c) = (U)r.range(-150, 60);
    ic_self(0x20) = ic_p(0x15000), *arena<U>(0x15010) = (U)r.range(1, 2), *arena<U>(0x15014) = (U)r.range(1, 2), *arena<U>(0x15018) = ic_p(0x15100), *arena<U>(0x15048) = r.range(0, 1) ? 0x2e : 3;
    for (U k = 0; k < 4; k++) *arena<U>(0x15104 + k * 0x14) = (U)r.range(-9, 9), *arena<U>(0x15108 + k * 0x14) = (U)r.range(-9, 90);
    rpv_global(0x10edc60) = (U)(r.range(0, 3) == 0), rpv_global(0x10edc68) = (U)r.range(0, 1), rpv_global(0x133a270) = aspen_or_none(r, 0x14100), rpv_global(0x12f4634) = aspen_or_none(r, 0x14180), rpv_global(0x130625c) = aspen_or_none(r, 0x14700), rpv_global(0x13cdfe4) = r.next();
}
// the water at the edges
static float __thiscall dahlia_meets(U self, const U *edge, U *body) {
    h6_note<0x95bc10>(self, edge[0], edge[1], edge[2] & 0xffff, edge[3], *body);
    if (dev_next() % 3) *body = dev_next() % 4;
    return (float)(dev_next() % 5 / 3);
}
static U __thiscall dahlia_missing(U self, U *to) {
    dev_note(0x95c260, self);
    const U many = dev_next() % 5;
    for (U k = 0; k < many; k++) to[k * 4] = dev_next() % 3, to[k * 4 + 1] = dev_next() % 3, to[k * 4 + 2] = dev_next() % 4 | dev_next() << 16, ((float *)to)[k * 4 + 3] = (float)(dev_next() % 3);
    return many;
}
static U __thiscall dahlia_filled(U self, U place, U height, U *, U body) { return h6_note<0x948220>(self, place, height, body), dev_next() % 9 == 0; }
static void dahlia_edges(Rng &r) {
    strewn_args(r, 0), ic_self(0x168) = (U)(r.range(0, 9) == 0), *arena<U>(AU_A + 0x54) = ic_p(0x10100), apt_byte(r, AU_A + 0x2c, 1), *arena<uint8_t>(0x10104) = (uint8_t)r.range(2, 4), *arena<uint8_t>(0x10105) = (uint8_t)r.range(2, 4), *arena<uint8_t>(IC_SELF + 0x58) = *arena<uint8_t>(0x10104), *arena<U>(0x10124) = ic_p(0x15400);
    ic_self(0x5c) = ic_p(0x14000), ic_self(0x160) = ic_p(0x15100);
    for (U k = 0; k < 0x20; k++) {
        *arena<U>(0x14004 + k * 0x18) = r.range(0, 3) ? ic_p(0x14800 + k * 0x40) : 0, *arena<U>(0x14014 + k * 0x18) = r.range(0, 3) ? 7 : r.next();
        *arena<float>(0x14830 + k * 0x40) = (float)r.range(0, 1), *arena<U>(0x1483c + k * 0x40) = (U)r.range(-1, 3);
    }
    for (int k = -1; k < 4; k++) *arena<U>(0x15100 + k * 12) = (U)r.range(1, 3), *arena<U>(0x15108 + k * 12) = r.range(0, 2) ? r.next() | 1 : 0;
    for (U k = 0; k < 0x80; k++) *arena<float>(0x15400 + k * 4) = (float)r.range(0, 4) / 2;
}
// tiles
static void __stdcall dahlia_each(U all, U size, U many, U make) { for (U v : {all, size, many, make}) dev_note(0x402b90, v); }
static void dahlia_tiles(Rng &r) {
    strewn_args(r, 0), rpv_global(0x1311650) = aspen_or_none(r, AU_A), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(0x10100), *arena<float>(0x10114) = 4, *arena<float>(0x10118) = 8, apt_byte(r, IC_SELF + 0x1078, 9), rpv_global(0x13ce65c) = ic_p(0x15000);
    const int left = r.range(0, 20), front = r.range(0, 20);
    *arena<float>(0x1010c) = 4 * (float)left + tarragon_float(r, 1), *arena<float>(0x10110) = 8 * (float)front + tarragon_float(r, 1);
    ic_self(0x1070) = (U)(front + (r.range(0, 2) ? r.range(-3, 3) : 0)), ic_self(0x1074) = (U)(left + (r.range(0, 2) ? r.range(-3, 3) : 0)), ic_self(8) = ic_p(0x14c00), ic_self(0x14) = ic_p(0x14000), ic_self(0x2c) = (U)r.range(1, 4), ic_self(0x30) = (U)r.range(1, 4);
    for (U k = 0; k < 32; k++) *arena<U>(0x1400c + k * 0x2c) = r.range(0, 2) && k < 31 ? (U)r.range(k < 16 ? 16 : (int)k + 1, 31) : ~0u, *arena<U>(0x14010 + k * 0x2c) = r.range(0, 3) ? r.next() | 1 : r.next(), *arena<U>(0x14028 + k * 0x2c) = (U)r.range(0, 60);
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
            {0x7f95b0, dahlia_famous, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U))fn)(a[0], a[1]); }, wordy_texts({all_there, known, chance, handle, let_go, ground, ground_ready, paths_made, AU(7fa730, AuAt<0x14000>, AuW, AuB), {0x7be2f0, (void *)dahlia_sights}, AU(7bbde0, AuMaybe<0x14300>, AuW, AuW), {0x6f2740, (void *)&dahlia_half<0x6f2740, 0x14340>}, AUC(786ed0, AuMaybe<0x14340>), AU(786a40, AuMaybe<0x14380>, AuW), AU(71ef40, AuMaybe<0x14380>, AuW, AuW, AuW, AuB, AuB, AuW), AU(7f88e0, AuAt<0x14800>, AuW, AuW, AuW, AuW), {0x6f2410, (void *)&dahlia_says<0x6f2410>}, {0x726930, (void *)dahlia_middle}, AU(7e5110, AuAny, AuW, AuW), AUF(7c3050, AuFloat, AuB, AuX), AU(786a90, AuUpTo<4>, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AUC(708520, AuAt<0x15700>), {0x620470, (void *)dahlia_message}}), {0x1311650, 0x130abd8, 0x13070cc, 0x130625c, 0x1306194}, 60000},
            {0x72ba70, dahlia_path, nothing, wordy_texts({all_there, known, handle, let_go, ground, ground_ready, paths_made, AU(73ab80, AuFirst, AuW), AU(7321c0, AuFirst, AuW), {0x738540, (void *)&dahlia_named<0x738540, 0x14300>}, {0x730aa0, (void *)&dahlia_named<0x730aa0, 0x14340>}, AU(7385d0, AuAny, AuW), AU(730b30, AuAny, AuW), AU(719530, AuAny, AuW), AU(73ab50, AuAny, AuW), AU(724050, AuAny, AuW, AuW), AU(729640, AuFirst, AuW, AuW, AuW), AU(72f230, AuAny, AuW, AuB, AuB), AU(72f170, AuAny, AuW, AuW), AU(72f3d0, AuAny, AuW, AuW), AU(71dc50, AuAny, AuW, AuB, AuB, AuW), AU(724770, AuAny, AuW, AuB, AuB), AU(44a690, AuAny, AuW, AuW), AU(44b170, AuAny, AuW, AuW, AuW), AU(44b2a0, AuAny, AuW, AuW, AuW, AuIn<3>), AU(4499e0, AuAny, AuW, AuW, AuW), AU(449a00, AuAny, AuW, AuW, AuW), AU(7266b0, AuAny, AuW)}), {0x130625c, 0x1311650, 0x130646c, 0x1106cf8, 0x1306350, 0x13063d8, 0x1306450}, 60000},
            {0x832c30, dahlia_shown, nothing, wordy_texts({all_there, known, handle, let_go, chance, array, {0xbcdfd0, (void *)re_alloc}, AU(8826f0, AuAny, AuW, AuW), AU(85db30, AuAny, AuOut<16>, AuW, AuW, AuW, AuW, AuW), {0x85cae0, (void *)dahlia_height}, AU(82a4e0, AuAny, AuW, AuW, AuW, AuB), AU(831d20, AuAny, AuW, AuW), AU(828640, AuFirst, AuW, AuW, AuW), AU(869890, AuAny, AuW, AuW, AuW), {0x5501e0, (void *)dahlia_many}, {0xcd5370, (void *)dahlia_same}, AU(833960, AuFirst, AuW), {0x834120, (void *)&dahlia_named<0x834120, 0x14300, U>}, AU(8294a0, AuAny, AuW, AuIn<1>), AU(82a890, AuAny, AuW), AUC(841750, AuAt<0x14180>), AU(83fad0, AuAny, AuW, AuW)}), {0x1310f90, 0x130b5e8, 0x130b5d0}, 60000},
            {0x83c520, dahlia_station, says_of, wordy_texts({all_there, known, handle, let_go, unlinked, ground, ground_ready, ways_made, found_gone, AU(838ac0, AuUpTo<90>, AuW), AU(838b60, AuUpTo<90>, AuW), {0x8388d0, (void *)dahlia_none_yet}, AU(48c5d0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW), AU(83a7b0, AuAny, AuW), {0x5cf980, (void *)dahlia_piece}, AU(82fc00, AuAny, AuW, AuW)}), {0x1311650, 0x12f4634, 0x12f5608, 0x130b5c8}, 60000},
            {0x421db0, dahlia_pictures, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(arena<void>(DAHLIA_LIST), 0), 0u; }, wordy_texts({all_there, lookup, room, tipped, hides, AU(6adf50, BasilSo, AuW), AU(be7450, AuAny, AuW, AuIn<4>), AU(41b950, AuAny, AuW, AuW), AU(41ba40, AuAny, AuW, AuW), AUF(bfacb0, AuMaybe<0x16000>, AuW, AuW, AuW, AuW, AuW, AuW), AU(be6b70, AuFirst, AuW, AuW, AuW), {0xcf478b, (void *)dahlia_from_file}, AU(445fb0, AuAny, AuOutW<11>), AU(46aa80, AuAny, AuOutW<1>), {0x445eb0, (void *)&dahlia_film<0x445eb0>}, {0x46aa90, (void *)&dahlia_film<0x46aa90>}, AU(41bbe0, AuAny, AuIn<2>), AU(421120, AuAny, AuIn<11>), AU(41e400, AuAny, AuW, AuW), AU(699ea0, AuFirst, AuW), {0x692710, (void *)chervil_sized}}), {0x130b5c8, 0x1302bd8, 0x13037e0, 0x12fec4c, 0x13d0e04, 0x12f84c8}, 60000},
            {0x4f1050, dahlia_chosen, nothing, wordy_texts({all_there, narrow, is_there, ref_gone, {0x410c90, (void *)&keen_ref<0x410c90>}, {0x4eed70, (void *)dahlia_room}, AUF(5ce1d0, AuMaybe<0x15f80>, AuW, AuW, AuW), AU(4ed410, AuAt<0x15f00>, AuW), AU(83f900, AuAny, AuW, AuIn<2>), AU(846a90, AuAt<0x15f40>, AuW, AuW), AU(59a110, AuAny, AuW, AuW, AuW), AU(59a130, AuAny, AuW, AuW, AuW), AU(59a150, AuAny, AuW, AuW, AuW), AU(83dbc0, AuAny, AuW, AuW, AuW, AuW), AU(bc6aa0, AuFloat, AuW, AuB), AU(839120, AuAny, AuW, AuW), AU(839170, AuAny, AuW, AuW, AuW), AU(839190, AuAny, AuW, AuW), AU(83f800, AuAny, AuW, AuW, AuW), AU(4d7e70, AuAny, AuW, AuStr), {0x4efb90, (void *)&dahlia_says<0x4efb90>}, {0xbb47d0, (void *)dahlia_price}, {0x6bef60, (void *)&re_number<0x6bef60>}, {0x41bea0, (void *)&dahlia_named<0x41bea0, 0x14300>}}), {0x10edc90}, 60000},
            {0x427950, dahlia_numbers, nothing, wordy_texts(with(joins, {all_there, room, arrays, {0x496c60, (void *)dahlia_line}, AU(426950, AuFloat, AuW, AuW, AuW)})), {0x1103b78, 0x1103b7c, 0x1103b80}, 6000},
            {0x848e30, dahlia_may, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]) & 0xff; }, {{0xbcdfc0, (void *)re_alloc}, known, ground, ground_ready, ways_made, paths_made, found_gone, AU(843900, AuAny, AuOutW<6>), AU(843a30, AuAny, AuW, AuW), AUC(440fd0, AuAt<0x14180>), AU(43ffb0, BasilSo, AuW, AuW), {0x8467c0, (void *)dahlia_hit}, AUC(491140, AuAt<0x14500>), {0x8275d0, (void *)dahlia_square}, {0x947720, (void *)dahlia_water}, {0x93dbf0, (void *)dahlia_level}, {0x85cae0, (void *)dahlia_height}, AU(8bcf80, AuAny, AuW, AuB, AuB, AuOut<1>, AuOut<1>), AU(846bb0, AuUpTo<50>, AuW), AUF(85f8c0, BasilSo, AuW, AuW, AuW, AuW, AuW), AUF(85f820, TormentilSeldom, AuW, AuW, AuB, AuB, AuB), {0x48c620, (void *)dahlia_looked}, AU(85cb20, AuFloat, AuW), AU(71be20, TormentilSeldom, AuW, AuW, AuW, AuB, AuB), AU(b9e4f0, BasilMostly, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(5bffe0, AuAny, AuW), AU(5d4950, AuAny, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x14600>, AuW), AU(448200, AuUpTo<2>, AuW), AU(80b630, AuAny, AuW), AU(80ba80, AuAny, AuW), AU(8475e0, AuAny, AuW, AuW, AuW), AU(a9fb70, BasilMostly, AuW, AuW), AU(847870, BasilSo, AuW)}, {0x1311650, 0x10edc60, 0x10edc68, 0x133a270, 0x12f4634, 0x130625c, 0x13cdfe4}, 60000},
            {0x9489a0, dahlia_edges, nothing, {known, AUC(40a090, AuAt<AU_A>), AUC(bce000, AuAny, AuW), {0x95bc10, (void *)dahlia_meets}, {0x95c260, (void *)dahlia_missing}, {0x948220, (void *)dahlia_filled}, AU(946640, AuAny, AuW, AuW, AuW), AU(9423a0, AuAny, AuW, AuW), AU(942320, AuAny, AuW, AuW), AU(90dc10, AuAny, AuW), AU(9127f0, AuAny, AuW)}, {}, 60000},
            {0xafa7c0, dahlia_tiles, nothing, {{0xbcdfc0, (void *)re_alloc}, {0xbcdfd0, (void *)re_alloc}, known, ground, ground_ready, AUC(bce000, AuAny, AuW), {0x402b90, (void *)dahlia_each}, AU(8c51f0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x1311650, 0x13ce65c}, 60000},
        });
    }
#endif
