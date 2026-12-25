// The flat drawing's queue (forever/src/rewrite/repeats_zn.cpp). The card's memory is the arena's, seen when the call ends.
#if EQUIV_PART == 1
#define FLQ_POOL 0x10800   // the things waiting, 0x40 bytes each
#define FLQ_BUFFERS 0x11000
#define FLQ_MADE 0x14000   // what is put into the card's memory, a piece for each time one is opened
static U flq_opened_count;
static U flq_shared(U k) { return *arena<U>(FLQ_BUFFERS + k * 0x40 + 4) = (dev_next() & 0xffff0000) | (1 + dev_next() % 2), ic_p(FLQ_BUFFERS + k * 0x40); }
static U __fastcall flq_corners(U many, U kind, U how) { for (U v : {many, kind, how}) dev_note(0xbec340, v); return flq_shared(0); }
static U __fastcall flq_order(U many, U how) { for (U v : {many, how}) dev_note(0xbffb60, v); return flq_shared(1); }
static U __fastcall flq_drawn(U kind, U a, U b, U c, U d, U e, U f, U g, U h, U i) { h6_note<0xbe8fe0>(a, kind, b, c, d, e, f, g, h), dev_note(0xbe8fe0, i); return flq_shared(2); }
static U __thiscall flq_opened(void *self, U a, U many, U b) {
    h6_note<0x7000d00>((U)(uintptr_t)self, a, many, b);
    return dev_next() % 7 ? ic_p(FLQ_MADE + (flq_opened_count++ % 12) * 0x800) : 0;
}
static int32_t __stdcall flq_laid_says(U thing, int32_t before) {   // (0x6942a0: the thing in ebx, how many lines there are on the stack)
    dev_note(0x6942a0, h6_at((void *)(uintptr_t)thing)), dev_note(0x6942a0, (U)before);
    return before < 8 ? (int32_t)(dev_next() % 3) : 0;
}
__attribute__((naked)) static void flq_laid() { __asm__("popl %%eax\n\tpushl %%ebx\n\tpushl %%eax\n\tjmp %c0" : : "i"(flq_laid_says)); }
static void __thiscall flq_grown(U *self, U most) { h6_note<0x6919a0>(0, most), self[1] = most; }
static void __thiscall flq_grown_boxes(U *self, U most) { h6_note<0x691710>(0, most), self[1] = most; }
static U __thiscall flq_made(U *self, const U *picture, const U *with, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { dev_note(0x696000, *picture), dev_note(0x696000, *with); return dev_next(); }
static U __thiscall flq_made_of(U *self, const U *picture, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { dev_note(0x431070, *picture); return dev_next(); }
static const std::vector<U> FLQ_GLOBALS = {0x13d0db8, 0x12f83f0, 0x12f84cc, 0x12f84b0, 0x12f84b4, 0x12f84b8, 0x13d0e34, 0x12f84c4, 0x12f84c0, 0x12f84bc, 0x12f84d4, 0x12f8604, 0x12f8648, 0x12f85ec, 0x12f85e4, 0x12f85e8, 0x12f85f4, 0x12f85f8, 0x10eedb4, 0x10eedcc};
static RprStubs flq_stubs() {
    return {{0xbec340, (void *)flq_corners}, {0xbffb60, (void *)flq_order}, {0xbe8fe0, (void *)flq_drawn}, {0x6942a0, (void *)flq_laid}, {0x6919a0, (void *)flq_grown}, {0x691710, (void *)flq_grown_boxes},
            {0x696000, (void *)flq_made}, {0x431070, (void *)flq_made_of}, AU(cd6480, AuAny, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)};
}
static void flq_scene(Rng &r, bool all_alike) {
    au_fresh(r, 0x1a000);
    rpq_table(AU_A, AU_T, {AUV(0xcc, 7000d01, AuAt<AU_B>, AuW), AUV(0xac, 7000d02, AuAny, AuW, AuW, AuW), AUV(0x44, 7000d03, AuAny, AuW, AuW), AUV(0xa0, 7000d04, AuAny, AuW, AuW),
                           AUV(0xa4, 7000d05, AuAny, AuW, AuW, AuW), AUV(0x50, 7000d06, AuAny, AuW), AUV(0x3c, 7000d07, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x34, 7000d08, AuAny, AuW)});
    rpq_table(AU_B, AU_T + 0x100, {AUV(8, 7000d09, AuUpTo<900>, AuW), AUV(4, 7000d0a, AuUpTo<1200>, AuW)});
    for (U k = 0; k < 3; k++) rpq_table(FLQ_BUFFERS + k * 0x40, AU_T + 0x140, {AUV(0, 7000d0b, AuAny, AuW, AuW), {8, (void *)flq_opened}, AUV(0xc, 7000d0c, AuAny, AuW)});
    rpq_table(FLQ_BUFFERS + 0x80, AU_T + 0x180, {AUV(4, 7000d0d, AuAny, AuW)});
    rpv_global(0x13d0db8) = ic_p(AU_A), rpv_global(0x12f83f0) = ic_p(AU_C), au_floats(r, AU_C + 0x7c, AU_C + 0x8c, 500);
    for (U at : {0x12f84b0, 0x12f84b4, 0x12f84b8, 0x13d0e34, 0x12f84c4, 0x12f84c0, 0x12f84bc}) rpv_global(at) = r.next();
    rpv_global(0x12f84cc) = ic_p(FLQ_POOL), rpv_global(0x12f84d4) = ic_p(0x11200), rpv_global(0x12f8604) = ic_p(0x11400), rpv_global(0x12f8648) = ic_p(0x11500), rpv_global(0x12f85ec) = ic_p(0x11a00);
    rpv_global(0x12f85e4) = ic_p(0x12000), rpv_global(0x12f85e8) = (U)r.range(0, 5), rpv_global(0x12f85f4) = ic_p(0x11d00), rpv_global(0x12f85f8) = (U)r.range(0, 6);
    // two things something can be drawn with, and the pages of a font
    for (U k = 0; k < 2; k++) {
        const U at = 0x11100 + k * 0x80;
        *arena<uint16_t>(at + 0x30) = 1, *arena<U>(at + 0x34) = ic_p(at + 0x40), *arena<U>(at + 0x40) = ic_p(at + 0x50), *arena<U>(at + 0x50) = ic_p(at + 0x60), *arena<U>(at + 0x54) = (U)r.range(0, 3);
        *arena<U>(AU_D + k * 0x20 + 0x14) = ic_p(at);
    }
    for (U i = 0; i < 12; i++) *arena<U>(0x11200 + i * 0x28 + 0x10) = (U)r.range(0, 7), *arena<U>(0x11200 + i * 0x28 + 0x20) = (U)r.range(0, 20), *arena<uint16_t>(0x11200 + i * 0x28 + 0x24) = (uint16_t)r.range(-1, 6);
    for (U i = 0; i < 28; i++) *arena<U>(0x11400 + i * 4) = (U)r.range(0, 3), au_floats(r, 0x11500 + i * 0x24, 0x11510 + i * 0x24, 1), *arena<float>(0x11520 + i * 0x24) = r.real(-0.5f, 1);
    const bool are_round = r.range(0, 1);   // (points and boxes in thirds and quarters: lines through a box's corners, some a little off by rounding)
    const float part = r.range(0, 1) ? 0.25f : 1.0f / 3, off = r.range(0, 1) ? 0 : 0.1f;
    const auto a_round = [&](int from, int to) { return off + (float)r.range(from, to) * part; };
    for (U i = 0; i < 80; i++) arena<float>(0x11a00)[i] = are_round ? a_round(-4, 4) : r.real(-1, 1);
    // the things: the lists go through them in an order of their own
    U order[8];
    for (U i = 0; i < 8; i++) order[i] = i;
    for (U i = 7; i > 0; i--) std::swap(order[i], order[(U)r.range(0, (int)i)]);
    const U many = (U)r.range(all_alike ? 1 : 0, 7);
    U kind = (U)r.range(0, 5);
    for (U i = 0; i < 8; i++) {
        const U at = FLQ_POOL + order[i] * 0x40;
        if (!all_alike && r.range(0, 2) == 0) kind = r.range(0, 9) ? (U)r.range(0, 5) : 6;
        for (U k = 0; k < 2; k++) arena<float>(at)[k] = r.real(-1, 0.5f), arena<float>(at)[k + 2] = r.real(-0.3f, 1);
        *arena<U>(at + 0x10) = (r.next() & ~0xffu) | kind, *arena<uint16_t>(at + 0x14) = (uint16_t)order[i], *arena<uint16_t>(at + 0x16) = (uint16_t)(i + 1 < many ? order[i + 1] : 0xffff), *arena<float>(at + 0x18) = r.range(0, 5) ? r.real(-0.3f, 1) : 0;
        U *const last = arena<U>(at + 0x1c);
        for (U k = 0; k < 9; k++) last[k] = r.next();
        if (kind == 1) last[8] = (U)r.range(0, 3) ? 5 : 6;
        if (kind == 2) last[1] = ic_p(AU_D + (r.range(0, 3) ? 0 : 0x20));
        if (kind == 3) {
            for (U k = 0; k < 2; k++) arena<float>(at + 0x1c)[k] = r.real(-0.3f, 0.3f), arena<float>(at + 0x1c)[k + 2] = r.real(-2, 2);
            if (r.range(0, 5) == 0) arena<float>(at + 0x1c)[r.range(2, 3)] = 0;
            if (are_round) {
                for (U k = 0; k < 2; k++) arena<float>(at + 0x1c)[k] = 0, arena<float>(at + 0x1c)[k + 2] = 1, arena<float>(at)[k] = a_round(-2, 0), arena<float>(at)[k + 2] = a_round(1, 2);
            }
            last[4] = (U)r.range(0, 9), last[5] = (U)r.range(0, 30);
        }
        if (kind == 4) last[4] = ic_p(0x11100 + (r.range(0, 3) ? 0 : 0x80)), last[6] = (U)r.range(0, 3) ? 5 : 6;
        if (kind == 5) arena<float>(at + 0x1c)[0] = r.range(0, 3) ? 0.5f : r.range(0, 1) ? 1.0f : NAN;
    }
    if (r.range(0, 7) == 0) *arena<uint16_t>(0x11130) = 0;   // (nothing to draw with: only the ones that may have nothing)
    if (all_alike ? kind == 2 : true) *arena<uint16_t>(0x11130) = 1;
    const U row = (many ? order[0] : 0xffff) | (many ? order[many - 1] << 16 : 0xffff0000);
    *arena<U>(0x60) = row, *arena<U>(0x64) = many, rpv_global(0x10eedcc) = row, *(uint16_t *)0x10eedb4 = (uint16_t)r.next();
}
#else
    au_tests({
        {0x696220, [](Rng &r) { flq_scene(r, true); }, [](void *fn) { return flq_opened_count = 0, ((void(__stdcall *)(void *, U))fn)(arena<void>(0x60), *arena<U>(0x64)), 0u; }, flq_stubs(), FLQ_GLOBALS, 12000},
        {0x697f90, [](Rng &r) { flq_scene(r, false); }, [](void *fn) { return flq_opened_count = 0, ((void(__cdecl *)())fn)(), 0u; }, flq_stubs(), FLQ_GLOBALS, 8000},
    });
#endif
