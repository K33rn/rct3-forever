// Hand-written batch 9j (forever/src/rewrite/hand9j.cpp): more windows made whole, set up and run as hand9i.inc's are, with every
// control given all the room it asks for. What a window shows is at 0x7800 to 0x9000, the parts past 0x1B0 at 0x9000 to 0xB000.
#if EQUIV_PART == 1
static U h9j_found(const U *found) { const U at = (U)(uintptr_t)found; return at > 0x12f0000 && at < 0x1400000 ? at : found[2]; }   // (a kept one, or found)
template <uint32_t TAG, class... A> static void __thiscall h9j_done(void *self, A... a) { h6_note<TAG>((U)(uintptr_t)self, a...); }
template <uint32_t TAG, class... A> static U *__thiscall h9j_pictured(U *self, U a, H9cText **name, const U *found, A... more) {   // (a window given a picture)
    h6_note<TAG>((U)(uintptr_t)self, a, h9j_found(found), more...);
    if (name) h9c_note(TAG, *name);
    h9i_window(self);
    return self;
}
static U *__thiscall h9j_panel(U *self, U a, H9cText **name, void *on, const U *found, U b, U side) {
    for (U v : {h6_at(self), a, (U)(name != nullptr), h6_at(on), h9j_found(found), b, side}) dev_note(0x63ccb0, v);
    h9i_window(self);
    return self;
}
static U *__thiscall h9j_line(U *self, H9cText **before, H9cText **after, U how, U colour, U other, U a, U b, U c) {
    h9c_note(0x6160d0, *before), h9c_note(0x6160d0, *after);
    for (U v : {h6_at(self), how, colour, other, a, b, c}) dev_note(0x6160d0, v);
    h9i_window(self);
    return self;
}
static void __thiscall h9j_icon(void *self, U how, U place, void *button, const U *found, void *on, U c) {
    for (U v : {h6_at(self), how, place, h6_at(button), h9j_found(found), h6_at(on), c}) dev_note(0xa47190, v);
}
static void __thiscall h9j_button_icon(void *self, const U *found, U how) { dev_note(0x67b4b0, h6_at(self)), dev_note(0x67b4b0, h9j_found(found)), dev_note(0x67b4b0, how); }
// what is asked of the player: none to 5 of them, each with up to 16 lines
static U __thiscall h9j_asked_count(void *self, U a) { h6_note<0x6c80c0>((U)(uintptr_t)self, a); return arena<U>(0x7ff0)[0]; }
static U __thiscall h9j_objective_count(void *self, U a, U b) { h6_note<0x6e99b0>((U)(uintptr_t)self, a, b); return arena<U>(0x7ff0)[0]; }
static void *__thiscall h9j_asked(void *self, U a, U k) { h6_note<0x6c8180>((U)(uintptr_t)self, a, k); return (void *)(uintptr_t)arena<U>(0x7e00)[k]; }
static void *__thiscall h9j_objective(void *self, U a, U b, U k) { h6_note<0x6e9a40>((U)(uintptr_t)self, a, b, k); return arena<void>(0x7e00 + 0x20 * k); }
static void __thiscall h9j_objectives(U *self, U a) { h6_note<0x6e9d70>((U)(uintptr_t)self, a); *(U *)0x13060b8 = (U)(uintptr_t)self; }
static U __thiscall h9j_lines(U *self) { dev_note(0x2c, h6_at(self)); return self[1]; }                // (+4: how many)
template <U TAG, int AT> static U __thiscall h9j_flag(uint8_t *self) { dev_note(TAG, h6_at(self)); return self[AT] | 0xabcd00u; }
static void *__thiscall h9j_kind_of(U *self) { dev_note(0x20, h6_at(self)); return (void *)(uintptr_t)self[4]; }
static void __thiscall h9j_make_shown(U *self) { dev_note(0x58, h6_at(self)); if (dev_next() % 2) self[0x58 / 4] = (U)(uintptr_t)arena<void>(0x1000); }
static void *g_h9j_asked[24], *g_h9j_kind[4];
static void *__thiscall h9j_group(void *self) { dev_note(0x758b10, h6_at(self)); return arena<U>(0x7ff0)[0] ? arena<void>(0x7c00) : nullptr; }   // (the same each time)
static uint8_t *__cdecl h9j_research() { dev_note(0x4366e0, 0); return arena<uint8_t>(0x7800); }
static void __thiscall h9j_rows(U *self, U n) { h6_note<0x980400>((U)(uintptr_t)self, n); self[0] = (U)(uintptr_t)dev_take(0x100), self[1] = dev_next() % 5; }
static U __thiscall h9j_advert(void *self, U k, U group) {
    h6_note<0x45ef10>((U)(uintptr_t)self, k, group);
    return dev_next() % 4 ? dev_next() % 50 : ~0u;
}
static void __thiscall h9j_adverts(U *self, U n) { h6_note<0x41bb30>((U)(uintptr_t)self, n); if (!self[0]) self[0] = (U)(uintptr_t)dev_take(0x40); }
static void __thiscall h9j_advert_chosen(U *self, U k) {   // (at times what is shown on is to be looked for again)
    h6_note<0x41e400>((U)(uintptr_t)self, k);
    if (dev_next() % 2) *((uint8_t *)self + 0x144) = 0;
}
template <U TAG> static H9cText **__fastcall h9j_numbered(H9cText **out, U k) { dev_note(TAG, k); *out = h9c_new(true); return out; }
static H9cText **__fastcall h9j_sound_name(H9cText **out, const char *from) { h9c_note(0xbdb590, from); *out = h9c_new(true); return out; }
static U __thiscall h9j_where(H9cText **t, U c, U from) { h9c_note(0xbced70, *t), dev_note(0xbced70, c), dev_note(0xbced70, from); return dev_next(); }
static H9cText **__thiscall h9j_part(H9cText **t, H9cText **out, U from, U n) {   // (at times the whole text itself)
    h9c_note(0xbd0810, *t), dev_note(0xbd0810, from), dev_note(0xbd0810, n);
    if (dev_next() % 4) *out = h9c_new(true);
    else *out = *t, (*t)->holders++;
    return out;
}
static void *__thiscall h9j_chooser(void *self, U a) {
    h6_note<0x827840>((U)(uintptr_t)self, a);
    U *const w = (U *)h9d_alloc(0x130);
    h9i_window(w);
    return w;
}
static void __fastcall h9j_says(H9cText **text, H9cText **title) { h9c_note(0x468450, *text), h9c_note(0x468450, *title); }
static std::vector<uint32_t> h9j_globals() {
    return {0x12f83f0, 0x10ec9e8, 0x130ac24, 0x130ac28, 0x1103b9c, 0x1305e20, 0x13060b8, 0x10ef3cc, 0x10ef3c0, 0x10ef5d4, 0x10ef5c8, 0x13038dc, 0x12f87c4, 0x10ef98c, 0x10eeab0,
            0x12f8084, 0xf516dc, 0x10edd18, 0x12f8068, 0x12f8028, 0x10f0cb8, 0x10f0cac, 0x10f0ca4, 0x1306208, 0x13ce008, 0x1306224, 0x12fa108, 0x1304260, 0x12fe044, 0x12fdb20,
            0x12fb464, 0x1106e38, 0x10f2534, 0x1303578, 0x1305f4c, 0x1305f44, 0x1300750, 0x13015c0, 0x1303fc0, 0x1310f9c, 0x130654c, 0x130abd4, 0x1306c7c, 0x130b5c8,
            0x1341de0, 0x13428e4, 0x1306ac8, 0x12f8000, 0x13412a4, 0x1306214, 0x12f8144, 0x13ce014, 0x12f805c, 0x1103b38, 0x1103b34, 0x13cdfe0, 0x12f7e94, 0x12f7e9c, 0x1310fb4};
}
static const std::vector<uint32_t> h9j_all = h9j_globals();
static void h9j_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9i_set_up(r, at, scope);
    for (U o = 0x9000; o < 0xb100; o += 4) arena<U>(o)[0] = r.next();
    arena<U>(0x2c)[0] = 0xb100;
    U *self = arena<U>(0x100), *a = arena<U>(0x60);
    g_h9h_calls[0xe4 / 4] = (void *)&h9j_done<0xe4>;
    U *const asked = (U *)g_h9j_asked, *const kind = (U *)g_h9j_kind;
    asked[0x2c / 4] = (U)(uintptr_t)h9j_lines, asked[0x3c / 4] = (U)(uintptr_t)&h9j_flag<0x3c, 8>, asked[0x40 / 4] = (U)(uintptr_t)&h9j_flag<0x40, 9>;
    asked[0x20 / 4] = (U)(uintptr_t)h9j_kind_of, asked[0x58 / 4] = (U)(uintptr_t)h9j_make_shown;
    kind[1] = (U)(uintptr_t)&h9i_called<4>, kind[2] = (U)(uintptr_t)&h9j_flag<8, 4>, kind[3] = (U)(uintptr_t)&h9j_flag<0xc, 5>;
    // the globals h9i_set_up gives are its own: only those kept here
    U *const n = arena<U>(0x3000);
    U left = 0;
    for (U k = 0; k < n[0]; k++)
        if (std::find(h9j_all.begin(), h9j_all.end(), n[1 + 2 * k]) != h9j_all.end()) n[1 + 2 * left] = n[1 + 2 * k], n[2 + 2 * left++] = n[2 + 2 * k];
    n[0] = left;
    for (U g : {0x1305e20, 0x10ef3c0, 0x10ef5d4, 0x10ef5c8, 0x10ef98c, 0x10f0cb8, 0x10f0cac, 0x10f0ca4, 0x1306208, 0x13ce008, 0x12fe044, 0x12fdb20, 0x12fb464, 0x10f2534, 0x1303578})
        h9h_give(g, r.next());
    h9h_give(0x12f8084, A(0x7f00)), arena<U>(0x7f2c)[0] = A(0x1200);
    h9h_give(0x12f8144, A(0x1dc0)), h9h_give(0x12f7e9c, A(0x1dc0)), h9h_give(0x1103b34, A(0x1dc0));
    for (U g : {0x12fa108, 0x1304260, 0x1300750, 0x13015c0, 0x1303fc0}) h9h_give(g, r.range(0, 3) ? (U)(uintptr_t)h9i_chars(0x7f40 + 0x10 * (g >> 2 & 7), r) : 0);
    const auto kinds = [&](std::initializer_list<std::pair<U, U>> known, bool all) {   // (as hand9i.inc's)
        arena<U>(0x8700)[5] = A(0x8720), arena<U>(0x8700)[6] = all || r.range(0, 5) ? 4 : r.range(0, 4);
        U k = 0;
        for (const auto &of : known) {
            h9h_give(of.first, k), arena<U>(0x8720)[k] = all || r.range(0, 3) ? A(0x8740 + 0x20 * k) : 0;
            arena<U>(0x8740 + 0x20 * k++)[4] = of.second;
        }
    };
    const auto rows = [&](U place) {   // the rows of before, and what is asked now
        const U count = r.range(0, 3);
        self[place / 4] = A(0x9000), self[place / 4 + 1] = count, self[place / 4 + 2] = count + r.range(0, 3);
        for (U o = 0; o < 0x50 * count; o += 4) arena<U>(0x9000 + o)[0] = r.range(0, 2) ? A(0x4000 + 0x100 * r.range(0, 0x30)) : 0;
        arena<U>(0x7ff0)[0] = r.range(0, 5);
        for (U k = 0; k < 5; k++) {
            arena<U>(0x8000 + 0x20 * k)[0] = (U)(uintptr_t)g_h9j_asked;
            for (U base : {0x7e00u, 0x8000u})
                if (at == 0x6edeb0 || base == 0x8000) {
                    U *const item = arena<U>(base + 0x20 * k);
                    item[0] = (U)(uintptr_t)g_h9j_asked, item[1] = r.range(0, 3) ? r.range(0, 4) : r.range(0, 16), item[2] = r.range(0, 1) | r.range(0, 1) << 8;
                }
            if (at == 0x6ccf70) arena<U>(0x7e00)[k] = A(0x8000 + 0x20 * k);
        }
    };
    switch (at) {
    case 0x6ccf70: rows(0xe0), self[0xec / 4] = r.range(0, 5) ? A(0x7800) : 0; break;
    case 0x6edeb0: rows(0x104), h9h_give(0x13060b8, r.range(0, 1) ? A(0x7800) : 0); break;
    case 0x790100:
        a[3] = A(0x7800), arena<U>(0x7800)[0] = (U)(uintptr_t)g_h9i_object, arena<U>(0x7c10)[0] = r.range(0, 5);
        kinds({{0x1306c7c, r.range(0, 1) ? 0x10 : 0x20}}, false);
        if (r.range(0, 1)) arena<U>(0x8720)[0] = 0;
        for (U o : {0x128, 0x11c}) if (r.range(0, 1)) self[o / 4] = 0;
        break;
    case 0x64c950: h9h_real(0x12f8068, r, 0, 300), h9h_real(0x12f8028, r, 0, 300); break;
    case 0x710060: h9h_give(0x1306224, r.range(0, 1)), a[3] = r.range(0, 1) ? r.next() : 0; break;
    case 0xaa7100: a[3] = A(0x7800), arena<U>(0x7824)[0] = A(0x1000); break;
    case 0x648940:
        a[3] = A(0x7800), arena<U>(0x7800)[0] = (U)(uintptr_t)g_h9i_object, arena<uint8_t>(0x7aa4)[0] = r.range(0, 1), arena<U>(0x7ff0)[0] = r.range(0, 3);
        arena<U>(0x7c44)[0] = r.range(0, 1) ? 10 : r.range(0, 12);
        kinds({{0x130654c, 0x400}, {0x130abd4, 0x40}}, false);
        h9h_give(0x10edd18, r.range(0, 1) ? r.next() | 1 : 0), h9h_give(0xf516dc, r.next());
        break;
    case 0x4224f0: {
        a[2] = r.range(0, 3) ? A(0x7800) : 0;
        arena<U>(0x178c)[0] = A(0x7800), arena<U>(0x7800)[0] = (U)(uintptr_t)g_h9i_animal;
        kinds({{0x130b5c8, 0}}, true);
        arena<U>(0x1780)[8] = A(0x17c0), arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17c0);
        arena<U>(0x789c)[0] = A(0x7a00), arena<U>(0x7a08)[0] = r.range(0, 2) ? 0x10000 * r.range(0, 4) + r.range(0, 9) : r.next(), arena<U>(0x7ae8)[0] = r.range(0, 40);
        arena<U>(0x7884)[0] = A(0x7b80), arena<U>(0x7b8c)[0] = A(0x7ba0), arena<U>(0x7bb8)[0] = A(0x7bc0), arena<U>(0x7bc0)[0] = r.range(0, 3) ? A(0x7bc4) : 0;
        arena<U>(0x7bc4)[0] = r.range(-1, 5);
        arena<U>(0x79b8)[0] = r.range(-2, 5);
        h9h_give(0x1106e38, A(0x8000)), arena<U>(0x8014)[0] = A(0x8040), arena<U>(0x8018)[0] = r.range(0, 4), arena<U>(0x801c)[0] = r.range(0, 1) ? A(0x8080) : 0;
        for (U k = 0; k < 4; k++) arena<U>(0x8040)[k] = r.range(0, 3) ? A(0x8080 + 0x50 * k) : 0;
        for (U k = 0; k < 4; k++) arena<U>(0x80c4 + 0x50 * k)[0] = r.range(-1, 3);
        arena<U>(0x8854)[0] = r.range(0, 7);
        break;
    }
    case 0x63ba10: a[2] = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu; break;
    case 0x6c8cd0: {
        for (U k = 0x1b0; k <= 0x210; k += 4) {
            U *const w = arena<U>(0x9000 + 0x40 * (k - 0x1b0));
            h9g_window(r, w), w[0] = (U)(uintptr_t)g_h9h_calls, self[k / 4] = (U)(uintptr_t)w;
        }
        self[0x214 / 4] = A(0xa900), self[0x218 / 4] = r.next(), h9g_window(r, arena<U>(0xa900)), arena<U>(0xa900)[0] = (U)(uintptr_t)g_h9h_calls;
        U *const list = arena<U>(0xaa00), *const picked = arena<U>(0xae00);
        for (U *w : {list, picked}) h9g_window(r, w), w[0] = (U)(uintptr_t)g_h9h_calls;
        self[0x118 / 4] = A(0xaa00), self[0x1a8 / 4] = A(0xae00), self[0x1a0 / 4] = A(0xb000);
        h9d_listed(list);
        const U count = arena<U>(0x7ff0)[0] = r.range(0, 1) ? r.range(0, 3) : r.range(0, 9);
        picked[0x174 / 4] = r.range(-1, (int)count - 1);
        h9h_give(0x1305f4c, r.range(0, 6)), h9h_give(0x1305f44, A(0x7d00));
        for (U k = 0; k < 6; k++) {
            U *const of = arena<U>(0x7d40 + 0x10 * k);
            arena<U>(0x7d00)[k] = A(0x7d40 + 0x10 * k), of[0] = (U)(uintptr_t)g_h9j_kind, of[1] = (r.range(0, 4) ? 1 : 0) | (r.range(0, 2) ? 0x100 : 0);
        }
        for (U k = 0; k < 9; k++) {
            U *const item = arena<U>(0x8000 + 0x60 * k);
            arena<U>(0x7e00)[k] = A(0x8000 + 0x60 * k), item[0] = (U)(uintptr_t)g_h9j_asked, item[4] = A(0x7d40 + 0x10 * r.range(0, 7)), item[0x58 / 4] = r.range(0, 1) ? A(0x1000) : 0;
        }
        break;
    }
    case 0x8883a0: {
        a[2] = A(0x7800), a[3] = r.range(0, 1) ? A(0x7a00) : 0, a[4] = r.next(), a[5] = A(0x7a40), a[6] = A(0x7c00);
        arena<U>(0x7800)[0] = r.range(0, 4), arena<U>(0x7804)[0] = A(0x7820), arena<U>(0x7808)[0] = r.range(0, 3), arena<U>(0x780c)[0] = A(0x7840);
        arena<U>(0x7a44)[0] = r.range(0, 3), arena<U>(0x7a4c)[0] = A(0x7a60);
        for (U k = 0; k < 4; k++) {
            char *const name = arena<char>(0x7860 + 0x10 * k);
            const int letters = r.range(0, 8);
            for (int i = 0; i <= letters; i++) name[i] = i < letters ? (char)r.range(':', 'z') : 0;
            arena<U>(0x7820)[k] = r.range(0, 4) ? A(0x7860 + 0x10 * k) : 0, *arena<float>(0x7a60 + 4 * k) = r.real(0, 20);
            arena<U>(0x7840)[k] = r.range(0, 4) ? A(0x8000 + 0x100 * k) : 0;
            U *e = arena<U>(0x8000 + 0x100 * k);
            for (int i = r.range(0, 6); i--;) {
                const U what = r.range(0, 5) ? r.range(1, 4) : r.range(5, 9);
                *(float *)e = r.real(0, 30), e[1] = what, e += 2;
                if (what == 3 || what == 4) e[0] = r.next(), *(float *)&e[1] = r.real(0, 30), e += 2;
            }
            e[1] = 0;
        }
        arena<U>(0x7d70)[0] = A(0x7e00);
        h9h_give(0x1310f9c, r.range(0, 1) | r.range(0, 1) << 8);
        break;
    }
    }
}
static Result h9j_run(void *fn, U at, int arguments) {
    if (arguments < 5) return h9h_run(fn, at, arguments, h9j_all);
    const U *n = arena<U>(0x3000), *a = arena<U>(0x60);
    for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
    return Result{((U(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3], a[4], a[5], a[6])};
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9J(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9j_set_up(r, AT, SCOPE); }, [](void *fn) { return h9j_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {
            H9J(0x6ccf70, 0, 0), H9J(0x6edeb0, 0, 0), H9J(0xa054d0, 0x1341de0, 4), H9J(0xa423d0, 0x13428e4, 4), H9J(0x790100, 0x1306ac8, 4), H9J(0x64c950, 0x12f8000, 4),
            H9J(0x9806b0, 0x13412a4, 2), H9J(0x710060, 0x1306214, 4), H9J(0xaa7100, 0x13ce014, 4), H9J(0x648940, 0x12f805c, 4), H9J(0x4224f0, 0x1103b38, 3),
            H9J(0xa9dbb0, 0x13cdfe0, 4), H9J(0x63ba10, 0x12f7e94, 3), H9J(0x6c8cd0, 0, 0), H9J(0x8883a0, 0x1310fb4, 7)};
#undef H9J
#define DONE(AT, ...) Stub{AT, (void *)&h9j_done<AT __VA_OPT__(, ) __VA_ARGS__>}
#define MADE(AT, ...) Stub{AT, (void *)&h9i_made<AT __VA_OPT__(, ) __VA_ARGS__>}
        const std::vector<Stub> own = {
            MADE(0x63b780, U), MADE(0x6af7e0), MADE(0x6abd90), MADE(0x6a8d00, U), MADE(0x67be80, U, U), MADE(0x6846f0, U, U), MADE(0x6a07e0, U), MADE(0x6a3540, U, U), MADE(0x6a43e0, U),
            MADE(0xa04da0, U), MADE(0xa08010, U, U, U), MADE(0x6a2620, U, U), MADE(0xa46870, U), MADE(0x648940, U, U), MADE(0x7ae890, U), MADE(0x64c060, U, U), MADE(0x70f2d0),
            MADE(0xaa6060), MADE(0x7e3cf0, U, U), MADE(0x7f4540, U, U), MADE(0x467a80), MADE(0x41d4c0, U, U), MADE(0x67c370, U), MADE(0x888140, U, U, U), MADE(0x8868b0, U, U, U, U),
            {0x69a280, (void *)&h9j_pictured<0x69a280, U>}, {0x6ab4e0, (void *)h9i_label}, {0x69f710, (void *)h9i_list}, {0x6ab2a0, (void *)h9i_text},
            {0x63ccb0, (void *)h9j_panel}, {0x6160d0, (void *)h9j_line}, {0xa47190, (void *)h9j_icon}, {0x67b4b0, (void *)h9j_button_icon}, {0x6b0230, (void *)h9i_round},
            {0x6c80c0, (void *)h9j_asked_count}, {0x6e99b0, (void *)h9j_objective_count}, {0x6c8180, (void *)h9j_asked}, {0x6e9a40, (void *)h9j_objective}, {0x6e9d70, (void *)h9j_objectives},
            {0x758b10, (void *)h9j_group}, {0x4366e0, (void *)h9j_research}, {0x980400, (void *)h9j_rows}, {0x45ef10, (void *)h9j_advert}, {0x41bb30, (void *)h9j_adverts},
            {0x41e400, (void *)h9j_advert_chosen}, {0x4c3eb0, (void *)&h9j_numbered<0x4c3eb0>}, {0xa7c8c0, (void *)&h9j_numbered<0xa7c8c0>}, {0xbdb590, (void *)h9j_sound_name},
            {0xbced70, (void *)h9j_where}, {0xbd0810, (void *)h9j_part}, {0xbcffe0, (void *)&h9c_room<0xbcffe0>}, {0x827840, (void *)h9j_chooser}, {0x468450, (void *)h9j_says},
            {0x805700, (void *)h9f_handle}, {0x7c8700, (void *)&h9i_called<0x7c8700>}, {0x63a860, (void *)&h9g_exact<0x63a860, U>}, {0x458130, (void *)&h9d_some_text<0x458130>},
            {0x9846f0, (void *)h9i_is_kind}, {0x984ba0, (void *)&h9i_kind_picture<0x984ba0>}, {0x984ec0, (void *)&h9i_kind_picture<0x984ec0>}, {0x4f06b0, (void *)h9d_art},
            {0x453630, (void *)h9d_language}, {0xa45310, (void *)&h9g_point<0xa45310, U, U>}, {0x6abbd0, (void *)&h9g_point<0x6abbd0>}, {0x69f370, (void *)&h9g_point<0x69f370>},
            {0xbcdfc0, (void *)h9d_alloc}, {0xbd14e0, (void *)h9h_tooltip}, {0x41cb90, (void *)h9d_picture}, {0x6b1640, (void *)h9f_put}, {0xbe7450, (void *)&h9d_rect<0xbe7450>},
            {0x6afd40, (void *)h9g_title}, {0x67bb20, (void *)&h9h_c_text<0x67bb20>}, {0x4d7e70, (void *)&h9h_c_text<0x4d7e70>}, {0x67b4f0, (void *)&h9d_text<0x67b4f0>},
            {0x6ae070, (void *)h9f_tells}, {0x6a41d0, (void *)&h9h_point<0x6a41d0>},
            DONE(0x67b710, U, U, U, U, U, U, U), DONE(0x67b800, U, U), DONE(0x67a7a0, U), DONE(0x67a580, U), DONE(0x67a8c0, U), DONE(0x67a8a0, U), DONE(0x67b3c0, U, U),
            DONE(0x6b0990), DONE(0x6a3e90), DONE(0xcd2b30, U), DONE(0x6a82d0, U, U, U), DONE(0x6a7920, U, U), DONE(0x6a8300, U), DONE(0x6a2b80, U, U), DONE(0x6a3120, U),
            DONE(0x6a9e50, U, U), DONE(0x6ad0b0, U), DONE(0x6cca80), DONE(0x6ed990), DONE(0x441030), DONE(0x441090), DONE(0x6a5e20, U, U, U), DONE(0xa40c80), DONE(0x980160),
            DONE(0x63b3d0, U, U, U), DONE(0xaa5f80), DONE(0xaa6d40, U), DONE(0xaa5b70), DONE(0x4214f0), DONE(0x6d6160), DONE(0x8849b0, U), DONE(0x8850f0, U, U), DONE(0x8860f0),
            DONE(0x659770, U)};
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;
            for (const Stub &s : own)
                if (s.first != c.at) stubs.push_back(s);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9j_all);
            quick(t);
        }
    }
#endif
