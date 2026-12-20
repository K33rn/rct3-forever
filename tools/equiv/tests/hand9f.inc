// Hand-written batch 9f (forever/src/rewrite/hand9f.cpp): the scenario editor's dialogs, with hand9c.inc's texts and
// hand9d.inc's controls.
#if EQUIV_PART == 1
// a window resized: its own sides change too, as they do
static void __thiscall h9f_resize(U *self, const U *to) {
    h9d_rect<0x6afaf0>(self, to);
    for (int k = 0; k < 4; k++) self[0x7c / 4 + k] = to[k];
}
static U *__thiscall h9f_label(U *self, U a, U b, const U *found, U c) {   // (its text the game's own by where its reference is)
    const U at = (U)(uintptr_t)found;
    for (U v : {h6_at(self), a, b, at > 0x12f0000 && at < 0x1400000 ? at : found[2], c}) dev_note(0x6ab4e0, v);
    h9d_window(self);
    return self;
}
static void __thiscall h9f_choices(U *self) {   // up to 5
    dev_note(0x6c3be0, 0);
    const U n = dev_next() % 6;
    U **items = (U **)dev_take(0x20);
    for (U k = 0; k < n; k++) {
        U *c = (U *)dev_take(0x10);
        items[k] = c;
        c[1] = dev_next() % 4 ? (U)(uintptr_t)h9c_new(false)->chars : 0;
        c[2] = dev_next() % 4 ? (U)(uintptr_t)h9c_new(true)->chars : 0;
    }
    self[1] = dev_next() % 8 || n ? (U)(uintptr_t)items : 0, self[2] = n;
}
template <uint32_t TAG> static H9cText **__fastcall h9f_kind(H9cText **out, U k) { dev_note(TAG, k); *out = h9c_new(true); return out; }
static void *__thiscall h9f_challenge(void *self, U which) { dev_note(0x6c8160, h6_at(self)), dev_note(0x6c8160, which); return arena<void>(0x1000); }
static void *__cdecl h9f_themes() { dev_note(0x8839b0, 0); return arena<void>(0x1200); }
static H9cText **__thiscall h9f_theme(void *self, H9cText **out, U k) { dev_note(0x6722d0, h6_at(self)), dev_note(0x6722d0, k); *out = h9c_new(true); return out; }
// a window's scope and name at 0x60: in a scope of its own or its kind's (0x1d40), named or not
static void h9f_scopes(Rng &r) {
    auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
    U *a = arena<U>(0x60);
    a[0] = r.range(0, 1) ? A(0x1d00) : 0, a[1] = r.range(0, 2) ? A(0x80) : 0;
    arena<U>(0x80)[0] = A(0x1c00), arena<U>(0x1c00)[0] = r.range(1, 2), arena<U>(0x1c00)[1] = r.range(0, 6), arena<U>(0x1c00)[3] = A(0x1c20);
    for (U scope : {0x1d00, 0x1d40}) {
        arena<U>(scope)[1] = r.range(0, 1);
        arena<U>(scope)[2] = r.range(0, 2) ? A(0x1d80) : 0;
    }
    strcpy(arena<char>(0x1d80), "Scope");
}
static std::vector<std::pair<uint32_t, void *>> h9f_stubs() {
    return {{0xbcdfc0, (void *)h9d_alloc}, {0xbcdfd0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free},
            {0xbcf850, (void *)h9c_widened}, {0xbcf7d0, (void *)h9c_wide_copy}, {0xbd0490, (void *)h9c_none}, {0xbd1880, (void *)h9c_ref_end},
            {0x4040f0, (void *)h9c_ref}, {0x403be0, (void *)h9d_with_mark}, {0x403bb0, (void *)h9d_joined}, {0x41c740, (void *)h9d_scope_name},
            {0x6a39d0, (void *)h9d_full_name}, {0x6af7e0, (void *)&h9d_named<0x6af7e0>}, {0x6af6c0, (void *)&h6t<0x6af6c0, U>}, {0x6ab4e0, (void *)h9f_label},
            {0x6abd90, (void *)&h9d_made<0x6abd90, U, U>}, {0x6a3540, (void *)&h9d_made<0x6a3540, U, U, U, U>}, {0x6af710, (void *)&h6t<0x6af710, U, U>},
            {0xbeca40, (void *)h9d_event}, {0xbecc10, (void *)&h6t<0xbecc10, U>}, {0xbec5e0, (void *)&h6t<0xbec5e0>}, {0x6b1330, (void *)&h6t<0x6b1330, U, U>},
            {0xbd14e0, (void *)h9d_tooltip}, {0x6afaf0, (void *)h9f_resize}, {0x6abd60, (void *)&h6t<0x6abd60, U, U>}, {0x6a0b20, (void *)h9d_count},
            {0x6a0040, (void *)&h6t<0x6a0040, U>}, {0x6a0560, (void *)&h6t<0x6a0560>}, {0xbce970, (void *)h9c_compare}, {0x6c3be0, (void *)h9f_choices},
            {0x80a7f0, (void *)h9d_expansions}, {0x6a8350, (void *)&h6t<0x6a8350, U, U, U>}, {0x6a7910, (void *)&h6t<0x6a7910, U, U>}, {0x6a8380, (void *)&h6t<0x6a8380, U>}};
}
static void __thiscall h9f_put(U *self, U how, void *on, const U *where) {   // (its sides change too)
    h9d_put(self, how, on, where);
    for (int k = 0; k < 4; k++) self[0x7c / 4 + k] = where[k];
}
static U __thiscall h9f_can(void *self, U what) {   // (a bit of 0x70 each; the waits' own rows: always, the game uses them unset otherwise)
    dev_note(0xf8, h6_at(self)), dev_note(0xf8, what);
    return arena<U>(0x70)[0] >> what & 1;
}
static void *__thiscall h9f_kinds(void *self) { dev_note(0xf4b, h6_at(self)); return arena<U>(0x70)[1] ? arena<void>(0x1700) : nullptr; }
static H9cText **__stdcall h9f_option(H9cText **out, H9cText **name) { h9c_note(0x544740, *name); *out = h9c_new(true); return out; }
static const char *__fastcall h9f_mode(U k) { dev_note(0xbb40e0, k); return dev_next() % 6 ? (const char *)h9c_new(false)->chars : nullptr; }
static void *__thiscall h9f_piece(void *self) { dev_note(0xbb3e70, h6_at(self)); U *p = (U *)dev_take(0x40); p[0] = dev_next() & 0x3ff, p[0x30 / 4] = dev_next(); return p; }
static float *__thiscall h9f_extent(void *self, float *to, U how) {
    dev_note(0x6adcc0, h6_at(self)), dev_note(0x6adcc0, how);
    to[0] = (float)(dev_next() % 900), to[1] = 0;
    return to;
}
template <uint32_t TAG> static int32_t __thiscall h9f_few(void *self) { dev_note(TAG, h6_at(self)); return (int32_t)(dev_next() % 16) - 2; }
static void __thiscall h9f_says(void *self, H9cText **t) { dev_note(0x41bea0, h6_at(self)), h9c_note(0x41bea0, *t); }
static void __thiscall h9f_tells(void *self, H9cText **t) { dev_note(0x6ae070, h6_at(self)), h9c_note(0x6ae070, *t); }
static void __thiscall h9f_written(void *self, const char *t) { dev_note(0x67bb20, h6_at(self)), h9c_note(0x67bb20, t); }
static U __thiscall h9f_breaks(void *self) { dev_note(0x4d64b0, h6_at(self)); return dev_next() % 2; }
static U *__thiscall h9f_button(U *self, U a, H9cText **name, U b, U c) {   // (named, or not)
    if (name) h9c_note(0x67be80, *name);
    for (U v : {h6_at(self), a, b, c}) dev_note(0x67be80, v);
    h9d_window(self);
    return self;
}
static uint8_t *__cdecl h9f_factory() { dev_note(0x40e4c0, 0); return arena<uint8_t>(0x1780); }
// the shown part, given a reference that is in its object's list by its own address: taken out again, as it does
struct H9fReference { U calls, handle, next, before, owner; };
static U *__thiscall h9f_shown(U *self, U a, U b, U c, H9fReference ref, U how) {
    const U place = (U)(uintptr_t)&ref.next;
    U *const list = (U *)(uintptr_t)ref.before;
    for (U v : {h6_at(self), a, b, c, ref.calls, ref.handle, (U)(ref.owner == (U)(uintptr_t)&ref), (U)(list[0] == place), (U)(((U *)(uintptr_t)ref.next)[1] == place), how})
        dev_note(0x4d60a0, v);
    list[0] = ref.next, ((U *)(uintptr_t)ref.next)[1] = ref.before;
    h9d_window(self);
    return self;
}
static uint8_t *__thiscall h9f_handle(void *self) { dev_note(0x805700, h6_at(self)); return arena<uint8_t>(0x1780); }
static H9cText **__thiscall h9f_in_scope(H9cText **out, H9cText **name, U scope) { h9c_note(0x4b7940, *name), dev_note(0x4b7940, scope); *out = h9c_new(true); return out; }
template <uint32_t TAG> static void *__thiscall h9f_text_of(void *self) {   // (a text of its own, or the one the window has already)
    dev_note(TAG, h6_at(self));
    U *const kept = (U *)dev_take(0x10);
    kept[0] = dev_next() % 3 ? (U)(uintptr_t)h9c_new(true) : arena<U>(0x100)[(TAG == 0x4c0850 ? 0x108 : 0x10c) / 4];
    return kept;
}
static U __thiscall h9f_pool_path(void *self) { dev_note(0x13c, h6_at(self)); return dev_next() % 3 ? dev_next() << 8 : 1; }
static const std::vector<uint32_t> h9f_attraction_globals = {0x12f4efc, 0x12f51b4, 0x12f5544, 0x13cde74, 0x12f5494, 0x1103b9c, 0x13038dc, 0x10eeab0};
static const std::vector<uint32_t> h9f_ride_globals = {0x12f5234, 0x12f5544, 0x12f4b54, 0x12f54e0, 0x10eeab0};
static const std::vector<uint32_t> h9f_challenge_globals = {0x1305e38, 0x1305f4c, 0x1305e20, 0x130ac24, 0x130ac28};
static const std::vector<uint32_t> h9f_vip_globals = {0x130613c, 0x10ef5ec, 0x10ef5e4, 0x130ac24, 0x130ac28};
#else
    {
        using H9fStub = std::pair<uint32_t, void *>;
        // ChallengeSetupDialog::Build: the dialog at 0x100, the challenge's fields at 0x1000
        Test challenge{0x6ca020,
                       [](Rng &r) {
                           h6_fresh(r);
                           h9f_scopes(r);
                           arena<U>(0x1000 + 0x54)[0] = (U)(uintptr_t)arena<void>(0x1c00);
                           U *g = arena<U>(0x1f00);
                           g[0] = (U)(uintptr_t)arena<void>(0x1d40), g[1] = r.range(0, 9), g[2] = (U)(uintptr_t)arena<void>(0x1e00), g[3] = r.range(0, 1), g[4] = r.next();
                       },
                       [](void *fn) {
                           for (int k = 0; k < 5; k++) *(U *)(uintptr_t)h9f_challenge_globals[k] = arena<U>(0x1f00)[k];
                           const U *a = arena<U>(0x60);
                           return Result{h6_at(((void *(__thiscall *)(void *, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2]))};
                       }};
        h6_with(challenge,
                h6_plus(h9f_stubs(), H9fStub{0x6846f0, (void *)&h9d_named<0x6846f0, U, U>}, H9fStub{0x69f710, (void *)h9d_named_list},
                        H9fStub{0x6a8d00, (void *)&h9d_named<0x6a8d00, U>}, H9fStub{0x67be80, (void *)&h9d_named<0x67be80, U, U>},
                        H9fStub{0x6a07e0, (void *)&h9d_named<0x6a07e0, U>}, H9fStub{0x69a280, (void *)&h9d_made<0x69a280, U, U, U, U>},
                        H9fStub{0x67b4b0, (void *)&h6t<0x67b4b0, U, U>}, H9fStub{0x67a7a0, (void *)&h6t<0x67a7a0, U>}, H9fStub{0x6c8160, (void *)h9f_challenge},
                        H9fStub{0x6c4b30, (void *)&h9f_kind<0x6c4b30>}, H9fStub{0x6c4f40, (void *)&h9f_kind<0x6c4f40>}, H9fStub{0x6c9b80, (void *)&h6t<0x6c9b80>}),
                h9f_challenge_globals);
        quick(challenge);

        // VIPConditionSetupDialog::Build: the condition's fields at 0x1000, up to 6 themes at 0x1200, some without a name
        Test vip{0x6f9670,
                 [](Rng &r) {
                     h6_fresh(r);
                     h9f_scopes(r);
                     auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                     arena<U>(0x60)[2] = A(0x1000);
                     arena<U>(0x1000 + 0xe8)[0] = r.range(0, 5);
                     arena<U>(0x1000 + 0x11c)[0] = A(0x1c00);
                     arena<U>(0x1200)[4] = A(0x1240), arena<U>(0x1200)[5] = r.range(0, 6);
                     for (int k = 0; k < 6; k++) {
                         arena<U>(0x1240 + 0x4c * k)[0] = A(0x1500 + 0x10 * k);
                         if (r.range(0, 1)) arena<U>(0x1500 + 0x10 * k)[1] = 0;
                     }
                     U *g = arena<U>(0x1f00);
                     g[0] = A(0x1d40), g[1] = r.next(), g[2] = r.next(), g[3] = r.range(0, 1), g[4] = r.next();
                 },
                 [](void *fn) {
                     for (int k = 0; k < 5; k++) *(U *)(uintptr_t)h9f_vip_globals[k] = arena<U>(0x1f00)[k];
                     const U *a = arena<U>(0x60);
                     return Result{h6_at(((void *(__thiscall *)(void *, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2]))};
                 }};
        h6_with(vip,
                h6_plus(h9f_stubs(), H9fStub{0x69f710, (void *)&h9d_made<0x69f710, U, U>}, H9fStub{0x6a8d00, (void *)&h9d_made<0x6a8d00, U, U, U>},
                        H9fStub{0x6a2b80, (void *)&h6t<0x6a2b80, U, U>}, H9fStub{0x6a2bb0, (void *)&h6t<0x6a2bb0, U, U>}, H9fStub{0x6a3120, (void *)&h6t<0x6a3120, U>},
                        H9fStub{0x6a3140, (void *)&h6t<0x6a3140, U>}, H9fStub{0x6a7920, (void *)&h6t<0x6a7920, U, U>}, H9fStub{0x6a82d0, (void *)&h6t<0x6a82d0, U, U, U>},
                        H9fStub{0x6a8300, (void *)&h6t<0x6a8300, U>}, H9fStub{0x8839b0, (void *)h9f_themes}, H9fStub{0x6722d0, (void *)h9f_theme}),
                h9f_vip_globals);
        quick(vip);

        // RideOpModeDialog::Build: a ride at 0x1000, its tracked part at 0x2000 (its track at 0x2900), its other at 0x1c80, either or
        // both missing; what it can do at random
        Test ride_op{0x544e00,
                     [](Rng &r) {
                         h6_fresh(r);
                         auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                         auto F = [&r](uint32_t at, int lo, int hi) { *arena<float>(at) = (float)r.range(lo, hi) / 8; };
                         for (int i = 0; i < 0x400; i++) arena<U>(0x2000)[i] = r.next();
                         arena<U>(0x2c)[0] = 0x3000;
                         h9f_scopes(r);
                         U *a = arena<U>(0x60);
                         a[3] = A(0x1000);
                         U *ride = arena<U>(0x1000), *calls = arena<U>(0x1600), *kinds = arena<U>(0x1700);
                         ride[0] = A(0x1600), ride[0x294 / 4] = A(0x1580);
                         for (int k = 0; k < 3; k++) ride[0x284 / 4 + k] = r.range(0, 300) - 60;
                         arena<U>(0x1580)[3] = r.range(0, 8) - 3, arena<U>(0x1580)[4] = r.range(0, 12) - 4;
                         calls[1] = (U)(uintptr_t)(void *)h9f_kinds, calls[0xf8 / 4] = (U)(uintptr_t)(void *)h9f_can;
                         // its kinds: 0 the tracked part, 1 the other, 2 the one found once
                         U *parts = arena<U>(0x1720);
                         const bool known = r.range(0, 6) != 0;
                         kinds[5] = A(0x1720), kinds[6] = r.range(0, 5) ? 3 : r.range(0, 3);
                         const U offsets[3] = {0x1000, 0xc80, 0x40};
                         for (int k = 0; k < 3; k++) parts[k] = r.range(0, 4) ? A(0x1740 + 0x14 * k) : 0, arena<U>(0x1740 + 0x14 * k)[4] = offsets[k];
                         const bool tracked = known && (int)kinds[6] > 0 && parts[0];
                         uint8_t *t = arena<uint8_t>(0x2000);
                         t[0x378] = r.range(0, 1);
                         *(U *)(t + 0x364) = A(0x2800), *(U *)(t + 0x38c) = r.range(0, 18);
                         arena<U>(0x2800)[3] = r.range(0, 4) ? A(0x2820) : 0, arena<U>(0x2820)[0] = A(0x1600);
                         const bool track = r.range(0, 4) != 0;
                         *(U *)(t + 0x6f4) = track ? A(0x2900) : 0;
                         for (U at : {0x2398, 0x23a4, 0x26c0, 0x2980, 0x2984, 0x2988, 0x29f0, 0x29f4, 0x29f8}) F(at, 0, 800);
                         F(0x26c0, 4, 10);
                         if (!r.range(0, 4)) *arena<float>(0x26c0) = 0.9f;
                         U can = r.next() | 1 << 8 | 1 << 9;
                         if (!tracked) can &= ~(1u << 11);
                         if (!track) can &= ~(1u << 2 | 1u << 4);
                         arena<U>(0x70)[0] = can, arena<U>(0x70)[1] = known;
                         arena<uint8_t>(0x1780)[0x14] = r.range(0, 1);
                         for (U at = 0x17c; at < 0x18c; at += 4) F(at, 0, 4000);
                         U *g = arena<U>(0x1f00);
                         g[0] = A(0x1d40), g[1] = 0, g[2] = 1, g[3] = 2, g[4] = r.next();
                     },
                     [](void *fn) {
                         for (int k = 0; k < 5; k++) *(U *)(uintptr_t)h9f_ride_globals[k] = arena<U>(0x1f00)[k];
                         const U *a = arena<U>(0x60);
                         const U got = h6_at(((void *(__thiscall *)(void *, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3]));
                         return Result{got, (long double)*(U *)(uintptr_t)0x10eeab0};
                     }};
        h6_with(ride_op,
                h6_plus(h9f_stubs(), H9fStub{0x63b780, (void *)&h9d_named<0x63b780, U>}, H9fStub{0x4535c0, (void *)&h6t<0x4535c0>},
                        H9fStub{0x6ab2a0, (void *)&h9d_titled<0x6ab2a0, U, U, U>}, H9fStub{0x6a8d00, (void *)&h9d_made<0x6a8d00, U, U, U>},
                        H9fStub{0x69f710, (void *)&h9d_made<0x69f710, U, U>}, H9fStub{0x6b1640, (void *)h9f_put}, H9fStub{0x544740, (void *)h9f_option},
                        H9fStub{0xbb4190, (void *)&h6tv<0xbb4190, U>}, H9fStub{0xbb40e0, (void *)h9f_mode}, H9fStub{0x59ab30, (void *)&h6t<0x59ab30, U>},
                        H9fStub{0x5b7270, (void *)&h6t<0x5b7270, U>}, H9fStub{0x40e4c0, (void *)h9f_factory}, H9fStub{0x6a82d0, (void *)&h6t<0x6a82d0, U, U, U>},
                        H9fStub{0x6a8300, (void *)&h6t<0x6a8300, U>}, H9fStub{0xbb4280, (void *)&h6t<0xbb4280>}, H9fStub{0xbb3e70, (void *)h9f_piece},
                        H9fStub{0x41bea0, (void *)h9f_says}, H9fStub{0x4a8a00, (void *)&h9f_few<0x4a8a00>}, H9fStub{0x4a8990, (void *)&h9f_few<0x4a8990>},
                        H9fStub{0x4a94b0, (void *)&h9f_few<0x4a94b0>}, H9fStub{0x4a8af0, (void *)&h9f_few<0x4a8af0>}, H9fStub{0x402c40, (void *)h9d_colour},
                        H9fStub{0x6a2bb0, (void *)&h6t<0x6a2bb0, U, U>}, H9fStub{0x6a3140, (void *)&h6t<0x6a3140, U>}, H9fStub{0x544250, (void *)&h9d_made<0x544250, U, U, U>},
                        H9fStub{0x6adcc0, (void *)h9f_extent}, H9fStub{0x543b00, (void *)&h6t<0x543b00>}, H9fStub{0x543b40, (void *)&h6t<0x543b40>},
                        H9fStub{0x543b90, (void *)&h6t<0x543b90>}, H9fStub{0x543be0, (void *)&h6t<0x543be0>}, H9fStub{0x543d80, (void *)&h6t<0x543d80>},
                        H9fStub{0x544cf0, (void *)&h6t<0x544cf0, U>}),
                h9f_ride_globals);
        quick(ride_op);

        // AttractionDialog::BuildIcons: an attraction at 0x1000, its parts at 0x2000 (ways in and out), 0x2400 (track), 0x2500 (pool) and
        // 0x2600 (stall), any of them missing
        Test icons{0x4d9ef0,
                   [](Rng &r) {
                       h6_fresh(r);
                       auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                       for (int i = 0; i < 0x400; i++) arena<U>(0x2000)[i] = r.next();
                       arena<U>(0x2c)[0] = 0x3000;
                       h9f_scopes(r);
                       U *a = arena<U>(0x60);
                       a[3] = A(0x1000), a[4] = r.next();
                       U *calls = arena<U>(0x2700), *kinds = arena<U>(0x1700);
                       calls[1] = (U)(uintptr_t)(void *)h9f_kinds, calls[0x13c / 4] = (U)(uintptr_t)(void *)h9f_pool_path, calls[0xac / 4] = (U)(uintptr_t)(void *)&h6tv<0xac>;
                       for (U at : {0x1000, 0x2000, 0x2400, 0x2500, 0x2600}) arena<U>(at)[0] = A(0x2700);
                       arena<U>(0x70)[1] = r.range(0, 6) != 0;
                       kinds[5] = A(0x1720), kinds[6] = r.range(0, 5) ? 4 : r.range(0, 4);
                       const U offsets[4] = {0x1000, 0x1400, 0x1500, 0x1600};
                       for (int k = 0; k < 4; k++) arena<U>(0x1720)[k] = r.range(0, 2) ? A(0x1740 + 0x10 * k) : 0;
                       U *part = arena<U>(0x1800);
                       for (int k = 0; k < 4; k++) if (arena<U>(0x1720)[k]) arena<U>(0x1720)[k] = A(0x1800 + 0x14 * k), part[5 * k + 4] = offsets[k];
                       arena<U>(0x2000)[0x294 / 4] = A(0x2900);
                       for (U at : {0x2928, 0x292c}) arena<U>(at)[0] = r.range(0, 3) ? 4 : r.range(0, 5);
                       // what points at it: none, or one already
                       arena<U>(0x1780)[8] = A(0x17c0), arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17c0);
                       if (r.range(0, 1)) arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17d0), arena<U>(0x17d0)[0] = arena<U>(0x17d0)[1] = A(0x17c0);
                       for (U at = 0x17c; at < 0x18c; at += 4) *arena<float>(at) = (float)r.range(0, 4000) / 8;
                       U *g = arena<U>(0x1f00);
                       g[0] = A(0x1d40), g[1] = 0, g[2] = 1, g[3] = 2, g[4] = 3, g[5] = r.range(0, 1), g[6] = r.next(), g[7] = r.next();
                   },
                   [](void *fn) {
                       for (int k = 0; k < 8; k++) *(U *)(uintptr_t)h9f_attraction_globals[k] = arena<U>(0x1f00)[k];
                       const U *a = arena<U>(0x60);
                       const U got = h6_at(((void *(__thiscall *)(void *, U, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3], a[4]));
                       return Result{got, (long double)*(U *)(uintptr_t)0x10eeab0};
                   }};
        h6_with(icons,
                h6_plus(h9f_stubs(), H9fStub{0x63b780, (void *)&h9d_named<0x63b780, U>}, H9fStub{0x805700, (void *)h9f_handle}, H9fStub{0x4d60a0, (void *)h9f_shown},
                        H9fStub{0xa04da0, (void *)&h9d_named<0xa04da0, U>}, H9fStub{0x67be80, (void *)h9f_button}, H9fStub{0x6846f0, (void *)&h9d_named<0x6846f0, U, U>},
                        H9fStub{0x4d7480, (void *)&h9d_named<0x4d7480, U, U>}, H9fStub{0x5a19c0, (void *)&h6tv<0x5a19c0>}, H9fStub{0x6a2620, (void *)&h9d_named<0x6a2620, U, U>},
                        H9fStub{0x69a280, (void *)&h9d_made<0x69a280, U, U, U, U>}, H9fStub{0x53bf80, (void *)&h9d_named<0x53bf80, U>}, H9fStub{0x4b7940, (void *)h9f_in_scope},
                        H9fStub{0x4d6dd0, (void *)&h9d_named<0x4d6dd0, U>}, H9fStub{0xbb3e70, (void *)h9f_piece}, H9fStub{0x67a8c0, (void *)&h6t<0x67a8c0, U>},
                        H9fStub{0x67a8a0, (void *)&h6t<0x67a8a0, U>}, H9fStub{0x67a7a0, (void *)&h6t<0x67a7a0, U>}, H9fStub{0x67b4b0, (void *)&h6t<0x67b4b0, U, U>},
                        H9fStub{0x67b4c0, (void *)&h6t<0x67b4c0, U>}, H9fStub{0x67b800, (void *)&h6t<0x67b800, U, U>}, H9fStub{0x41cb90, (void *)h9d_picture},
                        H9fStub{0x6b1640, (void *)h9f_put}, H9fStub{0x6ae070, (void *)h9f_tells}, H9fStub{0x6452f0, (void *)&h9d_named<0x6452f0, U, U, U, U>},
                        H9fStub{0x644e90, (void *)&h6t<0x644e90, U>}, H9fStub{0x4c0850, (void *)&h9f_text_of<0x4c0850>}, H9fStub{0xa7c440, (void *)&h6t<0xa7c440>},
                        H9fStub{0xa89bf0, (void *)&h9f_text_of<0xa89bf0>}, H9fStub{0x6455c0, (void *)&h6t<0x6455c0, U>}, H9fStub{0x4d64b0, (void *)h9f_breaks},
                        H9fStub{0x67bb20, (void *)h9f_written}, H9fStub{0x4d9b10, (void *)&h6t<0x4d9b10, U>}),
                h9f_attraction_globals);
        quick(icons);
    }
#endif
