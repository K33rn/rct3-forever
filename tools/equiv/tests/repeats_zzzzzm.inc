// Twenty-four larger functions: things ended, texts asked about, pictures anew, a pool, values copied, windows chosen, colours in turn, sounds kept, a path, a map, a grid (forever/src/rewrite/repeats_zzzzzm.cpp).
#if EQUIV_PART == 1
static U sumac_thing(Rng &r, U at) { return rpq_table(at, at + 0x20, {AUV(0, 7003011, AuAny, AuW, AuW)}), aspen_or_none(r, at); }   // (that can be deleted)
template <U AT, U GLOBAL> static U __thiscall sumac_only(U self, U how) { return h6_note<AT>(self, how), rpv_global(GLOBAL) = self; }
static U __stdcall sumac_each_made(U all, U size, U many, U make, U unmake) { return h6_note<0xddcf99>(all, size, many, make, unmake), dev_next(); }
static void sumac_nodes(U head, U nodes, U many, U things, U step) {
    *arena<U>(head) = ic_p(nodes);
    for (U k = 0; k <= many; k++) *arena<U>(nodes + k * 0x10) = k < many ? ic_p(nodes + 0x10 + k * 0x10) : 0, *arena<U>(nodes + 4 + k * 0x10) = k ? ic_p(nodes - 0x10 + k * 0x10) : ic_p(head), *arena<U>(nodes + 8 + k * 0x10) = k < many ? ic_p(things + k * step) : 0;
}
// a kit ended
static void sumac_kit(Rng &r) {
    strewn_args(r, 0), ic_self(0x8c) = aspen_id(r), ic_self(0x88) = sumac_thing(r, 0x14800), *arena<U>(0x14804) = (U)r.range(1, 3), ic_self(0x60) = (U)r.range(-1, 3), ic_self(0x54) = ic_p(0x14000);
    for (U k = 0; k < 4; k++) *arena<U>(0x14008 + k * 0x30) = aspen_id(r);
    ic_self(0x7c) = sumac_thing(r, 0x14900), ic_self(0x70) = sumac_thing(r, 0x14a00), ic_self(0x78) = sumac_thing(r, 0x14b00), ic_self(0x98) = aspen_id(r), ic_self(0x64) = aspen_id(r), ic_self(0x58) = aspen_id(r);
    if (r.range(0, 4) == 0) ic_self(0x54) = 0, ic_self(0x60) = 0;
}
// a batch told
static U __cdecl sumac_line(U a, U b, const char *form, U one, U two) {
    dev_note(0x496c60, a), dev_note(0x496c60, b), ra_letters(0x496c61, form);
    if (form[0] == 'B') ra_letters(0x496c62, (const char *)(uintptr_t)one);
    else if (dev_note(0x496c63, one), form[0] == 'C') dev_note(0x496c64, two);
    return dev_next();
}
static void sumac_batch(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x40), *arena<U>(0x1411c + k * 0x40) = wordy_any();
}
// a window ended
static void sumac_window(Rng &r) {
    strewn_args(r, 0), nt_handles(), quick_link(0x70, 0), quick_link(0x84, 1), ic_self(0x74) = ic_p(0x1c000), ic_self(0x88) = ic_p(0x1c040), *arena<U>(0x1c00c) = sumac_thing(r, 0x14800), ic_self(0xa0) = sumac_thing(r, 0x14900), ic_self(0xa4) = sumac_thing(r, 0x14a00), ic_self(0x11c) = wordy_any();
    const U lists[] = {0x128, 0x114, 0xfc};
    for (U k = 0; k < 3; k++) ic_self(lists[k]) = aspen_or_none(r, 0x14004 + k * 0x20), *arena<U>(0x14000 + k * 0x20) = (U)r.range(0, 5);
}
// pictures anew
template <U AT> static U *__thiscall sumac_look(U *ref, U name, U from, U one) { return h6_note<AT>(name, from, one), ref[0] = dev_next(), ref[2] = dev_next() % 4 ? ic_p(0x15000 + (AT & 1) * 0x40) : 0, ref; }
static U __cdecl sumac_states() { return dev_note(0xbc0e70, 0), rpv_global(0x13d0944) = dev_next() | 1; }
static void sumac_pictures(Rng &r) {
    strewn_args(r, 0), ic_self(0xa4) = ic_p(0x90), *arena<U>(0x90) = ic_p(0x14000), *arena<uint16_t>(0x14006) = (uint16_t)r.range(0, 4), *arena<U>(0x14030) = ic_p(0x14100), ic_self(0x60) = ic_p(0x14200), rpv_global(0x13d0944) = aspen_id(r);
    for (U k = 0; k < 4; k++) {
        const U state = 0x14300 + k * 0x40;
        rpq_table(state, state + 0x20, {AUV(0, 7003012, AuAny, AuW, AuW)}), *arena<uint16_t>(state + 0x12) = (uint16_t)r.range(1, 2), *arena<U>(0x14500 + k * 4) = r.next();
        const bool has = r.range(0, 1);
        *arena<U>(0x14200 + k * 8) = has ? ic_p(0x14500 + k * 4) : 0, *arena<U>(0x14204 + k * 8) = has || r.range(0, 2) == 0 ? ic_p(state) : 0;
    }
}
// a step shown
static U *__thiscall sumac_by_name(U *ref, U *const *name, U table, U one) { return re_note_bytes(0x40f870, *name), dev_note(0x40f871, table), dev_note(0x40f872, one), ref[0] = dev_next(), ref[2] = dev_next() % 3 ? dev_next() | 1 : 0, ref; }
static void sumac_step(Rng &r) { strewn_args(r, 2), ic_self(0x28) = wordy_any(), rpv_global(0x1306cd0) = aspen_id(r); }
// a name in an archive
static void sumac_archive(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x90), ic_self(0x5c) = aspen_id(r), ic_self(0x60) = aspen_id(r); }
// a group begun
static U __thiscall sumac_more(U *pool, U many) { return h6_note<0x735850>((U)(uintptr_t)pool, many), pool[3] = 3, dev_next(); }
static U __thiscall sumac_same_area(U *to, const U *from) { return h6_note<0x843950>((U)(uintptr_t)to, from[0], from[1], from[2], from[3]), memcpy(to, from, 16), dev_next(); }
static void sumac_group(Rng &r) {
    strewn_args(r, 11), nt_handles(), ic_self(0xc) = ic_p(0x14000), ic_self(0x10) = ic_p(0x14300), ic_self(0x18) = (U)r.range(0, 3), ic_self(0x14) = (U)r.range(0, (int)(ic_self(0x18) < 3 ? ic_self(0x18) : 2));
    for (U k = 0; k < 2; k++) arena<U>(0x60)[k] = (U)r.range(0, 3), arena<U>(0x60)[k + 2] = arena<U>(0x60)[k] + (U)r.range(-1, 3);
    arena<U>(0x60)[9] = (U)r.range(-2, 2);
    for (U k = 0; k < 3; k++) *arena<U>(0x14300 + k * 4) = (k + 1) % 3, *arena<U>(0x14064 + k * 0x98) = aspen_id(r), *arena<U>(0x1406c + k * 0x98) = aspen_id(r), *arena<U>(0x14074 + k * 0x98) = aspen_id(r);
}
// values copied
static U __stdcall sumac_held(U thing) { return dev_note(7003013, thing), dev_next(); }
static void sumac_values(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[1] = ic_p(0x14000), arena<U>(0x60)[0] = (U)r.range(0, 5), arena<U>(0x60)[2] = r.range(0, 2) ? ic_p(0x90) : 0, rpq_table(0x14200, 0x14220, {{4, (void *)&sumac_held}});
    for (U k = 0; k < 5; k++) {
        const uint16_t kind = (uint16_t)(r.range(0, 9) ? r.range(2, 17) : r.next());
        *arena<uint16_t>(0x14000 + k * 0x10) = kind;
        const U text = 0x14300 + k * 0x20, length = (U)r.range(0, 7);
        *arena<uint16_t>(text) = (uint16_t)length;
        if (kind == 8) *arena<U>(0x14008 + k * 0x10) = r.range(0, 4) ? ic_p(text + 2) : 0;
        if (kind == 9 || kind == 13) *arena<U>(0x14008 + k * 0x10) = ic_p(0x14200);
    }
}
// a screen ended
static void sumac_screen(Rng &r) {
    const U many = (U)r.range(0, 3);
    strewn_args(r, 0), sumac_nodes(IC_SELF + 0x12c, 0x14000, many, 0x14100, 0x10), willow_beside(IC_SELF + 0x144, 0x14200);
    if (many) *arena<U>(0x14008) = aspen_or_none(r, 0x14100);
    for (U k = 0; k < 7; k++) ic_self(0x110 + k * 4) = sumac_thing(r, 0x14400 + k * 0x40);
}
// a bone named
static U __thiscall sumac_is(U *const *text, const char *with) { return nb_note(0xbcec90, *text), ra_letters(0xbcec91, with), dev_next() % 3 ? dev_next() | 1 : 0; }
static void sumac_bone(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x90), *arena<U>(0x90) = wordy_any(); }
// leaving
static void sumac_leaving(Rng &r) { strewn_args(r, 1), ic_self(0x50) = (U)r.range(0, 2), rpv_global(0x1342708) = r.range(0, 3) ? ic_p(0x90) : 0, *arena<U>(0x90) = r.range(0, 3) ? ic_p(0x14000) : 0, apt_byte(r, 0x140a4, 1); }
// what is chosen
static void sumac_chosen(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), sumac_nodes(IC_SELF + 0x88, 0x15000, (U)r.range(0, 3), 0x15100, 0x10);
    for (U k = 0; k < 3; k++) *arena<U>(0x15100 + k * 0x10) = wordy_any(), apt_byte(r, 0x15104 + k * 0x10, 1), apt_byte(r, 0x15105 + k * 0x10, 1);
    for (U k = 0; k < 6; k++) {   // (the first has two and one more; the second has one)
        const U window = 0x14000 + k * 0x100;
        *arena<U>(window + 0x3c) = k == 0 ? (r.range(0, 1) ? ic_p(0x14500) : 0) : r.range(0, 4) ? ic_p(k == 4 ? 0x14100 : 0x14000) : 0, *arena<U>(window + 0x20) = wordy_any();
        if (r.range(0, 2)) *arena<U>(window + 0x94) &= ~0x40000u;
        sumac_nodes(window + 0x4c, 0x15200 + k * 0x80, k == 0 ? (U)r.range(0, 2) : k == 1 ? (U)r.range(0, 1) : 0, k ? 0x14400 : 0x14100, 0x100), sumac_nodes(window + 0x64, 0x15240 + k * 0x80, k == 0 ? (U)r.range(0, 1) : 0, 0x14300, 0x100);
    }
    if (r.range(0, 4) == 0 && *arena<U>(0x15200)) *arena<U>(0x15208) = 0;
}
// a train's colours
static void sumac_train(Rng &r) {
    strewn_args(r, 5), arena<U>(0x60)[0] = r.range(0, 9) ? ic_p(0x15000) : 0, arena<U>(0x60)[2] = ic_p(0x14000), arena<U>(0x60)[3] = r.range(0, 1) ? ic_p(0x14100) : 0, arena<U>(0x60)[4] = (U)r.range(1, 4), rpv_global(0x12f5544) = 1;
    tarn_class<0x10e00>(r, 0x15000, 0x15800, {AUV(0x110, 7003014, AuUpTo<4>, AuW)}, 2, 0), *arena<U>(0x156b0) = (U)r.range(-1, 4);
}
// a sound kept
static U *__thiscall sumac_known(U all, U *const *name) { return h6_note<0xbdd290>(all), re_note_bytes(0xbdd291, *name), dev_next() % 3 ? nullptr : arena<U>(0x90); }
static U __thiscall sumac_keeps(U all, U *const *name, const U *what) { return h6_note<0xbdf2d0>(all, *what), re_note_bytes(0xbdf2d1, *name), dev_next(); }
static void sumac_sound(Rng &r) {
    static const U SIZES[] = {1, 2, 3, 4, 5, 8, 12, 0};
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x94), *arena<U *>(0x94) = re_text(re_one_of(RE_WORDS), true), arena<U>(0x60)[1] = (r.next() & ~0xffffu) | (U)r.range(0, 7) | (const U[]){0, 0x100, 0x200, 0x7f00, 0x8000, 0x8300}[r.range(0, 5)], arena<U>(0x60)[2] = r.range(0, 1) ? ic_p(0x14000) : 0;
    *arena<U>(0x90) = r.range(0, 1) ? ic_p(0x14200) : 0, *arena<uint16_t>(0x14208) = (uint16_t)(r.range(0, 1) ? arena<U>(0x60)[1] : r.next()), ic_self(8) = (U)r.range(0, 0x20), ic_self(0x14) = ic_p(0x15000);
    for (U k = 0; k < 8; k++) rpv_global(0x10f2ba8 + k * 4) = SIZES[k];
}
// what a shader is given
static U __thiscall sumac_values_of(U *held, U many) { return h6_note<0xca4420>((U)(uintptr_t)held, many), *arena<U>(0x90) += 0x40, held[1] = ic_p(0x16000 + *arena<U>(0x90)), held[2] = dev_next() % 3, dev_next(); }
static void sumac_shader(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x90) = 0, ic_self(8) = r.range(0, 9) ? ic_p(0x14000) : 0, *arena<U>(0x14014) = (U)r.range(-1, 4), *arena<U>(0x14018) = ic_p(0x14100), *arena<U>(0x1401c) = ic_p(0x14140), *arena<U>(0x14024) = (U)r.range(0, 5), *arena<U>(0x15008) = ic_p(0x15100);
    for (U k = 0; k < 4; k++) *arena<U>(0x14100 + k * 4) = (U)r.range(0, 8), *arena<U>(0x14140 + k * 4) = ic_p(0x14200 + k * 0x40);
}
// pieces in order
static void sumac_pieces(Rng &r) {
    const U many = (U)r.range(0, 5);
    strewn_args(r, 0), sumac_nodes(IC_SELF + 0x44, 0x14000, many, 0x14100, 0x100), willow_beside(0x14900, 0x14910), willow_beside(0x14920, 0x14930), ic_self(0x54) = ic_p(0x14900), rpv_global(0x10ef72c) = ic_p(0x14920), ic_self(0x5c) = many, ic_self(0x68) = ic_p(0x90), *arena<U>(0x90) = 0, *arena<U>(0x94) = 1, rpq_table(IC_SELF, swift_table(0), {AUV(0, 7003015, AuAny, AuW, AuW)});
    for (U k = 0; k < 5; k++) {   // (mostly one after another)
        const U piece = 0x14100 + k * 0x100;
        *arena<U>(piece + 0x20) = (U)r.range(0, 1), *arena<U>(piece + 0x24) = (U)r.range(0, 4) != 0, apt_set(piece + 0x88, (uint8_t)(r.range(0, 5) ? 5 - k : r.range(0, 5))), apt_set(piece + 0x89, (uint8_t)(r.range(0, 5) ? 1 : r.range(0, 2))), apt_set(piece + 0xd0, (uint8_t)(r.range(0, 3) ? 0 : r.range(0, 5)));
    }
    if (r.range(0, 1)) *arena<U>(0x14120) = 0, *arena<U>(0x14124) = 1;
}
// a way drawn
static void sumac_way(Rng &r) { strewn_args(r, 0), alkanet_device(r), *arena<U>(0x15008) = 0, rpv_global(0x1400304) = r.next(), rpv_global(0x13d0e34) = r.next(), ic_self(0x184) = aspen_or_none(r, 0x14000), *arena<U>(0x14040) = ic_p(0x14100), *arena<U>(0x14044) = (U)r.range(0, 5), *arena<float>(0x14048) = (float)r.range(-9, 99) / 4; }
// a mark
static U __fastcall sumac_mark(U **to, U from) { static const char *const MARKS[] = {",", "", ".", ",x", "\xa0"}; return dev_note(0x6bd830, from), *to = re_text(re_one_of(MARKS)), dev_next(); }
static void sumac_marks(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x90), rpv_global(0x10ed6b8) = r.next(); }
// loading
static void sumac_loading(Rng &r) { strewn_args(r, 1), ic_self(0x40) = ic_p(0x14000), rpq_table(0x14004, 0x14100, {AUV(4, 7003016, AuAny, AuW, AuW)}), ic_self(0x44) = (U)r.range(0, 3); }
// a map
static U __thiscall sumac_land(U self, U a, U b, U c) { return h6_note<0x8d63a0>(self, a, b, c), *(U *)(uintptr_t)(self + 0x54) = ic_p(0x15100), *(U *)(uintptr_t)(self + 0x2c) = dev_next(), rpv_global(0x1311650) = self; }
static void sumac_map(Rng &r) {
    strewn_args(r, 0), rpv_global(0x1311650) = aspen_or_none(r, 0x15000), *arena<U>(0x15054) = ic_p(0x15100), apt_set(0x15104, (uint8_t)r.range(0, 3)), apt_set(0x15105, (uint8_t)r.range(0, 3)), *arena<U>(AU_A + 0x58) = (U)r.range(-1, 3);
    ic_self(0x48) = r.range(0, 1) ? *arena<uint8_t>(0x15104) : (U)r.range(0, 3), ic_self(0x4c) = r.range(0, 1) ? *arena<uint8_t>(0x15105) : (U)r.range(0, 3), ic_self(0x50) = ic_self(0x48) * ic_self(0x4c) ? ic_p(0x14004) : 0, *arena<U>(0x14000) = ic_self(0x48) * ic_self(0x4c);
}
// a grid
static U __thiscall sumac_vector(U *all, U many) { return dev_note(0xac10c0, many), *arena<U>(0x16000) = many, all[0] = ic_p(0x16004), dev_next(); }
static U __thiscall sumac_resized(U *grid, U many) { return h6_note<0xabfec0>((U)(uintptr_t)grid, many), grid[0] = ic_p(0x18000), dev_next(); }
static U __thiscall sumac_copied(U *to, const U *from) { return h6_note<0xabedb0>((U)(uintptr_t)to, (U)(uintptr_t)from), to[0] = from[0], dev_next(); }
static void sumac_grid(Rng &r) {
    strewn_args(r, 9), arena<U>(0x60)[0] = ic_p(0x90), *arena<U>(0x90) = ic_p(0x14000);
    for (U k = 0; k < 2; k++) for (U j = 0; j < 2; j++) arena<U>(0x60)[1 + k * 4 + j] = (U)r.range(-1, 2), arena<U>(0x60)[3 + k * 4 + j] = arena<U>(0x60)[1 + k * 4 + j] + (U)r.range(0, 3);
}
// archives ended
static void sumac_archives(Rng &r) {
    strewn_args(r, 0), ic_self(0x5c) = sumac_thing(r, 0x14000), ic_self(0x60) = sumac_thing(r, 0x14100), willow_beside(IC_SELF + 0xec, 0x14200), ic_self(0x24) = wordy_any(), ic_self(0x100) = aspen_id(r), ic_self(0xfc) = aspen_id(r);
    rpq_table(IC_SELF + 0x64, 0x14300, {AUV(8, 7003017, AuAny, AuW, AuW)}), rpq_table(IC_SELF + 0xa8, 0x14340, {AUV(8, 7003018, AuAny, AuW, AuW)});
}
// a design told
static void sumac_design(Rng &r) { strewn_args(r, 2), arena<U>(0x60)[0] = 0xc4765a + (U)r.range(-1, 3), ic_self(0x100) = aspen_id(r), rpv_global(0x13051cc) = aspen_wide(true), rpv_global(0x12ff8e0) = aspen_wide(true), rpq_table(IC_SELF, swift_table(0), {AUV(0xe4, 7003019, AuAny, AuW)}); }
// the land's meshes ended
static void sumac_meshes(Rng &r) {
    strewn_args(r, 0), apt_set(IC_SELF + 0x3c, (uint8_t)r.range(0, 3)), apt_set(IC_SELF + 0x3d, (uint8_t)r.range(0, 3)), ic_self(0x40) = ic_p(0x14000), ic_self(0x44) = (U)r.range(-1, 3), ic_self(0x48) = (U)r.range(-1, 3);
    const auto mesh = [&] { return ic_p(0x15000 + (U)r.range(0, 7) * 0x20); };
    for (U k = 0; k < 8; k++) rpq_table(0x15000 + k * 0x20, 0x15200, {AUV(4, 7003020, AuAny, AuW)}), *arena<U>(0x15004 + k * 0x20) = (r.next() & ~0xffffu) | (U)r.range(1, 9);
    for (U k = 0; k < 9; k++) {
        const U part = 0x14000 + k * 0x34;
        for (U at : {0xcu, 0x18u, 0x1cu}) *arena<U>(part + at) = mesh();
        *arena<U>(part + 0x10) = ic_p(0x14400 + k * 0x20), *arena<U>(part + 0x14) = ic_p(0x14410 + k * 0x20);
        for (U j = 0; j < 8; j++) *arena<U>(0x14400 + k * 0x20 + j * 4) = r.range(0, 3) ? mesh() : 0;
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
            {0x9fc4b0, sumac_kit, nothing, {AU(be69d0, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbd9ad0, (void *)spelt_none}, AU(bdbe60, AuAny, AuW, AuW), AU(bd9d20, AuAny, AuW, AuIn<1>), {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, AU(440ed0, AuAny, AuW), AU(cd2b50, AuAny, AuW)}, {}, 20000},
            {0x968370, sumac_batch, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U))fn)(a[0], a[1]), 0u; }, wordy_texts({all_there, {0x496c60, (void *)sumac_line}}), {}, 20000},
            {0x6f7140, sumac_window, nothing, wordy_texts({{0xddcf39, (void *)moor_each_gone}, handle, no_handle, let_go, unlinked, AU(6f5880, AuAny, AuW), AU(cd2b50, AuAny, AuW), AU(6d5fa0, AuAny, AuW)}), {}, 20000},
            {0xb83140, sumac_pictures, nothing, {all_there, AUC(bce000, AuAny, AuW), {0x703a90, (void *)&sumac_look<0x703a90>}, {0x403f30, (void *)&sumac_look<0x403f30>}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, AU(cc1f30, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cc1c60, AuUpTo<2>, AuW), {0xbc0e70, (void *)sumac_states}, AUF(475440, AuAny, AuW, AuW), AU(c1aba0, AuAny, AuW, AuW, AuW), AU(cc2090, AuAny, AuW)}, {0x13d0944}, 30000},
            {0x40fdd0, sumac_step, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, wordy_texts({all_there, {0xbce970, (void *)due_compared}, {0xbd01c0, (void *)quick_narrowed}, AU(772590, AuMaybe<0x14000>, AuX, AuW, AuW, AuW), {0x7b6180, (void *)&sumac_only<0x7b6180, 0x1306cd0>}, AU(7b5010, AuAny, AuW, AuW), {0x40f870, (void *)sumac_by_name}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, AU(47cee0, AuFirst, AuW, AuW, AuW, AuW, AuW)}), {0x1306cd0}, 20000},
            {0xcae870, sumac_archive, answers_two, wordy_texts({all_there, AUC(bda0a0, AuUpTo<2>), {0xc3c610, (void *)&rpg_says<0xc3c610, U>}}), {}, 20000},
            {0x735d20, sumac_group, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]); }, {handle, unlinked, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x735850, (void *)sumac_more}, {0x843950, (void *)sumac_same_area}, {0x733a90, (void *)&auc_assigned<0x733a90>}, {0x40f730, (void *)nt_plain_gone}, AU(734400, AuAny, AuW)}, {}, 20000},
            {0xe00920, sumac_values, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {alloc}, {}, 30000},
            {0x643b10, sumac_screen, nothing, {AU(6af760, AuAny, AuW), AUC(bce000, AuAny, AuW), AU(6b0150, AuAny, AuW), AU(6835a0, AuAny, AuW), AU(4676d0, AuAny, AuW)}, {}, 20000},
            {0x463690, sumac_bone, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, wordy_texts({all_there, {0xbd0810, (void *)due_part}, {0xbcec90, (void *)sumac_is}, {0xdde5eb, (void *)broom_number}, AU(461a50, AuAny, AuW, AuW, AuW, AuW)}), {}, 20000},
            {0x5f6d70, sumac_leaving, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({all_there, {0x4040f0, (void *)moss_style}, {0x49b9f0, (void *)rd_looked_at}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0x6a6ac0, (void *)rpg_asked}}), {0x1342708}, 20000},
            {0xa1cf10, sumac_chosen, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }, wordy_texts({{0xbd0810, (void *)due_part}, {0xbce970, (void *)due_compared}}), {}, 20000},
            {0xa3ebe0, sumac_train, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]), 0u; }, {AU(5a51a0, AuAny, AuW, AuW, AuIn<3>), AU(5a7300, AuAny, AuW, AuW), AU(561240, AuAny, AuW, AuW), AU(511d40, AuAny, AuW, AuW, AuIn<3>)}, {0x12f5544}, 20000},
            {0xbe0190, sumac_sound, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, wordy_texts({all_there, bytes_room, {0xbd0520, (void *)h9c_no_bytes}, {0xbdd290, (void *)sumac_known}, {0xbdf2d0, (void *)sumac_keeps}, AU(bdf5f0, AuAny, AuW, AuW)}), {0x10f2ba8, 0x10f2bac, 0x10f2bb0, 0x10f2bb4, 0x10f2bb8, 0x10f2bbc, 0x10f2bc0, 0x10f2bc4}, 20000},
            {0xc2c7b0, sumac_shader, nothing, {all_there, {0xbcdfd0, (void *)re_alloc}, {0xca4420, (void *)sumac_values_of}, AU(ca0700, AuAt<0x15000>, AuW, AuW), {0xddcf99, (void *)sumac_each_made}}, {}, 20000},
            {0x7374b0, sumac_pieces, nothing, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), AU(728d70, AuAny, AuW, AuB), AU(7291e0, AuAny, AuW, AuB, AuW)}, {0x10ef72c}, 30000},
            {0xaac130, sumac_way, nothing, {AU(cd75c0, AuAny, AuW), {0xbec340, (void *)alkanet_corners}, AUF(bffb60, AuAt<0x15040>, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}, AU(aabdf0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), AUC(481560, AuAny), AU(ac6000, AuAny, AuW, AuOutW<4>), AU(481620, AuAny, AuW, AuIn<4>, AuIn<4>, AuW, AuW), {0x496c60, (void *)sumac_line}}, {0x1400304, 0x13d0e34, 0x13d0db8}, 20000},
            {0x6be5a0, sumac_marks, [](void *fn) { return ((U(__fastcall *)(U))fn)(arena<U>(0x60)[0]); }, wordy_texts({all_there, {0xbcf710, (void *)larch_copied}, {0x6bd830, (void *)sumac_mark}}), {0x10ed6b8}, 20000},
            {0x5f9220, sumac_loading, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; }, wordy_texts({all_there, {0x4040f0, (void *)moss_style}, {0x49b9f0, (void *)rd_looked_at}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0x6a6ac0, (void *)rpg_asked}}), {}, 20000},
            {0x876fa0, sumac_map, nothing, {all_there, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0x8d63a0, (void *)sumac_land}, AU(800860, AuAny, AuW), AU(8d41b0, AuAny, AuW, AuW, AuW), {0xddcf39, (void *)keen_each_ended}, {0xddcf99, (void *)sumac_each_made}, AU(876250, AuAny, AuW), AUC(841750, AuAt<AU_A>), AU(83fd30, AuAny, AuW, AuW), AU(876660, AuAny, AuW, AuW)}, {0x1311650}, 20000},
            {0xac11d0, sumac_grid, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]), 0u; }, {{0xac10c0, (void *)sumac_vector}, {0xabfec0, (void *)sumac_resized}, {0xabedb0, (void *)sumac_copied}, {0xddcf39, (void *)keen_each_ended}, AUC(bce010, AuAny, AuW)}, {}, 20000},
            {0xcae530, sumac_archives, nothing, wordy_texts({AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW), AUC(bda0a0, AuUpTo<2>), AU(c3abf0, AuUpTo<4>, AuW), AU(c3abe0, AuAny, AuW), AUC(c374c0, AuAt<AU_A>), AU(c36f50, AuAny, AuW, AuW, AuW, AuW), AU(cadb10, AuAny, AuW, AuW), AU(be8230, AuAny, AuW, AuW, AuW), {0xbd9ad0, (void *)spelt_none}, AU(bdbe60, AuAny, AuW, AuW), AU(bd9d20, AuAny, AuW, AuIn<1>), {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, AU(c21040, AuAny, AuW)}), {}, 20000},
            {0xa58130, sumac_design, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, wordy_texts({all_there, AUF(a57210, AuAny, AuW, AuW), AU(a55900, AuAny, AuW, AuW), AU(a56900, AuAny, AuW), {0x6a6ac0, (void *)rpg_asked}}), {0x13051cc, 0x12ff8e0}, 20000},
            {0x8c0b00, sumac_meshes, nothing, {AUC(bce010, AuAny, AuW), AU(8c0080, AuAny, AuW)}, {}, 20000},
        });
    }
#endif
