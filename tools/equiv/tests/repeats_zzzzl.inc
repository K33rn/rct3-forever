// Twenty-one more functions that ask what a thing refers to: animals written down, stations looked over, paths marked, a card's states set (forever/src/rewrite/repeats_zzzzl.cpp).
#if EQUIV_PART == 1
template <U AT, class... A> static U __stdcall larch_card(A... a) { return (dev_note(AT, h6_v((U)a)), ...), dev_next(); }   // (a card's own, or the system's)
static U __thiscall larch_land(U room, U a, U b, U c) { return h6_note<0x8d63a0>(room, a, b, c), rpv_global(0x1311650) = ic_p(AU_C), room; }
static U larch_bytes() { return reed_bytes()[3]; }
static void larch_words(Rng &r) { for (U k = 0; k < 8; k++) arena<U>(0x60)[k] = r.next(); }
// a log
static U *__thiscall larch_copied(U *self, const uint16_t *from, U n) {
    char letters[0x100];
    dev_note(0xbcf710, n);
    for (U i = 0; i < n && i < 0xff; i++) letters[i] = (char)from[i], letters[i + 1] = 0;
    if (!n) letters[0] = 0;
    const U *const t = re_text(letters);
    for (U k = 0; k < 4; k++) self[k] = t[k];
    return self[0] = 1, self;
}
static U __cdecl larch_opened(const char *path, const char *how) { return ra_letters(0xddd64e, path), ra_letters(0xddd64f, how), dev_next() % 4 ? dev_next() | 1 : 0; }
static int __cdecl larch_said(U to, const char *form, U low, U high, const char *name, const char *text) { return dev_note(0xddd594, to), dev_note(0xddd594, low), dev_note(0xddd594, high), ra_letters(0xddd594, form), ra_letters(0xddd595, name), ra_letters(0xddd596, text), (int)dev_next(); }
static U larch_words_any() { return dev_next() % 5 ? wordy_any() : wordy_text("a very long name that goes on and on, past the end of the room that is there for it, and a little further"); }
template <U AT> static U __thiscall larch_name(U self, U **to) { return h6_note<AT>(self), *to = (U *)(uintptr_t)larch_words_any(), (*to)[0] = 1 + dev_next() % 2, dev_next(); }
static void larch_animal(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = larch_words_any(), *(U *)(uintptr_t)arena<U>(0x60)[0] = (U)r.range(1, 2), arena<U>(0x60)[1] = r.range(0, 5) ? ic_p(IC_SELF) : 0, rpv_global(0x13ce950) = r.range(0, 1) ? r.next() : 0, whin_object(r, 0x1106c54, AU_A), *arena<float>(AU_A + 0x48) = r.real(0, 900), rpq_table(IC_SELF + 0xb8, swift_table(0), {{0, (void *)&larch_name<0x7002510>}});
}
static void larch_shown(Rng &r) {
    brief_fresh(r), nt_handles(), ic_self(0xb0) = ic_p(AU_A), ic_self(0xb4) = (U)r.range(-1, 4), *arena<U>(0x60) = r.range(0, 4) ? brief_thing((U)r.range(0, 1)) : 0;
    for (U k = 0; k < 4; k++) heath_linked(r, AU_A + k * 0x1c, 0x13ce714, r.range(0, 4) ? brief_thing((U)r.range(0, 1)) : 0, k);
}
static void larch_ended(Rng &r) {
    const U many = (U)r.range(0, 3);
    brief_fresh(r), broom_list(IC_SELF + 0x6c, AU_A, many), rpv_global(0x133a174) = r.range(0, 1) ? ic_p(IC_SELF) : r.next();
    for (U k = 0; k < 3; k++) auc_link(AU_C + k * 0x20, 0x120 + k * 0x20), *arena<U>(AU_A + 8 + k * 0x10) = r.range(0, 4) ? ic_p(AU_C + k * 0x20) : 0;
    for (U at : {0x368u, 0x350u}) if (r.range(0, 1)) ic_self(at) = 0;
}
static void larch_stations(Rng &r) { brief_fresh(r), ic_self(0x5cc) = r.range(0, 9) ? ic_p(AU_A) : 0, ic_self(0x5d4) = r.range(0, 9) ? r.next() : 0, rpq_table(AU_A, swift_table(0), {AUV(0x138, 7002511, AuUpTo<4>, AuW), AUV(0x13c, 7002512, AuNo, AuW)}); }
// a group's window
static U __thiscall larch_known(U all, U which, U how) { return h6_note<0x45ef10>(all, which, how), dev_next() % 6 ? dev_next() % 9 : ~0u; }
static U __thiscall larch_window(U room, U none, U **title, U *name, U other, U owner, U which) { return h6_note<0x6755a0>(room, none, other, owner, which), nb_note(0x6755a0, *title), nb_note(0x6755a1, name), --name[0], ic_p(AU_B); }
static void larch_group(Rng &r) {
    const U which = (U)r.range(0, 2), many = (U)r.range(0, 2);
    brief_fresh(r), *arena<U>(0x60) = which, rpv_global(0x1106e38) = r.next(), rpv_global(0x12f81a8) = 0, rpv_global(0x12f81ac) = r.next(), broom_kind(0x10e00, (U)(r.range(0, 5) != 0), 1, 1), broom_list(IC_SELF + 0xf0, AU_A, many), ic_self(0xf8) = r.range(0, 2) ? 0 : brief_thing(2), rpq_table(AU_B, swift_table(0), {AUV(0xf4, 7002513, AuAny, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0xe4, 7002514, AuAny, AuW)});
    for (U k = 0; k < 3; k++) rpq_table(BRIEF_THINGS + k * 0x200, swift_table(2), {{4, (void *)&broom_class<0x10e00>}, AUV(0xf4, 7002515, AuAny, AuW)}), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x130) = (U)r.range(0, 2);
    for (U k = 0; k < many; k++) *arena<U>(AU_A + 8 + k * 0x10) = r.range(0, 5) ? brief_thing(k) : 0;
}
static void larch_shop(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT); }
static void larch_riders(Rng &r) { brief_fresh(r), nt_handles(), *arena<U>(0x60) = ic_p(AU_C), *arena<U>(AU_C + 0xe8) = (U)r.range(-1, 5), rpq_table(AU_B, swift_table(0), {{0xe0, (void *)&moor_two<0x7002516>}}); }
static void larch_button(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), ic_self(0x130) = (U)r.range(1, 3), rpv_global(0x12fed48) = r.range(0, 3) ? moor_letters() : 0, rpv_global(0x12ffc7c) = r.range(0, 3) ? moor_letters() : 0;
    ic_self(0x12c) = ic_p(AU_A), ic_self(0x128) = ic_p(AU_B), ic_self(0xf0) = ic_p(AU_C), ic_self(0x104) = ic_p(AU_D), *arena<U>(AU_A + 0x94) = r.range(0, 3) ? r.next() & ~0x20u : r.next(), *arena<U>(AU_B + 0x94) = r.range(0, 3) ? r.next() | 0x20 : r.next(), *arena<U>(AU_C + 0x278) = r.range(0, 3) ? r.next() : 0, *arena<U>(AU_D + 0x278) = r.range(0, 1) ? r.next() : 0;
}
static void larch_target(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), ic_self(4) = ic_p(AU_A), ic_self(0x14) = (U)r.range(0, 10), *arena<U>(AU_A + 0xc) = r.range(0, 5) ? ic_p(AU_B) : 0, *arena<U>(AU_T) = wordy_any(), *arena<U>(AU_C + 0x9c) = ic_p(AU_D), *arena<U>(AU_D + 0x78) = r.range(0, 3) ? moor_letters() : 0;
    for (U at : {0x1304500u, 0x12f9dc0u, 0x12fe450u, 0x13010d4u}) rpv_global(at) = r.range(0, 3) ? moor_letters() : 0;
}
// a path's edges
struct LarchEdge { U words[18]; };
static U __thiscall larch_side(U its, U side, const U *none) { return h6_note<0x815230>(its, side, none[0], none[5], none[6] & 0xff, none[7]), (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static void larch_edge(Rng &r) {
    static const U LEFT[] = {1, 1, ~0u, 2, ~5u};
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x130b530, 0, 0x5c, 0, true), ic_self(0x70) = LEFT[r.range(0, 4)], rpq_table(IC_SELF, swift_table(0), {AUV(0, 7002517, AuAny, AuW, AuW)}), *arena<U>(AU_D) = 0;
    U *const all = arena<U>(0x200);
    for (U k = 0; k < 18; k++) all[k] = r.next();
    all[3] = all[12] = ic_p(AU_D), all[8] = ic_p(AU_B), all[17] = r.range(0, 5) ? (U)r.range(0, 3) : (U)r.range(-9, 9);
}
// laid under a thing
static U __thiscall larch_square(U land, U x, U z, U *one, U *other) { return h6_note<0x8bcc90>(land, x, z), *one = dev_next(), *other = dev_next(), dev_next(); }
static void larch_joins(Rng &r) {
    brief_fresh(r), nt_handles(), whin_object(r, 0x130625c, AU_D), whin_object(r, 0x1311650, AU_C), whin_object(r, 0x13063d8, AU_B), *arena<U>(AU_A + 0xac) = (U)r.range(0, 5), *arena<U>(AU_A + 0xe8) = r.range(0, 1) ? r.next() : 0;
    for (U k = 0; k < 3; k++) *arena<float>(AU_A + 0x120 + k * 4) = r.real(-90, 90);
}
// a track's pieces
static U __thiscall larch_range(U design, U *first, U *last) { return h6_note<0x59d8c0>(design), *first = dev_next() % 3 - 1, *last = *first + dev_next() % 5 - 1, dev_next(); }
static void larch_track(Rng &r) {
    brief_fresh(r), larch_words(r), arena<U>(0x60)[3] = ic_p(AU_A), rpq_table(AU_A + 0x40, swift_table(0), {AUV(0x94, 7002518, AuAt<AU_B>, AuW)}), due_of(r, IC_SELF, 0x12f54e0, 0, 0x64, 0), *arena<U>(AU_C + 8) = ic_p(AU_D);
    const bool alike = r.range(0, 5);
    for (U at : {(U)AU_B, (U)AU_D}) *arena<U>(at + 0x18) = (r.next() & ~0x400006u) | (r.range(0, 1) ? 0x400000 : 0) | (r.range(0, 1) ? 4 : 0) | (r.range(0, 3) ? 2 : 0), *arena<U>(at + 0xe4) = (U)r.range(alike ? 3 : 2, 4), *arena<U>(at + 0x170) = alike ? 0 : (U)r.range(0, 1), *arena<U>(at + 0x16c) = (U)r.range(0, 1), *arena<U>(at + 0x10) = (U)r.range(0x55, 0x61);
}
// what is chosen
static U *__fastcall larch_kind(U *ref, U which) { return dev_note(0x984ec0, which), ref[0] = dev_next(), ref[2] = dev_next() % 4 ? moor_letters() : 0, ref; }
static void larch_chosen(Rng &r) {
    brief_fresh(r), ic_self(0xd8) = r.range(0, 5) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0xf8) = ic_p(AU_B), rpv_global(0x12f0020) = 0, broom_kind(0x10e00, (U)(r.range(0, 5) != 0), 1, 1), *arena<U>(AU_B + 0x48) = r.range(0, 5) ? ic_p(AU_C) : 0, ic_self(0x12c) = ic_p(AU_D), *arena<U>(AU_D + 0x114) = wordy_any();
    rpq_table(AU_B, swift_table(0), {{8, (void *)&broom_writes<0x7002519>}}), rpq_table(AU_C, swift_table(1), {{4, (void *)&broom_class<0x10e00>}, AUV(0xc, 7002520, AuUpTo<4>, AuW, AuW)});
}
static U __thiscall larch_pattern(U all, const char *name) { return h6_note<0x7bbde0>(all), ra_letters(0x7bbde0, name), dev_next(); }
static void larch_patterns(Rng &r) {
    brief_fresh(r), nt_handles(), larch_words(r), arena<U>(0x60)[0] = wordy_any(), arena<U>(0x60)[2] = wordy_any(), whin_object(r, 0x13070cc, AU_A), ic_self(0xb0) = r.range(0, 1) ? r.next() : 0, ic_self(0xb4) = r.range(0, 1) ? r.next() : 0;
    for (U k = 3; k < 5; k++) heath_linked(r, IC_SELF + 0x124 + k * 0x14, 0x13070dc, r.range(0, 4) ? brief_thing(k - 3) : 0, k);
}
static void larch_setting(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x130b5c8, 0, 0x54, 0, true), *arena<U>(BRIEF_THINGS + 0x9c) = r.range(0, 5) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x68) = (U)r.range(-1, 4), *arena<U>(AU_A + 0x6c) = ic_p(AU_B), rpq_table(IC_SELF, swift_table(1), {AUV(0, 7002521, AuAny, AuW, AuW), {0x1c, (void *)&broom_writes<0x7002522>}, {0x20, (void *)&keen_told<0x7002523>}});
    for (U k = 0; k < 8; k++) *arena<U>(AU_B + k * 4) = r.range(0, 4) ? larch_bytes() : 0;
}
// paths marked
template <U AT> static U __thiscall larch_marks(U *self, U a, U b, U c, U d) { return h6_note<AT>((U)(uintptr_t)self, a, b, c, d), self[0] = dev_next(), (U)(uintptr_t)self; }
static void larch_paths(Rng &r) {
    brief_fresh(r), whin_object(r, 0x1311650, AU_C), whin_object(r, 0x12f4634, AU_A), whin_object(r, 0x1305dd8, AU_B), *arena<U>(AU_C + 0x54) = ic_p(AU_D), *arena<uint8_t>(AU_D + 4) = (uint8_t)r.range(0, 4), *arena<uint8_t>(AU_D + 5) = (uint8_t)r.range(0, 4), *arena<U>(AU_D + 0x24) = ic_p(0x10900);
}
// a show's music
static U __fastcall larch_music(U self) { return dev_note(0x9891e0, self), ic_self(0x114) = dev_next() % 3 ? ic_p(AU_A) : 0, dev_next(); }
static void larch_show(Rng &r) {
    brief_fresh(r), nt_handles(), ic_self(0x114) = r.range(0, 3) ? ic_p(AU_A) : 0, apt_byte(r, AU_A + 0x4c, 1), apt_byte(r, IC_SELF + 0x90, 1), apt_byte(r, IC_SELF + 0x11c, 1), ic_self(0x94) = r.range(0, 2) ? r.next() : 0;
}
static void larch_folder(Rng &r) {
    static const char *const PATHS[] = {"C:\\Game\\Duck", "c:/game/Duck", "D:\\Own", "", "C:\\Gamex", "x", "d:/", "C:\\Game\\"};
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A) = wordy_text(PATHS[r.range(0, 7)]), gorse_loose(*arena<U>(AU_A), r), ic_self(0x60) = ic_p(AU_B), *arena<U>(AU_B + 0xdc) = r.range(0, 4) ? r.next() : 0, rpv_global(0x1341408) = r.next();
}
// a card
static void larch_states(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.next(), ic_self(0x24c) = ic_p(AU_A), rpq_table(AU_A, swift_table(0), {{0xe4, (void *)&larch_card<0x7002524, U, U, U>}, {0x104, (void *)&larch_card<0x7002525, U, U, U>}, {0x10c, (void *)&larch_card<0x7002526, U, U, U, U>}, {0x114, (void *)&larch_card<0x7002527, U, U, U, U>}}), rpq_table(IC_SELF, swift_table(2), {AUV(0xc8, 7002528, AuAny, AuW, AuW)}), ic_self(0x3a0) = (U)r.range(0, 1);
}
static U __stdcall larch_pointer(U is_shown) { return dev_note(0xf26400, is_shown), dev_next() % 7 - 3; }
static void larch_states_too(Rng &r) { larch_states(r), rpv_global(0xf26400) = (U)(uintptr_t)(void *)larch_pointer, rpv_global(0xf26378) = (U)(uintptr_t)(void *)&larch_card<0xf26378, U>; }
// drawn
static U __thiscall larch_looked(U self, const U *was, const U *is) { h6_note<0x977770>(self); for (const U *all : {was, is}) for (U k = 0; k < 12; k++) if (k != 9) dev_note(0x977770, k == 6 ? all[k] & 0xff : all[k]); if (dev_next() % 4 == 0) ic_self(0x4c) = dev_next(); return dev_next(); }
static void larch_drawn(Rng &r) {
    broom_drawn(r, 0), ic_self(0x4c) = r.next();
    const bool alike = r.range(0, 1);
    for (U k = 0; k < 6; k++) {
        const U one = 0x10800 + k * 0xa0;
        *arena<U>(one + 0x24) = *arena<U>(one + 0x6c);
        for (U at : {0x28u, 0x2cu, 0x30u, 0x34u, 0x40u, 0x48u, 0x4cu}) *arena<U>(one + at) = r.range(0, alike ? 30 : 9) ? 0 : 1;
        *arena<uint8_t>(one + 0x38) = (uint8_t)(r.range(0, 9) == 0);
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
            {0xb38740, larch_animal, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(U, U))fn)(a[1], a[0]), 0u; }, wordy_texts({room, {0xbcf710, (void *)larch_copied}, {0xddd64e, (void *)larch_opened}, {0xddd594, (void *)larch_said}, AUC(dddedc, AuAny, AuW), AUC(444090, AuAt<AU_A>)}), {0x13ce950, 0x1106c54}, 5000},
            {0xb719b0, larch_shown, given, wordy_texts({let_go, handle, no_handle, {0xb153b0, (void *)&auc_assigned<0xb153b0>}}), {0x13ce714}, 5000},
            {0x92d2d0, larch_ended, nothing, wordy_texts(with(libraries, {let_go, unlistened, AU(8fb110, AuAny, AuW), AU(946f80, AuAny, AuW), AU(800940, AuAny, AuW)})), {0x133a174}, 3000},
            {0x4ee130, larch_stations, nothing, wordy_texts({alloc, AU(5d9720, AuYes, AuW), AU(532e30, AuAny, AuW, AuW), AU(558f80, AuUpTo<4>, AuW), AU(559040, AuUpTo<4>, AuW), AU(638790, AuAny, AuW, AuW, AuW), AU(661ab0, AuAny, AuW, AuW, AuW), AU(661b80, AuAny, AuW, AuW, AuW)}), {}, 5000},
            {0x677f30, larch_group, given, wordy_texts(with(joins, {window_title, child, {0x45ef10, (void *)larch_known}, {0x672380, (void *)&broom_writes<0x672380, U>}, {0x6755a0, (void *)larch_window}, AU(6728b0, AuAny, AuW, AuW), AUC(8839b0, AuAny), AU(87f320, AuAny, AuW, AuIn<3>)})), {0x1106e38, 0x12f81a8, 0x12f81ac}, 5000},
            {0x6dc5a0, larch_shop, writes, wordy_texts({room, {0x6dc430, (void *)&broom_writes<0x6dc430>}, {0x6be770, (void *)moor_named_too}}), {}, 1000},
            {0x572320, larch_riders, given, wordy_texts({handle, no_handle, AU(5636a0, AuUpTo<4>, AuW), AU(56a0c0, AuMaybe<AU_A>, AuW, AuW), AU(4d1840, AuMaybe<AU_B>, AuW), {0x475180, (void *)broom_chance}, AU(833850, AuAt<AU_D>, AuW), {0x42e030, (void *)feels_empty}, {0x40f6e0, (void *)feels_of}}), {}, 5000},
            {0x9db8f0, larch_button, writes, wordy_texts({called, ref_gone}), {0x12fed48, 0x12ffc7c}, 5000},
            {0x6fcf50, larch_target, writes, wordy_texts(with(joins, {prints, AU(483f00, AuMaybe<AU_C>, AuW), AU(4c0850, AuAt<AU_T>, AuW), AU(6fc810, AuMaybe<AU_C>, AuW), AU(41b040, AuMaybe<AU_C>, AuW)})), {0x1304500, 0x12f9dc0, 0x12fe450, 0x13010d4}, 5000},
            {0x8181b0, larch_edge, [](void *fn) { return ((void(__thiscall *)(void *, LarchEdge))fn)(AU_SELF, *arena<LarchEdge>(0x200)), 0u; }, wordy_texts({handle, {0x40f730, (void *)moor_gone}, {0x815230, (void *)larch_side}, AU(8151c0, AuAny, AuW, AuW, AuW, AuW), AU(817420, AuAny, AuW, AuW, AuW, AuW, AuB), AU(8152a0, AuNo, AuW, AuW)}), {0x130b530}, 5000},
            {0x708f50, larch_joins, nothing, wordy_texts({all_there, known, handle, {0x40f730, (void *)moor_gone}, AU(833850, AuAt<AU_A>, AuW), {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, AU(71b370, AuNoneMostly, AuW, AuIn<3>, AuW), {0x8d63a0, (void *)larch_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), {0x8bcc90, (void *)larch_square}, AU(7321c0, AuFirst, AuW), AU(730b30, AuAny, AuW), AU(827930, AuAny, AuW), AU(8338a0, AuAny, AuW), AU(720e10, AuAny, AuW, AuW, AuW, AuIn<2>, AuB, AuW, AuW), AU(71e430, AuAny, AuW, AuW, AuW, AuIn<2>, AuW, AuB, AuW, AuW)}), {0x130625c, 0x1311650, 0x13063d8}, 5000},
            {0x5dad90, larch_track, given_seven, wordy_texts({AU(5d48d0, AuAny, AuW), {0x59d8c0, (void *)larch_range}, AU(59a550, AuAt<AU_C>, AuW, AuW), AU(59acc0, AuAt<AU_T>, AuW), AU(bb4190, AuYes, AuW, AuW), AU(bc60c0, AuUpTo<2>, AuW), AU(bc6ec0, AuUpTo<2>, AuW), AU(5d8610, AuYes, AuW, AuW, AuW, AuW, AuW, AuB, AuW, AuW, AuW, AuW)}), {0x12f54e0}, 10000},
            {0x97dc80, larch_chosen, nothing, wordy_texts({hides, shows, ref_gone, AU(6b01e0, AuAny, AuW, AuW, AuW), {0x41bea0, (void *)&keen_told<0x41bea0>}, {0x984ec0, (void *)larch_kind}}), {0x12f0020}, 5000},
            {0x761610, larch_patterns, given_four, wordy_texts({alloc, room, handle, let_go, ref_gone, {0x7be2f0, (void *)&rpv_new<0x7be2f0, 0x13070cc, 0x6c>}, {0x7bbde0, (void *)larch_pattern}, AU(7bc060, AuAny, AuW, AuW), {0x7bd4a0, (void *)heath_picture_for}}), {0x13070cc, 0x13070dc}, 5000},
            {0x833d30, larch_setting, nothing, wordy_texts({known, {0xcd5640, (void *)heath_unlike}}), {0x130b5c8}, 5000},
            {0x641e40, larch_paths, [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; }, wordy_texts({all_there, known, AUC(6c21f0, AuAny), {0x641750, (void *)&larch_marks<0x641750>}, {0x641950, (void *)&larch_marks<0x641950>}, {0x488290, (void *)broom_finder}, {0x48c620, (void *)broom_way_up}, AU(4882d0, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, {0x8d63a0, (void *)larch_land}, AU(8d41b0, AuAny, AuW, AuW, AuW), AU(48a400, AuFirst, AuW), AUC(491140, AuAt<AU_T>), AU(ba3030, AuAny, AuW), AUC(6c1da0, AuAny), AU(6bce00, AuYes, AuW, AuW, AuW, AuW, AuW), AU(ba2fb0, AuAny, AuW), AU(6c33c0, AuAny, AuW), AU(6bdf10, AuAny, AuW), AUC(6c3570, AuAny)}), {0x1311650, 0x12f4634, 0x1305dd8}, 3000},
            {0x98e070, larch_show, nothing, wordy_texts({alloc, handle, called, ref_gone, box, asked, {0x40f730, (void *)moor_gone}, {0x98a6e0, (void *)&auc_assigned<0x98a6e0>}, AU(475ba0, AuAny, AuW), AUC(5435a0, AuAny), AU(53dcc0, AuAny, AuW, AuW), AU(99c800, AuAny, AuW, AuW), AU(475cb0, AuAny, AuW, AuW), AU(4767d0, AuAny, AuW, AuW), {0x9891e0, (void *)larch_music}, AU(4756d0, AuNo, AuW), AU(476320, AuAny, AuW, AuW)}), {}, 5000},
            {0x9bcb60, larch_folder, given, wordy_texts({room, handle, hides, AU(9d5510, AuAny, AuW, AuW), AU(9c7a10, AuAny, AuW, AuW), {0x804d50, (void *)mild_written}, {0xc03a80, (void *)wordy_folder}, {0xdde005, (void *)rpn_small}, {0x9c5fb0, (void *)&keen_told<0x9c5fb0>}, AU(9b0890, AuAny, AuW, AuW, AuW)}), {0x1341408}, 5000},
            {0xc93570, larch_states, given, {AU(c056c0, AuAny, AuW, AuW)}, {}, 300},
            {0xc056c0, larch_states_too, given, {AU(bfa8e0, AuAny, AuW), AU(c2f250, AuAny, AuW), AU(bfc7b0, AuAny, AuW), AU(c5c180, AuAny, AuW), AUC(c08130, AuAny)}, {0xf26400, 0xf26378}, 1000},
            {0x977a30, larch_drawn, [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint8_t>(IC_SELF + 0x2d) = 0, *arena<uint16_t>(IC_SELF + 0x2e) = 0, ic_self(0x38) = 0; return 0u; }, {camera, AUC(bce000, AuAny, AuW), {0x977770, (void *)larch_looked}, AU(977370, AuAny, AuW, AuW, AuW, AuB), AU(cc2090, AuAny, AuW), AUC(425920, AuAny), AU(9fcaf0, AuAny, AuW)}, {0x13d0db8, 0x14002e8, 0x1400304, 0x14002fc, 0x12f0058, 0x12f018c}, 10000},
        });
    }
#endif
