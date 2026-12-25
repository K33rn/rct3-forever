// What a thing for sale is called, the content packs, a picture's memory (forever/src/rewrite/repeats_zzze.cpp).
#if EQUIV_PART == 1
template <U AT> static U *__fastcall sold_costs(U *to, U much) { return dev_note(AT, much), *to = wordy_any(), to; }
template <U AT> static U __fastcall sold_words(U ware) { return dev_note(AT, ware), *arena<U>(AT == 0x4a0d30 ? 0x12310 : 0x12314); }
static float __stdcall sold_most(float one, float other) { return dev_note(0x6bc690, one), dev_note(0x6bc690, other), one > other ? one : other; }
static U *__fastcall sold_language(U *to) { static const char *const LANGUAGES[] = {"English", "French", "Korean", "Korean"}; return dev_note(0x453630, 1), *to = wordy_text(re_one_of(LANGUAGES)), to; }
static void sold_scene(Rng &r) {
    wordy_fresh(r);
    static const uint16_t SAID[] = {'T', 'h', 'e', 0};
    for (U k = 0; k < 4; k++) arena<uint16_t>(0x12100)[k] = SAID[k];
    rpv_global(0x12f4b34) = 0;
    rsr_ref(r, IC_SELF + 0x200, 0, 0, AU_D);
    ic_self(-0x28) = ic_p(AU_B), *arena<U>(AU_B + 0xc) = ic_p(AU_A);
    rpq_table(AU_A, WORDY_TABLES, {{4, (void *)rsr_class}});
    *arena<U>(AU_A + 0x18) = ic_p(AU_C), *arena<U>(AU_A + 0x1c) = 1, *arena<U>(AU_C) = ic_p(AU_C + 0x20), *arena<U>(AU_C + 0x30) = 0x20;
    *arena<U>(AU_A + 0x20 + 0xbc) = (U)r.range(0, 6);
    U *const all = arena<U>(AU_D);
    for (U k : {0u, 0x18u, 0x28u, 8u}) all[k / 4] = ic_p(0x12200 + k), *arena<U>(0x12200 + k + 0x3c) = r.range(0, 2) ? (U)r.range(-1, 900) : 0;
    all[0xc4 / 4] = (U)r.range(0, 3), all[0xc8 / 4] = (U)r.range(-3, 60);
    for (U k : {0u, 4u}) *arena<U>(0x12310 + k) = r.range(0, 3) ? ic_p(0x12100) : 0;
    arena<uint8_t>(0x12301)[0] = (uint8_t)r.range(0, 3);
}
// content packs
static U *__thiscall pack_table(U *to) { return dev_note(0xbdbd90, 1), to[0] = dev_next(), to; }
static void __thiscall pack_copied(U *to, const U *table) { dev_note(0xbd9c10, table[0]), to[0] = dev_next(), to[12] = dev_next(); }
static U __thiscall pack_table_of(const U *all, U which) { return dev_note(0xbdbe60, all[0]), dev_note(0xbdbe60, which), ic_p(AU_C); }
static U *__thiscall pack_word(U *ref, const char *name, const U *table, U one) {
    ra_letters(0x4040f0, name), dev_note(0x4040f0, table[0]), dev_note(0x4040f0, one);
    return ref[0] = dev_next(), ref[1] = dev_next(), ref[2] = dev_next() % 5 ? ic_p(0x12100) : 0, ref;
}
static U *__thiscall pack_word_by(U *ref, U **name, U table, U one) { return re_note_bytes(0x410c90, *name), dev_note(table, one), ref[0] = dev_next(), ref[2] = ic_p(0x12100), ref; }
static U __thiscall pack_is_file(U **name) { return re_note_bytes(0xbdac20, *name), (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static U __thiscall pack_folder(void *self, U **folder) {
    h6_note<0x7001008>((U)(uintptr_t)self), re_note_bytes(0x7001008, *folder);
    if (dev_next() % 6 == 0) *(uint8_t *)0x130ac24 = 0;   // (they are looked for once more)
    return dev_next();
}
static void pack_scene(Rng &r) {
    wordy_fresh(r);
    static const uint16_t SAID[] = {'P', 'a', 'c', 'k', 0};
    for (U k = 0; k < 5; k++) arena<uint16_t>(0x12100)[k] = SAID[k];
    for (U k = 1; k < 4; k++) rpv_global(0x130ac28 + k * 4) = wordy_any(), *arena<U>(AU_A + k * 4) = wordy_any();
    rpv_global(0x130ac28) = r.next(), *arena<U>(0x60) = r.range(0, 1);
    rpq_table(AU_B, WORDY_TABLES, {{0x34, (void *)pack_folder}});
}
// a picture
static void ended_scene(Rng &r) {
    wordy_fresh(r);
    const auto maybe = [&](U at) { return r.range(0, 2) ? ic_p(at) : 0; };
    ic_self(0x28) = maybe(AU_A), ic_self(0x2c) = (U)r.range(0, 3), ic_self(0xb8) = maybe(AU_B), ic_self(0x7c) = maybe(AU_C), ic_self(0x4c) = maybe(AU_D), ic_self(0x48) = (U)r.range(0, 3);
    for (U at : {0xb0u, 0xacu, 0x78u, 0x94u, 0x40u, 0x34u}) ic_self(at) = maybe(0x12000 + at);
    for (U at : {0x54u, 0x5cu, 0x6cu, 0x38u}) ic_self(at) = maybe(0x12400 + at), *arena<U>(0x12400 + at - 4) = (U)r.range(0, 9);
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 4) = r.range(0, 4) ? maybe(0x12100 + k * 4) : ~0u, *arena<U>(AU_C + k * 4) = maybe(0x12200 + k * 4);
    for (U k = 0; k < 4; k++) for (U at : {0xcu, 0x10u}) *arena<U>(AU_D + k * 0x14 + at) = maybe(0x12300 + k * 0x14 + at);
    ic_self(0x24) = wordy_any(), ic_self(0x20) = wordy_any();
}
#else
    {
        const auto with_folders = [&](RprStubs more) {
            for (const auto &s : RprStubs{{0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, {0xc03a80, (void *)wordy_folder}}) more.push_back(s);
            return wordy_texts(more);
        };
        au_tests({
            {0x554130, sold_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             wordy_texts({AU(4a1840, AuAt<AU_D>, AuW), AU(4a1800, AuAt<AU_D>, AuW), AU(4a1880, AuAt<AU_D>, AuW), AU(4a18b0, AuAt<AU_D>, AuW), AU(bb5120, AuNo, AuW), AU(bb5180, AuNo, AuW), AU(bb5160, AuAt<0x12300>, AuW), {0x6bc690, (void *)sold_most},
                          {0x4a0d30, (void *)&sold_words<0x4a0d30>}, {0x4a0d50, (void *)&sold_words<0x4a0d50>}, {0x6bef60, (void *)&sold_costs<0x6bef60>}, {0x453630, (void *)sold_language}, {0x4040f0, (void *)rh_word}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                          {0x6ae070, (void *)&worded_told<0x6ae070>}, {0x41bea0, (void *)&worded_told<0x41bea0>}}), {0x12f4b34}, 6000},
            {0x80a7f0, pack_scene, [](void *fn) { return ((void(__fastcall *)(void *))fn)(*arena<U>(0x60) ? (void *)0x130ac28 : arena<void>(AU_A)), 0u; },
             with_folders({{0xddcdb5, (void *)rf_print}, {0xbdac20, (void *)pack_is_file}, {0xbdbd90, (void *)pack_table}, {0xbdadc0, (void *)&h6cv<0xbdadc0>}, {0xbd9c10, (void *)pack_copied}, {0xbd9f00, (void *)rpl_source}, {0xbd9ad0, (void *)rpl_no_source}, {0xbdbe60, (void *)pack_table_of},
                           {0xbd9d20, (void *)rpl_table}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0xbd9fa0, (void *)&h6cv<0xbd9fa0>}, {0x4040f0, (void *)pack_word}, {0x410c90, (void *)pack_word_by}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                           AU(c16d10, AuAt<AU_B>, AuIn<0>), {0xcd23d0, (void *)&re_number<0xcd23d0>}}), {0x130ac24, 0x130ac28, 0x130ac2c, 0x130ac30, 0x130ac34}, 1500},
            {0xc3f060, ended_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             wordy_texts({AU(c51040, AuAny, AuW), AU(c3b3c0, AuAny, AuW, AuW), AU(c3b490, AuAny, AuW), {0xddcf39, (void *)nk_each_gone}, AU(c21040, AuAny, AuW)}), {}, 3000},
        });
    }
#endif
