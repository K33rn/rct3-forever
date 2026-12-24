// Long functions that say the same thing again and again, the thirty-first lot (forever/src/rewrite/repeats_ze.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- the ways to walk on a piece of track ----
enum : U { RUW_PIECE = 0x10000, RUW_SHAPE = 0x10200, RUW_CORNERS = 0x10300, RUW_FILES = 0x10380, RUW_PATHS = 0x10400, RUW_POINTS = 0x10500, RUW_GROUPS = 0x10a00, RUW_ROWS = 0x10b00, RUW_ROOMS = 0x10d00, RUW_REFS = 0x10f00, RUW_MEMORY = 0x13900 };
#define RUW_GLOBALS {0x12f5608}
static void __thiscall ruw_file(void *self, U **to) { h6_note<0x7000910>((U)(uintptr_t)self), *to = re_text(re_one_of(RE_WORDS)); }
static void __thiscall ruw_name(void *self, U **to) { static const char *const NAMES[] = {"Slide", "Slide:2", ":", ""}; h6_note<0x4e63e0>((U)(uintptr_t)self), *to = re_text(re_one_of(NAMES)); }
static U __thiscall ruw_shape(U self) { h6_note<0x7000911>(self); return ic_p(RUW_SHAPE); }
static U *__thiscall ruw_animation(U *to, U **name, const U *file, U how) {
    re_note_bytes(0x4e6490, *name), dev_note(0x4e6490, file[0]), dev_note(0x4e6490, how);
    to[0] = dev_next(), to[2] = ic_p(RUW_PATHS + dev_next() % 6 * 0x20), to[1] = dev_next() % 5 != 0;
    const uint8_t *const words = (const uint8_t *)(uintptr_t)(*name)[3];
    for (U i = 0; i < (*name)[1]; i++) {
        if (words[i] == 'k' && words[i + 1] >= '0' && words[i + 1] <= '9') to[1] = dev_next() % 2;
        if (words[i] == 'L' && dev_next() % 3 == 0) to[2] = 0;
    }
    return to;
}
static U __thiscall ruw_there(U *it, U a) { h6_note<0xbd1420>(0, it[0], a); return (dev_next() & ~0xffu) | it[1]; }
static void ruw_walks(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RSR_TABLES + 0x200), *arena<U>(0x2c) = RUW_MEMORY, rpv_global(0x12f5608) = 0;
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    rsr_ref(r, IC_SELF + 0x84, ic_p(RUW_PIECE), 0, RUW_REFS);
    rpq_table(RUW_PIECE + 0x40, RSR_TABLES + 0x20, {{0x94, (void *)ruw_shape}}), rpq_table(RUW_FILES, RSR_TABLES + 0x180, {{0x40, (void *)ruw_file}});
    U *const shape = arena<U>(RUW_SHAPE), *const self = arena<U>(IC_SELF);
    if (r.range(0, 1)) shape[6] &= ~0x400000u;
    shape[0x39] = (U)r.range(1, 4), shape[10] = ic_p(RUW_CORNERS), shape[11] = ic_p(RUW_CORNERS + 0x10);
    *arena<U>(RUW_CORNERS + 4) = ic_p(RUW_CORNERS + 0x20), *arena<U>(RUW_CORNERS + 0x14) = ic_p(RUW_CORNERS + 0x30);
    for (U i = 0; i < 8; i++) *arena<float>(RUW_CORNERS + 0x20 + i * 4) = rsr_near(r, 9);
    for (U i = 0; i < 6; i++) {
        U *const path = arena<U>(RUW_PATHS + i * 0x20);
        path[0] = (U)r.range(1, 5), path[1] = ic_p(RUW_POINTS + i * 0x30), ((float *)path)[3] = rsr_near(r, 40);
    }
    for (U at = RUW_POINTS; at < RUW_GROUPS; at += 4) *arena<float>(at) = rsr_near(r, 9);
    self[0x27] = ic_p(RUW_GROUPS);
    for (U i = 0; i < 64; i++) {
        U *const row = arena<U>(RUW_ROWS + i % 32 * 0x10);
        *arena<U>(RUW_GROUPS + i * 4) = ic_p(RUW_ROWS + i % 32 * 0x10), row[1] = (U)r.range(0, 3), row[0] = row[1] || r.range(0, 1) ? ic_p(RUW_ROOMS + i % 32 * 0x10) : 0;
    }
    for (U at : {0xa4u, 0xb0u}) self[at / 4 + 1] = (U)r.range(0, 2), self[at / 4] = self[at / 4 + 1] ? ic_p(RUW_ROOMS + 0x10) : 0;
}
// ---- a sound's notes ----
enum : U { RUN_REACH = 0x10000, RUN_LINES = 0x10020, RUN_ANIMATED = 0x10100, RUN_TIMES = 0x10600, RUN_VALUES = 0x10700, RUN_MEMORY = 0x10800 };
static U __fastcall run_written(U value, U *const *line) { dev_note(0xbdb620, value), rtb_note_wide(0xbdb620, *line); return (dev_next() & ~0xffu) | (dev_next() % 4 ? 1 : 0); }
static void run_notes(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RUN_MEMORY), *arena<U>(0x2c) = RUN_MEMORY;
    U *const self = arena<U>(IC_SELF);
    self[0xd8 / 4] = r.range(0, 2) ? ic_p(RUN_REACH) : 0;
    *arena<float>(RUN_REACH) = rsr_near(r, 300), *arena<float>(RUN_REACH + 4) = rsr_near(r, 900), *arena<U>(RUN_REACH + 8) = (U)r.range(0, 30);
    self[0xd4 / 4] = ic_p(RUN_LINES), *arena<U>(RUN_LINES + 8) = (U)r.range(0, 4), *arena<U>(RUN_LINES + 0xc) = ic_p(RUN_LINES + 0x40);
    const auto time = [&] { return r.range(0, 6) ? (float)r.range(0, 40) / 4 : -1.0f; };
    const U WHERE[] = {0xfc, 0x108, 0x110, 0x11c};
    for (U i = 0; i < 4; i++) {
        const U at = RUN_ANIMATED + i * 0x120;
        U *const its = arena<U>(at);
        self[WHERE[i] / 4] = ic_p(at);
        ((float *)its)[0xdc / 4] = time(), its[0xe0 / 4] = (U)r.range(0, 5), its[0xe8 / 4] = ic_p(RUN_TIMES + 0x80), its[0xf4 / 4] = (U)r.range(0, 3), its[0xf8 / 4] = (U)r.range(0, 3), its[0xfc / 4] = ic_p(RUN_TIMES + i * 0x10), its[0x100 / 4] = ic_p(RUN_VALUES + i * 0x20);
    }
    for (U i = 0; i < 16; i++) *arena<float>(RUN_TIMES + i * 4) = time();
    for (U i = 0; i < 8; i++) *arena<float>(RUN_TIMES + 0x80 + i * 4) = (float)r.range(0, 30) / 7;
    for (U i = 0; i < 32; i++) *arena<float>(RUN_VALUES + i * 4) = i % 2 ? rsr_near(r, 3) : time();
}
// ---- squares paved ----
enum : U {
    RUP_TERRAIN = 0x10000, RUP_LAND = 0x10080, RUP_WAYS = 0x10100, RUP_PATHS = 0x10200, RUP_KINDS = 0x10280, RUP_SLABS = 0x10380, RUP_MODELS = 0x10700, RUP_GROUND = 0x10880, RUP_HOLES = 0x10a00, RUP_CELLS = 0x10a40, RUP_DRAWN = 0x10b00,
    RUP_EDGES = 0x10e00, RUP_ARRAYS = 0x11100, RUP_DOORS = 0x11180, RUP_REFS = 0x11200, RUP_LINKS = 0x11400, RUP_ALL_KINDS = 0x11440, RUP_THINGS = 0x11480, RUP_TABLES = 0x11600, RUP_MEMORY = 0x13900
};
#define RUP_GLOBALS {0x1311650, 0x130625c, 0x13063d8, 0x130647c, 0x1310f90, 0x130b5c8, 0x1310ef8}
static U __thiscall rup_terrain(void *self, U a, U b, U c) { h6_note<0x8d63a0>((U)(uintptr_t)self, a, b, c), rpv_global(0x1311650) = ic_p(RUP_TERRAIN); return 0; }
template <U AT, U THERE, class... A> static U __thiscall rtl_one(U self, A... a) { h6_note<AT>(self, a...); return ic_p(THERE); }
static U rup_kind() { return dev_next() % 3 ? ic_p(RUP_KINDS + dev_next() % 3 * 0x40) : 0; }
static U rup_slabs() { return dev_next() % 6 ? ic_p(RUP_SLABS + dev_next() % 3 * 0x100) : 0; }
static U __thiscall rup_way(U all, const float *place, float *height) {
    static const float FROM[] = {-1.5f, -1, -0.5f, 0, 0.5f, 1, 1.5f};
    h6_note<0x71b370>(all), rpx_words<0x71b370, 3>(place), *height = place[1] + FROM[dev_next() % 7];
    return dev_next() % 5 ? ic_p(RUP_PATHS + dev_next() % 2 * 0x40) : 0;
}
template <U AT> static U __thiscall rup_way_kind(U path) { h6_note<AT>(path); return rup_kind(); }
static U __thiscall rup_tint(U path, U *tint) { h6_note<0x7000922>(path), rpx_words<0x7000922, 3>(tint); for (U i = 0; i < 3; i++) tint[i] = dev_next(); return (dev_next() & ~0xffu) | dev_next() % 2; }
static U __fastcall rup_usual(U kinds) { dev_note(0x730b30, kinds); return rup_kind(); }
template <U AT, class... A> static U __thiscall rup_slabs_of(U kind, A... a) { h6_note<AT>(kind, a...); return rup_slabs(); }
static U __fastcall rup_queue(U queue) { dev_note(0x73ab50, queue); return rup_kind(); }
static U __thiscall rup_queue_tinted(U queue, const U *tint) { h6_note<0x73a5e0>(queue), rpx_words<0x73a5e0, 3>(tint); return rup_kind(); }
static U __fastcall rup_handle(U object) {
    dev_note(0x805700, object);
    U *const b = (U *)rsw_take(0x60);
    b[3] = object, b[8] = (U)(uintptr_t)(b + 12), b[12] = (U)(uintptr_t)(b + 16), b[16] = 0, b[17] = (U)(uintptr_t)(b + 12);
    return (U)(uintptr_t)b;
}
static void __thiscall rup_slot(U *slot, const U *from) { ne_put<0x532a80>(slot, from), slot[5] = from[5]; }
static U __thiscall rup_hole(U holes, U x, U z, U *column, U *row) { h6_note<0x827530>(holes, x, z), *column = dev_next() % 2, *row = dev_next() % 2; return (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static void __thiscall rup_heights(U land, U x, U z, float *low, float *high) {
    static const float OFF[] = {0, 0, 0, 0.0005f, -0.0005f, 0.001f, -0.001f, 1, -1};
    h6_note<0x8bcf80>(land, x, z);
    const float height = (float)*arena<int32_t>(IC_SELF + 0x50);
    *low = height + OFF[dev_next() % 9], *high = height + OFF[dev_next() % 9];
}
static U __thiscall rup_edge(U *self, U none, U x, U z, U ref, U how) { h6_note<0x733d90>((U)(uintptr_t)self, none, x, z, ref, how); return (U)(uintptr_t)self; }
static U __thiscall rup_thing(U self, U a, U b, U c, U d, U e, U f, U g) { h6_note<0x86d3a0>(self, a, b, c, d, e, f, g); return ic_p(RUP_THINGS + dev_next() % 2 * 0x40); }
static void __fastcall rup_placed(U *place, U model, U x, U z, U height, U look, U none) { for (U v : {model, x, z, height, look, none}) dev_note(0x85cc50, v); for (U i = 0; i < 16; i++) place[i] = dev_next(); }
static void __thiscall rup_tinted(U thing, U none, const U *tint) { h6_note<0x86d0a0>(thing, none), rpx_words<0x86d0a0, 3>(tint); }
static U __thiscall rup_drawn(U self, U thing, U a, U b) { h6_note<0x86df00>(self, thing, a, b); return self; }
static void rup_paving(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RSR_TABLES + 0x200), *arena<U>(0x2c) = RUP_MEMORY;
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
    rpv_global(0x130647c) = 0, rpv_global(0x1310f90) = 1, rpv_global(0x130b5c8) = 2, rpv_global(0x1310ef8) = r.next();
    rpv_global(0x1311650) = r.range(0, 4) ? ic_p(RUP_TERRAIN) : 0, rpv_global(0x130625c) = r.range(0, 4) ? ic_p(RUP_WAYS) : 0, rpv_global(0x13063d8) = r.range(0, 4) ? ic_p(RUP_ALL_KINDS) : 0;
    *arena<U>(RUP_TERRAIN + 0x54) = ic_p(RUP_LAND);
    for (U i = 3; i < 7; i++) *arena<float>(RUP_LAND + i * 4) = rsr_near(r, 40);
    for (U i = 0; i < 2; i++) rpq_table(RUP_PATHS + i * 0x40, RUP_TABLES, {{0x34, (void *)&rup_way_kind<0x7000920>}, {0x38, (void *)&rup_way_kind<0x7000921>}, {0x3c, (void *)rup_tint}});
    for (U i = 0; i < 3; i++) {   // the kinds: each may have the part that is told
        const U at = RUP_KINDS + i * 0x40;
        U *const kind = arena<U>(at);
        kind[0] = ic_p(RSR_TABLES), kind[6] = ic_p(at + 0x20), kind[7] = (U)r.range(0, 4) ? 1 : 0, kind[8] = r.range(0, 4) ? ic_p(at + 0x24) : 0, kind[13] = 0x10;
        *arena<U>(RUP_SLABS + i * 0x100 + 0xcc) = ic_p(RUP_MODELS + i * 0x80), *arena<U>(RUP_MODELS + i * 0x80 + 0x54) = ic_p(RUP_MODELS + i * 0x80 + 0x60), *arena<U>(RUP_MODELS + i * 0x80 + 0x50) = (U)r.range(-1, 2);
    }
    const auto kind = [&] { return r.range(0, 3) ? ic_p(RUP_KINDS + (U)r.range(0, 2) * 0x40) : 0; };
    const U SELF = IC_SELF;
    U *const self = arena<U>(SELF), *const handle = arena<U>(RUP_REFS + 0x100);
    rpm_linked(SELF + 0x10, RUP_LINKS), self[5] = ic_p(RUP_REFS + 0x100), handle[3] = kind();
    rsr_ref(r, SELF + 0x28, r.range(0, 4) ? ic_p(RUP_SLABS + (U)r.range(0, 2) * 0x100) : 0, 1, RUP_REFS);
    rsr_ref(r, SELF + 0x80, r.range(0, 4) ? ic_p(RUP_GROUND) : 0, 2, RUP_REFS + 0x40);
    *arena<uint8_t>(SELF + 8) = (uint8_t)r.range(0, 1), *arena<uint8_t>(SELF + 9) = (uint8_t)r.range(0, 1), *arena<uint8_t>(SELF + 0x60) = (uint8_t)r.range(0, 1);
    const U x = (U)r.range(-1, 9), z = (U)r.range(-1, 9);
    self[16] = x, self[17] = z, self[18] = x + (U)r.range(-1, 2), self[19] = z + (U)r.range(0, 2), self[20] = (U)r.range(-3, 20), self[22] = (U)r.range(0, 30), self[23] = (U)r.range(0, 30);
    self[25] = ic_p(RUP_DOORS), self[26] = (U)r.range(0, 4), self[27] = ic_p(RUP_ARRAYS), self[29] = ic_p(RUP_ARRAYS + 0x40);
    for (U i = 0; i < 4; i++) *arena<U>(RUP_DOORS + i * 8) = x + (U)r.range(-1, 3), *arena<U>(RUP_DOORS + i * 8 + 4) = z + (U)r.range(-1, 3);
    for (U i = 0; i < 16; i++) {
        const U drawn = RUP_DRAWN + i % 9 * 0x40, edge = RUP_EDGES + i % 9 * 0x40;
        rpq_table(drawn, RUP_TABLES + 0x40, {{0, (void *)&h6t<0x7000923, U>}}), rpq_table(edge, RUP_TABLES + 0x48, {{0, (void *)&h6t<0x7000924, U>}});
        *arena<U>(edge + 0x14) = r.range(0, 1) ? 0xff : r.next() & 0xff;
        *arena<U>(RUP_ARRAYS + i * 4) = r.range(0, 2) ? 0 : ic_p(drawn), *arena<U>(RUP_ARRAYS + 0x40 + i * 4) = r.range(0, 1) ? 0 : ic_p(edge);
    }
    *arena<U>(RUP_GROUND + 0x9c) = r.range(0, 3) ? ic_p(RUP_HOLES) : 0, *arena<U>(RUP_HOLES + 0x10) = 2, *arena<U>(RUP_HOLES + 0x18) = ic_p(RUP_CELLS);
    for (U i = 0; i < 4; i++) *arena<U>(RUP_CELLS + i * 0x14) |= r.range(0, 4) != 0, *arena<U>(RUP_CELLS + i * 0x14 + 4) = r.range(0, 5) ? (U)r.range(-3, 0) : (U)r.range(0, 2);
}
#else
    {
        const auto with_texts = [](RprStubs stubs) {
            for (const auto &s : RE_TEXTS) if (s.stand_in != (void *)re_alloc) stubs.push_back({s.at, s.stand_in});
            stubs.push_back({0xbcdfc0, (void *)rsw_memory}), stubs.push_back({0xbcdfd0, (void *)rsw_memory}), stubs.push_back({0x468450, (void *)rud_told}), stubs.push_back({0xddcdb5, (void *)rpm_print});
            return stubs;
        };
        const auto alone = [](void *fn, const std::vector<U> &globals) { return rpw_with_globals(globals, [&] { return ((void(__thiscall *)(void *))fn)(arena<void>(IC_SELF)), Result{}; }); };
        const RprStubs walks = with_texts({{0x800860, (void *)rsw_ready}, IC_T(5bffe0), {0x5d4940, (void *)&rtg_its<0x5d4940, RUW_FILES>}, {0x496040, (void *)&ic_single<0x496040>}, {0x496610, (void *)re_file}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0x4e63e0, (void *)ruw_name},
            {0x4e6490, (void *)ruw_animation}, {0xbd1420, (void *)ruw_there}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, IC_T(5f2d10, U)});
        Test t{0x5f2f00, ruw_walks, [alone](void *fn) { return alone(fn, RUW_GLOBALS); }};
        t.iterations = 20000;
        h6_with(t, walks, RUW_GLOBALS);
        quick(t);

        const RprStubs notes = with_texts({{0xbdb620, (void *)run_written}, {0xcd23d0, (void *)&re_number<0xcd23d0>}});
        Test t1{0x886eb0, run_notes, [alone](void *fn) { return alone(fn, {}); }};
        t1.iterations = 20000;
        h6_with(t1, notes, {});
        quick(t1);

        const RprStubs paving = {{0xbcdfc0, (void *)rsw_memory}, {0x8d63a0, (void *)rup_terrain}, {0x800860, (void *)rsw_ready}, IC_T(8d41b0, U, U), {0x7232c0, (void *)&rtl_one<0x7232c0, RUP_WAYS, U, U, U>}, {0x7321c0, (void *)&rtl_one<0x7321c0, RUP_ALL_KINDS>}, {0x71b370, (void *)rup_way},
            {0x730b30, (void *)rup_usual}, {0x7307c0, (void *)&rup_slabs_of<0x7307c0>}, {0x738270, (void *)&rup_slabs_of<0x738270, U>}, {0x73ab50, (void *)rup_queue}, {0x73a5e0, (void *)rup_queue_tinted}, IC_T(7381d0), IC_T(7381c0), IC_T(71cb80, U, U, U, U, U), {0x805700, (void *)rup_handle},
            IC_T(8055c0, U), IC_T(880f60), IC_T(8826f0, U), {0x532a80, (void *)rup_slot}, {0x827530, (void *)rup_hole}, {0x8bcf80, (void *)rup_heights}, {0x733d90, (void *)rup_edge}, IC_T(733320, U), {0x86d3a0, (void *)rup_thing}, {0x85cc50, (void *)rup_placed}, {0x869400, (void *)rpb_put},
            IC_T(861050, U), IC_T(869860, U), {0x86d0a0, (void *)rup_tinted}, {0x86df00, (void *)rup_drawn}, IC_T(829b40, U), IC_T(874cf0, U, U, U, U)};
        Test t2{0x734400, rup_paving, [alone](void *fn) { return alone(fn, RUP_GLOBALS); }};
        t2.iterations = 40000;
        h6_with(t2, paving, RUP_GLOBALS);
        quick(t2);
    }
#endif
