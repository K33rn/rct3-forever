// What a light takes in, and drops drawn (forever/src/rewrite/hand9s.cpp).
#if EQUIV_PART == 1
static void __thiscall h9s_plane(void *plane, const uint32_t *a, const uint32_t *b, const uint32_t *c) {
    dev_note(0xc9b970, h6_at(plane));
    for (const uint32_t *p : {a, b, c})
        for (int k = 0; k < 3; k++) dev_note(0xc9b970, p[k]);
}
static void *__thiscall h9s_lock(void *buffer, uint32_t a, uint32_t n, uint32_t b) {
    dev_note(2, h6_at(buffer)), dev_note(2, a), dev_note(2, n), dev_note(2, b);
    return (dev_next() & 15) ? h9p_take(n * 0x38) : nullptr;
}
static void __thiscall h9s_gone(void *self, uint32_t how) { dev_note(0, h6_at(self)), dev_note(0, how); }
static void *h9s_table[4] = {(void *)h9s_gone, (void *)&h9p_note<1>, (void *)h9s_lock, (void *)&h9p_note<3>};
static void *h9s_shared() {
    uint32_t *b = (uint32_t *)dev_take(0x10);
    b[0] = (uint32_t)(uintptr_t)h9s_table, b[1] = 1 + (dev_next() & 1);
    return b;
}
static void *__fastcall h9s_buffer(int32_t n, uint32_t kind, uint32_t use) {
    dev_note(0xbec340, n), dev_note(0xbec340, kind), dev_note(0xbec340, use);
    return h9s_shared();
}
static void *__fastcall h9s_indices(int32_t n, uint32_t use) {
    dev_note(0xbffb60, n), dev_note(0xbffb60, use);
    return h9s_shared();
}
static void *__fastcall h9s_primitive(int32_t kind, void *buffer, void *indices, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h) {
    for (uint32_t v : {(uint32_t)kind, h6_at(buffer), h6_at(indices), b, c, d, e, f, g, h}) dev_note(0xbe8fe0, v);
    return h9s_shared();
}
static void __fastcall h9s_sines(const void *) { dev_note(0xcdf020, 1); }
typedef const uint32_t *H9sP;
static void *__thiscall h9s_plain(void *, H9sP picture, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *) {
    dev_note(0x431070, *picture);
    return arena<void>(0xe0);
}
static void *__thiscall h9s_bending(void *, H9sP picture, H9sP behind, H9sP how, H9sP matrix, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *) {
    dev_note(0x9143c0, *picture), dev_note(0x9143c0, *behind), dev_note(0x9143c0, *how);
    for (int k = 0; k < 16; k++) dev_note(0x9143c0, matrix[k]);
    return arena<void>(0xe4);
}
static void *__fastcall h9s_behind(uint32_t view) {
    dev_note(0x4828b0, view);
    return arena<void>(0xe8);
}
static void __thiscall h9s_material(void *device, uint32_t shader, void *made) { dev_note(0xb0, h6_at(device)), dev_note(0xb0, shader), dev_note(0xb0, h6_at(made)); }
static void __thiscall h9s_draw(void *device, void *drawing) { dev_note(0x44, h6_at(device)), dev_note(0x44, h6_at(drawing)); }
static void __thiscall h9s_a4(void *device, uint32_t a, uint32_t b) { dev_note(0xa4, h6_at(device)), dev_note(0xa4, a), dev_note(0xa4, b); }
static void *__thiscall h9s_get(void *device, uint32_t a) {
    dev_note(0xb4, h6_at(device)), dev_note(0xb4, a);
    return device;
}
// The painter at 0x800, four kinds of drop; up to five drops (0x1000) in the list at 0x100, its order at 0x180; looking at 0x90; the
// device at 0x300; the quarter of sines at 0x400
static void h9s_drops(Rng &r) {
    h6_fresh(r);
    auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
    auto real = [](uint32_t at, float v) { arena<float>(at)[0] = v; };
    auto ptr = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
    const int n = r.range(0, 5);
    put(0x100, ptr(0x1000)), put(0x104, n), put(0x10c, 4 * n), put(0x114, (r.next() & ~0xffu) | (r.range(0, 1) ? 1 : 0)), put(0x118, ptr(0x180));
    for (uint32_t k = 0; k < 3; k++) real(0x90 + 4 * k, r.real(-1, 1)), real(0x2c0 + 4 * k, r.real(-5, 5));
    if (r.range(0, 9) == 0) put(0x90, 0), put(0x98, 0);
    put(0x300, ptr(0x340)), put(0x330, ptr(0x700)), put(0x340 + 0x44, (uint32_t)(uintptr_t)(void *)h9s_draw), put(0x340 + 0xb0, (uint32_t)(uintptr_t)(void *)h9s_material);
    put(0x340 + 0xa4, (uint32_t)(uintptr_t)(void *)h9s_a4), put(0x340 + 0xb4, (uint32_t)(uintptr_t)(void *)h9s_get);
    for (uint32_t k = 0; k < 256; k++) real(0xc00 + 4 * k, r.real(0, 1));
    for (uint32_t k = 0; k < 16; k++) real(0x810 + 4 * k, r.real(0, 1));
    for (uint32_t k = 0; k < 5; k++) {
        const uint32_t d = 0x1000 + 0x80 * k;
        for (uint32_t c = 0; c < 3; c++) real(d + 4 * c, r.real(-20, 20)), real(d + 0x10 + 4 * c, r.real(-3, 3));
        const int odd = r.range(0, 9);
        if (odd == 0) put(d + 0x10, 0), put(d + 0x14, 0), put(d + 0x18, 0);
        else if (odd == 1) put(d + 0x10, 0), put(d + 0x18, 0);
        real(d + 0x28, r.real(0.05f, 1)), real(d + 0x30, r.real(-7, 7)), put(d + 0x40, r.range(0, 3)), put(d + 0x70, r.range(0, 3) ? 1 : 0);
        real(d + 0x44, r.range(0, 1) ? 0.0f : r.range(0, 5) ? r.real(0, 1) : r.real(-1, 0));
        put(d + 0x74, (r.next() & ~0xffu) | r.range(0, 1));
    }
    put(0x80, r.next()), put(0x84, 1), put(0x88, r.range(0, 3) ? 1 : 0);
}
static Result h9s_draw_drops(void *fn) {
    *(void **)0x13d0db8 = arena<void>(0x300), *(void **)0x12f018c = arena<void>(0x600);
    memcpy((void *)0x14002c0, arena<void>(0x2c0), 12), memcpy((void *)0x1400368, arena<void>(0xc00), 0x400);
    *(uint32_t *)0x1400768 = arena<uint32_t>(0x88)[0];
    ((void(__thiscall *)(void *, void *, uint32_t, void *, uint32_t))fn)(arena<void>(0x800), arena<void>(0x100), arena<uint32_t>(0x80)[0], arena<void>(0x90), arena<uint32_t>(0x84)[0]);
    return Result{*(uint32_t *)0x1400768};
}
#else
    {
        // ShadowLight::MakePlanes: the light at 0x100
        Test light{0xcd69c0,
                   [](Rng &r) {
                       h6_fresh(r);
                       auto real = [](uint32_t at, float v) { arena<float>(at)[0] = v; };
                       for (uint32_t k = 0; k < 20; k++) real(0x220 + 4 * k, r.real(-2, 2));
                       for (uint32_t k = 0; k < 2; k++) real(0x280 + 4 * k, r.real(-0.5f, 0.5f));
                       real(0x288, r.real(0.1f, 2)), real(0x28c, r.real(3, 60)), real(0x290, r.real(0.2f, 2)), real(0x294, r.real(0.5f, 2)), real(0x298, r.real(0.5f, 9)), real(0x2a0, r.real(0.5f, 3));
                       arena<uint8_t>(0x2a6)[0] = (uint8_t)(r.range(0, 1) ? 0 : r.next());
                   },
                   [](void *fn) {
                       ((void(__fastcall *)(void *))fn)(arena<void>(0x100));
                       return Result{};
                   }};
        h6_with(light, {{0xc9b970, (void *)h9s_plane}});
        quick(light);

        std::vector<uint32_t> drop_globals = {0x13d0db8, 0x12f018c, 0x14002c0, 0x14002c4, 0x14002c8, 0x1400768};
        for (uint32_t k = 0; k < 256; k++) drop_globals.push_back(0x1400368 + 4 * k);
        Test drops{0x9525d0, h9s_drops, h9s_draw_drops};
        h6_with(drops, {{0xbec340, (void *)h9s_buffer}, {0xbffb60, (void *)h9s_indices}, {0xbe8fe0, (void *)h9s_primitive}, {0x431070, (void *)h9s_plain}, {0xcdf020, (void *)h9s_sines}}, drop_globals);
        quick(drops);
        Test bending{0x954100, h9s_drops, h9s_draw_drops};
        h6_with(bending, {{0xbec370, (void *)h9s_buffer}, {0xbffb60, (void *)h9s_indices}, {0xbe8fe0, (void *)h9s_primitive}, {0x9143c0, (void *)h9s_bending}, {0x4828b0, (void *)h9s_behind}}, drop_globals);
        quick(bending);
    }
#endif
