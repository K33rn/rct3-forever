// Functions in several nearly equal versions, the second lot (forever/src/rewrite/near_twins_b.cpp), on the arena of
// interface_calls.inc. The texts here are whole: characters and room for more, 0x200 bytes to each.
#if EQUIV_PART == 1
static U nb_text() {   // a new text of up to six characters, held by one or two
    U *const t = (U *)dev_take(0x10);
    uint16_t *const c = (uint16_t *)dev_take(0x100);
    dev_take(0x100);
    const U n = dev_next() % 7;
    for (U i = 0; i < n; i++) c[i] = (uint16_t)(dev_next() | 0x100);
    if (n && dev_next() % 4 == 0) c[dev_next() % n] = 0;   // (one that ends early)
    c[n] = 0, t[0] = 1 + (dev_next() & 1), t[1] = n, t[3] = (U)(uintptr_t)c;
    return (U)(uintptr_t)t;
}
static void nb_note(U at, const U *t) {   // a text as it reads
    if (!t) { dev_note(at, 0); return; }
    dev_note(at, t[0]), dev_note(at, t[1]);
    for (U i = 0; i <= t[1] && t[1] < 0x40; i++) dev_note(at, ((const uint16_t *)(uintptr_t)t[3])[i]);
}
static void __thiscall nb_room(U *text, U room) {   // the same one, or its own copy
    dev_note(0xbcffe0, room);
    if (dev_next() & 1) return;
    const U *const old = (const U *)(uintptr_t)*text;
    U *const t = (U *)dev_take(0x10);
    uint16_t *const c = (uint16_t *)dev_take(0x100);
    dev_take(0x100);
    for (int i = 0; i < 0x80; i++) c[i] = ((const uint16_t *)(uintptr_t)old[3])[i];
    t[0] = 1 + (dev_next() & 1), t[1] = old[1], t[3] = (U)(uintptr_t)c, *text = (U)(uintptr_t)t;
}
template <U AT> static U *__fastcall nb_start(U *to) { dev_note(AT, 1), *to = nb_text(); return to; }
static U *nb_given(U *to) { *to = nb_text(), *arena<U>(0x1d200) = nb_text(); return dev_next() & 1 ? to : arena<U>(0x1d200); }
template <U AT> static U *__fastcall nb_named(U *to, U of) { dev_note(AT, of); return nb_given(to); }
template <U AT> static U *__fastcall nb_named_as(U *to, U of, U how) { dev_note(AT, of), dev_note(AT, how); return nb_given(to); }
template <U AT> static U *__thiscall nb_in_words(void *self, U *to, U state) { h6_note<AT>((U)(uintptr_t)self, state); return nb_given(to); }
static void __thiscall nb_measured(void *self, U *size, U *text, U font, U a, U b, U room) {
    h6_note<0x692710>((U)(uintptr_t)self, font, a, b, room), nb_note(0x692710, (const U *)(uintptr_t)*text);
    ((float *)size)[0] = (float)(int32_t)dev_next() * 4.6566e-8f, ((float *)size)[1] = (float)(int32_t)dev_next() * 4.6566e-8f;
}
static void __thiscall nb_measurer_made(void *self) { h6_note<0x699ea0>((U)(uintptr_t)self), *(U *)0x12f84c8 = (U)(uintptr_t)self; }
static void *__thiscall nb_text_from(U *self, U from) {
    for (const char *c = (const char *)(uintptr_t)from; *c; c++) dev_note(0xbcf850, (uint8_t)*c);   // (by its letters: ours is not the game's own copy)
    dev_note(0xbcf850, 0), self[0] = 1 + (dev_next() & 1), self[1] = 0, self[3] = ic_p(0x1d180);
    return self;
}
static void *__thiscall nb_text_from_wide(U *self, U from) { dev_note(0xbcf7d0, from), self[0] = 1 + (dev_next() & 1), self[1] = 1, self[3] = ic_p(0x1d190); return self; }
static void *__thiscall nb_found(U *ref, const char *name, U table, U one) {   // (the name by its letters: ours is not the game's own copy)
    for (; *name; name++) dev_note(0x4040f0, (U)*name);
    dev_note(0x4040f0, table), dev_note(0x4040f0, one), ref[2] = dev_next() % 3 ? ic_p(0x1d1a0) : 0;
    return ref;
}
static void __thiscall nb_found_gone(U *ref) { dev_note(0xbd1880, ref[2]); }
static void __thiscall nb_told(void *self, U *text, U *second, U heard, U how, U *last, U seconds) {
    h6_note<0x6a6ac0>((U)(uintptr_t)self, heard, how, seconds);
    for (U *t : {text, second, last}) nb_note(0x6a6ac0, t), --t[0];
}
template <U AT> static U __thiscall nb_old(void *self) { h6_note<AT>((U)(uintptr_t)self); return ic_p(0x1d300); }
static U __fastcall nb_empty(U which) { dev_note(0xbd0490, which & 0xff), *arena<U>(0x1d104) = 0, *arena<U>(0x1d10c) = ic_p(0x1d180); return ic_p(0x1d100); }
#else
    {
        const U NONE = 0x12f5544;
        auto texts = [](std::vector<std::pair<uint32_t, void *>> more) {
            std::vector<std::pair<uint32_t, void *>> all = {{0xbcdfc0, (void *)h6_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbcffe0, (void *)nb_room},
                {0xbcf850, (void *)nb_text_from}, {0xbcf7d0, (void *)nb_text_from_wide}, {0xbd0490, (void *)nb_empty}, {0x4040f0, (void *)nb_found}, {0xbd1880, (void *)nb_found_gone}};
            all.insert(all.end(), more.begin(), more.end());
            return all;
        };
        auto line = [](Rng &r, U state) { arena<U>(0x60)[0] = ic_p(0x1f00), ic_self(0x70) = r.next(), ic_self(state) = r.range(0, 1) ? (U)r.range(0, 9) : (U)r.range(-9, -1); };
        auto text_at = [](Rng &r, U at) {   // a text of the case's own, empty at times
            U *const t = arena<U>(at);
            t[0] = (U)r.range(1, 2), t[1] = (U)r.range(0, 3) * (U)r.range(0, 1), t[3] = ic_p(at + 0x20);
            for (int i = 0; i < 8; i++) ((uint16_t *)arena<U>(at + 0x20))[i] = (uint16_t)r.next();
        };
        auto label = [text_at](Rng &r) {
            text_at(r, 0x1c800);
            arena<U>(0x60)[0] = ic_p(0x1f00), arena<U>(0x60)[1] = ic_p(0x1c800), *arena<float>(0x68) = nt_real(r) * 40;
            ic_self(0xdc) = (r.next() & ~0x188u) | (r.range(0, 3) ? 8 : 0) | (U)r.range(0, 3) << 7;
            for (U f : {0x108u, 0x10cu, 0xe4u, 0xe8u}) *(float *)&ic_self(f) = nt_real(r);
            ic_self(0xf4) = ic_p(0x1c900), *arena<float>(0x1c904) = nt_real(r), *arena<float>(0x1c908) = nt_real(r);
            *(U *)0x12f83f0 = ic_p(0x1ca00), *(U *)0x12f84c8 = r.range(0, 1) ? ic_p(0x1cb00) : 0;
            for (U f : {0x7cu, 0x80u, 0x84u, 0x88u}) *arena<float>(0x1ca00 + f) = nt_real(r) * 40;
        };
        const std::vector<std::pair<uint32_t, void *>> labels = {{0x692710, (void *)nb_measured}, {0x699ea0, (void *)nb_measurer_made}};
        auto name = [text_at](Rng &r, U at, U of) {
            text_at(r, 0x1c800), text_at(r, 0x1c900);
            ic_self(at) = ic_p(0x1c800), ic_self(of) = ic_p(ic_part_at(r.range(0, 5)));
            *arena<U>(0x1d300) = r.range(0, 3) ? ic_p(0x1c900) : ic_p(0x1c800);
        };
        const std::vector<std::pair<uint32_t, void *>> names = {{0x6a5e20, (void *)&ic_a_part<0x6a5e20, U, U, U>}, {0x6a6ac0, (void *)nb_told}, IC_T(4c2100, U), IC_T(b8ba60, U), {0x4c0850, (void *)&nb_old<0x4c0850>},
            {0xb87790, (void *)&nb_old<0xb87790>}, {0xa7c440, (void *)&ic_a_part<0xa7c440>}, IC_T(a8ac30, U)};
        static const std::vector<IcCase> cases = {
            {0x6e3b40, NONE, true, 1, {}, texts({{0x6e3160, (void *)&nb_start<0x6e3160>}, {0x6be770, (void *)&nb_named_as<0x6be770>}, {0x6e3380, (void *)&nb_in_words<0x6e3380>}}), {}, [=](Rng &r) { line(r, 0x84); }, 'w'},
            {0x6e68c0, NONE, true, 1, {}, texts({{0x6e5e00, (void *)&nb_start<0x6e5e00>}, {0xcd23d0, (void *)&nb_named<0xcd23d0>}, {0x6e5eb0, (void *)&nb_in_words<0x6e5eb0>}}), {}, [=](Rng &r) { line(r, 0x90); }, 'w'},
            {0x6e2560, NONE, true, 1, {}, texts({{0x6e1da0, (void *)&nb_start<0x6e1da0>}, {0xcd23d0, (void *)&nb_named<0xcd23d0>}, {0x6e1e40, (void *)&nb_in_words<0x6e1e40>}}), {}, [=](Rng &r) { line(r, 0x88); }, 'w'},
            {0x6deda0, NONE, true, 1, {}, texts({{0x6de3d0, (void *)&nb_start<0x6de3d0>}, {0x8839b0, (void *)&ic_single<0x8839b0>}, {0x6722d0, (void *)&nb_in_words<0x6722d0>}}), {}, [=](Rng &r) { line(r, 0x84); }, 'w'},
            {0x6e53d0, NONE, true, 1, {}, texts({{0x6e4f40, (void *)&nb_start<0x6e4f40>}, {0xcd23d0, (void *)&nb_named<0xcd23d0>}}), {}, [=](Rng &r) { line(r, 0x84); }, 'w'},
            {0x6aa6c0, NONE, true, 3, {}, texts(labels), {}, label, 'w'},
            {0x6aa8b0, NONE, true, 3, {}, texts(labels), {}, label, 'w'},
            {0x6aa4d0, NONE, true, 2, {}, texts(labels), {}, label, 'w'},
            {0x4d9940, NONE, true, 1, {}, texts(names), {}, [=](Rng &r) { name(r, 0x28, 0x34), ic_self(0x40) = r.range(0, 1) ? ic_p(ic_part_at(1)) : 0; }, 'v'},
            {0x4ec760, NONE, true, 1, {}, texts(names), {}, [=](Rng &r) { name(r, 0x30, 0x2c); }, 'v'},
            {0xb91980, NONE, true, 1, {}, texts(names), {}, [=](Rng &r) { name(r, 0x24, 0x28); }, 'v'},
        };
        for (const IcCase &c : cases) {
            Test t1{c.at, [&c](Rng &r) { ic_set_up(r, c); }, [&c](void *fn) {
                const U shared = *(volatile U *)0x12f84c8;   // (made in some cases: as it was for the next run)
                const Result got = ic_call(c, fn);
                *(volatile U *)0x12f84c8 = shared;
                return got;
            }};
            t1.iterations = 400;
            h6_with(t1, c.stubs, {c.id, 0x12f83f0, 0x12f84c8});
            quick(t1);
        }
    }
#endif
