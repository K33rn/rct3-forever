// Stretches joined, a letter typed, a sprite turned, names painted, a path pointed at, a stand made, a viewing (forever/src/rewrite/repeats_zzzzzzze.cpp).
#if EQUIV_PART == 1
static void fescue_stretches(Rng &r) { strewn_args(r, 1), *arena<U>(0x60) = (U)r.range(-1, 12), rpv_global(0x13113b8) = ic_p(0x14000); for (U k = 0; k < 24; k++) *arena<float>(0x14000 + k * 4) = (float)r.range(-9, 9) / 2; }
// a letter typed
static U *__thiscall fescue_mark(U self, U *room, U at) { return h6_note<0x6aac50>(self, at), room[0] = dev_next(), *(float *)&room[1] = rpx_float(), room; }
static U __thiscall fescue_gone(U self, U at) { h6_note<0x684300>(self, at); if (dev_next() % 3 == 0) *(*(U **)(uintptr_t)ic_self(0x124) + 1) = dev_next() % 6; if (dev_next() % 3 == 0) ic_self(0x128) = dev_next() % 8; return dev_next(); }
static uint64_t __cdecl fescue_time() { dev_note(0xc1a8c0, 1); const U low = dev_next(); return (uint64_t)dev_next() << 32 | low; }
static void fescue_typed(Rng &r) {
    static const U KEYS[] = {'a', 'z', 'A', 'Z', '0', '9', ' ', 0x1f, '@', '[', '`', '{', 0x7f, 0x80, 0xffff, 0x1000a, 0x10007, '/', ':'};
    strewn_args(r, 1), *arena<U>(0x60) = r.range(0, 1) ? KEYS[r.range(0, 18)] : 0x10000 + (U)r.range(0, 9), ic_self(0x124) = r.range(0, 9) ? ic_p(0x14000) : 0, *arena<U>(0x14000) = ic_p(0x14010), *arena<U>(0x14014) = (U)r.range(0, 6), ic_self(0x128) = (U)r.range(-1, 7), ic_self(0x148) = r.range(0, 1) ? 0 : (U)r.range(1, 7);
    ic_self(0xf4) = ic_p(0x14100), au_floats(r, 0x14100, 0x14110, 20), *(float *)&ic_self(0xe8) = r.real(0.1f, 3), rpq_table(IC_SELF, swift_table(0), {AUV(0xe4, 7003948, AuAny, AuW)});
}
// a sprite turned
static U __thiscall fescue_where(U self, float *to, U view) { h6_note<7003949>(self, view); for (U k = 0; k < 4; k++) to[k] = rpx_float(); return dev_next(); }
static U *__thiscall fescue_open(U self, U a, U b, U c) { return h6_note<7003950>(self, a, b, c), dev_next() % 6 ? arena<U>(0x15000) : nullptr; }
static float *__thiscall fescue_turned(float *at, U by) { dev_note(0xc21230, by); for (U k = 0; k < 2; k++) dev_note(0xc21230, ((U *)at)[k]), at[k] = rpx_float(); return at; }
static void fescue_sprite(Rng &r) {
    strewn_args(r, 1), rpv_global(0x13e6d00) = ic_p(0x14000), rpv_global(0x13d0e34) = r.next(), *arena<U>(0x14108) = ic_p(0x14200), rpq_table(0x14200, swift_table(0), {AUV(0xa4, 7003951, AuAny, AuW, AuW, AuW), AUV(0xac, 7003952, AuAny, AuW, AuW, AuW), AUV(0x44, 7003953, AuAny, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {{0x70, (void *)fescue_where}});
    ic_self(0x1c) = r.range(0, 7) ? r.next() & ~0x80000u : r.next(), *(float *)&ic_self(0xbc) = r.range(0, 1) ? r.real(-3, 3) : r.real(-0.001f, 0.001f), apt_byte(r, IC_SELF + 0xb8, 1), ic_self(0xb0) = ic_p(0x14300), ic_self(0xb4) = ic_p(0x14340);
    for (U at : {0x14300u, 0x14340u}) rpq_table(at, swift_table(2), {{8, (void *)fescue_open}, AUV(0xc, 7003954, AuAny, AuW)});
    rpq_table(0x14380, swift_table(3), {AUV(4, 7003955, AuAny, AuW)}), *arena<U>(0x14384) = (U)r.range(1, 2) | r.next() << 16;
}
// names painted
static U __thiscall fescue_sizes(U self, float *a, float *b, float *c, U *d, U *e) { return h6_note<0x498630>(self), *a = (float)(dev_next() % 30 + 2), *b = (float)(dev_next() % 30 + 2), *c = (float)(dev_next() % 30 + 1), *d = dev_next(), *e = dev_next() % 60, dev_next(); }
static U __thiscall fescue_camera(U *to) { dev_note(0xcd7bb0, 1); for (U k = 0; k < 0x1b0 / 4; k++) to[k] = dev_next(); return (U)(uintptr_t)to; }
static const U *__thiscall fescue_view(U *camera, U *room) { for (U at : {0x188u, 0x18cu, 0x190u, 0x194u}) dev_note(0xcd78a0, camera[at / 4]); dev_note(0xcd78a0, camera[0x1a4 / 4] & 0xffff); for (U k = 0; k < 16; k++) room[k] = dev_next(); return room; }
static U __thiscall fescue_camera_kept(U *camera) { dev_note(0xcd75c0, camera[0x194 / 4]); for (U k = 0; k < 16; k++) camera[0xe0 / 4 + k] ^= 0x1010; return dev_next(); }
static void fescue_names(Rng &r) {
    strewn_args(r, 0), apt_byte(r, IC_SELF + 0x7c, 2), rpv_global(0x13d0db8) = ic_p(0x14000), rpv_global(0x13004b0) = r.next(), rpv_global(0x13d0e34) = r.next();
    rpq_table(0x14000, swift_table(0), {AUV(0x34, 7003956, AuAny, AuW), AUV(0x3c, 7003957, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x50, 7003958, AuAny, AuW), AUV(0x68, 7003959, AuAny, AuW, AuIn<2>, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0x6c, 7003960, AuAny, AuW, AuW, AuW), AUV(0xa4, 7003961, AuAny, AuW, AuW, AuW), AUV(0xac, 7003962, AuAny, AuW, AuW, AuW), AUV(0xb4, 7003963, AuAt<0x14f00>, AuW, AuW), AUV(0xb8, 7003964, AuAny, AuW, AuW, AuIn<16>), AUV(0xc8, 7003965, AuAny, AuW, AuW)});
    rpq_table(0x14080, swift_table(1), {AUV(4, 7003966, AuUpTo<300>, AuW), AUV(8, 7003967, AuUpTo<300>, AuW), AUV(0x34, 7003968, AuYes, AuW)}), rpq_table(0x140c0, swift_table(2), {AUV(0x20, 7003969, AuAny, AuW, AuW)}), *arena<U>(0x14104) = 7;
    for (U s = 0; s < 4; s++) {
        const U sheet = 0x14200 + s * 0x40, pages = 0x14400 + s * 0x80, names = 0x14800 + s * 0x80;
        ic_self(0x6c + s * 4) = ic_p(sheet), *arena<U>(sheet + 0x10) = ic_p(pages), *arena<U>(sheet + 0x14) = (U)r.range(1, 2), *arena<U>(sheet + 0x18) = ic_p(names), *arena<U>(sheet + 0x24) = (U)r.range(0, 3);
        for (U k = 0; k < 2; k++) *arena<U>(pages + k * 0x20) = ic_p(0x14080), apt_byte(r, pages + k * 0x20 + 8, 1);
        for (U k = 0; k < 3; k++) apt_byte(r, names + k * 0x18, 3), *arena<U>(names + k * 0x18 + 4) = ic_p(0x14100), apt_byte(r, names + k * 0x18 + 8, 1), *arena<U>(names + k * 0x18 + 0x10) = (U)r.range(0, 1), *arena<U>(names + k * 0x18 + 0x14) = (U)r.range(0, 9);
    }
}
// a path pointed at
static U __thiscall fescue_path(U self, U pointer, U *eye, U *way, float *far_off) { h6_note<0x7135a0>(self, pointer, eye[3], way[3]); for (U k = 0; k < 3; k++) ((float *)eye)[k] = rpx_float(), ((float *)way)[k] = rpx_float(); *far_off = (float)(int32_t)(dev_next() % 7 - 2); return dev_next() % 2 ? ic_p(0x15000) : 0; }
static U __thiscall fescue_built(U self, const U *eye, const U *way, float *far_off, U *x, U *z, U *high, U *side, U none) {
    static const U KINDS[] = {0, 0, 1, 2, 4, 8, 16, 3, 5, 17};
    h6_note<0x4cc8f0>(self, eye[0], eye[1], eye[2], way[0], way[1], way[2], side[0], none), *far_off = (float)(int32_t)(dev_next() % 7 - 2), *x = dev_next() % 9, *z = dev_next() % 4, *high = dev_next() % 99;
    return side[0] = dev_next() % 5, KINDS[dev_next() % 10];
}
static U __thiscall fescue_ground(U self, const U *eye, const U *way, float *far_off, U *where, uint8_t *x, uint8_t *z, uint8_t *side, U none) { return h6_note<0x8c5360>(self, eye[0], way[0], where[3], none), *far_off = (float)(int32_t)(dev_next() % 7 - 2), *x = (uint8_t)(dev_next() % 5), *z = (uint8_t)(dev_next() % 5), *side = 1, (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U __thiscall fescue_held(U self, U none) { h6_note<0x717050>(self, none); if (dev_next() % 4 == 0) ic_self(0x150) = dev_next() % 7; return dev_next(); }
static void fescue_pointed(Rng &r) { strewn_args(r, 1), betony_grid(r, 2), *arena<U>(0x14c24) = ic_p(0x15200), rpv_global(0x12f4e4c) = r.next(), ic_self(0x230) = (U)r.range(0, 1); }
// a stand made
static U __fastcall fescue_places(U area, U *which) { return dev_note(0xbaf790, area), *which = dev_next(), dev_next() % 5 ? ic_p(0x14f00) : 0; }
static U __thiscall fescue_square(U self, U which, U *x, U *z) { return h6_note<0xbad250>(self, which), *x = dev_next(), *z = dev_next(), dev_next(); }
static U __thiscall fescue_corner(U self, U *to, U x, U z, U k) { h6_note<0x8c0100>(self, to[3], x, z, k); for (U i = 0; i < 3; i++) ((float *)to)[i] = rpx_float(); return dev_next(); }
static U __thiscall fescue_stands(U self, U x, U z, U what, const U *met) { return h6_note<7003970>(self, x, z, what, met[8] & 0xff, met[0x13], met[0x17], met[0x18], met[0x19] == (U)(uintptr_t)met), (dev_next() & ~0xffu) | (dev_next() % 2); }
static U *__thiscall fescue_facing(U self, U *room) { h6_note<0xb354d0>(self); for (U k = 0; k < 16; k++) room[k] = dev_next(); return room; }
static void fescue_stand(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 2), rpv_global(0x13d0038) = aspen_or_none(r, 0x14000), *arena<U>(0x14164) = (U)r.range(1, 200), *arena<U>(0x14168) = (U)r.range(1, 200), *arena<U>(0x1416c) = ic_p(0x14000), *arena<U>(0x142e4) = ic_p(0x14400), *arena<float>(0x14410) = r.real(-1, 7);
    for (U at : {0x14000u, 0x14040u}) rpq_table(at, swift_table(0), {AUV(0x14, 7003971, AuAny, AuW, AuIn<3>), AUV(0x18, 7003972, AuAny, AuW, AuIn<16>), AUV(0x1c, 7003973, AuAny, AuW, AuW), {4, (void *)fescue_stands}});
}
static U __thiscall fescue_tile(U self, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)(dev_next() % 12), *row = (uint8_t)(dev_next() % 12), dev_next(); }
// a viewing
template <U AT> static float *__thiscall fescue_ahead(U self, float *room) { h6_note<AT>(self); for (U k = 0; k < 3; k++) room[k] = rpx_float(); return room; }
static float *__thiscall fescue_seat(U self, float *room, U who) { h6_note<0x8b23b0>(self, who); for (U k = 0; k < 3; k++) room[k] = rpx_float(); return room; }
static float *__thiscall fescue_pose(U self, float *room) { h6_note<0x8b5380>(self); for (U k = 0; k < 16; k++) room[k] = rpx_float(); return room; }
static U *__thiscall fescue_view_made(U *self, U none, const U *eyes, U one, U half) { dev_note(0x8aee00, ic_self(0xb8)), dev_note(0x8aee00, ic_self(0xbc)), h6_note<0x8aee00>((U)(uintptr_t)self, none, one, half); for (U k = 0; k < 16; k++) dev_note(0x8aee00, eyes[k]); return self[0] = ic_p(swift_table(1)), *(float *)&self[3] = dev_next() % 3 ? 20 : 3, self; }
static float __fastcall fescue_share(U self) { dev_note(0x8afff0, self); return (float)(dev_next() % 100) / 100; }
static float __fastcall fescue_other_share(U self) { dev_note(0x8ae2d0, self); return (float)(dev_next() % 100 + 40) / 100; }
static void fescue_viewing(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = r.real(0, 30), rpv_global(0x1311260) = 1, rpv_global(0x13112f0) = (U)(r.range(0, 3) ? 2 : 1), quick_link(0x1bc, 0), rsr_ref(r, IC_SELF + 0x1c0, r.range(0, 7) ? ic_p(0x14000) : 0, (U)r.range(1, 2), AU_A);
    rpq_table(IC_SELF, swift_table(0), {{0xe0, (void *)bryony_says}, AUV(0x13c, 7003974, AuAny, AuW)});
    ic_self(0x190) = r.range(0, 9) ? 0x11 : 7, ic_self(0x194) = (U)r.range(0, 5), *(float *)&ic_self(0xbc) = r.real(0, 5), *(float *)&ic_self(0x118) = r.real(0, 3), ic_self(0xb8) = (U)r.range(0, 0x40), ic_self(0x318) = (U)r.range(0, 0x40), *(float *)&ic_self(0x40c) = r.real(0, 1), au_floats(r, IC_SELF + 0x50, IC_SELF + 0x90, 50);
    ic_self(0x4ac) = aspen_or_none(r, 0x14400), rpq_table(0x14400, swift_table(1), {AUV(0, 7003975, AuAny, AuW, AuW)}), *arena<float>(0x1440c) = r.range(0, 3) ? 20 : 3;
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
            {0x8c0170, fescue_stretches, [](void *fn) { return ((U(__fastcall *)(U))fn)(*arena<U>(0x60)); }, {}, {0x13113b8}, 60000},
            {0x684c40, fescue_typed, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; }, {{0xc1a8c0, (void *)fescue_time}, AU(6b08f0, AuAny, AuW), {0x684300, (void *)fescue_gone}, {0x6aac50, (void *)fescue_mark}, AU(6aaaa0, AuUpTo<9>, AuW, AuIn<2>), AU(6841a0, AuAny, AuW, AuW, AuW), AU(683770, AuYes, AuW, AuW), AUC(dded5c, AuAny, AuW)}, {}, 100000},
            {0xc617f0, fescue_sprite, given, {{0xc21230, (void *)fescue_turned}, AUF(be8fe0, AuAt<0x14380>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13e6d00, 0x13d0e34}, 60000},
            {0x4988c0, fescue_names, nothing, {{0x498630, (void *)fescue_sizes}, AU(bd76b0, AuAny, AuW, AuW), AU(bd6aa0, AuAny, AuW, AuW, AuW), {0xcd7bb0, (void *)fescue_camera}, {0xcd78a0, (void *)fescue_view}, {0xcd75c0, (void *)fescue_camera_kept}, AU(bd6b10, AuAny, AuW, AuW), AU(bd44b0, AuAny, AuW, AuW, AuW), AU(bd4940, AuAny, AuW, AuW, AuW, AuW), AU(bfc470, AuAt<0x140c0>, AuW)}, {0x13d0db8, 0x13004b0, 0x13d0e34}, 60000},
            {0x718370, fescue_pointed, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {known, AUC(40a090, AuAt<0x14b00>), AU(714120, AuAny, AuW), {0x7135a0, (void *)fescue_path}, {0x4cc8f0, (void *)fescue_built}, {0x8c5360, (void *)fescue_ground}, {0x717050, (void *)fescue_held}, AU(8bc480, AuYes, AuW), AU(714d90, AuAny, AuW, AuW), AU(713de0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW), AU(7141a0, AuAny, AuW, AuW), AU(713310, AuAny, AuW), AU(713d70, AuAny, AuW, AuW), AU(713390, AuAny, AuW)}, {0x1311650, 0x12f4e4c}, 150000},
            {0xb2da50, fescue_stand, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); }, {all_there, known, BETONY_LAND, AUC(491140, AuAt<0x14100>), AUC(b79110, AuAt<0x14040>), AU(b448b0, AuAt<0x14a00>, AuW), {0x8bcc90, (void *)fescue_tile}, {0xbaf790, (void *)fescue_places}, {0xbad250, (void *)fescue_square}, {0x8c0100, (void *)fescue_corner}, {0xb354d0, (void *)fescue_facing}, AU(b44910, AuAt<0x14200>, AuW), AU(bad230, AuAny, AuW, AuW), AU(b2d830, AuFirst, AuW, AuW, AuW, AuW)}, {0x1311650, 0x13d0038}, 60000},
            {0x763440, fescue_viewing, given, {all_there, let_go, no_handle, chance, AU(7c3100, AuAny, AuW), {0x8b0350, (void *)&fescue_ahead<0x8b0350>}, {0x8b23b0, (void *)fescue_seat}, AU(7c2f40, AuYes, AuW, AuIn<3>, AuIn<3>, AuW), {0x8b5380, (void *)fescue_pose}, AU(8b6e60, AuAny, AuW), AU(7cadd0, AuAny, AuW), AU(8b6fb0, AuAny, AuW), {0x8aee00, (void *)fescue_view_made}, {0x8afff0, (void *)fescue_share}, {0x8ae2d0, (void *)fescue_other_share}, AU(8ae2e0, AuUpTo<10>, AuW), AU(760650, AuAny, AuW), AU(7c31e0, AuAny, AuW, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(8b24f0, AuAny, AuW, AuW), AU(760810, AuAny, AuW)}, {0x1311260, 0x13112f0}, 250000},
        });
    }
#endif
