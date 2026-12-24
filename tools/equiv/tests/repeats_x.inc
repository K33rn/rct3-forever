// Long functions that say the same thing again and again, the twenty-fourth lot (forever/src/rewrite/repeats_x.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- a buggy made ready: itself at 0x400, its maker at 0x1c000, where it is put at 0x1c040, the shapes in its file from 0x1c100, points at 0x1c300
static const std::vector<U> RPB_GLOBALS = {0x13429d0, 0x13429b4, 0x10ec9e4, 0x1300130, 0x12fd458, 0x12f9228, 0x12f0168, 0x12f016c, 0x12f0170, 0x10edd40, 0x10edd44, 0x10edd48};
static U *__thiscall rpb_kind(U *its, U kind, U where) { h6_note<0xbeca40>((U)(uintptr_t)its, kind, where); for (int i = 0; i < 5; i++) its[i] = dev_next(); return its; }   // (five words, as the game's own fills)
static void __thiscall rpb_known(void *maker, const U *kind) { h6_note<0xbecc10>((U)(uintptr_t)maker, kind[0]); }
static void __fastcall rpb_kind_gone(const U *kind) { dev_note(0xbec5e0, kind[0]); }
static void __thiscall rpb_listens(void *part, U whose, const U *nobody) { h6_note<0x48c9c0>((U)(uintptr_t)part, whose, nobody[0], nobody[1]); }
static U *__fastcall rpb_opened(U *self, U *const *path, H9kStream as) {
    re_note_bytes(0xbd9f00, *path), dev_note(0xbd9f00, as.words[2]), dev_note(0xbd9f00, as.words[12] == (U)(uintptr_t)&as);
    self[2] = dev_next(), self[12] = (U)(uintptr_t)self, self[13] = 0xf11e;
    return self;
}
static U *__thiscall rpb_in_file(U *self, U *const *name, const U *file, U keeps) {
    re_note_bytes(0xa65670, *name), h6_note<0xa65670>(0, (U)(uintptr_t)file, file[2], keeps & 0xff);
    self[2] = ic_p(0x1c100 + dev_next() % 2 * 0x100), self[3] = dev_next();
    return self;
}
static void __fastcall rpb_in_file_gone(const U *self) { dev_note(0xbd1880, self[2]), dev_note(0xbd1880, self[3]); }
static U __thiscall rpb_shape(U *self, U model, U a, U b, U c, U d, U e, U f) { h6_note<0x86d3a0>((U)(uintptr_t)self, model, a, b, c, d, e, f), self[2] = ic_p(0x1c0c0); return (U)(uintptr_t)self; }
static void __thiscall rpb_put(void *self, const U *place) { h6_note<0x869400>((U)(uintptr_t)self), rpx_words<0x869400, 16>(place); }
static U __thiscall rpb_body(U *self, const U *place, U shape, const U *size, U least) {
    h6_note<0xa77740>((U)(uintptr_t)self, shape, least), rpx_words<0xa77740, 16>(place), rpx_words<0xa77740, 3>(size);
    self[3] = ic_p(0x1c300 + dev_next() % 8 * 4), self[4] = 2 + dev_next() % 20;
    for (U i : {7u, 10u, 17u}) self[i] = dev_next() & ~0x300u;
    return (U)(uintptr_t)self;
}
static U __thiscall rpb_spring(U *self, U a, U b, U length, U c, U kind) { h6_note<0xa6b310>((U)(uintptr_t)self, a, b, length, c, kind), self[2] = dev_next(); return (U)(uintptr_t)self; }
static U __thiscall rpb_bone(void *self, U *const *name) { h6_note<0x7000300>((U)(uintptr_t)self), rpy_note(0x7000300, *name); return dev_next(); }
static U __thiscall rpb_bone_at(void *self, U to, U which) {
    h6_note<0x7000308>((U)(uintptr_t)self, which, h6_v(to));
    float *const its = arena<float>(0x1c180);   // (given somewhere else)
    for (U i = 0; i < 16; i++) its[i] = rpx_float();
    return ic_p(0x1c180);
}
static U __cdecl rpb_world() { dev_note(0x477b20, 1); return dev_next(); }
static U __thiscall rpb_sound(U *self, U a, U b, U what, const U *place, const U *still, U c) {
    h6_note<0x47d160>((U)(uintptr_t)self, a, b, what, c), rpx_words<0x47d160, 3>(place), rpx_words<0x47d160, 3>(still);
    for (U i = 0; i < 0x19; i++) self[i] = dev_next();
    U &next = *arena<U>(0x2c);
    self[3] = ic_p(next), next += 0x90, self[6] = dev_next() % 3, self[4] = dev_next() % 2 << 8;
    for (U i : {8u, 9u, 10u}) *(float *)&self[i] = rpx_float();
    const bool has_name = dev_next() % 3;
    U *const text = re_text("Old");
    text[0] = 1 + dev_next() % 2, self[0x11] = has_name ? (U)(uintptr_t)text : (U)(uintptr_t)re_text("");
    return (U)(uintptr_t)self;
}
static void rpb_buggy(Rng &r) {
    h6_fresh(r), *arena<U>(0x2c) = 0x8000, rc_noise(r, 0x1c000, 0x1c500), rc_noise(r, 0x8000, 0xc000);
    ic_self(0x6c) = (U)r.range(0, 29);
    for (U at : {0x1c000u, 0x1c020u}) *arena<uint8_t>(at + 4) = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0);
    for (U i = 0; i < 16; i++) *arena<float>(0x1c040 + i * 4) = (float)r.range(-9000, 9000) / 77;
    rpq_table(0x1c080, 0x1c0c0, {{0, (void *)rpb_bone}, {8, (void *)rpb_bone_at}});
    for (U model : {0x1c100u, 0x1c200u}) {
        *arena<U>(model + 0x18) = ic_p(model + 0x20), *arena<U>(model + 0x20) = ic_p(model + 0x30), *arena<U>(model + 0x38) = ic_p(model + 0x40);
        for (U i = 0; i < 6; i++) *arena<float>(model + 0x40 + i * 4) = (float)r.range(-9000, 9000) / 771;
    }
    rpv_global(0x13429d0) = ic_p(0x1c020), rpv_global(0x13429b4) = r.next();
    for (U at : {0x10ec9e4u, 0x1300130u, 0x12fd458u, 0x12f9228u}) rpv_global(at) = r.next();
    for (U i = 0; i < 3; i++) rpv_global(0x12f0168 + i * 4) = r.range(0, 2) ? 0 : r.next(), *(float *)&rpv_global(0x10edd40 + i * 4) = (float)r.range(-100, 100) / 77;
    arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(0x1c000) : 0, arena<U>(0x60)[1] = ic_p(0x1c040);
}
// ---- a guest on their way through a pool: themselves at 0x400, the way at 0x1c200, its steps at 0x1c300, sections at 0x1c600
static const U RPB_WAY = 0x1c200, RPB_STEPS = 0x1c300, RPB_SECTIONS = 0x1c600, RPB_THINGS = 0x1c700;
static const std::vector<U> RPB_WAY_GLOBALS = {0x13ce41c, 0x13417d0};
static U rpb_step_number(const void *step) { return ((U)(uintptr_t)step - ic_p(RPB_STEPS)) / 0x24; }
static U __fastcall rpb_class_of(U object) { dev_note(0x7000404, object); return dev_next() % 30 ? ic_p(0x1c080) : 0; }
static U __fastcall rpb_section(const U *step) { dev_note(0xac5fa0, rpb_step_number(step)); return step[8]; }
template <U AT> static U __thiscall rpb_step_says(const uint8_t *step, U a) { h6_note<AT>(rpb_step_number(step), AT == 0xac54e0 ? rpb_step_number((void *)(uintptr_t)a) : a); return (dev_next() & ~0xffu & (AT == 0xac64e0 ? 0 : ~0u)) | (dev_next() % 3 == 0); }
static U __fastcall rpb_is_water(const U *step) { dev_note(0xac5f40, rpb_step_number(step)); return (dev_next() & ~0xffu) | step[7]; }
template <U AT, bool STEP> static float *__thiscall rpb_point(const void *of, float *to) {   // (given somewhere else, at times)
    h6_note<AT>(STEP ? rpb_step_number(of) : (U)(uintptr_t)of);
    if (dev_next() % 4 == 0 && AT != 0xac6250 && AT != 0xac6320) to = arena<float>(RPB_THINGS + 0xc0 + dev_next() % 2 * 0x10);
    for (U i = 0; i < 3; i++) to[i] = rpx_float() / 9;
    return to;
}
static U __thiscall rpb_first_hit(void *self, const U *from, const U *towards, float *far_off, const U *what, const U *also) {
    h6_note<0x48c300>((U)(uintptr_t)self, what[0], what[1], also[0], also[1], *(U *)far_off), rpx_words<0x48c300, 3>(from), rpx_words<0x48c300, 3>(towards);
    *far_off = (float)(dev_next() % 100) / 3;
    return dev_next() % 3 ? dev_next() | 0x100 : 0;
}
template <U AT, U WORDS_B, U YES, class... A> static U __thiscall rpb_moved(void *self, const U *a, const U *b, A... more) {
    h6_note<AT>((U)(uintptr_t)self, more...), rpx_words<AT, 3>(a);
    if (WORDS_B) rpx_words<AT, 3>(b); else dev_note(AT, (U)(uintptr_t)b);
    return (dev_next() & ~0xffu) | (dev_next() % YES == 0);
}
static float *__fastcall rpb_how_far(float *to, U which, U a, U b) {
    for (U v : {which, a, b}) dev_note(0xa87e00, v);
    for (U i = 0; i < 3; i++) to[i] = rpx_float() / 20;
    return to;
}
static float __fastcall rpb_in_after(U a, U b, U c) { for (U v : {a, b, c}) dev_note(0xa88180, v); return (float)(dev_next() % 30) / 10; }
static float __thiscall rpb_level(void *self, const U *at) { h6_note<0xaae330>((U)(uintptr_t)self), rpx_words<0xaae330, 3>(at); return rpx_float(); }
static float __thiscall rpb_heading(void *self, U up) { h6_note<0xaae350>((U)(uintptr_t)self, up & 0xff); return rpx_float(); }
static void __thiscall rpb_stands(void *self, U rows, U height, U up) { h6_note<0xab2d00>((U)(uintptr_t)self, rows, height, up & 0xff); }
static void __thiscall rpb_nearest(void *self, const U *a, const U *b, float *to) { h6_note<0xa914b0>((U)(uintptr_t)self), rpx_words<0xa914b0, 3>(a), rpx_words<0xa914b0, 3>(b); for (U i = 0; i < 3; i++) to[i] = rpx_float(); }
static void __thiscall rpb_facing(float *rows, const U *up, const U *along) { rpx_words<0xbed6e0, 3>(up), rpx_words<0xbed6e0, 3>(along); for (U i = 0; i < 12; i++) if (i % 4 != 3) rows[i] = rpx_float() / 150; }
static void __thiscall rpb_splash(void *self, const U *at, U much) { h6_note<0x9d6110>((U)(uintptr_t)self, much), rpx_words<0x9d6110, 3>(at); }
template <U AT, U GIVES> static U __cdecl rpb_one() { dev_note(AT, 1); return ic_p(GIVES); }
static U __fastcall rpb_pools(U section) { dev_note(0xaae2b0, section); return dev_next() % 5 ? dev_next() | 1 : 0; }
static U __fastcall rpb_kind_of(U section) { dev_note(0xaaf3c0, section); return ic_p(RPB_THINGS + 0x20 - 0xc0 + dev_next() % 2 * 4); }
static void __fastcall rpb_gives_up(U reference) { dev_note(0x7a9550, reference); *(uint8_t *)(uintptr_t)(reference + 0x18) = 0; }
static void rpb_swimmer(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x1c000, 0x1c900);
    const float SMALL = 77;
    // the way: known already, or to be found by its handle, or none
    const bool is_known = r.range(0, 2) == 0;
    *arena<U>(IC_SELF + 0x20c) = ic_p(0x1c000), *arena<uint8_t>(IC_SELF + 0x220) = is_known ? 1 : 0;
    *arena<U>(IC_SELF + 0x21c) = !is_known ? r.next() : r.range(0, 20) ? ic_p(RPB_WAY) : 0;
    *arena<U>(0x1c00c) = r.range(0, 30) ? ic_p(0x1c040) : 0, rpq_table(0x1c040, 0x1c060, {{4, (void *)rpb_class_of}});
    const U id = (U)r.range(0, 2);
    rpv_global(0x13ce41c) = id, *arena<U>(0x1c094) = ic_p(0x1c0a0), *arena<U>(0x1c098) = r.range(0, 30) ? 3 : id;
    for (U i = 0; i < 3; i++) *arena<U>(0x1c0a0 + i * 4) = i != id || r.range(0, 30) ? ic_p(0x1c0c0 + i * 0x20) : 0, *arena<U>(0x1c0d0 + i * 0x20) = i == id ? RPB_WAY - 0x1c040 : r.next();
    U *const way = arena<U>(RPB_WAY);
    way[0x10] = ic_p(RPB_STEPS), way[0x11] = (U)r.range(2, 12);
    way[0x13] = (U)(r.range(0, 5) ? r.range(0, (int)way[0x11] - 1) : r.range(-1, 1)), way[0x14] = way[0x13] + (U)(r.range(0, 4) ? 1 : r.range(0, 1) * 2), way[0x15] = (U)(r.range(0, 3) ? r.range(0, 10) : r.range(-1, 11));
    if (r.range(0, 3) == 0) way[0x15] = 0;
    if ((int32_t)way[0x14] < 0) way[0x14] = 0;
    for (U i = 0; i < 14; i++) { U *const step = arena<U>(RPB_STEPS + i * 0x24); step[7] = (U)(r.range(0, 2) != 0), step[8] = r.range(0, 25) ? ic_p(RPB_SECTIONS + (U)r.range(0, 1) * 0x40 - 0x100) : 0; }
    for (U i = 0; i < 2; i++) *arena<U>(RPB_SECTIONS + i * 0x40 + 0x20) = (U)(r.range(0, 4) ? 2 : r.range(0, 3)), *arena<int32_t>(RPB_SECTIONS + i * 0x40 + 0x34) = r.range(-20, 20);
    // what they do
    rpq_table(IC_SELF, 0x1c800, {{0x144, (void *)&rpq_yes<0x7000144>}});
    static const U MOVES[] = {0, 0xa6, 0x117, 0x118, 0x119, 0x11a, 0x11d, 0x11d, 0x122, 0x125, 0x141, 0x141, 0x142, 0x143};
    ic_self(0xb8) = MOVES[r.range(0, 13)], *arena<float>(IC_SELF + 0xbc) = (float)(r.range(0, 5) ? r.range(0, 500) : r.range(0, 5000)) / 100;
    const auto small = [&](U at, float by) { *arena<float>(IC_SELF + at) = (float)r.range(-1000, 1000) / by; };
    for (U at = 0x50; at < 0x80; at += 4) small(at, 1000);
    for (U at : {0x80u, 0x84u, 0x88u}) small(at, SMALL);
    *arena<float>(IC_SELF + 0x114) = (float)r.range(1, 300) / 100, *arena<float>(IC_SELF + 0x118) = (float)r.range(1, 300) / 100;
    for (U at : {0xc7u, 0x120u, 0x121u, 0x224u}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, 1) ? 0 : r.range(1, 2));
    // what else there is
    *arena<U>(RPB_THINGS + 0x154 - 0x100) = ic_p(RPB_THINGS + 0x80), *arena<float>(RPB_THINGS + 0x90) = (float)r.range(-90, 90) / 7, *arena<float>(RPB_THINGS + 0xa0) = (float)r.range(-90, 90) / 7;
    *arena<U>(RPB_THINGS + 0x20) = ic_p(RPB_THINGS + 0x90 - 0x1bc), *arena<U>(RPB_THINGS + 0x24) = ic_p(RPB_THINGS + 0xa0 - 0x1bc);
    rpv_global(0x13417d0) = r.next(), *arena<float>(0x60) = (float)r.range(1, 1000) / 1000;
}
// ---- a guest in a pool: themselves at 0x400; handles, an object with everything and what else there is from 0x1c000
static const U RPZ_OBJECT = 0x1c200, RPZ_WAYS = 0x1c300, RPZ_STEPS = 0x1c400, RPZ_FITTING = 0x1c500, RPZ_SECTION = 0x1c600, RPZ_NODES = 0x1d800, RPZ_REFS = 0x1d900, RPZ_WATER = 0x1c800, RPZ_SLIDE = 0x1ca00, RPZ_QUEUE = 0x1cc00, RPZ_OTHER = 0x1d000,
               RPZ_TABLES = 0x1d400;
static const std::vector<U> RPZ_GLOBALS = {0x13ce41c, 0x12f4e84, 0x1309020, 0x133a270, 0x10efc7c, 0x12ffe04};
static U __fastcall rpz_class_of(U object) { dev_note(0x7000404, object); return ic_p(0x1c080); }
static U rpz_a_way() { return dev_next() % 4 ? ic_p(RPZ_WAYS + dev_next() % 2 * 0x60) : 0; }
static void rpz_known(U ref, U part) { *(U *)(uintptr_t)(ref + 0x14) = part, *(uint8_t *)(uintptr_t)(ref + 0x18) = 1; }
static void rpz_may_leave() { if (dev_next() % 9 == 0) ic_self(0x190) = 0x100; else if (dev_next() % 9 == 0) ic_self(0x194) = dev_next() % 9; }
static U __thiscall rpz_goes(void *self, U time) { h6_note<0x7d0520>((U)(uintptr_t)self, time), rpz_may_leave(); return dev_next() % 3; }
static void __fastcall rpz_leaves(U self) { dev_note(0x7ce720, self), rpz_may_leave(); }
static void __thiscall rpz_says(void *self, U what, U a) { h6_note<0x7cd220>((U)(uintptr_t)self, what, a), rpz_may_leave(); }
static void __fastcall rpz_no_way(U ref) { dev_note(0x7a9550, ref), rpz_known(ref, 0); }
static U __thiscall rpz_ref_made(U *ref, U what) { h6_note<0x7a94f0>(0, what), ref[0] = dev_next() & ~1u; return (U)(uintptr_t)ref; }
static U __thiscall rpz_ride_ref(U *ref, U what) { h6_note<0x762270>(0, what), ref[0] = dev_next() & ~1u; return (U)(uintptr_t)ref; }
static U __thiscall rpz_way_set(void *ref, const U *from) { h6_note<0x7a8670>((U)(uintptr_t)ref, from[0]), rpz_known((U)(uintptr_t)ref, rpz_a_way()); return (U)(uintptr_t)ref; }
static U __thiscall rpz_ride_set(void *ref, const U *from) {
    h6_note<0x75cd70>((U)(uintptr_t)ref, from[0]), rpz_known((U)(uintptr_t)ref, ic_p(RPZ_QUEUE));
    if (dev_next() % 2) *((uint8_t *)ref + 0x18) = 0, ((U *)ref)[1] = ic_p(0x1c000);   // (to be asked for)
    return (U)(uintptr_t)ref;
}
static void __fastcall rpz_ref_gone(const U *ref) { dev_note(0x40f730, ref[0]); if (ref[0] & 1) dev_note(0x40f730, ref[-1]); }
static void rpz_where(U *to) { to[0] = dev_next(), to[1] = dev_next() | 1, to[2] = dev_next(), to[3] = dev_next() % 6 ? ic_p(RPZ_SECTION) : 0, to[4] = dev_next() % 2; }
static U __thiscall rpz_place(U *to, const U *at) { h6_note<0xac6870>(0, at[0], at[1], at[2]), rpz_where(to); return (U)(uintptr_t)to; }
static U __fastcall rpz_no_place(U *to) { dev_note(0xac67c0, 1), rpz_where(to); return (U)(uintptr_t)to; }
static void __thiscall rpz_place_set(U *to, const U *from) { h6_note<0x7d04f0>(to[2], from[2]); for (U i : {2u, 3u, 4u}) to[i] = from[i]; }
static U __fastcall rpz_section(const U *where) { dev_note(0xac5fa0, where[2]); return where[3]; }
static U __fastcall rpz_is_water(const U *where) { dev_note(0xac5f40, where[2]); return (dev_next() & ~0xffu) | where[4]; }
static U __thiscall rpz_on_way(void *way, const U *where) { h6_note<0xac5a00>((U)(uintptr_t)way, where[2]); return (dev_next() & ~0xffu) | (dev_next() % 2); }
template <U AT, U GIVES, U ONE_IN> static U __fastcall rpz_part(U object) { dev_note(AT, object); return object && dev_next() % ONE_IN ? ic_p(GIVES) : 0; }
template <U AT, U ONE_IN, class... A> static U __thiscall rpz_seldom(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, a...); return (dev_next() & ~0xffu) | (dev_next() % ONE_IN == 0); }
template <U AT, U ONE_IN> static U __thiscall rpz_in_shape(void *self, const U *off) { h6_note<AT>((U)(uintptr_t)self), rpx_words<AT, 3>(off); return (dev_next() & ~0xffu) | (dev_next() % ONE_IN == 0); }
static U __thiscall rpz_in_cell(void *self, U cells, const U *off) { h6_note<0xa906c0>((U)(uintptr_t)self, cells), rpx_words<0xa906c0, 3>(off); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static void __thiscall rpz_moved_to(void *self, float *to, U which, U spread) { h6_note<0x8fe240>((U)(uintptr_t)self, which, spread); for (U i = 0; i < 3; i++) to[i] = rpx_float(); }
static void __thiscall rpz_spot(void *self, U which, float *to) { h6_note<0xa973b0>((U)(uintptr_t)self, which); for (U i = 0; i < 16; i++) to[i] = rpx_float(); }
template <U AT> static float __thiscall rpz_float(void *self) { h6_note<AT>((U)(uintptr_t)self); return (float)(int32_t)(dev_next() % 1000) / 77; }
static float __thiscall rpz_lasting(void *self, U which) { h6_note<0xa971d0>((U)(uintptr_t)self, which); return (float)(int32_t)(dev_next() % 1000) / 400; }
static U __thiscall rpz_first(void *self, U who, U place, uint8_t *is_first) { h6_note<0x535cc0>((U)(uintptr_t)self, who, place), *is_first = (uint8_t)dev_next(); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __thiscall rpz_takes(void *self, U place, U who) { h6_note<0xa97860>((U)(uintptr_t)self, place, who); return (dev_next() & ~0xffu) | (dev_next() % 6 != 0); }
static U __fastcall rpz_line(U queue) { dev_note(0x557bb0, queue); return ic_p(RPZ_NODES + 0x70 - 0x10); }
static U __thiscall rpz_plan(U *plan, U most, U what) { h6_note<0x7d4370>(0, most, what), plan[0] = dev_next(); return (U)(uintptr_t)plan; }
static U __thiscall rpz_look_plan(U *plan, U most, U what) { h6_note<0x7c1f70>(0, most, what), plan[0] = dev_next(), plan[9] = ~0u; return (U)(uintptr_t)plan; }
struct RpzGiven { U words[9]; };
static U __thiscall rpz_plan_to(U *plan, U most, RpzGiven to, U scale) { h6_note<0x7d4190>(0, most, to.words[2], scale, to.words[5] == (U)(uintptr_t)&to), plan[0] = dev_next(); return (U)(uintptr_t)plan; }
static U __thiscall rpz_place_copied(U *to, const U *from) { h6_note<0x7cd120>(0, from[2]), to[2] = from[2] + 1, to[5] = (U)(uintptr_t)to; return (U)(uintptr_t)to; }
template <U AT> static U __thiscall rpz_way_made(U *plan, const U *where, U is_other) { h6_note<AT>(0, plan[0], where[2], is_other); return dev_next(); }
template <U AT> static void __fastcall rpz_plan_gone(const U *plan) { dev_note(AT, plan[0]); }
static void __thiscall rpz_boards(void *self, U a, U b, const U *at) { h6_note<0x4bf020>((U)(uintptr_t)self, a, b), rpx_words<0x4bf020, 3>(at); }
static U __thiscall rpz_seat(void *self, U place) { h6_note<0x7000574>((U)(uintptr_t)self, place); return dev_next() % 4 - 1; }
static U __thiscall rpz_swims_to(void *self, const U *to, U step) { h6_note<0x7c2ac0>((U)(uintptr_t)self, step), rpx_words<0x7c2ac0, 3>(to); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __thiscall rpz_turns_to(void *self, const U *to, U step, U a) { h6_note<0x7c6280>((U)(uintptr_t)self, step, a), rpx_words<0x7c6280, 3>(to); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __thiscall rpz_fader(U *self, U a, U b, U what, const U *place, const U *still, U how) {
    h6_note<0x47d570>((U)(uintptr_t)self, a, b, what, how), rpx_words<0x47d570, 3>(place), rpx_words<0x47d570, 3>(still);
    for (U i = 0; i < 0xb; i++) self[i] = dev_next();
    U &next = *arena<U>(0x2c);
    U *const sound = arena<U>(next);
    next += 0x70, sound[3] = ic_p(next), next += 0x90, sound[0x11] = (U)(uintptr_t)re_text("Old"), self[3] = (U)(uintptr_t)sound;
    return (U)(uintptr_t)self;
}
static U __thiscall rpz_water(void *self, U a, U b, U c) { h6_note<0x947720>((U)(uintptr_t)self, a, b, c), rpv_global(0x133a270) = ic_p(RPZ_WATER); return (U)(uintptr_t)self; }
static void rpz_ref(Rng &r, U at, U part, bool may_be_none) {
    *arena<U>(at + 4) = ic_p(0x1c000), *arena<uint8_t>(at + 0x18) = (uint8_t)(r.range(0, 2) ? r.range(1, 255) : 0);
    *arena<U>(at + 0x14) = *arena<uint8_t>(at + 0x18) ? may_be_none && r.range(0, 1) ? 0 : ic_p(part) : r.next();
}
static void rpz_guest(Rng &r) {
    h6_fresh(r), *arena<U>(0x2c) = 0x8000, rc_noise(r, 0x1c000, 0x1d600);
    nt_handles();
    *arena<U>(0x1c00c) = ic_p(RPZ_OBJECT);
    for (U k = 1; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 9) ? ic_p(RPZ_OBJECT + k * 4) : 0;
    rpq_table(RPZ_OBJECT, RPZ_TABLES, {{4, (void *)rpz_class_of}});
    // its class (0x1c080): a way, a queue, somebody else
    *arena<U>(0x1c094) = ic_p(0x1c0a4), *arena<U>(0x1c098) = 3;
    static const U PARTS[] = {RPZ_WAYS, RPZ_QUEUE, RPZ_OTHER};
    for (U i = 0; i < 3; i++) *arena<U>(0x1c0a4 + i * 4) = i || r.range(0, 1) ? ic_p(0x1c0c0 + i * 0x14) : 0, *arena<U>(0x1c0d0 + i * 0x14) = PARTS[i] - RPZ_OBJECT;
    rpv_global(0x13ce41c) = 0, rpv_global(0x12f4e84) = 1, rpv_global(0x1309020) = 2;
    for (U i = 0; i < 2; i++) *arena<U>(RPZ_WAYS + i * 0x60 + 0x40) = ic_p(RPZ_STEPS), *arena<U>(RPZ_WAYS + i * 0x60 + 0x4c) = (U)r.range(0, 5);
    for (U i = 0; i < 6; i++) *arena<U>(RPZ_STEPS + i * 0x24 + 0xc) = r.range(0, 5) ? ic_p(RPZ_SECTION) : 0, *arena<U>(RPZ_STEPS + i * 0x24 + 0x10) = (U)r.range(0, 1);
    // themselves
    rpq_table(IC_SELF, RPZ_TABLES + 0x20, {{0x34, (void *)&rpz_float<0x7000034>}, {0xd4, (void *)&h6tv<0x70000d4>}, {0xec, (void *)&rpq_yes<0x70000ec>}, {0x130, (void *)&h6tv<0x7000130, U>}, {0x144, (void *)&rpq_yes<0x7000144>}});
    rpq_table(IC_SELF + 0x1bc, RPZ_TABLES + 0x180, {{0, (void *)&h6tv<0x7000001>}}), rpw_joined(&ic_self(0x1bc), ic_p(0x1c040 + (U)r.range(0, 1) * 0x40));
    rpz_ref(r, IC_SELF + 0x208, RPZ_WAYS, true), rpz_ref(r, IC_SELF + 0x2bc, RPZ_QUEUE, false);
    static const U MOVES[] = {0, 0x23, 0xa6, 0x117, 0x118, 0x119, 0x121, 0x133, 0x134, 0x10e, 0x10f, 0x110, 0x11a, 0x11c, 0x143};
    ic_self(0x190) = r.range(0, 15) ? 0x103 : r.next(), ic_self(0x194) = (U)r.range(0, 9), ic_self(0xb8) = MOVES[r.range(0, 14)];
    if (ic_self(0x194) == 6 && r.range(0, 1)) ic_self(0xb8) = 0x10e + (U)r.range(0, 2);
    if (ic_self(0x194) == 7 && r.range(0, 1)) ic_self(0xb8) = 0x11c;
    const auto put = [](U at, float v) { *arena<float>(IC_SELF + at) = v; };
    put(0xbc, (float)(r.range(0, 5) ? r.range(0, 300) : r.range(0, 5000)) / 100);
    for (U at = 0x50; at < 0x80; at += 4) put(at, (float)r.range(-1000, 1000) / 1000);
    for (U at : {0x80u, 0x84u, 0x88u}) put(at, (float)r.range(-1000, 1000) / 77);
    put(0x114, (float)r.range(1, 300) / 100), put(0x118, (float)r.range(1, 300) / 100), put(0x1a4, (float)r.range(-100, 200) / 100), put(0x228, (float)r.range(-100, 100) / 7);
    put(0x230, (float)r.range(0, 90) / 100), put(0x234, (float)r.range(0, 50) / 100), put(0x238, (float)r.range(0, 110) / 100), put(0x3e0, (float)(r.range(0, 2) ? r.range(0, 9) : 0) / 5);
    ic_self(0x22c) = (U)(r.range(0, 2) ? r.range(0, 9) : -r.range(1, 5)), ic_self(0x30c) = r.range(0, 1) ? 0 : ic_p(RPZ_NODES + (U)r.range(1, 2) * 0x10);
    for (U at : {0xc7u, 0x224u, 0x23cu}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, at == 0x23c ? 3 : 1) ? 0 : r.range(1, 2));
    // things to do
    static const U KINDS[] = {1, 3, 4, 2, 5};
    const U step = ic_self(0x194);
    *arena<U>(RPZ_FITTING + 0x8c) = r.range(0, 4) ? step == 4 ? 3 : step == 5 ? 1 : step == 6 ? 4 : KINDS[r.range(0, 4)] : KINDS[r.range(0, 4)], *arena<U>(RPZ_SECTION + 0x120) = (U)r.range(2, 5);
    rpq_table(RPZ_SLIDE, RPZ_TABLES + 0x40, {{0x5c, (void *)&h6tv<0x700055c>}, {0x74, (void *)rpz_seat}}), *arena<U>(RPZ_SLIDE + 0x70) = r.range(0, 7) ? 2 : r.next();
    rpq_table(RPZ_SLIDE + 0x140, RPZ_TABLES + 0xc0, {{0x3c, (void *)&rpz_seldom<0x700063c, 6>}, {0x5c, (void *)&rpz_seldom<0x700065c, 6>}});
    rpq_table(RPZ_QUEUE, RPZ_TABLES + 0x140, {{0x40, (void *)&h6tv<0x7000740>}, {0x44, (void *)&h6tv<0x7000744>}});
    for (U i = 0; i < 4; i++) {
        U *const node = arena<U>(RPZ_NODES + i * 0x10);
        node[0] = i < 3 ? ic_p(RPZ_NODES + i * 0x10 + 0x10) : 0, node[1] = i ? ic_p(RPZ_NODES + i * 0x10 - 0x10) : 0, node[2] = ic_p(RPZ_REFS + i * 0x20), rpz_ref(r, RPZ_REFS + i * 0x20, RPZ_OTHER, i == 1);
    }
    *arena<U>(RPZ_NODES + 0x70) = ic_p(RPZ_NODES + (U)r.range(0, 2) * 0x10);
    *arena<U>(RPZ_OTHER + 0x190) = r.range(0, 5) ? 0x103 : r.next(), *arena<uint8_t>(RPZ_OTHER + 0x224) = (uint8_t)(r.range(0, 5) != 0), rpz_ref(r, RPZ_OTHER + 0x208, RPZ_WAYS + 0x60, true);
    const float by = r.range(0, 3) ? 1000 : 50;
    for (U i = 0; i < 3; i++) *arena<float>(RPZ_OTHER + 0x80 + i * 4) = *arena<float>(IC_SELF + 0x80 + i * 4) + (float)r.range(-700, 700) / by;
    rpv_global(0x133a270) = r.range(0, 5) ? ic_p(RPZ_WATER) : 0, *arena<U>(RPZ_WATER + 0x2c) = r.next(), *arena<U>(RPZ_WATER + 0x154) = r.next(), rpv_global(0x10efc7c) = r.next(), rpv_global(0x12ffe04) = r.range(0, 2) ? r.next() : 0;
    *arena<float>(0x60) = (float)r.range(1, 1000) / 1000;
    if (r.range(0, 9) == 0) put(0x1a4, *arena<float>(0x60));   // (its last moment)
}
#else
    {
        RprStubs stubs = {IC_T(cd2b30, U), {0x48c9c0, (void *)rpb_listens}, IC_T(4749d0), IC_T(441030), {0xbdbd90, (void *)&h9k_stream<0xbdbd90>}, {0xbeca40, (void *)rpb_kind}, {0xbecc10, (void *)rpb_known}, {0xbec5e0, (void *)rpb_kind_gone},
            {0xbdadc0, (void *)&h6cv<0xbdadc0>}, {0xbd9fa0, (void *)&h6cv<0xbd9fa0>}, {0xbd9c10, (void *)h9k_stream_copy}, {0xbd9f00, (void *)rpb_opened}, {0xbdbe60, (void *)h9k_base_stream}, {0xbd9d20, (void *)h9k_reads}, {0xbd99e0, (void *)h9k_stream_gone},
            {0xbd9ba0, (void *)h9m_stream_from}, {0xa65670, (void *)rpb_in_file}, {0xbd1880, (void *)rpb_in_file_gone}, {0x86d3a0, (void *)rpb_shape}, {0x869400, (void *)rpb_put}, IC_T(868000, U), {0x477b20, (void *)rpb_world}, {0xa77740, (void *)rpb_body},
            IC_T(a6c960, U), IC_T(a6c9a0, U), IC_T(a6c9e0, U), IC_T(a7a000, U), {0xa6b310, (void *)rpb_spring}, IC_T(a6bd00, U), IC_T(a6bde0, U), {0x47d160, (void *)rpb_sound}, IC_T(ce4770, U)};
        for (const auto &s : RE_TEXTS) stubs.push_back({s.at, s.stand_in});
        Test t{0xa65730, rpb_buggy, [](void *fn) { const U *const a = arena<U>(0x60); return rpw_with_globals(RPB_GLOBALS, [&] { return Result{((U(__thiscall *)(void *, U, U))fn)(arena<void>(IC_SELF), a[0], a[1])}; }); }};
        t.iterations = 6000;
        h6_with(t, stubs, RPB_GLOBALS);
        quick(t);
        RprStubs swims = {{0xac5fa0, (void *)rpb_section}, {0xac5f40, (void *)rpb_is_water}, {0xac64e0, (void *)&rpb_step_says<0xac64e0>}, {0xac54e0, (void *)&rpb_step_says<0xac54e0>}, {0xac6250, (void *)&rpb_point<0xac6250, true>},
            {0xac62c0, (void *)&rpb_point<0xac62c0, true>}, {0xac6320, (void *)&rpb_point<0xac6320, true>}, {0xaae430, (void *)&rpb_point<0xaae430, false>}, {0x48c300, (void *)rpb_first_hit}, {0x44cc40, (void *)&rpb_one<0x44cc40, 0x1c8f0>},
            {0x436770, (void *)&rpb_one<0x436770, RPB_THINGS - 0x100>}, {0x7c2f40, (void *)&rpb_moved<0x7c2f40, 3, 4, U>}, {0x7c6280, (void *)&rpb_moved<0x7c6280, 0, 2, U>}, {0x7c2970, (void *)&rpb_moved<0x7c2970, 0, 3, U>}, {0xa87e00, (void *)rpb_how_far},
            {0xa88180, (void *)rpb_in_after}, {0xaae330, (void *)rpb_level}, {0xaae350, (void *)rpb_heading}, {0xab2d00, (void *)rpb_stands}, {0xa914b0, (void *)rpb_nearest}, {0xbed6e0, (void *)rpb_facing}, {0x9d6110, (void *)rpb_splash},
            {0xaae2b0, (void *)rpb_pools}, {0xaaf3c0, (void *)rpb_kind_of}, {0x7a9550, (void *)rpb_gives_up}, {0xac6b10, (void *)&rpq_yes<0xac6b10>}, IC_T(7c3ec0), IC_T(9024b0, U, U, U, U, U, U), IC_T(7cbfd0, U), IC_T(7c3ff0, U, U), IC_T(8fffe0, U)};
        Test t2{0x7d0520, rpb_swimmer, [](void *fn) { return rpw_with_globals(RPB_WAY_GLOBALS, [&] { return Result{((U(__thiscall *)(void *, float))fn)(arena<void>(IC_SELF), *arena<float>(0x60))}; }); }};
        t2.iterations = 40000;
        h6_with(t2, swims, RPB_WAY_GLOBALS);
        quick(t2);
        RprStubs lives = {{0x7d0520, (void *)rpz_goes}, {0x7ce720, (void *)rpz_leaves}, {0x7cd220, (void *)rpz_says}, {0x7a9550, (void *)rpz_no_way}, {0x7a94f0, (void *)rpz_ref_made}, {0x762270, (void *)rpz_ride_ref}, {0x7a8670, (void *)rpz_way_set}, {0x75cd70, (void *)rpz_ride_set},
            {0x40f730, (void *)rpz_ref_gone}, {0xac6870, (void *)rpz_place}, {0xac67c0, (void *)rpz_no_place}, {0x7d04f0, (void *)rpz_place_set}, {0xac5fa0, (void *)rpz_section}, {0xac5f40, (void *)rpz_is_water}, {0xac5a00, (void *)rpz_on_way},
            {0x7c2190, (void *)&rpz_part<0x7c2190, RPZ_FITTING, 6>}, {0x7c1e00, (void *)&rpz_part<0x7c1e00, RPZ_SECTION, 4>}, {0x49ac80, (void *)&rpz_part<0x49ac80, RPZ_SLIDE, 3>}, {0x436660, (void *)&rpz_part<0x436660, RPZ_SLIDE, 9>},
            {0x40da20, (void *)&rpz_part<0x40da20, RPZ_OTHER, 6>}, {0x4712b0, (void *)&rpz_part<0x4712b0, 0x1c1f0, 3>}, {0xaae2b0, (void *)rpb_pools}, {0xaae430, (void *)&rpb_point<0xaae430, false>}, {0x7c2120, (void *)&rpz_in_shape<0x7c2120, 2>},
            {0xa906c0, (void *)rpz_in_cell}, {0x8fe240, (void *)rpz_moved_to}, {0x8fe220, (void *)&rpq_there_of<0x8fe220, 0x1c1e0>}, {0x8fe2a0, (void *)&rpz_seldom<0x8fe2a0, 3, U, U>}, IC_T(8fe1e0, U, U, U), IC_T(8fffe0, U), IC_T(7c3ff0, U, U), IC_T(7d3fb0, U), IC_T(7cc220, U, U),
            IC_T(7c3ec0), {0xac5540, (void *)&rpz_seldom<0xac5540, 4>}, {0xac5510, (void *)&rpz_seldom<0xac5510, 2>}, {0xa97860, (void *)rpz_takes}, IC_T(ab3a80, U, U), IC_T(7622d0), IC_T(4d2540, U, U, U, U), IC_T(4bf110, U), IC_T(a98c60),
            IC_T(532e30, U), {0x557bb0, (void *)rpz_line}, {0x535cc0, (void *)rpz_first}, {0x7d4370, (void *)rpz_plan}, {0x7c1f70, (void *)rpz_look_plan}, {0x7d4190, (void *)rpz_plan_to}, {0x7cd120, (void *)rpz_place_copied}, {0xaabd70, (void *)&rpz_way_made<0xaabd70>},
            {0xaabd40, (void *)&rpz_way_made<0xaabd40>}, {0xaabc60, (void *)&rpz_way_made<0xaabc60>}, {0x7cd1d0, (void *)&rpz_plan_gone<0x7cd1d0>}, {0x7cd180, (void *)&rpz_plan_gone<0x7cd180>}, {0x4bf020, (void *)rpz_boards}, IC_T(4bf150, U), {0xa973b0, (void *)rpz_spot},
            {0x7c2f40, (void *)&rpb_moved<0x7c2f40, 3, 2, U>}, IC_T(a971b0, U), {0xa971d0, (void *)rpz_lasting}, {0x47d570, (void *)rpz_fader}, {0x7c2ac0, (void *)rpz_swims_to}, {0x7c6280, (void *)rpz_turns_to}, IC_T(759690, U, U), IC_T(8055c0, U), {0x805750, (void *)rpw_none},
            {0x947720, (void *)rpz_water}, IC_T(800860)};
        for (const auto &s : RE_TEXTS) lives.push_back({s.at, s.stand_in});
        Test t3{0x7d89e0, rpz_guest, [](void *fn) { *arena<U>(0x1c1e0) = ic_p(0x1c1e4); return rpw_with_globals(RPZ_GLOBALS, [&] { return ((void(__thiscall *)(void *, float))fn)(arena<void>(IC_SELF), *arena<float>(0x60)), Result{}; }); }};
        t3.iterations = 60000;
        h6_with(t3, lives, RPZ_GLOBALS);
        quick(t3);
    }
#endif
