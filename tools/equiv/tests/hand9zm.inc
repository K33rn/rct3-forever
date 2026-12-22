// Hand-written batch 9zm (forever/src/rewrite/hand9zm.cpp): more panel layouts, set up as hand9zl.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zm_globals() {
    std::vector<uint32_t> v = h9zl_all;
    for (U g : {0x12f9570u, 0x1302388u, 0x1341864u, 0x133a1d8u, 0x130656cu, 0x1306568u})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zm_all = h9zm_globals();
// a window's size (its call +0x20): noted, and made up, often whole
static const float *__thiscall h9zm_size(void *w, float *to) {
    dev_note(0x20, h6_at(w));
    for (int k = 0; k < 2; k++) to[k] = dev_next() % 2 ? (float)(dev_next() % 300) : (float)(dev_next() % 30000) / 11.0f;
    return to;
}
static void *g_h9zm_size_calls[0x100 / 4];   // (a window that answers its size, and its list's)
// the window at a part made one that answers its size
static void h9zm_sized(U part) {
    g_h9zm_size_calls[0x20 / 4] = (void *)h9zm_size;
    arena<U>(arena<U>(0x100 + part)[0] - (U)(uintptr_t)arena<void>(0))[0] = (U)(uintptr_t)g_h9zm_size_calls;
}
// a picture part's picture (at +0xCC, then +0xC) staged at ROOM, its size at +8 and +0xC
static void h9zm_picture(Rng &r, U part, U room) {
    const U window = arena<U>(0x100 + part)[0] - (U)(uintptr_t)arena<void>(0);
    arena<U>(window + 0xcc)[0] = (U)(uintptr_t)arena<void>(room), arena<U>(room + 0xc)[0] = (U)(uintptr_t)arena<void>(room + 0x100);
    h9zl_sides(r, room + 0x100 - 0x74);   // (its +8 and +0xC: two of four sides staged there)
}
// a scrolled window's extent copied (0xBE7450): the four sides noted; and a window answering yes or no (call +0x60)
static void __thiscall h9zm_extent(void *to, const U *from) { for (int k = 0; k < 4; k++) dev_note(0xbe7450, from[k]); dev_note(0xbe7450, h6_at(to)); }
static uint8_t __thiscall h9zm_answer(void *w) { dev_note(0x60, h6_at(w)); return (uint8_t)(dev_next() % 3 != 0); }
// the sky's destructor's calls: each noted with where it was called on (a place on the stack, which differs, noted only as such)
static U h9zm_where(const void *p) { const U at = h6_at(p); return at < 0x20000 ? at : 0x5a5a5a5a; }
template <U AT> static U __thiscall h9zm_on(void *self) { dev_note(AT, h9zm_where(self)); return dev_next(); }
template <U AT> static void __cdecl h9zm_freed(void *p) { dev_note(AT, h6_at(p)); }
template <U AT> static void __cdecl h9zm_files() { dev_note(AT, 1); }
static void *__thiscall h9zm_stream(void *self) { dev_note(0xbd9ad0, h9zm_where(self)); return self; }
static void *__thiscall h9zm_source(void *in, U which) { dev_note(0xbdbe60, h6_at(in)), dev_note(0xbdbe60, which); return arena<void>(0x1f200 + 0x40 * (which & 3)); }
static void __thiscall h9zm_given(void *to, const void *from) { dev_note(0xbd9d20, h6_at(to)), dev_note(0xbd9d20, h9zm_where(from)); }
// a named setting looked up (0x5A36F0: what it refers to, at +8, made up from the name, at times none) and reported when missing (0x771570)
static void *__thiscall h9zm_setting(U *ref, U name, U settings, U how) {
    for (U v : {name, settings, how}) dev_note(0x5a36f0, v);
    ref[2] = dev_next() % 5 ? name * 2654435761u : 0;
    return ref;
}
static void __thiscall h9zm_missing(U **ref) { dev_note(0x771570, (*ref)[2]); }
static void __thiscall h9zm_base(void *self, U scope, U a, U b) { for (U v : {h6_at(self), h6_at((void *)(uintptr_t)scope), a, b}) dev_note(0x800a80, v); }
static void *g_h9zm_scope_calls[4];   // (a scope: its call +4 describes its kind)
// (a destructor gives back what its last call gave: called through this, so that it is kept)
static void *g_h9zm_fn;
static U g_h9zm_given;
static void __thiscall h9zm_given_by_self(void *self) { g_h9zm_given = ((U(__thiscall *)(void *))g_h9zm_fn)(self); }
static Result h9zm_run(void *fn, U at, int arguments) {
    g_h9zm_fn = fn, g_h9zm_given = 0;
    Result got = h9zl_run(at == 0x9e49f0 || at == 0x92e240 ? (void *)h9zm_given_by_self : fn, at, arguments);
    got.i = got.i * 31 + g_h9zm_given;
    for (U g : {0x12f9570u, 0x1302388u, 0x1341864u, 0x133a1d8u, 0x130656cu, 0x1306568u}) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
static void h9zm_set_up(Rng &r, U at, U scope) {
    h9zl_set_up(r, at, scope);
    switch (at) {
    case 0x6d0d60:
        h9zl_parts(r, 0xd4, 0x104);
        h9zm_sized(0xf4);
        arena<uint8_t>(0x1c000 + 0x100 * ((0x104 - 0xd4) / 4) + 0x54)[0] = (uint8_t)(r.range(0, 3) == 0);
        break;
    case 0x66a620:
        h9zl_parts(r, 0xd8, 0xec);
        break;
    case 0x996140:
        h9zl_parts(r, 0x11c, 0x12c);
        break;
    case 0x6eabf0:
        h9zl_parts(r, 0xd8, 0xe4);
        break;
    case 0x588ff0:
        h9zl_parts(r, 0x108, 0x150);
        break;
    case 0x6aba60:
    case 0x67eb20:
        h9zl_parts(r, 0xe8, 0xf4);
        h9zm_picture(r, 0xf4, 0x1f000);
        h9zm_picture(r, 0xe8, 0x1f400);
        break;
    case 0x65d1d0:
        h9zl_parts(r, 0xe4, 0xf0);
        g_h9zm_size_calls[0x20 / 4] = (void *)h9zm_size, arena<U>(0x100)[0] = (U)(uintptr_t)g_h9zm_size_calls;
        break;
    case 0x659de0:
        h9zl_parts(r, 0xdc, 0xe8);
        h9zm_sized(0xe8);
        break;
    case 0x6db1e0:
        h9zl_parts(r, 0xd4, 0x120);
        g_h9zm_size_calls[0xf4 / 4] = (void *)h9zl_list_size;
        h9zm_sized(0x11c), h9zm_sized(0x120);
        break;
    case 0x700060:
        h9zl_parts(r, 0xd8, 0xe0);
        break;
    case 0x97c980:
        h9zl_parts(r, 0xfc, 0x104);
        break;
    case 0xa25f10:
        h9zl_parts(r, 0xdc, 0xe4);
        break;
    case 0x6a4820:
    case 0x6a4b40: {
        h9zl_parts(r, 0x104, 0x110);
        float *const v = arena<float>(0x100 + 0xe0);   // (lowest, span top, page; the value at 0x1f800)
        v[0] = (float)r.range(0, 50), v[1] = (float)r.range(1, 900) / (r.range(0, 2) ? 1.0f : 7.0f), v[2] = (float)r.range(0, 300) / (r.range(0, 2) ? 1.0f : 3.0f);
        arena<U>(0x100 + 0xdc)[0] = (U)(uintptr_t)arena<void>(0x1f800), arena<float>(0x1f800)[0] = (float)r.range(0, 1000) / (r.range(0, 2) ? 1.0f : 9.0f);
        arena<U>(0x100 + 0x94)[0] = r.next() & ~0x400000u | (r.range(0, 2) ? 0x400000u : 0);
        break;
    }
    case 0xa2d3d0:
        h9zl_parts(r, 0xf8, 0xfc);
        arena<U>(0x100 + 0xf4)[0] = (U)(uintptr_t)arena<void>(0x1f900);   // (three rows, each three windows at +8, +0xC and +0x10)
        for (U row = 0; row < 3; row++) {
            arena<U>(0x1f900)[row] = (U)(uintptr_t)arena<void>(0x1f940 + 0x20 * row);
            for (U k = 0; k < 3; k++) arena<U>(0x1f940 + 0x20 * row + 8 + 4 * k)[0] = (U)(uintptr_t)arena<void>(0x1d000 + 0x100 * (3 * row + k)), h9zl_sides(r, 0x1d000 + 0x100 * (3 * row + k));
        }
        break;
    case 0x770370:
        h9zl_parts(r, 0xfc, 0x150);
        g_h9zm_size_calls[0xf4 / 4] = (void *)h9zl_list_size, h9zm_sized(0xfc);
        arena<U>(0x100 + 0xf8)[0] = r.range(0, 3);
        break;
    case 0xa2d640: {
        h9zl_parts(r, 0xd4, 0x10c);
        h9zm_sized(0xfc);
        const U rows = r.range(0, 6);
        arena<U>(0x100 + 0xdc)[0] = rows, arena<U>(0x100 + 0xd8)[0] = (U)(uintptr_t)arena<void>(0x1f900);
        for (U k = 0; k < rows; k++) arena<U>(0x1f900)[k] = (U)(uintptr_t)arena<void>(0x1d000 + 0x100 * k), h9zl_sides(r, 0x1d000 + 0x100 * k);
        break;
    }
    case 0x6d4690: {
        h9zl_parts(r, 0xd4, 0xf0);
        g_h9zm_size_calls[0x60 / 4] = (void *)h9zm_answer, h9zm_sized(0xf0);
        const U flags = arena<U>(0x100 + 0xe4)[0] - (U)(uintptr_t)arena<void>(0);
        arena<U>(flags + 0x13c)[0] = (U)(uintptr_t)arena<void>(0x1f980), arena<U>(0x1f980)[0] = r.next() & r.next(), arena<U>(flags + 0x140)[0] = r.next() & r.next();
        break;
    }
    case 0x9e49f0:
        for (U k = 0; k < 0x460; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0x158)[0] = r.range(0, 3) ? (U)(uintptr_t)arena<void>(0x1f000) : 0;
        arena<U>(0x100 + 0x3e0)[0] = r.range(0, 3) ? (U)(uintptr_t)arena<void>(0x1f100) : 0;
        h9h_give(0x1341864, r.next());
        break;
    case 0x92e240:
        for (U k = 0; k < 0x180; k += 4) arena<U>(0x100 + k)[0] = r.next();
        h9h_give(0x133a1d8, r.range(0, 2) ? (U)(uintptr_t)arena<void>(0x100) : r.next());
        break;
    case 0x771670: {
        U *const a = arena<U>(0x60);
        a[0] = r.range(0, 2) ? (U)(uintptr_t)arena<void>(0x1d00) : 0, a[1] = r.next(), a[2] = r.next();
        g_h9zm_scope_calls[1] = (void *)&h9zl_noted<0x4>;
        for (U scope : {0x1d00u, 0x1d40u}) arena<U>(scope)[0] = (U)(uintptr_t)g_h9zm_scope_calls, arena<U>(scope)[1] = r.range(0, 2);
        h9h_give(0x130656c, (U)(uintptr_t)arena<void>(0x1d40)), h9h_give(0x1306568, r.next());
        for (U k = 0x40; k < 0x90; k += 4) arena<U>(0x100 + k)[0] = r.next();
        break;
    }
    case 0xa463a0:
        h9zl_parts(r, 0x168, 0x16c);
        h9h_give(0x12f9570, r.next()), h9h_give(0x1302388, r.next());
        break;
    }
}
static std::vector<std::pair<uint32_t, void *>> h9zm_stubs() {
    std::vector<std::pair<uint32_t, void *>> own = h9zl_stubs();
    own.push_back({0x67a960, (void *)&h9zl_noted<0x67a960>}), own.push_back({0x6d4870, (void *)&h9zl_noted<0x6d4870>});
    own.push_back({0xbd14e0, (void *)&h9zl_noted<0xbd14e0, U>}), own.push_back({0x6a4820, (void *)&h9zl_noted<0x6a4820>});
    own.push_back({0xbe7450, (void *)h9zm_extent}), own.push_back({0x6a3e90, (void *)&h9zl_noted<0x6a3e90>});
    own.push_back({0x6afc20, (void *)&h9zl_noted<0x6afc20>}), own.push_back({0x6b0990, (void *)&h9zl_noted<0x6b0990>});
    for (const auto &s : std::initializer_list<std::pair<uint32_t, void *>>{
             {0xceff10, (void *)&h9zm_on<0xceff10>}, {0x6a3bf0, (void *)&h9zm_on<0x6a3bf0>}, {0xbce000, (void *)&h9zm_freed<0xbce000>},
             {0xbce010, (void *)&h9zm_freed<0xbce010>}, {0xbdadc0, (void *)&h9zm_files<0xbdadc0>}, {0xbd9fa0, (void *)&h9zm_files<0xbd9fa0>},
             {0xbd9ad0, (void *)h9zm_stream}, {0xbdbe60, (void *)h9zm_source}, {0xbd9d20, (void *)h9zm_given}, {0xbd99e0, (void *)&h9zm_on<0xbd99e0>},
             {0xcd2b50, (void *)&h9zm_on<0xcd2b50>}, {0xbd1880, (void *)&h9zm_on<0xbd1880>}, {0x440ed0, (void *)&h9zm_on<0x440ed0>},
             {0x800940, (void *)&h9zm_on<0x800940>}, {0x946f80, (void *)&h9zm_on<0x946f80>}, {0x5a36f0, (void *)h9zm_setting},
             {0x771570, (void *)h9zm_missing}, {0x800a80, (void *)h9zm_base}})
        own.push_back(s);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZM(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zm_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zm_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZM(0x6d0d60, 0, 0), H9ZM(0x66a620, 0, 0), H9ZM(0x996140, 0, 0), H9ZM(0x6eabf0, 0, 0), H9ZM(0x588ff0, 0, 0), H9ZM(0x6aba60, 0, 0), H9ZM(0x67eb20, 0, 0), H9ZM(0x65d1d0, 0, 0), H9ZM(0x659de0, 0, 0), H9ZM(0x6db1e0, 0, 0), H9ZM(0x700060, 0, 0), H9ZM(0x97c980, 0, 0), H9ZM(0xa25f10, 0, 0), H9ZM(0xa463a0, 0, 0), H9ZM(0x6a4820, 0, 0), H9ZM(0x6a4b40, 0, 0), H9ZM(0xa2d3d0, 0, 0), H9ZM(0x770370, 0, 0), H9ZM(0xa2d640, 0, 0), H9ZM(0x6d4690, 0, 0), H9ZM(0x9e49f0, 0, 0), H9ZM(0x92e240, 0, 0), H9ZM(0x771670, 0, 3)};
#undef H9ZM
        const std::vector<Stub> own = h9zm_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (s.first != c.at && std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zm_all);
            quick(t);
        }
    }
    {
        // Colours::Fill32: its table (0x13F7108, 32 entries) filled from a seed before the call; the result is what the call gives back and a sum
        // over the table after it. The table is put back after the test.
        static std::vector<uint32_t> saved;
        Test fill{0xf04520, [](Rng &r) { *arena<uint32_t>(0x10) = r.next(); },
                  [](void *fn) {
                      uint32_t *const table = (uint32_t *)0x13f7108;
                      uint32_t x = *arena<uint32_t>(0x10);
                      for (int i = 0; i < 32; i++) table[i] = x = x * 1103515245u + 12345u;
                      uint32_t sum = (uint32_t)(uintptr_t)((void *(__cdecl *)())fn)();
                      for (int i = 0; i < 32; i++) sum = (sum ^ table[i]) * 0x01000193u;
                      return Result{sum};
                  }};
        fill.iterations = 50;
        fill.prepare = [](const rewrite::Entry *) { saved.assign((uint32_t *)0x13f7108, (uint32_t *)0x13f7108 + 32); };
        fill.finish = [](const rewrite::Entry *) { memcpy((void *)0x13f7108, saved.data(), 32 * 4); };
        quick(fill);
    }
#endif
