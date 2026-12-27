// Fifteen functions: where one stands on a pool's tile, exit arrows, marks on a card, passengers, drops of water, likings, nozzles, a picture
// looked at closely, the nearest mender, how a park is liked, a free place, gulls, a pool's level, spray, things strewn about (forever/src/rewrite/repeats_zzzzzzj.cpp).
#if EQUIV_PART == 1
// a tile of a pool
static U __fastcall marjoram_quarter(U side, U by) { static const U SIDES[] = {1, 2, 4, 8, 3}; return h6_note<0x8438e0>(side, by), SIDES[dev_next() % 5]; }
static void marjoram_tile(Rng &r) {
    static const U LINKS[] = {0x32, 3, 4, 0x3b, 0x3c, 0xd, 0x2d, 0x1d};
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, r.range(0, 1) ? 10 : 4), ic_self(0x118) = r.range(0, 4) ? LINKS[r.range(0, 7)] | (U)r.range(0, 3) << 6 : r.next(), ic_self(0x120) = (U)r.range(0, 10), ic_self(0x124) = (U)r.range(0, 9), ic_self(0x130) = 1u << r.range(0, 3), ic_self(0x134) = (U)r.range(-5, 20);
    *arena<U>(0x140c0) = ic_p(0x14100), au_floats(r, 0x142bc, 0x142c8, 3);
}
// an exit's arrow
static float *__thiscall marjoram_pose(U self, float *to, U which, U how) {
    h6_note<0x82ddb0>(self, which, how);
    for (U k = 0; k < 16; k++) to[k] = rpx_float();
    if (dev_next() % 5 == 0) to[5] = to[6] = 0;
    return to;
}
static void marjoram_arrow(Rng &r) {
    strewn_args(r, 3), nt_handles(), samphire_part<0x130b5c8, 0x15000>(r, 0, 0, IC_SELF + 0x1b8, 0), arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(0x15000) : r.range(0, 1) ? ic_p(0x15400) : 0, arena<U>(0x60)[1] = (U)r.range(0, 2), ic_self(0x1cc) = (U)r.range(0, 2);
    rpv_global(0x10ff9c4) = ic_p(0x14400), rpv_global(0x10f0d38) = r.next(), au_floats(r, IC_SELF + 0x1d0, IC_SELF + 0x1dc, 90), au_floats(r, IC_SELF + 0x1e0, IC_SELF + 0x1ec, 1);
}
// marks on a card
static void marjoram_card(Rng &r) { strewn_args(r, 2), sweetflag_window(r, IC_SELF), sweetflag_window(r, 0x14000), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(0, 3), ic_self(0x168) = (U)r.range(0, 4); }
// passengers
static void marjoram_passengers(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x1406c) = (U)r.range(-5, 40), ic_self(0x70) = ic_p(0x14200), samphire_part<0x130b540, 0x15000>(r, 0, 0, 0x14400, 0, true);
}
// drops of water: sheets of their own, as large as the game asks for
static U marjoram_noise[0x40000], marjoram_clear[0x10000], marjoram_picture[0x10000];
static void *__cdecl marjoram_sheet(U size) { return dev_note(0xbcdfd0, size), size == 0x100000 ? marjoram_noise : marjoram_clear; }
static U __fastcall marjoram_noisy(U *to, U wide, U a, U b, U each, U left, U right, U c, U d, U e, U f) {
    h6_note<0x962c90>((U)(to == marjoram_noise), wide, a, b, each, left, right), dev_note(0x962c90, c), dev_note(0x962c90, d), dev_note(0x962c90, e), dev_note(0x962c90, f);
    U its = dev_next() | 1;
    for (U z = 0; z < 0x200; z++)
        for (U x = left; x < right && x < 0x200; x++) its = its * 1664525 + 1013904223, to[z * 0x200 + x] = its ^ its >> 13;
    return dev_next();
}
static U __thiscall marjoram_locked(U self, U *held, U a, U b, U c) { return h6_note<7003425>(self, a, b, c), held[0] = 0x400, held[1] = (U)(uintptr_t)marjoram_picture, (U)(uintptr_t)held; }
static U __fastcall marjoram_filed(const U *its, U side, const char *name) {
    U sum = 0;
    for (U k = 0; k < 0x10000; k++) sum = sum * 31 + its[k];
    dev_note(0x95f3d0, side), dev_note(0x95f3d0, sum), dev_note(0x95f3d0, its == marjoram_picture);
    for (U k = 0; k < 8 && name[k]; k++) dev_note(0x95f3d0, (U)name[k]);
    return dev_next();
}
static void marjoram_drops(Rng &r) { strewn_args(r, 0), rpq_table(0x14000, swift_table(0), {{0x18, (void *)marjoram_locked}, AUV(0x1c, 7003426, AuAny, AuW), AUV(0x20, 7003427, AuAny, AuW, AuW)}); }
// likings
static void marjoram_likes(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(0, 5) % 3;
    for (U k : {IC_SELF + 0x40c, IC_SELF + 0x410}) *arena<float>(k) = r.range(0, 5) ? tarragon_float(r, 1) : 0;
    *arena<float>(IC_SELF + 0x43c) = tarragon_float(r, 4), *arena<float>(IC_SELF + 0x438) = *arena<float>(IC_SELF + 0x43c) + 0.5f + tarragon_float(r, 6), ic_self(0x440) = (U)r.range(-1, 4), apt_byte(r, 0x1424c, 5), *arena<float>(0x14234) = tarragon_float(r, 11), *arena<float>(0x14238) = tarragon_float(r, 11);
}
// nozzles
static U __thiscall marjoram_named(U self, U **text) { return h6_note<7003428>(self), nb_note(7003428, *text), dev_next() % 64; }
static float *__thiscall marjoram_bone(U self, float *to, U which) {
    h6_note<7003429>(self, which);
    for (U k = 0; k < 16; k++) to[k] = rpx_float();
    if (dev_next() % 8 == 0) to[12] = *arena<float>(0x14120);
    if (dev_next() % 8 == 0) to[14] = *arena<float>(0x14128);
    return to;
}
static void marjoram_nozzles(Rng &r) {
    strewn_args(r, 0), au_floats(r, 0x14120, 0x1412c, 90), *arena<U>(0x14084) = ic_p(0x14200), rpq_table(0x14208, swift_table(0), {{0, (void *)marjoram_named}, {8, (void *)marjoram_bone}}), ic_self(0x64) = ic_p(0x14440);
    *(float *)(uintptr_t)0x130b4e8 = r.range(0, 4) ? 0.0f : 1.0f, *(float *)(uintptr_t)0x130b4fc = 0.5f + tarragon_float(r, 20);
}
// a picture looked at closely
static void marjoram_close(Rng &r) { strewn_args(r, 0), sweetflag_window(r, IC_SELF), ic_self(0xe4) = aspen_or_none(r, 0x14000), au_floats(r, IC_SELF + 0xe8, IC_SELF + 0xf0, 200), *arena<float>(IC_SELF + 0xf0) = r.real(-50, 300), *arena<float>(IC_SELF + 0xf4) = r.real(-50, 300), *arena<float>(IC_SELF + 0xf8) = tarragon_float(r, 1); }
// the nearest mender
static U __thiscall marjoram_cell(U self, float x, float z, uint8_t *a, uint8_t *b) {   // (what is less than the middle is mostly at the start)
    const auto one = [](float v, float middle) { const U any = dev_next(); return (uint8_t)(v < middle ? any % 90 : v > middle ? 160 + any % 90 : any); };
    return h6_note<0x8bcc90>(self), dev_note(0x8bcc90, *(U *)&x), dev_note(0x8bcc90, *(U *)&z), *a = one(x, *arena<float>(0x14100)), *b = one(z, *arena<float>(0x14108)), dev_next();
}
static void __thiscall marjoram_ways(U *way) { dev_note(0x7e50e0, 1); for (U k = 0; k < 3; k++) way[k] = k; }
static U __thiscall marjoram_way(U self, const U *ends, U *way, U a, U b, U c) {
    const U mask = (ends[2] & 0xff) == 2 ? 0xffff : ~0u;
    h6_note<0x7e8ca0>(self, a, b, c), dev_note(0x7e8ca0, ends[0] & mask), dev_note(0x7e8ca0, ends[1]), dev_note(0x7e8ca0, ends[2] & 0xffffff), dev_note(0x7e8ca0, ends[3] & 0xffff);
    for (U k = 0; k < 3; k++) way[k] = dev_next();
    return way[1] = (dev_next() % 6) << 16 | 0x1234, BasilMostly::out(0);
}
static void marjoram_menders(Rng &r) {
    strewn_args(r, 5), betony_grid(r, 1), arena<U>(0x60)[0] = ic_p(0x14100), arena<float>(0x60)[2] = 1 + tarragon_float(r, 40), arena<float>(0x60)[3] = r.range(0, 1) ? tarragon_float(r, 4) : -tarragon_float(r, 1), arena<U>(0x60)[4] = r.range(0, 1) ? ic_p(0x14900) : 0, au_floats(r, 0x14100, 0x1410c, 90), au_floats(r, 0x14f20, 0x14f2c, 90);
    const U first = (U)r.range(0, 2);
    rpv_global(0x130b420) = ic_p(0x14000), rpv_global(0x130b438) = first, rpv_global(0x130b43c) = first + (U)r.range(0, 5), rpv_global(0x130b430) = r.next(), rpv_global(0x130b424) = rpv_global(0x130b430) + (r.range(0, 9) ? 4 : 0), rpv_global(0x130625c) = aspen_or_none(r, 0x14a80), rpv_global(0x1309e20) = aspen_or_none(r, 0x14a00);
    for (U k = 0; k < 8; k++) *arena<U>(0x14000 + k * 4) = r.range(0, 7) ? ic_p(0x14200 + k * 0x80) : 0, *arena<U>(0x1425c + k * 0x80) = r.range(0, 5) ? 0 : r.next(), *arena<float>(0x14260 + k * 0x80) = 4, *arena<float>(0x14264 + k * 0x80) = r.range(0, 3) ? tarragon_float(r, 5) : 0;
    apt_set(0x14d88, (uint8_t)r.range(0, 255)), apt_set(0x14d89, (uint8_t)r.range(0, 255));
}
// how a park is liked
static float __stdcall marjoram_part(U a, U b, U c, U d) { return h6_note<0xa88680>(a, b, c, d), rpx_float(); }
static void marjoram_park(Rng &r) {
    strewn_args(r, 0), nt_handles(), ic_self(0x2c) = (U)r.range(0, 60), ic_self(0x90) = ic_p(0x14000), ic_self(0x94) = (U)r.range(0, 3), samphire_part<0x12f51b4, 0x15000>(r, 0, 0, 0x14000, 0), rpq_table(0x151ac, swift_table(1), {AUV(0, 7003430, BasilSo, AuW), AUV(0x18, 7003431, AuFloat, AuW)});
    for (U k = 1; k < 3; k++) tarragon_ref(r, 0x14000 + k * 0x14, k, r.range(0, 4) ? 0x15000 : 0);
}
// a free place
static void marjoram_free(Rng &r) { strewn_args(r, 0), betony_grid(r, 1), rpv_global(0x12f018c) = r.next(), au_floats(r, IC_SELF + 0x50, IC_SELF + 0x90, 1); }
// gulls
static U __thiscall marjoram_heights(U self, U x, U z, float *low, float *high) { return h6_note<0x492cd0>(self, x, z), *low = rpx_float(), *high = *low + (float)(dev_next() % 300) - 9, dev_next(); }
static void marjoram_flock(Rng &r) {
    strewn_args(r, 4), nt_handles(), betony_grid(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 1), arena<U>(0x60)[1] = (U)r.range(0, 3), arena<U>(0x60)[2] = (U)r.range(0, 3), rpv_global(0x12f468c) = aspen_or_none(r, 0x14000);
    *arena<U>(0x14008) = 4, *arena<U>(0x14010) = ic_p(0x14100), *arena<U>(0x14020) = ic_p(0x14200), *arena<U>(0x14028) = ic_p(0x14300);
    for (U k = 0; k < 16; k++) *arena<uint16_t>(0x14100 + k * 2) = (uint16_t)r.next(), *arena<float>(0x14200 + k * 4) = r.real(-9, 9), *arena<float>(0x14300 + k * 4) = r.real(-9, 200);
}
// a pool's level
static U __thiscall marjoram_finder(U *self, U x, U z, U high) { return h6_note<0x93d340>(x & 0xff, z & 0xff, high), self[0] = 0xf9cd28, ((uint8_t *)self)[0x132] = 0, (U)(uintptr_t)self; }
static U __thiscall marjoram_stands(U self, U x, U z, uint8_t *finder) { return h6_note<0x48c620>(self, x, z, *(U *)finder), finder[0x132] = dev_next() % 16 == 0, dev_next(); }
static U __thiscall marjoram_who(U self, U x, U z, uint8_t *part) { return h6_note<0x7bb530>(self, x, z, *(U *)(part - 0x28)), part[0x10a] = dev_next() % 16 == 0, dev_next(); }
static U __thiscall marjoram_herd(U self, U x, U z, U *asked) { return h6_note<0xb758e0>(self, x, z, asked[0], asked[0x41], asked[0x42] & 0xff, asked[0x43]), *(uint8_t *)(asked + 0x42) = dev_next() % 16 == 0, dev_next(); }
static void marjoram_level(Rng &r) {
    strewn_args(r, 4), *(float *)(uintptr_t)0x1106d08 = 0.5f + tarragon_float(r, 2), arena<float>(0x60)[1] = r.real(-9, 20), arena<U>(0x60)[2] = ic_p(0x14f00), rpv_global(0x12f4634) = aspen_or_none(r, 0x14e00), rpv_global(0x1306cd0) = aspen_or_none(r, 0x14e40), rpv_global(0x13ceee8) = r.next();
    apt_set(IC_SELF + 0x58, (uint8_t)r.range(0, 3)), apt_set(IC_SELF + 0x59, (uint8_t)r.range(0, 3)), ic_self(0x5c) = ic_p(0x14200), ic_self(0x64) = ic_p(0x14600), ic_self(0x74) = r.next(), ic_self(0x68) = ic_self(0x74) + (r.range(0, 1) ? 4 : 0), ic_self(0x7c) = (U)r.range(0, 1), ic_self(0x80) = ic_self(0x7c) + (U)r.range(0, 3);
    for (U k = 0; k < 18; k++) *arena<U>(0x14204 + k * 0x18) = r.range(0, 3) ? 0 : ic_p(0x14800), *arena<U>(0x1420c + k * 0x18) = r.range(0, 2) ? ic_self(0x60) : r.next(), *arena<U>(0x14210 + k * 0x18) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<U>(0x14600 + k * 4) = r.range(0, 3) ? ic_p(0x14700 + k * 0x40) : 0, *arena<U>(0x14738 + k * 0x40) = r.range(0, 2) ? 0 : r.next();
}
// spray
static U __thiscall marjoram_grown(U *self, U many) { return h6_note<0x417c20>((U)(uintptr_t)self, many), self[1] = many, dev_next(); }
static void marjoram_spray(Rng &r) {
    strewn_args(r, 0), rpv_global(0x133a174) = ic_p(0x14000), *arena<U>(0x14310) = (U)(r.range(0, 5) ? r.range(2, 5) : 1), rpv_global(0x133a380) = r.next(), ic_self(0x40) = (r.next() & ~0x80u) | (r.range(0, 9) ? 0x80 : 0), *arena<float>(IC_SELF + 0x104) = r.real(-9, 9), ic_self(0x11c) = r.range(0, 9) || *arena<U>(0x14310) != 1 ? ic_p(0x14400) : 0, ic_self(0x120) = (U)r.range(0, 3), ic_self(0x14c) = ic_p(0x14500), ic_self(0x154) = (U)r.range(3, 9), ic_self(0x158) = (U)r.range(1, 5), *arena<float>(IC_SELF + 0x320) = tarragon_float(r, 32);
    for (U k = 0; k < 10; k++) *arena<U>(0x14500 + k * 0x18) = ic_p(0x14700 + k * 0x50);
    au_floats(r, 0x14700, 0x14a20, 90);
}
// things strewn about
static float __thiscall marjoram_ground(U self, U x, U z, float *up) { h6_note<0x8f6760>(self, x, z, ((U *)up)[3]); for (U k = 0; k < 3; k++) up[k] = (float)(dev_next() % 1000) / 1000; if (dev_next() % 4) up[1] = 0.95f; return rpx_float(); }
static U __thiscall marjoram_small(U *one) {   // with two references that are in lists of their own
    h6_note<0x8da110>((U)(uintptr_t)one);
    for (U k : {4u, 10u}) {
        U *const node = (U *)dev_take(0x10), *const link = one + k + 2;
        one[k] = ic_p(swift_table(2)), one[k + 1] = ic_p(0x1c000), link[0] = link[1] = (U)(uintptr_t)node, node[0] = node[1] = (U)(uintptr_t)link;
    }
    return (U)(uintptr_t)one;
}
static void marjoram_strewn(Rng &r) {
    strewn_args(r, 6), nt_handles(), rpq_table(0x14700, swift_table(2), {AUV(0, 7003432, AuAny, AuW)}), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x1409c) = ic_p(0x14200), apt_set(0x14207, (uint8_t)(r.next() & (r.range(0, 9) ? 0xfe : 0xff))), *arena<U>(0x14250) = (U)r.range(0, 3), *arena<U>(0x14254) = ic_p(0x14300), au_floats(r, 0x14120, 0x1412c, 50), rpv_global(0x133a270) = aspen_or_none(r, 0x14600);
    const float x = *arena<float>(0x14120), z = *arena<float>(0x14128);
    arena<float>(0x60)[1] = x - tarragon_float(r, 4), arena<float>(0x60)[2] = z - tarragon_float(r, 4), arena<float>(0x60)[3] = x + 1 + tarragon_float(r, 4), arena<float>(0x60)[4] = z + 1 + tarragon_float(r, 4);
    ic_self(4) = (U)r.range(1, 8), ic_self(0) = (U)r.range(0, (int)ic_self(4)), ic_self(8) = ic_p(0x14800), apt_byte(r, IC_SELF + 0x14, 1), apt_set(IC_SELF + 0x15, (uint8_t)r.range(0, 1));
}
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_two = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; };
        const auto given_three = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; };
        const auto answers_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); };
        const auto row_of = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U))fn)(a[0], a[1], a[2]); };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); };
        const auto answers_three = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto says_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; };
        const auto says_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; };
        const auto writes = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(BRIGHT_OUT)); };
        const auto writes_of = [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(BRIGHT_OUT), *arena<U>(0x60)); };
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)broom_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                                      handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW), no_handle = {0x805750, (void *)ra_no_handle}, is_there = {0xbd1420, (void *)glad_there}, chance = {0x475180, (void *)rpu_chance}, any = AUC(4751e0, AuUpTo<0x8000>), money = {0x6be770, (void *)quick_money}, same = {0xbce970, (void *)due_compared},
                                      room = {0xbcffe0, (void *)nb_room}, along = {0xbedac0, (void *)bright_along}, turned = {0xbeddc0, (void *)&dawn_turned<0xbeddc0>}, listens = AU(cd2b30, AuAny, AuW, AuW), found = {0x403f30, (void *)&bright_ref<0x403f30>}, unlistened = AU(cd2b50, AuAny, AuW), number = {0xcd23d0, (void *)&re_number<0xcd23d0>},
                                      lookup = {0xbdf160, (void *)&h6_lookup<0xbdf160>}, empty = {0xbd05b0, (void *)&rh_writes<0xbd05b0>}, column = {0xc661d0, (void *)quick_column}, side_kept = {0x8156c0, (void *)&auc_assigned<0x8156c0>}, side_of = {0x815910, (void *)&bright_given<0x815910>}, paths = AUC(40a010, AuAny), loads = {0x803d30, (void *)calm_loads}, row = AU(c69f00, AuAny, AuW, AuW);
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}}, makers = {{0xbeca40, (void *)makers_event}, {0xbecc10, (void *)makers_listens}, {0xbec5e0, (void *)&re_struct_gone<0xbec5e0>}, listens, found},
                       streams = {AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbdaa50, (void *)nh_opened}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)spelt_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), AU(bdbe60, AuAny, AuW, AuW), {0xbd9ba0, (void *)dawn_stream_from}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        const std::pair<U, void *> gone_any = {0x40f730, (void *)reed_gone}, narrows = {0xbd01c0, (void *)quick_narrowed}, hides = AU(6b0990, AuAny, AuW), shows = AU(6afc20, AuAny, AuW), ends = AU(bd1880, AuAny, AuW), source_gone = {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, prints = {0xddcdb5, (void *)rf_print}, says_so = {0x468450, (void *)swift_said}, file_is = {0xbdac20, (void *)re_is_file},
                                   lights = AUC(a63450, AuAt<AU_A>), search = {0xbe5570, (void *)wordy_search}, searched = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, file_name = {0x4042d0, (void *)re_file_name}, train_leaves = AU(5b0370, AuAny, AuW), called = {0x4040f0, (void *)moss_style};
        const RprStubs libraries = {{0xbdbd90, (void *)reed_library}, AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbd9ad0, (void *)spelt_none}, {0xbdaa50, (void *)reed_file}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)reed_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), {0xbdbe60, (void *)reed_place}, {0xbd9ba0, (void *)dawn_stream_from}, source_gone, {0xbd9a90, (void *)reed_told}, narrows, file_is, ref_gone, is_there};
        const auto given_six = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]) & 0xff; };
        const auto given_eleven = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]), 0u; };
        const auto given_four = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; };
        const auto answers_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); };
        const auto inside = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)((uint8_t *)AU_SELF + 0xd4, a[0], a[1]) & 0xff; };
        const auto cornered = [](void *fn) { return call_in_place((uintptr_t)fn, AU_SELF, 0x48, flax_corners, nullptr), 0u; };
        const std::pair<U, void *> all_there = {0xbcdfc0, (void *)re_alloc}, some_there = {0xbcdfc0, (void *)flax_alloc}, array = {0xddcf99, (void *)flax_array}, starts = AU(441030, AuAny, AuW);
        const auto sixteen = [](void *fn) { const U a = ic_p(AU_A), n = 0x1234; return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a, a + 4, a + 8, a + 12, n, n, n, n, n, n, n, n, n, n, n, n); };
        const auto read_two = [](void *fn) { return ((U(__fastcall *)(void *, void *))fn)(arena<void>(BRIGHT_OUT), arena<void>(BRIGHT_OUT + 4)); };
        const auto pair_of = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]); };
        const auto row_with = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); };
        const auto given_five = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; };
        const RprStubs rows = with(joins, {alloc, AUC(ddc870, AuAny, AuW), narrow, {0x410c90, (void *)&keen_ref<0x410c90>}, ref_gone, handle, {0x4d14b0, (void *)rpr_sign}, AU(6159a0, AuAny, AuW, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuB, AuW, AuW)});
        const std::pair<U, void *> window_title = {0x6a39d0, (void *)moss_titled}, child = AU(6b1330, AuAny, AuW, AuW, AuW), puts = {0xcd23a0, (void *)flax_put}, no_bytes = {0xbd0520, (void *)rf_empty};
        const auto thinks = [](void *fn) { return ((void(__fastcall *)(U, U))fn)(*arena<U>(0x60), ic_p(AU_A)), 0u; };
        const auto message = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]) & 0xff; };
        const auto answers_five = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); };
        const auto says_twelve = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]) & 0xff; };
        const auto by_itself = [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; };
        const std::pair<U, void *> tip = {0x6ae070, (void *)rpq_named}, pictured = {0x41cb90, (void *)brief_picture}, icon = AU(67b4b0, AuAny, AuW, AuW, AuW), looked_at = {0x49b9f0, (void *)rd_looked_at}, packs = AU(80a7f0, AuAny, AuW), arrays = {0xddcf39, (void *)keen_each_ended}, part_gone = AU(6835a0, AuAny, AuW), tipped = AU(bd14e0, AuAny, AuW, AuW), part = {0xbd0810, (void *)due_part}, bytes_room = {0xbd02b0, (void *)whin_bytes_room};
        const std::pair<U, void *> odds = {0x475180, (void *)broom_chance}, way = {0x48c620, (void *)broom_way}, finds = {0x488290, (void *)broom_finder}, found_gone = {0x4882d0, (void *)&re_struct_gone<0x4882d0>}, ways_made = AU(48a400, AuFirst, AuW), ground = {0x8d63a0, (void *)gorse_land}, ground_ready = AU(8d41b0, AuAny, AuW, AuW, AuW), over = AU(8bcf80, AuAny, AuW, AuW, AuW, AuOut<1>, AuOut<1>), paths_made = AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), path_free = AU(71be20, AuYes, AuW, AuW, AuW, AuW, AuW),
                                   time = {0x4363d0, (void *)broom_time}, camera = AU(cd75c0, AuAny, AuW), kept_part = {0x4aa7e0, (void *)&auc_assigned<0x4aa7e0>}, number_read = {0xdde5eb, (void *)broom_number}, asked = {0x6a6ac0, (void *)rpg_asked}, box = AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), framed = {0xc699c0, (void *)gorse_framed}, compares = {0xde22df, (void *)broom_compared};
        const auto shown_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint16_t>(IC_SELF + 0x32) = 0; return 0u; };
        const auto boards_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint8_t>(IC_SELF + 0x6f) = 0; return 0u; };
        const auto glows_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint16_t>(IC_SELF + 0x1e) = 0; return 0u; };
        const auto given_seven = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]), 0u; };
        const auto from_part = [](void *fn) { return ((void(__fastcall *)(void *))fn)(arena<void>(0x10d78)), 0u; };
        const auto both_fast = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U))fn)(a[0], a[1]); };
        const auto four_said = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]) & 0xff; };
        const auto four_done = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]), 0u; };
        au_tests({
            {0xab23c0, marjoram_tile, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, void *, U, U))fn)(AU_SELF, arena<void>(BRIGHT_OUT), a[0], a[1]), 0u; }, {{0xaae430, (void *)&betony_point<0xaae430, 3>}, AU(aaf3c0, AuAt<0x14000>, AuW), {0x8438e0, (void *)marjoram_quarter}}, {}, 60000},
            {0x998ef0, marjoram_arrow, given_three, {{0x82ddb0, (void *)marjoram_pose}, AU(409370, AuAny, AuW, AuIn<3>, AuW, AuW, AuW, AuIn<3>, AuIn<4>), AUC(481560, AuAt<0x14900>), AU(481620, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW), {0xbfb0b0, (void *)samphire_swung}}, {0x10ff9c4, 0x10f0d38, 0x130b5c8}, 40000},
            {0x65a870, marjoram_card, given_two, {MELILOT_PUT_SHOWN, MELILOT_HIDES}, {}, 20000},
            {0x8189b0, marjoram_passengers, given, {AU(816100, AuAny, AuW, AuW), any, AU(818480, AuAny, AuW, AuW), AU(81f040, AuMaybe<0x15000>, AuW), handle, let_go, {0x8156c0, (void *)sweetflag_side}, AU(8211f0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x130b540}, 20000},
            {0x963910, marjoram_drops, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {{0xbcdfd0, (void *)marjoram_sheet}, AUC(bce010, AuAny, AuW), any, AU(475170, AuAny, AuW), {0x962c90, (void *)marjoram_noisy}, AUF(bfacb0, AuAt<0x14000>, AuW, AuW, AuW, AuW, AuW, AuW), prints, {0x95f3d0, (void *)marjoram_filed}}, {}, 200},
            {0x759280, marjoram_likes, given_two, {AU(7c34f0, AuAny, AuW, AuIn<6>), AU(7c3610, AuAny, AuW, AuW, AuW)}, {}, 60000},
            {0x81f5c0, marjoram_nozzles, nothing, wordy_texts({AU(833850, AuAt<0x14000>, AuW), room}), {0x130b4fc, 0x130b4e8, 0x130b4d8, 0x130b4d4, 0x130b4e4, 0x130b4e0, 0x130b4dc}, 20000},
            {0x678310, marjoram_close, nothing, {AUC(402f70, AuAny), AU(6950b0, AuAny, AuW, AuIn<4>, AuW, AuIn<4>, AuW, AuW), AU(6ace50, AuAny, AuW)}, {}, 40000},
            {0x8195d0, marjoram_menders, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]); }, {all_there, known, BETONY_LAND, {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, AU(71b370, AuMaybe<0x14d00>, AuW, AuIn<3>, AuW), {0x8bcc90, (void *)marjoram_cell}, AU(833850, AuAt<0x14e00>, AuW), AU(7ae680, BasilMostly, AuW, AuB, AuB), {0x7e50e0, (void *)marjoram_ways}, AU(7e5100, AuAny, AuX), AU(7e6ea0, AuFirst, AuW), {0x7e8ca0, (void *)marjoram_way}}, {0x1311650, 0x130625c, 0x1309e20, 0x130b420, 0x130b424, 0x130b430, 0x130b438, 0x130b43c}, 60000},
            {0xa88a60, marjoram_park, [](void *fn) { *arena<double>(BRIGHT_OUT) = ((double(__fastcall *)(void *))fn)(AU_SELF); return 0u; }, {{0xa88680, (void *)marjoram_part}}, {0x12f51b4}, 40000},
            {0x7c59e0, marjoram_free, says, {AUC(40a090, AuAt<0x14b00>), known, AUC(40a010, AuAny), AU(71ef40, AuMaybe<0x12100>, AuW, AuW, AuW, AuB, AuB, AuW), {0x726930, (void *)&betony_point<0x726930, 3>}, AU(47e680, BasilSo, AuW, AuIn<3>, AuIn<3>), {0xbedac0, (void *)&betony_square<0xbedac0>}}, {0x1311650, 0x12f018c}, 40000},
            {0xa16f30, marjoram_flock, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); }, {all_there, known, BETONY_LAND, AUC(494470, AuAt<0x14000>), {0x492cd0, (void *)marjoram_heights}, any, chance, AU(a154d0, AuFirst, AuW, AuW, AuW, AuW, AuW), {0xa15390, (void *)&rb_reference<0xa15390>}, {0xa14b70, (void *)&ne_put<0xa14b70>}, gone, AU(a19d30, AuAny, AuW, AuW, AuW, AuW, AuW), AU(a16210, BasilSo, AuW, AuW), AU(a14ef0, AuAny, AuW), AU(a14d90, AuAny, AuW)}, {0x1311650, 0x12f468c}, 20000},
            {0x948220, marjoram_level, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, {all_there, AU(942a70, AuUpTo<8>, AuW, AuW, AuW, AuW), AU(90c240, BasilSo, AuW), AU(48a400, AuFirst, AuW), {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, {0x93d340, (void *)marjoram_finder}, {0x48c620, (void *)marjoram_stands}, {0x7bb530, (void *)marjoram_who}, {0xb758e0, (void *)marjoram_herd}, AU(4882d0, AuAny, AuX), AU(9455c0, BasilMostly, AuW), AU(943360, AuAny, AuW, AuW, AuW)}, {0x1106d08, 0x12f4634, 0x1306cd0, 0x13ceee8}, 60000},
            {0x91ba70, marjoram_spray, nothing, {all_there, known, {0x9288f0, (void *)&rpv_new<0x9288f0, 0x133a174, 0x3f0, U, U, U>}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x417c20, (void *)marjoram_grown}, {0x950e10, (void *)mild_effect}, AU(94de10, AuAny, AuW, AuW, AuIn<3>, AuIn<3>)}, {0x133a174, 0x133a380}, 40000},
            {0x8da280, marjoram_strewn, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, {all_there, known, {0x947720, (void *)&rpv_new<0x947720, 0x133a270, 0x178, U, U, U>}, AU(841750, AuAny, AuW), AU(8277a0, AuAt<0x14a00>, AuW), chance, {0x8f6760, (void *)marjoram_ground}, {0x93e7d0, (void *)samphire_over}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x8da110, (void *)marjoram_small}, handle, let_go, AU(8826f0, AuAny, AuW, AuW), {0x840070, (void *)cedar_which}, AU(86d3a0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(8656e0, AuAny, AuW), AU(869400, AuAny, AuW, AuIn<16>), AU(861050, AuAny, AuW, AuB)}, {0x133a270}, 20000},
        });
    }
#endif
