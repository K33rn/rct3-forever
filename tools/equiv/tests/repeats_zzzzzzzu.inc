// A guest who gets to a seat and away from it, the edge of the scenery that a line goes along, a piece carried with the mouse (forever/src/rewrite/repeats_zzzzzzzu.cpp).
#if EQUIV_PART == 1
// a guest
static void selfheal_guest(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), *arena<float>(0x60) = r.real(0, 2);
    const int way = r.range(0, 19) ? r.range(1, 5) : r.range(-1, 6);
    const U stage = (U)(r.range(0, 19) ? r.range(0, 2) : r.range(3, 4));
    ic_self(0xb4) = (U)way, ic_self(0xb8) = r.next(), ic_self(0xbc) = r.next(), ic_self(0xf0) = stage, *arena<float>(self + 0xf4) = r.range(0, 9) ? r.real(0, 6) : 0;
    *arena<U>(0x140b8) = r.range(0, 7) ? (U)r.range(0, 0x140) : 0xf0, *arena<float>(0x140bc) = r.range(0, 1) ? r.real(0, 3) : r.real(0, 300), *arena<float>(0x14118) = r.range(0, 9) ? r.real(0, 3) : 0;
    rpq_table(self, swift_table(1), {AUV(0x40, 7004109, AuAny, AuW)});
    const bool is_there = (way == 5 && stage == 0) || (way == 1 && stage == 2) || r.range(0, 7);
    rpv_global(0x13d0680) = 1, bugle_object(r, 0x15000, 0x15100, 0, 1, 0x100, is_there), *arena<U>(0x1511c) = 6, ic_self(0x44) = ic_p(0x15000);
    if (!((way == 5 && stage == 0) || (way == 1 && stage == 2)) && r.range(0, 9) == 0) *arena<U>(0x1500c) = 0;
    rpq_table(0x15200, swift_table(2), {AUV(0x94, 700410a, AuAny, AuW, AuOut<16>, AuW), AUV(0x98, 700410b, AuAny, AuW, AuW, AuOut<16>)});
    *arena<U>(0x15400) = (U)r.range(1, 4), *arena<U>(0x15404) = ic_p(0x15500), *arena<float>(0x1540c) = r.real(0, 8), au_floats(r, 0x15500, 0x15600, 20);
}
// an edge
static U __thiscall selfheal_square(U self, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)(dev_next() % 2), *row = (uint8_t)(dev_next() % 2), dev_next(); }
static U __thiscall selfheal_land(U self, const U *from, const U *way, float *far_off, U *face, uint8_t *column, uint8_t *row, uint8_t *side, U more) {
    h6_note<0x8c5360>(self, more);
    for (U k = 0; k < 3; k++) dev_note(0x8c5360, from[k]), dev_note(0x8c5360, way[k]);
    *column = (uint8_t)dev_next(), *row = (uint8_t)dev_next(), *side = (uint8_t)dev_next();
    dev_note(0x8c5360, *(U *)far_off);
    if (dev_next() % 3 == 0) return dev_next() & ~0xffu;
    *far_off = (float)(dev_next() % 90) / 10, face[0] = dev_next();
    return 1;
}
static void selfheal_edge(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1);
    *arena<U>(0x14068) = r.range(0, 9) ? r.next() | 1 : r.next() & ~1u, *arena<U>(0x14328) = ic_p(0x14400), *arena<U>(0x14420) = ic_p(0x14500), *arena<U>(0x1450c) = ic_p(0x14600);
    *arena<U>(0x1582c) = r.next(), *arena<U>(0x15854) = ic_p(0x15900), rpv_global(0x10f0c00) = (U)r.range(0, 1), *(float *)0x10f0bfc = r.range(0, 1) ? 0.001f : r.real(0, 2);
    const float square = r.range(0, 1) ? 4.0f : r.real(2, 5), turn = (float)(r.range(0, 1) * 2 - 1);
    *arena<float>(0x15914) = square;
    const bool is_x = r.range(0, 1);
    float way[3] = {is_x ? turn : r.real(-0.05f, 0.05f), r.range(0, 1) ? 0 : r.real(-0.1f, 0.1f), is_x ? r.real(-0.05f, 0.05f) : turn}, from[3], to[3];
    const float length = square * (float)r.range(1, 4);
    for (U k = 0; k < 3; k++) from[k] = k == 1 ? r.real(-9, 9) : square * (float)r.range(-6, 6);
    for (U k = 0; k < 3; k++) to[k] = k == 1 ? from[1] + (r.range(0, 1) ? 0 : r.real(-1, 1)) : from[k] + ((k == 2) == is_x ? length * (float)(r.range(0, 1) * 2 - 1) : 0);
    for (U k = 0; k < 3; k++) *arena<float>(self + 0x180 + k * 4) = from[k] + r.real(-0.45f, 0.45f) * square, *arena<float>(self + 0x1a0 + k * 4) = to[k] + r.real(-0.45f, 0.45f) * square, *arena<float>(self + 0xe0 + k * 4) = way[k];
    const U many = (U)r.range(0, 7);
    *arena<U>(0x14514) = r.range(0, 19) ? many : 0;
    for (U i = 0; i < 7; i++) {
        const float along = r.real(-0.2f, 1.2f), off = r.range(0, 2) ? r.real(-0.24f, 0.24f) * square : r.range(0, 1) ? 0 : r.real(-2, 2) * square;
        for (U k = 0; k < 3; k++) *arena<float>(0x14600 + i * 0x10 + k * 4) = k == 1 ? from[1] + r.real(-1, 1) : from[k] + (to[k] - from[k]) * along + way[k] * off;
    }
    ic_self(0x110) = ic_p(0x15b00), ic_self(0x118) = (U)r.range(0, 3);
    for (U i = 0; i < 3; i++) *arena<U>(0x15b04 + i * 0x1c) = (U)r.range(0, 1), *arena<U>(0x15b08 + i * 0x1c) = (U)r.range(0, 1);
    U list = 0x16000;
    for (U at : {0x370u, 0x394u, 0x39cu, 0x3a4u, 0x3acu}) ic_self(at) = ic_p(list), ic_self(at + 4) = (U)r.range(0, 7), list += 0x100;
    ic_self(0x378) = r.next(), ic_self(0x3b4) = r.next();
}
// a piece
static U __thiscall selfheal_ray(U self, U x, U y, float *from, float *way) {
    h6_note<0xcd79c0>(self, x, y);
    const float slow = dev_next() % 6 ? 1 : 0.00000005f;
    for (U k = 0; k < 3; k++) from[k] = rpx_float() / 9, way[k] = rpx_float() / 143;
    return way[1] *= slow, dev_next();
}
static U __thiscall selfheal_caught(U self, const U *from, const U *way, float *far_off, const U *kinds, const U *none) {
    h6_note<0x48c300>(self, *(U *)far_off, kinds[0], kinds[1], none[0], none[1]);
    for (U k = 0; k < 3; k++) dev_note(0x48c300, from[k]), dev_note(0x48c300, way[k]);
    return *far_off = (float)(dev_next() % 90) / 10, dev_next() % 3 ? ic_p(0x14a00) : 0;
}
static U __thiscall selfheal_water(U self, const U *from, const U *way, float *far_off) {
    h6_note<0x944250>(self, *(U *)far_off);
    for (U k = 0; k < 3; k++) dev_note(0x944250, from[k]), dev_note(0x944250, way[k]);
    return *far_off = (float)(dev_next() % 90) / 10, dev_next() % 3 == 0;
}
static U __thiscall selfheal_area(int *to) { for (U k = 0; k < 4; k++) to[k] = (int)(dev_next() % 5) - 1; return dev_next(); }
static U __thiscall selfheal_fits(U self, int *x, int *z, const U *height, const U *place) {
    h6_note<0x80b7e0>(self, (U)*x, (U)*z, *height);
    for (U k = 0; k < 3; k++) dev_note(0x80b7e0, place[k]);
    return *x = (int)(dev_next() % 12) - 3, *z = (int)(dev_next() % 12) - 3, dev_next();
}
static U __stdcall selfheal_height(U height) { return dev_note(0x85cae0, height), dev_next() % 3; }
static void selfheal_piece(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1);
    rpv_global(0x12f8404) = r.range(0, 3) ? 0 : ic_p(0x14f00), apt_set(0x15158, (uint8_t)(r.range(0, 2) == 0)), rpv_global(0x12f56d8) = (U)r.range(-3, 3), rpv_global(0x12f56d4) = r.range(0, 9) ? ic_p(self - 0x11c) : 0;
    rpv_global(0x12f83f0) = ic_p(0x14000), au_floats(r, 0x1407c, 0x1408c, 143), *arena<U>(0x140dc) = ic_p(0x14200), au_floats(r, 0x1427c, 0x14284, 143), au_floats(r, 0x142d4, 0x142dc, 143);
    for (U at : {0x80u, 0x84u}) *arena<float>(0x14004 + at) = *arena<float>(0x13ffc + at) + r.real(5, 90);
    rpv_global(0x13429a8) = r.range(0, 5) ? ic_p(0x14400) : 0, *arena<U>(0x14448) = r.range(0, 1) ? ic_p(0x14800) : 0;
    for (U camera : {0x14600u, 0x14800u}) {
        au_floats(r, camera + 0x140, camera + 0x14c, 1);
        if (r.range(0, 9) == 0) *arena<float>(camera + 0x140) = 0, *arena<float>(camera + 0x148) = r.range(0, 1) ? 0 : 1.0f;
    }
    *arena<U>(0x1582c) = r.next(), *arena<U>(0x15854) = ic_p(0x15900), apt_set(0x15904, (uint8_t)r.range(4, 6)), apt_set(0x15905, (uint8_t)r.range(4, 6)), *arena<U>(0x15924) = ic_p(0x15a00), au_floats(r, 0x15a00, 0x15d60, 12);
    for (U at : {self - 8, self + 0x4c, self + 0x50, self + 0x94, self + 0x98, self + 0xa4, self + 0xa5, self + 0x11c, self + 0x13c, self + 0x114}) apt_set(at, (uint8_t)r.range(0, 1));
    if (r.range(0, 1)) apt_set(self - 0x88, (uint8_t)(r.next() | 1));
    if (r.range(0, 3)) apt_set(self - 0x88, (uint8_t)(r.next() | 1));
    rpq_table(self + 8, swift_table(1), {AUV(0, 700410c, AuAny, AuW)}), ic_self(0x9c) = ic_p(0x15000);
    rpq_table(0x15000, swift_table(2), {AUV(0x1c, 700410d, AuAny, AuW, AuIn<4>), AUV(0x68, 700410e, AuMaybe<0x15100>, AuW), AUV(0x70, 700410f, AuUpTo<2>, AuW)});
    ic_self(0xa0) = aspen_or_none(r, 0x15200), *arena<float>(self + 0xa8) = r.real(0, 9), au_floats(r, self + 0xb4, self + 0xc0, 20), au_floats(r, self + 0x144, self + 0x150, 20), apt_set(self + 0xc4, (uint8_t)r.range(0, 3)), apt_set(self + 0xc5, (uint8_t)r.range(0, 3));
    ic_self(0xc8) = (U)r.range(-9, 9), ic_self(0xcc) = (U)r.range(0, 3), *arena<float>(self + 0xd8) = r.range(0, 5) ? r.real(0, 1) : 0.5f, *arena<float>(self + 0xdc) = r.range(0, 5) ? r.real(0, 1) : 0.5f, ic_self(0xf0) = aspen_or_none(r, 0x15300), ic_self(0xf4) = (U)r.range(0, 1);
    for (U at : {0x104u, 0x108u, 0x10cu}) *arena<float>(self + at) = (float)r.range(0, 3);
    rpv_global(0x1313c88) = ic_p(0x15600), *arena<U>(0x15620) = (U)r.range(0, 1), *arena<U>(0x1561c) = (U)r.range(0, 2), rpv_global(0x1313c64) = r.next(), rpv_global(0x10edc38) = (U)r.range(0, 1), *arena<U>(0x15764) = (U)r.range(0, 2), *arena<U>(0x15404) = (U)r.range(0, 4), apt_set(0x15414, (uint8_t)r.range(0, 1));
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
            {0x7f6540, selfheal_guest, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, {AU(4d1840, AuAt<0x14000>, AuW), AU(4d1c30, AuUpTo<2>, AuW, AuW, AuIn<3>), AU(bae8e0, AuAny, AuW, AuW, AuOut<16>), AU(bae740, AuMaybe<0x15400>, AuW, AuW, AuW),
              AU(bcc740, AuAny, AuW, AuW, AuOut<3>, AuOut<3>, AuW, AuW), AU(bed6e0, AuAny, AuOut<12>, AuW, AuIn<3>)}, {0x13d0680}, 200000},
            {0x91cad0, selfheal_edge, [](void *fn) { return ((U(__thiscall *)(void *))fn)(AU_SELF) & 0xff; }, {known, AUC(624440, AuAt<0x14000>), AUC(40a090, AuAt<0x15800>), {0x8bcc90, (void *)selfheal_square}, {0x8c5360, (void *)selfheal_land}, AU(417a20, AuAny, AuW, AuW)}, {0x10f0c00, 0x10f0bfc}, 200000},
            {0x583360, selfheal_piece, given, {known, AU(5f79d0, AuAny, AuW), AUC(a63450, AuAt<0x14400>), AUC(40a090, AuAt<0x15800>), AUC(44cc40, AuAt<0x14b00>), AUC(436770, AuAt<0x14c00>), AUC(436100, AuAt<0x15700>), AUC(40e0b0, AuAt<0x15400>), {0xcd79c0, (void *)selfheal_ray}, {0x48c300, (void *)selfheal_caught},
              {0x944250, (void *)selfheal_water}, {0x8c5360, (void *)selfheal_land}, {0x843900, (void *)selfheal_area}, AU(582af0, AuAny, AuW, AuIn<4>), AU(582e70, AuFloat, AuW), {0x85cae0, (void *)selfheal_height}, AU(845a50, AuUpTo<2>, AuW), {0x80b7e0, (void *)selfheal_fits}, AU(843a60, AuAny, AuW, AuW, AuW, AuIn<1>, AuIn<1>, AuW, AuW, AuW),
              AU(8e4b40, AuAny, AuW), AU(843d60, AuAny, AuW, AuW, AuW, AuW, AuIn<1>, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuW), AU(5826d0, AuUpTo<3>, AuW), AU(6c2e80, AuAny, AuW, AuW)}, {0x12f8404, 0x12f56d8, 0x12f56d4, 0x12f83f0, 0x13429a8, 0x1313c88, 0x1313c64, 0x10edc38}, 200000},
        });
    }
#endif
