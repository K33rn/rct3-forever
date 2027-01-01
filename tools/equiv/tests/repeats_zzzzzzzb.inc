// A piece of track tried, stalls looked at, a click on the water, words that wave, a picture brought in, a scenery item's shades (forever/src/rewrite/repeats_zzzzzzzb.cpp).
#if EQUIV_PART == 1
// a piece of track tried
template <U AT> static U __thiscall campion_heights(U self, int a, int b, float *low, float *high) { return h6_note<AT>(self, (U)a, (U)b), *low = (float)(dev_next() % 50) / 8, *high = (float)(dev_next() % 50) / 8, (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __thiscall campion_rises(U self, U *high, U *low) { return h6_note<0x8386a0>(self), *high = dev_next() % 7, *low = dev_next() % 7 - 3, dev_next(); }
static U __fastcall campion_end(U *room) { dev_note(0xbc51e0, 1); for (U k = 0; k < 16; k++) room[k] = dev_next(); return (U)(uintptr_t)room; }
static U __thiscall campion_turned(U self, U how, uint8_t flip, uint8_t mirrored, const U *room, U last) { return h6_note<0xbc9430>(self, how, flip, mirrored, room[0], last), dev_next(); }
template <U AT> static U __thiscall campion_put(const U *room, U a, U b, U c) { return dev_note(AT, room[0]), dev_note(AT, a), dev_note(AT, b), dev_note(AT, c), dev_next(); }
template <U AT, int LEAST, int MOST> static int __fastcall campion_of_end(const U *room) { return dev_note(AT, room[0]), (int)(dev_next() % (MOST - LEAST + 1)) + LEAST; }
static void campion_piece(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = (U)r.range(0, 1), betony_grid(r, 2), ic_self(0xc4) = ic_p(0x14000), *(float *)(uintptr_t)0x1106d08 = (const float[]){1, 2, 1.3f, 4}[r.range(0, 3)], rpv_global(0x130b5c8) = 1;
    rpq_table(0x14040, swift_table(0), {AUV(0x94, 7003914, AuMaybe<0x14300>, AuW)}), *arena<uint8_t>(0x140d4) = (uint8_t)(r.range(0, 9) == 0), rsr_ref(r, 0x14098, r.range(0, 9) ? ic_p(0x14400) : 0, 1, AU_D), *arena<U>(0x140ac) = 0, apt_byte(r, 0x14190, 1);
    *arena<U>(0x14064) = (U)r.range(-1, 9), *arena<U>(0x14068) = (U)r.range(-1, 9), *arena<U>(0x1406c) = (U)r.range(0, 14), *arena<U>(0x1449c) = r.range(0, 9) ? ic_p(0x14600) : 0, *arena<U>(0x14610) = (U)r.range(0, 3), *arena<U>(0x14614) = (U)r.range(0, 3);
    *arena<U>(0x14310) = (const U[]){1, 2, 0x23, 0x1b, 9, 0xd, 0xb, 8, 0xe, (U)r.range(0, 0x28)}[r.range(0, 9)], ic_self(0x178) = ic_p(0x15800), ic_self(0xec) = (U)r.range(-4, 20), ic_self(0xf0) = (U)r.range(-4, 20);
}
// stalls looked at
static U __thiscall campion_people(U *self, U how) { return h6_note<0x7b6180>((U)(uintptr_t)self, how), rpv_global(0x1306cd0) = (U)(uintptr_t)self, dev_next(); }
static U __thiscall campion_asked(U self, U *what) { h6_note<0x7b5010>(self, (U)(uintptr_t)what); U all = 0; const U most = dev_next() % 9 + 1; for (U k = 0; k < 4; k++) all += what[17 + k] = dev_next() % most; what[21] = all + dev_next() % 9; return dev_next(); }
static U __thiscall campion_next(U self, U before) { h6_note<0x4cce80>(self, before); return dev_next() % 7 == 0 ? 0 : ic_p(0x14000 + dev_next() % 3 * 0x400); }
struct CampionRef { U words[5]; };
static U __thiscall campion_says(U self, U which, CampionRef who, CampionRef other) { h6_note<7003915>(self, which); for (const CampionRef *one : {&who, &other}) dev_note(7003915, h6_at((void *)(uintptr_t)one->words[1])); return nt_plain_gone(who.words), nt_plain_gone(other.words), dev_next(); }
template <U AT> static U __thiscall campion_thinks(U self, U of) { h6_note<AT>(self, of); const U how = dev_next() % 8; return how < 1 ? 0 : how < 4 ? 2 : how < 7 ? 1 : 3; }
static U __thiscall campion_way(U self, const U *place, U how) { h6_note<0x4bf1f0>(self, how); for (U k = 0; k < 3; k++) dev_note(0x4bf1f0, place[k]); return dev_next(); }
static void campion_hungry(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1306cd0) = aspen_or_none(r, 0x15800), rpv_global(0x12f4e4c) = ic_p(0x15900), rpv_global(0x1341930) = aspen_or_none(r, 0x15a00), quick_link(0x1bc, 1), rpq_table(IC_SELF, swift_table(3), {{0xe0, (void *)campion_says}}), rpq_table(IC_SELF + 0x1bc, swift_table(4), {AUV(0, 7003916, AuAny, AuW)});
    tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, 0, 0x7f), tarn_class<0x10e80>(r, 0x14400, swift_table(1), {}, 0, 0x7f), tarn_class<0x10f00>(r, 0x14800, swift_table(2), {}, 0, 0x7f), rpv_global(0x12f5494) = (U)r.range(0, 2);
    for (U k = 0; k < 3; k++) { const U n = (U)r.range(0, 4); *arena<U>(0x14208 + k * 0x400) = ic_p(0x15000 + k * 0x80); for (U i = 0; i < 5; i++) *arena<U>(0x15000 + k * 0x80 + i * 0x10) = i < n ? ic_p(0x15010 + k * 0x80 + i * 0x10) : 0; }
}
// a click on the water
static U __thiscall campion_ray(U self, U x, U y, float *from, float *way) { h6_note<0xcd79c0>(self, x, y, ((U *)from)[3], ((U *)way)[3]); for (U k = 0; k < 3; k++) from[k] = (float)(dev_next() % 400) / 10 - 4, way[k] = (float)(dev_next() % 200) / 100 - 1; return dev_next(); }
static U __thiscall campion_met(U self, const U *from, const U *way, float *distance, float *face, uint8_t *x, uint8_t *z, uint8_t *side, U none) {
    h6_note<0x8c5360>(self, none, ((U *)face)[3]);
    for (U k = 0; k < 3; k++) dev_note(0x8c5360, from[k]), dev_note(0x8c5360, way[k]), face[k] = (float)(dev_next() % 120) / 100;
    return *x = (uint8_t)(dev_next() % 9), *z = (uint8_t)(dev_next() % 9), *side = (uint8_t)(dev_next() % 6 ? dev_next() % 4 : 0xff), *distance = (float)(dev_next() % 50) / 10, (dev_next() & ~0xffu) | (dev_next() % 5 != 0);
}
static U __thiscall campion_wet(U self, const U *from, const U *way, float *distance) { h6_note<0x944250>(self); for (U k = 0; k < 3; k++) dev_note(0x944250, from[k]), dev_note(0x944250, way[k]); return *distance = (float)(dev_next() % 50) / 10, dev_next() % 2 ? 0 : ic_p(0x14000); }
static U __thiscall campion_level(U self, U x, U z, float *level, U none) { return h6_note<0x93e7d0>(self, x, z, none), *level = (float)(dev_next() % 400) / 10 - 4, (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __thiscall campion_wetted(U self, U cell, U height, U *made, U last) { return h6_note<0x948220>(self, cell, height, last), *made = dev_next(); }
static void campion_click(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14100), *arena<float>(0x14100) = r.real(0, 900), *arena<float>(0x14104) = r.real(0, 900), rpv_global(0x12f83f0) = ic_p(0x14200), *arena<float>(0x1427c) = r.real(0, 9), *arena<float>(0x14280) = r.real(0, 9), *arena<float>(0x14284) = r.real(600, 900), *arena<float>(0x14288) = r.real(600, 900);
    rpv_global(0x13429a8) = aspen_or_none(r, 0x14400), *arena<U>(0x14448) = aspen_or_none(r, 0x14700), *arena<U>(0x15848) = aspen_or_none(r, 0x15b00), rpv_global(0x133a270) = aspen_or_none(r, 0x15000), *arena<uint8_t>(0x15058) = (uint8_t)r.range(5, 10), *arena<uint8_t>(0x15059) = (uint8_t)r.range(5, 10);
    betony_grid(r, 5), *arena<float>(0x14c0c) = r.real(-9, 3), *arena<float>(0x14c10) = r.real(-9, 3), *arena<float>(0x14c14) = r.real(2, 6), *arena<float>(0x14c18) = r.real(2, 6), ic_self(0x120) = aspen_or_none(r, 0x15200), *arena<U>(0x15228) = (U)(r.range(0, 3) == 0);
}
// words that wave
static U __fastcall campion_writer(U self) { return dev_note(0x699ea0, 1), rpv_global(0x12f84c8) = ic_p(0x14f00); }
static U __thiscall campion_measured(U self, float *wide, U **text, U a, U b, U c, U d) { return h6_note<0x692710>(self, a, b, c, d), nb_note(0x692710, *text), wide[0] = (float)(dev_next() % 200) / 9, wide[1] = 7, dev_next(); }
static U __thiscall campion_room(U *all, U many) { return h6_note<0x6c2260>((U)(uintptr_t)all, many), all[0] = ic_p(0x15400), all[1] = many, dev_next(); }
static U *__thiscall campion_colour(U *to, U red, U green, U blue, U clear) { return dev_note(0x402c40, red), dev_note(0x402c40, green), dev_note(0x402c40, blue), dev_note(0x402c40, clear), *to = dev_next(), to; }
static void campion_waves(Rng &r) {
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), rpv_global(0x12f84c8) = aspen_or_none(r, 0x14f00), *arena<U>(0x14f08) = ic_p(0x15000), *arena<float>(0x14f24) = r.real(0.3f, 2), *arena<float>(0x15004) = r.real(0, 20), *arena<float>(0x15008) = r.real(0, 20), ic_self(0x3c) = aspen_or_none(r, 0x15100), *(float *)&ic_self(0xc4) = r.real(0, 1), *arena<uint8_t>(IC_SELF + 0x101) = (uint8_t)(r.range(0, 9) != 0);
    ic_self(0x104) = (U)r.range(-2, 2), *(float *)&ic_self(0x10c) = r.range(0, 3) ? r.real(0, 3) : r.real(-1, 0), ic_self(0x110) = ic_p(0x15400), ic_self(0x114) = (U)r.range(0, 7), ic_self(0x118) = r.range(0, 1) ? 0 : (U)r.range(-1, 4);
    U *const words = (U *)(uintptr_t)(ic_self(0x108) = wordy_any());
    words[0] = (U)r.range(1, 2);
    for (U k = 0; k < 5; k++) *arena<U>(0x15400 + k * 8) = (U)r.range('A', 'Z'), *arena<float>(0x15404 + k * 8) = r.real(1, 20);
}
// a picture brought in
template <U AT> static U __thiscall campion_named(U self, U **from, U **to) { return h6_note<AT>(self), nb_note(AT, *from), *to = (U *)(uintptr_t)wordy_any(), dev_next(); }
static U __stdcall campion_about(const char *path, U *about) { ra_letters(0xcf3edb, path); for (U k = 0; k < 7; k++) about[k] = dev_next() % 1500 + 1; return dev_next() % 2 ? 0 : 0x88760000 | dev_next() % 99; }
static U __fastcall campion_reader(U *self) { dev_note(0x445fb0, 1); for (U k = 0; k < 9; k++) self[k] = dev_next(); return self[8] = dev_next() % 3 ? ic_p(0x15f04) : 0, dev_next(); }
template <U AT> static U __thiscall campion_read(U, U **path, U a, U b, U c, U *points, U *wide, U *high, U d, U e) { h6_note<AT>(a, b, c, d, e), nb_note(AT, *path), dev_note(AT, points[0]), dev_note(AT, points[1]); if (!points[0] && dev_next() % 2) points[0] = ic_p(0x15f80), points[1] = 3; return *wide = dev_next() % 1500 + 1, *high = dev_next() % 1500 + 1, (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static U __thiscall campion_longer(U *all, U many) { return h6_note<0x45ea10>((U)(uintptr_t)all, many), all[1] = many, dev_next(); }
static U __thiscall campion_files(U *all, U many) { return h6_note<0x460f20>((U)(uintptr_t)all, many), all[0] = ic_p(0x15c00), all[1] = many, *arena<U>(0x15c00 + many * 4 - 4) = wordy_any(), dev_next(); }
static void campion_item(U *item, U base) { rpq_table(base, swift_table(0), {AUV(0x4c, 7003917, AuAny, AuW)}); item[0] = wordy_any(); }
static U __fastcall campion_new_item(U *self) { dev_note(0x4613f0, 1); for (U k = 0; k < 26; k++) self[k] = dev_next(); return self[0] = wordy_any(), self[14] = dev_next() % 2 ? ic_p(0x15e00) : 0, self[16] = 0, self[17] = dev_next() % 3, (U)(uintptr_t)self; }
__attribute__((naked)) static void campion_power() { __asm__ volatile("fxch; fyl2x; fld1; fscale; fstp %st(1); ret"); }   // (two to a whole number)
static void campion_picture(Rng &r) {
    strewn_args(r, 3), *arena<U>(0x60) = ic_p(0x14f00), *arena<U>(0x14f00) = wordy_any(), *arena<U>(0x64) = r.next() & ~0xffu, apt_byte(r, 0x64, 1), *arena<U>(0x68) = (U)(r.range(0, 1) ? -1 : r.range(-2, 5)), ic_self(0x14) = ic_p(0x14000), ic_self(0x18) = (U)r.range(0, 4), *arena<U>(0x15f00) = (U)r.range(1, 4);
    for (U k = 0; k < 5; k++) {
        const U at = 0x14100 + k * 0x80;
        *arena<U>(0x14000 + k * 4) = ic_p(at), campion_item(arena<U>(at), 0x15e00), *arena<U>(at + 0x30) = (U)r.range(0, 1), *arena<U>(at + 0x38) = r.range(0, 1) ? ic_p(0x15e00) : 0, *arena<U>(at + 0x40) = r.range(0, 1) ? ic_p(0x14604 + k * 0x40) : 0, *arena<U>(at + 0x44) = (U)r.range(0, 4), *arena<U>(0x14600 + k * 0x40) = (U)r.range(0, 4);
        *arena<U>(at + 0x54) = r.range(0, 1) ? ic_p(0x14800 + k * 0x40) : 0, *arena<U>(at + 0x60) = ic_p(0x14a00 + k * 0x40), *arena<U>(at + 0x64) = (U)r.range(0, 3);
        for (U i = 0; i < 3; i++) *arena<U>(0x14a00 + k * 0x40 + i * 4) = r.range(0, 5) ? 0 : r.next();
    }
}
// a scenery item's shades
template <U AT> static U __fastcall campion_box(U what, float *least, float *most) {
    dev_note(AT, h6_at((void *)(uintptr_t)what)), dev_note(AT, ((U *)least)[3]), dev_note(AT, ((U *)most)[3]);
    static const float SIZES[] = {0.1f, 0.3f, 1, 4, 8};
    for (U k = 0; k < 3; k++) least[k] = (float)(dev_next() % 160) / 10 - 8, most[k] = least[k] + SIZES[dev_next() % 5];
    return dev_next();
}
static U __fastcall campion_told(U **says, U **whose) { return nb_note(0x468450, *says), nb_note(0x468450, *whose), dev_next(); }
static void campion_scenery(Rng &r) {
    strewn_args(r, 1), apt_byte(r, 0x60, 1), ic_self(0xcc) = ic_p(0x14000), betony_grid(r, 2), *arena<float>(0x14c14) = r.real(1, 5), *arena<float>(0x14c18) = r.real(1, 5), rpv_global(0x10ed7d0) = 0, rpv_global(0x10ed7e4) = r.next(), rpv_global(0x10ed7f8) = r.next(), *(float *)(uintptr_t)0x10eda68 = r.real(0.05f, 0.9f), *(float *)(uintptr_t)0x1310f94 = r.real(0.05f, 0.9f), rpv_global(0x1310f98) = (r.next() & ~1u) | (U)r.range(0, 1), rpv_global(0x10ffa14) = ic_p(0x15f00);
    static const U FORMS[] = {5, 7, 8, 9, 0xb, 0x22, 0x23, 0x24, 0x2c, 0x12, 0x13};
    *arena<U>(0x14004) = r.range(0, 3) ? r.next() & ~0x2000000u : r.next(), *arena<uint16_t>(0x14008) = (uint16_t)r.range(2, 4), *arena<U>(0x14010) = (U)(r.range(0, 4) ? 1 : 2), *arena<U>(0x14014) = (U)(r.range(0, 4) ? 1 : 2), *arena<U>(0x14048) = r.range(0, 1) ? FORMS[r.range(0, 10)] : (U)r.range(0, 0x42), *arena<U>(0x14050) = (U)r.range(0, 3), *arena<U>(0x14054) = ic_p(0x14100);
    au_floats(r, 0x1401c, 0x14034, 9);
    for (U k = 0; k < 3; k++) *arena<U>(0x14100 + k * 4) = ic_p(0x14200 + k * 0x40), *arena<U>(0x14200 + k * 0x40) = r.next(), *arena<U>(0x14214 + k * 0x40) = (U)(r.range(0, 9) ? r.range(1, 5) : 0), *arena<U>(0x14218 + k * 0x40) = ic_p(0x14420 + k * 0x20);
    if (!r.range(0, 5)) *arena<U>(0x14100) = 0;
    const bool plain = r.range(0, 2) != 0;
    for (U k = 0x14400; k < 0x144a0; k += 4) *arena<U>(k) = ic_p(0x14500 + (U)r.range(0, 7) * 0x40);
    for (U k = 0; k < 8; k++) {
        const U at = 0x14500 + k * 0x40;
        *arena<U>(at) = plain ? (U)(r.range(0, 8) == 0) * 2 : (U)r.range(0, 4), *arena<float>(at + 0x38) = r.real(0, 99), *arena<U>(at + 8) = *arena<U>(at + 0x10) = ic_p(0x15000 + k * 0x40), *arena<U>(0x15024 + k * 0x40) = (U)r.range(0, 2), *arena<U>(0x15028 + k * 0x40) = ic_p(0x15400 + k * 0x10);
        for (U i = 0; i < 2; i++) *arena<U>(0x15400 + k * 0x10 + i * 4) = ic_p(0x15500 + (k * 2 + i) * 0x10), *arena<U>(0x1550c + (k * 2 + i) * 0x10) = (U)(r.range(0, 7) ? r.range(0, 1) : 2);
    }
    U *const name = arena<U>(0x15800);
    ic_self(0xdc) = ic_p(0x15800), name[0] = 2, name[1] = (U)r.range(0, 6), name[2] = (U)r.range(0, 9), name[3] = ic_p(0x15840), strcpy(arena<char>(0x15840), "Fountain");
    if (r.range(0, 1)) *arena<char>(0x15840 + name[1]) = 0;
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
            {0x4ff730, campion_piece, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, {known, AUC(40a090, AuAt<0x14b00>), {0x8386a0, (void *)campion_rises}, {0x8bcf80, (void *)&campion_heights<0x8bcf80>}, AUC(436770, AuAt<0x15f00>), {0x93da00, (void *)&campion_heights<0x93da00>}, {0xbc51e0, (void *)campion_end}, AU(59a2d0, AuAny, AuW), {0xbc9430, (void *)campion_turned}, {0xbc53d0, (void *)&campion_put<0xbc53d0>}, {0xbc5420, (void *)&campion_of_end<0xbc5420, -1, 9>}, {0xbc5480, (void *)&campion_of_end<0xbc5480, 0, 7>}, {0xbc5450, (void *)&campion_of_end<0xbc5450, -1, 9>}, {0xbc53b0, (void *)&campion_of_end<0xbc53b0, 0, 8>}, AUC(44cc40, AuAt<0x15f40>), AU(48c620, AuAny, AuW, AuW, AuW, AuW), AU(4fe790, AuAny, AuW, AuW, AuW), AU(5c0f40, AuAny, AuW, AuW)}, {0x130b5c8, 0x1106d08, 0x1311650}, 150000},
            {0x7ac710, campion_hungry, [](void *fn) { return ((U(__thiscall *)(void *))fn)(AU_SELF) & 0xff; }, {all_there, handle, let_go, no_handle, {0x7b6180, (void *)campion_people}, {0x7b5010, (void *)campion_asked}, {0x4cce80, (void *)campion_next}, {0x7aad50, (void *)&campion_thinks<0x7aad50>}, {0x7abef0, (void *)&campion_thinks<0x7abef0>}, AU(591dd0, AuMaybe<0x15c00>, AuW, AuW), AUC(9ead70, AuAt<0x15a80>), AU(a301b0, AuUpTo<9>, AuW), AU(a339e0, AuUpTo<9>, AuW, AuW), {0x4bf1f0, (void *)campion_way}, AU(7cd220, AuAny, AuW, AuW, AuW)}, {0x1306cd0, 0x12f4e4c, 0x1341930, 0x12f5494}, 150000},
            {0x916b40, campion_click, given, wordy_texts({all_there, known, BETONY_LAND, AUC(a63450, AuAt<0x15800>), {0x947720, (void *)yarrow_waters}, {0xcd79c0, (void *)campion_ray}, {0x944250, (void *)campion_wet}, {0x8c5360, (void *)campion_met}, {0x93e7d0, (void *)campion_level}, {0x948220, (void *)campion_wetted}, AU(90c240, AuYes, AuW), AU(942110, AuUpTo<4>, AuW), AU(949290, AuAny, AuW, AuW, AuW), AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)rpg_asked}, {0x4040f0, (void *)moss_style}, AU(bd1880, AuAny, AuW), AU(9489a0, AuAny, AuW), AU(8d3940, AuAny, AuW), AUC(9420e0, AuAny)}), {0x13429a8, 0x133a270, 0x12f83f0, 0x1311650}, 150000},
            {0x6c2500, campion_waves, nothing, wordy_texts({{0x699ea0, (void *)campion_writer}, AU(484c70, AuFloat, AuW), {0x402c40, (void *)campion_colour}, {0x695220, (void *)orpine_written}, {0x692710, (void *)campion_measured}, {0x6c2260, (void *)campion_room}}), {0x12f84c8}, 60000},
            {0x465180, campion_picture, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, wordy_texts({{0x45fe30, (void *)&campion_named<0x45fe30>}, {0x45fad0, (void *)&campion_named<0x45fad0>}, {0xddcf39, (void *)keen_each_ended}, {0xcf3edb, (void *)campion_about}, {0x445fb0, (void *)campion_reader}, AU(46aa80, AuAny, AuX), {0x445eb0, (void *)&campion_read<0x445eb0>}, {0x46aa90, (void *)&campion_read<0x46aa90>}, {0x45ea10, (void *)campion_longer}, {0x4613f0, (void *)campion_new_item}, AU(463a00, AuAny, AuW, AuW), {0x460f20, (void *)campion_files}, {0xddd040, (void *)campion_power}}), {}, 60000},
            {0x880fb0, campion_scenery, given, wordy_texts({all_there, known, BETONY_LAND, AU(bd02b0, AuAny, AuW, AuW), {0x468450, (void *)campion_told}, AU(8387e0, AuAny, AuW, AuW, AuW, AuW), {0x863c30, (void *)&campion_box<0x863c30>}, {0x864150, (void *)&campion_box<0x864150>}, AU(837bf0, AuAny, AuW, AuW, AuW), AU(837c10, AuAny, AuW, AuW, AuW), AU(8387c0, AuAny, AuW, AuW, AuIn<3>, AuIn<3>), AUC(cec500, AuAt<0x15f80>), AU(cec040, AuAny, AuW, AuW, AuW), AU(ce24d0, AuAny, AuW, AuW), AU(40cb90, AuAny, AuW, AuW, AuW)}), {0x1311650, 0x10ed7d0, 0x10ed7e4, 0x10ed7f8, 0x10eda68, 0x1310f94, 0x1310f98, 0x10ffa14}, 60000},
        });
    }
#endif
