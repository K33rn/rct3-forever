// Long functions that say the same thing again and again, the tenth lot (forever/src/rewrite/repeats_j.cpp), on what the files before have.
#if EQUIV_PART == 1
static void *__cdecl rpj_alloc(U size) {   // (at times none for a thing whose maker is then left out)
    if ((size == 0x70 || size >= 0x90) && dev_next() % 4 == 0) return dev_note(0xbcdfc0, size), nullptr;
    return re_alloc(size);
}
static void rpj_words(Rng &r, U global, U at, const char *words) { re_text_at(r, at, words), *(U *)(uintptr_t)global = r.range(0, 4) ? ic_p(at + 0x10) : 0; }   // one of the game's own texts, or none
// kinds of attractions
static const struct { U is, name; } RPJ_KINDS[] = {{0x2b8, 0x1303834}, {0x310, 0x12fe178}, {0x254, 0x12fb100}, {0x2ac, 0x1302708}, {0x320, 0x12f9554}, {0x328, 0x13034b4}, {0x318, 0x12f8930}, {0x31c, 0x12fa904}, {0x324, 0x12fce00},
    {0x330, 0x12f9ce0}, {0x334, 0x130029c}, {0x344, 0x13015a4}, {0x348, 0x12fac84}, {0x350, 0x130419c}, {0x354, 0x12fbdec}, {0x338, 0x12fadd4}, {0x33c, 0x12fba6c}};
static U rpj_were[17];
static bool rpj_known;
static void rpj_kinds_back() { for (int i = 0; i < 17 && rpj_known; i++) *(U *)(uintptr_t)RPJ_KINDS[i].name = rpj_were[i]; }
static void rpj_kind(Rng &r) {
    for (int i = 0; i < 17 && !rpj_known; i++) rpj_were[i] = *(U *)(uintptr_t)RPJ_KINDS[i].name;
    rpj_known = true;
    for (U i = 0; i < 17; i++) {
        char name[4] = {(char)('a' + i), 'x', 0, 0};
        rpj_words(r, RPJ_KINDS[i].name, 0x1c200 + i * 0x40, name), ic_self(RPJ_KINDS[i].is) = 100 + (U)r.range(0, 30);
    }
    ic_self(0x240) = (U)r.range(-1, 5), ic_self(0x23c) = ic_p(0x1c000), ic_self(0x248) = ic_p(0x1c040);
    for (U i = 0; i < 6; i++) *arena<U>(0x1c000 + i * 4) = (U)r.range(98, 101), *arena<U>(0x1c040 + i * 4) = (U)r.range(98, 101);
    arena<U>(0x60)[0] = ic_p(0x1c080), arena<U>(0x60)[1] = r.range(0, 1) ? (U)r.range(96, 130) : (U)r.range(98, 99);
    if (!r.range(0, 3)) arena<U>(0x60)[1] = ic_self(RPJ_KINDS[r.range(0, 16)].is);
}
static U *__thiscall rpj_found_by(U *ref, U **name, U table, U one) {
    re_note_bytes(0x410c90, *name), dev_note(0x410c90, table), dev_note(0x410c90, one), ref[0] = dev_next(), ref[2] = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0;
    return ref;
}
// a prize
static void rpj_prize(Rng &r) {
    const U all[] = {0x12fb7b0, 0x12fe290, 0x12fb218, 0x12ff314, 0x1303444, 0x1304768};
    static const char *const NAMES[] = {"# a", "b#", "c", "#d#", "", "f #"};
    for (U i = 0; i < 6; i++) rpj_words(r, all[i], 0x1c200 + i * 0x40, NAMES[i]);
    arena<U>(0x60)[0] = ic_p(0x1c080), ic_self(0x58) = (U)r.range(0, 2), ic_self(0x54) = (U)r.range(-1, 6), ic_self(0x48) = (U)r.range(-9, 999), ic_self(0x4c) = (U)r.range(-9, 999);
}
// fireworks
static const char *__cdecl rpj_own() { dev_note(0xc03a80, 1); return dev_next() % 4 ? re_one_of(RE_WORDS) : nullptr; }
static void __thiscall rpj_looked(void *self, U *in, U *which, U kind) { h6_note<0x9ad0f0>((U)(uintptr_t)self, kind), nb_note(0x9ad0f0, in), nb_note(0x9ad0f0, which), --in[0], --which[0]; }
template <U AT> static U __thiscall rpj_more(void *self) { h6_note<AT>((U)(uintptr_t)self); return (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
// a device told, a kind of door
static U __stdcall rpj_state(void *device, U state, U is) { h6_note<0x7000002>((U)(uintptr_t)device, state, is); return 0; }
static void rpj_setting(Rng &r) {
    rc_noise(r, 0x1c400, 0x1c500), ic_self(0x24c) = ic_p(0x1c000), *arena<U>(0x1c000) = ic_p(0x1c100), *arena<void *>(0x1c1e4) = (void *)rpj_state, ic_self(0xa70) = ic_p(0x1c400);
    *arena<U>(0x1c300) = ic_one_of(r, 0u, ~0u, 1u, r.next(), r.next()), arena<U>(0x60)[0] = (U)r.range(-1, 30), arena<U>(0x60)[1] = r.range(0, 9) ? ic_p(0x1c300) : 0;
}
static U *__thiscall rpj_shape(void *self, U *to) { h6_note<0x500401c>((U)(uintptr_t)self); for (int i = 0; i < 6; i++) dev_note(0x500401c, to[i]), to[i] = dev_next(); return to; }
static U __thiscall rpj_way(void *self) { h6_note<0x5004024>((U)(uintptr_t)self); return dev_next() % 5; }
static U __cdecl rpj_nothing() { dev_note(0x805750, 1); *arena<U>(0x1c22c) = 0, *arena<U>(0x1c240) = ic_p(0x1c260), *arena<U>(0x1c260) = ic_p(0x1c270), *arena<U>(0x1c274) = ic_p(0x1c260); return ic_p(0x1c220); }
static void __thiscall rpj_anew(U *slot) { h6_note<0x7000003>((U)(uintptr_t)slot), *(uint8_t *)(slot + 6) = 0; }
static void rpj_door(Rng &r) {
    rc_same_ids(0x130bbec, {0x130b5c8, 0x13ce3bc}), nt_handles();
    for (U g : {0x12f4e4cu, 0x13cdfe4u}) *(U *)(uintptr_t)g = r.next();
    ic_self(0x1f4) = r.range(0, 2) ? (U)r.range(0, 9) : ~0u, ic_self(0x1f8) = r.next();
    ic_self(0x1d0) = ic_p(0x1c700), ic_self(0x1d4) = ic_p(0x1c720), *arena<U>(0x1c704) = *arena<U>(0x1c720) = ic_p(IC_SELF + 0x1d0);
    for (int k = 0; k < 6; k++) {
        ic_keep(r, ic_part_at(k) + 0x98, true);
        for (U at : {0x64u, 0x68u}) ic_part(k, at) = (U)r.range(-1, 1);
        for (U at : {0x128u, 0x12cu}) ic_part(k, at) = (U)r.range(-1, 1);
    }
}
// a group
static void rpj_group(Rng &r) {
    static const U DOING[] = {8, 0x10, 0x10, 0x10, 3};
    const U doing = DOING[r.range(0, 4)], how = (U)(r.range(0, 4) ? 2 : 1);
    const bool alike = r.range(0, 7) != 0;
    for (int k = 0; k < 6; k++) ic_part(k, 0x190) = alike || r.range(0, 3) ? doing : 1, ic_part(k, 0x194) = alike || r.range(0, 3) ? how : 3;
    if (!ic_self(0x48)) ic_self(0x48) = 1;
    arena<U>(0x60)[0] = ic_p(0x1c080), ic_self(0xe4) = r.range(0, 2) ? 0 : (U)r.range(-1, 7), ic_self(0x7c) = ic_one_of(r, 0xb, 0xb, 0xe, 0x10, 0xc), ic_self(0x9c) = ic_p(0x1c100), *arena<U>(0x1c10c) = r.next();
    rpj_words(r, 0x12f95fc, 0x1c200, "Going to"), *(U *)0x12f95fc = ic_p(0x1c210), rpj_words(r, 0x1302eb0, 0x1c280, "Going home");
}
// trains, guests
static U __thiscall rpj_cars(void *self) { h6_note<0x59acc0>((U)(uintptr_t)self); return ic_p(0x1d000); }
static U __thiscall rpj_sides(void *self) { h6_note<0xbb3e70>((U)(uintptr_t)self); *arena<uint8_t>(0x1cf01) = (uint8_t)(dev_next() % 4); return ic_p(0x1cf00); }
static long double __cdecl rpj_chance() {
    static const float EDGES[] = {0, 0.2f, 0.6f, 0.25f, 0.5f, 0.75f, 0.99999994f};
    dev_note(0x475180, 1);
    return dev_next() % 3 ? (long double)(dev_next() % 1000) / 1000 : (long double)EDGES[dev_next() % 7];
}
static void rpj_names(Rng &r) {
    static const char *const FORMS[] = {"%NAME1% %NAME2%", "%NAME1%", "", "x"};
    rpj_words(r, 0x13054f8, 0x1c200, FORMS[r.range(0, 3)]);
    *arena<uint8_t>(IC_SELF + 0x121) = (uint8_t)r.range(0, 2), re_text_at(r, 0x1c280, "old"), ic_self(0x1b0) = ic_p(0x1c280);
    for (U g : {0x1106d24u, 0x1106d28u, 0x1106d2cu}) *(U *)(uintptr_t)g = (U)r.range(1, 7);
    U at = 0x1c300, list = 0x1c000;
    for (U g : {0x1106d20u, 0x1106d34u, 0x1106d38u}) {
        *(U *)(uintptr_t)g = ic_p(list);
        for (U i = 0; i < 8; i++, at += 0x20) {
            const char name[4] = {(char)('a' + i), (char)('0' + (g >> 2) % 10), 0, 0};
            re_text_at(r, at, name), *arena<U>(list + i * 4) = r.range(0, 5) ? ic_p(at + 0x10) : 0;
        }
        list += 0x40;
    }
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        const auto made = [&](Stubs more) {
            for (const auto &s : Stubs{{0xbcdfc0, (void *)rpj_alloc}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, IC_T(8055c0, U)}) more.push_back(s);
            return more;
        };
        const auto names = [&](Stubs more) {
            for (const auto &s : Stubs{{0x4040f0, (void *)rpg_found}, {0x410c90, (void *)rpj_found_by}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0x49b9f0, (void *)rd_looked_at}}) more.push_back(s);
            return texts(more);
        };
        static const std::vector<NcCase> cases = {
            {{0xa4a750, NONE, true, 2, {}, names({}), {}, rpj_kind, 'w'}, 't', {}},
            {{0x63eed0, NONE, true, 1, {}, texts({{0xddcdb5, (void *)rf_print}, {0xcd23a0, (void *)rpg_put_for}}), {}, rpj_prize, 'w'}, 't', {0x12fb7b0, 0x12fe290, 0x12fb218, 0x12ff314, 0x1303444, 0x1304768}},
            {{0x9b0890, NONE, true, 2, {}, texts({IC_T(9aa6d0), {0xc03a80, (void *)rpj_own}, {0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, {0x9ad0f0, (void *)rpj_looked}, {0x9b0800, (void *)&rpj_more<0x9b0800>}}), {}, [](Rng &r) {
                ic_self(0x14) = r.range(0, 1) * r.next(), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1);
            }, 'v'}, 't', {}},
            {{0x5e2550, 0x12f5608, false, 2, {ic_kept(0x70), ic_kept(0x8c)}, made({{0x5a3a30, (void *)&ne_put<0x5a3a30>}, {0x4e6410, (void *)&ne_put<0x4e6410>}, {0x5d4f10, (void *)&nc_maybe<0x5d4f10>}, {0x5c2c30, (void *)&nc_same<0x5c2c30, U, U, U>}, IC_T(5c42b0, U, U),
                IC_T(5d89c0, U, U, U), {0x5d9720, (void *)&rb_once_in<0x5d9720, 2>}, IC_T(5e1500, U)}), {}, [](Rng &r) {
                nt_handles(), rc_chain(r, 0x15c), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = ic_p(0x1c200), rc_noise(r, 0x1c200, 0x1c300), ic_keep(r, 0x1c28c, true);
            }, 'v'}, 't', {}},
            {{0x5ab390, 0x12f54e0, true, 1, {ic_kept(0x364)}, texts(made({IC_T(533e20, U), {0x59ca00, (void *)&nc_same<0x59ca00, U, U, U>}, {0x5a3a30, (void *)&ne_put<0x5a3a30>}, IC_T(59e330, U, U), IC_T(5bbfd0, U), IC_T(59d710, U)})), {}, [](Rng &r) {
                const U from = 0x1d000;
                nt_handles(), rc_noise(r, from, from + 0x700), arena<U>(0x60)[0] = ic_p(from), ic_keep(r, from + 0x364, true);
                U text = 0x1c200;
                for (U at : {0x37cu, 0x380u, 0x6b4u, 0x6b8u}) {
                    re_text_at(r, text, "old"), re_text_at(r, text + 0x40, "new"), ic_self(at) = ic_p(text), *arena<U>(from + at) = r.range(0, 4) ? ic_p(text + 0x40) : ic_p(text);
                    text += 0x80;
                }
                *arena<U>(from + 0x66c) = (U)r.range(0, 1) * r.next();
            }, 'v'}, 't', {}},
            {{0x5e2130, 0x12f5608, true, 0, {ic_kept(0x54), ic_kept(0x8c)}, texts({IC_T(5dee90), IC_T(5df360), IC_T(5dfb60), {0x5d4fd0, (void *)&nc_maybe<0x5d4fd0>}, IC_T(59de70, U), IC_T(40f730), IC_T(800940)}), {IC_V(0, 0, U)}, [](Rng &r) {
                rc_same_ids(0x12f5608, {0x12f54e0}), rc_chain(r, 0x15c), rc_noise(r, 0x1c000, 0x1c200);
                U room = 0x1c004;
                for (U at : {0x154u, 0x14cu, 0x144u, 0x13cu, 0x134u, 0x12cu, 0x124u, 0x110u, 0xfcu, 0xf4u, 0xecu, 0xe4u, 0xdcu}) ic_self(at) = r.range(0, 3) ? ic_p(room) : 0, room += 0x20;
            }, 'v'}, 't', {0x12f54e0}},
            {{0xc70230, NONE, true, 2, {}, {}, {}, rpj_setting, 'v'}, 't', {}},
            {{0xb2fc40, 0x13ce90c, false, 0, {ic_kept(0x9c)}, {{0xbcdfc0, (void *)rpj_alloc}, {0xb606e0, (void *)&nc_same<0xb606e0, U, U, U, U, U>}, {0xb60b60, (void *)&nc_same<0xb60b60, U, U, U>}}, {}, [](Rng &r) { rc_noise(r, 0x8000, 0x8100); for (int k = 0; k < 6; k++) ic_part(k, 0x7c) = (U)r.range(0, 6); }, 'w'}, 't', {}},
            {{0xa7de70, 0x130bbec, true, 0, {ic_kept(0x1b0), ic_kept(0x1cc)}, {IC_T(4cde30, U), {0x4d0cb0, (void *)&h6tv<0x4d0cb0, U, U, U, U, U, U>}, {0x47dbd0, (void *)&ic_single<0x47dbd0>}, IC_T(734360, U), {0x735d20, (void *)&h6tv<0x735d20, U, U, U, U, U, U, U, U, U, U, U>},
                IC_T(7359a0, U, U, U), IC_T(8055c0, U), {0x805750, (void *)rpj_nothing}, IC_T(a9f110, U, U, U), {0xa7ca50, (void *)&rb_reference<0xa7ca50>}, {0x7cbf50, (void *)&ne_put<0x7cbf50>}, {0x40f730, (void *)nt_plain_gone}, IC_T(ab5b70, U, U)},
                {{0x40, 0x24, (void *)rpj_way}, {0x40, 0x1c, (void *)rpj_shape}, {SELF + 0x1c8, 0, (void *)rpj_anew}}, rpj_door, 'v'}, 't', {0x130b5c8, 0x13ce3bc, 0x12f4e4c, 0x13cdfe4}},
            {{0x7824c0, 0x130654c, false, 1, {ic_handle(0x50), ic_handles(0x60, 0x48, 0x14, 4)}, names({{0x483f00, (void *)&nc_maybe<0x483f00>}, {0x4c0850, (void *)&rpg_text_of<0x4c0850>}, {0x7816f0, (void *)&rpg_says<0x7816f0>}}), {}, rpj_group, 'w'}, 't', {0x12f95fc, 0x1302eb0}},
            {{0x5ea560, 0x12f54e0, false, 2, {ic_kept(0x54)}, {{0x59acc0, (void *)rpj_cars}, {0xbb4280, (void *)&nc_maybe<0xbb4280>}, {0xbb3e70, (void *)rpj_sides}, {0x5e9d60, (void *)&h6tv<0x5e9d60, U, U, U, U, U>}}, {}, [](Rng &r) {
                rc_noise(r, 0x1c800, 0x1c980), *arena<U>(0x1d6f4) = ic_p(0x1c800), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1);
                for (int k = 0; k < 6; k++) *(uint8_t *)&ic_part(k, 0xb4) = (uint8_t)r.range(0, 2);
            }, 'w'}, 't', {}},
            {{0x7c3610, NONE, true, 2, {}, {{0x475180, (void *)rpj_chance}}, {}, [](Rng &r) { arena<U>(0x60)[1] = (U)r.range(-1, 7), ic_self(0x378) = r.next(); }, 'v'}, 't', {}},
            {{0x75a800, NONE, true, 0, {}, texts({{0x475180, (void *)rpj_chance}, {0xcd25c0, (void *)re_without}}), {}, rpj_names, 'v'}, 't', {0x13054f8, 0x1106d24, 0x1106d28, 0x1106d2c, 0x1106d20, 0x1106d34, 0x1106d38}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : got;
            }};
            t1.iterations = n.c.at == 0xa4a750 || n.c.at == 0xc70230 || n.c.at == 0xa7de70 || n.c.at == 0x7824c0 ? 3000 : 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
        rpj_kinds_back();
    }
#endif
