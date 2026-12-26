// Eleven larger functions: windows made, a file opened by where it is, when an objective counts, a thing loaded from a file, what a train carries, a model's skeleton, keys, coasters kept, ways to a ride, archives read (forever/src/rewrite/repeats_zzzzza.cpp).
#if EQUIV_PART == 1
template <U AT> static U __thiscall dune_based(U self, U maker, U **name) { return h6_note<AT>(self, maker), nb_note(AT, *name), dev_next(); }
template <U AT, U TO> static U __thiscall dune_assigned(U *slot, const U *ref) { return auc_assigned<AT>(slot, ref), slot[5] = ic_p(TO), dev_next(); }
template <U AT, U TO> static U __thiscall dune_grown(U *list, U many) { return dev_note(AT, many), list[0] = ic_p(TO), list[1] = many, dev_next(); }   // (a list's room, the same always)
// a goal in a list
template <U AT> static U __fastcall dune_step(U self) { return dev_note(AT, self), dev_next() % 4 - 1; }
template <U AT> static U __fastcall dune_often(U self) { return dev_note(AT, self), (dev_next() & ~0xffu) | (dev_next() % 8 != 0); }
static void __fastcall dune_packs(U self) { dev_note(0x80a7f0, h6_at((void *)(uintptr_t)self)), *(uint8_t *)(uintptr_t)0x130ac24 = 1, rpv_global(0x130ac28) = dev_next(); }
static U *__thiscall dune_found(U *ref, U **name, U from, U one) { return re_note_bytes(0x41cab0, *name), dev_note(0x41cab0, from), dev_note(0x41cab0, one), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
static void dune_window(Rng &r, U kind) {
    U *const a = arena<U>(0x60);
    strewn_args(r, 4), nt_handles(), rpv_global(kind) = ic_p(AU_A), *arena<U>(AU_A + 8) = r.range(0, 3) ? (U)(uintptr_t)re_one_of(RE_WORDS) : 0, a[0] = r.range(0, 1) ? ic_p(AU_C) : 0, a[1] = r.range(0, 1) ? ic_p(AU_D) : 0, *arena<U>(AU_D) = wordy_any();
}
static void dune_goal(Rng &r) {
    dune_window(r, 0x12f81e4), rpv_global(0x13412b8) = 0, rpv_global(0x12f0020) = 1, broom_kind(0x10e00, (U)r.range(0, 1), (U)r.range(0, 4), 0), arena<U>(0x60)[2] = r.range(0, 5) ? ic_p(AU_B) : 0;
    aspen_class(AU_B, swift_table(0), {{0, (void *)&rowan_named<7002806>}, AUV(0xc, 7002807, AuUpTo<2>, AuW, AuW), {0x18, (void *)&dune_step<7002808>}, {0x1c, (void *)&dune_step<7002809>}});
    apt_byte(r, AU_B + 0x4d, 2), *arena<U>(AU_B + 0x58) = ic_p(0x10900), *arena<U>(0x10904) = ic_p(0x10920), *arena<U>(0x10920) = ic_p(0x10900), rpv_global(0x130ac24) = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x130ac28) = r.next();
    ic_self(0xd8) = ic_p(0x14000), *arena<U>(0x14114) = wordy_any();
}
// a file within another
static U *__thiscall dune_bytes_part(U **text, U *to, U from, U many) {
    static const char *const PARTS[] = {"\\ab", "/x/y", "cdrom0:", "", "abc\\d", "//"};
    return re_note_bytes(0xbd0e90, *text), dev_note(0xbd0e90, from), dev_note(0xbd0e90, many), *to = wordy_text(PARTS[dev_next() % 6], true), to;
}
static U __fastcall dune_opens(U *file, U **name, U how) { return dev_note(0xc539c0, h6_at(file)), re_note_bytes(0xc539c0, *name), dev_note(0xc539c0, how), *file = ic_p(AU_C), dev_next(); }
static void dune_within(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(AU_A), *arena<U>(AU_A + 0x20) = ic_p(AU_B), *arena<U>(AU_B + 0x38) = wordy_text(re_one_of(RE_WORDS), true), ic_self(0x38) = wordy_text(re_one_of(RE_WORDS), true), ic_self(0xe8) = 0, ic_self(4) = (U)r.range(0, 2);
    for (U k = 0; k < 3; k++) rpv_global(0x10f3208 + k * 0xc) = (r.next() & 0xffff0000) | (r.range(0, 4) ? 1 : 0) | (r.range(0, 4) ? 0x300 : 0);
    rpq_table(AU_C, swift_table(0), {AUV(4, 7002810, AuAny, AuW, AuW)}), *arena<U>(AU_C + 0x10) = r.range(0, 3) ? r.next() | 2 : r.next() & ~2u, *arena<U>(AU_C + 0x28) = ic_p(AU_D), rpq_table(AU_D, swift_table(1), {AUV(4, 7002811, AuAny, AuW), AUV(8, 7002812, AuAny, AuW)});
}
// when an objective counts
static U *__thiscall dune_said(U *ref, const char *name, U from, U one) { moss_style(ref, name, from, one); if (!ref[2] && (strstr(name, "Months1") || strstr(name, "Tested"))) ref[2] = re_text("Text")[3]; return ref; }
static U *__fastcall dune_month(U *to, U is_long, U from) { return dev_note(0x444780, is_long & 0xff), dev_note(0x444780, from), *to = wordy_any(), to; }
static void dune_when(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x70), arena<U>(0x60)[1] = r.range(0, 6) ? 0 : r.next(), rpq_table(IC_SELF, swift_table(0), {AUV(0x60, 7002813, AuYes, AuW)}), ic_self(0x60) = (U)(r.range(0, 5) ? r.range(0, 5) : r.range(6, 200));
}
// options
struct DuneRef { U words[7]; };
static U *__thiscall dune_copied(U *to, U from) { dev_note(0xbd1800, from); for (U k = 0; k < 7; k++) to[k] = dev_next(); return to; }
static U __thiscall dune_texts(U self, U which, DuneRef ref) { h6_note<0x48cb60>(self, which); for (U w : ref.words) dev_note(0x48cb60, w); return dev_next(); }
static U __thiscall dune_front(U *self, U kind, U **name, U how) { return h6_note<0x6aae60>((U)(uintptr_t)self, kind, how), nb_note(0x6aae60, *name), (U)(uintptr_t)self; }
static void dune_options(Rng &r) { dune_window(r, 0x134182c), rpv_global(0x1341834) = r.next(), rpv_global(0x10f0e58) = r.next(), rpv_global(0x12f87c4) = r.next(), rpv_global(0x134180c) = r.next(); }
// a thing loaded
static U *__thiscall dune_file(U *file, U **path) { return nb_note(0x809430, *path), file[0] = dev_next(), file[1] = dev_next() % 3, file[4] = dev_next() % 9 + 1, file; }
static U __fastcall dune_header(U *file, U dl, U a, U b, U c) { dev_note(0x801fe0, file[0]); for (U v : {dl & 0xff, a, b, c}) dev_note(0x801fe0, v); return dev_next() % 4; }
static U *__thiscall dune_all(U *all, U *file, U how) { return dev_note(0x801a00, file[0]), dev_note(0x801a00, how), all[0] = dev_next(), all; }
static U *__fastcall dune_names(U *names) { return dev_note(0x807d00, 1), names[0] = dev_next(), names; }
static U __thiscall dune_reads(U *all, U *file, U *things, U *many, U *names) {
    for (U v : {all[0], file[0], things[0], things[1], *many, names[0]}) dev_note(0x803400, v);
    *many = dev_next() % 4, things[0] = *many || dev_next() % 2 ? ic_p(0x16004) : 0, things[1] = *many && dev_next() % 5 ? *many : 0;
    return dev_next();
}
static void dune_loaded(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = wordy_any(), aspen_class(AU_A, swift_table(0), {}), *arena<U>(swift_table(0) + 4) = 0, rpq_table(AU_A, swift_table(0), {AUV(4, 7002814, AuAt<AU_D>, AuW)}), *arena<U>(AU_D + 8) = (U)(uintptr_t)re_one_of(RE_WORDS), apt_byte(r, AU_A + 0x2c, 1);
    for (U k = 0; k < 3; k++) *arena<U>(0x16008 + k * 0x14) = ic_p(0x1c200 + k * 0x10), *arena<U>(0x1c20c + k * 0x10) = k && r.range(0, 3) == 0 ? 0 : ic_p(AU_A);
}
// what cars carry, looked at again
static void dune_carried(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x134288c) = 0;
    const U carried = (U)r.range(0, 4), cars = (U)r.range(0, 4);
    broom_list(IC_SELF + 0x210, 0x10800, carried), ic_self(0x208) = *arena<U>(IC_SELF + 0x210);
    if (carried) *arena<U>(0x10804) = ic_p(IC_SELF + 0x210);
    for (U k = 0; k < 4; k++) {
        const U its = 0x17000 + k * 0x40, car = 0x15000 + k * 0x200, kind = 0x15800 + k * 0x80, stock = 0x16000 + k * 0x100;
        *arena<U>(0x10808 + k * 0x10) = r.range(0, 9) ? ic_p(its) : ic_p(its), swift_ref(r, its, 0x14, r.range(0, 4) ? ic_p(car) : 0, 0, k), quick_link(its - IC_SELF, k);
        *arena<U>(car + 0x9c) = ic_p(kind), apt_byte(r, car + 0x2c, 1), *arena<U>(kind + 0x6c) = ic_p(stock), *arena<U>(stock + 0xb4) = wordy_any(), *arena<U>(AU_T + k * 8) = ic_p(kind);
    }
    ic_self(0x1cc) = ic_p(AU_A), *arena<U>(AU_A + 4) = cars, *arena<U>(AU_A + 8) = ic_p(AU_T), ic_self(0x1c8) = ic_p(AU_B), *arena<U>(AU_B + 4) = r.range(0, 2) ? carried : (U)r.range(-1, 4), *arena<U>(AU_B + 8) = ic_p(AU_C), *arena<U>(AU_C) = ic_p(AU_D), *arena<U>(AU_D + 0x80) = (U)r.range(-1, 2);
    ic_self(0x250) = (U)r.range(0, 1) * 12, ic_self(0x24c) = r.range(0, 2) ? ic_p(0x18010) : 0;
}
static U __thiscall dune_car(U self, U i) { return h6_note<0x591dd0>(self, i), dev_next() % 6 ? ic_p(0x15000 + i % 4 * 0x200) : 0; }
static U __thiscall dune_ending(U **one, U **other) { return nb_note(0xbce970, *one), nb_note(0xbce971, *other), ((const uint16_t *)(uintptr_t)(*other)[3])[1] != 'A' && dev_next() % 2 ? dev_next() | 1 : 0; }   // (one of the three always)
// a skeleton
static U __fastcall dune_parts_many(U model) { return dev_note(0x989080, model), *arena<U>(0x74); }
static U __thiscall dune_part(U model, U i) { return h6_note<0x989090>(model, i), ic_p(0x15000 + i % 5 * 0x40); }
static U __fastcall dune_bone(U part) { return dev_note(0x9888f0, part), dev_next() % 5 ? ic_p(0x16000 + dev_next() % 3 * 0x100) : 0; }
static void dune_model(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x12f7ecc) = 0, rpv_global(0x13ce450) = 1, rpv_global(0x13ce47c) = 2, rpv_global(0x1341344) = 0, broom_kind(0x10e00, (U)r.range(0, 3), 0, 0);
    arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x140f0) = wordy_any(), *arena<U>(0x70) = wordy_any(), *arena<U>(0x74) = (U)r.range(-1, 5), swift_ref(r, IC_SELF, 0x84 + 0x14, aspen_or_none(r, AU_A), 0, 0), swift_ref(r, IC_SELF, 0x50 + 0x14, ic_p(AU_B), 1, 1);
    rpq_table(AU_A, swift_table(0), {AUV(0, 7002815, AuAny, AuW, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0x18, 7002816, AuAny, AuW, AuIn<6>)}), aspen_class(AU_C, swift_table(2), {});
    *arena<U>(AU_A + 0x40) = wordy_any(), ic_self(0x40) = wordy_any(), ic_self(0x44) = wordy_any(), ic_self(0x6c) = ic_p(0x18000), ic_self(0x70) = 0, ic_self(0x74) = ic_p(0x19000);
    const U meshes = (U)r.range(0, 3);
    *arena<U>(AU_B + 0x40) = ic_p(0x17800), *arena<U>(AU_B + 0x4c) = meshes;
    for (U k = 0; k < 3; k++) swift_ref(r, 0x17804 + k * 0x20, 0x14, aspen_or_none(r, AU_C), 2, k + 2);
    for (U k = 0; k < 5; k++) *arena<U>(0x18008 + k * 0x28) = wordy_any(), quick_link(0x1800c + k * 0x28 - IC_SELF, k), *arena<U>(0x15020 + k * 0x40) = ic_p(0x1c200 + k * 0x10), *arena<U>(0x15030 + k * 0x40) &= 0xbfffffff;
    for (U k = 0; k < 5; k++) quick_link(0x19000 + k * 0x34 - IC_SELF, k + 5);
}
// keys
static U *__thiscall dune_widened(U *to, U from) { return dev_note(0xbcfef0, from), *to = wordy_any(), to; }
static void dune_keys(Rng &r) {
    static const U KEYS[] = {0x200001d, 0x200002a, 0x2000036, 0x2000038, 0x200006b, 0x2000076, 0x2000010, 0x2000020, 0x2000031, 0x200001c, 0x2000077, 0x20000a0, (U)-5, 0x200001d, 0x200002a};
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(0x70), arena<U>(0x60)[1] = r.range(0, 4) ? (U)(uintptr_t)re_one_of(RE_WORDS) : 0, rpv_global(0x1305d54) = ic_p(0x14000), rpv_global(0x1305d58) = (U)r.range(-1, 5);
    for (U k = 0; k < 5; k++) {
        const U at = 0x14100 + k * 0x40;
        *arena<U>(0x14000 + k * 4) = ic_p(at), *arena<U>(at + 0xc) = (U)(uintptr_t)re_one_of(RE_WORDS), *arena<U>(at + 0x34) = (U)r.range(0, 4);
        for (U j = 0; j < 4; j++) *arena<U>(at + 0x24 + j * 4) = KEYS[r.range(0, 14)];
    }
}
// a coaster kept
static U *__thiscall dune_line(U *self, U a, U b, U c) { return h6_note<0xa8be70>((U)(uintptr_t)self, a, b, c), self[0] = ic_p(swift_table(0)), self[0x40 / 4] = ic_p(swift_table(1)), self; }
static void dune_coaster(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x12f5544) = 0, rpv_global(0x13cdf50) = 1, rpv_global(0x12f55bc) = 2, broom_kind(0x10e00, (U)r.range(0, 4), 0, 0), arena<U>(0x60)[0] = ic_p(0x14000), swift_ref(r, IC_SELF, 0x44 + 0x14, ic_p(AU_A), 2, 0), swift_ref(r, IC_SELF, 0x60 + 0x14, ic_p(AU_A), 1, 1);
    aspen_class(AU_B, swift_table(2), {}), rpq_table(0x14f00, swift_table(0), {AUV(0, 7002817, AuAny, AuW, AuW)}), rpq_table(0x14f04, swift_table(1), {AUV(0x1c, 7002818, AuAny, AuW, AuInOut<4>)});
    ic_self(0x94) = aspen_or_none(r, AU_C), ic_self(0xa0) = aspen_or_none(r, AU_D), ic_self(0x7c) = r.range(0, 1) ? ic_p(0x15004) : 0, ic_self(0x80) = r.next(), apt_byte(r, IC_SELF + 0x2c, 1);
    *arena<U>(0x140d4) = ic_p(0x14800), *arena<U>(0x140d8) = (U)r.range(-1, 4);
    for (U k = 0; k < 4; k++) *arena<U>(0x14804 + k * 0x14) = ic_p(0x1c200 + k * 0x10), *arena<U>(0x1c20c + k * 0x10) = aspen_or_none(r, AU_B);
}
// ways to a ride
static U __thiscall dune_thinks(U self, U what, FernRef about, FernRef none) {
    h6_note<7002819>(self, what);
    for (const FernRef *one : {&about, &none}) dev_note(7002819, one->words[0]), dev_note(7002819, h6_at((void *)(uintptr_t)one->words[1])), dev_note(7002819, one->words[4] == (U)(uintptr_t)one), fern_unlinked(*one);
    return dev_next();
}
static U __thiscall dune_near(U self, U *to, U from) { return h6_note<0x7a6a40>(self, *to, from), *to = dev_next() % 3 ? ic_p(AU_C) : 0, dev_next() % 3 ? ic_p(AU_D) : 0; }
static U __thiscall dune_way(U ways, const U *asked, U *steps, U how, U most, U a, U b, U one) {
    h6_note<0x7e8e40>(ways, asked[0], asked[1], asked[2] & 0xffffff, asked[3] & 0xffff, how, most, a, b, one), dev_note(0x7e8e40, steps[0]), dev_note(0x7e8e40, steps[1]);
    return steps[0] = dev_next() % 2 ? ic_p(0x15004) : 0, steps[1] = dev_next(), (dev_next() & ~0xffu) | (dev_next() % 2);
}
static void dune_ways(Rng &r) {
    strewn_args(r, 1), nt_handles(), rpv_global(0x12f5544) = 0, whin_object(r, 0x130625c, AU_B), whin_object(r, 0x1309e20, AU_D), apt_byte(r, AU_B + 0x2c, 1), broom_kind(0x10e00, (U)r.range(0, 4), 0, 0), arena<U>(0x60)[0] = ic_p(0x14000), rpq_table(IC_SELF, swift_table(0), {{0xe0, (void *)dune_thinks}});
    for (U at : {0x80u, 0x84u, 0x88u}) ic_self(at) &= 0xbfffffff;
    aspen_class(0x14000, swift_table(1), {{0x148, (void *)&dune_often<7002820>}, {0x14c, (void *)&dune_often<7002821>}, AUV(0x13c, 7002822, AuYes, AuW), AUV(0x158, 7002823, AuYes, AuW), AUV(0x15c, 7002824, AuYes, AuW), AUV(0x138, 7002825, AuUpTo<3>, AuW), AUV(0x134, 7002826, AuUpTo<3>, AuW), AUV(0x68, 7002827, AuMaybe<0x15100>, AuW, AuW)});
    apt_byte(r, 0x1424c, 1);
}
// an archive
static U *__fastcall dune_archive_at(U *to, U **from) { return re_note_bytes(0xc3c260, *from), *to = wordy_text(re_one_of(RE_WORDS), true), to; }
static U *__thiscall dune_archive_file(U *self, U **path, U how) { return h6_note<0xbe5fd0>((U)(uintptr_t)self, how), re_note_bytes(0xbe5fd0, *path), self[0] = dev_next(), self; }
static U __fastcall dune_archive_head(U *kind, uint8_t *is_turned, uint8_t *is_wide, U *about, U file) {
    return dev_note(0xbda190, file), dev_note(0xbda190, *is_wide), dev_note(0xbda190, *about), *kind = dev_next() % 5 ? 1 : 2, *is_turned = (uint8_t)*arena<U>(0x78), *is_wide = (uint8_t)*arena<U>(0x7c), *about = dev_next() % 8 == 0, (dev_next() & ~0xffu) | (dev_next() % 8 != 0);
}
static U __thiscall dune_archive_reads(U file, U *to, U bytes) {
    h6_note<0xbe5020>(file, bytes);
    for (U k = 0; k < bytes / 4; k++) { const U v = dev_next() % (bytes == 4 ? 50 : 4); to[k] = *arena<U>(0x78) & 0xff ? __builtin_bswap32(v) : v; }
    return dev_next();
}
static U __fastcall dune_archive_new(U file, U kind, U turned, U wide, U about, U first, U *data, U self) { h6_note<0xbda5c0>(file, kind, turned & 0xff, wide & 0xff, about, first, *data, self); return *data = ic_p(AU_D), dev_next(); }
static void dune_archive(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = ic_p(0x70), *arena<U>(0x70) = wordy_text(re_one_of(RE_WORDS), true), rpv_global(0x13d0df0) = (rpv_global(0x13d0df0) & 0xffff00ff) | (r.range(0, 1) ? 0x100u : 0), *arena<U>(0x78) = (U)r.range(0, 1), *arena<U>(0x7c) = (U)r.range(0, 1) * 3, rpq_table(IC_SELF, swift_table(0), {AUV(8, 7002828, AuAny, AuW, AuW)});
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
            {0x675be0, dune_goal, answers_four, with(wordy_texts(joins), {all_there, narrow, ref_gone, number, starts, handle, {0x41c740, (void *)elm_own_name}, {0x672520, (void *)&dune_based<0x672520>}, AU(6ab2a0, AuFirst, AuW, AuW, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW), AU(6b01e0, AuAny, AuW, AuW, AuW), {0x80a7f0, (void *)dune_packs}, AU(6af7e0, AuFirst, AuW, AuW, AuW), {0x41cab0, (void *)dune_found}}), {0x12f81e4, 0x13412b8, 0x12f0020, 0x130ac24, 0x130ac28}, 10000},
            {0xc547e0, dune_within, given, wordy_texts({all_there, bytes_room, narrow, AU(bd0350, AuAny, AuW, AuW), {0x7fbff0, (void *)bright_whole}, {0xbd0e90, (void *)dune_bytes_part}, {0xbcf040, (void *)ruu_same}, {0xbcfa40, (void *)h9c_byte_copy}, {0xbd12c0, (void *)glad_with_bytes}, {0xc539c0, (void *)dune_opens}, AU(c51760, AuAny, AuW)}), {0x10f3208, 0x10f3214, 0x10f3220, 0x13e6c3c}, 10000},
            {0x6d6ca0, dune_when, answers_two, wordy_texts({all_there, room, prints, ref_gone, {0x4040f0, (void *)dune_said}, {0x444780, (void *)dune_month}}), {}, 10000},
            {0x9ddc20, dune_options, answers_two, with(wordy_texts(joins), {all_there, array, {0x41c740, (void *)elm_own_name}, {0x6af7e0, (void *)&dune_based<0x6af7e0>}, AU(6ab2a0, AuFirst, AuW, AuW, AuW, AuW), {0x6aae60, (void *)dune_front}, AU(69a280, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(9dc0d0, AuFirst, AuW, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW), AU(67be80, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(9da3a0, AuAny, AuW), AU(67b3c0, AuAny, AuW, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW), AU(67b800, AuAny, AuW, AuW, AuW), {0xbd1800, (void *)dune_copied}, {0x48cb60, (void *)dune_texts}, AU(9dab80, AuAny, AuW, AuW)}), {0x134182c, 0x1341834, 0x10f0e58, 0x12f87c4, 0x134180c}, 3000},
            {0x803d30, dune_loaded, [](void *fn) { return ((U(__fastcall *)(U, U))fn)(ic_p(0x70), ic_p(0x60)); }, with(wordy_texts(joins), {all_there, room, called, ref_gone, known, handle, no_handle, {0x809430, (void *)dune_file}, {0x809410, (void *)&re_struct_gone<0x809410>}, {0x801fe0, (void *)dune_header}, {0xcd23a0, (void *)flax_put}, AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)nb_told}, {0x801a00, (void *)dune_all}, {0x8029a0, (void *)&re_struct_gone<0x8029a0>}, {0x807d00, (void *)dune_names}, {0x807d20, (void *)&re_struct_gone<0x807d20>}, {0x803400, (void *)dune_reads}, {0xde22df, (void *)broom_compared}, AUF(802410, AuAny, AuIn<2>, AuW), {0xddcf39, (void *)moor_each_gone}}), {}, 10000},
            {0x597030, dune_carried, nothing, wordy_texts({all_there, known, let_go, part, {0xbce970, (void *)dune_ending}, AU(9817b0, AuAny, AuW), AU(981700, AuYes, AuW), AU(5937e0, AuAny, AuW), AU(596e10, AuAny, AuW, AuW, AuW), AU(5956c0, AuAny, AuW), {0x591dd0, (void *)dune_car}, AU(a301e0, AuUpTo<3>, AuW), {0x417c20, (void *)&dune_grown<0x417c20, 0x18010>}}), {0x134288c}, 20000},
            {0x9d8740, dune_model, given, wordy_texts({all_there, handle, let_go, gone_any, AU(6404d0, AuFirst, AuW, AuW, AuW, AuW), {0x9d7430, (void *)&dune_assigned<0x9d7430, AU_A>}, AU(98da70, AuAt<0x70>, AuW), AU(98afa0, AuAny, AuW), AU(9d8210, AuFirst, AuW, AuW), {0x98a770, (void *)&dune_assigned<0x98a770, AU_B>}, {0x989080, (void *)dune_parts_many}, {0x989090, (void *)dune_part}, {0x9888f0, (void *)dune_bone}, {0x9d65f0, (void *)&dune_grown<0x9d65f0, 0x17000>}, {0x9d8060, (void *)&dune_grown<0x9d8060, 0x18000>}, {0x99cc10, (void *)&rowan_named<0x99cc10>}, {0x9d8170, (void *)&dune_grown<0x9d8170, 0x19000>}, AU(827eb0, AuAny, AuW), AU(80a5d0, AuAny, AuOutW<6>), AU(640b20, AuAny, AuW, AuIn<6>), AU(98fa60, AuAny, AuW, AuIn<2>)}), {0x12f7ecc, 0x13ce450, 0x13ce47c, 0x1341344}, 10000},
            {0x47a790, dune_keys, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U, U, U))fn)(a[0], 0, a[1], 0); }, with(wordy_texts(joins), {all_there, room, part, AU(bd19c0, AuYes, AuW, AuW), {0xbcfef0, (void *)dune_widened}}), {0x1305d54, 0x1305d58}, 10000},
            {0xa8fcb0, dune_coaster, given, {all_there, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), known, handle, let_go, gone_any, AU(a8d080, AuFirst, AuW, AuW, AuW, AuW), {0xa8ef10, (void *)&auc_assigned<0xa8ef10>}, AU(a8e970, AuAny, AuW, AuW), {0xddcf39, (void *)moor_each_gone}, AU(5b0970, AuFirst, AuW, AuW, AuW, AuW), AU(5ab390, AuAny, AuW, AuW), {0xa8f5e0, (void *)&dune_grown<0xa8f5e0, 0x15804>}, {0x4b52d0, (void *)&auc_assigned<0x4b52d0>}, {0xa8be70, (void *)dune_line}, AU(a8c250, AuAny, AuW, AuW), AU(a8c210, AuAny, AuW, AuW), AU(5ba2d0, AuFirst, AuW, AuW, AuW, AuW), {0x5b7b50, (void *)&auc_assigned<0x5b7b50>}, AU(5b9c60, AuAny, AuW, AuW, AuW), AU(843900, AuAny, AuOutW<6>), AU(a8c170, AuAny, AuW), AU(a8c2c0, AuAny, AuW), AU(a8c320, AuAny, AuW)}, {0x12f5544, 0x13cdf50, 0x12f55bc}, 10000},
            {0x7ab810, dune_ways, answers_of, {all_there, AUC(bce010, AuAny, AuW), known, handle, no_handle, {0x42e030, (void *)feels_empty}, {0x40f6e0, (void *)feels_of}, {0x7232c0, (void *)&rpv_new<0x7232c0, 0x130625c, 0xd0, U, U, U>}, AU(71b370, AuMaybe<AU_B>, AuW, AuIn<3>, AuW), {0x7a6a40, (void *)dune_near}, AU(7e6ea0, AuFirst, AuW), {0x7e8e40, (void *)dune_way}, {0xddcf39, (void *)moor_each_gone}, AU(531ba0, AuMaybe<0x15100>, AuW, AuW), AU(5a1920, AuYes, AuW)}, {0x12f5544, 0x130625c, 0x1309e20}, 20000},
            {0xbdae70, dune_archive, [](void *fn) { return ((U(__fastcall *)(void *, U))fn)(AU_SELF, ic_p(0x70)), 0u; }, wordy_texts({all_there, {0xc3c260, (void *)dune_archive_at}, {0x403e10, (void *)glad_bytes_with}, {0xbe5fd0, (void *)dune_archive_file}, {0xbe40d0, (void *)&dune_often<0xbe40d0>}, {0xbda190, (void *)dune_archive_head}, AU(be4f30, AuAny, AuW), {0xbe5020, (void *)dune_archive_reads}, AU(be40b0, AuAny, AuW), AU(be4090, AuAny, AuW, AuW), {0xbda5c0, (void *)dune_archive_new}}), {0x13d0df0}, 20000},
        });
    }
#endif
