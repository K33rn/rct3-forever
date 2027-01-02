// Longer ones, each of its own (forever/src/rewrite/repeats_zzzzzzzzzm.cpp).
#if EQUIV_PART == 1
enum : U { HAWKBIT_A = 0x14000, HAWKBIT_B = 0x14800, HAWKBIT_C = 0x15000, HAWKBIT_D = 0x15800, HAWKBIT_E = 0x16000, HAWKBIT_F = 0x17000, HAWKBIT_G = 0x18000 };
// visitors who use a thing
static U __thiscall hawkbit_stops(U self, U how, U more) { return h6_note<0x7cd220>(self, how, more), ic_self(0x190) = how, ic_self(0x194) = more, dev_next(); }
static U *__thiscall hawkbit_place(U what, float *to, U which) { h6_note<0x81cb60>(what, which); for (U k = 0; k < 16; k++) to[k] = dev_next() % 9 ? rpx_float() : -0.0f; return (U *)to; }
static U __thiscall hawkbit_walks(U self, const U *to, const U *faces, U far_off) { h6_note<0x7c2f40>(self, to[0], to[1], to[2], faces[0], faces[1], faces[2], far_off); return (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static U __fastcall hawkbit_attraction(U what) { return dev_note(0x833850, what), ic_p(HAWKBIT_B); }
static U __fastcall hawkbit_free(U what) { return dev_note(0x81cb30, what), dev_next() % 4 - 1; }
static U __fastcall hawkbit_many(U what) { return dev_note(0x81cb00, what), *arena<U>(HAWKBIT_A + 0x68) + (dev_next() % 3 == 0); }
static U __thiscall hawkbit_gone(U self, U time) { return h6_note<0x7c4970>(self, time), dev_next() % 4; }
static void hawkbit_using(Rng &r) {
    strewn_args(r, 0), *arena<float>(0x60) = r.real(0, 3), rpv_global(0x130b4d0) = 0, swift_ref(r, IC_SELF, 0x1d0, r.range(0, 9) ? ic_p(HAWKBIT_A) : 0), betony_class<0x10e00>(r, HAWKBIT_A, 0, {}, r.range(0, 9) ? 1 : 0);
    *arena<U>(HAWKBIT_B + 0x7c) = r.next(), *arena<U>(HAWKBIT_B + 0x58) = r.next(), au_floats(r, HAWKBIT_B + 0x120, HAWKBIT_B + 0x12c, 90), *arena<U>(HAWKBIT_A + 0x68) = (U)r.range(-1, 4);
    rpq_table(IC_SELF, swift_table(1), {AUV(0x158, 7004349, AuAny, AuW), AUV(0x13c, 7004350, AuAny, AuW)});
    ic_self(0x190) = r.range(0, 6) ? 0xc : (U)r.range(0, 1), ic_self(0x194) = (U)r.range(0, 6), ic_self(0xb8) = (U)r.range(0, 0x50), *arena<float>(IC_SELF + 0xbc) = r.real(0, 12), *arena<float>(IC_SELF + 0x118) = r.real(0, 3), ic_self(0x2b8) = (U)r.range(-1, 4), *arena<float>(IC_SELF + 0x4d8) = r.range(0, 9) ? r.real(0, 0.5f) : 0.1f;
}
// a brush
static U __thiscall hawkbit_pointed(U land, U from, U *to, U none) { h6_note<0x8d6e90>(land, from, none); to[0] = h6_v((float)(dev_next() % 1000) / 50), to[2] = h6_v((float)(dev_next() % 1000) / 50); return (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static U __thiscall hawkbit_square(U grid, float x, float z, uint8_t *column, uint8_t *row) {
    h6_note<0x8bcc90>(grid, h6_v(x), h6_v(z));
    const bool is_exact = dev_next() % 3 != 0;
    *column = is_exact ? (uint8_t)(x / 4) : (uint8_t)dev_next(), *row = is_exact ? (uint8_t)(z / 4) : (uint8_t)dev_next();
    return dev_next();
}
static void hawkbit_brush(Rng &r) {
    static const float SIZES[] = {1, 1.5f, 2, 2.99f, 3, 4, 5, 0.5f, 9, 300, 0};
    strewn_args(r, 1), *arena<U>(HAWKBIT_A + 0x54) = ic_p(HAWKBIT_B), ic_self(0x14c) = r.range(0, 9) ? ic_p(HAWKBIT_C) : 0, *arena<float>(HAWKBIT_C) = SIZES[r.range(0, 2) ? r.range(0, 1) : r.range(0, 10)];
    *arena<uint8_t>(HAWKBIT_B + 4) = (uint8_t)r.range(1, 7), *arena<uint8_t>(HAWKBIT_B + 5) = (uint8_t)r.range(1, 7), *arena<float>(HAWKBIT_B + 0xc) = r.range(0, 3) ? 0 : r.real(-9, 9), *arena<float>(HAWKBIT_B + 0x10) = r.range(0, 3) ? 0 : r.real(-9, 9), *arena<float>(HAWKBIT_B + 0x14) = *arena<float>(HAWKBIT_B + 0x18) = 4;
}
// what came in
static U __stdcall hawkbit_now() { return dev_note(0xf26188, 1), *arena<U>(0x70); }
static U __thiscall hawkbit_came(U self, U *to) {
    h6_note<0xbffdc0>(self);
    U when = ic_self(0x174) + dev_next() % 20, order = *arena<U>(0x74);
    const U many = dev_next() % 5;
    for (U k = 0; k < many; k++, to += 5) to[0] = dev_next(), to[1] = dev_next(), to[2] = when += dev_next() % 9, to[3] = order += 1 + dev_next() % 7, to[4] = dev_next();
    return many;
}
static void hawkbit_inputs(Rng &r) {
    strewn_args(r, 0), *arena<float>(0x60) = r.real(0, 2), ic_self(0x164) = (U)r.range(0, 3), ic_self(0x144) = r.range(0, 1) ? ic_p(HAWKBIT_A) : 0, rpv_global(0x10f2ec0) = r.range(0, 3) ? 0xffffff : 0xff00ffff, rpv_global(0xf26188) = (U)(uintptr_t)(void *)hawkbit_now;
    *arena<U>(0x70) = r.range(0, 5) ? ic_self(0x174) + (U)(r.range(0, 9) ? r.range(1, 60) : -r.range(1, 9)) : ic_self(0x174), *arena<U>(0x74) = r.next();   // (the original looks at one it never filled in, past the last: never one that fits)
    for (U k = 0; k < 3; k++) ic_self(0x148 + k * 4) = ic_p(HAWKBIT_B + k * 0x40), rpq_table(HAWKBIT_B + k * 0x40, swift_table(0), {AUV(0x18, 7004351, AuAny, AuW), AUV(0x1c, 7004352, AuAny, AuW, AuIn<5>)});
}
// what falls
static U __fastcall hawkbit_falls(U its, float *from, float *to) { dev_note(0x864150, its); for (U k = 0; k < 3; k++) dev_note(0x864150, h6_v(from[k])), dev_note(0x864150, h6_v(to[k])), from[k] = rpx_float(), to[k] = rpx_float(); return dev_next(); }
static U *__thiscall hawkbit_named(U *ref, const char *name, U from, U one) { return ra_letters(0x403f30, name), dev_note(0x403f30, from), dev_note(0x403f30, one), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
static void hawkbit_falling(Rng &r) {
    strewn_args(r, 0), au_floats(r, 0x100, 0x110, 90), ic_self(0x64) = ic_p(HAWKBIT_A), au_floats(r, HAWKBIT_A + 0x90, HAWKBIT_A + 0x9c, 9), ic_self(0x80) = (U)r.range(0, 7), ic_self(0x88) = r.range(0, 2) ? (U)r.range(0, 99) : ~0u;
    for (U at : {0x13d29c0u, 0x13d29c4u, 0x13d29c8u}) rpv_global(at) = h6_v(r.real(-9, 9));
    rpq_table(IC_SELF - 0x44, swift_table(0), {AUV(0x1c, 7004353, AuAny, AuW, AuW), AUV(0x20, 7004354, AuAny, AuW, AuW), AUV(0x24, 7004355, AuAny, AuW, AuW), AUV(0x28, 7004356, AuAny, AuW, AuW), AUV(0x2c, 7004357, AuAny, AuW, AuW)});
}
// buttons
static U __thiscall hawkbit_room(U *list, U many) { return h6_note<0x6856e0>((U)(uintptr_t)list, list[0], list[1], many), list[0] = ic_p(HAWKBIT_B), list[1] = many, dev_next(); }
static U __thiscall hawkbit_button_told(U room, U none, U *name, U whose) { return h6_note<0x685bd0>(room, none, whose), nb_note(0x685bd0, (U *)(uintptr_t)name[0]), ic_p(HAWKBIT_C + dev_next() % 4 * 0x200); }
static void *__cdecl hawkbit_memory(U size) { return re_alloc(size); }
static void hawkbit_buttons(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(0x60) = (U)r.range(-1, 5), ic_self(0x274) = r.range(0, 3) ? (U)r.range(6, 9) : (U)r.range(-1, 5), ic_self(0x578) = r.range(0, 5) ? ic_p(HAWKBIT_A) : 0, ic_self(0x57c) = ic_self(0x578) ? (U)r.range(-1, 4) : 0;
    au_floats(r, IC_SELF + 0x180, IC_SELF + 0x18c, 300), au_floats(r, IC_SELF + 0x2a4, IC_SELF + 0x2a8, 3), rpv_global(0x12f843c) = r.next(), rpv_global(0x12fb8e4) = r.next(), rpv_global(0x13037e0) = ic_p(HAWKBIT_F), au_floats(r, HAWKBIT_F + 4, HAWKBIT_F + 0xc, 20);
    for (U k = 0; k < 4; k++) *arena<U>(HAWKBIT_A + k * 4) = r.range(0, 3) ? ic_p(HAWKBIT_C + k * 0x200) : 0, rpq_table(HAWKBIT_C + k * 0x200, swift_table(0), {AUV(0, 7004358, AuAny, AuW, AuW)}), au_floats(r, HAWKBIT_C + k * 0x200 + 0x7c, HAWKBIT_C + k * 0x200 + 0x8c, 300);
}
// scenery
static U __thiscall hawkbit_kind(U part) { return h6_note<7004359>(part), part - 0x40 + 0x200; }
static U __thiscall hawkbit_box(U part, int *to) { h6_note<7004360>(part); for (U k = 0; k < 6; k++) to[k] = (int)(dev_next() % 12) - 1; return dev_next(); }
static U __thiscall hawkbit_heights(U grid, U column, U row, float *low, float *high) { return h6_note<0x8bcf80>(grid, column, row), *low = rpx_float(), *high = rpx_float(), dev_next(); }
static U __thiscall hawkbit_looked(U about, U x, U z, U self) { h6_note<0x48c620>(about, x, z, self, ic_self(0x100)); if (dev_next() % 3 == 0) ic_self(0x1a0) = dev_next() % 6; if (dev_next() % 5 == 0) ic_self(0x100) = dev_next(); return dev_next(); }
static U __fastcall hawkbit_shape(U *box) { return dev_note(0x843900, 1), box[5] = 0, dev_next(); }
static U __thiscall hawkbit_theme(U self) { return h6_note<7004361>(self), dev_next() % 5; }
static void hawkbit_scenery(Rng &r) {
    strewn_args(r, 0), ic_self(0xb8) = (U)r.range(0, 1), ic_self(0xb4) = ic_p(HAWKBIT_F), rpq_table(HAWKBIT_F, swift_table(1), {{0xa4, (void *)hawkbit_theme}}), *arena<U>(HAWKBIT_A + 0x54) = ic_p(HAWKBIT_A + 0x100), *arena<uint8_t>(HAWKBIT_A + 0x104) = (uint8_t)r.range(1, 12), *arena<uint8_t>(HAWKBIT_A + 0x105) = (uint8_t)r.range(1, 12), rpv_global(0x1106d08) = h6_v(r.real(-2, 2));
    ic_self(0x198) = ic_p(HAWKBIT_B), rpv_global(0x12f5608) = 0;
    for (U k = 0; k < 6; k++) *arena<float>(HAWKBIT_B + k * 4) = r.range(0, 4) ? r.real(0, r.range(0, 1) ? 90.0f : 9.0f) : 0;
    for (U k = 0; k < 4; k++) {
        const U piece = HAWKBIT_C + k * 0x400;
        rpq_table(piece + 0x40, swift_table(0), {{0x94, (void *)hawkbit_kind}, {0x1c, (void *)hawkbit_box}}), swift_ref(r, piece, 0x16c, k < 3 && r.range(0, 9) ? ic_p(piece + 0x400) : 0, 0, k);
        *arena<U>(piece + 0x210) = (U)r.range(2, 6), *arena<U>(piece + 0x218) = r.range(0, 4) ? r.next() & ~0x40u : r.next(), *arena<U>(piece + 0x264) = (U)r.range(-1, 9), *arena<U>(piece + 0x268) = (U)r.range(-1, 9), *arena<U>(piece + 0x26c) = (U)r.range(-20, 20), *arena<U>(piece + 0x64) = (U)r.range(-1, 12), *arena<U>(piece + 0x68) = (U)r.range(-1, 12), *arena<U>(piece + 0x6c) = (U)r.range(-20, 20);
    }
}
// sheets
static U __thiscall hawkbit_rect_as(U *to, const U *from) { for (U k = 0; k < 4; k++) dev_note(0xbe7450, from[k]), to[k] = from[k]; return dev_note(0xbe7450, h6_at(to)), dev_next(); }
static U __thiscall hawkbit_cut(U all, const U *where, const U *within, U none, U *to, U *to_within, U none_too, float *clear) {
    h6_note<0x691d80>(all, where[0], where[3], none, none_too), dev_note(0x691d80, within ? within[0] : 0), dev_note(0x691d80, within ? within[3] : 1);
    for (U k = 0; k < 4; k++) to[k] = dev_next(), to_within[k] = dev_next();
    *clear = dev_next() % 2 ? rpx_float() : -1.0f;
    return (dev_next() & ~0xffu) | (dev_next() % 4 != 0);
}
static U __thiscall hawkbit_more_sheets(U *all, U many) { return h6_note<0x693300>((U)(uintptr_t)all, many), memcpy(arena<U>(HAWKBIT_B), (void *)(uintptr_t)all[0], 0x200), all[0] = ic_p(HAWKBIT_B), all[1] = many, dev_next(); }
static U __thiscall hawkbit_more_pieces(U *all, U many) { return h6_note<0x6930b0>((U)(uintptr_t)all, many), all[0] = ic_p(HAWKBIT_E), all[1] = many, dev_next(); }
static void hawkbit_sheets(Rng &r) {
    strewn_args(r, 0), au_floats(r, 0x100, 0x140, 9);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[1] = ic_p(0x110), a[2] = r.range(0, 1) ? ic_p(0x118) : 0, a[3] = r.range(0, 2) ? r.next() | 1 : 0, a[4] = r.range(0, 1) ? ic_p(0x120) : 0, *(float *)&a[5] = r.range(0, 2) ? r.real(-1, 1) : -1.0f;
    const U many = (U)r.range(0, 4);
    rpv_global(0x12f8614) = ic_p(HAWKBIT_A), rpv_global(0x12f861c) = many, rpv_global(0x12f8618) = r.range(0, 2) ? 8 : many, rpv_global(0x12f84cc) = ic_p(HAWKBIT_C), rpv_global(0x12f84d0) = 4;
    for (U k = 0; k < 5; k++) au_floats(r, HAWKBIT_A + k * 0x40 + 0x20, HAWKBIT_A + k * 0x40 + 0x30, 9);
    for (U k = 0; k < 4; k++) *arena<uint16_t>(HAWKBIT_C + k * 0x40 + 0x14) = (uint16_t)k, *arena<uint16_t>(HAWKBIT_C + k * 0x40 + 0x16) = r.range(0, 2) ? (uint16_t)r.range(0, 3) : 0xffff;
    rpv_global(0x10eedb4) = (r.next() & ~0xffffu) | (r.range(0, 2) ? (U)r.range(0, 3) : 0xffff), rpv_global(0x10eedcc) = r.range(0, 1) ? (U)r.range(0, 3) << 16 | (U)r.range(0, 3) : 0xffff | (U)r.range(0, 3) << 16;
}
// shadows
static U *__thiscall hawkbit_effect(U *to, const U *number, const U *pass, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *) { return dev_note(0xc73150, *number), dev_note(0xc73150, *pass), to[0] = *number, to[1] = dev_next(), to; }
static U __thiscall hawkbit_effect_set(U self, U all, const U *effect) {
    h6_note<7004362>(self, all, effect[0], effect[1], ic_self(0x1cb0), ic_self(0x1cac), ic_self(0x2138));
    const U *const looks = (const U *)(uintptr_t)ic_self(0x2134);
    for (U k = 0; k < 17; k++) if (k != 1 && k != 7) dev_note(7004362, looks[k]);
    if (dev_next() % 3 == 0) ic_self(0x1cb0) = 0;
    return dev_next();
}
static void hawkbit_shadows(Rng &r) {
    strewn_args(r, 0), rc_noise(r, 0x100, 0x180), *arena<U>(0x60) = (U)r.range(0, 40), ic_self(0x2138) = ic_p(HAWKBIT_D), rpq_table(IC_SELF, swift_table(1), {{0xb0, (void *)hawkbit_effect_set}});
    const U many = (U)r.range(0, 4);
    *arena<U>(HAWKBIT_A) = ic_p(many ? HAWKBIT_A + 0x40 : HAWKBIT_A + 0xc), *arena<U>(HAWKBIT_A + 0xc) = 0;
    for (U k = 0; k < many; k++) {
        const U node = HAWKBIT_A + 0x40 + k * 0x10, its = HAWKBIT_B + k * 0x20, shape = HAWKBIT_C + (U)r.range(0, 3) * 0x20;
        *arena<U>(node) = ic_p(k + 1 < many ? node + 0x10 : HAWKBIT_A + 0xc), *arena<U>(node + 8) = ic_p(its), *arena<U>(its + 0xc) = ic_p(shape), *arena<U>(its + 0x10) = ic_p(HAWKBIT_D + (U)r.range(0, 1) * 0x100);
    }
    for (U k = 0; k < 4; k++) *arena<U>(HAWKBIT_C + k * 0x20 + 4) = (r.next() & ~0xffffu) | (U)r.range(1, 3), rpq_table(HAWKBIT_C + k * 0x20, swift_table(0), {AUV(4, 7004363, AuAny, AuW)});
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
#define HAWKBIT_USING(at, ...) {0x##at, hawkbit_using, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {{0x7cd220, (void *)hawkbit_stops}, {0x81cb60, (void *)hawkbit_place}, {0x7c2f40, (void *)hawkbit_walks}, {0x833850, (void *)hawkbit_attraction}, AU(7c3100, AuAny, AuW), AU(7c2f90, AuAny, AuW), AU(81d6e0, AuAny, AuW, AuW, AuW), AU(75a550, AuAny, AuW, AuW), __VA_ARGS__}, {0x130b4d0}, 60000}
            HAWKBIT_USING(75ca40, {0x81cb30, (void *)hawkbit_free}, AU(81ce40, AuMaybe<HAWKBIT_A>, AuW, AuW), AU(81cf00, AuMaybe<HAWKBIT_A>, AuW, AuW)),
            HAWKBIT_USING(7ec8f0, {0x81cb00, (void *)hawkbit_many}, {0x7c4970, (void *)hawkbit_gone}, AU(7c9e60, AuAny, AuW, AuIn<3>)),
            {0x8f93a0, hawkbit_brush, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {AUC(40a090, AuAt<HAWKBIT_A>), AU(800860, AuAny, AuW), {0x8d6e90, (void *)hawkbit_pointed}, {0x8bcc90, (void *)hawkbit_square}, AU(8d34d0, AuAny, AuW, AuW, AuB, AuB, AuB, AuB)}, {}, 60000},
            {0xc009b0, hawkbit_inputs, [](void *fn) { *arena<double>(0x68) = (double)((long double(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)); return 0u; }, {{0xbffdc0, (void *)hawkbit_came}, AU(c00880, AuAny, AuW), AU(bd2b80, AuAny, AuW, AuW)}, {0xf26188, 0x10f2ec0}, 40000},
            {0xb49b70, hawkbit_falling, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0x864150, (void *)hawkbit_falls}, AUC(8ea330, AuAt<HAWKBIT_B>), {0x403f30, (void *)hawkbit_named}, AU(8ea090, AuMaybe<HAWKBIT_C>, AuW, AuW), AU(8eb0f0, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW, AuW, AuW, AuW), AU(8e8460, AuAny, AuW, AuW, AuW), AU(8e83b0, AuAny, AuW, AuW, AuW), AU(8e81e0, AuAny, AuW, AuW, AuW), AU(8e8140, AuAny, AuW, AuW, AuIn<3>, AuIn<3>), {0xbd1880, (void *)&hogweed_ended<0xbd1880>}, AUC(425920, AuAt<HAWKBIT_D>), AU(9fb360, AuAny, AuW, AuW, AuIn<3>, AuIn<3>)}, {0x13d29c0, 0x13d29c4, 0x13d29c8}, 20000},
            {0x686260, hawkbit_buttons, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {{0xbcdfc0, (void *)hawkbit_memory}, {0x6856e0, (void *)hawkbit_room}, {0xbcf850, (void *)nb_text_from}, {0x6a39d0, (void *)rpv_name_for}, {0x685bd0, (void *)hawkbit_button_told}, {0x4040f0, (void *)keen_ref_called}, AU(bd14e0, AuAny, AuW, AuIn<1>), {0xbd1880, (void *)&hogweed_ended<0xbd1880>}, AU(67a7a0, AuAny, AuW, AuW), AU(67b4b0, AuAny, AuW, AuW, AuW), AU(67b800, AuAny, AuW, AuW, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x12f843c, 0x12fb8e4, 0x13037e0}, 10000},
            {0x5003f0, hawkbit_scenery, [](void *fn) { *arena<double>(0x68) = (double)((long double(__fastcall *)(void *))fn)(AU_SELF); return 0u; }, {AU(59b030, AuAny, AuW), AU(5d4fd0, AuMaybe<HAWKBIT_C>, AuW), AU(5316a0, AuMaybe<HAWKBIT_C>, AuW, AuW), {0x843900, (void *)hawkbit_shape}, AUC(40a090, AuAt<HAWKBIT_A>), AU(800860, AuAny, AuW), {0x8bcf80, (void *)hawkbit_heights}, AUC(44cc40, AuAt<HAWKBIT_D>), {0x48c620, (void *)hawkbit_looked}}, {0x1106d08, 0x12f5608}, 20000},
            {0x6948f0, hawkbit_sheets, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5]) & 0xff; }, {{0x693300, (void *)hawkbit_more_sheets}, {0x6930b0, (void *)hawkbit_more_pieces}, {0x691d80, (void *)hawkbit_cut}, {0xbe7450, (void *)hawkbit_rect_as}}, {0x12f8614, 0x12f8618, 0x12f861c, 0x12f84cc, 0x12f84d0, 0x10eedb4, 0x10eedcc}, 40000},
            {0xc9b600, hawkbit_shadows, [](void *fn) { ((void(__thiscall *)(void *, U, void *, void *, void *))fn)(AU_SELF, *arena<U>(0x60), arena<void>(0x100), arena<void>(0x140), arena<void>(HAWKBIT_A)), ic_self(0x2134) = 0; return 0u; }, {{0xc73150, (void *)hawkbit_effect}, AU(c96dc0, AuAny, AuW, AuW)}, {}, 20000},
        });
    }
#endif
