// Clouds' shadows, the water's light, a field of squares and what is round it (forever/src/rewrite/repeats_zz.cpp).
#if EQUIV_PART == 1
#define DRAWN_COUNTED AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)
#define DRAWN_PLACED {0x4377e0, (void *)&sky_told}, AUF(4668d0, AuAny, AuOut<16>, AuW, AuIn<2>)
#define DRAWN_REST AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX, AuX
enum : U { DRAWN_ON = 0x10800, DRAWN_LIGHT = 0x10900, DRAWN_PARK = 0x11000, DRAWN_TOLD = 0x11600, DRAWN_LOOK = 0x10a00, DRAWN_SHOWN = 0x10b00 };
struct SkyFog { template <U AT> static void in(U v) { for (U i = 0; i < 16; i++) dev_note(AT, ((U *)(uintptr_t)v)[i] & (i == 1 ? 0xffff : ~0u)); } };   // (two of its bytes are never copied)
static void __thiscall sky_told(U it, U what, const U *to) {
    h6_note<0x4377e0>(it, what & 0xffff), dev_note(0x4377e0, to[0]);
    if ((what & 0xff) == 0x1c) rpx_words<0x4377e0, 16>(to);
}
static void __thiscall sky_turned(float *turn, const U *angles) {
    for (U i = 0; i < 3; i++) dev_note(0xbee460, angles[i]);
    for (U i = 0; i < 12; i++) if (i % 4 != 3) turn[i] = rpx_float();
}
static float *__thiscall sky_colour(U, float *to, const U *from) {
    for (U i = 0; i < 4; i++) dev_note(0x9fbd30, from[i]), to[i] = (float)(dev_next() % 1300) / 1000;
    return to;
}
static void __thiscall sky_seen(U self, const U *from, const U *to, const U *step, float *least, float *most) {
    h6_note<0x7001308>(self);
    for (U i = 0; i < 3; i++) dev_note(0x7001308, from[i]), dev_note(0x7001308, to[i]), dev_note(0x7001308, step[i]);
    dev_note(0x7001308, *(U *)least), dev_note(0x7001308, *(U *)most);
    *least = (float)(dev_next() % 13) / 4, *most = (float)(dev_next() % 21) / 4 - 0.5f;
}
static std::vector<U> sky_globals(std::vector<U> more) { for (U it : aua_camera_globals()) more.push_back(it); for (U it : {0x1103b6cu, 0x13d29c0u, 0x13d29c4u, 0x13d29c8u, 0x12f018cu, 0x13d0e34u}) more.push_back(it); return more; }
static void sky_scene(Rng &r) {
    au_fresh(r, 0x12000), aua_camera(r);
    rpq_table(DRAWN_ON, AU_T, {AUV(0x90, 7001300, AuAny, AuW, AuOutW<16>), AUV(0x50, 7001301, AuAny, AuW), AUV(0x94, 7001302, AuAny, AuW, SkyFog), AUV(0x34, 7001303, AuAny, AuW), AUV(0xb8, 7001304, AuAny, AuW, AuW, AuIn<16>),
                               AUV(0xb0, 7001305, AuAny, AuW, AuW, AuW), AUV(0x88, 7001306, AuAny, AuW, AuW, AuIn<32>), AUV(0x8c, 7001307, AuAny, AuW, AuW, AuW), AUV(0xb4, 7001309, AuAt<DRAWN_LIGHT>, AuW, AuW), AUV(0xac, 700130a, AuAny, AuW, AuW, AuW),
                               AUV(0x44, 700130b, AuAny, AuW, AuW), AUV(0xa4, 700130c, AuAny, AuW, AuW, AuW)});
    rpv_global(0x13d0db8) = ic_p(DRAWN_ON), rpv_global(0x1103c58) = ic_p(DRAWN_TOLD), rpv_global(0x1103b6c) = ic_p(DRAWN_PARK), rpv_global(0x12f018c) = ic_p(DRAWN_SHOWN), rpv_global(0x13d0e34) = r.next(), rpv_global(0x1400304) = r.next();
    au_floats(r, DRAWN_LIGHT, DRAWN_LIGHT + 0x40, 3), au_floats(r, DRAWN_PARK + 0x110, DRAWN_PARK + 0x400, 2), au_floats(r, DRAWN_LOOK, DRAWN_LOOK + 0x40, 9);
    for (U i = 0; i < 3; i++) *(float *)(uintptr_t)(0x13d29c0 + i * 4) = r.real(-2, 2);
    *arena<float>(AU_B + 4) = r.real(0, 9), *arena<uint8_t>(DRAWN_SHOWN + 0xb0) = r.range(0, 1), *arena<U>(AU_C + 0x54) = ic_p(DRAWN_LOOK);
    *arena<U>(IC_SELF + 0x164) = (U)r.range(-1, 4), *arena<float>(IC_SELF + 0x74) = r.real(0, 2), rpv_global(0x10edb90) = r.range(0, 1) ? r.next() : 0;
    if (r.range(0, 9) == 0) *arena<U>(IC_SELF + 0x68) = *arena<U>(IC_SELF + 0x74);
}
static void water_scene(Rng &r) {
    sky_scene(r);
    rpv_global(0x133a27c) = (U)r.range(0, 2), rpv_global(0x133a278) = (U)r.range(0, 2);
    *arena<U>(IC_SELF + 0xf4) = ic_p(AU_A), *arena<U>(IC_SELF + 0xc8) = ic_p(AU_A + 0x80);
    for (U i = 0; i < 6; i++) {
        const U clip = (i < 3 ? AU_A : AU_A + 0x80) + i % 3 * 0x1c, its = AU_B + i * 0x40;
        *arena<U>(clip + 8) = ic_p(its), *arena<uint16_t>(its + 0x30) = (uint16_t)r.range(1, 3), *arena<U>(its + 0x34) = ic_p(its), *arena<U>(its) = ic_p(its + 4), *arena<U>(its + 4) = ic_p(its + 8);
    }
}
static void sheet_of(Rng &r, U at) {
    *arena<uint8_t>(at + 4) = (uint8_t)r.range(1, 9), *arena<uint8_t>(at + 5) = (uint8_t)r.range(1, 9), au_floats(r, at + 0xc, at + 0x14, 90), *arena<float>(at + 0x14) = r.real(0.5f, 9), *arena<float>(at + 0x18) = r.real(0.5f, 9);
}
static void squares_scene(Rng &r) {
    sky_scene(r), sheet_of(r, IC_SELF);
    if (r.range(0, 1)) *arena<uint8_t>(IC_SELF + 4) = (uint8_t)r.range(60, 250), *arena<uint8_t>(IC_SELF + 5) = (uint8_t)r.range(60, 250);
    rpq_table(AU_A, AU_T + 0x100, {{0x20, (void *)&sky_seen}, AUV(0x24, 700130d, AuYes, AuW, AuIn<3>, AuIn<3>)}), rpv_global(0x1400160) = *arena<U>(AU_A);
    *arena<uint8_t>(IC_SELF + 0x3c) = 6, *arena<uint8_t>(IC_SELF + 0x3d) = (uint8_t)r.range(1, 6), *arena<U>(IC_SELF + 0x40) = ic_p(0x11800), *arena<U>(IC_SELF + 0x60) = ic_p(AU_B), *arena<U>(IC_SELF + 0x64) = ic_p(AU_B + 0x40);
    au_floats(r, IC_SELF + 0x68, IC_SELF + 0x70, 9), au_floats(r, AU_B, AU_B + 0x80, 9), *arena<float>(IC_SELF + 0x88) = r.real(-2, 2), *arena<float>(IC_SELF + 0xe0) = r.real(-7, 7), *arena<uint8_t>(IC_SELF + 0xe4) = (uint8_t)r.range(0, 1);
    if (r.range(0, 1)) *arena<float>(IC_SELF + 0x14) = *arena<float>(IC_SELF + 0x18) = 1 / 32.0f;   // (as wide as they are here)
    for (U i = 0; i < 40; i++) au_floats(r, 0x11804 + i * 0x34, 0x1180c + i * 0x34, 9);
    for (U i = 0; i < 36; i++) for (U k : {0x20u, 0x21u, 0x30u}) *arena<uint8_t>(0x11800 + i * 0x34 + k) = r.range(0, 3) != 0;
    rpv_global(0x10edae8) = r.range(0, 9) == 0, rpv_global(0x1106dc1) = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu, *arena<U>(DRAWN_LOOK + 0x178) = r.range(0, 1) ? ic_p(AU_D) : 0;
}
static void around_scene(Rng &r) {
    squares_scene(r), sheet_of(r, AU_C);
    rpq_table(AU_C, AU_T + 0x180, {{0x3c, (void *)&au_this<0x700130e, AuAny, AuW, AuOut<1>, AuOut<1>>}}), rpq_table(AU_A, AU_T + 0x100, {AUV(0x24, 700130f, AuNo, AuW, AuIn<3>, AuIn<3>)});
    *arena<U>(IC_SELF) = ic_p(AU_C), *arena<U>(IC_SELF + 0x28) = ic_p(AU_B), rpv_global(0x1311620) = (U)r.range(-1, 6), rpv_global(0x131161c) = ic_p(AU_B + 0x40);
    for (U i = 0; i < 6; i++) if (r.range(0, 2) == 0) *arena<U>(AU_B + i * 4) = 0;
}
#else
    {
        const auto drawn = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        au_tests({
            {0x9fba50, sky_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(DRAWN_LOOK)), 0u; }, {AUF(4548d0, AuAny, AuOut<32>, AuX)}, {0x13d0db8, 0x10edb90}, 5000},
            {0x94a340, sky_scene, drawn, {AU(949210, AuMaybe<AU_B>, AuW, AuW), AUF(912a30, AuAny, AuOut<4>, AuX), AU(912c20, AuAny, AuW, AuOut<1>, AuOut<1>, AuOut<1>), AU(9473a0, AuAny, AuX, AuIn<4>, AuIn<4>, AuIn<3>, DRAWN_REST), AU(912c80, AuAny, AuW, AuW)},
             sky_globals({}), 20000},
            {0x94b170, sky_scene, drawn, {DRAWN_PLACED, {0xcd75c0, (void *)rus_made}, AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), {0xbee460, (void *)&sky_turned}, AUC(425920, AuAny), AU(9fba50, AuAny, AuW, AuIn<4>), AU(94a340, AuAny, AuW)}, sky_globals({}), 20000},
            {0x9437b0, water_scene, drawn, {DRAWN_PLACED, AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), {0xbee460, (void *)&sky_turned}, AUC(425920, AuAny), {0x9fbd30, (void *)&sky_colour}}, sky_globals({0x133a27c, 0x133a278}), 20000},
            {0x8beef0, squares_scene, [](void *fn) {
                 memset(arena<void>(0x60), 0x3c, 0x60);
                 return ((void(__thiscall *)(void *, void *, void *, void *, void *, void *))fn)(AU_SELF, arena<void>(AU_A), arena<void>(0x60), arena<void>(0x64), arena<void>(0x68), arena<void>(0x90)), 0u; }, {}, {0x1400160}, 30000},
            {0x8c49d0, squares_scene, drawn, {DRAWN_PLACED}, {0x1103c58}, 5000},
            {0x8ca830, squares_scene, drawn, {DRAWN_PLACED, DRAWN_COUNTED, AU(cd69c0, AuAny, AuW), {0x8beef0, (void *)&field_seen}, AUF(c1fc30, AuAny, AuInOut<16>, AuX), AU(8c49d0, AuAny, AuW), AUC(8ea330, AuAt<DRAWN_LOOK>), AU(8e6880, AuAny, AuW, AuOutW<1>),
              AU(8c8a70, AuAny, AuX, AuIn<1>, AuIn<1>, DRAWN_REST, AuX), AU(8534a0, AuAny, AuX, AuIn<1>, DRAWN_REST, AuX, AuX)}, sky_globals({0x10edae8, 0x1106dc1}), 20000},
            {0x8f7c00, around_scene, drawn, {DRAWN_PLACED, DRAWN_COUNTED, AU(cd69c0, AuAny, AuW), AUF(c1fc30, AuAny, AuInOut<16>, AuX), AU(8f7750, AuAny, AuX, AuIn<1>, DRAWN_REST, AuX, AuX)}, sky_globals({0x1400160, 0x1311620, 0x131161c}), 20000},
        });
    }
#endif
