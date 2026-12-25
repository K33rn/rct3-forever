// Where a line meets the water of a square, light bent through a pane, specks thrown out, and markers (forever/src/rewrite/repeats_zze.cpp).
#if EQUIV_PART == 1
// ---- the water ----
extern "C" U water_line_seen(const U *from, const U *side, const U *corner, const U *way, const U *other, float *how_far) {
    h6_note<0x93d140>((U)(uintptr_t)from, (U)(uintptr_t)way);
    rpx_words<0x93d141, 3>(corner), rpx_words<0x93d142, 3>(side), rpx_words<0x93d143, 3>(other);
    *how_far = (float)(dev_next() % 5);
    return dev_next() & 0xffffff01;
}
extern "C" __attribute__((naked)) void water_line_regs() {
    __asm__("pushl 8(%esp)\n\tpushl 8(%esp)\n\tpushl %esi\n\tpushl %edi\n\tpushl %ecx\n\tpushl %eax\n\tcalll _water_line_seen\n\taddl $24, %esp\n\tret $8");
}
enum : U { WET_GROUND = AU_B, WET_SQUARES = 0x11000, WET_HALVES = 0x11800, WET_WATER = 0x12800 };
static void wet_scene(Rng &r) {
    au_fresh(r, 0x12c00);
    *arena<U>(AU_D + 0x54) = ic_p(WET_GROUND), *arena<U>(WET_GROUND + 0x24) = ic_p(WET_SQUARES);
    const U wide = (U)r.range(1, 6), row = (U)r.range(0, 5), column = (U)r.range(0, 5);
    *arena<uint8_t>(WET_GROUND + 4) = (uint8_t)wide, *arena<uint8_t>(IC_SELF + 0x58) = (uint8_t)(r.range(0, 1) ? wide : r.range(1, 6)), *arena<U>(IC_SELF + 0x5c) = ic_p(WET_HALVES);
    au_floats(r, WET_GROUND + 0xc, WET_GROUND + 0x1c, 9), au_floats(r, WET_SQUARES, WET_SQUARES + 0x800, 9), au_floats(r, WET_WATER, WET_WATER + 0x40, 9);
    for (U i = 0; i < 0x80; i++) *arena<U>(WET_HALVES + i * 0x18 + 4) = r.range(0, 12) ? ic_p(WET_WATER) : 0, *arena<U>(WET_HALVES + i * 0x18 + 0x14) = (U)r.range(1, 7);
    *arena<U>(0x60) = column | row << 8 | (U)r.range(0, 1) << 16 | r.next() << 24;
}
// ---- the pane ----
static float __cdecl pane_chance() { dev_note(0x475180, 0); const U n = dev_next(); return n % 3 ? (float)(n % 1001) / 1000 : 0.5f; }
static U __thiscall pane_hit(U self, float *at, float *way, float *distance, float *face) {
    h6_note<0x960e90>(self), rpx_words<0x960e91, 3>(at), rpx_words<0x960e92, 3>(way), rpx_words<0x960e93, 1>(distance);
    *distance = rpx_float() / 40;
    const U kind = dev_next() % 8;
    for (int k = 0; k < 3; k++) face[k] = kind == 0 ? 0 : kind == 1 ? (k == 2 ? 1.0f : 0) : rpx_float() / 100;
    return dev_next() % 5 ? 0xff01 : 0xff00;
}
static void pane_scene(Rng &r) {
    au_fresh(r);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(1, 5), a[1] = (U)r.range(0, 30) ? (U)r.range(1, 3) : 0;
    a[2] = (U)r.range(-2, 2), a[3] = a[2] + (U)r.range(-1, 2), a[4] = (U)r.range(-2, 2), a[5] = a[4] + (U)r.range(-1, 2);
    *arena<float>(0x78) = r.range(0, 3) ? r.real(0, 1) : 0, *arena<float>(0x7c) = r.real(0.5f, 2);
}
// ---- the specks ----
static float __cdecl speck_chance() { dev_note(0x475180, 0); const U n = dev_next(); return n % 3 ? (float)(n % 1001) / 1000 : 0.5f; }
static void __thiscall speck_added(U self, U *at, U *speed, U *rows, U none, U passed) {
    h6_note<0x9c7340>(self, none, passed), rpx_words<0x9c7341, 3>(at), rpx_words<0x9c7342, 3>(speed);
    for (int k = 0; k < 3; k++) rpx_words<0x9c7343, 3>(rows + k * 4);
}
static void specks_scene_zze(Rng &r) {
    au_fresh(r), au_floats(r, IC_SELF, IC_SELF + 0xa0, 2);
    float *const self = arena<float>(IC_SELF);
    const int many = r.range(0, 9) ? r.range(1, 7) : r.range(-1, 0);
    self[0x58 / 4] = r.real(-5, 5), self[0xc0 / 4] = r.real(0.1f, 1), self[0xa8 / 4] = self[0xc0 / 4] * (float)many, self[0x5c / 4] = self[0x58 / 4] + self[0xa8 / 4];
    *arena<U>(IC_SELF + 0xbc) = (U)many, *arena<U>(IC_SELF + 0x84) = (U)r.range(0, 1);
    for (U at : {0x6cu, 0x70u}) *arena<float>(IC_SELF + at) = r.range(0, 3) ? r.real(0, 2) : r.range(0, 1) ? 0 : -1;
    for (U at : {AU_A, AU_B}) au_floats(r, at, at + 0x60, 2);
    const float length = self[0xa8 / 4], one = self[0x58 / 4] + r.real(-0.4f, 1.1f) * length, two = one + r.real(0, 1.2f) * length;
    *arena<float>(AU_A) = r.range(0, 9) ? one : self[0x58 / 4], *arena<float>(AU_B) = r.range(0, 9) ? two : self[0x5c / 4];
    *arena<float>(0x60) = r.real(-2, 2);
}
// ---- the markers ----
static void marked_scene(Rng &r) {
    au_fresh(r), au_floats(r, AU_A, AU_A + 18 * 0x20, 20);
    if (r.range(0, 5) == 0) for (U i = 1; i < 18; i++) if (r.range(0, 1)) memcpy(arena<U>(AU_A + i * 0x20), arena<U>(AU_A), 0x20);
    for (U i = 0; i < 18; i++) arena<U>(AU_C)[i] = ic_p(AU_A + i * 0x20);
    *arena<U>(IC_SELF) = (U)r.range(1, 5), *arena<U>(IC_SELF + 0xc) = ic_p(AU_C);
}
#else
    au_tests({
        {0x941090, wet_scene, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *, void *, U))fn)(AU_SELF, arena<void>(AU_A), arena<void>(AU_A + 0x20), arena<void>(AU_A + 0x40), *arena<U>(0x60)); },
         {{0x93d140, (void *)&water_line_regs}, AUC(40a090, AuAt<AU_D>), AU(800860, AuAny, AuW)}, {}, 40000},
        {0x9619f0, pane_scene, [](void *fn) { const U *a = arena<U>(0x60); const float *f = arena<float>(0x78); return ((void(__fastcall *)(void *, void *, U, U, U, U, U, U, float, float))fn)(AU_SELF, arena<void>(AU_A), a[0], a[1], a[2], a[3], a[4], a[5], f[0], f[1]), 0u; },
         {{0x960e90, (void *)&pane_hit}, {0x475180, (void *)&pane_chance}}, {}, 30000},
        {0x9cbdf0, specks_scene_zze, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, float))fn)(AU_SELF, arena<void>(AU_A), arena<void>(AU_B), *arena<float>(0x60)), 0u; },
         {{0x475180, (void *)&speck_chance}, {0x9c7340, (void *)&speck_added}}, {}, 30000},
        {0xa6ca10, marked_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_D)), 0u; }, {}, {}, 60000},
    });
#endif
