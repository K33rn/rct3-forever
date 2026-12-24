// Long functions that say the same thing again and again, the thirty-third lot (forever/src/rewrite/repeats_zg.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- the ground cut for a path ----
enum : U { RUT_PATH = 0x10000, RUT_WAYS = 0x10200, RUT_MEMORY = 0x13900 };
#define RUT_GLOBALS {0x130625c, 0x130638c}
static U __cdecl rut_nobody() { dev_note(0x805750, 1); return ic_p(0x1c040); }
static U *__thiscall rut_place(U *place, U path) {   // (what it says comes from the path, when there is one, or from the arena's start)
    h6_note<0x7141a0>(path);
    for (U i = 0; i < 12; i++) if (i < 4 || i > 8) place[i] = arena<U>(0x100)[i];
    return place;
}
template <U AT, class... A> static U __stdcall rut_cut(float height, U x, U z, A... a) { dev_note(AT, *(const U *)&height), dev_note(AT, x & 0xff), dev_note(AT, z & 0xff), (dev_note(AT, a & 0xff), ...); return (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static void __thiscall rut_box(U all, float *box, U z, U x, U side) {
    static const float APART[] = {0, 1.5f, 2, -2, 4, -1.99f, -4, 9};
    h6_note<0x71da80>(all, z & 0xff, x & 0xff, side), box[0] = rpx_float(), box[1] = rpx_float(), box[2] = box[0] + APART[dev_next() % 8], box[3] = box[1] + APART[dev_next() % 8];
}
static void __stdcall rut_raised(U z, U x, U height) { dev_note(0x716160, z & 0xff), dev_note(0x716160, x & 0xff), dev_note(0x716160, height); }
__attribute__((naked)) static void rut_raised_from_ebx() { __asm__("popl %%eax\n\tpushl %%ebx\n\tpushl %%eax\n\tjmp %c0" : : "i"(rut_raised)); }
static void rut_cutting(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RSR_TABLES + 0x200), *arena<U>(0x2c) = RUT_MEMORY;
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    nt_handles();
    rpv_global(0x130625c) = r.range(0, 3) ? ic_p(RUT_WAYS) : 0, rpv_global(0x130638c) = 0;
    U *const place = arena<U>(0x100), *const path = arena<U>(RUT_PATH), *const self = arena<U>(IC_SELF);
    rc_noise(r, 0x100, 0x140);
    place[3] = (U)r.range(0, 2), place[9] = r.range(0, 9) ? (U)r.range(0, 5) : (U)r.range(-1, 8), place[10] = (U)r.range(0, 3), place[11] = (U)r.range(-30, 90);
    path[0] = ic_p(RSR_TABLES), path[6] = ic_p(RUT_PATH + 0x20), path[7] = (U)r.range(0, 4) ? 1 : 0, path[8] = r.range(0, 4) ? ic_p(RUT_PATH + 0x24) : 0, path[13] = 0x10;
    if (r.range(0, 1)) *arena<uint8_t>(RUT_PATH + 0x10 + 0xbc) = 0;
    if (r.range(0, 4)) self[0x54] = 2;
    *arena<U>(0x60) = r.range(0, 5) ? ic_p(RUT_PATH) : 0;
}
// ---- a station's platform ----
enum : U { RUO_TRACK = 0x10000, RUO_RIDE = 0x10100, RUO_KIND = 0x10300, RUO_MEMORY = 0x10400 };
static U __thiscall ruo_other(const uint8_t *how, U **one, U **other) { dev_note(0xcd5260, *how), re_note_bytes(0xcd5260, *one), rtb_note_wide(0xcd5260, *other); return dev_next() % 3 - 1; }
static void __thiscall ruo_path(U self, U **to) { h6_note<0x5a4a90>(self), *to = re_text(re_one_of(RE_WORDS)); }
template <U AT> static U *__thiscall ruo_value(U *to, const char *name, const U *file, U how) {
    h9c_note(AT, name), dev_note(AT, file[0]), dev_note(AT, how), to[0] = dev_next(), to[1] = dev_next() % 3 != 0, to[2] = dev_next() % 2 * dev_next();
    return to;
}
static void ruo_platform(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RUO_MEMORY), *arena<U>(0x2c) = RUO_MEMORY;
    static const char *const NAMES[] = {"Style", "Platform:3", ""};
    U *const self = arena<U>(IC_SELF);
    const auto name = [&](U at) { *arena<U>(at) = r.range(0, 1) ? (U)(uintptr_t)NAMES[r.range(0, 2)] : 0; };
    name(RUO_TRACK + 0xb8), name(RUO_RIDE + 0x38);
    self[0x700 / 4] = r.range(0, 2) ? ic_p(RUO_TRACK) : 0, self[0x6f4 / 4] = ic_p(RUO_RIDE);
    *arena<uint8_t>(RUO_KIND + 1) = (uint8_t)r.range(0, 5), *arena<U>(RUO_RIDE + 0x1a0) = (U)r.range(0, 1);
    U *const text = arena<U>(RUO_KIND + 0x20);
    text[0] = 5, text[1] = 0, text[2] = 1, text[3] = ic_p(RUO_KIND + 0x40), *arena<uint16_t>(RUO_KIND + 0x40) = 0, self[0x6b8 / 4] = ic_p(RUO_KIND + 0x20);
}
// ---- shapes drawn ----
enum : U { RUD2_DEVICE = 0x10000, RUD2_SHAPES = 0x10100, RUD2_ORDER = 0x10600, RUD2_PICTURES = 0x10700, RUD2_TABLE = 0x10800 };
#define RUS_GLOBALS {0x13d0db8, 0x12f4b0c, 0x14002fc, 0x1400304}
static void __thiscall rus_placed(U device, U which, const U *place) {
    h6_note<0x7000940>(device, which);
    if ((U)(uintptr_t)place > 0x1400000 && (U)(uintptr_t)place < 0x1401000) dev_note(0x7000940, (U)(uintptr_t)place);
    else rpx_words<0x7000940, 16>(place);
}
static void __fastcall rus_made(U matrix) { dev_note(0xcd75c0, matrix), dev_note(0xcd75c0, rpv_global(0x14002fc)), dev_note(0xcd75c0, rpv_global(0x1400304)); }
static void rus_shapes(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10800);
    rpq_table(RUD2_DEVICE, RUD2_TABLE, {{0xb8, (void *)rus_placed}, {0xbc, (void *)&h6t<0x7000941, U, U, U>}, {0xa4, (void *)&h6t<0x7000942, U, U>}});
    rpv_global(0x13d0db8) = ic_p(RUD2_DEVICE), rpv_global(0x12f4b0c) = r.range(0, 2) ? r.next() | 1 : 0, rpv_global(0x1400304) = r.next();
    U *const self = arena<U>(IC_SELF);
    self[0] = ic_p(RUD2_SHAPES), self[0x24] = ic_p(RUD2_ORDER), self[0x2c] = (U)r.range(0, 1) * (U)r.range(-900, 900);
    for (U i = 0; i < 4; i++) {
        U *const shape = arena<U>(RUD2_SHAPES + i * 0xd0);
        shape[0] = r.range(0, 19) ? (U)r.range(0, 3) : r.next(), shape[0x2f] = r.range(0, 1) ? self[0x2c] : (U)r.range(-4000, 4000), ((uint8_t *)shape)[0x60] = (uint8_t)r.range(0, 2);
        for (U k = 2; k < 4; k++) if (r.range(0, 3)) shape[k] = self[0x28 + k];
        *arena<U>(RUD2_ORDER + i * 8) = (U)r.range(0, 3);
    }
    *arena<uint8_t>(IC_SELF + 0xb4) = (uint8_t)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0xb5) = (uint8_t)r.range(0, 2), *arena<U>(0x60) = (U)r.range(0, 3), *arena<U>(0x64) = r.next();
}
// ---- pictures laid over the screen ----
enum : U { RUQ_DEVICE = 0x10000, RUQ_SCREEN = 0x10020, RUQ_COPY = 0x10040, RUQ_NEW = 0x10060, RUQ_PICTURES = 0x10080, RUQ_PLACES = 0x10100, RUQ_TABLES = 0x10200, RUQ_MADE = 0x10600 };
#define RUQ_GLOBALS {0x13d301c, 0x13d3018}
static U __thiscall ruq_screen(U device) { h6_note<0x7000950>(device); return ic_p(RUQ_SCREEN); }
template <U AT> static U __thiscall ruq_long(U picture) { h6_note<AT>(picture); return 1u << dev_next() % 11; }
static U __thiscall ruq_side(U picture) { h6_note<0x7000951>(picture); return dev_next() % 1200; }
static U __thiscall ruq_format(U picture) { h6_note<0x7000952>(picture); return dev_next() % 2; }
static void __thiscall ruq_size(U screen, float *to) { h6_note<0x7000953>(screen), to[0] = (float)(dev_next() % 1600 + 1), to[1] = (float)(dev_next() % 1200 + 1); }
static void __thiscall ruq_copied(U copy, U screen, const U *from, const U *to) { h6_note<0x7000954>(copy, screen), rpx_words<0x7000954, 4>(from), rpx_words<0x7000954, 4>(to); }
static U __thiscall ruq_place(U device, U which) { h6_note<0x7000955>(device, which); return ic_p(RUQ_PLACES + which % 3 * 0x40); }
static void __thiscall ruq_placed(U device, U which, const U *place) {
    h6_note<0x7000956>(device, which);
    if ((U)(uintptr_t)place == 0x10f2fa0) dev_note(0x7000956, 1);
    else rpx_words<0x7000956, 16>(place);
}
static U __fastcall ruq_new(U format, U side, U again, U a, U b) { for (U v : {format, side, again, a, b}) dev_note(0xbfcd30, v); return ic_p(RUQ_NEW); }
static U __thiscall ruq_effect(U, const U *surface, const U *place, U a1, U a2, U a3, U a4, U a5, U a6, U a7, U a8, U a9, U a10, U a11, U a12, U a13, U a14) {
    dev_note(0xc03040, *surface), rpx_words<0xc03040, 16>(place);
    dev_note(0xc03040, a1 == a2 && a2 == a3 && a3 == a4 && a4 == a5 && a5 == a6 && a6 == a7 && a7 == a8 && a8 == a9 && a9 == a10 && a10 == a11 && a11 == a12 && a12 == a13 && a13 == a14);
    return ic_p(RUQ_MADE);
}
static void ruq_overlays(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10200);
    rpq_table(RUQ_DEVICE, RUQ_TABLES, {{0xcc, (void *)ruq_screen}, {0xb4, (void *)ruq_place}, {0xb8, (void *)ruq_placed}, {0xb0, (void *)&h6t<0x7000957, U, U>}, {0x34, (void *)&h6t<0x7000958>}, {0x44, (void *)&h6t<0x7000959, U>}, {0x50, (void *)&h6t<0x700095a>}});
    rpq_table(RUQ_SCREEN, RUQ_TABLES + 0x100, {{4, (void *)ruq_side}, {8, (void *)ruq_side}, {0xc, (void *)ruq_format}, {0x10, (void *)ruq_size}});
    for (U at : {(U)RUQ_COPY, (U)RUQ_NEW}) {
        rpq_table(at, RUQ_TABLES + 0x140, {{0, (void *)&h6t<0x700095b, U>}, {4, (void *)&ruq_long<0x700095c>}, {8, (void *)&ruq_long<0x700095d>}, {0xc, (void *)ruq_format}, {0x2c, (void *)ruq_copied}, {0x38, (void *)&h6t<0x700095e>}});
        *arena<U>(at + 4) = (U)r.range(1, 3);
    }
    rpv_global(0x13d301c) = r.range(0, 4) ? ic_p(RUQ_COPY) : 0, rpv_global(0x13d3018) = r.next();
    for (U i = 0; i < 4; i++) rpq_table(RUQ_PICTURES + i * 0x10, RUQ_TABLES + 0x180, {{4, (void *)&h6t<0x700095f>}}), *arena<uint16_t>(RUQ_PICTURES + i * 0x10 + 4) = (uint16_t)r.range(1, 3);
    U *const self = arena<U>(IC_SELF);
    self[0x64] = r.range(0, 7) ? (U)r.range(1, 8) : (U)r.range(-1, 0);
    for (U i = 0; i < 8; i++) {
        U *const one = self + 4 + i * 12;
        float *const its = (float *)one;
        one[0] = ic_p(RUQ_PICTURES + (U)r.range(0, 3) * 0x10), its[4] = (float)r.range(-900, 9000) / 8, its[5] = (float)r.range(-900, 7000) / 8, its[6] = r.range(0, 1) ? 0 : rsr_near(r, 2), its[8] = (float)r.range(-90, 7000) / 8, its[9] = (float)r.range(-90, 7000) / 8;
    }
}
#else
    {
        const RprStubs cutting = {{0x805750, (void *)rut_nobody}, {0x40f730, (void *)nt_plain_gone}, {0x7141a0, (void *)rut_place}, {0xbcdfc0, (void *)rsw_memory}, {0x7232c0, (void *)&rtl_one<0x7232c0, RUT_WAYS, U, U, U>}, {0x800860, (void *)rsw_ready},
            {0x715f20, (void *)&rut_cut<0x715f20, U>}, {0x715cc0, (void *)&rut_cut<0x715cc0, U, U, U>}, {0x71da80, (void *)rut_box}, {0x716160, (void *)rut_raised_from_ebx}};
        Test t{0x7162e0, rut_cutting, [](void *fn) { return rpw_with_globals(RUT_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)), Result{}; }); }};
        t.iterations = 60000;
        h6_with(t, cutting, RUT_GLOBALS);
        quick(t);

        RprStubs platform = {{0x5a36f0, (void *)&ruo_value<0x5a36f0>}, {0x5a3510, (void *)&ruo_value<0x5a3510>}, {0xcd5260, (void *)ruo_other}, {0xbcfef0, (void *)rud_letters}, {0x5a4a90, (void *)ruo_path}, {0xbdac20, (void *)re_is_file}, {0xbdadc0, (void *)&ic_single<0xbdadc0>}, {0xbd9fa0, (void *)&ic_single<0xbd9fa0>},
            {0x496040, (void *)&ic_single<0x496040>}, {0x496610, (void *)re_file}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0xbd1420, (void *)ruw_there}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0xbb4190, (void *)&rug_says<0xbb4190, U>}, IC_T(bb4280), {0xbb3e70, (void *)&rtg_its<0xbb3e70, RUO_KIND>}};
        for (const auto &s : RE_TEXTS) if (s.stand_in != (void *)re_alloc) platform.push_back({s.at, s.stand_in});
        platform.push_back({0xbcdfc0, (void *)rsw_memory}), platform.push_back({0xbcdfd0, (void *)rsw_memory}), platform.push_back({0x468450, (void *)rud_told}); platform.push_back({0xbd0520, (void *)rud_empty});
        Test t1{0x5a63b0, ruo_platform, [](void *fn) { return ((void(__fastcall *)(void *))fn)(arena<void>(IC_SELF)), Result{}; }};
        t1.iterations = 30000;
        h6_with(t1, platform, {});
        quick(t1);

        const RprStubs shapes = {{0xcd75c0, (void *)rus_made}, {0x425920, (void *)&rtb_the<0x425920, RUD2_PICTURES>}, IC_T(9f8b40, U, U), IC_T(971060, U, U), IC_T(971700, U, U), IC_T(9718a0, U, U), IC_T(9719c0, U, U)};
        Test t2{0x971cd0, rus_shapes, [](void *fn) { return rpw_with_globals(RUS_GLOBALS, [&] { return ((void(__thiscall *)(void *, U, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60), *arena<U>(0x64)), Result{}; }); }};
        t2.iterations = 60000;
        h6_with(t2, shapes, RUS_GLOBALS);
        quick(t2);

        const RprStubs overlays = {{0xbfcd30, (void *)ruq_new}, IC_T(bfc470), {0xc03040, (void *)ruq_effect}};
        Test t3{0xc03170, ruq_overlays, [](void *fn) { return rpw_with_globals(RUQ_GLOBALS, [&] { return Result{((U(__thiscall *)(void *, void *))fn)(arena<void>(IC_SELF), arena<void>(RUQ_DEVICE)) & 0xff}; }); }};
        t3.iterations = 40000;
        h6_with(t3, overlays, RUQ_GLOBALS);
        quick(t3);
    }
#endif
