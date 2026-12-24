#if EQUIV_PART == 1
// ---- a car going on ----
enum : U { RTG_TRAIN = 0x10000, RTG_RIDE = 0x10300, RTG_DRIVE = 0x10c00, RTG_LINE = 0x10d00, RTG_PIECES = 0x10e80, RTG_TRACKS = 0x11000, RTG_RIDERS = 0x11500, RTG_OTHERS = 0x11600, RTG_REFS = 0x11c00, RTG_TABLES = 0x11d00, RTG_KIND = 0x12000, RTG_BONES = 0x12180,
    RTG_BODIES = 0x12280, RTG_MODEL = 0x12600, RTG_MEMORY = 0x12800 };
#define RTG_GLOBALS {0x12f537c, 0x12f515c, 0x10ee44c, 0x10ee448, 0x12f50f0, 0x12f50f4, 0x12f50f8, 0x12f5100}
template <U AT> static void rtg_note_turned(const U *turned) { for (U i = 0; i < 12; i++) if (i % 4 != 3) dev_note(AT, turned[i]); }
template <U AT, U THERE> static U __fastcall rtg_its(U self) { dev_note(AT, self); return ic_p(THERE); }
static U rtg_piece() { return dev_next() % 7 ? ic_p(RTG_PIECES + dev_next() % 2 * 0x60) : 0; }
template <U AT> static U __fastcall rtg_on(U self) { dev_note(AT, self); return rtg_piece(); }
static U __thiscall rtg_found(U line, U place, U known, U *point, U *turned, U *piece, U size, U a, U b, U c, U d, U e) {
    h6_note<0x5da220>(line, place, known, *piece, size, a, b, c, d, e), dev_note(0x5da220, (U)(uintptr_t)point), dev_note(0x5da220, (U)(uintptr_t)turned);
    for (U i = 0; i < 12; i++) if (i % 4 != 3) turned[i] = *(U *)&(const float &)(rpx_float() / 40);
    for (U i = 0; i < 3; i++) point[i] = *(U *)&(const float &)(rpx_float() / 3);
    turned[12] = dev_next() % 102, *piece = ic_p(RTG_PIECES + dev_next() % 2 * 0x60);
    return (dev_next() & ~0xffu) | (dev_next() % 20 != 0);
}
static void __thiscall rtg_becomes(U *self, U state) { h6_note<0x525a50>((U)(uintptr_t)self, state); if (dev_next() % 2) self[0xe1] = state; }
static void __thiscall rtg_turns(float *turned, U angle) { rtg_note_turned<0xbeddc0>((U *)turned), dev_note(0xbeddc0, angle), dev_note(0xbeddc0, ((U *)turned)[12]); for (U i = 0; i < 12; i++) if (i % 4 != 3) turned[i] = rpx_float() / 40; }
template <U AT, bool ALONG> static void __thiscall rtg_square(float *turned, const U *a, const U *b) {
    if (!ALONG) rtg_note_turned<AT>((U *)turned), dev_note(AT, (U)((const float *)a - turned)), dev_note(AT, (U)((const float *)b - turned));
    rpx_words<AT, 3>(a), rpx_words<AT, ALONG ? 4 : 3>(b);
    for (U i = 0; i < 12; i++) if (i % 4 != 3) turned[i] = rpx_float() / 40;
    if (ALONG) ((U *)turned)[12] = 0;
}
static U __thiscall rtg_other(U self, U i) { h6_note<0x510d90>(self, i); return ic_p(RTG_OTHERS + i % 3 * 0x200); }
static void __thiscall rtg_leans(U self, const U *centre, const U *turned, U gain) { h6_note<0x50b9b0>(self, gain), rpx_words<0x50b9b0, 3>(centre), rtg_note_turned<0x50b9b0>(turned); }
static void __thiscall rtg_shifts(U *self, U gain, U track) { h6_note<0x50b690>((U)(uintptr_t)self, gain, track), self[0xf1] = dev_next() % 4, ((float *)self)[0xf2] = rpx_float(); }
static void __thiscall rtg_shape(U body, const U *whole) { h6_note<0x869400>(body), rpx_words<0x869400, 16>(whole); }
static void __thiscall rtg_tracked(U track, U self, U dt, U at, U back, U gain, const U *centre, const U *turned, U point, U piece, U last) {
    h6_note<0x516e90>(track, self, dt, at, back, gain, point, piece, last), rpx_words<0x516e90, 3>(centre), rtg_note_turned<0x516e90>(turned), dev_note(0x516e90, turned[12]);
}
static U *__thiscall rtg_bone(U frame, U *, U bone) { h6_note<0x7000870>(frame, bone); return arena<U>(RTG_BONES + dev_next() % 4 * 0x40); }
static void __thiscall rtg_hooked(U self, const U *place, const U *turned) { h6_note<0x5079b0>(self), rpx_words<0x5079b0, 3>(place), rtg_note_turned<0x5079b0>(turned), dev_note(0x5079b0, turned[12]); }
static U __thiscall rtg_rides(U rider, U dt, const U *place, const U *turned, const U *going, U piece, U gain, U at, U track) {
    h6_note<0x7000874>(rider, dt, piece, gain, at, track), rpx_words<0x7000874, 3>(place), rpx_words<0x7000874, 3>(going), rtg_note_turned<0x7000874>(turned), dev_note(0x7000874, turned[12]);
    return (dev_next() & ~0xffu) | (dev_next() % 8 != 0);
}
static void __thiscall rtg_middles(U self, U dt, U piece, U was, U at, U gain, const U *middle, U pushed) { h6_note<0x526100>(self, dt, piece, was, at, gain, pushed), rpx_words<0x526100, 4>(middle); }
static U __fastcall rtg_track(U part) { dev_note(0x7000878, part); return ic_p(RTG_TRACKS + dev_next() % 4 * 0x140); }
static void rtg_car(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RTG_MEMORY), *arena<U>(0x2c) = RTG_MEMORY;
    rpv_global(0x12f537c) = 0, rpv_global(0x12f515c) = 1;
    float *const args = arena<float>(0x60);
    args[0] = r.range(0, 9) ? (float)r.range(1, 40) / 97 : 0, args[1] = rsr_near(r, 60), ((U *)args)[2] = (r.next() & ~0xffu) | (U)r.range(0, 1), args[3] = rsr_near(r, 3), ((U *)args)[4] = r.next();
    *(float *)&rpv_global(0x10ee44c) = r.range(0, 1) ? args[0] : 0.5f, rpv_global(0x10ee448) = r.next(), rpv_global(0x12f5100) = (U)r.range(0, 3);
    for (U i = 0; i < 3; i++) *(float *)&rpv_global(0x12f50f0 + i * 4) = rsr_near(r, 9);
    const auto part = [&](U at) -> float & { return *arena<float>(IC_SELF + at); };
    const auto flag = [&](U at, int one_in) { *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(1, one_in) == 1 ? r.range(1, 255) : 0); };
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    rsr_ref(r, IC_SELF + 0x16c, ic_p(RTG_TRAIN), 0, RTG_REFS);
    static const U TRAIN_STATES[] = {0x1e, 0x13, 0xd, 0x1e}, STATES[] = {4, 5, 6, 7, 4}, RIDES[] = {3, 7, 8, 0xc, 2, 7}, TRACKS[] = {0x1a, 0x42, 0x56, 0x57, 3, 0x1a};
    *arena<U>(RTG_TRAIN + 0x60) = TRAIN_STATES[r.range(0, 3)], *arena<uint8_t>(RTG_TRAIN + 0x1c0) = (uint8_t)r.range(0, 1), *arena<uint8_t>(RTG_TRAIN + 0x278) = (uint8_t)r.range(0, 1);
    *arena<U>(RTG_RIDE + 0x38c) = RIDES[r.range(0, 5)], *arena<U>(RTG_RIDE + 0x6f4) = ic_p(RTG_DRIVE), *arena<uint8_t>(RTG_RIDE + 0x86d) = (uint8_t)r.range(0, 1), *arena<float>(RTG_DRIVE + 0x8c) = rsr_near(r, 3);
    *arena<float>(RTG_LINE + 0x108) = (float)r.range(20, 70);
    for (U i = 0; i < 2; i++) rpq_table(RTG_PIECES + i * 0x60 + 0x40, RTG_TABLES, {{0x94, (void *)rtg_track}});
    for (U i = 0; i < 4; i++) {
        U *const track = arena<U>(RTG_TRACKS + i * 0x140);
        track[4] = TRACKS[r.range(0, 5)], track[6] = (r.next() & ~0x410002u) | (r.range(0, 1) ? 0x10000 : 0) | (r.range(0, 1) ? 0x400000 : 0) | (r.range(0, 1) ? 2 : 0), track[0x39] = (U)r.range(0, 4), track[0x47] = (U)r.range(-1, 3);
        for (U k = 0; k < 3; k++) ((float *)track)[0x2f + k] = rsr_near(r, 8);
    }
    // itself
    *arena<U>(IC_SELF + 0x384) = STATES[r.range(0, 4)], *arena<U>(IC_SELF + 0x3c4) = (U)r.range(-1, 3);
    for (U at : {0x3b0u, 0x3b1u, 0x3ccu, 0x3cdu}) flag(at, 3);
    for (U at : {0x250u, 0x2c0u, 0x744u}) flag(at, 2);
    for (U at : {0x3bcu, 0x3c0u, 0x3c8u, 0x3d0u, 0x3d4u, 0x194u, 0x198u, 0x74cu, 0x750u, 0x754u, 0x780u, 0x784u, 0x788u, 0x3a0u, 0x3a4u, 0x3a8u, 0x290u, 0x294u, 0x298u}) part(at) = rsr_near(r, 4);
    for (U at : {0x3b4u, 0x3b8u}) part(at) = rsr_near(r, 60);
    for (U at : {0x438u, 0x4c8u, 0x558u, 0x5e8u, 0x674u, 0x6c4u, 0x418u}) *arena<U>(IC_SELF + at) = r.range(0, 1) ? r.next() | 0x80000001 : 0;
    *arena<U>(IC_SELF + 0x404) = r.range(0, 1) ? ic_p(RTG_MODEL) : 0, *arena<U>(IC_SELF + 0x414) = ic_p(RTG_KIND), *arena<U>(IC_SELF + 0x420) = ic_p(RTG_MODEL + 0x100);
    rpq_table(IC_SELF, RTG_TABLES + 0x100, {{0x20, (void *)&h6t<0x700087c, U>}});
    rpq_table(RTG_MODEL + 0x100, RTG_TABLES + 0x140, {{8, (void *)rtg_bone}});
    *arena<uint8_t>(RTG_KIND + 9) = (uint8_t)r.range(0, 5), *arena<U>(RTG_KIND + 0x3c) = (U)r.range(0, 1), *arena<U>(RTG_KIND + 0xcc) = (U)r.range(2, 3), *arena<U>(RTG_KIND + 0xd0) = (U)r.range(2, 3), *arena<U>(RTG_KIND + 0x100) = (U)r.range(0, 2);
    for (U i = 0; i < 4 * 16; i++) *arena<float>(RTG_BONES + i * 4) = rsr_near(r, 5);
    // its riders, who are also the ones before
    *arena<U>(IC_SELF + 0x310) = ic_p(RTG_RIDERS), *arena<U>(IC_SELF + 0x314) = (U)r.range(0, 3);
    for (U i = 0; i < 3; i++) {
        const U rider = RTG_OTHERS + i * 0x200, body = RTG_BODIES + i * 0x100;
        rsr_ref(r, RTG_RIDERS + i * 0x1c + 4, ic_p(rider), 1, RTG_REFS + 0x40 + i * 0x40);
        rpq_table(rider, RTG_TABLES + 0x180, {{0x20, (void *)&h6t<0x7000880, U>}, {0x30, (void *)rtg_rides}, {0x48, (void *)&rsr_says<0x7000884, 4>}});
        *arena<U>(rider + 0x1c8) = (U)r.range(2, 3), *arena<U>(rider + 0xf4) = ic_p(body);
        for (U k = 0; k < 3; k++) *arena<float>(rider + 0x1f0 + k * 4) = rsr_near(r, 5), *arena<float>(rider + 0x170 + k * 4) = rsr_near(r, 5);
        for (U k = 0; k < 16; k++) *arena<float>(body + 0x60 + k * 4) = rsr_near(r, 5);
    }
}
// ---- an animal's step ----
enum : U { RTA2_BOX = 0x10000, RTA2_SIZE = 0x10100, RTA2_KIND = 0x10140, RTA2_BONE = 0x101c0, RTA2_TOYS = 0x10240, RTA2_TOY_KINDS = 0x10440, RTA2_REFS = 0x10580, RTA2_TABLES = 0x10640, RTA2_MEMORY = 0x10700 };
#define RTA2_GLOBALS {0x13417cc, 0x1306cd0, 0x13ceee8}
static const char *const RTA2_NAMES[] = {"commence output", "hungry joe", "thirsty bob", "mustafa p", "rick griffiths", "happy camper", "sad panda", "outta here", "outta here slower", "joe", ""};
static U **__fastcall rta2_name(U **to, U name) { dev_note(0xcd27d0, name), *to = re_text(RTA2_NAMES[*arena<U>(0x64)]); return to; }
static void __fastcall rta2_news(U self, U how, U none) { for (U v : {self, how & 0xff, none}) dev_note(0xb4bea0, v); }
static U __fastcall rta2_age(U self) { dev_note(0xb34b10, self); return dev_next() % 5; }
static U __thiscall rta2_guests(void *self, U a) { h6_note<0x7b6180>((U)(uintptr_t)self, a), rpv_global(0x1306cd0) = (U)(uintptr_t)self; return 0; }
static float __fastcall rta2_reach(U fierce) { dev_note(0xcdf060, fierce); return rpx_float(); }
static void __thiscall rta2_asked(U guests, const U *point, U reach, const U *who) { h6_note<0x7bb470>(guests, reach, who[0], who[0x41], who[0x42]), rpx_words<0x7bb470, 3>(point); }
static float __thiscall rta2_figure(U self, U which) { h6_note<0xb3d250>(self, which); return rpx_float(); }
static U __fastcall rta2_square(const U *point) { rpx_words<0xb34950, 3>(point); return dev_next(); }
static void __thiscall rta2_walks(U all, U self, const U *low, const U *high) { h6_note<0xb71b90>(all, self), rpx_words<0xb71b90, 3>(low), rpx_words<0xb71b90, 3>(high); }
static U *__thiscall rta2_refers(U *to, U object) { dev_note(0x40f6e0, object); for (U i = 0; i < 5; i++) to[i] = object + i; return to; }
struct Rta2Five { U all[5]; };
static void __fastcall rta2_message(const char *name, U none, Rta2Five who) { ra_letters(0x620470, name), dev_note(0x620470, none); for (U v : who.all) dev_note(0x620470, v); }
static void rta2_animal(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RTA2_MEMORY), *arena<U>(0x2c) = RTA2_MEMORY;
    rpv_global(0x13417cc) = 0, rpv_global(0x1306cd0) = r.range(0, 1) ? r.next() | 1 : 0, rpv_global(0x13ceee8) = r.next();
    const auto part = [&](U at) -> float & { return *arena<float>(IC_SELF + at); };
    const auto flag = [&](U at, int one_in) { *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(1, one_in) == 1 ? r.range(1, 255) : 0); };
    const float dt = (float)r.range(1, 40) / 37;
    *arena<float>(0x60) = dt, *arena<U>(0x64) = (U)(r.range(0, 2) ? r.range(0, 8) : r.range(9, 10));
    for (U at : {0x228u, 0xfcu, 0x190u, 0xfeu, 0x14cu}) flag(at, 2);
    for (U at : {0xacu, 0x1f4u, 0xffu}) flag(at, 5);
    *arena<U>(IC_SELF + 0x234) = (U)r.range(-1, 2), *arena<U>(IC_SELF + 0xe8) = (U)r.range(0, 5), *arena<U>(IC_SELF + 0xa8) = r.next() & (r.range(0, 1) ? ~8u : ~0u);
    for (U at : {0x22cu, 0x230u}) part(at) = (float)r.range(0, 90) / 7;
    for (U at : {0x130u, 0x134u, 0x138u, 0x13cu, 0x140u, 0x144u, 0x148u, 0x150u}) part(at) = r.range(0, 5) ? (float)r.range(0, 100) / 99 : (float)r.range(-10, 120) / 99;
    part(0x168) = r.range(0, 2) ? dt - (float)r.range(0, 9) / 9 : dt + 1, part(0x1f8) = r.range(0, 1) ? (float)r.range(20, 40) / 11 : 1;
    part(0xf4) = r.range(0, 1) ? 360 + (float)r.range(-30, 30) / 37 : r.range(0, 1) ? 720 + (float)r.range(-30, 30) / 37 : (float)r.range(0, 700);
    *arena<U>(RTA2_BOX + 0xe4) = ic_p(RTA2_SIZE);
    for (U at : {RTA2_SIZE + 0xc, RTA2_SIZE + 0x10, RTA2_BOX + 0x80, RTA2_BOX + 0x84, RTA2_BOX + 0x88, RTA2_BONE + 0x30, RTA2_BONE + 0x34, RTA2_BONE + 0x38}) *arena<float>(at) = rsr_near(r, 30);
    *arena<U>(RTA2_KIND + 0x4c) = (U)r.range(0, 4);
    rpq_table(IC_SELF, RTA2_TABLES, {{0, (void *)&h6t<0x7000890, U>}});
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    part(0x18c) = (float)r.range(0, 60) / 9;
    for (U i = 0; i < 2; i++) {
        const U toy = RTA2_TOYS + i * 0x100, kind = RTA2_TOY_KINDS + i * 0x80;
        rsr_ref(r, IC_SELF + (i ? 0x1b4 : 0x198), r.range(0, 4) ? ic_p(toy) : 0, 0, RTA2_REFS + i * 0x40);
        *arena<uint8_t>(toy + 0xc8) = (uint8_t)r.range(0, 1), *arena<U>(toy + 0xcc) = ic_p(kind), *arena<float>(kind + 0x4c) = r.range(0, 1) ? (part(0x18c) + dt / 2) * 4 : (float)r.range(0, 30) / 5;
    }
}
#else
    {
        const RprStubs car = {{0x564420, (void *)&rtg_its<0x564420, RTG_LINE>}, IC_T(5d4870), {0x560f80, (void *)&rtg_its<0x560f80, RTG_RIDE>}, IC_T(bb4280), IC_T(bb3e70), {0x5120f0, (void *)&rtg_on<0x5120f0>}, {0x512160, (void *)&rtg_on<0x512160>}, {0x512080, (void *)&rtg_on<0x512080>},
            {0x5d97a0, (void *)&rsr_says<0x5d97a0, 2>}, IC_T(562f70), {0x5da220, (void *)rtg_found}, {0x5e0350, (void *)&ic_small<0x5e0350, 20, U, U, U, U, U>}, {0x525a50, (void *)rtg_becomes}, {0xbeddc0, (void *)rtg_turns}, {0xbedac0, (void *)&rtg_square<0xbedac0, false>},
            {0x40b190, (void *)&rtg_square<0x40b190, true>}, {0x50b610, (void *)&rsr_says<0x50b610, 2>}, {0x510d90, (void *)rtg_other}, {0x50b9b0, (void *)rtg_leans}, {0x5c1590, (void *)&rsr_says<0x5c1590, 2>}, IC_T(512250), IC_T(511130, U), {0x50b690, (void *)rtg_shifts},
            {0x576b00, (void *)&rsr_float<0x576b00>}, {0x869400, (void *)rtg_shape}, IC_T(868000, U), {0x516e90, (void *)rtg_tracked}, {0x5079b0, (void *)rtg_hooked}, IC_T(513a60, U, U), IC_T(510e00, U, U, U, U), IC_T(51a5c0, U, U, U, U, U), {0x526100, (void *)rtg_middles},
            IC_T(524220, U, U, U, U, U), IC_T(5268e0, U, U, U, U, U), IC_T(519ef0, U, U, U, U, U), IC_T(50bf80)};
        Test t{0x5274b0, rtg_car, [](void *fn) {
            return rpw_with_globals(RTG_GLOBALS, [&] {
                const U *const a = arena<U>(0x60);
                return ((void(__thiscall *)(void *, U, U, U, U, U, void *, void *, void *))fn)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4], arena<void>(0x80), arena<void>(0x88), arena<void>(0x90)), Result{};
            });
        }};
        t.iterations = 30000;
        h6_with(t, car, RTG_GLOBALS);
        quick(t);

        RprStubs animal = {{0xcd27d0, (void *)rta2_name}, {0xb4aee0, (void *)&ic_small<0xb4aee0, 2>}, {0xb4bea0, (void *)rta2_news}, {0xb34b10, (void *)rta2_age}, IC_T(b3b230), IC_T(b462f0, U), {0xb44910, (void *)&rtg_its<0xb44910, RTA2_BOX>}, {0xb44cd0, (void *)&rtg_its<0xb44cd0, RTA2_KIND>},
            {0xb448b0, (void *)&rtg_its<0xb448b0, RTA2_BONE>}, {0xb35330, (void *)&rsr_says<0xb35330, 2>}, {0x7b6180, (void *)rta2_guests}, {0xcdf060, (void *)rta2_reach}, {0x7bb470, (void *)rta2_asked}, {0xb34950, (void *)rta2_square}, IC_T(b3ad10, U), {0xb71b90, (void *)rta2_walks},
            {0xb3d250, (void *)rta2_figure}, {0x40f6e0, (void *)rta2_refers}, {0x620470, (void *)rta2_message}, {0x452800, (void *)&ic_small<0x452800, 3>}, IC_T(9d4e50, U, U), {0xbcdfc0, (void *)rsw_memory}, {0xbcdfd0, (void *)rsw_memory}};
        for (const auto &s : RE_TEXTS) if (s.stand_in != (void *)re_alloc) animal.push_back({s.at, s.stand_in});
        Test t1{0xb3ec30, rta2_animal, [](void *fn) { return rpw_with_globals(RTA2_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)), Result{}; }); }};
        t1.iterations = 30000;
        h6_with(t1, animal, RTA2_GLOBALS);
        quick(t1);
    }
#endif
