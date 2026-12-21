// Hand-written batch 9y (forever/src/rewrite/hand9y.cpp): more windows, set up as hand9x.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9y_globals() {
    std::vector<uint32_t> v = h9x_all;
    for (U g : {0x13ce674u, 0x1306194u, 0x1103b9cu, 0x1103b6cu, 0x13d0644u, 0x12f4b1cu, 0x12fdef4u, 0x12fc0c4u, 0x13d01f8u, 0x13038dcu, 0x10f2accu, 0x13428a4u, 0x12f8050u, 0x1306a88u, 0x12f8144u, 0x12f7fecu, 0x12f7ff0u, 0x10eeb98u, 0x10eeb9cu, 0x12f8068u, 0x12f8028u, 0x12f8030u, 0x10eeb80u, 0x12f8060u, 0x12f804cu, 0x10eeb74u, 0x12f8018u, 0x10eeb90u, 0x10eeb94u, 0x10eeb78u}) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9y_all = h9y_globals();
static Result h9y_run(void *fn, U at, int arguments) {
    Result got;
    if (arguments == 5) {
        got = h9l_run(fn, at, arguments);
        for (U g : h9y_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    } else got = h9h_run(fn, at, arguments, h9y_all);
    for (U k = 0; k < 0x300; k++) got.i = got.i * 31 + arena<U>(0x7800)[k];
    return got;
}
// a number written as a text (its bits noted)
static H9cText **__thiscall h9y_number(H9cText **out, U v) { dev_note(0xb37de0, v); *out = h9c_new(true); return out; }
// a number written into C text by a format (the format and the number's bits noted, a few characters written)
static int __cdecl h9y_print(char *to, const char *format, double v) {
    U bits[2];
    memcpy(bits, &v, 8);
    h9c_note(0xddcdb5, format), dev_note(0xddcdb5, bits[0]), dev_note(0xddcdb5, bits[1]);
    const uint32_t digits = dev_next() % 8;
    for (uint32_t k = 0; k < digits; k++) to[k] = (char)(0x20 + dev_next() % 0xdf);
    to[digits] = 0;
    return (int)digits;
}
// a tick button made: noted as the others are, its edges those staged for the next one
static U g_h9y_made_at;
static U *__thiscall h9y_tick_button(U *self, U a, H9cText **name, U b, U c) {
    h9i_made<0x67be80, U, U>(self, a, name, b, c);
    memcpy(self + 0x7c / 4, arena<U>(0x6500 + 0x100 * (g_h9y_made_at++ % 3) + 0x7c), 16);
    return self;
}
static U *__thiscall h9y_text_part(U *self, U a, H9cText **name, U how) {
    h9i_text(self, a, name, how);
    memcpy(self + 0x7c / 4, arena<U>(0x6500 + 0x100 * (g_h9y_made_at++ % 3) + 0x7c), 16);
    return self;
}
static U *__thiscall h9y_animal_name(void *self) { dev_note(0xb87790, h6_at(self)); return arena<U>(0x6f00); }
// what a park panel's rows are of (0x7CAEA0 on what it is given) and its things (0x783750: staged at 0x6a00 on, there or not, with a
// picture or not), each with a name (0xA290D0)
static U __thiscall h9y_cached(void *self) { dev_note(0x7caea0, h6_at(self)); return (U)(uintptr_t)arena<void>(0x6900); }
static U __thiscall h9y_thing(void *self, U k) {
    dev_note(0x783750, h6_at(self)), dev_note(0x783750, k);
    return arena<U>(0x69f0)[k & 7] ? (U)(uintptr_t)arena<void>(0x6a00 + 0x40 * (k & 7)) : 0;
}
static H9cText **__thiscall h9y_thing_name(void *self, H9cText **out) { dev_note(0xa290d0, h6_at(self)); *out = h9c_new(true); return out; }
// a window named (0x6AF7E0), or made with no name
static void *__thiscall h9y_named(U *self, U a, H9cText **name) {
    if (name) return h9d_named<0x6af7e0>(self, a, name);
    h6_note<0x6af7e0>((U)(uintptr_t)self, a), h9d_window(self);
    return self;
}
static void h9y_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9x_set_up(r, at, scope);
    U *const self = arena<U>(0x100), *const a = arena<U>(0x60);
    // (the handle given for an object, or for none: its list of references, empty)
    arena<U>(0x17a0)[0] = A(0x17c0), arena<U>(0x17c0)[0] = A(0x17c0), arena<U>(0x17c4)[0] = A(0x17c0);
    switch (at) {
    case 0xafe510: {
        // a name given or none; the animal, its four kinds (each: what it is worth, its rarity, its name or none, its picture or none);
        // which kind (now and then past the four); the window's four texts; the scenario, there or made, rescuing animals or not
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7800), a[3] = r.next();
        a[4] = r.range(0, 5) ? r.range(0, 2) : r.range(3, 0xffffffffu);
        arena<U>(0x7854)[0] = A(0x6800);
        for (U k = 0; k < 4; k++) {
            const U kind = 0x6900 + 0x40 * k;
            arena<U>(0x6818 + 4 * k)[0] = A(kind);
            arena<U>(kind + 0x14)[0] = r.next(), arena<float>(kind + 0x18)[0] = (float)r.range(0, 100000) / 1000.0f;
            arena<U>(kind + 0x1c)[0] = r.range(0, 3) ? A(0x6d80 + 0x20 * k) : 0;
            for (U c = 0; c < 6; c++) arena<uint16_t>(0x6d80 + 0x20 * k)[c] = c < 5 ? (uint16_t)r.range('a', 'z') : 0;
            arena<U>(kind + 0x30)[0] = r.range(0, 1) ? r.next() : 0;
        }
        static const U windows[4] = {0x144, 0xd8, 0x148, 0xd4};
        for (U k = 0; k < 4; k++) self[windows[k] / 4] = A(0x6a00 + 0x40 * k), arena<U>(0x6a00 + 0x40 * k + 0x114)[0] = h9i_held(0x6b00 + 0x40 * k, r);
        h9h_give(0x1306194, r.range(0, 2) ? A(0x6e00) : 0), arena<uint8_t>(0x6f8a)[0] = (uint8_t)r.range(0, 1), arena<uint8_t>(0x7a8a)[0] = (uint8_t)r.range(0, 1);
        h9h_give(0x1103b9c, r.range(0, 1)), h9h_give(0x1103b6c, A(0x6e80));
        break;
    }
    case 0xb91c00:
        // a name given or none; the animal and its name; where the window is, and the parts made
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7800);
        arena<U>(0x6f00)[0] = h9i_held(0x6f40, r);
        h9h_give(0x13038dc, r.next());
        h9x_edges(r, 0x100);
        for (U k = 0; k < 3; k++) h9x_edges(r, 0x6500 + 0x100 * k);
        if (r.range(0, 2)) arena<float>(0x6584)[0] = (float)r.range(0, 220);   // (the text, at times about 110 across)
        g_h9y_made_at = 0;
        break;
    case 0xa38fd0:
        // a name given or none; the stall, synchronised or not, its kind with a list of its own or not
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7800);
        arena<uint8_t>(0x7a38)[0] = (uint8_t)r.next(), arena<U>(0x79c8)[0] = A(0x6800), arena<U>(0x6804)[0] = r.range(0, 1) ? r.next() : 0;
        break;
    case 0x64c060:
        // a name given or none; the guests; where the game keeps the background and its parts; the two scopes the background and its
        // corner are named in; where the panel is
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = r.next();
        for (U g : {0x12f7fecu, 0x12f7ff0u, 0x10eeb98u, 0x10eeb9cu, 0x12f8068u, 0x12f8028u, 0x12f8030u}) h9h_real(g, r, 0, 300);
        h9h_give(0x1306a88, A(0x1d40)), h9h_give(0x12f8144, A(0x1d40)), h9h_give(0x10eeb80, r.next());
        h9x_edges(r, 0x100);
        break;
    case 0x64d250:
        // a name given or none; the VIP; the summary panel's background and its parts (each with a size: the windows' own calls);
        // where the game keeps the places
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7800);
        for (U k = 0; k < 4; k++) {
            static const U at[4] = {0xe0, 0xec, 0xf0, 0xf4};
            self[at[k] / 4] = A(0x6200 + 0x100 * k), arena<U>(0x6200 + 0x100 * k)[0] = (U)(uintptr_t)g_h9h_calls;
        }
        for (U g : {0x12f8068u, 0x12f804cu, 0x12f8028u, 0x12f8030u}) h9h_real(g, r, 0, 300);
        break;
    case 0x64ea20:
        // a name given or none; what it is on; what the rows are of; its two things there or not, with pictures or not; where the game
        // keeps places
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7800);
        for (U k = 5; k < 7; k++) {
            arena<U>(0x69f0 + 4 * k)[0] = r.range(0, 3) != 0;
            arena<U>(0x6a00 + 0x40 * k + 0xa0)[0] = A(0x6e00 + 0x20 * k), arena<U>(0x6e00 + 0x20 * k + 0x14)[0] = r.range(0, 2) ? r.next() : 0;
        }
        for (U g : {0x12f7fecu, 0x12f7ff0u, 0x10eeb98u, 0x10eeb9cu, 0x10eeb90u, 0x10eeb94u}) h9h_real(g, r, 0, 300);
        h9h_give(0x1306a88, A(0x1d40)), h9h_give(0x12f8144, A(0x1d40)), h9h_give(0x10eeb78, r.next());
        h9x_edges(r, 0x100);
        break;
    case 0xbac0f0:
        // a name given or none; what it is of; where the window is; the buttons made at their sizes (their edges where the stand-in
        // for 0x67BE80 makes them: staged at 0x6500 on, a part each)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = r.next();
        h9h_give(0x12f4b1c, A(0x6e00)), h9h_give(0x12fdef4, r.next()), h9h_give(0x12fc0c4, r.next());
        h9x_edges(r, 0x100);
        for (U k = 0; k < 3; k++) h9x_edges(r, 0x6500 + 0x100 * k);
        g_h9y_made_at = 0;
        break;
    }
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9Y(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9y_set_up(r, AT, SCOPE); }, [](void *fn) { return h9y_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9Y(0xafe510, 0x13ce674, 5), H9Y(0xbac0f0, 0x13d0644, 4), H9Y(0xb91c00, 0x13d01f8, 4), H9Y(0xa38fd0, 0x13428a4, 3), H9Y(0x64c060, 0x12f8050, 4), H9Y(0x64d250, 0x12f8060, 4), H9Y(0x64ea20, 0x12f8018, 4)};
#undef H9Y
#define DONE(AT, ...) Stub{AT, (void *)&h9j_done<AT __VA_OPT__(, ) __VA_ARGS__>}
#define MADE(AT, ...) Stub{AT, (void *)&h9i_made<AT __VA_OPT__(, ) __VA_ARGS__>}
        const std::vector<Stub> own = {
            DONE(0x63d060, U), MADE(0x63b780, U), MADE(0xb90d30, U), {0xb92850, (void *)h9x_choices_filled}, {0x6b1640, (void *)h9x_placed}, {0x6afaf0, (void *)h9x_sized},  MADE(0x583ef0, U, U, U, U), DONE(0x582a30, U), DONE(0x5f76f0),  DONE(0x83f800, U, U), DONE(0x6afc20), {0x839270, (void *)h9x_looked_at}, {0x8dd060, (void *)h9w_can_show}, {0x8dd470, (void *)&h9w_maker<0x8dd470, U, U, U>}, DONE(0x8dd6f0, U, U), {0x8dd190, (void *)h9w_kept_made}, DONE(0x800860), {0x4797b0, (void *)h9w_said}, DONE(0x8dd710), DONE(0x8dd380, U),  MADE(0x670380), MADE(0x62aca0, U), {0xa08bc0, (void *)&h9w_maker<0xa08bc0, U, U, U>}, DONE(0x644e90, U), {0x641440, (void *)h9x_selection}, {0x6a39d0, (void *)h9d_full_name}, MADE(0x641bd0, U, U),  {0x6af7e0, (void *)&h9d_named<0x6af7e0>}, {0x41c740, (void *)h9d_scope_name}, {0x403be0, (void *)h9d_with_mark}, {0x403bb0, (void *)h9d_joined}, DONE(0x441030), DONE(0xcd2b30, U), DONE(0x6af6c0, U), MADE(0x67be80, U, U), {0x6af710, (void *)&h6t<0x6af710, U, U>}, {0xbeca40, (void *)h9d_event}, {0xbecc10, (void *)&h6t<0xbecc10, U>}, {0xbec5e0, (void *)&h6t<0xbec5e0>}, MADE(0x6abd90), {0x619890, (void *)&h6t<0x619890, U>}, {0x65fb30, (void *)&h9w_maker<0x65fb30, U>}, DONE(0x6abd60, U, U), DONE(0x6b1330, U, U), DONE(0x6b0990),  DONE(0x7fade0, U, U), DONE(0x63c840, U, U), DONE(0x63ac10, U), DONE(0x63a8e0, U), {0x63a860, (void *)&h9l_real<0x63a860, U>}, MADE(0x6452f0, U, U, U, U),
            MADE(0x664b10, U, U), {0x6644d0, (void *)&h9w_maker<0x6644d0, U>}, DONE(0x6455c0, U), MADE(0x4224f0, U), MADE(0x6338d0, U), DONE(0x829520, U), DONE(0x6377d0, U, U),
            {0x5a19c0, (void *)h9x_no_track}, MADE(0x634ae0, U), DONE(0x63b400, U, U, U, U), DONE(0x632ef0, U), {0x631d30, (void *)h9l_has_page_kept},
            {0x6a2620, (void *)h9w_button}, {0x41cb90, (void *)h9d_picture}, {0x63b3d0, (void *)h9k_placed}, {0xbd14e0, (void *)h9h_tooltip}, {0x4b7940, (void *)h9f_in_scope},
            {0x49b9f0, (void *)h9d_missing}, {0x6ae070, (void *)h9f_tells},
            MADE(0x675be0, U, U), {0x6be770, (void *)h9d_money}, {0x4420e0, (void *)h9h_before}, {0x442120, (void *)h9h_both}, {0xb37de0, (void *)h9y_number},
            DONE(0x6b01e0, U, U), {0x708520, (void *)h9i_scenario}, {0x805700, (void *)h9f_handle}, {0xddcdb5, (void *)h9y_print}, {0x67be80, (void *)h9y_tick_button}, {0x7caea0, (void *)h9y_cached}, {0x783750, (void *)h9y_thing}, {0xa290d0, (void *)h9y_thing_name}, MADE(0x665af0, U), MADE(0x6aae60, U), MADE(0x64c060, U, U), MADE(0x7e2270, U, U), MADE(0x7e29b0, U), DONE(0x6a3120, U), MADE(0x6ab4e0, U, U), MADE(0x6a3540, U, U), MADE(0x69a280, U, U), MADE(0x7e2e60, U, U), DONE(0x6a2b80, U, U), DONE(0x6a9e50, U, U), {0x67b4f0, (void *)&h9d_text<0x67b4f0>}, MADE(0x6a43e0, U), DONE(0x6b0230, U, U), MADE(0x69f710), DONE(0xa37610), DONE(0xa371a0), DONE(0xa38ae0), {0x6ab2a0, (void *)h9y_text_part}, {0xb87790, (void *)h9y_animal_name}, MADE(0x6846f0, U, U), DONE(0x67a8c0, U), DONE(0x67a8a0, U), DONE(0x67b800, U, U), MADE(0xbab740, U), {0x805750, (void *)h9i_kept_object}, DONE(0x4a1950, U), {0xbcdfd0, (void *)h6_alloc},
            {0x41cab0, (void *)h9d_picture_text}, {0x410c90, (void *)h9c_ref_text}, {0xbd01c0, (void *)h9c_narrowed}, DONE(0x67b4b0, U, U), DONE(0x67a7a0, U), DONE(0x67b710, U, U, U, U, U, U, U),
            {0x6af7e0, (void *)h9y_named}};
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9y_all);
            quick(t);
        }
    }
#endif
