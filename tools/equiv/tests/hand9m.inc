// Hand-written batch 9m (forever/src/rewrite/hand9m.cpp): the camera's help, the guests' numbers, the park's own animals, a challenge's
// prize, boxes for flags and a pool's pieces, set up as hand9j.inc's are. What each looks at is at 0x7800 to 0xB000.
#if EQUIV_PART == 1
static U __fastcall h9m_way(U a, U way) { dev_note(0x479630, a), dev_note(0x479630, way); return 0; }
static U __thiscall h9m_buttons(void *self) { dev_note(0xf4, h6_at(self)); return dev_next() % 4; }
static void __thiscall h9m_asked(void *self, U *out) {   // (what the guests tell: added to what is asked, all set to none before)
    h6_note<0x7b5010>((U)(uintptr_t)self, (U)(uintptr_t)out);
    for (int k = 3; k < 12; k++) dev_note(0x7b5010, out[k]);
    out[3] = dev_next() % 4 ? dev_next() % 900 : 0, out[4] = dev_next() % 100;
    for (int k = 5; k < 12; k++) *(float *)&out[k] = h9g_number();
    for (int k = 12; k < 15; k++) dev_note(0x7b5010, out[k]);
    out[12] = (U)(uintptr_t)arena<void>(0x7800), out[13] = 12, out[14] = dev_next() % 13;
    for (int k = 15; k < 26; k++) dev_note(0x7b5010, out[k]), out[k] = dev_next() % 400;
}
static const char *__cdecl h9m_folder() { dev_note(0xc03a80, 0); return dev_next() % 5 ? arena<char>(0x7800) : nullptr; }
template <uint32_t TAG> static U *__thiscall h9m_found(U *self, const char *name, const U *in, U a) {
    h9c_note(TAG, name), dev_note(TAG, h6_at(in)), dev_note(TAG, in[2]), dev_note(TAG, a);
    self[2] = dev_next();
    return self;
}
static U *__thiscall h9m_stream_from(U *self, U from) { dev_note(0xbd9ba0, from), self[2] = dev_next(), self[12] = (U)(uintptr_t)self; return self; }
static void __stdcall h9m_each_made(U *at, U size, U count, U make, U end) {
    for (U v : {h6_at(at), size, count, make, end}) dev_note(0xddcf99, v);
    for (U k = 0; k < count; k++) at[k] = dev_next();
}
static U __thiscall h9m_has(uint8_t *self) { dev_note(0x1c, h6_at(self)), dev_note(0x1c, self[0x7d]); return dev_next() % 2 ? dev_next() | 1 : dev_next() << 8; }
static void *g_h9m_animal[8] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, (void *)h9m_has};
static void __thiscall h9m_animals(U *self) {   // (up to 5, as h9f_choices, each with an animal)
    h9f_choices(self);
    for (U k = 0; k < self[2]; k++) {
        U *const animal = arena<U>(0x7a00 + 0x100 * k);
        animal[0] = (U)(uintptr_t)g_h9m_animal, ((U **)(uintptr_t)self[1])[k][0] = (U)(uintptr_t)animal;
    }
}
static U __thiscall h9m_word(H9cText **self, H9cText **to) {
    h9c_note(0x834540, *self), h9c_note(0x834540, *to);
    if (!arena<U>(0x7ff0)[0]) return dev_next() | 1;
    arena<U>(0x7ff0)[0]--;
    h9d_drop(*to), *to = h9c_new(true);
    return 0;
}
static U __thiscall h9m_number(H9cText **self, float *to) { h9c_note(0x834710, *self), dev_note(0x834710, h6_at(to)); *to = h9g_number(); return dev_next() % 2 ? dev_next() | 1 : 0; }
static const std::vector<uint32_t> h9m_texts = {
    0x12fecd8, 0x12fecf4, 0x1301304, 0x12fc16c, 0x12fee44, 0x13018d0, 0x13042b4, 0x12fde68, 0x1303310, 0x12fac4c, 0x1301e64, 0x12fb9e0,   // (the camera's)
    0x1300980, 0x12f99b4, 0x12fe0ec, 0x12fd634, 0x1300cc8, 0x12fc78c, 0x12fa6d4, 0x12ff49c, 0x12fb6b0, 0x12ff870, 0x1305258, 0x12fb7b0, 0x12fe290, 0x12fb218, 0x12ff314,
    0x1303444, 0x1304768, 0x12fde84, 0x12faa54, 0x13011d0, 0x13023c0, 0x12fc230, 0x130386c, 0x1301550, 0x1305a00, 0x13053e0, 0x130037c, 0x12ff800, 0x12f9b58, 0x12faf08,
    0x1303a80, 0x12fa9c8, 0x12fb288, 0x1302a6c, 0x12fd6a4, 0x12f8bb4, 0x1300f30, 0x1300670, 0x1302094, 0x1301b8c, 0x1302484, 0x1303c40, 0x12faed0, 0x13045fc, 0x1300558,
    0x1300ab4};
static std::vector<uint32_t> h9m_globals() {
    std::vector<uint32_t> v = {0x12f83f0, 0x10ec9e8, 0x130ac24, 0x130ac28, 0x13429a8, 0x1305dd8, 0x1306cd0, 0x1305e20, 0x12f5740};
    v.insert(v.end(), h9m_texts.begin(), h9m_texts.end());
    return v;
}
static const std::vector<uint32_t> h9m_all = h9m_globals();
static void h9m_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9j_set_up(r, at, scope);
    U *const self = arena<U>(0x100), *const a = arena<U>(0x60), *const n = arena<U>(0x3000);
    U left = 0;
    for (U k = 0; k < n[0]; k++)
        if (std::find(h9m_all.begin(), h9m_all.end(), n[1 + 2 * k]) != h9m_all.end()) n[1 + 2 * left] = n[1 + 2 * k], n[2 + 2 * left++] = n[2 + 2 * k];
    n[0] = left;
    if (scope) h9h_give(scope, A(0x1d40));
    for (U k = 0; k < h9m_texts.size(); k++) h9h_give(h9m_texts[k], k < 11 || r.range(0, 5) ? (U)(uintptr_t)h9i_chars(0xb200 + 0x10 * k, r) : 0);
    h9h_give(0x13429a8, r.range(0, 1) ? A(0x8000) : 0), h9h_give(0x1305dd8, r.range(0, 1) ? A(0x7c00) : 0), h9h_give(0x1306cd0, r.range(0, 1) ? A(0x8200) : 0);
    h9h_give(0x1305e20, A(0x8400));
    arena<U>(0x2c)[0] = 0xb800;
    switch (at) {
    case 0x605980: {
        a[0] = r.range(0, 1) ? r.next() | 1 : r.next() << 8;
        g_h9h_calls[0xf4 / 4] = (void *)h9m_buttons;
        self[0x118 / 4] = A(0x9000), arena<U>(0x9278)[0] = r.range(0, 5) ? r.range(0, 3) : r.next();
        U place = 0xa000;
        for (U k = 0x13c; k <= 0x150; k += 4) arena<U>(self[k / 4] - A(0) + 0x114)[0] = h9i_held(place, r), place += 0x30;
        break;
    }
    case 0x7a4a90: {
        if (r.range(0, 1)) self[0x19c / 4] = 0;
        else self[0x19c / 4] = A(0x8800);
        U w = 0x9000;
        for (U k = 0x1d4; k <= 0x244; k += 4) {
            if (k > 0x1d8 && k < 0x218) continue;
            self[k / 4] = A(w), h9g_window(r, arena<U>(w)), arena<U>(w)[0] = (U)(uintptr_t)g_h9h_calls, arena<U>(w + 0x114)[0] = h9i_held(w + 0x120, r), w += 0x180;
        }
        for (U k = 0; k < 12; k++) arena<U>(0x7800)[k] = A(0x7840 + 0x50 * k), arena<U>(0x7840 + 0x50 * k + 0x48)[0] = r.range(0, 5) ? r.range(0, 7) : r.range(47, 51);
        break;
    }
    case 0xa0b1c0: strcpy(arena<char>(0x7800), "Park\\"); break;
    case 0x6c5210:
        a[0] = r.next(), a[1] = r.next();
        for (U k = 2; k < 4; k++) self[k] = r.range(0, 1) ? r.range(1, 90000) : r.range(-3, 0);
        self[4] = r.range(0, 1) ? r.range(1, 6) : r.range(-2, 0), self[5] = h9i_held(0x7900, r);
        break;
    case 0x6149d0: {
        const int sort = r.range(0, 3);
        a[2] = sort == 0 ? r.next() : sort == 1 ? 1u << r.range(0, 31) : sort == 2 ? 1u << r.range(0, 31) | 1u << r.range(0, 31) | 1u << r.range(0, 31) : r.range(0, 9) ? r.next() & r.next() : 0;
        a[3] = r.range(0, 1) ? r.next() : 0;
        for (U k = 4; k < 7; k++) a[k] = r.next();
        break;
    }
    case 0xa98400: a[0] = A(0x7800), arena<U>(0x7800)[0] = h9i_held(0x7900, r), arena<U>(0x7ff0)[0] = r.range(0, 4); break;
    }
}
static Result h9m_run(void *fn, U at, int arguments) {
    Result got{0};
    if (arguments < 5) got = h9h_run(fn, at, arguments, h9m_all);
    else {
        const U *n = arena<U>(0x3000), *a = arena<U>(0x60);
        for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
        got.i = ((U(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3], a[4], a[5], a[6]);
    }
    if (at != 0x6149d0) got.i = 0;   // (nothing given back)
    return got;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9M(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9m_set_up(r, AT, SCOPE); }, [](void *fn) { return h9m_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9M(0x605980, 0, 1), H9M(0x7a4a90, 0, 0), H9M(0xa0b1c0, 0, 0), H9M(0x6c5210, 0, 2), H9M(0x6149d0, 0x12f5740, 7), H9M(0xa98400, 0, 1)};
#undef H9M
#define DONE(AT, ...) Stub{AT, (void *)&h9j_done<AT __VA_OPT__(, ) __VA_ARGS__>}
#define MADE(AT, ...) Stub{AT, (void *)&h9i_made<AT __VA_OPT__(, ) __VA_ARGS__>}
        const std::vector<Stub> own = {
            MADE(0x6af7e0), MADE(0x6abd90), {0x479630, (void *)h9m_way}, {0xa63450, (void *)&h9k_one<0xa63450, 0x8000>}, {0x442120, (void *)h9h_both},
            {0x7b5010, (void *)h9m_asked}, {0x7b6180, (void *)&h9k_kept<0x7b6180, 0x1306cd0, U>}, {0xcd23d0, (void *)h9h_number}, {0xcd23a0, (void *)h9c_take_out},
            {0xbcffe0, (void *)h9k_room}, {0xc03a80, (void *)h9m_folder}, {0xa0af40, (void *)&h9m_found<0xa0af40>}, {0x403f30, (void *)&h9m_found<0x403f30>},
            {0xbd9ba0, (void *)h9m_stream_from}, {0xbd9c10, (void *)h9k_stream_copy}, {0xbd9f00, (void *)h9k_open}, {0xbdbe60, (void *)h9k_base_stream},
            {0xbd9d20, (void *)h9k_reads}, {0xbd99e0, (void *)h9k_stream_gone}, {0xbdadc0, (void *)&h9k_one<0xbdadc0, 0>}, {0xbd9fa0, (void *)&h9k_one<0xbd9fa0, 0>},
            {0xbd01c0, (void *)h9c_narrowed}, {0x6c1da0, (void *)&h9k_one<0x6c1da0, 0x7c00>}, {0x4366e0, (void *)h9j_research}, {0x6c3be0, (void *)h9m_animals},
            {0x6a5e20, (void *)&h9d_made<0x6a5e20, U, U, U>}, {0x6a6ac0, (void *)h9k_told}, {0x6bef60, (void *)&h9j_numbered<0x6bef60>}, {0x403ce0, (void *)h9k_after},
            {0x4420e0, (void *)h9h_before}, {0xddcf99, (void *)h9m_each_made}, {0x67b4f0, (void *)&h9d_text<0x67b4f0>}, {0x834540, (void *)h9m_word},
            {0x834710, (void *)h9m_number}, DONE(0xa62eb0, U), DONE(0x6afc20), DONE(0x6b0990), DONE(0x6bce00, U, U, U, U)};
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;
            for (const Stub &s : own)
                if (s.first != c.at) stubs.push_back(s);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9m_all);
            quick(t);
        }
    }
#endif
