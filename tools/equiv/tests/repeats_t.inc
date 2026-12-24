// Long functions that say the same thing again and again, the twentieth lot (forever/src/rewrite/repeats_t.cpp), on what the files before have.
#if EQUIV_PART == 1
static float rpt_number() { return (float)(int32_t)(dev_next() % 4001 - 2000) / 7.0f; }
template <U AT, class... A> static float __thiscall rpt_float(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return rpt_number(); }
static void rpt_same_class(const IcCase &c, std::initializer_list<U> ids) { for (U id : ids) *(U *)(uintptr_t)id = *(U *)(uintptr_t)c.id; }
// a kept reference (at `at`) to part k, or to none when k < 0
static void rpt_keep(Rng &r, U at, int k) {
    *arena<U>(at) = ic_p(IC_HANDLES + (U)(k < 0 ? r.range(6, 9) : k) * 0x10);
    const bool is_kept = r.range(0, 2) == 0;
    *arena<U>(at + 0x10) = is_kept ? k < 0 ? 0 : ic_p(ic_part_at(k)) : r.next(), arena<uint8_t>(at)[0x14] = is_kept ? (uint8_t)r.range(1, 255) : 0;
}
// ---- flat rides
static const U RPT_RUNS = 0x1c800;
static U *__thiscall rpt_picture(U *ref, const char *name, const U *way, U one) { ra_letters(0x41cb90, name), dev_note(0x41cb90, (U)(uintptr_t)way == 0x1303cfc || (U)(uintptr_t)way == 0x12f4ff8 ? (U)(uintptr_t)way : way[0]), dev_note(0x41cb90, one), ref[0] = dev_next(); return ref; }
static void __thiscall rpt_watched(void *self, const U *ref, U one) { h6_note<0x552200>((U)(uintptr_t)self, ref[0], ref[1], one), dev_note(0x552200, ref[4] == (U)(uintptr_t)ref); }
static U __thiscall rpt_watch_made(void *self, U a, U b, U c) { h6_note<0x54bc30>((U)(uintptr_t)self, a, b, c), *(U *)0x12f523c = (U)(uintptr_t)self; return (U)(uintptr_t)self; }
static U __thiscall rpt_ride_kind(void *kind) { h6_note<0xbb5120>((U)(uintptr_t)kind); return (dev_next() & ~0xffu) | *arena<uint8_t>(0x1c7f0); }
static U __thiscall rpt_least(void *self, U places) { h6_note<0x52f860>((U)(uintptr_t)self, places); return dev_next() % 5; }
static U __thiscall rpt_places(void *self) { h6_note<0x700010c>((U)(uintptr_t)self); return dev_next() % 6; }
template <U AT> static U __thiscall rpt_seldom(void *self) { h6_note<AT>((U)(uintptr_t)self); return (dev_next() & ~0xffu) | (dev_next() % 6 == 0); }
static void rpt_ride(Rng &r, const IcCase &c) {
    rc_noise(r, 0x1c000, 0x1d000), nt_handles(), rpt_same_class(c, {0x130b5c8});
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, false);
    rpq_table(IC_SELF, 0x1c200, {{0x10c, (void *)rpt_places}});
    rpq_table(IC_SELF + 0x140, 0x1c400, {{0x18, (void *)&h6tv<0x7000018>}, {0x3c, (void *)&rpt_seldom<0x700003c>}, {0x5c, (void *)&rpt_seldom<0x700005c>}});
    const int cars = r.range(0, 9) ? r.range(1, 4) : r.range(-1, 0), places = r.range(1, 3), riders = r.range(0, 9);
    ic_self(0x394) = (U)cars, ic_self(0x370) = (U)(places * (cars > 0 ? cars : 1) + (cars > 1 ? r.range(0, cars - 1) : 0));
    ic_self(0xcc) = ic_p(0x1ca00), ic_self(0x70) = (U)(r.range(0, 3) ? r.range(1, 2) : 0);
    const int often = r.range(0, 3);
    for (int i = 0; i <= riders; i++) {
        const U node = 0x1ca00 + (U)i * 0x10, rider = 0x1cb00 + (U)i * 0x40;
        *arena<U>(node) = i < riders ? ic_p(node + 0x10) : 0, *arena<U>(node + 8) = ic_p(rider) - 0xa0;
        *arena<U>(rider + 0x10) = (U)(r.range(0, 3) < often ? 3 : r.range(0, 4)), *arena<U>(rider + 0x1c) = (U)r.range(0, places * 4 - 1);
    }
    U *const steps = arena<U>(RPT_RUNS), *const times = steps + 8, *const runs = steps + 16, *const turns = steps + 24;
    ic_self(0x358) = ic_p(RPT_RUNS), ic_self(0x364) = ic_p(RPT_RUNS + 0x20), ic_self(0x38c) = ic_p(RPT_RUNS + 0x40), ic_self(0x398) = ic_p(RPT_RUNS + 0x60);
    const auto time = [&r](U *to) { const float v = (float)r.range(-1, 8) / 2.0f; memcpy(to, &v, 4); };
    for (int i = 0; i < 8; i++) steps[i] = (U)(r.range(0, 9) ? r.range(0, 4) : r.range(5, 6)), time(times + i), turns[i] = (U)r.range(0, 5);
    ic_self(0x354) = (U)(r.range(0, 9) ? r.range(0, 5) : 6), time(&ic_self(0x360)), ic_self(0x3ec) = (U)r.range(0, 4);
    arena<U>(0x60)[1] = r.range(0, 7) ? runs[cars > 0 && r.range(0, 1) ? r.range(0, cars - 1) : 0] : r.next();
    ic_self(0x284) = (U)r.range(-1, 4), ic_self(0x288) = (U)r.range(-1, 4), ic_self(0x3e8) = (U)r.range(0, 4), ic_self(0x400) = (U)r.range(1, 6);
    ic_self(0xe4) = r.next() & (r.range(0, 1) ? ~0u : ~0x1000u);
    ic_self(0xa8) = ic_p(0x1c700), ic_self(0x3a8) = ic_p(0x1c740), ic_self(0x414) = (U)r.range(0, 3);
    *arena<U>(0x1c740) = ic_p(0x1cd80), *arena<U>(0x1c758) = ic_p(0x1cd90), *arena<U>(0x1c760) = ic_p(0x1cec0), *arena<uint8_t>(0x1c7f0) = (uint8_t)r.range(0, 1);
    for (U i = 0; i < 4; i++) *arena<U>(0x1cec4 + i * 12) = (U)r.range(0, 3);
    *arena<U>(0x1cd80 + 0xcc) = (U)r.range(0, 3), *arena<U>(0x1cd90 + 0xcc) = (U)r.range(0, 3);
    *(U *)0x12f523c = r.range(0, 1) ? ic_p(0x1c780) : 0;
}
// its set-up: arrays taken one after another, and names that are there or not
static void *rpt_array(U size) {
    U &next = *arena<U>(0x1c3f0);
    void *const p = arena<void>(next);
    if (next + size < 0x1f000) next += (size + 15) & ~15u;
    return p;
}
template <U AT, U STRIDE> static void __thiscall rpt_sized(U *array, U n) { h6_note<AT>((U)(uintptr_t)array, n), array[0] = (U)(uintptr_t)rpt_array(n * STRIDE), array[1] = n; }
static U __thiscall rpt_place(void *model, U **name) { h6_note<0x7000000>((U)(uintptr_t)model), nb_note(0x7000000, *name); return dev_next() % 8 == 0 ? 0 : dev_next() % 3 ? dev_next() >> 1 : dev_next() % 5 ? ~0u : ~1u; }
static void __thiscall rpt_link_gone(U *ref) { if (ref[3]) return nt_plain_gone(ref); dev_note(0x40f730, ref[0]), dev_note(0x40f730, ref[1]); }   // (one of those made below)
static U __thiscall rpt_link_made(U *to, void *object) { h6_note<0x4ad7c0>((U)(uintptr_t)object); for (int i = 0; i < 7; i++) to[i] = i == 2 || i == 3 ? 0 : dev_next(); return (U)(uintptr_t)to; }
static void __thiscall rpt_link_kept(void *link, const U *from) { h6_note<0x4aad80>((U)(uintptr_t)link, from[0], from[1], from[6]), ic_self(0x41c) = ic_p(IC_HANDLES + dev_next() % 6 * 0x10), *arena<uint8_t>(IC_SELF + 0x430) = 0; }
static void __thiscall rpt_shown_for(void *show, U table, U handle, U next, U prev, U owner) { h6_note<0x4aa670>((U)(uintptr_t)show, table, handle, next, prev), dev_note(0x4aa670, owner == (U)(uintptr_t)&table), ((U *)(uintptr_t)prev)[0] = next, ((U *)(uintptr_t)next)[1] = prev; }
static void __thiscall rpt_icon(void *show, U **name) { h6_note<0x4a90a0>((U)(uintptr_t)show), nb_note(0x4a90a0, *name); }
static void rpt_set_up(Rng &r, const IcCase &c) {
    rpt_ride(r, c), rc_noise(r, 0x1d000, 0x1ef00), rpt_same_class(c, {0x13ce5ec, 0x12f4b34, 0x13ce600});
    *arena<U>(0x1c3f0) = 0x1d000;
    for (int k = 0; k < 6; k++) {
        ic_part(k, 0x84) = ic_p(0x1c000), ic_part(k, 0x1c4) = ic_p(0x1cf00 - 0x80), ic_part(k, 0x1c8) = (U)r.range(0, 7);
        arena<uint8_t>(ic_part_at(k))[0x2c] = (uint8_t)r.range(0, 1);
    }
    for (U i = 0; i < 7; i++) ic_keep(r, 0x1ce84 + i * 0x1c, false);
    rpq_table(0x1c008, 0x1c040, {{0, (void *)rpt_place}});
    *arena<U>(0x1c040 + 0x1c0) = r.next();
    ic_self(0x43c) = r.range(0, 4) ? 0 : ic_p(0x1c000);
    ic_hold(r, IC_SELF + 0x41c, r.range(0, 2) != 0), *arena<uint8_t>(IC_SELF + 0x430) = (uint8_t)r.range(0, 1);
    if (*arena<uint8_t>(IC_SELF + 0x430)) ic_self(0x42c) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    ic_keep(r, IC_SELF + 0xec, false);
    *arena<uint8_t>(0x1f80 + 1) = (uint8_t)r.range(0, 3), *arena<U>(0x1c764) = (U)r.range(-1, 2);
    *arena<U>(0x1cd80 + 0xc8) = (U)r.range(0, 4), *arena<U>(0x1cd90 + 0xc8) = (U)r.range(0, 4);
    ic_self(0x35c) = (U)r.range(0, 1) * (U)r.range(1, 5), ic_self(0x368) = (U)r.range(0, 5);
    for (U at : {0x358u, 0x364u}) ic_self(at) = (U)(uintptr_t)rpt_array(0x20);
    *arena<uint8_t>(IC_SELF + 0x440) = (uint8_t)r.range(0, 1);
}
// ---- a line of track: the parts are its pieces, one after another
static const U RPT_LISTS[][3] = {{0x110, 0x30, 0x2c}, {0x14c, 0x20, 0x1c}, {0x124, 0x14, 0x10}, {0x12c, 0x14, 0x10}, {0x13c, 0x20, 0x1c}, {0x144, 0x20, 0x1c}, {0x134, 0x14, 0x10}};
template <U AT> static void __thiscall rpt_resized(U *list, U n) { h6_note<AT>((U)(uintptr_t)list, n), list[1] = n; }
static U __thiscall rpt_boundary(void *self, U kind, U i, U where, U piece) {
    h6_note<0x5d9830>((U)(uintptr_t)self, kind, i, where, piece);
    const U n = ic_self(0x158)++;
    if (n < 0x30) arena<U>(0x1f000 + n * 0x24)[4] = where, arena<U>(0x1f000 + n * 0x24)[5] = piece;
    return n;
}
template <U AT, U FROM> static U __fastcall rpt_given(void *of) { dev_note(AT, h6_v((U)(uintptr_t)of)); return *arena<U>(FROM); }
static U __thiscall rpt_looks(const U *part) { h6_note<0x7000094>((U)(uintptr_t)part); return part[2]; }
static float __fastcall rpt_middle(const U *looks) { dev_note(0xbc78f0, h6_v((U)(uintptr_t)looks)); return rpt_number(); }
static U __thiscall rpt_kind_is(void *kind, U what) { h6_note<0xbb4190>((U)(uintptr_t)kind, what); return (dev_next() & ~0xffu) | *arena<U>(0x1c028); }
static void rpt_line(Rng &r, const IcCase &c) {
    rc_noise(r, 0x1c000, 0x1f800), rpt_same_class(c, {0x12f54e0}), *arena<U>(ALLOC_NEXT) = 0;   // (the tests after this one use it)
    const int n = r.range(1, 6), often = r.range(1, 6);
    const bool is_round = r.range(0, 1);
    for (int k = 0; k < 6; k++) {
        const U at = ic_part_at(k), looks = 0x1c400 + (U)k * 0x80;
        const int next = k + 1 < n ? k + 1 : is_round ? 0 : -1, last = k > 0 ? k - 1 : is_round ? n - 1 : -1;
        rpt_keep(r, at + 0x15c, k < n ? next : -1), rpt_keep(r, at + 0x178, k < n ? last : -1);
        *arena<U>(at + 0x40) = ic_p(0x1c100), *arena<U>(at + 0x48) = ic_p(looks);
        for (U side : {0x1c0u, 0x1c4u}) *arena<float>(at + side) = r.range(0, 2) ? (float)r.range(-900, 900) / 7.0f : 0.0f;
        static const U KINDS[] = {2, 2, 3, 3, 0x1d, 0x5b, 0x5a, 0x5e, 0x5f, 0x60, 1, 0x43};
        *arena<U>(looks + 0x10) = r.range(1, 6) <= often ? KINDS[r.range(0, 11)] : 1;
        U flags = 0;
        for (U flag : {2u, 0x40u, 0x80u, 0x100u, 0x200u, 0x800u, 0x4000u, 0x800000u}) if (r.range(0, 7) < often) flags |= flag;
        *arena<U>(looks + 0x18) = flags | (r.next() & 0x3c), *arena<U>(looks + 0x64) = r.range(0, 1) ? 7 : (U)r.range(0, 9);
    }
    *arena<void *>(0x1c100 + 0x94) = (void *)rpt_looks;
    rpt_keep(r, IC_SELF + 0x54, r.range(0, 5)), rpt_keep(r, IC_SELF + 0x70, r.range(0, 3) ? 0 : r.range(-1, 5));
    *arena<U>(0x1c010) = r.range(0, 19) ? ic_p(ic_part_at(r.range(0, 5) ? 0 : r.range(0, n - 1))) : 0, *arena<U>(0x1c014) = r.range(0, 19) ? ic_p(ic_part_at(r.range(0, 5) ? n - 1 : r.range(0, n - 1))) : 0;
    *arena<U>(0x1c018) = (r.next() & ~0xffu) | (r.range(0, 3) != 0), *arena<U>(0x1c01c) = (r.next() & ~0xffu) | (U)r.range(0, 1), *arena<U>(0x1c028) = (U)r.range(0, 1);
    *arena<U>(0x1c020) = ic_p(0x1c800) - 0x6f4, *arena<U>(0x1c800) = ic_p(0x1c820), *arena<U>(0x1c8e0) = (U)r.range(0, 1) * r.next(), *arena<float>(0x1c834) = (float)r.range(-70, 70) / 9.0f;
    for (U i = 0; i < 7; i++) {
        const U items = 0x1ca00 + i * 0x500, cls = 0x1c900 + i * 0x10;
        *arena<U>(cls + 4) = RPT_LISTS[i][2], ic_self(RPT_LISTS[i][0]) = ic_p(items), ic_self(RPT_LISTS[i][0] + 4) = (U)r.range(0, 5);
        for (U k = 0; k < 26 && (k + 1) * RPT_LISTS[i][1] <= 0x500; k++) *arena<U>(items + k * RPT_LISTS[i][1]) = ic_p(cls);
    }
    rc_noise(r, 0x1f000, 0x1f800);
    ic_self(0x154) = ic_p(0x1f000);
    arena<U>(0x60)[0] = ic_p(0x1c300);
}
// ---- a train's state
static U __thiscall rpt_sound(void *self, U a, U b, U what, U place, const U *at, U one) {
    const U n = (U)(uintptr_t)self;
    h6_note<0x47d160>(n, a, b, what, place, at[0], at[1], at[2], one);
    U *const its = (U *)self;
    for (int i = 0; i < 0x64 / 4; i++) its[i] = dev_next();
    its[3] = ic_p(0x1d000), its[0x18 / 4] = dev_next() % 3 ? dev_next() % 6 : 0, ((uint8_t *)self)[0x11] = dev_next() % 2, its[0x44 / 4] = (U)(uintptr_t)re_text("old");
    return n;
}
static U __thiscall rpt_fader(U *self, U a, U b, U what, U place, const U *at, U one) {
    h6_note<0x47d570>((U)(uintptr_t)self, a, b, what, place, at[0], at[1], at[2], one);
    for (int i = 0; i < 0x2c / 4; i++) self[i] = dev_next();
    self[3] = ic_p(0x1d200), *arena<U>(0x1d20c) = ic_p(0x1d000), *arena<U>(0x1d244) = (U)(uintptr_t)re_text("old");
    return (U)(uintptr_t)self;
}
static U __fastcall rpt_kind_looks(void *) { dev_note(0xbb3e70, 1); return ic_p(0x1c040); }
static U __thiscall rpt_seen_at(void *self, U one) { h6_note<0x569dc0>((U)(uintptr_t)self, one); return dev_next() % 6 ? ic_p(0x1c080) : 0; }
static void rpt_train(Rng &r, const IcCase &c) {
    rc_noise(r, 0x1c000, 0x1d300), rpt_same_class(c, {0x12f50d4, 0x12f5638, 0x12f537c});
    static const U STATES[] = {5, 0xa, 0xd, 0xd, 0xd, 0x12, 0x17, 0x17, 0x17, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x25, 0x31, 0x32, 0x33, 0x2e, 0x2e, 0x2f, 0x37, 0x43, 0x44, 1, 0};
    arena<U>(0x60)[0] = STATES[r.range(0, 28)], ic_self(0x60) = r.range(0, 3) ? (U)r.range(0, 0x44) : r.range(0, 1) ? 0x44 : arena<U>(0x60)[0];
    for (int k = 0; k < 6; k++) {
        ic_part(k, 0) = ic_p(0x1c600), ic_part(k, 0x110) = ic_p(0x1c800), ic_part(k, 0x38c) = r.range(0, 1) ? 0xc : (U)r.range(0, 14);
        ic_part(k, 0x7fc) = r.range(0, 3) ? r.next() | 1 : 0, ic_part(k, 0x7c4) = r.range(0, 3) ? r.next() | 1 : 0;
    }
    *arena<void *>(0x1c600 + 0x34) = (void *)&h6tv<0x7000034, U>, *arena<void *>(0x1c700 + 0x94) = (void *)rpt_looks;
    for (U i = 0; i < 4; i++) *arena<U>(0x1c814 + i * 0x30) = ic_p(0x1ca00 + i * 0x50), *arena<U>(0x1ca40 + i * 0x50) = ic_p(0x1c700), *arena<U>(0x1ca48 + i * 0x50) = ic_p(0x1cc00 + i * 0x20), *arena<U>(0x1cc10 + i * 0x20) = r.range(0, 1) ? 0x43 : (U)r.range(0x42, 0x44);
    ic_self(0xbc) = (U)r.range(0, 3), *arena<U>(0x1c010) = ic_p(0x1c100), *arena<U>(0x1c258) = (U)r.range(-1, 3), *arena<U>(0x1c014) = ic_p(0x1c900), *arena<U>(0x1cc8c) = (U)r.range(11, 12);
    *arena<uint8_t>(0x1c040) = r.range(0, 5) ? 1 : 0x13, *arena<uint8_t>(0x1c140) = (uint8_t)(r.range(0, 5) != 0);
    *(U *)0x12ff65c = r.range(0, 4) ? r.next() | 1 : 0;
    for (U i = 0; i < 6; i++) ((U *)0x12f0168)[i] = (U)r.range(0, 1);
}
// ---- windows
static const U RPT_OWN = 0x1c300;
static U *__thiscall rpt_words(U *ref, U **name, U among, U one) { re_note_bytes(0x410c90, *name), dev_note(0x410c90, among), dev_note(0x410c90, one), ref[0] = dev_next(), ref[2] = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0; return ref; }
static U *__thiscall rpt_picture_by(U *ref, U **name, U among, U one) { re_note_bytes(0x41cab0, *name), dev_note(0x41cab0, among), dev_note(0x41cab0, one), ref[0] = dev_next(); return ref; }
static U __thiscall rpt_there(const U *ref, U a) { dev_note(0xbd1420, ref[0]), dev_note(0xbd1420, a); return (dev_next() & ~0xffu) | ((int)(*arena<U>(0x1c018))-- > 0); }   // (as many as the case has)
template <U AT, class... A> static U __thiscall rpt_made(void *self, A... a) {   // a window that takes some room
    h6_note<AT>((U)(uintptr_t)self, (U)a...);
    float *const its = (float *)self;
    for (int i = 0x1f; i < 0x23; i++) its[i] = rpt_number();
    ((U *)self)[0x25] = dev_next();
    return (U)(uintptr_t)self;
}
static void __thiscall rpt_put(U *self, U how, void *on, const U *area) { h6_note<0x6b1640>((U)(uintptr_t)self, how, (U)(uintptr_t)on, area[0], area[1], area[2], area[3]); if (self) for (int i = 0; i < 4; i++) self[0x1f + i] = area[i]; }
static void __thiscall rpt_fitted(void *self, const U *area) { h6_note<0x6afaf0>((U)(uintptr_t)self, area[0], area[1], area[2], area[3]); }
static void *__cdecl rpt_some_room(U size) {
    for (U may : {0xd8u, 0x20u, 0x130u, 0x138u}) if (size == may && dev_next() % 5 == 0) return dev_note(0xbcdfc0, size), nullptr;
    return re_alloc(size);
}
static U __thiscall rpt_named_window(void *self, U maker, U **name) {   // (what it begins with: a place of some size)
    h6_note<0x6af7e0>((U)(uintptr_t)self, maker);
    if (!name) return (U)(uintptr_t)self;
    nb_note(0x6af7e0, *name);
    for (int i = 0; i < 4; i++) ((float *)self)[0x1f + i] = rpt_number();
    return (U)(uintptr_t)self;
}
static void rpt_window(Rng &r, U own, int name_at) {   // the class, its own, and the name asked for
    U *const a = arena<U>(0x60);
    a[name_at - 1] = r.range(0, 1) ? ic_p(RPT_OWN + 0x40) : 0, a[name_at] = r.range(0, 2) ? ic_p(RPT_OWN + 0x80) : 0;
    *arena<uint8_t>(RPT_OWN + 0x44) = (uint8_t)r.range(0, 1), *(U *)(uintptr_t)own = ic_p(RPT_OWN), *arena<uint8_t>(RPT_OWN + 4) = (uint8_t)r.range(0, 1);
    *arena<U>(RPT_OWN + 8) = r.range(0, 3) ? ic_p(RPT_OWN + 0x20) : 0, memcpy(arena<char>(RPT_OWN + 0x20), "Window", 7);
    *arena<U>(RPT_OWN + 0x80) = ic_p(RPT_OWN + 0xc0), re_text_at(r, RPT_OWN + 0xc0, r.range(0, 1) ? "Asked" : "");
}
static void __fastcall rpt_found_out(U *what) { dev_note(0x80a7f0, 1), *what = *arena<U>(0x1c010), *(uint8_t *)0x130ac24 = *arena<uint8_t>(0x1c014); }
static void __thiscall rpt_rows(U *list, U count) {
    h6_note<0xa591e0>((U)(uintptr_t)list, count), list[0] = ic_p(0x1d000);
    for (U i = 0; i < count && i < 0x60; i++) *arena<U>(0x1d040 + i * 0x44) = ic_p(0x1c100), ++*arena<U>(0x1c100);
}
static const float *__thiscall rpt_across(void *self, float *to, U wide, U high) { h6_note<0xa45310>((U)(uintptr_t)self, wide, high), to[0] = rpt_number(), to[1] = rpt_number(); return to; }
static U __fastcall rpt_is_file(U **path) { re_note_bytes(0xbe45e0, *path); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static void __thiscall rpt_chosen(void *self, U which, U about, U *file) { h6_note<0xa58b60>((U)(uintptr_t)self, which, about), nb_note(0xa58b60, file), --file[0]; }
static void rpt_tutorials(Rng &r) {
    rc_noise(r, 0x1c000, 0x1d000), rc_noise(r, 0x1d000, 0x1ea00), re_text_at(r, 0x1c100, "was"), *arena<U>(0x1c100) = (U)r.range(1, 2);
    ic_self(0x188) = (U)(r.range(0, 2) ? -1 : r.range(-2, 12)), *arena<U>(0x1c010) = (r.next() & ~3u) | (U)r.range(0, 3), *arena<uint8_t>(0x1c014) = (uint8_t)r.range(0, 1), *arena<U>(0x1c018) = (U)(r.range(0, 1) ? r.range(6, 9) : r.range(0, 5));
    *(U *)0x130ac28 = *arena<U>(0x1c010), *(uint8_t *)0x130ac24 = (uint8_t)r.range(0, 1);
}
static const char *__fastcall rpt_special_name(U kind) { dev_note(0xbc4240, kind); return re_one_of(RE_WORDS); }
static void rpt_special(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c400);
    U *const a = arena<U>(0x60);
    a[0] = (U)(r.range(0, 2) ? r.range(0x10, 0x30) : r.range(0, 0x84)), a[1] = (U)r.range(0, 3), a[3] = r.range(0, 1) ? ic_p(0x1c000) : 0;
    rpt_window(r, 0x12f5418, 5);
    U *const symbol = arena<U>(0x1c200);
    symbol[0] = (U)r.range(1, 2), symbol[1] = 6, symbol[2] = 8, symbol[3] = ic_p(0x1c210), memcpy(arena<char>(0x1c210), "Banked", 7), ic_self(0x124) = ic_p(0x1c200);
}
static U **__thiscall rpt_staff_text(void *self, U **to) { h6_note<0x7ea780>((U)(uintptr_t)self), *to = re_text(dev_next() % 2 ? "Of %ME%" : "Of all"); return to; }
static U __thiscall rpt_has_job(void *self, U which) { h6_note<0x7000028>((U)(uintptr_t)self, which); return dev_next() % 3; }
static const float *__thiscall rpt_size(void *self, float *) { h6_note<0x7000020>((U)(uintptr_t)self); float *const to = arena<float>(0x1c020); to[0] = rpt_number(), to[1] = rpt_number(); return to; }
template <U AT> static U __thiscall rpt_sized_part(void *self, U a, U b, U c, U d) { rpt_made<AT>(self, a, b, c, d), *(U *)self = ic_p(0x1c240); return (U)(uintptr_t)self; }
static void rpt_staff(Rng &r, const IcCase &c) {
    rc_noise(r, 0x1c000, 0x1c800), rpt_same_class(c, {0x1306520, 0x130ab8c, 0x12f4c64, 0x1306c7c});
    U *const a = arena<U>(0x60);
    rpt_window(r, 0x130a8a8, 1);
    // one of the staff: a class of its own, with each of the parts or not
    const U which = *(U *)(uintptr_t)c.id, staff = 0x1c800;
    a[2] = ic_p(staff), *arena<U>(staff) = ic_p(0x1c600), *arena<uint8_t>(staff + 0x120) = (uint8_t)r.range(2, 13);
    rpq_table(staff, 0x1c600, {{4, (void *)ic_class}, {0x28, (void *)rpt_has_job}, {0x14c, (void *)&h6tv<0x700014c, U, U>}});
    *arena<U>(staff + 4) = r.range(0, 7) ? ic_p(0x1c500) : 0, *arena<U>(0x1c514) = ic_p(0x1c540), *arena<U>(0x1c518) = 3;
    static const U IDS[] = {0x1306520, 0x130ab8c, 0x12f4c64, 0x1306c7c};
    for (U i = 0; i < 4; i++) *(U *)(uintptr_t)IDS[i] = i == 2 ? which : (U)r.range(0, 3);   // (3: past the last)
    for (U i = 0; i < 3; i++) *arena<U>(0x1c540 + i * 4) = r.range(0, 3) ? ic_p(0x1c560 + i * 0x20) : 0, *arena<U>(0x1c570 + i * 0x20) = i * 8;
    for (U i = 0; i < 3; i++) ic_hold(r, staff + i * 8 + 0x518, r.range(0, 2) == 0);
    *arena<void *>(0x1c260) = (void *)rpt_size;
    *(U *)0x1103b9c = (U)r.range(0, 1);
}
#else
    {
        const auto texts = [](RprStubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        const std::pair<uint32_t, void *> gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, full_name = {0x6a39d0, (void *)rpq_full_name}, own_name = {0x41c740, (void *)rpr_own_name}, said = {0xbd14e0, (void *)rpq_said},
            both = {0x468450, (void *)rps_both_said}, picture = {0x41cb90, (void *)rpt_picture}, picture_by = {0x41cab0, (void *)rpt_picture_by}, put = {0x6b1640, (void *)rpt_put}, window = {0x6af7e0, (void *)rpt_named_window},
            kind = {0xbeca40, (void *)nt_kind}, known = {0xbecc10, (void *)&h6tv<0xbecc10, U>}, kind_gone = {0xbec5e0, (void *)nt_kind_gone};
        const RprStubs flat = texts({IC_T(869950, U, U), {0x4b1d60, (void *)&rpq_yes<0x4b1d60, U, U>}, IC_T(4b0190, U, U), IC_T(4b0a20), IC_T(860540, U), {0x552200, (void *)rpt_watched}, {0x54bc30, (void *)rpt_watch_made}, {0x40f730, (void *)nt_plain_gone},
            {0x805700, (void *)nt_handle}, IC_T(4d2800, U, U), IC_T(4b0760), IC_T(4a91e0, U, U), IC_T(4affc0, U), IC_T(4b00a0, U), IC_T(4ab8d0, U), IC_T(4afef0, U), {0xbb5120, (void *)rpt_ride_kind}, {0x52f860, (void *)rpt_least},
            IC_T(4b2510, U, U), IC_T(4afa30, U, U), {0x4a9430, (void *)&nc_few<0x4a9430>}, IC_T(4ace60, U), IC_T(4b1ec0, U)});
        static std::vector<NcCase> cases;
        cases = {
            {{0x4b3920, 0x130bbec, false, 2, {ic_kept(0x3b0)}, flat, {}, [](Rng &r) { rpt_ride(r, cases[0].c); }, 'v'}, 't', {0x130b5c8, 0x12f523c}},
            {{0x4b2f50, 0x130bbec, false, 2, {ic_kept(0x3b0)}, flat, {}, [](Rng &r) { rpt_ride(r, cases[1].c); }, 'v'}, 't', {0x130b5c8, 0x12f523c}},
            {{0x4b0bd0, 0x130bbec, false, 0, {ic_kept(0x3b0)}, texts({{0xbb5130, (void *)&rpr_one<0xbb5130>}, {0xbb3e70, (void *)&ic_single<0xbb3e70>}, IC_T(4a6d20), {0xaf2840, (void *)&nc_same<0xaf2840, U, U, U, U>}, {0x4ad7c0, (void *)rpt_link_made}, {0x4aad80, (void *)rpt_link_kept},
                {0x40f730, (void *)rpt_link_gone}, IC_T(800860), {0x805700, (void *)nt_handle}, {0x4aa670, (void *)rpt_shown_for}, {0x4a90a0, (void *)rpt_icon}, {0x8609a0, (void *)&rpt_float<0x8609a0, U>}, IC_T(af3580, U), IC_T(af39b0, U, U, U), {0x4a8df0, (void *)&rpt_sized<0x4a8df0, 4>},
                {0x417c20, (void *)&rpt_sized<0x417c20, 4>}, {0x423de0, (void *)&rpt_sized<0x423de0, 4>}, {0x4aa090, (void *)&rpt_sized<0x4aa090, 0x20>}, IC_T(865500), IC_T(4afef0, U), IC_T(869890, U, U), {0xbb5120, (void *)rpt_ride_kind}, IC_T(868000, U), IC_T(860530, U)}),
                {}, [](Rng &r) { rpt_set_up(r, cases[2].c); }, 'v'}, 't', {0x130b5c8, 0x12f523c, 0x13ce5ec, 0x12f4b34, 0x13ce600}},
            {{0x5e2b20, 0x12f5608, false, 1, {}, {{0x5d77a0, (void *)&rpt_resized<0x5d77a0>}, {0x59af60, (void *)&rpt_given<0x59af60, 0x1c018>}, {0x5d97a0, (void *)&rpt_given<0x5d97a0, 0x1c01c>}, {0x5d4fd0, (void *)&rpt_given<0x5d4fd0, 0x1c010>}, {0x5d5030, (void *)&rpt_given<0x5d5030, 0x1c014>},
                {0x59acc0, (void *)&rpt_given<0x59acc0, 0x1c020>}, {0x5bd8a0, (void *)&rpt_float<0x5bd8a0, U>}, {0x5bd8e0, (void *)&rpt_float<0x5bd8e0, U>}, {0xbc78f0, (void *)rpt_middle}, {0x5d9830, (void *)rpt_boundary}, {0x5d7260, (void *)&rpt_resized<0x5d7260>}, {0x5d7630, (void *)&rpt_resized<0x5d7630>},
                {0x5d42a0, (void *)&rpt_resized<0x5d42a0>}, {0x5d43c0, (void *)&rpt_resized<0x5d43c0>}, {0x5d73d0, (void *)&rpt_resized<0x5d73d0>}, {0x5d7530, (void *)&rpt_resized<0x5d7530>}, {0x5d44e0, (void *)&rpt_resized<0x5d44e0>}, {0xbb4190, (void *)rpt_kind_is}, {0x5bdb30, (void *)&rpq_yes<0x5bdb30>}, IC_T(5e15a0, U)},
                {}, [](Rng &r) { rpt_line(r, cases[3].c); }, 'v'}, 't', {0x12f54e0}},
            {{0x572c50, 0x12f5544, false, 1, {ic_kept(0x48), ic_kept(0xdc), ic_kept(0x240), ic_keeps(0xc0, 0xc4, 0x1c, 4)}, texts({{0x564420, (void *)&rpt_given<0x564420, 0x1c010>}, IC_T(5da9f0, U, U), {0x5d49d0, (void *)&nc_few<0x5d49d0>}, IC_T(5d4870), IC_T(59b030), IC_T(56bd20, U), {0x560f80, (void *)&rpt_given<0x560f80, 0x1c014>},
                IC_T(5da910, U, U), IC_T(50edb0), IC_T(5cbe70, U), IC_T(bb4280), {0xbb3e70, (void *)rpt_kind_looks}, {0x569dc0, (void *)rpt_seen_at}, {0x47d160, (void *)rpt_sound}, {0x47d570, (void *)rpt_fader}, IC_T(ce4770, U), IC_T(5a18b0, U), IC_T(525a50, U), IC_T(525fc0)}),
                {}, [](Rng &r) { rpt_train(r, cases[4].c); }, 'v'}, 't', {0x12f50d4, 0x12f5638, 0x12f537c, 0x12ff65c, 0x12f0168, 0x12f016c, 0x12f0170, 0x12f0174, 0x12f0178, 0x12f017c}},
            {{0xa59430, 0x13427a0, true, 0, {}, texts({{0xbd0520, (void *)rpr_no_bytes}, {0x80a7f0, (void *)rpt_found_out}, {0x454800, (void *)&ic_single<0x454800>}, {0x410c90, (void *)rpt_words}, {0xbd1420, (void *)rpt_there}, gone, said, {0xa591e0, (void *)rpt_rows}, {0x67be80, (void *)&rpt_made<0x67be80, U, U, U, U>}, picture_by, {0xa47190, (void *)&h6tv<0xa47190, U, U, U, U, U, U>},
                {0x6ab4e0, (void *)&rpt_made<0x6ab4e0, U, U, U, U>}, {0xa45310, (void *)rpt_across}, put, {0xbe45e0, (void *)rpt_is_file}, IC_T(67a8c0, U), {0xa58b60, (void *)rpt_chosen}, IC_T(a58ce0, U)}), {}, rpt_tutorials, 'v'}, 't', {0x130ac24, 0x130ac28}},
            {{0x5896e0, 0x13427a0, true, 6, {}, texts({own_name, window, IC_T(6af6c0, U), full_name, {0x67be80, (void *)&rpt_made<0x67be80, U, U, U, U>}, {0xbd9ad0, (void *)rpl_no_source}, picture, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, IC_T(6af710, U, U), {0x6ab2a0, (void *)&nc_same<0x6ab2a0, U, U, U>}, kind, known, kind_gone,
                IC_T(6b0230, U, U), {0xbc4240, (void *)rpt_special_name}, picture_by, said, gone, {0xbd1420, (void *)&rpq_yes<0xbd1420, U>}, both, IC_T(6b1330, U, U), IC_T(5eaa90, U), IC_T(589180)}), {}, rpt_special, 'w'}, 't', {0x12f5418}},
            {{0x7ed210, 0x13427a0, true, 3, {}, texts({{0xbcdfc0, (void *)rpt_some_room}, own_name, window, IC_T(7fade0, U, U), IC_T(cd2b30, U), IC_T(6af6c0, U), IC_T(756bc0, U), kind, known, kind_gone, full_name, {0x6846f0, (void *)&rpt_made<0x6846f0, U, U, U, U>}, {0x7c8700, (void *)&rpg_says<0x7c8700>}, put, {0x6af710, (void *)&nc_same<0x6af710, U, U>},
                {0x7ece90, (void *)&rpt_made<0x7ece90, U, U, U, U>}, {0x67be80, (void *)&rpt_made<0x67be80, U, U, U, U>}, {0x4040f0, (void *)rpr_free_word}, said, gone, IC_T(67b800, U, U), {0x67b710, (void *)&h6tv<0x67b710, U, U, U, U, U, U, U>}, {0x6ab2a0, (void *)&rpt_made<0x6ab2a0, U, U, U>}, IC_T(4c0850), IC_T(41bea0, U),
                {0x7e3cf0, (void *)&rpt_made<0x7e3cf0, U, U, U, U>}, {0x7e36e0, (void *)&rpt_made<0x7e36e0, U, U, U, U>}, {0x69a280, (void *)&rpt_made<0x69a280, U, U, U, U>}, {0x7ea7a0, (void *)&rpt_made<0x7ea7a0, U, U, U>}, {0x6a2620, (void *)&rpt_made<0x6a2620, U, U, U, U>}, IC_T(6a9e50, U, U), {0x7e2e60, (void *)&rpt_sized_part<0x7e2e60>},
                {0x7ef5e0, (void *)&rpt_made<0x7ef5e0, U, U, U, U>}, IC_T(67a8a0, U), {0x6afaf0, (void *)rpt_fitted}, {0x7ea780, (void *)rpt_staff_text}, IC_T(6ad0b0, U)}), {}, [](Rng &r) { rpt_staff(r, cases[7].c); }, 'w'}, 't', {0x130a8a8, 0x1306520, 0x130ab8c, 0x12f4c64, 0x1306c7c, 0x1103b9c}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : got;
            }};
            t1.iterations = 5000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
