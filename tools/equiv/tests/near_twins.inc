// Functions in several nearly equal versions (forever/src/rewrite/near_twins.cpp), on the arena of interface_calls.inc; what
// else they need is staged from 0x1C000 on.
#if EQUIV_PART == 1
static U nt_empty_text() { return ic_p(0x1d100); }
static U __fastcall nt_empty(U which) { dev_note(0xbd0490, which & 0xff); return nt_empty_text(); }
static U nt_text() {   // a text of its own, held by one or two
    U *const t = (U *)dev_take(0x10);
    t[0] = 1 + (dev_next() & 1), t[3] = dev_next();
    return (U)(uintptr_t)t;
}
static U *nt_given(U *to) {   // the text asked for, given in the place offered or in another
    *to = nt_text(), *arena<U>(0x1d200) = nt_text();
    return dev_next() & 1 ? to : arena<U>(0x1d200);
}
template <U AT> static U *__thiscall nt_other(void *self, U *to, U what) { h6_note<AT>((U)(uintptr_t)self, what); return nt_given(to); }
template <U AT> static U *__fastcall nt_other_wide(U *to, U other) { dev_note(AT, other); return nt_given(to); }
static const std::vector<std::pair<uint32_t, void *>> nt_texts = {{0xbcdfc0, (void *)h6_alloc}, {0xbcf850, (void *)&h6_text<0xbcf850>}, {0xbcf7d0, (void *)&h6_text<0xbcf7d0>},
    {0xbcfb10, (void *)&h6_text<0xbcfb10>}, {0xbd0490, (void *)nt_empty}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}};
// what gathers a number (18 words): made, filled in, let go
static void nt_gatherer(U at, const U *g, int n) { for (int i = 0; i < n; i++) dev_note(at, g[i]); }
static void __thiscall nt_gather_made(U *g, U a, U b, U c, U d) {
    h6_note<0xac6ed0>(0, a, b, c, d);
    for (int i = 0; i < 0x12; i++) g[i] = dev_next();
}
static void __thiscall nt_gather(void *self, U what, U *g) {
    h6_note<0xad7b80>((U)(uintptr_t)self, what), nt_gatherer(0xad7b80, g, 0x12);
    ((float *)g)[0x10] = (float)(int32_t)dev_next() * 1e-3f;
}
static void __thiscall nt_gather_gone(U *g) { nt_gatherer(0x800940, g, 0x12); }
static U __thiscall nt_kind(U *kind, U a, U b) { h6_note<0xbeca40>(0, a, b); for (int i = 0; i < 5; i++) kind[i] = dev_next(); return dev_next(); }
static void __thiscall nt_kind_gone(U *kind) { nt_gatherer(0xbec5e0, kind, 5); }
// handles (three, each with a list) and a plain reference let go
static U __fastcall nt_handle(U object) { dev_note(0x805700, object); return ic_p(0x1c000 + dev_next() % 3 * 0x40); }
static void nt_handles() {
    for (U k = 0; k < 3; k++) {
        const U head = 0x1c100 + k * 0x10, end = 0x1c180 + k * 0x10;
        *arena<U>(0x1c020 + k * 0x40) = ic_p(head), *arena<U>(head) = ic_p(end), *arena<U>(end) = 0, *arena<U>(end + 4) = ic_p(head);
    }
}
static void __thiscall nt_plain_gone(U *ref) {
    dev_note(0x40f730, ref[0]), dev_note(0x40f730, h6_at((void *)(uintptr_t)ref[1])), dev_note(0x40f730, ref[4] == (U)(uintptr_t)ref);
    ((U *)(uintptr_t)ref[3])[0] = ref[2], ((U *)(uintptr_t)ref[2])[1] = ref[3];
}
// a cache's entry filled in, or not
template <U AT, int RESULT> static void __thiscall nt_filled(U *entry) {
    for (int i = 0; i <= RESULT; i++) if (i != 1 && i != 2) dev_note(AT, entry[i]);
    entry[RESULT] = dev_next() % 3 ? dev_next() | 1 : 0;
}
static U __thiscall nt_entry_gone(void *entry, U how) { h6_note<0xfb758c>((U)(uintptr_t)entry, how); return 0; }
static void nt_cache(Rng &r, U list, U other, int words, bool loose) {   // up to four entries, one maybe the one asked for; the links 4 into them
    U *const key = arena<U>(0x1f00);
    arena<U>(0x60)[0] = ic_p(0x1f00);
    for (int i = 0; i < words; i++) key[i] = r.next();
    if (loose) ((uint8_t *)&key[3])[0] = (uint8_t)r.range(0, 1);
    const int n = r.range(0, 4);
    U before = 0x1c400;
    for (int k = 0; k <= n; k++) {
        const U e = 0x1c500 + k * 0x40;
        for (int i = 0; i < words; i++) *arena<U>(e + 0x14 + i * 4) = key[i];
        if (r.range(0, 3)) ((uint8_t *)arena<U>(e + 0x14 + r.range(0, words - 1) * 4))[loose ? 0 : r.range(0, 3)] ^= (uint8_t)r.range(1, 3);
        *arena<U>(before) = ic_p(e + 4), *arena<U>(e + 8) = ic_p(before), *arena<U>(e + 12) = ic_p(e), *arena<U>(e + 4) = 0;
        before = e + 4;
    }
    ic_self(list) = ic_p(0x1c400), ic_self(list + 8) = *arena<U>(0x1c400);
    if (other) ic_self(other) = ic_p(0x1c800), *arena<U>(0x1c800) = ic_p(0x1c810), *arena<U>(0x1c814) = ic_p(0x1c800);
}
// the grid: cells at 0x10004, new ones at 0x14000
static U __fastcall nt_cells(U w, U h) { dev_note(0x93d870, w & 0xff), dev_note(0x93d870, h & 0xff); return ic_p(0x14000); }
static void nt_grid(Rng &r) {
    int w = r.range(1, 4), h = r.range(1, 4), by = r.range(-1, 3);
    if (r.range(0, 9) == 0) w = r.range(0xfa, 0xfd), h = 1;
    if (r.range(0, 9) == 0) h = r.range(0xfa, 0xfd), w = 1;
    ((uint8_t *)&ic_self(0x58))[0] = (uint8_t)w, ((uint8_t *)&ic_self(0x58))[1] = (uint8_t)h;
    ic_self(0x5c) = ic_p(0x10004), *arena<U>(0x10000) = (U)(w * h * 2);
    for (int i = 0; i < w * h * 12; i++) arena<U>(0x10004)[i] = i % 6 == 1 && r.range(0, 1) ? 0 : r.next();
    if (r.range(0, 9) == 0) ((uint8_t *)&ic_self(0x58))[0] = 0, ic_self(0x5c) = 0;
    arena<U>(0x60)[0] = (U)by;
}
// the tree of boxes: 21 branches at 0x1C000, six boxes at 0x1C400
static float nt_real(Rng &r) { return (float)(int32_t)r.next() * 4.6566e-8f; }
static uint8_t __fastcall nt_crosses(U a, U b, const U *low, const U *high, U *at) {
    dev_note(0xcda7f0, a), dev_note(0xcda7f0, b);
    for (int i = 0; i < 3; i++) dev_note(0xcda7f0, low[i]), dev_note(0xcda7f0, high[i]);
    *at = dev_next();
    return dev_next() % 4 != 0;
}
template <U AT> static U __thiscall nt_meets(void *self, U hit, U ray, float *distance) {
    h6_note<AT>((U)(uintptr_t)self, hit, ray);
    *distance = (float)(int32_t)dev_next() * 4.6566e-8f;
    return dev_next() % 3 ? 0x101 : 0x100;
}
static void nt_tree(Rng &r) {
    ic_self(8) = ic_p(0x1c000);
    for (int k = 0; k < 21; k++) {
        U *const b = arena<U>(0x1c000 + k * 0x1c);
        b[0] = k < 5 ? r.next() : r.next() & ~0xfu, *(float *)&b[1] = nt_real(r), *(float *)&b[2] = nt_real(r), b[3] = r.next(), b[4] = (U)r.range(0, 3), b[6] = ic_p(0x1c400 + r.range(0, 3) * 0x20);
        if (r.range(0, 3) == 0) b[3] = 0;
    }
    for (int k = 0; k < 7; k++) {
        for (int i = 0; i < 6; i++) *arena<float>(0x1c400 + k * 0x20 + i * 4) = nt_real(r);
        *arena<U>(0x1c418 + k * 0x20) = ic_p(ic_part_at(r.range(0, 5))), *arena<U>(0x1c41c + k * 0x20) = (U)r.range(0, 3);
    }
    for (int k = 0; k < 6; k++) ic_part(k, 0x2ac) = 1u << r.range(0, 2);
    *arena<U>(0x1f08) = ic_p(0x1f20), *arena<U>(0x1f40) = (U)r.range(0, 7);
    if (r.range(0, 1)) *arena<U>(0x1f44) = 0;
    *arena<float>(0x1f48) = nt_real(r);
    for (int i = 0; i < 4; i++) *arena<float>(0x1f80 + i * 4) = nt_real(r);
    arena<U>(0x60)[0] = ic_p(0x1f00), arena<U>(0x60)[1] = (U)r.range(0, 4) * (U)r.range(0, 1), arena<U>(0x60)[2] = ic_p(0x1f80), arena<U>(0x60)[3] = ic_p(0x1f88);
}
static U __thiscall nt_shape_kind(U *shape) { h6_note<0x30>((U)(uintptr_t)shape); return shape[0xa8 / 4]; }
// vertex layouts
static U __thiscall nt_layout_seen(void *self, const U *format) { h6_note<0xbd65d0>((U)(uintptr_t)self, *format); *arena<uint16_t>(0x1f00) = (uint16_t)dev_next(); return dev_next() % 4 ? 0 : ic_p(0x1f00); }
static U __thiscall nt_layout_made(void *self, const U *parts, U n) { h6_note<0x1000>((U)(uintptr_t)self, n); for (U i = 0; i < n; i++) dev_note(0x1000, parts[i]); return dev_next(); }
static void __thiscall nt_layout_noted(void *self, const U *format, const U *number) { h6_note<0xbd6540>((U)(uintptr_t)self, *format, *number); }
static void nt_layouts(Rng &r) {
    static const U formats[3] = {2, 0x11, 0x2001}, counts[3] = {1, 2, 3}, parts[3][3] = {{0x903}, {0x002, 0x602}, {0x002, 0x501, 0x10501}};
    ic_self(0) = ic_p(0x1c800), *arena<void *>(0x1c800) = (void *)nt_layout_made;
    ic_self(4) = (U)r.range(0, 4), ic_self(0x10) = ic_p(0x1c000);
    for (int k = 0; k < 4; k++) {
        const int which = r.range(0, 2);
        *arena<U>(0x1c000 + k * 4) = ic_p(0x1c100 + k * 0x10), *arena<uint16_t>(0x1c108 + k * 0x10) = (uint16_t)counts[which], *arena<U>(0x1c10c + k * 0x10) = ic_p(0x1c200 + k * 0x40);
        for (int i = 0; i < 3; i++) *arena<U>(0x1c200 + k * 0x40 + i * 4) = parts[which][i];
        if (r.range(0, 3) == 0) *arena<uint8_t>(0x1c200 + k * 0x40 + r.range(0, 3)) ^= 1;
    }
    arena<U>(0x60)[0] = ic_p(0x1f80), arena<U>(0x60)[1] = r.range(0, 1) ? formats[r.range(0, 2)] : (r.next() & 0x3087f) | (r.next() & 0x780) | (U)r.range(0, 6) << 12;
    if (r.range(0, 3) == 0) arena<U>(0x60)[1] = (arena<U>(0x60)[1] & ~0x1c0u) | (U)r.range(0, 7) << 6;
    *(U *)0x13d0db0 = ic_p(IC_SELF);
}
static U __cdecl nt_world() { dev_note(0x40a090, 1); return ic_p(0x1c000); }
static U __thiscall nt_triangle(void *self, U a, U b) { h6_note<0x95a570>((U)(uintptr_t)self, a, b); return (dev_next() & ~0xffffu) | dev_next() % 8; }
#else
    {
        const U SELF = 0x10000, NONE = 0x12f5544;
        auto arg = [](U v) { arena<U>(0x60)[0] = v; };
        auto text_to = [=](Rng &r, U state) {
            arg(ic_p(0x1f00)), ic_self(state) = (U)r.range(0, 2);
            for (U g : {0x1304ed8u, 0x12fb858u, 0x1301208u}) *(U *)(uintptr_t)g = r.range(0, 3) ? ic_p(0x1d000) + (g & 0xff) : 0;
        };
        auto with = [](std::vector<std::pair<uint32_t, void *>> a, const std::vector<std::pair<uint32_t, void *>> &b) { a.insert(a.end(), b.begin(), b.end()); return a; };
        auto other_text = [=](Rng &r, U at) { arg(ic_p(0x1f00)), ic_self(at) = r.range(0, 2) ? ic_p(0x1d300) : 0; };
        auto model = [](Rng &r, U global) {
            *(U *)(uintptr_t)global = ic_p(0x1d000), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(0x1d040) : 0;
            for (U k : {0x1d004u, 0x1d044u}) *arena<uint8_t>(k) = (uint8_t)r.range(0, 1);
        };
        const std::vector<std::pair<uint32_t, void *>> models = {{0x6af6c0, (void *)&h6tv<0x6af6c0, U>}, {0xbeca40, (void *)nt_kind}, {0xbecc10, (void *)&h6tv<0xbecc10, U>}, {0xbec5e0, (void *)nt_kind_gone}};
        auto hand = [with](std::vector<std::pair<uint32_t, void *>> a) { return with(a, {{0x805700, (void *)nt_handle}, {0x40f730, (void *)h9zo_let_go}, {0x800860, (void *)&h6tv<0x800860>}}); };
        auto object = [=](Rng &r) {
            nt_handles();
            arena<U>(0x60)[0] = ic_p(ic_part_at(r.range(0, 5)));
            for (int i = 1; i < 3; i++) arena<U>(0x60)[i] = (r.next() & ~0xffu) | (r.range(0, 2) ? 1 : 0);
        };
        const std::vector<std::pair<uint32_t, void *>> pieces = {{0x4e6410, (void *)&h9zo_assigned<0x4e6410>}, IC_T(5c45e0, U), {0x5d5030, (void *)&ic_next<0x5d5030>}, {0x5d4fd0, (void *)&ic_next<0x5d4fd0>}};
        auto lights = [](Rng &r) {
            nt_handles();
            *(U *)0x12f523c = (U)r.range(0, 2);
            for (U m : {0x48u, 0x5cu}) {
                ic_hold(r, IC_SELF + m + 4, false);
                if (r.range(0, 1)) ic_self(m + 4) = ic_p(IC_HANDLES + 0x90);
                const U next = 0x1c300 + m, before = 0x1c308 + m;
                ic_self(m + 8) = ic_p(next), ic_self(m + 12) = ic_p(before), *arena<U>(next + 4) = *arena<U>(before) = ic_p(IC_SELF + m + 8);
            }
        };
        const std::vector<std::pair<uint32_t, void *>> light_calls = {{0xbcdfc0, (void *)h6_alloc}, IC_T(54bc30, U, U, U), {0x9c5560, (void *)&ic_single<0x9c5560>}, {0x9c5d50, (void *)&ic_a_part<0x9c5d50, U>},
            IC_T(9d4e40, U), IC_T(8055c0, U), {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}};
        const std::vector<IcSlot> light_slots = {IC_V(SELF + 0x48, 0), {SELF + 0x5c, 0, (void *)&h6tv<0x5000001>}};
        const std::vector<std::pair<uint32_t, void *>> grids = {{0x93d870, (void *)nt_cells}, IC_T(93cd30, U), IC_T(93cbe0), {0xddcf39, (void *)&h6sv<0xddcf39, U, U, U, U>}, {0xbce010, (void *)&h6cv<0xbce010, U>}, IC_T(93d990), IC_T(94ad30)};
        const std::vector<std::pair<uint32_t, void *>> meets = {{0xcda7f0, (void *)nt_crosses}, {0x7c24b0, (void *)&nt_meets<0x7c24b0>}, {0xb81f20, (void *)&nt_meets<0xb81f20>}, {0xb56510, (void *)&nt_meets<0xb56510>}, {0xb44910, (void *)&ic_a_part<0xb44910>}};
        auto costs = [](Rng &r) {
            *(U *)0x13cde74 = *(U *)0x13ce3f8;
            for (U i = 0; i < 4; i++) ic_keep(r, IC_SELF + 0x218 + i * 0x1c, true);
            for (int k = 0; k < 6; k++) ic_part(k, 0xc0) = ic_p(0x1c000);
            for (U i = 0; i < 0x200; i += 4) *arena<U>(0x1c000 + i) = r.next();
            ic_self(0x120) = (U)r.range(0, 10), ic_self(0x124) = (U)r.range(-20, 20), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1);
            ic_list(r, IC_SELF + 0x1c4, true);
        };
        const std::vector<IcSlot> cost_slots = {IC_V(0x40, 0), {0x40, 4, (void *)&h6tv<0x5000002>}, IC_V(0, 0xf0), {0, 0xf8, (void *)&h6tv<0x5000003>}};
        auto shapes = [](Rng &r) {
            for (U s : {0x1c000u, 0x1c200u}) {
                *arena<U>(s) = ic_p(0x1c400), *arena<U>(s + 0xa8) = (U)r.range(0, 6), *arena<U>(s + 0xa4) = (U)r.range(0, 1);
                *arena<uint8_t>(s + 0xd0) = (uint8_t)r.range(0, 1), *arena<uint8_t>(s + 0xd1) = (uint8_t)r.range(0, 1);
            }
            *arena<void *>(0x1c430) = (void *)nt_shape_kind;
            arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = ic_p(0x1c200), arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[3] = (r.next() & ~0xffu) | (U)r.range(0, 1);
        };
        const std::vector<std::pair<uint32_t, void *>> pairs = {IC_T(71cfa0, U, U, U), IC_T(71ea30, U, U, U), IC_T(71ea70, U, U, U), IC_T(71eae0, U, U, U), IC_T(71eb50, U, U, U), IC_T(71ebc0, U, U, U),
            IC_T(71d0a0, U, U, U), IC_T(71d0f0, U, U, U), IC_T(71d140, U, U, U), IC_T(71d190, U, U, U), IC_T(71d1e0, U, U, U), IC_T(71d250, U, U, U), IC_T(71d520, U, U, U), IC_T(71d590, U, U, U),
            IC_T(71d2c0, U, U, U), IC_T(71d670, U, U, U), IC_T(71d600, U, U, U), IC_T(71d330, U, U, U, U), IC_T(71d3d0, U, U, U, U), IC_T(71d480, U, U, U, U)};
        auto edges = [](Rng &r) {
            *arena<uint8_t>(0x1c02c) = (uint8_t)r.next(), *arena<U>(0x1c054) = ic_p(0x1c100), *arena<uint8_t>(0x1c104) = (uint8_t)r.range(0, 4), *arena<uint8_t>(0x1c105) = (uint8_t)r.range(0, 4);
            ic_self(8) = ic_p(0x1c200), ic_self(0x14) = ic_p(0x1c400), arena<U>(0x60)[0] = ic_p(0x1d000);
            for (int k = 0; k < 8; k++) *arena<uint16_t>(0x1c204 + k * 16) = (uint16_t)r.range(0, 7);
            for (int k = 0; k < 32; k++) arena<U>(0x1c400)[k] = r.next();
            for (int k = 0; k < 8; k++) *arena<uint8_t>(0x1c40a + k * 16) = (uint8_t)(r.next() & 0xf9) | (uint8_t)(r.range(0, 1) * r.range(1, 3) * 2);
        };
        const std::vector<std::pair<uint32_t, void *>> edge_calls = {{0x40a090, (void *)nt_world}, IC_T(800860), {0x95a570, (void *)nt_triangle}};
        auto matrices = [](Rng &r, U rows) {
            for (int k = 0; k < 6; k++) for (int i = 0; i < 16; i++) *(float *)&ic_part(k, 0xf0 + i * 4) = nt_real(r);
            ic_self(rows) = ic_p(0x1c000), arena<U>(0x60)[0] = ic_p(0x1f00), arena<U>(0x60)[1] = (U)r.range(0, 3);
            for (int i = 0; i < 100; i++) arena<float>(0x1c000)[i] = nt_real(r);
        };
        const std::vector<std::pair<uint32_t, void *>> layouts = {{0xbd65d0, (void *)nt_layout_seen}, IC_T(bd7580, U), {0xbd6540, (void *)nt_layout_noted}};
        auto cache_calls = [](U make, void *filled, U table) { return std::vector<std::pair<uint32_t, void *>>{{0xbcdfc0, (void *)h6_alloc}, {make, filled}, {*(U *)(uintptr_t)table, (void *)nt_entry_gone}}; };
        static const std::vector<IcCase> cases = {
            {0x4b63c0, 0x12f5544, true, 1, {ic_kept(0x3c)}, nt_texts, {}, [=](Rng &r) { text_to(r, 0x22c); }, 'w'},
            {0x4df520, 0x12f4b54, true, 1, {ic_kept(0x38)}, nt_texts, {}, [=](Rng &r) { text_to(r, 0x250); }, 'w'},
            {0x7af8a0, 0x1309020, true, 1, {ic_kept(0x38)}, nt_texts, {}, [=](Rng &r) { text_to(r, 0x208); }, 'w'},
            {0xcaf5d0, NONE, true, 2, {}, with({{0xc3c790, (void *)&nt_other<0xc3c790>}}, nt_texts), {}, [=](Rng &r) { other_text(r, 0x5c); }, 'w'},
            {0xcafc70, NONE, true, 2, {}, with({{0xcaf5d0, (void *)&nt_other<0xcaf5d0>}}, nt_texts), {}, [=](Rng &r) { other_text(r, 0x34); }, 'w'},
            {0x5a78d0, NONE, true, 1, {}, with({{0x5a7380, (void *)&nt_other_wide<0x5a7380>}}, nt_texts), {}, [=](Rng &r) { other_text(r, 0x700); }, 'w'},
            {0x5a79e0, NONE, true, 1, {}, with({{0x5a7740, (void *)&nt_other_wide<0x5a7740>}}, nt_texts), {}, [=](Rng &r) { other_text(r, 0x700); }, 'w'},
            {0x63c840, NONE, true, 2, {}, models, {}, [=](Rng &r) { model(r, 0x12f7e90); }, 'w'},
            {0x7468b0, NONE, true, 2, {}, models, {}, [=](Rng &r) { model(r, 0x13064dc); }, 'w'},
            {0x86ef60, NONE, true, 2, {}, models, {}, [=](Rng &r) { model(r, 0x1310ebc); }, 'w'},
            {0x63a5b0, NONE, true, 1, {}, models, {}, [=](Rng &r) { model(r, 0x12f7e84); }, 'w'},
            {0xb90900, NONE, true, 2, {}, hand({{0xb87210, (void *)&h9zo_assigned<0xb87210>}, IC_T(b8f570)}), {}, object, 'v'},
            {0xbafe30, NONE, true, 1, {}, hand({{0x4aa760, (void *)&h9zo_assigned<0x4aa760>}}), {IC_V(SELF, 0x28)}, object, 'w'},
            {0x59e270, NONE, true, 1, {}, hand({{0x4b52d0, (void *)&h9zo_assigned<0x4b52d0>}, IC_T(59dc60, U)}), {}, object, 'v'},
            {0xba2ef0, NONE, true, 1, {}, hand({{0xb956f0, (void *)&h9zo_assigned<0xb956f0>}, IC_T(ba2db0, U, U)}), {}, [=](Rng &r) { object(r), ic_self(0xac) = (U)r.range(-1, 1); }, 'v'},
            {0x5f1f20, NONE, true, 1, {}, hand({{0x4e6410, (void *)&h9zo_assigned<0x4e6410>}}), {}, object, 'v'},
            {0x5d89c0, NONE, true, 3, {}, hand(pieces), {}, object, 'v'},
            {0x5d8ce0, NONE, true, 3, {}, hand(pieces), {}, object, 'v'},
            {0x54eb40, NONE, true, 0, {}, light_calls, light_slots, lights, 'v'},
            {0x54f1a0, NONE, true, 0, {}, light_calls, light_slots, lights, 'v'},
            {0xc5c7f0, NONE, true, 1, {}, cache_calls(0xc5be30, (void *)&nt_filled<0xc5be30, 10>, 0xfb758c), {}, [](Rng &r) { nt_cache(r, 0x44, 0x74, 5, false); }, 'w'},
            {0xc5c990, NONE, true, 1, {}, cache_calls(0xc5bfd0, (void *)&nt_filled<0xc5bfd0, 9>, 0xfb7590), {}, [](Rng &r) { nt_cache(r, 0x8c, 0xbc, 4, false); }, 'w'},
            {0xc5c670, NONE, true, 1, {}, cache_calls(0xc5bd50, (void *)&nt_filled<0xc5bd50, 10>, 0xfb7588), {}, [](Rng &r) { nt_cache(r, 0x14, 0, 5, true); }, 'w'},
            {0x94c2f0, NONE, true, 1, {}, grids, {}, nt_grid, 'b'},
            {0x94c480, NONE, true, 1, {}, grids, {}, nt_grid, 'b'},
            {0x94c790, NONE, true, 1, {}, grids, {}, nt_grid, 'b'},
            {0x7b7530, NONE, true, 4, {}, meets, {}, nt_tree, 'v'},
            {0xb73450, NONE, true, 4, {}, meets, {}, nt_tree, 'v'},
            {0xb5d920, NONE, true, 4, {}, meets, {}, nt_tree, 'v'},
            {0xab1020, 0x13ce3f8, false, 1, {ic_kept(0x180)}, {IC_T(833850), {0x8277a0, (void *)&ic_a_part<0x8277a0>}}, cost_slots, costs, 'w'},
            {0xab0c50, 0x13ce3f8, false, 1, {ic_kept(0x180)}, {IC_T(833850), {0x8277a0, (void *)&ic_a_part<0x8277a0>}}, cost_slots, costs, 'w'},
            {0x7214a0, NONE, true, 4, {}, pairs, {}, shapes, 'b'},
            {0x721100, NONE, true, 4, {}, pairs, {}, shapes, 'b'},
            {0xbd9200, NONE, true, 2, {}, layouts, {}, nt_layouts, 'w'},
            {0x95a7e0, NONE, true, 1, {}, edge_calls, {}, edges, 'w'},
            {0x95c260, NONE, true, 1, {}, edge_calls, {}, edges, 'w'},
            {0x46c7c0, NONE, true, 2, {}, {{0x833850, (void *)&ic_a_part<0x833850>}}, {}, [=](Rng &r) { matrices(r, 0x6c); }, 'w'},
            {0x81cb60, NONE, true, 2, {}, {{0x833850, (void *)&ic_a_part<0x833850>}}, {}, [=](Rng &r) { matrices(r, 0x64); }, 'w'},
        };
        const std::vector<U> globals = {0x1304ed8, 0x12fb858, 0x1301208, 0x12f7e90, 0x13064dc, 0x1310ebc, 0x12f7e84, 0x12f523c, 0x13cde74, 0x13d0db0, 0x13ce450};
        auto all_globals = [globals](U id) { std::vector<U> v = globals; if (std::find(v.begin(), v.end(), id) == v.end()) v.push_back(id); return v; };
        for (const IcCase &c : cases) {
            Test t1{c.at, [&c](Rng &r) { ic_set_up(r, c); }, [&c](void *fn) { return ic_call(c, fn); }};
            t1.iterations = 300;
            h6_with(t1, c.stubs, all_globals(c.id));
            quick(t1);
        }
        static const IcCase shared{0xbd9670, NONE, true, 0, {}, layouts, {}, nt_layouts, 'w'};
        Test t2{0xbd9670, [](Rng &r) { ic_set_up(r, shared); }, [](void *fn) { return Result{((U(__fastcall *)(U, U))fn)(arena<U>(0x60)[0], arena<U>(0x60)[1])}; }};
        h6_with(t2, shared.stubs, all_globals(NONE));
        quick(t2);
        static const std::vector<std::pair<U, U>> gathered = {{0xad89c0, 0x98}, {0xad88e0, 0xb4}, {0xaf49c0, 0xa0}, {0xaf48f0, 0x68}, {0xad8810, 0x60}, {0xaf4820, 0x4c}};
        static std::vector<IcCase> gathering;
        for (auto &g : gathered) gathering.push_back({g.first, 0x13ce450, true, 1, {ic_kept(g.second)}, {{0xac6ed0, (void *)nt_gather_made}, {0xad7b80, (void *)nt_gather}, {0x800940, (void *)nt_gather_gone}}, {}, {}, 'w'});
        for (const IcCase &c : gathering) {
            Test t1{c.at, [&c](Rng &r) { ic_set_up(r, c); }, [](void *fn) { Result got{}; got.f = ((float(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), arena<U>(0x60)[0]); return got; }};
            h6_with(t1, c.stubs, all_globals(c.id));
            quick(t1);
        }
    }
#endif
