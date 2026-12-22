// Long functions that say the same thing again and again, the eighteenth lot (forever/src/rewrite/repeats_r.cpp), on what the files before have.
#if EQUIV_PART == 1
typedef std::vector<std::pair<uint32_t, void *>> RprStubs;
template <U... AT> static void rpr_told(RprStubs &to) { (to.push_back({AT, (void *)&h6cv<AT>}), ...); }        // (functions of their own)
template <U... AT> static void rpr_ended(RprStubs &to) { (to.push_back({AT, (void *)&h6tv<AT>}), ...); }       // (told of a thing)
static std::vector<U> rpr_globals;   // what the two long ones may set: noted after, and as they were again
static Result rpr_call(std::function<U()> run) {
    std::vector<U> was;
    for (U g : rpr_globals) was.push_back((U)*(volatile U *)(uintptr_t)g);
    const U got = run();
    for (size_t i = 0; i < was.size(); i++) dev_note(rpr_globals[i], h6_v(*(volatile U *)(uintptr_t)rpr_globals[i])), *(volatile U *)(uintptr_t)rpr_globals[i] = was[i];
    return Result{got};
}
// the program's end: each thing there is or is not, and is told by what
static const U RPR_KEPT[] = {0x12f503c, 0x13417d0, 0x1106c60, 0x1306cd0, 0x1306554, 0x12f8084, 0x13428dc, 0x12f4e4c, 0x13d01e8, 0x1106d8c, 0x13060b8, 0x1305e20, 0x12f7eb4, 0x12f523c, 0x1306c68, 0x1103c1c, 0x1106cf8, 0x133a1d8, 0x13429e4, 0x133a174, 0x133a25c,
    0x1341408, 0x13ce524, 0x13cead8, 0x130b464, 0x13ce548, 0x13ce654, 0x13063f4, 0x13063f8, 0x13070cc, 0x130ac58, 0x1341864, 0x1341930, 0x1341550, 0x13ce668, 0x1341da8, 0x1341d48, 0x13063d8, 0x1306450, 0x13ce3dc, 0x13d05e0, 0x1400360, 0x13ce5c0, 0x1106e38,
    0x1305be4, 0x12f5770, 0x1341dcc, 0x12f4634, 0x133a0f4, 0x133a380, 0x13064e8};
static void *__cdecl rpr_room_or_none(U size) { return size == 0xe4 && dev_next() % 3 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static void __cdecl rpr_freed(U what) {   // (what was kept there is gone from there first, or not: noted)
    dev_note(0xbce000, what), dev_note(0xbce000, *(U *)0x13ce524), dev_note(0xbce000, *(U *)0x13ce654);
}
static U __thiscall rpr_people(U *self, U a) { h6_note<0x7b6180>((U)(uintptr_t)self, a), *(U *)0x1306cd0 = (U)(uintptr_t)self, self[0] = ic_p(0x1e000); return (U)(uintptr_t)self; }
static void rpr_end(Rng &r) {
    rpq_table(0x1c000, 0x1e000, {{0, (void *)&h6tv<0x7000000, U>}, {4, (void *)&h6tv<0x7000004, U>}});
    U k = 0;
    for (U g : RPR_KEPT) {
        const U at = 0x1c000 + k++ * 0x20;
        *arena<U>(at) = ic_p(0x1e000), *arena<U>(at + 4) = ic_p(0x1e000), *arena<U>(at + 0x18) = r.range(0, 2) ? ic_p(at) : 0;
        *(U *)(uintptr_t)g = r.range(0, 2) ? ic_p(at) : 0;
    }
}
// the program's start
static U __fastcall rpr_disk(U **name) { re_note_bytes(0xc16d10, *name); return ic_p(0x1c000); }
static U __thiscall rpr_folder(void *self, U **path) { h6_note<0x7000034>((U)(uintptr_t)self), re_note_bytes(0x7000034, *path); return dev_next(); }
static void __fastcall rpr_copied(U **to, U **from) { nb_note(0x458840, *to), nb_note(0x458841, *from), dev_note(0x458840, (*to)[1]); for (U i = 0; i < (*to)[1]; i++) dev_note(0x458840, ((uint16_t *)(uintptr_t)(*to)[3])[i]); }
static void __fastcall rpr_pictures(U *it) { dev_note(0xbd3bf0, 1), it[0] = dev_next(), it[1] = dev_next() % 6 ? ~0u : dev_next() % 100; }
static void rpr_write(char *to, const char *words) { while ((*to++ = *words++)) {} }
static void __thiscall rpr_wrong(U *it, char *to, U size) { dev_note(0xbf9a00, it[0]), dev_note(0xbf9a00, it[1]), dev_note(0xbf9a00, size), rpr_write(to, dev_next() % 2 ? "No card" : ""); }
static U __stdcall rpr_message(U over, const char *words, const char *title, U how) { dev_note(0xf263f8, over), ra_letters(0xf263f8, words), ra_letters(0xf263f8, title), dev_note(0xf263f8, how); return dev_next(); }
static U __fastcall rpr_has_file(const char *name) { ra_letters(0x438a70, name); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static U *__fastcall rpr_no_bytes(U which) { dev_note(0xbd0520, which & 0xff); return re_text("", true); }
static U __stdcall rpr_where(U program, char *to, U size) {
    static const char *const PLACES[] = {"C:\\Games\\RCT3\\RCT3plus.exe", "RCT3plus.exe", "\\x", "C:\\"};
    dev_note(0xf260dc, program), dev_note(0xf260dc, size), rpr_write(to, re_one_of(PLACES));
    return dev_next();
}
static U __stdcall rpr_folder_now(const char *path) { ra_letters(0xf260d8, path); return dev_next(); }
static void __fastcall rpr_looked(U *it) { dev_note(0xc03a50, 1), it[0] = dev_next(), it[1] = dev_next(); }
static U __fastcall rpr_whole(const char *folder, uint8_t how) { folder ? ra_letters(0x457fa0, folder) : dev_note(0x457fa0, 0), dev_note(0x457fa0, how); return (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static U __stdcall rpr_key(U root, const char *name, U *key) { dev_note(0xf26004, root), ra_letters(0xf26004, name), *key = dev_next(); return dev_next() % 3 ? 0 : dev_next() | 1; }
static U __stdcall rpr_value(U key, const char *name, U none, U *kind, char *to, U *size) {
    dev_note(0xf26000, key), ra_letters(0xf26000, name), dev_note(0xf26000, none), dev_note(0xf26000, kind != nullptr), dev_note(0xf26000, *size), dev_note(0xf26000, to ? h6_at(to) : 0);
    if (to) return rpr_write(to, "Install again"), 0;
    *size = dev_next() % 40;
    const U k = dev_next() % 4;
    return k == 0 ? 0 : k == 1 ? 2 : k == 2 ? 0xeb : 0xea;
}
static U __stdcall rpr_key_gone(U key) { dev_note(0xf26008, key); return dev_next(); }
static U __fastcall rpr_window(U program, U before, U line, const char *name, U x, U y, U wide, U high, U full, U one) {
    for (U v : {program, before, line, x, y, wide, high, full, one}) dev_note(0xc07f80, v);
    ra_letters(0xc07f80, name);
    return dev_next() % 4 ? ic_p(0x1c100) : 0;
}
static U __thiscall rpr_card(void *maker, const U *screen, U buffers, U a, U b, U c) {
    h6_note<0xc045a0>((U)(uintptr_t)maker, buffers, a, b, c);
    for (int i = 0; i < 6; i++) dev_note(0xc045a0, screen[i]);
    dev_note(0xc045a0, (uint8_t)screen[6]);
    return ic_p(0x1c040);
}
static U __fastcall rpr_begun_by(U time) { dev_note(0x475170, time); return dev_next(); }
template <U AT> static U __fastcall rpr_one(U a) { dev_note(AT, h6_v(a)); return dev_next(); }
template <U AT> static U __fastcall rpr_two(U a, U b) { dev_note(AT, a), dev_note(AT, b); return dev_next(); }
static U __fastcall rpr_two_bytes(U a, uint8_t b) { dev_note(0x4797b0, a), dev_note(0x4797b0, b); return dev_next(); }
static U __fastcall rpr_three(U a, U b, U c) { dev_note(0x4796f0, a), dev_note(0x4796f0, b), dev_note(0x4796f0, c); return dev_next(); }
static U __fastcall rpr_shown(uint8_t a, uint8_t b, U c, U d, U e, U f) { for (U v : {(U)a, (U)b, c, d, e, f}) dev_note(0x4572e0, v); return dev_next(); }
static U __thiscall rpr_pack_named(void *pack, const char *name) { h6_note<0xc161e0>((U)(uintptr_t)pack), ra_letters(0xc161e0, name); return dev_next(); }
static const U RPR_SET[] = {0x13d2a90, 0x10f2ec0, 0x10f2ec4, 0x13d3170, 0x13d3174, 0x13d3178, 0x13d317c, 0x10f2f30, 0x1106dbc, 0x1106dc0, 0x12f4618};
static const U RPR_READ[] = {0x1106e38, 0x1106c8c, 0x1106c98, 0x1106c9c, 0x1106ca0, 0x1106ca4, 0x1106ca8, 0x1106cac, 0x1106cb0, 0x1106cb4, 0x1106cb8, 0x10edab8, 0x10ed690, 0x10ed668, 0x10ed67c, 0x10ed7bc, 0x10eda90, 0x13d3180, 0x13d0e04, 0xf263f8, 0xf260dc,
    0xf260d8, 0xf26000, 0xf26004, 0xf26008};
static void rpr_start(Rng &r) {
    for (U g : RPR_SET) *(U *)(uintptr_t)g = r.next();
    for (U g : RPR_READ) *(U *)(uintptr_t)g = r.range(0, 1) ? r.next() : 0;
    *(U *)0x10ed690 = (U)r.range(0, 4), *(U *)0x13d3180 = r.range(0, 1) ? ic_p(0x1c0c0) : 0;
    *(void **)0xf263f8 = (void *)rpr_message, *(void **)0xf260dc = (void *)rpr_where, *(void **)0xf260d8 = (void *)rpr_folder_now, *(void **)0xf26000 = (void *)rpr_value, *(void **)0xf26004 = (void *)rpr_key, *(void **)0xf26008 = (void *)rpr_key_gone;
    rpq_table(0x1c000, 0x1e000, {{0x34, (void *)rpr_folder}});
    *arena<U>(0x1c308) = ic_p(0x1c080), rpq_table(0x1c040, 0x1e100, {{0xcc, (void *)&rpq_there<0x70000cc, 0x1c308>}, {0xc, (void *)&h6tv<0x700000c, U>}}), rpq_table(0x1c080, 0x1e200, {{0x18, (void *)&rpq_yes<0x7000018>}});
    *(U *)0x12f4618 = ic_p(0x1c200), rc_noise(r, 0x1c200, 0x1c220), arena<uint8_t>(0x1c200)[1] = (uint8_t)(r.range(0, 1) ? r.next() : 0);
}
// films
static U **__thiscall rpr_film(void *self, U **to) {
    static const char *const FILMS[] = {"Movie0001.avi", "Movie0012.wmv", "Movie0907.avi", "Movie1000.avi", "Movie00x1.avi", "Movie000.avi", "Movie0a00.avi", "Moviex001.avi", "Movie000x.avi", "Movie00000.avi", "", "xxxxx0032.zzz"};
    h6_note<0x700000c>((U)(uintptr_t)self), *to = re_text(FILMS[(*arena<U>(0x1c300) + dev_next() % 2) % 12], true), **to = 1 + dev_next() % 2;
    return to;
}
static void rpr_films(Rng &r) {
    rpl_folder(r), *arena<void *>(0x1c12c) = (void *)rpr_film, *arena<void *>(0x1c124) = (void *)rpq_goes_on, *arena<void *>(0x1c130) = (void *)&rpq_there<0x7000010, 0x1c304>, *arena<U>(0x1c304) = r.range(0, 5) ? 0xffffff00 : 0xffffff01;
    *arena<uint8_t>(IC_SELF + 4) = (uint8_t)(r.range(0, 7) ? r.range(1, 255) : 0);
    ic_self(0xc) = ic_one_of(r, 640u, 641u, 800u, 801u, 1024u, 320u, 333u), ic_self(0x10) = (U)r.range(1, 1200), ic_self(0x14) = (U)r.range(1, 120);
}
static U rpr_result(U in) { return dev_next() % in ? dev_next() % 2 : 0x80004005; }
static void rpr_words(U at, const void *what, U count) { for (U i = 0; i < count; i++) dev_note(at, h6_v(((const U *)what)[i])); }
static U __stdcall rpr_avi_file(U *file, const char *path, U how, U none) { ra_letters(0xddc778, path), dev_note(0xddc778, how), dev_note(0xddc778, none), dev_note(0xddc778, h6_at(file)), *file = dev_next(); return rpr_result(12); }
static U __stdcall rpr_avi_stream(U file, U *stream, const void *about) { dev_note(0xddc772, file), dev_note(0xddc772, h6_at(stream)), rpr_words(0xddc772, about, 0x23), *stream = dev_next(); return rpr_result(12); }
static U __stdcall rpr_avi_asked(U a, U b, U count, U *streams, U **all) {
    for (U v : {a, b, count, h6_at(streams)}) dev_note(0xddc76c, v);
    rpr_words(0xddc76c, all[0], 11), all[0][1] = dev_next(), all[0][4] = dev_next();
    return dev_next() % 6 ? 1 : dev_next() & ~1u;
}
static U __stdcall rpr_avi_packed(U *packed, U stream, const U *how, U none) { dev_note(0xddc766, h6_at(packed)), dev_note(0xddc766, stream), rpr_words(0xddc766, how, 11), dev_note(0xddc766, how[8] == (U)(uintptr_t)how), dev_note(0xddc766, none), *packed = dev_next(); return rpr_result(12); }
static U __stdcall rpr_avi_format(U packed, U at, const void *picture, U size) { dev_note(0xddc760, packed), dev_note(0xddc760, at), rpr_words(0xddc760, picture, 10), dev_note(0xddc760, size); return rpr_result(6); }
static void rpr_old_film(Rng &r) { rpr_films(r), *(U *)0x12f4618 = ic_p(0x1c400), *arena<uint8_t>(0x1c400) = (uint8_t)r.range(0, 1), *(U *)0x10f2f6c = r.next(); }
// (the system's own objects: a maker of profiles at 0x1d000, a profile, a writer at 0x1d080, inputs at 0x1d0c0 on, ways at 0x1d140 on)
template <U AT> static U __stdcall rpr_let_go(U self) { dev_note(AT, self); return 0; }
static U __stdcall rpr_library(const char *name) { ra_letters(0xf260d0, name); return dev_next() % 25 ? 0x57ac : 0; }
static U __stdcall rpr_makes_profiles(U *to) { dev_note(0x1d001, h6_at(to)), *to = ic_p(0x1d000); return rpr_result(25); }
static U __stdcall rpr_makes_writer(U none, U *to) { dev_note(0x1d002, none), dev_note(0x1d002, h6_at(to)), *to = ic_p(0x1d080); return rpr_result(25); }
static U __stdcall rpr_its_function(U library, const char *name) { dev_note(0xf260d4, library), ra_letters(0xf260d4, name); return dev_next() % 25 == 0 ? 0 : (U)(uintptr_t)(name[8] == 'P' ? (void *)rpr_makes_profiles : (void *)rpr_makes_writer); }
static int __cdecl rpr_wide_print(uint16_t *to, U form, ...) {
    va_list all;
    va_start(all, form);
    dev_note(0xdde6c9, form);
    if (form == 0xf2b980) for (int i = 0; i < 10; i++) dev_note(0xdde6c9, va_arg(all, U));
    else {
        const uint16_t *const words = va_arg(all, const uint16_t *);
        for (int i = 0; words[i]; i++) dev_note(0xdde6c9, words[i]);
        dev_note(0xdde6c9, va_arg(all, U));
    }
    va_end(all), to[0] = (uint16_t)dev_next();
    return 1;
}
static U __stdcall rpr_profile(U self, const uint16_t *words, U *to) { dev_note(0x7100014, self), dev_note(0x7100014, words[0]), dev_note(0x7100014, h6_at(to)), *to = dev_next(); return rpr_result(25); }
static U __stdcall rpr_by_profile(U self, U profile) { dev_note(0x7200010, self), dev_note(0x7200010, profile); return rpr_result(25); }
static U __stdcall rpr_to_file(U self, const uint16_t *path) { dev_note(0x7200014, self), dev_note(0x7200014, path[0]); return rpr_result(25); }
static U __stdcall rpr_inputs(U self, U *count) { dev_note(0x7200018, self), *count = dev_next() % 5; return rpr_result(25); }
static U __stdcall rpr_input(U self, U which, U *to) { dev_note(0x720001c, self), dev_note(0x720001c, which), *to = ic_p(0x1d0c0 + which % 4 * 0x10); return rpr_result(20); }
static U __stdcall rpr_input_put(U self, U which, U way) { dev_note(0x7200020, self), dev_note(0x7200020, which), dev_note(0x7200020, way); return rpr_result(6); }
static U __stdcall rpr_ways(U self, U which, U *count) { dev_note(0x7200024, self), dev_note(0x7200024, which), *count = dev_next() % 7; return rpr_result(15); }
static U __stdcall rpr_way(U self, U input, U which, U *to) { dev_note(0x7200028, self), dev_note(0x7200028, input), dev_note(0x7200028, which); *to = ic_p(0x1d140 + which % 4 * 0x10); return rpr_result(20); }   // (written even when it fails)
static U __stdcall rpr_writer_begun(U self) { dev_note(0x720002c, self); return rpr_result(5); }
static U __stdcall rpr_input_name(U self, U to, uint16_t *length) {
    dev_note(0x7300018, self), dev_note(0x7300018, to);
    if (!to) *length = (uint16_t)(dev_next() % 5 ? 6 : 0);
    return rpr_result(20);
}
static int __cdecl rpr_same_words(U words, U other) { dev_note(0xdde697, words), dev_note(0xdde697, other); return dev_next() % 3 ? 0 : (int)(dev_next() | 1); }
template <U AT> static U __stdcall rpr_way_kind(U self, U to, U *size) {
    dev_note(AT, self), dev_note(AT, to), dev_note(AT, *size);
    if (!to) return *size = 0x48 + dev_next() % 8, rpr_result(20);
    U *const words = (U *)(uintptr_t)to;
    for (U i = 0; i < 4; i++) words[i] = ((const U *)0xf2b4a8)[i], words[4 + i] = ((const U *)0xf2b448)[i];
    if (dev_next() % 3) words[dev_next() % 8] ^= 1u << dev_next() % 32;
    words[0x11] = ic_p(0x1d300);
    return rpr_result(20);
}
template <U AT> static U __stdcall rpr_way_set(U self, U kind) { dev_note(AT, self), dev_note(AT, kind); return rpr_result(6); }
static void __thiscall rpr_name_room(U *to, U length) { dev_note(0x468900, length), to[0] = ic_p(0x1d200); }
static void __thiscall rpr_kind_room(U *to, U size) { dev_note(0x468960, size), dev_note(0x468960, to[0]), dev_note(0x468960, to[1]), to[0] = ic_p(0x1d400), to[1] = size; }
static void __thiscall rpr_kind_gone(const U *it) { dev_note(0x468940, it[0]), dev_note(0x468940, it[1]); }
static void rpr_new_film(Rng &r) {
    rpr_films(r), *(void **)0xf260d0 = (void *)rpr_library, *(void **)0xf260d4 = (void *)rpr_its_function;
    rpq_table(0x1d000, 0x1e000, {{0x14, (void *)rpr_profile}});
    rpq_table(0x1d080, 0x1e100, {{0x10, (void *)rpr_by_profile}, {0x14, (void *)rpr_to_file}, {0x18, (void *)rpr_inputs}, {0x1c, (void *)rpr_input}, {0x20, (void *)rpr_input_put}, {0x24, (void *)rpr_ways}, {0x28, (void *)rpr_way}, {0x2c, (void *)rpr_writer_begun}});
    for (U i = 0; i < 4; i++) rpq_table(0x1d0c0 + i * 0x10, 0x1e200, {{8, (void *)&rpr_let_go<0x7300008>}, {0x18, (void *)rpr_input_name}, {0x10, (void *)&rpr_way_kind<0x7300010>}, {0x14, (void *)&rpr_way_set<0x7300014>}}), rpq_table(0x1d140 + i * 0x10, 0x1e300, {{8, (void *)&rpr_let_go<0x7400008>}, {0x10, (void *)&rpr_way_kind<0x7400010>}, {0x14, (void *)&rpr_way_set<0x7400014>}});
    rc_noise(r, 0x1d300, 0x1d360), *arena<uint16_t>(0x1d33e) = (uint16_t)r.range(0, 32);
}
// the first pictures
static U *__thiscall rpr_picture(U *to, const char *name, U places, U one) { ra_letters(0x403f30, name), h6_note<0x403f30>((U)(uintptr_t)to, places, one), to[0] = dev_next(); return to; }
static U *__thiscall rpr_picture_named(U *to, U **name, U places, U one) { re_note_bytes(0x403e50, *name), h6_note<0x403e50>((U)(uintptr_t)to, places, one), to[0] = dev_next(), to[2] = dev_next() % 2 ? dev_next() : 0; return to; }
static U **__fastcall rpr_language(U **to) { static const char *const ALL[] = {"English", "Chinese", "SChinese"}; dev_note(0x453630, 1), *to = re_text(re_one_of(ALL)); return to; }
static U __thiscall rpr_differs(U **text, U **other) { nb_note(0xbce970, *text), nb_note(0xbce970, *other); return dev_next() % 3 ? dev_next() | 1 : 0; }
static U __thiscall rpr_shown_part(U *self, const U *from, const U *to, U how) { h6_note<0x6a3b60>((U)(uintptr_t)self, from[0], from[1], to[0], to[1], how); return (U)(uintptr_t)self; }
static U *__thiscall rpr_way_of(U *to, U how, U a, U b, U c) { for (U v : {how, a, b, c}) dev_note(0xbd1940, v); to[0] = dev_next(); return to; }
static void __thiscall rpr_way_kept(void *self, const U *way) { h6_note<0xbd34e0>((U)(uintptr_t)self), dev_note(0xbd34e0, way[0]); }
// money
static U *__thiscall rpr_free_word(U *ref, const char *name, U table, U one) { ra_letters(0x4040f0, name), dev_note(0x4040f0, table), dev_note(0x4040f0, one), ref[0] = dev_next(), ref[2] = re_text(re_one_of(RE_WORDS))[3]; return ref; }   // (never none)
static void rpr_money(Rng &r) {
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x1c000), a[1] = r.range(0, 2) ? (U)r.range(-2000000, 2000000) : r.range(0, 1) ? (U)r.range(-120, 120) : r.next(), a[2] = (r.next() & ~0xffu) | (r.range(0, 2) ? 0 : (U)r.range(1, 255));
    *(U *)0x10ed6b8 = r.next();
}
// an object listed
static U __thiscall rpr_made_4(U *self, U none, U **looks, U of, U in) { h6_note<0x554a30>((U)(uintptr_t)self, none, of, in), nb_note(0x554a30, *looks), self[0] = ic_p(0x1e200); return (U)(uintptr_t)self; }
template <U AT> static U __thiscall rpr_made_5(U *self, U none, U **looks, U of, U in, U last) { h6_note<AT>((U)(uintptr_t)self, none, of, in, last), nb_note(AT, *looks), self[0] = ic_p(0x1e200); return (U)(uintptr_t)self; }
static U __thiscall rpr_group(U *self, U none, U **looks, U *words, U which, U in, U last) { h6_note<0x6755a0>((U)(uintptr_t)self, none, which, in, last), nb_note(0x6755a0, *looks), nb_note(0x6755a1, words), --words[0], self[0] = ic_p(0x1e200); return (U)(uintptr_t)self; }
static U __thiscall rpr_other(U *self, U none, U no_looks, U of, U in) { h6_note<0xa3c680>((U)(uintptr_t)self, none, no_looks, of, in), self[0] = ic_p(0x1e200); return (U)(uintptr_t)self; }
static U __thiscall rpr_takes(void *self, U kind) { h6_note<0x700010c>((U)(uintptr_t)self, kind); return (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
static void *__cdecl rpr_item_alloc(U size) { return (size == 0x16c || size == 0x174 || size == 0x15c) && dev_next() % 6 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static void rpr_object(Rng &r) {
    const U id = *(U *)0x12f4b34;
    const int which = r.range(0, 5);   // (which it is; none of them now and then)
    const U ids[] = {0x12f4b34, 0x13ce94c, 0x1310f90, 0x13428b8};
    for (int i = 0; i < 4; i++) *(U *)(uintptr_t)ids[i] = i == which || (which > 3 && i >= which - 3) || r.range(0, 5) == 0 ? id : 5;
    arena<U>(0x60)[0] = r.range(0, 15) ? *arena<U>(IC_HANDLES + (U)(r.range(0, 5) ? r.range(0, 5) : r.range(6, 8)) * 0x10 + 0xc) : 0;
    rpm_table(0, (void *)&h6tv<0x7000000, U>);
    *arena<void *>(0x1e01c) = (void *)&rpq_yes<0x700001c>, *arena<void *>(0x1e30c) = (void *)rpr_takes, *arena<void *>(0x1e310) = (void *)&h6tv<0x7000110, U>, *arena<void *>(0x1e2f4) = (void *)&h6tv<0x70000f4>;
    for (int k = 0; k < 6; k++) {
        ic_part(k, 0) = ic_p(0x1e000), ic_part(k, 0x54) = ic_p(0x1c500), ic_part(k, 0xcc) = ic_p(0x1c600);
        for (U at : {0x48u, 0xb8u, 0xbcu}) ic_part(k, at) = ic_p(0x1c800 + at * 0x10);
    }
    for (U at : {0x48u, 0xb8u, 0xbcu}) re_text_at(r, 0x1c800 + at * 0x10, at == 0x48 ? "Family" : at == 0xb8 ? "Wheel" : "Bench");
    rc_noise(r, 0x1c500, 0x1c540), rc_noise(r, 0x1c600, 0x1c680), re_text_at(r, 0x1c700, r.range(0, 1) ? "Benches" : ""), *arena<U>(0x1c660) = r.range(0, 3) ? ic_p(0x1c710) : 0, *arena<U>(0x1c65c) = r.range(0, 1) ? r.next() | 1 : 0;
    if (r.range(0, 1)) *arena<U>(0x1c604) &= ~(1u << 25);
    *arena<uint8_t>(IC_SELF + 0x141) = (uint8_t)(r.range(0, 2) ? 0 : r.range(1, 255));
    U before = IC_SELF + 0xf0;
    const int n = r.range(0, 3);
    for (int i = 0; i <= n; i++) {
        const U node = 0x1c000 + (U)i * 0x10, item = 0x1c080 + (U)i * 0x200;
        *arena<U>(before) = ic_p(node), before = node, *arena<U>(node) = 0, *arena<U>(node + 8) = ic_p(item), *arena<U>(item) = ic_p(0x1e200);
        if (item + 0x130 < 0x1c500) *arena<U>(item + 0x130) = r.next();
    }
    *(U *)0x13d05e0 = r.range(0, 1) ? ic_p(0x1d000) : 0, *(U *)0x1306194 = r.range(0, 2) ? ic_p(0x1d000) : 0, *arena<uint8_t>(0x1d188) = (uint8_t)r.range(0, 1), *arena<uint8_t>(0x1d189) = (uint8_t)r.range(0, 1);
    *(U *)0x1106e38 = ic_p(0x1d200), *arena<U>(0x1da44) = r.next(), *(U *)0x12f81ac = r.next();
}
static U __cdecl rpr_ages_kept() { dev_note(0x708520, 1), *(U *)0x1306194 = ic_p(0x1d000); return ic_p(0x1d000); }
// who news is about
static U __thiscall rpr_face(void *self, U a, U b, U which, RpnReference whose, U how) { h6_note<0x4d60a0>((U)(uintptr_t)self, a, b, which, how), rpn_let_go(0x4d60a1, whose.words); return (U)(uintptr_t)self; }
static U __thiscall rpr_sign(void *self, U a, U b, U which, RpnReference whose) { h6_note<0x4d14b0>((U)(uintptr_t)self, a, b, which), rpn_let_go(0x4d14b1, whose.words); return (U)(uintptr_t)self; }
static U *__thiscall rpr_shared(U *ref, const U *from) {
    dev_note(0x4caa70, h6_at((void *)(uintptr_t)from[1])), dev_note(0x4caa70, from[4] == (U)(uintptr_t)from);
    U *const head = *(U **)(uintptr_t)(from[1] + 0x20);
    ref[0] = 0xf26ae0, ref[1] = from[1], ref[2] = head[0], ref[3] = (U)(uintptr_t)head, ref[4] = (U)(uintptr_t)ref;
    ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)(ref + 2), head[0] = (U)(uintptr_t)(ref + 2);
    return ref;
}
static U **__thiscall rpr_own_name(U **to, U own) { dev_note(0x41c740, own), *to = re_text(re_one_of(RE_WORDS)); return to; }
static U __thiscall rpr_shown_as(void *self, U maker, U **name) { h6_note<0x6af7e0>((U)(uintptr_t)self, maker), nb_note(0x6af7e0, name ? *name : nullptr); return (U)(uintptr_t)self; }
static void __thiscall rpr_picture_set(void *self, const U *ref, U none) { h6_note<0x6b0230>((U)(uintptr_t)self, none), dev_note(0x6b0230, (U)(uintptr_t)ref == 0x13049e4 ? 1 : ref[0]); }
static U *__thiscall rpr_picture_found(U *ref, const char *name, U table, U one) { ra_letters(0x41cb90, name), dev_note(0x41cb90, table), dev_note(0x41cb90, one), ref[0] = dev_next(); return ref; }
static U *__thiscall rpr_key_found(U *ref, U **name, U table, U one) { re_note_bytes(0x410c90, *name), dev_note(0x410c90, table), dev_note(0x410c90, one), ref[0] = dev_next(); return ref; }
static const char *const RPR_THOUGHTS[] = {"#KEY#", "%ME% is here", "abc", "##", "#", "", "#x", "x#", "a %ME%", "#y#", "#xyz", "xyz#"};
static U **__thiscall rpr_thinks(void *self, U **to) { h6_note<0x4caab0>((U)(uintptr_t)self), *to = re_text(re_one_of(RPR_THOUGHTS)); return to; }
static U *__thiscall rpr_colour(U *to, U red, U green, U blue) { for (U v : {red, green, blue}) dev_note(0x402bf0, v); to[0] = dev_next(); return to; }
static void *__cdecl rpr_news_alloc(U size) { return (size == 0x170 || size == 0x160 || (size == 0x12c && ic_self(0xe8))) && dev_next() % 6 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
static void __cdecl rpr_give(uint8_t *area, void *) {
    U *const a = (U *)area, handle = arena<U>(0x60)[0], *const head = *(U **)(uintptr_t)(handle + 0x20);
    a[0] = 0xf26ae0, a[1] = handle, a[2] = head[0], a[3] = (U)(uintptr_t)head, a[4] = (U)(uintptr_t)a;
    ((U *)(uintptr_t)head[0])[1] = (U)(uintptr_t)(a + 2), head[0] = (U)(uintptr_t)(a + 2);
    for (int i = 0; i < 3; i++) a[5 + i] = arena<U>(0x60)[1 + i];
}
static void rpr_about(Rng &r) {
    nt_handles();
    const U id = *(U *)0x12f4c64;
    for (U one : {0x12f4c64u, 0x12f51b4u, 0x13cdf10u, 0x13ce968u, 0x12f0020u}) *(U *)(uintptr_t)one = r.range(0, 1) ? id : 5;
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 7) ? *arena<U>(IC_HANDLES + (U)(r.range(0, 5) ? r.range(0, 5) : r.range(6, 9)) * 0x10 + 0xc) : 0, *arena<U>(0x1c008 + k * 0x40) = r.range(1, 9);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), a[1] = (U)r.range(-1, 18), a[2] = r.range(0, 1) ? ic_p(0x1c600) : 0, a[3] = r.range(0, 1) ? ic_p(0x1c640) : 0;
    static const char *const NAMES[] = {"Hungry", "", "x"};
    rpp_text(r, 0x1c680, NAMES), *arena<U>(0x1c640) = ic_p(0x1c680), rpp_text(r, 0x1c700, NAMES), *(U *)0x12f4e48 = ic_p(0x1c500), *arena<U>(0x1c508) = r.range(0, 3) ? ic_p(0x1c710) : 0, *arena<uint8_t>(0x1c504) = 0;
    ic_self(0xe8) = 0, *(U *)0x1103b9c = r.range(0, 3) ? r.next() | 1 : 0;
    *arena<void *>(0x1e004) = (void *)ic_class, *arena<void *>(0x1e00c) = (void *)&rpq_there_of<0x700000c, 0x1c800>, *arena<void *>(0x1e10c) = (void *)&h6tv<0x710000c, U>, *arena<U>(0x1c800) = r.range(0, 3) ? r.next() | 1 : 0;
    for (int k = 0; k < 6; k++) {
        const U words = 0x1ca00 + (U)k * 0x60;
        for (U j = 0; j < 6; j++) ic_part(k, 0x10 + j * 8) = ic_p(0x1e000);   // (its looks are a part of the part)
        ic_part(k, 0) = ic_p(0x1e000), ic_part(k, 4) = ic_p(IC_CLASSES + (U)r.range(0, 7) * 0x20), ic_part(k, 0xb8) = ic_p(0x1e100), ic_part(k, 0xd0) = (U)r.range(-1, 3), rpp_text(r, words, RPR_THOUGHTS), ic_part(k, 0x68) = ic_p(words);
    }
}
#else
    {
        const U NONE = 0x12f5544;
        const auto texts = [](RprStubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        const std::pair<uint32_t, void *> gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, files = {0xbe5570, (void *)rpl_files}, files_gone = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, own_name = {0x458150, (void *)&re_named<0x458150>}, saved_in = {0x4585d0, (void *)&re_named<0x4585d0>},
            digit = {0xdde81c, (void *)rpq_digit}, print = {0xddcdb5, (void *)rpm_print}, number = {0xcd23d0, (void *)&re_number<0xcd23d0>}, full_name = {0x6a39d0, (void *)rpq_full_name};
        // the program's end and its start
        {
            RprStubs ends = {{0xbcdfc0, (void *)rpr_room_or_none}, {0xbce000, (void *)rpr_freed}, {0x7b6180, (void *)rpr_people}, {0x7fafc0, (void *)&re_struct_gone<0x7fafc0>}};
            rpr_told<0x814b00, 0x988a40, 0x9eb970, 0xa0bc10, 0x620d90, 0x79bfd0, 0x42e930, 0x4ded30, 0x6926e0, 0xa9ec10, 0x8e3040, 0x470e90, 0x512480, 0x8b09b0, 0x9c6030, 0x409db0, 0x410710, 0x9c51c0, 0x9f3eb0, 0x9daad0, 0xa90e10, 0xa271d0, 0x963e20, 0x93d580, 0xb6b560,
                0x49df20, 0x4b4880, 0x757b10, 0x4cc400, 0xb90f70, 0x53c4e0, 0x47c200, 0x680890, 0x6b2d90, 0x83fa90, 0x874c30, 0x702f80, 0x445ff0, 0xb967e0, 0x8e6130, 0x85bce0, 0x47eb50, 0x9655a0, 0x8545c0, 0x9de660, 0x87b550, 0x409ec0, 0x40d980, 0xce92a0, 0xcefda0, 0x49abb0,
                0x425b60, 0x4823a0, 0x9df9e0, 0x884310, 0x4a0e30, 0xb92560, 0xa2aed0, 0xa2a190, 0xb341e0, 0xb10970, 0x7fa7c0, 0xcee290, 0x7260e0, 0x744f00, 0xa0ac90, 0x6ef410, 0x492330, 0x42dde0, 0x497e70, 0xcc2420, 0xcc2a70, 0x983700, 0xa1f9f0, 0x4965e0, 0x8f9310, 0x806230,
                0xbecf30, 0x43ff10>(ends);
            rpr_ended<0x4456e0, 0x7b50d0, 0x76e000, 0x4ccdb0, 0xb91210, 0x4782d0, 0x478630, 0xae7cf0, 0x7be130, 0x811a00, 0x7321d0, 0x73ab90, 0xac3e40, 0xba5e50, 0xcdcf10, 0xaf0a10, 0x618f10, 0xa04380, 0x48b990, 0x752380>(ends);
            RprStubs starts = texts({{0x4573e0, (void *)&h6sv<0x4573e0, U>}, {0x458820, (void *)&re_named<0x458820>}, {0x458130, (void *)&re_named<0x458130>}, own_name, saved_in, {0x458170, (void *)&re_named<0x458170>}, {0x4583a0, (void *)&re_named<0x4583a0>}, {0xc16d10, (void *)rpr_disk},
                {0xbe45e0, (void *)&rpl_bytes_ask<0xbe45e0, 2>}, {0x458840, (void *)rpr_copied}, {0xdde33d, (void *)&h6cv<0xdde33d, U>}, {0x475170, (void *)rpr_begun_by}, IC_T(464960), {0xbd3bf0, (void *)rpr_pictures}, {0xbf9a00, (void *)rpr_wrong}, {0x4470b0, (void *)&rpr_one<0x4470b0>},
                {0x438a70, (void *)rpr_has_file}, {0xbd0520, (void *)rpr_no_bytes}, {0xc03a50, (void *)rpr_looked}, {0x457fa0, (void *)rpr_whole}, {0xc03a80, (void *)rpj_own}, {0xc07c80, (void *)&rpr_one<0xc07c80>}, {0xc07f80, (void *)rpr_window}, {0xc04430, (void *)&ic_single<0xc04430>},
                {0xc045a0, (void *)rpr_card}, {0x479630, (void *)&rpr_two<0x479630>}, {0x9402f0, (void *)&rpr_one<0x9402f0>}, IC_T(c0bed0, U), {0xc161e0, (void *)rpr_pack_named}, IC_T(be3820, U, U), IC_T(c0fdb0), {0x4572e0, (void *)rpr_shown}, {0xc08310, (void *)&rpr_one<0xc08310>},
                {0x4797b0, (void *)rpr_two_bytes}, {0x4796f0, (void *)rpr_three}, IC_T(4837e0)});
            rpr_told<0x47aea0, 0xcc0a40, 0xbca920, 0xbca980, 0xce1b20, 0xcee2f0, 0xbbffa0, 0xce1de0, 0xcd1ef0, 0xbbe1a0, 0xbc0430, 0xcc26c0, 0xbcb660, 0xbc95b0, 0xccdd70, 0xbc3a80, 0xbcc810, 0xbb3b00, 0xbb38b0, 0xbb3650, 0xbb3400, 0xbb31b0, 0xbb2f60, 0xbb2d10, 0xbb2ac0, 0xbb2810,
                0xbcd2a0, 0xbbf5b0, 0xce5e40, 0xcf1770, 0xbcca60, 0xbbdf50, 0xbcd720, 0xbcd4f0, 0xbca120, 0xccdb30, 0xccd900, 0xbbe7f0, 0xbbe810, 0xbcccb0, 0xbcd950, 0xbc9a50, 0xcc0c90, 0xbc01e0, 0xccb300, 0xccd6c0, 0xce2940, 0xbccf00, 0xbc0680, 0xbb5e00, 0xbc9800, 0x456f60, 0xc08110,
                0xc03a70, 0xbd3c10>(starts);
            for (int which = 0; which < 2; which++) {
                std::vector<U> globals(which ? RPR_SET : RPR_KEPT, which ? RPR_SET + sizeof RPR_SET / 4 : RPR_KEPT + sizeof RPR_KEPT / 4);
                Test t1{which ? 0x458a10u : 0x478a30u, [which](Rng &r) {
                    h6_fresh(r), *arena<U>(0x2c) = 0x4000;
                    which ? rpr_start(r) : rpr_end(r);
                }, [which, globals](void *fn) {
                    rpr_globals = globals;
                    const U *const a = arena<U>(0x60);
                    return rpr_call([&] { return which ? ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]) : (((void(__cdecl *)())fn)(), 0u); });
                }};
                t1.iterations = 3000;
                if (which) globals.insert(globals.end(), RPR_READ, RPR_READ + sizeof RPR_READ / 4);
                h6_with(t1, which ? starts : ends, globals);
                quick(t1);
            }
        }
        static const std::vector<NcCase> cases = {
            {{0x469c00, NONE, true, 0, {}, texts({IC_T(4686d0), files, files_gone, own_name, saved_in, digit, print, {0xddc778, (void *)rpr_avi_file}, {0xddc772, (void *)rpr_avi_stream}, {0xddc76c, (void *)rpr_avi_asked}, {0xddc766, (void *)rpr_avi_packed}, {0xddc760, (void *)rpr_avi_format},
                {0xdde54d, (void *)&h6cv<0xdde54d, U, U>}}), {}, rpr_old_film, 'w'}, 't', {0x12f4618, 0x10f2f6c}},
            {{0x4689f0, NONE, true, 0, {}, texts({IC_T(4686d0), files, files_gone, own_name, saved_in, digit, {0xdde6c9, (void *)rpr_wide_print}, {0xdde697, (void *)rpr_same_words}, {0x468900, (void *)rpr_name_room}, {0x468920, (void *)&re_struct_gone<0x468920>}, {0x468960, (void *)rpr_kind_room},
                {0x468940, (void *)rpr_kind_gone}}), {}, rpr_new_film, 'w'}, 't', {0xf260d0, 0xf260d4}},
            {{0x4043c0, NONE, true, 0, {}, texts({IC_T(cd2b30, U), IC_T(bdbd90), {0x403f30, (void *)rpr_picture}, {0x403e50, (void *)rpr_picture_named}, IC_T(bd2740), {0x453630, (void *)rpr_language}, {0xbce970, (void *)rpr_differs}, {0xbd14e0, (void *)rpq_said}, gone, IC_T(403780), number,
                {0x6a3b60, (void *)rpr_shown_part}, {0xbd1940, (void *)rpr_way_of}, {0xbd34e0, (void *)rpr_way_kept}}), {}, [](Rng &r) { *(U *)0x10ec9e8 = r.next(); }, 'w'}, 't', {0x10ec9e8}},
            {{0x6be770, NONE, true, 0, {}, texts({{0x6bd4c0, (void *)&rh_wrote<0x6bd4c0, U>}, {0x6bd830, (void *)&rh_wrote<0x6bd830, U>}, {0x6bdba0, (void *)&rh_wrote<0x6bdba0, U>}, {0x6be5a0, (void *)&re_named<0x6be5a0>}, {0x4040f0, (void *)rpr_free_word}, gone}), {}, rpr_money, 'w'}, '3', {0x10ed6b8}},
            {{0x677110, 0x12f4b34, true, 1, {}, texts({{0xbcdfc0, (void *)rpr_item_alloc}, full_name, {0x554a30, (void *)rpr_made_4}, {0xba5e40, (void *)&nc_same<0xba5e40>}, {0xba5820, (void *)&rpg_says<0xba5820, U>}, {0xb33590, (void *)&rpg_says<0xb33590>}, {0x6755a0, (void *)rpr_group},
                {0x708520, (void *)rpr_ages_kept}, {0xafe510, (void *)&rpr_made_5<0xafe510>}, {0x870210, (void *)&rpr_made_5<0x870210>}, IC_T(45eea0, U), {0xa3c680, (void *)rpr_other}, IC_T(6728b0, U), IC_T(6b1330, U, U)}), {}, rpr_object, 'v'}, 't',
                {0x13ce94c, 0x1310f90, 0x13428b8, 0x13d05e0, 0x1306194, 0x1106e38, 0x12f81ac}},
            {{0x4caad0, 0x12f4c64, true, 8, {}, texts({{0xbcdfc0, (void *)rpr_news_alloc}, {0x41c740, (void *)rpr_own_name}, {0x6af7e0, (void *)rpr_shown_as}, {0x4d60a0, (void *)rpr_face}, {0x4d14b0, (void *)rpr_sign}, {0x4caa70, (void *)rpr_shared}, {0x543730, (void *)&nc_same<0x543730, U, U, U, U>},
                {0x6b0230, (void *)rpr_picture_set}, {0x4caab0, (void *)rpr_thinks}, {0x410c90, (void *)rpr_key_found}, {0xbd1420, (void *)&rpl_is_there<2>}, gone, {0x4b8610, (void *)&nc_maybe<0x4b8610>}, {0x593370, (void *)&rpq_yes<0x593370>}, {0xa89450, (void *)&nc_maybe<0xa89450, U>},
                {0x402bf0, (void *)rpr_colour}, {0x41cb90, (void *)rpr_picture_found}, IC_T(6b01e0, U, U), IC_T(6b1330, U, U), IC_T(8055c0, U)}), {}, rpr_about, 'w'}, 't', {0x12f51b4, 0x13cdf10, 0x13ce968, 0x12f0020, 0x12f4e48, 0x1103b9c}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                if (n.c.args == 8) return Result{call_in_place((uintptr_t)fn, arena<void>(IC_SELF), 0x20, rpr_give, nullptr)};
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : got;
            }};
            t1.iterations = 5000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
