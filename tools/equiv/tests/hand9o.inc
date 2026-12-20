// Water tubes (forever/src/rewrite/hand9o.cpp).
#if EQUIV_PART == 1
static void *__thiscall h9o_matrix(void *device, uint32_t which) {
    dev_note(0xb4, h6_at(device)), dev_note(0xb4, which);
    return arena<void>(which == 1 ? 0x200 : 0x240);
}
template <uint32_t TAG> static void __thiscall h9o_drops(void *self, void *drops, void *picture, const float *looking, uint32_t pass) {
    dev_note(TAG, h6_at(self)), dev_note(TAG, h6_at(drops)), dev_note(TAG, h6_at(picture)), dev_note(TAG, pass);
    for (int k = 0; k < 4; k++) dev_note(TAG, ((const uint32_t *)looking)[k]);
}
static void __thiscall h9o_flush(uint32_t *batch) { dev_note(0x955750, batch[7]), dev_note(0x955750, batch[8]); }
#else
    {
        // Fountain::DrawWater: the fountain at 0x400, three jets (0x1000) of up to six points (0x2000); corners go to 0x10000 (the
        // count sometimes starting near where they are drawn early), triangles to 0x18000. The eye, the ripples and the options are
        // set in the call.
        Test water{0x955a10,
                   [](Rng &r) {
                       h6_fresh(r);
                       auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
                       auto real = [](uint32_t at, float v) { arena<float>(at)[0] = v; };
                       auto ptr = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                       for (uint32_t k = 0; k < 64; k++) real(0x200 + 4 * k, r.real(-2, 2));
                       put(0x80, r.range(0, 3) ? 1 : 0), put(0x84, r.range(0, 3) ? ptr(0x90) : 0), put(0x88, r.range(0, 3) ? ptr(0x94) : 0);
                       put(0x8c, r.range(0, 4) ? 1 : 0), put(0x98, r.range(0, 4) == 0), put(0x9c, r.range(0, 4) ? r.range(0, 9) : 0x1fff), put(0xa0, r.range(0, 9) * 3);
                       put(0x100, ptr(0x300 - 0xb4)), put(0x300, (uint32_t)(uintptr_t)(void *)h9o_matrix);
                       real(0x408, r.real(0.1f, 2)), real(0x410, r.real(0, 1)), real(0x418, r.real(0, 1));
                       put(0x594, r.range(-1, 2)), put(0x5b4, ptr(0x1000)), put(0x5c0, r.range(0, 3));
                       put(0x5c4, r.range(0, 5) ? r.range(1, 0x3000) : r.range(-1, 0)), put(0x5c8, r.range(0, 0x3000));
                       for (uint32_t k = 0; k < 3; k++) real(0x5e8 + 4 * k, r.real(0, 1.2f));
                       for (uint32_t k = 0; k < 3; k++) {
                           const bool is_long = k == 2 && r.range(0, 7) == 0;   // (past the last of the ripples)
                           const uint32_t jet = 0x1000 + 0x60 * k, points = is_long ? 0x9000 : 0x2000 + 0x300 * k;
                           const int n = is_long ? r.range(20, 40) : r.range(0, 6);
                           put(jet, r.next() | (r.range(0, 5) ? 1 : 0)), put(jet + 0x38, ptr(points)), put(jet + 0x3c, n), put(jet + 0x40, n ? r.range(0, n - 1) + (r.range(0, 5) == 0) : 0);
                           real(jet + 0x44, r.real(0, 0.5f)), put(jet + 0x50, r.range(0, 4) == 0), put(jet + 0x54, r.range(0, 5) ? 1 : 0);
                           const float apart = r.range(0, 5) ? 4.0f : 0.0002f;
                           for (uint32_t p = 0; p < (n + 1) * 0x18u; p++) real(points + 4 * p, r.real(-apart, apart));
                           for (uint32_t p = 0; p < n + 1u; p++) {
                               for (uint32_t w = 0; w < 2; w++) real(points + 0x60 * p + 0x20 + 4 * w, r.real(0, 0.6f));
                               real(points + 0x60 * p + 0x50, r.real(-0.1f, 1.3f));
                           }
                       }
                       for (uint32_t k = 0; k < 0x410; k++) real(0x6000 + 4 * k, r.real(-1, 1));
                   },
                   [](void *fn) {
                       *(void **)0x13d0db8 = arena<void>(0x100);
                       *(uint32_t *)0x10edba0 = arena<uint32_t>(0x80)[0];
                       memcpy((void *)0x133a388, arena<void>(0x7000), 0x40), memcpy((void *)0x133a400, arena<void>(0x6000), 0x1000);
                       memcpy((void *)0x14002c0, arena<void>(0x2c0), 12);
                       uint32_t *batch = (uint32_t *)0x133a3c8;
                       const uint32_t first = arena<uint32_t>(0x9c)[0];
                       batch[0] = (uint32_t)(uintptr_t)arena<void>(0x10000) - first * 0x30, batch[1] = 0x1800, batch[2] = (uint32_t)(uintptr_t)arena<void>(0x18000), batch[3] = 0x1800;
                       for (int k = 4; k < 12; k++) batch[k] = 0x11111111;
                       batch[7] = first, batch[8] = arena<uint32_t>(0xa0)[0], batch[9] = first;
                       ((void(__fastcall *)(void *, void *, uint32_t, uint32_t, uint32_t, uint32_t))fn)(arena<void>(0x400), nullptr, arena<uint32_t>(0x84)[0], arena<uint32_t>(0x88)[0],
                                                                                                          arena<uint32_t>(0x8c)[0], arena<uint32_t>(0x98)[0]);
                       uint32_t sum = 0;
                       for (int k = 1; k < 12; k++) sum = sum * 31 + (k == 6 ? h6_at((void *)(uintptr_t)batch[k]) : batch[k]);
                       return Result{sum};
                   }};
        std::vector<uint32_t> kept_globals = {0x13d0db8, 0x10edba0, 0x14002c0, 0x14002c4, 0x14002c8};
        for (uint32_t at = 0x133a388; at < 0x133b400; at += 4) kept_globals.push_back(at);
        h6_with(water, {{0x954100, (void *)&h9o_drops<0x954100>}, {0x9525d0, (void *)&h9o_drops<0x9525d0>}, {0x955750, (void *)h9o_flush},
                        {0x94e4b0, (void *)&h6t<0x94e4b0, U>}, {0x493860, (void *)&h6t<0x493860, U>}}, kept_globals);
        quick(water);
    }
#endif
