// The sea spread, a guest come in, a picture passed over the screen, trains and cars, models drawn, places looked at, a picture put in (forever/src/rewrite/repeats_zzzzzzzf.cpp).
#if EQUIV_PART == 1
// the sea
static U __thiscall sedum_reaches(U self, U high, const U *from, const U *to, U grid) { return h6_note<0x941ef0>(self, high, from[0], to[0], grid), (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static U __thiscall sedum_shore(U self, const U *at) { return h6_note<0x95ad40>(self, at[0], at[1], at[2] & 0xffff, at[3]), (dev_next() & ~0xffu) | (dev_next() % 8 == 0); }
static U __thiscall sedum_shores(U self, U high, U (*to)[4]) {
    h6_note<0x95b320>(self, high);
    const U many = dev_next() % 5;
    for (U k = 0; k < many; k++) to[k][0] = dev_next() % *arena<uint8_t>(0x14c04), to[k][1] = dev_next() % *arena<uint8_t>(0x14c05), to[k][2] = (dev_next() & ~0xffffu) | dev_next() % 4, *(float *)&to[k][3] = (float)(int32_t)(dev_next() % 9 - 3);
    return many ? many : dev_next() % 2 ? 0 : ~0u;
}
static void sedum_sea(Rng &r) {
    strewn_args(r, 3), betony_grid(r, 1);
    const U across = (U)r.range(1, 4), along = (U)r.range(1, 4);
    apt_set(0x14c04, (uint8_t)across), apt_set(0x14c05, (uint8_t)along), apt_set(IC_SELF + 0x58, (uint8_t)across), apt_set(IC_SELF + 0x59, (uint8_t)along);
    *arena<U>(0x14c24) = ic_p(0x15800), ic_self(0x5c) = ic_p(0x15000), ic_self(0xa0) = ic_p(0x16000), ic_self(0xb0) = ic_p(0x16800);
    const U round = ic_self(0x60) = r.next() & 0xffff;
    *arena<U>(0x60) = (U)r.range(0, (int)across - 1) | (U)r.range(0, (int)along - 1) << 8 | (U)r.range(0, 1) << 16;
    *arena<float>(0x64) = (float)r.range(-2, 6), *arena<U>(0x68) = r.range(0, 1) ? 0 : 7;
    const bool is_all = r.range(0, 2) != 0;
    for (U k = 0; k < 32; k++) {
        U *const wet = arena<U>(0x15000 + k * 0x18);
        for (U i = 0; i < 6; i++) wet[i] = r.next();
        wet[1] = is_all || r.range(0, 5) ? 7 : 8, wet[3] = round - (U)r.range(0, 2), wet[4] = (U)r.range(0, 2);
    }
    for (U k = 0; k < 16; k++) for (U i = 0; i < 4; i++) *arena<float>(0x15800 + k * 0x18 + i * 4) = (float)r.range(-4, 5);
}
// a guest
static void sedum_guest(Rng &r) { people_scene(r), rpv_global(0x1306c6c) = (r.next() & ~0xffu) | (r.range(0, 15) == 0), apt_byte(r, MADE_SQUARES + 4, 9), apt_byte(r, MADE_SQUARES + 5, 9); }
// a picture over the screen
template <U AT, U MANY> static U __thiscall sedum_effect(U, const U *a, const U *b, const U *c, const U *d, const U *e, const U *f, U, U, U, U, U, U, U, U, U, U) {
    const U *const all[] = {a, b, c, d, e, f};
    for (U k = 0; k < MANY; k++) dev_note(AT, all[k][0]);
    return dev_next();
}
static void sedum_over(Rng &r) {
    strewn_args(r, 6), *arena<U>(0x60) = ic_p(0x14000), apt_byte(r, 0x6c, 1), *arena<U>(0x70) = (U)r.range(0, 4), *arena<float>(0x74) = r.range(0, 2) ? r.real(0, 1) : r.real(0.95f, 1.05f);
    rpq_table(0x14000, swift_table(0), {AUV(0x34, 7003976, AuAny, AuW), AUV(0x44, 7003977, AuAny, AuW, AuW), AUV(0x50, 7003978, AuAny, AuW), AUV(0xb0, 7003979, AuAny, AuW, AuW, AuW), AUV(0xc8, 7003980, AuAny, AuW, AuW)});
    rpq_table(0x14040, swift_table(1), {AUV(8, 7003981, AuMaybe<0x15000>, AuW, AuW, AuW, AuW), AUV(0xc, 7003982, AuAny, AuW), AUV(0x14, 7003983, AuAny, AuW)});
    ic_self(0x34) = ic_p(0x14040), ic_self(8) = r.range(0, 7) ? (U)r.range(1, 4096) : r.next(), ic_self(0xc) = r.range(0, 7) ? (U)r.range(1, 4096) : r.next(), apt_byte(r, IC_SELF + 0x58, 1), *(float *)&ic_self(0x5c) = r.real(0, 1), *(float *)&ic_self(0x60) = r.real(0, 1);
}
// trains and cars
template <U AT> static U __thiscall sedum_told(U self, U **text) { return h6_note<AT>(self), nb_note(AT, *text), dev_next(); }
static float *__thiscall sedum_size(U self, float *room) { return h6_note<7003985>(self), room[0] = rpx_float(), room[1] = rpx_float(), room; }
static void sedum_trains(Rng &r) {
    strewn_args(r, 0), ic_self(0xf8) = ic_p(0x14000), *arena<U>(0x14700) = aspen_or_none(r, 0x14800), *arena<U>(0x14820) = (U)r.range(0, 4), *arena<U>(0x14824) = (U)r.range(1, 5);
    rpq_table(0x14000, swift_table(0), {{0xb0, (void *)&sedum_told<7003984>}});
    for (U k = 0; k < 4; k++) ic_self(0x10c + k * 4) = ic_p(0x14900 + k * 0x100), sweetflag_window(r, 0x14900 + k * 0x100), rpq_table(0x14900 + k * 0x100, swift_table(1), {{0x20, (void *)sedum_size}});
}
// models
static U __thiscall sedum_lit(U self, U a, U b, U c) { return h6_note<0xce9470>(self, a, b, c), dev_note(0xce9470, ic_self(0x80)), dev_next(); }
static U __fastcall sedum_camera(U camera) { return dev_note(0xcd75c0, rpv_global(0x1400304)), dev_note(0xcd75c0, camera), dev_note(0x14002fc, rpv_global(0x14002fc)), dev_next(); }
static U __fastcall sedum_sorted(U self) { return dev_note(0xceb670, self), ic_self(0x80) = dev_next() % 5, dev_next(); }
static void sedum_models(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x14000), rpv_global(0x1400304) = r.next(), rpv_global(0x14002fc) = r.next(), rpq_table(0x14000, swift_table(0), {AUV(0xb8, 7003986, AuAny, AuW, AuW, AuIn<16>)});
    ic_self(0x70) = (U)r.range(0, 4), ic_self(0x58) = ic_p(0x14100), ic_self(0x78) = ic_p(0x14110), ic_self(0) = ic_p(0x14800), ic_self(0x7c) = ic_p(0x14140), ic_self(0x88) = ic_p(0x14180), ic_self(0x10) = ic_p(0x141a0);
    for (U k = 0; k < 8; k++) {
        const U its = 0x14200 + k * 0x40;
        *arena<U>(0x14100 + k * 4) = aspen_or_none(r, its), *arena<float>(its) = r.real(-9, 9), *arena<U>(its + 4) = ic_p(0x14500 + k * 0x30), *arena<U>(its + 0x14) = (U)r.range(1, 3), *arena<U>(its + 0x28) = (U)r.range(0, 2), *arena<U>(its + 0x30) = ic_p(0x14700 + k * 8);
    }
    for (U k = 0; k < 4; k++) *arena<U>(0x14140 + k * 12) = (U)r.range(0, 2), *arena<U>(0x14144 + k * 12) = (U)r.range(0, 2), *arena<float>(0x14148 + k * 12) = r.real(-9, 9), *arena<U>(0x14180 + k * 4) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) {
        const U thing = 0x14800 + k * 0x70;
        apt_byte(r, thing + 0x50, 1), apt_byte(r, thing + 0x58, 7), *arena<U>(thing + 0x64) = ic_p(0x14a00 + k * 0x30);
        for (U i = 0; i < 3; i++) *arena<U>(0x14a00 + k * 0x30 + i * 12) = ic_p(0x14200 + (U)r.range(0, 7) * 0x40);
    }
}
// places
static U __thiscall sedum_corners(U self, float (*to)[4], U x, U z) { h6_note<7003987>(self, x, z); for (U k = 0; k < 4; k++) dev_note(7003987, ((U *)to[k])[3]), to[k][0] = rpx_float(), to[k][1] = rpx_float(), to[k][2] = rpx_float(); return dev_next(); }
static U __thiscall sedum_turned(U self, U x, U z, U *a, U *b) { return h6_note<0x827530>(self, x, z), *a = dev_next() % 2, *b = dev_next() % 2, dev_next(); }
static U __thiscall sedum_kept(U self, const U *as) { return h6_note<0x733a90>(self, as[0], as[5], as[6] & 0xff), dev_next(); }   // (what is kept there is made before)
static void sedum_places(Rng &r) {
    strewn_args(r, 1), nt_handles(), betony_grid(r, 2), rpq_table(0x14c00, swift_table(0), {{0x2c, (void *)sedum_corners}});
    rpv_global(0x130b5c8) = 0, rpv_global(0x130bbec) = 1, rpv_global(0x130bb20) = ic_p(0x15000), rpv_global(0x130bb24) = (U)r.range(0, 3), *arena<U>(0x60) = (U)r.range(-1, 3);
    ic_self(0xa4) = r.range(0, 4) ? 0 : (U)r.range(1, 2), apt_byte(r, IC_SELF + 0xa8, 7), ic_self(0xb4) = ic_p(0x15200), ic_self(0xb8) = ic_p(0x15210);
    for (U k = 0; k < 4; k++) *arena<float>(0x15200 + k * 4) = (float)r.range(-3, 3), *arena<float>(0x15210 + k * 4) = (float)r.range(-3, 7);
    for (U k = 0; k < 3; k++) {
        const U its = 0x16000 + k * 0x200, kind = 0x15400 + k * 0x80, held = 0x15800 + k * 0x40;
        rsr_ref(r, 0x15000 + k * 0x1c + 4, r.range(0, 9) ? ic_p(its) : 0, 0, 0x15600 + k * 0x40);
        rsr_ref(r, its + 0xbc, r.range(0, 1) ? ic_p(0x16800) : 0, 1, held);
        ic_self(0x64 + k * 4) = aspen_or_none(r, held + 0x10);
        *arena<U>(its + 0x9c) = ic_p(kind), *arena<U>(kind + 4) = r.next() | (r.range(0, 3) ? 0x20 : 0), *arena<U>(kind + 0x10) = 2, *arena<U>(kind + 0x18) = ic_p(kind + 0x1c);
        if (r.range(0, 1)) *arena<U>(kind + 4) &= ~8u;
        for (U i = 0; i < 4; i++) *arena<U>(kind + 0x1c + i * 20) = r.range(0, 5) ? r.next() | 1 : r.next() & ~1u, *arena<U>(kind + 0x20 + i * 20) = (U)r.range(-4, 3);
        rpq_table(its, swift_table(1), {AUV(0, 7003988, AuAny, AuW, AuW)});
    }
}
// a picture put in
static U *__thiscall sedum_part(U self, U *room, const U *whole) { h6_note<7003990>(self, whole[0], whole[1], whole[2], whole[3]); for (U k = 0; k < 4; k++) ((float *)room)[k] = rpx_float(); return room; }
static U __thiscall sedum_row(U self, U **text, U drawn, const U *where, const U *size, U how, U a, U b, U c, U d) { return h6_note<0xc69e20>(self, drawn, where[0], where[1], size[0], size[1], how, a, b, c, d), nb_note(0xc69e20, *text), self; }
static U __thiscall sedum_shade(U self, U **text, U drawn, U how, U a, U b, U c) { return h6_note<0xc69ab0>(self, drawn, how, a, b, c), nb_note(0xc69ab0, *text), self; }
static void sedum_put_in(Rng &r) {
    strewn_args(r, 5), *arena<U>(0x60) = ic_p(0x14000), *arena<float>(0x68) = r.range(0, 1) ? 0 : r.real(-90, 90), apt_byte(r, 0x6c, 1), apt_byte(r, 0x70, 1), rpv_global(0x13e6d00) = ic_p(0x14100), *arena<float>(0x14294) = r.real(-9, 9), *arena<float>(0x14298) = r.real(-9, 9);
    strcpy(arena<char>(0x14400), "Shade"), rpq_table(0x14000, swift_table(0), {AUV(0, 7003989, AuMaybe<0x14400>, AuW), {0x6c, (void *)sedum_part}});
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
            {0x942a70, sedum_sea, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {known, AUC(40a090, AuAt<0x14b00>), {0x941ef0, (void *)sedum_reaches}, AU(95ad10, AuAny, AuW), {0x95ad40, (void *)sedum_shore}, {0x95b320, (void *)sedum_shores}}, {0x1311650}, 150000},
            {0x7a7e40, sedum_guest, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {MADE_STUBS, {0x7a7260, (void *)&made_person<0x7a7260>}}, {0x1311650, 0x130625c, 0x1106c54, 0x13070cc, 0x1306530, 0x1306504, 0x1306508, 0x1306c6c}, 40000},
            {0xc1cea0, sedum_over, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, {{0xc1c990, (void *)&sedum_effect<0xc1c990, 6>}, {0xc1cae0, (void *)&sedum_effect<0xc1cae0, 4>}, {0xc1cc20, (void *)&sedum_effect<0xc1cc20, 2>}, AU(bfc470, AuAny, AuW)}, {}, 100000},
            {0x57ca10, sedum_trains, nothing, wordy_texts({all_there, {0x4040f0, (void *)moss_style}, ref_gone, AU(5aebb0, AuUpTo<6>, AuW), AU(5a1b40, AuUpTo<6>, AuW), AU(6a8350, AuAny, AuW, AuW, AuW, AuW), AU(6a8300, AuAny, AuW, AuW), AU(5b0460, AuAny, AuW, AuW), AU(6a8380, AuAny, AuW, AuIn<1>), {0x6a8180, (void *)&sedum_told<0x6a8180>}, {0x41bea0, (void *)&sedum_told<0x41bea0>}, hides, shows, AU(6afaf0, AuAny, AuW, AuIn<4>)}), {}, 80000},
            {0xced5f0, sedum_models, nothing, {{0xcd75c0, (void *)sedum_camera}, {0xceb670, (void *)sedum_sorted}, AUC(cec500, AuAny), {0xce9470, (void *)sedum_lit}, AU(cec9b0, AuAny, AuW), AU(cecc40, AuAny, AuW), AU(ceb410, AuAny, AuW), AU(ceb190, AuUpTo<3>, AuW, AuW, AuW, AuW, AuW), AU(cf09b0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13d0db8, 0x1400304, 0x14002fc}, 100000},
            {0x841f70, sedum_places, given, {all_there, known, handle, let_go, BETONY_LAND, AU(841ed0, AuAny, AuW, AuW), {0x733a90, (void *)sedum_kept}, {0x827530, (void *)sedum_turned}, AU(827960, AuYes, AuW), AU(827930, AuUpTo<6>, AuW), AU(82fc30, AuAny, AuW), AUF(85e7b0, AuYes, AuW, AuW, AuW, AuW, AuIn<16>)}, {0x1311650, 0x130b5c8, 0x130bbec, 0x130bb20, 0x130bb24}, 150000},
            {0xc6a040, sedum_put_in, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); }, wordy_texts({alloc, {0xbd05b0, (void *)&rh_writes<0xbd05b0>}, {0xc69e20, (void *)sedum_row}, {0xc69ab0, (void *)sedum_shade}, AU(c69f00, AuAny, AuW, AuW)}), {0x13e6d00}, 100000},
        });
    }
#endif
