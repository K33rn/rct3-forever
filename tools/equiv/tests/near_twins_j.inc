// Functions in several nearly equal versions, the tenth lot (forever/src/rewrite/near_twins_j.cpp), on what the files before have.
#if EQUIV_PART == 1
static U nj_bits(float f) { U u; memcpy(&u, &f, 4); return u; }
// groups of models: every buffer opened somewhere else, so that none is written over
static U __thiscall nj_open(void *self, U from, U count, U how) {
    h6_note<8>((U)(uintptr_t)self, from, count, how);
    return dev_next() % 6 ? ic_p(0x14000 + (*arena<U>(0x1cc00))++ * 0x400) : 0;
}
static U __thiscall nj_shape(void *all, U id) { h6_note<0x40c380>((U)(uintptr_t)all, id); return ic_p(0x1c580 + id % 2 * 8); }
template <int K> static void __fastcall nj_moved(U bones, const float *times, float opaque, const float *plus, const uint16_t *runs, U from, U *to) {
    for (U x : {(U)K, h6_at((void *)(uintptr_t)bones), nj_bits(times[0]), nj_bits(times[1]), nj_bits(opaque), nj_bits(plus[0]), nj_bits(plus[1]), h6_at(runs), h6_at((void *)(uintptr_t)from), h6_at(to)}) dev_note(0x10f2db0, x);
    to[0] = dev_next(), to[8] = dev_next();
}
static const std::vector<U> nj_ways = {0x10f2db0, 0x10f2db4, 0x10f2db8, 0x10f2dd0, 0x10f2dd4, 0x10f2dd8};
static void nj_groups(Rng &r, U lists, U boned_size) {
    nc_mesh(r);
    arena<void *>(0x1ca00)[2] = (void *)nj_open, *arena<U>(0x1cc00) = 0;
    void *const ways[] = {(void *)&nj_moved<0>, (void *)&nj_moved<1>, (void *)&nj_moved<2>, (void *)&nj_moved<8>, (void *)&nj_moved<9>, (void *)&nj_moved<10>};
    for (int i = 0; i < 6; i++) *(void **)(uintptr_t)nj_ways[i] = ways[i];
    *(U *)0x13d2888 = (U)r.range(0, 1), *(U *)0x12f46a4 = ic_p(0x1f90), *(U *)0x10ffa14 = ic_p(0x1f80);
    for (int i = 0; i < 16; i++) ((float *)0x10f2fa0)[i] = nt_real(r);
    nf_models(r, 0x1c700, 0), nf_models(r, 0x1c7c0, 0);
    const U hows[] = {0, 0, 2, 8, 0xa, 0x10, 0x20, 0x40, 0x30, 0x60, 0x70, 0x12, 5};
    for (int i = 0; i < 6; i++) arena<U>(0x1c700 + i * 0x40)[4] = hows[r.range(0, 12)] | (r.next() & ~0x7au & ~0xffu);
    for (int i = 0; i < 3; i++) {
        *arena<U>(0x1c7e4 + i * 0x40) = ic_p(0x1d500 + i * 0x20);
        for (int k = 0; k < 9; k++) arena<uint16_t>(0x1d500 + i * 0x20)[k] = (uint16_t)r.range(0, 5);
        *arena<U>(0x1c5a0 + i * 4) = ic_p(0x1c7c0 + r.range(0, 2) * 0x40), *arena<U>(0x1c5b0 + i * 4) = ic_p(0x1c5c0 + i * 8), *arena<uint16_t>(0x1c5c0 + i * 8) = (uint16_t)r.range(0, 2);
    }
    for (int k = 0; k < 2; k++) *arena<U>(0x1c580 + k * 8) = ic_p(0x1c600 + k * 0x60), *arena<U>(0x1c63c + k * 0x60) = ic_p(0x1c5a0), *arena<U>(0x1c640 + k * 0x60) = ic_p(0x1c5b0);
    for (int i = 0; i < 4; i++) {
        U *const s = arena<U>(0x1c200 + i * 0x60), *const b = arena<U>(0x1c500 + i * boned_size);
        const U model = 0x1c700 + (U)r.range(0, 2) * 0x40;
        for (int k = 4; k < 20; k++) ((float *)s)[k] = nt_real(r);
        s[0] = ic_p(model), s[20] = r.next(), s[21] = r.range(0, 3) && *arena<U>(model + 0x10) & 0x70 ? ic_p(0x1c400) : 0, *(float *)&s[22] = nf_opaque(r);
        b[0] = r.next(), b[1] = (U)r.range(0, 2);
        for (U k = 2; k < boned_size / 4; k++) b[k] = r.next();
        if (boned_size != 0x10) *(float *)&b[boned_size / 4 - 1] = nf_opaque(r);
    }
    for (int k = 0; k < 48; k++) arena<float>(0x1c400)[k] = nt_real(r);
    ic_self(0x1c) = ic_p(0x1c000), ic_self(0x20) = (U)r.range(-1, 3);
    for (int g = 0; g < 3; g++) {
        U *const w = arena<U>(0x1c000 + g * 0x58);
        for (int k = 0; k < 22; k++) w[k] = r.next();
        w[0] = (U)r.range(-1, 4);
        U *const still = w + lists / 4, *const boned = still + 8;
        const int from = r.range(0, 1);
        still[0] = ic_p(0x1c200 + from * 0x60), still[1] = (U)r.range(-1, 3), still[2] = (U)r.range(0, 20), still[3] = (U)r.range(0, 30);
        boned[0] = ic_p(0x1c500 + (1 - from) * boned_size), boned[1] = (U)r.range(-1, 3), boned[2] = (U)r.range(0, 20), boned[3] = (U)r.range(0, 30);
    }
}
static void nj_boned(Rng &r, U list, U size) {
    nj_groups(r, 0x10, size);
    *(U *)0x1103be0 = ic_p(0x1fa0), arena<U>(0x60)[0] = ic_p(IC_SELF);
    ic_self(list) = ic_p(0x1c500), ic_self(list + 0xc) = (U)r.range(-1, 4), ic_self(list + 0x10) = (U)r.range(0, 20), ic_self(list + 0x14) = (U)r.range(0, 30);
}
// flat pictures: now and then more than one lot of them, so all in memory of their own, and what was written noted as one number
static float nj_flats[0x8008][20];
static uint8_t nj_lot[2][0x60000 * 4];
static U __thiscall nj_lot_opened(void *self, U from, U count, U how) {
    h6_note<8>((U)(uintptr_t)self, from, count, how);
    const int k = self != arena<void>(ic_part_at(0));
    arena<U>(0x1cc00)[k] = count * (k ? 2 : 0x18);
    if (dev_next() % 6 == 0) return 0;
    memset(nj_lot[k], 0xcd, count * (k ? 2 : 0x18) + 0x40);
    return (U)(uintptr_t)nj_lot[k];
}
static void __thiscall nj_lot_closed(void *self) {
    h6_note<0xc>((U)(uintptr_t)self);
    const int k = self != arena<void>(ic_part_at(0));
    U sum = 0x811c9dc5;
    for (U i = 0; i < arena<U>(0x1cc00)[k] / 4 + 8; i++) sum = (sum ^ ((U *)nj_lot[k])[i]) * 0x01000193;
    dev_note(0xc, sum);
}
static void __thiscall nj_told(void *self, U shown) { h6_note<0x44>((U)(uintptr_t)self, shown, *(volatile uint8_t *)0x13d3173); }
static void nj_flat(Rng &r, U items, U count, bool lots) {
    static bool made = false;
    if (!made) {
        made = true;
        for (auto &f : nj_flats) { for (float &x : f) x = nt_real(r); ((U *)f)[8] = (U)r.range(0, 255); }
        for (int i = 0; i < 0x8008; i += 7) for (int k = 4; k < 7; k++) nj_flats[i][k] = k == 4 + i % 3 ? 1.0f : 0.0f;   // (along an axis)
    }
    nc_mesh(r);
    void **const t = arena<void *>(0x1ca00);
    t[2] = (void *)nj_lot_opened, t[3] = (void *)nj_lot_closed, t[0x11] = (void *)nj_told;
    *(U *)0x1106c88 = (U)r.range(0, 1), *(U *)0x13d3170 = r.next();
    const int many[] = {0x3ffe, 0x3fff, 0x4000, 0x4002, 0x7ffe, 0x7fff};
    ic_self(items) = (U)(uintptr_t)&nj_flats[r.range(0, 5)], ic_self(count) = lots && r.range(0, 60) == 0 ? (U)many[r.range(0, 5)] : (U)r.range(lots ? -1 : 0, 5);
    float *const up = arena<float>(0x1c000), *const colour = lots ? arena<float>(0x1c020) : arena<float>(0x68);
    const int axis = r.range(0, 5);
    for (int i = 0; i < 3; i++) up[i] = axis < 3 ? (float)(i == axis) : nt_real(r), colour[i] = (float)r.range(-1, 70) * 0.0149f;
    arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[5] = r.next();
    arena<U>(0x60)[1] = lots ? ic_p(0x1c020) : r.next();
}
// one made like another
static void nj_like(Rng &r, std::vector<U> slots, U text) {
    const U OTHER = 0x1d400;
    for (U i = 0; i < 0x100; i += 4) *arena<U>(OTHER + i) = r.next();
    nt_handles(), *(U *)0x13ce55c = *(U *)0x13ce450;
    for (U s : slots) ic_keep(r, IC_SELF + s + 4, true), ic_keep(r, OTHER + s + 4, true);
    for (U i = 0; i < 2; i++) arena<U>(0x1d300 + i * 0x10)[0] = (U)r.range(1, 2), arena<U>(0x1d300 + i * 0x10)[3] = ic_p(0x1d340 + i * 0x10);
    ic_self(text) = ic_p(0x1d300), *arena<U>(OTHER + text) = ic_p(0x1d300 + (r.range(0, 3) ? 0x10 : 0));
    arena<U>(0x60)[0] = r.range(0, 7) ? ic_p(OTHER) : ic_p(IC_SELF);
}
// three numbers and a button
static void *__cdecl nj_alloc(U size) {   // (never none for a text or a listener: the game doesn't look)
    dev_note(0xbcdfc0, size);
    return size > 0x10 && dev_next() % 5 == 0 ? nullptr : dev_take(size);
}
static void __thiscall nj_empty(U *to, U a) { dev_note(0xbd05b0, a), *to = nb_text(); }
template <U AT, class... A> static U __thiscall nj_titled(void *self, U **text, A... a) { h6_note<AT>((U)(uintptr_t)self, a...), nb_note(AT, *text); return dev_next(); }
static U __thiscall nj_button(void *self, U **title, U top, U **held, U how, const U *size, U scale, U a, U colour, U b, U c) {
    h6_note<0xc69cf0>((U)(uintptr_t)self, top, how, size[0], size[1], scale, a, colour, b, c), nb_note(0xc69cf0, *title);
    U *const l = *held;
    for (U x : {l[0], l[1], h6_at((void *)(uintptr_t)l[2])}) dev_note(0xc69cf0, x);
    if (dev_next() & 1) l[1]++;
    return dev_next();
}
// the end of a path
static void __thiscall nj_look(float *m, const float *ahead, const float *side) {
    for (int i = 0; i < 4; i++) dev_note(0xbed970, nj_bits(ahead[i])), dev_note(0xbed970, nj_bits(side[i]));
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) dev_note(0xbed970, nj_bits(m[i * 4 + k])), m[i * 4 + k] = ne_real(dev_next());
}
static void nj_path(Rng &r, U path, U turned) {
    ic_self(path) = ic_p(0x1c000), *arena<U>(0x1c028) = ic_p(0x1c040), *arena<U>(0x1c02c) = ic_p(0x1c050);
    *arena<uint8_t>(IC_SELF + turned) = (uint8_t)r.range(0, 2);
    const int same = r.range(0, 7);   // (now and then both sides in one place, or looking opposite ways)
    for (int s = 0; s < 2; s++) {
        arena<U>(0x1c040 + s * 0x10)[0] = (U)r.range(1, 4), arena<U>(0x1c040 + s * 0x10)[1] = ic_p(0x1c100 + s * 0x100);
        for (int i = 0; i < 36; i++) arena<float>(0x1c100 + s * 0x100)[i] = s && same < 2 ? (i % 9 < 3 ? 1.0f : -1.0f) * arena<float>(0x1c100)[i] : nt_real(r);
    }
    if (same < 2) *arena<U>(0x1c050) = *arena<U>(0x1c040);
    for (int i = 0; i < 16; i++) arena<U>(0x1d000)[i] = r.next();
    arena<U>(0x60)[0] = ic_p(0x1d000), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)(r.range(0, 1) * r.range(1, 255));
}
#else
    {
        const U NONE = 0x12f5544;
        const std::vector<std::pair<uint32_t, void *>> meshes = {{0xbec340, (void *)nc_vertices}, {0xbffb60, (void *)&nc_buffer<1>}, {0xbe8fe0, (void *)nc_mesh_made}, IC_T(cd63a0, U, U), {0x498840, (void *)nf_in_picture},
            {0x40c380, (void *)nj_shape}, IC_T(cc66b0), {0x425920, (void *)&ic_single<0x425920>}, IC_T(9f8b40, U, U), {0x42d200, (void *)nf_place_begun}, {0x42dea0, (void *)nf_place}};
        const std::vector<U> looks = {0x12f46a4, 0x10ffa14, 0x13d2888};
        const std::vector<std::pair<uint32_t, void *>> numbers = {{0xbcdfc0, (void *)nj_alloc}, {0xbcf850, (void *)nb_text_from}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, IC_T(cab640, U, U),
            IC_T(caab80, U, U, U, U, U, U, U), IC_T(cabc00, U, U, U, U, U, U, U), IC_T(cac0d0, U, U, U, U, U, U, U), IC_T(cac5a0, U, U, U, U, U, U, U), {0xbd05b0, (void *)nj_empty}, {0xc661d0, (void *)&nj_titled<0xc661d0, U, U>},
            {0xc69cf0, (void *)nj_button}};
        const std::vector<IcSlot> put_in = {IC_V(0, 0xbc, U)};
        auto row = [](Rng &r) { ic_self(0xe4) = ic_p(ic_part_at(r.range(0, 5))); for (int i = 0; i < 7; i++) arena<U>(0x60)[i] = r.next(); };
        const std::vector<std::pair<uint32_t, void *>> linked = {{0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {0xa14b70, (void *)&ne_put<0xa14b70>}, {0xa11350, (void *)&ne_put<0xa11350>}, IC_T(a0bc60)};
        auto line = [](Rng &r, U next) {
            nt_handles(), ne_line(r, next, next + 0x1c);
            for (int k = -1; k < 6; k++) *arena<uint8_t>((k < 0 ? IC_SELF : ic_part_at(k)) + 0x14c) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
        };
        const std::vector<std::pair<uint32_t, void *>> look = {{0xbed970, (void *)nj_look}};
        const std::vector<std::pair<uint32_t, void *>> like = {{0xbcdfc0, (void *)nj_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0x9d8210, (void *)&nc_same<0x9d8210, U>}, {0xae6130, (void *)&nc_same<0xae6130, U>},
            {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {0x98a770, (void *)&ne_put<0x98a770>}, {0xad8380, (void *)&ne_put<0xad8380>}};
        const std::vector<IcSlot> gone = {IC_V(0, 0, U)};
        const std::vector<U> ground = {0x12f46a4, 0x10ffa14, 0x13d2888, 0x1103be0}, marks = {0x1106c88, 0x13d3170};
        static const std::vector<NcCase> cases = {
            {{0x85a060, NONE, true, 0, {}, meshes, {}, [](Rng &r) { nj_boned(r, 0x114, 0x18); }, 'v'}, 'o', ground},
            {{0x859d60, NONE, true, 0, {}, meshes, {}, [](Rng &r) { nj_boned(r, 0xf4, 0x14); }, 'v'}, 'o', ground},
            {{0x858bb0, NONE, true, 0, {}, meshes, {}, [](Rng &r) { nj_boned(r, 0x94, 0xc); }, 'v'}, 'o', ground},
            {{0x857be0, NONE, true, 2, {}, meshes, {}, [](Rng &r) { nj_flat(r, 0x40, 0x4c, true); }, 'v'}, 't', marks},
            {{0x9686a0, NONE, true, 6, {}, meshes, {}, [](Rng &r) { nj_flat(r, 0x28, 0x24, false); }, 'v'}, 't', marks},
            {{0xad9a00, 0x13ce450, true, 1, {}, like, gone, [](Rng &r) { nj_like(r, {0x5c, 0x78, 0x94, 0xb0, 0xd0}, 0x54); }, 'v'}, 't', {0x13ce55c}},
            {{0xaf67e0, 0x13ce450, true, 1, {}, like, gone, [](Rng &r) { nj_like(r, {0x48, 0x64, 0x80, 0x9c}, 0x44); }, 'v'}, 't', {}},
            {{0x96d180, NONE, true, 0, {}, meshes, {}, [](Rng &r) { nj_groups(r, 0x20, 0x14); }, 'v'}, 't', looks},
            {{0x96c930, NONE, true, 0, {}, meshes, {}, [](Rng &r) { nj_groups(r, 0x10, 0x10); }, 'v'}, 't', looks},
            {{0xcace00, NONE, true, 7, {}, numbers, put_in, row, 'w'}, 't', {}},
            {{0xcaca70, NONE, true, 7, {}, numbers, put_in, row, 'w'}, 't', {}},
            {{0xa15ea0, 0x134269c, true, 0, {}, linked, {}, [=](Rng &r) { line(r, 0x110); }, 'v'}, 't', {}},
            {{0xa12990, 0x1342680, true, 0, {}, linked, {}, [=](Rng &r) { line(r, 0x120); }, 'v'}, 't', {}},
            {{0x5bebb0, NONE, true, 2, {}, look, {}, [](Rng &r) { nj_path(r, 0x258, 0x190); }, 'w'}, 't', {}},
            {{0x5cfda0, NONE, true, 2, {}, look, {}, [](Rng &r) { nj_path(r, 8, 0x30); }, 'w'}, 't', {}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : got;
            }};
            t1.iterations = 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id), globals.push_back(0x13d0db8);
            if (n.c.stubs[0].first == 0xbec340) {
                globals.insert(globals.end(), nj_ways.begin(), nj_ways.end());
                for (U i = 0; i < 16; i++) globals.push_back(0x10f2fa0 + i * 4);
            }
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
