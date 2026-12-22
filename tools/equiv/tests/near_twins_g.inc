// Functions in several nearly equal versions, the seventh lot (forever/src/rewrite/near_twins_g.cpp), on what the files before have.
#if EQUIV_PART == 1
template <U AT> static void __thiscall ng_turned(float *rows, const U *up, const U *along) {   // a placement from two of its ways
    for (int i = 0; i < 3; i++) dev_note(AT, up[i]), dev_note(AT, along[i]);
    for (int row = 0; row < 3; row++) { dev_note(AT, ((U *)rows)[row * 4 + 3]); for (int c = 0; c < 3; c++) rows[row * 4 + c] = ne_real(dev_next()); }
}
static U __thiscall ng_on_path(void *self, U at, float *where, float *along, U a, U b) {
    h6_note<0xbcc740>((U)(uintptr_t)self, at, ((U *)where)[3], ((U *)along)[3], a, b);
    for (int i = 0; i < 3; i++) where[i] = ne_real(dev_next()), along[i] = ne_real(dev_next());
    return (dev_next() & ~0xffu) | (dev_next() % 8 ? 1 + dev_next() % 3 : 0);
}
static U __thiscall ng_path(void *self, U a, U b) { h6_note<0x5f2460>((U)(uintptr_t)self, a, b); return dev_next() % 8 ? ic_p(0x1c000) : 0; }
static void ng_carried(Rng &r) {   // what carries it, its placement in turn a part of another
    *(U *)0x130b5c8 = *(U *)0x12f5608;
    for (int k = 0; k < 6; k++) {
        ic_keep(r, ic_part_at(k) + 0x98, false);
        for (int i = 0; i < 16; i++) *(float *)&ic_part(k, 0xf0 + i * 4) = nt_real(r) * 0.3f;
        ic_part(k, 0x190) = (r.next() & ~0xffu) | (U)r.range(0, 1), *(float *)&ic_part(k, 0x118) = r.range(0, 2) ? (float)r.range(-1, 9) * 0.37f : nt_real(r);
    }
    for (int i = 0; i < 16; i++) *(float *)&ic_self(0x70 + i * 4) = nt_real(r);
}
static void ng_moving(Rng &r) {   // 0 to 8 along a path of 6 or so
    ng_carried(r);
    *arena<float>(0x1c00c) = r.range(0, 1) ? 6.0f : 5.3f + (float)(r.next() >> 8) * 5.9604645e-8f;
    *arena<float>(0x60) = r.range(0, 3) ? (float)(r.next() >> 8) * 1.2e-7f : (float)r.range(0, 2);
    const auto far_along = [&] { return r.range(0, 1) ? (float)r.range(-1, 7) : (float)(r.next() >> 8) * 4.6e-7f; };
    for (U at : {0x124u, 0x128u, 0x12cu, 0x130u}) *(float *)&ic_self(at) = far_along();
    ic_self(0x11c) = (U)r.range(-3, 1), ic_self(0x120) = r.next(), ic_self(0x190) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    if (r.range(0, 2) == 0) {   // whole steps, to land just where it stops
        *arena<float>(0x1c00c) = 6.0f, *arena<float>(0x60) = (float)r.range(0, 1);
        for (int k = 0; k < 6; k++) *(float *)&ic_part(k, 0x118) = (float)r.range(-1, 2);
        for (U at : {0x124u, 0x128u, 0x12cu, 0x130u}) *(float *)&ic_self(at) = (float)r.range(3, 6);
    }
    ((uint8_t *)&ic_self(0x12c))[2] = (uint8_t)r.range(0, 1);
}
static const float *__thiscall ng_place(void *self, float *room) {   // (in the room given, or its own)
    h6_note<0x5c0720>((U)(uintptr_t)self);
    float *const to = dev_next() & 1 ? room : arena<float>(0x1d780);
    for (int i = 0; i < 16; i++) to[i] = ne_real(dev_next());
    return to;
}
static U __thiscall ng_shape(void *self) { h6_note<0x94>((U)(uintptr_t)self); return ic_p(0x1d000 + dev_next() % 4 * 0x100); }
static void ng_tracks(Rng &r, U next) {
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + next, true);
    for (U k = 0; k < 4; k++) {
        U *const shape = arena<U>(0x1d000 + k * 0x100);
        const int n = r.range(1, 3);
        shape[6] = r.next() | (r.range(0, 3) ? 0x400000 : 0), shape[0x39] = (U)r.range(-1, 6), shape[0x3a] = r.range(0, 3) ? ic_p(0x1d400 + k * 0x10) : 0;
        *arena<U>(0x1d400 + k * 0x10) = (U)n, *arena<U>(0x1d404 + k * 0x10) = ic_p(0x1d500 + k * 0x80);
        for (int i = 0; i < n * 9; i++) if (i < 32) arena<float>(0x1d500 + k * 0x80)[i] = nt_real(r);
    }
    ic_self(4) = r.next(), arena<U>(0x60)[0] = ic_p(0x1f00), arena<U>(0x60)[1] = r.next();
}
// the card's: a picture (thing 1), a surface of it (2), the card (3) and a copy (4), a table for each
template <U AT, class... A> static U __stdcall ng_card(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, a...); return dev_next() % 4 ? 0 : 0x8876086c; }
static void ng_surface(U *to) { *to = ic_p(ic_part_at(2)); }
static U __stdcall ng_flat_level(void *self, U level, U *to) { h6_note<0x48>((U)(uintptr_t)self, level), ng_surface(to); return dev_next(); }
static U __stdcall ng_cube_level(void *self, U face, U level, U *to) { h6_note<0x48>((U)(uintptr_t)self, face, level), ng_surface(to); return dev_next(); }
static U ng_lock(U *to) { to[0] = dev_next(), to[1] = dev_next(); return dev_next() % 4 ? 0 : 0x8876086c; }
static U __stdcall ng_flat_lock(void *self, U level, U *to, U area, U how) { h6_note<0x4c>((U)(uintptr_t)self, level, area, how); return ng_lock(to); }
static U __stdcall ng_cube_lock(void *self, U face, U level, U *to, U area, U how) { h6_note<0x4c>((U)(uintptr_t)self, face, level, area, how); return ng_lock(to); }
static U __stdcall ng_copy_lock(void *self, U *to, U area, U how) { h6_note<0x34>((U)(uintptr_t)self, area, how); return ng_lock(to); }
static U __stdcall ng_copy(void *self, U w, U h, U format, U pool, U *to, U none) { h6_note<0x90>((U)(uintptr_t)self, w, h, format, pool, h6_at(to), none), *to = ic_p(ic_part_at(4)); return dev_next() % 4 ? 0 : 0x8876086c; }
static U __fastcall ng_format(U of) { dev_note(0xbd3c60, of); return dev_next(); }
static U __thiscall ng_lent(void *self, U key) { h6_note<0xc5c990>((U)(uintptr_t)self, key); return dev_next() % 3 ? ic_p(ic_part_at(0)) : 0; }
static void ng_pictures(Rng &r, bool cube, U lent, U of, U made, U copy) {
    for (U k = 1; k < 5; k++) {
        U *const table = arena<U>(0x1d000 + k * 0x100);
        ic_part(k, 0) = ic_p(0x1d000 + k * 0x100);
        table[2] = (U)(uintptr_t)&ng_card<8>, table[0x20] = (U)(uintptr_t)&ng_card<0x80, U, U>, table[0x24] = (U)(uintptr_t)ng_copy, table[0xd] = (U)(uintptr_t)ng_copy_lock;
        table[0x12] = cube ? (U)(uintptr_t)ng_cube_level : (U)(uintptr_t)ng_flat_level, table[0x13] = cube ? (U)(uintptr_t)ng_cube_lock : (U)(uintptr_t)ng_flat_lock;
    }
    ic_part(0, lent) = r.range(0, 7) ? ic_p(ic_part_at(1)) : 0, ic_part(5, 0x24c) = ic_p(ic_part_at(3)), ic_part(5, 0x470) = r.next();
    for (U at = 0; at < 0x60; at += 4) ic_self(at) = r.next();
    ic_self(lent) = r.range(0, 2) ? ic_p(ic_part_at(0)) : 0, ic_self(of) = ic_p(ic_part_at(5)), ic_self(made) = r.next(), ic_self(copy) = r.next();
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x1f00);
    if (cube) a[1] = (U)r.range(0, 5);
    U *const rest = a + 1 + cube;
    rest[0] = (U)r.range(0, 9), rest[1] = r.range(0, 1) ? ic_p(0x1f40) : 0, rest[2] = r.next();
    for (U i = 0; i < 4; i++) *arena<U>(0x1f40 + i * 4) = r.next();
}
static void ng_ending(Rng &r, U text, U list, std::vector<std::pair<U, U>> parts) {
    for (const auto &p : parts) for (U at = p.first; at <= p.second; at += 4) ic_self(at) = r.range(0, 3) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    ic_self(text) = ic_p(0x1c800), *arena<U>(0x1c800) = (U)r.range(1, 2), *arena<U>(0x1c80c) = r.next();
    ic_self(list) = r.range(0, 1) ? ic_p(0x1c900) : 0;
}
// texts: a path ending so or nearly, taken apart by the letter
static U __cdecl ng_letter(U c) { dev_note(0xdde005, c); return c; }
static U *__thiscall ng_text_of(U *self, const uint16_t *from, U n) {
    dev_note(0xbcf710, n);
    uint16_t *const c = (uint16_t *)dev_take(0x100);
    for (U i = 0; i < n; i++) c[i] = from[i];
    self[0] = 1, self[1] = n, self[2] = 0, self[3] = (U)(uintptr_t)c;
    return self;
}
static void __thiscall ng_cut(U **text, U n) { nb_note(0xbd0080, *text), dev_note(0xbd0080, n); }
static U __thiscall ng_is_file(U **text) { nb_note(0xbdac20, *text); return (dev_next() & ~0xffu) | (dev_next() % 4 ? 1 : 0); }
static U __thiscall ng_guest_of(void *self, U **file, U **name) { h6_note<0x4ade80>((U)(uintptr_t)self), nb_note(0x4ade80, *file), nb_note(0x4ade80, *name); return ic_p(ic_part_at(dev_next() % 6)); }
static void __thiscall ng_refers(U *ref, U object) {
    h6_note<0x4ad680>(0, object);
    ref[0] = 0xf30b38, ref[1] = nt_handle(object), ref[4] = (U)(uintptr_t)ref, ref[5] = object, ref[6] = 1;
    U *const head = *(U **)(uintptr_t)(ref[1] + 0x20), *const link = ref + 2;
    link[0] = head[0], ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)link, link[1] = (U)(uintptr_t)head, head[0] = (U)(uintptr_t)link;
}
static void __thiscall ng_text_given(void *self, U *text) { h6_note<0x881f60>((U)(uintptr_t)self), nb_note(0x881f60, text), --text[0]; }
static void ng_guest(Rng &r, U path) {
    nt_handles();
    *(U *)0x130bbec = *(U *)0x130b5c8 = *(U *)0x12f4b34, *(U *)0x12f4b1c = ic_p(0x1d400);
    ic_keep(r, IC_SELF + 0xec, true);
    if (r.range(0, 1)) *arena<U>(IC_SELF + 0xfc) = 0, *arena<uint8_t>(IC_SELF + 0x100) = 1;
    if (path == 0x1c0) ic_keep(r, IC_SELF + 0x1d4, true), ic_keep(r, IC_SELF + 0x1f0, true);
    else ic_keep(r, IC_SELF + 0x1d8, true);
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, false), ic_part(k, 0x2c) = r.next(), ic_part(k, 0x84) = r.next();
    for (U k = 0; k < 2; k++) {
        U *const t = arena<U>(0x1c800 + k * 0x100);
        uint16_t *const c = arena<uint16_t>(0x1c820 + k * 0x100);
        const U n = (U)r.range(k ? 4 : 2, 9);
        t[0] = (U)r.range(1, 3), t[1] = n, t[3] = ic_p(0x1c820 + k * 0x100), ic_self(path + k * 4) = ic_p(0x1c800 + k * 0x100);
        for (U i = 0; i <= n; i++) c[i] = (uint16_t)(r.next() | 0x100);
        if (n >= 4 && r.range(0, 4)) for (U i = 0; i < 4; i++) c[n - 4 + i] = (uint16_t)"Demo"[i];
        if (n >= 4 && r.range(0, 4) == 0) c[n - 4 + (U)r.range(0, 3)] = 'd';
    }
}
#else
    {
        const std::vector<std::pair<uint32_t, void *>> turns = {{0xbed6e0, (void *)&ng_turned<0xbed6e0>}, {0xbed820, (void *)&ng_turned<0xbed820>}, {0xbcc740, (void *)ng_on_path}, {0x5f2460, (void *)ng_path},
            {0x4d1840, (void *)&nc_maybe<0x4d1840>}, {0x5ebeb0, (void *)&ic_next<0x5ebeb0>}, {0x5ec2c0, (void *)&ic_next<0x5ec2c0>}};
        auto track = [](Rng &r, U at) {
            ng_carried(r);
            const int n = r.range(1, 4);
            ic_self(at) = r.range(0, 9) ? ic_p(0x1c000) : 0, ic_self(at + 8) = (r.next() & ~0xffu) | (U)r.range(0, 1);
            *arena<U>(0x1c000) = (U)n, *arena<U>(0x1c004) = ic_p(0x1c100);
            const bool still = r.range(0, 5) == 0;
            for (int i = 0; i < n * 9; i++) arena<float>(0x1c100)[i] = still && i % 9 > 2 ? 0.0f : nt_real(r);
            const int kind = r.range(0, 5);   // (fine ones, for what is rounded on the way)
            *arena<float>(0x60) = kind < 2 ? (float)(r.next() >> 8) * 5.9604645e-8f : kind < 4 ? (float)(r.next() >> 8) * 9.313226e-10f : (float)r.range(0, 9);
            if (r.range(0, 7) == 0) {   // there already, and no time
                *arena<float>(0x60) = 0;
                for (int k = 0; k < 6; k++)
                    for (int i = 0; i < 16; i++) *(float *)&ic_part(k, 0xf0 + i * 4) = i % 5 ? 0.0f : 1.0f;
                for (int i = 0; i < 3; i++) {
                    const float where = (float)r.range(-9, 9);
                    for (int p = 0; p < n; p++) arena<float>(0x1c100)[p * 9 + i] = where;
                    *(float *)&ic_self(0xa0 + i * 4) = where;
                }
            }
        };
        const U NONE = 0x12f5544, SELF = 0x10000;
        const std::vector<std::pair<uint32_t, void *>> joints = {{0x5d4f10, (void *)&nc_maybe<0x5d4f10>}, {0x5d4f70, (void *)&nc_maybe<0x5d4f70>}, {0x5c0720, (void *)ng_place}},
            pictures = {{0xc5c990, (void *)ng_lent}, {0xc5c7f0, (void *)ng_lent}, {0xbd3c60, (void *)ng_format}},
            ends = {IC_T(701f50, U), IC_T(6af760), {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbce010, (void *)&h6cv<0xbce010, U>}, IC_T(6b0150), IC_T(cd2b50), IC_T(440ed0), IC_T(6b0ea0), IC_T(bd36c0)},
            saved = {{0xbd01c0, (void *)nc_copied}, {0xbdac20, (void *)ng_is_file}, {0xdde005, (void *)ng_letter}, {0xbcdfc0, (void *)nd_alloc}, {0xbcf710, (void *)ng_text_of}, {0xbcffe0, (void *)nb_room}, {0xbd0080, (void *)ng_cut},
                {0xbd0810, (void *)nc_part_of}, {0x4ade80, (void *)ng_guest_of}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {0x4aa760, (void *)&ne_put<0x4aa760>}, {0x4ad680, (void *)ng_refers},
                {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbce010, (void *)&h6cv<0xbce010, U>}, IC_T(4a4950), IC_T(800860), {0x4a1880, (void *)&nc_maybe<0x4a1880>}, {0x4a18b0, (void *)&nc_maybe<0x4a18b0>}, IC_T(bb5160), IC_T(4c1e80, U), IC_T(4c1d20),
                {0x8839b0, (void *)&ic_single<0x8839b0>}, {0x881f60, (void *)ng_text_given}, IC_T(5912c0), IC_T(592da0), IC_T(596450), IC_T(585cd0, U), IC_T(586b40), IC_T(865500)};
        const std::vector<U> guests = {0x130bbec, 0x130b5c8, 0x12f4b1c};
        static const std::vector<NcCase> cases = {
            {{0x58c320, 0x12f5608, true, 2, {}, joints, {{0x40, 0x94, (void *)ng_shape}}, [](Rng &r) { ng_tracks(r, 0x178); }, 'w'}, 't', {}},
            {{0x58c140, 0x12f5608, true, 2, {}, joints, {{0x40, 0x94, (void *)ng_shape}}, [](Rng &r) { ng_tracks(r, 0x15c); }, 'w'}, 't', {}},
            {{0xc2eb20, NONE, true, 5, {}, pictures, {}, [](Rng &r) { ng_pictures(r, true, 0x24, 0x28, 0x1c, 0x44); }, 'w'}, 't', {}},
            {{0xbfa010, NONE, true, 4, {}, pictures, {}, [](Rng &r) { ng_pictures(r, false, 0x28, 0x30, 0x14, 0x4c); }, 'w'}, 't', {}},
            {{0x70e1e0, NONE, true, 0, {}, ends, {IC_V(0, 0, U), IC_V(0, 0xfc)}, [](Rng &r) {
                ng_ending(r, 0x11c, 0x194, {{0x110, 0x118}, {0x120, 0x18c}});
                ic_self(0x148) = ic_p(ic_part_at(r.range(0, 5))), *(U *)0x12f56d4 = r.range(0, 1) ? ic_self(0x148) : r.next();
            }, 'v'}, 't', {0x12f56d4}},
            {{0x99f3e0, NONE, true, 0, {}, ends, {IC_V(0, 0, U)}, [](Rng &r) { ng_ending(r, 0x1bc, 0x10c, {{0x104, 0x108}, {0x110, 0x168}}); }, 'v'}, 't', {}},
            {{0x5964f0, 0x12f4b34, true, 0, {}, saved, {IC_V(SELF, 0, U)}, [](Rng &r) { ng_guest(r, 0x1c0); }, 'v'}, 't', guests},
            {{0x5874c0, 0x12f4b34, true, 0, {}, saved, {IC_V(SELF, 0, U)}, [](Rng &r) { ng_guest(r, 0x1c8); }, 'v'}, 't', guests},
            {{0x5ee150, 0x12f5608, true, 1, {ic_kept(0x104)}, turns, {}, ng_moving, 'b'}, 't', {0x130b5c8}},
            {{0x4e7e00, 0x12f5608, true, 1, {ic_kept(0x104)}, turns, {}, [](Rng &r) {
                ng_moving(r);
                ic_self(0x128) = r.range(0, 9) ? ic_p(0x1c000) : 0, ic_self(0x130) = (r.next() & ~0xffu) | (U)r.range(0, 1);
                if (r.range(0, 1)) *(float *)&ic_self(0x12c) = (float)r.range(3, 6);
            }, 'b'}, 't', {0x130b5c8}},
            {{0x4e6ca0, 0x12f5608, true, 1, {ic_kept(0x104)}, turns, {}, [=](Rng &r) { track(r, 0x134); }, 'b'}, 't', {0x130b5c8}},
            {{0x4e6670, 0x12f5608, true, 1, {ic_kept(0x104)}, turns, {}, [=](Rng &r) { track(r, 0x128); }, 'b'}, 't', {0x130b5c8}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : got;
            }};
            t1.iterations = 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id), globals.push_back(0x13d0db8);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
