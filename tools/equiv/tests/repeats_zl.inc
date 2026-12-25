// More of sums written out (forever/src/rewrite/repeats_zl.cpp); the stand-ins said by their arguments (au_*) are in repeats_zk.inc.
#if EQUIV_PART == 1
// ---- cameras ----
static void aub_camera(Rng &r, U camera, float most = 3) {
    au_floats(r, camera + 0xe0, camera + 0x160, most), *arena<float>(camera + 0x188) = r.real(0.1f, 6), *arena<U>(camera + 0x1a4) = r.next();
}
static std::vector<U> aub_game_camera() { std::vector<U> all = {0x12f84c8, 0x1400304}; for (U i = 0; i < 32; i++) all.push_back(0x1400240 + i * 4); return all; }
#define AUB_CAMERA AU(cd75c0, AuAny, AuW), AU(c1fc30, AuFirst, AuInOut<16>)
static U __thiscall aub_drawer(U *self) { dev_note(0x699ea0, (U)(uintptr_t)self), rpv_global(0x12f84c8) = dev_next(); return dev_next(); }
// ---- bones ----
static U __thiscall aub_bone(U list, const U *const *name) { h6_note<0xcc8ee0>(list, (*name)[1]); return dev_next() % 9 - 1; }
static void aub_bones(Rng &r) {
    au_fresh(r, 0x10c00);
    *arena<U>(IC_SELF) = ic_p(AU_A), *arena<U>(AU_A + 0x18) = ic_p(AU_A + 0x40), *arena<U>(AU_A + 0x40) = ic_p(AU_B);
    *arena<U>(AU_B) = r.range(0, 9) ? 3 : r.next(), *arena<U>(AU_B + 0x14) = ic_p(AU_C), *arena<U>(AU_C + 0x10) = ic_p(0x10800);
    for (U i = 0; i < 8; i++) {
        const U bone = 0x10800 + i * 0x60, name = AU_D + i * 0x10;
        *arena<U>(bone) = ic_p(name), *arena<U>(name) = (U)r.range(0, 2), au_floats(r, bone + 0x10, bone + 0x50, 2), *arena<int32_t>(bone + 0x50) = r.range(0, 3) ? r.range(-1, (int)i - 1) : -1;
    }
    *arena<U>(0x1d100) = 5;
    *arena<U>(0x60) = r.range(0, 3) ? ic_p(0x80) : 0, *arena<U>(0x80) = 0x65657300 + (r.next() & 0xff), *arena<U>(0x84) = 0;
}
// ---- a part that moves ----
static void aub_part(Rng &r) {
    au_fresh(r, 0x10c00);
    for (U part : {(U)IC_SELF, (U)AU_A, (U)AU_B}) {
        au_floats(r, part + 0x10, part + 0x4c, 5), au_floats(r, part + 0x80, part + 0x180, 5);
        for (U share : {0x130u, 0x170u}) *arena<float>(part + share) = r.range(0, 5) ? r.real(-0.2f, 1.2f) : 1;
        *arena<U>(part + 0x54) = part == IC_SELF ? r.range(0, 9) ? ic_p(AU_A) : 0 : part == AU_A && r.range(0, 1) ? ic_p(AU_B) : 0, *arena<U>(part + 0x64) = ic_p(part == IC_SELF ? 0x10800 : 0x10840);
    }
}
// ---- the lamps ----
static U __thiscall aub_sight(U self, U a, U way, float *at0, float *turn0, U b, float c, U d, float *at1, float *turn1, float *at2, float *turn2) {
    h6_note<0x5da220>(self, a, way, b, *(U *)&c, d);
    for (float *at : {at0, at1, at2}) { dev_note(0x5da220, *(U *)&at[3]); for (U i = 0; i < 3; i++) at[i] = rpx_float(); }
    for (float *turn : {turn0, turn1, turn2}) {
        dev_note(0x5da220, *(U *)&turn[12]);
        for (U i = 0; i < 12; i++) { if (i % 4 != 3) dev_note(0x5da220, *(U *)&turn[i]); if (dev_next() & 1 || i % 4 == 3) turn[i] = rpx_float(); }
    }
    return (dev_next() & ~0xffu) | (dev_next() % 4 != 0);
}
#else
    au_tests({
        {0x93df70, [](Rng &r) {
             au_fresh(r), aub_camera(r, AU_A), au_floats(r, 0x100, 0x140, 3), au_floats(r, 0x60, 0x70, 1.5f);
             *arena<U>(0x50) = (U)r.range(0, 7), *arena<float>(0x54) = r.real(-3, 3);
             if (r.range(0, 1)) for (U c = 0; c < 4; c++) for (U k = 0; k < 4; k++) arena<float>(AU_A + 0x120)[c * 4 + k] = arena<float>(AU_A + 0xe0)[c * 4 + k] = c == k ? 1 : 0;
         }, [](void *fn) {
             return ((void(__stdcall *)(void *, U, float, void *, void *, void *, void *, void *))fn)(arena<void>(0x100), *arena<U>(0x50), *arena<float>(0x54), arena<void>(AU_A), arena<void>(0x60), arena<void>(0x64), arena<void>(0x68), arena<void>(0x6c)), 0u;
         }, {AUB_CAMERA}, {}, 6000},
        {0x449580, [](Rng &r) {
             au_fresh(r), rpv_global(0x12f84c8) = r.range(0, 1) ? r.next() : 0, rpv_global(0x1400304) = r.next();
             for (U i = 0; i < 32; i++) *(float *)(uintptr_t)(0x1400240 + i * 4) = r.real(-3, 3);
         }, [](void *fn) { return ((U(__thiscall *)(void *))fn)(AU_SELF); },
         {AUB_CAMERA, AUC(bcdfd0, AuAny, AuW), AUC(bcdfc0, AuMaybe<AU_C>, AuW), {0x699ea0, (void *)aub_drawer}}, aub_game_camera(), 3000},
        {0x7519b0, [](Rng &r) { au_fresh(r), aub_camera(r, AU_A), rpv_global(0x12f83f0) = ic_p(AU_B), rpv_global(0x1301764) = r.next(), au_floats(r, AU_B + 0x7c, AU_B + 0x8c, 900); },
         [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_A)); },
         {AUB_CAMERA, {0x41cb90, (void *)h9d_picture}, {0x431360, (void *)h9d_picture_missing}, AU(bd1880, AuAny, AuW)}, {0x12f83f0, 0x1301764}, 3000},
        {0x486da0, aub_bones, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)); },
         {{0xbcdfc0, (void *)msg_alloc}, {0xbcf850, (void *)msg_text_c}, {0xbd0490, (void *)nt_empty}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xcc8ee0, (void *)aub_bone}}, {}, 3000},
        {0xc220e0, aub_part, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
         {AUF(c5a1f0, AuFirst, AuOut<3>, AuIn<3>, AuIn<3>, AuW), AU(bee460, AuAny, AuOut<12>, AuIn<3>)}, {}, 4000},
        {0xa7ed40, [](Rng &r) {
             au_fresh(r), rpv_global(0x13cde74) = 1, rsr_ref(r, IC_SELF + 0x44, r.range(0, 5) ? ic_p(AU_A) : 0, 1, AU_D), au_floats(r, AU_C, AU_C + 0x40, 5), *arena<float>(0x60) = r.real(-2, 2);
         }, [](void *fn) { return ((void(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)), 0u; },
         {AU(a7ebe0, AuAt<AU_B>, AuW), AU(bcc740, AuYes, AuW, AuW, AuOut<3>, AuOut<3>, AuW, AuW), AU(bed6e0, AuAny, AuOut<12>, AuIn<3>, AuIn<3>), AU(a7bf80, AuAt<AU_C>, AuW, AuW)}, {0x13cde74}, 3000},
        {0x86d880, [](Rng &r) { au_fresh(r), *arena<U>(IC_SELF + 0x30) = ic_p(AU_A), *arena<uint8_t>(IC_SELF + 0x40) = (uint8_t)(r.range(0, 4) ? r.range(1, 255) : 0), au_floats(r, AU_A + 0x60, AU_A + 0xa0, 5); },
         [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
         {AUF(864150, AuAny, AuW, AuOut<3>, AuOut<3>), AUF(864620, AuAny, AuW, AuOut<3>, AuOut<3>, AuW), AU(48ca20, AuAny, AuW, AuIn<4>, AuIn<4>)}, {}, 3000},
        {0x85d520, [](Rng &r) {
             au_fresh(r);
             for (U a = 0; a < 3; a++) {
                 arena<float>(0x100)[a] = (float)r.range(-4, 0), arena<float>(0x110)[a] = (float)r.range(0, 4), arena<float>(0x120)[a] = r.range(0, 2) ? r.real(-5, 5) : (float)r.range(-4, 4);
                 arena<float>(0x130)[a] = r.range(0, 4) == 0 ? 0 : r.range(0, 1) ? r.real(-2, 2) : arena<float>(0x120)[a] > 0 ? -1.0f : 1.0f;
             }
             if (r.range(0, 9) == 0) arena<float>(0x120)[r.range(0, 2)] = r.real(12000, 20000), arena<float>(0x110)[r.range(0, 2)] = 11000;
         }, [](void *fn) { return ((U(__fastcall *)(void *, void *, void *, void *))fn)(arena<void>(0x100), arena<void>(0x110), arena<void>(0x120), arena<void>(0x130)) & 0xff; }, {}, {}, 20000},
        {0x9ce6d0, [](Rng &r) {
             au_fresh(r);
             const float far_off = r.range(0, 1) ? 60 : 2000.0f;
             au_floats(r, IC_SELF, IC_SELF + 0xc, far_off), au_floats(r, AU_A + 0x100, AU_A + 0x10c, far_off), *arena<float>(AU_A + 0x110) = r.real(0, 9);
             *arena<float>(IC_SELF + 0x10) = r.real(0, 1), au_floats(r, AU_A + 0x130, AU_A + 0x138, 60), au_floats(r, AU_A + 0xe0, AU_A + 0x100, 50);
             for (U p = 0; p < 6; p++) { au_floats(r, IC_SELF + 0x20 + p * 0x10, IC_SELF + 0x2c + p * 0x10, 1); arena<float>(IC_SELF + 0x2c + p * 0x10)[0] = r.range(0, 9) ? r.real(-130, 10) : 0; }
             if (r.range(0, 3) == 0) arena<float>(IC_SELF + 0x20)[r.range(0, 23)] = 0;
             if (r.range(0, 9) == 0) {   // (only just next to it, or not)
                 for (U a = 0; a < 3; a++) arena<float>(IC_SELF)[a] = arena<float>(AU_A + 0x100)[a] = 0;
                 arena<float>(IC_SELF)[r.range(0, 2)] = 625 + (float)r.range(-1, 1) / 2, *arena<float>(AU_A + 0x110) = 0;
             }
         }, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_A)) & 0xff; }, {}, {}, 20000},
        {0x8df1c0, [](Rng &r) {
             au_fresh(r), *arena<U>(AU_A + 0xe8) = ic_p(0x10800), *arena<U>(AU_A + 0xec) = (U)r.range(0, 14), au_floats(r, 0x100, 0x120, 3);
             *arena<float>(0x108) = r.real(0, 0.6f), *arena<float>(0x10c) = r.real(0, 0.6f);
         }, [](void *fn) { return ((void(__stdcall *)(void *, void *))fn)(arena<void>(AU_A), arena<void>(0x100)), 0u; }, {}, {}, 3000},
        {0xccfab0, [](Rng &r) { au_fresh(r), au_floats(r, 0x100, 0x120, 3), *arena<U>(0x60) = (U)r.range(-1, 9), *arena<float>(0x64) = r.real(-0.2f, 1.2f); },
         [](void *fn) {
             return ((U(__fastcall *)(U, void *, float, void *, void *, void *, void *))fn)(*arena<U>(0x60), arena<void>(0x100), *arena<float>(0x64), arena<void>(0x110), arena<void>(0x200), arena<void>(0x240), arena<void>(0x300));
         }, {}, {}, 3000},
        {0xa87e00, [](Rng &r) { au_fresh(r), rpv_global(0x130abd8) = ic_p(AU_B), *arena<U>(0x60) = (U)r.range(0, 11), *arena<U>(0x64) = r.range(0, 9) ? (U)r.range(0, 13) : r.next(), *arena<U>(0x68) = r.next(); },
         [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2]); }, {AU(7fa730, AuMaybe<AU_A>, AuW, AuW)}, {0x130abd8}, 4000},
        {0x515890, [](Rng &r) {
             au_fresh(r), rpv_global(0x12f537c) = 1, rsr_ref(r, IC_SELF + 0x16c, r.range(0, 5) ? ic_p(AU_A) : 0, 1, AU_D);
             *arena<uint8_t>(IC_SELF + 0x180) = (uint8_t)(r.range(0, 1) * r.range(1, 255)), *arena<uint8_t>(IC_SELF + 0x250) = (uint8_t)(r.range(0, 9) ? r.range(1, 255) : 0);
         }, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; },
         {AUC(4e4670, AuMaybe<AU_B>), AU(4e4a00, AuFloat, AuW, AuW), AU(564420, AuAt<AU_C>, AuW), AU(512080, AuAny, AuW), {0x5da220, (void *)aub_sight}, AUC(481560, AuAt<AU_A>), AU(481ef0, AuAny, AuW, AuIn<3>, AuIn<12>, AuW)}, {0x12f537c}, 3000},
    });
#endif
