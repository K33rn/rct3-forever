// Long functions that say the same thing again and again, the sixth lot (forever/src/rewrite/repeats_f.cpp), on what the files before have.
#if EQUIV_PART == 1
#include <cstdarg>
static int __cdecl rf_print(char *to, const char *how, ...) {
    va_list all;
    va_start(all, how);
    const int n = vsnprintf(to, 40, how, all);
    va_end(all);
    ra_letters(0xddcdb5, to);
    return n;
}
template <U AT> static U __thiscall rf_there(const U *ref, U none) { dev_note(AT, ref[0]), dev_note(AT, none); return (dev_next() & ~0xffu) | (dev_next() % 8 != 0); }
template <U AT> static U *__thiscall rf_reference(U *ref, U object) { dev_note(AT, object), ref[0] = dev_next(); return ref; }
// a vertex's source
static U *__fastcall rf_empty(U one) { dev_note(0xbd0520, one & 0xff); return re_text("", true); }
static int __cdecl rf_capital(int letter) { return letter >= 'a' && letter <= 'z' ? letter - 32 : letter; }
static void rf_vertex(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c400);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(ic_part_at(r.range(0, 5))), a[1] = ic_p(0x1c000), a[2] = ic_p(0x1c100), a[3] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    strcpy(arena<char>(0x1c100), r.range(0, 1) ? "Water_in" : r.range(0, 3) ? "vOut" : "");
    const auto bytes = [&r](U at, const char *words) {
        U *const t = arena<U>(at);
        strcpy(arena<char>(at + 0x10), words), t[0] = (U)r.range(1, 2), t[1] = (U)strlen(words), t[2] = 0x20, t[3] = ic_p(at + 0x10);
    };
    bytes(0x1c200, r.range(0, 1) ? "// it\n" : ""), *arena<U>(0x1c000) = ic_p(0x1c200);
    ic_self(0) = ic_p(0x1c040), ic_self(4) = r.range(0, 1) ? ic_p(0x1c060) : 0, ic_self(8) = (U)r.range(0, 3);
    for (U i = 0; i < 3; i++) {
        uint8_t *const p = arena<uint8_t>(0x1c040 + i * 4);
        p[0] = (uint8_t)r.range(0, 13), p[1] = (uint8_t)r.range(0, 14), p[2] = (uint8_t)(r.range(0, 1) ? r.range(0, 9) : r.range(0, 255));
        *arena<U>(0x1c060 + i * 4) = ic_p(0x1c280 + i * 0x40), bytes(0x1c280 + i * 0x40, i == 0 ? "place" : i == 1 ? "uv_2" : "");
    }
}
// a golfer
static U __thiscall rf_golfer(void *self) { h6_note<0x5000068>((U)(uintptr_t)self); return *arena<U>(0x1c000); }   // (the same one each time)
static void __thiscall rf_named(void *self, U **to) {
    h6_note<0x4e63e0>((U)(uintptr_t)self);
    static const char *const NAMES[] = {"Hole01", "Hole:2", "a:b:c", ":", ""};
    *to = re_text(re_one_of(NAMES));
}
static U *__thiscall rf_animation(U *ref, U **name, const U *file, U one) { re_note_bytes(0x4e6490, *name), dev_note(0x4e6490, file[0]), dev_note(0x4e6490, one), ref[0] = dev_next(), ref[2] = dev_next() % 8 ? dev_next() : 0; return ref; }
// a tutorial
static U *__thiscall rf_said(U *ref, U **name, U table, U one) {
    re_note_bytes(0x410c90, *name), dev_note(0x410c90, table), dev_note(0x410c90, one), ref[0] = dev_next();
    ref[2] = dev_next() % 4 ? re_text(re_one_of(RE_WORDS))[3] : 0;
    return ref;
}
static void rf_tutorial(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c400), re_text_at(r, 0x1c000, "Paths"), re_text_at(r, 0x1c080, "was"), ic_self(0x78) = ic_p(0x1c000), ic_self(0x7c) = ic_p(0x1c080), *(U *)0x1342708 = r.next();
    const int n = r.range(0, 3);
    ic_self(0x60) = ic_p(0x1c100);
    for (int i = 0; i <= n; i++) {
        const U at = 0x1c100 + (U)i * 0x10;
        *arena<U>(at) = i < n ? ic_p(at + 0x10) : 0, *arena<U>(at + 8) = ic_p(0x1c180 + (U)i * 8);
        for (U k = 0; k < 2; k++) re_text_at(r, 0x1c200 + (U)i * 0x40 + k * 0x20, "old"), *arena<U>(0x1c180 + (U)i * 8 + k * 4) = ic_p(0x1c200 + (U)i * 0x40 + k * 0x20);
    }
}
// a piece's look
static U __thiscall rf_traits(void *self) {
    h6_note<0x5000094>((U)(uintptr_t)self);
    *arena<U>(0x1f10) = dev_next() % 3 ? 3 : dev_next() % 6, *arena<uint8_t>(0x1f18) = (uint8_t)dev_next();
    return ic_p(0x1f00);
}
static U __cdecl rf_tool() { dev_note(0x4edc10, 1); return dev_next() % 4 ? ic_p(ic_part_at(dev_next() % 6)) : 0; }
static U __fastcall rf_looks(void *self, U a, U b, U c, U d, U e, U f, U one) {
    h6_note<0x5cf730>((U)(uintptr_t)self, a & 0xff, b & 0xff, c & 0xff, d & 0xff, e & 0xff, f & 0xff, one & 0xff);
    return ic_p(ic_part_at(dev_next() % 6));
}
// the layers
template <U AT, class... P> static U __thiscall rf_settings(void *, P... all) {
    const U *const given[] = {all...};
    static_assert(sizeof...(P) == 16);
    const char *k = AT == 0x930ac0 ? "dddmmd" : AT == 0x92bfd0 ? "dddmm" : AT == 0x930c20 ? "ddmmd" : "ddmm";
    for (int i = 0; k[i]; i++)
        for (int n = 0; n < (k[i] == 'm' ? 16 : 1); n++) dev_note(AT, given[i][n]);
    return dev_next();
}
#define RF_P const U *
#define RF_SETTINGS(AT) {AT, (void *)&rf_settings<AT, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P, RF_P>}
static void __thiscall rf_matrix(void *self, U which, const U *to) {
    h6_note<0x50000b8>((U)(uintptr_t)self, which);
    if (which) dev_note(0x50000b8, (U)(uintptr_t)to);
    else for (int i = 0; i < 16; i++) dev_note(0x50000b8, to[i]);
}
static U *__thiscall rf_ride(void *self, U *ref) {
    h6_note<0x92ecd0>((U)(uintptr_t)self);
    U *const its = dev_next() & 1 ? ref : arena<U>(0x1f40);
    ref[0] = dev_next(), its[1] = ic_p(IC_HANDLES + (dev_next() % 8 ? dev_next() % 6 : dev_next() % 10) * 0x10);
    return its;
}
static float __thiscall rf_fade(void *self, const U *ref) { h6_note<0x92e510>((U)(uintptr_t)self, ref[0]); return (float)(dev_next() % 1000) * 0.001f; }
static void rf_textures(Rng &r, std::initializer_list<U> where) {   // each with its first picture
    U at = 0x1c000;
    for (U w : where) {
        ic_self(w) = ic_p(at), *arena<U>(at + 0x30) = (r.next() & ~0xffffu) | (U)r.range(1, 3), *arena<U>(at + 0x34) = ic_p(at + 0x38);
        *arena<U>(at + 0x38) = ic_p(at + 0x3c), *arena<U>(at + 0x3c) = ic_p(at + 0x40), *arena<U>(at + 0x40) = r.next(), at += 0x50;
    }
}
static void __thiscall rf_seen_from(void *self) { h6_note<0xcd75c0>((U)(uintptr_t)self), dev_note(0xcd75c0, *(U *)0x14002fc), dev_note(0xcd75c0, *(U *)0x1400304); }
static void rf_device(Rng &r) { *(U *)0x13d0db8 = ic_p(ic_part_at(r.range(0, 5))); }
// an effect's words: each rule of the scanner's with the shortest text that meets it, found by going through its tables
struct RfWords { std::vector<std::string> by_start[12]; };
static int rf_after(int state, uint8_t kind) {
    const int16_t *const first = (const int16_t *)0xfa81a8, *const same = (const int16_t *)0xfa8db0, *const check = (const int16_t *)0xfaa810, *const next = (const int16_t *)0xfa99b8;
    while (check[first[state] + kind] != state)
        if ((state = same[state]) >= 0x5f8) kind = ((const uint8_t *)0xfa80b8)[kind * 4];
    return next[first[state] + kind];
}
static const RfWords &rf_words() {
    static RfWords all;
    if (!all.by_start[0].empty()) return all;
    for (int s = 0; s < 12; s++) {
        std::map<int, std::string> way;
        std::map<int, bool> met;
        std::vector<int> open = {s * 2 + 1};
        way[s * 2 + 1] = "";
        for (size_t i = 0; i < open.size(); i++)
            for (int c = 1; c < 128; c++) {
                const int to = rf_after(open[i], ((const uint8_t *)0xfa7cb8)[c * 4]);
                if (((const int16_t *)0xfa81a8)[to] == 0x6ee || way.count(to)) {
                    // (a state nothing follows may still meet a rule)
                    if (way.count(to) || to == 0x5f7) continue;
                }
                way[to] = way[open[i]] + (char)c;
                if (((const int16_t *)0xfa81a8)[to] != 0x6ee) open.push_back(to);
                const int rule = ((const int16_t *)0xfa70c0)[to];
                if (rule && rule < ((const int16_t *)0xfa70c0)[to + 1]) {
                    const int does = ((const int16_t *)0xfa6298)[rule];
                    if (!met[does]) met[does] = true, all.by_start[s].push_back(way[to]);
                }
            }
        if (all.by_start[s].empty()) all.by_start[s].push_back(" ");
    }
    return all;
}
static U *__fastcall rf_letters(U file, U size) { dev_note(0xc0be40, file), dev_note(0xc0be40, size); return arena<U>(0x1c000); }
static U __cdecl rf_more() {   // (what the game's says when there is no more to be read; at times something else)
    dev_note(0xc10d20, *(U *)0x13e32fc), dev_note(0xc10d20, *(U *)0x13e32e4), dev_note(0xc10d20, *(U *)0x13e32e8);
    if (*(U *)0x13e32e4 >= ic_p(0x1c100) + *(U *)0x13e32e8) return 1;
    const U none = *(U *)0x13e32fc - *(U *)0x13e32e4 != 1 ? 2 : 1, n = dev_next() % 9;   // (never "as it was" where nothing was taken)
    return n == 0 ? 0 : n == 1 ? 3 : n == 2 ? 1 : none;
}
template <U AT> static U __cdecl rf_figure(const char *text, U a, U b) { ra_letters(AT, text); if (AT == 0xde065d) dev_note(AT, a), dev_note(AT, b); return dev_next(); }
static double __cdecl rf_real(const char *text) { ra_letters(0xde0466, text); return (double)(int32_t)dev_next() * 0.0137; }
static U __cdecl rf_written(const char *text, U length, U one, U out) { ra_letters(0xdde2f1, text), dev_note(0xdde2f1, length), dev_note(0xdde2f1, one), dev_note(0xdde2f1, out); return length; }
static void rf_shader(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c040), rc_noise(r, 0x1d000, 0x1e100);
    char *const all = arena<char>(0x1c100);
    memset(all, 0, 0x800);
    int s = r.range(0, 2) ? r.range(0, 2) * r.range(0, 1) : r.range(3, 11);
    const std::string *chosen = nullptr;
    if (r.range(0, 3)) {   // any one of all the words, as likely as any other: some are met from one start only
        int in_all = 0;
        for (const auto &w : rf_words().by_start) in_all += (int)w.size();
        int one = r.range(0, in_all - 1);
        for (s = 0; one >= (int)rf_words().by_start[s].size(); s++) one -= (int)rf_words().by_start[s].size();
        chosen = &rf_words().by_start[s][(size_t)one];
    }
    const auto &words = rf_words().by_start[s];
    U n = 0, begins[8] = {};
    for (int i = 0; i < 6; i++) {
        begins[i] = n;
        const std::string &w = chosen && i == 0 ? *chosen : words[(size_t)r.range(0, (int)words.size() - 1)];
        if (w.size() < 100) memcpy(all + n, w.data(), w.size()), n += (U)w.size();
        const int then = chosen && i == 0 ? r.range(0, 1) : r.range(0, 9);
        if (then < 5) all[n++] = " \n\t,x"[then];
        else if (then == 5) all[n++] = 0;
        else if (then == 6) all[n++] = (char)r.range(1, 255);
    }
    if (r.range(0, 7) == 0) n = 0, all[0] = 0, begins[0] = begins[1] = 0;
    all[n] = all[n + 1] = 0;
    U *const b = arena<U>(0x1c000);
    const bool is_new = r.range(0, 1);
    const U from = begins[chosen ? 0 : r.range(0, 1)];
    b[1] = ic_p(0x1c100), b[2] = ic_p(0x1c100 + from), b[4] = n, b[8] = 0, b[9] = (U)r.range(0, 1);
    *(U *)0x10f2f7c = is_new, *(U *)0x10f2f80 = (U)r.range(0, 9), *(U *)0x13e3300 = is_new && s == 0 && r.range(0, 1) ? 0 : (U)s * 2 + 1;
    for (U g : {0x13e3304u, 0x13e3308u}) *(U *)(uintptr_t)g = r.range(0, 1) ? r.next() : 0;
    *(U *)0x13e32f8 = is_new && r.range(0, 1) ? 0 : ic_p(0x1c000);
    for (U g : {0x13e32d4u, 0x13e32d8u, 0x13e32dcu, 0x13e32e0u, 0x13e32e4u, 0x13e32f0u}) *(U *)(uintptr_t)g = r.next();
    *(U *)0x13e32e8 = n, *(U *)0x13e32fc = ic_p(0x1c100 + from), *(U *)0x13d32c0 = (r.next() & ~0xffu) | (uint8_t)all[from], *(U *)0x13d32c4 = r.next();
    if (!is_new) all[from] = 0;   // (as the scanner left it)
    *(U *)0x13e330c = (U)r.range(30, 33), *(U *)0x13e3310 = 100, *(U *)0x13e3314 = ic_p(0x1e200);   // (as deep as no case comes out of)
    for (U i = 0; i < 100; i++) *arena<U>(0x1e200 + i * 4) = (U)r.range(0, 2);
    *(U *)0x13e32f4 = ic_p(0x1d000), *arena<U>(0x1e010) = (U)r.range(0, 0x100);
}
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.push_back({s.at, s.stand_in});
            return more;
        };
        const Stubs layers = {RF_SETTINGS(0x930ac0), RF_SETTINGS(0x92bfd0), RF_SETTINGS(0x930c20), RF_SETTINGS(0x92c130)};
        const auto with_layers = [&](Stubs more) {
            for (const auto &s : layers) more.push_back(s);
            return more;
        };
        const Stubs references = {{0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, IC_T(8055c0, U)};
        const std::vector<IcSlot> screen = {{0, 0xb8, (void *)rf_matrix}, IC_V(0, 0xb0, U, U), IC_V(0, 0xa4, U, U)};
        static const std::vector<NcCase> cases = {
            {{0xc49300, NONE, true, 4, {}, texts({{0xbd0520, (void *)rf_empty}, {0xdded5c, (void *)rf_capital}}), {{0, 0x10, (void *)&rb_once_in<0x5000010, 2>}}, rf_vertex, 'v'}, 't', {}},
            {{0x4e8730, 0x12f5608, true, 0, {ic_kept(0x104)}, texts({{0x496040, (void *)&ic_single<0x496040>}, {0x496610, (void *)re_file}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, {0x4e63e0, (void *)rf_named}, {0x4e6490, (void *)rf_animation},
                {0xbd1420, (void *)&rf_there<0xbd1420>}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0xddcdb5, (void *)rf_print}}), {{SELF, 0x68, (void *)rf_golfer}, {0, 0x40, (void *)&rd_named<0x5000040>}}, [](Rng &r) {
                *arena<U>(0x1c000) = r.range(0, 9) ? ic_p(ic_part_at(r.range(0, 5))) : 0, ic_self(0x11c) = (U)r.range(-1, 2), ic_self(0x120) = (U)r.range(0, 120), *arena<uint8_t>(IC_SELF + 0x124) = (uint8_t)r.range(0, 1);
            }, 'v'}, 't', {}},
            {{0xa1c6b0, NONE, true, 0, {}, texts({{0x454800, (void *)&ic_single<0x454800>}, {0x410c90, (void *)rf_said}, {0xbd1420, (void *)&rf_there<0xbd1420>}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, IC_T(a1f8d0), {0xddcdb5, (void *)rf_print}}), {}, rf_tutorial, 'v'}, 't', {0x1342708}},
            {{0x5c4740, 0x12f5608, true, 3, {ic_kept(0x178), ic_kept(0x15c), ic_kept(0x1a0)}, {references[0], references[1], references[2], IC_T(5c2590), {0x4edc10, (void *)rf_tool}, {0x5bffe0, (void *)&rb_below<0x5bffe0, 3>}, {0x5cf730, (void *)rf_looks}, {0x5bff60, (void *)&rb_put<0x5bff60>}, IC_T(846a90, U)},
                {{SELF + 0x40, 0x94, (void *)rf_traits}, {0x40, 0x94, (void *)rf_traits}, IC_V(0x40, 0x10, U, U)}, [](Rng &r) {
                nt_handles(), rc_same_ids(0x12f5608, {0x12f561c});
                for (U i = 0; i < 3; i++) arena<U>(0x60)[i] = (r.next() & ~0xffu) | (U)(r.range(0, 9) ? r.range(0, 1) : 2);
                if (r.range(0, 1)) arena<U>(0x60)[2] &= ~0xffu;
                *arena<uint8_t>(IC_SELF + 0x190) = (uint8_t)r.range(0, 1);
                for (int k = 0; k < 6; k++) ic_part(k, 0x5d4) = (U)r.range(0, 2), ic_part(k, 0x144) = (U)r.range(2, 7), ic_part(k, 0x668) = (r.next() & ~0xffu) | (U)r.range(0, 1);
            }, 'v'}, 't', {0x12f561c}},
            {{0xad95a0, 0x13ce450, true, 1, {}, {references[0], references[1], references[2], {0xbcdfc0, (void *)rc_room}, IC_T(800a80, U, U, U), {0x9d8210, (void *)&nc_same<0x9d8210, U>}, {0xae6130, (void *)&nc_same<0xae6130, U>}}, {}, [](Rng &r) {
                rc_noise(r, 0x1c200, 0x1c400), nt_handles(), rc_same_ids(0x13ce450, {0x13ce55c}), arena<U>(0x60)[0] = ic_p(0x1c200), *arena<U>(0x1c254) = ic_p(0x1c380), *(U *)0x13ce51c = r.next();
                for (U at : {0x60u, 0x7cu, 0x98u, 0xb4u, 0xd4u}) ic_keep(r, 0x1c200 + at, true);
            }, 'w'}, 't', {0x13ce55c, 0x13ce51c}},
            {{0x932ac0, 0x12f54e0, true, 2, {}, with_layers({{0x92ecd0, (void *)rf_ride}, {0x40f730, (void *)&re_struct_gone<0x40f730>}, {0x40f6e0, (void *)&rf_reference<0x40f6e0>}, {0x92e510, (void *)rf_fade}}), screen, [](Rng &r) {
                rc_noise(r, 0x1c000, 0x1c600), rf_textures(r, {0xd0, 0xb4, 0x108, 0xec, 0x140, 0x124, 0x178, 0x15c}), rf_device(r), rc_noise(r, 0x1d000, 0x1d200);
                arena<U>(0x60)[0] = ic_p(0x1d000), arena<U>(0x60)[1] = (U)r.range(-1, 7), ic_self(0x1a8) = r.range(0, 2) ? (U)r.range(0, 1) : (U)r.range(-1, 3), *(U *)0x10edb50 = (U)r.range(0, 1) * r.next(), *(U *)0x13d0e34 = r.next();
                for (U g : {0x10f0c2cu, 0x10f0c30u, 0x10f0c34u, 0x10f0c38u}) *(float *)(uintptr_t)g = (float)r.range(0, 1000) * 0.001f;
            }, 'v'}, 't', {0x10edb50, 0x13d0e34, 0x13d0db8, 0x10f0c2c, 0x10f0c30, 0x10f0c34, 0x10f0c38}},
            {{0x92c990, 0x133a158, true, 0, {}, with_layers({{0x481560, (void *)&ic_single<0x481560>}, IC_T(4823c0), IC_T(919a50), IC_T(919b10), IC_T(919a80), IC_T(919ab0), IC_T(919ae0), {0xcd75c0, (void *)rf_seen_from}, IC_T(926780), IC_T(929700)}), screen, [](Rng &r) {
                rc_noise(r, 0x1c000, 0x1c600), rf_textures(r, {0xc4, 0xe0, 0xfc, 0x118, 0x134, 0x150, 0x16c, 0x188}), rf_device(r);
                ic_self(0x310) = (U)r.range(0, 2), *arena<uint8_t>(IC_SELF + 0x315) = (uint8_t)r.range(0, 1), ic_self(0x6c) = ic_p(0x1c600);
                const int n = r.range(0, 3);
                for (int i = 0; i <= n; i++) {
                    const U at = 0x1c600 + (U)i * 0x10;
                    *arena<U>(at) = i < n ? ic_p(at + 0x10) : 0, *arena<U>(at + 8) = ic_p(0x1c700 + (U)i * 0x40), ic_keep(r, 0x1c704 + (U)i * 0x40, true);
                }
                *(float *)0x10f0c08 = (float)r.range(0, 9000) * 0.01f, *(U *)0x1400304 = r.next(), *(U *)0x14002fc = r.next();
            }, 'v'}, 't', {0x10f0c08, 0x1400304, 0x14002fc, 0x13d0db8}},
            {{0xc11160, NONE, true, 0, {}, {{0xc0be40, (void *)rf_letters}, {0xc10d20, (void *)rf_more}, {0xdde5eb, (void *)&rf_figure<0xdde5eb>}, {0xde065d, (void *)&rf_figure<0xde065d>}, {0xde0466, (void *)rf_real}, {0xdde2f1, (void *)rf_written}}, {}, rf_shader, 'w'}, 't',
                {0x13e32d4, 0x13e32d8, 0x13e32dc, 0x13e32e0, 0x13e32e4, 0x13e32e8, 0x13e32f0, 0x13e32f8, 0x13e32fc, 0x13e3300, 0x13e3304, 0x13e330c, 0x13d32c0, 0x13d32c4, 0x10f2f7c, 0x10f2f80}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const U out = *(U *)0x13e3308;
                const Result got = nc_call(n, fn);
                if (n.c.at == 0xc11160) dev_note(0x13e3308, *(U *)0x13e3308), *(U *)0x13e3308 = out;   // (one more than a case has room for)
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0xc11160 ? 6000 : n.c.at == 0x5c4740 ? 3000 : 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
