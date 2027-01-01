// A way searched, a strip by an edge, a helper made, a hill cut by the sea, arrows drawn, a worker, a ribbon, a wanderer (forever/src/rewrite/repeats_zzzzzzzi.cpp).
#if EQUIV_PART == 1
template <U AT> static U __thiscall toadflax_room_for(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
// a way
struct ToadflaxGiven { U words[9]; };
static U toadflax_handle() { return ic_p(0x1c000 + dev_next() % 3 * 0x40); }
static void toadflax_costs(U *step) {
    step[6] = dev_next(), step[7] = dev_next(), step[8] = dev_next(), step[9] = dev_next(), *(float *)&step[10] = (float)(dev_next() % 9) / 2, *(float *)&step[11] = (float)(dev_next() % 9) / 2, step[12] = dev_next() % 20, step[13] = (dev_next() & ~0xffu) | (dev_next() % 4 == 0);
}
static U __thiscall toadflax_passed(U *, const U *given) { for (U k = 0; k < 9; k++) if (k != 5) dev_note(0x7cd120, given[k]); return dev_next(); }
static U *__thiscall toadflax_begun(U *step, U to, ToadflaxGiven) { return dev_note(0xaaa470, to), feels_joined(step + 1, toadflax_handle()), toadflax_costs(step), step; }
static U __thiscall toadflax_kept(U *to, const U *from) { return h6_note<0x7cbf50>((U)(uintptr_t)to, from[0], from[1]), to[1] = from[1], to[5] = from[5], to[6] = from[6], dev_next(); }
static U __thiscall toadflax_open(U *list, U many) { return h6_note<0x417c20>((U)(uintptr_t)list, many), list[0] = ic_p(0x16000), list[1] = many + dev_next() % 3, dev_next(); }
static void toadflax_step(U at, const U *step) {
    dev_note(at, step[0]), dev_note(at, step[1]), dev_note(at, step[2]), dev_note(at, step[6]), dev_note(at, step[7] & 0xff), dev_note(at, step[8] & 0xffff);
    for (U k = 9; k < 13; k++) dev_note(at, step[k]);
    dev_note(at, step[13] & 0xff);
}
static U __thiscall toadflax_arrived(U self, const U *step) { return dev_note(7004026, self), toadflax_step(7004026, step), (dev_next() & ~0xffu) | (dev_next() % 9 == 0); }
static U __thiscall toadflax_onward(const U *step, U self) {
    toadflax_step(0xac5c40, step), dev_note(0xac5c40, self);
    U &many = *arena<U>(0x1400c), &open = *arena<U>(0x14018);
    for (U more = dev_next() % 4; more && many < 30 && open < 30; more--) {
        U *const its = arena<U>(0x15000 + many * 0x38);
        its[2] = toadflax_handle(), toadflax_costs(its), ((U *)(uintptr_t)*arena<U>(0x14010))[open++] = many++;
    }
    return dev_next();
}
static void toadflax_way(Rng &r) {
    strewn_args(r, 10), nt_handles(), *arena<U>(0x60) = ic_p(0x14100), ic_self(0) = ic_p(0x14000), rpq_table(0x14100, swift_table(0), {{0xc, (void *)toadflax_arrived}}), *arena<U>(0x14110) = (U)r.range(14, 22);
    *arena<U>(0x14000) = (U)r.range(0, 4), *arena<U>(0x14004) = ic_p(0x15000), *arena<U>(0x14008) = (U)r.range(-1, 4), *arena<U>(0x1400c) = (U)r.range(0, 9);
    *arena<U>(0x14010) = r.range(0, 3) ? ic_p(0x16000) : 0, *arena<U>(0x14014) = *arena<U>(0x14010) && r.range(0, 2) ? (U)r.range(0, 9) : (U)r.range(-3, 0), *arena<U>(0x14018) = (U)r.range(0, 9);
    rpv_global(0x13ce030) = r.range(0, 3) ? (U)r.range(0, 9) : 0x6fffffff + (U)r.range(0, 1), rpv_global(0x13cdfe4) = r.next(), rpv_global(0x13ce38c) = r.next(), rpv_global(0x12f0058) = rpv_global(0x13ce368) = rpv_global(0x13ce36c) = 0;
    *arena<U>(0x1c404) = ic_p(0x1c410), *arena<U>(0x1c410) = ic_p(0x1c400);
}
// what is drawn
static void toadflax_meshes(Rng &r, bool may_fail) {
    if (may_fail) rpq_table(0x15000, swift_table(1), {AUV(8, 7004027, AuMaybe<0x16000>, AuW, AuW, AuW, AuW)}), rpq_table(0x15040, swift_table(2), {AUV(8, 7004028, AuMaybe<0x18000>, AuW, AuW, AuW, AuW)});
    else rpq_table(0x15000, swift_table(1), {AUV(8, 7004027, AuAt<0x16000>, AuW, AuW, AuW, AuW)}), rpq_table(0x15040, swift_table(2), {AUV(8, 7004028, AuAt<0x18000>, AuW, AuW, AuW, AuW)});
    rpq_table(0x15000, swift_table(1), {AUV(0, 7004029, AuAny, AuW, AuW), AUV(0xc, 7004030, AuAny, AuW)}), rpq_table(0x15040, swift_table(2), {AUV(0, 7004031, AuAny, AuW, AuW), AUV(0xc, 7004032, AuAny, AuW)}), rpq_table(0x15080, swift_table(3), {AUV(4, 7004033, AuAny, AuW)});
    for (U at : {0x15004u, 0x15044u, 0x15084u}) *arena<U>(at) = (r.next() & ~0xffffu) | (U)r.range(1, 2);
}
#define TOADFLAX_MESHES {0xbec340, (void *)alkanet_corners}, {0xbffb60, (void *)&osier_buffer<0xbffb60, 0x15040>}, {0xbe8fe0, (void *)alkanet_shape}
static void toadflax_strip(Rng &r) {
    strewn_args(r, 1), toadflax_meshes(r, false), *arena<float>(0x60) = r.real(-9, 9), ic_self(0x10) = ic_p(0x14000), ic_self(0x40) = ic_p(0x14200), ic_self(0x48) = (U)r.range(0, 7), ic_self(0x4c) = ic_p(0x14400), au_floats(r, 0x14000, 0x14080, 90);
    for (U k = 0; k < 8; k++) {
        const U end = 0x14200 + k * 0x10, edge = 0x14400 + k * 0xc;
        *arena<uint16_t>(end + 4) = (uint16_t)r.range(0, 7), apt_set(end + 6, (uint8_t)r.range(0, 3)), au_floats(r, end + 8, end + 0x10, 3), *arena<uint16_t>(edge) = (uint16_t)r.range(0, 7), *arena<uint16_t>(edge + 2) = (uint16_t)r.range(0, 7), au_floats(r, edge + 4, edge + 0xc, 9);
    }
}
// a helper
static U __thiscall toadflax_person(U *self, U a, U b, U c) {
    made_person<0x7f4ac0>(self, a, b, c);
    U *const ref = self + 0x500 / 4, *const head = arena<U>(MADE_HANDLES + 0x150);
    return ref[0] = *arena<U>(0x1c0), ref[2] = ref[3] = (U)(uintptr_t)head, head[0] = head[1] = (U)(uintptr_t)(ref + 2), (U)(uintptr_t)self;
}
static void toadflax_helper(Rng &r) { people_scene(r), *arena<U>(0x60) = (U)r.range(-2, 4), rpv_global(0x130ab74) = (U)r.range(0, 999), au_floats(r, 0x19000, 0x19040, 90); }
// a hill
static U __fastcall toadflax_where(const U *key, U list, U many, U *which, uint8_t *is_known) { return dev_note(0x90c5c0, key[0]), dev_note(0x90c5c0, list), dev_note(0x90c5c0, many), *which = dev_next() % (many + 1), *is_known = (uint8_t)dev_next(), dev_next(); }
static void toadflax_hill(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14200), *(float *)&ic_self(0x30) = r.real(-9, 9), *arena<U>(0x1420c) = ic_p(0x14300), *arena<U>(0x14300) = (r.next() & 0xffffff) | (r.range(0, 5) ? (U)r.range(1, 5) : r.range(0, 1) ? 0 : 0xff) << 24, au_floats(r, 0x14260, 0x142a0, 3);
    const U many = (U)r.range(0, 4);
    ic_self(0x78) = ic_p(0x14000), ic_self(0x7c) = many + (U)r.range(0, 1), ic_self(0x80) = many, ic_self(0x84) = ic_p(0x16000), ic_self(0x90) = ic_p(0x18000);
    U corner = 0, order = 0;
    for (U k = 0; k < many; k++) { const U n = (U)r.range(0, 5), m = (U)r.range(0, 7); U *const its = arena<U>(0x14000 + k * 0x14); its[0] = r.next(), its[1] = corner, its[2] = n, its[3] = order, its[4] = m, corner += n, order += m; }
    ic_self(0x8c) = corner, ic_self(0x98) = order, ic_self(0x88) = corner + (U)r.range(0, 15), ic_self(0x94) = order + (U)r.range(0, 20);
    *arena<U>(0x14500) = ic_p(0x14540), *arena<U>(0x14508) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) *arena<U>(0x14540 + k * 4) = ic_p(0x14580 + k * 0x10), *arena<U>(0x14580 + k * 0x10) = ic_p(0x14600 + k * 0x80), *arena<U>(0x14588 + k * 0x10) = (U)r.range(2, 7), au_floats(r, 0x14600 + k * 0x80, 0x14640 + k * 0x80, 20);
}
// arrows
static void toadflax_arrows(Rng &r) {
    strewn_args(r, 1), toadflax_meshes(r, false), *arena<U>(0x60) = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x13d0db8) = ic_p(0x14f00), rpv_global(0x13d0e34) = r.next(), rpv_global(0x1400304) = r.next();
    rpq_table(0x14f00, swift_table(0), {AUV(0xb8, 7004034, AuAny, AuW, AuW, AuW), AUV(0xac, 7004035, AuAny, AuW, AuW, AuW), AUV(0x44, 7004036, AuAny, AuW, AuW)});
    const U many = (U)r.range(0, 7);
    ic_self(0) = ic_p(0x14000), au_floats(r, 0x14300, 0x14700, 9);
    for (U k = 0; k < 8; k++) {
        const U its = 0x14200 + k * 0x10;
        *arena<U>(0x14000 + k * 0x10) = k < many ? ic_p(0x14010 + k * 0x10) : 0, *arena<U>(0x14008 + k * 0x10) = ic_p(its), *arena<U>(its) = ic_p(0x14300 + k * 0x50), *arena<U>(its + 8) = r.range(0, 30) ? (U)r.range(0, 3) : 0x2000;
        const bool is = r.range(0, 2) != 0;
        apt_set(its + 0xc, (uint8_t)(is && r.range(0, 1) ? *arena<U>(0x60) : (U)r.range(0, 2))), apt_set(its + 0xd, (uint8_t)(is ? *arena<U>(0x60) : (U)r.range(0, 2)));
    }
}
// a worker
template <U AT, class... A> static U __thiscall toadflax_there(U self, A... a) { h6_note<AT>(self, a...); const U n = dev_next() % 5; return n ? ic_p(n < 3 ? 0x15d00 : 0x15e00) : 0; }
static U __thiscall toadflax_near(U self, U *at, U none) { return h6_note<0x4bf1f0>(self, at[0], at[1], at[2], none), dev_next() % 4; }
static void toadflax_worker(Rng &r) {
    strewn_args(r, 0), nt_handles(), quick_link(0x1bc, 0), ic_self(0x1c0) = ic_p(0x1c000), apt_byte(r, IC_SELF + 0x404, 9), apt_set<uint8_t>(IC_SELF + 0x404, r.range(0, 9) == 0), apt_byte(r, IC_SELF + 0x444, 1), ic_self(0x310) = (U)r.range(-9, 4000), ic_self(0x5bc) = ic_p(0x14000), *arena<U>(0x14144) = (U)r.range(-9, 50);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 4) ? ic_p(0x14600 + k * 0x10) : 0;
    ic_self(0x5c0) = r.range(0, 9) ? ic_p(0x14400) : 0, *arena<U>(0x1444c) = ic_p(0x14500), *arena<U>(0x14500) = r.range(0, 9) ? ic_p(0x14510) : 0, *arena<U>(0x14510) = r.range(0, 1) ? ic_p(0x14520) : 0, *arena<U>(0x14520) = 0, ic_self(0x190) = (U)r.range(0, 1);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x150, 7004037, AuAny, AuW), AUV(0x13c, 7004038, AuAny, AuW)}), rpq_table(0x14800, swift_table(2), {{0x68, (void *)&toadflax_there<7004039, U>}, AUV(0x70, 7004040, AuYes, AuW, AuW, AuW)});
    *arena<U>(0x14870) = r.range(0, 3) ? 2 : (U)r.range(0, 4), *arena<U>(0x148e4) = r.next() & (r.range(0, 1) ? ~0x14u : ~0u), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90);
}
// a ribbon
static void toadflax_ribbon(Rng &r) {
    strewn_args(r, 0), toadflax_meshes(r, true), ic_self(0x154) = (U)r.range(1, 7), ic_self(0x158) = (U)r.range(1, 4), ic_self(0x40) = r.range(0, 9) ? r.next() & ~0x40u : r.next(), ic_self(0x14c) = ic_p(0x14000), au_floats(r, IC_SELF + 0xe0, IC_SELF + 0xec, 3), *arena<U>(0x14c10) = (U)r.range(0, 2);
    rpv_global(0x10f0bec) = (U)r.range(0, 1), *(float *)&rpv_global(0x10f0bd4) = r.real(0, 9), *(uint8_t *)&rpv_global(0x10f0bda) = (uint8_t)r.range(0, 1), au_floats(r, 0x14200, 0x14500, 30), au_floats(r, 0x14600, 0x14800, 3);
    for (U k = 0; k < 8; k++) *arena<U>(0x14000 + k * 0x18) = ic_p(0x14200 + k * 0x40), *arena<U>(0x14008 + k * 0x18) = ic_p(0x14600 + k * 0x20);
}
static void toadflax_ribbon_ends(Rng &r) {
    toadflax_ribbon(r), rpv_global(0x10f0bec) = (U)r.range(0, 2), ic_self(0x154) = rpv_global(0x10f0bec) * 2 + (U)r.range(2, 4);
    for (U k = 0; k < 8; k++) *arena<U>(0x14010 + k * 0x18) = ic_p(0x14700 - k * 0x20);
    ic_self(0x40) = r.range(0, 2) ? r.next() & ~0x40u : r.next() | 0x40;
}
// a wanderer
static U __thiscall toadflax_cell(U self, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)(dev_next() % 8), *row = (uint8_t)(dev_next() % 8), dev_next(); }
static U __stdcall toadflax_faces(U angle) { return dev_note(0x7c3080, angle), (dev_next() & ~0xffu) | (dev_next() % 9 ? dev_next() % 4 : 7); }
static void toadflax_wanderer(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 7), *arena<U>(0x14c24) = ic_p(0x15000), ic_self(0x518) = r.range(0, 9) ? (U)r.range(-1, 0) : (U)r.range(1, 3), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), ic_self(0x4e0) = aspen_or_none(r, 0x14100), ic_self(0x52c) = (U)r.range(0, 1), ic_self(0x51c) = (U)r.range(0, 3), ic_self(0x198) = ic_p(0x14e00);
    static const U MOVES[] = {0, 0x14d, 0x14e, 0x157, 0x158, 9};
    ic_self(0xb8) = MOVES[r.range(0, 5)];
    for (U k = 0; k < 81 * 6; k++) *arena<float>(0x15000 + k * 4) = r.range(0, 7) ? (float)r.range(0, 1) * 0.05f : r.real(-1, 1);
    *arena<U>(0x14264) = (U)r.range(5, 8), *arena<U>(0x14268) = (U)r.range(5, 8), *arena<U>(0x1426c) = ic_p(0x17000), rpv_global(0x12f468c) = aspen_or_none(r, 0x14600), *arena<U>(0x14608) = 9, *arena<U>(0x14610) = ic_p(0x16000), *arena<U>(0x14630) = ic_p(0x16400);
    for (U k = 0; k < 81; k++) *arena<U>(0x17000 + k * 0x18) = r.range(0, 5) ? ic_self(0x52c) : (U)r.range(0, 2), *arena<float>(0x16400 + k * 4) = r.range(0, 9) ? r.real(0, 1.6f) : 1.5f, *arena<uint16_t>(0x16000 + k * 2) = (uint16_t)(r.range(0, 1) ? r.next() | 0x680 : r.next());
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
            {0xaab280, toadflax_way, [](void *fn) {
                 const U *a = arena<U>(0x60);
                 ToadflaxGiven its = {{a[1], 0xf26ae0, ic_p(0x1c000), ic_p(0x1c400), ic_p(0x1c410), 0, a[2], a[3], a[4]}};
                 return ((U(__thiscall *)(void *, U, ToadflaxGiven))fn)(AU_SELF, a[0], its) & 0xff;
             }, {let_go, unlinked, AU(46fc00, AuAny, AuW), {0x4363d0, (void *)broom_time}, AU(4364d0, AuAny, AuIn<1>), AU(a9f7e0, AuAny, AuW), {0x7cd120, (void *)toadflax_passed}, {0xaaa470, (void *)toadflax_begun}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xaaabf0, (void *)&toadflax_room_for<0xaaabf0>}, {0x7cbf50, (void *)toadflax_kept}, {0x417c20, (void *)toadflax_open}, {0xac5c40, (void *)toadflax_onward}}, {0x12f0058, 0x13ce030, 0x13cdfe4, 0x13ce368, 0x13ce36c, 0x13ce38c}, 150000},
            {0x938e90, toadflax_strip, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {TOADFLAX_MESHES, AU(938720, AuAny, AuW, AuW, AuW)}, {}, 60000},
            {0x7f4f10, toadflax_helper, [](void *fn) { return ((U(__fastcall *)(U, U, U))fn)(*arena<U>(0x60), ic_p(0x19000), ic_p(0x19100)); }, {MADE_STUBS, {0x7f4ac0, (void *)toadflax_person}}, {0x1311650, 0x130625c, 0x1106c54, 0x13070cc, 0x1306530, 0x1306504, 0x1306508, 0x1306af8, 0x130ab74}, 20000},
            {0x90cf00, toadflax_hill, given, {{0x90c510, (void *)&toadflax_room_for<0x90c510>}, {0x417a20, (void *)&toadflax_room_for<0x417a20>}, {0x493860, (void *)&toadflax_room_for<0x493860>}, {0x90c5c0, (void *)toadflax_where}, AU(ce3f80, AuMaybe<0x14400>, AuW, AuW), AU(ce3fe0, AuMaybe<0x14500>, AuW), AU(ce3ef0, AuAny, AuW), {0xbce000, (void *)&h6cv<0xbce000, U>}}, {}, 100000},
            {0x4351b0, toadflax_arrows, given, {TOADFLAX_MESHES, AU(cd75c0, AuAny, AuW), {0x403f30, (void *)peony_thing}, AU(bd1880, AuAny, AuW)}, {0x13d0db8, 0x13d0e34, 0x1400304}, 100000},
            {0x7fa020, toadflax_worker, nothing, {handle, let_go, unlinked, AU(75e740, AuAny, AuW), AU(6fde90, AuAt<0x14900>, AuW), AUC(40a010, AuAt<0x15f00>), {0x71b370, (void *)clary_square}, AU(6fd260, AuAny, AuW), AU(7632d0, AuAny, AuW), AU(6fded0, AuUpTo<11>, AuW), AU(483f00, AuMaybe<0x14800>, AuW), {0x4bf1f0, (void *)toadflax_near}, {0x726930, (void *)clary_goal}, AU(7c9e60, AuYes, AuW, AuIn<3>), AU(758b10, AuAny, AuW), AU(7f9ee0, AuYes, AuW, AuW, AuW, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(7597d0, AuYes, AuW, AuW), AU(6fd190, AuAny, AuW), AU(7f92c0, AuAny, AuW, AuW), AU(41b040, AuMaybe<0x14a00>, AuW), {0x827f40, (void *)&toadflax_there<0x827f40>}, {0x6fc810, (void *)&toadflax_there<0x6fc810>}, AU(6f0c40, AuUpTo<3>, AuW), AU(6fc880, AuAny, AuW)}, {}, 60000},
            {0x91abb0, toadflax_ribbon, nothing, {TOADFLAX_MESHES, AUC(624440, AuAt<0x14900>)}, {0x10f0bec, 0x10f0bda, 0x10f0bd4}, 100000},
            {0x73c310, toadflax_wanderer, nothing, {known, chance, any, AUC(40a090, AuAt<0x14b00>), {0x8bcc90, (void *)toadflax_cell}, {0x7c3080, (void *)toadflax_faces}, AU(7cd220, AuAny, AuW, AuW, AuW), AU(7ae680, AuYes, AuW, AuB, AuB), AUC(491140, AuAt<0x14200>), AUC(494470, AuAt<0x14600>), AU(494920, AuYes, AuW, AuW, AuW), AU(4948d0, AuUpTo<2>, AuW, AuW, AuW), AU(492ed0, AuFloat, AuW, AuW, AuW), AU(492730, AuYes, AuW, AuW, AuW), AU(7e5110, AuAny, AuW, AuW)}, {0x1311650, 0x12f468c}, 90000},
            {0x91b0c0, toadflax_ribbon_ends, nothing, {TOADFLAX_MESHES, AUC(624440, AuAt<0x14900>)}, {0x10f0bec, 0x10f0bda, 0x10f0bd4}, 100000},
        });
    }
#endif
