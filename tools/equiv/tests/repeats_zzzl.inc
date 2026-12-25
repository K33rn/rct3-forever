// Thoughts said and listed, an animal's state, a file window's folders and files (forever/src/rewrite/repeats_zzzl.cpp).
#if EQUIV_PART == 1
enum : U { PONDERED_ROWS = 0x13000, PONDERED_TABLE = 0x12a00 };
static U *__thiscall pondered_says(U self, U *to) { return dev_note(0x7001028, self), *to = wordy_any(), to; }
static U __thiscall pondered_way(U self, U thought, U way) { return h6_note<0x7001029>(self, thought, way), dev_next() % 2 ? ic_p(0x12140) : 0; }
static void pondered_objects(Rng &r, std::initializer_list<U> ids) {   // (two of a class of four parts, each part's every word its own functions' table)
    for (U object : {(U)AU_A, (U)AU_B}) {
        rpq_table(object, WORDY_TABLES, {{4, (void *)rsr_class}});
        *arena<U>(object + 0x18) = ic_p(AU_C), *arena<U>(object + 0x1c) = (U)r.range(3, 4);
        for (U at = 0x40; at < 0x180; at += 4) *arena<U>(object + at) = ic_p(PONDERED_TABLE);
    }
    *arena<void *>(PONDERED_TABLE) = (void *)pondered_says, *arena<void *>(PONDERED_TABLE + 4) = (void *)pondered_way, *arena<void *>(PONDERED_TABLE + 0x24) = (void *)pondered_says;
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = r.range(0, 5) ? ic_p(AU_C + 0x20 + k * 0x20) : 0, *arena<U>(AU_C + 0x30 + k * 0x20) = 0x40 + k * 0x10;
    for (U id : ids) rpv_global(id) = (U)r.range(0, 3);
}
static void pondered_handles(Rng &r) {
    nt_handles();
    for (U k = 0; k < 3; k++) *arena<U>(0x1c008 + k * 0x40) = r.next(), *arena<U>(0x1c00c + k * 0x40) = r.range(0, 5) ? ic_p(AU_A + (U)r.range(0, 1) * 0x200) : 0;
}
static U pondered_handle(Rng &r) { return ic_p(0x1c000 + (U)r.range(0, 2) * 0x40); }
// a state
static U *__thiscall pondered_ref(U *ref, const char *name, U table, U one) { return ra_letters(0x4040f0, name), dev_note(0x4040f0, table), dev_note(0x4040f0, one), ref[0] = dev_next(), ref[2] = ic_p(0x12100), ref; }
static void pondered_state(Rng &r) {
    wordy_fresh(r), pondered_objects(r, {0x13d0058}), pondered_handles(r), spelt_words(0x12100, "escaped");
    ic_self(0x78) = (U)r.range(-1, 3), ic_self(0x7c) = ic_p(AU_D), ic_self(0xa8) = r.next(), ic_self(0xac) = r.range(0, 2) ? r.next() & ~0xffu : r.next(), arena<U>(0x60)[0] = 0;
    for (U k = 0; k < 4; k++) {
        const U part = AU_D + k * 0x1c;
        *arena<U>(part + 4) = pondered_handle(r), *arena<U>(part + 0x14) = r.range(0, 1) ? ic_p(AU_A + 0x50) : 0, *arena<U>(part + 0x18) = r.range(0, 2) ? r.next() & ~0xffu : r.next();
    }
}
// a thought
extern "C" uint32_t __cdecl call_in_place_fast(uintptr_t fn, uint32_t first, uint32_t second, uint32_t bytes, void(__cdecl *fill)(uint8_t *area, void *context), void *context);
struct PonderedRef { U words[5]; };
static void pondered_refer(U *ref, U handle) {
    ref[0] = 0xf26ae0, ref[1] = handle, ref[4] = (U)(uintptr_t)ref;
    U *const head = *(U **)(uintptr_t)(handle + 0x20);
    ref[2] = head[0], ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)&ref[2], ref[3] = (U)(uintptr_t)head, head[0] = (U)(uintptr_t)&ref[2];
}
static void pondered_let_go(U at, U *ref) {
    dev_note(at, ref[0]), dev_note(at, ref[1]), dev_note(at, ref[4] == (U)(uintptr_t)ref);
    ((U *)(uintptr_t)ref[3])[0] = ref[2], ((U *)(uintptr_t)ref[2])[1] = ref[3];
}
static void __fastcall pondered_there(U **at) { dev_note(0x49b9f0, (*at)[2]); }
static U __fastcall pondered_group(U who) { return dev_note(0x758b10, who), dev_next() % 5 ? ic_p(0x12500) : 0; }
static U __thiscall pondered_member(U group, U which) { return h6_note<0x773710>(group, which), dev_next() % 6 ? ic_p(AU_A + dev_next() % 2 * 0x200 + 0x40 + dev_next() % 4 * 0x10) : 0; }
static U __fastcall pondered_design(U ride) { return dev_note(0xa7c440, ride), dev_next() % 4 ? ic_p(0x12540) : 0; }
static U __fastcall pondered_design_name(U design) { return dev_note(0xa89bf0, design), *arena<U>(0x12580) = wordy_any(), ic_p(0x12580); }
static void pondered_thought(Rng &r) {
    static const char *const SAID[] = {"%NAME% again", "x %RANDOMGROUPMEMBERNAME% on %NAME%", "Fine"};
    wordy_fresh(r), pondered_objects(r, {0x12f0020, 0x13cde74, 0x130654c}), pondered_handles(r);
    spelt_words(0x12100, SAID[r.range(0, 2)]), spelt_words(0x12140, SAID[r.range(0, 2)]);
    const bool uncounted = r.range(0, 60) == 0;
    for (U k = 0; k < 0x100; k++) rpv_global(0x12f46e8 + k * 4) = uncounted && !k ? 0 : (U)r.range(1, 9);
    U *const a = arena<U>(0x60);
    a[0] = 0, a[1] = r.range(0, 3) ? (U)(r.range(0, 4) ? r.range(1, 0xff) : uncounted) : (U)(r.range(0, 1) ? r.range(-3, -1) : r.range(0x100, 0x102)), a[2] = r.next(), a[3] = pondered_handle(r), a[4] = pondered_handle(r), arena<float>(0x60)[5] = (float)r.range(-9000, 9000) / 7;
    *arena<U>(0x12548) = (U)r.range(1, 3);
}
static U pondered_thinks(void *fn) {
    return h6_at((void *)(uintptr_t)call_in_place_fast((uintptr_t)fn, ic_p(0x60), arena<U>(0x60)[1], 0x30, [](uint8_t *area, void *) {
        const U *const a = arena<U>(0x60);
        U *const to = (U *)area;
        to[0] = a[2], pondered_refer(to + 1, a[3]), pondered_refer(to + 6, a[4]), to[11] = a[5];
    }, nullptr));
}
static U *__fastcall pondered_told(U *to, U thought, U way, PonderedRef about, PonderedRef who, U when) {
    U *const one = (U *)(&way + 1), *const other = one + 5;
    return (void)about, (void)who, dev_note(0x49bd10, thought), dev_note(0x49bd10, way), dev_note(0x49bd10, when), pondered_let_go(0x49bd10, one), pondered_let_go(0x49bd10, other), *to = wordy_any(), to;
}
static U __thiscall pondered_shown(U list, U **said, PonderedRef who, U *day) {
    return h6_note<0x666ae0>(list), nb_note(0x666ae0, *said), pondered_let_go(0x666ae0, (U *)(&said + 1)), (void)who, nb_note(0x666ae0, day), --day[0], dev_next();
}
static U __thiscall pondered_plain(U list, U **said, U face, U *day) { return h6_note<0x666870>(list, face), nb_note(0x666870, *said), nb_note(0x666870, day), --day[0], dev_next(); }
static U __fastcall pondered_sort(U thought) { return dev_note(0x49b050, thought), dev_next() % 3; }
static void pondered_list(Rng &r) {
    wordy_fresh(r), pondered_objects(r, {0x1309020, 0x12f4c64}), pondered_handles(r);
    ic_self(0x24) = r.next(), ic_self(0x2c) = pondered_handle(r), rpv_global(0x1302fac) = r.next(), rpv_global(0x1301dd8) = r.next(), rpv_global(0x12fd810) = r.next(), rpv_global(0x1106c54) = (U)r.range(0, 1);
    arena<U>(0x60)[0] = ic_p(AU_D), arena<U>(0x60)[1] = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) {
        U *const one = arena<U>(AU_D + k * 0x34);
        one[0] = r.range(0, 4) ? r.next() | 1 : 0, one[1] = r.next(), arena<float>(AU_D + k * 0x34)[2] = (float)r.range(0, 900) / 7;
        one[4] = pondered_handle(r), one[9] = pondered_handle(r);
    }
}
// files
static void __thiscall pondered_rows(U *rows, U many) {
    dev_note(0x420c10, many);
    for (U k = rows[1]; k < many; k++) *arena<U>(PONDERED_ROWS + k * 0x2c) = wordy_any();
    rows[1] = many;
}
static void __thiscall pondered_window(U self, U scope, U **name) { h6_note<0x6af7e0>(self, scope), nb_note(0x6af7e0, *name); }
static void pondered_files(Rng &r) {
    wordy_fresh(r);
    rpq_table(AU_A, WORDY_TABLES, {{4, (void *)re_more}, AUV(8, 700102a, AuAny, AuW), AUV(0x10, 700102b, AuYes, AuW)});
    ic_self(0x15c) = ic_p(AU_B), *arena<U>(AU_B + 0x114) = wordy_any(), ic_self(0x19c) = r.range(0, 5) ? wordy_any() : *arena<U>(AU_B + 0x114), ic_self(0x118) = ic_p(PONDERED_ROWS), ic_self(0x11c) = (U)r.range(0, 3);
    if (ic_self(0x19c) == *arena<U>(AU_B + 0x114)) ++*(U *)(uintptr_t)ic_self(0x19c);
    rpv_global(0x1103b34) = ic_p(AU_C), *arena<U>(AU_C + 8) = r.range(0, 2) ? ic_p(0x12600) : 0;
    for (U k = 0; k < 5; k++) arena<char>(0x12600)[k] = "Rows"[k];
    for (U k = 0; k < 24; k++) {
        const U row = PONDERED_ROWS + k * 0x2c;
        for (U at = 0; at < 0x2c; at += 4) *arena<U>(row + at) = at >= 0x10 && at < 0x20 ? 0x3f800000u + (r.next() & 0xfffff) : r.next() & 0x1010101;
        *arena<U>(row) = k < ic_self(0x11c) ? wordy_any() : 0;
    }
}
#else
    {
        const RprStubs refs = {{0x4040f0, (void *)&style_ref<0x4040f0>}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, AU(8055c0, AuAny, AuW, AuW), {0x805700, (void *)nt_handle}};
        const auto named = [&](RprStubs more) {
            for (const auto &s : refs) more.push_back(s);
            return wordy_texts(more);
        };
        std::vector<U> ways = {0x12f0020, 0x13cde74, 0x130654c};
        for (U k = 0; k < 0x100; k++) ways.push_back(0x12f46e8 + k * 4);
        au_tests({
            {0xb37860, pondered_state, [](void *fn) { return h6_at(((void *(__thiscall *)(void *, void *))fn)(AU_SELF, arena<U>(0x60))); }, wordy_texts({{0x4040f0, (void *)pondered_ref}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}}), {0x13d0058}, 5000},
            {0x49bd10, pondered_thought, pondered_thinks,
             named({{0xddcdb5, (void *)rf_print}, {0x49b9f0, (void *)pondered_there}, AU(49b3c0, AuYes, AuW), {0xa7c440, (void *)pondered_design}, {0xa89bf0, (void *)pondered_design_name}, {0x758b10, (void *)pondered_group}, AUC(475220, AuAny), AU(475170, AuAny, AuW), AUC(4751e0, AuAny),
                    {0x773710, (void *)pondered_member}, {0x7c8700, (void *)&wordy_in<0x7c8700>}}), ways, 6000},
            {0x668de0, pondered_list, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<U>(0x60)), 0u; },
             named({AU(49b930, AuAny, AuW), AU(665e90, AuAny, AuW), {0x49b050, (void *)pondered_sort}, {0x49bd10, (void *)pondered_told}, AUC(444090, AuAny), {0x444f10, (void *)rtr_date}, {0x666ae0, (void *)pondered_shown}, {0x666870, (void *)pondered_plain}}),
             {0x1309020, 0x12f4c64, 0x1302fac, 0x1301dd8, 0x12fd810, 0x1106c54}, 5000},
            {0x4214f0, pondered_files, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             named({AU(420da0, AuAny, AuW), {0xbe5570, (void *)wordy_search}, {0xbe47b0, (void *)re_look_gone}, {0x4042d0, (void *)re_file_name}, {0x420c10, (void *)pondered_rows}, AU(41d080, AuYes, AuW, AuX), {0x6af7e0, (void *)pondered_window}, {0x6b1640, (void *)laid_put}}), {0x1103b34}, 4000},
        });
    }
#endif
