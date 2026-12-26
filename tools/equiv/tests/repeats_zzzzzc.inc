// Twelve larger functions: a sound's steps, effects made, a model placed from a pool, a library ended, sprites drawn, a shader's values named, riders' thoughts, a marker drawn, a seat taken, a film opened, a scene copied, a challenge looked at (forever/src/rewrite/repeats_zzzzzc.cpp).
#if EQUIV_PART == 1
// a sound: what it is made to do changes what it is to do next
static void crest_stirred(U state) {
    static const U MORE[] = {1u << 1, 1u << 14, 1u << 15, 1u << 16, 1u << 17, 1u << 18, 1u << 19, 1u << 9, 1u << 10, 1u << 5, 1u << 30, 0, 0, 0, 1u << 1, 1u << 2};
    U &f = ic_self(0x10);
    f |= MORE[dev_next() % 16];
    if (dev_next() % 5 == 0) f &= ~(1u << 4);
    if (state == 2) f &= ~4u;
    if (f & 4) f &= ~(1u << 17);
    if (dev_next() % 6 == 0) ic_self(0xe4) = dev_next() % 2;
}
static U __thiscall crest_steps(U self, U state) { return h6_note<7002859>(self, state), crest_stirred(state), dev_next(); }
static U __fastcall crest_before(U self) { return dev_note(0xc51b10, self), ic_self(0xb4) = dev_next() % 5 == 0, dev_next(); }
static U __thiscall crest_moves(U now, U *part) { return h6_note<0xc51e00>(now, (U)(uintptr_t)part), part[5] = dev_next() % 4, part[6] = dev_next() % 9, part[3] = part[6] - part[5] + (dev_next() % 4 == 0), dev_next(); }
static U __fastcall crest_after(U self) { return dev_note(0xc51c80, self), ic_self(0xe4) = dev_next() % 3 ? 0 : 5, dev_next(); }
static void crest_sound(Rng &r) {
    static const U WHICH[] = {0, 1, 2, 3, 0xff}, STATES[] = {0, 2, 5, 5, 10, 3, 1};
    strewn_args(r, 1), arena<U>(0x60)[0] = (r.next() & ~0xffu) | WHICH[r.range(0, 4)], rpv_global(0x13e6c38) = r.range(0, 5) ? 0 : r.next(), rpv_global(0x13e6c58) = r.next(), rpv_global(0x13e6ca8) = (r.next() & ~0xffu) | (U)(r.range(0, 9) == 0), rpv_global(0x13e6c98) = ic_p(IC_SELF);
    for (U k = 0; k < 4; k++) rpv_global(0x13e6bb8 + k * 4) = ic_p(IC_SELF);
    rpv_global(0x13e6c60) = r.range(0, 2) == 0, rpv_global(0x13d2ebc) = ic_p(AU_A), rpv_global(0x13e6c50) = r.range(0, 1) ? 0 : 5, ic_self(0x88) = 6 + (U)r.range(0, 9), *arena<U>(AU_A + 0x2c) = r.next(), rpv_global(0x13e6c5c) = *arena<U>(AU_A + 0x2c) - (U)r.range(0, 12);
    rpv_global(0x10f3204) = r.next(), rpv_global(0x10f32d4) = ic_p(0x14000), rpv_global(0x10f32d8) = ic_p(0x14040), rpv_global(0x10f32d0) = 5, rpv_global(0x10f32dc) = (U)r.range(0, 4);
    ic_self(0x10) = r.next() & r.next(), ic_self(0x14) = STATES[r.range(0, 6)], ic_self(0xe4) = (U)r.range(0, 1), ic_self(0x68) = r.range(0, 1) ? ~0u : r.next(), ic_self(0x34) = aspen_or_none(r, AU_B);
    if (r.range(0, 1)) ic_self(0x10) &= ~(1u << 5);
    if (r.range(0, 1)) ic_self(0x10) &= ~(1u << 1);
    if (ic_self(0x10) & 4) ic_self(0x10) &= ~(1u << 17);
    rpq_table(IC_SELF, swift_table(0), {{0, (void *)&crest_steps}}), rpq_table(AU_B, swift_table(1), {AUV(4, 7002860, AuAny, AuW, AuW)});
}
// effects
static void crest_effects(Rng &r) {
    brief_fresh(r), nt_handles(), whin_object(r, 0x12f523c, AU_A), ic_self(0x40) = r.range(0, 5) ? r.next() | 1 : r.next() & ~1u, ic_self(0x5c) = (U)r.range(-1, 3), ic_self(0x58) = ic_p(0x14000);
    for (U k = 0; k < 4; k++) quick_link(k == 3 ? 0x70 : 0x14000 + k * 0x14 - IC_SELF, k), *arena<U>(k == 3 ? IC_SELF + 0x74 : 0x14004 + k * 0x14) = ic_p(0x1c200 + k * 0x10), *arena<U>(0x1c20c + k * 0x10) = r.range(0, 2) ? 0 : r.next() | 1;
}
// a pool
static U __thiscall crest_grown(U *self, U many) { h6_note<0x40c6a0>((U)(uintptr_t)self, many); if (dev_next() % 4) self[3] += 1 + dev_next() % 2; return dev_next(); }
static void crest_pool(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x14b00), arena<U>(0x60)[1] = ic_p(0x14a00), rpv_global(0x10ec9e4) = r.next();
    const U many = (U)r.range(0, 4);
    ic_self(0) = ic_p(0x14000), ic_self(4) = ic_p(0x14804), ic_self(8) = r.range(0, 1) || !many ? many : (U)r.range(0, (int)many - 1), ic_self(0xc) = many, ic_self(0x10) = ic_p(0x14900), ic_self(0x14) = ic_p(0x14c00);
    for (U k = 0; k < 8; k++) *arena<U>(0x14800 + k * 4) = (U)r.range(0, 5), *arena<U>(0x14900 + k * 4) = r.next(), *arena<U>(0x14c00 + k * 4) = r.range(0, 1) ? ic_p(0x14c40 + k * 4) : 0, *arena<float>(0x14c40 + k * 4) = (float)r.range(1, 9);
}
// a library ended
static void crest_style(Rng &r) {
    brief_fresh(r), nt_handles(), ic_self(0x94) = (U)r.range(-1, 3);
    for (U k = 0; k < 5; k++) quick_link(0x98 + k * 0x14, k);
}
// sprites
static U __fastcall crest_left(U all) { return dev_note(0xbe86e0, all), (*arena<U>(0x70))--; }
static U __fastcall crest_next(U all) { return dev_note(0xbe8400, all), ic_p(0x14000 + dev_next() % 3 * 0x10); }
static U __thiscall crest_state(U *, const U *layer, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(0x431070, *layer), dev_next(); }
static void crest_sprites(Rng &r) {
    strewn_args(r, 2), *arena<U>(0x70) = (U)r.range(0, 3), rpv_global(0x13d0db8) = ic_p(0x14f00), rpv_global(0x13d0e34) = r.next();
    for (U k = 0; k < 3; k++) *arena<U>(0x14000 + k * 0x10) = ic_p(0x14100 + k * 0x40), *arena<U>(0x14004 + k * 0x10) = ic_p(0x14200 + k * 0x10), *arena<U>(0x1400c + k * 0x10) = (U)r.range(-1, 4), *arena<U>(0x14130 + k * 0x40) = (r.next() & 0xffff0000) | (U)r.range(1, 0xffff), *arena<U>(0x14134 + k * 0x40) = ic_p(0x14240 + k * 4), *arena<U>(0x14240 + k * 4) = ic_p(0x14250 + k * 4), *arena<U>(0x14250 + k * 4) = ic_p(0x14260 + k * 4), *arena<U>(0x14260 + k * 4) = r.next();
    for (U k = 0; k < 12; k++) *arena<U>(0x14200 + k * 4) = ic_p(0x14300 + (U)r.range(0, 5) * 0x80);
    for (U at : {AU_A, AU_B, AU_C}) *arena<U>(at + 4) = (r.next() & 0xffff0000) | (U)r.range(1, 3);
    rpq_table(AU_A, swift_table(0), {AUV(0, 7002861, AuAny, AuW, AuW), AUV(8, 7002862, AuMaybe<0x16800>, AuW, AuW, AuW, AuW), AUV(0xc, 7002863, AuAny, AuW)});
    rpq_table(AU_B, swift_table(1), {AUV(0, 7002864, AuAny, AuW, AuW), AUV(8, 7002865, AuMaybe<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 7002866, AuAny, AuW)}), rpq_table(AU_C, swift_table(2), {AUV(4, 7002867, AuAny, AuW)});
    rpq_table(0x14f00, swift_table(3), {AUV(0xb0, 7002868, AuAny, AuW, AuW, AuW), AUV(0xac, 7002869, AuAny, AuW, AuW, AuW), AUV(0xb8, 7002870, AuAny, AuW, AuW, AuIn<16>), AUV(0x44, 7002871, AuAny, AuW, AuW)});
}
// a shader's values
static void __stdcall crest_shapes(U all, U size, U many, U make) { h6_note<0x402b90>(all, size, many, make); }
static void crest_values(Rng &r) {
    static const uint8_t WHAT[] = {2, 0x1d, 0x25, 7, 0x1d, 2}, MANY[] = {0, 1, 1, 0x7f, 0x80, 0x85, 0xff, 2};
    strewn_args(r, 6), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14100), arena<U>(0x60)[2] = (U)r.range(0, 5), arena<U>(0x60)[3] = ic_p(0x14040), arena<U>(0x60)[4] = ic_p(0x14140), arena<U>(0x60)[5] = (U)r.range(0, 4);
    for (U k = 0; k < 0x30; k++) apt_set(0x14000 + k * 2, WHAT[r.range(0, 5)]), apt_set(0x14001 + k * 2, MANY[r.range(0, 7)]);
    for (U k = 0; k < 0x20; k++) *arena<U>(0x14100 + k * 4) = r.range(0, 3) ? (U)(uintptr_t)re_one_of(RE_WORDS) : 0;
}
// riders
static void crest_riders(Rng &r) {
    static const U HOWS[] = {4, 4, 4, 4, 0x10, 0x10, 3};
    strewn_args(r, 1), nt_handles(), rpv_global(0x130654c) = 0, broom_kind(0x10e00, 1, 0, 0), ic_self(0x48) = (U)r.range(1, 3), ic_self(0x60) = ic_p(0x16000), ic_self(0x50) = ic_p(0x1c240), *arena<U>(0x1c24c) = ic_p(0x14000), ic_self(0x7c) = r.range(0, 2) ? 0x10 : 4;
    for (U k = 0; k < 3; k++) {
        const U guest = 0x14000 + k * 0x600;
        aspen_class(guest, swift_table(0), {}), *arena<U>(0x16004 + k * 0x14) = ic_p(0x1c200 + k * 0x10), *arena<U>(0x1c20c + k * 0x10) = ic_p(guest), quick_link(guest + 0x1bc - IC_SELF, k);
        *arena<U>(guest + 0x190) = HOWS[r.range(0, 6)], *arena<U>(guest + 0x194) = r.range(0, 4) ? 2 : 1, apt_byte(r, guest + 0x544, 1);
    }
}
// a marker
static void crest_marker(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x14000), rpv_global(0x13d0db8) = ic_p(0x14f00), rpv_global(0x13d0e34) = r.next(), rpq_table(0x14f00, swift_table(0), {AUV(0xa4, 7002872, AuAny, AuW, AuW, AuW), AUV(0xac, 7002873, AuAny, AuW, AuW, AuW)});
}
// a seat
static void __fastcall crest_uses(U *uses) { dev_note(0x5d10b0, 1); for (U k = 0; k < 10; k++) uses[k] = dev_next() % 3; }
static void crest_seat(Rng &r) {
    static const U GROUPS[] = {0, 0, 0, 1, 2, 5, 6, 0x1d, 0x43};
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14100), arena<U>(0x60)[1] = ic_p(0x14200), *arena<U>(IC_SELF - 4) = ic_p(0x14000), *arena<U>(0x14004) = (U)r.range(0, 9) * 4, *arena<U>(0x14218) = r.range(0, 9) ? ic_p(0x14300) : 0, *arena<U>(0x14308) = ic_p(0x14400);
    apt_byte(r, 0x14330, 1), *arena<U>(0x14334) = r.range(0, 1) ? r.next() : 0, *arena<U>(0x1433c) = r.range(0, 1) ? r.next() : 0, *arena<U>(0x14410) = GROUPS[r.range(0, 8)], *arena<U>(0x14448) = aspen_id(r) * (U)r.range(0, 1), *arena<U>(0x14464) = aspen_id(r) * (U)r.range(0, 1), apt_byte(r, 0x141b4, 1), apt_byte(r, IC_SELF + 0x50, 1);
    if (r.range(0, 2)) *arena<U>(0x1441c) &= ~0x20u;
    for (U at : {0xd4u, 0xd8u, 0xdcu, 0xe0u, 0x134u, 0x138u, 0x13cu, 0x140u}) *arena<U>(0x14500 + at) = ic_p(0x14400 + (r.range(0, 3) == 0) * 0x80);
    ic_self(0xc) = ic_p(0x14680), ic_self(0x14) = ic_p(0x146c0), apt_set(0x14901, (uint8_t)r.range(0, 4));
    for (U k = 0; k < 6; k++) {
        const U was = 0x14700 + k * 0x20, its = 0x14a00 + k * 0x40;
        *arena<U>(0x14680 + k * 4) = r.range(0, 1) ? ic_p(was) : 0, *arena<U>(0x146c0 + k * 4) = r.range(0, 3) ? ic_p(was) : 0, *arena<U>(was + 0x18) = ic_p(its), *arena<U>(its + 8) = ic_p(0x14400 + (U)r.range(0, 1) * 0x80), *arena<U>(its + 0x34) = r.range(0, 1) ? r.next() : 0, *arena<U>(its + 0x3c) = r.range(0, 1) ? r.next() : 0;
    }
}
// a film
static U crest_how() { return dev_next() % 14 ? dev_next() >> 1 : dev_next() | 0x80000000; }
template <U AT> static U __stdcall crest_let_go(U self) { return dev_note(AT, self), dev_next(); }
static U __stdcall crest_asked(U self, U name, U *to) { h6_note<7002874>(self, name); const U how = crest_how(); if (!(how >> 31)) *to = ic_p(AU_B + (name & 0xf0) / 4 % 0x40); return how; }
static U __stdcall crest_filter(U self, U filter, U name) { return h6_note<7002875>(self, filter, name), crest_how(); }
static U __stdcall crest_file(U self, const uint16_t *path, U more) { h6_note<7002876>(self, more); for (U k = 0; k < 0x60; k++) { dev_note(7002876, path[k]); if (!path[k]) break; } return crest_how(); }
static U __stdcall crest_begun(U a, U b) { return h6_note<0xf26440>(a, b), dev_next(); }
static U __stdcall crest_graph(U what, U in, U how, U name, U *to) { h6_note<0xf26438>(what, in, how, name); const U said = crest_how(); if (!(said >> 31)) *to = ic_p(AU_A); return said; }
static U *__thiscall crest_player(U *room, U device, U a, U *how) { return h6_note<0xc194c0>((U)(uintptr_t)room, device, a), *how = crest_how(), room[3] = ic_p(swift_table(1)), room; }
static void crest_film(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = r.range(0, 4) ? (U)(uintptr_t)re_one_of(RE_WORDS) : 0, rpv_global(0x13d0db8) = r.next(), rpv_global(0x10f2f6c) = r.next(), rpv_global(0xf26440) = (U)(uintptr_t)&crest_begun, rpv_global(0xf26438) = (U)(uintptr_t)&crest_graph;
    rpq_table(AU_A, swift_table(0), {{0, (void *)&crest_asked}, {8, (void *)&crest_let_go<7002877>}, {0xc, (void *)&crest_filter}, {0x34, (void *)&crest_file}}), rpq_table(AU_C, swift_table(1), {{8, (void *)&crest_let_go<7002878>}});
    for (U k = 0; k < 0x40; k += 4) rpq_table(AU_B + k, swift_table(2), {{8, (void *)&crest_let_go<7002879>}});
}
// a scene (made anew by what eax and edi hold)
static U __cdecl crest_anew(U one, U into) { return dev_note(0xbe6480, into), dev_note(0xbe6481, h6_at((void *)(uintptr_t)one)), dev_next() % 5 ? ic_p(0x144c0) : 0; }
__attribute__((naked)) static void crest_made_anew() {
    __asm__("pushl %%eax\n\tpushl %%edi\n\tcall %P0\n\taddl $8, %%esp\n\tretl" : : "i"(&crest_anew));
}
static U __thiscall crest_kind(U self) { return h6_note<7002880>(self), dev_next() % 3 ? 7 : dev_next() % 9; }
static U __thiscall crest_told(U kept, U i, const uint8_t *told) { return h6_note<0xbe63b0>(kept, i, told[0], told[1], *(const U *)(told + 4)), dev_next(); }
static void crest_scene(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14030) = (r.next() & 0xffff0000) | (U)r.range(0, 3), *arena<U>(0x14034) = ic_p(0x14100), ic_self(0x24) = (U)r.range(4, 40);
    for (U k = 0; k < 3; k++) {
        *arena<U>(0x14100 + k * 4) = ic_p(0x14200 + k * 0x10), *arena<U>(0x14200 + k * 0x10) = ic_p(0x14300 + k * 0x20), *arena<U>(0x14204 + k * 0x10) = (U)r.range(0, 4);
        for (U j = 0; j < 4; j++) *arena<U>(0x14300 + k * 0x20 + j * 4) = ic_p(0x14400 + (U)r.range(0, 5) * 0x20);
    }
    for (U k = 0; k < 7; k++) rpq_table(0x14400 + k * 0x20, swift_table(0), {{0x40, (void *)&crest_kind}, AUV(0x48, 7002881, AuAny, AuW), AUV(0x4c, 7002882, AuAny, AuW)});
}
// a challenge
static U __thiscall crest_aim(U all, U what, U which) { return h6_note<0x6c8180>(all, what, which), dev_next() % 4 ? ic_p(0x14200 + dev_next() % *arena<U>(0x78) * 0x40) : 0; }
static U __thiscall crest_trains(U part, U *trains) { return h6_note<0x6d10d0>(part), trains[0] = dev_next() % 9 ? ic_p(0x14400 + dev_next() % 3 * 0x10) : 0, trains[1] = trains[0] ? dev_next() % 4 : 0, dev_next(); }
static U __thiscall crest_longer(U *all, U many) { return dev_note(0x6c3b30, many), all[0] = ic_p(0x14600), all[1] = many, dev_next(); }
static U __fastcall crest_after_train(U train) { return dev_note(0x4bf970, train), dev_next() % 4 ? ic_p(0x14100 + dev_next() % 3 * 0x40) : 0; }
static U *__thiscall crest_words(U self, U *to) { return dev_note(0x6c6050, self), *to = dev_next() % 3 ? wordy_any() : wordy_text(""), to; }
static void crest_challenge(Rng &r) {
    brief_fresh(r), rpv_global(0x1305e98) = 0, rpv_global(0x12f5544) = 1, broom_kind(0x10e00, 1, 1, 0), broom_kind(0x10f00, 0, 0, 0), rpv_global(0x1305e20) = r.next(), rpv_global(0x12f4e4c) = ic_p(AU_C), *arena<U>(AU_C + 0x64) = ic_p(0x14000);
    *arena<U>(0x14000) = r.range(0, 5) ? r.next() | 1 : 0, *arena<U>(0x14008) = r.range(0, 5) ? ic_p(0x14100) : 0, ic_self(0x44) = r.range(0, 9) ? 2 : (U)r.range(0, 4), ic_self(0x8c) = aspen_id(r), *arena<U>(0x78) = (U)r.range(1, 3);
    const auto rides = std::pair<U, void *>{4, (void *)&broom_class<0x10e00>}, others = std::pair<U, void *>{4, (void *)&broom_class<0x10f00>};
    for (U k = 0; k < 3; k++) rpq_table(0x14100 + k * 0x40, swift_table(0), {k == 2 ? others : rides});
    const U which = (U)r.range(0, 1);
    rpq_table(0x14200, swift_table(1), {rides, AUV(0x24, 7002883, AuYes, AuW)}), rpq_table(0x14240, swift_table(1 + which), {which ? others : rides, AUV(0x24, 7002884, AuYes, AuW)}), rpq_table(0x14280, swift_table(3), {others, AUV(0x24, 7002885, AuUpTo<2>, AuW)});
    for (U k = 0; k < 16; k++) *arena<U>(0x14400 + k * 4) = ic_p(0x14100 + (U)(r.range(0, 5) == 0) * 0x40);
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
            {0xc52570, crest_sound, [](void *fn) { return ((void(__fastcall *)(U))fn)(*arena<U>(0x60)), 0u; }, {{0xc51b10, (void *)crest_before}, {0xc51e00, (void *)crest_moves}, {0xc51c80, (void *)crest_after}, AU(c50a80, AuAny, AuW, AuW), AU(c51760, AuAny, AuW)}, {0x13e6c38, 0x13e6c58, 0x13e6ca8, 0x13e6c98, 0x13e6bb8, 0x13e6bbc, 0x13e6bc0, 0x13e6bc4, 0x13e6c60, 0x13e6c5c, 0x13d2ebc, 0x13e6c50, 0x10f3204, 0x10f32d4, 0x10f32d8, 0x10f32dc, 0x10f32d0}, 20000},
            {0x54e360, crest_effects, nothing, {all_there, handle, let_go, AU(54bc30, AuAny, AuW, AuW, AuW, AuW), AUC(9c5560, AuAny), AU(9c5d50, AuAny, AuW, AuW), AU(9d4e40, AuAny, AuW, AuW)}, {0x12f523c}, 10000},
            {0x40d540, crest_pool, answers_four, {{0xbcdfc0, (void *)aspen_dirty}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x40c6a0, (void *)crest_grown}, AU(cd8a60, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(cd88e0, AuAny, AuW, AuW), AU(cd8160, AuAny, AuW, AuW), AU(cd8150, AuAny, AuW, AuW), AU(40b550, AuUpTo<4>, AuW, AuW), AU(40bc00, AuAny, AuW, AuW, AuW), AU(cd90e0, AuAny, AuW, AuW, AuW)}, {0x10ec9e4}, 20000},
            {0xa2c000, crest_style, nothing, {let_go, {0xbd9ad0, (void *)spelt_none}, AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), AU(bdbe60, AuAny, AuW, AuW), AU(bd9d20, AuAny, AuW, AuIn<1>), source_gone, AU(440ed0, AuAny, AuW)}, {}, 5000},
            {0x431810, crest_sprites, given_two, {{0xbe86e0, (void *)crest_left}, {0xbe8400, (void *)crest_next}, AU(be8230, AuAny, AuW, AuW, AuW), AUF(bec340, AuAt<AU_A>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_B>, AuW, AuW), AU(42f320, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUF(be8fe0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0x431070, (void *)crest_state}, AU(42ff30, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x13d0db8, 0x13d0e34}, 20000},
            {0xc4a380, crest_values, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, wordy_texts({all_there, {0xbcdfd0, (void *)re_alloc}, {0xddcf99, (void *)reef_names}, {0x402b90, (void *)crest_shapes}, {0xbd0520, (void *)h9c_no_bytes}}), {}, 20000},
            {0x77d630, crest_riders, given, {odds, handle, let_go, AU(8b2170, AuMaybe<AU_B>, AuW, AuW), AU(8b0380, AuUpTo<2>, AuW), AU(8b03b0, AuAny, AuW), AU(8b3db0, AuAny, AuW, AuW), AU(77cc80, AuUpTo<2>, AuW, AuW, AuB), AU(8b2210, AuYes, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), {0x75ae10, (void *)&auc_assigned<0x75ae10>}}, {0x130654c}, 20000},
            {0x9ff7c0, crest_marker, given_four, {AU(ceff50, AuAny, AuW, AuIn<16>, AuW), AUC(425920, AuAny), AU(9fba50, AuAny, AuW, AuW)}, {0x13d0db8, 0x13d0e34}, 2000},
            {0x5d2170, crest_seat, answers_two, {AU(5cfb10, AuYes, AuW, AuW), AU(5d0c80, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(59ad20, AuAt<0x14500>, AuW), {0x5d10b0, (void *)crest_uses}, AU(5d04a0, AuAny, AuW, AuIn<10>), AU(5d1370, AuYes, AuIn<10>), AU(5d1670, AuUpTo<5>, AuIn<10>), AU(5d1bd0, AuUpTo<5>, AuIn<10>, AuW, AuW), AU(bc92e0, AuUpTo<2>, AuW, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x14900>, AuW), AU(5d0640, AuAny, AuW)}, {}, 30000},
            {0xc1a4f0, crest_film, [](void *fn) { return ((U(__fastcall *)(U))fn)(*arena<U>(0x60)); }, wordy_texts({all_there, room, {0xc194c0, (void *)crest_player}, AU(c1a310, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW), AUC(dde54d, AuAny, AuW, AuW)}), {0x13d0db8, 0x10f2f6c, 0xf26440, 0xf26438}, 10000},
            {0xbe70d0, crest_scene, answers_two, {{0xbcdfc0, (void *)aspen_dirty}, {0xbcdfd0, (void *)aspen_dirty}, AU(416110, AuAny, AuW, AuH, AuH, AuH, AuH, AuH, AuH, AuH, AuH, AuH, AuH, AuH, AuH, AuH, AuH, AuH, AuH), AU(413e40, AuAny, AuW, AuH), {0xbe6480, (void *)crest_made_anew}, {0xbe63b0, (void *)crest_told}}, {}, 10000},
            {0x6c61e0, crest_challenge, nothing, wordy_texts({all_there, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW), called, ref_gone, box, {0x6a6ac0, (void *)nb_told}, {0x6c8180, (void *)crest_aim}, {0x6d10d0, (void *)crest_trains}, {0x6c3b30, (void *)crest_longer}, {0x4bf970, (void *)crest_after_train}, AU(6c3870, AuAny, AuW, AuW), {0x6c6050, (void *)crest_words}}), {0x1305e98, 0x12f5544, 0x1305e20, 0x12f4e4c}, 20000},
        });
    }
#endif
