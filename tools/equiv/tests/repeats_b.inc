// Long functions that say the same thing again and again, the second lot (forever/src/rewrite/repeats_b.cpp), on what the files before have.
#if EQUIV_PART == 1
static void *__cdecl rb_room(U size) { dev_note(0xbcdfc0, size); return size == 0x130 && dev_next() % 5 == 0 ? nullptr : nd_alloc(size); }   // (never none where the game doesn't look)
// a constructor whose object is one of the case's own
template <U AT, class... A> static U __thiscall rb_one(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return ic_p(ic_part_at(dev_next() % 6)); }
static U __thiscall rb_piece(void *self, U a, U b, U c) { h6_note<0xaa9400>((U)(uintptr_t)self, a, b, c); return ic_p(0x1d400); }
template <U AT> static void __thiscall rb_put(U *slot, const U *from) { ne_put<AT>(slot, from), slot[5] = from[5]; }   // (what is put is there)
template <U AT> static U *__thiscall rb_reference(U *ref, U object) {   // a reference of its own class, in its handle's list as the game has it
    dev_note(AT, object);
    const U handle = ic_p(0x1c000 + dev_next() % 3 * 0x40);
    U *const head = *(U **)(uintptr_t)(handle + 0x20);
    ref[0] = AT, ref[1] = handle, ref[2] = head[0], ref[3] = (U)(uintptr_t)head, ref[4] = (U)(uintptr_t)ref, ref[5] = object, ref[6] = 1;
    ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)(ref + 2), head[0] = (U)(uintptr_t)(ref + 2);
    return ref;
}
static U __fastcall rb_turned(U a, U b) { dev_note(0xbca7e0, a), dev_note(0xbca7e0, b); return dev_next(); }
template <U AT, int N, class... A> static U __thiscall rb_once_in(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return (dev_next() & ~0xffu) | (dev_next() % N == 0); }
template <U AT, int N> static U __thiscall rb_below(void *self) { h6_note<AT>((U)(uintptr_t)self); return dev_next() % N; }
static U __thiscall rb_kind(void *self) {   // what kind of track a piece is
    h6_note<0x5000094>((U)(uintptr_t)self);
    static const U KINDS[] = {0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0, 0x10004a};
    *arena<U>(0x1f10) = KINDS[dev_next() % 7], *arena<U>(0x1f18) = dev_next();
    return ic_p(0x1f00);
}
static float __thiscall rb_length(void *self) { h6_note<0x5c17f0>((U)(uintptr_t)self); const U n = dev_next(); return n % 5 == 0 ? -0.25f : n % 5 == 1 ? 0.0f : (float)(n % 1000) * 0.37f; }
static void __thiscall rb_led(uint8_t *self, U length) {   // (led on: it has other pieces beside it then)
    h6_note<0x5c3ca0>((U)(uintptr_t)self, length);
    for (U at : {0x15cu, 0x178u}) {
        *(U *)(self + at) = ic_p(IC_HANDLES + dev_next() % 7 * 0x10);
        self[at + 0x14] = 0;
    }
}
static U __thiscall rb_what(void *self) { h6_note<0x4a18f0>((U)(uintptr_t)self); return *arena<U>(0x1cc00); }
static void __thiscall rb_out(void *self, U how) {   // a thing ended: out of the first of the lists it is first in
    h6_note<0x5000000>((U)(uintptr_t)self, how);
    for (U list = 0x7c; list <= 0x154; list += 0x18) {
        const U *const first = (const U *)(uintptr_t)ic_self(list);
        if (first[0] && first[2] == (U)(uintptr_t)self) { ic_self(list) = first[0]; return; }
    }
}
static void __thiscall rb_put_back(void *pool, U one) { h6_note<0xca1f80>((U)(uintptr_t)pool, one), ic_self(0x64) = *(U *)(uintptr_t)ic_self(0x64); }
// what an ending finds: arrays with how many before them, buffers with one each, shared things
static U rb_maybe(Rng &r) { return r.range(0, 3) ? ic_p(ic_part_at(r.range(0, 5))) : 0; }
static void rb_pictures(Rng &r) {
    for (U i = 0; i < 7; i++) {
        ic_self(4 + i * 4) = r.range(0, 3) ? ic_p(0x1c600 + i * 4) : 0;
        *arena<U>(0x1c600 + i * 4) = r.range(0, 3) ? ic_p(0x1c704 + i * 0x10) : 0, *arena<U>(0x1c700 + i * 0x10) = r.next();
        ic_self(0x24 + i * 4) = rb_maybe(r);
    }
    for (U at : {0x20u, 0x280u, 0x238u, 0x22cu, 0x224u, 0x21cu, 0x20cu, 0x1fcu, 0x1f0u, 0x58u}) ic_self(at) = rb_maybe(r);
    for (int k = 0; k < 6; k++) ic_part(k, 4) = (r.next() & ~0xffffu) | (U)r.range(1, 3);
}
static void rb_saves(Rng &r) {
    for (U at = 0x160; at <= 0x18c; at += 4) ic_self(at) = rb_maybe(r);
    for (U i = 0; i < 3; i++) ic_self(i == 2 ? 0x198 : 0x188 + i * 0xc) = ic_p(0x1c800 + i * 0x20), *arena<U>(0x1c800 + i * 0x20) = (U)r.range(1, 2), *arena<U>(0x1c80c + i * 0x20) = r.next();
    ic_self(0x2e0) = r.range(0, 2) ? ic_p(0x1c900) : 0, *arena<U>(0x1c904) = r.range(0, 1) * r.next();
    *(U *)0x12f8434 = rb_maybe(r);
}
static void rb_world(Rng &r) {
    for (U i = 0; i < 11; i++) {
        const int n = r.range(0, 3);
        const U at = 0x1c000 + i * 0x40;
        for (int k = 0; k <= n; k++) {
            U *const node = arena<U>(at + k * 0x10);
            node[0] = k < n ? ic_p(at + k * 0x10 + 0x10) : 0, node[1] = k ? ic_p(at + k * 0x10 - 0x10) : 0, node[2] = ic_p(ic_part_at(r.range(0, 5)));
        }
        ic_self(0x64 + i * 0x18) = ic_p(at);
    }
    *(U *)0x13e3318 = ic_p(0x1f80);
}
static void rb_line(Rng &r) {   // pieces in a line, each with the one before it, by number or nearly
    nt_handles();
    U *const a = arena<U>(0x60);
    a[0] = r.next(), a[1] = (U)r.range(-2, 8), a[2] = r.next(), a[3] = r.next(), a[4] = r.next();
    for (int k = 0; k < 6; k++) {
        const U at = ic_part_at(k) + 0x154;
        const bool known = r.range(0, 1);
        ic_part(k, 0x6c) = (U)(5 - k + r.range(0, 1));
        *arena<U>(at) = ic_p(IC_HANDLES + (k == 5 ? 6 + r.range(0, 3) : k + 1) * 0x10), *arena<uint8_t>(at + 0x14) = known;
        if (known) *arena<U>(at + 0x10) = k == 5 ? 0 : ic_p(ic_part_at(k + 1));
    }
    ic_keep(r, 0x1d554, true), ic_keep(r, 0x1d570, true);
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        const std::vector<std::pair<uint32_t, void *>> names = {{0xbcdfc0, (void *)nd_alloc}, {0xbcf850, (void *)nb_text_from}, {0xbcf7d0, (void *)nb_text_from_wide}, {0xbd0490, (void *)nb_empty}, {0x4040f0, (void *)nb_found}, {0xbd1880, (void *)nb_found_gone}};
        auto keeping = [](std::vector<std::pair<uint32_t, void *>> more) {
            more.insert(more.end(), {{0xbcdfc0, (void *)rb_room}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, IC_T(800860)});
            return more;
        };
        const auto pictures = keeping({{0x84cae0, (void *)&nc_same<0x84cae0, U, U, U>}, {0x4aa7e0, (void *)&ne_put<0x4aa7e0>}, IC_T(84bb60, U, U)});
        const auto staff = keeping({{0xb6a000, (void *)&rb_one<0xb6a000, U, U, U, U>}, {0xb179b0, (void *)&rb_put<0xb179b0>}});
        const auto pieces = keeping({{0xaa9400, (void *)rb_piece}, {0xbca7e0, (void *)rb_turned}, IC_T(aa96e0, U, U, U, U, U, U, U), {0xab0ad0, (void *)&nc_maybe<0xab0ad0>}, {0xaaf2e0, (void *)&ne_put<0xaaf2e0>}, {0xab3d40, (void *)&rb_reference<0xab3d40>}});
        const auto endings = keeping({IC_T(9d50b0), IC_T(9d5970), {0x5128c0, (void *)&rb_reference<0x5128c0>}, {0x9ad410, (void *)&rb_reference<0x9ad410>}, {0x9ad470, (void *)&rb_reference<0x9ad470>},
            {0x510890, (void *)&ne_put<0x510890>}, {0x9ac830, (void *)&ne_put<0x9ac830>}, {0x9ac8b0, (void *)&ne_put<0x9ac8b0>}});
        const std::vector<std::pair<uint32_t, void *>> riders = {{0x4d18c0, (void *)&rb_below<0x4d18c0, 2>}, {0x784840, (void *)&h6tb<0x784840, U>}, IC_T(784970, U)},
            tracks = {{0x5dbbf0, (void *)&rb_once_in<0x5dbbf0, 5, U, U, U>}, IC_T(5da910, U, U)},
            leads = {{0x5bd5a0, (void *)&rb_below<0x5bd5a0, 3>}, {0x5c17f0, (void *)rb_length}, {0x5c3ca0, (void *)rb_led}},
            windows = {IC_T(800860), IC_T(84a620), IC_T(84b430, U), IC_T(849ab0, U, U), IC_T(8335e0, U), {0x4a18f0, (void *)rb_what}, IC_T(4c1e80, U), IC_T(4c1d20), IC_T(a7de70)},
            ends = {IC_T(92ea60), IC_T(92ed90), {0xddcf39, (void *)nk_each_gone}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, IC_T(40f730), IC_T(456aa0), IC_T(4560b0), IC_T(6a69d0), IC_T(cd2b50), IC_T(643b10),
                IC_T(6b0ea0), {0xa63450, (void *)&ic_single<0xa63450>}},
            world = {IC_T(c0a750), {0xca1f80, (void *)rb_put_back}};
        const std::vector<U> places = {0x13044c8, 0x1302bbc, 0x13020b0, 0x1304bac, 0x12fb11c, 0x1304f10, 0x12fd730, 0x13050ec, 0x1302c48, 0x1303af0, 0x1300494}, particles = {0x13417cc, 0x13ce53c, 0x13ce638};
        static const std::vector<NcCase> cases = {
            {{0x6c4f40, NONE, true, 2, {}, names, {}, [](Rng &r) { ra_empty(r), arena<U>(0x60)[0] = ic_p(0x1f00), arena<U>(0x60)[1] = r.range(0, 7) ? (U)r.range(0, 5) : r.next(); }, 'w'}, 'f', {}},
            {{0xb30280, NONE, true, 1, {}, names, {}, [=](Rng &r) {
                ra_empty(r), arena<U>(0x60)[0] = ic_p(0x1f00);
                ic_self(0x78) = r.range(0, 9) ? (U)r.range(0, 6) : r.next(), ic_self(0x7c) = r.range(0, 9) ? (U)r.range(0, 6) : r.next();
                for (U at : places) *(U *)(uintptr_t)at = r.range(0, 3) ? r.next() : 0;
            }, 'w'}, 't', places},
            {{0x55a960, 0x130bbec, true, 2, {ic_kept(4), ic_kept(0x20)}, pictures, {}, [](Rng &r) { nt_handles(), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = ic_p(0x1c400), ic_keep(r, 0x1c404, true), ic_keep(r, 0x1c420, true); }, 'v'}, 't', {}},
            {{0xb18660, 0x13ceec4, false, 0, {ic_kept(0xd8), ic_kept(0x114)}, staff, {IC_V(0, 0x38, U, U), IC_V(0, 0x44, U), IC_V(0, 0x48, U)}, [](Rng &r) { nt_handles(), ra_ids(r, {0x13ce968}); }, 'w'}, 't', {0x13ce968}},
            {{0xab51d0, 0x13ce028, true, 5, {ic_kept(0x180)}, pieces, {}, [](Rng &r) { rb_line(r), ra_ids(r, {0x13ce3f8}); }, 'v'}, 't', {0x13ce3f8}},
            {{0x77e3d0, 0x130654c, false, 1, {ic_handles(0x60, 0x48, 0x14, 4)}, riders, {}, [](Rng &r) {
                arena<U>(0x60)[0] = (U)r.range(0, 1), ra_ids(r, {0x12f4e84, 0x130694c});
                for (int k = 0; k < 6; k++) ic_part(k, 0xc0) = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0), ic_keep(r, ic_part_at(k) + 0x2c0, true), ic_keep(r, ic_part_at(k) + 0x320, true);
            }, 'v'}, 't', {0x12f4e84, 0x130694c}},
            {{0x56b290, 0x12f5544, false, 0, {ic_kept(0x48), ic_kept(0xdc)}, tracks, {IC_V(SELF, 0x34, U)}, [](Rng &r) {
                ra_ids(r, {0x12f54e0, 0x12f5638});
                for (U at = 0x1c000; at < 0x1c300; at += 4) *arena<U>(at) = r.next();
                for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x364, true), ic_part(k, 0x110) = ic_p(0x1c000), ic_part(k, 0x114) = (U)r.range(0, 4), ic_part(k, 0x14c) = ic_p(0x1c200), ic_part(k, 0x150) = (U)r.range(0, 4);
            }, 'v'}, 't', {0x12f54e0, 0x12f5638}},
            {{0x5c7450, 0x12f5608, true, 0, {ic_kept(0x178), ic_kept(0x15c)}, leads, {{SELF + 0x40, 0x94, (void *)rb_kind}, {0x40, 0x94, (void *)rb_kind}}, [](Rng &r) {
                ra_ids(r, {0x130b5c8});
                for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, r.range(0, 2) == 0);
            }, 'v'}, 't', {0x130b5c8}},
            {{0xbae740, 0x13d05fc, false, 2, {ic_kept(0x1b4)}, {}, {}, [](Rng &r) {
                arena<U>(0x60)[0] = r.range(0, 1) ? r.next() : 0, arena<U>(0x60)[1] = (U)r.range(0, 7);
                ic_self(0x22c) = ic_p(0x1c000), ic_self(0x224) = ic_p(0x1c100);
                for (int i = 0; i < 8; i++) arena<U>(0x1c000)[i] = (U)r.range(0, 9);
                for (int i = 0; i < 10; i++) arena<U>(0x1c100)[i * 3 + 2] = (r.next() & ~0xffu) | (U)r.range(0, 1) * (U)r.range(1, 255);
                for (int k = 0; k < 6; k++) ic_part(k, 0x50) = ic_p(ic_part_at(r.range(0, 5)));
            }, 'w'}, 't', {}},
            {{0x84bca0, 0x1310f90, false, 0, {ic_kept(0x48)}, windows, {}, [](Rng &r) {
                ic_keep(r, IC_SELF + 0x98, true), ra_ids(r, {0x130b5c8});
                for (int k = 0; k < 6; k++) ic_part(k, 0xcc) = r.range(0, 3) ? r.next() : 0;
            }, 'v'}, 't', {0x130b5c8}},
            {{0xa7e890, 0x12f4b34, true, 0, {ic_kept(0xec), ic_kept(0x1b0)}, windows, {IC_V(SELF, 0, U)}, [](Rng &r) { *arena<U>(0x1c000) = r.next(), *arena<U>(0x1c004) = r.next(), *arena<U>(0x1cc00) = r.range(0, 3) ? ic_p(0x1c000) : 0, ra_ids(r, {0x130bbec}); }, 'v'}, 't', {0x130bbec}},
            {{0x9ae960, NONE, true, 0, {ic_kept(0xe8), ic_kept(0x104), ic_kept(0x120)}, endings, {IC_V(0, 0, U)}, [=](Rng &r) { nt_handles(), ic_self(0x154) = (r.next() & ~0xffu) | (U)(r.range(0, 7) != 0); for (U id : particles) *(U *)(uintptr_t)id = *(U *)(uintptr_t)NONE; }, 'v'}, 't', particles},
            {{0x936fc0, NONE, true, 0, {}, ends, {IC_V(0, 4)}, rb_pictures, 'v'}, 't', {}},
            {{0x68a3d0, NONE, true, 0, {}, ends, {IC_V(0, 0, U), IC_V(0, 0x4c)}, rb_saves, 'v'}, 't', {0x12f8434}},
            {{0x9efbe0, NONE, true, 0, {}, ends, {IC_V(0, 0, U)}, [](Rng &r) {
                for (U at = 0xe0; at <= 0x158; at += 4) ic_self(at) = rb_maybe(r);
                ic_self(0x134) = r.next(), *(U *)0x13429a8 = rb_maybe(r);
            }, 'v'}, 't', {0x13429a8}},
            {{0xc0c9b0, NONE, true, 0, {}, world, {{0, 0, (void *)rb_out}}, rb_world, 'v'}, 't', {0x13e3318}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = 1500;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
