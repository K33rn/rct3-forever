// Programs run, and how open a ride is on each side (forever/src/rewrite/repeats_zzi.cpp).
#if EQUIV_PART == 1
// ---- programs: made by chance, so that the stack is never short of what a word takes ----
enum : U { RUN_CODE = 0x11000, RUN_STACK = 0x10a00, RUN_BANKS = 0x10800 };
static U __thiscall run_point(U self, float *to, U what, const U *given) {
    h6_note<0x7001531>(self, what), dev_note(0x7001531, ((U *)to)[3]), rpx_words<0x7001532, 3>(given), rpx_words<0x7001533, 2>((const void *)(uintptr_t)given[1]);
    for (int k = 0; k < 3; k++) to[k] = rpx_float();
    return dev_next();
}
static float __thiscall run_number(U self, U what, const U *given) {
    h6_note<0x7001534>(self, what), rpx_words<0x7001535, 3>(given), rpx_words<0x7001536, 1>((const void *)(uintptr_t)given[1]);
    return rpx_float();
}
static void run_scene(Rng &r) {
    au_fresh(r, 0x12000);
    rpq_table(IC_SELF, AU_T, {AUV(8, 7001530, AuAny, AuW, AuW, AuW), {0xc, (void *)&run_point}, {0x10, (void *)&run_number}});
    const U banks[2] = {AU_A, RUN_BANKS};
    for (U i = 0; i < 2; i++) *arena<U>(0x100 + i * 4) = ic_p(banks[i]), au_floats(r, banks[i], banks[i] + 0x100, 3);
    ic_self(4) = ic_p(0x100), ic_self(8) = r.range(0, 60) ? ic_p(0x120) : 0, *arena<U>(0x128) = ic_p(RUN_CODE), ic_self(0x24) = r.range(0, 2) ? 0 : ic_p(0x140), *arena<U>(0x148) = ic_p(AU_C), ic_self(0x28) = ic_p(RUN_STACK);
    au_floats(r, RUN_STACK - 0x40, RUN_STACK + 0x200, 3);
    U *code = arena<U>(RUN_CODE), *const end = arena<U>(RUN_CODE + 0xe00);
    int held = 0;
    const auto place = [&](int size) { return (U)r.range(0, 1) << 16 | (U)r.range(0, 64 - size); };
    const auto number = [&] { const float v = r.real(-2, 2); U w; memcpy(&w, &v, 4); return w; };
    const auto put = [&](int word) { *code++ = (U)word | r.next() << 19; };
    for (int left = r.range(1, 14); left && code < end - 0x60; left--) {
        while (held < 6) {   // (enough on it for anything)
            if (r.range(0, 1)) put(7), *code++ = number(), held++;
            else if (r.range(0, 1)) put(11), *code++ = place(1), held++;
            else put(13), *code++ = place(3), held += 3;
        }
        static const uint8_t WORDS[] = {0, 2, 3, 4, 7, 10, 11, 13, 14, 20, 24, 27, 28, 30, 33, 34, 38, 46, 55, 81, 88, 89, 90, 91, 92, 93, 95, 98, 98, 100, 100, 100, 101, 101, 102, 102, 103, 103, 104, 104, 1, 105};
        const int word = WORDS[r.range(0, 41)], many = r.range(0, 4);
        if (word >= 101 && word <= 104) {
            put(word);
            while ((U)(uintptr_t)code & 15) *code++ = r.next();
            for (int k = 0; k < 3; k++) *code++ = number();
            *code++ = place(3);
            for (int k = 0; k <= word - 101; k++) *code++ = place(16), *code++ = number();
            code--;   // (the last has no weight of its own)
            continue;
        }
        if (word == 100) *code++ = 100 | r.next() << 19 | (U)r.range(0, 7) << 16;
        else put(word);
        switch (word) {
        case 0: *code++ = place(1), held--; break;
        case 2: *code++ = place(3), held -= 3; break;
        case 3: *code++ = (U)many, *code++ = place(4), held -= many; break;
        case 4: *code++ = 2, held--, *code++ = 89 | 0x100, *code++ = 89 | 0x200; break;
        case 7: *code++ = number(), held++; break;
        case 10: *code++ = (U)many, held += many; for (int k = 0; k < many; k++) *code++ = number(); break;
        case 11: *code++ = place(1), held++; break;
        case 13: *code++ = place(3), held += 3; break;
        case 14: *code++ = (U)many, *code++ = place(4), held += many; break;
        case 20: held++; break;
        case 24: *code++ = (U)r.range(1, 5); break;
        case 27: case 30: case 33: case 34: case 38: case 46: case 55: held--; break;
        case 28: held -= 3; break;
        case 92: *code++ = (U)many + 1, *code++ = r.next(), held -= many; break;
        case 93: *code++ = (U)many, *code++ = r.next(), *code++ = r.range(0, 3) ? place(3) : ~0u, *code++ = r.range(0, 3) ? place(3) : ~0u, held -= many; break;
        case 95: *code++ = r.next(), *code++ = place(16); break;
        case 98: *code++ = place(16); for (int k = 0; k < 12; k++) *code++ = number(); for (int k = 0; k < 3; k++) *code++ = place(3); break;
        case 100: held -= __builtin_popcount(code[-1] >> 16 & 7), *code++ = place(16); for (int k = 0; k < 13; k++) *code++ = k == 3 ? place(3) : number(); *code++ = place(16); break;
        }
    }
    put(6);
}
// ---- open sides ----
static U __thiscall sides_at(U grid, U x, U z, uint8_t *column, uint8_t *row) { h6_note<0x8bcc90>(grid, x, z), *column = arena<uint8_t>(0x70)[0], *row = arena<uint8_t>(0x70)[1]; return dev_next(); }
static void sides_scene(Rng &r) {
    au_fresh(r);
    const int wide = r.range(3, 9), deep = r.range(3, 9);
    arena<uint8_t>(0x70)[0] = (uint8_t)r.range(0, wide - 1), arena<uint8_t>(0x70)[1] = (uint8_t)r.range(0, deep - 1);
    *arena<U>(AU_C + 0x2c) = (U)r.range(0, 3), *arena<U>(AU_C + 0x54) = ic_p(AU_C + 0x80), arena<uint8_t>(AU_C + 0x84)[0] = (uint8_t)wide, arena<uint8_t>(AU_C + 0x84)[1] = (uint8_t)deep;
    *arena<U>(AU_A + 0xe4) = ic_p(AU_A + 0x100), *arena<float>(AU_A + 0x110) = r.real(-1, 7);
    U *const map = arena<U>(AU_B);
    map[2] = (U)wide, map[4] = ic_p(0x10800), map[12] = ic_p(0x10900);
    for (U i = 0; i < 90; i++) arena<uint16_t>(0x10800)[i] = (uint16_t)(r.range(0, 2) ? r.next() : 0), arena<float>(0x10900)[i] = r.real(-1, 3);
    rpv_global(0x12f468c) = r.range(0, 2) ? ic_p(AU_B) : 0;
    rpv_global(0x10f294c) = (U)r.range(-1, 2), rpv_global(0x10f2948) = (U)r.range(0, 2), rpv_global(0x10f2944) = (U)r.range(0, 4);
    for (U i = 0; i < 4; i++) *arena<float>(IC_SELF + 0x7c + i * 4) = r.real(0, 50);
    ic_self(0xb8) = (U)r.range(0, 2);
}
#else
    au_tests({
        {0xc2cb20, run_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, {AUC(c1a8c0, AuAny), AUC(c34850, AuAny, AuW, AuW)}, {0x13e4940, 0x13e4944}, 60000},
        {0xb63260, sides_scene, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(AU_A), *arena<U>(0x60)); },
         {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), {0x8bcc90, (void *)&sides_at}, AUC(494470, AuAt<AU_B>), AU(493200, AuAny, AuW, AuW, AuW, AuW, AuW), AU(494920, AuUpTo<3>, AuW, AuW, AuW), AU(4948d0, AuUpTo<3>, AuW, AuW, AuW),
          AU(492ed0, AuFloat, AuW, AuW, AuW), AU(492730, AuUpTo<3>, AuW, AuW, AuW), AUC(491140, AuAny), AUF(b98d70, AuUpTo<3>, AuW, AuW, AuW, AuW)}, {0x12f468c, 0x10f294c, 0x10f2948, 0x10f2944}, 8000},
    });
#endif
