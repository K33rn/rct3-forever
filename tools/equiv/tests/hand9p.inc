// The renderer's queue and the ground's walls (forever/src/rewrite/hand9p.cpp).
#if EQUIV_PART == 1
template <uint32_t TAG> static void __thiscall h9p_note(void *self) { dev_note(TAG, h6_at(self)); }
static uint32_t __stdcall h9p_state(void *device, uint32_t which, uint32_t value) {
    dev_note(0xe4, h6_at(device)), dev_note(0xe4, which), dev_note(0xe4, value);
    return dev_next();
}
static void __thiscall h9p_draw(void *renderer, void *shape, void *material, void *from, void *lights) {
    // (all the constants as they are when it is drawn)
    uint32_t sum = 0;
    for (int k = 0x670 / 4; k < 0x2100 / 4; k++) sum = sum * 31 + ((uint32_t *)renderer)[k];
    dev_note(0xc8ba70, sum), dev_note(0xc8ba70, ((uint32_t *)renderer)[0x4e8 / 4]), dev_note(0xc8ba70, ((uint32_t *)renderer)[0x4ec / 4]);
    for (void *p : {renderer, shape, material, from, lights}) dev_note(0xc8ba70, h6_at(p));
}
static void *h9p_shared_table[4];
static void *h9p_take(uint32_t size) {   // (dev_take gives 0x100 bytes at most, and what is written here must not overlap)
    void *p = dev_take(0);
    arena<uint32_t>(0x2c)[0] += (size + 15) & ~15u;
    return p;
}
static void *__thiscall h9p_lock(void *buffer, uint32_t a, uint32_t n, uint32_t b) {
    dev_note(2, h6_at(buffer)), dev_note(2, a), dev_note(2, n), dev_note(2, b);
    return h9p_take(n * 32);
}
static void *__fastcall h9p_buffer(int32_t n, uint32_t kind, uint32_t use) {
    dev_note(0xbec340, n), dev_note(0xbec340, kind), dev_note(0xbec340, use);
    uint32_t *b = (uint32_t *)dev_take(0x20);
    b[0] = (uint32_t)(uintptr_t)h9p_shared_table, b[1] = 1 + (dev_next() & 1), b[4] = n;
    return b;
}
static void *__fastcall h9p_primitive(int32_t kind, void *buffer, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h) {
    for (uint32_t v : {(uint32_t)kind, h6_at(buffer), a, b, c, d, e, f, g, h}) dev_note(0xbe8fe0, v);
    return dev_take(0x10);
}
#else
    {
        // Renderer::DrawQueued: the renderer at 0x8000, three queues (0x200) of up to four things (0x400), among two materials
        // (0x900), lights (0x1000) and places seen from (0x2000)
        Test queue{0xc8c160,
                   [](Rng &r) {
                       h6_fresh(r);
                       auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
                       auto real = [](uint32_t at, float v) { arena<float>(at)[0] = v; };
                       auto ptr = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                       for (uint32_t k = 0; k < 0x2100 / 4; k++) put(0x8000 + 4 * k, r.next());
                       put(0x84c0, r.range(0, 9) ? 0x100 : 0);
                       put(0x824c, ptr(0x100)), put(0x100, ptr(0x700)), put(0x700 + 0xe4, (uint32_t)(uintptr_t)(void *)h9p_state), put(0x8474, ptr(0x120));
                       for (uint32_t k = 0; k < 2; k++) put(0xa080 + 4 * k, r.range(0, 3) ? r.range(0, 0x40) : r.next());
                       put(0x84ec, r.range(0, 2));
                       put(0x9a60, ptr(0x180)), put(0x9a64, r.range(0, 3));
                       uint32_t thing = 0x400;
                       for (uint32_t q = 0; q < 3; q++) {
                           const uint32_t list = 0x200 + 0x40 * q;
                           put(0x180 + 4 * q, ptr(list));
                           uint32_t before = list;
                           for (int n = r.range(0, 4); n > 0; n--, thing += 0x40) {
                               put(before, ptr(thing)), before = thing;
                               put(thing + 8, ptr(thing + 0x10));
                               put(thing + 0x1c, ptr(thing + 0x30)), put(thing + 0x30, (uint32_t)(uintptr_t)h9p_shared_table), put(thing + 0x34, r.range(1, 2) | r.next() << 16);
                               put(thing + 0x20, ptr(0x900 + 0x80 * r.range(0, 1))), put(thing + 0x24, ptr(0x1000 + 0x200 * r.range(0, 1))), put(thing + 0x28, ptr(0x2000 + 0x200 * r.range(0, 1)));
                               put(thing + 0x2c, r.range(0, 2));
                           }
                           put(before, ptr(0x3f0)), put(0x3f0, 0);
                       }
                       for (uint32_t m = 0; m < 2; m++)
                           for (uint32_t k = 2; k < 15; k++) put(0x900 + 0x80 * m + 4 * k, r.range(0, 2));
                       for (uint32_t k = 0; k < 16; k++) put(0x8410 + 4 * k, r.range(0, 2));
                       for (uint32_t l = 0; l < 2; l++) {
                           put(0x1000 + 0x200 * l, r.range(0, 3));
                           for (uint32_t k = 0; k < 3 * 0x24; k++) real(0x1010 + 0x200 * l + 4 * k, r.real(-5, 5));
                           for (uint32_t k = 0; k < 3; k++) {
                               const uint32_t light = 0x1010 + 0x200 * l + 0x90 * k;
                               put(light, r.range(0, 2)), put(light + 0x80, r.next() << 8 | (r.range(0, 3) ? 1 : 0));
                               for (uint32_t part : {8u, 0x18u, 0x28u})
                                   if (r.range(0, 1))
                                       for (uint32_t n = 0; n < 3; n++) real(light + part + 4 * n, r.range(0, 9) ? 0.0f : 1.0f);
                           }
                       }
                       for (uint32_t m = 0; m < 2; m++) {
                           for (uint32_t k = 0; k < 0x80; k++) real(0x2000 + 0x200 * m + 4 * k, r.real(-8, 8));
                           put(0x2000 + 0x200 * m, r.range(0, 1) ? 0 : r.range(1, 3));
                       }
                       h9p_shared_table[1] = (void *)&h9p_note<1>;
                   },
                   [](void *fn) {
                       ((void(__fastcall *)(void *))fn)(arena<void>(0x8000));
                       return Result{};
                   }};
        h6_with(queue, {{0xc8ba70, (void *)h9p_draw}, {0xc9d280, (void *)&h6t<0xc9d280, U>}, {0xc05d20, (void *)&h9p_note<0xc05d20>}});
        quick(queue);

        // TerrainPatch::MakeWalls: the patch at 0x100, its cells at 0x400 (2 to 5 each way), four textures (0x300); the corners
        // round it at 0x1000 and 0x1800
        Test walls{0x8f4df0,
                   [](Rng &r) {
                       h6_fresh(r);
                       auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
                       auto ptr = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                       put(0x100, ptr(0x140)), put(0x108, ptr(0x180)), put(0x118, ptr(0x1000)), put(0x128, ptr(0x1c0)), put(0x194, ptr(0x1800));
                       arena<uint8_t>(0x144)[0] = (uint8_t)r.range(2, 5), arena<uint8_t>(0x144)[1] = (uint8_t)r.range(2, 5);
                       for (uint32_t k = 0; k < 2; k++) arena<float>(0x14c)[k] = r.real(-40, 40);
                       put(0x164, ptr(0x400));
                       const int steps = r.range(0, 3);
                       for (uint32_t k = 0; k < 25; k++) {
                           for (uint32_t n = 0; n < 4; n++) arena<float>(0x400 + 0x18 * k)[n] = (float)r.range(0, steps) * 0.5f;
                           arena<uint8_t>(0x411 + 0x18 * k)[0] = (uint8_t)r.range(0, 3);
                       }
                       for (uint32_t k = 0; k < 0x400; k++) arena<float>(0x1000)[k] = r.real(-60, 60);
                       for (uint32_t k = 0; k < 20; k++) arena<float>(0x300)[k] = r.real(0.1f, 2);
                       for (uint32_t k = 0; k < 4; k++) {
                           put(0x1c0 + 4 * k, r.range(0, 1) ? ptr(0x200 + 0x20 * k) : 0);
                           put(0x200 + 0x20 * k, (uint32_t)(uintptr_t)h9p_shared_table), put(0x204 + 0x20 * k, r.range(1, 2));
                       }
                       h9p_shared_table[0] = (void *)&h6t<3, U>, h9p_shared_table[1] = (void *)&h9p_note<1>;
                       h9p_shared_table[2] = (void *)h9p_lock, h9p_shared_table[3] = (void *)&h9p_note<4>;
                   },
                   [](void *fn) {
                       *(uint32_t *)0x1311620 = 4, *(void **)0x131161c = arena<void>(0x300);
                       ((void(__fastcall *)(void *))fn)(arena<void>(0x100));
                       return Result{};
                   }};
        h6_with(walls, {{0xbec340, (void *)h9p_buffer}, {0xbe8fe0, (void *)h9p_primitive}, {0xbcdfd0, (void *)h6_alloc}, {0xbce010, (void *)cheat_free_aligned}}, {0x1311620, 0x131161c});
        quick(walls);
    }
#endif
