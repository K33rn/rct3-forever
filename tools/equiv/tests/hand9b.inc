// Hand-written batch 10 (forever/src/rewrite/hand9b.cpp), with hand6.inc's generic stand-ins (h6_*).
#if EQUIV_PART == 1
// the shape of a pose: one of the three shapes
static void **__fastcall h10_pose_shape(void *keeper, void *, uint32_t pose) {
    dev_note(0x40c380, h6_at(keeper)), dev_note(0x40c380, pose);
    arena<void *>(0x1e00)[0] = arena<void>(0x400 + 0x50 * (pose % 3));
    return arena<void *>(0x1e00);
}
static uint32_t __fastcall h10_facing(const uint32_t *away, const void *matrix) {
    for (int k = 0; k < 3; k++) dev_note(0x8a08e0, away[k]);
    dev_note(0x8a08e0, h6_at(matrix));
    return dev_next();
}
static void *__fastcall h10_sorting_list(void *sorter, void *, uint32_t a, uint32_t layer, uint32_t n) {
    dev_note(0x853780, h6_at(sorter)), dev_note(0x853780, a), dev_note(0x853780, layer), dev_note(0x853780, n);
    uint32_t *list = (uint32_t *)dev_take(0x40);
    list[8] = (uint32_t)(uintptr_t)dev_take(4 * n);
    return list;
}
static const uint32_t h10_kinds[4] = {0, 1, 5, 33};
#else
    {
        // SceneryRenderer::CollectInstances (four passes): the renderer at 0x100, up to 3 runs (0x180) over up to 4 instances
        // (0x1000), each run's model (0x1C0) with levels among six (0x280) of three shapes (0x400) of twelve meshes (0x800);
        // each instance's lists for each level at 0x1600; the groups and their parts as in hand9.inc. Most instances are set
        // near where a level ends or starts to blend; blending, the limit and the one distance for all on and off.
        for (uint32_t which : {0x891f40u, 0x895a90u, 0x8a2ef0u, 0x8ab170u}) {
            Test collect{which,
                         [which](Rng &r) {
                             h6_fresh(r);
                             const int levels = which == 0x891f40 ? 1 : which == 0x895a90 ? 2 : which == 0x8a2ef0 ? 3 : 4;
                             auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
                             auto get = [](uint32_t at) { return arena<uint32_t>(at)[0]; };
                             auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                             auto real = [&r](float lo, float hi) { return lo + (hi - lo) * (float)(r.next() >> 8) / 16777216.0f; };
                             auto putf = [](uint32_t at, float v) { arena<float>(at)[0] = v; };
                             put(0x2c, 0x18800);
                             const bool blending = r.range(0, 1);
                             put(0x64, blending ? 0 : r.range(0, 1));   // (blending is off without the first or with the second)
                             put(0x60, blending || (get(0x64) && r.range(0, 1)) ? r.range(1, 2) : 0);
                             put(0x68, r.range(0, 4) == 0);
                             putf(0x6c, r.range(0, 4) ? real(0, 110) : real(-50, 0));   // the one distance
                             putf(0x70, r.range(0, 1) ? 0.0f : real(0, 90));            // nearest
                             put(0x74, r.range(0, 5) ? ~0u : r.next()), put(0x78, r.range(0, 5) ? ~0u : r.next());
                             putf(0x7c, real(0.8f, 1.2f)), putf(0x80, real(0.8f, 1.2f)), putf(0x84, real(40, 120));
                             for (int k = 0; k < 8; k++) putf(0x88 + 4 * k, real(0.8f, 1.2f));
                             for (int k = 0; k < 3; k++) putf(0xa8 + 4 * k, real(-100, 100));
                             // runs and models
                             const int runs = r.range(1, 3), solid = r.range(0, runs);
                             put(0x114, A(0x1000)), put(0x150, A(0x180)), put(0x154, runs), put(0x15c, solid ? solid : -r.range(0, 1));
                             int end = 0;
                             for (int n = 0; n < 3; n++) {
                                 end = std::min(4, end + r.range(n ? 0 : 1, 3));
                                 put(0x180 + 12 * n, A(0x1c0 + 0x20 * n)), put(0x188 + 12 * n, end);
                                 put(0x1c0 + 0x20 * n + 0x18, A(0x220 + 0x10 * n));
                                 for (int k = 0; k < 4; k++) put(0x220 + 0x10 * n + 4 * k, A(0x280 + 0x40 * r.range(0, 5)));
                             }
                             for (int m = 0; m < 6; m++) {
                                 const uint32_t model = 0x280 + 0x40 * m;
                                 const int kind = r.range(0, 19), shape = r.range(0, 2);
                                 put(model, kind < 9 ? 3 : kind < 17 ? 0 : kind < 19 ? 4 : 1);
                                 put(model + 8, A(0x400 + 0x50 * shape)), put(model + 0x14, A(0x400 + 0x50 * shape)), putf(model + 0x38, real(5, 100));
                             }
                             for (int s = 0; s < 3; s++) {
                                 const uint32_t shape = 0x400 + 0x50 * s, meshes = 0x500 + 0x40 * s, plain = r.range(0, 3) ? r.range(1, 3) : 0;
                                 put(shape + 0x24, plain), put(shape + 0x44, plain), put(shape + 0x38, r.range(0, 3));
                                 put(shape + 0x28, A(meshes)), put(shape + 0x48, A(meshes)), put(shape + 0x3c, A(meshes + 0x20));
                                 for (int i = 0; i < 16; i++) put(meshes + 4 * i, A(0x800 + 0x20 * r.range(0, 11)));
                             }
                             static const uint32_t own[4] = {0x8000, 0x1000, 4, 0x9004};
                             for (int m = 0; m < 12; m++) {
                                 put(0x800 + 0x20 * m, r.range(0, 4) ? 1u << r.range(0, 2) : 0x100);
                                 put(0x80c + 0x20 * m, r.range(0, 3) ? r.range(0, 3) : r.next());
                                 put(0x810 + 0x20 * m, (r.next() & ~0x9005u) | (r.range(0, 2) ? 0 : own[r.range(0, 3)]) | (r.range(0, 5) == 0));
                             }
                             put(0x1568, h10_kinds[r.range(0, 3)]);   // (the kind an empty last run looks at)
                             // instances
                             for (int i = 0, n = 0; i < 4; i++) {
                                 while (n < 2 && i >= arena<int32_t>(0x188 + 12 * n)[0]) n++;
                                 const uint32_t in = 0x1000 + 0x150 * i;
                                 const int kind = r.range(0, 3), at_level = r.range(0, levels - 1);
                                 put(in + 0x28, h10_kinds[kind]), put(in + 0xe0, r.range(1, 7));
                                 // a distance near where one of the levels ends or has settled
                                 const uint32_t first = n ? arena<uint32_t>(0x188 + 12 * (n - 1))[0] : 0;
                                 uint32_t run_kind = 0;
                                 for (int k = 0; k < 4; k++)
                                     if (first < 4 && h10_kinds[k] == get(0x1000 + 0x150 * first + 0x28)) run_kind = k;
                                 const bool last = at_level == levels - 1;
                                 const float ends = arena<float>(get(0x220 + 0x10 * n + 4 * at_level) - A(0) + 0x38)[0] * arena<float>(last ? 0x7c : 0x80)[0] *
                                                    arena<float>((last ? 0x88 : 0x98) + 4 * run_kind)[0];
                                 const float away = r.range(0, 3) ? ends * real(0.92f, 1.08f) : real(0, 110);
                                 float d[3] = {real(-1, 1), real(-1, 1), real(0.1f, 1)};
                                 const float size = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
                                 for (int k = 0; k < 3; k++) putf(in + 0x60 + 4 * k, arena<float>(0xa8)[k] + d[k] / size * away);
                                 put(in + 0xf4, A(0x1c00));
                                 const bool see_through = n >= solid, two_layers = get(in) & 0x20;
                                 for (int k = 0; k < 4; k++) {
                                     const uint32_t lists = 0x1600 + 0x180 * i + 0x60 * k, model = get(0x220 + 0x10 * n + 4 * k) - A(0);
                                     const uint32_t shape = get(model + 8) - A(0), plain = get(shape + 0x24);
                                     put(in + 0x80 + 4 * k, A(lists)), put(in + 0xa0 + 4 * k, A(lists + 0x20)), put(in + 0xc0 + 4 * k, A(lists + 0x40));
                                     for (uint32_t j = 0; j < 8; j++) {
                                         const bool none = !blending && !see_through && j < plain && r.range(0, 5) == 0;
                                         put(lists + 4 * j, none ? 0 : A(0xa80 + 0x80 * r.range(0, 2)));
                                         const int32_t blend = *(const int32_t *)(uintptr_t)(arena<uint32_t>(get(shape + 0x28) - A(0))[j] + 0xc);
                                         const bool pair = see_through && two_layers && get(model) == 0 && blend >= 2;
                                         const bool below = !blending && !see_through && get(model) == 0;
                                         put(lists + 0x20 + 4 * j, pair ? A(0x1c80 + 0x20 * r.range(0, 3)) : r.range(0, 1) ? r.range(0, 2) : below ? -5 : -1);
                                         put(lists + 0x40 + 4 * j, r.range(0, 1));
                                     }
                                 }
                             }
                             for (int k = 0; k < 4; k++)
                                 for (int j = 0; j < 2; j++)
                                     if (r.range(0, 2) == 0) put(0x1c90 + 0x20 * k + 4 * j, 0);
                             // the groups, their parts and lists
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
                             put(0x1c40, A(0x17c00)), put(0x1c4c, r.range(0, 2));
                         },
                         [](void *fn) {
                             const uint32_t *v = arena<uint32_t>(0x60);
                             *(uint32_t *)0x10edb80 = v[0], *(uint8_t *)0x1310e84 = (uint8_t)v[1], *(uint8_t *)0x1400306 = (uint8_t)v[2];
                             *(uint32_t *)0x14002f8 = v[3], *(uint32_t *)0x10f07b8 = v[5], *(uint32_t *)0x10f07bc = v[6];
                             *(uint32_t *)0x10f093c = v[7], *(uint32_t *)0x10f0938 = v[8], *(uint32_t *)0x10eda54 = v[9];
                             for (int k = 0; k < 4; k++) ((uint32_t *)0x10f087c)[h10_kinds[k]] = v[10 + k], ((uint32_t *)0x10f07c0)[h10_kinds[k]] = v[14 + k];
                             for (int k = 0; k < 3; k++) ((uint32_t *)0x14002c0)[k] = v[18 + k];
                             *(void **)0x10ffa14 = arena<void>(0x1380), *(void **)0x130bbf8 = arena<void>(0x1e40);
                             ((void(__thiscall *)(void *, float))fn)(arena<void>(0x100), arena<float>(0x70)[0]);
                             return Result{0};
                         }};
            std::vector<uint32_t> globals = {0x10edb80, 0x1310e84, 0x1400304, 0x14002f8, 0x10f07b8, 0x10f07bc, 0x10f093c, 0x10f0938,
                                             0x10eda54, 0x14002c0, 0x14002c4, 0x14002c8, 0x10ffa14, 0x130bbf8};
            for (uint32_t k : h10_kinds) globals.push_back(0x10f087c + 4 * k), globals.push_back(0x10f07c0 + 4 * k);
            h6_with(collect, {{0x40c3a0, (void *)&h6tv<0x40c3a0, U>}, {0x40c300, (void *)&h6tv<0x40c300, U>}, {0x40c380, (void *)&h10_pose_shape},
                              {0xbe7450, (void *)&h6t<0xbe7450, U>}, {0x8a08e0, (void *)&h10_facing}, {0x853780, (void *)&h10_sorting_list},
                              {0x865410, (void *)&h6tv<0x865410, U, U>}}, globals);
            quick(collect);
        }
    }
#endif
