// Hand-written batch 9l (forever/src/rewrite/hand9l.cpp): the pages about guests and rides, and more windows made whole, set up as
// hand9j.inc's are. What each looks at is at 0x7800 to 0x9000.
#if EQUIV_PART == 1
// asked whether there is such a page: the register the rewritten game keeps the number in is left as it was
static U __cdecl h9l_has_page(void *self, U page) { h6_note<0x631d30>((U)(uintptr_t)self, page); return dev_next() % 3 ? dev_next() | 1 : dev_next() << 8; }
__attribute__((naked)) static void h9l_has_page_kept() {
    __asm__("pushl %%edx\n\tpushl 8(%%esp)\n\tpushl %%ecx\n\tcall %P0\n\taddl $8, %%esp\n\tpopl %%edx\n\tretl $4" : : "i"(&h9l_has_page));
}
template <uint32_t TAG, class... A> static float __thiscall h9l_real(void *self, A... a) { h6_note<TAG>((U)(uintptr_t)self, a...); return h9g_number(); }
template <uint32_t TAG, class... A> static float *__thiscall h9l_pair(void *self, float *to, A... a) {
    h6_note<TAG>((U)(uintptr_t)self, a...);
    to[0] = h9g_number(), to[1] = h9g_number();
    return to;
}
static float *__thiscall h9l_by(void *self, float *to) { dev_note(0xa452e0, h6_at(self)); for (int k = 0; k < 2; k++) to[k] = (float)(dev_next() % 300) / 128.0f; return to; }
static U __cdecl h9l_any() { dev_note(0x4533c0, 0); return dev_next() % 2 ? dev_next() | 1 : dev_next() << 8; }
static U *__thiscall h9l_list(U *self, U a, H9cText **name) {   // (room for 40 entries)
    h9i_list(self, a, name);
    U *const texts = (U *)dev_take(0xa0);
    for (int k = 0; k < 40; k++) texts[k] = (U)(uintptr_t)h9c_new(true);
    self[0x2cc / 4] = (U)(uintptr_t)texts;
    return self;
}
static void __thiscall h9l_species(void *self, const U *heard_by) {   // (none to four of them, for the window)
    dev_note(0xb329f0, h6_at(self)), dev_note(0xb329f0, heard_by[0]), dev_note(0xb329f0, h6_at((void *)(uintptr_t)heard_by[1]));
    U *const w = (U *)(uintptr_t)heard_by[1];
    w[0x118 / 4] = (U)(uintptr_t)arena<void>(0x8000), w[0x11c / 4] = dev_next() % 5;
}
static U *__thiscall h9l_tree(U *self, U a, H9cText **name, void *on, H9cText *title) {
    h9i_made<0x9aa8a0, U>(self, a, name, (U)(uintptr_t)on), h9c_note(0x9aa8a0, title), h9d_drop(title);
    return self;
}
static U *__thiscall h9l_designer(U *self, U a, U b, U how, H9cText **tip, H9cText **glyph, H9cText **title) {
    h6_note<0x9aadd0>((U)(uintptr_t)self, a, b, how);
    for (H9cText **t : {tip, glyph, title}) h9c_note(0x9aadd0, *t);
    h9i_window(self);
    return self;
}
static const std::vector<uint32_t> h9l_texts = {
    0x1303364, 0x12fa354, 0x12ff6b0, 0x12f927c, 0x13012c4, 0x12f9110, 0x12f87a8, 0x12fd8d4, 0x12fca2c, 0x13027cc, 0x12fe760, 0x12f9ef4, 0x12ff410,
    0x12fa1b0, 0x1302d0c, 0x12faa70, 0x12fd084, 0x12f8d74, 0x12ff42c, 0x1300034, 0x1302fc0, 0x130493c, 0x12fdd80, 0x12fd060, 0x1304f5c, 0x12ffe6c};
static std::vector<uint32_t> h9l_globals() {
    std::vector<uint32_t> v = {
        0x12f83f0, 0x10ec9e8, 0x130ac24, 0x130ac28, 0x12f8084, 0x1306194, 0x1103b9c, 0x10eeb70, 0x10eeaac, 0x13ce934, 0x13ce94c, 0x10f2acc, 0x10f270c, 0x10f2714, 0x13038dc,
        0x12fc460, 0x12fe7ec, 0x1341864, 0x1341868, 0x1341930, 0x1341408, 0x12f87c4, 0x10f273c, 0x10f2900, 0x13d0200, 0x1300a7c, 0x13037a8, 0x1303770, 0x12ffaf4,
        0x12f9570, 0x12f93cc, 0x1302388, 0x1341428, 0x12f8144, 0x1306a88,
        0x12f8058, 0x12f801c, 0x12f8054, 0x12f7e74, 0x131162c, 0x13d0154, 0x13ce684, 0x13ce6a8, 0x130ab5c, 0x134184c, 0x13061f8, 0x1341410, 0x13ce6d8, 0x12f83c8, 0x1305c84};
    v.insert(v.end(), h9l_texts.begin(), h9l_texts.end());
    return v;
}
static const std::vector<uint32_t> h9l_all = h9l_globals();
static void h9l_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9j_set_up(r, at, scope);
    U *const self = arena<U>(0x100), *const a = arena<U>(0x60), *const n = arena<U>(0x3000);
    U left = 0;
    for (U k = 0; k < n[0]; k++)
        if (std::find(h9l_all.begin(), h9l_all.end(), n[1 + 2 * k]) != h9l_all.end()) n[1 + 2 * left] = n[1 + 2 * k], n[2 + 2 * left++] = n[2 + 2 * k];
    n[0] = left;
    if (scope) h9h_give(scope, A(0x1d40));
    for (U g : {0x13ce934, 0x13d0200}) h9h_give(g, A(0x8f00));
    for (U g : {0x10f270c, 0x10f2714, 0x13038dc, 0x12fc460, 0x12fe7ec, 0x1341868, 0x12f87c4, 0x10f273c, 0x1300a7c, 0x13037a8, 0x1303770, 0x12ffaf4, 0x12f9570, 0x12f93cc,
                0x1302388, 0x10f2acc, 0x10f2900})
        h9h_give(g, r.next());
    for (U g : {0x1341428, 0x12f8144, 0x1306a88}) h9h_give(g, A(0x1dc0));
    for (U k = 0; k < h9l_texts.size(); k++) h9h_give(h9l_texts[k], r.range(0, 5) ? (U)(uintptr_t)h9i_chars(0xb200 + 0x10 * k, r) : 0);
    arena<U>(0x2c)[0] = 0xb800;
    // an object others refer to: its list of them, empty or not
    const auto referred = [&] {
        arena<U>(0x1780)[8] = A(0x17c0), arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17c0);
        if (r.range(0, 1)) arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17d0), arena<U>(0x17d0)[0] = arena<U>(0x17d0)[1] = A(0x17c0);
    };
    h9h_give(0x10eeb70, r.range(0, 8)), h9h_give(0x10eeaac, r.range(0, 11)), h9h_give(0x1103b9c, r.range(0, 1));
    switch (at) {
    case 0x652c50:
        a[1] = r.range(0, 5) ? A(0x7800) : 0, a[2] = A(0x7c00);
        if (r.range(0, 1)) arena<uint8_t>(0x7c00 + 0x544)[0] = 0;
        break;
    case 0x6512a0:
    case 0x651f40: a[1] = r.range(0, 5) ? A(0x7800) : 0; break;
    case 0x634fa0: a[1] = A(0x7800), arena<U>(0x78a8)[0] = A(0x7c00), arena<uint8_t>(0x7c01)[0] = r.range(0, 5); break;
    case 0x8cc740: a[1] = r.next(); break;
    case 0xb80690:
        arena<U>(0x8700)[5] = A(0x8720), arena<U>(0x8700)[6] = 4, h9h_give(0x13ce94c, r.range(0, 3));
        arena<U>(0x7800)[0] = (U)(uintptr_t)g_h9i_animal;
        for (U k = 0; k < 4; k++) {
            arena<U>(0x8720)[k] = r.range(0, 5) ? A(0x8740 + 0x20 * k) : 0;
            U *const part = arena<U>(0x8000 + 0x1c * k);
            part[1] = A(0x8100 + 0x10 * k), part[5] = A(0x8f00), *(uint8_t *)&part[6] = r.range(0, 1);
            arena<U>(0x810c + 0x10 * k)[0] = r.range(0, 5) ? A(0x7800) : 0;
        }
        break;
    case 0xaffc20: a[2] = r.next(), a[3] = A(0x7800); break;
    case 0xb07670: a[2] = r.next(), a[3] = A(0x7800), referred(); break;
    case 0x7f3260: a[2] = r.next(), a[3] = r.next(); break;
    case 0x9dfba0: h9h_give(0x1341864, r.range(0, 1) ? A(0x7c00) : 0); break;
    case 0x70a6f0: h9h_give(0x1341930, r.range(0, 1) ? A(0x7c00) : 0); break;
    case 0x9b0ca0:
        a[2] = r.next(), h9h_give(0x1341408, A(0x7c00)), arena<U>(0x7c00)[3] = A(0x7c40), arena<U>(0x7c00)[4] = r.range(0, 4);
        for (U k = 0; k < 4; k++) arena<U>(0x7c40)[k] = A(0x7d00 + 0x100 * k);
        break;
    case 0xb0c650: a[2] = r.next(), a[3] = A(0x7800), referred(); break;
    case 0x67dfd0: a[2] = r.next(), a[3] = r.range(0, 1) ? r.next() : r.next() << 8, a[4] = r.next(); break;
    case 0x6a4d20: a[2] = r.next(), a[3] = r.range(0, 1) ? r.next() | 1 : r.next() << 8; break;
    case 0xa40c80:
        for (U k = 0x250; k < 0x280; k += 4) {
            U *const w = arena<U>(0x8000 + 0x40 * (k - 0x250));
            h9g_window(r, w), w[0] = (U)(uintptr_t)g_h9h_calls, self[k / 4] = (U)(uintptr_t)w;
        }
        break;
    }
}
static Result h9l_run(void *fn, U at, int arguments) {
    if (arguments < 5) {
        Result got = h9h_run(fn, at, arguments, h9l_all);
        for (U k = 0; k < 0x300; k++) got.i = got.i * 31 + arena<U>(0x7800)[k];
        return got;
    }
    const U *n = arena<U>(0x3000), *a = arena<U>(0x60);
    for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
    return Result{((U(__thiscall *)(void *, U, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3], a[4])};
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9L(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9l_set_up(r, AT, SCOPE); }, [](void *fn) { return h9l_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {
            H9L(0x652c50, 0x12f8058, 3), H9L(0x6512a0, 0x12f801c, 2), H9L(0x651f40, 0x12f8054, 2), H9L(0x634fa0, 0x12f7e74, 2), H9L(0x8cc740, 0x131162c, 2),
            H9L(0xb80690, 0x13d0154, 2), H9L(0xaffc20, 0x13ce684, 4), H9L(0xb07670, 0x13ce6a8, 4), H9L(0x7f3260, 0x130ab5c, 4), H9L(0x9dfba0, 0x134184c, 2),
            H9L(0x70a6f0, 0x13061f8, 2), H9L(0x9b0ca0, 0x1341410, 3), H9L(0xb0c650, 0x13ce6d8, 4), H9L(0x67dfd0, 0x12f83c8, 5), H9L(0x6a4d20, 0x1305c84, 4), H9L(0xa40c80, 0, 0)};
#undef H9L
#define DONE(AT, ...) Stub{AT, (void *)&h9j_done<AT __VA_OPT__(, ) __VA_ARGS__>}
#define MADE(AT, ...) Stub{AT, (void *)&h9i_made<AT __VA_OPT__(, ) __VA_ARGS__>}
        const std::vector<Stub> own = {
            MADE(0x448790, U), MADE(0x5996a0, U, U, U), MADE(0x648290, U), MADE(0x6484f0, U), MADE(0x665af0, U), MADE(0x670380), MADE(0x67dac0, U), MADE(0x69a4d0, U, U),
            MADE(0x6a1b50, U), MADE(0x6a43e0, U), MADE(0x6a8d00, U), MADE(0x7f2a50, U), MADE(0x7f2f00), MADE(0x8cbeb0, U, U), MADE(0x8e5610), MADE(0x9ae410, U), MADE(0xb433a0),
            MADE(0x63b780, U), MADE(0x6af7e0), MADE(0x6a2620, U, U), MADE(0x8cd720), MADE(0x6abd90), MADE(0x6a3540, U, U), {0x67be80, (void *)h9k_button},
            {0x69f710, (void *)h9l_list}, {0x69a280, (void *)h9k_picture}, {0x6ab4e0, (void *)h9i_label}, {0x6ab2a0, (void *)h9i_text}, {0xb80020, (void *)h9i_animal},
            {0x9aa8a0, (void *)h9l_tree}, {0x9aadd0, (void *)h9l_designer}, {0x9e51d0, (void *)&h9k_kept<0x9e51d0, 0x1341864, U, U, U>},
            {0x631d30, (void *)h9l_has_page_kept}, {0x63a860, (void *)&h9l_real<0x63a860, U>}, {0xa45180, (void *)&h9l_real<0xa45180, U>}, {0xa452e0, (void *)h9l_by},
            {0xa45310, (void *)&h9l_pair<0xa45310, U, U>}, {0xa45700, (void *)&h9l_pair<0xa45700, U, U>}, {0xa457a0, (void *)&h9l_pair<0xa457a0, U, U, U>},
            {0x4533c0, (void *)h9l_any}, {0x454800, (void *)&h9k_one<0x454800, 0x8e80>}, {0x9ead70, (void *)&h9k_one<0x9ead70, 0x7d00>}, {0x431360, (void *)h9d_picture_missing},
            {0xb329f0, (void *)h9l_species}, {0xb33590, (void *)&h9i_called<0xb33590>}, {0xb073b0, (void *)&h9i_called<0xb073b0>}, {0xb0c1b0, (void *)&h9i_called<0xb0c1b0>},
            {0xbbee40, (void *)&h9i_called<0xbbee40, U>}, {0xcdf1e0, (void *)&h9j_numbered<0xcdf1e0>}, {0xb85780, (void *)&h9i_number<0xb85780>}, {0x6be770, (void *)h9d_money},
            {0x805700, (void *)h9f_handle}, {0x6b0230, (void *)h9i_round}, {0x67b4f0, (void *)&h9d_text<0x67b4f0>}, {0x67b4b0, (void *)h9j_button_icon},
            {0x63b3d0, (void *)h9k_placed}, {0x708520, (void *)h9i_scenario}, {0xcd25c0, (void *)h9c_replaced}, {0xcd23a0, (void *)h9c_take_out}, {0x410c90, (void *)h9c_ref_text},
            {0xbd01c0, (void *)h9c_narrowed}, {0x4b7940, (void *)h9f_in_scope}, {0x49b9f0, (void *)h9d_missing}, {0xcd23d0, (void *)h9h_number}, {0x403ce0, (void *)h9k_after},
            {0xbd14e0, (void *)h9h_tooltip}, {0x41cb90, (void *)h9d_picture}, {0x6b1640, (void *)h9f_put}, {0x4d7e70, (void *)&h9h_c_text<0x4d7e70>},
            {0x67bb20, (void *)&h9h_c_text<0x67bb20>}, {0x6ae070, (void *)h9f_tells}, {0x41bea0, (void *)h9f_says}, {0x6acd70, (void *)&h9h_point<0x6acd70>},
            DONE(0x632930, U), DONE(0x6512a0, U, U), DONE(0x63ac10, U), DONE(0x6a3120, U), DONE(0x6a7920, U, U), DONE(0x6a82d0, U, U, U), DONE(0x6a8300, U), DONE(0x6ad0b0, U),
            DONE(0x70a0f0, U), DONE(0x7f1280, U, U, U), DONE(0x9aa0a0), DONE(0xa463a0), DONE(0xb0aec0), DONE(0xb92850, U), DONE(0x800860), DONE(0x63d060, U), DONE(0x7fade0, U, U),
            DONE(0x63c840, U, U), DONE(0x63a8e0, U), DONE(0x8cd470, U, U), DONE(0x8cd440, U), DONE(0x67b4c0, U), DONE(0x67b710, U, U, U, U, U, U, U), DONE(0x67b800, U, U), DONE(0x67a7a0, U), DONE(0x67a8c0, U),
            DONE(0x67a8a0, U), DONE(0x67b3c0, U, U), DONE(0xcd2b30, U), DONE(0x6a2b80, U, U), DONE(0x441030)};
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;
            for (const Stub &s : own)
                if (s.first != c.at) stubs.push_back(s);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9l_all);
            quick(t);
        }
    }
#endif
