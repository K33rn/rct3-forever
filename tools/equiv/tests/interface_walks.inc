// More functions that reach parts of other objects (forever/src/rewrite/interface_walks.cpp), on the arena and the stand-ins of
// interface_calls.inc.
#if EQUIV_PART == 1
template <U AT> static int32_t __thiscall iw_first(void *self) {   // a place, at times none (-1)
    h6_note<AT>((U)(uintptr_t)self);
    return (int32_t)(dev_next() % 4) - 1;
}
template <U AT, int WORDS, class... A> static U __thiscall iw_shown(void *self, A... a) {   // given an address last: what is there is noted
    const U all[] = {(U)a...};
    const U *const there = (const U *)(uintptr_t)all[sizeof...(a) - 1];
    dev_note(AT, h6_at(self));
    for (int i = 0; i + 1 < (int)sizeof...(a); i++) dev_note(AT + 1, all[i]);
    for (int i = 0; i < WORDS; i++) h6_note<AT>(there[i]);
    return dev_next();
}
static U __fastcall iw_world(U a, U b) { h6_note<0x8749e0>(a, b); return ic_p(IC_ITEMS); }
static U __thiscall iw_known(void *self) { h6_note<0x558f80>((U)(uintptr_t)self); return *arena<U>(0x1f00); }
static U __thiscall iw_row(void *self) { h6_note<0x557bb0>((U)(uintptr_t)self); return ic_p(0x1f00); }
static U __thiscall iw_leaves(void *self, U a) {   // the first of the list destroyed: the list begins at the next
    h6_note<0x929b20>((U)(uintptr_t)self, a);
    ic_self(0x6c) = *(U *)(uintptr_t)ic_self(0x6c);
    return dev_next();
}
#else
    {
        const U SELF = 0x10000, MEMBER = 0x130654c, LISTED = 0x133a158, PIECE = 0x12f5638, LIGHT = 0x13417cc;
        auto arg = [](U v) { arena<U>(0x60)[0] = v; };
        auto some_part = [](Rng &r) { return r.range(0, 5) ? ic_p(ic_part_at(r.range(0, 5))) : 0; };
        auto other = [](Rng &r, U at) {
            ic_self(at) = ic_p(0x1f80), *arena<U>(0x1f80) = ic_p(0x1fa0);
            for (int k = 0; k < 4; k++) *arena<void *>(0x1fa0 + k * 4) = (void *)&h6tv<0x6000001, U>;
        };
        auto states = [](Rng &r) {
            for (int k = 0; k < 6; k++) ic_part(k, 0x190) = ic_one_of(r, 0xd, 0xd, 0xd, 0x10, 0x10, 0x10, 0xf), ic_part(k, 0x194) = (U)r.range(1, 7);
            ic_self(0x7c) = (U)r.range(0xc, 0xd);
        };
        auto listed = [](Rng &r, U at, bool none) {
            ic_list(r, IC_SELF + at, true);
            for (int i = 0; i < 4; i++) ic_keep(r, IC_ITEMS + i * 0x40 + 4, none);
        };
        auto placed = [](Rng &r) {   // how many is in what the holder begins with; at times a place is empty
            ic_self(0) = ic_p(0x1f00), *arena<U>(0x1f6c) = (U)r.range(0, 5);
            for (int k = 0; k < 6; k++) ((uint8_t *)&ic_part(k, 0))[0x131] = (uint8_t)r.range(0, 1);
            if (r.range(0, 1)) *arena<U>(IC_ITEMS + r.range(0, 4) * 0x14 + 4) = ic_p(IC_HANDLES + 0x90);
        };
        auto place_parts = [](Rng &r) {
            ic_self(0x7b4) = (U)r.range(0, 5);
            for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x10, true);
        };
        auto pages = [](Rng &r) { ic_self(0x24c) = (U)r.range(-1, 3); };
        const std::vector<IcHolder> members = {ic_handles(0x60, 0x48, 0x14, 4)}, seen_members = {ic_handles(0x20, 8, 0x14, 4)};
        const std::vector<IcHolder> turns = {ic_handles(4, 0xc, 0x14, 4)}, row = {ic_keeps(0xc0, 0xc4, 0x1c, 4)}, lights = {ic_handle(0x4c), ic_handle(0x60)};
        const std::pair<U, void *> next_piece = {0x5d49d0, (void *)&ic_next<0x5d49d0>}, pages_there = {0x4df150, (void *)&ic_small<0x4df150, 4>};
        static const std::vector<IcCase> cases = {
            {0x671d60, 0x13412b8, false, 0, {ic_handle(0x130)}, {IC_T(9817b0)}, {}, {}, 'w'},
            {0x74de60, 0x13064bc, true, 1, turns, {{0x745070, (void *)&ic_small<0x745070, 2, U, U>}, IC_T(744f60, U)}, {}, [=](Rng &r) { arg((U)r.range(0, 4)), ic_self(0x18) = (U)r.range(0, 3), ic_self(0x1c) = (U)r.range(-1, 3); }, 'v'},
            {0x774dc0, MEMBER, false, 0, members, {}, {}, [=](Rng &r) { states(r); if (r.range(0, 1)) for (int k = 0; k < 6; k++) if (ic_part(k, 0x190) == 0x10) ic_part(k, 0x194) = 2; }, 'b'},
            {0x92bec0, LISTED, true, 0, {}, {IC_T(919c40), IC_T(928770)}, {}, [=](Rng &r) { listed(r, 0x6c, true); }, 'w'},
            {0x92bf40, LISTED, true, 0, {}, {IC_T(919c60), IC_T(928770)}, {}, [=](Rng &r) { listed(r, 0x6c, true); }, 'w'},
            {0x552bc0, 0x12f51b4, false, 0, {ic_handle(0x44)}, {IC_T(5ae6f0, U)}, {IC_V(0, 0x130, U), {SELF, 0x68, (void *)&ic_a_part<0x68>}}, [](Rng &r) {
                 for (int k = 0; k < 6; k++) ic_part(k, 0x3d4) = (U)r.range(-1, 1);
                 ic_self(0xf4) = ic_one_of(r, 2, 2, 2, 1);
                 if (r.range(0, 3) == 0) *(void **)(uintptr_t)(ic_self(0) + 0x68) = (void *)&ic_small<0x68, 1>; }, 'v'},
            {0x56a0c0, 0x12f5300, true, 1, {}, {{0x5637a0, (void *)&iw_first<0x5637a0>}, IC_T(560f80), {0x5a2ca0, (void *)&ic_next<0x5a2ca0, U>}}, {}, place_parts, 'w'},
            {0x774340, MEMBER, false, 0, members, {IC_T(7cd220, U, U)}, {}, states, 'v'},
            {0x8b15a0, MEMBER, true, 1, {}, {}, {}, [=](Rng &r) { ic_self(0x7c) = ic_p(IC_ITEMS); for (int i = 0; i < 4; i++) ic_keep(r, IC_ITEMS + i * 0x1c + 4, true); arg(some_part(r)); }, 'w'},
            {0xa06560, 0x130b5c8, false, 0, {ic_handles(0x44, 0x48, 0x14, 4)}, {IC_T(82bce0), IC_T(828860, U)}, {}, placed, 'v'},
            {0xba4cf0, 0x13d05fc, true, 1, {ic_handles(0, 8, 0x14, 4)}, {{0xbce970, (void *)&ic_small<0xbce970, 2, U>}}, {}, {}, 'w'},
            {0x518300, 0x12f537c, true, 1, {ic_kept(0x16c)}, {{0x5121d0, (void *)&iw_first<0x5121d0>}, IC_T(560f80), IC_T(5a2ca0, U)}, {}, {}, 'w'},
            {0x59b170, PIECE, true, 1, {ic_kept(0x70)}, {next_piece, IC_T(5e7520, U), IC_T(59ad50, U)}, {}, {}, 'w'},
            {0x8362d0, 0x1310f90, true, 1, {ic_kept(0x180)}, {IC_T(67a580, U)}, {}, [=](Rng &r) { other(r, 0x300), *arena<void *>(0x1fac) = (void *)&ic_small<0xc, 2, U>, arg(r.range(0, 3) ? ic_p(0x1f80) : 0); }, 'v'},
            {0x4e0bc0, 0x12f4b54, true, 0, {ic_kept(0x38)}, {pages_there, IC_T(4ded50), IC_T(503930)}, {}, pages, 'v'},
            {0x4e0c50, 0x12f4b54, true, 0, {ic_kept(0x38)}, {pages_there, IC_T(4ded50), IC_T(5039f0)}, {}, pages, 'v'},
            {0x98c7f0, 0x130b5c8, true, 1, {ic_keeps(0x40, 0x48, 0x28, 0xc)}, {}, {}, [=](Rng &r) { arg(some_part(r)); }, 'w'},
            {0x59da80, PIECE, true, 1, {ic_kept(0x70)}, {next_piece, IC_T(5ea7e0, U), IC_T(59c270, U, U)}, {}, {}, 'w'},
            {0x562cf0, 0x12f50d4, true, 0, row, {IC_T(51e990)}, {}, {}, 'v'},
            {0x562f70, 0x12f50d4, true, 0, row, {IC_T(50eb50)}, {}, {}, 'v'},
            {0x563000, 0x12f50d4, true, 0, row, {IC_T(50e6d0)}, {}, {}, 'w'},
            {0x591f40, 0x13427cc, true, 1, {}, {}, {}, [=](Rng &r) { listed(r, 0x220, true), arg((U)r.range(-1, 4)); }, 'w'},
            {0xb894e0, 0x13ce704, true, 1, {ic_keeps(0x60, 0x64, 0x1c, 4)}, {}, {IC_V(0, 0x1c, U)}, {}, 'v'},
            {0x74e4b0, 0x13064bc, true, 0, turns, {IC_T(743c20), IC_T(744a90), IC_T(742240, U), IC_T(74de60, U)}, {}, [](Rng &r) {
                 *(U *)0x13064a4 = r.next(), ic_self(0x10) = (U)r.range(-1, 4), ic_hold(r, IC_ITEMS - 0x10, true); }, 'v'},
            {0x56f8a0, PIECE, true, 1, {ic_kept(0xdc)}, {{0x5d4e20, (void *)&ic_small<0x5d4e20, 2, U>}, {0x56a530, (void *)&ic_small<0x56a530, 2>}}, {IC_V(SELF, 0x34, U)}, [=](Rng &r) { arg(ic_p(0x1f00)); }, 'v'},
            {0x782430, MEMBER, false, 1, members, {IC_T(781c40, U)}, {IC_V(0, 0xf8)}, [=](Rng &r) { arg(some_part(r)); }, 'v'},
            {0x574950, 0x12f5544, false, 1, {ic_kept(0x48)}, {IC_T(565dc0, U), IC_T(566b50, U), IC_T(56f410, U), IC_T(566390, U), IC_T(5615d0, U), IC_T(561550, U)}, {}, [](Rng &r) { for (int k = 0; k < 6; k++) ic_part(k, 0x38c) = (U)r.range(3, 5); }, 'w'},
            {0x7748b0, MEMBER, false, 1, seen_members, {}, {{0x400, 0x14, (void *)&ic_small<0x14, 2, U>}, {0x400, 0x40, (void *)&ic_small<0x40, 2>}}, {}, 'b'},
            {0x929670, LISTED, true, 1, {}, {{0x9177b0, (void *)&ic_small<0x9177b0, 2, U>}}, {}, [=](Rng &r) { listed(r, 0x6c, true); }, 'b'},
            {0xa062f0, 0x130b5c8, true, 3, {ic_handles(0x44, 0x48, 0x14, 4)}, {{0x82fb30, (void *)&iw_shown<0x82fb30, 3, U, U>}}, {}, placed, 'v'},
            {0xb45310, 0x13d0058, false, 0, {ic_keeps(0x7c, 0x78, 0x1c, 4)}, {}, {{0, 0x1c, (void *)&ic_small<0x1c, 5>}}, [](Rng &r) { if (r.range(0, 5) == 0) ic_self(0x78) = (U)-1; }, 'b'},
            {0x512250, 0x12f515c, false, 0, {ic_keeps(0x310, 0x314, 0x1c, 4)}, {}, {IC_V(0, 0x3c)}, {}, 'v'},
            {0x5122f0, 0x12f515c, false, 1, {ic_keeps(0x310, 0x314, 0x1c, 4)}, {}, {IC_V(0, 0x40, U)}, {}, 'v'},
            {0x537b90, 0x1310f90, true, 0, {}, {IC_T(4de430), {0x8749e0, (void *)iw_world}, IC_T(536880, U)}, {}, [](Rng &r) { ic_hold(r, IC_ITEMS + 0x22c, true); }, 'w'},
            {0x4ab750, 0x130bbec, true, 0, {ic_kept(0x3b0)}, {{0x846ae0, (void *)&ic_a_part<0x846ae0>}}, {}, [](Rng &r) { for (int k = 0; k < 6; k++) ic_part(k, 0x98) = (U)r.range(1, 9); }, 'w'},
            {0x4d45c0, 0x12f54e0, true, 0, {ic_kept(0x364)}, {IC_T(59b030), {0x5d4fd0, (void *)&ic_a_part<0x5d4fd0>}}, {{0x40, 0x94, (void *)&ic_a_part<0x94>}}, [](Rng &r) {
                 for (int k = 0; k < 6; k++) ic_part(k, 0x18) = r.next() | (r.range(0, 1) ? 0x400000 : 0), ic_part(k, 0xe4) = (U)r.range(-1, 3); }, 'w'},
            {0x531830, 0x12f5338, false, 1, {ic_kept(0x208)}, {{0x557bb0, (void *)iw_row}}, {}, [](Rng &r) { ic_list(r, 0x1f00, true); }, 'w'},
            {0x549000, LIGHT, true, 0, lights, {IC_T(9d4e40, U), IC_T(9d4ea0)}, {}, {}, 'v'},
            {0x548f60, LIGHT, true, 0, lights, {IC_T(9d4e40, U), IC_T(9d4e50, U, U)}, {}, {}, 'v'},
            {0x549b10, LIGHT, true, 0, lights, {IC_T(9d5970)}, {}, [=](Rng &r) { other(r, 0x70); if (r.range(0, 1)) ic_self(0x70) = 0; }, 'v'},
            {0x835350, 0x130b604, true, 1, {ic_handle((U)-0x2c)}, {IC_T(4de970, U)}, {IC_V(0, 0x1c, U)}, [=](Rng &r) { arg(ic_p(0x1f00)); }, 'v'},
            {0x518400, 0x12f5300, true, 0, {}, {{0x518300, (void *)&ic_next<0x518300, U>}}, {}, place_parts, 'w'},
            {0x518490, 0x12f5300, true, 1, {}, {{0x518300, (void *)&ic_next<0x518300, U>}, {0x4d1840, (void *)&ic_next<0x4d1840>}}, {}, [=](Rng &r) { place_parts(r), arg((r.next() & ~0xffu) | (U)r.range(0, 2)); }, 'v'},
            {0x535520, 0x130b5c8, true, 1, {}, {IC_T(532e30, U), {0x558f80, (void *)iw_known}, IC_T(830210)}, {{SELF, 0x138, (void *)&ic_small<0x138, 4>}}, [=](Rng &r) {
                 for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, true);
                 *arena<U>(0x1f00) = some_part(r), arg((U)r.range(-1, 3)); }, 'w'},
            {0x59bcc0, PIECE, true, 2, {ic_kept(0x30)}, {next_piece}, {IC_V(0x40, 0x10, U, U)}, [](Rng &r) { arena<U>(0x60)[0] = (U)r.range(0, 1), arena<U>(0x60)[1] = ic_p(0x1f00); }, 'v'},
            {0x5527c0, 0x12f51b4, true, 0, {ic_handle(0x44)}, {}, {IC_V(0, 0x174, U)}, {}, 'w'},
            {0x5d6b60, 0x12f537c, true, 1, {ic_keeps(0xf4, 0xf8, 0x1c, 4)}, {}, {}, [=](Rng &r) { ic_self(0x134) = ic_p(0x1f00); for (int i = 0; i < 5; i++) *arena<U>(0x1f0c + i * 0x14) = (U)r.range(0, 4); arg((U)r.range(0, 4)); }, 'w'},
            {0xae5ca0, 0x13ce570, true, 0, {ic_keeps(0, 4, 0x1c, 4)}, {IC_T(ae4f40, U)}, {IC_V(0, 0, U)}, {}, 'w'},
            {0x929b20, LISTED, false, 0, {}, {}, {{0, 0, (void *)iw_leaves}}, [=](Rng &r) {
                 listed(r, 0x6c, false);
                 for (int i = 0; i < 2; i++) ic_self(0x328 + i * 4) = ic_p(0x1f00 + i * 0x40), *arena<U>(0x1f20 + i * 0x40) = ic_p(0x1f80 + i * 0x20); }, 'v'},
            {0x5a3e10, 0x12f54e0, false, 0, {ic_kept(0x364)}, {IC_T(532bb0), IC_T(4aa3e0)}, {{0x40, 0x80, (void *)&iw_shown<0x80, 3, U>}}, {}, 'w'},
            {0x5b5440, 0x12f54e0, true, 1, {ic_kept(0x364)}, {{0x5a3eb0, (void *)&ic_small<0x5a3eb0, 2>}, {0xbb41e0, (void *)&ic_small<0xbb41e0, 2>}, IC_T(5b04e0, U)}, {}, [=](Rng &r) { arg((r.next() & ~0xffu) | (U)r.range(0, 1)); }, 'w'},
            {0x5590a0, 0x130bbec, true, 1, {ic_kept(4)}, {IC_T(4d0cb0, U, U, U, U, U, U)}, {IC_V(0x40, 0x24)}, [](Rng &r) { *(U *)0x12f4e4c = r.next(), ic_self(0x88) = (U)r.range(-2, 1); }, 'v'},
            {0x559140, 0x130bbec, true, 1, {ic_kept(0x20)}, {IC_T(4d0cb0, U, U, U, U, U, U)}, {IC_V(0x40, 0x24)}, [](Rng &r) { *(U *)0x12f4e4c = r.next(), ic_self(0x8c) = (U)r.range(-2, 1); }, 'v'},
        };
        for (const IcCase &c : cases) {
            Test t1{c.at, [&c](Rng &r) { ic_set_up(r, c); }, [&c](void *fn) { return ic_call(c, fn); }};
            t1.iterations = 300;
            h6_with(t1, c.stubs, {c.id, 0x13064a4, 0x12f4e4c});
            quick(t1);
        }
    }
#endif
