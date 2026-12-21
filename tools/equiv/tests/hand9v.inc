// Hand-written batch 9v (forever/src/rewrite/hand9v.cpp): more pages about an attraction, set up as hand9l.inc's are (the attraction at
// 0x7800, its kind's data at 0x7C00), and debugging windows' parts.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9v_globals() {
    std::vector<uint32_t> v = h9l_all;
    for (U g : {0x12f7e68u, 0x12f7e6cu, 0x12f4b54u, 0x13ce600u, 0x13d060cu, 0x13d0608u, 0x10f2aecu, 0x10f2ad0u, 0x13cded0u, 0x13cdeccu, 0x10f21acu, 0x10f2190u, 0x130621cu, 0x12fe5f4u, 0x10edcb0u, 0x13063d8u, 0x1306450u, 0x1306344u, 0x12f7e70u, 0x12f7e54u, 0x130b5c8u}) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9v_all = h9v_globals();
// the ride's car: its kind (0xBB5130 of what the ride keeps at +0x3A8), that kind's data (0xBB3E70), and what has the car's part (0x4AB6F0)
static void *__thiscall h9v_car_kind(void *self) { dev_note(0xbb5130, h6_at(self)); return arena<void>(0x8480); }
static void *__thiscall h9v_car_data(void *self) { dev_note(0xbb3e70, h6_at(self)); return arena<void>(0x84c0); }
static void *__thiscall h9v_car_holder(void *self) { dev_note(0x4ab6f0, h6_at(self)); return arena<void>(0x8500); }
static void *__thiscall h9v_sells(U *self, U what) { dev_note(0x633b30, h6_at(self)), dev_note(0x633b30, what); return self; }
static uint32_t *__thiscall h9v_picture_named(uint32_t *ref, H9cText **name, uint32_t table, uint32_t flag) {
    dev_note(0x41cab0, (*name)->length), dev_note(0x41cab0, table), dev_note(0x41cab0, flag);
    h9c_note(0x41cab0, (const char *)(*name)->chars);
    h9c_refer(ref, false);
    return ref;
}
static void *__thiscall h9v_car_kinds(void *self) { dev_note(4, h6_at(self)); return arena<void>(0x8c00); }
static void *g_h9v_car[4] = {nullptr, (void *)h9v_car_kinds};
static void __thiscall h9v_gone(void *self, U how) { dev_note(0x13d0608, h6_at(self)), dev_note(0x13d0608, how); }
static void *g_h9v_old[4] = {(void *)h9v_gone};
static void *__cdecl h9v_no_object() { dev_note(0x805750, 0); return arena<void>(0x7a00); }
static void *__fastcall h9v_pools(U a, U b) { dev_note(0x8749e0, a), dev_note(0x8749e0, b); return arena<void>(0x7b00); }
template <uint32_t TAG> static void *__thiscall h9v_keeper(void *self) { dev_note(TAG, h6_at(self)); return self; }
template <uint32_t TAG> static void __thiscall h9v_told(void *self, const U *shown) { for (U v : {h6_at(self), shown[0], h6_at((void *)(uintptr_t)shown[1]), h6_at((void *)(uintptr_t)shown[2])}) dev_note(TAG, v); }
static void *__thiscall h9v_shop(void *self) { dev_note(0x633720, h6_at(self)); return arena<void>(0x8100); }
static void h9v_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9l_set_up(r, at, scope);
    U *const self = arena<U>(0x100), *const a = arena<U>(0x60);
    switch (at) {
    case 0x6377d0:
    case 0x6367b0:
    case 0x635e90:
    case 0x637250: {
        a[1] = A(0x7800), self[0x34 / 4] = A(0x7800);   // (what the pages are about, kept by the attraction's pages, stood in for)
        arena<U>(0x78a8)[0] = A(0x7c00), arena<uint8_t>(0x7c01)[0] = r.range(0, 5);
        if (r.range(0, 1)) arena<U>(0x7c40)[0] &= r.next();
        // the attraction's kinds (at 0x8700): a ride's part at 0x8200, and the car's object (at 0x8800) its part at 0x8880
        // (the car always has its part: the game would read past it otherwise, in the original too)
        arena<U>(0x7800)[0] = (U)(uintptr_t)g_h9i_object, arena<U>(0x8800)[0] = (U)(uintptr_t)g_h9v_car;
        arena<U>(0x8c00)[5] = A(0x8c20), arena<U>(0x8c00)[6] = 2, arena<U>(0x8c20)[1] = A(0x8c40), arena<U>(0x8c40)[4] = 0x80;
        arena<U>(0x8700)[5] = A(0x8720), arena<U>(0x8700)[6] = r.range(0, 5) ? 2 : r.range(0, 2);
        h9h_give(0x12f4b54, 0), arena<U>(0x8720)[0] = r.range(0, 7) ? A(0x8740) : 0, arena<U>(0x8740)[4] = 0xa00, h9h_give(0x13ce600, 1);
        arena<U>(0x85a8)[0] = A(0x8400), arena<U>(0x8424)[0] = r.range(0, 3) ? r.next() | 1 : 0;
        arena<uint8_t>(0x84c1)[0] = r.range(0, 3);
        arena<U>(0x8554)[0] = A(0x8580), arena<U>(0x8584)[0] = A(0x85c0), arena<U>(0x85cc)[0] = A(0x8800);
        arena<uint8_t>(0x8598)[0] = r.range(0, 1), arena<U>(0x8594)[0] = A(0x8880);
        arena<U>(0x8948)[0] = h9i_held(0x8a00, r);
        // a shop's kept part of its stock: looked for already or not, there or not
        h9h_give(0x130b5c8, 1), arena<U>(0x8198)[0] = A(0x81c0), arena<U>(0x81cc)[0] = r.range(0, 4) ? A(0x8800) : 0;
        arena<uint8_t>(0x81ac)[0] = r.range(0, 1), arena<U>(0x81a8)[0] = r.range(0, 3) ? A(0x8880) : 0;
        arena<U>(0x891c)[0] = A(0x8a40), arena<U>(0x8904)[0] = A(0x8a60);
        arena<U>(0x8a44)[0] = r.range(0, 1) ? r.next() : r.next() & ~0x2000000, arena<U>(0x8a74)[0] = r.range(0, 1) ? r.next() : r.next() & ~0x100;
        break;
    }
    case 0xba78d0: {
        a[1] = r.range(0, 3) ? r.range(0, 5) : r.next();
        h9h_give(0x10f2ad0, r.range(0, 4)), h9h_give(0x13d0608, r.range(0, 1) ? A(0x7800) : 0), arena<U>(0x7800)[0] = (U)(uintptr_t)g_h9v_old;
        // what is listed: none to three before the end
        const U n = r.range(0, 3);
        h9h_give(0x10f2aec, A(0x7900));
        for (U k = 0; k <= n; k++) arena<U>(0x7900 + 0x10 * k)[0] = k < n ? A(0x7910 + 0x10 * k) : 0, arena<U>(0x7900 + 0x10 * k)[2] = A(0x4000 + 0x100 * k);
        break;
    }
    case 0xa857e0: {
        a[1] = r.range(0, 3) ? r.range(0, 6) : r.next();
        h9h_give(0x10f2190, r.range(0, 5)), h9h_give(0x13cdecc, r.range(0, 1) ? A(0x7800) : 0), arena<U>(0x7800)[0] = (U)(uintptr_t)g_h9v_old;
        const U n = r.range(0, 3);
        h9h_give(0x10f21ac, A(0x7900));
        for (U k = 0; k <= n; k++) arena<U>(0x7900 + 0x10 * k)[0] = k < n ? A(0x7910 + 0x10 * k) : 0, arena<U>(0x7900 + 0x10 * k)[2] = A(0x4000 + 0x100 * k);
        // the object referred to: its list of references, empty or not
        arena<U>(0x7a20)[0] = A(0x7a40), arena<U>(0x7a40)[0] = arena<U>(0x7a40)[1] = A(0x7a40);
        if (r.range(0, 1)) arena<U>(0x7a40)[0] = arena<U>(0x7a40)[1] = A(0x7a60), arena<U>(0x7a60)[0] = arena<U>(0x7a60)[1] = A(0x7a40);
        break;
    }
    case 0x712190:
        a[1] = r.next();
        g_h9h_calls[0xf8 / 4] = (void *)&h9j_done<0xf8>;
        h9h_give(0x12fe5f4, r.range(0, 3) ? (U)(uintptr_t)h9i_chars(0x7800, r) : 0), h9h_give(0x10edcb0, r.range(0, 1));
        h9h_give(0x13063d8, r.range(0, 1) ? A(0x7900) : 0), h9h_give(0x1306450, r.range(0, 1) ? A(0x7940) : 0), h9h_give(0x1306344, A(0x7980));
        break;
    }
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9V(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9v_set_up(r, AT, SCOPE); }, [](void *fn) { return h9l_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9V(0x6377d0, 0x12f7e68, 2), H9V(0x6367b0, 0x12f7e6c, 2), H9V(0xba78d0, 0x13d060c, 2), H9V(0xa857e0, 0x13cded0, 2), H9V(0x712190, 0x130621c, 2), H9V(0x635e90, 0x12f7e70, 2), H9V(0x637250, 0x12f7e54, 2)};
#undef H9V
#define DONE(AT, ...) Stub{AT, (void *)&h9j_done<AT __VA_OPT__(, ) __VA_ARGS__>}
#define MADE(AT, ...) Stub{AT, (void *)&h9i_made<AT __VA_OPT__(, ) __VA_ARGS__>}
        const std::vector<Stub> own = {
            DONE(0x634fa0, U, U), MADE(0x4224f0, U), MADE(0x6338d0, U), MADE(0x634430, U), DONE(0x632b40, U), DONE(0x632930, U), {0x633720, (void *)h9v_shop}, DONE(0x63ac10, U), DONE(0x711830, U), MADE(0x7187a0), MADE(0x71a5b0, U), DONE(0x712040), DONE(0x71a270), DONE(0x725d00, U),
            {0x7321c0, (void *)&h9v_keeper<0x7321c0>}, {0x73ab80, (void *)&h9v_keeper<0x73ab80>}, {0x730b80, (void *)&h9v_told<0x730b80>}, {0x738620, (void *)&h9v_told<0x738620>}, MADE(0xaa5500), MADE(0xa9ac20), MADE(0x67be80, U, U), MADE(0x6452f0, U, U, U, U), DONE(0xa9cbb0, U, U, U), DONE(0xa84ac0, U),
            {0x805750, (void *)h9v_no_object}, {0x8749e0, (void *)h9v_pools}, {0x41cb90, (void *)h9d_picture}, DONE(0x63d060, U), DONE(0x441030), DONE(0x63a8e0, U), DONE(0x6a1e20), MADE(0x813fc0), {0xbd14e0, (void *)h9h_tooltip}, DONE(0x63c840, U, U), DONE(0x632ef0, U), DONE(0x632d00, U), DONE(0x63b400, U, U, U, U), MADE(0x6a2620, U, U), MADE(0x633c90, U, U),
            MADE(0x634140, U), {0x633b30, (void *)h9v_sells}, {0x4ab6f0, (void *)h9v_car_holder}, {0xbb5130, (void *)h9v_car_kind}, {0xbb3e70, (void *)h9v_car_data},
            {0x41cab0, (void *)h9v_picture_named}, {0x631d30, (void *)h9l_has_page_kept}, {0x63b3d0, (void *)h9k_placed}, {0x410c90, (void *)h9c_ref_text},
            {0xbd01c0, (void *)h9c_narrowed}, {0x4b7940, (void *)h9f_in_scope}, {0x49b9f0, (void *)h9d_missing}, {0x6ae070, (void *)h9f_tells}};
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs = own;
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9v_all);
            quick(t);
        }
    }
#endif
