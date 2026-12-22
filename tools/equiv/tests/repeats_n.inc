// Long functions that say the same thing again and again, the fourteenth lot (forever/src/rewrite/repeats_n.cpp), on what the files before have.
#if EQUIV_PART == 1
static float rpn_real() { return (float)(int32_t)(dev_next() % 2001 - 1000) / 7; }
template <U AT> static float __thiscall rpn_float(void *self) { h6_note<AT>((U)(uintptr_t)self); return rpn_real(); }
static void *__cdecl rpn_alloc(U size) { return (size >= 0x200 || size == 0x2c) && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (at times none for a window or a field)
static int __cdecl rpn_small(U letter) { return letter >= 'A' && letter <= 'Z' ? letter + 32 : (int)letter; }
static void __stdcall rpn_each_gone(uint8_t *items, U size, U count, void(__thiscall *gone)(void *)) { while (count--) gone(items + count * size); }   // (the last first)
static void *__thiscall rpn_quiet(void *self) { return *(void **)((uint8_t *)self + 4); }   // (an object's class: how often it is asked for is not looked at)
static void rpn_ids(Rng &r, std::vector<U> ids) { for (U id : ids) *(U *)(uintptr_t)id = r.range(0, 5) ? (U)r.range(0, 2) : 3; }   // (each its own; past the last: none has it)
template <U AT> static void __thiscall rpn_reads(void *self, U *text) { h6_note<AT>((U)(uintptr_t)self), nb_note(AT, text); }
// a window of files
static U __thiscall rpn_window(void *self, U a, U b, U **first, U **kind, U whose, U saves, U **title, const U *words) {
    h6_note<0x45bb70>((U)(uintptr_t)self, a, b, whose, saves), nb_note(0x45bb70, *first), nb_note(0x45bb70, *kind), nb_note(0x45bb70, *title), dev_note(0x45bb70, words[0]);
    return ic_p(ic_part_at(dev_next() % 6));
}
static void rpn_route(Rng &r) {
    U n = 0;
    for (U at : {0x114u, 0x118u, 0x140u, 0x144u}) ic_self(at) = ic_p(0x1d000 + n++ * 0x10);
    ic_self(0x148) = r.range(0, 4) ? ic_p(0x1c000) : 0, *arena<U>(0x1c0dc) = r.range(0, 3) ? ic_p(ic_part_at(r.range(0, 5))) : 0, *(U *)0x12f83f0 = r.next();
    arena<U>(0x60)[0] = r.range(0, 5) ? (U)r.range(0x14, 0x15) : (U)r.range(0x12, 0x17), arena<U>(0x60)[1] = ic_p(0x1d000 + (U)r.range(0, 4) * 0x10);
}
// a guest's parts
static const char *const RPN_WORDS[] = {"Part", "Palette", "RideIntensity", "PART", "palette", "Child", "Teenage", "Adult", "adult", "Male", "Female", "FEMALE", "Head", "Body", "Legs", "SwimSuitBody", "SwimSuitLegs", "legs", "Skin", "UpperClothing", "LowerClothing",
    "UpperSwimSuit", "LowerSwimSuit", "Par", "Partx", "", "Part", "Palette", "Part", "Palette"};
static U __thiscall rpn_finds(void *self, U **text) { h6_note<0x497890>((U)(uintptr_t)self), nb_note(0x497890, *text); return (dev_next() & ~0xffu) | (dev_next() % 7 != 0); }
static U __thiscall rpn_word(void *self, U **text) {
    h6_note<0x497d60>((U)(uintptr_t)self), nb_note(0x497d60, *text);
    if (dev_next() % 9 == 0 || *arena<U>(0x2c) > 0x11000) return 0;
    *text = re_text(re_one_of(RPN_WORDS));
    return dev_next() | 1;
}
static U __thiscall rpn_number(void *self, U *to) { h6_note<0x497a20>((U)(uintptr_t)self, (U)(uintptr_t)to); if (dev_next() % 3 == 0) return dev_next() & ~0xffu; *to = dev_next(); return dev_next() | 1; }
static void rpn_member(Rng &r) {
    arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = ic_p(0x1c100), rc_noise(r, 0x1c100, 0x1c180);
    for (U i = 0; i < 6; i++) re_text_at(r, 0x1c200 + i * 0x40, "was"), *arena<U>(i ? 0x1c108 + i * 4 : 0x1c100) = ic_p(0x1c200 + i * 0x40);
}
// ways in
static void rpn_ways(Rng &r) {
    ic_self(0x74) = ic_p(0x1c000), *arena<U>(0x1c044) = (U)r.range(-1, 4), *arena<U>(0x1c048) = ic_p(0x1c100), *arena<U>(0x1c210) = (U)r.range(1, 3), *arena<U>(0x1c214) = (U)r.range(1, 3);
    for (U i = 0; i < 10; i++) *arena<U>(0x1c100 + i * 4) = (U)r.range(0, 2);
    for (int k = 0; k < 6; k++) ic_part(k, 0x64) = (U)r.range(0, 1), ic_part(k, 0x68) = (U)r.range(0, 1);
    for (U i = 0; i < 2; i++) arena<U>(0x60)[i] = (U)r.range(-1, 3);
}
// something that breaks down
static void rpn_breaks(Rng &r) {
    rc_noise(r, IC_SELF, IC_SELF + 0x100), arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = r.next(), *(U *)0x10ec9e4 = r.next();
    for (U at : {0x1c000u, 0x1c100u}) *arena<U>(at) = ic_p(IC_TABLES), *arena<U>(at + 4) = ic_p(IC_CLASSES + (U)r.range(0, 9) * 0x20);   // (its flag is in the class's address: known when that is not on a 0x100)
    arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(0x1c000) : 0, *(U *)0x130b5f0 = ic_p(0x1c100);
}
static void *__thiscall rpn_class(void *self) { dev_note(0x1c2, h6_at(self)); return *(void **)((uint8_t *)self + 0x20); }   // (a maker's class, away from its flag)
// a visitor and a group
static void rpn_visitor(Rng &r) {
    rc_same_ids(0x12f4c64, {0x130654c}), nt_handles(), rc_noise(r, 0x1d000, 0x1d600);
    rpm_linked(IC_SELF + 0x1a4, 0x1c800), rpm_linked(0x1d1bc, 0x1c840), rpm_linked(0x1d55c, 0x1c880);
    arena<U>(0x60)[0] = ic_p(0x1d000), *arena<U>(0x1d190) = r.range(0, 1) ? 4 : (U)r.range(0, 1) * 0x10, *arena<U>(0x1d194) = (U)r.range(1, 2), ic_self(0x7c) = r.range(0, 1) ? 0x10 : (U)r.range(9, 12);
    for (U at : {0x80u, 0xacu, 0x1c0u}) ic_self(at) = r.next();
    ic_self(0x9c) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), *arena<U>(0x1c008) = r.range(0, 9), *arena<U>(0x1c048) = r.range(0, 9), *arena<U>(0x1c088) = r.range(0, 9);
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x560, true);
    for (U i = 0; i < 5; i++) ic_hold(r, IC_ITEMS + i * 0x14 + 4, false);
}
// wheels
static U __thiscall rpn_bone(void *self, U **name) { h6_note<0x7000010>((U)(uintptr_t)self), nb_note(0x7000010, *name); return dev_next(); }
static float *__thiscall rpn_placed(void *self, float *, U which) {
    h6_note<0x7000011>((U)(uintptr_t)self, which);
    float *const to = arena<float>(0x1c300);
    for (int i = 0; i < 16; i++) to[i] = rpn_real();
    return to;
}
static void __thiscall rpn_turned(U *to, const U *across, const U *along) {
    for (int i = 0; i < 3; i++) dev_note(0xbed590, across[i]), dev_note(0xbed590, along[i]);
    for (int i = 0; i < 12; i++) if (i % 4 != 3) dev_note(0xbed590, to[i]), to[i] = dev_next();
    dev_note(0xbed590, to[12]);
}
// films
static const char *const RPN_FILMS[] = {"Intro.wmv", "Intro_640x480x15.wmv", "Other.wmv", "INTRO.x.wmv", "Intro", "intro.wmv"};
static U **__thiscall rpn_its_name(void *self, U **to) { h6_note<0x700000c>((U)(uintptr_t)self), *to = re_text(re_one_of(RPN_FILMS), true); return to; }
static U __fastcall rpn_sized(U **name, U **stem, int32_t *wide, int32_t *high, int32_t *second) {
    static const int32_t WIDE[] = {640, 800, 700, 320, 1024}, HIGH[] = {480, 600, 500, 240, 768};
    static const char *const STEMS[] = {"Intro", "intro", "Other", "Intr"};
    nb_note(0x46b250, *name), nb_note(0x46b250, *stem);
    if (dev_next() % 3 == 0) return dev_next() & ~0xffu;
    *stem = re_text(re_one_of(STEMS)), *wide = WIDE[dev_next() % 5], *high = HIGH[dev_next() % 5], *second = (int32_t)(dev_next() % 40);
    return dev_next() | 1;
}
static void rpn_films(Rng &r) {
    rpl_folder(r), *arena<void *>(0x1c12c) = (void *)rpn_its_name, re_text_at(r, 0x1c300, "Intro"), *arena<U>(0x1c380) = ic_p(0x1c300), arena<U>(0x60)[0] = ic_p(0x1c3c0), arena<U>(0x60)[1] = ic_p(0x1c380);
    *(U *)0x13d0db8 = ic_p(0x1c400), *arena<U>(0x1c71c) = r.range(0, 1) ? (U)r.range(0, 255) : (U)r.range(1, 255) << 8;
}
// what a visitor is told
static long double __fastcall rpn_ground(const U *here, U a, U b) { for (int i = 0; i < 3; i++) dev_note(0x7c22e0, here[i]); h6_note<0x7c22e0>(a, b); return (long double)*(const float *)&here[1] - 0.1f + (long double)(int32_t)(dev_next() % 5 - 2) / 64; }
static void rpn_told(Rng &r) {
    rpn_ids(r, {0x12f4c64, 0x130654c}), ic_hold(r, IC_SELF + 0x1c0, true), rc_noise(r, IC_SELF + 0x50, IC_SELF + 0x90), rc_noise(r, IC_SELF + 0x240, IC_SELF + 0x270);
    ic_self(0) = ic_p(0x1f000), *arena<void *>(0x1f004) = *arena<void *>(IC_TABLES + 4) = (void *)rpn_quiet, ic_self(4) = r.range(0, 5) ? ic_p(IC_CLASSES + (U)r.range(0, 7) * 0x20) : 0;
    *arena<void *>(0x1f13c) = (void *)&h6tv<0x700013c>, *arena<void *>(0x1f138) = (void *)&h6tv<0x7000138, U>;
    arena<U>(0x60)[0] = r.range(0, 5) ? ic_one_of(r, 0u, 1u, 2u, 4u, 5u, 6u, 13u, 13u, 13u, 14u, 0x100u) : ic_one_of(r, 3u, 7u, 12u, 15u, 0xffu, 0x101u, ~0u), arena<U>(0x60)[1] = r.range(0, 1) ? (U)r.range(0, 2) : ic_p(ic_part_at(r.range(0, 5)));
    ic_self(0x190) = (U)r.range(7, 11), ic_self(0x318) = r.next(), *arena<U>(0x1c454) = r.next(), *arena<U>(0x1c42c) = r.next();
    for (int k = 0; k < 6; k++) for (U at = 0x70; at < 0xb0; at += 4) *(float *)&ic_part(k, at) = (float)r.range(-999, 999) / 7;
}
// what is thought
static U __stdcall rpn_mood(U how) { dev_note(0x4ff4a0, how), *arena<U>(0x1c208) = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0; return ic_p(0x1c200); }
static U **__fastcall rpn_written(U **to, const char *how, U value) { ra_letters(0xcd2520, how), dev_note(0xcd2520, value); const char t[3] = {(char)('0' + value % 10), (char)('a' + value / 10 % 26), 0}; *to = re_text(t); return to; }
// news
static void rpn_let_go(U at, U *ref) {   // a reference given for good
    dev_note(at, ref[0]), dev_note(at, h6_at((void *)(uintptr_t)ref[1])), dev_note(at, ((U *)(uintptr_t)ref[1])[2]), dev_note(at, ref[4] == (U)(uintptr_t)ref);
    dev_note(at, ((U *)(uintptr_t)ref[3])[0] == (U)(uintptr_t)(ref + 2) && ((U *)(uintptr_t)ref[2])[1] == (U)(uintptr_t)(ref + 2));
    ((U *)(uintptr_t)ref[3])[0] = ref[2], ((U *)(uintptr_t)ref[2])[1] = ref[3];
}
struct RpnReference { U words[5]; };
static U __thiscall rpn_known(void *self, U what, RpnReference about, RpnReference by) { h6_note<0x49c4a0>((U)(uintptr_t)self, what), rpn_let_go(0x49c4a1, about.words), rpn_let_go(0x49c4a2, by.words); return dev_next() % 5 ? dev_next() >> 1 : ~0u; }
static void __thiscall rpn_last(void *self, const U *ref, U kind) { h6_note<0x7a8da0>((U)(uintptr_t)self, kind), dev_note(0x7a8da0, ref[0]), dev_note(0x7a8da0, h6_at((void *)(uintptr_t)ref[1])), dev_note(0x7a8da0, ref[4] == (U)(uintptr_t)ref); }
static U __fastcall rpn_kind(U what) { h6_note<0x7ad8a0>(what); return dev_next() % 8 ? dev_next() % 0x50 : 0x38; }
// (what is given in place: made there by an assembled caller, as each knows where it is)
extern "C" uint32_t __cdecl call_in_place(uintptr_t fn, void *self, uint32_t bytes, void(__cdecl *fill)(uint8_t *area, void *context), void *context);
static void __cdecl rpn_give(uint8_t *area, void *) {
    U *const a = (U *)area;
    a[0] = arena<U>(0x60)[0];
    for (U k = 0; k < 2; k++) {
        U *const ref = a + 1 + k * 5, handle = arena<U>(0x60)[1 + k], *const head = *(U **)(uintptr_t)(handle + 0x20);
        ref[0] = 0xf26ae0, ref[1] = handle, ref[2] = head[0], ref[3] = (U)(uintptr_t)head, ref[4] = (U)(uintptr_t)ref;
        ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)(ref + 2), head[0] = (U)(uintptr_t)(ref + 2);
    }
}
static void rpn_news(Rng &r) {
    rpn_ids(r, {0x13cdf10, 0x12f4c64, 0x13d0680, 0x13ce968}), nt_handles(), arena<U>(0x60)[0] = ic_p(0x1c600), *arena<void *>(IC_TABLES + 4) = (void *)rpn_quiet;
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 2) ? *arena<U>(IC_HANDLES + (U)r.range(0, 9) * 0x10 + 0xc) : 0, *arena<U>(0x1c008 + k * 0x40) = r.range(1, 9);
    for (U i = 0; i < 2; i++) arena<U>(0x60)[1 + i] = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
    for (int k = 0; k < 6; k++) ic_part(k, 0xd0) = (U)r.range(-1, 4);
    for (U at : {0xe0u, 0x100u, 0x120u, 0x140u}) *arena<U>(0x7000 + at) = 0;
    for (int k = 0; k < 4; k++) *arena<U>(0x7010 + k * 0x20 + 0xd0) = (U)r.range(-1, 2);
}
// views
static void __thiscall rpn_view(void *self, U from) { h6_note<0x8e6150>((U)(uintptr_t)self, from); for (U at = 0xe0; at < 0x110; at += 4) *(float *)((uint8_t *)self + at) = (float)(dev_next() % 2); }
static void rpn_views(Rng &r) {
    rc_noise(r, IC_SELF, IC_SELF + 0x1d0), *(U *)0x1103b6c = ic_p(0x1c000), *(U *)0x10ed780 = (U)r.range(-1, 1);
    for (U i = 0; i < 2; i++) arena<U>(0x60)[i] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U at = 0x20; at < 0x2c; at += 4) *arena<float>(IC_SELF + at) = (float)r.range(0, 1);
    ic_self(0x1c0) = r.range(0, 3) ? ic_p(0x1c700) : 0, *arena<U>(0x1c700) = ic_p(0x1c720), *arena<void *>(0x1c72c) = (void *)&h6tv<0x700000d>;
    ic_self(0x118) = ic_p(0x1c800), ic_self(0x124) = (U)r.range(-1, 3), rc_noise(r, 0x1c800, 0x1cbc0);
    for (U i = 0; i < 3; i++) *arena<uint8_t>(0x1c800 + i * 0x130) = (uint8_t)r.range(0, 1);
}
// put down
static U *__thiscall rpn_key(U *to, U a, U b, U c, U d) { h6_note<0xbd1940>(0, a, b, c, d); for (int i = 0; i < 5; i++) to[i] = dev_next(); return to; }
static U __thiscall rpn_drag(void *self, U a, U b, U owner, U at, U held, const U *first, const U *second) { h6_note<0x683060>((U)(uintptr_t)self, a, b, owner, at, held); for (int i = 0; i < 5; i++) dev_note(0x683060, first[i]), dev_note(0x683060, second[i]); return dev_next(); }
static float __thiscall rpn_angle(void *self, U at) { h6_note<0xa99c10>((U)(uintptr_t)self, at); return rpn_real(); }
static void rpn_put(Rng &r) {
    nt_handles(), rpm_linked(IC_SELF + 0x144, 0x1c800), rpm_linked(IC_SELF + 0x160, 0x1c840), rc_same_ids(0x13ce3bc, {0x130b5c8, 0x13cdfc4});
    rpn_ids(r, {0x13ce3d8, 0x1310f90}), *(U *)0x1305dd8 = r.range(0, 1) ? ic_p(0x1c600) : 0, *(U *)0x13cdfe4 = r.next();
    *arena<U>(0x1c658) = (U)r.range(-3, 9), *arena<U>(0x1c668) = r.next(), arena<U>(0x60)[0] = ic_p(0x1c700), *arena<U>(0x1c700) = r.next(), *arena<U>(0x1c704) = r.next();
    ic_self(0x1b4) = r.range(0, 3) ? ic_p(ic_part_at(r.range(0, 5))) : 0, ic_self(0x1c0) = r.next(), ic_self(0x124) = (U)r.range(-1, 1), *arena<uint8_t>(IC_SELF + 0x220) = (uint8_t)r.range(0, 1);
    for (int k = 0; k < 6; k++) ic_part(k, 0x104) = (U)r.range(-1, 9), ic_part(k, 0x90) = (U)r.range(-1, 2);
}
// coasters
static const char *const RPN_FILES[] = {"a.td6", "b.TD4", "b.td5", ".td6", "x.td6", "abc", "..", ".", "WINNT", "winnt", "RECYCLED", "RECYCLER", "Games", "c.tx4", "c.dt4", "ctd4x", "yy.Td6", "z_td6", "q.td4", "c.sd6"};
static U **__thiscall rpn_file(void *self, U **to) { h6_note<0x700000e>((U)(uintptr_t)self), *to = re_text(re_one_of(RPN_FILES), true); return to; }
static void __fastcall rpn_brought(U **to, U **from) { nb_note(0xa3b690, *to), nb_note(0xa3b690, *from); }
static void rpn_coasters(Rng &r) {
    rpl_folder(r), *arena<void *>(0x1c12c) = (void *)rpn_file, *arena<void *>(0x1c130) = (void *)&rpl_goes<0x700001f, 2>;
    re_text_at(r, 0x1c300, "C:\\Old"), arena<U>(0x60)[0] = ic_p(0x1c300);
    ic_self(0x16c) = ic_p(0x1c400), *arena<U>(0x1c400) = *arena<U>(0x1c404) = ic_p(0x1c410), *arena<U>(0x1c410) = *arena<U>(0x1c414) = ic_p(0x1c400);
    ic_self(0x18c) = r.next(), ic_self(0x19c) = r.next(), ic_self(0x188) = r.next(), rc_noise(r, 0x8000, 0xb000);
}
// the music
static U __thiscall rpn_opened(U *file, U **name, U writes) { re_note_bytes(0xbe5fd0, *name), dev_note(0xbe5fd0, writes), file[0] = dev_next(); return dev_next(); }
static void __thiscall rpn_wrote(const U *file, const char *what, U count) { dev_note(0xbe4060, file[0]), dev_note(0xbe4060, count); for (U i = 0; i <= count; i++) dev_note(0xbe4060, (uint8_t)what[i]); }
static void rpn_music(Rng &r) {
    static const char *const SONGS[] = {"Rock", "My Song", "", "x"}, *const FOLDERS[] = {"A", "Music\\B", ""};
    ic_self(0x34) = (U)r.range(-1, 2), ic_self(0x30) = ic_p(0x1c000), *arena<uint8_t>(IC_SELF + 0x50) = (uint8_t)r.next();
    for (U i = 0; i < 2; i++) {
        const U nodes = 0x1c100 + i * 0x80;
        const U count = (U)r.range(0, 3);
        *arena<U>(0x1c000 + i * 4) = ic_p(0x1c020 + i * 0x10), *arena<U>(0x1c020 + i * 0x10) = ic_p(ic_part_at((int)i)), *arena<U>(0x1c024 + i * 0x10) = ic_p(nodes);
        for (U k = 0; k <= count; k++) {
            const U song = 0x1c400 + (i * 4 + k) * 0x100;
            *arena<U>(nodes + k * 0x10) = k < count ? ic_p(nodes + (k + 1) * 0x10) : 0, *arena<U>(nodes + k * 0x10 + 8) = ic_p(song);
            re_text_at(r, song + 0x10, SONGS[r.range(0, 3)]), re_text_at(r, song + 0x80, FOLDERS[r.range(0, 2)]);
            *arena<U>(song) = ic_p(song + 0x10), *arena<U>(song + 8) = ic_p(song + 0x80), *arena<U>(song + 4) = (r.next() & ~0xffu) | (U)r.range(0, 1);
        }
    }
}
// stations
static U __thiscall rpn_counted(void *self, U *what) { h6_note<0x87f320>((U)(uintptr_t)self), dev_note(0x87f320, what[0]), dev_note(0x87f320, what[1]), dev_note(0x87f320, what[2]), what[2] = dev_next(); return dev_next(); }
static void rpn_stations(Rng &r) {
    rc_same_ids(0x12f5338, {0x130b5c8, 0x1309020}), rpn_ids(r, {0x1310f90, 0x130bbec}), nt_handles(), rpm_table(0x138, (void *)&rpk_few<0x7000138, 4>);
    for (U at : {0x208u, 0x1d0u, 0x1ecu, 0x2c4u, 0x2e0u}) ic_keep(r, IC_SELF + at, true);
    ic_self(0x224) = r.next(), ic_self(0x2b4) = r.range(0, 1) | r.range(0, 1) << 8, ic_self(0x2bc) = (U)r.range(-1, 1), ic_self(0xe4) = r.next(), ic_self(0x164) = r.next();
    *(U *)0x1305dd8 = r.range(0, 1) ? ic_p(0x1c600) : 0, *arena<U>(0x1c668) = r.next(), *arena<U>(0x1c5c0) = r.next();
    ic_self(0x294) = ic_p(0x1c700), *arena<U>(0x1c728) = (U)r.range(3, 4), *arena<U>(0x1c72c) = (U)r.range(3, 4), ic_self(0x260) = ic_p(ic_part_at(r.range(0, 5)));
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, false), ic_part(k, 0x84) = r.range(0, 2) ? r.next() : 0;
    const U count = (U)r.range(0, 4);
    for (U i = 0; i <= count + 1; i++) {   // (its head, the visitors, its end)
        const U node = 0x1c800 + i * 0x10, visitor = 0x1c900 + i * 0x40;
        *arena<U>(node) = i <= count ? ic_p(node + 0x10) : 0, *arena<U>(node + 4) = i ? ic_p(node - 0x10) : 0, *arena<U>(node + 8) = r.range(0, 5) ? ic_p(visitor) : 0;
        rpm_linked(visitor, 0x1cb00 + i * 0x40), ic_keep(r, visitor + 4, true);
    }
}
static U __fastcall rpn_waiting(U self) { h6_note<0x557bc0>(self); return ic_p(0x1c800); }
#else
    {
        const U NONE = 0x12f5544;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        const std::pair<uint32_t, void *> small = {0xdde005, (void *)rpn_small}, gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, files = {0xbe5570, (void *)rpl_files}, files_gone = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>};
        static const std::vector<NcCase> cases = {
            {{0x9eda70, NONE, true, 2, {}, texts({{0xbcdfc0, (void *)rpn_alloc}, {0x9f4810, (void *)&rb_one<0x9f4810, U, U, U>}, {0x9ed9c0, (void *)&rpn_reads<0x9ed9c0>}, IC_T(800860), IC_T(9ed8c0, U), {0x41cb90, (void *)rpm_picture}, {0x45bb70, (void *)rpn_window}, gone,
                IC_T(6b1330, U, U), IC_T(659c10, U, U)}), {IC_V(0, 0, U)}, rpn_route, 'b'}, 't', {0x12f83f0}},
            {{0x743500, NONE, true, 0, {}, texts({small, {0x497890, (void *)rpn_finds}, {0x497d60, (void *)rpn_word}, {0x497980, (void *)&rb_once_in<0x497980, 2>}, {0x497a20, (void *)rpn_number}, IC_T(497240)}), {}, rpn_member, 'b'}, 'f', {}},
            {{0xb888c0, 0x130bbec, false, 2, {ic_kept(0xa4)}, {{0x846ae0, (void *)&rpk_place<0x846ae0, 0x1c200>}}, {{0x40, 0x24, (void *)rpj_way}}, rpn_ways, 'b'}, 't', {}},
            {{0x835a80, 0x130ac18, true, 3, {}, texts({{0xbcdfc0, (void *)rpn_alloc}, IC_T(833a40, U, U, U), IC_T(4de7d0, U, U), IC_T(cd2b30, U), {0xbeca40, (void *)nt_kind}, IC_T(becc10, U), {0xbec5e0, (void *)nt_kind_gone}, IC_T(8088c0, U, U, U, U), IC_T(8087e0, U)}), {}, [](Rng &r) {
                rpn_breaks(r);
                for (U at : {0x1c000u, 0x1c100u}) *arena<U>(at) = ic_p(0x1c200), *arena<U>(at + 0x20) = *arena<U>(at + 4), *arena<U>(at + 4) = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0);
                *arena<void *>(0x1c204) = (void *)rpn_class;
            }, 'w'}, 't', {0x10ec9e4, 0x130b5f0}},
            {{0x7771f0, 0x12f4c64, true, 1, {ic_kept(0x1a8), ic_handles(0x60, 0x48, 0x14, 4)}, {{0x805700, (void *)nt_handle}, {0x805750, (void *)rpj_nothing}, IC_T(8055c0, U), {0x7732d0, (void *)&rb_once_in<0x7732d0, 2>}, IC_T(7cd220, U, U)}, {}, rpn_visitor, 'v'}, 't', {0x130654c}},
            {{0x5819e0, NONE, true, 0, {}, texts({{0xbed590, (void *)rpn_turned}}), {}, [](Rng &r) {
                arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = ic_p(0x1c100), rc_noise(r, 0x1c000, 0x1c040), *arena<U>(0x1c108) = ic_p(0x1c200), *arena<void *>(0x1c200) = (void *)rpn_bone, *arena<void *>(0x1c208) = (void *)rpn_placed;
            }, 'v'}, 'f', {}},
            {{0x404ba0, NONE, true, 0, {}, texts({small, files, files_gone, {0x46b250, (void *)rpn_sized}}), {}, rpn_films, 'w'}, 'f', {0x13d0db8}},
            {{0x7cfee0, 0x12f4e84, false, 2, {ic_kept(0x2c0)}, {IC_T(7c3100), IC_T(7cab60), IC_T(4d18c0), IC_T(7cf180, U), IC_T(7cd220, U, U), {0x4712b0, (void *)&nc_maybe<0x4712b0>}, {0x758b10, (void *)&nc_maybe<0x758b10>}, IC_T(7c7d60, U), {0x40a090, (void *)&rpl_one<0x40a090, 0x1c400>},
                {0x40a010, (void *)&rpl_one<0x40a010, 0x1c500>}, IC_T(800860), {0x7c22e0, (void *)rpn_ground}, IC_T(759690, U, U)}, {}, rpn_told, 'b'}, 't', {0x12f4c64, 0x130654c}},
            {{0xaf3000, 0x1341354, true, 0, {ic_kept(0x60), ic_keeps(0x54, 0x58, 0x1c, 4), ic_keeps(0x4c, 0x50, 0x1c, 4)}, {{0xbcdfc0, (void *)re_alloc}, {0x9905e0, (void *)&rb_one<0x9905e0, U, U, U>}, {0x805700, (void *)nt_handle}, {0x98bc00, (void *)&rb_put<0x98bc00>}, {0x40f730, (void *)nt_plain_gone},
                IC_T(af2490, U), {0x4a47b0, (void *)&ne_put<0x4a47b0>}, IC_T(8055c0, U), IC_T(4a61f0, U), IC_T(800860)}, {}, [](Rng &r) { nt_handles(), rc_same_ids(0x1341354, {0x13ce600}); *arena<uint8_t>(IC_SELF + 0x74) = 1, ic_self(0x70) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0; }, 'v'}, 't', {0x13ce600}},
            {{0x7e22e0, NONE, true, 1, {}, texts({{0x7739d0, (void *)&rpn_float<0x7739d0>}, {0x758c30, (void *)&rpn_float<0x758c30>}, {0x4ff4a0, (void *)rpn_mood}, {0xcd2520, (void *)rpn_written}}), {}, [](Rng &r) {
                const int which = r.range(1, 3);   // (with neither, the game reads what was never set)
                ic_self(0x118) = which & 1 ? ic_p(ic_part_at(r.range(0, 5))) : 0, ic_self(0x114) = which & 2 ? ic_p(ic_part_at(r.range(0, 5))) : 0, arena<U>(0x60)[0] = ic_p(0x1c000), *(U *)0x1103b9c = (U)(r.range(0, 3) > 0) * r.next();
            }, 'w'}, 't', {0x1103b9c}},
            {{0x7aae80, 0x13cdf10, true, 10, {}, {{0x7ad8a0, (void *)rpn_kind}, {0x40f730, (void *)nt_plain_gone}, {0x805750, (void *)rpj_nothing}, {0x805700, (void *)nt_handle}, {0x49c4a0, (void *)rpn_known}, {0xa89450, (void *)&nc_maybe<0xa89450, U>}, {0x7a8da0, (void *)rpn_last}, IC_T(8055c0, U)}, {}, rpn_news, 'v'}, 't',
                {0x12f4c64, 0x13d0680, 0x13ce968}},
            {{0x8e84d0, NONE, true, 2, {}, {{0x8e6150, (void *)rpn_view}}, {}, rpn_views, 'v'}, 't', {0x1103b6c, 0x10ed780}},
            {{0xa9c040, 0x13ce3bc, true, 1, {ic_kept(0x148), ic_kept(0x164), ic_kept(0x180), ic_kept(0x19c), ic_kept(0x12c)}, {{0xbcdfc0, (void *)rpm_alloc}, {0xa97800, (void *)&rb_once_in<0xa97800, 3, U, U>}, {0x6c1da0, (void *)&rpl_one<0x6c1da0, 0x1c600>}, IC_T(6bdf10), IC_T(6bce00, U, U, U, U), IC_T(6c2090),
                IC_T(82fc00, U), {0x8294a0, (void *)&rpg_takes<0x8294a0>}, IC_T(a97f70, U), {0xa9f090, (void *)&nc_maybe<0xa9f090, U>}, IC_T(abf250, U, U, U, U), {0x805750, (void *)rpj_nothing}, IC_T(8055c0, U), IC_T(a9b950, U), {0xa99c10, (void *)rpn_angle}, {0xbd1940, (void *)rpn_key},
                {0x683060, (void *)rpn_drag}, IC_T(a9a4c0, U)}, {}, rpn_put, 'v'}, 't', {0x130b5c8, 0x13cdfc4, 0x13ce3d8, 0x1310f90, 0x1305dd8, 0x13cdfe4}},
            {{0xa3b860, NONE, true, 1, {}, texts({small, files, files_gone, {0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, {0xbe45e0, (void *)&rpl_bytes_ask<0xbe45e0, 2>}, {0xa3b690, (void *)rpn_brought}, {0xddcf39, (void *)rpn_each_gone}}), {}, rpn_coasters, 'v'}, 't', {}},
            {{0x53cd30, NONE, true, 0, {}, texts({{0x4040f0, (void *)rh_word}, gone, {0x53cba0, (void *)&rpk_named<0x53cba0>}, {0x458150, (void *)&re_named<0x458150>}, {0x458820, (void *)&re_named<0x458820>}, {0xbe5fd0, (void *)rpn_opened}, {0xbe4060, (void *)rpn_wrote},
                {0xbe5360, (void *)&re_struct_gone<0xbe5360>}, {0xbe4f30, (void *)&re_struct_gone<0xbe4f30>}}), {}, rpn_music, 'v'}, 't', {}},
            {{0x539090, 0x12f5338, true, 0, {}, {{0xbcdfc0, (void *)rpm_alloc}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0x55b870, (void *)&rb_one<0x55b870, U, U, U>}, {0x805700, (void *)nt_handle}, {0x530fe0, (void *)&rb_put<0x530fe0>}, {0x40f730, (void *)nt_plain_gone}, IC_T(4c1d20), {0x6c1da0, (void *)&rpl_one<0x6c1da0, 0x1c600>},
                IC_T(800860), IC_T(8826f0, U), IC_T(55c0f0, U), IC_T(55bc50, U), IC_T(536c90), {0x558f80, (void *)&nc_maybe<0x558f80>}, {0x559040, (void *)&nc_maybe<0x559040>}, IC_T(55ac90, U), IC_T(55ad30, U), IC_T(860530, U), {0x827eb0, (void *)&rpk_place<0x827eb0, 0x1c500>}, {0x8839b0, (void *)&rpl_one<0x8839b0, 0x1c600>},
                {0x87f320, (void *)rpn_counted}, {0x532930, (void *)&nc_maybe<0x532930, U>}, IC_T(737ce0, U), {0x557bc0, (void *)rpn_waiting}, {0x7ce670, (void *)&rb_once_in<0x7ce670, 2, U>}, IC_T(8055c0, U), {0xbb3e70, (void *)rpj_sides}, IC_T(5376c0, U), IC_T(537760, U), IC_T(55b5f0, U),
                {0x4c3610, (void *)&rpn_float<0x4c3610>}, IC_T(4de250, U)}, {IC_V(0, 0, U)}, rpn_stations, 'v'}, 't', {0x130b5c8, 0x1309020, 0x1310f90, 0x130bbec, 0x1305dd8}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                if (n.c.args == 10) return call_in_place((uintptr_t)fn, arena<void>(IC_SELF), 0x2c, rpn_give, nullptr), Result{};
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0x743500 || n.c.at == 0x7cfee0 || n.c.at == 0xa9c040 || n.c.at == 0x539090 || n.c.at == 0x7aae80 ? 4000 : n.c.at == 0x404ba0 || n.c.at == 0xa3b860 ? 1500 : 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
