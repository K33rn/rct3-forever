// Ten larger functions: a grid widened, passes drawn, a program made, models of a look drawn, ground shown, an old archive's start, references looked up again, things that share a square, ends of track that fit (forever/src/rewrite/repeats_zzzzzd.cpp).
#if EQUIV_PART == 1
// a grid
static U __thiscall kelp_squares(U *array, U many) {   // (all as they were, as many as are asked for)
    dev_note(0xba0340, many);
    if (!array[0]) array[0] = ic_p(0x16004);
    *arena<U>(0x16000) = many;
    for (U k = 0; k < many * 6 && k < 0x280; k++) if (array[0] == ic_p(0x16004)) arena<U>(0x16004)[k] = k % 6 == 0 ? dev_next() % 5 - 1 : k % 6 == 3 ? ic_p(0x16c00) : k % 6 == 4 ? dev_next() % 3 : dev_next();
    return array[1] = many, dev_next();
}
static U __thiscall kelp_taken(U *to, const U *from) { return dev_note(0xb99500, from[1]), to[0] = ic_p(0x16c00 + dev_next() % 9 * 4), to[1] = from[1], dev_next(); }
static void kelp_grid(Rng &r) {
    strewn_args(r, 4);
    for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = (U)r.range(-1, 2);
    ic_self(0x64) = (U)r.range(1, 3), ic_self(0x68) = (U)r.range(1, 3), ic_self(0x6c) = ic_p(0x14000), ic_self(0x74) = ic_p(0x15000);
    for (U k = 0; k < 64; k++) *arena<U>(0x14000 + k * 0x18) = (U)r.range(-1, 3), *arena<U>(0x14010 + k * 0x18) = (U)r.range(0, 3);
}
// passes
static float __thiscall kelp_age(U its, U time) { return h6_note<0xbf5d00>(its, time), dev_next() % 3 ? 1.5f : dev_next() % 5 ? 0.0f : -0.0f; }
static U __thiscall kelp_over(U *self, U how) {   // (out of the list, as it ends)
    h6_note<7002886>((U)(uintptr_t)self, how);
    const U k = (h6_at(self) - 0x14000) / 0x200;
    U *const node = arena<U>(0x10808 - 8 + k * 0x10);
    if (dev_next() % 5) ((U *)(uintptr_t)node[1])[0] = node[0], ((U *)(uintptr_t)node[0])[1] = node[1], node[0] = node[0], node[1] = 0;
    return dev_next();
}
static void kelp_passes(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[2] = (U)r.range(0, 1), rpv_global(0x13d288c) = (r.next() & ~0xffu) | (U)(r.range(0, 3) != 0), ic_self(4) = ic_p(0x10800);
    const U many = (U)r.range(0, 3);
    for (U k = 0; k <= many; k++) *arena<U>(0x10800 + k * 0x10) = k == many ? 0 : ic_p(0x10810 + k * 0x10), *arena<U>(0x10804 + k * 0x10) = k ? ic_p(0x107f0 + k * 0x10) : ic_p(IC_SELF + 4), *arena<U>(0x10808 + k * 0x10) = ic_p(0x14000 + k * 0x200);
    for (U k = 0; k < 4; k++) {
        const U its = 0x14000 + k * 0x200;
        rpq_table(its, swift_table(0), {{0, (void *)&kelp_over}}), *arena<U>(its + 0x10) = ic_p(0x15000 + k * 4), apt_byte(r, its + 0xed, 0), apt_byte(r, its + 0xf5, 1), apt_byte(r, its + 0xf6, 1), *arena<U>(its + 0x94) = ic_p(0x15100), *arena<U>(its + 0x114) = r.range(0, 3) ? 0 : r.next();
        if (r.range(0, 4)) apt_set(its + 0xed, (uint8_t)0);
        for (U j = 0; j < 6; j++) *arena<U>(its + 0x50 + j * 0xc) = (U)r.range(0, 4), *arena<U>(its + 0x4c + j * 0xc) = (U)r.range(0, 3), *arena<U>(its + 0x54 + j * 0xc) = (r.next() & ~3u) | (U)r.range(0, 1) | (r.range(0, 3) == 0) * 2u;
    }
    for (U k = 0; k < 8; k++) *arena<U>(0x15100 + k * 4) = ic_p(0x15200 + k * 0x10), rpq_table(0x15200 + k * 0x10, swift_table(1), {AUV(8, 7002887, AuAny, AuW), AUV(0x10, 7002888, AuAny, AuW)});
}
// a program
static U __thiscall kelp_heap(U heap, U size) { return h6_note<0xc09bb0>(heap, size), (U)(uintptr_t)re_alloc(size); }
static U __thiscall kelp_linked(U shader, const uint16_t *what, const U *its, U many, const uint16_t *more_what, const U *more_its, U more) {
    h6_note<0xc4de80>(shader, many, more);
    for (U k = 0; k < many; k++) dev_note(0xc4de81, what[k]), dev_note(0xc4de82, its[k]);
    for (U k = 0; k < more; k++) dev_note(0xc4de83, more_what[k]), dev_note(0xc4de84, more_its[k]);
    return dev_next();
}
static void kelp_program(Rng &r) {
    static const uint8_t WHAT[] = {2, 0x25, 0x1d, 2, 0x25, 0x1d, 3};
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(AU_A), arena<U>(0x60)[1] = r.range(0, 9) ? ic_p(0x10800) : 0, *arena<U>(AU_A + 4) = aspen_id(r), *arena<U>(AU_A + 8) = ic_p(AU_B), *arena<U>(AU_B + 0x40) = r.next();
    const U many = (U)r.range(1, 7);
    for (U k = 0; k <= many; k++) *arena<U>(0x10800 + k * 0x10) = k == many ? 0 : ic_p(0x10810 + k * 0x10), *arena<U>(0x10808 + k * 0x10) = ic_p(0x14000 + k * 0x20);
    for (U k = 0; k < 9; k++) *arena<U>(0x14014 + k * 0x20) = ic_p(0x14200 + k * 8), apt_byte(r, 0x14018 + k * 0x20, 4), apt_set(0x14202 + k * 8, WHAT[r.range(0, 6)]);
}
// models of a look
static U __fastcall kelp_corners(U model, const uint16_t *skin, U points, U to) { return h6_note<7002889>(model, *skin, points, to), dev_next(); }
static U __thiscall kelp_begun(U *, const U *look, const U *a, const U *b, const U *colour, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(0x5bab50, *look), dev_note(0x5bab51, *a), dev_note(0x5bab52, *b), dev_note(0x5bab53, *colour), dev_next(); }
static void kelp_look(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = (U)r.range(0, 3), arena<U>(0x60)[1] = arena<U>(0x60)[0] + (U)r.range(-1, 3), ic_self(0) = ic_p(0x14000), ic_self(0x90) = ic_p(0x13f00), *arena<float>(IC_SELF + 0xc) = (float)r.range(0, 1000) / 1000.0f, ic_self(0xb8) = (U)r.range(1, 99), ic_self(0xbc) = (U)r.range(1, 99);
    rpv_global(0x13d0db8) = ic_p(0x14f00), rpv_global(0x10ffa14) = r.next(), rpv_global(0x13d2888) = 0, rpv_global(0x10f2d70) = rpv_global(0x10f2d74) = (U)(uintptr_t)&kelp_corners;
    for (U k = 0; k < 8; k++) *arena<U>(0x13f00 + k * 8) = (U)r.range(0, 4);
    for (U k = 0; k < 5; k++) *arena<U>(0x1405c + k * 0xd0) = (U)r.range(0, 2);
    *arena<U>(0x15000) = ic_p(0x15040), *arena<U>(0x1507c) = ic_p(0x15100), *arena<U>(0x15080) = ic_p(0x15120);
    for (U k = 0; k < 3; k++) {
        const U mesh = 0x15200 + k * 0x40;
        *arena<U>(0x15100 + k * 4) = ic_p(mesh), *arena<U>(0x15120 + k * 4) = ic_p(0x15400 + k * 8), *arena<U>(0x15400 + k * 8) = (r.next() & 0xffff0000) | (U)r.range(0, 1), *arena<U>(mesh + 0x18) = (U)r.range(0, 30), *arena<U>(mesh + 0x1c) = (U)r.range(-1, 6), *arena<U>(mesh + 0x24) = ic_p(0x15500);
    }
    for (U at : {AU_A, AU_B, AU_C}) *arena<U>(at + 4) = (r.next() & 0xffff0000) | (U)r.range(1, 3);
    rpq_table(AU_A, swift_table(0), {AUV(0, 7002890, AuAny, AuW, AuW), AUV(8, 7002891, AuMaybe<0x16800>, AuW, AuW, AuW, AuW), AUV(0xc, 7002892, AuAny, AuW)});
    rpq_table(AU_B, swift_table(1), {AUV(0, 7002893, AuAny, AuW, AuW), AUV(8, 7002894, AuMaybe<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 7002895, AuAny, AuW)}), rpq_table(AU_C, swift_table(2), {AUV(4, 7002896, AuAny, AuW)});
    rpq_table(0x14f00, swift_table(3), {AUV(0xac, 7002897, AuAny, AuW, AuW, AuW), AUV(0x44, 7002898, AuAny, AuW, AuW)});
}
// ground beneath a piece
static U *__fastcall kelp_beneath(U *to) { dev_note(0x827510, 1); for (U k = 0; k < 7; k++) to[k] = k ? 9 : 0; return to; }
static U __thiscall kelp_placed(U self, U *to, U a, U b, U c, U d, U e, U f) { return h6_note<0x8470f0>(self, a, b, c, d, e, f), to[0] = dev_next() % 6 ? ic_p(0x14000) : 0, to[1] = dev_next() % 4, to[2] = dev_next() % 4, to[3] = dev_next(), dev_next(); }
static U __thiscall kelp_square(const U *beneath, U x, U z, U *to_x, U *to_z) { return h6_note<0x828560>(beneath[1], x, z), *to_x = dev_next() % 4, *to_z = dev_next() % 3, dev_next(); }
static void kelp_ground(Rng &r) {
    strewn_args(r, 6), rpv_global(0x1313c88) = r.next(), *arena<U>(0x14010) = (U)r.range(0, 3), *arena<U>(0x14014) = (U)r.range(0, 3), *arena<U>(0x14018) = ic_p(0x14100), apt_set(0x14900, (uint8_t)(r.range(0, 5) ? 0x15 : 0x14)), apt_set(0x14901, (uint8_t)r.range(r.range(0, 3) ? 3 : 0, 4));
    rpq_table(IC_SELF, swift_table(0), {AUV(0x9c, 7002899, AuYes, AuW), AUV(0x94, 7002900, AuYes, AuW), AUV(0x24, 7002901, AuAny, AuW)});
}
// the start of an old archive
static void kelp_archive(Rng &r) {
    strewn_args(r, 8), arena<U>(0x60)[0] = ic_p(AU_B), arena<U>(0x60)[1] = (U)r.range(4, 5), arena<U>(0x60)[2] = r.next() & ~0xffu, arena<U>(0x60)[3] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[4] = (U)r.range(0, 3), arena<U>(0x60)[5] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[6] = ic_p(AU_C), arena<U>(0x60)[7] = ic_p(AU_A);
    *arena<U>(0x90) = (U)r.range(0, 2) == 0, arena<U>(0x60)[2] |= *arena<U>(0x90), rpq_table(AU_A, swift_table(0), {AUV(8, 7002902, AuAny, AuW, AuW)});
}
static U __thiscall kelp_reads_turned(U stream, U *to, U size) {   // (few of anything, as the archive has its numbers)
    h6_note<0xbe5020>(stream, size);
    const U its = dev_next() % 9 ? dev_next() % 4 : dev_next() % 60;
    if (size == 4) *to = *arena<U>(0x90) ? its << 24 : its;
    else dev_note(0xbe5021, h6_at(to));
    return dev_next();
}
// references to other archives
static U __thiscall kelp_bits(U *bits, U many) { return dev_note(0xc3b8e0, many), bits[0] = ic_p(0x15800), bits[1] = many, dev_next(); }
static U __thiscall kelp_symbol(U symbols, U name, U a, U b, U *hash, U *how) { return h6_note<0xbd9a70>(symbols, name, a, b, *hash, *how), dev_next() % 3 ? ic_p(0x14800 + dev_next() % 4 * 4) : 0; }
static U **__fastcall kelp_named(U **to, U which) { return dev_note(0xc3c100, which), *to = (U *)(uintptr_t)wordy_any(), to; }
static int __cdecl kelp_warned(const char *form, U self, const char *file, const char *name, U symbol) { return h9c_note(0xc34850, form), h6_note<0xc34850>(self, symbol), h9c_note(0xc34851, file), h9c_note(0xc34852, name), 0; }
static void kelp_symbols(Rng &r) {
    strewn_args(r, 1), ic_self(0x6c) = ic_p(AU_A), *arena<U>(AU_A + 0x30) = (U)r.range(r.range(0, 5) ? 3 : 0, 5), *arena<U>(AU_A + 0x3c) = ic_p(AU_B), *arena<U>(AU_B + 0x28) = ic_p(0x14000), apt_byte(r, IC_SELF + 0x64, 1), ic_self(0x24) = wordy_text(re_one_of(RE_WORDS), true), rpv_global(0x10f3058) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    const U size = *arena<uint8_t>(IC_SELF + 0x64) ? 0x10 : 0xc, many = (U)(r.range(0, 9) ? r.range(0, 5) : r.range(30, 36));
    *arena<U>(AU_B + 0x20) = many * size + (U)r.range(0, 3), ic_self(0x98) = ic_p(0x15800), ic_self(0x9c) = r.range(0, 1) ? 0 : many;
    for (U k = 0; k < 40; k++) *arena<U>(0x14000 + k * size) = ic_p(0x14900 + k * 4), *arena<U>(0x14008 + k * size) = r.range(0, 5) ? ic_p(0x15000 + (U)r.range(0, 5) * 0x20) : 0, *arena<U>(0x14900 + k * 4) = (U)r.range(0, 2);
    for (U k = 0; k < 4; k++) *arena<U>(0x14800 + k * 4) = (U)r.range(0, 2);
    for (U k = 0; k < 6; k++) *arena<U>(0x15000 + k * 0x20) = aspen_or_none(r, AU_C), *arena<U>(0x15010 + k * 0x20) = (U)r.range(0, 2);
    rpq_table(AU_C, swift_table(0), {{0x14, (void *)&crest_let_go<7002903>}});
}
// a square shared
static U __thiscall kelp_corner(U its, U x, U z, U *to_x, U *to_z) { return h6_note<0x827530>(its, x, z), *to_x = dev_next() % 2, *to_z = dev_next() % 2, dev_next(); }
static void kelp_share(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14040);
    for (U k = 0; k < 2; k++) {
        const U its = 0x14000 + k * 0x40, shape = 0x14100 + k * 0x80;
        *arena<U>(its) = ic_p(shape), *arena<U>(its + 0xc) = (U)r.range(-4, 5), *arena<U>(its + 0x10) = (U)r.range(0, r.range(0, 20) ? 3 : 5), *arena<U>(its + 0x14) = (U)r.range(0, r.range(0, 20) ? 3 : 5);
        *arena<U>(shape + 8) = (r.next() & 0xffff0000) | (U)r.range(0, r.range(0, 9) ? 8 : 10), *arena<U>(shape + 0x10) = 2, *arena<U>(shape + 0x18) = ic_p(0x14200 + k * 0x80), *arena<U>(shape + 0x48) = r.range(0, 2) ? 0x13 : 0x12;
        for (U j = 0; j < 4; j++) {
            const U square = 0x14200 + k * 0x80 + j * 0x14;
            *arena<U>(square + 4) = (U)r.range(-3, 3), *arena<U>(square + 8) = *arena<U>(square + 4) + (U)r.range(0, r.range(0, 3) ? 9 : 40), *arena<U>(square + 0xc) = ic_p(0x14400 + (U)r.range(0, 7) * 0x10);
        }
    }
    for (U k = 0; k < 0x24; k++) *arena<U>(0x14400 + k * 4) = r.range(0, 3) ? r.next() | r.next() : r.next() & r.next();
}
// ends of track
static U __fastcall kelp_bend(U end) { return dev_note(0xbc54b0, end), dev_next() % 5 ? 1 : 2; }
static U __fastcall kelp_slope(U end) { return dev_note(0xbc54e0, end), dev_next() % 3 ? 1 : 2; }
static U __fastcall kelp_turned(U bend) { return dev_note(0xbc4b50, bend), dev_next() % 9 ? bend % 8 : 3; }
static U __fastcall kelp_tilted(U slope) { return dev_note(0xbc4c00, slope), dev_next() % 9 ? slope : 3; }
static void kelp_ends(Rng &r) {
    static const char *const JOINS[] = {"flat", "FLAT", "bank", "flat"};
    strewn_args(r, 5), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[4] = (U)r.range(0, r.range(0, 9) ? 4 : 6), ic_self(0) = ic_p(0x14200), *arena<U>(0x14000) = ic_p(0x14400);
    for (U at : {IC_SELF + 4, 0x14004u}) *arena<U>(at) = r.next();
    for (U k = 0; k < 2; k++) {
        const U piece = 0x14200 + k * 0x200;
        *arena<U>(piece + 0x18) = r.range(0, 3) ? r.next() | 0x400000 : r.next() & ~0x400000u, *arena<U>(piece + 0xe4) = (U)r.range(1, 4), *arena<U>(piece + 0x16c) = (U)(r.range(0, 2) ? 0 : r.range(0, 3));
        for (U at : {0x38u, 0x54u}) *arena<U>(piece + at + 0x10) = r.range(0, 15) ? (U)(r.range(0, 5) ? 1 : 2) : 7, *arena<U>(piece + at + 0x18) = r.range(0, 9) ? (U)(uintptr_t)JOINS[r.range(0, 9) ? 0 : r.range(0, 3)] : 0;
        for (U at : {0x114u, 0x118u}) *arena<U>(piece + at) = (U)(r.range(0, 5) ? 0 : r.range(0, 2));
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
            {0xba2ac0, kelp_grid, given_four, {{0xba0340, (void *)kelp_squares}, AU(b9be60, AuAny, AuW, AuW), {0xb99500, (void *)kelp_taken}, AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)re_alloc}, {0xddcf39, (void *)moor_each_gone}}, {}, 20000},
            {0xbf5f20, kelp_passes, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, {{0xbf5d00, (void *)kelp_age}, AU(c26ef0, AuAny, AuW)}, {0x13d288c}, 20000},
            {0xbe2450, kelp_program, answers_two, {{0xbcdfd0, (void *)re_alloc}, {0xc09bb0, (void *)kelp_heap}, AU(c09bd0, AuAny, AuW, AuW), AU(be2250, AuAny, AuW, AuW), {0xc4de80, (void *)kelp_linked}}, {}, 20000},
            {0x9719c0, kelp_look, given_two, {{0x5bab50, (void *)kelp_begun}, AU(cd6480, AuAny, AuW), AUF(bec340, AuAt<AU_A>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_B>, AuW, AuW), AU(40c380, AuAt<0x15000>, AuW, AuW), AU(cc66b0, AuAny, AuW), AUF(be8fe0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x10ffa14, 0x13d2888, 0x10f2d70, 0x10f2d74}, 20000},
            {0x847c90, kelp_ground, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }, {{0x827510, (void *)kelp_beneath}, {0x8470f0, (void *)kelp_placed}, {0x828560, (void *)kelp_square}, AU(bb4280, AuAny, AuW), AU(bb3e70, AuAt<0x14900>, AuW), AU(59a2d0, AuAny, AuW), AU(bc51e0, AuAny, AuOutW<16>), AU(bc9430, AuAny, AuW, AuW, AuW, AuW, AuInOut<16>, AuW), AU(bc54b0, AuUpTo<2>, AuIn<16>), AU(bc53d0, AuAny, AuInOut<16>, AuW, AuW, AuW), AU(bc5420, AuUpTo<4>, AuIn<16>), AU(bc5450, AuUpTo<4>, AuIn<16>), AU(bc53b0, AuUpTo<8>, AuIn<16>), AU(bc5480, AuUpTo<2>, AuIn<16>), AU(8e3690, AuAny, AuW, AuW, AuW, AuW, AuB)}, {0x1313c88}, 30000},
            {0xbda5c0, kelp_archive, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__fastcall *)(U, U, U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]), 0u; }, {{0xbe5020, (void *)kelp_reads_turned}, AU(be40b0, AuUpTo<0x1000>, AuW), AU(be4090, AuAny, AuW, AuW), {0xbcdfd0, (void *)re_alloc}}, {}, 20000},
            {0xc3d560, kelp_symbols, answers_of, wordy_texts({all_there, room, bytes_room, {0xc3b8e0, (void *)kelp_bits}, {0xbd9a70, (void *)kelp_symbol}, {0xc3c100, (void *)kelp_named}, {0xc34850, (void *)kelp_warned}}), {0x10f3058}, 20000},
            {0x85eee0, kelp_share, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]) & 0xff; }, {{0x827530, (void *)kelp_corner}, AUF(85cfd0, AuUpTo<2>, AuW, AuW, AuW)}, {}, 50000},
            {0xbc6f00, kelp_ends, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]) & 0xff; }, {{0xbc54b0, (void *)kelp_bend}, {0xbc54e0, (void *)kelp_slope}, {0xbc4b50, (void *)kelp_turned}, {0xbc4c00, (void *)kelp_tilted}, AU(bc3dc0, AuUpTo<2>, AuW), {0xde22df, (void *)broom_compared}, AUF(bc5fd0, AuYes, AuW, AuW, AuW), AU(bc5580, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 50000},
        });
    }
#endif
