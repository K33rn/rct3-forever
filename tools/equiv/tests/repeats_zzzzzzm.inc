// Nine functions: a stream of drops, a car driven, a camera that rides along, the ground dug for a piece, a seat's states, a mate looked for, a piece as time goes on,
// a compass, riders in their seats (forever/src/rewrite/repeats_zzzzzzm.cpp).
#if EQUIV_PART == 1
struct TormentilSeldom { typedef U T; static U out(U) { const U v = dev_next(); return (v & ~0xffu) | ((v >> 9) % 12 == 0); } };
// a stream of drops
enum : U { TORMENTIL_LONG = 0x2000 };
static U __thiscall tormentil_colour(U self, U *to, U when) { return h6_note<0xad8aa0>(self, when), *to = dev_next(), dev_next(); }
static U __thiscall tormentil_point(U self, U when, float *to) { return h6_note<0xae1b40>(self, when), to[0] = rpx_float() / 9, to[1] = rpx_float() / 9, BasilMostly::out(0); }
static float __thiscall tormentil_hit(U self, const U *from, const U *way) { h6_note<0xada9c0>(self); for (U k = 0; k < 3; k++) dev_note(0xada9c0, from[k]), dev_note(0xada9c0, way[k]); return dev_next() % 5 ? rpx_float() / 9 + 12 : -0.5f; }
static float __fastcall tormentil_cost(U self) { return dev_note(7003468, self), rpx_float(); }
static float __thiscall tormentil_rate(U self, U when) { return h6_note<0xad88e0>(self, when), rpx_float() / 50; }
static void tormentil_stream(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), rpv_global(0x13ce508) = 0, rpv_global(0x13ce55c) = 0, rpv_global(0x1341354) = 0, rpv_global(0x1306cd0) = aspen_or_none(r, 0x14100), rpv_global(0x1305dd8) = aspen_or_none(r, 0x14200);
    *arena<float>(0x14000) = tarragon_float(r, 0.03f), *arena<float>(0x1400c) = tarragon_float(r, 0.03f);
    const U self = TORMENTIL_LONG;
    au_floats(r, self + 0x20, self + 0x60, 2), apt_byte(r, self + 0x70, 5), *arena<float>(self + 0x74) = tarragon_float(r, 9), *arena<U>(self + 0x78) = r.range(0, 3) ? 0 : r.next(), *arena<float>(self + 0x7c) = tarragon_float(r, 2), au_floats(r, self + 0xac, self + 0xb0, 3);
    swift_ref(r, self + 0x80, 0x14, ic_p(0x14400)), swift_ref(r, self + 0xbc, 0x14, ic_p(0x14300), 0, 1), swift_ref(r, 0x14400 + 0xd0, 0x14, ic_p(0x14380), 0, 2);
    *arena<float>(0x14444) = tarragon_float(r, 14), *arena<float>(0x1444c) = tarragon_float(r, 30), *arena<U>(0x14450) = r.range(0, 5) ? 2 : 1, *arena<U>(0x14458) = (U)r.range(0, 1), *arena<float>(0x144cc) = tarragon_float(r, 3);
    rpq_table(0x14400, swift_table(0), {{0x24, (void *)tormentil_cost}});
    rpq_table(0x14700, swift_table(1), {AUV(0, 7003518, AuAny, AuW, AuW)});
    const U first = r.range(0, 1) ? (U)r.range(0, 9) : (U)r.range(1018, 1026), many = (U)r.range(0, 5);
    *arena<U>(self + 0xc0e0) = first, *arena<U>(self + 0xc0e4) = first + many, *arena<float>(self + 0xc0e8) = tarragon_float(r, 0.02f);
    for (U k = 0; k < many; k++) *arena<float>(self + 0xe0 + (first + k) % 1024 * 0x30 + 0x20) = tarragon_float(r, 3.01f), apt_byte(r, self + 0xe0 + (first + k) % 1024 * 0x30 + 0x28, 2);
}
// a car driven
static void tormentil_driven(Rng &r) {
    strewn_args(r, 0), rpv_global(0x12f5544) = 0, rpv_global(0x12f54e0) = 1, swift_ref(r, IC_SELF + 0x44, 0x14, ic_p(0x14000), 0, 0), swift_ref(r, 0x14360, 0x14, ic_p(0x14500), 1, 1), *arena<U>(0x14c00 + 0x110) = ic_p(0x15000), au_floats(r, 0x15000, 0x150c0, 90);
    ic_self(0xbc) = (U)r.range(0, 3), ic_self(0x78) = (U)r.range(-1, 9), apt_byte(r, IC_SELF + 0x284, 1), ic_self(0x274) = (U)r.range(0, 1), au_floats(r, IC_SELF + 0x68, IC_SELF + 0x74, 40), *arena<float>(IC_SELF + 0x124) = tarragon_float(r, 9);
    static const U KINDS[] = {2, 3, 5, 6, 7, 8, 0xc, 0xe, 0xe, 0xe};
    *arena<U>(0x1438c) = r.range(0, 3) ? KINDS[r.range(0, 9)] : (U)r.range(0, 15), *arena<U>(0x14280) = (U)r.range(0, 6), au_floats(r, 0x14394, 0x14398, 40), *arena<float>(0x143a4) = r.range(0, 1) ? tarragon_float(r, 40) : -1, rpv_global(0x10ee8f0) = (U)r.range(0, 3);
    if (r.range(0, 5) == 0) *arena<float>(IC_SELF + 0x6c) = *arena<float>(IC_SELF + 0x68) + tarragon_float(r, 0.3f);
}
// a camera that rides along
static U __thiscall tormentil_ridden(U self, U seconds, U more, U end, const U *turn) { h6_note<0x4d4650>(self, seconds, more, end); for (U k = 0; k < 13; k++) if (k % 4 < 3) dev_note(0x4d4650, turn[k]); return dev_next(); }
static void tormentil_rides(Rng &r) {
    strewn_args(r, 1), arena<float>(0x60)[0] = tarragon_float(r, 1), rpv_global(0x12f5544) = 0, rpv_global(0x12f54e0) = 1, rpv_global(0x12f5300) = 2, swift_ref(r, IC_SELF + 0x40, 0x14, ic_p(0x14000), 0, 0), swift_ref(r, 0x14360, 0x14, ic_p(0x14500), 1, 1), swift_ref(r, IC_SELF + 0x5c, 0x14, ic_p(0x14800), 2, 2);
    au_floats(r, IC_SELF + 0x78, IC_SELF + 0x80, 90), *arena<float>(0x14d08) = r.real(-90, 190), au_floats(r, 0x14870, 0x148b0, 90), *arena<U>(0x148bc) = (U)r.range(0, 1);
}
// the ground dug
static U __thiscall tormentil_tile(U self, U x, U z, float *under, float *over) { return h6_note<7003469>(self, x, z), *under = rpx_float() / 9, *over = rpx_float() / 9, BasilMostly::out(0); }
static U __thiscall tormentil_area(U self, U *area) { h6_note<7003470>(self); for (U k = 0; k < 2; k++) area[k] = dev_next() % 5, area[2 + k] = area[k] + dev_next() % 5 - 1; return dev_next(); }
static U __thiscall tormentil_ends(U self, float *one, float *other, U a, U b) { h6_note<0x5c79a0>(self, a, b, ((U *)one)[3], ((U *)other)[3]); for (U k = 0; k < 3; k++) one[k] = rpx_float() / 5, other[k] = rpx_float() / 5; return BasilMostly::out(0); }
static U __thiscall tormentil_cell(U self, U x, U z, uint8_t *to_x, uint8_t *to_z) { return h6_note<0x8bcc90>(self, x, z), *to_x = (uint8_t)(dev_next() % 9), *to_z = (uint8_t)(dev_next() % 9), dev_next(); }
static void tormentil_dug(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 5), *arena<U>(0x14c24) = ic_p(0x15000), au_floats(r, 0x15000, 0x16000, 20), rpv_global(0x13ce668) = r.next(), rpv_global(0x13ce65c) = r.next(), rpv_global(0x12f5608) = 0;
    rpq_table(IC_SELF + 0x40, swift_table(0), {AUV(0x28, 7003471, TormentilSeldom, AuW), {0x20, (void *)tormentil_tile}, {0x1c, (void *)tormentil_area}});
    ic_self(0x31c) = r.range(0, 1) ? ic_p(0x14800) : 0, ic_self(0x320) = r.range(0, 1) ? ~0u : r.next(), apt_set(IC_SELF + 0xd4, (uint8_t)(r.range(0, 5) == 0));
    const U pieces[] = {IC_SELF, 0x16000, 0x16400, 0x16800, 0x16c00};
    const int many = r.range(1, 5);
    const bool is_round = r.range(0, 1), has_before = r.range(0, 3) != 0;
    for (int k = 0; k < many; k++) {
        const U after = k + 1 < many ? ic_p(pieces[k + 1]) : is_round ? ic_p(IC_SELF) : 0, before = !has_before ? 0 : k ? ic_p(pieces[k - 1]) : is_round || r.range(0, 1) ? ic_p(pieces[many - 1]) : 0;
        swift_ref(r, pieces[k] + 0x174, 0x14, after, 0, (U)k), swift_ref(r, pieces[k] + 0x158, 0x14, before, 0, (U)k + 5);
    }
}
// a seat's states
static void tormentil_seat(Rng &r) {
    strewn_args(r, 1), betony_grid(r, 4), *arena<float>(0x14c14) = 1 + tarragon_float(r, 6), *arena<float>(0x14c18) = 1 + tarragon_float(r, 6), *arena<U>(0x14c24) = ic_p(0x15000), au_floats(r, 0x15000, 0x16000, 20);
    arena<U>(0x60)[0] = (U)r.range(0, 3), ic_self(0xe0) = (U)r.range(0, 3), ic_self(0xf4) = r.range(0, 9) ? ic_p(0x14a00) : 0, rpv_global(0x12f50d4) = 0, swift_ref(r, IC_SELF + 0xc0, 0x14, ic_p(0x14000)), *arena<U>(0x14414) = ic_p(0x14600), apt_set(0x14609, (uint8_t)r.range(0, 3)), apt_byte(r, 0x14250, 4);
    if (r.range(0, 2) == 0) arena<U>(0x60)[0] = 1;
    au_floats(r, 0x14200, 0x1420c, 40), au_floats(r, IC_SELF + 0x60, IC_SELF + 0x6c, 9), au_floats(r, IC_SELF + 0xb0, IC_SELF + 0xbc, 40), ic_self(0x134) = r.range(0, 1) ? r.next() | 1 : 0, apt_byte(r, IC_SELF + 0x130, 2), apt_byte(r, 0x14514, 1), rpq_table(IC_SELF, swift_table(0), {AUV(0x20, 7003472, AuAny, AuW, AuW)});
    if (r.range(0, 7) == 0) for (U k = 0; k < 3; k++) ic_self(0x60 + k * 4) = 0;
}
// a mate looked for
static U __fastcall tormentil_placed(U self) { return dev_note(0xb448b0, self), self == (U)(uintptr_t)AU_SELF ? ic_p(0x14300) : ic_p(0x14380); }
static U __thiscall tormentil_found(U self, U x, U z, U steps, const U *found) { return h6_note<7003473>(self, x, z, steps, found[8] & 0xff, found[0x13], found[0x17], found[0x18]), dev_note(7003473, found[0x19] == (U)(uintptr_t)found), BasilMostly::out(0); }
static U *__thiscall tormentil_spot(U self, U *room) { h6_note<0xb354d0>(self); for (U k = 0; k < 3; k++) room[k] = dev_next(); return room; }
static void tormentil_mate(Rng &r) {
    strewn_args(r, 2), betony_grid(r, 1), nt_handles(), arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(0x14100) : 0, rpv_global(0x13d0038) = aspen_or_none(r, 0x14000), rpv_global(0x13ce968) = 0, *arena<U>(0x144e4) = ic_p(0x14600), *arena<float>(0x14610) = r.real(-1, 8), apt_byte(r, AU_A + 0xfd, 1);
    rpq_table(0x14000, swift_table(0), {{4, (void *)tormentil_found}, AUV(0x14, 7003474, AuAny, AuW, AuIn<4>), AUV(0x18, 7003475, AuAny, AuW, AuIn<3>), AUV(0x1c, 7003476, AuAny, AuW, AuW)});
}
// a piece as time goes on
static float __fastcall tormentil_away(const U *eye, const U *a, const U *b) { dev_note(0xcdb390, eye[0]); for (U k = 0; k < 3; k++) dev_note(0xcdb390, eye[k]), dev_note(0xcdb390, a[k]), dev_note(0xcdb390, b[k]); return (float)(dev_next() % 5); }
static void tormentil_piece(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<float>(0x14000) = tarragon_float(r, 1), rpv_global(0x130b5c8) = 0, rpv_global(0x12f537c) = 0, rpv_global(0x133a0f4) = r.next(), *(float *)(uintptr_t)0x10ee9e0 = tarragon_float(r, 1);
    swift_ref(r, IC_SELF + 0x94, 0x14, r.range(0, 3) ? ic_p(0x14100) : 0, 0, 0), swift_ref(r, IC_SELF + 0x1fc, 0x14, r.range(0, 1) ? ic_p(0x14200) : 0, 0, 1), rpv_global(0x13429a8) = aspen_or_none(r, 0x14300), *arena<U>(0x14348) = r.range(0, 1) ? ic_p(0x14600) : 0;
    apt_byte(r, IC_SELF + 0x218, 1), ic_self(0x21c) = (U)r.range(3, 5), ic_self(0x224) = (U)r.range(-2, 5), ic_self(0x228) = (U)r.range(1, 2), au_floats(r, IC_SELF + 0x1c0, IC_SELF + 0x1c4, 9), au_floats(r, IC_SELF + 0x22c, IC_SELF + 0x234, 9), apt_byte(r, IC_SELF + 0x234, 1), apt_byte(r, IC_SELF + 0x190, 1);
    ic_self(0x2b0) = (U)r.range(0, 3), ic_self(0x2b4) = ic_p(0x14b00), *arena<float>(0x14b24) = tarragon_float(r, 1), ic_self(0x2fc) = aspen_or_none(r, 0x14b80), ic_self(0x390) = r.range(0, 3) ? 4 : 1, *arena<float>(IC_SELF + 0x394) = tarragon_float(r, 1);
    rpq_table(IC_SELF + 0x40, swift_table(0), {AUV(0x94, 7003477, AuAt<0x14a00>, AuW)}), *arena<U>(0x14a10) = r.range(0, 1) ? (U)r.range(0x49, 0x4d) : (U)r.range(0x5c, 0x60);
    apt_byte(r, 0x1486c + 0x800, 1), *arena<float>(0x14864 + 0x800) = rpx_float(), apt_byte(r, 0x1495c, 2);
}
// a compass
static void tormentil_compass(Rng &r) { strewn_args(r, 0), sweetflag_window(r, IC_SELF), rpv_global(0x13ce434) = 0, swift_ref(r, IC_SELF + 0xf0, 0x14, r.range(0, 9) ? ic_p(0x14000) : 0), *arena<float>(IC_SELF + 0x118) = r.range(0, 3) ? r.real(-4, 4) : 0; }
// riders
static U __thiscall tormentil_longer(U *list, U many) { return h6_note<0x50cbb0>(0, list[1], many), list[0] = ic_p(0x15000), list[1] = dev_next() % 3 ? many : dev_next() % 3 + 1, dev_next(); }
static U __thiscall tormentil_seats(U self, U which) { return h6_note<0x518300>(self, which), which % 9 == 7 ? 0 : ic_p(0x14000 + which % 9 * 0x40); }
static U __fastcall tormentil_somebody(U seat) { const U which = (seat - ic_p(0x14300)) / 0x100; return dev_note(0x4d1840, seat), which == 5 ? 0 : ic_p(0x15800 + which % 8 * 0x200); }
static U __thiscall tormentil_posed(U self, U *to, U seat) { h6_note<7003478>(self, seat); for (U k = 0; k < 16; k++) to[k] = dev_next(); return dev_next(); }
static void tormentil_riders(Rng &r) {
    strewn_args(r, 0), rpv_global(0x12f50ec) = r.next() | (U)r.range(0, 1), rpv_global(0x12f50e4) = ic_p(0x15000), rpv_global(0x12f50e8) = (U)r.range(1, 8), rpv_global(0x12f537c) = 0, rpv_global(0x12f5300) = 0, rpv_global(0x12f515c) = 0, rpv_global(0x134297c) = aspen_or_none(r, 0x17000);
    ic_self(0x7b4) = (U)r.range(-1, 8), swift_ref(r, IC_SELF + 0x168, 0x14, ic_p(0x17100)), ic_self(0x310) = ic_p(0x17200), ic_self(0x314) = (U)r.range(0, 4), apt_set(IC_SELF + 0x280, (uint8_t)r.range(1, 255)), au_floats(r, IC_SELF + 0x260, IC_SELF + 0x26c, 9), ic_self(0x414) = ic_p(0x17300);
    apt_set(0x17309, (uint8_t)r.range(0, 3)), *arena<float>(0x17420) = r.range(0, 4) ? r.real(-3, 3) : -999.95f;
    for (U k = 0; k < 9; k++) swift_ref(r, 0x1400c + k * 0x40, 0x14, r.range(0, 9) ? ic_p(0x14300 + k * 0x100) : 0, 0, k + 1);
    for (U k = 0; k < 4; k++) swift_ref(r, 0x17200 + k * 0x1c, 0x14, ic_p(0x17500 + k * 0x10), 0, k + 10), *arena<U>(0x17634 + k * 0x10) = r.range(0, 1) ? r.next() : 0;
    for (U k = 0; k < 8; k++) *arena<U>(0x15990 + k * 0x200) = r.range(0, 5) ? 8 : 7, *arena<U>(0x15994 + k * 0x200) = r.range(0, 5) ? r.next() : ~0u, rpq_table(0x15800 + k * 0x200, swift_table(0), {AUV(0xc8, 7003479, AuAny, AuW)});
    rpq_table(0x16800, swift_table(1), {{0x94, (void *)tormentil_posed}}), *arena<U>(0x16800 + 0x6f4) = ic_p(0x17700), *arena<U>(0x17858) = r.range(0, 2) ? 2 : 1, apt_set(0x17900, (uint8_t)(r.range(0, 1) ? 0x13 : 0x15)), apt_set(0x17901, (uint8_t)r.range(0, 3));
}
static float *__fastcall tormentil_middle(U self) { dev_note(0xae1850, self); for (U k = 0; k < 4; k++) *arena<float>(0x14680 + k * 4) = rpx_float() / 9; return arena<float>(0x14680); }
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
            {0xadb3a0, tormentil_stream, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(arena<void>(TORMENTIL_LONG), *arena<U>(0x60)), 0u; }, {all_there, chance, {0xad88e0, (void *)tormentil_rate}, AUC(6c1da0, AuAt<0x14200>), AU(6bce00, AuAny, AuW, AuW, AuW, AuW, AuW), AU(9883d0, AuMaybe<0x14700>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, AU(7b5010, AuAny, AuW, AuW), AU(accdc0, AuAt<0x14600>, AuW), {0xae1850, (void *)tormentil_middle}, {0xad8aa0, (void *)tormentil_colour}, {0xae1b40, (void *)tormentil_point}, {0xbfb0b0, (void *)samphire_swung}, {0xada9c0, (void *)tormentil_hit}}, {0x13ce508, 0x13ce55c, 0x1341354, 0x1306cd0, 0x1305dd8}, 20000},
            {0x56b690, tormentil_driven, nothing, {AU(564420, AuAt<0x14c00>, AuW), AU(bb41f0, BasilSo, AuW), AU(5a15c0, AuFloat, AuW), AU(5dbcd0, AuAny, AuW, AuInOut<1>), AU(5d37d0, AuFloat, AuW)}, {0x12f5544, 0x12f54e0, 0x10ee8f0}, 40000},
            {0x4d56a0, tormentil_rides, answers_of, {AU(59b030, AuAt<0x14c00>, AuW), AU(4d45c0, AuUpTo<4>, AuW), {0x5da220, (void *)samphire_where}, {0x4d4650, (void *)tormentil_ridden}, AU(4d50a0, AuAny, AuW)}, {0x12f5544, 0x12f54e0, 0x12f5300}, 40000},
            {0x5cb500, tormentil_dug, nothing, {all_there, known, BETONY_LAND, {0x843900, (void *)rpg_place}, AU(afd9d0, AuAny, AuW, AuW), AUC(bce000, AuAny, AuW), AU(af7890, AuAny, AuW, AuW), AU(af7830, AuAny, AuW, AuW), {0x5c79a0, (void *)tormentil_ends}, {0x8bcc90, (void *)tormentil_cell}, AU(5ca9a0, BasilSo, AuW, AuW, AuW), AU(afd7f0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(afa080, AuAny, AuW, AuW, AuW, AuW)}, {0x1311650, 0x13ce668, 0x13ce65c, 0x13ce664, 0x12f5608}, 20000},
            {0x509c50, tormentil_seat, given, {AU(a7a100, AuAny, AuW), AU(a79ee0, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(4779c0, AuAt<0x14700>), AU(54c410, AuAny, AuW, AuW), AU(518490, AuAny, AuW, AuW), AU(54f880, AuAny, AuW, AuW, AuW), AUC(40e3f0, AuAt<0x14500>), AUC(477b20, AuAt<0x14780>), AU(a70400, AuAny, AuW, AuIn<3>, AuW, AuW), AU(5094b0, BasilMostly, AuW), AU(505f40, BasilSo, AuW), AU(54f670, AuAny, AuW, AuW, AuW, AuW), AUC(ddedd7, AuUpTo<0x8000>), AUC(40a090, AuAt<0x14b00>), known}, {0x12f50d4}, 60000},
            {0xb180c0, tormentil_mate, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {all_there, known, handle, unlinked, BETONY_LAND, AUC(b79110, AuAt<0x14000>), {0xb448b0, (void *)tormentil_placed}, {0x8bcc90, (void *)tormentil_cell}, {0xb354d0, (void *)tormentil_spot}, AU(b44910, AuAt<0x14400>, AuW), AU(b17c70, AuFirst, AuW, AuW, AuW, AuW), {0x44e540, (void *)&auc_assigned<0x44e540>}, AU(b34b80, AuUpTo<5>, AuW), AU(b34b10, AuUpTo<5>, AuW), AU(b37ca0, AuAny, AuW), AU(b17c50, AuUpTo<3>, AuW)}, {0x1311650, 0x13d0038, 0x13ce968}, 20000},
            {0x5cd4f0, tormentil_piece, given, {AU(5c9640, AuAny, AuW, AuW), AU(5c1070, AuAny, AuW), AU(5bffe0, AuAt<0x14800>, AuW), AU(5d4940, AuAt<0x14800>, AuW), AU(82f710, AuAny, AuW, AuW), AU(55f590, AuFloat, AuW), AU(5657b0, AuFloat, AuW), AU(bc78f0, AuFloat, AuW), AU(5dbc60, BasilSo, AuW, AuW, AuW, AuW, AuW), AU(5cc680, AuAny, AuW, AuW), AU(5c1330, BasilSo, AuW), AU(5cbe70, AuAny, AuW, AuW), AU(5c1770, AuFloat, AuW), AU(5c17f0, AuFloat, AuW), AUC(a63450, AuAt<0x14300>), {0xcdb390, (void *)tormentil_away}, AU(916240, AuAny, AuW, AuW), AU(5be200, AuAny, AuW, AuB), AU(582390, AuAny, AuW, AuW), AU(5ca270, AuAny, AuW, AuW), AU(5c1410, AuAny, AuW, AuW)}, {0x130b5c8, 0x12f537c, 0x133a0f4, 0x10ee9e0, 0x13429a8}, 40000},
            {0xacfdb0, tormentil_compass, nothing, {AU(6ace50, AuAny, AuW), AUC(402f70, AuAny), {0x695e80, (void *)samphire_line}, {0xbfb0b0, (void *)samphire_swung}}, {0x13ce434}, 20000},
            {0x523a00, tormentil_riders, nothing, {AU(523910, AuAny, AuW, AuW), AUC(ddc870, AuAny, AuW), AU(560f80, AuAt<0x16800>, AuW), {0x518300, (void *)tormentil_seats}, {0x4d1840, (void *)tormentil_somebody}, {0x50cbb0, (void *)tormentil_longer}, AU(bb4280, AuFirst, AuW), AU(bb3e70, AuAt<0x17900>, AuW), AUC(a5de40, AuAt<0x17000>), AU(7cfcc0, AuAny, AuW, AuIn<3>, AuW, AuW, AuW, AuW, AuW), AU(7cfbe0, AuAny, AuW, AuIn<3>, AuW, AuW, AuW, AuW)}, {0x12f50ec, 0x12f50e4, 0x12f50e8, 0x12f537c, 0x12f5300, 0x12f515c, 0x134297c}, 20000},
        });
    }
#endif
