// Functions in several nearly equal versions, the sixth lot (forever/src/rewrite/near_twins_f.cpp), on what the files before have.
#if EQUIV_PART == 1
static void nf_models(Rng &r, U at, U how) {   // three, 0x40 bytes apart, their vertices at 0x1d000 and numbers at 0x1d400
    for (int i = 0; i < 3; i++) {
        U *const m = arena<U>(at + i * 0x40);
        const float looks = r.range(0, 1) ? 0.4f : 0.01f;   // (small ones are walls, by the third axis not looking up)
        m[4] = how ? (r.next() & ~0x507au) | how : 0, m[6] = (U)r.range(0, 6), m[7] = (U)r.range(0, 9), m[8] = ic_p(0x1d000 + i * 0x100), m[9] = ic_p(0x1d400 + i * 0x40);
        for (int v = 0; v < 6; v++) {
            float *const p = arena<float>(0x1d000 + i * 0x100 + v * 0x24);
            for (int k = 0; k < 9; k++) p[k] = nt_real(r) * (k > 2 && k < 6 ? looks : 1.0f);
            ((U *)p)[6] = r.next();
        }
        for (int k = 0; k < 9; k++) arena<U>(0x1d400 + i * 0x40)[k] = (U)r.range(0, 5);
    }
}
static float nf_opaque(Rng &r) { return r.range(0, 1) ? (float)r.range(-1, 11) * 0.1f : (float)(r.next() >> 8) * 5.9604645e-8f; }
static void nf_pieces(Rng &r, U counts) {
    nc_mesh(r);
    arena<void *>(0x1ca00)[0xa4 / 4] = (void *)&h6tv<0xa4, U, U>;
    *(U *)0x12f018c = ic_p(0x1cc00), *arena<U>(0x1cc24) = ic_p(0x1cc40), *arena<uint8_t>(0x1cc42) = (uint8_t)r.range(0, 1);
    nf_models(r, 0x1c700, 0);
    for (int i = 0; i < 3; i++) {
        *arena<U>(0x1cc80 + i * 4) = ic_p(0x1c100 + i * 0x100), *arena<U>(0x1c16c + i * 0x100) = ic_p(0x1c700 + r.range(0, 2) * 0x40), *arena<float>(0x1c18c + i * 0x100) = nf_opaque(r);
        for (int k = 0; k < 16; k++) arena<float>(0x1c120 + i * 0x100)[k] = nt_real(r);
    }
    ic_self(counts) = (U)r.range(0, 20), ic_self(counts + 4) = (U)r.range(0, 30);
    arena<U>(0x60)[0] = ic_p(0x1cc80), arena<U>(0x60)[1] = (U)r.range(0, 3);
}
static void nf_waiting(Rng &r, U list) {
    nc_mesh(r);
    const U ways[] = {0x1000, 0x1000, 0x5000, 0x5000, 0x5000, 2, 8, 0xa, 0x10, 0x20, 0x40, 0x1000000};
    nf_models(r, 0x1c700, ways[r.range(0, 11)]);
    if (r.range(0, 1)) arena<U>(0x1c710)[0] = ways[r.range(0, 11)];
    ic_self(list) = ic_p(0x1c100), ic_self(list + 0xc) = (U)r.range(0, 3), ic_self(list + 0x10) = (U)r.range(0, 20), ic_self(list + 0x14) = (U)r.range(0, 30);
    for (int i = 0; i < 3; i++) {
        U *const w = arena<U>(0x1c100 + i * 0x60);
        for (int k = 0; k < 20; k++) ((float *)w)[k] = nt_real(r) * (k > 15 ? 1.0f : 0.8f);
        w[0] = ic_p(0x1c700 + r.range(0, 2) * 0x40), w[20] = r.next(), w[21] = r.next(), w[22] = r.range(0, 3) ? ic_p(0x1c300) : 0, *(float *)&w[23] = nf_opaque(r);
    }
    for (int k = 0; k < 48; k++) arena<float>(0x1c300)[k] = nt_real(r);
    for (U g : {0x10f2fa0u, 0x10f2fb4u}) *(float *)(uintptr_t)g = nt_real(r);
    *(U *)0x1103be0 = ic_p(0x1f80), *(U *)0x12f46a4 = ic_p(0x1f90);
    arena<U>(0x60)[0] = ic_p(IC_SELF);
}
static void __thiscall nf_place_begun(U *place) { for (int i = 0; i < 5; i++) place[i] = 0; dev_note(0x42d200, 1); }
static void __thiscall nf_place(void *self, float *place, U picture, U how) { h6_note<0x42dea0>((U)(uintptr_t)self, picture, how); for (int i = 0; i < 5; i++) place[i] = ne_real(dev_next()); }
static void __thiscall nf_in_picture(void *self, U picture, float *times, float *plus) {
    h6_note<0x498840>((U)(uintptr_t)self, picture);
    for (int i = 0; i < 2; i++) times[i] = ne_real(dev_next()), plus[i] = ne_real(dev_next());
}
static void *__cdecl nf_many(U size) { dev_note(0xbcdfd0, size); void *const p = dev_take(size); if (size > 0x100) dev_take(0x100); return p; }
static void __fastcall nf_sorted(U count, U *triangles, const U *corners, const U *axis) {
    dev_note(0xcdf690, count), dev_note(0xcdf690, h6_at(triangles)), dev_note(0xcdf690, h6_at(corners));
    for (int i = 0; i < 3; i++) dev_note(0xcdf690, axis[i]);
    if ((int32_t)count > 1) for (int n = 0; n < 3; n++) { const U a = dev_next() % count, b = dev_next() % count; for (int i = 0; i < 8; i++) { const U t = triangles[a * 8 + i]; triangles[a * 8 + i] = triangles[b * 8 + i], triangles[b * 8 + i] = t; } }
}
static void nf_shape(Rng &r) {
    const int n = r.range(1, 8), m = r.range(0, 29);
    ic_self(0x18) = (U)n, ic_self(0x1c) = (U)m, ic_self(0x20) = ic_p(0x1c000), ic_self(0x24) = ic_p(0x1c400);
    for (int i = 0; i < n * 11; i++) arena<float>(0x1c000)[i] = nt_real(r);
    for (int i = 0; i < 0x80; i++) arena<uint16_t>(0x1c400)[i] = (uint16_t)r.range(0, n - 1);
}
// files' places: each thing one, their lock at 0x1f80, the ways of opening at 0x1c100
template <U AT> static U __thiscall nf_inner(void *self, U **path) { h6_note<AT>((U)(uintptr_t)self), nb_note(AT, *path); return dev_next() % 3 ? 0 : ic_p(ic_part_at(dev_next() % 6)); }
static U *__thiscall nf_start(U **path, U *to, U from, U length) { nb_note(0xbd0e90, *path), dev_note(0xbd0e90, from), dev_note(0xbd0e90, length), *to = nb_text(); return to; }
static U __fastcall nf_other(void *name, U **start) { dev_note(0xc167c0, h6_at(name)), nb_note(0xc167c0, *start); return dev_next() % 2 ? dev_next() : 0; }
template <U AT, class... A> static U __thiscall nf_own(void *self, U **path, A... a) { h6_note<AT>((U)(uintptr_t)self, a...), nb_note(AT, *path); return (dev_next() & ~0xffu) | (dev_next() % 4 == 0); }
static void __thiscall nf_how(U *how, U **folder, U a, U b) { nb_note(0xc51580, *folder), dev_note(0xc51580, a), dev_note(0xc51580, b), how[0] = dev_next(); }
static void __thiscall nf_how_gone(U *how) { dev_note(0xc51600, how[0]); }
static U __thiscall nf_file(void *self, U **folder, U *how) { h6_note<0x5000000>((U)(uintptr_t)self, how[0]), nb_note(0x5000000, *folder); return dev_next() % 3 ? ic_p(ic_part_at(dev_next() % 6)) : 0; }
static U __thiscall nf_opened(void *way, U place, U file, U **with) { h6_note<0x5000001>((U)(uintptr_t)way, place, file), nb_note(0x5000001, *with); return dev_next() % 4 ? 0 : ic_p(ic_part_at(dev_next() % 6)); }
static void __fastcall nf_file_gone(U *file, U how) { dev_note(0xc54720, *file), dev_note(0xc54720, how); }
static void nf_places(Rng &r) {
    U *const lock = arena<U>(0x1f80), *const text = arena<U>(0x1c000), *const ways = arena<U>(0x1c100);
    lock[0] = ic_p(0x1fa0), arena<void *>(0x1fa0)[1] = (void *)&h6tv<0x6000004>, arena<void *>(0x1fa0)[2] = (void *)&h6tv<0x6000008>;
    ic_self(0x18) = ic_p(0x1f80);
    for (int k = 0; k < 6; k++) ic_part(k, 0x18) = ic_p(0x1f80), ic_part(k, 0x14) = ic_p(0x1c080 + k * 0x10), *arena<U>(0x1c084 + k * 0x10) = (U)r.range(0, 9);
    text[0] = 1, text[1] = (U)r.range(0, 8), text[3] = ic_p(0x1c020), arena<U>(0x60)[0] = ic_p(0x68), *arena<U>(0x68) = ic_p(0x1c000), arena<U>(0x60)[1] = r.next();
    for (int i = 0; i < 24; i++) arena<char>(0x1c020)[i] = "\\/ab\\"[r.range(0, 4)];
    *(U *)0x13e33a8 = r.range(0, 4) ? ic_p(0x1c100) : 0, ways[0] = ic_p(0x1c110);
    const int n = r.range(0, 3);
    for (int i = 0; i <= n; i++) { U *const w = arena<U>(0x1c110 + i * 0x10); w[0] = i < n ? ic_p(0x1c120 + i * 0x10) : 0, w[2] = ic_p(0x1c180 + i * 8), *arena<U>(0x1c180 + i * 8) = ic_p(0x1c1c0); }
    *arena<void *>(0x1c1c0) = (void *)nf_opened;
}
template <U AT> static void __thiscall nf_put(U *slot, const U *from) {   // (always there afterwards)
    ne_put<AT>(slot, from);
    slot[5] = from[5] >= ic_p(IC_OBJECTS) && from[5] < ic_p(0x7000) ? from[5] : ic_p(ic_part_at(dev_next() % 6));
}
static const uint8_t *__thiscall nf_what(void *self) { h6_note<0xbb5160>((U)(uintptr_t)self); *arena<uint8_t>(0x1f01) = (uint8_t)(dev_next() % 4); return arena<uint8_t>(0x1f00); }
static const uint8_t *__thiscall nf_which(void *self) { h6_note<0xbb5190>((U)(uintptr_t)self); *arena<uint8_t>(0x1f00) = (uint8_t)(10 + dev_next() % 3); return arena<uint8_t>(0x1f00); }
static void nf_guest(Rng &r, U what, U shown) {
    nt_handles();
    ic_keep(r, IC_SELF + 0xec, true), ic_keep(r, IC_SELF + shown + 4, true);
    auto text = [&] { return ic_p(0x1c800 + r.range(0, 3) * 0x40); };
    for (int k = 0; k < 4; k++) { U *const t = arena<U>(0x1c800 + k * 0x40); t[0] = (U)r.range(1, 3), t[1] = 2, t[3] = ic_p(0x1c820 + k * 0x40); }
    for (int k = 0; k < 6; k++) ic_part(k, 0xb4) = text(), ic_part(k, 0xb8) = text();
    ic_self(what - 8) = text(), ic_self(what - 4) = text(), ic_self(what) = ic_p(0x1d300), ic_self(0x2c) = r.next();
    if (shown != 0x1ec) ic_self(0x1f0) = r.next();
    for (U at : {0u, 8u, 0x28u}) *arena<U>(0x1d300 + at) = ic_p(0x1d340 + at), *arena<U>(0x1d340 + at) = r.next();
    arena<U>(0x60)[0] = ic_p(ic_part_at(r.range(0, 5)));
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        const std::vector<std::pair<uint32_t, void *>> meshes = {{0xbec340, (void *)nc_vertices}, {0xbffb60, (void *)&nc_buffer<1>}, {0xbe8fe0, (void *)nc_mesh_made}, IC_T(cd63a0, U, U),
            {0x42d200, (void *)nf_place_begun}, {0x42dea0, (void *)nf_place}, {0x498840, (void *)nf_in_picture}};
        const std::vector<U> looks = {0x12f46a4, 0x1103be0, 0x10f2fa0, 0x10f2fb4, 0x13d0db8};
        const std::vector<std::pair<uint32_t, void *>> shapes = {{0xbcdfd0, (void *)nf_many}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xcdf690, (void *)nf_sorted}};
        auto files = [](U own, void *does) {
            return std::pair<std::vector<std::pair<uint32_t, void *>>, std::vector<IcSlot>>{
                {{0xbe84f0, (void *)&nf_inner<0xbe84f0>}, {0xbd0e90, (void *)nf_start}, {0xc167c0, (void *)nf_other}, {0xc51580, (void *)nf_how}, {0xc51600, (void *)nf_how_gone}, IC_T(c55050), {0xc54720, (void *)nf_file_gone},
                    {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}},
                {{SELF, 0, (void *)nf_file}, {SELF, own, does}, {0, 0, (void *)nf_file}, {0, own, does}}};
        };
        const auto one = files(0xc, (void *)&nf_own<0x500000c>), two = files(0x10, (void *)&nf_own<0x5000010, U>), three = files(8, (void *)&nf_own<0x5000008>);
        const std::vector<std::pair<uint32_t, void *>> guests = {{0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {0x4aa760, (void *)&nf_put<0x4aa760>}, {0x4aa7e0, (void *)&nf_put<0x4aa7e0>}, {0x403be0, (void *)nd_joined},
            {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, IC_T(800860), IC_T(597030), {0xbcdfc0, (void *)nd_alloc}, {0x84cae0, (void *)&nc_same<0x84cae0, U, U, U>}, IC_T(84b150, U),
            {0xbb5180, (void *)&nc_few<0xbb5180>}, {0xbb5160, (void *)nf_what}, {0xbb5190, (void *)nf_which}};
        const std::vector<IcSlot> guest_slots = {IC_V(SELF, 0x28), {0x40, 0x80, (void *)&h6tv<0x5000080, U, U, U, U, U, U, U>}};
        static const std::vector<NcCase> cases = {
            {{0x9749c0, NONE, true, 2, {}, meshes, {}, [](Rng &r) { nf_pieces(r, 0x7c); }, 'v'}, 't', {0x12f018c}},
            {{0x979880, NONE, true, 2, {}, meshes, {}, [](Rng &r) { nf_pieces(r, 0x40); }, 'v'}, 't', {0x12f018c}},
            {{0x8595a0, NONE, true, 0, {}, meshes, {}, [](Rng &r) { nf_waiting(r, 0xd4); }, 'v'}, 'o', looks},
            {{0x858e50, NONE, true, 0, {}, meshes, {}, [](Rng &r) { nf_waiting(r, 0xb4); }, 'v'}, 'o', looks},
            {{0xce0670, NONE, true, 0, {}, shapes, {}, nf_shape, 'v'}, 't', {}},
            {{0xce0d10, NONE, true, 0, {}, shapes, {}, nf_shape, 'v'}, 't', {}},
            {{0xc17890, NONE, true, 1, {}, one.first, one.second, nf_places, 'b'}, 't', {0x13e33a8}},
            {{0xc17bb0, NONE, true, 2, {}, two.first, two.second, nf_places, 'b'}, 't', {0x13e33a8}},
            {{0xc17580, NONE, true, 1, {}, three.first, three.second, nf_places, 'b'}, 't', {0x13e33a8}},
            {{0x587d00, 0x12f4b34, true, 1, {}, guests, guest_slots, [](Rng &r) { *(U *)0x130bbec = *(U *)0x12f4b34, nf_guest(r, 0x1d0, 0x1d4); }, 'v'}, 't', {0x130bbec}},
            {{0x597760, 0x12f4b34, true, 1, {}, guests, guest_slots, [](Rng &r) { *(U *)0x130bbec = *(U *)0x12f4b34, nf_guest(r, 0x1c8, 0x1ec); }, 'v'}, 't', {0x130bbec}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : got;
            }};
            t1.iterations = 600;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id), globals.push_back(0x13d0db8);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
