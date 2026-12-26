// Twenty-two more functions: things ended with all they hold, windows and messages begun, grids gone through (forever/src/rewrite/repeats_zzzzs.cpp).
#if EQUIV_PART == 1
template <U AT> static U __thiscall hazel_window(U *self, U a, U b) { return h6_note<AT>((U)(uintptr_t)self, a, b), self[0] = ic_p(swift_table(2)), (U)(uintptr_t)self; }
static U hazel_or_none(Rng &r, U at) { return r.range(0, 3) ? ic_p(at) : 0; }
static void hazel_many(U at, U many) { *arena<U>(at - 4) = many; }
// a flat thing
static void hazel_flat(Rng &r) {
    brief_fresh(r), nt_handles(), heath_linked(r, IC_SELF + 0x1f0, 0x130b5c8, brief_thing(0), 0), heath_linked(r, IC_SELF + 0x1b0, 0x130b5c8, brief_thing(1), 1), ic_self(0x218) = (U)r.range(-1, 2), ic_self(0x1d8) = (U)r.range(-1, 3), ic_self(0x1d4) = r.range(0, 3) || (int)ic_self(0x1d8) > 0 ? ic_p(AU_A + 4) : 0, hazel_many(AU_A + 4, r.next()), ic_self(0x214) = (U)r.range(-2, 2);
    for (U at : {0x1e8u, 0x22cu, 0x224u}) ic_self(at) = r.range(0, 1) ? r.next() | 1 : 0;
}
// a thought
static void hazel_thinks(Rng &r, U at, U k) {
    for (U where : {0x44u, 0x84u}) heath_linked(r, at + where, 0x130b5c8, brief_thing(k), k), k++;
    *arena<U>(at + 0x64) = wordy_any(), *arena<U>(at + 0xa8) = (U)r.range(-1, 12), swift_ref(r, at + 0x68, 0x14, ic_p(AU_A), 0, 5);
}
static void hazel_thought(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1342768) = 0, hazel_thinks(r, IC_SELF, 0), hazel_thinks(r, AU_A, 2), arena<U>(0x60)[0] = ic_p(AU_C), arena<U>(0x60)[1] = r.next(), *arena<U>(AU_C + 0x24) = r.range(0, 1) ? ic_p(AU_D) : 0, *arena<U>(AU_D + 0x24) = 0;
}
// messages
static void hazel_message(Rng &r, U global) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), nt_handles(), broom_kind(0x10e00, (U)r.range(0, 4), 0, 1), a[0] = r.range(0, 1) ? ic_p(AU_A) : 0, rpv_global(global) = ic_p(AU_C), rpv_global(0x130ac18) = 0;
    for (U at : {AU_A, AU_C}) rpq_table(at, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), apt_byte(r, at + 4, 1);
    for (U k = 1; k < 14; k++) a[k] = r.next();
    for (U k : {4u, 5u}) a[k + 1] = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
    a[13] = wordy_any(), *arena<U>(AU_T) = *arena<U>(AU_T + 4) = ic_p(AU_T);
}
static WhinRef hazel_given(U handle) { return {{0xf26ae0, handle, ic_p(AU_T), ic_p(AU_T), 0}}; }
static U __thiscall hazel_said(U self, U maker, U a, U b, const char *none, WhinRef who, U panel, U **words) { return h6_note<0x61cbe0>(self, maker, a, b, panel), ra_letters(0x61cbe0, none), nt_plain_gone(who.words), nb_note(0x61cbe0, (const U *)words), self; }
// a piece tried
static U __fastcall hazel_found(U *self) { return dev_note(0x5d0c50, h6_at(self)), self[6] = ic_p(AU_D + 0x40), (U)(uintptr_t)self; }
static void __thiscall hazel_meets(U *to, U shape, U found, U a, U b) { h6_note<0x5db4e0>(shape, found, a, b); for (U k = 0; k < 10; k++) to[k] = dev_next(); if (dev_next() % 4) to[7] = 1; }
static U __thiscall hazel_goes(U self, U way) { return h6_note<0x5cfb10>(self, way), way ? dev_next() % 4 : 0; }
static void hazel_tried(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = hazel_or_none(r, AU_B), rpv_global(0x12f5608) = 0, ic_self(4) = ic_p(AU_A), *arena<U>(AU_A + 4) = (U)r.range(0, 8) * 4, ic_self(8) = ic_p(AU_C), ic_self(0xc) = ic_p(AU_D), ic_self(0x10) = ic_p(AU_T), rpq_table(AU_D, swift_table(0), {AUV(0, 7002648, AuAny, AuW, AuW)}), swift_ref(r, AU_T + 0x158, 0x14, r.range(0, 4) ? brief_thing(0) : 0, 0, 0), swift_ref(r, AU_T + 0x174, 0x14, r.range(0, 4) ? brief_thing(1) : 0, 0, 1);
}
static void hazel_row(Rng &r) { rowan_args(r, 4), arena<U>(0x60)[2] = ic_p(AU_A), rpv_global(0xfb75d4) = (U)(uintptr_t)&rowan_unheard; }
// a camera's way
static U *__thiscall hazel_key(U *to, U which, U a, U b, U c) { return dev_note(0xbd1940, which), dev_note(0xbd1940, a), dev_note(0xbd1940, b), dev_note(0xbd1940, c), to[0] = dev_next(), to; }
static void hazel_sky(Rng &r, U at) { rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(at) : 0, *arena<U>(at + 0x48) = r.range(0, 1) ? r.next() | 1 : 0; }
static void hazel_camera(Rng &r) { brief_fresh(r), *arena<U>(0x60) = hazel_or_none(r, AU_A), rpv_global(0x12f4684) = ic_p(AU_B), apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_B + 4, 1), hazel_sky(r, AU_C), rpv_global(0x10ec9e8) = r.next(), rpv_global(0x12f4658) = r.next(); }
// levels of detail
static void hazel_levels(Rng &r) {
    static const U KINDS[] = {0, 2, 3, 0, 0, 3, 1, 5};
    brief_fresh(r), rpv_global(0x10ffa14) = r.next(), rpv_global(0x13d3184) = 0, ic_self(0xc) = ic_p(AU_A), *arena<U>(AU_A + 0x14) = (U)r.range(-1, 4), *arena<U>(AU_A + 0x18) = ic_p(AU_B);
    for (U k = 0; k < 4; k++) { const U at = AU_C + k * 0x20; *arena<U>(AU_B + k * 4) = ic_p(at), *arena<U>(at) = KINDS[r.range(0, 7)], *arena<U>(at + 4) = re_text(re_one_of(RE_WORDS), true)[3], *arena<U>(at + 0xc) = r.range(0, 1) ? r.next() | 1 : 0, *arena<U>(at + 0x10) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0x18 + k * 4) = r.range(0, 4) && *arena<U>(at) != 2 ? ~0u : r.next() >> 1; }
}
// carriages
static U __thiscall hazel_kinds(U **to, U many) { return h6_note<0x417c20>((U)(uintptr_t)to, many), *to = arena<U>(AU_B + (h6_at(to) & 8) * 0x10), dev_next(); }
static void hazel_carriages(Rng &r) { rowan_args(r, 1), nt_handles(), ic_self(0xe8) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0xe4) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0xdc) = ic_p(AU_A), ic_self(0x158) = (U)r.range(-1, 3), ic_self(0x114) = (U)r.range(-1, 4); }
// a window's end
static U __thiscall hazel_out(U self, U how) { return h6_note<0x7002649>(self, how), ic_self(0x58) = ic_self(0x58) - 1, *arena<U>(AU_A) = ic_p(AU_C + dev_next() % 3 * 0x20), dev_next(); }
static std::vector<U> hazel_choices() { std::vector<U> all = {0x130b5c8, 0x1310f90}; for (U k = 0; k < 6; k++) all.push_back(0x10f07c0 + k * 4), all.push_back(0x10f087c + k * 4); return all; }
static void hazel_ended(Rng &r) {
    brief_fresh(r), rpv_global(0x130b5c8) = r.range(0, 4) ? 0 : 2, rpv_global(0x1310f90) = r.range(0, 3) ? 1 : 2, swift_ref(r, IC_SELF + 0xf8, 0x14, r.range(0, 3) ? brief_thing(0) : 0, 0, 0), swift_ref(r, IC_SELF + 0xe0, 0x14, r.range(0, 3) ? brief_thing(1) : 0, 1, 1), ic_self(0x118) = (U)r.range(-1, 5), ic_self(0x124) = hazel_or_none(r, AU_B), ic_self(0x54) = ic_p(AU_A), ic_self(0x58) = (U)r.range(-1, 3), *arena<U>(AU_A) = ic_p(AU_C), ic_self(0xc4) = r.range(0, 1) ? r.next() | 1 : 0;
    for (U at : {(U)BRIEF_THINGS, (U)AU_B}) rpq_table(at, swift_table(0), {AUV(0, 7002650, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) rpq_table(AU_C + k * 0x20, swift_table(1), {{0, (void *)hazel_out}});
    for (U k = 0; k < 6; k++) rpv_global(0x10f07c0 + k * 4) = r.next(), rpv_global(0x10f087c + k * 4) = r.next();
}
static U __fastcall hazel_taken(U one) { return dev_note(0x90dc10, one), ic_self(0x68)--, ic_self(0x7c)++, dev_next(); }
static void hazel_land(Rng &r) {
    brief_fresh(r), rpv_global(0x133a270) = r.next(), ic_self(0x74) = r.next(), ic_self(0x68) = ic_self(0x74) + (U)r.range(0, 3), ic_self(0x64) = ic_p(AU_A), ic_self(0x7c) = (U)r.range(0, 3), ic_self(0x5c) = hazel_or_none(r, AU_B + 4), hazel_many(AU_B + 4, (U)r.range(0, 3)), ic_self(0x160) = ic_p(AU_C), ic_self(0x164) = (U)r.range(-1, 3), ic_self(0xa0) = r.next();
    for (U at : {0x158u, 0x154u, 0x150u, 0xa8u, 0xacu, 0xb0u, 0x16cu, 0xfcu, 0xd0u}) ic_self(at) = r.range(0, 2) ? r.next() | 1 : 0;
    if ((int)ic_self(0x164) <= 0 && r.range(0, 1)) ic_self(0x160) = 0;
    for (U k = 0; k < 8; k++) *arena<U>(AU_A + k * 4) = r.next() | 1;
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + k * 0xc + 8) = r.range(0, 2) ? r.next() | 1 : 0;
    U k = 0;
    for (U at : {0xe0u, 0xe4u}) ic_self(at) = hazel_or_none(r, AU_T + k * 0x10), rpq_table(AU_T + k++ * 0x10, swift_table(0), {AUV(0x4c, 7002651, AuAny, AuW)});
    k = 0;
    for (U at : {0xf4u, 0x110u, 0xc8u}) ic_self(at) = hazel_or_none(r, AU_D + 4 + k * 0x20), hazel_many(AU_D + 4 + k * 0x20, (U)r.range(0, 2)), rpq_table(AU_D + 4 + k++ * 0x20, swift_table(1), {AUV(4, 7002652, AuAny, AuW, AuW)});
}
// a file in a packed one
static U *__thiscall hazel_part(U **path, U *to, U from, U end) {
    re_note_bytes(0xbd0e90, *path), dev_note(0xbd0e90, from), dev_note(0xbd0e90, end);
    U *const text = (U *)(uintptr_t)wordy_text(dev_next() % 3 ? ".zap" : re_one_of(RE_WORDS), true);
    if (dev_next() % 2) text[2] = text[1];
    return *to = (U)(uintptr_t)text, to;
}
static U *__thiscall hazel_after(U **one, U *to, U **other) { return re_note_bytes(0x7fbff0, *one), re_note_bytes(0x7fbff1, *other), *to = wordy_text(re_one_of(RE_WORDS), true), to; }
static void __thiscall hazel_how(U *how, U **path, U folder, U one) { re_note_bytes(0xc51580, *path), dev_note(0xc51580, folder), dev_note(0xc51580, one); for (U k = 0; k < 15; k++) how[k] = dev_next(); }
static U __thiscall hazel_folder(U all, U **path, const U *how) { return dev_note(0xc17070, all), re_note_bytes(0xc17070, *path), dev_note(0xc17070, how[0]), dev_note(0xc17070, how[14]), ic_p(AU_A); }
static U __fastcall hazel_file(U its, U **whole, U found) { return dev_note(0xca2c50, its), re_note_bytes(0xca2c50, *whole), dev_note(0xca2c50, h6_v(found)), dev_next() % 4 ? ic_p(AU_B) : 0; }
static U __thiscall hazel_reads(U self) { return dev_note(0x7002653, h6_v(self)), apt_set(AU_B + 0x10, (uint8_t)(dev_next() % 2)), dev_next(); }
static void hazel_packed(Rng &r) { rowan_args(r, 2), *arena<U>(0x80) = wordy_text(r.range(0, 5) ? "a\\packed.zap" : "file", true), rpv_global(0x13e33ac) = r.next(), apt_byte(r, AU_B + 0x10, 1), rpq_table(AU_B, swift_table(0), {{8, (void *)hazel_reads}, AUV(4, 7002654, AuAny, AuW)}); }
// a pool
static void hazel_pool(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13ce3bc) = 0, ic_self(0x4c) = (U)r.range(-3, 5), ic_self(0x50) = (U)r.range(-3, 5), ic_self(0x54) = ic_self(0x4c) + (U)r.range(-1, 2), ic_self(0x58) = ic_self(0x50) + (U)r.range(-1, 2), ic_self(0x5c) = ic_p(AU_A), *arena<U>(0x1080c) = 0, *arena<U>(0x1082c) = 1;
    const int filled = r.range(0, 5);
    for (U k = 0; k < 9; k++) { const U tile = AU_A + k * 0x58; swift_ref(r, tile, 0x14, r.range(0, 8) < filled ? brief_thing(k % 4) : 0, 0, k), swift_ref(r, tile + 0x1c, 0x14, r.range(0, 1) ? brief_thing(4 + k % 4) : 0, 0, 9 + k), *arena<U>(tile + 0x3c) = ic_p(r.range(0, 8) < filled ? 0x10820 : 0x10800); }
}
// details
static void __thiscall hazel_called(U self, U *name, U *more) { dev_note(0x9c1230, h6_v(self)), nb_note(0x9c1230, name), nb_note(0x9c1231, more), --name[0], --more[0]; }
static void hazel_details(Rng &r) {
    brief_fresh(r), nt_handles(), heath_linked(r, IC_SELF + 0xfc, 0x1341524, brief_thing(0), 0), rpv_global(0x13ce508) = 1, rpv_global(0x13ce628) = 2, broom_kind(0x10e00, (U)r.range(0, 1), (U)r.range(0, 1), (U)r.range(0, 1)), *arena<U>(0x60) = r.range(0, 9) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), rpq_table(AU_D, swift_table(2), {AUV(0, 7002655, AuAny, AuW, AuW)}), ic_self(0xe8) = hazel_or_none(r, AU_D);
}
// a coaster moving
static void hazel_moves(Rng &r) {
    static const float TIMES[] = {0, 0.001f, 0.01f, 0.05f, 0.1f, 1, 5, -1};
    brief_fresh(r), rpv_global(0x12f515c) = 0, *arena<float>(0x60) = TIMES[r.range(0, 7)], ic_self(0x384) = r.range(0, 1) ? 0x10 : (U)r.range(0, 0x12), rpq_table(IC_SELF, swift_table(0), {AUV(0x24, 7002656, AuAny, AuW, AuW)}), ic_self(0x310) = ic_p(AU_A), ic_self(0x314) = (U)r.range(-1, 3), ic_self(0x404) = r.range(0, 3) ? r.next() | 1 : 0, apt_byte(r, IC_SELF + 0x250, 3), apt_byte(r, IC_SELF + 0x280, 3), ic_self(0x198) = r.next(), ic_self(0x880) = r.next();
    for (U k = 0; k < 3; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, brief_thing(k), 0, k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(1), {AUV(0x34, 7002657, AuAny, AuW, AuW)});
}
// a pattern
static U __thiscall hazel_squares(U **to, U many) { return h6_note<0x671ab0>((U)(uintptr_t)to, many), *to = arena<U>(AU_C), dev_next(); }
static void __thiscall hazel_onward(U self, U *heading, uint8_t *y, uint8_t *x, uint8_t *down, uint8_t *across) {
    h6_note<0x7e9dd0>(self, *heading, *y, *x, *down, *across), *heading = dev_next();
    if (dev_next() % 5 == 0) return;
    if (++*y < *down) return;
    if (*x + 1 < *across) *y = 0, ++*x;
    else --*y;
}
static void hazel_pattern(Rng &r) {
    brief_fresh(r), ic_self(0x4f0) = (U)r.range(-1, 5), ic_self(0x4e0) = hazel_or_none(r, AU_A), *arena<U>(AU_A + 8) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0x4ec) = ic_p(AU_B), apt_byte(r, IC_SELF + 0x4e8, 1), apt_set(IC_SELF + 0x4e4, (uint8_t)r.range(1, 5)), apt_set(IC_SELF + 0x4e5, (uint8_t)r.range(1, 5));
    if (r.range(0, 1)) apt_set(IC_SELF + 0x4e8, 1);
    for (U k = 0; k < 32; k++) *arena<U>(AU_B + k * 4) = (U)r.range(0, 5);
}
// a helicopter
static U __thiscall hazel_sound(U *self, U a, U b, U c, U d) {
    h6_note<0x47cee0>((U)(uintptr_t)self, a, b, c, d);
    for (U k = 0; k < 0x19; k++) self[k] = dev_next();
    return self[3] = ic_p(AU_C), self[6] = dev_next() % 2, self[4] = dev_next() & (dev_next() % 2 ? 0xffff00ffu : ~0u), self[17] = wordy_any(), (U)(uintptr_t)self;
}
static void hazel_helicopter(Rng &r) { rowan_args(r, 2), nt_handles(), arena<U>(0x60)[1] = (U)r.range(0, 1), ic_self(0x340) = r.range(0, 4) ? 0 : ic_p(AU_D), rpv_global(0x1302858) = r.next(), hazel_sky(r, AU_B), rpq_table(IC_SELF + 0xc, swift_table(0), {AUV(0x14, 7002658, AuAny, AuW)}), rpq_table(AU_B + 0x40, swift_table(1), {AUV(0, 7002659, AuAny, AuW, AuIn<6>)}); }
// walls
static U __thiscall hazel_there(U square, U *from) { return dev_note(0x72f060, square), *from = ic_p(AU_B + dev_next() % 2 * 0x10), dev_next() % 5; }
static void hazel_walls(Rng &r) {
    brief_fresh(r), apt_set(IC_SELF + 0x54, (uint8_t)r.range(0, 3)), apt_set(IC_SELF + 0x55, (uint8_t)r.range(0, 3)), ic_self(0x58) = ic_p(AU_A), ic_self(0x70) = (U)r.range(-1, 3), ic_self(0x68) = r.range(0, 3) || (int)ic_self(0x70) > 0 ? ic_p(AU_D + 4) : 0, hazel_many(AU_D + 4, r.next()), rpv_global(0x130625c) = r.range(0, 1) ? ic_p(IC_SELF) : r.next(), rpv_global(0x130633c) = hazel_or_none(r, AU_T + 0x100), rpv_global(0x13062a8) = r.next(), rpq_table(AU_T + 0x100, swift_table(0), {AUV(4, 7002660, AuAny, AuW, AuW)});
    for (U k = 0; k < 9; k++) *arena<U>(AU_A + k * 4) = r.range(0, 2) ? r.next() | 1 : 0;
    for (U k = 0; k < 8; k++) *arena<U>(AU_B + k * 4) = hazel_or_none(r, AU_T + k * 0x10), rpq_table(AU_T + k * 0x10, swift_table(1), {AUV(0, 7002661, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) *arena<U>(AU_D + 4 + k * 0x20 + 0x14) = hazel_or_none(r, 0x10804 + k * 8), hazel_many(0x10804 + k * 8, r.next());
    U k = 0;
    for (U at : {0x74u, 0x7cu, 0x88u, 0x8cu}) ic_self(at) = hazel_or_none(r, AU_C + k * 0x10), *arena<U>(AU_C + k * 0x10 + 4) = (r.next() & 0xffff0000) | (U)r.range(1, 2), rpq_table(AU_C + k++ * 0x10, swift_table(2), {AUV(4, 7002662, AuAny, AuW)});
}
static void hazel_followed(Rng &r) { rowan_args(r, 2), nt_handles(), heath_linked(r, IC_SELF + 0x1b8, 0x130b5c8, brief_thing(0), 0); if (r.range(0, 1)) arena<U>(0x60)[0] = 0; }
// a ride's look
static void hazel_look(Rng &r) {
    brief_fresh(r), whin_object(r, 0x1313c60, AU_B), rpv_global(0x1313c64) = r.next(), rpv_global(0x10edc40) = (U)r.range(0, 1), rpv_global(0x1103b6c) = ic_p(0x14000), rpv_global(0x12f80fc) = r.next(), *arena<U>(0x14668) = r.next(), rpq_table(AU_A, swift_table(0), {AUV(0, 7002663, AuAny, AuW, AuW)}), rpq_table(AU_C, swift_table(0), {AUV(0, 7002663, AuAny, AuW, AuW)}), ic_self(0x68) = ic_p(AU_A);
    for (U at : {0x6cu, 0x78u, 0x70u, 0x74u, 0x7cu, 0x80u}) ic_self(at) = hazel_or_none(r, AU_C);
}
// a lesson
static void hazel_area(U at, const U *area) { nb_note(at, (const U *)(uintptr_t)area[0]), dev_note(at, area[1] & 0xffff), dev_note(at, area[2]), dev_note(at, area[3]), dev_note(at, area[4] == (U)(uintptr_t)area); }
static U __thiscall hazel_used(U self, const U *area) { return dev_note(0xa1e9b0, h6_v(self)), hazel_area(0xa1e9b0, area), dev_next(); }
static void __fastcall hazel_area_gone(U *area) { hazel_area(0xa1b2a0, area), --*(U *)(uintptr_t)area[0]; }
static U __stdcall hazel_tools(U tools, U one) { return dev_note(0xa1cf10, h6_v(tools)), dev_note(0xa1cf10, one), dev_next(); }
static void hazel_lesson(Rng &r) { brief_fresh(r), apt_byte(r, IC_SELF + 0xa4, 4), apt_byte(r, IC_SELF + 0xa5, 1), ic_self(0xa8) = hazel_or_none(r, AU_A), rpq_table(AU_A, swift_table(0), {AUV(0, 7002664, AuAny, AuW, AuW)}), rpv_global(0x12f83f0) = ic_p(AU_B); }
// files
static U __fastcall hazel_soonest(U self) { return dev_note(0xc35e50, h6_v(self)), dev_next() % 6 ? ic_p(AU_B + dev_next() % (ic_self(0xb4) + 1) * 0xc) : 0; }
static void hazel_files(Rng &r) {
    brief_fresh(r), rpv_global(0x13d0db8) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {AUV(0x10, 7002665, AuUpTo<4>, AuW)}), ic_self(0xa0) = ic_p(AU_B), ic_self(0xb4) = (U)r.range(0, 4), ic_self(0xa4) = r.range(0, 2) ? 0 : r.next() | 1, ic_self(0xa8) &= 0xbfffffff, apt_byte(r, IC_SELF + 8, 1), apt_byte(r, IC_SELF + 0xa, 1), broom_list(IC_SELF + 0x64, AU_C, (U)r.range(0, 3));
    for (U k = 0; k < 6; k++) *arena<U>(AU_B + k * 0xc) = k && r.range(0, 5) == 0 ? *arena<U>(AU_B) : r.next() | 1, *arena<U>(AU_B + k * 0xc + 4) &= 0xbfffffff;
    U before = IC_SELF + 0x7c;
    const U many = (U)r.range(0, 3);
    for (U k = 0; k <= many; k++) { const U node = AU_D + 8 + k * 0x20; *arena<U>(before) = ic_p(node), *arena<U>(node) = 0, *arena<U>(node + 4) = ic_p(before), *arena<U>(node + 8) = ic_p(node - 8), *arena<U>(node - 4) = (U)r.range(0, 4), before = node; }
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
            {0xbb0aa0, hazel_flat, nothing, {let_go, AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(4c1740, AuAny, AuW, AuW), AU(cdede0, AuAny, AuW, AuW), AU(bad070, AuAny, AuW), AU(4ad740, AuAny, AuW), AUC(47dbd0, AuAt<AU_B>), AU(734360, AuAny, AuW, AuW), AU(762490, AuAny, AuW), AU(4c48d0, AuAny, AuW)}, {0x130b5c8}, 3000},
            {0xa297d0, hazel_thought, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, wordy_texts({all_there, let_go, room, prints, AUC_KEPT(0x46d1b0), AU(a29230, AuFirst, AuW, AuW, AuW, AuW)}), {0x1342768, 0x130b5c8}, 5000},
            {0x61cbe0, [](Rng &r) { hazel_message(r, 0x12f57c8); }, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, WhinRef, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], hazel_given(a[5]), a[10], a[13]); }, wordy_texts({all_there, no_handle, {0x40f730, (void *)nt_plain_gone}, AU(61c7f0, AuAny, AuW, AuW, AuW, AuW, AuW), {0x8088c0, (void *)rpk_field}, {0x8087e0, (void *)rpk_put}}), {0x12f57c8, 0x130ac18}, 3000},
            {0x7e1990, [](Rng &r) { hazel_message(r, 0x1309dd8); }, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, WhinRef, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], hazel_given(a[6]), a[11], a[12]); }, wordy_texts({all_there, no_handle, {0x40f730, (void *)nt_plain_gone}, {0x61cbe0, (void *)hazel_said}, {0x8088c0, (void *)rpk_field}, {0x8087e0, (void *)rpk_put}}), {0x1309dd8, 0x130ac18}, 3000},
            {0x5db260, hazel_tried, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {all_there, ref_gone, AUC(bce000, AuAny, AuW), {0x5cfb10, (void *)hazel_goes}, {0x5d0c50, (void *)hazel_found}, AU(5d0d60, AuAny, AuW, AuW, AuW), AU(bc51e0, AuAny, AuOutW<16>), AU(847530, AuAny, AuW, AuW, AuInOut<16>), AU(5d6ee0, AuAny, AuW), AU(bc78a0, AuUpTo<2>, AuIn<16>, AuIn<16>, AuW), {0x5db4e0, (void *)hazel_meets}, AU(5d0c80, AuAny, AuW), AU(5d48d0, AuAny, AuW)}, {0x12f5608}, 10000},
            {0xc6eb40, hazel_row, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, wordy_texts({all_there, AU(c65f20, AuAny, AuW, AuW, AuW), column, {0xc69cf0, (void *)rowan_cell}, row, AU(c6be00, AuFirst, AuW, AuW, AuW)}), {0xfb75d4}, 1000},
            {0x4900f0, hazel_camera, answers_of, with(makers, {alloc, listens, AU(48e000, AuFirst, AuW, AuW), AU(48fd90, AuFirst, AuW, AuW, AuW), AU(bd2740, AuAny, AuW), AU(cd7bb0, AuFirst, AuW), AU(5f7c50, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), {0xbd1940, (void *)hazel_key}, AU(bd34e0, AuAny, AuW, AuIn<1>), AU(cd6850, AuAny, AuW, AuW), AUC(a63450, AuAt<AU_C>)}), {0x12f4684, 0x13429a8, 0x10ec9e8, 0x12f4658}, 3000},
            {0x869bf0, hazel_levels, nothing, wordy_texts({all_there, {0x468450, (void *)swift_said}, prints, AU(860790, AuAny, AuW, AuOutW<18>), AU(40d540, AuAny, AuW, AuIn<18>, AuW, AuW, AuW), AU(40d840, AuAny, AuW, AuIn<18>, AuW, AuW, AuW, AuW, AuW, AuW), AU(865960, AuAny, AuW, AuW, AuW), AUC(ce7cc0, AuAt<AU_D>), AU(ce8b00, AuAny, AuW, AuW, AuIn<18>, AuW, AuW, AuW, AuB, AuW, AuW, AuW)}), {0x10ffa14, 0x13d3184}, 5000},
            {0x5e4760, hazel_carriages, given, {all_there, handle, no_handle, let_go, AUC(bce010, AuAny, AuW), AU(5e1500, AuAny, AuW, AuW), {0x510800, (void *)&auc_assigned<0x510800>}, {0x417c20, (void *)hazel_kinds}}, {}, 3000},
            {0x840bc0, hazel_ended, nothing, {gone, unlistened, AUC(bce010, AuAny, AuW), AU(880f60, AuAny, AuW), AU(8406b0, AuAny, AuW), AU(440ed0, AuAny, AuW), AU(8fb110, AuAny, AuW), AU(4882d0, AuAny, AuW)}, hazel_choices(), 5000},
            {0x942700, hazel_land, nothing, {unlistened, ref_gone, {0xddcf39, (void *)moor_each_gone}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(90b3b0, AuAny, AuW), AU(905c80, AuAny, AuW), AU(8fcfe0, AuAny, AuW), AU(958a90, AuAny, AuW), AU(911bf0, AuAny, AuW), {0x90dc10, (void *)hazel_taken}, AU(95a410, AuAny, AuW), AU(9127f0, AuAny, AuW), AU(478360, AuAny, AuW), AU(8fb110, AuAny, AuW), AU(800940, AuAny, AuW)}, {0x133a270}, 5000},
            {0xc181c0, hazel_packed, [](void *fn) { return ((U(__fastcall *)(void *, U))fn)(arena<void>(0x80), arena<U>(0x60)[1]); }, wordy_texts({all_there, {0xbd0e90, (void *)hazel_part}, {0x7fbff0, (void *)hazel_after}, {0xc51580, (void *)hazel_how}, {0xc51600, (void *)&re_struct_gone<0xc51600>}, {0xc17070, (void *)hazel_folder}, AU(c55050, AuAny, AuW), AU(c501d0, AuAny, AuW, AuW), {0xbd02b0, (void *)whin_bytes_room}, {0xde22df, (void *)broom_compared}, {0xca2c50, (void *)hazel_file}}), {0x13e33ac}, 5000},
            {0xac2570, hazel_pool, nothing, {AU(abeac0, AuAny, AuW), AU(ac1a00, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x13ce3bc}, 10000},
            {0x9ae1a0, hazel_details, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, wordy_texts({all_there, handle, let_go, {0x9c1af0, (void *)&hazel_window<0x9c1af0>}, {0xad7460, (void *)&hazel_window<0xad7460>}, {0xaf04a0, (void *)&hazel_window<0xaf04a0>}, AU(9c1e10, AuAny, AuW, AuW), AU(ad7780, AuAny, AuW, AuW), AU(af07c0, AuAny, AuW, AuW), {0x9c6330, (void *)&rowan_named<0x9c6330>}, {0x9c62d0, (void *)&rowan_named<0x9c62d0>}, {0x9c1230, (void *)hazel_called}, AU(9ac3b0, AuAny, AuW)}), {0x1341524, 0x13ce508, 0x13ce628}, 5000},
            {0x526a70, hazel_moves, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {AU(523790, AuAny, AuW, AuW), AU(523910, AuAny, AuW, AuW), AU(51a6b0, AuAny, AuW, AuW), AU(511010, AuAny, AuW, AuW), AU(51b430, AuAny, AuW, AuW), AU(50d310, AuAny, AuW, AuW), AU(513910, AuAny, AuW, AuW), AU(51b350, AuAny, AuW), AU(5114b0, AuAny, AuW, AuW), AU(515bc0, AuAny, AuW, AuW), AU(510f90, AuAny, AuW, AuW), AU(50c3d0, AuAny, AuW, AuW, AuW, AuW), AU(50c290, AuAny, AuW, AuW), AU(b83510, AuAny, AuW)}, {0x12f515c}, 5000},
            {0x7ea4e0, hazel_pattern, nothing, {all_there, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(7ae300, AuFirst, AuW, AuW, AuW), {0x671ab0, (void *)hazel_squares}, {0x7e9dd0, (void *)hazel_onward}}, {}, 5000},
            {0xb048a0, hazel_helicopter, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, wordy_texts({all_there, AUC_KEPT(0x44e540), AUC(a63450, AuAt<AU_B>), AU(cdb780, AuAny, AuOutW<6>), AU(cdb7b0, AuAny, AuInOut<6>, AuW, AuW), {0x47cee0, (void *)hazel_sound}, AU(ce4770, AuAny, AuW, AuW)}), {0x13429a8, 0x1302858}, 3000},
            {0x7235b0, hazel_walls, nothing, with(libraries, {unlistened, {0xddcf39, (void *)moor_each_gone}, AUC(bce010, AuAny, AuW), {0x72f060, (void *)hazel_there}, AU(72f2b0, AuAny, AuW, AuB, AuB), AU(7305e0, AuAny, AuW), AU(8fb110, AuAny, AuW), AU(800940, AuAny, AuW)}), {0x130625c, 0x130633c, 0x13062a8}, 5000},
            {0x99a080, hazel_followed, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, {handle, no_handle, let_go, {0x40f730, (void *)nt_plain_gone}}, {0x130b5c8}, 1000},
            {0x661e60, hazel_look, nothing, {all_there, known, gone, {0x8dd190, (void *)&rpv_new<0x8dd190, 0x1313c60, 0x88, U, U, U>}, AU(8dd060, AuUpTo<3>, AuW, AuW), AUF(4797b0, AuAny, AuW, AuB), AU(8dd710, AuAny, AuW), AU(8dd380, AuAny, AuW, AuW), AU(8dd6d0, AuAny, AuW), AU(440ed0, AuAny, AuW), AU(63d010, AuAny, AuW)}, {0x1313c60, 0x1313c64, 0x10edc40, 0x1103b6c, 0x12f80fc}, 5000},
            {0xa1f350, hazel_lesson, nothing, wordy_texts({all_there, AU(a1ee70, AuAny, AuW, AuW, AuW, AuW), {0xa1e9b0, (void *)hazel_used}, {0xa1b2a0, (void *)hazel_area_gone}, AU(a1cda0, AuAny, AuW), {0xa1cf10, (void *)hazel_tools}, AUC(440fd0, AuAt<AU_C>), AU(440bf0, AuAny, AuW, AuW, AuW)}), {0x12f83f0}, 2000},
            {0xc36880, hazel_files, nothing, {AUC(bce000, AuAny, AuW), AU(c30890, AuAny, AuW, AuW), {0xc35e50, (void *)hazel_soonest}, AU(cadc50, AuUpTo<5>, AuW, AuW), AU(caf090, AuAny, AuW, AuW), AU(cadb10, AuAny, AuW, AuW), AU(cad970, AuAny, AuW)}, {0x13d0db8}, 20000},
        });
    }
#endif
