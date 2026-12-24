// Long functions that say the same thing again and again, the fifth lot (forever/src/rewrite/repeats_e.cpp), on what the files before have.
// Most of the texts here are the game's own functions at work, on memory of the case's: what they are made of matters to these.
#if EQUIV_PART == 1
// (never past the end, where the globals are noted: from 0x18000 again then, the oldest long done with)
static U &re_next(U size) { U &next = *arena<U>(0x2c); if (next + size > 0x1f000) next = 0x18000; return next; }
static void *__cdecl re_alloc(U size) {   // as much as is asked for, one after the other
    dev_note(0xbcdfc0, size);
    U &next = *arena<U>(0x2c);
    void *const p = arena<void>(next);
    if (size < 0x4000 && next + size < 0x14000) next += (size + 15) & ~15u;
    return p;
}
static void re_text_at(Rng &r, U at, const char *words) {
    U *const t = arena<U>(at);
    uint16_t *const c = arena<uint16_t>(at + 0x10);
    U n = 0;
    for (; words[n]; n++) c[n] = (uint8_t)words[n];
    c[n] = 0, t[0] = (U)r.range(1, 2), t[1] = n, t[2] = 0x70, t[3] = ic_p(at + 0x10);
}
static U *re_text(const char *words, bool narrow = false) {
    U n = 0;
    while (words[n]) n++;
    U &next = re_next(0x20 + n * 2 + 2), *const t = arena<U>(next);
    next += 0x10;
    void *const c = arena<void>(next);
    next += (n * 2 + 2 + 15) & ~15u;
    for (U i = 0; i <= n; i++) if (narrow) ((char *)c)[i] = words[i]; else ((uint16_t *)c)[i] = (uint8_t)words[i];
    t[0] = 1 + (dev_next() & 1), t[1] = n, t[2] = n + 1, t[3] = (U)(uintptr_t)c;
    return t;
}
static U *__fastcall re_empty(U which) { dev_note(0xbd0490, which & 0xff); return re_text(""); }
template <int N> static const char *re_one_of(const char *const (&all)[N]) { return all[dev_next() % N]; }
static const char *const RE_WORDS[] = {"", "Rock", "A\\B", "My Music", "x"};
template <U AT> static U **__fastcall re_named(U **to) { dev_note(AT, 1), *to = re_text(re_one_of(RE_WORDS)); return to; }
template <U AT, bool OWN = true> static U **__fastcall re_number(U **to, U n) {   // (small, by its last digits)
    dev_note(AT, n);
    const char digits[3] = {(char)('0' + n % 10), (char)('0' + n / 10 % 10), 0};
    *to = re_text(digits);
    return to;
}
static int __cdecl re_compared(U letter) { return letter == 'c' ? 'C' : (int)letter; }   // (one letter is as its capital)
static void re_note_bytes(U at, const U *t) { dev_note(at, t[0]), dev_note(at, t[1]); for (U i = 0; i <= t[1] && i < 0x80; i++) dev_note(at, ((const uint8_t *)(uintptr_t)t[3])[i]); }
static const struct { U at; void *stand_in; } RE_TEXTS[] = {{0xbcdfc0, (void *)re_alloc}, {0xbcdfd0, (void *)re_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbd0490, (void *)re_empty}, {0xdde005, (void *)re_compared}};
// a piece's path
static U *__thiscall re_file(void *library, U *file, U **path) { h6_note<0x496610>((U)(uintptr_t)library), re_note_bytes(0x496610, *path), file[0] = dev_next(), file[12] = dev_next(); return file; }
static U *__thiscall re_track(U *ref, U **name, const U *file, U how) {
    re_note_bytes(0x4a2db0, *name), dev_note(0x4a2db0, file[0]), dev_note(0x4a2db0, how);
    static const char *const TRACKS[] = {"A/B\\C", "Own\\..\\D/E", "..\\..\\x\\y", "z", ""};
    for (U i = 0; i < 2; i++) {
        const char *const words = re_one_of(TRACKS);
        char *const to = arena<char>(0x1cc00 + i * 0x40);
        int n = 0;
        do to[n] = words[n];
        while (words[n++]);
    }
    *arena<U>(0x1ce00) = ic_p(0x1cc00), *arena<U>(0x1cd6c) = ic_p(0x1ce00), *arena<U>(0x1ccd0) = ic_p(0x1cc40), arena<uint8_t>(0x1ce10)[1] = (uint8_t)(dev_next() % 4);
    ref[1] = dev_next() % 5 ? dev_next() | 1 : dev_next() & ~1u, ref[2] = ic_p(0x1cc00);
    return ref;
}
static U __thiscall re_sides(void *self) { h6_note<0xbb3e70>((U)(uintptr_t)self); return ic_p(0x1ce10); }
template <U AT> static void __thiscall re_struct_gone(const U *it) { dev_note(AT, it[0]); }
static U __thiscall re_is_file(U **text) { re_note_bytes(0xbdac20, *text); return (dev_next() & ~0xffu) | (dev_next() % 5 == 0); }
static U *__thiscall re_piece(U *ref, U **name, const U *file) { nb_note(0x5cdf30, *name), dev_note(0x5cdf30, file[0]), dev_note(0x5cdf30, file[12]), ref[2] = dev_next(); return arena<U>(0x1ce40); }
static void re_piece_path(Rng &r) {
    rc_noise(r, 0x1c000, 0x1d000);
    static const char *const STARTS[] = {"Tracks\\Coasters", "TraCks\\Coasters", "Tracks\\TrackedRides", "Tracks\\Coaster", "Trails\\Coasters"};
    static const char *const MIDDLES[] = {"", "\\Track12", "\\My", "\\Own\\A", "\\My\\..\\B", "\\TraCk", "X"};
    static const char *const ENDS[] = {"", "\\File", "\\File Demo", "Demo", "\\..\\Q", "\\a/b", "demo"};
    static const char *const WHOLES[] = {"Style\\Vanilla\\Rides\\CrazyGolf\\CrazyGolf", "Style\\Vanilla\\Rides\\Elevator\\Elevator", "Style\\Vanilla\\Rides\\LauncherFreeFall\\LauncherFreeFall", "Style\\Vanilla\\Rides\\RotoDrop\\RotoDrop",
        "Style\\Vanilla", "Tracks\\Platforms\\Vanilla\\StationSet01", "TraCks\\Platforms\\Vanilla\\StationSet01", "Demo", "emo", ""};
    static const char *const NAMES[] = {"Station", "Straight", "PathCorner", "StraightTo1mSlope", "2mSlope", "1mSlopetoStraight", "Hole01", "Hole02", "Hole03", "Hole04", "Hole05", "Hole06", "ElevatorBaseSec", "ElevatorMidSec", "ElevatorTopSec",
        "LauncherFFBaseSec", "LauncherFFMidSec", "LauncherFFTopSec", "RotoDropBase", "RotoDropMidSec", "RotoDropTop", "CableCar1", "GoKart", "Inverted x", "NoPlatform", "Standard", "Wooden2", "Wood", "Stations", "standard"};
    char path[0x80];
    const auto put = [&path](const char *words, int at) { for (; (path[at] = *words); words++) at++; return at; };
    if (r.range(0, 1)) put(ENDS[r.range(0, 6)], put(MIDDLES[r.range(0, 6)], put(STARTS[r.range(0, 4)], 0)));
    else put(WHOLES[r.range(0, 9)], 0);
    re_text_at(r, 0x1c000, path), re_text_at(r, 0x1c100, NAMES[r.range(0, 29)]);
    ic_self(0xb8) = ic_p(0x1c000), ic_self(0xbc) = ic_p(0x1c100);
}
static U __thiscall re_led(void *self, U piece, U first, U none) { h6_note<0x5d89c0>((U)(uintptr_t)self, piece, first & 0xff, none); return dev_next(); }
// a menu
static U __cdecl re_base() { dev_note(0xc03a80, 1); if (dev_next() % 5 == 0) return 0; *arena<U>(0x1c200) = 0x5c3a63; return ic_p(0x1c200); }
static U __stdcall re_started(U **path) { nb_note(0x7faf90, *path); return dev_next(); }
static void __thiscall re_given(void *self, U *text) { h6_note<0x57ac20>((U)(uintptr_t)self), nb_note(0x57ac20, text), --text[0]; }
template <U AT, U GLOBAL> static U __thiscall re_made(void *self, U a) { h6_note<AT>((U)(uintptr_t)self, a), *(U *)(uintptr_t)GLOBAL = (U)(uintptr_t)self, *arena<U>((uint8_t *)self - arena<uint8_t>(0) + 0x24) = ic_p(IC_SELF); return (U)(uintptr_t)self; }
static void __thiscall re_longer(U *list, U count) {   // a list of texts made longer: the new ones say nothing
    h6_note<0x460f20>((U)(uintptr_t)list, count, list[0], list[1]);
    U *const all = (U *)re_alloc(0x80) + 1;
    all[-1] = count;
    for (U i = 0; i < count && i < 8; i++) all[i] = i < list[1] ? ((const U *)(uintptr_t)list[0])[i] : (U)(uintptr_t)re_text("");
    list[0] = (U)(uintptr_t)all, list[1] = count;
}
static void __fastcall re_told_so(U how) { dev_note(0x642c50, how & 0xff); }
static void __cdecl re_told() { dev_note(0xa459e0, 1); }
static void re_menu(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c800);
    static const U WHAT[] = {0x3afb4c73, 0x3afb4c74, 0x3afb4c75, 0x3afb4c76, 0x3afb4c77, 0x3afb4c78, 0x3afb4c79, 0};
    U *const a = arena<U>(0x60);
    a[0] = WHAT[r.range(0, 7)], a[1] = ic_p(0x1c400), ic_self(0x2b8) = r.range(0, 1) ? a[1] : r.next();
    ic_self(0x228) = ic_p(0x1c000), ic_self(0x22c) = (U)r.range(0, 2);
    for (U i = 0; i < 3; i++) *arena<U>(0x1c000 + i * 4) = r.next();
    for (U at : {0x2fcu, 0x298u}) ic_self(at) = r.range(0, 1) * r.next();
    const int k = r.range(0, 5);
    ic_self(0x188) = ic_p(ic_part_at(k)), ic_self(0x184) = ic_p(ic_part_at((k + r.range(1, 5)) % 6)), ic_self(0x18c) = ic_p(IC_SELF + 0x3c);
    for (int i = 0; i < 6; i++) {
        re_text_at(r, 0x1c500 + (U)i * 0x40, "old"), ic_part(i, 0x188) = ic_p(0x1c500 + (U)i * 0x40);
        ic_part(i, 0x18c) = r.range(0, 1) ? ic_p(0x1c704 + (U)i * 0x10) : 0;
        ic_part(i, 0xd4) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0, ic_part(i, 0x24) = ic_p(IC_SELF);
    }
    for (U g : {0x1306cd0u, 0x134297cu, 0x1306194u, 0x12f8084u, 0x1341930u, 0x13428fcu}) *(U *)(uintptr_t)g = r.range(0, 1) || g == 0x13428fc ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    *(U *)0x1103c58 = r.next();
}
// music
static void __thiscall re_look(U *search, U **folder, U **pattern) { re_note_bytes(0xbe5570, *folder), re_note_bytes(0xbe5570, *pattern), search[0] = dev_next(), search[1] = ic_p(IC_SELF + 0x40); }
static U __thiscall re_more(void *each) { h6_note<0x5000004>((U)(uintptr_t)each); return (dev_next() & ~0xffu) | (++*arena<U>(0x1d208) < 16 && dev_next() % 8 < 6); }   // (few enough that a folder's folders end)
static U **__thiscall re_file_name(const U *search, U **to) {
    dev_note(0x4042d0, search[0]);
    static const char *const FILES[] = {".", "..", "a.wav", "In", "b\\c", "a.wav", "Out"};
    U *const t = re_text(re_one_of(FILES), true);
    if (dev_next() % 3 == 0) t[2] = t[1];
    if (dev_next() % 3 == 0) ((char *)(uintptr_t)t[3])[t[1]] = 'q';
    *to = t;
    return to;
}
static U __fastcall re_is_like(const char *pattern, const char *name) { ra_letters(0xc21100, pattern), ra_letters(0xc21100, name); return (dev_next() & ~0xffu) | (dev_next() % 7 == 0); }
static U **__fastcall re_without(U **to, U **text, U **what, U **with) { nb_note(0xcd25c0, *text), nb_note(0xcd25c0, *what), nb_note(0xcd25c0, *with), *to = re_text(re_one_of(RE_WORDS)); return to; }
static void __thiscall re_music(void *self, U **name, U **title, U **folder, U last) { h6_note<0x53eb40>((U)(uintptr_t)self, last), nb_note(0x53eb40, *name), nb_note(0x53eb40, *title), nb_note(0x53eb40, *folder); }
static void __thiscall re_look_gone(const U *search) { dev_note(0xbe47b0, search[0]); }
// a ring of small texts, for what makes thousands of them
static U *re_ring() {
    U &next = *arena<U>(0x1d208);
    U *const t = arena<U>(0x18000 + (next++ % 64) * 0x40);
    t[0] = 1 + (dev_next() & 1), t[1] = 2, t[2] = 3, t[3] = (U)(uintptr_t)(t + 4), t[4] = (dev_next() & 0xff) | 0x410100, t[5] = 0;
    return t;
}
static void *__cdecl re_ring_room(U size) { dev_note(0xbcdfc0, size); return re_ring(); }
static void *__thiscall re_ring_from(U *t, const char *from) { ra_letters(0xbcf850, from); return t; }
static U **__fastcall re_ring_number(U **to, U n) { dev_note(0xcd23d0, n), *to = re_ring(); return to; }
static U **__fastcall re_ring_after(U **to, const char *start, U **text) { ra_letters(0x403ce0, start), nb_note(0x403ce0, *text), *to = re_ring(); return to; }
static U **__thiscall re_ring_with(U **text, U **to, U **more) { nb_note(0x403bb0, *text), nb_note(0x403bb0, *more), *to = re_ring(); return to; }
static U **__thiscall re_ring_letters(U **text, U **to, const char *more) { nb_note(0x403be0, *text), ra_letters(0x403be0, more), *to = re_ring(); return to; }
static U **__thiscall re_picture(U **to, U **name, void *self, U of) { nb_note(0x6a39d0, *name), h6_note<0x6a39d0>((U)(uintptr_t)self, of), *to = re_ring(); return to; }
static U __thiscall re_offered(void *self, U what, U how, U place, U which, U of, U a, U b, U c, U d, U none, U **picture) {
    h6_note<0x4f1c50>((U)(uintptr_t)self, what, how, place, which, of, a, b, c, d, none), nb_note(0x4f1c50, *picture);
    return (dev_next() & ~0xffu) | (what < 5 || what == 0x2f ? dev_next() & 1 : dev_next() % *arena<U>(0x1d204) == 0);
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.push_back({s.at, s.stand_in});
            return more;
        };
        const Stubs piece = {{0x5d9720, (void *)&rb_once_in<0x5d9720, 4>}, IC_T(5e3f00, U, U, U, U), {0x5d5030, (void *)&nc_maybe<0x5d5030>}, {0x5d4fd0, (void *)&nc_maybe<0x5d4fd0>}, {0x4e6410, (void *)&ne_put<0x4e6410>}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, IC_T(8055c0, U),
            {0x4ea450, (void *)&rb_reference<0x4ea450>}, {0x59dc60, (void *)&h6t<0x59dc60, U>}, {0x5d89c0, (void *)re_led}, IC_T(5c45e0, U), {0x5d4f10, (void *)&nc_maybe<0x5d4f10>}, IC_T(59a050, U)};
        static const std::vector<NcCase> cases = {
            {{0x87fd50, NONE, true, 0, {}, texts({{0x496040, (void *)&ic_single<0x496040>}, {0x496610, (void *)re_file}, {0x4a2db0, (void *)re_track}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0xbb4280, (void *)&nc_maybe<0xbb4280>},
                {0xbb3e70, (void *)re_sides}, {0xbdac20, (void *)re_is_file}, {0x5cdf30, (void *)re_piece}, IC_T(bd14e0, U), {0xbd1880, (void *)nb_found_gone}}), {}, re_piece_path, 'v'}, 't', {}},
            {{0x5e5a90, 0x12f5608, true, 2, {ic_kept(0x54)}, piece, {{0x40, 0x94, (void *)rb_kind}}, [](Rng &r) {
                nt_handles(), rc_noise(r, 0x1cc00, 0x1cd00), rc_same_ids(0x12f5608, {0x12f54e0}), rc_chain(r, 0x15c);
                for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x178, true);
                arena<U>(0x60)[0] = ic_p(ic_part_at(r.range(0, 5))), arena<U>(0x60)[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0x104) = (uint8_t)r.range(0, 1);
            }, 'v'}, 't', {0x12f54e0}},
            {{0x7c7de0, NONE, true, 3, {}, texts({{0xcd23d0, (void *)&re_number<0xcd23d0>}, {0x7fa730, (void *)&nc_maybe<0x7fa730, U>}, {0x7578c0, (void *)&nc_maybe<0x7578c0, U>}}), {}, [](Rng &r) {
                rc_noise(r, 0x1c000, 0x1c200), re_text_at(r, 0x1c000, "was");
                U *const a = arena<U>(0x60);
                *arena<U>(0x1c100) = ic_p(0x1c000), a[0] = ic_p(0x1c100), a[1] = (U)r.range(-1, 4), a[2] = r.range(0, 7) ? (U)r.range(0, 12) : r.next();
                *(U *)0x130abd8 = ic_p(0x1c110), *(U *)0x1306530 = ic_p(0x1c120), *arena<U>(0x1c110) = (U)r.range(-1, 4), *arena<U>(0x1c120) = (U)r.range(-1, 4);
                arena<U>(0x1c180)[0] = 0x69704741, arena<U>(0x1c180)[1] = r.range(0, 1) * 0x51;
                for (int k = 0; k < 6; k++) ic_part(k, 0x14) = r.range(0, 3) ? ic_p(0x1c180) : 0;
            }, 'v'}, '3', {0x130abd8, 0x1306530}},
            {{0xa50640, NONE, true, 2, {}, texts({{0xa590d0, (void *)&rb_once_in<0xa590d0, 8, U, U>}, {0xc03a80, (void *)re_base}, {0x440fd0, (void *)&ic_single<0x440fd0>}, IC_T(440e70), {0x7faf90, (void *)re_started}, {0x57ac20, (void *)re_given},
                IC_T(440bf0, U, U), IC_T(4371d0, U, U), {0x708520, (void *)&ic_single<0x708520>}, IC_T(707530), {0x4366e0, (void *)&ic_single<0x4366e0>}, IC_T(985050), {0x7b6180, (void *)&re_made<0x7b6180, 0x1306cd0>}, IC_T(7b50d0),
                {0xa5de40, (void *)&ic_single<0xa5de40>}, IC_T(a5c1a0), IC_T(a5a640), {0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, {0xddcf39, (void *)nk_each_gone}, {0x460f20, (void *)re_longer},
                IC_T(9bead0, U), {0x9ead70, (void *)&ic_single<0x9ead70>}, {0x659770, (void *)&re_made<0x659770, 0x12f8084>}, IC_T(a4ad40), IC_T(a479d0), {0x642c50, (void *)re_told_so}, {0xa459e0, (void *)re_told}}),
                {IC_V(SELF, 0xe4), IC_V(SELF + 0x40, 8, U)}, re_menu, 'b'}, 't', {0x1306cd0, 0x134297c, 0x1306194, 0x12f8084, 0x1341930, 0x13428fc, 0x1103c58}},
            {{0x53eea0, NONE, true, 1, {}, texts({{0x458150, (void *)&re_named<0x458150>}, {0x458170, (void *)&re_named<0x458170>}, {0xbe5570, (void *)re_look}, {0x4042d0, (void *)re_file_name}, {0xc21100, (void *)re_is_like}, {0xcd25c0, (void *)re_without},
                {0x53eb40, (void *)re_music}, {0xbe47b0, (void *)re_look_gone}}), {{SELF + 0x40, 4, (void *)re_more}, {SELF + 0x40, 0x10, (void *)&rb_once_in<0x5000010, 2>}, IC_V(SELF + 0x40, 8), IC_V(0x40, 0)}, [](Rng &r) {
                *arena<U>(0x1d208) = 0, rc_noise(r, 0x1c000, 0x1c200), re_text_at(r, 0x1c000, r.range(0, 2) ? "Folder" : ""), arena<U>(0x60)[0] = ic_p(0x1c000);
                ic_self(0x10) = r.next(), ic_self(0x1c) = r.range(0, 3) ? r.next() : ic_self(0x10), ic_self(0xc) = ic_p(0x1c100), ic_self(0x24) = (U)r.range(0, 3), ic_self(0x28) = (U)r.range(0, 6);
                for (U i = 0; i < 8; i++) *arena<U>(0x1c100 + i * 4) = r.range(0, 2) ? ic_p(ic_part_at(r.range(0, 5)) + 0x40) : 0;
            }, 'v'}, 't', {}},
            {{0x4f1e60, NONE, true, 4, {}, {{0xbcdfc0, (void *)re_ring_room}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbcf850, (void *)re_ring_from}, {0xcd23d0, (void *)re_ring_number}, {0x403ce0, (void *)re_ring_after},
                {0x403bb0, (void *)re_ring_with}, {0x403be0, (void *)re_ring_letters}, {0x6a39d0, (void *)re_picture}, {0x4f1c50, (void *)re_offered}}, {}, [](Rng &r) {
                arena<U>(0x60)[2] = ic_p(0x1c000), arena<U>(0x60)[3] = ic_p(0x1c008), *arena<U>(0x1d204) = r.range(0, 1) ? 100 : 100000;
                for (U i = 0; i < 4; i++) *arena<U>(0x1c000 + i * 4) = r.next();
                *(U *)0x12f4ff0 = r.next();
            }, 'b'}, 't', {0x12f4ff0}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0x4f1e60 ? 20 : 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
