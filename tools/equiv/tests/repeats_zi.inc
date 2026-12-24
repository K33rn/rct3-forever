// Long functions that say the same thing again and again, the thirty-fifth lot (forever/src/rewrite/repeats_zi.cpp), on what the files before have.
#if EQUIV_PART == 1
template <U AT, class... A> static U __thiscall ruj_maybe(U self, A... a) { h6_note<AT>(self, a...); return dev_next() % 2 ? dev_next() | 1 : 0; }
// ---- the edges of a square of water ----
enum : U { RUJ_SQUARES = 0x10000, RUJ_CELLS = 0x10800, RUJ_ALL = 0x10900 };
#define RUJ_GLOBALS {0x1306364, 0x12f4e4c}
static void __thiscall ruj_corners(U self, float *to, U cells) {
    h6_note<0x7000a00>(self, cells);
    const int level = (int)(dev_next() % 5) - 2;
    const float apart = (float)(dev_next() % 5);
    for (U i = 0; i < 4; i++) {
        dev_note(0x7000a00, ((U *)to)[i * 4 + 3]);
        for (U k = 0; k < 3; k++) to[i * 4 + k] = (float)level + ((float)(int)(dev_next() % 9) - 4) * apart / 16;
    }
}
static U __thiscall ruj_through(U ground, U x, U z, U how) { h6_note<0x721fb0>(ground, x & 0xff, z & 0xff, how); return (dev_next() & ~0xffu) | dev_next() % 2; }
static void ruj_edges(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x11000);
    rpq_table(IC_SELF, 0x11000, {{0x24, (void *)ruj_corners}});
    const U wide = (U)r.range(1, 6), deep = (U)r.range(1, 6);
    uint8_t *const cells = arena<uint8_t>(RUJ_CELLS);
    cells[4] = (uint8_t)wide, cells[5] = (uint8_t)deep, *arena<U>(RUJ_CELLS + 0x24) = ic_p(RUJ_ALL);
    const auto square = [&](U at) {
        *arena<U>(at + 0x78) = (U)r.range(0, 3) ? 7 : 8, *arena<uint8_t>(at + 0x8b) = r.range(0, 3) ? 0 : (uint8_t)r.next();
        for (U way = 0x64; way < 0x74; way += 4) *arena<U>(at + way) = r.range(0, 1) ? ic_p(RUJ_SQUARES + (U)r.range(0, 7) * 0x100) : 0;
    };
    for (U i = 0; i < 8; i++) square(RUJ_SQUARES + i * 0x100);
    square(IC_SELF);
    *arena<uint8_t>(IC_SELF + 0x88) = (uint8_t)r.range(0, (int)wide - 1), *arena<uint8_t>(IC_SELF + 0x89) = (uint8_t)r.range(0, (int)deep - 1);
    *(float *)(uintptr_t)0x1306364 = r.range(0, 1) ? 0.5f : 0.0625f, rpv_global(0x12f4e4c) = r.next();
}
// ---- an advert chosen ----
enum : U { RUK_ALL = 0x10000, RUK_SHOWN_BY = 0x10100, RUK_LIST = 0x10500, RUK_ADS = 0x10600, RUK_WINDOW = 0x11000, RUK_MODEL = 0x11100, RUK_REFS = 0x11300, RUK_BUSY = 0x11400 };
#define RUK_GLOBALS {0xf26120, 0xf26124, 0xf26144, 0x1106e38, 0x130b5c8}
static void *__stdcall ruk_open(const char *name, U a, U b, U c, U d, U e, U f) { h9c_note(0x7000a10, name); for (U v : {a, b, c, d, e, f}) dev_note(0x7000a10, v); return (void *)(uintptr_t)(dev_next() | 0x80000000); }
static int __stdcall ruk_about(U file, U *to) {
    dev_note(0x7000a11, file);
    for (U i = 0; i < 13; i++) to[i] = dev_next();
    to[8] = dev_next() % 4 ? 0 : 1, to[9] = dev_next() % 3 ? 1999998 + dev_next() % 4 : dev_next();
    return dev_next() % 4 ? (int)dev_next() | 1 : 0;
}
static int __stdcall ruk_closed(U file) { dev_note(0x7000a12, file); return 1; }
static void __thiscall ruk_says(U words, U **text) { h6_note<0x41bea0>(words), rtb_note_wide(0x41bea0, *text); }
static U __thiscall ruk_ratio(U self, U wide, U high) { h6_note<0x45e430>(self, wide, high); return dev_next() % 7; }
static void __thiscall ruk_asked(U box, U *message, U *title, U over, U buttons, U *start, U how) { h6_note<0x6a6ac0>(box, over, buttons, how); for (U *text : {message, title, start}) rtb_note_wide(0x6a6ac0, text); }
static U __thiscall ruk_window(U room, U a, U b, U c, U d, U *title, U e, U f) { h6_note<0x676320>(room, a, b, c, d, e, f), rtb_note_wide(0x676320, title); return ic_p(RUK_WINDOW); }
static void __thiscall ruk_told(U self, const U *what) { h6_note<0x87f320>(self, what[0], what[1], what[2], what[3] & 0xff); }
static void __stdcall ruk_all_gone(U *all, U size, U count, void(__thiscall *gone)(void *)) { while (count--) gone(all + count * size / 4); }
static void ruk_advert(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x11500), *arena<U>(0x2c) = 0x11800;
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    rpq_table(IC_SELF, 0x11600, {{0xe4, (void *)&h6t<0x7000a13>}}), rpq_table(RUK_WINDOW, 0x11700, {{0, (void *)&h6t<0x7000a14, U>}});
    rpv_global(0xf26120) = (U)(uintptr_t)&ruk_open, rpv_global(0xf26124) = (U)(uintptr_t)&ruk_about, rpv_global(0xf26144) = (U)(uintptr_t)&ruk_closed, rpv_global(0x1106e38) = ic_p(RUK_ADS), rpv_global(0x130b5c8) = 0;
    U *const self = arena<U>(IC_SELF);
    self[0x118 / 4] = ic_p(RUK_ALL), self[0x11c / 4] = 4, self[0x120 / 4] = (U)r.range(-1, 4), *arena<U>(0x60) = r.range(0, 9) ? (U)r.range(0, 3) : (U)r.range(-1, 5);
    self[0x158 / 4] = ic_p(RUK_LIST), self[0x168 / 4] = r.range(0, 1) ? ic_p(RUK_WINDOW) : 0;
    *arena<uint8_t>(IC_SELF + 0x148) = (uint8_t)r.range(0, 2), *arena<uint8_t>(IC_SELF + 0x184) = (uint8_t)r.range(0, 1);
    rsr_ref(r, IC_SELF + 0x130, r.range(0, 3) ? ic_p(RUK_MODEL) : 0, 0, RUK_REFS);
    *arena<uint8_t>(RUK_BUSY + 0x14) = r.range(0, 4) == 0;
    for (U i = 0; i < 4; i++) {
        U *const ad = arena<U>(RUK_ALL + i * 0x2c);
        const auto size = [&r] { return (U)(r.range(0, 2) ? r.range(1, 5000) : 1 << r.range(0, 12)); };
        ad[0] = (U)(uintptr_t)re_text(re_one_of(RE_WORDS)), ad[1] = size(), ad[2] = r.range(0, 2) ? size() : ad[1], ad[10] = ic_p(RUK_SHOWN_BY + i * 0x100);
        *arena<uint8_t>(RUK_ALL + i * 0x2c + 0x20) = (uint8_t)r.range(0, 5), *arena<uint8_t>(RUK_ALL + i * 0x2c + 0x23) = (uint8_t)r.range(0, 1);
    }
}
// ---- how fences meet ----
enum : U { RUL_SQUARES = 0x10000, RUL_REFS = 0x10400 };
#define RUL_GLOBALS {0x13ce3d8, 0x13cdfe4}
static U __thiscall rul_square(U all, U x, U z) { h6_note<0xabd1c0>(all, x, z); return dev_next() % 5 ? ic_p(RUL_SQUARES + dev_next() % 4 * 0x140) : 0; }
static U __fastcall rul_pieces(U square) { dev_note(0xa905d0, square); return dev_next() % 2 ? (dev_next() & ~0x3fu) | 0xc : dev_next(); }
static U __thiscall rul_look(U self, U x, U z, U piece) { h6_note<0xaa0d80>(self, x, z, piece); return dev_next() % 3 ? dev_next() % 16 : dev_next(); }
static void rul_fence(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10600);
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}}), rpv_global(0x13ce3d8) = 0, rpv_global(0x13cdfe4) = r.next();
    U *const self = arena<U>(IC_SELF);
    rsr_ref(r, IC_SELF + 0x164, r.next() | 1, 0, RUL_REFS);
    self[0x120 / 4] = r.range(0, 1) ? 0 : (U)r.range(0, 6), self[0x138 / 4] = 5, self[0x210 / 4] = r.range(0, 1) ? 0 : r.next();
    for (U i = 0; i < 4; i++) *arena<U>(RUL_SQUARES + i * 0x140 + 0x120) = r.range(0, 3) == 0, *arena<U>(RUL_SQUARES + i * 0x140 + 0x138) = (U)r.range(0, 3) ? 5 : 6;
    uint8_t *const pieces = arena<uint8_t>(IC_SELF + 0x288);
    for (U i = 0; i < 4; i++) pieces[i] = r.range(0, 7) == 0 ? 0 : r.range(0, 5) == 0 ? (uint8_t)r.next() : (uint8_t)(r.range(0, 3) << 6 | r.range(0, 2) << 3 | 1);
    if (r.range(0, 5) == 0) pieces[0] = (uint8_t)(r.next() << 6 | 0xc);
    if (r.range(0, 3) == 0) self[0x118 / 4] = self[0x288 / 4];
    self[0x11c / 4] = (self[0x11c / 4] & ~0xffu) | (U)r.range(0, 15);
    *arena<U>(0x60) = r.next(), *arena<U>(0x64) = r.next();
}
// ---- shapes drawn with their paints ----
enum : U { RUM2_PAINTS = 0x10000, RUM2_ON = 0x10200, RUM2_ALL = 0x10240, RUM2_LISTS = 0x10280, RUM2_MADE = 0x10380 };
#define RUM2_GLOBALS {0x13d0db8, 0x130bba4, 0x130bab0, 0x130bb88, 0x1310e60}
static U __thiscall rum2_colours(U *, const U *colours, const void *a, const void *b, const void *c, const void *d, const void *e, const void *f, const void *g, const void *h, const void *i, const void *j, const void *k, const void *l, const void *m, const void *n, const void *o) {
    dev_note(0x8534a0, *colours);
    for (const void *none : {a, b, c, d, e, f, g, h, i, j, k, l, m, n, o}) dev_note(0x8534a0, none == a && none != colours);
    return dev_next();
}
static U __thiscall rum2_both(U *, const U *picture, const U *colours, const void *a, const void *b, const void *c, const void *d, const void *e, const void *f, const void *g, const void *h, const void *i, const void *j, const void *k, const void *l, const void *m, const void *n) {
    dev_note(0x85b290, *picture), dev_note(0x85b290, *colours);
    for (const void *none : {a, b, c, d, e, f, g, h, i, j, k, l, m, n}) dev_note(0x85b290, none == a && none != colours);
    return dev_next();
}
static U __fastcall rum2_known(U paint) { dev_note(0xcc1a20, paint); return dev_next() % 2 ? dev_next() | 1 : 0; }
static U __fastcall rum2_kind(U how) { dev_note(0xce1390, how); return dev_next(); }
static U *__thiscall rum2_made(U *to, U paint, U kind, U a, U b, U c, U d) { h6_note<0xcc1f30>(0, paint, kind, a, b, c, d), *to = dev_next(); return arena<U>(RUM2_MADE) + (*arena<U>(RUM2_MADE) = dev_next(), 0); }
static void rum2_shapes(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10400), *arena<U>(0x2c) = 0x10800;
    for (U at : std::vector<U>RUM2_GLOBALS) rpv_global(at) = r.next();
    rpv_global(0x13d0db8) = ic_p(RUM2_ON);
    rpq_table(RUM2_ON, 0x10500, {{0xb8, (void *)&h6t<0x7000a20, U, U>}, {0xac, (void *)&h6t<0x7000a21, U, U>}, {0x44, (void *)&h6t<0x7000a22, U>}});
    U *const self = arena<U>(IC_SELF), *const lists = arena<U>(RUM2_LISTS);
    self[0] = ic_p(RUM2_LISTS), self[1] = r.range(0, 9) ? (U)r.range(1, 6) : (U)r.range(-1, 0), self[2] = ic_p(RUM2_LISTS + 0x20);
    for (U i = 0; i < 6; i++) {
        U *const paint = arena<U>(RUM2_PAINTS + i * 0x20);
        lists[i] = ic_p(RUM2_PAINTS + i * 0x20), paint[0] = 1u << r.range(0, 2), paint[3] = (U)r.range(0, 3);
        if (r.range(0, 2) == 0) paint[1] = 0;
    }
    *arena<uint16_t>(RUM2_ALL + 0x30) = (uint16_t)r.range(1, 9), *arena<U>(RUM2_ALL + 0x34) = ic_p(RUM2_LISTS + 0x40), *arena<U>(RUM2_LISTS + 0x40) = ic_p(RUM2_LISTS + 0x44), *arena<U>(RUM2_LISTS + 0x44) = ic_p(RUM2_LISTS + 0x48);
    *arena<U>(0x60) = r.next(), *arena<U>(0x64) = (U)r.range(1, 7);
}
// ---- a piece of track made ready ----
enum : U { RUN3_RIDE = 0x10000, RUN3_NEXT = 0x10100, RUN3_MODEL = 0x10200, RUN3_REFS = 0x10400, RUN3_TRACK = 0x10600, RUN3_CARS = 0x10700, RUN3_SHAPE = 0x10800, RUN3_LIST = 0x10a00, RUN3_PARK = 0x10b00, RUN3_MEMORY = 0x11800 };
#define RUN3_GLOBALS {0x12f5638, 0x12f561c, 0x130b5c8, 0x133a25c}
static void __thiscall run3_name(U cars, U **to) { h6_note<0x7000a30>(cars), *to = re_text(re_one_of(RE_WORDS)); }
static U __thiscall run3_found(U *to, U **name, const U *file, U how) { re_note_bytes(0x5bfe80, *name), dev_note(0x5bfe80, file[0]), dev_note(0x5bfe80, file[12]), dev_note(0x5bfe80, how), to[0] = dev_next(); return dev_next(); }
static U __thiscall run3_bone(U shape, U **name) { h6_note<0x7000a31>(shape), rtb_note_wide(0x7000a31, *name); return dev_next() % 5 ? dev_next() % 3 : ~0u; }
static float *__thiscall run3_place(U shape, float *to, U which) { h6_note<0x7000a32>(shape, which); for (U i = 0; i < 16; i++) to[i] = rpx_float() / 7; return to; }
static void __fastcall run3_turned(float *m) { rpx_words<0xc1fc30, 16>(m); for (U i = 0; i < 16; i++) m[i] = rpx_float() / 9; }
static U __fastcall run3_kind(U model) { dev_note(0x828820, model); return dev_next() % 2 ? ic_p(IC_SELF + 0x134) : dev_next(); }
static U __fastcall run3_same(U kind) { dev_note(0x7000a33, kind); return dev_next() % 2 ? *arena<U>(RUN3_SHAPE + 0x148) : dev_next(); }
static U __fastcall run3_thing(U thing) { dev_note(0x7000a34, thing); return *arena<U>(0x64) ? ic_p(RUN3_LIST + 0x80) : 0; }
static U __cdecl run3_mode() { dev_note(0x440fd0, 1); return ic_p(RUN3_PARK); }
static void run3_track(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10c00), nt_handles(), *arena<U>(0x2c) = RUN3_MEMORY, *arena<U>(0x64) = (U)r.range(0, 3);
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    for (U at : {0x12f5638u, 0x12f561cu, 0x130b5c8u}) rpv_global(at) = 0;
    rpv_global(0x133a25c) = r.range(0, 1) ? r.next() | 1 : 0;
    rsr_ref(r, IC_SELF + 0x140, r.range(0, 9) ? ic_p(RUN3_RIDE) : 0, 0, RUN3_REFS), rsr_ref(r, IC_SELF + 0x1a0, r.range(0, 3) ? ic_p(RUN3_NEXT) : 0, 0, RUN3_REFS + 0x40), rsr_ref(r, IC_SELF + 0x98, r.range(0, 5) ? ic_p(RUN3_MODEL) : 0, 0, RUN3_REFS + 0x80);
    rpq_table(IC_SELF, 0x10c00, {{0, (void *)&h6t<0x7000a35, U>}}), rpq_table(IC_SELF + 0x134, 0x10c40, {{0, (void *)run3_same}}), rpq_table(IC_SELF + 0x40, 0x10d00, {{0x94, (void *)run3_thing}});
    rpq_table(RUN3_CARS, 0x10e00, {{0x40, (void *)run3_name}}), rpq_table(RUN3_SHAPE + 8, 0x10e80, {{0, (void *)run3_bone}, {8, (void *)run3_place}});
    U *const self = arena<U>(IC_SELF), *const list = arena<U>(RUN3_LIST);
    self[0x24c / 4] = r.range(0, 1) ? (U)r.range(0, 3) : (U)-r.range(1, 3), self[0x138 / 4] = (U)(uintptr_t)re_text(re_one_of(RE_WORDS));
    *arena<U>(RUN3_MODEL + 0x84) = r.range(0, 5) ? ic_p(RUN3_SHAPE) : 0;
    const U length = (U)r.range(0, 3);
    self[0x1e4 / 4] = ic_p(RUN3_LIST);
    for (U i = 0; i <= length; i++) list[i * 4] = i < length || r.range(0, 1) ? ic_p(RUN3_LIST + i * 0x10 + 0x10) : 0;
    list[(length + 1) * 4] = 0;
    *arena<U>(RUN3_PARK + 0x70) = r.range(0, 1) ? 0x10 : (U)r.range(0, 20);
}
#else
    {
        const auto with_texts = [](RprStubs stubs) {
            for (const auto &s : RE_TEXTS) if (s.stand_in != (void *)re_alloc) stubs.push_back({s.at, s.stand_in});
            stubs.push_back({0xbcdfc0, (void *)rsw_memory}), stubs.push_back({0xbcdfd0, (void *)rsw_memory});
            return stubs;
        };
        const RprStubs edges = {{0x721fb0, (void *)ruj_through}, {0x4cc880, (void *)&ruj_maybe<0x4cc880, U, U, U, U, U>}, IC_T(727890, U, U, U, U, U, U, U, U)};
        Test t{0x729b00, ruj_edges, [](void *fn) { return rpw_with_globals(RUJ_GLOBALS, [&] { return ((void(__thiscall *)(void *, U, void *))fn)(arena<void>(IC_SELF), 0x80001234, arena<void>(RUJ_CELLS)), Result{}; }); }};
        t.iterations = 60000;
        h6_with(t, edges, RUJ_GLOBALS);
        quick(t);

        const RprStubs advert = with_texts({{0x40ebc0, (void *)&rtb_the<0x40ebc0, RUK_BUSY>}, {0x41bea0, (void *)ruk_says}, {0x45e430, (void *)ruk_ratio}, {0x6a6ac0, (void *)ruk_asked}, IC_T(6a5e20, U, U, U), {0x676320, (void *)ruk_window}, {0xddcf39, (void *)ruk_all_gone}, IC_T(465180, U, U, U), IC_T(45eea0, U),
            IC_T(833650, U), IC_T(672130, U), IC_T(6b1330, U, U), {0x8839b0, (void *)&run2_done<0x8839b0>}, {0x87f320, (void *)ruk_told}, IC_T(674b70), IC_T(6742e0), {0x4040f0, (void *)nb_found}, {0xbd1880, (void *)nb_found_gone}});
        Test t1{0x41e400, ruk_advert, [](void *fn) { return rpw_with_globals(RUK_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)), Result{}; }); }};
        t1.iterations = 40000;
        h6_with(t1, advert, RUK_GLOBALS);
        quick(t1);

        const RprStubs fence = {{0xabd1c0, (void *)rul_square}, {0xa905d0, (void *)rul_pieces}, {0xaa0d80, (void *)rul_look}};
        Test t2{0xaafc00, rul_fence, [](void *fn) { return rpw_with_globals(RUL_GLOBALS, [&] { return ((void(__thiscall *)(void *, U, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60), *arena<U>(0x64)), Result{}; }); }};
        t2.iterations = 60000;
        h6_with(t2, fence, RUL_GLOBALS);
        quick(t2);

        const RprStubs shapes = with_texts({{0x8534a0, (void *)rum2_colours}, {0x85b290, (void *)rum2_both}, IC_T(cd6480), IC_T(cd63a0, U, U), {0xcc1a20, (void *)rum2_known}, {0xcc1c60, (void *)&rtg_its<0xcc1c60, RUM2_ALL>}, {0xce1390, (void *)rum2_kind}, {0xcc1f30, (void *)rum2_made}, IC_T(cc2090)});
        Test t3{0xcf1290, rum2_shapes, [](void *fn) { return rpw_with_globals(RUM2_GLOBALS, [&] { return ((void(__thiscall *)(void *, U, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60), *arena<U>(0x64)), Result{}; }); }};
        t3.iterations = 30000;
        h6_with(t3, shapes, RUM2_GLOBALS);
        quick(t3);

        const RprStubs track = with_texts({{0x496040, (void *)&ic_single<0x496040>}, {0x496610, (void *)re_file}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0x468450, (void *)rud_told}, {0xbdadc0, (void *)&run2_done<0xbdadc0>}, {0xbd9fa0, (void *)&run2_done<0xbd9fa0>},
            {0x5bfe80, (void *)run3_found}, IC_T(bd14e0, U), {0xbd1420, (void *)&rug_says<0xbd1420, U>}, IC_T(84bca0), {0x800860, (void *)rsw_ready}, {0x846ae0, (void *)&ruj_maybe<0x846ae0>}, IC_T(5c2590), {0x5d4870, (void *)&rtg_its<0x5d4870, RUN3_TRACK>},
            {0x59acc0, (void *)&rtg_its<0x59acc0, RUN3_CARS>}, IC_T(5bd9d0, U), IC_T(bc9280), IC_T(84ba40, U), {0x828820, (void *)run3_kind}, IC_T(82af50, U), IC_T(8335e0, U), IC_T(860530, U), {0xc1fc30, (void *)run3_turned}, IC_T(826e30),
            {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {0x93c390, (void *)&rpv_new<0x93c390, 0x133a25c, 0x38, U>}, IC_T(93c590, U), {0x440fd0, (void *)run3_mode}, IC_T(5cb500), {0xbd1880, (void *)&re_struct_gone<0xbd1880>}});
        Test t4{0x5cc7b0, run3_track, [](void *fn) { return rpw_with_globals(RUN3_GLOBALS, [&] { return ((void(__fastcall *)(void *))fn)(arena<void>(IC_SELF)), Result{}; }); }};
        t4.iterations = 40000;
        h6_with(t4, track, RUN3_GLOBALS);
        quick(t4);
    }
#endif
