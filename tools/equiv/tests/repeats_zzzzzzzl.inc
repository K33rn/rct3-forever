// Windows laid out, colours mixed, a light within bounds, a show's guests, a train told where it is, a splash, a score, people who meet (forever/src/rewrite/repeats_zzzzzzzl.cpp).
#if EQUIV_PART == 1
static void vetch_sides(Rng &r, U window) { au_floats(r, window + 0x7c, window + 0x8c, 300); }
static U __thiscall vetch_rect(float *to, const float *from) { for (U k = 0; k < 4; k++) dev_note(0xbe7450, from[k]), to[k] = from[k]; return dev_next(); }
#define VETCH_PUT AU(6afaf0, AuAny, AuW, AuIn<4>), AU(6afd40, AuAny, AuW, AuIn<4>), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>)
// a table
static void vetch_table(Rng &r) {
    strewn_args(r, 0), rpq_table(IC_SELF, swift_table(0), {AUV(0x20, 7004084, AuAny, AuW, AuOut<2>)});
    ic_self(0xd8) = (U)r.range(0, 4), ic_self(0xdc) = (U)r.range(0, 4), ic_self(0xe0) = ic_p(0x14000), ic_self(0xe8) = ic_p(0x15000), ic_self(0xec) = ic_p(0x15100), ic_self(0xf0) = r.range(0, 1) ? ic_p(0x15200) : 0;
    for (U k = 0; k < 16; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 4), *arena<U>(0x14100 + k * 4) = ic_p(0x16000 + k * 0x100), vetch_sides(r, 0x16000 + k * 0x100);
}
// colours
static U __fastcall vetch_known(U look) { return dev_note(0xac7490, look), dev_next() % 8 ? ic_p(0x14000 + dev_next() % 3 * 0x100) : 0; }
static void vetch_colours(Rng &r) { strewn_args(r, 2), *arena<float>(0x68) = r.range(0, 5) ? r.real(0, 1) : r.real(-1, 3); }
// lines
static void vetch_lines(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13037e0) = ic_p(0x14000), au_floats(r, 0x14004, 0x1400c, 30), au_floats(r, IC_SELF + 0x19c, IC_SELF + 0x1b0, 20), au_floats(r, IC_SELF + 0x1b8, IC_SELF + 0x1c0, 200), vetch_sides(r, IC_SELF);
    ic_self(0x164) = ic_p(0x14100), ic_self(0x168) = ic_p(0x14300), ic_self(0x170) = (U)r.range(0, 4);
    ic_self(0x1c8) = ic_p(0x14400);
    for (U k = 0; k < 4; k++) *arena<U>(0x14400 + k * 4) = wordy_any();
}
// a view
static void vetch_view(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13d0db8) = ic_p(0x14000), rpv_global(0x13429a8) = aspen_or_none(r, 0x14200), apt_set(IC_SELF + 0x3a7, (uint8_t)r.range(0, 1));
    au_floats(r, IC_SELF + 0x360, IC_SELF + 0x36c, 1500), *arena<float>(IC_SELF + 0x3b0) = r.range(0, 2) ? r.real(-5, 1500) : r.real(-1, 3);
    if (r.range(0, 9) == 0) ic_self(0x360 + (U)r.range(0, 2) * 4) = 0x7fc00000;
    if (r.range(0, 9) == 0) ic_self(0x3b0) = 0x7fc00000;
    rpq_table(0x14000, swift_table(0), {AUV(0xcc, 7004085, AuAt<0x14100>, AuW)}), rpq_table(0x14100, swift_table(1), {AUV(4, 7004086, AuUpTo<2000>, AuW), AUV(8, 7004087, AuUpTo<2000>, AuW)});
    ic_self(0x3b4) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) ic_self(0x3b8 + k * 4) = ic_p(0x14800 + k * 0x40), rpq_table(0x14800 + k * 0x40, swift_table(2), {AUV(4, 7004088, AuAny, AuW)});
}
// what is over a place
static U __thiscall vetch_square(U self, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(self, x, z), *column = (uint8_t)(dev_next() % 6), *row = (uint8_t)(dev_next() % 6), dev_next(); }
static void vetch_over(Rng &r) {
    strewn_args(r, 0), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14040), au_floats(r, 0x14000, 0x1400c, 10), *arena<U>(0x14a54) = ic_p(0x14c00), apt_set(0x14c04, (uint8_t)6), *arena<U>(0x14c24) = ic_p(0x15000), au_floats(r, 0x15000, 0x15360, 10);
    ic_self(0x328) = ic_p(0x14100), *arena<float>(0x14124) = r.real(0, 20), rpv_global(0x133a158) = 2;
    *arena<U>(0x16114) = ic_p(0x16140), *arena<U>(0x16118) = 4, *arena<U>(0x16148) = ic_p(0x16180), *arena<U>(0x16190) = 0x10;
    const U many = (U)r.range(0, 4);
    ic_self(0x6c) = ic_p(0x14200);
    for (U k = 0; k <= many; k++) {
        const U node = 0x14200 + k * 0x10, its = 0x14300 + k * 0x20, thing = 0x17000 + k * 0x200;
        *arena<U>(node) = k < many ? ic_p(node + 0x10) : 0, *arena<U>(node + 8) = ic_p(its), *arena<U>(its + 4) = ic_p(0x14500 + k * 0x20), *arena<U>(0x1450c + k * 0x20) = ic_p(thing);
        rpq_table(thing, swift_table(0), {AUV(4, 7004089, AuAt<0x16100>, AuW)}), *arena<U>(its + 0x14) = ic_p(thing + 0x10), apt_set(its + 0x18, (uint8_t)r.range(0, 1));
    }
}
// those who look
struct VetchRef { U words[5]; };
static void vetch_unlinked(const volatile U *ref) {
    dev_note(7004090, ref[0]), dev_note(7004090, h6_at((void *)(uintptr_t)ref[1])), dev_note(7004090, ref[4] == (U)(uintptr_t)ref);
    ((volatile U *)(uintptr_t)ref[2])[1] = ref[3], ((volatile U *)(uintptr_t)ref[3])[0] = ref[2];
}
static U __thiscall vetch_thinks(U self, U what, VetchRef one, VetchRef other) { return h6_note<7004091>(self, what), vetch_unlinked(one.words), vetch_unlinked(other.words), dev_next(); }
static void vetch_people(Rng &r) {
    strewn_args(r, 0), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(0, 6), ic_self(0x110) = ic_p(0x14100), au_floats(r, 0x14150, 0x1415c, 20), *arena<float>(IC_SELF + 0x108) = r.real(-10, 0), *arena<float>(IC_SELF + 0x10c) = r.real(0, 10);
    for (U k = 0; k < 6; k++) {
        const U its = 0x15000 + k * 0x200;
        *arena<U>(0x14000 + k * 4) = ic_p(its), rpq_table(its, swift_table(0), {{0xe0, (void *)vetch_thinks}}), au_floats(r, its + 0x70, its + 0x7c, 1), au_floats(r, its + 0x80, its + 0x8c, 8);
    }
}
// kinds
template <class... A> static U *__thiscall vetch_named(U self, U *to, U i) { return h6_note<0x6722d0>(self, i), *to = wordy_any(), to; }
static U __thiscall vetch_label(U *room, U a, U b, U style) { return h6_note<0x6ab2a0>((U)(uintptr_t)room, a, b, style), room[0x114 / 4] = wordy_any(), (U)(uintptr_t)room; }
static float __stdcall vetch_hue(U colour) { return dev_note(0x6b5b90, colour), rpx_float(); }
static void vetch_kinds(Rng &r) {
    strewn_args(r, 0), ic_self(0xd4) = r.range(0, 9) ? 2 : (U)r.range(0, 3), *arena<U>(0x140c8) = (U)r.range(0, 9), *arena<U>(0x14210) = ic_p(0x15000);
    ic_self(0x118) = ic_p(0x14300), *arena<U>(0x14300) = ic_p(0x14320), *arena<U>(0x14304) = ic_p(0x14320), *arena<U>(0x14320) = ic_p(0x14300), *arena<U>(0x14324) = ic_p(0x14300);
}
// a train
static void __fastcall vetch_back(U self) { dev_note(0x569e50, self), ((float *)(uintptr_t)self)[0x68 / 4] = rpx_float(); }
static void vetch_train(Rng &r) {
    strewn_args(r, 1), nt_handles(), *arena<U>(0x60) = ic_p(0x14000), *arena<U>(0x14010) = (U)r.range(1, 3), *arena<float>(0x14014) = r.real(0, 150), *arena<U>(0x64) = (U)(r.range(0, 2) == 0);
    au_floats(r, IC_SELF + 0x68, IC_SELF + 0x74, 200), *arena<float>(IC_SELF + 0x6c) = r.range(0, 2) ? r.real(0, 30) : r.real(0, 200), apt_set(IC_SELF + 0x7c, (uint8_t)r.range(0, 1)), apt_set(0x14409, (uint8_t)r.range(1, 4)), *arena<U>(0x1453c) = (U)r.range(0, 1);
    if (r.range(0, 3) == 0) *arena<float>(0x14014) = (float)r.range(2, 60), *arena<float>(IC_SELF + 0x68) = *arena<float>(0x14014) - (float)r.range(0, 1);   // (just at the end)
}
// under the mouse
static U __fastcall vetch_under(float *spot, const float *mouse) { dev_note(0x474d20, ((U *)spot)[3]), dev_note(0x474d20, mouse[0]), dev_note(0x474d20, mouse[1]); for (U k = 0; k < 4; k++) spot[k] = rpx_float(); return dev_next() % 5 ? ic_p(0x14000) : 0; }
static U *__thiscall vetch_said(U self, U *to, const U *spot) { h6_note<7004092>(self, spot[0], spot[1], spot[2], spot[3]), *to = wordy_any(), *arena<U>(0x1d200) = wordy_any(); return dev_next() & 1 ? to : arena<U>(0x1d200); }
static U __thiscall vetch_sized(U self, float *least, float *most) { dev_note(0x48caf0, self); for (float *to : {least, most}) { dev_note(0x48caf0, ((U *)to)[3]); for (U k = 0; k < 3; k++) to[k] = rpx_float(); } return dev_next(); }
static U __thiscall vetch_says(U self, U **text) { return dev_note(0x42aee0, self), nb_note(0x42aee0, *text), dev_next(); }
static void vetch_mouse(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14900), au_floats(r, 0x14900, 0x14908, 900), rpv_global(0x12f83f0) = r.next(), rpv_global(0x12f0088) = 1, rpv_global(0x12f464c) = 3, ic_self(0x128) = wordy_any(), ic_self(0x140) = ic_p(0x14a00), vetch_sides(r, 0x14a00);
    rpq_table(0x14000, swift_table(0), {AUV(4, 7004093, AuAt<0x14100>, AuW)}), rpq_table(0x14040, swift_table(1), {{0x14, (void *)vetch_said}});
    *arena<U>(0x14114) = ic_p(0x14140), *arena<U>(0x14118) = (U)r.range(r.range(0, 3) ? 4 : 0, 4);
    for (U k = 0; k < 4; k++) *arena<U>(0x14140 + k * 4) = r.range(0, 3) ? ic_p(0x14180 + k * 0x20) : 0, *arena<U>(0x14190 + k * 0x20) = k == 1 ? 0x40 : 0x80;
}
// a splash
static void vetch_splash(Rng &r) {
    strewn_args(r, 2), *arena<U>(0x60) = ic_p(0x14000), au_floats(r, 0x14000, 0x1400c, 90), rpv_global(0x133a380) = r.next(), rpv_global(0x133a0f4) = r.next(), rpv_global(0x13429a8) = aspen_or_none(r, 0x14200), *arena<U>(0x14248) = aspen_or_none(r, 0x14600), *arena<U>(0x15048) = aspen_or_none(r, 0x14600);
    for (U at : {0x14760u, 0x14560u, 0x15360u}) { au_floats(r, at, at + 0xc, 90); if (r.range(0, 5) == 0) for (U k = 0; k < 12; k += 4) *arena<U>(at + k) = *arena<U>(0x14000 + k); }
    ic_self(0x18c) = r.range(0, 7) ? (U)r.range(2, 3) : (U)r.range(0, 5), ic_self(0x30) = r.range(0, 1) ? ~0u : r.next();
}
// a score
static void vetch_score(Rng &r) { strewn_args(r, 0); for (U k = 0; k < 27; k++) ic_self(0x108 + k * 4) = (U)(r.range(0, 3) ? r.range(-2, 30) : r.range(-20, 90)); }
// a picture blurred
static U __thiscall vetch_triangle(float *to, const float *first, const float *across, const float *along) { for (const float *its : {first, across, along}) for (U k = 0; k < 2; k++) dev_note(0xc1c2e0, its[k]); for (U k = 0; k < 6; k++) to[k] = rpx_float(); return dev_next(); }
static U __thiscall vetch_closed(U self) { dev_note(7004094, self); for (U k = 0; k < 45; k++) dev_note(7004094, *arena<U>(0x14800 + k * 4)); return dev_next(); }
static void vetch_blurred(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x60) = ic_p(0x14000), ic_self(8) = (U)r.range(1, 2000), ic_self(0xc) = (U)r.range(1, 2000), ic_self(0x34) = ic_p(0x14100), ic_self(0x74) = (U)r.range(0, 5);
    rpq_table(0x14000, swift_table(0), {AUV(0xb0, 7004095, AuAny, AuW, AuW, AuW), AUV(0xc8, 7004096, AuAny, AuW, AuW), AUV(0x34, 7004097, AuAny, AuW), AUV(0x44, 7004098, AuAny, AuW, AuW), AUV(0x50, 7004099, AuAny, AuW)});
    rpq_table(0x14100, swift_table(1), {AUV(8, 700409a, AuAt<0x14800>, AuW, AuW, AuW, AuW), {0xc, (void *)vetch_closed}, AUV(0x14, 700409b, AuAny, AuW)});
}
// within a frame
static void vetch_framed(Rng &r) {
    strewn_args(r, 0), vetch_sides(r, IC_SELF), ic_self(0xf4) = aspen_or_none(r, 0x14000), ic_self(0xf0) = aspen_or_none(r, 0x14100), ic_self(0xe8) = aspen_or_none(r, 0x14200), *arena<U>(0x142cc) = aspen_or_none(r, 0x14400), *arena<U>(0x1440c) = ic_p(0x14500), au_floats(r, 0x14508, 0x14510, 90), *arena<float>(IC_SELF + 0xec) = r.real(0, 3);
    ic_self(0x128) = ic_p(0x14600), *arena<U>(0x14600) = (U)r.range(1, 4), *arena<U>(0x1460c) = ic_p(0x14700), *arena<U>(0x14704) = ic_p(0x14800), au_floats(r, 0x14810, 0x14818, 20), au_floats(r, 0x148b8, 0x148c0, 20);
}
// times
template <U AT, int LEAST> static float __fastcall vetch_lasts(U self) { return dev_note(AT, self), dev_next() % 6 ? (float)(dev_next() % 900 + 1) / 7 : LEAST && dev_next() & 1 ? -2.0f : 0.0f; }
static void vetch_times(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x60) = r.range(0, 9) ? ic_p(0x14000) : 0, vetch_sides(r, IC_SELF), vetch_sides(r, 0x14200), ic_self(0xe0) = ic_p(0x14200), ic_self(0xdc) = ic_p(0x14400), ic_self(0xf4) = ic_p(0x14300), *arena<U>(0x14300) = ic_p(0x14320), *arena<U>(0x14324) = ic_p(0x14300);
    const U many = (U)r.range(0, 5);
    *arena<U>(0x1404c) = ic_p(0x14800), *arena<U>(0x1455c) = ic_p(0x14900 + (U)r.range(0, 5) * 0x10);
    for (U k = 0; k <= many; k++) *arena<U>(0x14800 + k * 0x10) = k < many ? ic_p(0x14810 + k * 0x10) : 0, *arena<U>(0x14808 + k * 0x10) = ic_p(0x14900 + k * 0x10), *arena<float>(0x14900 + k * 0x10) = r.real(0, 30);
}
// turning
template <U AT> static float *__thiscall vetch_size(U self, float *to) { float *const its = dev_next() & 1 ? to : arena<float>(0x1d200); return dev_note(AT, self), its[0] = (float)(1 + dev_next() % 300), its[1] = (float)(1 + dev_next() % 300), its; }
static void vetch_turning(Rng &r) {
    strewn_args(r, 0), vetch_sides(r, IC_SELF), vetch_sides(r, 0x14000), ic_self(0xdc) = aspen_or_none(r, 0x14200), ic_self(0xe0) = (U)r.range(-2, 5), rpv_global(0x12f83f0) = ic_p(0x14000), rpv_global(0x1106e38) = ic_p(0x14300), *arena<U>(0x14314) = ic_p(0x14400), *arena<U>(0x14318) = (U)r.range(0, 4);
}
// people who meet
static void vetch_meet(Rng &r) {
    strewn_args(r, 0), nt_handles(), *arena<U>(0x60) = ic_p(0x14000), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 6), au_floats(r, 0x14080, 0x1408c, 6), ic_self(0x190) = r.range(0, 5) ? 4 : (U)r.range(0, 9), ic_self(0x4f0) = ic_p(0x14200), *arena<U>(0x1420c) = r.range(0, 1) ? ic_p(0x14300) : 0, quick_link(0x1bc, 0);
    rpv_global(0x1306920) = 1, rpv_global(0x1306194) = aspen_or_none(r, 0x14600), rpq_table(0x14300, swift_table(0), {AUV(4, 700409c, AuAt<0x14400>, AuW)}), *arena<U>(0x14414) = ic_p(0x14440), *arena<U>(0x14418) = 2, *arena<U>(0x14444) = aspen_or_none(r, 0x14480), *arena<U>(0x14490) = 0x20, *arena<U>(0x14368) = (U)r.range(1, 9);
    for (U its : {0x14600u, 0x14700u}) *arena<U>(its + 0x60) = ic_p(0x14800), *arena<U>(its + 0x64) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<float>(0x14800 + k * 4) = r.real(0, 20000);
}
static float __cdecl vetch_many() { return dev_note(0x7e9130, 1), (float)(dev_next() % 120); }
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
            {0x65be40, vetch_table, nothing, {VETCH_PUT}, {}, 20000},
            {0xac72a0, vetch_colours, given_three, {{0xac7490, (void *)vetch_known}}, {}, 20000},
            {0x6a0560, vetch_lines, nothing, {VETCH_PUT, AUC(402f70, AuAt<0x14500>), {0x692710, (void *)nb_measured}, {0xbe7450, (void *)vetch_rect}, AU(6a3e90, AuAny, AuW)}, {0x13037e0}, 20000},
            {0xa634c0, vetch_view, nothing, {AUC(a63450, AuAt<0x14400>)}, {0x13d0db8, 0x13429a8}, 30000},
            {0x92bc70, vetch_over, says_two, {AUC(40a090, AuAt<0x14a00>), known, {0x8bcc90, (void *)vetch_square}, AU(91c1d0, AuNo, AuW, AuW, AuW)}, {0x133a158}, 30000},
            {0x81ee70, vetch_people, given_two, {odds, no_handle, let_go, AU(7cac10, AuAny, AuW, AuW, AuW)}, {}, 30000},
            {0x6b8580, vetch_kinds, nothing, wordy_texts({VETCH_PUT, {0xbcdfc0, (void *)bistort_room}, AU(6b84f0, AuAny, AuW), AUC(841750, AuAt<0x14000>), AUC(8839b0, AuAt<0x14200>), AU(8407e0, AuYes, AuW, AuW), AU(69a280, AuFirst, AuW, AuW, AuW, AuW, AuW), {0x6b5b90, (void *)vetch_hue},
              AU(6b5d10, AuAny, AuOutW<1>, AuW, AuW, AuW), AU(6ad0b0, AuAny, AuW, AuW), {0x6ab2a0, (void *)vetch_label}, {0x6722d0, (void *)&vetch_named<>}}), {}, 10000},
            {0x56f080, vetch_train, given, {AUC_KEPT(0x4e6410), {0x564420, (void *)rsr_line}, {0x5d97a0, (void *)rsr_closed}, {0x5dbcd0, (void *)rsr_stop}, {0x569e50, (void *)vetch_back}, AU(bcd1f0, AuMaybe<0x14400>, AuW, AuW), AU(5610c0, AuAny, AuW), AU(561120, AuAny, AuW), {0x5da220, (void *)rsr_hit}}, {}, 60000},
            {0x42b080, vetch_mouse, given, wordy_texts({VETCH_PUT, {0x474d20, (void *)vetch_under}, {0x48caf0, (void *)vetch_sized}, {0x42aee0, (void *)vetch_says}, {0xbcf850, (void *)nb_text_from}, child, hides}), {0x12f83f0, 0x12f0088, 0x12f464c}, 30000},
            {0x8b5880, vetch_splash, given_two, {AU(950e10, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(94ddd0, AuAny, AuW, AuW, AuIn<3>), AUC(436770, AuAt<0x14100>), AU(90b7e0, AuAny, AuW, AuIn<2>, AuW), AU(916070, AuAny, AuW, AuIn<3>, AuIn<3>, AuW), AUC(a63450, AuAt<0x15000>)},
             {0x133a380, 0x133a0f4, 0x13429a8}, 30000},
            {0x4fefc0, vetch_score, [](void *fn) { *arena<double>(0x68) = (double)((long double(__fastcall *)(void *))fn)(AU_SELF); return 0u; }, {}, {}, 100000},
            {0xc1d460, vetch_blurred, given, {{0xc1c2e0, (void *)vetch_triangle}, AU(bfc470, AuAny, AuW), AU(431070, AuAny, AuW, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>, AuIn<1>)}, {}, 20000},
            {0x67a960, vetch_framed, nothing, {VETCH_PUT}, {}, 30000},
            {0x9f6920, vetch_times, given, {VETCH_PUT, {0xbcdfc0, (void *)bistort_room}, AU(9f6420, AuAny, AuW), {0x9f5440, (void *)&vetch_lasts<0x9f5440, 1>}, AU(6a2b80, AuAny, AuW, AuW, AuW), AU(9f6520, AuFirst, AuW, AuW, AuW, AuW), AU(67a580, AuAny, AuW, AuW)}, {}, 20000},
            {0x41d750, vetch_turning, nothing, {AUC(402f70, AuAt<0x14500>), AU(6ace50, AuAny, AuW), {0xbe7450, (void *)vetch_rect}, AU(694e90, AuAny, AuW, AuIn<4>, AuIn<1>), {0xbe68a0, (void *)&vetch_size<0xbe68a0>}, AU(6950b0, AuAny, AuW, AuIn<4>, AuW, AuIn<4>, AuW, AuW), AU(6adf50, AuAny, AuW), AU(45e510, AuAny, AuW, AuW, AuW, AuW, AuIn<2>)}, {0x12f83f0, 0x1106e38}, 30000},
            {0x75e860, vetch_meet, given, {odds, handle, let_go, AU(772f10, AuYes, AuW, AuW), AU(7caa00, AuNo, AuW, AuW), {0x7f85e0, (void *)&rsr_float<0x7f85e0>}, AUC(708520, AuAt<0x14700>), {0x7e9130, (void *)vetch_many}, AU(7797d0, AuAny, AuW, AuW), AU(7cd220, AuAny, AuW, AuW, AuW)}, {0x1306920, 0x1306194}, 100000},
        });
    }
#endif
