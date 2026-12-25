// An overlay's addresses and items, and a coaster's track made anew (forever/src/rewrite/repeats_zzzo.cpp).
#if EQUIV_PART == 1
static void __cdecl laid_told(const char *what, ...) {   // (as many texts as it asks for)
    va_list all;
    va_start(all, what);
    dev_note(0xc34850, (U)(uintptr_t)what);
    for (const char *c = what; *c; c++)
        if (c[0] == '%' && c[1] == 's') ra_letters(0xc34850, va_arg(all, const char *));
    va_end(all);
}
static void laid_name(Rng &r) {
    U *const name = re_text(re_one_of(RE_WORDS), true);
    if (r.range(0, 2) == 0) name[2] = name[1], ((char *)(uintptr_t)name[3])[name[1]] = 'q';
    ic_self(0x24) = (U)(uintptr_t)name, *(uint8_t *)0x10f3058 = r.range(0, 4) != 0;
}
// addresses
enum : U { LAID_PLACES = 0x13000 };
static U __thiscall laid_found(U self, U address) { return h6_note<0xc3b130>(self, address), dev_next() % 3 ? ic_p(LAID_PLACES + dev_next() % 0x40 * 4) : 0; }
static void laid_addresses(Rng &r) {
    wordy_fresh(r), laid_name(r), rc_noise(r, LAID_PLACES, LAID_PLACES + 0x100);
    *(uint8_t *)0x13d0df2 = r.range(0, 1) ? (uint8_t)r.next() : 0;
    ic_self(0x28) = ic_p(AU_B), ic_self(0x78) = ic_p(AU_A), ic_self(0x7c) = ic_p(AU_A + 0x40);
    for (U k = 0; k < 3; k++) *arena<U>(AU_A + k * 4) = (U)r.range(0, 4), *arena<U>(AU_A + 0x40 + k * 4) = ic_p(AU_C + k * 0x40);
    arena<U>(0x60)[0] = r.range(0, 2) ? r.next() : 0, arena<U>(0x60)[1] = (U)r.range(-1, 1);
}
// items
static U __thiscall laid_next(U self) { return h6_note<0xc3b860>(self), *arena<U>(0x74) = 1, *arena<U>(0x78) = dev_next(); }
static U __fastcall laid_place(U stream) {
    dev_note(0xc51360, stream);
    U &step = *arena<U>(0x74);
    if (step == 1) return step = 2, *arena<U>(0x7c) = dev_next() % 0x200;
    if (step == 2) return step = 0, dev_next() % 3 ? *arena<U>(0x78) + *arena<U>(0x7c) : dev_next();
    return dev_next();
}
static U __thiscall laid_made(U maker, U with, U more) { return h6_note<0x700102e>(maker, with, more), with & 1 ? 0 : ic_p(AU_D + dev_next() % 3 * 4); }
static U __thiscall laid_runs(U self, U kind, U stream) {
    h6_note<0xc3b2c0>(self, kind, stream);
    if (dev_next() % 5 == 0) return 0;
    U *const runs = arena<U>(AU_D + 0x40);
    runs[1] = (dev_next() & 0xffff) | dev_next() % 5 << 16, runs[2] = dev_next() % 4, runs[3] = ic_p(AU_D + 0x80), runs[4] = ic_p(AU_D + 0xa0);
    for (U k = 0; k < 4; k++) arena<uint16_t>(AU_D + 0x80)[k] = (uint16_t)(dev_next() % 3), arena<uint16_t>(AU_D + 0xa0)[k] = (uint16_t)dev_next();
    return (U)(uintptr_t)runs;
}
static U __thiscall laid_reader(U *reader, U stream) { return dev_note(0xbe4530, stream), reader[0] = dev_next(), 0; }
static void __thiscall laid_read(const U *reader) { dev_note(0xbe4f30, reader[0]); }
static U __thiscall laid_reads(U loader, const U *reader, U from, U what) { return h6_note<0x700102f>(loader, reader[0], from, what), dev_next(); }
static void laid_items(Rng &r) {
    wordy_fresh(r), laid_name(r);
    const int32_t stream = r.range(0, 2) ? r.range(0, 2) : r.range(-2, -1);
    const U version = (U)r.range(0, 7);
    ic_self(0x28) = ic_p(AU_B), ic_self(0x2c) = r.range(0, 9) ? 2 + (U)r.range(0, 1) : (U)-1, ic_self(0x40) = ic_p(0x12000), ic_self(0x44) = r.range(0, 4) ? ~0u : r.next();
    ic_self(0x60) = version, ic_self(0x6c) = ic_p(AU_B + 0x40), ic_self(0x90) = (U)r.range(0, 3), ic_self(0x94) = r.range(0, 2) ? ic_p(AU_B + 0x140) : 0;
    *arena<U>(AU_B + 0x70) = r.range(0, 9) ? 2 + (U)r.range(0, 1) : (U)r.range(-1, 1), *arena<U>(AU_B + 0x7c) = ic_p(AU_B + 0x100);
    const U kinds = (U)r.range(0, 4);
    *arena<U>(AU_B + 0x110) = kinds * 20 + (U)r.range(0, 19), *arena<U>(AU_B + 0x118) = ic_p(AU_C);
    for (U k = 0; k < 3; k++) *arena<U>(AU_B + 0x140 + k * 8) = r.range(0, 2) ? ic_p(AU_D + k * 4) : 0, *arena<U>(AU_D + k * 4) = ic_p(WORDY_TABLES);
    for (U k = 0; k < 0x40; k++) *arena<U>(0x12000 + k * 4) = r.range(0, 1) ? 0 : r.next();
    for (U k = 0; k < 4; k++) {
        U *const kind = arena<U>(AU_C + k * 0x14);
        const U many = (U)r.range(0, 3), streamed = (U)r.range(0, 3);
        const bool none = stream < 0 ? !many : version != 5 && !streamed;
        kind[0] = r.range(0, 6) ? ic_p(AU_A + k * 0x40) : 0, kind[1] = (r.next() & ~1u) | (none && r.range(0, 1)), kind[2] = many | streamed << 16, kind[3] = r.range(0, 2) ? ic_p(AU_A + 0x140 + k * 0x10) : 0, kind[4] = (U)r.range(0, 1);
        *arena<U>(AU_A + 0x148 + k * 0x10) = (r.range(0, 2) ? (U)stream : (U)r.range(0, 2)) << 16;
        rpq_table(AU_A + k * 0x40, WORDY_TABLES + 0x40, {{0xc, (void *)laid_made}, AUV(0x14, 7001030, AuAny, AuW, AuW), AUV(0x28, 7001031, AuAny, AuW, AuW)}), *arena<U>(AU_A + 8 + k * 0x40) = wordy_any();
    }
    rpq_table(AU_D, WORDY_TABLES, {{0, (void *)laid_reads}, AUV(8, 7001032, AuYes, AuW, AuW, AuW, AuW), AUV(0x1c, 7001033, AuAny, AuW, AuW)});
    arena<U>(0x60)[0] = ic_p(0x200), *arena<U>(0x21c) = (U)r.range(0, 0x200), arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = (U)stream, *arena<U>(0x74) = 0;
}
// a track
enum : U { LAID_SHAPES = 0x10800, LAID_TRAINS = 0x10c00, LAID_BLOCKS = 0x11000, LAID_RIDE = 0x11800, LAID_KIND = 0x11700 };
static U laid_piece(U k) { return ic_p(AU_A + k % 4 * 0x200); }
static U __fastcall laid_shape(U part) { return dev_note(0x7001034, part), ic_p(LAID_SHAPES + (part - ic_p(AU_A)) / 0x200 * 0x100); }
static U __fastcall laid_first(const U *train) { return dev_note(0x5d4fd0, (U)(uintptr_t)train), train[0]; }
static U __fastcall laid_last(const U *train) { return dev_note(0x5d5030, (U)(uintptr_t)train), train[1]; }
static U __fastcall laid_trains(U ride) { return dev_note(0x59b030, ride), dev_next() % 9 ? ic_p(LAID_TRAINS) : 0; }
static U __fastcall laid_train(U train) { return dev_note(0x5d49d0, train), train < ic_p(LAID_TRAINS + 0x20) && dev_next() % 2 ? train + 0x10 : 0; }
static U __thiscall laid_on(U self, U piece, U *steps, U many) {
    h6_note<0x92ee40>(self, piece, *steps, many);
    *steps += 1 + dev_next() % 2;
    return dev_next() % 7 ? laid_piece((piece - ic_p(AU_A)) / 0x200 + 1) : 0;
}
static const float *__thiscall laid_rises(U piece, float *room, U how) {
    static const float RISES[] = {0.02f, 0.02f, 0.5f, 0, 0, -0.02f, -1, 0.01f, -0.01f, 0.011f};
    return h6_note<0x5bef10>(piece, how), room[1] = dev_next() % 60 ? RISES[dev_next() % 10] : __builtin_nanf(""), room;
}
static U __fastcall laid_kind(U of) { return dev_note(0xbb3e70, of), *arena<U>(LAID_KIND + 0x30) = dev_next(), ic_p(LAID_KIND); }
static void __fastcall laid_warned(U **title, U **about) { nb_note(0x468450, *title), nb_note(0x468450, *about); }
static void laid_track(Rng &r) {
    wordy_fresh(r), rc_noise(r, 0x10800, 0x12000);
    rpv_global(0x130b5c8) = 0, rpv_global(0x12f5608) = 1, rpv_global(0x12f54e0) = 2;
    for (U k = 0; k < 7; k++) {
        ic_self(4 + k * 4) = ic_p(0x11c00 + k * 0x20), ic_self(0x24 + k * 4) = r.range(0, 2) ? ic_p(0x11d00 + k * 8) : 0;
        *arena<U>(0x11d00 + k * 8) = ic_p(WORDY_TABLES), *arena<uint16_t>(0x11d04 + k * 8) = (uint16_t)r.range(0, 2);
    }
    rpq_table(0x11d00, WORDY_TABLES, {AUV(4, 7001035, AuAny, AuW)});
    ic_self(0x44) = ic_p(LAID_BLOCKS + 0x300), rsr_ref(r, 0x11e00, r.range(0, 9) ? ic_p(LAID_RIDE + 0x100) : 0, 2, LAID_BLOCKS + 0x300);
    for (U k = 0; k < 4; k++) {
        const U piece = AU_A + k * 0x200, shape = LAID_SHAPES + k * 0x100, block = LAID_BLOCKS + k * 0xc0;
        const auto other = [&] { return r.range(0, 1) ? laid_piece((U)r.range(0, 3)) : 0; };
        *arena<U>(piece + 0x40) = ic_p(WORDY_TABLES + 0x40), *arena<uint8_t>(piece + 0xd4) = r.range(0, 4) ? 0 : (uint8_t)r.range(1, 255), *arena<uint8_t>(piece + 0x190) = r.range(0, 1) ? (uint8_t)r.next() : 0;
        rsr_ref(r, piece + 0x98, r.range(0, 9) ? r.next() | 1 : 0, 0, block), rsr_ref(r, piece + 0x15c, other(), 1, block + 0x40), rsr_ref(r, piece + 0x178, other(), 1, block + 0x80);
        for (U at : {0xd8, 0xdc}) *arena<U>(shape + at) = r.range(0, 12) ? ic_p(shape + 0x40 + (at & 4)) : 0;
        *arena<U>(shape + 0x40) = (U)r.range(-3, 9), *arena<U>(shape + 0x44) = r.range(0, 4) ? *arena<U>(shape + 0x40) : (U)r.range(-3, 9);
    }
    *arena<void *>(WORDY_TABLES + 0x40 + 0x94) = (void *)laid_shape;
    for (U k = 0; k < 3; k++) *arena<U>(LAID_TRAINS + k * 0x10) = r.range(0, 9) ? laid_piece((U)r.range(0, 3)) : 0, *arena<U>(LAID_TRAINS + 4 + k * 0x10) = r.range(0, 9) ? laid_piece((U)r.range(0, 3)) : 0;
}
#else
    {
        const auto files = [](RprStubs more) {
            for (const auto &s : RprStubs{{0xddcdb5, (void *)rf_print}, {0xc34850, (void *)laid_told}}) more.push_back(s);
            return wordy_texts(more);
        };
        au_tests({
            {0xc3c850, laid_addresses, [](void *fn) { return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1]), 0u; },
             files({AU(c51360, AuAny, AuW), AU(c3b860, AuAny, AuW), {0xc3b130, (void *)laid_found}}), {0x10f3058, 0x13d0df2}, 5000},
            {0xc3d890, laid_items, [](void *fn) { return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, arena<U>(0x60)[0], arena<U>(0x60)[1], arena<U>(0x60)[2], 0), 0u; },
             files({{0xc51360, (void *)laid_place}, {0xc3b860, (void *)laid_next}, {0xc3b2c0, (void *)laid_runs}, {0xbe4530, (void *)laid_reader}, {0xbe4f30, (void *)laid_read}}), {0x10f3058}, 8000},
            {0x935a30, laid_track, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             wordy_texts({AU(92ea60, AuAny, AuW), AU(c207a0, AuAny, AuIn<16>, AuW), AU(59acc0, AuAt<LAID_RIDE>, AuW), AU(bb4280, AuAny, AuW), {0xbb3e70, (void *)laid_kind}, {0x59b030, (void *)laid_trains}, {0x5d49d0, (void *)laid_train}, {0x5d4fd0, (void *)laid_first}, {0x5d5030, (void *)laid_last},
                          {0x92ee40, (void *)laid_on}, {0x4e63e0, (void *)&wordy_in<0x4e63e0>}, {0x468450, (void *)laid_warned}, AU(9344d0, AuAny, AuW, AuW), AU(92e1d0, AuYes, AuW, AuW), AU(bc4200, AuYes, AuW), {0x5bef10, (void *)laid_rises}, AU(bc51e0, AuAny, AuX), AU(847530, AuAny, AuW, AuW, AuX),
                          AU(bc54b0, AuUpTo<7>, AuX), AU(92e870, AuFloat, AuW, AuW, AuB, AuW), AU(5bffe0, AuAny, AuW), AU(5d4940, AuAt<LAID_RIDE>, AuW), AU(930f30, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(92eef0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuB), AU(934360, AuAny, AuW, AuW, AuW), AU(933a20, AuAny, AuW, AuW, AuW)}),
             {0x130b5c8, 0x12f5608, 0x12f54e0}, 20000},
        });
    }
#endif
