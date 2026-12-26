// Twenty-one larger functions: a model kept, lists, things made, ended and copied, track pieces, lifts, the weather, sounds, a bar, tabs, lights, codes (forever/src/rewrite/repeats_zzzzzi.cpp).
#if EQUIV_PART == 1
// a model kept in a file
static U __thiscall quince_head(U *head) { return dev_note(0x80a5d0, 0), head[0] = dev_next(), head[1] = dev_next(), dev_next(); }
struct QuinceRef { U words[5]; };
static U __thiscall quince_file(U *const *name, QuinceRef who) { return nb_note(0x804d50, *name), dev_note(0x804d51, who.words[0]), dev_note(0x804d52, who.words[1]), nt_plain_gone(who.words), dev_next(); }
template <U AT> static U __thiscall quince_named(U self, U *const *name) { return h6_note<AT>(self), nb_note(AT, *name), dev_next() % 3 - 1; }
template <U AT> static U __thiscall quince_more(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static void quince_model(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x15000), ic_self(0) = wordy_any(), *arena<U>(0x15040) = wordy_any(), ic_self(4) = ic_p(0x14000), ic_self(0xc) = (U)r.range(0, 3), ic_self(8) = ic_self(0xc) + (U)r.range(0, 1);
    rpq_table(0x15000, swift_table(0), {AUV(0x18, 7002961, AuAny, AuW, AuIn<2>)});
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = wordy_any();
}
// choices
static U __thiscall quince_all(U self, U how) { return h6_note<0x6e9d70>(self, how), rpv_global(0x13060b8) = self, self; }
template <U AT> static U *__thiscall quince_says(U self, U *to) { return dev_note(AT, self), *to = (U)(uintptr_t)re_text(re_one_of(RE_WORDS)), to; }
static void quince_choices(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13060b8) = r.range(0, 1) ? ic_p(AU_B) : 0, ic_self(0x158) = ic_p(0x14000), *arena<U>(0x141c8) = ic_p(0x14200), rpq_table(AU_A, swift_table(0), {{0x28, (void *)&quince_says<7002962>}});
    for (U k = 0; k < 5; k++) *arena<U>(0x14200 + k * 4) = wordy_any();
}
// drops
static U __thiscall quince_picture(U all, U *const *name) { return h6_note<0xbdf160>(all), re_note_bytes(0xbdf161, *name), dev_next(); }
static void quince_drops(Rng &r) { strewn_args(r, 0), rpv_global(0x10ec9e4) = r.next(), rpv_global(0x13d0e04) = r.next(); }
// a herd
static U __thiscall quince_herd(U self, U a, U b, U c, U small) { return h6_note<0xb6a000>(self, a, b, c, small), *(U *)(uintptr_t)self = ic_p(swift_table(2)), self; }
static U __thiscall quince_smallness(U self) { return h6_note<0xb7a600>(self), *arena<float>(0x90) = (const float[]){-1, 0, 0.5f, 1, 2, 100}[dev_next() % 6], ic_p(0x90); }
static void quince_herds(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x13ce968) = 1, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0), swift_ref(r, IC_SELF, 0x104, r.range(0, 4) ? ic_p(0x15000) : 0, 1, 0);
    for (U at : {0xc4u, 0xccu, 0xceu, 0xcfu}) apt_byte(r, IC_SELF + at, 1);
    rpq_table(0x15400, swift_table(2), {AUV(0x38, 7002963, AuAny, AuW, AuW, AuW), AUV(0x3c, 7002964, AuAny, AuW, AuW), AUV(0x44, 7002965, AuAny, AuW, AuW), AUV(0x48, 7002966, AuAny, AuW, AuW)});
}
// where a guest may stand
static U __thiscall quince_design(U self) { return dev_note(7002967, self), *(U *)(uintptr_t)(self + 4); }
static U *__thiscall quince_placed(U piece, U *to) { h6_note<0x5c0720>(piece); for (U k = 0; k < 16; k++) to[k] = dev_next(); return to; }
static void quince_stands(Rng &r) {
    strewn_args(r, 3), nt_handles(), rpv_global(0x12f5608) = 1, rpv_global(0x12f5444) = r.next(), ic_self(4) = r.next(), arena<U>(0x60)[0] = (U)r.range(-1, 9), arena<U>(0x60)[2] = r.range(0, 1) ? ic_p(0x100) : 0, *arena<U>(0x90) = r.range(0, 5) ? ic_p(0x14000 + (U)r.range(0, 3) * 0x200) : 0;
    tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, 2, 0);
    for (U k = 0; k < 4; k++) {
        const U piece = 0x14000 + k * 0x200, design = 0x15000 + k * 0x100;
        *arena<U>(piece) = *arena<U>(0x14000), rpq_table(piece + 0x40, swift_table(1), {{0x94, (void *)&quince_design}}), *arena<U>(piece + 0x44) = ic_p(design), swift_ref(r, piece, 0x16c, k < 3 ? ic_p(piece + 0x200) : 0, 1, k % 3);
        *arena<U>(design + 0x18) = r.range(0, 5) ? r.next() | 0x400000 : r.next(), *arena<U>(design + 0xe4) = (U)r.range(r.range(0, 5) ? 2 : -1, 4), *arena<U>(design + 0xe8) = r.range(0, 5) ? ic_p(0x15800 + k * 0x10) : 0;
        *arena<U>(0x15800 + k * 0x10) = (U)r.range(1, 4), *arena<U>(0x15804 + k * 0x10) = r.next(), apt_byte(r, 0x15808 + k * 0x10, 1);
    }
}
static U __thiscall quince_first(U track) { return h6_note<0x5d4f10>(track), *arena<U>(0x90); }
// a ride ended
static void quince_ride(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1341354) = 1, tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0, 7002968, AuAny, AuW, AuW)}, 2, 0), swift_ref(r, IC_SELF, 0x70, r.range(0, 2) ? ic_p(0x15000) : 0, 1, 0), swift_ref(r, IC_SELF, 0x8c, r.range(0, 1) ? ic_p(0x15000) : 0, 1, 1), quick_link(0x5c, 0), quick_link(0x78, 1), quick_link(0x9c, 2), ic_self(0xa0) = ic_p(0x1c080), *arena<U>(0x1c08c) = 0;
    ic_self(0x4c) = aspen_or_none(r, 0x14004), ic_self(0x54) = aspen_or_none(r, 0x14104), ic_self(0xb0) = wordy_any(), *arena<U>(0x14000) = (U)r.range(0, 5), *arena<U>(0x14100) = (U)r.range(0, 5);
}
// a piece let go
template <U AT> static U __thiscall quince_keeps(U to, const U *from) { return h6_note<AT>(to, from[0], from[1], from[5], from[6] & 0xff), dev_next(); }
static void quince_piece(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x12f565c) = 1, arena<U>(0x60)[0] = ic_p(0x15000), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0), tarn_class<0x10e80>(r, 0x15200, swift_table(1), {}, 2, 0), *arena<U>(0x1511c) = (U)r.range(-2, 2), ic_self(0x40) = ic_p(0x14000);
    const auto either = [&] { return r.range(0, 1) ? ic_p(0x15000) : r.range(0, 1) ? ic_p(0x15200) : 0; };
    swift_ref(r, IC_SELF, 0x5c, either(), 1, 0), swift_ref(r, IC_SELF, 0x78, either(), 1, 1);
    for (U k = 0; k < 3; k++) swift_ref(r, 0x14000 + k * 0x1c, 0x14, either(), 1, k);
}
// a lift
static void quince_lift(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, r.range(0, 2) ? 1 : 5), ic_self(0x21c) = (const U[]){0, 0, 2, 2, 9, 1}[r.range(0, 5)], ic_self(0x220) = (U)r.range(-1, 2), ic_self(0x228) = (U)r.range(0, 4), rpq_table(IC_SELF + 0x40, swift_table(0), {{0x94, (void *)&quince_design}}), ic_self(0x44) = ic_p(0x14000);
    *arena<U>(0x14018) = (r.next() & ~0x400100u) | (U)r.range(0, 1) * 0x400000 | (r.range(0, 4) == 0) * 0x100u, *arena<U>(0x140e4) = (U)r.range(1, 2);
    for (U k = 1; k < 9; k++) *arena<U>(0x1408c + k * 4) = (U)r.range(-1, 2);
    if (*arena<U>(0x14018) & 0x400000 && *arena<U>(0x140e4) != 1) *arena<U>(0x14090) = ic_p(0x14200);
    *arena<U>(0x1408c) = (U)r.range(0, 6);
    for (U k = 0; k < 8; k++) *arena<U>(0x14200 + k * 4) = (U)r.range(-1, 2);
}
// what fits
static U __fastcall quince_fits(U with, U its, U a, U b) { return h6_note<0x85eee0>(with, its, a, b), (dev_next() & ~0xffu) | (dev_next() % 5 == 0); }
static void quince_together(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x130b5c8) = 1, arena<U>(0x60)[0] = (U)r.range(0, 4), apt_byte(r, AU_A + 0x14, 1), apt_byte(r, IC_SELF + 0x68, 0);
    if (r.range(0, 5)) apt_set(IC_SELF + 0x68, (uint8_t)0);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0), tarn_class<0x10e80>(r, 0x15200, swift_table(1), {}, 2, 0), *arena<U>(0x10e98) = 7;
    for (U k = 0; k < 2; k++) *arena<U>(0x1509c + k * 0x200) = ic_p(0x15400 + k * 0x100), *arena<U>(0x15448 + k * 0x100) = (const U[]){0x13, 0x13, 4, 0x22, 5}[r.range(0, 4)];
    if (r.range(0, 5) == 0) *arena<U>(0x1509c) = 0;
    for (U k = 0; k < 4; k++) ic_self(0x6c + k * 4) = r.range(0, 5) ? ic_p(0x15000 + (U)r.range(0, 1) * 0x200) : 0, *arena<U>(0x14000 + k * 0x14 + 4) = ic_p(0x14100 + k * 0x20), *arena<U>(0x1410c + k * 0x20) = ic_p(0x15200), *arena<U>(0x14300 + k * 4) = (U)r.range(0, 3);
    ic_self(0x4c) = ic_p(0x14000), ic_self(0x5c) = ic_p(0x14300), ic_self(0x64) = (U)r.range(0, 4);
}
// the weather
static void quince_weather(Rng &r) {
    static const U NAMES[] = {0x12faf78, 0x12f9c54, 0x12fb2f8, 0x12fe4a4, 0x1303a48, 0x13019cc, 0x12fb49c};
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x90), arena<U>(0x60)[1] = ic_p(0x14000), *arena<U>(0x14010) = r.range(0, 9) ? (U)r.range(0, 7) : r.next();
    for (U k = 0; k < 7; k++) rpv_global(NAMES[k]) = r.range(0, 3) ? ic_p(0x14100 + k * 0x20) : 0, *arena<uint16_t>(0x14100 + k * 0x20) = (uint16_t)('a' + k), *arena<uint16_t>(0x14102 + k * 0x20) = (uint16_t)r.range('a', 'z'), *arena<uint16_t>(0x14104 + k * 0x20) = 0;
}
// sounds
static U __fastcall quince_wrong(U *const *message, U *const *title) { return nb_note(0x468450, *message), nb_note(0x468451, *title), dev_next(); }
static void quince_sounds(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)r.range(0, 1), *arena<U>(0x14000) = (U)r.range(-1, 5), *arena<U>(0x14004) = ic_p(0x14100), *arena<U>(0x1400c) = ic_p(0x14200);
    for (U k = 0; k < 5; k++) *arena<U>(0x14100 + k * 4) = r.range(0, 4) ? r.next() | 1 : 0;
}
// a bar
static U __thiscall quince_place(U *ref, U *const *name, U places, U how) { return dev_note(0x7fcaa0, places), dev_note(0x7fcaa1, how), re_note_bytes(0x7fcaa2, *name), ref[0] = dev_next(), ref[2] = ic_p(0x15000), dev_next(); }
static U __thiscall quince_titled(U bar, U how, U *text) { return h6_note<0x9828e0>(bar, how), nb_note(0x9828e1, text), --text[0], dev_next(); }
static void quince_bar(Rng &r) {
    strewn_args(r, 0), ic_self(0xb4) = wordy_any(), rpv_global(0x1342788) = ic_p(AU_B), *arena<U>(0x1506c) = aspen_or_none(r, 0x15200), rpq_table(0x15200, swift_table(0), {AUV(0, 7002969, AuAny, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7002970, AuAny, AuW, AuW)});
    if (r.range(0, 1)) *arena<U>(0x15028) &= ~3u;
}
// tabs
static void quince_tabs(Rng &r) { strewn_args(r, 0), ic_self(0x100) = (U)r.range(-1, 4), rpq_table(IC_SELF, swift_table(0), {AUV(0xf0, 7002971, AuAny, AuW, AuW)}); }
// tiles
static void quince_tiles(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x13ce47c) = 1, rpv_global(0x13ce454) = r.next(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14040) = ic_p(0x14100), *arena<U>(0x1404c) = (U)r.range(-1, 3);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0x1c, 7002972, AuMaybe<0x15200>, AuW)}, 2, 0);
    for (U k = 0; k < 3; k++) swift_ref(r, 0x14104 + k * 0x20, 0x14, ic_p(0x15000), 1, k);
}
static U __thiscall quince_sized(U *list, U many) { return h6_note<0x991f50>((U)(uintptr_t)list, many), list[0] = ic_p(0x14400), list[1] = many, dev_next(); }
// lights
static void quince_lights(Rng &r) {
    strewn_args(r, 0), ic_self(0xf0) = aspen_or_none(r, 0x14000), *arena<U>(0x1438c) = (U)r.range(3, 9), *arena<U>(0x146f4) = ic_p(0x14800), *arena<float>(0x14908) = (float)r.range(0, 9), *arena<float>(0x1490c) = (float)r.range(0, 9), *arena<float>(0x14910) = (float)r.range(0, 9), apt_byte(r, AU_A + 0x14, 1);
    for (U at : {0x12cu, 0x114u, 0x11cu, 0x120u, 0x128u}) ic_self(at) = aspen_id(r);
}
// a list's window
static U __thiscall quince_name_of(U self, U a, U kind) { return h6_note<0xc326a0>(self, a, kind), dev_next() % 4 ? (U)(uintptr_t)re_one_of(RE_WORDS) : 0; }
static U __thiscall quince_titles(U self, U *const *name) { return h6_note<0xc60e60>(self), nb_note(0xc60e61, *name), dev_next(); }
static U __thiscall quince_row(U self, U **text, U colour, U high) { return h6_note<0xc661d0>(self, colour, high), nb_note(0xc661d1, *text), self; }
static void quince_window(Rng &r) { strewn_args(r, 3); }
// codes
static void quince_codes(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x15000), ic_self(0xa10) = (U)r.range(0, 9), ic_self(0xc18) = r.next() >> r.range(0, 20), ic_self(0xc1c) = r.next() >> r.range(0, 20), ic_self(0x2420) = (U)r.range(0, 9), apt_set(0x15002, (uint8_t)r.range(0, 7)), apt_set(0x15003, (uint8_t)(r.range(0, 2) ? r.range(0, 1) : r.range(0x70, 0x90)));
    for (U k = 0; k < 8; k++) rpv_global(0x10f2ba8 + k * 4) = (const U[]){4, 8, 12, 16, 36, 48, 64, 32}[(k + (U)r.range(0, 1)) % 8];
}
// names of those that are missing
static void quince_missing(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x90), ic_self(0x1c) = (U)r.range(-1, 4), ic_self(0x20) = ic_p(0x14000);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x100), *arena<U>(0x141bc + k * 0x100) = r.range(0, 2) ? 0 : r.next() | 1, *arena<U>(0x141b4 + k * 0x100) = wordy_any();
}
// a piece added
static void quince_added(Rng &r) {
    strewn_args(r, 1), nt_handles();
    const U many = (U)r.range(0, 3);
    ic_self(0xb8) = ic_p(0x14000);
    for (U k = 0; k <= many; k++) *arena<U>(0x14000 + k * 0x10) = k < many ? ic_p(0x14010 + k * 0x10) : 0, *arena<U>(0x14008 + k * 0x10) = k < many ? ic_p(0x14100 + k * 0x10) : 0;
    for (U k = 0; k < 3; k++) rpq_table(0x14100 + k * 0x10, swift_table(0), {AUV(0xc, 7002973, AuAny, AuW, AuW)});
}
// how wet a guest is
template <U AT> static U __thiscall quince_drawn_by(U self, const char *name, U kind, U how) { return dev_note(AT, kind), dev_note(AT, how), h9c_note(AT, name), self; }
static U __thiscall quince_framed(U self, U frame, U how) { return h6_note<0x6b0230>(self, how), dev_note(0x6b0231, frame != 0), dev_next(); }
static U *__thiscall quince_kind(U *kind, U of, U at) { return dev_note(0xbeca40, of), dev_note(0xbeca41, at), kind[0] = of, kind[1] = at, kind; }
static void quince_soaked(Rng &r) { strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = r.range(0, 2) ? ic_p(0x14000) : 0, rpv_global(0x13ce604) = ic_p(0x14100), apt_byte(r, 0x14004, 1), apt_byte(r, 0x14104, 1); }
// an attraction ended
static U __thiscall quince_shows(U self, U a, U b, U c) { return h6_note<0x8dd190>(self, a, b, c), rpv_global(0x1313c60) = ic_p(AU_A), dev_next(); }
static void quince_ended(Rng &r) {
    strewn_args(r, 0), nt_handles(), quick_link(0x238, 0), ic_self(0x24c) = aspen_or_none(r, 0x14000), *arena<U>(0x14004) = (r.next() & ~0xffffu) | (U)r.range(1, 2), rpq_table(0x14000, swift_table(0), {AUV(4, 7002974, AuAny, AuW)}), ic_self(0x20c) = aspen_or_none(r, 0x14100), rpq_table(0x14100, swift_table(1), {AUV(0, 7002975, AuAny, AuW, AuW)});
    rpv_global(0x1313c60) = r.range(0, 2) ? ic_p(AU_A) : 0, apt_byte(r, AU_A + 0x2c, 1), rpv_global(0x1103b6c) = ic_p(0x15000), rpv_global(0x1313c88) = r.next();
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
            {0xa04420, quince_model, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, wordy_texts({all_there, handle, {0xa04010, (void *)&quince_named<0xa04010>}, {0x80a5d0, (void *)quince_head}, AU(a021f0, AuAny, AuW, AuIn<2>), {0x804d50, (void *)quince_file}, {0xa03df0, (void *)&quince_named<0xa03df0>}, {0x460f20, (void *)&quince_more<0x460f20>}, AU(a03e40, AuAny, AuW)}), {}, 20000},
            {0x6eb470, quince_choices, nothing, wordy_texts({all_there, {0x6e9d70, (void *)quince_all}, AU(6e99b0, AuUpTo<5>, AuW, AuW, AuW), AU(6a0b20, AuAny, AuW, AuW), AU(6e9a40, AuAt<AU_A>, AuW, AuW, AuW, AuW), AU(6a0560, AuAny, AuW)}), {0x13060b8}, 10000},
            {0x914660, quince_drops, answers, wordy_texts({all_there, bytes_room, AU(cd2b30, AuAny, AuW, AuW), {0xbdf160, (void *)quince_picture}}), {0x10ec9e4, 0x13d0e04}, 5000},
            {0xb7c480, quince_herds, answers, {all_there, {0xb7a600, (void *)quince_smallness}, {0xb6a000, (void *)quince_herd}, AU(b69dc0, AuAny, AuW, AuW)}, {0x13ce968}, 20000},
            {0x58bab0, quince_stands, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {{0x5d4f10, (void *)quince_first}, AU(5d4f70, AuMaybe<0x14600>, AuW), {0x5c0720, (void *)quince_placed}}, {0x12f5608, 0x12f5444}, 30000},
            {0xaf2e40, quince_ride, nothing, wordy_texts({{0xddcf39, (void *)moor_each_gone}, unlinked, AU(cd2b50, AuAny, AuW), AU(800940, AuAny, AuW)}), {0x1341354}, 10000},
            {0x5f22f0, quince_piece, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {handle, unlinked, let_go, AU(5eb8f0, AuMaybe<0x15800>, AuW), AU(5eb950, AuMaybe<0x15900>, AuW), AU(5ed140, AuAny, AuW, AuW), AU(5ed090, AuAny, AuW, AuW), {0x5eb9b0, (void *)&quince_keeps<0x5eb9b0>}}, {0x12f565c}, 20000},
            {0x5cbe70, quince_lift, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AU(5bd960, AuAny, AuW), AU(5c9640, AuAny, AuW, AuW), AU(5c1070, AuAny, AuW), AU(5bd920, AuUpTo<9>, AuW)}, {}, 50000},
            {0xa06110, quince_together, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {AUC(40ea40, AuAt<AU_A>), {0x85eee0, (void *)quince_fits}}, {0x130b5c8}, 20000},
            {0x9ea680, quince_weather, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]); }, wordy_texts({all_there}), {0x12faf78, 0x12f9c54, 0x12fb2f8, 0x12fe4a4, 0x1303a48, 0x13019cc, 0x12fb49c}, 10000},
            {0x82a4e0, quince_sounds, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, wordy_texts({all_there, AU(ce45e0, AuUpTo<2>, AuW), {0x468450, (void *)quince_wrong}}), {}, 20000},
            {0xa2b5f0, quince_bar, nothing, wordy_texts({all_there, narrow, {0x7fcaa0, (void *)quince_place}, AU(bd1420, AuUpTo<3>, AuIn<1>, AuW), AUF(8057d0, AuAny, AuW, AuW), AU(9812f0, AuAny, AuW, AuW, AuW), {0x9828e0, (void *)quince_titled}, AU(bd1880, AuAny, AuIn<1>)}), {0x1342788}, 20000},
            {0x8df9d0, quince_tabs, nothing, {AU(67a580, AuAny, AuW, AuW), AU(6afc20, AuAny, AuW), AU(6b0990, AuAny, AuW)}, {}, 5000},
            {0x9d8210, quince_tiles, answers_of, {handle, let_go, AU(800a80, AuAny, AuW, AuW, AuW, AuW), {0x991f50, (void *)quince_sized}, {0x98a550, (void *)&quince_keeps<0x98a550>}}, {0x13ce47c, 0x13ce454}, 10000},
            {0x543be0, quince_lights, nothing, {AU(bb41f0, AuUpTo<4>, AuW), AU(6afc20, AuAny, AuW), AU(6b0990, AuAny, AuW), AUC(40e4c0, AuAt<AU_A>), AU(6a82d0, AuAny, AuW, AuW, AuW, AuW), AU(6a8300, AuAny, AuW, AuIn<1>)}, {}, 20000},
            {0xc339e0, quince_window, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, wordy_texts({all_there, AU(c33730, AuAny, AuW, AuW, AuW, AuW), {0xc326a0, (void *)quince_name_of}, {0xc60e60, (void *)quince_titles}, {0xc661d0, (void *)quince_row}}), {}, 10000},
            {0xbe2250, quince_codes, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xffff; }, {AU(be1bd0, AuAny, AuW, AuW), AU(bdc5c0, AuAny, AuW, AuW)}, {0x10f2ba8, 0x10f2bac, 0x10f2bb0, 0x10f2bb4, 0x10f2bb8, 0x10f2bbc, 0x10f2bc0, 0x10f2bc4}, 50000},
            {0xa2c410, quince_missing, answers_of, wordy_texts({all_there}), {}, 20000},
            {0x59de70, quince_added, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, {handle, unlinked, let_go, AU(5d4a90, AuMaybe<0x15800>, AuW), AU(5d49d0, AuMaybe<0x15900>, AuW), AU(5d7c70, AuAny, AuW, AuW), AU(5d7bc0, AuAny, AuW, AuW), {0x560f00, (void *)&quince_keeps<0x560f00>}}, {}, 20000},
            {0xaf2560, quince_soaked, answers_two, {all_there, no_handle, AU(9b2340, AuAny, AuW, AuW, AuW), {0xbeca40, (void *)quince_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>), {0x41cb90, (void *)&quince_drawn_by<0x41cb90>}, {0x6b0230, (void *)quince_framed}, AUC(bd1880, AuAny)}, {0x13ce604}, 10000},
            {0x5831c0, quince_ended, nothing, {all_there, {0x8dd190, (void *)quince_shows}, AU(800860, AuAny, AuW), AU(8dd710, AuAny, AuW), AU(8e4070, AuAny, AuW), AU(bd36c0, AuAny, AuW), AU(cd2b50, AuAny, AuW), AU(5f7b70, AuAny, AuW)}, {0x1313c60, 0x1103b6c, 0x1313c88}, 10000},
        });
    }
#endif
