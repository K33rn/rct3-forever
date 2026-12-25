// What a step costs, whether a way is open, what is left behind (forever/src/rewrite/repeats_zzk.cpp).
#if EQUIV_PART == 1
template <U AT> static U __thiscall steps_corner(U land, float *to, U column, U row, U which) {   // (a square's own corner, nearly)
    h6_note<AT>(land, column, row, which);
    dev_note(AT, ((U *)to)[3]);
    to[0] = (float)((int)(column & 0xff) + (int)(which & 1)) * 4 + rpx_float() / 300, to[1] = rpx_float() / 200, to[2] = (float)((int)(row & 0xff) + (int)(which >> 1)) * 4 + rpx_float() / 300;
    return dev_next();
}
static U __thiscall steps_heights(U land, U column, U row, float *lowest, float *highest) {
    h6_note<0x8bcf80>(land, column & 0xff, row & 0xff), *lowest = rpx_float() / 100, *highest = *lowest + (float)(dev_next() % 5) * 0.125f;
    return dev_next();
}
template <U AT, bool YES> static U __thiscall steps_mostly(U self, U a, U b, U c, U d) { h6_note<AT>(self, a, b, c, d); return (dev_next() & ~0xffu) | (dev_next() % 16 != 0 ? YES : !YES); }
static U __thiscall steps_place(U self, U x, U z, U column, U row, U own, U height) { h6_note<0x494960>(self, x, z, column, row), dev_note(own, height); return (dev_next() & ~0xffu) | (dev_next() % 24 == 0); }
static void step_scene(Rng &r) {
    wall_scene(r);
    const U square = AU_A, to = AU_B;
    int at[2] = {r.range(0, 11), r.range(0, 11)};
    *arena<U>(square + 0xc) = (U)at[0], *arena<U>(square + 0x10) = (U)at[1];
    *arena<U>(square + 0x18) = (U)(at[0] + r.range(-1, 1) + (r.range(0, 30) == 0)), *arena<U>(square + 0x1c) = (U)(at[1] + r.range(-1, 1) - (r.range(0, 30) == 0));
    *arena<U>(to + 0xc) = (U)(at[0] + r.range(-2, 2)) & 15, *arena<U>(to + 0x10) = (U)(at[1] + r.range(-2, 2)) & 15;
    arena<float>(WALL_LAND)[5] = r.range(0, 1) ? 4 : 5;
    float *const self = arena<float>(IC_SELF);
    self[0x40 / 4] = (float)at[0] * 4 + r.real(-3, 6), self[0x48 / 4] = (float)at[1] * 4 + r.real(-3, 6);
    for (int k = 0; k < 3; k++) self[0x50 / 4 + k] = r.range(0, 5) ? r.real(-1, 1) : 0;
    if (r.range(0, 9) == 0) self[0x50 / 4] = self[0x54 / 4] = self[0x58 / 4] = 0;
    self[0x60 / 4] = r.real(0.2f, 3), self[0x70 / 4] = r.real(-1.5f, 1.5f);
    for (U i = 0; i < 3; i++) (float &)rpv_global(0x10f2ea0 + i * 4) = r.range(0, 1) ? (float)(i == 1) : r.real(-1, 1);
    arena<uint8_t>(0x70)[0] = (uint8_t)at[0], arena<uint8_t>(0x70)[1] = (uint8_t)at[1];
}
static U __thiscall steps_square(U land, U x, U z, uint8_t *column, uint8_t *row) {   // (mostly the one it comes from)
    h6_note<0x8bcc90>(land, x, z);
    const U n = dev_next();
    return *column = (uint8_t)(arena<uint8_t>(0x70)[0] + (n % 8 == 0)), *row = (uint8_t)(arena<uint8_t>(0x70)[1] + (n % 8 == 1)), dev_next();
}
static U __thiscall steps_scenery(U room, U a, U b, U c) { return dev_note(0x947720, room), dev_note(a, b + c), rpv_global(0x133a270) = ic_p(AU_D), dev_next(); }
static U __thiscall steps_found(U self, U column, U row, U *, U *) { return h6_note<0x93da00>(self, column, row), (dev_next() & ~0xffu) | (dev_next() % 4 == 0); }
static void left_scene(Rng &r) {
    wall_scene(r);
    rpv_global(0x133a270) = r.range(0, 1) ? ic_p(AU_D) : 0, *arena<U>(AU_D + 0x2c) = (U)r.range(0, 3);
    *arena<U>(0x60) = r.range(0, 4) ? ic_p(AU_A) : 0;
    for (int k = 0; k < 3; k++) arena<float>(AU_B + 0x30)[k] = r.real(-99, 99);
}
#else
    au_tests({
        {0xb76970, step_scene, [](void *fn) { const float cost = ((float(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_A)); U w; memcpy(&w, &cost, 4); return w; },
         {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), AUC(494470, AuAt<WALL_MAP>), AUC(491140, AuAt<WALL_PARK>), {0x8bcf80, (void *)&steps_heights}, AU(494920, AuYes, AuW, AuW, AuW), {0x4948d0, (void *)&wall_own}, AU(492ed0, AuFloat, AuW, AuW, AuW), AU(492730, AuYes, AuW, AuW, AuW),
          {0x493200, (void *)&steps_mostly<0x493200, true>}, {0x8bcc90, (void *)&steps_square}, {0x8c0100, (void *)&steps_corner<0x8c0100>}},
         {0x1311650, 0x12f4634, 0x12f468c, 0x10f2ea0, 0x10f2ea4, 0x10f2ea8}, 30000},
        {0xb774b0, step_scene, [](void *fn) { return (U)((uint8_t(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(AU_A), arena<void>(AU_B)); },
         {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), AUC(494470, AuAt<WALL_MAP>), AUC(491140, AuAt<WALL_PARK>), {0x494960, (void *)&steps_place}, {0x493200, (void *)&steps_mostly<0x493200, true>}, {0x8bcc90, (void *)&steps_square}, {0x8c0100, (void *)&steps_corner<0x8c0100>}},
         {0x1311650, 0x12f4634, 0x12f468c, 0x10f2ea0, 0x10f2ea4, 0x10f2ea8}, 6000},
        {0xb7ecf0, left_scene, [](void *fn) { return ((U(__thiscall *)(U))fn)(*arena<U>(0x60)); },
         {AUC(bcdfc0, AuAt<0x60>, AuW), {0x8d63a0, (void *)&wall_land_made}, {0x947720, (void *)&steps_scenery}, AU(b448b0, AuAt<AU_B>, AuW), AU(b44cd0, AuAny, AuW), AU(800860, AuAny, AuW), AU(8d41b0, AuAny, AuW, AuW, AuW), {0x8bcc90, (void *)&wall_square}, AUC(491140, AuAt<WALL_PARK>),
          {0xb9d990, (void *)&wall_seldom<0xb9d990>}, {0x8bcf80, (void *)&steps_heights}, {0x93da00, (void *)&steps_found}, AU(b34950, AuUpTo<2>, AuIn<3>), AU(b7e580, AuAny, AuW, AuW, AuW, AuW)},
         {0x1311650, 0x12f4634, 0x12f468c, 0x133a270}, 8000},
    });
#endif
