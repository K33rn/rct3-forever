// Short functions that ask what they refer to over and over (forever/src/rewrite/repeats_zzzp.cpp).
#if EQUIV_PART == 1
enum : U { BRIEF_THINGS = 0x11000, BRIEF_REFS = 0x12000 };   // (0x200 bytes and 0x40 bytes each)
static void brief_fresh(Rng &r) { au_fresh(r, 0x12800), *arena<U>(0x2c) = 0x8000, *arena<U>(0x1d208) = 0; }
static U brief_thing(U k) { return ic_p(BRIEF_THINGS + k * 0x200); }
static bool brief_often(Rng &r) { return r.range(0, 5) != 0; }
static void brief_ref(Rng &r, U holder, U part, U id, U k) { rsr_ref(r, holder, part, id, BRIEF_REFS + k * 0x40); }   // (+4 of the reference on)
static void __fastcall brief_plain(U **to, U **from) { nb_note(0xcd27d0, *from), *to = (U *)(uintptr_t)wordy_any(); }
static U __thiscall brief_compared(U **one, U **other) { return nb_note(0xbce970, *one), nb_note(0xbce971, *other), dev_next(); }
static U **__thiscall brief_with(U **text, U **to, U **more) { nb_note(0x403bb0, *text), nb_note(0x403bb1, *more), *to = (U *)(uintptr_t)wordy_any(); return to; }
static U **__thiscall brief_with_letters(U **text, U **to, const char *more) { nb_note(0x403be0, *text), ra_letters(0x403be0, more), *to = (U *)(uintptr_t)wordy_any(); return to; }
static U *__thiscall brief_picture(U *ref, const char *name, U table, U one) {
    ra_letters(0x41cb90, name), dev_note(0x41cb90, table), dev_note(0x41cb90, one);
    for (U i = 0; i < 7; i++) ref[i] = dev_next();
    return ref;
}
static void __fastcall brief_looked(U **ref) { dev_note(0x431360, (*ref)[0]); }
static void *__cdecl brief_alloc(U size) { return dev_next() % 6 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static void __thiscall brief_nothing(U *to, U what) { dev_note(0xbd05b0, what), *to = dev_next(); }
static void __thiscall brief_longer(U *list, U many) { h6_note<0x814a20>((U)(uintptr_t)list, many), list[0] = ic_p(AU_B), list[1] = many; }
static const float *__thiscall brief_box(U self, float *room) { return dev_note(0x7001040, self), room[0] = rpx_float(), room[1] = rpx_float(), room; }
static float brief_edge(Rng &r) { static const float AT[] = {-1, 1, 0, 0.5f, -0.5f, 0.99f, -0.99f, 1.01f, -1.01f}; return r.range(0, 2) ? AT[r.range(0, 8)] : r.real(-1.2f, 1.2f); }
static void brief_slope(Rng &r) {
    brief_fresh(r), ic_self(0x90) = (U)r.range(1, 2) + (r.range(0, 9) == 0), ic_self(0x7c) = r.range(0, 5) ? 1u << r.range(0, 3) : (U)r.range(0, 9);
    arena<float>(0x60)[0] = brief_edge(r), arena<float>(0x60)[1] = r.range(0, 60) ? brief_edge(r) : __builtin_nanf("");
}
static void brief_list(Rng &r) {
    brief_fresh(r);
    rpv_global(0x130b388) = (U)r.range(0, 9), rpv_global(0x130b414) = ic_p(AU_A), rpv_global(0x130b418) = (U)r.range(0, 12);
}
static void brief_placed(Rng &r) {
    brief_fresh(r), rpv_global(0x130bbec) = 0, rpv_global(0x130b5c8) = 1;
    const U piece = BRIEF_THINGS, design = BRIEF_THINGS + 0x200;
    brief_ref(r, IC_SELF + 0x20, brief_often(r) ? ic_p(piece) : 0, 0, 0), brief_ref(r, piece + 0x98, brief_often(r) ? ic_p(design) : 0, 1, 1);
    au_floats(r, design + 0x120, design + 0x12c, 90), *arena<U>(design + 0xac) = (U)r.range(0, 4);
}
static void brief_boxes(Rng &r) {
    brief_fresh(r);
    for (U k = 0; k < 8; k++) ic_self(0x15c + k * 4) = ic_p(AU_A + k * 0x10), rpq_table(AU_A + k * 0x10, WORDY_TABLES, {{0x20, (void *)brief_box}});
    ic_self(0x158) = ic_p(AU_B), au_floats(r, AU_B + 0x80, AU_B + 0x8c, 99);
}
static void brief_four(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce450) = 2;
    for (U k = 0; k < 4; k++) brief_ref(r, IC_SELF + 0x4c + k * 0x1c, brief_often(r) ? brief_thing(k) : 0, 2, k);
}
static void brief_trains(Rng &r) {
    brief_fresh(r), rpv_global(0x12f537c) = 1;
    U ref = 0;
    for (U k = 0; k < 3; k++) {
        ic_self(0xec + k * 8) = ic_p(BRIEF_THINGS + k * 0x100), ic_self(0xf0 + k * 8) = (U)r.range(-1, 4);
        for (U i = 0; i < 4; i++, ref++) brief_ref(r, BRIEF_THINGS + k * 0x100 + i * 0x1c + 4, brief_often(r) ? r.next() | 1 : 0, 1, ref);
    }
}
static void brief_pairs(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce3bc) = 0, ic_self(0x5c) = ic_p(BRIEF_THINGS), ic_self(0x60) = (U)r.range(-1, 4);
    for (U k = 0; k < 8; k++) brief_ref(r, BRIEF_THINGS + k / 2 * 0x58 + k % 2 * 0x1c + 4, r.range(0, 2) ? r.next() | 1 : 0, 0, k);
}
static void brief_goes(Rng &r) {
    brief_fresh(r), rpv_global(0x12f4eb0) = 1, *arena<U>(0x1effc) = 0;
    for (U k = 0; k < 2; k++) {
        const U link = 0x48 + k * 0x14, next = 0x1c300 + k * 0x20, before = next + 0x10;
        ic_self(link) = ic_p(next), ic_self(link + 4) = ic_p(before), *arena<U>(next + 4) = *arena<U>(before) = ic_p(IC_SELF + link);
        rpq_table(IC_SELF + 0x40 + k * 0x14, WORDY_TABLES + 0x40, {AUV(0, 7001041, AuAny, AuW)});
    }
    rpq_table(IC_SELF, WORDY_TABLES, {AUV(0x1c, 7001042, AuAny, AuW)}), rpq_table(BRIEF_THINGS, WORDY_TABLES + 0x80, {AUV(0x24, 7001043, AuAny, AuW, AuW)});
    brief_ref(r, IC_SELF + 0xc8, r.range(0, 2) ? ic_p(BRIEF_THINGS) : 0, 1, 0), nt_handles();
}
static void brief_settings(Rng &r) {
    brief_fresh(r), rpv_global(0x1309020) = 0, rpv_global(0x12f4c64) = 2;
    rpq_table(IC_SELF, WORDY_TABLES, {AUV(0, 7001044, AuAny, AuW, AuW)}), rpq_table(BRIEF_THINGS + 0x200, WORDY_TABLES + 0x80, {AUV(0x78, 7001045, AuAny, AuW, AuW)});
    brief_ref(r, AU_A, brief_often(r) ? brief_thing(0) : 0, 0, 0), brief_ref(r, AU_A, brief_often(r) ? brief_thing(1) : 0, 2, 1);
    ic_self(0x58) = ic_p(BRIEF_REFS), ic_self(0x44) = ic_p(BRIEF_REFS + 0x40);
}
static void brief_row(Rng &r) {
    brief_fresh(r), rpv_global(0x134269c) = 2;
    const int before = r.range(0, 3), after = r.range(0, 3);
    U ref = 0;
    const auto linked = [&](U at, U to) { brief_ref(r, at, to, 2, ref++); };
    for (int k = 0; k < 3; k++) {   // those before are things 0 to 2, those after 3 to 5
        const U one = BRIEF_THINGS + (U)k * 0x200, other = one + 0x600;
        linked(one + 0x114, k + 1 < before ? brief_thing((U)k + 1) : 0), linked(other + 0x130, k + 1 < after ? brief_thing((U)k + 4) : 0);
    }
    linked(IC_SELF + 0x114, before ? brief_thing(0) : 0), linked(IC_SELF + 0x130, after ? brief_thing(3) : 0);
}
static void brief_switches(Rng &r) { brief_fresh(r), rpv_global(0x13412c8) = 1, brief_ref(r, IC_SELF + 0x2c, brief_often(r) ? brief_thing(0) : 0, 1, 0); }
static void brief_with_parts(Rng &r) {
    brief_fresh(r), rpv_global(0x1309020) = 0, rpv_global(0x130abd4) = (U)r.range(1, 3), rpv_global(0x10ffa08) = (U)r.range(1, 3);
    U *const thing = arena<U>(BRIEF_THINGS);
    thing[0] = ic_p(RSR_TABLES), thing[6] = ic_p(BRIEF_THINGS + 0x40), thing[7] = 3;
    for (U k = 0; k < 3; k++) thing[0x10 + k] = r.range(0, 3) == 0 ? ic_p(BRIEF_THINGS + 0x60) : 0;
    brief_ref(r, IC_SELF + 0x108, brief_often(r) ? ic_p(BRIEF_THINGS) : 0, 0, 0);
}
static void brief_panel(Rng &r) {
    brief_fresh(r), rpv_global(0x10eeab0) = 7, rpq_table(AU_A, WORDY_TABLES, {AUV(0, 7001046, AuAny, AuW, AuW)});
    for (U k = 0; k < 0x16; k++) *arena<U>(AU_A + k * 4) = ic_p(WORDY_TABLES), ic_self(0xf4 + k * 4) = r.range(0, 2) ? ic_p(AU_A + k * 4) : 0;
}
static void brief_rows(Rng &r) {
    brief_fresh(r);
    for (U k = 0; k < 2; k++) {
        U *const row = arena<U>(BRIEF_THINGS + k * 0x200);
        for (U part = 0; part < 2; part++) row[0x3a + part] = ic_p(AU_A + k * 0x20 + part * 0x10), rpq_table(AU_A + k * 0x20 + part * 0x10, WORDY_TABLES, {{0xf4, (void *)&wordy_in<0x7001047>}});
        row[0x3c] = r.range(0, 2) ? r.next() : 0;
    }
    arena<U>(0x60)[0] = r.range(0, 9) ? (U)r.range(0, 1) : (U)r.range(-1, 3), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (r.range(0, 1) ? (U)r.range(1, 255) : 0);
}
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        au_tests({
            {0xa96ee0, brief_slope, [](void *fn) { const float *a = arena<float>(0x60); *arena<double>(0x68) = (double)((long double(__thiscall *)(void *, float, float))fn)(AU_SELF, a[0], a[1]); return 0u; }, {}, {}, 20000},
            {0x532600, [](Rng &r) { brief_fresh(r), *arena<U>(0x60) = (U)r.range(0, 6); }, [](void *fn) { return (U)(uintptr_t)((void *(__fastcall *)(void *, U))fn)(arena<U>(0x64), *arena<U>(0x60)); },
             wordy_texts({{0xbcdfc0, (void *)brief_alloc}, {0xbd05b0, (void *)brief_nothing}}), {}, 2000},
            {0x660e20, [](Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = r.range(0, 20) ? (U)r.range(0, 4) : r.next(), arena<U>(0x60)[1] = r.range(0, 1) ? 0 : r.range(0, 1) ? 1 : r.next(); },
             [](void *fn) { return ((U(__fastcall *)(U, U))fn)(arena<U>(0x60)[0], arena<U>(0x60)[1]); }, {{0x41cb90, (void *)brief_picture}, {0x431360, (void *)brief_looked}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}}, {}, 3000},
            {0x815470, brief_list, [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; }, wordy_texts({{0xbcdfc0, (void *)brief_alloc}, {0x814a20, (void *)brief_longer}}), {0x130b388, 0x130b414, 0x130b418}, 3000},
            {0x559830, brief_placed, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); }, {AUC(40a010, AuAny), AU(71b370, AuAny, AuW, AuIn<3>, AuW)}, {0x130bbec, 0x130b5c8}, 4000},
            {0x9b2c00, brief_boxes, [](void *fn) { return (U)(uintptr_t)((void *(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)); }, {}, {}, 4000},
            {0xaf46c0, brief_four, nothing, {AU(ad78f0, AuAny, AuW, AuW)}, {0x13ce450}, 3000},
            {0x5d46e0, brief_trains, nothing, {AU(565030, AuAny, AuW)}, {0x12f537c}, 3000},
            {0xabd040, brief_pairs, nothing, {AU(aadfc0, AuAny, AuW)}, {0x13ce3bc}, 3000},
            {0x4d2540, brief_goes, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *, U, U))fn)(AU_SELF, arena<void>(AU_A), arena<void>(AU_B), 0x1234, 0x5678), 0u; }, {AU(8055c0, AuAny, AuW, AuW), {0x805700, (void *)nt_handle}}, {0x12f4eb0}, 3000},
            {0x4d1900, brief_settings, nothing, {}, {0x1309020, 0x12f4c64}, 3000},
            {0xa15050, brief_row, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, 0x12345678), 0u; }, {}, {0x134269c}, 3000},
            {0x981be0, brief_switches, nothing, {AU(9817b0, AuAny, AuW)}, {0x13412c8}, 2000},
            {0x784840, brief_with_parts, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, 0x4321) & 0xff; }, {AU(7847b0, AuUpTo<2>, AuW, AuW)}, {0x1309020, 0x130abd4, 0x10ffa08}, 4000},
            {0x55c1c0, brief_panel, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), rpv_global(0x10eeab0); }, {AU(5310a0, AuAny, AuW, AuW), AU(49ccf0, AuAny, AuW), AU(63a9c0, AuAny, AuW)}, {0x10eeab0}, 2000},
            {0x4cbaa0, brief_rows, [](void *fn) { return ((U(__fastcall *)(U, U, void *, void *))fn)(arena<U>(0x60)[0], arena<U>(0x60)[1], arena<void>(BRIEF_THINGS), arena<void>(BRIEF_THINGS + 0x200)); },
             wordy_texts({{0xcd27d0, (void *)brief_plain}, {0xbce970, (void *)brief_compared}, AUF(6a1060, AuAny, AuW, AuW)}), {}, 4000},
            {0x7c9c60, [](Rng &r) { brief_fresh(r), rpq_table(IC_SELF, WORDY_TABLES, {{0x90, (void *)&wordy_in<0x7001048>}}); }, [](void *fn) { return (U)(uintptr_t)((void *(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)); },
             wordy_texts({{0xcd23d0, (void *)&re_number<0xcd23d0>}, {0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}}), {}, 2000},
        });
    }
#endif
