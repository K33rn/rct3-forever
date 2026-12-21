// Hand-written batch 9zf (forever/src/rewrite/hand9zf.cpp): more windows, set up as hand9ze.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zf_globals() {
    std::vector<uint32_t> v = h9ze_all;
    for (U g : {0x12f7eb0u, 0x12fb090u, 0x1305c04u, 0x130451cu, 0x12fa584u, 0x12efff8u, 0x10ec8f4u, 0x10ec904u, 0x12efff0u, 0x12fe044u, 0x12fdb20u, 0x12fb464u, 0x1306528u, 0x1306530u, 0x12f8410u, 0x12f840cu, 0x12f8414u, 0x12f8404u, 0x13d3248u, 0xf2634cu, 0x1305d98u, 0x1311628u, 0x12f4618u, 0x1341384u, 0x10eee70u, 0x10eee74u, 0x10eee78u, 0x10eee7cu, 0x10eee80u, 0x10eee84u, 0x10eee88u, 0x10eee8cu, 0x13d063cu, 0x1313c60u, 0x1313c64u, 0x10edc40u, 0x1103b6cu, 0x12f4ebcu, 0x12f5494u, 0x1313c88u, 0x1342730u, 0x1342708u, 0x12f571cu, 0x10eea28u, 0x10eea44u, 0x12f4f14u, 0x1310f90u, 0x13ce4b4u, 0x13038dcu, 0x12f8454u, 0x12f8434u, 0x10eed78u, 0x10eed7cu, 0x10eed94u, 0x12f87c4u, 0x130b624u, 0x1305dd8u, 0x12fdef4u, 0x12fc0c4u, 0x13cded8u, 0x12f4fd8u, 0x12f51b4u, 0x12f4f54u})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zf_all = h9zf_globals();
static U g_h9zf_picture;
static uint32_t g_h9zf_cells[0x10000];   // (a map's cells, too many for the arena: what is in them is part of the result)
static Result h9zf_run(void *fn, U at, int arguments) {
    if (at == 0x6b6ad0)   // (the cells are outside the arena, so not put back between the two runs: the same in each)
        for (U k = 0; k < 0x10000; k++) g_h9zf_cells[k] = k * 2654435761u + 1;
    Result got = h9ze_run(fn, at, arguments);
    for (U g : h9zf_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    if (at == 0x6b6ad0)
        for (U v : g_h9zf_cells) got.i = got.i * 31 + v;
    return got;
}
// a notice's picture (its call 0xF4: none or one) and its text (its call 0xF8, made where asked)
static U __thiscall h9zf_notice_picture(void *self) { dev_note(0xf4, h6_at(self)); return g_h9zf_picture; }
static H9cText **__thiscall h9zf_notice_text(void *self, H9cText **out) { dev_note(0xf8, h6_at(self)); *out = h9c_new(true); return out; }
// one of the game's options (0x7578C0): there or not, staged at 0x7400 on, 0x40 apart
static void *__thiscall h9zf_option(void *self, int32_t k) { dev_note(0x7578c0, h6_at(self)), dev_note(0x7578c0, (U)k); return dev_next() % 3 ? arena<void>(0x7400 + 0x40 * k) : nullptr; }
static void __thiscall h9zf_entry_text(void *self, int32_t k, H9cText **text) { dev_note(0x68fe00, h6_at(self)), dev_note(0x68fe00, (U)k), h9c_note(0x68fe00, *text); }
// SetCapture, through the game's import of it (its slot 0xF2634C is one of this batch's globals, so it is put back after)
static int __stdcall h9zf_set_capture(U window) { dev_note(0xf2634c, window); return 0; }
// whether a show has one of its eight settings (0x988800): only the low byte looked at
static U __thiscall h9zf_show_has(void *self, U k) { dev_note(0x988800, h6_at(self)), dev_note(0x988800, k); return dev_next(); }
// the tutorial maker's open one (0xA1F810) and its window (0xA1A7D0): each there or not
static void *__thiscall h9zf_open(void *self) { dev_note(0xa1f810, h6_at(self)); return dev_next() % 3 ? arena<void>(0x7300) : nullptr; }
static void *__thiscall h9zf_open_window(void *self) { dev_note(0xa1a7d0, h6_at(self)); return dev_next() % 3 ? arena<void>(0x7340) : nullptr; }
static void __thiscall h9zf_owner_told(void *self, void *w) { dev_note(0xec, h6_at(self)), dev_note(0xec, h6_at(w)); }
static void *g_h9zf_owner_calls[64];
// the options' first page (0x608B40): a window with a second table, its call 4 told the tabs' choice
static void __thiscall h9zf_page_told(void *self, U choice) { dev_note(0x4, h6_at(self)), dev_note(0x4, choice); }
static void *g_h9zf_second_calls[8];
static U *__thiscall h9zf_first_page(U *self, U a, H9cText **name, U title) {
    h9i_made<0x608b40, U>(self, a, name, title);
    g_h9zf_second_calls[1] = (void *)h9zf_page_told, self[1] = (U)(uintptr_t)g_h9zf_second_calls;
    return self;
}
// whether a theme may be shown (0x981700 of its +0x44): only the low byte looked at
static U __thiscall h9zf_may_show(void *self) { dev_note(0x981700, h6_at(self)); return dev_next(); }
static void __thiscall h9zf_owner_hears(void *self, U a, void *hears) { dev_note(0x100, h6_at(self)), dev_note(0x100, a), dev_note(0x100, h6_at(hears)); }
// the file dialog's content (0x687480): its owner (+0x3C) none or one that hears (its call 0xEC)
static U *__thiscall h9zf_content(U *self, U a, H9cText **name) {
    h9i_made<0x687480>(self, a, name);
    arena<U>(0x7500)[0] = (U)(uintptr_t)g_h9zf_owner_calls;
    self[0x3c / 4] = dev_next() % 2 ? (U)(uintptr_t)arena<U>(0x7500) : 0;
    return self;
}
// a folder's file finder (0x456200: none yet or one), a new one (0x455F80: its name kept at +8), the shared one (0xBFACB0)
static void *__thiscall h9zf_finder(void *self) { dev_note(0x456200, h6_at(self)); return dev_next() % 2 ? arena<void>(0x7800) : nullptr; }
static U *__thiscall h9zf_new_finder(U *self) { dev_note(0x455f80, h6_at(self)); self[2] = (U)(uintptr_t)h9c_new(true); return self; }
static U __fastcall h9zf_shared_finder(U c, U d, U e, U f, U g, U h) {
    for (U v : {c, d, e, f, g, h}) dev_note(0xbfacb0, v);
    return dev_next();
}
// a copy of one of the game's pictures (0xBD1800): what it was copied from noted, its fields made up
static void __thiscall h9zf_picture_copy(U *self, U from) {
    dev_note(0xbd1800, from);
    for (int k = 0; k < 7; k++) self[k] = dev_next();
}
// a name box (0x6846F0): its allowed letters a text of its own (+0x130)
static U *__thiscall h9zf_name_box(U *self, U a, H9cText **name, U how, U more) {
    h9i_made<0x6846f0, U, U>(self, a, name, how, more);
    self[0x130 / 4] = (U)(uintptr_t)h9c_new(true);
    return self;
}
// a theme's count (its +0x40's call 0) and name (its +0x44's call 8); a button's picture (0x67AB30: its +0xC's +8 its width, staged)
static void *g_h9zf_count_calls[4], *g_h9zf_name_calls[4];
static int32_t __thiscall h9zf_count(void *self) { dev_note(0x40, h6_at(self)); return (int32_t)(dev_next() % 6) - 2; }
static H9cText **__thiscall h9zf_theme_name(void *self, H9cText **out) { dev_note(0x44, h6_at(self)); *out = h9c_new(true); return out; }
static void *__thiscall h9zf_button_picture(void *self) { dev_note(0x67ab30, h6_at(self)); return arena<void>(0x7700); }
static U __thiscall h9zf_asked(void *self, U what) { dev_note(0x43ffb0, h6_at(self)), dev_note(0x43ffb0, what); return dev_next(); }
// a theme staged at 0x7400: its +0x91, its picture (+0xCC's +0x58), count and name, its list of buttons; a button's picture's width
static void h9zf_theme(Rng &r) {
    auto A = [](U at) { return (U)(uintptr_t)arena<U>(at); };
    arena<U>(0x7490)[0] = r.next(), arena<U>(0x74cc)[0] = A(0x7600), arena<U>(0x7658)[0] = r.next();
    g_h9zf_count_calls[0] = (void *)h9zf_count, arena<U>(0x7440)[0] = (U)(uintptr_t)g_h9zf_count_calls;
    g_h9zf_name_calls[2] = (void *)h9zf_theme_name, arena<U>(0x7444)[0] = (U)(uintptr_t)g_h9zf_name_calls;
    arena<U>(0x749c)[0] = A(0x7680);
    const U other = r.range(0, 2) ? A(0x7690) : A(0x7680);
    arena<U>(0x7680)[0] = other, arena<U>(0x7680)[1] = other, arena<U>(0x7690)[0] = A(0x7680), arena<U>(0x7690)[1] = A(0x7680);
    arena<U>(0x770c)[0] = A(0x7720);
    static const float widths[] = {30.0f, 40.0f, 40.5f, 64.0f};
    arena<float>(0x7728)[0] = widths[r.range(0, 4)];
    h9h_give(0x1305dd8, r.range(0, 2) ? r.next() : 0);
    h9h_give(0x12fdef4, r.next()), h9h_give(0x12fc0c4, r.next());
}
// the theme an item is in at a place (0xAADEE0: none at times); a reference given another (0x532A80: what it keeps copied)
static void *__fastcall h9zf_theme_of(U place, U item) { dev_note(0xaadee0, place), dev_note(0xaadee0, item); return dev_next() % 4 ? arena<void>(0x7400) : nullptr; }
static void __thiscall h9zf_ref_given(U *self, const U *from) {
    dev_note(0x532a80, h6_at(self)), dev_note(0x532a80, h6_at((void *)(uintptr_t)from[5])), dev_note(0x532a80, from[6] & 0xff);
    self[5] = from[5], ((uint8_t *)self)[0x18] = ((const uint8_t *)from)[0x18];
}
// a reference let go (0x40F730): out of its handle's list, as the game's does (it was made on the stack, so nothing of it is noted)
static void __thiscall h9zf_ref_gone(U *self) {
    dev_note(0x40f730, h6_at((void *)(uintptr_t)self[5]));
    ((U *)(uintptr_t)self[3])[0] = self[2], ((U *)(uintptr_t)self[2])[1] = self[3];
}
// a thing's name (0x4C0850): a text it keeps (at 0x7860)
static U *__thiscall h9zf_thing_name(void *self) {
    dev_note(0x4c0850, h6_at(self));
    arena<U>(0x7860)[0] = (U)(uintptr_t)h9c_new(true);
    return arena<U>(0x7860);
}
static void h9zf_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9ze_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0x63d4e0: {
        // a name given or none; the pictures; how many (1 to 40); what is chosen (+0x24 one of them)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        const U n = 1 + r.range(0, 39);
        a[2] = A(0x7300), a[3] = n, a[4] = A(0x7400);
        for (U k = 0; k < n; k++) arena<U>(0x7300)[k] = r.next();
        arena<U>(0x7400 + 0x24)[0] = r.range(0, n - 1);
        h9h_give(0x12fb090, r.next()), h9h_give(0x12fab34, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0x69f710:
        // a name given or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9h_give(0x130451c, r.next()), h9h_give(0x12fa584, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x467cb0: {
        // a name given or none; the notice (a picture or none; its text); the screen; the game's list of notices (none to 4)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300);
        arena<U>(0x7300)[0] = A(0x7480), arena<void *>(0x7480)[0xf4 / 4] = (void *)h9zf_notice_picture, arena<void *>(0x7480)[0xf8 / 4] = (void *)h9zf_notice_text;
        g_h9zf_picture = r.range(0, 2) ? r.next() : 0;
        h9h_give(0x12f83f0, A(0x7400));
        for (U k = 0; k < 4; k++) arena<float>(0x7400 + 0x7c)[k] = h9g_number();
        const U n = r.range(0, 4);
        h9h_give(0x10ec8f4, A(0x7600));
        for (U k = 0; k <= n; k++) arena<U>(0x7600 + 0x10 * k)[0] = k < n ? A(0x7600 + 0x10 * (k + 1)) : 0;
        h9h_give(0x10ec904, A(0x7700)), arena<U>(0x7700)[0] = A(0x7710), arena<U>(0x7700)[1] = A(0x7710), arena<U>(0x7710)[0] = A(0x7700), arena<U>(0x7710)[1] = A(0x7700);
        h9h_give(0x12efff0, r.next());
        for (U g : {0x12fe044u, 0x12fdb20u, 0x12fb464u, 0x1306528u, 0x1306530u, 0x12f8410u, 0x12f840cu, 0x12f8414u, 0x12f8404u, 0x13d3248u, 0xf2634cu, 0x1305d98u, 0x1311628u, 0x12f4618u, 0x1341384u, 0x10eee70u, 0x10eee74u, 0x10eee78u, 0x10eee7cu, 0x10eee80u, 0x10eee84u, 0x10eee88u, 0x10eee8cu, 0x13d063cu, 0x1313c60u, 0x1313c64u, 0x10edc40u, 0x1103b6cu, 0x12f4ebcu, 0x12f5494u, 0x1313c88u, 0x1342730u, 0x1342708u, 0x12f571cu, 0x10eea28u, 0x10eea44u, 0x12f4f14u, 0x1310f90u, 0x13ce4b4u, 0x13038dcu, 0x12f8454u, 0x12f8434u, 0x10eed78u, 0x10eed7cu, 0x10eed94u, 0x12f87c4u, 0x130b624u, 0x1305dd8u, 0x12fdef4u, 0x12fc0c4u, 0x13cded8u, 0x12f4fd8u, 0x12f51b4u, 0x12f4f54u}) h9h_give(g, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0x756d60: {
        // a name given or none; the ride (its own option at +0x121); the button; the game's options (1 to 6, as many entries or more)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300), a[3] = r.next();
        const U n = r.range(1, 6);
        h9h_give(0x1306530, A(0x7380)), arena<U>(0x7380)[0] = n, arena<U>(0x7380)[2] = n + r.range(0, 2);
        arena<uint8_t>(0x7300 + 0x121)[0] = (uint8_t)r.range(0, n ? n - 1 : 0);
        for (U k = 0; k < 6; k++) arena<U>(0x7400 + 0x40 * k + 0x20)[0] = r.next(), arena<U>(0x7400 + 0x40 * k + 0x1c)[0] = h9zc_wide(r, 0x7800 + 0x20 * k);
        g_h9y_made_at = 0;
        break;
    }
    case 0x683060:
        // a name given or none; the owner; the point; held or not; first and second; the screen and its main view
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300), a[3] = A(0x7340);
        a[4] = r.range(0, 1) | (r.next() & 0xffffff00), a[5] = r.next(), a[6] = r.next();
        for (U k = 0; k < 2; k++) arena<float>(0x7340)[k] = h9g_number();
        h9h_give(0x12f83f0, A(0x7400)), arena<U>(0x7400 + 0xdc)[0] = A(0x7500);
        for (U k = 0; k < 4; k++) arena<float>(0x7400 + 0x7c)[k] = h9g_number(), arena<float>(0x7500 + 0x7c)[k] = h9g_number();
        for (U k = 0; k < 2; k++) arena<float>(0x7500 + 0xd4)[k] = h9g_number();
        h9h_give(0x12f840c, r.next()), h9h_give(0x12f8414, r.next()), h9h_give(0x13d3248, r.next()), h9h_give(0xf2634c, (U)(uintptr_t)(void *)h9zf_set_capture);
        g_h9y_made_at = 0;
        break;
    case 0x6b6ad0:
        // a name given or none; the map; the cells (not the arena's), filled with the test's numbers
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = (U)(uintptr_t)g_h9zf_cells;
        g_h9y_made_at = 0;
        break;
    case 0x8cbb10: {
        // a name given or none; the button; the part (narrower than the most, so once round); the screen's height
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7300);
        h9i_window(arena<U>(0x7300));
        const float wide = arena<float>(0x7300)[0x84 / 4] - arena<float>(0x7300)[0x7c / 4];
        h9h_give(0x12f4618, A(0x7400)), arena<U>(0x7400)[1] = (U)(int32_t)(wide == wide && wide < 1e6f && wide > -1e6f ? wide : 0) + 0x3c + 41 + r.range(0, 500);
        g_h9y_made_at = 0;
        break;
    }
    case 0x997a30:
        // a name given or none; the show; the game's eight texts (each a wide one or none at +8); a box's size
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300);
        for (U k = 0; k < 8; k++) h9h_give(0x10eee70 + 4 * k, A(0x7400 + 0x10 * k)), arena<U>(0x7400 + 0x10 * k + 8)[0] = h9zc_wide(r, 0x7800 + 0x20 * k);
        for (U k = 0; k < 2; k++) arena<float>(0x7700)[k] = h9g_number();
        g_h9h_calls[0x20 / 4] = (void *)h9ze_row_size;
        g_h9y_made_at = 0;
        break;
    case 0xbab740:
        // a name given or none; the thing; the zoo's helper made already or not, shown or not; the game's window or none; its view
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next();
        h9h_give(0x1313c60, r.range(0, 2) ? A(0x7300) : 0), arena<U>(0x7300 + 0x2c)[0] = r.next();
        h9h_give(0x1313c64, r.next()), h9h_give(0x10edc40, r.range(0, 2) ? r.next() : 0), h9h_give(0x1103b6c, A(0x7400));
        g_h9y_made_at = 0;
        break;
    case 0x4d4090:
        // a name given or none; the ride (of kinds; its model; as a coaster, its track's data: its type and trains); the value; the camera
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7400), a[3] = r.next();
        h9ze_thing_of_kinds(r);
        h9h_give(0x12f5544, r.range(0, 3)), h9h_give(0x12f5494, r.range(0, 3));
        for (U at : {0x7400u, 0x7410u}) arena<U>(at + 0xa8)[0] = A(0x7600), arena<U>(at + 0x6f4)[0] = r.next();
        arena<U>(0x7600 + 0x34)[0] = r.next();
        arena<uint8_t>(0x6d40)[0] = (uint8_t)(r.range(0, 1) ? 0x15 : r.next()), arena<uint8_t>(0x6d40)[1] = (uint8_t)r.range(0, 5);
        h9h_give(0x1313c88, A(0x7700));
        g_h9y_made_at = 0;
        break;
    case 0xa24fe0:
        // a name given or none; the tutorial maker; this window's owner or none (it is made over the arena at 0x100)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9h_give(0x1342708, r.next());
        g_h9zf_owner_calls[0xec / 4] = (void *)h9zf_owner_told, arena<U>(0x7500)[0] = (U)(uintptr_t)g_h9zf_owner_calls;
        arena<U>(0x100 + 0x3c)[0] = r.range(0, 2) ? A(0x7500) : 0;
        g_h9y_made_at = 0;
        break;
    case 0x611460:
        // a name given or none; the title's colour; the game's list of dialogs
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9h_give(0x10eea28, r.next());
        h9h_give(0x10eea44, A(0x7700)), arena<U>(0x7700)[0] = A(0x7710), arena<U>(0x7700)[1] = A(0x7710), arena<U>(0x7710)[0] = A(0x7700), arena<U>(0x7710)[1] = A(0x7700);
        g_h9y_made_at = 0;
        break;
    case 0x4dd260: {
        // a name given or none; the value; the list (up to 6 entries, each an object or none: the thing of kinds at 0x7400); blank or not
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = r.next(), a[3] = A(0x7300);
        a[4] = r.range(0, 1) | (r.next() & 0xffffff00);
        h9ze_thing_of_kinds(r);
        h9h_give(0x1310f90, r.range(0, 3));
        for (U at : {0x7400u, 0x7410u}) arena<U>(at + 0xbc)[0] = (U)(uintptr_t)h9c_new(true);
        const U n = r.range(0, 6);
        arena<U>(0x7300)[0] = A(0x7600);
        for (U k = 0; k <= n; k++) {
            U *const node = arena<U>(0x7600 + 0x10 * k);
            node[0] = k < n ? A(0x7600 + 0x10 * (k + 1)) : 0, node[2] = A(0x7700 + 0x10 * k);
            arena<U>(0x7700 + 0x10 * k)[1] = A(0x7780 + 0x10 * k), arena<U>(0x7780 + 0x10 * k)[3] = r.range(0, 3) ? A(0x7400) : 0;
        }
        g_h9y_made_at = 0;
        break;
    }
    case 0xacf690:
        // a name given or none; the thing; the owner (its call 0x100)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r), a[2] = A(0x7300), a[3] = A(0x7380);
        g_h9zf_owner_calls[0x100 / 4] = (void *)h9zf_owner_hears, arena<U>(0x7380)[0] = (U)(uintptr_t)g_h9zf_owner_calls;
        h9h_give(0x13038dc, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x688e50:
        // a name given or none; saving or not; the folder and kind; how; the file name given (by value: let go at the end)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.range(0, 2) | (r.next() & 0xffffff00);
        a[3] = A(0x7300), arena<U>(0x7300)[0] = (U)(uintptr_t)h9c_new(true);
        a[4] = A(0x7310), arena<U>(0x7310)[0] = (U)(uintptr_t)h9c_new(true);
        a[5] = r.next(), a[6] = (U)(uintptr_t)h9c_new(true);
        if (r.range(0, 2)) ((H9cText *)(uintptr_t)a[6])->holders = 2;
        h9h_give(0x12f8434, r.range(0, 2) ? r.next() : 0);
        for (U at : {0x10eed78u, 0x10eed7cu}) {
            const float f = h9g_number();
            U bits;
            memcpy(&bits, &f, 4);
            h9h_give(at, bits);
        }
        h9h_give(0x10eed94, r.next()), h9h_give(0x12f87c4, r.next());
        g_h9zf_owner_calls[0xec / 4] = (void *)h9zf_owner_told;
        g_h9h_calls[0x20 / 4] = (void *)h9ze_row_size, g_h9h_calls[0xf0 / 4] = (void *)&h9j_done<0xf0, U>;
        g_h9y_made_at = 0;
        break;
    case 0x837060: {
        // a name given or none; the theme (at 0x7400) or none; the value
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.range(0, 4) ? A(0x7400) : 0, a[3] = r.next();
        h9zf_theme(r);
        g_h9y_made_at = 0;
        break;
    }
    case 0xa86820:
        // a name given or none; the item, the place, the value
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = r.next(), a[4] = r.next();
        h9zf_theme(r);
        g_h9y_made_at = 0;
        break;
    case 0x4ec9a0:
        // a name given or none; the place; the thing (of kinds, at 0x7400) or none; the music, if any
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = r.range(0, 5) ? A(0x7400) : 0;
        h9ze_thing_of_kinds(r);
        h9h_give(0x12f51b4, r.range(0, 3));
        h9h_give(0x12f4f54, r.range(0, 2) ? A(0x7800) : 0), arena<U>(0x7840)[0] = r.next();
        g_h9y_made_at = 0;
        break;
    }
    (void)A, (void)a;
}
static std::vector<std::pair<uint32_t, void *>> h9zf_stubs() {
    using Stub = std::pair<uint32_t, void *>;
    std::vector<Stub> own = h9ze_stubs();
    for (const Stub &o : std::initializer_list<Stub>{{0x6a07e0, (void *)&h9j_done<0x6a07e0, U, U, U>}, Stub{0x67ab80, (void *)&h9j_done<0x67ab80, U>},
                                                         Stub{0x69a4d0, (void *)&h9i_made<0x69a4d0, U, U>}, Stub{0x6b0990, (void *)&h9j_done<0x6b0990>},
                                                         Stub{0x690580, (void *)&h9i_made<0x690580, U>}, Stub{0x690150, (void *)&h9j_done<0x690150, U>}, Stub{0x7578c0, (void *)h9zf_option},
                                                         Stub{0x68ffe0, (void *)&h9j_done<0x68ffe0, U, U>}, Stub{0x690030, (void *)&h9j_done<0x690030, U, U>}, Stub{0x68fe50, (void *)&h9j_done<0x68fe50, U, U>},
                                                         Stub{0x68fd10, (void *)&h9j_done<0x68fd10, U, U>}, Stub{0x68fd60, (void *)&h9j_done<0x68fd60, U, U>}, Stub{0x68fe00, (void *)h9zf_entry_text},
                                                         Stub{0x68fc50, (void *)&h9j_done<0x68fc50, U, U>}, Stub{0x68f990, (void *)&h9j_done<0x68f990>}, Stub{0x68faf0, (void *)&h9j_done<0x68faf0, U>},
                                                         Stub{0x6b3570, (void *)&h9j_done<0x6b3570, U, U, U, U, U>},
                                                         Stub{0x8fb150, (void *)&h9j_done<0x8fb150>},
                                                         Stub{0x67dac0, (void *)&h9i_made<0x67dac0, U>}, Stub{0x988800, (void *)h9zf_show_has},
                                                         Stub{0x8dd190, (void *)h9w_kept_made}, Stub{0x800860, (void *)&h9j_done<0x800860>}, Stub{0x4797b0, (void *)h9w_said},
                                                         Stub{0x8dd380, (void *)&h9j_done<0x8dd380, U>},
                                                         Stub{0xbb4280, (void *)h9w_kind_of}, Stub{0xbb3e70, (void *)h9w_kind_data}, Stub{0x583ef0, (void *)&h9i_made<0x583ef0, U, U, U, U>},
                                                         Stub{0x67bb20, (void *)&h9h_c_text<0x67bb20>}, Stub{0xa1f810, (void *)h9zf_open}, Stub{0xa1a7d0, (void *)h9zf_open_window},
                                                         Stub{0xa24d60, (void *)&h9j_done<0xa24d60>},
                                                         Stub{0x63a3a0, (void *)&h9i_made<0x63a3a0, U>}, Stub{0x4535c0, (void *)&h9j_done<0x4535c0>}, Stub{0x608b40, (void *)h9zf_first_page},
                                                         Stub{0x608130, (void *)&h9i_made<0x608130, U>}, Stub{0x610e30, (void *)&h9i_made<0x610e30, U>}, Stub{0x608e50, (void *)&h9i_made<0x608e50, U>},
                                                         Stub{0x607670, (void *)&h9i_made<0x607670, U, U, U, U, U>}, Stub{0x6ab4e0, (void *)h9za_title},
                                                         Stub{0x981700, (void *)h9zf_may_show}, Stub{0x837060, (void *)&h9i_made<0x837060, U, U>}, Stub{0x8362d0, (void *)&h9j_done<0x8362d0, U>},
                                                         Stub{0x6a8d00, (void *)&h9i_made<0x6a8d00, U>}, Stub{0x6a82d0, (void *)&h9j_done<0x6a82d0, U, U, U>},
                                                         Stub{0x6a7920, (void *)&h9j_done<0x6a7920, U, U>}, Stub{0x6a8300, (void *)&h9j_done<0x6a8300, U>},
                                                         Stub{0x687480, (void *)h9zf_content}, Stub{0x686720, (void *)&h9i_made<0x686720>}, Stub{0x688280, (void *)&h9i_made<0x688280, U, U, U, U, U>},
                                                         Stub{0x687100, (void *)&h9i_made<0x687100, U>}, Stub{0x456200, (void *)h9zf_finder}, Stub{0x455f80, (void *)h9zf_new_finder},
                                                         Stub{0xbfacb0, (void *)h9zf_shared_finder}, Stub{0xbd1800, (void *)h9zf_picture_copy}, Stub{0x6846f0, (void *)h9zf_name_box},
                                                         Stub{0x620dd0, (void *)&h9j_done<0x620dd0>}, Stub{0x67ab30, (void *)h9zf_button_picture}, Stub{0x43ffb0, (void *)h9zf_asked},
                                                         Stub{0x6bef60, (void *)&h9j_numbered<0x6bef60>}, Stub{0x67b710, (void *)&h6t<0x67b710, U, U, U, U, U, U, U>},
                                                         Stub{0x53bf80, (void *)&h9i_made<0x53bf80, U>}, Stub{0x4c0850, (void *)h9zf_thing_name}, Stub{0xaadee0, (void *)h9zf_theme_of}, Stub{0x532a80, (void *)h9zf_ref_given}, Stub{0x40f730, (void *)h9zf_ref_gone}})
        own.push_back(o);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZF(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zf_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zf_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZF(0x63d4e0, 0x12f7eb0, 5), H9ZF(0x69f710, 0x1305c04, 2), H9ZF(0x467cb0, 0x12efff8, 3), H9ZF(0x756d60, 0x1306528, 4), H9ZF(0x683060, 0x12f8410, 7), H9ZF(0x6b6ad0, 0x1305d98, 4), H9ZF(0x8cbb10, 0x1311628, 4), H9ZF(0x997a30, 0x1341384, 3), H9ZF(0xbab740, 0x13d063c, 3), H9ZF(0x4d4090, 0x12f4ebc, 4), H9ZF(0xa24fe0, 0x1342730, 2), H9ZF(0x611460, 0x12f571c, 2), H9ZF(0x4dd260, 0x12f4f14, 5), H9ZF(0xacf690, 0x13ce4b4, 4), H9ZF(0x688e50, 0x12f8454, 7), H9ZF(0x837060, 0x130b624, 4), H9ZF(0xa86820, 0x13cded8, 5), H9ZF(0x4ec9a0, 0x12f4fd8, 4)};
#undef H9ZF
        const std::vector<Stub> own = h9zf_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zf_all);
            quick(t);
        }
    }
#endif
