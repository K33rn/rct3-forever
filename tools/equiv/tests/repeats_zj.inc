// Long functions that say the same thing again and again, the thirty-sixth lot (forever/src/rewrite/repeats_zj.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- the screens shown as the game starts ----
enum : U { RUQ2_ON = 0x10000, RUQ2_GAME = 0x10100, RUQ2_QUAD = 0x10200, RUQ2_FILMS = 0x10240, RUQ2_HEIGHTS = 0x10300 };
#define RUQ2_GLOBALS {0x1103c58, 0x13d0e34, 0x12f958c, 0xf26148, 0x12f93cc, 0x1302388, 0x12fd554, 0x12fc498, 0x130ac24, 0x130ac28}
static void __thiscall ruq2_size(U on, U *to) { h6_note<0x7000b00>(on); for (U i = 0; i < 4; i++) to[i] = 100 + dev_next() % 3000; }
static U *__thiscall ruq2_picture(U picture, float *to) { h6_note<0xbe68a0>(picture); for (U i = 0; i < 2; i++) to[i] = (float)(dev_next() % 2000) * 1.1f; return (U *)to; }
static void __fastcall ruq2_drawn(const U *quad) { rpx_words<0x6a3c00, 9>(quad); }
static void __thiscall ruq2_says(U *on, const U *at, U letters, U a, U b, U c, U d) { h6_note<0x4042f0>((U)(uintptr_t)on, letters, a, b, c, d), rpx_words<0x4042f0, 2>(at), ((float *)on)[0x50 / 4] = (float)(dev_next() % 5000) * 0.3f; }
static U *__fastcall ruq2_language(U **to) { static const char *const ALL[] = {"English", "Korean", "Korea"}; dev_note(0x453630, 1), *to = re_text(re_one_of(ALL)); return (U *)to; }
static U *__fastcall ruq2_film(U **to, U **name) { static const char *const ALL[] = {"", "Movie"}; rtb_note_wide(0x404ba0, *name), *to = re_text(re_one_of(ALL)); return (U *)to; }
static int __stdcall ruq2_windows(U *about) {
    dev_note(0x7000b01, about[0]), about[1] = dev_next() % 4 ? 4 : 3 + dev_next() % 3, about[2] = dev_next() % 3 ? 10 : dev_next() % 100;
    for (U i = 3; i < 0x94 / 4; i++) about[i] = dev_next();
    if (dev_next() % 2) ((uint8_t *)about)[0x15] = 0;
    return 1;
}
static void ruq2_startup(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10400), *arena<U>(0x2c) = 0x10800;
    U *const self = arena<U>(IC_SELF);
    for (U at : std::vector<U>RUQ2_GLOBALS) rpv_global(at) = r.next();
    rpv_global(0x1103c58) = ic_p(RUQ2_GAME), *arena<U>(RUQ2_GAME + 0x50) = ic_p(RUQ2_ON), rpv_global(0xf26148) = (U)(uintptr_t)&ruq2_windows;
    for (U at : {0x12f93ccu, 0x1302388u}) *(float *)(uintptr_t)at = (float)r.range(1, 90) / 64;
    rpv_global(0x12fd554) = ic_p(RUQ2_HEIGHTS), rpv_global(0x12fc498) = ic_p(RUQ2_HEIGHTS + 0x10);
    for (U i = 0; i < 8; i++) *arena<float>(RUQ2_HEIGHTS + i * 4) = (float)r.range(1, 900) * 0.07f;
    rpq_table(RUQ2_ON, 0x10400, {{0xc0, (void *)ruq2_size}, {0x6c, (void *)&h6t<0x7000b02, U, U>}, {0x3c, (void *)&h6t<0x7000b03, U, U, U, U, U, U>}, {0xac, (void *)&h6t<0x7000b04, U, U>}, {0xa4, (void *)&h6t<0x7000b05, U, U>}});
    self[1] = r.range(0, 9) ? (U)r.range(1, 10) : (U)r.range(-1, 12), self[2] = (U)r.range(0, 1), self[3] = (U)r.range(0, 3), self[6] = ic_p(RUQ2_QUAD);
    *arena<float>(IC_SELF + 0x10) = r.range(0, 5) ? (float)r.range(0, 1000) / 1000 : (float)r.range(-1, 2);
    for (U i = 0; i < 4; i++) self[0x100 / 4 + i] = i < 2 || r.range(0, 7) == 0 ? ic_p(RUQ2_FILMS + i * 0x20) : 0;
}
// ---- a walk along a way ----
enum : U { RUW2_BODY = 0x10000, RUW2_SHAPE = 0x10100, RUW2_SPEEDS = 0x10140, RUW2_WAY = 0x10180, RUW2_WORLD = 0x101c0, RUW2_ALL = 0x10240, RUW2_SQUARES = 0x10300, RUW2_STEPS = 0x10400 };
#define RUW2_GLOBALS {0x12f468c}
static float ruw2_near() { return ((float)(int)(dev_next() % 200) - 100) * (dev_next() % 3 ? 0.013f : 0.11f); }
static void __thiscall ruw2_square(U ground, U x, U z, uint8_t *to_x, uint8_t *to_z) { h6_note<0x8bcc90>(ground), dev_note(0x8bcc90, x), dev_note(0x8bcc90, z), *to_x = (uint8_t)(dev_next() % 5 ? 1 : dev_next() % 5), *to_z = (uint8_t)(dev_next() % 5 ? 1 : dev_next() % 5); }
static U __thiscall ruw2_reaches(U self, float *at, const U *to, U speed, U time, const U *size, U most) {
    h6_note<0x7000b10>(self), rpx_words<0x7000b10, 3>((const U *)at), rpx_words<0x7000b10, 3>(to), rpx_words<0x7000b10, 3>(size);
    for (U v : {speed, time, most}) dev_note(0x7000b10, v);
    if (dev_next() % 2) for (U i = 0; i < 3; i++) at[i] += ruw2_near();
    return (dev_next() & ~0xffu) | (dev_next() % 4 == 0);
}
static float __fastcall ruw2_angle(const U *a, const U *b) {   // (the game asks it at times for nothing: its answer is by what it is given alone)
    U all = 17;
    for (U i = 0; i < 3; i++) all = (all * 31 + a[i]) * 31 + b[i];
    return ((float)(int)((all ^ all >> 15) % 100) - 50) / 80;
}
static int __fastcall ruw2_left(const U *a, const U *b) { rpx_words<0xb2e900, 3>(a), rpx_words<0xb2e900, 3>(b); return (int)(dev_next() % 3) - 1; }
static void __fastcall ruw2_middle(U x, U z, float *to_x, float *to_z) { dev_note(0xb66910, x), dev_note(0xb66910, z), *to_x = ruw2_near(), *to_z = ruw2_near(); }
static void ruw2_note_step(U tag, const uint8_t *step) {
    const U *const s = (const U *)step;
    for (U i = 0; i < 0x5c / 4; i++) if (i != 8 && i != 14 && i != 15 && i != 19 && i != 22) dev_note(tag, s[i]);
    dev_note(tag, step[0x20]), dev_note(tag, step[0x58]);
}
static U __thiscall ruw2_turns(U self, const uint8_t *step) { h6_note<0xb668d0>(self), ruw2_note_step(0xb668d0, step); return (dev_next() & ~0xffu) | dev_next() % 2; }
static U __thiscall ruw2_at_middle(U self, const uint8_t *step, const U *to) { h6_note<0xb67560>(self), ruw2_note_step(0xb67560, step), rpx_words<0xb67560, 3>(to); return (dev_next() & ~0xffu) | dev_next() % 2; }
static void __thiscall ruw2_speed(float *self, U body, const uint8_t *step, U how) { h6_note<0xb67700>((U)(uintptr_t)self, body, how), ruw2_note_step(0xb67700, step), self[0x74 / 4] = ruw2_near(); }
static U __thiscall ruw2_moves(U self, U time, U body, const U *to, U how) { h6_note<0xb66ad0>(self, body, how), dev_note(0xb66ad0, time), rpx_words<0xb66ad0, 3>(to); return dev_next() % 3; }
static U __thiscall ruw2_faces(U self, const U *to, U time, U body) { h6_note<0xb64800>(self, body), dev_note(0xb64800, time), rpx_words<0xb64800, 3>(to); return dev_next() % 4; }
static U __thiscall ruw2_way(U self, U time, U body) { h6_note<0xb67960>(self, body), dev_note(0xb67960, time); return dev_next() % 3; }
static void __thiscall ruw2_turned(float *axes, U up, const U *to) { dev_note(0xbed820, up), rpx_words<0xbed820, 3>(to); for (U i = 0; i < 12; i++) if (i % 4 != 3) dev_note(0xbed820, ((U *)axes)[i]), axes[i] = ruw2_near(); }
static U __thiscall ruw2_hits(U self, const U *at, const U *to, const U *size, const U *ahead, U most) { h6_note<0xb621b0>(self), dev_note(0xb621b0, most); for (const U *p : {at, to, size, ahead}) rpx_words<0xb621b0, 3>(p); return (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static void ruw2_walk(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10800), rpv_global(0x12f468c) = r.range(0, 1);
    const auto real = [&r](U at, U count, float each) { for (U i = 0; i < count; i++) *arena<float>(at + i * 4) = (float)r.range(-100, 100) * each; };
    U *const self = arena<U>(IC_SELF);
    rpq_table(IC_SELF, 0x10a00, {{0x54, (void *)ruw2_reaches}});
    real(RUW2_BODY + 0x50, 16, 0.05f), real(RUW2_BODY + 0x80, 3, r.range(0, 1) ? 0.013f : 0.05f), *arena<U>(RUW2_BODY + 0xe4) = ic_p(RUW2_SHAPE);
    if (r.range(0, 7) == 0) *arena<float>(RUW2_BODY + 0x70) = *arena<float>(RUW2_BODY + 0x78) = 0;
    real(RUW2_SHAPE + 8, 3, 0.07f), *arena<U>(RUW2_SHAPE + 4) = ic_p(RUW2_SPEEDS), *arena<U>(RUW2_SPEEDS + 0x14) = ic_p(RUW2_SPEEDS + 0x20), real(RUW2_SPEEDS + 0x20, 2, 0.01f);
    *arena<U>(RUW2_WORLD + 0x54) = r.next();
    const U wide = (U)r.range(1, 4), what = r.next();
    *arena<U>(RUW2_ALL + 0x64) = wide, *arena<U>(RUW2_ALL + 0x68) = (U)r.range(1, 4), *arena<U>(RUW2_ALL + 0x6c) = ic_p(RUW2_SQUARES + 0x600);
    for (U i = 0; i < 16; i++) *arena<U>(RUW2_SQUARES + 0x600 + i * 0x18) = r.range(0, 7) ? what : what + 1;
    self[0xb8 / 4] = r.range(0, 9) ? what : ~0u;
    const U count = r.range(0, 9) ? (U)r.range(1, 5) : (U)r.range(-1, 0);
    self[0x17c / 4] = ic_p(RUW2_WAY), *arena<U>(RUW2_WAY + 4) = ic_p(RUW2_STEPS), *arena<U>(RUW2_WAY + 0xc) = count;
    for (U i = 0; i < 8; i++) real(RUW2_STEPS + i * 0x70 + 0x24, 14, r.range(0, 2) ? 0.013f : 0.09f), *arena<uint8_t>(RUW2_STEPS + i * 0x70 + 0x58) = (uint8_t)r.range(0, 2);
    self[0x158 / 4] = r.range(0, 9) ? (U)r.range(0, 4) : (U)r.range(-1, 6), self[0x180 / 4] = r.range(0, 4) == 0 ? 2 : r.range(0, 19) ? (U)r.range(0, 6) : 7;
    real(IC_SELF + 0x110, 3, 0.05f), real(IC_SELF + 0x160, 3, r.range(0, 2) ? 0.013f : 0.09f), real(IC_SELF + 0x74, 1, 0.05f);
    if (r.range(0, 1)) *arena<float>(IC_SELF + 0x164) = 0;
    if (r.range(0, 3) == 0) *arena<float>(RUW2_BODY + 0x84) = 0;
    *arena<float>(IC_SELF + 0x150) = (float)r.range(0, 20) * 0.1f, *arena<float>(IC_SELF + 0xdc) = (float)r.range(0, 60) / 80, *arena<float>(IC_SELF + 0x1a8) = r.range(0, 1) ? 0 : r.range(0, 9) ? (float)r.range(-5, 90) * 0.01f : 1e-5f;
    *arena<uint8_t>(IC_SELF + 0x184) = r.range(0, 5) == 0, *arena<uint8_t>(IC_SELF + 0xc2) = (uint8_t)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0xbe) = (uint8_t)r.range(0, 1);
    *arena<float>(0x60) = (float)r.range(1, 100) * 0.007f;
}
#else
    {
        const auto with_texts = [](RprStubs stubs) {
            for (const auto &s : RE_TEXTS) if (s.stand_in != (void *)re_alloc) stubs.push_back({s.at, s.stand_in});
            stubs.push_back({0xbcdfc0, (void *)rsw_memory}), stubs.push_back({0xbcdfd0, (void *)rsw_memory});
            return stubs;
        };
        const RprStubs startup = with_texts({{0xbe68a0, (void *)ruq2_picture}, {0x6a3c00, (void *)ruq2_drawn}, {0x4042f0, (void *)ruq2_says}, {0x453630, (void *)ruq2_language}, {0x404ba0, (void *)ruq2_film}, IC_T(bd76b0, U), IC_T(bd6b10, U), IC_T(80a7f0),
            {0x4040f0, (void *)nb_found}, {0xbd1880, (void *)nb_found_gone}});
        Test t{0x4057a0, ruq2_startup, [](void *fn) { return rpw_with_globals(RUQ2_GLOBALS, [&] { return ((void(__fastcall *)(void *))fn)(arena<void>(IC_SELF)), Result{}; }); }};
        t.iterations = 40000;
        h6_with(t, startup, RUQ2_GLOBALS);
        quick(t);

        const RprStubs walk = {{0x40a090, (void *)&rtb_the<0x40a090, RUW2_WORLD>}, {0x800860, (void *)rsw_ready}, {0x494470, (void *)&run2_done<0x494470>}, {0x8bcc90, (void *)ruw2_square}, {0x491140, (void *)&rtb_the<0x491140, RUW2_ALL>}, {0xb615b0, (void *)ruw2_angle},
            {0xb2e900, (void *)ruw2_left}, {0xb66910, (void *)ruw2_middle}, {0xb668d0, (void *)ruw2_turns}, {0xb67560, (void *)ruw2_at_middle}, {0xb67700, (void *)ruw2_speed}, {0xb66ad0, (void *)ruw2_moves}, {0xb64800, (void *)ruw2_faces}, {0xb67960, (void *)ruw2_way},
            {0xbed820, (void *)ruw2_turned}, {0xb621b0, (void *)ruw2_hits}};
        Test t1{0xb67c50, ruw2_walk, [](void *fn) { return rpw_with_globals(RUW2_GLOBALS, [&] { return Result{((U(__thiscall *)(void *, U, void *))fn)(arena<void>(IC_SELF), *arena<U>(0x60), arena<void>(RUW2_BODY))}; }); }};
        t1.iterations = 50000;
        h6_with(t1, walk, RUW2_GLOBALS);
        quick(t1);
    }
#endif
