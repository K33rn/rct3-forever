// A head turned to what there is to see, advertisements laid out, things on offer drawn, a car steered from point to point (forever/src/rewrite/repeats_zzzzzzzs.cpp).
#if EQUIV_PART == 1
// a head
static U __fastcall tormentil_sines(float *to) { return dev_note(0xcdf020, (U)(uintptr_t)to), dev_next(); }
static U __thiscall tormentil_mouse(U self, U x, U y, float *from, float *way) {
    h6_note<0x624770>(self, x, y);
    for (U k = 0; k < 3; k++) from[k] = rpx_float() / 2, way[k] = rpx_float() / 99;
    return from[3] = way[3] = rpx_float(), dev_next();
}
static void tormentil_pose(Rng &r, U at) {   // rows at right angles, and a place
    const float a = r.real(-3, 3), b = r.real(-1, 1), sa = sinf(a), ca = cosf(a), sb = sinf(b), cb = cosf(b);
    const float rows[3][3] = {{ca, 0, -sa}, {sa * sb, cb, ca * sb}, {sa * cb, -sb, ca * cb}};
    for (U i = 0; i < 3; i++) for (U k = 0; k < 3; k++) *arena<float>(at + i * 0x10 + k * 4) = rows[i][k];
    for (U k = 0; k < 3; k++) *arena<float>(at + 0x30 + k * 4) = r.real(-50, 50);
}
static void tormentil_guest(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), tormentil_pose(r, self + 0x50), ic_self(0xb8) = (U)r.range(0, 3), apt_set(self + 0x120, (uint8_t)r.range(0, r.range(0, 3) ? 3 : 255)), *arena<float>(self + 0x114) = r.real(0, 2), ic_self(0x3f0) = r.next();
    for (U k = 0; k < 4; k++) (float &)rpv_global(0xfc4dd8 + k * 4) = r.real(0.5f, 2);
    for (U i = 0; i < 256; i++) (float &)rpv_global(0x1400368 + i * 4) = (float)__builtin_sin((int)i * 0.00613592315);
    rpv_global(0x1400768) = (U)r.range(0, 1), (float &)rpv_global(0x1307ee8) = r.range(0, 4) ? r.real(0, 0.5f) : 0;
    const U by = (U)r.range(0, 7);
    ic_self(0x350) = by, ic_self(0x358) = ic_p(0x14000), ic_self(0x368) = (U)r.range(-1, 5), *arena<float>(self + 0x374) = r.range(0, 5) ? r.real(0, 30) : r.real(0, 250);
    *arena<float>(self + 0x36c) = r.range(0, 2) ? r.real(-3.2f, 3.2f) : 0, *arena<float>(self + 0x370) = r.range(0, 2) ? r.real(-1.6f, 1.6f) : 0;
    rpv_global(0x1306c0c) = 1, bugle_object(r, 0x14000, 0x14100, 0, 1, 0x100, true), *arena<U>(0x1411c) = 6, rpq_table(0x14200, swift_table(1), {AUV(0, 70040e6, AuAny, AuW, AuOut<3>)});
    if (r.range(0, 9) == 0 && by < 5) *arena<U>(0x1400c) = 0;
    tormentil_pose(r, 0x14450), *arena<U>(0x144b8) = (U)r.range(0, 3), apt_set(0x14520, (uint8_t)r.range(0, 4));
    rpq_table(0x14600, swift_table(2), {AUV(0x58, 70040e7, AuUpTo<6>, AuW), AUV(0x94, 70040e8, AuAny, AuW, AuOut<16>, AuW)});
    au_floats(r, 0x14830, 0x1483c, 90), au_floats(r, 0x14950, 0x1495c, 90);
    rpv_global(0x12f83f0) = ic_p(0x14a00), *arena<U>(0x14adc) = ic_p(0x14b00), au_floats(r, 0x14b7c, 0x14b84, 900), au_floats(r, 0x14bd4, 0x14bdc, 900);
}
// windows
template <U AT> static U __thiscall tormentil_put(U self, const float *to) {
    dev_note(AT, self);
    for (U k = 0; k < 4; k++) dev_note(AT, *(const U *)(to + k)), ((float *)(uintptr_t)(self + 0x7c))[k] = to[k];
    return dev_next();
}
static float *__thiscall tormentil_size(U self, float *to) {
    h6_note<0x70040e9>(self);
    float *const its = dev_next() & 1 ? to : arena<float>(0x1d200);
    return its[0] = (float)(dev_next() % 2000) / 9, its[1] = (float)(dev_next() % 400) / 9, its;
}
static void tormentil_ads(Rng &r) {
    static const U PARTS[] = {0x100, 0x154, 0x158, 0x15c, 0x160, 0x164, 0x168, 0x16c, 0x170, 0x174, 0x178, 0x17c, 0x180, 0x18c};
    strewn_args(r, 1);
    const auto window = [&r](U at, float most) {
        const float x = r.real(0, 300), y = r.real(0, 300);
        *arena<float>(at + 0x7c) = x, *arena<float>(at + 0x80) = y, *arena<float>(at + 0x84) = x + r.real(0, most), *arena<float>(at + 0x88) = y + r.real(0, most);
    };
    window(IC_SELF, 900);
    for (U k = 0; k < 14; k++) {
        const U its = 0x15000 + k * 0x200;
        ic_self(PARTS[k]) = k == 6 || k == 7 || k == 13 ? aspen_or_none(r, its) : ic_p(its), window(its, 200), rpq_table(its, swift_table(1), {{0x20, (void *)tormentil_size}});
        if (k == 10 || k == 12) *arena<U>(its + 0x114) = wordy_any();
    }
    apt_set(IC_SELF + 0x184, (uint8_t)r.range(0, 2)), ic_self(0x188) = (U)r.range(-1, 4), rpv_global(0x1303930) = r.next(), rpv_global(0x1302f04) = r.next(), rpv_global(0x1106e38) = ic_p(0x14000);
    *arena<U>(0x14014) = ic_p(0x14040), *arena<U>(0x14018) = (U)r.range(0, 4), *arena<U>(0x1401c) = aspen_or_none(r, 0x14080), *arena<U>(0x161c8) = ic_p(0x14200);
    for (U k = 0; k < 4; k++) *arena<U>(0x14040 + k * 4) = aspen_or_none(r, 0x14080 + k * 0x80 % 0x100);
    for (U its : {0x14080u, 0x14100u}) {
        *arena<U>(its + 0x40) = ic_p(its + 0x60), *arena<U>(its + 0x44) = (U)r.range(0, 4);
        for (U k = 0; k < 4; k++) *arena<U>(its + 0x60 + k * 4) = wordy_any();
    }
    for (U k = 0; k < 4; k++) *arena<U>(0x14200 + k * 4) = r.range(0, 3) ? wordy_any() : *arena<U>(0x140e0 + k * 4);
    const U many = (U)r.range(0, 8);
    *arena<U>(0x15074) = ic_p(0x14300);
    for (U k = 0; k <= many; k++) {
        const U node = 0x14300 + k * 0x10, ad = 0x16e00 + k * 0x100;
        *arena<U>(node + 4) = k == many ? 0 : ic_p(node + 0x10), *arena<U>(node + 8) = r.range(0, 9) ? ic_p(ad) : 0, window(ad, 120);
    }
    ic_self(0x104) = ic_p(0x16e00 + (U)r.range(0, 9) * 0x100);
}
// things on offer
static U __thiscall tormentil_land(U self, U a, U b, U c) { return h6_note<0x8d63a0>(0, a, b, c), rpv_global(0x1311650) = ic_p(0x15800); }
static U __thiscall tormentil_lamp(U self, U i, const U *its) {
    h6_note<0x70040ea>(self, i);
    for (U k = 0; k < 0x1f; k++) if (k != 14 && k != 15 && k != 19 && k != 23) dev_note(0x70040ea, its[k]);
    return dev_note(0x70040ea, its[31] & 0xff), dev_next();
}
static void tormentil_row(Rng &r) {
    strewn_args(r, 1), rpv_global(0x1311650) = aspen_or_none(r, 0x15800), *arena<U>(0x1582c) = r.next(), *arena<U>(0x15854) = ic_p(0x15900);
    *arena<float>(0x1590c) = r.real(-50, 50), *arena<float>(0x15910) = r.real(-50, 50), *arena<float>(0x15914) = r.real(1, 9), *arena<float>(0x15918) = r.real(1, 9);
    rpv_global(0x13d0db8) = ic_p(0x14a00), rpq_table(0x14a00, swift_table(1), {AUV(0xc8, 70040eb, AuAny, AuW, AuW), AUV(0x2c, 70040ec, AuAny, AuW), AUV(0x3c, 70040ed, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x34, 70040ee, AuAny, AuW), AUV(0xb8, 70040ef, AuAny, AuW, AuW, AuIn<16>), {0x88, (void *)tormentil_lamp},
        AUV(0x8c, 70040f0, AuAny, AuW, AuW, AuW), AUV(0x50, 70040f1, AuAny, AuW), AUV(0x30, 70040f2, AuAny, AuW)});
    const U many = (U)r.range(0, 4);
    ic_self(0x44) = (U)r.range(0, 30), ic_self(0x48) = (U)r.range(0, 30), ic_self(0x68) = ic_p(0x16000), ic_self(0x6c) = many;
    const int from = r.range(-20, 20), most = r.range(0, 1) ? 3 : 60;
    for (U k = 0; k < many; k++) *arena<U>(0x16004 + k * 0x38) = ic_p(0x14000), *arena<U>(0x16014 + k * 0x38) = (U)r.range(0, 30), *arena<U>(0x16018 + k * 0x38) = (U)r.range(0, 30), *arena<U>(0x1601c + k * 0x38) = (U)(from + r.range(0, most));
    rpv_global(0x1310f90) = 1, bugle_object(r, 0x14000, 0x14100, 0, 1, 0x100, true), *arena<U>(0x1411c) = 6;
    *arena<U>(0x142cc) = ic_p(0x14700), *arena<U>(0x14750) = (U)r.range(0, 1), *arena<U>(0x14754) = ic_p(0x14780), *arena<U>(0x14780) = ic_p(0x147c0), *arena<U>(0x147d8) = ic_p(0x14800), *arena<U>(0x14800) = ic_p(0x14840), *arena<U>(0x14840) = (U)r.range(0, 5);
    rpv_global(0x10ffa14) = r.next(), rpv_global(0x10ff9c4) = r.next();
}
// a car
static float __fastcall tormentil_angle(const U *way, const U *to) {
    for (U k = 0; k < 3; k++) dev_note(0x50bea0, way[k]), dev_note(0x50bea0, to[k]);
    const float its = (float)(dev_next() % 1000) / 1000;
    const U which = dev_next() % 8;
    return which == 0 ? 0 : which < 4 ? (its - 0.5f) * 4.6f : which < 6 ? 2.3f + its * 0.84f : -2.3f - its * 0.84f;
}
static void tormentil_car(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 3), *arena<float>(0x60) = r.real(0, 2), *arena<U>(0x68) = ic_p(0x14c00), rpq_table(self, swift_table(2), {AUV(0x34, 70040f3, AuAny, AuW, AuW)});
    au_floats(r, self + 0x130, self + 0x170, 1), au_floats(r, self + 0x130, self + 0x13c, 5), au_floats(r, 0x14c00, 0x14c0c, 5), ic_self(0xf4) = (U)r.range(0, 1), ic_self(0x60) = r.range(0, 2) ? 0x2f : (U)r.range(0x2e, 0x30);
    rpv_global(0x12f5544) = 1, bugle_object(r, 0x14000, 0x14100, 0, 1, 0x100, true), *arena<U>(0x1411c) = 6, *arena<U>(0x1458c) = *arena<U>(0x1458c + 0x0) = (U)r.range(0xb, 0xd);
    ic_self(0x48) = ic_p(0x14000);
    const bool is_known = r.range(0, 1);
    ic_self(0x58) = is_known ? ic_p(0x14200) : r.next(), apt_set(self + 0x5c, (uint8_t)is_known);
    *arena<float>(self + 0x180) = r.range(0, 3) ? r.real(0, 9) : r.range(0, 3) ? r.real(9, 20) : 10;
    ic_self(0x29c) = ic_p(0x15000), *arena<U>(0x15000) = r.range(0, 3) ? ~0u : (U)r.range(-2, 1), *arena<U>(0x150bc) = (U)r.range(2, 4), *arena<float>(0x1506c) = r.real(0, 1.5f), *arena<float>(0x15070) = r.real(-1, 1);
    *arena<float>(0x150d8) = r.range(0, 2) ? r.real(0, 6) : -1, *arena<float>(0x150dc) = r.range(0, 2) ? r.real(0, 6) : r.range(0, 1) ? 0 : -1.0f, *arena<float>(0x150e0) = r.range(0, 2) ? r.real(0, 1) : r.range(0, 1) ? 0 : -1.0f;
    const int many = r.range(0, 6);
    ic_self(0x18c) = ic_p(0x15400), *arena<int16_t>(self + 0x192) = (int16_t)many, *arena<int16_t>(self + 0x194) = (int16_t)(r.range(0, 9) ? r.range(0, many ? many - 1 : 0) : r.range(-1, many));
    for (U k = 0; k < 8; k++) au_floats(r, 0x15400 + k * 0x10, 0x15410 + k * 0x10, 9);
    if (r.range(0, 9) == 0) *arena<U>(0x15400) = ic_self(0x130), *arena<U>(0x15408) = ic_self(0x138);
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
            {0x7cb120, tormentil_guest, nothing, {AU(40da20, AuAt<0x14400>, AuW), AU(483f00, AuAt<0x14600>, AuW), AU(6647e0, AuAt<0x14700>, AuW), AU(50b040, AuAt<0x14900>, AuW), AU(7cadd0, AuAny, AuW), {0x624770, (void *)tormentil_mouse}, {0xcdf020, (void *)tormentil_sines}},
             [] { std::vector<uint32_t> all = {0x1400768, 0x1307ee8, 0x1306c0c, 0x12f83f0, 0xfc4dd8, 0xfc4ddc, 0xfc4de0, 0xfc4de4}; for (U k = 0; k < 256; k++) all.push_back(0x1400368 + 4 * k); return all; }(), 100000},
            {0x41d9c0, tormentil_ads, nothing, wordy_texts({{0xbcdfc0, (void *)bistort_room}, {0x6afaf0, (void *)&tormentil_put<0x6afaf0>}, {0x6afd40, (void *)&tormentil_put<0x6afd40>}, AU(67b800, AuAny, AuW, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW), {0x4040f0, (void *)nb_found}, {0xbd1880, (void *)nb_found_gone}, {0xbcf7d0, (void *)nb_text_from_wide}, {0xbd0490, (void *)nb_empty},
              AU(6a0b20, AuAny, AuW, AuW), AU(6a0560, AuAny, AuW), AU(6afc20, AuAny, AuW), AU(6b0990, AuAny, AuW), AU(be7450, AuAny, AuW, AuIn<4>), AU(6a3e90, AuAny, AuW)}),
             {0x1303930, 0x1302f04, 0x1106e38}, 60000},
            {0xa00bf0, tormentil_row, given, {{0xbcdfc0, (void *)bistort_room}, known, {0x8d63a0, (void *)tormentil_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), AUF(85cb30, AuAny, AuOutW<16>, AuW), AU(4664e0, AuAny, AuOut<16>, AuW, AuW, AuW, AuW), AUF(466660, AuAny, AuOut<16>, AuIn<3>, AuIn<3>, AuIn<3>), AUF(85db30, AuAny, AuOut<16>, AuW, AuW, AuW, AuW, AuW, AuW),
              {0x83b2e0, (void *)celandine_body}, {0x83b480, (void *)celandine_bodied}, {0x83b340, (void *)celandine_body_gone}, AU(40c1b0, AuAny, AuW, AuW, AuIn<16>, AuW, AuIn<3>, AuW, AuW), AU(40c260, AuAny, AuW, AuW, AuW, AuW), AU(40c380, AuAny, AuW, AuW), AU(cc6310, AuAny, AuW, AuW), AU(83b8a0, AuAny, AuW, AuW, AuW, AuW), AUC(cec500, AuAny),
              AU(cec560, AuAny, AuW, AuW, AuW, AuW), AU(cf0740, AuAny, AuW, AuIn<16>, AuW, AuW, AuW, AuW), AU(40c300, AuAny, AuW, AuW), {0xccc720, (void *)celandine_bent}, AU(409830, AuAny, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuIn<3>, AuIn<4>), AU(cd87a0, AuAny, AuW, AuIn<16>), AU(cd8520, AuAny, AuW, AuW, AuW, AuW)},
             {0x1311650, 0x13d0db8, 0x1310f90, 0x10ffa14, 0x10ff9c4}, 60000},
            {0x573ef0, tormentil_car, given_three, {known, AUC(40a090, AuAt<0x15f00>), AU(56a660, AuAny, AuW, AuW, AuW), {0x50bea0, (void *)tormentil_angle}, AU(560720, AuUpTo<2>, AuW, AuIn<3>, AuIn<3>, AuW)}, {0x12f5544}, 150000},
        });
    }
#endif
