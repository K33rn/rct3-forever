// More of the larger ones (forever/src/rewrite/repeats_zzzzzzzzzzj.cpp).
#if EQUIV_PART == 1
#define B241_TEXTS B235_TEXTS, {0xbd02b0, (void *)b241_longer}, {0xbcffe0, (void *)b241_wider}
static void __thiscall b241_longer(U **held, U many) {   // (a text in bytes, its room made)
    U *const t = *held;
    dev_note(0xbd02b0, many);
    if (many + 1 <= t[2]) return;
    char *const to = (char *)re_alloc(many + 0x10);
    memcpy(to, (void *)(uintptr_t)t[3], t[1] + 1), t[2] = many + 8, t[3] = (U)(uintptr_t)to;
}
static void __thiscall b241_wider(U **held, U many) {
    U *const t = *held;
    dev_note(0xbcffe0, many);
    if (many + 1 <= t[2]) return;
    uint16_t *const to = (uint16_t *)re_alloc(many * 2 + 0x10);
    memcpy(to, (void *)(uintptr_t)t[3], t[1] * 2 + 2), t[2] = many + 4, t[3] = (U)(uintptr_t)to;
}
// an archive opened
static void __thiscall b241_read(U file, U place, uint8_t *to, U size, U a, U b, U c) {
    h6_note<0xc53340>(file, place, size, a, b, c);
    U &read = *arena<U>(0x80);
    const bool is_turned = (rpv_global(0x13d0df2 & ~3u) >> 16 & 0xff) != 0;
    if (read < 8) { *to = *arena<uint8_t>(0x90 + read++); return; }
    if (size == 4) { const U its = read == 8 ? *arena<U>(0x84) : dev_next() % 4; read = 9, *(U *)to = is_turned ? its << 24 : its; }
    else if (size == 2) { const U its = dev_next() % 3; *(uint16_t *)to = (uint16_t)(is_turned ? its << 8 : its); }
    else if (size == 1) *to = dev_next() % 3 ? (uint8_t)('a' + dev_next() % 9) : 0;
    else for (U k = 0; k < size; k++) to[k] = (uint8_t)dev_next();
}
static U *__thiscall b241_text(U self, U *to) { dev_note(0xc3eee0, self); *to = (U)(uintptr_t)re_text(re_one_of(RE_WORDS), true); return to; }
static U *__thiscall b241_widened(U *to, U **from) { re_note_bytes(0xbcfef0, *from); *to = (U)(uintptr_t)re_text((const char *)(uintptr_t)(*from)[3]); return to; }
static U __fastcall b241_kind(U **a, U **b, U its, U **c) { nb_note(0xc2fed0, *a), nb_note(0xc2fed0, *b), dev_note(0xc2fed0, its), nb_note(0xc2fed0, *c); return dev_next() % 3 ? dev_next() : 0; }
static U *__fastcall b241_number(U *to, U its) { dev_note(0xc3c100, its); *to = (U)(uintptr_t)re_text(re_one_of(RE_WORDS)); return to; }
static void __cdecl b241_warned(U what, const char *a, const char *b, const char *c) {
    dev_note(0xc34850, what), h9c_note(0xc34850, a);
    if (what != 0xfb115c && what != 0xfb10e4) h9c_note(0xc34850, b);
    if (what == 0xfb1124) h9c_note(0xc34850, c);
}
static void __stdcall b241_each(U *all, U size, U many, U begun, U ended) {
    for (U its : {size, many, begun, ended}) dev_note(0xddcf99, its);
    for (U k = 0; k < many && k < 8; k++) all[k] = (U)(uintptr_t)re_text("", true);
}
static void b241_archive(Rng &r) {
    b233_begin(r, 0), rpv_global(0x13d0df2 & ~3u) = (U)r.next(), rpv_global(0x10f3058) = (U)(r.range(0, 3) != 0);
    ic_self(0x28) = r.range(0, 30) ? ic_p(B235_B) : 0, *arena<U>(B235_B + 8) = ic_p(B235_C), ic_self(0x78) = aspen_or_none(r, B235_E), *arena<uint8_t>(IC_SELF + 0x65) = (uint8_t)r.range(0, 1), ic_self(0x88) = ic_p(B235_F), ic_self(0x8c) = (U)r.range(0, 99);
    if (!ic_self(0x28)) *arena<uint8_t>(IC_SELF + 0x65) = 0;
    *arena<U>(0x80) = 0, *arena<U>(0x84) = (U)(r.range(0, 9) ? r.range(1, 5) : r.range(-1, 7));
    if (r.range(0, 2) == 0) *arena<U>(0x84) = 5;
    memcpy(arena<char>(0x90), "FGRK", 4);
    for (U k = 4; k < 9; k++) *arena<uint8_t>(0x90 + k) = (uint8_t)(k == 4 ? r.range(0, 3) : r.next());
    if (r.range(0, 9) == 0) *arena<uint8_t>(0x90 + (U)r.range(0, 3)) = 'x';
    for (U at : {0x20u, 0x24u}) {
        U *const name = re_text("park.common", true);
        name[0] = 1, ic_self(at) = (U)(uintptr_t)name;
        if (r.range(0, 1)) name[2] = name[1];
    }
}
// a ride's lists
static U __thiscall b241_first(U *to, U many) { dev_note(0x5d4350, many), to[1] = many, to[0] = many ? (U)(uintptr_t)re_alloc(many * 0x14) : 0; for (U k = 0; k < many; k++) ((U *)(uintptr_t)to[0])[k * 5] = k % 3 ? 0xf3f714 : 0xf3f71c; return many; }
static U __thiscall b241_sixth(U *to, U many) {
    dev_note(0x5d71c0, many), to[1] = many, to[0] = 0;
    if (!many) return 0;
    U *const room = (U *)re_alloc(many * 0x30 + 4);
    room[0] = many, to[0] = (U)(uintptr_t)(room + 1);
    for (U k = 0; k < many; k++) room[1 + k * 12] = 0xf3f73c, room[4 + k * 12] = 0xf3f754, room[11 + k * 12] = ~0u;
    return many;
}
static const U B241_LISTS[6][4] = {{0x12c, 0x14, 0xf3f714, 0}, {0x134, 0x14, 0xf3f71c, 0}, {0x154, 0x24, 0xf3afd0, 0xf3afc8}, {0x13c, 0x20, 0xf3f734, 0xf3f74c}, {0x144, 0x20, 0xf3afc0, 0xf3afb8}, {0x110, 0x30, 0xf3f73c, 0xf3f754}};
static void __thiscall b241_given(U self, U given) {   // one of them another from here on, or not
    h6_note<0x5e2b20>(self, given);
    if (dev_next() % 3 == 0) return;
    const U *const its = B241_LISTS[dev_next() % 6];
    U &many = ic_self(its[0] + 4);
    if (dev_next() % 5 == 0) { if (many) many--; return; }
    if (!many) return;
    const U at = ic_self(its[0]) + dev_next() % many * its[1] + 4 + dev_next() % (its[1] / 4 - 1) * 4;
    *(U *)(uintptr_t)at ^= 0x80001;
}
static void b241_lists(Rng &r) {
    b233_begin(r, 9), rpv_global(0x12f537c) = 1, rpv_global(0x1341d48) = aspen_or_none(r, B235_E);
    U *const a = arena<U>(0x60);
    for (U k = 1; k < 6; k++) a[k] = ic_p(0x100 + k);
    for (U k = 0; k < 8; k++) *arena<uint8_t>(0x100 + k) = 0;
    a[6] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 6; k++) {
        const U *const its = B241_LISTS[k], at = B235_A + k * 0x200;
        ic_self(its[0]) = ic_p(at), ic_self(its[0] + 4) = (U)r.range(0, 3);
        for (U n = 0; n < 3; n++) {
            U *const one = arena<U>(at + n * its[1]);
            for (U w = 1; w < its[1] / 4; w++) one[w] = (U)r.range(0, 1) ? 0x40000000 + (U)r.range(0, 9) : 0x3f800000;
            one[0] = its[2];
            if (its[3]) one[3] = its[3];
            if (k == 5) one[10] = (U)r.range(-1, 2);
        }
    }
    ic_self(0xe8) = (U)r.range(0, 3);
    U *const held = (U *)re_alloc(4 + 0x1c * 3);
    held[0] = 3, ic_self(0xfc) = r.range(0, 4) ? (U)(uintptr_t)(held + 1) : 0, ic_self(0x100) = ic_self(0xfc) ? (U)r.range(0, 3) : 0;
    for (U k = 0; k < 2; k++) {
        const U at = B235_B + k * 0x100;
        ic_self(0xec + k * 8) = ic_p(at), ic_self(0xf0 + k * 8) = (U)r.range(0, 3);
        for (U n = 0; n < 3; n++) rsr_ref(r, at + n * 0x1c + 4, ic_p(B235_C + n * 0x100), 1, B235_D + (k * 3 + n) * 0x40), rpq_table(B235_D + (k * 3 + n) * 0x40 + 0x10, B235_T, {{4, (void *)rsr_class}});
    }
}
// a stretch pulled over the land
static U __thiscall b241_under(U self, U event, uint8_t *x, uint8_t *z, U a, U b, U c, U d) { h6_note<0xa91e70>(self, event, a, b, c, d), *x = (uint8_t)(dev_next() % 6), *z = (uint8_t)(dev_next() % 6); return (dev_next() & ~0xffu) | (dev_next() % 9 != 0); }
static void __thiscall b241_put(U self, U a, U b, U c, U x0, U z0, U x1, U z1, U one, U flag, U flag2, U flag3, const U *place) {
    h6_note<0xac2750>(self, a, b, c, x0, z0, x1, z1, one, flag & 0xff, flag2 & 0xff, flag3 & 0xff);
    for (U k = 0; k < 3; k++) dev_note(0xac2750, place[k]);
}
static void __thiscall b241_seen(U self, const U *span, U a, U b) { h6_note<0x8dee80>(self, a, b); for (U k = 0; k < 6; k++) dev_note(0x8dee80, span[k]); }
static void __thiscall b241_cell(U self, U *to, U a) { h6_note<7004631>(self, a); for (U k = 0; k < 3; k++) to[k] = dev_next(); }
static void b241_stretch(Rng &r) {
    b233_begin(r, 1), ic_self(0x218) = ic_p(B235_A), rpq_table(B235_A + 0x10, B235_T, {{4, (void *)b241_cell}}), ic_self(0x140) = (U)(r.range(0, 9) ? r.range(1, 5) : r.range(-1, 7)), ic_self(0x214) = aspen_or_none(r, B235_B), *arena<U>(0x60) = ic_p(0x100), ic_self(0x198) = ic_p(B235_E);
    *arena<float>(0x104) = (float)r.range(-9, 9) / 4, *arena<float>(IC_SELF + 0x154) = (float)r.range(-4, 4) / 2, *arena<float>(IC_SELF + 0x158) = (float)r.range(1, 4) / 2, *(float *)&rpv_global(0x1106d08) = (float)r.range(1, 3) / 2;
    for (U k = 0; k < 4; k++) *arena<uint8_t>(IC_SELF + 0x15c + k) = (uint8_t)r.range(0, 5);
    if (r.range(0, 3) == 0) *arena<uint16_t>(IC_SELF + 0x15e) = *arena<uint16_t>(IC_SELF + 0x15c);
    *arena<uint8_t>(IC_SELF + 0x21c) = (uint8_t)(r.range(0, 5) == 0), rpv_global(0x13cdf88) = (U)r.range(10, 20), rpv_global(0x10f2500) = (U)r.range(0, 9), rpv_global(0x10f24fc) = r.next(), rpv_global(0x1313c64) = r.next(), rpv_global(0x13cdfe4) = r.next();
    *arena<U>(B235_C + 0x124) = (U)r.range(-2, 2), *arena<uint8_t>(IC_SELF + 0x210) = (uint8_t)(r.range(0, 9) ? (rpv_global(0x1313c64) & 8) != 0 : r.range(0, 1));
}
// the displays one after another
static U b241_display(U k) { return ic_p(B235_A + k * 0x100); }
static void __thiscall b241_finder(U self, U *finder) { h6_note<0x87f320>(self, finder[0], finder[1], finder[2], finder[3], finder[4]), finder[3] = finder[2] < *arena<U>(0x80) ? b241_display(finder[2] % 4) : 0; }
static U __fastcall b241_can(U info, U **why) { dev_note(0x8410f0, info), nb_note(0x8410f0, *why); return (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static U *__fastcall b241_name(U *to, U info) { dev_note(0xbdb590, info), *to = (U)(uintptr_t)re_text(re_one_of(RE_WORDS)); return to; }
static void __thiscall b241_loud(U self, U thing, U scene, U part, U sound, U *a, U *b) { h6_note<0x83ff70>(self, thing, scene, part, sound), *a = dev_next(), *b = dev_next(); }
static void __fastcall b241_option(U which, U, U to) { dev_note(0x4796f0, which), dev_note(0x4796f0, to); }
static void b241_shown(Rng &r) {
    b233_begin(r, 1), b235_land(r), nt_handles(), *arena<float>(0x60) = r.real(0, 2), *arena<U>(0x80) = (U)r.range(0, 4);
    rpv_global(0x1310f90) = 1, rpv_global(0x130b5c8) = 2, rpv_global(0x12f83f0) = r.next();
    ic_self(0xd0) = (U)(r.range(0, 9) ? r.range(1, 3) : r.range(-1, 4)), *arena<uint8_t>(IC_SELF + 0xd4) = (uint8_t)(r.range(0, 2) == 0), *arena<float>(IC_SELF + 0xd8) = r.real(-1, 2), ic_self(0xdc) = (U)r.range(0, 4);
    ic_self(0x118) = (U)r.range(-1, 3), ic_self(0x124) = aspen_or_none(r, B235_C + 0x800), *arena<float>(B235_C + 0x800 + 0x26c) = r.real(0, 9);
    for (U k = 0; k < 2; k++) {   // what is shown and what was made for it
        const U ref = IC_SELF + 0xe0 + k * 0x18, block = 0x200 + k * 0x40, part = k ? (r.range(0, 2) ? ic_p(B235_C) : 0) : r.range(0, 4) ? b241_display((U)r.range(0, 3)) : 0;
        rsr_ref(r, ref + 4, part, k + 1, block), rpq_table(block + 0x10, B235_T, {{4, (void *)rsr_class}});
        rpq_table(ref, B235_T + 0x40, {AUV(0, 7004632, AuAny, AuW)});
        const U next = 0x300 + k * 0x20, before = 0x310 + k * 0x20;
        *arena<U>(ref + 8) = ic_p(next), *arena<U>(ref + 0xc) = ic_p(before), *arena<U>(next + 4) = ic_p(ref + 8), *arena<U>(before) = ic_p(ref + 8);
    }
    for (U k = 0; k < 3; k++) ic_self(0x10c + k * 4) = (U)r.range(0, k == 1 ? 1 : 2);
    rpq_table(B235_C, B235_T + 0x80, {AUV(0, 7004633, AuAny, AuW, AuW)}), *arena<U>(B235_C + 0x84) = ic_p(B235_C + 0x100), *arena<U>(B235_C + 0x10c) = ic_p(B235_B + 0x400 + (U)r.range(0, 2) * 0x40);
    for (U k = 0; k < 4; k++) {
        const U info = B235_B + k * 0x100;
        *arena<U>(B235_A + k * 0x100 + 0xcc) = ic_p(info), *arena<U>(info + 0x10) = (U)r.range(-4, 9), *arena<U>(info + 0x14) = (U)r.range(-4, 9), *arena<U>(info + 0x48) = (U)r.range(0, 3), *arena<U>(info + 0x50) = (U)r.range(1, 3), *arena<U>(info + 0x54) = ic_p(info + 0x80);
        for (U n = 0; n < 3; n++) *arena<U>(info + 0x80 + n * 4) = ic_p(B235_B + 0x400 + (U)r.range(0, 2) * 0x40);
    }
    for (U k = 0; k < 3; k++) {
        const U scene = B235_B + 0x400 + k * 0x40;
        *arena<U>(scene + 0x14) = (U)r.range(1, 2), *arena<U>(scene + 0x18) = ic_p(scene + 0x20);
        for (U n = 0; n < 3; n++) *arena<U>(scene + 0x20 + n * 4) = ic_p(B235_D + (U)r.range(0, 3) * 0x80);
    }
    for (U k = 0; k < 4; k++) {
        const U part = B235_D + k * 0x80;
        *arena<U>(part) = (U)r.range(2, 3), *arena<U>(part + 0x3c) = (U)r.range(1, 3), *arena<U>(part + 0x44) = ic_p(part + 0x50);
        for (U n = 0; n < 4; n++) *arena<U>(part + 0x50 + n * 4) = ic_p(part + 0x60), *arena<U>(part + 0x60) = ic_p(part + 0x64), *arena<float>(part + 0x6c) = r.real(0, 9);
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
            {0xc3f330, b241_archive, b233_alone, {B241_TEXTS, AU(c3e840, AuYes, AuW, AuW), AU(c50b70, AuAny, AuW, AuW), AU(c51360, AuUpTo<9>, AuW), {0xc53340, (void *)b241_read}, AU(c569b0, AuAny, AuW), {0xc3eee0, (void *)b241_text}, AU(c3b8e0, AuAny, AuW, AuW), {0xddcf99, (void *)b241_each}, {0xbcfef0, (void *)b241_widened}, {0xc2fed0, (void *)b241_kind}, {0xc3c100, (void *)b241_number}, {0xbd0490, (void *)re_empty}, {0xc34850, (void *)b241_warned}}, {0x13d0df0, 0x10f3058}, 40000},
            {0x5e92a0, b241_lists, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]), 0u; }, {B235_TEXTS, {0x5d4350, (void *)b241_first}, {0x5d71c0, (void *)b241_sixth}, AU(9fe5a0, AuFirst, AuW, AuW), AU(9fe2a0, AuAny, AuW, AuW), AU(5e8260, AuAny, AuW), {0x5e2b20, (void *)b241_given}, AU(5dfe40, AuAny, AuW), AU(5dee90, AuAny, AuW), AU(5df360, AuAny, AuW), AU(5deb00, AuAny, AuW), AU(5defd0, AuAny, AuW), AU(5aaa50, AuAny, AuW), {0xddcf39, (void *)&h6sv<0xddcf39, U, U, U, U>}, AU(5df4a0, AuAny, AuW), AU(569f10, AuAny, AuW)}, {0x1341d48, 0x12f537c}, 60000},
            {0xa92e40, b241_stretch, b233_one, {AU(abd1c0, AuMaybe<B235_C>, AuW, AuW, AuW), AU(abaef0, AuAny, AuW), AU(aaf4e0, AuAny, AuW), AU(aaf680, AuAny, AuW), AU(ab51b0, AuAny, AuW), AU(abb3c0, AuAny, AuW, AuW, AuW), AU(a9f090, AuMaybe<B235_F>, AuW, AuW), AU(abf250, AuAny, AuW, AuW, AuW, AuW, AuW), AU(abd910, AuAny, AuW, AuW, AuW, AuW, AuW), AU(abd620, AuAny, AuW, AuW, AuW, AuW, AuW), AU(abff60, AuAny, AuW, AuW, AuW, AuW, AuW), AU(ac0a50, AuAny, AuW, AuB, AuW, AuW, AuW, AuW), {0xa91e70, (void *)b241_under}, {0xac2750, (void *)b241_put}, {0x8dee80, (void *)b241_seen}, AUC(436100, AuAt<B235_D>), AU(6c2e80, AuAny, AuW, AuW)}, {0x13cdf88, 0x10f2500, 0x10f24fc, 0x1313c64, 0x13cdfe4, 0x1106d08}, 150000},
            {0x842870, b241_shown, [](void *fn) { return ((void(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)), 0u; }, {B241_TEXTS, B235_LAND, AUC(8839b0, AuAt<B235_E>), {0x87f320, (void *)b241_finder}, AU(8427c0, AuYes, AuW, AuW), AU(8826f0, AuAny, AuW, AuB), {0x8410f0, (void *)b241_can}, {0xbdb590, (void *)b241_name}, {0xbd0490, (void *)re_empty}, {0xbcf850, (void *)nb_text_from}, AU(880f60, AuAny, AuW), {0x805700, (void *)nt_handle}, AU(8055c0, AuAny, AuW, AuW), AU(840d90, AuMaybe<B235_C>, AuW, AuW, AuW, AuW, AuW), AU(827990, AuAny, AuW, AuB), AU(82ed70, AuAny, AuW, AuW, AuW), AU(8335e0, AuAny, AuW, AuW), AU(8424d0, AuAny, AuW, AuW), AU(626b90, AuAny, AuW, AuW), {0x4796f0, (void *)b241_option}, {0x83ff70, (void *)b241_loud}, AU(8417f0, AuFirst, AuW, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW), AU(6b0990, AuAny, AuW), AU(869890, AuAny, AuW, AuW, AuW)}, {0x1310f90, 0x130b5c8, 0x12f83f0, 0x1311650}, 150000},
        });
    }
#endif
