// Long functions that say the same thing again and again, the first lot (forever/src/rewrite/repeats_a.cpp), on what the near_twins files have.
#if EQUIV_PART == 1
static void ra_letters(U at, const char *text) { for (; *text; text++) dev_note(at, (uint8_t)*text); dev_note(at, 0); }   // (ours are not the game's own copies)
static U *__thiscall ra_with_letters(U **text, U *to, const char *more) { nb_note(0x403be0, *text), ra_letters(0x403be0, more); return nb_given(to); }
static U *__fastcall ra_titled(U *to, const char *title, U **text) { ra_letters(0x403ce0, title), nb_note(0x403ce0, *text), *to = nb_text(); return to; }
static U __thiscall ra_is_text(void *self, const char *text) { h6_note<0x403c20>((U)(uintptr_t)self), ra_letters(0x403c20, text); return (dev_next() & ~0xffu) | (dev_next() % 12 == 0); }
template <U AT> static U __thiscall ra_said(void *self, U **text) { h6_note<AT>((U)(uintptr_t)self), nb_note(AT, *text); return dev_next(); }
template <U AT> static U __thiscall ra_text_given(void *self, U *text) { h6_note<AT>((U)(uintptr_t)self), nb_note(AT, text), --text[0]; return dev_next(); }
static U __thiscall ra_letter_at(U **text, U letter, U from) {   // (a digit's worth, or none)
    nb_note(0xbced20, *text), dev_note(0xbced20, letter), dev_note(0xbced20, from);
    return dev_next() % 12 ? dev_next() % 16 : ~0u;
}
static U __thiscall ra_sides(void *self) { h6_note<0xbb3e70>((U)(uintptr_t)self); *arena<U>(0x1f00) = (dev_next() & ~0xffffu) | (dev_next() % 4) << 8 | 0x55; return ic_p(0x1f00); }
static U __fastcall ra_seen(U object, U) { dev_note(0x46c0a0, object); return dev_next() % 9 ? ic_p(ic_part_at(dev_next() % 6)) : 0; }
static U __cdecl ra_no_handle() { dev_note(0x805750, 1); return ic_p(0x1c040); }
static void __thiscall ra_turned(U *turn, const U *a, const U *b) {
    for (int i = 0; i < 13; i++) if (i % 4 != 3) dev_note(0xbedac0, turn[i]);
    for (int i = 0; i < 3; i++) dev_note(0xbedac0, a[i]), dev_note(0xbedac0, b[i]);
    for (int i = 0; i < 12; i++) turn[i] = dev_next();
}
template <U AT, int N> static void __thiscall ra_shown(void *self, const U *turn) { h6_note<AT>((U)(uintptr_t)self); for (int i = 0; i < N; i++) dev_note(AT, turn[i]); }
static void __thiscall ra_colour(U *to, U r, U g, U b) { for (U v : {r, g, b}) dev_note(0x402bf0, v); *to = dev_next(); }
static U __thiscall ra_tables(void *self, const uint8_t *in, U a, U n, const uint8_t *out, U b, U m) {
    h6_note<0xc4de80>((U)(uintptr_t)self, (U)(uintptr_t)in, a, n, (U)(uintptr_t)out, b, m);
    for (U i = 0; i < 0x58; i++) dev_note(0xc4de80, ((uint8_t *)0x13e6d48)[i]);
    memset((void *)0x13e6d48, 0xcd, 0x58);
    return dev_next();
}
static void ra_text(Rng &r, U at, const char *start = nullptr) {   // a text of the case's own, with room for 0x20 letters
    U *const t = arena<U>(at);
    uint16_t *const c = arena<uint16_t>(at + 0x20);
    int n = 0;
    if (start) for (; start[n]; n++) c[n] = (uint16_t)start[n];
    const int more = r.range(0, start ? 11 : 5);
    for (int i = 0; i < more; i++) c[n++] = start && r.range(0, 1) ? (uint16_t)(r.range(0, 3) ? ',' : ')') : (uint16_t)(r.next() | 0x100);
    if (start && r.range(0, 7) == 0) c[r.range(0, 7)] = (uint16_t)r.next();
    c[n] = 0, t[0] = (U)r.range(1, 2), t[1] = (U)n, t[2] = 0x20, t[3] = ic_p(at + 0x20);
}
static void ra_empty(Rng &r) { *arena<U>(0x1d100) = (U)r.range(1, 3); }   // (the game's own empty text)
static void ra_linked(Rng &r, U at) {   // a link of the thing's own in a list
    const U next = 0x1c300, before = 0x1c308;
    ic_self(at) = ic_p(next), ic_self(at + 4) = ic_p(before), *arena<U>(next + 4) = *arena<U>(before) = ic_p(IC_SELF + at);
}
static void ra_ids(Rng &r, std::initializer_list<U> ids) { for (U g : ids) *(U *)(uintptr_t)g = (U)r.range(0, 2); }
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        auto texts = [](std::vector<std::pair<uint32_t, void *>> more) {
            std::vector<std::pair<uint32_t, void *>> all = {{0xbcdfc0, (void *)nd_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbcffe0, (void *)nb_room}, {0xbcf710, (void *)ng_text_of},
                {0xbcf850, (void *)nb_text_from}, {0xbcf7d0, (void *)nb_text_from_wide}, {0xbd0490, (void *)nb_empty}, {0x4040f0, (void *)nb_found}, {0xbd1880, (void *)nb_found_gone}};
            all.insert(all.end(), more.begin(), more.end());
            return all;
        };
        const std::vector<std::pair<uint32_t, void *>> handed = {{0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}};
        const auto languages = texts({{0x453630, (void *)nb_named_as_now}, {0xbce970, (void *)nc_compared}, {0x403c20, (void *)ra_is_text}, {0x403be0, (void *)ra_with_letters}, {0x403bb0, (void *)nc_with_text}, {0x442570, (void *)&nb_start<0x442570>}});
        const auto notes = texts({{0x496fe0, (void *)&ra_said<0x496fe0>}, IC_T(4970d0, U), IC_T(496f70), IC_T(497090), IC_T(4970b0), IC_T(496ea0, U), {0x403ce0, (void *)ra_titled}, {0xbced20, (void *)ra_letter_at}});
        const auto controls = texts({IC_T(6a0560), {0x67b4f0, (void *)&ra_said<0x67b4f0>}});
        const auto sounds = texts({IC_T(5604c0), IC_T(bb4280), {0xbb3e70, (void *)ra_sides}, {0x55f500, (void *)&nc_maybe<0x55f500, U>}, {0x579f00, (void *)&ra_text_given<0x579f00>}});
        std::vector<std::pair<uint32_t, void *>> pieces = {{0xaaf2e0, (void *)&ne_put<0xaaf2e0>}}, moves = {{0x7cbf50, (void *)&ne_put<0x7cbf50>}, IC_T(aae290), IC_T(aaf360), IC_T(abcbb0, U, U, U), IC_T(abca20, U, U, U)};
        for (auto &h : handed) pieces.push_back(h), moves.push_back(h);
        const std::vector<std::pair<uint32_t, void *>> answers = {{0x46c0a0, (void *)ra_seen}, {0x7c3230, (void *)&h6tv<0x7c3230, U, U>}, {0x7c31e0, (void *)&h6tv<0x7c31e0, U, U>}},
            pointed = {{0x825a00, (void *)&nc_maybe<0x825a00, U>}, IC_T(82fc00, U), IC_T(8055c0, U), {0x805700, (void *)nt_handle}, {0x805750, (void *)ra_no_handle}},
            particles = {{0xbedac0, (void *)ra_turned}, {0x9d4fc0, (void *)&ra_shown<0x9d4fc0, 3>}, {0x9d5040, (void *)&ra_shown<0x9d5040, 13>}, {0x9885e0, (void *)&ra_shown<0x9885e0, 13>}, {0x988500, (void *)&ra_shown<0x988500, 13>},
                IC_T(9d4e50, U, U), IC_T(adaab0, U, U), IC_T(af55a0, U, U)},
            lists = {{0xb88d10, (void *)&h6tb<0xb88d10, U>}, {0xb88c30, (void *)&h6tb<0xb88c30, U>}}, colours = {{0x402bf0, (void *)ra_colour}}, tables = {{0xc4de80, (void *)ra_tables}},
            ends = {IC_T(59ab70, U), IC_T(4535f0), IC_T(63a9c0)};
        const std::vector<IcHolder> three = {ic_kept(0xe8), ic_kept(0x104), ic_kept(0x120)}, five = {ic_kept(0xe4), ic_kept(0x100), ic_kept(0x11c), ic_kept(0x138), ic_kept(0x154)};
        const std::vector<U> kinds = {0x12fd688, 0x12fdc1c, 0x1305140, 0x130102c, 0x1305b18, 0x1304f48, 0x12f920c, 0x12fe060, 0x12f9030, 0x1300964, 0x1301b54, 0x12fca48, 0x130443c}, months = {0x1305a1c, 0x13014fc, 0x12fe258, 0x1303888};
        auto one_of_three = [](Rng &r) { ra_ids(r, {0x13417cc, 0x13ce53c, 0x13ce638}); };
        auto to_text = [](Rng &r) { ra_empty(r), arena<U>(0x60)[0] = ic_p(0x1f00); };
        static const std::vector<NcCase> cases = {
            {{0xb39c40, NONE, true, 0, {}, languages, {}, {}, 'b'}, 't', {}},
            {{0x452ed0, NONE, true, 1, {}, languages, {}, [](Rng &r) { ra_text(r, 0x1c800), arena<U>(0x60)[0] = ic_p(0x1c800); }, 'b'}, 't', {}},
            {{0x453430, NONE, true, 0, {}, languages, {}, {}, 'b'}, 't', {}},
            {{0x444100, NONE, true, 4, {}, languages, {}, [=](Rng &r) {
                to_text(r);
                U *const a = arena<U>(0x60);
                a[1] = r.next(), a[2] = (U)r.range(0, 1), a[3] = (r.next() & ~0xffu) | (U)r.range(0, 1);
                for (U m : months) *(U *)(uintptr_t)m = r.range(0, 3) ? r.next() : 0;
            }, 'w'}, '4', months},
            {{0x742e50, NONE, true, 2, {}, notes, {}, [=](Rng &r) {
                to_text(r);
                arena<U>(0x60)[1] = ic_p(0x1c000);
                for (int i = 0; i < 20; i++) arena<U>(0x1c000)[i] = i == 1 ? (U)r.range(0, 2) : i == 2 ? (U)r.range(0, 1) : r.next();
            }, 'b'}, 'f', {}},
            {{0x779f30, NONE, true, 1, {}, notes, {}, [=](Rng &r) { memset(arena<void>(0x1d180), 0xcd, 0x80), to_text(r), ic_self(0xe0) = r.range(0, 4) ? r.next() & r.next() : r.next() & ~0x3ffu; }, 'w'}, 't', {}},
            {{0x401c30, NONE, true, 1, {}, notes, {}, [](Rng &r) { ra_text(r, 0x1c800, "Design("), arena<U>(0x60)[0] = ic_p(0x1c800); }, 'w'}, 't', {}},
            {{0x6f07f0, NONE, true, 2, {}, notes, {}, [=](Rng &r) { to_text(r), arena<U>(0x60)[1] = r.range(0, 9) ? (U)r.range(0, 14) : r.next(); for (U k : kinds) *(U *)(uintptr_t)k = r.range(0, 3) ? r.next() : 0; }, 'w'}, 't', kinds},
            {{0x5fe390, NONE, true, 0, {}, controls, {IC_V(SELF, 0xe4)}, [](Rng &r) {
                ra_empty(r);
                ic_self(0x104) = ic_p(ic_part_at(0)), ic_self(0xfc) = ic_p(ic_part_at(1)), ic_part(0, 0x2cc) = ic_p(0x1c600), ic_part(1, 0x2cc) = ic_p(0x1c620);
                for (int i = 0; i < 5; i++) ra_text(r, 0x1c800 + i * 0x80), arena<U>(i < 2 ? 0x1c600 + i * 4 : 0x1c618 + i * 4)[0] = r.range(0, 7) ? ic_p(0x1c800 + i * 0x80) : ic_p(0x1d100);
            }, 'v'}, 't', {}},
            {{0x562520, NONE, true, 2, {ic_kept(0x48)}, sounds, {}, [](Rng &r) {
                for (int k = 0; k < 6; k++) ic_part(k, 0x6f4) = ic_p(ic_part_at(k)), ic_part(k, 0x178) = (U)r.range(0, 1) * r.next();
                *(U *)0x12f53a0 = (U)r.range(78, 83);
                for (int i = 0; i < 2; i++) arena<U>(0x60)[i] = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0);
                for (int i = 0; i < 8; i++) ic_self(0x2b0 + i * 4) = 0;
            }, 'v'}, 't', {0x12f53a0}},
            {{0xab57a0, 0x13ce028, true, 1, {}, pieces, {}, [](Rng &r) { nt_handles(), arena<U>(0x60)[0] = ic_p(0x1d400), ic_keep(r, 0x1d554, true), ic_keep(r, 0x1d570, true); }, 'v'}, 't', {}},
            {{0xa97f70, 0x13ce3bc, true, 1, {ic_kept(0x64)}, moves, {}, [](Rng &r) {
                nt_handles(), ra_linked(r, 0x94);
                arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
                for (int k = 0; k < 6; k++) {
                    const U head = 0x1c400 + k * 0x20;
                    ic_part(k, 0x1c4) = ic_p(head), *arena<U>(head + 4) = ic_p(head + 0x10), *arena<U>(head + 0x10) = ic_p(head);
                }
                ic_self(0x8c) = r.range(0, 4) ? 6 : (U)r.range(0, 9);
            }, 'v'}, 't', {}},
            {{0x784dd0, 0x1309020, false, 1, {ic_kept(0x108)}, answers, {}, [](Rng &r) {
                arena<U>(0x60)[0] = r.range(0, 4) ? (U)r.range(1, 2) : (U)r.range(-1, 8);
                for (int i = 0; i < 7; i++) ic_hold(r, IC_SELF + 0x60 + i * 0x14, true);
                for (int k = 0; k < 6; k++) ic_part(k, 0xb8) = r.range(0, 1) ? 0x46 : (U)r.range(0, 1), ic_part(k, 0x11c) = r.range(0, 5) ? (U)r.range(0, 1) : 0x46, ic_part(k, 0xa0) = ic_p(ic_part_at(k));
            }, 'b'}, 't', {}},
            {{0x825da0, 0x130bbec, true, 1, {ic_handle(0x134), ic_handle(0x120)}, pointed, {{SELF + 0x130, 0, (void *)&h6tv<0x5000000>}}, [](Rng &r) {
                nt_handles(), ra_linked(r, 0x138), ra_ids(r, {0x130b5c8});
                for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, true);
            }, 'v'}, 't', {0x130b5c8}},
            {{0xa7bf80, 0x130bbec, true, 1, {ic_kept(0x1b0)}, {}, {}, [](Rng &r) {
                arena<U>(0x60)[0] = ic_p(0x1f00), ra_ids(r, {0x130b5c8});
                for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, false);
            }, 'w'}, 't', {0x130b5c8}},
            {{0x9acb70, NONE, true, 0, three, particles, {}, one_of_three, 'v'}, 't', {0x13417cc, 0x13ce53c, 0x13ce638}},
            {{0x9ac930, NONE, true, 0, three, particles, {}, one_of_three, 'v'}, 't', {0x13417cc, 0x13ce53c, 0x13ce638}},
            {{0xb8be80, NONE, true, 1, five, lists, {}, [](Rng &r) { ra_ids(r, {0x13d0188, 0x13d0198}); }, 'b'}, 't', {0x13d0188, 0x13d0198}},
            {{0xb8bc50, NONE, true, 2, five, lists, {}, [](Rng &r) { ra_ids(r, {0x13d0188, 0x13d0198}), arena<U>(0x60)[0] = r.range(0, 9) ? (U)r.range(0, 6) : r.next(), arena<U>(0x60)[1] = r.range(0, 1) ? ic_p(0x1f00) : 0; }, 'b'}, 't', {0x13d0188, 0x13d0198}},
            {{0x611c20, NONE, true, 2, {}, colours, {}, [](Rng &r) { arena<U>(0x60)[0] = ic_p(0x1f00), arena<U>(0x60)[1] = r.range(0, 5) ? 1u << r.range(0, 31) : r.range(0, 1) ? (U)r.range(-3, 70) : r.next(); }, 'w'}, 't', {}},
            {{0xc90590, NONE, true, 1, {}, tables, {}, [](Rng &r) { memset((void *)0x13e6d48, 0xcd, 0x58), *(U *)0x13e6da0 = r.range(0, 2) ? (r.next() & ~3u) | (U)r.range(0, 3) : 0; }, 'w'}, 't', {0x13e6da0}},
            {{0x5449b0, 0x12f54e0, true, 0, {}, ends, {IC_V(0, 0, U)}, [](Rng &r) {
                *(U *)0x10eeab0 = r.next();
                for (U at = 0xf8; at <= 0x1a8; at += 4) ic_self(at) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
                ic_self(0xf0) = r.range(0, 5) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
                for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x364, true);
            }, 'v'}, 't', {0x10eeab0}},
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
