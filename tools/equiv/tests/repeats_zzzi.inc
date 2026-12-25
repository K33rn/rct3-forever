// Money, seats, names of scenarios and files, the language's folder (forever/src/rewrite/repeats_zzzi.cpp).
#if EQUIV_PART == 1
static U spelt_yes() { return (dev_next() & ~0xffu) | (dev_next() & 1); }
static void spelt_words(U at, const char *words) { U n = 0; do arena<uint16_t>(at)[n] = (uint8_t)words[n]; while (words[n++]); }
static U spelt_maybe(U at) { return dev_next() % 5 ? ic_p(at) : 0; }
static U *__thiscall spelt_found(U *ref, const char *name, U table, U one) { return ra_letters(0x4040f0, name), dev_note(table, one), ref[0] = dev_next(), ref[2] = spelt_maybe(0x12100), ref; }
static U *__thiscall spelt_found_by(U *ref, U **name, U table, U one) { return re_note_bytes(0x410c90, *name), dev_note(table, one), ref[0] = dev_next(), ref[2] = spelt_maybe(0x12100), ref; }
static U __fastcall spelt_table(U) { return dev_note(0x454800, 1), 0x1106d50; }
static void spelt_offer(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Up to %NUMBER% seats");
    ic_self(0xf0) = ic_p(AU_A), ic_self(0x108) = ic_p(AU_B), *arena<U>(AU_B + 0x114) = wordy_any();
    rpq_table(AU_A, WORDY_TABLES, {{4, (void *)rsr_class}, AUV(0x10c, 7001014, AuUpTo<3>, AuW)});
    const bool has = r.range(0, 1);
    *arena<U>(AU_A + 0x18) = ic_p(AU_C), *arena<U>(AU_A + 0x1c) = (U)r.range(1, 4), rpv_global(0x12f5544) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = has || r.range(0, 1) ? ic_p(AU_D + k * 0x20) : 0, *arena<U>(AU_D + k * 0x20 + 0x10) = r.range(0, 5) ? (U)k * 8 : 0 - ic_p(AU_A);
}
static void spelt_scenario(Rng &r) { wordy_fresh(r), spelt_words(0x12100, "A Park"), arena<U>(0x60)[0] = (U)r.range(-2, 12), arena<U>(0x60)[1] = (U)r.range(0, 40), *arena<U>(AU_A) = 0; }
static U __thiscall spelt_is_file(U **name) { return re_note_bytes(0xbe45e0, *name), (dev_next() & ~0xffu) | (dev_next() % 3 != 0); }
static void spelt_free(Rng &r) { wordy_fresh(r), ic_self(0x2f8) = wordy_any(), ic_self(0x194) = wordy_any(), *arena<U>(AU_A) = wordy_any(); }
// a film
static U *__thiscall spelt_file(U *files, U **to) {
    static const char *const FILES[] = {"Film.wmv", "Other.wmv", "Film"};
    return dev_note(0x4042d0, files[0]), *to = re_text(re_one_of(FILES), true), (U *)to;
}
static U *__thiscall spelt_path(void *self, U *to) { return h6_note<0x742dc0>((U)(uintptr_t)self), *to = wordy_text("Film.wmv"), to; }
static void __thiscall spelt_settings(U *self, U **path) { nb_note(0x497150, *path), self[0] = dev_next(); }
static U __thiscall spelt_goes(U *self, U **name) { return dev_note(0x497890, self[0]), nb_note(0x497890, *name), spelt_yes(); }
static U __thiscall spelt_number(U *self, U *to) { if (dev_note(0x497a20, self[0]), dev_note(0x497a20, *to), dev_next() % 3) *to = dev_next() % 3; return spelt_yes(); }
static U __thiscall spelt_line(U *self, U *to) { return dev_note(0x497d60, self[0]), nb_note(0x497d60, (U *)(uintptr_t)*to), --*(U *)(uintptr_t)*to, *to = wordy_any(), dev_next() % 3; }
static void spelt_film(Rng &r) {
    wordy_fresh(r);
    rpq_table(IC_SELF, WORDY_TABLES, {AUV(0, 7001015, AuAny, AuW, AuW)}), rpq_table(AU_A, WORDY_TABLES + 0x100, {{4, (void *)re_more}, AUV(0x10, 7001016, AuNo, AuW)});
    ic_self(0x40) = wordy_any(), ic_self(0x44) = (U)r.range(0, 2), ic_self(0x4c) = ic_p(AU_B), *arena<U>(AU_B + 0xc) = (U)r.range(0, 1);
    rpv_global(0x10ef7ac) = (U)r.range(0, 9), rpv_global(0x13064a4) = ic_p(AU_C);
}
// the language
static const char *spelt_language() { static const char *const NAMES[] = {"English", "French", "GERMAN", "german", "english", ""}; return re_one_of(NAMES); }
static U *__thiscall spelt_language_file(U *files, U **to) {
    static const char *const FILES[] = {"English.common.ovl", "French.common.ovl", "German.common.ovl", "Main.common.ovl"};
    return dev_note(0x4042d0, files[0]), *to = re_text(FILES[arena<U>(AU_B)[0] % 4], true), (U *)to;
}
static U __fastcall spelt_known(U **name) { return nb_note(0x453430, *name), (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static U *__fastcall spelt_system(U *to) { return dev_note(0x453340, 1), *to = wordy_text(spelt_language()), to; }
static U __stdcall spelt_other(U *name) { return nb_note(0x452ed0, name), --name[0], spelt_yes(); }
static U __thiscall spelt_next(U self) { return dev_note(0x7001017, self), arena<U>(AU_B)[0]++, dev_next(); }
static void spelt_looked(Rng &r) {
    wordy_fresh(r);
    rpq_table(AU_A, WORDY_TABLES, {{4, (void *)re_more}, {8, (void *)spelt_next}});
    *arena<U>(AU_B) = (U)r.range(0, 3), rpv_global(0x1106d48) = wordy_text(spelt_language()), rpv_global(0x1106d88) = (r.next() & ~0xffu) | (r.range(0, 5) == 0), rpv_global(0x1106d44) = (r.next() & ~0xffu) | (U)r.range(0, 1);
    rpv_global(0x1106d40) = r.next() & 0xff, rpv_global(0x1106d3c) = r.next();
}
struct SpeltTable { U room[13]; };
static U *__fastcall spelt_library(U *to, U **name, SpeltTable table) { return re_note_bytes(0xbd9f00, *name), dev_note(0xbd9f00, table.room[0]), dev_note(0xbd9f00, table.room[12]), to[0] = dev_next(), dev_next() & 1 ? to : arena<U>(AU_C); }
static void __thiscall spelt_copied(U *to, U from) { dev_note(0xbd9c10, from); for (U k = 0; k < 13; k++) to[k] = dev_next(); }
static U *__fastcall spelt_none(U *to) { return dev_note(0xbd9ad0, 1), to[0] = dev_next(), to; }
static U __thiscall spelt_becomes(U self, const U *from) { return h6_note<0xbd9d20>(self, from[0]), dev_next(); }
static void spelt_pictures(Rng &r) {
    static const U WIDE[] = {0, 640, 641, 800, 801, 1024, 1025, 4000, 0xffffffff};
    wordy_fresh(r), ic_self(4) = WIDE[r.range(0, 8)];
}
static void spelt_numbered(Rng &r) {
    wordy_fresh(r);
    static const char *const FORMS[] = {"# things", "things", "", "one # of #"};
    for (U k = 0; k < 6; k++) spelt_words(0x12100 + k * 0x40, FORMS[r.range(0, 3)]), ic_self(0xc + k * 0x1c) = r.range(0, 6) ? ic_p(0x12100 + k * 0x40) : 0;
    *arena<U>(0x60) = (U)r.range(-2, 8), *arena<U>(AU_A) = 0;
}
template <U AT> static U *__fastcall spelt_part(U *to, U currency) {
    static const char *const PARTS[] = {"", "$", "", " EUR"};
    return dev_note(AT, currency), *to = wordy_text(re_one_of(PARTS)), to;
}
static U *__fastcall spelt_between(U *to) { return dev_note(0x6be5a0, 1), *to = wordy_text(","), to; }
static void __fastcall spelt_with_cents(U *to, U value, U none) { dev_note(0x6be770, value), dev_note(0x6be770, none), *to = wordy_any(); }
static void spelt_money(Rng &r) {
    static const int32_t WORTH[] = {0, 100, -100, 99900, 100000, 123456700, -100000000, INT32_MIN, 2147483600, 150, -1};
    wordy_fresh(r), *arena<U>(0x60) = r.range(0, 2) ? (U)WORTH[r.range(0, 10)] : (U)(r.range(-90000, 9000000) * 100), rpv_global(0x10ed6b8) = (U)r.range(0, 12), *arena<U>(AU_A) = 0;
}
#else
    au_tests({
        {0x57d170, spelt_offer, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; }, wordy_texts({{0x4040f0, (void *)spelt_found}, {0x454800, (void *)spelt_table}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0xcd23d0, (void *)&re_number<0xcd23d0>}}), {0x12f5544}, 3000},
        {0xa51a80, spelt_scenario, [](void *fn) { const U *a = arena<U>(0x60); return h6_at(((void *(__fastcall *)(void *, U, U))fn)(arena<U>(AU_A), a[0], a[1])); },
         wordy_texts({{0xddcdb5, (void *)rf_print}, {0x410c90, (void *)spelt_found_by}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0xcd23d0, (void *)&re_number<0xcd23d0>}}), {}, 2000},
        {0x62b290, spelt_free, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<U>(AU_A)), 0u; }, wordy_texts({{0xddcdb5, (void *)rf_print}, {0xbe45e0, (void *)spelt_is_file}}), {}, 2000},
        {0x744090, spelt_film, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
         wordy_texts({{0x742dc0, (void *)spelt_path}, {0x742360, (void *)&wordy_in<0x742360>}, {0xbe5570, (void *)wordy_search}, {0x4042d0, (void *)spelt_file}, {0x497150, (void *)spelt_settings}, {0x497890, (void *)spelt_goes}, {0x497a20, (void *)spelt_number}, {0x497d60, (void *)spelt_line},
                      {0x496dc0, (void *)&re_struct_gone<0x496dc0>}, AU(741ff0, AuAny, AuW), {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}}), {0x10ef7ac, 0x13064a4}, 6000},
        {0x453630, spelt_looked, [](void *fn) { return h6_at(((void *(__fastcall *)(void *))fn)(arena<U>(AU_C))); },
         wordy_texts({{0xbe5570, (void *)wordy_search}, {0x4042d0, (void *)spelt_language_file}, {0x453430, (void *)spelt_known}, {0x453340, (void *)spelt_system}, {0x452ed0, (void *)spelt_other}, {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}}),
         {0x1106d48, 0x1106d88, 0x1106d44, 0x1106d40, 0x1106d3c}, 6000},
        {0x453b80, spelt_pictures, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
         wordy_texts({AUC(bdadc0, AuAny), {0x453630, (void *)spelt_system}, {0xbdac20, (void *)pack_is_file}, {0xbd9c10, (void *)spelt_copied}, {0xbd9f00, (void *)spelt_library}, AU(bdbe60, AuAny, AuW, AuW), {0xbd9d20, (void *)spelt_becomes}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0xbd9ad0, (void *)spelt_none}, AUC(bd9fa0, AuAny)}), {}, 2000},
        {0x48cbc0, spelt_numbered, [](void *fn) { return h6_at(((void *(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<U>(AU_A), *arena<U>(0x60))); }, wordy_texts({{0xddcdb5, (void *)rf_print}}), {}, 3000},
        {0x6bef60, spelt_money, [](void *fn) { return h6_at(((void *(__fastcall *)(void *, U))fn)(arena<U>(AU_A), *arena<U>(0x60))); },
         wordy_texts({{0x6bd830, (void *)&spelt_part<0x6bd830>}, {0x6bd4c0, (void *)&spelt_part<0x6bd4c0>}, {0x6bdba0, (void *)&spelt_part<0x6bdba0>}, {0x6be5a0, (void *)spelt_between}, {0x6be770, (void *)spelt_with_cents}}), {0x10ed6b8}, 5000},
    });
#endif
