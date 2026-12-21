// Hand-written batch 9zb (forever/src/rewrite/hand9zb.cpp): more windows, set up as hand9za.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zb_globals() {
    std::vector<uint32_t> v = h9za_all;
    for (U g : {0x12f8470u, 0x10eeda8u, 0x10eedacu, 0x12f8460u, 0x10eed94u, 0x130b630u, 0x130b62cu, 0x12f5718u, 0x10edb98u, 0x10ed820u, 0x12f4618u, 0x1313c0cu, 0x1339fb4u, 0x12fdef4u, 0x12fc0c4u, 0x1341420u, 0x12f81b0u, 0x1106e38u, 0x1300d54u, 0x12fefccu, 0x12f8428u, 0x13060f4u, 0x13060fcu, 0x13060f0u, 0x1303914u}) v.push_back(g);
    for (U k = 0; k < 3; k++) v.push_back(0x10ef5a8 + 4 * k), v.push_back(0x10ef5b4 + 4 * k);
    return v;
}
static const std::vector<uint32_t> h9zb_all = h9zb_globals();
static Result h9zb_run(void *fn, U at, int arguments) {
    g_h9y_made_at = 0;
    Result got;
    if (arguments == 11) {
        const U *n = arena<U>(0x3000), *a = arena<U>(0x60);
        for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
        got = Result{((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10])};
        for (U k = 0; k < 0x300; k++) got.i = got.i * 31 + arena<U>(0x7800)[k];
    } else if (arguments == 6) {
        const U *n = arena<U>(0x3000), *a = arena<U>(0x60);
        for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
        got = Result{((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3], a[4], a[5])};
        for (U k = 0; k < 0x300; k++) got.i = got.i * 31 + arena<U>(0x7800)[k];
    } else got = h9za_run(fn, at, arguments);
    for (U g : h9zb_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
// a float staged in a global, some way between two
static void h9zb_real(U global, Rng &r) {
    const float v = (float)r.range(0, 3000) / (float)(1 + r.range(0, 6));
    U bits;
    memcpy(&bits, &v, 4);
    h9h_give(global, bits);
}
// a key added to a set (0xBD34E0): which set, the key made
static void __thiscall h9zb_key(void *self, const U *made) { dev_note(0xbd34e0, h6_at(self)), dev_note(0xbd34e0, made[0]); }
// the game's language (0x453630), two texts compared (0xBCE970: the same now and then), a window's pages' size (0x6019F0)
static H9cText **__thiscall h9zb_language(H9cText **out) { dev_note(0x453630, 0); *out = h9c_new(true); return out; }
static int __thiscall h9zb_compared(const H9cText **self, const H9cText **with) {
    h9c_note(0xbce970, *self), h9c_note(0xbce970, *with);
    return dev_next() % 3 ? (int)(dev_next() % 5) - 2 : 0;
}
static float *__thiscall h9zb_pages_size(void *self, float *room) {
    dev_note(0x6019f0, h6_at(self));
    room[0] = (float)(dev_next() % 900) / 7.0f, room[1] = (float)(dev_next() % 700) / 3.0f;
    return room;
}
// a part's sides set (0xBE7450)
static void __thiscall h9zb_sides(void *self, const U *sides) {
    dev_note(0xbe7450, h6_at(self));
    for (int k = 0; k < 4; k++) dev_note(0xbe7450, sides[k]);
}
// a few letters, at an arena place
static U h9zb_name(Rng &r, U at) {
    char *const c = arena<char>(at);
    const U n = r.range(1, 6);
    for (U k = 0; k < n; k++) c[k] = (char)('a' + r.range(0, 25));
    c[n] = 0;
    return (U)(uintptr_t)c;
}
// a file's name, made of letters, folders' marks and dots, held by someone (a text of 0x50 at an arena place)
static U h9zb_file(U at, Rng &r) {
    U *t = arena<U>(at);
    const char marks[] = "ab/\\.";
    t[0] = r.range(1, 2), t[1] = r.range(0, 14), t[2] = 0x1f, t[3] = (U)(uintptr_t)arena<void>(at + 0x10);
    for (U k = 0; k <= t[1]; k++) arena<uint16_t>(at + 0x10)[k] = k < t[1] ? (uint16_t)marks[r.range(0, 4)] : 0;
    return (U)(uintptr_t)t;
}
// the game's name for a thing (0x672380), a text's start compared (0xBCEC90: found now and then)
static H9cText **__thiscall h9zb_thing_name(void *self, H9cText **out, U which) {
    dev_note(0x672380, h6_at(self)), dev_note(0x672380, which);
    *out = h9c_new(true);
    return out;
}
static int __thiscall h9zb_starts(const H9cText **self, const char *with) { h9c_note(0xbcec90, *self), h9c_note(0xbcec90, with); return (int)(dev_next() % 2); }
// a titled row made (0x672520), its picture and title the ones staged (at 0x7400, 0x7500)
static U *__thiscall h9zb_row(U *self, U a, H9cText **name) {
    U *const made = h9i_made<0x672520>(self, a, name);
    self[0xd4 / 4] = (U)(uintptr_t)arena<void>(0x7400), self[0xd8 / 4] = (U)(uintptr_t)arena<void>(0x7500);
    return made;
}
// the time now (0xC1A8C0), as a 64-bit count
static uint64_t __cdecl h9zb_now() { dev_note(0xc1a8c0, 0); return ((uint64_t)dev_next() << 32) | dev_next(); }
// the game's list of objectives' slots made (0x6EF4F0: it is then the game's), whether a slot is taken (0x6EF460)
static void *__thiscall h9zb_slots(void *self, U a) { dev_note(0x6ef4f0, h6_at(self)), dev_note(0x6ef4f0, a); *(U *)(uintptr_t)0x13060fc = (U)(uintptr_t)self; return self; }
static U __thiscall h9zb_taken(void *self, U slot) { dev_note(0x6ef460, h6_at(self)), dev_note(0x6ef460, slot); return dev_next() % 2; }
static void h9zb_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9za_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0x68b800:
        // a name given or none; a value, a text, ticked or not, shown or not, a kind, three lines and a look; the game's sizes and colour
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = A(0x6d00), a[4] = r.next(), a[5] = r.range(0, 1) ? r.next() : r.next() & ~0xffu, a[6] = r.next();
        a[7] = A(0x6d10), a[8] = A(0x6d20), a[9] = A(0x6d30), a[10] = r.next();
        for (U k = 0; k < 4; k++) arena<U>(0x6d00 + 0x10 * k)[0] = h9i_held(0x6e00 + 0x40 * k, r);
        for (U g : {0x10eeda8u, 0x10eedacu, 0x12f8460u}) h9zb_real(g, r);
        h9h_give(0x10eed94, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x610e30:
        // a name given or none; which; the game's second thing, state and options
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next();
        h9h_give(0x10edb98, r.range(0, 1)), h9h_give(0x10ed820, r.range(3, 6)), h9h_give(0x12f4618, A(0x6d80));
        arena<uint8_t>(0x6d81)[0] = (uint8_t)r.range(0, 2), h9h_give(0x10ec9e8, r.next());
        for (U k = 0; k < 4; k++) arena<float>(0x100 + 0x7c)[k] = (float)r.range(0, 3000) / (float)(1 + r.range(0, 6));
        g_h9y_made_at = 0;
        break;
    case 0x8cbeb0: {
        // a name given or none; what it is on; which list; the game's two lists of entries (some empty), each with a picture and a tooltip
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = r.range(0, 1) ? r.next() : r.next() & ~0xffu;
        U *const lists = arena<U>(0x7400);
        h9h_give(0x1339fb4, A(0x7400));
        lists[0x38 / 4] = A(0x7000), lists[0x40 / 4] = r.range(0, 6) - 1, lists[0x44 / 4] = A(0x7200), lists[0x4c / 4] = r.range(0, 6) - 1;
        for (U k = 0; k < 12; k++) {
            arena<U>(0x7000 + 0x1c * (k % 6) + (k / 6) * 0x200)[2] = r.range(0, 3) ? A(0x6400 + 0x20 * k) : 0;
            arena<U>(0x6400 + 0x20 * k)[0x18 / 4] = h9zb_name(r, 0x6a00 + 0x20 * k), arena<U>(0x6400 + 0x20 * k)[0x1c / 4] = h9zb_name(r, 0x6d00 + 0x10 * k);
        }
        h9h_give(0x12fdef4, r.next()), h9h_give(0x12fc0c4, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0x9abd00:
        // a name given or none; which; the file's name; a value
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = h9zb_file(0x6d00, r), a[4] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x6755a0:
        // a name given or none; a text; a picture; what it is of; which or none; the game's things
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = h9i_held(0x6d00, r), a[3] = r.next(), a[4] = r.next();
        a[5] = r.range(0, 2) ? (U)-1 : r.range(0, 2000);
        arena<U>(0x7500 + 0x114)[0] = h9i_held(0x7680, r);
        h9h_give(0x1106e38, A(0x6e00)), h9h_give(0x1300d54, r.next()), h9h_give(0x12fefcc, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x6846f0:
        // a name given or none; how (its bits); a value
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next() & 0x3f, a[3] = r.next();
        arena<U>(0x100 + 0x94)[0] = r.next() & 0x10000000;
        h9h_give(0x10ec9e8, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x6eedb0:
        // a name given or none; the game's list of slots or none yet; its texts, pictures and colour
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9h_give(0x13060fc, r.range(0, 1) ? A(0x6400) : 0), h9h_give(0x1303914, r.next()), h9h_give(0x10ec9e8, r.next());
        for (U k = 0; k < 3; k++) h9h_give(0x10ef5a8 + 4 * k, r.next()), h9h_give(0x10ef5b4 + 4 * k, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x83bd00:
        // a name given or none; the tool before
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9h_give(0x130b62c, r.next()), h9h_give(0x10ec9e8, r.next());
        g_h9y_made_at = 0;
        break;
    }
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZB(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zb_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zb_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZB(0x68b800, 0x12f8470, 11), H9ZB(0x83bd00, 0x130b630, 2), H9ZB(0x610e30, 0x12f5718, 3), H9ZB(0x8cbeb0, 0x1313c0c, 4), H9ZB(0x9abd00, 0x1341420, 5), H9ZB(0x6755a0, 0x12f81b0, 6), H9ZB(0x6846f0, 0x12f8428, 4), H9ZB(0x6eedb0, 0x13060f4, 2)};
#undef H9ZB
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
            {0x745b10, (void *)h9za_room}, {0xa455d0, (void *)h9za_scaled}, DONE(0x7485b0), DONE(0x74e710, U),
            MADE(0x6869f0), MADE(0x63ffd0, U), MADE(0x68b1a0, U), MADE(0x687f30),
            MADE(0x5f7c50, U, U, U), {0xbd1940, (void *)h9d_id}, {0xbd34e0, (void *)h9zb_key},
            {0x453630, (void *)h9zb_language}, {0xbce970, (void *)h9zb_compared}, {0x6019f0, (void *)h9zb_pages_size}, DONE(0x60ab70),
            MADE(0x679fb0, U), {0xbe7450, (void *)h9zb_sides}, DONE(0x679450),
            {0x672520, (void *)h9zb_row}, {0x672380, (void *)h9zb_thing_name}, {0xbcec90, (void *)h9zb_starts},
            {0xc1a8c0, (void *)h9zb_now}, MADE(0x6aae60, U), MADE(0x68e950, U),
            {0x6ef4f0, (void *)h9zb_slots}, {0x6ef460, (void *)h9zb_taken}, DONE(0x6edeb0)};
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zb_all);
            quick(t);
        }
    }
#endif
