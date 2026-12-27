// Thirty more functions that ask what a thing refers to: vehicles, enclosures, tracks, guests at a stall, files, keys, drawing (forever/src/rewrite/repeats_zzzzi.cpp).
#if EQUIV_PART == 1
template <U AT> static void __thiscall broom_put(U self, U window, U **text) { h6_note<AT>(self, window), nb_note(AT, *text); }
template <U AT> static U __fastcall broom_class(U object) { return dev_note(0x7002440, object), ic_p(AT); }
static void broom_kind(U at, U a, U b, U c) {   // a class whose parts are the object itself, those that it has
    *arena<U>(at + 0x14) = ic_p(at + 0x20), *arena<U>(at + 0x18) = 3, *arena<U>(at + 0x20) = a ? ic_p(at + 0x30) : 0, *arena<U>(at + 0x24) = b ? ic_p(at + 0x30) : 0, *arena<U>(at + 0x28) = c ? ic_p(at + 0x30) : 0, *arena<U>(at + 0x40) = 0;
}
static void broom_list(U from, U nodes, U many) {   // {next, before} from a place on, the last without a next
    for (U k = 0, before = from; k <= many; k++) { const U node = nodes + k * 0x10; *arena<U>(before) = ic_p(node), *arena<U>(node + 4) = ic_p(before), *arena<U>(node) = 0, before = node; }
}
static float __cdecl broom_chance() { static const float CHANCES[] = {0, 0.05f, 0.1f, 0.099f, 0.25f, 0.334f, 0.5f, 0.49999f, 0.75f, 1}; dev_note(0x475180, 1); return CHANCES[dev_next() % 10]; }
static U __cdecl broom_number(const char *t) { for (U k = 0; k < 8 && t[k]; k++) dev_note(0xdde5eb, (uint8_t)t[k]); return dev_next() % 3; }
static int __cdecl broom_compared(const char *one, const char *other) {   // (now and then the same whatever they are)
    ra_letters(0xde22df, one), ra_letters(0xde22e0, other); if (dev_next() % 5 == 0) return 0; while (*one && *one == *other) one++, other++; return (uint8_t)*one - (uint8_t)*other;
}
// files
template <U TAG> static void __thiscall broom_told(U self, U file, U **name, U how) { h6_note<TAG>(self, file, how), re_note_bytes(TAG, *name); }
static U __thiscall broom_file(U *room, U **path, U how, U a, U b, U c, U d) { return h6_note<0xc56fb0>((U)(uintptr_t)room, how, a, b, c, d), re_note_bytes(0xc56fb0, *path), room[2] = ic_p(AU_D + 0x100), (U)(uintptr_t)room; }
static U **__fastcall broom_new_name(U **to, U **path) { return re_note_bytes(0xbe53c0, *path), *to = re_text(re_one_of(RE_WORDS), true), to; }
static U __thiscall broom_known_as(U names, U **asked, U **path) { return h6_note<0xbe4cd0>(names), re_note_bytes(0xbe4cd0, *asked), re_note_bytes(0xbe4cd1, *path), dev_next(); }
static U __thiscall broom_end_of(U **text, U **end, U from) { return re_note_bytes(0xbcf690, *text), re_note_bytes(0xbcf691, *end), dev_note(0xbcf690, from), dev_next() % 3 ? dev_next() % 9 : (*text)[1] - (*end)[1]; }
static void __fastcall broom_thread(U *to) { dev_note(0xc1a890, 1), to[0] = dev_next(), to[1] = ~0u; }
static void broom_opens(Rng &r) {
    static const char *const NAMES[] = {"Style.ovl", "", "a/b.txt", "x"};
    brief_fresh(r), due_letters(AU_A, NAMES[r.range(0, 3)]), arena<U>(0x60)[0] = r.range(0, 4) ? ic_p(AU_A) : 0, arena<U>(0x60)[1] = (U)(r.range(0, 9) ? r.range(0, 4) : r.range(-1, 6));
    rpv_global(0x13d0e90) = r.range(0, 5) ? ic_p(AU_B) : 0, rpv_global(0x10f2cd8) = (r.next() & ~0xffu) | (U)(r.range(0, 5) != 0), rpv_global(0x13d0e94) = r.range(0, 1) ? r.next() : r.next() & ~0xff00u, rpv_global(0x13d0e98) = wordy_text(r.range(0, 1) ? ".txt" : "log", true), broom_list(AU_B, AU_B + 0x10, (U)r.range(0, 3));
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + 0x18 + k * 0x10) = ic_p(AU_C + k * 4), rpq_table(AU_C + k * 4, swift_table(0), {{4, (void *)&broom_told<0x7002441>}, {8, (void *)&broom_told<0x7002442>}});
}
// folders
static U __thiscall broom_where(U **text, U **what, U from) { return nb_note(0xbcee60, *text), nb_note(0xbcee61, *what), dev_note(0xbcee60, from), dev_next() % 3 ? ~0u : dev_next() % 3; }
static U broom_path(Rng &r) { static const char *const PATHS[] = {"/Coasters", "\\Rides", "", "Rides", "_SE_2", "x"}; return wordy_text(PATHS[r.range(0, 5)]); }
static U **__thiscall broom_part(U **text, U **to, U from, U many) { return nb_note(0xbd0810, *text), dev_note(0xbd0810, from), dev_note(0xbd0810, many), *to = re_text(dev_next() % 2 ? "/Own/_SE_" : dev_next() % 2 ? "\\" : ""), to; }
static void broom_folder(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce600) = 0, arena<U>(0x60)[0] = ic_p(AU_D), *arena<U>(AU_D) = broom_path(r), *arena<U>(AU_A + 0x54) = ic_p(AU_B), au_floats(r, IC_SELF + 0x10c, IC_SELF + 0x110, 99), *arena<float>(IC_SELF + 0xdc) = (float)r.range(1, 99) / 7, ic_self(0xf0) = r.range(0, 2) ? ic_p(AU_C) : 0, *arena<U>(AU_C + 4) = ic_p(AU_C + 0x20);
    for (U k = 0; k < 3; k++) swift_ref(r, AU_B + k * 0x1c, 0x14, r.range(0, 5) ? brief_thing(k) : 0, 0, k);
}
static void broom_scenery(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = broom_path(r), ic_self(0x110) = r.range(0, 3) ? wordy_any() : arena<U>(0x60)[0], ic_self(0xe4) = ic_p(AU_A), *arena<U>(AU_A + 0xf4) = r.range(0, 5) ? r.next() : 0, ic_self(0x108) = ic_p(AU_C); if (ic_self(0x110) == arena<U>(0x60)[0]) *(U *)(uintptr_t)ic_self(0x110) = 2; }
// tracks and trains
static void __thiscall broom_gone(U *ref) {   // (one in a handle's own list leaves it)
    keen_gone((U)(uintptr_t)ref);
    const U head = h6_at((void *)(uintptr_t)ref[3]);
    if (head == 0x1c100 || head == 0x1c110 || head == 0x1c120) ((U *)(uintptr_t)ref[3])[0] = ref[2], ((U *)(uintptr_t)ref[2])[1] = ref[3];
}
static void broom_piece(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f5638, 0, 0x150, 0), broom_list(IC_SELF + 0x304, AU_A, (U)r.range(0, 3)), broom_list(IC_SELF + 0x1e4, AU_A + 0x80, (U)r.range(0, 3)), apt_set(AU_C, (uint8_t)(r.range(0, 3) ? 0x15 : r.range(0, 255))), apt_set(AU_C + 1, (uint8_t)r.range(0, 5)), apt_byte(r, IC_SELF + 0x2c, 1), ic_self(0x258) = r.range(0, 3) ? ic_p(AU_D) : 0;
    rpv_global(0x133a25c) = r.range(0, 1) ? ic_p(AU_B) : 0, rpv_global(0x13ce668) = r.next(), rpv_global(0x13ce65c) = r.next(), ic_self(0x334) = (U)r.range(-2, 3), ic_self(0x320) = (U)r.range(-2, 2), ic_self(0x138) = wordy_any(), rpq_table(AU_B + 0x80, swift_table(0), {AUV(0, 7002443, AuAny, AuW, AuW)}), ic_self(0x398) = r.range(0, 1) ? ic_p(AU_B + 0x80) : 0;
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + 0x88 + k * 0x10) = r.range(0, 3) ? r.next() : 0;
    for (U at : {0x31cu, 0x2f4u, 0x2f8u, 0x2fcu, 0x244u, 0x238u, 0x2b4u}) ic_self(at) = r.range(0, 1) ? r.next() : 0;
}
template <U AT> static U __fastcall broom_a_piece(U self) { return dev_note(AT, self), brief_thing(4 + dev_next() % 3); }
template <U AT> static U __fastcall broom_a_circuit(U self) { return dev_note(AT, self), dev_next() % 4 ? ic_p(AU_T + dev_next() % 2 * 4) : 0; }
static void broom_trains(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f51b4) = 0, rpv_global(0x12f5544) = 1, rpv_global(0x1310f90) = 0, rpv_global(0x12f5608) = 0;
    U *const a = arena<U>(0x60);
    for (U k = 0; k < 7; k++) a[k] = r.next();
    ic_self(0x280) = r.range(0, 7) ? ic_p(AU_A) : 0, *arena<U>(AU_A) = ic_p(AU_B), *arena<U>(AU_A + 4) = (U)r.range(0, 3), *arena<U>(AU_A + 0x44) = ic_p(AU_D), *arena<U>(AU_B + 0x68) = ic_p(AU_C), *arena<U>(AU_B + 0x6c) = (U)r.range(-1, 3), ic_self(0x270) = ic_p(0x10800), ic_self(0x274) = ic_p(AU_B + 0x100);
    rpq_table(0x10800, swift_table(0), {{4, (void *)&broom_class<0x10d80>}, AUV(0xa4, 7002444, AuAny, AuW)}), rpq_table(AU_B + 0x100, swift_table(1), {AUV(0, 7002445, AuAny, AuW)}), broom_kind(0x10d80, (U)r.range(0, 3), (U)r.range(0, 9), 1), due_of(r, 0x10800, 0x12f54e0, 0, 0x374, 6);
    for (U k = 0; k < 3; k++) swift_ref(r, AU_C + k * 0x38, 0x14, r.range(0, 9) ? brief_thing(k) : 0, 0, k), *arena<U>(AU_C + k * 0x38 + 0x34) = (U)r.range(0, 5), *arena<U>(BRIEF_THINGS + k * 0x200 + 0xcc) = ic_p(0x10e00 + k * 0x60), *arena<U>(0x10e48 + k * 0x60) = r.range(0, 7) ? 0x1c : r.next(), swift_ref(r, AU_D + k * 0x14, 0x14, brief_thing(k), 0, k + 7), swift_ref(r, BRIEF_THINGS + (k + 4) * 0x200, 0x16c, r.range(0, 5) ? brief_thing(4 + (U)r.range(0, 2)) : 0, 0, k + 10);
}
// a model
static void broom_model(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x1310f90, 0, 0x1c, 0, true), auc_link(IC_SELF + 8, 0x100), rpq_table(IC_SELF + 8, swift_table(0), {AUV(0, 7002446, AuAny, AuW)}), rpv_global(0x10ffa14) = r.next();
    arena<U>(0x60)[0] = r.range(0, 6) ? ic_p(AU_A) : 0, arena<U>(0x60)[1] = (U)r.range(-1, 3), ic_self(0) = r.range(0, 1) ? arena<U>(0x60)[0] : r.next(), ic_self(4) = (U)r.range(-1, 3), ic_self(0x28) = ic_p(AU_B), ic_self(0x2c) = (U)r.range(0, 3), ic_self(0x24) = r.range(0, 1) ? r.next() : ~0u;
    for (U k = 0; k < 3; k++) *arena<U>(AU_B + k * 4) = r.range(0, 2) ? r.next() : 0, *arena<U>(AU_D + k * 4) = ic_p(AU_D + 0x40 + k * 0x20), *arena<U>(AU_D + 0x58 + k * 0x20) = ic_p(AU_D + 0x100 + k * 4), *arena<U>(AU_D + 0x100 + k * 4) = ic_p(AU_C + k * 0x80), *arena<U>(AU_C + k * 0x80) = (U)(r.range(0, 4) ? 3 : 1), *arena<U>(AU_C + k * 0x80 + 0x3c) = (U)r.range(0, 5), *arena<U>(AU_C + k * 0x80 + 0x44) = ic_p(AU_D + 0x120 + k * 4), *arena<U>(AU_D + 0x120 + k * 4) = ic_p(AU_D + 0x140 + k * 4), *arena<U>(AU_D + 0x140 + k * 4) = (U)r.range(0, 1) * r.next(), *arena<U>(AU_C + k * 0x80 + 4) = r.range(0, 3) ? ic_p(AU_D + 0x160 + k * 8) : 0, due_letters(AU_D + 0x160 + k * 8, k ? "Bone" : "");
    *arena<U>(AU_A + 0x50) = (U)r.range(1, 3), *arena<U>(AU_A + 0x54) = ic_p(AU_D), rpq_table(AU_A + 0x80, swift_table(1), {AUV(0, 7002447, AuAny, AuW, AuW)}), rpq_table(AU_A + 0xf0, swift_table(1), {}), ic_self(0x20) = r.range(0, 1) ? ic_p(AU_A + 0x80) : 0, ic_self(0x1c) = r.range(0, 1) ? ic_p(AU_A + 0xc0) : 0;
    if (r.range(0, 5) == 0) ic_self(0) = arena<U>(0x60)[0], ic_self(4) = arena<U>(0x60)[1];
    if (*arena<U>(0x64) > 3) *arena<U>(0x64) = 0;
}
// what stands on tiles
static void __thiscall broom_finder(U *self, U room, U at, const U *one, const U *other) { dev_note(0x488290, room), dev_note(0x488290, at - (U)(uintptr_t)self), h6_note<0x488291>(0, one[0], one[1], other[0], other[1]), self[0] = dev_next(); }
static U __thiscall broom_way(U ways, U x, U z, U *all) {
    h6_note<0x48c620>(ways, x, z);
    if (all[0] == 0xf9cd28) {
        for (U k : {10u, 11u, 0x10cu, 0x10du}) dev_note(0x48c620, all[k]);
        if (dev_next() % 3 == 0) all[10 + dev_next() % 2] |= 1u << dev_next() % 32;
    } else {
        for (U k : {0x10au, 0x10bu}) dev_note(0x48c620, all[k]);
        dev_note(0x48c620, all[0x10c] & 0xff), *(uint8_t *)&all[0x10c] = (uint8_t)(dev_next() % 3 == 0);
    }
    return dev_next();
}
static void broom_kinds(Rng &r) { for (U k = 0; k < 12; k++) rpv_global(0x10f29c8 + k * 4) = r.next() & 0x01010101; }
static void broom_tiles(Rng &r) {
    brief_fresh(r), broom_kinds(r), whin_object(r, 0x1311650, AU_A), whin_object(r, 0x130625c, AU_D), whin_object(r, 0x12f4634, AU_D + 0x80), *arena<U>(AU_A + 0x54) = ic_p(AU_B), apt_set(AU_B + 4, (uint8_t)3), *arena<U>(AU_B + 0x24) = ic_p(0x10900), ic_self(0x64) = 3, ic_self(0x6c) = ic_p(AU_C);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, 2), a[1] = (U)r.range(0, 2), a[2] = (U)r.range((int)a[0] - 1, 2), a[3] = (U)r.range((int)a[1] - 1, 2);
    for (U k = 0; k < 9; k++) if (r.range(0, 4)) *arena<uint8_t>(AU_C + k * 0x18 + 0x14) &= 0xf, *arena<uint8_t>(0x10912 + k * 0x18) |= 2;
}
static void broom_tile(Rng &r) { brief_fresh(r), broom_kinds(r), whin_object(r, 0x130625c, AU_D), whin_object(r, 0x12f4634, AU_D + 0x80); for (U k = 0; k < 4; k++) k < 2 ? (void)(arena<U>(0x60)[k] = r.next()) : (void)(arena<float>(0x60)[k] = r.real(-90, 90)); }
static U __thiscall broom_between(U *self, U a, U b, U c) { return h6_note<0x491d10>(0, a, b, c), self[0] = dev_next(), (U)(uintptr_t)self; }
static U __thiscall broom_way_up(U ways, U x, U z, U *all) { return h6_note<0x48c620>(ways, x, z, all[0]), ((float *)all)[0xd] = rpx_float(), ((float *)all)[0xe] = rpx_float(), dev_next(); }
static void broom_heights(Rng &r) { brief_fresh(r), whin_object(r, 0x133a270, AU_C), whin_object(r, 0x1311650, AU_A), whin_object(r, 0x12f4634, AU_D + 0x80), *arena<U>(AU_A + 0x54) = r.next(), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = ic_p(AU_D), arena<U>(0x60)[3] = ic_p(AU_D + 4); }
// films
static U **__thiscall broom_narrow(U **to, U **from) { return nb_note(0xbcfef0, *from), *to = re_text(re_one_of(RE_WORDS), true), to; }
static U __fastcall broom_time_of(U **name, U **to, U *a, U *b, U *c) { return re_note_bytes(0x46b250, *name), nb_note(0x46b250, *to), a[0] = dev_next() % 2, b[0] = dev_next() % 2, c[0] = dev_next() % 5 == 0, (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static U **__thiscall broom_more(U **text, U **more) { return nb_note(0xbd0160, *text), nb_note(0xbd0161, *more), text; }
static void __thiscall broom_films_more(U *list, U room) { h6_note<0x46b1c0>((U)(uintptr_t)list, room), list[1] = room; }
static void __thiscall broom_names_more(U *list, U room) { h6_note<0x460f20>((U)(uintptr_t)list, room); U *const all = (U *)re_alloc(room * 4 > 0x100 ? 0x100 : room * 4); for (U k = 0; k < room && k < 0x40; k++) all[k] = (U)(uintptr_t)re_text(""); list[0] = (U)(uintptr_t)all, list[1] = room; }
static void broom_films(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = ic_p(AU_D), *arena<U>(AU_D) = wordy_any(), arena<U>(0x60)[1] = ic_p(AU_B), *arena<U>(AU_B) = ic_p(0x10900), *arena<U>(AU_B + 4) = (U)r.range(0, 3), rpq_table(AU_A, swift_table(0), {AUV(4, 7002448, AuYes, AuW), AUV(8, 7002449, AuAny, AuW), AUV(0x10, 7002450, AuNo, AuW)}); }
// pools
static U __thiscall broom_maker(U *self, U a, U b, U c) { return h6_note<0x830740>((U)(uintptr_t)self, a, b, c), self[0] = ic_p(swift_table(1)), self[0x13c / 4] = dev_next() % 4, (U)(uintptr_t)self; }
static U *__thiscall broom_made_one(U self, U *ref, U which) { return h6_note<0x664810>(self, which), feels_joined(ref, nt_handle(which)), ref; }
static void broom_handles(Rng &r) { nt_handles(); for (U k = 0; k < 3; k++) rsr_ref(r, 0x1c300 + k * 0x20, k && r.range(0, 1) ? ic_p(AU_B + k * 0x40) : 0, 0, 0x1c000 + k * 0x40), *arena<U>(0x1c020 + k * 0x40) = ic_p(0x1c100 + k * 0x10); }
static void broom_pool(Rng &r) {
    brief_fresh(r), broom_handles(r), rpv_global(0x13ce3d8) = 0, rpv_global(0x13cdfc4) = 0, rpv_global(0x130b5c8) = 0, due_of(r, IC_SELF, 0x13ce3d8, 0, 0x174, 4), rpv_global(0x13cdfe4) = r.next(), arena<U>(0x60)[0] = r.next();
    broom_list(IC_SELF + 0x1dc, AU_C + 0x10, (U)r.range(0, 2)), broom_list(IC_SELF + 0x1f4, AU_D + 0x10, (U)r.range(0, 2)), rpq_table(AU_A + 0x100, swift_table(1), {AUV(0, 7002451, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + 0x18 + k * 0x10) = brief_thing(k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002452, AuAny, AuW, AuW)}), swift_ref(r, BRIEF_THINGS + k * 0x200, 0xa8, brief_thing(3), 0, k), *arena<U>(AU_D + 0x18 + k * 0x10) = ic_p(0x10900 + k * 0x80), rpq_table(0x10940 + k * 0x80, swift_table(2), {AUV(0x30, 7002453, AuAny, AuW, AuW)});
}
// music
template <U AT> static U __thiscall broom_how_many(U self, U kind) { return h6_note<AT>(self, kind), *arena<U>(AU_C + (kind & 3) * 4); }
static void broom_music(Rng &r) {
    brief_fresh(r), rpq_table(0x10800, swift_table(0), {AUV(0xe4, 7002454, AuAny, AuW)}), *arena<U>(0x10acc) = ic_p(AU_A), *arena<U>(0x10d80) = ic_p(AU_B), rpq_table(AU_B, swift_table(1), {{0, (void *)&gorse_says<0x7002455, U>}, {4, (void *)&broom_put<0x7002456>}});
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = (U)r.range(0, 3);
    for (U k = 0; k < 13; k++) *arena<U>(AU_A + k * 4) = wordy_any();
}
// guests
static U *__thiscall broom_wholly(U **to, U **name, U scope) { return nb_note(0x4b7940, *name), dev_note(0x4b7940, scope), *to = (U *)(uintptr_t)wordy_any(), (U *)to; }
template <U AT> static U __thiscall broom_corner(U *room, U none, U **name) { return h6_note<AT>((U)(uintptr_t)room, none), nb_note(AT, *name), room[1] = dev_next(), (U)(uintptr_t)room; }
static U __thiscall broom_seeks(U self, U group, U *ride, U *entrance) { return h6_note<0x76f0d0>(self, group), ride[0] = dev_next(), entrance[0] = dev_next(), (dev_next() & ~0xffu) | *arena<U>(0x100); }
static U __thiscall broom_none_found(U self, U what, WhinRef one, WhinRef other) { return h6_note<0x7002457>(self, what), nt_plain_gone(other.words), nt_plain_gone(one.words), dev_next(); }
static void broom_group(Rng &r) {
    const bool finds = r.range(0, 1);
    brief_fresh(r), nt_handles(), rpv_global(0x130654c) = 0, whin_object(r, 0x1306554, AU_A), *arena<U>(0x100) = finds, auc_link(IC_SELF + 0x84, 0x120), rpq_table(IC_SELF + 0x84, swift_table(0), {AUV(0, 7002458, AuAny, AuW)}), ic_self(0x50) = ic_p(0x1c000), ic_self(0x60) = ic_p(AU_B), ic_self(0x48) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) swift_ref(r, AU_B + k * 0x14, 0x14, finds || r.range(0, 4) ? brief_thing(k) : 0, 0, k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(1), {{0xe0, (void *)broom_none_found}}), apt_set(BRIEF_THINGS + k * 0x200 + 0x120, (uint8_t)(r.range(0, 1) ? 3 : r.range(0, 4)));
}
static void broom_person(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), a[0] = r.range(0, 9) ? 0xd05 + (U)r.range(0, 4) : 0xd05 + (U)r.range(-1, 6), a[1] = r.next(), ic_self(0x108) = a[0] == 0xd05 || r.range(0, 5) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(0), {AUV(0xc4, 7002459, AuYes, AuW)}), apt_byte(r, AU_A + 0x29e, 1), apt_byte(r, AU_A + 0x2a4, 1), *arena<U>(AU_B + 0x5bc) = r.range(0, 1) ? r.next() : 0, whin_object(r, 0x1306cd0, AU_D);
}
static U __thiscall broom_visit_ends(U *self, U how, U much) {
    h6_note<0x7cd220>((U)(uintptr_t)self, how, much);
    if (!how && !*(U *)(uintptr_t)(self[0x1c0 / 4] + 0xc)) return self[0x190 / 4] = 0, 0u;   // (nothing to visit)
    if (dev_next() % 3 == 0) self[0x190 / 4] = dev_next() % 2 ? 0 : 0xb;
    if (dev_next() % 3 == 0) self[0x194 / 4] = dev_next() % 5;
    return dev_next();
}
template <U AT> static U __thiscall broom_spot(U self, U which) { return h6_note<AT>(self, which), dev_next() % 5 ? brief_thing(1 + (dev_next() % 5 == 0)) : 0; }
static U __thiscall broom_spot_at(U self, const U *place, U how) { return h6_note<0x71b370>(self, place[0], place[1], place[2], how), dev_next() % 7 ? brief_thing(1) : 0; }
static U __thiscall broom_place_at(U self, const U *place, U how) { return h6_note<0x4bf1f0>(self, place[0], place[1], place[2], how & 0xff), dev_next() % 4 ? dev_next() % 4 : ~0u; }
static void broom_visit(Rng &r) {
    brief_fresh(r), rpv_global(0x12f4c64) = 0, rpv_global(0x12f53f0) = 1, rpv_global(0x12f5494) = 2, rpv_global(0x130a8a0) = 0, rsr_ref(r, IC_SELF + 0x1c0, r.range(0, 19) ? brief_thing(0) : 0, 0, BRIEF_REFS), broom_kind(AU_D, (U)r.range(0, 1), 1, 1);
    for (U k = 0; k < 2; k++) *arena<U>(BRIEF_REFS + 0x34 + k * 4) = r.range(0, 2) ? 0 : ic_p(BRIEF_REFS + 0x2c);
    *arena<U>(BRIEF_THINGS + 0x70) = (U)(r.range(0, 9) ? 2 : r.range(0, 3)), *arena<U>(BRIEF_THINGS + 0xe4) = r.range(0, 5) ? r.next() & ~0x14u : r.next(), rpq_table(BRIEF_THINGS, swift_table(1), {{0x68, (void *)&broom_spot<0x7002460>}});
    rpq_table(IC_SELF, swift_table(0), {{4, (void *)&broom_class<AU_D>}, AUV(0x114, 7002461, AuNo, AuW, AuW, AuW), AUV(0x13c, 7002462, AuAny, AuW)});
    ic_self(0x190) = r.range(0, 5) ? 0xb : r.range(0, 1) ? 0 : (U)r.range(7, 12), ic_self(0x194) = (U)r.range(0, 5), arena<U>(0x60)[0] = r.next(), *arena<float>(IC_SELF + 0xbc) = r.range(0, 9) ? r.real(0, 6) : r.real(3, 3.2f), ic_self(0x274) = (U)r.range(0, 1), apt_byte(r, IC_SELF + 0x120, 1);
}
static void broom_corners(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(AU_A) : 0, apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_B + 4, 1), rpv_global(0x12f808c) = ic_p(AU_B), rpv_global(0x12f83f0) = r.next(), rpv_global(0x12f8084) = r.next(); }
static void broom_taken(Rng &r) {
    brief_fresh(r), nt_handles(), arena<U>(0x60)[0] = ic_p(0x10800), auc_link(IC_SELF + 0x50, 0x120), auc_link(0x10850, 0x140), rpq_table(IC_SELF + 0x50, swift_table(0), {AUV(0, 7002463, AuAny, AuW)}), rpq_table(0x10850, swift_table(0), {}), *arena<U>(0x10854) = ic_p(0x1c040), broom_list(0x10838, AU_A, (U)r.range(0, 3)), broom_list(AU_B, AU_B + 0x10, (U)r.range(0, 2)), ic_self(0x48) = ic_p(AU_B);
}
static void broom_group_ends(Rng &r) {
    brief_fresh(r), apt_linked(IC_SELF + 0x15c), ic_self(0x148) = ic_p(AU_A), *arena<U>(AU_A + 0xc) = r.range(0, 1) ? ic_p(AU_B) : 0, rpq_table(AU_B, swift_table(0), {AUV(0, 7002464, AuAny, AuW, AuW)}), apt_byte(r, IC_SELF + 0x2c, 1), ic_self(0x44) = r.range(0, 1) ? 0xa : (U)r.range(0, 12), ic_self(0x13c) = r.range(0, 1) ? r.next() : 0, ic_self(0x60) = r.range(0, 1) ? ic_p(AU_C + 4) : 0;
    const int how = r.range(0, 7);
    if (how < 2) ic_self(0x15c + (U)how * 4) = 0;
    if (how == 2) *arena<U>(0x1c344) = 0;
    if (how == 3) *arena<U>(0x1c350) = 0;
}
// what is drawn

static uint64_t __cdecl broom_time() { dev_note(0x4363d0, 1); const U low = dev_next(); return (uint64_t)dev_next() << 32 | low; }
static void broom_drawn(Rng &r, U timed) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = (U)r.range(-1, 6), ic_self(0xc) = r.range(0, 2) ? (U)r.range(0, 2) : 0x300, rpv_global(0x13d0db8) = ic_p(AU_C + 0x80), rpv_global(0x14002e8) = r.next(), rpv_global(0x1400304) = r.next(), rpv_global(0x14002fc) = r.next(), rpv_global(0x12f0058) = r.next(), rpv_global(0x12f018c) = ic_p(AU_C), *arena<U>(AU_C + 0x24) = ic_p(AU_D), apt_byte(r, AU_D + 2, 1);
    rpq_table(AU_C + 0x80, swift_table(0), {AUV(0xa4, 7002465, AuAny, AuW, AuW, AuW), {0xb8, (void *)whin_placed}});
    if (timed) { rpv_global(timed + 0x354) = r.next(), rpv_global(timed + 0x328) = (U)r.range(0, 1), rpv_global(timed + 0x350) = r.next(); for (U k = 0; k < 4; k++) rpv_global(timed + 8 + k * 4) = r.next(); rpv_global(timed + 0x330) = 0, rpv_global(timed + 0x334) = 0; }
    static const U POINTS[] = {4, 0x100, 0x2700, 0xc}, CORNERS[] = {6, 0x200, 0x3a90, 0x10};
    const bool alike = r.range(0, 1);
    for (U k = 0; k < 2; k++) *arena<U>(AU_B + k * 0x40 + 0x1c) = r.range(0, 2) ? (U)r.range(0, 3) : CORNERS[r.range(0, 3)], *arena<U>(AU_B + k * 0x40 + 0x18) = POINTS[r.range(0, 3)], *arena<U>(AU_B + k * 0x40 + 0x14) = (U)r.range(0, 1), *arena<U>(AU_B + k * 0x40 + 4) = (U)r.range(0, 1), *arena<U>(AU_B + k * 0x40 + 8) = (U)r.range(0, 1), *arena<U>(AU_B + k * 0x40) = (U)r.range(0, 1), *arena<U>(AU_B + k * 0x40 + 0xc) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 6; k++) {
        const U one = 0x10800 + k * 0xa0;
        *arena<U>(AU_A + k * 4) = ic_p(one), *arena<U>(one + 0x6c) = *arena<U>(one + 0x20) = ic_p(AU_B + (U)(alike ? 0 : r.range(0, 1)) * 0x40), *arena<U>(one + 4) = r.range(0, 5) ? r.range(0, 3) ? 6 : 3 : (U)r.range(0, 7), *arena<U>(one + 0x1c) = CORNERS[r.range(0, 3)], *arena<U>(one + 0x18) = POINTS[r.range(0, 3)];
        for (U at : {0x78u, 0x7cu, 0x80u, 0x84u, 0x90u, 0x14u, 0x70u, 0x74u}) *arena<U>(one + at) = r.range(0, alike ? 30 : 6) ? 0 : 1;
        *arena<uint8_t>(one + 0x89) = (uint8_t)(r.range(0, 9) == 0);
        if (!timed) *arena<U>(one + 0x1c) = (U)r.range(0, 2);
    }
}
static void __thiscall broom_looks(U self, const U *was, const U *is) { h6_note<0x979d00>(self); for (const U *all : {was, is}) for (U k = 0; k < 9; k++) dev_note(0x979d00, k == 6 ? all[k] & 0xffff : all[k]); }
static void __thiscall broom_board_looks(U self, const U *was, const U *is) { h6_note<0x974e60>(self); for (const U *all : {was, is}) for (U k = 0; k < 9; k++) dev_note(0x974e60, k == 6 ? all[k] & 0xffffff : all[k]); }
static void __thiscall broom_light(U self, const U *was, const U *is) { h6_note<0x978370>(self); for (const U *all : {was, is}) for (U k = 0; k < 4; k++) dev_note(0x978370, k == 3 ? all[k] & 0xffff : all[k]); }
// seats, ways
static void broom_seat(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f4e84, 0, 0x2d0, 0), rpv_global(0x12f5544) = 1, *arena<U>(0x100) = (U)r.range(0, 5), broom_kind(AU_D, 1, (U)r.range(0, 9), 0), rpq_table(0x10800, swift_table(0), {{4, (void *)&broom_class<AU_D>}, {0x138, (void *)&rpq_there<0x7002466, 0x100>}});
    arena<U>(0x60)[0] = (U)r.range(-1, 4), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)(r.range(0, 3) != 0), ic_self(0x274) = (U)r.range(0, 3), ic_self(0x270) = ic_p(AU_A), ic_self(0x2b4) = (U)r.range(-1, 4), ic_self(0x2b8) = (U)r.range(-1, 4);
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 0x1c + 4) = ic_p(AU_B + k * 0x10), *arena<U>(AU_B + k * 0x10 + 0xc) = r.range(0, 3) ? ic_p(0x10800) : r.next(), *arena<U>(AU_A + k * 0x1c + 0x18) = (U)r.range(-1, 4);
}
static void broom_ways(Rng &r) {
    brief_fresh(r), nt_handles(), arena<U>(0x60)[0] = r.range(0, 9) ? ic_p(AU_A) : 0, ic_self(0x228) = r.range(0, 9) ? (U)r.range(0, 3) : r.range(0, 1) ? (U)r.range(4, 6) : 0x100 + (U)r.range(0, 5), rpq_table(AU_B, swift_table(0), {AUV(4, 7002467, AuAny, AuW)});
    for (U k = 0; k < 5; k++) *arena<U>(AU_A + 0x64 + k * 4) = r.range(0, 1) ? brief_thing(k) : 0, apt_set(BRIEF_THINGS + k * 0x200 + 0x8c, (uint8_t)(r.range(0, 2) ? 0 : r.range(1, 255)));
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 1) ? ic_p(AU_B) : 0;
}
static U __thiscall broom_cars(U self, U *list) { h6_note<0x51bbb0>(self, list[0], list[1]); const U many = list[1] ? dev_next() % (list[1] + 1) : 0; for (U k = 0; k < many; k++) ((U *)(uintptr_t)list[0])[k] = dev_next(); return many; }
static void broom_track(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = (U)(r.range(0, 5) ? r.range(0, 1) ? 1 : 5 : r.range(-1, 9)), ic_self(0x38c) = r.range(0, 9) ? r.next() : arena<U>(0x60)[0], ic_self(0x7b4) = (U)r.range(0, 4), ic_self(0x42c) = r.range(0, 5) ? ic_p(AU_A) : 0, rpv_global(0x10ee438) = (U)(r.range(0, 3) ? -1 : r.range(0, 5)), ic_self(0x414) = ic_p(AU_B), ic_self(0x398) = (U)r.range(-1, 2), ic_self(0x7d0) = (U)(r.range(0, 3) == 0), ic_self(0x7d4) = (U)(r.range(0, 3) == 0), *arena<U>(AU_B + 0x88) = (U)r.range(-1, 2), *arena<U>(AU_B + 0x98) = (U)r.range(-1, 2);
}
static void broom_loan(Rng &r) { brief_fresh(r), ic_self(0x45c) = (U)(r.range(0, 9) == 0), ic_self(0x414) = (U)r.range(0, 4); for (U at : {0x1305290u, 0x1304ae8u, 0x12f98f0u}) rpv_global(at) = whin_letters(r); }
static U __thiscall broom_design(U designs, U **names) { return h6_note<0xbe82b0>(designs), nb_note(0xbe82b0, names[0]), nb_note(0xbe82b1, names[1]), dev_next(); }
static void __fastcall broom_names_gone(U **names) { dev_note(0x6615d0, 1); for (U k = 2; k--;) --names[k][0]; }
static void broom_shelters(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x130bbec) = 0, ic_self(0x74) = ic_p(AU_A + 0x100), *arena<U>(AU_A + 0x144) = (U)r.range(0, 3), ic_self(0xd8) = ic_p(AU_B), *arena<U>(AU_A + 0x148) = ic_p(AU_C), rpv_global(0x130bbec) = 0, rpq_table(AU_A + 0x40, swift_table(0), {AUV(0x80, 7002468, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}); for (U k = 0; k < 3; k++) swift_ref(r, AU_B + k * 0x1c, 0x14, ic_p(AU_A), 0, k); }
static U __stdcall broom_known(U low, U high) { return dev_note(0x805650, low), dev_note(0x805650, high), ic_p(0x1c000 + dev_next() % 3 * 0x40); }
static U __thiscall broom_path_kind(U all, U **name) { return h6_note<0x730aa0>(all), nb_note(0x730aa0, *name), dev_next(); }
static void broom_old_paths(Rng &r) {
    brief_fresh(r), nt_handles(), whin_object(r, 0x13063d8, AU_B), ic_self(0xc4) = r.range(0, 9) ? ic_p(AU_A) : 0, auc_link(AU_C + 0xa8, 0x120), rpq_table(AU_C + 0xa8, swift_table(0), {AUV(0, 7002469, AuAny, AuW)});
    const int one = r.range(-1, 4), two = r.range(-1, 4);
    const auto put = [](U at, int v) { for (U k = 0; k < 4; k++) *arena<uint8_t>(at + k) = (uint8_t)((U)v >> k * 8); };
    U at = AU_A + 2;
    for (put(at, one), at += 4; at < AU_A + 6 + (U)(one > 0 ? one : 0) * 4; at += 4) *arena<uint8_t>(at + 2) = (uint8_t)r.range(0, 2);
    put(at, two), at += 4;
    for (int k = 0; k < two; k++, at += 0x11) *arena<uint8_t>(at + 2) = (uint8_t)r.range(0, 2);
}
// keys, fields
static U *__thiscall broom_chord(U *to, U a, U b, U c, U d) { return h6_note<0xbd1940>(0, a, b, c, d), to; }
static char *__cdecl broom_letter(char *t, int which) { ra_letters(0xddd6b0, t), dev_note(0xddd6b0, (U)which); for (; *t; t++) if (*t == (char)which) return t; return nullptr; }
static void broom_keys(Rng &r) {
    static const char *const KEYS[] = {"-", "ctrl+shift+F1", "alt+A", "F5", "shift+", "-x", "a+b+c+d", "ctrl+alt+shift+x", "ctrl+F1", "+"}, *const COMMANDS[] = {"Save", "Load", "Save"};
    U *const a = arena<U>(0x60);
    brief_fresh(r), a[0] = ic_p(AU_D), *arena<U>(AU_D) = (U)r.range(0, 1), a[1] = ic_p(AU_B), a[2] = (U)r.range(0, 7), a[3] = r.next(), rpv_global(0x1305d54) = ic_p(AU_C), rpv_global(0x1305d58) = (U)r.range(0, 3);
    for (U k = 0; k < 8; k++) *arena<U>(AU_B + k * 4) = ic_p(0x10900 + k * 0x20), due_letters(0x10900 + k * 0x20, r.range(0, 1) ? KEYS[r.range(0, 9)] : r.range(0, 3) ? COMMANDS[r.range(0, 1)] : "None");
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + k * 4) = ic_p(AU_C + 0x20 + k * 0x10), *arena<U>(AU_C + 0x2c + k * 0x10) = ic_p(AU_C + 0x80 + k * 8), due_letters(AU_C + 0x80 + k * 8, COMMANDS[k]), rpv_global(0x10eef10 + k * 4) = ic_p(AU_D + 0x40 + k * 0x20), *arena<U>(AU_D + 0x58 + k * 0x20) = wordy_text(re_one_of(RE_WORDS), true), gorse_loose(*arena<U>(AU_D + 0x58 + k * 0x20), r);
    rpv_global(0x10eef1c) = 0;
    if (r.range(0, 9) == 0) rpv_global(0x10eef10) = 0;
}
static void broom_field(Rng &r) { static const char *const NAMES[] = {"Width", "", "x"}; brief_fresh(r), due_letters(AU_A, NAMES[r.range(0, 2)]), due_letters(AU_A + 0x20, NAMES[r.range(0, 2)]), rpv_global(0x10f3434) = r.next(), arena<U>(0x60)[0] = r.range(0, 3) ? ic_p(AU_A) : 0, arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = ic_p(AU_B), *arena<U>(AU_B) = r.range(0, 3) ? ic_p(AU_A + 0x20) : 0; }
template <U AT, class... A> static U **__thiscall broom_writes(U self, U **to, A... a) { return h6_note<AT>(self, a...), *to = (U *)(uintptr_t)wordy_any(), to; }
static U __thiscall broom_member(U self, U which) { return brief_thing(which % 3);   /* (it only looks) */ }
static void __stdcall broom_waits(U table, U thread) { dev_note(0xbf9c80, table), dev_note(0xbf9c80, thread); }
static void broom_balls(Rng &r) { brief_fresh(r), nt_handles(), arena<U>(0x60)[0] = (U)r.range(-1, 5), arena<U>(0x60)[1] = ic_p(AU_B); }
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
            {0xbe5b20, broom_opens, answers_two, wordy_texts({all_there, no_bytes, {0xbcde60, (void *)dawn_key}, {0xbcdf40, (void *)dawn_locks}, {0xbe53c0, (void *)broom_new_name}, {0xbe4cd0, (void *)broom_known_as}, {0xc56fb0, (void *)broom_file}, AU(c569b0, AuAny, AuW), {0xbcf690, (void *)broom_end_of}, {0xc1a890, (void *)broom_thread}, {0xbf9c80, (void *)broom_waits}}), {0x13d0e90, 0x10f2cd8, 0x13d0e94, 0x13d0e98}, 5000},
            {0x9a50a0, broom_folder, given, wordy_texts({number_read, same, narrow, {0xc03a80, (void *)wordy_folder}, {0xbd0810, (void *)broom_part}, {0xbcee60, (void *)broom_where}, AU(98a670, AuAt<AU_A>, AuW), AU(9a43b0, AuAny, AuW, AuW), AU(af3640, AuAny, AuW, AuW, AuW), AU(9911e0, AuAny, AuW), AU(989080, AuAny, AuW), AU(989090, AuAny, AuW, AuW), {0x98e690, (void *)&wordy_takes<0x98e690>}, AU(99e810, AuAny, AuW, AuW, AuW)}), {0x13ce600}, 8000},
            {0x5c3dc0, broom_piece, nothing, wordy_texts({ends, gone, AU(5bffe0, AuMaybe<AU_T>, AuW), AU(5d4950, AuMaybe<AU_T + 0x40>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_C>, AuW), {0x843900, (void *)rpg_place}, AU(846d20, AuAny, AuW, AuInOut<4>), AUC(491140, AuAt<AU_D>), AU(b98870, AuAny, AuW, AuW, AuW, AuW, AuW), AU(5e5a90, AuAny, AuW, AuW, AuW), AU(5c2590, AuAny, AuW), AU(826a80, AuAny, AuW), {0x40f6e0, (void *)feels_of}, {0x93c390, (void *)&rpv_new<0x93c390, 0x133a25c, 0x38, U>}, AU(93c630, AuAny, AuW, AuIn<2>), AU(5c2670, AuAny, AuW), AUC(47dbd0, AuAt<AU_T>), AU(734360, AuAny, AuW, AuW),
                AU(52edd0, AuAny, AuW), AU(afd9d0, AuAny, AuW, AuW), AU(af7890, AuAny, AuW, AuW), AU(86a0d0, AuAny, AuW), AU(581970, AuAny, AuW), AU(4a8fd0, AuAny, AuW), AU(5bc610, AuAny, AuW)}), {0x12f5638, 0x133a25c, 0x13ce668, 0x13ce65c}, 5000},
            {0x4e1680, broom_trains, given_seven, wordy_texts({gone, {0x40f6e0, (void *)feels_of}, AU(4e1050, AuAny, AuW, AuW, AuW), AU(a06e30, AuAny, AuW), {0x843d60, (void *)rpp_way_of}, AUC(8839b0, AuAt<AU_T>), AU(882ad0, AuAny, AuW, AuW), AU(5365b0, AuAny, AuW, AuW), {0x59b030, (void *)&broom_a_circuit<0x59b030>}, {0x59b090, (void *)&broom_a_circuit<0x59b090>}, {0x5d49d0, (void *)&broom_a_circuit<0x5d49d0>}, {0x5d4fd0, (void *)&broom_a_piece<0x5d4fd0>}, {0x5d5030, (void *)&broom_a_piece<0x5d5030>}, AU(41b040, AuMaybe<AU_T>, AuW), AU(5c0e30, AuAny, AuW, AuIn<2>, AuW, AuW)}), {0x12f51b4, 0x12f5544, 0x1310f90, 0x12f5608, 0x12f54e0}, 5000},
            {0x83b480, broom_model, given_two, wordy_texts({handle, no_handle, says_so, AU(cc2090, AuAny, AuW), AU(40cf90, AuAny, AuW, AuW), AU(880f60, AuAny, AuW), AU(8826f0, AuAny, AuW, AuW), AU(87eec0, AuAt<AU_T>, AuW), AU(40d840, AuAny, AuW, AuIn<16>, AuW, AuW, AuIn<3>, AuW, AuW, AuW), AU(40d010, AuFloat, AuW, AuW, AuW, AuW)}), {0x1310f90, 0x10ffa14}, 5000},
            {0xb9d510, broom_tiles, given_four, wordy_texts({all_there, known, ground, ground_ready, over, paths_made, path_free, finds, found_gone, way, ways_made, {0xb9cd60, (void *)gorse_tried}, {0xb9cde0, (void *)&re_struct_gone<0xb9cde0>}, {0xb9d130, (void *)gorse_found}, {0xb9d0d0, (void *)gorse_none_found}, {0xb9d240, (void *)gorse_fence}}), {0x1311650, 0x130625c, 0x12f4634, 0x10f29c8, 0x10f29cc, 0x10f29d0, 0x10f29d4, 0x10f29d8, 0x10f29dc, 0x10f29e0, 0x10f29e4, 0x10f29e8, 0x10f29ec, 0x10f29f0, 0x10f29f4}, 5000},
            {0x46b980, broom_films, both_fast, wordy_texts({search, searched, file_name, {0xbcfef0, (void *)broom_narrow}, {0x46b250, (void *)broom_time_of}, {0xbd0160, (void *)broom_more}, {0x46b1c0, (void *)broom_films_more}, {0x460f20, (void *)broom_names_more}}), {}, 5000},
            {0xab4b70, broom_pool, given, wordy_texts({all_there, known, handle, gone, AU(ab1570, AuAny, AuW), AU(ab15e0, AuAny, AuW), AU(ab1650, AuAny, AuW), AU(a9f290, AuAny, AuW, AuW), {0xa9a440, (void *)&auc_assigned<0xa9a440>}, AU(ac1ed0, AuAny, AuW, AuW, AuW, AuW), AUF(8438e0, AuAny, AuW, AuW), {0x830740, (void *)broom_maker}, AU(82a7b0, AuAny, AuW, AuW), AU(827eb0, AuAny, AuW), AU(8294a0, AuAny, AuW, AuIn<1>), {0x664810, (void *)broom_made_one}, AU(a96e60, AuAny, AuW), AU(82ed70, AuAny, AuW, AuW, AuW), AU(82edd0, AuAny, AuW, AuW, AuW), AU(a972f0, AuAny, AuW, AuW), AU(a97f70, AuAny, AuW, AuW)}), {0x13ce3d8, 0x13cdfc4, 0x130b5c8, 0x13cdfe4}, 5000},
            {0x53ba70, broom_music, from_part, wordy_texts({called, ref_gone, same, AUC(5435a0, AuAt<AU_T>), AU(53c790, AuUpTo<4>, AuW), {0x53dd50, (void *)&broom_how_many<0x53dd50>}, {0x53dd80, (void *)&broom_writes<0x53dd80, U>}, {0x53ddb0, (void *)&broom_writes<0x53ddb0, U, U>}, AU(6a0560, AuAny, AuW), AU(6a0040, AuAny, AuW, AuW), AU(6a0b20, AuAny, AuW, AuW)}), {}, 3000},
            {0xa11f70, broom_balls, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U))fn)(a[0], a[1]), 0u; }, wordy_texts({all_there, known, handle, gone, odds, AU(a11c30, AuFirst, AuW, AuW, AuW, AuW), {0xa11350, (void *)&auc_assigned<0xa11350>}, AU(a11680, AuAny, AuW), AU(a11570, AuAny, AuW)}), {}, 5000},
            {0x649e90, broom_person, says_two, wordy_texts({all_there, called, ref_gone, box, asked, pictured, icon, {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, AU(7b28f0, AuAny, AuW, AuW), AU(4a87a0, AuMaybe<AU_B>, AuW), AU(6f75c0, AuAny, AuW), AU(4712b0, AuMaybe<AU_C>, AuW), AU(758b10, AuMaybe<AU_C + 0x40>, AuW), {0x779f30, (void *)&broom_writes<0x779f30>}}), {0x1306cd0}, 5000},
            {0xcad190, broom_field, answers_three, wordy_texts({alloc, empty, column, row, framed, {0xc69eb0, (void *)&h9u_titled<0xc69eb0, U, U, U>}, {0xc686c0, (void *)&dawn_told<0xc686c0, U, U, U, U>}}), {0x10f3434}, 3000},
            {0x77abe0, broom_group, says, wordy_texts({all_there, handle, no_handle, gone, odds, AU(779d20, AuAny, AuW), AU(76dff0, AuFirst, AuW), {0x76f0d0, (void *)broom_seeks}, {0x777660, (void *)&auc_assigned<0x777660>}, AU(7732d0, AuYes, AuW), {0x773710, (void *)broom_member}, AU(759690, AuAny, AuW, AuW, AuW)}), {0x130654c, 0x1306554}, 5000},
            {0x47a3a0, broom_keys, answers_four, wordy_texts(with(joins, {narrow, compares, bytes_room, {0xddd6b0, (void *)broom_letter}, {0xbd1940, (void *)broom_chord}, AU(6b2fc0, AuAny, AuW, AuW)})), {0x1305d54, 0x1305d58, 0x10eef10, 0x10eef14, 0x10eef18, 0x10eef1c}, 5000},
            {0x7de9c0, broom_visit, given, wordy_texts({{0x7cd220, (void *)broom_visit_ends}, {0x4bf1f0, (void *)broom_place_at}, {0x71b370, (void *)broom_spot_at}, AUC(40a010, AuAny), AU(726930, AuAny, AuW, AuIn<3>), AU(7c9e60, AuAny, AuW, AuW), AU(7c3100, AuAny, AuW), AU(7c4970, AuUpTo<4>, AuW, AuW), AU(436660, AuUpTo<2>, AuW), AU(7dc790, AuAny, AuW, AuW)}), {0x12f4c64, 0x12f53f0, 0x12f5494, 0x130a8a0}, 20000},
            {0x659770, broom_corners, answers_of, wordy_texts(with(makers, {all_there, hides, known, AU(6af6c0, AuAny, AuW, AuW), AU(6af710, AuAny, AuW, AuW, AuW), AU(655500, AuFirst, AuW, AuW, AuW), {0x654fc0, (void *)&broom_corner<0x654fc0>}, {0x654d60, (void *)&broom_corner<0x654d60>}, {0x4b7940, (void *)broom_wholly}, AU(6b1640, AuAny, AuW, AuW, AuW, AuW)})), {0x12f808c, 0x12f83f0, 0x12f8084}, 1000},
            {0x55a280, broom_taken, given, wordy_texts({handle, no_handle, gone, kept_part, {0x4e6410, (void *)&auc_assigned<0x4e6410>}}), {}, 3000},
            {0x77f760, broom_group_ends, nothing, wordy_texts({gone, arrays, known, AU(742710, AuAny, AuW), AU(772c00, AuAny, AuW), AU(7a37c0, AuAny, AuW), AU(800940, AuAny, AuW)}), {}, 3000},
            {0x97a000, [](Rng &r) { broom_drawn(r, 0x133fa70); }, shown_given, {time, camera, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x979d00, (void *)broom_looks}, AU(979880, AuAny, AuW, AuW, AuW), AU(9797c0, AuAny, AuW, AuW, AuW)}, {0x133fa78, 0x133fa7c, 0x133fa80, 0x133fa84, 0x133fd98, 0x133fda0, 0x133fda4, 0x133fdc0, 0x133fdc4, 0x12f0058, 0x13d0db8, 0x14002e8, 0x1400304, 0x14002fc, 0x12f018c}, 10000},
            {0x975190, [](Rng &r) { broom_drawn(r, 0x133d140); }, boards_given, {time, camera, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x974e60, (void *)broom_board_looks}, AU(9742b0, AuAny, AuW, AuW, AuW), AU(9749c0, AuAny, AuW, AuW, AuW), AU(974900, AuAny, AuW, AuW, AuW)}, {0x133d148, 0x133d14c, 0x133d150, 0x133d154, 0x133d468, 0x133d470, 0x133d474, 0x133d490, 0x133d494, 0x12f0058, 0x13d0db8, 0x14002e8, 0x1400304, 0x14002fc, 0x12f018c}, 10000},
            {0x978510, [](Rng &r) { broom_drawn(r, 0); }, glows_given, {camera, {0x978370, (void *)broom_light}, AU(96c930, AuAny, AuW), AU(96d180, AuAny, AuW)}, {0x12f0058, 0x13d0db8, 0x14002e8, 0x1400304, 0x14002fc, 0x12f018c}, 5000},
            {0x7ded70, broom_seat, says_two, {odds, AU(4d18c0, AuMaybe<0x10800>, AuW), AU(532e30, AuAny, AuW, AuW), AU(559bf0, AuYes, AuW), AU(7dc790, AuAny, AuW, AuW)}, {0x12f4e84, 0x12f5544}, 20000},
            {0x7158f0, broom_ways, answers_of, {handle, unlinked}, {}, 10000},
            {0x51de90, broom_track, given, wordy_texts({{0x51bbb0, (void *)broom_cars}, AU(4d1840, AuAt<AU_C>, AuW), AU(7d6560, AuAny, AuW, AuW, AuW), AU(869890, AuAny, AuW, AuW, AuW), AU(860530, AuAny, AuW, AuW), AU(869950, AuAny, AuW, AuW, AuW), AU(865610, AuAny, AuW, AuW)}), {0x10ee438}, 10000},
            {0x7eb930, broom_loan, nothing, wordy_texts(with(joins, {asked, puts, room, {0x6bef60, (void *)&re_number<0x6bef60>}})), {0x1305290, 0x1304ae8, 0x12f98f0}, 2000},
            {0x9b1d50, broom_scenery, given, wordy_texts({number_read, same, part, narrow, AU(9ab8b0, AuAny, AuW), AU(98a670, AuMaybe<AU_D>, AuW), AU(9af320, AuAny, AuW, AuW, AuW), {0x9aec50, (void *)&wordy_takes<0x9aec50>}}), {}, 5000},
            {0x492cd0, broom_heights, four_done, wordy_texts({all_there, known, ground, ground_ready, over, found_gone, ways_made, AU(93da00, AuYes, AuW, AuW, AuW, AuOut<1>, AuOut<1>), {0x947720, (void *)&rpv_new<0x947720, 0x133a270, 0x178, U, U, U>}, {0x491d10, (void *)broom_between}, {0x48c620, (void *)broom_way_up}}), {0x133a270, 0x1311650, 0x12f4634}, 5000},
            {0xb98aa0, broom_tile, four_said, wordy_texts({all_there, known, paths_made, path_free, finds, found_gone, way, ways_made}), {0x130625c, 0x12f4634, 0x10f29c8, 0x10f29cc, 0x10f29d0, 0x10f29d4, 0x10f29d8, 0x10f29dc, 0x10f29e0, 0x10f29e4, 0x10f29e8, 0x10f29ec, 0x10f29f0, 0x10f29f4}, 10000},
            {0xb8f570, broom_shelters, nothing, wordy_texts({all_there, handle, gone, kept_part, AU(b8df10, AuAny, AuW), AU(b8cae0, AuAny, AuW, AuW), AU(84cae0, AuFirst, AuW, AuW, AuW, AuW), AUC(8839b0, AuAt<AU_D>), {0xbe82b0, (void *)broom_design}, {0x6615d0, (void *)broom_names_gone}, AU(84b150, AuAny, AuW, AuW)}), {0x130bbec}, 2000},
            {0x7218e0, broom_old_paths, nothing, wordy_texts({all_there, handle, gone, AU(7321c0, AuFirst, AuW), {0x730aa0, (void *)broom_path_kind}, AU(72f1a0, AuAny, AuW, AuB, AuB), {0x805650, (void *)broom_known}, AU(720e10, AuAny, AuW, AuB, AuB, AuIn<2>, AuB, AuW, AuW), AU(71e430, AuAt<AU_C>, AuW, AuB, AuB, AuIn<2>, AuB, AuB, AuW, AuW), AU(72caf0, AuAny, AuW)}), {0x13063d8}, 5000},
        });
    }
#endif
