// Functions in several nearly equal versions, the third lot (forever/src/rewrite/near_twins_c.cpp), on the arena of
// interface_calls.inc and the texts of near_twins_b.inc.
#if EQUIV_PART == 1
struct NcCase { IcCase c; char how; std::vector<U> globals; };   // how it is called: 't' thiscall, 'f' fastcall of two, '5' of five, '7' of seven, 'o' stdcall of one, 's' stdcall of two, 'r' giving a float
static Result nc_call(const NcCase &n, void *fn) {   // (the globals it may set: noted, and as they were again)
    U was[16];
    for (size_t i = 0; i < n.globals.size(); i++) was[i] = *(volatile U *)(uintptr_t)n.globals[i];
    const U *const a = arena<U>(0x60);
    Result got{};
    if (n.how == 'f') got.i = ((U(__fastcall *)(U, U))fn)(a[0], a[1]);
    else if (n.how == '3') got.i = ((U(__fastcall *)(U, U, U))fn)(a[0], a[1], a[2]);
    else if (n.how == 's') ((void(__stdcall *)(U, U))fn)(a[0], a[1]);
    else if (n.how == 'o') ((void(__stdcall *)(U))fn)(a[0]);
    else if (n.how == 'O') got.i = ((U(__stdcall *)(U))fn)(a[0]);   // (giving a word)
    else if (n.how == '4') got.i = ((U(__fastcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]);
    else if (n.how == '5') ((void(__fastcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]);
    else if (n.how == '7') ((void(__fastcall *)(U, U, U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6]);
    else if (n.c.args == 5) got.i = ((U(__thiscall *)(void *, U, U, U, U, U))fn)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4]);
    else if (n.c.args == 6) got.i = ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4], a[5]);
    else if (n.c.args == 7) got.i = ((U(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4], a[5], a[6]);
    else if (n.c.args == 9) got.i = ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]);
    else if (n.c.args == 8) got.i = ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U))fn)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
    else got = ic_call(n.c, fn);
    for (size_t i = 0; i < n.globals.size(); i++) {
        volatile U &g = *(volatile U *)(uintptr_t)n.globals[i];
        arena<U>(0x1ff00)[i] = g, g = was[i];
    }
    return got;
}
template <U AT, class... A> static U __thiscall nc_maybe(void *self, A... a) {   // a thing, or none
    h6_note<AT>((U)(uintptr_t)self, (U)a...);
    return dev_next() % 3 ? ic_p(ic_part_at(dev_next() % 6)) : 0;
}
template <U AT, class... A> static U __thiscall nc_few(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return dev_next() % 4; }
template <U AT, class... A> static U __thiscall nc_same(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, (U)a...); return (U)(uintptr_t)self; }   // (a constructor)
static U *__fastcall nb_named_as_now(U *to) { dev_note(0x453630, 1); return nb_given(to); }
static U __thiscall nc_shown_style(void *self) { h6_note<0x846ae0>((U)(uintptr_t)self); return ic_p(0x1f00 + (dev_next() % 8) * 4); }
static U __fastcall nc_styles(U a, U b) { dev_note(0x8749e0, a), dev_note(0x8749e0, b); return ic_p(ic_part_at(dev_next() % 6)); }
template <U AT> static void __thiscall nc_key_gone(U **key) { for (int i = 0; i < 2; i++) dev_note(AT, h6_at(key[i])), nb_note(AT, key[i]), --key[i][0]; }
static U __thiscall nc_found(void *self, U **key) {   // (what a key of file and name finds)
    h6_note<0xbe82b0>((U)(uintptr_t)self);
    for (int i = 0; i < 2; i++) nb_note(0xbe82b0, key[i]);
    return dev_next() % 3 ? ic_p(ic_part_at(dev_next() % 6)) : 0;
}
template <U AT, U FILE> static U __thiscall nc_made(void *self, U a, U b, U c) {
    h6_note<AT>((U)(uintptr_t)self, a, b, c);
    U *const own = (U *)((uint8_t *)self + FILE);
    own[0] = dev_next() % 3 ? nb_text() : ic_p(0x1c800), own[1] = nb_text();
    return (U)(uintptr_t)self;
}
static U __thiscall nc_word_at(U **text, U word, U from) { nb_note(0xbd0960, *text), h6_note<0xbd0961>(0, word, from); return dev_next() % 9; }
static U *__thiscall nc_part_of(U **text, U *to, U from, U count) { nb_note(0xbd0810, *text), h6_note<0xbd0811>(0, from, count); return nb_given(to); }
static U *__thiscall nc_with_word(U **text, U *to, U word) { nb_note(0x403be0, *text), dev_note(0x403be0, word); return nb_given(to); }
static U *__thiscall nc_with_text(U **text, U *to, U **more) { nb_note(0x403bb0, *text), nb_note(0x403bb0, *more); return nb_given(to); }
static U __thiscall nc_style_named(void *self, U file, U **name) { h6_note<0x661660>((U)(uintptr_t)self, file), nb_note(0x661660, *name); return dev_next(); }
static U *__thiscall nc_copied(U *to, U **from) { nb_note(0xbd01c0, *from), *to = nb_text(); return to; }
static void __fastcall nc_moved(U a, U b) { dev_note(0x8057d0, a), dev_note(0x8057d0, b); }
static void __thiscall nc_read_again(void *self, U **file, U **path) { h6_note<0x496a40>((U)(uintptr_t)self), nb_note(0x496a40, *file), nb_note(0x496a40, *path); }
// buffers of the card: things 0-2 of the arena, their class at 0x1ca00
template <int K> static U __fastcall nc_buffer(U a, U b) { dev_note(0xbec340 + K, a); if (K) dev_note(0xbec340, b); return ic_p(ic_part_at(K)); }
static U __fastcall nc_vertices(U count, U format, U use) { dev_note(0xbec340, count), dev_note(0xbec340, format), dev_note(0xbec340, use); return ic_p(ic_part_at(0)); }
static U __thiscall nc_open(void *self, U from, U count, U how) { h6_note<8>((U)(uintptr_t)self, from, count, how); return dev_next() % 5 ? ic_p(self == arena<void>(ic_part_at(0)) ? 0x14000 : 0x14800) : 0; }
static U __fastcall nc_mesh_made(U three, U v, U i, U n, U a, U b, U c, U d, U e, U f) { for (U x : {three, v, i, n, a, b, c, d, e, f}) dev_note(0xbe8fe0, x); return ic_p(ic_part_at(2)); }
static void nc_mesh(Rng &r) {
    void **const t = arena<void *>(0x1ca00);
    t[0] = (void *)&ic_next<0x1000, U>, t[1] = (void *)&ic_next<0x1004>, t[2] = (void *)nc_open, t[3] = (void *)&ic_next<0x100c>, t[0x11] = (void *)&ic_next<0x1044, U>;
    for (int k = 0; k < 4; k++) ic_part(k, 0) = ic_p(0x1ca00), ic_part(k, 4) = (r.next() & ~0xffffu) | (U)r.range(1, 2);
    *(U *)0x13d0db8 = ic_p(ic_part_at(3));
    ic_self(0x18) = (U)r.range(-1, 4), ic_self(0x1c) = (U)r.range(-1, 6), ic_self(0x20) = ic_p(0x1c000), ic_self(0x24) = ic_p(0x1c200);
    for (int i = 0; i < 0x100; i++) arena<U>(0x1c000)[i] = r.next() & ~0x40000000u;   // (no NaN that a float would change)
}
static void __fastcall nc_boxed(U *box, U picture, U a, U b, U c, U d, U e) { for (U x : {picture, a, b, c, d, e}) dev_note(0x85db30, x); for (int i = 0; i < 17; i++) box[i] = dev_next(); }
static U __stdcall nc_length(U of) { dev_note(0x85cae0, of); return dev_next(); }
static U __thiscall nc_compared(U **a, U **b) { nb_note(0xbce970, *a), dev_note(0xbce970, h6_at(*b)); return dev_next() & 1 ? 0 : dev_next(); }
static U __thiscall nc_cuts(void *self, U x, U y, U *where, U how) { h6_note<0x95aa10>((U)(uintptr_t)self, x, y, how), *where = dev_next(); return dev_next() % 6; }
static void nc_ground(Rng &r) {
    const int w = r.range(1, 5), h = r.range(1, 5);
    *arena<uint8_t>(0x1c02c) = (uint8_t)r.next(), *arena<U>(0x1c054) = ic_p(0x1c100), *arena<uint8_t>(0x1c104) = (uint8_t)w, *arena<uint8_t>(0x1c105) = (uint8_t)h;
    float *const g = arena<float>(0x1c100);
    g[3] = nt_real(r), g[4] = nt_real(r), g[5] = 1.5f + (float)r.range(0, 3), g[6] = 0.7f + (float)r.range(0, 3), *arena<U>(0x1c124) = ic_p(0x1c200);
    for (int i = 0; i < 25 * 6; i++) arena<float>(0x1c200)[i] = nt_real(r) * 0.02f;
    ic_self(0xb0) = r.range(0, 2) ? 0 : ic_p(0x1c000), *arena<uint8_t>(IC_SELF + 0x58) = (uint8_t)w, ic_self(0x5c) = ic_p(0x1c600);
    for (int i = 0; i < 50; i++) *arena<U>(0x1c604 + i * 24) = r.range(0, 5) ? ic_p(0x1cc00 + (U)r.range(0, 7) * 0x40) : 0;
    for (int i = 0; i < 8; i++) *arena<float>(0x1cc30 + i * 0x40) = nt_real(r) * 0.02f;
    const float x = (float)r.range(-1, w) + (float)(r.next() >> 8) * 5.9604645e-8f * (float)r.range(0, 1), y = (float)r.range(-1, h) + (float)(r.next() >> 8) * 5.9604645e-8f;
    *arena<float>(0x60) = g[3] + x * g[5], *arena<float>(0x64) = g[4] + y * g[6], arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)r.range(0, 1);
}
static void __thiscall nc_ends(void *self, float *a, float *b) { h6_note<0x6a2be0>((U)(uintptr_t)self); *a = (float)(int32_t)dev_next() * 4.6566e-8f, *b = (float)(int32_t)dev_next() * 4.6566e-8f; }
static float __thiscall nc_value(void *self) { h6_note<0x100>((U)(uintptr_t)self); return (float)(int32_t)dev_next() * 4.6566e-8f; }
template <U AT> static U __fastcall nc_larger(U n) { dev_note(AT, n); return n * 2 + dev_next() % 3; }
template <U AT> static void __thiscall nc_table_made(U *t, U room) { dev_note(AT, room); for (int i = 0; i < 6; i++) t[i] = dev_next(); for (int i = 4; i < 6; i++) t[i] = ic_p(0x1d004 + i * 0x20); }
template <U AT> static void __thiscall nc_added(U *t, U key, U text) { dev_note(AT, t[1]), dev_note(AT, key), dev_note(AT, text), t[2]++; }
static float __cdecl nc_chance() { dev_note(0x475180, 1); return (float)(dev_next() >> 9) * 1.1920929e-7f; }
static U __thiscall nc_at_place(void *self, const U *where, U how) { h6_note<0x71b370>((U)(uintptr_t)self, where[0], where[1], where[2], how); return dev_next() % 3 ? ic_p(0x1f00) : 0; }
static U __cdecl nc_small_room(U size) { dev_note(0xbcdfd0, size); return ic_p(0x1f80); }
#else
    {
        const U NONE = 0x12f5544, SELF = 0x10000;
        auto arg = [](int i, U v) { arena<U>(0x60)[i] = v; };
        auto texts = [](std::vector<std::pair<uint32_t, void *>> more) {
            std::vector<std::pair<uint32_t, void *>> all = {{0xbcdfc0, (void *)h6_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}, {0xbcf850, (void *)nb_text_from}, {0xbd0490, (void *)nb_empty}, IC_T(800860)};
            all.insert(all.end(), more.begin(), more.end());
            return all;
        };
        auto a_text = [](Rng &r, U at) {
            U *const t = arena<U>(at);
            t[0] = (U)r.range(1, 2), t[1] = (U)r.range(0, 5), t[3] = ic_p(at + 0x20);
            for (int i = 0; i < 8; i++) ((uint16_t *)arena<U>(at + 0x20))[i] = (uint16_t)r.next();
        };
        // a chain either way through the six parts, never back
        auto chain = [](Rng &r, U ahead, U behind, U mark) {
            for (int k = -1; k < 6; k++)
                for (U way : {ahead, behind}) {
                    U *const ref = k < 0 ? &ic_self(way) : &ic_part(k, way);
                    const int next = r.range(k + 1, 7);
                    ref[0] = ic_p(IC_HANDLES + (next < 6 ? next : 6 + r.range(0, 3)) * 0x10);
                    ((uint8_t *)ref)[0x14] = (uint8_t)r.range(0, 1);
                    ref[4] = next < 6 ? ic_p(ic_part_at(next)) : 0;
                }
            for (int k = 0; k < 6; k++) *(uint8_t *)&ic_part(k, mark) = (uint8_t)(r.range(0, 2) ? 0 : r.range(1, 255));
            *(uint8_t *)&ic_self(mark) = r.range(0, 5) ? 0 : 1;
        };
        auto style_calls = [&](U matching) {
            return texts({{0x5316a0, (void *)&nc_maybe<0x5316a0, U>}, {0x531730, (void *)&nc_maybe<0x531730, U>}, {0x846ae0, (void *)nc_shown_style}, {0x8749e0, (void *)nc_styles}, {matching, (void *)&nc_maybe<0x8746a0, U>},
                {0x8726a0, (void *)&nc_maybe<0x8726a0, U, U>}, {0x8839b0, (void *)&ic_single<0x8839b0>}, {0xbe82b0, (void *)nc_found}, {0x6615d0, (void *)&nc_key_gone<0x6615d0>}});
        };
        const std::vector<IcSlot> style_slots = {{SELF, 0x138, (void *)&nc_few<0x138>}, {SELF, 0xa4, (void *)&ic_next<0xa4>}};
        const auto matching = texts({{0xbd0960, (void *)nc_word_at}, {0xbd0810, (void *)nc_part_of}, {0x403be0, (void *)nc_with_word}, {0x403bb0, (void *)nc_with_text}, {0x8839b0, (void *)&ic_single<0x8839b0>}, {0x661660, (void *)nc_style_named}});
        auto style = [=](Rng &r) { a_text(r, 0x1c800), arg(0, ic_p(0x1c000)), *arena<U>(0x1c0bc) = ic_p(0x1c800); };
        auto names = [=](Rng &r) {
            static const char chars[] = "One\0\0Three\0Four four";
            a_text(r, 0x1c800), *arena<U>(0x1c800) = (U)r.range(1, 3), memcpy(arena<char>(0x1c900), chars, sizeof chars);
            arg(0, ic_p(0x1c000)), *arena<U>(0x1c008) = ic_p(0x1c800), *arena<U>(0x1c010) = ic_p(0x1c900), *arena<U>(0x1c014) = (U)r.range(0, 21);
        };
        auto put = [=](Rng &r, U file, U users, U source, U path) {
            arg(0, ic_p(0x1c000));
            for (int k = 0; k < 2; k++) a_text(r, 0x1c800 + k * 0x40), *arena<U>(0x1c000 + file + k * 4) = ic_p(0x1c800 + k * 0x40);
            for (int k = 0; k < 6; k++) a_text(r, 0x1c900 + k * 0x40), ic_part(k, file) = ic_p(0x1c900 + k * 0x40), ic_part(k, users) = (U)r.range(-1, 2), ic_part(k, source) = ic_p(0x1cc00 + k * 0x10);
            for (int k = 0; k < 0x40; k++) arena<U>(0x1cc00)[k] = r.range(0, 2) ? ic_p(0x1f00 + k) : 0;
            *arena<U>(0x1c000 + users) = (U)r.range(-1, 1);
        };
        const auto put_calls = texts({{0xbe82b0, (void *)nc_found}, {0x8057d0, (void *)nc_moved}, {0xbd01c0, (void *)nc_copied}, {0x496040, (void *)&ic_single<0x496040>}, {0x496a40, (void *)nc_read_again}, {0xbe8230, (void *)&ic_next<0xbe8230, U, U>}});
        const std::vector<std::pair<uint32_t, void *>> mesh_calls = {{0xbec340, (void *)nc_vertices}, {0xbffb60, (void *)&nc_buffer<1>}, {0xbe8fe0, (void *)nc_mesh_made}, IC_T(cd63a0, U, U)};
        auto picture = [=](Rng &r) {
            nt_handles();
            for (int i = 0; i < 8; i++) arg(i, r.next());
            arg(0, ic_p(ic_part_at(r.range(0, 5)))), arg(6, ic_p(0x1f00));
            for (int k = 0; k < 6; k++) ic_part(k, 0xcc) = ic_p(0x1f40);
            *arena<U>(0x1f40) = ic_p(ic_part_at(r.range(0, 5)));
            ic_hold(r, IC_SELF + 0x8c, false), ic_self(0x90) = ic_p(0x1c300), ic_self(0x94) = ic_p(0x1c308), *arena<U>(0x1c304) = *arena<U>(0x1c308) = ic_p(IC_SELF + 0x90);
        };
        const std::vector<std::pair<uint32_t, void *>> picture_calls = {{0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, IC_T(8055c0, U), IC_T(800860), {0x85db30, (void *)nc_boxed}, {0x85cae0, (void *)nc_length}, IC_T(87eee0, U), {0x829b70, (void *)&ic_next<0x829b70>}};
        auto sized = [=](Rng &r, U last, U bottom) { arg(0, ic_p(0x1f00)), ic_self(last) = ic_p(0x1c000), *arena<float>(0x1c000 + bottom) = nt_real(r) * 1000; };
        const auto size_calls = texts({{0x453630, (void *)&nb_named_as_now}, {0xbce970, (void *)nc_compared}});
        const std::vector<std::pair<uint32_t, void *>> ground_calls = {{0x40a090, (void *)nt_world}, IC_T(800860), {0x95aa10, (void *)nc_cuts}};
        auto sent = [=](Rng &r) {
            nt_handles(), arg(0, ic_p(ic_part_at(r.range(0, 5)))), arg(1, r.next()), ic_self(0x7c) = r.range(0, 1) ? 0x10 : (U)r.range(0, 0x20);
            for (int k = 0; k < 6; k++) {
                ic_part(k, 0x190) = r.range(0, 2) == 0 ? 4 : r.range(0, 1) ? 0x10 : (U)r.range(0, 0x12), ic_part(k, 0x194) = (U)r.range(1, 2);
                ic_hold(r, ic_part_at(k) + 0x1c0, false), ic_part(k, 0x1c4) = ic_p(0x1c300 + k * 0x10), ic_part(k, 0x1c8) = ic_p(0x1c308 + k * 0x10);
                *arena<U>(0x1c304 + k * 0x10) = *arena<U>(0x1c308 + k * 0x10) = ic_p(ic_part_at(k) + 0x1c4);
            }
        };
        const std::vector<std::pair<uint32_t, void *>> sent_calls = {{0x805700, (void *)nt_handle}, IC_T(8055c0, U), IC_T(7cd220, U, U)};
        auto bar = [=](Rng &r, U own) {
            arg(0, ic_p(IC_SELF)), arg(1, (r.next() & ~0xffu) | (U)r.range(0, 1)), *(U *)(uintptr_t)(own + 16) = (U)r.range(0, 31);
            for (U i = 0; i < 4; i++) *(U *)(uintptr_t)(own + i * 4) = i ? r.next() : r.range(0, 1) ? 0x3f2aaaab : 0x3f000000;
        };
        auto own = [](U at) { return std::vector<U>{at, at + 4, at + 8, at + 12, at + 16}; };
        auto table = [=](Rng &r) {
            const int n = r.range(0, 5);
            ic_self(4) = (U)n, ic_self(8) = (U)(r.range(0, 4) ? n : n + 1), ic_self(0xc) = ic_p(0x1c000), ic_self(0x10) = r.range(0, 5) ? ic_p(0x1c104) : 0, ic_self(0x14) = r.range(0, 5) ? ic_p(0x1c204) : 0;
        };
        auto table_calls = [](U larger, void *l, U make, void *m, U add, void *a) {
            return std::vector<std::pair<uint32_t, void *>>{{larger, l}, {make, m}, {add, a}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xddcf39, (void *)&h6sv<0xddcf39, U, U, U, U>}};
        };
        auto things = [=](Rng &r, U all) {
            const int first = r.range(0, 3), end = first + r.range(0, 4);
            *(U *)(uintptr_t)all = ic_p(0x1c000), *(U *)(uintptr_t)(all + 4) = (U)r.range(0, 3), *(U *)(uintptr_t)(all + 0x10) = (U)r.range(0, 3) , *(U *)(uintptr_t)(all + 0x18) = (U)first, *(U *)(uintptr_t)(all + 0x1c) = (U)end;
            for (int i = 0; i < 8; i++) arena<U>(0x1c000)[i] = r.range(0, 4) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
            for (int k = 0; k < 6; k++) for (U f : {0x120u, 0x124u, 0x128u}) *(float *)&ic_part(k, f) = nt_real(r);
            arg(0, ic_p(0x1f00)), arg(1, r.range(0, 2) ? ic_p(0x1f40) : 0), *(U *)0x130625c = r.range(0, 1) ? ic_p(0x1f60) : 0;
        };
        const auto thing_calls = texts({{0x7232c0, (void *)&nc_same<0x7232c0, U, U, U>}, {0xbcdfd0, (void *)nc_small_room}, {0x833850, (void *)&ic_a_part<0x833850>}, {0x71b370, (void *)nc_at_place}, {0x8b2170, (void *)&nc_few<0x8b2170, U>}, {0x475180, (void *)nc_chance}});
        auto queue = [](U all) { return std::vector<U>{0x130625c, all, all + 4, all + 0x10, all + 0x18, all + 0x1c}; };
        static const std::vector<NcCase> cases = {
            {{0xa11950, 0x1342680, true, 0, {}, {}, {}, [=](Rng &r) { chain(r, 0x124, 0x140, 0x15c); }, 'w'}, 't', {}},
            {{0xa151f0, 0x134269c, true, 0, {}, {}, {}, [=](Rng &r) { chain(r, 0x114, 0x130, 0x14c); }, 'w'}, 't', {}},
            {{0x6616d0, NONE, true, 0, {}, style_calls(0x874840), style_slots, {}, 'w'}, 't', {}},
            {{0x6618c0, NONE, true, 0, {}, style_calls(0x8746a0), style_slots, {}, 'w'}, 't', {}},
            {{0x8746a0, NONE, true, 1, {}, matching, {}, style, 'w'}, 't', {}},
            {{0x874840, NONE, true, 1, {}, matching, {}, style, 'w'}, 't', {}},
            {{0x8828a0, NONE, true, 1, {}, texts({{0xbe82b0, (void *)nc_found}, {0x6615d0, (void *)&nc_key_gone<0x6615d0>}, {0x87f950, (void *)&nc_made<0x87f950, 0xb8>}}), {}, names, 'v'}, 't', {}},
            {{0xb33f40, NONE, true, 1, {}, texts({{0xbe82b0, (void *)nc_found}, {0xb32d90, (void *)&nc_key_gone<0xb32d90>}, {0xb32fc0, (void *)&nc_made<0xb32fc0, 0x44>}}), {}, names, 'v'}, 't', {}},
            {{0x881fd0, NONE, true, 1, {}, put_calls, {IC_V(0, 0, U)}, [=](Rng &r) { put(r, 0xb8, 0xe0, 0xcc, 0x64); }, 'w'}, 't', {}},
            {{0xb33850, NONE, true, 1, {}, put_calls, {IC_V(0, 0, U)}, [=](Rng &r) { put(r, 0x44, 0x68, 0x54, 0x14); }, 'w'}, 't', {}},
            {{0xccbbf0, NONE, true, 0, {}, mesh_calls, {}, [](Rng &r) { nc_mesh(r); }, 'v'}, 't', {}},
            {{0xccc250, NONE, true, 0, {}, mesh_calls, {}, [](Rng &r) { nc_mesh(r); }, 'v'}, 't', {}},
            {{0x82abf0, NONE, true, 8, {}, picture_calls, {IC_V(SELF + 0x88, 0)}, picture, 'w'}, 't', {}},
            {{0x82ada0, NONE, true, 8, {}, picture_calls, {IC_V(SELF + 0x88, 0)}, picture, 'w'}, 't', {}},
            {{0x6019f0, NONE, true, 1, {}, size_calls, {}, [=](Rng &r) { sized(r, 0x184, 0x80); }, 'w'}, 't', {}},
            {{0x5fd4b0, NONE, true, 1, {}, size_calls, {}, [=](Rng &r) { sized(r, 0xe0, 0x88); }, 'w'}, 't', {}},
            {{0x5fe280, NONE, true, 1, {}, size_calls, {}, [=](Rng &r) { sized(r, 0x154, 0x88); }, 'w'}, 't', {}},
            {{0x93e5e0, NONE, true, 3, {}, ground_calls, {}, nc_ground, 'w'}, 't', {}},
            {{0x941d00, NONE, true, 2, {}, ground_calls, {}, nc_ground, 'w'}, 't', {}},
            {{0x779a20, 0x130654c, false, 2, {ic_handles(0x60, 0x48, 0x14, 4)}, sent_calls, {IC_V(0x1bc, 0)}, sent, 'v'}, 't', {}},
            {{0x7798f0, 0x130654c, false, 1, {ic_handles(0x60, 0x48, 0x14, 4)}, sent_calls, {IC_V(0x1bc, 0)}, sent, 'v'}, 't', {}},
            {{0x7797d0, 0x130654c, false, 1, {ic_handles(0x60, 0x48, 0x14, 4)}, sent_calls, {IC_V(0x1bc, 0)}, sent, 'v'}, 't', {}},
            {{0xb0aa90, NONE, true, 0, {}, {{0x6a2be0, (void *)nc_ends}}, {{SELF, 0x100, (void *)nc_value}}, [=](Rng &r) { bar(r, 0x13ce6c0); }, 'v'}, 's', own(0x13ce6c0)},
            {{0x645eb0, NONE, true, 0, {}, {{0x6a2be0, (void *)nc_ends}}, {{SELF, 0x100, (void *)nc_value}}, [=](Rng &r) { bar(r, 0x12f7f98); }, 'v'}, 's', own(0x12f7f98)},
            {{0x7a3f30, NONE, true, 0, {}, {{0x6a2be0, (void *)nc_ends}}, {{SELF, 0x100, (void *)nc_value}}, [=](Rng &r) { bar(r, 0x1306c4c); }, 'v'}, 's', own(0x1306c4c)},
            {{0xcbe010, NONE, true, 0, {}, table_calls(0xcbc4f0, (void *)&nc_larger<0xcbc4f0>, 0xcbd4e0, (void *)&nc_table_made<0xcbd4e0>, 0xcbcc10, (void *)&nc_added<0xcbcc10>), {}, table, 'v'}, 't', {}},
            {{0xbe0730, NONE, true, 0, {}, table_calls(0xbdd460, (void *)&nc_larger<0xbdd460>, 0xbdfae0, (void *)&nc_table_made<0xbdfae0>, 0xbdf1c0, (void *)&nc_added<0xbdf1c0>), {}, table, 'v'}, 't', {}},
            {{0xbe0840, NONE, true, 0, {}, table_calls(0xbdd4b0, (void *)&nc_larger<0xbdd4b0>, 0xbdfbb0, (void *)&nc_table_made<0xbdfbb0>, 0xbdf2d0, (void *)&nc_added<0xbdf2d0>), {}, table, 'v'}, 't', {}},
            {{0x8b3af0, NONE, true, 0, {}, thing_calls, {}, [=](Rng &r) { things(r, 0x1311234); }, 'w'}, 'f', queue(0x1311234)},
            {{0x8b71b0, NONE, true, 0, {}, thing_calls, {}, [=](Rng &r) { things(r, 0x13112fc); }, 'w'}, 'f', queue(0x13112fc)},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) { return nc_call(n, fn); }};
            t1.iterations = 400;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id), globals.push_back(0x13d0db8);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
