// Rides chosen, waters parted, the ground laid, displays by height, a model moved, land made level (forever/src/rewrite/repeats_zzzzzzzk.cpp).
#if EQUIV_PART == 1
// a ride chosen
struct BistortRef { U words[5]; };
static U __thiscall bistort_thinks(U self, U what, BistortRef ref) {
    dev_note(7004060, self), dev_note(7004060, what), dev_note(7004060, ref.words[0]), dev_note(7004060, ref.words[1]);
    if (!what) ((U *)(uintptr_t)ref.words[2])[1] = ref.words[3], ((U *)(uintptr_t)ref.words[3])[0] = ref.words[2];
    return dev_next();
}
static U __thiscall bistort_to(U *room, U ride) { dev_note(0x40f6e0, ride), room[0] = dev_next(), room[1] = dev_next(); return (U)(uintptr_t)room; }
static U __thiscall bistort_ride(U self, U before) {
    h6_note<0x4cce80>(self, before);
    const U next = before ? (before - ic_p(0x15000)) / 0x200 + 1 : 0;
    return next < *arena<U>(0x14ff0) ? ic_p(0x15000 + next * 0x200) : 0;
}
template <U AT> static U __thiscall bistort_door(U self, U i) { return h6_note<AT>(self, i), dev_next() % 8 ? ic_p(0x16000 + dev_next() % 4 * 0x100) : 0; }
template <U AT, int LEAST, int MOST> static float bistort_between() { return (float)(LEAST * 16 + (int)(dev_next() % ((MOST - LEAST) * 16 + 1))) / 16; }
template <U AT> static float __thiscall bistort_looks(U self, U i) { return h6_note<AT>(self, i), bistort_between<AT, -6, 6>(); }
static float __thiscall bistort_liked(U self, U guest, U ride, U how) { return h6_note<0x76e3a0>(self, guest, ride, how), dev_next() % 8 ? bistort_between<0, -1, 2>() : 0.0f; }
static float __thiscall bistort_tires(U self) { return dev_note(7004061, self), bistort_between<0, 0, 900>(); }
static float __thiscall bistort_likes(U self, U part) { return h6_note<7004062>(self, part), bistort_between<0, 0, 3>(); }
template <U AT> static float *__thiscall bistort_place(U self, float *to) { dev_note(AT, self); for (U k = 0; k < 3; k++) to[k] = bistort_between<0, -20, 20>(); return to; }
static U __thiscall bistort_square(U self, float x, float z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, *(U *)&x, *(U *)&z), *column = (uint8_t)(dev_next() % 30), *row = (uint8_t)(dev_next() % 30), dev_next(); }
static U __thiscall bistort_left_out(U self, U ride) { return h6_note<7004063>(self, ride), (dev_next() & ~0xffu) | (dev_next() % 6 == 0); }
static U __thiscall bistort_may(U self, U guest, U ride, U i, U a, U b) { return h6_note<0x76f8f0>(self, guest, ride, i, a, b), (dev_next() & ~0xffu) | (dev_next() % 12 != 0); }
static void bistort_rides(Rng &r, bool by_way) {
    strewn_args(r, 4), nt_handles(), betony_grid(r, 2), rpv_global(0x12f4e4c) = r.next(), rpv_global(0x1106c54) = aspen_or_none(r, 0x14900), *arena<float>(0x14948) = r.real(0, 1000), rpv_global(0x13cde74) = rpv_global(0x12f5494) = 1;
    *(float *)&rpv_global(0x10ef890) = 0.21f, *(float *)&rpv_global(0x10ef894) = 0.075f;
    arena<U>(0x60)[0] = ic_p(0x14000);
    if (by_way) arena<U>(0x60)[1] = ic_p(0x14040);
    arena<U>(0x60)[by_way ? 2 : 1] = ic_p(0x14080), arena<U>(0x60)[by_way ? 3 : 2] = ic_p(0x14084);
    rpq_table(0x14000, swift_table(0), {{0, (void *)bistort_thinks}, AUV(8, 7004064, AuNo, AuW), {0xc, (void *)&bistort_place<7004065>}, {0x2c, (void *)bistort_likes}, AUV(0x3c, 7004066, AuYes, AuW, AuW), {0x58, (void *)bistort_tires}, AUV(0x6c, 7004067, AuAny, AuW)});
    rpq_table(0x14040, swift_table(1), {{0, (void *)bistort_left_out}}), rpq_table(0x140c0, swift_table(2), {{0xc, (void *)&bistort_looks<7004068>}});
    *arena<U>(0x14114) = ic_p(0x14140), *arena<U>(0x14118) = (U)r.range(2, 3);
    for (U k = 0; k < 3; k++) *arena<U>(0x14140 + k * 4) = r.range(0, 9) ? ic_p(0x14180 + k * 0x20) : 0, *arena<U>(0x14190 + k * 0x20) = k * 0x10;
    *arena<U>(0x14ff0) = (U)r.range(0, by_way ? 7 : 5);
    for (U k = 0; k < 8; k++) {
        const U its = 0x15000 + k * 0x200;
        rpq_table(its, swift_table(3), {AUV(0xbc, 7004069, AuYes, AuW), AUV(4, 7004070, AuMaybe<0x14100>, AuW), AUV(0x64, 7004071, AuUpTo<5>, AuW), AUV(0x38, 7004072, AuYes, AuW), {0x68, (void *)&bistort_door<7004073>}, AUV(0x70, 7004074, AuYes, AuW, AuW, AuW), AUV(0xc0, 7004075, AuMaybe<0x140c0>, AuW)});
        if (r.range(0, 7)) *arena<U>(its + 0xe4) &= ~0x14u;
    }
    for (U k = 0; k < 4; k++) apt_set(0x16088 + k * 0x100, (uint8_t)r.range(0, 30)), apt_set(0x16089 + k * 0x100, (uint8_t)r.range(0, 30));
}
#define BISTORT_RIDES {0xbcdfc0, (void *)pignut_room}, known, chance, {0x805700, (void *)nt_handle}, {0x40f6e0, (void *)bistort_to}, {0x4cce80, (void *)bistort_ride}, {0x8bcc90, (void *)bistort_square}, BETONY_LAND
// waters
static U *bistort_whole(U size) { U *const made = (U *)dev_take(0x100); for (U k = 0x100; k < size + 0x20; k += 0x100) dev_take(0x100); return memset(made, 0xcd, size), made; }
static void *__cdecl bistort_room(U size) { return dev_note(0xbcdfd0, size), bistort_whole(size); }
static U __thiscall bistort_more(U *list, U room) {
    h6_note<0x8ffb90>((U)(uintptr_t)list, list[1], room);
    U *const made = bistort_whole(room * 0x14), *const old = (U *)(uintptr_t)list[0];
    for (U k = 0; k < list[1] * 5; k++) made[k] = old[k];
    return list[0] = (U)(uintptr_t)made, list[1] = room, dev_next();
}
static void __stdcall bistort_each_made(U items, U size, U count, U made, U gone) { h6_note<0xddcf99>(items, size, count, made, gone); }
static void bistort_waters(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 2);
    const bool is_dense = r.range(0, 1);
    const U wide = r.range(0, 3) ? 6 : 10, tall = wide == 6 ? 5 : 10;
    U many = 0;
    for (U z = 0; z < tall; z++)
        for (U x = 0; x < wide; x++) {
            if (!r.range(0, is_dense ? 4 : 1)) continue;
            const U its = 0x10000 + many * 0x40;
            *arena<U>(its + 8) = r.next(), *arena<U>(0x14000 + many++ * 4) = ic_p(its), *arena<U>(its) = x, *arena<U>(its + 4) = z, *arena<U>(its + 0xc) = ic_p(0x16000 + (U)r.range(0, 3) * 0x40);
            if (r.range(0, 1)) *arena<U>(its + 8) |= 0xf;
        }
    for (U k = 0; k < 4; k++) *arena<U>(0x16000 + k * 0x40) = (U)r.range(0, 9), *arena<float>(0x1601c + k * 0x40) = r.real(0, 9), *arena<float>(0x16028 + k * 0x40) = r.real(0, 2);
    const U room = r.range(0, 2) ? 0 : (U)r.range(1, 30);
    ic_self(0x10) = ic_p(0x14000), ic_self(0x18) = many, ic_self(0x20) = room ? ic_p(0x17004) : 0, *arena<U>(0x17000) = (U)r.range(0, 30), ic_self(0x28) = room;
    rpv_global(0x133a04c) = (r.next() & ~3u) | (U)r.range(0, 3), rpv_global(0x133a044) = r.range(0, 1) ? ic_p(0x18000) : 0, rpv_global(0x133a048) = rpv_global(0x133a044) ? (U)r.range(0, 40) : 0;
    rpv_global(0x133a040) = r.range(0, 1) ? (U)r.range(1, 12) : 0, rpv_global(0x133a03c) = rpv_global(0x133a040) ? ic_p(0x18800) : 0;
}
// the ground
static void bistort_ground(Rng &r) {
    strewn_args(r, 4), toadflax_meshes(r, false), apt_set(IC_SELF + 4, 8), apt_set(IC_SELF + 5, 6), au_floats(r, IC_SELF + 0xc, IC_SELF + 0x1c, 9), au_floats(r, 0x19000, 0x19500, 30), au_floats(r, 0x10000, 0x10c00, 1);
    const U kinds = (U)r.range(0, 4);
    apt_set(IC_SELF + 0x3c, 2), ic_self(0x24) = ic_p(0x19000), ic_self(0x40) = ic_p(0x14000), ic_self(0x44) = kinds, ic_self(0x54) = ic_p(0x19500), ic_self(0x5c) = ic_p(0x10000);
    *arena<U>(0x15010) = (U)r.range(1, 3) * 4, *arena<U>(0x15048) = (U)r.range(1, 3) * 6;
    const U table = r.range(0, 5);
    if (table) rpq_table(0x15080, swift_table(3), {AUV(4, 7004076, AuAny, AuW), AUV(0x10, 7004077, AuAt<0x15000>, AuW, AuW), AUV(0x14, 7004078, AuAt<0x15040>, AuW)});
    for (U k = 0; k < 4; k++) {
        const U its = 0x14000 + k * 0x34, x = (U)r.range(0, 5), z = (U)r.range(0, 4);
        apt_set(its, (uint8_t)x), apt_set(its + 1, (uint8_t)z), apt_set(its + 2, (uint8_t)(x + (U)r.range(x ? -1 : 0, 2))), apt_set(its + 3, (uint8_t)(z + (U)r.range(0, 1)));
        *arena<U>(its + 0x10) = ic_p(0x14100 + k * 0x10), *arena<U>(its + 0x2c) = ic_p(0x14200 + k * 0x40);
        for (U i = 0; i < 4; i++) {
            *arena<U>(0x14100 + k * 0x10 + i * 4) = r.range(0, 1) ? ic_p(0x14800 + (U)r.range(0, 3) * 0x40) : 0;
            rpq_table(0x14800 + i * 0x40, swift_table(4), {AUV(4, 7004079, AuAny, AuW), AUV(0x10, 7004080, AuAt<0x15000>, AuW, AuW), AUV(0x14, 7004081, AuAt<0x15040>, AuW)}), *arena<uint16_t>(0x14804 + i * 0x40) = (uint16_t)r.range(1, 9);
        }
        for (U i = 0; i < 9; i++) if (r.range(0, 1)) *arena<U>(0x14200 + k * 0x40 + i * 4) &= r.next();
    }
    for (U k = 0; k < 2; k++) arena<U>(0x60)[k] = (r.next() & ~0xffu) | (U)r.range(0, 63), arena<U>(0x60)[k + 2] = (r.next() & ~0xffu) | (U)r.range(20, 63);
}
// displays
static U __thiscall bistort_as(U *to, const U *from) { return h6_note<0x876190>((U)(uintptr_t)to == ic_p(0) ? 0 : to[5], from[1], from[5]), to[1] = from[1], to[5] = from[5], dev_next(); }
static void bistort_displays(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1310f90) = 1, ic_self(0x60) = r.range(0, 9) ? 0 : r.next();
    *arena<U>(0x14114) = ic_p(0x14140), *arena<U>(0x14118) = 2, *arena<U>(0x14144) = ic_p(0x14180), *arena<U>(0x14190) = 0x20;
    for (U k = 0; k < 3; k++) {
        const U its = 0x15000 + k * 0x100, model = 0x15800 + k * 0x80;
        rpq_table(its, swift_table(0), {AUV(4, 7004082, AuAt<0x14100>, AuW)}), *arena<U>(0x1c00c + k * 0x40) = ic_p(its), *arena<U>(its + 0xec) = ic_p(model);
        *arena<U>(model + 0x54) = ic_p(0x15c00 + k * 0x80), *arena<U>(0x15c00 + k * 0x80) = ic_p(0x15c10 + k * 0x80), *arena<U>(0x15c28 + k * 0x80) = ic_p(0x15c30 + k * 0x80), *arena<U>(0x15c30 + k * 0x80) = ic_p(0x15c40 + k * 0x80), *arena<U>(0x15c48 + k * 0x80) = ic_p(0x15c60 + k * 0x80);
        au_floats(r, 0x15c60 + k * 0x80, 0x15c78 + k * 0x80, 9);
    }
    *arena<U>(0x1c0cc) = 0;   // (a handle that holds nothing)
    for (U list = 0; list < 5; list++) {
        const U at = list < 4 ? 4 + list * 0xc : 0x38, its = 0x14400 + list * 0x100;
        ic_self(at) = ic_p(its), ic_self(at + 8) = (U)r.range(0, list < 4 ? 3 : 6);
        for (U k = 0; k < 7; k++) *arena<U>(its + k * 0x18 + 4) = list == 4 || r.range(0, 3) ? ic_p(0x1c000 + (U)r.range(0, 2) * 0x40) : ic_p(0x1c0c0);
    }
    ic_self(0x48) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
}
// a model
static void bistort_model(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x60) = ic_p(0x14000), ic_self(0xc) = ic_p(0x14100), ic_self(0x104) = ic_p(0x14200), ic_self(0x108) = (U)r.range(0, 3), ic_self(0x100) = (U)r.range(-1, 2);
    const U kinds = (U)r.range(1, 4);
    *arena<U>(0x14114) = (U)r.range(0, (int)kinds), *arena<U>(0x14118) = ic_p(0x14140), *arena<float>(0x14104) = r.range(0, 1) ? r.real(0, 0.02f) : 1;
    for (U k = 0; k < 4; k++) *arena<U>(0x14140 + k * 4) = ic_p(0x14180 + k * 0x10), *arena<U>(0x14180 + k * 0x10) = r.range(0, 9) ? (U[]){0, 2, 3}[r.range(0, 2)] : 1, ic_self(0x18 + k * 4) = r.range(0, 4) ? r.next() : ~0u, apt_set(0x14234 + k * 0x48, (uint8_t)r.range(0, 1));
    ic_self(0x28) = r.range(0, 3) ? r.next() : ~0u, ic_self(0x4c) = r.range(0, 1) ? r.next() : 0, ic_self(0x14c) = r.range(0, 2) ? (U)r.range(0, 99) : ~0u;
    rpv_global(0x10ffa14) = r.next(), rpv_global(0x12f018c) = ic_p(0x14600), rpv_global(0x1103be0) = r.next(), rpv_global(0x13d3184) = (U)r.range(0, 2), rpv_global(0x10edc30) = (U)r.range(0, 2), *arena<U>(0x14778) = ic_p(0x14800), *arena<U>(0x14810) = ic_p(0x14900);
}
// land made level
static U __thiscall bistort_water(U self, U x, U z, U *a, U *b) { return h6_note<0x93da00>(self, x, z), *a = dev_next(), *b = dev_next(), (dev_next() & ~0xffu) | (dev_next() % 40 == 0); }
static U __fastcall bistort_may_be(U x, U z, const U *now, const U *then) { dev_note(0x8fb1f0, x & 0xff), dev_note(0x8fb1f0, z & 0xff); for (U k = 0; k < 4; k++) dev_note(0x8fb1f0, now[k]), dev_note(0x8fb1f0, then[k]); return (dev_next() & ~0xffu) | (dev_next() % 40 != 0); }
static U __thiscall bistort_heights(U self, const U *square) { U *const made = (U *)dev_take(0x10); for (U k = 0; k < 4; k++) made[k] = square[k]; return h6_note<0x41cd80>(self == 0x10f0aa4, (U)(uintptr_t)square), (U)(uintptr_t)made; }
static U __thiscall bistort_kept(U *list, U room) { return h6_note<0x8dcd40>((U)(uintptr_t)list, room), list[1] = room, dev_next(); }
static U __thiscall bistort_around(U self, U *a, U *b, U *c, U *d) { return dev_note(0x8dcaa0, self), *a = dev_next() % 999, *b = dev_next() % 999, *c = dev_next() % 999, *d = dev_next() % 999, dev_next(); }   // (small: a number that looks like a place on the stack isn't noted as it is)
static void bistort_level(Rng &r) {
    const U wide = (U)r.range(2, 6), tall = (U)r.range(2, 6), x = (U)r.range(0, (int)wide - 1), z = (U)r.range(0, (int)tall - 1);
    strewn_args(r, 3), *arena<U>(0x14b54) = ic_p(0x14c00), rpq_table(0x14c00, swift_table(0), {AUV(0xc, 7004083, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}), apt_set(0x14c04, (uint8_t)wide), apt_set(0x14c05, (uint8_t)tall), *arena<U>(0x14c24) = ic_p(0x15000);
    arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(-1, 3), arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0);
    *arena<U>(0x14000) = x, *arena<U>(0x14004) = z, *arena<U>(0x14008) = x + (U)r.range(x ? -1 : 0, (int)(wide - 1 - x)), *arena<U>(0x1400c) = z + (U)r.range(0, (int)(tall - 1 - z));
    const bool is_flat = r.range(0, 3) == 0;
    for (U k = 0; k < 36; k++) {
        const U its = 0x15000 + k * 0x18, own = 0x15800 + k * 0x10;
        for (U i = 0; i < 4; i++) *arena<float>(its + i * 4) = is_flat ? (float)(int)arena<U>(0x60)[1] : (float)r.range(-1, 4), *arena<float>(own + i * 4) = is_flat ? (float)(int)arena<U>(0x60)[1] : r.real(-1, 4);
        *arena<U>(its + 0x14) = r.range(0, 1) ? ic_p(own) : 0;
    }
    apt_set(0x14d58, (uint8_t)wide), *arena<U>(0x14d5c) = ic_p(0x16000);
    for (U k = 0; k < 36 * 2; k++) if (r.range(0, 9)) *arena<U>(0x16004 + k * 0x18) = 0;
    rpv_global(0x1313c64) = (r.next() & ~0x28u) | (r.range(0, 9) ? 0 : 8) | (r.range(0, 1) ? 0x20 : 0), rpv_global(0x10edc40) = (U)r.range(0, 1), ic_self(0x58) = (U)r.range(0, 30);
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
            {0x76f0d0, [](Rng &r) { bistort_rides(r, false); }, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {BISTORT_RIDES, {0x76e3a0, (void *)bistort_liked}, AU(4bfc00, AuAny, AuW, AuW, AuW), AUC(444090, AuAt<0x14900>)}, {0x1311650, 0x12f4e4c, 0x1106c54, 0x13cde74, 0x12f5494, 0x10ef890, 0x10ef894}, 200000},
            {0x76fb20, [](Rng &r) { bistort_rides(r, true); }, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; }, {BISTORT_RIDES, {0x76f8f0, (void *)bistort_may}, {0x726930, (void *)&bistort_place<0x726930>}}, {0x1311650, 0x12f4e4c, 0x1106c54, 0x13cde74, 0x12f5494, 0x10ef890, 0x10ef894}, 200000},
            {0x900da0, bistort_waters, nothing, {{0xbcdfc0, (void *)pignut_room}, known, BETONY_LAND, AUC(ddc870, AuAny, AuW), {0xbcdfd0, (void *)bistort_room}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xddcf39, (void *)nk_each_gone}, {0xddcf99, (void *)bistort_each_made}, {0x8ffb90, (void *)bistort_more}, AU(be7450, AuAny, AuW, AuIn<4>)},
             {0x1311650, 0x133a04c, 0x133a044, 0x133a048, 0x133a03c, 0x133a040}, 30000},
            {0x8bf330, bistort_ground, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {TOADFLAX_MESHES}, {}, 60000},
            {0x876810, bistort_displays, nothing, {let_go, AU(8826f0, AuAny, AuW, AuW), {0x876190, (void *)bistort_as}}, {0x1310f90}, 100000},
            {0x869400, bistort_model, given, {AU(8625d0, AuAny, AuW, AuW), AU(865410, AuAny, AuW, AuOut<3>, AuOut<3>), AUC(425920, AuAt<0x14700>), AU(9fb360, AuAny, AuW, AuW, AuIn<4>, AuIn<4>), AU(860790, AuAny, AuW, AuOut<16>), AU(40bc00, AuAny, AuW, AuW, AuIn<16>), AU(40c1b0, AuAny, AuW, AuW, AuIn<16>, AuW, AuW, AuW, AuW),
              AUC(ce7cc0, AuAt<0x14a00>), AU(ce9000, AuAny, AuW, AuW), AU(ce8b00, AuAny, AuW, AuW, AuIn<16>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(890510, AuAny, AuW, AuW, AuIn<16>), AU(8a0530, AuAny, AuW, AuW),
              AU(89fef0, AuAny, AuW, AuW, AuW, AuW, AuIn<16>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUC(87c930, AuAt<0x14a40>), AU(87b910, AuAny, AuW, AuW, AuIn<16>), AU(40be00, AuAny, AuW, AuW), AU(cd8f90, AuAny, AuW), AU(cd84c0, AuAny, AuW, AuW), AU(40c2b0, AuAny, AuW, AuW), AU(8656e0, AuAny, AuW),
              AUF(864150, AuAny, AuW, AuOut<3>, AuOut<3>), AUF(85d2f0, AuAny, AuIn<4>, AuIn<4>, AuW, AuOut<3>, AuOut<3>), AUF(864620, AuAny, AuW, AuOut<3>, AuOut<3>, AuW), AU(42d8e0, AuAny, AuW, AuW, AuIn<4>, AuIn<4>)},
             {0x10ffa14, 0x12f018c, 0x1103be0, 0x13d3184, 0x10edc30}, 100000},
            {0x8de960, bistort_level, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, {known, AUC(40a090, AuAt<0x14b00>), AUC(436770, AuAt<0x14d00>), {0x93da00, (void *)bistort_water}, {0x8fb1f0, (void *)bistort_may_be}, {0x8dcd40, (void *)bistort_kept}, {0x41cd80, (void *)bistort_heights}, AU(8de6d0, AuAny, AuW, AuW, AuW), {0x8dcaa0, (void *)bistort_around}, AUF(8fb270, AuAny, AuB, AuB, AuW, AuW)}, {0x1313c64, 0x10edc40}, 100000},
        });
    }
#endif
