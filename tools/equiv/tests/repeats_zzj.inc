// Doors looked for along a wall, room for a thing, what is on a square (forever/src/rewrite/repeats_zzj.cpp).
#if EQUIV_PART == 1
enum : U { WALL_PARK = 0x10800, WALL_MAP = 0x10880, WALL_SQUARES = 0x14000, WALL_FLAGS = 0x15400, WALL_HEIGHTS = 0x16000, WALL_LAND = 0x10900, WALL_WIDE = 12 };
static U __thiscall wall_land_made(U room, U a, U b, U c) { return dev_note(0x8d63a0, room), dev_note(a, b + c), rpv_global(0x1311650) = ic_p(AU_C), dev_next(); }
static U __thiscall wall_square(U land, U x, U z, uint8_t *column, uint8_t *row) {
    h6_note<0x8bcc90>(land, x, z);
    const U a = dev_next(), b = dev_next();
    return *column = (uint8_t)(a % 8 ? 3 + a / 8 % 6 : a / 8 % (WALL_WIDE + 1)), *row = (uint8_t)(b % 8 ? 3 + b / 8 % 6 : b / 8 % (WALL_WIDE + 1)), dev_next();
}
static U __thiscall wall_own(U map, int column, int row) {
    h6_note<0x4948d0>(map, (U)column, (U)row);
    return column < 0 || row < 0 || column >= WALL_WIDE || row >= WALL_WIDE ? dev_next() % 3 : arena<U>(WALL_SQUARES)[(row * WALL_WIDE + column) * 6];
}
static U __thiscall wall_searched(U search, U own) { return h6_note<0xb297f0>(0, own), ((U *)(uintptr_t)search)[0x6e] = 0, ((U *)(uintptr_t)search)[0x6f] = 0, search; }
static U __thiscall wall_looked(U searcher, const U *where, U reach, U *search) {
    h6_note<0x48c8e0>(searcher, reach), rpx_words<0x7001540, 3>(where);
    const U n = dev_next();
    return search[0x6e] = n % 3 ? 0 : ic_p(AU_D + 0x100), search[0x6f] = n / 3 % 4, dev_next();
}
static U __thiscall wall_sorts(U search, U most, U room, const U *with, const U *without) {
    dev_note(0x488290, most), dev_note(0x7001541, room - search), rpx_words<0x7001542, 2>(with), rpx_words<0x7001543, 2>(without);
    return dev_next();
}
static U __thiscall wall_square_searched(U search, U column, U row) { return h6_note<0xb34810>(0, column & 0xff, row & 0xff), ((U *)(uintptr_t)search)[0x6e] = 0, search; }
static U __thiscall wall_square_looked(U searcher, U column, U row, U *search) { return h6_note<0x48c620>(searcher, column, row), search[0x6e] = dev_next(), dev_next(); }
static U __thiscall wall_place_of(U land, U column, U row, U *x, U *z) { return h6_note<0x8bcf80>(land, column, row), dev_note((U)((uint8_t *)z - (uint8_t *)x), 0), *x = dev_next(), *z = dev_next(); }
template <U AT> static U __thiscall wall_seldom(U self, U a, U b) { h6_note<AT>(self, a & 0xff, b & 0xff); return dev_next() % 8 ? 0 : 3; }
static U __fastcall wall_gone(U) { return dev_note(0x4882d0, 1), dev_next(); }
static void wall_scene(Rng &r) {
    au_fresh(r, 0x17000);
    const auto chance = [&](int one_in) { return r.range(0, one_in - 1) == 0; };
    *arena<U>(AU_C + 0x2c) = (U)r.range(0, 3), *arena<U>(AU_C + 0x54) = ic_p(WALL_LAND);
    rpv_global(0x1311650) = chance(4) ? 0 : ic_p(AU_C), rpv_global(0x12f4634) = chance(3) ? 0 : ic_p(0x60), rpv_global(0x12f468c) = chance(3) ? 0 : ic_p(WALL_MAP);
    *arena<U>(WALL_PARK + 0x64) = *arena<U>(WALL_PARK + 0x68) = WALL_WIDE, *arena<U>(WALL_PARK + 0x6c) = ic_p(WALL_SQUARES);
    U *const map = arena<U>(WALL_MAP);
    map[2] = WALL_WIDE, map[4] = ic_p(WALL_FLAGS), map[12] = ic_p(WALL_HEIGHTS);
    const int left = r.range(0, 7), top = r.range(0, 7), right = r.range(5, 12), bottom = r.range(5, 12), hole = r.range(0, 1) ? 1000 : 12;
    for (int i = -40; i < 220; i++) arena<uint16_t>(WALL_FLAGS)[i] = (uint16_t)(chance(40) ? r.next() : chance(4) ? 0 : 0x7c0), arena<float>(WALL_HEIGHTS)[i] = chance(30) ? 1 : r.real(-2, 0);
    for (int row = 0; row < (int)WALL_WIDE; row++)
        for (int column = 0; column < (int)WALL_WIDE; column++) arena<U>(WALL_SQUARES)[(row * WALL_WIDE + column) * 6] = chance(hole) || column < left || row < top || column >= right || row >= bottom ? (U)r.range(-1, 2) : 1;
}
static void door_scene(Rng &r) {
    wall_scene(r), nt_handles();
    rpq_table(IC_SELF + 0x154, AU_T, {AUV(0, 7001544, AuAny, AuW)});
    ic_self(0x158) = ic_p(0x1c300), ic_self(0x15c) = ic_p(0x1c308), ic_self(0x160) = ic_p(0x1c310);
    *arena<U>(0x1c30c) = *arena<U>(0x1c310) = ic_p(IC_SELF + 0x15c);
    ic_self(0x7c) = (U)r.range(0, 5), ic_self(0x80) = (U)r.range(0, 11), ic_self(0x84) = (U)r.range(0, 11);
    for (U i = 0; i < 3; i++) arena<float>(AU_D + 0x30)[i] = r.real(-99, 99);
    *arena<U>(AU_D + 0x1a0) = (U)r.range(0, 11), *arena<U>(AU_D + 0x1a4) = (U)r.range(0, 11);
    *arena<U>(AU_B + 4) = ic_p(AU_B + 0x100), *arena<U>(AU_B + 0x11c) = (U)r.range(-1, 3), *arena<float>(AU_B + 0xc) = r.real(0, 3.6f), *arena<float>(AU_B + 0x10) = r.real(0, 3.6f);
    *arena<U>(AU_A + 0x1e4) = ic_p(AU_A + 0x40), *arena<float>(AU_A + 0x50) = r.real(-1, 7);
    *arena<U>(AU_D + 0x50) = r.range(0, 3) ? ic_p(AU_D + 0x80) : 0, *arena<float>(AU_D + 0xd8) = r.range(0, 4) ? r.real(1.5f, 3) : r.real(0, 1.5f);
    if (r.range(0, 9) == 0) *arena<float>(AU_D + 0xd8) = 1.5f;
}
static void room_scene(Rng &r) {
    wall_scene(r);
    float *const land = arena<float>(WALL_LAND);
    ((uint8_t *)land)[4] = (uint8_t)r.range(5, 9), ((uint8_t *)land)[5] = (uint8_t)r.range(5, 9);
    land[3] = r.real(-9, 9), land[4] = r.real(-9, 9), land[5] = 4, land[6] = 5, land[7] = 0.25f, land[8] = 0.2f, ((U *)land)[9] = ic_p(0x12000);
    const float much = r.range(0, 3) ? 0.18f : 2;
    for (U i = 0; i < 90 * 6; i++) arena<float>(0x12000)[i] = r.real(-much, much);
    float *const here = arena<float>(AU_A + 0x30), *const there = arena<float>(AU_B + 0x30);
    here[0] = land[3] + r.real(2, 30), here[1] = r.real(-1, 1), here[2] = land[4] + r.real(2, 30);
    for (int k = 0; k < 3; k++) there[k] = here[k] + (r.range(0, 9) ? r.real(-4, 4) : 0);
    if (r.range(0, 30) == 0) memcpy(there, here, 12);
    ic_self(0x10c) = ic_p(AU_A), *arena<uint8_t>(AU_B + 0xfd) = (uint8_t)r.range(0, 2);
}
template <U AT> static U __thiscall wall_turned(float *to, const U *up, const U *way) {   // (three ways made of one)
    h6_note<AT>(0, (U)(uintptr_t)up), rpx_words<0x7001545, 3>(way);
    for (int i = 0; i < 11; i++) if (i % 4 < 3) to[i] = dev_next() % 8 ? rpx_float() / 143 : 0;
    return dev_next();
}
static U __thiscall wall_way_turned(float *way, const U *round, U angle) {
    h6_note<0xbfb0b0>(0, angle, (U)(uintptr_t)round), rpx_words<0x7001546, 3>(way);
    for (int i = 0; i < 3; i++) way[i] = rpx_float() / 20;
    return dev_next();
}
static void placed_scene(Rng &r) {
    door_scene(r);
    float *const land = arena<float>(WALL_LAND);
    land[3] = r.real(-99, 99), land[4] = r.real(-99, 99), land[5] = r.real(3, 5), land[6] = r.real(3, 5);
    for (U i = 0; i < 12; i++) (float &)rpv_global(0x10f2e90 + i * 4) = r.real(-1, 1);
    *arena<U>(AU_B + 0x11c) = (U)r.range(0, 2), *arena<float>(AU_B + 0x118) = r.real(0, 5), *arena<U>(AU_D + 0x50) = ic_p(AU_D + 0x80), *arena<float>(AU_D + 0xd4) = r.real(0, 1);
    *arena<U>(0x1c30c) = r.range(0, 9) ? ic_p(0x60) : 0;
    for (U i = 0; i < 3; i++) arena<float>(AU_D + 0x220)[i] = r.range(0, 5) ? arena<float>(AU_D + 0x30)[i] + r.real(-9, 9) : arena<float>(AU_D + 0x30)[i];
    if (r.range(0, 1)) ic_self(0x7c) = 1;
}
#else
    au_tests({
        {0xb297f0, [](Rng &r) { au_fresh(r); }, [](void *fn) { return (U)(uintptr_t)((void *(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {{0x488290, (void *)&wall_sorts}}, {}, 2000},
        {0xb34810, wall_scene, [](void *fn) { return (U)(uintptr_t)((void *(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]); },
         {{0x488290, (void *)&wall_sorts}, AUC(bcdfc0, AuAt<0x60>, AuW), {0x8d63a0, (void *)&wall_land_made}, AU(800860, AuAny, AuW), AU(8d41b0, AuAny, AuW, AuW, AuW), {0x8bcf80, (void *)&wall_place_of}}, {0x1311650, 0x12f4634, 0x12f468c}, 4000},
        {0xb34950, wall_scene, [](void *fn) { return ((U(__thiscall *)(void *))fn)(AU_SELF); },
         {AUC(bcdfc0, AuAt<0x60>, AuW), {0x8d63a0, (void *)&wall_land_made}, AU(800860, AuAny, AuW), AU(8d41b0, AuAny, AuW, AuW, AuW), {0x8bcc90, (void *)&wall_square}, {0xb34810, (void *)&wall_square_searched}, AU(48a400, AuAny, AuW), {0x48c620, (void *)&wall_square_looked}, {0x4882d0, (void *)&wall_gone}},
         {0x1311650, 0x12f4634, 0x12f468c}, 4000},
        {0xb2b260, door_scene, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, 7), 0u; },
         {AUC(bcdfc0, AuAt<0x60>, AuW), {0x8d63a0, (void *)&wall_land_made}, AU(800860, AuAny, AuW), AU(8d41b0, AuAny, AuW, AuW, AuW), {0x8bcc90, (void *)&wall_square}, {0xb297f0, (void *)&wall_searched}, AU(48a400, AuAny, AuW), {0x48c8e0, (void *)&wall_looked}, {0x4882d0, (void *)&wall_gone},
          AU(b448b0, AuAt<AU_D>, AuW), AUC(491140, AuAt<WALL_PARK>), AU(b7a5a0, AuAt<AU_A>, AuW), AU(b44cd0, AuAt<AU_B>, AuW), AU(b44910, AuAt<AU_A + 0x100>, AuW), {0x805700, (void *)nt_handle}, AU(8055c0, AuAny, AuW, AuW), AUC(4751e0, AuAny), AU(b9c990, AuAt<AU_D>, AuW, AuW),
          AUC(494470, AuAt<WALL_MAP>), AU(494920, AuYes, AuW, AuW, AuW), {0x4948d0, (void *)&wall_own}, AU(492ed0, AuFloat, AuW, AuW, AuW), AU(492730, AuYes, AuW, AuW, AuW), AU(493200, AuYes, AuW, AuW, AuW, AuW, AuW), AU(b29a70, AuYes, AuW), AU(494960, AuNo, AuW, AuW, AuW, AuW, AuW, AuW, AuW)},
         {0x1311650, 0x12f4634, 0x12f468c}, 30000},
        {0xb201a0, room_scene, [](void *fn) { return (U)((uint8_t(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_B)); },
         {AU(b355f0, AuFloat, AuW), AU(b355b0, AuFloat, AuW), AU(b35670, AuFloat, AuW), AU(b35630, AuFloat, AuW), AU(b448b0, AuFirst, AuW), AU(b356b0, AuNo, AuW), AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), {0x8bcc90, (void *)&wall_square}, AUC(491140, AuAt<WALL_PARK>),
          {0xb9b090, (void *)&wall_seldom<0xb9b090>}, {0xb9d990, (void *)&wall_seldom<0xb9d990>}, AUC(494470, AuAt<WALL_MAP>), AU(494920, AuYes, AuW, AuW, AuW), {0x4948d0, (void *)&wall_own}, AU(492ed0, AuFloat, AuW, AuW, AuW), AU(492730, AuYes, AuW, AuW, AuW), AU(b34950, AuUpTo<2>, AuIn<3>)},
         {0x1311650, 0x12f4634, 0x12f468c}, 20000},
        {0xb29a70, placed_scene, [](void *fn) { return (U)((uint8_t(__thiscall *)(void *))fn)(AU_SELF); },
         {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), AUC(491140, AuAt<WALL_PARK>), AU(b7a5a0, AuAt<AU_A>, AuW), AU(b44cd0, AuAt<AU_B>, AuW), AU(b448b0, AuAt<AU_D>, AuW), AU(b9c990, AuAt<AU_D>, AuW, AuW), AU(41b040, AuMaybe<AU_D + 0x100>, AuW), AU(838800, AuFloat, AuW),
          {0xbed6e0, (void *)&wall_turned<0xbed6e0>}, {0xbed820, (void *)&wall_turned<0xbed820>}, {0xbfb0b0, (void *)&wall_way_turned}},
         {0x1311650, 0x12f4634, 0x12f468c, 0x10f2e90, 0x10f2e94, 0x10f2e98, 0x10f2ea0, 0x10f2ea4, 0x10f2ea8, 0x10f2eb0, 0x10f2eb4, 0x10f2eb8}, 40000},
    });
#endif
