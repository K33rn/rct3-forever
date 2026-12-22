// Long functions that say the same thing again and again, the nineteenth lot (forever/src/rewrite/repeats_s.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- shader source read: whole texts, from any of the modes, until they end
static void *rps_back[5];
extern "C" void __cdecl rps_stopped_says(const char *why) { ra_letters(0xcbbdd0, why), __builtin_longjmp(rps_back, 1); }   // (the program would end there)
extern "C" __attribute__((naked)) void rps_stopped() { __asm__("pushl %eax\n\tcall _rps_stopped_says"); }
__attribute__((noinline)) static U rps_read_until_stopped(void *fn) {
    if (__builtin_setjmp(rps_back)) return 0x570b;
    return ((U(__cdecl *)())fn)();
}
static const U RPS_READER[] = {0x10f45c4, 0x10f45c8, 0x13e6fe8, 0x13e6fec, 0x13e6ff0, 0x13e6ff4, 0x13f6ff8, 0x13f6ffc, 0x13f7000, 0x13f7004, 0x13f7008, 0x13f700c, 0x13f7010, 0x13f7014, 0x13f7018, 0x13f701c, 0x13f7020, 0x13f7024, 0x13f7028, 0x13f702c, 0x13f7030};
static const U RPS_SOURCE = 0x4000, RPS_LETTERS = 0x5000, RPS_LATER = 0x7000, RPS_OBJECT = 0x4100, RPS_MODES = 0x4800;
static void *__fastcall rps_source_made(U input, U room) { dev_note(0xcbd050, input), dev_note(0xcbd050, room); return arena<void>(RPS_SOURCE); }
static U __cdecl rps_more() {   // what was begun put at the start, and what comes later after it
    U *const source = arena<U>(RPS_SOURCE);
    uint8_t *const letters = (uint8_t *)(uintptr_t)source[1], *&word = *(uint8_t **)0x13f6ffc;
    const U kept = *(U *)0x13f7018 - (U)(uintptr_t)word - 1;
    dev_note(0xcbe360, kept);
    for (U i = 0; i < kept && i < 0x800; i++) letters[i] = word[i];
    U count = kept;
    for (const uint8_t *from = arena<uint8_t>(RPS_LATER) + *arena<U>(0x4080); *arena<U>(0x4084); --*arena<U>(0x4084), ++*arena<U>(0x4080)) letters[count++] = *from++;
    letters[count] = letters[count + 1] = 0;
    *(U *)0x13f7004 = source[4] = count, word = letters;
    if (dev_next() % 12 == 0) return *(uint8_t **)0x13f7018 = letters, *(uint8_t *)0x13e6fe8 = letters[0], 3 + dev_next() % 3;   // (something else: read on)
    return count > kept ? 0 : count ? 2 : 1;
}
static U __thiscall rps_included_from(void *self) { h6_note<0xcbdaf0>((U)(uintptr_t)self); return (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
template <U AT> static U __thiscall rps_letters(void *self, const char *letters) { h6_note<AT>((U)(uintptr_t)self), ra_letters(AT, letters); return (dev_next() & ~0xffu) | (dev_next() % 2); }
static const char *__thiscall rps_stands_for(void *self, const char *name) { h6_note<0xcbd2e0>((U)(uintptr_t)self), ra_letters(0xcbd2e0, name); return dev_next() % 6 ? name : re_one_of(RE_WORDS); }
// what is left of a directive's line is gathered, then read again from its start: put where it ends at the line's end
static const U RPS_GATHERED = 0x3a00;
static void __thiscall rps_gathered(void *self, const char *letters) {
    h6_note<0xcbbe20>((U)(uintptr_t)self), ra_letters(0xcbbe20, letters);
    for (U &n = *arena<U>(RPS_GATHERED); *letters && n < 0x100; n++) arena<char>(RPS_GATHERED + 4)[n] = *letters++;
}
static void __thiscall rps_read_again(void *self) {
    h6_note<0xcbe700>((U)(uintptr_t)self);
    U &n = *arena<U>(RPS_GATHERED);
    uint8_t *&next = *(uint8_t **)0x13f7018, &held = *(uint8_t *)0x13e6fe8;
    if (n && held == '\n' && next - (n - 1) > (*(uint8_t ***)0x13f7014)[1]) {
        *next = held, next -= n - 1;
        memcpy(next, arena<char>(RPS_GATHERED + 4), n);
        held = *next, *next = 0;
    }
    n = 0;
}
static void __thiscall rps_macro(void *self, const char *name, const char *what) { h6_note<0xcbd110>((U)(uintptr_t)self), ra_letters(0xcbd110, name), ra_letters(0xcbd110, what); }
static void __thiscall rps_bound(void *self, const char *name, U kind, U number, U count) { h6_note<0xcbea90>((U)(uintptr_t)self, kind & 0xff, number, count), ra_letters(0xcbea90, name); }
template <U AT> static void __cdecl rps_wrong(U self, const char *what, ...) {
    dev_note(AT, self), ra_letters(AT, what);
    va_list all;
    va_start(all, what);
    for (; *what; what++) if (what[0] == '%' && what[1] == 's') ra_letters(AT, va_arg(all, const char *));
    va_end(all);
}
static U __cdecl rps_number(const char *letters) { ra_letters(0xdde5eb, letters); return (U)atoi(letters); }
static U __cdecl rps_number_in(const char *letters, U end, U base) { ra_letters(0xde065d, letters), dev_note(0xde065d, end), dev_note(0xde065d, base); return (U)strtol(letters, nullptr, (int)base); }
static void rps_source(Rng &r) {
    static const char *const ALL[] = {"#include ", "#  include \"file.h\"\n", "\"one.h\"", "<a.h>", "#define ", "#define NAME(x) x+1\n", "#define FOO 3\r\n", "#define FOO", "#define FOO%bar\n", "#define FOO\tbar baz\n", "FOO", "a_1", "#bind tex s3", "#bind tex[4] c12\n", "#bind a[0] c1", "#bind a[x] c2",
        "#bind a q3\n", "#bind a\tc?\n", "#bind a[2]  \ts?", "#bind %", "#bind a+c1", "#bind Z9_z cx", "#bind tex[90] c9\n", "#bind tex[09] s2\n", "#bind b9[0] s9\n", "#if 0x1f\n", "#endif x\n", "#endif\n", "#endif 3 ", "#endif a_b\n", "#if 017 \n", "#if 9\n", "#elif 010\n", "#if ?\n", "#if a\n", "#elif defined b\n", "#if defined(B9)\n", "#if defined(\n", "tex[14] s1", "tex c?", "tex[", "tex\t c0", "#undef FOO\n", "#undef %", "#ifdef FOO\n", "#ifdef 9", "#ifndef FOO\n", "#ifndef +", "#if defined(FOO) && 1\n", "#if 0x12 == 3\n",
        "#if (1+2)*3 <= 4 || !5 != 6 >= 7 > 8 < 9 - 1\n", "#elif 1\n", "#elif defined(A)\n", "#else\n", "#else x", "#endif\n", "#endif", "#foo\n", "#", "\n", "\n", "\r\n", "  ", "\t", "word ", "name_1", "123 ", "0x1F", "017", "/* a\n */", "// c\n", "\"str\"", "\\\n", "&&", "||", "(", ")", "<=",
        ">=", "<", ">", "==", "!=", "!", "+", "-", "*", "/", "%", "defined(X)", "defined(Long_1) ", "defined(", "defined", "defined X\n", "?", "$", "@", ",", "&", "|", "=", ".", "3.5f", "\x81"};
    h6_fresh(r), *arena<U>(0x2c) = 0x8000;
    for (U at = 0x3800; at < 0x7c00; at += 4) *arena<U>(at) = r.next();
    const bool is_directive = r.range(0, 3) != 0;   // (a line that is read, begun with one)
    const auto written = [&](U to, int pieces) {
        U n = 0;
        for (int i = 0; i < pieces; i++) {
            const char *which;
            do which = ALL[r.range(0, (int)(sizeof ALL / sizeof *ALL) - 1)];
            while (to == RPS_LETTERS && i == 0 && is_directive && which[0] != '#');
            for (const char *one = which; *one; one++) arena<char>(to)[n++] = *one;
            if (r.range(0, 24) == 0) arena<char>(to)[n++] = 0;   // (a zero within the text)
        }
        arena<char>(to)[n] = arena<char>(to)[n + 1] = 0;
        return n;
    };
    const U count = written(RPS_LETTERS, r.range(is_directive, 9));
    *arena<U>(RPS_GATHERED) = 0, *arena<U>(0x4080) = 0, *arena<U>(0x4084) = r.range(0, 2) ? 0 : written(RPS_LATER, r.range(1, 5));
    U *const source = arena<U>(RPS_SOURCE);
    const bool is_first = r.range(0, 3) == 0, is_read = r.range(0, 1);
    source[0] = r.next(), source[1] = ic_p(RPS_LETTERS), source[2] = ic_p(RPS_LETTERS), source[3] = 0x1000, source[4] = count, source[7] = is_directive ? 1 : (U)r.range(0, 1), source[9] = is_read ? 1 : 0;
    const auto put = [](U global, U value) { *(U *)(uintptr_t)global = value; };
    put(0x10f45c4, is_first ? (U)r.range(1, 3) : 0), put(0x10f45c8, (U)r.range(1, 900));
    put(0x13f701c, is_first && r.range(0, 1) ? 0 : is_directive ? 5 : (U)r.range(0, 16) * 2 + 1);
    put(0x13f7014, is_first && r.range(0, 1) ? 0 : ic_p(RPS_SOURCE)), put(0x13f7020, r.range(0, 1) ? r.next() | 1 : 0), put(0x13f7024, r.range(0, 1) ? r.next() | 1 : 0);
    put(0x13f7004, is_read ? count : r.next()), put(0x13f7018, ic_p(is_first ? RPS_LATER : RPS_LETTERS)), put(0x13f6ffc, ic_p(is_first ? RPS_LATER : RPS_LETTERS)), put(0x13f700c, r.next()), put(0x13f7008, r.next());
    *(uint8_t *)0x13e6fe8 = is_first ? 0x7e : *arena<uint8_t>(RPS_LETTERS);
    if (!is_first) *arena<uint8_t>(RPS_LETTERS) = (uint8_t)r.range(0, 1);
    put(0x13f7028, r.range(0, 7) ? 0x40 : (U)r.range(0, 3)), put(0x13f702c, 0x200), put(0x13f7030, ic_p(RPS_MODES));
    for (U i = 0; i < 0x200; i++) arena<U>(RPS_MODES)[i] = (U)r.range(0, 16);
    // the reader: the #ifs it is in, and the values worked out so far
    put(0x13f7010, ic_p(RPS_OBJECT));
    U *const self = arena<U>(RPS_OBJECT);
    self[0x34 / 4] = (U)r.range(8, 12), self[0x40 / 4] = ic_p(RPS_OBJECT + 0x100), self[0x44 / 4] = r.range(0, 7) ? 1 : (U)r.range(0, 3), self[0x50 / 4] = ic_p(RPS_OBJECT + 0xc0);
    for (U i = 0; i < 0x80; i++) arena<U>(RPS_OBJECT + 0xe0)[i] = i < 9 ? 0 : (U)(r.range(0, 3) ? r.range(1, 3) : r.range(0, 1) * 4);
    *arena<U>(RPS_OBJECT + 0xc0) = r.range(0, 9) ? 2 : (U)r.range(0, 5), *arena<U>(RPS_OBJECT + 0xc4) = r.range(0, 5) ? (U)r.range(0, 2) : (U)-r.range(1, 9);
}
// ---- drawing states
static U __thiscall rps_state_kept(void *self, U kind, const U *value) {   // (where it is kept from now on)
    h6_note<0xbe03a0>((U)(uintptr_t)self, kind & 0xffff, *value);
    U &next = *arena<U>(0x3000);
    next += 4, *arena<U>(0x5000 + next) = *value;
    return next | (dev_next() % 6 == 0 ? 0x4000u : 0);
}
static void rps_states(Rng &r) {
    for (U at = 0x3000; at < 0x7000; at += 4) *arena<U>(at) = r.next();
    *arena<U>(0x3000) = 0x800, *arena<U>(0x4024) = ic_p(0x5000), ic_self(0) = ic_p(0x4000);
    U n = 0;
    const auto add = [&](U key, U value) {
        *arena<U>(0x5000 + n * 4) = value;
        ic_self(0xc + n * 4) = key | (n * 4 | (r.range(0, 20) ? 0 : ic_one_of(r, 0x4000, 0x8000))) << 16, n++;
    };
    const auto one_of = [&r](std::initializer_list<U> all) { return all.begin()[r.range(0, (int)all.size() - 1)]; };
    const int stages = r.range(0, 3), often = r.range(1, 9);
    for (int i = 0; i < stages; i++)
        for (U key = 0; key < 0x18; key++) {
            if (r.range(0, 9) > often) continue;
            const bool is_operation = key == 2 || key == 10, is_from = (key > 2 && key < 6) || (key > 10 && key < 14);
            add((U)i << 8 | key, is_operation ? one_of({1, 2, 2, 3, 3, 4, 11, 12, 13, 14, 15, 16, 16, 17, 0x16, 0x17, 0x19, 0x1a}) : is_from ? one_of({0, 1, 1, 2, 3, 4, 5, 0xffffffff}) : key == 0x15 ? one_of({0xff, 0, 1}) : one_of({0, 0, 0, 1, 2}));
        }
    for (U key = 0; key < 0x1e; key++) {
        if (r.range(0, 9) > often) continue;
        const U value = key == 0xd ? one_of({6, 6, 7, 0}) : key == 0xe ? one_of({0, 0xff000000, 0x10000, 0x100, 1}) : key == 0x1b || key == 0x1c || key == 0x14 || key == 8 ? one_of({0, 0, 8, 8, 1, 1, 2, 2}) : key == 0x1a ? one_of({0, 1, 2}) : one_of({0, 0, 1, 2});
        add(0xff00 | key, value);
    }
    ic_self(0x20c) = n * 4;
}
// ---- the world set up
static const U RPS_PLACES = 0x1c000;
static void *__cdecl rps_some_room(U size) {
    for (U may : {0x398u, 0x314u, 0x3a0u, 0x4018cu, 0x54u, 0x15cu, 0x1b0u, 0x570u, 0x44u}) if (size == may && dev_next() % 6 == 0) return dev_note(0xbcdfc0, size), nullptr;
    return re_alloc(size);
}
static void __thiscall rps_says(void *self, U shown, U *text) { h6_note<0x617f40>((U)(uintptr_t)self, shown), nb_note(0x617f40, text), --text[0]; }
static void __thiscall rps_says_first(void *self, const U *ref, U how) { h6_note<0x6175c0>((U)(uintptr_t)self, ref[0], how); }
static U __thiscall rps_land(void *self, U a, U b, U **parks, U c, U d) { h6_note<0x62b620>((U)(uintptr_t)self, a, b, c, d), nb_note(0x62b620, *parks); return (U)(uintptr_t)self; }
static U __thiscall rps_water(void *self, U a, U b, U **parks, U c, U d, U land) { h6_note<0x619180>((U)(uintptr_t)self, a, b, c, d, land), nb_note(0x619180, *parks); return (U)(uintptr_t)self; }
static U __thiscall rps_way_found(void *self, U **name) { h6_note<0xbdf1a0>((U)(uintptr_t)self), re_note_bytes(0xbdf1a0, *name); return dev_next(); }
static void __thiscall rps_way_set(void *self, U kind, const U *picture) { h6_note<0x4377e0>((U)(uintptr_t)self, kind & 0xffff, *picture); }
static U __thiscall rps_squares_made(void *self, U a, U b, U c) { h6_note<0x8d63a0>((U)(uintptr_t)self, a, b, c), *(U *)0x1311650 = ic_p(RPS_PLACES + 0x200); return (U)(uintptr_t)self; }
static U __thiscall rps_map(void *self, U none, const U *area) { h6_note<0x4a0470>((U)(uintptr_t)self, none, area[0], area[1], area[2], area[3]); return (U)(uintptr_t)self; }
static U __fastcall rps_tune(U **path, U how, U one) { nb_note(0x476fb0, *path), dev_note(0x476fb0, how & 0xff), dev_note(0x476fb0, one); return dev_next(); }
static void __stdcall rps_today(uint16_t *to) { for (int i = 0; i < 8; i++) to[i] = arena<uint16_t>(RPS_PLACES + 0x40)[i]; dev_note(0xf26118, 1); }
static U __fastcall rps_is_tune(U **path) { re_note_bytes(0xbe45e0, *path); return (dev_next() & ~0xffu) | (*arena<U>(RPS_PLACES + 0x50) && dev_next() % 3 == 0); }
static U __cdecl rps_help() { dev_note(0x436190, 1); return *(U *)0x1305be4 = dev_next() % 2 ? dev_next() : ~0u; }
static void rps_world(Rng &r) {
    rc_noise(r, RPS_PLACES, RPS_PLACES + 0x400);
    const auto number = [](U at, float v) { *arena<float>(at) = v; };
    uint16_t *const today = arena<uint16_t>(RPS_PLACES + 0x40);
    today[1] = (uint16_t)(r.range(0, 2) ? 10 : r.range(1, 12)), today[3] = (uint16_t)(r.range(0, 2) ? 31 : r.range(1, 31)), *arena<U>(RPS_PLACES + 0x50) = (U)r.range(0, 3);
    *(U *)0xf26118 = (U)(uintptr_t)(void *)rps_today;
    *(U *)0x10ed834 = (U)r.range(-1, 14), *(U *)0x12f5770 = r.range(0, 5) ? ic_p(RPS_PLACES + 0x300) : 0, *(U *)0x1103b6c = r.next(), *(U *)0x13d0e04 = r.next(), *(U *)0x12f8084 = r.range(0, 1) ? r.next() | 1 : 0;
    *(U *)0x12f83f0 = ic_p(RPS_PLACES + 0x100), *(U *)0x1311650 = r.range(0, 1) ? ic_p(RPS_PLACES + 0x200) : 0, *(U *)0x1305be4 = ic_one_of(r, 0, 0, ~0u, 0x1234), *(U *)0x10edac0 = (U)r.range(0, 1);
    for (U i = 0; i < 4; i++) number(RPS_PLACES + 0x17c + i * 4, (float)r.range(-4000, 4000) / 7.0f);
    *arena<U>(RPS_PLACES + 0x254) = ic_p(RPS_PLACES + 0x280);
    for (U i = 0; i < 4; i++) number(RPS_PLACES + 0x28c + i * 4, (float)r.range(-4000, 4000) / (i < 2 ? 7.0f : 64.0f));
    ic_self(0xb4) = ic_p(RPS_PLACES + 0x340), *arena<uint16_t>(RPS_PLACES + 0x370) = (uint16_t)r.range(1, 0xffff), *arena<U>(RPS_PLACES + 0x374) = ic_p(RPS_PLACES + 0x380), *arena<U>(RPS_PLACES + 0x380) = ic_p(RPS_PLACES + 0x390), *arena<U>(RPS_PLACES + 0x390) = ic_p(RPS_PLACES + 0x3a0);
}
// ---- things for sale
static const U RPS_THINGS = 0x1c800, RPS_ROWS = 0x1e800;   // (texts of their own: too many are made otherwise)
static U *rps_shared(U which) { U *const text = arena<U>(0x1d800 + which % 12 * 0x40); text[0]++; return text; }
static U **__thiscall rps_its_name(U self, U **to) { dev_note(0x7100008, self); *to = rps_shared((self - ic_p(RPS_THINGS)) / 0x80); return to; }
static U __thiscall rps_window(void *self, U maker, U **name, U sale) { h6_note<0x6d5380>((U)(uintptr_t)self, maker, sale), nb_note(0x6d5380, *name); return (U)(uintptr_t)self; }
static U __thiscall rps_list(void *self, U none, U **name) { h6_note<0x69f710>((U)(uintptr_t)self, none), nb_note(0x69f710, *name); return (U)(uintptr_t)self; }
static U __thiscall rps_way_is(void *self, U a, U b, const U *ref, U how) { h6_note<0x6ab4e0>((U)(uintptr_t)self, a, b, ref[0], how); return (U)(uintptr_t)self; }
static U __thiscall rps_one_sold(void *self, U which) { h6_note<0xa2af00>((U)(uintptr_t)self, which); return ic_p(RPS_THINGS + which % 9 * 0x80); }
static U **__thiscall rps_other_name(void *self, U **to, U which) { h6_note<0xa2c660>((U)(uintptr_t)self, which), *to = rps_shared(dev_next()); return to; }
template <U AT> static U __thiscall rps_chosen(void *self, U *ref) {
    h6_note<AT>((U)(uintptr_t)self);
    const U handle = arena<U>(RPS_THINGS - 0x40)[AT == 0x6dfb10], head = *(U *)(uintptr_t)(handle + 0x20);
    ref[0] = dev_next(), ref[1] = handle, ref[4] = (U)(uintptr_t)ref, ref[2] = *(U *)(uintptr_t)head, ref[3] = head;
    ((U *)(uintptr_t)ref[2])[1] = (U)(uintptr_t)(ref + 2), *(U *)(uintptr_t)head = (U)(uintptr_t)(ref + 2);
    return (U)(uintptr_t)ref;
}
static void __thiscall rps_more_sold(U *list, U room) {
    dev_note(0x46c500, list[1]), dev_note(0x46c500, room);
    U *const to = arena<U>(0x13000);
    for (U i = 0; i < list[1]; i++) to[i] = ((const U *)(uintptr_t)list[0])[i];
    list[0] = ic_p(0x13000), list[1] = room;
}
static U __thiscall rps_compared(const uint8_t *how, U **a, U **b) { dev_note(0xcd5640, *how), nb_note(0xcd5640, *a), nb_note(0xcd5640, *b); return dev_next() % 3 - 1; }
static void __thiscall rps_rows(U *rows, U count) {
    h6_note<0x6a0b20>((U)(uintptr_t)rows, count), rows[0x1c8 / 4] = ic_p(RPS_ROWS);
    for (U i = 0; i < count && i < 0x12c; i++) arena<U>(RPS_ROWS)[i] = (U)(uintptr_t)rps_shared(10);
}
static void __thiscall rps_stalls(void *self, U hears) {
    h6_note<0x4a1950>((U)(uintptr_t)self, hears, ic_self(0x19c));
    const U n = dev_next() % 6;
    ic_self(0x19c) = n;
    for (U i = 0; i < n; i++) ((U *)(uintptr_t)ic_self(0x194))[i] = dev_next() % 9 ? ic_p(RPS_THINGS + dev_next() % 9 * 0x80) : ic_p(RPS_THINGS);
}
static U __thiscall rps_stall_name(void *self) { h6_note<0x4a0d30>((U)(uintptr_t)self); return dev_next() % 3 ? ic_p(0x1d800 + dev_next() % 10 * 0x40 + 0x10) : 0; }
static U **__fastcall rps_way_name(U **to, U which) { dev_note(0x6dfb50, which), *to = rps_shared(dev_next()); return to; }
static void rps_sale(Rng &r) {
    rc_noise(r, 0x1c000, 0x1d000), nt_handles();
    static const char *const NAMES[] = {"<missing data>", "Burger", "Hat", "", "<missing data>", "Drink 2", "<missing", "Map", "Balloon", "Toy", "blank", "own"};
    for (U i = 0; i < 12; i++) re_text_at(r, 0x1d800 + i * 0x40, NAMES[i]), *arena<U>(0x1d800 + i * 0x40) = 0x4000;
    const U id = *(U *)0x13427a0;
    *(U *)0x12f4b34 = r.range(0, 2) ? id : 5;
    U *const a = arena<U>(0x60);
    a[0] = r.range(0, 1) ? ic_p(0x1c300) : 0, a[1] = r.range(0, 2) ? ic_p(0x1c340) : 0, a[2] = ic_p(0x1c400);
    *arena<uint8_t>(0x1c304) = (uint8_t)r.range(0, 1), *(U *)0x13060ac = ic_p(0x1c320), *arena<uint8_t>(0x1c324) = (uint8_t)r.range(0, 1), *arena<U>(0x1c328) = r.range(0, 3) ? ic_p(0x1c3c0) : 0, memcpy(arena<char>(0x1c3c0), "Window", 7);
    *arena<U>(0x1c340) = ic_p(0x1c380), re_text_at(r, 0x1c380, r.range(0, 1) ? "Goods" : "");
    // the sale's own two references, each in the list of a handle
    *arena<void *>(0x1c700) = (void *)&h6tv<0x7200000>;
    for (U i = 0; i < 2; i++) {
        const U at = 0x1c400 + (i ? 0x90 : 0x7c), handle = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), head = *(U *)(uintptr_t)(handle + 0x20);
        *arena<U>(at) = ic_p(0x1c700), *arena<U>(at + 4) = handle, *arena<U>(at + 8) = *(U *)(uintptr_t)head, *arena<U>(at + 12) = head;
        ((U *)(uintptr_t)*(U *)(uintptr_t)head)[1] = ic_p(at + 8), *(U *)(uintptr_t)head = ic_p(at + 8);
        const U chosen = 0x1c000 + (U)r.range(0, 2) * 0x40;
        arena<U>(RPS_THINGS - 0x40)[i] = ic_p(chosen);
    }
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = r.range(0, 2) ? *arena<U>(IC_HANDLES + (U)(r.range(0, 3) ? r.range(0, 5) : r.range(6, 9)) * 0x10 + 0xc) : 0;
    *(U *)0x1342788 = ic_p(0x1c600), *arena<U>(0x1c61c) = r.range(0, 700) ? (U)r.range(0, 7) : (U)r.range(260, 300);
    *arena<void *>(0x1c728) = (void *)rps_its_name;
    // the things: one of them may be the part that the chosen one's handle leads to
    for (U i = 0; i < 9; i++) {
        const U at = RPS_THINGS + i * 0x80;
        *arena<U>(at + 0x40) = ic_p(0x1c720);
    }
    for (U i = 0; i < 9; i++) *arena<U>(RPS_THINGS + i * 0x80 + 0xbc) = ic_p(0x1d000 + i * 0x44), *arena<U>(0x1d040 + i * 0x44) = (U)(r.range(0, 4) ? r.range(1, 9) : r.range(-1, 0));
    for (U i = 0; i < 9; i++) *arena<U>(RPS_THINGS + i * 0x80 + 0x40) = ic_p(0x1c720);
    if (r.range(0, 1)) for (int k = 0; k < 6; k++) *arena<U>(0x1c00 + (U)k * 0x20 + 0x10) = ic_p(RPS_THINGS + (U)k * 0x80) - ic_p(IC_OBJECTS + (U)k * 0x800);
}
// ---- trains
static void *__fastcall rps_no_handle(void *object) { dev_note(0x805700, (U)(uintptr_t)object); return arena<void>(0x1c000); }
static void __thiscall rps_trains(U *trains, U count) { h6_note<0x5aec30>((U)(uintptr_t)trains, count), trains[0] = ic_p(0x1c800), trains[1] = count > 4 ? 4 : count; }
static void __thiscall rps_seats(U *seats, U count) { h6_note<0x5aeda0>((U)(uintptr_t)seats, count), seats[0] = ic_p(0x1d000); }
static void __thiscall rps_sizes(U *sizes, U n) { dev_note(0x5a24d0, n), sizes[0] = *arena<U>(0x1ca08) ? ic_p(0x1cc00) : 0, sizes[1] = n; }
static void __thiscall rps_sizes_more(U *sizes, U n) { dev_note(0x5a2510, n), sizes[0] = ic_p(0x1cc00), sizes[1] = n; }
static U __thiscall rps_stretch(void *part) { h6_note<0x59b030>((U)(uintptr_t)part), *arena<U>(0x1ca00) = *arena<U>(0x1ca08) ? dev_next() % 5 : 0; return *arena<U>(0x1ca00) ? ic_p(0x1ca10) : 0; }
static U __thiscall rps_next_stretch(void *one) { h6_note<0x5d49d0>((U)(uintptr_t)one); return --*arena<U>(0x1ca00) && *arena<U>(0x1ca00) < 9 ? (U)(uintptr_t)one + 0x10 : 0; }
static U __thiscall rps_put(void *one, U trains, U from, U count, U size, U evenly) { h6_note<0x5e4970>((U)(uintptr_t)one, trains, from, count, size, evenly & 0xff); return dev_next() % 3 ? dev_next() % (count + 1) : 0; }
static U __thiscall rps_seats_of(void *part) { h6_note<0x5636a0>((U)(uintptr_t)part); return dev_next() % 4 ? dev_next() % 9 : (U) - (int)(dev_next() % 2); }
static U __thiscall rps_car(void *part, U which) { h6_note<0x561240>((U)(uintptr_t)part, which); return ic_p(0x1c600 + (which % 3) * 4) - 0x7b4; }
static void __thiscall rps_taken(void *slot, const U *ref) { h6_note<0x4c5240>((U)(uintptr_t)slot, ref[0], ref[1], ref[5], ref[6] & 0xff), dev_note(0x4c5240, ref[4] == (U)(uintptr_t)ref); }
static void __fastcall rps_both_said(U **a, U **b) { nb_note(0x468450, *a), nb_note(0x468450, *b); }
template <U AT> static void __thiscall rps_stepped(void *self, float by) { h6_note<AT>((U)(uintptr_t)self); U bits; memcpy(&bits, &by, 4), dev_note(AT, bits); }
static void rps_trains_wanted(Rng &r) {
    rc_noise(r, 0x1c000, 0x1ff00), nt_handles(), *arena<U>(ALLOC_NEXT) = 0;   // (where the plain memory stand-in is: the tests after this one use it)
    ic_self(0xe4) = (r.next() & ~1u) | (r.range(0, 15) == 0), ic_self(0x6b0) = r.range(0, 15) ? (U)-r.range(0, 2) : 1, ic_self(0x6f4) = ic_p(0x1c700), *arena<U>(0x1c708) = (U)r.range(-1, 1), ic_self(0x38c) = (U)r.range(0, 1) ? (U)r.range(0, 16) : ic_one_of(r, 9, 10, 13, 15);
    ic_self(0x70) = (U)r.range(0, 1), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (r.range(0, 2) != 0), ic_self(0x3dc) = (U)r.range(-1, 6), *arena<uint8_t>(IC_SELF + 0x390) = (uint8_t)r.range(0, 1);
    static const char *const NAMES[] = {"Ride", "", "Coaster 1"};
    rpp_text(r, 0x1c720, NAMES), ic_self(0x380) = ic_p(0x1c720);
    U *const number = arena<U>(0x1c780);
    number[0] = (U)r.range(1, 2), number[1] = 2, number[2] = 8, number[3] = ic_p(0x1c790), memcpy(arena<char>(0x1c790), "12", 3), ic_self(0x710) = ic_p(0x1c780);
    *(U *)0x12f537c = *(U *)0x12f54e0, *arena<U>(0x1ca08) = (U)r.range(0, 4);   // (no stretch at all now and then)
    for (U i = 0; i < 4; i++) ic_keep(r, 0x1c804 + i * 0x1c, false);
    for (U i = 0; i < 3; i++) *arena<U>(0x1c600 + i * 4) = (U)r.range(-1, 3);
    *arena<void *>(0x1c520) = (void *)&rps_stepped<0x7000020>, *arena<void *>(0x1c524) = (void *)&rps_stepped<0x7000024>;
    for (int k = 0; k < 6; k++) ic_part(k, 0) = ic_p(0x1c500), ic_part(k, 0xc4) = (U)r.range(-1, 3);
    *arena<void *>(0x1c500 - 0x100 + 0xd4) = (void *)&h6tv<0x70000d4>, ic_self(0) = ic_p(0x1c400);
}
#else
    {
        const auto texts = [](RprStubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        {
            const std::vector<U> globals(RPS_READER, RPS_READER + sizeof RPS_READER / 4);
            Test t1{0xcbec90, rps_source, [globals](void *fn) { rpr_globals = globals; return rpr_call([fn] { return rps_read_until_stopped(fn); }); }};
            t1.iterations = 8000;
            h6_with(t1, {{0xcbbdd0, (void *)rps_stopped}, {0xdde5eb, (void *)rps_number}, {0xde065d, (void *)rps_number_in}, {0xcbd050, (void *)rps_source_made}, {0xcbe360, (void *)rps_more}, {0xcbdaf0, (void *)rps_included_from}, {0xcbc990, (void *)&rps_letters<0xcbc990>}, {0xcbbe20, (void *)rps_gathered}, {0xcbd220, (void *)&rps_letters<0xcbd220>},
                {0xcbdbb0, (void *)&rps_letters<0xcbdbb0>}, {0xcbe870, (void *)&rps_letters<0xcbe870>}, {0xcbd2e0, (void *)rps_stands_for}, {0xcbd110, (void *)rps_macro}, {0xcbea90, (void *)rps_bound}, {0xcbc140, (void *)&rps_wrong<0xcbc140>}, {0xcbbe90, (void *)&rps_wrong<0xcbbe90>},
                {0xcbe700, (void *)rps_read_again}, IC_T(cbdcc0), IC_T(cbce60, U), IC_T(cbdd20, U, U)}, globals);
            quick(t1);
        }
        const std::pair<uint32_t, void *> gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, found = {0x4040f0, (void *)rpr_free_word}, full_name = {0x6a39d0, (void *)rpq_full_name};
        static const std::vector<NcCase> cases = {
            {{0xbe0a50, 0x12f5544, true, 0, {}, {{0xbe03a0, (void *)rps_state_kept}}, {}, rps_states, 'v'}, 't', {}},
            {{0x43b0b0, 0x12f5544, true, 0, {}, texts({{0xbcdfc0, (void *)rps_some_room}, IC_T(436210), {0x617f40, (void *)rps_says}, IC_T(617590), found, gone, {0x6175c0, (void *)rps_says_first}, IC_T(617e40, U, U), IC_T(617600, U, U), {0x4787c0, (void *)&h6cv<0x4787c0>},
                {0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, {0x62b620, (void *)rps_land}, {0x619180, (void *)rps_water}, {0xa4c810, (void *)&nc_same<0xa4c810, U, U, U, U>}, {0x6b4c00, (void *)&nc_same<0x6b4c00, U, U>}, {0x6a3b60, (void *)rpr_shown_part},
                {0xbd1940, (void *)rpr_way_of}, {0xbd34e0, (void *)rpr_way_kept}, IC_T(43a0c0), IC_T(426140), IC_T(426170), IC_T(4261a0), {0xbdf1a0, (void *)rps_way_found}, {0x4377e0, (void *)rps_way_set}, {0x425920, (void *)&ic_single<0x425920>}, IC_T(9fea10, U, U), IC_T(9fca40, U),
                IC_T(659770, U), IC_T(659510, U, U, U), {0x9bff50, (void *)&nc_same<0x9bff50, U, U>}, IC_T(6b1330, U, U), IC_T(6b0990), {0x435dc0, (void *)&rpr_two<0x435dc0>}, {0x62ca40, (void *)&nc_same<0x62ca40, U, U, U>}, IC_T(6b1640, U, U, U), IC_T(4368b0), IC_T(43a730),
                {0x8d63a0, (void *)rps_squares_made}, IC_T(800860), IC_T(8d41b0, U, U), {0x4a0470, (void *)rps_map}, {0xc03a80, (void *)rpj_own}, {0x438a70, (void *)rpr_has_file}, {0x476fb0, (void *)rps_tune}, IC_T(4756e0, U), {0xbe45e0, (void *)rps_is_tune},
                {0x479630, (void *)&rpr_two<0x479630>}, {0x47b570, (void *)&h6cv<0x47b570>}, IC_T(618f10), {0x618c70, (void *)&nc_same<0x618c70>}, {0x436190, (void *)rps_help}, IC_T(69cac0, U), IC_T(438f70), {0x440fd0, (void *)&ic_single<0x440fd0>}, IC_T(440bf0, U, U)}), {}, rps_world, 'v'}, 't',
                {0x12f5770, 0x1103b6c, 0x13d0e04, 0x10ec710, 0x12f8084, 0x12f83f0, 0x1311650, 0x12f4b0c, 0x10ed834, 0xf26118, 0x1305be4, 0x10edac0}},
            {{0x6e0ab0, 0x13427a0, true, 3, {}, texts({{0x41c740, (void *)rpr_own_name}, {0x6d5380, (void *)rps_window}, IC_T(6af6c0, U), full_name, {0x69f710, (void *)rps_list}, IC_T(6af710, U, U), found, gone, {0x6ab4e0, (void *)rps_way_is}, {0xbeca40, (void *)nt_kind},
                {0xbecc10, (void *)rpp_known}, {0xbec5e0, (void *)nt_kind_gone}, {0xa2af00, (void *)rps_one_sold}, {0xa2c660, (void *)rps_other_name}, {0x6dfad0, (void *)&rps_chosen<0x6dfad0>}, {0x6dfb10, (void *)&rps_chosen<0x6dfb10>}, {0x46c500, (void *)rps_more_sold},
                {0xcd5640, (void *)rps_compared}, {0x6a0b20, (void *)rps_rows}, IC_T(6a0560), IC_T(6a0040, U), IC_T(6b1330, U, U), {0x805700, (void *)nt_handle}, IC_T(8055c0, U), {0x4a1950, (void *)rps_stalls}, {0x4a0d30, (void *)rps_stall_name}, {0x6dfb50, (void *)rps_way_name}}),
                {}, rps_sale, 'w'}, 't', {0x13060ac, 0x1342788, 0x12f4b34}},
            {{0x5af800, 0x12f54e0, true, 1, {ic_kept(0x364)}, texts({IC_T(5bad40), {0x468450, (void *)rps_both_said}, IC_T(59c780), IC_T(59c7e0), IC_T(59c840), {0x59c8a0, (void *)&nc_few<0x59c8a0>}, {0x5a7240, (void *)&nc_few<0x5a7240>}, {0x5a0fc0, (void *)&rpr_one<0x5a0fc0>}, IC_T(5a1ad0),
                {0x5aec30, (void *)rps_trains}, {0x5a24d0, (void *)rps_sizes}, {0x5a2510, (void *)rps_sizes_more}, {0x59b030, (void *)rps_stretch}, {0x5d49d0, (void *)rps_next_stretch}, IC_T(5e4760, U), {0x5a1760, (void *)&rpq_yes<0x5a1760>}, {0x5e4970, (void *)rps_put}, IC_T(5da7a0, U),
                {0x5636a0, (void *)rps_seats_of}, {0x5aeda0, (void *)rps_seats}, {0x561240, (void *)rps_car}, {0x805700, (void *)rps_no_handle}, IC_T(8055c0, U), {0x4c5240, (void *)rps_taken}}), {}, rps_trains_wanted, 'v'}, 't', {0x12f537c}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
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
