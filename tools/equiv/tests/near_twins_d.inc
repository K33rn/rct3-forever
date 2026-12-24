// Functions in several nearly equal versions, the fourth lot (forever/src/rewrite/near_twins_d.cpp), on what near_twins_b.inc
// and near_twins_c.inc have.
#if EQUIV_PART == 1
static void *__cdecl nd_alloc(U size) { dev_note(0xbcdfc0, size); void *const p = dev_take(size); if (size > 0x100) dev_take(0x100); return p; }   // (large ones whole)
static U __thiscall nd_label(void *self, U a, U b, U c) {
    h6_note<0x6ab2a0>((U)(uintptr_t)self, a, b, c);
    *(U *)((uint8_t *)self + 0x114) = dev_next() % 3 ? nb_text() : ic_p(0x1c800);
    return (U)(uintptr_t)self;
}
static U *__thiscall nd_joined(U **text, U *to, U more) {
    nb_note(0x403bb0, *text), dev_note(0x403bb0, more), *to = nb_text(), *arena<U>(0x1d200) = dev_next() & 1 ? nb_text() : ic_p(0x1c800);
    return dev_next() & 1 ? to : arena<U>(0x1d200);
}
template <U AT> static U __thiscall nd_says(void *self, U *to) { h6_note<AT>((U)(uintptr_t)self), *to = nb_text(); return dev_next(); }
template <U AT> static U *__thiscall nd_says_its(void *self) { h6_note<AT>((U)(uintptr_t)self), *arena<U>(0x1d200) = nb_text(); return arena<U>(0x1d200); }
// two lists of parts for `whose` (-1 the object itself), each part's own lists of later ones
static U g_nd_node;
static void nd_lists(Rng &r, int whose) {
    U &f = whose < 0 ? ic_self(0x94) : ic_part(whose, 0x94);
    f = (r.next() & ~3u) | (U)r.range(0, 3);
    for (U list : {0x4cu, 0x64u}) {
        U head = g_nd_node; g_nd_node += 0x10;
        const U first = g_nd_node;
        const int n = r.range(0, whose < 0 ? 3 : 1);
        for (int i = 0; i <= n; i++, g_nd_node += 0x10) {
            U *const node = arena<U>(g_nd_node);
            const int which = r.range(whose + 1, 6);
            node[0] = i < n ? ic_p(g_nd_node + 0x10) : 0, node[1] = i ? ic_p(g_nd_node - 0x10) : ic_p(head), node[2] = which < 6 ? ic_p(ic_part_at(which)) : 0;
        }
        *arena<U>(head) = ic_p(first);
        (whose < 0 ? ic_self(list) : ic_part(whose, list)) = ic_p(first);
    }
}
// told that it is shown or hidden; notes too the value of each marker a walk has in the lists by now (a node not of the arena's:
// another walk of the same list reads it, and skips it only when it is 0)
template <U SLOT> static void __fastcall nd_shown_told(void *self) {
    h6_note<SLOT>((U)(uintptr_t)self);
    for (int whose = -1; whose < 6; whose++)
        for (U list : {0x4cu, 0x64u})
            for (const U *n = (const U *)(uintptr_t)(whose < 0 ? ic_self(list) : ic_part(whose, list)); n && n[0]; n = (const U *)(uintptr_t)n[0])
                if ((U)(uintptr_t)n - ic_p(0) >= sizeof g_arena) dev_note(0x3a2ce2, n[2]);
}
static void __thiscall nd_placed_by(void *self, U stage, const U *m) { h6_note<0xb8>((U)(uintptr_t)self, stage); for (int i = 0; i < 16; i++) dev_note(0xb8, m[i]); }
static U __thiscall nd_open(void *self, U from, U count, U how) { h6_note<8>((U)(uintptr_t)self, from, count, how); return ic_p(0x14000); }   // (always given)
static void __thiscall nd_moved(void *self, const U *rect) { h6_note<0x6afaf0>((U)(uintptr_t)self, rect[0], rect[1], rect[2], rect[3]); }
static void __fastcall nd_one(float *to, U x, U y, U what) { dev_note(0xabc300, x), dev_note(0xabc300, y), dev_note(0xabc300, what); for (int i = 0; i < 2; i++) to[i] = (float)(int32_t)dev_next() * 4.6566e-8f; }
static void nd_means(Rng &r) {
    const int fx = r.range(-7, 7), fy = r.range(-7, 7), left = fx + r.range(0, 4), top = fy + r.range(0, 4), right = left + r.range(1, 12), x = left + r.range(0, right - left), y = top + r.range(0, 8);
    ic_self(0x4c) = (U)left, ic_self(0x50) = (U)top, ic_self(0x54) = (U)right, ic_self(0x74) = ic_p(0x1c000), ic_self(0x7c) = (U)fx, ic_self(0x80) = (U)fy;
    for (U f : {0x84u, 0x88u, 0x8cu, 0x90u}) ic_self(f) = (U)r.range(-10, 20);
    for (int i = 0; i < 64; i++) { U *const m = arena<U>(0x1c000 + i * 16); *(float *)&m[0] = nt_real(r), *(float *)&m[1] = nt_real(r), m[2] = (U)r.range(-1, 4), m[3] = r.next(); }
    arena<U>(0x60)[0] = (U)x, arena<U>(0x60)[1] = (U)y, arena<U>(0x60)[2] = r.next();
}
static void nd_squares(Rng &r) {   // three layers, 4 by 4, 2 by 2 and 1
    ic_self(0x390) = ic_p(0x1c000);
    U at = 0x1c100;
    for (int l = 0; l < 3; l++) {
        const int side = 4 >> l;
        *arena<U>(0x1c000 + l * 4) = ic_p(0x1c020 + l * 0x10), *arena<U>(0x1c020 + l * 0x10) = (U)side, *arena<U>(0x1c028 + l * 0x10) = ic_p(at);
        for (int i = 0; i < side * side; i++, at += 0x40) {
            for (U k = 0; k < 4; k++) *arena<U>(at + k * 4) = r.range(0, 2) == 0 ? ic_p(ic_part_at(r.range(0, 5))) : 0;
            for (U k = 0; k < 3; k++) { const float a = nt_real(r), b = nt_real(r); *arena<float>(at + 0x10 + k * 4) = a < b ? a : b, *arena<float>(at + 0x20 + k * 4) = a < b ? b : a; }
            *arena<U>(at + 0x30) = (U)r.range(0, 3);
        }
    }
    const int l = r.range(0, 2), side = 4 >> l;
    U *const a = arena<U>(0x60);
    a[0] = (U)l, a[1] = (U)r.range(0, side - 1), a[2] = (U)r.range(0, side - 1), a[3] = ic_p(0x1f00), *(float *)&a[4] = r.range(0, 2) ? -1.0f : (float)r.range(0, 3), a[5] = r.next();
    for (int i = 0; i < 3; i++) arena<float>(0x1f00)[i] = nt_real(r);
}
static void nd_near(Rng &r) {   // things on squares 0 to 5 either way, sorted
    float *const g = arena<float>(0x1c100);
    *arena<uint8_t>(0x1c02c) = (uint8_t)r.next(), *arena<U>(0x1c054) = ic_p(0x1c100);
    g[3] = nt_real(r), g[4] = nt_real(r), g[5] = 1.5f + (float)r.range(0, 3), g[6] = 0.7f + (float)r.range(0, 3);
    int n = 0;
    for (int y = 0; y < 6; y++)
        for (int x = 0; x < 6; x++)
            if (r.range(0, 1)) { U *const p = arena<U>(0x1c400 + n * 16); p[0] = (U)x, p[1] = (U)y, p[2] = r.next(), p[3] = ic_p(ic_part_at(r.range(0, 5))), *arena<U>(0x1c200 + n * 4) = ic_p(0x1c400 + n * 16), n++; }
    ic_self(0x10) = ic_p(0x1c200), ic_self(0x18) = (U)n;
}
static float nd_on(Rng &r, float from, float side) { return from + side * ((float)r.range(0, 5) + (float)(r.next() >> 8) * 5.9604645e-8f); }
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        auto arg = [](int i, U v) { arena<U>(0x60)[i] = v; };
        auto texts = [](std::vector<std::pair<uint32_t, void *>> more) {
            std::vector<std::pair<uint32_t, void *>> all = {{0xbcdfc0, (void *)nd_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbcf850, (void *)nb_text_from}, {0xbcf7d0, (void *)nb_text_from_wide},
                {0xbd0490, (void *)nb_empty}, IC_T(800860)};
            all.insert(all.end(), more.begin(), more.end());
            return all;
        };
        const auto titles = texts({IC_T(6af7e0, U, U), {0x6ab2a0, (void *)nd_label}, {0x403bb0, (void *)nd_joined}});
        auto title = [=](Rng &r, int name, int picture, int colour) {
            for (int i = 0; i < 9; i++) arg(i, r.next());
            arg(name, ic_p(0x1c000)), arg(colour, ic_p(0x1c100)), arg(colour + 1, ic_p(0x1c104)), *arena<U>(0x1c008) = r.range(0, 2) ? ic_p(0x1c200) : 0;
            if (picture) arg(picture, ic_p(ic_part_at(0)));
            U *const t = arena<U>(0x1c800);
            t[0] = (U)r.range(1, 4), t[1] = 2, t[3] = ic_p(0x1c820);
        };
        auto to = [=](Rng &) { arg(0, ic_p(0x1f00)); };
        auto shown = [](Rng &r) { g_nd_node = 0x1c000; for (int k = -1; k < 6; k++) nd_lists(r, k); };
        const std::vector<IcSlot> shown_slots = {{SELF, 8, (void *)&nd_shown_told<8>}, {SELF, 0xc, (void *)&nd_shown_told<0xc>},
                                                {0, 8, (void *)&nd_shown_told<8>}, {0, 0xc, (void *)&nd_shown_told<0xc>}};
        const std::vector<std::pair<uint32_t, void *>> parts = {IC_T(967c10, U), {0xbeca40, (void *)nt_kind}, {0xbecc10, (void *)&h6tv<0xbecc10, U>}, {0xbec5e0, (void *)nt_kind_gone}};
        auto part = [=](Rng &r, U global) {
            *(U *)(uintptr_t)global = ic_p(0x1d000), arg(0, r.range(0, 1) ? ic_p(0x1d040) : 0);
            for (U k : {0x1d004u, 0x1d044u}) *arena<uint8_t>(k) = (uint8_t)r.range(0, 1);
        };
        auto three = [=](Rng &r) {
            nc_mesh(r);
            arena<void *>(0x1ca00)[2] = (void *)nd_open, arena<void *>(0x1ca00)[0xac / 4] = (void *)&h6tv<0xac, U, U>, arena<void *>(0x1ca00)[0xb8 / 4] = (void *)nd_placed_by;
            *(U *)0x13d28a0 = r.next(), *(U *)0x13d0e34 = r.next();
            arg(0, ic_p(ic_part_at(3)));
            for (int i = 1; i < 4; i++) arg(i, ic_p(0x1c000 + i * 0x20));
            arg(4, r.next());
        };
        const std::vector<std::pair<uint32_t, void *>> three_calls = {{0xbec340, (void *)nc_vertices}, {0xbe8fe0, (void *)nc_mesh_made}};
        auto mouse = [=](Rng &r) {
            arg(0, ic_p(0x1c000));
            for (U f : {0xe8u, 0xecu, 0xf8u, 0xfcu}) *arena<float>(0x1c000 + f) = nt_real(r);
            if (r.range(0, 4) == 0) *arena<float>(0x1c0fc) = 18.0f + (float)r.range(0, 2) * 0.0007f;
            for (int f : {-0x60, -0x5c, -0x58, -0x54, 0x30, 0x34}) *arena<float>(IC_SELF + f) = nt_real(r);
            *arena<uint8_t>(IC_SELF + 0x2c) = (uint8_t)r.range(0, 1), *arena<U>(IC_SELF - 0xa0) = ic_p(0x1c200), *arena<U>(0x1c23c) = ic_p(0x1c300);
            for (U f : {0x7cu, 0x80u, 0x84u, 0x88u}) *arena<float>(0x1c300 + f) = nt_real(r);
        };
        const std::vector<IcHolder> places = {ic_kept(0x218), ic_kept(0x234), ic_kept(0x250), ic_kept(0x26c)};
        const std::vector<IcSlot> told = {IC_V(0, 0, U), {0, 4, (void *)&h6tv<0x5000004, U, U>}};
        const std::vector<std::pair<uint32_t, void *>> close_by = {{0x40a090, (void *)nt_world}, IC_T(800860), IC_T(90aef0, U, U, U, U, U), IC_T(90b150, U, U, U, U)};
        static const std::vector<NcCase> cases = {
            {{0x615ee0, NONE, true, 8, {}, titles, {}, [=](Rng &r) { title(r, 0, 0, 3); }, 'w'}, 't', {}},
            {{0x6159a0, NONE, true, 9, {}, titles, {}, [=](Rng &r) { title(r, 0, 1, 4); }, 'w'}, 't', {}},
            {{0x8b7780, 0x13112f0, true, 1, {ic_kept(0x38)}, texts({{0x8b6900, (void *)&nd_says<0x8b6900>}}), {IC_V(SELF, 0x18, U)}, to, 'w'}, 't', {}},
            {{0x98f7c0, 0x1341354, true, 1, {ic_kept(0x38)}, texts({{0x98da70, (void *)&nd_says_its<0x98da70>}}), {IC_V(SELF, 0x18, U)}, to, 'w'}, 't', {}},
            {{0x7af770, 0x1309020, true, 1, {ic_kept(0x38)}, texts({{0x7c8700, (void *)&nd_says<0x7c8700>}}), {IC_V(SELF, 0x18, U)}, to, 'w'}, 't', {}},
            {{0x6ae130, NONE, true, 0, {}, {}, shown_slots, shown, 'v'}, 't', {}},
            {{0x6ae2f0, NONE, true, 0, {}, {}, shown_slots, shown, 'v'}, 't', {}},
            {{0x978da0, NONE, true, 1, {}, parts, {}, [=](Rng &r) { part(r, 0x133f704); }, 'w'}, 't', {0x133f704}},
            {{0x974d80, NONE, true, 1, {}, parts, {}, [=](Rng &r) { part(r, 0x133d4a8); }, 'w'}, 't', {0x133d4a8}},
            {{0x976290, NONE, true, 1, {}, parts, {}, [=](Rng &r) { part(r, 0x133e5c0); }, 'w'}, 't', {0x133e5c0}},
            {{0x9776a0, NONE, true, 1, {}, parts, {}, [=](Rng &r) { part(r, 0x133f6ec); }, 'w'}, 't', {0x133f6ec}},
            {{0xbf75c0, NONE, true, 0, {}, three_calls, {}, three, 'v'}, '5', {0x13d28a0, 0x13d0e34}},
            {{0xbf86c0, NONE, true, 0, {}, three_calls, {}, three, 'v'}, '5', {0x13d28a0, 0x13d0e34}},
            {{0xace520, 0x13ce434, true, 1, {ic_kept(0x10)}, {{0x6afaf0, (void *)nd_moved}}, {}, mouse, 'v'}, 't', {}},
            {{0xaeb280, 0x13ce434, true, 1, {ic_kept(0x10)}, {{0x6afaf0, (void *)nd_moved}}, {}, mouse, 'v'}, 't', {}},
            {{0xab0780, 0x13cde74, true, 2, places, {}, {}, [=](Rng &r) { arg(0, (U)r.range(-1, 9)), arg(1, (r.next() & ~0xffu) | (U)(r.range(0, 4) == 0)); }, 'w'}, 't', {}},
            {{0xab0930, 0x13cde74, true, 1, places, {}, {}, [=](Rng &r) { arg(0, (U)r.range(-1, 9)); }, 'w'}, 't', {}},
            {{0xabca20, NONE, true, 3, {}, {{0xabc300, (void *)nd_one}}, {}, nd_means, 'v'}, 't', {}},
            {{0xabcbb0, NONE, true, 3, {}, {{0xabc300, (void *)nd_one}}, {}, nd_means, 'v'}, 't', {}},
            {{0x88f1e0, NONE, true, 6, {}, {}, told, nd_squares, 'v'}, 't', {}},
            {{0x88efe0, NONE, true, 5, {}, {}, told, nd_squares, 'v'}, 't', {}},
            {{0x901600, NONE, true, 5, {}, close_by, {}, [=](Rng &r) {
                nd_near(r);
                const float *const g = arena<float>(0x1c100);
                *arena<float>(0x60) = nd_on(r, g[3], g[5]), *arena<float>(0x64) = nd_on(r, g[4], g[6]), *arena<float>(0x68) = (float)r.range(0, 5) * 0.6f, arg(3, r.next()), arg(4, r.next());
            }, 'v'}, 't', {}},
            {{0x901810, NONE, true, 4, {}, close_by, {}, [=](Rng &r) {
                nd_near(r);
                const float *const g = arena<float>(0x1c100), a = nd_on(r, g[3], g[5]);
                *arena<float>(0x60) = a, *arena<float>(0x64) = a + (float)r.range(0, 5), *arena<float>(0x68) = nd_on(r, g[4], g[6]), arg(3, r.next());
            }, 'v'}, 't', {}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : got;
            }};
            t1.iterations = 400;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id), globals.push_back(0x13d0db8);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
