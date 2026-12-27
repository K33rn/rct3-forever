// Twenty functions: lights that wander, pictures, a tree of windows, animals let in, crates, lamps, water, crossings, points along a line, trainers, squares let through, keepers, a camera, animals taken away,
// acts, glows, rides looked at, shows, mounts, hunger (forever/src/rewrite/repeats_zzzzzze.cpp).
#if EQUIV_PART == 1
template <U AT> static void betony_class(Rng &r, U object, U table, std::vector<std::pair<U, void *>> more, U which) { tarn_class<AT>(r, object, swift_table(table), more, which, 0), *arena<U>(AT + 0x18) = 7; }
static void betony_rows(U *turn) { for (U k = 0; k < 11; k++) if (k % 4 != 3) ((float *)turn)[k] = rpx_float(); }
template <U AT> static U __thiscall betony_square(U *turn, const U *a, const U *b) { for (U k = 0; k < 3; k++) dev_note(AT, a[k]), dev_note(AT, b[k]); return betony_rows(turn), dev_next(); }
template <U AT> static U __thiscall betony_twist(U *turn, U by) { dev_note(AT, by); for (U k = 0; k < 11; k++) if (k % 4 != 3) dev_note(AT, turn[k]); return dev_note(AT, turn[12]), betony_rows(turn), turn[12] = 99 + dev_next() % 3, dev_next(); }
static U __thiscall betony_from_up(U *turn, const U *up) { for (U k = 0; k < 3; k++) dev_note(0xbed120, up[k]); return betony_rows(turn), dev_next(); }
static U __thiscall betony_turned(U self, const U *turn) { h6_note<0x9d5040>(self), dev_note(0x9d5040, turn[12]); for (U k = 0; k < 11; k++) if (k % 4 != 3) dev_note(0x9d5040, turn[k]); return dev_next(); }
template <U AT, U MANY, class... A> static float *__thiscall betony_point(U self, float *to, A... a) { h6_note<AT>(self, a...); for (U k = 0; k < MANY; k++) to[k] = rpx_float(); return to; }
template <U AT, U THERE> static U __thiscall betony_grown(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), list[0] = ic_p(THERE), list[1] = many, dev_next(); }
static U __thiscall betony_same(U **one, U **other) { return nb_note(0xbce970, *one), nb_note(0xbce971, *other), dev_next() % 3 ? dev_next() | 1 : 0; }
static U __thiscall betony_land(U *self, U a, U b, U c) { return h6_note<0x8d63a0>((U)(uintptr_t)self, a, b, c), rpv_global(0x1311650) = (U)(uintptr_t)self, self[0x54 / 4] = ic_p(0x14c00), dev_next(); }
static void betony_grid(Rng &r, int least) { rpv_global(0x1311650) = aspen_or_none(r, 0x14b00), *arena<U>(0x14b54) = ic_p(0x14c00), apt_set(0x14c04, (uint8_t)r.range(least, 9)), apt_set(0x14c05, (uint8_t)r.range(least, 9)), au_floats(r, 0x14c0c, 0x14c1c, 9); }
static void betony_park(Rng &r, int least, int most) { *arena<U>(0x14264) = (U)r.range(3, 9), *arena<U>(0x14268) = (U)r.range(3, 9), *arena<U>(0x1426c) = ic_p(0x18000); for (U k = 0; k < 90; k++) *arena<U>(0x18000 + k * 0x18) = (U)r.range(least, most); }
struct BetonyRef { U words[5]; };
#define BETONY_LAND {0x8d63a0, (void *)betony_land}, AU(8d41b0, AuAny, AuW, AuW, AuW)
// lights, pictures
static void betony_lights(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), rpv_global(0x12f4b54) = 0, rpv_global(0x13417cc) = 1, betony_class<0x10e00>(r, 0x15000, 0, {}, 1), betony_class<0x10e80>(r, 0x15400, 1, {}, 2);
    ic_self(0x48) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 9) ? ic_p(0x15000) : 0, *arena<U>(0x1c04c) = ic_p(0x15400), *arena<U>(0x1c08c) = 0, ic_self(0x58) = ic_p(0x14000), ic_self(0x5c) = (U)r.range(0, 3), ic_self(0x60) = ic_p(0x14100), ic_self(0x68) = ic_p(0x14200), ic_self(0x74) = ic_p(r.range(0, 3) ? 0x1c040 : 0x1c080);
    *arena<U>(0x14484) = ic_p(0x14600), *arena<U>(0x14708) = (U)r.range(0, 5), au_floats(r, 0x14520, 0x1452c, 90);
    for (U k = 0; k < 3; k++) *arena<U>(0x14004 + k * 0x14) = ic_p(r.range(0, 5) ? 0x1c040 : 0x1c080), *arena<float>(0x14100 + k * 4) = tarragon_float(r, 1), *arena<U>(0x14200 + k * 4) = (U)r.range(0, 4);
}
static U *__thiscall betony_named(U self, U *to, U one) { return h6_note<0xae16a0>(self, one), *to = wordy_any(), to; }
static void betony_pictures(Rng &r) {
    strewn_args(r, 0), nt_handles(), sweetflag_window(r, IC_SELF), rpv_global(0x12f84c8) = aspen_or_none(r, 0x14e00), rpv_global(0x13ce548) = ic_p(0x14000), rpv_global(0x13ce570) = 0, betony_class<0x10e00>(r, 0x15000, 0, {}, 1), *arena<U>(0x14000) = ic_p(0x14100), *arena<U>(0x14004) = (U)r.range(0, 8), ic_self(0xe8) = aspen_or_none(r, 0x14900);
    for (U k = 0; k < 3; k++) *arena<U>(0x15000 + k * 0x100) = ic_p(swift_table(0));
    for (U k = 0; k < 8; k++) tarragon_ref(r, 0x14100 + k * 0x1c, k % 3, r.range(0, 4) ? 0x15000 + k % 3 * 0x100 : 0);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = ic_p(0x15000 + k * 0x100);
}
// a tree of windows
static U *__fastcall betony_letters(U *to, const char *start, U **text) { return borage_note(0x403ce0, start), nb_note(0x403ce0, *text), *to = wordy_any(), to; }
static U *__thiscall betony_titled(U *to, U **kind, U owner, U names) { return nb_note(0x6a39d0, *kind), h6_note<0x6a39d0>(owner, names), *to = wordy_any(), to; }
static U __thiscall betony_root(U room, U none, U **name, U self, U *also) { return h6_note<0x9aa8a0>(room, none, self), nb_note(0x9aa8a0, *name), nb_note(0x9aa8a0, also), ic_p(0x14900); }
static U __thiscall betony_branch(U room, U a, U b, U self, U *name, U how) { return h6_note<0x9abd00>(room, a, b, self, how), nb_note(0x9abd00, name), dev_next(); }
static void betony_tree(Rng &r) {
    strewn_args(r, 2), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 400), *arena<float>(0x64) = tarragon_float(r, 400) - 50, rpv_global(0x12f83f0) = ic_p(0x14000), sweetflag_window(r, 0x14000), *arena<float>(0x14084) += 300, *arena<float>(0x14088) += 300, sweetflag_window(r, IC_SELF), rpv_global(0x1341410) = r.next(), rpv_global(0x13ce600) = 0, betony_class<0x10e00>(r, 0x15000, 0, {}, 1);
    ic_self(0x124) = (U)r.range(0, 3), ic_self(0x120) = ic_self(0x124) || r.range(0, 1) ? ic_p(0x14200) : 0, ic_self(0xf4) = r.range(0, 1) ? 4 : (U)r.range(0, 3), ic_self(0xf0) = ic_p(0x14340), ic_self(0xe4) = ic_p(0x14400), *arena<U>(0x144f4) = aspen_or_none(r, 0x14500), *arena<U>(0x14654) = ic_p(0x14700), *arena<U>(0x14658) = (U)r.range(0, 3), *arena<U>(0x14800) = wordy_any(), *arena<U>(0x1434c) = comfrey_thing(r, 0x15600);
    for (U k = 0; k < 3; k++) *arena<U>(0x14200 + k * 4) = comfrey_thing(r, 0x15800 + k * 0x40), tarragon_ref(r, 0x14700 + k * 0x1c, k, r.range(0, 4) ? 0x15000 : 0);
    rpq_table(0x14900, swift_table(1), {AUV(0xe4, 7003350, AuAny, AuW)});
}
// animals let in, crates
static U *__fastcall betony_kinds(U *all) { return dev_note(0x6c3be0, 1), all[0] = dev_next(), all[2] = dev_next() % 5, all[1] = all[2] || dev_next() % 2 ? ic_p(0x14000) : 0, all; }
static void betony_animals(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(-1, 3), betony_grid(r, 3), betony_park(r, -1, 1), rpq_table(0x15400, swift_table(0), {AUV(0, 7003351, AuAny, AuW, AuW)});
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 4);
}
static U __thiscall betony_grey(U *to, U a, U b, U c, U d) { return h6_note<0x402c40>(a, b, c, d), *to = dev_next(), (U)(uintptr_t)to & 0; }
static void betony_crate(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x13ce968) = 0, betony_class<0x10e00>(r, 0x15000, 0, {}, 1), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7003352, AuAny, AuW, AuW)}), ic_self(0xb4) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 9) ? ic_p(0x15000) : 0, apt_byte(r, IC_SELF + 0xc9, 1), ic_self(0xc4) = (U)r.range(0, 6), rpv_global(0x10ed780) = (U)r.range(-1, 2), au_floats(r, IC_SELF + 0xf0, IC_SELF + 0xfc, 90), au_floats(r, 0x14900, 0x14940, 9);
    *arena<U>(0x144f4) = ic_p(0x14500), *arena<U>(0x14500) = ic_p(0x14600), *arena<U>(0x14600) = 1, *arena<U>(0x14608) = ic_p(0x14700);
}
// lamps, water
static void betony_lamps(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), ic_self(0x98) = ic_p(0x14000), ic_self(0x9c) = (U)r.range(0, 5), ic_self(0x54) = ic_p(0x15000);
    for (U k = 0; k < 8; k++) *arena<U>(0x15008 + k * 0x30) = ic_p(0x15400 + k * 0x80);
}
static void betony_water(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<float>(0x1400c) = tarragon_float(r, 1), ic_self(0x28) = ic_p(0x14100), ic_self(0x2c) = (U)r.range(0, 3), ic_self(0x34) = r.range(0, 5) ? 7 : 3, rpv_global(0x13ce3bc) = 0, betony_class<0x10e00>(r, 0x15000, 0, {}, 1), tarragon_ref(r, IC_SELF + 8, 0, r.range(0, 9) ? 0x15000 : 0), *arena<U>(0x15128) = (U)r.range(-3, 90), *arena<U>(0x1512c) = (U)r.range(-3, 90);
    au_floats(r, 0x14458, 0x14460, 9), *arena<float>(0x14460) = tarragon_float(r, 9), *arena<float>(0x14464) = 1 + tarragon_float(r, 9), rpv_global(0x1106c54) = aspen_or_none(r, 0x14500), *arena<float>(0x14548) = tarragon_float(r, 900), *arena<float>(0x14648) = tarragon_float(r, 900), ic_self(0x24) = r.range(0, 1) ? 1u << r.range(0, 3) : (U)r.range(0, 9), betony_grid(r, 1), rpv_global(0x13cdfe4) = r.next();
    for (U k = 0; k < 3; k++) lovage_ref(0x14100 + k * 0x1c, 0x1c040 + k % 2 * 0x40, k), *arena<float>(0x14114 + k * 0x1c) = tarragon_float(r, 1);
    *arena<U>(0x1c04c) = aspen_or_none(r, 0x15400), *arena<U>(0x1c08c) = aspen_or_none(r, 0x15400);
}
// a crossing
static U *__fastcall betony_goal(U *goal) { return dev_note(0x73d7f0, 1), feels_joined(goal, ic_p(0x1c040)), ((uint8_t *)goal)[0x61] = 0, goal; }
static U __thiscall betony_door(U self, float *to, U is_far) { h6_note<0xb16010>(self, is_far); for (U k = 0; k < 16; k++) to[k] = (float)((int)(dev_next() % 7) - 3) * 0.7f; return dev_next(); }
static U __thiscall betony_walk(U self, const U *goal, U a, U b) { h6_note<0xb169a0>(self, a, b), dev_note(0xb169a0, ((const uint8_t *)goal)[0x61]); for (U k = 0; k < 16; k++) dev_note(0xb169a0, goal[8 + k]); return dev_next(); }
static void betony_crossing(Rng &r) { strewn_args(r, 1), nt_handles(), ic_self(0x78) = (U)(r.range(0, 3) ? r.range(1, 4) : r.range(0, 7)), au_floats(r, 0x14900, 0x14940, 3), rpv_global(0x1306c68) = aspen_or_none(r, 0x14100), rpq_table(0x14a00, swift_table(0), {{0xe0, (void *)borage_rider}}); }
// points along
static U *__fastcall betony_none(U *points) { return dev_note(0x581220, 1), points[0] = points[1] = points[2] = points[3] = 0, points; }
static U __thiscall betony_points(U piece, U *points) { return h6_note<0x5bf3c0>(piece), *(uint8_t *)points = dev_next() % 5 != 0, points[1] = dev_next() % 4 ? ic_p(0x14100 + dev_next() % 3 * 0x10) : 0, dev_next(); }
static U __thiscall betony_copied(U to, const U *from) { return h6_note<0x423fb0>(to, from[0]), dev_next(); }
static U __thiscall betony_joined(U self, const U *a, U a_long, const U *b, U b_long, U along, U a_turned, U b_turned, U to) { return h6_note<0x5e10c0>(self, a[0] & 0xff, a[1], a_long, b[0] & 0xff, b[1], b_long), h6_note<0x5e10c0>(along, a_turned & 0xff, b_turned & 0xff, to), dev_next(); }
static void betony_along(Rng &r) {
    strewn_args(r, 3), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 9), arena<U>(0x60)[2] = ic_p(0x14000), rpv_global(0x12f5608) = 0, betony_class<0x10e00>(r, 0x15000, 0, {}, 1), *arena<U>(0x15400) = *arena<U>(0x15800) = ic_p(swift_table(0)), tarragon_ref(r, 0x15174, 1, r.range(0, 4) ? 0x15400 : 0), tarragon_ref(r, 0x15158, 2, r.range(0, 4) ? 0x15800 : 0);
    for (U k = 0; k < 3; k++) apt_byte(r, 0x15234 + k * 0x400, 1);
}
// a trainer
static float __fastcall betony_low(U kind, U which, U how) { return h6_note<0x7b05e0>(kind, which, how), rpx_float(); }
static U __thiscall betony_way(U *way, U many) { return h6_note<0x7e5110>((U)(uintptr_t)way, many), way[0] = ic_p(0x14800), dev_next(); }
static void betony_trainer(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), ic_self(0x130) = r.range(0, 9) ? ic_p(0x14000) : 0, *arena<U>(0x140ac) = (U)r.range(-1, 3), au_floats(r, 0x14010, 0x14050, 9), apt_byte(r, IC_SELF + 0x174, 1), *arena<float>(IC_SELF + 0x16c) = tarragon_float(r, 60), *arena<float>(IC_SELF + 0x170) = tarragon_float(r, 1), au_floats(r, IC_SELF + 0x154, IC_SELF + 0x16c, 9);
    ic_self(0x138) = ic_p(0x1c000), *arena<U>(0x1c00c) = aspen_or_none(r, 0x15400), rpv_global(0x12f56d4) = ic_p(r.range(0, 1) ? IC_SELF : 0x15800), rpv_global(0x13429a8) = aspen_or_none(r, 0x14400), *arena<U>(0x14448) = aspen_or_none(r, 0x14500), *arena<U>(0x14648) = aspen_or_none(r, 0x14500), apt_set(0x15120, (uint8_t)(r.range(0, 1) ? 8 : r.range(0, 12))), rpq_table(IC_SELF, swift_table(0), {AUV(0xfc, 7003353, AuAny, AuW)});
    if (r.range(0, 1)) apt_set<uint8_t>(IC_SELF + 0x174, 0), *arena<float>(IC_SELF + 0x16c) += 25;
}
// a square lets through, a keeper
static U __thiscall betony_heights(U self, U x, U z, float *low, float *high) { return h6_note<0x8bcf80>(self, x, z), *low = (float)(dev_next() % 90) / 9, *high = *low + (float)(dev_next() % 24) / 9, dev_next(); }
static U __thiscall betony_first(U *self, const U *kinds, const U *least, U x, U z) { return h6_note<0x4913e0>(kinds[0], kinds[1], least[0], least[1], x, z), self[0] = 0x428, dev_next(); }
static U __thiscall betony_second(U *self, U x, U z, const U *kinds, const U *least) { return h6_note<0x492290>(kinds[0], kinds[1], least[0], least[1], x, z), self[0] = 0x228, dev_next(); }
static U __thiscall betony_looked(U self, const U *from, const U *to, U *its) { h6_note<0x48c5d0>(self, its[0]); for (U k = 0; k < 3; k++) dev_note(0x48c5d0, from[k]), dev_note(0x48c5d0, to[k]); return ((uint8_t *)its)[its[0]] = dev_next() % 2, dev_next(); }
static void betony_through(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(r.range(0, 5) ? 0 : -2, 7), arena<U>(0x60)[1] = (U)r.range(r.range(0, 5) ? 0 : -2, 7), betony_grid(r, 5), rpv_global(0x12f4634) = aspen_or_none(r, 0x14200), rpv_global(0x130625c) = aspen_or_none(r, 0x14300), apt_set(0x14e8b, (uint8_t)r.range(1, 3)); }
struct BetonyThree { typedef U T; static U out(U) { return dev_next() % 5 ? 3 : dev_next() % 5; } };
static U __thiscall betony_where(U self, U x, U z, uint8_t *a, uint8_t *b) { return h6_note<0x8bcc90>(self, x, z), *a = (uint8_t)(dev_next() % 6), *b = (uint8_t)(dev_next() % 6), dev_next(); }
template <U AT, U THERE> static U __fastcall betony_one_of_two(U self) { return h6_note<AT>(self), ic_p(THERE + dev_next() % 2 * 0x80); }
struct BetonyPen { typedef U T; static U out(U) { return dev_next() % 9 ? dev_next() % 2 : ~0u; } };
static void betony_keeper(Rng &r) {
    static const uint8_t KINDS[] = {4, 6, 7, 10, 11, 3, 20, 0};
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x15000), betony_grid(r, 3), betony_park(r, 0, 1), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 9), rpq_table(0x14300, swift_table(0), {AUV(0x30, 7003354, BetonyThree, AuW)}), apt_set(IC_SELF + 0x120, (uint8_t)(r.range(0, 5) ? KINDS[r.range(0, 7)] : r.range(3, 13))), *arena<U>(0x1444c) = (U)r.range(0, 5), *arena<U>(0x144cc) = (U)r.range(0, 5), ic_self(0x190) = r.range(0, 2) ? 0x106 : (U)r.range(0, 9), au_floats(r, 0x14830, 0x1483c, 9), au_floats(r, 0x148b0, 0x148bc, 9);
    lovage_ref(IC_SELF + 0x1bc, 0x1c040, 0), *arena<U>(0x1c04c) = r.range(0, 5) ? ic_p(0x15400) : 0, rpq_table(IC_SELF, swift_table(1), {AUV(0x94, 7003355, BasilSo, AuW)});
}
// a camera
static void betony_camera(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[1] = ic_p(0x14000), au_floats(r, 0x14008, 0x14030, 2), *arena<U>(0x14038) = (U)r.range(0, 3), apt_byte(r, 0x14044, 1), ic_self(4) = ic_p(0x14200), apt_byte(r, 0x143a7, 1), au_floats(r, IC_SELF + 0x10, IC_SELF + 0x28, 9);
    if (r.range(0, 2) == 0) for (U at : {0x14010u, 0x14014u, 0x14028u, 0x1402cu}) *arena<float>(at) = r.range(0, 9) ? 0 : 0.05f;
}
// an animal taken away
static U __thiscall betony_over(U *self, U rays, U *its, const U *least, const U *most) { return h6_note<0x488290>(rays, (U)(its - self), least[0], least[1], most[0], most[1]), self[10] = ~0u, dev_next(); }
static U __thiscall betony_is_over(U self, const U *from, const U *to, U *its) { h6_note<0x48c5d0>(self, its[0], its[10] & 0xff); for (U k = 0; k < 3; k++) dev_note(0x48c5d0, from[k]), dev_note(0x48c5d0, to[k]); return *(uint8_t *)&its[10] = dev_next() % 5 == 0, dev_next(); }
struct BetonyOther { typedef U T; static U out(U) { return dev_next() % 5 ? ic_p(0x15000) : ic_p(IC_SELF); } };
static void __thiscall betony_name(U self, U *to) { h6_note<7003356>(self), *to = wordy_any(); }
static U __fastcall betony_message(U name, U none, BetonyRef who, U *text) { return h6_note<0x6205a0>(name, none), nt_plain_gone(who.words), nb_note(0x6205a0, text), dev_next(); }
static void betony_taken(Rng &r) { strewn_args(r, 0), nt_handles(), betony_grid(r, 1), *arena<U>(0x140c4) = r.range(0, 3) ? 5 : (U)r.range(0, 6), au_floats(r, 0x14930, 0x1493c, 90), rpv_global(0x12f4634) = aspen_or_none(r, 0x14200), rpv_global(0x13ceee8) = r.next(), *(float *)(uintptr_t)0x10ec7c8 = 20 + tarragon_float(r, 90), rpq_table(IC_SELF + 0xb8, swift_table(0), {{0, (void *)betony_name}}); }
// an act
static U __thiscall betony_news(U self, const U *news) { h6_note<0x7b5010>(self, news[0], news[1], news[2], news[3]); if (news[0] == 0xf6c128) h6_note<0x7b5010>(news[4], news[5], news[6], news[8], news[9], news[10] & 0xff); return dev_next(); }
static void betony_act(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x130654c) = 0, betony_class<0x10e00>(r, 0x15000, 0, {}, 1), ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = aspen_or_none(r, 0x15000), rpv_global(0x1306cd0) = aspen_or_none(r, 0x14100), apt_byte(r, IC_SELF + 0x508, 1), apt_byte(r, IC_SELF + 0x509, 1), ic_self(0x504) = (U)r.range(0, 6), ic_self(0xb8) = r.range(0, 3) ? (U)r.range(0, 0x30) : 0xef, *arena<float>(IC_SELF + 0xbc) = tarragon_float(r, 4), *arena<float>(IC_SELF + 0x4dc) = tarragon_float(r, 9), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), au_floats(r, 0x15080, 0x1508c, 90);
    rpq_table(IC_SELF, swift_table(1), {AUV(0x13c, 7003357, AuAny, AuW)});
}
// glows, a ride looked at
static void betony_glows(Rng &r) {
    strewn_args(r, 1), rpv_global(0x13d0db8) = ic_p(0x14f00), rpq_table(0x14f00, swift_table(0), {AUV(0xa0, 7003358, AuAny, AuW, AuW), AUV(0xa4, 7003359, AuAny, AuW, AuW, AuW), AUV(0xac, 7003360, AuAny, AuW, AuW, AuW)}), ic_self(0x14) = (U)r.range(0, 5), ic_self(0xc) = ic_p(0x15000), ic_self(0x18) = (U)r.range(0, 4), rpv_global(0x1103c58) = ic_p(0x14000), rpv_global(0x13d0e34) = r.next(), au_floats(r, 0x14408, 0x14438, 1);
    for (U k = 0; k < 4; k++) apt_byte(r, 0x15000 + k * 0x50, 2), au_floats(r, 0x15010 + k * 0x50, 0x15044 + k * 0x50, 1);
}
static void betony_ride(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x140b4) = (U)r.range(0, 7), *arena<U>(0x140bc) = (U)r.range(-2, 5), ic_self(0x1bc) = (U)r.range(0, 4), ic_self(0x1b8) = ic_p(0x14200), rpv_global(0x130bbec) = 0, rpv_global(0x130b5c8) = 1, betony_class<0x10e00>(r, 0x15000, 0, {}, 1), betony_class<0x10e80>(r, 0x15400, 1, {}, 2), tarragon_ref(r, IC_SELF + 0x1ec, 0, 0x15000), tarragon_ref(r, 0x15094, 1, 0x15400), *arena<U>(0x15484) = ic_p(0x14400), rpq_table(0x14408, swift_table(2), {{8, (void *)&betony_point<7003361, 16, U>}}), au_floats(r, 0x154f0, 0x15530, 90);
}
// a show, a mount, hunger
static void betony_show(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x130abd4) = 0, rpv_global(0x1306154) = 1, rpv_global(0x130abd8) = ic_p(0x14000), *arena<U>(0x14000) = (U)r.range(0, 9), apt_set(IC_SELF + 0x6c, (uint8_t)r.range(0, 9)), betony_class<0x10e00>(r, 0x15000, 0, {}, 1), betony_class<0x10e80>(r, 0x15800, 1, {}, 2), ic_self(0x74) = ic_p(0x1c000), *arena<U>(0x1c00c) = aspen_or_none(r, 0x15000), tarragon_ref(r, IC_SELF + 0x84, 1, r.range(0, 2) ? 0x15800 : 0), ic_self(0x140) = (U)r.range(-1, 4), apt_byte(r, IC_SELF + 0x138, 1);
    for (U k : {0xd4u, 0x104u, 0x108u, 0x110u}) *arena<float>(IC_SELF + k) = tarragon_float(r, 2);
    *arena<float>(IC_SELF + 0x134) = tarragon_float(r, 9000), rpv_global(0x1106c54) = aspen_or_none(r, 0x14100), *arena<float>(0x14148) = tarragon_float(r, 9000), *arena<float>(0x14248) = tarragon_float(r, 9000);
}
static void betony_mount(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), au_floats(r, 0x14140, 0x1414c, 1), ic_self(0xa4) = ic_p(0x14400), au_floats(r, 0x14490, 0x1449c, 90); if (r.range(0, 5) == 0) *arena<float>(0x14140) = *arena<float>(0x14148) = 0; }
static U *__fastcall betony_lower(U *to, U name) { static const char *const NAMES[] = {"hungry joe", "mustafa p", "guest", ""}; return h6_note<0xcd27d0>(name), *to = wordy_text(NAMES[*arena<U>(0x64) % 4]), to; }
static void betony_hunger(Rng &r) { strewn_args(r, 0), *arena<U>(0x64) = (U)r.range(0, 3), *arena<float>(IC_SELF + 0x428) = tarragon_float(r, 1) * (r.range(0, 1) ? 1 : 0.1f), *arena<float>(IC_SELF + 0x408) = tarragon_float(r, 1), *arena<float>(IC_SELF + 0x430) = tarragon_float(r, 1); }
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
            {0x54e720, betony_lights, given, {AU(4aa5b0, AuAt<0x14400>, AuW), AUC(4779c0, AuAt<0x14c00>), AU(54c8b0, AuAny, AuW, AuW, AuIn<3>, AuIn<3>), {0x475180, (void *)rpu_chance}, {0x862df0, (void *)&betony_point<0x862df0, 3, U>}, {0xbed6e0, (void *)&betony_square<0xbed6e0>}, {0xbed120, (void *)betony_from_up}, AU(9d4fc0, AuAny, AuW, AuIn<3>), {0x9d5040, (void *)betony_turned}, AU(9d4e50, AuAny, AuW, AuW, AuW)}, {0x12f4b54, 0x13417cc}, 40000},
            {0xae2830, betony_pictures, nothing, wordy_texts({all_there, {0xbcdfd0, (void *)re_alloc}, AU(6ace50, AuAny, AuW), {0x699ea0, (void *)&rpv_new<0x699ea0, 0x12f84c8, 0x38>}, AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), {0xae16a0, (void *)betony_named}, {0xbce970, (void *)betony_same}, AU(45b400, AuMaybe<0x14a00>, AuW), AU(6950b0, AuAny, AuW, AuIn<4>, AuW, AuW, AuW, AuW)}), {0x12f84c8, 0x13ce548, 0x13ce570}, 20000},
            {0x9adc90, betony_tree, given_two, wordy_texts({all_there, AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(98a670, AuMaybe<0x14600>, AuW), {0x9a9e20, (void *)&betony_grown<0x9a9e20, 0x14340>}, {0x9a9f10, (void *)&betony_grown<0x9a9f10, 0x14300>}, AU(98da70, AuAt<0x14800>, AuW), {0x6a39d0, (void *)betony_titled}, {0x9aa8a0, (void *)betony_root}, AU(9aa0a0, AuAny, AuW), {0xcd23d0, (void *)&re_number<0xcd23d0>}, {0x403ce0, (void *)betony_letters}, {0x9abd00, (void *)betony_branch}, AU(9ac770, AuAny, AuW, AuW)}), {0x12f83f0, 0x1341410, 0x13ce600}, 20000},
            {0xb70450, betony_animals, [](void *fn) { return ((U(__stdcall *)(U))fn)(arena<U>(0x60)[0]) & 0xff; }, {all_there, known, BETONY_LAND, {0x6c3be0, (void *)betony_kinds}, AUC(4751e0, AuUpTo<0x7fff>), AUF(b415f0, AuAt<0x15000>, AuW, AuW, AuW, AuW, AuW), AU(b46080, AuAny, AuW), AU(b7d160, AuAt<0x15400>, AuW, AuW, AuW, AuW), AU(b47380, BasilSo, AuW, AuW), AUC(491140, AuAt<0x14200>), AU(b3ade0, BasilSo, AuW, AuW, AuW), {0xbedac0, (void *)&betony_square<0xbedac0>}, AU(b44910, AuAt<0x15800>, AuW)}, {0x1311650}, 20000},
            {0xb4c660, betony_crate, nothing, {all_there, AU(bd1420, BasilMostly, AuW, AuW), AU(b44910, AuMaybe<0x14000>, AuW), AUC(b49100, AuAny), AU(86d3a0, AuAt<0x14400>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(860530, AuAny, AuW, AuW), AU(869400, AuAny, AuW, AuIn<16>), AU(b4bfc0, AuAny, AuW), AU(b47e50, AuAt<0x14800>, AuW), AU(b448b0, AuAt<0x14900>, AuW), AU(b35e30, AuFloat, AuW), AU(86d130, AuAny, AuW, AuW), {0x402c40, (void *)betony_grey}, AU(860320, AuAny, AuW, AuW), AU(b45fa0, AuAny, AuW, AuW), AU(b81c80, AuAny, AuW, AuW), AU(b45270, AuAny, AuW, AuW), AU(b46080, AuAny, AuW), AUC(425920, AuAt<0x14a00>), AU(9f9da0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(9fb360, AuAny, AuW, AuW, AuW, AuW)}, {0x13ce968, 0x10ed780}, 40000},
            {0x9ff490, betony_lamps, nothing, {known, {0x417c20, (void *)&betony_grown<0x417c20, 0x14000>}, AUC(40a090, AuAt<0x14b00>), AU(9fea10, AuUpTo<8>, AuW, AuW, AuW), {0x475180, (void *)rpu_chance}, AU(9fc980, AuAny, AuW, AuW)}, {0x1311650}, 20000},
            {0xa97930, betony_water, given, {known, handle, no_handle, AU(aa0250, AuMaybe<0x14400>, AuW, AuW), AUC(444090, AuAt<0x14600>), AUC(40a090, AuAt<0x14b00>), AUC(436770, AuAt<0x14700>), AU(9024f0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(902530, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AU(833850, AuAt<0x14800>, AuW), AU(8656a0, BasilSo, AuW, AuW), AU(869890, AuAny, AuW, AuW, AuW), AU(865580, AuAny, AuW, AuW, AuW)}, {0x13ce3bc, 0x1106c54, 0x13cdfe4, 0x1311650}, 40000},
            {0xb169d0, betony_crossing, given, {alloc, AUC(491140, AuAt<0x14200>), AU(b9ac20, BasilMostly, AuW, AuW, AuW, AuW), {0xb16010, (void *)betony_door}, AU(b7e8a0, AuAt<0x14000>, AuIn<3>, AuW), AU(b7a5a0, AuAt<0x15000>, AuW), AU(b47380, AuAny, AuW, AuW), {0x73d7f0, (void *)betony_goal}, {0x40f730, (void *)nt_plain_gone}, AU(b448b0, AuAt<0x14900>, AuW), AU(b1f040, AuFirst, AuW, AuW, AuW, AuW), {0xb169a0, (void *)betony_walk}, {0x7a70a0, (void *)&rpv_new<0x7a70a0, 0x1306c68, 0x58, U, U, U>}, AU(7a66b0, AuMaybe<0x14a00>, AuW), {0x40f6e0, (void *)feels_of}, {0x42e030, (void *)feels_empty}, AU(b7aad0, AuAny, AuW, AuW)}, {0x1306c68}, 40000},
            {0x5e11e0, betony_along, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {AU(5d9e80, AuMaybe<0x15000>, AuW, AuW, AuW, AuW, AuW, AuW), {0x581220, (void *)betony_none}, {0x5bf3c0, (void *)betony_points}, AU(5bd760, AuFloat, AuW, AuW), {0x423fb0, (void *)betony_copied}, {0x5e10c0, (void *)betony_joined}}, {0x12f5608}, 40000},
            {0x7b0790, betony_trainer, given, {AU(7b0750, AuMaybe<0x15000>, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(7e4030, AuAny, AuW, AuW, AuW, AuW), AU(7e45c0, AuAny, AuW, AuW), AUC(a63450, AuAt<0x14600>), AU(7e4360, AuAny, AuW, AuW), {0x7b05e0, (void *)betony_low}, {0x7e5110, (void *)betony_way}, AU(7e4180, AuAny, AuW)}, {0x12f56d4, 0x13429a8}, 40000},
            {0x492730, betony_through, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]) & 0xff; }, {all_there, known, BETONY_LAND, {0x8bcf80, (void *)betony_heights}, {0x4913e0, (void *)betony_first}, {0x492290, (void *)betony_second}, AU(48a400, AuFirst, AuW), {0x48c5d0, (void *)betony_looked}, AU(4882d0, AuAny, AuX), {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, AU(71b4a0, AuMaybe<0x14e00>, AuW, AuW, AuW)}, {0x1311650, 0x12f4634, 0x130625c}, 40000},
            {0x7d2f60, betony_keeper, given, {known, handle, no_handle, AUC(40a090, AuAt<0x14b00>), {0x8bcc90, (void *)betony_where}, AUC(491140, AuAt<0x14200>), AU(b9aae0, BetonyPen, AuW, AuW), AUC(40a010, AuAt<0x14700>), AU(71b370, AuMaybe<0x14300>, AuW, AuIn<3>, AuW), {0xb44cd0, (void *)&betony_one_of_two<0xb44cd0, 0x14400>}, {0xb448b0, (void *)&betony_one_of_two<0xb448b0, 0x14800>}, AU(44c990, AuMaybe<0x15400>, AuW), AUF(cdf0f0, BasilSo, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW)}, {0x1311650}, 40000},
            {0xa5f700, betony_camera, given_two, {AU(a5f400, AuAny, AuW, AuIn<3>), AU(a5f530, AuAny, AuW), {0xbedf70, (void *)&betony_twist<0xbedf70>}, {0xbedd30, (void *)&betony_twist<0xbedd30>}, {0xbedac0, (void *)&betony_square<0xbedac0>}, AU(a5ee90, AuAny, AuW)}, {}, 40000},
            {0x452800, betony_taken, answers, wordy_texts({all_there, known, BETONY_LAND, AU(b4aee0, AuMaybe<0x14000>, AuW), {0x488290, (void *)betony_over}, AU(b448b0, AuAt<0x14900>, AuW), AU(48a400, AuFirst, AuW), {0x48c5d0, (void *)betony_is_over}, AU(4882d0, AuAny, AuX), AU(b6b650, BetonyOther, AuW), AU(44f240, AuFirst, AuW, AuW, AuW, AuW), AU(44fba0, AuAny, AuW, AuW), {0x40f6e0, (void *)feels_of}, {0x6205a0, (void *)betony_message}}), {0x1311650, 0x12f4634, 0x13ceee8, 0x10ec7c8}, 40000},
            {0x756790, betony_act, given, {alloc, {0x7b6180, (void *)&rpv_new<0x7b6180, 0x1306cd0, 0xe4, U>}, {0x7b5010, (void *)betony_news}, AU(7c6280, BasilSo, AuW, AuIn<3>, AuW, AuW), AU(75ec70, AuAny, AuW, AuW, AuIn<3>, AuW, AuW, AuW), AU(754e50, AuUpTo<0x30>, AuW, AuW), AU(754ef0, AuUpTo<0x30>, AuW, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(7e9d90, AuFloat, AuW), AU(7c3100, AuAny, AuW)}, {0x130654c, 0x1306cd0}, 40000},
            {0xa002d0, betony_glows, given, {AUC(438c10, AuAt<0x14300>), AU(454b20, AuAt<0x14400>, AuW, AuW), AU(454850, AuAny, AuW, AuW), AU(ceff50, AuAny, AuW, AuIn<16>, AuW)}, {0x13d0db8, 0x1103c58, 0x13d0e34}, 20000},
            {0x592240, betony_ride, says_two, {AU(4d1c30, BasilSo, AuW, AuW, AuIn<3>)}, {0x130bbec, 0x130b5c8}, 40000},
            {0x6f1be0, betony_show, nothing, {AUC(444090, AuAt<0x14200>), AU(7f86d0, AuAny, AuW), AU(7f8530, AuAny, AuW), AU(6d60c0, AuAny, AuW)}, {0x130abd4, 0x1306154, 0x130abd8, 0x1106c54}, 40000},
            {0x7e4360, betony_mount, given, {{0xbed440, (void *)&betony_square<0xbed440>}, AU(869400, AuAny, AuW, AuIn<16>)}, {}, 40000},
            {0x75e4c0, betony_hunger, nothing, wordy_texts({{0xcd27d0, (void *)betony_lower}, {0xbce970, (void *)quick_same}}), {}, 40000},
        });
    }
#endif
