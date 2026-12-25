// Two windows with a list and two pages (forever/src/rewrite/repeats_zzz.cpp).
#if EQUIV_PART == 1
static void paged_scene(Rng &r) {   // the scope and the name at 0x60, then what it shows and which kinds
    h6_fresh(r), h9f_scopes(r);
    const auto A = [](U at) { return (U)(uintptr_t)arena<void>(at); };
    U *const a = arena<U>(0x60);
    a[2] = r.range(0, 1) ? r.next() : 0, a[3] = r.range(0, 1) ? r.next() : r.next() & ~0xffu;
    rpv_global(0x12f4b8c) = rpv_global(0x1306564) = A(0x1d40), rpv_global(0x12f4b88) = rpv_global(0x1306560) = A(0x1e00);
    rpv_global(0x1304068) = r.next(), rpv_global(0x13038dc) = r.next();
    *arena<U>(0x1f00 + 0xf8) = (U)r.range(0, 2);
}
static void *__thiscall paged_shown(U *self, void *on, U a, H9cText **name) {
    h9d_named<0x788b50, U>(self, a, name, (U)(uintptr_t)on);
    self[0x19c / 4] = (U)(uintptr_t)arena<void>(0x1f00);
    return self;
}
static void __thiscall paged_label(void *self, H9cText **text) { dev_note(0x67b4f0, h6_at(self)), h9c_note(0x67b4f0, *text); }
#else
    {
        const auto stubs = [] {
            using Stub = std::pair<uint32_t, void *>;
            return h6_plus(h9f_stubs(), Stub{0x69f710, (void *)h9d_named_list}, Stub{0x67ee40, (void *)&h9d_made<0x67ee40, U, U>}, Stub{0x4ca0b0, (void *)&h9d_named<0x4ca0b0>},
                           Stub{0x4b7940, (void *)h9f_in_scope}, Stub{0x599c80, (void *)&h9d_named<0x599c80, U, U>}, Stub{0x69a280, (void *)&h9d_made<0x69a280, U, U, U, U>},
                           Stub{0x67b4b0, (void *)&h6t<0x67b4b0, U, U>}, Stub{0x67a8c0, (void *)&h6t<0x67a8c0, U>}, Stub{0x67a8a0, (void *)&h6t<0x67a8a0, U>},
                           Stub{0x67a7a0, (void *)&h6t<0x67a7a0, U>}, Stub{0x67b800, (void *)&h6t<0x67b800, U, U>}, Stub{0x67b4f0, (void *)paged_label}, Stub{0x67ede0, (void *)&h6t<0x67ede0, U>},
                           Stub{0x4cb940, (void *)&h9f_kind<0x4cb940>}, Stub{0x7894e0, (void *)&h9f_kind<0x7894e0>}, Stub{0x4b79d0, (void *)&h6t<0x4b79d0, U>},
                           Stub{0x788b50, (void *)paged_shown}, Stub{0x7705f0, (void *)&h6t<0x7705f0>}, Stub{0x787ff0, (void *)&h6t<0x787ff0>});
        };
        Test kinds{0x4b7ad0, paged_scene, [](void *fn) {
                       const U *a = arena<U>(0x60);
                       return Result{h6_at(((void *(__thiscall *)(void *, U, U, U, U))fn)(arena<void>(0x100), a[2], a[3], a[0], a[1]))};
                   }};
        h6_with(kinds, stubs(), {0x12f4b8c, 0x12f4b88, 0x1304068, 0x13038dc});
        quick(kinds);
        Test two{0x770820, paged_scene, [](void *fn) {
                     const U *a = arena<U>(0x60);
                     return Result{h6_at(((void *(__thiscall *)(void *, U, U, U))fn)(arena<void>(0x100), a[2], a[0], a[1]))};
                 }};
        h6_with(two, stubs(), {0x1306564, 0x1306560});
        quick(two);
    }
#endif
