// The effect files' language read (forever/src/rewrite/repeats_zzzn.cpp). The scanner's stand-in goes over the grammar's own tables itself, so
// that nearly every word it gives is one that can stand there.
#if EQUIV_PART == 1
enum : U { GRAMMAR_LIBRARY = 0x11000, GRAMMAR_NAMES = 0x11400, GRAMMAR_READING = 0x12000 };
static struct GrammarWalk { int32_t states[0x200], top, words, most, deepest; bool odd, deep; } g_grammar;
static int32_t g_grammar_word[238];   // the scanner's number of each of the grammar's words
static int32_t grammar_table(U table, int32_t i) { return ((const int16_t *)(uintptr_t)table)[i]; }
static bool grammar_goes(GrammarWalk &w, int32_t word, bool is_said) {   // whether the word can come next; gone on to what it leads to, when it is said
    int32_t kept = w.top, more[0x40], many = 0;   // (the first of its states, and what comes after them)
    const auto last = [&] { return many ? more[many - 1] : w.states[kept]; };
    for (;;) {
        const int32_t state = last(), first = grammar_table(0xfac940, state);
        int32_t rule = ((const uint16_t *)0xfac2e8)[state];
        if (first != -572) {
            const int32_t way = first + word;
            if (way >= 0 && way <= 0x45d && grammar_table(0xfad858, way) == word) {
                const int32_t to = grammar_table(0xfacf98, way);
                if (to > 0) {
                    if (is_said) {
                        for (int32_t k = 0; k < many; k++) w.states[kept + 1 + k] = more[k];
                        w.states[w.top = kept + many + 1] = to;
                    }
                    return true;
                }
                if (!to || to == -265) return false;
                rule = -to;
            }
        }
        if (!rule) return false;
        const int32_t length = ((const uint8_t *)0xfac140)[rule], gone = length < many ? length : many;
        many -= gone, kept -= length - gone;
        const int32_t made = ((const uint16_t *)0xfabdf8)[rule], before = last(), way = grammar_table(0xfaccc4, made) + before;
        more[many++] = way >= 0 && way <= 0x45d && grammar_table(0xfad858, way) == before ? grammar_table(0xfacf98, way) : grammar_table(0xfac66c, made);
    }
}
static U grammar_name(U k) { return ic_p(GRAMMAR_NAMES + k % 8 * 0x10); }
static int32_t __cdecl grammar_word() {
    GrammarWalk &w = g_grammar;
    dev_note(0xc11160, *(U *)0x13e3300);
    w.words++;
    int32_t can[240], many = 0;
    const bool deeper = w.deep && w.top < w.deepest && (grammar_goes(w, 229, false) || grammar_goes(w, 236, false));   // (values within values, for as long as there can be)
    const int32_t first = grammar_table(0xfac940, w.states[w.top]);
    const bool given = ((const uint16_t *)0xfac2e8)[w.states[w.top]];   // (else only the words of its own)
    for (int32_t word = 0; word < (deeper ? 0 : 238); word++)
        if ((given || (first + word >= 0 && first + word <= 0x45d && grammar_table(0xfad858, first + word) == word)) && word != 1 && word != 2 && (!word || g_grammar_word[word])) {
            if (grammar_goes(w, word, false)) can[many++] = word;
        }
    int32_t word = many ? can[dev_next() % many] : 0;
    if (many > 1 && !can[0]) word = w.words > 1 && (w.words > w.most || dev_next() % 3 == 0) ? 0 : can[(dev_next() % (many - 1)) + 1];
    else if (w.words > w.most || dev_next() % 5 == 0)
        for (int32_t k = 0; k < many; k++)
            if (can[k] == 230 || can[k] == 234 || can[k] == 237) word = can[k];
    if (deeper) word = grammar_goes(w, 236, false) ? 236 : 229;
    if (w.words > w.most + (w.deep ? 900 : 150)) return 0;
    if (w.odd && dev_next() % 40 == 0) return dev_next() % 2 ? 0x1e4 + (int32_t)(dev_next() % 9) : dev_next() % 2 ? -1 - (int32_t)(dev_next() % 5) : 0x100 + (int32_t)(dev_next() % 0xe4);
    grammar_goes(w, word, true);
    U &said = *(U *)0x13e32dc;
    if (word == 224 || word == 225) said = grammar_name(dev_next());
    if (word == 226) said = dev_next() % 8 ? dev_next() % 0x90 : dev_next();
    if (word == 227) *(float *)0x13e32dc = (float)(dev_next() % 1001) / 1000;
    return word ? g_grammar_word[word] : 0;
}
// what the rules make
static U grammar_value() {
    U *const value = (U *)dev_take(0xc);
    static const U SORTS[] = {1, 2, 3, 8, 0x1d, 0x103, 5, 0x20};
    value[0] = (dev_next() % 3 ? 1 : 2) | SORTS[dev_next() % 8] << 16, value[1] = dev_next() % 5 ? dev_next() % 3 : dev_next() % 2 ? 3 : ~0u, value[2] = dev_next();
    return (U)(uintptr_t)value;
}
template <U AT> static void grammar_note(U value) {
    if (!value) return dev_note(AT, 0);
    for (U k = 0; k < 3; k++) dev_note(AT, ((U *)(uintptr_t)value)[k]);
}
static void __thiscall grammar_part_gone(U self, U flag) { dev_note(0x700102d, self), dev_note(0x700102d, flag); }
static void *g_grammar_part[] = {(void *)grammar_part_gone};
static U grammar_object(U open) {
    U *const one = (U *)dev_take(0x100);
    dev_take(0x100);
    for (U k = 0; k < 0x80; k++) one[k] = dev_next();
    const auto list = [&](U at, U k) {
        U *const head = one + 0x50 + k * 4;
        one[at / 4] = (U)(uintptr_t)head, head[0] = (U)(uintptr_t)(head + 2), head[1] = dev_next() % 2, head[2] = 0;
    };
    U k = 0;
    for (U at : {0x2c, 0x30, 0x38, 0x48, 0x58, 0x64, 0xa8}) list(at, k++);
    if (open == 0x1128) list(0x40, k++);
    if (open == 0x112c) one[0x10] = dev_next() % 2 ? grammar_value() : 0;
    for (U at : {0x24, 0x78})
        if (at == 0x24 ? open == 0x1134 : open == 0x1124) {
            U *const program = (U *)dev_take(0x18);
            program[0] = 1 + dev_next() % 2, one[at / 4] = dev_next() % 3 ? (U)(uintptr_t)program : 0;
        }
    for (U at : {0xbc, 0xc0}) {
        U *const part = (U *)dev_take(8);
        part[0] = (U)(uintptr_t)g_grammar_part, one[at / 4] = dev_next() % 2 ? (U)(uintptr_t)part : 0;
    }
    U *const all = (U *)dev_take(0x10);
    for (U i = 0; i < 4; i++) all[i] = dev_next();
    one[3] = dev_next() % 4, one[2] = one[3] ? (U)(uintptr_t)all : 0;
    return (U)(uintptr_t)one;
}
template <U AT, U OPEN> static void __thiscall grammar_begun(U self, U name) { dev_note(AT, self), dev_note(AT, name), *(U *)(uintptr_t)(self + OPEN) = grammar_object(OPEN); }
template <U AT, U OPEN> static U __thiscall grammar_found(U known, U name) { return dev_note(AT, known), dev_note(AT, name), dev_next() % 4 ? grammar_object(OPEN) : 0; }
template <U AT, U OPEN> static U __thiscall grammar_made(U one, U with) { return dev_note(AT, one), dev_note(AT, with), dev_next() % 4 ? grammar_object(OPEN) : 0; }
static U __thiscall grammar_lowered(U one, U with, U more) { return dev_note(0xc12600, more), grammar_made<0xc12600, 0x112c>(one, with); }
static U __thiscall grammar_taken(U pool, U each, U size) {
    dev_note(0xca1eb0, pool), dev_note(0xca1eb0, each), dev_note(0xca1eb0, size);
    U *const made = (U *)dev_take(size);
    for (U k = 0; k < (size + 3) / 4 && k < 0x40; k++) made[k] = 0xcdcdcdcd;
    return (U)(uintptr_t)made;
}
static U __thiscall grammar_valued(const U *said, U sort) { return dev_note(0xc0aee0, *said), dev_note(0xc0aee0, sort & 0xffff), grammar_value(); }
static U __thiscall grammar_as_sort(U value, U sort) { return grammar_note<0xc0cff0>(value), dev_note(0xc0cff0, sort & 0xffff), dev_next() % 4 ? grammar_value() : 0; }
template <U AT> static void __thiscall grammar_set(U states, U state, U to) { dev_note(AT, states), dev_note(AT, state), grammar_note<AT>(to); }
static void __thiscall grammar_set_plain(U states, U state, const U *to) { dev_note(0xc10650, states), dev_note(0xc10650, state), dev_note(0xc10650, to[0] & 0xffff), dev_note(0xc10650, *(const U *)(uintptr_t)to[1]); }
template <U AT> static U __fastcall grammar_both(U one, U other) { return grammar_note<AT>(one), grammar_note<AT>(other), dev_next() % 5 ? grammar_value() : 0; }
static U __thiscall grammar_named(U all, U name) { return dev_note(0xc0fc50, all), dev_note(0xc0fc50, name), dev_next() % 5 ? grammar_value() : 0; }
static void __thiscall grammar_put(U list, U value) { dev_note(0xc09d40, list), grammar_note<0xc09d40>(value); }
static U __thiscall grammar_program(U known, U name) {
    dev_note(0xc0cbd0, known), dev_note(0xc0cbd0, name);
    U *const program = (U *)dev_take(0x18);
    return program[0] = 1 + dev_next() % 2, dev_next() % 3 ? (U)(uintptr_t)program : 0;
}
static U __thiscall grammar_written(U *made, const char *name, U source) { return dev_note(0xc0a7c0, (U)(uintptr_t)name), dev_note(0xc0a7c0, source), made[0] = dev_next() % 2, (U)(uintptr_t)made; }
template <U AT, U LAST = ~0u, U FIRST = ~0u> static U __thiscall grammar_filled(U made, U a, U b, U c) { return h6_note<AT>(made, a & FIRST, b, c & LAST), made; }
static void *__cdecl grammar_room(U size) {   // (what is said of a mistake, or more room for the states: neither is told of)
    static uint8_t rooms[4][0x10000];
    static U next;
    return size > sizeof(rooms[0]) ? nullptr : rooms[next++ % 4];
}
static void __cdecl grammar_room_gone(void *) {}
static void grammar_scene(Rng &r) {
    h6_fresh(r);
    for (U k = 0; k < 0x1200; k++) arena<U>(GRAMMAR_LIBRARY)[k] = r.next();
    for (U k = 0; k < 8; k++)
        for (U i = 0, many = (U)r.range(0, 14); i < 0x10; i++) arena<char>(GRAMMAR_NAMES + k * 0x10)[i] = i < many ? (char)r.range(1, 255) : 0;
    for (U at = 0x74; at <= 0x164; at += 0x18) {
        U *const head = arena<U>(GRAMMAR_LIBRARY + 0x200 + at);
        *arena<U>(GRAMMAR_LIBRARY + at) = head[0] = (U)(uintptr_t)head;
    }
    rpv_global(0x13e3318) = ic_p(GRAMMAR_LIBRARY), rpv_global(0x13e32f4) = ic_p(GRAMMAR_READING);
    *arena<U>(GRAMMAR_READING + 0x1114) = 0;
    rpv_global(0x13e32dc) = r.next(), rpv_global(0x13e32d0) = r.next(), rpv_global(0x13e32ec) = r.next(), rpv_global(0x13e3300) = r.next();
    rpv_global(0x13e330c) = 60, rpv_global(0x13e3314) = ic_p(0x600);
}
static U grammar_read(void *fn) {
    if (!g_grammar_word[224])
        for (int32_t k = 1; k <= 0x1e3; k++) {
            const int32_t word = ((const uint8_t *)0xfab668)[k];
            if (word != 2) g_grammar_word[word] = k;
        }
    g_grammar.states[0] = 0, g_grammar.top = 0, g_grammar.words = 0, g_grammar.most = 5 + (int32_t)(dev_next() % 60), g_grammar.odd = dev_next() % 4 == 0, g_grammar.deep = dev_next() % 8 == 0, g_grammar.deepest = 190 + (int32_t)(dev_next() % 240);
    return (U)((int(__cdecl *)())fn)();
}
#else
    au_tests({
        {0xc12770, grammar_scene, grammar_read,
         {{0xc11160, (void *)grammar_word}, AU(c0ae30, AuAny, AuX, AuW), {0xca1eb0, (void *)grammar_taken}, AU(ca1f80, AuAny, AuW, AuW), AU(c09bf0, AuAny, AuW), AU(c0d460, AuAny, AuW), AU(c0a750, AuAny, AuW),
          {0xc0f850, (void *)&grammar_begun<0xc0f850, 0x1118>}, {0xc0f940, (void *)&grammar_begun<0xc0f940, 0x111c>}, {0xc10e30, (void *)&grammar_begun<0xc10e30, 0x1120>}, {0xc0fa30, (void *)&grammar_begun<0xc0fa30, 0x1124>},
          {0xc12400, (void *)&grammar_begun<0xc12400, 0x1128>}, {0xc12680, (void *)&grammar_begun<0xc12680, 0x112c>}, {0xc0fae0, (void *)&grammar_begun<0xc0fae0, 0x1130>}, {0xc0fb50, (void *)&grammar_begun<0xc0fb50, 0x1134>},
          {0xc0ccf0, (void *)&grammar_found<0xc0ccf0, 0x1118>}, {0xc0cd50, (void *)&grammar_found<0xc0cd50, 0x111c>}, {0xc0cdb0, (void *)&grammar_found<0xc0cdb0, 0x1120>}, {0xc0ce10, (void *)&grammar_found<0xc0ce10, 0x1124>},
          {0xc0ce70, (void *)&grammar_found<0xc0ce70, 0x1128>}, {0xc0ced0, (void *)&grammar_found<0xc0ced0, 0x112c>}, {0xc0cbd0, (void *)grammar_program}, AU(c0cc30, AuAny, AuW, AuW), AU(c0cc90, AuAny, AuW, AuW), AU(c0cf30, AuAny, AuW, AuW), AU(c0cf90, AuAny, AuW, AuW),
          {0xc0e1b0, (void *)&grammar_made<0xc0e1b0, 0x1118>}, {0xc0e4c0, (void *)&grammar_made<0xc0e4c0, 0x111c>}, {0xc10ca0, (void *)&grammar_made<0xc10ca0, 0x1120>}, {0xc10940, (void *)&grammar_made<0xc10940, 0x1124>},
          {0xc110e0, (void *)&grammar_made<0xc110e0, 0x1128>}, {0xc12600, (void *)grammar_lowered}, {0xc0aee0, (void *)grammar_valued}, {0xc0cff0, (void *)grammar_as_sort},
          {0xc0d780, (void *)&grammar_set<0xc0d780>}, {0xc0d880, (void *)&grammar_set<0xc0d880>}, {0xc0da10, (void *)&grammar_set<0xc0da10>}, {0xc0db10, (void *)&grammar_set<0xc0db10>}, {0xc10650, (void *)grammar_set_plain},
          {0xc0aff0, (void *)&grammar_both<0xc0aff0>}, {0xc0b0e0, (void *)&grammar_both<0xc0b0e0>}, {0xc0fc50, (void *)grammar_named}, {0xc09d40, (void *)grammar_put}, {0xc0a7c0, (void *)grammar_written},
          {0xc0a8d0, (void *)&grammar_filled<0xc0a8d0, 0xff>}, {0xc0ba00, (void *)&grammar_filled<0xc0ba00, ~0u, 0xffff>}, {0xc0bc90, (void *)&grammar_filled<0xc0bc90, 0xff>}, AU(c0a620, AuAny, AuW, AuW), AU(c0a6e0, AuAny, AuW, AuW),
          AU(c0fcc0, AuAny, AuW, AuW, AuW), AU(c0fc00, AuAny, AuW, AuW, AuW), AU(c47120, AuAny, AuW), AU(c47160, AuAny, AuW), {0xdddc77, (void *)grammar_room_gone}, {0xdde1d8, (void *)grammar_room}},
         {0x13e3318, 0x13e32f4, 0x13e32dc, 0x13e32d0, 0x13e32ec, 0x13e3300, 0x13e330c, 0x13e3314}, 3000},
    });
#endif
