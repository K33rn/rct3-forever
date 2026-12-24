#if EQUIV_PART == 1
// ---- what a piece does to a train (the train of repeats_z.inc) ----
enum : U { RTA_ASKED = 0x1000, RTA_FOUND = 0x1040, RTA_KIND = 0x1200, RTA_MORE = 0x1400, RTA_STOPS = 0x1500, RTA_WAITS = 0x1600 };
#define RTA_GLOBALS {0x12f5638, 0x12f5544, 0x12f5608}
static U __fastcall rta_line(U self) { dev_note(0x564420, self); return ic_p(RSR_LINE); }
static U __fastcall rta_ride(U self) { dev_note(0x560f80, self); return ic_p(RSR_RIDE); }
static float __fastcall rta_fast(U ride) { dev_note(0x5a15c0, ride); return *arena<float>(0x6c); }
static float __thiscall rta_may(void *self, float fast, float at, float stop) {
    const float all[3] = {fast, at, stop};
    h6_note<0x5606a0>((U)(uintptr_t)self), rpx_words<0x5606a0, 3>(all);
    return dev_next() % 2 ? fast : rpx_float() / 20;
}
static U __fastcall rta_owner(U kind) { dev_note(0xbb4280, kind); return kind + 4; }
static U __fastcall rta_more(U owner) { dev_note(0xbb3e70, owner); return ic_p(RTA_MORE); }
static U __fastcall rta_track(U part) { dev_note(0x7000608, part); return ic_p(RSR_TRACKS + dev_next() % 4 * 0x80); }   // (there always is one)
static void rta_pulled(Rng &r) {
    rsr_train(r);
    for (U i = 0; i < 2; i++) rpq_table(RSR_PIECES + i * 0x200 + 0x40, RSR_TABLES + 0xb0 - 0x94 + 0x10, {{0x94, (void *)rta_track}});
    static const U STATES[] = {0xd, 0xf, 0x34, 0x16, 0x16, 0x1e, 0x22, 0x46, 0}, TRACKS[] = {0, 1, 2, 2, 3, 0x56, 0x57, 0x1d, 5};
    static const float SPEEDS[] = {0, 2, -2, 4, 0.5f, 1, -1};
    rpv_global(0x12f5638) = 0, rpv_global(0x12f5544) = 1, rpv_global(0x12f5608) = 2;
    *arena<U>(IC_SELF + 0x60) = STATES[r.range(0, 8)];
    rsr_ref(r, IC_SELF + 0xdc, ic_p(RSR_LINE), 0, RSR_REFS + 0x40);
    rpq_table(IC_SELF, RSR_TABLES + 0x10, {{0x34, (void *)&h6t<0x7000800, U>}});
    float *const speed = arena<float>(IC_SELF + 0x70);
    if (r.range(0, 4) == 0) *speed = SPEEDS[r.range(0, 6)];
    *arena<float>(0x6c) = r.range(0, 3) ? (float)r.range(1, 60) / 9 : __builtin_fabsf(*speed), arena<U>(0x60)[0] = r.range(0, 20) ? ic_p(RSR_PIECES) : 0;
    for (U k = 1; k < 3; k++) arena<U>(0x60)[k] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    *arena<U>(IC_SELF + 0xbc) = (U)r.range(-1, 3), *arena<U>(IC_SELF + 0x27c) = (U)r.range(0, 3);
    // what it asks, and what is found
    *arena<float>(RTA_ASKED) = (float)r.range(1, 30) / 97, *arena<U>(RTA_ASKED + 0x10) = (U)(r.range(0, 1) ? r.range(0, 3) : r.range(0, 1) ? 12 : r.range(0, 13));
    *arena<uint8_t>(RTA_ASKED + 0x20) = 0, *arena<uint8_t>(RTA_ASKED + 0x28) = (uint8_t)(r.range(0, 3) == 0), *arena<float>(RTA_ASKED + 0x24) = rsr_near(r, 9), *arena<float>(RTA_ASKED + 0x2c) = r.range(0, 5) ? rsr_near(r, 9) : 0;
    *arena<float>(RTA_FOUND + 0xc) = rsr_near(r, 30);
    // the ride's kind, the line's stops
    *arena<U>(RSR_RIDE + 0x6f4) = ic_p(RTA_KIND), *arena<uint8_t>(RTA_MORE + 1) = (uint8_t)(r.range(0, 1) ? r.range(0, 3) : r.range(0, 1) ? 2 : 200);
    *arena<U>(RTA_KIND + 0x184) = r.range(0, 1) ? r.next() : 0, *arena<float>(RTA_KIND + 0x188) = r.range(0, 5) ? rsr_near(r, 12) : r.range(0, 1) ? 0 : *speed, *arena<float>(RTA_KIND + 0x18c) = rsr_near(r, 9), *arena<float>(RTA_KIND + 0x194) = rsr_near(r, 9);
    *arena<U>(RSR_LINE + 0x110) = ic_p(RTA_STOPS), *arena<U>(RSR_LINE + 0x114) = (U)r.range(0, 4), *arena<U>(RSR_LINE + 0x13c) = ic_p(RTA_WAITS);
    for (U i = 0; i < 0x40; i++) *arena<float>(RTA_STOPS + i * 4) = rsr_near(r, 40), *arena<float>(RTA_WAITS + i * 4) = rsr_near(r, 6);
    if (r.range(0, 5) == 0) *arena<float>(RSR_RIDE + 0x3a4) = *arena<float>(0x6c);
    if (r.range(0, 3) == 0) *arena<float>(RSR_RIDE + 0x398) = __builtin_fabsf(*speed);
    for (U i = 0; i < 4; i++) {
        U *const track = arena<U>(RSR_TRACKS + i * 0x80);
        track[4] = TRACKS[r.range(0, 8)], track[6] = r.range(0, 1) ? 0 : (r.next() & ~0x5062u) | (r.range(0, 3) ? 0 : 0x40) | (r.range(0, 3) ? 0 : 0x4000) | (r.range(0, 1) ? 0 : 0x1000) | (r.range(0, 1) ? 0 : 0x20), track[0x12] = r.range(0, 1) ? r.next() : 0;
        track[0x19] = (U)(r.range(0, 2) ? r.range(0, 9) : 7) * (U)r.range(0, 1);
    }
    for (U i = 0; i < 3; i++) *arena<U>(RSR_TRACKS + i * 0x80 + 0xd8) = r.range(0, 1) ? *arena<U>(RSR_TRACKS + i * 0x80 + 0xd8) : 0;   // (in the next one's words)
    U *const car = arena<U>(RSR_CARS);
    *(uint8_t *)&car[0x94] = (uint8_t)(r.range(0, 1) * r.range(1, 255)), *(float *)&car[0x66] = (float)r.range(0, 300) / 7;
}

// ---- the paths drawn ----
enum : U { RTP_DEVICE = 0x10000, RTP_TABLES = 0x10040, RTP_TERRAIN = 0x10240, RTP_LAND = 0x102c0, RTP_WHERE = 0x10300, RTP_SLOT = 0x10320, RTP_BASE = 0x10330, RTP_PLACED = 0x10350, RTP_TYPES = 0x10400, RTP_TILES = 0x10440, RTP_KINDS = 0x10a00, RTP_REFS = 0x10c00,
    RTP_DATA = 0x10d00, RTP_KEPT = 0x10f00, RTP_CORNERS = 0x11000, RTP_ORDER = 0x11200, RTP_MADE = 0x11300, RTP_AT = 0x11400, RTP_MEMORY = 0x11800 };
#define RTP_GLOBALS {0x13d0db8, 0x1400160, 0x1400304, 0x14002fc, 0x1103c58, 0x13063f0, 0x130647c}
template <U AT> static void __fastcall rtp_camera(U it) { dev_note(AT, it), dev_note(AT, rpv_global(0x14002fc)), dev_note(AT, rpv_global(0x1400304)); }
static U __cdecl rtp_terrain() { dev_note(0x40a090, 1); return ic_p(RTP_TERRAIN); }
static void __thiscall rtp_heights(void *land, float *low, float *high) { h6_note<0x7000810>((U)(uintptr_t)land), *low = rpx_float(), *high = rpx_float(); }
static void __thiscall rtp_seen(void *camera, const U *from, const U *to, const U *step, float *begin, float *end) {
    h6_note<0x7000814>((U)(uintptr_t)camera, *(U *)begin, *(U *)end), rpx_words<0x7000814, 3>(from), rpx_words<0x7000814, 3>(to), rpx_words<0x7000814, 3>(step);
    static const float BEGINS[] = {0, -0.5f, 0.25f, 1, 0.5f, 0}, SHORTER[] = {0, 0.25f, 0.5f, 1, 0, 0};
    *begin = BEGINS[dev_next() % 6], *end -= SHORTER[dev_next() % 6];
}
static void __fastcall rtp_changed(U tile) { dev_note(0x725150, tile), dev_note(0x725150, *(U *)(uintptr_t)(tile + 0x18)); }
static U __cdecl rtp_lighting() { dev_note(0x425920, 1); return dev_next(); }
static U __thiscall rtp_place(void *land, void *) { h6_note<0x8bdf80>((U)(uintptr_t)land); return ic_p(RTP_PLACED); }
struct RtpFlags { const uint8_t *all[15]; };
struct RtpMore { const U *one, *most; const uint8_t *all[13]; };
static U __thiscall rtp_begins(void *, const U *sky, RtpFlags flags) { dev_note(0x431070, *sky); for (const uint8_t *f : flags.all) dev_note(0x431070, *f); return dev_next() | 0x80000000; }
static U __thiscall rtp_goes_on(void *, const U *sky, RtpMore more) { dev_note(0x71f340, *sky), dev_note(0x71f340, *more.one), dev_note(0x71f340, *more.most); for (const uint8_t *f : more.all) dev_note(0x71f340, *f); return dev_next() | 0x80000000; }
static void __fastcall rtp_loads(U *kind) { dev_note(0x738d10, (U)(uintptr_t)kind); if (dev_next() % 2) kind[0x1c] = ic_p(RTP_DATA); }
static U __fastcall rtp_corners(U many, U what, U how) { for (U v : {many, what, how}) dev_note(0xbec340, v); return ic_p(RTP_CORNERS); }
static U __fastcall rtp_order(U many, U how) { for (U v : {many, how}) dev_note(0xbffb60, v); return ic_p(RTP_ORDER); }
static U __fastcall rtp_made(U kind, U corners, U order, U a, U b, U c, U d, U e, U f, U g) { for (U v : {kind, corners, order, a, b, c, d, e, f, g}) dev_note(0xbe8fe0, v); return ic_p(RTP_MADE); }
static U __thiscall rtp_opened(void *self, U from, U many, U how) { h6_note<0x7000818>((U)(uintptr_t)self, from, many, how); return dev_next() % 8 ? (U)(uintptr_t)self + 0x10 : 0; }
static void __fastcall rtp_closed(const U *self) { dev_note(0x700081c, (U)(uintptr_t)self); for (U i = 4; i < 0x40; i++) dev_note(0x700081c, self[i]); }
static void rtp_paths(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RTP_MEMORY), *arena<U>(0x2c) = RTP_MEMORY;
    rpv_global(0x13d0db8) = ic_p(RTP_DEVICE), rpv_global(0x1400160) = ic_p(RTP_TABLES), rpv_global(0x1400304) = (U)r.range(0, 7), rpv_global(0x14002fc) = r.next(), rpv_global(0x1103c58) = ic_p(RTP_WHERE) - 0x310, rpv_global(0x13063f0) = 0, rpv_global(0x130647c) = 1;
    *arena<void *>(RTP_TABLES + 0x20) = (void *)rtp_seen;
    rpq_table(RTP_DEVICE, RTP_TABLES + 0x40, {{0x44, (void *)&h6t<0x7000820, U>}, {0xac, (void *)&h6t<0x7000824, U, U>}, {0xb8, (void *)&h6t<0x7000828, U, U>}});
    *arena<U>(RTP_TERRAIN + 0x54) = ic_p(RTP_LAND), rpq_table(RTP_LAND, RTP_TABLES + 0x100, {{0x3c, (void *)rtp_heights}});
    for (U i = 0; i < 4; i++) *arena<float>(RTP_LAND + 0xc + i * 4) = rsr_near(r, 40);
    *arena<U>(RTP_WHERE) = ic_p(RTP_SLOT), *arena<U>(RTP_SLOT) = ic_p(RTP_BASE), *arena<U>(RTP_BASE + 0x14) = ic_p(RTP_KEPT);
    *arena<uint8_t>(RTP_SLOT + 8) = (uint8_t)r.range(0, 3), *arena<uint8_t>(RTP_SLOT + 9) = (uint8_t)(r.range(0, 1) ? r.range(0, 1) : r.range(0, 1) ? r.range(2, 0x7f) : r.range(0x80, 0x82)), *arena<uint16_t>(RTP_SLOT + 0xa) = (uint16_t)r.range(0, 40);
    // the types, each with its tiles
    const U columns = (U)r.range(1, 3), rows = (U)r.range(1, 3);
    *arena<U>(IC_SELF + 0x60) = columns, *arena<U>(IC_SELF + 0x64) = rows, *arena<U>(IC_SELF + 0x68) = ic_p(RTP_TYPES), *arena<U>(IC_SELF + 0x70) = (U)r.range(0, 2), *arena<uint8_t>(IC_SELF + 0x90) = (uint8_t)(r.range(0, 2) == 0);
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    for (U i = 0; i < 2; i++) {
        const U kind = RTP_KINDS + i * 0x100;
        rsr_ref(r, RTP_AT, ic_p(kind), 0, RTP_REFS + i * 0x40), *arena<U>(RTP_REFS + i * 0x40 + 0x34) = ic_p(RTP_AT + 0x40 + i * 0x20), *arena<U>(RTP_AT + 0x50 + i * 0x20) = RTP_AT + 0x100 + i * 0x100 - (RTP_REFS + i * 0x40 + 0x10);   // (another part by the other id)
        *arena<U>(RTP_TYPES + i * 0x20 + 4) = ic_p(RTP_REFS + i * 0x40), *arena<U>(RTP_TYPES + i * 0x20 + 0x14) = ic_p(RTP_TILES + i * 9 * 0x4c);
        for (U part : {kind, RTP_AT + 0x100 + i * 0x100}) {
            for (U at : {0xd4u, 0xd8u, 0x70u}) *arena<U>(part + at) = r.range(0, 3) ? ic_p(RTP_DATA + (U)r.range(0, 9) * 4) : 0;
            if (r.range(0, 1)) *arena<U>(part + 0x74) = 0;
        }
    }
    for (U i = 0; i < 18; i++) {
        U *const tile = arena<U>(RTP_TILES + i * 0x4c);
        *(uint8_t *)&tile[6] = (uint8_t)r.range(0, 1);
        for (U k = 0; k < 3; k++) tile[7 + k] = r.range(0, 2) ? 0 : r.next() | 0x80000000, tile[10 + k * 3] = ic_p(RTP_DATA + (U)r.range(0, 0x3f) * 4), tile[12 + k * 3] = (U)(r.range(0, 3) ? 0 : 1);
    }
    for (U at : {RTP_CORNERS, RTP_ORDER}) rpq_table(at, RTP_TABLES + 0x180, {{0, (void *)&h6t<0x700082c, U>}, {8, (void *)rtp_opened}, {0xc, (void *)rtp_closed}}), *arena<uint16_t>(at + 4) = (uint16_t)r.range(1, 7);
    rpq_table(RTP_MADE, RTP_TABLES + 0x1a0, {{4, (void *)&h6t<0x7000830>}}), *arena<uint16_t>(RTP_MADE + 4) = (uint16_t)r.range(1, 7);
}

// ---- a car's lines ----
enum : U { RTC_BODIES = 0x10000, RTC_TABLES = 0x10100, RTC_RIDERS = 0x10200, RTC_SEATS = 0x10300, RTC_LISTS = 0x10400, RTC_LIGHTS = 0x10700, RTC_REFS = 0x10800, RTC_RIDER = 0x10a00, RTC_MEMORY = 0x11000 };
#define RTC_GLOBALS {0x12f4f94, 0x12f4f98, 0x12f4f9c, 0x12f515c}
static float __thiscall rtc_size(U set, U which) { h6_note<0x4e4a00>(set, which); return dev_next() % 4 ? (float)(dev_next() % 90) / 11 : (float)(dev_next() % 2) - 1; }
static void __thiscall rtc_axes(U lines, const U *matrix, U size) { h6_note<0x481d40>(lines, size), rpx_words<0x481d40, 16>(matrix); }
static void __thiscall rtc_arrow(U lines, const U *from, const U *to, const U *a, const U *b, U gauge) { h6_note<0x481b90>(lines, *a, *b, gauge), rpx_words<0x481b90, 3>(from), rpx_words<0x481b90, 3>(to); }
static void __thiscall rtc_weight(U lines, const U *to, const U *turned, U size) { h6_note<0x481ef0>(lines, (U)(uintptr_t)turned, size), rpx_words<0x481ef0, 3>(to); }
static void __thiscall rtc_bone(void *model, float *placed, U which) { h6_note<0x7000840>((U)(uintptr_t)model, which); for (U i = 0; i < 16; i++) placed[i] = rpx_float(); }
template <U AT> static U __fastcall rtc_of(U it) { dev_note(AT, it); return it + 4; }
static U __thiscall rtc_before(U ride, U car) { h6_note<0x5aa650>(ride, car); return dev_next() % 9 - 1; }
static void rtc_car(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RTC_MEMORY), *arena<U>(0x2c) = RTC_MEMORY;
    rpv_global(0x12f4f94) = r.range(0, 12) ? r.next() | 0x80000000 : 0, rpv_global(0x12f4f98) = (U)r.range(0, 1), rpv_global(0x12f4f9c) = r.next(), rpv_global(0x12f515c) = 1;
    if (r.range(0, 7)) *arena<U>(IC_SELF + 0x188) = rpv_global(0x12f4f9c);
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    const auto body = [&] { return r.range(0, 4) ? ic_p(RTC_BODIES + (U)r.range(0, 1) * 0x80) : 0; };
    for (U i = 0; i < 2; i++) for (U at : {0u, 8u}) rpq_table(RTC_BODIES + i * 0x80 + at, RTC_TABLES, {{8, (void *)rtc_bone}});
    for (U at : {0x418u, 0x41cu, 0x438u, 0x4c8u, 0x558u, 0x5e8u, 0x674u, 0x6c4u}) *arena<U>(IC_SELF + at) = body();
    *arena<U>(IC_SELF + 0x424) = ic_p(RTC_BODIES);
    for (U at : {0x734u, 0x73cu, 0x250u, 0x2c0u, 0x280u, 0x31cu}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, 3) ? r.range(1, 255) : 0);
    for (U at : {0x1b0u, 0x290u, 0x260u, 0x320u, 0x370u}) for (U k = 0; k < 3; k++) *arena<float>(IC_SELF + at + k * 4) = rsr_near(r, 30);
    for (U k = 0; k < 12; k++) *arena<float>(IC_SELF + 0x1c0 + k * 4) = rsr_near(r, 1);
    *arena<U>(IC_SELF + 0x310) = ic_p(RTC_RIDERS), *arena<U>(IC_SELF + 0x314) = (U)r.range(0, 3);
    for (U i = 0; i < 3; i++) rsr_ref(r, RTC_RIDERS + i * 0x1c + 4, r.range(0, 3) ? ic_p(RTC_RIDER + i * 0x100) : 0, 1, RTC_REFS + i * 0x40), *arena<U>(RTC_RIDER + i * 0x100 + 0xf4) = body();
    *arena<U>(IC_SELF + 0x8c0) = (U)r.range(0, 4), *arena<U>(IC_SELF + 0x8c4) = ic_p(RTC_SEATS), *arena<U>(IC_SELF + 0x8b8) = ic_p(RTC_LIGHTS);
    for (U i = 0; i < 4; i++) {
        U *const seat = arena<U>(RTC_SEATS + i * 0x14);
        seat[0] = (U)r.range(-1, 1), seat[3] = (U)r.range(-1, 6), seat[4] = (U)r.range(-1, 2), *arena<U>(RTC_LIGHTS + i * 0xc) = (U)r.range(-1, 6);
    }
    static const uint16_t LISTS[] = {0x90c, 0x914, 0x91c, 0x928, 0x930, 0x938, 0x944, 0x94c, 0x954, 0x964};
    for (U i = 0; i < 10; i++) *arena<U>(IC_SELF + LISTS[i]) = ic_p(RTC_LISTS + i * 0x20), *arena<U>(IC_SELF + LISTS[i] + 4) = (U)r.range(0, 2);
    for (U i = 0; i < 12; i++) *arena<U>(RTC_LISTS + i * 0x20) = (U)r.range(-1, 9), *arena<uint8_t>(RTC_LISTS + i * 0x20 + 0xc) = (uint8_t)r.range(0, 1);
}
#else
    {
        RprStubs pulls = {{0x5dbcd0, (void *)rsr_stop}, {0xbc5090, (void *)rsr_pulls}, {0x5bf000, (void *)&rsr_says<0x5bf000, 2, U, U>}, {0x5a15e0, (void *)&rsr_float<0x5a15e0>}, {0x5a1600, (void *)&rsr_float<0x5a1600>}, {0x5a1610, (void *)&rsr_float<0x5a1610>},
            {0x5a15f0, (void *)&rsr_float<0x5a15f0>}, {0x5a15d0, (void *)&rsr_float<0x5a15d0>}, {0x5a15c0, (void *)rta_fast}, {0x5c0120, (void *)rsr_set}, {0x560f80, (void *)rta_ride}, {0xbb4280, (void *)rta_owner}, {0xbb3e70, (void *)rta_more}, {0x564420, (void *)rta_line},
            {0x5d37d0, (void *)&rsr_float<0x5d37d0>}, {0x5d37b0, (void *)&ic_small<0x5d37b0, 3>}, {0x5606a0, (void *)rta_may}, {0x5ae460, (void *)&rsr_float<0x5ae460>}, {0x5a1dc0, (void *)&rsr_float<0x5a1dc0>}, {0x5dbbf0, (void *)&rsr_says<0x5dbbf0, 3, U, U, U>}};
        Test t{0x568b80, rta_pulled, [](void *fn) {
            return rpw_with_globals(RTA_GLOBALS, [&] {
                const U *const a = arena<U>(0x60);
                return ((void(__thiscall *)(void *, void *, void *, U, U, U, void *))fn)(arena<void>(IC_SELF), arena<void>(RTA_ASKED), arena<void>(RTA_FOUND), a[0], a[1], a[2], arena<void>(RSR_CARS)), Result{};
            });
        }};
        t.iterations = 15000;
        h6_with(t, pulls, RTA_GLOBALS);
        quick(t);

        RprStubs paths = {{0xcd75c0, (void *)&rtp_camera<0xcd75c0>}, {0xcd69c0, (void *)&rtp_camera<0xcd69c0>}, {0x40a090, (void *)rtp_terrain}, {0x800860, (void *)rsw_ready}, {0x725150, (void *)rtp_changed}, {0x425920, (void *)rtp_lighting}, IC_T(9fcaf0), IC_T(9fbf10),
            {0x8bdf80, (void *)rtp_place}, {0x431070, (void *)rtp_begins}, {0x71f340, (void *)rtp_goes_on}, IC_T(cd6480), IC_T(cd63a0, U, U), {0x738d10, (void *)rtp_loads}, IC_T(cc1c60), {0xbec340, (void *)rtp_corners}, {0xbffb60, (void *)rtp_order}, {0xbe8fe0, (void *)rtp_made}};
        Test t1{0x71f4c0, rtp_paths, [](void *fn) { return rpw_with_globals(RTP_GLOBALS, [&] { return ((void(__thiscall *)(void *))fn)(arena<void>(IC_SELF)), Result{}; }); }};
        t1.iterations = 20000;
        h6_with(t1, paths, RTP_GLOBALS);
        quick(t1);

        RprStubs car = {{0x4e4a00, (void *)rtc_size}, IC_T(50bbe0, U, U, U), {0x481560, (void *)rsg_drawer}, {0x481d40, (void *)rtc_axes}, {0x481b90, (void *)rtc_arrow}, {0x481620, (void *)rsg_line}, {0x481ef0, (void *)rtc_weight}, {0x402c40, (void *)rsg_colour},
            {0x510d30, (void *)&rtc_of<0x510d30>}, {0x560f80, (void *)&rtc_of<0x560f80>}, {0x5aa650, (void *)rtc_before}, {0x5aa7a0, (void *)&ic_small<0x5aa7a0, 3, U>}, IC_T(515890, U, U)};
        Test t2{0x515bc0, rtc_car, [](void *fn) { return rpw_with_globals(RTC_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), 7), Result{}; }); }};
        t2.iterations = 20000;
        h6_with(t2, car, RTC_GLOBALS);
        quick(t2);
    }
#endif
