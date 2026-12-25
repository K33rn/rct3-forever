// Two of a group brought together, and the water thrown up where a slide ends (forever/src/rewrite/repeats_zzt.cpp).
#if EQUIV_PART == 1
enum : U { BROUGHT_GUESTS = 0x12000, BROUGHT_TABLES = 0x13800, BROUGHT_NONE = 0x1c0c0, SPLASH_SLIDE = 0x12000, SPLASH_PLACED = 0x12400 };
static U __thiscall brought_guest(U self, U which) { h6_note<0x773710>(self, which); return ic_p(BROUGHT_GUESTS + which % 6 * 0x200); }
static U __cdecl brought_none() { dev_note(0x805750, 0); return ic_p(0x1c000 + dev_next() % 2 * 0x40); }
// handles as in near_twins.inc, each with an object or with none
static void brought_handles(Rng &r) {
    nt_handles();
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 7) ? r.next() | 1 : 0;
}
static void brought_scene(Rng &r) {
    au_fresh(r, 0x18000);
    brought_handles(r);
    rpv_global(0x130654c) = 1;
    const int many = r.range(0, 3) ? r.range(2, 6) : r.range(0, 2);
    const int kinds[] = {2, 2, 3, 6, 7, 10, 10, 6};
    ic_self(0x44) = (U)(r.range(0, 12) ? kinds[r.range(0, 7)] : r.range(0, 12)), ic_self(0x48) = (U)many, ic_self(0x60) = ic_p(0x11000), ic_self(0x13c) = ic_p(0x11400), ic_self(0x140) = (U)(r.range(0, 1) ? many : r.range(0, 9));
    for (U at : {0x100u, 0x114u, 0x128u}) rpq_table(IC_SELF + at, BROUGHT_TABLES, {{0, (void *)&h6tv<0x70016b1>}}), rpw_joined(&ic_self(at), ic_p(0x1c000 + (U)r.range(0, 2) * 0x40));
    const bool is_near = !r.range(0, 5);
    for (U k = 0; k < 6; k++) {
        const U it = BROUGHT_GUESTS + k * 0x200;
        rsr_ref(r, 0x11000 + k * 0x14 + 4, ic_p(it), 1, 0x13000 + k * 0x40);
        au_floats(r, it + 0x80, it + 0x8c, is_near ? 0 : 60);
        *arena<uint8_t>(it + 0x120) = (uint8_t)(r.range(0, 9) ? r.range(0, 1) * 2 : r.range(0, 255));
    }
}
static U __thiscall splash_met(U self, const float *from, const float *way, float *away) {
    h6_note<0x900b40>(self);
    for (int k = 0; k < 3; k++) dev_note(0x70016b2, h6_v(from[k])), dev_note(0x70016b3, h6_v(way[k]));
    *away = (float)(dev_next() % 1000) / 200;
    return dev_next() % 3 ? dev_next() & ~0xffu : dev_next();
}
static U __thiscall splash_land_met(U self, const float *from, const float *way, float *away, float *normal, uint8_t *column, uint8_t *row, uint8_t *side, U is_shown) {
    h6_note<0x8c5360>(self, is_shown & 0xff);
    for (int k = 0; k < 3; k++) dev_note(0x70016b4, h6_v(from[k])), dev_note(0x70016b5, h6_v(way[k])), normal[k] = 0;
    *column = *row = *side = 7, *away = (float)(dev_next() % 1000) / 200;
    return dev_next() % 3 ? dev_next() & ~0xffu : dev_next();
}
static U __thiscall splash_square(U self, U x, U z, uint8_t *column, uint8_t *row) { h6_note<0x8bcc90>(self, x, z); *column = (uint8_t)dev_next(), *row = (uint8_t)dev_next(); return dev_next(); }
static U __thiscall splash_water(U self, U column, U row, float *height, uint8_t *is_there) {
    h6_note<0x93dbf0>(self, column, row);
    *height = rpx_float() * 2, *is_there = (uint8_t)(dev_next() % 3);
    return dev_next() % 3;
}
static void thrown_up_scene(Rng &r) {
    au_fresh(r, 0x18000);
    brought_handles(r);
    rpv_global(0x130b5c8) = 0, rpv_global(0x133a380) = r.next();
    rpq_table(SPLASH_SLIDE + 0x40, BROUGHT_TABLES, {AUV(0x94, 70016b6, AuAt<AU_D>, AuW)});
    rsr_ref(r, SPLASH_SLIDE + 0x98, ic_p(SPLASH_PLACED), 0, 0x13000);
    *arena<uint8_t>(SPLASH_SLIDE + 0x190) = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0);
    au_floats(r, SPLASH_PLACED + 0xf0, SPLASH_PLACED + 0x120, 1), au_floats(r, SPLASH_PLACED + 0x120, SPLASH_PLACED + 0x130, 90);
    *arena<U>(AU_C + 0x30) = r.range(0, 12) ? r.next() | 0x8000 : r.next();
    const U many = (U)r.range(2, 6);
    *arena<U>(AU_D + 0xd8) = ic_p(0x100), *arena<U>(AU_D + 0xdc) = ic_p(0x110);
    *arena<U>(0x100) = many, *arena<U>(0x104) = ic_p(0x11000), *arena<U>(0x110) = many, *arena<U>(0x114) = ic_p(0x11400);
    const float most = r.range(0, 1) ? 1.0f : 9.0f;
    const int bits = r.range(0, 9);   // all in one place, or one of the two edges, or none
    au_floats(r, 0x11000, 0x11000 + 6 * 0x24, bits ? most : 0), au_floats(r, 0x11400, 0x11400 + 6 * 0x24, bits > 1 ? most : 0);
    const U lists[] = {0x1f0, 0x1fc, 0x20c, 0x22c, 0x280};
    for (U k = 0; k < 5; k++) {
        const U its = 0x14000 + k * 0x400, had = (U)r.range(0, 6);
        ic_self(lists[k]) = ic_p(its), ic_self(lists[k] + 4) = had + (U)r.range(0, 3), ic_self(lists[k] + 8) = had;
    }
    for (U k = 0; k < 8; k++) {
        const U at = 0x14c00 + k * 0x14;
        rpq_table(at, BROUGHT_TABLES + 0x100, {{0, (void *)&h6tv<0x70016b7>}}), rpw_joined(arena<U>(at), ic_p(0x1c000 + (U)r.range(0, 2) * 0x40));
    }
}
#else
    au_tests({
        {0x780070, brought_scene, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; },
         {AU(417a20, AuAny, AuW, AuW), {0x773710, (void *)brought_guest}, AU(8055c0, AuAny, AuW, AuW), {0x805700, (void *)nt_handle}, {0x805750, (void *)brought_none}, AUC(40a010, AuAny), AU(71b370, AuMaybe<AU_A>, AuW, AuIn<3>, AuW), AU(774520, AuNo, AuW),
          AUC(475180, AuFloat), AUC(4751e0, AuUpTo<30>), AU(774800, AuAny, AuW, AuIn<3>), AU(7745b0, AuAny, AuW), AU(77cc80, AuYes, AuW, AuW, AuW), AU(773040, AuAny, AuW, AuW, AuW)},
         {0x130654c}, 12000},
        {0x9344d0, thrown_up_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(SPLASH_SLIDE)), (U)0; },
         {AU(5bffe0, AuAny, AuW), AU(5d4940, AuAt<AU_A - 0x6f4 + 0x100>, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_C>, AuW), AU(bc4200, AuAny, AuW), AU(92e910, AuYes, AuW, AuW), {0xbedac0, (void *)&comrade_turned<0xbedac0>},
          AU(417c20, AuAny, AuW, AuW), AU(417a20, AuAny, AuW, AuW), AU(5501e0, AuAny, AuW, AuW), AUC(436770, AuAt<AU_B>), AUC(40a090, AuAt<0x11800>), AU(800860, AuAny, AuW), {0x900b40, (void *)splash_met}, {0x8c5360, (void *)splash_land_met},
          {0x8bcc90, (void *)splash_square}, {0x93dbf0, (void *)splash_water}, AU(950e10, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(94de10, AuAny, AuW, AuW, AuIn<3>, AuIn<3>), AU(8055c0, AuAny, AuW, AuW), {0x805700, (void *)nt_handle}},
         {0x130b5c8, 0x133a380}, 8000},
    });
#endif
