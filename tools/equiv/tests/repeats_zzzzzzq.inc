// Nine functions: a group that sees somewhere to go and that stands around, the options written and read, how the ground leans, what stands in the way, a tree
// laid out, the waters, an enclosure's editor (forever/src/rewrite/repeats_zzzzzzq.cpp).
#if EQUIV_PART == 1
template <U AT> static U __thiscall celosia_kept(U slot, const U *ref) { return h6_note<AT>(slot, ref[0], ref[5], ref[6] & 0xff), dev_next(); }
static void *__cdecl celosia_alloc(U size) { return size == 0x44 && dev_next() % 4 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
// somewhere seen
static U __thiscall celosia_choice(U self, U needs, U *found, U *entrance) { return h6_note<0x76f0d0>(self, needs, *found), *found = ic_p(0x15800), *entrance = dev_next(), BasilSo::out(0); }
static U __thiscall celosia_member(U self, U which) { return h6_note<0x773710>(self, which), (which + (*arena<U>(0x90) & 3)) % 3 ? ic_p(0x16400 + which * 0x100) : 0; }
static void __thiscall celosia_says(U self, U what, RpnReference one, RpnReference other_one) { h6_note<7003550>(self, what), rpn_let_go(7003550, one.words), rpn_let_go(7003551, other_one.words); }
static void celosia_seen(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = ic_p(0x14000), *arena<U>(0x90) = r.next(), rpv_global(0x130694c) = 0, rpv_global(0x12f4c64) = 1, rpv_global(0x130654c) = 2, rpv_global(0x1306554) = aspen_or_none(r, 0x14c00), au_floats(r, 0x14080, 0x1408c, 90);
    swift_ref(r, 0x1431c, 0x14, ic_p(0x14600)), swift_ref(r, 0x1455c, 0x14, r.range(0, 4) ? 0 : ic_p(0x14700), 1, 1), tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 2, 0), quick_link(0x84, 0), quick_link(0x98, 1);
    ic_self(0x48) = (U)r.range(0, 4), ic_self(0x60) = ic_p(0x16000);
    for (U k = 0; k < 4; k++) *arena<U>(0x16004 + k * 0x14) = ic_p(0x16100 + k * 0x40), *arena<U>(0x1610c + k * 0x40) = r.range(0, 5) ? ic_p(0x16400 + k * 0x100) : 0, hyssop_class<0x10e80>(r, 0x16400 + k * 0x100, 1, {{0xe0, (void *)celosia_says}}, 4);
}
// the options: put in place for a run, and what has become of them kept where it is compared
enum : U { CELOSIA_FROM = 0x10ed668, CELOSIA_BYTES = 0x6d8, CELOSIA_KEPT = 0x15000, CELOSIA_MORE = 0x15800 };
static const U CELOSIA_ALSO[] = {0x13d3184, 0x10f45d0, 0x10f45d4, 0x1400150, 0x12f0150, 0x12f0154, 0x12f0158, 0x12f015c, 0x12f0160, 0x12f014c, 0x12f4618, 0x10eca08};
template <class F> static U celosia_options(F run) {
    static uint8_t before[CELOSIA_BYTES];
    static U also[12];
    memcpy(before, &rpv_global(CELOSIA_FROM), CELOSIA_BYTES), memcpy(&rpv_global(CELOSIA_FROM), arena<void>(CELOSIA_KEPT), CELOSIA_BYTES);
    for (U k = 0; k < 12; k++) also[k] = rpv_global(CELOSIA_ALSO[k]), rpv_global(CELOSIA_ALSO[k]) = *arena<U>(CELOSIA_MORE + k * 4);
    const U given = run();
    memcpy(arena<void>(CELOSIA_KEPT), &rpv_global(CELOSIA_FROM), CELOSIA_BYTES), memcpy(&rpv_global(CELOSIA_FROM), before, CELOSIA_BYTES);
    for (U k = 0; k < 12; k++) *arena<U>(CELOSIA_MORE + k * 4) = rpv_global(CELOSIA_ALSO[k]), rpv_global(CELOSIA_ALSO[k]) = also[k];
    return given;
}
static void celosia_set(Rng &r) {
    strewn_args(r, 0);
    const auto put = [](U at) -> U & { return *arena<U>(CELOSIA_KEPT + at - CELOSIA_FROM); };
    const auto puts = [&put](U at, float v) { *(float *)&put(at) = v; };
    for (U k = 0; k < CELOSIA_BYTES; k += 4) *arena<U>(CELOSIA_KEPT + k) = (U)r.range(-1, 6);
    for (U at : {0x10ed860u, 0x10ed874u, 0x10ed888u, 0x10eda2cu, 0x10eda90u}) puts(at, r.real(-50, 150)), puts(at + 4, r.real(-50, 150)), puts(at + 8, r.real(-5, 40)), puts(at + 0xc, r.real(30, 100));
    for (U at = 0x10edab8; at < 0x10edd40; at += 8) put(at + 4) = (r.next() & ~0xffu) | (U)(r.range(0, 1) * r.range(1, 255));
    const auto more = [](U k) -> U & { return *arena<U>(CELOSIA_MORE + k * 4); };
    more(0) = (U)r.range(0, 5), *(float *)&more(1) = r.real(-9, 60), more(2) = (U)r.range(0, 2), more(3) = (U)r.range(0, 2), more(4) = r.next(), more(5) = wordy_any(), more(6) = r.range(0, 1) ? 0xf2dc24 : 0, more(7) = wordy_any(), more(8) = r.range(0, 1) ? 0xf2dc58 : 0, more(9) = r.next(), more(10) = aspen_or_none(r, 0x14000), *(float *)&more(11) = r.real(-1, 2);
    *arena<uint16_t>(0x14000) = (uint16_t)(r.range(0, 1) * r.range(1, 255) | r.range(0, 1) * 0x700), *arena<U>(0x14004) = (U)r.range(-3, 9), *arena<U>(0x14008) = (U)r.range(-3, 9), *arena<U>(0x1400c) = (U)r.range(-3, 9), *arena<float>(0x14010) = r.real(-20, 120);
}
static float __fastcall celosia_loud(U which) { return dev_note(0x47be20, which), (float)(dev_next() % 1500) / 1000 - 0.2f; }
static U *__fastcall celosia_forms(U *to, U zero, U forms) { return dev_note(0xc1bff0, zero), dev_note(0xc1bff0, forms), *to = wordy_any(), to; }
static void __fastcall celosia_no_file(U **path, U **with) { nb_note(0x479850, *path), nb_note(0x479851, *with); }
static U *__fastcall celosia_read(U *to, U zero, U *which, const char **names, U one, U forms) {
    h6_note<0xc1be20>(zero, *which, one, forms), ra_letters(0xc1be20, *names), to[0] = 0xf270d4, to[1] = dev_next(), *which = 1;
    static const U SMOOTH[] = {0, 1, 2, 3, ~0u}, OLD[] = {~0u, 0, 1, 5};
    rpv_global(0x10ed6a4) = SMOOTH[dev_next() % 5], rpv_global(0x10edb70) = dev_next() % 2, rpv_global(0x10ed758) = OLD[dev_next() % 4], rpv_global(0x10ed80c) = dev_next(), rpv_global(0x10edb78) = dev_next() % 3, rpv_global(0x10edbb8) = dev_next() % 3;
    for (U at : {0x10ed860u, 0x10ed874u, 0x10ed888u}) *(float *)&rpv_global(at) = (float)(dev_next() % 1500) / 10 - 20;
    return to;
}
static U __stdcall celosia_voices(U loud) { return dev_note(0x475c10, loud), dev_next(); }
// how the ground leans
static U __thiscall celosia_bone(U self, U **name, U zero) { return h6_note<7003552>(self, zero), nb_note(7003552, *name), dev_next() % 25 ? dev_next() % 9 : ~0u; }
static U __thiscall celosia_place(U self, U which, uint8_t *lost) { h6_note<0x8619e0>(self, which), dev_note(0x8619e0, *lost); if (dev_next() % 30 == 0) *lost = 1; return ic_p(0x14200 + dev_next() % 6 * 0x40); }
static float __thiscall celosia_height(U grid, U x, U z, const U *spot) { return h6_note<0x8f6760>(grid, x, z, spot[3]), (float)(dev_next() % 1000) / 300; }
static void celosia_feet(Rng &r) {
    strewn_args(r, 0), ic_self(0xa8) = r.range(0, 9) ? ic_p(0x14000) : 0, rpq_table(0x14000, swift_table(0), {{4, (void *)celosia_bone}}), au_floats(r, 0x14090, 0x1409c, 60), au_floats(r, 0x14200, 0x14400, 4), rpv_global(0x1311650) = aspen_or_none(r, AU_A), *arena<U>(AU_A + 0x7c) = r.next(), apt_byte(r, AU_A + 0x2c, 1);
    for (U k = 0; k < 3; k++) rpv_global(0x10f2ea0 + k * 4) = r.next();
    if (r.range(0, 9) == 0) for (U k = 0; k < 0x200; k += 4) *arena<U>(0x14200 + k) = 0;
}
// what stands in the way
static U __thiscall celosia_square(U self, U a, U b, U *along, U *across) { return h6_note<0x827530>(self, a, b), *along = dev_next() % 4, *across = dev_next() % 4, dev_next(); }
static U __fastcall celosia_pose(U *to, U a, U b, U c, U d, U e, U f) { h6_note<0x85cc50>(a, b, c, d, e, f); for (U k = 0; k < 16; k++) to[k] = dev_next(); return dev_next(); }
static void __stdcall celosia_points(U, U size, U many, U make) { h6_note<0x402b90>(size, many, make); }
static U __thiscall celosia_meets(U self, const U *pose, U how, U along, U across, const U *solid, U many) {
    h6_note<0xcde1a0>(self, how, along, across, many);
    for (U k = 0; k < 16; k++) dev_note(0xcde1a1, pose[k]);
    for (U n = 0; n < 2; n++, solid += 0x188) {
        dev_note(0xcde1a2, solid[0]);
        for (U k = 0; k < 6; k++) for (U i = 0; i < 3; i++) dev_note(0xcde1a3, solid[4 + k * 4 + i]);
        for (U k = 0; k < 25; k++) dev_note(0xcde1a4, solid[0x84 + k]);
        for (U k = 0; k < 16; k++) dev_note(0xcde1a5, solid[0x105 + k]);
    }
    return TormentilSeldom::out(0);
}
static void celosia_block(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[2] = ic_p(0x14c00), au_floats(r, 0x14c00, 0x14c40, 30), ic_self(0) = ic_p(0x14000), *arena<U>(0x14004) = r.next(), *arena<U>(0x14010) = (U)r.range(0, 5), *arena<U>(0x14018) = ic_p(0x15000), ic_self(0xc) = (U)r.range(-3, 3), *(float *)&rpv_global(0x1106d08) = 1 + tarragon_float(r, 2);
    for (U k = 0; k < 40; k++) *arena<U>(0x15004 + k * 0x14) = (U)r.range(-30, 60);
    rpq_table(0x14800, swift_table(0), {AUV(0x9c, 7003553, AuMaybe<0x14900>, AuW), AUV(0x94, 7003554, AuMaybe<0x14a00>, AuW)}), *arena<float>(0x14a24) = tarragon_float(r, 5), apt_byte(r, 0x14b08, 5);
}
// a tree laid out
static void celosia_node(Rng &r, U at, U k, U first, U many) {
    swift_ref(r, at + 0x20, 0x14, r.range(0, 3) ? ic_p(0x18400 + k * 0x100) : 0, 0, k), *arena<U>(0x184a8 + k * 0x100) = (U)r.range(0, 4), *arena<U>(at + 0x3c) = ic_p(0x17000 + k * 0x80), *arena<U>(at + 0x44) = ic_p(0x18000 + (U)r.range(0, 3) * 0x100), apt_byte(r, at + 0x48, 5), apt_byte(r, at + 0x49, 1), *arena<U>(at + 0x4c) = ic_p(at + 0x60), *arena<U>(at + 0x50) = many;
    for (U i = 0; i < 0x20; i++) *arena<U>(0x17000 + k * 0x80 + i * 4) = ic_p(0x18000 + (U)r.range(0, 3) * 0x100);
    for (U i = 0; i < many; i++) *arena<U>(at + 0x60 + i * 4) = ic_p(first + i * 0x100);
}
static void celosia_tree(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<float>(0x60)[0] = r.real(-90, 90), arena<float>(0x60)[1] = r.real(-90, 90), rpv_global(0x1341524) = 0, *(float *)&rpv_global(0x1341470) = 1 + tarragon_float(r, 30);
    for (U k = 0; k < 4; k++) sweetflag_window(r, 0x18000 + k * 0x100);
    celosia_node(r, IC_SELF, 0, 0x14000, (U)r.range(0, 3));
    for (U k = 0; k < 3; k++) celosia_node(r, 0x14000 + k * 0x100, k + 1, 0x15000 + k * 0x400, (U)r.range(0, 3));
    for (U k = 0; k < 9; k++) celosia_node(r, 0x15000 + k / 3 * 0x400 + k % 3 * 0x100, k + 4, 0, 0);
}
// a group stands around something
static U __thiscall celosia_one_of(U self, U which) { return h6_note<0x773711>(self, which), ic_p(0x15000 + which * 0x200); }
static U *__thiscall celosia_lists(U *to, U many) { return dev_note(0x7752f0, many), to[0] = ic_p(0x17004), to[1] = many, to; }
template <U AT> static U __thiscall celosia_put(U self, U *room) { dev_note(AT, self); for (U k = 0; k < 3; k++) room[k] = dev_next(); return ic_p(0x14900); }
static void celosia_around(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(0x14000) : 0, apt_byte(r, 0x14154, 0), rpv_global(0x130625c) = aspen_or_none(r, 0x14800), rpv_global(0x130654c) = 0, au_floats(r, 0x14900, 0x1490c, 2), au_floats(r, 0x14e80, 0x14e8c, 90);
    if (r.range(0, 4)) *arena<uint8_t>(0x14154) = 0;
    quick_link(0x100, 0), quick_link(0x114, 1), quick_link(0x128, 2), quick_link(0x16c, 3), ic_self(0x48) = (U)r.range(0, 4), ic_self(0x50) = ic_p(0x14a00), *arena<U>(0x14a0c) = r.range(0, 7) ? ic_p(0x15000 + (U)r.range(0, 3) * 0x200) : 0, ic_self(0x13c) = ic_p(0x19800), ic_self(0x140) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) hyssop_class<0x10e00>(r, 0x15000 + k * 0x200, 0, {}, 1), *arena<uint8_t>(0x15120 + k * 0x200) = (uint8_t)r.range(0, 3);
    *arena<U>(0x17000) = 2;
    for (U n = 0; n < 2; n++) {
        const U list = 0x17004 + n * 0x14;
        *arena<U>(list) = (U)r.range(0, 5), *arena<U>(list + 4) = ic_p(0x17100 + n * 0x40), *arena<U>(list + 0xc) = ic_p(0x17120 + n * 0x40);
        for (U k = 0; k < 5; k++) *arena<U>(0x17100 + n * 0x40 + k * 4) = ic_p(0x17800 + (U)r.range(0, 2) * 0x600), *arena<U>(0x17120 + n * 0x40 + k * 4) = (U)r.range(0, 7);
    }
    for (U k = 0; k < 3; k++) quick_link(0x17800 + k * 0x600 + 0x4b8 - IC_SELF, k + 4);
}
// the waters
static U *__thiscall celosia_texture(U *ref, const char *name, U from, U one) { return ra_letters(0x403f30, name), dev_note(0x403f30, from), dev_note(0x403f30, one), ref[0] = dev_next(), ref[2] = ic_p(0x15000 + dev_next() % 3 * 0x100), ref; }
static U __thiscall celosia_surface(U self, U on, U across, U down, U bits, U named, U how) { return h6_note<0xbfcf40>(self, on, across, down, bits, named, how), self; }
static void celosia_waters(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = aspen_or_none(r, 0x14000), rpv_global(0x1103b98) = ic_p(0x14100), rpv_global(0x1103b6c) = r.next(), rpv_global(0x10eca04) = r.next(), rpv_global(0x13d0e04) = r.next(), rpv_global(0x13d0db8) = r.next(), apt_byte(r, 0x14004, 1), apt_byte(r, 0x14104, 1), ic_self(0x3e8) = r.next();
    for (U k = 0; k < 3; k++) {
        const U at = 0x15000 + k * 0x100;
        *arena<U>(at + 0x30) = (r.next() & ~0xffffu) | (U)r.range(1, 3), *arena<U>(at + 0x34) = ic_p(at + 0x40), *arena<U>(at + 0x40) = ic_p(at + 0x50), *arena<U>(at + 0x50) = ic_p(at + 0x60), *arena<U>(at + 0x60) = ic_p(at + 0x70), rpq_table(at + 0x70, swift_table(0), {AUV(0x34, 7003555, AuUpTo<700>, AuW)});
    }
}
// an enclosure's editor
static U __thiscall celosia_window(U self, U maker, U **name, U how) { return h6_note<0x63b780>(self, maker, how), nb_note(0x63b780, *name), dev_next(); }
static U *__thiscall celosia_scope(U *to, U maker) { return dev_note(0x41c740, maker), *to = wordy_any(), to; }
static U __thiscall celosia_hears(U self, const U *hears) { return h6_note<0xba4dd0>(self, hears[0], hears[1]), ic_self(0xe8) = ic_p(0x15000), ic_self(0xec) = dev_next() % 4, dev_next(); }
static U __thiscall celosia_button(U self, U in_it, U **name, U which, U looks) { return h6_note<0x67be81>(self, in_it, which, looks), nb_note(0x67be81, *name), ic_p(0x14500); }
static U __thiscall celosia_choices(U self, U in_it, U **name, U how) { return h6_note<0xb94fd0>(self, in_it, how), nb_note(0xb94fd0, *name), ic_p(0x14400); }
static void celosia_enclosure(Rng &r) {
    strewn_args(r, 4), nt_handles(), arena<U>(0x60)[0] = aspen_or_none(r, 0x14000), arena<U>(0x60)[1] = r.range(0, 1) ? ic_p(0x14200) : 0, *arena<U>(0x14200) = wordy_any(), rpv_global(0x13d022c) = ic_p(0x14300), *arena<U>(0x14308) = r.range(0, 2) ? 0xf34420 : 0, apt_byte(r, 0x14004, 1), apt_byte(r, 0x14304, 1);
    for (U at : {0x10ec9e8u, 0x10f2ad0u, 0x12fdef4u, 0x12fc0c4u, 0x12fec4cu}) rpv_global(at) = r.next();
    rpv_global(0x13d05e0) = aspen_or_none(r, 0x14800), rpv_global(0x13d05fc) = 0, rpq_table(0x14400, swift_table(0), {AUV(0xf8, 7003556, AuAny, AuW)}), sweetflag_window(r, 0x14500), sweetflag_window(r, IC_SELF);
    for (U k = 0; k < 4; k++) *arena<U>(0x15000 + k * 0x20) = ic_p(0x15800 + k * 0x100), sweetflag_window(r, 0x15800 + k * 0x100), swift_ref(r, 0x15004 + k * 0x20, 0x14, r.range(0, 3) ? ic_p(0x16000) : 0, 0, k);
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
            {0x77b820, celosia_seen, says_of, {alloc, handle, let_go, chance, {0x40f730, (void *)escallonia_unlinked}, AU(784700, AuMaybe<0x15000>, AuW), AU(4bf1f0, AuAny, AuW, AuIn<3>, AuW), AU(76dff0, AuFirst, AuW), AU(76f8f0, BasilSo, AuW, AuW, AuW, AuW, AuW, AuW), AU(7837d0, BasilSo, AuW, AuW, AuW), {0x76f0d0, (void *)celosia_choice}, {0x77a480, (void *)&escallonia_referred<0x77a480>}, {0x777660, (void *)&celosia_kept<0x777660>}, {0x42e030, (void *)feels_empty}, {0x773710, (void *)celosia_member}}, {0x130694c, 0x12f4c64, 0x130654c, 0x1306554}, 60000},
            {0x47b570, celosia_set, [](void *fn) { return celosia_options([fn] { return ((U(__cdecl *)())fn)() & 0xff; }); }, wordy_texts({all_there, narrow, room, AUF(479630, AuAny, AuW, AuW), {0x453630, (void *)sold_language}, {0x47be20, (void *)celosia_loud}, AUC(49c9e0, AuUpTo<9>), {0x458150, (void *)&hyssop_folder<0x458150>}, {0x458820, (void *)&hyssop_folder<0x458820>}, {0x4420e0, (void *)zinnia_before}, {0x403bb0, (void *)brief_with}, {0xbe5fd0, (void *)rpn_opened}, AU(be40d0, BasilMostly, AuW), {0xc1bff0, (void *)celosia_forms}, {0xbe4060, (void *)sedge_wrote}, AU(be5360, AuAny, AuW), AU(be4f30, AuAny, AuW)}), {}, 20000},
            {0x47aea0, celosia_set, [](void *fn) { return celosia_options([fn] { return ((void(__cdecl *)())fn)(), 0u; }); }, wordy_texts({all_there, narrow, room, {0xbcf710, (void *)larch_copied}, {0x458150, (void *)&hyssop_folder<0x458150>}, {0x458820, (void *)&hyssop_folder<0x458820>}, {0x4420e0, (void *)zinnia_before}, {0x403bb0, (void *)brief_with}, {0xbe45e0, (void *)thyme_is_file}, {0x479850, (void *)celosia_no_file}, {0xc1be20, (void *)celosia_read}, AUC(860a20, AuAny), {0x4547b0, (void *)&rpo_text<0x4547b0>}, AUF(47c4e0, AuAny, AuW, AuX, AuW), {0x475c10, (void *)celosia_voices}, AUF(49cbe0, AuAny, AuW, AuX)}), {}, 20000},
            {0xb494f0, celosia_feet, nothing, wordy_texts({all_there, ground, ground_ready, known, {0x8619e0, (void *)celosia_place}, {0x8f6760, (void *)celosia_height}}), {0x1311650, 0x10f2ea0, 0x10f2ea4, 0x10f2ea8}, 40000},
            {0x85e7b0, celosia_block, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, void *, U, U, U))fn)(AU_SELF, arena<void>(0x14800), a[0], a[1], a[2]) & 0xff; }, {AUC(5bd2f0, AuAny), AU(cdeb10, AuMaybe<0x14b00>, AuW, AuW, AuW), {0x827530, (void *)celosia_square}, {0x85cc50, (void *)celosia_pose}, {0x402b90, (void *)celosia_points}, {0xcde1a0, (void *)celosia_meets}}, {0x1106d08}, 40000},
            {0x9bd360, celosia_tree, answers_two, {icon, pictured, ref_gone, AU(6afd40, AuAny, AuW, AuIn<4>), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(9bc2d0, AuAny, AuW, AuW), AU(6b0230, AuAny, AuW, AuW, AuW)}, {0x1341524, 0x1341470}, 10000},
            {0x77cc80, celosia_around, says_two, {all_there, handle, let_go, no_handle, chance, known, turned, along, AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), {0x8b0320, (void *)&celosia_put<0x8b0320>}, {0x8b0350, (void *)&celosia_put<0x8b0350>}, AU(71b370, AuMaybe<0x14d00>, AuW, AuIn<3>, AuW), AU(774520, TormentilSeldom, AuW), AU(772b50, AuAt<0x14e00>, AuW), {0xbed6e0, (void *)&betony_square<0xbed6e0>}, AU(726930, AuAny, AuW, AuOut<3>), AU(417a20, AuAny, AuW, AuW), {0x773710, (void *)celosia_one_of}, {0x7752f0, (void *)celosia_lists}, AU(7741e0, AuAny, AuW, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), arrays, AUC(bce010, AuAny, AuW)}, {0x130625c, 0x130654c}, 60000},
            {0x4293a0, celosia_waters, answers_of, wordy_texts(with(makers, {{0xbcdfc0, (void *)celosia_alloc}, starts, array, ref_gone, lookup, {0x403f30, (void *)celosia_texture}, AU(425a60, AuAny, AuW), AU(426bc0, AuFirst, AuW, AuW), AU(428fb0, AuAny, AuW), AU(426f40, AuAny, AuW, AuW), AU(425b80, AuAny, AuW, AuW), {0xbfcf40, (void *)celosia_surface}, AU(6a3b60, AuFirst, AuW, AuIn<2>, AuIn<2>, AuW)})), {0x1103b98, 0x1103b6c, 0x10eca04, 0x13d0e04, 0x13d0db8}, 10000},
            {0xb95ad0, celosia_enclosure, answers_four, wordy_texts(with(with(makers, joins), {all_there, called, ref_gone, tipped, icon, child, window_title, {0x41c740, (void *)celosia_scope}, {0x63b780, (void *)celosia_window}, {0xb94fd0, (void *)celosia_choices}, {0x67be80, (void *)celosia_button}, AU(6ab2a0, AuAt<0x14600>, AuW, AuW, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW), AU(67b710, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(4d7e70, AuAny, AuW, AuW), AU(ba5e40, AuFirst, AuW), {0xba4dd0, (void *)celosia_hears}, AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(67a580, AuAny, AuW, AuW), AU(b94bd0, AuAny, AuW, AuW)})), {0x13d022c, 0x10ec9e8, 0x10f2ad0, 0x12fdef4, 0x12fc0c4, 0x12fec4c, 0x13d05e0, 0x13d05fc}, 10000},
        });
    }
#endif
