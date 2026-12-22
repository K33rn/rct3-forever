// Long functions that say the same thing again and again, the thirteenth lot (forever/src/rewrite/repeats_m.cpp), on what the files before have.
#if EQUIV_PART == 1
static int __cdecl rpm_print(char *to, const char *how, ...) {   // (long ones too)
    va_list all;
    va_start(all, how);
    const int n = vsnprintf(to, 0x3f0, how, all);
    va_end(all);
    ra_letters(0xddcdb5, to);
    return n;
}
static void rpm_linked(U at, U nodes) {   // a reference in a list of its own, its class's first function letting go of what it kept
    U *const link = arena<U>(at + 8);
    *arena<U>(at) = ic_p(nodes + 0x20), *arena<void *>(nodes + 0x20) = (void *)rpj_anew, link[0] = ic_p(nodes), link[1] = ic_p(nodes + 0x10), *arena<U>(nodes + 4) = *arena<U>(nodes + 0x10) = ic_p(at + 8);
}
static void __stdcall rpm_array_gone(U all, U size, U count, U each) { dev_note(0xddcf39, h6_at((void *)(uintptr_t)all)), dev_note(0xddcf39, size), dev_note(0xddcf39, count), dev_note(0xddcf39, each); }
static void rpm_table(U slot, void *what) { ic_self(0) = ic_p(0x1f000), *arena<void *>(0x1f000 + slot) = what; }   // the thing's own function
// a box of kinds
static U __thiscall rpm_size(void *self, U *to) { h6_note<0x70000f4>((U)(uintptr_t)self); return ic_p(0x1cf00); }
static void __thiscall rpm_placed(void *self, const U *to) { h6_note<0x6afaf0>((U)(uintptr_t)self); for (int i = 0; i < 4; i++) dev_note(0x6afaf0, to[i]); }
static const U RPM_KINDS[] = {0x1304420, 0x12ffb10, 0x12ff2dc, 0x13039bc, 0x12fd340, 0x12fdebc, 0x12fd880, 0x12fdf64};
static void rpm_kinds(Rng &r) {
    for (U i = 0; i < 8; i++) { const char name[] = {(char)('a' + i), 0}; rpj_words(r, RPM_KINDS[i], 0x1c800 + i * 0x40, name), re_text_at(r, 0x1c500 + i * 0x40, "was"), *arena<U>(0x1c400 + i * 4) = ic_p(0x1c500 + i * 0x40); }
    ic_self(0x108) = ic_p(0x1c000), *arena<U>(0x1c000) = ic_p(0x1ca00), *arena<void *>(0x1caf4) = (void *)rpm_size, *arena<U>(0x1c2cc) = ic_p(0x1c400);
    for (U at : {0x1c07cu, 0x1c080u, 0x1cf00u, 0x1cf04u}) *arena<float>(at) = (float)r.range(-3000, 3000) / 7;
    for (U at : {0xfcu, 0x100u, 0x104u}) ic_self(at) = (U)r.range(0, 1) * r.next();
    for (U at = 0x15c; at < 0x17c; at += 4) ic_self(at) = r.range(0, 9) ? ic_p(0x1cc00 + (U)r.range(0, 9) * 0x10) : 0;
    for (U at = 0x12c; at < 0x14c; at += 4) ic_self(at) = r.next();
    ic_self(0x14c) = r.range(0, 3) ? ic_p(0x1cc00 + (U)r.range(0, 9) * 0x10) : 0, rpm_table(0xe4, (void *)&h6tv<0x70000e4>);
}
// stops
static void __thiscall rpm_round(void *self, U *along) { h6_note<0x5dbcd0>((U)(uintptr_t)self, *along); if (dev_next() & 1) *along = dev_next(); }
static void rpm_stops(Rng &r) {
    rc_noise(r, 0x1c200, 0x1c300);
    for (int k = 0; k < 6; k++) ic_part(k, 0x158) = (U)r.range(-1, 4), ic_part(k, 0x154) = ic_p(0x1c200 + (U)k * 4);
    ic_self(0x60) = (U)(r.range(0, 1) ? r.range(0x1f, 0x46) : r.range(0, 0x30)), *arena<float>(IC_SELF + 0x68) = (float)r.range(-999, 999) / 7, *arena<float>(IC_SELF + 0x6c) = (float)r.range(-999, 999) / 9;
}
// a scenario's file
static U __thiscall rpm_found_in(U **text, U **what, U from) { re_note_bytes(0xbd0f90, *text), nb_note(0xbd0f90, *what), dev_note(0xbd0f90, from); return dev_next() % 3 ? ~0u : dev_next() % 5; }
static U **__thiscall rpm_with(U **text, U **to, U **more) { nb_note(0xbd12c0, *text), re_note_bytes(0xbd12c0, *more), *to = re_text(re_one_of(RE_WORDS)); return to; }
// a section
static void rpm_section(Rng &r) {
    const auto word = [](U at, const char *t) { do *arena<char>(at++) = *t; while (*t++); };
    rc_noise(r, 0x1c600, 0x1ca00), *arena<U>(0x1d6f4) = ic_p(0x1c800), *arena<U>(0x1c804) = ic_p(0x1c700), *arena<U>(0x1d000) = ic_p(0x1cf00), *arena<void *>(0x1cf3c) = (void *)&rpg_says<0x700003c>;
    for (U i = 0; i < 4; i++) *arena<U>(0x1c700 + i * 4) = r.range(0, 2) ? ic_p(0x1c600) : 0;
    word(0x1c500, "Straight"), *arena<U>(0x1c600) = ic_p(0x1c500);
    for (U at : {4u, 0xd0u, 0xd4u, 0xd8u, 0xdcu}) *arena<U>(0x1c600 + at) = (U)r.range(0, 1) * r.next();
    arena<U>(0x60)[0] = (U)r.range(0, 3);
}
// how many want something
static U __fastcall rpm_wants(U self) { h6_note<0x4d18c0>(self); return dev_next() % 3 ? arena<U>(0x60)[0] : dev_next(); }
static void rpm_group(Rng &r) {
    rc_same_ids(0x12f4e84, {0x130654c, 0x130694c}), arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = ic_p(0x1c100), *arena<U>(0x1c100) = r.next();
    ic_self(0x48) = (U)r.range(-1, 4), ic_self(0x60) = ic_p(0x1c200);
    for (U i = 0; i < 4; i++) ic_hold(r, 0x1c204 + i * 0x14, false);
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x2c0, true), ic_keep(r, ic_part_at(k) + 0x320, false), ic_part(k, 0xc0) = (r.next() & ~0xffu) | (U)(r.range(0, 2) == 0);
}
// a tree
static void *__cdecl rpm_alloc(U size) { return size >= 0xd0 && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (at times none for a line)
static U *__thiscall rpm_picture(U *ref, const char *name, U table, U one) { ra_letters(0x41cb90, name), dev_note(0x41cb90, table), dev_note(0x41cb90, one), ref[0] = dev_next(); return ref; }
static U __thiscall rpm_line(void *self, U a, U b, const U *ref, U one) { h6_note<0x69a280>((U)(uintptr_t)self, a, b, one), dev_note(0x69a280, ref[0]); return (U)(uintptr_t)self; }
static void rpm_tree(Rng &r) {
    for (U at = 0xdc; at < 0xf4; at += 4) ic_self(at) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    for (U i = 0; i < 2; i++) arena<U>(0x60)[i] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    rpm_table(0xe4, (void *)&h6tv<0x70000e4>);
}
static U __fastcall rpm_looked_for(U *ref, U from) { rb_reference<0x803d30>(ref, from); return ic_p(0x1c600); }
// a stop
static float __thiscall rpm_along(void *self, U how) { h6_note<0x5bd760>((U)(uintptr_t)self, how); return (float)(dev_next() % 1000) / 7; }
static void __thiscall rpm_middle(void *self, U *x, U *y, U *z) {
    h6_note<0x847480>((U)(uintptr_t)self);
    const int k = (int)(dev_next() % 6);
    *x = ic_part(k, 0xa0) + (dev_next() % 5 == 0), *y = ic_part(k, 0xa4) + (dev_next() % 5 == 0), *z = ic_part(k, 0xa8) + (dev_next() % 5 == 0);
}
static void rpm_stop(Rng &r) {
    rc_same_ids(0x12f5608, {0x130b5c8}), rc_noise(r, 0x1c400, 0x1c600), *arena<U>(0x1c310) = ic_p(0x1c400), *arena<U>(0x1c410) = ic_p(0x1c400), rpm_table(0x68, (void *)&rpk_place<0x7000068, 0x1c380>);
    *arena<U>(0x1c210) = r.range(0, 1) ? 3 : (U)r.range(0, 9), *arena<U>(0x1c218) = r.next(), *arena<U>(0x1c264) = (U)r.range(5, 8);
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, false), ic_part(k, 0xa0) = (U)r.range(0, 1), ic_part(k, 0xa4) = (U)r.range(0, 1);
}
template <U AT> static U __thiscall rpm_there(void *self, U a) { h6_note<AT>((U)(uintptr_t)self, a); return dev_next() % 6 ? ic_p(0x1c680) : 0; }
// a visit
static U __fastcall rpm_near(const U *here, U there, U how_far) { for (int i = 0; i < 3; i++) dev_note(0xb47a90, here[i]); h6_note<0xb47a90>(there, how_far); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static void rpm_visit(Rng &r) {
    rc_same_ids(0x13ce968, {0x13ce834}), arena<U>(0x60)[0] = r.next();
    for (U i = 0; i < 3; i++) *arena<float>(0x1c230 + i * 4) = (float)r.range(-999, 999) / 7;
    for (int k = 0; k < 6; k++) *(uint8_t *)&ic_part(k, 0x1f4) = (uint8_t)(r.range(0, 3) == 0);
    ic_self(0x78) = (U)(r.range(0, 1) ? r.range(-1, 0x12) : r.range(0, 1) ? 4 : 8), *arena<uint8_t>(IC_SELF + 0xed) = (uint8_t)(r.range(0, 3) == 0), *arena<uint8_t>(IC_SELF + 0xe0) = (uint8_t)r.range(0, 1);
}
// a seat
static U *__thiscall rpm_bone(void *self, U *to, U which) { h6_note<0x7000008>((U)(uintptr_t)self, which); for (int i = 0; i < 16; i++) to[i] = dev_next(); return to; }
static void rpm_seat(Rng &r) {
    rc_same_ids(0x130bbec, {0x130b5c8}), rc_noise(r, 0x1c400, 0x1c480), *arena<U>(0x1c208) = ic_p(0x1c300), *arena<void *>(0x1c308) = (void *)rpm_bone;
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, false), ic_part(k, 0x84) = ic_p(0x1c200);
    ic_self(0x370) = (U)r.range(0, 3), ic_self(0x378) = (U)r.range(0, 3), ic_self(0x36c) = ic_p(0x1c400), ic_self(0x374) = ic_p(0x1c440), arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = (U)r.range(0, r.range(0, 1) ? 7 : 40);
}
// a stall
static U __thiscall rpm_taken(void *self, U a, U x, U y, U z, U way, U whose) { h6_note<0x4d0cb0>((U)(uintptr_t)self, a, x, y, z, way, whose), dev_note(0x4d0cb0, *(U *)(uintptr_t)(whose + 0x23c)); return dev_next(); }   // (what was there before is forgotten by then)
struct RpmArea { U words[6]; };
static U __thiscall rpm_queue(void *self, RpmArea area, U x, U y, U about, U a, U b) { h6_note<0x735d20>((U)(uintptr_t)self, x, y, about, a, b); for (U w : area.words) dev_note(0x735d20, w); return dev_next(); }
static U __thiscall rpm_attached(void *self, U in, U a, U b, U c, U *text, U one) { h6_note<0xb42f50>((U)(uintptr_t)self, in, a, b, c, one), nb_note(0xb42f50, text); return dev_next(); }
static void rpm_moving(Rng &r) {
    rc_same_ids(0x130bbec, {0x130b5c8}), rc_noise(r, 0x1c400, 0x1c440), *arena<U>(0x1c3b4) = ic_p(0x1c400), ic_self(0x38c) = ic_p(0x1c100), *arena<U>(0x1c100) = r.next();
    for (U i = 0; i < 12; i++) *arena<U>(0x1c400 + i * 4) = (U)r.range(0, 3);
    for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, false), ic_part(k, 0xbc) = (U)r.range(0, 3);
    const U count = (U)r.range(0, 3);
    for (U i = 0; i <= count; i++) *arena<U>(0x1c200 + i * 0x10) = i < count ? ic_p(0x1c210 + i * 0x10) : 0, *arena<U>(0x1c208 + i * 0x10) = ic_p(ic_part_at(r.range(0, 5)));
    ic_self(0xcc) = ic_p(0x1c200), ic_self(0x3e0) = r.range(0, 9) ? (U)r.range(0, 1) : r.next(), ic_self(0x3dc) = (U)r.range(-1, 2), ic_self(0x3e4) = (U)r.range(0, 2);
}
// things let go
static void rpm_big(Rng &r) {
    rc_noise(r, IC_SELF, IC_SELF + 0x970), rc_noise(r, 0x1c600, 0x1c680), nt_handles();
    const auto some = [&r](U at) { return r.range(0, 1) ? ic_p(at) : 0; };
    U nodes = 0x1c800;
    for (U at : {0x8ecu, 0x890u, 0x2e4u, 0x2c8u, 0x168u}) rpm_linked(IC_SELF + at, nodes), nodes += 0x40;
    for (U at : {0x964u, 0x954u, 0x94cu, 0x944u, 0x938u, 0x930u, 0x928u, 0x91cu, 0x914u, 0x90cu, 0x8b8u, 0x8acu, 0x7b8u, 0x7b0u, 0x418u, 0x438u, 0x4c8u, 0x558u, 0x5e8u, 0x674u, 0x6c4u}) ic_self(at) = some(0x1d000 + (at & 0xff) * 4);
    ic_self(0x404) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    const U marks = (U)r.range(0, 3), others = (U)r.range(-1, 3);
    *arena<U>(0x1c3fc) = marks, ic_self(0x95c) = marks ? ic_p(0x1c400) : some(0x1c400), ic_self(0x960) = marks;
    for (U i = 0; i < 3; i++) ic_keep(r, 0x1c408 + i * 0x28, true);
    ic_self(0x310) = (int)others > 0 ? ic_p(0x1c500) : some(0x1c500), ic_self(0x314) = others, *arena<U>(0x1c4fc) = r.next(), ic_self(0x8c4) = some(0x1c580), *arena<U>(0x1c57c) = r.next();
    ic_self(0x428) = some(0x1c600), *arena<U>(0x1c608) = some(0x1c680), *arena<U>(0x1c67c) = r.next();
    *(U *)0x12f50b0 = r.range(0, 1) ? ic_self(0x428) : r.next(), *(U *)0x12f523c = some(0x1c700);
}
static void rpm_lists(Rng &r) {
    U nodes = 0x1c800, at = 0x1c404;
    for (U list : {0x48u, 0x50u}) {
        const U count = (U)r.range(-1, 3);
        ic_self(list) = (int)count > 0 || r.range(0, 1) ? ic_p(at) : 0, ic_self(list + 4) = count, *arena<U>(at - 4) = r.next();
        for (U i = 0; i < 3; i++, nodes += 0x40) rpm_linked(at + i * 0x1c, nodes), ic_keep(r, at + i * 0x1c + 4, true);
        at += 0x80;
    }
    *(U *)0x1106e38 = r.next();
}
static void rpm_grid(Rng &r) {
    U nodes = 0x1c800;
    for (U at : {0x34u, 0x50u}) rpm_linked(IC_SELF + at, nodes), ic_keep(r, IC_SELF + at + 4, true), nodes += 0x40;
    for (U at : {0xf4u, 0x148u, 0x94u, 0x98u, 0x90u, 0x8cu, 0x1a8u, 0x19cu, 0x1a0u, 0x1a4u, 0x1acu}) ic_self(at) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    const U count = (U)r.range(0, 3);
    for (U i = 0; i <= count; i++) *arena<U>(0x1c400 + i * 0x10) = i < count ? ic_p(0x1c410 + i * 0x10) : 0, *arena<U>(0x1c408 + i * 0x10) = r.next();
    *(U *)0x10f0d70 = ic_p(0x1c400), *(U *)0x13413ec = r.next(), *(U *)0x1103b6c = ic_p(0x1c500), *arena<U>(0x1cb68) = r.next();
}
static void __thiscall rpm_given(void *self, const U *ref) { h6_note<0xa14b70>((U)(uintptr_t)self, ref[5]), dev_note(0xa14b70, ref[0]); }
#else
    {
        const U NONE = 0x12f5544;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        static const std::vector<NcCase> cases = {
            {{0x9b6980, NONE, true, 0, {}, texts({IC_T(6a0b20, U), IC_T(6a0560), {0x6afaf0, (void *)rpm_placed}, IC_T(6a0040, U), IC_T(6b0990), IC_T(6afc20)}), {}, rpm_kinds, 'v'}, 't', {0x1304420, 0x12ffb10, 0x12ff2dc, 0x13039bc, 0x12fd340, 0x12fdebc, 0x12fd880, 0x12fdf64}},
            {{0x568350, 0x12f5638, false, 1, {ic_kept(0xdc)}, {{0x5dbcd0, (void *)rpm_round}, {0x5dbc60, (void *)&rb_once_in<0x5dbc60, 2, U, U, U, U>}, IC_T(564420), IC_T(5da910, U, U), IC_T(5da9f0, U, U)}, {}, rpm_stops, 'v'}, 't', {}},
            {{0xa51f80, NONE, true, 0, {}, texts({{0xa51a80, (void *)&rh_wrote<0xa51a80, U, U>}, {0x410c90, (void *)rpl_found_by}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0xcd23d0, (void *)&re_number<0xcd23d0>}, {0xc03a80, (void *)rpj_own}, {0xbe5570, (void *)rpl_files},
                {0xbd0f90, (void *)rpm_found_in}, {0xbd12c0, (void *)rpm_with}, {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, {0xddcdb5, (void *)rpm_print}}), {}, [](Rng &r) {
                rpl_folder(r), arena<U>(0x60)[1] = (U)r.range(-2, 3), arena<U>(0x60)[2] = (U)r.range(-1, 12);
            }, 'w'}, '3', {}},
            {{0x59b230, NONE, true, 1, {}, texts({{0x59ac60, (void *)&rpk_place<0x59ac60, 0x1d000>}, {0xbb4230, (void *)&rb_once_in<0xbb4230, 2>}, {0x468450, (void *)rpk_told}, {0xddcdb5, (void *)rpm_print}}), {}, rpm_section, 'w'}, 't', {}},
            {{0x5230f0, 0x13417cc, true, 0, {}, {IC_T(86a0d0), {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbcdfc0, (void *)rpm_alloc}, IC_T(512840), {0xddcf39, (void *)rpm_array_gone}, IC_T(54bc30, U, U, U), IC_T(54c410, U), IC_T(5113f0), IC_T(50e630, U), IC_T(8055c0, U), IC_T(506820)},
                {IC_V(0, 0, U), IC_V(0, 0x14, U)}, rpm_big, 'v'}, 't', {0x12f50b0, 0x12f523c}},
            {{0x77e1c0, 0x12f4e84, true, 2, {}, {{0x4d18c0, (void *)rpm_wants}, {0x784840, (void *)&rb_once_in<0x784840, 2, U>}}, {}, rpm_group, 'w'}, 't', {0x130654c, 0x130694c}},
            {{0x672990, NONE, true, 2, {}, {{0xbcdfc0, (void *)rpm_alloc}, {0x41cb90, (void *)rpm_picture}, {0x69a280, (void *)rpm_line}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, IC_T(6b1330, U, U)}, {IC_V(0, 0, U)}, rpm_tree, 'v'}, 't', {}},
            {{0x9c5850, 0x1341524, true, 0, {ic_kept(0x1c)}, {{0x803d30, (void *)rpm_looked_for}, {0x805700, (void *)nt_handle}, {0x9bd8f0, (void *)&ne_put<0x9bd8f0>}, {0x40f730, (void *)nt_plain_gone}, IC_T(9c60a0)}, {}, [](Rng &r) { nt_handles(), ic_hold(r, 0x1c604, true); }, 'w'}, 't', {}},
            {{0x5eba30, 0x12f5608, false, 0, {ic_kept(0x104)}, {{0x5bd760, (void *)rpm_along}, {0x532ea0, (void *)&rpk_few<0x532ea0, 4>}, {0x5bffe0, (void *)&rpk_place<0x5bffe0, 0x1c300>}, {0x5dbbf0, (void *)&rb_once_in<0x5dbbf0, 4, U, U, U>}, {0x531730, (void *)&rpm_there<0x531730>}, {0x847480, (void *)rpm_middle}},
                {{0x40, 0x94, (void *)&rpk_place<0x5004094, 0x1c200>}}, rpm_stop, 'b'}, 't', {0x130b5c8}},
            {{0xb552a0, 0x13cea88, true, 0, {}, {IC_T(b53f10, U), IC_T(b537d0), {0xbcdfc0, (void *)re_alloc}, {0xb543d0, (void *)&nc_same<0xb543d0, U, U, U>}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {0x44e540, (void *)&ne_put<0x44e540>}, {0xb36950, (void *)&ne_put<0xb36950>}, IC_T(b54970, U),
                {0xb53610, (void *)&ne_put<0xb53610>}}, {}, [](Rng &r) {
                nt_handles(), rc_noise(r, 0x1c400, 0x1c600), rc_noise(r, 0x8000, 0x80e0);
                for (U i = 0; i < 3; i++) arena<U>(0x60)[i] = ic_p(i ? 0x1c300 + i * 0x100 : 0x1c300);
                for (U at : {0x1c4b0u, 0x1c5b0u}) ic_keep(r, at, true);
            }, 'w'}, '3', {}},
            {{0xb23050, 0x13ce968, true, 1, {ic_kept(0x80), ic_kept(0x9c)}, {{0xb7a5a0, (void *)&rb_one<0xb7a5a0>}, {0xb45520, (void *)&rb_once_in<0xb45520, 2>}, {0xb35710, (void *)&rpj_more<0xb35710>}, {0xb448b0, (void *)&rpk_place<0xb448b0, 0x1c200>}, {0xb47a90, (void *)rpm_near}, IC_T(b7aad0, U), IC_T(b1f980, U), IC_T(b1f920, U),
                IC_T(b1f9d0, U), IC_T(b1fa50, U), IC_T(b1fe20, U), IC_T(b21de0, U), IC_T(b21ea0, U), IC_T(b1faf0, U), IC_T(b1fa80, U), IC_T(b1fab0, U), IC_T(b21b90, U), IC_T(b1fd30, U), IC_T(b21d30, U), IC_T(b1fe80, U)}, {}, rpm_visit, 'v'}, 't', {0x13ce834}},
            {{0x4ac5a0, 0x130bbec, false, 2, {ic_kept(0x3b0)}, texts({{0xbdb590, (void *)&rh_wrote<0xbdb590, U>}, {0x468450, (void *)rpk_told}, {0xddcdb5, (void *)rpm_print}}), {}, rpm_seat, 'v'}, 't', {0x130b5c8}},
            {{0x592da0, 0x130bbec, true, 0, {ic_kept(0x1f0)}, {IC_T(4cde30, U), {0x4d0cb0, (void *)rpm_taken}, {0x47dbd0, (void *)&rpl_one<0x47dbd0, 0x1c500>}, IC_T(734360, U), {0x735d20, (void *)rpm_queue}, IC_T(7359a0, U, U, U)}, {{0x40, 0x24, (void *)rpj_way}, {0x40, 0x1c, (void *)rpj_shape}}, [](Rng &r) {
                rc_same_ids(0x130bbec, {0x130b5c8}), *(U *)0x12f4e4c = r.next(), ic_self(0x23c) = (U)r.range(-2, 2), ic_self(0x240) = r.next();
                *arena<uint8_t>(IC_SELF + 0x1f0 + 0x14) = 1;
                if (ic_self(0x200) || r.range(0, 1)) ic_self(0x200) = r.range(0, 9) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
                for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x98, true);
            }, 'v'}, 't', {0x130b5c8, 0x12f4e4c}},
            {{0xb437b0, 0x13ce94c, true, 4, {ic_kept(0x104)}, texts({IC_T(b33390), IC_T(8055c0, U), {0x805750, (void *)rpj_nothing}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {0xb368d0, (void *)&ne_put<0xb368d0>}, IC_T(b33d10, U), {0xb42f50, (void *)rpm_attached}}), {}, [](Rng &r) {
                nt_handles(), rpm_linked(IC_SELF + 0x100, 0x1c800), arena<U>(0x60)[0] = ic_p(ic_part_at(r.range(0, 5)));
                for (U i = 1; i < 4; i++) arena<U>(0x60)[i] = r.next();
            }, 'v'}, 't', {}},
            {{0x4b1ec0, 0x130bbec, false, 1, {ic_kept(0x3b0)}, {IC_T(4afef0, U), IC_T(869950, U, U), {0x846ae0, (void *)&rpk_place<0x846ae0, 0x1c300>}, {0x4ab750, (void *)&rpk_few<0x4ab750, 3>}, IC_T(4ace60, U)}, {IC_V(0, 0x44)}, rpm_moving, 'v'}, 't', {0x130b5c8}},
            {{0xa16bf0, 0x134269c, true, 0, {ic_kept(0x114), ic_kept(0x130)}, {IC_T(a158d0), {0xa15390, (void *)&rb_reference<0xa15390>}, {0xa14b70, (void *)rpm_given}, {0x40f730, (void *)nt_plain_gone}, IC_T(964b80, U), {0xbce010, (void *)&h6cv<0xbce010, U>}, IC_T(a19d10)}, {}, [](Rng &r) {
                nt_handles();
                for (U at : {0x110u, 0x12cu}) { rpm_linked(IC_SELF + at, 0x1c800 + at * 2), ic_self(at + 0x10) = r.next(); }
                ic_self(0x2c) = r.next(), *arena<uint8_t>(IC_SELF + 0x14c) = (uint8_t)r.range(0, 1), ic_self(0x170) = r.next(), ic_self(0x164) = r.range(0, 1) ? ic_p(0x1c600) : 0, *(U *)0x1342688 = r.next(), *(U *)0x133b4cc = r.next();
            }, 'v'}, 't', {0x1342688, 0x133b4cc}},
            {{0x4624a0, 0x1106e4c, true, 0, {}, {IC_T(460de0, U), IC_T(8055c0, U), {0x805750, (void *)rpj_nothing}, {0xddcf39, (void *)rpm_array_gone}, {0xbce010, (void *)&h6cv<0xbce010, U>}, IC_T(cd2b50), IC_T(800940)}, {IC_V(0, 0, U)}, rpm_lists, 'v'}, 't', {0x1106e38}},
            {{0x6b9c10, NONE, true, 0, {}, {IC_T(cd2b50), IC_T(440ed0), IC_T(6b0ea0)}, {IC_V(0, 0, U)}, [](Rng &r) { for (U at = 0xf0; at < 0x358; at += 4) ic_self(at) = r.range(0, 2) ? ic_p(ic_part_at(r.range(0, 5))) : 0; }, 'v'}, 't', {}},
            {{0x9a6ac0, 0x1310f90, true, 0, {}, {IC_T(880f60), IC_T(8055c0, U), {0x805750, (void *)rpj_nothing}, IC_T(6af760), {0xbce000, (void *)&h6cv<0xbce000, U>}, IC_T(6a1e20), IC_T(63ab90), IC_T(40f730), IC_T(6b0150), IC_T(63d010)}, {IC_V(0, 0, U)}, rpm_grid, 'v'}, 't', {0x10f0d70, 0x13413ec, 0x1103b6c}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0x5eba30 || n.c.at == 0xb23050 || n.c.at == 0x9b6980 || n.c.at == 0x4b1ec0 ? 4000 : 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
