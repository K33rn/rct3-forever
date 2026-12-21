// Hand-written batch 9z (forever/src/rewrite/hand9z.cpp): more windows, set up as hand9y.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9z_globals() {
    std::vector<uint32_t> v = h9y_all;
    for (U g : {0x12f8040u, 0x12f8010u, 0x12f802cu, 0x12f7ff8u, 0x12f8008u, 0x10eeba0u, 0x10eeba4u, 0x12f814cu, 0x10eed08u, 0x12f8138u, 0x10eeab0u, 0x12f8130u, 0x12f8128u, 0x13427b0u, 0x10f2050u, 0x10f2040u, 0x10f2048u, 0x12fb090u, 0x12fab34u, 0x13427acu, 0x134288cu, 0x12f80acu, 0x12f80e0u, 0x10eecacu}) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9z_all = h9z_globals();
static Result h9z_run(void *fn, U at, int arguments) {
    Result got;
    g_h9y_made_at = 0;   // (each run's parts given the same staged edges)
    if (arguments == 9) {   // (four words and a reference of five, given by value)
        const U *n = arena<U>(0x3000), *a = arena<U>(0x60);
        for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
        got = Result{((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8])};
        for (U g : h9z_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    } else if (arguments == 5) {   // (h9h_run takes up to four)
        got = h9l_run(fn, at, arguments);
        for (U g : h9z_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    } else got = h9h_run(fn, at, arguments, h9z_all);
    for (U k = 0; k < 0x300; k++) got.i = got.i * 31 + arena<U>(0x7800)[k];
    return got;
}
// the guest a staff member is (0x772B50)
static U __thiscall h9z_as_guest(void *self) { dev_note(0x772b50, h6_at(self)); return arena<U>(0x6f7c)[0]; }   // (staged)
// a group's member (0x773710): staged at 0x7A00 on, 0x10 apart
static U __thiscall h9z_member(void *self, U k) { dev_note(0x773710, h6_at(self)), dev_note(0x773710, k); return (U)(uintptr_t)arena<void>(0x7a00 + 0x10 * (k & 7)); }
// a member's name (their own call: the table staged at 0x6F60) and look (0x660E20, fastcall), a list made as long as asked (0x660D50:
// its rows' texts at 0x6D00 on, all one text held by others, and looks at 0x6D80 on), a group's object (0x772C00: its name at +0x40)
static H9cText **__thiscall h9z_member_name(void *self, H9cText **out) { dev_note(0x3e48, h6_at(self)); *out = h9c_new(true); return out; }
static U __fastcall h9z_look(U a, U b) { dev_note(0x660e20, a), dev_note(0x660e20, b); return dev_next(); }
static void __thiscall h9z_list_long(U *self, U n) {
    dev_note(0x660d50, h6_at(self)), dev_note(0x660d50, n);
    self[0x174 / 4] = (U)(uintptr_t)arena<void>(0x6d00), self[0x17c / 4] = (U)(uintptr_t)arena<void>(0x6d80);
}
static U __thiscall h9z_group_object(void *self) { dev_note(0x772c00, h6_at(self)); return (U)(uintptr_t)arena<void>(0x6fc0); }
// a reference given by value let go (0x40F730): noted by what it held (its place on the stack is the caller's)
static void __thiscall h9z_let_go(U *self) { dev_note(0x40f730, self[0]), dev_note(0x40f730, h6_at((void *)(uintptr_t)self[1])); }
// a thing's sixteen colours of one set (its call 0x28, the table staged at 0x6F40): staged at 0x7B00 on
static U __thiscall h9z_colours(void *self, U which) { dev_note(0x28, h6_at(self)), dev_note(0x28, which); return (U)(uintptr_t)arena<void>(0x7b00); }
// a stall's goods' item (0x593500): staged at 0x7A00 on, 0x40 apart by which and k; an item's name (0xA30980)
static U __thiscall h9z_item(void *self, U which, U k) {
    dev_note(0x593500, h6_at(self)), dev_note(0x593500, which), dev_note(0x593500, k);
    return (U)(uintptr_t)arena<void>(0x7a00 + 0x40 * (k % 3));
}
static H9cText **__thiscall h9z_item_name(void *self, H9cText **out) { dev_note(0xa30980, h6_at(self)); *out = h9c_new(true); return out; }
// a colour button made (0x6A2620): as the others, with its own calls (theirs, and a number for its call 0x108); its pictures made room
// for (0x65B4F0: at 0x6D80 on); where a choice's colours come from (their calls 0 and 0xC: the table at 0x6E00; as many as staged at
// 0x6DFC)
static void *g_h9z_calls[80];
static U __thiscall h9z_own(void *self) { dev_note(0x108, h6_at(self)); return dev_next(); }
static U *__thiscall h9z_button(U *self, U a, H9cText **name, U b, U c) {
    h9i_made<0x6a2620, U, U>(self, a, name, b, c);
    memcpy(g_h9z_calls, g_h9h_calls, sizeof g_h9z_calls), g_h9z_calls[0x108 / 4] = (void *)h9z_own;
    self[0] = (U)(uintptr_t)g_h9z_calls;
    return self;
}
static void __thiscall h9z_room(U *self, U n) { dev_note(0x65b4f0, h6_at(self)), dev_note(0x65b4f0, n); self[0] = (U)(uintptr_t)arena<void>(0x6d80); }
static U __thiscall h9z_colour_count(void *self, U which) { dev_note(0x1000, h6_at(self)), dev_note(0x1000, which); return arena<U>(0x6dfc)[0]; }
static H9cText **__thiscall h9z_colour_name(void *self, H9cText **out, U k, U which) {
    dev_note(0x100c, h6_at(self)), dev_note(0x100c, k), dev_note(0x100c, which);
    *out = h9c_new(true);
    return out;
}
// a title made (0x6AB4E0), as the others; a text given on the stack noted by its kind (its place is each run's own)
static U *__thiscall h9z_title(U *self, U a, H9cText **name, const U *found, U look) {
    volatile U here = 0;
    const uintptr_t at = (uintptr_t)found, stack = (uintptr_t)&here;
    const U text = at - stack < 0x100000 || stack - at < 0x100000 ? 0x5a000000 | found[0] : (U)at;
    return h9i_made<0x6ab4e0, U, U>(self, a, name, text, look);
}
static void h9z_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9y_set_up(r, at, scope);
    U *const self = arena<U>(0x100), *const a = arena<U>(0x60);
    arena<U>(0x6f7c)[0] = A(0x6f80);
    switch (at) {
    case 0x64e110:
    case 0x64dc40: {
        // a name given or none; what it is on; the guest; the needs' area and parts (each a window with a size: the windows' own
        // calls); where the game keeps the places
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7800);
        static const U at[8] = {0xe0, 0xec, 0xf4, 0x114, 0x11c, 0x124, 0x134, 0x12c};
        for (U k = 0; k < 8; k++) self[at[k] / 4] = A(0x6200 + 0x80 * k), arena<U>(0x6200 + 0x80 * k)[0] = (U)(uintptr_t)g_h9h_calls;
        for (U g : {0x12f8030u, 0x12f804cu}) h9h_real(g, r, 0, 300);
        break;
    }
    case 0x654840:
        // a name given or none; what it is on; the person, their list of links empty or with one in it; the title's edges (made where the
        // stand-in for 0x6AB4E0 says), the name's
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7800);
        arena<U>(0x7800 + 0x348)[0] = A(0x7c00);
        if (r.range(0, 2)) arena<U>(0x7c00)[0] = A(0x7c00), arena<U>(0x7c04)[0] = A(0x7c00);
        else arena<U>(0x7c00)[0] = A(0x7c20), arena<U>(0x7c04)[0] = A(0x7c20), arena<U>(0x7c20)[0] = A(0x7c00), arena<U>(0x7c24)[0] = A(0x7c00);
        h9x_edges(r, 0x100);
        break;
    case 0x654500:
        // a name given or none; what it is on; the group, with up to four members (or a count past none), each with their list of links empty or with one
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7800);
        arena<U>(0x7848)[0] = r.range(0, 5) ? r.range(0, 4) : 0xffffffffu;
        for (U k = 0; k < 4; k++) {
            const U list = 0x7e00 + 0x20 * k;
            arena<U>(0x7a00 + 0x10 * k + 0x348)[0] = A(list);
            if (r.range(0, 2)) arena<U>(list)[0] = A(list), arena<U>(list + 4)[0] = A(list);
            else arena<U>(list)[0] = A(list + 0x10), arena<U>(list + 4)[0] = A(list + 0x10), arena<U>(list + 0x10)[0] = A(list), arena<U>(list + 0x14)[0] = A(list);
        }
        break;
    case 0x653aa0: {
        // a name given or none; what it is on; the group (of kind 10 or another, with up to four members or a count past none, each
        // with a name and two bytes of looks, the group's own one of them or none) and its name; the page; the rows' old texts; where
        // the game keeps places
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7800), a[4] = A(0x7c80);
        arena<U>(0x7c80)[0] = r.next();
        arena<U>(0x7848)[0] = r.range(0, 5) ? r.range(0, 4) : 0xffffffffu, arena<U>(0x7844)[0] = r.range(0, 2) ? 10 : r.range(0, 12);
        arena<void *>(0x6f60)[0] = (void *)h9z_member_name;
        for (U k = 0; k < 4; k++) arena<U>(0x7a48 + 0x10 * k)[0] = A(0x6f60), arena<U>(0x7b20 + 0x10 * k)[0] = r.next();
        arena<U>(0x6f7c)[0] = r.range(0, 1) ? A(0x7a00 + 0x10 * r.range(0, 3)) : A(0x6f80);
        arena<U>(0x6fc0 + 0x40)[0] = h9i_held(0x6e40, r);
        const U old = h9i_held(0x6e80, r);
        arena<U>(0x6e80)[0] = 7;
        for (U k = 0; k < 4; k++) arena<U>(0x6d00 + 4 * k)[0] = old;
        for (U g : {0x12f7fecu, 0x12f7ff0u, 0x10eeba0u, 0x10eeba4u, 0x10eeb90u, 0x10eeb94u}) h9h_real(g, r, 0, 300);
        h9h_give(0x1306a88, A(0x1d40)), h9h_give(0x10eeb78, r.next());
        h9x_edges(r, 0x100);
        break;
    }
    case 0x6689c0:
        // what it is on; the stall, its first kind of goods none or some, with any to sell or none
        a[2] = r.next(), a[3] = A(0x7800);
        arena<U>(0x7800 + 0x1c8)[0] = A(0x7c00), arena<U>(0x7c04)[0] = r.range(0, 3) - 1, arena<U>(0x7c08)[0] = A(0x7c20);
        arena<U>(0x7c20)[0] = A(0x7c40), arena<U>(0x7cc0)[0] = r.range(0, 2) - 1;
        h9x_edges(r, 0x100);
        break;
    case 0x667710:
        // what it is of; its kind, one of the two with pictures or another
        a[2] = A(0x7800), a[3] = r.range(0, 3);
        break;
    case 0x667c30:
        // what it is of (its owner of colours, with sixteen in the set); which set; the one chosen
        a[2] = A(0x7800), a[3] = r.next(), a[4] = r.range(0, 15);
        arena<U>(0x7800 + 0x164)[0] = A(0x7a00), arena<U>(0x7a00)[0] = A(0x6f40), arena<void *>(0x6f40 + 0x28)[0] = (void *)h9z_colours;
        for (U k = 0; k < 16; k++) arena<U>(0x7b00 + 4 * k)[0] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0xa2f460:
        // a name given or none; the stall (its sync choice, and up to four goods); the colours and pictures the game keeps
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7800);
        arena<U>(0x7800 + 0x238)[0] = r.next(), arena<U>(0x7800 + 0x248)[0] = r.range(0, 4);
        for (U g : {0x10f2050u, 0x10f2040u, 0x10f2048u, 0x12fb090u, 0x12fab34u}) h9h_give(g, r.next());
        g_h9y_made_at = 0;
        break;
    case 0xa2ede0:
        // a name given or none; a stall or none, which of its goods; the third item's picture
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.range(0, 5) ? A(0x7800) : 0, a[3] = r.next();
        arena<U>(0x7a80 + 0x9c)[0] = A(0x7c00), arena<U>(0x7c14)[0] = r.next();
        h9h_give(0xf516dc, r.next());
        break;
    case 0xa2eb70:
        // the row it is in; which choice; the item
        a[0] = A(0x7400), a[1] = r.range(0, 3), a[2] = A(0x7800);
        break;
    case 0x65b7f0:
        // a name given or none; what it is of; where its colours come from (none to four, or a count past none); which
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7a00), a[4] = r.next();
        arena<U>(0x7a00)[0] = A(0x6e00), arena<void *>(0x6e00)[0] = (void *)h9z_colour_count, arena<void *>(0x6e0c)[0] = (void *)h9z_colour_name;
        arena<U>(0x6dfc)[0] = r.range(0, 5) ? r.range(0, 4) : 0xffffffffu;
        break;
    case 0x65fba0:
        // a name given or none; what it is on; the tabs' pictures and tooltips (kept by the game)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next();
        for (U k = 0; k < 10; k++) {
            h9h_give(0x10eec48 + 4 * k, r.next()), h9h_give(0x10eec70 + 4 * k, A(0x6e40 + 0x10 * k));
            arena<U>(0x6e48 + 0x10 * k)[0] = r.next();
        }
        h9h_give(0x10eecac, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x669750:
        // a name given or none; what it is on; what it watches, its list of links empty or with one in it; the reference given (its
        // handle the one for objects, already held some times); where the game keeps places
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7800);
        arena<U>(0x781c)[0] = A(0x7c00);
        if (r.range(0, 1)) arena<U>(0x7c00)[0] = A(0x7c00), arena<U>(0x7c04)[0] = A(0x7c00);
        else arena<U>(0x7c00)[0] = A(0x7c20), arena<U>(0x7c04)[0] = A(0x7c20), arena<U>(0x7c20)[0] = A(0x7c00), arena<U>(0x7c24)[0] = A(0x7c00);
        a[4] = 0xf26ae0, a[5] = A(0x1780), a[6] = r.next(), a[7] = r.next(), a[8] = r.next();
        arena<U>(0x1788)[0] = r.range(1, 9);
        h9h_give(0x1306a88, A(0x1d40)), h9h_give(0x12f8144, A(0x1d40)), h9h_give(0x10eed08, r.next());
        h9x_edges(r, 0x100);
        break;
    }
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9Z(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9z_set_up(r, AT, SCOPE); }, [](void *fn) { return h9z_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9Z(0x64dc40, 0x12f8040, 4), H9Z(0x64e110, 0x12f8010, 4), H9Z(0x654840, 0x12f802c, 4), H9Z(0x654500, 0x12f7ff8, 4), H9Z(0x653aa0, 0x12f8008, 5), H9Z(0x669750, 0x12f814c, 9), H9Z(0x6689c0, 0x12f8138, 4), H9Z(0x667710, 0x12f8130, 4),
                              H9Z(0x667c30, 0x12f8128, 5), H9Z(0xa2f460, 0x13427b0, 3), H9Z(0xa2ede0, 0x13427ac, 4), H9Z(0xa2eb70, 0x134288c, 3), H9Z(0x65b7f0, 0x12f80ac, 5), H9Z(0x65fba0, 0x12f80e0, 3)};
#undef H9Z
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
            DONE(0x67a8c0, U), {0x6a2620, (void *)h9z_button}, {0x6ab4e0, (void *)h9z_title}, {0xcd23d0, (void *)h9h_number}, {0xbd0520, (void *)h9c_no_bytes}};
#undef DONE
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9z_all);
            quick(t);
        }
    }
#endif
