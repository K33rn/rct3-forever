// A field drawn, water at the edge, outlines cut, shadows put on sheets, a rider's next step, a queue joined, an animal heard, waters joined (forever/src/rewrite/repeats_zzzzzzzh.cpp).
#if EQUIV_PART == 1
// a field
template <U AT> static float *__thiscall sainfoin_sides(U self, float *to, U view) { h6_note<AT>(self, view); for (U k = 0; k < 4; k++) to[k] = (float)(dev_next() % 60) + (k > 1 ? 20 : 0); return to; }
static U *__thiscall sainfoin_red(U *to, U a, U b, U c) { return h6_note<0x402bf0>(0, a, b, c), *to = dev_next(), to; }
static U __thiscall sainfoin_drawn(U self, U device, U **text, const U *where, U large, U colour, U none) { return h6_note<0xc5dae0>(self, device, where[0], where[1], large, colour, none), nb_note(0xc5dae0, *text), dev_next(); }
static U __thiscall sainfoin_read(U self, char *to, U most) { h6_note<7004005>(self, most); for (U k = 0; k < 4; k++) if (to[k]) to[k] = "abc"[dev_next() % 3]; return to[3] = 0, dev_next(); }
static char *__cdecl sainfoin_copied(char *to, const char *from, U most) { ra_letters(0xddef30, from), dev_note(0xddef30, most); for (U k = 0; k < most; k++) to[k] = 'q'; return to; }
static void sainfoin_field(Rng &r) {
    static const char *const WORDS[] = {"", "a", "Name", "A longer one", "two words"};
    strewn_args(r, 1), rpv_global(0x13e6d00) = ic_p(0x14000), *(float *)&rpv_global(0x13e6d08) = r.real(0, 3), *arena<U>(0x14108) = ic_p(0x14200), *arena<U>(0x14190) = r.range(0, 1) ? ic_p(IC_SELF) : 0, *arena<float>(0x1419c) = r.real(-5, 50);
    rpq_table(0x14200, swift_table(0), {AUV(0xa4, 7004006, AuAny, AuW, AuW, AuIn<0>)}), rpq_table(IC_SELF, swift_table(1), {{0x70, (void *)&sainfoin_sides<7004007>}, {0x6c, (void *)&sainfoin_sides<7004008>}}), rpq_table(0x14300, swift_table(2), {{0, (void *)sainfoin_read}});
    ic_self(0x1c) = r.range(0, 9) ? r.next() & ~0x80000u : r.next(), ic_self(0xbc) = ic_p(0x14340), *arena<float>(0x14344) = r.real(-9, 9), *(float *)&ic_self(0xd0) = r.range(0, 1) ? 0 : r.real(0.5f, 3), ic_self(0xf0) = (U)r.range(0, 9), ic_self(0xf8) = (U)r.range(4, 9), ic_self(0xfc) = aspen_or_none(r, 0x14300);
    U *const text = re_text(WORDS[r.range(0, 4)]);
    text[0] = (U)r.range(1, 3), text[2] = text[1] + (U)r.range(0, 1), ic_self(0xf4) = (U)(uintptr_t)text;
    if (r.range(0, 3) == 0) ((uint16_t *)(uintptr_t)text[3])[text[1]] = 'z';
    if (text[1] > 2 && r.range(0, 3) == 0) ((uint16_t *)(uintptr_t)text[3])[1] = 0;
}
// water at the edge
static void __stdcall sainfoin_made(U, U, U, U) {}
static U __thiscall sainfoin_land(U self, float *to, U x, U z) { h6_note<7004009>(self, x, z); for (U k = 0; k < 4; k++) for (U i = 0; i < 3; i++) to[k * 4 + i] = (float)(int32_t)(dev_next() % 13 - 6) / 2; return dev_next(); }
static U __thiscall sainfoin_levels(U self, U x, U z, U *levels, U *many) { return h6_note<0xafb160>(self, x, z), *levels = ic_p(0x15800), *many = dev_next() % 8, dev_next(); }
static U __thiscall sainfoin_colour(U self, U x, U z, U level, U *colour) { return h6_note<0xafa0e0>(self, x, z, level), *colour = dev_next(), dev_next(); }
static void sainfoin_edge(Rng &r) {
    strewn_args(r, 5), betony_grid(r, 2), rpq_table(0x14c00, swift_table(0), {{0x2c, (void *)sainfoin_land}}), *arena<float>(0x15800) = (float)r.range(-4, 4) / 2;
    const U across = *arena<uint8_t>(0x14c04), along = *arena<uint8_t>(0x14c05), x[] = {0, across - 1, 1, across}, z[] = {0, along - 1, 1, along};
    *arena<U>(0x60) = x[r.range(0, 3)], *arena<U>(0x64) = z[r.range(0, 3)], *arena<U>(0x68) = r.range(0, 3) == 0, *arena<U>(0x6c) = ic_p(0x14000), *arena<U>(0x70) = ic_p(0x14004);
    ic_self(0x4c) = ic_p(0x16000), ic_self(0x50) = ic_p(0x16800), ic_self(0x54) = (U)r.range(0, 9), ic_self(0x58) = (U)r.range(0, 9);
}
// outlines
static void *sainfoin_taken(U size) { U &next = *arena<U>(0x34); void *const its = arena<void>(next); return next += (size + 15) & ~15u, its; }
static void *__cdecl sainfoin_alloc(U size) { return dev_note(0xbcdfc0, size), sainfoin_taken(size); }
template <U AT, U WORDS, U MOST> static U __thiscall sainfoin_roomier(U *list, U room) {
    dev_note(AT, room), dev_note(AT, list[2]);
    U *const all = (U *)sainfoin_taken(MOST * WORDS * 4);
    for (U k = 0; k < list[2] * WORDS; k++) all[k] = ((U *)(uintptr_t)list[0])[k];
    return list[0] = (U)(uintptr_t)all, list[1] = room, dev_next();
}
static U *__thiscall sainfoin_same(U *list, const U *from) {
    dev_note(0xce35a0, from[2]), list[2] = 0, sainfoin_roomier<0x46f560, 2, 14>(list, from[1]), list[2] = from[2];
    for (U k = 0; k < from[2] * 2; k++) ((U *)(uintptr_t)list[0])[k] = ((const U *)(uintptr_t)from[0])[k];
    return list;
}
static void sainfoin_outlines(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x34) = 0x15000, ic_self(0) = ic_p(0x14000), ic_self(4) = 4, ic_self(8) = (U)r.range(0, 2);
    for (U k = 0; k < 2; k++) {
        const U list = 0x14040 + k * 0x10, all = 0x14100 + k * 0x100;
        const int many = r.range(0, 9) ? r.range(3, 11) : r.range(0, 2), way = r.range(0, 4) ? 1 : -1;
        const float dents = r.range(0, 2) ? 0.9f : 0;
        *arena<U>(0x14000 + k * 4) = ic_p(list), *arena<U>(list) = ic_p(all), *arena<U>(list + 4) = (U)r.range(many, 20), *arena<U>(list + 8) = (U)many;
        for (int i = 0; i < many; i++) {
            const float round = (float)i * (float)way * 6.2831853f / (float)many, far_off = r.real(1 - dents, 1) * 9;
            *arena<float>(all + (U)i * 8) = cosf(round) * far_off, *arena<float>(all + (U)i * 8 + 4) = sinf(round) * far_off;
        }
    }
}
// shadows
template <U AT> static U __thiscall sainfoin_room_for(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static U __thiscall sainfoin_sheet(U *self, U wide, U high) { return h6_note<0x80e420>((U)(uintptr_t)self, wide, high), self[2] = wide, self[3] = high, self[4] = ic_p(0x14c00), self[5] = 0, self[6] = ic_p(0x14c40), (U)(uintptr_t)self; }
static U __thiscall sainfoin_found(U self, U *many) { return h6_note<0x80f690>(self, *many), *many = dev_next() % 4, dev_next(); }
static U __fastcall sainfoin_shadows(U *self) { return dev_note(0x811860, (U)(uintptr_t)self), self[0x8c / 4] = ic_p(0x15100), self[0x90 / 4] = 2, self[0x94 / 4] = 0, (U)(uintptr_t)self; }
static void sainfoin_timed(Rng &r, U its) {
    rpv_global(its + 0x354) = r.next(), rpv_global(its + 0x328) = (U)r.range(0, 1), rpv_global(its + 0x350) = r.next(), rpv_global(its + 0x330) = rpv_global(its + 0x334) = 0, rpv_global(0x12f0058) = 0;
    for (U k = 0; k < 4; k++) rpv_global(its + 8 + k * 4) = r.next();
}
#define SAINFOIN_TIMED 0x12f0058, 0x130b018, 0x130b01c, 0x130b020, 0x130b024, 0x130b338, 0x130b340, 0x130b344, 0x130b360, 0x130b364
static void sainfoin_sheets(Rng &r) {
    strewn_args(r, 0), sainfoin_timed(r, 0x130b010), rpv_global(0x13d0db8) = ic_p(0x14c80), rpq_table(0x14c80, swift_table(0), {AUV(0xa0, 7004010, AuAny, AuW, AuW), AUV(0xa4, 7004011, AuAny, AuW, AuW, AuW)}), rpq_table(0x14c40, swift_table(1), {AUV(0x34, 7004012, AuNo, AuW)});
    rpv_global(0x130ac58) = r.range(0, 1) ? 0 : ic_p(r.range(0, 1) ? IC_SELF : 0x14d00), rpv_global(0x130ac88) = ic_p(0x14e00), *arena<U>(0x14d8c) = ic_p(0x15100), *arena<U>(0x14d90) = (U)r.range(1, 9), *arena<U>(0x14d94) = (U)r.range(0, 2);
    ic_self(0x34) = (U)r.range(8, 64), ic_self(0x38) = (U)r.range(8, 64), ic_self(0x3c) = (U)r.range(5, 40), ic_self(0x40) = (U)r.range(5, 40);
    ic_self(0x44) = ic_p(0x14000), ic_self(0x4c) = (U)r.range(0, 3), ic_self(0x48) = ic_self(0x4c) + (U)r.range(0, 2), ic_self(0x5c) = ic_p(0x14040), ic_self(0x60) = 9, ic_self(0x64) = (U)(r.range(0, 4) ? r.range(1, 4) : 0);
    ic_self(0x8c) = ic_p(0x15000), ic_self(0x90) = (U)r.range(0, 6), ic_self(0x94) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) {
        const U sheet = 0x14100 + k * 0x20;
        *arena<U>(0x14000 + k * 4) = ic_p(sheet), *arena<U>(sheet + 8) = (U)r.range(8, 64), *arena<U>(sheet + 0xc) = (U)r.range(8, 64), *arena<U>(sheet + 0x10) = ic_p(0x14c00), *arena<U>(sheet + 0x14) = (U)r.range(0, 3), *arena<U>(sheet + 0x18) = ic_p(0x14c40);
    }
    for (U k = 0; k < 12; k++) {
        const U its = 0x14400 + k * 0x40;
        if (k < 4) *arena<U>(0x14040 + k * 4) = ic_p(its);
        else if (k < 8) *arena<U>(0x14e00 + (k - 4) * 4) = ic_p(its);
        else *arena<U>(0x15000 + (k - 8) * 4) = *arena<U>(0x15100 + (k - 8) * 4) = ic_p(its);
        for (U i : {2u, 3u}) *arena<float>(its + i * 4) = r.real(-9, 9), *arena<float>(its + i * 4 + 8) = *arena<float>(its + i * 4) + (r.range(0, 2) ? r.real(0, 24) : (float)r.range(0, 20) / 2);
        *arena<U>(its + 0x28) = ic_p(0x14100 + (U)r.range(0, 1) * 0x20), apt_byte(r, its + 0x30, 1), apt_set<uint8_t>(its + 0x31, r.range(0, 3) == 0);
    }
}
// a rider
static U __thiscall sainfoin_spot(U self, float *to, U which) { h6_note<7004013>(self, which); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static U __thiscall sainfoin_left(U self, U which, float *to) { h6_note<7004014>(self, which); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static U __thiscall sainfoin_way(U self, const U *going, U spot) { return h6_note<7004015>(self, going[0], going[7], going[11], spot), (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __thiscall sainfoin_begins(U self, U what, const U *with) { return h6_note<0x4d2800>(self, what, with ? with[0] : 1), dev_next(); }
static U __fastcall sainfoin_mind(U self) { return dev_note(0x4d24e0, self), *arena<U>(0x14080); }
static U __thiscall sainfoin_rows(float *to, const U *up, const U *ahead) { for (U k = 0; k < 3; k++) dev_note(0xbed6e0, up[k]), dev_note(0xbed6e0, ahead[k]); for (U k = 0; k < 12; k++) if (k % 4 != 3) to[k] = rpx_float(); return dev_next(); }
static void sainfoin_rider(Rng &r) {
    strewn_args(r, 1), *arena<float>(0x60) = r.real(0, 3), rpv_global(0x12f4c64) = 2, rpv_global(0x1309020) = 1;
    const bool is_there = r.range(0, 9) != 0;
    rsr_ref(r, 0x14000, is_there ? ic_p(0x15000) : 0, 2, 0x15200), rsr_ref(r, 0x14040, r.range(0, 19) ? ic_p(0x15100) : 0, 1, 0x15300), ic_self(0x44) = ic_p(0x15200), ic_self(0x58) = ic_p(0x15300);
    rpq_table(0x15000, swift_table(0), {AUV(0x58, 7004016, AuUpTo<6>, AuW), {0x90, (void *)sainfoin_way}, {0x94, (void *)sainfoin_spot}, {0x98, (void *)sainfoin_left}, AUV(0x9c, 7004017, AuUpTo<4>, AuW), AUV(0xa0, 7004018, AuUpTo<5>, AuW)});
    rpq_table(0x15100, swift_table(2), {AUV(0x108, 7004019, AuYes, AuW, AuW, AuW)}), rpq_table(0x15e00, swift_table(5), {AUV(0x1c, 7004020, BasilSo, AuW, AuW), AUV(0x28, 7004021, BasilSo, AuW)});
    rpq_table(IC_SELF, swift_table(6), {AUV(0, 7004022, AuAny, AuW, AuW), AUV(0x4c, 7004023, BasilSo, AuW), AUV(0x50, 7004024, AuAny, AuW), AUV(0x54, 7004025, AuYes, AuW, AuW)});
    ic_self(0xb0) = (U)r.range(1, 6), ic_self(0xb4) = !is_there ? 2 : r.range(0, 1) ? 1 : r.range(0, 1) ? 5 : (U)r.range(0, 6), ic_self(0xbc) = (U)r.range(-1, 6), au_floats(r, IC_SELF + 0x70, IC_SELF + 0xb0, 50);
    *arena<U>(0x14080) = aspen_or_none(r, 0x15e00);
    if (!is_there) ic_self(0xb0) = r.range(0, 1) ? 4 : 5;
}
// a queue
static U __thiscall sainfoin_square(U self, const float *place, float *high) {
    static const float OFF[] = {0, 0.5f, 1, 1.5f, 2, 2.5f, -0.5f, -3};
    return h6_note<0x71b370>(self, ((const U *)place)[0], ((const U *)place)[1], ((const U *)place)[2]), *high = place[1] + OFF[dev_next() % 8], dev_next() % 3 ? ic_p(0x15d00 + dev_next() % 2 * 0x10) : 0;
}
static U __thiscall sainfoin_cell(U self, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)(dev_next() % 70), *row = (uint8_t)(dev_next() % 70), dev_next(); }
static U __thiscall sainfoin_path(U self, const U *cell, U none, U how, const U *any_path, U one, U half, U most, U way) { return h6_note<0x7e8100>(self, cell[0] & 0xffff, none, how, *any_path, one, half, most, way), dev_next() % 2; }
static U __fastcall sainfoin_last(U queue) { return dev_note(0x772b50, queue), dev_next() % 4 ? ic_p(0x15a00) : ic_p(IC_SELF); }
static void sainfoin_queue(Rng &r) {
    strewn_args(r, 0), nt_handles(), betony_grid(r, 2), apt_set(0x14c04, (uint8_t)r.range(20, 80)), apt_set(0x14c05, (uint8_t)r.range(20, 80)), rpv_global(0x1306920) = 1, quick_link(0x1bc, 0), rsr_ref(r, 0x14000, ic_p(0x15000), 1, 0x15300), ic_self(0x4f0) = ic_p(0x15300);
    au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 50), au_floats(r, 0x15a80, 0x15a8c, 50), *arena<U>(0x150e4) = r.range(0, 5) ? r.next() | 1 : 0;
    static const U DOES[] = {0, 4, 0x100, 0x10, 7};
    ic_self(0x190) = DOES[r.range(0, 4)], ic_self(0x194) = 0, ic_self(0xb8) = (U)r.range(0, 0x40), *(float *)&ic_self(0xbc) = r.range(0, 1) ? r.real(0, 3) : r.real(0, 60), *arena<U>(0x15b90) = r.range(0, 5) ? 0x10 : 0, *arena<U>(0x15b94) = r.range(0, 5) == 0;
}
// an animal
template <U AT, U IS_KEPT> static U __thiscall sainfoin_voice(U *self, U none, U anywhere, U sound, const U *where, const U *still, U how) {
    h6_note<AT>((U)(uintptr_t)self, none, anywhere, sound);

    for (U k = 0; k < 3; k++) dev_note(AT, where[k]), dev_note(AT, still[k]);
    dev_note(AT, how);
    return self[3] = ic_p(IS_KEPT ? 0x14200 : 0x14300), (U)(uintptr_t)self;
}
template <U AT, U IS_KEPT> static U __thiscall sainfoin_everywhere(U *self, U none, U anywhere, U sound, U how) { return h6_note<AT>((U)(uintptr_t)self, none, anywhere, sound, how), self[3] = ic_p(IS_KEPT ? 0x14200 : 0x14300), (U)(uintptr_t)self; }
static void *__cdecl sainfoin_voice_room(U size) {   // (what is made there has its name, its group and all else from the start)
    dev_note(0xbcdfc0, size);
    return size == 0x64 ? arena<void>(0x14400) : size == 0x2c ? arena<void>(0x14500) : arena<void>(0x14600);
}
static void sainfoin_animal(Rng &r) {
    strewn_args(r, 2), *arena<U>(0x64) = (r.next() & ~0xffu) | (U)r.range(0, 1), apt_byte(r, IC_SELF + 0xbd, 1), au_floats(r, IC_SELF + 0x40, IC_SELF + 0x4c, 90), au_floats(r, 0x14000, 0x14028, 9), *arena<U>(0x14000) = aspen_or_none(r, 0x14100), *arena<U>(0x14024) = r.next(), *arena<U>(0x1420c) = ic_p(0x14300);
    for (U voice : {0x14200u, 0x14400u}) {
        au_floats(r, voice + 0x28, voice + 0x2c, 3), *arena<float>(voice + 0x34) = r.real(0, 9), *arena<U>(voice + 0x18) = (U)r.range(0, 2), apt_byte(r, voice + 0x11, 1), apt_set<uint8_t>(voice + 0x10, 0), apt_set<uint8_t>(voice + 0x12, 0), apt_set<uint8_t>(voice + 0x13, 0);
        U *const name = re_text("Old");
        name[0] = (U)r.range(1, 3), *arena<U>(voice + 0x44) = (U)(uintptr_t)name;
    }
    for (U k = 0; k < 3; k++) rpv_global(0x12f0168 + k * 4) = r.range(0, 2) == 0, *(float *)&rpv_global(0x10edd40 + k * 4) = r.real(0, 2);
}
// waters joined
static U __thiscall sainfoin_shore(U self, U one, U other) { return h6_note<0x95a570>(self, one, other), (dev_next() & ~0xffffu) | (++*arena<U>(0x34) < 60 ? dev_next() % 6 : 7); }
static void sainfoin_waters(Rng &r) {
    strewn_args(r, 2), betony_grid(r, 2), *arena<U>(0x34) = 0, *arena<U>(0x60) = ic_p(0x14000), *arena<U>(0x64) = ic_p(0x14020), *arena<U>(0x14020) = (U)r.range(0, 7);
    *arena<U>(0x14000) = (U)r.range(0, 9), *arena<U>(0x14004) = (U)r.range(0, 9), *arena<uint16_t>(0x14008) = (uint16_t)r.range(0, 3), *arena<float>(0x1400c) = (float)r.range(-1, 5);
    ic_self(0) = ic_p(0x15000), ic_self(8) = ic_p(0x15100), ic_self(0x10) = 4, ic_self(0x14) = ic_p(0x15200), ic_self(0x1c) = (U)r.range(5, 8), ic_self(0x5c) = ic_p(0x15300), ic_self(0x60) = (U)r.range(0, 8);
    rpv_global(0x133b4b8) = 0, rpv_global(0x133b4c0) = ic_p(0x16000), rpv_global(0x133b4c4) = (U)r.range(0, 20);
    for (U k = 0; k < 8; k++) {
        const U face = 0x15200 + k * 0x10;
        *arena<float>(0x15004 + k * 0x10) = (float)r.range(-2, 5), *arena<float>(face + 0xc) = (float)r.range(-1, 5);
        for (U i = 0; i < 3; i++) *arena<uint16_t>(face + i * 2) = (uint16_t)r.range(0, 7);
        *arena<uint16_t>(face + 6) = (uint16_t)(k < 7 ? r.range((int)k + 1, 7) : 7), *arena<uint16_t>(face + 8) = (uint16_t)(r.range(0, 2) ? r.range(0, 7) : 0xffff);
        apt_set(face + 0xa, (uint8_t)(*arena<uint16_t>(face + 8) == 0xffff ? r.next() & 0xfe : r.next())), apt_set(face + 0xb, (uint8_t)r.range(1, 3));
        *arena<uint16_t>(0x15104 + k * 0x10) = (uint16_t)r.range(0, 4), *arena<uint16_t>(0x15106 + k * 0x10) = (uint16_t)r.range(0, 4);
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
            {0xc68870, sainfoin_field, given, wordy_texts({all_there, {0xbcffe0, (void *)nb_room}, {0xddef30, (void *)sainfoin_copied}, {0xbcf850, (void *)h9c_widened}, {0xbd0490, (void *)h9c_none}, {0xbd0810, (void *)due_part}, {0xbd1420, (void *)glad_there}, {0xc5dae0, (void *)sainfoin_drawn}, {0x402bf0, (void *)sainfoin_red}, AU(c65ae0, AuAt<0x14400>, AuW, AuW), AU(bf92c0, AuAny, AuW, AuIn<2>, AuW, AuW, AuW, AuW, AuW)}), {0x13e6d00, 0x13e6d08}, 100000},
            {0xafccc0, sainfoin_edge, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; }, {known, AUC(40a090, AuAt<0x14b00>), {0x402b90, (void *)sainfoin_made}, {0xafb160, (void *)sainfoin_levels}, AU(afb0a0, AuAny, AuW), {0xafa0e0, (void *)sainfoin_colour}}, {0x1311650}, 100000},
            {0xce3fe0, sainfoin_outlines, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); }, {{0xbcdfc0, (void *)sainfoin_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xce35a0, (void *)sainfoin_same}, {0xce2d80, (void *)&sainfoin_roomier<0xce2d80, 1, 40>}, {0x46f560, (void *)&sainfoin_roomier<0x46f560, 2, 14>}}, {}, 150000},
            {0x812650, sainfoin_sheets, nothing, {all_there, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x4363d0, (void *)broom_time}, AU(80edc0, AuAny, AuW), AU(80e650, AuMaybe<0x14c00>, AuW, AuW, AuW, AuW, AuW), {0x80eb00, (void *)&sainfoin_room_for<0x80eb00>}, {0x80ebb0, (void *)&sainfoin_room_for<0x80ebb0>}, {0x80e420, (void *)sainfoin_sheet}, AUC(436030, AuAt<IC_SELF>), {0x80f690, (void *)sainfoin_found}, {0x811860, (void *)sainfoin_shadows}, AUC(425920, AuAny), AU(9fbb70, AuAny, AuW, AuIn<4>), AU(80eee0, AuAny, AuW), AU(811670, AuAny, AuW, AuW, AuW, AuW)}, {SAINFOIN_TIMED, 0x13d0db8, 0x130ac58, 0x130ac88}, 100000},
            {0x4d3440, sainfoin_rider, given, {{0x4d24e0, (void *)sainfoin_mind}, {0x4d2800, (void *)sainfoin_begins}, {0xbed6e0, (void *)sainfoin_rows}, AU(4d1880, AuAny, AuW), AU(7a1840, AuAny, AuW, AuW)}, {0x12f4c64, 0x1309020}, 150000},
            {0x760810, sainfoin_queue, nothing, {all_there, known, handle, let_go, unlinked, no_handle, any, AUC(40a010, AuAt<0x15f00>), AUC(40a090, AuAt<0x14b00>), {0x71b370, (void *)sainfoin_square}, {0x8bcc90, (void *)sainfoin_cell}, AU(71dce0, AuYes, AuW, AuB, AuB, AuB, AuB), AUC(4becf0, AuAny), {0x7e8100, (void *)sainfoin_path}, AU(7cd220, AuAny, AuW, AuW, AuW), AU(772f40, AuNo, AuW, AuW), AU(774230, AuNo, AuW), AU(780b90, AuAny, AuW, AuW), {0x772b50, (void *)sainfoin_last}, AU(7c61d0, AuYes, AuW, AuW, AuW, AuW), AU(7c3100, AuAny, AuW)}, {0x1311650, 0x1306920}, 250000},
            {0xb83ae0, sainfoin_animal, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, wordy_texts({{0xbcdfc0, (void *)sainfoin_voice_room}, {0xbcf850, (void *)h9c_widened}, AU(b82be0, AuMaybe<0x14000>, AuW, AuW, AuB), {0x475230, (void *)hyssop_between}, {0x47d570, (void *)&sainfoin_voice<0x47d570, 1>}, {0x47d160, (void *)&sainfoin_voice<0x47d160, 0>}, {0x47d3f0, (void *)&sainfoin_everywhere<0x47d3f0, 1>}, {0x47cee0, (void *)&sainfoin_everywhere<0x47cee0, 0>}, AU(ce4770, AuAny, AuW, AuW)}), {0x12f0168, 0x12f016c, 0x12f0170, 0x10edd40, 0x10edd44, 0x10edd48}, 100000},
            {0x95bc10, sainfoin_waters, [](void *fn) { const U *a = arena<U>(0x60); const float high = ((float(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); return *(const U *)&high; }, {known, AUC(40a090, AuAt<0x14b00>), {0x95a570, (void *)sainfoin_shore}, {0x95a2c0, (void *)&sainfoin_room_for<0x95a2c0>}, {0x95a210, (void *)&sainfoin_room_for<0x95a210>}}, {0x1311650, 0x133b4b8, 0x133b4c0, 0x133b4c4}, 250000},
        });
    }
#endif
