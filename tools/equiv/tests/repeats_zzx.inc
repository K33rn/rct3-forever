// Squares drawn all at once, and the model for a thing's distance (forever/src/rewrite/repeats_zzx.cpp).
#if EQUIV_PART == 1
enum : U { SQUARE_TABLES = 0x12800, SQUARE_ALL = 0x12000, SQUARE_LIST = 0x100, MODEL_ALL = 0x12000, MODEL_THING = 0x11000, MODEL_LEVELS = 0x11200, MODEL_SIDES = 0x11300 };
static void squares_all_scene(Rng &r) {
    au_fresh(r, 0x18000);
    rpv_global(0x13d0db8) = ic_p(AU_D), rpv_global(0x12f018c) = ic_p(0x200), *arena<U>(0x224) = ic_p(0x240), *arena<uint8_t>(0x241) = (uint8_t)(r.range(0, 1) ? r.next() : 0);
    rpq_table(AU_D, SQUARE_TABLES, {AUV(0xa4, 70016f0, AuAny, AuW, AuW, AuW), AUV(0x44, 70016f1, AuAny, AuW, AuW)});
    rpq_table(AU_A, SQUARE_TABLES + 0x100, {AUV(0, 70016f2, AuAny, AuW, AuW), {8, (void *)&au_this<0x70016f3, AuMaybe<0x14000>, AuW, AuW, AuW, AuW>}, AUV(0xc, 70016f4, AuAny, AuW)});
    rpq_table(AU_B, SQUARE_TABLES + 0x140, {AUV(0, 70016f5, AuAny, AuW, AuW), {8, (void *)&au_this<0x70016f6, AuMaybe<0x16000>, AuW, AuW, AuW, AuW>}, AUV(0xc, 70016f7, AuAny, AuW)});
    rpq_table(AU_C, SQUARE_TABLES + 0x180, {AUV(4, 70016f8, AuAny, AuW)});
    for (U it : {(U)AU_A, (U)AU_B, (U)AU_C}) *arena<uint16_t>(it + 4) = (uint16_t)r.range(1, 3);
    for (U k = 0; k < 5; k++) {
        const U it = SQUARE_ALL + k * 0x80;
        *arena<U>(SQUARE_LIST + k * 4) = ic_p(it);
        au_floats(r, it + 0x20, it + 0x2c, 500), au_floats(r, it + 0x30, it + 0x40, 5), au_floats(r, it + 0x40, it + 0x50, 1), au_floats(r, it + 0x60, it + 0x6c, 1);
        if (!r.range(0, 5)) for (int i = 0; i < 3; i++) *arena<U>(it + 0x60 + i * 4) = 0;
        if (!r.range(0, 5)) *arena<U>(it + 0x60 + (U)r.range(0, 2) * 4) = 0;
    }
    *arena<U>(0x120) = (U)r.range(-1, 5);
    au_floats(r, IC_SELF + 0x10, IC_SELF + 0x50, 1);
    if (!r.range(0, 7)) for (U k = 0; k < 3; k++) for (U at : {0x10u, 0x20u}) ic_self(at + k * 4) = k == 1 ? 0x3f800000 : 0;
}
static void squares_timed_scene(Rng &r) {
    squares_all_scene(r);
    for (U one : {0x133e258u, 0x133f000u, 0x133def0u, 0x133e930u, 0x133ec98u, 0x133d4b0u, 0x133db80u, 0x133e5c8u}) {
        for (U at : {8u, 0xcu, 0x330u, 0x334u, 0x350u, 0x354u}) rpv_global(one + at) = r.next();
        rpv_global(one + 0x328) = 0;
    }
}
template <U AT> static U __fastcall model_listed(U model, U which, U thing, U last, U detail, U *skinned, U *many_skinned, U *others, U *many_others) {
    dev_note(AT, model), dev_note(which, thing), dev_note(last, detail), dev_note(*many_skinned, *many_others);
    U a = dev_next() % 4, b = dev_next() % 4;
    for (U k = 0; k < a; k++) skinned[k] = dev_next();
    for (U k = 0; k < b; k++) others[k] = dev_next();
    return *many_skinned += a, *many_others += b, dev_next();
}
static U __fastcall model_listed_faded(U model, U which, U thing, U last, U much, U detail, U *skinned, U *many_skinned) {
    dev_note(0x8a2660, model), dev_note(which, thing), dev_note(last, detail), dev_note(much, *many_skinned);
    U a = dev_next() % 4;
    for (U k = 0; k < a; k++) skinned[k] = dev_next();
    return *many_skinned += a, dev_next();
}
static U __thiscall model_box(U place, float *low, float *high) {
    if ((uint8_t *)low >= arena<uint8_t>(0) && (uint8_t *)low < arena<uint8_t>(0x20000)) return h6_note<0x865410>(place, (U)(uintptr_t)low, (U)(uintptr_t)high), dev_next();
    dev_note(0x865410, place), dev_note(h6_v(low[3]), h6_v(high[3]));
    for (int k = 0; k < 3; k++) low[k] = rpx_float() / 20, high[k] = low[k] + (dev_next() % 8) * 0.71f;
    return dev_next();
}
static U __thiscall model_room(U store, U one, U skin, U many) {
    h6_note<0x853780>(store, one, skin, many);
    const U it = 0x14000 + (dev_next() % 8) * 0x100;
    *arena<U>(it + 0x20) = ic_p(it + 0x40);
    return ic_p(it);
}
static void models_scene(Rng &r) {
    au_fresh(r, 0x18000);
    const U kind = r.range(0, 2) ? 1 + (U)r.range(0, 1) * 2 : 40;
    rpv_global(0x10f07b8) = r.range(0, 5) ? ~0u : r.next(), rpv_global(0x10f07bc) = r.range(0, 5) ? ~0u : r.next();
    for (U k : {1u, 3u, 40u}) (float &)rpv_global(0x10f07c0 + k * 4) = r.real(0.5f, 2), (float &)rpv_global(0x10f087c + k * 4) = r.real(0.5f, 2);
    (float &)rpv_global(0x10f0938) = r.real(0.5f, 1.5f), (float &)rpv_global(0x10f093c) = r.real(0.5f, 1.5f);
    rpv_global(0x10f0a64) = r.range(0, 1) ? r.next() : r.next() & ~0xffu, rpv_global(0x130bbf8) = r.next();
    for (U at : {0x1310fe0u, 0x1311070u}) for (U k = 0; k < 0x84; k += 4) rpv_global(at + k) = r.next();
    const int many = r.range(1, 5);
    const U thing = MODEL_THING;
    *arena<U>(thing + 0xc) = ic_p(MODEL_LEVELS), *arena<U>(thing + 0x28) = kind, *arena<U>(MODEL_LEVELS + 0x14) = (U)many, *arena<U>(MODEL_LEVELS + 0x18) = ic_p(MODEL_LEVELS + 0x40);
    float reach = 0;
    for (int k = 0; k < many; k++) {
        const U it = MODEL_ALL + (U)k * 0x80;
        *arena<U>(MODEL_LEVELS + 0x40 + (U)k * 4) = ic_p(it), *arena<U>(it) = (U)r.range(0, 3), *arena<float>(it + 0x38) = reach += r.real(5, 60);
    }
    au_floats(r, thing + 0x60, thing + 0x6c, 60), au_floats(r, 0x100, 0x10c, 60), *arena<float>(0x110) = r.range(0, 3) ? r.real(0, 250) : r.real(-9, 0);
    if (r.range(0, 1)) {   // (just at an end)
        const U one = MODEL_ALL + (U)r.range(0, many - 1) * 0x80;
        *arena<float>(0x110) = *arena<float>(one + 0x38) * *(float *)&rpv_global(0x10f0938) * *(float *)&rpv_global(0x10f07c0 + kind * 4) * r.real(0.93f, 1.05f);
    }
    for (U k = 0; k < 6; k++) {
        const U it = MODEL_SIDES + k * 0x20;
        au_floats(r, it + 0x10, it + 0x1c, 1), *arena<float>(it + 0x20) = r.range(0, 3) ? r.real(-12, 3) + 8 * (float)(r.range(0, 9) != 0) : r.real(-9, 9);
    }
}
#define SQUARE_CALL [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(SQUARE_LIST), *arena<U>(0x120)), (U)0; }
#define SQUARE_STUBS AUF(bec340, AuAt<AU_A>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_B>, AuW, AuW), AUF(be8fe0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)
#define MODEL_CALL [](void *fn) { return ((void(__stdcall *)(void *, void *, float, void *))fn)(arena<void>(MODEL_THING), arena<void>(0x100), *arena<float>(0x110), arena<void>(MODEL_SIDES)), (U)0; }
#define MODEL_STUBS {0x8a12e0, (void *)&model_listed<0x8a12e0>}, {0x8a2660, (void *)&model_listed_faded}, {0x865410, (void *)&model_box}, {0x853780, (void *)&model_room}, AUF(8a08e0, AuAny, AuIn<3>, AuW), AUF(8a0b90, AuAny, AuW, AuW, AuW), AUF(8a1de0, AuAny, AuW, AuW, AuW, AuW)
#else
    au_tests({
        {0x9742b0, squares_all_scene, SQUARE_CALL, {SQUARE_STUBS}, {0x13d0db8, 0x12f018c}, 6000},
        {0x9757d0, squares_timed_scene, SQUARE_CALL, {SQUARE_STUBS, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x4363d0, (void *)&rpw_ticks}}, {0x13d0db8, 0x12f018c, 0x12f0058, 0x133e260, 0x133e264, 0x133e580, 0x133e588, 0x133e58c, 0x133e5a8, 0x133e5ac, 0x133f008, 0x133f00c, 0x133f328, 0x133f330, 0x133f334, 0x133f350, 0x133f354, 0x133def8, 0x133defc, 0x133e218, 0x133e220, 0x133e224, 0x133e240, 0x133e244, 0x133e938, 0x133e93c, 0x133ec58, 0x133ec60, 0x133ec64, 0x133ec80, 0x133ec84, 0x133eca0, 0x133eca4, 0x133efc0, 0x133efc8, 0x133efcc, 0x133efe8, 0x133efec, 0x133d4b8, 0x133d4bc, 0x133d7d8, 0x133d7e0, 0x133d7e4, 0x133d800, 0x133d804, 0x133db88, 0x133db8c, 0x133dea8, 0x133deb0, 0x133deb4, 0x133ded0, 0x133ded4, 0x133e5d0, 0x133e5d4, 0x133e8f0, 0x133e8f8, 0x133e8fc, 0x133e918, 0x133e91c}, 6000},
        {0x88e200, models_scene, MODEL_CALL, {MODEL_STUBS}, {0x10f07b8, 0x10f07bc, 0x10f0938, 0x10f093c, 0x10f0a64, 0x130bbf8, 0x10f07c4, 0x10f0880, 0x10f07cc, 0x10f0888, 0x10f0860, 0x10f091c, 0x1310fe0, 0x1310fe4, 0x1310fe8, 0x1310fec, 0x1310ff0, 0x1310ff4, 0x1310ff8, 0x1310ffc, 0x1311000, 0x1311004, 0x1311008, 0x131100c, 0x1311010, 0x1311014, 0x1311018, 0x131101c, 0x1311020, 0x1311024, 0x1311028, 0x131102c, 0x1311030, 0x1311034, 0x1311038, 0x131103c, 0x1311040, 0x1311044, 0x1311048, 0x131104c, 0x1311050, 0x1311054, 0x1311058, 0x131105c, 0x1311060, 0x1311070, 0x1311074, 0x1311078, 0x131107c, 0x1311080, 0x1311084, 0x1311088, 0x131108c, 0x1311090, 0x1311094, 0x1311098, 0x131109c, 0x13110a0, 0x13110a4, 0x13110a8, 0x13110ac, 0x13110b0, 0x13110b4, 0x13110b8, 0x13110bc, 0x13110c0, 0x13110c4, 0x13110c8, 0x13110cc, 0x13110d0, 0x13110d4, 0x13110d8, 0x13110dc, 0x13110e0, 0x13110e4, 0x13110e8, 0x13110ec, 0x13110f0}, 12000},
        {0x88e7b0, models_scene, MODEL_CALL, {MODEL_STUBS}, {0x10f07b8, 0x10f07bc, 0x10f0938, 0x10f093c, 0x10f0a64, 0x130bbf8, 0x10f07c4, 0x10f0880, 0x10f07cc, 0x10f0888, 0x10f0860, 0x10f091c, 0x1311070, 0x1311074, 0x1311078, 0x131107c, 0x1311080, 0x1311084, 0x1311088, 0x131108c, 0x1311090, 0x1311094, 0x1311098, 0x131109c, 0x13110a0, 0x13110a4, 0x13110a8, 0x13110ac, 0x13110b0, 0x13110b4, 0x13110b8, 0x13110bc, 0x13110c0, 0x13110c4, 0x13110c8, 0x13110cc, 0x13110d0, 0x13110d4, 0x13110d8, 0x13110dc, 0x13110e0, 0x13110e4, 0x13110e8, 0x13110ec, 0x13110f0, 0x1310fe0, 0x1310fe4, 0x1310fe8, 0x1310fec, 0x1310ff0, 0x1310ff4, 0x1310ff8, 0x1310ffc, 0x1311000, 0x1311004, 0x1311008, 0x131100c, 0x1311010, 0x1311014, 0x1311018, 0x131101c, 0x1311020, 0x1311024, 0x1311028, 0x131102c, 0x1311030, 0x1311034, 0x1311038, 0x131103c, 0x1311040, 0x1311044, 0x1311048, 0x131104c, 0x1311050, 0x1311054, 0x1311058, 0x131105c, 0x1311060}, 12000},
    });
#endif
