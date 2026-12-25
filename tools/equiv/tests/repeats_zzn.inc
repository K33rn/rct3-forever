// A way searched for, animals beside each other, a strip cut, areas joined and things placed (forever/src/rewrite/repeats_zzn.cpp).
#if EQUIV_PART == 1
enum : U { TRAIL_OPEN = 0x18000, TRAIL_DONE = 0x1e000, TRAIL_ROOM = 200 };
template <U AT> static U __thiscall trail_open_already(U self, const U *next, U) {   // (never more open than there is room for)
    h6_note<AT>(self, next[3], next[4], next[5]);
    return (dev_next() & ~0xffu) | (ic_self(0x18) > TRAIL_ROOM - 20 || dev_next() % 2);
}
enum : U { TRAIL_MARK = 0x5a000000 };   // (what of a square was filled in, not left as it was)
static float __thiscall trail_cost(U self, U *next) {
    for (U i : {9u, 10u, 11u, 12u, 13u, 16u, 17u, 18u, 20u, 21u}) next[i] = TRAIL_MARK | dev_next() >> 8;
    *(uint8_t *)&next[22] = TRAIL_MARK >> 24;
    h6_note<0x7001611>(self, next[3], next[4], next[5]), dev_note(next[6], next[7]);
    return (float)(dev_next() % 40) / 13;
}
static U __thiscall trail_more_room(U *open, U most) { h6_note<0xb0def0>((U)(uintptr_t)open, most); return open[1] = most, dev_next(); }
static void trail_scene(Rng &r) {
    wall_scene(r);
    rpq_table(IC_SELF, AU_T, {{0x28, (void *)&trail_open_already<0x7001610>}, AUV(0x2c, 7001612, AuAny, AuW, AuW), {0x3c, (void *)&trail_cost}});
    for (U i = 0; i < TRAIL_ROOM * 0x1c; i++) arena<U>(TRAIL_OPEN)[i] = 0;
    ((uint8_t *)arena<U>(WALL_LAND))[4] = (uint8_t)r.range(8, 13), ((uint8_t *)arena<U>(WALL_LAND))[5] = (uint8_t)r.range(8, 13);
    ic_self(0x10) = ic_p(TRAIL_OPEN), ic_self(0x14) = r.range(0, 5) ? TRAIL_ROOM : (U)r.range(-1, 6), ic_self(0x18) = 5;
    ic_self(0x1c) = ic_p(IC_SELF + 0x28), ic_self(0x28) = 0, ic_self(0x2c) = ic_p(IC_SELF + 0x1c);
    *arena<float>(IC_SELF + 0x70) = r.real(-1, 1);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(r.range(0, 9) ? 2 : -1, 9), a[1] = (U)r.range(r.range(0, 9) ? 2 : -1, 9), a[2] = r.range(0, 3) ? 30 : (U)r.range(-1, 6), a[3] = r.next() & ~0xffu, a[3] |= r.range(0, 2) == 0;
}
static U __cdecl trail_memory(U size) {   // (two in turn: never the last one given)
    dev_note(0xbcdfc0, size);
    return ic_self(0x1c) == ic_p(TRAIL_DONE + 0x5c) ? ic_p(TRAIL_DONE + 0x100) : ic_p(TRAIL_DONE);
}
static void trail_tidy(U at) {   // what a square is given that was never set
    U *const it = arena<U>(at);
    for (U i : {9u, 10u, 11u, 12u, 13u, 16u, 17u, 18u, 20u, 21u}) if (it[i] >> 24 != TRAIL_MARK >> 24) it[i] = 0;
    it[22] = (it[22] & 0xff) == TRAIL_MARK >> 24;
}
static U beside_place(U what) { return what == ic_p(AU_A) ? 0x200 : 0x280; }
static U __fastcall beside_place_of(U what) { return dev_note(0xb448b0, what), ic_p(beside_place(what)); }
static U __fastcall beside_grounded(float *place) { return rpx_words<0xb1f7e0, 3>((U *)place), place[1] = rpx_float(), dev_next(); }
static void beside_other_scene(Rng &r) {
    au_fresh(r);
    rpv_global(0x13ce968) = 0, rpv_global(0x13ce834) = 1;
    rsr_ref(r, IC_SELF + 0x80, r.range(0, 12) ? ic_p(AU_A) : 0, 0, AU_D), rsr_ref(r, IC_SELF + 0x9c, r.range(0, 12) ? ic_p(AU_B) : 0, 1, AU_D + 0x40);
    *arena<uint8_t>(IC_SELF + 0xe0) = r.range(0, 12) ? (uint8_t)r.range(1, 255) : 0, *arena<uint8_t>(AU_A + 0xfd) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
    for (U k = 0; k < 3; k++) arena<float>(0x2b0)[k] = r.real(-90, 90), arena<float>(0x230)[k] = arena<float>(0x2b0)[k] + r.real(-9, 9);
    if (r.range(0, 9) == 0) for (U k = 0; k < 3; k++) arena<float>(0x230)[k] = arena<float>(0x2b0)[k];
}
static void strip_cut_scene(Rng &r) {
    au_fresh(r);
    const bool is_even = r.range(0, 1);
    const auto any = [&] { return is_even ? (float)r.range(0, 4) : r.real(0, 5); };
    float *const p = arena<float>(0x100);
    p[0] = r.real(-9, 9), p[1] = any(), p[2] = r.real(-9, 9), p[4] = r.real(-9, 9), p[5] = any(), p[6] = r.real(-9, 9), p[8] = any(), p[9] = any(), p[10] = any();
}
static U __thiscall sheet_joined(U *self, U which, U with, U room, U used, U part) { h6_note<0x812f50>((U)(uintptr_t)self, which, with, room, used), dev_note(part, self[4]); return self[4] = self[4] ? self[4] - 1 : 0, dev_next() % 10; }
static void sheet_scene(Rng &r) {
    au_fresh(r);
    ic_self(8) = ic_p(AU_A), ic_self(0xc) = ic_p(AU_B), ic_self(0x10) = (U)r.range(0, 10);
    const float most = r.range(0, 1) ? 1.0f : 0.2f;
    for (U i = 0; i < 10; i++) {
        arena<U>(AU_A)[i] = ic_p(AU_T + i * 0x40), arena<U>(AU_B)[i] = (U)r.range(0, 9);
        float *const area = arena<float>(AU_T + i * 0x40);
        area[2] = r.real(0, 9), area[3] = r.real(0, 9), area[4] = area[2] + r.real(1, 9), area[5] = area[3] + r.real(1, 9), area[0xe] = (area[4] - area[2]) * (area[5] - area[3]) * r.real(0, most);
    }
    *arena<U>(0x60) = (U)r.range(0, 9);
}
static void placed_over_scene(Rng &r) {
    au_fresh(r);
    for (U at : {0x10f2d00u, 0x10f2d04u, 0x10f2d08u, 0x10f2d10u, 0x10f2d14u, 0x10f2d18u, 0x10f2d20u, 0x10f2d24u, 0x10f2d28u, 0x13d29c0u, 0x13d29c4u, 0x13d29c8u}) (float &)rpv_global(at) = r.range(0, 3) ? r.real(-2, 2) : 0;
    au_floats(r, 0x100, 0x140, 9), ic_self(0x2d4) = ic_p(AU_A);
    rpv_global(0x13d0680) = 2, rsr_ref(r, IC_SELF + 0x44, r.range(0, 9) ? ic_p(AU_A) : 0, 2, AU_D);
}
#else
    au_tests({
        {0xb792d0, trail_scene, [](void *fn) {
             const U *a = arena<U>(0x60);
             const U is = ((uint8_t(__thiscall *)(void *, U, U, U, void *, U))fn)(AU_SELF, a[0], a[1], a[2], arena<void>(AU_B), a[3]);
             for (U i = 0; i < TRAIL_ROOM; i++) trail_tidy(TRAIL_OPEN + i * 0x70);
             return trail_tidy(AU_B), trail_tidy(TRAIL_DONE), trail_tidy(TRAIL_DONE + 0x100), is;
         },
         {{0xbcdfc0, (void *)&trail_memory}, {0x8d63a0, (void *)&wall_land_made}, AU(800860, AuAny, AuW), AU(8d41b0, AuAny, AuW, AuW, AuW), {0x8bcc90, (void *)&wall_square}, AUC(494470, AuAt<WALL_MAP>), AUC(491140, AuAt<WALL_PARK>), {0xb0def0, (void *)&trail_more_room},
          AU(494920, AuYes, AuW, AuW, AuW), {0x4948d0, (void *)&wall_own}, AU(492ed0, AuFloat, AuW, AuW, AuW), AU(492730, AuYes, AuW, AuW, AuW), AU(493200, AuYes, AuW, AuW, AuW, AuW, AuW)},
         {0x1311650, 0x12f4634, 0x12f468c}, 5000},
        {0xb21400, beside_other_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)), 0u; },
         {AU(b355f0, AuFloat, AuW), AU(b355b0, AuFloat, AuW), AU(b35670, AuFloat, AuW), AU(b35630, AuFloat, AuW), {0xb448b0, (void *)&beside_place_of}, AU(b356b0, AuYes, AuW), {0xb1f7e0, (void *)&beside_grounded}}, {0x13ce968, 0x13ce834}, 30000},
        {0x95ec30, strip_cut_scene, [](void *fn) {
             const float *p = arena<float>(0x100);
             return ((void(__fastcall *)(void *, void *, void *, float, const void *, const void *, float, float, U, U))fn)(arena<void>(AU_A), arena<void>(AU_B), arena<void>(AU_C), p[8], p, p + 4, p[9], p[10], 5, 6), 0u;
         },
         {AUF(95dd10, AuAny, AuW, AuW, AuW, AuIn<3>, AuIn<3>, AuIn<3>, AuW, AuW), AUF(95de00, AuAny, AuW, AuW, AuW, AuIn<3>, AuIn<3>, AuIn<3>, AuIn<3>, AuW, AuW), AUF(95df40, AuAny, AuW, AuW, AuW, AuW, AuIn<3>, AuIn<3>, AuIn<3>, AuW, AuW),
          AUF(95e160, AuAny, AuW, AuW, AuW, AuW, AuIn<3>, AuIn<3>, AuIn<3>, AuW, AuW), AUF(95e3d0, AuAny, AuW, AuW, AuW, AuW, AuIn<3>, AuIn<3>, AuIn<3>, AuIn<3>, AuW, AuW), AUF(95e640, AuAny, AuW, AuW, AuW, AuW, AuIn<3>, AuIn<3>, AuIn<3>, AuIn<3>, AuW, AuW)}, {}, 60000},
        {0x8133c0, sheet_scene, [](void *fn) { return (U)((uint8_t(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {{0x812f50, (void *)&sheet_joined}, AU(813280, AuUpTo<10>, AuW, AuW, AuW)}, {}, 40000},
        {0xb015e0, placed_over_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110)), 0u; }, {AU(869400, AuAny, AuW, AuIn<16>)},
         {0x10f2d00, 0x10f2d04, 0x10f2d08, 0x10f2d10, 0x10f2d14, 0x10f2d18, 0x10f2d20, 0x10f2d24, 0x10f2d28, 0x13d29c0, 0x13d29c4, 0x13d29c8, 0x13d0680}, 30000},
        {0x7f6060, placed_over_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, {AU(bae8e0, AuAny, AuW, AuW, AuOut<16>), AU(4d2800, AuAny, AuW, AuW, AuW)},
         {0x10f2d00, 0x10f2d04, 0x10f2d08, 0x10f2d10, 0x10f2d14, 0x10f2d18, 0x10f2d20, 0x10f2d24, 0x10f2d28, 0x13d29c0, 0x13d29c4, 0x13d29c8, 0x13d0680}, 30000},
    });
#endif
