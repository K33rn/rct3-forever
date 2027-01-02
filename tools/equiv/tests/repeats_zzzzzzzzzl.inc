// Longer ones, each of its own (forever/src/rewrite/repeats_zzzzzzzzzl.cpp).
#if EQUIV_PART == 1
enum : U { HOGWEED_A = 0x14000, HOGWEED_B = 0x14800, HOGWEED_C = 0x15000, HOGWEED_D = 0x15800, HOGWEED_E = 0x16000, HOGWEED_F = 0x17000, HOGWEED_G = 0x18000 };
// controls
static U __thiscall hogweed_none(U *to, U how) { return dev_note(0xbd05b0, how), *to = (U)(uintptr_t)re_text(""), dev_next(); }
static U *__thiscall hogweed_filler(U *room, U **name, U colour, float strong) { return h6_note<0xc66d30>(h6_at(room) < 0x20000 ? h6_at(room) : 0, colour, strong), nb_note(0xc66d30, *name), room[0] = dev_next(), room; }
static U *__thiscall hogweed_bar(U *room, U **name, U how, U *filler) { nb_note(0xc69910, *name), dev_note(0xc69910, how), dev_note(0xc69910, filler ? h6_at(filler) : 0); for (U k = 0; k < 0x3f; k++) room[k] = k; return room; }
template <U AT> static U __thiscall hogweed_bar_told(const U *bar, const U *rect) { for (U k = 0; k < 0x3e; k++) dev_note(AT, bar[k]); dev_note(AT, bar[0x3e] & 0xff); for (U k = 0; k < 4; k++) dev_note(AT, rect[k]); return dev_next(); }
static U __thiscall hogweed_filled(const U *filler, const U *rect) { dev_note(0xc62670, filler[0]); for (U k = 0; k < 4; k++) dev_note(0xc62670, rect[k]); return dev_next(); }
template <U AT> static U __fastcall hogweed_ended(const U *its) { return dev_note(AT, its[0]), dev_next(); }
static U *__thiscall hogweed_where(U self, U *to, const U *over) { h6_note<7004333>(self, over[0], over[3]); for (U k = 0; k < 4; k++) to[k] = h6_v(rpx_float()); return to; }
static U *__thiscall hogweed_seen(U self, U *to, const U *over) { h6_note<0xc5e300>(self, over[0], over[3]); for (U k = 0; k < 4; k++) to[k] = h6_v(rpx_float()); return to; }
static float __thiscall hogweed_part(U self) { return h6_note<7004334>(self), rpx_float() / 90; }
static U __thiscall hogweed_smaller(U *rect, const U *by) { for (U k = 0; k < 4; k++) dev_note(0xbe7450, rect[k]), dev_note(0xbe7450, by[k]); rect[dev_next() % 4] = h6_v(rpx_float()); return dev_next(); }
static U *__thiscall hogweed_common(const U *rect, U *to, const U *over) { for (U k = 0; k < 4; k++) dev_note(0xbe7470, rect[k]), dev_note(0xbe7470, over[k]), to[k] = h6_v((float)(dev_next() % 5 + (k > 1 ? 3 : 0))); return to; }
static U *__thiscall hogweed_colour(U *to, U red, U green, U blue) { return dev_note(0x402bf0, red), dev_note(0x402bf0, green), dev_note(0x402bf0, blue), *to = dev_next(), to; }
static void hogweed_control(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x2c) = 0x8000, rpv_global(0x13e6d00) = ic_p(HOGWEED_A), au_floats(r, HOGWEED_A + 0x194, HOGWEED_A + 0x19c, 9), au_floats(r, 0x100, 0x110, 300);
    rpq_table(IC_SELF, swift_table(0), {{0x70, (void *)hogweed_where}}), rpq_table(HOGWEED_B, swift_table(1), {{0x14, (void *)hogweed_part}});
    ic_self(0x1c) = r.range(0, 5) ? r.next() & ~0x80000u : r.next(), ic_self(0xbc) = r.range(0, 3) ? ic_p(HOGWEED_B) : 0, *arena<U>(HOGWEED_A + 0x190) = r.range(0, 1) ? ic_p(IC_SELF) : 0;
    for (U at : {0x12u, 0xf8u, 0xf9u}) apt_byte(r, IC_SELF + at, 1);
}
// what stands in an area
static U __fastcall hogweed_thing(U handle) { return dev_note(0x41b040, handle), handle % 7 ? ic_p(HOGWEED_C + handle % 7 * 0x100) : 0; }
static U __thiscall hogweed_bounds(U place, float *least, float *most) {
    h6_note<0x48caf0>(place, *(U *)&least[3], *(U *)&most[3]);
    for (U k = 0; k < 3; k++) least[k] = (float)(dev_next() % 100) / 7, most[k] = least[k] + (float)(dev_next() % 50) / 7;
    return dev_next();
}
static U __thiscall hogweed_square(U ground, U x, U z, uint8_t *column, uint8_t *row) { return h6_note<0x8bcc90>(ground, x, z), *column = (uint8_t)(dev_next() % 4), *row = (uint8_t)(dev_next() % 4), dev_next(); }
static void hogweed_area(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x60) = (U)r.range(-1, 6), ic_self(0x60) = ic_p(HOGWEED_A), ic_self(0x64) = (U)r.range(0, 3), ic_self(0x68) = ic_p(HOGWEED_B), ic_self(0x6c) = (U)r.range(1, 9);
    *arena<float>(IC_SELF + 0x30) = r.real(-4, 9), *arena<float>(IC_SELF + 0x38) = r.real(-4, 9), *arena<float>(IC_SELF + 0x40) = r.real(8, 30), *arena<float>(IC_SELF + 0x48) = r.real(8, 30);
    *arena<uint8_t>(HOGWEED_A + 4) = (uint8_t)r.range(4, 6), au_floats(r, HOGWEED_A + 0xc, HOGWEED_A + 0x1c, 9), *arena<U>(HOGWEED_A + 0x24) = ic_p(HOGWEED_E);
    const int often = r.range(0, 9);
    for (U k = 0; k < 40; k++) *arena<uint8_t>(HOGWEED_E + k * 0x18 + 0x12) = (uint8_t)(r.range(0, 9) < often ? r.next() | 8 : r.next() & ~8u);
    for (U k = 0; k < 6; k++) ic_self(0x70 + k * 4) = r.next() % 200;
    for (U k = 0; k < 7; k++) {
        const U its = HOGWEED_C + k * 0x100;
        *arena<U>(its + 0x9c) = ic_p(HOGWEED_D + k * 0x80), *arena<U>(HOGWEED_D + k * 0x80 + 0x48) = (U)(r.range(0, 1) ? 4 : r.range(0, 0x2b)), rpq_table(its + 0x40, swift_table(0), {AUV(0, 7004335, AuNo, AuW, AuIn<3>, AuIn<3>, AuW, AuW, AuW, AuW)});
        if (k < 3) *arena<U>(HOGWEED_B + k * 4) = ic_p(HOGWEED_C + (U)r.range(0, 6) * 0x100);
    }
}
// meshes
static U __stdcall hogweed_look(const U *before, const U *now) { for (const U *its : {before, now}) for (U k = 0; k < 5; k++) dev_note(0x97a4f0, k % 3 == 1 ? its[k] & 0xff : its[k]); return dev_next(); }
#define HOGWEED_TIMER(at) at + 0x354, at + 0x328, at + 0x350, at + 8, at + 0xc, at + 0x10, at + 0x14, at + 0x330, at + 0x334
static void hogweed_meshes(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x64) = (U)r.range(-1, 6), rpv_global(0x12f018c) = ic_p(HOGWEED_A), *arena<U>(HOGWEED_A + 0x24) = ic_p(HOGWEED_A + 0x100), apt_byte(r, HOGWEED_A + 0x102, 1), rpv_global(0x13d0db8) = ic_p(HOGWEED_B);
    rpq_table(HOGWEED_B, swift_table(0), {AUV(0xa4, 7004336, AuAny, AuW, AuW, AuW), {0xb8, (void *)whin_placed}, AUV(0xbc, 7004337, AuAny, AuW, AuW, AuW, AuW)});
    for (U at : {0x14002e8u, 0x1400304u, 0x14002fcu, 0x12f0058u}) rpv_global(at) = r.next();
    for (U timer : {0x133fde0u, 0x1340150u, 0x1340820u, 0x13404b8u}) { for (U at : {HOGWEED_TIMER(0u)}) rpv_global(timer + at) = r.next(); rpv_global(timer + 0x328) = (U)r.range(0, 1); }
    for (U k = 0; k < 6; k++) {
        const U mesh = HOGWEED_C + k * 0x40, model = HOGWEED_D + k * 0x40;
        *arena<U>(0x100 + k * 4) = ic_p(mesh), *arena<U>(mesh + 0x20) = ic_p(model), *arena<U>(mesh + 0x1c) = (U)(r.range(0, 9) ? r.range(0, 3) : r.range(0, 5));
        for (U at : {0x1cu, 0x20u, 0x30u}) *arena<U>(model + at) = (U)r.range(-1, 1) & (r.range(0, 1) ? ~0u : 0);
        *arena<uint8_t>(model + 0x18) = (uint8_t)r.range(0, 1);
    }
}
// a shader's numbers
static U __fastcall hogweed_literal(const uint8_t *its) { dev_note(0xc0b980, its[0] | its[1] << 8), dev_note(0xc0b980, **(U *const *)(its + 4)); return dev_next(); }
template <U AT, U KIND> static U *__thiscall hogweed_literal_of(U *to, U value) { return dev_note(AT, value), to[0] = KIND, to[1] = value, to; }
static U __fastcall hogweed_both(U one, U other) { return dev_note(0xc0aff0, h6_v(one)), dev_note(0xc0aff0, other), dev_next(); }
static void hogweed_number(Rng &r) {
    strewn_args(r, 0);
    static const U KINDS[] = {0, 2, 6, 7, 8, 0x1d, 0x21, 0x22, 0x24, 0x25, 0x23, 0x1e};
    *arena<uint16_t>(IC_SELF + 2) = (uint16_t)(KINDS[r.range(0, 11)] | (r.range(0, 19) ? 0 : 0x100)), ic_self(4) = r.range(0, 15) ? 0 : 1, ic_self(8) = ic_p(HOGWEED_A), *arena<U>(0x60) = (r.next() & ~0xffffu) | KINDS[r.range(0, 11)] | (r.range(0, 19) ? 0 : 0x100);
    *arena<U>(HOGWEED_A) = r.range(0, 2) ? r.range(0, 1) ? (U)r.range(-2, 9) : (U)r.range(-0x82, 0x82) : 0;
    if (*arena<uint8_t>(IC_SELF + 2) == 8) *arena<float>(HOGWEED_A) = r.range(0, 3) ? r.real(-99, 99) : (float)r.range(-9, 9) / 2;
}
// shaders
static U __thiscall hogweed_with(const void *, const U *picture, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *) { return dev_note(0x431070, *picture), dev_next(); }
static U __thiscall hogweed_with_two(const void *, const U *picture, const U *other, const U *matrix, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *) { dev_note(0x9506f0, *picture), dev_note(0x9506f0, *other); for (U k = 0; k < 16; k++) dev_note(0x9506f0, matrix[k]); return dev_next(); }
template <U AT> static U __thiscall hogweed_shader(U all, U **name) { return dev_note(AT, all), re_note_bytes(AT, *name), dev_next(); }
static U *__thiscall hogweed_bytes(U *self, const char *from) { const U *const t = re_text(from, true); for (U k = 0; k < 4; k++) self[k] = t[k]; return self; }
static void hogweed_jet(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rpv_global(0x13d0db8) = ic_p(HOGWEED_B), rpv_global(0x13d0e04) = r.next(), rpv_global(0x12f018c) = ic_p(HOGWEED_A), *arena<U>(HOGWEED_A + 0xdc) = r.next();
    rpq_table(HOGWEED_B, swift_table(0), {AUV(0xb0, 7004338, AuAny, AuW, AuW, AuW)}), ic_self(0x10) = (U)r.range(0, 2), au_floats(r, IC_SELF + 0x14, IC_SELF + 0x18, 9);
}
static U __thiscall hogweed_was(U self, U which) { h6_note<7004339>(self, which); for (U k = 0; k < 16; k++) *arena<U>(HOGWEED_C + k * 4) = dev_next(); return ic_p(HOGWEED_C); }
static U __thiscall hogweed_placed(U self, U which, const U *how) { h6_note<7004340>(self, which); if ((U)(uintptr_t)how == 0x1400240) dev_note(7004340, 1); else for (U k = 0; k < 16; k++) dev_note(7004340, how[k]); return dev_next(); }
static void hogweed_shadows(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rpv_global(0x13d0db8) = ic_p(HOGWEED_B), rpv_global(0x13d0e04) = r.next(), rpv_global(0x133b42c) = (U)r.range(0, 1), rpv_global(0x133a26c) = (U)r.range(0, 4), rpv_global(0x1400304) = r.next();
    rpq_table(HOGWEED_B, swift_table(0), {AUV(0xa4, 7004341, AuAny, AuW, AuW, AuW), AUV(0xb0, 7004338, AuAny, AuW, AuW, AuW), {0xb4, (void *)hogweed_was}, {0xb8, (void *)hogweed_placed}, AUV(0x6c, 7004342, AuAny, AuW, AuW, AuW)});
    *arena<U>(0x60) = (U)r.range(0, 14), *arena<U>(0x64) = r.range(0, 2) ? ic_p(0x100) : 0, *arena<U>(0x68) = r.range(0, 2) ? ic_p(0x110) : 0, *arena<U>(0x104) = ic_p(HOGWEED_D);
}
// the sky
static void __thiscall hogweed_room(U **text, U room) { if ((*text)[2] <= room) (*text)[2] = room + 1; }   // (not noted: when its room is made does not matter)
static U *__thiscall hogweed_described(U self, U *to) { h6_note<7004343>(self); for (U k = 0; k < 8; k++) to[k] = dev_next(); return to[0] = *arena<U>(0x80), to; }
static U *__thiscall hogweed_found(U *ref, U **name, const U *library, U one) { return re_note_bytes(0x403e50, *name), dev_note(0x403e50, library[0]), dev_note(0x403e50, one), ref[0] = dev_next(), ref[2] = ic_p(HOGWEED_C), ref; }
static U __thiscall hogweed_lock(U self, U *to, U a, U b, U c) { return h6_note<7004344>(self, a, b, c), to[0] = 0x20 + dev_next() % 2 * 0x10, to[1] = ic_p(HOGWEED_E), dev_next(); }
static U __thiscall hogweed_lock_side(U self, U *to, U side, U a, U b, U c) { return h6_note<7004345>(self, side, a, b, c), to[0] = 0x20 + dev_next() % 2 * 0x10, to[1] = ic_p(HOGWEED_F + side * 0x200), dev_next(); }
static void __stdcall hogweed_array(U **all, U size, U many, U end) { for (U k = 0; k < 6; k++) nb_note(0xddcf39, all[k]); dev_note(0xddcf39, size), dev_note(0xddcf39, many), dev_note(0xddcf39, end); }
static void hogweed_sky(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, ic_self(0xc) = ic_p(HOGWEED_A), ic_self(0x10) = (U)r.range(0, 1), *arena<U>(0x80) = (U)r.range(0, 8);
    for (U k = 0; k < 2; k++) rpv_global(0x1341874 + k * 4) = wordy_any();
    rpq_table(HOGWEED_A, swift_table(0), {{0x30, (void *)hogweed_described}, {4, (void *)hogweed_lock_side}, AUV(8, 7004346, AuAny, AuW), AUV(0xc, 7004347, AuAny, AuW, AuW)}), rpq_table(HOGWEED_B, swift_table(1), {{0x18, (void *)hogweed_lock}, AUV(0x1c, 7004348, AuAny, AuW)});
    *arena<uint16_t>(HOGWEED_C + 0x30) = (uint16_t)r.range(1, 3), *arena<U>(HOGWEED_C + 0x34) = ic_p(HOGWEED_C + 0x80), *arena<U>(HOGWEED_C + 0x80) = ic_p(HOGWEED_C + 0x90), *arena<U>(HOGWEED_C + 0x90) = ic_p(HOGWEED_C + 0xa0), *arena<U>(HOGWEED_C + 0xa0) = ic_p(HOGWEED_B);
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
            {0xc6b710, hogweed_control, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0xbcdfc0, (void *)re_alloc}, {0xbd05b0, (void *)hogweed_none}, {0xc66d30, (void *)hogweed_filler}, {0xc69910, (void *)hogweed_bar}, {0xc629e0, (void *)&hogweed_bar_told<0xc629e0>}, {0xc63700, (void *)&hogweed_ended<0xc63700>}, {0xc62670, (void *)hogweed_filled}, {0xc66010, (void *)&hogweed_ended<0xc66010>}, {0xc69a30, (void *)&hogweed_ended<0xc69a30>}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x13e6d00}, 20000},
            {0xc67210, hogweed_control, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {{0xbe7450, (void *)hogweed_smaller}, {0xc5e300, (void *)hogweed_seen}, {0xbe7470, (void *)hogweed_common}, {0xbd05b0, (void *)hogweed_none}, {0x402bf0, (void *)hogweed_colour}, {0xc66d30, (void *)hogweed_filler}, {0xc62670, (void *)hogweed_filled}, {0xc66010, (void *)&hogweed_ended<0xc66010>}, AU(c62700, AuAny, AuW, AuIn<2>, AuIn<4>), AU(c62290, AuAny, AuW, AuIn<4>), AU(c5e270, AuAny, AuW, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x13e6d00}, 30000},
            {0xa018d0, hogweed_area, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }, {{0x41b040, (void *)hogweed_thing}, {0x48caf0, (void *)hogweed_bounds}, {0x8bcc90, (void *)hogweed_square}, AU(a01c30, AuAny, AuW, AuW)}, {}, 40000},
            {0x97a700, hogweed_meshes, [](void *fn) {   // (what is between its look's bytes is anything)
                 ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x64));
                 for (U at : {0x14u, 0x20u}) ic_self(at) &= 0xff;
                 return 0u;
             }, {{0x4363d0, (void *)broom_time}, AU(46fc00, AuAny, AuW), AU(46f990, AuAny, AuW), AU(cd75c0, AuAny, AuW), {0x97a4f0, (void *)hogweed_look}, AU(97adf0, AuAny, AuW), AU(97afa0, AuAny, AuW), AU(97bce0, AuAny, AuW), AU(97c2f0, AuAny, AuW)},
             {0x12f018c, 0x13d0db8, 0x14002e8, 0x1400304, 0x14002fc, 0x12f0058, HOGWEED_TIMER(0x133fde0), HOGWEED_TIMER(0x1340150), HOGWEED_TIMER(0x1340820), HOGWEED_TIMER(0x13404b8)}, 20000},
            {0xc0cff0, hogweed_number, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }, {{0xc0b980, (void *)hogweed_literal}, {0xc0a270, (void *)&hogweed_literal_of<0xc0a270, 0x21>}, {0xc0a310, (void *)&hogweed_literal_of<0xc0a310, 0x25>}, {0x87b650, (void *)&hogweed_literal_of<0x87b650, 0x1d>}, {0xc0aff0, (void *)hogweed_both}, AU(c0b9a0, AuAny, AuW)}, {}, 60000},
            {0x950830, hogweed_jet, nothing, {{0xbcdfc0, (void *)re_alloc}, {0xbcfb10, (void *)hogweed_bytes}, {0x431070, (void *)hogweed_with}, {0x9506f0, (void *)hogweed_with_two}, {0xbdf160, (void *)&hogweed_shader<0xbdf160>}, AU(4828b0, AuAny, AuW), AU(cd6480, AuAny, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x13d0db8, 0x13d0e04, 0x12f018c}, 10000},
            {0x959ae0, hogweed_shadows, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U))fn)(a[0], a[1], a[2]), 0u; }, {{0xbcdfc0, (void *)re_alloc}, {0xbcfb10, (void *)hogweed_bytes}, {0x431070, (void *)hogweed_with}, {0xbdf180, (void *)&hogweed_shader<0xbdf180>}, AU(cd75c0, AuAny, AuW), AU(bfc470, AuAny, AuW), AU(bd44b0, AuAny, AuW, AuW, AuW), AU(bd4940, AuAny, AuW, AuW, AuW, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x13d0db8, 0x13d0e04, 0x133b42c, 0x133a26c, 0x1400304}, 10000},
            {0x9de820, hogweed_sky, nothing, {{0xbcdfc0, (void *)re_alloc}, {0xbcf850, (void *)nb_text_from}, {0x403ce0, (void *)due_after}, {0xbcffe0, (void *)hogweed_room}, {0xbdbd90, (void *)reed_library}, AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbd9c10, (void *)reed_copied}, {0xbdaa50, (void *)reed_file}, {0xbdbe60, (void *)reed_place}, AU(bd9d20, AuAny, AuW, AuIn<1>), {0xbd99e0, (void *)&hogweed_ended<0xbd99e0>}, {0xbd9ba0, (void *)dawn_stream_from}, {0xbd9ad0, (void *)spelt_none}, {0xbd01c0, (void *)quick_narrowed}, {0x403e50, (void *)hogweed_found}, {0xbd1420, (void *)glad_there}, {0xbd1880, (void *)&hogweed_ended<0xbd1880>}, {0xddcf39, (void *)hogweed_array}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x1341874, 0x1341878}, 3000},
        });
    }
#endif
