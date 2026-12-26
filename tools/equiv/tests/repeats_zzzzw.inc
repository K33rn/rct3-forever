// Nineteen more functions: a sign, menus and a texture made, sounds by chance, lines drawn, views ended, what is typed, squares beside one another (forever/src/rewrite/repeats_zzzzw.cpp).
#if EQUIV_PART == 1
template <U SIZE> static void *__cdecl poplar_alloc(U size) { return size == SIZE && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (none only of that size)
static U poplar_many;
static U poplar_thing(Rng &r) { const U at = 0x14000 + poplar_many++ * 0x40; rpq_table(at, swift_table(2), {AUV(0, 7002713, AuAny, AuW, AuW)}); return r.range(0, 3) ? ic_p(at) : 0; }   // (one that can be deleted)
static U poplar_or_none(Rng &r, U at) { return r.range(0, 3) ? ic_p(at) : 0; }
static void poplar_held(U at, Rng &r) { *(U *)(uintptr_t)*arena<U>(at) = (U)r.range(1, 2); }
static void poplar_link(Rng &r, U ref, U k) {   // a reference that can be made to refer to something else
    swift_ref(r, ref, 0x14, r.range(0, 4) ? brief_thing(k) : 0, 0, k), quick_link(ref - IC_SELF, k), rpq_table(ref, swift_table(1), {AUV(0, 7002714, AuAny, AuW)});
}
static void poplar_handles(Rng &r) { nt_handles(); for (U k = 0; k < 3; k++) *arena<U>(0x1c000 + k * 0x40 + 0xc) = r.range(0, 3) ? ic_p(AU_B) : 0; }
// a sound by chance
static const U POPLAR_SOUNDS[] = {0x1303cb0, 0x12fbe78, 0x1300b08, 0x12ff218, 0x12fcc94, 0x12fb1c4, 0x1303070, 0x12fe0d0, 0x12fcdc8, 0x1301d4c, 0x12fb874, 0x12ffb64, 0x13058cc, 0x12fbd44, 0x1300e34, 0x12fcfa4, 0x13003b4, 0x12feb50, 0x1303c94, 0x12ffad8};
static U *__thiscall poplar_sound(U *self, U a, U b, U sound, U where, U speed, U c) {
    h6_note<0x47d160>((U)(uintptr_t)self, a, b, sound, where, speed, c);
    for (U k = 0; k < 0x19; k++) self[k] = dev_next();
    return self[3] = ic_p(AU_A), self[4] = dev_next() % 2 * 0x100, self[6] = dev_next() % 2, self[0x11] = (U)(uintptr_t)wordy_any(), self;
}
static void poplar_burst(Rng &r) { rowan_args(r, 3), arena<U>(0x60)[0] = (U)r.range(0, 6); for (U at : POPLAR_SOUNDS) rpv_global(at) = r.next(); }
// letters shared
static U __thiscall poplar_ordered(U self, U which, U how, const U *size, U more, U *place) {
    const U many = *arena<U>(IC_SELF + 0x3d8), is_there = many && dev_next() % 3 == 0;
    return h6_note<0x8915f0>(self, which, how, size[0], size[1], size[2], more), *place = dev_next() % (is_there ? many : many + 1), (dev_next() & ~0xffu) | is_there;
}
static void __stdcall poplar_each(U all, U size, U many, U make) { h6_note<0x402b90>(all, size, many, make); }
static void poplar_letters(Rng &r) { rowan_args(r, 4), arena<U>(0x60)[2] = ic_p(AU_B), ic_self(0x3d4) = ic_p(AU_A), ic_self(0x3d8) = (U)r.range(0, 5), ic_self(0x3dc) = ic_self(0x3d8) + (U)r.range(0, 1); }
// what is typed
static void *__fastcall poplar_room(U size, U file, U line) { dev_note(0xbce020, size), dev_note(0xbce020, file), dev_note(0xbce020, line); return re_alloc(size); }
static U __stdcall poplar_typed(U edited, U what, const uint16_t *words, U size, U a, U b) { h6_note<0xbb25a8>(edited, what, size, a, b); for (U k = 0; k < size / 2; k++) dev_note(0xbb25a8, words[k]); return dev_next(); }
static U __thiscall poplar_same(U **one, U **other) { return nb_note(0xbce970, *one), nb_note(0xbce970, *other), 0u; }
static void poplar_typing(Rng &r) { rowan_args(r, 1), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = (U)(uintptr_t)wordy_any(); }
static U __stdcall poplar_layout(U thread) { return dev_note(7002715, thread), dev_next(); }
static U __stdcall poplar_is_editor(U keys) { return dev_note(0xbb2572, keys), dev_next() % 5; }
static U __stdcall poplar_readings(U keys, U edited, const uint16_t *words, U *room, U size, U how) {
    h6_note<0xbb25a2>(keys, edited, (U)(uintptr_t)room, size, how);
    for (; *words; words++) dev_note(0xbb25a2, *words);
    if (!room) return dev_next() % 5 ? 0x102 : 0;
    for (U k = 0; k < 0x40; k++) dev_note(0xbb25a2, room[k]);
    room[2] = dev_next() % 4;
    for (U k = 0; k < 3; k++) {
        room[6 + k] = 0x40 + k * 0x20;
        uint16_t *const to = (uint16_t *)((uint8_t *)room + room[6 + k]);
        const U many = dev_next() % 7;
        for (U i = 0; i < many; i++) to[i] = (uint16_t)(0x3041 + dev_next() % 80);
        to[many] = 0;
    }
    return dev_next() % 5;
}
static U __thiscall poplar_told(U self, U **text) { return dev_note(7002716, self), nb_note(7002716, *text), dev_next(); }
static void poplar_read(Rng &r) { poplar_typing(r), arena<U>(0x60)[1] = poplar_or_none(r, AU_A), rpq_table(AU_A, swift_table(0), {{0, (void *)poplar_told}}), rpv_global(0xf2633c) = (U)(uintptr_t)&poplar_layout, ic_self(0x14) = r.range(0, 5) ? r.next() | 1 : 0; }
// a trick
static void poplar_trick(Rng &r) {
    rowan_args(r, 1), poplar_handles(r), poplar_link(r, IC_SELF + 0x6c, 0), broom_kind(0x10e00, (U)r.range(0, 3) != 0, 0, 0), rpq_table(AU_B, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), rpv_global(0x1342768) = 0, ic_self(0x70) = ic_p(0x1c000);
    ic_self(0x9c) = r.range(0, 5) ? ic_p(AU_C) : 0, *arena<U>(AU_C + 0x80) = (U)r.range(-1, 6), ic_self(0xa0) = ic_p(AU_D), arena<U>(0x60)[0] = (U)r.range(0, 2);
    for (U k = 0; k < 3; k++) *arena<U>(AU_D + k * 0xc + 4) = ic_p(AU_T + k * 8);
    for (U k = 0; k < 24; k++) apt_byte(r, AU_T + k, 2);
}
// a ride shown no more
static void poplar_ride(Rng &r) {
    brief_fresh(r), poplar_many = 0, poplar_handles(r), poplar_link(r, IC_SELF + 0x10, 0), poplar_link(r, IC_SELF + 0x24, 1), broom_kind(0x10e00, (U)r.range(0, 3) != 0, 0, 0), rpq_table(AU_B, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), rpv_global(0x130647c) = 0, rpv_global(0x1310f90) = 0, ic_self(0x14) = ic_p(0x1c000);
    ic_self(0x6c) = ic_p(AU_C), ic_self(0x74) = ic_p(AU_D), ic_self(0x70) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = poplar_thing(r), *arena<U>(AU_D + k * 4) = poplar_thing(r);
    for (U k = 0; k < 4; k++) if (const U picture = *arena<U>(AU_C + k * 4)) *(U *)(uintptr_t)(picture + 0x34) = r.next(), *(U *)(uintptr_t)(picture + 0x38) = r.next();
}
// a view
static void poplar_view(Rng &r) {
    brief_fresh(r), poplar_many = 0, rpq_table(AU_A, swift_table(0), {AUV(4, 7002717, AuAny, AuW, AuW)}), rpv_global(0x12f4b0c) = r.next();
    for (U at : {0x1b0u, 0x60u, 0x1b8u, 0x2e4u, 0x334u, 0x6cu, 0x68u, 0x70u, 0x348u, 0x34cu, 0x344u, 0xc8u}) ic_self(at) = poplar_thing(r);
    ic_self(0x64) = poplar_or_none(r, AU_A), ic_self(0x308) = poplar_or_none(r, AU_A + 0x40), ic_self(0x1cc) = r.range(0, 2) ? r.next() | 1 : 0, ic_self(0x35c) = r.range(0, 2) ? r.next() | 1 : 0, ic_self(0x360) = r.range(0, 2) ? r.next() | 1 : 0, apt_byte(r, IC_SELF + 0x54, 1);
    ic_self(0x1bc) = ic_p(AU_B), ic_self(0x1c4) = (U)r.range(-1, 4), ic_self(0x350) = ic_p(AU_D), ic_self(0x354) = (U)r.range(-1, 4), ic_self(0x2e0) = ic_p(AU_D + 0x40), *arena<U>(AU_D + 0x40) = (U)r.range(1, 2);
    if ((int)ic_self(0x1c4) <= 0 && r.range(0, 1)) ic_self(0x1bc) = 0;
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 4) = poplar_or_none(r, AU_B + 0x40 + k * 0x20), *arena<U>(AU_B + 0x50 + k * 0x20) = poplar_or_none(r, AU_C + 4 + k * 0x10), *arena<U>(AU_D + k * 4) = r.range(0, 2) ? r.next() | 1 : 0;
}
// a flat ride
static void poplar_flat(Rng &r) {
    brief_fresh(r), rpv_global(0x13414f4) = r.next(), ic_self(0xd0) = (U)r.range(-1, 4), ic_self(0x54) = ic_p(AU_A + 4), ic_self(0xcc) = ic_p(AU_B), ic_self(0x9c) = (U)r.range(-1, 3), ic_self(0x94) = ic_p(AU_T + 0x10), ic_self(0xc8) = ic_p(AU_D), ic_self(0x5c) = ic_p(AU_D + 0x10), *arena<U>(AU_D) = (U)r.range(1, 2), *arena<U>(AU_D + 0x10) = (U)r.range(1, 2);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + 8 + k * 0x14) = ic_p(AU_C + k * 0x10), *arena<U>(AU_C + k * 0x10 + 0xc) = r.range(0, 1) ? r.next() | 1 : 0;
    for (U k = 0; k < 3; k++) *arena<U>(AU_T + 0x10 + k * 0x90 + 0x78) = r.range(0, 1) ? r.next() : ~0u;
    if ((int)ic_self(0xd0) <= 0 && r.range(0, 1)) ic_self(0xcc) = ic_self(0x54) = 0;
    if ((int)ic_self(0x9c) <= 0 && r.range(0, 1)) ic_self(0x94) = 0;
}
// pages
static void poplar_page(Rng &r) {
    rowan_args(r, 1), poplar_many = 0, arena<U>(0x60)[0] = (U)r.range(0, 3), ic_self(0x174) = (U)r.range(0, 3), ic_self(0x16c) = poplar_thing(r), ic_self(0x170) = poplar_thing(r), ic_self(0x15c) = ic_p(AU_A), *arena<U>(AU_A + 0x114) = (U)(uintptr_t)wordy_any(), poplar_held(AU_A + 0x114, r), rpq_table(IC_SELF, swift_table(0), {AUV(0x100, 7002718, AuAny, AuW, AuW)});
    for (U k = 0; k < 4; k++) rpv_global(0x13069c0 + k * 0x1c) = r.range(0, 3) ? ((U *)(uintptr_t)wordy_any())[3] : 0;
}
// ways to draw
static U __stdcall poplar_surface(U part, U flags) { return dev_note(0xa3fb60, part), dev_note(0xa3fb60, flags & 0xff), *arena<U>(AU_A); }
static U __thiscall poplar_is_lit(U self, U which) { return dev_note(0xbc8a30, self), dev_note(0xbc8a30, which), (dev_next() & ~0xffu) | *arena<uint8_t>(AU_A + 4 + which); }
static void poplar_shading(Rng &r) {   // (most often as one of those that there are)
    U *const a = arena<U>(0x60);
    rowan_args(r, 2);
    const U *const way = (const U *)(uintptr_t)(0xf8b738 + (U)r.range(0, 254) * 0x20);
    const U second = way[7] & 0xff, cut = way[1];
    a[0] = second, a[1] = r.next() & ~1u;
    U own = way[4], beside = way[5], turned = way[6] & 0x800000 ? 1 : way[6] & 0x400000 ? 2 : (U)r.range(0, 1) * 3;
    if (own < 8 && beside < 8 && r.range(0, 1)) a[1] |= 1, own ^= 4, beside ^= 4;
    if (second && cut && turned && turned < 3 && !(!own && beside == 4) && !(own == 4 && !beside)) turned = 3 - turned;
    *arena<U>(AU_A) = way[0], ic_self(0x10) = cut, ic_self(0x14) = turned, ic_self(0x18) = (r.next() & ~0x4au) | (way[6] & 0x4a);
    if (cut == 3 && r.range(0, 1)) ic_self(0x18) &= ~0x40u;
    const U mine = IC_SELF + (second ? 0x54 : 0x38), others = IC_SELF + (second ? 0x38 : 0x54);
    *arena<U>(mine + 0x10) = way[2], *arena<U>(others + 0x10) = way[3], *arena<U>(mine + 0x14) = own, *arena<U>(others + 0x14) = beside;
    apt_set(AU_A + 4, (uint8_t)(way[6] >> 28 & 1 || r.range(0, 1))), apt_set(AU_A + 5, (uint8_t)(way[6] >> 28 & 1 || !*arena<uint8_t>(AU_A + 4)));
    if (r.range(0, 3)) return;
    switch (r.range(0, 6)) {
    case 0: ic_self(0x10) = (U)r.range(0, 4); break;
    case 1: ic_self(0x14) = (U)r.range(0, 3); break;
    case 2: ic_self(0x18) ^= 1u << r.range(0, 7); break;
    case 3: *arena<U>(mine + 0x14) = (U)r.range(0, 7); break;
    case 4: *arena<U>(others + 0x14) = (U)r.range(0, 7); break;
    case 5: a[0] ^= 1; break;
    default: *arena<U>(others + 0x10) = (U)r.range(0, 7);
    }
}
// a line
static U __thiscall poplar_changed(U self, U **text, U *after, U *before) { return dev_note(0xa1be00, self), nb_note(0xa1be00, *text), nb_note(0xa1be00, after), nb_note(0xa1be00, before), --after[0], --before[0], dev_next(); }
static U __thiscall poplar_put(U file, const char *letters, U many) { return h6_note<0xbe4060>(file, many), ra_letters(0xbe4060, letters), dev_next(); }
static void poplar_line(Rng &r) { rowan_args(r, 2), arena<U>(0x60)[1] = (U)(uintptr_t)wordy_any(), poplar_held(0x64, r); }
// lines and triangles
static void poplar_lines(Rng &r) {
    brief_fresh(r), rpv_global(0x13d0db8) = ic_p(AU_D), rpv_global(0x1400304) = r.next(), rpv_global(0x14002fc) = r.next(), rpq_table(AU_D, swift_table(0), {AUV(0xb8, 7002719, AuAny, AuW, AuW, AuIn<16>), AUV(0x44, 7002720, AuAny, AuW, AuW)});
    ic_self(4) = ic_p(AU_T), ic_self(8) = (U)r.range(0, 4), ic_self(0xc) = (U)r.range(0, 5), ic_self(0x14) = poplar_or_none(r, AU_B), ic_self(0x10) = ic_self(0x14) && r.range(0, 3) ? ic_p(AU_A) : 0, ic_self(0x18) = ic_p(0x14000), ic_self(0x1c) = (U)r.range(-1, 3);
    for (U at : {(U)AU_A, 0x10b00u}) rpq_table(at, swift_table(1), {AUV(8, 7002721, AuAny, AuW, AuW), AUV(4, 7002722, AuAny, AuW)}), apt_set(at + 4, (uint16_t)r.range(1, 3));
    for (U at : {(U)AU_B, 0x10a00u}) rpq_table(at, swift_table(2), {AUV(0, 7002723, AuAny, AuW, AuW), AUV(8, 7002724, AuMaybe<0x15000>, AuW, AuW, AuW, AuW), AUV(0xc, 7002725, AuAny, AuW)}), apt_set(at + 4, (uint16_t)r.range(1, 3)), *arena<U>(at + 0x10) = (U)r.range(0, 10);
    for (U k = 0; k < 0x40; k++) *arena<U>(AU_T + k * 4) = r.next(), *arena<U>(0x14000 + k * 4) = r.next();
}
// squares
static void poplar_piece(Rng &r) {
    rowan_args(r, 2), nt_handles(), rpv_global(0x130b540) = 0, ic_self(0x48) = ic_p(AU_T), ic_self(0x6c) = (U)r.range(0, 6), ic_self(0x4c) = ic_self(0x6c) + (U)r.range(0, 2), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu, apt_set(AU_A + 0xf8, (uint8_t)r.range(0, 5)), apt_set(AU_A + 0xf9, (uint8_t)r.range(0, 5));
    for (U k = 0; k < 6; k++) swift_ref(r, AU_T + k * 0x1c, 0x14, brief_thing(k % 4), 0, k);
    for (U k = 0; k < 4; k++) apt_set(BRIEF_THINGS + k * 0x200 + 0xf8, (uint8_t)r.range(0, 5)), apt_set(BRIEF_THINGS + k * 0x200 + 0xf9, (uint8_t)r.range(0, 5)), ic_self(0x78 + k * 4) = ic_self(0x6c) && r.range(0, 5) ? (U)r.range(0, (int)ic_self(0x6c) - 1) : ~0u;
}
// menus
static U __thiscall poplar_added(U self, U what) { return dev_note(7002726, self), dev_note(7002726, what), dev_next(); }
template <U AT, class... A> static U *__thiscall poplar_named(U *self, U **name, A... a) { return h6_note<AT>((U)(uintptr_t)self, a...), nb_note(AT, *name), self; }
static U __thiscall poplar_menu(U self, U name, U first, U wide, const U *place, U how, U scale, U style, U colour, U none) { return h6_note<0xc69e20>(self, name, first, wide, how, scale, style, colour, none), dev_note(0xc69e20, place[0]), dev_note(0xc69e20, place[1]), self; }
static void poplar_menus(Rng &r) { rowan_args(r, 8), arena<U>(0x60)[1] = r.range(0, 2) ? r.next() | 1 : 0, rpv_global(0xfb8364) = (U)(uintptr_t)&poplar_added; }
static U __thiscall poplar_row(U self, U name, U none, U **heard, U a, U b, U c, U colour, U d) { h6_note<0xc6caa0>(self, name, none, a, b, c, colour, d), dev_note(0xc6caa0, (*heard)[0]), dev_note(0xc6caa0, (*heard)[1]), (*heard)[1] += dev_next() % 2; for (U k = 0; k < 0x3c; k++) arena<U>(IC_SELF)[k] = dev_next(); return self; }
static U *__thiscall poplar_beside(U *self, U **name, U first, const U *place, U how, float scale, U style, U colour, U back) { return h6_note<0xc6a480>((U)(uintptr_t)self, first, place[0], place[1], how, *(U *)&scale, style, colour, back), nb_note(0xc6a480, *name), self; }
static void poplar_submenu(Rng &r) { rowan_args(r, 7), rpv_global(0xfb8364) = (U)(uintptr_t)&poplar_added, rpv_global(0xfb75dc) = (U)(uintptr_t)&poplar_added, ic_self(0xf4) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {AUV(0, 7002727, AuAny, AuW, AuW)}), *arena<U>(AU_A + 4) = (U)r.range(1, 2); }
// a sign
template <U AT> static U *__thiscall poplar_window(U *self, U a, U b) { h6_note<AT>((U)(uintptr_t)self, a, b); for (U k = 0; k < 0x14; k++) self[k] = dev_next(); return self; }
static void poplar_sign(Rng &r) {
    rowan_args(r, 3), whin_object(r, 0x12f8084, AU_D), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(AU_A) : 0, rpv_global(0x1310fd4) = ic_p(AU_B), rpv_global(0x130ac18) = 0, broom_kind(0x10e00, (U)r.range(0, 3) != 0, 0, 0);
    for (U at : {(U)AU_A, (U)AU_B}) rpq_table(at, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), apt_byte(r, at + 4, 1);
}
// a crossing
static U __thiscall poplar_next(U all, U after) {
    const U k = after ? (after - ic_p(AU_T)) / 0x100 + 1 : 0;
    return dev_note(0x4cce80, all), dev_note(0x4cce80, after), k < *arena<U>(AU_A + 0x60) ? ic_p(AU_T + k * 0x100) : 0;
}
static U __thiscall poplar_stands(U of, U *place) { return dev_note(0x843c30, of), dev_note(0x843c30, place[3]), place[0] = dev_next() & 0xbfffffff, place[1] = dev_next(), place[2] = dev_next() & 0xbfffffff, dev_next(); }
static U __thiscall poplar_square(U land, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(land, x, z), *column = (uint8_t)dev_next(), *row = (uint8_t)dev_next(), dev_next(); }
static U __fastcall poplar_way(U column, U row, U *way, U *near_by) { return h6_note<0x6b69e0>(column, row, *way, *near_by), *way = dev_next() % 4, dev_next(); }
static U __thiscall poplar_free(U self, U *ref, U none) { return h6_note<0x7a8f30>(self, ref[0], ref[1], none, (U)(ref[4] == (U)(uintptr_t)ref)), (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __thiscall poplar_nowhere(U *ref) { return dev_note(0x42e030, 1), feels_joined(ref, ic_p(0x1c040)), dev_next(); }
static void poplar_crossing(Rng &r) {
    brief_fresh(r), nt_handles(), whin_object(r, 0x1311650, AU_A), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x60) = (U)r.range(0, 5), rpv_global(0x12f4e4c) = r.next(), rpv_global(0x12f51b4) = 0, rpv_global(0x12f5494) = 1, broom_kind(0x10e00, 1, 0, 0), broom_kind(0x10e80, 0, 1, 0), broom_kind(0x10f00, 0, 0, 1), rpq_table(IC_SELF, swift_table(3), {{0xe0, (void *)&moor_two<7002728>}});
    for (U k = 0; k < 5; k++) {
        const U one = AU_T + k * 0x100;
        switch (r.range(0, 4)) {
        case 0: rpq_table(one, swift_table(0), {{4, (void *)&broom_class<0x10f00>}, AUV(0xa4, 7002729, AuUpTo<4>, AuW)}); break;
        case 1: case 2: rpq_table(one, swift_table(1), {{4, (void *)&broom_class<0x10e80>}, AUV(0xa4, 7002730, AuUpTo<4>, AuW)}); break;
        default: rpq_table(one, swift_table(2), {{4, (void *)&broom_class<0x10e00>}, AUV(0xa4, 7002731, AuUpTo<4>, AuW)});
        }
        *arena<U>(one + 0x70) = r.range(0, 4) ? 2 : (U)r.range(0, 4);
    }
}
// a texture
static U *__fastcall poplar_empty(U one) { return dev_note(0xbd0520, one & 0xff), re_text("", true); }
static U __fastcall poplar_surfaced(U *to, U **name, U none) { return re_note_bytes(0xc539c0, *name), dev_note(0xc539c0, none), *to = ic_p(AU_A), dev_next(); }
static void poplar_texture(Rng &r) {
    rowan_args(r, 3), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = (U)(uintptr_t)re_text(r.range(0, 1) ? "own.tex" : "x", true), arena<U>(0x60)[2] = (U)r.range(0, 2), rpv_global(0x13e6c3c) = r.next(), rpq_table(AU_A, swift_table(0), {AUV(0, 7002732, AuAny, AuW, AuW), AUV(4, 7002733, AuAny, AuW, AuW)}), rpq_table(AU_B, swift_table(1), {AUV(4, 7002734, AuAny, AuW), AUV(8, 7002735, AuAny, AuW)}), *arena<U>(AU_A + 0x28) = ic_p(AU_B);
    for (U k = 0; k < 3; k++) rpv_global(0x10f3208 + k * 0xc) = (r.range(0, 4) ? 0x100u >> r.range(0, 8) << 0 : 0) | (r.range(0, 4) ? 0 : 0x500) | (r.next() & 0xffff0000);
    if (r.range(0, 3)) *arena<U>(AU_A + 0x10) |= 2;
}
// cheers
static U __thiscall poplar_cheer(U self, U none, U from, U to, U *then, U *first) { return h6_note<0x40fb70>(self, none, from, to), nb_note(0x40fb70, then), nb_note(0x40fb70, first), --then[0], --first[0], self; }
static void __stdcall poplar_array(U all, U size, U many, U make, U unmake) { h6_note<0xddcf99>(all, size, many, make, unmake); }
static void poplar_cheers(Rng &r) { rowan_args(r, 1), poplar_many = 0, arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(AU_A) : 0, rpv_global(0x1306d5c) = ic_p(AU_B), apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_B + 4, 1), rpv_global(0x1306cd0) = poplar_thing(r), rpv_global(0x10ec9e4) = r.next(); }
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
            {0x54c8b0, poplar_burst, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U))fn)(a[0], a[1], a[2]), 0u; }, wordy_texts({all_there, AUC(ddedd7, AuUpTo<0x8000>), {0x47d160, (void *)poplar_sound}, AU(ce4770, AuAny, AuW, AuW)}), {0x1303cb0, 0x12fbe78, 0x1300b08, 0x12ff218, 0x12fcc94, 0x12fb1c4, 0x1303070, 0x12fe0d0, 0x12fcdc8, 0x1301d4c, 0x12fb874, 0x12ffb64, 0x13058cc, 0x12fbd44, 0x1300e34, 0x12fcfa4, 0x13003b4, 0x12feb50, 0x1303c94, 0x12ffad8}, 5000},
            {0x89c780, poplar_letters, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, {{0xbcdfc0, (void *)&poplar_alloc<4>}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x8915f0, (void *)poplar_ordered}, {0x402b90, (void *)poplar_each}, AU(cc1f30, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 5000},
            {0x69ccf0, poplar_typing, given, wordy_texts({all_there, {0xbce020, (void *)poplar_room}, AU(bce060, AuAny, AuW), {0xbce970, (void *)poplar_same}, {0xbb25a8, (void *)poplar_typed}}), {}, 3000},
            {0x69d9d0, poplar_read, given_two, wordy_texts({all_there, room, {0xbce020, (void *)poplar_room}, AU(bce060, AuAny, AuW), {0xbb2572, (void *)poplar_is_editor}, AU(69ba20, AuUpTo<5>, AuW, AuW, AuW), {0xbb25a2, (void *)poplar_readings}}), {0xf2633c}, 5000},
            {0xa33800, poplar_trick, answers_of, {all_there, handle, let_go, AUC(4751e0, AuUpTo<0x8000>), AU(a33650, AuUpTo<2>, AuW, AuW, AuW), AU(a29230, AuFirst, AuW, AuW, AuW, AuW), AU(a29e80, AuAny, AuW, AuW, AuW)}, {0x1342768}, 10000},
            {0x733b90, poplar_ride, nothing, {let_go, no_handle, AU(7381d0, AuAny, AuW), AUC(40a010, AuAny), AU(71cb80, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(880f60, AuAny, AuW)}, {0x130647c, 0x1310f90}, 10000},
            {0x43fbc0, poplar_view, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(6a3bf0, AuAny, AuW), AU(475d50, AuAny, AuW), AU(475d00, AuAny, AuW, AuW), AU(476930, AuAny, AuW), AUC(496b70, AuAny), AU(bd1880, AuAny, AuW), AU(bd36c0, AuAny, AuW), AU(bd37e0, AuAny, AuW), AU(c07c20, AuAny, AuW), AU(440ed0, AuAny, AuW), AU(c02720, AuAny, AuW)}, {0x12f4b0c}, 5000},
            {0x9c9fa0, poplar_flat, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(9cbb40, AuAny, AuW), AUC(477680, AuAny), AU(9ced80, AuAny, AuW, AuW), AU(9ceb20, AuAny, AuW, AuW), AU(cd2b50, AuAny, AuW), AU(800940, AuAny, AuW)}, {0x13414f4}, 5000},
            {0x7875d0, poplar_page, given, wordy_texts({alloc, AU(770820, AuFirst, AuW, AuW, AuW, AuW), AU(7a5a20, AuFirst, AuW, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW), AU(7705f0, AuAny, AuW), AU(7a4a90, AuAny, AuW)}), {0x13069c0, 0x13069dc, 0x13069f8, 0x1306a14}, 5000},
            {0xa40080, poplar_shading, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {{0xa3fb60, (void *)poplar_surface}, {0xbc8a30, (void *)poplar_is_lit}}, {}, 20000},
            {0xa1bfe0, poplar_line, given_two, wordy_texts({all_there, room, {0xa1be00, (void *)poplar_changed}, {0xbe4060, (void *)poplar_put}}), {}, 3000},
            {0x4824b0, poplar_lines, nothing, {AU(4823c0, AuAny, AuW), AU(cd75c0, AuAny, AuW), AUF(bec340, AuAt<0x10a00>, AuW, AuW, AuW), AUF(be8fe0, AuAt<0x10b00>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13d0db8, 0x1400304, 0x14002fc}, 10000},
            {0x821ae0, poplar_piece, given_two, {handle, let_go, AU(820f70, AuAny, AuW, AuW), AU(821370, AuAny, AuW, AuW), AU(81fb70, AuUpTo<2>, AuW, AuW), {0x8156c0, (void *)&auc_assigned<0x8156c0>}, AU(81f120, AuAny, AuW, AuB, AuW)}, {0x130b540}, 20000},
            {0xc6a480, poplar_menus, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]); }, wordy_texts({{0xbcdfc0, (void *)&poplar_alloc<0xc0>}, {0xc69e20, (void *)poplar_menu}, {0xc66d30, (void *)&poplar_named<0xc66d30, U, U>}, {0xc65f20, (void *)&poplar_named<0xc65f20, U>}, AU(c67710, AuAny, AuW, AuW)}), {0xfb8364}, 3000},
            {0xc6cb20, poplar_submenu, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); }, wordy_texts({{0xbcdfc0, (void *)&poplar_alloc<0xf0>}, {0xbd05b0, (void *)h9u_empty}, {0xc6caa0, (void *)poplar_row}, {0xc65f20, (void *)&poplar_named<0xc65f20, U>}, {0xc661d0, (void *)&poplar_named<0xc661d0, U, U>}, AU(c67710, AuAny, AuW, AuW), {0xc6a480, (void *)poplar_beside}}), {0xfb8364, 0xfb75dc}, 3000},
            {0x88c030, poplar_sign, answers_three, wordy_texts(with(makers, {{0xbcdfc0, (void *)&poplar_alloc<0x2c>}, AU(833a40, AuAny, AuW, AuW, AuW, AuW), {0x659770, (void *)&rpv_new<0x659770, 0x12f8084, 0x54, U>}, {0x63c840, (void *)&poplar_window<0x63c840>}, AU(8088c0, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(8087e0, AuAny, AuW, AuW), {0x4040f0, (void *)moss_style}, {0xbd1420, (void *)glad_there}, ref_gone})), {0x12f8084, 0x1310fd4, 0x130ac18}, 5000},
            {0x7aa730, poplar_crossing, says, {all_there, known, ground, ground_ready, handle, unlinked, AUC(841750, AuAny), {0x4cce80, (void *)poplar_next}, {0x843c30, (void *)poplar_stands}, {0x8bcc90, (void *)poplar_square}, {0x6b69e0, (void *)poplar_way}, {0x7a8f30, (void *)poplar_free}, {0x42e030, (void *)poplar_nowhere}, {0x40f6e0, (void *)feels_of}}, {0x1311650, 0x12f4e4c, 0x12f51b4, 0x12f5494}, 10000},
            {0xc54dc0, poplar_texture, answers_three, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AUF(ca24f0, AuAny, AuW, AuW), {0xbd0520, (void *)poplar_empty}, AU(c505b0, AuAny, AuW), {0xc539c0, (void *)poplar_surfaced}, AU(c51760, AuAny, AuW)}, {0x13e6c3c, 0x10f3208, 0x10f3214, 0x10f3220}, 10000},
            {0x7b6180, poplar_cheers, answers_of, wordy_texts(with(makers, {alloc, AU(cd2b30, AuAny, AuW, AuW), AU(8fb150, AuAny, AuW), AU(cded30, AuAny, AuW, AuW, AuW), {0x40fb70, (void *)poplar_cheer}, AU(40fb30, AuFirst, AuW, AuW, AuW), AU(40fb00, AuFirst, AuW), AU(40fa80, AuFirst, AuW), AU(410420, AuFirst, AuW, AuW), {0xddcf99, (void *)poplar_array}, AU(7c0b40, AuFirst, AuW), AU(7b1930, AuFirst, AuW, AuW, AuW)})), {0x1306d5c, 0x1306cd0, 0x10ec9e4}, 5000},
        });
    }
#endif
