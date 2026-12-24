// Long functions that say the same thing again and again, the twenty-second lot (forever/src/rewrite/repeats_v.cpp), on what the files before have.
#if EQUIV_PART == 1
// any call of a function, its globals (as many as there are) noted after it and as they were again
static Result rpw_with_globals(const std::vector<U> &all, const std::function<Result()> &call) {
    static U was[0x100];
    for (size_t i = 0; i < all.size(); i++) was[i] = rpv_global(all[i]);
    const Result got = call();
    for (size_t i = 0; i < all.size(); i++) arena<U>(0x1f800)[i] = rpv_global(all[i]), rpv_global(all[i]) = was[i];
    return got;
}
// ---- a bather: its pools at 0x1c600, what else there is from 0x1c700
static const U RPW_POOLS = 0x1c600, RPW_SECTION = 0x1c700, RPW_FOUND = 0x1ca00, RPW_GROUP = 0x1cc00, RPW_TABLE = 0x1d400;
static const U RPW_TIMERS[] = {0x1308ca8, 0x1307f00, 0x1309a68, 0x1309700, 0x1308940, 0x1308268, 0x13085d8, 0x1309028, 0x1309398};
static std::vector<U> rpw_bather_globals() {
    std::vector<U> all = {0x12f0058, 0x1306554, 0x1306cd0, 0x13cdfe4, 0x10efc7c, 0x1306c7c, 0x13cde74, 0x13ce41c, 0x130654c};
    for (U t : RPW_TIMERS) for (U at : {0x8u, 0xcu, 0x10u, 0x14u, 0x328u, 0x330u, 0x334u, 0x350u, 0x354u}) all.push_back(t + at);
    return all;
}
static uint64_t __cdecl rpw_ticks() { dev_note(0x4363d0, 1); return (uint64_t)(dev_next() % 5) << 32 | dev_next(); }
static void rpw_joined(U *ref, U handle) {   // a reference in its handle's list
    U *const head = (U *)(uintptr_t)*(U *)(uintptr_t)(handle + 0x20);
    ref[1] = handle, ref[4] = (U)(uintptr_t)ref, ref[2] = head[0], ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)&ref[2], ref[3] = (U)(uintptr_t)head, head[0] = (U)(uintptr_t)&ref[2];
}
static U rpw_some_handle() { return ic_p(0x1c000 + dev_next() % 3 * 0x40); }
static void rpw_where(U *to) { to[0] = 0xf70de0, to[1] = 0xf72040, rpw_joined(to + 1, rpw_some_handle()), to[6] = 0, to[7] = 1, to[8] = dev_next(); }
static U __thiscall rpw_place(U *to, const U *at) { h6_note<0xac6870>(0, at[0], at[1], at[2]), rpw_where(to); return (U)(uintptr_t)to; }
static U __thiscall rpw_place_beside(U *to, U a, U b) { h6_note<0xac6810>(0, a, b), rpw_where(to); return (U)(uintptr_t)to; }
static U __fastcall rpw_section(U where) { dev_note(0xac5fa0, h6_v(where)); return *arena<U>(0x1c700 - 4); }
static U __thiscall rpw_pools(void *self, U section) { h6_note<0xaa0250>((U)(uintptr_t)self, section); return *arena<U>(0x1c700 - 8); }
static void __thiscall rpw_wants(void *self, float *to) { h6_note<0x70000e8>((U)(uintptr_t)self); for (int i = 0; i < 12; i++) to[i] = (float)(dev_next() % 100) / 7; }
template <U AT, U MOST> static U __thiscall rpw_likely(void *self, U a) { h6_note<AT>((U)(uintptr_t)self, a); return (dev_next() & ~0xffu) | (dev_next() % MOST != 0); }
struct RpwRef { U words[5]; };
static void rpw_left(U *ref) { h6_note<0x1111>(ref[0], ref[1]), dev_note(0x1111, ref[4] == (U)(uintptr_t)ref), ((U *)(uintptr_t)ref[3])[0] = ref[2], ((U *)(uintptr_t)ref[2])[1] = ref[3]; }
static void __thiscall rpw_thinks(void *self, U what, RpwRef a, RpwRef b) { h6_note<0x70000e0>((U)(uintptr_t)self, what), rpw_left(a.words), rpw_left(b.words); }
static float __thiscall rpw_float(void *self) { h6_note<0x7000004>((U)(uintptr_t)self); return (float)(int32_t)(dev_next() % 200) / 3 - 20; }
static U __stdcall rpw_band(U value) { dev_note(0xa883a0, value); return dev_next() % 6; }
static U __cdecl rpw_none() { dev_note(0x805750, 1); return rpw_some_handle(); }
static U rpw_maybe_found(U one_in) { return dev_next() % one_in ? ic_p(RPW_FOUND) : 0; }
static U __thiscall rpw_slide(void *self, U guest, U pools, U *found, U *place, U where) {
    h6_note<0x76f560>((U)(uintptr_t)self, guest, pools, where), dev_note(0x76f560, *found), dev_note(0x76f560, ic_p(IC_SELF + 0x2b8) == (U)(uintptr_t)place);
    if (dev_next() % 5 == 0) return dev_next() & ~0xffu;
    *found = ic_p(RPW_FOUND), *place = dev_next();
    return dev_next() | 1;
}
static U __thiscall rpw_slide_plan(U *to, U most, U wide, U found, U place) { h6_note<0xaa9ab0>(0, most, wide, found, place); for (int i = 0; i < 9; i++) to[i] = dev_next(); return (U)(uintptr_t)to; }
static U __thiscall rpw_action(U *plan, U where, U who) {
    static const U WHOLE[] = {1, 0, 1, 0, 1, 0, 1, 1, 1};   // (whole words: the others are bytes, or nothing)
    h6_note<0xaabc60>(0, who), dev_note(0xaabc60, h6_v(where));
    const U kind = plan[0];
    const bool is_known = kind >= 0xf71000 && kind < 0xf72000, has_detail = kind == 0xf71c0c || kind == 0xf71c34 || kind == 0xf71c48;
    for (U i = 0; i < 9; i++) if (WHOLE[i] && (i < 8 || has_detail || !is_known)) dev_note(0xaabc60, plan[i]);
    dev_note(0xaabc60, plan[1] & 0xff), dev_note(0xaabc60, plan[3] & 0xff);
    if (has_detail) plan[7] = rpw_maybe_found(kind == 0xf71c0c ? ~0u : 5);
    return dev_next() % 3 ? ic_p(ic_part_at((int)(dev_next() % 6))) : 0;
}
static U __thiscall rpw_other_plan(U *self, U most, U a, U b, U c, U d, U e, U f, U g, U h, U i, U wide) {
    U *const place = &a;
    h6_note<0x7d4190>(0, most, a, b, c, f, h & 0xff, i & 0xffff, wide), (void)d, (void)e, (void)g, rpw_left(place + 1), self[0] = dev_next();
    return (U)(uintptr_t)self;
}
static U __thiscall rpw_other_action(U *plan, U where, U who) { h6_note<0xaabd40>(0, plan[0], h6_v(where), who); return ic_p(ic_part_at((int)(dev_next() % 6))); }
static void __fastcall rpw_other_gone(U *plan) { dev_note(0x7cd180, plan[0]); }
template <U AT> static U __fastcall rpw_free(U self) { dev_note(AT, self); return dev_next() % 5 - 1; }
static void __thiscall rpw_looked(void *self, const U *at, U reach, U *looks) { h6_note<0x7bb470>((U)(uintptr_t)self, at[0], at[1], at[2], reach, looks[0], looks[65], looks[66], looks[67]), looks[66] = rpw_maybe_found(2); }
static U __fastcall rpw_group(U guest) { dev_note(0x758b10, guest); return *arena<U>(RPW_SECTION - 0xc); }
static void rpw_bather(Rng &r, const IcCase &c) {
    nt_handles(), rpt_same_class(c, {0x1306c7c, 0x13cde74, 0x13ce41c, 0x130654c});
    if (r.range(0, 2) == 0) rpv_global(0x13cde74) = 5;   // (no such part)
    rc_noise(r, RPW_POOLS - 0x100, 0x1d000);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 3) ? ic_p(IC_OBJECTS + (U)r.range(0, 5) * 0x800) : 0;
    rpq_table(IC_SELF, RPW_TABLE, {{4, (void *)ic_class}, {0xe0, (void *)rpw_thinks}, {0xe8, (void *)rpw_wants}, {0xf0, (void *)&rpw_likely<0x70000f0, 4>}, {0x144, (void *)&h6tv<0x7000144>}});
    ic_self(4) = r.range(0, 9) ? ic_p(IC_CLASSES + (U)r.range(0, 7) * 0x20) : 0;
    rpq_table(RPW_POOLS + 0x44, 0x1d300, {{4, (void *)rpw_float}}), rpq_table(RPW_FOUND, 0x1d200, {{0x70, (void *)&rpq_yes<0x7000070, U, U>}});
    *arena<float>(RPW_POOLS + 0x50) = (float)r.range(0, 500) / 9, *arena<int32_t>(RPW_POOLS + 0x6c) = r.range(1, 40);
    *arena<U>(RPW_SECTION - 4) = r.range(0, 9) ? ic_p(RPW_SECTION) : 0, *arena<U>(RPW_SECTION - 8) = r.range(0, 9) ? ic_p(RPW_POOLS) : 0;
    *arena<U>(RPW_SECTION - 0xc) = r.range(0, 1) ? ic_p(RPW_GROUP) : 0, ic_hold(r, RPW_GROUP + 0x1e4, true);
    for (U at : {0x1bcu, 0x208u}) rpq_table(IC_SELF + at, 0x1d100, {{0, (void *)&h6tv<0x7000001>}}), rpw_joined(&ic_self(at), ic_p(0x1c000 + (U)r.range(0, 2) * 0x40)), *arena<uint8_t>(IC_SELF + at + 0x18) = 0;
    *arena<uint8_t>(IC_SELF + 0x224) = (uint8_t)r.range(0, 1), *arena<float>(IC_SELF + 0x228) = (float)r.range(r.range(0, 3) ? 1 : -1, 5);
    for (U at : {0x80u, 0x84u, 0x88u}) *arena<float>(IC_SELF + at) = (float)r.range(-9000, 9000) / 7;
    for (U i = 0; i < 12; i++) ic_self(0x240 + i * 4) = (U)r.range(0, 3);
    if (r.range(0, 5) == 0) *arena<uint8_t>(IC_SELF + 0x220) = 1, ic_self(0x21c) = r.range(0, 1) ? 0 : ic_p(ic_part_at(0));
    rpv_global(0x1306554) = r.range(0, 1) ? r.next() | 1 : 0, rpv_global(0x1306cd0) = r.range(0, 1) ? r.next() | 1 : 0, rpv_global(0x13cdfe4) = r.next(), rpv_global(0x10efc7c) = r.next(), rpv_global(0x12f0058) = r.next();
    for (U t : RPW_TIMERS) {
        for (U at : {0x8u, 0xcu, 0x10u, 0x14u, 0x330u, 0x334u, 0x350u, 0x354u}) rpv_global(t + at) = r.next();
        rpv_global(t + 0x328) = (U)r.range(0, 1);
    }
}
// ---- the way there: the search at 0x400, its steps' array at 0x480; pieces of path at 0x1c400 (0x100 each), cells at 0x1d000, rides' sides at 0x1c800, the grid at 0x1e400
static const U RPW_STEPS = 0x480, RPW_PIECES = 0x1c400, RPW_CELLS = 0x1d000, RPW_SIDES = 0x1c800;
static void __cdecl rpw_free_cells(U *room) {   // (a first step on a cell has two bytes of whatever was on the stack)
    dev_note(0xbce010, (U)(uintptr_t)room);
    if (room) *room &= 0xffff;
}
static U __thiscall rpw_next(const U *step, U *what, uint8_t *is_on_cell, uint8_t *is_in_ride, uint8_t *side, U grid, U none, U goal, U who, U how) {
    h6_note<0x7e55d0>((U)(uintptr_t)step, *is_on_cell != 0, *is_in_ride != 0, *side, grid, none, goal, who), dev_note(0x7e55d0, how);
    if (dev_next() % 4 == 0) return dev_next() & ~0xffu;
    *is_on_cell = (uint8_t)(dev_next() % 3 ? *is_on_cell != 0 : dev_next() % 2), *is_in_ride = (uint8_t)(dev_next() % 3 == 0);
    if (dev_next() % 3 == 0) *side = (uint8_t)(dev_next() % 4);
    *what = *is_on_cell ? dev_next() % 4 | dev_next() % 4 << 8 : ic_p(RPW_PIECES + dev_next() % 4 * 0x100);
    return dev_next() | 1;
}
static U __thiscall rpw_ride_side(void *ride, U side) { h6_note<0x532e30>((U)(uintptr_t)ride, side & 0xff); return ic_p(RPW_SIDES + (side & 0xff) * 8); }
static float __thiscall rpw_wait(void *ride, U side) { h6_note<0x5317c0>((U)(uintptr_t)ride, side & 0xff); return (float)(dev_next() % 100) / 7; }
template <U AT, U ONE_IN, class... A> static U __thiscall rpw_seldom(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, a...); return (dev_next() & ~0xffu) | (dev_next() % ONE_IN == 0); }
static U __thiscall rpw_queue(void *self) { h6_note<0x7000084>((U)(uintptr_t)self); return dev_next() % 9 - 2; }
static U __thiscall rpw_sides(void *self) { h6_note<0x7000138>((U)(uintptr_t)self); return (dev_next() & ~0xffu) | dev_next() % 6; }
static bool rpw_grows_often() { return arena<int32_t>(RPW_STEPS)[0] < 16 || arena<U>(RPW_STEPS)[5] != 0x200; }   // (then only a short search has the room)
static void rpw_ways(Rng &r) {
    h6_fresh(r), *arena<U>(0x2c) = 0x9000, rc_noise(r, 0x8000, 0x9000), rc_noise(r, 0x1c000, 0x1e800);
    ic_self(0) = ic_p(RPW_STEPS), ic_self(4) = 1000, ic_self(8) = ic_p(RPW_CELLS), ic_self(0xc) = 0x40;
    U *const steps = arena<U>(RPW_STEPS);
    const bool is_new = r.range(0, 3) == 0;
    steps[0] = (U)(r.range(0, 1) ? r.range(16, 64) : r.range(4, 8)), steps[1] = is_new ? 0 : ic_p(0x8000), steps[2] = is_new ? 0 : (U)r.range(1, 0x60), steps[3] = r.next() & 0xff;
    steps[4] = r.range(0, 3) ? ic_p(0x8800) : 0, steps[5] = (U)(steps[4] ? r.range(0, 5) ? 0x200 : -r.range(1, 9) : r.range(0, 1) ? 0 : -1), steps[6] = r.next() & 0xff;
    for (U at = RPW_CELLS; at < RPW_CELLS + 0x400; at += 4) *arena<U>(at) %= 1000;
    for (U at = RPW_SIDES; at < RPW_SIDES + 0x200; at += 4) *arena<U>(at) %= 1000;
    for (U k = 0; k < 4; k++) {
        const U piece = RPW_PIECES + k * 0x100;
        for (U at = 0x40; at < 0x60; at += 4) *arena<U>(piece + at) %= 1000;
        rpq_table(piece, 0x1cc00, {{0x84, (void *)rpw_queue}, {0x138, (void *)rpw_sides}});
    }
    U *const a = arena<U>(0x60);
    for (U i = 0; i < 16; i++) a[i] = r.next();
    for (U i = 3; i < 6; i++) *(float *)&a[i] = (float)r.range(0, 300) / 13;   // (what a step costs, by itself and by its length)
    rpv_global(0x130625c) = r.range(0, 1) ? ic_p(0x1cf00) : 0, rpv_global(0x1311650) = r.range(0, 1) ? ic_p(0x1ce00) : 0;
    *arena<U>(0x1ce54) = ic_p(rpv_at(RPV_LAST)), *arena<uint8_t>(rpv_at(RPV_LAST) + 4) = 4, *arena<uint8_t>(rpv_at(RPV_LAST) + 5) = 4;
    for (U t : {0x1309e28u, 0x130a508u}) rpv_global(t + 0x328) = 0, rpv_global(t + 0x354) = r.next();
}
static void rpw_piece_or_cell(Rng &r, U at, bool is_cell) { *arena<U>(at) = is_cell ? (r.next() & 0xffff0000) | (U)(r.range(0, 3) | r.range(0, 3) << 8) : r.range(0, 9) ? ic_p(RPW_PIECES + (U)r.range(0, 3) * 0x100) : 0; }
static void rpw_way(Rng &r) {
    rpw_ways(r);
    const int kind = r.range(0, 5);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x200), a[1] = ic_p(0x240), a[5] = (a[5] & ~0xffu) | (U)r.range(0, 1), a[7] = r.range(0, 1) ? a[7] & ~0xffu : a[7] | 1;
    rpw_piece_or_cell(r, 0x200, kind >= 2 && kind <= 4), rpw_piece_or_cell(r, 0x204, kind == 1 || kind >= 3);
    *arena<uint8_t>(0x208) = (uint8_t)kind, *arena<uint8_t>(0x209) = (uint8_t)r.range(0, 3), *arena<uint16_t>(0x20c) = (uint16_t)r.range(1, rpw_grows_often() ? 2 : 6);
    if ((kind == 5) && !*arena<U>(0x200)) *arena<U>(0x200) = ic_p(RPW_PIECES);
}
static void rpw_nearest(Rng &r) {
    rpw_ways(r);
    U *const a = arena<U>(0x60);
    const bool is_path = r.range(0, 1);
    a[0] = ic_p(0x200), a[1] = (a[1] & ~0xffu) | is_path, a[2] = (U)r.range(0, 3), a[3] = ic_p(0x280), *(float *)&a[4] = (float)r.range(0, 300) / 13, a[6] = (U)r.range(-1, rpw_grows_often() ? 1 : 5), a[7] = r.range(0, 1) ? a[7] : 0;
    rpw_piece_or_cell(r, 0x200, !is_path);
    if (is_path && !*arena<U>(0x200)) *arena<U>(0x200) = ic_p(RPW_PIECES);
    rpq_table(0x280, 0x1cd80, {{0, (void *)&rpw_seldom<0x7000200, 12, U>}});
}
static std::vector<U> rpw_way_globals() {
    std::vector<U> all = {0x12f0058, 0x130625c, 0x1311650, 0x10f05f0, 0x10f05f4, 0x10f05f8, 0x10f05fc, 0x10f0600, 0x10f0604};
    for (U t : {0x1309e28u, 0x130a508u}) for (U at : {0x8u, 0xcu, 0x328u, 0x330u, 0x334u, 0x350u, 0x354u}) all.push_back(t + at);
    return all;
}
static Result rpw_ways_run(void *fn, bool is_byte) {
    return rpw_with_globals(rpw_way_globals(), [&] {
        const U *const a = arena<U>(0x60);
        const U got = ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U))fn)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
        if (U *const first = (U *)(uintptr_t)arena<U>(RPW_STEPS)[1]) if (!(((uint8_t *)first)[0xf] & 6)) *first &= 0xffff;
        return Result{is_byte ? got & 0xff : got};
    });
}
#else
    {
        const auto texts = [](RprStubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        struct Case { IcCase c; std::vector<U> globals; };
        static std::vector<Case> cases;
        cases = {
            {{0x7dad70, 0x130654c, true, 0, {}, texts({IC_T(46fc00), IC_T(46f990), {0x4363d0, (void *)rpw_ticks}, IC_T(7a9550), {0xac6870, (void *)rpw_place}, {0xac5fa0, (void *)rpw_section}, {0xaa0250, (void *)rpw_pools}, {0xa8ab50, (void *)&rpw_likely<0xa8ab50, 5>},
                {0x475180, (void *)rpu_chance}, {0xa8a150, (void *)&rpq_yes<0xa8a150>}, {0xa883a0, (void *)rpw_band}, {0x805750, (void *)rpw_none}, {0x805700, (void *)nt_handle}, IC_T(8055c0, U), IC_T(759690, U, U), {0x758b10, (void *)rpw_group}, IC_T(76dff0),
                {0x76f560, (void *)rpw_slide}, {0xaa9ab0, (void *)rpw_slide_plan}, {0xaabc60, (void *)rpw_action}, IC_T(49ac80), IC_T(7c7d60, U), {0xa97380, (void *)&rpw_free<0xa97380>}, {0xaaea80, (void *)&rpw_free<0xaaea80>}, IC_T(a97860, U, U), IC_T(ab3a80, U, U),
                IC_T(7b6180, U), {0x7bb470, (void *)rpw_looked}, IC_T(aaeab0), {0xac6810, (void *)rpw_place_beside}, {0x7d4190, (void *)rpw_other_plan}, {0xaabd40, (void *)rpw_other_action}, {0x7cd180, (void *)rpw_other_gone}, IC_T(7cd220, U, U)}),
                {}, [](Rng &r) { rpw_bather(r, cases[0].c); }, 'v'}, rpw_bather_globals()},
        };
        for (const Case &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) { return rpw_with_globals(n.globals, [&] { return ic_call(n.c, fn); }); }};
            t1.iterations = 10000;
            h6_with(t1, n.c.stubs, n.globals);
            quick(t1);
        }
        for (const bool is_way : {true, false}) {
            Test t1{is_way ? 0x7e7440u : 0x7e8100u, is_way ? rpw_way : rpw_nearest, [is_way](void *fn) { return rpw_ways_run(fn, is_way); }};
            t1.iterations = 8000;
            auto all = texts({{0xbce010, (void *)rpw_free_cells}, IC_T(46fc00), IC_T(46f990), {0x4363d0, (void *)rpw_ticks}, {0x7232c0, (void *)&rpv_new<0x7232c0, 0, 0xd0, U, U, U>}, IC_T(800860), {0x8d63a0, (void *)&rpv_new<0x8d63a0, 0x1311650, 0x98, U, U, U>},
                IC_T(8d41b0, U, U), IC_T(7e51f0, U), {0x7e5050, (void *)&rpw_seldom<0x7e5050, 25, U>}, {0x7e55d0, (void *)rpw_next}, {0x5317c0, (void *)rpw_wait}, {0x532e30, (void *)rpw_ride_side}, IC_T(7e6a40, U, U, U)});
            for (size_t k = 1; k < all.size(); k++) if (all[k].first == 0xbce010 && all[k].second != (void *)rpw_free_cells) all.erase(all.begin() + (long)k), k--;
            if (all[0].first == 0xbce010 && all[0].second != (void *)rpw_free_cells) all.erase(all.begin());
            h6_with(t1, all, rpw_way_globals());
            quick(t1);
        }
    }
#endif
