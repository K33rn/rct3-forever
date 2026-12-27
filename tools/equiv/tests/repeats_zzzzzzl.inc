// Fifteen functions: pictures that move, how clear a thing is from afar, a walk to a place, where things stand on their squares, what is pointed at, colours by
// their hue, meetings, places looked for, the sky, poses, a shadow, moods, things listed by their grade (forever/src/rewrite/repeats_zzzzzzl.cpp).
#if EQUIV_PART == 1
// pictures that move
static U __thiscall burnet_size(U self) { return h6_note<7003454>(self), dev_next() % 7 ? 1u << dev_next() % 10 : dev_next() | 0x80000000; }
static void burnet_pictures(Rng &r) {
    strewn_args(r, 1), rpv_global(0x1106e4c) = 0, rpv_global(0x1106e38) = ic_p(0x14000), ic_self(8) = ic_p(0x14100), ic_self(0xc) = (U)r.range(0, 5), *arena<U>(0x14014) = ic_p(0x14040), *arena<U>(0x14018) = (U)r.range(0, 5), *arena<U>(0x1401c) = aspen_or_none(r, 0x14500);
    for (U k = 0; k < 5; k++) {
        const U picture = 0x14400 + k * 0x100, parts = 0x15000 + k * 0x100, many = (U)r.range(0, 9);
        swift_ref(r, 0x14100 + k * 0x1c, 0x14, brief_often(r) ? ic_p(0x15800 + k * 0x100) : 0, 0, k), *arena<U>(0x14040 + k * 4) = r.range(0, 5) ? ic_p(picture) : 0;
        *arena<U>(picture + 0x54) = ic_p(parts), *arena<U>(picture + 0x58) = many, *arena<float>(picture + 0x48) = r.range(0, 1) ? r.real(-1, 4) : r.real(0, 40), apt_byte(r, picture + 0x5c, 1);
        const bool is_still = r.range(0, 6) == 0;
        for (U i = 0; i < 9; i++) {
            for (U n = 0; n < 4; n++) *arena<U>(parts + i * 0x14 + n * 4) = (U)r.range(-9, 900);
            *arena<float>(parts + i * 0x14 + 0x10) = is_still ? 0 : tarragon_float(r, 3);
        }
    }
}
static U __fastcall burnet_picture(U picture) { return dev_note(0x463640, picture), rpq_table(0x15e00, swift_table(0), {{0x34, (void *)burnet_size}, {0x38, (void *)burnet_size}}), ic_p(0x15e00); }
// how clear from afar
static void burnet_clear(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13429a8) = aspen_or_none(r, AU_A), *arena<U>(AU_A + 0x48) = r.range(0, 1) ? ic_p(0x14000) : 0;
    for (U at : {0x14160u, AU_A + 0x360u}) au_floats(r, at, at + 0xc, r.range(0, 1) ? 900 : 90);
    au_floats(r, IC_SELF + 0xe0, IC_SELF + 0xec, 90), ic_self(0x9c) = (U)r.range(-1, 5), apt_byte(r, IC_SELF + 0x114, 5), *arena<float>(IC_SELF + 0xa0) = r.range(0, 1) ? 0 : r.real(-0.002f, 0.002f), *arena<float>(IC_SELF + 0xa4) = r.range(0, 2) ? (float)r.range(0, 16) / 16 : 1, ic_self(0xcc) = ic_p(0x14300), ic_self(0xd0) = (U)r.range(0, 4);
    for (U k = 0; k < 3; k++) *arena<float>(IC_SELF + 0xf0 + k * 4) = *arena<float>(IC_SELF + 0xe0 + k * 4) + tarragon_float(r, 90);
}
// a walk
static U __thiscall burnet_ahead(U self, U a, U b, float *place, float *turn, U c, U d, U e, U f, U g, U h, U i) {
    h6_note<0x5da220>(self, a, b, c, d, e, f, g), dev_note(0x5da220, h), dev_note(0x5da220, i), dev_note(0x5da220, ((U *)place)[3]);
    for (U k = 0; k < 13; k++) if (k % 4 < 3) dev_note(0x5da220, ((U *)turn)[k]);
    const float *const from = arena<float>(IC_SELF + 0x130);
    const U how = dev_next() % 8;
    for (U k = 0; k < 3; k++) place[k] = from[k] + (how ? rpx_float() / (how < 3 ? 2000 : 60) : 0);
    for (U k = 0; k < 11; k++) if (k % 4 < 3) turn[k] = rpx_float() / 143;
    return BasilMostly::out(0);
}
static void burnet_walk(Rng &r) { strewn_args(r, 1), arena<float>(0x60)[0] = tarragon_float(r, 0.2f), au_floats(r, IC_SELF + 0x130, IC_SELF + 0x13c, 90), au_floats(r, IC_SELF + 0x160, IC_SELF + 0x190, 1), *arena<float>(IC_SELF + 0x70) = tarragon_float(r, 9), rpq_table(IC_SELF, swift_table(0), {AUV(0x34, 7003455, AuAny, AuW, AuW)}); }
// where on its square
static void __fastcall burnet_sided(U *to, U side) { dev_note(0x85cb30, side); for (U k = 0; k < 16; k++) to[k] = dev_next(); }
static void burnet_square(Rng &r) {
    strewn_args(r, 5), betony_grid(r, 1), arena<U>(0x60)[0] = (U)r.range(-3, 90), arena<U>(0x60)[1] = (U)r.range(-3, 90), arena<U>(0x60)[2] = (U)r.range(-9, 90), arena<U>(0x60)[3] = (U)r.range(0, 4), arena<U>(0x60)[4] = (U)r.range(0, 4);
    *arena<uint16_t>(0x14008) = (uint16_t)r.range(0, 9), *arena<U>(0x14010) = (U)r.range(-1, 9), *arena<U>(0x14014) = (U)r.range(-1, 9);
}
// what is pointed at
static U __thiscall burnet_through(U self, U x, U y, float *from, float *ahead) {
    h6_note<0xcd79c0>(self, x, y), dev_note(0xcd79c0, ((U *)from)[3]), dev_note(0xcd79c0, ((U *)ahead)[3]);
    for (U k = 0; k < 3; k++) from[k] = rpx_float() / 9, ahead[k] = rpx_float() / 150;
    return dev_next();
}
static U __thiscall burnet_met(U self, const U *ahead, const U *from, U *normal, U *kind, U *spot, U none) {
    h6_note<0x9f21d0>(self, none, normal[3], spot[3]);
    for (U k = 0; k < 4; k++) dev_note(0x9f21d0, ahead[k]), dev_note(0x9f21d0, from[k]);
    const bool is_none = dev_next() % 16 == 0;
    for (U k = 0; k < 3; k++) normal[k] = is_none ? 0 : dev_next() % 9 ? dev_next() % 0x7fffff | 0x3f000000 : 0, ((float *)spot)[k] = rpx_float();
    return *kind = dev_next() % 3, dev_next() % 5;
}
static void burnet_pointed(Rng &r) {
    strewn_args(r, 2), rpv_global(0x13429a8) = aspen_or_none(r, AU_A), *arena<U>(AU_A + 0x48) = r.range(0, 1) ? ic_p(0x14000) : 0, rpv_global(0x12f83f0) = ic_p(0x14300), sweetflag_window(r, 0x14300), *arena<U>(0x60) = ic_p(0x14280), au_floats(r, 0x14280, 0x14288, 200), apt_byte(r, 0x64, 3);
    const U many = (U)r.range(0, 6);
    ic_self(0x128) = ic_p(0x15000), *arena<float>(IC_SELF + 0x198) = tarragon_float(r, 70);
    for (U k = 0; k < many; k++) *arena<U>(0x15000 + k * 0x10) = ic_p(0x15010 + k * 0x10), *arena<U>(0x15008 + k * 0x10) = ic_p(0x15100 + k * 0x80), au_floats(r, 0x15140 + k * 0x80, 0x1514c + k * 0x80, 50);
    *arena<U>(0x15000 + many * 0x10) = 0;
}
// a colour
static void burnet_hue(Rng &r) { strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<float>(0x60)[1] = r.range(0, 3) ? r.real(-900, 1200) : (float)r.range(-6, 12) * 60, arena<float>(0x60)[2] = r.range(0, 5) ? r.real(0, 1) : (float)r.range(0, 1), arena<float>(0x60)[3] = r.range(0, 5) ? r.real(0, 1) : (float)r.range(0, 2) / 2; }
// a meeting
static U __thiscall burnet_way(U *to, const U *way) { dev_note(0x7e5190, h6_at(to)); for (U k = 0; k < 3; k++) dev_note(0x7e5190, way[k]), to[k] = way[k]; return dev_next(); }
static void burnet_link(U at, U k) {   // a reference in a list, with a table to hear by
    const U link = at + 8, next = 0x1c300 + k * 0x20, before = next + 0x10;
    *arena<U>(link) = ic_p(next), *arena<U>(link + 4) = ic_p(before), *arena<U>(next + 4) = *arena<U>(before) = ic_p(link);
    rpq_table(at, WORDY_TABLES + 0x40, {AUV(0, 7003456, AuAny, AuW)});
}
static U *__thiscall burnet_meeting(U *made, U one, const U *two) {
    h6_note<0x7753d0>((U)(uintptr_t)made, one, two[0], two[1]);
    for (U k = 0; k < 0x3c; k++) made[k] = dev_next();
    for (U k = 0; k < 3; k++) *(U *)((uint8_t *)made + 0xac + k * 0x14) = ic_p(0x1c000), burnet_link(h6_at(made) + 0xa8 + k * 0x14, k);
    return made;
}
static void burnet_meets(Rng &r) {
    strewn_args(r, 4), nt_handles(), au_floats(r, 0x15000, 0x15200, 90), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = r.range(0, 1) ? ic_p(0x14300) : 0, arena<U>(0x60)[2] = r.range(0, 1) ? ic_p(0x14600) : 0, arena<U>(0x60)[3] = (U)r.range(0, 5);
    const uint16_t length = (uint16_t)r.range(0, 4);
    for (U k = 0; k < 3; k++) *arena<U>(0x14198 + k * 0x300) = ic_p(0x15000), *arena<uint16_t>(0x1419e + k * 0x300) = r.range(0, 19) ? length : 7, *arena<uint16_t>(0x141a0 + k * 0x300) = r.range(0, 19) ? 0 : 1;
}
// a place looked for
static U __thiscall burnet_free(U self, U *place) { h6_note<0x98e350>(self, place[3]); for (U k = 0; k < 3; k++) place[k] = dev_next(); return BasilSo::out(0); }
static void burnet_looks(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<float>(0x60)[0] = tarragon_float(r, 1), rpv_global(0x1341354) = 0, rsr_ref(r, IC_SELF + 0x1c0, brief_often(r) ? brief_thing(0) : 0, 0, BRIEF_REFS);
    ic_self(0xb8) = (U)r.range(0, 15), *arena<float>(IC_SELF + 0xbc) = tarragon_float(r, 2.5f), ic_self(0x194) = (U)r.range(0, 2), *arena<float>(IC_SELF + 0x4d4) = r.range(0, 3) ? tarragon_float(r, 2) : 0, *arena<float>(IC_SELF + 0x41c) = tarragon_float(r, 1);
    for (U at : {0x4d8u, 0x4dcu, 0x4e0u}) ic_self(at) = (U)r.range(-1, 3);
    rpq_table(IC_SELF, swift_table(0), {{0xe0, (void *)rqa_thinks}, AUV(0x13c, 7003457, AuAny, AuW)});
}
// the sky
static U __thiscall burnet_nearer(float *its, U seconds, U to, U rate) { return h6_note<0x9e85f0>((U)(uintptr_t)its, *(U *)its, seconds, to, rate), *its = rpx_float() * 5, dev_next(); }
static U __thiscall burnet_scaled(U self, float *to, const U *from) { h6_note<0x9fbd30>(self, from[0], from[1], from[2], from[3]); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return dev_next(); }
static void burnet_sky(Rng &r) {
    strewn_args(r, 1), arena<float>(0x60)[0] = tarragon_float(r, 1), ic_self(0x60) = (U)r.range(0, 3), rpv_global(0x1341840) = ic_p(0x14000);
    for (U at = 0x1341a80; at < 0x1341c18; at += 4) *(float *)(uintptr_t)at = tarragon_float(r, 1);
    const float *const fog = (const float *)(uintptr_t)(0x10f1ea8 + ic_self(0x60) * 0x1c);
    for (U k = 0; k < 2; k++) *arena<float>(IC_SELF + 0xe8 + k * 4) = r.range(0, 4) ? fog[k] + r.real(-300, 300) : fog[k];
}
// a pose on a square
static U __thiscall burnet_cell(U self, U x, U z, uint8_t *to_x, uint8_t *to_z) { return h6_note<0x8bcc90>(self, x, z), *to_x = (uint8_t)(dev_next() % 9), *to_z = (uint8_t)(dev_next() % 9), dev_next(); }
static void burnet_next_to(Rng &r) {
    strewn_args(r, 2), betony_grid(r, 1), arena<U>(0x60)[0] = ic_p(0x14300), arena<U>(0x60)[1] = ic_p(0x14200), ic_self(0x94) = ic_p(0x14000), ic_self(0x98) = (U)r.range(0, 6);
    for (U k = 0; k < 6; k++) *arena<U>(0x14000 + k * 0x10) = (U)r.range(-2, 9), *arena<U>(0x14004 + k * 0x10) = (U)r.range(-2, 9), *arena<U>(0x14008 + k * 0x10) = r.next(), *arena<U>(0x1400c + k * 0x10) = (U)r.range(-9, 90);
}
// a shadow
static void burnet_shadow(Rng &r) { strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14300), arena<U>(0x60)[1] = ic_p(0x14340), arena<float>(0x60)[2] = tarragon_float(r, 9), au_floats(r, 0x14300, 0x1430c, 90), au_floats(r, 0x14340, 0x14370, 1), rpq_table(0x14000, swift_table(0), {AUV(8, 7003458, AuAt<0x14100>, AuW, AuW, AuW, AuW), AUV(0xc, 7003459, AuAny, AuW)}); }
// whom it goes after
static float *__thiscall burnet_there(U self, float *room) { h6_note<7003460>(self); for (U k = 0; k < 3; k++) room[k] = rpx_float() / 3; return room; }
static U __fastcall burnet_its(U self) { return dev_note(0xb7a5a0, self), *arena<U>(0x14400); }
static void burnet_after(Rng &r) {
    strewn_args(r, 2), nt_handles(), rpv_global(0x13ce74c) = 0, *arena<U>(0x14400) = r.range(0, 9) ? ic_p(0x14500) : 0, au_floats(r, 0x14330, 0x1433c, 90);
    ic_self(0x78) = r.range(0, 2) ? (U)r.range(0, 10) : 2, arena<U>(0x60)[0] = r.range(0, 2) ? (U)r.range(-1, 10) : 2, rsr_ref(r, IC_SELF + 0x84, r.range(0, 5) ? brief_thing(0) : 0, 0, BRIEF_REFS), burnet_link(IC_SELF + 0x80, 0);
    arena<U>(0x60)[1] = r.range(0, 5) || ic_self(0x78) == 2 ? ic_p(0x14000) : 0;
    for (U at : {0x14000u, (U)BRIEF_THINGS}) rpq_table(at, swift_table(0), {{8, (void *)burnet_there}, AUV(0x18, 7003461, AuAny, AuW)});
}
// a place turned
static U __thiscall burnet_stands(U self, U what, const U *place, const U *turn, U along, U half, U a, U b, U c, U d, U e) {
    h6_note<0xbc7940>(self, what, along, half, a, b, c, d), dev_note(0xbc7940, e);
    for (U k = 0; k < 3; k++) dev_note(0xbc7940, place[k]), dev_note(0xbc7940, turn[k]);
    return BasilMostly::out(0);
}
static float *__fastcall burnet_turned(float *to, U side) { dev_note(0xbc5d50, side); for (U k = 0; k < 16; k++) to[k] = rpx_float() / 143; return to; }
static void burnet_place(Rng &r) {
    strewn_args(r, 5), arena<U>(0x60)[1] = ic_p(0x14000), arena<U>(0x60)[2] = ic_p(0x14100), arena<U>(0x60)[4] = (U)r.range(0, 4), au_floats(r, 0x14000, 0x1400c, 90), au_floats(r, 0x14100, 0x14130, 1), *arena<U>(0x14130) = (U)r.range(0, 1) ? (U)r.range(0, 9) : (U)r.range(97, 104);
    ic_self(4) = ic_p(0x14200), *arena<U>(0x14210) = (U)r.range(0, 9), *arena<U>(0x14214) = (U)r.range(0, 9);
}
// moods
static U __thiscall burnet_member(U self, U which) { return h6_note<0x773710>(self, which), dev_next() % 5 ? ic_p(0x15000 + which % 8 * 0x200) : (U)(uintptr_t)AU_SELF; }
static int __thiscall burnet_holds(U self, U who) { return h6_note<7003462>(self, who), (int)(dev_next() % 5) - 3; }
static void burnet_mood(Rng &r) {
    strewn_args(r, 0), nt_handles(), rpv_global(0x1306920) = 0, rpv_global(0x1309e10) = 1, rsr_ref(r, IC_SELF + 0x4f0, r.range(0, 9) ? brief_thing(0) : 0, 0, BRIEF_REFS), rsr_ref(r, IC_SELF + 0x1f0, r.range(0, 2) ? brief_thing(1) : 0, 1, BRIEF_REFS + 0x40);
    *arena<U>(BRIEF_THINGS + 0x48) = (U)r.range(0, 6), rpq_table(BRIEF_THINGS + 0x200, swift_table(0), {{0x28, (void *)burnet_holds}}), rpq_table(IC_SELF, swift_table(1), {{0xe0, (void *)rqa_thinks}, AUV(0x144, 7003463, BasilSo, AuW)});
    static const U DOES[] = {7, 8, 0xe, 0x10, 0x10, 0x10, 0x10, 3};
    ic_self(0x190) = DOES[r.range(0, 7)], ic_self(0x194) = r.range(0, 5) ? (U)r.range(1, 2) * 2 : (U)r.range(0, 7), ic_self(0x11c) = (U)r.range(0, 3), ic_self(0xb8) = (U)r.range(0, 3), apt_set(IC_SELF + 0x120, (uint8_t)r.range(0, 3)), apt_set(IC_SELF + 0xc7, (uint8_t)(r.range(0, 5) == 0));
    *arena<uint16_t>(IC_SELF + 0x1a0) = (uint16_t)r.range(-2, 5), ic_self(0x504) = (U)r.range(0, 5), *arena<float>(IC_SELF + 0x418) = r.range(0, 2) ? tarragon_float(r, 1) : tarragon_float(r, 0.2f), *arena<float>(IC_SELF + 0x420) = tarragon_float(r, 1.1f), *arena<float>(IC_SELF + 0x430) = tarragon_float(r, 1.1f);
    for (U k = 0; k < 8; k++) *arena<U>(0x15190 + k * 0x200) = r.range(0, 4) ? 0x10 : 3, *arena<U>(0x15194 + k * 0x200) = (U)r.range(0, 7), *arena<uint16_t>(0x151a0 + k * 0x200) = (uint16_t)r.range(-2, 7);
}
// things by their grade
struct BurnetSeldom { typedef U T; static U out(U) { const U v = dev_next(); return (v & ~0xffu) | ((v >> 9) % 14 == 0); } };
static U __thiscall burnet_next(U self, U object) { h6_note<0x4cce80>(self, object); return dev_next() % 9 ? ic_p(0x15000 + dev_next() % 14 * 0x300) : 0; }
static U __thiscall burnet_room(U *all, U many) { h6_note<0x6f11e0>(0, all[0], all[1], many), all[0] = ic_p(0x18000), all[1] = dev_next() % 3 ? many : dev_next() % 9; return dev_next(); }
static void burnet_listed(Rng &r) {
    strewn_args(r, 0), rpv_global(0x12f4e4c) = ic_p(0x14000), rpv_global(0x12f51b4) = (U)r.range(0, 2), rpv_global(0x13cdfe4) = ic_p(0x14100), rpv_global(0x1306154) = 0;
    *arena<U>(0x14064) = ic_p(0x14200), *arena<U>(0x14200) = r.range(0, 9) ? r.next() | 1 : 0, *arena<U>(0x14208) = r.range(0, 9) ? ic_p(0x15000) : 0, *arena<U>(0x14134) = (U)r.range(0, 4);
    for (U k = 0; k < 14; k++) {
        const U object = 0x15000 + k * 0x300, thing = object + 0x40;
        rpq_table(object, swift_table(0), {{4, (void *)rsr_class}}), *arena<U>(object + 0x18) = ic_p(object + 0x20), *arena<U>(object + 0x1c) = r.range(0, 12) ? 3 : 0;
        for (U i = 0; i < 3; i++) *arena<U>(object + 0x20 + i * 4) = r.range(0, 12) ? ic_p(object + 0x24) : 0;
        *arena<U>(object + 0x34) = 0x40, *arena<U>(thing + 0x70) = r.range(0, 9) ? 2 : (U)r.range(0, 3), *arena<U>(thing + 0xa8) = ic_p(0x14300 + k * 4), apt_set(0x14300 + k * 4, (uint8_t)(r.range(0, 9) ? r.next() : 0x13));
        apt_byte(r, thing + 0x24c, 3), *arena<float>(thing + 0x230) = (float)r.range(0, 9);
        rpq_table(thing, swift_table(1), {AUV(0x38, 7003464, BurnetSeldom, AuW)}), rpq_table(thing + 0x140, swift_table(2), {AUV(0x3c, 7003465, BurnetSeldom, AuW), AUV(0x5c, 7003466, BurnetSeldom, AuW)});
    }
    *arena<U>(0x14500 + 0xd0) = (U)r.range(0, 4), rpq_table(0x14544, swift_table(3), {AUV(0x18, 7003467, AuFloat, AuW)}), *arena<U>(0x14670) = r.range(0, 2) ? 2 : 1;
    swift_ref(r, IC_SELF + 0x84, 0x14, brief_thing(0)), apt_set(IC_SELF + 0xd0, (uint8_t)r.next());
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
            {0x464060, burnet_pictures, given, {{0x463640, (void *)burnet_picture}}, {0x1106e4c, 0x1106e38}, 40000},
            {0x9c6b90, burnet_clear, nothing, {AUC(a63450, AuAt<AU_A>), AU(9cca30, AuAny, AuW, AuW), AU(9cbbb0, AuAny, AuW, AuW)}, {0x13429a8}, 60000},
            {0x573c00, burnet_walk, given, {{0x5da220, (void *)burnet_ahead}, AU(564420, AuAny, AuW), AU(56b290, AuAny, AuW), {0x50bea0, (void *)hyssop_slant}}, {}, 60000},
            {0x85cc50, burnet_square, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U, U, U, U))fn)(ic_p(BRIGHT_OUT), ic_p(0x14000), a[0], a[1], a[2], a[3], a[4]); }, {AUC(40a090, AuAt<0x14b00>), known, {0x85cb30, (void *)burnet_sided}}, {}, 60000},
            {0x9eef30, burnet_pointed, answers_two, {AUC(a63450, AuAt<AU_A>), {0xcd79c0, (void *)burnet_through}, {0x9f21d0, (void *)burnet_met}}, {0x13429a8, 0x12f83f0}, 60000},
            {0xaca430, burnet_hue, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]), 0u; }, {}, {}, 20000},
            {0x776200, burnet_meets, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); }, {all_there, known, chance, handle, {0x7753d0, (void *)burnet_meeting}, {0x7e5190, (void *)burnet_way}, AU(8055c0, AuAny, AuW, AuW), AU(7ca730, AuAny, AuW, AuW)}, {}, 40000},
            {0x75bdd0, burnet_looks, given, {chance, AU(7cd220, AuAny, AuW, AuW, AuW), {0x98e350, (void *)burnet_free}, AU(7c6280, AuAny, AuW, AuIn<4>, AuW, AuW), AU(7c31e0, AuAny, AuW, AuW, AuW), {0x42e030, (void *)feels_empty}, unlinked}, {0x1341354}, 60000},
            {0x9e89a0, burnet_sky, given, {{0x9e85f0, (void *)burnet_nearer}, AUC(dddb98, AuUpTo<4>, AuW, AuW), AUC(425920, AuAny), {0x9fbd30, (void *)burnet_scaled}, AU(9e84e0, AuAny, AuW, AuIn<3>), AUC(47daa0, AuAt<0x14100>)}, {0x1341840}, 40000},
            {0x557ee0, burnet_next_to, given_two, {AUC(40a090, AuAt<0x14b00>), known, {0x8bcc90, (void *)burnet_cell}}, {}, 60000},
            {0xbf8f30, burnet_shadow, answers_three, {AUF(bec340, AuAt<0x14000>, AuW, AuW, AuW), AUF(be8fe0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 30000},
            {0xb13700, burnet_after, says_two, {handle, no_handle, AU(8055c0, AuAny, AuW, AuW), {0xb7a5a0, (void *)burnet_its}, AU(b448b0, AuAt<0x14300>, AuW)}, {0x13ce74c}, 60000},
            {0xbc8110, burnet_place, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]) & 0xff; }, {{0xbc7940, (void *)burnet_stands}, {0xbc5d50, (void *)burnet_turned}, {0xbedac0, (void *)&betony_square<0xbedac0>}}, {}, 40000},
            {0x75e0d0, burnet_mood, nothing, {chance, {0x42e030, (void *)feels_empty}, no_handle, unlinked, {0x773710, (void *)burnet_member}, AU(7cafc0, AuAny, AuW, AuIn<1>)}, {0x1306920, 0x1309e10}, 40000},
            {0x6f5a50, burnet_listed, nothing, {AU(6f5680, AuAny, AuW), {0x6f11e0, (void *)burnet_room}, {0x4cce80, (void *)burnet_next}, AU(aa0250, AuMaybe<0x14500>, AuW, AuW), AU(a89450, AuMaybe<0x14600>, AuW, AuW), AU(6fd860, BasilSo, AuW, AuW, AuW), AU(6f5880, AuAny, AuW), AU(6f22f0, AuAny, AuW), AUC(bce010, AuAny, AuW)}, {0x12f4e4c, 0x12f51b4, 0x13cdfe4, 0x1306154}, 40000},
        });
    }
#endif
