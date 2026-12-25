// The price window and the sounds window (forever/src/rewrite/repeats_zzzb.cpp).
#if EQUIV_PART == 1
enum : U { PRICED_THING = 0x1400, PRICED_KINDS = 0x1500, PRICED_SETTINGS = 0x1600 };
static U __fastcall priced_kinds(U thing) { return dev_note(0x70016f9, thing), dev_next() % 9 ? (U)(uintptr_t)arena<void>(PRICED_KINDS) : 0; }
static U __fastcall priced_cost(U thing) { return dev_note(0x70016fa, thing), dev_next() % 5 ? dev_next() % 1200 - 200 : 0; }
static U __cdecl priced_settings() { return dev_note(0x6c1da0, 1), (U)(uintptr_t)arena<void>(PRICED_SETTINGS); }
static void *__stdcall priced_row(H9cText **name, const U *what, U thing, U wide) {
    h9c_note(0x4bdb80, *name), dev_note(0x4bdb80, *what), dev_note(thing, wide);
    if (dev_next() % 5 == 0) return nullptr;
    U *const it = (U *)dev_take(0x120);
    return h9d_window(it), it;
}
static void priced_scene(Rng &r) {
    h6_fresh(r), h9f_scopes(r);
    const auto A = [](U at) { return (U)(uintptr_t)arena<void>(at); };
    U *const a = arena<U>(0x60);
    a[2] = r.next(), a[3] = A(PRICED_THING);
    *arena<U>(PRICED_THING) = A(PRICED_THING + 0x10);
    *arena<U>(PRICED_THING + 0x14) = (U)(uintptr_t)&priced_kinds, *arena<U>(PRICED_THING + 0x10 + 0x84) = (U)(uintptr_t)&priced_cost;
    *arena<U>(PRICED_KINDS + 0x14) = A(PRICED_KINDS + 0x20), *arena<U>(PRICED_KINDS + 0x18) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) *arena<U>(PRICED_KINDS + 0x20 + k * 4) = r.range(0, 2) ? A(PRICED_KINDS + 0x40 + k * 0x20) : 0, *arena<U>(PRICED_KINDS + 0x50 + k * 0x20) = r.next() & 0xff;
    *arena<U>(PRICED_SETTINGS + 0x68) = r.next();
    rpv_global(0x12f4c00) = rpv_global(0x12f80cc) = rpv_global(0x12f80c4) = A(0x1d40);
    rpv_global(0x13cde74) = (U)r.range(0, 3), rpv_global(0x12f51b4) = (U)r.range(0, 3), rpv_global(0x1305dd8) = r.range(0, 1) ? A(PRICED_SETTINGS) : 0, rpv_global(0x10eeab0) = r.next();
    for (U at : {0x12f87c4u, 0x10eec44u, 0x10ec9e8u}) rpv_global(at) = r.next();
}
template <U AT> static U __cdecl sounds_all() { return dev_note(AT, 1), (U)(uintptr_t)arena<void>(0x1700); }
static U __fastcall sounds_many(U all) { return dev_note(0x53c790, all), dev_next() % 7; }
static U __thiscall sounds_name(U all, H9cText **out, U which) { return h6_note<0x53dd80>(all, which), *out = h9c_new(true), dev_next(); }
#else
    {
        const auto stubs = [] {
            using Stub = std::pair<uint32_t, void *>;
            return h6_plus(h9f_stubs(), Stub{0x69f710, (void *)h9d_named_list}, Stub{0x6ab2a0, (void *)&h9d_titled<0x6ab2a0, U, U, U>}, Stub{0x67be80, (void *)&h9d_made<0x67be80, U, U, U, U>},
                           Stub{0x67b4b0, (void *)&h6t<0x67b4b0, U, U>}, Stub{0x67a7a0, (void *)&h6t<0x67a7a0, U>}, Stub{0x67b800, (void *)&h6t<0x67b800, U, U>}, Stub{0x6b1640, (void *)h9d_put},
                           Stub{0x63b780, (void *)&h9d_named<0x63b780, U>}, Stub{0x4bdb80, (void *)priced_row}, Stub{0x6c1da0, (void *)priced_settings}, Stub{0x4bd9d0, (void *)&h6tb<0x4bd9d0>},
                           Stub{0x41bea0, (void *)h9f_says}, Stub{0x6a8d00, (void *)&h9d_named<0x6a8d00, U>}, Stub{0x453630, (void *)h9d_language}, Stub{0xcd2b30, (void *)&h6t<0xcd2b30, U>},
                           Stub{0x6a0d40, (void *)&h9d_named<0x6a0d40, U>}, Stub{0x5435a0, (void *)&sounds_all<0x5435a0>}, Stub{0x53c790, (void *)sounds_many}, Stub{0x53dd80, (void *)sounds_name},
                           Stub{0x6aae60, (void *)&h9d_named<0x6aae60, U>}, Stub{0x6a0bb0, (void *)&h6t<0x6a0bb0>});
        };
        Test price{0x4bde80, priced_scene, [](void *fn) {
                       const U *a = arena<U>(0x60);
                       const Result got{h6_at(((void *(__thiscall *)(void *, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3]))};
                       return *arena<U>(0x1f800) = rpv_global(0x10eeab0), got;
                   }};
        h6_with(price, stubs(), {0x12f4c00, 0x13cde74, 0x12f51b4, 0x1305dd8, 0x10eeab0});
        quick(price);
        Test sounds{0x65db70, priced_scene, [](void *fn) {
                        const U *a = arena<U>(0x60);
                        return Result{h6_at(((void *(__thiscall *)(void *, U, U))fn)(arena<void>(0x100), a[0], a[1]))};
                    }};
        h6_with(sounds, stubs(), {0x12f80cc, 0x12f80c4, 0x12f87c4, 0x10eec44, 0x10ec9e8});
        quick(sounds);
    }
#endif
