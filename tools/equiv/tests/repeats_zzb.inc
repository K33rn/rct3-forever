// Parts where their keys have them, a tree of parts, a turn made, the camera at a car's front (forever/src/rewrite/repeats_zzb.cpp).
#if EQUIV_PART == 1
// what a thing's parts do: up to five parts moved, each with up to four keys for its place and for its turn
static void keys_scene(Rng &r) {
    au_fresh(r, 0x12000);
    enum : U { SKELETON = AU_A, ROOT = AU_B, MOVES = AU_C, USUAL = 0x10800, KEYS = 0x10c00, PARTS = 0x11800 };
    *arena<U>(IC_SELF) = ic_p(SKELETON), *arena<U>(IC_SELF + 4) = ic_p(ROOT), *arena<U>(SKELETON + 8) = ic_p(SKELETON + 0x40), *arena<U>(SKELETON + 0x24) = (U)r.range(0, 5), *arena<U>(SKELETON + 0x2c) = ic_p(SKELETON + 0x60), *arena<U>(SKELETON + 0x30) = ic_p(USUAL);
    *arena<U>(SKELETON + 0x40) = *arena<U>(SKELETON + 0x44) = ic_p(MOVES), *arena<U>(0x60) = (U)r.range(0, 1);
    for (U i = 1; i < 5; i++) *arena<U>(SKELETON + 0x60 + i * 4) = (U)r.range(0, (int)i - 1);
    au_floats(r, ROOT, ROOT + 0x40, 5), au_floats(r, USUAL, USUAL + 5 * 0x40, 5), au_floats(r, PARTS, PARTS + 5 * 0x40, 5);
    *arena<U>(MOVES + 4) = (U)r.range(0, 5), *arena<U>(MOVES + 0xc) = ic_p(MOVES + 0x40);
    *arena<float>(0x64) = r.real(-1, 9), *arena<U>(0x68) = (U)r.range(0, 4), *arena<U>(0x6c) = (U)r.range(0, 5);
    // (its own parts, and the keys each was last between, for one that follows)
    if (r.range(0, 1)) *arena<U>(SKELETON + 0x24) = 5;
    for (U i = 0; i < 5; i++) {
        U *const keys = arena<U>(MOVES + 0x40 + i * 0x14);
        keys[0] = *arena<U>(SKELETON + 0x24) == 5 ? (U)r.range(0, 4) : 0;
        for (U k = 0; k < 2; k++) {
            const U first = KEYS + (i * 2 + k) * 0x40;
            keys[1 + k * 2] = (U)r.range(0, 4), keys[2 + k * 2] = ic_p(first);
            float when = r.real(-1, 3);
            for (U j = 0; j < 4; j++) *arena<float>(first + j * 0x10) = when, when += r.real(0.1f, 3), au_floats(r, first + j * 0x10 + 4, first + j * 0x10 + 0x10, 3);
            if (r.range(0, 5) == 0) *arena<float>(0x64) = *arena<float>(first);
        }
        for (U k = 0; k < 2; k++) *arena<U>(AU_D + k * 0x40 + i * 4) = (U)r.range(0, 3);
    }
}
static void followed_scene(Rng &r) {
    keys_scene(r);
    *arena<U>(IC_SELF + 4) = ic_p(0x11800), *arena<U>(IC_SELF + 0xc) = ic_p(AU_D), *arena<U>(IC_SELF + 0x10) = ic_p(AU_D + 0x40);
}
static void hung_scene(Rng &r) {
    au_fresh(r, 0x11000);
    au_floats(r, AU_A, AU_A + 0x40, 5);
    static const U AT[] = {IC_SELF, 0x10800, 0x10900, 0x10a00, 0x10b00};
    const auto some = [&](U after) { const U one = after + (U)r.range(1, 2); return one < 5 ? ic_p(AT[one]) : 0; };
    for (U i = 0; i < 5; i++) {
        au_floats(r, AT[i], AT[i] + 0xc, 9), au_floats(r, AT[i] + 0x70, AT[i] + 0x7c, 4);
        *arena<U>(AT[i] + 0x5c) = r.range(0, 2) ? some(i) : 0, *arena<U>(AT[i] + 0x60) = r.range(0, 2) ? some(i) : 0;
    }
}
static U __fastcall front_box(U shape, float *low, float *high) {
    dev_note(0x864150, shape);
    for (int i = 0; i < 3; i++) low[i] = rpx_float(), high[i] = dev_next() % 5 ? rpx_float() : low[i];
    if (dev_next() % 9 == 0) for (int i = 0; i < 3; i++) high[i] = low[i];
    return dev_next();
}
static U __thiscall front_bone(U bones, U **name) { dev_note(0xcc8ee0, bones), dev_note(0xcc8ee0, (*name)[3]); return dev_next() % 5 - 1; }
static void front_scene(Rng &r) {
    au_fresh(r, 0x11000);
    enum : U { SHAPE = AU_A, ITS = AU_B, BONES = AU_C, EACH = 0x10800 };
    static const U SHOWN[] = {0x224, 0x20c, 0x1f4};
    for (U i = 0; i < 3; i++) *arena<U>(IC_SELF + SHOWN[i]) = r.range(0, 2) ? ic_p(SHAPE + i * 0x40) : 0, *arena<U>(SHAPE + i * 0x40 + 0x18) = ic_p(SHAPE + 0x100), *arena<U>(SHAPE + 0x100) = ic_p(ITS);
    *arena<U>(ITS) = r.range(0, 2) ? 3 : (U)r.range(0, 5), *arena<U>(ITS + 0x14) = ic_p(BONES), *arena<U>(BONES + 0x10) = ic_p(EACH), *arena<uint8_t>(IC_SELF + 0x1f0) = r.range(0, 3) == 0;
    *arena<float>(IC_SELF + 0x10c) = r.range(0, 2) ? r.real(-4, 4) : 0;
    for (U i = 0; i < 4; i++) {
        const U bone = EACH + i * 0x60;
        *arena<U>(bone) = ic_p(AU_D + i * 0x10), *arena<U>(AU_D + i * 0x10) = 5, *arena<U>(bone + 0x50) = (U)r.range(-1, (int)i - 1), au_floats(r, bone + 0x10, bone + 0x50, 2);
        if (r.range(0, 9) == 0) memset(arena<void>(bone + 0x10), 0, 0x40);
    }
}
#else
    au_tests({
        {0xcc69a0, keys_scene, [](void *fn) { return ((void(__thiscall *)(void *, U, U, U, void *))fn)(AU_SELF, *arena<U>(0x60), *arena<U>(0x64), 0, arena<void>(0x11800)), 0u; }, {}, {}, 30000},
        {0xcc6f00, followed_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *, U, U, U))fn)(AU_SELF, arena<void>(AU_C), *arena<U>(0x64), *arena<U>(0x68), *arena<U>(0x6c)), 0u; }, {}, {}, 30000},
        {0x93cdf0, [](Rng &r) { au_fresh(r), au_floats(r, 0x60, 0x6c, 5); }, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)); }, {}, {}, 5000},
        {0xc21df0, hung_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_A)), 0u; }, {}, {}, 30000},
        {0x485fb0, front_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; },
         {{0xbcdfc0, (void *)h6_alloc}, {0xbcf850, (void *)&dial_text}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xcc8ee0, (void *)&front_bone}, {0x864150, (void *)&front_box},
          AU(466470, AuAny, AuW, AuW, AuW, AuW, AuW), AUF(466660, AuAny, AuW, AuIn<3>, AuIn<3>, AuIn<3>)}, {}, 30000},
    });
#endif
