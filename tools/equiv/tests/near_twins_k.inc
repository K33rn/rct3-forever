// Functions in several nearly equal versions, the eleventh lot (forever/src/rewrite/near_twins_k.cpp), on what the files before have.
#if EQUIV_PART == 1
// (memory as it comes: full of something)
static void *nk_full(U size) { void *const p = dev_take(size + 4); memset(p, 0xcd, size); return p; }
static void *__cdecl nk_alloc(U size) {   // (never none where the game doesn't look)
    dev_note(0xbcdfc0, size);
    return size != 0xd0 && size != 0x178 && dev_next() % 5 == 0 ? nullptr : nk_full(size);
}
static void *__cdecl nk_many(U size) { dev_note(0xbcdfd0, size); return nk_full(size); }
// a land cut smaller
extern "C" void __stdcall nk_square_noted(U from, U to, U x, U z, U to_x, U to_z) {
    for (U v : {h6_at((void *)(uintptr_t)from), h6_at((void *)(uintptr_t)to), x & 0xff, z & 0xff, to_x & 0xff, to_z & 0xff}) dev_note(0x8d67a0, v);
}
static __attribute__((naked)) void nk_square() { __asm__("popl %eax\n\tpushl %edx\n\tpushl %esi\n\tpushl %eax\n\tjmp _nk_square_noted@24"); }
static U __fastcall nk_land(U wide, U tall, const float *at, const float *step, U flat) {
    for (U v : {wide & 0xff, tall & 0xff, nj_bits(at[0]), nj_bits(at[1]), nj_bits(step[0]), nj_bits(step[1]), flat & 0xff}) dev_note(0x8c8ba0, v);
    arena<uint8_t>(0x1c084)[0] = (uint8_t)wide, arena<uint8_t>(0x1c084)[1] = (uint8_t)tall;
    return ic_p(0x1c080);
}
template <U AT, U GLOBAL, class... A> static U __thiscall nk_made(void *self, A... a) {
    h6_note<AT>((U)(uintptr_t)self, a...);
    const U it = ic_p(ic_part_at((int)(dev_next() % 6)));
    if (GLOBAL) *(U *)(uintptr_t)(GLOBAL ? GLOBAL : 0x1306cd0) = it;
    return it;
}
template <U AT> static void __fastcall nk_squares(U x, U z, U to_x, U to_z) { for (U v : {x, z, to_x, to_z}) dev_note(AT, v); }
static void __fastcall nk_moved_on(U x, U z) { dev_note(0x42e680, x), dev_note(0x42e680, z); }
static U *__thiscall nk_look(U *look, U one, void *, const U *from, const U *to) {
    for (U v : {one, from[0], from[1], to[0], to[1]}) dev_note(0x488290, v);
    for (int i = 0; i < 8; i++) look[i] = dev_next();
    return look;
}
static void __thiscall nk_space(void *self, const float *low, const float *high, const U *look) {
    h6_note<0x48c5d0>((U)(uintptr_t)self, look[0], look[2], look[6]);
    for (int i = 0; i < 3; i++) dev_note(0x48c5d0, nj_bits(low[i])), dev_note(0x48c5d0, nj_bits(high[i]));
}
static void __thiscall nk_look_gone(const U *look) { dev_note(0x4882d0, look[0]), dev_note(0x4882d0, look[3]); }
static void __thiscall nk_whole(void *self, U x, U z, U to_x, U to_z) { h6_note<0x724580>((U)(uintptr_t)self, x, z, to_x & 0xff, to_z & 0xff); }
static const std::vector<U> nk_ones = {0x130625c, 0x12f4634, 0x1306cd0, 0x133a270, 0x13ce668, 0x10edc58, 0x1306194, 0x12f4e4c, 0x13cdfe4, 0x1103be0, 0x13ceee8, 0x13cead8};
static void nk_lands(Rng &r) {
    for (U g : nk_ones) *(U *)(uintptr_t)g = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    void **const t = arena<void *>(0x1c100);
    t[0] = (void *)&h6tv<0x5000000, U>, t[3] = (void *)&h6tv<0x500000c, U, U, U, U, U>;
    for (U at : {0x1c000u, 0x1c080u}) {
        *arena<U>(at) = ic_p(0x1c100), *arena<uint8_t>(at + 4) = (uint8_t)r.range(1, 7), *arena<uint8_t>(at + 5) = (uint8_t)r.range(1, 7);
        arena<float>(at + 0xc)[0] = nt_real(r), arena<float>(at + 0xc)[1] = nt_real(r), arena<float>(at + 0x14)[0] = nt_real(r) * 0.1f, arena<float>(at + 0x14)[1] = nt_real(r) * 0.1f;
    }
    if (r.range(0, 20) == 0) *arena<uint8_t>(0x1c004) = (uint8_t)r.range(250, 255), *arena<uint8_t>(0x1c005) = 2;
    if (r.range(0, 20) == 0) *arena<uint8_t>(0x1c005) = (uint8_t)r.range(250, 255), *arena<uint8_t>(0x1c004) = 2;
    *arena<U>(0x2110) = ic_p(0x1f80), *arena<U>(0x1f80 + 0x190) = r.next();
    ic_self(0x54) = ic_p(0x1c000), ic_self(0x7c) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    arena<U>(0x60)[0] = (U)r.range(-1, 7);
}
// a grid of lists
static void nk_grid(Rng &r) {
    const int wide = r.range(0, 5), tall = r.range(0, 5);
    ic_self(0) = (r.next() & ~0xffffu) | (U)(tall << 8 | wide), ic_self(4) = ic_p(0x1c000);
    for (int i = 0; i < 25; i++) *arena<U>(0x1c000 + i * 4) = r.range(0, 2) ? ic_p(0x1c100 + i * 0x10) : 0, *arena<U>(0x1c108 + i * 0x10) = r.range(0, 9) << 16;
    arena<U>(0x60)[0] = r.range(0, 9) ? (U)r.range(-1, 5) : (U)r.range(0xf8, 0xff);
}
// a model's vertices
template <U ROOM> static void __thiscall nk_taken(void *self, U room, U to, U count, U size, U where, U more) {
    h6_note<ROOM>((U)(uintptr_t)self, room == ROOM, to, count, size, where, more);
    U sum = 0x811c9dc5;
    for (int i = 0; i < 6 * 9; i++) sum = (sum ^ ((U *)ROOM)[i]) * 0x01000193;
    dev_note(ROOM, sum), memset((void *)ROOM, 0xcd, 6 * 0x24);
}
static void nk_model(Rng &r, bool clear) {
    nf_models(r, 0x1c700, 0);
    memset((void *)(clear ? 0x1409b50 : 0x1408bb0), 0xcd, 6 * 0x24);   // (what is put there is seen by the one who takes it)
    ic_self(0xc) = ic_p(0x1c700 + r.range(0, 2) * 0x40);
    for (int i = 0; i < 16; i++) arena<float>(0x1c000)[i] = nt_real(r);
    U *a = arena<U>(0x60);
    *a++ = ic_p(0x14000), *a++ = ic_p(0x1c000);
    if (clear) *(float *)a++ = nf_opaque(r);
    *a++ = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0, *a++ = r.next();
}
// a texture stage's settings
template <U AT, class... A> static U __stdcall nk_device(U device, A... a) { h6_note<AT>(device, (U)a...); return dev_next(); }
static void nk_stage(Rng &r, U at) {
    for (int i = 0; i < 0xc0; i++) arena<U>(0x1c000)[i] = r.range(0, 1) ? (U)r.range(0, 30) : r.next() & ~0x40000000u;
    ic_self(at) = ic_p(0x1c000), ic_self(0x24c) = ic_p(ic_part_at(0)), ic_part(0, 0) = ic_p(0x1ca00);
    void **const t = arena<void *>(0x1ca00);
    t[0x104 / 4] = (void *)&nk_device<0x104, U, U>, t[0x10c / 4] = (void *)&nk_device<0x10c, U, U, U>, t[0x114 / 4] = (void *)&nk_device<0x114, U, U, U>, t[0xb0 / 4] = (void *)&nk_device<0xb0, U, U>;
    U *const value = arena<U>(0x1c800), *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, 7), a[1] = r.range(0, 1) ? (U)r.range(21, 24) : (U)r.range(0, 25), a[2] = r.range(0, 9) ? ic_p(0x1c800) : 0;
    for (int i = 0; i < 16; i++) ((float *)value)[i] = nt_real(r);
    const U special[] = {0, 1, 2, 3, 4, 0x10, 0x11, 0x12, 0xff, ~0u};
    if (r.range(0, 7)) value[0] = special[r.range(0, 9)];
    if (a[1] == 6 || a[1] == 14) value[0] = r.range(0, 4) ? ic_p(0x1c880) : 0;
    for (int i = 0; i < 16; i++) arena<U>(0x1c880)[i] = ic_p(0x1c900), arena<U>(0x1c900)[i] = r.next();
    if (r.range(0, 1)) *arena<U>(0x1c880 + (a[1] == 6 ? 0x28 : 0x24)) = 0;
    *arena<U>(0x1c900 + 0x470 - 0x400) = r.next();
}
template <U AT> static U __thiscall nk_found(void *self, U name) { h6_note<AT>((U)(uintptr_t)self, name); return dev_next() % 3 ? ic_p(0x1c900) : 0; }
// a half circle and its hand
static U __thiscall nk_points(void *self, const float *box, U count, const U *colour) {
    h6_note<0x695e80>((U)(uintptr_t)self, count, colour[0]);
    for (int i = 0; i < 4; i++) dev_note(0x695e80, nj_bits(box[i]));
    const U at = 0x14000 + (*arena<U>(0x1cc00))++ * 0x20;
    memset(arena<void>(at), 0xcd, 0x20);
    return ic_p(at);
}
static void nk_dial(Rng &r) {
    ic_keep(r, IC_SELF + 0xec, true), *arena<U>(0x1cc00) = 0;
    float *const b = arena<float>(IC_SELF + 0x7c);
    b[0] = nt_real(r), b[1] = nt_real(r), b[2] = b[0] + (float)r.range(-10, 400) * 0.13f, b[3] = b[1] + (float)r.range(100, 600) * 0.11f;
    if (r.range(0, 3) == 0) for (int i = 0; i < 4; i++) b[i] = (float)(int)b[i];
    for (int k = 0; k < 6; k++) *(float *)&ic_part(k, 0x40) = nt_real(r) * 0.05f;
}
// what has a table file's things
static void __stdcall nk_each_gone(U items, U size, U count, U gone) { h6_note<0xddcf39>(items, size, count, gone); }
static U __thiscall nk_nothing(U *room) { dev_note(0xbd9ad0, 1), room[0] = dev_next(); return dev_next(); }
static void __thiscall nk_nothing_gone(const U *room) { dev_note(0xbd99e0, room[0]); }
static void nk_file(Rng &r, U link, U list, std::vector<U> maybe, U name) {
    U *const n = arena<U>(IC_SELF + link), *const a = arena<U>(0x1c000), *const b = arena<U>(0x1c020);
    n[0] = ic_p(0x1c000), n[1] = ic_p(0x1c020), a[0] = r.next(), a[1] = ic_p(IC_SELF + link), b[0] = ic_p(IC_SELF + link), b[1] = r.next();
    *(U *)(uintptr_t)list = r.range(0, 1) ? ic_p(0x1f80) : 0;
    for (U m : maybe) ic_self(m) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    ic_self(name) = ic_p(0x1d300), arena<U>(0x1d300)[0] = (U)r.range(1, 2), arena<U>(0x1d300)[3] = ic_p(0x1d340);
}
#else
    {
        const U NONE = 0x12f5544;
        const std::vector<std::pair<uint32_t, void *>> lands = {{0xbcdfc0, (void *)nk_alloc}, {0x8d67a0, (void *)nk_square}, {0x8c8ba0, (void *)nk_land}, IC_T(800860), {0x7232c0, (void *)&nk_made<0x7232c0, 0, U, U, U>},
            {0x48a400, (void *)&nk_made<0x48a400, 0>}, {0x7b6180, (void *)&nk_made<0x7b6180, 0x1306cd0, U>}, {0x947720, (void *)&nk_made<0x947720, 0x133a270, U, U, U>}, IC_T(afa6b0), IC_T(7241e0, U), IC_T(7242c0, U), IC_T(724300, U),
            IC_T(7243e0, U), {0x708520, (void *)&ic_single<0x708520>}, IC_T(709560), {0x42e5f0, (void *)&nk_squares<0x42e5f0>}, {0x42e680, (void *)nk_moved_on}, {0x47dbd0, (void *)&ic_single<0x47dbd0>}, {0x491140, (void *)&ic_single<0x491140>},
            IC_T(ba2ac0, U, U, U, U), IC_T(7343a0, U, U, U, U), IC_T(733b10, U, U), {0x488290, (void *)nk_look}, {0x48c5d0, (void *)nk_space}, {0x4882d0, (void *)nk_look_gone}, {0x841750, (void *)&ic_single<0x841750>}, IC_T(83fe80, U, U),
            IC_T(4cc830, U, U), IC_T(a9f570, U, U), IC_T(42d400, U, U), {0x846590, (void *)&ic_single<0x846590>}, IC_T(846530, U, U), IC_T(7b5310, U, U), IC_T(8f4a40), {0xbce000, (void *)&h6cv<0xbce000, U>},
            {0x8f7870, (void *)&nc_same<0x8f7870, U>}, IC_T(94bca0, U), IC_T(94be40, U), IC_T(94bfd0, U), IC_T(94c160, U), IC_T(48ad70, U), IC_T(7b7a80, U), IC_T(b73e80, U), IC_T(b5de60, U), {0x724580, (void *)nk_whole}, IC_T(8d3830)};
        const std::vector<std::pair<uint32_t, void *>> grids = {{0xbcdfc0, (void *)nk_alloc}, {0xbcdfd0, (void *)nk_many}, {0xbce010, (void *)&h6cv<0xbce010, U>}, IC_T(72f480, U, U, U, U)};
        const std::vector<IcSlot> clear = {{0, 0, (void *)&nk_taken<0x1409b50>}}, plain = {{0, 0, (void *)&nk_taken<0x1408bb0>}};
        const std::vector<std::pair<uint32_t, void *>> stages = {{0xc5c7f0, (void *)&nk_found<0xc5c7f0>}, {0xc5c990, (void *)&nk_found<0xc5c990>}};
        const std::vector<std::pair<uint32_t, void *>> dials = {IC_T(6ace50), {0x402f70, (void *)&ic_single<0x402f70>}, {0x695e80, (void *)nk_points}};
        const std::vector<std::pair<uint32_t, void *>> files = {{0xbcdfc0, (void *)nk_alloc}, IC_T(981350), IC_T(731880, U), IC_T(ac3510, U), IC_T(ba5380, U), IC_T(730800), {0xbdadc0, (void *)&ic_single<0xbdadc0>}, {0xbd9ad0, (void *)nk_nothing},
            {0xbdbe60, (void *)&h6tv<0xbdbe60, U>}, IC_T(bd9d20, U), {0xbd99e0, (void *)nk_nothing_gone}, {0xbd9fa0, (void *)&ic_single<0xbd9fa0>}, IC_T(40f730), {0xddcf39, (void *)nk_each_gone}, {0xbce010, (void *)&h6cv<0xbce010, U>},
            {0xbce000, (void *)&h6cv<0xbce000, U>}, IC_T(cd2b50), IC_T(981fd0), IC_T(800940)};
        const std::vector<IcSlot> gone = {IC_V(0, 0, U), IC_V(0, 4, U)};
        static const std::vector<NcCase> cases = {
            {{0x8d6fc0, NONE, true, 1, {}, lands, {}, nk_lands, 'b'}, 't', nk_ones},
            {{0x8d7ac0, NONE, true, 1, {}, lands, {}, nk_lands, 'b'}, 't', nk_ones},
            {{0x8d7580, NONE, true, 1, {}, lands, {}, nk_lands, 'b'}, 't', nk_ones},
            {{0x8d8080, NONE, true, 1, {}, lands, {}, nk_lands, 'b'}, 't', nk_ones},
            {{0x730210, NONE, true, 1, {}, grids, {}, nk_grid, 'b'}, 't', {}},
            {{0x72fe30, NONE, true, 1, {}, grids, {}, nk_grid, 'b'}, 't', {}},
            {{0x730020, NONE, true, 1, {}, grids, {}, nk_grid, 'b'}, 't', {}},
            {{0x730400, NONE, true, 1, {}, grids, {}, nk_grid, 'b'}, 't', {}},
            {{0xce9b30, NONE, true, 5, {}, {}, clear, [](Rng &r) { nk_model(r, true); }, 'v'}, 't', {}},
            {{0xce9830, NONE, true, 4, {}, {}, plain, [](Rng &r) { nk_model(r, false); }, 'v'}, 't', {}},
            {{0xc75310, NONE, true, 3, {}, stages, {}, [](Rng &r) { nk_stage(r, 0x1a40); }, 'v'}, 't', {}},
            {{0xc6fdb0, NONE, true, 3, {}, stages, {}, [](Rng &r) { nk_stage(r, 0xa70); }, 'v'}, 't', {}},
            {{0xace200, 0x13ce434, true, 0, {}, dials, {}, nk_dial, 'v'}, 't', {}},
            {{0xaeaf80, 0x13ce434, true, 0, {}, dials, {}, nk_dial, 'v'}, 't', {}},
            {{0x732310, NONE, true, 0, {}, files, gone, [](Rng &r) { nk_file(r, 0xbe8, 0x13063d8, {0xcc, 0xd0, 0xc4, 0xc8}, 0xc0); }, 'v'}, 't', {0x13063d8}},
            {{0xac3f80, NONE, true, 0, {}, files, gone, [](Rng &r) { nk_file(r, 0x7b8, 0x13ce3dc, {0xc0, 0xb8, 0xbc}, 0xb4); }, 'v'}, 't', {0x13ce3dc}},
            {{0xba5f90, NONE, true, 0, {}, files, gone, [](Rng &r) { nk_file(r, 0x10c, 0x13d05e0, {0x48, 0x4c}, 0x44); }, 'v'}, 't', {0x13d05e0}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : got;
            }};
            t1.iterations = 1500;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
