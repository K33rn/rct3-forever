// Long functions that say the same thing again and again, the fifteenth lot (forever/src/rewrite/repeats_o.cpp), on what the files before have.
#if EQUIV_PART == 1
template <U AT> static void __thiscall rpo_told(void *self, U **text) { h6_note<AT>((U)(uintptr_t)self), nb_note(AT, *text); }
template <U AT> static void __thiscall rpo_given(void *self, U *text) { h6_note<AT>((U)(uintptr_t)self), nb_note(AT, text), --text[0]; }
template <U AT> static void __fastcall rpo_bytes(U **text) { re_note_bytes(AT, *text); }
static void rpo_enders(Rng &r) {   // things of a class that is let go by its second function
    *arena<void *>(0x1c524) = (void *)&h6tv<0x7000004, U>, *arena<void *>(0x1c520) = (void *)&h6tv<0x7000000, U>;
    *arena<U>(0x1c500) = *arena<U>(0x1c510) = ic_p(0x1c520);
}
template <U AT> static void __fastcall rpo_text(U **text) { nb_note(AT, *text); }
// a stroke
static U *__thiscall rpo_animation(U *ref, U **name, const U *file, U one) {
    re_note_bytes(0x4e6490, *name), dev_note(0x4e6490, file[0]), dev_note(0x4e6490, one), ref[0] = dev_next(), ref[2] = dev_next() % 12 ? ic_p(0x1c800 + dev_next() % 4 * 0x10) : 0;
    return ref;
}
static U __thiscall rpo_farther(void *self, const U *a, const U *b) { h6_note<0x4e84c0>((U)(uintptr_t)self); for (int i = 0; i < 3; i++) dev_note(0x4e84c0, a[i]), dev_note(0x4e84c0, b[i]); return (dev_next() & ~0xffu) | (dev_next() & 1); }
static void rpo_stroke(Rng &r) {
    *arena<U>(0x1c000) = r.range(0, 9) ? ic_p(ic_part_at(r.range(0, 5))) : 0, arena<U>(0x60)[0] = (U)r.range(-1, 1), arena<U>(0x60)[1] = (U)r.range(0, 120), *arena<uint8_t>(IC_SELF + 0x124) = (uint8_t)r.range(0, 2);
    rc_noise(r, 0x1ca00, 0x1d000);
    for (U k = 0; k < 4; k++) *arena<U>(0x1c800 + k * 0x10) = (U)r.range(1, 5), *arena<U>(0x1c804 + k * 0x10) = ic_p(0x1ca00 + k * 0xc0);
}
// a scenario
static U *__thiscall rpo_picture(U *ref, U **name, U table, U one) { re_note_bytes(0x41cab0, *name), dev_note(0x41cab0, table), dev_note(0x41cab0, one), ref[0] = ic_p(0x1c520); return ref; }
static U __fastcall rpo_movie(U **path, U a, U b, U c) { nb_note(0x802330, *path), h6_note<0x802330>(a, b, c); return dev_next() % 4; }
static U *__thiscall rpo_found_by(U *ref, U **name, U table, U one) {   // (an added campaign's folder is always there)
    U *const got = rpj_found_by(ref, name, table, one);
    if (!ref[2] && *(const char *)(uintptr_t)name[0][3] == 'A') ref[2] = re_text("Folder")[3];
    return got;
}
static const char *__cdecl rpo_own() { dev_note(0xc03a80, 1); return re_one_of(RE_WORDS); }
static U __thiscall rpo_there(const U *what, U none) { dev_note(0xbd1420, what ? what[0] : 0), dev_note(0xbd1420, none); return (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static void rpo_scenario(Rng &r) {
    rpo_enders(r), rpm_table(0xe4, (void *)&h6tv<0x70000e4>), ic_self(0x248) = (U)r.range(0, 30), ic_self(0x238) = r.next(), ic_self(0x278) = r.next();
    ic_self(0x114) = r.range(0, 2) ? ic_p(0x1c500) : 0, ic_self(0x118) = r.range(0, 2) ? ic_p(0x1c510) : 0, ic_self(0x268) = ic_p(0x1c600), ic_self(0x264) = ic_p(0x1c800);
    re_text_at(r, 0x1ca00, "before"), re_text_at(r, 0x1cb00, "titled"), *arena<U>(0x1c714) = ic_p(0x1ca00), *arena<U>(0x1c914) = ic_p(0x1cb00);
    *(U *)0x134292c = ic_p(0x1cc00), *arena<U>(0x1cc28) = r.range(0, 1) ? ~0u : (U)r.range(0, 1) ? (U)r.range(0, 30) : (U)r.range(-3, 1), *(U *)0x1342900 = r.next(), *(U *)0x1103c58 = r.next();
}
// tracks
static U __fastcall rpo_like(const char *how, const char *text) { ra_letters(0xc21100, how), ra_letters(0xc21100, text); return (dev_next() & ~0xffu) | (dev_next() % 6 == 0); }
static void __fastcall rpo_track(void *self, U **name) { h6_note<0xbdae70>((U)(uintptr_t)self), re_note_bytes(0xbdae70, *name); }
static U **__thiscall rpo_file(void *self, U **to) {
    static const char *const NAMES[] = {"Style.common.ovl", "style.common.ovl", ".", "..", "track.unique.ovl", "Track1.unique.ovl", ".unique.ovl", "unique.ovl", "x.Unique.ovl", "Style", "Tracks"};
    h6_note<0x700000c>((U)(uintptr_t)self), *to = re_text(re_one_of(NAMES), true);
    return to;
}
static void rpo_tracks(Rng &r) {
    static const char *const FOLDERS[] = {"C:\\RCT3\\Tracks", "Rock\\Tracks", "", "x"};
    rpl_folder(r), *arena<void *>(0x1c12c) = (void *)rpo_file, *arena<void *>(0x1c130) = (void *)&rpl_goes<0x7000010, 3>;
    re_text_at(r, 0x1c200, FOLDERS[r.range(0, 3)]), re_text_at(r, 0x1c300, ""), ic_self(0x18) = ic_p(0x1c300), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
// pieces
static const char *const RPO_PIECES[] = {"Straight", "Curve", "straight", "", "Slope"};
static void __thiscall rpo_range(void *self, U *first, U *last) { h6_note<0x59d8c0>((U)(uintptr_t)self), *first = dev_next() % 5, *last = dev_next() % 6; }
static U **__fastcall rpo_track_name(void *of) {
    static const char *const NAMES[] = {"ONLYTRACKSECTION Straight", "ONLYTRACKSECTION Curve", "ONLYSTARTWITHTRACKSECTION Straight", "ONLYSTARTWITHTRACKSECTION Slope", "OnlyTrackSection Curve", "ONLYTRACKSECTION ", "Rock", ""};
    h6_note<0x4c0850>((U)(uintptr_t)of), *arena<U *>(0x1d200) = re_text(re_one_of(NAMES));
    return arena<U *>(0x1d200);
}
static U __thiscall rpo_piece(void *self, U i) { h6_note<0x59b230>((U)(uintptr_t)self, i); return ic_p(0x1d300 + dev_next() % 5 * 0x40); }
static void __thiscall rpo_piece_kept(U *ref, U from) { dev_note(0xbd1800, from), ref[0] = dev_next(), ref[2] = ic_p(0x1d300 + dev_next() % 5 * 0x40); }
static U __thiscall rpo_fits(void *self, U a, U b, U c, U d, U e, U byte, U end, const U *ref, U turned, U k, U l, U m, U n, U o, U p, U q, U s) {
    h6_note<0x5e77c0>((U)(uintptr_t)self, a, b, c, d, e), h6_note<0x5e77c1>(byte & 0xff, end, ref[0], ref[2], turned, k), h6_note<0x5e77c2>(l, m, n, o, p, q), dev_note(0x5e77c3, s);
    return (dev_next() & ~0xffu) | (dev_next() % 12 != 0);
}
static void *__cdecl rpo_alloc(U size) { return size >= 0x90 && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (at times none for a piece or a box)
static U __fastcall rpo_beside(U side) { dev_note(0x59a290, side); return dev_next(); }
static U __thiscall rpo_enough(void *self, U a, U b) { h6_note<0x7000005>((U)(uintptr_t)self, a, b); return dev_next() % 6; }
static void rpo_pieces(Rng &r) {
    U *const a = arena<U>(0x60);
    for (int i = 0; i < 13; i++) a[i] = r.next();
    *arena<U>(0x1c700) = ic_p(0x1c720), *arena<void *>(0x1c720) = (void *)rpo_enough, a[0] = ic_p(0x1c700), a[2] = ic_p(0x1c780), *arena<uint8_t>(0x1c780) = (uint8_t)r.range(1, 255);
    a[1] = (a[1] & ~0xffu) | (U)r.range(0, 1), a[8] = (a[8] & ~0xffu) | (U)(r.range(0, 2) == 0), a[9] = r.range(0, 2) ? 0 : ic_p(0x1d300 + (U)r.range(0, 4) * 0x40), a[11] = (a[11] & ~0xffu) | (U)(r.range(0, 2) == 0);
    *arena<U>(0x1d6f4) = ic_p(0x1d800);
    for (U at : {0xd8u, 0xe0u, 0x138u, 0x140u}) *arena<U>(0x1d800 + at) = ic_p(0x1d300 + (U)r.range(0, 4) * 0x40);
    for (U k = 0; k < 5; k++) {
        const U at = 0x1d300 + k * 0x40;
        char *const name = arena<char>(at + 0x20);
        int n = 0;
        do name[n] = RPO_PIECES[k][n];
        while (RPO_PIECES[k][n++]);
        *arena<U>(at) = ic_p(at + 0x20), *arena<U>(at + 0x18) = (r.next() & ~0x2001u) | (U)r.range(0, 1) | (U)r.range(0, 1) << 13;
    }
    for (int k = 0; k < 6; k++) *arena<uint8_t>(ic_part_at(k) + 0xb4) = (uint8_t)r.range(0, 1);
    *(U *)0x1103b9c = r.range(0, 1), *(U *)0x10edce0 = r.range(0, 3) == 0;
}
// a campaign
static U **__fastcall rpo_its_file(U **to, U which, U *text) { dev_note(0xa52b40, which), nb_note(0xa52b40, text), --text[0], *to = re_text(re_one_of(RE_WORDS)); return to; }
static void __fastcall rpo_deleted(const char *path) { ra_letters(0xbe5140, path); }
static void rpo_campaign(Rng &r) {
    rpl_folder(r), rpm_table(0, (void *)&h6tv<0x7000000, U>), ic_self(0x28) = r.next(), re_text_at(r, 0x1c300, "Own"), ic_self(0x2c) = ic_p(0x1c300);
}
// a named thing
static U *__fastcall rpo_read(U *ref, U **name) {
    nb_note(0x803d30, *name), ref[0] = dev_next(), ref[1] = ic_p(IC_HANDLES + dev_next() % 10 * 0x10), ref[4] = (U)(uintptr_t)ref;
    U *const head = *arena<U *>(0x1c020);
    ref[2] = head[0], ref[3] = (U)(uintptr_t)head, ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)(ref + 2), head[0] = (U)(uintptr_t)(ref + 2);
    return ref;
}
static void rpo_named(Rng &r) {
    static const char *const NAMES[] = {"Rock", "rock", "x", "", "y"};
    nt_handles(), arena<U>(0x60)[0] = ic_p(0x1c200), *arena<U>(0x1c200) = ic_p(0x1c300), re_text_at(r, 0x1c300, NAMES[r.range(0, 4)]), ic_self(8) = ic_p(0x1c400);
    for (U i = 0; i < 6; i++) re_text_at(r, 0x1c500 + i * 0x80, NAMES[r.range(0, 4)]), *arena<U>(0x1c400 + i * 4) = ic_p(0x1c500 + i * 0x80);
}
// what is known
static U __thiscall rpo_known(void *self, U what, RpnReference about, RpnReference by) { h6_note<0x49c4a0>((U)(uintptr_t)self, what), rpn_let_go(0x49c4a1, about.words), rpn_let_go(0x49c4a2, by.words); return dev_next() % 6 - 1; }
static void __fastcall rpo_said(U a, U b, RpnReference of, U self, U c) { h6_note<0x7e1cf0>(a, b, self, c), rpn_let_go(0x7e1cf1, of.words); }
static void rpo_knows(Rng &r) { rpn_news(r), rc_noise(r, 0x1c900, 0x1cb00), ic_self(0x278) = ic_p(0x1c900), *arena<uint8_t>(IC_SELF + 0x29c) = (uint8_t)r.range(0, 2); }
// a group
static U __fastcall rpo_pair(U one, U between, U other, U how) { h6_note<0x776200>(one, between, other, how); return ic_p(ic_part_at(dev_next() % 6)); }
static void rpo_group(Rng &r) {
    nt_handles(), rpm_linked(IC_SELF + 0x144, 0x1c800), ic_self(0x148) = ic_p(IC_HANDLES + (U)r.range(5, 9) * 0x10), *arena<void *>(IC_TABLES) = (void *)&h6tv<0x7000000, U>;
    ic_self(0x44) = (U)(r.range(0, 4) ? ic_one_of(r, 2u, 3u, 6u, 10u, 6u, 10u) : r.range(0, 12)), ic_self(0x48) = r.range(0, 1) ? 2 : (U)r.range(0, 5);
    for (int k = 0; k < 6; k++) {
        ic_part(k, 0x190) = r.range(0, 9) ? 0x10 : 0x11, ic_part(k, 0x194) = r.range(0, 9) ? 2 : 1, ic_part(k, 0x3ec) = r.next() & (r.next() | ~(3u << 26));
        *arena<uint8_t>(ic_part_at(k) + 0x120) = (uint8_t)(r.range(0, 7) ? r.range(0, 1) * 2 : 1);
    }
}
// billboards
static void *__fastcall rpo_board(U *at) {
    h6_note<0x4613f0>((U)(uintptr_t)at);
    for (int i = 0; i < 26; i++) at[i] = dev_next();
    U &next = *arena<U>(0x2c), *const texts = arena<U>(next);
    next += 0x10, texts[0] = (U)(uintptr_t)re_text("none yet"), at[0] = (U)(uintptr_t)re_text("no name"), at[16] = (U)(uintptr_t)texts;
    return at;
}
static U __stdcall rpo_about(const char *path, U *to) { ra_letters(0xcf3edb, path), to[0] = dev_next(), to[1] = dev_next(); return dev_next() % 3 ? 0 : dev_next(); }
static void rpo_boards(Rng &r) {
    static const char *const NAMES[] = {"RCT3Static_2x1_40", "RCT3Rotating_2x1_10", "other", "RCT3Static_2x1_10"};
    *arena<U>(IC_SELF + 0x14) = ic_p(0x1c400), ic_self(0x18) = (U)r.range(0, 3), arena<U>(0x60)[0] = (U)r.range(0, 1), arena<U>(0x60)[1] = r.range(0, 1) ? (U)r.range(0, 4) : r.next(), arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U i = 0; i < 3; i++) *arena<U>(0x1c400 + i * 4) = ic_p(0x1c440 + i * 4), *arena<U>(0x1c440 + i * 4) = ic_p(0x1c500 + i * 0x80), re_text_at(r, 0x1c500 + i * 0x80, NAMES[r.range(0, 3)]);
}
// the sky
template <U AT> static U *__thiscall rpo_part(U *self, const char *name, U file, U one) { h6_note<AT>((U)(uintptr_t)self, file, one), ra_letters(AT, name), self[0] = dev_next(); return self; }
static U *__thiscall rpo_from(void *self, U *file) { h6_note<0x8fc950>((U)(uintptr_t)self), file[0] = dev_next(), file[13] = 0xf11e; return arena<U>(0x1c600); }
static U *__thiscall rpo_flare(U *ref, U **name, U from, U one) {
    re_note_bytes(0x9868d0, *name), dev_note(0x9868d0, from), dev_note(0x9868d0, one), ref[0] = dev_next(), ref[2] = ic_p(0x1c640);
    *arena<U>(0x1c644) = ic_p(0x1c660), *arena<U>(0x1c648) = dev_next(), *arena<U>(0x1c660) = dev_next();
    return ref;
}
static U __thiscall rpo_moved(void *self, const U *from, const U *to, U colour) { h6_note<0x6a3b60>((U)(uintptr_t)self, from[0], from[1], to[0], to[1], colour); return dev_next(); }
static U __thiscall rpo_scroll(void *self, U **name) { h6_note<0xbdf160>((U)(uintptr_t)self), re_note_bytes(0xbdf160, *name); return dev_next(); }
static void *__cdecl rpo_sky_alloc(U size) { return (size == 0x24 || size == 0x2c) && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static void rpo_sky(Rng &r) {
    rpn_breaks(r), rc_noise(r, IC_SELF, IC_SELF + 0x450), rc_noise(r, 0x8000, 0xc000), *(U *)0x1341870 = ic_p(0x1c100), *(U *)0x13d0e04 = r.next();
    for (U at : {0x1c000u, 0x1c100u}) *arena<U>(at) = ic_p(0x1c200), *arena<U>(at + 0x20) = *arena<U>(at + 4), *arena<U>(at + 4) = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0);
    *arena<void *>(0x1c204) = (void *)rpn_class;
}
// options
template <U AT> static void __fastcall rpo_two(U a, U b) { h6_note<AT>(a, b); }
template <U AT> static void __fastcall rpo_one(U a) { h6_note<AT>(a); }
static U __cdecl rpo_which() { dev_note(0x436190, 1), *(U *)0x1305be4 = dev_next() % 3; return dev_next(); }
static void *__cdecl rpo_options_alloc(U size) { return size == 0x98 && *(U *)0x1311650 && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (the game needs the window it makes)
static U __cdecl rpo_few() { dev_note(0x49c9e0, 1); return dev_next() % 2; }
static void *__thiscall rpo_window(void *self, U a, U b, U c) { h6_note<0x8d63a0>((U)(uintptr_t)self, a, b, c), *(U *)0x1311650 = ic_p(0x1c700); return self; }
static void __fastcall rpo_opened(U self) { h6_note<0x800860>(self), *(U *)0x1311650 = ic_p(0x1c700); }
static U **__thiscall rpo_language(void *self, U **to) {
    static const char *const NAMES[] = {"Rock.common.ovl", "My Music.common.ovl", "x.common.ovl", "French.common.ovl"};
    h6_note<0x700000c>((U)(uintptr_t)self), *to = re_text(re_one_of(NAMES), true);
    return to;
}
static void rpo_options(Rng &r) {
    static const char *const NAMES[] = {"Rock", "My Music", "x", "A\\B", "French"};
    static const U PLACES[] = {0x128, 0x130, 0x140, 0xf4, 0xfc, 0x104, 0x124, 0x108};
    rpl_folder(r), *arena<void *>(0x1c12c) = (void *)rpo_language;
    const int which = r.range(0, 2) ? 6 : r.range(0, 7);
    for (U i = 0; i < 8; i++) ic_self(PLACES[i]) = ic_p(0x1d000 + i * 4);
    arena<U>(0x60)[0] = r.range(0, 3) == 0 ? (U)r.range(0, 0x20) : which < 3 ? 0x14 : 0x13, arena<U>(0x60)[1] = ic_p(0x1d000 + (U)which * 4), ic_self(0x144) = (U)r.range(0, 1);
    ic_self(0x124) = ic_p(0x1d018), rc_noise(r, 0x1c700, 0x1c780);
    for (U i = 0; i < 8; i++) if (i != 6) *arena<U>(0x1d278 + i * 4) = (U)r.range(0, 1);
    *arena<U>(0x1d018 + 0x278) = (U)r.range(0, 3), *arena<U>(0x1d018 + 0x274) = (U)r.range(0, 4), *arena<U>(0x1d018 + 0x2cc) = ic_p(0x1d400);
    for (U i = 0; i < 4; i++) *arena<U>(0x1d400 + i * 4) = ic_p(0x1d500 + i * 0x80), re_text_at(r, 0x1d500 + i * 0x80, NAMES[r.range(0, 4)]);
    *(U *)0x1305be4 = (U)r.range(-1, 2), *(U *)0x1305dd8 = r.range(0, 1) ? ic_p(0x1c600) : 0, *(U *)0x1311650 = r.range(0, 1) ? ic_p(0x1c700) : 0;
}
// saves
static U __thiscall rpo_saved(const U *how, U **path) { dev_note(0x7fafa0, how[0]), nb_note(0x7fafa0, *path); return (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static void __thiscall rpo_tool(void *self, U none) { h6_note<0x659770>((U)(uintptr_t)self, none), *(U *)0x12f8084 = (U)(uintptr_t)self; }
static void *__cdecl rpo_save_alloc(U size) { return (size == 0x98 || size == 0x54) && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static void rpo_saves(Rng &r) {
    static const char *const NAMES[] = {"", ".x", " a", "save", "save.dat", "x.DAT", ".dat", "."}, *const BEFORE[] = {"", "old.dat", "older save.dat", "abcd"};
    re_text_at(r, 0x1c200, NAMES[r.range(0, 7)]), re_text_at(r, 0x1c300, "C:\\Saves\\"), re_text_at(r, 0x1c400, BEFORE[r.range(0, 3)]), re_text_at(r, 0x1c500, BEFORE[r.range(0, 3)]);
    *arena<U>(0x1c000) = ic_p(0x1c200), *arena<U>(0x1c004) = ic_p(0x1c300), arena<U>(0x60)[0] = ic_p(0x1c004), arena<U>(0x60)[1] = ic_p(0x1c000), ic_self(0x194) = ic_p(0x1c400), ic_self(0x2f8) = ic_p(0x1c500);
    *arena<uint8_t>(IC_SELF + 0x394) = (uint8_t)r.range(0, 1);
}
static void rpo_building(Rng &r) {
    rpo_saves(r), re_text_at(r, 0x1c400, r.range(0, 1) ? "old.dat" : "abcd"), *arena<uint8_t>(IC_SELF + 0x2fc) = (uint8_t)r.range(0, 4);
    ic_self(0x2f8) = ic_p(0x1c600), *arena<U>(0x1c600) = ic_p(0x1c680), *arena<void *>(0x1c790) = (void *)&rpo_told<0x7000110>, *(U *)0x12f8084 = r.range(0, 1) ? r.next() | 1 : 0;
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        const std::pair<uint32_t, void *> small = {0xdde005, (void *)rpn_small}, gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, files = {0xbe5570, (void *)rpl_files}, files_gone = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>},
            closed = {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, found = {0x4040f0, (void *)rpg_found}, found_by = {0x410c90, (void *)rpj_found_by}, asked = {0x6a6ac0, (void *)rpg_asked}, box = {0x6a5e20, (void *)&nc_same<0x6a5e20, U, U, U>},
            put_for = {0xcd23a0, (void *)rpg_put_for}, is_file = {0xbe45e0, (void *)&rpl_bytes_ask<0xbe45e0, 2>}, digits = {0xcd23d0, (void *)&re_number<0xcd23d0>}, print = {0xddcdb5, (void *)rpm_print};
        static const std::vector<NcCase> cases = {
            {{0x4e9060, 0x12f5608, true, 2, {ic_kept(0x104)}, texts({{0x496040, (void *)&ic_single<0x496040>}, {0x496610, (void *)re_file}, closed, {0x4e63e0, (void *)rf_named}, {0x4e6490, (void *)rpo_animation}, {0xbd1420, (void *)&rf_there<0xbd1420>}, gone, print,
                {0x4e84c0, (void *)rpo_farther}}), {{SELF, 0x68, (void *)rf_golfer}, {0, 0x40, (void *)&rd_named<0x5000040>}}, rpo_stroke, 'b'}, 't', {}},
            {{0xa432a0, NONE, true, 0, {}, texts({{0xa53a90, (void *)&rpg_says<0xa53a90, U>}, {0x9bead0, (void *)&rpo_told<0x9bead0>}, {0xa415f0, (void *)&re_number<0xa415f0>}, {0x410c90, (void *)rpo_found_by}, gone, IC_T(6b0990), {0xa53580, (void *)&rpg_says<0xa53580, U>}, is_file, {0x802330, (void *)rpo_movie},
                IC_T(6afc20), digits, {0x41cab0, (void *)rpo_picture}, {0xbd1420, (void *)rpo_there}, {0x41cb90, (void *)rpm_picture}, IC_T(436d40), {0x43ef40, (void *)&rpo_given<0x43ef40>}, IC_T(438040, U), {0xc03a80, (void *)rpo_own}}), {}, rpo_scenario, 'v'}, 't', {0x134292c, 0x1342900, 0x1103c58}},
            {{0x4a49b0, NONE, true, 2, {}, texts({small, files, files_gone, {0xc21100, (void *)rpo_like}, {0xc03a80, (void *)rpj_own}, {0xbdae70, (void *)rpo_track}}), {}, rpo_tracks, 'v'}, 't', {}},
            {{0x5e8480, 0x12f54e0, false, 13, {ic_kept(0x54)}, texts({{0xbcdfc0, (void *)rpo_alloc}, small, {0x59ac60, (void *)&rpk_place<0x59ac60, 0x1d000>}, {0x5d9720, (void *)&rb_once_in<0x5d9720, 9>}, {0x5d4f70, (void *)&nc_maybe<0x5d4f70>}, {0x5d4f10, (void *)&nc_maybe<0x5d4f10>},
                {0x5d48d0, (void *)&nc_maybe<0x5d48d0>}, {0x59d8c0, (void *)rpo_range}, {0x4c0850, (void *)rpo_track_name}, {0x59b230, (void *)rpo_piece}, {0x59a550, (void *)&h6tv<0x59a550, U>}, {0xbd1800, (void *)rpo_piece_kept}, gone, {0xbb4280, (void *)&nc_maybe<0xbb4280>},
                {0xbb3e70, (void *)rpj_sides}, {0x59a290, (void *)rpo_beside}, IC_T(5d08a0, U, U, U, U, U, U, U, U, U, U, U), {0x5e77c0, (void *)rpo_fits}}), {IC_V(0x40, 0x24), IC_V(0x40, 0x94)}, rpo_pieces, 'b'}, 't', {0x1103b9c, 0x10edce0}},
            {{0xa52cb0, NONE, true, 0, {}, texts({files, files_gone, {0xa52740, (void *)&rh_wrote<0xa52740, U>}, {0xbe5140, (void *)rpo_deleted}, {0xa52b40, (void *)rpo_its_file}, {0xbe4650, (void *)&rpo_bytes<0xbe4650>}}), {}, rpo_campaign, 'v'}, 't', {}},
            {{0xae5400, 0x13ce570, true, 1, {ic_keeps(0, 4, 0x1c, 4)}, texts({small, {0x803d30, (void *)rpo_read}, {0x40f730, (void *)nt_plain_gone}, {0xae0980, (void *)&rb_once_in<0xae0980, 3, U>}, IC_T(ae4fe0, U), IC_T(460f20, U), {0x805700, (void *)nt_handle}, {0xae1620, (void *)&rb_put<0xae1620>},
                IC_T(8055c0, U), {0xae0480, (void *)&rb_one<0xae0480, U, U, U>}}), {IC_V(0, 0, U)}, rpo_named, 'w'}, 't', {}},
            {{0x7c9f50, 0x13cdf10, true, 10, {}, {{0x40f730, (void *)nt_plain_gone}, {0x805750, (void *)rpj_nothing}, {0x805700, (void *)nt_handle}, {0x49c4a0, (void *)rpo_known}, {0xa89450, (void *)&nc_maybe<0xa89450, U>}, {0x7e1cf0, (void *)rpo_said}, IC_T(8055c0, U)}, {}, rpo_knows, 'v'}, 't',
                {0x12f4c64, 0x13d0680, 0x13ce968}},
            {{0x7790f0, 0x130654c, false, 0, {ic_handles(0x60, 0x48, 0x14, 4)}, {{0x773710, (void *)&rb_one<0x773710, U>}, {0x776200, (void *)rpo_pair}, {0x805700, (void *)nt_handle}, IC_T(8055c0, U)}, {}, rpo_group, 'v'}, 't', {}},
            {{0x461a50, NONE, true, 3, {}, texts({small, digits, IC_T(45ea10, U), {0x4613f0, (void *)rpo_board}, {0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, {0xcf3edb, (void *)rpo_about}, IC_T(460e80, U), {0xddcf39, (void *)rpn_each_gone}}), {}, rpo_boards, 'b'}, 't', {}},
            {{0x9e51d0, 0x130ac18, true, 3, {}, texts({{0xbcdfc0, (void *)rpo_sky_alloc}, IC_T(800a80, U, U, U), IC_T(cd2b30, U), IC_T(441030), IC_T(bdbd90), {0x69ae70, (void *)&rpo_part<0x69ae70>}, {0x403f30, (void *)&rpo_part<0x403f30>}, {0x6a3b60, (void *)rpo_moved}, IC_T(9e48a0, U),
                {0xbeca40, (void *)nt_kind}, IC_T(becc10, U), {0xbec5e0, (void *)nt_kind_gone}, IC_T(8088c0, U, U, U, U), IC_T(8087e0, U), {0xbdf160, (void *)rpo_scroll}, print, {0x477680, (void *)&ic_single<0x477680>}, {0x8fc950, (void *)rpo_from}, {0x9868d0, (void *)rpo_flare}, closed, gone,
                IC_T(be7450, U)}), {}, rpo_sky, 'w'}, 't', {0x1341870, 0x10ec9e4, 0x13d0e04, 0x1341864, 0x130b5f0}},
            {{0x5fd5c0, NONE, true, 2, {}, texts({{0xbcdfc0, (void *)rpo_options_alloc}, small, files, files_gone, found, found_by, gone, asked, box, {0x436190, (void *)rpo_which}, {0x69b690, (void *)&rpo_one<0x69b690>}, {0x479630, (void *)&rpo_two<0x479630>}, {0x6c1da0, (void *)&rpl_one<0x6c1da0, 0x1c600>},
                {0x483d80, (void *)&rpo_one<0x483d80>}, {0x49c9e0, (void *)rpo_few}, {0x49cbe0, (void *)&rpo_one<0x49cbe0>}, {0x8d63a0, (void *)rpo_window}, {0x800860, (void *)rpo_opened}, IC_T(8d41b0, U, U), IC_T(8d33d0, U), {0xbd1420, (void *)&rf_there<0xbd1420>},
                {0x4547b0, (void *)&rpo_text<0x4547b0>}, {0x453630, (void *)&re_named<0x453630>}, IC_T(6a0040, U)}), {}, rpo_options, 'b'}, 't', {0x1305be4, 0x1305dd8, 0x1311650}},
            {{0x62ba60, NONE, true, 2, {}, texts({{0xbcdfc0, (void *)rpo_save_alloc}, small, found, gone, asked, box, put_for, is_file, IC_T(6a65b0), IC_T(62b290, U), {0x49b9f0, (void *)rd_looked_at}, {0x7fafa0, (void *)rpo_saved}}), {}, rpo_saves, 'v'}, 't', {}},
            {{0xa07350, NONE, true, 2, {}, texts({{0xbcdfc0, (void *)rpo_save_alloc}, small, found, gone, asked, box, put_for, is_file, print, {0x800460, (void *)&rpo_given<0x800460>}, {0x659770, (void *)rpo_tool}, IC_T(6595d0, U)}), {}, rpo_building, 'v'}, 't', {0x12f8084}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                if (n.c.args == 10) return call_in_place((uintptr_t)fn, arena<void>(IC_SELF), 0x2c, rpn_give, nullptr), Result{};
                if (n.c.args == 13) {
                    const U *const a = arena<U>(0x60);
                    return Result{((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U, U))fn)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12]) & 0xff};
                }
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0x9e51d0 ? 300 : n.c.at == 0x5e8480 || n.c.at == 0x7790f0 || n.c.at == 0x7c9f50 || n.c.at == 0xae5400 || n.c.at == 0x5fd5c0 ? 4000 : 1500;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
