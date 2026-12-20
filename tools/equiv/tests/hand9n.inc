// Big functions of plain arithmetic (forever/src/rewrite/hand9n.cpp).
#if EQUIV_PART == 1
// corners: near each other, some on the same spot (a face of no size)
static void h9n_spots(Rng &r, uint32_t at, int n) {
    const int alike = r.range(0, 7);
    for (int k = 0; k < n * 4; k++) arena<float>(at)[k] = alike == 0 ? 3.0f : alike == 1 ? (float)r.range(0, 1) : r.real(-50, 50);
}
static void h9n_outline(Rng &r, int least) {
    h6_fresh(r);
    for (int k = 0; k < 4; k++) arena<int32_t>(0x100)[k] = r.range(k == 1 || k == 3 ? least : 0, 5);
    void **o = arena<void *>(0x100);
    o[5] = arena<void>(0x2000), o[7] = arena<void>(0x1800), o[10] = arena<void>(0x8000), o[11] = arena<void>(0x9000);
    h9n_spots(r, 0x2000, 0x60), h9n_spots(r, 0x3000, 0x80);
}
// a thing of the class at 0x400 (its interfaces' places in the table there)
static void *__thiscall h9n_class(void *thing) { dev_note(1, h6_at(thing)); return ((void **)thing)[1]; }
static void __fastcall h9n_box(const void *shape, float *low, float *high, const void *place) {
    dev_note(0x864620, h6_at(shape)), dev_note(0x864620, h6_at(place));
    for (int k = 0; k < 3; k++) low[k] = (float)(dev_next() % 1000) * 0.037f - 20, high[k] = low[k] + (float)(dev_next() % 500) * 0.021f;
}
static void *__thiscall h9n_bent(void *shown, uint32_t level) {
    dev_note(0x860920, h6_at(shown)), dev_note(0x860920, level);
    return dev_next() % 5 ? arena<void>(0x6000) : nullptr;
}
static uint32_t h9n_faces(Rng &r, uint32_t at, bool words) {   // up to three triangles of eight vertices
    arena<int32_t>(at)[5] = r.range(0, 3), arena<int32_t>(at)[6] = r.range(0, 8), arena<int32_t>(at)[7] = r.range(0, 11);
    arena<void *>(at)[8] = arena<void>(0x5000 + 36 * r.range(0, 8)), arena<void *>(at)[9] = arena<void>(at + 0x40);
    for (int k = 0; k < 12; k++)
        if (words) arena<uint16_t>(at + 0x40)[k] = (uint16_t)r.range(0, 7);
        else arena<uint32_t>(at + 0x40)[k] = r.range(0, 7);
    return (uint32_t)(uintptr_t)arena<void>(at);
}
#else
    {
        // Outline::PlanesOfPairs, PlanesOfZigzag: the outline at 0x100, its corners at 0x2000, the drawn out ones at 0x3000
        for (uint32_t which : {0x8ef1e0u, 0x8efd20u}) {
            Test planes{which, [](Rng &r) { h9n_outline(r, 0); },
                        [](void *fn) {
                            ((void(__fastcall *)(void *, void *, void *, void *, void *))fn)(arena<void>(0x100), nullptr, arena<void>(0x3010),
                                                                                            arena<void>(0xa000), arena<void>(0xb000));
                            return Result{};
                        }};
            quick(planes);
        }
        // Outline::BlendColours: the colours of the drawn out corners at 0x3000, the corners' at 0x1800
        Test colours{0x8f1060,
                     [](Rng &r) {
                         h9n_outline(r, 0);
                         for (int k = 0; k < 0x100; k++) arena<uint32_t>(0x3000)[k] = r.next();
                         arena<uint32_t>(0x80)[0] = r.range(0, 2) == 0;
                     },
                     [](void *fn) {
                         ((void(__fastcall *)(void *, void *, void *, uint32_t))fn)(arena<void>(0x100), nullptr, arena<void>(0x3040), arena<uint32_t>(0x80)[0]);
                         return Result{};
                     }};
        quick(colours);
        // ShaderConstants::SetMatrices: the constants at 0x4000, the matrices at 0x3000
        Test matrices{0xc73fe0,
                      [](Rng &r) {
                          h6_fresh(r);
                          for (int k = 0; k < 0x200; k++) arena<float>(0x3000)[k] = r.real(-20, 20);
                          arena<uint32_t>(0x3000)[0] = r.range(0, 4);
                          for (uint32_t k = 0; k < 2; k++) arena<uint32_t>(0x6080)[k] = r.range(0, 3) ? r.range(0x20, 0x40) : r.next();
                          arena<uint32_t>(0x80)[0] = r.range(0, 4) ? r.range(0, 0x1f) : r.next();
                      },
                      [](void *fn) {
                          ((void(__fastcall *)(void *, void *, void *, uint32_t))fn)(arena<void>(0x4000), nullptr, arena<void>(0x3000), arena<uint32_t>(0x80)[0]);
                          return Result{};
                      }};
        quick(matrices);
        // Placing::ByMarkers: the five kinds, 18 markers at 0x2000
        Test placing{0xa6d7b0,
                     [](Rng &r) {
                         h6_fresh(r);
                         arena<int32_t>(0x100)[0] = r.range(1, 5);
                         arena<void *>(0x100)[3] = arena<void>(0x200);
                         const int alike = r.range(0, 9);
                         for (int k = 0; k < 18; k++) {
                             arena<void *>(0x200)[k] = arena<void>(0x2000 + 0x40 * k);
                             for (int n = 0; n < 16; n++)
                                 arena<float>(0x2000 + 0x40 * k)[n] = alike == 0 ? 2.0f : alike == 1 ? (float)r.range(0, 1) : r.real(-30, 30);
                         }
                         arena<float>(0x80)[0] = r.real(0, 1);
                     },
                     [](void *fn) {
                         *(float *)0x13429e0 = arena<float>(0x80)[0];
                         void *got = ((void *(__fastcall *)(void *, void *, void *))fn)(arena<void>(0x100), nullptr, arena<void>(0x300));
                         return Result{h6_at(got)};
                     }};
        h6_with(placing, {}, {0x13429e0});
        quick(placing);
        // Collision::GatherTriangles: up to three things (0x100) of two interfaces, each shown (0x800) with a shape (0x1000), its
        // model (0x1400) with plain, bent and boned faces (0x3000); the triangles made are copied to 0x10000
        Test gather{0xa68080,
                    [](Rng &r) {
                        h6_fresh(r);
                        arena<uint32_t>(0x2c)[0] = 0x8000;
                        auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
                        auto ptr = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                        put(0x80, r.range(0, 3)), put(0x84, r.range(0, 2)), put(0x88, r.range(0, 1));
                        put(0x304, (uint32_t)(uintptr_t)(void *)h9n_class);
                        for (uint32_t k = 0; k < 3; k++) {
                            const uint32_t thing = 0x200 + 0x40 * k, cls = 0x400 + 0x40 * k, shown = 0x800 + 0x100 * k, shape = 0x1000 + 0x40 * k,
                                           model = 0x1400 + 0x40 * k, solid = 0x500 + 0xc0 * k, list = 0x1600 + 0x80 * k, lists = 0x1800 + 0x80 * k;
                            put(0x100 + 4 * k, r.range(0, 9) ? ptr(thing) : 0);
                            put(thing, ptr(0x300)), put(thing + 4, r.range(0, 9) ? ptr(cls) : 0);
                            // two interfaces, each there or not, at the same place in the thing's data
                            put(cls + 0x14, ptr(cls + 0x20)), put(cls + 0x18, r.range(0, 9) ? 2 : r.range(0, 1));
                            for (int n = 0; n < 2; n++) put(cls + 0x20 + 4 * n, r.range(0, 1) ? ptr(cls + 0x28) : 0);
                            put(cls + 0x28 + 0x10, solid - thing);
                            put(solid + 0x9c, ptr(0x700 + 0x10 * k)), put(0x748 + 0x10 * k, r.range(0, 2) ? r.range(4, 9) : r.range(0, 4) ? r.range(0, 4) : 0x15);
                            put(solid + 0x84, r.range(0, 9) ? ptr(shown) : 0), put(solid + 0x30, r.range(0, 9) ? ptr(shown) : 0);
                            put(solid + 0x40, r.range(0, 1) ? r.next() : 0);
                            put(shown + 0xc, ptr(shape)), put(shown + 0x10, r.range(0x11, 0x14)), put(shown + 0x4c, r.range(0, 6) == 0);
                            for (int n = 0; n < 16; n++) arena<float>(shown + 0x60)[n] = n < 12 ? r.real(-1.5f, 1.5f) : r.real(-9, 9);
                            const uint32_t level = r.range(0, 2);
                            put(shape, (r.next() & 0xff00fe7f) | (r.range(0, 7) ? 0x80 : 0) | (r.range(0, 2) ? 0 : 0x100) | level << 16);
                            put(shape + 0x14, r.range(0, 5)), put(shape + 0x18, ptr(shape + 0x20));
                            for (int n = 0; n < 3; n++) put(shape + 0x20 + 4 * n, ptr(model));
                            put(model, r.range(0, 1) ? 0 : r.range(0, 6) ? 3 : 1), put(model + 8, ptr(list)), put(model + 0x14, ptr(list));
                            put(list + 0x24, r.range(0, 2)), put(list + 0x28, ptr(lists));
                            put(list + 0x38, r.range(0, 2)), put(list + 0x3c, ptr(lists + 0x10)), put(list + 0x44, r.range(0, 2)), put(list + 0x48, ptr(lists));
                            for (uint32_t n = 0; n < 2; n++) {
                                put(lists + 4 * n, h9n_faces(r, 0x3000 + 0x100 * (4 * k + n), false));
                                put(lists + 0x10 + 4 * n, h9n_faces(r, 0x3000 + 0x100 * (4 * k + 2 + n), true));
                            }
                        }
                        for (int k = 0; k < 0x800; k++) arena<float>(0x5000)[k] = r.real(-8, 8);
                        for (int k = 0; k < 3; k++) arena<float>(0xa0)[k] = r.real(-15, 2), arena<float>(0xb0)[k] = arena<float>(0xa0)[k] + r.real(0, 25);
                    },
                    [](void *fn) {
                        *(uint32_t *)0x130b5c8 = 0, *(uint32_t *)0x1310eb0 = 1, *(uint32_t *)0x13429e8 = arena<uint32_t>(0x84)[0];
                        *(uint8_t *)0x10f20f0 = (uint8_t)arena<uint32_t>(0x88)[0];
                        memcpy((void *)0x10f2100, arena<void>(0xa0), 12), memcpy((void *)0x10f2110, arena<void>(0xb0), 12);
                        memset((void *)0x1342a00, 0, 0x40 * 0x60);
                        ((void(__fastcall *)(uint32_t, void *))fn)(arena<uint32_t>(0x80)[0], arena<void>(0x100));
                        memcpy(arena<void>(0x10000), (void *)0x1342a00, 0x40 * 0x60);
                        memset((void *)0x1342a00, 0, 0x40 * 0x60);
                        return Result{*(uint32_t *)0x13429e8};
                    }};
        h6_with(gather, {{0x864620, (void *)h9n_box}, {0x860920, (void *)h9n_bent}},
                {0x130b5c8, 0x1310eb0, 0x13429e8, 0x10f20f0, 0x10f2100, 0x10f2104, 0x10f2108, 0x10f2110, 0x10f2114, 0x10f2118});
        quick(gather);
    }
#endif
