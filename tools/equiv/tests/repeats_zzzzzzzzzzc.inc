// More of the larger ones (forever/src/rewrite/repeats_zzzzzzzzzzc.cpp).
#if EQUIV_PART == 1
enum : U { B234_A = 0x14000, B234_B = 0x15000, B234_C = 0x16000, B234_D = 0x17000, B234_T = 0x1a000, B234_L = 0x1a800 };
#define B234_TEXTS {0xbcdfc0, (void *)re_alloc}, {0xbcdfd0, (void *)re_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbd0490, (void *)re_empty}
// things of a kind together
static void b234_models(Rng &r, U most) {
    for (U k = 0; k < 3; k++) {
        const U model = B234_C + k * 0x40;
        *arena<U>(model + 0x18) = (U)r.range(1, (int)most), *arena<U>(model + 0x1c) = (U)r.range(0, 4) * 3 + (U)(r.range(0, 4) == 0), *arena<U>(model + 0x20) = ic_p(B234_D + k * 0x100), *arena<U>(model + 0x24) = ic_p(B234_C + 0x200 + k * 0x100);
        au_floats(r, B234_D + k * 0x100, B234_D + k * 0x100 + 0xb4, 9);
    }
}
static void b234_together(Rng &r) {
    b233_begin(r, 0), b233_screen(), *arena<U>(0x74) = (U)r.range(0, 1), rc_noise(r, 0x8000, 0xc000), b234_models(r, 5);
    *arena<U>(0x60) = (U)r.range(0, 5), ic_self(0x140) = ic_p(B234_A), *(uint8_t *)0x130bc95 = (uint8_t)r.range(0, 1);
    for (U k = 0; k < 5; k++) {
        const U thing = B234_A + 0x100 + k * 0x100;
        *arena<U>(B234_A + k * 4) = ic_p(thing), au_floats(r, thing, thing + 0x30, 9), *arena<U>(thing + 0x30) = ic_p(B234_C + (U)r.range(0, 2) * 0x40), *arena<U>(thing + 0x50) = (U)r.range(0, 5);
    }
}
static void __cdecl b234_at_once(U to, U from, U many, const U *place, U colour) { h6_note<0x856830>(to, from, many, colour); for (U k = 0; k < 16; k++) dev_note(0x856830, place[k]); }
static void __stdcall b234_one_by_one(U many, const U *place, U to, U from, U colour) { h6_note<0x856900>(to, from, many, colour); for (U k = 0; k < 16; k++) dev_note(0x856900, place[k]); }
__attribute__((naked)) static void b234_one_by_one_given() { __asm__("pushl 12(%%esp)\n\tpushl 12(%%esp)\n\tpushl 12(%%esp)\n\tpushl %%ecx\n\tpushl %%eax\n\tcall %c0\n\tret $12" : : "i"(b234_one_by_one)); }
static void b234_gathered(Rng &r) {
    b233_begin(r, 0), b233_screen(), *arena<U>(0x74) = (U)(r.range(0, 3) != 0), rc_noise(r, 0x8000, 0xc000), b234_models(r, r.range(0, 1) ? 0x10000 : 9), *(uint8_t *)0x130bc95 = (uint8_t)r.range(0, 1);
    const U many = (U)r.range(0, 6);
    ic_self(0x3c) = ic_p(B234_A), ic_self(0x48) = many, ic_self(0x4c) = (U)r.range(0xfffe, 0x10000 + (int)r.range(0, 2)), ic_self(0x50) = (U)r.range(0xfffe, 0x10001);
    for (U k = 0; k < many; k++) {
        const U one = B234_A + k * 0x50;
        au_floats(r, one, one + 0x40, 9), *arena<float>(one + 0x40) = r.range(0, 2) ? r.real(0, 1) : (float)r.range(-1, 2), *arena<U>(one + 0x44) = (U)r.range(0, 255), *arena<U>(one + 0x48) = ic_p(B234_C + (U)r.range(0, 2) * 0x40);
    }
}
// a pool tile's pieces
static U __thiscall b234_piece_gone(U self, U how) { h6_note<7004548>(self, how); if (dev_next() % 2) ic_self(0x1ac) = 0, *arena<U>(0x1c00c) = 0; return dev_next(); }
static void b234_tile(Rng &r) {
    b233_begin(r, 0), nt_handles(), rpv_global(0x13ce028) = 0, tarn_class<0x10e00>(r, B234_A, swift_table(0), {{0, (void *)b234_piece_gone}}, 1, 0), *arena<U>(0x10e18) = 7;
    tarragon_ref(r, IC_SELF + 0x198, 0, r.range(0, 2) ? 0 : B234_A);
    ic_self(0x130) = (U)r.range(0, 9), ic_self(0x120) = (U)r.range(0, 10), ic_self(0x124) = (U)r.range(0, 12), ic_self(0x138) = (U)r.range(-4, 1), ic_self(0x138) = (U)-(int)ic_self(0x138);
    for (U k = 0; k < 4; k++) *arena<uint8_t>(IC_SELF + 0x118 + k) = (uint8_t)(r.range(0, 5) ? r.next() : 0);
}
// a track's end looked for
static uint64_t __cdecl b234_time() { dev_note(0xc1a8c0, 1); return (uint64_t)(*arena<U>(0x100) += dev_next() % 3000000); }
static void __thiscall b234_way(U self, U *list, U is_whole) {
    h6_note<0x59f3f0>(self, h6_at(list), is_whole & 0xff);
    for (U k = 0; k < 6; k++) dev_note(0x59f3f0, h6_at((U *)(uintptr_t)list[k]));
    const U many = dev_next() % 4;
    U *before = list;
    for (U k = 0; k < many; k++) {
        U *const its = arena<U>(B234_L + k * 0x10);
        its[2] = dev_next(), its[1] = (U)(uintptr_t)before, before[0] = (U)(uintptr_t)its, before = its;
    }
    before[0] = (U)(uintptr_t)(list + 3), list[3] = 0, list[4] = (U)(uintptr_t)before;
}
static U __thiscall b234_put_down(U self, U track, U a, U is_back, U what, const U *stands, const U *style, U b, U c, U d, U e, U f, U g, U h, U i) {
    for (U v : {self, track, a, is_back, what, stands[0], stands[1], stands[2], style[0], style[1], style[2], style[3], b, c, d, e, f, g, h, i & 0xff}) dev_note(0x59e600, v);
    return dev_next() % 9 ? dev_next() | 1 : 0;
}
static U __thiscall b234_offered(U self, U *sink, U is_end, U, U a, U b, U to, U its_end, U is_round, U c, U d, U e, U f, U g) {
    for (U v : {self, sink[0] == 0xf3f678 ? 1 : h6_at(sink), is_end & 0xff, a, b, to, its_end & 0xff, is_round & 0xff, c, d, e, f, g}) dev_note(0x5e8480, v);
    if (sink[0] == 0xf3f678) dev_note(0x5e8480, sink[1]), dev_note(0x5e8480, sink[2] & 0xff), dev_note(0x5e8480, sink[3]), ((uint8_t *)sink)[8] = (uint8_t)(dev_next() % 5 != 0);
    return dev_next();
}
static void b234_look(Rng &r) {
    b233_begin(r, 1), *arena<float>(0x60) = r.range(0, 3) ? r.real(0, 8) : 0, *arena<U>(0x100) = (U)r.range(0, 5000000);
    ic_self(0x60) = (U)(r.range(0, 9) == 0), *arena<float>(IC_SELF + 0x20) = r.range(0, 2) ? r.real(0, 12) : -1, *arena<float>(IC_SELF + 0x5c) = r.real(0, 3), ic_self(0x18) = ic_p(B234_C), rpq_table(B234_C, B234_T, {AUV(0, 7004549, AuAny, AuW, AuW, AuX, AuW, AuW, AuB)});
    const U many = (U)r.range(0, 5);
    ic_self(0x28) = ic_p(B234_C + 0x40), *arena<U>(B234_C + 0x44) = ic_p(B234_C + 0x80), *arena<U>(B234_C + 0x4c) = many, ic_self(0x54) = ic_p(B234_D), ic_self(0x24) = aspen_or_none(r, B234_C + 0x200), ic_self(0xc) = (U)r.range(0, 1);
    for (U k = 0; k < 6; k++) *arena<U>(B234_C + 0x80 + k * 4) = ic_p(B234_D + 0x100 + k * 0x100);
    for (U k = 0; k < 7; k++) *arena<uint8_t>(B234_D + k * 0x100 + 0x70) = (uint8_t)(r.range(0, 3) == 0);
    for (U at : {0x6cu, 0x84u}) ic_self(at) = ic_p(IC_SELF + at + 0xc), ic_self(at + 4) = 0, ic_self(at + 0xc) = 0, ic_self(at + 0x10) = ic_p(IC_SELF + at);
}
// and begun
template <U AT, U N> static U *__thiscall b234_floats(U self, U *to, U which) { h6_note<AT>(self, which & 0xff); for (U k = 0; k < N; k++) *(float *)&to[k] = (float)(int)(dev_next() % 9) / 4 - 1; return to; }
static U *__fastcall b234_flat(U *to) { dev_note(0xbc51e0, 1); for (U k = 0; k < 16; k++) to[k] = dev_next(); return to; }
static void __thiscall b234_end_of(U self, U style, U a, U b, const U *place, U c) { h6_note<0xbc9430>(self, style, a & 0xff, b & 0xff, c); for (U k = 0; k < 16; k++) dev_note(0xbc9430, place[k]); }
static U *__thiscall b234_kind(U *its, const U *place, U a, U b, U c, const U *sink, U d) { h6_note<0x59f270>(h6_at(its), a, b, c, d & 0xff, sink[0], sink[1], sink[2] & 0xff); for (U k = 0; k < 16; k++) dev_note(0x59f270, place[k]); return its; }
struct B234Piece { typedef U T; static U out(U) { return ic_p(B234_A + dev_next() % 2 * 0x400); } };
struct B234Few { typedef U T; static U out(U) { return dev_next() % 4 == 0; } };
struct B234Twin { typedef U T; static U out(U) { return dev_next() % 2 ? ic_p(B234_A + 0x400 * (dev_next() % 3)) : 0; } };
static void b234_begun(Rng &r) {
    b233_begin(r, 3);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(B234_A), a[1] = (U)r.range(0, 1), a[2] = ic_p(B234_A + (U)r.range(0, 1) * 0x400), a[3] = (U)r.range(0, 1), *arena<float>(0x74) = r.real(-1, 9), a[8] = (U)r.range(0, 1), *arena<U>(0x100) = (U)r.range(0, 5000000);
    for (U k = 0; k < 3; k++) rpq_table(B234_A + k * 0x400 + 0x40, B234_T, {AUV(0x94, 7004550, AuAny, AuW), AUV(0x24, 7004551, AuAny, AuW)}), *arena<uint8_t>(B234_A + k * 0x400 + 0x190) = (uint8_t)r.range(0, 1);
    *arena<U>(B234_D + 0xbc) = (U)(r.range(0, 2) == 0);
}
// sounds from a file
static int __stdcall b234_made_as(U what, U, U where, U as, U *to) { return h6_note<0xf26438>(what, where, as), *to = ic_p(what == 0x10461e4 ? B234_A : B234_A + 0x40), (int)(dev_next() % 5) - 1; }
static int __stdcall b234_asked(U its, U what, U *to) { return h6_note<7004552>(its, what), *to = (what != 0x10451a4 && what != 0x10451d4) || dev_next() % 7 ? ic_p(what == 0x1044df4 ? B234_A + 0x80 : B234_A + 0xc0 + what % 4 * 0x10) : 0, (int)(dev_next() % 5) - 1; }
static int __stdcall b234_takes(U its, const U *what) { dev_note(7004553, its); for (U k = 0; k < 18; k++) dev_note(7004553, what[k]); return (int)(dev_next() % 3) - 1; }
static int __stdcall b234_renders(U its, const U *path, U none) { h6_note<7004554>(its, none, path[0]); return (int)(dev_next() % 5) - 1; }
static int __stdcall b234_widened(U a, U b, const char *from, int length, uint16_t *to, int room) { h6_note<0xf260c8>(a, b, (U)length, (U)room); int k = 0; do dev_note(0xf260c8, (U)(uint8_t)from[k]), to[k] = (uint8_t)from[k]; while (from[k++]); return to[k] = 0, k; }
static int __stdcall b234_few(U its, U a, U b) { return h6_note<7004555>(its, a, b), (int)(dev_next() % 4) - 1; }
static int __stdcall b234_may(U its, U *to) { return h6_note<7004556>(its), *to = dev_next(), (int)dev_next(); }
static void __thiscall b234_placed(U self, U *to, U a, U b, U c, U its) { h6_note<0x476830>(self, a, b, c, its); for (U k = 0; k < 3; k++) to[k] = dev_next(); }
static void b234_beats(Rng &r) {
    b233_begin(r, 0);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[1] = r.next(), a[2] = r.next(), *arena<U>(0x100) = ic_p(B234_D), re_text_at(r, B234_D, r.range(0, 4) ? "a\\song.mp3" : "");
    if (r.range(0, 2) == 0) *arena<U>(B234_D + 8) = (U)r.range(8, 12);
    *(void **)0xf26438 = (void *)b234_made_as, *(void **)0xf260c8 = (void *)b234_widened;
    rpq_table(B234_A, B234_T, {{0, (void *)b234_asked}, {0xc, (void *)b234_few}, {0x34, (void *)b234_renders}}), rpq_table(B234_A + 0x40, B234_T + 0x100, {{0, (void *)b234_asked}});
    rpq_table(B234_A + 0x80, B234_T + 0x200, {{8, (void *)&knapweed_com<7004557>}, {0x10, (void *)b234_takes}});
    for (U k = 0; k < 4; k++) rpq_table(B234_A + 0xc0 + k * 0x10, B234_T + 0x300, {{0xc, (void *)b234_may}, {0x1c, (void *)&knapweed_com<7004558>}, {0x20, (void *)&knapweed_com<7004559>}});
    rpv_global(0x12f0144) = r.next(), rpv_global(0x12f0140) = (U)r.range(0, 1), rpv_global(0x10eca24) = ic_p(B234_C), *arena<U>(B234_C) = ic_p(B234_C + 0x20), rpv_global(0x10f2f6c) = r.next();
    for (U from : {0x10468e4u, 0x10463a4u, 0x1045c04u}) for (U k = 0; k < 4; k++) rpv_global(from + k * 4) = r.next();
}
static std::vector<U> b234_beats_globals() {
    std::vector<U> all = {0xf26438, 0xf260c8, 0x12f0144, 0x12f0140, 0x10eca24, 0x10f2f6c};
    for (U from : {0x10468e4u, 0x10463a4u, 0x1045c04u}) for (U k = 0; k < 4; k++) all.push_back(from + k * 4);
    return all;
}
// a square of land
static void b234_square(Rng &r) {
    b233_begin(r, 0);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(r.range(0, 9) ? 0 : -1, 4), a[1] = (U)r.range(r.range(0, 9) ? 0 : -1, 4), a[2] = (r.next() & 0xffff0000u) | (U)(uint16_t)r.range(0, 3), a[3] = r.next();
    ic_self(4) = 0, ic_self(8) = 4, ic_self(0xc) = 0, ic_self(0x14) = ic_p(B234_A), ic_self(0x20) = (U)r.range(0, 2), *arena<uint8_t>(IC_SELF + 0x24) = (uint8_t)r.range(0, 1);
    for (U k = 0; k < 25; k++) *arena<uint16_t>(B234_A + k * 6 + 2) = (uint16_t)r.range(1, 4), *arena<uint8_t>(B234_A + k * 6 + 5) = (uint8_t)r.next();
    *arena<U>(B234_B + 0x2c) = r.next(), *arena<U>(B234_B + 0x54) = ic_p(B234_B + 0x80), *arena<uint8_t>(B234_B + 0x84) = (uint8_t)r.range(2, 5), *arena<uint8_t>(B234_B + 0x85) = (uint8_t)r.range(2, 5), *arena<U>(B234_B + 0xa4) = ic_p(B234_C);
    *arena<uint8_t>(0x10258) = 5, *arena<U>(0x1025c) = ic_p(B234_D);
    for (U k = 0; k < 25; k++) {
        for (U n = 0; n < 4; n++) *arena<float>(B234_C + k * 0x18 + n * 4) = (float)r.range(0, 4) + (float)r.range(0, 1) / 2;
        *arena<U>(B234_C + k * 0x18 + 0x14) = r.range(0, 3) ? 0 : ic_p(0x10000 + (U)r.range(0, 4) * 0x10);
        for (U side = 0; side < 2; side++) *arena<U>(B234_D + k * 0x30 + side * 0x18 + 4) = (U)r.range(0, 1) * r.next(), *arena<uint8_t>(B234_D + k * 0x30 + side * 0x18 + 0x14) = (uint8_t)(r.range(0, 2) ? 0 : r.next());
    }
    for (U k = 0; k < 20; k++) *arena<float>(0x10000 + k * 4) = (float)r.range(0, 4);
    for (U k = 0; k < 4; k++) *(float *)(uintptr_t)(0x10f0af4 + k * 4) = (float)k / 2;
    *(float *)0x10f0af0 = (float)r.range(0, 2);
}
// a list of pictures
static void __thiscall b234_window(U self, U maker, U **text) { h6_note<0x6af7e0>(self, maker), nb_note(0x6af7e0, *text); }
static U *__thiscall b234_icon(U *its, U name, U where) { return h6_note<0xbd1620>(name, where), its[0] = 0xf27000, its[2] = dev_next(), its; }
static U __thiscall b234_picture(U self, U a, U b, U c, U d, U picture, U e) { return h6_note<0xbfcf40>(self, a, b, c, d, picture, e), self; }
static void b234_pictures(Rng &r) {
    b233_begin(r, 0), nt_handles(), rpv_global(0x1341418) = ic_p(B234_A), rpv_global(0x10ec9e8) = r.next(), rpv_global(0x10f0d88) = r.next(), rpv_global(0x13d0db8) = r.next();
    *arena<U>(B234_A + 8) = r.range(0, 2) ? ic_p(B234_C) : 0, apt_byte(r, B234_A + 4, 1), apt_byte(r, B234_B + 4, 1);
    const char *const words = "Kind";
    for (U k = 0; k < 5; k++) *arena<uint16_t>(B234_C + k * 2) = (uint8_t)words[k];
    U *const a = arena<U>(0x60);
    a[0] = r.range(0, 1) ? ic_p(B234_B) : 0, a[1] = r.range(0, 1) ? ic_p(0x100) : 0, a[2] = (U)r.range(1, 300), *arena<U>(0x100) = ic_p(B234_D), re_text_at(r, B234_D, "mine");
}
// letters of a text
static const float *__thiscall b234_letter(U self, U letter, U font, U how) { h6_note<7004560>(self, letter, font, how); return dev_next() % 9 ? arena<float>(0x10000 + letter % 8 * 8) : nullptr; }
static const char *const B234_WORDS[] = {"", "a", "one two", "a bc d\nef", "long-er words here\n", "\n", "x\n\ny"};
static void b234_letters(Rng &r, U first) {   // (`first`: where a font comes among what is given)
    b233_begin(r, 0), rpv_global(0x13d0db8) = ic_p(B234_A), rpq_table(B234_A, B234_T, {{0x78, (void *)b234_letter}});
    for (U k = 0; k < 16; k++) *arena<float>(0x10000 + k * 4) = (float)r.range(0, 4) / 4;
    const U room = (U)r.range(0, 4);
    rpv_global(0x12f860c) = room ? ic_p(B234_C) : 0, rpv_global(0x12f8610) = room;
    ic_self(8) = ic_p(B234_D), *arena<float>(IC_SELF + 0x24) = r.real(0.5f, 2);
    for (U k = 0; k < 2; k++) *arena<float>(B234_D + k * 0x10 + 4) = r.real(0.1f, 2), *arena<float>(B234_D + k * 0x10 + 8) = r.real(0, 1);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[first - 2] = ic_p(0x110), a[first - 1] = ic_p(0x120), *arena<U>(0x120) = ic_p(B234_D + 0x100), re_text_at(r, B234_D + 0x100, B234_WORDS[r.range(0, 6)]);
    a[first] = r.range(0, 1) ? ic_p(B234_D + 0x10) : 0;
    for (U k = 1; k < 3; k++) *(float *)&a[first + k] = r.range(0, 2) ? r.real(0.5f, 2) : (float)r.range(-1, 0);
    a[first + 3] = (U)r.range(0, 4), a[first + 4] = (U)r.range(0, 4), a[first + 5] = (U)r.range(0, 1);
    *arena<float>(0x110) = r.real(-1, 1), *arena<float>(0x114) = r.real(-1, 1), *arena<float>(0x118) = r.real(1, 6), *arena<float>(0x11c) = r.real(1, 6), *arena<float>(0x100) = r.real(-2, 7), *arena<float>(0x104) = r.real(-2, 7);
    if (first == 4) a[1] = (U)r.range(-1, 20);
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
            {0x856d00, b234_together, b233_one, {B233_CARD}, {0x13d0db8, 0x130bc95}, 20000},
            {0x8583e0, b234_gathered, [](void *fn) { return ((void(__stdcall *)(void *))fn)(AU_SELF), 0u; }, {B233_CARD, {0x856830, (void *)b234_at_once}, {0x856900, (void *)b234_one_by_one_given}}, {0x13d0db8, 0x130bc95}, 40000},
            {0xaba180, b234_tile, b233_alone, {{0x805750, (void *)ra_no_handle}, AU(ab51d0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(ab6000, AuAny, AuW, AuW, AuW, AuW, AuW), AU(ab5f10, AuAny, AuW), AUF(bca360, AuAny, AuW, AuW, AuW)}, {0x13ce028}, 60000},
            {0x59fac0, b234_look, [](void *fn) { return ((U(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)) & 0xff; }, {{0xc1a8c0, (void *)b234_time}, AU(5d4f10, AuYes, AuW), AU(59fa20, AuAny, AuW), AU(59fa80, AuAny, AuW), {0x59f3f0, (void *)b234_way}, AU(5d4870, AuAny, AuW), AU(59a100, AuAt<B234_C + 0x300>, AuW, AuW), {0x59e600, (void *)b234_put_down}, AU(59f020, AuFirst, AuW, AuW, AuW), AU(59ed50, AuAny, AuW), {0x5e8480, (void *)b234_offered}, {0xbcdfc0, (void *)re_alloc}, AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW)}, {}, 60000},
            {0x59f520, b234_begun, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]); }, {{0xc1a8c0, (void *)b234_time}, {0xbcdfc0, (void *)re_alloc}, AU(be79b0, AuFirst, AuW, AuW, AuW), {0x5beb30, (void *)&b234_floats<0x5beb30, 3>}, {0x5c07f0, (void *)&b234_floats<0x5c07f0, 16>}, AU(5d5030, B234Piece, AuW), AU(5d4fd0, B234Piece, AuW), {0xbc51e0, (void *)b234_flat}, AU(59a2d0, AuAny, AuW), {0xbc9430, (void *)b234_end_of}, AU(bc54e0, AuUpTo<1>, AuX), AU(5be0c0, AuUpTo<1>, AuW), AU(5c6e30, B234Twin, AuW), AU(5bffe0, B234Piece, AuW), AU(5d5450, AuYes, AuW), AU(5d4950, AuAt<B234_D>, AuW), {0x5e8480, (void *)b234_offered}, {0x59f270, (void *)b234_kind}}, {}, 60000},
            {0x476b40, b234_beats, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {B234_TEXTS, AU(4410c0, AuAny, AuW), {0x476830, (void *)b234_placed}, AUC(dde54d, AuAny, AuW, AuW)}, b234_beats_globals(), 40000},
            {0x8e3690, b234_square, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {AUC(436770, AuAt<0x10200>), AUC(40a090, AuAt<B234_B>), AU(800860, AuAny, AuW), AU(8e33b0, AuAny, AuW, AuW, AuW), AU(93da00, B233Seldom, AuW, AuW, AuW, AuX, AuX), {0x8fb1f0, (void *)b233_may}, AU(41cd80, AuAt<0x10100>, AuW, AuW)}, {0x10f0af0, 0x10f0af4, 0x10f0af8, 0x10f0afc, 0x10f0b00}, 100000},
            {0x9ae410, b234_pictures, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {B234_TEXTS, {0x6af7e0, (void *)b234_window}, AU(cd2b30, AuAny, AuW, AuW), {0x805700, (void *)nt_handle}, {0x805750, (void *)ra_no_handle}, AU(cd7bb0, AuFirst, AuW), {0xbeca40, (void *)h9d_event}, AU(becc10, AuAny, AuW, AuX), AU(bec5e0, AuAny, AuX), {0xbd1620, (void *)b234_icon}, {0xbfcf40, (void *)b234_picture}, AU(bd1880, AuAny, AuX)}, {0x1341418, 0x10ec9e8, 0x10f0d88, 0x13d0db8}, 40000},
            {0x692950, [](Rng &r) { b234_letters(r, 3); }, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]); }, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {0x13d0db8, 0x12f860c, 0x12f8610}, 60000},
            {0x692cf0, [](Rng &r) { b234_letters(r, 4); }, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]), 0u; }, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {0x13d0db8, 0x12f860c, 0x12f8610}, 60000},
        });
    }
#endif
