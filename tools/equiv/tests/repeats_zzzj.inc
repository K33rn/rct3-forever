// Badges, styles, colours, cars, parks and folders by their names (forever/src/rewrite/repeats_zzzj.cpp).
#if EQUIV_PART == 1
static U __thiscall badge_grows(U *list, U many) { return h6_note<0x9bc0c0>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static U *__thiscall badge_picture(U *ref, U **name, U table, U one) { return re_note_bytes(0x41cab0, *name), dev_note(table, one), ref[0] = dev_next(), ref[2] = ic_p(AU_B), ref; }
template <U AT> static float *__thiscall badge_pair(U self, float *to) { return dev_note(AT, self), to[0] = rpx_float(), to[1] = rpx_float(), to; }
static void __thiscall badge_scaled(U self, float *to, const float *from) { dev_note(0xa455d0, self), dev_note(0xa455d1, from[0]), dev_note(0xa455d2, from[1]), to[0] = rpx_float(), to[1] = rpx_float(); }
static float *__fastcall badge_rounded(float *to, const float *from, float by) { return dev_note(0x617290, from[0]), dev_note(0x617291, from[1]), dev_note(0x617292, by), to[0] = rpx_float(), to[1] = rpx_float(), to; }
static U *__thiscall badge_made(U *self, U a, U b, U picture, U c) { return h6_note<0x69a4d0>((U)(uintptr_t)self, a, b, picture, c), self[0x94 / 4] = dev_next(), self; }
static void __fastcall badge_packs(U all) { dev_note(0x80a7f0, all), *(uint8_t *)0x130ac24 = 1; }
static void badge_scene(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Installed");
    ic_self(0xe4) = ic_p(AU_A), rpv_global(0x1342900) = ic_p(AU_D), *arena<U>(AU_B + 0xc) = ic_p(AU_C), au_floats(r, AU_C + 8, AU_C + 0x10, 200);
    rpv_global(0x130ac24) = (r.next() & ~0xffu) | (U)(r.range(0, 2) != 0), rpv_global(0x130ac28) = r.next();
}
// a style
template <U AT> static U *__thiscall style_ref(U *ref, const char *name, const U *table, U one) {
    return ra_letters(AT, name), table == (const U *)0x1303cfc || table == (const U *)0x1106d50 ? dev_note(AT, (U)(uintptr_t)table) : dev_note(AT, table[0]), dev_note(AT, one), ref[0] = dev_next(), ref[2] = spelt_maybe(0x12100), ref;
}
static void __thiscall style_file(void *self, U *to, U **name) { h6_note<0x496610>((U)(uintptr_t)self), re_note_bytes(0x496610, *name), to[0] = dev_next(), to[12] = dev_next(); }
static U *__thiscall style_under(U *to, U **of, U listener, U id) { return nb_note(0x6a39d0, *of), dev_note(listener, id), *to = wordy_any(), to; }
static U __thiscall style_button(U self, U none, U **name, U scope, U flags) { return h6_note<0x6a2620>(self, none, scope, flags), nb_note(0x6a2620, *name), dev_next() % 4 ? self : dev_next(); }
static U __thiscall style_pictured(U self, const U *ref, U none) { return h6_note<0x67b4b0>(self, ref[0], none), dev_next(); }
static U *__fastcall style_no_letters(U how) { return dev_note(0xbd0520, how & 0xff), re_text("", true); }
static void style_scene(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Castle");
    *arena<U>(AU_A) = wordy_any(), rpq_table(AU_B, WORDY_TABLES, {AUV(4, 7001018, AuAny, AuW)});
    rpv_global(0x1310ee4) = ic_p(AU_C), rpv_global(0x13038dc) = r.next(), *arena<U>(AU_C + 4) = r.next();
}
static U __thiscall style_compared(const uint8_t *self, U **one, U **other) { return dev_note(0xcd5640, self[0]), nb_note(0xcd5640, *one), nb_note(0xcd5640, *other), dev_next() % 9; }
static U *__thiscall style_number(U *ref, const char *name, const U *table, U one) { return ra_letters(0x5a3510, name), dev_note(table[0], one), ref[0] = dev_next(), ref[2] = dev_next() % 6, ref; }
static U *__thiscall style_part(U *ref, const char *name, const U *table, U one) {
    float *const to = arena<float>(0x12300);
    return ra_letters(0x5a36f0, name), dev_note(table[0], one), ref[0] = dev_next(), to[0] = 0, ((float *)ref)[2] = (float)(dev_next() % 1001) / 1000, ref;
}
static void __thiscall style_grows(U *list, U many) { dev_note(0x882e10, many), list[1] = many; }
static void __thiscall style_names_grow(U *list, U many) { dev_note(0x460f20, many), list[1] = many; }
static void __thiscall style_kept(U *to, const U *ref) { dev_note(0xbd14e0, (U)(uintptr_t)to), dev_note(0xbd14e0, ref[0]), to[0] = ref[0]; }
static void style_rows(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Castle");
    ic_self(0x10) = ic_p(0x12400), ic_self(0x14) = (U)r.range(0, 5), *arena<U>(AU_A) = wordy_any();
    for (U k = 0; k < 6; k++) {
        U *const row = arena<U>(0x12400 + k * 0x4c);
        row[0] = wordy_any(), row[1] = wordy_any(), row[2] = ic_p(AU_B + k * 0x10), row[3] = (U)r.range(0, 3);
        for (U n = 0; n < 4; n++) *arena<U>(AU_B + k * 0x10 + n * 4) = wordy_any();
    }
}
// colours
static void __fastcall hue_marks(U *to) { dev_note(0x581220, 1), to[0] = dev_next(), to[1] = dev_next() % 2 ? dev_next() | 1 : 0, to[2] = 4; }
static U __thiscall hue_taken(U self, U *to) { return h6_note<0x5bf340>(self, to[0], to[1], to[2]), to[0] = dev_next(), dev_next(); }
static U __thiscall hue_put(U self, const U *from) { return h6_note<0x580140>(self, from[0], from[1]), dev_next(); }
static U __thiscall hue_chosen(U self, const U *from) { return h6_note<0x6a8380>(self, (U)(uintptr_t)from, from[0]), dev_next(); }
static U __fastcall hue_first(U self) { return dev_note(0x5d5030, self), dev_next() % 5 ? ic_p(AU_A) : 0; }
static U __fastcall hue_second(U self) { return dev_note(0x5d4fd0, self), dev_next() % 5 ? ic_p(AU_A) : 0; }
static void hue_scene(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Colour");
    ic_self(0x144) = (U)r.range(1, 6), ic_self(0x660) = r.range(0, 5) ? ic_p(AU_A) : 0, ic_self(0x668) = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0x7ec) = r.range(0, 1) ? r.next() | 1 : 0;
    rpq_table(AU_A + 0x40, WORDY_TABLES, {{0x94, (void *)rsr_class}});
    *arena<U>(AU_A + 0x40 + 0x18) = r.next();
}
// choices
static U __thiscall choice_taken(U self, U kind, U which) { return h6_note<0x9dac40>(self, kind, which), spelt_yes(); }
static U __thiscall choice_rows(U *list, U many) { return dev_note(0x6a0b20, many), dev_next(); }
static U __thiscall choice_said(U self, U **text) { return h6_note<0x9dca50>(self), nb_note(0x9dca50, *text), dev_next(); }
static void choice_scene(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Choose");
    ic_self(0xf0) = ic_p(AU_A), *arena<U>(AU_A + 0x104 + 0x1c8) = ic_p(AU_B), arena<U>(0x60)[0] = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) *arena<U>(AU_B + k * 4) = wordy_any();
}
// cars
static U __fastcall carry_name(U self) { static const char *const NAMES[] = {"CARRIAGE_Own", "Custom", "Track123Own", ""}; return dev_note(0x4c0850, self), *arena<U>(0x12300) = wordy_text(re_one_of(NAMES)), ic_p(0x12300); }
static U *__thiscall carry_ref(U self, U *ref, U **name) { return h6_note<0x5ab230>(self), nb_note(0x5ab230, *name), ref[0] = dev_next(), ref[1] = dev_next(), ref[2] = dev_next(), ref; }
static void __thiscall carry_kept(U *to, const U *ref) { dev_note(0xbd14e0, ref[0]), to[0] = ref[0], to[2] = ic_p(AU_C); }
static void carry_scene(Rng &r) {
    static const char *const CARS[] = {"Coaster1", "None", "x"};
    wordy_fresh(r);
    ic_self(0x6f4) = ic_p(AU_A), *arena<U>(AU_A + 8) = (U)(r.range(0, 5) != 0), *arena<U>(AU_A + 0xc) = ic_p(AU_B), arena<U>(0x60)[0] = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) {
        const char *const name = r.range(0, 3) ? CARS[r.range(0, 2)] : (const char *)0xf2e2cc;
        U n = 0;
        do arena<char>(0x12100 + k * 0x20)[n] = name[n];
        while (name[n++]);
        *arena<U>(AU_B + k * 4) = r.range(0, 5) ? ic_p(0x12100 + k * 0x20) : 0;
    }
    ic_self(0x3d8) = (U)r.range(-2, 12), rpv_global(0x1103b9c) = (U)r.range(0, 1), ic_self(0xe4) = r.next(), ic_self(0x700) = ic_p(AU_C);
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + 0x20 + k * 4) = (U)r.range(0, 10);
}
static U __fastcall carry_start(U self) {   // (the start the game looks for before its own name)
    if (dev_next() % 2) return carry_name(self);
    char name[32];
    U n = 0;
    for (const char *from = (const char *)0xf3ec34; from[n]; n++) name[n] = from[n];
    name[n] = 'B', name[n + 1] = 0;
    return dev_note(0x4c0850, self), *arena<U>(0x12300) = wordy_text(name), ic_p(0x12300);
}
// a park
static U *__thiscall parked_path(void *self, U *to, U number) {
    static const char *const PATHS[] = {"C:\\Parks\\My Park.dat", "Park.dat", "\\.dat", "C:\\a\\b.dat", ".da"};
    return h6_note<0xae1100>((U)(uintptr_t)self, number), *to = wordy_text(re_one_of(PATHS)), dev_next() & 1 ? ++*(U *)(uintptr_t)*to : 0, to;
}
static U *__thiscall parked_design(U *to, U *text) {
    static const char *const DESIGNS[] = {"", "Design", ""};
    return nb_note(0x401c30, text), --text[0], *to = wordy_text(re_one_of(DESIGNS)), to;
}
static void parked_part(Rng &r, U holder, U global) {   // (the handle, its object with a class of four)
    *arena<U>(holder) = ic_p(AU_A), rpq_table(AU_A, WORDY_TABLES, {{4, (void *)rsr_class}});
    *arena<U>(AU_A + 0x18) = ic_p(AU_C), *arena<U>(AU_A + 0x1c) = (U)r.range(2, 4), rpv_global(global) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<U>(AU_C + k * 4) = r.range(0, 4) ? ic_p(AU_D + k * 0x20) : 0, *arena<U>(AU_D + k * 0x20 + 0x10) = (U)k * 8;
}
static void parked_scene(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Unnamed");
    ic_self(0xfc) = ic_p(AU_B), parked_part(r, AU_B + 0xc, 0x13ce570), ic_self(0x110) = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0x140) = wordy_any();
    rpv_global(0x13ce548) = ic_p(AU_B + 0x40), *arena<U>(AU_B + 0x44) = (U)r.range(0, 9), arena<U>(0x60)[0] = (U)r.range(0, 8);
}
static U *__thiscall parked_name(U self, U *to) {
    static const char *const NAMES[] = {"Own", ""};
    char name[64];
    U n = 0;
    for (const char *from = dev_next() & 1 ? (const char *)0xf3124c : NAMES[dev_next() & 1]; (name[n] = from[n]); n++) {}
    return dev_note(0x4b5040, self), *to = wordy_text(name), to;
}
static void parked_folder(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Car"), spelt_words(0x12140, "Track"), spelt_words(0x12180, "Peep");
    ic_self(0x3c) = ic_p(AU_B), parked_part(r, AU_B + 0xc, 0x12f5544), ic_self(0x50) = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0x4c) = r.range(0, 4) ? r.next() | 1 : 0;
    ic_self(0x54) = (U)r.range(0, 30), ic_self(0x64) = (U)r.range(0, 30), ic_self(0x22c) = (U)r.range(0, 2), *arena<U>(0x60) = 0;
    rpv_global(0x12fbb84) = ic_p(0x12100), rpv_global(0x12fb858) = ic_p(0x12140), rpv_global(0x1304ed8) = ic_p(0x12180);
}
#else
    {
        const RprStubs refs = {{0x4040f0, (void *)&style_ref<0x4040f0>}, {0x410c90, (void *)spelt_found_by}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0xcd23d0, (void *)&re_number<0xcd23d0>}, {0x6ae070, (void *)h9f_tells}, {0xbd1420, (void *)h10_there}};
        const auto named = [&](RprStubs more) {
            for (const auto &s : refs) more.push_back(s);
            return wordy_texts(more);
        };
        au_tests({
            {0xa4bc80, badge_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             named({AU(a49200, AuAny, AuW), {0x9bc0c0, (void *)badge_grows}, {0x41cab0, (void *)badge_picture}, {0xa452e0, (void *)&badge_pair<0xa452e0>}, {0xa455d0, (void *)badge_scaled}, {0x617290, (void *)badge_rounded},
                    {0x69a4d0, (void *)badge_made}, {0x6b1640, (void *)laid_put}, {0x80a7f0, (void *)badge_packs}}), {0x1342900, 0x130ac24, 0x130ac28}, 3000},
            {0x870c60, style_scene, [](void *fn) { return h6_at(((void *(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<U>(AU_A), arena<U>(AU_B))); },
             named({{0xbd0520, (void *)style_no_letters}, AUC(496040, AuAny), {0x496610, (void *)style_file}, AU(86ef60, AuAny, AuW, AuW, AuW), {0x6a39d0, (void *)style_under}, {0x6a2620, (void *)style_button}, AU(67a8c0, AuAny, AuW, AuW), {0x41cab0, (void *)badge_picture}, {0x67b4b0, (void *)style_pictured},
                    AU(67a8a0, AuAny, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW), AU(67b800, AuAny, AuW, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW)}), {0x1310ee4, 0x13038dc}, 2000},
            {0x883140, style_rows, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<U>(AU_A)); },
             named({AUC(496040, AuAny), {0x496610, (void *)style_file}, {0xcd5640, (void *)style_compared}, {0x5a3510, (void *)style_number}, {0x5a36f0, (void *)style_part}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0x882e10, (void *)style_grows},
                    {0x460f20, (void *)style_names_grow}, {0xbd14e0, (void *)style_kept}, {0x454800, (void *)spelt_table}}), {}, 6000},
            {0x4f3150, hue_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             named({{0x5d5030, (void *)hue_first}, {0x5d4fd0, (void *)hue_second}, {0x6a8380, (void *)hue_chosen}, AU(6a8350, AuAny, AuW, AuW, AuW, AuW), AU(5c0120, AuAny, AuW), {0x581220, (void *)hue_marks}, {0x5bf340, (void *)hue_taken}, {0x580140, (void *)hue_put}, AU(4ef080, AuAny, AuW, AuW)}), {}, 3000},
            {0x9dd050, choice_scene, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; },
             named({{0x41bea0, (void *)&worded_told<0x41bea0>}, {0x9dac40, (void *)choice_taken}, {0x6a0b20, (void *)choice_rows}, AU(6a0040, AuAny, AuW, AuW), {0x9da430, (void *)&sold_costs<0x9da430>}, AU(6a0560, AuAny, AuW), {0x9dca50, (void *)choice_said}, AU(9db4c0, AuAny, AuW)}), {0x134180c}, 2000},
            {0x5b5710, carry_scene, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; },
             named({{0x4c0850, (void *)carry_start}, {0x5ab230, (void *)carry_ref}, {0xbd14e0, (void *)carry_kept}, AU(5b0370, AuAny, AuW), AU(5af800, AuAny, AuW, AuW), AU(5a63b0, AuAny, AuW)}), {0x1103b9c}, 5000},
            {0xae4ac0, parked_scene, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]), 0u; },
             named({AU(ae1090, AuAny, AuW, AuW), AU(ae32f0, AuAny, AuW, AuW), {0xae1100, (void *)parked_path}, {0x401c30, (void *)parked_design}}), {0x13ce548, 0x13ce570}, 3000},
            {0x4b5ce0, parked_folder, [](void *fn) { return h6_at(((void *(__thiscall *)(void *, void *))fn)(AU_SELF, arena<U>(0x60))); },
             named({{0x4b5040, (void *)parked_name}, {0x4c0850, (void *)carry_name}}), {0x12f5544, 0x12fbb84, 0x12fb858, 0x1304ed8}, 5000},
        });
    }
#endif
