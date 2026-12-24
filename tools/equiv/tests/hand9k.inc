// Hand-written batch 9k (forever/src/rewrite/hand9k.cpp): more windows made whole, set up as hand9j.inc's are, and what is said of a
// park, a VIP and a button. What each looks at is at 0x7800 to 0xB000; a picture's own numbers at 0x8E00.
#if EQUIV_PART == 1
// what is done without a window: the numbers it is given, as they are
template <uint32_t TAG, class... A> static U __fastcall h9k_bytes(U a, U b) { dev_note(TAG, a & 0xff), dev_note(TAG, b & 0xff); return 0; }
static U __fastcall h9k_leave(U how) { dev_note(0x642c50, how & 0xff); return 0; }
static U __thiscall h9k_begins(void *self, U a) { h6_note<0x1c>((U)(uintptr_t)self, a); return dev_next() % 5 ? dev_next() | 1 : dev_next() << 8; }
static void __cdecl h9k_leaves() { dev_note(0x6a6760, 0); }
static U *__thiscall h9k_picture(U *self, U a, H9cText **name, const U *found, U b) {
    h9j_pictured<0x69a280, U>(self, a, name, found, b);
    self[0xcc / 4] = (U)(uintptr_t)arena<void>(0x8e00);
    return self;
}
static U *__thiscall h9k_button(U *self, U a, H9cText **name, U b, U c) {   // (with what it says when it can't be pressed)
    h9i_made<0x67be80, U, U>(self, a, name, b, c);
    self[0x124 / 4] = (U)(uintptr_t)h9c_new(true);
    return self;
}
static void __thiscall h9k_placed(void *self, U place, void *w, const U *found) { for (U v : {h6_at(self), place, h6_at(w), h9j_found(found)}) dev_note(0x63b3d0, v); }
static void __thiscall h9k_told(void *self, H9cText *text, H9cText *second, void *heard_by, U a, H9cText *last, U seconds) {
    for (H9cText *t : {text, second, last}) h9c_note(0x6a6ac0, t), h9d_drop(t);
    for (U v : {h6_at(self), h6_at(heard_by), a, seconds}) dev_note(0x6a6ac0, v);
}
static U *__thiscall h9k_player(U *self, U a, U b, U sound, U c) {
    h6_note<0x47cee0>((U)(uintptr_t)self, a, b, sound, c);
    for (int k = 0; k < 0x19; k++) self[k] = dev_next();
    if (dev_next() % 2) self[6] = 0;
    if (dev_next() % 2) ((uint8_t *)self)[0x11] = 0;
    return self;
}
template <uint32_t TAG, uint32_t AT, class... A> static U *__thiscall h9k_kept(U *self, A... a) {   // (an object that keeps itself)
    h6_note<TAG>((U)(uintptr_t)self, a...);
    *(U *)(uintptr_t)AT = (U)(uintptr_t)self;
    self[0x2c / 4] = dev_next();
    return self;
}
static U *__thiscall h9k_news(U *self, U what, U a, U b) { h6_note<0x772590>((U)(uintptr_t)self, what, a, b); self[1] = 0; return self; }
static void __thiscall h9k_tell(void *self, U *news) {   // (the question of hand9k.cpp's park gets its answers)
    h6_note<0x7b5010>((U)(uintptr_t)self, (U)(uintptr_t)news);
    if (news[1] != 0xf0) return;
    for (int k = 0; k < 6; k++) dev_note(0x7b5010, news[k]);
    news[5] = 1 + dev_next() % 300, news[3] = dev_next() % (news[5] + 1), news[4] = dev_next() % 60;
}
template <uint32_t TAG, uint32_t AT, class... A> static void *__thiscall h9k_there(void *self, A... a) { h6_note<TAG>((U)(uintptr_t)self, a...); return arena<void>(AT); }
template <uint32_t TAG, uint32_t AT> static void *__cdecl h9k_one() { dev_note(TAG, 0); return arena<void>(AT); }
static void __thiscall h9k_nudge(void *self, const U *by) { for (U v : {h6_at(self), by[0], by[1], by[2]}) dev_note(0xa62f30, v); }
static U *__thiscall h9k_time_button(U *self, U speed, U a, H9cText **name, U b) {
    h6_note<0x62e550>((U)(uintptr_t)self, speed, a, b), h9c_note(0x62e550, *name);
    h9i_window(self);
    return self;
}
static U *__thiscall h9k_shapes(U *self, U a, H9cText **name, U editor, U brush, U b, U c, U d) {
    h9i_made<0x8ce120, U, U, U, U, U>(self, a, name, editor, brush, b, c, d);
    U *const buttons = (U *)dev_take(0x20);
    for (int k = 0; k < 4; k++) buttons[k] = dev_next();
    self[0x13c / 4] = (U)(uintptr_t)buttons, self[0x140 / 4] = (U)(uintptr_t)dev_take(0xa0), self[0x144 / 4] = (U)(uintptr_t)dev_take(0xa0);
    self[0x148 / 4] = (U)(uintptr_t)dev_take(0x20);
    return self;
}
static void __fastcall h9k_names_button(U button, void *menu, H9cText **name) { dev_note(0x8dc760, button), dev_note(0x8dc760, h6_at(menu)), h9c_note(0x8dc760, *name); }
static U __thiscall h9k_row_says(void *self, H9cText **to) {   // (the row's own name, or nothing)
    dev_note(0xa58af0, h6_at(self)), h9c_note(0xa58af0, *to);
    if (dev_next() % 3) return dev_next() << 8;
    h9d_drop(*to), *to = h9c_new(true);
    return dev_next() | 1;
}
static void __thiscall h9k_base(void *self, H9cText **out) { dev_note(0x5ce020, h6_at(self)), *out = h9c_new(true); }
static void *__thiscall h9k_model(void *self, H9cText **name) { dev_note(0x5ce040, h6_at(self)), h9c_note(0x5ce040, *name); return dev_next() % 4 ? nullptr : arena<void>(0x1000); }
static H9cText **__fastcall h9k_after(H9cText **out, const char *a, H9cText **b) { h9c_note(0x403ce0, a), h9c_note(0x403ce0, *b); *out = h9c_new(true); return out; }
static U __thiscall h9k_wants(void *self, U wish, U kind) { h6_note<0x6f0d80>((U)(uintptr_t)self, wish, kind); return dev_next() % 5 ? 0 : 1 + dev_next() % 2; }
static H9cText **__fastcall h9k_date(H9cText **out, U a, U date) { dev_note(0x444780, a & 0xff), dev_note(0x444780, date); *out = h9c_new(true); return out; }
static void __fastcall h9k_to_chars(uint16_t *to, H9cText **from) { h9c_note(0xcd21a0, *from); to[0] = 'x', to[1] = 0; }
static void __cdecl h9k_wide_print(uint16_t *to, const uint16_t *format, U n) { dev_note(0xbcfe30, format[0]), dev_note(0xbcfe30, n); to[0] = 'y', to[1] = 'z', to[2] = 0; }
static int __cdecl h9k_print(char *to, const char *format, U low, U high) { h9c_note(0xddcdb5, format), dev_note(0xddcdb5, low), dev_note(0xddcdb5, high); strcpy(to, "1.25"); return 4; }
static void __fastcall h9k_local(char *s) { h9c_note(0x49d480, s); s[1] = ','; }
static U *__thiscall h9k_animals(U *self, H9cText **species) { h9c_note(0x6f2160, *species); for (int k = 0; k < 17; k++) self[k] = k; return self; }
static void __thiscall h9k_count(void *self, U *count) { dev_note(0xb6c2e0, h6_at(self)), dev_note(0xb6c2e0, count[2]); count[1] = dev_next() % 40; }
static void __thiscall h9k_counted(U *self) { dev_note(0x6f21f0, self[2]); }
static void __thiscall h9k_room(H9cText **held, U n) {   // (room made, all the text's)
    dev_note(0xbcffe0, n);
    H9cText *const t = *held;
    if (n <= t->room && dev_next() % 3) return;
    uint16_t *const to = (uint16_t *)h9d_alloc(2 * n + 0x40);
    memcpy(to, t->chars, 2 * t->length + 2), t->chars = to, t->room = n;
}
static void *__thiscall h9k_next_object(void *self, void *last) {
    dev_note(0x4cce80, h6_at(self)), dev_note(0x4cce80, last ? h6_at(last) : 1);
    const U k = last ? (h6_at(last) - 0x9000) / 0x300 + 1 : 0;
    return k < arena<U>(0x7ff0)[0] ? arena<void>(0x9000 + 0x300 * k) : nullptr;
}
static U __fastcall h9k_litter(U a, U, U since) { for (U v : {a & 0xff, since}) dev_note(0x79c1a0, v); return dev_next() % 3 ? dev_next() % 200 : 0; }
// streams: each with a number of its own at +8, and where it is at +0x30
struct H9kStream { U words[13]; };
template <uint32_t TAG> static U *__thiscall h9k_stream(U *self) { if (TAG == 0xbdbd90) self[13] = 0xf11e;   // (a word more than the others)
    self[2] = dev_next(), self[12] = (U)(uintptr_t)self, dev_note(TAG, self[2]); return self; }
static U *__thiscall h9k_stream_copy(U *self, const U *from) { self[2] = from[2] + 1, self[12] = (U)(uintptr_t)self, dev_note(0xbd9c10, from[2]); return self; }
static U *__fastcall h9k_open(U *self, H9cText **file, H9kStream as) {
    h9c_note(0xbd9f00, (const char *)(*file)->chars), dev_note(0xbd9f00, as.words[2]), dev_note(0xbd9f00, as.words[12] == (U)(uintptr_t)&as);
    self[2] = dev_next(), self[12] = (U)(uintptr_t)self, self[13] = 0xf11e;   // (what opening a file gives is a word longer than the one handed on)
    return self;
}
static U *__thiscall h9k_base_stream(U *self, U a) { dev_note(0xbdbe60, self[2]), dev_note(0xbdbe60, a); return self; }
static void __thiscall h9k_reads(U *self, const U *from) { dev_note(0xbd9d20, self[2]), dev_note(0xbd9d20, from[2]), self[2] ^= from[2]; }
static void __thiscall h9k_stream_gone(U *self) { dev_note(0xbd99e0, self[2]), dev_note(0xbd99e0, self[12] == (U)(uintptr_t)self); }
static U __thiscall h9k_file_there(H9cText **file) { h9c_note(0xbdac20, (const char *)(*file)->chars); return dev_next() % 4 ? dev_next() | 1 : dev_next() << 8; }
template <uint32_t TAG> static U *__thiscall h9k_list(U *self, H9cText **name, const U *from, U a) {
    h9c_note(TAG, (const char *)(*name)->chars), dev_note(TAG, from[2]), dev_note(TAG, a);
    self[1] = self[2] = dev_next();
    return self;
}
static U __thiscall h9k_is_well(const U *self, U a) { dev_note(0xbd1420, self[1]), dev_note(0xbd1420, a); return self[1]; }
// what is drawn for the developers
static void __thiscall h9k_draw_point(void *self, const U *at, U size, const U *colour) { for (U v : {h6_at(self), at[0], at[1], at[2], size, colour[0]}) dev_note(0x482160, v); }
static void __thiscall h9k_draw_frame(void *self, const U *m, U size) { for (int k = 0; k < 16; k++) dev_note(0x481d40, m[k]); dev_note(0x481d40, h6_at(self)), dev_note(0x481d40, size); }
static void __thiscall h9k_frame(void *self, U *to, U which) { h6_note<0x8c>((U)(uintptr_t)self, which); for (int k = 0; k < 16; k++) to[k] = dev_next(); }
static void *g_h9k_places[3] = {nullptr, nullptr, (void *)h9k_frame};
static void *g_h9k_camera[24];

static const std::vector<uint32_t> h9k_texts = {
    0x1301e9c, 0x13050b4, 0x12fa3a8, 0x13031dc, 0x1300280, 0x1302ecc, 0x1303700, 0x12fd0a0, 0x1302820, 0x1305728, 0x12fedf0, 0x12f9fb8, 0x130458c, 0x12ff1e0, 0x12fcea8,
    0x12fc1dc, 0x12fe744, 0x12f9b3c, 0x12fc540, 0x1303834, 0x12fec30, 0x12fe178, 0x1304730, 0x12fb100, 0x1302174, 0x1302708, 0x12fb5b4, 0x12f9554, 0x12fca80, 0x13034b4,
    0x1302270, 0x12f8930, 0x12fb970, 0x12fa904, 0x12fce00, 0x12fdfd4, 0x12f9ce0, 0x12f9a94, 0x130029c, 0x12fa31c, 0x13015a4, 0x12fe1e8, 0x12fac84, 0x12fe3e0, 0x130419c,
    0x12fbc80, 0x12fbdec, 0x12fc850, 0x13055d8, 0x1305220, 0x12fadd4, 0x12fff1c, 0x12fba6c, 0x12fb640, 0x1304864, 0x12fe5d8, 0x12fc7c4, 0x1302db4, 0x1301d30, 0x1303d90,
    0x12fa744, 0x1303460, 0x12fa798, 0x1304ea0, 0x12fd12c};
static std::vector<uint32_t> h9k_globals() {
    std::vector<uint32_t> v = {0x12f83f0, 0x10ec9e8, 0x130ac24, 0x130ac28, 0x12f8084, 0x1306194, 0x13038dc, 0x1305dd8, 0x12fd7bc, 0x1306cd0, 0x134292c, 0x1311650, 0x1342740,
                               0x13cea0c, 0x13ce9fc, 0x13cea18, 0x13cea14, 0x13ce9ec, 0x13cea30, 0x13ce9f8, 0x10f2900, 0x13cea10, 0x1342708, 0x10f2904, 0x1311644, 0x12f8080,
                               0x1103c7c, 0x10edcf8, 0x1106c48, 0x13429a8, 0x13ce698, 0x10f26fc, 0x10f2700, 0x10ee428, 0x12f5048, 0x10ee430, 0x10ee434, 0x13428fc, 0x12f560c,
                               0x13ceee8, 0x12f4e4c, 0x12f51b4, 0x1106c54, 0x130bbec, 0x130b5c8, 0x13d0188, 0x13d0198, 0x12f54c0};
    v.insert(v.end(), h9k_texts.begin(), h9k_texts.end());
    for (U k = 0; k < 0x60; k++) v.push_back(0x10f07b8 + 4 * k);
    return v;
}
static const std::vector<uint32_t> h9k_all = h9k_globals();
static void h9k_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9j_set_up(r, at, scope);
    U *const self = arena<U>(0x100), *const a = arena<U>(0x60), *const n = arena<U>(0x3000);
    U left = 0;
    for (U k = 0; k < n[0]; k++)
        if (std::find(h9k_all.begin(), h9k_all.end(), n[1 + 2 * k]) != h9k_all.end()) n[1 + 2 * left] = n[1 + 2 * k], n[2 + 2 * left++] = n[2 + 2 * k];
    n[0] = left;
    if (scope) h9h_give(scope, A(0x1d40));
    const auto real = [&r](U o, float lo, float hi) { *arena<float>(o) = r.real(lo, hi); };
    const auto kinds = [&](std::initializer_list<std::pair<U, U>> known, bool all) {
        arena<U>(0x8700)[5] = A(0x8720), arena<U>(0x8700)[6] = all || r.range(0, 5) ? 4 : r.range(0, 4);
        U k = 0;
        for (const auto &of : known) {
            h9h_give(of.first, k), arena<U>(0x8720)[k] = all || r.range(0, 5) ? A(0x8740 + 0x20 * k) : 0;
            arena<U>(0x8740 + 0x20 * k++)[4] = of.second;
        }
    };
    arena<U>(0x8e0c)[0] = A(0x8e10), real(0x8e18, 100, 400);
    for (U k = 0; k < h9k_texts.size(); k++) h9h_give(h9k_texts[k], r.range(0, 5) ? (U)(uintptr_t)h9i_chars(0xb200 + 0x10 * k, r) : 0);
    arena<U>(0x2c)[0] = 0xb800;
    switch (at) {
    case 0x6ef5d0:
        a[0] = r.range(0, 13);
        h9h_give(0x1305dd8, r.range(0, 2) ? A(0x7c00) : 0), h9h_give(0x1306cd0, r.range(0, 2) ? A(0x8000) : 0), h9h_give(0x134292c, r.range(0, 1) ? A(0x8100) : 0);
        h9h_give(0x1311650, r.range(0, 1) ? A(0x8200) : 0), h9h_give(0x1342740, A(0x8300)), h9h_give(0x12fd7bc, r.next());
        real(0x7c64, 0, 30);
        break;
    case 0xb4d870:
        a[2] = r.next(), a[3] = A(0x7800);
        arena<U>(0x7c04)[0] = r.range(0, 4) ? A(0x7d00) : 0, strcpy(arena<char>(0x7d00), r.range(0, 1) ? "Zebra" : "Lion");
        {
            U place = 0x7e00;
            for (U g : {0x13cea18, 0x13cea14, 0x13ce9ec, 0x13cea30, 0x13ce9f8}) h9h_give(g, h9i_held(place, r)), place += 0x30;
        }
        h9h_give(0x13ce9fc, r.next());
        break;
    case 0xb504e0:
        a[1] = A(0x7800);
        if (r.range(0, 1)) arena<uint8_t>(0x78ac)[0] = 0;
        h9h_give(0x1342708, A(0x7c00)), arena<U>(0x7c00)[0] = r.range(0, 2) ? A(0x7d00) : 0;
        if (r.range(0, 1)) arena<uint8_t>(0x7da4)[0] = 0;
        arena<uint8_t>(0x78ac)[0] = arena<uint8_t>(0x78ac)[0] != 0;
        h9h_give(0x10f2904, r.next());
        arena<U>(0x7f28)[0] = A(0x1200);
        break;
    case 0x8d0bf0: a[1] = r.next(); break;
    case 0x655500: h9h_give(0x1103c7c, r.range(0, 1) ? r.next() : 0); break;
    case 0xb05430:
    case 0x503f60:
        a[2] = r.next(), a[3] = r.range(0, 7) ? A(0x7800) : 0;
        for (U o : {0x7800, 0x780c}) arena<U>(o)[0] = (U)(uintptr_t)g_h9k_camera;
        g_h9k_camera[0x1c / 4] = (void *)h9k_begins;
        g_h9k_camera[0x38 / 4] = (void *)&h9i_number<0x38>, g_h9k_camera[0x3c / 4] = (void *)&h9i_number<0x3c>, g_h9k_camera[0x40 / 4] = (void *)&h9i_number<0x40>;
        g_h9k_camera[0x44 / 4] = (void *)&h9i_number<0x44>, g_h9k_camera[0x4c / 4] = (void *)&h9i_called<0x4c>, g_h9k_camera[0x54 / 4] = (void *)&h9i_called<0x54>;
        g_h9k_camera[0x58 / 4] = (void *)&h9i_called<0x58>;
        for (U g : {0x10f26fc, 0x10f2700, 0x10ee428, 0x10ee430, 0x10ee434}) h9h_real(g, r, 5, 300);
        for (U k = 0; k < 0x60; k++) h9h_real(0x10f07b8 + 4 * k, r, -1000, 1000);
        h9h_give(0x10edcf8, r.range(0, 1) ? r.next() : 0), h9h_give(0x13429a8, r.range(0, 1) ? A(0x8000) : 0);
        h9h_give(0x1106c48, r.range(0, 3) ? A(0x8100) : 0), arena<U>(0x8174)[0] = r.range(0x15, 0x18);
        self[0x108 / 4] = r.range(0, 4);
        break;
    case 0xa49ab0: {
        a[0] = A(0x70), a[1] = r.range(0, 3) ? r.range(0, 1) : 2;
        const U nothing = r.range(0, 1);   // (under the mouse, of the window's own)
        for (U k = 0x230; k < 0x35c; k += 4) {
            self[k / 4] = A(0x9000 + 0x100 * ((k - 0x230) / 4 % 30));
            if (nothing) arena<U>(self[k / 4] - A(0) + 0x94)[0] &= ~0x20;
        }
        for (U k = 0; k < 30; k++)
            if (r.range(0, 5)) arena<U>(0x9094 + 0x100 * k)[0] &= ~0x20;
        self[0x250 / 4] = A(0xae40), self[0x22c / 4] = r.range(0, 3), self[0x228 / 4] = A(0x7a00);
        for (U k = 0; k < 3; k++) {
            arena<U>(0x7a00)[k] = A(0x8000 + 0x200 * k), arena<U>(0x8178 + 0x200 * k)[0] = A(0xac00 + 0x100 * k % 0x200);
            if (nothing) arena<U>(0xac94 + 0x100 * k % 0x200)[0] &= ~0x20;
        }
        const U pages[6] = {0x314, 0x32c, 0x250, 0x230, 0x244, 0x100};
        h9h_give(0x13428fc, self[pages[r.range(0, 5)] / 4]);
        break;
    }
    case 0x5ce1d0: {
        U *const piece = arena<U>(0x7800);
        a[0] = r.range(0, 63) | (r.next() & ~63u);
        piece[0x10 / 4] = r.range(0, 1) ? 3 : r.range(0, 4), piece[0xe0 / 4] = r.range(0, 3) ? 0 : A(0x7a00), piece[0xe4 / 4] = r.range(1, 5), piece[0x16c / 4] = r.range(0, 3);
        strcpy(arena<char>(0x7a00), "Named");
        h9h_give(0x12f560c, r.range(0, 2) ? r.next() | 1 : r.next() & ~0xffu);
        break;
    }
    case 0x6f3750: {
        a[0] = A(0x70), a[1] = r.range(0, 3);
        const int much = r.range(0, 3);
        for (U o : {0xd4, 0xd8, 0x104, 0x108, 0x110}) real(0x100 + o, 0, much == 0 ? 1.0f : much == 1 ? 12.0f : much == 2 ? 45.0f : 700.0f);
        for (U o : {0xf8, 0x124}) real(0x100 + o, 0, 10);
        for (U o : {0xf4, 0x118, 0x120}) self[o / 4] = r.range(0, 6);
        self[0x11c / 4] = h9i_held(0x7a00, r), h9h_give(0x13ceee8, A(0x7b00));
        break;
    }
    case 0x705200: {
        self[0x1e8 / 4] = h9i_held(0x7a00, r), self[0x60 / 4] = A(0x7b00), self[0x64 / 4] = r.range(0, 7), self[0x128 / 4] = A(0x7b40), self[0x12c / 4] = r.range(0, 7);
        for (U k = 0; k < 8; k++) *arena<float>(0x7b00 + 4 * k) = r.range(0, 3) ? (float)r.range(1, 3000) : 0;
        self[0x180 / 4] = r.range(0, 1) ? r.range(-20, 400) : 0, self[0x184 / 4] = r.range(0, 1) ? r.range(-20, 400) : 0;
        h9h_give(0x1305dd8, r.range(0, 1) ? A(0x7c00) : 0), h9h_give(0x1306cd0, r.range(0, 1) ? A(0x8000) : 0), h9h_give(0x1106c54, r.range(0, 1) ? A(0x1380) : 0);
        real(0x13c8, 0, 90000);
        h9h_give(0x12f4e4c, A(0x8100));
        arena<U>(0x7ff0)[0] = r.range(0, 5) ? r.range(0, 6) : r.range(0, 10);
        kinds({{0x12f51b4, 0x10}}, false);
        const float good = r.range(0, 2) ? 9 : 60;
        for (U k = 0; k < 10; k++) {
            const U ride = 0x9010 + 0x300 * k;
            arena<U>(0x9000 + 0x300 * k)[0] = (U)(uintptr_t)g_h9i_object;
            arena<uint8_t>(ride + 0x48)[0] = !r.range(0, 4), arena<uint8_t>(ride + 0x24c)[0] = r.range(0, 3);
            real(ride + 0x230, 0, good), real(ride + 0x234, 0, good), real(ride + 0x26c, 0, 100);
        }
        break;
    }
    case 0x7fdb30: {
        const U of[6] = {1, 3, 4, 5, 8, 9};
        self[2] = h9i_held(0x7a00, r), self[3] = h9i_held(0x7a30, r), self[4] = r.range(0, 5) ? of[r.range(0, 5)] : r.range(0, 1) ? r.range(0, 11) : r.next();
        break;
    }
    case 0xa77740:
        a[0] = A(0x7800), a[1] = r.range(0, 9) ? r.range(1, 5) : r.range(0, 7), a[2] = A(0x7880), *(float *)&a[3] = r.real(0, 30);
        for (U k = 0; k < 16; k++) real(0x7800 + 4 * k, -3, 3);
        for (U k = 0; k < 3; k++) real(0x7880 + 4 * k, r.range(0, 4) ? 0.1f : -2.0f, 6);
        break;
    case 0xb8a970: {
        h9h_give(0x12f54c0, r.range(0, 9) ? r.next() | 1 : 0);
        arena<U>(0x7800)[0] = (U)(uintptr_t)g_h9i_animal, arena<U>(0x8e0c)[0] = A(0x7800);   // (the object, and what keeps it)
        kinds({{0x130bbec, 0x80}, {0x130b5c8, 0x100}, {0x13d0188, 0x400}, {0x13d0198, 0x440}}, true);
        const auto keeps = [&](U kept, U part) { arena<U>(kept + 4)[0] = A(0x8e00), arena<U>(kept + 0x14)[0] = A(0x7800 + part), arena<uint8_t>(kept + 0x18)[0] = r.range(0, 1); };
        keeps(0x1a0, 0x80), keeps(0x7914, 0x100), keeps(0x1e0, 0x400), keeps(0x1fc, 0x440), keeps(0x234, 0x440), keeps(0x250, 0x440);
        for (U k = 0; k < 16; k++) real(0x79f0 + 4 * k, -30, 30);
        arena<U>(0x7c40)[0] = A(0x7d00), arena<U>(0x7c44)[0] = r.range(0, 3), arena<U>(0x7c80)[0] = A(0x7d20), arena<U>(0x7c84)[0] = r.range(-1, 3);
        self[0x74 / 4] = A(0x8000);
        for (U o : {0x24, 0x2c, 0x34}) arena<U>(0x8000 + o)[0] = r.range(0, 3), arena<U>(0x8000 + o)[1] = A(0x8100 + 4 * o);
        for (U o : {0x3c, 0x4c, 0x50}) arena<U>(0x8000 + o)[0] = r.range(0, 1) ? A(0x8300 + 0x20 * r.range(0, 7)) : 0;
        for (U k = 0; k < 0x60; k++) arena<U>(0x8100)[k] = A(0x8300 + 0x20 * r.range(0, 7));
        for (U k = 0; k < 8; k++) {
            arena<U>(0x8304 + 0x20 * k)[0] = A(0x8310 + 0x20 * k);
            for (U i = 0; i < 3; i++) real(0x8310 + 0x20 * k + 4 * i, -500, 500);
        }
        for (U o : {0x188, 0x18c}) if (r.range(0, 1)) self[o / 4] = ~0u;
        arena<U>(0x8608)[0] = arena<U>(0x8648)[0] = (U)(uintptr_t)g_h9k_places;
        break;
    }
    }
}
static Result h9k_run(void *fn, U at, int arguments) {
    if (at != 0x5ce1d0) {
        Result got = h9h_run(fn, at, arguments, h9k_all);
        if (at == 0x6ef5d0) got.i = 0;   // (nothing given back)
        if (at == 0x7fdb30) got.i &= 0xff;
        return got;
    }
    const U *n = arena<U>(0x3000);
    for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
    return Result{((U(__fastcall *)(void *, void *, U))fn)(arena<void>(0x100), arena<void>(0x7800), arena<U>(0x60)[0])};
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9K(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9k_set_up(r, AT, SCOPE); }, [](void *fn) { return h9k_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {
            H9K(0x6ef5d0, 0, 1), H9K(0xb4d870, 0x13cea0c, 4), H9K(0xb504e0, 0x13cea10, 2), H9K(0x8d0bf0, 0x1311644, 2), H9K(0x655500, 0x12f8080, 2), H9K(0xb05430, 0x13ce698, 4),
            H9K(0x503f60, 0x12f5048, 4), H9K(0xa49ab0, 0, 2), H9K(0x5ce1d0, 0, 3), H9K(0x6f3750, 0, 2), H9K(0x705200, 0, 0), H9K(0x7fdb30, 0, 0), H9K(0xa77740, 0, 4),
            H9K(0xb8a970, 0, 0)};
#undef H9K
#define DONE(AT, ...) Stub{AT, (void *)&h9j_done<AT __VA_OPT__(, ) __VA_ARGS__>}
#define MADE(AT, ...) Stub{AT, (void *)&h9i_made<AT __VA_OPT__(, ) __VA_ARGS__>}
#define LIST(AT) Stub{AT, (void *)&h9k_list<AT>}
        const std::vector<Stub> own = {
            MADE(0x63b780, U), MADE(0x6af7e0), {0x67be80, (void *)h9k_button}, MADE(0x6a2620, U, U), MADE(0xb4f560), MADE(0xb4f310, U, U, U), MADE(0x8e2300), MADE(0x8cd720),
            MADE(0x8d0370, U), MADE(0x8ce810, U, U), MADE(0x8cf4c0, U, U), MADE(0x631740, U), MADE(0x6ed4f0), MADE(0x5f9660, U), MADE(0x6a3750, U), MADE(0x98c4d0), MADE(0xb70cb0),
            MADE(0xb01e70), MADE(0x503d10), {0x8ce120, (void *)h9k_shapes}, {0x62e550, (void *)h9k_time_button}, {0x69a280, (void *)h9k_picture}, {0x6ab4e0, (void *)h9i_label},
            {0x6ab2a0, (void *)h9i_text}, {0x67b4b0, (void *)h9j_button_icon}, {0x63b3d0, (void *)h9k_placed}, {0x6a6ac0, (void *)h9k_told}, {0x47cee0, (void *)h9k_player},
            {0x6a5e20, (void *)&h9d_made<0x6a5e20, U, U, U>}, {0x8d63a0, (void *)&h9k_kept<0x8d63a0, 0x1311650, U, U, U>}, {0x7b6180, (void *)&h9k_kept<0x7b6180, 0x1306cd0, U>},
            {0x772590, (void *)h9k_news}, {0x7b5010, (void *)h9k_tell}, {0x6c1da0, (void *)&h9k_one<0x6c1da0, 0x7c00>}, {0x4366e0, (void *)h9j_research},
            {0x708520, (void *)h9i_scenario}, {0x444090, (void *)h9h_clock}, {0xa63450, (void *)&h9k_one<0xa63450, 0x8000>}, {0xa62f30, (void *)h9k_nudge},
            {0x642c50, (void *)h9k_leave}, {0x4797b0, (void *)&h9k_bytes<0x4797b0>}, {0x6a6760, (void *)h9k_leaves}, {0x8dc760, (void *)h9k_names_button},
            {0xb44ef0, (void *)&h9k_there<0xb44ef0, 0x7c00>}, {0xb36e30, (void *)&h9k_there<0xb36e30, 0x7d80>}, {0xbbf1d0, (void *)&h9i_called<0xbbf1d0, U>},
            {0xbbee40, (void *)&h9i_called<0xbbee40, U>}, {0xb3c110, (void *)&h9i_called<0xb3c110>}, {0xcd25c0, (void *)h9c_replaced}, {0xcd23a0, (void *)h9c_take_out},
            {0x410c90, (void *)h9c_ref_text}, {0xbd01c0, (void *)h9c_narrowed}, {0x4b7940, (void *)h9f_in_scope}, {0x49b9f0, (void *)h9d_missing}, {0x4420e0, (void *)h9h_before},
            {0xcd23d0, (void *)h9h_number}, {0x403ce0, (void *)h9k_after}, {0xa58af0, (void *)h9k_row_says}, {0x5ce020, (void *)h9k_base}, {0x5ce040, (void *)h9k_model},
            {0x5a4a90, (void *)&h9i_called<0x5a4a90>}, {0x468450, (void *)h9j_says}, {0x6f0d80, (void *)h9k_wants}, {0x444780, (void *)h9k_date}, {0xcd21a0, (void *)h9k_to_chars},
            {0xbcfe30, (void *)h9k_wide_print}, {0xddcdb5, (void *)h9k_print}, {0x49d480, (void *)h9k_local}, {0x8839b0, (void *)h9f_themes}, {0x6722d0, (void *)h9f_theme},
            {0x6f2160, (void *)h9k_animals}, {0xb6c2e0, (void *)h9k_count}, {0x6f21f0, (void *)h9k_counted}, {0xbcffe0, (void *)h9k_room}, {0x4cce80, (void *)h9k_next_object},
            {0x79c1a0, (void *)h9k_litter}, {0xbdbd90, (void *)&h9k_stream<0xbdbd90>}, {0xbd9ad0, (void *)&h9k_stream<0xbd9ad0>}, {0xbd9c10, (void *)h9k_stream_copy},
            {0xbd9f00, (void *)h9k_open}, {0xbdbe60, (void *)h9k_base_stream}, {0xbd9d20, (void *)h9k_reads}, {0xbd99e0, (void *)h9k_stream_gone}, {0xbdac20, (void *)h9k_file_there},
            {0xbd1420, (void *)h9k_is_well}, LIST(0x4a1df0), LIST(0x4a3050), LIST(0x4a2b10), LIST(0x4a25d0), LIST(0x4a2db0), LIST(0x4a32f0),
            {0xbdadc0, (void *)&h9k_one<0xbdadc0, 0>}, {0xbd9fa0, (void *)&h9k_one<0xbd9fa0, 0>}, {0x481560, (void *)&h9k_one<0x481560, 0x8680>}, {0x482160, (void *)h9k_draw_point},
            {0x481d40, (void *)h9k_draw_frame}, {0xb87f70, (void *)&h9k_there<0xb87f70, 0x8600>}, {0xb87eb0, (void *)&h9k_there<0xb87eb0, 0x8640>},
            {0xbcdfc0, (void *)h9d_alloc}, {0xbd14e0, (void *)h9h_tooltip}, {0x41cb90, (void *)h9d_picture}, {0x6b1640, (void *)h9f_put}, {0x4d7e70, (void *)&h9h_c_text<0x4d7e70>},
            {0x67bb20, (void *)&h9h_c_text<0x67bb20>}, {0x6ae070, (void *)h9f_tells}, {0x41bea0, (void *)h9f_says}, {0x6acd70, (void *)&h9h_point<0x6acd70>},
            DONE(0x482260, U, U, U, U), DONE(0xa75800), DONE(0x704e40, U), DONE(0xce4770, U), DONE(0x6bce00, U, U, U, U), DONE(0x705200), DONE(0x800860), DONE(0x8d41b0, U, U),
            DONE(0x8d6180), DONE(0xa27580), DONE(0xa55760, U), DONE(0x63d060, U), DONE(0x7fade0, U, U), DONE(0x63c840, U, U), DONE(0x67ab80, U), DONE(0xb35330), DONE(0xb4cdc0, U),
            DONE(0x63a8e0, U), DONE(0x8defc0), DONE(0x8cd470, U, U), DONE(0x8cd440, U), DONE(0x4535c0), DONE(0x6595d0, U), DONE(0x440bf0, U, U), DONE(0x67b4c0, U),
            DONE(0x5027d0, U), DONE(0x5036d0), DONE(0x501da0, U), DONE(0xb03c60, U), DONE(0x67b800, U, U), DONE(0x67a7a0, U), DONE(0x67a8c0, U), DONE(0x67a8a0, U),
            DONE(0x67b3c0, U, U), DONE(0x67b710, U, U, U, U, U, U, U), {0xddcf39, (void *)h9d_kinds_gone}, DONE(0xcd2b30, U), DONE(0x6a2b80, U, U), DONE(0x6a9e50, U, U), DONE(0x441030), DONE(0x659770, U)};
#undef LIST
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;
            for (const Stub &s : own)
                if (s.first != c.at) stubs.push_back(s);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9k_all);
            quick(t);
        }
    }
#endif
