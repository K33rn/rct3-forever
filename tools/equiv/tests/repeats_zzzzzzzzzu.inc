// More larger ones on their own (forever/src/rewrite/repeats_zzzzzzzzzu.cpp).
#if EQUIV_PART == 1
enum : U { CORYDALIS_C = 0x15800, CORYDALIS_F = 0x17000, CORYDALIS_G = 0x18000, CORYDALIS_H = 0x19000 };   // (feverfew_screen has its own from 0x14000 on)
template <U AT, class... A> static U __fastcall corydalis_fast(U a, U b, A... rest) { return h6_note<AT>(a, b, rest...), dev_next(); }
static void corydalis_list(Rng &r, U *list, U all, U things, U apart, int kinds) {   // (those from first to last, some empty)
    const U first = (U)r.range(0, 3), last = first + (U)r.range(0, 5);
    list[0] = ic_p(all), list[4] = r.next(), list[1] = list[4] + (U)(r.range(0, 7) != 0), list[6] = first, list[7] = last;
    for (U k = 0; k < 9; k++) *arena<U>(all + k * 4) = r.range(0, 5) ? ic_p(things + (U)r.range(0, kinds - 1) * apart) : 0;
}
// a mesh
static void corydalis_mesh(Rng &r) {
    strewn_args(r, 9), *arena<U>(0x2c) = 0x8000;
    U *const mesh = arena<U>(IC_SELF);
    mesh[0] = ic_p(CORYDALIS_F), mesh[1] = (U)r.range(0, 5), mesh[2] = ic_p(CORYDALIS_F + 0x100), mesh[5] = ic_p(CORYDALIS_F + 0x200), mesh[7] = (U)r.range(0, 5), mesh[8] = ic_p(CORYDALIS_F + 0x300), mesh[10] = ic_p(CORYDALIS_F + 0x340), mesh[0x17] = ic_p(CORYDALIS_F + 0x380), mesh[0x18] = (U)r.range(0, 5);
    for (U k = 0; k < 20; k++) *arena<float>(CORYDALIS_F + k * 4) = (const float[]){0, 0.005f, 0.0099f, 0.0101f, 1}[r.range(0, 4)];
    for (U k = 0; k < 8; k++) {
        uint16_t *const edge = arena<uint16_t>(CORYDALIS_F + 0x100 + k * 0x10), *const its = arena<uint16_t>(CORYDALIS_F + 0x200 + k * 0x10);
        edge[0] = (uint16_t)r.range(0, 2), edge[1] = (uint16_t)r.range(0, 2), its[4] = (uint16_t)r.range(0, 2), *arena<float>(CORYDALIS_F + 0x20c + k * 0x10) = r.real(-9, 9);
        const int first = r.range(0, 3), then = (first + r.range(1, 3)) % 4;
        its[0] = (uint16_t)first, its[1] = (uint16_t)then, its[2] = (uint16_t)((first + then) % 2 ? (first + 2) % 4 : (first + 1) % 4);
    }
    for (U k = 0; k < 3; k++) arena<U>(0x60)[k] = (U)r.range(0, 2) | (r.next() & 0xffff0000);
}
static U __thiscall corydalis_edge(U mesh, U from, U to) { return h6_note<0x95a660>(mesh, from, to), (dev_next() & 0xffff0000) | dev_next() % 8; }
// what the card has
static U __thiscall corydalis_opened(U held, U from, U many, U how) { return h6_note<7004448>(held, from, many, how), many <= 0x40 && *arena<U>(0x88) ? ic_p(CORYDALIS_C) : 0; }
static void corydalis_sheet(Rng &r) {
    strewn_args(r, 0), feverfew_screen(r), *arena<U>(0x2c) = 0x8000, *arena<U>(swift_table(1) + 8) = (U)(uintptr_t)&corydalis_opened, *arena<U>(0x88) = (U)(r.range(0, 5) != 0);
    *arena<U>(swift_table(2) + 8) = (U)(uintptr_t)(void *)&au_this<7004449, AuMaybe<CORYDALIS_C + 0x400>, AuW, AuW, AuW, AuW>;
    U *const a = arena<U>(0x60);
    a[0] = r.next(), a[1] = r.next() & 0x7fffff, a[2] = r.next() & 0x7fffff, a[3] = r.next() & 0x7fffff, a[4] = (U)r.range(0, 6), a[5] = (U)r.range(1, 20) * 3, a[6] = (U)r.range(1, 40);
    for (U k = 0; k < 80; k++) *arena<U>(CORYDALIS_F + k * 4) = (U)r.range(0, (int)a[6] - 1);
}
// all the water of one kind
static U __thiscall corydalis_counted(U its, U *corners, U *numbers) { return h6_note<0x90f8f0>(its), *corners = dev_next() % 12 ? dev_next() % 9 : 0x8000, *numbers = dev_next() % 9, dev_next(); }
static U __thiscall corydalis_mesh_counted(U its, U kind, U *corners, U *numbers) { return h6_note<0x95b610>(its, kind), *corners = dev_next() % 3, *numbers = dev_next() % 3, dev_next(); }
template <U AT> static U corydalis_fill(U *corners, U *numbers, U *so_far, float *low, float *all) {
    for (U *its : {corners, numbers, so_far}) dev_note(AT, *its), *its += dev_next() % 9 * 4;
    return *low = rpx_float(), *all = rpx_float(), dev_next();
}
static U __thiscall corydalis_filled(U its, U *corners, U *numbers, U *so_far, float *low, float *all) { return dev_note(0x90fbb0, its), corydalis_fill<0x90fbb0>(corners, numbers, so_far, low, all); }
static U __thiscall corydalis_mesh_filled(U its, U kind, U *corners, U *numbers, U *so_far, float *low, float *all) { return h6_note<0x95b6b0>(its, kind), corydalis_fill<0x95b6b0>(corners, numbers, so_far, low, all); }
static U __thiscall corydalis_longer(U *list, U room) { return dev_note(0x926200, room), list[1] = room, dev_next(); }
static void corydalis_water(Rng &r) {
    strewn_args(r, 0), feverfew_screen(r), *arena<U>(0x2c) = 0x8000, *arena<U>(swift_table(1) + 8) = (U)(uintptr_t)(void *)&au_this<7004450, AuMaybe<CORYDALIS_C>, AuW, AuW, AuW, AuW>;
    corydalis_list(r, arena<U>(IC_SELF + 0x64), CORYDALIS_F, CORYDALIS_F + 0x100, 0x40, 4), ic_self(0xb0) = r.range(0, 1) ? ic_p(CORYDALIS_F + 0x400) : 0, *arena<U>(0x60) = 1;
    for (U k = 0; k < 4; k++) *arena<float>(CORYDALIS_F + 0x130 + k * 0x40) = r.real(-9, 9), *arena<U>(CORYDALIS_F + 0x13c + k * 0x40) = (U)(r.range(0, 3) != 0);
    rpv_global(0x133a2d8) = ic_p(CORYDALIS_G), rpv_global(0x133a2dc) = (U)r.range(0, 8);
}
// all say yes
static void corydalis_asked(Rng &r) {
    strewn_args(r, 4);
    U list[8];
    corydalis_list(r, list, CORYDALIS_F, CORYDALIS_G, 0x40, 1), rpq_table(CORYDALIS_G, swift_table(0), {AUV(4, 7004451, AuYes, AuW, AuW, AuW, AuW, AuW)});
    for (U k : {0, 1, 4, 6, 7}) rpv_global(0x1339fd8 + k * 4) = list[k];
}
// pieces that lie alike
static void corydalis_way(Rng &r, float *to) { const float all[3] = {0, 1, 0}; for (int k = 0; k < 3; k++) to[k] = all[k] + r.real(-0.2f, 0.2f); }
static void corydalis_alike(Rng &r) {
    strewn_args(r, 0), corydalis_way(r, arena<float>(0x100)), corydalis_way(r, arena<float>(0x110));
    for (U its : {(U)IC_SELF, (U)CORYDALIS_F}) *arena<U>(its + 0x18) = r.next(), *arena<U>(its + 0xe4) = (U)r.range(0, 3), *arena<float>(its + 0x100) = r.range(0, 4) ? r.real(-3, 0.3f) : 0;
    *(float *)(uintptr_t)0x10f2b28 = r.real(0, 0.2f), *(float *)(uintptr_t)0x10f2b2c = r.real(0, 0.2f);
}
static U __thiscall corydalis_nearest(uint8_t *strays, float its, float side, float times, float allowed) { return h6_note<0xbc4ff0>(h6_v(its), side, times, allowed), *strays = dev_next() % 5 == 0, dev_next(); }
static void corydalis_from(Rng &r) {
    strewn_args(r, 2);
    for (U its : {(U)IC_SELF, (U)CORYDALIS_F}) *arena<U>(its) = ic_p(its == IC_SELF ? CORYDALIS_G : CORYDALIS_H), au_floats(r, its + 0x10, its + 0x1c, 50), corydalis_way(r, arena<float>(its + 0x20)), au_floats(r, its + 0x30, its + 0x3c, 2);
    *arena<U>(CORYDALIS_G + 0x10) = (U)r.range(0x1d, 0x20), *arena<U>(0x60) = (U)r.range(2, 4), *arena<U>(0x64) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 3; k++) *(float *)(uintptr_t)(0x10f2b30 + k * 4) = r.real(-3, 3), *(float *)(uintptr_t)(0x13d0a80 + k * 4) = r.real(-3, 3);
    if (*arena<U>(0x64) & 1) for (U k = 0; k < 3; k++) arena<float>(CORYDALIS_F + 0x20)[k] *= r.range(0, 3) ? -1 : 1;
}
// the small things of a park
static U __thiscall corydalis_listed(U list, U *to) {
    h6_note<0x72f060>(list);
    const U many = dev_next() % 3 ? dev_next() % 4 : dev_next() % 12;
    if (many) *to = ic_p(CORYDALIS_F);
    return many;
}
static void corydalis_small(Rng &r, U kept) {
    strewn_args(r, 4), betony_grid(r, 9), *arena<U>(0x14c24) = ic_p(CORYDALIS_H), *arena<uint8_t>(IC_SELF + 0x54) = 5, ic_self(0x58) = ic_p(CORYDALIS_G), rpv_global(0x13063a0) = rpv_global(0x130638c) = 1;
    for (U k = 0; k < 80; k++) if (r.range(0, 5) == 0) *arena<U>(CORYDALIS_G + k * 4) = 0;
    betony_class<0x10e00>(r, CORYDALIS_C, 0, {AUV(0x30, 7004452, AuUpTo<4>, AuW), AUV(0x28, 7004453, AuAny, AuW, AuOut<1>, AuOut<1>)}, kept), betony_class<0x10e80>(r, CORYDALIS_C + 0x100, 1, {AUV(0x30, 7004454, AuUpTo<4>, AuW), AUV(0x28, 7004455, AuAny, AuW, AuOut<1>, AuOut<1>)}, 2);
    for (U k = 0; k < 7; k++) {
        const U its = CORYDALIS_C + k * 0x100;
        if (k > 1) *arena<U>(its) = *arena<U>(CORYDALIS_C);
        *arena<uint8_t>(its + 0x88) = (uint8_t)r.range(0, 8), *arena<uint8_t>(its + 0x89) = (uint8_t)r.range(0, 8), *arena<uint8_t>(its + 0x8c) = (uint8_t)(r.range(0, 4) == 0);
    }
    for (U k = 0; k < 12; k++) *arena<U>(CORYDALIS_F + k * 4) = ic_p(CORYDALIS_C + (U)r.range(0, 6) * 0x100);
}
static void corydalis_any(Rng &r) {
    corydalis_small(r, 0), rpv_global(0x1306350) = (U)r.range(0, 9), rpv_global(0x130634c) = rpv_global(0x1306350) + (U)r.range(0, 9);
    U *const a = arena<U>(0x60);
    a[0] = (r.next() & ~0xffu) | (U)r.range(0, 3), a[1] = (r.next() & ~0xffu) | (U)r.range(0, 3), a[2] = (r.next() & ~0xffu) | (U)r.range(0, 4), a[3] = (r.next() & ~0xffu) | (U)r.range(0, 4), a[4] = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
static void corydalis_between(Rng &r) { corydalis_small(r, 2), arena<float>(0x60)[0] = r.real(-200, 100), arena<float>(0x60)[1] = arena<float>(0x60)[0] + r.real(0, 99), arena<U>(0x60)[2] = (U)r.range(0, 4) | r.next() << 8, arena<U>(0x60)[3] = (U)r.range(0, 4) | r.next() << 8; }
// a flat piece's squares
static U __thiscall corydalis_square(U squares, U column, U row, U *to_column, U *to_row) { return h6_note<0x827530>(squares, column, row), *to_column = dev_next() % 4, *to_row = dev_next() % 3, (dev_next() & ~0xffu) | (dev_next() % 6 != 0); }
static void corydalis_met(Rng &r) {
    strewn_args(r, 0), rpv_global(0x130b5c8) = 1;
    U *const a = arena<U>(0x60);
    for (U k = 0; k < 8; k++) a[k] = (U)r.range(-3, 9);
    a[0] = (U)r.range(-1, 3), a[4] = (U)r.range(-1, 3), a[8] = ic_p(CORYDALIS_C), a[9] = ic_p(CORYDALIS_C + 0x40), a[10] = (U)r.range(0, 4);
    for (U k = 0; k < 16; k++) if (r.range(0, 3) == 0) *arena<uint8_t>(CORYDALIS_C + k) = 0;
    ic_self(0x5c) = ic_p(CORYDALIS_C + 0x100), ic_self(0x60) = (U)r.range(0, 4), *arena<uint8_t>(CORYDALIS_C + 0x194) = (uint8_t)r.range(0, 1);
    betony_class<0x10e00>(r, CORYDALIS_F, 0, {}, 2);
    for (U k = 0; k < 4; k++) {
        const U its = CORYDALIS_F + k * 0x200, below = CORYDALIS_G + k * 0x80;
        *arena<U>(CORYDALIS_C + 0x44 + k * 0x14) = ic_p(CORYDALIS_C + 0x200 + k * 0x10), *arena<U>(CORYDALIS_C + 0x20c + k * 0x10) = r.range(0, 6) ? ic_p(its) : 0, *arena<U>(its) = *arena<U>(CORYDALIS_F);
        *arena<uint8_t>(its + 0x131) = (uint8_t)(r.range(0, 5) == 0), *arena<U>(its + 0x9c) = ic_p(below), *arena<U>(its + 0xa8) = (U)r.range(-20, 20), *arena<U>(below + 0x10) = 4, *arena<U>(below + 0x18) = ic_p(CORYDALIS_H + k * 0x100), *arena<U>(below + 0x48) = r.range(0, 2) ? r.next() : r.range(0, 1) ? 4 : 0x22;
        for (U n = 0; n < 12; n++) *arena<U>(CORYDALIS_H + k * 0x100 + n * 0x14) |= (U)(r.range(0, 2) != 0), *arena<U>(CORYDALIS_H + k * 0x100 + n * 0x14 + 4) = (U)r.range(-50, 50), *arena<U>(CORYDALIS_H + k * 0x100 + n * 0x14 + 8) = (U)r.range(-50, 50);
    }
}
// time that goes by
static void corydalis_picture(Rng &r) { strewn_args(r, 1), rpq_table(IC_SELF, swift_table(0), {AUV(0xa0, 7004456, AuAny, AuW, AuW)}), *arena<float>(0x60) = r.real(0, 2), *arena<U>(0x64) = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0xb8) = (U)(r.range(0, 3) ? r.range(0, 347) : 347), *arena<float>(IC_SELF + 0xbc) = r.real(0, 1), *arena<float>(IC_SELF + 0x114) = r.real(0, 2); }
static void corydalis_time(Rng &r) {
    strewn_args(r, 1), *arena<float>(0x100) = r.real(0, 3), *arena<float>(0x10c) = r.range(0, 3) ? r.real(0, 3) : 0, ic_self(0x14) = ic_p(CORYDALIS_C), *arena<float>(CORYDALIS_C + 0x2c) = r.real(0, 99);
    corydalis_list(r, arena<U>(IC_SELF + 0x18), CORYDALIS_F, CORYDALIS_G, 0x200, 3), rpq_table(CORYDALIS_G, swift_table(0), {AUV(0x1c, 7004457, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) *arena<U>(CORYDALIS_G + k * 0x200) = *arena<U>(CORYDALIS_G), *arena<U>(CORYDALIS_G + k * 0x200 + 0x190) = (U)r.range(-1, 4);
    ic_self(0x38) = (U)r.range(0, 3), ic_self(0x3c) = (U)r.range(0, 2), ic_self(0x40) = (U)r.range(0, 3);
    rpv_global(0x1307088) = (U)r.range(0, 3), rpv_global(0x13070b0) = r.next(), rpv_global(0x13070b4) = r.next(), rpv_global(0x12f0058) = r.next();
}
// what land costs
static void corydalis_cost(Rng &r) { strewn_args(r, 3), betony_grid(r, 1), ic_self(0x3c) = ic_p(CORYDALIS_F), ic_self(0x40) = (U)r.range(0, 5), ic_self(0x44) = (U)r.range(-1, 5), arena<U>(0x60)[0] = (U)r.range(-1, 9), arena<U>(0x60)[1] = (U)r.range(-1, 9); if ((int)ic_self(0x44) < 0) ic_self(0x44) = 0; }
static void corydalis_stretch(Rng &r) {
    strewn_args(r, 0);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, 3), a[1] = (U)r.range(0, 3), a[2] = (U)r.range(0, 5), a[3] = (U)r.range(0, 5), *arena<U>(0x7c) = (U)r.range(0, 2);
    ic_self(0x64) = 6, ic_self(0x6c) = ic_p(CORYDALIS_F), ic_self(0x74) = ic_p(CORYDALIS_C), ic_self(0xac) = (U)r.range(0, 2), ic_self(0xb4) = ic_p(CORYDALIS_C + 0x400);
    for (U k = 0; k < 36; k++) *arena<U>(CORYDALIS_F + k * 0x18) = (U)r.range(-1, 2);
    for (U k = 0; k < 4; k++) { const U its = CORYDALIS_C + 0x400 + k * 8; *arena<U>(its) = (U)r.range(0, 1), *arena<U>(its + 4) = (U)(r.range(0, 3) == 0); if (k) *arena<U>(CORYDALIS_C + (k - 1) * 0xb8 + 8) = ic_p(its); }
    rpv_global(0x12f468c) = r.range(0, 2) ? ic_p(CORYDALIS_G) : 0, *arena<U>(CORYDALIS_G + 8) = 6, *arena<U>(CORYDALIS_G + 0x10) = ic_p(CORYDALIS_G + 0x40), *arena<U>(CORYDALIS_G + 0x30) = ic_p(CORYDALIS_G + 0x100), rpv_global(0x10f0a14) = r.next(), rpv_global(0x10f0a18) = r.next();
    for (U k = 0; k < 40; k++) *arena<uint16_t>(CORYDALIS_G + 0x40 + k * 2) |= (uint16_t)(r.range(0, 1) ? 0x200 : 0), *arena<float>(CORYDALIS_G + 0x100 + k * 4) = r.range(0, 2) ? 0 : r.real(-1, 1);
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
            {0x95a700, corydalis_mesh, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xffff; }, {{0x95a660, (void *)corydalis_edge}}, {}, 20000},
            {0x95a510, corydalis_mesh, nothing, {}, {}, 6000},
            {0x95b8d0, corydalis_mesh, [](void *fn) { return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, *arena<U>(0x60) & 0xffff, *arena<U>(0x64) & 0xffff, *arena<U>(0x80) % 6, ic_p(CORYDALIS_F), ic_p(0x14000), *arena<U>(0x70), ic_p(0x74), *arena<U>(0x78), *arena<U>(0x7c)), 0u; }, {AU(95a150, AuAny, AuW, AuW), AU(493860, AuAny, AuW, AuW), AU(95a700, AuAny, AuW, AuW, AuW, AuW), AU(95a510, AuAny, AuW)}, {}, 40000},
            {0x9123e0, corydalis_sheet, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], ic_p(CORYDALIS_H), a[4], ic_p(0x19800), ic_p(CORYDALIS_F), a[5]); }, {{0xbcdfd0, (void *)re_alloc}, {0xbffb60, (void *)feverfew_order}, {0xbe8fe0, (void *)feverfew_shape}}, {0x13d0db8, 0x13d0e34, 0x1400304, 0x14002fc}, 10000},
            {0x946fc0, corydalis_water, answers_of, {{0x926200, (void *)corydalis_longer}, {0x90f8f0, (void *)corydalis_counted}, {0x95b610, (void *)corydalis_mesh_counted}, {0xbec340, (void *)feverfew_held}, {0xbcdfd0, (void *)re_alloc}, {0xbcdfc0, (void *)tutsan_alloc}, AUC(bce010, AuAny, AuW), {0x90fbb0, (void *)corydalis_filled}, {0x95b6b0, (void *)corydalis_mesh_filled}, AU(9123e0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(9124d0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13d0db8, 0x13d0e34, 0x1400304, 0x14002fc, 0x133a2d8, 0x133a2dc}, 30000},
            {0x8fb1f0, corydalis_asked, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]) & 0xff; }, {}, {0x1339fd8, 0x1339fdc, 0x1339fe8, 0x1339ff0, 0x1339ff4}, 6000},
            {0xbc40a0, corydalis_alike, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *, void *))fn)(AU_SELF, arena<void>(0x100), arena<void>(0x110), arena<void>(CORYDALIS_F)); }, {}, {0x10f2b28, 0x10f2b2c}, 20000},
            {0xbc5580, corydalis_from, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, void *, U, U, U, U, U))fn)(AU_SELF, arena<void>(CORYDALIS_F), ic_p(0x100), ic_p(0x104), ic_p(0x108), a[0], a[1]) & 0xff; }, {AU(bc40a0, AuYes, AuW, AuIn<3>, AuIn<3>, AuW), AU(bc3eb0, AuFloat, AuW), {0xbc4ff0, (void *)corydalis_nearest}}, {0x10f2b30, 0x10f2b34, 0x10f2b38, 0x13d0a80, 0x13d0a84, 0x13d0a88}, 40000},
            {0x71dce0, [](Rng &r) { strewn_args(r, 4), *arena<uint8_t>(IC_SELF + 0xa0) = (uint8_t)r.range(0, 1); for (U k = 0; k < 4; k++) *arena<uint8_t>(IC_SELF + 0x9c + k) = (uint8_t)r.range(0, 9), arena<U>(0x60)[k] = (r.next() & ~0xffu) | (U)r.range(0, 9); }, answers_four, {}, {}, 20000},
            {0x72f060, [](Rng &r) { strewn_args(r, 0), *arena<uint8_t>(IC_SELF + 6) = (uint8_t)r.range(0, 1), *arena<uint16_t>(IC_SELF + 0xa) = (uint16_t)r.range(0, 2); }, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); }, {}, {}, 3000},
            {0x71be20, corydalis_between, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; }, {{0x72f060, (void *)corydalis_listed}, AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(8bcf80, AuAny, AuW, AuW, AuW, AuOut<1>, AuOut<1>)}, {0x1311650, 0x130638c, 0x13063a0}, 30000},
            {0x71ef40, corydalis_any, answers_five, {{0x72f060, (void *)corydalis_listed}, AU(71dce0, AuYes, AuW, AuW, AuW, AuW, AuW), AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AUC(4751e0, AuUpTo<0x8000>), {0x475180, (void *)centaury_luck}}, {0x1311650, 0x130638c, 0x13063a0, 0x130634c, 0x1306350}, 30000},
            {0xa05e10, corydalis_met, given_eleven, {AU(417c20, AuAny, AuW, AuW), AUC(40a010, AuAt<0x14000>), AUC(44cc40, AuAt<0x14100>), AUC(40ea40, AuAt<CORYDALIS_C + 0x180>), {0x827530, (void *)corydalis_square}, AU(71be20, AuNo, AuW, AuW, AuW, AuW, AuW), AU(48c620, AuAny, AuW, AuW, AuW, AuW)}, {0x130b5c8}, 40000},
            {0x7c2740, corydalis_picture, given_two, {}, {}, 20000},
            {0x7bae80, corydalis_time, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), {0x4363d0, (void *)broom_time}, AU(7c3d50, AuAny, AuW, AuW), AU(7b0790, AuAny, AuW, AuW), AU(7c2740, AuAny, AuW, AuW, AuW), AU(7b9ee0, AuAny, AuW, AuW)}, {0x1306d68, 0x1306d6c, 0x1306d70, 0x1306d74, 0x1306d78, 0x1306d7c, 0x1306d80, 0x1306d84, 0x1307088, 0x1307090, 0x1307094, 0x13070b0, 0x13070b4, 0x12f0058, 0x1307ee8}, 30000},
            {0x87c460, corydalis_cost, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, void *))fn)(AU_SELF, a[0], a[1], arena<void>(0x68)), 0u; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(87c030, AuAny, AuW, AuW)}, {0x1311650}, 10000},
            {0xb9a210, corydalis_stretch, given_four, {AUC(87c930, AuAt<0x14000>), AUC(494470, AuAt<CORYDALIS_G>), AU(494920, AuYes, AuW, AuW, AuW), AU(4948d0, AuUpTo<3>, AuW, AuW, AuW), AU(492ed0, AuFloat, AuW, AuW, AuW), AU(492730, AuYes, AuW, AuW, AuW), AU(87c460, AuAny, AuW, AuW, AuW, AuIn<1>)}, {0x12f468c, 0x10f0a14, 0x10f0a18}, 20000},
        });
    }
#endif
