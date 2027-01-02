// More of the larger ones (forever/src/rewrite/repeats_zzzzzzzzzzh.cpp).
#if EQUIV_PART == 1
// a triangle and the walls of a shape
static void b239_walls(Rng &r) {
    b233_begin(r, 3), ic_self(0xd0) = (U)r.range(0, 5), au_floats(r, 0x100, 0x130, 3);
    for (U k = 0; k < 3; k++) *arena<U>(0x60 + k * 4) = ic_p(0x100 + k * 0x10);
    for (U k = 0; k < 5; k++) au_floats(r, IC_SELF + 0x10 + k * 0x20, IC_SELF + 0x1c + k * 0x20, 1), *arena<float>(IC_SELF + 0x20 + k * 0x20) = r.real(-1, 3);
}
// land against the light
static void b239_horizon(Rng &r) {
    b233_begin(r, 5);
    const U across = (U)r.range(1, 6), along = (U)r.range(1, 6);
    *arena<uint8_t>(IC_SELF + 4) = (uint8_t)across, *arena<uint8_t>(IC_SELF + 5) = (uint8_t)along, ic_self(0x24) = ic_p(B235_A), au_floats(r, B235_A, B235_A + 36 * 0x18, r.range(0, 1) ? 12.0f : 3.0f), au_floats(r, IC_SELF + 0xc0, IC_SELF + 0xcc, 1);
    if (r.range(0, 5) == 0) ic_self(r.range(0, 1) ? 0xc0 : 0xc8) = 0;
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[1] = (U)r.range(0, across - 1), a[2] = (U)r.range(0, along - 1), a[3] = (r.next() & ~0xffu) | (U)r.range(0, 3), a[4] = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
// a square of water
static void b239_water(Rng &r) {
    b233_begin(r, 0), ic_self(0) = (U)r.range(0, 5), au_floats(r, IC_SELF + 8, IC_SELF + 0x28, 9), *arena<float>(IC_SELF + 0x2c) = r.real(0.2f, 2), ic_self(0x40) = ic_p(B235_A), ic_self(0x58) = ic_p(B235_B), au_floats(r, B235_A, B235_A + 0x100, 2);
    if (r.range(0, 7) == 0) { ic_self(0x10) = ic_self(8); for (U k = 0; k < 0x40; k++) *arena<float>(B235_A + k * 4) = 1; }
}
// lamps
static void b239_lamps(Rng &r) {
    b233_begin(r, 4), au_floats(r, B235_A, B235_A + 0x10 + 4 * 0x90, 4), *arena<U>(B235_A) = (U)r.range(0, 4), au_floats(r, B235_B + 0x50, B235_B + 0x90, 2), ic_self(0x2080) = (U)r.range(0, 40), ic_self(0x2084) = (U)r.range(0, 40);
    for (U k = 0; k < 4; k++) {
        const U its = B235_A + 0x10 + k * 0x90;
        *arena<U>(its) = (U)r.range(0, 3) ? 1 : (U)r.range(0, 3), *arena<U>(its + 0x80) = (r.next() & ~0xffu) | (U)(r.range(0, 3) != 0);
        for (U n = 0; n < 3; n++) if (r.range(0, 1)) for (U m = 0; m < 3; m++) if (r.range(0, 7)) *arena<U>(its + 8 + n * 0x10 + m * 4) = r.range(0, 5) ? 0 : 0x80000000;
    }
    U *const a = arena<U>(0x60);
    a[0] = ic_p(B235_A), a[1] = ic_p(B235_B), a[2] = (U)(r.range(0, 2) ? r.range(0, 15) : 0), a[3] = (r.next() & ~0xffu) | (U)r.range(0, 3);
}
// a way through keys
static void b239_way(Rng &r) {
    b233_begin(r, 4), au_floats(r, B235_B, B235_B + 6 * 0x40, 9);
    const int many = r.range(4, 6), which = r.range(2, many - 2);
    for (int k = 0; k < many; k++) *arena<U>(B235_A + k * 0x10) = k + 1 < many ? ic_p(B235_A + k * 0x10 + 0x10) : 0, *arena<U>(B235_A + k * 0x10 + 4) = k ? ic_p(B235_A + k * 0x10 - 0x10) : 0, *arena<U>(B235_A + k * 0x10 + 8) = ic_p(B235_B + k * 0x40);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[1] = ic_p(0x120), a[2] = ic_p(B235_A + which * 0x10), *(float *)&a[3] = r.range(0, 9) ? r.real(0, 1) : (float)r.range(0, 2) / 2;
    *arena<uint8_t>(IC_SELF + 0x48) = (uint8_t)(r.next() & 0xfe) | (r.range(0, 3) != 0);
}
// two squares of waves
static void b239_waves(Rng &r) {
    b233_begin(r, 1), *arena<U>(0x60) = ic_p(0x200);
    const U small_one = (U)r.range(1, 3), each = (U)r.range(1, 6);
    const bool is_self = r.range(0, 1);
    for (U k = 0; k < 2; k++) {
        const U its = k ? 0x200u : (U)IC_SELF, at = k ? B235_B : B235_A, many = is_self == (k != 0) ? small_one : small_one * each;
        *arena<U>(its) = many, *arena<U>(its + 4) = (U)r.range(0, 2), au_floats(r, its + 0x30, its + 0x38, 1), au_floats(r, at, at + 0x1000, 3);
        *arena<U>(its + 0x40) = ic_p(at), *arena<U>(its + 0x44) = ic_p(at + 0x600), *arena<U>(its + 0x4c) = ic_p(at + 0xc00), *arena<U>(its + 0x50) = ic_p(at + 0xe00);
    }
}
// what the edge of some land has of each ground
static void b239_grounds(Rng &r) {
    b233_begin(r, 0);
    const U kinds = (U)r.range(1, 4), across = (U)r.range(1, 4), along = (U)r.range(1, 4);
    ic_self(0) = ic_p(B235_B), ic_self(0xc) = ic_p(B235_A), *arena<uint8_t>(B235_B + 4) = (uint8_t)across, *arena<uint8_t>(B235_B + 5) = (uint8_t)along, *arena<U>(B235_B + 0x24) = ic_p(B235_C), rpv_global(0x1311614) = ic_p(B235_D), rpv_global(0x1311618) = kinds;
    for (U k = 0; k < 16; k++) *arena<uint8_t>(B235_C + k * 0x18 + 0x10) = (uint8_t)r.range(0, (int)kinds - 1);
    for (U k = 0; k < kinds; k++) *arena<uint8_t>(B235_D + k * 0x14 + 0x10) = (uint8_t)(r.range(0, 2) * 3);
}
// along a curve
static void b239_curve(Rng &r) {
    b233_begin(r, 4), au_floats(r, IC_SELF + 0x40, IC_SELF + 0x90, 9), *arena<float>(0x60) = r.range(0, 5) ? r.real(0, 1) : (float)r.range(0, 2) / 2;
    for (U k = 0; k < 3; k++) *arena<U>(0x64 + k * 4) = ic_p(0x100 + k * 0x10);
    if (r.range(0, 5) == 0) ic_self(0x70) = ic_self(0x74) = ic_self(0x78) = ic_self(0x80) = ic_self(0x84) = ic_self(0x88) = 0;
    if (r.range(0, 3) == 0) ic_self(0x58) = 0;
}
// a guest on a ride
static void b239_feels(Rng &r) {
    b233_begin(r, 1), *arena<U>(0x60) = ic_p(0x100), rpv_global(0x12f4e84) = 0, rpv_global(0x133a380) = r.next(), rpv_global(0x13417d0) = r.next();
    ic_self(0x194) = r.range(0, 9) ? 3 : ~0u, ic_self(0x304) = (U)(r.range(0, 9) ? r.range(0, 9) : r.range(0x10, 0x1d)), ic_self(0x308) = (U)r.range(0, 2), ic_self(0x504) = (U)r.range(-1, 6), ic_self(0x434) = (U)r.range(0, 4);
    *arena<uint8_t>(IC_SELF + 0x2d4) = (uint8_t)r.range(0, 1), ic_self(0x2c0) = ic_p(B235_C), *arena<U>(B235_C + 0xc) = 0, ic_self(0x2d0) = *arena<uint8_t>(IC_SELF + 0x2d4) ? aspen_or_none(r, B235_A) : 0, rpq_table(B235_B, B235_T, {AUV(0x38, 7004608, AuNo, AuW)});
    *arena<float>(IC_SELF + 0x74) = r.real(-1, 1), *arena<float>(IC_SELF + 0x418) = r.real(0, 1.1f), *arena<float>(IC_SELF + 0x41c) = r.real(0, 1.1f), *arena<float>(IC_SELF + 0x420) = r.real(0, 1), *arena<float>(IC_SELF + 0x438) = r.real(0.1f, 9), *arena<float>(IC_SELF + 0x43c) = r.real(0, 9);
    for (U k = 4; k < 7; k++) *arena<uint8_t>(0x100 + k) = (uint8_t)r.range(0, 1);
    for (U k = 0x38; k < 0x3d; k++) *arena<uint8_t>(0x100 + k) = (uint8_t)(k == 0x3c ? r.range(0, 9) != 0 : k > 0x39 ? r.range(0, 2) == 0 : r.range(0, 1));
    *arena<float>(0x100) = r.real(0.1f, 1.5f), *arena<float>(0x108) = r.range(0, 7) ? r.real(-1, 1) : r.real(-0.002f, 0.002f), *arena<float>(0x10c) = r.real(0, 15), *arena<float>(0x120) = r.real(-25, 25), *arena<float>(0x124) = r.real(-4, r.range(0, 1) ? 3.0f : 12.0f), *arena<uint8_t>(0x130) = (uint8_t)(r.range(0, 2) != 0), *arena<U>(0x134) = (U)r.range(0, 1), *arena<float>(0x140) = r.real(0, 12);
}
// a shader's source
static U *b239_block(U *to, U chars, const char *from, U many, U holders) {
    char *const its = arena<char>(chars);
    for (U k = 0; k < many; k++) its[k] = from[k];
    its[many] = 0, to[0] = holders, to[1] = many, to[2] = many + 1, to[3] = ic_p(chars);
    return to;
}
static U *__fastcall b239_empty(U one) { dev_note(0xbd0520, one & 0xff); return b239_block(arena<U>(B235_E), B235_E + 0x100, "", 0, 1 + (dev_next() & 1)); }
static U *__thiscall b239_from(U *to, const char *from) { h9c_note(0xbcfb10, from); return b239_block(to, B235_E + 0xa00, from, (U)strlen(from), 1 + (dev_next() & 1)); }
static U *__thiscall b239_copied(U *to, const char *from, U many) { dev_note(0xbcfa40, many); return b239_block(to, B235_E + 0xb00, from, many, 1); }
static void __thiscall b239_room(U **held, U many) { dev_note(0xbd02b0, (*held)[0]), dev_note(0xbd02b0, many); }
template <U AT> static void __thiscall b239_put(U self, U **text, U bits) { h6_note<AT>(self, bits), re_note_bytes(AT, *text); }
static void __thiscall b239_layout(U self, U named, U **text, const char *name, U is_in) { h6_note<0xc49300>(self, named, is_in & 0xff), h9c_note(0xc49300, name), re_note_bytes(0xc49300, *text); }
static void __thiscall b239_shown(U self, U **text) { h6_note<0xc464d0>(self), re_note_bytes(0xc464d0, *text); }
static U __fastcall b239_name(U self) { dev_note(7004609, self); return ic_p(0x180); }
static void b239_shader(Rng &r) {
    static const char *const KINDS[] = {"vs", "ps", "low_vs_2", "Ps", "v", ""};
    b233_begin(r, 3), ic_self(8) = ic_p(B235_D), rpq_table(B235_D, B235_T, {{8, (void *)b239_name}});
    strcpy(arena<char>(0x180), r.range(0, 5) ? "glass" : ""), strcpy(arena<char>(0x1a0), KINDS[r.range(0, 5)]);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x100), a[1] = ic_p(0x140), a[2] = r.range(0, 3) ? ic_p(0x1a0) : 0;
    for (U k = 1; k < 7; k++) *arena<uint16_t>(0x140 + k * 2) = (uint16_t)r.range(0, 2);
    for (U k = 0; k < 4; k++) {
        ic_self(0x18 + k * 0x10) = ic_p(B235_A + k * 0x10);
        for (U n = 0; n < 3; n++) *arena<U>(B235_A + k * 0x10 + n * 4) = ic_p(B235_B + k * 0x100 + n * 0x40);
    }
    for (U n = 0; n < 3; n++) *arena<U>(B235_B + n * 0x40 + 4) = ic_p(B235_C + n * 0x40), b239_block(arena<U>(B235_C + n * 0x40), B235_C + n * 0x40 + 0x10, "float4 main\nit does", (U)r.range(0, 20), 2);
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
            {0xc1e970, b239_walls, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {}, {}, 60000},
            {0x8c4ac0, b239_horizon, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; }, {}, {}, 60000},
            {0x9095b0, b239_water, b233_alone, {}, {}, 40000},
            {0xc74ac0, b239_lamps, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {}, {}, 60000},
            {0x9f4e10, b239_way, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {}, {}, 60000},
            {0x906300, b239_waves, b233_one, {}, {}, 40000},
            {0x8f6cb0, b239_grounds, b233_alone, {}, {0x1311614, 0x1311618}, 40000},
            {0xa176b0, b239_curve, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {}, {}, 60000},
            {0x75d9e0, b239_feels, b233_one, {B235_TEXTS, AU(4d18c0, AuAt<B235_B>, AuW), {0x475180, (void *)b238_chance}, AU(950e10, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(9d5de0, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW), AU(9d5cb0, AuAny, AuW, AuW), AU(7d6560, AuAny, AuW, AuW, AuW)}, {0x12f4e84, 0x133a380, 0x13417d0}, 90000},
            {0xc4c570, b239_shader, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {B235_TEXTS, {0xbd0520, (void *)b239_empty}, {0xbcfb10, (void *)b239_from}, {0xbcfa40, (void *)b239_copied}, {0xbd02b0, (void *)b239_room}, {0xdded5c, (void *)h9c_upper}, {0xc44720, (void *)&b239_put<0xc44720>}, {0xc4a710, (void *)&b239_put<0xc4a710>}, {0xc49300, (void *)b239_layout}, {0xc464d0, (void *)b239_shown}}, {}, 30000},
        });
    }
#endif
