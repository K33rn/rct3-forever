// Noise by a cubic, a mesh between its times, a strip cut, a ball on a triangle, and the handles of what is moved (forever/src/rewrite/repeats_zzc.cpp).
#if EQUIV_PART == 1
static void noise_scene(Rng &r) {
    au_fresh(r, 0x18000), au_floats(r, 0x14000, 0x18000, 3);
    *arena<float>(0x60) = r.range(0, 3) ? r.real(-2, 2) : (float)r.range(-64, 64) / 64, *arena<float>(0x64) = r.range(0, 3) ? r.real(-2, 2) : (float)r.range(-64, 64) / 64;
}
static void *__fastcall noise_given(uint8_t *to) { return memcpy(to, arena<void>(0x14000), 0x4000); }
alignas(16) static uint8_t g_noise_sheet[0x100010];
static U sheet_call(void *fn) {
    memset(g_noise_sheet, 0x3c, sizeof g_noise_sheet);
    U sum = ((void *(__fastcall *)(void *))fn)(g_noise_sheet) == g_noise_sheet;
    for (U i = 0; i < sizeof g_noise_sheet / 4; i++) sum = (sum ^ ((const U *)g_noise_sheet)[i]) * 0x01000193u + (sum >> 15);
    return sum;
}
// ---- a mesh ----
static void __thiscall mesh_times(void *self, U which, U when, U round, float *share, U *a, U *b, U *c, U *d) {
    h6_note<0xcd0c60>((U)(uintptr_t)self, which, when, round & 0xff), *share = (float)(dev_next() % 1000) / 999;
    for (U *to : {a, b, c, d}) *to = ic_p(0x10800 + dev_next() % 32 * 4);
}
#define MESH_POINT(I) 0x13fe100 + (I) * 0x10, 0x13fe104 + (I) * 0x10, 0x13fe108 + (I) * 0x10, 0x13fe10c + (I) * 0x10
#define MESH_GLOBALS {0x13fe0f4, MESH_POINT(0), MESH_POINT(1), MESH_POINT(2), MESH_POINT(3), MESH_POINT(4), MESH_POINT(5), MESH_POINT(6), MESH_POINT(7), MESH_POINT(8), MESH_POINT(9)}
static void mesh_scene(Rng &r) {
    au_fresh(r, 0x11000);
    U *const self = arena<U>(IC_SELF);
    self[0] = (U)r.range(-1, 6), self[2] = (U)r.range(0, 5), self[3] = (U)r.range(0, 5), self[6] = ic_p(AU_A), self[9] = ic_p(AU_B);
    const auto one_of = [&](U many) { return (uint16_t)(many ? r.range(0, (int)many - 1) : 0); };
    for (U i = 0; i < 8; i++) arena<uint16_t>(AU_A + i * 12)[0] = one_of(self[2]), arena<uint16_t>(AU_A + i * 12)[1] = one_of(self[3]), au_floats(r, AU_A + i * 12 + 4, AU_A + i * 12 + 12, 2);
    au_floats(r, AU_B, AU_B + 0xc0, 3), au_floats(r, AU_C, AU_C + 0x40, 3), au_floats(r, 0x60, 0x68, 2), *arena<float>(0x68) = r.real(0, 1);
    for (U i = 0; i < 2; i++) *arena<U>(0x80 + i * 16) = (U)r.range(0, 2);
    rpv_global(0x13fe0f4) = r.range(0, 9) ? (U)r.range(0, 3) : r.range(0, 1) ? 4 : (U)-1;
    for (U at : std::vector<U> MESH_GLOBALS) if (at != 0x13fe0f4) *(float *)&rpv_global(at) = r.real(-3, 3);
}
static U mesh_call(void *fn) {
    return ((void(__thiscall *)(void *, void *, void *, U, void *, void *, void *))fn)(AU_SELF, arena<void>(0x80), arena<void>(0x90), *arena<U>(0x68), arena<void>(AU_C), arena<void>(0x60), arena<void>(AU_D)), 0u;
}
// ---- a strip ----
static void strip_scene(Rng &r) {
    au_fresh(r);
    const bool is_plain = r.range(0, 1);
    for (U i = 0; i < 5; i++) arena<float>(0x60)[i] = is_plain ? (float)r.range(-3, 3) : r.real(-3, 3);
}
// ---- a ball ----
static void ball_scene(Rng &r) {   // ball 0x60, way 0x70, corner 0x80, the edges 0x90 and 0xa0, how far it reaches 0xb0
    au_fresh(r);
    const auto at = [](U where) { return arena<float>(where); };
    const bool is_plain = r.range(0, 3) == 0;   // (whole numbers: along the edges, touching, beside)
    const auto some = [&](float most) { return is_plain ? (float)r.range(-(int)most, (int)most) : r.real(-most, most); };
    for (U i = 0; i < 3; i++) at(0x80)[i] = some(4), at(0x90)[i] = some(3), at(0xa0)[i] = some(3), at(0x70)[i] = some(6);
    if (is_plain && r.range(0, 1)) at(0x90)[2] = at(0xa0)[2] = 0;
    const float s = r.real(-0.6f, 1.6f), t = r.real(-0.6f, 1.6f);
    *at(0xb0) = is_plain ? (float)r.range(1, 3) : r.real(0.1f, 2);
    const float when = r.real(-0.2f, 1.1f);
    for (U i = 0; i < 3; i++) at(0x60)[i] = is_plain ? some(6) : at(0x80)[i] + s * at(0x90)[i] + t * at(0xa0)[i] - when * at(0x70)[i] + r.real(-0.7f, 0.7f);
    const int kind = r.range(0, 11);
    if (kind == 0) at(0x70)[0] = at(0x70)[1] = at(0x70)[2] = 0;                                     // still
    if (kind == 1) for (U i = 0; i < 3; i++) at(0x70)[i] = at(0x90)[i] * 2;                          // along an edge
    if (kind == 2) for (U i = 0; i < 3; i++) at(0x70)[i] = at(0xa0)[i] * -2;
    if (kind == 3) for (U i = 0; i < 3; i++) at(0x70)[i] = at(0xa0)[i] - at(0x90)[i];
    if (kind == 1 || kind == 2 || kind == 3) for (U i = 0; i < 3; i++) at(0x60)[i] = at(0x80)[i] + (kind == 2 ? at(0xa0)[i] : at(0x90)[i]) - at(0x70)[i] * r.real(0, 1.5f) + (is_plain ? 0 : r.real(-0.5f, 0.5f));
}
// ---- the handles ----
static void handles_scene(Rng &r) {
    au_fresh(r), au_floats(r, IC_SELF + 0x10, IC_SELF + 0x50, 5);
    *arena<U>(IC_SELF + 0x54) = (U)r.range(0, 2), *arena<U>(IC_SELF + 0x58) = ic_p(AU_A), *arena<U>(IC_SELF + 0x5c) = (U)r.range(0, 6), *arena<float>(AU_A + 0x198) = r.real(0, 9);
    for (U i = 0; i < 3; i++) rpv_global(0x1341ca8 + i * 0x1c) = r.next();
}
#else
    au_tests({
        {0x49ee80, noise_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, U, U))fn)(arena<void>(0x14000), arena<void>(0x70), *arena<U>(0x60), *arena<U>(0x64)), 0u; }, {}, {}, 20000},
        {0x49f810, noise_scene, sheet_call, {{0x49f7b0, (void *)&noise_given}}, {}, 12},
        {0xcd1660, mesh_scene, mesh_call, {{0xcd0c60, (void *)&mesh_times}}, MESH_GLOBALS, 20000},
        {0x95e900, strip_scene, [](void *fn) { return ((void(__fastcall *)(void *, void *, U, U, U, U, U))fn)(arena<void>(0x80), arena<void>(0x84), *arena<U>(0x60), *arena<U>(0x64), *arena<U>(0x68), *arena<U>(0x6c), *arena<U>(0x70)), 0u; }, {}, {}, 60000},
        {0xcd9840, ball_scene, [](void *fn) {
             return ((U(__fastcall *)(void *, void *, U, void *, void *, void *, void *, void *))fn)(arena<void>(0x60), arena<void>(0x70), *arena<U>(0xb0), arena<void>(0x80), arena<void>(0x90), arena<void>(0xa0), arena<void>(0xc0), arena<void>(0xd0)) & 0xff; }, {}, {}, 40000},
        {0x9f2f20, handles_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {AU(9eea50, AuAny, AuW, AuIn<16>, AuOut<16>), AUC(481560, AuAt<AU_B>), AU(481620, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW), AUC(cec500, AuAt<AU_C>), AU(cec560, AuAt<AU_D>, AuW, AuW, AuW, AuW), AU(cf0400, AuAny, AuW, AuIn<16>, AuW, AuW, AuW, AuW)},
         {0x1341ca8, 0x1341cc4, 0x1341ce0}, 10000},
    });
#endif
