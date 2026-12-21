// Hand-written batch 9ze (forever/src/rewrite/hand9ze.cpp): more windows, set up as hand9zd.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9ze_globals() {
    std::vector<uint32_t> v = h9zd_all;
    for (U g : {0x12f4f08u, 0x12f4b54u, 0x12f5544u, 0x1302a88u, 0x1306248u, 0x130646cu, 0x13063f0u, 0x1305dd8u, 0x13ce6e8u, 0x13cde9cu, 0x13ce71cu, 0x12f4b1cu, 0x10f2ad0u, 0x10f2190u, 0x12f80d8u, 0x12f80d4u, 0x10eec48u, 0x10eec70u, 0x10eecb0u, 0x130b5a8u, 0x130bbecu, 0x130b5c8u, 0x130a8ccu, 0x10ec9e8u, 0x12fab34u, 0x13ce400u, 0x1305dd4u, 0x1302bd8u, 0x13413f4u, 0x12f83f0u, 0x12f8084u, 0x1306160u, 0x1306164u, 0x1305cc0u, 0x13ce4d4u, 0x13ce5a4u}) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9ze_all = h9ze_globals();
static Result h9ze_run(void *fn, U at, int arguments) {
    Result got = h9zd_run(fn, at, arguments);
    for (U g : h9ze_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
// a thing with a table of kinds (its own function 1, staged at 0x74C0: up to 3 kinds, each at +0 or +0x10 of it), at 0x7400
static void h9ze_thing_of_kinds(Rng &r) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    arena<U>(0x7400)[0] = A(0x7480), arena<U>(0x7410)[0] = A(0x7480), arena<void *>(0x7480)[1] = (void *)h9zd_kinds;
    arena<U>(0x74c0 + 0x14)[0] = A(0x7500), arena<U>(0x74c0 + 0x18)[0] = r.range(0, 3);
    for (U k = 0; k < 3; k++) arena<U>(0x7500)[k] = r.range(0, 3) ? A(0x7540) : 0;
    arena<U>(0x7540 + 0x10)[0] = 0x10 * r.range(0, 1);
}
// what hears of a thing's button told of a record (0x4D66B0, on the caller's stack: noted by what it holds)
static void __thiscall h9ze_told_record(void *self, const U *record) {
    dev_note(0x4d66b0, h6_at(self));
    for (U k = 0; k < 6; k++) dev_note(0x4d66b0, record[k]);
}
static void *__thiscall h9ze_kinds_always(void *self) { dev_note(0x7400, h6_at(self)); return arena<void>(0x74c0); }
// the game's list of choices filling a panel's (0xB11C20, 0x4A1950: the list 0xC after what hears): up to 7 buttons, each a window
template <uint32_t TAG> static void __thiscall h9ze_fill(void *self, U *hears) {
    dev_note(TAG, h6_at(self)), dev_note(TAG, h6_at(hears));
    U *const list = hears + 3, n = dev_next() % 8;
    U *before = list;
    for (U k = 0; k < n; k++) {
        U *const node = (U *)dev_take(0x10), *const w = (U *)dev_take(0x100);
        h9i_window(w);
        node[2] = (U)(uintptr_t)w, node[1] = (U)(uintptr_t)before, before[0] = (U)(uintptr_t)node, before = node;
    }
    before[0] = (U)(uintptr_t)&list[3];
}
static void *__cdecl h9ze_game_state() { dev_note(0x440fd0, 0); return arena<void>(0x7300); }
// what a thing names, as a reference (0x825B20, made in the caller's room): to the handle staged at 0x7340
static U *__thiscall h9ze_named(void *self, U *out) {
    dev_note(0x825b20, h6_at(self));
    out[0] = 0xf26ae0, out[1] = (U)(uintptr_t)arena<void>(0x7340), out[2] = 0, out[3] = 0, out[4] = (U)(uintptr_t)out;
    return out;
}
static void __thiscall h9ze_changed(U *self) { dev_note(0x40f720, h6_at(self)), dev_note(0x40f720, h6_at((void *)(uintptr_t)self[1])); }
// a set's pictures (its call 0x28): staged at 0x7380
static const U *__thiscall h9ze_set_pictures(void *self, U which) { dev_note(0x28, h6_at(self)), dev_note(0x28, which); return arena<U>(0x7380); }
// a choice told its byte (0x63D4B0): which of its pictures it shows (+0x24), from the test
static void __thiscall h9ze_choice_told(U *self, U byte) { dev_note(0x63d4b0, h6_at(self)), dev_note(0x63d4b0, byte); self[0x24 / 4] = dev_next() % 4; }
// a thing's name (its +0x40's call 8): made where it is asked for
static H9cText **__thiscall h9ze_thing_name(void *self, H9cText **out) { dev_note(8, h6_at(self)); *out = h9c_new(true); return out; }
// what a value gives (0xA85490): the thing staged at 0x7300 or none
static void *__thiscall h9ze_says(void *self) { dev_note(0xa85490, h6_at(self)); return dev_next() % 2 ? arena<void>(0x7300) : nullptr; }
// whether a value is shown or may be (0x6BA070, 0x6B9BA0: ecx the value): from the test, only the low byte looked at
template <uint32_t TAG> static U __fastcall h9ze_value_says(int32_t k) { dev_note(TAG, (U)k); return dev_next() & 0xffffff01; }
// a row's size (its call 0x20): put where asked
static U *__thiscall h9ze_row_size(void *self, U *out) {
    dev_note(0x20, h6_at(self));
    arena<float>(0x7700)[0] = h9g_number(), arena<float>(0x7700)[1] = h9g_number();
    (void)out;
    return arena<U>(0x7700);
}
static U *__thiscall h9ze_value_row(U *self, U a, U b, U text, U look) {
    for (U v : {h6_at(self), a, b, text, look}) dev_note(0x6ab4e0, v);
    h9i_window(self);
    ((void **)(uintptr_t)self[0])[0x20 / 4] = (void *)h9ze_row_size;
    return self;
}
// what 0x6AD560 gives (put where asked: the test's numbers)
static float *__thiscall h9ze_extent(void *self, float *out) {
    dev_note(0x6ad560, h6_at(self));
    for (int k = 0; k < 4; k++) out[k] = h9g_number();
    return out;
}
static U __thiscall h9ze_of_gives(void *self) { dev_note(0x9a7d90, h6_at(self)); return dev_next(); }
// what a ride keeps (0x6F23B0) and its name (0x6F2410, made where asked)
static U __thiscall h9ze_ride_keeps(void *self) { dev_note(0x6f23b0, h6_at(self)); return dev_next(); }
static void __thiscall h9ze_ride_name(void *self, H9cText **out) { dev_note(0x6f2410, h6_at(self)); *out = h9c_new(true); }
// the dialog maker 0x6A9260: (scope, its full name, a flag word, a, the title, c)
static U *__thiscall h9ze_dialog(U *self, U a, H9cText **name, U flag, U b, H9cText **title, U c) {
    h6_note<0x6a9260>((U)(uintptr_t)self, a, flag, b, c);
    if (name) h9c_note(0x6a9260, *name);
    h9c_note(0x6a9260, *title);
    h9i_window(self);
    return self;
}
static void h9ze_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zd_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0x4d6dd0:
        // a name given or none; the thing (a table of kinds); the game's text (or none)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7400);
        h9ze_thing_of_kinds(r);
        h9h_give(0x12f4b54, r.range(0, 3)), h9h_give(0x12f5544, r.range(0, 3)), h9h_give(0x1302a88, h9zc_wide(r, 0x7700));
        g_h9y_made_at = 0;
        break;
    case 0xb0ed00:
        // a name given or none; the button; the value (both copies' scopes given)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = r.next();
        h9h_give(0x13ce6e8, A(0x1d40)), h9h_give(0x13cde9c, A(0x1d40)), h9h_give(0x13ce71c, A(0x7300)), h9h_give(0x12f4b1c, A(0x7340));
        for (U k = 0; k < 4; k++) arena<float>(0x100 + 0x7c)[k] = h9g_number();
        g_h9y_made_at = 0;
        break;
    case 0x660190: {
        // a name given or none; the game's state (+0x70), its two texts and its list (up to 4)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        arena<U>(0x7300 + 0x70)[0] = r.next(), h9h_give(0x10eec48, r.next()), h9h_give(0x10eec70, A(0x7500)), h9h_give(0x10eecb0, A(0x7400)), arena<U>(0x7500)[2] = r.next();
        const U n = r.range(0, 4);
        for (U k = 0; k <= n; k++) arena<U>(0x7400 + 0x10 * k)[0] = k < n ? A(0x7400 + 0x10 * (k + 1)) : 0, arena<U>(0x7400 + 0x10 * k)[2] = r.next();
        g_h9h_calls[0x100 / 4] = (void *)&h9j_done<0x100, U>, g_h9h_calls[0xec / 4] = (void *)&h9j_done<0xec, U>;
        g_h9y_made_at = 0;
        break;
    }
    case 0x826380:
        // a name given or none; the thing; the handles (the empty one at 0x1780, the named one at 0x7340: what it is, of kinds)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300);
        arena<U>(0x1780 + 0x20)[0] = A(0x1800), arena<U>(0x1800)[0] = A(0x1810), arena<U>(0x1800)[1] = A(0x1810), arena<U>(0x1810)[0] = A(0x1800), arena<U>(0x1810)[1] = A(0x1800);
        arena<U>(0x7340 + 8)[0] = r.range(0, 5), arena<U>(0x7340 + 0xc)[0] = A(0x7400), arena<U>(0x7340 + 0x20)[0] = A(0x7380);
        arena<U>(0x7380)[0] = A(0x7380), arena<U>(0x7380)[1] = A(0x7380);
        h9ze_thing_of_kinds(r);
        for (U at : {0x7400u, 0x7410u}) arena<uint8_t>(at + 0xac)[0] = (uint8_t)r.range(0, 1), arena<U>(at + 0xa8)[0] = r.next(), arena<U>(at + 0x98)[0] = A(0x7600);
        arena<U>(0x7600 + 0xc)[0] = r.range(0, 3) ? A(0x7400) : 0;
        h9h_give(0x130bbec, r.range(0, 3)), h9h_give(0x130b5c8, r.range(0, 3));
        g_h9y_made_at = 0;
        break;
    case 0x7ef5e0:
        // a name given or none; the set (its table, its bytes at +0xC0) and which; its pictures
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300), a[3] = r.range(0, 0x30);
        arena<U>(0x7300)[0] = A(0x7480), arena<void *>(0x7480)[0x28 / 4] = (void *)h9ze_set_pictures;
        for (U k = 0; k < 0x40; k++) arena<uint8_t>(0x7300 + 0xc0)[k] = (uint8_t)r.next();
        for (U k = 0; k < 4; k++) arena<U>(0x7380)[k] = r.next();
        h9h_give(0x10ec9e8, r.next()), h9h_give(0x12fab34, r.next());
        g_h9y_made_at = 0;
        break;
    case 0xac4ef0:
        // a name given or none; the thing (its picture, or none; its +0x40 naming it) and the value
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300), a[3] = r.next();
        arena<U>(0x7300 + 0xc0)[0] = r.range(0, 3) ? A(0x7380) : 0, arena<U>(0x7380)[2] = r.range(0, 2) ? r.next() : 0;
        arena<U>(0x7300 + 0x40)[0] = A(0x7480), arena<void *>(0x7480)[2] = (void *)h9ze_thing_name;
        g_h9y_made_at = 0;
        break;
    case 0x6ba6e0:
        // a name given or none; the row height; the person or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        { const float h = h9g_number(); h9h_give(0x1302bd8, *(const U *)&h); }
        h9h_give(0x1305dd8, r.range(0, 2) ? A(0x7300) : 0), arena<U>(0x7300 + 0x84)[0] = r.range(0, 2) ? 0 : r.next();
        g_h9y_made_at = 0;
        break;
    case 0x9a80a0:
        // a name given or none; the button; what it is of; the screen; the window manager or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7300);
        h9h_give(0x12f83f0, A(0x7400));
        for (U k = 0; k < 4; k++) arena<float>(0x7400 + 0x7c)[k] = h9g_number();
        for (U k = 0; k < 2; k++) arena<float>(0x7700)[k] = h9g_number();
        g_h9h_calls[0x20 / 4] = (void *)h9ze_row_size;
        h9h_give(0x12f8084, r.range(0, 2) ? A(0x7500) : 0);
        g_h9y_made_at = 0;
        break;
    case 0x6ff880:
        // a name given or none; the ride; the heading's scope
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300);
        h9h_give(0x1306164, A(0x1d80)), arena<U>(0x1d80 + 4)[0] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x6a98f0:
        // a name given or none; the list (its +0x14 a list head); a and b; the frame (whether it says so)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300), a[3] = r.next(), a[4] = r.next(), a[5] = A(0x7400);
        arena<U>(0x7300 + 0x14)[0] = A(0x7380), arena<U>(0x7380)[0] = A(0x7390), arena<U>(0x7380)[1] = A(0x7390), arena<U>(0x7390)[0] = A(0x7380), arena<U>(0x7390)[1] = A(0x7380);
        arena<U>(0x7400 + 0xd8)[0] = r.range(0, 1) | (r.next() & 0xffffff00), arena<U>(0x7400 + 0xd4)[0] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0xacce20:
        // a name given or none; a, b, which (1 or not), c (both copies' scopes given)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = r.next(), a[4] = r.range(0, 2), a[5] = r.next();
        h9h_give(0x13ce4d4, A(0x1d40)), h9h_give(0x13ce5a4, A(0x1d40));
        g_h9y_made_at = 0;
        break;
    case 0x7199a0: {
        // a name given or none; the value; a reference (its handle: holders, the person, its list); which; the park (or none)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7300), a[4] = r.range(0, 1) | (r.next() & 0xffffff00);
        arena<U>(0x7300)[1] = A(0x7340), arena<U>(0x7340 + 8)[0] = r.range(0, 5), arena<U>(0x7340 + 0xc)[0] = A(0x7400), arena<U>(0x7340 + 0x20)[0] = A(0x7380);
        arena<U>(0x7380)[0] = A(0x7380), arena<U>(0x7380)[1] = A(0x7380);
        h9ze_thing_of_kinds(r);
        arena<U>(0x74c0 + 0x18)[0] = 3, arena<void *>(0x7480)[1] = (void *)h9ze_kinds_always;
        for (U k = 0; k < 3; k++) arena<U>(0x7500)[k] = A(0x7540);
        for (U at : {0x7400u + 0xcc, 0x7410u + 0xcc}) arena<U>(at)[0] = r.range(0, 3) ? A(0x7680) : 0;
        for (U at : {0x7400u + 0x98, 0x7410u + 0x98}) arena<U>(at)[0] = A(0x7600);
        arena<U>(0x7600)[0] = A(0x7610), arena<U>(0x7600)[1] = A(0x7610), arena<U>(0x7610)[0] = A(0x7600), arena<U>(0x7610)[1] = A(0x7600);
        arena<U>(0x7680)[2] = r.range(0, 3) ? r.next() : 0, arena<U>(0x7680)[3] = r.range(0, 3) ? r.next() : 0;
        h9h_give(0x130646c, r.range(0, 2)), h9h_give(0x13063f0, r.range(0, 2)), h9h_give(0x1305dd8, r.range(0, 2) ? A(0x7700) : 0);
        h9h_give(0x12fdef4, r.next()), h9h_give(0x12fc0c4, r.next());
        g_h9y_made_at = 0;
        break;
    }
    }
    (void)A, (void)a;
}
// the stand-ins of this batch: hand9zd's and its own (also for later batches)
static std::vector<std::pair<uint32_t, void *>> h9ze_stubs() {
    using Stub = std::pair<uint32_t, void *>;
    std::vector<Stub> own = h9zd_stubs();
    for (const Stub &o : std::initializer_list<Stub>{{0x4d66b0, (void *)h9ze_told_record}, Stub{0x483db0, (void *)&h9j_done<0x483db0, U>},
                                                         Stub{0x719710, (void *)&h9j_done<0x719710>}, Stub{0x7195c0, (void *)&h9j_done<0x7195c0>},
                                                         Stub{0xb11c20, (void *)&h9ze_fill<0xb11c20>}, Stub{0x4a1950, (void *)&h9ze_fill<0x4a1950>},
                                                         Stub{0xb5aca0, (void *)&h9i_made<0xb5aca0>}, Stub{0xa7afe0, (void *)&h9i_made<0xa7afe0, U>},
                                                         Stub{0x644170, (void *)&h9i_made<0x644170, U>}, Stub{0x65fba0, (void *)&h9i_made<0x65fba0, U>}, Stub{0x440fd0, (void *)h9ze_game_state},
                                                         Stub{0x65ffe0, (void *)&h9j_done<0x65ffe0, U>}, Stub{0x70c330, (void *)&h9i_made<0x70c330>}, Stub{0x6a1e20, (void *)&h9j_done<0x6a1e20>},
                                                         Stub{0x642910, (void *)&h9j_done<0x642910, U, U, U, U, U, U>}, Stub{0x642e00, (void *)&h9j_done<0x642e00, U>},
                                                         Stub{0x642a50, (void *)&h9j_done<0x642a50, U>}, Stub{0x825b20, (void *)h9ze_named}, Stub{0x40f720, (void *)h9ze_changed},
                                                         Stub{0x40f730, (void *)h9z_let_go}, Stub{0x8055c0, (void *)&h9j_done<0x8055c0, U>}, Stub{0x82fc00, (void *)&h9j_done<0x82fc00, U>},
                                                         Stub{0x805750, (void *)h9i_kept_object}, Stub{0x63da80, (void *)&h9j_done<0x63da80, U, U>},
                                                         Stub{0x63d4b0, (void *)h9ze_choice_told}, Stub{0xcd2b30, (void *)&h9j_done<0xcd2b30, U>},
                                                         Stub{0xa85490, (void *)h9ze_says}, Stub{0x6ba070, (void *)&h9ze_value_says<0x6ba070>},
                                                         Stub{0x6b9ba0, (void *)&h9ze_value_says<0x6b9ba0>}, Stub{0x6ab4e0, (void *)h9ze_value_row},
                                                         Stub{0x9a0b90, (void *)&h9i_made<0x9a0b90>}, Stub{0x9a7d90, (void *)h9ze_of_gives}, Stub{0x9a4ad0, (void *)&h9j_done<0x9a4ad0, U>},
                                                         Stub{0x99bc20, (void *)&h9j_done<0x99bc20, U>}, Stub{0x6ad560, (void *)h9ze_extent}, Stub{0x659770, (void *)&h9j_done<0x659770, U>},
                                                         Stub{0x6595d0, (void *)&h9j_done<0x6595d0, U>}, Stub{0x6f23b0, (void *)h9ze_ride_keeps},
                                                         Stub{0x6f2410, (void *)h9ze_ride_name}, Stub{0x6fef60, (void *)&h9j_done<0x6fef60, U>},
                                                         Stub{0x6ff630, (void *)&h9i_made<0x6ff630, U, U>}, Stub{0x6a9260, (void *)h9ze_dialog},
                                                         Stub{0x800250, (void *)&h9j_done<0x800250>}, Stub{0x6a5e20, (void *)&h9j_done<0x6a5e20, U, U, U>}})
        own.push_back(o);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZE(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9ze_set_up(r, AT, SCOPE); }, [](void *fn) { return h9ze_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZE(0x4d6dd0, 0x12f4f08, 3), H9ZE(0x7199a0, 0x1306248, 5), H9ZE(0xb0ed00, 0x13ce6e8, 4), H9ZE(0x660190, 0x12f80d8, 2), H9ZE(0x826380, 0x130b5a8, 3), H9ZE(0x7ef5e0, 0x130a8cc, 4), H9ZE(0xac4ef0, 0x13ce400, 4), H9ZE(0x6ba6e0, 0x1305dd4, 2), H9ZE(0x9a80a0, 0x13413f4, 4), H9ZE(0x6ff880, 0x1306160, 3), H9ZE(0x6a98f0, 0x1305cc0, 6), H9ZE(0xacce20, 0x13ce4d4, 6)};
#undef H9ZE
        std::vector<Stub> own = h9ze_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9ze_all);
            quick(t);
        }
    }
#endif
