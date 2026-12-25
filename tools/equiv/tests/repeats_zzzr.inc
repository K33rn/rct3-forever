// Short functions that pass something on to what a thing refers to (forever/src/rewrite/repeats_zzzr.cpp).
#if EQUIV_PART == 1
// what the thing at `of` refers to, the part kept at `kept` of it
static void swift_ref(Rng &r, U of, U kept, U part, U id = 0, U k = 0) { brief_ref(r, of + kept - 0x10, part, id, k); }
static U swift_table(U n) { return WORDY_TABLES + n * 0x100; }
static void swift_one(Rng &r, U id, U kept, bool always = false) {   // the first of the things, if any
    brief_fresh(r), rpv_global(id) = 0, swift_ref(r, IC_SELF, kept, always || brief_often(r) ? brief_thing(0) : 0);
    for (U i = 0; i < 4; i++) arena<U>(0x60)[i] = r.next();
}
template <U ID, U KEPT> static void swift_only(Rng &r) { swift_one(r, ID, KEPT); }
static float __thiscall swift_float(U self) { return dev_note(0x7002000, self), rpx_float(); }
// shapes, 0x200 bytes each: the thing's own first
static U __thiscall swift_shape(U part) {
    const U at = part - ic_p(0);
    dev_note(0x7002001, part);
    return ic_p(AU_A + (at < BRIEF_THINGS ? 0 : (at - BRIEF_THINGS) / 0x200 % 7 + 1) * 0x200);
}
static void swift_shapes(Rng &r) {
    for (U k = 0; k < 8; k++) {
        U *const shape = arena<U>(AU_A + k * 0x200);
        shape[6] = r.next() | (r.range(0, 1) ? 0x5e0000 : 0), shape[0xc] *= r.range(0, 5) != 0, shape[0xd] *= r.range(0, 5) != 0, shape[0xe4 / 4] = (U)r.range(1, 5), shape[0x170 / 4] *= (U)r.range(0, 1);
    }
}
// pieces, things 1 to 4, each with the one before it
static U swift_some() { return brief_thing(1 + dev_next() % 4); }
template <U AT, U NONE> static U __thiscall swift_piece(U self) { return dev_note(AT, self), dev_next() % NONE ? swift_some() : 0; }
template <U AT, class... A> static U __thiscall swift_made(U self, A... a) { return h6_note<AT>(self, a...), swift_some(); }
static void swift_pieces(Rng &r, U id, U first = 0x80) {
    rpv_global(id) = 1;
    for (U k = 1; k <= 4; k++) {
        const U at = BRIEF_THINGS + k * 0x200;
        swift_ref(r, at, 0x16c, k < 4 && r.range(0, 9) ? brief_thing(k + 1) : 0, 1, k);
        rpq_table(at, swift_table(1), {AUV(0, 7002002, AuAny, AuW, AuW)}), rpq_table(at + 0x40, swift_table(2), {{0x94, (void *)swift_shape}});
    }
    swift_ref(r, IC_SELF, first, brief_often(r) ? brief_thing((U)r.range(1, 4)) : 0, 1, 5);
}
static void swift_train(Rng &r) { brief_fresh(r), swift_pieces(r, 0x12f5608), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.next(); }
static const std::vector<U> SWIFT_TRAIN = {0x12f5608};
enum : U { SWIFT_KIND = 0x10800, SWIFT_LIST = 0x10a00 };
static void swift_kind(Rng &r) {   // of a ride
    brief_fresh(r), swift_shapes(r), swift_pieces(r, 0x12f5608), rpv_global(0x12f54e0) = 0, swift_ref(r, IC_SELF, 0x64, brief_thing(0));
    swift_ref(r, IC_SELF, 0x9c, brief_often(r) ? brief_thing((U)r.range(1, 4)) : 0, 1, 6);
    *arena<U>(AU_A + 0x6f4) = ic_p(SWIFT_KIND);
    U *const kind = arena<U>(SWIFT_KIND);
    kind[0] = (U)r.range(0, 7), kind[1] = ic_p(SWIFT_LIST), kind[0x130 / 4] = (U)r.range(0, 7), kind[0x148 / 4] = (U)r.range(0, 3), kind[0x14c / 4] = ic_p(AU_C);
    for (U i = 0; i < 8; i++) arena<U>(SWIFT_LIST)[i] = ic_p(AU_A + (U)r.range(1, 5) * 0x200);
    *arena<uint8_t>(AU_B + 1) = (uint8_t)r.range(0, 3);
}
// ---- each its own ----
static void swift_display(Rng &r) {
    swift_only<0x1310f90, 0x190>(r), rpq_table(IC_SELF + 0x14c, swift_table(0), {AUV(0, 7002003, AuAny, AuW)});
    ic_self(0x1a0) = r.range(0, 1) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(1), {AUV(4, 7002004, AuAny, AuW, AuW)});
}
static void swift_act(Rng &r) { swift_only<0x13ce834, 0xac>(r), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x48, 7002005, AuYes, AuW)}); }
static void swift_seat(Rng &r) { swift_one(r, 0x12f4e84, 0x58, true), rpq_table(AU_A, swift_table(0), {AUV(0x94, 7002006, AuAny, AuW, AuW, AuW)}); }
static void swift_window(Rng &r) { swift_one(r, 0x1341354, 0x70, true), *arena<U>(BRIEF_THINGS + 0x94) = r.range(0, 1) ? ic_p(AU_A) : 0; }
static void swift_design(Rng &r) {
    swift_only<0x130b5c8, 0x140>(r), rpq_table(IC_SELF, swift_table(0), {AUV(0xe4, 7002007, AuAny, AuW)}), rpv_global(0x1106e38) = ic_p(AU_B);
    *arena<U>(BRIEF_THINGS + 0x9c) = ic_p(AU_A), *arena<U>(AU_A + 8) = r.range(0, 5) ? (U)r.range(0, 3) << 16 | (r.next() & 0xffff) : r.next();
}
static void swift_value(Rng &r) { swift_only<0x13d0680, 0xa8>(r), *arena<uint8_t>(IC_SELF + 0xb4) = (uint8_t)(r.range(0, 2) ? r.range(1, 255) : 0); }
template <U ID> static void swift_scaled(Rng &r) { swift_only<ID, 0x108>(r), rpq_table(BRIEF_THINGS, swift_table(0), {{0x24, (void *)swift_float}}), au_floats(r, BRIEF_THINGS + 0x40, BRIEF_THINGS + 0x48, 90); }
static void swift_ride(Rng &r) { swift_only<0x12f5544, 0x58>(r), rpv_global(0x12f54e0) = 1, swift_ref(r, BRIEF_THINGS, 0x374, brief_often(r) ? brief_thing(3) : 0, 1, 1); }
static void swift_between(Rng &r) {
    brief_fresh(r), swift_shapes(r), rpv_global(0x12f5608) = 1, rpq_table(IC_SELF + 0x40, swift_table(2), {{0x94, (void *)swift_shape}});
    for (U k = 0; k < 2; k++) swift_ref(r, IC_SELF, k ? 0x16c : 0x188, brief_often(r) ? brief_thing(k) : 0, 1, k), rpq_table(BRIEF_THINGS + k * 0x200 + 0x40, swift_table(2), {});
}
static U __thiscall swift_car(U self, U which) { return h6_note<0x5d6860>(self, which), ic_p(BRIEF_THINGS + 0x200 + dev_next() % 3 * 0x400); }
static void swift_stretch(Rng &r) {
    swift_one(r, 0x12f5638, 0xec, true), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002008, AuAny, AuW, AuW)}), au_floats(r, IC_SELF + 0x68, IC_SELF + 0x70, 90);
    ic_self(0x60) = r.range(0, 9) ? 0xd : (U)r.range(0, 0x20), *arena<U>(BRIEF_THINGS + 0x140) = (U)r.range(-1, 4), *arena<U>(BRIEF_THINGS + 0x13c) = ic_p(AU_B);
    for (U k = 0; k < 3; k++) *arena<U>(BRIEF_THINGS + 0x260 + k * 0x400) = r.range(0, 4) ? 0x26 : (U)r.range(0, 0x40);
}
static U __thiscall swift_nth(U self, U which) { return h6_note<0x5a7300>(self, which), ic_p(0x11800 + dev_next() % 4 * 0x100); }
static void swift_awaited(Rng &r) {
    swift_one(r, 0x12f5544, 0x58, true), rpv_global(0x12f5638) = 1, rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7002009, AuAny, AuW, AuW)});
    swift_ref(r, IC_SELF, 0xec, brief_thing(7), 1, 1), *arena<U>(BRIEF_THINGS + 0xe00 + 0x13c) = ic_p(AU_B), ic_self(0x27c) = (U)r.range(0, 5), ic_self(0x280) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) swift_ref(r, 0x11800 + k * 0x100, 0xec, brief_thing(6), 1, 2 + k), au_floats(r, 0x11868 + k * 0x100, 0x11870 + k * 0x100, 90);
    *arena<U>(BRIEF_THINGS + 0x6b0) = (U)r.range(0, 4), ic_self(0x60) = r.range(0, 1) ? 0x32 : r.next();
}
static void swift_looked(Rng &r) { swift_only<0x13ce3bc, 0x1dc>(r), rpv_global(0x13cdfe4) = r.next(); }
static void swift_colour(Rng &r) { swift_only<0x13ce468, 0xfc>(r), ic_self(0x104) = r.range(0, 1) ? ic_p(AU_A) : 0, rpq_table(AU_A, swift_table(0), {AUV(0xe4, 7002010, AuAny, AuW)}); }
static void swift_asked(Rng &r) { swift_only<0x130bbcc, 0xc4>(r), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x20, 7002011, AuAny, AuW, AuW, AuW)}); }
static void swift_sounds(Rng &r) {
    swift_only<0x13417cc, 0xd4>(r), ic_self(0xa4) = (U)r.range(-2, 2), rpv_global(0x133a380) = r.next();
    for (U at : {0x94u, 0x98u, 0xdcu}) if (r.range(0, 1)) ic_self(at) = ~0u;
}
static void swift_animal(Rng &r) {
    swift_only<0x13ce968, 0xa8>(r), swift_ref(r, IC_SELF, 0x8c, brief_often(r) ? brief_thing(1) : 0, 0, 1);
    *arena<U>(0x60) = r.range(0, 5) ? brief_thing((U)r.range(0, 2)) : 0, ic_self(0x6c) = brief_often(r) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x28) = r.range(0, 3) ? r.next() : 0;
}
static void swift_friends(Rng &r) {
    swift_one(r, 0x1306c44, 0x204, true), *arena<U>(BRIEF_THINGS + 0x44) = (U)r.range(-1, 5), *arena<U>(BRIEF_THINGS + 0x48) = ic_p(AU_B), *arena<U>(0x60) = r.range(0, 9) ? ic_p(AU_D) : 0;
    for (U k = 0; k < 5; k++) *arena<U>(AU_B + k * 0x18 + 4) = ic_p(AU_C + k * 0x10), *arena<U>(AU_C + k * 0x10 + 0xc) = brief_often(r) ? r.next() | 1 : 0;
}
static void swift_left(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x130b5c8) = 0, rpv_global(0x130bbcc) = 1, rpv_global(0x1106cf8) = r.next(), rpq_table(IC_SELF, swift_table(0), {AUV(0x60, 7002012, AuAny, AuW)});
    swift_ref(r, IC_SELF, 0x68, brief_often(r) ? brief_thing(0) : 0, 0, 0), swift_ref(r, IC_SELF, 0x84, brief_often(r) ? brief_thing(1) : 0, 1, 1);
    rpq_table(BRIEF_THINGS + 0x240, swift_table(1), {AUV(0x3c, 7002013, AuAny, AuW), AUV(0x40, 7002014, AuAny, AuW)}), ic_self(0xb0) = r.range(0, 1) ? ic_p(AU_A) : 0, ic_self(0xa4) = (U)r.range(-2, 2);
}
static void swift_lost(Rng &r) {
    static const U STATES[] = {7, 7, 8, 10, 9};
    swift_only<0x12f4e84, 0x2d0>(r), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x44, 7002015, AuAny, AuW)}), *arena<U>(0x60) = ic_p(AU_A);
    *arena<uint8_t>(BRIEF_THINGS + 0xc0) = r.range(0, 5) == 0, ic_self(0x190) = STATES[r.range(0, 4)], ic_self(0x194) = (U)r.range(-1, 6);
}
static void swift_height(Rng &r) { swift_only<0x13ce968, 0x5c>(r), au_floats(r, IC_SELF + 0x168, IC_SELF + 0x16c, 90), au_floats(r, AU_A + 0x34, AU_A + 0x38, 90); }
static U __thiscall swift_dummy(U self, U **name) { return dev_note(0x7002016, self), nb_note(0x7002016, *name), dev_next() % 2 ? ~0u : dev_next(); }
static U **__fastcall swift_called(U **to, U what) { return dev_note(0xbdb590, what), *to = (U *)(uintptr_t)wordy_any(), to; }
static void __fastcall swift_said(U **title, U **text) { nb_note(0x468450, *title), nb_note(0x468451, *text); }
static void swift_time(Rng &r) {
    swift_one(r, 0x12f5544, 0x54, true), rpv_global(0x12f54e0) = 1, swift_ref(r, BRIEF_THINGS, 0x374, brief_thing(3), 1, 1), au_floats(r, AU_A + 0x108, AU_A + 0x10c, 90);
}
static void __thiscall swift_whereabouts(U *room, U from) {
    dev_note(0x6f0f60, from);
    for (U i = 0; i < 8; i++) ((float *)room)[i] = (float)(dev_next() % 15) / 2;
}
static float __cdecl swift_chance() { return dev_note(0x475180, 1), (float)(dev_next() % 101) / 100; }
static void swift_wait(Rng &r) {
    brief_fresh(r), rpv_global(0x12f4b54) = 0, rpv_global(0x130694c) = 1, brief_ref(r, IC_SELF + 0x1c0, brief_often(r) ? brief_thing(0) : 0, 0, 0), ic_self(0x194) = r.range(0, 5) ? r.next() : ~0u;
    *arena<U>(BRIEF_THINGS + 0x354) = r.range(0, 5) ? 3 : (U)r.range(0, 5), swift_ref(r, IC_SELF, 0x330, brief_often(r) ? brief_thing(3) : 0, 1, 1), *arena<float>(0x60) = r.real(0, 40);
}
static void swift_beside(Rng &r) {
    brief_fresh(r), swift_shapes(r), swift_pieces(r, 0x12f5608), rpv_global(0x130bbec) = 0, rpq_table(IC_SELF, swift_table(2), {});
    swift_ref(r, IC_SELF, 0x12c, brief_often(r) ? swift_some() : 0, 1, 6), swift_ref(r, IC_SELF, 0x148, brief_often(r) ? swift_some() : 0, 1, 7);
    for (U k = 1; k <= 4; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0x188, brief_often(r) ? brief_thing((U)r.range(1, 4)) : 0, 1, 7 + k);
    brief_ref(r, BRIEF_THINGS + 0xa00 + 0xbc, brief_often(r) ? brief_thing(0) : 0, 0, 0), *arena<U>(0x60) = brief_thing(5);
    rpq_table(BRIEF_THINGS + 0x40, swift_table(3), {{0x88, (void *)&swift_piece<0x7002017, 6>}});
}
static void swift_back(Rng &r) { swift_one(r, 0x12f5300, 0x70, true), *arena<U>(AU_A + 0x194) = r.range(0, 3) ? 0xf : (U)r.range(0, 20), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x44, 7002018, AuAny, AuW)}); }
static U *__thiscall swift_box(U *to, const U *from) {
    for (U i = 0; i < 6; i++) dev_note(0x8439b0, from[i]), to[i] = from[i] + i + 1;
    return to;
}
static void swift_ground(Rng &r) {
    swift_only<0x130bbec, 0x1e8>(r), rpv_global(0x130b5c8) = 1, rpv_global(0x12f4e4c) = r.next(), swift_ref(r, BRIEF_THINGS, 0xa8, brief_often(r) ? brief_thing(1) : 0, 1, 1);
    rpq_table(BRIEF_THINGS + 0x40, swift_table(0), {AUV(0x1c, 7002019, AuAny, AuW, AuInOut<6>)});
}
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_both = [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto exact = [](void *fn) { *arena<double>(0x68) = (double)((long double(__fastcall *)(void *))fn)(AU_SELF); return 0u; };
        const RprStubs row = {AU(a301e0, AuUpTo<4>, AuW), AU(a30510, AuAny, AuW, AuW, AuW, AuW)};
        const std::pair<uint32_t, void *> kind = AU(59acc0, AuAt<AU_A>, AuW);
        au_tests({
            {0x836bd0, swift_display, nothing, {AU(9814b0, AuAny, AuW)}, {0x1310f90}, 1000},
            {0x836d00, swift_display, nothing, {}, {0x1310f90}, 1000},
            {0x836360, swift_display, nothing, {AUC(41b0b0, AuAny), AU(6630d0, AuAny, AuW, AuW), AU(6621b0, AuAny, AuW, AuW)}, {0x1310f90}, 1000},
            {0xb22600, swift_act, given, {AU(b7a5a0, AuAny, AuW), AU(b35710, AuYes, AuW)}, {0x13ce834}, 1000},
            {0x7f7760, swift_seat, says, {AU(4d18c0, AuAt<AU_A>, AuW), AU(4d2800, AuYes, AuW, AuW, AuW)}, {0x12f4e84}, 1000},
            {0x564550, swift_only<0x12f5638, 0xec>, answers, {AU(5d6e80, AuAny, AuW, AuW)}, {0x12f5638}, 1000},
            {0xaf18c0, swift_window, nothing, {AU(98dda0, AuAny, AuW), AU(99c1a0, AuAny, AuW), AU(af1290, AuFloat, AuW)}, {0x1341354}, 1000},
            {0x420630, swift_design, given, {AU(41e400, AuAny, AuW, AuW), AU(45ef10, AuAny, AuW, AuW, AuW), AU(833650, AuAny, AuW, AuW)}, {0x130b5c8, 0x1106e38}, 2000},
            {0x5a7d00, swift_only<0x12f54e0, 0x374>, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {AU(59b880, AuAny, AuW, AuW)}, {0x12f54e0}, 1000},
            {0x4c1680, swift_only<0x12f4b34, 0xfc>, nothing, {AU(981b10, AuAny, AuW)}, {0x12f4b34}, 1000},
            {0xb2d560, swift_value, nothing, {AU(bad230, AuAny, AuW, AuW)}, {0x13d0680}, 1000},
            {0xaf0300, swift_scaled<0x13ce628>, answers, {}, {0x13ce628}, 2000},
            {0xad72c0, swift_scaled<0x13ce508>, answers, {}, {0x13ce508}, 2000},
            {0x8b70f0, swift_only<0x130654c, 0x11c>, nothing, {AU(763380, AuAny, AuW), AU(8b6fb0, AuAny, AuW)}, {0x130654c}, 1000},
            {0x79a090, swift_only<0x13cdef8, 0x4d4>, says_of, {AU(a86f60, AuAny, AuW, AuW)}, {0x13cdef8}, 1000},
            {0x4b51e0, swift_ride, says, {}, {0x12f5544, 0x12f54e0}, 1000},
            {0x5c1590, swift_between, says, {}, {0x12f5608}, 3000},
            {0x566390, swift_stretch, given, {AU(5dbcd0, AuAny, AuW, AuInOut<1>), AU(5dbbf0, AuYes, AuW, AuW, AuW, AuW), AU(564420, AuAny, AuW), {0x5d6860, (void *)swift_car}}, {0x12f5638}, 3000},
            {0x568860, swift_awaited, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)), 0u; }, {{0x5a7300, (void *)swift_nth}, AU(5dbcd0, AuAny, AuW, AuInOut<1>), AU(5dbc60, AuNo, AuW, AuW, AuW, AuW, AuW)}, {0x12f5544, 0x12f5638}, 4000},
            {0xa7c440, swift_looked, answers, {AU(aa0250, AuAny, AuW, AuW)}, {0x13ce3bc, 0x13cdfe4}, 1000},
            {0xac8e40, swift_only<0x13ce468, 0x11c>, nothing, {AU(6ad0b0, AuAny, AuW, AuW)}, {0x13ce468}, 1000},
            {0xacb0e0, swift_colour, nothing, {AU(6ad0b0, AuAny, AuW, AuW)}, {0x13ce468}, 1000},
            {0xa2e430, [](Rng &r) { swift_one(r, 0x134288c, 0x2c, true); }, nothing, row, {0x134288c}, 1000},
            {0xa2e2d0, [](Rng &r) { swift_one(r, 0x134288c, 0x2c, true); }, nothing, row, {0x134288c}, 1000},
            {0x5e8260, swift_kind, nothing, {kind, AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_B>, AuW), AU(5d4d20, AuNo, AuW, AuW, AuW), {0x5e7240, (void *)&swift_made<0x5e7240, U, U>}}, {0x12f54e0, 0x12f5608}, 4000},
            {0x84a8d0, swift_asked, [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]) & 0xff; }, {}, {0x130bbcc}, 1000},
            {0x8b6730, swift_sounds, nothing, {AU(cdede0, AuAny, AuW, AuW), AU(9d5970, AuAny, AuW), AU(8338b0, AuAny, AuW)}, {0x13417cc, 0x133a380}, 1000},
            {0x8b6e80, swift_sounds, nothing, {AU(9d4ea0, AuAny, AuW), AU(94eeb0, AuAny, AuW, AuW, AuW), AU(94ef60, AuAny, AuW, AuW)}, {0x13417cc, 0x133a380}, 2000},
            {0xb70be0, swift_animal, given, {AU(6a65b0, AuAny, AuW)}, {0x13ce968}, 2000},
            {0xbaf160, swift_friends, [](void *fn) { *arena<double>(0x68) = (double)((long double(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); return 0u; },
             {AU(7a2de0, AuYes, AuW, AuW, AuW), AU(7a2e90, AuFloat, AuW, AuW)}, {0x1306c44}, 4000},
            {0x84b5f0, swift_left, nothing, {AUC(841750, AuAny), AU(83fc50, AuAny, AuW, AuW), AU(44a690, AuAny, AuW, AuW), AUC_KEPT(0x733a90)}, {0x130b5c8, 0x130bbcc, 0x1106cf8}, 3000},
            {0xb8c150, swift_only<0x13d0188, 0xf4>, answers, {AU(b88850, AuUpTo<5>, AuW), AU(b896b0, AuUpTo<7>, AuW), AU(b89610, AuUpTo<6>, AuW)}, {0x13d0188}, 2000},
            {0x768f80, swift_lost, given, {AU(4d18c0, AuMaybe<AU_A>, AuW), AU(7ce720, AuAny, AuW), AU(7622d0, AuAny, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(759690, AuAny, AuW, AuW, AuW)}, {0x12f4e84}, 3000},
            {0x44ea10, swift_height, exact, {AU(b448b0, AuAt<AU_A>, AuW)}, {0x13ce968}, 1000},
            {0x52c350, [](Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), rpq_table(AU_A + 8, swift_table(0), {{0, (void *)swift_dummy}}); }, given, wordy_texts({AU(507950, AuAny, AuW, AuW), {0xbdb590, (void *)swift_called}, {0x468450, (void *)swift_said}}), {}, 1000},
            {0xa9a980, swift_only<0x130b5c8, 0x158>, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {AU(82fb30, AuAny, AuW, AuW, AuIn<3>)}, {0x130b5c8}, 1000},
            {0x4c74d0, swift_time, exact, {AU(59b030, AuAt<AU_A>, AuW), AU(475230, AuFloat, AuX, AuW, AuW)}, {0x12f5544, 0x12f54e0}, 1000},
            {0x75ae90, swift_wait, given, {{0x6f0f60, (void *)swift_whereabouts}, {0x475180, (void *)swift_chance}, AU(7854e0, AuAny, AuW), AU(7de330, AuAny, AuW, AuW)}, {0x12f4b54, 0x130694c}, 4000},
            {0x5e6550, swift_kind, nothing, {{0x5d4fd0, (void *)&swift_piece<0x5d4fd0, 9>}, kind, AU(bb4230, AuNo, AuW), AU(59a550, AuAny, AuW, AuW), {0x5dbad0, (void *)&swift_made<0x5dbad0, U, U, U>}, AU(5e63f0, AuAny, AuW, AuW)}, {0x12f54e0, 0x12f5608}, 4000},
            {0x5d9640, swift_train, given, {{0x5d4fd0, (void *)&swift_piece<0x5d4fd0, 9>}, AU(5cc740, AuAny, AuW, AuW)}, SWIFT_TRAIN, 2000},
            {0x5d9cf0, swift_train, given, {{0x5d4fd0, (void *)&swift_piece<0x5d4fd0, 9>}, AU(5cd4d0, AuAny, AuW, AuW)}, SWIFT_TRAIN, 2000},
            {0x5d9af0, swift_train, given, {{0x5d4f10, (void *)&swift_piece<0x5d4f10, 9>}, AU(5bdc00, AuAny, AuW, AuW)}, SWIFT_TRAIN, 2000},
            {0x5d9a00, swift_train, given_both, {{0x5d4f10, (void *)&swift_piece<0x5d4f10, 9>}, AU(5ca360, AuAny, AuW, AuW, AuW)}, SWIFT_TRAIN, 2000},
            {0x5c9370, swift_beside, says_of, {{0x5c6e30, (void *)&swift_made<0x5c6e30>}}, {0x130bbec, 0x12f5608}, 6000},
            {0xa9a720, swift_only<0x13ce3d8, 0x1ac>, given, {AU(abd360, AuMaybe<AU_A>, AuW, AuB, AuB), AU(abbc00, AuAny, AuW), AU(5f7900, AuAny, AuW, AuW)}, {0x13ce3d8}, 1000},
            {0x4c5a90, swift_back, given, {AU(4c5890, AuAt<AU_A>, AuW)}, {0x12f5300}, 1000},
            {0x586b40, swift_ground, nothing, {AU(4d0cb0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(843900, AuFirst, AuOutW<6>), AUC(47dbd0, AuAny), AU(734360, AuAny, AuW, AuW), {0x8439b0, (void *)swift_box},
             AU(735d20, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(7359a0, AuAny, AuW, AuW, AuW, AuW)}, {0x130bbec, 0x130b5c8, 0x12f4e4c}, 2000},
        });
    }
#endif
