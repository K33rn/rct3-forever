// Animals on their way and the movements they are in (forever/src/rewrite/repeats_zzl.cpp).
#if EQUIV_PART == 1
enum : U { WAY_BODY = AU_A, WAY_MOVES = 0x10a00 };
static void moves_in(Rng &r, U movements) {
    U *const its = arena<U>(movements);
    its[1] = ic_p(WAY_MOVES), its[2] = (U)r.range(0, 4), its[0xa4 / 4] = ic_p(AU_B);
    *arena<uint8_t>(movements + 0xbd) = (uint8_t)r.range(0, 1);
    for (U i = 0; i < 5; i++) arena<U>(WAY_MOVES)[i * 5] = (U)r.range(0, 6), arena<float>(WAY_MOVES)[i * 5 + 1] = r.real(-1, 5), arena<float>(WAY_MOVES)[i * 5 + 2] = r.range(0, 3) ? r.real(0, 1) : 0;
    *arena<U>(AU_B + 4) = ic_p(AU_B + 0x20), *arena<U>(AU_B + 0x30) = ic_p(AU_B + 0x80), *arena<U>(AU_B + 0x34) = ic_p(AU_B + 0x60), *arena<float>(AU_B + 0x60) = r.real(0, 9);
    for (U i = 0; i < 40; i++) arena<float>(AU_B + 0x80)[i] = r.range(0, 9) ? r.real(0.1f, 3) : r.real(-1, 0.001f);
    (float &)rpv_global(0x10f295c) = r.range(0, 1) ? 4 : r.real(0, 4);
}
static void moves_scene(Rng &r) { au_fresh(r), moves_in(r, IC_SELF), *arena<U>(0x60) = (U)r.range(0, 6), *arena<float>(0x64) = r.range(0, 4) ? r.real(-1, 1) : r.real(-20, 20); }
static void turn_scene(Rng &r) {
    au_fresh(r);
    float *const before = arena<float>(0x100), *const to = arena<float>(0x110);
    for (int k = 0; k < 3; k++) before[k] = r.real(-1, 1), to[k] = r.range(0, 1) ? r.real(-1, 1) : before[k] + r.real(-0.2f, 0.2f);
    if (r.range(0, 7) == 0) for (int k = 0; k < 3; k++) to[k] = before[k] * -1;
    if (r.range(0, 7) == 0) memcpy(to, before, 12);
    *arena<float>(0x64) = r.range(0, 1) ? r.real(0, 0.2f) : r.real(0, 2);
}
static U __thiscall way_axis(float *way, const U *round, U angle) {
    h6_note<0x7001550>(0, angle), rpx_words<0x7001551, 3>(round), rpx_words<0x7001552, 3>(way);
    for (int i = 0; i < 3; i++) way[i] = rpx_float();
    return dev_next();
}
static U __thiscall way_near(U, U body, const U *place, const U *way, U step, float *to) {
    h6_note<0xb1ced0>(body, step), rpx_words<0x7001553, 3>(place), rpx_words<0x7001554, 3>(way);
    for (int i = 0; i < 3; i++) to[i] = arena<float>(WAY_BODY + 0x80)[i] + (dev_next() % 6 ? rpx_float() / 60 : 0);
    return dev_next();
}
static U __fastcall way_held(const U *before, float *to, U much) {
    dev_note(0xb1c940, much), rpx_words<0x7001555, 3>(before), rpx_words<0x7001556, 3>(to);
    for (int i = 0; i < 3; i++) to[i] = rpx_float();
    return dev_next();
}
static U __thiscall way_where(U path, U along, U none, float *place, float *way) {
    h6_note<0x7001557>(path, along, none);
    for (int i = 0; i < 3; i++) place[i] = rpx_float(), way[i] = rpx_float();
    return dev_next();
}
static U __thiscall way_stepped(U self, U body, const U *place, const U *way, U step) {
    h6_note<0xb1cfc0>(self, body, step), rpx_words<0x7001558, 3>(place), rpx_words<0x7001559, 3>(way);
    if (dev_next() % 3 == 0) arena<float>(WAY_BODY + 0x80)[0] += 1;
    return (dev_next() & ~0xffu) | (dev_next() % 2);
}
static U __thiscall way_spun(float *at, U angle) {
    dev_note(0xc208c0, angle), rpx_words<0x7001561, 16>(at);
    for (int i = 0; i < 12; i++) at[i] = rpx_float();
    return dev_next();
}
static void body_scene(Rng &r) {
    wall_scene(r), moves_in(r, WAY_BODY + 0x40);
    float *const at = arena<float>(WAY_BODY + 0x50);
    for (int i = 0; i < 16; i++) at[i] = r.real(-1, 1);
    at[12] = r.real(0, 48), at[14] = r.real(0, 48), at[7] = at[11] = r.range(0, 1) ? 0 : 1;
}
static void step_to_scene(Rng &r) {
    body_scene(r);
    float *const place = arena<float>(0x100), *const at = arena<float>(WAY_BODY + 0x80);
    for (int k = 0; k < 3; k++) place[k] = at[k] + (r.range(0, 2) ? r.real(-1, 1) : 0), arena<float>(0x110)[k] = r.real(-1, 1);
    *arena<float>(0x64) = r.range(0, 3) ? r.real(0, 1.5f) : r.range(0, 1) ? 0 : 1e-9f * r.real(0, 2);
}
static void follow_scene(Rng &r) {
    body_scene(r);
    rpq_table(IC_SELF, AU_T, {AUV(0x20, 7001560, AuAny, AuW, AuW)}), rpq_table(0x80, AU_T + 0x40, {{0x18, (void *)&way_where}});
    float *const self = arena<float>(IC_SELF);
    self[0x40 / 4] = r.real(0, 99), self[0x44 / 4] = r.real(0, 99);
    uint8_t *const bytes = arena<uint8_t>(IC_SELF);
    bytes[0x48] = (uint8_t)r.range(0, 1), bytes[0x51] = 0, bytes[0xc1] = (uint8_t)(r.range(0, 9) ? 1 : r.range(0, 2)), bytes[0xd8] = (uint8_t)r.range(0, 1), bytes[0xd9] = (uint8_t)(r.range(0, 2) == 0), bytes[0xda] = (uint8_t)(r.range(0, 20) == 0);
    ic_self(0x64) = ic_p(AU_D), *arena<U>(AU_D + 0xc) = (U)r.range(0, 1);
    for (U i = 0; i < 16; i++) self[0x80 / 4 + i] = r.real(-1, 1);
    ic_self(0xd0) = (U)r.range(1, 7) + (r.range(0, 60) == 0) * 2, ic_self(0xdc) = r.range(0, 12) ? (U)r.range(0x19, 0x1e) : (U)r.range(-1, 6), ic_self(0xe0) = r.range(0, 5) ? ic_p(0x80) : 0;
    if (r.range(0, 1) && ic_self(0xd0) < 6) ic_self(0xdc) = ~0u;
    self[0xe4 / 4] = r.range(0, 9) ? r.real(0, 9) : r.real(-1, 0), self[0xd4 / 4] = r.range(0, 2) ? r.real(0, 9) : r.range(0, 1) ? 0 : self[0xe4 / 4];
    if (r.range(0, 1)) for (int k = 0; k < 3; k++) self[0xa0 / 4 + k] = arena<float>(WAY_BODY + 0x70)[k] + r.real(-0.9f, 0.9f);   // (nearly where it faces)
    *arena<float>(0x64) = r.real(0, 0.4f);
}
#else
    au_tests({
        {0xb84800, moves_scene, [](void *fn) { return ((U(__thiscall *)(void *, U, float))fn)(AU_SELF, *arena<U>(0x60), *arena<float>(0x64)); }, {AU(b829c0, AuAt<WAY_MOVES>, AuW, AuW), AU(b83ae0, AuAny, AuW, AuW, AuW)}, {0x10f295c}, 40000},
        {0xb848f0, moves_scene, [](void *fn) { return (U)((uint8_t(__thiscall *)(void *, U, float))fn)(AU_SELF, *arena<U>(0x60), *arena<float>(0x64)); }, {AU(b829c0, AuAt<WAY_MOVES + 0x14>, AuX, AuW), AU(b828a0, AuAny, AuW, AuW)}, {0x10f295c}, 40000},
        {0xb1cea0, moves_scene, [](void *fn) { return ((U(__thiscall *)(void *, U, float, void *))fn)(AU_SELF, *arena<U>(0x60), *arena<float>(0x64), arena<void>(AU_A)); }, {AU(b848f0, AuAny, AuW, AuW, AuW), AU(b84800, AuAny, AuW, AuW, AuW)}, {0x10f295c}, 2000},
        {0xb1c940, turn_scene, [](void *fn) { return ((void(__fastcall *)(void *, void *, float))fn)(arena<void>(0x100), arena<void>(0x110), *arena<float>(0x64)), 0u; }, {{0xbfb0b0, (void *)&way_axis}}, {}, 60000},
        {0xb1cfc0, step_to_scene, [](void *fn) { return (U)((uint8_t(__thiscall *)(void *, void *, void *, void *, float))fn)(AU_SELF, arena<void>(WAY_BODY), arena<void>(0x100), arena<void>(0x110), *arena<float>(0x64)); },
         {{0xb1ced0, (void *)&way_near}, {0xb1c940, (void *)&way_held}, {0xbed6e0, (void *)&wall_turned<0xbed6e0>}}, {0x1311650, 0x12f4634, 0x12f468c, 0x10f295c}, 30000},
        {0xb1d320, follow_scene, [](void *fn) { return ((U(__thiscall *)(void *, float, void *))fn)(AU_SELF, *arena<float>(0x64), arena<void>(WAY_BODY)); },
         {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), AUC(491140, AuAt<WALL_PARK>), {0x8bcc90, (void *)&wall_square}, {0xb1ced0, (void *)&way_near}, {0xb1c940, (void *)&way_held}, {0xb1cfc0, (void *)&way_stepped}, {0xbed6e0, (void *)&wall_turned<0xbed6e0>}, AU(b1cea0, AuAny, AuW, AuW, AuW, AuW),
          AU(b5f7a0, AuAny, AuW, AuW), AU(b84800, AuUpTo<3>, AuW, AuW, AuW), {0xc208c0, (void *)&way_spun}, AUC(494470, AuAt<WALL_MAP>), AU(494920, AuYes, AuW, AuW, AuW), {0x4948d0, (void *)&wall_own}, AU(492ed0, AuFloat, AuW, AuW, AuW), AU(492730, AuYes, AuW, AuW, AuW)},
         {0x1311650, 0x12f4634, 0x12f468c, 0x10f295c}, 40000},
    });
#endif
