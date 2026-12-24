// Long functions that say the same thing again and again, the thirty-second lot (forever/src/rewrite/repeats_zf.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- a guest's way to a seat and back ----
enum : U { RUG_PIECE = 0x10000, RUG_LINE = 0x10200, RUG_SEATS = 0x10280, RUG_MODELS = 0x10500, RUG_WAYS = 0x10a00, RUG_LOOKS = 0x10b00, RUG_REFS = 0x10c00, RUG_TABLES = 0x10e00 };
#define RUG_GLOBALS {0x12f5608, 0x12f5678, 0x130b5c8, 0x10ee9fc}
static U __thiscall rug_car(U self) { h6_note<0x7000930>(self); return dev_next() % 8 ? 0x80000000u | dev_next() : 0; }
template <U AT> static U __thiscall rug_seat(U car, U which) { h6_note<AT>(car, which); return which % 8 ? ic_p(RUG_SEATS + which / 8 % 2 * 0x100) : 0; }
template <U AT, class... A> static U __thiscall rug_says(U self, A... a) { h6_note<AT>(self, a...); return (dev_next() & ~0xffu) | dev_next() % 2; }
static U __thiscall rug_there(U self, U with, const U *to) { h6_note<0x4d1c30>(self, with), rpx_words<0x4d1c30, 3>(to); return (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __thiscall rug_stroke(U strokes, U which, float *at, U a, U b, U c) { h6_note<0xbcc740>(strokes, which, a, b, c); for (U i = 0; i < 3; i++) at[i] = rpx_float() / 9; return (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static float *__thiscall rug_turned(U piece, float *to) { h6_note<0x5c0720>(piece); for (U i = 0; i < 16; i++) to[i] = rpx_float() / 11; return to; }
static float __fastcall rug_speed(U self) { dev_note(0x5ede10, self); return rpx_float(); }
static U __fastcall rug_looks(U self) { dev_note(0x4d1840, self); return dev_next() % 4 ? ic_p(RUG_LOOKS) : 0; }
static U __fastcall rug_many(U self) { dev_note(0x5eddf0, self); return dev_next() % 5; }
static void rug_boarding(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RSR_TABLES + 0x200), *arena<U>(0x2c) = 0x14000, *arena<U>(0x60) = r.next();
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    rpv_global(0x12f5608) = 0, rpv_global(0x12f5678) = 1, rpv_global(0x130b5c8) = 2;
    const float speed = (float)r.range(0, 90) / 7;
    rpv_global(0x10ee9fc) = *(const U *)&speed;
    U *const self = arena<U>(IC_SELF);
    rpq_table(IC_SELF, RUG_TABLES, {{0x68, (void *)rug_car}}), rpq_table(RUG_LINE, RUG_TABLES + 0x80, {{0x20, (void *)&rug_says<0x7000931>}, {0x24, (void *)&rug_says<0x7000932, U>}});
    rsr_ref(r, IC_SELF + 0x104, r.range(0, 19) ? ic_p(RUG_PIECE) : 0, 0, RUG_REFS), rsr_ref(r, IC_SELF + 0x13c, ic_p(RUG_LINE), 1, RUG_REFS + 0x40);
    rsr_ref(r, RUG_PIECE + 0x98, ic_p(RUG_MODELS), 2, RUG_REFS + 0x80);
    for (U i = 0; i < 2; i++) rsr_ref(r, RUG_SEATS + i * 0x100 + 0x98, ic_p(RUG_MODELS + 0x180 * (i + 1)), 2, RUG_REFS + 0xc0 + i * 0x40);
    for (U i = 0; i < 3; i++) for (U k = 0; k < 16; k++) *arena<float>(RUG_MODELS + i * 0x180 + 0xf0 + k * 4) = rsr_near(r, k < 12 ? 2 : 60);
    self[0x4d] = r.range(0, 2) ? (U)r.range(0, 10) : 3, self[0x47] = (U)r.range(-3, 3), self[0x48] = (U)r.range(-1, 4), self[0x49] = (U)r.range(0, 9), *arena<U>(RUG_WAYS + 0xa8) = (U)r.range(-1, 2);
}
// ---- an animal's way through a door ----
enum : U { RUA_TERRAIN = 0x10000, RUA_ALL = 0x10080, RUA_SQUARES = 0x10100, RUA_FENCE = 0x10500, RUA_BONE = 0x10540, RUA_MEMORY = 0x14000 };
#define RUA_GLOBALS {0x1311650, 0x12f468c}
static U __thiscall rua_terrain(void *self, U a, U b, U c) { h6_note<0x8d63a0>((U)(uintptr_t)self, a, b, c), rpv_global(0x1311650) = ic_p(RUA_TERRAIN); return 0; }
static U __thiscall rua_here(U all, U animal) { h6_note<0xb9aae0>(all, animal); return dev_next() % 5 ? 0 : dev_next() % 4 - 1; }
static U __thiscall rua_walk(const U *to, U by) { rpx_words<0xb7e8a0, 3>(to), dev_note(0xb7e8a0, by); return dev_next(); }
static void __thiscall rua_faces(U walk, const U *way) { h6_note<0xb1f6e0>(walk), rpx_words<0xb1f6e0, 3>(way); }
static U *__fastcall rua_goal(U *goal) { dev_note(0x73d7f0, 1); for (U i = 0; i < 8; i++) goal[i] = dev_next(); ((uint8_t *)goal)[0x61] = 0; return goal; }
static void __thiscall rua_set(U walk, const U *goal, U a, U b) { h6_note<0xb169a0>(walk, a, b), rpx_words<0xb169a0, 24>(goal), dev_note(0xb169a0, ((const uint8_t *)goal)[0x61]); }
static void __fastcall rua_goal_gone(const U *goal) { rpx_words<0x40f730, 24>(goal); }
static void __thiscall rua_square(U land, U x, U z, uint8_t *to_x, uint8_t *to_z) { h6_note<0x8bcc90>(land, x, z), *to_x = (uint8_t)dev_next(), *to_z = (uint8_t)dev_next(); }
static U __thiscall rua_open(U fences, U a, U b, U c, U d) { h6_note<0x493200>(fences, a & 0xff, b & 0xff, c & 0xff, d & 0xff); return (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static void rua_door(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10600), *arena<U>(0x2c) = RUA_MEMORY;
    rpv_global(0x1311650) = r.range(0, 3) ? ic_p(RUA_TERRAIN) : 0, rpv_global(0x12f468c) = r.range(0, 1) ? r.next() | 1 : 0;
    const U wide = (U)r.range(3, 6), deep = (U)r.range(3, 6);
    *arena<U>(RUA_ALL + 0x64) = wide, *arena<U>(RUA_ALL + 0x68) = deep, *arena<U>(RUA_ALL + 0x6c) = ic_p(RUA_SQUARES);
    for (U i = 0; i < 42; i++) *arena<U>(RUA_SQUARES + i * 0x18) = r.range(0, 2) ? 0 : (U)r.range(-1, 2);
    U *const self = arena<U>(IC_SELF);
    self[0x1e] = r.range(0, 9) ? (U)r.range(1, 4) : (U)r.range(0, 7), self[0x1f] = r.range(0, 9) ? (U)r.range(1, 5) : (U)r.range(0, 6), self[0x20] = (U)r.range(r.range(0, 9) ? 0 : -1, 5), self[0x21] = (U)r.range(r.range(0, 9) ? 0 : -1, 5);
    *arena<uint8_t>(IC_SELF + 0x150) = r.range(0, 9) != 0, self[0x56] = ic_p(RUA_FENCE), *arena<U>(RUA_FENCE + 0xc) = (U)r.range(0, 1);
    for (U i = 0x24; i < 0x54; i++) ((float *)self)[i] = rsr_near(r, 3);
    for (U i : {12u, 13u, 14u}) *arena<float>(RUA_BONE + i * 4) = rsr_near(r, 3);
}
#else
    {
        const RprStubs boarding = {{0x4d1c30, (void *)rug_there}, IC_T(4d2800, U, U), {0x5316a0, (void *)&rug_seat<0x5316a0>}, IC_T(5355b0, U), {0x531730, (void *)&rug_seat<0x531730>}, IC_T(5355e0, U), {0x5eba30, (void *)&rug_says<0x5eba30>}, IC_T(5eecb0),
            {0x5ec260, (void *)&rtg_its<0x5ec260, RUG_WAYS>}, IC_T(5f22f0, U), IC_T(5f2460, U, U), {0xbcc740, (void *)rug_stroke}, {0x5c0720, (void *)rug_turned}, IC_T(5ed900), {0x5ede10, (void *)rug_speed}, {0x5f1fd0, (void *)&rug_says<0x5f1fd0, U, U, U>}, {0x4d1840, (void *)rug_looks},
            {0x5ee150, (void *)&rug_says<0x5ee150, U>}, IC_T(5eed40), IC_T(5edbe0), IC_T(5ee9a0), IC_T(5eebe0), {0x5eddf0, (void *)rug_many}, IC_T(5eeee0)};
        Test t{0x5eef60, rug_boarding, [](void *fn) { return rpw_with_globals(RUG_GLOBALS, [&] { return Result{((U(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)) & 0xff}; }); }};
        t.iterations = 60000;
        h6_with(t, boarding, RUG_GLOBALS);
        quick(t);

        const RprStubs door = {{0xbcdfc0, (void *)rsw_memory}, {0x8d63a0, (void *)rua_terrain}, {0x800860, (void *)rsw_ready}, IC_T(8d41b0, U, U), IC_T(b7a5a0), {0x491140, (void *)&rtb_the<0x491140, RUA_ALL>}, {0xb9aae0, (void *)rua_here}, IC_T(b7aad0, U), {0xb7e8a0, (void *)rua_walk},
            {0xb1f6e0, (void *)rua_faces}, IC_T(b47380, U), {0x73d7f0, (void *)rua_goal}, {0x40f730, (void *)rua_goal_gone}, {0xb448b0, (void *)&rtg_its<0xb448b0, RUA_BONE>}, {0x8bcc90, (void *)rua_square}, {0x494470, (void *)&ic_single<0x494470>}, {0x493200, (void *)rua_open},
            IC_T(b1f040, U, U, U), {0xb169a0, (void *)rua_set}, IC_T(b29720, U, U, U)};
        Test t1{0xb2c680, rua_door, [](void *fn) { return rpw_with_globals(RUA_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), 7), Result{}; }); }};
        t1.iterations = 60000;
        h6_with(t1, door, RUA_GLOBALS);
        quick(t1);
    }
#endif
