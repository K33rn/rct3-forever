// Twenty-three more functions: what is kept in files, pools and floods, the park's edges, a guest's places to go, lights, windows ended, names, models split (forever/src/rewrite/repeats_zzzzy.cpp).
#if EQUIV_PART == 1
static U __thiscall sedge_wrote(U to, const uint8_t *from, U bytes) { h6_note<0xbe4060>(to, bytes); for (U i = 0; i < bytes; i++) dev_note(0xbe4060, from[i]); return dev_next(); }
static void sedge_text(Rng &r) { rowan_args(r, 2), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = ic_p(AU_B), ic_self(0x28) = (U)r.range(0, 8) * 4, *arena<U>(AU_A + ic_self(0x28)) = wordy_any(); }
// a guest's places to go
static U __thiscall sedge_there(U self, U *to, U one) { h6_note<7002760>(self, to[3], one); for (U k = 0; k < 3; k++) to[k] = dev_next(); return (dev_next() & ~0xffu) | (dev_next() % 8 != 0); }
static U __thiscall sedge_from(U self, U *to) { dev_note(0x7a06d0, self); for (U k = 0; k < 4; k++) to[k] = dev_next(); return (U)(uintptr_t)to; }
static U __thiscall sedge_square(U self, const U *place, U none) { h6_note<0x71b370>(self, place[0], place[1], place[2], place[3], none); return dev_next() % 8 ? ic_p(AU_C + dev_next() % 2 * 0x40) : 0; }
static U __thiscall sedge_way(U self, const U *ends, const U *way, U one, U a, U b) { return h6_note<0x7e8ca0>(self, ends[0], ends[1], ends[2] & 0xffffff, ends[3] & 0xffff, way[0], way[1], way[2], one, a, b), (dev_next() & ~0xffu) | (dev_next() % 8 != 0); }
static U __thiscall sedge_goal(U *self, U there, U how, U what, U whose) { h6_note<0x79f970>((U)(uintptr_t)self, there, how, what, whose); for (U k = 0; k < 13; k++) self[k] = dev_next(); return self[10] = how, (U)(uintptr_t)self; }
static void sedge_goals(Rng &r) {
    static const U STATES[] = {0, 4, 0xe, 0xf, 0x13, 0x14, 1, 3, 5, 0x15};
    U *const a = arena<U>(0x60);
    rowan_args(r, 4), a[0] = ic_p(AU_B), a[1] = 1u << r.range(0, 2), a[2] = r.range(0, 1) ? r.next() & ~0xffu : r.next() | 1, rpq_table(AU_B, swift_table(0), {{0x30, (void *)sedge_there}, AUV(0x28, 7002761, AuAny, AuW)});
    whin_object(r, 0x130625c, AU_D), apt_byte(r, AU_D + 0x2c, 1), rpv_global(0x1309e20) = aspen_id(r), ic_self(0x190) = STATES[r.range(0, 9)], ic_self(0x408) = (U)r.range(0, 7);
    const U many = (U)r.range(0, 3);
    U before = IC_SELF + 0x540;
    ic_self(0x544) = ic_self(0x54c) = 0;
    for (U k = 0; k <= many; k++) {
        const U node = k < many ? 0x10800 + k * 0x10 : IC_SELF + 0x54c;
        *arena<U>(before) = ic_p(node), *arena<U>(node + 4) = ic_p(before), before = node;
        if (k < many) *arena<U>(node + 8) = ic_p(0x10880 + k * 0x40), *arena<U>(0x10880 + k * 0x40 + 0x28) = 1u << r.range(0, 2), *arena<U>(0x10880 + k * 0x40 + 0x30) = (U)r.range(0, 2);
    }
}
// pools in land
static void sedge_land(Rng &r) {
    rowan_args(r, 2), whin_object(r, 0x1311650, AU_A), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(AU_B);
    const int wide = r.range(1, 4), deep = r.range(1, 4);
    apt_set(AU_B + 4, (uint8_t)wide), apt_set(AU_B + 5, (uint8_t)deep), apt_set(IC_SELF + 0x58, (uint8_t)r.range(wide, 4)), ic_self(0x5c) = ic_p(0x14000), ic_self(0x60) = r.next();
    for (U k = 0; k < 32; k++) {
        U *const half = arena<U>(0x14000 + k * 0x18);
        half[0] = r.next(), half[1] = r.range(0, 3) ? ic_p(AU_D + (k & 3) * 0x10) : 0, half[3] = r.range(0, 1) ? ic_self(0x60) : r.next(), half[4] = r.range(0, 3) ? 0 : r.next();
    }
}
static void sedge_pool(Rng &r) {
    sedge_land(r), arena<U>(0x60)[1] = (U)(r.range(0, 1) ? r.range(-3, -1) : r.range(0, 5)), ic_self(0x160) = ic_p(AU_C), ic_self(0x164) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 12) = r.range(0, 2) ? r.next() | 1 : 0;
}
static U __thiscall sedge_fall(U self, U pool, const U *where) { h6_note<0x942280>(self, pool, *where), *(U *)(uintptr_t)(self + 0x174) += dev_next() % 3 == 0; return dev_next(); }
static U __thiscall sedge_box(U self, U *message, U *title, U over, U buttons, U *start, U how) { return h6_note<0x6a6ac0>(self, over, buttons, how), nb_note(0x6a6ac0, message), nb_note(0x6a6ac0, title), nb_note(0x6a6ac0, start), dev_next(); }
// lights
static U __thiscall sedge_more(U *list, U room) {
    h6_note<0x4d01a0>((U)(uintptr_t)list, room), list[3] = 8;
    for (U k = 0; k < 8; k++) ((U *)(uintptr_t)list[1])[k] = (k * 3 + 1) % 8;
    return dev_next();
}
static void sedge_lights(Rng &r) {
    U *const a = arena<U>(0x60);
    rowan_args(r, 6), nt_handles(), a[1] = (U)r.range(-2, 5), a[2] = (U)r.range(-2, 5), ic_self(0x94) = ic_p(0x14000), ic_self(0x98) = ic_p(AU_D), ic_self(0xa0) = (U)r.range(0, 7), ic_self(0x9c) = (U)r.range(0, (int)ic_self(0xa0));
    *arena<U>(AU_B + 0x54) = ic_p(AU_C), apt_byte(r, AU_B + 0x2c, 1), apt_set(AU_C + 4, (uint8_t)r.range(1, 4)), apt_set(AU_C + 5, (uint8_t)r.range(1, 4));
    for (U k = 0; k < 8; k++) *arena<U>(AU_D + k * 4) = (k * 5 + 2) % 8, quick_link(0x14000 + k * 0x2c + 0x18 - IC_SELF, k), *arena<U>(0x14000 + k * 0x2c + 0x1c) = ic_p(0x1c000 + k % 3 * 0x40);
}
// keys
static void sedge_keys(Rng &r) {
    static const U KEYS[] = {0x200001d, 0x200006b, 0x200002a, 0x2000036, 0x2000038, 0x2000076, 0x200001e, 0x200001c, 0x200006c, 0x2000077, 0, 0x100001d};
    brief_fresh(r), ic_self(0x38) = aspen_or_none(r, AU_A), ic_self(0x34) = (U)r.range(-1, 5);
    for (U k = 0; k < 4; k++) ic_self(0x24 + k * 4) = KEYS[r.range(0, 11)];
}
// a group
static void sedge_group(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130654c) = 0, rpv_global(0x13064bc) = 1, broom_kind(0x10e00, 1, 1, 0);
    const bool waits = r.range(0, 1);
    ic_self(0xe4) = waits ? 4 : (U)r.range(0, 5), ic_self(0x48) = (U)r.range(0, 3), ic_self(0x60) = ic_p(0x10800), ic_self(0x44) = r.range(0, 1) ? 10 : r.next(), ic_self(0x6c) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), ic_self(0x118) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), apt_byte(r, IC_SELF + 0x1a0, 1);
    for (U k = 0; k < 3; k++) {
        const U at = 0x14000 + k * 0x800;
        rpq_table(at, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), rpq_table(at + 0x400, swift_table(1), {AUV(0x78, 7002762, AuAny, AuW)});
        quick_link(0x10800 + k * 0x14 - IC_SELF, k), *arena<U>(0x10804 + k * 0x14) = ic_p(0x1c000 + k * 0x40), *arena<U>(0x1c00c + k * 0x40) = ic_self(0xe4) == 4 || r.range(0, 2) ? ic_p(at) : 0;
    }
    quick_link(0x4c, 4), quick_link(0x84, 5), ic_self(0x50) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), ic_self(0x88) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), rpv_global(0x10ef8cc) = ic_p(AU_D), *arena<U>(AU_D) = ic_p(AU_D + 0x10);
}
// a list drawn
static U __stdcall sedge_set(U card, U which, const U *matrix) { h6_note<7002763>(card, which); for (U k = 0; k < 16; k++) dev_note(7002763, matrix[k]); return dev_next(); }
template <class... A> static U __thiscall sedge_effect(U *to, const U *effect, const U *pass, A...) { dev_note(0xc73150, *effect), dev_note(0xc73150, *pass); for (U k = 0; k < 3; k++) to[k] = dev_next(); return (U)(uintptr_t)to; }
static void sedge_drawn(Rng &r) {
    U *const a = arena<U>(0x60);
    rowan_args(r, 4), a[0] = (U)r.range(0, 6), a[1] = ic_p(AU_A), a[2] = ic_p(AU_B), a[3] = ic_p(AU_D), broom_list(AU_D, 0x10800, (U)r.range(0, 4)), ic_self(0x24c) = ic_p(0x10f80);
    rpq_table(0x10f80, swift_table(0), {{0xb0, (void *)sedge_set}}), rpq_table(IC_SELF, swift_table(1), {AUV(0xb0, 7002764, AuAny, AuW, AuW, AuIn<3>)});
    for (U k = 0; k < 4; k++) *arena<U>(0x10808 + k * 0x10) = ic_p(AU_C + k * 0x20), *arena<U>(AU_C + k * 0x20 + 0xc) = ic_p(0x10900 + (U)r.range(0, 1) * 0x20), *arena<U>(AU_C + k * 0x20 + 0x10) = ic_p(0x10a00 + (U)r.range(0, 1) * 0xc0);
    for (U k = 0; k < 2; k++) rpq_table(0x10900 + k * 0x20, swift_table(2), {AUV(4, 7002765, AuAny, AuW)}), *arena<uint16_t>(0x10904 + k * 0x20) = (uint16_t)r.range(1, 4);
}
// a box
static U __thiscall sedge_seen(U self, const U *corners, U many) { h6_note<7002766>(self, many); for (U k = 0; k < 16; k++) dev_note(7002766, corners[k]); return (dev_next() & ~0xffu) | (dev_next() % 6 == 0); }
static void sedge_box_at(Rng &r) {
    rowan_args(r, 2), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = ic_p(AU_B), rpq_table(IC_SELF, swift_table(0), {{0x1c, (void *)sedge_seen}});
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 4) = r.next() & 0xbfffffff, *arena<U>(AU_B + k * 4) = r.next() & 0xbfffffff;
}
// things read
template <U AT> static U __cdecl sedge_kind() { return dev_note(AT, 1), ic_p(AU_B + dev_next() % 8 * 0x20); }
static U __thiscall sedge_joined(U self, const U *number, const U *kind) { return h6_note<0x7fbe30>(self, *number, *kind), dev_next(); }
static U __thiscall sedge_past(U file, U *to, U bytes) { return h6_note<0x809210>(file, bytes), *to = dev_next() % 4, (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
template <U AT, U WHERE> static U __thiscall sedge_sized(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), list[0] = ic_p(WHERE), dev_next(); }
static void sedge_things(Rng &r) {
    rowan_args(r, 1), arena<U>(0x60)[0] = ic_p(AU_A), *arena<U>(AU_A + 8) = (U)r.range(0, 0x100), *arena<U>(AU_A + 4) = *arena<U>(AU_A + 8) + (U)r.range(-1, 4) * 4, *arena<U>(AU_A + 0xc) = *arena<U>(AU_A + 8) + (U)r.range(0, 12) * 4 + (U)r.range(0, 1);
    for (U k = 0; k < 16; k++) *arena<U>(AU_A + 0x10 + k * 4) = (U)r.range(0, 3);
}
// edges
static void sedge_edges(Rng &r) {
    U *const a = arena<U>(0x60);
    rowan_args(r, 4), ic_self(0x2c) = aspen_or_none(r, AU_D), apt_set(IC_SELF + 0x30, (uint8_t)1), *arena<U>(AU_A + 0x54) = ic_p(AU_B), apt_byte(r, AU_A + 0x2c, 1), apt_set(AU_B + 4, (uint8_t)r.range(1, 4)), apt_set(AU_B + 5, (uint8_t)r.range(1, 4)), *arena<U>(AU_B + 0x24) = ic_p(0x14000);
    a[0] = (U)r.range(-1, 2), a[1] = (U)r.range(-1, 2), a[2] = (U)r.range(0, 5), a[3] = (U)r.range(0, 5);
    for (U k = 0; k < 16; k++) apt_set(0x14012 + k * 0x18, (uint8_t)((r.next() & 0xf9) | (r.range(0, 2) ? 2 : 0) | (r.range(0, 3) ? 0 : 4)));
}
// a window with a list
static void sedge_many(Rng &r, U list, U at) {   // some of them in it
    ic_self(list) = ic_p(at), ic_self(list + 4) = (U)r.range(-1, 3);
    for (U k = 0; k < 3; k++) *arena<U>(at + k * 4) = aspen_thing(r);
    if ((int)ic_self(list + 4) <= 0 && r.range(0, 1)) ic_self(list) = 0;
}
static void sedge_window(Rng &r) {
    brief_fresh(r), aspen_things(r, {0x104, 0x108, 0x10c, 0xec, 0xe8, 0x11c}), sedge_many(r, 0xf0, AU_A), sedge_many(r, 0xf8, AU_A + 0x20), sedge_many(r, 0x120, AU_A + 0x40), aspen_holds(0x110, AU_D), rpv_global(0x1341408) = ic_p(AU_B), *arena<U>(AU_B + 0xc) = ic_p(AU_B + 0x40), *arena<U>(AU_B + 0x10) = (U)r.range(-1, 3);
    for (U k = 0; k < 3; k++) *arena<U>(AU_B + 0x40 + k * 4) = ic_p(0x10800 + k * 0x100);
}
// a name looked at
static void sedge_names(Rng &r) {
    rowan_args(r, 1), arena<U>(0x60)[0] = ic_p(AU_B), *arena<U>(AU_B + 0x20) = wordy_any(), apt_byte(r, IC_SELF + 0xa4, 5), ic_self(0x84) = r.range(0, 7) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 8) = ic_p(AU_C), broom_list(AU_C + 0x24, 0x10800, (U)r.range(0, 3)), broom_list(IC_SELF + 0x88, 0x10840, (U)r.range(0, 3));
    for (U k = 0; k < 3; k++) *arena<U>(0x10808 + k * 0x10) = ic_p(0x10900 + k * 8), *arena<U>(0x10900 + k * 8) = (U)r.range(0, 2) ? 1 : r.next(), *arena<U>(0x10904 + k * 8) = wordy_any(), *arena<U>(0x10848 + k * 0x10) = ic_p(0x10980 + k * 8), *arena<U>(0x10980 + k * 8) = wordy_any();
}
// a layout of vertices
static void __stdcall sedge_array(U all, U size, U many, U make, U unmake) { for (U v : {all, size, many, make, unmake}) dev_note(0xddcf99, v); for (U k = 0; k < many; k++) ((U *)(uintptr_t)all)[k] = wordy_any(); }
static U __thiscall sedge_layout(U self, U **names, const U *kinds, const U *forms, const U *which, U many) {
    dev_note(0xc4e120, self), dev_note(0xc4e120, many);
    for (U k = 0; k < many; k++) nb_note(0xc4e120, names[k]), dev_note(0xc4e120, kinds[k]), dev_note(0xc4e120, forms[k]), dev_note(0xc4e120, which[k]);
    return dev_next();
}
static void sedge_vertices(Rng &r) {
    U *const a = arena<U>(0x60);
    rowan_args(r, 7), a[3] = ic_p(AU_A), a[4] = ic_p(AU_A + 0x10), a[5] = ic_p(AU_A + 0x20), a[6] = ic_p(AU_B), *arena<U>(AU_B) = ic_p(AU_C), *arena<U>(AU_B + 4) = ic_p(AU_D), *arena<U>(AU_B + 8) = (U)r.range(0, 5), rpv_global(0x13e6ba8) = wordy_any(), rpv_global(0x13e6ba4) = wordy_any();
    for (U k = 0; k < 5; k++) *arena<U>(AU_D + k * 4) = wordy_any();
}
// a day drawn
static void sedge_day(Rng &r) {
    brief_fresh(r), apt_byte(r, IC_SELF + 0xed, 1), apt_byte(r, IC_SELF + 0xbc, 1), apt_byte(r, IC_SELF + 0xb8, 1), apt_byte(r, IC_SELF - 0x10, 1), ic_self(0x74) = aspen_or_none(r, AU_A), ic_self(0x20) = (U)r.range(-1, 2), ic_self(0x1c) = (U)r.range(0, 4), ic_self(0xf4) = ic_p(AU_B), rpq_table(AU_B + 0x10, swift_table(0), {AUV(4, 7002767, AuAny, AuW, AuOutW<3>, AuW)});
    for (U at : {0x13cdf88u, 0x13cdf8cu, 0x13cdf90u, 0x12f56d8u}) rpv_global(at) = (U)r.range(0, 2);
    ic_self(0xc4) = (U)r.range(0, 2), rpv_global(0x13cdfe4) = r.next(), rpv_global(0x10f24fc) = r.next(), rpv_global(0x10f2500) = r.next();
}
// a window of rides
static U __thiscall sedge_row_gone(U self, U how) { h6_note<7002768>(self, how), ic_self(0xf0) = *(U *)(uintptr_t)ic_self(0xf0); return dev_next(); }
static U __thiscall sedge_fewer(U *list, U many) { return h6_note<0x6719e0>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static void sedge_row_list(U many) { broom_list(IC_SELF + 0xf0, 0x10800, many); for (U k = 0; k < many; k++) *arena<U>(0x10808 + k * 0x10) = ic_p(0x10900 + k * 0x10); }
static U __fastcall sedge_told(U self) { return dev_note(0x672080, self), sedge_row_list(dev_next() % 3), dev_next(); }
static void sedge_rides(Rng &r) {
    brief_fresh(r), aspen_things(r, {0x10c, 0x108, 0x134, 0x12c, 0x130, 0x110, 0x114, 0x144}), sedge_row_list((U)r.range(0, 3)), aspen_holds(0x13c, AU_D), ic_self(0x124) = aspen_id(r), ic_self(0x11c) = aspen_id(r), rpv_global(0x12f8194) = r.range(0, 1) ? ic_p(IC_SELF) : r.next(), ic_self(0x14c) = (U)r.range(0, 4), ic_self(0x148) = ic_p(AU_A);
    for (U k = 0; k < 4; k++) rpq_table(0x10900 + k * 0x10, swift_table(4), {{0, (void *)sedge_row_gone}}), *arena<U>(AU_A + k * 4) = ic_p(AU_B + k * 0x10);
    if (!ic_self(0x14c) && r.range(0, 1)) ic_self(0x148) = 0;
}
// a look chosen
static U __thiscall sedge_boxes(U *list, U many) { return h6_note<0x745c80>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static void sedge_look(Rng &r) {
    static const char *const NAMES[] = {"Red one", "", "Other"};
    rowan_args(r, 2);
    const U part = arena<U>(0x60)[0] = (U)r.range(0, 2), its = 0x114 + part * 0x4c;
    aspen_many = 0, rpq_table(IC_SELF, swift_table(3), {AUV(0xe4, 7002769, AuAny, AuW)}), ic_self(0x3ec) = ic_p(0x14800), ic_self(0xe4) = ic_p(AU_A), *arena<U>(AU_A + part * 4 + 0xc) = wordy_any(), ic_self(its + 0x38) = (U)r.range(0, 2), ic_self(its + 0x44) = ic_p(0x10800), ic_self(its + 0x48) = (U)r.range(0, 4), *arena<U>(0x14800 + 0xd94 + part * 0x10) = ic_p(0x10900);
    for (U k = 0; k < 4; k++) *arena<U>(0x10800 + k * 4) = aspen_thing(r);
    for (U k = 0; k < 3; k++) *arena<U>(0x10900 + k * 0x1c + 0x14) = ic_p(0x10a00 + k * 0x10), *arena<U>(0x10900 + k * 0x1c + 0x18) = r.range(0, 3) ? (U)(uintptr_t)NAMES[r.range(0, 2)] : 0, apt_set(0x10a0f + k * 0x10, (uint8_t)r.range(0, 4));
}
// a name of its own
static U __fastcall sedge_name_of(U ride) { return dev_note(0x98da70, ride), ride + 0x80; }
static U __cdecl sedge_number(uint16_t *to, const char *form, int number) {
    char words[12];
    ra_letters(0xbcfe60, form), dev_note(0xbcfe60, (U)number), sprintf(words, "%d", number);
    U k = 0;
    do to[k] = (uint8_t)words[k]; while (words[k++]);
    return dev_next();
}
static int __thiscall sedge_compared(U **a, U **b) { return nb_note(0xbce970, *a), nb_note(0xbce970, *b), dev_next() % (*arena<U>(AU_D) ? 4 : 40) ? (int)(dev_next() | 1) : 0; }
static void sedge_rides_named(Rng &r) {
    brief_fresh(r), ic_self(0) = wordy_any(), *arena<U>(AU_D) = (U)r.range(0, 1), rpv_global(0x10f0ce8) = ic_p(AU_A);
    const U many = (U)r.range(0, 5);
    for (U k = 0; k < 6; k++) *arena<U>(AU_A + k * 0x10) = k < many ? r.next() | 1 : 0, *arena<U>(AU_A + k * 0x10 + 8) = r.range(0, 19) ? brief_thing(k) : 0, *arena<U>(BRIEF_THINGS + k * 0x200 + 0x74) = ic_p(AU_A + (r.range(0, 9) ? k + 1 : 6) * 0x10), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x80) = wordy_any();
    *arena<U>(AU_A + 0x60) = 0;
}
// a model split
enum : U { SEDGE_CORNERS = 65440 };
static U g_sedge_corners[SEDGE_CORNERS * 3], g_sedge_places[SEDGE_CORNERS * 3], g_sedge_numbers[0x20], g_sedge_bytes[2];
template <U K> static U __fastcall sedge_buffer(U many, U one) { return dev_note(0xbffb60 + K, many), dev_note(0xbffb60 + K, one), g_sedge_bytes[K] = many * (K ? 12 : 2), *arena<uint16_t>(AU_A + K * 0x10 + 4) = (uint16_t)(1 + dev_next() % 2), ic_p(AU_A + K * 0x10); }
static U __fastcall sedge_corners_for(U many, U one, U how) { return dev_note(0xbec340, how), sedge_buffer<1>(many, one); }
template <U K> static U __thiscall sedge_opened(U self, U from, U many, U how) { return memset(K ? g_sedge_places : g_sedge_numbers, 0, g_sedge_bytes[K]), h6_note<7002770 + K>(self, from, many, how), dev_next() % 8 ? (U)(uintptr_t)(K ? g_sedge_places : g_sedge_numbers) : 0; }
template <U K> static U __thiscall sedge_shut(U self) {   // what was put there, some of it when it is much
    const U *const all = K ? g_sedge_places : g_sedge_numbers, many = g_sedge_bytes[K] / 4, by = many > 0x100 ? 251 : 1;
    U sum = 0;
    for (U k = 0; k < many; k += by) sum = (sum ^ all[k]) * 16777619;
    return dev_note(7002772 + K, self), dev_note(7002772 + K, sum), dev_note(7002772 + K, many ? all[many - 1] : 0), dev_next();
}
static void sedge_split(Rng &r) {
    static const bool is_filled = [] { for (U k = 0; k < SEDGE_CORNERS * 3; k++) g_sedge_corners[k] = k * 2654435761u; return true; }();
    U *const a = arena<U>(0x60);
    const bool is_large = is_filled && r.range(0, 1);
    const int many = r.range(0, 6);
    rowan_args(r, 10), a[4] = ic_p(AU_C), a[5] = (U)r.range(0, 5), a[6] = (U)(uintptr_t)g_sedge_corners, a[7] = ic_p(AU_T), a[8] = is_large ? (U)SEDGE_CORNERS : 40, a[9] = (U)many * 3;
    const int first = r.range(0, 2), second = first + r.range(1, 3);
    for (int k = 0; k < many * 3; k++) *arena<U>(AU_T + k * 4) = (U)(!is_large ? r.range(0, 39) : k / 3 < first ? r.range(0, 60) : k / 3 < second ? r.range(65380, 65407) : r.range(65385, 65439));
    for (U k = 0; k < 2; k++) rpq_table(AU_A + k * 0x10, swift_table(k), {AUV(0, 7002774, AuAny, AuW, AuW), {8, k ? (void *)&sedge_opened<1> : (void *)&sedge_opened<0>}, {0xc, k ? (void *)&sedge_shut<1> : (void *)&sedge_shut<0>}});
    memset(g_sedge_numbers, 0, sizeof g_sedge_numbers), memset(g_sedge_places, 0, 0x200);
}
// textures to draw on
template <class... A> static U __thiscall sedge_empties(U self, A... a) { dev_note(0x416110, self), (dev_note(0x416110, a & 0xffff), ...); return dev_next(); }
static U __fastcall sedge_texture(U form, U wide, U high, U is, U kind, U one) { for (U v : {form, wide, high, is, kind, one}) dev_note(0xbfacb0, v); return dev_next() % 6 ? ic_p(AU_A + dev_next() % 2 * 0x10) : 0; }
static U __thiscall sedge_layer(U self, U which, const U *said) { return h6_note<0xbe63b0>(self, which, said[0] & 0xffff, said[1], *(U *)(uintptr_t)said[1]), dev_next(); }
static void sedge_layers(Rng &r) {
    U *const a = arena<U>(0x60);
    rowan_args(r, 8), a[1] = (U)r.range(0, 11), a[2] = r.range(0, 1) ? 0x20 : r.next(), a[3] = r.range(0, 1) ? r.next() & ~0xffu : r.next() | 1, a[5] = (U)r.range(-1, 4), a[6] = (U)r.range(-1, 4), ic_self(0x24) = (U)r.range(4, 0x20);
    for (U k = 0; k < 2; k++) rpq_table(AU_A + k * 0x10, swift_table(0), {AUV(0x48, 7002775, AuAny, AuW), AUV(0x4c, 7002776, AuAny, AuW)});
}
// words drawn
static U __thiscall sedge_held(U self, U *to, U a, U b, U how) { return h6_note<7002777>(self, a, b, how), to[0] = 8, to[1] = dev_next() % 10 ? ic_p(0x14000) : 0, dev_next(); }
static U __thiscall sedge_said(U self, U name, U **text) { return h6_note<0x45fe30>(self, name), nb_note(0x45fe30, *text), *text = (U *)(uintptr_t)wordy_any(), dev_next(); }
static U __stdcall sedge_from_file(const U *shown, U a, const U *area, const char *path, U b, U c, U d, U e) {
    for (U k : {2, 8, 9, 10, 11}) dev_note(0xcf478b, shown[k]);
    for (U k = 0; k < 4; k++) dev_note(0xcf478b, area[k]);
    for (U v : {a, b, c, d, e}) dev_note(0xcf478b, v);
    return ra_letters(0xcf478b, path), dev_next() % 3 ? dev_next() | 1 : 0;
}
template <U AT> static U __thiscall sedge_film(const U *self, U **path, U texture, U wide, U high, U file, U, U, U a, U b) { return h6_note<AT>(0, self[0], texture, wide, high, file, a, b), nb_note(AT, *path), (dev_next() & ~0xffu) | (dev_next() % 2); }
template <U AT, U WHERE> static U __thiscall sedge_number_at(U self) { return dev_note(AT, self), *arena<U>(WHERE); }
static void sedge_words(Rng &r) {
    static const int SIZES[] = {-1, 0, 8, 32, 0x800, 0x801};
    brief_fresh(r), ic_self(0x28) = (U)(r.range(0, 3) ? 16 : SIZES[r.range(0, 5)]), ic_self(0x2c) = (U)(r.range(0, 3) ? 16 : SIZES[r.range(0, 5)]), apt_byte(r, IC_SELF + 0x34, 5), apt_set(IC_SELF + 0x35, (uint8_t)(r.range(0, 9) != 0)), ic_self(0x38) = aspen_or_none(r, AU_A), ic_self(0x40) = ic_p(AU_B), ic_self(0x44) = (U)r.range(0, 3), ic_self(0x50) = (U)r.range(0, 4), apt_byte(r, IC_SELF + 0x4d, 1), ic_self(0x54) = aspen_id(r), rpv_global(0x1106e38) = r.next();
    *arena<U>(AU_D) = 8, *arena<U>(AU_D + 4) = (U)r.range(1, 16) * 2;
    rpq_table(AU_A, swift_table(0), {{0x18, (void *)sedge_held}, AUV(0x1c, 7002778, AuAny, AuW), AUV(0x20, 7002779, AuAny, AuW, AuW), {0x34, (void *)&sedge_number_at<7002780, AU_D>}, {0x38, (void *)&sedge_number_at<7002781, AU_D + 4>}, AUV(0x4c, 7002782, AuAny, AuW)}), *arena<U>(AU_A + 0x10) = *arena<U>(AU_A);
    for (U k = 0; k < 0x80; k++) *arena<U>(0x14000 + k * 4) = r.next();
}
// a file opened by its name
static void sedge_named_file(Rng &r) { broom_opens(r), arena<U>(0x60)[0] = ic_p(AU_D), *arena<U>(AU_D) = wordy_text(re_one_of(RE_WORDS), true); }
// a mesh
static U __thiscall sedge_reads(U file, uint8_t *to, U bytes) {
    dev_note(0xbe5020, file), au_note<0xbe5020>((U)(uintptr_t)to), dev_note(0xbe5020, bytes);
    if (bytes == 2) *(uint16_t *)to = (uint16_t)(dev_next() % 6 ? rpv_global(0x13e6f68) : dev_next());
    else if (bytes == 4) *(U *)to = dev_next() % 4;
    else if (bytes == 1) *to = (uint8_t)(dev_next() % 6);
    else for (U k = 0; k < bytes; k++) to[k] = (uint8_t)dev_next();
    return dev_next();
}
static void sedge_mesh(Rng &r) {
    rowan_args(r, 2), ic_self(0x6c) = r.range(0, 7) ? 0 : r.next() | 1, ic_self(0x70) = r.range(0, 7) ? 0 : r.next() | 1, rpv_global(0x13e6f68) = r.next() & 0xffff, rpv_global(0x13e6f6c) = r.next();
    for (U at : {0x44u, 0x50u, 0x80u, 0x88u}) ic_self(at) = (U)r.range(0, 3);
    ic_self(0x84) = ic_p(AU_A), ic_self(0x8c) = ic_p(AU_B), ic_self(0x94) = ic_p(AU_C), ic_self(0xa8) = ic_p(AU_D);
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
            {0x809020, sedge_text, given_two, wordy_texts({all_there, {0xbe4060, (void *)sedge_wrote}, {0xbcf710, (void *)larch_copied}}), {}, 3000},
            {0x7a13c0, sedge_goals, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; }, {all_there, known, {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, {0x7a06d0, (void *)sedge_from}, {0x71b370, (void *)sedge_square}, AU(7e50e0, AuAny, AuOutW<3>), AU(7e5100, AuAny, AuIn<3>), AU(7e6ea0, AuAny, AuW), {0x7e8ca0, (void *)sedge_way}, {0x79f970, (void *)sedge_goal}, AU(79e460, AuAny, AuW), AU(40f730, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(4debc0, AuAny, AuW, AuW), AU(7a0930, AuAny, AuW, AuW)}, {0x130625c, 0x1309e20}, 20000},
            {0x943360, sedge_pool, answers_two, {all_there, known, ground, ground_ready, AU(910100, AuFirst, AuW, AuW), AU(942320, AuAny, AuW, AuW), AU(93cd30, AuAny, AuW, AuW), AU(93cc50, AuAny, AuW, AuW)}, {0x1311650}, 5000},
            {0x9455c0, sedge_land, says, wordy_texts({all_there, known, ground, ground_ready, ref_gone, {0x4040f0, (void *)moss_style}, AU(942110, AuUpTo<3>, AuW), {0x942280, (void *)sedge_fall}, AU(93cbe0, AuAny, AuW), AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)sedge_box}}), {0x1311650}, 5000},
            {0x4d0cb0, sedge_lights, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, {known, handle, let_go, {0x4d01a0, (void *)sedge_more}, AUC(40a090, AuAt<AU_B>), AUC(40a010, AuAny), AU(724580, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 10000},
            {0x6b2880, sedge_keys, nothing, {AU(bd36c0, AuAny, AuW), {0xbd1940, (void *)aspen_no_keys}, AU(bd34e0, AuAny, AuW, AuW)}, {}, 5000},
            {0x77a620, sedge_group, nothing, {let_go, no_handle, AU(7c6280, AuYes, AuW, AuW, AuW, AuW), AU(7426a0, AuAny, AuW, AuW), AU(776da0, AuAny, AuW), AU(7a39a0, AuAny, AuW, AuW)}, {0x130654c, 0x13064bc, 0x10ef8cc}, 10000},
            {0xc733a0, sedge_drawn, given_four, {{0xc73150, (void *)&sedge_effect<U, U, U, U, U, U, U, U, U, U, U, U, U, U>}, AU(c6f8e0, AuAny, AuW, AuW, AuW)}, {}, 10000},
            {0xc1ef70, sedge_box_at, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {}, {}, 5000},
            {0x7ffdf0, sedge_things, answers_of, {alloc, AU(7fc020, AuAny, AuW), AU(7fd440, AuAny, AuW), {0x7fd9d0, (void *)&sedge_kind<0x7fd9d0>}, {0x7ff8a0, (void *)&sedge_kind<0x7ff8a0>}, {0x7fe640, (void *)&sedge_kind<0x7fe640>}, {0x7fe9a0, (void *)&sedge_kind<0x7fe9a0>}, {0x7fe7d0, (void *)&sedge_kind<0x7fe7d0>}, {0x7ff5d0, (void *)&sedge_kind<0x7ff5d0>}, {0x7ff4e0, (void *)&sedge_kind<0x7ff4e0>}, {0x7fec50, (void *)&sedge_kind<0x7fec50>}, {0x7ffd20, (void *)&sedge_kind<0x7ffd20>}, {0x7ff060, (void *)&sedge_kind<0x7ff060>}, {0x7fd800, (void *)&sedge_kind<0x7fd800>}, {0x7fd5b0, (void *)&sedge_kind<0x7fd5b0>}, {0x7ff7b0, (void *)&sedge_kind<0x7ff7b0>}, {0x7ff6c0, (void *)&sedge_kind<0x7ff6c0>}, {0x7fbe30, (void *)sedge_joined}, {0x809210, (void *)sedge_past}, {0x7fb870, (void *)&sedge_sized<0x7fb870, AU_C>}, {0x7fb7c0, (void *)&sedge_sized<0x7fb7c0, AU_D>}, AU(7fc100, AuAny, AuW, AuW, AuW), AU(807d00, AuAny, AuOutW<3>), AU(807d20, AuAny, AuIn<3>), AU(7fbb50, AuAny, AuW, AuW, AuIn<3>, AuW)}, {}, 10000},
            {0x7096e0, sedge_edges, given_four, {known, AUC(40a090, AuAt<AU_A>), AUC(40a010, AuAny), AUC(bce000, AuAny, AuW), AU(71b4a0, AuUpTo<2>, AuW, AuW, AuW), AU(709670, AuAny, AuW, AuW, AuW, AuW), AU(709590, AuAny, AuW, AuW, AuW, AuW), AU(be82b0, AuMaybe<AU_C>, AuW, AuIn<4>), AU(be8230, AuAny, AuW, AuIn<4>, AuW), AU(42e8b0, AuAny, AuW)}, {}, 5000},
            {0x9ab5d0, sedge_window, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(6835a0, AuAny, AuW), AU(cd2b50, AuAny, AuW), AU(6b0ea0, AuAny, AuW)}, {0x1341408}, 5000},
            {0xa1e230, sedge_names, given, wordy_texts({{0xbd0810, (void *)nc_part_of}, {0xbce970, (void *)nc_compared}, AU(a1e060, AuAny, AuW, AuW), AU(a1cf10, AuAny, AuW, AuW, AuW)}), {}, 5000},
            {0xc4e710, sedge_vertices, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); }, wordy_texts({all_there, {0xbcdfd0, (void *)re_alloc}, {0xddcf99, (void *)sedge_array}, {0xddcf39, (void *)moor_each_gone}, {0xc4e120, (void *)sedge_layout}}), {0x13e6ba8, 0x13e6ba4}, 5000},
            {0xa929f0, sedge_day, given, {AU(abff60, AuAny, AuW, AuW, AuW, AuW, AuW), AU(ac0a50, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AUC(436100, AuAny), AU(8dd710, AuAny, AuW), AU(a9f290, AuMaybe<AU_A>, AuW, AuW), AU(843920, AuAny, AuOutW<6>, AuW, AuW, AuW, AuW, AuW, AuW), AU(8dee80, AuAny, AuW, AuIn<6>, AuW, AuW), AU(ac2830, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<3>), AU(abd790, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x13cdf88, 0x13cdf8c, 0x13cdf90, 0x12f56d8, 0x13cdfe4, 0x10f24fc, 0x10f2500}, 20000},
            {0x676e40, sedge_rides, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0x6719e0, (void *)sedge_fewer}, {0x672080, (void *)sedge_told}, AU(6835a0, AuAny, AuW), AU(4676d0, AuAny, AuW)}, {0x12f8194}, 5000},
            {0x745e40, sedge_look, given_two, wordy_texts({all_there, {0x745c80, (void *)sedge_boxes}, AU(6abd60, AuAny, AuW, AuW, AuW), AU(6abd90, AuFirst, AuW, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW)}), {}, 5000},
            {0x9d7200, sedge_rides_named, nothing, wordy_texts({all_there, {0x98da70, (void *)sedge_name_of}, {0xbcfe60, (void *)sedge_number}, {0xbce970, (void *)sedge_compared}}), {0x10f0ce8}, 5000},
            {0x9124d0, sedge_split, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]); }, {{0xbcdfd0, (void *)re_alloc}, {0xbec340, (void *)sedge_corners_for}, {0xbffb60, (void *)&sedge_buffer<0>}, AUF(be8fe0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 1500},
            {0xbe6d40, sedge_layers, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]); }, {all_there, {0xbcdfd0, (void *)re_alloc}, {0x416110, (void *)&sedge_empties<U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U>}, AU(413e40, AuAny, AuW, AuH), {0xbfacb0, (void *)sedge_texture}, {0xbe63b0, (void *)sedge_layer}}, {}, 5000},
            {0x461650, sedge_words, answers, wordy_texts({all_there, {0xbfacb0, (void *)sedge_texture}, AU(41f910, AuAny, AuOutW<12>), {0x45fe30, (void *)sedge_said}, {0xcf478b, (void *)sedge_from_file}, AU(445fb0, AuAny, AuOutW<11>), AU(421120, AuAny, AuIn<11>), AU(46aa80, AuAny, AuOutW<1>), {0x445eb0, (void *)&sedge_film<0x445eb0>}, {0x46aa90, (void *)&sedge_film<0x46aa90>}}), {0x1106e38}, 10000},
            {0xbe5fd0, sedge_named_file, answers_two, wordy_texts({all_there, no_bytes, {0xbcde60, (void *)dawn_key}, {0xbcdf40, (void *)dawn_locks}, {0xbe53c0, (void *)broom_new_name}, {0xbe4cd0, (void *)broom_known_as}, {0xc56fb0, (void *)broom_file}, AU(c569b0, AuAny, AuW), {0xbcf690, (void *)broom_end_of}, {0xc1a890, (void *)broom_thread}, {0xbf9c80, (void *)broom_waits}}), {0x13d0e90, 0x10f2cd8, 0x13d0e94, 0x13d0e98}, 5000},
            {0xcb73d0, sedge_mesh, given_two, {{0xbcdfd0, (void *)re_alloc}, {0xddcf99, (void *)flax_array}, {0xbe5020, (void *)sedge_reads}, AU(be40b0, AuAny, AuW), AU(be4090, AuAny, AuW, AuW), AU(cb6270, AuAny, AuW, AuW, AuW, AuW, AuW), AU(cb6ac0, AuAny, AuW, AuW), AU(cb69e0, AuAny, AuW, AuW), AU(c31000, AuAny, AuOutW<5>), AU(c30260, AuAny, AuOutW<8>, AuW, AuIn<5>, AuW), AU(c30b60, AuAny, AuIn<5>), AU(c30b70, AuAny, AuIn<5>), AU(cb7140, AuAny, AuW, AuIn<8>, AuW), AU(cb7230, AuAny, AuW, AuIn<5>), AU(c30c80, AuAny, AuIn<8>), AU(c31280, AuAny, AuIn<5>)}, {0x13e6f68, 0x13e6f6c}, 10000},
        });
    }
#endif
