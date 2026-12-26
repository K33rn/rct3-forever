// Sixteen more functions that ask what a thing refers to: a land's outline kept, trains on the pieces beside one, options set, lists shown, menus answered (forever/src/rewrite/repeats_zzzzp.cpp).
#if EQUIV_PART == 1
static U __thiscall oat_meets(U self, U *where, U one) { return h6_note<0x7002600>(self, where[3], one), where[0] = dev_next(), where[1] = dev_next(), where[2] = dev_next(), (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static void oat_wish(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f4f30) = 0, *arena<U>(0x60) = ic_p(AU_A), swift_ref(r, AU_A, 0x14, brief_thing(0), 0, 3), *arena<U>(BRIEF_REFS + 0xe0) = ic_p(0x10900), *arena<U>(0x10900) = ic_p(0x10910), *arena<U>(0x10914) = ic_p(0x10900), *arena<U>(AU_A + 0x28) = r.next(), *arena<U>(AU_A + 0x2c) = r.next(), heath_linked(r, IC_SELF + 0x50c, 0x1310f90, 0, 0), heath_linked(r, IC_SELF + 0x1bc, 0x1310f90, 0, 1);
    rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x38, 7002601, AuAt<AU_B>, AuW, AuW, AuW), {0x30, (void *)oat_meets}}), rpq_table(AU_B, swift_table(1), {AUV(0x18, 7002602, AuAny, AuW)});
}
// a land's outline
static U __thiscall oat_outline(U *self, U a, const U *pair) { return h6_note<0xa02e50>((U)(uintptr_t)self, a, pair[0], pair[1]), self[0x40 / 4] = wordy_any(), (U)(uintptr_t)self; }
static U __thiscall oat_squares(U *all, U many) { return h6_note<0x671ab0>((U)(uintptr_t)all, many), all[0] = ic_p(AU_T), all[1] = many, dev_next(); }
static U __thiscall oat_corners(U *self, U a, U b, U c, U d, U ground) { return h6_note<0xa008f0>(a & 0xff, b & 0xff, c & 0xff, d & 0xff, ground), self[0x68 / 4] = dev_next() % 3 ? dev_next() | 1 : 0, ic_p(AU_A + 0x40); }
static void oat_land(Rng &r) {
    brief_fresh(r), whin_object(r, 0x1311650, AU_C), *arena<U>(AU_C + 0x54) = ic_p(AU_D), *arena<uint8_t>(AU_D + 4) = (uint8_t)r.range(0, 5), *arena<uint8_t>(AU_D + 5) = (uint8_t)r.range(0, 5), *arena<U>(AU_D + 0x24) = ic_p(0x10900), apt_byte(r, AU_C + 0x2c, 1), *arena<U>(AU_A) = wordy_any();
    arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(AU_B) : 0, arena<U>(0x60)[1] = r.next();
    const int often = r.range(1, 9);
    for (U k = 0; k < 5; k++) *arena<U>(AU_B + k * 4) = (U)r.range(-1, 6);
    for (U k = 0; k < 25; k++) { uint8_t &how = *arena<uint8_t>(0x10912 + k * 0x18); how = (uint8_t)(r.range(0, often) ? how & ~8 : how | 8); }
}
// cars beside
static U __fastcall oat_place(U car) { return dev_note(0x5644e0, car), dev_next() % 3; }
static U __thiscall oat_beside(U *self, U x, U z, U *list, U piece) { return h6_note<0x5a2010>(x, z, piece, list[1], list[2]), self[0] = (U)(uintptr_t)list, dev_next(); }
static U __thiscall oat_found(U *self, U x, U z) {
    h6_note<0x5aa220>(x, z);
    if (dev_next() % 2) {
        U *const list = (U *)(uintptr_t)self[0], &many = *arena<U>(AU_T + 0xf0), *const node = arena<U>(AU_T + many++ * 0x10);
        node[0] = list[0], ((U *)(uintptr_t)list[0])[1] = (U)(uintptr_t)node, node[1] = (U)(uintptr_t)list, list[0] = (U)(uintptr_t)node, node[2] = dev_next() % 5 ? brief_thing(dev_next() % 2) : 0;
    }
    return dev_next();
}
static U __thiscall oat_station(U track, U which) { return h6_note<0x59c8d0>(track, which), ic_p(AU_D + 0x100 + dev_next() % 2 * 0x20); }
static U __thiscall oat_car(U design, U which) { return h6_note<0x5a7300>(design, which), brief_thing(3 + which % 3); }
static void oat_beside_it(Rng &r) {
    static const U DOES[] = {7, 0x3f, 0x41, 6, 0x40, 7};
    brief_fresh(r), due_of(r, IC_SELF, 0x12f54e0, 0, 0x374, 2, true), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = ic_p(AU_A), *arena<U>(AU_A + 0x10) = ic_p(AU_A + 0x20), *arena<U>(AU_A + 0x20) = ic_p(AU_A + 0x30), *arena<U>(AU_A + 0x34) = ic_p(AU_A + 0x20), *arena<U>(AU_B + 0x14) = ic_p(AU_B + 0x80), *arena<U>(AU_T + 0xf0) = 0;
    rpq_table(AU_C, swift_table(0), {AUV(0x2c, 7002603, AuAny, AuW)}), *arena<U>(AU_C + 0x6b0) = (U)r.range(0, 5), *arena<U>(AU_D + 0x114) = brief_thing(0), *arena<U>(AU_D + 0x134) = brief_thing(1);
    for (U k = 3; k < 6; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x60) = DOES[r.range(0, 5)];
}
static U __thiscall oat_choices(U self, U **name, U a, U b, U c, U d, float how, AshColour colour) { return h6_note<0xc6ba50>(self, a, b, c, d, yew_bits(how), colour.all), nb_note(0xc6ba50, *name), self; }
static void oat_plain(Rng &r) { brief_fresh(r), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.next(); }
// a sound
static U __thiscall oat_sound(U *self, U a, U b, U c, U d, U e, U f) { return h6_note<0x47d160>((U)(uintptr_t)self, a, b, c, d, e, f), self[0xc / 4] = ic_p(AU_B), self[0x18 / 4] = dev_next() % 3, self[0x44 / 4] = wordy_any(), ((uint8_t *)self)[0x11] = (uint8_t)(dev_next() % 2), (U)(uintptr_t)self; }
static void oat_sounds(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.next(), ic_self(8) = ic_p(AU_A), ic_self(0xc) = (U)r.range(0, 9), ic_self(0x10) = (U)r.range(0, 9);
    for (U k = 0; k < 3; k++) rpv_global(0x12f0168 + k * 4) = (U)r.range(0, 1), *(float *)(uintptr_t)(0x10edd40 + k * 4) = r.real(0, 2);
}
static U __cdecl oat_block(U size) { return dev_note(0xbcdfd0, size), ic_p(0x10800); }
static void oat_distortion(Rng &r) { brief_fresh(r), rpv_global(0x12f4614) = ic_p(AU_A), rpv_global(0x10ec9e4) = r.next(), rpv_global(0x13d0e04) = r.next(), rpv_global(0x13d3184) = (U)r.range(0, 2), *arena<U>(0x60) = r.range(0, 1) ? ic_p(AU_B) : 0, apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_B + 4, 1); }
// pieces of another
static U __thiscall oat_pieces(U *all, U many) { return h6_note<0x5e1500>((U)(uintptr_t)all, many), all[0] = ic_p(AU_A), all[1] = many, dev_next(); }
static void oat_taken(Rng &r) {
    const U many = (U)r.range(0, 3);
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = ic_p(AU_C), *arena<U>(AU_C) = many || r.range(0, 1) ? ic_p(AU_B + 4) : 0, *arena<U>(AU_C + 4) = many, *arena<U>(AU_B) = many;
    for (U k = 0; k < 3; k++) swift_ref(r, AU_B + 4 + k * 0x1c, 0x14, r.range(0, 3) ? brief_thing(k) : 0, 0, k), *arena<U>(AU_C + 0xc + k * 8) = (U)r.range(-1, 3), ic_self(0xe8 + k * 8) = (U)r.range(-1, 3);
}
static void oat_deleted(Rng &r) {
    brief_fresh(r), *arena<U>(AU_C + 0x70) = (U)r.range(6, 8), whin_object(r, 0x1306194, AU_D), whin_object(r, 0x1305dd8, AU_T), *arena<U>(AU_A + 0xcc) = ic_p(AU_B), *arena<U>(AU_B + 0x48) = r.range(0, 1) ? r.next() : 0, rpq_table(AU_A + 0x40, swift_table(0), {AUV(4, 7002604, AuAny, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7002605, AuAny, AuW, AuW)});
}
// options
static std::vector<U> oat_levels() { std::vector<U> all = {0x12f4618, 0x133a2c4, 0x10edca0, 0x10f45d0, 0x10f45d4}; for (U k = 0; k < 5 * 0x23; k++) all.push_back(0xf488b0 + k * 4); return all; }
static void oat_options(Rng &r) {
    static const U SIZES[][2] = {{640, 480}, {800, 600}, {1024, 768}, {1280, 1024}, {1600, 1200}, {1152, 864}, {1280, 960}, {640, 400}};
    brief_fresh(r), rpv_global(0x12f4618) = ic_p(AU_A), *arena<U>(AU_A + 0x14) = ic_p(AU_B + 8), *arena<U>(AU_A + 0x1c) = (U)r.range(0, 6), *arena<U>(AU_A + 0xc) = r.range(0, 1) ? r.next() : 0, rpv_global(0x133a2c4) = r.range(0, 1) ? r.next() : 0, rpv_global(0x10edca0) = r.range(0, 1) ? r.next() : 0, *arena<U>(0x60) = (U)r.range(0, 4), rpv_global(0x10f45d0) = r.next(), rpv_global(0x10f45d4) = r.next();
    for (U k = 0; k < 6; k++) { const U *const size = SIZES[r.range(0, 7)]; *arena<U>(AU_B + 8 + k * 8) = size[0], *arena<U>(AU_B + 12 + k * 8) = size[1]; }
    for (U k = 0; k < 5 * 0x23; k++) rpv_global(0xf488b0 + k * 4) = r.range(0, 5) ? r.next() : 0;
    for (U k = 0; k < 5; k++) { const U *const size = SIZES[r.range(0, 7)]; rpv_global(0xf488b4 + k * 0x8c) = size[0], rpv_global(0xf488b8 + k * 0x8c) = size[1]; }
}
static void oat_page(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = (U)r.range(0, 7), ic_self(0x180) = r.range(0, 5) ? (U)r.range(-1, 7) : *arena<U>(0x60), ic_self(0x17c) = r.range(0, 3) ? ic_p(AU_B) : 0, ic_self(0x160) = ic_p(AU_A), *arena<U>(AU_A + 0x114) = wordy_any(), rpq_table(IC_SELF, swift_table(0), {AUV(0x100, 7002606, AuAny, AuW, AuW)}), rpq_table(AU_B, swift_table(2), {AUV(0, 7002607, AuAny, AuW, AuW)});
    for (U k = 0; k < 8; k++) rpv_global(0x12f4cb8 + k * 0x1c) = due_words(r);
}
static void oat_stock(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = (U)r.range(-1, 4), arena<U>(0x60)[1] = r.next(), ic_self(0x1cc) = ic_p(AU_A), *arena<U>(AU_A + 4) = (U)r.range(0, 4), *arena<U>(AU_A + 8) = ic_p(AU_B);
    const int most = r.range(0, 1) ? 50 : 5000;
    for (U k = 0; k < 4; k++) { *arena<U>(AU_B + k * 8) = brief_thing(k), *arena<U>(AU_B + k * 8 + 4) = (U)r.range(0, 5000); for (U at : {0x44u, 0x48u, 0x4cu}) *arena<U>(BRIEF_THINGS + k * 0x200 + at) = (U)r.range(-20, most); }
}
static int __thiscall oat_ordered(const uint8_t *way, U **one, U **other) { return dev_note(0xcd5640, way[0]), nb_note(0xcd5640, *one), nb_note(0xcd5641, *other), (int)(dev_next() % 3) - 1; }
static void oat_by_name(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13ce570) = 0, ic_self(0) = ic_p(AU_A), ic_self(4) = (U)r.range(0, 4), ic_self(8) = ic_p(AU_B);
    for (U k = 0; k < 4; k++) swift_ref(r, AU_A + k * 0x1c, 0x14, r.range(0, 3) ? brief_thing(k) : 0, 0, 3 + k), *arena<U>(AU_B + k * 4) = wordy_any();
}
static void oat_steps(Rng &r) {
    brief_fresh(r), ic_self(0x138) = r.range(0, 5) ? ic_p(AU_A) : 0, ic_self(0x13c) = ic_self(0x138) ? (U)r.range(0, 3) : 0, ic_self(0x164) = r.range(0, 1) ? r.next() | 1 : 0, rpq_table(AU_D, swift_table(0), {AUV(0, 7002608, AuAny, AuW, AuW)});
    for (U at : {0x130u, 0x128u, 0x140u}) ic_self(at) = r.range(0, 1) ? ic_p(AU_D) : 0;
    broom_list(AU_B, AU_B + 0x10, 4);
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 8) = r.range(0, 3) ? ic_p(AU_D) : 0, *arena<U>(AU_A + k * 8 + 4) = ic_p(AU_B + 0x10 + k * 0x10);
    ic_self(0xe8) = ic_p(AU_C + 0x20), ic_self(0xec) = ic_p(AU_C + 0x30), *arena<U>(AU_C + 0x24) = *arena<U>(AU_C + 0x30) = ic_p(IC_SELF + 0xe8);
}
// rides named
static U __thiscall oat_next(U all, U before) { const U next = before ? (h6_at((void *)(uintptr_t)before) - BRIEF_THINGS) / 0x200 + 1 : 0; return h6_note<0x4cce80>(all, before), next < *arena<U>(AU_T + 0x80) ? brief_thing(next) : 0; }
static U __fastcall oat_name(U it) { return dev_note(0x4c0850, it), ic_p(AU_T + dev_next() % 3 * 4); }
static void oat_rides(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(AU_T + 0x80) = (U)r.range(0, 3), *arena<U>(0x60) = ic_p(AU_T), rpv_global(0x12f4e4c) = r.next(), rpv_global(0x12f5494) = 0, rpv_global(0x13cde74) = 1, rpv_global(0x12f51b4) = 2, rpv_global(0x13d0680) = 3, whin_object(r, 0x1305dd8, AU_D + 0x100), *arena<U>(AU_D + 0x168) = r.next(), ic_self(0x104) = ic_p(AU_A), *arena<U>(AU_A + 0x2cc) = ic_p(AU_C);
    rpq_table(BRIEF_THINGS, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), rpq_table(BRIEF_THINGS + 0x200, swift_table(1), {{4, (void *)&broom_class<0x10e80>}}), rpq_table(BRIEF_THINGS + 0x400, swift_table(2), {{4, (void *)&broom_class<0x10f00>}});
    for (U k = 0; k < 3; k++) { const U at = 0x10e00 + k * 0x80, one = (U)r.range(0, 5); broom_kind(at, one == 0, one == 1, one == 2), *arena<U>(at + 0x18) = 4, *arena<U>(at + 0x2c) = one == 3 ? ic_p(at + 0x30) : 0, *arena<U>(AU_T + k * 4) = wordy_any(); }
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = wordy_any(), swift_ref(r, AU_B + k * 0x14, 0x14, 0, 0, k);
    for (U k = 0; k < 4; k++) auc_link(AU_B + k * 0x14, AU_D + k * 0x20), rpq_table(AU_B + k * 0x14, WORDY_TABLES + 0x40, {AUV(0, 7001050, AuAny, AuW)});
}
static U __thiscall oat_choice_refs(U *all, U many) { return h6_note<0x5501e0>((U)(uintptr_t)all, many), all[0] = ic_p(AU_B), all[1] = many, dev_next(); }
static U __fastcall oat_trigger(U **to, U kind, U one) { return dev_note(0xa20c50, kind), dev_note(0xa20c50, one), *to = (U *)(uintptr_t)wordy_any(), (U)(uintptr_t)to; }
static void oat_triggers(Rng &r) {
    brief_fresh(r), ic_self(0xf4) = ic_p(AU_A), *arena<U>(AU_A + 0x1c8) = ic_p(AU_C), ic_self(0xf0) = ic_p(AU_B), *arena<U>(AU_B + 0x84) = r.range(0, 5) ? ic_p(AU_D) : 0, *arena<U>(AU_D + 8) = ic_p(AU_D + 0x40), broom_list(AU_D + 0x64, AU_T, (U)r.range(0, 3));
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = wordy_any(), *arena<U>(AU_T + 8 + k * 0x10) = ic_p(AU_T + 0x80 + k * 8), *arena<U>(AU_T + 0x84 + k * 8) = wordy_any();
}
static U __thiscall oat_said(U self, U **to) { return h6_note<0x6c5f50>(self), *to = (U *)(uintptr_t)(dev_next() % 2 ? wordy_text("") : wordy_any()), (U)(uintptr_t)to; }
static void oat_research(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = r.range(0, 7) ? 0x14 : r.next(), ic_self(0xec) = r.range(0, 9) ? ic_p(AU_A) : 0, ic_self(0x118) = 1, ic_self(0x11c) = 2, ic_self(0x120) = 3, arena<U>(0x60)[1] = (U)r.range(1, 7), ic_self(0xe0) = ic_p(AU_T), ic_self(0xe4) = (U)r.range(-1, 3), rpv_global(0x1305e20) = ic_p(AU_B), *arena<U>(AU_B + 0xd4) = ic_p(AU_C), rpv_global(0x10ef3b4) = (U)r.range(-3, 3), *arena<U>(AU_A + 0x78) = (U)r.range(-3, 3), rpv_global(0x130068c) = due_words(r);
    rpq_table(AU_C, swift_table(0), {AUV(8, 7002609, AuAny, AuW, AuW)}), rpq_table(AU_D, swift_table(1), {AUV(0x48, 7002610, AuAny, AuW)});
    for (U k = 0; k < 3; k++) *arena<U>(AU_T + 0x4c + k * 0x50) = 4 + k;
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
            {0x7a0930, oat_wish, says_of, {handle, no_handle, let_go, AU(7c9e60, AuYes, AuW, AuIn<3>), AU(7ec730, AuAny, AuW, AuW)}, {0x12f4f30, 0x1310f90}, 5000},
            {0xa03630, oat_land, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, U, U))fn)(arena<void>(AU_A), a[0], a[1]); }, wordy_texts({all_there, known, {0x8d63a0, (void *)larch_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), {0xa02e50, (void *)oat_outline}, {0x671ab0, (void *)oat_squares}, {0xa008f0, (void *)oat_corners}, AU(a02a00, AuAny, AuW, AuW, AuW), AU(4882d0, AuAny, AuX)}), {0x1311650}, 10000},
            {0x5aa370, oat_beside_it, says_two, {all_there, {0x5644e0, (void *)oat_place}, AU(59e1f0, AuAt<AU_B>, AuW, AuW), {0x5a2010, (void *)oat_beside}, {0x5aa220, (void *)oat_found}, AU(5c0040, AuAny, AuW), AU(5d48d0, AuAny, AuW), AU(59acc0, AuAt<AU_C>, AuW), AU(59c8a0, AuUpTo<4>, AuW), {0x59c8d0, (void *)oat_station}, {0x5a7300, (void *)oat_car}, AUC(bce000, AuAny, AuW), AU(4882d0, AuAny, AuX)}, {0x12f54e0}, 10000},
            {0xc6be00, oat_plain, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, wordy_texts({all_there, {0xc65f20, (void *)&ash_titled<0xc65f20, U>}, {0xc6ba50, (void *)oat_choices}, AU(c67710, AuAny, AuW, AuW)}), {}, 500},
            {0x9d26f0, oat_sounds, given_four, wordy_texts(with(joins, {all_there, number, {0x9ce5e0, (void *)&yew_grown<0x9ce5e0>}, {0x47d160, (void *)oat_sound}, AU(ce4770, AuAny, AuW, AuW)})), {0x12f0168, 0x12f016c, 0x12f0170, 0x10edd40, 0x10edd44, 0x10edd48}, 3000},
            {0x482b70, oat_distortion, answers_of, wordy_texts(with(makers, {all_there, lookup, AUF(4797b0, AuAny, AuW, AuB), {0xbcdfd0, (void *)oat_block}, {0x475180, (void *)broom_chance}})), {0x12f4614, 0x10ec9e4, 0x13d0e04, 0x13d3184, 0x12f460c}, 500},
            {0x5e1f20, oat_taken, given, {handle, let_go, {0x5e1500, (void *)oat_pieces}, {0x510800, (void *)&auc_assigned<0x510800>}, {0xddcf39, (void *)moor_each_gone}, AU(5ab1e0, AuAny, AuW), AUC(bce010, AuAny, AuW)}, {}, 5000},
            {0x82bdd0, oat_deleted, nothing, wordy_texts({all_there, called, ref_gone, asked, box, AU(828b90, AuYes, AuW, AuW), AUC(440fd0, AuAt<AU_C>), AUC(708520, AuAt<AU_D>), AU(8277a0, AuAt<AU_A>, AuW), AU(6b8a40, AuYes, AuW, AuW), AUF(6c34e0, AuAny, AuW, AuIn<3>), AUC(6c1da0, AuAt<AU_T>), AU(6bdf10, AuAny, AuW)}), {0x1306194, 0x1305dd8}, 5000},
            {0x6392e0, oat_options, [](void *fn) { return ((void(__fastcall *)(U))fn)(*arena<U>(0x60)), 0u; }, {AUC(4533c0, AuYes), AU(4839a0, AuAny, AuW, AuW, AuW), AU(483850, AuAny, AuW, AuB, AuB), AU(483ad0, AuAny, AuW, AuW), AUF(4796f0, AuAny, AuW, AuX, AuW), AUF(4797b0, AuAny, AuW, AuB), AUF(479630, AuAny, AuW, AuW), AU(9402f0, AuAny, AuW), AUC(47b570, AuAny)}, oat_levels(), 3000},
            {0x4c9260, oat_page, given, wordy_texts({all_there, child, AU(4b7ad0, AuFirst, AuW, AuW, AuW, AuW, AuW)}), {0x12f4cb8, 0x12f4cd4, 0x12f4cf0, 0x12f4d0c, 0x12f4d28, 0x12f4d44, 0x12f4d60, 0x12f4d7c}, 3000},
            {0x596e10, oat_stock, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {AU(595dd0, AuAny, AuW, AuW, AuW, AuW)}, {}, 10000},
            {0xae3470, oat_by_name, nothing, wordy_texts({handle, let_go, {0xcd5640, (void *)oat_ordered}, {0xae1620, (void *)&auc_assigned<0xae1620>}}), {0x13ce570}, 5000},
            {0xa38860, oat_steps, nothing, {AU(a36b40, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(6b0150, AuAny, AuW), AU(6835a0, AuAny, AuW), unlistened, AU(6b0ea0, AuAny, AuW)}, {}, 5000},
            {0x9dca50, oat_rides, given, wordy_texts({handle, no_handle, let_go, AUC(6c1da0, AuAt<AU_D + 0x100>), {0x4cce80, (void *)oat_next}, {0x5501e0, (void *)oat_choice_refs}, AU(6a0b20, AuAny, AuW, AuW), AU(6a0560, AuAny, AuW), AU(6a0040, AuAny, AuW, AuW), {0x4c0850, (void *)oat_name}}), {0x12f4e4c, 0x12f5494, 0x13cde74, 0x12f51b4, 0x13d0680, 0x1305dd8}, 10000},
            {0xa21490, oat_triggers, nothing, wordy_texts(with(joins, {room, AU(6a0b20, AuAny, AuW, AuW), AU(6a0560, AuAny, AuW), {0xa20c50, (void *)oat_trigger}})), {}, 3000},
            {0x6cd410, oat_research, says_two, wordy_texts({all_there, asked, box, AU(6c3870, AuAny, AuW, AuW), {0x6c5f50, (void *)oat_said}, AU(6c3970, AuAny, AuW), AU(6c8180, AuAt<AU_D>, AuW, AuW, AuW)}), {0x1305e20, 0x10ef3b4, 0x130068c}, 5000},
        });
    }
#endif
