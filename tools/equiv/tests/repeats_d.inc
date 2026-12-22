// Long functions that say the same thing again and again, the fourth lot (forever/src/rewrite/repeats_d.cpp), on what the files before have.
// Some of these make a hundred texts and more, so the texts here are small: three letters, with room for thirty.
#if EQUIV_PART == 1
static U *rd_text(int most = 3) {
    U *const t = (U *)dev_take(0x10);
    uint16_t *const c = (uint16_t *)dev_take(0x40);
    const U n = dev_next() % (U)(most + 1);
    for (U i = 0; i < n; i++) c[i] = (uint16_t)(dev_next() | 0x100);
    if (n && dev_next() % 6 == 0) c[dev_next() % n] = 0;
    c[n] = 0, t[0] = 1 + (dev_next() & 1), t[1] = n, t[3] = (U)(uintptr_t)c;
    return t;
}
static void *__cdecl rd_alloc(U size) { dev_note(0xbcdfc0, size); return dev_take(size); }
static void *__thiscall rd_from(U *self, const char *from) {
    const uint16_t *const none = nullptr;
    (void)none;
    ra_letters(0xbcf850, from);
    uint16_t *const c = (uint16_t *)dev_take(0x40);
    U n = 0;
    for (; from[n] && n < 8; n++) c[n] = (uint8_t)from[n];
    c[n] = 0, self[0] = 1 + (dev_next() & 1), self[1] = n, self[3] = (U)(uintptr_t)c;
    return self;
}
static void *__thiscall rd_from_wide(U *self, U from) {
    dev_note(0xbcf7d0, from);
    uint16_t *const c = (uint16_t *)dev_take(0x40);
    c[0] = (uint16_t)from, c[1] = 0, self[0] = 1 + (dev_next() & 1), self[1] = c[0] ? 1 : 0, self[3] = (U)(uintptr_t)c;
    return self;
}
static void __thiscall rd_room(U **text, U room) {   // the same one, or its own copy
    dev_note(0xbcffe0, room);
    if (dev_next() & 1) return;
    const U *const old = *text;
    U *const t = (U *)dev_take(0x10);
    memcpy(t, old, 0x10);
    void *const c = dev_take(0x40);
    memcpy(c, (void *)(uintptr_t)old[3], 0x40), t[0] = 1 + (dev_next() & 1), t[3] = (U)(uintptr_t)c, *text = t;
}
static U *__fastcall rd_empty(U which) {   // (each its own: it may be added to)
    dev_note(0xbd0490, which & 0xff);
    U *const t = (U *)dev_take(0x10);
    uint16_t *const c = (uint16_t *)dev_take(0x40);
    c[0] = 0, t[0] = 1 + dev_next() % 3, t[1] = 0, t[3] = (U)(uintptr_t)c;
    return t;
}
static U **rd_given(U **to) { *to = rd_text(), *arena<U *>(0x1d200) = rd_text(); return dev_next() & 1 ? to : arena<U *>(0x1d200); }
static U **__thiscall rd_with(U **text, U **to, U **more) { nb_note(0x403bb0, *text), nb_note(0x403bb0, *more); return rd_given(to); }
static U **__thiscall rd_with_letters(U **text, U **to, const char *more) { nb_note(0x403be0, *text), ra_letters(0x403be0, more); return rd_given(to); }
static U **__thiscall rd_with_wide(U **text, U **to, U more) { nb_note(0x4420e0, *text), dev_note(0x4420e0, more); return rd_given(to); }
static U **__fastcall rd_after(U **to, const char *start, U **text) { ra_letters(0x403ce0, start), nb_note(0x403ce0, *text); return rd_given(to); }
static U **__fastcall rd_after_wide(U **to, U start, U **text) { dev_note(0x442120, start), nb_note(0x442120, *text); return rd_given(to); }
static U **__thiscall rd_copied(U **to, U **from) { nb_note(0xbd01c0, *from), *to = rd_text(); return to; }
template <U AT, class... A> static U **__thiscall rd_says(void *self, U **to, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return rd_given(to); }
template <U AT> static U **__thiscall rd_number(U **to, U value) { dev_note(AT, value); return rd_given(to); }
static U **__fastcall rd_yes(U **to, U value) { dev_note(0xcd23d0, value); return rd_given(to); }
static void __thiscall rd_line(void *self, U **text, U a, U *more) { h6_note<0x666870>((U)(uintptr_t)self, a), nb_note(0x666870, *text), nb_note(0x666870, more), --more[0]; }
static U *__thiscall rd_found(U *ref, U **name, U table, U one) { nb_note(0x410c90, *name), dev_note(0x410c90, table), dev_note(0x410c90, one), ref[2] = dev_next() % 4 ? dev_next() : 0; return ref; }
static float __thiscall rd_figure(void *self, U a) { h6_note<0xb3d250>((U)(uintptr_t)self, a); return (float)(dev_next() % 5000) * 0.013f; }
static void __thiscall rd_space(void *self, U *to) { h6_note<0xb3af20>((U)(uintptr_t)self); for (int i = 0; i < 3; i++) to[i] = dev_next() & 0x7f7fffff; }
static U *__thiscall rd_name_of(void *self) { h6_note<0x4c0850>((U)(uintptr_t)self); *arena<U *>(0x1d200) = rd_text(); return arena<U>(0x1d200); }
static void __thiscall rd_looked_at(U **ref) { dev_note(0x49b9f0, ref[0][2]); }
static void __thiscall rd_asked(void *self, U *message, U *title, U of, U three, U *start, U most) {
    h6_note<0x6a6ac0>((U)(uintptr_t)self, of, three, most);
    for (U *t : {message, title, start}) nb_note(0x6a6ac0, t), --t[0];
}
static void __fastcall rd_put_for(U **text, U **old, U **other) { nb_note(0xcd23a0, *text), nb_note(0xcd23a0, *old), nb_note(0xcd23a0, *other); if (dev_next() & 1) *text = rd_text(); }
template <U AT> static void __thiscall rd_named(void *self, U **to) { h6_note<AT>((U)(uintptr_t)self), *to = rd_text(); }
// figures
static int __cdecl rd_print(char *to, const char *how, U a, U b) {
    ra_letters(0xddcdb5, how), dev_note(0xddcdb5, a);
    if (how[1] == '.') dev_note(0xddcdb5, b);
    for (int i = 0; i < 3; i++) to[i] = (char)('a' + dev_next() % 26);
    to[3] = 0;
    return 3;
}
static void __fastcall rd_tidied(char *letters) { ra_letters(0x49d480, letters), letters[dev_next() % 3] = '+'; }
static U __stdcall rd_rated(U value) { dev_note(0x4ff4a0, value); *arena<U>(0x1f08) = dev_next(); return ic_p(0x1f00); }
static void __thiscall rd_label(void *self, const char *letters) { h6_note<0x616260>((U)(uintptr_t)self), ra_letters(0x616260, letters); }
static void rd_figures(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c300), rc_noise(r, 0x14000, 0x14700);
    for (U at = 0x10c; at <= 0x148; at += 4) ic_self(at) = ic_p(ic_part_at(r.range(0, 5)));
    if (r.range(0, 1)) ic_self(0x11c) = 0;
    ic_self(0xf0) = r.range(0, 3) ? ic_p(0x14000) : 0, *arena<U>(0x1466c) = r.range(0, 1) * r.next(), ic_self(0xec) = ic_p(0x1c000);
    for (U i = 0; i < 5; i++) *arena<float>(0x1c230 + i * 4) = nt_real(r) * (i == 4 ? 1000.0f : 1.0f);
    *arena<uint8_t>(0x1c24c) = (uint8_t)r.range(0, 1);
}
// a family's faces
static void rd_a_text(Rng &r, U at) {   // a text of the case's own, small
    U *const t = arena<U>(at);
    const int n = r.range(0, 3);
    t[0] = (U)r.range(1, 3), t[1] = (U)n, t[3] = ic_p(at + 0x10);
    for (int i = 0; i < n; i++) arena<uint16_t>(at + 0x10)[i] = (uint16_t)(r.next() | 0x100);
    arena<uint16_t>(at + 0x10)[n] = 0;
}
static void rd_faces(Rng &r) {
    rc_noise(r, 0x1c000, 0x1ca00);
    arena<U>(0x60)[0] = r.range(0, 15) ? (U)r.range(0, 7) : r.next();
    ic_self(0x188) = r.range(0, 2) ? 0 : (U)r.range(1, 6), ic_self(0x1b4) = (U)r.range(0, 1), ic_self(0x174) = ic_p(0x1c000), ic_self(0x180) = ic_p(0x1c200);
    if (arena<U>(0x60)[0] == 0 && r.range(0, 1)) ic_self(0x188) = 5;
    U *const f = arena<U>(0x1c000);
    f[1] = ic_p(0x1c100), f[3] = (U)r.range(0, 1), f[4] = (U)r.range(0, 3), f[5] = ic_p(0x1c400), f[6] = (U)r.range(0, 1), f[7] = (U)r.range(0, 3);
    for (U i = 0; i < 4; i++) ic_hold(r, 0x1c104 + i * 20, false), rd_a_text(r, 0x1c600 + i * 0x20), *arena<U>(0x1c400 + i * 80) = ic_p(0x1c600 + i * 0x20);
    for (int k = 0; k < 6; k++) rd_a_text(r, 0x1c700 + (U)k * 0x20), ic_part(k, 0x40) = ic_p(0x1c700 + (U)k * 0x20);
    *arena<U>(0x1c2d4) = ic_p(0x1c300), *arena<U>(0x1c318) = (U)r.range(-1, 4), *arena<U>(0x1c31c) = (U)r.range(-1, 4);
}
// a train that waits
static U __thiscall rd_piece(void *self, U at) { h6_note<0x5d67e0>((U)(uintptr_t)self, at); *arena<U>(0x1f60) = dev_next() % 0x48; return dev_next() % 3 ? ic_p(0x1f00) : 0; }
static void rd_waiting(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c400);
    ic_self(0x21c) = r.range(0, 5) ? r.next() : (U)r.range(3, 9);
    if (r.range(0, 1)) ic_self(0x224) = (U)r.range(5, 8);
    for (int k = 0; k < 6; k++) ic_part(k, 0x144) = ic_p(0x1c000), ic_part(k, 0x148) = (U)r.range(1, 5), ic_part(k, 0x154) = ic_p(0x1c200), ic_part(k, 0x158) = (U)r.range(0, 5);
    for (U i = 0; i < 6; i++) {
        *arena<U>(0x1c018 + i * 0x20) = (U)r.range(0, 5);
        *arena<U>(0x1c214 + i * 0x24) = r.range(0, 1) ? ic_p(IC_SELF) : ic_p(0x1c300 + (U)r.range(0, 1) * 0x400), *arena<U>(0x1c218 + i * 0x24) = r.range(0, 3) ? 5 : (U)r.range(4, 6);
    }
    for (U at : {0x1c300u, 0x1c700u}) for (U f : {0x21cu, 0x224u}) *arena<U>(at + f) = r.range(0, 2) ? r.next() : (U)r.range(5, 8);
}
// doors
static U __fastcall rd_beside(U x, U z, U height, U way, U a, U b, U c) { for (U v : {x, z, height, way & 0xff, a, b, c}) dev_note(0x42eb40, v); return dev_next(); }
static void __thiscall rd_no_turn(U *turn) { dev_note(0x843900, 1); for (int i = 0; i < 6; i++) turn[i] = dev_next(); }
static void __thiscall rd_turn_of(void *self, U *turn) { h6_note<0x500001c>((U)(uintptr_t)self); for (int i = 0; i < 6; i++) dev_note(0x500001c, turn[i]), turn[i] = dev_next(); }
static U *__thiscall rd_turn_copied(U *to, const U *from) { for (int i = 0; i < 6; i++) dev_note(0x8439b0, from[i]), to[i] = from[i] ^ 0x55; return to; }
struct RdTurn { U v[6]; };
static U __thiscall rd_door(void *self, RdTurn turn, U x, U z, U who, U way, U last) { h6_note<0x735d20>((U)(uintptr_t)self, x, z, who, way, last); for (U v : turn.v) dev_note(0x735d20, v); return dev_next(); }
static U __thiscall rd_faces_way(void *self) { h6_note<0x5000024>((U)(uintptr_t)self); return dev_next() % 7 ? dev_next() % 5 : dev_next(); }
// a place
static void rd_place(Rng &r) {
    rc_noise(r, 0x14000, 0x16000);
    const int left = r.range(-2, 3), top = r.range(-2, 3), wide = r.range(1, 4), deep = r.range(1, 4);
    ic_self(0x4c) = (U)left, ic_self(0x50) = (U)top, ic_self(0x54) = (U)(left + wide - 1), ic_self(0x58) = (U)(top + deep - 1), ic_self(0x5c) = ic_p(0x14000);
    U *const a = arena<U>(0x60);
    a[0] = (U)(left + r.range(-1, wide)), a[1] = (U)(top + r.range(-1, deep)), a[2] = a[0] + (U)r.range(-1, 1), a[3] = a[1] + (U)r.range(-1, 1);
    for (int i = 0; i < wide * deep; i++) {
        const U at = 0x14000 + (U)i * 0x58;
        ic_keep(r, at + 4, true), ic_keep(r, at + 0x20, true), ic_hold(r, at + 0x3c, true);
        *arena<U>(at + 0x50) = r.range(0, 2) ? r.range(0, 2) * (r.next() >> 2) : r.next(), *arena<U>(at + 0x54) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    }
    *(U *)0x13cdfe4 = ic_p(0x1f00), *arena<U>(0x1f2c) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x364, true);
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const Stubs texts = {{0xbcdfc0, (void *)rd_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbcf850, (void *)rd_from}, {0xbcf7d0, (void *)rd_from_wide}, {0xbd0490, (void *)rd_empty},
            {0x4040f0, (void *)nb_found}, {0xbd1880, (void *)nb_found_gone}, {0xbd01c0, (void *)rd_copied}, {0xbcffe0, (void *)rd_room}, {0x403bb0, (void *)rd_with}, {0x403be0, (void *)rd_with_letters}, {0x403ce0, (void *)rd_after},
            {0x442120, (void *)rd_after_wide}, {0x4420e0, (void *)rd_with_wide}, {0x410c90, (void *)rd_found}, {0xcd2470, (void *)&rd_number<0xcd2470>}, {0xcd23d0, (void *)rd_yes}, {0xcd23a0, (void *)rd_put_for},
            // an animal
            IC_T(665e90), {0x666870, (void *)rd_line}, {0xbbeca0, (void *)&rd_says<0xbbeca0, U>}, {0xbbee40, (void *)&rd_says<0xbbee40, U>}, {0xbbefa0, (void *)&rd_says<0xbbefa0, U>}, {0xbbf1d0, (void *)&rd_says<0xbbf1d0, U>},
            {0xb36e30, (void *)&nc_maybe<0xb36e30>}, {0xb3d250, (void *)rd_figure}, {0xb3af20, (void *)rd_space},
            // a ride's figures
            {0x49dd30, (void *)&rd_number<0x49dd30>}, {0x49d580, (void *)&rd_number<0x49d580>}, {0x430be0, (void *)&rd_number<0x430be0>}, {0x49de30, (void *)&rd_number<0x49de30>}, {0x615d70, (void *)&ni_told<0x615d70>}, {0x616260, (void *)rd_label},
            {0xddcdb5, (void *)rd_print}, {0x49d480, (void *)rd_tidied}, {0x4ff4a0, (void *)rd_rated}, IC_T(6afc20), IC_T(6b0990), {0x5a1b70, (void *)&h6tb<0x5a1b70>},
            // a family's faces
            IC_T(6a65b0), IC_T(74ec60, U), IC_T(7461b0), {0x49b9f0, (void *)rd_looked_at}, {0x41bea0, (void *)&ni_told<0x41bea0>}, {0x6a6ac0, (void *)rd_asked},
            // what someone is doing
            {0x4c0850, (void *)rd_name_of}, {0x758b10, (void *)&nc_maybe<0x758b10>}, {0x7824c0, (void *)&rd_named<0x7824c0>}, {0x7c8b10, (void *)&rd_named<0x7c8b10>}};
        const Stubs doors = {IC_T(42e8b0), {0x42eb40, (void *)rd_beside}, {0x47dbd0, (void *)&ic_single<0x47dbd0>}, IC_T(734360, U), {0x843900, (void *)rd_no_turn}, {0x8439b0, (void *)rd_turn_copied}, {0x735d20, (void *)rd_door}, IC_T(7359a0, U, U, U)};
        const Stubs places = {IC_T(aaf4e0), IC_T(aaf680), IC_T(ab51b0), IC_T(abb3c0, U, U), IC_T(aa0ce0, U, U, U, U), {0x532e30, (void *)&nc_maybe<0x532e30, U>}, {0x557e70, (void *)&h6tb<0x557e70, U, U, U, U>}, IC_T(59c580, U), IC_T(a9fd00, U, U, U),
            IC_T(abdbb0, U, U, U, U)};
        const std::vector<U> named = {0x12fea54, 0x1303fdc, 0x12fe9c8, 0x130022c, 0x1302eb0, 0x13004cc, 0x12fa290, 0x13052ac, 0x1304308, 0x12faa8c, 0x1302adc, 0x1301470, 0x13040d8, 0x12fb3d8, 0x12fa300};
        static const std::vector<NcCase> cases = {
            {{0xb0aec0, 0x13ce968, true, 0, {ic_kept(0xf4)}, texts, {}, [](Rng &r) {
                for (int k = 0; k < 6; k++) for (U i = 0; i < 2; i++) rd_a_text(r, 0x1c000 + (U)k * 0x40 + i * 0x20), ic_part(k, 0x104 + i * 8) = ic_p(0x1c000 + (U)k * 0x40 + i * 0x20);
            }, 'v'}, 't', {}},
            {{0x55c650, NONE, true, 0, {}, texts, {}, rd_figures, 'v'}, 't', {}},
            {{0x74ec80, 0x13064bc, false, 1, {}, texts, {IC_V(SELF, 0xe4)}, rd_faces, 'v'}, 't', {}},
            {{0x75cdf0, 0x12f4c64, true, 1, {}, texts, {}, [=](Rng &r) {
                // (what is kept is asked again, as an object: here another of the objects, or one that has no such part, or none)
                arena<U>(0x60)[0] = ic_p(0x1f00), *arena<U>(0x400 + 0x574) = 1;
                ic_self(0x570) = r.range(0, 3) == 0 ? 0 : r.range(0, 3) ? ic_p(IC_OBJECTS + (U)r.range(0, 5) * 0x800) : ic_p(0x7000 + (U)r.range(0, 2) * 0x20);
                static const U WHAT[] = {4, 12, 13, 14, 15, 16, 17, 18, 19, 20, 0x200};
                ic_self(0x190) = r.range(0, 5) ? WHAT[r.range(0, 10)] : r.range(0, 1) ? (U)r.range(0, 24) : r.next(), ic_self(0x194) = (U)r.range(-1, 8);
                for (U at : named) *(U *)(uintptr_t)at = r.range(0, 3) ? r.next() : 0;
                *(U *)0x1103b9c = (U)r.range(0, 1), *(U *)0x12f95fc = r.next();
            }, 'w'}, 't', named}, 
            {{0x5c6180, 0x12f5638, false, 0, {ic_kept(0x140)}, {{0x5d67e0, (void *)rd_piece}}, {}, rd_waiting, 'b'}, 't', {}},
            {{0x558380, 0x130bbec, true, 2, {ic_kept(4), ic_kept(0x20)}, doors, {{0x40, 0x24, (void *)rd_faces_way}, {0x40, 0x1c, (void *)rd_turn_of}}, [](Rng &r) {
                ra_ids(r, {0x130b5c8}), arena<U>(0x60)[0] = r.range(0, 2) * r.next(), arena<U>(0x60)[1] = r.next();
                for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, true);
            }, 'v'}, 't', {0x130b5c8}},
            {{0xabf250, 0x13ce3bc, true, 4, {}, places, {IC_V(0x40, 0x18)}, [](Rng &r) { rd_place(r), rc_same_ids(0x13ce3bc, {0x12f5544, 0x12f54e0}); }, 'v'}, 't', {0x12f5544, 0x12f54e0, 0x13cdfe4}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
