// Long texts built up piece by piece (forever/src/rewrite/hand9t.cpp).
#if EQUIV_PART == 1
static void *__cdecl h9t_alloc(uint32_t size) {
    dev_note(0xbcdfc0, size);
    return h9p_take(size);
}
// (the game's own makers of texts run, on this memory)
static std::vector<std::pair<uint32_t, void *>> h9t_texts(std::vector<std::pair<uint32_t, void *>> more) {
    more.insert(more.end(), {{0xbcdfc0, (void *)h9t_alloc}, {0xbcdfd0, (void *)h9t_alloc}, {0xbce000, (void *)cheat_free}, {0xbce010, (void *)cheat_free_aligned}});
    return more;
}
static uint32_t h9t_sum(const uint8_t *from, uint32_t bytes) {
    uint32_t sum = bytes;
    for (uint32_t k = 0; k < bytes; k++) sum = sum * 31 + from[k];
    return sum;
}
static void __thiscall h9t_shown(void *self, int32_t level, uint32_t away, uint8_t *, void *, int32_t *shown, uint8_t *, uint32_t *) {
    dev_note(0x8611a0, h6_at(self)), dev_note(0x8611a0, level), dev_note(0x8611a0, away), dev_note(0x8611a0, *shown);
    *shown = (int32_t)(dev_next() % 5) - 1;
}
static void *__fastcall h9t_name(void **to, void *detail) {
    dev_note(0xbdb590, h6_at(detail));
    *to = ((void *(__thiscall *)(void *, const char *))0xbcf850)(h9p_take(16), "thing");
    return to;
}
static void *__thiscall h9t_thing(void *self, int32_t which) {
    dev_note(0x40be00, h6_at(self)), dev_note(0x40be00, which);
    return arena<void>(which & 1 ? 0x600 : 0x700);
}
static uint32_t __fastcall h9t_way(const uint32_t *v, void *m) {
    for (int k = 0; k < 3; k++) dev_note(0x8a08e0, v[k]);
    dev_note(0x8a08e0, h6_at(m));
    return dev_next() % 6;
}
static void *h9t_lines() { return arena<void>(0x50); }
static void __thiscall h9t_line(void *self, const uint32_t *a, const uint32_t *b, uint32_t c, uint32_t d) {
    dev_note(0x481620, h6_at(self)), dev_note(0x481620, c), dev_note(0x481620, d);
    for (int k = 0; k < 3; k++) dev_note(0x481620, a[k]), dev_note(0x481620, b[k]);
}
static int32_t __thiscall h9t_drops(void *self, int32_t which) {
    dev_note(0x94e000, h6_at(self)), dev_note(0x94e000, which);
    return which;
}
static void *h9t_views() { return arena<void>(0x8000); }
static uint32_t __fastcall h9t_operand(uint8_t source, uint32_t stage, char *name, char *inverted) {
    dev_note(0xcb1e50, source), dev_note(0xcb1e50, stage), dev_note(0xcb1e50, inverted != nullptr);
    name[0] = (char)('a' + (source & 0xf)), name[1] = (char)('0' + stage), name[2] = source & 0x20 ? 'A' : 0, name[3] = 0;
    if (inverted) inverted[0] = '-', inverted[1] = name[0], inverted[2] = name[1], inverted[3] = 0;
    return 0x100 | ((dev_next() % 60) != 0);
}
static void *h9t_com_table[4];
static uint32_t __stdcall h9t_release(void *self) {
    dev_note(2, h6_at(self));
    return 0;
}
static void *__stdcall h9t_bytes(void *self) {
    dev_note(3, h6_at(self));
    return (uint8_t *)self + 8;
}
static void *h9t_com() {
    void **made = (void **)h9p_take(16);
    h9t_com_table[2] = (void *)h9t_release, h9t_com_table[3] = (void *)h9t_bytes;
    made[0] = h9t_com_table;
    return made;
}
static uint32_t __thiscall h9t_compile(void *self, const uint32_t *const *text, void **code) {
    dev_note(0xcb1d50, h6_at(self)), dev_note(0xcb1d50, h9t_sum((const uint8_t *)(uintptr_t)(*text)[3], (*text)[1])), dev_note(0xcb1d50, (*text)[0]);
    if (dev_next() % 8) *code = h9t_com();
    return 0x100 | (dev_next() % 8 != 0);
}
static uint32_t __stdcall h9t_table(void *code, uint32_t a, uint32_t b, void **to) {
    dev_note(0xcfa130, h6_at(code)), dev_note(0xcfa130, a), dev_note(0xcfa130, b);
    if (dev_next() % 4) *to = h9t_com();
    return dev_next();
}
template <uint32_t TAG> static void *__thiscall h9t_take(void *self, void *what) {
    dev_note(TAG, h6_at(self)), dev_note(TAG, h6_at(what));
    return (uint8_t *)what + 4;
}
static void *__fastcall h9t_no_bytes(uint8_t own) {
    dev_note(0xbd0520, own);
    return ((void *(__thiscall *)(void *, const char *))0xbcfb10)(h9p_take(16), "");
}
#else
    {
        auto put = [](uint32_t at, uint32_t v) { arena<uint32_t>(at)[0] = v; };
        auto real = [](uint32_t at, float v) { arena<float>(at)[0] = v; };
        auto ptr = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };

        // Scenery::DescribeDetail: the thing at 0x100, its detail at 0x300, up to four levels (0x400), each with its mesh (0x800) and
        // the three parts of all the meshes (0x1000), whose corners are at 0x1800 and triangles at 0x1c00
        Test detail{0x865c40,
                    [put, real, ptr](Rng &r) {
                        h6_fresh(r);
                        put(0x2c, 0x4000);
                        put(0x8048, r.range(0, 1) ? ptr(0x2000) : 0);
                        for (uint32_t k = 0; k < 3; k++) real(0x8360 + 4 * k, r.real(-5, 5)), real(0x2160 + 4 * k, r.real(-5, 5));
                        put(0x80, r.range(0, 5) ? 1 : 0);
                        const int n = r.range(0, 12) ? r.range(1, 4) : 0;
                        put(0x10c, ptr(0x300)), put(0x110, r.range(0, 2)), put(0x314, n), put(0x318, ptr(0x340));
                        for (uint32_t k = 0; k < 16; k++) real(0x160 + 4 * k, r.real(-3, 3));
                        for (uint32_t k = 0; k < 8; k++) put(0x118 + 4 * k, r.range(0, 2) ? r.range(0, 9) : 0xffffffff);
                        for (uint32_t k = 0; k < 4; k++) {
                            const uint32_t level = 0x400 + 0x40 * k;
                            put(0x340 + 4 * k, ptr(level)), put(level, r.range(0, 2) ? (r.range(0, 1) ? 0 : 3) : r.range(0, 5)), real(level + 0x38, r.real(0.5f, 8) * (k + 1));
                            put(level + 8, ptr(0x800 + 0x80 * k)), put(level + 0x10, ptr(0x800 + 0x80 * (k ^ 1))), put(level + 0x14, ptr(0x800 + 0x80 * (k ^ 2)));
                            const uint32_t mesh = 0x800 + 0x80 * k;
                            put(mesh + 0x1c, r.range(0, 900)), put(mesh + 0x24, r.range(0, 3)), put(mesh + 0x28, ptr(0xf00 + 4 * r.range(0, 1)));
                            put(mesh + 0x44, r.range(0, 3)), put(mesh + 0x48, ptr(0xf00 + 4 * r.range(0, 1)));
                        }
                        for (uint32_t k = 0; k < 4; k++) put(0xf00 + 4 * k, ptr(0x1000 + 0x40 * r.range(0, 2)));
                        for (uint32_t k = 0; k < 3; k++) {
                            const uint32_t part = 0x1000 + 0x40 * k;
                            put(part + 0xc, r.range(0, 2) ? 2 : 1), put(part + 0x1c, 3 * r.range(0, 4)), put(part + 0x20, ptr(0x1800)), put(part + 0x24, ptr(0x1c00));
                        }
                        for (uint32_t k = 0; k < 72; k++) real(0x1800 + 4 * k, r.real(-4, 4));
                        for (uint32_t k = 0; k < 36; k++) put(0x1c00 + 4 * k, r.range(0, 7));
                        put(0x218, ptr(0x2400)), put(0x21c, r.range(0, 3));
                        for (uint32_t k = 0; k < 24; k++) put(0x2400 + 4 * k, r.range(0, 4) ? 0 : r.range(0, 60));
                    },
                    [](void *fn) {
                        *(void **)0x13429a8 = arena<uint32_t>(0x80)[0] ? arena<void>(0x8000) : nullptr;
                        *(void **)0x10ffa14 = arena<void>(0x60), *(void **)0x133a380 = arena<void>(0x70);
                        ((void(__thiscall *)(void *, void *, uint32_t))fn)(arena<void>(0x100), arena<void>(0x90), 1);
                        const uint32_t *text = arena<uint32_t *>(0x90)[0];
                        return Result{h9t_sum((const uint8_t *)(uintptr_t)text[3], text[1] * 2 + 2) + text[0]};
                    }};
        h6_with(detail,
                h9t_texts({{0xa63450, (void *)h9t_views}, {0x8611a0, (void *)h9t_shown}, {0xbdb590, (void *)h9t_name}, {0x40be00, (void *)h9t_thing}, {0x8a08e0, (void *)h9t_way},
                           {0x481560, (void *)h9t_lines}, {0x481620, (void *)h9t_line}, {0x94e000, (void *)h9t_drops}}),
                {0x13429a8, 0x10ffa14, 0x133a380});
        quick(detail);

        // ShaderCache::MakeStages: the stages at 0x100
        Test stages{0xcb3320,
                    [put](Rng &r) {
                        h6_fresh(r);
                        put(0x2c, 0x4000);
                        put(0x100, r.range(0, 1) ? r.next() : 0);
                        for (uint32_t k = 0; k < 4; k++) {
                            uint8_t *s = arena<uint8_t>(0x104 + 0xb * k);
                            s[0] = (uint8_t)(r.range(0, 4) ? (r.range(0, 2) ? 1 : 5) : 0);
                            const int kind = r.range(0, 9);
                            s[1] = (uint8_t)(kind == 0 ? 1 : kind < 3 ? 24 : kind == 3 ? r.range(0, 28) : r.range(2, 16));
                            s[5] = (uint8_t)(kind == 0 || r.range(0, 30) == 0 ? 1 : r.range(0, 12) ? r.range(2, 16) : r.range(24, 26));
                            for (int n : {2, 3, 4, 6, 7, 8}) s[n] = (uint8_t)(r.range(0, 5) | (r.range(0, 3) ? 0 : 0x10));
                        }
                    },
                    [](void *fn) { return Result{h6_at(((void *(__thiscall *)(void *, void *, void *))fn)(arena<void>(0x200), arena<void>(0x100), arena<void>(0x90)))}; }};
        h6_with(stages,
                h9t_texts({{0xcb1e50, (void *)h9t_operand}, {0xcb1d50, (void *)h9t_compile}, {0xcfa130, (void *)h9t_table}, {0xcba1f0, (void *)&h9t_take<0xcba1f0>}, {0xcb2fa0, (void *)&h9t_take<0xcb2fa0>},
                           {0xbd0520, (void *)h9t_no_bytes}}));
        quick(stages);
    }
#endif
