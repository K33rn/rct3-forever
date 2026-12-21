// Hand-written batch 9w (forever/src/rewrite/hand9w.cpp): more pages from the side bar, set up as hand9l.inc's are (what they are
// about at 0x7800).
#if EQUIV_PART == 1
static std::vector<uint32_t> h9w_globals() {
    std::vector<uint32_t> v = h9l_all;
    for (U g : {0x13d0604u, 0x12f7ff4u, 0x1306ad0u, 0x1342708u, 0x10ef988u, 0x1306ad4u, 0x1306a94u, 0x1306ab8u, 0x1306ae4u, 0x1341400u, 0x13413ecu, 0x10f0d70u, 0x12f8104u, 0x12f80fcu, 0x1103b6cu, 0x12f4f84u, 0x12f4f5cu, 0x12f4f54u, 0x1313c60u, 0x1313c64u, 0x10edc40u}) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9w_all = h9w_globals();
static U __thiscall h9w_look(void *self) { dev_note(0xb87720, h6_at(self)); return dev_next(); }
static U __thiscall h9w_own_costume(void *self) { dev_note(0x15c, h6_at(self)); return dev_next() & 7; }
// the fireworks tool's: what the empty name finds, told the folder; what loads shows and keeps them; whether the editor has a show
static void __thiscall h9w_told_folder(void *self, H9cText **path) { dev_note(0x34, h6_at(self)), h9c_note(0x34, *path); }
static void *g_h9w_found_calls[16] = {};
static void *__thiscall h9w_found(H9cText **name) {
    h9c_note(0xc16d10, *name);
    g_h9w_found_calls[0x34 / 4] = (void *)h9w_told_folder;
    arena<U>(0x7f40)[0] = (U)(uintptr_t)g_h9w_found_calls;
    return dev_next() % 3 ? arena<void>(0x7f40) : nullptr;
}
template <uint32_t TAG, class... A> static U *__thiscall h9w_shows(U *self, U a, U b, H9cText **path, A... more) {
    h6_note<TAG>((U)(uintptr_t)self, a, b, more...), h9c_note(TAG, *path);
    h9i_window(self);
    return self;
}
// a button, with a text of its own at +0x124
static U *__thiscall h9w_button(U *self, U a, H9cText **name, U opens, U flags) {
    h9i_made<0x6a2620, U, U>(self, a, name, opens, flags);
    self[0x124 / 4] = (U)(uintptr_t)h9c_new(true);
    return self;
}
// what opens an area, told by what button
static void __thiscall h9w_opened(void *self, U by) { dev_note(0x4e2944, h6_at(self)), dev_note(0x4e2944, h6_at((void *)(uintptr_t)by)); }
static void *g_h9w_opens_calls[4] = {nullptr, (void *)h9w_opened};
// a part made by its own maker, given what it is told; the track's editor with its turning part or none (+0x148)
template <uint32_t TAG, class... A> static U *__thiscall h9w_maker(U *self, A... a) {
    h6_note<TAG>((U)(uintptr_t)self, a...);
    h9i_window(self);
    if (TAG == 0x4e2940) self[1] = (U)(uintptr_t)g_h9w_opens_calls;
    if (TAG == 0x4f89e0) self[0x148 / 4] = dev_next() % 4 ? (U)(uintptr_t)arena<void>(0x6c00) : 0;
    return self;
}
static U __thiscall h9w_can_add(void *self) { dev_note(0x5a1980, h6_at(self)); return dev_next() & 1; }
static void *__thiscall h9w_kind_of(void *self) { dev_note(0xbb4280, h6_at(self)); return arena<void>(0x6d00); }
static void *__thiscall h9w_kind_data(void *self) { dev_note(0xbb3e70, h6_at(self)); return arena<void>(0x6d40); }
// the game's object at 0x1313C60: made, it puts itself there, woken or not already
static void __thiscall h9w_kept_made(U *self, U a, U b, U c) {
    h6_note<0x8dd190>((U)(uintptr_t)self, a, b, c);
    self[0x2c / 4] = dev_next() & 1, *(volatile U *)(uintptr_t)0x1313c60 = (U)(uintptr_t)self;
}
static U __thiscall h9w_ride_says(void *self) { dev_note(0x70, h6_at(self)); return dev_next() & 0x101; }
static void *g_h9w_ride_calls[32] = {};
// what is said (0x4797B0): only the low byte of its second is read
static void __fastcall h9w_said(U what, U how) { dev_note(0x4797b0, what), dev_note(0x4797b0, how & 0xff); }
static U __thiscall h9w_can_show(void *self, U what) { dev_note(0x8dd060, h6_at(self)), dev_note(0x8dd060, what); return dev_next() & 1; }
// what holds a tool's choices: what opens it four bytes in
static void __thiscall h9w_choices(U *self, U a, U b, U c, U d) { h6_note<0x4dd080>((U)(uintptr_t)self, a, b, c, d); self[1] = (U)(uintptr_t)g_h9w_opens_calls; }
static U __thiscall h9w_has_show(void *self) { dev_note(0x9a7d90, h6_at(self)); return dev_next() & 1; }
static void h9w_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9l_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    a[1] = r.range(0, 7) ? A(0x7800) : 0;
    // the global object: none (where that is allowed), without its own object, or with it marked or not
    const U g = r.range(at == 0x78d290 ? 0 : 1, 3);
    h9h_give(0x1342708, g ? A(0x7a00) : 0), arena<U>(0x7a00)[0] = g >= 2 ? A(0x7b00) : 0, arena<uint8_t>(0x7ba4)[0] = r.range(0, 1);
    h9h_give(0x10ef988, r.range(0, 3));
    switch (at) {
    case 0xba6cd0: a[1] = A(0x7800), a[2] = r.range(0, 1) ? 0 : r.range(0, 3); break;
    case 0x9a8460: {
        // the one made before, or none; what is listed; the objects referred to and their lists of references
        h9h_give(0x13413ec, r.range(0, 1) ? A(0x7f00) : 0), arena<U>(0x7f00)[0] = (U)(uintptr_t)g_h9v_old;
        const U n = r.range(0, 3);
        h9h_give(0x10f0d70, A(0x7900));
        for (U k = 0; k <= n; k++) arena<U>(0x7900 + 0x10 * k)[0] = k < n ? A(0x7910 + 0x10 * k) : 0, arena<U>(0x7900 + 0x10 * k)[2] = A(0x4000 + 0x100 * k);
        arena<U>(0x7a20)[0] = A(0x7a40), arena<U>(0x7a40)[0] = arena<U>(0x7a40)[1] = A(0x7a40);
        arena<U>(0x1780)[8] = A(0x17c0), arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17c0);
        break;
    }
    case 0x4e30f0:
        // the ride, its kept part and that part's kind: which version, and whether it has a robot arm
        a[1] = A(0x7800), a[2] = r.next();
        arena<U>(0x7800)[0x6f4 / 4] = A(0x6e00), arena<U>(0x6e00)[0x1a0 / 4] = r.range(0, 1) ? r.next() : 0;
        arena<uint8_t>(0x6d40)[1] = (uint8_t)r.range(0, 5);
        break;
    case 0x4e1ca0:
    case 0x663680:
        // the ride, whose part at +0x40 says whether it has parts to show (or the item placed, none at times, and where it is); the
        // object at 0x1313C60, there or not, and its flags
        if (at == 0x663680) {
            a[0] = r.range(0, 5) ? A(0x7800) : 0, a[1] = A(0x6f00), a[2] = r.next(), a[3] = r.next();
            for (int k = 0; k < 3; k++) arena<U>(0x6f00)[k] = r.next();
            arena<U>(0x1780)[8] = A(0x17c0), arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17c0);
        } else a[1] = A(0x7800), a[2] = r.next();
        g_h9w_ride_calls[0x70 / 4] = (void *)h9w_ride_says, arena<U>(0x7840)[0] = (U)(uintptr_t)g_h9w_ride_calls;
        h9h_give(0x1313c60, r.range(0, 2) ? A(0x6a00) : 0), arena<U>(0x6a2c)[0] = r.range(0, 1);
        h9h_give(0x1313c64, r.next()), h9h_give(0x10edc40, r.range(0, 1));
        break;
    case 0x662750:
        h9h_give(0x12f80fc, r.range(0, 1) ? A(0x7f00) : 0), arena<U>(0x7f00)[0] = (U)(uintptr_t)g_h9v_old;
        h9h_give(0x1103b6c, A(0x6800));
        arena<U>(0x7a20)[0] = A(0x7a40), arena<U>(0x7a40)[0] = arena<U>(0x7a40)[1] = A(0x7a40);
        break;
    case 0x78d290:
    case 0x78f1c0:
    case 0x78ed20:
    case 0x78f490:
    case 0x78f9f0:
        // a staff member, whose own table says their costume
        a[1] = A(0x7800), arena<U>(0x7800)[0] = A(0x7c00), arena<U>(0x7c00)[0x15c / 4] = (U)(uintptr_t)h9w_own_costume;
        h9h_give(0x1306ad0, A(0x1e00));   // what every staff member's pages are registered in
        h9h_give(0x10ef988, r.range(0, 4));
        break;
    }
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9W(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9w_set_up(r, AT, SCOPE); }, [](void *fn) { return h9l_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9W(0xba6cd0, 0x13d0604, 3), H9W(0x652940, 0x12f7ff4, 2), H9W(0x78d290, 0x1306ad0, 2), H9W(0x78f1c0, 0x1306ad4, 2), H9W(0x78ed20, 0x1306a94, 2), H9W(0x78f490, 0x1306ab8, 2), H9W(0x78f9f0, 0x1306ae4, 2), H9W(0x9a8460, 0x1341400, 1), H9W(0x662750, 0x12f8104, 1), H9W(0x4e30f0, 0x12f4f84, 3), H9W(0x4e1ca0, 0x12f4f5c, 3), H9W(0x663680, 0, 4)};
#undef H9W
#define DONE(AT, ...) Stub{AT, (void *)&h9j_done<AT __VA_OPT__(, ) __VA_ARGS__>}
#define MADE(AT, ...) Stub{AT, (void *)&h9i_made<AT __VA_OPT__(, ) __VA_ARGS__>}
        const std::vector<Stub> own = {
            DONE(0x63d060, U), {0x8dd060, (void *)h9w_can_show}, DONE(0x6455c0, U), DONE(0x8826f0, U),  MADE(0x4e1410, U, U, U), {0x8dd470, (void *)&h9w_maker<0x8dd470, U, U, U>}, DONE(0x8dd6f0, U, U), {0x8dd190, (void *)h9w_kept_made}, DONE(0x800860), {0x4797b0, (void *)h9w_said}, DONE(0x8dd710), DONE(0x8dd380, U),  DONE(0x4e4410, U, U, U, U), {0x4f89e0, (void *)&h9w_maker<0x4f89e0, U, U, U, U>}, {0x4e2940, (void *)&h9w_maker<0x4e2940, U, U>}, {0x5802b0, (void *)&h9w_maker<0x5802b0, U, U, U>}, MADE(0x5996a0, U, U, U), {0x5a1980, (void *)h9w_can_add}, MADE(0x4ebeb0, U), DONE(0x644e90, U), {0xbb4280, (void *)h9w_kind_of}, {0xbb3e70, (void *)h9w_kind_data},  DONE(0x441030), DONE(0x8dc9b0), MADE(0x42e060), MADE(0x6452f0, U, U, U, U), DONE(0x42e2b0, U),  DONE(0x6af6c0, U), {0x805700, (void *)h9f_handle}, {0x805750, (void *)h9v_no_object}, {0x8749e0, (void *)h9v_pools}, MADE(0x83bd00), {0x6af710, (void *)&h6t<0x6af710, U, U>}, MADE(0x62aca0, U), {0x4dd080, (void *)h9w_choices}, DONE(0x63b400, U, U, U, U), {0x41cb90, (void *)h9d_picture}, {0x458150, (void *)&h9d_some_text<0x458150>}, {0x458130, (void *)&h9d_some_text<0x458130>}, {0x403be0, (void *)h9d_with_mark}, {0x403bb0, (void *)h9d_joined}, {0xbeca40, (void *)h9d_event}, {0xbecc10, (void *)&h6t<0xbecc10, U>}, {0xbec5e0, (void *)&h6t<0xbec5e0>}, {0xc16d10, (void *)h9w_found}, {0xbd01c0, (void *)h9c_narrowed}, {0x9a5d00, (void *)&h9w_shows<0x9a5d00, U>}, {0x9a63c0, (void *)&h9w_shows<0x9a63c0, U, U>}, MADE(0x994e60, U), {0x9a7d90, (void *)h9w_has_show}, DONE(0x6a1e20), DONE(0x83f800, U, U),  DONE(0x7fade0, U, U), DONE(0x63c840, U, U), DONE(0x63ac10, U), DONE(0x63a8e0, U), DONE(0x6512a0, U, U),
            DONE(0xcd2b30, U), {0x6a2620, (void *)h9w_button}, MADE(0x813fc0), MADE(0x670380), DONE(0x756bc0, U), {0x7573e0, (void *)&h6t<0x7573e0, U, U, U>}, MADE(0x7ef3d0, U, U), DONE(0x63b270, U, U), DONE(0x65aa90, U), {0x63a860, (void *)&h9l_real<0x63a860, U>}, {0xb87720, (void *)h9w_look}, {0x63b3d0, (void *)h9k_placed},
            {0xbd14e0, (void *)h9h_tooltip}, {0x4b7940, (void *)h9f_in_scope}, {0x49b9f0, (void *)h9d_missing}, {0x6ae070, (void *)h9f_tells}};
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs = own;
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9w_all);
            quick(t);
        }
    }
#endif
