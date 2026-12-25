// Small pictures of water (forever/src/rewrite/repeats_zo.cpp): nothing goes into them but numbers of the exe's, so a few cases say it all.
#if EQUIV_PART == 1
static uint32_t rip_dots[2][64 * 64];
static U rip_opened_count;
static U __fastcall rip_new(U a, U b, U c, U d, U e, U f) { h6_note<0xbfacb0>(0, a, b, c, d, e, f); return ic_p(dev_next() & 1 ? AU_A : AU_B); }
static U __thiscall rip_opened(void *self, U *to, U a, U b, U c) {
    h6_note<0x7000e00>((U)(uintptr_t)self, a, b, c);
    to[0] = 256, to[1] = (U)(uintptr_t)rip_dots[rip_opened_count++ & 1];
    return dev_next();
}
static U rip_seen(void *fn) {
    rip_opened_count = 0, memset(rip_dots, 0x5a, sizeof(rip_dots));
    ((void(__fastcall *)(void *))fn)(AU_SELF);
    U sum = 0;
    for (const auto &picture : rip_dots)
        for (U dot : picture) sum = (sum ^ dot) * 16777619u;
    for (U i = 0; i < 64 * 64; i += 97) dev_note(0x7000e01, rip_dots[0][i]), dev_note(0x7000e02, rip_dots[1][i]);
    return sum;
}
static void rip_scene(Rng &r) {
    au_fresh(r);
    for (U at : {(U)AU_A, (U)AU_B}) rpq_table(at, AU_T, {{0x18, (void *)rip_opened}, AUV(0x1c, 7000e03, AuAny, AuW), AUV(0x20, 7000e04, AuAny, AuW, AuW), AUV(0x4c, 7000e05, AuAny, AuW)});
    *arena<U>(IC_SELF + 0xa8) = r.range(0, 3) ? 0 : 1;
    for (U slot : {0xe0, 0xe4}) *arena<U>(IC_SELF + slot) = r.range(0, 3) ? 0 : ic_p(AU_A);
}
#else
    au_tests({
        {0x93f4f0, rip_scene, rip_seen, {{0xbfacb0, (void *)rip_new}}, {}, 40},
        {0x93e840, rip_scene, rip_seen, {{0xbfacb0, (void *)rip_new}}, {}, 40},
        {0x910ff0, rip_scene, rip_seen, {{0xbfacb0, (void *)rip_new}}, {}, 20},
        {0x910490, rip_scene, rip_seen, {{0xbfacb0, (void *)rip_new}}, {}, 20},
    });
#endif
