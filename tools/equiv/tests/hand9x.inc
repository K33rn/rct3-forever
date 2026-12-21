// Hand-written batch 9x (forever/src/rewrite/hand9x.cpp): more pages and tools, set up as hand9l.inc's and hand9w.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9x_globals() {
    std::vector<uint32_t> v = h9w_all;
    for (U g : {0x12f8114u, 0x12f7e5cu, 0x1313c60u, 0x1313c64u, 0x10edc40u, 0x12f7e08u, 0x12f83f0u, 0x130ac24u, 0x130ac28u, 0x13ce69cu, 0x13cdf38u, 0x13d061cu, 0x13d0200u, 0x10f2ad0u}) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9x_all = h9x_globals();
static U __thiscall h9x_no_track(void *self) { dev_note(0x5a19c0, h6_at(self)); return dev_next() & 1; }
// what is selected: a window whose own table gives its scope (slot 1)
static U __thiscall h9x_selection_scope(void *self) { dev_note(0x641444, h6_at(self)); return (U)(uintptr_t)arena<void>(0x1d40); }
static void *g_h9x_selection_calls[80];
static U *__thiscall h9x_selection(U *self, U a) {
    h9i_made<0x641440>(self, a, nullptr);
    for (int k = 0; k < 80; k++) g_h9x_selection_calls[k] = g_h9h_calls[k];
    g_h9x_selection_calls[1] = (void *)h9x_selection_scope, self[0] = (U)(uintptr_t)g_h9x_selection_calls;
    return self;
}
static U __thiscall h9x_looked_at(void *self) { dev_note(0x839270, h6_at(self)); return dev_next(); }
// a function that gives nothing back, called so that what is left in eax doesn't count
static void *g_h9x_fn;
static U __thiscall h9x_nothing_back(void *self, U a) { ((void(__thiscall *)(void *, U))g_h9x_fn)(self, a); return 0; }
static Result h9x_run(void *fn, U at, int arguments) {
    Result got;
    if (arguments == 5) got = h9l_run(fn, at, arguments);
    else if (at == 0x6621b0) g_h9x_fn = fn, got = h9h_run((void *)h9x_nothing_back, at, arguments, h9x_all);
    else got = h9h_run(fn, at, arguments, h9x_all);
    for (U k = 0; k < 0x300; k++) got.i = got.i * 31 + arena<U>(0x7800)[k];
    if (arguments == 5)
        for (U g : h9x_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
// a part placed: where (its four edges noted, and kept as the part's own)
static U __thiscall h9x_placed(void *part, U how, void *in, const U *rect) {
    dev_note(0x6b1640, h6_at(part)), dev_note(0x6b1640, how), dev_note(0x6b1640, h6_at(in));
    for (int k = 0; k < 4; k++) dev_note(0x6b1640, rect[k]), ((U *)part)[0x7c / 4 + k] = rect[k];
    return dev_next();
}
static U __thiscall h9x_sized(void *part, const U *rect) {
    dev_note(0x6afaf0, h6_at(part));
    for (int k = 0; k < 4; k++) dev_note(0x6afaf0, rect[k]);
    return dev_next();
}
// the buttons for what can be placed: as many as staged at 0x63F0, linked into the list given (+0xC), their nodes at 0x6400
static U __thiscall h9x_choices_filled(void *self, uint8_t *listener) {
    dev_note(0xb92850, h6_at(self)), dev_note(0xb92850, h6_at(listener));
    U *const list = (U *)(listener + 0xc);
    U n = arena<U>(0x63f0)[0];
    for (U k = n; k-- > 0;) {
        U *const node = arena<U>(0x6400 + 0x10 * k);
        node[0] = list[0], node[2] = (U)(uintptr_t)arena<void>(0x6500 + 0x100 * k), list[0] = (U)(uintptr_t)node;
    }
    return dev_next();
}
static void h9x_edges(Rng &r, U at) {   // a part's edges (+0x7C..+0x88), each a few hundred across, now and then the same
    float *const e = arena<float>(at + 0x7c);
    for (int k = 0; k < 4; k++) e[k] = (float)r.range(0, 1 << 22) / (float)(1 << r.range(4, 14));
    if (!r.range(0, 4)) e[2] = e[0];
}
static void h9x_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9l_set_up(r, at, scope);
    U *const self = arena<U>(0x100), *const a = arena<U>(0x60);
    switch (at) {
    case 0x664da0: {
        // the item: its kind (one of those with a firework master's page, at times), what says whether it shows adverts
        static const U kinds[5] = {0x1d, 0x29, 0x2a, 0x1c, 0x2b};
        a[1] = A(0x7800), arena<U>(0x7800)[0x9c / 4] = A(0x6800), arena<U>(0x7800)[0x84 / 4] = A(0x6880);
        arena<U>(0x6848)[0] = r.range(0, 1) ? kinds[r.range(0, 2)] : kinds[r.range(0, 4)];
        arena<U>(0x6804)[0] = r.next(), arena<U>(0x6894)[0] = r.next();
        // the game's list of things, its end at 0x6910
        h9h_give(0x10f0d70, A(0x6900)), arena<U>(0x6900)[1] = A(0x6910), arena<U>(0x6910)[0] = A(0x6900);
        break;
    }
    case 0x62ca40:
        // a name given or none; the scope's own name, or none; the park; the third bar's pages; which expansions there are
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7800);
        arena<U>(0x1d48)[0] = r.range(0, 3) ? A(0x6ca0) : 0;
        for (U k = 0; k < 5; k++) arena<uint16_t>(0x6ca0)[k] = k < 4 ? (uint16_t)r.range('a', 'z') : 0;
        arena<U>(0x7f30)[0] = A(0x6e00), arena<U>(0x6ef8)[0] = A(0x6f00);
        h9h_give(0x130ac24, 1), h9h_give(0x130ac28, r.range(0, 3));
        break;
    case 0xb08510:
        a[1] = A(0x7800);
        break;
    case 0xa09420:
        // the selection; the bar this is on, with its own part and that part's last one, or not
        a[0] = A(0x7800);
        self[1] = r.range(0, 3) ? A(0x6600) : 0, arena<U>(0x66f4)[0] = r.range(0, 2) ? A(0x6680) : 0, arena<U>(0x6758)[0] = r.range(0, 1) ? A(0x6700) : 0;
        break;
    case 0xa8c7b0:
        // a name given or none; what it is of; the item or none; its title, held by one or two
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next();
        a[3] = r.range(0, 3) ? A(0x7800) : 0, a[4] = h9i_held(0x6d00, r), h9h_give(0x1313c88, A(0x6e80));
        break;
    case 0xba8320:
        // a name given or none; what it is of; how many buttons, and where each is and the window is
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = r.next();
        arena<U>(0x63f0)[0] = r.range(0, 6), h9h_give(0x13d0200, A(0x6e00)), h9h_give(0x1313c88, A(0x6e80));
        for (U k = 0; k < 6; k++) h9x_edges(r, 0x6500 + 0x100 * k);
        h9x_edges(r, 0x100);
        break;
    case 0x6621b0: {
        // shown or not, asked to be or not; what it holds and what is picked, looked for already or not (the object they are parts of
        // gone, when not); the view, the colours (how many it has), the buttons there or not; the object at 0x1313C60, there or not
        a[0] = r.range(0, 1) | (r.next() & 0xffffff00), arena<uint8_t>(0x164)[0] = (uint8_t)r.range(0, 1);
        for (U base : {0x48u, 0x2cu}) {
            self[(base + 4) / 4] = A(0x6200), self[(base + 0x14) / 4] = r.range(0, 2) ? A(0x6100 + base) : 0;
            arena<uint8_t>(0x100 + base + 0x18)[0] = (uint8_t)r.range(0, 1);
        }
        arena<U>(0x620c)[0] = 0;
        self[0x74 / 4] = A(0x6300), self[0x78 / 4] = A(0x6400), arena<int32_t>(0x6568)[0] = (int32_t)r.range(0, 3) - 1;
        self[0x7c / 4] = r.range(0, 3) ? 0 : A(0x6500), self[0x80 / 4] = r.range(0, 3) ? 0 : A(0x6580);
        h9h_give(0x1313c60, r.range(0, 2) ? A(0x6a00) : 0), arena<U>(0x6a2c)[0] = r.range(0, 1);
        h9h_give(0x1313c64, r.next()), h9h_give(0x10edc40, r.range(0, 1));
        break;
    }
    case 0x638790:
        a[1] = A(0x7800), self[0x34 / 4] = A(0x7800);
        arena<U>(0x78a8)[0] = A(0x7c00), arena<uint8_t>(0x7c01)[0] = r.range(0, 5), arena<U>(0x7c40)[0] = r.next();
        arena<uint8_t>(0x1294)[0] = (uint8_t)r.range(0, 1);   // (the tool bar, at 0x1200, shown or not)
        break;
    }
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9X(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9x_set_up(r, AT, SCOPE); }, [](void *fn) { return h9x_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9X(0x664da0, 0x12f8114, 2), H9X(0x638790, 0x12f7e5c, 2), H9X(0x62ca40, 0x12f7e08, 3), H9X(0xb08510, 0x13ce69c, 2), H9X(0xa09420, 0, 1), H9X(0x642160, 0, 0), H9X(0x6621b0, 0, 1), H9X(0xa8c7b0, 0x13cdf38, 5), H9X(0xba8320, 0x13d061c, 4)};
#undef H9X
#define DONE(AT, ...) Stub{AT, (void *)&h9j_done<AT __VA_OPT__(, ) __VA_ARGS__>}
#define MADE(AT, ...) Stub{AT, (void *)&h9i_made<AT __VA_OPT__(, ) __VA_ARGS__>}
        const std::vector<Stub> own = {
            DONE(0x63d060, U), MADE(0x63b780, U), MADE(0xb90d30, U), {0xb92850, (void *)h9x_choices_filled}, {0x6b1640, (void *)h9x_placed}, {0x6afaf0, (void *)h9x_sized},  MADE(0x583ef0, U, U, U, U), DONE(0x582a30, U), DONE(0x5f76f0),  DONE(0x83f800, U, U), DONE(0x6afc20), {0x839270, (void *)h9x_looked_at}, {0x8dd060, (void *)h9w_can_show}, {0x8dd470, (void *)&h9w_maker<0x8dd470, U, U, U>}, DONE(0x8dd6f0, U, U), {0x8dd190, (void *)h9w_kept_made}, DONE(0x800860), {0x4797b0, (void *)h9w_said}, DONE(0x8dd710), DONE(0x8dd380, U),  MADE(0x670380), MADE(0x62aca0, U), {0xa08bc0, (void *)&h9w_maker<0xa08bc0, U, U, U>}, DONE(0x644e90, U), {0x641440, (void *)h9x_selection}, {0x6a39d0, (void *)h9d_full_name}, MADE(0x641bd0, U, U),  {0x6af7e0, (void *)&h9d_named<0x6af7e0>}, {0x41c740, (void *)h9d_scope_name}, {0x403be0, (void *)h9d_with_mark}, {0x403bb0, (void *)h9d_joined}, DONE(0x441030), DONE(0xcd2b30, U), DONE(0x6af6c0, U), MADE(0x67be80, U, U), {0x6af710, (void *)&h6t<0x6af710, U, U>}, {0xbeca40, (void *)h9d_event}, {0xbecc10, (void *)&h6t<0xbecc10, U>}, {0xbec5e0, (void *)&h6t<0xbec5e0>}, MADE(0x6abd90), {0x619890, (void *)&h6t<0x619890, U>}, {0x65fb30, (void *)&h9w_maker<0x65fb30, U>}, DONE(0x6abd60, U, U), DONE(0x6b1330, U, U), DONE(0x6b0990),  DONE(0x7fade0, U, U), DONE(0x63c840, U, U), DONE(0x63ac10, U), DONE(0x63a8e0, U), {0x63a860, (void *)&h9l_real<0x63a860, U>}, MADE(0x6452f0, U, U, U, U),
            MADE(0x664b10, U, U), {0x6644d0, (void *)&h9w_maker<0x6644d0, U>}, DONE(0x6455c0, U), MADE(0x4224f0, U), MADE(0x6338d0, U), DONE(0x829520, U), DONE(0x6377d0, U, U),
            {0x5a19c0, (void *)h9x_no_track}, MADE(0x634ae0, U), DONE(0x63b400, U, U, U, U), DONE(0x632ef0, U), {0x631d30, (void *)h9l_has_page_kept},
            {0x6a2620, (void *)h9w_button}, {0x41cb90, (void *)h9d_picture}, {0x63b3d0, (void *)h9k_placed}, {0xbd14e0, (void *)h9h_tooltip}, {0x4b7940, (void *)h9f_in_scope},
            {0x49b9f0, (void *)h9d_missing}, {0x6ae070, (void *)h9f_tells}};
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs = own;
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9x_all);
            quick(t);
        }
    }
#endif
