// Twenty-two larger functions: numbers and sections written with their sum, notes read back, a glow's sizes, quads, parts and models ended, paths joined, a panel set, a tree of threes made less, walls, who goes with whom, edges, amounts, rows, corners' rooms, marks, skins (forever/src/rewrite/repeats_zzzzzq.cpp).
#if EQUIV_PART == 1
static void mallow_numbers(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14100), rpq_table(IC_SELF, swift_table(0), {AUV(8, 7003058, AuAny, AuW, AuW)}), ic_self(0x28) = (U)r.range(0, 8) * 4;
    *arena<U>(0x14004 + ic_self(0x28)) = ic_p(0x14200), *arena<U>(0x14008 + ic_self(0x28)) = (U)r.range(-1, 5);
}
static void mallow_sections(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14100);
    static const char *const NAMES[] = {"", "a", "park", "a longer name"};
    const auto section = [&](U at, U below, U step, int most) {
        *arena<U>(at + 0xc) = ic_p(at + 0x30), *arena<U>(at + 0x18) = (U)r.range(most ? -1 : 0, most), *arena<U>(at + 0x1c) = ic_p(0x15000 + (U)r.range(0, 3) * 0x20), *arena<U>(at + 0x20) = ic_p(0x15000 + (U)r.range(0, 3) * 0x20);
        for (U k = 0; k < 3; k++) *arena<U>(at + 0x30 + k * 4) = ic_p(below + k * step);
    };
    for (U k = 0; k < 4; k++) strcpy(arena<char>(0x15000 + k * 0x20), NAMES[k]);
    section(IC_SELF, 0x14200, 0x40, 3);
    for (U k = 0; k < 3; k++) section(0x14200 + k * 0x40, 0x14400, 0x40, 2), section(0x14400 + k * 0x40, 0x14400, 0, 0);
}
static void mallow_saved(Rng &r, U at, int most) {   // some of it is held
    const int first = r.range(0, 0x100);
    *arena<U>(at + 4) = (U)(first - (r.range(0, 5) == 0)), *arena<U>(at + 8) = (U)first, *arena<U>(at + 0xc) = (U)(first + r.range(0, most));
}
static void mallow_sixes(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x15000), ic_self(4) = ic_p(0x14100), *arena<U>(0x14128) = (U)r.range(0, 9) * 4;
    mallow_saved(r, 0x15000, 0x60), *arena<U>(0x15018) = (U)r.range(-1, 4);
}
static void mallow_notes(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x16000), mallow_saved(r, 0x14000, r.range(0, 1) ? 0x300 : 0x40);
    const U first = (U)(r.range(0, 2) ? r.range(0, 0x20) : r.range(0x160, 0x180)), second = (U)(r.range(0, 2) ? r.range(0, 0x20) : r.range(0x70, 0x90));
    apt_set(0x14014, (uint8_t)first), apt_set(0x14015, (uint8_t)(first >> 8)), apt_set(0x14016 + first, (uint8_t)second), apt_set(0x14017 + first, (uint8_t)(second >> 8));
}
// a glow
static void *__cdecl mallow_rooms(U size) { return size > 16 && dev_next() % 6 == 0 ? (dev_note(0xbcdfd1, size), nullptr) : re_alloc(size); }
static void mallow_glow(Rng &r) {
    strewn_args(r, 0), ic_self(0) = ic_p(0x14000), ic_self(4) = (U)r.range(1, 4), ic_self(8) = ic_p(0x14100);
    for (U k = 0; k < 4; k++) for (U j = 0; j < 4; j++) *arena<U>(0x14100 + k * 0x30 + j * 4) = (U)r.range(-1, 4);
}
static void mallow_quads(Rng &r) { strewn_args(r, 0), alkanet_device(r), ic_self(0x48) = (U)r.range(-1, 4), ic_self(0x4c) = ic_p(0x14000); }
// parts ended
static void mallow_parts(Rng &r) {
    strewn_args(r, 0), nt_handles();
    for (U k = 0; k < 7; k++) ic_self(0x60 + k * 0x14) = ic_p(0x14000 + k * 0x10), *arena<U>(0x1400c + k * 0x10) = aspen_or_none(r, 0x14100), ic_self(0xe8 + k * 4) = aspen_or_none(r, 0x14200 + k * 0x10), rpq_table(0x14200 + k * 0x10, swift_table(1), {AUV(0x10, 7003060, AuMaybe<0x14300>, AuW), AUV(0, 7003061, AuAny, AuW, AuW)});
    rpq_table(0x14100, swift_table(0), {AUV(4, 7003059, AuAny, AuW)});
    sumac_nodes(IC_SELF + 0x44, 0x14400, (U)r.range(0, 3), 0x14500, 0x40);
    for (U k = 0; k < 3; k++) clover_ring(0x14508 + k * 0x40, 0x14600 + k * 0x10), rpq_table(0x14500 + k * 0x40, swift_table(2), {AUV(0, 7003062, AuAny, AuW)});
    clover_ring(IC_SELF + 0x128, 0x14700), clover_ring(IC_SELF + 0x10c, 0x14710);
}
// a path joined
static U __thiscall mallow_side(U path, U way, U is_high, U *its, U *unused) { return h6_note<0xab0520>(path, way, is_high), *its = dev_next(), *unused = dev_next(), BasilSo::out(0); }
static void mallow_path(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14200), arena<U>(0x60)[1] = ic_p(0x14000), *arena<U>(0x1413c) = r.range(0, 7) ? r.next() : ic_p(0x14200), *arena<U>(0x14128) = (U)r.range(-3, 200), *arena<U>(0x1412c) = (U)r.range(-3, 200), *arena<U>(0x14120) = (U)r.range(1, 3);
}
// a panel
static void mallow_panel(Rng &r) {
    strewn_args(r, 0), ic_self(0x5d8) = ic_p(0x14000), ic_self(0x80c) = (U)r.range(-1, 6), ic_self(0x144) = (U)r.range(-1, 6), ic_self(0x5dc) = aspen_id(r), sumac_nodes(IC_SELF + 0x7c8, 0x14100, (U)r.range(0, 3), 0x14200, 0x10);
    for (U k = 0; k < 5; k++) apt_byte(r, 0x14020 + k, 2), ic_self(0x5f0 + k * 4) = (U)r.range(0, 2);
}
// a branch gone
static void mallow_branch(Rng &r) {
    const U nodes[4] = {IC_SELF, 0x14000, 0x14040, 0x14080}, which = (U)r.range(0, 2);
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(nodes[which + 1]);
    for (U n = 0; n < 4; n++) {
        *arena<U>(nodes[n]) = ic_p(0x14f00);
        for (U k = 0; k < 3; k++) *arena<U>(nodes[n] + 0x10 + k * 12) = n ? aspen_or_none(r, 0x14400 + n * 0x100 + k * 0x40) : ic_p(nodes[k + 1]);
        if (r.range(0, 1)) for (U j = 0; j < 3; j++) *arena<U>(nodes[n] + 0x20 + j * 4) = 0;
    }
    if (which == 2) ic_self(0x28) = ic_p(nodes[3]);
    *arena<U>(0x14f08) = aspen_or_none(r, 0x14f10), rpq_table(0x14f10, swift_table(0), {AUV(8, 7003063, AuAny, AuW, AuW)});
}
// the weather ended
static void mallow_weather(Rng &r) {
    strewn_args(r, 0);
    static const uint8_t ALL[] = {0x48, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x78, 0x7c, 0x80, 0x84, 0x88, 0x8c, 0x90, 0x94};
    U n = 0;
    for (const U one : ALL) ic_self(one) = aspen_or_none(r, 0x14000 + n * 0x10), rpq_table(0x14000 + n++ * 0x10, swift_table(0), {AUV(0, 7003064, AuAny, AuW, AuW)});
    ic_self(0x1c) = ic_p(0x14200), ic_self(0x20) = (U)r.range(0, 2), ic_self(0x2c) = (U)r.range(0, 2), ic_self(0x34) = (U)r.range(0, 3), ic_self(0x38) = (U)r.range(0, 6);
    for (U k = 0; k < 6; k++) *arena<U>(0x14200 + k * 4) = aspen_or_none(r, 0x14000 + k * 0x10);
    ic_self(0x4c) = aspen_or_none(r, 0x14300), *arena<U>(0x14308) = aspen_or_none(r, 0x14344), ic_self(0x18) = aspen_or_none(r, 0x14400), rpv_global(0x1309e20) = aspen_or_none(r, 0x14440), rpv_global(0x1306cd0) = r.next();
}
// a wall
static U __thiscall mallow_square(U self, U x, U z, U make) { return h6_note<0x8fed20>(self, x, z, make), dev_next() % 6 ? ic_p(0x14000 + dev_next() % 2 * 0x40) : 0; }
static U __thiscall mallow_wall_at(U self, U x, U z, U way, U *which) { return h6_note<0x8fef80>(self, x, z, way), *which = dev_next() % 4, dev_next() % 5 ? ic_p(0x14200) : 0; }
static void mallow_wall(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = (U)r.range(-2, 99), arena<U>(0x60)[1] = (U)r.range(-2, 99), apt_byte(r, 0x68, 1), apt_byte(r, 0x6c, 1);
    *arena<U>(0x1400c) = aspen_or_none(r, 0x14100), *arena<U>(0x1404c) = aspen_or_none(r, 0x14140), ic_self(0x30) = ic_p(0x14300), ic_self(0x34) = (U)r.range(1, 4), rpv_global(0x133a028) = r.next(), rpv_global(0x133a02c) = r.next();
    if (!arena<uint8_t>(0x68)[0]) arena<U>(0x60)[2] = r.next() & ~0xffu;
}
// who goes with whom
static U __thiscall mallow_things(U whose, U *all) { return h6_note<0x72f060>(whose), *all = ic_p(0x14200), dev_next() % 4; }
static void mallow_goes(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = r.range(0, 9) ? ic_p(0x14100) : 0, rpv_global(0x130638c) = 0, rpv_global(0x13063a0) = 1;
    const std::vector<std::pair<U, void *>> own = {AUV(0x30, 7003065, AuUpTo<7>, AuW)};
    rpq_table(0x14000, swift_table(3), own), *arena<U>(0x140a4) = (U)r.range(0, 1);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), own, 2, 1), tarn_class<0x10e80>(r, 0x15200, swift_table(1), own, 2, 1), tarn_class<0x10f00>(r, 0x15400, swift_table(2), own, 2, 1);
    for (U at : {0x10e18u, 0x10e98u, 0x10f18u}) *arena<U>(at) = 7;
    for (U k = 0; k < 3; k++) *arena<U>(0x14200 + k * 4) = ic_p(0x15000 + k * 0x200), apt_set(0x1508b + k * 0x200, (uint8_t)(r.range(0, 2) ? 2 : r.range(0, 3))), apt_set(0x150d0 + k * 0x200, (uint8_t)r.range(0, 1)), apt_set(0x150d1 + k * 0x200, (uint8_t)r.range(0, 1)), *arena<U>(0x150a4 + k * 0x200) = (U)r.range(0, 1);
}
// edges
static void mallow_edges(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[1] = ic_p(0x14000), apt_byte(r, 0x68, 1), *arena<U>(0x14024) = aspen_or_none(r, 0x14040), ic_self(0x5c) = ic_p(0x15000);
    for (U k = 0; k < 2; k++) *arena<U>(0x14000 + k * 4) = (U)r.range(-2, 3), *arena<U>(0x14008 + k * 4) = *arena<U>(0x14000 + k * 4) + (U)r.range(-1, 4), ic_self(0x4c + k * 4) = (U)r.range(-1, 1), ic_self(0x54 + k * 4) = (U)r.range(1, 5), ic_self(0x64 + k * 4) = (U)r.range(-3, 3), ic_self(0x6c + k * 4) = (U)r.range(0, 6);
}
// models ended
static void mallow_models(Rng &r) {
    strewn_args(r, 0), ic_self(0) = aspen_or_none(r, 0x14010), ic_self(0xc) = ic_self(0) ? (U)r.range(-1, 3) : 0, ic_self(0x14) = ic_p(0x15b00), ic_self(0x24) = (U)r.range(-1, 4), ic_self(0x2c) = aspen_or_none(r, 0x16004), ic_self(0x38) = ic_self(0x2c) ? (U)r.range(-1, 3) : 0, ic_self(0x30) = aspen_id(r), ic_self(4) = aspen_id(r);
    rpq_table(0x15800, swift_table(0), {AUV(0, 7003066, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) {
        *arena<U>(0x14010 + 0x58 + k * 0x70) = aspen_or_none(r, 0x15000 + k * 0x10), sumac_nodes(0x15000 + k * 0x10, 0x15100 + k * 0x80, (U)r.range(0, 3), 0x15400 + k * 0x40, 0x10);
        for (U j = 0; j < 3; j++) *arena<U>(0x15404 + k * 0x40 + j * 0x10) = aspen_or_none(r, 0x15800);
        *arena<U>(0x14010 + 0x54 + k * 0x70) = aspen_or_none(r, 0x15900 + k * 0x40), rpq_table(0x15930 + k * 0x40, swift_table(1), {AUV(0, 7003067, AuAny, AuW, AuW)}), *arena<U>(0x1600c + k * 0x24) = aspen_or_none(r, 0x16100 + k * 0x10);
    }
}
// an amount
static void mallow_amount(Rng &r) {
    strewn_args(r, 0), ic_self(0x15c) = ic_p(0x1c240), *arena<U>(0x1c24c) = r.range(0, 9) ? ic_p(0x15000) : 0, ic_self(0x154) = (U)r.range(-1, 16), rpv_global(0x12f4c64) = 0, rpv_global(0x13cdf10) = 1, rpv_global(0x13ce968) = 2;
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {AUV(0xe4, 7003068, AuAny, AuW), AUV(0xe8, 7003069, AuAny, AuW), AUV(0xec, 7003070, AuAny, AuW)}, 1u << r.range(0, 2), r.range(0, 3) ? 0 : 7);
    *arena<float>(0x15130) = (float)r.range(-9000, 9000) / 700;
}
// rows
static void mallow_rows(Rng &r) {
    const int many = r.range(-1, 5), before = r.range(0, 4), across = r.range(-1, 3);
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)many, ic_self(0x10) = (U)across, ic_self(0x14) = (U)(many > 0 ? before : 0), ic_self(0x18) = ic_self(0x14) && across > 0 ? ic_p(0x14000) : aspen_or_none(r, 0x14000);
    for (U k = 0; k < 12; k++) *arena<U>(0x1400c + k * 20) = aspen_id(r);
}
// corners' room
static U __stdcall mallow_buffer(U device, U size, U how, U a, U b, U *made, U c) { return h6_note<7003071>(device, size, how, a, b, c), *made = dev_next(), dev_next() % 5 ? 0 : dev_next() | 1; }
static void mallow_room(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 1 << r.range(0, 14)), arena<U>(0x60)[1] = (U)r.range(0, 1 << r.range(0, 14)), rpv_global(0x13d3172) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    ic_self(4) = ic_p(0x14000), *arena<U>(0x1424c) = ic_p(0x14600), rpq_table(0x14600, swift_table(0), {{0x68, (void *)mallow_buffer}}), clover_ring(0x14900, 0x14910);
    for (U j = 0; j < 3; j++) {
        sumac_nodes(0x15000 + j * 0x100, 0x15010 + j * 0x100, (U)r.range(0, 3), 0x16000 + j * 0x100, 0x40);
        for (U k = 0; k < 3; k++) apt_byte(r, 0x16024 + j * 0x100 + k * 0x40, 2);
    }
    for (U k = 0; k < 16; k++) ic_self(0x24 + k * 0x18) = *arena<U>(0x15000 + k % 3 * 0x100), ic_self(0x34 + k * 0x18) = ic_p(0x14900);
    ic_self(0x1b4) = ic_p(0x14900), sumac_nodes(IC_SELF + 0x1a4, 0x14700, (U)r.range(0, 3), 0x14800, 0x10);
    for (U k = 0; k < 3; k++) rpq_table(0x14800 + k * 0x10, swift_table(1), {AUV(8, 7003072, AuNoneMostly, AuW, AuW, AuW, AuW)});
}
// marks
static bool mallow_found(U many, U *where) {
    const bool is_there = many && dev_next() % 2;
    return *where = dev_next() % (is_there ? many : many + 1), is_there;
}
static U __thiscall mallow_key(const U *all, U key, U *where) { return h6_note<0x84f1a0>((U)(uintptr_t)all, key), (dev_next() & ~0xffu) | mallow_found(all[1], where); }
static U __thiscall mallow_same(const U *all, const U *how, U *where) { return h6_note<0x84f280>(all[0], how[0]), (dev_next() & ~0xffu) | mallow_found(all[2], where); }
static void mallow_marks(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = (U)r.range(0, 2), arena<U>(0x60)[2] = ic_p(0x14000), *arena<U>(0x14008) = (U)r.range(0, 2);
    for (U k = 0; k < 3; k++) {
        ic_self(k * 12) = ic_p(0x14100 + k * 0x40), ic_self(k * 12 + 4) = (U)r.range(0, 4), ic_self(k * 12 + 8) = ic_self(k * 12 + 4) + (U)r.range(0, 1);
        for (U j = 0; j < 4; j++) *arena<U>(0x14100 + k * 0x40 + j * 4) = ic_p(0x14400 + j * 0x20);
    }
    for (U j = 0; j < 4; j++) {
        const U at = 0x14400 + j * 0x20;
        *arena<U>(at + 4) = ic_p(0x14800 + j * 0x40), *arena<U>(at + 8) = (U)r.range(0, 4), *arena<U>(at + 12) = *arena<U>(at + 8) + (U)r.range(0, 1);
        for (U k = 0; k < 4; k++) *arena<U>(0x14800 + j * 0x40 + k * 4) = ic_p(0x15000 + k * 0x80);
    }
}
// skins
static U __fastcall mallow_shape(U kind, U corners, U triangles, U many, U a, U b, U c, U d, U e, U f) { return h6_note<0xbe8fe0>(kind, corners, triangles, many, a, b, c, d, e, f), ic_p(0x14100); }
static U __thiscall mallow_where(U *where, U corners, U like) {
    dev_note(0xc31770, corners), dev_note(0xc31770, like);
    return where[0] = dev_next() % 9, where[4] = ic_p(0x16e00 + dev_next() % 16), dev_next();
}
static void mallow_skins(Rng &r) {
    strewn_args(r, 2), alkanet_device(r), arena<U>(0x60)[1] = ic_p(0x14000), ic_self(0) = ic_p(0x14040), ic_self(8) = aspen_id(r), ic_self(0x10) = ic_p(0x14060), *arena<U>(0x14060) = ic_p(0x14100), ic_self(0x1c) = ic_p(0x15000);
    ic_self(0x28) = (U)r.range(0, 3), ic_self(0x30) = ic_p(0x16c00), ic_self(0x34) = (U)r.range(0, 3), ic_self(0x38) = (U)r.range(-1, 1), apt_byte(r, IC_SELF + 0x3c, 1), ic_self(0x40) = r.next() & (r.range(0, 2) ? ~0u : ~0x30u), ic_self(0x44) = (U)r.range(0, 3), rpv_global(0x13d3184) = (U)r.range(0, 2);
    ic_self(4) = (int)ic_self(0x38) >= 0 || r.range(0, 4) ? ic_p(0x16800) : 0;
    for (U k = 0; k < 3; k++) *arena<U>(0x14040 + k * 4) = (U)r.range(0, 5);
    rpq_table(0x14000, swift_table(2) + 0x80, {AUV(4, 7003073, AuAny, AuW, AuW, AuW)}), rpq_table(0x14100, swift_table(1) + 0x80, {AUV(0x14, 7003074, AuAt<0x15040>, AuW), AUV(0x18, 7003075, AuAny, AuW, AuW, AuW)});
    *arena<U>(0x1429c) = ic_p(0x142a0), rpq_table(0x142a0, swift_table(3) + 0x80, {AUV(4, 7003076, AuAt<0x16900>, AuW, AuW, AuW)});
    rpq_table(0x15000, swift_table(1), {AUV(0, 7003077, AuAny, AuW, AuW), AUV(8, 7003078, AuAt<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 7003079, AuAny, AuW)});
}
// rooms that many have
static void mallow_shared(Rng &r) {
    strewn_args(r, 0);
    const auto one = [&]() { return ic_p(0x14400 + (U)r.range(0, 7) * 0x10); };
    for (U k = 0; k < 8; k++) *arena<U>(0x14400 + k * 0x10) = (U)r.range(1, 3);
    sumac_nodes(IC_SELF + 0xc, 0x14000, (U)r.range(0, 3), 0x14200, 0x20), sumac_nodes(IC_SELF + 0x24, 0x14600, (U)r.range(0, 3), 0x14700, 0x10);
    for (U k = 0; k < 3; k++) {
        ic_self(k * 4) = one(), *arena<U>(0x14200 + k * 0x20) = one(), *arena<U>(0x14704 + k * 0x10) = one(), clover_ring(0x14208 + k * 0x20, 0x14500 + k * 0x10);
        if (r.range(0, 5) == 0) *arena<U>(0x14008 + k * 0x10) = 0;
        if (r.range(0, 5) == 0) *arena<U>(0x14608 + k * 0x10) = 0;
    }
}
static void mallow_borders(Rng &r) {
    strewn_args(r, 2);
    for (U k = 0; k < 2; k++) arena<U>(0x60)[k] = (U)r.range(0, 2), ic_self(0x40 + k * 8) = (U)r.range(0, 1), ic_self(0x44 + k * 8) = (U)r.range(0, 2);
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
            {0x45b690, mallow_numbers, given_two, {{0xbe4060, (void *)sedge_wrote}}, {}, 20000},
            {0x808910, mallow_sections, given, {{0xbe4060, (void *)sedge_wrote}}, {}, 20000},
            {0x470b20, mallow_sixes, given_three, {alloc, {0x809210, (void *)alkanet_past}, AU(be8230, AuAny, AuW, AuW, AuW)}, {}, 30000},
            {0x806610, mallow_notes, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U))fn)(a[0], a[1]), 0u; }, {{0x809210, (void *)alkanet_past}}, {}, 40000},
            {0x8f7500, mallow_glow, nothing, {{0xbcdfd0, (void *)mallow_rooms}, AUC(bce010, AuAny, AuW), AU(8f47f0, AuAny, AuW, AuW), AU(8eef10, AuAny, AuW, AuW, AuW), AU(8f4b50, AuAny, AuW), AU(8ef1e0, AuAny, AuW, AuW, AuW, AuW), AU(8efd20, AuAny, AuW, AuW, AuW, AuW), AU(8f28b0, AuAny, AuW, AuW, AuW), AU(8f33f0, AuAny, AuW), AU(8f4df0, AuAny, AuW), AU(8f3b90, AuAny, AuW)}, {}, 20000},
            {0x9e13b0, mallow_quads, nothing, {AUF(bec340, AuAt<0x15000>, AuW, AuW, AuW), AUF(bffb60, AuAt<0x15040>, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}}, {0x13d0db8}, 20000},
            {0x785f70, mallow_parts, nothing, {let_go, no_handle, AU(a28ce0, AuAny, AuW), AUC(bce000, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(800940, AuAny, AuW)}, {}, 20000},
            {0xaa03d0, mallow_path, given_two, {AU(aae8d0, AuAny, AuW, AuW), {0xab0520, (void *)mallow_side}, AUF(8438e0, AuAny, AuW, AuW), AU(aa02d0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 30000},
            {0x4f5060, mallow_panel, nothing, {AU(4f3ad0, AuAny, AuW, AuW, AuW), AU(4f3b90, AuAny, AuW, AuW, AuW), AU(4f0c70, AuAny, AuW, AuW, AuW), AU(4f0e80, AuAny, AuW, AuW, AuW), AU(5890f0, BasilSo, AuW, AuW, AuW, AuW), AU(589420, AuAny, AuW, AuB)}, {}, 20000},
            {0xbe7b00, mallow_branch, given, {AUC(bce000, AuAny, AuW), AU(be7db0, AuAny, AuW)}, {}, 30000},
            {0x7b8e10, mallow_weather, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(7b4f10, AuAny, AuW), AU(7e7410, AuAny, AuW), AU(478360, AuAny, AuW), AU(8fb110, AuAny, AuW), AU(cd2b50, AuAny, AuW)}, {0x1309e20, 0x1306cd0}, 20000},
            {0x8ff1c0, mallow_wall, given_four, {{0x8fed20, (void *)mallow_square}, AU(8fee20, AuAt<0x14200>, AuW, AuW, AuW, AuW, AuW), AU(8fda10, AuAny, AuW), {0x8fef80, (void *)mallow_wall_at}, AUC(bce000, AuAny, AuW)}, {0x133a028, 0x133a02c}, 40000},
            {0x7223a0, mallow_goes, answers_three, {{0x72f060, (void *)mallow_things}, AU(720f70, AuNo, AuW, AuW, AuW, AuW), AU(71e6c0, AuNo, AuW, AuW, AuW, AuB), AU(71d0a0, AuNo, AuW, AuW, AuW, AuB), AU(71d0f0, AuNo, AuW, AuW, AuW, AuB), AU(71ea30, AuNo, AuW, AuW, AuW, AuB), AU(71d140, AuNo, AuW, AuW, AuW, AuB), AU(71d190, AuNo, AuW, AuW, AuW, AuB), AU(71d1e0, AuNo, AuW, AuW, AuW, AuB), AU(71d250, AuNo, AuW, AuW, AuW, AuB), AU(71ea70, AuNo, AuW, AuW, AuW, AuB), AU(71d520, AuNo, AuW, AuW, AuW, AuB), AU(71d590, AuNo, AuW, AuW, AuW, AuB), AU(71d2c0, AuNo, AuW, AuW, AuW, AuB), AU(71eae0, AuNo, AuW, AuW, AuW, AuB), AU(71d670, AuNo, AuW, AuW, AuW, AuB), AU(71d600, AuNo, AuW, AuW, AuW, AuB), AU(71eb50, AuNo, AuW, AuW, AuW, AuB), AU(71ebc0, AuNo, AuW, AuW, AuW, AuB), AU(71d330, AuNo, AuW, AuW, AuW, AuB, AuB), AU(71d3d0, AuNo, AuW, AuW, AuW, AuB, AuB), AU(71d480, AuNo, AuW, AuW, AuW, AuB, AuB)}, {0x130638c, 0x13063a0}, 25000},
            {0xac2100, mallow_edges, given_three, {alloc, AU(ac1b00, AuAny, AuW, AuW, AuW, AuW, AuW), AU(abea00, AuAny, AuW, AuW, AuW, AuW), AU(aa0eb0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 40000},
            {0x40c980, mallow_models, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(cc61a0, AuAny, AuW)}, {}, 20000},
            {0x4d1190, mallow_amount, answers, {AU(4d0fa0, AuAny, AuW), AU(4bfa20, AuAny, AuW), AU(4bf100, AuAny, AuW), AU(4d0fe0, AuAny, AuW), AU(a898f0, AuAny, AuW), AU(a899f0, AuAny, AuW), AU(a89af0, AuAny, AuW), AU(a894c0, AuAny, AuW), AU(a895b0, AuAny, AuW), AU(a896b0, AuAny, AuW), AU(a897d0, AuAny, AuW), AU(a886f0, AuAny, AuW), AU(4d10e0, AuAny, AuW)}, {0x12f4c64, 0x13cdf10, 0x13ce968}, 40000},
            {0x837df0, mallow_rows, given, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {}, 30000},
            {0xbeafc0, mallow_room, answers_two, {all_there, AU(bea680, AuAny, AuW, AuW, AuW, AuW)}, {0x13d3172}, 40000},
            {0x855dd0, mallow_marks, answers_three, {all_there, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x84f1a0, (void *)mallow_key}, {0x84f280, (void *)mallow_same}, AUC(ce7cc0, AuAny), AU(ce7a50, AuUpTo<3>, AuW, AuW, AuB), AU(855b90, AuAny, AuW, AuW)}, {}, 40000},
            {0xcb6c90, mallow_skins, given_two, {{0xbe8fe0, (void *)mallow_shape}, AU(bd4060, AuUpTo<32>, AuW), AUC(c374c0, AuAt<0x14200>), AUF(c31c70, AuAny, AuW, AuW, AuW, AuW, AuW), AU(c30fc0, AuAny, AuW), AUF(bec340, AuAt<0x15000>, AuW, AuW, AuW), {0xc31770, (void *)mallow_where}, AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)re_alloc}, AUF(bf3ba0, AuAny, AuW, AuW, AuW, AuW, AuW, AuB, AuW)}, {0x13d3184, 0x13d0db8}, 40000},
            {0xa1eba0, mallow_shared, nothing, {AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {}, 20000},
            {0x8de6d0, mallow_borders, given_two, {AU(8dd8b0, AuAny, AuW, AuW, AuW), AU(8dd9f0, AuAny, AuW, AuW, AuW), AU(8ddaf0, AuAny, AuW, AuW, AuW), AU(8de100, AuAny, AuW, AuW, AuW), AU(8ddc50, AuAny, AuW, AuW, AuW), AU(8ddda0, AuAny, AuW, AuW, AuW), AU(8ddea0, AuAny, AuW, AuW, AuW), AU(8de000, AuAny, AuW, AuW, AuW)}, {}, 20000},
        });
    }
#endif
