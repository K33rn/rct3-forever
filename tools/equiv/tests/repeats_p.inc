// Long functions that say the same thing again and again, the sixteenth lot (forever/src/rewrite/repeats_p.cpp), on what the files before have.
#if EQUIV_PART == 1
template <U AT, int N, class... A> static U __thiscall rpp_bit(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return (dev_next() & ~0xffu) | (dev_next() % N != 0); }
template <U AT, class... A> static U __thiscall rpp_half(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return dev_next() % 2; }
template <int N> static void rpp_text(Rng &r, U at, const char *const (&all)[N]) { re_text_at(r, at, all[r.range(0, N - 1)]); }
// pictures: how many there are of a kind goes by the kind, so that they are the same when counted and when listed
static U __thiscall rpp_picture(const U *of, U **name, U none) {
    nb_note(0x7000004, *name), dev_note(0x7000004, none), dev_note(0x7000004, h6_at((void *)of));
    const uint16_t *const letters = (const uint16_t *)(uintptr_t)(*name)[3];
    const U n = (*name)[1], digit = letters[n - 1] - '0', most = letters[4] == 'T' ? of[1] : of[2];
    return digit <= most ? digit * 7 - 7 : 0u - digit;
}
static void rpp_pictures(Rng &r) {
    rc_same_ids(0x130bbec, {0x130b5c8}), rpm_table(0xe0, (void *)&h6tv<0x70000e0, U>), *arena<void *>(0x1c104) = (void *)rpp_picture;
    for (int k = 0; k < 6; k++) {
        const U of = 0x1c000 + (U)k * 0x10;
        *arena<U>(of) = ic_p(0x1c100), *arena<U>(of + 4) = (U)r.range(0, 3), *arena<U>(of + 8) = (U)r.range(0, 3), ic_part(k, 0x84) = ic_p(of), ic_keep(r, ic_part_at(k) + 0x98, false);
    }
    ic_self(0x224) = r.range(0, 1) ? ic_p(0x1c200) : 0, ic_self(0x22c) = r.range(0, 1) ? ic_p(0x1c300) : 0;
}
// a group's name
static void rpp_name(Rng &r) {
    static const char *const NAMES[] = {"Rock", "a/b", "", "The Smiths", "x|", "C:", "~z", "\x1f", "a\x7f", "\"q\"", "<1>", "why?"};
    rpp_text(r, 0x1c200, NAMES), ic_self(0x40) = ic_p(0x1c200), arena<U>(0x60)[0] = ic_p(0x1c000), rc_noise(r, 0x1c000, 0x1c010);
    if (r.range(0, 1)) {   // (or one of any length: what room it is given goes by that)
        char any[41];
        const int length = r.range(1, 40);
        for (int i = 0; i < length; i++) any[i] = (char)r.range('0', '9');
        any[length] = 0, any[length - 1] = '/', re_text_at(r, 0x1c200, any);
    }
    if (r.range(0, 1)) arena<uint16_t>(0x1c210)[r.range(0, 3)] = (uint16_t)ic_one_of(r, 0xfeu, 0xffu, 0x100u, 0x3042u, 0x20u, 0x1fu, 0x2au);
}
// a piece
static void __thiscall rpp_piece(void *self, U track, const U *place, U x, U y, U z, U slope, U turned, U colour, U a, U how) { h6_note<0x5cdb00>((U)(uintptr_t)self, track, h6_at((void *)place), x, y, z), h6_note<0x5cdb01>(slope, turned, colour, a, how); }
static U __thiscall rpp_track_of(void *piece) { h6_note<0x5bffe0>((U)(uintptr_t)piece); return dev_next() % 2 ? ic_p(IC_SELF) : ic_p(0x1f80); }
static void rpp_place(Rng &r) {
    nt_handles(), rc_noise(r, 0x1c200, 0x1c280);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x1c200), a[1] = r.next(), a[4] = r.next();
    for (U i : {2u, 3u, 5u}) a[i] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    *arena<U>(0x1c234) = rb_maybe(r), *arena<U>(0x1c23c) = rb_maybe(r);
}
// tracks
static void rpp_tracks(Rng &r) { rpo_tracks(r); }
// a line
static U *__fastcall rpp_line_of(U *to, U key, U all) {
    dev_note(0xc43660, key), dev_note(0xc43660, all);
    const U k = dev_next() % 14, object = k < 6 ? IC_OBJECTS + k * 0x800 : k < 10 ? 0x7000 + (k == 9 ? 0 : k - 6) * 0x20 : IC_OBJECTS + (k - 10) * 0x800;
    to[0] = ic_p(object), *arena<U>(object + 8) = dev_next() % 8 ? all : dev_next();
    return to;
}
static U __thiscall rpp_its_place(void *self) { h6_note<0x7000000>((U)(uintptr_t)self); return dev_next() % 8 ? ic_p(0x1c400) : 0; }
static void __thiscall rpp_open(U *file, U **path, U how) { re_note_bytes(0xbe5fd0, *path), dev_note(0xbe5fd0, how), file[0] = how; }
template <U AT, int N> static U __thiscall rpp_of_file(const U *file) { dev_note(AT, file[0]); return (dev_next() & ~0xffu) | (dev_next() % N != 0); }
template <U AT, U FROM> static U __thiscall rpp_along(const U *file) { dev_note(AT, file[0]); return *arena<U>(FROM); }
static void __thiscall rpp_read(const U *file, uint8_t *to, U count) { dev_note(0xbe5020, file[0]), dev_note(0xbe5020, count), *to = *arena<uint8_t>(0x1c640 + (*arena<U>(0x1c600))++); }
static void __thiscall rpp_write(const U *file, const uint8_t *from, U count) { dev_note(0xbe4060, file[0]), dev_note(0xbe4060, count); for (U i = 0; i < count && i < 0x80; i++) dev_note(0xbe4060, from[i]); }
static U __fastcall rpp_moved(U **from, U **to) { rpl_moved(from, to); return dev_next(); }
template <U AT> static void __thiscall rpp_noted(const U *it) { dev_note(AT, it[0]); }
template <U AT, U N> static U __thiscall rpp_line_number(void *self) { h6_note<AT>((U)(uintptr_t)self); return dev_next() % N; }
static void rpp_line(Rng &r) {
    static const char *const LINES[] = {"the new one", "", "x"};
    rpp_text(r, 0x1c200, LINES), *arena<U>(0x1c000) = ic_p(0x1c200), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = ic_p(0x1c000), *arena<U>(0x1c408) = r.next();
    *arena<U>(0x1c600) = 0, *arena<U>(0x1c604) = (U)r.range(0, 24);
    for (U i = 0; i < 24; i++) *arena<uint8_t>(0x1c640 + i) = (uint8_t)ic_one_of(r, 13u, 10u, 10u, 13u, 'a', 'b', 0u, 11u);
}
// an animal
static const char *const RPP_WHOLES[] = {"%SPECIES% Bob", "Bob %SPECIES%", "%NAME%%SPECIES%", "Rex%SUFFIX%", " %SPECIES% Bob %SUFFIX%", "Bob", "%SPECIES%", "A B%SPECIES%C%", "%SPECIES%Leo", "%SPECIES%%SUFFIX% z", "x %SPECIES%"};
static U **__fastcall rpp_plain(U **to, U **from) { static const char *const PLAIN[] = {"sad panda", "Sad panda", "Bob", ""}; nb_note(0xcd27d0, *from), *to = re_text(dev_next() % 3 ? "Bob" : re_one_of(PLAIN)); return to; }
static void __fastcall rpp_put_for(U **text, U **old, U **other) { nb_note(0xcd23a0, *text), nb_note(0xcd23a0, *old), nb_note(0xcd23a0, *other); if (dev_next() & 1) *text = re_text(re_one_of(RPP_WHOLES)); }
static U __thiscall rpp_kind(void *self) { h6_note<0xb449d0>((U)(uintptr_t)self), *arena<U>(0x1c73c) = dev_next() % 4 ? re_text("Lion")[3] : 0; return ic_p(0x1c600); }
static U **__thiscall rpp_way(void *self, U **to) {
    static const char *const WAYS[] = {"%NAME% %SPECIES%", "%SPECIES% %NAME%", "%SPECIES% %NAME% %SUFFIX%", "%NAME% the %SPECIES%", "%SPECIES%", "none"};
    h6_note<0xb393e0>((U)(uintptr_t)self), *to = re_text(re_one_of(WAYS));
    return to;
}
static void rpp_animal(Rng &r) {
    static const char *const OWN[] = {"before", "", "%NAME%"};
    rpp_text(r, 0x1c200, RPP_WHOLES), rpp_text(r, 0x1c300, OWN), rpp_text(r, 0x1c400, OWN);
    if (r.range(0, 3) == 0) {   // (its own part of any length)
        char any[60] = "%SPECIES%";
        const int length = 9 + r.range(1, 45);
        for (int i = 9; i < length; i++) any[i] = (char)r.range('a', 'z');
        any[length] = 0, re_text_at(r, 0x1c200, any);
    }
    arena<U>(0x60)[0] = ic_p(0x1c200), ic_self(0x104) = r.range(0, 5) ? ic_p(0x1c300) : ic_p(0x1c200), ic_self(0x10c) = r.range(0, 5) ? ic_p(0x1c400) : ic_p(0x1c200), *arena<U>(0x1c654) = ic_p(0x1c700);
    if (ic_self(0x104) == ic_self(0x10c) || r.range(0, 1)) *arena<U>(0x1c200) = 3;   // (one for each that has it)
    else *arena<U>(0x1c200) = 2;
}
// what a laser writes
static U **__thiscall rpp_own_name(U **to, U kind) { dev_note(0x41c740, kind), *to = re_text(re_one_of(RE_WORDS)); return to; }
static void __thiscall rpp_window(void *self, U maker, U **name) { h6_note<0x6af7e0>((U)(uintptr_t)self, maker), nb_note(0x6af7e0, *name); }
static void __thiscall rpp_known(void *maker, U kind) {   // (it may have texts by then)
    h6_note<0xbecc10>((U)(uintptr_t)maker, kind);
    if (dev_next() % 2) return;
    U *const all = arena<U>(0x1d000);
    all[0] = dev_next() % 3;
    for (U i = 0; i < all[0]; i++) all[1 + i] = (U)(uintptr_t)re_text("old");
    ic_self(0xdc) = (U)(uintptr_t)(all + 1), ic_self(0xe0) = all[0];
}
static void __thiscall rpp_grown(U *kept, U count) { h6_note<0x460f20>((U)(uintptr_t)kept, kept[1], count), kept[0] = ic_p(0x1d104), kept[1] = count, arena<U>(0x1d104)[count - 1] = (U)(uintptr_t)re_text("none yet"); }
static void rpp_chooser(Rng &r) {
    static const char *const NAMES[] = {"Own", "", "A name"};
    rpl_folder(r), *arena<void *>(0x1c12c) = (void *)rpo_file, rpp_text(r, 0x1c300, NAMES), *arena<U>(0x1c000) = ic_p(0x1c300);
    U *const a = arena<U>(0x60);
    a[0] = r.range(0, 1) ? ic_p(0x1c600) : 0, a[1] = r.range(0, 2) ? ic_p(0x1c000) : 0, a[2] = r.next();
    for (U at : {0x1c600u, 0x1c620u}) *arena<U>(at + 4) = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0), *arena<U>(at + 8) = r.range(0, 3) ? ic_p(0x1c640) : 0;
    for (U i = 0; i < 6; i++) *arena<char>(0x1c640 + i) = "Kinds"[i];
    *(U *)0x13ce578 = ic_p(0x1c620), *(U *)0x10ec9e8 = r.next(), rc_noise(r, IC_SELF, IC_SELF + 0x100);
}
// a track from a file
static U __fastcall rpp_from_file(const char *path, U *ref) { ra_letters(0xa3dc00, path), dev_note(0xa3dc00, ref[0]), dev_note(0xa3dc00, ref[4] == (U)(uintptr_t)ref); if (dev_next() % 6) ref[1] = ic_p(IC_HANDLES + dev_next() % 10 * 0x10); return dev_next() % 2 ? 0 : dev_next() % 7; }
static U __thiscall rpp_way_of(void *self, U a, U b, U c, const U *x, const U *y, U d, U e, U f, U g, U h, U i) { h6_note<0x843d60>((U)(uintptr_t)self, a, b, c, *x, *y), h6_note<0x843d61>(d, e, f, g, h, i); return dev_next(); }
static void *__cdecl rpp_track_alloc(U size) { return (size == 0x98 || size == 0x54 || size == 0xa8) && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static void rpp_track(Rng &r) { ic_self(0x158) = r.next(), arena<U>(0x60)[0] = r.next(), *(U *)0x12f8084 = r.range(0, 1) ? r.next() | 1 : 0, *arena<void *>(IC_TABLES) = (void *)&h6tv<0x7000000, U>; }
// typing
static U __cdecl rpp_numbers(U is, U of) { h6_note<0xdde54d>(is, of); return is || of ? 0 : *arena<U>(0x1cf00); }
static U __stdcall rpp_keys(U of) { dev_note(0xf2633c, of); return dev_next(); }
static U __thiscall rpp_fit(void *self, U keys, U none) { h6_note<0x69ba20>((U)(uintptr_t)self, keys, none); return (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static U __stdcall rpp_choices(U window, U none, U *to, U bytes) {
    h6_note<0xbb25ba>(window, none, to != nullptr, bytes);
    if (!to) return dev_next() % 5 ? 0x41 + dev_next() % 4 : 0;
    for (U i = 0; i < bytes; i++) dev_note(0xbb25ba, ((const uint8_t *)to)[i]);
    if (dev_next() % 6 == 0) return 0;
    for (int i = 0; i < 6; i++) to[i] = dev_next();
    to[2] = dev_next() % 4;
    for (U i = 0; i < 3; i++) to[6 + i] = 0x28 + i * 6, ((uint16_t *)to)[0x14 + i * 3] = (uint16_t)(0x4e00 + dev_next() % 99), ((uint16_t *)to)[0x15 + i * 3] = (uint16_t)(dev_next() % 2 * 0x61), ((uint16_t *)to)[0x16 + i * 3] = 0;
    return dev_next() | 1;
}
static U __stdcall rpp_wrong(U window, U which, uint16_t *to, U bytes) {
    h6_note<0xbb25b4>(window, which, to != nullptr, bytes);
    if (!to) return *arena<U>(0x1cf04) = dev_next() % 6 * 2;
    const U n = *arena<U>(0x1cf04) / 2;
    for (U i = 0; i < n; i++) to[i] = (uint16_t)('a' + dev_next() % 26);
    return n * 2 + dev_next() % 2;
}
static void *__fastcall rpp_room(U bytes, const char *who, U line) {
    dev_note(0xbce020, bytes), dev_note(0xbce020, (U)(uintptr_t)who), dev_note(0xbce020, line);
    void *const got = re_alloc(bytes);
    for (U i = 0; i < bytes; i++) ((uint8_t *)got)[i] = (uint8_t)(0xa1 + i);
    return got;
}
static void __thiscall rpp_typed(void *self, U **text) { h6_note<0x7000d40>((U)(uintptr_t)self), nb_note(0x7000d40, *text); }
static void rpp_typing(Rng &r) {
    static const char *const LANGUAGES[] = {"Jp", "Ko", "Ch", "En", "jp"};
    U *const a = arena<U>(0x60);
    a[0] = ic_one_of(r, 0x282u, 0x282u, 0x282u, 0x282u, 0x102u, 0x10du, 0x10eu, 0x10fu, 0x10fu, 0x100u, 0x110u, 0x283u), a[1] = (U)r.range(0, 15), a[2] = r.range(0, 1) ? 0x13 : r.next();
    if (r.range(0, 3) == 0) a[1] = 13;
    rpp_text(r, 0x1c200, LANGUAGES), ic_self(0x24) = ic_p(0x1c200), ic_self(0x14) = r.next(), *arena<uint8_t>(IC_SELF + 0x20) = (uint8_t)r.range(0, 2), *arena<uint8_t>(IC_SELF + 0x2a) = 0;
    *arena<U>(0x1c700) = ic_p(0x1c900), *arena<void *>(0x1c9e4) = (void *)&h6tv<0x70000e4>, *arena<U>(0x1c844) = r.range(0, 4) ? ic_p(0x1ca00) : 0, *arena<U>(0x1cad4) = ic_p(0x1cb00), *arena<void *>(0x1cb00) = (void *)rpp_typed;
    *(U *)0x12f8420 = r.range(0, 6) ? ic_p(0x1c700) : 0, *(U *)0x10edbb0 = (U)r.range(0, 4), *arena<U>(0x1cf00) = r.next(), *(U *)0x10f2f6c = r.range(0, 1) ? (*arena<U>(0x1cf00) & 0x30000) | 0x300 : r.next(), *(void **)0xf2633c = (void *)rpp_keys;
}
// a visitor
static U __cdecl rpp_nothing() { dev_note(0x805750, 1); return ic_p(0x1d800); }
static void __thiscall rpp_kept_anew(U *ref) { h6_note<0x7000003>((U)(uintptr_t)ref); if (dev_next() % 4 == 0) *(U *)(uintptr_t)(ref[7] + 8) = 0; }   // (what kept it may forget it)
static void __thiscall rpp_told(void *self, U what, RpnReference by) { h6_note<0x49c740>((U)(uintptr_t)self, what), rpn_let_go(0x49c740, by.words); }
template <U AT, U GLOBAL, class... A> static U __thiscall rpp_made(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...), *(U *)(uintptr_t)GLOBAL = (U)(uintptr_t)self, ((U *)self)[11] = dev_next(), ((U *)self)[0x55] = dev_next(); return 0; }
static void __thiscall rpp_thought(void *self) { h6_note<0xa7a100>((U)(uintptr_t)self); if (dev_next() % 3 == 0) ic_self(0x3dc) = 0; }
static void *__cdecl rpp_visitor_alloc(U size) { return (size == 0xe4 || size == 0x6c) && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static void rpp_visitor(Rng &r) {
    nt_handles(), rc_same_ids(0x12f4c64, {0x13417cc, 0x13070dc, 0x130694c}), rc_noise(r, IC_SELF, IC_SELF + 0x400);
    *arena<U>(0x1d820) = ic_p(0x1d840), *arena<U>(0x1d840) = ic_p(0x1d850), *arena<U>(0x1d850) = 0, *arena<U>(0x1d854) = ic_p(0x1d840);
    ic_keep(r, IC_SELF + 0x380, true), ic_keep(r, IC_SELF + 0x320, true);
    U nodes = 0x1e000;
    for (U at : {0x37cu, 0x31cu, 0x354u, 0x2bcu, 0x208u, 0x1ecu, 0x1bcu}) rpm_linked(IC_SELF + at, nodes), nodes += 0x40;
    ic_self(0x278) = ic_p(0x1c400), ic_self(0x27c) = (U)r.range(0, 4);
    for (U i = 0; i < 4; i++) *arena<U>(0x1c400 + i * 0x34) = r.range(0, 3) ? r.next() : 0, ic_hold(r, 0x1c410 + i * 0x34, true);
    for (U k = 0; k < 5; k++) ic_hold(r, IC_SELF + 0x128 + k * 0x14, true);
    *arena<uint8_t>(IC_SELF + 0x2c) = (uint8_t)r.next(), *arena<U>(0x1ff8) = r.next();
    for (U global : {0x1306cd0u, 0x13070ccu, 0x133a270u, 0x133b4ccu}) *(U *)(uintptr_t)global = r.range(0, 1) ? ic_p(0x1d600) : 0;
    rc_noise(r, 0x1d600, 0x1d780);
    if (r.range(0, 2) == 0) ic_self(0x1a8) = ~0u;
    const int many = r.range(0, 3);   // the things it keeps, each with a reference
    U before = IC_SELF + 0x2ec;
    for (int i = 0; i <= many; i++) {
        const U node = 0x1d900 + (U)i * 0x10, reference = 0x1da00 + (U)i * 0x20;
        *arena<U>(before) = ic_p(node), *arena<U>(node) = 0, *arena<U>(node + 4) = ic_p(before), *arena<U>(node + 8) = ic_p(reference), before = node;
        *arena<U>(reference + 4) = ic_p(IC_HANDLES + (U)r.range(0, 9) * 0x10), rpm_linked(reference, nodes), *arena<void *>(nodes + 0x20) = (void *)rpp_kept_anew, *arena<U>(reference + 0x1c) = ic_p(node), nodes += 0x40;
    }
    const int in_list = r.range(0, 5);   // whether it is among others
    for (U i = 0; i < 4; i++) *arena<U>(0x1dc00 + i * 4) = ic_p(IC_SELF + 0x3c8);
    ic_self(0x3c8) = in_list == 0 ? 0 : ic_p(0x1dc00), ic_self(0x3cc) = in_list == 1 ? 0 : ic_p(0x1dc08);
    if (in_list == 2) *arena<U>(0x1dc04) = r.next();
    if (in_list == 3) *arena<U>(0x1dc08) = r.next();
    ic_self(0x3dc) = r.range(0, 2) ? ic_p(0x1f80) : 0, ic_self(0x22c) = r.range(0, 1) ? r.next() | 1u << 31 : (U)r.range(0, 5), ic_self(0x3f8) = r.range(0, 1) ? r.next() | 1u << 31 : (U)r.range(0, 5);
    re_text_at(r, 0x1c800, "one"), re_text_at(r, 0x1c900, "two"), ic_self(0x2a0) = ic_p(0x1c800), ic_self(0x1b0) = ic_p(0x1c900);
    ic_self(0x270) = r.range(0, 1) ? ic_p(0x1ca04) : 0, *arena<U>(0x1ca00) = r.next(), ic_self(0xe8) = r.range(0, 1) ? r.next() | 1 : 0;
}
// what is passed through
static U __thiscall rpp_goes(void *self, U how) { h6_note<0xbc9460>((U)(uintptr_t)self, how & 0xff); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __fastcall rpp_same_way(U a, U b) { h6_note<0xbc5eb0>(a, b); return (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static U __thiscall rpp_ends(void *self) { h6_note<0x4efd40>((U)(uintptr_t)self); for (U at : {0x1c434u, 0x1c43cu}) *arena<U>(at) = dev_next() % 3 ? ic_p(ic_part_at(dev_next() % 6)) : 0; return ic_p(0x1c400); }
static void rpp_passed(Rng &r) {
    rc_same_ids(0x130bbec, {0x130b5c8}), rc_noise(r, 0x1c100, 0x1c480);
    const U of = ic_p(ic_part_at(r.range(0, 5)));
    U *const a = arena<U>(0x60);
    a[0] = of;
    for (int k = 0; k < 6; k++) {
        ic_hold(r, ic_part_at(k) + 0xbc, true), ic_keep(r, ic_part_at(k) + 0x98, true);
        if (r.range(0, 1)) ic_part(k, 0xa8) = of, *arena<uint8_t>(ic_part_at(k) + 0xac) = 1;
        *arena<uint8_t>(ic_part_at(k) + 0x190) = (uint8_t)r.range(0, 1);
    }
    a[1] = r.range(0, 5) ? *arena<U>(0x1c134 + (U)r.range(0, 3) * 4) : r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5)) + 0x40) : 0;
    *(U *)0x10edc78 = (U)(r.range(0, 2) == 0), ic_self(0x18) = r.range(0, 7) ? 3 : (U)r.range(0, 4), ic_self(0x4a8) = r.range(0, 7) ? r.next() : 0, ic_self(0x530) = r.range(0, 7) ? ic_p(0x1c100) : 0, ic_self(0x4a0) = (U)r.range(0, 1);
    ic_self(0x4e0) = ic_p(0x1c200), *arena<U>(0x1c218) = ic_p(0x1c300), *arena<uint8_t>(0x1c330) = (uint8_t)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0x53c) = (uint8_t)r.range(0, 2);
}
// effects on a car
static U __thiscall rpp_effects(void *self) { h6_note<0x9d4c70>((U)(uintptr_t)self); return ic_p(0x1d000); }
static void rpp_car(Rng &r) {
    static const char *const NAMES[] = {"", "Car", "car", "Bone 1", "Smoke"};
    U at = 0x1c800;
    const auto text = [&] { rpp_text(r, at, NAMES), *arena<U>(at) = 9; return at += 0x40, ic_p(at - 0x40); };
    for (U field : {0x15cu, 0x160u, 0x164u}) ic_self(field) = text();
    for (U k = 0; k < 3; k++) ic_self(0x17c + k * 4) = ic_p(0x1c000 + k * 0x200), *arena<U>(0x1c114 + k * 0x200) = text();
    if (r.range(0, 5) == 0) *arena<U>(0x1c114) = ic_self(0x15c);
    *arena<U>(0x1d040) = ic_p(0x1d100), *arena<U>(0x1d044) = (U)r.range(-1, 4);
    for (U i = 0; i < 4; i++) for (U k = 0; k < 3; k++) *arena<U>(0x1d100 + i * 0x14 + k * 4) = text();
    ic_self(0x198) = ic_p(0x1d400), *arena<U>(0x1d5c8) = ic_p(0x1d700);
    for (U i = 0; i < 4; i++) *arena<U>(0x1d700 + i * 4) = text();
}
// a display
static void __thiscall rpp_kept_as(void *self, U **path) { h6_note<0x9a62b0>((U)(uintptr_t)self), nb_note(0x9a62b0, *path); }
static void rpp_display(Rng &r) {
    static const char *const NAMES[] = {"", ".x", " a", "show", "show.fwd", "x.FWD", ".fwd", "y"}, *const FOLDERS[] = {"C:\\Fireworks\\", "", "f"};
    rpo_saves(r), rpp_text(r, 0x1c200, NAMES), rpp_text(r, 0x1c300, FOLDERS), ic_self(0x384) = ic_p(0x1c500), ic_self(0x2e8) = (U)r.range(0, 6);
}
#else
    {
        const U NONE = 0x12f5544;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        const std::pair<uint32_t, void *> small = {0xdde005, (void *)rpn_small}, gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, files = {0xbe5570, (void *)rpl_files}, files_gone = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>},
            found = {0x4040f0, (void *)rpg_found}, asked = {0x6a6ac0, (void *)rpg_asked}, box = {0x6a5e20, (void *)&nc_same<0x6a5e20, U, U, U>}, put_for = {0xcd23a0, (void *)rpg_put_for}, is_file = {0xbe45e0, (void *)&rpl_bytes_ask<0xbe45e0, 2>},
            print = {0xddcdb5, (void *)rpm_print}, handle = {0x805700, (void *)nt_handle}, plain_gone = {0x40f730, (void *)nt_plain_gone}, looked_at = {0x49b9f0, (void *)rd_looked_at}, own_name = {0x458150, (void *)&re_named<0x458150>},
            documents = {0x458130, (void *)&re_named<0x458130>}, own = {0xc03a80, (void *)rpj_own};
        static const std::vector<NcCase> cases = {
            {{0xbadef0, 0x130bbec, false, 0, {ic_keeps(0x1d4, 0x1d8, 0x1c, 4)}, texts({print}), {}, rpp_pictures, 'v'}, 't', {}},
            {{0x742780, NONE, true, 1, {}, texts({}), {}, rpp_name, 'w'}, 't', {}},
            {{0x5e6c30, NONE, true, 6, {}, {{0xbcdfc0, (void *)re_alloc}, {0x5d9720, (void *)&rb_once_in<0x5d9720, 9>}, {0x5c2c30, (void *)&rb_one<0x5c2c30, U, U, U>}, {0x5cdb00, (void *)rpp_piece}, {0x5d4fd0, (void *)&nc_maybe<0x5d4fd0>}, {0x5d5030, (void *)&nc_maybe<0x5d5030>}, handle,
                {0x4e6410, (void *)&rb_put<0x4e6410>}, plain_gone, IC_T(5c45e0, U), {0x5bffe0, (void *)rpp_track_of}, IC_T(5e67d0, U, U, U)}, {IC_V(0x40, 0x10, U, U)}, rpp_place, 'w'}, 't', {}},
            {{0xb936d0, NONE, true, 1, {}, texts({small, files, files_gone, own, {0xbdae70, (void *)rpo_track}}), {}, rpp_tracks, 'v'}, 't', {}},
            {{0xbdb620, 0x13e6b08, true, 2, {}, texts({{0xc43660, (void *)rpp_line_of}, {0xc425c0, (void *)&rpp_noted<0xc425c0>}, {0xc38440, (void *)&rpg_says<0xc38440>}, {0xc37f00, (void *)&rpp_line_number<0xc37f00, 6>}, {0xbe5fd0, (void *)rpp_open}, {0xbe40d0, (void *)&rpp_of_file<0xbe40d0, 8>},
                {0xbe4f30, (void *)&rpp_noted<0xbe4f30>}, {0xbe40b0, (void *)&rpp_along<0xbe40b0, 0x1c600>}, {0xbe4030, (void *)&rpp_along<0xbe4030, 0x1c604>}, {0xbe5020, (void *)rpp_read}, {0xbe4060, (void *)rpp_write}, {0xbe5360, (void *)&rpp_noted<0xbe5360>},
                {0xbe4650, (void *)&rpl_bytes_ask<0xbe4650, 3>}, {0xbe46c0, (void *)rpp_moved}}), {{0, 0, (void *)rpp_its_place}}, rpp_line, 'b'}, 'f', {}},
            {{0xb3b700, NONE, true, 1, {}, texts({small, {0xcd27d0, (void *)rpp_plain}, {0xcd23a0, (void *)rpp_put_for}, {0xb449d0, (void *)rpp_kind}, {0xb38560, (void *)&rpg_says<0xb38560>}, {0xb393e0, (void *)rpp_way}}), {}, rpp_animal, 'v'}, 't', {}},
            {{0xae6e40, NONE, true, 3, {}, texts({small, files, files_gone, {0x41c740, (void *)rpp_own_name}, {0x6af7e0, (void *)rpp_window}, IC_T(cd2b30, U), {0xbeca40, (void *)nt_kind}, {0xbecc10, (void *)rpp_known}, {0xbec5e0, (void *)nt_kind_gone}, {0x460f20, (void *)rpp_grown}, own_name, documents,
                {0xddcf39, (void *)rpn_each_gone}}), {}, rpp_chooser, 'w'}, 't', {0x13ce578, 0x10ec9e8}},
            {{0xa3cb60, 0x12f5544, true, 1, {}, texts({{0xbcdfc0, (void *)rpp_track_alloc}, IC_T(672dd0, U), {0xa39f60, (void *)&rpg_says<0xa39f60>}, own_name, documents, {0x805750, (void *)rpj_nothing}, {0xa3dc00, (void *)rpp_from_file}, {0x659770, (void *)rpo_tool}, {0x659630, (void *)&rpo_one<0x659630>},
                {0x843d60, (void *)rpp_way_of}, IC_T(4e1ca0, U, U, U), plain_gone, found, looked_at, asked, box, gone}), {}, rpp_track, 'v'}, 't', {0x12f8084}},
            {{0x69dc10, NONE, true, 3, {}, texts({{0xbcdfc0, (void *)rpp_track_alloc}, {0xdde54d, (void *)rpp_numbers}, {0x69ba20, (void *)rpp_fit}, found, asked, box, gone, {0xbb257e, (void *)&h6sv<0xbb257e, U, U, U, U>}, {0xbb25ba, (void *)rpp_choices}, {0xbb25b4, (void *)rpp_wrong}, {0xbce020, (void *)rpp_room},
                IC_T(bce060), IC_T(68eda0), IC_T(68d750), IC_T(68d620), IC_T(68ed50, U, U, U), IC_T(69b160, U, U, U), IC_T(69d460, U, U, U), IC_T(69d5a0, U)}), {}, rpp_typing, 'b'}, 't', {0x12f8420, 0x10edbb0, 0x10f2f6c, 0xf2633c}},
            {{0x7dc940, 0x12f4c64, true, 0, {}, texts({{0xbcdfc0, (void *)rpp_visitor_alloc}, handle, {0x805750, (void *)rpp_nothing}, IC_T(8055c0, U), IC_T(9d5970), {0x49c740, (void *)rpp_told}, {0x425920, (void *)&ic_single<0x425920>}, IC_T(9fb280, U), {0x7b6180, (void *)&rpp_made<0x7b6180, 0x1306cd0, U>},
                IC_T(7b4fa0, U), {0x7be2f0, (void *)&rpp_made<0x7be2f0, 0x13070cc>}, IC_T(7bc060, U), {0x8ea330, (void *)&ic_single<0x8ea330>}, IC_T(8eb6c0, U), IC_T(7ce720), IC_T(7622d0), {0xa7a100, (void *)rpp_thought}, IC_T(a79ee0), {0x947720, (void *)&rpp_made<0x947720, 0x133a270, U, U, U>}, IC_T(800860),
                IC_T(8fffe0, U), IC_T(964b80, U), IC_T(7a9550), IC_T(7d4140), IC_T(4c2370), {0xddcf39, (void *)rpm_array_gone}, IC_T(7e5100), IC_T(4749e0), IC_T(800940)}), {IC_V(0, 0, U)}, rpp_visitor, 'v'}, 't', {0x1306cd0, 0x13070cc, 0x133a270, 0x133b4cc}},
            {{0x4f26a0, 0x130bbec, true, 2, {}, {{0x5d5030, (void *)&nc_maybe<0x5d5030>}, {0x5d4fd0, (void *)&nc_maybe<0x5d4fd0>}, {0x5c6e30, (void *)&nc_maybe<0x5c6e30>}, {0xbc9460, (void *)rpp_goes}, {0xbc5eb0, (void *)rpp_same_way}, {0x4efd40, (void *)rpp_ends}, {0x4eda80, (void *)&nc_maybe<0x4eda80>}},
                {{0x40, 0x48, (void *)&rpp_half<0x5004048>}, IC_V(0x40, 0x94), {0x40, 0x84, (void *)&rpp_half<0x5004084>}}, rpp_passed, 'b'}, 't', {0x10edc78}},
            {{0x57bc40, NONE, true, 0, {}, texts({small, IC_T(643030), {0x477680, (void *)&ic_single<0x477680>}, {0x9d4c70, (void *)rpp_effects}, IC_T(6a0b20, U), IC_T(6a0560)}), {}, rpp_car, 'v'}, 't', {}},
            {{0x9a7100, NONE, true, 2, {}, texts({{0xbcdfc0, (void *)rpp_track_alloc}, small, found, gone, asked, box, put_for, is_file, {0x9a62b0, (void *)rpp_kept_as}, IC_T(6b0990)}), {}, rpp_display, 'v'}, 't', {}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const U *const a = arena<U>(0x60);
                const Result got = n.c.args == 6 ? Result{((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4], a[5])} : nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0x69dc10 || n.c.at == 0x4f26a0 || n.c.at == 0xb3b700 || n.c.at == 0xa3cb60 ? 4000 : 1500;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
