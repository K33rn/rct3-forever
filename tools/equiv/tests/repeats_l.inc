// Long functions that say the same thing again and again, the twelfth lot (forever/src/rewrite/repeats_l.cpp), on what the files before have.
#if EQUIV_PART == 1
template <U AT, U GIVES> static U __cdecl rpl_one() { dev_note(AT, 1); return ic_p(GIVES); }
template <U AT, int N> static U __fastcall rpl_bytes_ask(U **text) { re_note_bytes(AT, *text); return (dev_next() & ~0xffu) | (dev_next() % N != 0); }
static void *__cdecl rpl_alloc(U size) { return size == 0x58 && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (at times none for a copy)
static U *__thiscall rpl_found(U *ref, const char *name, U table, U one) {   // (always there)
    ra_letters(0x4040f0, name), dev_note(0x4040f0, table), dev_note(0x4040f0, one), ref[0] = dev_next(), ref[2] = dev_next();
    return ref;
}
static U *__thiscall rpl_found_by(U *ref, U **name, U table, U one) {
    re_note_bytes(0x410c90, *name), dev_note(0x410c90, table), dev_note(0x410c90, one), ref[0] = dev_next(), ref[2] = re_text(re_one_of(RE_WORDS))[3];
    return ref;
}
template <int N> static U __thiscall rpl_is_there(const U *ref, U what) { dev_note(0xbd1420, ref[0]), dev_note(0xbd1420, what); return (dev_next() & ~0xffu) | (dev_next() % N != 0); }
// where a table's things come from
struct RplArea { U words[13]; };
static void __thiscall rpl_source_now(U *to, U table) { dev_note(0xbd9c10, table), to[0] = dev_next(), to[12] = dev_next(); }
static U *__fastcall rpl_source(U *to, U **path, RplArea area) { re_note_bytes(0xbd9f00, *path), dev_note(0xbd9f00, area.words[0]), dev_note(0xbd9f00, area.words[12]), to[0] = dev_next(), to[13] = 0xf11e; return to; }
static U *__fastcall rpl_no_source(U *to) { dev_note(0xbd9ad0, 1), to[0] = dev_next(); return to; }
static U *__thiscall rpl_own_source(U *to, U from) { dev_note(0xbd9ba0, from), to[0] = dev_next(); return to; }
static void __thiscall rpl_table(void *table, const U *from) { h6_note<0xbd9d20>((U)(uintptr_t)table), dev_note(0xbd9d20, from[0]); }
static U __thiscall rpl_table_of(U all, U which) { dev_note(0xbdbe60, all), dev_note(0xbdbe60, which); return ic_p(0x1c100 + which * 0x10); }
static void rpl_language(Rng &r) {
    *(uint8_t *)0x1106d30 = r.range(0, 30) != 0, *(uint8_t *)0x1106d3c = (uint8_t)r.range(0, 1);
    *(U *)0x12f4618 = r.range(0, 5) ? ic_p(0x1c000) : 0, *arena<U>(0x1c004) = ic_one_of(r, 0x280u, 0x281u, 0x320u, 0x321u, 0x400u, 0x401u, 0u, ~0u);
    for (U g : {0x1106d20u, 0x1106d34u, 0x1106d38u, 0x1106d28u, 0x1106d2cu, 0x1106d24u}) *(U *)(uintptr_t)g = r.next();
}
// a list's line
static int __cdecl rpl_blank(int c) { dev_note(0xdde895, (U)c); return c == ' ' || c == '\t' ? 8 : 0; }
static U __thiscall rpl_file_is(void *self, U *path, U *file) { h6_note<0x53d720>((U)(uintptr_t)self), nb_note(0x53d720, path), nb_note(0x53d720, file), --path[0], --file[0]; return (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static void __thiscall rpl_put(void *self, U **file, U **other, U **folder, U own) { h6_note<0x53eb40>((U)(uintptr_t)self, own & 0xff), nb_note(0x53eb40, *file), nb_note(0x53eb40, *other), nb_note(0x53eb40, *folder); }
static void rpl_line(Rng &r) {
    static const char *const FIRST[] = {"", " ", "\t ", "#", " #"}, *const FILES[] = {"a\\b.txt", "Dir\\In\\x y", "none", "", "\\z"}, *const OTHERS[] = {"other", "", "#o"}, *const HOWS[] = {"y", "Y", "n", "N", "x", "", " y", "*"};
    char *to = arena<char>(0x1c000);
    const auto put = [&to](const char *words) { while (*words) *to++ = *words++; };
    put(FIRST[r.range(0, 7) ? r.range(0, 2) : r.range(3, 4)]), put(FILES[r.range(0, 4)]);
    if (r.range(0, 7)) put("*"), put(OTHERS[r.range(0, 2)]);
    if (r.range(0, 7)) put("*"), put(HOWS[r.range(0, 9) % 8]), put(r.range(0, 1) ? "" : "es");
    *to = 0, arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = r.range(0, 2) ? ic_p(0x1c200) : 0, *arena<U>(0x1c200) = r.next();
    re_text_at(r, 0x1c300, "Root"), ic_self(0x2c) = ic_p(0x1c300);
}
// folders
static void __thiscall rpl_files(U *files, U **in, U **every) { re_note_bytes(0xbe5570, *in), re_note_bytes(0xbe5570, *every), files[0] = dev_next(), files[1] = ic_p(0x1c100); }
template <U AT, int N> static U __thiscall rpl_goes(void *self) { h6_note<AT>((U)(uintptr_t)self); return (dev_next() & ~0xffu) | (dev_next() % N != 0 && *arena<U>(0x2c) < 0xb000); }   // (folders do not go on for ever)
static U **__thiscall rpl_its_name(void *self, U **to) {
    static const char *const NAMES[] = {"Style.common.ovl", ".", "..", "x", "style.common.ovl", "Style"};
    h6_note<0x700000c>((U)(uintptr_t)self), *to = re_text(re_one_of(NAMES), true);
    return to;
}
static void __thiscall rpl_style(void *self, U **path) { h6_note<0x881ee0>((U)(uintptr_t)self), nb_note(0x881ee0, *path); }
static void rpl_folder(Rng &r) {
    *arena<U>(0x1c100) = ic_p(0x1c120), *arena<void *>(0x1c124) = (void *)&rpl_goes<0x7000014, 3>, *arena<void *>(0x1c128) = (void *)&rpl_goes<0x7000018, 2>, *arena<void *>(0x1c12c) = (void *)rpl_its_name, *arena<void *>(0x1c130) = (void *)&rpl_goes<0x7000010, 2>;
    re_text_at(r, 0x1c200, "Root\\Styles"), *arena<U>(0x1c000) = ic_p(0x1c200), arena<U>(0x60)[0] = ic_p(0x1c000);
}
// a train
static U *__fastcall rpl_train(U **folder, U **name, U *to) { nb_note(0x5a6bd0, *folder), nb_note(0x5a6bd0, *name), to[0] = dev_next(); return to; }
static void __thiscall rpl_same(U *to, const U *from) { dev_note(0xbd14e0, to[0]), dev_note(0xbd14e0, from[0]), to[0] = from[0]; }
static U *__thiscall rpl_in_file(U *to, U **name, const U *file, U how) { re_note_bytes(0x560c60, *name), dev_note(0x560c60, file[0]), dev_note(0x560c60, how), to[0] = dev_next(); return to; }
static void __thiscall rpl_copied(void *self, const U *from) { h6_note<0xbd1800>((U)(uintptr_t)self), dev_note(0xbd1800, from[0]), ((U *)self)[1] = from[0]; }
// a track
static void rpl_track(Rng &r) {
    rc_same_ids(0x12f5608, {0x12f537c}), rc_chain(r, 0x15c), arena<U>(0x60)[0] = ic_p(0x1c000), *arena<U>(0x1c000) = r.next();
    U next = 0x1c200;
    for (U at : {0xecu, 0xf4u, 0xfcu}) {
        ic_self(at) = ic_p(next), ic_self(at + 4) = (U)r.range(-1, 3);
        for (U i = 0; i < 3; i++) ic_keep(r, next + i * 0x1c + 4, false);
        next += 0x60;
    }
}
// copies
static void rpl_four(Rng &r) {
    nt_handles(), rc_noise(r, IC_SELF, IC_SELF + 0xc0), rc_noise(r, 0x1c400, 0x1c4c0), *(U *)0x13ce60c = r.next(), re_text_at(r, 0x1c600, "x"), *arena<U>(0x1c444) = ic_p(0x1c600), arena<U>(0x60)[0] = ic_p(0x1c400);
    for (U k = 0; k < 4; k++) ic_keep(r, 0x1c44c + k * 0x1c, true);
}
static U __thiscall rpl_blank_one(U *self, U a, U b, U c) {
    h6_note<0x9ccb20>((U)(uintptr_t)self, a, b, c);
    for (U i = 0; i < 0xc8 / 4; i++) self[i] = dev_next();
    self[0x11] = ic_p(0x1c360), self[0x12] = ic_p(0x1c3a0), self[0x13] = ic_p(0x1c370), self[0x14] = ic_p(0x1c380);
    *arena<U>(0x1c374) = *arena<U>(0x1c380) = (U)(uintptr_t)(self + 0x13);
    return (U)(uintptr_t)self;
}
static void rpl_same_again(Rng &r) {
    nt_handles(), rc_noise(r, IC_SELF + 0x58, IC_SELF + 0xc8), *arena<void *>(0x1c360) = (void *)rpj_anew;
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 3) ? ic_p(0x4000 + (U)r.range(0, 5) * 0x800) : 0;
}
static void __fastcall rpl_moved(U **from, U **to) { re_note_bytes(0xbe46c0, *from), re_note_bytes(0xbe46c0, *to); }
// a keeper
static U rpl_seen(U at, const U *from) { for (int i = 0; i < 3; i++) dev_note(at, from[i]); return dev_next() % 3 ? ic_p(0x1c800) : 0; }
static U __fastcall rpl_seen_first(U *from, U what, U how_far, U a, U b) { dev_note(0x79b5d0, what), dev_note(0x79b5d0, how_far), dev_note(0x79b5d0, a), dev_note(0x79b5d0, b); return rpl_seen(0x79b5d0, from); }
static U __fastcall rpl_seen_third(U *from, U own, U how_far, U a, U b) { dev_note(0x8195d0, own & 0xff), dev_note(0x8195d0, how_far), dev_note(0x8195d0, a), dev_note(0x8195d0, b); return rpl_seen(0x8195d0, from); }
static U __fastcall rpl_seen_second(U *from, U what, U how_far) { dev_note(0x8b4b70, what), dev_note(0x8b4b70, how_far); return rpl_seen(0x8b4b70, from); }
// things let go
static U __thiscall rpl_ground(U *room, U a, U b, U c) { h6_note<0x8d63a0>((U)(uintptr_t)room, a, b, c), *(U *)0x1311650 = ic_p(0x1c000); return 0; }
static void rpl_tool(Rng &r) {
    *(U *)0x1311650 = r.range(0, 1) ? ic_p(0x1c000) : 0, *(U *)0x1306194 = r.next(), *arena<U>(0x1c02c) = r.next(), *arena<U>(0x1c058) = r.next(), ic_self(0x2c) = r.next(), ic_self(0x190) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    U at = 0x1c200;
    for (U text : {0x1e8u, 0x1e0u, 0x1dcu, 0x1d8u, 0x164u}) re_text_at(r, at, "t"), ic_self(text) = ic_p(at), at += 0x40;
}
// words
static U **__fastcall rpl_tongue(U **to) {
    static const char *const ALL[] = {"Danish", "Norwegian", "English", "danish", "Norwegia"};
    dev_note(0x453630, 1), *to = re_text(re_one_of(ALL));
    return to;
}
template <U AT> static void __fastcall rpl_tidied(U **text) { nb_note(AT, *text); if (dev_next() % 3 == 0) *text = re_text("tidy"); }
static void rpl_joined(Rng &r) {
    rc_noise(r, 0x1c800, 0x1cc00), *arena<U>(0x1d6f4) = ic_p(0x1c800);
    for (U at : {0xd4u, 0xd8u, 0xdcu, 0xe0u, 0x134u, 0x138u, 0x13cu, 0x140u}) *arena<U>(0x1c800 + at) = r.range(0, 2) ? (U)r.range(0, 3) : r.next();
    for (int k = 0; k < 6; k++) *(uint8_t *)&ic_part(k, 0xb4) = (uint8_t)r.range(0, 1), *(uint8_t *)&ic_part(k, 0x190) = (uint8_t)r.range(0, 1);
    arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[1] = r.next();
    for (U at : {0x1c700u, 0x1c704u}) *arena<U>(at) = r.range(0, 9) ? ic_p(ic_part_at(r.range(0, 5) == 0)) : 0;
}
template <U AT> static U __fastcall rpl_end(U self) { h6_note<AT>(self); return *arena<U>(AT == 0x5d5030 ? 0x1c700 : 0x1c704); }
static void __thiscall rpl_window(void *self, U maker, U **label, U about, U a) { h6_note<0x675be0>((U)(uintptr_t)self, maker, about, a), nb_note(0x675be0, *label); }
static U __cdecl rpl_park() { dev_note(0x6c1da0, 1); return dev_next() % 2 ? ic_p(0x1c100) : 0; }
static void __thiscall rpl_shown(void *self, U **text) { h6_note<0x41bea0>((U)(uintptr_t)self), nb_note(0x41bea0, *text); }
static void __thiscall rpl_written(void *self, const char *text) { h6_note<0x4d7e70>((U)(uintptr_t)self), ra_letters(0x4d7e70, text); }
static const U RPL_SIZES[] = {0x12f99ec, 0x12ffa84, 0x12fdbc8, 0x12ffbb8, 0x12fd324, 0x1304a08, 0x12fdc00, 0x13004e8};
static void rpl_picture(Rng &r) {
    U at = 0x1c400;
    for (U g : RPL_SIZES) { const char name[] = {(char)('a' + (at >> 6 & 15)), 0}; rpj_words(r, g, at, name), at += 0x40; }
    rc_noise(r, 0x1c800, 0x1ca00), *(U *)0x1310ed0 = ic_p(0x1c000), *arena<U>(0x1c004) = r.next(), *arena<U>(0x1c008) = r.range(0, 3) ? ic_p(0x1c020) : 0;
    const char *const kind = "Picture";
    for (int i = 0; i < 8; i++) arena<char>(0x1c020)[i] = kind[i];
    *(U *)0x1305dd8 = r.range(0, 1) ? ic_p(0x1c080) : 0, re_text_at(r, 0x1c200, "label"), *arena<U>(0x1c1c0) = ic_p(0x1c200);
    *arena<U>(0x1c8cc) = ic_p(0x1c900), *arena<U>(0x1c908) = (r.next() & 0xffff0000) | (U)r.range(0, 10), ic_self(0x148) = ic_p(0x1c040);
    U *const a = arena<U>(0x60);
    a[0] = r.range(0, 1) ? ic_p(0x1c060) : 0, a[1] = r.range(0, 1) ? ic_p(0x1c1c0) : 0, a[2] = ic_p(0x1c800), a[3] = r.next(), a[4] = r.next();
}
static U __fastcall rpl_group(U self) { h6_note<0x7f5fc0>(self); return dev_next() % 4 ? ic_p(0x1c300) : 0; }
static void rpl_staff(Rng &r) {
    rpi_ids({0x12f4c64, 0x130aba4});
    for (U at : {0x1c200u, 0x1c300u, 0x1c400u}) rpi_thing(at, (U)r.range(0, 3));
    *arena<U>(0x1c080) = (U)r.range(0, 1), *arena<U>(0x1c088) = ic_p(0x1c0a0), *arena<U>(0x1c0b8) = ic_p(0x1c0c0), *arena<U>(0x1c0cc) = r.range(0, 3) ? ic_p(0x1c200) : 0, *arena<U>(0x1c0ec) = r.range(0, 5) ? ic_p(0x1c400) : 0;
    ic_self(0x540) = ic_p(0x1c080), ic_self(0x510) = ic_p(0x1c0e0), ic_self(0x190) = (U)r.range(0xc, 0x1a), arena<U>(0x60)[0] = ic_p(0x1c000);
    U at = 0x1c500;
    for (U g : {0x12fa728u, 0x13051e8u, 0x1301534u, 0x12fa2e4u, 0x12faa00u, 0x12f8690u}) { const char name[] = {(char)('a' + (at >> 6 & 15)), 0}; re_text_at(r, at, name), *(U *)(uintptr_t)g = ic_p(at + 0x10), at += 0x40; }
}
#else
    {
        const U NONE = 0x12f5544;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        static const std::vector<NcCase> cases = {
            {{0x453f30, NONE, true, 0, {}, texts({{0x453630, (void *)&re_named<0x453630>}, {0x453340, (void *)&re_named<0x453340>}, {0xbdac20, (void *)&rpl_bytes_ask<0xbdac20, 2>}, {0xbdadc0, (void *)&h6cv<0xbdadc0>}, {0xbd9c10, (void *)rpl_source_now}, {0xbd9f00, (void *)rpl_source},
                {0xbd9ad0, (void *)rpl_no_source}, {0xbd9ba0, (void *)rpl_own_source}, {0xbdbe60, (void *)rpl_table_of}, {0xbd9d20, (void *)rpl_table}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0xbd9fa0, (void *)&h6cv<0xbd9fa0>}, {0x4040f0, (void *)rpl_found}, {0xbd1420, (void *)&rpl_is_there<3>},
                {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0x452e40, (void *)&h6cv<0x452e40>}, {0xddcdb5, (void *)rf_print}}), {}, rpl_language, 'v'}, 't', {0x1106d30, 0x1106d3c, 0x12f4618, 0x1106d20, 0x1106d34, 0x1106d38, 0x1106d28, 0x1106d2c, 0x1106d24}},
            {{0x53fbd0, NONE, true, 2, {}, texts({{0xdde895, (void *)rpl_blank}, {0x53d720, (void *)rpl_file_is}, {0x53eb40, (void *)rpl_put}, {0x458150, (void *)&re_named<0x458150>}, {0x458170, (void *)&re_named<0x458170>}}), {}, rpl_line, 'b'}, 't', {}},
            {{0x8821a0, NONE, true, 1, {}, texts({{0xbe5570, (void *)rpl_files}, {0x881ee0, (void *)rpl_style}, {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}}), {}, rpl_folder, 'v'}, 't', {}},
            {{0xa52740, NONE, true, 0, {}, texts({{0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, {0xcd23d0, (void *)&re_number<0xcd23d0>}, {0x410c90, (void *)rpl_found_by}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}}), {}, [](Rng &r) {
                arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = (U)r.range(-1, 3);
            }, 'w'}, 'f', {}},
            {{0x5a6db0, NONE, true, 0, {}, texts({{0x5a6bd0, (void *)rpl_train}, {0xbd1420, (void *)&rpl_is_there<2>}, {0xbd14e0, (void *)rpl_same}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0x496040, (void *)&rpl_one<0x496040, 0x1c500>}, {0x496610, (void *)re_file}, {0x560c60, (void *)rpl_in_file},
                {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0xbd1800, (void *)rpl_copied}, {0x468450, (void *)rpk_told}}), {}, [](Rng &r) {
                U *const a = arena<U>(0x60);
                static const char *const NAMES[] = {"Train", "Ride", "Tracks"};
                a[0] = ic_p(0x1c000), *(U *)0x1103b9c = (U)r.range(0, 1) * r.next();
                for (U i = 0; i < 3; i++) re_text_at(r, 0x1c200 + i * 0x40, NAMES[i]), *arena<U>(0x1c100 + i * 4) = ic_p(0x1c200 + i * 0x40), a[i + 1] = ic_p(0x1c100 + i * 4);
            }, 'w'}, '4', {0x1103b9c}},
            {{0x4d9b10, NONE, true, 1, {}, texts({{0x4040f0, (void *)rpg_found}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0x5a3d60, (void *)&rb_once_in<0x5a3d60, 2>}}), {{0, 0x138, (void *)&rpk_few<0x5000138, 3>}}, [](Rng &r) {
                U at = 0x1c200;
                for (U b : {0x15cu, 0x160u, 0x174u}) *arena<U>(at + 0x94) = r.next(), re_text_at(r, at + 0x140, "was"), *arena<U>(at + 0x124) = ic_p(at + 0x140), ic_self(b) = r.range(0, 6) ? ic_p(at) : 0, at += 0x200;
                for (U b : {0x118u, 0x11cu}) ic_self(b) = r.range(0, 6) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
                arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1);
            }, 'v'}, 't', {}},
            {{0x5e7520, 0x12f5608, true, 1, {ic_kept(0x70)}, {IC_T(5e64f0, U), {0x5d4fd0, (void *)&nc_maybe<0x5d4fd0>}, IC_T(5cd4f0, U)}, {IC_V(0, 0x24, U)}, rpl_track, 'v'}, 't', {0x12f537c}},
            {{0xaf6480, 0x13ce450, true, 1, {}, {{0xbcdfc0, (void *)rpl_alloc}, IC_T(800a80, U, U, U), {0x9d8210, (void *)&nc_same<0x9d8210, U>}, {0x805700, (void *)nt_handle}}, {}, rpl_four, 'w'}, 't', {0x13ce60c}},
            {{0x9cd440, 0x1341508, true, 0, {ic_handle(0x48)}, {{0xbcdfc0, (void *)re_alloc}, {0x9ccb20, (void *)rpl_blank_one}, IC_T(9cb730), IC_T(8055c0, U), {0x805700, (void *)nt_handle}, IC_T(9c60a0)}, {}, rpl_same_again, 'w'}, 't', {}},
            {{0xa04010, NONE, true, 1, {}, texts({{0xbe45e0, (void *)&rpl_bytes_ask<0xbe45e0, 3>}, {0xbe4650, (void *)&rpl_bytes_ask<0xbe4650, 2>}, {0xbe46c0, (void *)rpl_moved}}), {}, [](Rng &r) {
                re_text_at(r, 0x1c200, "Dir\\"), re_text_at(r, 0x1c280, "File"), ic_self(0) = ic_p(0x1c200), *arena<U>(0x1c000) = ic_p(0x1c280), arena<U>(0x60)[0] = ic_p(0x1c000);
            }, 'v'}, 't', {}},
            {{0x798370, NONE, true, 0, {}, {{0x79b5d0, (void *)rpl_seen_first}, {0x8195d0, (void *)rpl_seen_third}, {0x8b4b70, (void *)rpl_seen_second}, IC_T(8055c0, U), {0x805700, (void *)nt_handle}, IC_T(7ec730, U), IC_T(7ec830)}, {}, [](Rng &r) {
                nt_handles(), rpk_refer(r, IC_SELF + 0x1bc), ic_self(0x1bc) = ic_p(0x1c740), *arena<void *>(0x1c740) = (void *)rpj_anew, ic_self(0x408) = r.next(), ic_self(0x4e0) = r.next(), ic_self(0x190) = (U)r.range(0, 1) * r.next(), ic_self(0x194) = r.next();
                for (U i = 0; i < 3; i++) ic_self(0x80 + i * 4) = r.next();
            }, 'v'}, 't', {}},
            {{0x704e70, NONE, true, 0, {}, texts({{0x8d63a0, (void *)rpl_ground}, IC_T(800860), IC_T(8d41b0, U, U), IC_T(443fe0), IC_T(40f730), IC_T(611ae0), IC_T(440ed0), IC_T(800940)}), {IC_V(0, 0, U)}, rpl_tool, 'v'}, 't', {0x1311650, 0x1306194}},
            {{0xad8400, 0x13ce450, true, 0, {}, texts({IC_T(40f730), IC_T(800940)}), {IC_V(0, 0, U)}, [](Rng &r) {
                rc_same_ids(0x13ce450, {0x13ce55c}), re_text_at(r, 0x1c200, "t"), ic_self(0x54) = ic_p(0x1c200);
                for (U at : {0x60u, 0x7cu, 0x98u, 0xb4u, 0xd4u}) ic_keep(r, IC_SELF + at, true);
            }, 'v'}, 't', {0x13ce55c}},
            {{0x49cfb0, NONE, true, 0, {}, texts({{0x453630, (void *)rpl_tongue}}), {}, [](Rng &r) { arena<U>(0x60)[0] = ic_p(0x1c000), *(U *)0x10ee248 = r.range(0, 1) ? 0 : (U)r.range(-1, 3); }, 'w'}, 'f', {0x10ee248}},
            {{0xb3c160, NONE, true, 2, {}, texts({{0xcd28c0, (void *)&rpl_tidied<0xcd28c0>}, {0xcd29f0, (void *)&rpl_tidied<0xcd29f0>}, {0xb393e0, (void *)&rpg_says<0xb393e0>}, {0xcd23a0, (void *)rpg_put_for}, {0xb44ef0, (void *)&rpk_place<0xb44ef0, 0x1c100>}, {0xb38560, (void *)&rpg_says<0xb38560>}}), {}, [](Rng &r) {
                re_text_at(r, 0x1c200, "Given"), re_text_at(r, 0x1c280, "Lion"), *arena<U>(0x1c13c) = r.range(0, 3) ? ic_p(0x1c290) : 0, arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = ic_p(0x1c200);
            }, 'w'}, 't', {}},
            {{0x5ea110, 0x12f54e0, false, 2, {ic_kept(0x54)}, {{0x59acc0, (void *)&rpk_place<0x59acc0, 0x1d000>}, {0xbb4280, (void *)&nc_maybe<0xbb4280>}, {0xbb3e70, (void *)rpj_sides}, {0x5d5030, (void *)&rpl_end<0x5d5030>}, {0x5d4fd0, (void *)&rpl_end<0x5d4fd0>}, IC_T(5c6160), IC_T(5e9d60, U, U, U, U, U), IC_T(59c270, U, U)},
                {{0x40, 0x94, (void *)&rpk_few<0x5004094, 4>}}, rpl_joined, 'v'}, 't', {}},
            {{0x870210, NONE, true, 5, {}, texts({{0x675be0, (void *)rpl_window}, {0x41c740, (void *)&rh_writes<0x41c740>}, {0x6c1da0, (void *)rpl_park}, IC_T(483db0, U), {0x41bea0, (void *)rpl_shown}, {0x4d7e70, (void *)rpl_written}, {0xddcdb5, (void *)rf_print}, IC_T(870010)}), {}, rpl_picture, 'w'}, 't',
                {0x12f99ec, 0x12ffa84, 0x12fdbc8, 0x12ffbb8, 0x12fd324, 0x1304a08, 0x12fdc00, 0x13004e8, 0x1310ed0, 0x1305dd8}},
            {{0x79f040, NONE, true, 1, {}, texts({{0x4c0850, (void *)&rpg_text_of<0x4c0850>}, {0x7f5fc0, (void *)rpl_group}, {0x7c8b10, (void *)&rpg_says<0x7c8b10>}}), {}, rpl_staff, 'w'}, 't', {0x12f4c64, 0x130aba4, 0x12fa728, 0x13051e8, 0x1301534, 0x12fa2e4, 0x12faa00, 0x12f8690}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0x453f30 || n.c.at == 0x5a6db0 || n.c.at == 0x5ea110 ? 2000 : 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
