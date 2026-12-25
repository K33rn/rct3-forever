// Families of near twins (forever/src/rewrite/repeats_zm.cpp); the stand-ins said by their arguments (au_*) are in repeats_zk.inc.
#if EQUIV_PART == 1
// ---- names ----
static U **__thiscall auc_owner(U self, U **to) { dev_note(0x98a870, self), *to = re_text("Me"), *arena<U *>(0x1d200) = re_text("Not me"); return dev_next() & 1 ? to : arena<U *>(0x1d200); }
static void auc_words(Rng &r, U name, U given) {   // (the two texts in the thing itself)
    static const char *const ALL[] = {"#Ride#", "#LOOPINGWASP##", "##", "#a#", "#a", "a#", "%ME% goes", "of %ME% and %ME%", "", "Plain", "#%ME%"};
    au_fresh(r, 0x10a00), *arena<U>(0x2c) = 0x2000;
    re_text_at(r, 0x10800, "Before"), re_text_at(r, 0x10880, ALL[r.range(0, 10)]), re_text_at(r, 0x10900, r.range(0, 1) ? "Bob" : "");
    *arena<U>(name) = ic_p(r.range(0, 9) ? 0x10800 : 0x10880), *arena<U>(given) = ic_p(0x10880);
}
static RprStubs auc_texts(RprStubs more) {
    for (const auto &s : RE_TEXTS) more.push_back({s.at, s.stand_in});
    more.insert(more.end(), {{0x410c90, (void *)rf_said}, AU(bd1420, AuYes, AuW, AuW), AU(bd1880, AuAny, AuW)});
    return more;
}
#define AUC_NAMED(at, setup, stubs, ...) {at, setup, [](void *fn) { return ((U(__thiscall *)(void *))fn)(AU_SELF); }, auc_texts stubs, __VA_ARGS__, 4000}
// ---- in sight ----
static std::vector<U> auc_camera() { return {0x1400304, 0x14002f8, 0x14002c0, 0x14002c4, 0x14002c8, 0x14002a0, 0x14002a4, 0x14002a8}; }
static void auc_sight(Rng &r, U sight) {
    au_fresh(r, 0x10c00);
    for (U p = 0; p < 6; p++) au_floats(r, sight + p * 0x10, sight + p * 0x10 + 0xc, 1), *arena<float>(sight + p * 0x10 + 0xc) = r.real(-20, 2);
    if (r.range(0, 3) == 0) arena<float>(sight)[r.range(0, 23)] = 0;
    *arena<U>(sight + 0x60) = ic_p(AU_A), *arena<U>(AU_A) = ic_p(0x10800), *arena<uint8_t>(AU_A + 8) = (uint8_t)(r.range(0, 9) ? r.range(1, 255) : 0);
    for (U i = 0; i < 8; i++) au_floats(r, 0x10800 + i * 0x30, 0x10820 + i * 0x30, 4), *arena<float>(0x10820 + i * 0x30) = r.real(0, 12);
    for (U at : auc_camera()) *(float *)(uintptr_t)at = r.real(-4, 4);
    rpv_global(0x1400304) = r.next() & (r.range(0, 1) ? 0xff00ffff : 0xffffffff);
}
// ---- squares of the map ----
static void __thiscall auc_put_there(U *now, U next) { h6_note<0x7cbf50>((U)(uintptr_t)now, next), now[5] = ic_p(AU_A), *(uint8_t *)&now[6] = (uint8_t)(dev_next() & 1); }
static void auc_link(U slot, U beside) {   // (a reference in the list of its handle, between two others)
    *arena<U>(slot + 8) = ic_p(beside), *arena<U>(slot + 0xc) = ic_p(beside + 8), *arena<U>(beside + 4) = ic_p(slot + 8), *arena<U>(beside + 8) = ic_p(slot + 8);
}
static void auc_map(Rng &r) {
    au_fresh(r, 0x11200), nt_handles();
    rpv_global(0x13ce3bc) = 1, rpv_global(0x13cdfe4) = ic_p(AU_C), *arena<uint8_t>(AU_C + 0x2c) = (uint8_t)r.range(0, 1);
    int32_t *const self = arena<int32_t>(IC_SELF);
    self[0x13] = r.range(-2, 2), self[0x14] = r.range(-2, 2), self[0x15] = self[0x13] + r.range(0, 2), self[0x16] = self[0x14] + r.range(0, 3), self[0x12] = r.range(-3, 3), self[0x17] = (int32_t)ic_p(0x10800);
    for (U part : {(U)AU_A, (U)AU_B}) *arena<int32_t>(part + 0x124) = r.range(0, 5), *arena<int32_t>(part + 0x138) = r.range(-1, 4);
    rpq_table(AU_T - 4, AU_T, {AUV(0, 7000c00, AuAny, AuW)});
    for (U i = 0; i < 12; i++)
        for (U k = 0; k < 2; k++) {
            const U slot = 0x10800 + i * 0x58 + k * 0x1c, which = (U)r.range(0, 3);
            rsr_ref(r, slot + 4, which == 0 ? 0 : which == 1 ? ic_p(AU_B) : ic_p(AU_A), 1, AU_D + (which < 2 ? which : 2) * 0x40);
            *arena<U>(slot) = ic_p(AU_T), auc_link(slot, 0x11000 + (i * 2 + k) * 0x10);
        }
    int32_t *const a = arena<int32_t>(0x60);
    a[0] = self[0x13] + r.range(-1, 1), a[1] = self[0x14] + r.range(-1, 1), a[2] = self[0x15] + r.range(-2, 1), a[3] = self[0x16] + r.range(-2, 1);
}
#define AUC_MAP(at) at, auc_map, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }
#define AUC_MAP_ONLY(at) at, auc_map, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }
// ---- parts made when asked for ----
template <U AT> static U __thiscall auc_assigned(U *slot, const U *ref) {
    h6_note<AT>((U)(uintptr_t)slot, ref[0], ref[5], ref[6] & 0xff), dev_note(AT, h6_at((void *)(uintptr_t)ref[1])), dev_note(AT, ref[4] == (U)(uintptr_t)ref);
    slot[5] = ic_p(AU_A), *(uint8_t *)&slot[6] = 1;
    return dev_next();
}
#define AUC_KEPT(at) {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {at, (void *)&auc_assigned<at>}
static void auc_kept(Rng &r, U id, U slot) {
    au_fresh(r), nt_handles(), rpv_global(id) = 1, rsr_ref(r, slot + 4, r.range(0, 1) ? ic_p(AU_A) : 0, 1, AU_D), auc_link(slot, 0x100);
    rpq_table(slot, AU_T, {AUV(0, 7000c01, AuAny, AuW)}), rpq_table(AU_A, AU_T + 0x40, {AUV(0, 7000c02, AuAny, AuW, AuW), AUV(0x1c, 7000c03, AuAny, AuW, AuW)});
    *arena<U>(0x60) = r.range(0, 1) ? ic_p(AU_A) : r.next();
}
#define AUC_ASKED [](void *fn) { return ((U(__thiscall *)(void *))fn)(AU_SELF); }
// ---- dragged ----
static void auc_dragged(Rng &r, U moved, U part) {
    au_fresh(r), rpv_global(0x13ce434) = 1, rsr_ref(r, IC_SELF + part, r.range(0, 5) ? ic_p(AU_A) : 0, 1, AU_D);
    *arena<uint8_t>(IC_SELF + moved) = (uint8_t)(r.range(0, 3) ? 0 : r.range(1, 255)), au_floats(r, IC_SELF + moved + 4, IC_SELF + moved + 0xc, 50);
    if (moved == 0x44) *arena<float>(IC_SELF + 0x40) = r.real(-5, 5);
    *arena<U>(IC_SELF - 0xa0) = ic_p(AU_B), *arena<U>(AU_B + 0x3c) = ic_p(AU_C), au_floats(r, AU_C + 0x7c, AU_C + 0x8c, 300);
    float *const box = arena<float>(IC_SELF - 0x60);
    box[0] = r.real(0, 9), box[1] = r.real(0, 9), box[2] = box[0] + r.real(20, 120), box[3] = box[1] + r.real(30, 140);
    au_floats(r, 0x1e8, 0x1f8, 140), arena<float>(0x1f8)[0] = r.real(-10, 130), arena<float>(0x1f8)[1] = r.range(0, 1) ? r.real(-10, 150) : r.real(16, 30);
}
#define AUC_DRAGGED(at, moved, part) {at, [](Rng &r) { auc_dragged(r, moved, part); }, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {AU(6afaf0, AuAny, AuW, AuIn<4>)}, {0x13ce434}, 6000}
// ---- what the drawing is set to ----
static void auc_look(Rng &r, U kept) {
    au_fresh(r);
    rpq_table(AU_A, AU_T, {AUV(0xb8, 7000c04, AuAny, AuW, AuW, AuIn<16>), AUV(0xac, 7000c05, AuAny, AuW, AuW, AuW), AUV(0xbc, 7000c06, AuAny, AuW, AuW, AuW, AuW), AUV(0xa4, 7000c07, AuAny, AuW, AuW, AuW)});
    rpv_global(0x13d0db8) = ic_p(AU_A), rpv_global(0x1310e60) = r.next(), rpv_global(0x13d0e34) = r.next(), rpv_global(0x12f4b0c) = r.range(0, 2) ? r.next() : 0, rpv_global(0x1400304) = r.next();
    *arena<U>(IC_SELF + kept) = r.range(0, 2) ? ic_p(AU_D) : 0;
    U *const last = arena<U>(0x100), *const look = arena<U>(0x200);
    last[0] = r.range(0, 2) ? r.next() : r.range(0, 1) ? 0 : *(U *)0x1310e60;
    for (U i = 0x18; i < 0x28; i++) if (i < 0x1c || r.range(0, 1)) ((uint8_t *)last)[i] = (uint8_t)(r.range(0, 1) * r.range(1, 3));
    for (U i = 0; i < 16; i++) look[i] = last[i];
    if (r.range(0, 2) == 0) look[0] = last[0] ? 0 : *(U *)0x1310e60;
    for (int n = r.range(0, 2); n > 0; n--) { if (r.range(0, 1)) ((uint8_t *)look)[r.range(0x18, 0x1a)] = (uint8_t)r.range(0, 2); else look[r.range(0, 13)] = (U)r.range(-3, 900); }
}
#define AUC_9 AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW
#define AUC_LOOK(at, kept) {at, [](Rng &r) { auc_look(r, kept); }, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x200)), 0u; }, \
    {AU(499160, AuAny, AuW, AuIn<1>, AuIn<1>, AuIn<1>, AUC_9, AuW, AuW, AuW, AuW), AU(8534a0, AuAny, AuW, AuIn<1>, AUC_9, AuW, AuW, AuW, AuW, AuW, AuW), AU(cc1f30, AuFirst, AuOutW<1>, AuW, AuW, AuW, AuW, AuW, AuW), AU(cc1c60, AuAny, AuW), \
     AU(cc2090, AuAny, AuIn<1>), AUC(bce000, AuAny, AuW), AUC(bcdfc0, AuAt<AU_C>, AuW), AU(cd6480, AuAny, AuW), AU(cd75c0, AuAny, AuW), AUC(425920, AuAt<AU_B>), AU(9f8b40, AuAny, AuW, AuW, AuW)}, \
    {0x13d0db8, 0x1310e60, 0x13d0e34, 0x12f4b0c, 0x1400304, 0x14002fc}, 6000}
#else
    au_tests({
        AUC_NAMED(0x4c0850, ([](Rng &r) {
            auc_words(r, IC_SELF + 0x68, IC_SELF + 0x6c), *arena<U>(IC_SELF + 0xa8) = ic_p(AU_B), *arena<U>(AU_B + 4) = r.range(0, 3) ? ic_p(0x10910) : 0, rpv_global(0x13038f8) = r.range(0, 3) ? ic_p(0x10910) : 0;
        }), ({}), {0x13038f8}),
        AUC_NAMED(0xb87790, ([](Rng &r) { auc_words(r, IC_SELF + 0x58, IC_SELF + 0x5c), rpv_global(0x13d0218) = 1, rsr_ref(r, IC_SELF + 0x84, r.range(0, 3) ? ic_p(AU_B) : 0, 1, AU_D); }), ({AU(b92540, AuMaybe<0x10910>, AuW)}), {0x13d0218}),
        AUC_NAMED(0xa89bf0, ([](Rng &r) { auc_words(r, IC_SELF + 0xe0, IC_SELF + 0x68), rpv_global(0x12fdc8c) = r.range(0, 3) ? ic_p(0x10910) : 0; }), ({}), {0x12fdc8c}),
        AUC_NAMED(0x98da70, ([](Rng &r) { auc_words(r, IC_SELF + 0x144, IC_SELF + 0xec); }), ({{0x98a870, (void *)auc_owner}}), {}),
        {0x431450, [](Rng &r) {
             auc_sight(r, IC_SELF), au_floats(r, 0x100, 0x120, 9), *arena<U>(0x60) = (U)r.range(0, 7), *arena<U>(0x64) = (r.next() & ~0xffu) | (U)r.range(0, 1);
         }, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x60), arena<void>(0x100), arena<void>(0x110), *arena<U>(0x64)), 0u; }, {AU(430d00, AuAny, AuW, AuW, AuW, AuW)}, auc_camera(), 20000},
        {0x431fd0, [](Rng &r) {
             auc_sight(r, AU_C), au_floats(r, 0x100, 0x200, 9), *arena<U>(0x64) = (r.next() & ~0xffu) | (U)r.range(0, 1);
             *arena<U>(IC_SELF + 0x10) = (U)r.range(0, 6), *arena<U>(IC_SELF + 0x18) = ic_p(0x100);
             for (U i = 0; i < 8; i++) *arena<U>(0x118 + i * 0x20) = (U)r.range(0, 7), *arena<U>(0x11c + i * 0x20) = r.range(0, 5) ? r.next() : 0;
         }, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(AU_C), *arena<U>(0x64)), 0u; }, {AU(430d00, AuAny, AuW, AuW, AuW, AuW)}, auc_camera(), 10000},
        {AUC_MAP_ONLY(0xac0560), {AU(aad870, AuYes, AuW, AuW, AuW, AuW), AU(abeac0, AuAny, AuW), AU(ab4f90, AuAny, AuW, AuW), {0x7cbf50, (void *)auc_put_there}, AU(8055c0, AuAny, AuW, AuW), {0x805750, (void *)ra_no_handle}, AU(aae290, AuAny, AuW), AU(abf250, AuAny, AuW, AuW, AuW, AuW, AuW), AUC(85c890, AuAny)}, {0x13ce3bc, 0x13cdfe4}, 5000},
        {AUC_MAP_ONLY(0xabff60), {AU(aae2d0, AuAny, AuW, AuW), AU(abeac0, AuAny, AuW), AU(a9f090, AuMaybe<AU_B>, AuW, AuW), AU(abf250, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x13ce3bc, 0x13cdfe4}, 5000},
        {AUC_MAP(0xabd910), {AU(aad870, AuYes, AuW, AuW, AuW, AuW), AU(ab13f0, AuAny, AuW, AuW), AU(ab0c50, AuAny, AuW, AuW)}, {0x13ce3bc, 0x13cdfe4}, 5000},
        {0x5c6c80, [](Rng &r) { auc_kept(r, 0x12f56a8, IC_SELF + 0x1c8); }, AUC_ASKED, {AUC_KEPT(0x5c1d50), AUC(bcdfc0, AuMaybe<AU_C>, AuW), AU(5f27a0, AuAny, AuW, AuW, AuW, AuW), AU(5f1f20, AuAny, AuW, AuW)}, {0x12f56a8}, 2000},
        {0x56bd20, [](Rng &r) { auc_kept(r, 0x12f5638, IC_SELF + 0xd8); }, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {AUC_KEPT(0x560f00), AU(5d5730, AuAny, AuW, AuW), AU(5da750, AuAny, AuW, AuW)}, {0x12f5638}, 2000},
        {0xa9b800, [](Rng &r) { auc_kept(r, 0x13ce3d8, IC_SELF + 0x198); }, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, {AUC_KEPT(0xa9a440), AU(abff60, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x13ce3d8}, 2000},
        {0x9a7d90, [](Rng &r) { auc_kept(r, 0x1341354, IC_SELF + 0x70), rpv_global(0x10f0ce8) = ic_p(AU_B), *arena<U>(AU_B) = r.range(0, 2) ? r.next() : 0; }, AUC_ASKED, {AUC_KEPT(0x98bc00)}, {0x1341354, 0x10f0ce8}, 2000},
        {0x9d4c70, [](Rng &r) { auc_kept(r, 0x1341614, IC_SELF + 0x21c); }, AUC_ASKED, {AUC_KEPT(0x9d2640), AUC(9d4800, AuAny)}, {0x1341614}, 2000},
        {0xb7c9a0, [](Rng &r) { auc_kept(r, 0x13cee84, IC_SELF + 0x78), rpq_table(IC_SELF, AU_T + 0x100, {AUV(0x48, 7000c08, AuAny, AuW)}); }, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); },
         {AUC_KEPT(0xb1ecb0), AU(8055c0, AuAny, AuW, AuW), {0x805750, (void *)ra_no_handle}, AU(800860, AuAny, AuW), AU(b44910, AuAny, AuW)}, {0x13cee84}, 2000},
        AUC_DRAGGED(0xaea420, 0x2c, 0x10), AUC_DRAGGED(0xacf3a0, 0x2c, 0x10), AUC_DRAGGED(0xaebf50, 0x2c, 0x10), AUC_DRAGGED(0xad0710, 0x44, 0x18),
        AUC_LOOK(0x978e80, 0x78), AUC_LOOK(0x977770, 0x50), AUC_LOOK(0x979d00, 0x78), AUC_LOOK(0x974e60, 0x78),
    });
#endif
