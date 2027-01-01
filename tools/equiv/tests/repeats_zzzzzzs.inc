// An animal born, a guest who watches, a car that goes on, two windows, what is bought, a group, a piece of scenery (forever/src/rewrite/repeats_zzzzzzs.cpp).
#if EQUIV_PART == 1
struct CamelliaTwo { U one[5], other[5]; };
struct CamelliaAsked { U what; CamelliaTwo who; };
static U __thiscall camellia_begins(U self, CamelliaAsked its) { return h6_note<7003570>(self, its.what), rpn_let_go(7003571, its.who.one), rpn_let_go(7003572, its.who.other), dev_next(); }
static void __thiscall camellia_told(U self, CamelliaTwo who) { h6_note<7003573>(self), rpn_let_go(7003574, who.one), rpn_let_go(7003575, who.other); }
static U __thiscall camellia_sound(U room, U a, U b, U what, const U *where, const U *still, U c) {
    h6_note<0x47d160>(a, b, what, c);
    for (U k = 0; k < 3; k++) dev_note(0x47d161, where[k]), dev_note(0x47d162, still[k]);
    return ic_p(0x1a000);
}
static void camellia_sounds(Rng &r) {   // the sound that is made, and how loud its kind is
    *arena<U>(0x1a00c) = ic_p(0x1a100), *arena<U>(0x1a018) = (U)r.range(0, 2), apt_byte(r, 0x1a011, 1), *arena<U>(0x1a044) = wordy_any();
    for (U k = 0; k < 3; k++) rpv_global(0x12f0168 + k * 4) = (U)r.range(0, 1), *(float *)&rpv_global(0x10edd40 + k * 4) = tarragon_float(r, 1);
}
static U __thiscall camellia_has(U **text, const char *what, U from) { return nb_note(0xbd0960, *text), ra_letters(0xbd0960, what), dev_note(0xbd0960, from), dev_next() % 4 ? dev_next() % 5 : ~0u; }
template <U AT> static U *__thiscall camellia_whose(U self, U *to) { return dev_note(AT, self), feels_joined(to, nt_handle(self)); }
// an animal born
static U __fastcall camellia_young(U part, U sex, U a, U b, U c) { return h6_note<0xb415f0>(part, sex, a, b, c), ic_p(0x14800); }
static U __fastcall camellia_family(U species) { return dev_note(0xb53710, species), (const U[]){0, ic_p(0x14800), ic_p(0x15800), ic_p(0x15a00)}[dev_next() % 4]; }
static void camellia_born(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = r.range(0, 2) ? ic_p(0x14000) : 0, rpv_global(0x13ce94c) = 0, rpv_global(0x13cea98) = 1, swift_ref(r, IC_SELF + 0x40, 0x14, ic_p(0x14600), 0, 0), swift_ref(r, IC_SELF + 0x238, 0x14, r.range(0, 5) ? ic_p(0x14700) : 0, 1, 1);
    apt_byte(r, 0x148fe, 1), quick_link(0x14800 + 0x114 - IC_SELF, 0), *arena<U>(0x15c18) = (U)r.range(-3, 40);
    for (U at : {0x14800u, 0x15800u, 0x15a00u}) *arena<U>(at + 0xa4) = (U)r.range(0, 3);
    for (U at : {(U)IC_SELF, 0x14000u, 0x14800u}) *arena<U>(at + 0x104) = wordy_any(), *arena<U>(at + 0x10c) = wordy_any();
    const U many = (U)r.range(1, 5);
    for (U k = 0; k < 6; k++) *arena<U>(0x15000 + k * 0x20) = k == many ? 0 : ic_p(0x15020 + k * 0x20), *arena<U>(0x15008 + k * 0x20) = ic_p(0x15400 + k * 0x40), swift_ref(r, 0x15400 + k * 0x40, 0x14, r.range(0, 5) ? ic_p(0x15600 + k * 8) : 0, 1, 2 + k);
}
// a guest who watches
static void camellia_watches(Rng &r) {
    strewn_args(r, 1), nt_handles(), camellia_sounds(r), *arena<U>(0x60) = ic_p(0x14000), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), rpv_global(0x12f51b4) = 0, rpv_global(0x10edbd8) = (U)r.range(0, 1), rpq_table(IC_SELF, swift_table(1), {{0xe0, (void *)camellia_begins}});
    for (U at : {0x40cu, 0x410u, 0x41cu, 0x420u}) *(float *)&ic_self(at) = tarragon_float(r, 1.2f);
    *(float *)&ic_self(0x438) = tarragon_float(r, 20), ic_self(0x554) = (U)r.range(0, 1), apt_byte(r, IC_SELF + 0x405, 1), apt_byte(r, IC_SELF + 0x120, 1), *arena<uint8_t>(IC_SELF + 0x121) = (uint8_t)r.range(0, 2);
    if (r.range(0, 1)) *(float *)&ic_self(0x40c) = *(float *)&ic_self(0x41c) = 0.85f + tarragon_float(r, 0.1f), *(float *)&ic_self(0x410) = *(float *)&ic_self(0x420) = tarragon_float(r, 0.5f);
    *arena<float>(0x14230) = tarragon_float(r, 3), *arena<float>(0x14234) = tarragon_float(r, 20) - 4, apt_byte(r, 0x1424c, 3), rpq_table(0x14140, swift_table(0), {AUV(0x3c, 7003576, TormentilSeldom, AuW)});
    quick_link(0x47c, 0), ic_self(0x480) = ic_p(0x1c000), *arena<U>(0x1c00c) = aspen_or_none(r, 0x14400), hyssop_class<0x10e80>(r, 0x14400, 2, {}, r.range(0, 3) ? 1 : 0);
    rpv_global(0x10eeefc) = ic_p(0x14900), *arena<U>(0x14908) = (U)(r.range(0, 1) * r.range(1, 99)), rpv_global(0x10eef0c) = ic_p(0x14a00), *arena<U>(0x14a08) = (U)(r.range(0, 3) ? r.range(1, 99) : 0);
}
// a car that goes on
static U __thiscall camellia_piece(U self) { return dev_note(7003577, self), ic_p(0x14000 + dev_next() % 3 * 0x200); }
static void camellia_car(Rng &r) {
    strewn_args(r, 0), nt_handles(), camellia_sounds(r), ic_self(0x21c) = (U)r.range(0, 11), ic_self(0x228) = (U)(r.range(0, 9) ? r.range(0, 3) : r.range(4, 6)), rpv_global(0x12fbb68) = r.next(), rpq_table(IC_SELF, swift_table(1), {AUV(0x1c, 7003578, AuAny, AuW)}), rpq_table(IC_SELF + 0x40, swift_table(2), {{0x94, (void *)camellia_piece}});
    static const U KINDS[] = {0x25, 0x5d, 0x5e, 0x5f, 0x60, 0x5c};
    const U same_kind = (U)r.range(0, 5);
    for (U k = 0; k < 3; k++) {
        const U at = 0x14000 + k * 0x200;
        *arena<U>(at + 0x10) = KINDS[r.range(0, 3) ? same_kind : (U)r.range(0, 5)], *arena<U>(at + 0x18) = r.next(), *arena<U>(at + 0xe4) = (U)r.range(0, 2), *arena<U>(at + 0x98) = (U)r.range(-2, 2), *arena<U>(at + 0xa8) = (U)r.range(-2, 2), *arena<U>(at + 0x8c) = (U)r.range(0, 10), *arena<U>(at + 0x90) = ic_p(0x14800 + k * 0x40);
        for (U i = 0; i < 16; i++) *arena<U>(0x14800 + k * 0x40 + i * 4) = (U)r.range(-2, 3);
    }
    tarragon_ref(r, IC_SELF + 0x1fc, 0, r.range(0, 4) ? 0x15000 : 0), tarragon_ref(r, IC_SELF + 0x94, 1, 0x15100), rpq_table(0x15000, swift_table(0), {AUV(0x34, 7003579, AuAny, AuW, AuW)}), au_floats(r, 0x15220, 0x1522c, 90);
    ic_self(0x398) = aspen_or_none(r, 0x15600), rpq_table(0x15600, swift_table(3), {AUV(0, 7003580, AuAny, AuW, AuW)});
}
// windows
template <U AT, class... A> static U __thiscall camellia_window(U, A... a) { return h6_note<AT>(a...), ic_p(0x14000 + dev_next() % 4 * 0x400); }
static float *__thiscall camellia_size(U self, float *to) { return dev_note(7003581, self), to[0] = rpx_float(), to[1] = rpx_float(), to; }
template <U AT> static U __thiscall camellia_begun(U self, U maker, U **name, U how) { return h6_note<AT>(self, maker, how), nb_note(AT, *name), dev_next(); }
static U *__thiscall camellia_scope(U *to, U maker) { return dev_note(0x41c740, maker), *to = wordy_any(), to; }
static void camellia_windows(Rng &r, U own, U many) {
    strewn_args(r, many), nt_handles(), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(0x15000) : 0, arena<U>(0x60)[1] = r.range(0, 1) ? ic_p(0x15200) : 0, *arena<U>(0x15200) = wordy_any(), rpv_global(own) = ic_p(0x15300), *arena<U>(0x15308) = r.range(0, 2) ? 0xf34420 : 0, apt_byte(r, 0x15004, 1), apt_byte(r, 0x15304, 1);
    for (U k = 0; k < 4; k++) sweetflag_window(r, 0x14000 + k * 0x400), rpq_table(0x14000 + k * 0x400, swift_table(0), {{0x20, (void *)camellia_size}});
}
static void camellia_bin(Rng &r) { camellia_windows(r, 0x130b440, 4), arena<U>(0x60)[3] = ic_p(0x15400), rpv_global(0x10ec9e8) = r.next(), rpv_global(0x10f0708) = r.next(), rpv_global(0x10f0710) = r.next(); }
static U *__thiscall camellia_style_says(U self, U *to, U which) { return h6_note<0x6722d0>(self, which), *to = wordy_any(), to; }
static void camellia_styles(Rng &r) {
    camellia_windows(r, 0x1306018, 3), arena<U>(0x60)[2] = ic_p(0x15400);
    const U many = (U)r.range(1, 7), none = 0x16480;
    *arena<U>(0x16410) = ic_p(0x16500), *arena<U>(0x16414) = many, *arena<U>(0x15470) = (U)r.range(0, (int)many - 1), *arena<U>(none) = 100, *arena<U>(none + 4) = 0, *arena<U>(none + 0xc) = ic_p(none + 0x10), *arena<U>(none + 0x10) = 0;
    for (U k = 0; k < 7; k++) *arena<U>(0x16500 + k * 0x4c) = r.range(0, 2) ? wordy_any() : ic_p(none), *arena<U>(0x16000 + k * 4) = wordy_any();
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 0x400 + 0x104 + 0x1c8) = ic_p(0x16000);
}
// what a guest buys
static U __thiscall camellia_costs(U self, U who, U stall, U *cost) { return h6_note<7003582>(self, who, stall, *cost), *cost = dev_next(), dev_next() % 4 ? dev_next() : 0; }
static U __thiscall camellia_free(U self, U who, U what, uint8_t *is_free) { return h6_note<7003583>(self, who, what, *is_free), *is_free = (uint8_t)dev_next(), BasilMostly::out(0); }
static U __thiscall camellia_paid(U stall, U what, U is_free) { return h6_note<0x58fc90>(stall, what, is_free & 0xff), dev_next(); }
static U __thiscall camellia_bought(U stall, U what, U cost, const U *where) { return h6_note<0x4bf020>(stall, what, cost), dev_note(0x4bf021, where[0]), dev_note(0x4bf021, where[1]), dev_note(0x4bf021, where[2]), dev_next(); }
static U __thiscall camellia_list(U self, U which) { return h6_note<0x6c8160>(self, which), ic_p(0x14c00 + dev_next() % 2 * 0x80); }
static void camellia_buys(Rng &r) {
    strewn_args(r, 1), nt_handles(), camellia_sounds(r), ic_self(0x194) = (U)(r.range(0, 7) ? r.range(0, 2) : 3), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), *(float *)&ic_self(0xbc) = tarragon_float(r, 9), quick_link(0x528, 0), quick_link(0x53c, 1), ic_self(0x518) = ic_p(0x1c000), ic_self(0x52c) = ic_p(0x1c040), ic_self(0x540) = ic_p(0x1c080);
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 9) ? ic_p(0x14000 + k * 0x400) : 0;
    rpq_table(0x14000, swift_table(0), {AUV(0x84, 7003584, AuUpTo<2>, AuW)}), rpq_table(0x14800, swift_table(1), {{0x104, (void *)camellia_costs}, {0x100, (void *)camellia_free}}), rpq_table(0x15000, swift_table(3), {{0x50, (void *)camellia_told}});
    *arena<U>(0x14c44) = 2, *arena<U>(0x14cc4) = (U)r.range(0, 3), rpv_global(0x1305dd8) = aspen_or_none(r, 0x15400), rpv_global(0x1305e20) = r.next(), rpv_global(0x13060b8) = r.range(0, 1) * r.next(), rpv_global(0x13021e4) = r.next(), rpv_global(0x12fe098) = r.next();
}
// what a group does next
enum : U { CAMELLIA_GUESTS = 0x16400, CAMELLIA_GUEST = 0x600 };
static U __thiscall camellia_one(U self, U which) { return h6_note<0x773710>(self, which), ic_p(CAMELLIA_GUESTS + which % 4 * CAMELLIA_GUEST); }
static void camellia_group(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x130654c) = 0, rpv_global(0x12f4c64) = 1, *(float *)&rpv_global(0x10ef8b8) = tarragon_float(r, 3), ic_self(0x48) = (U)r.range(1, 4), ic_self(0x60) = ic_p(0x16000), ic_self(0xdc) = (U)r.range(0, 9), ic_self(0xe0) = (U)r.range(0, 1), apt_byte(r, IC_SELF + 0x1a1, 1);
    const auto seen = [&r] { return r.range(0, 1) ? 0 : ic_p(0x19000 + (U)r.range(0, 1) * 0x100); };
    quick_link(0x1a4, 0), swift_ref(r, IC_SELF + 0x1a4, 0x14, seen(), 1, 0), ic_self(0x50) = ic_p(0x16100), ic_self(0x148) = ic_p(0x15000), *arena<U>(0x1500c) = aspen_or_none(r, 0x15800), rpq_table(0x15800, swift_table(3), {AUV(0, 7003585, AuAny, AuW, AuW)});
    for (U k = 0; k < 4; k++) {
        const U at = CAMELLIA_GUESTS + k * CAMELLIA_GUEST;
        *arena<U>(0x16004 + k * 0x14) = ic_p(0x16100 + k * 0x40), *arena<U>(0x1610c + k * 0x40) = ic_p(at), hyssop_class<0x10e80>(r, at, 1, {}, 1), *arena<U>(at + 0xb8) = (U)r.range(1, 0x40), *arena<float>(at + 0xbc) = tarragon_float(r, 20);
        quick_link(at + 0x55c - IC_SELF, k + 1), swift_ref(r, at + 0x55c, 0x14, seen(), 1, k + 1);
    }
}
// a piece of scenery in the ground
static U *__thiscall camellia_place(U self, U *to, U which) { h6_note<7003586>(self, which); for (U k = 0; k < 16; k++) to[k] = dev_next(); return to; }
static void __fastcall camellia_square(U x, U z, U i, U row, U *to_x, U *to_z, U way, U shape) { h6_note<0x8275d0>(x, z, i, row, way, shape), *to_x = dev_next() % 9, *to_z = dev_next() % 9; }
static void __thiscall camellia_corners(U self, U *low, U *high) { h6_note<0x48caf0>(self, low[3], high[3]); for (U k = 0; k < 3; k++) low[k] = dev_next(), *(float *)&high[k] = (float)(dev_next() % 400) / 10; }
static U __thiscall camellia_way(U ways, U x, U z, const float *pieces) { return h6_note<0x48c620>(ways, x, z, *(const U *)pieces), dev_note(0x48c621, *(const U *)&pieces[10]), dev_note(0x48c622, *(const U *)&pieces[11]), dev_next(); }
static void camellia_scenery(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x130ab8c) = 1, rpv_global(0x1310ef8) = r.next(), rpv_global(0x12f4634) = aspen_or_none(r, 0x14d00), rpv_global(0x1311650) = aspen_or_none(r, AU_A), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(0x15000), *arena<uint8_t>(0x15004) = (uint8_t)r.range(1, 9), *arena<uint8_t>(0x15005) = (uint8_t)r.range(1, 9), *arena<U>(0x15024) = ic_p(0x15100);
    const float low = tarragon_float(r, 40), spread = tarragon_float(r, 40);
    for (U k = 0; k < 0x900; k += 4) *arena<float>(0x15100 + k) = low + tarragon_float(r, spread);
    ic_self(0x7c) = r.next(), ic_self(0x190) = (U)r.range(-1, 3), swift_ref(r, IC_SELF + 0x174, 0x14, r.range(0, 4) ? ic_p(0x14000) : 0, 1, 0), ic_self(0x84) = ic_p(0x14400), *arena<U>(0x14414) = r.next(), rpq_table(0x14408, swift_table(0), {{8, (void *)camellia_place}}), ic_self(0x9c) = ic_p(0x14600), ic_self(0x58) = r.next(), apt_byte(r, IC_SELF + 0x78, 1);
    ic_self(0xa0) = (U)r.range(0, 6), ic_self(0xa4) = (U)r.range(0, 6), ic_self(0xa8) = (U)r.range(-20, 90), ic_self(0xac) = (U)r.range(0, 3), ic_self(0xbc) = ic_p(0x1c000), *arena<U>(0x1c00c) = aspen_or_none(r, 0x14b00), rpq_table(0x14b00, swift_table(3), {AUV(4, 7003587, AuAny, AuW)});
    *arena<U>(0x14610) = (U)r.range(0, 4), *arena<U>(0x14614) = (U)r.range(0, 4), *arena<U>(0x14618) = ic_p(0x14700), *arena<U>(0x14648) = r.range(0, 2) ? 0x2b : r.next(), *arena<U>(0x14664) = r.range(0, 2) ? 0xf34420 : 0, *arena<U>(0x14570) = (U)r.range(0xe, 0x13);
    for (U k = 0; k < 16; k++) *arena<U>(0x14700 + k * 0x14) = r.next(), *arena<U>(0x14704 + k * 0x14) = (U)r.range(-30, 60), *arena<U>(0x14708 + k * 0x14) = (U)r.range(-30, 60);
}
// the window of shots
struct CamelliaPicture { U which, words[7]; };
static U __thiscall camellia_shown(U self, CamelliaPicture its) { h6_note<0x48cb60>(self, its.which); for (U k = 0; k < 7; k++) dev_note(0x48cb61, its.words[k]); return dev_next(); }
static U *__thiscall camellia_picture(U *to, U from) { dev_note(0xbd1800, from); for (U k = 0; k < 7; k++) to[k] = dev_next(); return to; }
static U __thiscall camellia_line(U room, U own, U **name, U looks) { return h6_note<0x6aae60>(room, own, looks), nb_note(0x6aae60, *name), room; }
static U __thiscall camellia_based(U self, U maker, U **name) { return h6_note<0x65a2d0>(self, maker), nb_note(0x65a2d0, *name), dev_next(); }
static void camellia_shots(Rng &r) {
    camellia_windows(r, 0x1341820, 2), rpv_global(0x1341828) = r.next(), rpv_global(0x12fed48) = r.range(0, 2) ? 0xf2dc58 : 0, rpv_global(0x12f87c4) = r.next(), rpv_global(0x12f83f0) = ic_p(0x15400), rpv_global(0x10f0e40) = r.next(), sweetflag_window(r, 0x15400), sweetflag_window(r, IC_SELF);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 0x400 + 0x104 + 0x1c8) = ic_p(0x16000);
    *arena<U>(0x16000) = wordy_any();
}
// a guest in a group
static U __fastcall camellia_first(U group) { return dev_note(0x772b50, group), dev_next() % 2 ? ic_p(IC_SELF) : ic_p(CAMELLIA_GUESTS); }
static U __fastcall camellia_to(U group) { return dev_note(0x772f70, group), (const U[]){0, ic_p(0x14900), ic_p(0x14a00), ic_p(0x14a00)}[dev_next() % 4]; }
static void __thiscall camellia_where(U self, U who, U *to) { h6_note<0x774010>(self, who, to[3]), to[0] = dev_next(), to[1] = dev_next(), to[2] = dev_next(); }
static void camellia_class_of(Rng &r, U handle_at, U global, bool there) { *arena<U>(handle_at) = ic_p(0x15000), *arena<U>(0x1500c) = there ? ic_p(0x15200) : 0, rpv_global(global) = 0, hyssop_class<0x10e80>(r, 0x15200, 2, {}, 1); }
static void camellia_grouped(Rng &r) {
    strewn_args(r, 0), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), camellia_class_of(r, IC_SELF + 0x4f0, 0x1306920, true), *arena<U>(0x152e4) = r.range(0, 4) ? 0 : 1, *arena<U>(0x15248) = (U)r.range(0, 4), ic_self(0x190) = r.range(0, 19) ? 0x10 : 0x11, ic_self(0x194) = (U)r.range(0, 7);
    quick_link(0x1bc, 0), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), rpv_global(0x130625c) = aspen_or_none(r, 0x14800), ic_self(0xb8) = (U)r.range(1, 0x40), *(float *)&ic_self(0xbc) = tarragon_float(r, 20), *(float *)&ic_self(0x118) = tarragon_float(r, 2);
    for (U k = 0; k < 4; k++) *arena<U>(CAMELLIA_GUESTS + k * CAMELLIA_GUEST + 0x190) = r.range(0, 9) ? 0x10 : 6, *arena<U>(CAMELLIA_GUESTS + k * CAMELLIA_GUEST + 0x194) = r.range(0, 9) ? 0 : 3;
}
// a keeper at work
static void __thiscall camellia_place_of(U self, U a, U *at, U *along, U b, U c) { h6_note<0xbcc740>(self, a, at[3], along[3], b, c); for (U k = 0; k < 3; k++) *(float *)&at[k] = rpx_float(), *(float *)&along[k] = rpx_float(); }
static void __thiscall camellia_square_at(U grid, U x, U z, uint8_t *to_x, uint8_t *to_z) { h6_note<0x8bcc90>(grid, x, z), *to_x = (uint8_t)dev_next(), *to_z = (uint8_t)dev_next(); }
static void camellia_keeper(Rng &r) {
    strewn_args(r, 0), nt_handles(), *arena<float>(0x60) = tarragon_float(r, 1), quick_link(0x1bc, 0), camellia_class_of(r, IC_SELF + 0x1c0, 0x13d01dc, r.range(0, 7)), ic_self(0x194) = (U)r.range(5, 11), ic_self(0x51c) = (U)r.range(0, 3), ic_self(0xb8) = (U)r.range(0x152, 0x156), *(float *)&ic_self(0xbc) = tarragon_float(r, 9), ic_self(0x608) = (U)r.range(0, 4);
    au_floats(r, 0x15660, 0x156a0, 9), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 90), rpv_global(0x13d0038) = aspen_or_none(r, 0x15800), rpq_table(0x15800, swift_table(3), {AUV(0x18, 7003590, AuAny, AuW, AuIn<3>), AUV(0x14, 7003591, AuAny, AuW, AuIn<3>), AUV(0, 7003592, BasilSo, AuW, AuW, AuW, AuW, AuW, AuW)}), apt_byte(r, 0x1592c, 1);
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
            {0xb41870, camellia_born, [](void *fn) { return ((U(__fastcall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, wordy_texts({chance, handle, unlinked, room, {0xb415f0, (void *)camellia_young}, AU(b39260, AuAny, AuW), AUF(b346b0, AuAny, AuW, AuX), AUF(b557d0, AuAt<0x15d00>, AuW, AuW, AuW), AUF(b552a0, AuAt<0x15d00>, AuW, AuW, AuW), {0xb36950, (void *)&auc_assigned<0xb36950>}, AU(b37ca0, AuAny, AuW), AU(b53830, AuMaybe<0x15000>, AuW), {0xb53710, (void *)camellia_family}, {0xbd0960, (void *)camellia_has}, AU(b36e30, AuAt<0x15c00>, AuW)}), {0x13ce94c, 0x13cea98}, 40000},
            {0x769180, camellia_watches, given, wordy_texts({all_there, chance, handle, let_go, {0x805750, (void *)feels_none}, {0x42e030, (void *)feels_empty}, {0x40f6e0, (void *)feels_of}, AU(7c31e0, AuAny, AuW, AuW, AuW), AU(759690, AuAny, AuW, AuW, AuW), {0x47d160, (void *)camellia_sound}, AU(ce4770, AuAny, AuW, AuW), AU(762860, AuAny, AuW, AuIn<2>)}), {0x12f51b4, 0x10edbd8, 0x10eeefc, 0x10eef0c, 0x12f0168, 0x12f016c, 0x12f0170, 0x10edd40, 0x10edd44, 0x10edd48}, 60000},
            {0x5c9a90, camellia_car, nothing, wordy_texts({all_there, AU(5c9640, AuAny, AuW, AuW), AU(5c7000, AuMaybe<0x15400>, AuW), AU(5c6180, BasilMostly, AuW), AU(50ade0, AuMaybe<0x15000>, AuW), AU(41b040, AuAt<0x15100>, AuW), AU(563870, AuAny, AuW), AU(56a150, AuAny, AuW), {0x47d160, (void *)camellia_sound}, AU(ce4770, AuAny, AuW, AuW)}), {0x12fbb68, 0x12f0168, 0x12f016c, 0x12f0170, 0x10edd40, 0x10edd44, 0x10edd48}, 60000},
            {0x819f90, camellia_bin, answers_four, wordy_texts(with(joins, {alloc, called, ref_gone, tipped, listens, {0x41c740, (void *)camellia_scope}, {0x63b780, (void *)&camellia_begun<0x63b780>}, {0x6ab4e0, (void *)&camellia_window<0x6ab4e0, U, U, U, U>}, {0x6a3540, (void *)&camellia_window<0x6a3540, U, U, U, U>}, {0x6ab2a0, (void *)&camellia_window<0x6ab2a0, U, U, U>}, AU(6a3120, AuAny, AuW, AuW), AU(6a2b80, AuAny, AuW, AuW, AuW), AU(819b70, AuAny, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), {0xbcdfc0, (void *)re_alloc}})), {0x130b440, 0x10ec9e8, 0x10f0708, 0x10f0710}, 10000},
            {0x7f55a0, camellia_buys, given, wordy_texts({all_there, chance, handle, let_go, no_handle, unlinked, AU(436660, AuMaybe<0x14000>, AuW), AU(4b8610, AuMaybe<0x14000>, AuW), AU(58fa50, AuMaybe<0x14400>, AuW), AU(40da20, AuMaybe<0x14800>, AuW), AUC(6c1da0, AuAt<0x15400>), {0x47d160, (void *)camellia_sound}, AU(ce4770, AuAny, AuW, AuW), {0x4bf020, (void *)camellia_bought}, AU(7cd220, AuAny, AuW, AuW, AuW), AU(a301b0, AuUpTo<2>, AuW), {0x58fc90, (void *)camellia_paid}, {0x7f4a40, (void *)&camellia_whose<0x7f4a40>}, {0x7f4a80, (void *)&camellia_whose<0x7f4a80>}, AU(6c8110, AuUpTo<3>, AuW), {0x6c8160, (void *)camellia_list}, AU(6c80c0, AuUpTo<3>, AuW, AuW), AU(6c8180, AuAt<0x15000>, AuW, AuW, AuW), AU(6e9d70, AuAny, AuW, AuW), AU(6e9ab0, AuAny, AuW), AU(6e99b0, AuUpTo<3>, AuW, AuW, AuW), AU(6e9a40, AuAt<0x15000>, AuW, AuW, AuW, AuW)}), {0x1305dd8, 0x1305e20, 0x13060b8, 0x13021e4, 0x12fe098, 0x12f0168, 0x12f016c, 0x12f0170, 0x10edd40, 0x10edd44, 0x10edd48}, 60000},
            {0x6de470, camellia_styles, answers_three, wordy_texts(with(with(makers, joins), {all_there, {0xbcdfd0, (void *)re_alloc}, ref_gone, tipped, child, window_title, {0x41c740, (void *)camellia_scope}, {0x6d4c10, (void *)&camellia_begun<0x6d4c10>}, AU(6af6c0, AuAny, AuW, AuW), {0x69f710, (void *)&camellia_window<0x69f710, U, U>}, AU(6af710, AuAny, AuW, AuW, AuW), {0x6ab4e0, (void *)&camellia_window<0x6ab4e0, U, U, U, U>}, {0x6a8d00, (void *)&camellia_window<0x6a8d00, U, U, U>}, AUC(8839b0, AuAt<0x16400>), AU(6a0b20, AuAny, AuW, AuW), {0x6722d0, (void *)camellia_style_says}, AU(6a0560, AuAny, AuW), AU(6a0040, AuAny, AuW, AuW), AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6a8350, AuAny, AuW, AuW, AuW, AuW), AU(6a8380, AuAny, AuW, AuW), AU(6a7910, AuAny, AuW, AuW, AuW)})), {0x1306018}, 10000},
            {0x782d10, camellia_group, nothing, {chance, handle, let_go, no_handle, AU(77abe0, AuAny, AuW), AU(777990, BasilSo, AuW, AuW), AU(7778e0, BasilSo, AuW, AuW), AU(77b750, AuAny, AuW, AuW), AU(778580, TormentilSeldom, AuW, AuW), AU(772de0, AuMaybe<0x15400>, AuW), AU(7597d0, BasilSo, AuW, AuW), AU(782430, AuAny, AuW, AuW), AU(758dc0, AuAny, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(77bf40, BasilSo, AuW), AU(772eb0, BasilSo, AuW, AuW), AU(780070, BasilSo, AuW), {0x773710, (void *)camellia_one}, AU(77b820, BasilSo, AuW, AuW), AU(77be30, BasilSo, AuW, AuW), AU(7e5190, AuAny, AuW, AuW), AU(780b90, AuAny, AuW, AuW), AU(7790f0, AuAny, AuW)}, {0x130654c, 0x12f4c64, 0x10ef8b8}, 100000},
            {0x82b5c0, camellia_scenery, nothing, wordy_texts({all_there, known, ground, ground_ready, finds, found_gone, ways_made, AU(828cb0, AuAny, AuW), AU(827b40, AuAny, AuW), AU(82b350, AuAny, AuW), AU(876660, AuAny, AuW, AuW), AUC(841750, AuAny), AU(840620, AuAny, AuW, AuW), AUC(440fd0, AuAt<0x14500>), {0x8275d0, (void *)camellia_square}, {0x48c620, (void *)camellia_way}, {0x48caf0, (void *)camellia_corners}, {0xbd0960, (void *)camellia_has}, AU(861050, AuAny, AuW, AuW), AU(8bc480, BasilSo, AuW), AU(8bc450, AuAny, AuW, AuW), AU(82a890, AuAny, AuW)}), {0x130ab8c, 0x1310ef8, 0x12f4634, 0x1311650}, 20000},
            {0x9dc0d0, camellia_shots, answers_two, wordy_texts(with(joins, {all_there, array, ref_gone, tipped, icon, child, {0x41c740, (void *)camellia_scope}, {0x65a2d0, (void *)camellia_based}, {0x6ab2a0, (void *)&camellia_window<0x6ab2a0, U, U, U>}, {0x69f710, (void *)&camellia_window<0x69f710, U, U>}, {0x6a8d00, (void *)&camellia_window<0x6a8d00, U, U, U>}, {0x6ab4e0, (void *)&camellia_window<0x6ab4e0, U, U, U, U>}, {0x67be80, (void *)&camellia_window<0x67be80, U, U, U, U>}, {0x6aae60, (void *)camellia_line}, {0x48cb60, (void *)camellia_shown}, {0xbd1800, (void *)camellia_picture}, AU(6a0b20, AuAny, AuW, AuW), AU(6a0560, AuAny, AuW), AU(6a0040, AuAny, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW), AU(67b800, AuAny, AuW, AuW, AuW), AU(6a8350, AuAny, AuW, AuW, AuW, AuW), AU(6a8380, AuAny, AuW, AuW), AU(6a7b70, AuAny, AuW, AuW), AU(6a7910, AuAny, AuW, AuW, AuW), AU(9db4c0, AuAny, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), hides})), {0x1341820, 0x1341828, 0x12fed48, 0x12f87c4, 0x12f83f0, 0x10f0e40}, 10000},
            {0x769df0, camellia_grouped, given, wordy_texts(with(joins, {all_there, known, handle, let_go, no_handle, number, room, paths_made, AU(772f40, BasilSo, AuW, AuW), AU(758e60, AuAny, AuW, AuW), AU(780b90, AuAny, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), {0x772b50, (void *)camellia_first}, {0x773710, (void *)camellia_one}, AU(782d10, AuAny, AuW), AU(760810, AuAny, AuW), AU(7c3100, AuAny, AuW), AU(7c4970, AuUpTo<4>, AuW, AuW), AU(7776e0, AuAny, AuW, AuW, AuW), AU(772d90, BasilSo, AuW, AuW), AU(772c40, AuAny, AuW, AuW), AU(7771f0, AuAny, AuW, AuW), AU(71b370, AuMaybe<0x14900>, AuW, AuIn<3>, AuW), {0x772f70, (void *)camellia_to}, AU(726930, AuAny, AuW, AuIn<3>), AU(7c9e60, BasilSo, AuW, AuW), AU(7597d0, BasilSo, AuW, AuW), AU(774340, AuAny, AuW), {0x774010, (void *)camellia_where}, AU(7c2ac0, BasilSo, AuW, AuIn<3>, AuW), AU(7c2f90, AuAny, AuW), AU(77faf0, AuAny, AuW, AuW, AuW)})), {0x1306920, 0x130625c}, 60000},
            {0x73fa60, camellia_keeper, given, {known, handle, let_go, no_handle, AU(73cc10, TormentilSeldom, AuW, AuW), AU(73e6b0, AuMaybe<0x15200>, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW), AU(b88030, AuAny, AuW, AuW, AuW), AU(b856e0, AuMaybe<0x15400>, AuW, AuW), AU(b87eb0, AuAt<0x15600>, AuW), {0xbcc740, (void *)camellia_place_of}, {0xbed6e0, (void *)&betony_square<0xbed6e0>}, AUC(b0e190, AuAt<0x15700>), AUC(b79110, AuAt<0x15800>), AUC(40a090, AuAt<0x15900>), {0x8bcc90, (void *)camellia_square_at}, AUF(73cbe0, AuAny, AuW, AuW, AuIn<3>), AU(b0e0d0, AuAny, AuW), AU(b885c0, AuAny, AuW, AuW), AU(7c4970, AuUpTo<4>, AuW, AuW), AU(b8de50, AuAny, AuW, AuW, AuW), AU(b88850, AuUpTo<6>, AuW), AU(b88110, BasilSo, AuW, AuW), AU(b88680, AuAny, AuW, AuW)}, {0x13d01dc, 0x13d0038}, 60000},
        });
    }
#endif
