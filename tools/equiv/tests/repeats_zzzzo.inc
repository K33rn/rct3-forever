// Fourteen more functions that ask what a thing refers to: pictures of tracks taken, tracks named, meshes drawn together, windows and particles made (forever/src/rewrite/repeats_zzzzo.cpp).
#if EQUIV_PART == 1
template <U AT> static U __thiscall ash_filled(U *all, U many) { return h6_note<AT>((U)(uintptr_t)all, many), all[0] = ic_p(AU_C), all[1] = many, dev_next(); }
template <U AT, class... A> static U __thiscall ash_titled(U self, U **name, A... a) { return h6_note<AT>(self, a...), nb_note(AT, *name), self; }
template <U AT, U AS> static U __thiscall ash_seen(U *self, U a, U b, U c) { return h6_note<AT>((U)(uintptr_t)self, a, b, c), self[AS / 4] = ic_p(swift_table(2)), (U)(uintptr_t)self; }
// pictures
static U __thiscall ash_hidden(U *self, U size) { return h6_note<0x471180>((U)(uintptr_t)self, size), self[0x10c / 4] = dev_next() % 5 ? ic_p(AU_T) : 0, self[0x114 / 4] = self[0x10c / 4] ? dev_next() % 4 : 0, (U)(uintptr_t)self; }
static U __thiscall ash_name(U self, U **to) { return h6_note<0x7002570>(self), *to = (U *)(uintptr_t)wordy_any(), (U)(uintptr_t)to; }
static U __thiscall ash_wrote(U self, U **text) { return h6_note<0x7002571>(self), nb_note(0x7002571, *text), dev_next(); }
static void ash_pictures(Rng &r) {
    brief_fresh(r), ic_self(4) = ic_p(AU_A), ic_self(0xc) = (U)r.range(-1, 3), rpv_global(0x13429a8) = r.range(0, 3) ? ic_p(AU_C) : 0, whin_object(r, 0x1306cd0, AU_A + 0x100), whin_object(r, 0x12f5798, AU_A + 0x140), apt_byte(r, AU_A + 0x16c, 1), rpv_global(0x13d2ebc) = ic_p(AU_T + 0x80), rpq_table(AU_T + 0x80, swift_table(0), {{0x14, (void *)ash_wrote}});
    for (U at : {(U)AU_C, (U)AU_D}) *arena<U>(at + 0x48) = r.range(0, 2) ? r.next() : r.range(0, 1) ? ic_p(at + 0x200) : 0;
    for (U k = 0; k < 4; k++) {
        const U it = BRIEF_THINGS + k * 0x200;
        *arena<U>(AU_A + k * 4) = ic_p(it), rpq_table(it, swift_table(1), {AUV(4, 7002572, AuYes, AuW), {8, (void *)ash_name}}), *arena<U>(it + 0x1d8) = r.range(0, 3) ? ic_p(AU_B) : 0, *arena<U>(it + 0x1c0) = wordy_any(), *arena<U>(AU_T + k * 8) = ic_p(BRIEF_THINGS + 0x900 + k * 0x10), apt_byte(r, AU_T + k * 8 + 4, 1);
    }
}
// names of tracks
static U __fastcall ash_tutorial(U all) { return dev_note(0xa1f810, all), *arena<U>(AU_D + 0x100); }
static void ash_tracks(Rng &r) {
    brief_fresh(r), ic_self(0xd8) = ic_p(AU_A), ic_self(0xdc) = ic_p(AU_C), ic_self(0xe0) = (U)r.range(0, 3), *arena<U>(AU_A + 0x1c8) = ic_p(AU_B), rpv_global(0x1342708) = r.range(0, 1) ? r.next() | 1 : 0, *arena<U>(AU_D + 0x100) = r.range(0, 3) ? ic_p(AU_D) : 0, apt_byte(r, AU_D + 0xa4, 1);
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 4) = wordy_any();
}
static void ash_marks(Rng &r) { brief_fresh(r), rpv_global(0x12f5778) = r.next(); for (U at : {0x12f5764u, 0x12f5754u, 0x12f576cu, 0x12f575cu, 0x12f5768u, 0x12f5758u, 0x12f5760u}) rpv_global(at) = r.next(); }
// a tunnel
static U __thiscall ash_looked(U *slot, const U *ref) { h6_note<0xa85410>((U)(uintptr_t)slot, ref[0], ref[5], ref[6] & 0xff), dev_note(0xa85410, ref[4] == (U)(uintptr_t)ref); return slot[5] = dev_next() % 3 ? ic_p(AU_A) : 0, *(uint8_t *)&slot[6] = 1, dev_next(); }
static U __thiscall ash_lands(U self, U who, U x, U z, U *y, U *turned, U a, U b, U c, U d, U e, U f) { return h6_note<0x843d60>(self, who, x, z, *y, *turned, a, b, c, d, e, f), dev_next(); }
static void ash_tunnel(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = ic_p(AU_A), rpv_global(0x1310f90) = 0, rpv_global(0x12f4b34) = 0, rpv_global(0x13ce3f8) = 0, whin_object(r, 0x13ce3dc, AU_C), apt_byte(r, IC_SELF + 0x2c, 1), rpq_table(AU_T, swift_table(2), {AUV(0x80, 7002573, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)});
    for (U k = 0; k < 3; k++) swift_ref(r, AU_B + k * 0x18, 0x14, r.range(0, 3) ? brief_thing(k) : 0, 0, k), *arena<U>(AU_B + k * 0x18 + 0x14) = r.next();
    for (U k = 0; k < 4; k++) swift_ref(r, AU_A + 0x3c + k * 0x14, 0x14, r.range(0, 3) ? brief_thing(3 + k) : 0, 0, 3 + k);
    *arena<U>(AU_A + 0x2c) = ic_p(AU_B), *arena<U>(AU_A + 0x30) = (U)r.range(-1, 3);
    for (U k = 0; k < 2; k++) ic_self(k ? 0x1f4 : 0x1dc) = *arena<U>(AU_D + k * 0x10) = *arena<U>(AU_D + k * 0x10 + 4) = ic_p(AU_D + k * 0x10);
}
// a window
struct AshColour { U all; };
static U __thiscall ash_frame(U self, U title, U a, U b, U c, U d, U e, U f, AshColour behind, U g) { return h6_note<0xc69e20>(self, title, a, b, c, d, e, f, behind.all, g), self; }
static U __thiscall ash_filler(U self, U **name, AshColour colour, float how) { return h6_note<0xc66d30>(self, colour.all, yew_bits(how)), nb_note(0xc66d30, *name), self; }
static U __thiscall ash_bar(U *self, U **name, U a, U b, U c, float how, AshColour colour) { return h6_note<0xc69ab0>((U)(uintptr_t)self, a, b, c, yew_bits(how), colour.all), nb_note(0xc69ab0, *name), self[0] = ic_p(swift_table(0)), (U)(uintptr_t)self; }
static void ash_window(Rng &r) { brief_fresh(r); for (U k = 0; k < 9; k++) arena<U>(0x60)[k] = r.next(); arena<U>(0x60)[1] = r.range(0, 1) ? r.next() : 0, rpq_table(AU_A, swift_table(0), {AUV(0xbc, 7002574, AuAny, AuW, AuW)}); }
// pieces drawn
template <U AT, U IS> static U __fastcall ash_buffer(U many, U how, U more) { return dev_note(AT, many), dev_note(AT, how), dev_note(AT, more), *arena<uint16_t>(IS + 4) = (uint16_t)(1 + dev_next() % 2), ic_p(IS); }
static U __fastcall ash_indices(U many, U how) { return dev_note(0xbffb60, many), dev_note(0xbffb60, how), *arena<uint16_t>(AU_C + 4) = (uint16_t)(1 + dev_next() % 2), ic_p(AU_C); }
static U __fastcall ash_mesh(U kind, U points, U indices, float how, U a, U b, U c, U d, U e, U f) { for (U v : {kind, points, indices, yew_bits(how), a, b, c, d, e, f}) dev_note(0xbe8fe0, v); return *arena<uint16_t>(AU_D + 4) = (uint16_t)(1 + dev_next() % 2), ic_p(AU_D); }
static U __thiscall ash_points(U shape, const U *lit, U place, U way, U to) { return h6_note<0xcd1450>(shape, lit[0], lit[1], lit[2] & 0xff, place, way, to), dev_next(); }
static void ash_pieces(Rng &r) {
    brief_fresh(r), rpv_global(0x13d0db8) = ic_p(AU_A), rpv_global(0x13d0e34) = r.next(), rpq_table(AU_A, swift_table(0), {AUV(0xb8, 7002575, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7002576, AuAny, AuW, AuW, AuW), AUV(0x44, 7002577, AuAny, AuW, AuW)});
    rpq_table(AU_B, swift_table(1), {AUV(0, 7002578, AuAny, AuW, AuW), AUV(8, 7002579, AuAt<AU_T>, AuW, AuW, AuW, AuW), AUV(0xc, 7002580, AuAny, AuW)}), rpq_table(AU_C, swift_table(1), {}), rpq_table(AU_D, swift_table(2), {AUV(4, 7002581, AuAny, AuW)});
    *arena<U>(AU_C) = *arena<U>(AU_B);
    ic_self(0) = ic_p(0x10900), ic_self(0xc) = ic_p(0x10980), ic_self(0x18) = ic_p(0x10a00), ic_self(8) = r.next(), ic_self(0x14) = r.next(), ic_self(0x20) = (U)r.range(-1, 2);
    const bool is_large = r.range(0, 2) == 0;
    for (U k = 0; k < 6; k++) {
        const U it = BRIEF_THINGS + k * 0x200, shapes = AU_T + 0x100 + k * 0x20;
        *arena<U>(0x10900 + k * 8) = ic_p(it), *arena<U>(0x10904 + k * 8) = k < 5 && r.range(0, 3) ? (U)r.range((int)k + 1, 5) : ~0u, *arena<U>(it + 0xdc) = ic_p(shapes), *arena<U>(it + 0xe0) = (U)r.range(0, 1), *arena<float>(it + 0xc8) = r.real(-2, 2);
        for (U n = 0; n < 2; n++) *arena<U>(shapes + n * 4) = ic_p(shapes + 8 + n * 8), *arena<U>(shapes + 8 + n * 8) = (U)r.range(0, is_large ? 0x4000 : 0x100), *arena<U>(shapes + 12 + n * 8) = (U)r.range(0, is_large ? 0x8000 : 0x200);
    }
    for (U k = 0; k < 3; k++) *arena<U>(0x10988 + k * 0x18) = k < 2 && r.range(0, 1) ? (U)r.range((int)k + 1, 2) : ~0u, *arena<U>(0x1098c + k * 0x18) = (U)r.range(-1, 5), *arena<U>(0x10a04 + k * 8) = (U)r.range(-1, 2);
}
// a menu of styles
static U *__fastcall ash_styles(U *all) { return dev_note(0x6c3be0, 1), all[0] = dev_next(), all[1] = dev_next() % 5 ? ic_p(AU_C) : 0, all[2] = all[1] ? dev_next() % 4 : 0, all; }
static void ash_menu(Rng &r) {
    brief_fresh(r), ic_self(0x164) = r.next(), ic_self(0x168) = ic_p(AU_A), ic_self(0xf8) = ic_p(AU_B), arena<U>(0x60)[1] = r.range(0, 3) ? ic_p(AU_A) : r.range(0, 1) ? ic_self(0x164) : r.next(), arena<U>(0x60)[0] = r.next(), *arena<U>(AU_B + 0x11c) = wordy_any();
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = ic_p(AU_C + 0x20 + k * 0x10), *arena<U>(AU_C + 0x24 + k * 0x10) = r.range(0, 3) ? elm_letters(r) : 0, *arena<U>(AU_C + 0x28 + k * 0x10) = due_words(r);
}
// jobs
static U __thiscall ash_reference(U *ref, U object) {   // (in the list of the empty handle)
    U *const head = (U *)(uintptr_t)*arena<U>(0x1c060);
    return h6_note<0xb3a6d0>(object), ref[0] = 0xf26ae0, ref[1] = ic_p(0x1c040), ref[2] = head[0], ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)&ref[2], ref[3] = (U)(uintptr_t)head, head[0] = (U)(uintptr_t)&ref[2], ref[4] = (U)(uintptr_t)ref, ref[5] = object, ref[6] = 1, (U)(uintptr_t)ref;
}
static void ash_job(Rng &r) {
    brief_fresh(r), nt_handles(), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), heath_linked(r, IC_SELF + 0x84, 0x13d0058, r.range(0, 4) ? brief_thing(0) : 0, 0), swift_ref(r, AU_B, 0x14, r.range(0, 5) ? brief_thing(1) : 0, 0, 1), rpv_global(0x13d0084) = 1, rpv_global(0x13d0138) = 2, ic_self(0x7c) = ic_p(AU_B), ic_self(0x78) = (U)r.range(-1, 2);
    rpq_table(BRIEF_THINGS, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), rpq_table(BRIEF_THINGS + 0x200, swift_table(1), {{4, (void *)&broom_class<0x10e80>}}), broom_kind(0x10e00, 1, 1, (U)r.range(0, 1)), broom_kind(0x10e80, 1, (U)r.range(0, 2), 1);
    rpq_table(IC_SELF, swift_table(2), {AUV(0x28, 7002582, AuAny, AuW), AUV(0x34, 7002583, AuAny, AuW)});
}
// a section
static U __thiscall ash_turns(U *all, U many) { return h6_note<0xa32c00>((U)(uintptr_t)all, many), all[0] = ic_p(AU_C), dev_next(); }
static U __thiscall ash_turn(U *all, U many) { return h6_note<0x671ab0>((U)(uintptr_t)all, many), all[0] = ic_p(AU_D + (h6_at(all) - AU_C) * 8), all[1] = many, dev_next(); }
static void ash_section(Rng &r) { brief_fresh(r), nt_handles(), heath_linked(r, IC_SELF + 0x44, 0x1310f90, 0, 0), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = ic_p(AU_A), arena<U>(0x60)[2] = r.next(), *arena<U>(AU_A + 0x80) = (U)r.range(-1, 6), ic_self(0x9c) = ic_p(AU_B), ic_self(0x64) = wordy_any(), apt_byte(r, IC_SELF + 0x2c, 1); }
static U __thiscall ash_point(U *self, U a, U b, U c) { return h6_note<0x48e800>((U)(uintptr_t)self, a, b, c), self[0x74 / 4] = wordy_any(), (U)(uintptr_t)self; }
static void ash_way(Rng &r) { brief_fresh(r), nt_handles(), ic_self(0x40) = ic_p(AU_B), ic_self(0x44) = (U)r.range(0, 9); }
// a wall
static void ash_wall(Rng &r) {
    brief_fresh(r), nt_handles(), heath_linked(r, IC_SELF + 0xd4, 0x1306424, brief_thing(4), 0), whin_object(r, 0x130625c, AU_A + 0x80), rpq_table(AU_C, swift_table(2), {AUV(0x20, 7002584, AuAny, AuW, AuW)}), apt_byte(r, BRIEF_THINGS + 0x840, 1);
    if (r.range(0, 9) == 0) *arena<U>(0x0c + (h6_at((void *)(uintptr_t)ic_self(0xd8)))) = 0;
    const bool has_before = r.range(0, 1);
    const U after = (U)r.range(0, 3), first = AU_A, before = AU_A + 0x10, last = AU_A + 0x20;
    const auto joined = [](U one, U two) { *arena<U>(one) = ic_p(two), *arena<U>(two + 4) = ic_p(one); };
    *arena<U>(first + 4) = 0, *arena<U>(last) = 0;
    if (has_before) joined(first, before), joined(before, IC_SELF + 0xe8);
    else joined(first, IC_SELF + 0xe8);
    U place = IC_SELF + 0xe8;
    for (U k = 0; k < after; k++) {
        const U wall = BRIEF_THINGS + k * 0x200;
        *arena<U>(wall + 0xf0) = ic_p(wall), swift_ref(r, wall + 0xd4, 0x14, brief_thing(5 + k), 0, 1 + k), auc_link(wall + 0xd4, AU_D + k * 0x20), rpq_table(wall + 0xd4, WORDY_TABLES + 0x40, {AUV(0, 7001050, AuAny, AuW)}), joined(place, wall + 0xe8), place = wall + 0xe8;
    }
    joined(place, last);
    if (r.range(0, 5) == 0) ic_self(0xe8) = ic_self(0xec) = 0;
    rpv_global(0x10ef72c) = ic_p(AU_B), joined(AU_B, AU_B + 0x10);
}
// a model
static U __cdecl ash_folder() { static const char *const FOLDERS[] = {"C:\\Games\\", "c:/games/", "D:\\", "", "C:\\Games\\RCT3\\x.mms"}; return dev_note(0xc03a80, 1), (U)(uintptr_t)FOLDERS[*arena<U>(AU_T) % 5]; }
static U __thiscall ash_model(U all, U **name) { return h6_note<0x9c5d50>(all), nb_note(0x9c5d50, *name), ic_p(AU_C); }
static void ash_opened(Rng &r) {
    static const char *const PATHS[] = {"C:\\Games\\RCT3\\x.mms", "c:/GAMES\\rct3/y.mms", "x.mms", "C:\\Games\\", ""};
    brief_fresh(r), nt_handles(), heath_linked(r, IC_SELF + 0x4c, 0x1310f90, r.range(0, 3) ? brief_thing(1) : 0, 0), *arena<U>(AU_T) = (U)r.range(0, 4), *arena<U>(0x60) = ic_p(AU_T + 0x40), *arena<U>(AU_T + 0x40) = wordy_text(PATHS[r.range(0, 4)]), gorse_loose(*arena<U>(AU_T + 0x40), r);
    ic_self(4) = ic_p(AU_A), ic_self(0x64) = r.range(0, 1) ? ic_p(AU_B) : 0, ic_self(0x60) = r.range(0, 1) ? ic_p(AU_C + 0x100) : 0, rpq_table(AU_C + 0x100, swift_table(0), {AUV(0, 7002585, AuAny, AuW, AuW)}), ic_self(0x44) = ic_p(AU_D), apt_byte(r, IC_SELF + 0x6c, 1), *arena<U>(AU_C + 0xcc) = r.range(0, 3) ? r.next() : 0;
}
// smoke
static U __thiscall ash_puffs(U *all, U many) { return h6_note<0x5501e0>((U)(uintptr_t)all, many), all[0] = ic_p(AU_B), all[1] = many, dev_next(); }
template <U AT, U IS> static U __thiscall ash_row(U *all, U many) { return h6_note<AT>((U)(uintptr_t)all, many), all[0] = ic_p(IS), all[1] = many, dev_next(); }
static void ash_smoke(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), nt_handles(), a[0] = r.range(0, 1) ? ic_p(AU_A) : 0, a[1] = r.next(), a[2] = r.next(), rpv_global(0x12f52cc) = ic_p(AU_A + 0x40), rpv_global(0x12f5258) = r.next(), rpv_global(0x10ee888) = (U)r.range(0, 3), rpv_global(0x130ac18) = 0, broom_kind(0x10e00, (U)(r.range(0, 5) != 0), 1, 1);
    for (U at : {(U)AU_A, (U)(AU_A + 0x40)}) rpq_table(at, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), *arena<U>(at + 4) = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0);
    for (U k = 0; k < 3; k++) swift_ref(r, AU_B + k * 0x14, 0x14, 0, 0, k);
    for (U k = 0; k < 3; k++) auc_link(AU_B + k * 0x14, AU_D + k * 0x20), rpq_table(AU_B + k * 0x14, WORDY_TABLES + 0x40, {AUV(0, 7001050, AuAny, AuW)});
}
static void ash_set(Rng &r) {
    brief_fresh(r), rpv_global(0x130646c) = 0, rpv_global(0x130647c) = 1, swift_ref(r, AU_A + 0x74, 0x14, r.range(0, 9) ? brief_thing(0) : 0, r.range(0, 3) ? 0 : 1, 0), rpq_table(AU_A, swift_table(0), {AUV(0x30, 7002586, AuUpTo<7>, AuW)}), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = ic_p(BRIGHT_OUT);
    apt_set(AU_A + 0xd0, (uint8_t)r.range(0, 6)), apt_set(AU_A + 0xd1, (uint8_t)r.range(0, 6)), apt_set(AU_A + 0x8d, (uint8_t)r.range(0, 5));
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
            {0x473f30, ash_pictures, nothing, wordy_texts({all_there, known, AUC(a63450, AuAt<AU_D>), {0x471180, (void *)ash_hidden}, {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, AU(7bb530, AuAny, AuW, AuW, AuW, AuW), AU(471370, AuAny, AuW), {0x61e450, (void *)&rpv_new<0x61e450, 0x12f5798, 0x58, U, U, U>}, AU(4737b0, AuAny, AuW), AU(61ffe0, AuAny, AuW, AuW)}), {0x13429a8, 0x1306cd0, 0x12f5798, 0x13d2ebc}, 3000},
            {0x66b360, ash_tracks, nothing, wordy_texts({room, {0x4040f0, (void *)elm_text_found}, ref_gone, {0xa1f810, (void *)ash_tutorial}, AU(6a0b20, AuAny, AuW, AuW), AU(6a0560, AuAny, AuW), AU(6a0040, AuAny, AuW, AuW), {0x66ac40, (void *)&broom_writes<0x66ac40>}, AU(66a580, AuYes, AuW)}), {0x1342708}, 3000},
            {0x618c70, ash_marks, answers, wordy_texts({all_there, array, AU(617740, AuFirst, AuW), {0x41c740, (void *)elm_own_name}, {0x6af7e0, (void *)moor_box}, {0x6173b0, (void *)&ash_filled<0x6173b0>}}), {0x12f5778, 0x12f5764, 0x12f5754, 0x12f576c, 0x12f575c, 0x12f5768, 0x12f5758, 0x12f5760}, 1000},
            {0xab45d0, ash_tunnel, given, {all_there, known, handle, gone, {0xa9a440, (void *)&auc_assigned<0xa9a440>}, {0xa85410, (void *)ash_looked}, AU(ac3e30, AuFirst, AuW), AU(ac2bc0, AuAny, AuW, AuW), AU(ac2c50, AuAny, AuW), {0x84cae0, (void *)&ash_seen<0x84cae0, 0x40>}, AU(a96e10, AuAny, AuW), AU(a7d3a0, AuFirst, AuW, AuW, AuW, AuW), AU(a7d8a0, AuAny, AuW, AuW), {0x843d60, (void *)ash_lands}}, {0x1310f90, 0x12f4b34, 0x13ce3f8, 0x13ce3dc}, 5000},
            {0xc6c590, ash_window, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]); }, wordy_texts({all_there, {0xc69e20, (void *)ash_frame}, {0xc65f20, (void *)&ash_titled<0xc65f20, U>}, AU(c6a720, AuFirst, AuW, AuW, AuW), {0xc66d30, (void *)ash_filler}, {0xc69ab0, (void *)ash_bar}, AU(c674e0, AuAny, AuW), AU(c67710, AuAny, AuW, AuW), AU(c69f00, AuAny, AuW, AuW)}), {}, 2000},
            {0xa0f190, ash_pieces, nothing, {AU(cd6480, AuAny, AuW), {0xbec340, (void *)&ash_buffer<0xbec340, AU_B>}, {0xbffb60, (void *)ash_indices}, {0xbe8fe0, (void *)ash_mesh}, {0xcd1450, (void *)ash_points}, AU(cd0490, AuAny, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x13d0e34}, 5000},
            {0x6fc5d0, ash_menu, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, wordy_texts({all_there, AU(6f5f30, AuAny, AuW, AuW), {0x6c3be0, (void *)ash_styles}, {0x53b850, (void *)&broom_writes<0x53b850>}, {0xbce970, (void *)yew_same}}), {}, 5000},
            {0xb47040, ash_job, given_two, {all_there, handle, no_handle, let_go, gone, AU(b46530, AuAny, AuW), {0xb3a6d0, (void *)ash_reference}, {0xb37d60, (void *)&auc_assigned<0xb37d60>}, AU(b7cd30, AuFirst, AuW, AuW, AuW, AuW), AU(b7aa10, AuAny, AuW, AuW), AU(b7bc40, AuAny, AuW), AU(b7a480, AuAny, AuW)}, {0x13d0058, 0x13d0084, 0x13d0138}, 10000},
            {0xa33350, ash_section, given_three, wordy_texts({all_there, known, handle, let_go, gone, {0xa30900, (void *)&auc_assigned<0xa30900>}, {0xa32c00, (void *)ash_turns}, {0x671ab0, (void *)ash_turn}}), {0x1310f90}, 3000},
            {0x490880, ash_way, answers, wordy_texts(with(joins, {all_there, handle, gone, number, {0x48e800, (void *)ash_point}, {0x490420, (void *)&yew_grown<0x490420>}, {0x48f5c0, (void *)&auc_assigned<0x48f5c0>}})), {}, 1000},
            {0x72d2d0, ash_wall, nothing, {all_there, known, handle, no_handle, let_go, {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, AU(71bfe0, AuAny, AuW, AuB, AuB), AU(7366d0, AuAny, AuW, AuW), {0x7372c0, (void *)&ash_seen<0x7372c0, 0>}}, {0x130625c, 0x1306424, 0x10ef72c}, 5000},
            {0x9c0e10, ash_opened, given, wordy_texts({all_there, room, handle, let_go, AU(6b0990, AuAny, AuW), AU(9bb8e0, AuAny, AuW, AuW), AU(9bb9f0, AuAny, AuW, AuW), AU(9bce00, AuAny, AuW), AU(9bfc80, AuAny, AuW), {0xc03a80, (void *)ash_folder}, {0xdde005, (void *)rpn_small}, AUC(9c5560, AuAny), {0x9c5d50, (void *)ash_model}, AU(9c6b40, AuAny, AuW, AuW), AU(9be5e0, AuFirst, AuW, AuW, AuW), AU(9be910, AuAny, AuW, AuW), AU(9c08b0, AuAny, AuW, AuW, AuW), AU(9c7a10, AuAny, AuW, AuW), AU(9af1b0, AuAny, AuW, AuW), AU(9ac930, AuAny, AuW), AU(9d4e40, AuAny, AuW, AuW), AU(9d4e50, AuAny, AuW, AuW, AuW), AU(9bcf80, AuAny, AuW, AuW), AU(9bd0a0, AuAny, AuW, AuW), AU(6a8380, AuAny, AuW, AuW), AU(9be500, AuAny, AuW)}), {0x1310f90}, 5000},
            {0x550470, ash_smoke, answers_three, with(makers, {all_there, no_handle, let_go, AU(800a80, AuFirst, AuW, AuW, AuW, AuW), {0x5501e0, (void *)ash_puffs}, {0x423de0, (void *)&ash_row<0x423de0, AU_C>}, {0x417c20, (void *)&ash_row<0x417c20, AU_C + 0x40>}, {0x8088c0, (void *)rpk_field}, {0x8087e0, (void *)rpk_put}, AU(423ba0, AuAny, AuW)}), {0x12f52cc, 0x12f5258, 0x10ee888, 0x130ac18}, 3000},
            {0x71ec30, ash_set, pair_of, {AU(71df50, AuMaybe<AU_B>, AuW), AU(738270, AuAny, AuW, AuW)}, {0x130646c, 0x130647c}, 5000},
        });
    }
#endif
