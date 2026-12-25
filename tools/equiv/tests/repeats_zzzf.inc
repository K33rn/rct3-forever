// The window of a ride chosen and the one of a laser's colours (forever/src/rewrite/repeats_zzzf.cpp).
#if EQUIV_PART == 1
enum : U { PICKED_WARE = 0x1400, PICKED_ALL = 0x1500, PICKED_KIND = 0x1600, LASER_VIEW = 0x1700, LASER_HANDLE = 0x1780 };
template <U AT, U TO> static U __fastcall picked_found(U thing) { return dev_note(AT, thing), (U)(uintptr_t)arena<void>(TO); }
template <U AT> static U __fastcall picked_number(U thing) { return dev_note(AT, thing), dev_next() % 40 - 9; }
template <U AT> static U __fastcall picked_is(U thing) { return dev_note(AT, thing), (dev_next() & ~0xffu) | (dev_next() & 1); }
static U __cdecl picked_themes() { return dev_note(0x8839b0, 1), (U)(uintptr_t)arena<void>(0x1680); }
static U __thiscall picked_theme(U all, U name) { return h6_note<0x883140>(all, name), dev_next() % 9 - 3; }
static U __cdecl picked_park() { return dev_note(0x6c1da0, 1), dev_next() % 3 ? (U)(uintptr_t)arena<void>(0x16c0) : 0; }
static H9cText **__fastcall picked_put_in(H9cText **out, H9cText **in, H9cText **what, H9cText **with) { return h9c_note(0xcd25c0, *in), h9c_note(0xcd25c0, *what), h9c_note(0xcd25c0, *with), *out = h9c_new(true), out; }
static U __thiscall picked_sizes(void *self, const char *said) { return dev_note(0x4d7e70, h6_at(self)), h9c_note(0x4d7e70, said), dev_next(); }
static int __cdecl picked_print(char *to, const char *form, U a, U b) {
    h9c_note(0xddcdb5, form), dev_note(0xddcdb5, a);
    if (form[1] && form[2]) dev_note(0xddcdb5, b);
    return to[0] = 'n', to[1] = (char)('0' + a % 10), to[2] = 0, 2;
}
static void picked_scene(Rng &r) {
    h6_fresh(r), h9f_scopes(r);
    const auto A = [](U at) { return (U)(uintptr_t)arena<void>(at); };
    U *const a = arena<U>(0x60);
    a[2] = A(PICKED_WARE), a[3] = r.next(), a[4] = r.next(), a[5] = A(LASER_VIEW);
    *arena<U>(PICKED_WARE + 0xbc) = (U)r.range(0, 2) ? (U)r.range(1, 5) : (U)r.range(3, 6);
    for (U k : {0u, 0x18u, 0x28u, 8u}) *arena<U>(PICKED_ALL + k) = r.range(0, 4) ? A(PICKED_ALL + 0x40 + k) : 0;
    arena<uint8_t>(PICKED_KIND)[1] = (uint8_t)r.range(0, 3);
    rpq_table(LASER_VIEW, 0x1b00, {AUV(0x100, 7001009, AuAny, AuW, AuW, AuW)});
    *arena<U>(LASER_HANDLE + 0x20) = A(LASER_HANDLE + 0x40), *arena<U>(LASER_HANDLE + 0x40) = A(LASER_HANDLE + 0x50), *arena<U>(LASER_HANDLE + 0x44) = A(LASER_HANDLE + 0x50);
    rpv_global(0x12f530c) = rpv_global(0x13ce4b0) = A(0x1d40), rpv_global(0x1305dd8) = r.range(0, 1) ? A(0x16c0) : 0;
    rpv_global(0x13056b8) = r.next(), rpv_global(0x13038dc) = r.next();
}
#else
    {
        const auto stubs = [] {
            using Stub = std::pair<uint32_t, void *>;
            return h6_plus(h9f_stubs(), Stub{0x675be0, (void *)&h9d_named<0x675be0, U, U>}, Stub{0x67be80, (void *)&h9d_made<0x67be80, U, U, U, U>}, Stub{0x483db0, (void *)&h6t<0x483db0, U>}, Stub{0x6c1da0, (void *)picked_park},
                           Stub{0x8839b0, (void *)picked_themes}, Stub{0x883140, (void *)picked_theme}, Stub{0x4a1840, (void *)&picked_found<0x4a1840, PICKED_ALL>}, Stub{0x4a1800, (void *)&picked_found<0x4a1800, PICKED_ALL>},
                           Stub{0x4a1880, (void *)&picked_found<0x4a1880, PICKED_ALL>}, Stub{0x4a18b0, (void *)&picked_found<0x4a18b0, PICKED_ALL>}, Stub{0xbb4280, (void *)&picked_found<0xbb4280, 0x1690>},
                           Stub{0xbb3e70, (void *)&picked_found<0xbb3e70, PICKED_KIND>}, Stub{0xbb5130, (void *)&picked_found<0xbb5130, 0x16a0>}, Stub{0xbb5160, (void *)&picked_found<0xbb5160, PICKED_KIND>},
                           Stub{0xbb5190, (void *)&picked_found<0xbb5190, PICKED_KIND>}, Stub{0xbb5120, (void *)&picked_is<0xbb5120>}, Stub{0xbb5180, (void *)&picked_is<0xbb5180>}, Stub{0x67b800, (void *)&h6t<0x67b800, U, U>},
                           Stub{0x66d100, (void *)&picked_number<0x66d100>}, Stub{0xddcdb5, (void *)picked_print}, Stub{0xcd25c0, (void *)picked_put_in}, Stub{0x41bea0, (void *)h9f_says}, Stub{0x4d7e70, (void *)picked_sizes},
                           Stub{0x554130, (void *)&h6t<0x554130>}, Stub{0x67dac0, (void *)&h9d_named<0x67dac0, U>}, Stub{0x805700, (void *)&picked_found<0x805700, LASER_HANDLE>}, Stub{0x6af7e0, (void *)&h9d_made<0x6af7e0, U, U>},
                           Stub{0xaca850, (void *)&h9d_made<0xaca850, U, U, U>}, Stub{0x6a2bb0, (void *)&h6t<0x6a2bb0, U, U>}, Stub{0x6a3140, (void *)&h6t<0x6a3140, U>}, Stub{0x6ae070, (void *)h9f_tells}, Stub{0x67a7a0, (void *)&h6t<0x67a7a0, U>},
                           Stub{0x67b4b0, (void *)&h6t<0x67b4b0, U, U>}, Stub{0x6b1640, (void *)h9d_put}, Stub{0xacb270, (void *)&h6t<0xacb270>});
        };
        Test chosen{0x554a30, picked_scene, [](void *fn) {
                        const U *a = arena<U>(0x60);
                        return Result{h6_at(((void *(__thiscall *)(void *, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3]))};
                    }};
        h6_with(chosen, stubs(), {0x12f530c, 0x1305dd8, 0x13056b8});
        quick(chosen);
        Test laser{0xacb7a0, picked_scene, [](void *fn) {
                       const U *a = arena<U>(0x60);
                       return Result{h6_at(((void *(__thiscall *)(void *, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[4], a[5]))};
                   }};
        h6_with(laser, stubs(), {0x13ce4b0, 0x13038dc});
        quick(laser);
    }
#endif
