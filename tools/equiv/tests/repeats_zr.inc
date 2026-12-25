// What a line meets (forever/src/rewrite/repeats_zr.cpp).
#if EQUIV_PART == 1
// Ground of some squares at IC_SELF, an eye at 0x60, its way at 0x70. Most steps up are none, and some squares have others to show.
static void met_ground(Rng &r) {
    au_fresh(r, 0x12000);
    U *const self = arena<U>(IC_SELF);
    const int wide = r.range(1, 5), deep = r.range(1, 5);
    *arena<uint8_t>(IC_SELF + 4) = (uint8_t)wide, *arena<uint8_t>(IC_SELF + 5) = (uint8_t)deep;
    float *const f = arena<float>(IC_SELF);
    f[3] = r.real(-3, 3), f[4] = r.real(-3, 3), f[5] = r.range(0, 1) ? 4 : r.real(1, 5), f[6] = r.range(0, 1) ? 4 : r.real(1, 5);
    self[9] = ic_p(0x10400), self[13] = ic_p(0x11000), self[10] = ic_p(0x10e00), self[11] = 8;
    const float level = r.real(-1, 1), steps = r.range(0, 2) ? 1.0f : 0.0f;
    const auto heights = [&](U at) {
        const float its = level + (r.range(0, 1) ? 0 : (float)r.range(-2, 2) * steps);
        for (U k = 0; k < 4; k++) *arena<float>(at + k * 4) = its + (r.range(0, 3) ? 0 : r.real(-1, 1));
    };
    for (U i = 0; i < 25; i++) {
        const U at = 0x10400 + i * 0x18, shown = 0x10800 + i * 0x18;
        heights(at), heights(shown), *arena<uint8_t>(at + 0x13) = (uint8_t)(r.range(0, 4) ? 0 : r.range(0, 15)), *arena<U>(at + 0x14) = r.range(0, 1) ? ic_p(shown) : 0;
    }
    for (U i = 0; i < 0x400; i++) *arena<U>(0x11000 + i * 4) = r.range(0, 3) ? 99 : (U)r.range(0, 7);
    for (U i = 0; i < 8; i++) {
        const U at = 0x10e00 + i * 0x10;
        *arena<uint8_t>(at + 1) = (uint8_t)r.range(0, 4), *arena<U>(at + 4) = r.range(0, 1) ? 99 : i + 1, *arena<float>(at + 8) = r.real(-3, 0), *arena<float>(at + 0xc) = r.real(0, 3);
    }
    float *const eye = arena<float>(0x60), *const way = arena<float>(0x70);
    const bool is_out = r.range(0, 2) == 0;
    eye[0] = f[3] + f[5] * (float)wide * (is_out ? r.real(-1, 2) : r.real(0, 1)), eye[2] = f[4] + f[6] * (float)deep * (is_out ? r.real(-1, 2) : r.real(0, 1)), eye[1] = level + r.real(-1, 4);
    way[0] = r.real(-3, 3), way[1] = r.real(-1.5f, 0.5f), way[2] = r.real(-3, 3);
    if (r.range(0, 9) == 0) way[r.range(0, 1) * 2] = 0;
    for (U i = 0x80; i < 0x90; i += 4) *arena<U>(i) = r.next();
    *arena<U>(0xa0) = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
// A block of cells at IC_SELF with triangles listed in some of them, mostly where they are.
static void met_block(Rng &r) {
    au_fresh(r, 0x12000);
    U *const self = arena<U>(IC_SELF);
    const int across = r.range(1, 4);
    self[1] = ic_p(AU_A), self[2] = r.range(0, 1) ? ic_p(AU_A) : ic_p(AU_B), self[3] = ic_p(AU_C), self[4] = (U)r.range(0, 9), self[20] = ic_p(AU_D);
    self[21] = r.range(0, 3) ? (U)r.range(0, 9) : 0x40000001 - (U)r.range(0, 2), self[22] = (U)across, self[24] = ic_p(0x10800), self[25] = ic_p(0x10a00);
    float *const low = arena<float>(IC_SELF + 0x20), *const high = arena<float>(IC_SELF + 0x30), *const size = arena<float>(IC_SELF + 0x40);
    for (int k = 0; k < 3; k++) low[k] = r.real(-3, 0), size[k] = r.range(0, 1) ? 4 : r.real(1, 5), high[k] = low[k] + size[k];
    au_floats(r, AU_B, AU_B + 0x200, 4);
    for (U i = 0; i < 30; i++) for (int k = 0; k < 3; k++) arena<float>(AU_A + i * 0x10)[k] = low[k] + size[k] * r.real(-0.1f, 1.1f);
    for (U i = 0; i < 36; i++) *arena<U>(AU_C + i * 4) = (U)r.range(0, 29);
    U listed = 0;
    const bool is_full = r.range(0, 1) != 0;
    for (int i = 0; i < across * across * across; i++) {
        *arena<U>(0x10800 + (U)i * 4) = listed;
        for (int n = is_full ? r.range(0, 6) : r.range(0, 5) == 0; n > 0; n--) *arena<U>(0x10a00 + listed++ * 4) = (U)r.range(0, 11);
    }
    *arena<U>(0x10800 + (U)(across * across * across) * 4) = listed;
    float *const eye = arena<float>(0x60), *const way = arena<float>(0x70);
    const int out = r.range(0, 1) ? r.range(0, 2) : 3;
    for (int k = 0; k < 3; k++) {
        eye[k] = low[k] + size[k] * (k == out || r.range(0, 9) == 0 ? r.real(-1, 2) : r.real(0, 1)), way[k] = r.real(-1, 1);
        if (r.range(0, 7) == 0) way[k] = 0;
        // (the cell it is in, for the one that is told)
        const int cell = (int)floorf((eye[k] - low[k]) / size[k] * (float)across);
        *arena<int>(0x90 + (U)k * 4) = cell < 0 ? 0 : cell >= across ? across - 1 : cell;
    }
    if (way[0] == 0 && way[1] == 0 && way[2] == 0) way[2] = 1;   // (nor does one that goes nowhere)
    for (U k : {0u, 1u}) *arena<uint8_t>(IC_SELF + 0x14 + k) = (uint8_t)(way[2] != 0 && r.range(0, 1));   // (one that goes round without end does not come back)
    if (fabsf(way[2]) < 0.05f && way[2] != 0) way[2] = 0.05f;
    *arena<float>(0x80) = r.real(0, 9);
}
#define MET_STEP(name) static U name(void *fn)
MET_STEP(met_call_ground) { return ((U(__thiscall *)(void *, void *, void *, void *, void *, void *, void *, void *, U))fn)(AU_SELF, arena<void>(0x60), arena<void>(0x70), arena<void>(0x100), arena<void>(0x110), arena<void>(0x120), arena<void>(0x121), arena<void>(0x122), *arena<U>(0xa0)) & 0xff; }
MET_STEP(met_call_entered) { return ((U(__thiscall *)(void *, void *, void *, void *, void *, void *, void *))fn)(AU_SELF, arena<void>(0x60), arena<void>(0x70), arena<void>(0x100), arena<void>(0x104), arena<void>(0x120), arena<void>(0x121)) & 0xff; }
MET_STEP(met_call_block) { return ((U(__thiscall *)(void *, void *, void *, void *, void *))fn)(AU_SELF, arena<void>(0x60), arena<void>(0x70), arena<void>(0x100), arena<void>(0x110)) & 0xff; }
MET_STEP(met_call_cells) { const U *a = arena<U>(0x90); return ((U(__thiscall *)(void *, U, U, U, void *, void *, void *, void *))fn)(AU_SELF, a[0], a[1], a[2], arena<void>(0x60), arena<void>(0x70), arena<void>(0x100), arena<void>(0x110)) & 0xff; }
#else
    au_tests({
        {0x8bc700, met_ground, met_call_entered, {}, {}, 20000},
        {0x8c5360, met_ground, met_call_ground, {}, {}, 40000},
        {0x95fce0, met_block, met_call_cells, {}, {}, 30000},
        {0x960e90, met_block, met_call_block, {}, {}, 30000},
        {0xbd5c70, [](Rng &r) { au_fresh(r), au_floats(r, 0x60, 0x70, 3); }, [](void *fn) { const float *a = arena<float>(0x60); return ((void(__thiscall *)(void *, void *, float, float, float, float))fn)(AU_SELF, arena<void>(AU_A), a[0], a[1], a[2], a[3]), 0u; },
         {AU(bd5360, AuAny, AuW, AuOut<32>, AuW, AuW, AuW, AuW)}, {}, 5000},
    });
#endif
