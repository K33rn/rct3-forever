// Twenty-two larger functions: things that end with all they have, windows and pages begun, pieces for squares, buffers for the card, names, flames, a search, a track copied (forever/src/rewrite/repeats_zzzzzs.cpp).
#if EQUIV_PART == 1
static void teasel_deletes(U at, U table) { rpq_table(at, table, {AUV(0, 7003099, AuAny, AuW, AuW)}); }
static void teasel_halves(Rng &r) { strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(0, 260), arena<U>(0x60)[2] = (U)r.range(0, 260); }
// bursts
static void teasel_bursts(Rng &r) {
    strewn_args(r, 0), ic_self(0x158) = ic_p(0x14000), ic_self(0x168) = (U)r.range(-1, 4), ic_self(0x138) = ic_p(0x14040), ic_self(0x148) = (U)r.range(-1, 4), ic_self(0x178) = aspen_or_none(r, 0x14200), *arena<U>(0x14204) = (U)r.range(1, 3), ic_self(0x118) = aspen_or_none(r, 0x14310), ic_self(0x11c) = aspen_id(r);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = aspen_or_none(r, 0x14100 + k * 0x10), teasel_deletes(0x14100 + k * 0x10, swift_table(0)), *arena<U>(0x14040 + k * 4) = aspen_or_none(r, 0x14400 + k * 0x40);
    teasel_deletes(0x14200, swift_table(0));
}
// a stall
static U *__thiscall teasel_person(U self, U *ref, U which) {
    h6_note<0x664810>(self, which);
    U *const with = (U *)(uintptr_t)ic_p(0x1c000 + dev_next() % 3 * 0x40);
    return feels_joined(ref, ic_p(0x1c000 + (dev_note(0x664811, with[3]), dev_next() % 3) * 0x40));
}
static void teasel_stall(Rng &r) {
    strewn_args(r, 1), nt_handles(), ic_self(0x1b4) = ic_p(0x14000), *arena<U>(0x1400c) = aspen_id(r), *arena<U>(0x1433c) = (U)r.range(-1, 4), rpv_global(0x13429a8) = aspen_or_none(r, 0x14100);
}
// a park's window
static void teasel_park(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13cdecc) = r.next(), sumac_nodes(0x14000, 0x14010, (U)r.range(0, 3), 0x14100, 0x10), rpv_global(0x10f21ac) = *arena<U>(0x14000);
    static const uint16_t OWN[] = {0xfc, 0xa8, 0x16c, 0x1c0, 0x220, 0x214, 0x218, 0x21c, 0x28, 0x24, 0x2c};
    U k = 0;
    for (const U at : OWN) ic_self(at) = aspen_or_none(r, 0x14200 + k * 0x10), teasel_deletes(0x14200 + k++ * 0x10, swift_table(0));
}
// a ride's page
static U __thiscall teasel_listed(U room, U a, U b, U c) { return h6_note<0x84cae0>(room, a, b, c), *(U *)(uintptr_t)(room + 0x40) = ic_p(swift_table(1)), room; }
static void teasel_page(Rng &r) {
    strewn_args(r, 5), arena<U>(0x60)[0] = r.range(0, 1), arena<U>(0x60)[1] = ic_p(0x14000), arena<U>(0x60)[2] = aspen_id(r), rpv_global(0x12f80f0) = ic_p(0x14100);
    rpq_table(0x14000, swift_table(0), {AUV(0xa8, 7003100, AuAny, AuW, AuW)}), rpq_table(0x14f00, swift_table(1), {AUV(0x80, 7003101, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)});
}
// a train
static void teasel_train(Rng &r) {
    strewn_args(r, 2), nt_handles(), thistle_maker(r, 0x133a248, 0), arena<U>(0x60)[1] = ic_p(0x14000), *arena<U>(0x14004) = ic_p(0x1c040), *arena<U>(0x1c04c) = r.range(0, 5) ? ic_p(0x15000) : 0, rpv_global(0x12f5608) = (U)r.range(0, 1), rpv_global(0x133a25c) = aspen_id(r);
    tarn_class<0x10e00>(r, 0x15000, swift_table(0), {}, 1, 2);
}
// supports
static void teasel_supports(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[1] = ic_p(0x14100), *arena<U>(0x14100) = ic_p(0x14140);
    if (r.range(0, 9)) rpq_table(IC_SELF, swift_table(0), {AUV(0x94, 7003102, AuAt<0x14000>, AuW), AUV(0x24, 7003103, AuAny, AuW)});
    else rpq_table(IC_SELF, swift_table(0), {AUV(0x94, 7003104, AuUpTo<1>, AuW)});
    *arena<U>(0x14018) = r.range(0, 9) ? r.next() | 0x400000 : r.next(), *arena<U>(0x140e4) = (U)(r.range(0, 9) ? r.range(2, 4) : r.range(0, 1)), *arena<U>(0x140f4) = (U)r.range(-1, 4), *arena<U>(0x140f8) = ic_p(0x14200);
}
// a person gone
static void teasel_person_gone(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1306afc) = (U)r.range(1, 2), ic_self(0x1c0) = ic_p(0x1c000), *arena<U>(0x1c00c) = r.range(0, 7) ? r.next() | 1 : 0, ic_self(0x190) = (U)r.range(0xb, 0x12), quick_link(0x1bc, 0), clover_ring(IC_SELF + 0x510, 0x14100), ic_self(0x51c) = aspen_or_none(r, 0x14200), teasel_deletes(0x14200, swift_table(0));
}
// a file's entry
static void teasel_entry(Rng &r) {
    strewn_args(r, 0), ic_self(4) = aspen_id(r), ic_self(0xe8) = aspen_or_none(r, 0x14000), ic_self(0xec) = aspen_or_none(r, 0x14200), ic_self(0x10) |= 0x20040, apt_set(IC_SELF + 0xb8, (uint8_t)r.range(0, 3)), ic_self(0xbc) = aspen_or_none(r, 0x14300), ic_self(0x38) = wordy_any(), ic_self(0x28) = aspen_or_none(r, 0x14400), teasel_deletes(0x14400, swift_table(0));
    *arena<U>(0x14028) = ic_p(0x14100), rpq_table(0x14100, swift_table(1), {AUV(8, 7003105, AuAny, AuW), AUV(4, 7003106, AuAny, AuW)}), clover_ring(0x1402c, 0x14180), rpq_table(0x14000, swift_table(2), {AUV(4, 7003107, AuAny, AuW, AuW)});
    rpv_global(0x13e6c3c) = (U)r.range(1, 3), rpv_global(0x13e6c98) = r.next(), rpv_global(0x13e6ca0) = (U)r.range(-1, 4), rpv_global(0x13e6ca4) = r.next(), rpv_global(0x10f32bc) = r.next();
}
// a gate
static void teasel_gate(Rng &r) {
    strewn_args(r, 2), apt_byte(r, IC_SELF + 0x190, 1), rpv_global(0x130b5c8) = 0, tarn_class<0x10e00>(r, 0x15000, swift_table(1), {}, 1, 0), *arena<U>(0x10e18) = 7, swift_ref(r, IC_SELF, 0xa8, ic_p(0x15000), 0, 0);
    rpq_table(IC_SELF + 0x40, swift_table(0), {AUV(0x94, 7003108, AuAny, AuW), AUV(0x1c, 7003109, AuAny, AuW, AuOutW<6>)});
}
// graphs
static void teasel_graphs(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = r.range(0, 9) ? ic_p(0x14600) : 0, rpv_global(0x13429a8) = aspen_or_none(r, 0x14000), *arena<U>(0x14048) = aspen_id(r), *arena<U>(0x14248) = aspen_id(r), ic_self(0x68) = ic_p(0x15000), ic_self(0x64) = (U)r.range(0, 4);
    rpq_table(IC_SELF + 0xc, swift_table(0), {AUV(0x14, 7003110, AuAny, AuW), AUV(0x20, 7003111, AuAny, AuW)}), rpq_table(IC_SELF + 4, swift_table(1), {AUV(0, 7003112, AuAny, AuW, AuIn<6>)});
    for (U at : {0x14040u, 0x14240u}) rpq_table(at, swift_table(2), {AUV(0, 7003113, AuAny, AuW, AuIn<6>)});
    for (U k = 0; k < 5; k++) *arena<U>(0x15000 + k * 0x14) = r.range(0, 1) ? aspen_id(r) : 0, *arena<U>(0x15004 + k * 0x14) = (U)r.range(-1, 1);
}
// buffers
static void teasel_buffers(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[2] = (U)r.range(0, 3), rpv_global(0x13d0db0) = ic_p(0x14000), *arena<U>(0x14010) = ic_p(0x14040), rpv_global(0x13d0db8) = ic_p(0x14100), rpv_global(0x13d3178) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    if (r.range(0, 3)) arena<U>(0x60)[3] &= ~0x80u;
    for (U k = 0; k < 4; k++) *arena<U>(0x14040 + k * 4) = ic_p(0x14060 + k * 0x10), *arena<uint16_t>(0x1406a + k * 0x10) = (uint16_t)r.range(0, 4);
}
// words
template <U AT> static U __thiscall teasel_text(U self, U **text) { return h6_note<AT>(self), nb_note(AT, *text), dev_next(); }
static void teasel_hint(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 3);
    U n = 0;
    for (U at : {0x12ff0e4u, 0x12fbe40u, 0x12fd570u}) rpv_global(at) = r.range(0, 3) ? ic_p(0x14100 + n * 0x20) : 0, *arena<U>(0x14100 + n * 0x20) = 'a' + n, n++;
}
static U __thiscall teasel_family_made(U room, U a, U b, U c) { return h6_note<0x742380>(room, a, b, c), *(U *)(uintptr_t)(room + 0x40) = wordy_any(), *(U *)(uintptr_t)(room + 0x2c) = dev_next(), room; }
static void teasel_family(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), *arena<U>(0x14000) = wordy_any(), rpv_global(0x13064a4) = ic_p(0x14010), rpv_global(0x10ef7ac) = r.next(), sumac_nodes(0x14014, 0x14100, (U)r.range(0, 3), 0x14200, 0x80);
    for (U k = 0; k < 3; k++) *arena<U>(0x14240 + k * 0x80) = r.range(0, 5) ? wordy_any() : *arena<U>(0x14000);
}
// places that burn
static void teasel_burning(Rng &r) {
    strewn_args(r, 0), nt_handles(), ic_self(0x64) = (U)r.range(-1, 3), ic_self(0x68) = (U)r.range(-1, 3), ic_self(0x6c) = r.range(0, 7) || (int)ic_self(0x64) > 0 ? ic_p(0x15004) : 0, ic_self(0x74) = r.range(0, 7) || (int)ic_self(0x64) > 0 ? ic_p(0x15404) : 0, ic_self(0x78) = (U)r.range(0, 3), quick_link(0xb0, 0), ic_self(0xb4) = ic_p(0x1c000);
    for (U k = 0; k < 9; k++) *arena<U>(0x15004 + k * 0x18) = (U)r.range(-1, 3);
    for (U k = 0; k < 3; k++) apt_byte(r, 0x15404 + k * 0xb8, 2);
}
// a thing shown
static void *__cdecl teasel_rooms(U size) { return size == 0x190 && dev_next() % 6 == 0 ? (dev_note(0xbcdfc1, size), nullptr) : re_alloc(size); }
static U __thiscall teasel_more(U *pool, U many) {
    h6_note<0x42e780>((U)(uintptr_t)pool, many), pool[3] = many, pool[1] = ic_p(0x16000);
    for (U k = 0; k < many; k++) *arena<U>(0x16000 + k * 4) = k * 5 % 16;
    return dev_next();
}
static void teasel_shown(Rng &r) {
    strewn_args(r, 7), arena<U>(0x60)[3] = ic_p(0x14000), *arena<U>(0x140cc) = ic_p(0x14100), *arena<U>(0x14154) = ic_p(0x14200), rpv_global(0x1103c0c) = ic_p(0x15000), rpv_global(0x1103c10) = ic_p(0x15800), rpv_global(0x1103c18) = (U)r.range(0, 5), rpv_global(0x1103c14) = r.range(0, 2) ? (U)r.range(0, (int)rpv_global(0x1103c18)) : rpv_global(0x1103c18);
    for (U k = 0; k < 3; k++) arena<U>(0x60)[4 + k] = aspen_or_none(r, 0x14300 + k * 0x10);
    for (U k = 0; k < 5; k++) *arena<U>(0x15800 + k * 4) = (U)r.range(0, 15);
}
// flames
static U __thiscall teasel_flames(U room, U a, U b, U c, U d) {
    h6_note<0x47cee0>(room, a, b, c, d);
    U *const its = (U *)(uintptr_t)room;
    return its[0x11] = wordy_any(), its[3] = ic_p(0x14200), its[6] = dev_next() % 3, its[4] = dev_next() % 2 << 8, room;
}
static void teasel_fire(Rng &r) { strewn_args(r, 2), ic_self(0x40) = r.range(0, 5) ? r.next() & ~1u : r.next(), ic_self(0x70) = r.range(0, 3) ? 0 : ic_p(0x14000), rpv_global(0x130172c) = r.next(), rpv_global(0x12fdda4) = r.next(); }
// a search
static void teasel_begun(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), rpv_global(0x1311650) = aspen_or_none(r, 0x15000), *arena<U>(0x15054) = ic_p(0x15100), *arena<U>(0x1502c) = r.next(); }
static U *__thiscall teasel_search(U *search, U thing, U how) {
    h6_note<0xb84e00>(thing, how);
    for (U k = 0; k < 14; k++) search[k] = dev_next();
    return search[9] = dev_next() % 2 ? ic_p(0x14100) : 0, search[11] = dev_next() % 3, search;
}
template <U AT, U GLOBAL> static U __thiscall teasel_only(U self, U a, U b, U c) { return h6_note<AT>(self, a, b, c), rpv_global(GLOBAL) = self; }
static U __thiscall teasel_said(U self, U which, FeelsOne who, FeelsOne other) { return h6_note<7003114>(self, which), nt_plain_gone(who.words), nt_plain_gone(other.words), dev_next(); }
static void teasel_near(Rng &r) { strewn_args(r, 0), nt_handles(), rpv_global(0x1306cd0) = aspen_id(r), rpv_global(0x1306c68) = aspen_id(r), rpq_table(0x14000, swift_table(0), {{0xe0, (void *)teasel_said}}); }
// a file's name
static void teasel_name(Rng &r) {
    strewn_args(r, 1);
    char letters[8] = "abcdefg";
    letters[r.range(0, 7)] = 0;
    U *const text = (U *)(uintptr_t)wordy_text(letters);
    static const uint16_t ODD[] = {'\\', '/', ':', '*', '?', '"', '<', '>', '|', 0x1f, 0xff, 0x20, 0xfe, 0x7f, 0};
    if (text[1] && r.range(0, 1)) ((uint16_t *)(uintptr_t)text[3])[(U)r.range(0, 6) % text[1]] = ODD[r.range(0, 14)];
    text[0] = (U)r.range(1, 3), arena<U>(0x60)[0] = (U)(uintptr_t)text;
}
// pages of textures
static U __thiscall teasel_sizes(U self, U *a, U *b, U *c, U *d, U *each) { return h6_note<0x498630>(self), *a = dev_next(), *b = dev_next(), *c = dev_next(), *d = dev_next(), *each = dev_next() % 70 + 1, dev_next(); }
static void teasel_textures(Rng &r) { strewn_args(r, 1), thistle_maker(r, 0x12f46ac, 0), rpv_global(0x10ec9e4) = r.next(); }
// a track
static U __thiscall teasel_takes(U self, U *text, U more) { return h6_note<0x98b4c0>(self, more), nb_note(0x98b4c0, text), --text[0], dev_next(); }
static void teasel_track(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)(r.range(0, 3) != 0), *arena<U>(0x14004) = ic_p(0x14100); }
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
            {0x419bb0, teasel_halves, given_four, {AU(419100, AuAny, AuW, AuIn<12>, AuIn<3>, AuIn<4>, AuW)}, {}, 20000},
            {0x8e9c80, teasel_bursts, nothing, {AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(8fb110, AuAny, AuW)}, {}, 20000},
            {0x664620, teasel_stall, given, {alloc, let_go, AU(41b040, AuMaybe<0x14200>, AuW), {0x664810, (void *)teasel_person}, AU(6647e0, AuNoneMostly, AuW), AU(8b9eb0, AuFirst, AuW, AuW), AU(503f60, AuAny, AuW, AuW, AuW, AuW, AuW), AUC(a63450, AuAt<0x14100>), AU(a62ef0, AuAny, AuW, AuIn<3>)}, {0x13429a8}, 20000},
            {0xa851a0, teasel_park, nothing, {AU(6a1e20, AuAny, AuW), AU(63ab90, AuAny, AuW), AU(a9d390, AuAny, AuW), AU(40f730, AuAny, AuW), AU(440ed0, AuAny, AuW), AU(63d010, AuAny, AuW)}, {0x13cdecc, 0x10f21ac}, 10000},
            {0x6610f0, teasel_page, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); }, {alloc, AU(663680, AuAny, AuW, AuW, AuW, AuW, AuW), AU(7fade0, AuAny, AuW, AuW, AuW), {0x84cae0, (void *)teasel_listed}, AU(4ddd80, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(4dd9d0, AuAny, AuW, AuW)}, {0x12f80f0}, 20000},
            {0x939ba0, teasel_train, answers_two, {alloc, {0xbeca40, (void *)thistle_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>), AU(5bffe0, AuAny, AuW), AU(5d4870, AuAny, AuW), {0x93c390, (void *)&sumac_only<0x93c390, 0x133a25c>}, AU(93c190, AuAny, AuW, AuW)}, {0x133a248, 0x12f5608, 0x133a25c}, 20000},
            {0x8475e0, teasel_supports, given_two, {alloc, AU(843900, AuAny, AuOutW<6>), AU(828560, AuAny, AuW, AuW, AuW, AuOutW<1>, AuOutW<1>), AU(843980, AuAny, AuIn<6>, AuW, AuW, AuW, AuW, AuW, AuW), AU(59a2d0, AuAny, AuW), AUF(8438e0, AuAny, AuW, AuW), AU(80b940, AuFirst, AuW, AuIn<6>, AuW, AuW, AuW, AuW, AuW), AU(80b670, AuAny, AuW, AuW)}, {}, 20000},
            {0x797bb0, teasel_person_gone, nothing, {let_go, no_handle, AU(754790, AuAny, AuW), AU(73b8c0, AuMaybe<0x14300>, AuW), AU(758110, AuMaybe<0x14400>, AuW), AU(797110, AuMaybe<0x14500>, AuW), AU(7eb450, AuAny, AuW)}, {0x1306afc}, 20000},
            {0xc51950, teasel_entry, nothing, wordy_texts({AU(c516d0, AuAny, AuW)}), {0x13e6c3c, 0x13e6c98, 0x13e6ca0, 0x13e6ca4, 0x10f32bc, 0x13e6bb8, 0x13e6bbc, 0x13e6bc0, 0x13e6bc4}, 40000},
            {0x5c1ee0, teasel_gate, given_two, {alloc, known, AU(bc9280, BasilSo, AuW), AU(843900, AuAny, AuOutW<6>), AU(bc51e0, AuAny, AuX), AU(59a2d0, AuAny, AuW), AU(bc9430, AuAny, AuW, AuW, AuB, AuB, AuX, AuW), AU(bc53b0, AuUpTo<9>, AuX), AU(80b940, AuFirst, AuW, AuIn<6>, AuW, AuW, AuW, AuW, AuW), AU(80b670, AuAny, AuW, AuW)}, {0x130b5c8}, 20000},
            {0x4b6d10, teasel_graphs, given, {{0x805700, (void *)nt_handle}, unlinked, {0x4b52d0, (void *)&thistle_refer<0x4b52d0>}, {0xa63450, (void *)thistle_keeper}, AU(4b6b90, AuAny, AuW), {0xcdb780, (void *)thistle_event}, AU(cdb7b0, AuAny, AuIn<6>, AuW, AuW)}, {0x13429a8}, 20000},
            {0xbec1a0, teasel_buffers, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); }, {alloc, AU(bebee0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(bea8a0, AuMaybe<0x15000>, AuW), AU(bea840, AuMaybe<0x15100>, AuW), AU(bea900, AuMaybe<0x15200>, AuW), AU(beb9a0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(beb6e0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(bebbd0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13d0db0, 0x13d0db8, 0x13d3178}, 20000},
            {0x6eb620, teasel_hint, given, wordy_texts({{0x41bea0, (void *)&teasel_text<0x41bea0>}}), {0x12ff0e4, 0x12fbe40, 0x12fd570}, 10000},
            {0x744550, teasel_family, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U))fn)(a[0], a[1]); }, wordy_texts({all_there, known, {0xbce970, (void *)quick_same}, {0x742780, (void *)&wordy_in<0x742780>}, {0x742380, (void *)teasel_family_made}}), {0x13064a4, 0x10ef7ac}, 20000},
            {0xba3d70, teasel_burning, nothing, {let_go, AU(b9be60, AuAny, AuW, AuW), {0xddcf39, (void *)moor_each_gone}, AUC(bce010, AuAny, AuW), AU(440ed0, AuAny, AuW), AU(8fb110, AuAny, AuW), AU(cd2b50, AuAny, AuW), AU(800940, AuAny, AuW)}, {0x13d0258}, 20000},
            {0x42e990, teasel_shown, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6]); }, {{0xbcdfc0, (void *)teasel_rooms}, AU(85db30, AuAny, AuOutW<16>, AuW, AuW, AuW, AuW, AuW), AU(86d5e0, AuFirst, AuW, AuW, AuW, AuIn<16>, AuW, AuIn<3>, AuIn<3>, AuW, AuW, AuW, AuW, AuW), {0x42e780, (void *)teasel_more}, AU(86df00, AuFirst, AuW, AuW, AuW, AuW)}, {0x1103c0c, 0x1103c10, 0x1103c14, 0x1103c18}, 20000},
            {0x54ed80, teasel_fire, given_two, wordy_texts({all_there, AU(54eb40, AuAny, AuW), AUC(ddedd7, AuAny), {0x47cee0, (void *)teasel_flames}, AU(ce4770, AuAny, AuW, AuW), AU(548bf0, AuAny, AuW)}), {0x130172c, 0x12fdda4}, 20000},
            {0xb84e00, teasel_begun, answers_two, {all_there, known, AU(7e50e0, AuAny, AuW), {0x8d63a0, (void *)sumac_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), AU(b88480, AuAny, AuW, AuOut<3>), AU(8bcc90, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x1311650}, 20000},
            {0xb851b0, teasel_near, answers, {alloc, {0xb84e00, (void *)teasel_search}, {0x7b6180, (void *)&sumac_only<0x7b6180, 0x1306cd0>}, AU(7b5010, AuAny, AuW, AuIn<14>), AU(741940, AuAny, AuW, AuW), AU(7e5100, AuAny, AuX), {0x7a70a0, (void *)&teasel_only<0x7a70a0, 0x1306c68>}, AU(7a66b0, AuMaybe<0x14000>, AuW), {0x42e030, (void *)feels_empty}, {0x40f6e0, (void *)feels_of}, AU(b85140, AuAny, AuX)}, {0x1306cd0, 0x1306c68}, 20000},
            {0x401310, teasel_name, [](void *fn) { return ((U(__stdcall *)(U))fn)(*arena<U>(0x60)) & 0xff; }, wordy_texts({{0xbcf710, (void *)larch_copied}, room}), {}, 30000},
            {0x499c30, teasel_textures, answers_of, {alloc, AU(cd2b30, AuAny, AuW, AuW), AU(4535c0, AuAny, AuW), AU(bd1550, AuAny, AuW), {0xbeca40, (void *)thistle_kind}, AU(becc10, AuAny, AuW, AuIn<2>), AU(bec5e0, AuAny, AuIn<2>), AU(bd14e0, AuAny, AuW, AuW), {0x498630, (void *)teasel_sizes}}, {0x12f46ac, 0x10ec9e4}, 10000},
            {0x9a48a0, teasel_track, given_two, wordy_texts({AU(989090, AuMaybe<0x14200>, AuW, AuW), AU(9a3f10, AuAny, AuW, AuW), AU(9888f0, AuAny, AuW), {0x99cc10, (void *)&wordy_in<0x99cc10>}, AU(98b850, AuAny, AuW), AU(9911e0, AuAny, AuW), AU(989080, AuAny, AuW), AU(98b9f0, AuAny, AuW, AuW, AuW), {0x98b4c0, (void *)teasel_takes}, AU(9888e0, AuAny, AuW, AuW), AU(991680, AuAny, AuW, AuW, AuW), AU(9a43b0, AuAny, AuW, AuW)}), {}, 20000},
        });
    }
#endif
