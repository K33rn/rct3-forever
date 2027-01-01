// Whom a group goes to, a thing set down, a place liked, a car moved on, a hole ended, a film told of, a place taken, a picture from one side (forever/src/rewrite/repeats_zzzzzzzd.cpp).
#if EQUIV_PART == 1
// whom a group goes to
static U __thiscall clary_nearest(U self, const U *from, uint8_t is_path, U by, U *chooses, U a, U b, U many, U none) {
    h6_note<0x7e8100>(self, from[0], is_path, by, chooses[0], chooses[0] == 0xf6d37c ? *(uint8_t *)&chooses[1] : 0, a, b, many, none);
    const U found = dev_next() % 3 ? ic_p(0x15c00 + dev_next() % 2 * 0x40) : 0;
    if (chooses[0] != 0xf6d378) return found;
    for (U k = 4; k < 7; k++) dev_note(0x7e8100, chooses[k]);
    dev_note(0x7e8100, chooses[8]), dev_note(0x7e8100, *(uint8_t *)&chooses[9]), dev_note(0x7e8100, chooses[10]);
    return chooses[8] = found, dev_next();
}
static U __thiscall clary_reaches(U self, const U *ends, U from, U way, U a, U b) { return h6_note<0x7e8ca0>(self, ends[0], ends[1], ends[2] & 0xffffff, ends[3] & 0xffff, from, way, a, b), (dev_next() & ~0xffu) | (dev_next() % 2); }
static U __thiscall clary_square(U self, const U *place, U *high) { h6_note<0x71b370>(self, place[0], place[1], place[2], high ? 1 : 0); if (high) *high = dev_next(); return dev_next() % 2 ? ic_p(0x15d00) : 0; }
static U __thiscall clary_goal(U self, U *room) { h6_note<0x726930>(self); for (U k = 0; k < 3; k++) room[k] = dev_next(); return (U)(uintptr_t)room; }
static void clary_group(Rng &r) {
    static const U LINKS[] = {0x100, 0x114, 0x128, 0x1c4};
    strewn_args(r, 1), nt_handles(), betony_grid(r, 2);
    rpv_global(0x130654c) = 0, rpv_global(0x13063bc) = 1, rpv_global(0x12f4c64) = 2, rpv_global(0x130625c) = aspen_or_none(r, 0x15e00), rpv_global(0x1309e20) = aspen_or_none(r, 0x15f00), rpv_global(0x12f0058) = 0;
    for (U k = 0; k < 4; k++) quick_link(LINKS[k], k);
    const U many = ic_self(0x48) = (U)r.range(1, 3);
    ic_self(0x88) = ic_p(0x14080), ic_self(0x7c) = (U)(r.range(0, 1) ? 0x10 : 3), ic_self(0xe4) = (U)(r.range(0, 4) ? 0 : r.range(1, 2)), ic_self(0x140) = r.range(0, 1) ? many : 9, ic_self(0x13c) = ic_p(0x14100), ic_self(0x148) = ic_p(0x14180), *arena<U>(0x1418c) = aspen_or_none(r, 0x141c0), rpq_table(0x141c0, swift_table(3), {AUV(0, 7003935, AuAny, AuW, AuW)});
    for (U k = 0; k < 3; k++) {
        const U at = 0x16000 + k * 0x800;
        rsr_ref(r, 0x14004 + k * 0x14, ic_p(at), 0, AU_A + k * 0x40);
        *arena<U>(at + 0x20) = (U)r.range(0, 1), *arena<U>(at + 0x24) = (U)r.range(0, 1), *arena<U>(at + 0xb8) = (U)r.range(0, 0x40), *arena<float>(at + 0xbc) = r.real(0, 30), *arena<U>(at + 0x190) = (const U[]){0x10, 0x10, 4, 7}[r.range(0, 3)], *arena<U>(at + 0x194) = (U)(r.range(0, 3) ? 2 : 1);
        rsr_ref(r, at + 0x560, r.range(0, 1) ? ic_p(0x15d80) : 0, 2, AU_B + k * 0x40);
    }
    *arena<U>(0x14080) = (U)r.range(0, 1), *arena<U>(0x14084) = (U)r.range(0, 1);
    rsr_ref(r, IC_SELF + 0x50, ic_p(0x16000), 0, AU_A), rsr_ref(r, IC_SELF + 0x1c8, r.range(0, 2) ? 0 : ic_p(0x15c80), 1, AU_C);
    ic_self(0x60) = ic_p(0x14000), *arena<U>(0x60) = r.range(0, 2) ? ic_p(0x16000 + (U)r.range(0, 2) * 0x800) : 0;
}
// a thing set down
template <U AT> static U __thiscall clary_posed(U self, float *to, U which) { h6_note<AT>(self, which); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static U __thiscall clary_people(U self, U none) { return h6_note<0x7b6180>(self, none), rpv_global(0x1306cd0) = self, dev_next(); }
static U __thiscall clary_heard(U *to, U square, U sound) { return h6_note<0x81e4e0>(0, square, sound), to[0] = dev_next(), (U)(uintptr_t)to; }
static void clary_set_down(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 4), arena<U>(0x60)[1] = (U)r.range(-1, 3), ic_self(0x64) = ic_p(0x14000);
    for (U k = 0; k < 5; k++) *arena<U>(0x14004 + k * 12) = ic_p(0x14100 + k * 0x100);
    *(float *)(uintptr_t)0x130b4e0 = r.real(0, 9), rpv_global(0x133a380) = ic_p(0x14040), rpv_global(0x130b4d4) = r.next(), rpv_global(0x130b4fc) = r.next(), rpv_global(0x130625c) = aspen_or_none(r, 0x15e00), rpv_global(0x1306cd0) = aspen_or_none(r, 0x15f00), rpv_global(0x13429a8) = aspen_or_none(r, 0x14c00);
    *arena<U>(0x14c48) = aspen_or_none(r, 0x15000), *arena<U>(0x14d48) = aspen_or_none(r, 0x15000), au_floats(r, 0x15160, 0x1516c, 150), au_floats(r, 0x15060, 0x1506c, 150), au_floats(r, 0x14f60, 0x14f6c, 150), au_floats(r, 0x14920, 0x1492c, 150), *arena<U>(0x14884) = ic_p(0x14a00), rpq_table(0x14a08, swift_table(0), {{8, (void *)&clary_posed<7003936>}});
}
// a place liked
static U __fastcall clary_litter(const U *place, U *kinds, U reach) { for (U k = 0; k < 3; k++) dev_note(0x79c0a0, place[k]); dev_note(0x79c0a0, reach); for (U k = 0; k < 6; k++) kinds[k] = dev_next() % 3; return dev_next() % 4; }
static void clary_liked(Rng &r) { strewn_args(r, 0), nt_handles(), betony_grid(r, 2), rpq_table(IC_SELF, swift_table(0), {{0xe0, (void *)bryony_says}}), au_floats(r, IC_SELF + 0x40c, IC_SELF + 0x414, 9), *arena<U>(0x15fc8) = (U)r.range(0, 5); }
// a car moved on
static void clary_car(Rng &r) {
    static const U STATES[] = {0xd, 0x16, 0x16, 0x16, 0x20, 0x2d, 0x2c, 0x21, 0x32, 0x45, 0x26, 3};
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14000), au_floats(r, 0x14000, 0x1400c, 9), rpv_global(0x12f5544) = 1, rsr_ref(r, IC_SELF + 0x48, ic_p(0x15000), 1, AU_A), *arena<U>(0x1538c) = r.range(0, 1) ? 0xc : 3;
    apt_set(IC_SELF + 0x1c0, (uint8_t)(r.range(0, 9) == 0)), apt_byte(r, IC_SELF + 0x238, 1), ic_self(0x60) = STATES[r.range(0, 11)], ic_self(0xf4) = (U)(r.range(0, 2) ? 0 : r.range(-1, 3)), *(float *)&ic_self(0x68) = r.real(0, 30), *(float *)&ic_self(0x70) = r.range(0, 9) ? r.real(-4, 4) : 0, ic_self(0xbc) = (U)r.range(0, 3);
    *arena<U>(0x14460) = r.range(0, 1) ? 0xd : 3, au_floats(r, 0x14468, 0x1446c, 30), au_floats(r, 0x14470, 0x14474, 5), *arena<U>(0x14910) = ic_p(0x14a00), apt_set(0x154c0, 1), au_floats(r, 0x15410, 0x15414, 9);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7003937, AuAny, AuW, AuW)});
}
// a hole ended
static U __thiscall clary_effect(U self, U one) { return h6_note<7003938>(self, one), ic_self(0x1ac) = 0, dev_next(); }
static U __fastcall clary_thing(U its) { dev_note(0x833850, its), ic_self(0x1c4) = *arena<U>(ic_self(0x1c4) - ic_p(0)); return dev_next() % 4 ? ic_p(0x14500) : 0; }
static void clary_hole(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 2), rpq_table(0x14c00, swift_table(2), {AUV(0xc, 7003939, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}), rpv_global(0x13cdfe4) = ic_p(0x14f00), rpv_global(0x13ce028) = 1;
    ic_self(0x128) = (U)r.range(-1, 6), ic_self(0x12c) = (U)r.range(-1, 6), ic_self(0x13c) = (U)r.range(-2, 3), ic_self(0x134) = (U)r.range(-3, 3), ic_self(0x138) = (U)r.range(-1, 1), apt_byte(r, IC_SELF + 0x144, 5), ic_self(0x210) = (U)r.range(0, 1);
    const U lists[] = {0x1dc, 0x1f4, 0x1c4};
    for (U l = 0; l < 3; l++) {
        const U many = (U)r.range(0, 3);
        U before = ic_p(IC_SELF + lists[l]);
        for (U k = 0; k <= many; k++) {
            const U at = 0x14000 + l * 0x100 + k * 0x10;
            *arena<U>(before - ic_p(0)) = ic_p(at), *arena<U>(at) = 0, *arena<U>(at + 4) = before, *arena<U>(at + 8) = l == 2 ? r.next() : aspen_or_none(r, 0x14500), before = ic_p(at);
        }
    }
    rpq_table(0x14500, swift_table(0), {AUV(0, 7003940, AuAny, AuW, AuW)}), rpq_table(0x14580, swift_table(1), {{0, (void *)clary_effect}}), rsr_ref(r, IC_SELF + 0x19c, r.range(0, 1) ? ic_p(0x14580) : 0, 1, AU_A);
    ic_self(0x158) = aspen_or_none(r, 0x14604), ic_self(0x108) = aspen_or_none(r, 0x14644), ic_self(0x284) = aspen_or_none(r, 0x14500);
    ic_self(0x28c) = ic_self(0x290) = ic_p(0x14700), *arena<U>(0x14700) = *arena<U>(0x14704) = ic_p(IC_SELF + 0x28c);
    for (U k = 0; k < 4; k++) *(float *)&ic_self(0x148 + k * 4) = (float)r.range(-3, 4);
    *arena<U>(0x14c24) = ic_p(0x15000), *arena<U>(0x14e70) = r.range(0, 4) ? r.next() : 0x10;
    for (U k = 0; k < 81; k++) {
        const U at = 0x15000 + k * 0x18, shared = 0x15900 + k % 4 * 0x10;
        for (U i = 0; i < 4; i++) *arena<float>(at + i * 4) = (float)r.range(-3, 3), *arena<float>(shared + i * 4) = (float)r.range(-3, 3);
        *arena<U>(at + 0x14) = r.range(0, 2) ? 0 : ic_p(shared);
    }
}
// a film told of
static U clary_window(U *self) { rpq_table((U)(uintptr_t)self - ic_p(0) + 4, swift_table(2), {AUV(4, 7003941, AuAny, AuW, AuW)}), self[0x108 / 4] = ic_p(0x14800), self[0x134 / 4] = ic_p(0x14a00); for (U k = 0; k < 4; k++) ((float *)self)[0x1f + k] = rpx_float(); return (U)(uintptr_t)self; }
static U __thiscall clary_named(U *self, U none, U **name, U how, U lasts, U *title, uint8_t large, U more) { h6_note<0x676320>(none, how, lasts, large, more), dev_note(0x676320, name ? 1 : 0); if (name) nb_note(0x676320, *name); return nb_note(0x676321, title), --title[0], clary_window(self); }
static U __thiscall clary_plain(U *self, U a, U b) { return h6_note<0xa3a120>(a, b), clary_window(self); }
static U *__thiscall clary_title(U self, U *to) { return h6_note<7003942>(self), *to = wordy_any(), to; }
static U *__thiscall clary_film(U *to, U *of, U names) { return h6_note<0x4b7940>((U)(uintptr_t)of, names), *to = wordy_any(), to; }
static void clary_told(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {{0x30, (void *)clary_title}}), ic_self(0x54) = r.range(0, 2) ? 0 : ic_p(0x14400), *arena<U>(0x14508) = ic_p(0x14800), *arena<U>(0x14534) = ic_p(0x14a00), apt_byte(r, IC_SELF + 0x60, 1), ic_self(0x64) = ic_p(0x14100), *arena<U>(0x14104) = (U)r.range(0, 2), rpv_global(0x12f8190) = r.next();
    for (U at : {0x1447cu, 0x1487cu, 0x14a7cu}) au_floats(r, at, at + 0x10, 400);
}
// a place taken
static void clary_place(Rng &r) {
    strewn_args(r, 4), nt_handles(), rpv_global(0x13ce968) = 1, rpq_table(IC_SELF, swift_table(0), {AUV(0x24, 7003943, AuUpTo<2>, AuW, AuW)});
    ic_self(0x40) = ic_p(0x15400), ic_self(0x44) = (U)(r.range(0, 5) != 0), ic_self(0x48) = ic_p(0x15000), ic_self(0x4c) = (U)r.range(1, 6), ic_self(0x54) = (U)r.range(1, 4), *(float *)&ic_self(0x50) = r.real(0.1f, 20), ic_self(0x58) = (U)r.range(0, 5);
    for (U k = 0; k < 6; k++) rsr_ref(r, 0x15004 + k * 0x1c, r.range(0, 1) ? ic_p(0x15800) : 0, 1, AU_A + k * 0x40);
    arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14200), arena<U>(0x60)[2] = ic_p(0x14300), arena<U>(0x60)[3] = aspen_or_none(r, 0x14380), rpq_table(0x14308, swift_table(1), {{8, (void *)&clary_posed<7003944>}});
}
// a picture from one side
static void clary_side(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x14f00), rpv_global(0x1310e60) = ic_p(0x14f80), *arena<U>(0x14f90) = r.next(), rpq_table(0x14f00, swift_table(0), {AUV(0x3c, 7003945, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUV(0xac, 7003946, AuAny, AuW, AuW, AuW), AUV(0xb8, 7003947, AuAny, AuW, AuW, AuIn<16>)});
    ic_self(0) = (U)r.range(0, 2), au_floats(r, IC_SELF + 4, IC_SELF + 0x18, 200), ic_self(0x40) = ic_p(0x14000), ic_self(0x48) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) {
        const U thing = 0x14400 + k * 0x100, model = 0x15000 + k * 0x100;
        *arena<U>(0x14010 + k * 0x1c) = ic_p(thing), *arena<U>(thing + 0xc) = aspen_or_none(r, model), *arena<U>(model + 0x18) = ic_p(model + 0x20), *arena<U>(model + 0x20) = ic_p(model + 0x30), *arena<U>(model + 0x30) = (U)(r.range(0, 4) == 0), *arena<U>(model + 0x38) = ic_p(model + 0x40), *arena<U>(model + 0x64) = (U)r.range(0, 3), *arena<U>(model + 0x68) = ic_p(model + 0x80);
        for (U i = 0; i < 3; i++) {
            const U mesh = 0x15800 + k * 0x100 + i * 0x40;
            *arena<U>(model + 0x80 + i * 4) = ic_p(mesh), *arena<U>(mesh + 4) = aspen_or_none(r, mesh + 0x20), *arena<U>(mesh + 0x30) = r.next();
        }
    }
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
            {0x780b90, clary_group, given, {all_there, known, handle, let_go, no_handle, any, time, BETONY_LAND, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(77d970, AuAny, AuW), AU(7e6ea0, AuFirst, AuW), AU(7731f0, AuMaybe<0x15b00>, AuW, AuW), {0x7e8100, (void *)clary_nearest}, {0x7e8ca0, (void *)clary_reaches}, AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), {0x71b370, (void *)clary_square}, {0x8bcc90, (void *)bryony_square}, {0x726930, (void *)clary_goal}, AU(7745b0, AuAny, AuW), AU(417a20, AuAny, AuW, AuW), AU(773040, AuAny, AuW, AuW, AuW)}, {0x1311650, 0x130654c, 0x13063bc, 0x12f4c64, 0x130625c, 0x1309e20, 0x12f0058, 0x13068b0, 0x13068b8, 0x13068bc, 0x13068d8, 0x13068dc, 0x1306590, 0x1306594}, 150000},
            {0x820ba0, clary_set_down, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {all_there, known, chance, AU(81faf0, AuYes, AuW, AuW, AuW), AU(bfb0b0, AuAny, AuInOut<3>, AuIn<3>, AuW), AU(833850, AuAt<0x14800>, AuW), AU(950c50, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW, AuW, AuW), AUC(a63450, AuAt<0x14d00>), AU(9c48e0, AuFirst, AuW, AuW, AuW, AuW), AU(9c52b0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), {0x71b370, (void *)clary_square}, {0x81e4e0, (void *)clary_heard}, {0x7b6180, (void *)clary_people}, AU(7bb530, AuAny, AuW, AuB, AuB, AuIn<1>)}, {0x130b4e0, 0x133a380, 0x130b4d4, 0x130b4fc, 0x130625c, 0x1306cd0, 0x13429a8}, 60000},
            {0x75ef80, clary_liked, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); }, {all_there, known, no_handle, let_go, BETONY_LAND, {0x79c0a0, (void *)clary_litter}, AU(49b610, AuYes, AuW, AuW, AuW), AU(7c31e0, AuAny, AuW, AuW, AuW), {0x8bcc90, (void *)bryony_square}, AUC(841750, AuAt<0x15f00>), AU(840740, AuFloat, AuW, AuB, AuB, AuW)}, {0x1311650}, 60000},
            {0x5706d0, clary_car, given, {AU(564420, AuAt<0x14800>, AuW), AU(5daa80, AuMaybe<0x14400>, AuW, AuW, AuB), AU(56b040, AuAny, AuW, AuW), AU(5657b0, AuFloat, AuW), AU(5dbba0, AuFloat, AuW, AuW, AuW), AU(5602f0, AuYes, AuW), AU(5dbcd0, AuAny, AuW, AuIn<1>), AU(5dbc60, AuYes, AuW, AuW, AuW, AuW, AuW), AU(569dc0, AuAt<0x15400>, AuW, AuW), AU(562eb0, AuAny, AuW, AuW), AU(5dbbf0, AuYes, AuW, AuW, AuW, AuW)}, {0x12f5544}, 150000},
            {0xab9bc0, clary_hole, nothing, {all_there, known, BETONY_LAND, arrays, unlistened, AU(a9ef10, AuAny, AuW, AuW), AU(a9ef40, AuAny, AuW, AuW), {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0x833850, (void *)clary_thing}, AU(ab3d90, AuAny, AuW), AUC(440fd0, AuAt<0x14e00>), AUF(8fb1f0, AuYes, AuB, AuB, AuIn<4>, AuIn<4>), AUF(8fb270, AuAny, AuB, AuB, AuW, AuW), AU(40f730, AuAny, AuW), AU(800940, AuAny, AuW)}, {0x1311650, 0x13cdfe4, 0x13ce028}, 150000},
            {0x670c00, clary_told, given, wordy_texts({all_there, {0x453630, (void *)rpr_language}, {0xbce970, (void *)rpr_differs}, {0x4b7940, (void *)clary_film}, AU(67ab30, AuAny, AuW), {0x676320, (void *)clary_named}, {0xa3a120, (void *)clary_plain}, AU(6708b0, AuAny, AuW), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6afc20, AuAny, AuW), AU(6b1670, AuAny, AuW), AU(6af710, AuFirst, AuW, AuW, AuW), AU(6a1e20, AuAny, AuW)}), {0x12f8190}, 60000},
            {0xb8c290, clary_place, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; }, {any, handle, unlinked, {0x44e540, (void *)&auc_assigned<0x44e540>}, {0xbedac0, (void *)bright_along}, AU(b44d60, AuFloat, AuW), AU(b44d80, AuFloat, AuW)}, {0x13ce968}, 100000},
            {0x811280, clary_side, nothing, {AU(4664e0, AuAny, AuOut<16>, AuW, AuW, AuW, AuW), AUF(466660, AuAny, AuOut<16>, AuIn<3>, AuIn<3>, AuIn<3>), AUC(cc2ce0, AuAny), AU(cc1f30, AuAny, AuOutW<1>, AuW, AuW, AuW, AuW, AuW, AuW), AU(cc1c60, AuAny, AuW), {0x5bab50, (void *)kelp_begun}, AU(ccbbf0, AuAny, AuW), {0xcc2090, (void *)&re_struct_gone<0xcc2090>}}, {0x13d0db8, 0x1310e60}, 60000},
        });
    }
#endif
