// A file window's button, strokes, stalls, stories and campaigns (forever/src/rewrite/repeats_zzzk.cpp).
#if EQUIV_PART == 1
template <U AT, U WORDS> static U *__thiscall tagged_says(U self, U *to) {
    static const char *const NAMES[] = {"", "Hat", "b", "Balloon", "a"};
    return dev_note(AT, self), *to = dev_next() % 4 == 0 && WORDS ? wordy_text((const char *)WORDS) : wordy_text(re_one_of(NAMES)), to;
}
static void tagged_buttons(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Open");
    const auto on = [&](U at) { *arena<U>(at + 0x94) = r.range(0, 1) ? r.next() | 0x20 : r.next() & ~0x20u; return ic_p(at); };
    ic_self(0x114) = on(AU_A), ic_self(0x118) = on(AU_B), ic_self(0x11c) = on(AU_C), ic_self(0x120) = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0x124) = r.range(0, 2) ? ic_p(AU_D) : 0;
    rpq_table(AU_D, WORDY_TABLES, {{0x108, (void *)&tagged_says<0x7001020, 0>}, {0x10c, (void *)&tagged_says<0x7001021, 0>}, {0x110, (void *)&tagged_says<0x7001022, 0>}}), *arena<U>(0x60) = 0;
}
// strokes
static U __fastcall tagged_person(U self) { return dev_note(0x7001023, self), *arena<U>(0x12300); }
static U *__thiscall tagged_coat(U self, U *to) { static const char *const COATS[] = {"Red:one", "Blue", ":", "A:b:c"}; return dev_note(0x4e63e0, self), *to = wordy_text(re_one_of(COATS)), to; }
static U __thiscall tagged_moves(U *ref, U **name, const U *table, U one) { return re_note_bytes(0x4e6490, *name), dev_note(table[0], one), ref[0] = dev_next(), ref[2] = dev_next(), dev_next(); }
static void tagged_stroke(Rng &r) {
    wordy_fresh(r);
    rpq_table(IC_SELF, WORDY_TABLES + 0x100, {{0x68, (void *)tagged_person}}), rpq_table(AU_B + 0x40, WORDY_TABLES + 0x200, {{0x40, (void *)&tagged_says<0x7001024, 0>}});
    ic_self(0x104) = ic_p(AU_B), parked_part(r, AU_B + 0xc, 0x12f5608), ic_self(0x118) = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0x114) = r.range(0, 4) ? r.next() | 1 : 0;
    *arena<U>(0x12300) = r.range(0, 8) ? ic_p(AU_B + 0x40) : 0, arena<U>(0x60)[0] = (U)r.range(0, 12), arena<U>(0x60)[1] = (U)r.range(0, 12);
}
// stalls
static U __thiscall stalled_all(U self, U *list) { return h6_note<0x4a1950>(self, (U)(uintptr_t)list), list[(0x16c - 0xf4) / 4] = dev_next() % 5, dev_next(); }
static U __thiscall stalled_compared(U, U **one, U **other) { return nb_note(0xcd5640, *one), nb_note(0xcd5640, *other), dev_next() % 3 - 1; }
static U __fastcall stalled_kind(U self) { return dev_note(0x4a0d30, self), dev_next() % 3 ? ic_p(0x12100) : 0; }
static U __fastcall stalled_goods(U self) { return dev_note(0x4a1880, self), dev_next() % 3 ? dev_next() | 1 : dev_next() % 2 ? ic_p(AU_D) : 0; }
static void stalled_scene(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Kind");
    ic_self(0x174) = r.range(0, 9) ? ic_p(AU_A) : 0, ic_self(0x11c) = ic_p(AU_C), *arena<U>(AU_C + 0x1cc) = r.range(0, 5) ? ic_p(AU_D) : 0, *arena<U>(AU_D + 4) = (U)r.range(0, 2);
    ic_self(0x164) = ic_p(AU_B), rpv_global(0x12f4b1c) = r.next(), *arena<U>(AU_A + 0x104 + 0x1c8) = ic_p(0x12200);
    for (U k = 0; k < 6; k++) *arena<U>(0x12200 + k * 4) = wordy_any(), *arena<U>(AU_B + k * 4) = ic_p(0x12300 + k * 0x60), rpq_table(0x12340 + k * 0x60, WORDY_TABLES, {{8, (void *)&tagged_says<0x7001025, 0xf65930>}});
}
static float *__thiscall stalled_button(U *self, U none, U **name, U id, U flags) {
    h6_note<0x67be80>((U)(uintptr_t)self, none, id, flags), nb_note(0x67be80, *name);
    self[0x7c / 4] = 0x43000000 + (dev_next() & 0xfffff), self[0x80 / 4] = 0xc2000000 + (dev_next() & 0xfffff);
    return (float *)self;
}
static void stalled_wares(Rng &r) {
    wordy_fresh(r), spelt_words(0x12100, "Hat"), spelt_words(0x12140, "%ITEM% here");
    ic_self(0x11c) = ic_p(AU_C), *arena<U>(AU_C + 0x1cc) = ic_p(AU_D), *arena<U>(AU_D + 4) = (U)r.range(0, 4), *arena<U>(AU_D + 8) = ic_p(AU_D + 0x40);
    rpv_global(0x13428a4) = r.next();
    for (U k = 0; k < 4; k++) {
        U *const ware = arena<U>(AU_A + k * 0x80);
        *arena<U>(AU_D + 0x40 + k * 8) = (U)(uintptr_t)ware, ware[3] = r.range(0, 4) ? ic_p(0x12100) : 0, ware[5] = r.range(0, 1) ? r.next() | 1 : 0;
        const U model = 0x12200 + (U)r.range(0, 1) * 0x100;
        ware[0x6c / 4] = ic_p(model), *arena<U>(model + 0xb4) = wordy_any();
    }
    for (U model : {0x12200u, 0x12300u}) {   // (the ring starts with itself; some that were shown before are in it)
        const U first = model + 0xd0;
        *arena<U>(model + 0x98) = ic_p(first), arena<U>(first)[0] = arena<U>(first)[1] = ic_p(first);
    }
    const int before = r.range(0, 3);
    ic_self(0x138) = before || r.range(0, 1) ? ic_p(AU_B) : 0, ic_self(0x13c) = (U)before;
    for (U k = 0; k < (U)before; k++) {
        const U first = 0x12200 + (U)r.range(0, 1) * 0x100 + 0xd0, link = AU_B + 0x40 + k * 0x10;
        U *const it = arena<U>(link), *const head = arena<U>(first);
        it[0] = ic_p(first), it[1] = head[1], *(U *)(uintptr_t)head[1] = ic_p(link), head[1] = ic_p(link), it[2] = r.next();
        arena<U>(AU_B)[k * 2] = r.range(0, 3) ? ic_p(AU_B + 0x100 + k * 0x10) : 0, arena<U>(AU_B)[k * 2 + 1] = ic_p(link);
        rpq_table(AU_B + 0x100 + k * 0x10, WORDY_TABLES, {AUV(0, 7001026, AuAny, AuW, AuW)});
    }
}
// a story
static void storied_scene(Rng &r) {
    static const char *const STORIES[] = {"#ME# built it", "None", "", "By #ME# and #ME#"};
    wordy_fresh(r), spelt_words(0x12100, "Sandbox");
    ic_self(0x1d8) = wordy_text(re_one_of(STORIES)), ic_self(0x1dc) = r.range(0, 1) ? wordy_text((const char *)0xf66e78) : wordy_any(), rpv_global(0x134292c) = (U)r.range(0, 2) / 2, *arena<U>(0x60) = 0;
}
// a campaign
static U *__fastcall storied_path(U *to, U player, U *name) { return dev_note(0xa52b40, player), nb_note(0xa52b40, name), --name[0], *to = wordy_any(), to; }
static U *__thiscall storied_made(U *self, U none, U player, U *name) { return h6_note<0xa54ba0>((U)(uintptr_t)self, none, player), nb_note(0xa54ba0, name), --name[0], self[0] = ic_p(WORDY_TABLES), self[6] = wordy_any(), self; }
static void storied_new(Rng &r) { wordy_fresh(r), spelt_words(0x12100, "Player"), rpq_table(AU_A, WORDY_TABLES, {AUV(0, 7001027, AuAny, AuW, AuW)}), *arena<U>(0x60) = 0; }
#else
    {
        const RprStubs refs = {{0x4040f0, (void *)&style_ref<0x4040f0>}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0x6ae070, (void *)h9f_tells}, {0xbd1420, (void *)h10_there}};
        const auto named = [&](RprStubs more) {
            for (const auto &s : refs) more.push_back(s);
            return wordy_texts(more);
        };
        au_tests({
            {0x6884c0, tagged_buttons, [](void *fn) { return h6_at(((void *(__thiscall *)(void *, void *))fn)(AU_SELF, arena<U>(0x60))); }, named({}), {}, 5000},
            {0x4e9e50, tagged_stroke, [](void *fn) { return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]) & 0xff; },
             named({AUC(496040, AuAny), {0x496610, (void *)style_file}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0x4e63e0, (void *)tagged_coat}, {0x4e6490, (void *)tagged_moves}, {0xddcdb5, (void *)rf_print}}), {0x12f5608}, 5000},
            {0xa37610, stalled_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             named({{0x4a1950, (void *)stalled_all}, {0xcd5640, (void *)stalled_compared}, {0x6a0b20, (void *)choice_rows}, AU(6a0560, AuAny, AuW), {0x4a0d30, (void *)stalled_kind}, {0x4a1880, (void *)stalled_goods}, AU(6a0040, AuAny, AuW, AuW)}), {0x12f4b1c}, 4000},
            {0xa371a0, stalled_wares, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             named({{0x6a39d0, (void *)style_under}, {0x67be80, (void *)stalled_button}, AU(67b3c0, AuAny, AuW, AuW, AuW), AU(67a8a0, AuAny, AuW, AuW), AU(67a7a0, AuAny, AuW, AuB), AU(6b1330, AuAny, AuW, AuW, AuW), {0x6afaf0, (void *)laid_resized}}), {0x13428a4}, 4000},
            {0x707230, storied_scene, [](void *fn) { return h6_at(((void *(__thiscall *)(void *, void *))fn)(AU_SELF, arena<U>(0x60))); }, named({{0xa41540, (void *)spelt_system}}), {0x134292c}, 3000},
            {0xa55460, storied_new, [](void *fn) { return h6_at(((void *(__fastcall *)(void *, void *))fn)(arena<U>(0x60), arena<U>(AU_B))); },
             named({{0xddcdb5, (void *)rf_print}, {0xa52b40, (void *)storied_path}, {0xbe45e0, (void *)spelt_is_file}, {0xa54ba0, (void *)storied_made}, AU(a55200, AuAny, AuW)}), {}, 2000},
        });
    }
#endif
