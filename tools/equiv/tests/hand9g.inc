// Hand-written batch 9g (forever/src/rewrite/hand9g.cpp): windows laid out by their size. The window is at 0x100 and each of
// its places from 0xD4 on holds a part of its own, with sides no float keeps exactly when they are added up.
#if EQUIV_PART == 1
static float h9g_number() { return (float)(int32_t)(dev_next() % 200000) / 7.0f - 3000.0f; }
template <uint32_t TAG> static float *__thiscall h9g_size(void *self, float *to) {
    dev_note(TAG, h6_at(self));
    to[0] = h9g_number() / 9, to[1] = h9g_number() / 9;
    return to;
}
// a number with more to it than a float has
template <uint32_t TAG, class... A> static long double __thiscall h9g_exact(void *self, A... a) {
    h6_note<TAG>((uint32_t)(uintptr_t)self, a...);
    return (long double)(int32_t)(dev_next() % 200000) / 1237.0L;
}
static U __cdecl h9g_flag() { dev_note(0x4533c0, 0); return (dev_next() & 0xffffff01u); }
static void *__thiscall h9g_screen(void *self) { dev_note(0xcc, h6_at(self)); return arena<void>(0x1300); }
static int32_t __thiscall h9g_wide(void *self) { dev_note(4, h6_at(self)); return 1004 + (int32_t)(dev_next() % 40); }
static int32_t __thiscall h9g_tall(void *self) { dev_note(8, h6_at(self)); return (int32_t)(dev_next() % 900); }
static void *__cdecl h9g_mode() { dev_note(0x440fd0, 0); void *p = dev_take(0x80); ((U *)p)[0x70 / 4] = 8 + dev_next() % 4; return p; }
static void *__cdecl h9g_land() { dev_note(0x40a090, 0); return arena<void>(dev_next() % 2 ? 0x1000 : 0x1080); }
template <uint32_t TAG, class... A> static float *__thiscall h9g_point(void *self, float *to, A... a) {
    h6_note<TAG>((uint32_t)(uintptr_t)self, a...);
    to[0] = h9g_number(), to[1] = h9g_number();
    return to;
}
static U *__thiscall h9g_picture(U *self, U a, U b) {
    for (U v : {h6_at(self), a, b}) dev_note(0x9c2d40, v);
    h9d_window(self);
    return self;
}
static void __thiscall h9g_title(U *self, const U *to) {   // (as h9f_resize)
    h9d_rect<0x6afd40>(self, to);
    for (int k = 0; k < 4; k++) self[0x7c / 4 + k] = to[k];
}
static void *g_h9g_calls[64];
static void h9g_window(Rng &r, U *w) {
    w[0] = (U)(uintptr_t)g_h9g_calls;
    float *s = (float *)w + 0x7c / 4;
    for (int k = 0; k < 2; k++) s[k] = r.real(-400, 900), s[k + 2] = s[k] + r.real(1, 900);
}
// what is different with each: 0x1000 on is what they look at
static void h9g_set_up(Rng &r, U at) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h6_fresh(r);
    for (int k = 0x800; k < 0x4000; k++) arena<U>(0)[k] = r.next();
    arena<U>(0x2c)[0] = 0x10000;
    for (void *&c : g_h9g_calls) c = nullptr;
    g_h9g_calls[0] = (void *)h9d_destroy, g_h9g_calls[8] = (void *)&h9g_size<0xd8>, g_h9g_calls[9] = (void *)&h9g_exact<0xd9, U>;
    g_h9g_calls[0xe4 / 4] = (void *)&h6t<0xe4>, g_h9g_calls[0xf0 / 4] = (void *)&h6t<0xf0, U>;
    g_h9g_calls[0xcc / 4] = (void *)h9g_screen;
    U *self = arena<U>(0x100);
    h9g_window(r, self);
    for (U k = 0xd4; k < 0x430; k += 4) {
        const U part = 0x2000 + (k - 0xd4) / 4 * 0xd0;
        h9g_window(r, arena<U>(part));
        self[k / 4] = A(part);
    }
    const auto maybe = [&r, &A](U o, int n = 5) { return r.range(0, n) ? A(o) : 0; };
    const auto real = [&r](U o, float lo, float hi) { *arena<float>(o) = r.real(lo, hi); };
    U *g = arena<U>(0x1f00);
    arena<U>(0x1000)[0] = arena<U>(0x1100)[0] = A(0x1200), arena<U>(0x1300)[0] = A(0x1380);
    arena<U>(0x1200)[0xcc / 4] = (U)(uintptr_t)(void *)h9g_screen;
    arena<U>(0x1380)[1] = (U)(uintptr_t)(void *)h9g_wide, arena<U>(0x1380)[2] = (U)(uintptr_t)(void *)h9g_tall;
    switch (at) {
    case 0x99b6a0: g[0] = maybe(0x1000), arena<U>(0x1000)[0x50 / 4] = maybe(0x1100); break;
    case 0x5f4060: g[0] = maybe(0x1000); break;
    case 0x9b4720:
        self[0xd4 / 4] = maybe(0x1000, 2);
        for (U o : {0x1058, 0x105c, 0x1060}) real(o, 0, 1);
        break;
    case 0x9b4bc0:
        self[0xd4 / 4] = maybe(0x1000);
        for (U o : {0x1074, 0x1078, 0x107c}) real(o, -90, 90);
        arena<U>(0x10a0)[0] = maybe(0x1400, 2), arena<U>(0x1400 + 0x1b0)[0] = A(0x1600);
        break;
    case 0x9b5eb0:
        self[0xd4 / 4] = maybe(0x1000);
        for (U o : {0x1130, 0x1134, 0x113c, 0x1144}) real(o, -1, 6);
        arena<int32_t>(0x1140)[0] = r.range(-1, 22), arena<U>(0x1000 + 0x1b0)[0] = A(0x1600);
        break;
    case 0x9b5a00:
        self[0xf0 / 4] = maybe(0x1000);
        for (U o : {0x1130, 0x1134}) real(o, 0, 2);
        arena<U>(0x1000 + 0x1b0)[0] = A(0x1600);
        for (U k = 0xf4; k < 0x108; k += 4) if (r.range(0, 1)) self[k / 4] = 0;
        break;
    case 0x63ada0:
        self[0xd4 / 4] = r.next() & (r.range(0, 1) ? ~0u : ~0xffu);
        if (r.range(0, 1)) self[0xdc / 4] = 0;
        break;
    case 0x7a4380:
        self[0x17c / 4] = r.range(0, 2) - 1;
        for (U k = 0x1a8; k < 0x1d4; k += 4) self[k / 4] = r.range(0, 1) ? r.next() : r.range(0, 1);
        if (r.range(0, 1)) real(0x100 + 0x80, -900, 0), real(0x100 + 0x88, 0, 900);
        break;
    case 0x9be000:
        self[0x148 / 4] = r.next() & (r.range(0, 1) ? ~0u : ~0xffu), self[0x13c / 4] = r.next();
        break;
    case 0x45c780:
        for (U o : {0x1000, 0x1080}) arena<U>(o)[0x54 / 4] = A(0x1500), arena<U>(o)[0x2c / 4] = r.next();
        arena<uint8_t>(0x1500)[4] = (uint8_t)r.range(1, 255), arena<uint8_t>(0x1500)[5] = (uint8_t)(r.range(0, 4) ? r.range(1, 255) : arena<uint8_t>(0x1500)[4]);
        break;
    case 0x643030: {
        self[0x150 / 4] = r.next() & (r.range(0, 7) ? 0xff00ffffu : ~0u), self[0x94 / 4] = r.next();
        real(0x1f00, 0, 300), real(0x1f04, 0, 40);
        // its two lists of parts, none to four in each, ending with the list's own last; some not shown, some without a window
        for (int l = 0; l < 2; l++) {
            const int n = r.range(0, 4);
            const U base = 0x1400 + 0x80 * l;
            self[(l ? 0x64 : 0x4c) / 4] = A(base);
            for (int k = 0; k <= n; k++) {
                U *p = arena<U>(base + 0x10 * k);
                p[0] = k < n ? A(base + 0x10 * k + 0x10) : 0;
                p[2] = l && !r.range(0, 5) ? 0 : !l && !r.range(0, 4) ? self[0x124 / 4] : A(0x2000 + 0xd0 * r.range(30, 60));
            }
        }
        break;
    }
    case 0x9db4c0:
        self[0x130 / 4] = r.range(0, 1) ? 2 : r.range(0, 4);
        for (U o : {0xf0, 0x104}) if (r.range(0, 1)) ((U *)(uintptr_t)self[o / 4])[0x278 / 4] = 0;
        break;
    case 0xa47d30:
        self[0x22c / 4] = r.range(-1, 5), self[0x240 / 4] = r.range(-1, 4);
        self[0x228 / 4] = A(0x1400), self[0x23c / 4] = A(0x1440), self[0x248 / 4] = A(0x1480);
        for (int k = 0; k < 0x30; k++) arena<U>(0x1400)[k] = A(0x2000 + 0xd0 * (120 + k));
        g[0] = r.range(0, 1) ? self[0x340 / 4] : r.next();
        break;
    }
}
#else
    {
        using H9gStub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); std::vector<uint32_t> globals; };
#define H9G(AT, ...) Case{AT, [](Rng &r) { h9g_set_up(r, AT); }, {__VA_ARGS__}}
        static const Case cases[] = {
            H9G(0x6f8360), H9G(0x70bad0), H9G(0x99b6a0, 0x1103c58), H9G(0xa1fdb0), H9G(0x9b5140), H9G(0x9b4720), H9G(0x9b4bc0), H9G(0x9b5eb0),
            H9G(0x9b5a00), H9G(0x63ada0), H9G(0x7a4380), H9G(0x5f4060, 0x13d0db8), H9G(0xa95240), H9G(0x9be000), H9G(0x45c780),
            H9G(0x643030, 0x12f7efc, 0x1303914), H9G(0x9db4c0), H9G(0xa47d30, 0x13428fc)};
#undef H9G
        for (const Case &c : cases) {
            const std::vector<uint32_t> globals = c.globals;
            Test t{c.at, c.gen, [globals](void *fn) {
                       for (size_t k = 0; k < globals.size(); k++) *(U *)(uintptr_t)globals[k] = arena<U>(0x1f00)[k];
                       ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                       return Result{};
                   }};
            h6_with(t,
                    {{0x6afaf0, (void *)h9f_resize}, {0x6afd40, (void *)h9g_title}, {0x6b1330, (void *)&h6t<0x6b1330, U, U>}, {0x6b0990, (void *)&h6t<0x6b0990>},
                     {0x6b1640, (void *)h9f_put}, {0xbcdfc0, (void *)h9d_alloc}, {0x4533c0, (void *)h9g_flag}, {0x6a4ab0, (void *)&h9g_exact<0x6a4ab0>},
                     {0x9c2510, (void *)&h6t<0x9c2510, U>}, {0x9c2d40, (void *)h9g_picture}, {0x9c8e10, (void *)&h6tv<0x9c8e10, U>},
                     {0x7a3f30, (void *)&h6t<0x7a3f30, U, U>}, {0xbe7450, (void *)&h9d_rect<0xbe7450>}, {0x6a3e90, (void *)&h6t<0x6a3e90>},
                     {0x440fd0, (void *)h9g_mode}, {0x5551c0, (void *)&h6t<0x5551c0>}, {0x62e790, (void *)&h6t<0x62e790>}, {0x63aab0, (void *)&h6t<0x63aab0>},
                     {0x9bc890, (void *)&h6t<0x9bc890>}, {0x6afc20, (void *)&h6t<0x6afc20>}, {0x9af1b0, (void *)&h6t<0x9af1b0, U>}, {0x9ac930, (void *)&h6t<0x9ac930>},
                     {0x40a090, (void *)h9g_land}, {0x800860, (void *)&h6t<0x800860>}, {0xa463a0, (void *)&h6t<0xa463a0>},
                     {0xa45310, (void *)&h9g_point<0xa45310, U, U>}, {0xa45570, (void *)&h9g_exact<0xa45570, U>}, {0xa45110, (void *)&h9g_exact<0xa45110, U>},
                     {0xa451d0, (void *)&h9g_exact<0xa451d0, U, U>}, {0xa45670, (void *)&h9g_point<0xa45670, U, U, U>}, {0xa452e0, (void *)&h9g_point<0xa452e0>},
                     {0xa45180, (void *)&h9g_exact<0xa45180, U>}, {0x67a8a0, (void *)&h6t<0x67a8a0, U>}, {0xa457a0, (void *)&h9g_point<0xa457a0, U, U, U>},
                     {0xa45700, (void *)&h9g_point<0xa45700, U, U>}},
                    globals);
            quick(t);
        }
    }
#endif
