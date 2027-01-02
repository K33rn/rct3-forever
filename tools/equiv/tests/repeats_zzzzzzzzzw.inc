// Pieces of a file, shadows in order, pictures, what is pointed at, land from a picture (forever/src/rewrite/repeats_zzzzzzzzzw.cpp).
#if EQUIV_PART == 1
enum : U { AGRIMONY_A = 0x15000, AGRIMONY_B = 0x16000, AGRIMONY_C = 0x17000, AGRIMONY_D = 0x18000, AGRIMONY_E = 0x19000, AGRIMONY_AT = 0x200, AGRIMONY_SIZE = 0x204, AGRIMONY_TURNED = 0x208, AGRIMONY_BEGINS = 0x20c, AGRIMONY_COUNT = 0x210 };
// a file that is a stretch of the arena
static U __fastcall agrimony_here(U file) { return h6_note<0xbe40b0>(file), *arena<U>(AGRIMONY_AT); }
static U __fastcall agrimony_size(U file) { return h6_note<0xbe4030>(file), *arena<U>(AGRIMONY_SIZE); }
static U __thiscall agrimony_goes(U file, U to) { return h6_note<0xbe4090>(file, to), *arena<U>(AGRIMONY_AT) = to, dev_next(); }
static U __thiscall agrimony_reads(U file, uint8_t *to, U bytes) {
    h6_note<0xbe5020>(file, bytes);
    U &at = *arena<U>(AGRIMONY_AT);
    for (U k = 0; k < bytes && k < 0x200; k++, at++) to[k] = at < 0x1000 ? *arena<uint8_t>(AGRIMONY_A + at) : 0;
    return dev_next();
}
static U __stdcall agrimony_begins_says(U file, uint8_t *turned) { return h6_note<0xc41460>(file), *turned = *arena<uint8_t>(AGRIMONY_TURNED), (dev_next() & ~0xffu) | *arena<uint8_t>(AGRIMONY_BEGINS); }
__attribute__((naked)) static void agrimony_begins() { __asm__("pushl 4(%%esp)\n\tpushl %%esi\n\tcall %c0\n\tret $4" : : "i"(agrimony_begins_says)); }
static void agrimony_put(U &at, U value, U bytes, bool turned) { for (U k = 0; k < bytes; k++) *arena<uint8_t>(AGRIMONY_A + at++) = (uint8_t)(value >> (turned ? bytes - 1 - k : k) * 8); }
static U *__fastcall agrimony_nothing(U *to) { return dev_note(0xc429e0, 1), *to = ic_p(AGRIMONY_B), to; }
static U __thiscall agrimony_room(U **text, U room) {   // (as much as is asked for, the letters kept)
    dev_note(0xbcffe0, room);
    U *const its = *text;
    void *const letters = re_alloc(room * 2 + 2);
    memcpy(letters, (const void *)(uintptr_t)its[3], its[1] * 2 + 2);
    return its[2] = room + 1, its[3] = (U)(uintptr_t)letters, dev_next();
}
static void agrimony_pieces(Rng &r) {
    static const char *const NAMES[] = {"Track", "Tracks", "Trace", "", "x"};
    strewn_args(r, 4), *arena<U>(0x2c) = 0x8000;
    const bool turned = r.range(0, 1);
    *arena<U>(AGRIMONY_TURNED) = turned, *arena<U>(AGRIMONY_BEGINS) = r.range(0, 7) != 0;
    const char *const name = NAMES[r.range(0, 4)];
    U at = (U)r.range(0, 9);
    *arena<U>(AGRIMONY_AT) = at;
    for (int k = r.range(0, 4); k > 0; k--) {
        const char *const its = r.range(0, 2) ? name : NAMES[r.range(0, 4)];
        const U length = (U)strlen(its), more = (U)r.range(0, 5);
        agrimony_put(at, (U)r.range(-2, 5), 4, turned), agrimony_put(at, (U)r.range(-1, 8), 4, turned), agrimony_put(at, 2 + length + more, 4, turned), agrimony_put(at, length, 2, turned);
        for (U n = 0; n < length + more; n++) *arena<uint8_t>(AGRIMONY_A + at++) = n < length ? (uint8_t)its[n] : (uint8_t)r.next();
    }
    *arena<U>(AGRIMONY_SIZE) = at;
    arena<U>(0x60)[0] = (U)r.range(-2, 5), arena<U>(0x60)[1] = (U)r.range(-1, 8);
    rpq_table(0x300, swift_table(0), {{8, (void *)&au_this<7004480, AuAny, AuW, AuW, AuW, AuB, AuW, AuW>}, {0, (void *)&au_this<7004481, AuAt<AGRIMONY_B + 0x40>, AuW, AuW, AuB, AuW, AuW>}});
    *arena<U *>(0x310) = re_text(name);
    for (U its : {(U)AGRIMONY_B, (U)AGRIMONY_B + 0x40}) rpq_table(its, swift_table(1), {AUV(0, 7004482, AuAny, AuW, AuW)}), *arena<U>(its + 4) = (U)r.range(its == AGRIMONY_B ? 1 : 0, 2);
}
// a shadow
static U __thiscall agrimony_place(U self, U piece) { return h6_note<0x80e340>(self, piece), dev_next() % (ic_self(0x48) + 1); }
static U __thiscall agrimony_order(U self, U piece) { return h6_note<0x80e3a0>(self, piece), dev_next() % (ic_self(0x48) + 1); }
static U __thiscall agrimony_longer(U *list, U room) { return h6_note<0x80ebb0>((U)(uintptr_t)list, room), list[1] = room, dev_next(); }
static void agrimony_shadow(Rng &r) {
    strewn_args(r, 3), *arena<U>(0x2c) = 0x8000, au_floats(r, IC_SELF + 8, IC_SELF + 0x18, 5), au_floats(r, 0x100, 0x110, 9);
    if (r.range(0, 2) == 0) for (U k = 0; k < 4; k++) *arena<U>(0x100 + k * 4) = ic_self(8 + k * 4);
    *arena<U>(0x114) = (U)r.range(0, 4), *arena<U>(0x118) = (U)r.range(0, 4);
    for (U k = 0; k < 2; k++) ic_self(0x28 + k * 4) = r.range(0, 3) ? r.next() : 0, *arena<uint8_t>(IC_SELF + 0x30 + k) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
    const U many = (U)r.range(0, 5);
    ic_self(0x40) = ic_p(AGRIMONY_A), ic_self(0x44) = ic_p(AGRIMONY_B), ic_self(0x48) = many, ic_self(0x4c) = many + (U)r.range(0, 2);
    for (U k = 0; k < 7; k++) *arena<U>(AGRIMONY_A + k * 0x1c + 0x14) = (U)r.range(0, 4), *arena<U>(AGRIMONY_A + k * 0x1c + 0x18) = (U)r.range(0, 4), *arena<U>(AGRIMONY_B + k * 4) = (U)r.range(0, 5), au_floats(r, AGRIMONY_A + k * 0x1c, AGRIMONY_A + k * 0x1c + 0x10, 9);
    rpv_global(0x130ac58) = ic_p(AGRIMONY_C), *arena<U>(AGRIMONY_C) = ic_p(AGRIMONY_C + 0x100);
    for (U k = 0; k < 5; k++) *arena<U>(AGRIMONY_C + 0x108 + k * 0x10) = ic_p(AGRIMONY_C + 0x200 + k * 0x40);
    for (U list : {0x5cu, 0x8cu}) *arena<U>(AGRIMONY_C + list) = ic_p(AGRIMONY_C + 0x400 + list), *arena<U>(AGRIMONY_C + list + 8) = (U)r.range(0, 4), *arena<U>(AGRIMONY_C + list + 4) = *arena<U>(AGRIMONY_C + list + 8) + (U)r.range(0, 1);
}
// a piece made and put in order
static U __thiscall agrimony_group(U self, U group, U apart, U *to) { return h6_note<0x88fa10>(self, group, apart & 0xff), *to = dev_next() % (ic_self(0x54) + 1), (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
template <class... A> static U __thiscall agrimony_made(U places, U *piece, U number, U group, A... rest) {
    h6_note<0x89d190>(places, number, group);
    for (U a : {(U)rest...}) dev_note(0x89d190, a);
    for (U k : {2u, 4u, 5u, 6u, 0x4bu}) dev_note(0x89d191, piece[k]);
    for (U k = 0; k < 0x54; k++) if (k != 2 && (k < 4 || k > 6) && k != 0x4b) piece[k] = dev_next();
    return piece[1] = number, piece[3] = group, dev_next();
}
static U __thiscall agrimony_copied(U *to, const U *from) { dev_note(0x88d160, h6_at(to)); for (U k = 0; k < 0x54; k++) to[k] = from[k]; return dev_next(); }
static void agrimony_order_of(Rng &r) {
    knapweed_order_of(r);
    for (U k = 0; k < 17; k++) arena<U>(0x60)[k] = r.next();
    *arena<U>(0x60) = (U)r.range(0, 20), *arena<float>(0x100) = r.range(0, 5) ? r.real(-0.2f, 1.2f) : (float)r.range(0, 1);
}
// a picture in a file
template <U AT> static U __fastcall agrimony_picture(U kind, U across, U down, U sizes, U a, U b) { return h6_note<AT>(kind, across, down, sizes, a, b), dev_next() % 9 ? ic_p(AGRIMONY_B) : 0; }
static U __thiscall agrimony_opens(U its, U *to, U size, U a, U b) {
    h6_note<7004483>(its, size, a, b), to[0] = *arena<U>(0x80), to[1] = dev_next() % 12 ? ic_p(AGRIMONY_D + size * 0x400) : 0;
    return dev_next();
}
static void agrimony_file_picture(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(0x80) = (U)r.range(1, 40);
    rpq_table(AGRIMONY_B, swift_table(0), {{0x18, (void *)agrimony_opens}, AUV(0x1c, 7004484, AuAny, AuW), AUV(0x20, 7004485, AuAny, AuW, AuW), AUV(0x4c, 7004486, AuAny, AuW)});
    rpv_global(0x13d0db8) = r.range(0, 7) ? ic_p(AGRIMONY_C) : 0, *arena<U>(AGRIMONY_C + 0x2a8) = (U)r.range(2, 20), *arena<U>(AGRIMONY_C + 0x2ac) = (U)r.range(2, 20);
    for (U k = AGRIMONY_A; k < AGRIMONY_A + 0x1000; k += 4) *arena<U>(k) = 0;
    U at = 0, across = (U)r.range(r.range(0, 9) ? 1 : 0, 30), down = (U)r.range(r.range(0, 9) ? 1 : 0, 30);
    for (U word : {(U)r.range(20, 22), across, down, (U)r.range(0, 4)}) agrimony_put(at, word, 4, false);
    if (rpv_global(0x13d0db8) == 0 || r.range(0, 1)) ; else while (across > *arena<U>(AGRIMONY_C + 0x2a8) || down > *arena<U>(AGRIMONY_C + 0x2ac)) across >>= 1, down >>= 1;
    for (int k = r.range(0, 5); k > 0; k--) {
        const U line = (U)r.range(r.range(0, 15) ? 1 : 0, 30), lines = (U)r.range(r.range(0, 15) ? 1 : 0, 5);
        for (U word : {(across ? across : 1) + (r.range(0, 9) == 0), (down ? down : 1) + (r.range(0, 9) == 0), line, lines}) agrimony_put(at, word, 4, false);
        for (U n = 0; n < line * lines; n++) *arena<uint8_t>(AGRIMONY_A + at++) = (uint8_t)r.next();
        across >>= 1, down >>= 1;
    }
    *arena<U>(AGRIMONY_AT) = 0;
}
// a picture that waves
static U __thiscall agrimony_seen(U screen, int *to) { h6_note<7004487>(screen); for (U k = 0; k < 4; k++) to[k] = (int)(dev_next() % 2000) - (k < 2 ? 500 : 0); return dev_next(); }
template <U TAG, U TO> static U __thiscall agrimony_buffer(U its, U from, U many, U how) { return h6_note<TAG>(its, from, many, how), *arena<U>(0x200) & TAG % 2 + 1 ? 0 : ic_p(TO); }
static void agrimony_waving(Rng &r) {
    strewn_args(r, 0), feverfew_screen(r), *arena<U>(0x200) = r.range(0, 3) ? 0 : (U)r.range(0, 3);
    *arena<U>(swift_table(1) + 8) = (U)(uintptr_t)&agrimony_buffer<7004488, AGRIMONY_C>, *arena<U>(swift_table(2) + 8) = (U)(uintptr_t)&agrimony_buffer<7004489, AGRIMONY_D>, *arena<U>(swift_table(0) + 0xc0) = (U)(uintptr_t)&agrimony_seen;
    ic_self(0x1c) = r.range(0, 3) ? r.next() : 0, rpv_global(0x10edba0) = (U)(r.range(0, 3) != 0), *arena<float>(IC_SELF + 0x20) = r.real(-1, 1), ic_self(0x24) = (U)r.range(1, 5), ic_self(0x28) = (U)r.range(1, 4), ic_self(0x2c) = ic_p(AGRIMONY_E);
    au_floats(r, AGRIMONY_E, AGRIMONY_E + 0x100, 1);
}
// the land in parts (more than the arena has room for)
static U agrimony_parts[2500 * 18];
static U __thiscall agrimony_resized(U *list, U many) { return h6_note<0x9fabc0>((U)(uintptr_t)list, many), list[0] = (U)(uintptr_t)agrimony_parts, list[1] = many, dev_next(); }
static U __thiscall agrimony_gives(U pool, U power, U its) { return h6_note<0x8501c0>(pool, power, its), dev_next(); }
static void agrimony_land(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), *arena<U>(0x200) = r.next();
    const bool is_whole = r.range(0, 1);
    ic_self(0x5c) = is_whole ? 2500 : (U)r.range(0, 3), ic_self(0x58) = is_whole ? (U)(uintptr_t)agrimony_parts : ic_p(AGRIMONY_A), ic_self(0x68) = (const U[]){0x40000000, 0x40000001, 0x3fffffff, 7, r.next()}[r.range(0, 4)];
    for (U k = 0; k < 4; k++) for (U at : {0xcu, 0x20u}) *arena<U>(AGRIMONY_A + k * 0x48 + at) = (U)r.range(-2, 3);
    ic_self(0x3c) = (U)r.range(0, 4), ic_self(0x30) = ic_p(AGRIMONY_B), ic_self(0x1c) = (U)r.range(0, 4), ic_self(0x10) = ic_p(AGRIMONY_C);
    for (U k = 0; k < 4; k++) *arena<uint8_t>(AGRIMONY_B + k * 0x24) = (uint8_t)r.range(0, 2), *arena<U>(AGRIMONY_B + k * 0x24 + 8) = (U)r.range(-1, 1), *arena<uint8_t>(AGRIMONY_C + k * 0x90 + 0x80) = (uint8_t)r.range(0, 2), *arena<U>(AGRIMONY_C + k * 0x90 + 0x6c) = (U)r.range(-1, 1);
}
static U agrimony_land_made(void *fn) {
    U next = *arena<U>(0x200) | 1;
    for (U &word : agrimony_parts) word = next = next * 1664525 + 1013904223;
    for (U k = 0; k < 2500; k++) for (U at : {3u, 8u}) agrimony_parts[k * 18 + at] = agrimony_parts[k * 18 + at] >> 24 ? ~0u : 3;
    ((void(__fastcall *)(void *))fn)(AU_SELF);
    U all = 0;
    for (U word : agrimony_parts) all = (all << 5 | all >> 27) ^ word, all *= 0x01000193;
    return all;
}
// somebody's body
static U __thiscall agrimony_model(U model, U skin, U looks, U pose, U turn, U *to, U *to_number, U *before) { return h6_note<0xbbe480>(model, skin, looks, pose, turn, *before), *to += 4, *to_number += 2, *before += 3, dev_next(); }
static void agrimony_body(Rng &r) {
    strewn_args(r, 7), feverfew_screen(r), *arena<U>(0x200) = r.range(0, 3) ? 0 : (U)r.range(0, 3), *arena<uint8_t>(0x100) = (uint8_t)r.next(), *arena<U>(0x1f8) = r.range(0, 1) ? 0 : (U)r.range(1, 255);
    *arena<U>(swift_table(1) + 8) = (U)(uintptr_t)&agrimony_buffer<7004490, AGRIMONY_C>, *arena<U>(swift_table(2) + 8) = (U)(uintptr_t)&agrimony_buffer<7004491, AGRIMONY_C + 0x100>;
    U *const a = arena<U>(0x60);
    a[4] = (U)r.range(0, 2), a[5] = r.range(0, 4) ? ic_p(0x110) : 0, *arena<U>(0x124) = (U)r.range(0, 2);
    for (U its : {0x1cu, 0x38u}) {
        for (U k = 0; k < 3; k++) {
            *arena<uint8_t>(IC_SELF + its + k * 8) = (uint8_t)r.range(0, 2), *arena<uint8_t>(IC_SELF + its + k * 8 + 1) = (uint8_t)r.range(0, 3), ic_self(its + k * 8 + 4) = ic_p(AGRIMONY_D + its * 4 + k * 0x20);
            for (U n = 0; n < 6; n++) *arena<U>(AGRIMONY_D + its * 4 + k * 0x20 + n * 4) = r.range(0, 5) ? ic_p(AGRIMONY_D + 0x200 + (U)r.range(0, 5) * 0x10) : 0;
        }
        ic_self(its + 0x18) = r.range(0, 4) ? ic_p(AGRIMONY_D + 0x400) : 0;
    }
    for (U k = 0; k < 6; k++) {
        const U its = AGRIMONY_D + 0x200 + k * 0x10;
        *arena<U>(its + 4) = ic_p(AGRIMONY_D + 0x300 + k), *arena<U>(its + 12) = ic_p(AGRIMONY_D + 0x310 + k * 8), *arena<uint8_t>(AGRIMONY_D + 0x300 + k) = (uint8_t)(r.range(0, 4) ? r.range(1, 255) : 0);
    }
    for (U k = 0; k < 60; k++) *arena<U>(AGRIMONY_D + 0x400 + k * 4) = ic_p(AGRIMONY_D + 0x600 + (U)r.range(0, 4) * 0x100);
    for (U k = 0; k < 5; k++) *arena<U>(AGRIMONY_D + 0x60c + k * 0x100) = (U)r.range(0, 4), *arena<U>(AGRIMONY_D + 0x610 + k * 0x100) = ic_p(AGRIMONY_D + 0x6a0 + k * 0x100);
}
// what is under the pointer
static U __thiscall agrimony_ray(U camera, float x, float y, float *from, float *way) { h6_note<0xcd79c0>(camera, h6_v(x), h6_v(y)); for (U k = 0; k < 3; k++) from[k] = (float)(dev_next() % 2000) / 70 - 9, way[k] = (float)(dev_next() % 2000) / 1000 - 1; return dev_next(); }
static void agrimony_line(U at, const U *from, const U *way) { for (U k = 0; k < 3; k++) dev_note(at, from[k]), dev_note(at, way[k]); }
static float agrimony_away() { return (float)(dev_next() % 20) * 1.25f; }
static U __thiscall agrimony_hit(U among, const U *from, const U *way, float *away, const U *but, const U *nor) { return h6_note<0x48c300>(among, but[0], but[1], nor[0], nor[1]), agrimony_line(0x48c300, from, way), *away = agrimony_away(), dev_next() % 3 ? ic_p(AGRIMONY_A) : 0; }
template <U AT, U THERE> static U __thiscall agrimony_near(U among, const U *from, const U *way, float *away, U how) { return h6_note<AT>(among, how), agrimony_line(AT, from, way), *away = agrimony_away(), dev_next() % 3 ? 0 : ic_p(THERE); }
static U __fastcall agrimony_near_too(const U *from, const U *way, float *away) { return agrimony_near<0xb4ae30, AGRIMONY_B + 0x300>(0, from, way, away, 0); }
static U __thiscall agrimony_land_met(U grid, const U *from, const U *way, float *away, U *face, uint8_t *a, uint8_t *b, uint8_t *c, U more) {
    h6_note<0x8c5360>(grid, more), agrimony_line(0x8c5360, from, way), *away = agrimony_away();
    for (U k = 0; k < 3; k++) face[k] = dev_next();
    return *a = (uint8_t)dev_next(), *b = (uint8_t)dev_next(), *c = (uint8_t)dev_next(), (dev_next() & ~0xffu) | dev_next() % 2;
}
static void agrimony_pointer(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), au_floats(r, 0x100, 0x108, 900), rpv_global(0x12f83f0) = ic_p(AGRIMONY_C);
    rpv_global(0x13429a8) = ic_p(AGRIMONY_D), *arena<U>(AGRIMONY_D + 0x48) = r.range(0, 1) ? r.next() : 0;
    *arena<float>(AGRIMONY_C + 0x7c) = r.real(-5, 5), *arena<float>(AGRIMONY_C + 0x80) = r.real(-5, 5), *arena<float>(AGRIMONY_C + 0x84) = r.real(600, 2000), *arena<float>(AGRIMONY_C + 0x88) = r.real(600, 2000);
    rpq_table(AGRIMONY_A, swift_table(0), {AUV(4, 7004492, AuMaybe<AGRIMONY_A + 0x100>, AuW)});
    *arena<U>(AGRIMONY_A + 0x114) = ic_p(AGRIMONY_A + 0x200), *arena<U>(AGRIMONY_A + 0x118) = (U)r.range(0, 5), rpv_global(0x12f0088) = (U)r.range(0, 5);
    for (U k = 0; k < 6; k++) *arena<U>(AGRIMONY_A + 0x200 + k * 4) = r.range(0, 4) ? ic_p(AGRIMONY_A + 0x300 + k * 0x20) : 0, *arena<U>(AGRIMONY_A + 0x310 + k * 0x20) = 0x800 + (U)r.range(0, 3) * 0x20;
    for (U k = 0; k < 4; k++) *arena<U>(AGRIMONY_A + 0x800 + k * 0x20) = ic_p(swift_table(1));
    for (U its : {AGRIMONY_B + 0x40u, AGRIMONY_B + 0x1b0u, AGRIMONY_B + 0x240u, AGRIMONY_B + 0x350u}) *arena<U>(its) = ic_p(swift_table(1));
    *arena<U>(swift_table(1) + 0x18) = (U)(uintptr_t)(void *)&au_this<7004493, AuYes, AuW>;
}
// a surface
static void agrimony_surface(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<uint8_t>(0x104) = (uint8_t)r.range(1, 6), *arena<uint8_t>(0x105) = (uint8_t)r.range(1, 6), rpv_global(0x1311618) = (U)r.range(0, 5), rpv_global(0x1311620) = (U)r.range(0, 9);
}
static U __stdcall agrimony_all_made(U all, U size, U many, U made, U ended) { return h6_note<0xddcf99>(all, size, many, made, ended), dev_next(); }
// land from a picture
static U __thiscall agrimony_dots(U its, U *to, U size, U a, U b) {
    h6_note<7004494>(its, size, a, b), to[0] = dev_next(), to[1] = dev_next() % 9 ? ic_p(AGRIMONY_D) : 0;
    return *arena<U>(AGRIMONY_B + 0x80) = dev_next(), *arena<U>(AGRIMONY_B + 0x84) = ic_p(AGRIMONY_D + 0x100), ic_p(AGRIMONY_B + 0x80);
}
static U __fastcall agrimony_begun(U *to) { dev_note(0x41f910, 1); for (U k = 0; k < 11; k++) to[k] = dev_next(); return dev_next(); }
static U __stdcall agrimony_from_file(const U *to, U a, U b, const char *name, U c, U d, U e, U *size) {
    h6_note<0xcf478b>(a, b, c, d, e), ra_letters(0xcf478b, name);
    for (U k = 0; k < 12; k++) dev_note(0xcf478c, to[k]);
    for (U k = 0; k < 7; k++) size[k] = dev_next();
    return dev_next() % 5 ? 0 : dev_next();
}
static void agrimony_land_picture(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, betony_grid(r, 1), *arena<U>(0x14c24) = ic_p(AGRIMONY_C), *arena<U>(0x14c00) = ic_p(swift_table(3)), *arena<U>(swift_table(3) + 0xc) = (U)(uintptr_t)(void *)&au_this<7004495, AuAny, AuW, AuW, AuW, AuW, AuW, AuW>;
    rpq_table(AGRIMONY_B, swift_table(0), {{0x18, (void *)agrimony_dots}, AUV(0x1c, 7004496, AuAny, AuW), AUV(0x4c, 7004497, AuAny, AuW)});
    ic_self(0x118) = ic_p(AGRIMONY_A), ic_self(0x11c) = (U)r.range(1, 3), ic_self(0x120) = (U)r.range(r.range(0, 9) ? 0 : -1, r.range(0, 9) ? 0 : 3);
    for (U k = 0; k < 4; k++) {
        const U its = AGRIMONY_A + k * 0x2c;
        *arena<U *>(its) = re_text(re_one_of(RE_WORDS)), *arena<U>(its + 4) = (U)r.range(r.range(0, 9) ? 1 : 254, r.range(0, 12) ? 5 : 256), *arena<U>(its + 8) = (U)r.range(1, r.range(0, 12) ? 5 : 256), *arena<uint8_t>(its + 0x20) = (uint8_t)r.range(0, 5);
        if (*arena<U>(its + 4) < 255 && *arena<U>(its + 4) > 5) *arena<U>(its + 4) = 3;
        if (*arena<U>(its + 8) < 255 && *arena<U>(its + 8) > 5) *arena<U>(its + 8) = 3;
    }
}
// an archive
static U __thiscall agrimony_entry(U entry, U *letter) { return h6_note<0xcb79b0>(entry, *letter), *letter += dev_next() % 9, (dev_next() & ~0xffu) | (dev_next() % 7 != 0); }
static U __fastcall agrimony_opened(U *to, U path, U how) { return h6_note<0xc56d00>(path, how), *to = ic_p(AGRIMONY_B), dev_next(); }
static U __fastcall agrimony_place_in(U file) { return h6_note<0xc51360>(file), dev_next(); }
static U __thiscall agrimony_read(U file, U place, void *to, U bytes, U a, U b, U c) {
    h6_note<0xc53340>(file, place, bytes, a, b, c);
    const U which = (*arena<U>(AGRIMONY_COUNT))++;
    const U its = which == 0 ? dev_next() % 12 ? 0x50415a : dev_next() : which == 4 ? dev_next() % 12 ? 0xa0d : dev_next() : which == 1 ? dev_next() : dev_next() % 6;
    return memcpy(to, &its, bytes < 4 ? bytes : 4), dev_next();
}
static void agrimony_archive(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(AGRIMONY_COUNT) = 0, ic_self(0x14) = ic_p(AGRIMONY_C), *arena<U>(AGRIMONY_C + 0x14) = r.range(0, 9) ? 0 : r.next();
    ic_self(0) = (r.next() & ~3u) | (U)(r.range(0, 3) ? 3 : r.range(0, 3)), ic_self(8) = (U)r.range(1, 6), ic_self(0x30) = ic_p(AGRIMONY_A), ic_self(0x34) = (U)r.range(0, 5), ic_self(0x3c) = ic_p(AGRIMONY_A + 0x400);
    for (U k = 0; k < 8; k++) *arena<uint8_t>(AGRIMONY_A + k * 0x28) = (uint8_t)((r.next() & ~1u) | (U)(r.range(0, 5) != 0)), *arena<uint8_t>(AGRIMONY_A + k * 0x28 + 1) = (uint8_t)r.range(r.range(0, 5) ? 1 : 0, r.range(0, 5) ? 3 : 5);
    if (!(ic_self(0) & 2)) ic_self(0x34) = (U)r.range(0, 1);
    *arena<U>(AGRIMONY_A + 0x410) = r.range(0, 1) ? ic_p(AGRIMONY_A + 0x440) : 0, *arena<U>(AGRIMONY_A + 0x414) = r.range(0, 4) ? ic_p(AGRIMONY_A + 0x480) : 0;
}
#define AGRIMONY_PIECES {{0xbe40b0, (void *)agrimony_here}, {0xbe4030, (void *)agrimony_size}, {0xbe4090, (void *)agrimony_goes}, {0xbe5020, (void *)agrimony_reads}, {0xc41460, (void *)agrimony_begins}, {0xc429e0, (void *)agrimony_nothing}, {0xbcffe0, (void *)agrimony_room}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}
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
            {0xc430f0, agrimony_pieces, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, void *, U, U, void *))fn)(a[2], arena<void>(0x180), a[0], a[1], arena<void>(0x300)) & 0xff; }, AGRIMONY_PIECES, {}, 40000},
            {0xc42c30, agrimony_pieces, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, void *, U, void *))fn)(arena<void>(0x100), arena<void>(0x180), a[0], arena<void>(0x300)); }, AGRIMONY_PIECES, {}, 40000},
            {0x811be0, agrimony_shadow, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, void *, U, U, U))fn)(AU_SELF, arena<void>(0x100), a[0], a[1], a[2]), 0u; }, {{0x80e340, (void *)agrimony_place}, {0x80e3a0, (void *)agrimony_order}, {0x402b90, (void *)knapweed_each}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AU(80f610, AuAny, AuW, AuW), {0x80ebb0, (void *)agrimony_longer}}, {0x130ac58}, 40000},
            {0x89f460, agrimony_order_of, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, void *, void *, U, U, U, U, float, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], arena<void>(0x110), arena<void>(0x11c), a[5], a[6], a[7], a[8], *arena<float>(0x100), a[9], a[10], a[11], a[12], a[13], a[14], a[15], a[16]), 0u; }, {{0x89d190, (void *)&agrimony_made<U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U>}, {0x88f9a0, (void *)knapweed_order}, {0x88fa10, (void *)agrimony_group}, {0x88d160, (void *)agrimony_copied}, {0x402b90, (void *)knapweed_each}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {}, 30000},
            {0xbfad80, agrimony_file_picture, [](void *fn) { return ((U(__fastcall *)(void *))fn)(arena<void>(0x180)); }, {{0xbe40b0, (void *)agrimony_here}, {0xbe4090, (void *)agrimony_goes}, {0xbe5020, (void *)agrimony_reads}, {0xbfacb0, (void *)&agrimony_picture<0xbfacb0>}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {0x13d0db8}, 30000},
            {0x482d60, agrimony_waving, nothing, {{0xbec340, (void *)feverfew_held}, {0xbffb60, (void *)feverfew_order}, {0xbe8fe0, (void *)feverfew_shape}, {0x431070, (void *)feverfew_picked}, AUF(bfc470, AuAny, AuW, AuX)}, {0x13d0db8, 0x13d0e34, 0x1400304, 0x14002fc, 0x10edba0}, 30000},
            {0x9faf80, agrimony_land, agrimony_land_made, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), {0x9fabc0, (void *)agrimony_resized}, {0x8501c0, (void *)agrimony_gives}, AU(9fa2e0, AuAny, AuW, AuW), AU(9fa7b0, AuAny, AuW, AuW)}, {0x1311650}, 300},
            {0x7c0240, agrimony_body, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], arena<void>(0x100), a[4], a[5], *arena<U>(0x1f8)), 0u; }, {{0xbec340, (void *)feverfew_held}, {0xbffb60, (void *)feverfew_order}, {0xbe8fe0, (void *)feverfew_shape}, {0xbbe480, (void *)agrimony_model}, AUC(bc9c70, AuAny, AuW, AuW, AuW, AuIn<2>)}, {0x13d0db8, 0x13d0e34, 0x1400304, 0x14002fc}, 30000},
            {0x474a40, agrimony_pointer, [](void *fn) { return ((U(__fastcall *)(void *, void *))fn)(arena<void>(0x180), arena<void>(0x100)); }, {AUC(a63450, AuAt<AGRIMONY_D + 0x400>), {0xcd79c0, (void *)agrimony_ray}, AUC(44cc40, AuAt<AGRIMONY_E>), {0x48c300, (void *)agrimony_hit}, AUC(40da80, AuAt<AGRIMONY_E + 0x100>), {0x7b9bb0, (void *)&agrimony_near<0x7b9bb0, AGRIMONY_B>}, {0xb75570, (void *)&agrimony_near<0xb75570, AGRIMONY_B + 0x100>}, {0xb5f270, (void *)&agrimony_near<0xb5f270, AGRIMONY_B + 0x200>}, {0xb4ae30, (void *)agrimony_near_too}, AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AUF(8bc480, AuYes, AuW, AuX), {0x8c5360, (void *)agrimony_land_met}}, {0x13429a8, 0x12f83f0, 0x12f0088, 0x1311650, 0x13ceee8, 0x13cead8}, 40000},
            {0x8f7870, agrimony_surface, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); }, {AU(403f30, AuAny, AuW, AuW, AuW, AuW), {0xbcdfd0, (void *)re_alloc}, {0xddcf99, (void *)agrimony_all_made}, AU(8f0d30, AuAny, AuW), AU(8f2780, AuAny, AuW), AU(8f3340, AuAny, AuW), AU(8f3650, AuAny, AuW), AU(8f6cb0, AuAny, AuW), AU(8f6920, AuAny, AuW), AU(8f34a0, AuAny, AuW), AU(8f7500, AuAny, AuW)}, {0x1311618, 0x1311620}, 10000},
            {0x420800, agrimony_land_picture, nothing, {{0xbcffe0, (void *)agrimony_room}, {0xbfacb0, (void *)&agrimony_picture<0xbfacb0>}, {0x41f910, (void *)agrimony_begun}, {0xcf478b, (void *)agrimony_from_file}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(8d9b50, AuAny, AuW, AuB, AuB), AUF(8fb270, AuAny, AuB, AuB, AuB, AuB)}, {0x1311650}, 30000},
            {0xcb7d30, agrimony_archive, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; }, {AU(c55040, AuAny, AuW), {0xcb79b0, (void *)agrimony_entry}, AU(cb7980, AuAny, AuW, AuW), AU(cb78e0, AuAny, AuW), {0xc56d00, (void *)agrimony_opened}, {0xc51360, (void *)agrimony_place_in}, {0xc53340, (void *)agrimony_read}, AU(c50aa0, AuAny, AuW), AU(c501d0, AuAny, AuW, AuW), {0xbcdfd0, (void *)re_alloc}, {0x402b90, (void *)knapweed_each}}, {}, 30000},
        });
    }
#endif
