// A text shown with what does not fit left out, a thought about an animal, a line of track joined to what stands there, an animal that looks for somewhere to go, a passport's stamps, the window for tracks (forever/src/rewrite/repeats_zzzzzzw.cpp).
#if EQUIV_PART == 1
struct OrpineOften { typedef U T; static U out(U) { const U v = dev_next(); return (v & ~0xffu) | (v >> 9) % 3 != 0; } };
template <U AT> static U *__thiscall orpine_said(U self, U *to) { return h6_note<AT>(self), *to = wordy_any(), to; }
// a text shown
static U *__thiscall orpine_shorter(U self, U *to, U **text, U font, U most, const U *shades) { return h6_note<0x69a000>(self, font, most, shades[0], shades[1]), nb_note(0x69a000, *text), *to = wordy_any(), to; }
static U __thiscall orpine_written(U self, const U *where, U **text, const U *colour, U font, U a, U b, U across, U down, U lines, U ends) {
    h6_note<0x695220>(self, *colour, font, a, b, across, down, lines & 0xff, ends), nb_note(0x695220, *text);
    for (U k = 0; k < 4; k++) dev_note(0x695220, where[k]);
    return dev_next();
}
static U *__thiscall orpine_colour(U self, U *to) { return dev_note(7003820, self), *to = dev_next(), to; }
static float *__thiscall orpine_size(U self, float *to) { return dev_note(7003821, self), to[0] = (float)(dev_next() % 400), to[1] = (float)(dev_next() % 400), to; }
static void orpine_label(Rng &r) {
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), rpq_table(IC_SELF, swift_table(0), {{0xf4, (void *)&orpine_said<7003822>}, {0x20, (void *)orpine_size}, {0x30, (void *)&orpine_said<7003823>}, {0xf8, (void *)orpine_colour}});
    ic_self(0x3c) = aspen_or_none(r, 0x14000), *(float *)&ic_self(0xc4) = r.range(0, 2) ? tarragon_float(r, 1) : 1, ic_self(0xd4) = wordy_any(), ic_self(0x110) = wordy_any(), apt_byte(r, IC_SELF + 0xd9, 1), apt_byte(r, IC_SELF + 0xd8, 1), ic_self(0xdc) = r.next();
    au_floats(r, IC_SELF + 0x108, IC_SELF + 0x110, 20), au_floats(r, IC_SELF + 0x8c, IC_SELF + 0x94, 20), rpv_global(0x12f84c8) = aspen_or_none(r, 0x14100);
}
// a thought about an animal
static U __thiscall orpine_area(U self, U of_whom) { return h6_note<0xb9aae0>(self, of_whom), dev_next() % 5 - 1; }
static float __thiscall orpine_good(U self, U which) { return h6_note<0xb9ab80>(self, which), (float)(dev_next() % 101) / 100; }
static U __thiscall orpine_parts(U self) { return dev_note(7003824, self), dev_next() % 6 ? ic_p(0x14100) : 0; }
static U orpine_wide(Rng &r, U at) { const char *from = re_one_of(RE_WORDS); U n = 0; do *arena<uint16_t>(at + n * 2) = (uint8_t)from[n]; while (from[n++]); return aspen_or_none(r, at); }
static void orpine_thought(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x15000), apt_set(IC_SELF + 0x120, (uint8_t)(r.range(0, 1) ? 3 : r.range(0, 9))), rpv_global(0x1106c54) = aspen_or_none(r, 0x14500), *arena<float>(0x14548) = r.real(10, 90), *(float *)&ic_self(0x534) = r.real(-20, 40), *arena<float>(0x151cc) = r.range(0, 5) ? r.real(-90, 0) : r.real(0, 60);
    for (U at : {0x15130u, 0x15134u, 0x15160u, 0x15164u}) *arena<float>(at) = (float)r.range(0, 100) / 100;
    apt_byte(r, 0x150fc, 1), *arena<U>(0x150dc) = (U)r.range(-1, 25), *arena<U>(0x15234) = (U)r.range(-1, 2), *arena<U>(0x14448) = (U)r.range(-1, 4);
    rpq_table(0x14000, swift_table(0), {{4, (void *)orpine_parts}, {0x24, (void *)&orpine_said<7003825>}}), rpv_global(0x1304f10) = orpine_wide(r, 0x14600), rpv_global(0x12fd730) = orpine_wide(r, 0x14700), rpv_global(0x13ce834) = (U)r.range(0, 3);
    *arena<U>(0x14114) = ic_p(0x14200), *arena<U>(0x14118) = (U)r.range(0, 4), strcpy(arena<char>(0x14800), r.range(0, 1) ? "Panda" : "Lion"), *arena<U>(0x14304) = aspen_or_none(r, 0x14800);
    for (U k = 0; k < 4; k++) *arena<U>(0x14200 + k * 4) = r.range(0, 4) ? ic_p(0x14220 + k * 0x20) : 0, *arena<U>(0x14230 + k * 0x20) = r.range(0, 1) ? 0u - ic_p(0x14000) : (U)r.range(0, 9);
}
// a line of track joined
template <U AT, U OFF> static U __fastcall orpine_stands(U item) { return dev_note(AT, item), h6_at((void *)(uintptr_t)item) >= 0x17000 ? dev_next() % 4 == 0 ? dev_next() | 1 : 0 : dev_next() % 6 ? ic_p(0x16000 + OFF + dev_next() % 2 * 0x80) : 0; }
static U __thiscall orpine_turned(U self) { dev_note(7003826, self); const U v = dev_next(); return v % 24 ? *arena<U>(0x16f00 + h6_at((void *)(uintptr_t)self) / 0x80 % 8 * 4) : v >> 8 & 3; }
static U __thiscall orpine_box(U self, int *to) { dev_note(7003827, self); for (U k = 0; k < 2; k++) to[k] = (int)(dev_next() % 5), to[k + 2] = to[k] + (int)(dev_next() % 4) - 1; to[4] = (int)(dev_next() % 9), to[5] = (int)dev_next(); return dev_next(); }
static U __thiscall orpine_may(U self, U x, U z, U *y, U turned, U *turned_too, const U *box, U kinds, U *, U none) {
    h6_note<0x80b6b0>(au_on_stack(self) ? 1 : self, x, z, *y, turned, *turned_too, kinds, none);
    for (U k = 0; k < 6; k++) dev_note(0x80b6b0, box[k]);
    if (dev_next() % 8 == 0) *y += 1;
    if (dev_next() % 8 == 0) *turned_too = dev_next() % 4;
    return OrpineOften::out(0);
}
static float *__thiscall orpine_lines(U self, float *to, U how) { h6_note<0x5c07f0>(self, how & 0xff); for (U k = 0; k < 16; k++) to[k] = (float)((int)(dev_next() % 7) - 3); return to; }
static U __thiscall orpine_kind(U parts) { return dev_note(7003829, parts), ic_p(0x14a00 + (h6_at((void *)(uintptr_t)parts) - 0x15000) / 0x400 * 0x80); }
static void orpine_joined(Rng &r) {
    strewn_args(r, 3), nt_handles(), rpv_global(0x12f54e0) = rpv_global(0x12f5608) = 1, *arena<U>(0x146f4) = ic_p(0x14900), *arena<U>(0x1493c) = (U)r.range(-3, 9), rpv_global(0x13cdfe4) = r.next(), rpq_table(0x14000, swift_table(0), {AUV(0x13c, 7003828, OrpineOften, AuW)});
    const U pieces = (U)r.range(1, 3);
    rsr_ref(r, IC_SELF + 0x54, ic_p(0x14300), 1, AU_D), woodruff_known(IC_SELF + 0x6c, r.range(0, 1) ? 0x15000 : 0);
    for (U k = 0; k < 3; k++) {
        const U at = 0x15000 + k * 0x400, kind = 0x14a00 + k * 0x80;
        rpq_table(at + 0x40, swift_table(1), {{0x94, (void *)orpine_kind}, {0x1c, (void *)orpine_box}, {0x24, (void *)orpine_turned}});
        woodruff_known(at + 0x158, k + 1 < pieces ? at + 0x400 : r.range(0, 1) ? 0x15000 : 0);
        *arena<U>(kind + 0x10) = r.range(0, 1) ? 3 : 4, *arena<U>(kind + 0x18) = (r.next() & ~0x40u) | (r.range(0, 2) ? 0x40 : 0), *arena<U>(kind + 0x64) = (U)(r.range(0, 6) ? r.range(0, 6) : 7);
    }
    if (*arena<U>(IC_SELF + 0x80) == 0) for (U k = 0; k < 3; k++) if (*arena<U>(0x1516c + k * 0x400) == ic_p(0x15000)) *arena<U>(0x1516c + k * 0x400) = 0;   // (it has to end)
    ic_self(0x110) = ic_p(0x14c00), ic_self(0x118) = (U)r.range(0, 4), ic_self(0x120) = (U)r.range(0, 2), au_floats(r, 0x14c00, 0x14d00, 150);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x14200), a[1] = ic_p(0x14280), *arena<U>(0x14240) = ic_p(0x15c00), *arena<U>(0x14244) = (U)r.range(0, 3), *arena<U>(0x142c0) = ic_p(0x17000);
    for (U k = 0; k < 8; k++) *arena<U>(0x16f00 + k * 4) = (U)(r.range(0, 9) ? r.range(0, 3) : 4);
    for (U k = 0; k < 4; k++) rpq_table(0x16040 + k * 0x80, swift_table(1), {});
}
// an animal that looks for somewhere to go
static U __thiscall orpine_next(U self, U kind, U area, U one) { h6_note<0xb91550>(self, kind, area, one); const U at = one ? h6_at((void *)(uintptr_t)one) + 0x200 : 0x15000; return dev_next() % 7 && at < 0x15800 ? ic_p(at) : 0; }
static float *__thiscall orpine_there(U self, float *to, U none) { h6_note<7003830>(self, none); for (U k = 0; k < 3; k++) to[k] = (float)(dev_next() % 200) / 4; return to; }
static U __thiscall orpine_is_free(U self, U part, U *is) { return h6_note<0xb8bc50>(self, part), *is = (0x10u >> dev_next() % 6 * 2 & 1) + (dev_next() % 4 == 0), BasilSo::out(0); }
static U __thiscall orpine_start(U self, U none, float *at, float *ahead, U a, U b) { h6_note<0xbcc740>(self, none, a, b, ((U *)at)[3], ((U *)ahead)[3]); for (U k = 0; k < 3; k++) at[k] = rpx_float(), ahead[k] = rpx_float(); return dev_next(); }
static U __thiscall orpine_along(U *rows, U up, const U *ahead) { h6_note<0xbed6e0>(up, rows[3], rows[7], rows[11]); for (U k = 0; k < 4; k++) dev_note(0xbed6e0, ahead[k]); return dev_next(); }
static U __thiscall orpine_finds(U self, U x, U z, U most, const U *hit) { return h6_note<7003831>(self, x, z, most, hit[8] & 0xff, hit[0x13], hit[0x17], hit[0x18], hit[0x19] == (U)(uintptr_t)hit), OrpineOften::out(0); }
static U *__thiscall orpine_to_none(U *ref, U what) { return dev_note(0xb1bbc0, what), feels_empty(ref); }
static U *__thiscall orpine_to(U *ref, U what) { return dev_note(0x73ec20, what), feels_of(ref, what), ref[5] = what, ref[6] = 1, ref; }
static U *__thiscall orpine_to_nothing(U *ref, U what) { return orpine_to_none(ref, what), ref[5] = 0, ref[6] = 1, ref; }
static void orpine_animal(Rng &r) {
    static const U WHAT[] = {1, 1, 2, 3, 5};
    strewn_args(r, 1), arena<U>(0x60)[0] = WHAT[r.range(0, 4)], nt_handles(), betony_grid(r, 1), rpv_global(0x13d01e8) = r.next(), rpv_global(0x1306c68) = aspen_or_none(r, 0x14080), rpv_global(0x13d0038) = aspen_or_none(r, 0x14000), *(float *)&ic_self(0x134) = (float)r.range(0, 10) / 10;
    au_floats(r, 0x14430, 0x1443c, 40), au_floats(r, 0x14660, 0x146a0, 9), rpq_table(0x14500, swift_table(0), {{0xe0, (void *)borage_rider}}), rpq_table(0x14000, swift_table(1), {AUV(0x14, 7003832, AuAny, AuW, AuIn<3>), AUV(0x18, 7003833, AuAny, AuW, AuW), AUV(0x1c, 7003834, AuAny, AuW, AuW), {4, (void *)orpine_finds}});
    for (U k = 0; k < 4; k++) rpq_table(0x15050 + k * 0x200, swift_table(2), {{0x14, (void *)orpine_there}});
}
// a passport's stamps
struct OrpineWindow { typedef U T; static U out(U) { return ic_p(0x16000 + dev_next() % 4 * 0x100); } };
static U __thiscall orpine_sized(U self, float *to, U **text, U font, U a, U b, U most) { h6_note<0x692710>(self, font, a, b, most), nb_note(0x692710, *text), to[0] = rpx_float(), to[1] = (float)(dev_next() % 300); return dev_next(); }
static void orpine_stamps(Rng &r) {
    strewn_args(r, 0), sweetflag_window(r, IC_SELF), sweetflag_window(r, 0x15000), rpq_table(0x15000, swift_table(0), {{0xf4, (void *)&orpine_said<7003835>}}), *arena<U>(0x15114) = wordy_any(), ic_self(0xe0) = ic_p(0x14000), ic_self(0xf0) = ic_p(0x15000);
    const U before = (U)r.range(0, 4);
    ic_self(0xec) = before, ic_self(0xe8) = before || r.range(0, 1) ? ic_p(0x14800) : 0;
    for (U k = 0; k < 4; k++) *arena<U>(0x14800 + k * 4) = r.range(0, 3) ? ic_p(0x14900 + k * 0x10) : 0, rpq_table(0x14900 + k * 0x10, swift_table(1), {AUV(0, 7003836, AuAny, AuW, AuW)}), sweetflag_window(r, 0x16000 + k * 0x100);
    *arena<U>(0x14538) = ic_p(0x14a00), *arena<U>(0x1453c) = (U)(r.range(0, 2) ? r.range(0, 5) : r.range(6, 13)), apt_byte(r, 0x14540, 2);
    for (U k = 0; k < 13; k++) au_floats(r, 0x14a18 + k * 0x20, 0x14a20 + k * 0x20, 1);
    rpv_global(0x10ec998) = ic_p(0x14700), *arena<U>(0x14700) = r.range(0, 7) ? r.next() | 1 : 0, *arena<U>(0x14708) = r.range(0, 7) ? r.next() | 1 : 0, rpv_global(0x12f84c8) = aspen_or_none(r, 0x14780);
    for (U at : {0x1302bd8u, 0x12fec4cu, 0x13037e0u}) rpv_global(at) = r.next();
}
// the window for tracks
static U __thiscall orpine_begun(U self, U over, U a, U b, U c, U *title, U d, U e) { return h6_note<0x676320>(self, over, a, b, c, d, e), nb_note(0x676320, title), --title[0], dev_next(); }
static U __stdcall orpine_drives(U size, char *to) { static const char ALL[][13] = {"A:\\\0C:\\\0D:\\\0", "C:\\\0\0", "\0", "D:\\\0E\0CD:\\\0"}; return dev_note(7003837, size), memcpy(to, ALL[dev_next() % 4], 13), to[13] = 0, dev_next(); }
static U *__thiscall orpine_longer(U **text, U *to, U letter) {
    nb_note(0xa39bb0, *text), dev_note(0xa39bb0, letter & 0xffff);
    char all[32];
    U many = 0;
    for (; many < (*text)[1] && many < 30; many++) all[many] = (char)((const uint16_t *)(uintptr_t)(*text)[3])[many];
    return all[many++] = (char)letter, all[many] = 0, *to = wordy_text(all), to;
}
static void orpine_tracks(Rng &r) {
    camellia_windows(r, 0x13428c4, 2), sweetflag_window(r, IC_SELF), rpv_global(0x10ec9e8) = r.next(), rpv_global(0x13038dc) = r.next(), rpv_global(0xf26154) = (U)(uintptr_t)(void *)orpine_drives, *(float *)&rpv_global(0x10f2088) = tarragon_float(r, 30), *(float *)&rpv_global(0x10f208c) = tarragon_float(r, 300);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 0x400 + 0x104 + 0x1c8) = ic_p(0x16000), *arena<U>(0x16000 + k * 4) = wordy_any();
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
            {0x6a9ef0, orpine_label, nothing, wordy_texts({{0xbcdfc0, (void *)peony_alloc}, AU(6ace50, AuAny, AuW), {0x6ae070, (void *)&worded_told<0x6ae070>}, AU(699ea0, AuAny, AuW), {0x69a000, (void *)orpine_shorter}, AU(484c70, AuFloat, AuW), {0x695220, (void *)orpine_written}}), {0x12f84c8}, 60000},
            {0x761b30, orpine_thought, answers_of, wordy_texts({chance, any, AUC(444090, AuAt<0x14500>), AU(49b610, OrpineOften, AuW, AuW, AuW), AUC(491140, AuAt<0x14900>), {0xb9aae0, (void *)orpine_area}, {0xb9ab80, (void *)orpine_good}, AU(b44e10, AuAt<0x14000>, AuW), AU(b44e80, AuAny, AuW), AU(7584d0, AuUpTo<2>, AuW), AU(b44ef0, AuAt<0x14300>, AuW), AU(758b10, AuAt<0x14400>, AuW), same}), {0x1106c54, 0x1304f10, 0x12fd730, 0x13ce834}, 100000},
            {0x5dbd70, orpine_joined, given_three, {AU(5d4870, AuAny, AuW), AU(59acc0, AuAt<0x14000>, AuW), AU(5d4fd0, AuMaybe<0x15000>, AuW), AU(80b630, AuAny, AuW), AU(80ba80, AuAny, AuW), AU(5ca360, AuAny, AuW, AuB, AuW), {0x843900, (void *)rpg_place}, AU(5bd760, AuFloat, AuW, AuB), AU(5d97a0, BasilSo, AuW), {0x558f80, (void *)&orpine_stands<0x558f80, 0>}, {0x559040, (void *)&orpine_stands<0x559040, 0x100>}, {0x80b6b0, (void *)orpine_may}, {0x5c07f0, (void *)orpine_lines}, AU(55a280, AuAny, AuW, AuW), AU(55a530, AuAny, AuW, AuW), AU(55add0, AuAny, AuW, AuW, AuB), AU(55ae80, AuAny, AuW, AuW, AuB), AU(a9f090, AuMaybe<0x14f00>, AuW, AuW), AU(abc6d0, AuAny, AuW, AuW, AuW), AU(a9f450, AuUpTo<3>, AuW, AuW, AuW, AuW, AuW, AuW), AU(557dc0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(5cbe30, AuAny, AuW, AuB, AuB, AuW)}, {0x12f54e0, 0x12f5608, 0x13cdfe4}, 60000},
            {0xb31c90, orpine_animal, [](void *fn) { return ((U(__fastcall *)(U, void *))fn)(arena<U>(0x60)[0], AU_SELF); }, {{0xbcdfc0, (void *)peony_alloc}, known, chance, handle, unlinked, BETONY_LAND, WOODRUFF_ABOUT, AU(b44ef0, AuAny, AuW), AUC(491140, AuAt<0x14900>), {0xb9aae0, (void *)orpine_area}, {0xb91550, (void *)orpine_next}, AU(7a70a0, AuAny, AuW, AuW, AuW, AuW), AU(7a66b0, AuMaybe<0x14500>, AuW), AU(b448b0, AuAt<0x14400>, AuW), AU(b88260, OrpineOften, AuW), {0xb8bc50, (void *)orpine_is_free}, AU(b39040, AuAny, AuW), AU(b39150, AuAny, AuW), {0x73d7f0, (void *)betony_goal}, AU(b8dbd0, AuAny, AuW, AuW, AuW, AuW, AuX), AU(b856e0, AuMaybe<0x15f00>, AuW, AuW), AU(b87eb0, AuAt<0x14600>, AuW), {0xbcc740, (void *)orpine_start}, {0xbed6e0, (void *)orpine_along}, AUC(b79110, AuAt<0x14000>), AU(b354d0, AuAny, AuW, AuIn<3>), AU(b44910, AuAt<0x14700>, AuW), AU(b16d60, AuFloat, AuW), {0x8bcc90, (void *)woodruff_where}, AU(b8be80, AuAny, AuW, AuW), AU(b30f30, AuFirst, AuW, AuW, AuW, AuW), {0x73ec20, (void *)orpine_to}, {0x73e100, (void *)&auc_assigned<0x73e100>}, AU(73e520, AuAny, AuW, AuW), {0xb1bbc0, (void *)orpine_to_nothing}, {0xb1b930, (void *)&auc_assigned<0xb1b930>}}, {0x1311650, 0x13d01e8, 0x1306c68, 0x13d0038}, 100000},
            {0x64b660, orpine_stamps, nothing, wordy_texts({{0xbcdfc0, (void *)peony_alloc}, {0xbcdfd0, (void *)re_alloc}, {0x41cb90, (void *)sweetflag_named}, {0x4040f0, (void *)moss_style}, ends, AU(69a280, OrpineWindow, AuW, AuW, AuW, AuW, AuW), AU(6ad0b0, AuAny, AuW, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(46c1c0, AuUpTo<12>, AuW), AU(46d850, AuAny, AuW), {0xa290d0, (void *)&orpine_said<0xa290d0>}, AU(699ea0, AuAny, AuW), {0x692710, (void *)orpine_sized}, AU(bd14e0, AuAny, AuW, AuW)}), {0x10ec998, 0x12f84c8, 0x1302bd8, 0x12fec4c, 0x13037e0}, 60000},
            {0xa3a120, orpine_tracks, answers_two, wordy_texts(with(makers, {{0xbcdfc0, (void *)peony_alloc}, {0x676320, (void *)orpine_begun}, {0x41cb90, (void *)sweetflag_named}, {0x4040f0, (void *)moss_style}, ends, {0xc03a80, (void *)wordy_folder}, AU(6acda0, AuAny, AuW, AuW), {0x67be80, (void *)&camellia_window<0x67be80, U, U, U, U>}, {0x6a3540, (void *)&camellia_window<0x6a3540, U, U, U, U>}, {0x6ab4e0, (void *)&camellia_window<0x6ab4e0, U, U, U, U>}, {0x69f710, (void *)&camellia_window<0x69f710, U, U>}, AU(67a8c0, AuAny, AuW, AuW), AU(67a8a0, AuAny, AuW, AuW), AU(67a7a0, AuAny, AuW, AuB), AU(67b4b0, AuAny, AuW, AuW, AuB), AU(67b800, AuAny, AuW, AuW, AuB), AU(bd14e0, AuAny, AuW, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(6a2b80, AuAny, AuW, AuW, AuW), AU(6a3120, AuAny, AuW, AuW), {0xa39bb0, (void *)orpine_longer}, AU(6a0b20, AuAny, AuW, AuW), AU(6a0560, AuAny, AuW), AU(6a0040, AuAny, AuW, AuW), hides})), {0x13428c4, 0x10ec9e8, 0x13038dc, 0xf26154, 0x10f2088, 0x10f208c}, 20000},
        });
    }
#endif
