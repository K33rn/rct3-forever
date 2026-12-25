// More texts put together (forever/src/rewrite/repeats_zzzd.cpp).
#if EQUIV_PART == 1
static U __cdecl worded_first() { return dev_note(0x4533c0, 1), (dev_next() & ~0xffu) | (dev_next() & 1); }
template <U AT> static U *__fastcall worded_day(U *to, U day) { return dev_note(AT, day), *to = wordy_any(), to; }
template <U AT> static U *__fastcall worded_time(U *to, U how, U moment) { return dev_note(AT, AT == 0x444780 ? how & 0xff : how), dev_note(AT, moment), *to = wordy_any(), to; }
static U *__fastcall worded_date(U *to, U what, U first, U last) { return dev_note(0x444100, what), dev_note(first, last), *to = wordy_any(), to; }
template <U AT> static U __thiscall worded_told(void *self, U **text) { return h6_note<AT>((U)(uintptr_t)self), nb_note(AT, *text), dev_next(); }
static float __thiscall worded_worth(U *self) {
    h6_note<0x7001005>((U)(uintptr_t)self);
    if (dev_next() % 5 == 0) ic_self(0xe8) = 0;
    return rpx_float();
}
static void worded_ware_scene(Rng &r) {
    wordy_fresh(r);
    ic_self(0xe8) = r.range(0, 9) ? ic_p(AU_A) : 0;
    if (r.range(0, 1)) ic_self(0xf0) = *arena<U>(AU_A + 0xf0);
    rpq_table(IC_SELF, WORDY_TABLES, {{0x30, (void *)&wordy_in<0x7001001>}, AUV(0xe4, 7001002, AuAny, AuW)});
    rpq_table(AU_A, WORDY_TABLES + 0x200, {{0x100, (void *)&wordy_in<0x7001003>}, AUV(0x104, 7001004, AuAny, AuW), {0xf4, (void *)worded_worth}});
}
static void worded_path_scene(Rng &r) {
    wordy_fresh(r);
    static const char *const PATHS[] = {"C:\\A\\B\\..\\D\\", "C:\\x\\..\\..\\y", "Own\\..\\D\\E", "A", "C:\\", "In\\More\\..\\..\\Out\\z.txt", "D:\\Long\\Way\\", ""};
    *arena<U>(0x60) = wordy_text(PATHS[r.range(0, 7)]), *arena<U>(0x64) = wordy_any();
    if (r.range(0, 4) == 0) arena<uint16_t>(*arena<U>(0x60) - ic_p(0) + 0x10)[5] = 0;   // (one that ends early)
    *(U *)(uintptr_t)*arena<U>(0x64) = 1;
}
static U worded_found(U *ref) { return ref[0] = dev_next(), ref[1] = dev_next(), ref[2] = dev_next() % 5 ? ic_p(0x12100) : 0, dev_next(); }
static U *__thiscall worded_look(U *ref, const char *name, U table, U one) {
    if ((U)(uintptr_t)name == ~0u) return dev_note(0x4040f0, ~0u), worded_found(ref), ref[1] |= 1, ref;
    return ra_letters(0x4040f0, name), dev_note(table, one), worded_found(ref), ref;
}
static U *__thiscall worded_look_by(U *ref, U **name, U table, U one) { return re_note_bytes(0x410c90, *name), dev_note(table, one), worded_found(ref), ref; }
static U __thiscall worded_kept(U *ref, const U *other) { dev_note(0xbd14e0, ref[0]), dev_note(0xbd14e0, other[0]); for (int k = 0; k < 3; k++) ref[k] = other[k]; return dev_next(); }
static void worded_name_scene(Rng &r) {
    wordy_fresh(r);
    static const char NAME[] = "Rocket", KIND[] = "Coaster";
    for (U k = 0; k < sizeof NAME; k++) arena<char>(0x12200)[k] = NAME[k];
    for (U k = 0; k < sizeof KIND; k++) arena<char>(0x12240)[k] = KIND[k];
    static const uint16_t SAID[] = {'T', 'h', 'e', 0};
    for (U k = 0; k < 4; k++) arena<uint16_t>(0x12100)[k] = SAID[k];
    const int which = r.range(0, 5);
    U *const it = arena<U>(AU_A);
    it[0] = which == 0 ? 0 : which < 4 ? ~0u : ic_p(0x12200), it[0xbc / 4] = which == 1 ? 1 : (U)r.range(0, 1) * 2, it[0xc0 / 4] = which == 2 ? 0 : ic_p(0x12240);
}
static U __fastcall worded_read(U **path, U **kind) { return nb_note(0x803040, *path), re_note_bytes(0x803040, *kind), dev_next() % 7 ? ic_p(AU_A) : 0; }
static void worded_file_scene(Rng &r) {
    wordy_fresh(r);
    static const char *const FILES[] = {"[Best]Big.one.dat", "[]x.dat", "[Mine]My ride", "[open.dat", "Plain.dat", "", ".dat", "[A][B]C.dat", "x"};
    U *const a = arena<U>(AU_B);
    a[0] = wordy_any(), a[1] = wordy_text(FILES[r.range(0, 8)]);
    rpv_global(0x12f5564) = (U)r.range(0, 3);
    rpq_table(AU_A, WORDY_TABLES, {{4, (void *)rsr_class}, AUV(0, 7001006, AuAny, AuW, AuW)}), rpq_table(AU_A + 0x40, WORDY_TABLES + 0x100, {AUV(0, 7001007, AuAny, AuW, AuW)});
    *arena<U>(AU_A + 0x18) = ic_p(AU_C), *arena<U>(AU_A + 0x1c) = 3;
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + k * 4) = r.range(0, 2) ? ic_p(AU_C + 0x20) : 0;
    *arena<U>(AU_C + 0x30) = 0x40, *arena<U>(AU_A + 0x40 + 0x11c) = wordy_any();
}
#else
    {
        const auto with_folders = [&](RprStubs more) { return more.push_back({0x458130, (void *)&re_named<0x458130>}), wordy_texts(more); };
        au_tests({
            {0x444c30, [](Rng &r) { wordy_fresh(r); }, [](void *fn) { const U *a = arena<U>(0x60); return h6_at(((void *(__fastcall *)(void *, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3])); },
             wordy_texts({{0x4533c0, (void *)worded_first}, {0x444100, (void *)worded_date}, {0x442af0, (void *)&worded_day<0x442af0>}}), {}, 1000},
            {0x444f10, [](Rng &r) {
                 wordy_fresh(r), *arena<float>(0x64) = r.range(0, 1) ? r.real(-90000, 900000) : (float)r.range(-3, 300) * 2880, rpv_global(0x1106c54) = r.range(0, 1) ? ic_p(AU_A) : 0;
                 *arena<float>(AU_A + 0x54) = r.range(0, 1) ? r.real(-90000, 90000) : 0;
             }, [](void *fn) { const U *a = arena<U>(0x60); return h6_at(((void *(__fastcall *)(void *, U, U))fn)(arena<void>(0x100), a[0], a[1])); },
             wordy_texts({{0x4533c0, (void *)worded_first}, {0x444780, (void *)&worded_time<0x444780>}, {0x442af0, (void *)&worded_day<0x442af0>}}), {0x1106c54}, 3000},
            {0x9ac3b0, worded_ware_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             wordy_texts({AU(6b1330, AuAny, AuW, AuW, AuW), {0x41bea0, (void *)&worded_told<0x41bea0>}, {0x6be770, (void *)&worded_time<0x6be770>}, {0x6ae070, (void *)&worded_told<0x6ae070>}, AU(9aa0a0, AuAny, AuW)}), {}, 3000},
            {0x45fe30, worded_path_scene, [](void *fn) { ((void(__stdcall *)(void *, void *))fn)(arena<void>(0x60), arena<void>(0x64)), nb_note(0x45fe30, (const U *)(uintptr_t)*arena<U>(0x64)); return 0u; }, with_folders({}), {}, 3000},
            {0x5a7380, worded_name_scene, [](void *fn) { return h6_at(((void *(__fastcall *)(void *, void *))fn)(arena<void>(0x100), arena<void>(AU_A))); },
             wordy_texts({{0x4040f0, (void *)worded_look}, {0x410c90, (void *)worded_look_by}, {0xbd14e0, (void *)worded_kept}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}}), {}, 3000},
            {0x66ddd0, worded_file_scene, [](void *fn) { return ((void(__fastcall *)(void *, void *))fn)(arena<void>(AU_B), arena<void>(AU_B + 4)), 0u; },
             wordy_texts({{0x803040, (void *)worded_read}, AU(be8230, AuMaybe<0x12300>, AuW, AuW, AuW), AU(66c5d0, AuAny, AuW)}), {0x12f5564}, 3000},
        });
    }
#endif
