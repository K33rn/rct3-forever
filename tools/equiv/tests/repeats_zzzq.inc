// More short functions (forever/src/rewrite/repeats_zzzq.cpp).
#if EQUIV_PART == 1
static void *__cdecl quick_alloc(U size) { return size == 0xf0 && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (at times none for a column)
static U __thiscall quick_same(U **one, U **other) {   // (0 when they are)
    nb_note(0xbce970, *one), nb_note(0xbce971, *other);
    if ((*one)[1] != (*other)[1]) return dev_next() | 1;
    for (U i = 0; i < (*one)[1]; i++) if (((uint16_t *)(uintptr_t)(*one)[3])[i] != ((uint16_t *)(uintptr_t)(*other)[3])[i]) return dev_next() | 1;
    return 0;
}
static void quick_link(U offset, U k) {   // a reference of its own in a list, with a table to hear by
    const U link = offset + 8, next = 0x1c300 + k * 0x20, before = next + 0x10;
    ic_self(link) = ic_p(next), ic_self(link + 4) = ic_p(before), *arena<U>(next + 4) = *arena<U>(before) = ic_p(IC_SELF + link);
    rpq_table(IC_SELF + offset, WORDY_TABLES + 0x40, {AUV(0, 7001050, AuAny, AuW)});
}
static U *__thiscall quick_photo(U *room, U a, U b, U c, U **name, U d, U e, U f, U g) {
    h6_note<0x472750>((U)(uintptr_t)room, a, b, c, d, e, f, g), nb_note(0x472750, *name);
    for (U i = 0; i < 0xe8 / 4; i++) room[i] = dev_next();
    return room;
}
// a pool's details
static U **__fastcall quick_money(U **to, U much, U none) { return dev_note(0x6be770, much), dev_note(0x6be770, none), *to = (U *)(uintptr_t)wordy_any(), to; }
static U __thiscall quick_line(U line, U **text) { return dev_note(0x615d70, line), nb_note(0x615d70, *text), dev_next(); }
static void quick_pool(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = brief_often(r) ? ic_p(AU_A) : 0;
    *arena<U>(AU_A + 0x94) = ic_p(AU_B), *arena<U>(AU_A + 0xa0) = ic_p(AU_C);
}
// a window to watch things in
static U __thiscall quick_titled(U self, U **title, U one, U wide) { return h6_note<0xc6af40>(self, one, wide), nb_note(0xc6af40, *title), dev_next(); }
static U __thiscall quick_column(U room, U **name, U colour, U none) { return h6_note<0xc661d0>(room, colour, none), nb_note(0xc661d0, *name), dev_next(); }
// options
static void __thiscall quick_options(U **to, U from) { dev_note(0x834180, from), *to = (U *)(uintptr_t)wordy_any(); }
static U __thiscall quick_word(U **options, U **word) {
    static const char *const ALL[] = {"shark", "truck", "doom", "Rock", "sharks", ""};
    nb_note(0x834540, *options), nb_note(0x834541, *word);
    if (dev_next() % 4 == 0) return dev_next() | 1;
    return *word = re_text(re_one_of(ALL)), 0;
}
// what is shown
static void __thiscall quick_refers(U *ref, U *other) {
    h6_note<0x532a80>((U)(uintptr_t)ref, other[0], other[1], other[5], other[6] & 0xff);
    ref[5] = dev_next() % 4 ? brief_thing(1) : 0, *(uint8_t *)&ref[6] = dev_next() % 2;
}
static void quick_shown(Rng &r) {
    brief_fresh(r), rpv_global(0x1310f90) = 1, nt_handles();
    brief_ref(r, IC_SELF + 0x108, brief_often(r) ? brief_thing(0) : 0, 1, 0), *arena<U>(0x60) = r.range(0, 1) ? r.next() : 0;
}
// a visit
static void quick_visit(Rng &r) {
    brief_fresh(r), rpv_global(0x130bbec) = 0, rpv_global(0x130b5c8) = 1, rpv_global(0x13d0188) = 2;
    brief_ref(r, IC_SELF + 0xc0, brief_thing(0), 0, 0), brief_ref(r, BRIEF_THINGS + 0x98, brief_thing(1), 1, 1), brief_ref(r, IC_SELF + 0xe4, brief_thing(2), 2, 2);
    *arena<uint8_t>(IC_SELF + 0x184) = (uint8_t)(r.range(0, 1) * r.range(1, 255)), ic_self(0x1ac) = (U)r.range(1, 3), ic_self(0x74) = ic_p(AU_A);
    *arena<U>(BRIEF_THINGS + 0x444) = (U)r.range(-1, 4), *arena<U>(0x60) = (r.next() & ~0xffu) | (U)(r.range(0, 2) ? r.range(1, 255) : 0);
}
// texts
static U **__fastcall quick_language(U **to) {
    static const char *const ALL[] = {"English", "Chinese", "SChinese"};
    return dev_note(0x453630, 1), *to = re_text(re_one_of(ALL)), to;
}
static const U QUICK_JOBS[] = {0x12fa77c, 0x12fac30, 0x12fbf3c, 0x1303038, 0x12fdcc4, 0x13058b0, 0x1301588, 0x12fc364};
static void quick_job(Rng &r) {
    brief_fresh(r), ic_self(0x524) = r.range(0, 20) ? (U)r.range(0, 9) : r.next();
    for (U k = 0; k < 8; k++) {
        rpv_global(QUICK_JOBS[k]) = r.range(0, 4) ? ic_p(AU_A + k * 0x10) : 0;
        for (U i = 0; i < 4; i++) arena<uint16_t>(AU_A + k * 0x10)[i] = i < 3 ? (uint16_t)('a' + k + i) : 0;
    }
}
static U __fastcall quick_words(U of) { return dev_note(0xb92540, of), dev_next() % 4 ? ((U *)(uintptr_t)wordy_any())[3] : 0; }
static void quick_name(Rng &r) { brief_fresh(r), rpv_global(0x13d0218) = 1, brief_ref(r, IC_SELF + 0x84, brief_often(r) ? brief_thing(0) : 0, 1, 0), ic_self(0x5c) = wordy_any(); }
// a computer
static int64_t __cdecl quick_speed() {
    static const int64_t AT[] = {0, 0x3e800000, 0x51400000, 0x70800000, 0x96000000, 0x100000000, -5, 0x1003e80000};
    return dev_note(0x638da0, 1), AT[dev_next() % 8] + (int64_t)(dev_next() % 3) - 1;
}
static void __stdcall quick_memory(U *status) {
    static const U AT[] = {0, 0xfa00000, 0x1f400000, 0x40000000, 0x90000000};
    dev_note(0xf26160, 1), status[2] = AT[dev_next() % 5] + dev_next() % 3 - 1;
}
static void quick_computer(Rng &r) {
    brief_fresh(r), rpv_global(0xf26160) = (U)(uintptr_t)quick_memory, rpv_global(0x13d0db8) = ic_p(AU_A), rpv_global(0x1106c80) = (U)r.range(-3, 3);
    *arena<uint8_t>(AU_A + 0x31d) = r.range(0, 9) ? (uint8_t)r.range(0, 9) : (uint8_t)r.next();
}
// what is let go of
static void quick_left(Rng &r) {
    brief_fresh(r), rpv_global(0x130654c) = 0, nt_handles(), quick_link(0x108, 0), quick_link(0x198, 1);
    brief_ref(r, IC_SELF + 0x10c, brief_often(r) ? brief_thing(0) : 0, 0, 0), ic_self(0x19c) = r.next();
}
static void quick_owner(Rng &r) {
    brief_fresh(r), rpv_global(0x13cee84) = 2, nt_handles(), quick_link(0x78, 0), rpq_table(BRIEF_THINGS, WORDY_TABLES, {AUV(0, 7001051, AuAny, AuW, AuW)});
    brief_ref(r, IC_SELF + 0x7c, brief_often(r) ? brief_thing(0) : 0, 2, 0);
}
static U *__thiscall quick_place(U parts, U *room, U which) {
    h6_note<0x7001052>(parts, which);
    for (U i = 0; i < 16; i++) room[i] = dev_next();
    return room;
}
static void quick_seat(Rng &r) {
    brief_fresh(r), rpv_global(0x130bbec) = 0, rpv_global(0x130b5c8) = 1;
    ic_self(0x378) = r.range(0, 5) ? r.next() | 1 : 0, ic_self(0x374) = ic_p(AU_A);
    brief_ref(r, IC_SELF + 0x3b0, brief_thing(0), 0, 0), brief_ref(r, BRIEF_THINGS + 0x98, brief_thing(1), 1, 1);
    *arena<U>(BRIEF_THINGS + 0x284) = ic_p(AU_B), rpq_table(AU_B + 8, WORDY_TABLES, {{8, (void *)quick_place}});
}
static U **__thiscall quick_narrowed(U **to, U **from) { return nb_note(0xbd01c0, *from), *to = re_text(re_one_of(RE_WORDS), true), to; }
template <U AT> static void __thiscall quick_dropped(U files, U **name, U **folder) { dev_note(AT, files), re_note_bytes(AT, *name), re_note_bytes(AT, *folder); }
static void quick_files(Rng &r) {
    brief_fresh(r), ic_self(0x54) = ic_p(AU_A), *arena<U>(AU_A + 0x14) = r.range(0, 3) ? ic_p(AU_B) : 0, ic_self(0x44) = wordy_any();
    for (U i = 0; i < 4; i++) arena<char>(AU_B)[i] = i < 3 ? (char)('a' + r.range(0, 25)) : 0;
}
static void quick_camera(Rng &r) {
    brief_fresh(r), ic_self(4) = ic_p(BRIEF_THINGS), rpv_global(0x12f83f0) = r.range(0, 2) ? ic_p(AU_B) : 0, au_floats(r, AU_B + 0x7c, AU_B + 0x8c, 999);
    rpq_table(IC_SELF, WORDY_TABLES, {AUV(8, 7001053, AuAny, AuW, AuIn<2>)});
}
static void quick_button(Rng &r) {
    brief_fresh(r), rpv_global(0x1341524) = 1, brief_ref(r, IC_SELF + 0x24, brief_often(r) ? brief_thing(0) : 0, 1, 0), *arena<U>(BRIEF_THINGS + 0xa8) = (U)r.range(0, 4);
    *arena<U>(0x60) = (r.next() & ~0xffu) | (r.range(0, 1) ? (U)r.range(1, 255) : 0);
}
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const RprStubs refer = {AU(8055c0, AuAny, AuW, AuW), {0x805750, (void *)ra_no_handle}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        au_tests({
            {0x4737b0, [](Rng &r) { brief_fresh(r), rpq_table(IC_SELF, WORDY_TABLES, {AUV(0, 7001054, AuNo, AuW), AUV(4, 7001055, AuYes, AuW)}), ic_self(0x1d4) = r.range(0, 1) ? r.next() : 0; }, answers,
             wordy_texts({{0x472750, (void *)quick_photo}, AU(800860, AuAny, AuW)}), {}, 3000},
            {0xa82220, quick_pool, given, wordy_texts({{0x6be770, (void *)quick_money}, {0x615d70, (void *)quick_line}, AU(616260, AuAny, AuW, AuStr), {0xddcdb5, (void *)rf_print}, {0xcd23d0, (void *)&re_number<0xcd23d0>}}), {}, 3000},
            {0xc32f60, brief_fresh, answers, wordy_texts({{0xbcdfc0, (void *)quick_alloc}, {0xc6af40, (void *)quick_titled}, {0xc661d0, (void *)quick_column}, AU(c6a040, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}), {}, 2000},
            {0x825780, [](Rng &r) { brief_fresh(r), *arena<U>(0x60) = r.next(); }, given, wordy_texts({{0x834180, (void *)quick_options}, {0x834540, (void *)quick_word}, {0xbce970, (void *)quick_same}}), {}, 3000},
            {0x72df40, quick_shown, given, with(refer, {AU(880f60, AuAny, AuW), AUC(8839b0, AuAny), AU(882ad0, AuAny, AuW, AuW), {0x532a80, (void *)quick_refers}, AU(800860, AuAny, AuW), AU(8826f0, AuAny, AuW, AuW), AU(72e7c0, AuAny, AuW, AuW)}), {0x1310f90}, 4000},
            {0xb8ef10, quick_visit, given, {AU(b8df10, AuAny, AuW), AU(b8a7f0, AuAny, AuW), AU(741740, AuAny, AuW), AU(860530, AuAny, AuW, AuW), AU(865500, AuAny, AuW), AUF(b10430, AuAny, AuW, AuW), AU(b87eb0, AuAny, AuW), AU(b8c730, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x130bbec, 0x130b5c8, 0x13d0188}, 4000},
            {0x617840, brief_fresh, answers, wordy_texts({{0x453630, (void *)quick_language}, {0xbce970, (void *)quick_same}}), {}, 2000},
            {0x7a8270, quick_job, [](void *fn) { return (U)(uintptr_t)((void *(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x60)); }, wordy_texts({{0x7c8b10, (void *)&wordy_in<0x7c8b10>}}), {0x12fa77c, 0x12fac30, 0x12fbf3c, 0x1303038, 0x12fdcc4, 0x13058b0, 0x1301588, 0x12fc364}, 3000},
            {0xb87b10, quick_name, nothing, wordy_texts({{0xb92540, (void *)quick_words}, {0xcd23a0, (void *)laid_number}}), {0x13d0218}, 2000},
            {0x638f80, quick_computer, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {{0x638da0, (void *)quick_speed}}, {0xf26160, 0x13d0db8, 0x1106c80}, 9000},
            {0x8b6fb0, quick_left, nothing, with(refer, {AU(8b6e80, AuAny, AuW)}), {0x130654c}, 2000},
            {0xb7b9d0, quick_owner, nothing, with(refer, {AU(b7a4c0, AuAny, AuW)}), {0x13cee84}, 2000},
            {0x4aca40, quick_seat, [](void *fn) { return ((void(__thiscall *)(void *, U, void *))fn)(AU_SELF, 0x77, arena<void>(AU_C)), 0u; }, {}, {0x130bbec, 0x130b5c8}, 2000},
            {0xb333e0, quick_files, nothing, wordy_texts({{0xbd0520, (void *)rpr_no_bytes}, {0xbd01c0, (void *)quick_narrowed}, AUC(496040, AuAny), {0x496aa0, (void *)&quick_dropped<0x496aa0>}, {0x496a60, (void *)&quick_dropped<0x496a60>}}), {}, 2000},
            {0xa60590, quick_camera, nothing, {}, {0x12f83f0}, 3000},
            {0x9bcf80, quick_button, given, {AU(67b4b0, AuAny, AuW, AuW, AuW)}, {0x1341524}, 2000},
        });
    }
#endif
