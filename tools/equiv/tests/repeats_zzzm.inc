// The windows of a passport's gift, of what can be built and of what program this is (forever/src/rewrite/repeats_zzzm.cpp).
#if EQUIV_PART == 1
enum : U { GIFT_EVERY = 0x10800, GIFT_KINDS = 0x10c00, GIFT_PASSPORT = 0x10e00 };
static H9cText **__thiscall gift_name(U ride, H9cText **out) { return dev_note(0x700102c, ride), *out = h9c_new(true), out; }
static U __thiscall gift_after(U, U one, U other) { return dev_note(0x46d0b0, one), dev_note(0x46d0b0, other), dev_next() % 6 ? (dev_next() & ~0xffu) | (one * 0x9e3779b1u > other * 0x9e3779b1u) : (dev_next() & ~0xffu) | (dev_next() & 1); }
static void __thiscall gift_grows(U *heap, U many) {
    dev_note(0x46c500, many);
    U *const to = (U *)dev_take(many * 4);
    for (U k = 0; k < heap[1] && k < many; k++) to[k] = ((U *)(uintptr_t)heap[0])[k];
    heap[0] = (U)(uintptr_t)to, heap[1] = many;
}
static U __fastcall gift_chosen(U passport) { return dev_note(0xa28e20, passport), *arena<U>(GIFT_PASSPORT + 0x80); }
static U __thiscall gift_ride(U every, U which) { return h6_note<0xa2af00>(every, which), *arena<U>(GIFT_EVERY + 0x40 + which * 4); }
static H9cText **__fastcall gift_money(H9cText **out, U much, U how) { return dev_note(0x6be770, much), dev_note(0x6be770, how), *out = h9c_new(true), out; }
static U __fastcall gift_wanted(U ride) { return dev_note(0x981700, ride), (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static void gift_scene(Rng &r) {
    h6_fresh(r), h9f_scopes(r), nt_handles();
    const U many = (U)r.range(0, 7);
    rpv_global(0x12f0038) = ic_p(0x1d40), rpv_global(0x12f0028) = ic_p(GIFT_PASSPORT), rpv_global(0x1342788) = ic_p(GIFT_EVERY), rpv_global(0x1342768) = 0, rpv_global(0x1305dd8) = (U)r.range(0, 1);
    *arena<U>(GIFT_EVERY + 0x1c) = many;
    for (U k = 0; k < 7; k++) {
        const U ride = AU_A + k * 0x100, kind = GIFT_KINDS + k * 0x44;
        rpq_table(ride + 0x40, WORDY_TABLES, {{8, (void *)gift_name}});
        *arena<U>(ride + 0xbc) = r.range(0, 8) ? ic_p(kind) : 0, *arena<U>(GIFT_EVERY + 0x40 + k * 4) = r.range(0, 8) ? ic_p(ride) : 0;
        *arena<U>(kind + 0x28) = r.range(0, 6) ? r.next() | 0x200 : r.next(), *arena<U>(kind + 0x2c) = r.range(0, 6) ? r.next() | 0x3f : r.next(), *arena<U>(kind + 0x30) = r.range(0, 6) ? r.next() | (r.range(0, 1) ? 2 : 8) : r.next(), *arena<U>(kind + 0x40) = r.next();
    }
    const U chosen = AU_A + (U)r.range(0, 6) * 0x100;
    *arena<U>(chosen + 0xbc) = ic_p(GIFT_KINDS), *arena<U>(GIFT_PASSPORT + 0x80) = ic_p(chosen);
    *arena<U>(GIFT_PASSPORT + 0x48) = ic_p(0x1c000), *arena<U>(0x1c00c) = 0, *arena<U>(GIFT_PASSPORT + 0x58) = r.next(), *arena<U>(GIFT_PASSPORT + 0x5c) = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu;
    for (U k = 0; k < 4; k++) arena<float>(0x100)[0x7c / 4 + k] = r.real(-90, 900);
}
static void __fastcall sorts_packs(U packs) { dev_note(0x80a7f0, packs); }
static void sorts_scene(Rng &r) {
    h6_fresh(r), h9f_scopes(r);
    rpv_global(0x12f4cac) = ic_p(0x1d40), rpv_global(0x10ec9e8) = r.next(), rpv_global(0x10ee2b8) = r.next(), rpv_global(0x12f83f0) = ic_p(AU_A), rpv_global(0x12f4cb8) = r.range(0, 1) ? ic_p(0x12100) : 0;
    rpv_global(0x130ac24) = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu, rpv_global(0x130ac28) = r.next();
    spelt_words(0x12100, "Coaster");
    for (U k = 0; k < 4; k++) arena<float>(AU_A)[0x7c / 4 + k] = r.real(-90, 1900);
}
static U __thiscall sorts_button(U self, U which, H9cText *called) { return h6_note<0x4c8f40>(self, which), h9c_note(0x4c8f40, called), called->holders--, dev_next(); }
static void *__thiscall sorts_title(U *self, U a, U b, U c) {
    h6_note<0x6ab2a0>((U)(uintptr_t)self, a, b, c), h9d_window(self);
    H9cText *const said = h9c_new(true);
    said->holders = 1 + dev_next() % 2, self[0x114 / 4] = (U)(uintptr_t)said;
    return self;
}
static void about_scene(Rng &r) {
    h6_fresh(r), h9f_scopes(r), rpv_global(0x12f57d8) = ic_p(0x1d40), rpv_global(0x130ac24) = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu, rpv_global(0x130ac28) = r.next();
}
static U __thiscall about_version(uint16_t *version) {
    dev_note(0x457550, 1);
    for (U k = 0; k < 4; k++) version[k] = (uint16_t)(dev_next() % 3 ? dev_next() % 12 : dev_next());
    return (dev_next() & ~0xffu) | (dev_next() % 4 != 0);
}
static U __thiscall about_has(H9cText **text, const char *what, U from) { return h9c_note(0xbd0960, *text), h9c_note(0xbd0960, what), dev_note(0xbd0960, from), dev_next() % 2 ? ~0u : dev_next() % 5; }
static void __thiscall about_grows(U *lines, U many) { dev_note(0x6216f0, many), dev_note(0x6216f0, lines[1]), lines[0] = ic_p(AU_B), lines[1] = many; }
static U __thiscall about_there(U *ref, U flag) { return dev_note(0xbd1420, ref[2]), dev_note(0xbd1420, flag), (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        Test gift{0x46e810, gift_scene, [](void *fn) {
                      const U *a = arena<U>(0x60);
                      return Result{h6_at(((void *(__thiscall *)(void *, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3]))};
                  }};
        h6_with(gift, h6_plus(h9f_stubs(), Stub{0x63b780, (void *)&h9d_named<0x63b780, U>}, Stub{0x6a8d00, (void *)&h9d_made<0x6a8d00, U, U, U>}, Stub{0x69f710, (void *)&h9d_made<0x69f710, U, U>}, Stub{0x6b1640, (void *)h9d_put}, Stub{0x981700, (void *)&gift_wanted}, Stub{0x6c1da0, (void *)&h6cv<0x6c1da0>},
                              Stub{0xa28e20, (void *)gift_chosen}, Stub{0xa2af00, (void *)gift_ride}, Stub{0x46d0b0, (void *)gift_after}, Stub{0x46c500, (void *)gift_grows}, Stub{0x6be770, (void *)gift_money}),
                {0x12f0038, 0x12f0028, 0x1342788, 0x1342768, 0x1305dd8});
        quick(gift);
        Test sorts{0x4c9530, sorts_scene, [](void *fn) {
                       const U *a = arena<U>(0x60);
                       return Result{h6_at(((void *(__thiscall *)(void *, U, U))fn)(arena<void>(0x100), a[0], a[1]))};
                   }};
        h6_with(sorts, h6_plus(h9f_stubs(), Stub{0x63a3a0, (void *)&h9d_named<0x63a3a0, U>}, Stub{0xcd2b30, (void *)&h6t<0xcd2b30, U>}, Stub{0x6ab2a0, (void *)sorts_title}, Stub{0x4c8f40, (void *)sorts_button}, Stub{0x80a7f0, (void *)sorts_packs}, Stub{0x4b7ad0, (void *)&h9d_made<0x4b7ad0, U, U, U, U>}, Stub{0x642a50, (void *)&h6t<0x642a50, U>},
                               Stub{0x6b1640, (void *)h9d_put}, Stub{0x6b0990, (void *)&h6t<0x6b0990>}),
                {0x12f4cac, 0x10ec9e8, 0x10ee2b8, 0x12f83f0, 0x12f4cb8, 0x130ac24, 0x130ac28});
        quick(sorts);
        Test about{0x623090, about_scene, [](void *fn) {
                       const U *a = arena<U>(0x60);
                       return Result{h6_at(((void *(__thiscall *)(void *, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2]))};
                   }};
        h6_with(about, h6_plus(h9f_stubs(), Stub{0x6ab2a0, (void *)sorts_title}, Stub{0x80a7f0, (void *)sorts_packs}, Stub{0x4535c0, (void *)&h6t<0x4535c0>}, Stub{0x457550, (void *)about_version}, Stub{0xddcdb5, (void *)rf_print}, Stub{0xbcffe0, (void *)&h9c_room<0xbcffe0>}, Stub{0xcd23d0, (void *)h9d_digits},
                               Stub{0x403ce0, (void *)h9d_numbered}, Stub{0xbd01c0, (void *)h9c_narrowed}, Stub{0x410c90, (void *)h9c_ref_text}, Stub{0xbd1420, (void *)about_there}, Stub{0xbd0960, (void *)about_has}, Stub{0x6216f0, (void *)about_grows}, Stub{0x6218d0, (void *)&h6t<0x6218d0>}),
                {0x12f57d8, 0x130ac24, 0x130ac28});
        quick(about);
    }
#endif
