// What is held over the park, the map's tabs, numbers by their groups, a shape's passes, the paths looked over (forever/src/rewrite/repeats_zzzzzzz.cpp).
#if EQUIV_PART == 1
// held over the park
static U __thiscall yarrow_seen(U self, U x, U y, float *from, float *way) { h6_note<0xcd79c0>(self, x, y); for (U k = 0; k < 3; k++) from[k] = rpx_float(), way[k] = rpx_float(); return dev_next(); }
static U __thiscall yarrow_met(U self, const U *from, const U *way, float *distance, float *place, uint8_t *x, uint8_t *z, uint8_t *side, U none) { h6_note<0x8c5360>(self, none); for (U k = 0; k < 3; k++) dev_note(0x8c5360, from[k]), dev_note(0x8c5360, way[k]), place[k] = rpx_float(); return *x = (uint8_t)dev_next(), *z = (uint8_t)dev_next(), *side = (uint8_t)(dev_next() % 5 ? 0xff : dev_next()), *distance = rpx_float(), (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static U __thiscall yarrow_wet(U self, const U *from, const U *way, float *distance) { h6_note<0x944250>(self); for (U k = 0; k < 3; k++) dev_note(0x944250, from[k]), dev_note(0x944250, way[k]); return *distance = rpx_float() + 60, dev_next() % 3 ? 0 : dev_next() | 1; }
static U __thiscall yarrow_waters(U *self, U a, U b, U c) { h6_note<0x947720>((U)(uintptr_t)self, a, b, c), rpv_global(0x133a270) = (U)(uintptr_t)self; return dev_next(); }
static U __thiscall yarrow_square(U self, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)(dev_next() % 7), *row = (uint8_t)(dev_next() % 7), dev_next(); }
static U __thiscall yarrow_standing(U *self, U x, U z, U y, U top) { return dev_note(0x7b03e0, x), dev_note(0x7b03e0, z), dev_note(0x7b03e0, y), dev_note(0x7b03e0, top), self[0] = dev_next(), ((uint8_t *)self)[0x3c] = 0, (U)(uintptr_t)self; }
static U __thiscall yarrow_over(U self, const U *from, const U *to, U *its) { h6_note<0x48c5d0>(self, its[0]); for (U k = 0; k < 3; k++) dev_note(0x48c5d0, from[k]), dev_note(0x48c5d0, to[k]); return ((uint8_t *)its)[0x3c] = dev_next() % 5 == 0, dev_next(); }
static U __thiscall yarrow_guests(U *self, U how) { return dev_note(0x93d080, how), self[0] = dev_next(), ((uint8_t *)self)[0x108] = 0, dev_next(); }
static U __thiscall yarrow_guest(U self, const U *from, const U *to, U *its) { h6_note<0xb75880>(self, its[0]); for (U k = 0; k < 3; k++) dev_note(0xb75880, from[k]), dev_note(0xb75880, to[k]); return ((uint8_t *)its)[0x108] = dev_next() % 4 == 0, dev_next(); }
static void yarrow_page(Rng &r) { rpv_global(0x12f83f0) = ic_p(0x14900); for (U k = 0; k < 4; k++) *arena<float>(0x1497c + k * 4) = k < 2 ? r.real(-9, 9) : r.real(100, 900); }
static void yarrow_held(Rng &r, U holder, U kind) {
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = ic_p(0x14800), *arena<float>(0x14800) = r.real(0, 900), *arena<float>(0x14804) = r.real(0, 900), rpv_global(kind) = 1, rsr_ref(r, holder, r.range(0, 5) ? ic_p(0x14000) : 0, 1, AU_D), yarrow_page(r);
    rpv_global(0x13429a8) = aspen_or_none(r, 0x14600), *arena<U>(0x14648) = aspen_or_none(r, 0x14700), rpv_global(0x12f4634) = aspen_or_none(r, 0x14b80), rpv_global(0x133a270) = aspen_or_none(r, 0x14bc0), betony_grid(r, 6), *arena<U>(0x14c24) = ic_p(0x15000);
    for (U k = 0; k < 81; k++) *arena<uint8_t>(0x15012 + k * 0x18) |= r.range(0, 6) ? 2 : 0, *arena<U>(0x16000 + k * 0x18) = r.range(0, 6) ? r.next() : ~0u;
    *arena<U>(0x15f64) = (U)r.range(6, 8), *arena<U>(0x15f68) = (U)r.range(6, 8), *arena<U>(0x15f6c) = ic_p(0x16000);
}
static void yarrow_thing(Rng &r) { yarrow_held(r, IC_SELF + 0x144, 0x13ceabc); }
static void yarrow_animal(Rng &r) {
    yarrow_held(r, IC_SELF + 0x138, 0x13ce968), ic_self(0x130) = r.range(0, 5) ? ic_p(0x14400) : 0, rpv_global(0x12f468c) = aspen_or_none(r, 0x14b40), rpv_global(0x13ceee8) = r.next();
    for (U k = 0; k < 2; k++) *arena<float>(0x14c0c + k * 4) = r.real(-3, 1), *arena<float>(0x14c14 + k * 4) = r.real(2, 4), *arena<float>(0x144f0 + k * 8) = r.real(0, 18), *(float *)(uintptr_t)(0x13d29c0 + k * 8) = r.real(-3, 18);
}
#define YARROW_HELD {0x944250, (void *)yarrow_wet}, {0x947720, (void *)yarrow_waters}, {0xcd79c0, (void *)yarrow_seen}, {0x8c5360, (void *)yarrow_met}, {0x8bcc90, (void *)yarrow_square}, {0x7b03e0, (void *)yarrow_standing}, {0x48c5d0, (void *)yarrow_over}, {0x4882d0, (void *)&re_struct_gone<0x4882d0>}, AUC(491140, AuAt<0x15f00>), AU(48a400, AuFirst, AuW), AUC(a63450, AuAt<0x14600>), BETONY_LAND
// the map's tabs: a window larger than the tests' own room
static U yarrow_large[0x10100];
template <U AT> static float *__thiscall yarrow_size(U self, float *to) { return h6_note<AT>(self), to[0] = rpx_float(), to[1] = rpx_float(), to; }
static U yarrow_tab(void *fn) {
    memcpy(yarrow_large, arena<void>(IC_SELF), 0x400), yarrow_large[0x10060] = yarrow_large[0x10061] = 7;
    ((void(__thiscall *)(void *, U))fn)(yarrow_large, *arena<U>(0x60));
    return yarrow_large[0x10060] * 3 + yarrow_large[0x10061];
}
static void yarrow_tabs(Rng &r) {
    strewn_args(r, 1), betony_grid(r, 0);
    for (U k = 0; k < 8; k++) ic_self(0x15c + k * 4) = ic_p(0x15000 + k * 0x200), rpq_table(0x15000 + k * 0x200, swift_table(0), {{0xf4, (void *)&yarrow_size<7003890>}}), au_floats(r, 0x1507c + k * 0x200, 0x1508c + k * 0x200, 90);
    *arena<U>(0x15000 + 7 * 0x200 + 0x114) = wordy_any(), *arena<U>(0x60) = r.range(0, 7) ? ic_self(0x16c + (U)r.range(0, 2) * 4) : r.next();
    if (!r.range(0, 9)) ic_self(0x170) = ic_self(0x16c);
}
// numbers by their groups
static int __cdecl yarrow_compared(const char *one, const char *other) { return ra_letters(0xde22df, one), ra_letters(0xde22df, other), strcmp(one, other); }
static void yarrow_numbers(Rng &r) {
    static const char *const WORDS[] = {"Cars", "Guests", "A", "Park", "ShowDebug_Speed", "ShowDebug_Height"};
    strewn_args(r, 0), rpv_global(0x1305d54) = ic_p(0x15000), rpv_global(0x1305d58) = (U)r.range(0, 6), rpv_global(0x1103b9c) = r.range(0, 1) ? r.next() : 0, ic_self(0xe0) = ic_p(0x15400);
    for (U k = 0; k < 6; k++) strcpy(arena<char>(0x15100 + k * 0x20), WORDS[k]), *arena<U>(0x15000 + k * 4) = ic_p(0x15200 + k * 0x40), *arena<U>(0x15204 + k * 0x40) = ic_p(0x15100 + (U)r.range(0, 3) * 0x20), *arena<U>(0x15208 + k * 0x40) = ic_p(0x15180 + (U)r.range(0, 1) * 0x20), *arena<uint8_t>(0x1523d + k * 0x40) = (uint8_t)(r.range(0, 1) ? r.range(1, 255) : 0);
    au_floats(r, 0x1547c, 0x1548c, 90), au_floats(r, IC_SELF + 0x7c, IC_SELF + 0x8c, 900);
    for (U k = 0; k < 4; k++) rpq_table(0x14000 + k * 0x400, swift_table(1), {{0x20, (void *)&yarrow_size<7003891>}}), au_floats(r, 0x1407c + k * 0x400, 0x1408c + k * 0x400, 90);
}
// a shape's passes
template <U AT, class... A> static U __stdcall yarrow_card(U card, au_u<A>... a) { return dev_note(AT, card), (A::template in<AT>(a), ...), dev_next(); }
static U __thiscall yarrow_passed(U self, U *to, U effect) { return h6_note<0xbdcf60>(self, (U)(uintptr_t)to, effect), to[0x1a40 / 4] = ic_p(0x15000 + dev_next() % 3 * 0x200), dev_next(); }
static U __fastcall yarrow_model(U *shape) { return dev_note(0xbe9040, (U)(uintptr_t)shape), shape[0x10] = dev_next() % 3, dev_next(); }
static U *__thiscall yarrow_tint(U *to, U colour) { dev_note(0x435a40, colour); for (U k = 0; k < 4; k++) to[k] = dev_next(); return to; }
static void yarrow_passes(Rng &r) {
    strewn_args(r, 4), rc_noise(r, IC_SELF, IC_SELF + 0x2600), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14200), arena<U>(0x60)[2] = ic_p(0x14100), arena<U>(0x60)[3] = ic_p(0x14300), rpv_global(0x10f2f00) = (U)r.range(0, 1);
    *arena<U>(0x14040) = (U)r.range(0, 2), au_floats(r, 0x14150, 0x14190, 9), *arena<float>(0x141b8) = r.real(1, 90), *arena<float>(0x141c8) = r.real(1, 90);
    if (!r.range(0, 3)) *arena<U>(0x14158) = *arena<U>(0x14178) = 0;
    *arena<float>(0x14204) = r.range(0, 1) ? 1 : r.real(0, 2), *arena<U>(0x14214) = r.next(), *arena<float>(0x1423c) = r.real(-1, 2), au_floats(r, 0x14300, 0x14340, 3);
    *arena<U>(IC_SELF + 0x24c) = ic_p(0x14400), rpq_table(0x14400, swift_table(0), {{0xe4, (void *)&yarrow_card<7003892, AuW, AuW>}, {0x178, (void *)&yarrow_card<7003893, AuW, AuIn<4>, AuW>}, {0x1ac, (void *)&yarrow_card<7003894, AuW>}, {0x1b4, (void *)&yarrow_card<7003895, AuW, AuIn<4>, AuW>}});
    *arena<U>(IC_SELF + 0x4ec) = ic_p(0x14480), *arena<U>(0x1448c) = ic_p(0x144a0), *arena<U>(0x144a0) = ic_p(0x144c0), *arena<uint16_t>(0x144a4) = (uint16_t)r.range(0, 3), apt_byte(r, IC_SELF + 0x4e8, 1), apt_byte(r, IC_SELF + 0x2088, 1);
    const auto some = [&r](U at, int most) { *arena<U>(at) = (U)r.range(0, most); };
    some(IC_SELF + 0x404, 1), some(IC_SELF + 0x424, 1), some(IC_SELF + 0x6a0, 1), some(IC_SELF + 0x1a00, 1), some(IC_SELF + 0x208c, 2), some(IC_SELF + 0x2080, 0x40), some(IC_SELF + 0x2084, 0x40), some(IC_SELF + 0x2494, 2), *arena<U>(IC_SELF + 0x248c) = ic_p(0x14600);
    for (U k = 0; k < 8; k++) some(0x14600 + k * 4, 2);
    *arena<U>(IC_SELF + 0x1a40) = ic_p(0x15000 + (U)r.range(0, 2) * 0x200), *arena<U>(IC_SELF + 0x1a44) = ic_p(0x15000 + (U)r.range(0, 2) * 0x200);
    for (U k = 0; k < 3; k++) {
        const U at = 0x15000 + k * 0x200;
        *arena<U>(at + 0x14) = ic_p(0x15800), some(at + 0x18, 7), apt_byte(r, at + 0x1e, 1), some(at + 0x58, 5), *arena<U>(at + 0x5c) = *arena<U>(at + 0x58) + (U)r.range(-1, 4), some(at + 0x174, 1), *arena<U>(at + 0x170) = r.next();
        for (U i = 0x70; i < 0xa0; i += 4) *arena<float>(at + i) = r.real(0, 2);
    }
    if (r.range(0, 1)) *arena<U>(IC_SELF + 0x420) = *arena<U>(0x15170) & *arena<U>(0x14214);
    rpq_table(0x15800, swift_table(1), {{0x14, (void *)&yarrow_card<7003896>}});
}
// the paths looked over
__attribute__((naked)) static void yarrow_power() { __asm__ volatile("fdivrp\n\tret"); }   // (in place of the library's)
static U *__fastcall yarrow_people(U *its) { return dev_note(0xb98cd0, 1), its[0] = dev_next(), its[0x10c] = its[0x10d] = 0, its; }
static U __thiscall yarrow_there(U self, U x, U z, U *its) { return h6_note<0x48c620>(self, x, z, its[0]), its[0x10c] = dev_next() % 9, its[0x10d] = dev_next() % 9, dev_next(); }
static U __thiscall yarrow_level(U self, U x, U z, float *level, uint8_t *is) { return h6_note<0x93dbf0>(self, x, z), *level = rpx_float(), *is = (uint8_t)dev_next(), dev_next() % 3; }
static U *__fastcall yarrow_kinds(U *all) { return dev_note(0x6c3be0, 1), all[0] = dev_next(), all[2] = dev_next() % 5, all[1] = all[2] || dev_next() % 2 ? ic_p(0x17000) : 0, all; }
static U *__thiscall yarrow_counted(U *its, U many) { return dev_note(0xb9e690, many), its[0] = dev_next(), its[1] = ic_p(0x17100), its[3] = ic_p(0x17140), its[5] = ic_p(0x17180), its[7] = ic_p(0x171c0), its; }
static void yarrow_paths(Rng &r) {
    strewn_args(r, 2), nt_handles(), arena<U>(0x60)[0] = (U)r.range(0, 9), arena<U>(0x60)[1] = (U)r.range(-1, 5), betony_grid(r, 4), *arena<U>(0x14c24) = ic_p(0x15800), rpv_global(0x12f4634) = aspen_or_none(r, 0x14b80), rpv_global(0x133a270) = aspen_or_none(r, 0x14bc0);
    for (U k = 0x13d0598; k <= 0x13d05c4; k += 4) rpv_global(k) = r.next();
    rpv_global(0x13d0598) = (U)r.range(0, 1), rpv_global(0x13ceee8) = r.next(), rpv_global(0x13d05fc) = 1, rpv_global(0x1339fb4) = ic_p(0x16000), *arena<U>(0x16038) = ic_p(0x16100);
    const int across = r.range(1, 3), along = r.range(1, 3);
    ic_self(0x64) = (U)across, ic_self(0x68) = (U)along, ic_self(0x6c) = ic_p(0x15000), ic_self(0x74) = ic_p(0x14000), ic_self(0x78) = (U)r.range(0, 4);
    const bool is_start = !r.range(0, 2);
    ic_self(0xa4) = is_start ? ~0u : (U)r.range(0, across - 1), ic_self(0xa8) = is_start ? ~0u : (U)(along - 1 - r.range(0, 1) * r.range(0, along - 1));
    for (U k = 0; k < 4; k++) {
        static const U BLOCKS[] = {AU_A, AU_B, AU_C, AU_D};
        const U at = 0x14000 + k * 0xb8;
        apt_byte(r, at, 3), apt_byte(r, at + 0x7c, 3), rsr_ref(r, at + 8, ic_p(0x14f00 + k * 0x10), 1, BLOCKS[k]), *arena<U>(at + 0x54) = r.range(0, 2) ? ic_p(0x17200) : 0;
        for (U i = 0x80; i < 0xb0; i += 4) if (i == 0x88 || i == 0x8c || i == 0x90 || i == 0x94 || i >= 0xa4) *arena<U>(at + i) = (U)r.range(0, 60); else *arena<float>(at + i) = r.real(0, 9);
        *arena<U>(0x16108 + k * 0x1c) = ic_p(0x16200 + k * 0x40), *arena<float>(0x16238 + k * 0x40) = r.real(-9, 9);
        *arena<float>(0x17100 + k * 4) = r.real(0, 9), *arena<float>(0x17140 + k * 4) = r.real(0, 1.5f), *arena<U>(0x17180 + k * 4) = (U)r.range(0, 3), *arena<U>(0x171c0 + k * 8) = ic_p(0x17300 + k * 0x20);
    }
    for (U k = 0; k < 9; k++) *arena<U>(0x15000 + k * 0x18) = ic_self(0x78) ? (U)r.range(-1, (int)ic_self(0x78) - 1) : ~0u, *arena<U>(0x15004 + k * 0x18) = (U)r.range(0, 3);
    for (U k = 0; k < 36; k++) au_floats(r, 0x15800 + k * 0x18, 0x15810 + k * 0x18, 9), *arena<uint8_t>(0x15810 + k * 0x18) = (uint8_t)r.range(0, 3);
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
            {0xb5a1e0, yarrow_thing, given, {all_there, known, YARROW_HELD}, {0x13ceabc, 0x12f83f0, 0x13429a8, 0x12f4634, 0x133a270, 0x1311650}, 60000},
            {0xb51ad0, yarrow_animal, given, {all_there, known, YARROW_HELD, AUC(494470, AuAt<0x14b40>), AU(494d40, AuYes, AuW, AuW, AuW, AuW, AuW), AU(b49e90, AuYes, AuW), {0x93d080, (void *)yarrow_guests}, {0xb75880, (void *)yarrow_guest}}, {0x13ce968, 0x12f83f0, 0x13429a8, 0x12f4634, 0x133a270, 0x1311650, 0x12f468c, 0x13ceee8, 0x13d29c0, 0x13d29c8}, 100000},
            {0x6b42a0, yarrow_tabs, yarrow_tab, wordy_texts({all_there, known, called, ref_gone, BETONY_LAND, AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6b8860, AuAny, AuW, AuW, AuW, AuW, AuW), AU(6b8580, AuAny, AuW), AU(6b5770, AuAny, AuW), AU(642740, AuAny, AuW)}), {0x1311650}, 40000},
            {0x6084f0, yarrow_numbers, nothing, {all_there, {0x4040f0, (void *)moss_style}, ref_gone, {0xde22df, (void *)yarrow_compared}, AU(6af540, AuAny, AuW), {0x6ab4e0, (void *)&camellia_window<0x6ab4e0, U, U, U, U>}, {0x6ab2a0, (void *)&camellia_window<0x6ab2a0, U, U, U>}, AU(6b0230, AuAny, AuW, AuW, AuW), AU(6ad0b0, AuAny, AuW, AuW), AU(4d7e70, AuAny, AuW, AuW), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(607e70, AuAny, AuW, AuW, AuW, AuW), AUC(bce000, AuAny, AuW), AU(be7450, AuAny, AuW, AuIn<4>), AU(6a3e90, AuAny, AuW)}, {0x1305d54, 0x1305d58, 0x1103b9c}, 60000},
            {0xc8ba70, yarrow_passes, given_four, {AU(be90c0, AuYes, AuW, AuW), {0xbe9040, (void *)yarrow_model}, {0xbdcf60, (void *)yarrow_passed}, AU(c8abc0, AuYes, AuW, AuW, AuW, AuW), {0x435a40, (void *)yarrow_tint}, AU(be8db0, AuAny, AuW, AuW)}, {0x10f2f00}, 100000},
            {0xb9e920, yarrow_paths, given_two, {all_there, known, time, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), BETONY_LAND, AU(48a400, AuFirst, AuW), {0x947720, (void *)yarrow_waters}, {0xb98cd0, (void *)yarrow_people}, {0x4882d0, (void *)&re_struct_gone<0x4882d0>}, {0x48c620, (void *)yarrow_there}, {0x93dbf0, (void *)yarrow_level}, {0xb9e690, (void *)yarrow_counted}, {0xb9e820, (void *)&re_struct_gone<0xb9e820>}, AU(b6c2e0, AuAny, AuW, AuX), {0xddd040, (void *)yarrow_power}, AU(b99440, AuAny, AuW, AuW), {0x6c3be0, (void *)yarrow_kinds}, AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)re_alloc}}, {0x12f0058, 0x12f4634, 0x133a270, 0x1311650, 0x13ceee8, 0x13d05fc, 0x1339fb4, 0x13d0278, 0x13d027c, 0x13d0280, 0x13d0284, 0x13d0598, 0x13d05a0, 0x13d05a4, 0x13d05c0, 0x13d05c4}, 100000},
        });
    }
#endif
