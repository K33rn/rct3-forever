// The bodies made of points moved on (forever/src/rewrite/repeats_zzzzzzzzr.cpp): with the bodies of repeats_zzf.inc.
#if EQUIV_PART == 1
enum : U { TAMARISK_GRID = 0x15000, TAMARISK_SQUARES = 0x15100, TAMARISK_LINKS = 0x14400, TAMARISK_FACES = 0x1342a00 };
struct TamariskPiece { typedef U T; static U out(U) { return dev_next() % 2 ? ic_p(0x15e00) : 0; } };
static void tamarisk_face(float y) {   // one more face that is near
    U &many = rpv_global(0x13429e8);
    for (U k = 0; k < 12; k++) *(float *)(uintptr_t)(TAMARISK_FACES + many * 0x40 + k * 4) = rpx_float() + y;
    *(U *)(uintptr_t)(TAMARISK_FACES + many++ * 0x40 + 0x30) = dev_next() % 4;
}
static void tamarisk_noted(U at) {   // the faces there are, as far as they are written to
    const U many = rpv_global(0x13429e8);
    dev_note(at, many);
    for (U i = 0; i < many; i++) for (U c = 0; c < 3; c++) restharrow_all(at, (const void *)(uintptr_t)(TAMARISK_FACES + i * 0x40 + c * 0x10), 3);
    for (U i = 0; i < many; i++) dev_note(at, *(U *)(uintptr_t)(TAMARISK_FACES + i * 0x40 + 0x30));
}
template <U AT> static U __thiscall tamarisk_off(U self, U *body, float *deepest) {
    h6_note<AT>(self, ic_self(0) - ic_self(0)), dev_note(AT, h6_at(body)), tamarisk_noted(AT), *deepest = rpx_float();
    for (U i = 0; i < body[4]; i++) {
        float *const node = ((float **)(uintptr_t)body[3])[i];
        for (U k = 4; k < 7; k++) dev_note(AT, node[k]), node[k] += (float)(int)(dev_next() % 200 - 100) / 900;
    }
    return dev_next();
}
static U __thiscall tamarisk_corners(U grid, float *to, U column, U row) {
    h6_note<7004252>(grid, column, row);
    for (U i = 0; i < 4; i++) to[i * 4] = (float)column + (i & 1), to[i * 4 + 1] = *arena<float>(TAMARISK_SQUARES + (row * 5 + column) * 24 + i * 4) + (dev_next() % 4 ? 0 : 0.5f), to[i * 4 + 2] = (float)row + (i >> 1);
    return dev_next();
}
static void *__thiscall tamarisk_near(U *look, U most, U *room, const U *with, const U *without) { return dev_note(0x488290, most), dev_note(0x488290, (U)(room - look)), rpx_words<0x488291, 2>(with), rpx_words<0x488292, 2>(without), look[0] = 7, look; }
static U __thiscall tamarisk_looks(U self, const U *low, const U *high, const U *look) {
    h6_note<0x48c5d0>(self, look[0], look[0x1a]), rpx_words<0x48c5d1, 3>(low), rpx_words<0x48c5d2, 3>(high), tamarisk_noted(0x48c5d0);
    for (U k = dev_next() % 3; k; k--) tamarisk_face(0);
    return dev_next();
}
static U __thiscall tamarisk_warned(U self, const U *low, const U *high, const U *told) { return h6_note<0x7bb4d0>(self, told[0], told[0x41], told[0x42] & 0xff), rpx_words<0x7bb4d1, 3>(low), rpx_words<0x7bb4d2, 3>(high), dev_next(); }
static U __fastcall tamarisk_boxed(U *body) { return dev_note(0xa6f3a0, h6_at(body)), dev_next(); }
static U *__thiscall tamarisk_water(U *room, U a, U b, U c) { return h6_note<0x947720>((U)(uintptr_t)room, a, b, c), room[11] = dev_next(), rpv_global(0x133a270) = (U)(uintptr_t)room, room; }
static void tamarisk_world(Rng &r) {
    soft_two(r), rc_noise(r, 0x15000, 0x16000);
    *arena<U>(0x2c) = 0x8000, *arena<U>(0x34) = 0x8000;
    const U bodies = (U)r.range(0, 2), nodes = (U)r.range(0, 5);
    float *const world = arena<float>(IC_SELF);
    ic_self(0x6c) = ic_p(0x15f00), ic_self(0x74) = bodies, *arena<U>(0x15f00) = ic_p(SOFT_ONE), *arena<U>(0x15f04) = ic_p(SOFT_TWO);
    for (U b : {(U)SOFT_ONE, (U)SOFT_TWO}) {
        U *const w = arena<U>(b);
        float *const f = arena<float>(b);
        static const U FLAGS[] = {0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 4, 8, 1, 2};
        w[0x11] = 0;
        for (U one : FLAGS) if (r.range(0, one == 0x2000 || one == 0x800 ? 4 : 1) == 0) w[0x11] |= one;
        f[0x38 / 4] = r.range(0, 2) ? r.real(0, 0.03f) : r.real(0, 1), w[7] = r.range(0, 6) ? 0 : ic_p(b == SOFT_ONE ? SOFT_TWO : SOFT_ONE), w[8] = r.range(0, 6) ? 1 : ic_p(b == SOFT_ONE ? SOFT_TWO : SOFT_ONE), w[9] = (U)r.range(0, 2);
        for (U k = 0; k < 3; k++) f[0x24 + k] += r.range(0, 1) ? r.real(-4, 4) : r.real(-0.3f, 0.3f);
        *arena<uint8_t>(b + 0xa2) = (uint8_t)r.range(0, 1);
    }
    // the land, five squares by five
    const float *const low = arena<float>(SOFT_ONE + 0x70);
    rpv_global(0x1311650) = r.range(0, 19) ? ic_p(0x14b00) : 0, *arena<U>(0x14b54) = ic_p(TAMARISK_GRID), rpv_global(0x133a270) = r.range(0, 9) ? ic_p(0x15e80) : 0, rpv_global(0x1306cd0) = aspen_or_none(r, 0x15ec0), rpv_global(0x12f4634) = aspen_or_none(r, 0x15ee0);
    rpq_table(TAMARISK_GRID, swift_table(0), {{0x2c, (void *)tamarisk_corners}});
    *arena<U>(TAMARISK_GRID + 4) = (*arena<U>(TAMARISK_GRID + 4) & ~0xffffu) | 0x0505, *arena<U>(TAMARISK_GRID + 0x24) = ic_p(TAMARISK_SQUARES);
    *arena<float>(TAMARISK_GRID + 0xc) = low[0] - r.real(-2, 5), *arena<float>(TAMARISK_GRID + 0x10) = low[2] - r.real(-2, 5), *arena<float>(TAMARISK_GRID + 0x14) = r.real(0.8f, 3), *arena<float>(TAMARISK_GRID + 0x18) = r.real(0.8f, 3);
    const float ground = low[1] + r.real(-0.5f, 2);
    for (U i = 0; i < 25; i++) {
        for (U k = 0; k < 4; k++) *arena<float>(TAMARISK_SQUARES + i * 24 + k * 4) = ground + (r.range(0, 2) ? r.real(-1, 1) : 0);
        *arena<uint8_t>(TAMARISK_SQUARES + i * 24 + 0x13) = (uint8_t)(r.range(0, 1) ? 0 : r.range(0, 255));
    }
    *arena<U>(0x15f20) = (U)(int)low[1] + (U)r.range(-1, 2), *arena<U>(0x15e00 + 0x120) = (U)r.range(0, 1), *arena<U>(0x15e00 + 0x134) = (U)(int)low[1] + (U)r.range(-1, 2);
    // the springs, and the nodes that are kept in
    ic_self(0x40) = ic_p(0x15f40), ic_self(0x48) = nodes, ic_self(0x4c) = ic_p(0x15f80), ic_self(0x50) = (U)r.range(0, 2), ic_self(0x54) = ic_p(0x15fc0), ic_self(0x5c) = (U)r.range(0, 2);
    for (U k = 0; k < 3; k++) world[8 + k] = low[k] + r.real(-3, 1), world[0xc + k] = low[k] + r.real(1, 4);
    for (U i = 0; i < 5; i++) *arena<U>(0x15f40 + i * 4) = ic_p(SOFT_NODES + (i & 1) * 0x800 + (i >> 1) * 0x80);
    if (r.range(0, 2) == 0) *arena<float>(SOFT_NODES) = 0;
    for (U g = 0; g < 2; g++) {
        *arena<U>(0x15f80 + g * 12) = ic_p(0x15fa0 + g * 8), *arena<U>(0x15f84 + g * 12) = (U)r.range(0, 2);
        for (U k = 0; k < 2; k++) {
            const U its = TAMARISK_LINKS + (g * 2 + k) * 0x20;
            *arena<U>(0x15fa0 + g * 8 + k * 4) = ic_p(its), *arena<U>(its) = ic_p(SOFT_NODES + (U)r.range(0, 1) * 0x80), *arena<U>(its + 4) = ic_p(SOFT_NODES + (U)r.range(2, 3) * 0x80 + (U)r.range(0, 1) * 0x800);
            *arena<float>(its + 8) = r.real(0.5f, 3), *arena<U>(its + 0x10) = (r.next() & ~0xffu) | (U)r.range(0, 1), *arena<float>(its + 0x1c) = r.real(0, 0.5f);
        }
        *arena<U>(0x15fc0 + g * 4) = ic_p(0x15fd0 + g * 4), rpq_table(0x15fd0 + g * 4, swift_table(1), {AUV(0, 7004253, AuAny, AuW)});
    }
}
static U *__thiscall tamarisk_land(U *room, U a, U b, U c) { return h6_note<0x8d63a0>((U)(uintptr_t)room, a, b, c), room[11] = dev_next(), room[0x15] = ic_p(TAMARISK_GRID), rpv_global(0x1311650) = (U)(uintptr_t)room, room; }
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
            {0xa75a00, tamarisk_world, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, {{0xbcdfc0, (void *)re_alloc}, {0x8d63a0, (void *)tamarisk_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), AU(800860, AuAny, AuW), {0xa73df0, (void *)&tamarisk_off<0xa73df0>}, {0xa72f80, (void *)&tamarisk_off<0xa72f80>}, AU(a705b0, AuAny, AuW, AuW, AuW), {0xa6f3a0, (void *)tamarisk_boxed}, AU(a6ef50, AuYes, AuW), {0x488290, (void *)tamarisk_near}, AU(4882d0, AuAny, AuW), {0x48c5d0, (void *)tamarisk_looks}, {0x7bb4d0, (void *)tamarisk_warned}, AU(7b6180, AuAny, AuW, AuW), {0x947720, (void *)tamarisk_water}, AU(93da00, AuYes, AuW, AuW, AuW, AuOutW<1>, AuOut<1>), AU(a9f170, TamariskPiece, AuW, AuIn<3>), AU(48a400, AuAny, AuW)}, {0x13429e8, 0x1311650, 0x133a270, 0x1306cd0, 0x12f4634, 0x10f20f0, 0x13429ec, 0x10f2100, 0x10f2104, 0x10f2108, 0x10f2110, 0x10f2114, 0x10f2118, 0x10f2120, 0x10f2124, 0x10f2128}, 60000},
        });
    }
#endif
