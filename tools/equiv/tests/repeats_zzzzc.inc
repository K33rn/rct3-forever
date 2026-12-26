// Sixty-four more functions that ask what a thing refers to (forever/src/rewrite/repeats_zzzzc.cpp).
#if EQUIV_PART == 1
struct FernRef { U words[5]; };
static void fern_unlinked(const FernRef &one) { *(U *)(uintptr_t)one.words[3] = one.words[2], ((U *)(uintptr_t)one.words[2])[1] = one.words[3]; }
template <U AT> static U __thiscall fern_grown(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }   // (a list told how many it has)
static void fern_list_ref(Rng &r, U at, U id, U part, U k) { swift_ref(r, at, 0x14, part, id, k), quick_link(at - IC_SELF, k); }   // a reference with a part, in a list

static void fern_train(Rng &r) {   // (its piece is thing 0, that one's design thing 1)
    brief_fresh(r), due_of(r, IC_SELF, 0x130bbec, 0, 0x3c0, 0, true), due_of(r, BRIEF_THINGS, 0x130b5c8, 1, 0xa8, 1, true), *arena<U>(BRIEF_THINGS + 0x284) = r.next();
    for (U at : {0x98, 0xa0, 0xb0}) *arena<U>(AU_B + at) = (U)r.range(0, 4);
}
static U __thiscall fern_bone(U self, U **name) { return dev_note(0x7002303, self), nb_note(0x7002303, *name), dev_next() % 4 ? dev_next() % 50 : ~0u; }
static void fern_stall(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x130bbec, 0, 0x200, 0), due_of(r, BRIEF_THINGS, 0x130b5c8, 1, 0xa8, 1), *arena<U>(BRIEF_THINGS + 0x284) = ic_p(AU_A), rpq_table(AU_A + 8, swift_table(0), {{0, (void *)fern_bone}});
    ic_self(0x1b8) = ic_p(AU_B), ic_self(0x1bc) = (U)r.range(0, 1), ic_self(0x1c8) = r.next(), *arena<U>(AU_C + 4) = re_text(re_one_of(RE_WORDS))[3];
}
static void fern_moves(Rng &r) {
    fern_train(r), arena<U>(0x60)[0] = (U)r.range(0, 14), arena<U>(0x60)[1] = (U)r.range(-1, 2), ic_self(0x3dc) = (U)r.range(0, 5), ic_self(0x3e0) = (U)r.range(0, 2), ic_self(0x38c) = ic_p(AU_A), *arena<U>(AU_A) = (U)r.range(0, 12), ic_self(0x354) = (U)r.range(1, 3);
    *arena<float>(IC_SELF + 0x360) = r.range(0, 3) ? r.real(0, 20) : (float)r.range(0, 20), ic_self(0x284) = (U)r.range(-1, 16), ic_self(0x288) = (U)r.range(-1, 16), *arena<U>(AU_C) = ic_p(AU_C + 0x10), *arena<U>(AU_C + 0x10) = (U)r.range(0, 1);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x10c, 7002304, AuUpTo<14>, AuW)}), rpq_table(IC_SELF + 0x140, swift_table(1), {AUV(0x3c, 7002305, AuNo, AuW), AUV(0x5c, 7002306, AuNo, AuW)});
}
static void fern_queue(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x130646c, 0, 0x5c, 0), *arena<U>(BRIEF_THINGS + 0xcc) = ic_p(AU_A), *arena<U>(AU_A + 0xc) = r.range(0, 2) ? r.next() : 0, rpv_global(0x13d0e04) = r.next(); }
static U __thiscall fern_line(U all, const U *frame, U corners, const U *colour) { return h6_note<0x695e80>(all, frame[0], frame[1], frame[2], frame[3], corners, *colour), ic_p(AU_C + dev_next() % 8 * 0x40); }
static void fern_photo(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce570, 0, 0x10c, 0), *arena<U>(BRIEF_THINGS + 0x50) = (U)r.range(0, 6), *arena<U>(BRIEF_THINGS + 0x48) = ic_p(AU_A), *arena<U>(BRIEF_THINGS + 0x40) = ic_p(AU_B), au_floats(r, AU_B, AU_B + 0x40, 99); for (U i = 0; i < 8; i++) apt_byte(r, AU_A + i, 3); }
static void fern_stop(Rng &r) {
    brief_fresh(r), due_of(r, IC_SELF, 0x12f54e0, 1, 0x320, 0), rpv_global(0x130b5c8) = 0, swift_ref(r, AU_C, 0xa8, brief_thing(1), 0, 2), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = (U)r.range(-1, 9), ic_self(0x338) = r.range(0, 1) ? 10 : r.next(), ic_self(0x380) = (U)r.range(0, 5), ic_self(0x37c) = ic_p(AU_A);
    *arena<U>(AU_B + 8) = ic_p(AU_C), *arena<U>(BRIEF_THINGS + 0x284) = ic_p(AU_D), due_model(AU_D);
}
static U __thiscall fern_next_train(U *slot, const U *ref) { return auc_assigned<0x4b52d0>(slot, ref), slot[5] = dev_next() % 2 ? ic_p(AU_A) : brief_thing(0); }
static U __thiscall fern_car(U train, U which) { return h6_note<0x5a7300>(train, which), brief_thing(2 + dev_next() % 4); }
static void fern_seats(Rng &r) {
    brief_fresh(r), nt_handles(), due_of(r, IC_SELF, 0x12f5544, 1, 0x4c, 0, true), *arena<U>(BRIGHT_KEPT) = (r.next() & ~0xffu) | (U)(r.range(0, 9) != 0), *arena<U>(BRIEF_THINGS + 0x6b0) = (U)r.range(1, 4), *arena<U>(AU_A + 0x6b0) = (U)r.range(1, 4), *arena<U>(0x60) = (U)r.range(0, 1);
    ic_self(0x54) = (U)r.range(0, (int)*arena<U>(BRIEF_THINGS + 0x6b0) - 1), ic_self(0x58) = (U)r.range(0, 2), ic_self(0x5c) = (U)r.range(-1, 3), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0x13c, 7002307, AuYes, AuW)}), rpq_table(AU_A, swift_table(1), {AUV(0x13c, 7002307, AuYes, AuW)}), rpq_table(AU_B, swift_table(2), {AUV(0x30, 7002308, AuAny, AuW, AuW, AuW)}), rpq_table(IC_SELF + 4, swift_table(3), {AUV(0x14, 7002309, AuAny, AuW)});
    for (U k = 2; k < 6; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x60) = (const U[]){0x44, 0x33, 0x2d, 7, 8}[r.range(0, 4)], *arena<U>(BRIEF_THINGS + k * 0x200 + 0xc4) = (U)r.range(0, 3);
}
static U **__fastcall fern_thought(U **to, U what, U way, FernRef about, FernRef who, U when) { return h6_note<0x49bd10>(what, way, about.words[0], about.words[1], about.words[4] == (U)(uintptr_t)&about, who.words[0], who.words[1], when), fern_unlinked(about), fern_unlinked(who), *to = (U *)(uintptr_t)wordy_any(), to; }
static void fern_told_of(Rng &r) {
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = brief_thing(0), rpq_table(BRIEF_THINGS, swift_table(0), {{0x90, (void *)&due_name<0x7002310>}}), ic_self(0x19c) = ic_p(AU_A), *arena<U>(AU_A + 0xf8) = (U)(r.range(0, 5) ? 1 : r.range(0, 2)), ic_self(0x198) = (U)(r.range(0, 3) ? 1 : r.range(0, 2)), ic_self(0x180) = ic_p(AU_B), ic_self(0x188) = (U)r.range(0, 5), ic_self(0x184) = ic_self(0x188) + (U)r.range(0, 2);
    *arena<U>(BRIEF_THINGS + 0x27c) = (U)r.range(0, 3), *arena<U>(BRIEF_THINGS + 0x278) = ic_p(AU_D);
    for (U k = 0; k < 3; k++) calm_from(AU_D + k * 0x34 + 0x10, k);
}
static U __thiscall fern_side_kept(U *slot, const U *ref) { return h6_note<0x8156c0>(slot[0], slot[5], slot[7], ref[0], ref[5], ref[6] & 0xff), dev_note(0x8156c0, h6_at((void *)(uintptr_t)ref[1])), slot[5] = ic_p(AU_A), dev_next(); }
static U __thiscall fern_beside(U self, U way, U side, U *to, U none) { return h6_note<0x821020>(self, way, side, to[0], to[5], to[6] & 0xff, to[7], none), to[5] = ic_p(AU_B), to[7] = dev_next() % 4, (dev_next() & ~0xffu) | dev_next() % 2; }
static void fern_put(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x130b540) = 0, *arena<U>(0x60) = r.next(); }
static U __fastcall fern_view(uint8_t *view) { return dev_note(0xcd7bb0, 1), view[0x1a7] = dev_next() % 2, *(uint16_t *)(view + 0x1a4) = (uint16_t)(dev_next() & 0xff00), (U)(uintptr_t)view; }
static void fern_mark(Rng &r) { brief_fresh(r), ic_self(0x84) = wordy_any(), apt_byte(r, IC_SELF + 0x14c, 2), rpv_global(0x1311238) = r.next(), rpv_global(0x1311244) = r.next(); }
static U __thiscall fern_titled(U **to, U a, U b, U c) { return h6_note<0x6a39d0>(a, b, c), *to = (U *)(uintptr_t)wordy_any(), (U)(uintptr_t)to; }
static U __thiscall fern_row(U self, U none, U **title, U button, U how) { return h6_note<0x67be80>(self, none, button, how), nb_note(0x67be80, *title), self; }
static void fern_fences(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13d05fc) = 0, rpv_global(0x13d022c) = r.next(), rpv_global(0x12fdef4) = r.next(), rpv_global(0x12fc0c4) = r.next(), ic_self(0xec) = (U)r.range(0, 4), ic_self(0xe8) = ic_p(AU_A), *arena<U>(0x60) = brief_thing(6);
    for (U k = 0; k < 5; k++) swift_ref(r, AU_A + k * 0x20 + 4, 0x14, brief_thing(k), 0, k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x50) = ic_p(AU_C + k * 0x60), *arena<float>(AU_C + k * 0x60 + 0x50) = (float)(int)(k + (U)r.range(0, 2));
    *arena<U>(BRIEF_THINGS + 0xc50) = ic_p(AU_D + 0x100), *arena<float>(AU_D + 0x150) = (float)r.range(0, 5);
}
static void __stdcall fern_array(U all, U size, U many, U made, U gone) { h6_note<0xddcf99>(all, size, many, made, gone); }
static void fern_animal(Rng &r) {
    const U its = BRIEF_THINGS + 0x800;
    brief_fresh(r), nt_handles(), *arena<U>(0x60) = ic_p(its), due_of(r, its, 0x13ce3f8, 1, 0x190, 1, true), *arena<U>(BRIEF_THINGS + 0x2b4) = wordy_any(), glad_list(its + 0x1c4, AU_B, (U)r.range(0, 3), AU_C, 0x80), ic_self(0x24) = 0, *arena<U>(BRIGHT_KEPT) = ic_p(AU_D), rpv_global(0x13cde74) = 0;
    for (U k = 0; k < 3; k++) dawn_ref(AU_D + k * 0x18, k, k);
    for (U k = 0; k < 4; k++) dawn_ref(IC_SELF + 0x3c + k * 0x14, k + 3, k % 3), swift_ref(r, its + 0x214 + k * 0x1c, 0x14, brief_often(r) ? brief_thing(k + 10) : 0, 0, k + 2);
}
static U __thiscall fern_known(U *list, U many) { return h6_note<0xa8dfe0>((U)(uintptr_t)list, many), list[0] = *arena<U>(BRIGHT_KEPT), list[1] = many, dev_next(); }
static void fern_steps(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x1106e4c) = 0, rpv_global(0x1106e38) = r.next(), ic_self(0x48) = ic_p(AU_A), ic_self(0x4c) = (U)r.range(0, 3), due_list(r, AU_A, 0, 3, 0), ic_self(0x50) = ic_p(AU_B), ic_self(0x54) = (U)r.range(0, 3);
    for (U k = 0; k < 3; k++) swift_ref(r, AU_B + k * 0x1c, 0x14, brief_thing(k + 3), 0, k + 3);
}
static U __fastcall fern_from(U self) { return dev_note(0xbe40b0, self), *arena<U>(AU_A); }
static U __fastcall fern_size(U self) { return dev_note(0xbe4030, self), *arena<U>(AU_A + 4); }
static U __thiscall fern_read(const uint8_t *self, uint8_t *to, U bytes) {   // (letters of every kind, or a long word)
    static const char KINDS[] = "{}/*\" \t\n\r/*{}\"/";
    const bool is_wide = self[0x820] == 0, is_long = *arena<U>(AU_A + 8) != 0;
    const U many = is_wide ? bytes / 2 : bytes;
    dev_note(0xbe5020, bytes), *arena<U>(AU_A) += many;
    for (U i = 0; i < many; i++) {
        const U pick = dev_next();
        const uint16_t letter = is_long || pick % 3 ? (uint16_t)('a' + pick / 3 % 26) : is_wide && pick % 11 == 0 ? (uint16_t)0x120 : pick % 13 == 0 ? (uint16_t)0xe9 : (uint16_t)KINDS[pick / 3 % 15];
        if (is_wide) ((uint16_t *)to)[i] = letter; else to[i] = (uint8_t)letter;
    }
    return dev_next();
}
static U __thiscall fern_letter(U text, U which) { return h6_note<0x401110>(text, which), ic_p(AU_B + which % 0x400 * 2); }
static void fern_words(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.next(), *arena<U>(AU_A) = (U)r.range(0, 9), *arena<U>(AU_A + 8) = r.range(0, 7) == 0, *arena<U>(AU_A + 4) = *arena<U>(AU_A) + (U)(*arena<U>(AU_A + 8) ? r.range(0x3f0, 0x900) : r.range(0, 9) ? r.range(0, 60) : 0);
    ic_self(0x818) = (U)(r.range(0, 1) ? r.range(0, 1) : r.range(0, 7)), ic_self(0x81c) = (U)r.range(0, 5), apt_byte(r, IC_SELF + 0x820, 1), ic_self(0x810) = (U)r.range(0, 12), ic_self(0x814) = ic_self(0x810);
}
static void fern_pools(Rng &r) {
    const int first = r.range(0, 4), last = first + r.range(0, 3);
    brief_fresh(r), nt_handles(), rpv_global(0x13ce3d8) = 0, ic_self(0x1c) = (U)first, ic_self(0x20) = (U)last, ic_self(0x24) = ic_p(AU_A), arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = (U)r.range(first - 3, last + 3);
    for (U k = 0; k < 8; k++) fern_list_ref(r, AU_A + k * 0x1c, 0, brief_thing(k % 6), k);
}
static void fern_shown(Rng &r) {
    const U to = BRIEF_THINGS + 0x800, many = (U)r.range(0, 3);
    brief_fresh(r), nt_handles(), rpv_global(0x1341548) = 0, *arena<U>(0x60) = ic_p(to), ic_self(0x58) = ic_self(0xd0) = many, ic_self(0x54) = ic_p(AU_A), *arena<U>(to + 0x54) = ic_p(AU_C), *arena<U>(to + 0xcc) = ic_p(AU_D + 0x100);
    for (U at : {0x5c, 0xc8}) ic_self(at) = wordy_any(), *arena<U>(to + at) = r.range(0, 3) ? wordy_any() : ic_self(at);
    for (U k = 0; k < 3; k++) steady_family(AU_B + k * 0x80, 0, r.range(0, 3) != 0), *arena<U>(AU_A + k * 0x14 + 4) = ic_p(AU_D + k * 0x10), *arena<U>(AU_D + k * 0x10 + 0xc) = r.range(0, 5) ? ic_p(AU_B + k * 0x80) : 0, dawn_ref(AU_C + k * 0x14, k, k), *arena<U>(0x1c00c + k * 0x40) = r.range(0, 5) ? ic_p(AU_B + k * 0x80) : 0;
}
static void fern_page(Rng &r) { brief_fresh(r), rpv_global(0x12f841c) = r.next(), rpv_global(0x12f8420) = r.range(0, 1) ? ic_p(IC_SELF) : r.next(), ic_self(0x144) = r.range(0, 1) ? ic_p(AU_A) : 0, ic_self(0x130) = wordy_any(), rpq_table(AU_A, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)}); }

static void fern_listed(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(AU_A), *arena<U>(AU_A + 0x48) = r.range(0, 2) ? ic_p(AU_B) : 0; }
static U __stdcall fern_clock() { return dev_note(0x7002311, 1), dev_next(); }
static void fern_counts(Rng &r) { brief_fresh(r), rpv_global(0xf26420) = (U)(uintptr_t)fern_clock; }
static void fern_deleted(Rng &r) {
    brief_fresh(r), nt_handles(), rpv_global(0x13ce704) = 0, ic_self(0x60) = ic_p(AU_A), *arena<U>(0x60) = (U)r.range(0, 2);
    for (U k = 0; k < 3; k++) fern_list_ref(r, AU_A + k * 0x1c, 0, brief_often(r) ? brief_thing(k) : 0, k), rpq_table(BRIEF_THINGS + k * 0x200, swift_table(0), {AUV(0, 7002245, AuAny, AuW, AuW)});
}
static void fern_sellers(Rng &r) { brief_fresh(r), rpv_global(0x13427cc) = 0, glad_list(IC_SELF + 0x220, AU_A, (U)r.range(0, 4), AU_C, 0x20), *arena<U>(0x60) = (U)r.range(0, 4); for (U k = 0; k < 5; k++) swift_ref(r, AU_C + k * 0x20, 0x14, brief_thing(k), 0, k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x58) = (U)r.range(0, 4); }
static void fern_costs(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce94c, 0, 0x54, 0, true), *arena<U>(BRIEF_THINGS + 0x54) = ic_p(AU_A), *arena<U>(AU_A + 0x28) = ic_p(AU_B); }
static void fern_rests(Rng &r) {
    brief_fresh(r), apt_linked(IC_SELF + 0x74), rpv_global(0x10f3310) = ic_p(AU_A), rpv_global(0x10f32f8) = ic_p(AU_C), *arena<U>(AU_A) = ic_p(AU_B), *arena<U>(AU_C) = ic_p(AU_D), apt_byte(r, IC_SELF + 0x70, 1), apt_byte(r, BRIEF_THINGS + 0x134, 1), rpq_table(BRIEF_THINGS, swift_table(0), {AUV(0xec, 7002312, AuAny, AuW, AuW)});
    rpv_global(0x13e6d00) = arena<uint8_t>(IC_SELF + 0x70)[0] || r.range(0, 1) ? ic_p(BRIEF_THINGS) : 0;
}
static void fern_name(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), rpq_table(IC_SELF + 0x50, swift_table(0), {{0, (void *)&due_name<0x7002313>}}); }
static U __thiscall fern_differs(const uint8_t *how, U word, U **text) { return dev_note(0xcd5640, *how), dev_note(0xcd5640, word), nb_note(0xcd5640, *text), dev_next() % 12; }
static U __thiscall fern_reads(U self, U **path, U how) { return h6_note<0xbd15a0>(self, how), re_note_bytes(0xbd15a0, *path), dev_next(); }
static U __thiscall fern_kind(U piece) { return dev_note(0x7002314, piece), ic_p(AU_A + (piece - ic_p(BRIEF_THINGS)) / 0x200 * 0x100); }
static U __fastcall fern_last(U ride) { return dev_note(0x5d4f70, ride), brief_thing(dev_next() % 5); }
static void fern_station(Rng &r) {
    brief_fresh(r), rpv_global(0x12f5608) = 0;
    for (U k = 0; k < 4; k++) {
        const U piece = BRIEF_THINGS + k * 0x200, kind = AU_A + k * 0x100;
        swift_ref(r, piece, 0x16c, k < 3 && r.range(0, 7) ? brief_thing(k + 1) : 0, 0, k), rpq_table(piece + 0x40, swift_table(0), {{0x94, (void *)fern_kind}}), *arena<U>(kind + 0x18) = r.range(0, 7) ? r.next() | 0x400000 : r.next(), *arena<U>(kind + 0xe4) = (U)r.range(r.range(0, 5) ? 2 : -1, 4), *arena<U>(kind + 0xe8) = r.range(0, 7) ? ic_p(AU_C + k * 0x20) : 0;
        *arena<U>(AU_C + k * 0x20) = (U)r.range(0, 99), *arena<float>(AU_C + k * 0x20 + 0xc) = r.real(-9, 99), apt_byte(r, AU_C + k * 0x20 + 8, 1);
    }
}
static U __thiscall fern_query(U *query, U a, U b, U c, U d) { h6_note<0xac7150>(a, b, c, d); for (U i = 0; i < 0x12; i++) query[i] = dev_next(); return (U)(uintptr_t)query; }
static U __thiscall fern_answers(U mesh, U what, U *query) { h6_note<0xad7b80>(mesh, what), dev_note(0xad7b80, query[0]); for (U i = 0; i < 0x12; i++) dev_note(0xad7b80, query[i]); return query[0x10] = dev_next(), dev_next(); }
template <U KEPT> static void fern_mesh(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce450, 0, KEPT, 0), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = r.next(); }
static U __thiscall fern_found_at(U **text, const char *what, U from) { return nb_note(0xbd0960, *text), ra_letters(0xbd0960, what), dev_note(0xbd0960, from), dev_next() % 9; }
static void fern_effect(Rng &r) { brief_fresh(r), *arena<U>(0x60) = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), rpq_table(IC_SELF - 0x154, swift_table(0), {AUV(0xe4, 7002315, AuAny, AuW)}); }
static void fern_leaves(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f50d4, 0, 0xd4, 0), *arena<U>(BRIEF_THINGS + 0xef4) = ic_p(AU_A), *arena<U>(AU_A + 0xb0) = (U)r.range(-2, 1), *arena<U>(0x60) = ic_p(AU_B), rpq_table(AU_B + 0x40, swift_table(0), {AUV(0x94, 7002316, AuAt<AU_C>, AuW)}), *arena<U>(AU_C + 0x10) = (U)r.range(0x52, 0x55); }
static void fern_leaving(Rng &r) {
    fern_train(r), apt_args(r), ic_self(0xa8) = ic_p(AU_A), *arena<U>(AU_A + 0x30) &= r.range(0, 5) ? ~0x10u : ~0u, ic_self(0xe4) = (r.next() & ~0x4400u) | (U)(r.range(0, 2) ? 0x400 : 0) | (U)(r.range(0, 2) ? 0 : 0x4000), ic_self(0x294) = ic_p(AU_C), *arena<U>(AU_C + 4) = (U)r.range(0x18, 0x1a);
}
static void fern_eats(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce834, 0, 0xac, 0, true), apt_byte(r, BRIEF_THINGS + 0xe1, 1), apt_byte(r, IC_SELF + 0xe0, 1), apt_args(r), rpq_table(AU_B, swift_table(0), {AUV(0x50, 7002317, AuAny, AuW, AuW)}); }
static void fern_left(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce968, 1, 0x90, 0), rpv_global(0x13d00a4) = 0, steady_family(AU_A, 0, r.range(0, 3) != 0), apt_args(r); }
static void fern_back(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x1306920, 0, 0xec, 0), arena<U>(0x60)[0] = r.range(0, 5) ? 0x31a955 : r.next(), arena<U>(0x60)[1] = ic_p(AU_A), ic_self(0x100) = r.range(0, 5) ? ic_p(AU_A) : r.next(), rpq_table(AU_B + 0x40, swift_table(0), {AUV(0xc, 7002318, AuAny, AuW, AuIn<3>)}); }
template <U AT, U SLOT> static void fern_named(Rng &r) { brief_fresh(r); for (U at : {(U)IC_SELF, (U)AU_A}) rpq_table(at + AT, swift_table(0), {{SLOT, (void *)&due_name<0x7002319>}}); }
static void fern_marked(Rng &r) { brief_fresh(r), apt_args(r), rpv_global(0x12f55f0) = (r.next() & ~0xffu) | (U)(r.range(0, 5) != 0), ic_self(0x26c) = (U)r.range(-1, 5), due_of(r, IC_SELF, 0x130b5c8, 0, 0xa8, 0), *arena<U>(BRIEF_THINGS + 0x84) = ic_p(AU_A), due_model(AU_A); }
static void fern_vet(Rng &r) { brief_fresh(r), apt_args(r), rpv_global(0x1305dd8) = (U)r.range(0, 1) * r.next(), due_of(r, IC_SELF, 0x13d0188, 0, 0xf4, 0), ic_self(0x74) = ic_p(AU_A); }
static void fern_shapes(Rng &r) { brief_fresh(r), rpv_global(0x13d0a40) = (r.next() & ~1u) | (U)(r.range(0, 3) == 0); for (U at : {0x13d0944, 0x13d0960, 0x13d0984, 0x13d0988, 0x13d098c, 0x13d0990}) rpv_global(at) = r.next(); }
template <U HANDLE> static void fern_stands(Rng &r) { brief_fresh(r), rpv_global(0x1306c2c) = 0, *arena<U>(0x60) = r.next(), ic_self(HANDLE) = ic_p(AU_A), *arena<U>(AU_A + 0xc) = ic_p(AU_B), steady_family(AU_B, 0, true); }
static void fern_looks(Rng &r) { brief_fresh(r), rpv_global(0x1310f90) = 0, rpv_global(0x12f83f0) = r.next(), *arena<U>(0x60) = ic_p(AU_B), glad_list(IC_SELF + 0x130, AU_A, (U)r.range(0, 4), BRIEF_THINGS, 0x200); for (U k = 0; k < 5; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0x190, r.range(0, 1) ? ic_p(AU_B) : r.range(0, 1) ? ic_p(AU_D) : 0, 0, k); }
static void fern_renamed(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x130b478, 0, 0x18, 0), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), arena<U>(0x60)[1] = r.next(); }
static void fern_begins(Rng &r) { brief_fresh(r), rpv_global(0x13ceabc) = 0, rpv_global(0x13ce74c) = 1, ic_self(0x84) = ic_p(AU_A), *arena<U>(AU_A + 0xc) = r.range(0, 5) ? ic_p(AU_B) : 0, steady_family(AU_B, 0, r.range(0, 2) != 0), *arena<U>(AU_B + 0x44) = r.range(0, 1) ? ic_p(AU_B + 0x60) : 0, apt_byte(r, IC_SELF + 0x7c, 1); }
static void fern_boards(Rng &r) {
    fern_leaving(r), arena<U>(0x60)[0] = (U)r.range(0, 9), ic_self(0x370) = (U)r.range(4, 20), ic_self(0x394) = (U)r.range(1, 4), ic_self(0x358) = ic_p(AU_D), ic_self(0x354) = r.range(0, 3) ? 0 : r.next(), *arena<U>(AU_B + 0xb4) = ic_p(AU_C);
    for (U i = 0; i < 0x20; i++) *arena<U>(AU_D + i * 4) = (U)r.range(0, 1), *arena<U>(AU_C + i * 4) = (U)r.range(0, 4);
}
static void fern_riders(Rng &r) { brief_fresh(r), rpv_global(0x12f50d4) = 0, ic_self(0xc4) = (U)r.range(0, 3), ic_self(0xc0) = ic_p(AU_A), due_list(r, AU_A, 0, 3, 0); }
static void fern_brakes(Rng &r) { fern_riders(r), ic_self(0x60) = (U)r.range(0x15, 0x16), *arena<U>(0x60) = (U)r.range(0, 2); }
static void fern_turned(Rng &r) { fern_riders(r), apt_byte(r, IC_SELF + 0xb8, 1); }
static void fern_at_stop(Rng &r) { fern_riders(r), ic_self(0x228) = (U)r.range(0, 3), *arena<U>(AU_C + 0x154) = ic_p(AU_D), au_floats(r, AU_D, AU_D + 0x90, 99); }
static void fern_goes(Rng &r) { fern_riders(r), ic_self(0x308) = r.range(0, 5) ? ~1u : (U)r.range(-1, 4); }
static void fern_pieces(Rng &r) {
    const U what = BRIEF_THINGS + 0x800;
    brief_fresh(r), rpv_global(0x12f5608) = 0, glad_list(IC_SELF, AU_A, (U)r.range(0, 4), AU_C, 0x40), ic_self(0x1c) = r.range(0, 7) ? brief_thing(0) : 0, *arena<U>(0x60) = ic_p(what);
    for (U at : {0x9c, 0xa0, 0xa4, 0xa8}) *arena<U>(what + at) = r.range(0, 4) != 0;
    for (U k = 0; k < 5; k++) for (U at : {0x24, 0x28, 0x2c}) *arena<U>(AU_C + k * 0x40 + at) = r.range(0, 4) != 0;
    for (U k = 0; k < 5; k++) *arena<U>(AU_C + k * 0x40 + 8) = ic_p(AU_D + k * 8), *arena<U>(AU_D + k * 8 + 4) = r.range(0, 4) != 0;
    for (U k = 0; k < 4; k++) swift_ref(r, BRIEF_THINGS + k * 0x200, 0x16c, k < 3 && r.range(0, 7) ? brief_thing(k + 1) : 0, 0, k);
}
static void fern_taken_out(Rng &r) { brief_fresh(r), rpv_global(0x1341548) = 0, swift_ref(r, AU_A, 0x18, brief_often(r) ? brief_thing(0) : 0, 0, 0), due_of(r, IC_SELF, 0x1341524, 1, 0x34, 1), *arena<U>(0x60) = ic_p(AU_A), ic_self(0x4c) = ic_p(AU_B), ic_self(0x50) = (U)r.range(0, 5); for (U k = 0; k < 6; k++) if (r.range(0, 3) == 0) *arena<U>(AU_B + k * 4) = ic_p(AU_A); }
static U __thiscall fern_carried(U self, U place) { return h6_note<0x783750>(self, place), dev_next() % 4 ? ic_p(AU_A + dev_next() % 2 * 0x100) : 0; }
static void fern_hands(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x130694c, 0, 0x330, 0), *arena<U>(AU_A + 0xa0) = ic_p(AU_C), *arena<U>(AU_A + 0x1a0) = r.range(0, 1) ? ic_p(AU_D) : 0; }
static void fern_emptied(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f54e0, 0, 0x374, 0), ic_self(0x6b0) = (U)r.range(0, 3), ic_self(0x6ac) = ic_p(AU_A); }
static void fern_files(Rng &r) { brief_fresh(r), rpv_global(0x13d0df0) = r.next(), rpv_global(0x13d0df8) = wordy_any(); }
static void fern_shop(Rng &r) { brief_fresh(r), rpv_global(0x134288c) = 0, apt_args(r), ic_self(0x2c) = wordy_any(), ic_self(0x20) = ic_p(AU_A), *arena<U>(AU_A) = ic_p(AU_B), swift_ref(r, AU_B, 0x2c, brief_often(r) ? brief_thing(0) : 0, 0, 0); }
static void fern_count(Rng &r) { brief_fresh(r), rpv_global(0x12f537c) = 0, ic_self(0x6b0) = (U)r.range(0, 4), ic_self(0x6ac) = ic_p(AU_A), due_list(r, AU_A, 0, 4, 0); }
static void fern_tool(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x12f5608, 0, 0x114, 0); }
static void fern_effect_ends(Rng &r) { brief_fresh(r), nt_handles(), rpv_global(0x134180c) = r.next(), dawn_ref(IC_SELF + 0x5c, 0, 0); }
static void fern_group(Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x1306c44, 1, 0x52c, 0), rpv_global(0x1306920) = 0, *arena<U>(0x60) = r.next(), ic_self(0x4f0) = ic_p(AU_A), *arena<U>(AU_A + 0xc) = r.range(0, 5) ? ic_p(AU_B) : 0, steady_family(AU_B, 0, r.range(0, 3) != 0); }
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
        const auto by_two = [](void *fn) { return ((U(__fastcall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_A)); };
        const auto adds = [](void *fn) { return h6_v(((float(__fastcall *)(void *))fn)(AU_SELF)); };
        const std::pair<U, void *> wrong = {0x468450, (void *)swift_said}, prints = {0xddcdb5, (void *)rf_print}, looks = AU(846ae0, AuAt<AU_B>, AuW), move = AU(4ab750, AuUpTo<9>, AuW), titled = {0xbdb590, (void *)&dawn_from<0xbdb590>}, narrows = {0xbd01c0, (void *)quick_narrowed};
        const std::pair<U, void *> task = AU(b7a5a0, AuAny, AuW), told = AU(b47380, AuAny, AuW, AuW), makes = AUF(b7e830, AuAt<AU_B>, AuW, AuB), ended = {0x800940, (void *)&re_struct_gone<0x800940>};
        au_tests({
            {0x5912c0, fern_stall, nothing, wordy_texts({AU(5902a0, AuAny, AuW, AuW), AU(bb5160, AuAt<AU_C>, AuW), prints, wrong}), {0x130bbec, 0x130b5c8}, 1000},
            {0x4afa30, fern_moves, given_two, {looks, move, AU(869950, AuAny, AuW, AuW, AuW), AU(532e30, AuAny, AuW, AuW), AU(557bc0, AuAt<AU_C>, AuW), AU(52f860, AuUpTo<14>, AuW, AuW)}, {0x130bbec, 0x130b5c8}, 5000},
            {0x738d10, fern_queue, nothing, wordy_texts({alloc, room, titled, prints, wrong, lookup, AU(cc1f30, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}), {0x130646c, 0x13d0e04}, 1000},
            {0xae2100, fern_photo, nothing, {AU(6ace50, AuAny, AuW), AUC(402f70, AuAny), AU(694fb0, AuAny, AuW, AuIn<4>, AuIn<4>), {0x695e80, (void *)fern_line}}, {0x13ce570}, 2000},
            {0x5a93f0, fern_stop, answers_two, wordy_texts({AU(4d45c0, AuUpTo<6>, AuW), AUF(4d44f0, AuAny, AuOutW<3>, AuW, AuW), AU(5a7300, AuAny, AuW, AuW), AU(561240, AuAny, AuW, AuW), AU(50e6a0, AuAny, AuW, AuOut<16>, AuW), AU(59c8a0, AuUpTo<6>, AuW), AU(59c8d0, AuAt<AU_B>, AuW, AuW), looks, titled, prints, wrong}), {0x12f54e0, 0x130b5c8}, 5000},
            {0x4cfc30, fern_seats, given, {{0x4cdf90, (void *)&steady_same<0x4cdf90>}, AU(4cf2a0, AuAny, AuW, AuW, AuW), handle, unlinked, {0x4b52d0, (void *)fern_next_train}, {0x5a7300, (void *)fern_car}, AU(561240, AuAt<AU_B>, AuW, AuW), AU(50e6d0, AuUpTo<5>, AuW), AU(4ce0e0, AuAny, AuW), AU(503ab0, AuAny, AuW)}, {0x12f5544}, 5000},
            {0x7884b0, fern_told_of, given, wordy_texts(with(joins, {alloc, AU(789e20, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(787dc0, AuAny, AuW, AuW), {0x788270, (void *)&dawn_told<0x788270, U>}, AU(49b2b0, AuNo, AuW), {0x49bd10, (void *)fern_thought}, no_handle})), {}, 3000},
            {0x816cb0, fern_put, given, {AU(816100, AuAny, AuW, AuW), AU(81f4d0, AuAt<AU_A>, AuW), handle, unlinked, {0x8156c0, (void *)fern_side_kept}, let_go, any, AU(8211f0, AuYes, AuW, AuW, AuW, AuW, AuW, AuW), {0x821020, (void *)fern_beside}}, {0x130b540}, 2000},
            {0x8b0f00, fern_mark, nothing, wordy_texts(with(joins, {{0xbcdfc0, (void *)re_alloc}, AU(833890, AuAny, AuW), AU(cdee80, AuAny, AuW, AuW), same, number, room, {0xcd7bb0, (void *)fern_view}, AU(8b07b0, AuAny, AuW)})), {0x1311238, 0x1311244}, 1000},
            {0xb963f0, fern_fences, given, wordy_texts(with(joins, {alloc, {0xb959c0, (void *)&fern_grown<0xb959c0>}, {0xb956f0, (void *)&auc_assigned<0xb956f0>}, {0x6a39d0, (void *)fern_titled}, {0x67be80, (void *)fern_row}, {0x6bef60, (void *)&dawn_from<0x6bef60>}, {0xba52d0, (void *)&due_name<0xba52d0>}, {0x6ae070, (void *)&keen_told<0x6ae070>}, AU(67b3c0, AuAny, AuW, AuW, AuW), AU(67a7a0, AuAny, AuW, AuW), AU(67b710, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), handle, let_go})), {0x13d05fc, 0x13d022c, 0x12fdef4, 0x12fc0c4}, 2000},
            {0xa8e130, fern_animal, answers_of, wordy_texts({{0xddcf99, (void *)fern_array}, {0xa8dfe0, (void *)fern_known}, AU(833850, AuAny, AuW), AU(827eb0, AuAny, AuW), AU(4c02f0, AuAny, AuW), handle, no_handle, let_go}), {0x13ce3f8, 0x13cde74}, 1000},
            {0x4627a0, fern_steps, nothing, {alloc, AU(460de0, AuAny, AuW, AuW), known, {0x461260, (void *)&fern_grown<0x461260>}, AU(45efb0, AuFirst, AuW, AuW, AuW, AuW), {0x4603c0, (void *)&auc_assigned<0x4603c0>}, handle, let_go}, {0x1106e4c, 0x1106e38}, 1000},
            {0x497300, fern_words, answers_of, {{0xbe40b0, (void *)fern_from}, {0xbe4030, (void *)fern_size}, {0xbe5020, (void *)fern_read}, AU(497240, AuAny, AuW), AU(bd0080, AuAny, AuW, AuW), {0x401110, (void *)fern_letter}}, {}, 10000},
            {0xaa1210, fern_pools, given_two, {AU(aa10a0, AuAny, AuW, AuW), {0xa9a440, (void *)&auc_assigned<0xa9a440>}, handle, no_handle, let_go}, {0x13ce3d8}, 2000},
            {0x9ca400, fern_shown, answers_of, wordy_texts({AU(5501e0, AuAny, AuW, AuW), AU(9cd440, AuAny, AuW), {0x9c6490, (void *)&fern_grown<0x9c6490>}, AU(9cbb30, AuAny, AuW), AU(9cbc50, AuAny, AuW, AuW), handle, let_go}), {0x1341548}, 1000},
            {0x683ce0, fern_page, nothing, wordy_texts({{0xbd36c0, (void *)&re_struct_gone<0xbd36c0>}, AU(6835a0, AuAny, AuW), unlistened, AU(45cc90, AuAny, AuW)}), {0x12f841c, 0x12f8420}, 500},
            {0xb12070, fern_listed, given, wordy_texts({{0xb10f80, (void *)&due_name<0xb10f80>}, narrows, {0xb11c70, (void *)&keen_told_bytes<0xb11c70>}}), {}, 500},
            {0xa9ff20, [](Rng &r) { brief_fresh(r), due_of(r, IC_SELF, 0x13ce3d8, 0, 0x30, 0); }, nothing, {AU(abe8f0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13ce3d8}, 500},
            {0xdf7d80, fern_counts, nothing, {}, {0xf26420}, 200},
            {0xb891a0, fern_deleted, given, {let_go, no_handle}, {0x13ce704}, 1000},
            {0x591e60, fern_sellers, answers_of, {}, {0x13427cc}, 1000},
            {0xb36820, fern_costs, nothing, {AU(b34740, AuAny, AuW), AU(b346b0, AuAny, AuW)}, {0x13ce94c}, 300},
            {0xc66100, fern_rests, nothing, {}, {0x10f3310, 0x10f32f8, 0x13e6d00}, 1000},
            {0xb87370, fern_name, given, wordy_texts({{0xcd23a0, (void *)due_put}}), {}, 300},
            {0x4aa4f0, [](Rng &r) { fern_train(r), *arena<U>(0x60) = (U)r.range(0, 5); }, answers_of, {looks}, {0x130bbec}, 1000},
            {0xcdf110, [](Rng &r) { brief_fresh(r), *arena<U>(0x60) = wordy_any(); }, [](void *fn) { return ((U(__stdcall *)(U))fn)(*arena<U>(0x60)); }, wordy_texts({{0xcd5640, (void *)fern_differs}}), {}, 500},
            {0x5cdf30, fern_renamed, answers_two, wordy_texts(with(joins, {narrows, {0xbd15a0, (void *)fern_reads}})), {}, 300},
            {0x58b3b0, fern_station, adds, {AU(5d4f10, AuMaybe<BRIEF_THINGS>, AuW), {0x5d4f70, (void *)fern_last}}, {0x12f5608}, 3000},
            {0x58b2e0, fern_station, answers, {AU(5d4f10, AuMaybe<BRIEF_THINGS>, AuW), {0x5d4f70, (void *)fern_last}}, {0x12f5608}, 3000},
            {0xaf4aa0, fern_mesh<0x94>, answers_two, {{0xac7150, (void *)fern_query}, {0xad7b80, (void *)fern_answers}, ended}, {0x13ce450}, 300},
            {0xad8aa0, fern_mesh<0x8c>, answers_two, {{0xac7150, (void *)fern_query}, {0xad7b80, (void *)fern_answers}, ended}, {0x13ce450}, 300},
            {0x57bb10, fern_effect, given, wordy_texts(with(joins, {{0xbd0960, (void *)fern_found_at}, {0xbd0810, (void *)due_part}, {0x57bbf0, (void *)&keen_told<0x57bbf0>}})), {}, 300},
            {0x52c7c0, fern_leaves, answers_of, {AU(510d30, AuAny, AuW), AU(560f80, AuAt<BRIEF_THINGS + 0x800>, AuW)}, {0x12f50d4}, 1000},
            {0x4afef0, fern_leaving, answers_of, {looks, move, AU(4afdd0, AuAny, AuW, AuW, AuW)}, {0x130bbec}, 1000},
            {0x4affc0, fern_leaving, answers_of, {looks, move, AU(4afdd0, AuAny, AuW, AuW, AuW), AU(4acf80, AuAny, AuW, AuW, AuW)}, {0x130bbec}, 1000},
            {0xb21d30, fern_eats, given, {makes, task, told}, {0x13ce834}, 500},
            {0xb21de0, fern_left, given, {AU(b44da0, AuMaybe<AU_A>, AuW), AU(b7bc40, AuAny, AuW), makes, task, told}, {0x13ce968, 0x13d00a4}, 1000},
            {0x64b580, fern_back, says_two, {AU(773710, AuAt<AU_B>, AuW, AuW)}, {0x1306920}, 500},
            {0x7f11a0, fern_named<0, 0x90>, by_two, wordy_texts({same}), {}, 300},
            {0x7f10e0, fern_named<0x48, 0>, by_two, wordy_texts({same}), {}, 300},
            {0x5c1410, fern_marked, given, {AUC(481560, AuAny), AU(481d40, AuAny, AuW, AuIn<16>, AuW)}, {0x12f55f0, 0x130b5c8}, 1000},
            {0xb8de50, fern_vet, given_two, {AUC(6c1da0, AuAny), AU(6bce00, AuYes, AuW, AuW, AuW, AuW, AuW), AUF(b10430, AuAny, AuW, AuW), AU(b87eb0, AuAny, AuW), AU(b8c730, AuAny, AuW, AuW, AuW, AuW, AuW)}, {0x1305dd8, 0x13d0188}, 500},
            {0xbc0e70, fern_shapes, [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; }, {AU(c1adf0, AuAny, AuW), AUC(ddc870, AuAny, AuW)}, {0x13d0a40, 0x13d0944, 0x13d0960, 0x13d0984, 0x13d0988, 0x13d098c, 0x13d0990}, 300},
            {0x4d1ab0, fern_stands<0x58>, given, {}, {0x1306c2c}, 300},
            {0x834a90, fern_stands<0x5c>, nothing, {}, {0x1306c2c}, 300},
            {0x86ee40, fern_looks, given, {AU(6809f0, AuAny, AuW, AuW, AuW)}, {0x1310f90, 0x12f83f0}, 1000},
            {0x81c7f0, [](Rng &r) { fern_renamed(r), std::swap(arena<U>(0x60)[0], arena<U>(0x60)[1]); }, given_two, wordy_texts({{0x81bb00, (void *)&rpq_with_text<0x81bb00>}}), {0x130b478}, 300},
            {0xb13ea0, fern_begins, nothing, {AU(b13700, AuAny, AuW, AuW, AuW), task, AU(b12c20, AuAny, AuX, AuW, AuW)}, {0x13ceabc, 0x13ce74c}, 1000},
            {0x4ab7e0, fern_boards, says_two, {looks, move}, {0x130bbec}, 3000},
            {0x562eb0, fern_brakes, given, {AU(525a50, AuAny, AuW, AuW)}, {0x12f50d4}, 1000},
            {0x563870, fern_turned, nothing, {AU(50bd80, AuAny, AuW)}, {0x12f50d4}, 500},
            {0x569e50, fern_at_stop, nothing, {AU(564420, AuAt<AU_C>, AuW), AU(5173d0, AuAny, AuW)}, {0x12f50d4}, 1000},
            {0x9bd170, fern_taken_out, given, {AU(9ca2d0, AuAny, AuW, AuW), AU(9bc1b0, AuAny, AuW, AuW)}, {0x1341548, 0x1341524}, 1000},
            {0x7caf00, fern_hands, nothing, {{0x783750, (void *)fern_carried}}, {0x130694c}, 1000},
            {0x5b0370, fern_emptied, nothing, {AU(4c1740, AuAny, AuW, AuW), AU(5aaa50, AuAny, AuW), AU(5aec30, AuAny, AuW, AuW), AU(5aeda0, AuAny, AuW, AuW), AU(59b030, AuMaybe<AU_B>, AuW), AU(5da7d0, AuAny, AuW), AU(5d49d0, AuNoneMostly, AuW)}, {0x12f54e0}, 1000},
            {0xbdadc0, fern_files, [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; }, wordy_texts({empty, AUC(c374c0, AuAny), AU(c35df0, AuAny, AuW)}), {0x13d0df0, 0x13d0df8}, 300},
            {0x7f4e60, brief_fresh, nothing, {gone, AU(7eb450, AuAny, AuW)}, {}, 200},
            {0xa2e810, fern_shop, given, wordy_texts({{0x591190, (void *)&rpq_with_text<0x591190>}}), {0x134288c}, 300},
            {0x5a4d10, fern_count, answers, {AU(563000, AuUpTo<9>, AuW)}, {0x12f537c}, 500},
            {0x5eebe0, fern_tool, nothing, {AUC(5ec260, AuAny), AU(5f22f0, AuAny, AuW, AuW), AU(4d1840, AuMaybe<AU_A>, AuW), AU(5ede30, AuAny, AuW), AU(5f21a0, AuAny, AuW, AuW)}, {0x12f5608}, 300},
            {0x5637a0, fern_goes, answers, {AU(5121d0, AuSign, AuW)}, {0x12f50d4}, 1000},
            {0x5d0dc0, fern_pieces, answers_of, {}, {0x12f5608}, 5000},
            {0x9da180, fern_effect_ends, nothing, {AU(9dabe0, AuAny, AuW, AuW), let_go, no_handle, gone, AU(800940, AuAny, AuW)}, {0x134180c}, 300},
            {0x761a80, fern_group, given, {AU(7a39a0, AuAny, AuW, AuW), AU(773340, AuAny, AuW, AuW)}, {0x1306c44, 0x1306920}, 500},
        });
    }
#endif
