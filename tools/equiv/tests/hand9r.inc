// Poses, cutting, views, the ground's colours, states and frames (forever/src/rewrite/hand9r.cpp).
#if EQUIV_PART == 1
static uint32_t h9r_sum(const void *p, uint32_t bytes, uint32_t sum = 0) {
    for (uint32_t k = 0; k < bytes / 4; k++) sum = sum * 31 + ((const uint32_t *)p)[k];
    return sum;
}
static void *__cdecl h9r_alloc(uint32_t size) {
    dev_note(0xbcdfd0, size);
    return h9p_take(size);
}
// (in place of the sort: notes what there is to sort, and turns it round)
static void __fastcall h9r_sort(int32_t n, uint32_t *triangles, const uint32_t *at, const uint32_t *along) {
    dev_note(0xcdf690, n), dev_note(0xcdf690, h6_at(triangles)), dev_note(0xcdf690, h9r_sum(triangles, n * 32)), dev_note(0xcdf690, h9r_sum(at, 8 * 16)), dev_note(0xcdf690, h9r_sum(along, 12));
    for (int32_t a = 0, b = n - 1; a < b; a++, b--)
        for (int k = 0; k < 8; k++) std::swap(triangles[8 * a + k], triangles[8 * b + k]);
}
static void *h9r_level_table[4];
static void *__thiscall h9r_level(void *corners, uint32_t which) {
    dev_note(0x10, h6_at(corners)), dev_note(0x10, which);
    return arena<void>(0x380);
}
static void *__thiscall h9r_lock(void *level, int32_t from, int32_t count, uint32_t how) {
    dev_note(2, h6_at(level)), dev_note(2, from), dev_note(2, count), dev_note(2, how);
    return h9p_take(count * 0x1c);
}
static const void *__thiscall h9r_matrix(void *device, uint32_t which) {
    dev_note(0xb4, h6_at(device)), dev_note(0xb4, which);
    return arena<void>(which == 1 ? 0x200 : 0x240);
}
static void __thiscall h9r_piece(void *painter, const uint32_t *area, uint32_t picture, const void *piece, uint32_t colour, uint32_t how) {
    dev_note(0x6950b0, h6_at(painter)), dev_note(0x6950b0, picture), dev_note(0x6950b0, h6_at(piece)), dev_note(0x6950b0, colour), dev_note(0x6950b0, how);
    for (int k = 0; k < 4; k++) dev_note(0x6950b0, area[k]);
}
#else
    {
        auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
        auto real = [](uint32_t at, float v) { arena<float>(at)[0] = v; };
        auto ptr = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };

        // Keyframes::Pose: up to five frames (0x100, their ends at 0x180) of up to four bones (0x400)
        Test pose{0xe030b0,
                  [put, real, ptr](Rng &r) {
                      h6_fresh(r);
                      const int frames = r.range(1, 5);
                      put(0x100, frames), put(0x104, r.range(0, 4)), put(0x108, ptr(0x180)), put(0x10c, ptr(0x400));
                      float t = 0;
                      for (int k = 0; k < frames; k++) real(0x180 + 4 * k, t += r.real(0.1f, 1));
                      for (uint32_t k = 0; k < 20; k++)
                          for (uint32_t n = 0; n < 3; n++) real(0x400 + 0x18 * k + 4 * n, r.real(-4, 4));
                      const int kind = r.range(0, 9);
                      real(0x80, kind == 0 ? 0.0f : kind == 1 ? t : kind == 2 ? arena<float>(0x180)[0] : kind == 3 ? -1.0f : kind < 6 ? t * r.real(1, 5) : t * r.real(0, 1));
                      put(0x84, r.range(0, 2) ? 1 : 0), put(0x88, r.range(0, 1) ? ptr(0x90) : 0);
                      const int turn = r.range(0, 3);
                      for (int k = 0; k < 4; k++) arena<uint8_t>(0x90)[k] = (uint8_t)(k + turn & 3);
                  },
                  [](void *fn) {
                      ((void(__thiscall *)(void *, void *, float, uint32_t, uint32_t))fn)(arena<void>(0x100), arena<void>(0x1000), arena<float>(0x80)[0], arena<uint32_t>(0x84)[0], arena<uint32_t>(0x88)[0]);
                      return Result{};
                  }};
        h6_with(pose, {});
        quick(pose);

        // Moving::PlaceAll: up to three things (0x1000) after the head of the list, two to hang from (0x600)
        Test moving{0xc27d80,
                    [put, real, ptr](Rng &r) {
                        h6_fresh(r);
                        put(0x110, ptr(0x120)), put(0x120, ptr(0x200));
                        uint32_t before = 0x200;
                        for (uint32_t k = 0, n = r.range(0, 3); k < n; k++) {
                            const uint32_t t = 0x1000 + 0x200 * k;
                            put(before + 0x58, ptr(t)), before = t;
                            for (uint32_t w = 0x10; w < 0x180; w += 4) real(t + w, r.real(-3, 3));
                            for (uint32_t w = 0x100; w < 0x130; w += 4) real(t + w, r.real(-0.5f, 0.5f));
                            for (uint32_t w : {0x130u, 0x170u}) real(t + w, r.range(0, 3) ? r.real(0, 1) : r.real(1, 2));
                            put(t + 0x50, (r.next() & ~0x2au) | (r.range(0, 5) ? 0 : r.range(0, 1) ? 2 : 0x20) | (r.range(0, 3) ? 8 : 0));
                            put(t + 0x54, ptr(0x600 + 0x40 * r.range(0, 1) - 0xc0)), put(t + 0x64, ptr(0x700 + 0x40 * k));
                        }
                        put(before + 0x58, 0);
                        for (uint32_t w = 0; w < 0x80; w += 4) real(0x600 + w, r.real(-3, 3));
                    },
                    [](void *fn) {
                        ((void(__fastcall *)(void *))fn)(arena<void>(0x100));
                        return Result{};
                    }};
        h6_with(moving, {});
        quick(moving);

        // Mesh::SortThreeWays: the mesh at 0x100, its eight corners at 0x400, up to seven triangles at 0x200
        Test sorted{0xcdfed0,
                    [put, real, ptr](Rng &r) {
                        h6_fresh(r);
                        put(0x118, 8), put(0x11c, r.range(0, 21)), put(0x120, ptr(0x400)), put(0x124, ptr(0x200));
                        for (uint32_t k = 0; k < 63; k++) put(0x200 + 4 * k, r.range(0, 7));
                        for (uint32_t k = 0; k < 72; k++) real(0x400 + 4 * k, r.real(-20, 20));
                    },
                    [](void *fn) {
                        ((void(__fastcall *)(void *))fn)(arena<void>(0x100));
                        return Result{};
                    }};
        h6_with(sorted, {{0xbcdfd0, (void *)h9r_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xcdf690, (void *)h9r_sort}});
        quick(sorted);

        // Ground::SmoothHeights: a patch (0x100) of up to five cells each way (0x400), any part of it
        Test heights{0x8dc170,
                     [put, real, ptr](Rng &r) {
                         h6_fresh(r);
                         const int across = r.range(1, 5), down = r.range(1, 5), x0 = r.range(0, across - 1), y0 = r.range(0, down - 1);
                         arena<uint8_t>(0x104)[0] = (uint8_t)across, arena<uint8_t>(0x105)[0] = (uint8_t)down, put(0x124, ptr(0x400));
                         put(0x80, ptr(0x100)), put(0x84, x0 | y0 << 8 | r.range(x0, across - 1) << 16 | r.range(y0, down - 1) << 24), put(0x88, ptr(0x1000));
                         for (uint32_t k = 0; k < 25 * 6; k++) real(0x400 + 4 * k, r.real(-40, 40));
                     },
                     [](void *fn) {
                         ((void(__stdcall *)(void *))fn)(arena<void>(0x80));
                         return Result{};
                     }};
        h6_with(heights, {});
        quick(heights);

        // Ground::ColourCorners: the ground (0x100) where four tiles (0x200) meet, at 32 each way; how much of up to nine textures
        // (0x500) from 0x10000 on
        Test colours{0x8c2590,
                     [put, ptr](Rng &r) {
                         h6_fresh(r);
                         put(0x2c, 0x3000);
                         const uint32_t across = 37, down = 37, textures = r.range(0, 9);
                         arena<uint8_t>(0x104)[0] = across, arena<uint8_t>(0x105)[0] = down, arena<uint8_t>(0x13c)[0] = 2;
                         put(0x140, ptr(0x200)), put(0x144, textures), put(0x154, ptr(0x10000));
                         for (uint32_t t = 0; t < 4; t++) {
                             uint8_t *b = arena<uint8_t>(0x200 + 0x34 * t);
                             b[0] = t & 1 ? 32 : 28, b[1] = t & 2 ? 32 : 28, b[2] = t & 1 ? 36 : 31, b[3] = t & 2 ? 36 : 31;
                             put(0x20c + 0x34 * t, ptr(0x300 + 0x10 * t)), put(0x300 + 0x10 * t, (uint32_t)(uintptr_t)h9p_shared_table);
                         }
                         static void *level[5];
                         level[4] = (void *)h9r_level;
                         for (uint32_t t = 0; t < 4; t++) put(0x300 + 0x10 * t, (uint32_t)(uintptr_t)level);
                         h9r_level_table[2] = (void *)h9r_lock, h9r_level_table[3] = (void *)&h9p_note<3>;
                         put(0x380, (uint32_t)(uintptr_t)h9r_level_table);
                         uint32_t x0 = r.range(28, 36), x1 = r.range(28, 36), y0 = r.range(28, 36), y1 = r.range(28, 36);
                         if (x0 > x1) std::swap(x0, x1);
                         if (y0 > y1) std::swap(y0, y1);
                         put(0x80, x0), put(0x84, y0), put(0x88, x1), put(0x8c, y1);
                         for (uint32_t n = 0; n < textures; n++)
                             for (uint32_t y = 28; y < 37; y++)
                                 for (uint32_t x = 28; x < 37; x++)
                                     for (uint32_t k = 0; k < 4; k++)
                                         arena<uint8_t>(0x10000)[4 * (across * (down * n + y) + x) + k] = (uint8_t)(r.range(0, 1) ? 0 : r.range(0, 120));
                     },
                     [](void *fn) {
                         *(void **)0x1311614 = arena<void>(0x500);
                         const uint32_t *a = arena<uint32_t>(0x80);
                         ((void(__thiscall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3]);
                         return Result{};
                     }};
        h6_with(colours, {}, {0x1311614});
        quick(colours);

        // Device::PartOfView: the device at 0x100, what it sees from at 0x200 and onto the screen at 0x240
        Test view{0xbd5360,
                  [put, real, ptr](Rng &r) {
                      h6_fresh(r);
                      put(0x100, ptr(0x300)), put(0x300 + 0xb4, (uint32_t)(uintptr_t)(void *)h9r_matrix);
                      for (uint32_t k = 0; k < 32; k++) real(0x200 + 4 * k, r.real(-3, 3));
                      for (uint32_t k = 0; k < 4; k++) real(0x80 + 4 * k, r.real(-1, 1));
                  },
                  [](void *fn) {
                      const float *a = arena<float>(0x80);
                      ((void(__thiscall *)(void *, void *, float, float, float, float))fn)(arena<void>(0x100), arena<void>(0x1000), a[0], a[1], a[2], a[3]);
                      return Result{};
                  }};
        h6_with(view, {});
        quick(view);

        // Slicer::CutOff: up to eight corners and six triangles, put in the game's tables in the call; all of the tables that can be
        // reached is summed up after
        struct Table {
            uint32_t at, bytes;
        };
        static const Table kTables[] = {{0x12dffe0, 0x10}, {0x12dfff0, 40 * 16}, {0x111efe0, 40 * 0x14c}, {0x1106e90, 40 * 16}, {0x12c7fe0, 30 * 12}, {0x126afe0, 30 * 12}, {0x1282fe0, 40}, {0x1283fe0, 40 * 4}};
        Test slice{0x466b30,
                   [real](Rng &r) {
                       h6_fresh(r);
                       arena<uint32_t>(0x80)[0] = r.range(3, 8), arena<uint32_t>(0x84)[0] = 3 * r.range(0, 6);
                       for (uint32_t k = 0; k < 3; k++) real(0x90 + 4 * k, r.real(-1, 1));
                       real(0x9c, r.real(-2, 2));
                       for (uint32_t k = 0; k < 32; k++) real(0x100 + 4 * k, r.real(-4, 4));
                       for (uint32_t k = 0; k < 6; k++) {
                           uint32_t *t = arena<uint32_t>(0x200 + 12 * k);
                           const uint32_t n = arena<uint32_t>(0x80)[0], a = r.range(0, n - 1), b = (a + r.range(1, n - 1)) % n;
                           t[0] = a, t[1] = b;
                           do t[2] = r.range(0, n - 1);
                           while (t[2] == a || t[2] == b);
                       }
                   },
                   [](void *fn) {
                       for (const Table &t : kTables) memset((void *)(uintptr_t)t.at, 0x5a, t.bytes);
                       const uint32_t corners = arena<uint32_t>(0x80)[0], indices = arena<uint32_t>(0x84)[0];
                       *(uint32_t *)0x12dffe0 = corners, *(uint32_t *)0x12dffe4 = indices;
                       memcpy((void *)0x12dfff0, arena<void>(0x100), corners * 16), memcpy((void *)0x12c7fe0, arena<void>(0x200), indices * 4);
                       ((void(__thiscall *)(void *, float))fn)(arena<void>(0x90), arena<float>(0x9c)[0]);
                       uint32_t sum = 0;
                       for (const Table &t : kTables) sum = h9r_sum((void *)(uintptr_t)t.at, t.bytes, sum);
                       return Result{sum};
                   }};
        std::vector<uint32_t> slice_globals;
        for (const Table &t : kTables)
            for (uint32_t k = 0; k < t.bytes; k += 4) slice_globals.push_back(t.at + k);
        h6_with(slice, {}, slice_globals);
        quick(slice);

        // Renderer::SetState: the renderer at 0x8000, its states at 0x1000
        Test state{0xc75800,
                   [put, real, ptr](Rng &r) {
                       h6_fresh(r);
                       put(0x9a40, ptr(0x1000)), put(0x824c, ptr(0x100)), put(0x100, ptr(0x700)), put(0x700 + 0xe4, (uint32_t)(uintptr_t)(void *)h9p_state);
                       for (uint32_t k = 0; k < 2; k++) put(0x1058 + 4 * k, r.range(0, 7));
                       put(0x80, r.range(0, 0x1e)), put(0x84, r.range(0, 19) ? ptr(0x88) : 0);
                       const int kind = r.range(0, 5);
                       if (kind == 0) put(0x88, 0);
                       else if (kind == 1) put(0x88, r.range(0, 8));
                       else if (kind == 2) put(0x88, r.next() & 0xff000000);
                       else if (kind < 5) real(0x88, r.real(-0.5f, 1.5f));
                   },
                   [](void *fn) {
                       ((void(__thiscall *)(void *, uint32_t, uint32_t))fn)(arena<void>(0x8000), arena<uint32_t>(0x80)[0], arena<uint32_t>(0x84)[0]);
                       return Result{};
                   }};
        h6_with(state, {});
        quick(state);

        // Painter::DrawFrame: the frame at 0x100, its pieces at 0x400
        Test frame{0x6957f0,
                   [put, real, ptr](Rng &r) {
                       h6_fresh(r);
                       put(0x100, r.range(0, 6)), put(0x10c, ptr(0x120)), put(0x124, ptr(0x400));
                       for (uint32_t k = 0; k < 4; k++) real(0x80 + 4 * k, r.real(-100, 600));
                       for (uint32_t k = 0; k < 54; k++) real(0x400 + 4 * k, r.real(0, 30));
                   },
                   [](void *fn) {
                       ((void(__thiscall *)(void *, void *, void *, uint32_t, uint32_t))fn)(arena<void>(0x200), arena<void>(0x80), arena<void>(0x100), arena<uint32_t>(0x90)[0], arena<uint32_t>(0x94)[0]);
                       return Result{};
                   }};
        h6_with(frame, {{0x6950b0, (void *)h9r_piece}});
        quick(frame);
    }
#endif
