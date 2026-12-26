// Fourteen larger functions: a wall and texts read back, a way out, pairs numbered, a plan cleared, a sound's group, a mesh and the ground drawn, a search, a list sorted, a guest, sprites, an archive, models (forever/src/rewrite/repeats_zzzzzl.cpp).
#if EQUIV_PART == 1
// a wall read back
static U __thiscall alkanet_past(U from, uint8_t *to, U size) {   // (small numbers, all within what is there)
    h6_note<0x809210>(from, size), ((U *)(uintptr_t)from)[1] += size;
    const U its = dev_next() >> 3 & 3;
    for (U k = 0; k < size; k++) to[k] = k ? 0 : (uint8_t)its;
    return dev_next();
}
static U __fastcall alkanet_halves(U wide, U high) { return dev_note(0x93d870, wide & 0xff), dev_note(0x93d870, high & 0xff), ic_p(0x16000); }
static void alkanet_wall(Rng &r) {
    strewn_args(r, 3), ic_self(4) = ic_p(0x14000), *arena<U>(0x14028) = r.next() & 0xffff, arena<U>(0x60)[0] = ic_p(0x14100) - *arena<U>(0x14028), arena<U>(0x60)[1] = ic_p(0x15000), rpv_global(0x12f468c) = r.range(0, 1) ? ic_p(AU_A) : 0;
    *arena<U>(AU_A + 8) = (U)r.range(0, 4), *arena<U>(AU_A + 0xc) = (U)r.range(0, 4);
    const U held = (U)r.range(0, 1) * 0x200;
    *arena<U>(0x15008) = (U)r.range(0, 9), *arena<U>(0x15004) = *arena<U>(0x15008) + (r.range(0, 9) ? 0 : 0u - 0x2000), *arena<U>(0x1500c) = *arena<U>(0x15008) + (r.range(0, 2) ? held : (U)r.range(0, 60));
    for (U k = 0; k < 0x240; k++) apt_set(0x15014 + k, (uint8_t)r.range(0, 3));
    for (U k = 0; k < 4; k++) apt_set(0x15014 + k, (uint8_t)0), apt_set(0x15017 + k * 4, (uint8_t)0);
    const uint8_t number[] = {9, 9, 9, 9, 3, 3, 2, 0, 0, 0};
    for (U k = 0; k < 10; k++) apt_set(0x15014 + k, number[k]);
    U at = 0x1501e;
    for (U k = 0; k < 2; k++) {
        const U places = (U)r.range(0, 3);
        *arena<uint8_t>(at + 4) = (uint8_t)places, *arena<uint8_t>(at + 5) = *arena<uint8_t>(at + 6) = *arena<uint8_t>(at + 7) = 0, at += 8;
        for (U j = 0; j < places * 4; j++) *arena<uint8_t>(at++) = (uint8_t)r.range(0, j % 4 == 2 ? 1 : 2);
    }
}
// texts read back
static U __thiscall alkanet_file(U file, uint8_t *to, U size) {
    U &at = *arena<U>(0x90);
    h6_note<0xbe5020>(file, size);
    for (U k = 0; k < size; k++) to[k] = *arena<uint8_t>(0x14000 + at++);
    return size;
}
static U __thiscall alkanet_text(U self, U none, U *const *name) { return h6_note<0xc38ab0>(self, none), nb_note(0xc38ab1, *name), self; }
static void alkanet_texts(Rng &r) {
    strewn_args(r, 2), *arena<U>(0x90) = 0, arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(4) = ic_p(0x15000), *arena<U>(0x15000) = (U)r.range(1, 2), rpq_table(IC_SELF, swift_table(0), {AUV(0, 7002996, AuAny, AuW)});
    const bool is_big = arena<U>(0x60)[1] & 0xff;
    U at = 0x14000;
    for (int k = r.range(0, 4); k > 0; k--) {
        const uint8_t what = (uint8_t)r.range(1, 3);
        apt_set(at++, what);
        if (what == 1) for (U j = 0; j < 4; j++) apt_set(at++, (uint8_t)(r.range(0, 2) ? r.next() : 0));
        else {
            const uint8_t length = (uint8_t)r.range(0, 9);
            apt_set(at++, is_big ? (uint8_t)0 : length), apt_set(at++, is_big ? length : (uint8_t)0);
            for (U j = 0; j < length; j++) apt_set(at++, (uint8_t)r.range('a', 'z'));
        }
    }
    apt_set(at, (uint8_t)(const int[]){0, 4, 0xff, 0x80}[r.range(0, 3)]);
}
// a way out
static U __thiscall alkanet_where(U self, U place, uint8_t *z, uint8_t *x, uint8_t *half, U *at) { return h6_note<0xbaa5e0>(self, place, at[3]), *z = (uint8_t)(dev_next() >> 5), *x = (uint8_t)(dev_next() >> 5), *half = (uint8_t)(dev_next() >> 5 & 3), (dev_next() & ~0xffu) | (dev_next() % 7 != 0); }
static U __thiscall alkanet_out(U self, U z, U x, U half) { return h6_note<0xbab1b0>(self, z, x, half), (dev_next() & ~0xffu) | (dev_next() % *arena<U>(0x90) == 0); }
static U __thiscall alkanet_way(U self, U z, U x, U half, U a, U b) { return h6_note<0xbab6f0>(self, z, x, half, a, b), (dev_next() & ~0xffu) | (dev_next() % *arena<U>(0x90) == 0); }
static U __thiscall alkanet_asks(U box, U *message, U *title, U over, U buttons, U *start, U how) { return h6_note<0x6a6ac0>(box, over, buttons, how), nb_note(0x6a6ac0, message), nb_note(0x6a6ac1, title), nb_note(0x6a6ac2, start), --message[0], --title[0], --start[0], dev_next(); }
static void alkanet_out_of(Rng &r) { strewn_args(r, 1), *arena<U>(0x90) = r.range(0, 199) ? (U)r.range(2, 60) : 0x7fffffff, apt_byte(r, IC_SELF + 0x144, 1), apt_byte(r, IC_SELF + 0x145, 1), ic_self(0x12c) = r.range(0, 9) ? r.next() | 1 : 0; }
// pairs
static U alkanet_bytes(Rng &r) { return (U)(uintptr_t)re_text(re_one_of(RE_WORDS), true); }
static void alkanet_pairs(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = r.range(0, 4) ? (U)(uintptr_t)re_one_of(RE_WORDS) : r.range(0, 1) ? (U)(uintptr_t)"" : 0, arena<U>(0x60)[1] = (U)(uintptr_t)re_one_of(RE_WORDS), ic_self(0xc) = (U)r.range(0, 4), ic_self(0x18) = ic_p(0x14000);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x10), *arena<U>(0x14100 + k * 0x10) = alkanet_bytes(r), *arena<U>(0x14104 + k * 0x10) = alkanet_bytes(r);
}
static U __cdecl alkanet_ordered(const char *one, const char *other) { return h9c_note(0xde22df, one), h9c_note(0xde22e0, other), (U)strcmp(one, other); }
// a plan
static U __thiscall alkanet_no_area(int32_t *to) { return dev_note(0x843900, 0), to[0] = to[1] = 1, to[2] = to[3] = 0, dev_next(); }
static U __thiscall alkanet_area(U thing, int32_t *to) { return h6_note<7002997>(thing), memcpy(to, (const void *)(uintptr_t)(thing + 0x10), 16), dev_next(); }
static void alkanet_nodes(U head, U nodes, U many, U things, U step) {
    *arena<U>(head) = ic_p(nodes);
    for (U k = 0; k <= many; k++) *arena<U>(nodes + k * 0x10) = k < many ? ic_p(nodes + 0x10 + k * 0x10) : 0, *arena<U>(nodes + 4 + k * 0x10) = k ? ic_p(nodes - 0x10 + k * 0x10) : ic_p(head), *arena<U>(nodes + 8 + k * 0x10) = k < many ? ic_p(things + k * step) : 0;
}
static void alkanet_plan(Rng &r) {
    strewn_args(r, 7), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14500), arena<U>(0x60)[2] = (r.next() & ~0xffu) | 1u << r.range(0, 2);
    arena<U>(0x60)[3] = (U)r.range(0, 1), arena<U>(0x60)[4] = (U)r.range(0, 1), arena<U>(0x60)[5] = (U)r.range(5, 7), arena<U>(0x60)[6] = (U)r.range(5, 7);
    ic_self(0x64) = 8, ic_self(0x6c) = ic_p(0x16000);
    for (U k = 0; k < 64; k++) apt_set(0x16015 + k * 0x18, (uint8_t)(r.next() | (r.range(0, 9) ? 7 : 0)));
    alkanet_nodes(0x14434, 0x14480, (U)r.range(0, 3), 0x15000, 0x80), alkanet_nodes(0x14500, 0x14510, (U)r.range(0, 3), 0x15400, 0x40);
    for (U k = 0; k < 3; k++) {
        rpq_table(0x15040 + k * 0x80, swift_table(0), {{0x1c, (void *)alkanet_area}});
        const U x = (U)r.range(0, 5), z = (U)r.range(0, 5);
        *arena<U>(0x15050 + k * 0x80) = x, *arena<U>(0x15054 + k * 0x80) = z, *arena<U>(0x15058 + k * 0x80) = x + (U)r.range(0, 2), *arena<U>(0x1505c + k * 0x80) = z + (U)r.range(0, 2);
        const U path = 0x15400 + k * 0x40, first = (U)r.range(0, 2), end = first + (U)r.range(0, 4);
        *arena<U>(path) = ic_p(0x15600 + k * 0x40), *arena<U>(path + 4) = (U)r.range(0, 4), *arena<U>(path + 0x10) = 0, *arena<U>(path + 0x18) = first, *arena<U>(path + 0x1c) = end;
        for (U j = 0; j < 8; j++) *arena<U>(0x15600 + k * 0x40 + j * 4) = r.range(0, 5) ? ic_p(0x15800 + k * 0x20 + j * 4) : 0, *arena<U>(0x15800 + k * 0x20 + j * 4) = (r.next() & 0xffff0000u) | (U)r.range(0, 7) << 8 | (U)r.range(0, 7);
    }
}
// a group of sounds
template <U AT, U MANY> static U __thiscall alkanet_kept(U self, const U *a, const U *b, U many) {
    h6_note<AT>(self, many);
    for (U k = 0; k < many; k++) dev_note(AT, a[k]), dev_note(AT, b[k]);
    return dev_next();
}
static U __thiscall alkanet_steps(U self, const U *a, const U *b, const U *c, const U *d, U many) {
    h6_note<0xc4e040>(self, many);
    for (U k = 0; k < many; k++) dev_note(0xc4e041, a[k]), dev_note(0xc4e042, b[k]), dev_note(0xc4e043, c[k]), dev_note(0xc4e044, d[k]);
    return dev_next();
}
static U __thiscall alkanet_room(U all, U size) { U &at = *arena<U>(0x90); return h6_note<0xc09bb0>(all, size), at += 0x40, ic_p(at); }
static void alkanet_group(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14100), *arena<U>(0x90) = 0x16000, *arena<U>(0x14004) = r.range(0, 9) ? r.next() | 1 : 0, *arena<U>(0x14008) = ic_p(0x14080), *arena<U>(0x14178) = ic_p(0x14200);
    alkanet_nodes(0x1411c, 0x14400, (U)r.range(0, 4), 0x15000, 0x40), alkanet_nodes(0x14138, 0x14480, (U)r.range(0, 1), 0x15100, 0x40), alkanet_nodes(0x14154, 0x14500, (U)r.range(0, 4), 0x15200, 0x40);
}
// a mesh
static U __thiscall alkanet_look(U *, const U *look, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(0x8534a0, *look), dev_next(); }
static U __thiscall alkanet_plain(U *, const U *look, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(0x431070, *look), dev_next(); }
static U __fastcall alkanet_corners(U size, U how, U kind) { return dev_note(0xbec340, size), dev_note(0xbec340, how), dev_note(0xbec340, kind), ic_p(0x15000); }
static U __fastcall alkanet_shape(U kind, U corners, U triangles, U many, U a, U b, U c, U d, U e, U f) { return h6_note<0xbe8fe0>(kind, corners, triangles, many, a, b, c, d, e, f), ic_p(0x15080); }
static void alkanet_device(Rng &r) {
    rpv_global(0x13d0db8) = ic_p(0x15200), rpq_table(0x15200, swift_table(0), {AUV(0xb8, 7002998, AuAny, AuW, AuW, AuW), AUV(0xac, 7002999, AuAny, AuW, AuW, AuW), AUV(0x44, 7003000, AuAny, AuW, AuW)});
    rpq_table(0x15000, swift_table(1), {AUV(0, 7003001, AuAny, AuW, AuW), AUV(8, 7003002, AuMaybe<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 7003003, AuAny, AuW)}), rpq_table(0x15040, swift_table(2), {AUV(0, 7003004, AuAny, AuW, AuW), AUV(8, 7003005, AuMaybe<0x18000>, AuW, AuW, AuW, AuW), AUV(0xc, 7003006, AuAny, AuW)}), rpq_table(0x15080, swift_table(3), {AUV(4, 7003007, AuAny, AuW)});
    for (U at : {0x15004u, 0x15044u, 0x15084u}) *arena<U>(at) = (r.next() & ~0xffffu) | (U)r.range(1, 2);
}
static void alkanet_mesh(Rng &r) {
    strewn_args(r, 6), alkanet_device(r), arena<U>(0x60)[1] = (U)r.range(0, 2), arena<U>(0x60)[2] = r.range(0, 9) ? r.next() | 1 : 0, arena<U>(0x60)[3] = (U)r.range(0, 5), arena<U>(0x60)[4] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<float>(0x60)[5] = (float)r.range(0, 9) / 9.0f, ic_self(0) = ic_p(0x14000), ic_self(8) = ic_p(0x14040);
    for (U k = 0; k < 3; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x40), *arena<U>(0x14040 + k * 4) = ic_p(0x14200 + k * 0x40), rpq_table(0x14200 + k * 0x40, swift_table(0) + 0x40, {}), *arena<U>(0x1411c + k * 0x40) = (U)r.range(0, 4) * 3 + (U)(r.range(0, 5) == 0), *arena<U>(0x14124 + k * 0x40) = ic_p(0x14800);
    for (U k = 0; k < 3; k++) rpq_table(0x14200 + k * 0x40, swift_table(1) + 0x80, {AUV(0x10, 7003008, AuAt<0x15000>, AuW, AuW)});
}
// the ground
static void alkanet_ground(Rng &r) {
    strewn_args(r, 1), alkanet_device(r), arena<U>(0x60)[0] = ic_p(AU_B), ic_self(0x14) = (U)r.range(0, 3), ic_self(0x28) = ic_p(0x14000), ic_self(0x2c) = (U)r.range(0, 4), ic_self(0x34) = (U)r.range(0, 2), ic_self(0x4c) = (U)r.range(-1, 3), ic_self(0x10) = (U)r.range(0, 1), ic_self(0x18) = (U)r.range(0, 1);
    *arena<U>(AU_B + 0x28) = (U)r.range(0, 1), *arena<U>(AU_B + 0x2c) = (U)r.range(1, 2), *arena<U>(AU_B + 0x30) = r.range(0, 1) ? ~0u : (U)r.range(0, 1), *arena<U>(AU_B + 0x40) = (U)r.range(0, 1), *arena<U>(AU_B + 0x44) = (U)r.range(0, 1);
    for (U k = 0; k < 4; k++) {
        *arena<U>(0x14000 + k * 0x130) = (U)r.range(r.range(0, 4) ? 1 : -1, 3), *arena<U>(0x14008 + k * 0x130) = (U)r.range(0, 1), *arena<U>(0x1400c + k * 0x130) = (U)r.range(0, 1);
        for (U at : {0x18u, 0x30u, 0x80u, 0xc0u, 0x100u}) *arena<U>(0x14000 + k * 0x130 + at) = (U)r.range(-1, 1);
    }
}
// a search
static U __thiscall alkanet_rest(U *const *text, U **to, U from, U many) { return re_note_bytes(0xbd0e90, *text), dev_note(0xbd0e91, from), dev_note(0xbd0e92, many), *to = re_text(re_one_of(RE_WORDS), true), (U)(uintptr_t)to; }
static U __thiscall alkanet_same(U *const *one, U *const *other) { return re_note_bytes(0xbcf040, *one), re_note_bytes(0xbcf041, *other), dev_next() % 3 ? dev_next() | 1 : 0; }
static U *__thiscall alkanet_long(U *text, U length) { return dev_note(0xbcfbf0, length), text[0] = 0, text[1] = length, text[2] = length + 8, text[3] = (U)(uintptr_t)re_alloc(length + 8), text; }
static const char *const ALKANET_PATHS[] = {"", "\\one\\two", "one\\two\\", "park", "/a/b", "\\"};
static void alkanet_search(Rng &r) { strewn_args(r, 3), arena<U>(0x60)[1] = ic_p(0x90), arena<U>(0x60)[2] = ic_p(0x94), *arena<U *>(0x90) = re_text(re_one_of(ALKANET_PATHS), true), *arena<U *>(0x94) = re_text(re_one_of(RE_WORDS), true); }
// a list sorted
static U __fastcall alkanet_order(U one, U other) { return dev_note(7003009, one), dev_note(7003009, other), dev_next() % 3 - 1; }
static U __thiscall alkanet_merged(U self, const U *one, const U *other, U to, U order) { return h6_note<0x966da0>(self, (U)(uintptr_t)one, (U)(uintptr_t)other, to, order), dev_next(); }
static U __thiscall alkanet_grown(U *room, U many) { return h6_note<0x967360>((U)(uintptr_t)room, many), room[1] = many, dev_next(); }
static void alkanet_sorted(Rng &r) {
    strewn_args(r, 3), rpv_global(0x1106d98) = ic_p(0x15000), rpv_global(0x1106d9c) = (U)r.range(0, 9), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)(uintptr_t)&alkanet_order;
    const U many = (U)r.range(0, 17);
    arena<U>(0x60)[2] = many;
    for (U k = 0; k < many; k++) *arena<U>(0x14100 + k * 0x10) = k + 1 < many ? ic_p(0x14110 + k * 0x10) : ic_p(0x1400c), *arena<U>(0x14104 + k * 0x10) = k ? ic_p(0x140f0 + k * 0x10) : ic_p(0x14000);
    *arena<U>(0x14000) = many ? ic_p(0x14100) : ic_p(0x1400c), *arena<U>(0x14004) = 0, *arena<U>(0x1400c) = 0, *arena<U>(0x14010) = many ? ic_p(0x14100 + (many - 1) * 0x10) : ic_p(0x14000);
}
// a guest
static const U ALKANET_DOES[] = {0x0d, 0x16, 0x0f, 0x34, 0x0a, 0x37, 0x22, 0x24, 0x3b, 0x3d, 0x2c, 0x28, 0x2d, 0x13, 0x1e, 0x45, 0x46, 0x2e, 0x2f, 0x30, 0x31, 0x44, 0x26, 0x27, 0x2a, 0x29, 0x32, 0x2b, 0x14, 1};
static U __thiscall alkanet_felt(U self, U time, U *felt) { h6_note<0x56fb20>(self, time); for (U k = 0; k < 8; k++) dev_note(0x56fb20, felt[k]), felt[k] = dev_next() % 4; return dev_next(); }
template <U AT> static U __thiscall alkanet_moved(U self, U time) { return h6_note<AT>(self, time), dev_next() % 6 == 0 ? *(U *)(uintptr_t)(self + 0x60) = ALKANET_DOES[dev_next() % 30] : 0, dev_next(); }
static void alkanet_guest(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x90), *arena<float>(0x90) = (float)r.range(-1, 4) / 4, rpv_global(0x12f5608) = 1, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0), swift_ref(r, IC_SELF, 0x94, r.range(0, 4) ? ic_p(0x15000) : 0, 1, 0);
    ic_self(0x60) = ALKANET_DOES[r.range(0, 29)], ic_self(0xc4) = (U)r.range(1, 5), rpq_table(IC_SELF, swift_table(1), {AUV(0x34, 7003010, AuAny, AuW, AuW)});
}
#define ALKANET_MOVED(at) {0x##at, (void *)&alkanet_moved<0x##at>}
// sprites
static void alkanet_sprites(Rng &r) { strewn_args(r, 3), alkanet_device(r), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(-1, 9); }
// a file in an archive
static U __thiscall alkanet_kind(U *text, const char *kind) { return dev_note(0xbcec90, h6_at(text)), h9c_note(0xbcec91, kind), (U)strcmp((const char *)(uintptr_t)text[0], kind); }
static U __fastcall alkanet_hash(const char *name) { return h9c_note(0xbda9c0, name), (U)((name[0] - 'a') / 2 + 1); }
static const char *const ALKANET_FILES[] = {"a", "b", "bark:x", "c", "cup:y", "d", "e", "f:x", "g"}, *const ALKANET_KINDS[] = {"x", "y"};
static void alkanet_archive(Rng &r) {
    strewn_args(r, 5);
    const bool is_hashed = r.range(0, 1);
    arena<U>(0x60)[0] = (U)(uintptr_t)ALKANET_FILES[r.range(0, 8)];
    for (U k = 1; k < 5; k++) arena<U>(0x60)[k] = r.range(0, 3) ? ic_p(0x90 + k * 4) : 0;
    *arena<U>(0x94) = wordy_any(), ic_self(0x24) = r.range(0, 3) ? wordy_any() : *arena<U>(0x94), *arena<U>(0x9c) = 0, *arena<U>(0xa0) = 0;
    ic_self(0x60) = (U)r.range(3, 5), ic_self(0x2c) = (U)r.range(0, 1), apt_byte(r, IC_SELF + 0x64, 0), apt_set(IC_SELF + 0x64, (uint8_t)is_hashed), apt_byte(r, IC_SELF + 0x84, 1), apt_byte(r, IC_SELF + 0xa0, 1), ic_self(0x88) = ic_p(0x14040), ic_self(0x6c) = ic_p(0x14080), *arena<U>(0x140b0) = (U)(r.range(0, 9) != 0), *arena<U>(0x140bc) = ic_p(0x14100);
    const U size = is_hashed ? 0x10 : 0xc;
    *arena<U>(0x14100) = (U)r.range(0, 9) * size, *arena<U>(0x14108) = ic_p(0x14200), *arena<U>(0x141fc) = 0;
    for (U k = 0; k < 10; k++) {
        const char *const name = ALKANET_FILES[k < 9 ? k : 8];
        *arena<U>(0x14200 + k * size) = (U)(uintptr_t)name, *arena<uint16_t>(0x1420a + k * size) = (uint16_t)(const U[]){0, 0xffff, 3}[r.range(0, 2)];
        if (is_hashed) *arena<U>(0x1420c + k * size) = (U)((name[0] - 'a') / 2 + 1);
    }
    ic_self(0xa8) = (U)r.range(0, 2), ic_self(0xb0) = ic_p(0x14400);
    for (U k = 0; k < 3; k++) *arena<U>(0x14400 + k * 0xc) = ic_p(0x14500 + k * 0x20), *arena<U>(0x14500 + k * 0x20) = ic_p(0x14600 + k * 0x20), *arena<U>(0x14610 + k * 0x20) = (U)(uintptr_t)ALKANET_KINDS[k & 1], *arena<U>(0x14404 + k * 0xc) = (U)r.range(-1, 5), *arena<U>(0x14408 + k * 0xc) = (U)r.range(0, 3);
}
// models
static U __thiscall alkanet_another(U all, U old, U colours) { return h6_note<0x856400>(all, old, colours), ic_p(0x18000 + dev_next() % 16 * 0x100); }
static void alkanet_models(Rng &r) {
    strewn_args(r, 1), rpv_global(0x130bbf8) = r.next(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14008) = ic_p(0x14200), *arena<U>(0x1420c) = ic_p(0x14240), *arena<U>(0x14240) = r.range(0, 1) ? (U)r.range(-1, 3) << 24 : r.next(), *arena<U>(0x14274) = (U)r.range(0, 1), *arena<U>(0x1400c) = ic_p(0x14280), *arena<U>(0x14294) = (U)r.range(0, 3), *arena<U>(0x14298) = ic_p(0x142c0), *arena<U>(0x140f4) = ic_p(0x17000);
    for (U i = 0; i < 3; i++) {
        *arena<U>(0x142c0 + i * 4) = ic_p(0x14300 + i * 0x40), *arena<U>(0x14300 + i * 0x40) = (const U[]){0, 0, 3, 4, 2}[r.range(0, 4)], *arena<U>(0x14308 + i * 0x40) = *arena<U>(0x14314 + i * 0x40) = ic_p(0x14400 + i * 0x80);
        *arena<U>(0x14080 + i * 4) = ic_p(0x14600 + i * 0x20), *arena<U>(0x140a0 + i * 4) = ic_p(0x14680 + i * 0x20), *arena<U>(0x140c0 + i * 4) = ic_p(0x14700 + i * 0x20);
        *arena<U>(0x14424 + i * 0x80) = (U)r.range(0, 4), *arena<U>(0x14438 + i * 0x80) = (U)r.range(0, 2), *arena<U>(0x14444 + i * 0x80) = (U)r.range(0, 2);
        *arena<U>(0x14428 + i * 0x80) = *arena<U>(0x14448 + i * 0x80) = ic_p(0x14800 + i * 0x20), *arena<U>(0x1443c + i * 0x80) = ic_p(0x14810 + i * 0x20);
        for (U j = 0; j < 8; j++) *arena<U>(0x14600 + i * 0x20 + j * 4) = ic_p(0x17000 + (i * 8 + j) * 0x80), *arena<U>(0x14680 + i * 0x20 + j * 4) = r.range(0, 1) ? ~0u : r.next();
        for (U j = 0; j < 8; j++) *arena<U>(0x14800 + i * 0x20 + j * 4) = ic_p(0x14900 + (i * 8 + j) * 0x20), *arena<U>(0x1490c + (i * 8 + j) * 0x20) = (U)r.range(1, 2), *arena<U>(0x14910 + (i * 8 + j) * 0x20) = (r.next() & ~0x9004u) | (const U[]){0, 0, 0, 0x8000, 0x1000, 4, 4}[r.range(0, 6)];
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
            {0x946be0, alkanet_wall, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, {all_there, {0x809210, (void *)alkanet_past}, AUC(494470, AuAt<AU_A>), AU(494f10, AuAny, AuW, AuW, AuW), {0x93d870, (void *)alkanet_halves}, AU(910100, AuFirst, AuW, AuW), AU(942320, AuAny, AuW, AuW), AU(93cd30, AuAny, AuW, AuW)}, {0x12f468c}, 20000},
            {0xc39f50, alkanet_texts, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, wordy_texts({all_there, bytes_room, {0xbcdfd0, (void *)re_alloc}, {0xbe5020, (void *)alkanet_file}, AU(c38170, AuAny, AuW), AU(c382d0, AuAny, AuW), AU(c37f00, AuUpTo<2>, AuW), AU(c37d70, AuAny, AuW, AuW), {0xc38ab0, (void *)alkanet_text}, AU(c377c0, AuAny, AuW, AuW)}), {}, 20000},
            {0xbaba80, alkanet_out_of, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({all_there, {0xbaa5e0, (void *)alkanet_where}, {0xbab1b0, (void *)alkanet_out}, {0xbab6f0, (void *)alkanet_way}, AU(6a65b0, AuAny, AuW), {0x6a6ac0, (void *)alkanet_asks}}), {}, 3000},
            {0xc4da10, alkanet_pairs, answers_two, wordy_texts({all_there, bytes_room, {0xbd0520, (void *)h9c_no_bytes}, {0xde22df, (void *)alkanet_ordered}, AU(c48bd0, AuAny, AuW, AuW)}), {}, 20000},
            {0xb9d240, alkanet_plan, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]), 0u; }, {all_there, {0x843900, (void *)alkanet_no_area}}, {}, 20000},
            {0xbe29e0, alkanet_group, answers_two, {all_there, {0xbcdfd0, (void *)re_alloc}, AU(be2450, AuAny, AuW, AuW, AuW), {0xc09bb0, (void *)alkanet_room}, AU(c09bd0, AuAny, AuW, AuW), AU(be28a0, AuFirst, AuW, AuW, AuW), {0xc4ddb0, (void *)&alkanet_kept<0xc4ddb0, 0>}, AU(c4da10, AuAny, AuW, AuW, AuW), {0xc4e040, (void *)alkanet_steps}}, {}, 20000},
            {0xcf0da0, alkanet_mesh, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, {{0x402c40, (void *)willow_colour}, {0x5bab50, (void *)kelp_begun}, {0x8534a0, (void *)alkanet_look}, AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW), AUF(bffb60, AuAt<0x15040>, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}}, {0x13d0db8}, 20000},
            {0x853af0, alkanet_ground, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AU(cc1c60, AuUpTo<2>, AuW), AU(84d3a0, AuAny, AuW, AuW, AuW), AU(84d470, AuAny, AuW, AuW), AUC(425920, AuAt<AU_A>), AU(9f8b40, AuAny, AuW, AuW, AuW), {0x431070, (void *)alkanet_plain}, {0x8534a0, (void *)alkanet_look}, AU(cd6480, AuAny, AuW), AU(857be0, AuAny, AuW, AuW, AuW), AU(858300, AuAny, AuW, AuW), AU(858380, AuAny, AuW, AuW), AU(858970, AuAny, AuW, AuW), AU(858e50, AuAny, AuW, AuW), AU(859d60, AuAny, AuW, AuW)}, {0x13d0db8}, 30000},
            {0xc59ab0, alkanet_search, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, wordy_texts({all_there, bytes_room, {0xbd0520, (void *)h9c_no_bytes}, {0xbcf040, (void *)alkanet_same}, {0xbcfbf0, (void *)alkanet_long}, {0xbd0e90, (void *)alkanet_rest}, AU(c59170, AuAny, AuW)}), {}, 20000},
            {0x9673f0, alkanet_sorted, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, {{0x966da0, (void *)alkanet_merged}, AU(966e40, AuAny, AuW, AuW, AuW), {0x967360, (void *)alkanet_grown}, unlinked, AU(9659a0, AuAny, AuW)}, {0x1106d98, 0x1106d9c}, 20000},
            {0x5766d0, alkanet_guest, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {ALKANET_MOVED(56f080), ALKANET_MOVED(5613a0), ALKANET_MOVED(561420), ALKANET_MOVED(565a60), ALKANET_MOVED(574740), ALKANET_MOVED(56f5c0), ALKANET_MOVED(566cd0), ALKANET_MOVED(561b80), ALKANET_MOVED(574950), ALKANET_MOVED(56f710), ALKANET_MOVED(56f8a0), ALKANET_MOVED(567c60), ALKANET_MOVED(567e40), ALKANET_MOVED(567fa0), ALKANET_MOVED(568350), ALKANET_MOVED(568150), ALKANET_MOVED(568670), ALKANET_MOVED(56f930), ALKANET_MOVED(56fa10), ALKANET_MOVED(55f9a0), ALKANET_MOVED(55f9d0), ALKANET_MOVED(568860), ALKANET_MOVED(576270), {0x56fb20, (void *)alkanet_felt}, AU(5703e0, AuAny, AuW, AuW, AuIn<8>), AU(561d70, AuAny, AuW, AuW, AuIn<8>), AU(560f80, AuAt<AU_A>, AuW), AU(bb4280, AuAt<AU_B>, AuW), AU(bb3e70, AuAt<AU_B>, AuW), ALKANET_MOVED(5706d0), ALKANET_MOVED(570b40), AU(5665f0, AuAny, AuW, AuW, AuIn<8>), ALKANET_MOVED(566e00), AU(567390, AuAny, AuW, AuW, AuIn<8>), AU(576d40, AuAny, AuW, AuW, AuW, AuW), AU(57a640, AuAny, AuW, AuW, AuW, AuW), AU(567720, AuAny, AuW, AuW, AuIn<8>), ALKANET_MOVED(55f940)}, {0x12f5608}, 50000},
            {0x8fd290, alkanet_sprites, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U))fn)(a[0], a[1], a[2]), 0u; }, {{0xbec340, (void *)alkanet_corners}, AUF(bffb60, AuAt<0x15040>, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}}, {0x13d0db8}, 10000},
            {0xc3bb50, alkanet_archive, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); }, wordy_texts({all_there, {0xbcec90, (void *)alkanet_kind}, {0xbda9c0, (void *)alkanet_hash}, {0xde22df, (void *)alkanet_ordered}, AU(c3ace0, AuUpTo<2>, AuW, AuW)}), {}, 50000},
            {0x88d700, alkanet_models, [](void *fn) { return ((void(__stdcall *)(U))fn)(arena<U>(0x60)[0]), 0u; }, {AU(855a20, AuAny, AuW, AuW, AuW), {0x856400, (void *)alkanet_another}, AU(854a20, AuAny, AuW, AuW, AuW, AuW), AU(8536c0, AuAny, AuW, AuW), AU(853ae0, AuAny, AuW), AU(853ad0, AuAny, AuW), AU(856440, AuAny, AuW), AU(853ac0, AuAny, AuW), AU(853ab0, AuAny, AuW)}, {0x130bbf8}, 30000},
        });
    }
#endif
