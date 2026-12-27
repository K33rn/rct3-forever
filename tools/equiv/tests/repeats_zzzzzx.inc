// Forty-two functions: things drawn, kinds read, windows ended, a piece numbered, sounds, options, land that is free, buttons, tabs, names cut short, buffers, seats, choices, animals followed,
// turns, fences, cards asked, lists, names placed, paths, wishes, models, pictures, particles, rows of flags (forever/src/rewrite/repeats_zzzzzx.cpp).
#if EQUIV_PART == 1
template <U SIZE> static void *__cdecl lovage_alloc(U size) { return size == SIZE && dev_next() % 4 == 0 ? (dev_note(0xbcdfc1, size), nullptr) : re_alloc(size); }   // (none at times, for that size only)
static void lovage_ref(U at, U handle, U k) { rpq_table(at, swift_table(5), {AUV(0, 7003190, AuAny, AuW)}), *arena<U>(at + 4) = ic_p(handle), clover_ring(at + 8, 0x1c300 + k * 0x10); }   // (a reference of its own, in a list)
template <U AT, U THERE> static U __thiscall lovage_sized(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), list[0] = ic_p(THERE), list[1] = many, dev_next(); }
static void lovage_drawn(Rng &r) {
    strewn_args(r, 0);
    for (U at : {0x118u, 0xf8u, 0xd8u, 0xb8u, 0x98u, 0x78u, 0x60u, 0x40u, 0x28u}) ic_self(at) = (U)r.range(-2, 3);
}
// a kind read
static U *__thiscall lovage_kind(U *to, U name, U how) { dev_note(0xbec4b0, name), dev_note(0xbec4b0, how); for (U k = 0; k < 5; k++) to[k] = dev_next(); return to; }
static U __thiscall lovage_kind_kept(U to, const U *from) { h6_note<0xbec600>(to); for (U k = 0; k < 4; k++) dev_note(0xbec600, from[k]); return dev_next(); }
static U __thiscall lovage_kind_gone(const U *kind) { return dev_note(0xbec5e0, kind[0]), dev_next(); }
static U __thiscall lovage_kind_known(U all, U name, const U *its) { return h6_note<0x805ec0>(all, name, *its), dev_next(); }
static void lovage_read(Rng &r) { strewn_args(r, 3), burdock_maker(r, 0x130ac04), rpv_global(0x130ac0c) = r.next(), rpv_global(0x130ac08) = aspen_or_none(r, 0x14000); }
static void lovage_water(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13ce65c) = aspen_or_none(r, 0x14000), rpv_global(0x13ce668) = r.next(), ic_self(0x1094) = aspen_or_none(r, 0x14100);
    for (U at : {0x1088u, 0x107cu, 0x64u, 0x38u, 0x20u, 0x14u, 8u}) ic_self(at) = aspen_id(r);
}
// a piece by numbers
static void lovage_piece(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x15000), ic_self(8) = ic_p(0x14000), apt_byte(r, IC_SELF + 0x20, 1), ic_self(0x50) = ic_p(0x14200), ic_self(0x90) = ic_p(0x14400), rpv_global(0x10edca8) = (U)r.range(0, 1);
    for (U at : {0x14000u, 0x14200u, 0x14400u}) *arena<U>(at + 0x18) = r.range(0, 3) ? r.next() | 0x400000 : r.next() & ~0x400000u, *arena<U>(at + 0xe4) = (U)r.range(1, 5), *arena<U>(at + 0x170) = r.range(0, 1) ? r.next() | 1 : 0;
}
static U __thiscall lovage_sound(U *self, U a, U b, U c, U d, U e, U f) { return h6_note<0x47d160>((U)(uintptr_t)self, a, b, c, d, e, f), self[3] = ic_p(0x15000), self[4] = dev_next() & 0x00ff00ff, self[4] |= dev_next() % 2 << 8, self[6] = dev_next() % 4, (U)(uintptr_t)self; }
static void lovage_faded(Rng &r) { strewn_args(r, 6), comfrey_loud(r), burdock_maker(r, 0x12f017c), rpv_global(0x10ec9e8) = r.next(); }
// windows ended
static void lovage_scenery(Rng &r) {
    strewn_args(r, 0), ic_self(0x178) = comfrey_thing(r, 0x14c00), ic_self(0x17c) = comfrey_thing(r, 0x14c10), ic_self(0x184) = (U)r.range(-1, 4), ic_self(0x180) = (int)ic_self(0x184) > 0 ? ic_p(0x14004) : aspen_or_none(r, 0x14004), ic_self(0x174) = wordy_any();
    for (U k = 0; k < 4; k++) *arena<U>(0x14004 + k * 0x44) = comfrey_thing(r, 0x14d00 + k * 0x20), *arena<U>(0x14008 + k * 0x44) = comfrey_thing(r, 0x14d10 + k * 0x20);
}
static void lovage_options(Rng &r) { strewn_args(r, 0), rpv_global(0x1103c58) = r.range(0, 5) != 0; }
static void lovage_chosen(Rng &r) {
    static const uint8_t WINDOWS[] = {0x94, 0x84, 0x80, 0x7c, 0x90, 0x8c, 0x88};
    strewn_args(r, 0), rpv_global(0x1306344) = ic_p(0x14000), ic_self(0x1c) = ic_p(0x14100), ic_self(0x78) = ic_p(0x14200), ic_self(0x9c) = ic_p(0x14500), *arena<U>(0x1433c) = ic_p(0x14400);
    rpq_table(0x14100, swift_table(0), {AUV(0, 7003191, AuAny, AuW, AuW), AUV(0xfc, 7003192, AuAny, AuW)}), comfrey_ended(0x14200, swift_table(6)), rpq_table(0x14400, swift_table(1), {AUV(0x10, 7003193, AuAny, AuW)});
    for (U k = 0; k < 7; k++) ic_self(WINDOWS[k]) = comfrey_thing(r, 0x14600 + k * 0x10);
}
static void lovage_paint(Rng &r) {
    static const uint16_t WINDOWS[] = {0x10c, 0x104, 0x108, 0xd8, 0xdc, 0xe0, 0xe4, 0x120, 0x130};
    strewn_args(r, 0), ic_self(0x134) = wordy_any(), ic_self(0x124) = ic_p(0x14100), rpq_table(0x14200, swift_table(1), {AUV(0xe4, 7003194, AuAny, AuW)});
    rpq_table(0x14100, swift_table(0), {r.range(0, 2) ? std::pair<U, void *>AUV(0x10, 7003195, AuAt<0x14200>, AuW) : std::pair<U, void *>AUV(0x10, 7003196, ComfreyNone, AuW)});
    for (U k = 0; k < 9; k++) ic_self(WINDOWS[k]) = comfrey_thing(r, 0x14600 + k * 0x10);
}
static void lovage_challenge(Rng &r) {
    strewn_args(r, 0), ic_self(0x58) = (U)r.range(-1, 2), rpv_global(0x1305e20) = r.next(), comfrey_ended(0x14000, swift_table(6));
    for (U at : {0x88u, 0x84u, 0x80u, 0x7cu, 0x54u}) ic_self(at) = wordy_any();
}
static void lovage_finances(Rng &r) {
    strewn_args(r, 0), ic_self(0xfc) = (U)r.range(-1, 3), ic_self(0xf8) = (int)ic_self(0xfc) > 0 ? ic_p(0x14000) : aspen_or_none(r, 0x14000), ic_self(0xf0) = comfrey_thing(r, 0x14700), ic_self(0xf4) = comfrey_thing(r, 0x14710);
    for (U k = 0; k < 6; k++) ic_self(0xd8 + k * 4) = comfrey_thing(r, 0x14600 + k * 0x10);
    for (U k = 0; k < 3; k++) for (U i = 0; i < 10; i++) *arena<U>(0x14004 + k * 0x2c + i * 4) = comfrey_thing(r, 0x14800 + k * 0x100 + i * 0x10);
}
// land that is free
static U __thiscall lovage_under(U grid, U x, U z, U *across, U *along) { return h6_note<0x828560>(grid, x, z), *across = (dev_next() & ~0xffu) | dev_next() % 5, *along = (dev_next() & ~0xffu) | dev_next() % 5, dev_next(); }
static void lovage_land(Rng &r) {
    strewn_args(r, 0), *arena<U>(AU_A + 0x54) = ic_p(0x14000), *arena<U>(AU_A + 0x2c) = r.next(), apt_set(0x14004, (uint8_t)5), *arena<U>(0x14024) = ic_p(0x14100), ic_self(0x190) = ic_p(0x15000), ic_self(0x194) = (U)r.range(-1, 3);
    for (U k = 0; k < 25; k++) apt_set(0x14112 + k * 0x18, (uint8_t)(r.range(0, 5) ? r.next() | 2 : r.next() & ~2u));
    for (U k = 0; k < 3; k++) {
        const U grid = 0x15400 + k * 0x200;
        *arena<U>(0x15000 + k * 4) = aspen_or_none(r, 0x15100 + k * 0x100), *arena<U>(0x1519c + k * 0x100) = ic_p(grid), *arena<U>(grid + 0x10) = (U)r.range(0, 3), *arena<U>(grid + 0x14) = (U)r.range(0, 3), *arena<U>(grid + 0x18) = ic_p(grid + 0x40);
    }
}
// a button
static void lovage_button(Rng &r) {
    strewn_args(r, 0), ic_self(0xf4) = aspen_id(r), ic_self(0xf8) = ic_p(0x14000), ic_self(0x94) = r.next(), ic_self(0xe4) = r.next();
    rpq_table(IC_SELF, swift_table(0), {AUV(0xfc, 7003197, BasilSo, AuW), AUV(0x100, 7003198, AuAny, AuW, AuW)});
}
// tabs
static void lovage_tabs(Rng &r) {
    const auto group = [&r] { return r.range(0, 4) ? ic_p(0x15000 + r.range(0, 2) * 0x10) : 0; };
    strewn_args(r, 2), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), arena<U>(0x60)[1] = (U)r.range(0, 4), ic_self(0xd8) = r.range(0, 3) ? ic_p(r.range(0, 2) ? 0x14200 : 0x14000) : 0, ic_self(0xe0) = group(), ic_self(0xf4) = group(), ic_self(0x108) = group();
    for (U at : {0x14000u, 0x14200u}) *arena<U>(at + 0xf0) = group(), apt_byte(r, at + 0x108, 1), apt_byte(r, at + 0x109, 1);
}
// names cut short
static U lovage_name() { return wordy_text((const char *[]){"Coaster Demo", "Coaster Demos", "demo", "DEMO", "Demo", "emo", "", "Rides\\My Demo", "A Dema", "A Damo", "A dEmo"}[dev_next() % 11]); }
static U __cdecl lovage_letter(U letter) { return dev_note(0xdde005, letter), dev_next() % 8 ? letter : 'D'; }
template <U AT> static void lovage_cut(Rng &r) { strewn_args(r, 0), ic_self(AT) = lovage_name(); }
// a buffer
template <U AT, int SETS> static U __thiscall lovage_held(U *held) { dev_note(AT, SETS); if (SETS) for (U k = 0; k < 5; k++) held[k] = dev_next(); else dev_note(AT, held[0]), dev_note(AT, held[1]); return dev_next(); }
static U __thiscall lovage_filled(U self, const U *held) { return h6_note<0xbf9f70>(self, held[0], held[1]), dev_next(); }
static void lovage_buffer(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14b00), apt_set(0x68, (uint8_t)r.range(0, 1)), *arena<U>(0x14464) = ic_p(0x14800), *arena<U>(0x14470) = r.next(), *arena<U>(0x14814) = ic_p(0x14900), *arena<U>(0x1482c) = ic_p(0x14a00), clover_ring(0x14900, 0x14910), clover_ring(0x14a00, 0x14a10);
    *arena<U>(0x14b0c) = r.range(0, 1) ? r.next() : r.next() & ~0xdu;
}
// seats
static void lovage_seats(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(-1, 4), nt_handles(), rpv_global(0x130b5c8) = 0, rpv_global(0x12f5608) = 0, *arena<U>(0x148e8) = (U)r.range(-1, 4), apt_set(IC_SELF + 0x68, (uint8_t)0);
    tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, r.range(0, 9) ? 1 : 0, 0), tarn_class<0x10f00>(r, 0x15000, swift_table(1), {}, r.range(0, 9) ? 1 : 0, 0);
    for (U k = 0; k < 4; k++) ic_self(0x28 + k * 4) = aspen_or_none(r, 0x14000);
    *arena<U>(0x140bc) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 9) ? ic_p(0x15000) : 0, *arena<float>(0x151c0) = (float)r.range(-900, 900) / 7;
}
static U __thiscall lovage_next(U train, U which) { return h6_note<0x561240>(train, which), dev_next() % 3 ? ic_p(0x14000) : ic_p(0x15c00); }
static void lovage_seat(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x147b4) = (U)r.range(r.range(0, 5) ? 1 : -1, 4), *arena<U>(0x163b4) = (U)r.range(0, 3), *arena<U>(0x14920) = (U)r.range(0, 3), ic_self(0x6ac) = ic_p(0x15000), rpv_global(0x12f537c) = 0, tarn_class<0x10e00>(r, 0x15400, swift_table(0), {}, 1, 0);
    for (U k = 0; k < 3; k++) *arena<U>(0x15004 + k * 0x1c) = ic_p(0x1c000 + k * 0x40), *arena<U>(0x15014 + k * 0x1c) = r.next(), apt_byte(r, 0x15018 + k * 0x1c, 1), *arena<U>(0x1c00c + k * 0x40) = aspen_or_none(r, 0x15400);
    ic_self(0x3d0) = ic_p(0x15828), ic_self(0x3d4) = (U)r.range(-1, 12);
    for (U k = 0; k < 13; k++) *arena<U>(0x15800 + k * 0x28) = (U)r.range(0, 3), *arena<U>(0x15808 + k * 0x28) = (U)r.range(0, 1);
}
// a bar
static U __thiscall lovage_bar(U self, U none, U what, U how, U **first, U much, U zero, U **second) { return h6_note<0xaf19c0>(self, none, what, how, much, zero), nb_note(0xaf19c0, *first), nb_note(0xaf19c1, *second), self; }
static void lovage_two(Rng &r) { strewn_args(r, 2); }
// choices
static void lovage_choice(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = 0x1ed8c9c + (U)r.range(-9, 6), ic_self(0x240) = ic_p(0x14000), ic_self(0x244) = (U)r.range(0, 5), ic_self(0x248) = (U)r.range(0, 5), apt_byte(r, IC_SELF + 0x250, 1); }
static void lovage_burst(Rng &r) {
    strewn_args(r, 0), clover_ring(IC_SELF + 0xdc, 0x14f00), rpv_global(0x13ce508) = 0, ic_self(0x4c) = ic_p(0x14000), *arena<U>(0x1400c) = aspen_or_none(r, 0x15000), apt_byte(r, IC_SELF + 0xe8, 1);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0x1c, 7003199, AuAny, AuW)}, 1, 0), *arena<U>(0x10e18) = 7;
    for (U k = 0; k < 3; k++) ic_self(0xf0 + k * 4) = aspen_or_none(r, 0x14100 + k * 0x10), rpq_table(0x14100 + k * 0x10, swift_table(1), {AUV(4, 7003200, AuAny, AuW, AuW)});
}
// an animal followed
static void lovage_followed(Rng &r) {
    strewn_args(r, 3), nt_handles(), quick_link(0x140, 0), arena<U>(0x60)[0] = ic_p(0x15000), apt_set(0x68, (uint8_t)r.range(0, 1)), ic_self(0x144) = ic_p(0x1c000), apt_byte(r, IC_SELF + 0x156, 1), rpq_table(0x15048, swift_table(3), {AUV(0, 7003201, AuAny, AuW)}), rpq_table(IC_SELF, swift_table(2), {AUV(0xf8, 7003202, AuAny, AuW), AUV(0xfc, 7003203, AuAny, AuW)});
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = aspen_id(r);
}
// turns
static void __stdcall lovage_vector(U all, U size, U many, U make) { h6_note<0x402b90>(all, size, many, make); }
static void lovage_turns(Rng &r) {
    static const U KINDS[] = {0x29, 0x4d, 0x4e, 0x4f, 0x28, 0x2a, 0x4c, 0x50, 0};
    strewn_args(r, 1), arena<U>(0x60)[0] = r.range(0, 9) ? ic_p(0x14000) : 0, *arena<U>(0x14018) = r.range(0, 2) ? r.next() & ~2u : r.next() | 2, *arena<U>(0x14010) = KINDS[r.range(0, 8)], ic_self(0x2b0) = (U)(r.range(0, 5) == 0);
}
// fences
static U __thiscall lovage_fence(U *self, U a, U b, U c) { return h6_note<0x72d930>((U)(uintptr_t)self, a, b, c), lovage_ref(h6_at(self) + 0x74, 0x1c000 + dev_next() % 3 * 0x40, 0), (U)(uintptr_t)self; }
static void lovage_fence_made(Rng &r) { strewn_args(r, 9), nt_handles(), arena<U>(0x60)[2] = ic_p(0x14000), *arena<U>(0x14004) = ic_p(0x1c000 + r.range(0, 2) * 0x40); }
static void lovage_fence_shown(Rng &r) {
    strewn_args(r, 5), nt_handles(), arena<U>(0x60)[0] = aspen_id(r), arena<U>(0x60)[3] = ic_p(0x14100), *arena<U>(0x14104) = ic_p(0x1c000 + r.range(0, 2) * 0x40), rpv_global(0x1306400) = ic_p(0x14000), rpv_global(0x130625c) = aspen_or_none(r, 0x15000);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = aspen_id(r);
}
static void lovage_fence_ended(Rng &r) {
    const auto place = [&r] { return (U)(r.range(0, 7) ? r.range(0, 6) : 1000); };
    strewn_args(r, 0), rpv_global(0x130625c) = ic_p(0x15000), apt_set(0x15054, (uint8_t)r.range(2, 7)), apt_set(0x15055, (uint8_t)r.range(2, 7)), *arena<U>(0x15058) = ic_p(0x15100), ic_self(0xc) = place(), ic_self(0x10) = place(), ic_self(0x1c) = ic_p(0x14000), *arena<U>(0x1400c) = aspen_id(r), ic_self(4) = comfrey_thing(r, 0x14100);
    for (U k = 0; k < 49; k++) *arena<U>(0x15100 + k * 4) = aspen_or_none(r, 0x15200 + k * 0x10);
}
// scenery on a track
static void lovage_placed(Rng &r) {
    strewn_args(r, 0), nt_handles(), ic_self(0x18) = ic_p(0x1c200), *arena<U>(0x1c20c) = r.range(0, 9) ? ic_p(0x15000) : 0, *arena<U>(0x1513c) = (U)r.range(-1, 4), rpv_global(0x130b5c8) = 0, rpv_global(0x130b588) = 0;
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, r.range(0, 9) ? 1 : 0, 0), tarn_class<0x10f00>(r, 0x15400, swift_table(1), {}, r.range(0, 5) ? 1 : 0, 0);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 1) ? ic_p(0x15400) : 0;
}
// a card
static U __stdcall lovage_card(U self, U which, U kind, U screen, U use, U what, U picture) {
    for (U v : {self - ic_p(0), which, kind, screen, use, what, picture}) dev_note(7003204, v);
    const U n = dev_next() % 40;
    return n < 25 ? 0 : n < 33 ? 0x8876086a : n == 33 ? 0x8876086c : n < 37 ? 1 : dev_next();
}
static void lovage_cards(Rng &r) { strewn_args(r, 1), ic_self(4) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {{0x28, (void *)lovage_card}}), rpv_global(0x13d3170) = (rpv_global(0x13d3170) & ~0xffu) | (U)r.range(0, 1); }
static void lovage_research(Rng &r) {
    strewn_args(r, 1), nt_handles(), quick_link(0, 0), quick_link(0x1c, 1), arena<U>(0x60)[0] = ic_p(0x14000), ic_self(0x18) = wordy_any(), *arena<U>(0x14018) = r.range(0, 5) ? wordy_any() : (++*(U *)(uintptr_t)ic_self(0x18), ic_self(0x18));
    ic_self(4) = ic_p(0x1c000), ic_self(0x20) = ic_p(0x1c040), *arena<U>(0x14004) = ic_p(0x1c000 + r.range(0, 2) * 0x40), *arena<U>(0x14020) = ic_p(0x1c000 + r.range(0, 2) * 0x40);
}
static void lovage_ghost(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), ic_self(0xc8) = (U)r.range(-1, 3), rpv_global(0x12f8084) = r.range(0, 1) ? ic_p(AU_B) : 0; }
// a name's place
static U __thiscall lovage_compared(void *, U **one, U **other) { return nb_note(0xcd5150, *one), nb_note(0xcd5150, *other), dev_next() % 8 ? (dev_next() & 1 ? ~0u : 1u) * (1 + dev_next() % 3) : 0; }
static void lovage_names(Rng &r) {
    strewn_args(r, 5), arena<U>(0x60)[0] = ic_p(0x14100), arena<U>(0x60)[1] = ic_p(0x14000), arena<U>(0x60)[2] = (U)r.range(-1, 10), arena<U>(0x60)[3] = ic_p(0x14200), *arena<U>(0x14100) = wordy_any();
    for (U k = 0; k < 10; k++) *arena<U>(0x14000 + k * 4) = wordy_any();
}
// a path
static void lovage_path(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 3), arena<U>(0x60)[1] = (U)r.range(-3, 5), ic_self(0x120) = (U)r.range(0, 10), ic_self(0x124) = (U)r.range(1, 3), ic_self(0x130) = (U)r.range(0, 3), ic_self(0x134) = (U)r.range(-2, 3), sumac_nodes(IC_SELF + 0x1c4, 0x14000, (U)r.range(0, 4), 0x14100, 0x100);
    for (U k = 0; k < 4; k++) *arena<U>(0x1417c + k * 0x100) = (U)r.range(0, 3);
}
static void lovage_wishes(Rng &r) { strewn_args(r, 0), ic_self(0xe0) = r.range(0, 9) ? r.next() & r.next() & ~0x40u : r.next(); }
static void lovage_three(Rng &r) { strewn_args(r, 3); }
// pictures
static U __fastcall lovage_picture(U from, U words, U none) {
    for (U v : {from, words, none}) dev_note(0xc1b390, v);
    const U one = 0x15000 + dev_next() % 3 * 0x40;
    return rpq_table(one, swift_table(0), {AUV(0, 7003205, AuAny, AuW, AuW)}), apt_set(one + 0x12, (uint16_t)(1 + dev_next() % 2)), ic_p(one);
}
static void lovage_pictures(Rng &r) {
    static const char *const NAMES[] = {"Grass", "", "Water\\Deep", "x"};
    strewn_args(r, 4), arena<U>(0x60)[1] = (U)r.range(0, 4), arena<U>(0x60)[2] = r.range(0, 5) ? ic_p(0x14000) : 0, arena<U>(0x60)[3] = r.range(0, 5) ? r.next() | 1 : 0;
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x20), strcpy(arena<char>(0x14100 + k * 0x20), NAMES[r.range(0, 3)]);
}
static U __thiscall lovage_particle(U *self, U a, U b, U c) { return h6_note<0x7bc6e0>((U)(uintptr_t)self, a, b, c), self[16] = wordy_any(), (U)(uintptr_t)self; }
static void lovage_particles(Rng &r) {
    static const char *const NAMES[] = {"Fire", "", "Smoke and Fire", "x"};
    strewn_args(r, 0), ic_self(0x30) = (U)r.range(0, 4), ic_self(0x14) = ic_p(0x14000), ic_self(0x28) = ic_p(0x14200), ic_self(0x38) = ic_p(0x14300);
    for (U k = 0; k < 4; k++) *arena<U>(0x14004 + k * 0x24) = ic_p(0x14400 + k * 0x10), *arena<U>(0x1440c + k * 0x10) = r.range(0, 1) ? 0 : r.next() | 1, *arena<U>(0x14300 + k * 4) = k * 0x20, strcpy(arena<char>(0x14202 + k * 0x20), NAMES[r.range(0, 3)]);
}
static void lovage_designer(Rng &r) {
    strewn_args(r, 0), *arena<float>(IC_SELF + 0x7c) = (float)r.range(0, 900) / 3, *arena<float>(IC_SELF + 0x84) = *arena<float>(IC_SELF + 0x7c) + (float)(r.range(0, 5) ? r.range(300, 700) : 500), rpv_global(0x1302d60) = aspen_or_none(r, 0x14000), spelt_words(0x14000, re_one_of(RE_WORDS));
}
// what is held
static void lovage_holds(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x1411c) = (U)r.range(-2, 2), ic_self(0x40) = ic_p(0x15000), rpv_global(0x12f565c) = 0, tarn_class<0x10e00>(r, 0x15400, swift_table(0), {}, 1, 0);
    U k = 0;
    for (U at : {IC_SELF + 0x48u, IC_SELF + 0x64u, 0x15000u, 0x1501cu, 0x15038u}) *arena<U>(at + 4) = ic_p(0x1c000 + k++ % 3 * 0x40), *arena<U>(at + 0x14) = aspen_or_none(r, 0x14800), apt_byte(r, at + 0x18, 1);
    for (k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = aspen_or_none(r, 0x15400);
}
static void lovage_emitter(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), ic_self(0xd0) = (U)r.range(0, 3), ic_self(0x58) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) lovage_ref(0x15400 + k * 0x14, 0x1c000 + r.range(0, 2) * 0x40, k);
}
// rows of flags
static void lovage_flags(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 5), ic_self(4) = (U)r.range(0, 5), ic_self(0) = ic_self(4) ? ic_p(0x14004) : aspen_or_none(r, 0x14004), *arena<U>(0x14000) = ic_self(4);
    for (U k = 0; k < 5; k++) {
        const U row = 0x14004 + k * 0x14, room = (U)r.range(0, 4) * 32;
        *arena<U>(row + 4) = (U)r.range(0, (int)room), *arena<U>(row + 8) = room, *arena<U>(row + 0xc) = ic_p(0x14800 + k * 0x40);
    }
}
// a path copied
static U __thiscall lovage_put(U self, U *where) { h6_note<7003206>(self); for (U k = 0; k < 6; k++) dev_note(7003206, where[k]), where[k] ^= dev_next(); return dev_next(); }
static U __thiscall lovage_path_piece(U *self, U a, U b, U c) { return h6_note<0xab8f50>((U)(uintptr_t)self, a, b, c), rpq_table(h6_at(self) + 0x40, swift_table(0), {{0x1c, (void *)lovage_put}}), (U)(uintptr_t)self; }
static U __thiscall lovage_put_at(U self, U a, U x, U z, const U *high, const U *none, U b, U c, U d, U e, U f, U g) { h6_note<0x843d60>(self); for (U v : {a, x, z, *high, *none, b, c, d, e, f, g}) dev_note(0x843d60, v); return dev_next(); }
static void lovage_copied(Rng &r) { strewn_args(r, 0), sumac_nodes(IC_SELF + 0x40, 0x14000, (U)r.range(0, 4), 0x14100, 0x40); }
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
            {0x8541a0, lovage_drawn, nothing, {AU(851450, AuAny, AuW, AuW, AuW), AU(851240, AuAny, AuW, AuW, AuW), AU(851030, AuAny, AuW, AuW, AuW), AU(850e20, AuAny, AuW, AuW, AuW), AU(850c10, AuAny, AuW, AuW, AuW), AU(850a00, AuAny, AuW, AuW, AuW), AU(8507f0, AuAny, AuW, AuW, AuW), AU(8505e0, AuAny, AuW, AuW, AuW), AU(8503d0, AuAny, AuW, AuW, AuW)}, {}, 5000},
            {0x805fd0, lovage_read, answers_three, with(makers, {alloc, AU(bec8b0, AuAny, AuW, AuW), AU(808700, AuAny, AuW), {0xbec4b0, (void *)lovage_kind}, {0xbec600, (void *)lovage_kind_kept}, {0xbec5e0, (void *)lovage_kind_gone}, AU(805df0, AuFirst, AuW, AuW, AuW), {0x805ec0, (void *)lovage_kind_known}}), {0x130ac04, 0x130ac0c, 0x130ac08}, 20000},
            {0xafdd70, lovage_water, nothing, {AU(af7ad0, AuAny, AuW), AU(afa490, AuAny, AuW), AU(be69d0, AuAny, AuW), AU(8fb110, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW)}, {0x13ce65c, 0x13ce668}, 5000},
            {0x5d04a0, lovage_piece, given, {AU(5d1590, AuAny, AuW), AU(5d15a0, AuAny, AuW), AU(5d15b0, AuAny, AuW), AU(5d15c0, AuAny, AuW), AUF(5d15f0, AuAny, AuB, AuX), AU(bc54b0, AuAny, AuW), AU(bc54e0, AuAny, AuW), AU(bc6ec0, AuAny, AuW), AU(bc41b0, AuAny, AuW), AU(bc4b50, AuAny, AuW), AU(bc4c00, AuAny, AuW), AU(5d1470, AuAny, AuW), AU(5d14d0, AuAny, AuW), AU(5d1530, AuAny, AuW), AU(5d15d0, AuAny, AuW), AU(5d1600, AuAny, AuW)}, {0x10edca8}, 20000},
            {0x47d570, lovage_faded, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, with(makers, {alloc, AU(cd2b30, AuAny, AuW, AuW), {0x47d160, (void *)lovage_sound}, AU(ce4770, AuAny, AuW, AuW)}), {0x12f017c, 0x10ec9e8, COMFREY_LOUD}, 20000},
            {0xa59280, lovage_scenery, nothing, {{0xddcf39, (void *)moor_each_gone}, AU(a47070, AuAny, AuW)}, {}, 20000},
            {0x607d00, lovage_options, [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; }, wordy_texts({box, called, ref_gone, asked, {0xbcdfc0, (void *)&lovage_alloc<0x98>}, AUC(47b570, BasilSo)}), {0x1103c58}, 5000},
            {0x994ce0, lovage_land, says, {known, AUC(40a090, AuAt<AU_A>), {0x828560, (void *)lovage_under}, AUC(44cc40, AuAny), AU(48c620, AuAny, AuW, AuW, AuW, AuW), AU(994ac0, AuAny, AuW, AuW, AuW)}, {}, 20000},
            {0x67a410, lovage_button, nothing, {AU(6b01e0, AuAny, AuW, AuW, AuW)}, {}, 40000},
            {0x711ab0, lovage_chosen, nothing, {AUF(4797b0, AuAny, AuW, AuB), AUC(607d00, AuAny), AU(6a1e20, AuAny, AuW), AU(63ab90, AuAny, AuW), AU(440ed0, AuAny, AuW), AU(63d010, AuAny, AuW)}, {0x1306344}, 5000},
            {0x97e0a0, lovage_tabs, given_two, {AU(6b0990, AuAny, AuW), AU(6afc20, AuAny, AuW), AU(97cd00, AuAny, AuW, AuW), AU(97cd70, AuAny, AuW, AuW, AuW, AuB), AU(6ad0b0, AuAny, AuW, AuW), AU(97dc80, AuAny, AuW), AU(97c630, AuAny, AuW)}, {}, 40000},
            {0x4a3ed0, lovage_cut<0xb4>, nothing, wordy_texts({{0xbdac20, (void *)re_is_file}, {0xdde005, (void *)lovage_letter}, AU(bd0080, AuAny, AuW, AuW)}), {}, 10000},
            {0xb931d0, lovage_cut<0x44>, nothing, wordy_texts({{0xbdac20, (void *)re_is_file}, {0xdde005, (void *)lovage_letter}, AU(bd0080, AuAny, AuW, AuW)}), {}, 10000},
            {0xbfab20, lovage_buffer, answers_three, {{0xc31000, (void *)&lovage_held<0xc31000, 1>}, {0xc30b60, (void *)&lovage_held<0xc30b60, 0>}, AU(bf9fd0, AuAny, AuW), AU(c5c7f0, AuAny, AuW, AuW), {0xbf9f70, (void *)lovage_filled}, {0xc30b70, (void *)&lovage_held<0xc30b70, 0>}, {0xc31280, (void *)&lovage_held<0xc31280, 0>}}, {}, 20000},
            {0x5cf820, lovage_seats, given, {AU(5bd740, AuFloat, AuW), AU(5bffe0, AuAt<0x14800>, AuW), AU(5d4df0, AuAny, AuW, AuW), AU(55f590, AuFloat, AuW), AU(5657b0, AuFloat, AuW), AU(5dbc60, BasilSo, AuW, AuW, AuW, AuW, AuW)}, {0x130b5c8, 0x12f5608}, 20000},
            {0x5aa650, lovage_seat, answers_of, {AU(510d30, AuAt<0x14800>, AuW), AU(5636a0, AuUpTo<4>, AuW), {0x561240, (void *)lovage_next}}, {0x12f537c}, 40000},
            {0xaf2330, lovage_two, pair_of, wordy_texts({alloc, {0xaf19c0, (void *)lovage_bar}}), {}, 3000},
            {0xa44b00, lovage_choice, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {AU(a40450, AuAny, AuW, AuW, AuW), AU(a432a0, AuAny, AuW), AU(a44570, AuAny, AuW, AuW), AU(a41870, AuAny, AuW, AuW), AU(6b0990, AuAny, AuW), AU(6a65b0, AuAny, AuW), AUC(440fd0, AuAny), AU(440bf0, AuAny, AuW, AuW, AuW)}, {}, 20000},
            {0xadb1c0, lovage_burst, nothing, {AU(40f730, AuAny, AuW), AU(cd2b50, AuAny, AuW), AU(800940, AuAny, AuW)}, {0x13ce508}, 20000},
            {0xb5a840, lovage_followed, given_three, {alloc, handle, let_go, AU(b567f0, AuAny, AuW, AuW, AuW), AU(6c3050, AuFirst, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0x5bd9d0, lovage_turns, given, {{0xbcdfd0, (void *)re_alloc}, {0x402b90, (void *)lovage_vector}}, {}, 10000},
            {0x71e570, lovage_fence_made, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]); }, {all_there, known, let_go, {0x72d930, (void *)lovage_fence}, AUF(71c670, BasilSo, AuB, AuB, AuW, AuW)}, {}, 20000},
            {0xad16a0, lovage_paint, nothing, {AU(ad12e0, AuAny, AuW), AU(6b0ea0, AuAny, AuW)}, {}, 10000},
            {0x826920, lovage_placed, nothing, {let_go, {0x664810, (void *)teasel_person}, AU(8268a0, AuAny, AuW, AuW)}, {0x130b5c8, 0x130b588}, 20000},
            {0xc03e00, lovage_cards, says_of, {}, {0x13d3170}, 40000},
            {0x98ab20, lovage_research, answers_of, {let_go}, {}, 20000},
            {0x733d90, lovage_fence_shown, answers_five, {{0xbcdfc0, (void *)&lovage_alloc<0x40>}, known, AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), AU(724050, AuAny, AuW, AuW), AU(729850, AuFirst, AuW, AuW, AuW), AU(72f230, AuAt<0x14200>, AuW, AuW, AuW)}, {0x1306400, 0x130625c}, 20000},
            {0x81b100, lovage_ghost, given, {all_there, AU(6a2620, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(bd14e0, AuAny, AuW, AuW), AU(6649b0, AuAny, AuW, AuW, AuW), {0x659770, (void *)moss_pointers}, AU(63a860, AuFloat, AuW, AuW), AU(599990, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW), AU(598820, AuAny, AuW, AuW, AuW)}, {0x12f8084}, 10000},
            {0xb117e0, lovage_names, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]) & 0xff; }, wordy_texts({{0xcd5150, (void *)lovage_compared}}), {}, 20000},
            {0xab0380, lovage_path, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {AU(a96ea0, BasilSo, AuW, AuW), AU(a96ec0, BasilSo, AuW, AuW), AUF(8438e0, AuUpTo<4>, AuW, AuW)}, {}, 40000},
            {0x77bf40, lovage_wishes, says, {AU(778580, AuAny, AuW, AuW), AU(778880, BasilSo, AuW, AuW), AU(7789c0, BasilSo, AuW, AuW), AU(778b00, BasilSo, AuW), AU(778c90, BasilSo, AuW)}, {}, 20000},
            {0xcc50e0, lovage_three, answers_three, {alloc, {0xbcdfd0, (void *)re_alloc}, AU(cc1dd0, AuAny, AuW), AU(cc4f30, AuAny, AuW, AuW, AuW, AuW), AU(cc55e0, AuAny, AuW, AuW, AuW), AU(cc4820, AuUpTo<4>, AuW), AU(cc4840, AuAny, AuW, AuW), AU(cc5700, AuFirst, AuW, AuW, AuW, AuW)}, {}, 10000},
            {0xc1b480, lovage_pictures, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); }, {all_there, {0xbcdfd0, (void *)re_alloc}, found, {0xc1b390, (void *)lovage_picture}, ref_gone}, {}, 20000},
            {0x6c4820, lovage_challenge, nothing, {AU(6c8180, AuMaybe<0x14000>, AuW, AuW, AuW), AU(6c8000, AuAny, AuW, AuW), AU(800940, AuAny, AuW)}, {0x1305e20}, 5000},
            {0xa33ce0, lovage_finances, nothing, {AU(6b0ea0, AuAny, AuW), AUC(bce010, AuAny, AuW)}, {}, 20000},
            {0x733f00, lovage_fence_ended, nothing, {known, AU(72f2b0, AuAny, AuW, AuW, AuW), AU(71d9d0, AuAny, AuW, AuW), AU(40f730, AuAny, AuW)}, {0x130625c}, 20000},
            {0x7bcdd0, lovage_particles, nothing, wordy_texts({all_there, known, {0x7bc6e0, (void *)lovage_particle}}), {}, 10000},
            {0x9bc740, lovage_designer, writes, wordy_texts({}), {0x1302d60}, 10000},
            {0x5f21a0, lovage_holds, given, {handle, let_go, unlinked, AU(5ed140, AuAny, AuW, AuW), AU(5ed090, AuAny, AuW, AuW), {0x5eb9b0, (void *)&auc_assigned<0x5eb9b0>}}, {0x12f565c}, 20000},
            {0x9ca180, lovage_emitter, given, {handle, let_go, unlinked, {0x9c6490, (void *)&lovage_sized<0x9c6490, 0x15000>}, {0x5501e0, (void *)&lovage_sized<0x5501e0, 0x15400>}, AU(9cbb30, AuAny, AuW), AU(9cbc50, AuAny, AuW, AuW), AU(9cc9f0, AuAny, AuW, AuW)}, {}, 20000},
            {0x58eb20, lovage_flags, answers_of, {{0xbcdfd0, (void *)re_alloc}, array, {0xddcf39, (void *)moor_each_gone}}, {}, 20000},
            {0xa8d8b0, lovage_copied, answers, {all_there, AU(a8be70, AuFirst, AuW, AuW, AuW, AuW), {0xab8f50, (void *)lovage_path_piece}, AU(ab45d0, AuAny, AuW, AuW), AU(aba180, AuAny, AuW), {0x843900, (void *)comfrey_where}, {0x843d60, (void *)lovage_put_at}, AU(a8c1d0, AuAny, AuW, AuW)}, {}, 20000},
        });
    }
#endif
