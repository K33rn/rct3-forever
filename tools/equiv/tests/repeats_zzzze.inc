// Thirty-one larger functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzze.cpp).
#if EQUIV_PART == 1
enum : U { REED_LOOSE = 0x99000000 };   // (what a reference that is in no list begins with)
static void reed_unlinked(const U *ref) { *(U *)(uintptr_t)ref[3] = ref[2], ((U *)(uintptr_t)ref[2])[1] = ref[3]; }
static void __thiscall reed_gone(U *ref) {   // one that was in a list is out of it
    dev_note(0x40f730, ref[0]);
    if (h6_at(ref) < 0x20000 || (ref[0] & 0xff000000) == REED_LOOSE) return;
    dev_note(0x40f730, ref[4] == (U)(uintptr_t)ref), reed_unlinked(ref);
}
template <U AT, bool OFTEN = true> static U *__thiscall reed_made(U *ref, U of) { return dev_note(AT, of), ref[0] = REED_LOOSE | dev_next() >> 8, ref[5] = !OFTEN && dev_next() % 3 == 0 ? 0 : ic_p(AU_A), ref[6] = 1, ref; }
// libraries, one of which is on the stack
static U *__fastcall reed_library(U *to) { dev_note(0xbdbd90, h6_at(to) < 0x20000 ? h6_at(to) : 1); for (U k = 0; k < 13; k++) to[k] = dev_next(); return to; }
static U __thiscall reed_place(const U *library, U which) { return dev_note(0xbdbe60, library[0]), dev_note(0xbdbe60, which), dev_next(); }
static void __thiscall reed_copied(U *to, const U *from) { dev_note(0xbd9c10, from[0]), dev_note(0xbd9c10, from[12]); for (U k = 0; k < 13; k++) to[k] = dev_next(); }
static U *__fastcall reed_file(U *to, const char *path, SpeltTable as) { return ra_letters(0xbdaa50, path), dev_note(0xbdaa50, as.room[0]), dev_note(0xbdaa50, as.room[12]), to[0] = dev_next(), to; }
static U __thiscall reed_told(const U *library, const U *what) { return dev_note(0xbd9a90, library[0]), dev_note(0xbd9a90, what[0]), dev_note(0xbd9a90, what[1]), dev_note(0xbd9a90, what[2]), dev_note(0xbd9a90, what[3] == (U)(uintptr_t)library), dev_next(); }
template <U AT> static U *__thiscall reed_in_library(U *ref, const char *name, const U *library, U one) { return ra_letters(AT, name), dev_note(AT, library[0]), dev_note(AT, one), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
template <U AT> static U *__thiscall reed_in_library_bytes(U *ref, U **name, const U *library, U one) { return re_note_bytes(AT, *name), dev_note(AT, library[0]), dev_note(AT, one), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
static U *__thiscall reed_track(U *ref, U **name, const U *library) { return nb_note(0x5cdf30, *name), dev_note(0x5cdf30, library[0]), ref[0] = dev_next(), ref[2] = dev_next(), ref; }
// texts in bytes
static U *reed_bytes() { static const char *const ALL[] = {"", "A\\B", "x", "Own\\c/d.ovl", ".", "\\Q"}; return re_text(re_one_of(ALL), true); }
static U **__thiscall reed_part(U **text, U **to, U from, U many) { return re_note_bytes(0xbd0e90, *text), dev_note(0xbd0e90, from), dev_note(0xbd0e90, many), *to = reed_bytes(), to; }
static U **__thiscall reed_with(U **text, U **to, const char *more) { return re_note_bytes(0x403e10, *text), ra_letters(0x403e10, more), *to = reed_bytes(), to; }
static U **__thiscall reed_joined(U **text, U **to, U **more) { return re_note_bytes(0x7fbff0, *text), re_note_bytes(0x7fbff0, *more), *to = reed_bytes(), to; }

static void reed_window(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x1310f90, 0, 0xec, 0, true), apt_byte(r, IC_SELF + 0x108, 1), rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x48) *= (U)r.range(0, 1), au_floats(r, BRIEF_THINGS + 0x144, BRIEF_THINGS + 0x148, 99);
    if (r.range(0, 1)) ic_self(0x104) = ic_p(AU_A + 0x200);
}
static void reed_effect(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x1341524, 0, 0x34, 0, true), rpv_global(0x1341548) = 1, *arena<U>(BRIEF_THINGS + 0xa8) = (U)r.range(-2, 7), *arena<U>(BRIEF_THINGS + 0x58) = (U)r.range(0, 3), *arena<U>(BRIEF_THINGS + 0xcc) = ic_p(AU_A), apt_args(r);
    ic_self(0x50) = (U)r.range(0, 3), ic_self(0x4c) = ic_self(0x50) || r.range(0, 1) ? ic_p(AU_C) : 0;
    for (U k = 0; k < 3; k++) if (r.range(0, 2) == 0) *arena<U>(AU_C + k * 4) = 0;
    const U each = BRIEF_THINGS + 0x800;   // (what each of its own is: without any of its own)
    swift_ref(r, each, 0x34, brief_thing(1), 0, 1), swift_ref(r, each, 0x18, brief_thing(2), 1, 2), *arena<U>(each + 0x4c) = *arena<U>(each + 0x50) = *arena<U>(BRIEF_THINGS + 0x258) = 0, *arena<U>(BRIEF_THINGS + 0x2a8) = (U)r.range(-2, 7);
}
static void __thiscall reed_lights(U self, U a, U b, U c) { h6_note<0x8dd190>(self, a, b, c), rpv_global(0x1313c60) = ic_p(AU_A); }
static void reed_lamp(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x1310f90, 0, 0x34, 0), swift_ref(r, IC_SELF, 0x50, brief_often(r) ? brief_thing(1) : 0, 0, 1), rpv_global(0x1313c60) = r.range(0, 1) ? ic_p(AU_A) : 0, rpv_global(0x1313c64) = r.next(), rpv_global(0x10edc40) = (U)r.range(0, 1);
    for (U k = 0; k < 4; k++) { const U at = (const U[]){0xb8, 0xb4, 0xbc, 0xc0}[k]; ic_self(at) = r.range(0, 1) ? ic_p(AU_B + k * 0x20) : 0, rpq_table(AU_B + k * 0x20, swift_table(0), {AUV(0, 7002350, AuAny, AuW, AuW)}); }
}
static void reed_folder(Rng &r) { brief_fresh(r), mild_files(), ic_self(0) = wordy_text("Own\\Things", true), rpv_global(0x130abe0) = ic_p(AU_B); }
static void __thiscall reed_people(U room, U none) { h6_note<0x7b6180>(room, none), rpv_global(0x1306cd0) = room; }
static U __thiscall reed_chosen(U people, U *chooser) { return h6_note<0x7b5010>(people, chooser[0], chooser[1], chooser[2], chooser[3], chooser[4]), chooser[3] = dev_next() % 4 ? brief_thing(dev_next() % 4) : 0, dev_next(); }
static void reed_looks(Rng &r) { brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x130654c, 0, 0x38, 0), rpv_global(0x1306cd0) = r.range(0, 1) ? ic_p(AU_B) : 0, au_floats(r, AU_A + 0x80, AU_A + 0x8c, 99), au_floats(r, IC_SELF + 0x60, IC_SELF + 0x6c, 99); }
static void reed_among(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x130b5c8, 0, 0x68, 0), due_of(r, IC_SELF, 0x1310f90, 1, 0x18, 1), due_of(r, IC_SELF, 0x130bbcc, 2, 0x84, 2), rpv_global(0x10edc70) = (U)(r.range(0, 9) == 0), apt_args(r);
    for (U k = 0; k < 4; k++) steady_family(BRIEF_THINGS + k * 0x200, 0, r.range(0, 5) != 0), *arena<U>(AU_A + k * 4) = r.range(0, 5) ? brief_thing(k) : 0, *arena<U>(BRIEF_THINGS + k * 0x200 + 0x30 + 0xbc) = ic_p(AU_B + k * 0x20), *arena<U>(AU_B + k * 0x20 + 0xc) = r.range(0, 5) ? r.next() | 1 : 0;
    if (r.range(0, 1)) ic_self(0x68) = brief_thing((U)r.range(0, 3)) + 0x30, apt_set(IC_SELF + 0x6c, (uint8_t)1);
    arena<U>(0x60)[0] = (U)r.range(0, 4), arena<U>(0x60)[1] = ic_p(AU_A), arena<U>(0x60)[4] = r.next(), arena<U>(0x60)[5] = r.range(0, 1) ? r.next() : 0;
    rpq_table(IC_SELF, swift_table(0), {AUV(0xa0, 7002351, AuNo, AuW, AuW), AUV(0x48, 7002352, AuAny, AuW), AUV(0xa4, 7002353, AuAny, AuW, AuW)});
}
static void reed_train(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f54e0, 0, 0x374, 0), ic_self(0x35c) = (U)r.range(0, 3), ic_self(0x354) = ic_self(0x35c) || r.range(0, 1) ? ic_p(AU_A) : 0;
    for (U at : {0x6b8u, 0x6b4u, 0x380u, 0x37cu}) ic_self(at) = wordy_any();
    for (U at : {0x6acu, 0x3d0u}) ic_self(at) = r.range(0, 1) ? ic_p(AU_C + 4) : 0;
}
static void reed_pool(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce3bc) = 0, swift_ref(r, AU_A, 0x14, r.range(0, 2) ? 0 : brief_thing(0), 0, 0), swift_ref(r, AU_A, 0x30, r.range(0, 2) ? 0 : brief_thing(1), 0, 1), rpq_table(AU_B + 0x40, swift_table(0), {AUV(0x10, 7002354, AuAny, AuW, AuW, AuW)});
    U *const a = arena<U>(0x60);
    for (U k = 0; k < 11; k++) a[k] = r.next();
    if (r.range(0, 2) == 0) a[2] = 0;
    if (r.range(0, 1)) a[5] &= ~0xffu;
    if (r.range(0, 1)) a[10] = 0;
}
static void reed_put_down(Rng &r) {
    brief_fresh(r), rpv_global(0x13ce968) = 0, apt_byte(r, IC_SELF + 0x70, 1), apt_byte(r, IC_SELF + 0x41, 1), apt_byte(r, IC_SELF + 0x40, 1), au_floats(r, IC_SELF + 0x60, IC_SELF + 0x68, 99), ic_self(0x68) = (U)r.range(0, 1) * (U)r.range(0, 3), *arena<float>(0x60) = r.real(0, 9);
    if (r.range(0, 2)) apt_set(IC_SELF + 0x70, (uint8_t)0), apt_set(IC_SELF + 0x41, (uint8_t)r.range(1, 255)), apt_set(IC_SELF + 0x40, (uint8_t)0);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x30, 7002355, AuAny, AuW, AuW), AUV(0x34, 7002356, AuYes, AuW, AuW)});
}
static void reed_stub(Rng &r) { brief_fresh(r), ic_self(8) = wordy_text(r.range(0, 1) ? "Tracks_Stub" : "Rocks"), ic_self(0xc) = wordy_any(); }
static void reed_tip(Rng &r) {
    brief_fresh(r), rpv_global(0x130646c) = 0, rpv_global(0x13063f0) = (U)r.range(0, 1), rpv_global(0x10ef718) = r.next(), swift_ref(r, IC_SELF, 0x28, brief_often(r) ? brief_thing(0) : 0, 0, 0), apt_byte(r, IC_SELF + 0x28, 1);
    rpq_table(BRIEF_THINGS + 0x40, swift_table(0), {{8, (void *)&dawn_named<0x7002357>}});
}
static void reed_stub_shown(Rng &r) { brief_fresh(r), due_letters(AU_A, r.range(0, 1) ? "Rock" : ""), *arena<U>(0x60) = r.range(0, 5) ? ic_p(AU_A) : 0; }
static U __thiscall reed_eye(U eye) { return h6_note<0xcd75c0>(eye, rpv_global(0x14002fc), rpv_global(0x1400304)), dev_next(); }
static void reed_fireworks(Rng &r) {
    brief_fresh(r), rpv_global(0x10ed780) = (U)(r.range(0, 9) != 0), *(float *)0x1313ca8 = r.real(0, 99), rpv_global(0x13d0db8) = ic_p(AU_A), rpv_global(0x1103c58) = ic_p(AU_B), rpv_global(0x14002fc) = r.next(), rpv_global(0x1400304) = r.next();
    rpq_table(AU_A, swift_table(0), {{0xb8, (void *)rpx_placed}}), ic_self(0x148) = (U)r.range(-1, 4), ic_self(0x138) = ic_p(AU_C);
    for (U k = 0; k < 4; k++) if (r.range(0, 2) == 0) *arena<U>(AU_C + k * 4) = 0;
}
static void __thiscall reed_buttons(U *list, U many) { h6_note<0xa40630>((U)(uintptr_t)list, many), list[0] = ic_p(AU_D), list[1] = many; }
static U __thiscall reed_button(U room, U a, U b, U c, U d) { return h6_note<0xa40700>(room, a, b, c, d), brief_thing(dev_next() % 6); }
static void reed_scenarios(Rng &r) {
    const U many = (U)r.range(0, 4);
    brief_fresh(r), rpv_global(0x134292c) = r.range(0, 9) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x24) = many, *arena<U>(AU_A + 0x1c) = many ? (U)r.range(0, (int)many - 1) : 0, *arena<U>(AU_A + 0x20) = ic_p(AU_B), ic_self(0x194) = (U)r.range(0, 2), ic_self(0x23c) = ic_p(AU_C);
    for (U k = 0; k < many; k++) *arena<U>(AU_B + k * 8) = (U)r.range(0, 6);
    for (U g : {0x130340cu, 0x13054dcu, 0x1300da8u}) rpv_global(g) = r.range(0, 5) ? r.next() : 0;
    rpv_global(0x1342900) = r.next(), rpq_table(AU_C, swift_table(0), {AUV(0x104, 7002358, AuAny, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0xe4, 7002359, AuAny, AuW)});
}
template <U AT> static U __thiscall reed_of_name(U **name) { return nb_note(AT, *name), dev_next() % 5 ? brief_thing(dev_next() % 4) : 0; }
template <U AT> static U __thiscall reed_assigned(U *slot, const U *ref) { auc_assigned<AT>(slot, ref); if (dev_next() % 3) slot[5] = 0; return dev_next(); }
static void reed_object(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x13ce53c) = 0, rpv_global(0x13ce638) = 0, *arena<U>(0x60) = wordy_any(), ++*(U *)(uintptr_t)*arena<U>(0x60), ic_self(0xe0) = r.range(0, 3) ? wordy_any() : *arena<U>(0x60); }
static U *__thiscall reed_crate(U *ref) { dev_note(0xbd1550, 1); for (U k = 0; k < 7; k++) ref[k] = dev_next(); return ref; }
static void __thiscall reed_crate_kept(U *ref, const U *from) { dev_note(0xbd14e0, h6_at(ref) < 0x20000 ? h6_at(ref) : ref[0]), dev_note(0xbd14e0, from[0]), ref[2] = dev_next() % 6 ? ic_p(AU_A) : 0; }
static void __fastcall reed_measured(U mesh, float *most, float *least) { h6_note<0x864150>(mesh, ((U *)most)[3], ((U *)least)[3]); for (U k = 0; k < 3; k++) most[k] = rpx_float(), least[k] = rpx_float(); }
static void reed_crates(Rng &r) { brief_fresh(r), *(uint8_t *)0x13ce9c0 = r.range(0, 9) == 0; for (U k = 0; k < 10; k++) rpv_global(0x10f27e8 + k * 0x1c) = r.next(); }
static void reed_moves(Rng &r) {
    brief_fresh(r), ic_self(0x2c) = ic_p(AU_A), arena<U>(0x60)[0] = (U)r.range(0, 2), arena<U>(0x60)[1] = (U)r.range(0, 4), *arena<float>(0x68) = r.real(0, 99), due_letters(AU_B + 0x180, "Bone");
    for (U k = 0; k < 3; k++) {
        U *const row = arena<U>(AU_A + k * 0x24), *const shape = arena<U>(AU_B + k * 0x60);
        row[1] = ic_p(AU_B + k * 0x60), row[2] = ic_p(AU_C + k * 0x10), row[5] = (U)r.range(-1, 3), *(float *)&row[4] = r.real(0, 99);
        shape[0xf] = (U)r.range(0, 5), shape[1] = shape[0xf] <= arena<U>(0x60)[1] || r.range(0, 1) ? ic_p(AU_B + 0x180) : 0, shape[0x11] = ic_p(AU_D);
    }
    for (U k = 0; k < 5; k++) *arena<U>(AU_D + k * 4) = ic_p(AU_D + 0x40 + k * 4), *arena<U>(AU_D + 0x40 + k * 4) *= (U)(r.range(0, 2) != 0);
}
static U __thiscall reed_wanted(U self, U *wanted, U piece) { return h6_note<0x5e29d0>(self, wanted[0], wanted[1], wanted[2], wanted[3], wanted[4]), dev_note(0x5e29d0, piece), wanted[2] = dev_next() % 7 ? ic_p(AU_B) : 0, dev_next(); }
static U __thiscall reed_piece(U self, U found, U in_place_of, U one) { return h6_note<0x5dba20>(self, found, in_place_of, one), brief_thing(dev_next() % 4); }
static void reed_changed(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5608) = 0, arena<U>(0x60)[0] = r.range(0, 9) ? brief_thing(0) : 0, arena<U>(0x60)[1] = ic_p(AU_A), arena<U>(0x60)[2] = r.next(), arena<U>(0x60)[3] = r.range(0, 1) ? r.next() : r.next() & ~0xffu, rpq_table(AU_A, swift_table(2), {AUV(0, 7002360, AuNoneMostly, AuW, AuW)});
    for (U k = 0; k < 4; k++) {
        const U at = BRIEF_THINGS + k * 0x200;
        rpq_table(at, swift_table(0), {AUV(0, 7002361, AuAny, AuW, AuW)}), rpq_table(at + 0x40, swift_table(1), {AUV(0x94, 7002362, AuAny, AuW)});
        swift_ref(r, at, 0x188, r.range(0, 5) ? brief_thing((U)r.range(0, 3)) : 0, 0, k), swift_ref(r, at, 0x16c, r.range(0, 5) ? brief_thing((U)r.range(0, 3)) : 0, 0, k + 4);
    }
}
static U __thiscall reed_same_name(U, U **name, const char *with) { return nb_note(0xcd5370, *name), ra_letters(0xcd5370, with), dev_next() % 4; }
static U __thiscall reed_deleted(U thing, U how) { h6_note<0x7002363>(thing, how); for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = 0; return dev_next(); }
static void reed_car(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f5544, 0, 0x58, 0), ic_self(0xd0) = wordy_any(), ic_self(0xd4) = wordy_any();
    const bool is_there = r.range(0, 5) != 0;
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = is_there ? brief_thing(3) : 0;
    rpq_table(BRIEF_THINGS + 0x600, swift_table(0), {{0, (void *)reed_deleted}});
}
static void reed_style(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x1310f90, 0, 0x44, 0), rpv_global(0x12f57d0) = r.range(0, 1) ? ic_p(AU_B) : 0, apt_byte(r, AU_B + 4, 1); }
static U __thiscall reed_priced(U pool, U worth, U is, U **name) { return h6_note<0xb84390>(pool, worth, is & 0xff), nb_note(0xb84390, *name), dev_next(); }
static void reed_grown(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x13ce94c, 0, 0x54, 0, true), due_of(r, IC_SELF, 0x13d0168, 1, 0x70, 1, true), *arena<U>(BRIEF_THINGS + 0x54) = ic_p(AU_A), due_letters(AU_B, "Panda"), *arena<U>(AU_A + 0x14) = r.range(0, 3) ? ic_p(AU_B) : 0, ic_self(0xa4) = (U)r.range(0, 5);
}
static U __fastcall reed_files(U **text) { return nb_note(0xc16d10, *text), ic_p(AU_B); }
static U **__fastcall reed_score_path(U **to, U which, U *name) { return dev_note(0xa52b40, which), nb_note(0xa52b40, name), --name[0], *to = (U *)(uintptr_t)wordy_any(), to; }
static void reed_scores(Rng &r) { brief_fresh(r), nt_handles(), ic_self(0x2c) = wordy_any(), rpq_table(AU_A, swift_table(0), {AUV(0, 7002364, AuAny, AuW, AuW)}), rpq_table(AU_B, swift_table(1), {{0x34, (void *)&keen_told_bytes<0x7002365>}}); }
static U **__thiscall reed_design_name(U **to, U **bytes) {
    static const char *const ALL[] = {"a.td6", "b.td4", "own.td5", "td6", ".td6", "a.tdx", "abc.tq6", "q.tq4", "x.cd4", "y,td4", ""};
    return re_note_bytes(0xbcfef0, *bytes), *to = re_text(re_one_of(ALL)), to;
}
static U __thiscall reed_design(U self, U *path, U *title) { return dev_note(0xa39e50, self), nb_note(0xa39e50, path), nb_note(0xa39e51, title), --path[0], --title[0], dev_next(); }
static void reed_designs(Rng &r) { brief_fresh(r), mild_files(), apt_byte(r, IC_SELF + 0x189, 9), rpq_table(IC_SELF, swift_table(3), {AUV(0xe4, 7002366, AuAny, AuW)}); }
static U __thiscall reed_stall(U all, U **where, U **what) { return dev_note(0x4ade80, all), nb_note(0x4ade80, *where), nb_note(0x4ade81, *what), dev_next() % 2 ? ic_p(AU_D) : 0; }
static U __thiscall reed_worn(U person, U *shape, U *texture, U colour) { return h6_note<0x7618f0>(person, colour), nb_note(0x7618f0, shape), nb_note(0x7618f1, texture), --shape[0], --texture[0], dev_next(); }
static void reed_swimwear(Rng &r) {
    brief_fresh(r), *(uint8_t *)0x130ac24 = (uint8_t)r.range(0, 1), *(uint8_t *)0x130ac28 = (uint8_t)(r.range(0, 9) ? r.next() | 1 : r.next()), rpv_global(0x12f4b1c) = r.next(), *arena<U>(0x60) = ic_p(AU_A), apt_set(AU_A + 0x120, (uint8_t)(r.range(0, 9) ? r.range(0, 2) : 3)), apt_set(AU_A + 0x121, (uint8_t)(r.range(0, 9) ? r.range(0, 1) : 2));
    *arena<U>(AU_B + 0x10) = ic_p(AU_C), *arena<U>(AU_C + 0xc) = (U)r.range(0, 3), *arena<U>(AU_D + 0x84) = (U)r.range(3, 5), *arena<U>(AU_D + 0x88) = ic_p(AU_D + 0x100), apt_byte(r, IC_SELF + 0xe0, 1);
    for (U k = 0; k < 6; k++) ic_self(0x98 + k * 0xc) = (U)r.range(-1, 1), ic_self(0x9c + k * 0xc) = wordy_any(), ic_self(0xa0 + k * 0xc) = wordy_any();
    for (U k = 0; k < 5; k++) *arena<U>(AU_D + 0x100 + k * 8) = brief_thing(k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x2c) = r.range(0, 1) ? r.next() : 3u << r.range(0, 3) * 2, *arena<U>(BRIEF_THINGS + k * 0x200 + 0x28) |= r.range(0, 3) ? 0x80000 : 0;
}
static void reed_rain(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.range(0, 1) ? ic_p(AU_A) : 0, rpv_global(0x1341860) = ic_p(AU_B), apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_B + 4, 1), rpv_global(0x1341850) = r.range(0, 1) ? ic_p(AU_C) : 0, rpq_table(AU_C, swift_table(0), {AUV(0, 7002367, AuAny, AuW, AuW)});
    for (U g = 0x10f0e60; g <= 0x10f0e7c; g += 4) rpv_global(g) = r.next();
    for (U g : {0x10f0ea0u, 0x10f0ea4u, 0x10f0ea8u, 0x10ec9e4u, 0x13d0e04u}) rpv_global(g) = r.next();
}
static U **__thiscall reed_in_words(U **text, U **to, U word) { return nb_note(0x4420e0, *text), dev_note(0x4420e0, word), *to = (U *)(uintptr_t)wordy_any(), to; }
static void reed_seat(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f5544, 0, 0x48, 0), *arena<U>(AU_A) = wordy_any(), ic_self(0x50) = (U)r.range(0, 30), ic_self(0x54) = (U)r.range(0, 30), ic_self(0x58) = (U)r.range(0, 4), *arena<U>(0x60) = ic_p(BRIGHT_OUT), rpv_global(0x12f8754) = r.next(), rpv_global(0x12f95a8) = r.next();
    U k = 0;
    for (U g : {0x12fe728u, 0x12fdd18u, 0x12fc2d8u}) { static const char *const WORDS[] = {"", "Left", "Right on"}; const char *t = WORDS[r.range(0, 2)]; U at = AU_B + k++ * 0x40; rpv_global(g) = ic_p(at); do *arena<uint16_t>(at) = (uint8_t)*t, at += 2; while (*t++); }
}
static U __thiscall reed_opened(U folder, U **path, U how) { return h6_note<0x7002368>(folder, how), re_note_bytes(0x7002368, *path), dev_next() % 3 ? brief_thing(dev_next() % 6) : 0; }
static U __thiscall reed_over(U others, U **path) { return h6_note<0xbe84f0>(others), re_note_bytes(0xbe84f0, *path), dev_next() % 4 ? 0 : ic_p(AU_C); }
static U __fastcall reed_begins(U **one, U **other) { return re_note_bytes(0xc167c0, *one), re_note_bytes(0xc167c1, *other), dev_next() % 2; }
static void __fastcall reed_closed(U *file, U none) { dev_note(0xc54720, *file), dev_note(0xc54720, none); }
static U __thiscall reed_archive(U kind, U folder, U file, U **path) { return h6_note<0x7002369>(kind, folder, file), re_note_bytes(0x7002369, *path), dev_next() % 5 ? 0 : ic_p(AU_C); }
static U *__fastcall reed_no_file(U *to) { return dev_note(0xc504c0, 1), *to = dev_next(), to; }
static void reed_find(Rng &r) {
    static const char *const PATHS[] = {"Own\\Things\\a.ovl", "a/b", "x", "", "\\q", "a\\\\b"};
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = ic_p(AU_B), *arena<U>(BRIGHT_OUT) = wordy_text(PATHS[r.range(0, 5)], true);
    rpq_table(AU_A, swift_table(0), {AUV(4, 7002370, AuAny, AuW), AUV(8, 7002371, AuAny, AuW)});
    for (U at : {(U)IC_SELF, (U)AU_C}) rpq_table(at, swift_table(1), {{0, (void *)reed_opened}}), *arena<U>(at + 0x18) = ic_p(AU_A);
    *arena<U>(AU_C + 0x14) = wordy_text(PATHS[r.range(0, 5)], true), rpv_global(0x13e33a8) = r.range(0, 3) ? ic_p(AU_D) : 0;
    const U many = (U)r.range(0, 3);
    for (U k = 0; k <= many; k++) *arena<U>(AU_D + k * 0x10 + (k ? 0 : 0)) = k < many || !k ? ic_p(AU_D + (k + 1) * 0x10) : 0, *arena<U>(AU_D + k * 0x10 + 8) = ic_p(AU_D + 0x100);
    *arena<U>(AU_D + (many + 1) * 0x10) = 0, rpq_table(AU_D + 0x100, swift_table(2), {{0, (void *)reed_archive}});
}
static U *__thiscall reed_white(U *to, U a, U b, U c, U d) { return h6_note<0x402c40>(0, a, b, c, d), *to = dev_next(), to; }
static void reed_person(Rng &r) {
    static const U HOW[] = {0x11, 0x14, 0x15, 0x18, 0x19, 0x1c, 0x12, 0x16};
    brief_fresh(r), due_of(r, IC_SELF, 0x12f4c64, 0, 0x570, 0), au_floats(r, IC_SELF + 0x418, IC_SELF + 0x41c, 99), au_floats(r, IC_SELF + 0x80, IC_SELF + 0x8c, 99), ic_self(0x190) = r.range(0, 1) ? 0x10 : 8, ic_self(0x194) = (U)r.range(1, 3) * 2, ic_self(0x304) = HOW[r.range(0, 7)], *(uint8_t *)0x1306550 = (uint8_t)r.range(0, 1);
    *arena<U>(AU_A + 0x3c) = (U)r.range(0, 1), *arena<float>(0x60) = r.real(0, 1), rpq_table(BRIEF_THINGS + 0x50, swift_table(0), {AUV(0x14, 7002372, AuAny, AuW, AuX, AuW)});
}
static U reed_near(U at) { return h6_at((void *)(uintptr_t)at) < 0x20000 ? at : 1; }
static U __thiscall reed_tried(U line, U *way, U one, U other, U piece, U a, U b, U same) {
    return h6_note<0x5dad90>(line, reed_near(one), reed_near(other), piece, a, b, same), dev_note(0x5dad90, way[5]), dev_note(0x5dad90, way[7]), way[8] = dev_next() % 3 ? 0 : dev_next(), dev_next();
}
static void reed_way(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5608) = 0, moss_chain(r);
    for (U k = 0; k < 4; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0x188, k && r.range(0, 9) ? brief_thing(k - 1) : 0, 0, k + 4);
    arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = ic_p(AU_A), arena<U>(0x60)[2] = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu, arena<U>(0x60)[3] = (U)r.range(0, 1);
    *arena<U>(AU_A + 0x1c) = brief_thing((U)r.range(0, 3)), *arena<U>(AU_A + 0x20) = brief_thing((U)r.range(0, 3));
}
static U __fastcall reed_seat_at(U self) { return dev_note(0x4ce0e0, self), brief_thing(4 + dev_next() % 3); }
static U __thiscall reed_next_seat(U self, U one) { return h6_note<0x4cfc30>(self, one), *(U *)(uintptr_t)(self + 0x54) = dev_next() % 4, dev_next(); }
template <U AT> static U __thiscall reed_kept_same(U *slot, const U *ref) { const U was = slot[5], is = slot[6]; auc_assigned<AT>(slot, ref), slot[5] = was, slot[6] = is; return dev_next(); }
static void reed_looked_from(Rng &r) {
    static const U KINDS[] = {0, 3, 8, 9, 0x15, 0x16, 0x1d, 0x1e, 0x44, 0x33, 0x2d, 0x20};
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f5544, 0, 0x48, 0), steady_family(AU_B, 0, r.range(0, 3) != 0), *arena<U>(0x60) = r.range(0, 5) ? ic_p(AU_B) : 0, rpv_global(0x13429a8) = r.range(0, 1) ? ic_p(AU_C) : 0;
    apt_linked(IC_SELF + 0x3c), rpq_table(IC_SELF + 0x34, swift_table(0), {AUV(0, 7002373, AuAny, AuW)}), rpq_table(IC_SELF, swift_table(1), {AUV(0x24, 7002374, AuAny, AuW), AUV(0x14, 7002375, AuAny, AuW)}), rpq_table(AU_C + 0x40, swift_table(2), {AUV(0, 7002376, AuAny, AuW, AuX)});
    rpq_table(BRIEF_THINGS, swift_table(3), {AUV(0x13c, 7002377, AuNo, AuW)}), *arena<U>(BRIEF_THINGS + 0x6b0) = (U)r.range(-1, 5);
    for (U k = 4; k < 7; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x60) = KINDS[r.range(0, 11)], *arena<float>(BRIEF_THINGS + k * 0x200 + 0x70) = r.real(-1, 1) * (float)r.range(0, 1);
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
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)keen_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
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
        au_tests({
            {0x8b1690, reed_window, nothing, {lights, AU(a62ef0, AuAny, AuW, AuW), AUC(42df90, AuMaybe<AU_B>), AU(6595a0, AuAny, AuW, AuW), AU(6595d0, AuAny, AuW, AuW), AUC(642cb0, AuAny), AUF(642c50, AuAny, AuB, AuX), AUC(6a6760, AuAny), AUC(8b0410, AuAt<AU_C>), hides, shows}, {0x1310f90, 0x13429a8}, 2000},
            {0x9c08b0, reed_effect, given_two, wordy_texts({AU(9be750, AuAny, AuW, AuW), AU(67b4b0, AuAny, AuW, AuW, AuW), AU(9bfc80, AuAny, AuW), AU(9be5e0, AuAt<BRIEF_THINGS + 0x800>, AuW, AuW, AuW), AU(9be910, AuAny, AuW, AuW)}), {0x1341524, 0x1341548}, 2000},
            {0x6631c0, reed_lamp, nothing, wordy_texts({{0x8dd190, (void *)reed_lights}, known, AU(8dd060, AuYes, AuW, AuW), AUF(4797b0, AuAny, AuW, AuB), AU(8dd710, AuAny, AuW), AU(8dd380, AuAny, AuW, AuW), AU(880f60, AuAny, AuW), AU(63ab90, AuAny, AuW), {0x40f730, (void *)keen_gone}, AU(8dd6d0, AuAny, AuW), AU(4e4110, AuAny, AuW)}), {0x1310f90, 0x1313c60, 0x1313c64, 0x10edc40}, 3000},
            {0x7fcc30, reed_folder, nothing, wordy_texts(with(libraries, {search, searched, file_name, {0xbd0e90, (void *)reed_part}, {0x403e10, (void *)reed_with}, {0x7fbff0, (void *)reed_joined}, AU(bdbe70, AuAny, AuW, AuIn<1>)})), {0x130abe0}, 2000},
            {0x9ec8b0, reed_looks, nothing, wordy_texts({alloc, handle, {0x771dd0, (void *)&auc_assigned<0x771dd0>}, unlinked, {0x7b6180, (void *)reed_people}, {0x7b5010, (void *)reed_chosen}}), {0x130654c, 0x1306cd0}, 1000},
            {0x849730, reed_among, given_six, {AU(483ec0, AuMaybe<AU_C>, AuW), AU(80b9f0, AuNo, AuW, AuW), AUF(85f4f0, AuNo, AuW, AuW, AuW, AuW, AuW, AuW, AuB), AUF(85eee0, AuNo, AuW, AuW, AuW, AuW)}, {0x130b5c8, 0x1310f90, 0x130bbcc, 0x10edc70}, 5000},
            {0x5b4ff0, reed_train, nothing, wordy_texts({train_leaves, AU(59c7b0, AuAny, AuW), AU(59c810, AuAny, AuW), AU(59c870, AuAny, AuW), AU(5aa9d0, AuAny, AuW), AUC(425920, AuAny), AU(9fe2a0, AuAny, AuW, AuW), ends, AU(5aef00, AuAny, AuW), {0xddcf39, (void *)rpm_array_gone}, AU(5ab300, AuAny, AuW), {0x40f730, (void *)keen_gone}, AU(539c40, AuAny, AuW)}), {0x12f54e0}, 1000},
            {0xac1bf0, reed_pool, given_eleven, wordy_texts({AU(ac1b90, AuAt<AU_A>, AuW, AuW, AuW), AU(ab8f50, AuAt<AU_B>, AuW, AuW, AuW, AuW), AU(ab4430, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(aae2d0, AuAny, AuW, AuW), AU(abc990, AuNo, AuW, AuW, AuW), {0xa7ca50, (void *)&reed_made<0xa7ca50>}, AU(7cbf50, AuAny, AuW, AuIn<1>), gone_any}), {0x13ce3bc}, 3000},
            {0xb7aba0, reed_put_down, given, {AU(b7a620, AuAny, AuW), AU(b7a5a0, AuMaybe<AU_B>, AuW), AU(b7aad0, AuAny, AuW, AuW), {0x44eb70, (void *)&reed_made<0x44eb70, false>}, gone_any, AU(b47040, AuAny, AuW, AuW, AuB)}, {0x13ce968}, 3000},
            {0x7fc4a0, reed_stub, says, wordy_texts(with(libraries, {{0xbcfef0, (void *)h9d_wide}, {0x5cdf30, (void *)reed_track}})), {}, 1000},
            {0x719710, reed_tip, nothing, wordy_texts({{0x6bef60, (void *)&dawn_from<0x6bef60>}, {0x403ce0, (void *)due_after}, room, {0x6ae070, (void *)&keen_told<0x6ae070>}}), {0x130646c, 0x13063f0, 0x10ef718}, 1000},
            {0x7bcb20, reed_stub_shown, given, wordy_texts(with(libraries, with(joins, {AU(495720, AuSign, AuW, AuW)}))), {}, 500},
            {0x8ee9c0, reed_fireworks, nothing, {AU(4377e0, AuAny, AuW, AuH, AuIn<16>), {0xcd75c0, (void *)reed_eye}, AU(8ee400, AuAny, AuW)}, {0x10ed780, 0x1313ca8, 0x13d0db8, 0x1103c58, 0x14002fc, 0x1400304}, 500},
            {0xa44140, reed_scenarios, nothing, wordy_texts(with(joins, {hides, shows, {0xa53a90, (void *)&dawn_named<0xa53a90, U>}, {0x9bead0, (void *)&keen_told<0x9bead0>}, AU(a40680, AuAny, AuW), {0xa40630, (void *)reed_buttons}, {0xa40700, (void *)reed_button}, {0xa415f0, (void *)&dawn_from<0xa415f0>}, narrows, {0x41cab0, (void *)&keen_ref<0x41cab0>}, {0x41cb90, (void *)keen_ref_called}, ref_gone, AU(6b01e0, AuAny, AuW, AuW, AuW), AU(a47190, AuAny, AuW, AuW, AuW, AuW, AuIn<1>, AuW, AuW), AU(67a580, AuAny, AuW, AuW), AU(a40450, AuAny, AuW, AuW, AuW), AU(a432a0, AuAny, AuW)})), {0x134292c, 0x130340c, 0x13054dc, 0x1300da8, 0x1342900}, 2000},
            {0x9aec50, reed_object, given, wordy_texts({AU(9ae960, AuAny, AuW), {0xadff60, (void *)&reed_of_name<0xadff60>}, {0xaf73a0, (void *)&reed_of_name<0xaf73a0>}, handle, {0x9ac830, (void *)&reed_assigned<0x9ac830>}, {0x9ac8b0, (void *)&reed_assigned<0x9ac8b0>}, gone_any, AUC(9c5560, AuAny), {0x9c5d50, (void *)&keen_told<0x9c5d50>}, {0x5128c0, (void *)&reed_made<0x5128c0>}, AU(510890, AuAny, AuW, AuIn<1>), AU(9acb70, AuAny, AuW), AU(9ac930, AuAny, AuW)}), {0x13ce53c, 0x13ce638}, 1000},
            {0xb49100, reed_crates, [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; }, wordy_texts(with(libraries, with(joins, {{0xbd1550, (void *)reed_crate}, {0x44e2a0, (void *)&reed_in_library<0x44e2a0>}, {0xa65670, (void *)&reed_in_library_bytes<0xa65670>}, {0xbd14e0, (void *)reed_crate_kept}, prints, {0x864150, (void *)reed_measured}}))), {0x13ce9c0, 0x10f27e8, 0x10f2804, 0x10f2820, 0x10f283c, 0x10f2858, 0x10f2874, 0x10f2890, 0x10f28ac, 0x10f28c8, 0x10f28e4}, 300},
            {0x40d010, reed_moves, given_three, wordy_texts({prints, says_so, AU(cc6280, AuAny, AuW, AuW, AuW), AU(cc73a0, AuAny, AuW, AuW)}), {}, 2000},
            {0x5e3f00, reed_changed, given_four, wordy_texts({{0x5e29d0, (void *)reed_wanted}, {0x5dba20, (void *)reed_piece}, ends}), {0x12f5608}, 2000},
            {0x564af0, reed_car, nothing, wordy_texts({{0xcd5370, (void *)reed_same_name}, AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), narrows, AUC(496040, AuAny), {0x496610, (void *)re_file}, source_gone, {0x560c60, (void *)&reed_in_library_bytes<0x560c60>}, {0xbd14e0, (void *)reed_crate_kept}, ref_gone, handle, is_there, train_leaves, known, gone_any, AU(562520, AuAny, AuW, AuW, AuW), {0x475180, (void *)rpu_chance}, let_go}), {0x12f5544}, 3000},
            {0x8368d0, reed_style, nothing, wordy_texts({hides, shows, AUC(620d30, AuAt<AU_B>), AU(981700, AuNo, AuW), AU(bd14b0, AuAny, AuW, AuOut<13>), called, source_gone, ref_gone, {0x620c20, (void *)moss_may}}), {0x1310f90, 0x12f57d0}, 2000},
            {0xb3b230, reed_grown, nothing, wordy_texts({{0xb84390, (void *)reed_priced}, handle, {0x620470, (void *)moss_message}}), {0x13ce94c, 0x13d0168}, 1000},
            {0xa55200, reed_scores, nothing, wordy_texts(with(joins, {AU(a54720, AuAt<AU_A>, AuW, AuW, AuW, AuW, AuW), known, {0xc16d10, (void *)reed_files}, {0xa52740, (void *)&dawn_from<0xa52740>}, narrows, {0xa52b40, (void *)reed_score_path}, handle, {0x804d50, (void *)mild_written}, AU(a550e0, AuAny, AuW), AU(a53d70, AuAny, AuW, AuW)})), {}, 500},
            {0xa3aa10, reed_designs, nothing, wordy_texts(with(joins, {AU(673ac0, AuAny, AuW), {0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, narrows, search, searched, file_name, {0xbcfef0, (void *)reed_design_name}, AU(a39c90, AuAny, AuW, AuW, AuW, AuW), {0xa39e50, (void *)reed_design}, AU(677110, AuAny, AuW, AuW)})), {}, 2000},
            {0x7b6790, reed_swimwear, given, wordy_texts({AU(80a7f0, AuAny, AuW), AU(4a4950, AuAny, AuW), AUC(8839b0, AuAt<AU_B>), {0x4a3640, (void *)&dawn_named<0x4a3640, U>}, {0x4a3670, (void *)&dawn_named<0x4a3670, U, U>}, {0x4ade80, (void *)reed_stall}, AU(4a1880, AuAt<AU_D + 0x80>, AuW), {0x75a5d0, (void *)&dawn_named<0x75a5d0, U>}, {0x75a6a0, (void *)&dawn_named<0x75a6a0, U>}, any, {0x7618f0, (void *)reed_worn}}), {0x130ac24, 0x130ac28, 0x12f4b1c}, 5000},
            {0x9e2070, reed_rain, answers_of, wordy_texts(with(libraries, with(makers, {lookup, AUC(477680, AuAny), AU(8fc950, AuAny, AuW, AuOut<13>), {0x8fcd50, (void *)keen_ref_called}, AUC(638f80, AuUpTo<6>)}))), {0x1341860, 0x1341850, 0x10f0e60, 0x10f0e64, 0x10f0e68, 0x10f0e6c, 0x10f0e70, 0x10f0e74, 0x10f0e78, 0x10f0e7c, 0x10f0ea0, 0x10f0ea4, 0x10f0ea8, 0x10ec9e4, 0x13d0e04}, 500},
            {0x4ce150, reed_seat, answers_of, wordy_texts(with(joins, {AU(4cdf90, AuYes, AuW), number, AU(4c0850, AuAt<AU_A>, AuW), {0x4420e0, (void *)reed_in_words}, room})), {0x12f5544, 0x12f8754, 0x12f95a8, 0x12fe728, 0x12fdd18, 0x12fc2d8}, 1000},
            {0x7ff180, reed_stub, says, wordy_texts(with(libraries, {{0xbd0810, (void *)due_part}, {0x560c60, (void *)&reed_in_library_bytes<0x560c60>}})), {}, 1000},
            {0xc17070, reed_find, answers_two, wordy_texts({{0xbe84f0, (void *)reed_over}, {0xbd0e90, (void *)reed_part}, {0xc167c0, (void *)reed_begins}, AU(c55050, AuAny, AuW), {0xc54720, (void *)reed_closed}, {0x403e10, (void *)reed_with}, {0xc504c0, (void *)reed_no_file}}), {0x13e33a8}, 5000},
            {0x75abf0, reed_person, given, {AU(758b10, AuAny, AuW), AU(778e20, AuFloat, AuW, AuW), AU(773000, AuFloat, AuW, AuW), AUC(40da80, AuAt<AU_A>), AU(7cafc0, AuAny, AuW, AuW), AU(7d63e0, AuAny, AuW, AuW), {0x402c40, (void *)reed_white}, AUC(481560, AuAny), AU(481620, AuAny, AuW, AuIn<3>, AuW, AuW, AuW)}, {0x12f4c64, 0x1306550}, 2000},
            {0x5db4e0, reed_way, answers_four, {AU(bc51e0, AuAny, AuX), AU(847530, AuAny, AuW, AuW, AuX), AU(4efd40, AuAt<AU_B>, AuW), AU(4efd20, AuAt<AU_C>, AuW), {0x5dad90, (void *)reed_tried}, AU(5d0d60, AuAny, AuW, AuW, AuW)}, {0x12f5608}, 5000},
            {0x4d0490, reed_looked_from, says_of, {AU(501f80, AuAny, AuW, AuW), handle, {0x4b52d0, (void *)&reed_kept_same<0x4b52d0>}, unlinked, let_go, no_handle, {0x4ce0e0, (void *)reed_seat_at}, {0x4cfc30, (void *)reed_next_seat}, AU(4cf440, AuAny, AuW), AU(4cc470, AuSign, AuW, AuW, AuW), AUC(a63450, AuAt<AU_C>), AU(a62d60, AuAny, AuW, AuW), AU(cdb780, AuAny, AuX), AU(cdb7b0, AuAny, AuX, AuW, AuW)}, {0x12f5544, 0x13429a8}, 5000},
        });
    }
#endif
