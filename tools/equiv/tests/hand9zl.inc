// Hand-written batch 9zl (forever/src/rewrite/hand9zl.cpp): more windows and more done by rote, set up as hand9zk.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zl_globals() {
    std::vector<uint32_t> v = h9zk_all;
    for (U g : {0x12f56e0u, 0x12f7e8cu, 0x1305ce0u, 0x1305c4cu, 0x12fa370u, 0x1305cb8u, 0x12f8084u, 0x12f4f90u})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zl_all = h9zl_globals();
// a key made (0xBD1940: noted, its room filled) and added to a window's keys (0xBD34E0: what the room holds noted); a list of keys begun
static void *__thiscall h9zl_key(U *room, U id, U a, U b, U c) { for (U v : {id, a, b, c}) dev_note(0xbd1940, v); room[0] = id ^ 0x5a5a, room[1] = dev_next(); return room; }
static void __thiscall h9zl_add_key(void *keys, const U *key) { dev_note(0xbd34e0, h6_at(keys)), dev_note(0xbd34e0, key[0]), dev_note(0xbd34e0, key[1]); }
static void __thiscall h9zl_keys(void *keys) { dev_note(0xbd2740, h6_at(keys)); }
// a window placed (0x6B1640: how, on what, and its four sides noted)
static void __thiscall h9zl_place(void *w, U how, U on, const U *sides) { for (U v : {h6_at(w), how, h6_at((void *)(uintptr_t)on), sides[0], sides[1], sides[2], sides[3]}) dev_note(0x6b1640, v); }
// the panel keeper made (0x659770: it keeps itself, at 0x1E000) and the rest of the panel holder's calls, noted
static void __thiscall h9zl_keeper(void *self, U a) { dev_note(0x659770, h6_at(self)), dev_note(0x659770, a); *(U *)0x12f8084 = (U)(uintptr_t)arena<void>(0x1e000); }
template <U AT, class... A> static void __thiscall h9zl_noted(void *self, A... a) {
    dev_note(AT, h6_at(self));
    const U given[] = {0, (U)a...};
    for (size_t k = 1; k < sizeof given / sizeof *given; k++) dev_note(AT, given[k]);
}
static void __thiscall h9zl_on(void *self, void *w) { dev_note(0x63a8e0, h6_at(self)), dev_note(0x63a8e0, h6_at(w)); }
// a window's sides staged (at +0x7C: left, top, right, bottom), often whole and at times with fractions that do not round evenly
static void h9zl_sides(Rng &r, U window) {
    float *const s = arena<float>(window + 0x7c);
    for (int k = 0; k < 4; k++) {
        const U how = r.range(0, 4);
        s[k] = how == 0 ? (float)r.range(0, 800) : how == 1 ? (float)r.range(0, 80000) / (float)(3 + r.range(0, 9)) : how == 2 ? (float)r.range(1, 1000) / 997.0f
                                                                                                                         : (float)r.range(0, 40000) + (float)r.range(1, 1000) / 7919.0f;
    }
    if (r.range(0, 4) && s[2] < s[0]) std::swap(s[0], s[2]);
    if (r.range(0, 4) && s[3] < s[1]) std::swap(s[1], s[3]);
}
// a layout's parts: each at its own window, its sides staged
static void h9zl_parts(Rng &r, U first, U last) {
    h9zl_sides(r, 0x100);
    for (U at = first, k = 0; at <= last; at += 4, k++) arena<U>(0x100 + at)[0] = (U)(uintptr_t)arena<void>(0x1c000 + 0x100 * k), h9zl_sides(r, 0x1c000 + 0x100 * k);
}
// four floats made one colour (0x402C40): noted, and the colour made up from them
static void __thiscall h9zl_colour(U *to, U a, U b, U c, U d) { for (U v : {a, b, c, d}) dev_note(0x402c40, v); *to = a ^ (b << 1) ^ (c << 2) ^ (d << 3); }
// a list's size (a window's call +0xF4): noted, and made up, often whole
static const float *__thiscall h9zl_list_size(void *w, float *to) {
    dev_note(0xf4, h6_at(w));
    for (int k = 0; k < 2; k++) to[k] = dev_next() % 2 ? (float)(dev_next() % 400) : (float)(dev_next() % 40000) / 7.0f;
    return to;
}
static void *g_h9zl_list_calls[0x100 / 4];
static U g_h9zl_owner_calls[1];   // (a strip before: its call 0 deletes it, noted)
static Result h9zl_run(void *fn, U at, int arguments) {
    Result got = h9zk_run(fn, at, arguments);
    for (U g : h9zl_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
static void h9zl_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zk_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0x5f7c50:
        // a name given or none; the two bytes and whether it is keyed anything; its byte +0x114 set or not
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = r.next(), a[4] = r.range(0, 2) ? r.next() & ~0xffu : r.next() | 1;
        arena<uint8_t>(0x100 + 0x114)[0] = (uint8_t)(r.range(0, 2) ? 0 : r.next() | 1);
        break;
    case 0x6abd90:
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        arena<U>(0x100 + 0xf0)[0] = A(0x1e000);   // (its face, as the button stand-in leaves it)
        break;
    case 0x6a2620:
        // a name given or none; what it is given, and flags of any bits
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = r.next();
        break;
    case 0x6a9260:
        // a name given or none; saving or not; the folder and kind (texts); how
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = A(0x7300), arena<U>(0x7300)[0] = (U)(uintptr_t)h9c_new(true);
        a[4] = A(0x7340), arena<U>(0x7340)[0] = (U)(uintptr_t)h9c_new(true), a[5] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x4e4410:
        // the panel keeper there or not; what the panel is given anything
        h9h_give(0x12f8084, r.range(0, 2) ? A(0x1e000) : 0), arena<U>(0x1e000 + 0x2c)[0] = r.next();
        for (U k = 0; k < 4; k++) a[k] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x9b4420:
        h9zl_parts(r, 0x150, 0x178);
        break;
    case 0x9b56a0:
    case 0x9b6320:
        h9zl_parts(r, 0xd8, 0x100);
        break;
    case 0x66a860:
        h9zl_parts(r, 0xd8, 0x148);
        break;
    case 0x6c6900:
        h9zl_parts(r, 0x104, 0x140);
        break;
    case 0x7007a0:
        h9zl_parts(r, 0xd4, 0xe8);
        break;
    case 0x78a750:
        h9zl_parts(r, 0xd8, 0x100);
        break;
    case 0xa55b30:
        h9zl_parts(r, 0xec, 0x114);
        break;
    case 0xaa2400:
        h9zl_parts(r, 0xec, 0x108);
        break;
    case 0xa81ed0:
        h9zl_parts(r, 0xd8, 0x108);
        break;
    case 0x6da760:
        h9zl_parts(r, 0xd4, 0x150);
        g_h9zl_list_calls[0xf4 / 4] = (void *)h9zl_list_size, arena<U>(arena<U>(0x100 + 0x118)[0] - (U)(uintptr_t)arena<void>(0))[0] = (U)(uintptr_t)g_h9zl_list_calls;
        break;
    case 0x8863a0:
        h9zl_parts(r, 0x118, 0x128);
        break;
    case 0x6f14e0:
        h9zl_parts(r, 0xdc, 0xec);
        break;
    case 0x9b6660:
        h9zl_parts(r, 0xd4, 0xf4);
        if (r.range(0, 3) == 0) arena<U>(0x100 + 0xd4)[0] = 0;
        break;
    case 0x63b780: {
        // a name given or none; the owner, with a strip before or none, inset or not, its parts anything
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = A(0x1e000);
        for (U k = 0; k < 0x48; k++) arena<U>(0x1e000)[k] = r.next();
        g_h9zl_owner_calls[0] = (U)(uintptr_t)h9d_destroy, arena<U>(0x1f800)[0] = (U)(uintptr_t)g_h9zl_owner_calls;
        arena<U>(0x1e000 + 0xdc)[0] = r.range(0, 2) ? A(0x1f800) : 0;
        arena<uint8_t>(0x1e000 + 0xd4)[0] = (uint8_t)(r.range(0, 2) ? 0 : r.next() | 1);
        break;
    }
    }
    (void)A, (void)a;
}
static std::vector<std::pair<uint32_t, void *>> h9zl_stubs() {
    using Stub = std::pair<uint32_t, void *>;
    std::vector<Stub> own = h9zk_stubs();
    for (const Stub &o : std::initializer_list<Stub>{Stub{0xbd1940, (void *)h9zl_key}, Stub{0xbd34e0, (void *)h9zl_add_key}, Stub{0xbd2740, (void *)h9zl_keys},
                                                         Stub{0x6b1640, (void *)h9zl_place}, Stub{0x67a580, (void *)&h9j_done<0x67a580, U>},
                                                         Stub{0x6a22a0, (void *)&h9j_done<0x6a22a0, U>}, Stub{0x659770, (void *)h9zl_keeper},
                                                         Stub{0x63d060, (void *)&h9zl_noted<0x63d060, U>}, Stub{0x813fc0, (void *)&h9d_named<0x813fc0>},
                                                         Stub{0x63a8e0, (void *)h9zl_on}, Stub{0x83f800, (void *)&h9zl_noted<0x83f800, U, U>},
                                                         Stub{0x83dbc0, (void *)&h9zl_noted<0x83dbc0, U, U, U>}, Stub{0x839170, (void *)&h9zl_noted<0x839170, U, U>},
                                                         Stub{0x839190, (void *)&h9zl_noted<0x839190, U>}, Stub{0x6afaf0, (void *)h9f_resize}, Stub{0x63aab0, (void *)&h9zl_noted<0x63aab0>},
                                                         Stub{0x402c40, (void *)h9zl_colour}, Stub{0x6ad0b0, (void *)&h9zl_noted<0x6ad0b0, U>}, Stub{0x6d4620, (void *)&h9zl_noted<0x6d4620>}, Stub{0x6d4690, (void *)&h9zl_noted<0x6d4690>}})
        own.push_back(o);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZL(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zl_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zl_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZL(0x5f7c50, 0x12f56e0, 5), H9ZL(0x63b780, 0x12f7e8c, 3), H9ZL(0x6abd90, 0x1305ce0, 2), H9ZL(0x6a2620, 0x1305c4c, 4), H9ZL(0x6a9260, 0x1305cb8, 6), H9ZL(0x4e4410, 0x12f4f90, 4), H9ZL(0x9b4420, 0, 0), H9ZL(0x9b56a0, 0, 0), H9ZL(0x9b6320, 0, 0), H9ZL(0x66a860, 0, 0), H9ZL(0x6c6900, 0, 0), H9ZL(0x7007a0, 0, 0), H9ZL(0x78a750, 0, 0), H9ZL(0xa55b30, 0, 0), H9ZL(0xaa2400, 0, 0), H9ZL(0x9b6660, 0, 0), H9ZL(0x8863a0, 0, 0), H9ZL(0x6f14e0, 0, 0), H9ZL(0xa81ed0, 0, 0), H9ZL(0x6da760, 0, 0)};
#undef H9ZL
        const std::vector<Stub> own = h9zl_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (s.first != c.at && std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zl_all);
            quick(t);
        }
    }
#endif
