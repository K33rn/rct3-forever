// Hand-written batch 9za (forever/src/rewrite/hand9za.cpp): more windows, set up as hand9z.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9za_globals() {
    std::vector<uint32_t> v = h9z_all;
    for (U g : {0x134289cu, 0x1103b9cu, 0x13049ecu, 0x1342894u, 0x10f2058u, 0x10f2060u, 0x130bb1cu, 0x13428f4u, 0x12f83f0u, 0x10f20a8u, 0x12f9570u, 0x1302388u, 0x10ec9e8u, 0x13064d0u}) v.push_back(g);
    for (U k = 0; k < 6; k++) v.push_back(0x10ef154 + 4 * k), v.push_back(0x10ef170 + 4 * k), v.push_back(0x13427e0 + 0x1c * k);
    return v;
}
static const std::vector<uint32_t> h9za_all = h9za_globals();
static Result h9za_run(void *fn, U at, int arguments) {
    g_h9y_made_at = 0;
    Result got = h9z_run(fn, at, arguments);
    for (U g : h9za_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    for (U k = 0; k < 0x100; k++) got.i = got.i * 31 + arena<U>(0x7400)[k];
    return got;
}
// where a C text is in a text (0xBD0960): not there, or somewhere
static int __thiscall h9za_find(void *self, const char *what, U from) {
    dev_note(0xbd0960, h6_at(self)), h9c_note(0xbd0960, what), dev_note(0xbd0960, from);
    return dev_next() % 2 ? -1 : (int)(dev_next() % 9);
}
// every mark in a text replaced (0xCD23A0): which texts
static void __fastcall h9za_replace(H9cText **in, H9cText **mark, H9cText **by) {
    for (H9cText **t : {in, mark, by}) dev_note(0xcd23a0, h6_at(*t));
}
// some wide characters, or none
static U h9za_wide(Rng &r, U at) {
    if (!r.range(0, 3)) return 0;
    uint16_t *const w = arena<uint16_t>(at);
    const U n = r.range(0, 5);
    for (U k = 0; k < n; k++) w[k] = (uint16_t)(0x41 + r.range(0, 25));
    w[n] = 0;
    return (U)(uintptr_t)w;
}
// one of a list's items (0x591F40): staged
static U __thiscall h9za_list_item(void *self, U k) { dev_note(0x591f40, h6_at(self)), dev_note(0x591f40, k); return (U)(uintptr_t)arena<void>(0x7800 + 0x60 * (k % 4)); }
// a title made (0x6AB4E0): a blank text of a kind by its kind, a named one by its characters (the rest of its room is never filled)
static U *__thiscall h9za_title(U *self, U a, H9cText **name, const U *found, U look) {
    volatile U here = 0;
    const uintptr_t at = (uintptr_t)found, stack = (uintptr_t)&here;
    const bool kept = at - stack < 0x100000 || stack - at < 0x100000;
    const U text = !kept ? (U)at : found[0] == 0xf26530 ? 0x5a000000 | found[0] : h6_at((void *)(uintptr_t)found[2]);
    return h9i_made<0x6ab4e0, U, U>(self, a, name, text, look);
}
// a C text given to a part (0x67BB20), or none
static void __thiscall h9za_c_text(void *self, const char *t) {
    dev_note(0x67bb20, h6_at(self));
    if (t) h9c_note(0x67bb20, t);
    else dev_note(0x67bb20, 0xdead);
}
// the game's screens told (0x7BEA50), a picture checked there (0x431360), an array given room (0x745B10), a panel scaled (0xA455D0)
static void __cdecl h9za_screens() { dev_note(0x7bea50, 0); }
static void __fastcall h9za_checked(const U **found) { dev_note(0x431360, h6_at((void *)(uintptr_t)(*found)[2])); }
static void __thiscall h9za_room(U *self, U n) { dev_note(0x745b10, h6_at(self)), dev_note(0x745b10, n); self[0] = (U)(uintptr_t)arena<void>(0x6400); }
static void __thiscall h9za_scaled(void *self, U *out, const U *wanted) {
    dev_note(0xa455d0, h6_at(self)), dev_note(0xa455d0, wanted[0]), dev_note(0xa455d0, wanted[1]);
    out[0] = dev_next(), out[1] = dev_next();
}
static void *__thiscall h9za_keeper(void *self) { dev_note(0x74ebb0, h6_at(self)); return self; }   // (made with nothing given)
static void h9za_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9z_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0xa37a50: {
        // a name given or none; what it is on; the item (its kind: picture, name, flags, choices) and the stall (which choices it has)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7800), a[4] = A(0x7400);
        U *const item = arena<U>(0x7800), *const kind = arena<U>(0x7c00), *const stall = arena<U>(0x7400);
        item[0x9c / 4] = A(0x7c00);
        kind[0x14 / 4] = r.next(), kind[0xc / 4] = h9za_wide(r, 0x7d00), kind[0x28 / 4] = r.next();
        const U choices = r.range(0, 4);
        kind[0x5c / 4] = choices, kind[0x60 / 4] = A(0x7c80);
        for (U k = 0; k < choices; k++) {
            U *const choice = arena<U>(0x6400 + 0x20 * k), *const its = arena<U>(0x6600 + 0x50 * k);
            arena<U>(0x7c80)[k] = A(0x6400 + 0x20 * k);
            choice[0] = A(0x6600 + 0x50 * k), its[0x40 / 4] = h9i_held(0x6800 + 0x40 * k, r);
            choice[1] = h9za_wide(r, 0x6a00 + 0x20 * k);
        }
        const U had = r.range(0, 5);
        stall[0x108 / 4] = had;
        for (U i = 0; i < had; i++) stall[0xf0 / 4 + i] = choices && r.range(0, 3) ? A(0x6400 + 0x20 * r.range(0, choices - 1)) : r.next();
        h9h_give(0xf516dc, r.next()), h9h_give(0x13049ec, r.next()), h9h_give(0x1103b9c, r.range(0, 1));
        g_h9y_made_at = 0;
        break;
    }
    case 0xa34280: {
        // a name given or none; what it is on, its list of items (each with its name, text, picture and which is ticked)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7400);
        const U n = r.range(0, 4);
        arena<U>(0x7400)[0x220 / 4] = A(0x6400);
        for (U k = 0; k <= n; k++) arena<U>(0x6400 + 0x10 * k)[0] = k < n ? A(0x6400 + 0x10 * (k + 1)) : 0;
        for (U j = 0; j < 4; j++) {
            U *const item = arena<U>(0x7800 + 0x60 * j), *const its = arena<U>(0x7c00 + 0x10 * j);
            item[0x58 / 4] = A(0x7c00 + 0x10 * j), item[0x54 / 4] = r.range(0, 5);
            its[0] = A(0x6600 + 0x50 * j), arena<U>(0x6600 + 0x50 * j)[0x40 / 4] = h9i_held(0x6800 + 0x40 * j, r);
            its[1] = h9za_wide(r, 0x6a00 + 0x20 * j), its[2] = r.next();
        }
        for (U k = 0; k < 6; k++) {
            h9h_give(0x10ef154 + 4 * k, A(0x6e00 + 0x10 * k)), arena<U>(0x6e08 + 0x10 * k)[0] = r.next();
            h9h_give(0x10ef170 + 4 * k, A(0x6f00 + 0x10 * k)), arena<U>(0x6f08 + 0x10 * k)[0] = h9za_wide(r, 0x6d00 + 0x20 * k);
            h9h_give(0x13427e0 + 0x1c * k, r.next());
        }
        h9h_give(0x10f2058, r.next()), h9h_give(0x10f2060, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0xa46870: {
        // a name given or none; framed or not; the screen window (its sides) and the list the panel is linked into
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.range(0, 1) ? r.next() & 0xff : 0;
        float *const screen = arena<float>(0x7400);
        for (U k = 0; k < 4; k++) screen[0x7c / 4 + k] = (float)r.range(0, 3000) / (float)(1 + r.range(0, 6));
        h9h_give(0x12f83f0, A(0x7400)), h9h_give(0x10f20a8, A(0x6400)), arena<U>(0x6400)[0] = A(0x6410), arena<U>(0x6410)[1] = r.next();
        h9h_give(0x12f9570, r.next()), h9h_give(0x1302388, r.next()), h9h_give(0x10ec9e8, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0x7507d0:
        // a name given or none; the panel's sides
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        for (U k = 0; k < 4; k++) arena<float>(0x100 + 0x7c)[k] = (float)r.range(0, 3000) / (float)(1 + r.range(0, 6));
        g_h9y_made_at = 0;
        break;
    case 0x8417f0:
        // a name given or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        g_h9y_made_at = 0;
        break;
    }
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZA(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9za_set_up(r, AT, SCOPE); }, [](void *fn) { return h9za_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZA(0xa37a50, 0x134289c, 5), H9ZA(0xa34280, 0x1342894, 3), H9ZA(0x8417f0, 0x130bb1c, 2), H9ZA(0xa46870, 0x13428f4, 3), H9ZA(0x7507d0, 0x13064d0, 2)};
#undef H9ZA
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
            {0x6af7e0, (void *)h9y_named},
            MADE(0x64c950, U, U), MADE(0x7e2810, U), {0x772b50, (void *)h9z_as_guest}, MADE(0x64e550, U), MADE(0x7e3cf0, U, U), DONE(0x64b060, U), DONE(0x64b190, U), {0x773710, (void *)h9z_member}, {0x660e20, (void *)h9z_look}, {0x660d50, (void *)h9z_list_long},
            {0x772c00, (void *)h9z_group_object}, MADE(0x660ad0), DONE(0x646880, U), {0x49b9f0, (void *)h9d_missing}, DONE(0x668de0, U), {0x40f730, (void *)h9z_let_go}, MADE(0xa2f460, U), MADE(0xa38fd0, U),
            MADE(0x6a2620, U, U), DONE(0x6a22a0, U), DONE(0x67b3c0, U, U), DONE(0x6ad0b0, U), MADE(0xa2ede0, U, U), {0x593500, (void *)h9z_item}, {0xa30980, (void *)h9z_item_name}, DONE(0xa301e0),
            {0xa2eb70, (void *)&h6t<0xa2eb70, U, U, U>}, MADE(0x6846f0, U, U), MADE(0x6a8d00, U), DONE(0x6a8350, U, U, U), DONE(0x6a8380, U),
            DONE(0x6a7910, U, U), DONE(0xa2de90), MADE(0x65b7f0, U, U, U), {0x65cb80, (void *)&h6t<0x65cb80, U, U>}, {0x65b4f0, (void *)h9z_room},
            DONE(0x67a8c0, U), {0x6a2620, (void *)h9z_button}, {0x6ab4e0, (void *)h9z_title}, {0xcd23d0, (void *)h9h_number}, {0xbd0520, (void *)h9c_no_bytes},
            DONE(0xa35f80), {0xbd0960, (void *)h9za_find}, {0xcd23a0, (void *)h9za_replace}, {0x591f40, (void *)h9za_list_item}, DONE(0x67a580, U), {0x6ab4e0, (void *)h9za_title},
            {0x65a2d0, (void *)&h9i_made<0x65a2d0>}, DONE(0x6a82d0, U, U, U), DONE(0x6a7920, U, U), DONE(0x6a8300, U), {0x67bb20, (void *)h9za_c_text}, DONE(0x659d10, U), MADE(0xa465e0, U, U, U),
            MADE(0xa46870, U), {0x74ebb0, (void *)h9za_keeper}, MADE(0x7473b0, U, U), MADE(0x749dc0, U), DONE(0x6a5e20, U, U, U), {0x7bea50, (void *)h9za_screens}, {0x431360, (void *)h9za_checked},
            {0x745b10, (void *)h9za_room}, {0xa455d0, (void *)h9za_scaled}, DONE(0x7485b0), DONE(0x74e710, U)};
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9za_all);
            quick(t);
        }
    }
#endif
