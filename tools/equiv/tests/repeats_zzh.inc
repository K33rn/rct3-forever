// How a guest feels, the land dug, and a path shown as lines (forever/src/rewrite/repeats_zzh.cpp).
#if EQUIV_PART == 1
struct FeelsOne { U words[5]; };
static U __cdecl feels_none() { dev_note(0x805750, 1); return ic_p(0x1c000 + dev_next() % 3 * 0x40); }
static U *feels_joined(U *ref, U handle) {   // (as the game makes one)
    U *const head = (U *)(uintptr_t)((U *)(uintptr_t)handle)[8];
    ref[0] = 0xf26ae0, ref[1] = handle, ref[4] = (U)(uintptr_t)ref, ref[2] = head[0], ref[3] = (U)(uintptr_t)head, ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)&ref[2], head[0] = (U)(uintptr_t)&ref[2];
    return ref;
}
static U *__fastcall feels_empty(U *ref) { return feels_joined(ref, feels_none()); }
static U *__thiscall feels_of(U *ref, U object) { return feels_joined(ref, nt_handle(object)); }
static void __fastcall feels_message(U name, U none, FeelsOne who) { dev_note(0x620470, name), dev_note(0x620470, none), nt_plain_gone(who.words); }
static void __fastcall feels_named(U name, U none, FeelsOne who, U text) { dev_note(0x6205a0, name), dev_note(0x6205a0, none), nt_plain_gone(who.words), dev_note(0x6205a0, text); }
static U *__thiscall feels_name(U self, U *to) { h6_note<0x7c8700>(self), *to = dev_next(); return to; }
static void feels_scene(Rng &r) {
    au_fresh(r), nt_handles();
    rpq_table(IC_SELF, AU_T, {{0xe0, (void *)rqa_thinks}, AUV(0x140, 7001521, AuAny, AuW, AuW, AuW), AUV(0x16c, 7001522, AuUpTo<3>, AuW)});
    const auto some = [&](U at, int from, int to) { *arena<U>(IC_SELF + at) = (U)r.range(from, to); };
    some(0x190, 6, 9), some(0x40c, 0, 3), some(0x414, r.range(0, 20) ? 0 : -3, 4), some(0x420, 0, 9), some(0x424, 0xe, 0x12), some(0x428, 0xe, 0x12), some(0x42c, -2, 3), some(0x4f8, 0, 3);
    if (r.range(0, 1)) some(0x42c, 0x26, 0x34);
    if (r.range(0, 1)) *arena<U>(IC_SELF + 0x4f8) = *arena<U>(IC_SELF + 0x40c);
    if (r.range(0, 2) == 0) *arena<U>(IC_SELF + 0x414) = 0;
    static const float FEELS[] = {0, 1, 0.1f, 0.2f, 0.5f, 0.9f, 0.3f, 0.85f, 1.1f, -0.1f};
    for (U at : {0x4d8u, 0x4dcu}) *arena<float>(IC_SELF + at) = r.range(0, 1) ? r.real(0, 1) : r.range(0, 40) ? FEELS[r.range(0, 9)] + r.real(-0.01f, 0.01f) : __builtin_nanf("");
}
// ---- the land dug ----
static void __thiscall dug_seen(U grid, uint8_t *a, uint8_t *b, uint8_t *c, uint8_t *d) {
    h6_note<0x8bcff0>(grid);
    for (uint8_t *at : {a, b, c, d}) dev_note(0x8bcff0, *at), *at = (uint8_t)(*at + dev_next() % 2);
}
static void dug_scene(Rng &r) {
    au_fresh(r, 0x11c00);
    const U grid = AU_D, squares = 0x10800, heights = 0x11400;
    *arena<U>(AU_C + 0x2c) = (U)r.range(0, 3), *arena<U>(AU_C + 0x54) = ic_p(grid);
    const float low = (float)r.range(-6, 0);
    *arena<float>(AU_C + 0x84) = low, *arena<float>(AU_C + 0x88) = low + (float)r.range(0, 12);
    rpq_table(grid, AU_T, {AUV(0xc, 7001523, AuAny, AuW, AuB, AuB, AuB, AuB, AuW)});
    const int wide = r.range(1, 6), deep = r.range(1, 6);
    arena<uint8_t>(grid + 4)[0] = (uint8_t)wide, arena<uint8_t>(grid + 4)[1] = (uint8_t)deep, *arena<U>(grid + 0x24) = ic_p(squares);
    const bool is_whole = r.range(0, 1);
    for (U at = squares; at < squares + 36 * 0x18; at += 0x18) {
        for (U k = 0; k < 4; k++) *arena<float>(at + k * 4) = is_whole ? (float)r.range(-4, 6) : r.real(-4, 6);
        *arena<U>(at + 0x14) = r.range(0, 1) ? 0 : ic_p(0x100);
    }
    uint8_t *const part = arena<uint8_t>(IC_SELF + 0x154);
    part[0] = (uint8_t)r.range(0, wide - 1), part[1] = (uint8_t)r.range(0, deep - 1), part[2] = (uint8_t)r.range(part[0], wide - 1), part[3] = (uint8_t)r.range(part[1], deep - 1);
    if (r.range(0, 20) == 0) part[3] = (uint8_t)(part[3] - 1);
    *arena<U>(IC_SELF + 0x158) = ic_p(heights);
    for (U at = heights; at < heights + 0x400; at += 4) *arena<float>(at) = is_whole ? (float)r.range(-4, 6) : r.real(-4, 6);
    *arena<U>(IC_SELF + 0x144) = (U)r.range(0, 3), *arena<U>(IC_SELF + 0x148) = (U)r.range(1, 4), *arena<U>(IC_SELF + 0x150) = (U)r.range(0, r.range(0, 20) ? 8 : 10);
    if (part[3] == 255) part[1] = 1, part[3] = 0;
    *arena<float>(IC_SELF + 0x160) = (float)r.range(-4, 4), *arena<float>(IC_SELF + 0x164) = (float)r.range(-4, 6);
    *arena<float>(0x60) = r.range(0, 6) == 0 ? 0 : is_whole ? (float)r.range(-5, 5) : r.real(-5, 5), *arena<U>(0x64) = (U)r.range(0, 1) * 0x101;
}
// ---- a path shown ----
static U __thiscall shown_place(U path, U along, float *at, float *way, U one, U other) {
    h6_note<0xbcc740>(path, along, one, other), dev_note(0xbcc740, ((U *)at)[3]), dev_note(0xbcc740, ((U *)way)[3]);
    for (int k = 0; k < 3; k++) at[k] = rpx_float(), way[k] = dev_next() % 8 ? rpx_float() : 0;
    if (dev_next() % 30 == 0) way[0] = way[1] = way[2] = 0;
    return dev_next() % 40 ? 1 : 0x100;
}
static void shown_scene(Rng &r) {
    au_fresh(r);
    static const U WAYS[] = {0, 1, 2, 6, 7, 8, 9, 10, 11, 6, 7, 9};
    rpv_global(0x12f54c0) = WAYS[r.range(0, 11)], rpv_global(0x12f54c8) = 0;
    for (U k = 0; k < 3; k++) (float &)rpv_global(0x10ee9b0 + k * 4) = r.real(-90, 90);
    U *const path = arena<U>(AU_A);
    path[0] = (U)r.range(r.range(0, 9) ? 2 : 0, 6), path[1] = ic_p(AU_B), ((float *)path)[3] = r.real(0, 90);
    au_floats(r, AU_B, AU_B + 0x100, 40), au_floats(r, AU_C, AU_C + 0x40, 2);
}
#else
    au_tests({
        {0x7ebd40, feels_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
         {{0x805700, (void *)nt_handle}, {0x805750, (void *)feels_none}, {0x620470, (void *)feels_message}, {0x6205a0, (void *)feels_named}, {0x7c8700, (void *)feels_name}, AU(7e9d20, AuUpTo<4>, AuW),
          AU(49b610, AuUpTo<2>, AuW, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), {0x42e030, (void *)&feels_empty}, {0x40f6e0, (void *)&feels_of}}, {}, 60000},
        {0x8fa0b0, dug_scene, [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, *arena<U>(0x60), *arena<U>(0x64)), 0u; },
         {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), AUF(8fb1f0, AuUpTo<4>, AuB, AuB, AuIn<4>, AuIn<4>), AU(41cd80, AuAny, AuW, AuW), AUF(8fb270, AuAny, AuB, AuB, AuB, AuB), {0x8bcff0, (void *)&dug_seen}}, {}, 40000},
        {0x5d2ab0, shown_scene, [](void *fn) { return ((void(__fastcall *)(void *, void *, U))fn)(arena<void>(AU_A), arena<void>(AU_C), *arena<U>(0x60)), 0u; },
         {AUC(481560, AuAt<AU_D>), AU(481620, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW), {0xbcc740, (void *)&shown_place}}, {0x12f54c0, 0x12f54c8, 0x10ee9b0, 0x10ee9b4, 0x10ee9b8}, 6000},
    });
#endif
