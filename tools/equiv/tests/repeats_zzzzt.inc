// Twenty-three more functions: what somebody does next, windows and classes begun, shapes drawn, paths and signs (forever/src/rewrite/repeats_zzzzt.cpp).
#if EQUIV_PART == 1
static U alder_or_none(Rng &r, U at) { return r.range(0, 3) ? ic_p(at) : 0; }
template <U SIZE, U OTHER> static void *__cdecl alder_alloc(U size) { return (size == SIZE || size == OTHER) && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (none only of those sizes)
static U *__thiscall alder_text(U *ref, const char *name, U table, U one) { return ra_letters(0x4040f0, name), dev_note(0x4040f0, table), dev_note(0x4040f0, one), ref[0] = dev_next(), ref[2] = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0, ref; }
// what is done next
template <U AT> static U __thiscall alder_done(U *self, U a, U b, U c) { return h6_note<AT>((U)(uintptr_t)self, a, b, c), self[0] = ic_p(swift_table(0)), (U)(uintptr_t)self; }
static U __fastcall alder_spot(U who) { return dev_note(0x5d4fd0, who), *arena<U>(0x10f00); }
static void alder_next(Rng &r) {
    static const U STATES[] = {9, 0xa, 0xd, 0xf, 0xa, 1, 0xa, 2};
    brief_fresh(r), rpv_global(0x12f54e0) = 0, swift_ref(r, IC_SELF + 0x360, 0x14, r.range(0, 5) ? brief_thing(0) : 0, 0, 0), ic_self(0x38c) = STATES[r.range(0, 7)], ic_self(0x6c4) &= 0xbfffffff, *arena<U>(0x10f00) = r.range(0, 7) ? ic_p(AU_T) : 0, *arena<U>(AU_C + 0x24) = r.range(0, 5) ? 0 : r.next();
    *arena<U>(AU_B + 0x18) = r.range(0, 4) ? r.next() | 0x400000 : r.next(), *arena<U>(AU_B + 0xe4) = (U)r.range(-1, 6), *arena<U>(AU_B + 0xe8) = r.range(0, 4) ? r.next() : 0;
    rpq_table(AU_D, swift_table(0), {AUV(0x30, 7002668, AuAny, AuW, AuW, AuW), AUV(0x1c, 7002669, AuAny, AuW, AuW)}), rpq_table(AU_T + 0x40, swift_table(1), {AUV(0x94, 7002670, AuAt<AU_B>, AuW)});
}
// a number shown
static void alder_number(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), nt_handles(), rpv_global(0x12f4e6c) = ic_p(AU_B), a[0] = alder_or_none(r, AU_A), a[1] = r.next(), a[2] = (U)r.range(0, 16), a[3] = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), *arena<U>(AU_T) = *arena<U>(AU_T + 4) = ic_p(AU_T);
}
// a fence
static U __fastcall alder_models(U self) { return dev_note(0x7be2f0, self), rpv_global(0x13070cc) = ic_p(AU_B), self; }
static U __thiscall alder_model(U self, U name) { return h6_note<0x7bbde0>(self, name), dev_next() % 6 ? dev_next() | 1 : 0; }
static U *__thiscall alder_shown(U self, U *ref, U model) { return h6_note<0x7bd4a0>(self, model), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
static void alder_fence(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = (U)r.range(0, 5), apt_set(IC_SELF + 0x121, (uint8_t)r.range(0, 5)), whin_object(r, 0x13070cc, AU_B), rpv_global(0x13070dc) = 0, rpv_global(0x1306530) = r.next(), *arena<U>(AU_A + 0xc) = (U)r.range(-1, 6), *arena<U>(AU_A + 0x10) = ic_p(AU_A + 0x40);
    for (U k = 0; k < 5; k++) swift_ref(r, IC_SELF + 0x124 + k * 0x14, 0x14, r.range(0, 4) ? brief_thing(k) : 0, 0, k), quick_link(0x124 + k * 0x14, k), ic_self(0xa4 + k * 4) = r.range(0, 1) ? r.next() | 1 : 0;
    broom_list(IC_SELF + 0x518, AU_C, (U)r.range(0, 3));
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + 8 + k * 0x10) = ic_p(AU_T + k * 0x10), rpq_table(AU_T + k * 0x10, swift_table(1), {AUV(0, 7002671, AuAny, AuW)});
}
// a stair's step
static void alder_step(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), ic_self(0x120) = (U)r.range(0, 10), ic_self(0x130) = (U)r.range(0, 3), a[0] = (U)r.range(0, 3), a[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), a[2] = ic_p(BRIGHT_OUT), a[3] = ic_p(BRIGHT_OUT + 4), broom_list(IC_SELF + 0x1c4, AU_A, (U)r.range(0, 5));
    for (U k = 0; k < 6; k++) *arena<U>(AU_A + 8 + k * 0x10) = ic_p(AU_C + k * 0x100), *arena<U>(AU_C + k * 0x100 + 0x7c) = (U)r.range(0, 3), *arena<U>(AU_C + k * 0x100 + 0x90) = (U)r.range(-1, 3);
}
// the ground
static void alder_ground(Rng &r) {
    brief_fresh(r), rpv_global(0x13d0db8) = ic_p(AU_A), rpv_global(0x1311500) = r.next(), rpv_global(0x13d0e34) = r.next();
    rpq_table(AU_A, swift_table(0), {AUV(0xac, 7002672, AuAny, AuW, AuW, AuW), AUV(0x44, 7002673, AuAny, AuW, AuW)}), rpq_table(AU_B, swift_table(1), {AUV(0, 7002674, AuAny, AuW, AuW), AUV(8, 7002675, AuAt<AU_T>, AuW, AuW, AuW, AuW), AUV(0xc, 7002676, AuAny, AuW)});
    rpq_table(AU_C, swift_table(2), {AUV(0, 7002677, AuAny, AuW, AuW), AUV(8, 7002678, AuAt<AU_T + 0x80>, AuW, AuW, AuW, AuW), AUV(0xc, 7002679, AuAny, AuW)}), rpq_table(AU_D, swift_table(3), {AUV(4, 7002680, AuAny, AuW)});
    for (U at : {(U)AU_B, (U)AU_C, (U)AU_D}) *arena<U>(at + 4) = (r.next() & 0xffff0000) | (U)r.range(1, 2);
}
// a tool to paint with
static void alder_paint(Rng &r) { brief_fresh(r), whin_object(r, 0x12f8084, AU_A), rpq_table(AU_B, swift_table(0), {AUV(0xf8, 7002681, AuAny, AuW)}); }
// corners turned
static void alder_corners(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), rpv_global(0x13d0db0) = ic_p(AU_A), *arena<U>(AU_A + 0x10) = ic_p(AU_B), a[0] = ic_p(0x14000), a[1] = ic_p(0x16000), a[2] = (U)r.range(0, 2), a[3] = (U)r.range(0, 2), a[4] = (U)r.range(0, 3);
    for (U k = 0; k < 0x60; k++) arena<U>(0x14000)[k] = r.next(), arena<U>(0x16000)[k] = r.next();
    for (U k = 0; k < 3; k++) {
        const U kind = AU_C + k * 0x20;
        *arena<U>(AU_B + k * 4) = ic_p(kind), *arena<U>(kind + 4) = (U)r.range(0, 0x20), *arena<U>(kind + 8) = (r.next() & 0xffff0000) | (U)r.range(0, 5), *arena<U>(kind + 0xc) = ic_p(AU_D + k * 0x20);
        for (U c = 0; c < 8; c++) apt_set(AU_D + k * 0x20 + c * 4, (uint8_t)r.range(1, 2)), apt_set(AU_D + k * 0x20 + c * 4 + 1, (uint8_t)(c < 4 && r.range(0, 5) ? c : r.range(0, 3))), apt_set(AU_D + k * 0x20 + c * 4 + 2, (uint8_t)(r.range(0, 5) == 0));
    }
}
// an effect's file
static U *__thiscall alder_cut(U *self, const char *name, U many) { U *const made = re_text(re_one_of(RE_WORDS)); ra_letters(0xbcf770, name), h6_note<0xbcf770>((U)(uintptr_t)self, many); for (U k = 0; k < 4; k++) self[k] = made[k]; return self; }
static U *__thiscall alder_effect(U *ref, U **name, U library, U one) { return re_note_bytes(0x9868d0, *name), dev_note(0x9868d0, h6_at((void *)(uintptr_t)library)), dev_note(0x9868d0, one), ref[0] = dev_next(), ref[2] = ic_p(AU_C), ref; }
static void alder_file(Rng &r) {
    static const char *const NAMES[] = {"Rock.eff", "a.bcd", "abcd", "effects\\x12345.abc"};
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), due_letters(AU_A, NAMES[r.range(0, 3)]), ic_self(0xa4) = (U)r.range(0, 5), ic_self(0xa0) = ic_p(AU_B);
}
// water flows
static U __thiscall alder_flow(U self, U flow, U k) { return h6_note<0x932ac0>(self, flow, k), *(U *)(uintptr_t)(flow + 0x24 + k * 4) = dev_next(); }
static U __thiscall alder_across(U self, const U *across, const U *down) { return h6_note<0x92fc60>(self, *across, *down), dev_next(); }
static void alder_flows(Rng &r) {
    brief_fresh(r), rpv_global(0x13d0db8) = ic_p(AU_D), rpv_global(0x1400304) = r.next(), rpv_global(0x14002fc) = r.next(), rpq_table(AU_D, swift_table(0), {AUV(0xb8, 7002682, AuAny, AuW, AuW, AuIn<16>), AUV(0x44, 7002683, AuAny, AuW, AuW), AUV(0xa4, 7002684, AuAny, AuW, AuW, AuW)});
    broom_list(IC_SELF + 0x5c, AU_C, (U)r.range(0, 3)), ic_self(0x1a8) = (U)r.range(0, 4), apt_byte(r, IC_SELF + 0x1b1, 1);
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + 8 + k * 0x10) = alder_or_none(r, AU_A + k * 0x40);
    for (U k = 0; k < 0x40; k++) if (r.range(0, 1)) *arena<U>(AU_A + k * 4) = 0;
}
// where players meet
static U __fastcall alder_zone(U self) { return dev_note(0x45df00, self), ic_self(0x14) = dev_next() % 2 ? dev_next() | 1 : 0, self; }
static void alder_meeting(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x10ec9e8) = r.next(), rpv_global(0x10edd38) = (U)r.range(0, 1), rpv_global(0x10edd30) = (U)r.range(0, 1); }
// a ride's camera
static U __thiscall alder_area(U self, U none, U **title, U ride, U kept) { return h6_note<0x503f60>(self, none, ride, kept), nb_note(0x503f60, *title), self; }
static void alder_camera(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.next(), broom_kind(0x10e00, (U)(r.range(0, 3) != 0), (U)(r.range(0, 3) != 0), 1), rpq_table(AU_A, swift_table(1), {{4, (void *)&broom_class<0x10e00>}}), ic_self(0xdc) = r.range(0, 7) ? ic_p(AU_A) : 0, rpv_global(0x12f4b54) = 0, rpv_global(0x12f5544) = 1, *arena<U>(AU_A + 0x380) = (U)r.range(-1, 2), *arena<U>(AU_A + 0x388) = (U)r.range(-1, 2), rpv_global(0x12f4f48) = alder_or_none(r, AU_B), rpv_global(0x1106cf4) = r.next();
}
// an overlay's symbol
static U __thiscall alder_place(U self, const char *name, const U *source, U one) { return h6_note<0xb929f0>(self, source[0], one), ra_letters(0xb929f0, name), dev_next(); }
static void alder_symbol(Rng &r) { hazel_message(r, 0x13d0204), rpv_global(0x10f2978) = ic_p(AU_T), *arena<U>(AU_T) = ic_p(AU_T + 0x10); }
// lights
static void alder_lights(Rng &r) {
    brief_fresh(r), rpq_table(AU_D, swift_table(0), {AUV(0, 7002685, AuAny, AuW, AuW)}), rpq_table(AU_C + 0xc, swift_table(1), {AUV(0x18, 7002686, AuAny, AuW, AuW)});
    for (U at : {0xf8u, 0xfcu, 0x100u}) ic_self(at) = alder_or_none(r, AU_D);
    for (U k = 0; k < 5; k++) ic_self(0x4c + k * 4) = r.range(0, 3) ? r.next() | 1 : 0, ic_self(0xe0 + k * 4) = r.range(0, 1) ? r.next() | 1 : 0;
    ic_self(0xf4) = r.range(0, 1) ? ~0u : r.next(), ic_self(0x68) = (U)r.range(-1, 3), ic_self(0x64) = r.range(0, 3) || (int)ic_self(0x68) > 0 ? ic_p(AU_B) : 0, rpv_global(0x13429b8) = alder_or_none(r, AU_C), *arena<U>(AU_C + 0x1f4) = r.range(0, 1) ? ic_p(IC_SELF) : r.next(), rpv_global(0x13429b4) = r.next();
}
// a hand's places
static void alder_slot(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.range(0, 9) ? (U)r.range(0, 6) : 7, rpq_table(AU_C, swift_table(1), {AUV(0xc, 7002687, AuAny, AuW, AuIn<3>)}), rpq_table(AU_D, swift_table(0), {AUV(0, 7002688, AuAny, AuW, AuW)}), *arena<U>(AU_A + 0xa0) = ic_p(AU_B);
    for (U k = 0; k < 8; k++) ic_self(0xe8 + k * 4) = alder_or_none(r, AU_D), rpv_global(0x10ef8f0 + k * 4) = (U)r.range(-1, 9), (k < 7 ? ic_self(0x60 + k * 0x14) : *arena<U>(0x10b00)) = ic_p(0x10a00 + k * 0x10), *arena<U>(0x10a0c + k * 0x10) = r.range(0, 5) ? r.next() | 1 : 0;
    ic_self(0xe8 + 7 * 4) = 0;
    for (U at : {0x18u, 0x70u, 0x74u}) if (r.range(0, 1)) *arena<U>(AU_B + at) = 0;
}
static std::vector<U> alder_places() { std::vector<U> all; for (U k = 0; k < 8; k++) all.push_back(0x10ef8f0 + k * 4); return all; }
// a path turned
static U __thiscall alder_beside(U self, U side) { return h6_note<0x72b1c0>(self, side & 0xff), dev_next() % 3 ? ic_p(AU_B + dev_next() % 4 * 0x100) : 0; }
static void alder_way(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x1306424) = 0, broom_kind(0x10e00, (U)r.range(0, 1), 0, 1), rpq_table(AU_A, swift_table(1), {{4, (void *)&broom_class<0x10e00>}}), ic_self(0xd8) = ic_p(0x10f00), *arena<U>(0x10f0c) = alder_or_none(r, AU_A);
    for (U at : {0xd0u, 0xd1u}) apt_set(IC_SELF + at, (uint8_t)(r.range(0, 2) ? r.range(0, 3) : 0xff));
    apt_set(IC_SELF + 0x8d, (uint8_t)r.range(0, 3));
    for (U k = 0; k < 4; k++) for (U at : {0xd0u, 0xd1u}) apt_set(AU_B + k * 0x100 + at, (uint8_t)r.range(0, 3));
}
// pictures
static void alder_pictures(Rng &r) {
    static const U KINDS[] = {0, 3, 4, 2, 1, 0, 3};
    U *const list = arena<U>(AU_T);
    brief_fresh(r), *arena<U>(0x60) = ic_p(AU_T), list[0] = r.range(0, 9) ? ic_p(AU_A) : 0, list[1] = ic_p(AU_B), list[2] = (U)r.range(-1, 5), list[3] = (U)r.range(0, 8), rpv_global(0x1310e60) = r.next(), rpv_global(0x13d0e04) = r.next(), *arena<U>(AU_A + 0x18) = ic_p(AU_A + 0x80), *arena<U>(AU_A + 0x80) = ic_p(AU_C), *arena<U>(AU_C) = KINDS[r.range(0, 6)], *arena<U>(AU_C + 8) = ic_p(AU_D), *arena<U>(AU_C + 0x14) = ic_p(AU_D + 0x40);
    for (U k = 0; k < 3; k++) ic_self(0x100 + k * 4) &= 0xbfffffff;
    for (U k = 0; k < 8; k++) *arena<U>(AU_B + k * 4) = r.range(0, 4) ? r.next() : 0, *arena<U>(AU_D + 0x100 + k * 4) = ic_p(0x10a00 + k * 0x10), *arena<U>(0x10a04 + k * 0x10) = r.range(0, 2) ? r.next() : 0;
    *arena<U>(AU_D + 0x24) = (U)r.range(-1, 4), *arena<U>(AU_D + 0x28) = ic_p(AU_D + 0x100), *arena<U>(AU_D + 0x84) = (U)r.range(0, 3), *arena<U>(AU_D + 0x88) = ic_p(AU_D + 0x100), *arena<U>(AU_D + 0x78) = (U)r.range(0, 3), *arena<U>(AU_D + 0x7c) = ic_p(AU_D + 0x110);
}
// letters
template <U AT> static U __stdcall alder_screen(U screen) { return dev_note(AT, screen), dev_next(); }
template <U AT> static U __stdcall alder_set(U screen, U to) { return h6_note<AT>(screen, to), dev_next(); }
static U __stdcall alder_fonts(U screen, uint8_t *font, U seen, U *finds, U none) {
    h6_note<0xf26044>(screen, seen, none, font[0x17]), ra_letters(0xf26044, (const char *)font + 0x1c), dev_note(0xf26044, finds[0] == (U)(uintptr_t)font), h6_note<0xf26045>(finds[1], *(U *)(uintptr_t)finds[1]);
    return font[0x17] = (uint8_t)dev_next(), *(U *)(uintptr_t)finds[1] = dev_next() % 3;
}
static U __stdcall alder_font(const U *font) { for (U k = 0; k < 7; k++) dev_note(0xf2605c, font[k]); return ra_letters(0xf2605c, (const char *)(font + 7)), dev_next(); }
static U __stdcall alder_dots(U screen, const U *dots, U how, U *to, U a, U b) { h6_note<0xf26048>(screen, how, a, b); for (U k = 0; k < 15; k++) dev_note(0xf26048, dots[k]); return *to = dev_next(), dev_next(); }
static std::vector<U> alder_windows() { return {0xf263c0, 0xf26058, 0xf26044, 0xf2605c, 0xf26048, 0xf26068, 0xf26084, 0xf26054, 0xf26050}; }
static void alder_letters(Rng &r) {
    rowan_args(r, 2), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), arena<U>(0x60)[1] = ic_p(AU_B);
    rpv_global(0xf263c0) = (U)(uintptr_t)&alder_screen<0xf263c0>, rpv_global(0xf26058) = (U)(uintptr_t)&alder_screen<0xf26058>, rpv_global(0xf26044) = (U)(uintptr_t)&alder_fonts, rpv_global(0xf2605c) = (U)(uintptr_t)&alder_font, rpv_global(0xf26048) = (U)(uintptr_t)&alder_dots;
    rpv_global(0xf26068) = (U)(uintptr_t)&alder_set<0xf26068>, rpv_global(0xf26084) = (U)(uintptr_t)&alder_set<0xf26084>, rpv_global(0xf26054) = (U)(uintptr_t)&alder_set<0xf26054>, rpv_global(0xf26050) = (U)(uintptr_t)&alder_set<0xf26050>;
}
// a pool's sound
static U *__thiscall alder_heard(U self, U *to) { dev_note(0xaae430, self); for (U k = 0; k < 3; k++) to[k] = dev_next(); return to; }
static U __thiscall alder_played(U *self, U a, U b, U sound, const U *place, const U *still, U one) {
    h6_note<0x47d160>((U)(uintptr_t)self, a, b, sound, place[0], place[1], place[2], still[0], still[1], still[2], one);
    return self[3] = ic_p(AU_A), self[4] = dev_next() & 0x01010101, self[6] = dev_next() % 4, self[0x11] = wordy_any(), self[10] = dev_next(), self[13] = dev_next(), (U)(uintptr_t)self;
}
static void alder_pool(Rng &r) {
    brief_fresh(r), rpv_global(0x12fda94) = r.range(0, 7) ? r.next() : 0;
    for (U k = 0; k < 4; k++) rpv_global(0x12f0168 + k * 4) = r.range(0, 2) ? r.next() : 0, rpv_global(0x10edd40 + k * 4) = r.next() & 0xbfffffff;
}
static std::vector<U> alder_kinds() { std::vector<U> all = {0x12fda94}; for (U k = 0; k < 4; k++) all.push_back(0x12f0168 + k * 4), all.push_back(0x10edd40 + k * 4); return all; }
// shaders
static void alder_shaders(Rng &r) {
    brief_fresh(r), rpv_global(0x13e3318) = ic_p(AU_C), ic_self(0x60) = r.next();
    for (U k = 0; k < 160; k++) *arena<U>(AU_T + k * 4) = r.next();
    for (U k = 0; k < 80; k++) *arena<U>(AU_A + k * 0x10) = (r.next() & 0xffff0000) | (U)r.range(1, 2), *arena<U>(AU_A + k * 0x10 + 4) = (U)r.range(0, 6), *arena<U>(AU_A + k * 0x10 + 8) = *arena<U>(AU_A + k * 0x10 + 4) == 0 && r.range(0, 1) ? 0 : ic_p(AU_T + k * 8);
    U k = 0;
    for (U from : {0x16cu, 0x198u, 0x1f8u, 0x26cu}) for (U n = from == 0x16c ? 11 : from == 0x198 ? 24 : from == 0x1f8 ? 29 : 3, i = 0; i < n; i++) ic_self(from + i * 4) = r.range(0, 3) ? ic_p(AU_A + k++ * 0x10) : 0;
}
// rooms for staff
static U __thiscall alder_reach(U self, const U *goal, U way, U none, U a, U b) {
    h6_note<0x7e8ca0>(self, goal[0], goal[1], goal[2] & 0xffffff, goal[3] & 0xffff, way, none, a, b), *(U *)0x13061bc = dev_next() & 0x000fffff;
    return (dev_next() & ~0xffu) | (dev_next() % 3 == 0);
}
static void alder_nearest(Rng &r) {
    U *const a = arena<U>(0x60);
    rowan_args(r, 5), a[2] = r.range(0, 3) ? (U)r.range(0, 9) : r.next() | 0x80000000, a[3] &= 0xbfffffff, a[4] &= 0xbfffffff, rpv_global(0x13061a4) = ic_p(AU_A), rpv_global(0x13061a8) = (U)r.range(-1, 4);
    for (U at : {0x120u, 0x124u, 0x128u}) *arena<U>(AU_B + at) &= 0xbfffffff;
    for (U at : {0x13061b8u, 0x13061bcu, 0x13061c4u, 0x13061c8u}) rpv_global(at) = r.next();
}
// a path ended
static void alder_path(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x12f54e0) = 0, heath_linked(r, IC_SELF + 0x74, 0x12f54e0, r.range(0, 2) ? brief_thing(0) : 0, 0), whin_object(r, 0x130625c, AU_A), *arena<U>(AU_A + 0x54) = (r.next() & ~0xffu) | (U)r.range(1, 3), *arena<U>(AU_A + 0x58) = ic_p(AU_B), rpv_global(0x130634c) = r.next(), rpv_global(0x1306350) = r.next(), rpv_global(0x13ce668) = r.next(), rpv_global(0x1106cf8) = r.range(0, 2) ? r.next() | 1 : 0;
    apt_byte(r, IC_SELF + 0x2c, 9), apt_byte(r, IC_SELF + 0x8c, 1), apt_set(IC_SELF + 0x88, (uint8_t)r.range(0, 3)), apt_set(IC_SELF + 0x89, (uint8_t)r.range(0, 3)), ic_self(0x90) = r.range(0, 1) ? ~0u : r.next(), ic_self(0x94) = alder_or_none(r, AU_D), ic_self(0x98) = r.range(0, 1) ? r.next() | 1 : 0, rpq_table(AU_D, swift_table(1), {AUV(0, 7002689, AuAny, AuW, AuW)});
    if (r.range(0, 5)) *arena<uint8_t>(IC_SELF + 0x2c) |= 1;
    for (U k = 0; k < 4; k++) ic_self(0x64 + k * 4) = alder_or_none(r, AU_C + k * 0x80);
}
// a blueprint moved
static U __thiscall alder_pointed(U self, U at, U *hit, U none) { h6_note<0x8d6e90>(self, at, hit[3], none); for (U k = 0; k < 4; k++) hit[k] = dev_next() & 0xbfffffff; return (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static U __thiscall alder_square(U land, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(land, x, z), *column = (uint8_t)(dev_next() % 20), *row = (uint8_t)(dev_next() % 20), dev_next(); }
static void alder_blueprint(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.next(), ic_self(0x1e0) = (U)r.range(0, 1), rpq_table(IC_SELF + 0x11c, swift_table(0), {AUV(0, 7002690, AuAny, AuW)}), ic_self(0x188) = ic_p(AU_A), *arena<U>(AU_A + 0x34) = ic_p(AU_B), *arena<U>(AU_A + 0x3c) = (U)r.range(1, 9), *arena<U>(AU_A + 0x40) = (U)r.range(1, 9), ic_self(0x190) = ic_p(AU_C), ic_self(0x194) = (U)r.range(-1, 4), ic_self(0x198) = (U)r.range(0, 9), ic_self(0x19c) = (U)r.range(0, 9), ic_self(0x1a0) = (U)r.range(0, 3), apt_byte(r, IC_SELF + 0x1a4, 1);
    *arena<U>(AU_D + 0x54) = ic_p(AU_D + 0x80), apt_set(AU_D + 0x84, (uint8_t)r.range(5, 20)), apt_set(AU_D + 0x85, (uint8_t)r.range(5, 20));
    for (U k = 0; k < 4; k++) {
        U *const part = arena<U>(AU_B + k * 0x34), *const kind = arena<U>(0x10a00 + k * 0x20);
        *arena<U>(AU_C + k * 4) = alder_or_none(r, AU_T + k * 0x100), *arena<U>(AU_T + k * 0x100 + 0x9c) = ic_p(0x10a00 + k * 0x20), kind[4] = (U)r.range(1, 4), kind[5] = (U)r.range(1, 4), part[5] = (U)r.range(0, 6), part[6] = (U)r.range(0, 6), part[7] = (U)r.range(0, 3), part[8] = (U)r.range(0, 3);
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
            {0x5a81b0, alder_next, answers, {all_there, {0x4ea580, (void *)&alder_done<0x4ea580>}, {0x5b9860, (void *)&alder_done<0x5b9860>}, {0x4c60f0, (void *)&alder_done<0x4c60f0>}, {0x58cdf0, (void *)&alder_done<0x58cdf0>}, {0x5ec7f0, (void *)&alder_done<0x5ec7f0>}, {0x5effc0, (void *)&alder_done<0x5effc0>}, {0x4d4b90, (void *)&alder_done<0x4d4b90>}, AU(4d3390, AuAny, AuW, AuW), AU(5ecfe0, AuAny, AuW, AuW), AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<AU_C>, AuW), AU(59b030, AuAny, AuW), {0x5d4fd0, (void *)alder_spot}}, {0x12f54e0}, 5000},
            {0x4d14b0, alder_number, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, WhinRef))fn)(AU_SELF, a[0], a[1], a[2], hazel_given(a[3])); }, wordy_texts({{0xbcdfc0, (void *)&alder_alloc<8, 8>}, ref_gone, {0x40f730, (void *)nt_plain_gone}, {0x4040f0, (void *)alder_text}, AU(6a18b0, AuAny, AuW, AuW, AuW, AuW), AU(6a9e50, AuAny, AuW, AuW, AuW)}), {0x12f4e6c}, 5000},
            {0x7562b0, alder_fence, given, {all_there, handle, let_go, ref_gone, AU(7578c0, AuAt<AU_A>, AuW, AuW), {0x7be2f0, (void *)alder_models}, {0x7bbde0, (void *)alder_model}, AU(7bc060, AuAny, AuW, AuW), {0x7bd4a0, (void *)alder_shown}}, {0x13070cc, 0x13070dc, 0x1306530}, 10000},
            {0xab0520, alder_step, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; }, {AUF(8438e0, AuUpTo<4>, AuW, AuW)}, {}, 10000},
            {0x5ba2d0, [](Rng &r) { hazel_message(r, 0x12f55c0), rpv_global(0x13d0db8) = r.next(), rpv_global(0x13d0e04) = r.next(); }, answers_three, wordy_texts(with(makers, {{0xbcdfc0, (void *)&alder_alloc<0x44, 0x44>}, lookup, AU(800a80, AuAny, AuW, AuW, AuW, AuW), {0x8088c0, (void *)rpk_field}, {0x8087e0, (void *)rpk_put}, AU(423ba0, AuAny, AuW), AU(bfcf40, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW)})), {0x12f55c0, 0x130ac18, 0x13d0db8, 0x13d0e04}, 3000},
            {0x9aa4a0, alder_ground, by_itself, {AUF(bec340, AuAt<AU_B>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_C>, AuW, AuW), AUF(be8fe0, AuAt<AU_D>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13d0db8, 0x1311500, 0x13d0e34}, 1000},
            {0x65eea0, alder_paint, answers, {{0xbcdfc0, (void *)&alder_alloc<0x1bc, 0xd4>}, ref_gone, {0x659770, (void *)&rpv_new<0x659770, 0x12f8084, 0x54, U>}, AU(63d060, AuAny, AuW, AuW), AU(65e9b0, AuAt<AU_B>, AuW), AU(63a860, AuFloat, AuW, AuW), AU(6452f0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), pictured, AU(431360, AuAny, AuX), AU(69a4d0, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(63b3d0, AuAny, AuW, AuW, AuW, AuW), AU(63a8e0, AuAny, AuW, AuW), AU(644e90, AuAny, AuW, AuW)}, {0x12f8084}, 3000},
            {0xbd7220, alder_corners, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]), 0u; }, {{0xbce020, (void *)flax_letters}, AU(bce060, AuAny, AuW)}, {0x13d0db0}, 20000},
            {0x9d3ad0, alder_file, given, wordy_texts({all_there, narrow, is_there, ref_gone, {0xbcf770, (void *)alder_cut}, {0x9868d0, (void *)alder_effect}, AU(9ce3c0, AuAny, AuW, AuW)}), {}, 3000},
            {0x936a90, alder_flows, nothing, {{0x932ac0, (void *)alder_flow}, {0x92fc60, (void *)alder_across}, {0x496c60, (void *)birch_line}, AU(935910, AuAny, AuW), AU(92fcb0, AuAny, AuW, AuW), AU(cd75c0, AuAny, AuW)}, {0x13d0db8, 0x1400304, 0x14002fc}, 10000},
            {0x464690, alder_meeting, answers, wordy_texts({{0xbcdfc0, (void *)&alder_alloc<0x68, 0x68>}, listens, handle, AU(4613f0, AuFirst, AuW), AU(463880, AuAny, AuW), {0x45df00, (void *)alder_zone}, AU(45e0e0, AuAny, AuW), AU(45ec70, AuAny, AuW, AuW)}), {0x10ec9e8, 0x10edd38, 0x10edd30}, 2000},
            {0x448d40, alder_camera, given, wordy_texts({{0xbcdfc0, (void *)&alder_alloc<0x2c8, 0x2c8>}, {0x6a39d0, (void *)moss_titled}, {0x503f60, (void *)alder_area}, AU(5a20d0, AuAny, AuW)}), {0x12f4b54, 0x12f5544, 0x12f4f48, 0x1106cf4}, 5000},
            {0xb92dc0, alder_symbol, answers_three, wordy_texts(with(makers, {all_there, AU(800a80, AuAny, AuW, AuW, AuW, AuW), {0xbd9ad0, (void *)spelt_none}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0xb929f0, (void *)alder_place}, {0x8088c0, (void *)rpk_field}, {0x8087e0, (void *)rpk_put}})), {0x13d0204, 0x130ac18, 0x10f2978}, 3000},
            {0xa67160, alder_lights, nothing, with(libraries, {unlistened, AUC(8ea330, AuAny), AU(8eb6c0, AuAny, AuW, AuW), AUC(477b20, AuAny), AU(a6bf80, AuAny, AuW, AuW), AU(a7a100, AuAny, AuW), AU(a79ee0, AuAny, AuW), AU(86a0d0, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(a6bed0, AuAny, AuW, AuW), AU(440ed0, AuAny, AuW), AU(4749e0, AuAny, AuW), AU(48ca00, AuAny, AuW)}), {0x13429b8, 0x13429b4}, 5000},
            {0x7838d0, alder_slot, given, {all_there, AU(46c0a0, AuMaybe<AU_A>, AuW), AU(a28df0, AuAny, AuW, AuOut<3>), AU(753b10, AuAt<AU_C>, AuW, AuW, AuW, AuB, AuW), AU(a283f0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(754670, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(752780, AuAny, AuW, AuB)}, alder_places(), 10000},
            {0x72e420, alder_way, says_of, {paths, {0x72b1c0, (void *)alder_beside}, AU(72e1e0, AuAny, AuW, AuW, AuW, AuW), AU(7290f0, AuUpTo<2>, AuW, AuB), AU(71bfe0, AuAny, AuW, AuB, AuB)}, {0x1306424}, 20000},
            {0x486a00, alder_pictures, given, wordy_texts({alloc, lookup, {0xbcdfd0, (void *)birch_block}, AU(cc1f30, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cc2090, AuAny, AuW)}), {0x1310e60, 0x13d0e04}, 10000},
            {0xca1b10, alder_letters, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, wordy_texts({room}), alder_windows(), 3000},
            {0xab3b50, alder_pool, nothing, wordy_texts({all_there, {0xaae430, (void *)alder_heard}, {0x47d160, (void *)alder_played}, AU(ce4770, AuAny, AuW, AuW)}), alder_kinds(), 5000},
            {0xc0fdb0, alder_shaders, nothing, {AU(c0c9b0, AuAny, AuW), AU(c09bf0, AuAny, AuW), AU(ca1f80, AuAny, AuW, AuW), AU(c0b9a0, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(ca1d90, AuAny, AuW)}, {0x13e3318}, 3000},
            {0x708c80, alder_nearest, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]); }, {paths, AU(833850, AuAt<AU_B>, AuW), AU(71b370, AuMaybe<AU_T>, AuW, AuIn<3>, AuW), AUC(4becf0, AuAny), {0x7e8ca0, (void *)alder_reach}, {0x7e8e40, (void *)rowan_reach}}, {0x13061a4, 0x13061a8, 0x13061b8, 0x13061bc, 0x13061c4, 0x13061c8}, 10000},
            {0x72b7b0, alder_path, nothing, {all_there, known, let_go, AUC(bce000, AuAny, AuW), AU(7232c0, AuAt<AU_A>, AuW, AuW, AuW, AuW), AU(71bce0, AuAny, AuW, AuW), AU(72f090, AuAny, AuW, AuW), AU(72f2b0, AuAny, AuW, AuB, AuB), AU(71dc50, AuAny, AuW, AuB, AuB, AuW), AU(724770, AuAny, AuW, AuB, AuB), AU(71d9d0, AuAny, AuW, AuW), AU(afd9d0, AuAny, AuW, AuW), AU(44a690, AuAny, AuW, AuW), AU(800940, AuAny, AuW)}, {0x12f54e0, 0x130625c, 0x130634c, 0x1306350, 0x13ce668, 0x1106cf8}, 10000},
            {0x9951c0, alder_blueprint, given, {known, AUC(40a090, AuAt<AU_D>), {0x8d6e90, (void *)alder_pointed}, {0x8bcc90, (void *)alder_square}, AU(82bce0, AuAny, AuW), AU(82ed70, AuAny, AuW, AuW, AuW), AU(82ee40, AuAny, AuW, AuW, AuW), AU(82eeb0, AuAny, AuW, AuW), AU(82ef00, AuAny, AuW, AuW), AU(82b5c0, AuAny, AuW), AU(994ce0, AuYes, AuW), AU(82fc00, AuAny, AuW, AuW)}, {}, 10000},
        });
    }
#endif
