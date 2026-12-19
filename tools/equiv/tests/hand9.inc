// Hand-written batch 9 (forever/src/rewrite/hand9.cpp), with hand6.inc's generic stand-ins (h6_*).
#if EQUIV_PART == 1
// the shape of a pose: a place holding the model's own shape (arena 0x200)
static void **__fastcall h9_pose_shape(void *keeper, void *, uint32_t pose) {
    dev_note(0x40c380, h6_at(keeper)), dev_note(0x40c380, pose);
    arena<void *>(0x1300)[0] = arena<void>(0x200);
    return arena<void *>(0x1300);
}
// points (three dwords and a fourth left alone) made up by a stand-in, and noted when handed one
static void h9_points(uint32_t *p, int n) {
    for (int k = 0; k < n; k++)
        for (int i = 0; i < 3; i++) p[4 * k + i] = dev_next();
}
template <uint32_t TAG> static void __fastcall h9_tile_corners(void *self, void *, uint32_t *out, uint32_t x, uint32_t y) {
    dev_note(TAG, h6_at(self)), dev_note(TAG, x), dev_note(TAG, y);
    h9_points(out, 4);
}
template <uint32_t TAG> static void __fastcall h9_middles(const uint32_t *corners, uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d, uint32_t *e) {
    for (int k = 0; k < 16; k++) dev_note(TAG, corners[k]);
    for (uint32_t *p : {a, b, c, d, e}) h9_points(p, 1);
}
static void __fastcall h9_quarter(uint32_t *out, uint32_t by, uint32_t quarter) {
    dev_note(0x727d30, by), dev_note(0x727d30, quarter);
    for (int k = 0; k < 8; k++) out[k] = dev_next();
}
// the split's edges: the one between two corners, either way round, or a new one (the game's table, as 0x466970 keeps it)
static int32_t __fastcall h9_edge(int32_t a, int32_t b) {
    int32_t *const e = (int32_t *)0x1106e90;
    int32_t &n = *(int32_t *)0x12dffe8;
    for (int32_t k = 0; k < n; k++)
        if ((e[4 * k] == a && e[4 * k + 1] == b) || (e[4 * k] == b && e[4 * k + 1] == a)) return k;
    e[4 * n] = a, e[4 * n + 1] = b;
    return n++;
}
static void __fastcall h9_crossing(uint32_t *out, uint32_t a, uint32_t b, uint32_t along) {
    dev_note(0x87a370, (uint32_t)(uintptr_t)out), dev_note(0x87a370, a), dev_note(0x87a370, b), dev_note(0x87a370, along);
    for (int k = 0; k < 9; k++) out[k] = dev_next();
}
// a place copied (four dwords), and the pool made bigger (its nodes moved to arena 0x8000)
static void __fastcall h9_place(uint32_t *to, void *, const uint32_t *from) {
    dev_note(0xbe7450, h6_at(to)), dev_note(0xbe7450, h6_at(from));
    for (int k = 0; k < 4; k++) to[k] = from[k];
}
static void __fastcall h9_pool_grow(uint32_t *pool, void *, uint32_t n) {
    dev_note(0x6930b0, (uint32_t)(uintptr_t)pool), dev_note(0x6930b0, n);
    memcpy(arena<void>(0x8000), (void *)(uintptr_t)pool[0], 0x40 * pool[1]);
    pool[0] = (uint32_t)(uintptr_t)arena<void>(0x8000), pool[1] = n;
}
static uint32_t __fastcall h9_glow(void *maker, void *, U picture, U a, U b, U c, U d, U e, U f, U g, U h, const uint32_t *middle, U i, U j, U k, U l, U m,
                                   U n, U o) {
    for (U v : {h6_at(maker), picture, a, b, c, d, e, f, g, h, middle[0], middle[1], middle[2], i, j, k, l, m, n, o}) dev_note(0x950e10, v);
    return dev_next();
}
// room made for a text: what was asked noted, and its header moved at times
static void __fastcall h9_text_room(uint32_t *holder, void *, uint32_t n) {
    dev_note(0xbd02b0, n);
    if (dev_next() % 4) return;
    void *to = arena<void>(holder[0] == (uint32_t)(uintptr_t)arena<void>(0x200) ? 0x220 : 0x200);
    memcpy(to, (void *)(uintptr_t)holder[0], 0x10);
    holder[0] = (uint32_t)(uintptr_t)to;
}
#else
    {
        // SceneryRenderer::AddInstance (four passes): the model at 0x100, its shape at 0x200 (up to 5 plain or still meshes and
        // up to 5 skinned of twelve at 0x800), the instance at 0x400, three groups at 0xA80 of two parts each (0x2000 on), the
        // parts' lists from 0x4000 on with 0 to 2 entries in already; the layers mostly shared, every blending and flag
        for (uint32_t which : {0x8a0b90u, 0x8a12e0u, 0x8a1de0u, 0x8a2660u}) {
            Test add{which,
                     [which](Rng &r) {
                         h6_fresh(r);
                         auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
                         auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                         const uint32_t level = r.range(0, 3), kind = r.range(0, 19);
                         put(0x60, level);
                         put(0x100, kind < 9 ? 3 : kind < 17 ? 0 : kind < 19 ? 4 : r.range(0, 1) ? 1 : 5);
                         put(0x108, A(0x200)), put(0x114, A(0x200));
                         const uint32_t plain = r.range(0, 5);
                         put(0x224, plain), put(0x244, plain), put(0x238, r.range(0, 5));
                         put(0x228, A(0x600)), put(0x248, A(0x600)), put(0x23c, A(0x640));
                         for (int i = 0; i < 5; i++) put(0x600 + 4 * i, A(0x800 + 0x20 * r.range(0, 11))), put(0x640 + 4 * i, A(0x800 + 0x20 * r.range(0, 11)));
                         static const uint32_t own[4] = {0x8000, 0x1000, 4, 0x9004};
                         for (int m = 0; m < 12; m++) {
                             put(0x800 + 0x20 * m, r.range(0, 4) ? 1u << r.range(0, 2) : 0x100);
                             put(0x80c + 0x20 * m, r.range(0, 3) ? r.range(0, 3) : r.next());
                             put(0x810 + 0x20 * m, (r.next() & ~0x9005u) | (r.range(0, 2) ? 0 : own[r.range(0, 3)]) | (r.range(0, 5) == 0));
                         }
                         const bool still = arena<uint32_t>(0x100)[0] == 0, pairs = which == 0x8a12e0 && still && (arena<uint32_t>(0x400)[0] & 0x20);
                         put(0x4e0, r.range(1, 7));
                         put(0x470 + 4 * level, r.next()), put(0x480 + 4 * level, A(0xa00)), put(0x4a0 + 4 * level, A(0xc00)), put(0x4c0 + 4 * level, A(0xc80));
                         for (uint32_t i = 0; i < 10; i++) {
                             const bool none = which == 0x8a0b90 && i < plain && r.range(0, 5) == 0;
                             put(0xa00 + 4 * i, none ? 0 : A(0xa80 + 0x80 * r.range(0, 2)));
                             const int32_t blending = i < 5 ? *(const int32_t *)(uintptr_t)(arena<uint32_t>(0x600)[i] + 0xc) : 0;
                             put(0xc00 + 4 * i, pairs && blending >= 2 ? A(0x1100 + 0x20 * r.range(0, 3)) : r.range(0, 1) ? r.range(0, 2) : -1);
                             put(0xc80 + 4 * i, r.range(0, 1));
                         }
                         for (int k = 0; k < 4; k++)
                             for (int j = 0; j < 2; j++)
                                 if (r.range(0, 2) == 0) put(0x1110 + 0x20 * k + 4 * j, 0);
                         static const uint32_t lists[9] = {0x24, 0x3c, 0x5c, 0x74, 0x94, 0xb4, 0xd4, 0xf4, 0x114};
                         for (int b = 0; b < 3; b++) {
                             const uint32_t group = 0xa80 + 0x80 * b;
                             put(group + 0x28, A(0x2000 + 0x400 * b)), put(group + 0x5c, A(0x16000 + 0x900 * b)), put(group + 0x68, r.range(0, 2));
                             put(group + 0x6c, A(0xa80 + 0x80 * ((b + 1) % 3)));
                             for (int g = 0; g < 2; g++) {
                                 const uint32_t part = 0x2000 + 0x400 * b + 0x130 * g, n = 2 * b + g;
                                 for (int k = 0; k < 0x4c; k++) put(part + 4 * k, r.next());
                                 for (int l = 0; l < 9; l++) put(part + lists[l], A(0x4000 + 0x480 * (9 * n + l))), put(part + lists[l] + 0xc, r.range(0, 2));
                                 put(part + 0x10, A(0x14000 + 0x100 * n));
                                 for (int s = 0; s < 3; s++) {
                                     const uint32_t ready = 0x14000 + 0x100 * n + 0x30 * s, room = 0x15000 + 0x200 * n + 0x80 * s;
                                     put(ready + 8, A(room)), put(ready + 0x1c, A(room + 0x40)), put(ready + 0x28, r.range(0, 2)), put(ready + 0x2c, r.next());
                                 }
                             }
                         }
                         put(0x4f4, A(0x1000)), put(0x1040, A(0x1400)), put(0x104c, r.range(0, 2));
                         if (r.range(0, 3) == 0) put(0x460, 0x7f800001u + r.range(0, 0x3fffff)), put(0x464, 0xff800001u);
                         put(0x1280, r.range(0, 9)), put(0x1290, r.range(0, 9));
                     },
                     [which](void *fn) {
                         const uint32_t keep = *(uint32_t *)0x10ffa14;
                         *(uint32_t *)0x10ffa14 = (uint32_t)(uintptr_t)arena<void>(0x1380);
                         void *const model = arena<void>(0x100), *const in = arena<void>(0x400);
                         const uint32_t level = arena<uint32_t>(0x60)[0], a = arena<uint32_t>(0x64)[0], b = arena<uint32_t>(0x64)[1];
                         if (which == 0x8a0b90)
                             ((void(__fastcall *)(void *, U, void *))fn)(model, level, in);
                         else if (which == 0x8a1de0)
                             ((void(__fastcall *)(void *, U, void *, U))fn)(model, level, in, a);
                         else if (which == 0x8a2660)
                             ((void(__fastcall *)(void *, U, void *, U, U, U, U, U))fn)(model, level, in, a, b, 1, 2, 3);
                         else
                             ((void(__fastcall *)(void *, U, void *, U, U, void *, void *, void *, void *))fn)(
                                 model, level, in, a, b, arena<void>(0x1200), arena<void>(0x1280), arena<void>(0x1240), arena<void>(0x1290));
                         *(uint32_t *)0x10ffa14 = keep;
                         return Result{0};
                     }};
            h6_with(add, {{0x40c3a0, (void *)&h6tv<0x40c3a0, U>}, {0x40c300, (void *)&h6tv<0x40c300, U>}, {0x40c380, (void *)&h9_pose_shape},
                          {0xbe7450, (void *)&h6t<0xbe7450, U>}});
            quick(add);
        }

        // Terrain::TileQuarter728120: every quarter (and one past), the terrain at 0x100 with its table at 0x200
        Test quarter{0x728120,
                     [](Rng &r) {
                         h6_fresh(r);
                         arena<uint32_t>(0x60)[2] = (r.next() & 0xffffff00u) | r.range(0, 4);
                         arena<uint32_t>(0x100)[0] = (uint32_t)(uintptr_t)arena<void>(0x200);
                         arena<uint32_t>(0x80)[0] = (uint32_t)(uintptr_t)arena<void>(0x2000);
                     },
                     [](void *fn) {
                         arena<uint32_t>(0x22c)[0] = (uint32_t)(uintptr_t)&h9_tile_corners<0x72002c>;
                         arena<uint32_t>(0x230)[0] = (uint32_t)(uintptr_t)&h9_tile_corners<0x720030>;
                         const uint32_t *A = arena<uint32_t>(0x60);
                         ((void(__fastcall *)(U, U, U, void *, void *))fn)(A[0], A[1], A[2], arena<void>(0x100), arena<void>(0x80));
                         return Result{0};
                     }};
        h6_with(quarter, {{0x727de0, (void *)&h9_middles<0x727de0>}, {0x727ea0, (void *)&h9_middles<0x727ea0>}, {0x727d30, (void *)&h9_quarter}});
        quick(quarter);

        // Mesh::Split87A7F0: up to 12 vertices at heights around the cut (some on it, any float or a NaN at times), up to 10
        // triangles of any of them
        Test split{0x87a7f0,
                   [](Rng &r) {
                       h6_fresh(r);
                       const int32_t vertices = r.range(1, 12), triangles = r.range(0, 10);
                       arena<int32_t>(0x118)[0] = vertices, arena<int32_t>(0x11c)[0] = 3 * triangles + (r.range(0, 5) ? 0 : r.range(1, 2));
                       arena<uint32_t>(0x120)[0] = (uint32_t)(uintptr_t)arena<void>(0x400), arena<uint32_t>(0x124)[0] = (uint32_t)(uintptr_t)arena<void>(0x700);
                       arena<float>(0x60)[0] = r.range(0, 9) ? (float)r.range(-3, 3) : r.any_float();
                       for (int k = 0; k < 12; k++) arena<float>(0x404 + 0x24 * k)[0] = r.range(0, 15) ? (float)r.range(-12, 12) / 3.0f : r.any_float();
                       for (int k = 0; k < 32; k++) arena<int32_t>(0x700)[k] = r.range(0, vertices - 1);
                   },
                   [](void *fn) {
                       ((void(__stdcall *)(void *, U, void *, void *))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0], arena<void>(0x140), arena<void>(0x144));
                       return Result{0};
                   }};
        h6_with(split, {{0x466970, (void *)h9_edge}, {0x87a370, (void *)h9_crossing}, {0xbcdfc0, (void *)h6_alloc}, {0xbcdfd0, (void *)h8_take_whole},
                        {0xcdf3c0, (void *)&h6tself<0xcdf3c0>}, {0xcdfed0, (void *)&h6tself<0xcdfed0>}}, {0x12dffe8});
        quick(split);

        // Line::Join4180E0: lines of up to 8 points with ids from a few (so ends meet at any of the four ways, or not at all)
        Test join{0x4180e0,
                  [](Rng &r) {
                      h6_fresh(r);
                      for (uint32_t at : {0x100u, 0x200u}) {
                          arena<int32_t>(at + 0xc)[0] = r.range(at == 0x100 ? 1 : -1, 8);
                          arena<uint32_t>(at + 0x10)[0] = (uint32_t)(uintptr_t)arena<void>(at * 4), arena<uint32_t>(at + 0x18)[0] = (uint32_t)(uintptr_t)arena<void>(at * 4 + 0x110);
                          for (int k = 0; k < 4; k++) arena<int32_t>(at + 0x38)[k] = r.range(-20, 20);
                          for (int k = 0; k < 8; k++) arena<uint32_t>(at * 4)[k] = r.range(0, 4);
                      }
                  },
                  [](void *fn) { return Result{((U(__thiscall *)(void *, const void *))fn)(arena<void>(0x100), arena<void>(0x200)) & 0xff}; }};
        h6_with(join, {{0x418090, (void *)&h6t<0x418090, U>}, {0x417010, (void *)&h6t<0x417010, U>}});
        quick(join);

        // Save::WriteGrid946800: up to 4 rows of up to 6 cells, some places empty, some counts none
        Test grid{0x946800,
                  [](Rng &r) {
                      h6_fresh(r);
                      auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                      const uint32_t offset = 4 * r.range(0, 3);
                      arena<uint32_t>(0x60)[0] = offset, arena<uint32_t>(0x100)[0] = A(0x180), arena<uint32_t>(0x128)[0] = A(0x400);
                      auto table = [&](uint32_t at, uint32_t items, int most) {
                          uint32_t *t = arena<uint32_t>(at);
                          t[0] = A(items), t[1] = r.range(0, 6), t[4] = r.range(0, 5) ? r.range(0, 3) : t[1];
                          t[6] = r.range(0, 3), t[7] = t[6] + r.range(0, most);
                      };
                      table(0x400 + offset + 0x64, 0x600, 4);
                      for (int k = 0; k < 8; k++) arena<uint32_t>(0x600)[k] = r.range(0, 3) ? A(0x700 + 0x40 * r.range(0, 3)) : 0;
                      for (int row = 0; row < 4; row++) {
                          table(0x700 + 0x40 * row, 0x900 + 0x40 * row, 6);
                          for (int k = 0; k < 10; k++) arena<uint32_t>(0x900 + 0x40 * row)[k] = r.range(0, 3) ? A(0xb00 + 0x20 * r.range(0, 7)) : 0;
                      }
                      for (int k = 0; k < 8; k++) arena<uint32_t>(0xb00 + 0x20 * k)[0] = A(0xd00 + 4 * r.range(0, 15));
                  },
                  [](void *fn) {
                      arena<uint32_t>(0x188)[0] = (uint32_t)(uintptr_t)&h6tv<0x946802, U>;
                      ((void(__thiscall *)(void *, U, void *))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0], arena<void>(0x200));
                      return Result{0};
                  }};
        h6_with(grid, {{0xbe4060, (void *)&h8_save_write}});
        quick(grid);

        // Pool::Flush694C10: 1 to 5 states, 5 nodes of which up to 5 free (so more are made at times), the waiting list empty or
        // ending at any of them
        Test flush{0x694c10,
                   [](Rng &r) {
                       h6_fresh(r);
                       uint32_t *const g = arena<uint32_t>(0x60);
                       const int free = r.range(0, 5);
                       g[0] = r.range(1, 5), g[1] = free ? 0xabcd0000u : 0xabcdffffu, g[2] = r.range(0, 1) ? 0xffffffffu : (uint32_t)r.range(0, 4) << 16 | r.range(0, 4);
                       for (int k = 0; k < 5; k++) {
                           if (r.range(0, 3) == 0) arena<uint32_t>(0x430 + 0x40 * k)[0] = 0;
                           arena<uint16_t>(0x1014 + 0x40 * k)[0] = (uint16_t)k, arena<uint16_t>(0x1016 + 0x40 * k)[0] = (uint16_t)(k + 1 < free ? k + 1 : 0xffff);
                       }
                   },
                   [](void *fn) {
                       const uint32_t *g = arena<uint32_t>(0x60);
                       *(void **)0x12f8614 = arena<void>(0x400), *(uint32_t *)0x12f861c = g[0], *(void **)0x12f84cc = arena<void>(0x1000);
                       *(uint32_t *)0x12f84d0 = 5, *(uint32_t *)0x10eedb4 = g[1], *(uint32_t *)0x10eedcc = g[2];
                       U sum = ((U(__cdecl *)())fn)();
                       for (uint32_t at : {0x12f861cu, 0x12f84ccu, 0x12f84d0u, 0x10eedb4u, 0x10eedccu}) sum = sum * 31 + *(uint32_t *)(uintptr_t)at;
                       return Result{sum};
                   }};
        h6_with(flush, {{0xbe7450, (void *)h9_place}, {0x6930b0, (void *)h9_pool_grow}}, {0x12f8614, 0x12f861c, 0x12f84cc, 0x12f84d0, 0x10eedb4, 0x10eedcc});
        quick(flush);

        // Fireworks::MakeShells2: every kind and some past; the kind, maker and places in eax, edi and esi
        Test glows{0x85fd90,
                   [](Rng &r) {
                       h6_fresh(r);
                       arena<uint32_t>(0x60)[0] = r.range(0, 4) ? r.range(0, 3) : r.next();
                   },
                   [](void *fn) {
                       U kind = arena<uint32_t>(0x60)[0];
                       __asm__ volatile("calll *%%ebx" : "+a"(kind) : "b"(fn), "D"(arena<void>(0x100)), "S"(arena<void>(0x200)) : "ecx", "edx", "memory", "cc");
                       return Result{0};
                   }};
        h6_with(glows, {{0x950e10, (void *)h9_glow}});
        quick(glows);

        // DataExport::WriteArrays: up to 4 declared values of any type and 6 written of the three, single or lists of up to 6 (0 too),
        // the data random but for the lists' lengths; names of up to 10 letters, at times with a 0 inside
        Test arrays{0xc44720,
                    [](Rng &r) {
                        h6_fresh(r);
                        auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                        static const uint8_t types[3] = {2, 0x1d, 0x25};
                        uint32_t *self = arena<uint32_t>(0x100);
                        const uint32_t declared = r.range(0, 4), count = r.range(0, 6);
                        self[0] = A(0x300), self[1] = A(0x340), self[2] = A(0x380), self[3] = A(0x3c0), self[4] = count, self[5] = declared;
                        uint8_t *const data = arena<uint8_t>(0x800);
                        uint32_t bit = 0;
                        for (uint32_t k = 0; k < 12; k++) {
                            const uint32_t text = 0x400 + 0x20 * k, n = r.range(0, 10);
                            arena<uint32_t>(0x380)[k < 6 ? k : 16 + k - 6] = A(text);
                            arena<uint32_t>(text)[1] = n, arena<uint32_t>(text)[3] = A(text + 0x10);
                            for (uint32_t c = 0; c < n; c++) arena<char>(text + 0x10)[c] = r.range(0, 30) ? (char)('a' + r.range(0, 25)) : 0;
                        }
                        for (uint32_t k = 0; k < declared; k++) {
                            const int how = r.range(0, 3);
                            arena<uint16_t>(0x340)[k] = (uint16_t)(r.range(0, 0x24) | (how == 0 ? 0 : how == 1 ? r.range(2, 0x7f) : how == 2 ? 1 : r.range(0x80, 0xff)) << 8);
                            if (how == 2) data[bit >> 3] = (uint8_t)(r.range(0, 3) ? r.next() : 0), bit += 8;
                        }
                        for (uint32_t k = 0; k < count; k++) {
                            const uint8_t type = types[r.range(0, 2)];
                            const uint32_t size = type == 2 ? 1 : type == 0x1d ? 32 : 8, head = size == 32 ? 32 : 8, most = r.range(1, 6);
                            const bool list = r.range(0, 1);
                            arena<uint16_t>(0x300)[k] = (uint16_t)(type | (list ? 0x7f + most : r.range(0, 0x7f)) << 8);
                            const uint32_t to = list ? head : size;
                            bit = (bit + to - 1) & ~(to - 1);
                            if (list) {
                                const uint32_t n = r.range(0, (int)most);
                                if (head == 32) ((uint32_t *)data)[bit >> 5] = n; else data[bit >> 3] = (uint8_t)n;
                                bit += head + most * size;
                            } else {
                                bit += size;
                            }
                        }
                        arena<uint32_t>(0x60)[0] = A(0x200), arena<uint32_t>(0x200)[1] = r.range(0, 9), arena<uint32_t>(0x200)[3] = A(0x4000);
                    },
                    [](void *fn) {
                        ((void(__thiscall *)(void *, void *, const void *))fn)(arena<void>(0x100), arena<void>(0x60), arena<void>(0x800));
                        return Result{0};
                    }};
        h6_with(arrays, {{0xbd02b0, (void *)h9_text_room}});
        quick(arrays);
    }
#endif
