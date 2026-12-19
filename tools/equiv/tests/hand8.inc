// Hand-written batch 8 (forever/src/rewrite/hand8.cpp), with hand6.inc's generic stand-ins (h6_*).
#if EQUIV_PART == 1
// a stand-in for the settings list's sizing (0x518790): 13 settings, each name a shared text (count 1 or 2), noted
static void __fastcall h8_settings_list(uint32_t *list, void *, uint32_t n) {
    dev_note(0x518790, n);
    uint32_t *e = (uint32_t *)dev_take(0xd0);
    for (int k = 0; k < 13; k++) {
        e[4 * k] = (uint32_t)(uintptr_t)h6_block();
        for (int j = 1; j < 4; j++) e[4 * k + j] = dev_next();
    }
    list[0] = (uint32_t)(uintptr_t)e, list[1] = n;
}
// stand-ins for the game's language name (0x453630: a shared text, count 1 or 2, in the holder) and for comparing two
// texts' holders (0xBCE970: their marks noted; the same about one time in eight)
static void *__fastcall h8_language(void **holder) {
    dev_note(0x453630, 0);
    *holder = h6_block();
    return holder;
}
static int32_t __fastcall h8_compare(void *a, void *, void *b) {
    dev_note(0xbce970, h6_held(a)), dev_note(0xbce970, h6_held(b));
    return dev_next() % 8 == 0 ? 0 : (int32_t)(dev_next() | 1);
}
// a visitor of ride setting combinations: notes all ten, and stops about one time in 64
static int32_t __fastcall h8_visit(void *self, void *, const int32_t *settings) {
    dev_note(0x5d1840, h6_at(self));
    for (int f = 0; f < 10; f++) dev_note(0x5d1841, (uint32_t)settings[f]);
    return dev_next() % 64 != 0;
}
// a stand-in for SaveWriter::Write (0xBE4060): notes the stream and every byte written
// the line drawer: notes both points whole (four dwords each) and the colours
static void __fastcall h8_line(void *self, void *, const uint32_t *a, const uint32_t *b, uint32_t c1, uint32_t c2) {
    dev_note(0x481620, h6_v((uint32_t)(uintptr_t)self));
    for (int k = 0; k < 4; k++) dev_note(0x481620, a[k]);
    for (int k = 0; k < 4; k++) dev_note(0x481620, b[k]);
    dev_note(0x481620, c1), dev_note(0x481620, c2);
}
// a handle for an object: the one at arena 0x1E0 (its list head at 0x1C0), its count one up
static void *__fastcall h8_handle_for(void *object) {
    dev_note(0x805700, (uint32_t)(uintptr_t)object);
    arena<uint32_t>(0x1e8)[0]++;
    return arena<void>(0x1e0);
}
// a list resized to n: notes it, and sometimes moves it to a fresh block (0x30 bytes an entry)
static void __fastcall h8_resize(uint32_t *list, void *, int32_t n) {
    dev_note(0x9e17e0, h6_v((uint32_t)(uintptr_t)list)), dev_note(0x9e17e0, (uint32_t)n);
    if (dev_next() & 1) list[0] = (uint32_t)(uintptr_t)arena<void>(0x3000);
    list[1] = (uint32_t)n;
}
static void *__cdecl h8_handle_null() {
    dev_note(0x805750, 0);
    arena<uint32_t>(0x1e8)[0] += 0x100;
    return arena<void>(0x1e0);
}
// the device step told on or off: only cl is set (the rest of ecx and edx are left over)
static void __fastcall h8_stream_step(uint32_t c) { dev_note(0xc55190, c & 0xff); }
static void __fastcall h8_save_write(void *s, void *, const uint8_t *p, uint32_t n) {
    dev_note(0xbe4060, h6_at(s)), dev_note(0xbe4060, n);
    for (uint32_t i = 0; i < n && i < 0x100; i++) dev_note(0xbe4061, p[i]);
}
// memory of any size, whole (the shared dev_take moves on by 0x100 at most)
static void *__cdecl h8_take_whole(uint32_t size) {
    dev_note(0xbcdfd0, size);
    void *p = arena<void>(arena<uint32_t>(0x2c)[0]);
    arena<uint32_t>(0x2c)[0] += (size + 15) & ~15u;
    return p;
}
#else
    {
        Test camera{0x5189a0,
                    [](Rng &r) {
                        h6_fresh(r);
                        for (int k = 0; k < 13; k++) arena<uint32_t>(0x60)[k] = r.next();
                    },
                    [](void *fn) { return Result{h6_at(((void *(__thiscall *)(void *, const void *))fn)(arena<void>(0x100), arena<void>(0x60)))}; }};
        camera.data = false;
        h6_with(camera, h6_plus(h6_texts(), std::pair<uint32_t, void *>{0xbcf850, (void *)&h6_text<0xbcf850>},
                                std::pair<uint32_t, void *>{0x518790, (void *)&h8_settings_list}));
        quick(camera);

        // VertexDeclaration::CopyBDDC00: up to 10 values of any kind (2-39), from places off any of 4 bases (moved by the
        // second kind byte, the pointer case included), into registers; the data random with signalling NaNs among it
        Test vdecl{0xbddc00,
                   [](Rng &r) {
                       h6_fresh(r);
                       auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
                       auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                       for (int i = 0; i < 0x800; i++) {
                           const int k = r.range(0, 7);
                           arena<uint32_t>(0x4000)[i] = k == 0 ? 0x7f800000u | r.range(1, 0x3fffff) | (r.next() & 0x80000000u) : k == 1 ? r.range(0, 1) : r.next();
                       }
                       const uint16_t which = (uint16_t)r.range(0, 3);
                       put(0x108, A(0x200)), arena<uint16_t>(0x10c)[0] = which;
                       put(0x1b8, A(0x1c0));
                       for (int d = 0; d < 4; d++) put(0x1c0 + 4 * d, A(0x300 + 0x10 * d)), put(0x304 + 0x10 * d, A(0x400 + 0x40 * d));
                       for (int b = 0; b < 5; b++) put(0x1e0 + 4 * b, A(0x4000 + 0x400 * b));
                       const uint32_t n = r.range(0, 10);
                       put(0x144, n), put(0x148, A(0x500));
                       for (uint32_t i = 0; i < 0x20; i++) {
                           const uint16_t place = (uint16_t)(r.range(0, 3) << 14 | r.range(0, 0x100) * 4);
                           arena<uint16_t>(0x200)[i] = place;
                           uint8_t *kind = arena<uint8_t>(0x400 + 0x40 * which) + 2 * i;
                           kind[0] = (uint8_t)(r.range(0, 9) ? r.range(2, 39) : r.next());
                           const int moved = r.range(0, 5);
                           kind[1] = moved == 0 ? (uint8_t)r.range(1, 0x7f) : moved == 1 ? (uint8_t)r.range(0x80, 0xff) : 0;
                       }
                       // a moved-by-pointer value's pointer (4 bytes into its place) leads into the data
                       for (uint32_t i = 0; i < 0x20; i++) {
                           const uint16_t place = arena<uint16_t>(0x200)[i];
                           const uint8_t *kind = arena<uint8_t>(0x400 + 0x40 * which) + 2 * i;
                           if (kind[1] && kind[1] <= 0x7f) put(0x4000 + 0x400 * ((place >> 14) + 1) + (place & 0x3fff) + 4, A(0x4000 + 4 * r.range(0, 0x100)));
                       }
                       for (uint32_t i = 0; i < n; i++) {
                           uint16_t *item = arena<uint16_t>(0x500 + 8 * i);
                           item[0] = (uint16_t)r.range(0, 0x1f), item[1] = (uint16_t)r.range(0, 3), item[2] = (uint16_t)r.range(0, 40), item[3] = (uint16_t)r.range(0, 5);
                       }
                   },
                   [](void *fn) {
                       ((void(__thiscall *)(void *, const void *, const void *, const void *, void *))fn)(arena<void>(0x100), arena<void>(0x180), arena<void>(0x140),
                                                                                                         arena<void>(0x1e0), arena<void>(0x3000));
                       return Result{0};
                   }};
        vdecl.data = false;
        quick(vdecl);

        Test order{0xb393e0, [](Rng &r) { h6_fresh(r); },
                   [](void *fn) { return Result{h6_at(((void *(__fastcall *)(void *, void *, void *))fn)(nullptr, nullptr, arena<void>(0x100)))}; }};
        order.data = false;
        h6_with(order, h6_plus(h6_texts(), std::pair<uint32_t, void *>{0xbcf850, (void *)&h6_text<0xbcf850>},
                               std::pair<uint32_t, void *>{0x453630, (void *)&h8_language}, std::pair<uint32_t, void *>{0xbce970, (void *)&h8_compare}));
        quick(order);

        // VertexDeclaration::FillBDE860: both lists of kinds (the second only of the kinds it gets past: bools, bytes,
        // dwords, in runs), single values and lists of -2 to 6 more, out's place at any byte
        Test fill{0xbde860,
                  [](Rng &r) {
                      h6_fresh(r);
                      auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
                      auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                      for (int i = 0; i < 0x800; i++) arena<uint32_t>(0x4000)[i] = r.range(0, 2) ? r.range(0, 1) : r.next() >> r.range(0, 31);
                      const uint16_t which = (uint16_t)r.range(0, 3);
                      put(0x104, A(0x200)), put(0x108, A(0x280)), arena<uint16_t>(0x10c)[0] = which, put(0x110, r.next());
                      put(0x1b8, A(0x1c0));
                      for (int d = 0; d < 4; d++) put(0x1c0 + 4 * d, A(0x300 + 0x20 * d));
                      for (int b = 0; b < 5; b++) put(0x1e0 + 4 * b, A(0x4000 + 0x400 * b));
                      const uint32_t at = 0x300 + 0x20 * which;
                      put(at, A(0x600)), put(at + 4, A(0x700)), put(at + 0x10, r.range(0, 24)), put(at + 0x14, r.range(0, 24)), put(at + 0x18, r.next());
                      const uint8_t kinds[3] = {2, 0x25, 0x1d};
                      uint8_t run = kinds[r.range(0, 2)];
                      for (uint32_t i = 0; i < 24; i++) {
                          if (r.range(0, 2) == 0) run = kinds[r.range(0, 2)];
                          const uint32_t b = r.range(0, 3), off = 8 * i + 0x100;
                          arena<uint16_t>(0x200)[i] = (uint16_t)(b << 14 | off);
                          arena<uint16_t>(0x280)[i] = (uint16_t)(r.range(0, 3) << 14 | r.range(0, 0x80) * 4);
                          const bool list = r.range(0, 3) == 0;
                          arena<uint8_t>(0x600)[2 * i] = run, arena<uint8_t>(0x600)[2 * i + 1] = list ? (uint8_t)r.range(1, 255) : 0;
                          arena<uint8_t>(0x700)[2 * i] = (uint8_t)r.next(), arena<uint8_t>(0x700)[2 * i + 1] = (uint8_t)(r.range(0, 1) ? 1 : r.next());
                          if (list) put(0x4000 + 0x400 * (b + 1) + off, r.range(-2, 6)), put(0x4000 + 0x400 * (b + 1) + off + 4, A(0x4000 + 4 * r.range(0, 0x200)));
                      }
                      put(0x150, A(0x3000)), arena<uint16_t>(0x14e)[0] = (uint16_t)r.range(0, 0x40), arena<uint32_t>(0x140)[0] = r.next();
                  },
                  [](void *fn) {
                      return Result{h6_at(((void *(__thiscall *)(void *, const void *, const void *, void *))fn)(arena<void>(0x100), arena<void>(0x180), arena<void>(0x1e0),
                                                                                                             arena<void>(0x140)))};
                  }};
        fill.data = false;
        quick(fill);

        // Ride::Range5D1840: a few settings ranged (each bit one time in four), the others any value or a small one
        Test range{0x5d1840,
                   [](Rng &r) {
                       h6_fresh(r);
                       for (int f = 0; f < 10; f++) arena<int32_t>(0x100)[f] = r.range(0, 3) ? r.range(-1, 7) : (int32_t)r.next();
                       uint32_t mask = r.next() & 0xfffffc00u;
                       for (int f = 0; f < 10; f++) mask |= (uint32_t)(r.range(0, 3) == 0) << f;
                       arena<uint32_t>(0x60)[0] = mask;
                       arena<uint32_t>(0x200)[0] = (uint32_t)(uintptr_t)arena<void>(0x210), arena<uint32_t>(0x210)[0] = (uint32_t)(uintptr_t)&h8_visit;
                   },
                   [](void *fn) {
                       ((void(__thiscall *)(void *, uint32_t, void *))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0], arena<void>(0x200));
                       return Result{0};
                   }};
        range.data = false;
        quick(range);

        // Save::Write470560 and Save::Write7C14D0: the save stream at 0x180 (its checksum words random), the record or list
        // random (a list of -2 to 20 entries)
        Test save6{0x470560,
                   [](Rng &r) {
                       h6_fresh(r);
                       arena<uint32_t>(0x104)[0] = (uint32_t)(uintptr_t)arena<void>(0x180);
                   },
                   [](void *fn) {
                       ((void(__thiscall *)(void *, void *))fn)(arena<void>(0x100), arena<void>(0x200));
                       return Result{0};
                   }};
        Test points{0x7c14d0,
                    [](Rng &r) {
                        h6_fresh(r);
                        for (int i = 0; i < 0x200; i++) arena<uint32_t>(0x2000)[i] = r.next();
                        const uint32_t offset = r.range(0, 0x40) * 4;
                        arena<uint32_t>(0x60)[0] = offset;
                        arena<uint32_t>(0x128)[0] = (uint32_t)(uintptr_t)arena<void>(0x800);
                        arena<uint32_t>(0x800 + offset)[0] = (uint32_t)(uintptr_t)arena<void>(0x2000);
                        arena<int16_t>(0x806 + offset)[0] = (int16_t)(r.range(0, 5) ? r.range(0, 20) : r.range(-2, 0));
                    },
                    [](void *fn) {
                        ((void(__thiscall *)(void *, uint32_t, void *))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0], arena<void>(0x180));
                        return Result{0};
                    }};

        // Grid::Refresh7036E0: a grid up to 200 square (so no 256-row span), rectangles partly or wholly off it, some layers
        Test refresh{0x7036e0,
                     [](Rng &r) {
                         h6_fresh(r);
                         for (int i = 0; i < 0x400; i++) arena<uint32_t>(0x2000)[i] = r.next();
                         arena<int32_t>(0x16c)[0] = r.range(0, 200), arena<int32_t>(0x170)[0] = r.range(0, 200);
                         for (int k = 0; k < 4; k++) arena<int32_t>(0x184)[k] = r.range(0, 3) ? r.range(-10, 210) : (int32_t)r.next();
                         for (int k = 0; k < 4; k++) arena<uint32_t>(0x198)[k] = r.range(0, 3) ? (uint32_t)(uintptr_t)arena<void>(0x2000 + 0x300 * k) : 0;
                         for (int k = 0; k < 4; k++) arena<int32_t>(0x60)[k] = r.range(-20, 220);
                     },
                     [](void *fn) {
                         const int32_t *A = arena<int32_t>(0x60);
                         ((void(__thiscall *)(void *, int32_t, int32_t, int32_t, int32_t))fn)(arena<void>(0x100), A[0], A[1], A[2], A[3]);
                         return Result{0};
                     }};
        refresh.data = false;
        quick(refresh);

        // Entries::SortB782A0: up to 30 entries with keys from a few values (ties), any float or a NaN at times
        Test sift{0xb782a0,
                  [](Rng &r) {
                      h6_fresh(r);
                      for (int i = 0; i < 0x380; i++) arena<uint32_t>(0x2000)[i] = r.next();
                      const int32_t n = r.range(0, 30);
                      for (int32_t k = 0; k < n; k++) {
                          const int pick = r.range(0, 9);
                          const float key = pick < 6 ? (float)r.range(0, 8) : pick < 9 ? r.any_float() : 0.0f / 0.0f;
                          *(float *)(arena<uint8_t>(0x2000) + 0x70 * k + 8) = key;
                      }
                      arena<uint32_t>(0x100)[0] = (uint32_t)(uintptr_t)arena<void>(0x2000);
                      arena<int32_t>(0x60)[0] = n ? r.range(0, n - 1) : 0, arena<int32_t>(0x60)[1] = n;
                  },
                  [](void *fn) {
                      ((void(__thiscall *)(void *, int32_t, int32_t, uint32_t))fn)(arena<void>(0x100), arena<int32_t>(0x60)[0], arena<int32_t>(0x60)[1], 0);
                      return Result{0};
                  }};
        sift.data = false;
        quick(sift);

        // Record::Make933570: the record at 0x400, its owner's held object at 0x180 and list head at 0x1C0; memory short at
        // times
        Test record{0x933570,
                    [](Rng &r) {
                        h6_fresh(r);
                        for (int i = 0; i < 0xa4; i++) arena<uint32_t>(0x400)[i] = r.next();
                        arena<uint32_t>(0x104)[0] = (uint32_t)(uintptr_t)arena<void>(0x180);
                        arena<uint32_t>(0x1a0)[0] = (uint32_t)(uintptr_t)arena<void>(0x1c0);
                        arena<uint32_t>(0x1c0)[0] = (uint32_t)(uintptr_t)arena<void>(r.range(0, 1) ? 0x1d0 : 0x1c0);
                    },
                    [](void *fn) { return Result{h6_at(((void *(__thiscall *)(void *, const void *))fn)(arena<void>(0x400), arena<void>(0x100)))}; }};
        record.data = false;
        h6_with(record, {{0xbcdfc0, (void *)h6_alloc_some}, {0x92ed10, (void *)&h6t<0x92ed10>}});
        quick(record);

        Test format{0xc31770,
                    [](Rng &r) {
                        h6_fresh(r);
                        arena<uint32_t>(0x60)[0] = r.range(0, 3) ? r.next() & 0x3ffff : r.next(), arena<uint32_t>(0x60)[1] = r.next();
                    },
                    [](void *fn) {
                        return Result{h6_at(((void *(__thiscall *)(void *, uint32_t, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[1], arena<uint32_t>(0x60)[0]))};
                    }};
        format.data = false;
        quick(format);

        // Shapes::SetCount97B040: up to 4 shapes (some not in use), counts up to 12, the new count anything from -2 to 14;
        // each list a block of the arena with its points marked, the lists' memory from the stand-in (0x40 bytes each)
        Test shape_count{0x97b040,
                         [](Rng &r) {
                             h6_fresh(r);
                             const int32_t shapes = r.range(0, 4), count = r.range(0, 12);
                             arena<int32_t>(0x148)[0] = count, arena<int32_t>(0x150)[0] = shapes;
                             arena<uint32_t>(0x14c)[0] = (uint32_t)(uintptr_t)arena<void>(0x6000);
                             for (int32_t s = 0; s < shapes; s++) {
                                 uint32_t *shape = arena<uint32_t>(0x6000 + 0x58 * s);
                                 for (int k = 0; k < 0x16; k++) shape[k] = r.next();
                                 shape[0] = r.range(0, 3) ? r.range(1, 5) : (uint32_t)-r.range(0, 2);
                                 for (int k = 0; k < 5; k++) {
                                     uint32_t *list = arena<uint32_t>(0x6400 + 0x140 * s + 0x40 * k);
                                     for (int i = 0; i < 16; i++) list[i] = r.next();
                                     shape[4 + k] = (uint32_t)(uintptr_t)list;
                                 }
                             }
                             arena<int32_t>(0x60)[0] = r.range(0, 5) ? r.range(-2, 14) : count;
                         },
                         [](void *fn) {
                             ((void(__thiscall *)(void *, int32_t))fn)(arena<void>(0x100), arena<int32_t>(0x60)[0]);
                             return Result{0};
                         }};
        shape_count.data = false;
        h6_with(shape_count, {{0xbcdfd0, (void *)&h6c<0xbcdfd0, U>}, {0xbce010, (void *)cheat_free}});
        quick(shape_count);

        // Mesh::FillC31C70: vertices from a random layout at 0x2000 to another at 0x8000 (up to 8 of up to 0xC0 bytes)
        Test mesh_fill{0xc31c70,
                       [](Rng &r) {
                           h6_fresh(r);
                           for (int i = 0; i < 0x600; i++) arena<uint32_t>(0x2000)[i] = r.next();
                           auto flags = [&r] { return (r.next() & 0x3ffff & ~0xe000u) | (r.range(0, 5) << 12); };
                           arena<uint32_t>(0x60)[0] = flags(), arena<uint32_t>(0x60)[1] = flags();
                           arena<int32_t>(0x60)[2] = r.range(-1, 8);
                       },
                       [](void *fn) {
                           const uint32_t *A = arena<uint32_t>(0x60);
                           const uint32_t to = (uint32_t)(uintptr_t)arena<void>(0x8000), from = (uint32_t)(uintptr_t)arena<void>(0x2000);
                           ((void(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, int32_t))fn)(to, A[0], from, A[1], (int32_t)A[2]);
                           return Result{0};
                       }};
        mesh_fill.data = false;
        quick(mesh_fill);

        Test box{0x481910,
                 [](Rng &r) {
                     h6_fresh(r);
                     arena<uint32_t>(0x60)[0] = r.next();
                 },
                 [](void *fn) {
                     ((void(__thiscall *)(void *, const void *, const void *, uint32_t))fn)(arena<void>(0x100), arena<void>(0x200), arena<void>(0x220),
                                                                                             arena<uint32_t>(0x60)[0]);
                     return Result{0};
                 }};
        box.data = false;
        h6_with(box, {{0x481620, (void *)h8_line}});
        quick(box);

        // Record::Init516CE0: the record at 0x400; the handle's list empty or holding one
        Test record_init{0x516ce0,
                         [](Rng &r) {
                             h6_fresh(r);
                             for (int i = 0; i < 0x60; i++) arena<uint32_t>(0x400)[i] = r.next();
                             arena<uint32_t>(0x200)[0] = (uint32_t)(uintptr_t)arena<void>(0x1c0);
                             arena<uint32_t>(0x1c0)[0] = (uint32_t)(uintptr_t)arena<void>(r.range(0, 1) ? 0x1d0 : 0x1c0);
                         },
                         [](void *fn) { return Result{h6_at(((void *(__thiscall *)(void *))fn)(arena<void>(0x400)))}; }};
        record_init.data = false;
        h6_with(record_init, {{0x805700, (void *)h8_handle_for}});
        quick(record_init);

        // SceneryModel::Setup / Setup2: the model at 0x400, its arguments from 0x60 (points and placement in the arena), the
        // world's setting through 0x1106E38 (pointed at the arena for the call)
        for (uint32_t which : {0x86d5e0u, 0x86d3a0u}) {
            Test scenery{which,
                         [](Rng &r) {
                             h6_fresh(r);
                             for (int i = 0; i < 0x70; i++) arena<uint32_t>(0x400)[i] = r.next();
                             for (int i = 0; i < 12; i++) arena<uint32_t>(0x60)[i] = r.next();
                             arena<uint32_t>(0x60)[3] = (uint32_t)r.range(0, 2) * (r.next() | 1), arena<uint32_t>(0x60)[5] = r.range(0, 1) ? 0 : r.next();
                         },
                         [which](void *fn) {
                             const uint32_t keep = *(uint32_t *)0x1106e38;
                             *(uint32_t *)0x1106e38 = (uint32_t)(uintptr_t)arena<void>(0x1000);
                             const uint32_t *A = arena<uint32_t>(0x60);
                             void *got;
                             if (which == 0x86d5e0)
                                 got = ((void *(__thiscall *)(void *, U, U, const void *, U, const void *, const void *, U, U, U, U, U))fn)(
                                     arena<void>(0x400), A[0], A[1], arena<void>(0x1800), A[2], arena<void>(0x1840), arena<void>(0x1850), A[3], A[4], A[5],
                                     A[6], A[7]);
                             else
                                 got = ((void *(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(arena<void>(0x400), A[0], A[1], A[3], A[4], A[5], A[6], A[7]);
                             *(uint32_t *)0x1106e38 = keep;
                             return Result{h6_at(got)};
                         }};
            scenery.data = false;
            h6_with(scenery, {{0x86a430, (void *)&h6t<0x86a430, U>}});
            quick(scenery);
        }

        // Window::ModeA63950: modes 0 to 5, the flag +0x1F8 set or not; the part at +0xC with a table whose sixth function is
        // a stand-in (what it gives comes back)
        Test window_mode{0xa63950,
                         [](Rng &r) {
                             h6_fresh(r);
                             for (int i = 0; i < 0x98; i++) arena<uint32_t>(0x400)[i] = r.next();
                             arena<uint32_t>(0x5fc)[0] = r.range(0, 5);
                             arena<uint8_t>(0x5f8)[0] = r.range(0, 1) ? 0 : 1 + r.range(0, 9);
                             arena<uint32_t>(0x40c)[0] = (uint32_t)(uintptr_t)arena<void>(0x300);
                         },
                         [](void *fn) {
                             arena<uint32_t>(0x300)[5] = (uint32_t)(uintptr_t)&h6tv<0xa63951>;
                             return Result{((uint32_t(__thiscall *)(void *))fn)(arena<void>(0x400))};
                         }};
        window_mode.data = false;
        quick(window_mode);

        // List::Copy9E1C50: up to 9 entries; the resize a stand-in that hands out a fresh block of the arena (or keeps it)
        Test list_copy{0x9e1c50,
                       [](Rng &r) {
                           h6_fresh(r);
                           for (int i = 0; i < 0x400; i++) arena<uint32_t>(0x2000)[i] = r.next();
                           arena<int32_t>(0x218)[0] = r.range(-1, 9);
                           arena<uint32_t>(0x214)[0] = (uint32_t)(uintptr_t)arena<void>(0x2000);
                           arena<uint32_t>(0x114)[0] = (uint32_t)(uintptr_t)arena<void>(0x2800);
                       },
                       [](void *fn) {
                           ((void(__thiscall *)(void *, const void *))fn)(arena<void>(0x100), arena<void>(0x200));
                           return Result{0};
                       }};
        list_copy.data = false;
        h6_with(list_copy, {{0x9e17e0, (void *)h8_resize}});
        quick(list_copy);

        // Stream::SetC553E0: on or off from the other state; the shared part from the case
        Test stream_set{0xc553e0,
                        [](Rng &r) {
                            h6_fresh(r);
                            arena<uint32_t>(0x60)[0] = r.range(0, 1) ? 0 : 1 + r.range(0, 200), arena<uint32_t>(0x60)[1] = r.next();
                        },
                        [](void *fn) {
                            const uint8_t on = (uint8_t)arena<uint32_t>(0x60)[0];
                            *(uint8_t *)0x13e6c9c = on ? 0 : 1;
                            *(uint32_t *)0x13e6c98 = arena<uint32_t>(0x60)[1];
                            ((void(__fastcall *)(uint8_t))fn)(on);
                            return Result{0};
                        }};
        h6_with(stream_set, {{0xc55190, (void *)h8_stream_step}}, {0x13e6c9c, 0x13e6c98});
        quick(stream_set);

        // Record::Make55A090: the record at 0x400; both handles stand-ins at 0x1E0 (their list at 0x1C0)
        Test record_make2{0x55a090,
                          [](Rng &r) {
                              h6_fresh(r);
                              for (int i = 0; i < 0x40; i++) arena<uint32_t>(0x400)[i] = r.next();
                              arena<uint32_t>(0x200)[0] = (uint32_t)(uintptr_t)arena<void>(0x1c0);
                              arena<uint32_t>(0x1c0)[0] = (uint32_t)(uintptr_t)arena<void>(r.range(0, 1) ? 0x1d0 : 0x1c0);
                          },
                          [](void *fn) { return Result{h6_at(((void *(__thiscall *)(void *))fn)(arena<void>(0x400)))}; }};
        record_make2.data = false;
        h6_with(record_make2, {{0x805700, (void *)h8_handle_for}, {0x805750, (void *)h8_handle_null}});
        quick(record_make2);
        // Shapes::Find97B6F0: up to 6 shapes with keys from a few values (found at times, also one not in use), none unused
        // (so more room made) or a few; what it counts given back with the number
        Test shape_find{0x97b6f0,
                        [](Rng &r) {
                            h6_fresh(r);
                            const int32_t shapes = r.range(0, 6), left = shapes && r.range(0, 1) ? r.range(1, shapes) : 0;
                            arena<int32_t>(0x148)[0] = r.range(-1, 12), arena<int32_t>(0x150)[0] = shapes, arena<int32_t>(0x158)[0] = left;
                            arena<uint32_t>(0x14c)[0] = (uint32_t)(uintptr_t)arena<void>(0x1000), arena<uint32_t>(0x154)[0] = (uint32_t)(uintptr_t)arena<void>(0x1800);
                            for (int32_t s = 0; s < shapes; s++) {
                                uint32_t *shape = arena<uint32_t>(0x1000 + 0x58 * s);
                                shape[0] = r.range(0, 3) ? r.range(1, 5) : (uint32_t)-r.range(0, 2);
                                shape[2] = r.range(0, 2), shape[3] = r.range(0, 2);
                                arena<int32_t>(0x1800)[s] = r.range(0, shapes - 1);
                            }
                            arena<uint32_t>(0x60)[0] = r.range(0, 2), arena<uint32_t>(0x60)[1] = r.range(0, 2), arena<uint32_t>(0x60)[2] = r.next();
                        },
                        [](void *fn) {
                            const uint32_t *A = arena<uint32_t>(0x60);
                            *(uint32_t *)0x1340b94 = A[2];
                            const uint32_t got = ((uint32_t(__thiscall *)(void *, uint32_t, uint32_t))fn)(arena<void>(0x100), A[0], A[1]);
                            return Result{got * 31 + *(uint32_t *)0x1340b94 - A[2]};
                        }};
        h6_with(shape_find, {{0xbcdfd0, (void *)h8_take_whole}, {0xbce010, (void *)cheat_free}}, {0x1340b94});
        quick(shape_find);

        for (Test *t : {&save6, &points}) {
            t->data = false;
            h6_with(*t, {{0xbe4060, (void *)&h8_save_write}});
            quick(*t);
        }
    }
#endif
