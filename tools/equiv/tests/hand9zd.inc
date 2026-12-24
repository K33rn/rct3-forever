// Hand-written batch 9zd (forever/src/rewrite/hand9zd.cpp): more windows, set up as hand9zc.inc's are.
#if EQUIV_PART == 1
// hand9zc's stand-ins, and those of this batch
static std::vector<std::pair<uint32_t, void *>> h9zd_stubs() {
    using Stub = std::pair<uint32_t, void *>;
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
#undef DONE
#undef MADE
    return own;
}
static std::vector<uint32_t> h9zd_globals() {
    std::vector<uint32_t> v = h9zc_all;
    for (U g : {0x134139cu, 0x12f54b0u, 0x12f570cu, 0x1310fa8u, 0x1310f9cu, 0x1306a74u, 0x130654cu, 0x1302facu, 0x13413a4u, 0x1341290u, 0x12f0020u, 0x1305dc0u, 0x1305db0u, 0x10ef368u, 0x13413bcu, 0x13413e8u, 0x12f57dcu, 0x10eea80u, 0x1342978u, 0x10f20b0u, 0x1341498u, 0x1341494u}) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zd_all = h9zd_globals();
static Result h9zd_run(void *fn, U at, int arguments) {
    Result got = h9zc_run(fn, at, arguments);
    for (U g : h9zd_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
// what the game's pictures read from (0x8FC950: the stream at their +0x1C, copied into the room given)
static U *__thiscall h9zd_pictures_stream(void *self, U *into) { dev_note(0x8fc950, h6_at(self)), into[2] = dev_next(), into[13] = 0xf11e; return into; }
// a thing found by name (0x403F30) in a stream on the caller's stack (so noted by what it holds, not where it is)
static U *__thiscall h9zd_found(U *self, const char *name, const U *in, U a) {
    h9c_note(0x403f30, name), dev_note(0x403f30, in[2]), dev_note(0x403f30, a);
    self[2] = dev_next();
    return self;
}
// one of an owner's things (0x591DD0: staged at 0x7000 on), a row made for one (0x597FB0), the size of what a panel holds (0x5FD4B0)
static void *__thiscall h9zd_thing(void *self, int32_t k) { dev_note(0x591dd0, h6_at(self)), dev_note(0x591dd0, (U)k); return arena<void>(0x7000 + 0x100 * (k & 3)); }
static void *__stdcall h9zd_row(const H9cText **text, U zero, void *thing) {
    h9c_note(0x597fb0, *text), dev_note(0x597fb0, zero), dev_note(0x597fb0, h6_at(thing));
    return dev_take(0x100);
}
static float *__thiscall h9zd_held_size(void *self, float *room) {
    dev_note(0x5fd4b0, h6_at(self));
    room[0] = (float)(dev_next() % 900) / 7.0f, room[1] = (float)(dev_next() % 700) / 3.0f;
    return room;
}
// an object's table of its kinds (its own function 1): staged at 0x74C0, or none
static void *__thiscall h9zd_kinds(void *self) { dev_note(0x7400, h6_at(self)); return dev_next() % 4 ? arena<void>(0x74c0) : nullptr; }
// what a control shows (its own function 0xF4), the game's tunes: how many (0x53C790) and one's name (0x53DD80)
static float *__thiscall h9zd_shows(void *self, float *room) {
    dev_note(0xf4, h6_at(self));
    room[0] = h9g_number(), room[1] = h9g_number();
    return room;
}
static int32_t __thiscall h9zd_tunes(void *self) { dev_note(0x53c790, h6_at(self)); return (int32_t)(dev_next() % 5); }
static H9cText **__thiscall h9zd_tune(void *self, H9cText **out, int32_t k) { dev_note(0x53dd80, h6_at(self)), dev_note(0x53dd80, (U)k); *out = h9c_new(true); return out; }
// a ride's music list made (0x53BF80), with a text in each of its rows
static U *__thiscall h9zd_music_list(U *self, U a, H9cText **name, U told) {
    h9i_made<0x53bf80, U>(self, a, name, told);
    U *const rows = (U *)dev_take(0x20);
    for (U k = 0; k < 8; k++) rows[k] = (U)(uintptr_t)h9c_new(true);
    self[0x2cc / 4] = (U)(uintptr_t)rows;
    return self;
}
// a thing's name (its own function 2), a kind's look (its own function 3: none now and then)
static H9cText **__thiscall h9zd_thing_called(void *self, H9cText **out) { dev_note(0x7208, h6_at(self)); *out = h9c_new(true); return out; }
static U __thiscall h9zd_look(void *self, U a) { dev_note(0x740c, h6_at(self)), dev_note(0x740c, a); return dev_next() % 3 ? dev_next() : 0; }
// the finances' figures made (0x6BBAE0): a part at +4 with its own function 1 (told the tabs' choice)
static void __thiscall h9zd_told(void *self, U what) { dev_note(0x6bbae4, h6_at(self)), dev_note(0x6bbae4, what); }
static void *g_h9zd_told[4] = {nullptr, (void *)h9zd_told, nullptr, nullptr};
static U *__thiscall h9zd_figures(U *self, U a, H9cText **name, U title) {
    h9i_made<0x6bbae0, U>(self, a, name, title);
    self[1] = (U)(uintptr_t)g_h9zd_told;
    return self;
}
// a key of a window's (0x6B2FF0): made in a file at a line, for an owner, by two key combinations
static void __thiscall h9zd_key(U *self, const char *file, U line, U none, U owner, const U *a, const U *b) {
    dev_note(0x6b2ff0, h6_at(self)), h9c_note(0x6b2ff0, file);
    for (U v : {line, none, owner, a[0], b[0]}) dev_note(0x6b2ff0, v);
    self[0x50 / 4] = dev_next(), self[0x58 / 4] = dev_next();
}
// the credits made (0x621BD0), given a text
static U *__thiscall h9zd_credits(U *self, U a, H9cText **name, U title, H9cText **text) {
    h9i_made<0x621bd0, U>(self, a, name, title), h9c_note(0x621bd0, *text);
    return self;
}
// an empty reference made (0xBD1550, on the caller's stack), a place in a card (0xA457A0)
static U *__thiscall h9zd_empty_reference(U *self) { dev_note(0xbd1550, 0), self[2] = dev_next(); return self; }
static float *__thiscall h9zd_place(void *self, float *at, U a, U b, U c) {
    for (U v : {h6_at(self), a, b, c}) dev_note(0xa457a0, v);
    at[0] = h9g_number(), at[1] = h9g_number();
    return at;
}
static void h9zd_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zc_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0x999ac0:
        // a name given or none; the show; the value
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x5981e0: {
        // a name given or none; the owner (its chain of things: up to 4) and their names; each row's height and the gap
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x6e00);
        const U n = r.range(0, 4);
        arena<U>(0x6e00 + 0x208)[0] = A(0x6f00);
        for (U k = 0; k <= n; k++) arena<U>(0x6f00 + 8 * k)[0] = k < n ? A(0x6f00 + 8 * (k + 1)) : 0;
        for (U k = 0; k < 4; k++) {
            arena<U>(0x7000 + 0x100 * k + 0x9c)[0] = A(0x7600 + 0x20 * k);
            arena<U>(0x7600 + 0x20 * k + 0x10)[0] = h9zc_wide(r, 0x7700 + 0x20 * k), arena<U>(0x7600 + 0x20 * k + 0xc)[0] = h9zc_wide(r, 0x7710 + 0x20 * k);
        }
        const float high = (float)r.range(0, 300) / (float)(1 + r.range(0, 6)), gap = (float)r.range(0, 30) / (float)(1 + r.range(0, 6));
        memcpy(&a[3], &high, 4), memcpy(&a[4], &gap, 4);
        for (U k = 0; k < 4; k++) arena<float>(0x100 + 0x7c)[k] = (float)r.range(0, 3000) / (float)(1 + r.range(0, 6));
        g_h9y_made_at = 0;
        break;
    }
    case 0x88a5f0:
        // a name given or none; the owner (its version, tracks and their bytes); the value; the top; whether wide
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x6e00), a[3] = r.next(), a[4] = r.next();
        arena<U>(0x6e00 + 8)[0] = r.range(0, 1) ? r.next() : r.next() & 0xffff, arena<U>(0x6e00 + 0x70)[0] = r.range(0, 4);
        arena<U>(0x6e00 + 0x74)[0] = r.next(), arena<U>(0x6e00 + 0xd4)[0] = r.next();
        *(volatile uint8_t *)0x1310f9c = (uint8_t)r.range(0, 1);
        g_h9y_made_at = 0;
        break;
    case 0x789e20: {
        // the thing (its handle's object: none, or one with a table of kinds and a group member's two colours); which; the scope; a name or none
        const U in = a[0];
        a[0] = A(0x7300), a[1] = r.next(), a[2] = in, a[3] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        arena<U>(0x1780 + 0xc)[0] = r.range(0, 3) ? A(0x7400) : 0;
        arena<U>(0x7400)[0] = A(0x7480), arena<void *>(0x7480)[1] = (void *)h9zd_kinds;
        arena<U>(0x74c0 + 0x14)[0] = A(0x7500), arena<U>(0x74c0 + 0x18)[0] = r.range(0, 3);
        for (U k = 0; k < 3; k++) arena<U>(0x7500)[k] = r.range(0, 3) ? A(0x7540) : 0;
        arena<U>(0x7540 + 0x10)[0] = 0x10 * r.range(0, 1);
        for (U k = 0; k < 0x10; k++) arena<uint8_t>(0x7400 + 0x120)[k] = (uint8_t)r.next();
        h9h_give(0x130654c, r.range(0, 3)), h9h_give(0x1302fac, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0x99a900:
        // a name given or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        g_h9h_calls[0xf4 / 4] = (void *)h9zd_shows;
        g_h9y_made_at = 0;
        break;
    case 0x97fa40:
        // a name given or none; the thing (its name, its object: none, or one with a table of kinds and a look; its hearers); the list
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300), a[3] = A(0x7380);
        arena<U>(0x7300)[0] = A(0x7200), arena<void *>(0x7200)[2] = (void *)h9zd_thing_called;
        arena<U>(0x7300 + 0x48)[0] = r.range(0, 3) ? A(0x7400) : 0, arena<U>(0x7300 + 0x58)[0] = A(0x7600);
        arena<U>(0x7600)[0] = A(0x7610), arena<U>(0x7600)[1] = A(0x7610), arena<U>(0x7610)[0] = A(0x7600), arena<U>(0x7610)[1] = A(0x7600);
        arena<U>(0x7400)[0] = A(0x7480), arena<U>(0x7410)[0] = A(0x7480), arena<void *>(0x7480)[1] = (void *)h9zd_kinds, arena<void *>(0x7480)[3] = (void *)h9zd_look;
        arena<U>(0x74c0 + 0x14)[0] = A(0x7500), arena<U>(0x74c0 + 0x18)[0] = r.range(0, 3);
        for (U k = 0; k < 3; k++) arena<U>(0x7500)[k] = r.range(0, 3) ? A(0x7540) : 0;
        arena<U>(0x7540 + 0x10)[0] = 0x10 * r.range(0, 1);
        h9h_give(0x12f0020, r.range(0, 3));
        g_h9y_made_at = 0;
        break;
    case 0x6b9270:
        // a name given or none; the finances window before (or none); the title's look
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9h_give(0x1305db0, r.range(0, 2) ? A(0x7300) : 0), arena<U>(0x7300)[0] = (U)(uintptr_t)g_h9h_calls, h9h_give(0x10ef368, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x99da30:
        // a name given or none; the part (a table of kinds; its kind); the value
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7400), a[3] = r.next();
        arena<U>(0x7400)[0] = A(0x7480), arena<U>(0x7410)[0] = A(0x7480), arena<void *>(0x7480)[1] = (void *)h9zd_kinds;
        arena<U>(0x74c0 + 0x14)[0] = A(0x7500), arena<U>(0x74c0 + 0x18)[0] = r.range(0, 3);
        for (U k = 0; k < 3; k++) arena<U>(0x7500)[k] = r.range(0, 3) ? A(0x7540) : 0;
        arena<U>(0x7540 + 0x10)[0] = 0x10 * r.range(0, 1), arena<U>(0x7400 + 0xf0)[0] = r.range(0, 4);
        h9h_give(0x13413e8, r.range(0, 3));
        g_h9y_made_at = 0;
        break;
    case 0x6236e0:
        // a name given or none; the title's look
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), h9h_give(0x10eea80, r.next());
        for (U k = 0; k < 4; k++) arena<float>(0x100 + 0x7c)[k] = (float)r.range(0, 3000) / (float)(1 + r.range(0, 6));
        g_h9y_made_at = 0;
        break;
    case 0xa5a0e0:
        // a name given or none; the tutorial; the button's look
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), h9h_give(0x10f20b0, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x9c2f50:
        // a name given or none; the particle pictures (0x477680's: up to 25)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        arena<U>(0x7800 + 0xa0)[0] = A(0x7a00), arena<U>(0x7800 + 0xa4)[0] = r.range(0, 1) ? r.range(0, 25) : r.range(0, 3);
        for (U k = 0; k < 25; k++) arena<U>(0x7a00)[k] = r.next();
        h9h_give(0x1341494, A(0x1d40));
        g_h9y_made_at = 0;
        break;
    case 0x608130:
        // a name given or none; which
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), h9h_give(0x10ec9e8, r.next());
        for (U k = 0; k < 4; k++) arena<float>(0x100 + 0x7c)[k] = (float)r.range(0, 3000) / (float)(1 + r.range(0, 6));
        g_h9y_made_at = 0;
        break;
    }
    (void)A, (void)a;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZD(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zd_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zd_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZD(0x999ac0, 0x134139c, 4), H9ZD(0x5981e0, 0x12f54b0, 5), H9ZD(0x608130, 0x12f570c, 3), H9ZD(0x88a5f0, 0x1310fa8, 5), H9ZD(0x789e20, 0x1306a74, 4), H9ZD(0x99a900, 0x13413a4, 2), H9ZD(0x97fa40, 0x1341290, 4), H9ZD(0x6b9270, 0x1305dc0, 2), H9ZD(0x99da30, 0x13413bc, 4), H9ZD(0x6236e0, 0x12f57dc, 2), H9ZD(0xa5a0e0, 0x1342978, 3), H9ZD(0x9c2f50, 0x1341498, 2)};
#undef H9ZD
        std::vector<Stub> own = h9zd_stubs();
        for (const Stub &o : std::initializer_list<Stub>{{0x477680, (void *)h9i_pictures}, {0x8fc950, (void *)h9zd_pictures_stream}, {0x403f30, (void *)h9zd_found},
                                                         {0xbd99e0, (void *)h9k_stream_gone}, {0x805750, (void *)h9i_kept_object},
                                                         {0x591dd0, (void *)h9zd_thing}, {0x597fb0, (void *)h9zd_row}, {0x5fd4b0, (void *)h9zd_held_size}, Stub{0x6a3e90, (void *)&h9j_done<0x6a3e90>},
                                                         Stub{0x8883a0, (void *)&h9i_made<0x8883a0, U, U, U, U, U>},
                                                         Stub{0x6b0230, (void *)&h9j_done<0x6b0230, U, U>}, Stub{0x7897e0, (void *)&h9j_done<0x7897e0, U>},
                                                         Stub{0x53bf80, (void *)h9zd_music_list}, Stub{0x5435a0, (void *)h9zc_music}, Stub{0x53c790, (void *)h9zd_tunes}, Stub{0x53dd80, (void *)h9zd_tune},
                                                         Stub{0x6a0b20, (void *)&h9j_done<0x6a0b20, U>}, Stub{0x6a0560, (void *)&h9j_done<0x6a0560>}, Stub{0x6a0040, (void *)&h9j_done<0x6a0040, U>},
                                                         Stub{0x97e050, (void *)&h9j_done<0x97e050, U>},
                                                         Stub{0x4040f0, (void *)h9zc_named}, Stub{0xbd1880, (void *)h9c_ref_end}, Stub{0x6bbae0, (void *)h9zd_figures},
                                                         Stub{0x6149d0, (void *)&h9i_made<0x6149d0, U, U, U, U, U>}, Stub{0x6b8d60, (void *)&h9i_made<0x6b8d60, U, U, U>},
                                                         Stub{0x6b2ff0, (void *)h9zd_key}, Stub{0x99c070, (void *)&h9j_done<0x99c070>},
                                                         Stub{0x623090, (void *)h9zd_figures}, Stub{0x621bd0, (void *)h9zd_credits}, Stub{0x622bf0, (void *)&h9i_made<0x622bf0, U, U, U>},
                                                         Stub{0xbd1550, (void *)h9zd_empty_reference}, Stub{0xa457a0, (void *)h9zd_place}, Stub{0xa47190, (void *)&h9j_done<0xa47190, U, U, U, U, U, U>},
                                                         Stub{0xa59430, (void *)&h9j_done<0xa59430>}, Stub{0xa58e80, (void *)&h9j_done<0xa58e80>}})
            own.push_back(o);
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zd_all);
            quick(t);
        }
    }
#endif
