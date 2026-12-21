// Hand-written batch 9zc (forever/src/rewrite/hand9zc.cpp): more windows, set up as hand9zb.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zc_globals() {
    std::vector<uint32_t> v = h9zb_all;
    for (U g : {0x1313bfcu, 0x13ce6e4u, 0x1305dd8u, 0x13d0618u, 0x13ce934u, 0x1106dd4u, 0x12f51ccu, 0x12f83f8u, 0x1304228u, 0x10f2ec0u, 0x13069b4u, 0x10ef938u, 0x134149cu}) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zc_all = h9zc_globals();
static Result h9zc_run(void *fn, U at, int arguments) {
    g_h9y_made_at = 0;
    Result got;
    if (arguments == 7) {
        const U *n = arena<U>(0x3000), *a = arena<U>(0x60);
        for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
        got = Result{((U(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3], a[4], a[5], a[6])};
        for (U k = 0; k < 0x300; k++) got.i = got.i * 31 + arena<U>(0x7800)[k];
    } else if (arguments == 8) {
        const U *n = arena<U>(0x3000), *a = arena<U>(0x60);
        for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
        got = Result{((U(__thiscall *)(void *, U, U, U, U, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7])};
        for (U k = 0; k < 0x300; k++) got.i = got.i * 31 + arena<U>(0x7800)[k];
    } else got = h9zb_run(fn, at, arguments);
    for (U g : {0x1313bfcu, 0x13ce6e4u, 0x1305dd8u, 0x13d0618u, 0x13ce934u, 0x1106dd4u, 0x12f51ccu, 0x12f83f8u, 0x1304228u, 0x10f2ec0u, 0x13069b4u, 0x10ef938u, 0x134149cu}) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
// the game's printing (0xDDCDB5) of one whole number
static int __cdecl h9zc_print_number(char *to, const char *format, U v) {
    h9c_note(0xddcdb5, format), dev_note(0xddcdb5, v);
    const uint32_t digits = dev_next() % 8;
    for (uint32_t k = 0; k < digits; k++) to[k] = (char)(0x20 + dev_next() % 0xdf);
    to[digits] = 0;
    return (int)digits;
}
// a wide text staged at an arena place, or none
static U h9zc_wide(Rng &r, U at) {
    if (!r.range(0, 3)) return 0;
    uint16_t *const w = arena<uint16_t>(at);
    const U n = r.range(0, 6);
    for (U k = 0; k < n; k++) w[k] = (uint16_t)('a' + r.range(0, 25));
    w[n] = 0;
    return (U)(uintptr_t)w;
}
// a kind of animal's picture (0xB93330) and name (0xB93490); the kind's hearers told of a button (0xB329F0), which may hear a text
static U __thiscall h9zc_species_picture(void *self) { dev_note(0xb93330, h6_at(self)); return dev_next() % 2 ? dev_next() : 0; }
static H9cText **__thiscall h9zc_species_name(void *self, H9cText **out) { dev_note(0xb93490, h6_at(self)); *out = h9c_new(true); return out; }
static void __thiscall h9zc_hearers(void *self, U *heard_by) {
    dev_note(0xb329f0, h6_at(self)), dev_note(0xb329f0, heard_by[0]);
    if (dev_next() % 2) heard_by[0x24 / 4] = (U)(uintptr_t)h9c_new(true);
}
// a file list made (0x6A9260): whether it is one way is a byte (the rest of its word is whatever was there)
static U *__thiscall h9zc_file_list(U *self, U a, H9cText **name, U yes, U where, H9cText **match, U more) {
    h9i_made<0x6a9260, U, U>(self, a, name, yes & 0xff, where);
    h9c_note(0x6a9260, *match), dev_note(0x6a9260, more);
    self[0x194 / 4] = (U)(uintptr_t)h9c_new(true);
    return self;
}
// a name looked up (0x4040F0) in the game's table or one of the caller's own (on its stack, so not noted by where it is)
static uint32_t *__thiscall h9zc_named(uint32_t *ref, const char *name, uint32_t table, uint32_t flag) {
    h9c_note(0x4040f0, name), dev_note(0x4040f0, table > 0x1000000 && table < 0x1400000 ? table : 0), dev_note(0x4040f0, flag);
    h9c_refer(ref, false);
    return ref;
}
// the game's music (0x5435A0)
static void *__cdecl h9zc_music() { dev_note(0x5435a0, 0); return arena<void>(0x6f00); }
// a key of the desktop's made (0x6B3A70: by a key combination) or another kind (0x6B3390), which has two settings of its own
static void __thiscall h9zc_key(U *self, const char *file, U line, U none, U owner, U a, U b, U c, U none2, const U *keys) {
    dev_note(0x6b3a70, h6_at(self)), h9c_note(0x6b3a70, file);
    for (U v : {line, none, owner, a, b, c, none2, keys[0]}) dev_note(0x6b3a70, v);
    self[0x50 / 4] = dev_next(), self[0x58 / 4] = dev_next();
}
static void __thiscall h9zc_other_key(U *self, U none, U owner, U combination) {
    for (U v : {h6_at(self), none, owner, combination}) dev_note(0x6b3390, v);
    self[0x50 / 4] = dev_next() % 4 ? dev_next() : 0x7f800001, self[0x58 / 4] = dev_next();   // (now and then a signalling NaN)
}
// a page added to the guests summary (0x7873D0): which, and its name given as a text of its own
static void __thiscall h9zc_page(void *self, U k, H9cText *called) { dev_note(0x7873d0, h6_at(self)), h9c_note(0x7873d0, called), dev_note(0x7873d0, k); }
static void h9zc_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zb_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0x8ce120:
        // a name given or none; on, what, shown; how many (up to 12); the value
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = r.next(), a[4] = r.next(), a[5] = r.range(0, 13), a[6] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0xb0f1e0: {
        // a name given or none; the thing (what it says of itself, its price, its name, its picture); the value; the list it joins
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x6e00), a[3] = r.next();
        U *const thing = arena<U>(0x6e00), *const about = arena<U>(0x6f00);
        thing[0x48 / 4] = A(0x6f00);
        about[0x38 / 4] = r.range(0, 2) ? r.next() : 0, about[0x54 / 4] = h9zc_wide(r, 0x7000), about[0x1c / 4] = r.next(), about[0x3c / 4] = h9zc_wide(r, 0x7040);
        arena<U>(0x1780)[0x20 / 4] = A(0x1800), arena<U>(0x1800)[0] = A(0x1810), arena<U>(0x1810)[0] = r.next(), arena<U>(0x1810)[1] = r.next();
        h9h_give(0x1305dd8, r.range(0, 2)), h9h_give(0x12fdef4, r.next()), h9h_give(0x12fc0c4, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0xba89a0:
        // a name given or none; the kind; the value; the list it joins; the hearers
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x6e00), a[3] = r.next();
        arena<U>(0x1780)[0x20 / 4] = A(0x1800), arena<U>(0x1800)[0] = A(0x1810), arena<U>(0x1810)[0] = r.next(), arena<U>(0x1810)[1] = r.next();
        h9h_give(0x13ce934, A(0x6f00)), h9h_give(0x12fdef4, r.next()), h9h_give(0x12fc0c4, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x45bb70:
        // a name given or none; where; the kind (a text); what; how (often 1); the file chosen (a text); more
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next();
        a[3] = A(0x6d00), arena<U>(0x6d00)[0] = h9i_held(0x6d40, r), a[4] = r.next(), a[5] = r.range(0, 2) ? 1 : r.next();
        a[6] = A(0x6e00), arena<U>(0x6e00)[0] = h9i_held(0x6e40, r), a[7] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x53bf80:
        // a name given or none; the ride
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x681360:
        // a name given or none; the game's cursor picture (its height a float)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9h_give(0x1304228, A(0x6f00)), arena<U>(0x6f00)[3] = A(0x6f40), h9zb_real(0x10f2ec0, r);
        {
            const float v = (float)r.range(0, 300) / (float)(1 + r.range(0, 6));
            memcpy(arena<U>(0x6f40) + 3, &v, 4);
        }
        h9h_give(0x10ec9e8, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x787810:
        // a name given or none; the screen
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9h_give(0x12f83f0, A(0x6f00)), h9h_give(0x10ef938, r.next()), h9h_give(0x10ec9e8, r.next());
        for (U k = 0; k < 4; k++) {
            const float v = h9g_number();
            memcpy(arena<U>(0x6f00 + 0x7c) + k, &v, 4);
        }
        g_h9y_made_at = 0;
        break;
    case 0x9c37a0:
        // a name given or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        g_h9y_made_at = 0;
        break;
    }
    (void)A, (void)a;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZC(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zc_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zc_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZC(0x8ce120, 0x1313bfc, 7), H9ZC(0xb0f1e0, 0x13ce6e4, 4), H9ZC(0xba89a0, 0x13d0618, 4), H9ZC(0x45bb70, 0x1106dd4, 8), H9ZC(0x53bf80, 0x12f51cc, 3), H9ZC(0x681360, 0x12f83f8, 2), H9ZC(0x787810, 0x13069b4, 2), H9ZC(0x9c37a0, 0x134149c, 2)};
#undef H9ZC
#define DONE(AT, ...) Stub{AT, (void *)&h9j_done<AT __VA_OPT__(, ) __VA_ARGS__>}
#define MADE(AT, ...) Stub{AT, (void *)&h9i_made<AT __VA_OPT__(, ) __VA_ARGS__>}
        std::vector<Stub> own = {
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
            {0x745b10, (void *)h9za_room}, {0xa455d0, (void *)h9za_scaled}, DONE(0x7485b0), DONE(0x74e710, U),
            MADE(0x6869f0), MADE(0x63ffd0, U), MADE(0x68b1a0, U), MADE(0x687f30),
            MADE(0x5f7c50, U, U, U), {0xbd1940, (void *)h9d_id}, {0xbd34e0, (void *)h9zb_key},
            {0x453630, (void *)h9zb_language}, {0xbce970, (void *)h9zb_compared}, {0x6019f0, (void *)h9zb_pages_size}, DONE(0x60ab70),
            MADE(0x679fb0, U), {0xbe7450, (void *)h9zb_sides}, DONE(0x679450),
            {0x672520, (void *)h9zb_row}, {0x672380, (void *)h9zb_thing_name}, {0xbcec90, (void *)h9zb_starts},
            {0xc1a8c0, (void *)h9zb_now}, MADE(0x6aae60, U), MADE(0x68e950, U),
            {0x6ef4f0, (void *)h9zb_slots}, {0x6ef460, (void *)h9zb_taken}, DONE(0x6edeb0)};
        own.push_back({0x805700, (void *)h9f_handle}), own.push_back({0x6c1da0, (void *)&h6c<0x6c1da0>}), own.push_back({0x6be770, (void *)h9d_money});
        own.push_back({0xb93330, (void *)h9zc_species_picture}), own.push_back({0xb93490, (void *)h9zc_species_name}), own.push_back({0xb329f0, (void *)h9zc_hearers});
        own.push_back({0x6b3a70, (void *)h9zc_key}), own.push_back({0x6b3390, (void *)h9zc_other_key}), own.push_back(MADE(0x690c90)),
            own.push_back(DONE(0x690b70, U, U)), own.push_back(DONE(0x6b0740));
        own.push_back(MADE(0x63a3a0, U)), own.push_back({0x7873d0, (void *)h9zc_page}), own.push_back(DONE(0x7875d0, U));
        own.push_back(MADE(0x67dac0, U)), own.push_back(DONE(0x67a8e0, U));
        own.push_back({0x6a9260, (void *)h9zc_file_list}), own.push_back({0x800250, (void *)&h6t<0x800250>});
        std::vector<Stub> own_numbers = own;
        own_numbers.push_back({0xddcdb5, (void *)h9zc_print_number});
        std::vector<Stub> own_tables = own;
        for (const Stub &o : std::initializer_list<Stub>{{0x4040f0, (void *)h9zc_named}, {0xbd1880, (void *)h9c_ref_end}, {0x5435a0, (void *)h9zc_music},
                                                         DONE(0x53c770, U), {0xbdbd90, (void *)&h6t<0xbdbd90>}, {0xbd99e0, (void *)&h6t<0xbd99e0>},
                                                         {0xbd1550, (void *)&h6t<0xbd1550>}})
            own_tables.push_back(o);
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : (c.at == 0x8ce120 ? own_numbers : c.at == 0x53bf80 ? own_tables : own))
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zc_all);
            quick(t);
        }
    }
#endif
