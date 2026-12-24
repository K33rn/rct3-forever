#if EQUIV_PART == 1
// ---- the surface of some water ----
enum : U { RSW_TERRAIN = 0x10000, RSW_LAND = 0x10080, RSW_HALVES = 0x10100, RSW_WHERE = 0x10300, RSW_CORNERS = 0x10400, RSW_WATCH = 0x10700, RSW_SQUARES = 0x10800, RSW_MEMORY = 0x12400 };
#define RSW_GLOBALS {0x1311650, 0x133a2cc, 0x133a2d0, 0x133a2d4}
static void *rsw_take(U size) { U &next = *arena<U>(0x2c); void *const p = arena<void>(next); next += (size + 15) & ~15u; return p; }   // (all that is asked for)
static void *__cdecl rsw_memory(U size) { dev_note(0xbcdfc0, size); return rsw_take(size); }
static U __thiscall rsw_terrain(void *self, U a, U b, U c) { h6_note<0x8d63a0>((U)(uintptr_t)self, a, b, c), rpv_global(0x1311650) = ic_p(RSW_TERRAIN); return 0; }
static U __fastcall rsw_ready(U it) { dev_note(0x800860, it); return dev_next(); }
static void __thiscall rsw_begins(U *self, U level, U land, U room) { h6_note<0x937930>(0, level, land, room), self[4] = ic_p(RSW_CORNERS); for (U at : {0x20u, 0x28u, 0x2cu}) dev_note(0x937930, *arena<U>(IC_SELF + at)); }
static U rsw_corner() { return (dev_next() & ~0xffffu) | dev_next() % (dev_next() % 3 ? 32 : 2); }
static U __thiscall rsw_crossed(U *self, const U *place, U a, U b, U c, U d) { h6_note<0x938b70>(self[4], a & 0xff, b & 0xff, c & 0xff, d & 0xff), rpx_words<0x938b70, 3>(place); return rsw_corner(); }
static U __thiscall rsw_at(U *self, U x, U z) { h6_note<0x938cd0>(self[4], x & 0xff, z & 0xff); return rsw_corner(); }
static void __thiscall rsw_grows(U *all, U room) {
    dev_note(0x417a20, all[0]), dev_note(0x417a20, all[1]), dev_note(0x417a20, room);
    U *const more = (U *)rsw_take(room * 0x10);
    for (U i = 0; i < room * 4; i++) more[i] = i < all[1] * 4 ? ((U *)(uintptr_t)all[0])[i] : 0;
    all[0] = (U)(uintptr_t)more, all[1] = room;
}
static void __thiscall rsw_keeps(void *self, U *all, U *count, U corner) {
    h6_note<0x90ceb0>((U)(uintptr_t)self, all[0], count[0], corner);
    if (count[0] < all[1] && dev_next() % 4) *(U *)(uintptr_t)(all[0] + count[0]++ * 0x10) = corner;
}
static U __thiscall rsw_goes_on(void *self, U half, const U *which) { h6_note<0x90c2a0>((U)(uintptr_t)self, half, which[0]); return (dev_next() & ~0xffu) | dev_next() % 2; }
static U __thiscall rsw_drawn(U *self, const U *from, const U *size) { dev_note(0x9384a0, self[4]), rpx_words<0x9384a0, 2>(from), rpx_words<0x9384a0, 2>(size); return dev_next(); }
static U __thiscall rsw_listed(U *self, U *count) { h6_note<0x938030>(self[4], (U)(uintptr_t)count), *count = dev_next(); return dev_next(); }
static float __fastcall rsw_size(U self) { dev_note(0x90c170, self); return rpx_float(); }
static void __fastcall rsw_ended(const U *self) { dev_note(0x937a00, self[4]); }
static void __fastcall rsw_indexed(const U *self) { dev_note(0x937e90, self[4]); }
static U __thiscall rsw_told(void *self, U water, const U *points, U count, U with) {
    h6_note<0x7000500>((U)(uintptr_t)self, water, points[0], points[1], count, with);
    for (U i = 0; i < count; i++) for (U k = 0; k < 3; k++) dev_note(0x7000500, *(U *)(uintptr_t)(points[0] + i * 0x10 + k * 4));
    return dev_next();
}
static U __fastcall rsw_let_go(U self) { dev_note(0x7000504, self); return 0; }
static void rsw_water(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x12400), *arena<U>(0x2c) = RSW_MEMORY;
    rpv_global(0x1311650) = r.range(0, 4) ? ic_p(RSW_TERRAIN) : 0;
    for (U at : {0x133a2ccu, 0x133a2d0u, 0x133a2d4u}) rpv_global(at) = r.next();
    *arena<U>(RSW_TERRAIN + 0x54) = ic_p(RSW_LAND);
    *arena<uint8_t>(RSW_LAND + 4) = (uint8_t)r.range(1, 4), *arena<U>(RSW_LAND + 0x24) = ic_p(RSW_SQUARES);
    for (U at : {0xcu, 0x10u, 0x14u, 0x18u}) *arena<float>(RSW_LAND + at) = (float)r.range(-900, 900) / 7;
    for (U i = 0; i < 268 * 6; i++) *arena<float>(RSW_SQUARES + i * 4) = (float)r.range(-6, 6) / 3;
    *arena<float>(IC_SELF + 0x30) = (float)r.range(-6, 6) / (r.range(0, 1) ? 3 : 7);
    const int many = r.range(0, 5), first = r.range(0, 2);
    *arena<U>(IC_SELF) = ic_p(RSW_WHERE), *arena<U>(IC_SELF + 0x18) = (U)first, *arena<U>(IC_SELF + 0x1c) = (U)(first + many);
    *arena<U>(IC_SELF + 0x10) = *arena<U>(IC_SELF + 4) - (U)r.range(0, 9);
    for (int i = 0; i < many; i++) {
        const U half = RSW_HALVES + (U)i * 0x18;
        *arena<U>(RSW_WHERE + (U)(first + i) * 4) = r.range(0, 6) ? ic_p(half) : 0;
        *arena<uint8_t>(half) = (uint8_t)(r.range(0, 9) ? r.range(0, 3) : 255), *arena<uint8_t>(half + 1) = (uint8_t)r.range(0, 3), *arena<uint8_t>(half + 2) = (uint8_t)r.range(0, 1);
        *arena<U>(half + 0x14) = (U)(r.range(0, 9) ? r.range(1, 7) : r.range(0, 9));
    }
    *arena<U>(IC_SELF + 0x20) = r.range(0, 2) ? ic_p(RSW_WATCH) : 0, *arena<U>(RSW_WATCH) = ic_p(RSW_WATCH + 0x20), *arena<uint16_t>(RSW_WATCH + 4) = (uint16_t)r.range(0, 2);
    rpq_table(RSW_WATCH, RSW_WATCH + 0x20, {{4, (void *)rsw_let_go}});
    if (r.range(0, 5) == 0) *arena<U>(IC_SELF + 0x24) = 0;
    const int watch = r.range(0, 3);
    *arena<U>(IC_SELF + 0x58) = ic_p(RSW_WATCH + 0x40);
    for (int i = 0; i <= watch; i++) {
        U *const node = arena<U>(RSW_WATCH + 0x40 + (U)i * 0x10);
        node[0] = i < watch ? ic_p(RSW_WATCH + 0x50 + (U)i * 0x10) : 0, node[2] = ic_p(RSW_WATCH + 0x90 + (U)i * 4), node[3] = 0;
        *arena<U>(RSW_WATCH + 0x90 + (U)i * 4) = ic_p(RSW_WATCH + 0xa0);
    }
    *arena<void *>(RSW_WATCH + 0xa0) = (void *)rsw_told;
}
// ---- a train ----
enum : U {
    RSR_RIDE = 0x10000, RSR_KIND = 0x10700, RSR_SETTINGS = 0x10880, RSR_LINE = 0x10900, RSR_PIECES = 0x10a80, RSR_TRACKS = 0x10e80, RSR_ON_IT = 0x11100, RSR_ARRAY = 0x11300, RSR_CARS = 0x11400, RSR_REFS = 0x13200, RSR_TABLES = 0x13700,
    RSR_MEMORY = 0x13900
};
#define RSR_GLOBALS {0x12f50d4, 0x12f5544, 0x12f5608, 0x10ee9a4}
static U __fastcall rsr_class(U object) { dev_note(0x7000600, object); return object + 4; }
// a reference's holder: its part kept already, or to be found by its handle (a block of 0x40 bytes: the handle, the object, its class, the class's parts)
static void rsr_ref(Rng &r, U holder, U part, U id, U block) {
    U *const b = arena<U>(block), *const h = arena<U>(holder);
    const bool is_kept = r.range(0, 2) != 0;
    h[0] = ic_p(block), h[4] = is_kept ? part : r.next(), *(uint8_t *)&h[5] = is_kept;
    b[3] = part ? ic_p(block + 0x10) : 0, b[4] = ic_p(RSR_TABLES), b[10] = ic_p(block + 0x30), b[11] = 3, b[12] = b[13] = b[14] = 0, b[12 + id] = ic_p(block + 0x2c), b[15] = part - ic_p(block + 0x10);
}
static float rsr_near(Rng &r, float most) { return (float)r.range(-100, 100) * most / 100; }
static U rsr_piece() { return ic_p(RSR_PIECES + dev_next() % 2 * 0x200); }
template <U AT, U ONE_IN, class... A> static U __thiscall rsr_says(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, a...); return (dev_next() & ~0xffu) | (dev_next() % ONE_IN == 0); }
template <U AT> static float __fastcall rsr_float(U self) { dev_note(AT, self); return rpx_float() / 9; }
static U __fastcall rsr_line(U self) { dev_note(0x564420, self); return ic_p(RSR_LINE); }
static U __fastcall rsr_closed(U line) { dev_note(0x5d97a0, line); return (dev_next() & ~0xffu) | *arena<uint8_t>(0x64); }
static void __thiscall rsr_becomes(U *self, U state) { h6_note<0x7000604>((U)(uintptr_t)self, state); if (dev_next() % 2) self[0x18] = state == 0x33 ? 0x33 : dev_next() % 3 ? 0xd : 0; }
static U __thiscall rsr_hit(void *self, U place, U known, U *hit, float *turned, U *piece, U size, U a, U b, U c, U d, U e) {
    h6_note<0x5da220>((U)(uintptr_t)self, place, known, hit[3], size, a, b, c, d, e);
    for (U i = 0; i < 13; i++) if (i % 4 != 3) dev_note(0x5da220, ((U *)turned)[i]), turned[i] = rpx_float();
    hit[3] = dev_next() & 0x3fffffff, *piece = rsr_piece();
    return (dev_next() & ~0xffu) | (dev_next() % 4 != 0);
}
static U *__thiscall rsr_refers(U *made, U piece) { dev_note(0x4ea450, piece), made[0] = piece; return made; }
static U __thiscall rsr_assigned(U *slot, const U *from) { h6_note<0x4e6410>((U)(uintptr_t)slot, from[0]), slot[5] = dev_next() % 5 ? from[0] : 0, *(uint8_t *)&slot[6] = 1; return (U)(uintptr_t)slot; }
static void __fastcall rsr_ref_gone(const U *made) { dev_note(0x40f730, made[0]); }
static U __thiscall rsr_stop(void *self, float *at) { h6_note<0x5dbcd0>((U)(uintptr_t)self, *(U *)at), *at = rpx_float(); return (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __stdcall rsr_passes(U a, U b, U c, U d) { for (U v : {a, b, c, d}) dev_note(0x59a1e0, v); return (dev_next() & ~0xffu) | dev_next() % 2; }
static U __thiscall rsr_car(void *self, U which) { h6_note<0x561240>((U)(uintptr_t)self, which); return ic_p(RSR_CARS + which * 0x760); }
static U __thiscall rsr_on_it(void *car, U which) { h6_note<0x510d90>((U)(uintptr_t)car, which); return *arena<U>(0x68); }
static void __thiscall rsr_mode(U *car, U mode) { h6_note<0x525a50>((U)(uintptr_t)car, mode); if (dev_next() % 2) car[0xe1] = mode; }
static void __thiscall rsr_moves(void *car, U time, U place, U backwards, U speed, U size, float *pull, float *rub, U *piece) {
    h6_note<0x5274b0>((U)(uintptr_t)car, time, place, backwards & 0xff, speed, size), dev_note(0x5274b0, *piece);
    *pull = rpx_float() / 20, *rub = rpx_float() / 20;
    if (dev_next() % 8) *piece = rsr_piece();
}
static U __fastcall rsr_track(U part) { dev_note(0x7000608, part); return dev_next() % 12 ? ic_p(RSR_TRACKS + dev_next() % 4 * 0x80) : 0; }
static U __fastcall rsr_set(U piece) { dev_note(0x5c0120, piece); return dev_next() % 24 - 6; }
static U __thiscall rsr_pulls(void *track, U speed, U place, float *a, float *b, float *c) { h6_note<0xbc5090>((U)(uintptr_t)track, speed, place), *a = rpx_float() / 20, *b = rpx_float(), *c = rpx_float(); return (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
template <U AT> static float *__thiscall rsr_joint(void *car, float *to) { h6_note<AT>((U)(uintptr_t)car); for (U i = 0; i < 16; i++) to[i] = rpx_float(); return to; }
static void __thiscall rsr_points(void *car, const U *from, const U *to) { h6_note<0x50e210>((U)(uintptr_t)car), rpx_words<0x50e210, 16>(from), rpx_words<0x50e210, 16>(to); }
static void rsr_train(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x13900), *arena<U>(0x2c) = RSR_MEMORY;
    static const U GOES[] = {0x0a, 0x0d, 0x0f, 0x13, 0x16, 0x1e, 0x22, 0x24, 0x28, 0x2c, 0x2d, 0x34, 0x37, 0x3b, 0x3d, 0x45, 0x46}, KINDS[] = {2, 5, 7, 8, 1, 0};
    static const float SPEEDS[] = {0, 1, -1, 3, 0.0005f, -0.0005f, 0.001f, -3};
    for (U i = 0; i < 3; i++) rpv_global(i == 0 ? 0x12f50d4 : i == 1 ? 0x12f5544 : 0x12f5608) = i;
    *(float *)(uintptr_t)0x10ee9a4 = (float)r.range(1, 40) / 90;
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    rsr_ref(r, IC_SELF + 0x48, ic_p(RSR_RIDE), 1, RSR_REFS), rsr_ref(r, IC_SELF + 0x84, r.range(0, 12) ? ic_p(RSR_PIECES + (U)r.range(0, 1) * 0x200) : 0, 2, RSR_REFS + 0x40);
    const float length = (float)r.range(20, 90) / 7, line = (float)r.range(60, 200) / 3, dt = (float)r.range(1, 30) / 97;
    *arena<float>(0x60) = dt, *arena<U>(0x64) = (U)r.range(0, 1), *arena<U>(0x68) = r.range(0, 3) ? ic_p(RSR_ON_IT) : 0;
    *arena<uint8_t>(RSR_ON_IT + 0x1c1) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
    // itself
    U *const state = arena<U>(IC_SELF + 0x60);
    *state = r.range(0, 5) ? (r.range(0, 2) ? 0xd : GOES[r.range(0, 16)]) : (U)r.range(0, 0x48);
    float *const own = arena<float>(IC_SELF + 0x60);
    own[1] = (float)r.range(0, 900) / 11, own[3] = length;
    own[2] = r.range(0, 5) ? r.range(0, 3) ? (float)r.range(0, 100) * line / 100 : rsr_near(r, line * 2) : r.range(0, 1) ? line : 0;
    own[4] = r.range(0, 2) ? rsr_near(r, 12) : SPEEDS[r.range(0, 7)];
    if (r.range(0, 4) == 0) state[6] = 0;
    *arena<uint8_t>(IC_SELF + 0x7c) = (uint8_t)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0xb8) = (uint8_t)r.range(0, 1);
    rpq_table(IC_SELF, RSR_TABLES + 0x10, {{0x34, (void *)rsr_becomes}});
    const int cars = r.range(0, 20) ? r.range(1, 4) : 0;
    *arena<U>(IC_SELF + 0xc0) = ic_p(RSR_ARRAY), *arena<U>(IC_SELF + 0xc4) = (U)cars;
    *arena<float>(IC_SELF + 0xc8) = (float)r.range(0, 30) / 9, *arena<float>(IC_SELF + 0xcc) = (float)r.range(0, 30) / 13, *arena<U>(IC_SELF + 0x29c) = ic_p(RSR_SETTINGS), *arena<float>(RSR_SETTINGS + 0x34) = (float)r.range(0, 30) / 700;
    // its ride and its line
    *arena<U>(RSR_RIDE + 0x38c) = KINDS[r.range(0, 5)], *arena<U>(RSR_RIDE + 0x6f4) = ic_p(RSR_KIND);
    *arena<float>(RSR_RIDE + 0x398) = r.range(0, 3) ? (float)r.range(-3, 9) / 3 : own[4], *arena<float>(RSR_RIDE + 0x3a0) = rsr_near(r, 12), *arena<float>(RSR_RIDE + 0x3a4) = r.range(0, 6) ? rsr_near(r, 9) : 0;
    *arena<float>(RSR_KIND + 0xb8) = (float)r.range(0, 30) / 7, *arena<float>(RSR_KIND + 0x128) = rsr_near(r, 3), *arena<float>(RSR_LINE + 0x108) = line;
    rpq_table(RSR_RIDE + 0x140, RSR_TABLES + 0x50, {{0x3c, (void *)&rsr_says<0x7000610, 2>}, {0x5c, (void *)&h6t<0x7000614>}});
    for (U i = 0; i < 2; i++) {
        const U piece = RSR_PIECES + i * 0x200;
        rpq_table(piece + 0x40, RSR_TABLES + 0xb0 - 0x94 + 0x10, {{0x94, (void *)rsr_track}});
        *arena<uint8_t>(piece + 0x190) = (uint8_t)r.range(0, 1), *arena<float>(piece + 0x1c0) = (float)r.range(0, 100) * line / 100;
        rsr_ref(r, piece + 0x15c, r.range(0, 3) ? ic_p(RSR_PIECES + (U)r.range(0, 1) * 0x200) : 0, 2, RSR_REFS + 0x80 + i * 0x40);
    }
    for (U i = 0; i < 4; i++) {
        U *const track = arena<U>(RSR_TRACKS + i * 0x80);
        track[4] = (U)r.range(0, 4), track[6] = r.range(0, 1) ? 0 : (r.next() & ~0x4042u) | (r.range(0, 2) ? 0 : 2) | (r.range(0, 3) ? 0 : 0x40) | (r.range(0, 3) ? 0 : 0x4000), track[0x19] = (U)(r.range(0, 2) ? r.range(0, 9) : 7);
    }
    // its cars
    const bool all_off = r.range(0, 9) == 0;
    for (U i = 0; i < 4; i++) {
        const U car = RSR_CARS + i * 0x760;
        rsr_ref(r, RSR_ARRAY + i * 0x1c + 4, ic_p(car), 0, RSR_REFS + 0x100 + i * 0x40);
        rpq_table(car, RSR_TABLES + 0xc0, {{0x1c, (void *)&h6t<0x7000618, U>}});
        for (U k = 0; k < 12; k++) *arena<float>(car + 0x1c0 + k * 4) = rsr_near(r, 1);
        *arena<float>(car + 0x1e4) = r.range(0, 5) ? rsr_near(r, 0.2f) : r.range(0, 1) ? 0.05f : -0.05f;
        *arena<float>(car + 0x190) = (float)r.range(1, 30) / 7, *arena<float>(car + 0x194) = r.range(0, 9) ? (float)r.range(0, 90) / 7 : rsr_near(r, 9);
        *arena<uint8_t>(car + 0x250) = (uint8_t)(r.range(0, 5) ? r.range(1, 255) : 0);
        *arena<U>(car + 0x164) = (U)(r.range(0, 1) ? 5 : r.range(0, 9)), *arena<U>(car + 0x384) = all_off || r.range(0, 7) == 0 ? 6 : (U)r.range(0, 9), *arena<U>(car + 0xe0) = (U)(all_off ? 3 : r.range(2, 4));
        *arena<U>(car + 0x718) = (U)r.range(-2, 2), *arena<U>(car + 0x71c) = (U)r.range(-2, 2);
    }
    rpq_table(RSR_ON_IT, RSR_TABLES + 0xc0, {{0x1c, (void *)&h6t<0x7000618, U>}});
}
// ---- the lines over a golf course ----
enum : U {
    RSG_TERRAIN = 0x14000, RSG_LOOK = 0x14080, RSG_TRACKS = 0x141c0, RSG_SIDES = 0x14240, RSG_KNOTS = 0x142c0, RSG_STOPS = 0x144c0, RSG_RIDE = 0x14600, RSG_PIECES = 0x14a00, RSG_REFS = 0x15400, RSG_TABLES = 0x15800, RSG_OFF = 0x15900,
    RSG_LAST = 0x15910, RSG_MEMORY = 0x15920
};
#define RSG_GLOBALS {0x12f54c0, 0x12f54c4, 0x1311650, 0x12f5608, 0x12f54e0, 0x130b5c8}
static U __thiscall rsg_terrain(void *self, U a, U b, U c) { h6_note<0x8d63a0>((U)(uintptr_t)self, a, b, c), rpv_global(0x1311650) = ic_p(RSG_TERRAIN); return 0; }
static U rsg_piece(U i) { return ic_p(RSG_PIECES + i * 0x200); }
static U __fastcall rsg_first(U self) { dev_note(0x5d4f10, self); return *arena<U>(0x64) ? rsg_piece(0) : 0; }
static U __fastcall rsg_ride(U track) { dev_note(0x59acc0, track); return ic_p(RSG_RIDE); }
static U __fastcall rsg_track(U part) { dev_note(0x7000700, part); return ic_p(RSG_TRACKS + dev_next() % 2 * 0x30); }
static U __fastcall rsg_off() { dev_note(0x59a1d0, 1); return ic_p(RSG_OFF); }
static U __cdecl rsg_drawer() { dev_note(0x481560, 1); return dev_next() | 0x80000000; }
static void __thiscall rsg_line(U self, const U *from, const U *to, U a, U b) { h6_note<0x481620>(self, a, b), rpx_words<0x481620, 3>(from), rpx_words<0x481620, 3>(to); }
static void __thiscall rsg_red(U self, const U *hit, const U *turned, U size) { h6_note<0x481ef0>(self, size), rpx_words<0x481ef0, 4>(hit); for (U i = 0; i < 12; i++) if (i % 4 != 3) dev_note(0x481ef0, turned[i]); }
static void __fastcall rsg_way(U way, const U *turned, U colour) { dev_note(0x5d2ab0, way), rpx_words<0x5d2ab0, 16>(turned), dev_note(0x5d2ab0, colour); }
static U *__thiscall rsg_colour(U *to, float r, float g, float b, float a) { const float all[4] = {r, g, b, a}; rpx_words<0x402c40, 4>(all), *to = dev_next(); return to; }
static U *__thiscall rsg_animation(U *ref, U **name, const U *file, U one) { re_note_bytes(0x4e6490, *name), dev_note(0x4e6490, file[0]), dev_note(0x4e6490, one), ref[0] = dev_next(), ref[2] = dev_next() % 5 < 2 ? dev_next() | 1 : 0; return ref; }
static U __thiscall rsg_hit(void *self, U place, U known, float *hit, float *turned, U piece, U size, U way, U b, U c, U d, U e) {
    h6_note<0x5da220>((U)(uintptr_t)self, place, known, ((U *)hit)[3], piece, size, way, b, c, d, e);
    for (U i = 0; i < 13; i++) if (i % 4 != 3) dev_note(0x5da220, ((U *)turned)[i]), turned[i] = rpx_float() / 60;
    for (U i = 0; i < 4; i++) hit[i] = rpx_float();
    return (dev_next() & ~0xffu) | (dev_next() % 5 != 0);
}
static void rsg_ref(Rng &r, U holder, U part, U id, U block) {   // (rsr_ref for more classes, their parts kept in the block's end)
    rsr_ref(r, holder, part, id, block), *arena<U>(block + 0x10) = ic_p(RSG_TABLES);
}
static void rsg_golf(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x14000, 0x15920), *arena<U>(0x2c) = RSG_MEMORY;
    static const U WHAT[] = {0, 1, 2, 3, 5, 10, 10, 10, 4}, KINDS[] = {9, 13, 0, 8};
    rpv_global(0x12f54c0) = WHAT[r.range(0, 8)], rpv_global(0x12f54c4) = (U)(r.range(0, 2) ? r.range(0, 27) : r.range(-1, 6)), rpv_global(0x1311650) = r.range(0, 4) ? ic_p(RSG_TERRAIN) : 0;
    rpv_global(0x12f5608) = 0, rpv_global(0x12f54e0) = 1, rpv_global(0x130b5c8) = 2;
    rpq_table(RSG_TABLES + 0x100, RSG_TABLES, {{4, (void *)rsr_class}});
    *arena<U>(0x60) = (U)r.range(-1, 3), *arena<U>(0x64) = r.range(0, 5) != 0;
    // itself
    U *const self = arena<U>(IC_SELF);
    rsg_ref(r, IC_SELF + 0x54, ic_p(RSG_LAST), 1, RSG_REFS), *(float *)&self[0x42] = r.range(0, 9) ? (float)r.range(1, 60) / 7 : (float)r.range(-1, 4);
    const int pieces = r.range(1, 3);
    rsg_ref(r, IC_SELF + 0x70, r.range(0, 5) ? rsg_piece(0) : rsg_piece(4), 0, RSG_REFS + 0x40);
    self[0x55] = ic_p(RSG_STOPS), self[0x56] = (U)r.range(0, 4);
    for (U i = 0; i < 4; i++) {
        U *const stop = arena<U>(RSG_STOPS + i * 0x24);
        *(float *)&stop[1] = (float)r.range(0, 60) / 7, *(float *)&stop[4] = (float)r.range(0, 60) / 7, stop[6] = (U)r.range(0, 6);
    }
    for (U i = 0; i < 3; i++) *arena<float>(RSG_OFF + i * 4) = rsr_near(r, 2);
    rpq_table(RSG_RIDE, RSG_TABLES + 0x20, {{0x40, (void *)&rd_named<0x7000704>}}), *arena<U>(RSG_RIDE + 0x38c) = KINDS[r.range(0, 3)];
    for (U i = 0; i < 16; i++) *arena<float>(RSG_LOOK + 0xf0 + i * 4) = i < 12 ? rsr_near(r, 1) : rsr_near(r, 90);
    for (U i = 0; i < 4; i++) {   // the pieces, one after the other and round
        const U piece = RSG_PIECES + i * 0x200;
        rsg_ref(r, piece + 0x98, ic_p(RSG_LOOK), 2, RSG_REFS + 0x80 + i * 0x80);
        rsg_ref(r, piece + 0x15c, (int)i + 1 < pieces ? rsg_piece(i + 1) : r.range(0, 1) ? 0 : *arena<U>(IC_SELF + 0x80), 0, RSG_REFS + 0xc0 + i * 0x80);
        if (i + 1 >= (U)pieces) *arena<uint8_t>(piece + 0x170) = 1, *arena<U>(piece + 0x16c) = r.range(0, 1) ? 0 : rsg_piece(0);
        rpq_table(piece + 0x40, RSG_TABLES + 0x40, {{0x94, (void *)rsg_track}}), *arena<uint8_t>(piece + 0x190) = (uint8_t)r.range(0, 1);
    }
    if (*arena<uint8_t>(IC_SELF + 0x84) == 0 || *arena<U>(IC_SELF + 0x80) != rsg_piece(0)) for (U i = 0; i < 4; i++) if (i + 1 >= (U)pieces) *arena<U>(RSG_PIECES + i * 0x200 + 0x16c) = 0;
    const bool same = r.range(0, 5) == 0;   // (the two sides on each other: no way across)
    for (U i = 0; i < 4; i++) *arena<U>(RSG_SIDES + i * 8) = (U)r.range(1, 3), *arena<U>(RSG_SIDES + i * 8 + 4) = ic_p(RSG_KNOTS + (same ? 0 : i * 0x24));
    for (U i = 0; i < 0x200 / 4; i++) *arena<float>(RSG_KNOTS + i * 4) = rsr_near(r, 9);
    if (r.range(0, 5) == 0) for (U i = 0; i < 0x200 / 4; i++) if (i % 9 > 2) *arena<float>(RSG_KNOTS + i * 4) = 0;
    for (U i = 0; i < 2; i++) *arena<U>(RSG_TRACKS + i * 0x30 + 0x28) = ic_p(RSG_SIDES + i * 0x10), *arena<U>(RSG_TRACKS + i * 0x30 + 0x2c) = ic_p(RSG_SIDES + i * 0x10 + 8);
}
#else
    {
        RprStubs water = {{0xbcdfc0, (void *)rsw_memory}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0x8d63a0, (void *)rsw_terrain}, {0x800860, (void *)rsw_ready}, IC_T(8d41b0, U, U), {0x937930, (void *)rsw_begins}, {0x938b70, (void *)rsw_crossed}, {0x938cd0, (void *)rsw_at},
            {0x417a20, (void *)rsw_grows}, {0x90ceb0, (void *)rsw_keeps}, {0x90c2a0, (void *)rsw_goes_on}, {0x937ac0, (void *)&h6t<0x937ac0, U, U, U>}, {0x938d80, (void *)&h6t<0x938d80, U, U>}, {0x9384a0, (void *)rsw_drawn}, {0x938030, (void *)rsw_listed}, {0x90c170, (void *)rsw_size},
            {0x937a00, (void *)rsw_ended}, {0x937e90, (void *)rsw_indexed}};
        Test t{0x90dea0, rsw_water, [](void *fn) { return rpw_with_globals(RSW_GLOBALS, [&] { return ((void(__thiscall *)(void *))fn)(arena<void>(IC_SELF)), Result{}; }); }};
        t.iterations = 40000;
        h6_with(t, water, RSW_GLOBALS);
        quick(t);
        RprStubs train = {{0x564420, (void *)rsr_line}, {0x5657b0, (void *)&rsr_float<0x5657b0>}, {0x565770, (void *)&rsr_float<0x565770>}, {0x565740, (void *)&rsr_float<0x565740>}, {0x5a15e0, (void *)&rsr_float<0x5a15e0>}, {0x5a1600, (void *)&rsr_float<0x5a1600>},
            {0x5a1610, (void *)&rsr_float<0x5a1610>}, {0x5d97a0, (void *)rsr_closed}, IC_T(561180), IC_T(5610c0), IC_T(561120), {0x5da220, (void *)rsr_hit}, {0x4ea450, (void *)rsr_refers}, {0x4e6410, (void *)rsr_assigned}, {0x40f730, (void *)rsr_ref_gone},
            {0x5bd670, (void *)&rsr_says<0x5bd670, 3, U, U>}, {0x5dbcd0, (void *)rsr_stop}, {0x59a1e0, (void *)rsr_passes}, {0x561240, (void *)rsr_car}, {0x510d90, (void *)rsr_on_it}, IC_T(513a60, U, U), {0x525a50, (void *)rsr_mode}, IC_T(526a70, U), {0x5274b0, (void *)rsr_moves},
            {0x5c0120, (void *)rsr_set}, {0xbc5090, (void *)rsr_pulls}, {0x50b370, (void *)&rsr_joint<0x50b370>}, {0x50b330, (void *)&rsr_joint<0x50b330>}, {0x50b350, (void *)&rsr_joint<0x50b350>}, {0x50b310, (void *)&rsr_joint<0x50b310>}, {0x50e210, (void *)rsr_points}};
        Test t1{0x577d00, rsr_train, [](void *fn) { return rpw_with_globals(RSR_GLOBALS, [&] { return ((void(__thiscall *)(void *, float))fn)(arena<void>(IC_SELF), *arena<float>(0x60)), Result{}; }); }};
        t1.iterations = 60000;
        h6_with(t1, train, RSR_GLOBALS);
        quick(t1);
        RprStubs golf = {{0x8d63a0, (void *)rsg_terrain}, {0x800860, (void *)rsw_ready}, IC_T(8d41b0, U, U), {0x5d4f10, (void *)rsg_first}, {0x59acc0, (void *)rsg_ride}, {0x496040, (void *)&ic_single<0x496040>}, {0x496610, (void *)re_file}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>},
            {0x4e63e0, (void *)rf_named}, {0x4e6490, (void *)rsg_animation}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0xddcdb5, (void *)rpm_print}, {0x5d2ab0, (void *)rsg_way}, {0x5c1590, (void *)&rpz_seldom<0x5c1590, 2>}, IC_T(bc5ab0, U), IC_T(bc5b40, U), {0x59a1d0, (void *)rsg_off},
            {0x481560, (void *)rsg_drawer}, {0x481620, (void *)rsg_line}, {0x481ef0, (void *)rsg_red}, {0x402c40, (void *)rsg_colour}, {0x5d67e0, (void *)&ic_small<0x5d67e0, 2, U>}, {0x5da220, (void *)rsg_hit}};
        for (const auto &s : RE_TEXTS) if (s.stand_in != (void *)re_alloc) golf.push_back({s.at, s.stand_in});
        golf.push_back({0xbcdfc0, (void *)rsw_memory}), golf.push_back({0xbcdfd0, (void *)rsw_memory});
        Test t2{0x5dc5b0, rsg_golf, [](void *fn) { return rpw_with_globals(RSG_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)), Result{}; }); }};
        t2.iterations = 20000;
        h6_with(t2, golf, RSG_GLOBALS);
        quick(t2);
    }
#endif
