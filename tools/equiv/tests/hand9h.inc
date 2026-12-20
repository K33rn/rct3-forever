// Hand-written batch 9h (forever/src/rewrite/hand9h.cpp): windows made whole, with hand9d.inc's and hand9f.inc's controls. The
// window is at 0x100, its arguments at 0x60, its parts (hand9g.inc) at 0x4000 on; the game's own numbers at 0x3000, each with
// where it goes.
#if EQUIV_PART == 1
static void h9h_tooltip_note(void *self, const U *found) {   // (by name, or one of the game's kept ones)
    const U at = (U)(uintptr_t)found;
    dev_note(0xbd14e0, h6_at(self)), dev_note(0xbd14e0, at > 0x12f0000 && at < 0x1400000 ? at : found[2]);
}
static void __thiscall h9h_tooltip(void *self, const U *found) { h9h_tooltip_note(self, found); }
template <uint32_t TAG> static void __thiscall h9h_point(void *self, const U *at) { for (U v : {h6_at(self), at[0], at[1]}) dev_note(TAG, v); }
template <uint32_t TAG> static void __thiscall h9h_c_text(void *self, const char *t) { dev_note(TAG, h6_at(self)), h9c_note(TAG, t); }
static U __thiscall h9h_stripe(void *self, U before) { dev_note(0x100, h6_at(self)), dev_note(0x100, before & 0xff); return dev_next() % 2 ? dev_next() : dev_next() << 8; }
static void *g_h9h_calls[80];
static void h9h_windows() {
    for (void *&c : g_h9h_calls) c = nullptr;
    g_h9h_calls[0] = (void *)h9d_destroy, g_h9h_calls[8] = (void *)&h9g_size<0xd8>, g_h9h_calls[9] = (void *)&h9g_exact<0xd9, U>;
    g_h9h_calls[61] = (void *)&h9g_size<0xdf>, g_h9h_calls[62] = (void *)&h6t<0xf8>, g_h9h_calls[63] = (void *)&h6t<0xfc>, g_h9h_calls[64] = (void *)h9h_stripe;
}
template <uint32_t TAG, class... A> static void *__thiscall h9h_made(U *self, A... a) {
    h9d_made<TAG, A...>(self, a...);
    self[0] = (U)(uintptr_t)g_h9h_calls;
    return self;
}
static U *__thiscall h9h_label(U *self, U a, U b, const U *found, U c) {
    h9f_label(self, a, b, found, c);
    self[0] = (U)(uintptr_t)g_h9h_calls;
    return self;
}
static void *__thiscall h9h_emitters(U *self, U a, U b) {
    h9d_made<0x9bbab0, U, U>(self, a, b);
    self[0x154 / 4] = (U)(uintptr_t)dev_take(0x100);
    return self;
}
static void *__thiscall h9h_typed(U *self, U a, H9cText **name, U b, U c) {
    h9d_named<0x6846f0, U, U>(self, a, name, b, c);
    self[0x130 / 4] = (U)(uintptr_t)h9c_new(true);
    return self;
}
static void *__thiscall h9h_files(U *self, U a, U b, H9cText **folder, void *on, U saves, const U *picture) {
    h9c_note(0x9bd9f0, *folder);
    for (U v : {h6_at(self), a, b, h6_at(on), saves, picture[2]}) dev_note(0x9bd9f0, v);
    h9d_window(self);
    return self;
}
static void __thiscall h9h_file_name(void *self, H9cText *t) { dev_note(0x57ac20, h6_at(self)), h9c_note(0x57ac20, t), h9d_drop(t); }
static void *__cdecl h9h_object() { dev_note(0x805750, 0); return arena<void>(0x1780); }
static void __thiscall h9h_curve(void *self, const U *at, void *a, void *b, void *c, void *d) {
    for (U v : {h6_at(self), at[0], at[1], h6_at(a), h6_at(b), h6_at(c), h6_at(d)}) dev_note(0x8dfe40, v);
}
static H9cText **__fastcall h9h_both(H9cText **out, const uint16_t *a, H9cText **b) { for (int k = 0; a && a[k]; k++) dev_note(0x442120, a[k]); h9c_note(0x442120, *b); *out = h9c_new(true); return out; }
static H9cText **__thiscall h9h_before(H9cText **a, H9cText **out, const uint16_t *b) { h9c_note(0x4420e0, *a); for (int k = 0; b && b[k]; k++) dev_note(0x4420e0, b[k]); *out = h9c_new(true); return out; }
static H9cText **__fastcall h9h_number(H9cText **out, U n) { dev_note(0xcd23d0, n); *out = h9c_new(true); return out; }
static void *__cdecl h9h_clock() { dev_note(0x444090, 0); return arena<void>(0x1380); }
// a page of the map: with a part of its own at +4, for its tab
static void *g_h9h_page[3] = {nullptr, (void *)&h6t<0xa4, U>, (void *)&h6t<0xa8, U>};
static void *__thiscall h9h_page(U *self, U a, U b, U c, U d) {
    h9h_made<0x6b7480, U, U, U, U>(self, a, b, c, d);
    self[1] = (U)(uintptr_t)g_h9h_page;
    return self;
}
static void *__thiscall h9h_map_window(U *self, U a, H9cText **name, const U *picture) {
    h9c_note(0x644170, *name), dev_note(0x644170, a), dev_note(0x644170, picture[2]);
    h9d_window(self);
    return self;
}
static U g_h9h_map[0x40200 / 4];
// one of the game's own numbers for the run
static void h9h_give(U at, U value) { U *n = arena<U>(0x3000); n[1 + 2 * n[0]] = at, n[2 + 2 * n[0]++] = value; }
static void h9h_real(U at, Rng &r, float lo, float hi) { float v = r.real(lo, hi); h9h_give(at, *(U *)&v); }
static const std::vector<uint32_t> h9h_row = {
    0x12fe338, 0x12fcefc, 0x1302fe4, 0x13039a0, 0x12fd474, 0x13048b8, 0x12fc9a0, 0x13035e8, 0x12f9394, 0x12ffb48, 0x12febc0, 0x12f9634, 0x13046a4, 0x13059c8, 0x12fe204,
    0x12fc070, 0x12fba34, 0x130507c, 0x1304b04, 0x1300b40, 0x12fdddc, 0x13015dc, 0x12f9244, 0x130076c, 0x13018b4, 0x12fbdb4, 0x12fedd4, 0x1300c3c, 0x130053c, 0x1304618,
    0x13023dc, 0x12fe664, 0x12f9d34, 0x13017f0, 0x12f8b44, 0x130ac28};
static const std::vector<uint32_t> h9h_bar = {
    0x12fcc5c, 0x12fb544, 0x12ff934, 0x12f9864, 0x1303674, 0x1305610, 0x1300c58, 0x12f8ff8, 0x12fb138, 0x1301dbc, 0x12fa62c, 0x12fd110, 0x12ff624, 0x130347c, 0x12faac4,
    0x1300e18, 0x12f9688, 0x130570c, 0x12fa8e8, 0x12f8ccc, 0x12f9ed8, 0x12fd164, 0x12fe530, 0x12f86ac, 0x13055a0, 0x12fded8, 0x12ff3a0, 0x12f951c, 0x12fddf8, 0x12fbfe4,
    0x12fc620, 0x1305418, 0x130213c, 0x12f8d04, 0x12fc054, 0x12fdc38, 0x13033f0, 0x12f9b04, 0x12fcc78, 0x13047d8, 0x130ac28};
static const std::vector<uint32_t> h9h_others = {
    0x12f83f0, 0x10ec9e8, 0x1106de0, 0x1106ddc, 0x1304c1c, 0x12fa488, 0x12f57ac, 0x13024a0, 0x1301b1c, 0x130ab64, 0x1303ccc, 0x13049b4, 0x12f9ebc, 0x12f989c, 0x1304e84,
    0x10eed48, 0x10eed40, 0x134146c, 0x1103b9c, 0x13cdea4, 0x10eeab0, 0x1313c7c, 0x10f2088, 0x10f208c, 0x13038dc, 0x12f87c4, 0x1305d94, 0x12f83e4, 0x12fb03c, 0x12fcbd0,
    0x10eed6c, 0x1106c54, 0x1305d88, 0x1305d78, 0x10ef28c};
static void h9h_set_up(Rng &r, U at, U scope, const std::vector<uint32_t> &globals) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h6_fresh(r);
    for (int k = 0x800; k < 0x4000; k++) arena<U>(0)[k] = r.next();
    arena<U>(0x2c)[0] = 0x10000;
    h9h_windows();
    h9f_scopes(r);
    U *self = arena<U>(0x100), *a = arena<U>(0x60);
    const auto window = [&r](U *w) { h9g_window(r, w), w[0] = (U)(uintptr_t)g_h9h_calls; };
    window(self);
    for (U k = 0xd4; k < 0x1b0; k += 4) {
        const U part = 0x4000 + (k - 0xd4) / 4 * 0x100;
        window(arena<U>(part));
        self[k / 4] = A(part);
    }
    window(arena<U>(0x1000));
    arena<U>(0x3000)[0] = 0;
    for (U g : globals) h9h_give(g, r.next());
    h9h_give(0x12f83f0, A(0x1000)), h9h_give(0x130ac24, r.range(0, 1));
    if (scope) h9h_give(scope, A(0x1d40));
    switch (at) {
    case 0x4d6730: a[0] = r.range(0, 3) ? A(0x1200) : 0; break;
    case 0x7e2e60: a[0] = r.next(), a[1] = r.next(), a[2] = r.range(0, 1) ? r.range(17, 21) : r.range(0, 25), a[3] = r.next(); break;
    case 0x45d090:
        arena<U>(0x1dc0)[1] = r.range(0, 1), arena<U>(0x1dc0)[2] = r.range(0, 2) ? A(0x1d80) : 0;
        h9h_give(0x1106ddc, A(0x1dc0));
        break;
    case 0x7f2a50: a[2] = r.range(0, 5) ? r.range(0, 4) : r.next(); break;
    case 0x7f1280: a[0] = A(0x1000); for (int k = 1; k < 3; k++) *(float *)&a[k] = r.real(-100, 900); break;
    case 0x7a86f0: a[0] = A(0x1000); break;
    case 0x673b90:
        for (int l = 0; l < 2; l++) {
            self[(l ? 0x124 : 0x11c) / 4] = A(0x1400 + 0x40 * l), self[(l ? 0x128 : 0x120) / 4] = r.range(0, 5) - 1;
            for (int k = 0; k < 6; k++) arena<U>(0x1400 + 0x40 * l)[k] = r.range(0, 4) ? A(0x4000 + 0x100 * r.range(0, 30)) : 0;
        }
        for (U o : {0x250, 0x241}) if (r.range(0, 1)) arena<uint8_t>(o)[0] = 0;
        if (r.range(0, 1)) self[0x144 / 4] = 0;
        {
            const int n = r.range(0, 4);
            self[0xf0 / 4] = A(0x1500);
            for (int k = 0; k <= n; k++) arena<U>(0x1500)[4 * k] = k < n ? A(0x1510 + 0x10 * k) : 0, arena<U>(0x1500)[4 * k + 2] = A(0x4000 + 0x100 * r.range(30, 50));
        }
        break;
    case 0x9beb30:
        arena<U>(0x1780)[8] = A(0x17c0), arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17c0);
        if (r.range(0, 1)) arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17d0), arena<U>(0x17d0)[0] = arena<U>(0x17d0)[1] = A(0x17c0);
        h9h_give(0x1103b9c, r.range(0, 1));
        break;
    case 0xa3ae30:
        h9h_real(0x10f2088, r, 0, 100), h9h_real(0x10f208c, r, 0, 100);
        for (U o : {0x180, 0x1a0}) if (r.range(0, 1)) self[o / 4] = 0;
        if (r.range(0, 1)) arena<uint8_t>(0x288)[0] = 0;
        break;
    case 0x6397c0: a[0] = r.next(); break;
    case 0x6b7480: a[2] = r.range(0, 2) ? 1 : r.range(0, 2), a[3] = r.next(); break;
    case 0x67faf0:
        a[2] = A(0x1200), arena<U>(0x1330)[0] = r.range(0, 5) ? A(0x1340) : 0;
        for (U o : {0x1340, 0x1354, 0x13d4}) *arena<float>(o) = r.range(0, 1) ? r.real(-9000, 30000) : (float)(r.range(0, 80) * 360);
        h9h_give(0x1106c54, r.range(0, 1) ? A(0x1300) : 0);
        break;
    case 0x6b4c00:
        arena<U>(0x1dc0)[1] = r.range(0, 1), arena<U>(0x1dc0)[2] = r.range(0, 2) ? A(0x1d80) : 0;
        h9h_give(0x1305d78, A(0x1dc0));
        for (int k = 0; k < 0x100; k++) g_h9h_map[k] = 0;
        break;
    }
}
static Result h9h_run(void *fn, U at, int arguments, const std::vector<uint32_t> &globals) {
    const U *n = arena<U>(0x3000), *a = arena<U>(0x60);
    for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
    void *self = at == 0x6b4c00 ? (void *)g_h9h_map : arena<void>(0x100);
    U got = 0;
    switch (arguments) {
    case 0: ((void(__thiscall *)(void *))fn)(self); break;
    case 1: got = ((U(__thiscall *)(void *, U))fn)(self, a[0]); break;
    case 2: got = ((U(__thiscall *)(void *, U, U))fn)(self, a[0], a[1]); break;
    case 3: got = ((U(__thiscall *)(void *, U, U, U))fn)(self, a[0], a[1], a[2]); break;
    case 4: got = ((U(__thiscall *)(void *, U, U, U, U))fn)(self, a[0], a[1], a[2], a[3]); break;
    }
    if (at == 0x7f1280 || at == 0x7a86f0) got = 0;   // (nothing given back)
    U sum = 0;
    for (U g : globals) sum = sum * 31 + *(U *)(uintptr_t)g;
    if (at == 0x6b4c00)
        for (int k = 0; k < 0x80; k++) arena<U>(0x3800)[k] = g_h9h_map[k < 0x70 ? k : 0x40180 / 4 + k - 0x70];
    return Result{got, (long double)sum};
}
#else
    {
        using H9hStub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); const std::vector<uint32_t> *globals; std::vector<H9hStub> own; };
#define H9H(AT, SCOPE, ARGUMENTS, GLOBALS, ...) \
    Case{AT, [](Rng &r) { h9h_set_up(r, AT, SCOPE, GLOBALS); }, [](void *fn) { return h9h_run(fn, AT, ARGUMENTS, GLOBALS); }, &GLOBALS, {__VA_ARGS__}}
        const H9hStub button{0x67be80, (void *)&h9d_made<0x67be80, U, U, U, U>}, named_button{0x67be80, (void *)&h9d_named<0x67be80, U, U>};
        const H9hStub slider{0x6a8d00, (void *)&h9d_made<0x6a8d00, U, U, U>}, named_slider{0x6a8d00, (void *)&h9d_named<0x6a8d00, U>};
        const H9hStub plain{0x6af7e0, (void *)&h9d_made<0x6af7e0, U, U>};
        const Case cases[] = {
            H9H(0x4d6730, 0, 1, h9h_others, plain, button, {0x7fade0, (void *)&h6t<0x7fade0, U, U>}),
            H9H(0x7e2e60, 0, 4, h9h_others, {0x6a18b0, (void *)&h9d_made<0x6a18b0, U, U, U>}, {0x7e2220, (void *)&h9d_made<0x7e2220>}),
            H9H(0x45d090, 0x1106de0, 3, h9h_others, button, named_slider, {0x6a18b0, (void *)&h9d_named<0x6a18b0, U>}),
            H9H(0x61c400, 0x12f57ac, 0, h9h_others, named_button),
            H9H(0x7f2a50, 0x130ab64, 3, h9h_others, named_button),
            H9H(0x7f1280, 0, 3, h9h_row),
            H9H(0x7a86f0, 0, 2, h9h_bar),
            H9H(0x673b90, 0, 0, h9h_others),
            H9H(0x9beb30, 0x134146c, 2, h9h_others, button, named_slider, {0x9bbab0, (void *)h9h_emitters}, {0x9c1af0, (void *)&h9d_made<0x9c1af0, U, U>},
                {0x6846f0, (void *)h9h_typed}, {0x805750, (void *)h9h_object}, {0x9bd9f0, (void *)h9h_files}, {0x57ac20, (void *)h9h_file_name}),
            H9H(0x62d2a0, 0, 0, h9h_others),
            H9H(0xa80c80, 0x13cdea4, 4, h9h_others, slider, {0x63b780, (void *)&h9d_named<0x63b780, U>}, {0xa80ab0, (void *)&h9d_made<0xa80ab0, U, U>}),
            H9H(0x8e04b0, 0x1313c7c, 3, h9h_others, button, {0x65a2d0, (void *)&h9d_named<0x65a2d0>}, {0x8dfe40, (void *)h9h_curve}),
            H9H(0xa3ae30, 0, 0, h9h_others, {0x673b90, (void *)&h6t<0x673b90>}),
            H9H(0x6397c0, 0, 1, h9h_others, plain, button, {0x65a2d0, (void *)&h9d_made<0x65a2d0, U, U>}, {0x6ab4e0, (void *)h9h_label}),
            H9H(0x6b7480, 0x1305d94, 4, h9h_others, {0x6b6ad0, (void *)&h9d_made<0x6b6ad0, U, U, U, U>}),
            H9H(0x67faf0, 0x12f83e4, 3, h9h_others, button, {0x67dac0, (void *)&h9d_named<0x67dac0, U>}, {0x444090, (void *)h9h_clock}, {0xddcdb5, (void *)h9c_print}),
            H9H(0x6b4c00, 0x1305d88, 2, h9h_others, {0x644170, (void *)h9h_map_window}, {0x6b7480, (void *)h9h_page},
                {0x6b4040, (void *)&h9h_made<0x6b4040, U, U, U, U, U>}, {0x6b5800, (void *)&h6t<0x6b5800>})};
#undef H9H
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<H9hStub> stubs = c.own;
            for (const H9hStub &s : std::vector<H9hStub>{
                     {0xbd14e0, (void *)h9h_tooltip}, {0x6ab2a0, (void *)&h9d_titled<0x6ab2a0, U, U, U>}, {0x69f710, (void *)&h9d_made<0x69f710, U, U>},
                     {0x69a280, (void *)&h9d_made<0x69a280, U, U, U, U>}, {0x68cd80, (void *)&h9d_made<0x68cd80, U, U, U, U, U, U>},
                     {0x6a43e0, (void *)&h9d_made<0x6a43e0, U, U, U>}, {0x9ae410, (void *)&h9d_made<0x9ae410, U, U, U>}, {0x9965e0, (void *)&h9d_made<0x9965e0, U, U, U, U>},
                     {0x67b710, (void *)&h6t<0x67b710, U, U, U, U, U, U, U>}, {0x67b800, (void *)&h6t<0x67b800, U, U>}, {0x67b4b0, (void *)&h6t<0x67b4b0, U, U>},
                     {0x67b4c0, (void *)&h6t<0x67b4c0, U>}, {0x67a7a0, (void *)&h6t<0x67a7a0, U>}, {0x67ab30, (void *)&h6t<0x67ab30>}, {0x41cb90, (void *)h9d_picture},
                     {0x6b1640, (void *)h9f_put}, {0x6afd40, (void *)h9g_title}, {0x6b0990, (void *)&h6t<0x6b0990>}, {0x6ad0b0, (void *)&h6t<0x6ad0b0, U>},
                     {0xbe7450, (void *)&h9d_rect<0xbe7450>}, {0x6a3e90, (void *)&h6t<0x6a3e90>}, {0x6a41d0, (void *)&h9h_point<0x6a41d0>},
                     {0x6a9e50, (void *)&h6t<0x6a9e50, U, U>}, {0xcd2b30, (void *)&h6t<0xcd2b30, U>}, {0x4535c0, (void *)&h6t<0x4535c0>},
                     {0x659d10, (void *)&h6t<0x659d10, U>}, {0x4d7e70, (void *)&h9h_c_text<0x4d7e70>}, {0x67bb20, (void *)&h9h_c_text<0x67bb20>},
                     {0x6a82d0, (void *)&h6t<0x6a82d0, U, U, U>}, {0x6a7920, (void *)&h6t<0x6a7920, U, U>}, {0x6a8300, (void *)&h6t<0x6a8300, U>},
                     {0x6ae070, (void *)h9f_tells}, {0x67b4f0, (void *)&h9d_text<0x67b4f0>}, {0x41bea0, (void *)h9f_says}, {0x442120, (void *)h9h_both},
                     {0x4420e0, (void *)h9h_before}, {0xcd23d0, (void *)h9h_number}, {0xcd23a0, (void *)h9c_take_out}, {0x9be000, (void *)&h6t<0x9be000>},
                     {0xbdbd90, (void *)&h6t<0xbdbd90>}, {0x8df9d0, (void *)&h6t<0x8df9d0>}})
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const H9hStub &o) { return o.first == s.first; })) stubs.push_back(s);
            for (const H9hStub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const H9hStub &o) { return o.first == s.first; })) stubs.push_back(s);
            std::vector<uint32_t> saved = *c.globals;
            for (uint32_t g : {0x12f83f0u, 0x130ac24u})
                if (std::none_of(saved.begin(), saved.end(), [g](uint32_t o) { return o == g; })) saved.push_back(g);
            h6_with(t, stubs, saved);
            quick(t);
        }
    }
#endif
