// The water's mesh, a thing's lit parts and two boxes (forever/src/rewrite/hand9q.cpp).
#if EQUIV_PART == 1
static void *h9q_table[4];
static void *__fastcall h9q_indices(int32_t n, uint32_t use) {
    dev_note(0xbffb60, n), dev_note(0xbffb60, use);
    uint32_t *b = (uint32_t *)dev_take(0x20);
    b[0] = (uint32_t)(uintptr_t)h9q_table, b[1] = 1 + (dev_next() & 1);
    return b;
}
static void *__thiscall h9q_lock(void *buffer, uint32_t a, uint32_t n, uint32_t b) {
    dev_note(2, h6_at(buffer)), dev_note(2, a), dev_note(2, n), dev_note(2, b);
    return arena<uint32_t>(0x88)[0] ? nullptr : h9p_take(n * 32);
}
template <uint32_t TAG, uint32_t EACH> static uint32_t __thiscall h9q_room(uint32_t *array, int32_t n) {
    dev_note(TAG, h6_at(array)), dev_note(TAG, n);
    uint32_t *const to = (uint32_t *)h9p_take(n * EACH), *const from = (uint32_t *)array[0];
    for (uint32_t k = 0; k < array[1] * EACH / 4 && k < n * EACH / 4; k++) to[k] = from[k];
    array[0] = (uint32_t)(uintptr_t)to, array[1] = n;
    return n;
}
// the edge between two of the sixteen corners, whichever way round
static uint32_t __thiscall h9q_edge(void *water, uint32_t a, uint32_t b) {
    dev_note(0x95a570, h6_at(water)), dev_note(0x95a570, a << 16 | b);
    return dev_next() << 16 | ((a < b ? a * 16 + b : b * 16 + a) & 0xffff);
}
static void __thiscall h9q_show(void *body, uint32_t how) { dev_note(0x20, h6_at(body)), dev_note(0x20, how); }
static const void *__thiscall h9q_sorts(void *it) {
    dev_note(4, h6_at(it));
    return arena<uint32_t>(0x84)[0] ? arena<void>(0x140) : nullptr;
}
static void *__thiscall h9q_shown(void *shown) {
    dev_note(0x560f80, h6_at(shown));
    return arena<void>(0x5000);
}
static void *__thiscall h9q_hanging(void *body, int32_t k) {
    dev_note(0x510d90, h6_at(body)), dev_note(0x510d90, k);
    return arena<void>(0x4000 + 0x200 * k);
}
static void *__cdecl h9q_lines() {
    dev_note(0x481560, 0);
    return arena<void>(0x180);
}
static void __thiscall h9q_line(void *lines, const uint32_t *from, const uint32_t *to, int32_t a, int32_t b) {
    dev_note(0x481620, h6_at(lines)), dev_note(0x481620, a), dev_note(0x481620, b);
    for (int k = 0; k < 3; k++) dev_note(0x481620, from[k]), dev_note(0x481620, to[k]);
}
static void *__thiscall h9q_key(uint32_t *key, uint32_t *lights, uint32_t *pass, U, U, U, U, U, U, U, U, U, U, U, U, U, U) {
    key[0] = 0xc73150, key[1] = *lights, key[2] = *pass;
    return key;
}
static void __thiscall h9q_effect(void *renderer, void *effects, const uint32_t *key) {
    dev_note(0xb0, h6_at(renderer)), dev_note(0xb0, h6_at(effects));
    for (int k = 0; k < 3; k++) dev_note(0xb0, key[k]);
}
#else
    {
        auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
        auto ptr = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };

        // Water::MakeMesh: the water at 0x100, sixteen corners of ground (0x200), an edge for every two (0x1000), up to twelve
        // triangles (0x400), the levels at 0x600
        Test water{0x95c490,
                   [put, ptr](Rng &r) {
                       h6_fresh(r);
                       put(0x2c, 0x3000), put(0x88, r.range(0, 9) == 0);
                       put(0x100, ptr(0x200)), put(0x104, 16), put(0x108, ptr(0x1000)), put(0x110, 256), put(0x114, ptr(0x400)), put(0x11c, r.range(0, 12));
                       put(0x128, ptr(0x500)), put(0x130, r.range(0, 1) ? ptr(0x180) : 0), put(0x14c, r.range(0, 1) ? ptr(0x1a0) : 0);
                       put(0x150, 0), put(0x154, 0), put(0x15c, ptr(0x600)), put(0x160, r.range(0, 4));
                       for (uint32_t at : {0x180u, 0x1a0u}) put(at, (uint32_t)(uintptr_t)h9q_table), put(at + 4, r.range(1, 2) | r.next() << 16);
                       for (uint32_t k = 0; k < 64; k++) arena<float>(0x200)[k] = r.real(-30, 30);
                       const int wet = r.range(0, 5);
                       for (uint32_t k = 0; k < 12; k++) {
                           uint16_t *t = arena<uint16_t>(0x400 + 0x10 * k);
                           for (int n = 0; n < 3; n++) t[n] = (uint16_t)(n * 5 + r.range(0, 4));   // (three that differ)
                           t[4] = (uint16_t)(r.range(0, 2) ? r.range(0, 9) : 0xffff);
                           t[5] = (uint16_t)(r.next() & 0xfffe) | (r.range(0, 5) <= wet);
                           arena<float>(0x40c + 0x10 * k)[0] = r.real(-30, 30);
                       }
                       h9q_table[0] = (void *)&h6t<3, U>, h9q_table[1] = (void *)&h6t<1>, h9q_table[2] = (void *)h9q_lock, h9q_table[3] = (void *)&h6t<4>;
                   },
                   [](void *fn) {
                       ((void(__fastcall *)(void *))fn)(arena<void>(0x100));
                       return Result{};
                   }};
        h6_with(water, {{0x95a210, (void *)&h9q_room<0x95a210, 8>}, {0x95a570, (void *)h9q_edge}, {0x417a20, (void *)&h9q_room<0x417a20, 16>}, {0xbffb60, (void *)h9q_indices}, {0x95ab70, (void *)&h6t<0x95ab70>}});
        quick(water);

        // Body::ShowParts: the body at 0x1000, what hangs from it at 0x4000, the nodes at 0x800
        Test parts{0x5242e0,
                   [put, ptr](Rng &r) {
                       h6_fresh(r);
                       put(0x2c, 0x6000);
                       put(0x84, r.range(0, 4)), put(0x80, r.range(-1, 3));   // the number of the sort
                       put(0x1000, ptr(0x300)), put(0x300 + 0x20, (uint32_t)(uintptr_t)(void *)h9q_show);
                       put(0x1000 + 0x16c, ptr(0x100)), put(0x10c, r.range(0, 3) ? ptr(0x120) : 0), put(0x120, ptr(0x130)), put(0x134, (uint32_t)(uintptr_t)(void *)h9q_sorts);
                       put(0x154, ptr(0x164)), put(0x158, r.range(0, 4));
                       for (uint32_t k = 0; k < 5; k++) put(0x160 + 4 * k, r.range(0, 3) ? ptr(0x180) : 0);
                       arena<uint8_t>(0x1180)[0] = (uint8_t)(r.range(0, 1) ? 0 : r.range(1, 255));
                       arena<uint8_t>(0x5861)[0] = (uint8_t)(r.range(0, 4) == 0);
                       put(0x1314, r.range(0, 3));
                       for (uint32_t at : {0x13b0u, 0x13b1u, 0x1250u}) arena<uint8_t>(at)[0] = (uint8_t)r.range(0, 1);
                       put(0x1418, ptr(0x700));
                       for (uint32_t k = 0; k < 4; k++) {
                           put(0x4000 + 0x200 * k, ptr(0x300));
                           arena<uint8_t>(0x41c1 + 0x200 * k)[0] = (uint8_t)(r.range(0, 2) == 0);
                       }
                       const int some = r.range(0, 3);
                       for (uint32_t k = 0; k < 4; k++) put(0x1438 + 0x90 * k, r.range(0, 3) < some ? ptr(0x800 + 0x80 * k) : 0);
                       for (uint32_t k = 0; k < 2; k++) put(0x1674 + 0x50 * k, r.range(0, 3) < some ? ptr(0xa00 + 0x80 * k) : 0);
                       for (uint32_t k = 0; k < 0x100; k++) arena<float>(0x700)[k] = r.real(-6, 6);
                       for (uint32_t k = 0; k < 3; k++) arena<float>(0x700 + 0x6c)[4 * k] = 0;
                       arena<float>(0x700 + 0x9c)[0] = 1;
                   },
                   [](void *fn) {
                       *(uint32_t *)0x12f537c = arena<uint32_t>(0x80)[0];
                       ((void(__fastcall *)(void *))fn)(arena<void>(0x1000));
                       return Result{};
                   }};
        h6_with(parts,
                {{0x560f80, (void *)h9q_shown}, {0x510d90, (void *)h9q_hanging}, {0x511130, (void *)&h6t<0x511130, U>}, {0x5113f0, (void *)&h6t<0x5113f0>}, {0x511470, (void *)&h6t<0x511470>}, {0x506360, (void *)&h6t<0x506360, U>}, {0x50a550, (void *)&h6t<0x50a550, U>}, {0x523a00, (void *)&h6t<0x523a00>}},
                {0x12f537c});
        quick(parts);

        // Box::MakeInside
        Test inside{0xaf8fb0,
                    [put](Rng &r) {
                        h6_fresh(r);
                        put(0x88, 0);
                        for (uint32_t k = 0; k < 6; k++) arena<float>(0x100)[k] = r.range(0, 7) ? r.real(-50, 50) : 0.0f;
                        h9q_table[2] = (void *)h9q_lock, h9q_table[3] = (void *)&h6t<4>;
                        h9p_shared_table[2] = (void *)h9p_lock, h9p_shared_table[3] = (void *)&h9p_note<4>;
                    },
                    [](void *fn) {
                        ((void(__stdcall *)(void *, void *, void *, void *))fn)(arena<void>(0x80 + 0x40), arena<void>(0x84 + 0x40), arena<void>(0x100), arena<void>(0x10c));
                        return Result{};
                    }};
        h6_with(inside, {{0xbec340, (void *)h9p_buffer}, {0xbffb60, (void *)h9q_indices}});
        quick(inside);

        // Outlined::DrawBox: the thing at 0x200 (what it is given is 0xb0 further on), what it takes up at 0x400
        Test box{0xb36ea0,
                 [put, ptr](Rng &r) {
                     h6_fresh(r);
                     put(0x270, ptr(0x400)), arena<uint8_t>(0x274)[0] = 1, put(0x4e4, ptr(0x600));
                     for (uint32_t k = 0; k < 16; k++) arena<float>(0x450)[k] = r.real(-3, 3);
                     for (uint32_t k = 0; k < 3; k++) arena<float>(0x608)[k] = r.real(0, 20);
                 },
                 [](void *fn) {
                     const uint32_t back = ((uint32_t(__thiscall *)(void *, void *, uint32_t))fn)(arena<void>(0x2b0), arena<void>(0x100), 0);
                     return Result{back};
                 }};
        h6_with(box, {{0x481560, (void *)h9q_lines}, {0x481620, (void *)h9q_line}, {0xbcdfc0, (void *)h6_alloc}, {0xbcf850, (void *)&h6_text<0xbcf850>}});
        quick(box);

        // Renderer::DrawList: the renderer at 0x8000, the list at 0x200 of up to four things (0x400), among two places seen from
        // (0x1000); the matrices at 0x800
        Test list{0xc8da50,
                  [put, ptr](Rng &r) {
                      h6_fresh(r);
                      for (uint32_t k = 0; k < 0x2100 / 4; k++) put(0x8000 + 4 * k, r.next());
                      put(0x8000, ptr(0x700)), put(0x700 + 0xb0, (uint32_t)(uintptr_t)(void *)h9q_effect);
                      for (uint32_t k = 0; k < 2; k++) put(0xa080 + 4 * k, r.range(0, 3) ? r.range(0, 0x40) : r.next());
                      put(0x80, r.range(0, 31));
                      uint32_t before = 0x200, thing = 0x400;
                      for (int n = r.range(0, 4); n > 0; n--, thing += 0x40) {
                          put(before, ptr(thing)), before = thing;
                          put(thing + 8, ptr(thing + 0x10)), put(thing + 0x1c, ptr(thing + 0x30));
                          put(thing + 0x30, (uint32_t)(uintptr_t)h9p_shared_table), put(thing + 0x34, r.range(1, 2) | r.next() << 16);
                          put(thing + 0x20, ptr(0x1000 + 0x200 * r.range(0, 1)));
                      }
                      put(before, ptr(0x3f0)), put(0x3f0, 0);
                      for (uint32_t k = 0; k < 0x20; k++) arena<float>(0x800)[k] = r.real(-8, 8);
                      for (uint32_t m = 0; m < 2; m++) {
                          for (uint32_t k = 0; k < 0x80; k++) arena<float>(0x1000 + 0x200 * m)[k] = r.real(-8, 8);
                          put(0x1000 + 0x200 * m, r.range(0, 1) ? 0 : r.range(1, 3));
                      }
                      h9p_shared_table[1] = (void *)&h9p_note<1>;
                  },
                  [](void *fn) {
                      ((void(__thiscall *)(void *, uint32_t, void *, void *, void *))fn)(arena<void>(0x8000), arena<uint32_t>(0x80)[0], arena<void>(0x800), arena<void>(0x840), arena<void>(0x200));
                      return Result{};
                  }};
        h6_with(list, {{0xc8ba70, (void *)h9p_draw}, {0xc73150, (void *)h9q_key}});
        quick(list);
    }
#endif
