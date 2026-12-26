// Twelve larger functions: models drawn together, shaders read back, an archive opened, a door found, what is pointed at, an animation file's start, a station ended, a piece shown (forever/src/rewrite/repeats_zzzzze.cpp).
#if EQUIV_PART == 1
// models drawn together
static U __fastcall tarn_corners(U model, const uint16_t *skin, U points, U to) { return h6_note<7002904>(model, *skin, points, to), dev_next(); }
static U __fastcall tarn_corners_at(U model, const U *sized, U place, const U *moved, const uint16_t *skin, U points, U to) { return h6_note<7002905>(model, sized[0], sized[1], place, moved[0], moved[1], *skin, points, to), dev_next(); }
static U __thiscall tarn_begun(U *, const U *look, const U *one, const U *none, U, U, U, U, U, U, U, U, U, U, U, U, U) { return dev_note(0x499160, *look), dev_note(0x499161, *one), dev_note(0x499162, *none), dev_next(); }
static void tarn_models(Rng &r) {   // two of three meshes each; what is drawn into
    rpv_global(0x13d0db8) = ic_p(0x14f00), rpv_global(0x10ffa14) = r.next(), rpv_global(0x13d2888) = 0, rpv_global(0x10f2d70) = rpv_global(0x10f2d74) = (U)(uintptr_t)&tarn_corners, rpv_global(0x10f2db0) = rpv_global(0x10f2db4) = (U)(uintptr_t)&tarn_corners_at;
    *arena<U>(0x15000) = ic_p(0x15040), *arena<U>(0x1507c) = ic_p(0x15100), *arena<U>(0x15080) = ic_p(0x15120);
    for (U k = 0; k < 3; k++) {
        const U mesh = 0x15200 + k * 0x40;
        *arena<U>(0x15100 + k * 4) = ic_p(mesh), *arena<U>(0x15120 + k * 4) = ic_p(0x15400 + k * 8), *arena<U>(0x15400 + k * 8) = (r.next() & 0xffff0000) | (U)r.range(0, 1), *arena<U>(mesh + 0x18) = (U)r.range(0, 30), *arena<U>(mesh + 0x1c) = (U)r.range(-1, 9), *arena<U>(mesh + 0x24) = ic_p(0x15500);
    }
    for (U at : {AU_A, AU_B, AU_C}) *arena<U>(at + 4) = (r.next() & 0xffff0000) | (U)r.range(1, 3);
    rpq_table(AU_A, swift_table(0), {AUV(0, 7002906, AuAny, AuW, AuW), AUV(8, 7002907, AuMaybe<0x16800>, AuW, AuW, AuW, AuW), AUV(0xc, 7002908, AuAny, AuW)});
    rpq_table(AU_B, swift_table(1), {AUV(0, 7002909, AuAny, AuW, AuW), AUV(8, 7002910, AuMaybe<0x16000>, AuW, AuW, AuW, AuW), AUV(0xc, 7002911, AuAny, AuW)}), rpq_table(AU_C, swift_table(2), {AUV(4, 7002912, AuAny, AuW)});
    rpq_table(0x14f00, swift_table(3), {AUV(0xac, 7002913, AuAny, AuW, AuW, AuW), AUV(0x44, 7002914, AuAny, AuW, AuW)});
}
static void tarn_looks(Rng &r) {
    strewn_args(r, 0), tarn_models(r), ic_self(0x3c) = (U)r.range(0, 3), ic_self(0x38) = ic_p(0x14000);
    for (U k = 0; k < 3; k++) {
        const U list = 0x14000 + k * 0x38;
        *arena<U>(list) = (U)r.range(-1, 9), *arena<U>(list + 0x20) = ic_p(0x14200 + k * 0x80), *arena<U>(list + 0x24) = (U)r.range(-1, 3), *arena<U>(list + 0x28) = (U)r.range(1, 99), *arena<U>(list + 0x2c) = (U)r.range(1, 99);
        for (U j = 0; j < 4; j++) *arena<U>(0x14204 + k * 0x80 + j * 0xc) = (U)r.range(0, 2);
    }
}
static void tarn_sorted(Rng &r) {
    strewn_args(r, 3), tarn_models(r), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = (U)r.range(-1, 3), arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0x48) = (U)r.range(1, 99), ic_self(0x4c) = (U)r.range(1, 99);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = ic_p(0x14100 + k * 0x80), *arena<U>(0x14120 + k * 0x80) = (U)r.range(0, 2), *arena<U>(0x14150 + k * 0x80) = (U)r.range(0, 5);
}
// shaders in their file
template <U AT> static U __thiscall tarn_emptied(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), list[0] = 0, list[1] = many, dev_next(); }
template <U AT> static U __thiscall tarn_room(U *list, U many) { h6_note<AT>((U)(uintptr_t)list, many); if (!list[3]) list[3] = ic_p(0x15800); if (list[1] < many) list[1] = many; return dev_next(); }
static U __thiscall tarn_header(U *file, U *to, U size) {
    h6_note<0xbe5020>(file[0], size);
    if (size != 0x18) return dev_next();
    to[0] = dev_next() % 12 ? 0x434353 : dev_next(), to[1] = dev_next() % 12 ? 0x10000 : dev_next();
    for (U k = 2; k < 6; k++) to[k] = dev_next() % 5;
    return dev_next() % 12 ? 0x18 : 4;
}
static U *__thiscall tarn_file(U *file, U name, U how) { return dev_note(0xbe5b20, name), dev_note(0xbe5b21, how), file[0] = dev_next(), file[1] = 1, file[2] = 2, file[3] = 3, file; }
static void tarn_shaders(Rng &r) { strewn_args(r, 0); for (U k = 0; k < 4; k++) ic_self(0xc + k * 0x10) = (U)r.range(0, 5), ic_self(0x10 + k * 0x10) = (U)r.range(0, 5), ic_self(0x18 + k * 0x10) = ic_p(0x14000 + k * 0x200); }
static U __thiscall tarn_reads(U file, U *to, U size) {   // (first its mark, then three numbers)
    h6_note<0xbe5020>(file, size);
    U &which = *arena<U>(0x90);
    if (which == 0) *to = dev_next() % 15 ? 0x4c434443 : dev_next();
    else if (which < 4) *to = dev_next() % 5;
    else {
        dev_note(0xbe5021, h6_at(to) < 0x40000 ? h6_at(to) : 0);
        if (size == 4) *to = dev_next() % 7;
    }
    return which++, dev_next() % 30 ? size : size + 1;
}
static U __cdecl tarn_name(U file, U text) { return dev_note(0xc43f90, file), dev_note(0xc43f91, h6_at((void *)(uintptr_t)text)), (dev_next() & ~0xffu) | (U)(dev_next() % 15 != 0); }
__attribute__((naked)) static void tarn_name_read() {
    __asm__("pushl %%ebx\n\tpushl %%edi\n\tcall %P0\n\taddl $8, %%esp\n\tretl" : : "i"(&tarn_name));
}
static U __thiscall tarn_long(U **text, U n) { return nb_note(0xbd0350, *text), dev_note(0xbd0351, n), (*text)[1] = n, dev_next(); }
static void tarn_constants(Rng &r) { strewn_args(r, 1), *arena<U>(0x90) = 0; }
// an archive opened
static void tarn_archive(Rng &r) {
    strewn_args(r, 2), *arena<U>(AU_A + 0x98) = ic_p(AU_B), ic_self(0x28) = aspen_or_none(r, AU_C), ic_self(0x2c) = (U)r.range(0, 3), apt_byte(r, IC_SELF + 0x30, 1), apt_byte(r, IC_SELF + 0xa0, 3), ic_self(0x60) = (U)r.range(0, 3), *arena<U>(0x14100) = (U)r.range(0, 3);
    if (r.range(0, 1)) apt_set(IC_SELF + 0xa0, (uint8_t)0);
    ic_self(0x38) = aspen_or_none(r, 0x14104), ic_self(0x40) = aspen_or_none(r, 0x14200), ic_self(0x48) = (U)r.range(0, 3), ic_self(0x4c) = aspen_or_none(r, 0x14300), ic_self(0x78) = ic_p(0x14400), ic_self(0x7c) = aspen_or_none(r, 0x14500);
    for (U k = 0; k < 20; k++) *arena<U>(0x14300 + k * 4) = aspen_id(r), *arena<U>(0x14500 + k * 4) = aspen_id(r);
    rpq_table(AU_B, swift_table(0), {AUV(8, 7002915, AuAny, AuW), AUV(0xc, 7002916, AuAny, AuW)});
}
// a door
static U __thiscall tarn_square(U ground, U x, U z, uint8_t *to_x, uint8_t *to_z) { return h6_note<0x8bcc90>(ground, x, z), *to_x = dev_next() % 11, *to_z = dev_next() % 11, dev_next(); }
static float __thiscall tarn_height(U walks, U x, U z) { static const float HOW[] = {0, -0.0f, -1.5f, 2, 0.001f}; return h6_note<0x492ed0>(walks, x, z), HOW[dev_next() % 5]; }
static void tarn_door(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[1] = ic_p(0x90), arena<U>(0x60)[2] = ic_p(0x94), arena<U>(0x60)[3] = ic_p(0x98), ic_self(0x64) = (U)r.range(7, 11), ic_self(0x68) = (U)r.range(7, 11), ic_self(0x6c) = ic_p(0x14000), ic_self(0x74) = ic_p(0x15000), apt_byte(r, AU_B + 0x2c, 1), rpv_global(0x12f468c) = r.range(0, 1) ? ic_p(0x16000) : 0;
    const U wide = (U)r.range(7, 11), sparse = (U)r.range(0, 9);
    *arena<float>(AU_A + 0x30) = (float)r.range(-99, 999) / 7.0f, *arena<float>(AU_A + 0x38) = (float)r.range(-99, 999) / 7.0f, *arena<U>(0x16008) = wide, *arena<U>(0x16010) = ic_p(0x16100), *arena<U>(0x16030) = ic_p(0x16400);
    for (U k = 0; k < 0x90; k++) *arena<U>(0x14000 + k * 0x18) = r.range(0, (int)sparse) ? 0 : (U)r.range(-1, 2), *arena<U>(0x14004 + k * 0x18) = r.range(0, 3) ? 2 : (U)r.range(0, 3), *arena<uint16_t>(0x16100 + k * 2) = (uint16_t)(r.range(0, 1) ? 0 : r.next()), *arena<float>(0x16400 + k * 4) = (float)r.range(-2, 1);
    for (U k = 0; k < 3; k++) apt_byte(r, 0x15020 + k * 0xb8, r.range(0, 4) ? 9 : 0), *arena<U>(0x1504c + k * 0xb8) = (U)r.range(r.range(0, 5) ? 1 : -1, 3);
}
// what is pointed at
static const U TARN_KINDS[] = {0x130b5c8, 0x13063d0, 0x12f51b4, 0x13cde74, 0x13d0680, 0x130bbec, 0x13063bc};
template <U AT> static void tarn_class(Rng &r, U object, U table, std::vector<std::pair<U, void *>> more, U always, U often) {   // which parts it has; each is the object itself
    *arena<U>(AT + 0x14) = ic_p(AT + 0x20), *arena<U>(AT + 0x18) = (U)r.range(r.range(0, 5) ? 7 : 0, 7), *arena<U>(AT + 0x50) = 0;
    for (U k = 0; k < 7; k++) *arena<U>(AT + 0x20 + k * 4) = always >> k & 1 || (often >> k & 1 && r.range(0, 2) == 0) ? ic_p(AT + 0x40) : 0;
    more.push_back({4, (void *)&broom_class<AT>}), rpq_table(object, table, more);
}
static void tarn_pointed(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = r.range(0, 9) ? ic_p(0x14000) : 0, ic_self(0x48) = aspen_or_none(r, AU_A);
    for (U k = 0; k < 7; k++) rpv_global(TARN_KINDS[k]) = k;
    const std::vector<std::pair<U, void *>> own = {AUV(0x38, 7002917, AuUpTo<2>, AuW)};
    tarn_class<0x10e00>(r, 0x14000, swift_table(0), own, r.range(0, 1), 0x1f), tarn_class<0x10e80>(r, 0x14400, swift_table(1), own, 0, 0x1c), tarn_class<0x10f00>(r, 0x14800, swift_table(2), {}, 0, 0x60), rpq_table(0x14840, swift_table(3), {AUV(0x48, 7002918, AuMaybe<0x14400>, AuW)});
    *arena<U>(0x140bc) = ic_p(0x1c240), *arena<U>(0x1c24c) = r.range(0, 9) ? ic_p(0x14800) : 0;
    for (U at : {0x140a8u, 0x144a8u}) *arena<U>(at) = ic_p(0x14900);
    apt_set(0x14900, (uint8_t)(r.range(0, 5) ? 0x12 : 0x13));
}
// an animation file
static U __thiscall tarn_file_reads(U stream, uint8_t *to, U size) {
    h6_note<0xbe5020>(stream, size);
    static const uint8_t HOW[] = {0, 1, 2, 3, 0, 1, 0x80, 2};
    static const U VERSIONS[] = {1, 4, 5, 5, 5, 4, 1, 2, 0x100};
    U &fours = *arena<U>(0x90), &ones = *arena<U>(0x94);
    if (size == 1) {
        *to = ones++ ? (uint8_t)dev_next() : HOW[dev_next() % 8];
        if (ones == 1) *arena<U>(0x98) = (*to & ~2) != 0;
    } else if (size == 2) {
        const uint16_t its = (uint16_t)(dev_next() % 3 ? dev_next() % 20 : dev_next());
        *(uint16_t *)to = dev_next() % 4 ? its : 0;
    } else {
        const U which = fours++, its = which == 0 ? dev_next() % 15 ? 0x4b524746 : dev_next() : which == 1 ? VERSIONS[dev_next() % 9] : dev_next() % 4;
        *(U *)to = which && *arena<U>(0x98) ? __builtin_bswap32(its) : its;
    }
    return dev_next();
}
static void tarn_begins(Rng &r) { strewn_args(r, 5); for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = ic_p(0x14000 + k * 0x10); arena<U>(0x60)[4] = ic_p(AU_B), *arena<U>(0x90) = *arena<U>(0x94) = *arena<U>(0x98) = 0; }
// a station
static void tarn_station(Rng &r) {
    strewn_args(r, 0), nt_handles(), ic_self(0xc4) = (U)r.range(-1, 3), ic_self(0xc0) = aspen_or_none(r, 0x14004), *arena<U>(0x14000) = (U)r.range(0, 3), ic_self(0x2f4) = (U)r.range(-1, 3), ic_self(0xd0) = wordy_any(), ic_self(0xd4) = wordy_any();
    if (!ic_self(0xc0)) ic_self(0xc4) = 0;
    const U refs[] = {0x23c, 0x1e4, 0x100, 0xd8, 0x9c, 0x80, 0x44};
    for (U k = 0; k < 7; k++) {
        quick_link(refs[k], k);
    }
    for (U k = 0; k < 3; k++) ic_self(0x2e8 + k * 4) = aspen_or_none(r, 0x15000 + k * 0x40), rpq_table(0x15000 + k * 0x40, swift_table(0), {AUV(0, 7002919, AuAny, AuW, AuW)});
}
// a piece in hand
static U __thiscall tarn_box(U self, U *to) { h6_note<7002920>(self); for (U k = 0; k < 6; k++) to[k] = dev_next() % 8 - 2 + (k == 2 || k == 3) * dev_next() % 4; return dev_next(); }
static U __thiscall tarn_priced(U self, U x, U z, U y, const U *box, U turn, U price, U a, U *why, U none, U cost) { return h6_note<7002921>(self, x, z, y, box[0], box[4], turn, price, a, none, cost), *why = dev_next() % 5 ? 2 : dev_next() % 4, (dev_next() & ~0xffu) | dev_next() % 2; }
static U __thiscall tarn_roomed(U room, U x, U z, U y, U place, U turned, const U *box, U group, U *cost, U how) { return h6_note<0x80b6b0>(room, x, z, y, place, turned, box[0], box[3], group, *cost, how), *cost = dev_next(), (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static U __thiscall tarn_level(U ground, U x, U z, U *unknown, uint8_t *is_level) { return h6_note<0x93dbf0>(ground, x, z), *unknown = dev_next(), *is_level = dev_next() % 40 != 0, dev_next() % 40 ? dev_next() | 1 : 0; }
static void tarn_piece(Rng &r) {
    strewn_args(r, 11);
    for (U k : {0u, 10u}) arena<U>(0x60)[k] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    arena<U>(0x60)[3] = ic_p(0x14000), arena<U>(0x60)[4] = ic_p(0x14010), arena<U>(0x60)[5] = r.range(0, 2) ? r.next() | 1 : 0, *arena<U>(0x14000) = (U)(r.range(0, 3) ? r.range(-502, -498) : r.range(-900, 900));
    rpv_global(0x10edc38) = r.range(0, 4) ? r.next() | 1 : 0, rpv_global(0x1313c64) = (r.next() & ~3u) | (r.range(0, 4) ? 2 : 0) | (U)(r.range(0, 2) == 0), apt_byte(r, AU_A + 0x14, 1), apt_byte(r, AU_B + 0x2c, 1), *arena<U>(AU_B + 0x54) = ic_p(AU_C), apt_set(AU_C + 4, (uint8_t)r.range(1, 7)), apt_set(AU_C + 5, (uint8_t)r.range(1, 7));
    rpq_table(IC_SELF, swift_table(0), {{0x1c, (void *)&tarn_box}, {0x54, (void *)&tarn_priced}, AUV(0x24, 7002922, AuAny, AuW), AUV(0x28, 7002923, AuUpTo<2>, AuW), AUV(0x58, 7002924, AuAny, AuW, AuB, AuB, AuW, AuW, AuW, AuIn<6>, AuW, AuW, AuW), AUV(0x5c, 7002925, AuAny, AuW, AuW), AUV(0x60, 7002926, AuAny, AuW), AUV(0x70, 7002927, AuYes, AuW), AUV(0x74, 7002928, AuUpTo<2>, AuW)});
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
            {0x96a940, tarn_looks, nothing, {AU(cc1c60, AuAny, AuW), {0x499160, (void *)tarn_begun}, AUC(425920, AuAt<0x14e00>), AU(9f8b40, AuAny, AuW, AuW, AuW), AU(cd6480, AuAny, AuW), AUF(bec340, AuAt<AU_A>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_B>, AuW, AuW), AU(40c380, AuAt<0x15000>, AuW, AuW), AU(cc66b0, AuAny, AuW), AUF(be8fe0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x10ffa14, 0x13d2888, 0x10f2d70, 0x10f2d74, 0x10f2db0, 0x10f2db4}, 20000},
            {0x977370, tarn_sorted, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, {AUF(bec340, AuAt<AU_A>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_B>, AuW, AuW), AU(40c380, AuAt<0x15000>, AuW, AuW), AU(cc66b0, AuAny, AuW), AUF(be8fe0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x10ffa14, 0x13d2888, 0x10f2d70, 0x10f2d74, 0x10f2db0, 0x10f2db4}, 20000},
            {0xc4f280, tarn_shaders, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; }, {{0xbe5b20, (void *)tarn_file}, AU(be40d0, AuYes, AuIn<4>), AU(be4f30, AuAny, AuIn<4>), {0xbe5020, (void *)tarn_header}, AU(c4ef00, AuAny, AuW), AU(c48240, AuAny, AuW), {0xc479c0, (void *)&tarn_emptied<0xc479c0>}, {0xc47a50, (void *)&tarn_emptied<0xc47a50>}, {0xc48bd0, (void *)&tarn_room<0xc48bd0>}, {0xc48c30, (void *)&tarn_room<0xc48c30>}, {0xc48c90, (void *)&tarn_room<0xc48c90>}, {0xc48cf0, (void *)&tarn_room<0xc48cf0>}, AU(c48e30, AuYes, AuIn<4>), AU(c4a180, AuYes, AuIn<4>), AU(c4d000, AuYes, AuIn<4>), AU(c4d380, AuYes, AuIn<4>), AUC(bce010, AuAny, AuW), {0xbcdfd0, (void *)re_alloc}}, {}, 20000},
            {0xc4d000, tarn_constants, [](void *fn) { return ((U(__fastcall *)(U))fn)(arena<U>(0x60)[0]); }, wordy_texts({all_there, bytes_room, {0xbcdfd0, (void *)re_alloc}, {0xddcf99, (void *)reef_names}, {0x402b90, (void *)crest_shapes}, {0xbe5020, (void *)tarn_reads}, {0xc43f90, (void *)tarn_name_read}, {0xbd0350, (void *)tarn_long}, AU(be40b0, AuUpTo<0x1000>, AuW), AU(be4090, AuAny, AuW, AuW), AU(c4a6a0, AuAny, AuW)}), {}, 20000},
            {0xc41060, tarn_archive, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {AU(c3e840, AuYes, AuW, AuW), AUC(c374c0, AuAt<AU_A>), AU(c3f330, AuAny, AuW), AU(c40730, AuAny, AuW, AuW), AU(c40480, AuAny, AuW, AuW), AU(c3b860, AuAny, AuW), AU(c3c850, AuAny, AuW, AuW, AuW), AU(c3d090, AuAny, AuW, AuW), AU(c3d1d0, AuAny, AuW), AU(c30290, AuAny, AuOutW<8>, AuW, AuW, AuW), AU(c30c80, AuAny, AuIn<8>), AU(c3d890, AuAny, AuW, AuIn<8>, AuW, AuW, AuW), AU(c51040, AuAny, AuW), AU(c3ff60, AuAny, AuW, AuW, AuW, AuW, AuW), AU(c569b0, AuAny, AuW), AU(c40280, AuAny, AuW, AuW, AuW, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}}, {}, 20000},
            {0xb9f120, tarn_door, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; }, {AU(b448b0, AuAt<AU_A>, AuW), AUC(40a090, AuAt<AU_B>), AU(800860, AuAny, AuW), {0x8bcc90, (void *)tarn_square}, AUC(494470, AuAt<0x16000>), AU(494920, AuUpTo<2>, AuW, AuW, AuW), AU(4948d0, AuUpTo<2>, AuW, AuW, AuW), {0x492ed0, (void *)tarn_height}, AU(492730, AuUpTo<2>, AuW, AuW, AuW), AU(b9ac20, AuUpTo<2>, AuW, AuW, AuW, AuW)}, {0x12f468c}, 10000},
            {0x6fd860, tarn_pointed, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; }, {AU(829aa0, AuUpTo<2>, AuW), AU(6fd710, AuAny, AuW, AuW, AuW, AuW), AU(6f22f0, AuAny, AuW)}, {0x130b5c8, 0x13063d0, 0x12f51b4, 0x13cde74, 0x13d0680, 0x130bbec, 0x13063bc}, 30000},
            {0xbda190, tarn_begins, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]) & 0xff; }, {{0xbe5020, (void *)tarn_file_reads}, AU(be40b0, AuUpTo<0x1000>, AuW), AU(be4090, AuAny, AuW, AuW), AUF(bda140, AuAny, AuW, AuB)}, {}, 30000},
            {0x56ecf0, tarn_station, nothing, wordy_texts({all_there, handle, let_go, gone_any, AU(564420, AuMaybe<AU_A>, AuW), AU(5d9640, AuAny, AuW, AuW), AU(564680, AuAny, AuW), AU(5604c0, AuAny, AuW), AU(bd1880, AuAny, AuW), AU(7e5100, AuAny, AuW), AU(800940, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}}), {}, 10000},
            {0x843d60, tarn_piece, given_eleven, {AUC(40e0b0, AuAt<AU_A>), AUC(436100, AuAt<0x14e00>), AU(8dcee0, AuUpTo<9>, AuW, AuIn<6>), AUF(4797b0, AuAny, AuW, AuB), {0x80b6b0, (void *)tarn_roomed}, AU(59a2d0, AuUpTo<4>, AuW), AU(8de200, AuAny, AuW), AU(8dee80, AuAny, AuW, AuIn<6>, AuW, AuW), AUC(40a090, AuAt<AU_B>), AU(800860, AuAny, AuW), AUC(436770, AuAt<0x14e40>), {0x93dbf0, (void *)tarn_level}, AUC(85c890, AuAny), AUC(40a010, AuAt<0x14e80>), AU(724580, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x10edc38, 0x1313c64}, 30000},
        });
    }
#endif
