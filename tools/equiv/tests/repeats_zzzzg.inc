// Thirty more functions that ask what a thing refers to: rows of windows, rides read from files and others (forever/src/rewrite/repeats_zzzzg.cpp).
#if EQUIV_PART == 1
template <U AT, class... A> static U **__thiscall gorse_says(U self, U **to, A... a) { return h6_note<AT>(self, (U)a...), *to = (U *)(uintptr_t)wordy_any(), to; }
template <U AT> static U __thiscall gorse_refers(U *slot, const U *ref) { return h6_note<AT>((U)(uintptr_t)slot, ref[0]), dev_note(AT, h6_at((void *)(uintptr_t)ref[1])), dev_note(AT, ref[4] == (U)(uintptr_t)ref), dev_next(); }
static void gorse_list(U at) { *arena<U>(at) = ic_p(at + 0x10), *arena<U>(at + 4) = 0, *arena<U>(at + 0x10) = 0, *arena<U>(at + 0x14) = ic_p(at); }
static U __thiscall gorse_asks(U box, U *message, U *title, U over, U buttons, U *start, U how) { return h6_note<0x6a6ac0>(box, over, buttons, how), nb_note(0x6a6ac0, message), nb_note(0x6a6ac1, title), nb_note(0x6a6ac2, start), --message[0], --title[0], --start[0], dev_next(); }

static void __stdcall gorse_array(U all, U many, U size, U make) { for (U v : {all, many, size, make}) dev_note(0x402b90, v); }
static U __thiscall gorse_kinds(U self, const uint16_t *kinds) { dev_note(0x4152a0, self); for (U k = 0; k < 17; k++) dev_note(0x4152a0, kinds[k]); return dev_next(); }
static void gorse_attributes(Rng &r) { brief_fresh(r), rpv_global(0x12f55a8) = r.next(); }
static U *__thiscall gorse_opened(U *file, U **path) { return nb_note(0x809430, *path), file[0] = ic_p(AU_A), file[1] = dev_next() % 3 - 1, file[4] = dev_next() % 9, file; }
static void __fastcall gorse_closed(U *file) { for (U k : {0u, 1u, 4u}) dev_note(0x809410, file[k]); }
static U __fastcall gorse_header(U *file, U how, U a, U b, U c) { return dev_note(0x801fe0, file[1]), dev_note(0x801fe0, how & 0xff), dev_note(0x801fe0, a), dev_note(0x801fe0, b), dev_note(0x801fe0, c), dev_next() % 3 ? 2 : dev_next() % 4; }
static U *__thiscall gorse_things(U *all, U *file, const char *name) { return ra_letters(0x801a00, name), dev_note(0x801a00, file[0]), all[0] = dev_next(), all; }
static U __thiscall gorse_thing(U *all, U **file, const char *name) { return ra_letters(0x801ae0, name), dev_note(0x801ae0, all[0]), dev_note(0x801ae0, (*file)[0]), dev_next() % 5 ? ic_p(AU_B) : 0; }
static void gorse_loose(U text, Rng &r) { if (r.range(0, 1)) { U *const t = (U *)(uintptr_t)text; t[2] = t[1]; } }
static void gorse_read(Rng &r) { brief_fresh(r), *arena<U>(BRIGHT_OUT) = wordy_any(), *arena<U>(BRIGHT_OUT + 4) = wordy_text(r.range(0, 1) ? "Header" : "", true), gorse_loose(*arena<U>(BRIGHT_OUT + 4), r); }
static U __stdcall gorse_on_way(U a, U b, U c, U d) { for (U v : {a, b, c, d}) dev_note(0x59a1e0, v); return (dev_next() & ~0xffu) | (dev_next() % 4 == 0); }
static void gorse_stops(Rng &r) {
    static const U STATES[] = {0xa, 0x34, 0x34, 0xc, 0x10};
    brief_fresh(r), due_of(r, IC_SELF, 0x12f5638, 0, 0xec, 0, true), ic_self(0x60) = STATES[r.range(0, 4)], *arena<U>(0x60) = ic_p(AU_C), *arena<U>(BRIEF_THINGS + 0x14c) = ic_p(AU_A), *arena<U>(AU_B + 0x150) = (U)r.range(-1, 5), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002402, AuAny, AuW, AuW)});
}
static void gorse_sky(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x1341354, 0, 0x54, 0, true), arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(AU_A) : 0, arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(AU_B) : 0;
    if (r.range(0, 1)) *arena<U>(AU_B + 0x48) = 0;
    if (r.range(0, 1)) *arena<U>(BRIEF_THINGS + 0x94) = 0;
    rpq_table(AU_B + 0x40, swift_table(0), {AUV(0, 7002403, AuAny, AuW, AuIn<6>)}), rpq_table(IC_SELF + 4, swift_table(1), {AUV(0, 7002404, AuAny, AuW, AuIn<6>)});
}
static void gorse_row(Rng &r, U made) { brief_fresh(r), nt_handles(), rpv_global(made) = (U)r.range(0, 7); for (U k = 1; k < 4; k++) rpv_global(made - k * 4) = r.next(); arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), arena<U>(0x60)[2] = ic_p(AU_C); }
static void gorse_folder(Rng &r) { static const char *const NAMES[] = {"Rock 'n' Roll", "", " ", "Spooky", "It's", "a b c"}; brief_fresh(r), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = wordy_text(NAMES[r.range(0, 5)]); }
static void gorse_shape(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce3d8, 0, 0x174, 0, true), ic_self(0x120) = (U)(r.range(0, 9) == 0), rpv_global(0x13cdfe4) = ic_p(AU_C), apt_byte(r, AU_C + 0x2c, 1); }
static void gorse_places(Rng &r, U id, U all, U many, int free) { brief_fresh(r), nt_handles(), rpv_global(id) = 0, ic_self(all) = ic_p(AU_A), *arena<U>(0x60) = ic_p(AU_C); for (U k = 0; k <= many; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, r.range(0, free) ? brief_thing(k % 3) : 0, 0, k); }
static void gorse_herd(Rng &r) { const U many = (U)r.range(0, 4); gorse_places(r, 0x13ce714, 0xb0, many, 5), ic_self(0xb4) = many; }
static void gorse_line(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce968, 0, 0x12c, 0), ic_self(0x114) = (U)r.range(0, 5), apt_byte(r, BRIEF_THINGS + 0xfe, 1), rpq_table(BRIEF_THINGS + 0xb8, swift_table(0), {{0, (void *)&gorse_says<0x7002405>}}); }
static U **__thiscall gorse_with(U **text, U **to, U **more) {   // (texts in bytes)
    re_note_bytes(0x7fbff0, *text), re_note_bytes(0x7fbff1, *more), *to = (U *)(uintptr_t)wordy_text(re_one_of(RE_WORDS), true);
    if (dev_next() % 2) (*to)[2] = (*to)[1];
    return to;
}
static U __cdecl gorse_first(const char *path, U to) { return ra_letters(0xde0c48, path), dev_note(0xde0c48, to), dev_next(); }
static void gorse_search(Rng &r) { brief_fresh(r); for (U k = 0; k < 2; k++) arena<U>(0x60)[k] = ic_p(BRIGHT_OUT + k * 4), *arena<U>(BRIGHT_OUT + k * 4) = wordy_text(re_one_of(RE_WORDS), true); }
static void gorse_path(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce968, 0, 0xb4, 0), rpq_table(BRIEF_THINGS + 0xb8, swift_table(0), {{0, (void *)&gorse_says<0x7002406>}}); }
static void __fastcall gorse_group(U window, U how, U **name) { dev_note(0x61b7a0, window), dev_note(0x61b7a0, how), nb_note(0x61b7a0, *name); }
static void gorse_window(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.range(0, 2) ? ((U *)(uintptr_t)wordy_any())[3] : 0, arena<U>(0x60)[2] = r.next(); }
template <U AT, class... A> static U __thiscall gorse_titled(U room, U none, U **title, A... a) { return h6_note<AT>(room, none, (U)a...), nb_note(AT, *title), room; }
static U __thiscall gorse_style(U room, U none, U **title, U how, U holder, U is_style) { return h6_note<0x7199a0>(room, none, how, holder, is_style & 0xff), nb_note(0x7199a0, *title), room; }
static void gorse_choice(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A + 0xb4) = wordy_any(), ic_self(0x18) = ic_p(AU_D), gorse_list(AU_D), rpv_global(0x13ce404) = r.next(); }
static U __thiscall gorse_asked(U self, U *asked) { return dev_note(0x87f320, self), dev_note(0x87f320, asked[0]), dev_note(0x87f320, asked[1]), dev_note(0x87f320, asked[2]), asked[2] = dev_next(); }
static void gorse_design(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130b5c8) = 0, swift_ref(r, AU_A, 0xa8, brief_thing(0), 0, 0), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.range(0, 4) ? ic_p(AU_A) : 0, arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)r.range(0, 1), rpq_table(IC_SELF, swift_table(0), {AUV(0x120, 7002407, AuAny, AuW)});
}
static U *__thiscall gorse_car(U *ref, U what) { dev_note(0x82e160, what); for (U k = 0; k < 7; k++) ref[k] = dev_next(); return ref; }
static U *__thiscall gorse_seat(U self, U *to, U which) { h6_note<0x7002408>(self, which); for (U k = 0; k < 16; k++) to[k] = dev_next(); return to; }
static void gorse_seats(Rng &r) { brief_fresh(r), nt_handles(), *arena<U>(0x60) = r.range(0, 3) ? ic_p(AU_B) : 0, ic_self(0x190) = (U)r.range(-2, 6), ic_self(0x84) = ic_p(AU_A), auc_link(IC_SELF + 0x174, 0x100), rpq_table(AU_A + 8, swift_table(0), {{8, (void *)gorse_seat}}), rpq_table(IC_SELF + 0x174, swift_table(1), {AUV(0, 7002409, AuAny, AuW)}); }
static void *__cdecl gorse_frames(U size) { return size == 0xf0 && !(*arena<U>(0x34))++ && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static U __thiscall gorse_framed(U *room, U **title, U inside, const U *none, U how, U much, U a, U colour, U b) { return h6_note<0xc699c0>((U)(uintptr_t)room, inside, none[0], none[1], how, much, a, colour, b), nb_note(0xc699c0, *title), room[0] = ic_p(swift_table(1)), (U)(uintptr_t)room; }
static void gorse_editor(Rng &r) { brief_fresh(r), *arena<U>(0x34) = 0, apt_set(IC_SELF + 0xf0, (uint8_t)(r.range(0, 4) ? r.range(1, 255) : 0)), ic_self(0xe8) = ic_p(AU_A), rpq_table(AU_A, swift_table(1), {AUV(0xbc, 7002410, AuAny, AuW, AuW)}), rpq_table(IC_SELF, swift_table(0), {AUV(0xbc, 7002411, AuAny, AuW, AuW)}); }
static void *__cdecl gorse_ways(U size) { return size == 0x24 && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static U __thiscall gorse_land(U room, U a, U b, U c) { return h6_note<0x8d63a0>(room, a, b, c), rpv_global(0x1311650) = ic_p(AU_A), room; }
static void __fastcall gorse_tried(U *all) { dev_note(0xb9cd60, 1), all[0] = dev_next(); }
static void __thiscall gorse_cell(U all, U x, U y, U *asked) { h6_note<0xb758e0>(all, x, y, asked[0], asked[0x41], asked[0x42]), asked[0x42] = dev_next() % 5 ? dev_next() % 3 - 2 : 1; }
static void gorse_ends(U at, const U *list) { for (U v : {(U)(list[0] == (U)(uintptr_t)(list + 3)), list[1], list[2], list[3], (U)(list[4] == (U)(uintptr_t)list), list[5]}) dev_note(at, v); }
static void __thiscall gorse_found(U *list, U x, U y) { gorse_ends(0xb9d130, list), dev_note(0xb9d130, x), dev_note(0xb9d130, y); }
static void __fastcall gorse_none_found(U *list) { gorse_ends(0xb9d0d0, list); }
static void __thiscall gorse_fence(U self, const U *all, const U *list, U a, U b, U c, U d, U e) { h6_note<0xb9d240>(self, all[0], a, b, c, d, e), gorse_ends(0xb9d240, list); }
static U __thiscall gorse_way(U ways, U x, U y, U *all) { return h6_note<0x48c620>(ways, x, y, all[0], all[0x10a], all[0x10b]), all[0] = dev_next(); }
static void gorse_fences(Rng &r) {
    brief_fresh(r), rpv_global(0x1311650) = r.range(0, 3) ? ic_p(AU_A) : 0, rpv_global(0x13ceee8) = r.next(), rpv_global(0x12f4634) = r.range(0, 2) ? r.next() | 1 : 0, *arena<U>(AU_A + 0x54) = ic_p(AU_B), *arena<uint8_t>(AU_B + 4) = (uint8_t)r.range(1, 5), *arena<U>(AU_B + 0x24) = ic_p(AU_C), ic_self(0x64) = 5, ic_self(0x6c) = ic_p(AU_D);
    for (U k = 0; k < 2; k++) arena<U>(0x60)[k] = (U)r.range(0, 2), arena<U>(0x60)[k + 2] = (U)r.range(0, 9) ? (U)r.range(1, 4) : 0;
    arena<U>(0x60)[4] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 25; k++) if (r.range(0, 3)) *arena<uint8_t>(AU_D + k * 0x18 + 0x14) &= 0xf0;
}
static U __fastcall gorse_file(U **path, U **kind) { return nb_note(0x803040, *path), re_note_bytes(0x803040, *kind), dev_next() % 7 ? ic_p(AU_A) : 0; }
static U __thiscall gorse_looks(U **text, const char *what, U from) { return nb_note(0xbd0960, *text), ra_letters(0xbd0960, what), dev_note(0xbd0960, from), dev_next() % 3 ? ~0u : dev_next() % 5; }
static void gorse_shown(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5564) = 0, rpv_global(0x12f55bc) = 1, ic_self(0x184) = ic_p(AU_C), *arena<U>(AU_B + 0xc) = wordy_any(), steady_family(AU_A, 0, r.range(0, 3) != 0), *arena<U>(AU_A + 0x44) = r.range(0, 3) ? ic_p(AU_A + 0x60) : 0;
    rpq_table(AU_A, swift_table(0), {{4, (void *)rsr_class}, AUV(0, 7002412, AuAny, AuW, AuW)}), rpq_table(AU_A + 0x30, swift_table(1), {AUV(0, 7002413, AuAny, AuW, AuW)});
}
static void gorse_person(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x1309020, 0, 0x20, 0), auc_link(IC_SELF + 0xc, 0x100), apt_byte(r, IC_SELF + 8, 5), rpv_global(0x12f503c) = r.range(0, 1) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(0), {AUV(0x20, 7002414, AuAny, AuW)}), rpq_table(IC_SELF + 0xc, swift_table(1), {AUV(0, 7002415, AuAny, AuW)});
}
static void gorse_heading(Rng &r) { brief_fresh(r), au_floats(r, IC_SELF + 0x3ac, IC_SELF + 0x3b4, 9), arena<U>(0x60)[0] = ic_p(AU_A), *arena<float>(0x64) = r.range(0, 3) ? r.real(-4, 4) : r.range(0, 3) ? 0.0f : NAN; }
static void gorse_name(Rng &r) {
    static const char *const NAMES[] = {"Rock", "Rocc", "RocC", "RoCk", "Rick", "", "Rocky"};
    brief_fresh(r), nt_handles(), rpv_global(0x12f4b34) = 0, swift_ref(r, IC_SELF, 0x1c, r.range(0, 7) ? 0 : brief_thing(0)), ic_self(4) = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_text(NAMES[r.range(0, 6)]), *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A + 0xbc) = r.range(0, 7) ? 3 : (U)r.range(0, 5), *arena<U>(AU_A + 0xb8) = r.range(0, 1) ? wordy_text(NAMES[r.range(0, 6)]) : *arena<U>(BRIGHT_OUT);
}
template <U AT> static U __thiscall gorse_kept(U library, U **name, U **file) { return dev_note(AT, library), re_note_bytes(AT, *name), re_note_bytes(AT, *file), dev_next() % 4 ? 1 : dev_next() % 3; }
static void gorse_textures(Rng &r) {
    brief_fresh(r), ic_self(0xcc) = ic_p(AU_A), ic_self(0xb8) = wordy_any(), *arena<U>(AU_A + 0x64) = r.range(0, 2) ? ic_p(AU_T) : 0, due_letters(AU_T, "Wood"), *arena<U>(AU_A + 0x50) = (U)r.range(-1, 2), *arena<U>(AU_A + 0x54) = ic_p(AU_B), *arena<U>(AU_B) = r.range(0, 7) ? ic_p(AU_C) : 0, *arena<U>(AU_C + 0x14) = (U)r.range(0, 5), *arena<U>(AU_C + 0x18) = ic_p(AU_D), rpv_global(0x10ffa14) = r.next();
    for (U k = 0; k < 5; k++) *arena<U>(AU_D + k * 4) = ic_p(AU_D + 0x40 + k * 0x20), *arena<U>(AU_D + 0x40 + k * 0x20) = (U)r.range(0, 4), *arena<U>(AU_D + 0x54 + k * 0x20) = r.range(0, 4) ? ic_p(AU_C + 0x40 + k * 8) : 0, *arena<U>(AU_C + 0x84 + k * 8) = (U)r.range(-1, 4);
}
static void gorse_rest(Rng &r) {
    static const char *const WORDS[] = {"one", "", "a", "Two"};
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = ic_p(AU_A), arena<U>(0x60)[2] = (U)r.range(0, 4), arena<U>(0x60)[3] = (U)(r.range(0, 7) ? r.range(0, 1) : r.range(-1, 2)), *arena<U>(BRIGHT_OUT) = (U)r.range(0, 3), rpv_global(0x12f0154) = wordy_any(), rpv_global(0x12f015c) = wordy_any();
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = r.range(0, 4) ? ic_p(AU_B + k * 0x10) : 0, due_letters(AU_B + k * 0x10, WORDS[r.range(0, 3)]);
}
static U __fastcall gorse_spelt(U **name, U names, U many, U *which, U *its) { re_note_bytes(0xb117e0, *name), dev_note(0xb117e0, names), dev_note(0xb117e0, many), dev_note(0xb117e0, *its), *which = dev_next() % 4; if (dev_next() % 2) *its = dev_next(); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __thiscall gorse_filed(U names, U **name, const U *its) { return h6_note<0xb12260>(names, *its), re_note_bytes(0xb12260, *name), dev_next(); }
static void gorse_spelling(Rng &r) {
    brief_fresh(r), ic_self(0x40) = ic_p(AU_B), ic_self(0x48) = (U)r.range(-1, 4), ic_self(0x54) = ic_p(AU_A), *arena<U>(0x60) = brief_thing(5), rpq_table(BRIEF_THINGS + 0xa00, swift_table(0), {AUV(0, 7002416, AuAny, AuW, AuW)});
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 4) = brief_thing(k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {}), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x48) = r.range(0, 2) ? ic_p(AU_C + k * 4) : 0, *arena<U>(AU_B + k * 0x1c + 8) = ic_p(AU_D + k * 4);
}
static U __thiscall gorse_picked(U all, U self, uint8_t *is_other) { return h6_note<0x71b500>(all, self, *is_other), *is_other = *arena<uint8_t>(0x64), *arena<U>(0x60); }
static void gorse_ghost(Rng &r) {
    static const uint8_t TOOLS[] = {2, 5, 0, 3};
    brief_fresh(r), nt_handles();
    const bool is_shown = r.range(0, 2) != 0;
    rpv_global(0x130b5c8) = 0, swift_ref(r, IC_SELF, 0xbc, is_shown ? brief_thing(0) : 0), auc_link(IC_SELF + 0xa8, 0x100), auc_link(AU_B + 0xb8, 0x120), arena<U>(0x60)[0] = is_shown || r.range(0, 4) ? ic_p(AU_A) : 0, arena<U>(0x60)[1] = (U)r.range(0, 1);
    apt_set(IC_SELF + 0x60, TOOLS[r.range(0, 3)]), ic_self(0xa4) = (U)r.range(0, 9);
    const U tool = *arena<uint8_t>(IC_SELF + 0x60), off = r.range(0, 1) ? (U)r.range(0, 7) : 9;
    *arena<U>(BRIEF_THINGS + 0x9c) = *arena<U>(AU_A + 0xcc) + (off == 0), *arena<U>(BRIEF_THINGS + 0xac) = arena<U>(0x60)[1] ^ (U)(off == 1), *arena<U>(BRIEF_THINGS + 0xa8) = ic_self(0xa4) - (tool == 2 ? 2 : tool == 5 ? 1 : 0) + (off == 2), *arena<U>(BRIEF_THINGS + 0xa0) = *arena<uint8_t>(IC_SELF + 0x88) + (U)(off == 3), *arena<U>(BRIEF_THINGS + 0xa4) = *arena<uint8_t>(IC_SELF + 0x89) + (U)(off == 4);
    rpq_table(IC_SELF + 0xa8, swift_table(0), {AUV(0, 7002417, AuAny, AuW)}), rpq_table(AU_B + 0xb8, swift_table(1), {AUV(0, 7002418, AuAny, AuW)});
}
static void gorse_theme(Rng &r) {
    const bool is_style = r.range(0, 1);
    brief_fresh(r), rpv_global(0x130646c) = 0, rpv_global(0x13063f0) = 1, rpv_global(0x1306254) = r.next(), swift_ref(r, AU_A, 0x14, r.range(0, 6) ? brief_thing(0) : 0, r.range(0, 9) ? !is_style : is_style, 0), *arena<U>(BRIEF_THINGS + 0xc0) = wordy_any(), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)is_style, ic_self(0x13c) = ic_p(AU_D), gorse_list(AU_D);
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
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)keen_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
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
        au_tests({
            {0x5bab50, gorse_attributes, sixteen, {{0x402b90, (void *)gorse_array}, {0x4152a0, (void *)gorse_kinds}}, {0x12f55a8}, 1000},
            {0x803040, gorse_read, read_two, wordy_texts({{0x809430, (void *)gorse_opened}, {0x809410, (void *)gorse_closed}, {0x801fe0, (void *)gorse_header}, {0x801a00, (void *)gorse_things}, {0x801ae0, (void *)gorse_thing}, {0x8029a0, (void *)&re_struct_gone<0x8029a0>}, AU(be5360, AuAny, AuW), known, called, ref_gone, puts, AU(6a5e20, AuAt<AU_D>, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)gorse_asks}}), {}, 3000},
            {0x566cd0, gorse_stops, given, {{0x59a1e0, (void *)gorse_on_way}, AU(564420, AuAt<AU_B>, AuW), AU(5c0120, AuUpTo<9999>, AuW)}, {0x12f5638}, 5000},
            {0x98e9a0, gorse_sky, given_two, {handle, unlinked, {0x98bc00, (void *)&reed_kept_same<0x98bc00>}, AUC(a63450, AuAt<AU_B>), AU(98bc80, AuAny, AuW), AU(cdb7b0, AuAny, AuW, AuW, AuW)}, {0x1341354, 0x13429a8}, 3000},
            {0x4b8e10, [](Rng &r) { gorse_row(r, 0x12f4ba0), arena<U>(0x60)[1] = r.next(); }, row_of, wordy_texts(rows), {0x12f4ba0, 0x12f4b9c, 0x12f4b98, 0x12f4b94}, 1000},
            {0x687ab0, gorse_folder, pair_of, wordy_texts({{0x410c90, (void *)flax_words}, is_there, ref_gone, narrow, room}), {}, 5000},
            {0x6dca90, [](Rng &r) { brief_fresh(r); }, writes, wordy_texts({{0x6dc920, (void *)&gorse_says<0x6dc920>}, room, money}), {}, 2000},
            {0xaaf4e0, gorse_shape, nothing, {AU(abdec0, AuAny, AuW, AuW, AuW, AuW)}, {0x13ce3d8, 0x13cdfe4}, 10000},
            {0xb73cf0, gorse_herd, given, {handle, let_go, AU(b730d0, AuAny, AuW, AuW), {0xb153b0, (void *)&reed_kept_same<0xb153b0>}}, {0x13ce714}, 3000},
            {0xb7fd50, gorse_line, writes, wordy_texts(with(joins, {called, ref_gone, {0x4420e0, (void *)reed_in_words}, {0xb37860, (void *)&gorse_says<0xb37860>}, {0xb37f70, (void *)&gorse_says<0xb37f70, U, U, U>}})), {0x13ce968}, 3000},
            {0xc575d0, gorse_search, answers_two, wordy_texts({{0x7fbff0, (void *)gorse_with}, {0xde0c48, (void *)gorse_first}}), {}, 2000},
            {0xb72be0, gorse_path, writes, wordy_texts(with(joins, {{0xb6fe70, (void *)&gorse_says<0xb6fe70, U>}})), {0x13ce968}, 2000},
            {0x86f3e0, gorse_window, answers_three, wordy_texts({alloc, AU(86f050, AuAny, AuW, AuW, AuW, AuW), AU(814480, AuAny, AuW, AuW, AuW, AuW, AuW), {0x61b7a0, (void *)gorse_group}, {0x6ae070, (void *)rpq_named}, AU(67b3c0, AuAny, AuW, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW)}), {}, 1000},
            {0xac5390, gorse_choice, given, wordy_texts({window_title, child, {0xac4ef0, (void *)&gorse_titled<0xac4ef0, U, U>}}), {0x13ce404}, 1000},
            {0x534970, gorse_design, given_three, {AU(532e30, AuAny, AuW, AuW), AU(557bd0, AuAny, AuW), AU(559af0, AuAny, AuW, AuW), AU(55ac90, AuAny, AuW, AuW), AU(84b150, AuAny, AuW, AuW), AU(860530, AuAny, AuW, AuW), AU(830210, AuAt<AU_B>, AuW), handle, unlinked, {0x530f40, (void *)&gorse_refers<0x530f40>}, AUF(737a70, AuAny, AuW, AuW), AU(827eb0, AuAt<AU_C>, AuW), AUC(8839b0, AuAny), {0x87f320, (void *)gorse_asked}, AU(737ce0, AuAny, AuW, AuW), AU(5590a0, AuAny, AuW, AuW), AU(559140, AuAny, AuW, AuW)}, {0x130b5c8}, 5000},
            {0x830380, gorse_seats, given, {{0x82e160, (void *)gorse_car}, AU(82e010, AuAny, AuW, AuIn<7>), gone, let_go, no_handle}, {}, 3000},
            {0xcab9c0, gorse_editor, nothing, wordy_texts({{0xbcdfc0, (void *)gorse_frames}, AU(c63700, AuAny, AuW), {0xc699c0, (void *)gorse_framed}}), {}, 1000},
            {0xb9dae0, gorse_fences, given_five, {{0xbcdfc0, (void *)gorse_ways}, {0x8d63a0, (void *)gorse_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), known, {0xb9cd60, (void *)gorse_tried}, {0xb9cde0, (void *)&re_struct_gone<0xb9cde0>}, {0xb9d0d0, (void *)gorse_none_found}, {0xb758e0, (void *)gorse_cell}, AU(48a400, AuAny, AuW), AU(48c7f0, AuSign, AuW, AuW, AuW, AuIn<2>, AuIn<2>), AU(b9d990, AuNo, AuW, AuW, AuW), AU(8bcf80, AuAny, AuW, AuW, AuW, AuOut<1>, AuOut<1>), {0x48c620, (void *)gorse_way}, {0xb9d130, (void *)gorse_found}, {0xb9d240, (void *)gorse_fence}}, {0x1311650, 0x13ceee8, 0x12f4634}, 5000},
            {0x66db80, gorse_shown, nothing, wordy_texts({AU(66a770, AuMaybe<AU_B>, AuW), AU(66a580, AuNo, AuW), {0x803040, (void *)gorse_file}, AU(66d5c0, AuAny, AuW, AuW), {0xbd0960, (void *)gorse_looks}, AU(6787b0, AuAny, AuW, AuW), shows, hides}), {0x12f5564, 0x12f55bc}, 5000},
            {0x410180, gorse_person, given, {alloc, AU(7afad0, AuMaybe<AU_B>, AuW, AuW), AU(503f60, AuAny, AuW, AuW, AuW, AuW, AuW), let_go, no_handle}, {0x1309020, 0x12f503c}, 3000},
            {0x7c58a0, gorse_heading, given_two, {along, turned}, {}, 5000},
            {0xa3ee80, gorse_name, given, wordy_texts({{0x40f6e0, (void *)feels_of}, {0x4aa760, (void *)&reed_kept_same<0x4aa760>}, unlinked}), {0x12f4b34}, 5000},
            {0x881900, gorse_textures, nothing, wordy_texts({narrow, no_bytes, AUC(496040, AuAny), {0x496aa0, (void *)&gorse_kept<0x496aa0>}, {0x496a60, (void *)&gorse_kept<0x496a60>}, AUC(cec500, AuAny), AU(cec0c0, AuAny, AuW, AuW), AU(40be10, AuAny, AuW, AuW), AU(ceb140, AuAny, AuW, AuW, AuW), AUC(85bc70, AuAny), AU(85aca0, AuAny, AuW, AuW)}), {0x10ffa14}, 5000},
            {0x479d30, gorse_rest, answers_four, wordy_texts(with(joins, {room, {0xbd0810, (void *)due_part}})), {0x12f0154, 0x12f015c}, 3000},
            {0xb12590, gorse_spelling, given, wordy_texts({narrow, {0xb10f80, (void *)&gorse_says<0xb10f80>}, {0xb117e0, (void *)gorse_spelt}, {0xb12260, (void *)gorse_filed}, AUF(8057d0, AuAny, AuW, AuW), AU(cd5260, AuUpTo<3>, AuW, AuW, AuW)}), {}, 5000},
            {0x72cbb0, gorse_ghost, nothing, {paths, {0x71b500, (void *)gorse_picked}, known, AU(72caf0, AuAny, AuW), AU(71ba90, AuMaybe<AU_B>, AuW, AuW, AuW, AuB), handle, let_go, AU(82fb30, AuAny, AuW, AuW, AuIn<3>)}, {0x130b5c8}, 5000},
            {0x8b2210, [](Rng &r) { gorse_places(r, 0x130654c, 0x7c, 3, 9); }, says_of, {handle, let_go, {0x771dd0, (void *)&reed_kept_same<0x771dd0>}}, {0x130654c}, 3000},
            {0x719fd0, gorse_theme, given_three, wordy_texts({window_title, child, AU(981700, AuNo, AuW), AUC(440fd0, AuAny), AU(43ffb0, AuNo, AuW, AuW), {0x7199a0, (void *)gorse_style}}), {0x130646c, 0x13063f0, 0x1306254}, 5000},
            {0x4bdb80, [](Rng &r) { gorse_row(r, 0x12f4bf8), arena<U>(0x60)[1] = ic_p(AU_D), *arena<float>(0x6c) = r.range(0, 3) ? r.real(-9, 30) : r.range(0, 1) ? 0.0f : NAN; }, row_with, wordy_texts(rows), {0x12f4bf8, 0x12f4bf4, 0x12f4bf0, 0x12f4bec}, 2000},
            {0xcd7bb0, [](Rng &r) { brief_fresh(r); }, answers, {along}, {}, 500},
        });
    }
#endif
