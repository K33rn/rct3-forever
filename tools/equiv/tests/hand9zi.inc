// Hand-written batch 9zi (forever/src/rewrite/hand9zi.cpp): more windows, set up as hand9zh.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zi_globals() {
    std::vector<uint32_t> v = h9zh_all;
    for (U g : {0x130b384u, 0x13ce404u, 0x13ce3dcu, 0x12f7f8cu, 0x12f83ecu, 0x12f843cu, 0x12f5704u, 0x12f7f94u, 0x12f0020u, 0x12f93b0u, 0x1341468u, 0x12f5544u, 0x12f4f18u, 0x12f4f20u, 0x12f8084u, 0x12f4f80u, 0x1342994u, 0x1305c70u, 0x13413d0u, 0x12f5734u, 0x10ec9e8u, 0x13cde50u, 0x13cdfe4u})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    for (U g = 0x12f7f08; g < 0x12f7f88; g += 4)
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zi_all = h9zi_globals();
// the keys (0x440FD0: staged at 0x7800) and whether one is held (0x43FFB0)
static void *__cdecl h9zi_keys() { dev_note(0x440fd0, 0); return arena<void>(0x7800); }
static U __thiscall h9zi_held(void *self, U key) { dev_note(0x43ffb0, h6_at(self)), dev_note(0x43ffb0, key); return dev_next() % 2 ? dev_next() | 1 : dev_next() << 8; }
// the entries' store (0xAC3E30: made, noted) filling a page's list (0xAC2CA0: none to six entries before the list's own end, at 0x7A00)
static void *__thiscall h9zi_store(void *self) { dev_note(0xac3e30, h6_at(self)); return self; }
static void __thiscall h9zi_fill(void *self, U *listener) {
    dev_note(0xac2ca0, h6_at(self)), dev_note(0xac2ca0, h6_at(listener));
    U *const list = listener + 2;
    const U n = dev_next() % 7;
    U next = list[0];
    for (U k = n; k-- > 0;) {
        U *const node = arena<U>(0x7a00 + 0x10 * k);
        node[0] = next, node[1] = 0, node[2] = dev_next(), next = (U)(uintptr_t)node;
    }
    list[0] = next;
}
// a number written into a name (0xDDCDB5 with one int: written as the game's would, noted)
static int __cdecl h9zi_print(char *out, const char *format, int n) { dev_note(0xddcdb5, (U)n); return sprintf(out, format, n); }
// the load and save dialog (0x688E50) as hand9zh's stand-in, but noting how it is shown when that is not a place on the stack
static void *__thiscall h9zi_file_dialog(void *self, void *scope, H9cText **name, U saving, H9cText **folder, H9cText **kind, U how, H9cText *file) {
    const U here = (U)(uintptr_t)&here;
    dev_note(0x688e50, how - here + 0x10000 < 0x20000 ? 1 : how);
    return h9zh_file_dialog(self, scope, name, saving, folder, kind, how, file);
}
// an object's kinds (its call +4: the table staged at 0xC700) and its picture for a number (the call +0xC of its part: one at times, or none)
static U __thiscall h9zi_kinds(void *self) { dev_note(0x7704, h6_at(self)); return (U)(uintptr_t)arena<void>(0x1f700); }
static U __thiscall h9zi_picture_for(void *self, int which) { dev_note(0x770c, h6_at(self)), dev_note(0x770c, (U)which); return dev_next() % 3 ? dev_next() : 0; }
// a reference let go (0x40F730): noted by what it held, and its words but the place on the stack (the caller's)
static void __thiscall h9zi_let_go(U *self) { dev_note(0x40f730, self[0]), dev_note(0x40f730, h6_at((void *)(uintptr_t)self[1])), dev_note(0x40f730, self[2]), dev_note(0x40f730, self[3]); }
// a file dialog (0x6A9260): noted by what it is given, the kind by its characters
static void *__thiscall h9zi_files(void *self, void *scope, H9cText **name, U saving, U folder, H9cText **kind, U how) {
    dev_note(0x6a9260, h6_at(self)), dev_note(0x6a9260, h6_at(scope)), h9c_note(0x6a9260, *name), dev_note(0x6a9260, folder);
    dev_note(0x6a9260, saving), h9c_note(0x6a9260, *kind), dev_note(0x6a9260, how);
    return self;
}
// a thing in the park: its kinds (call +4, the table staged at 0x1E100) and what it gives for a number (call +0x124)
static U __thiscall h9zi_thing_kinds(void *self) { dev_note(0x1e004, h6_at(self)); return (U)(uintptr_t)arena<void>(0x1e100); }
static U __thiscall h9zi_thing_gives(void *self, U which) { dev_note(0x1e124, h6_at(self)), dev_note(0x1e124, which); return dev_next(); }
// the game's store of pages (0x659770): made, noted, and kept as the game's (its owner at +0x2C one of the next numbers)
static void *__thiscall h9zi_page_store(U *self, U a) { dev_note(0x659770, h6_at(self)), dev_note(0x659770, a); self[0x2c / 4] = dev_next(); *(U *)0x12f8084 = (U)(uintptr_t)self; return self; }
// a page made (0x63B780) as hand9d's, but with the sides staged at 0x1E500 (some nearly the negative of what is added to them)
static void *__thiscall h9zi_page(U *self, U scope, H9cText **name, U owner) {
    h9d_named<0x63b780, U>(self, scope, name, owner);
    memcpy(self + 0x7c / 4, arena<U>(0x1e500), 16);
    return self;
}
// a dragging tool made (0x683060): noted by what it is given, the sides and the two colours by what they hold (they are on the stack)
static void *__thiscall h9zi_drag_tool(U *self, void *scope, H9cText **name, U how, const U *sides, U zero, const U *first, const U *second) {
    dev_note(0x683060, h6_at(self)), dev_note(0x683060, h6_at(scope)), h9c_note(0x683060, *name), dev_note(0x683060, how), dev_note(0x683060, zero);
    for (U k = 0; k < 4; k++) dev_note(0x683060, sides[k]);
    dev_note(0x683060, first[0]), dev_note(0x683060, second[0]);
    h9d_window(self);
    return self;
}
// a watching part brought up to date (0x99FF30): noted by its words, then finding one of two things (staged at 0x1E800 and 0x1EA00)
static void __thiscall h9zi_watch(U *part) {
    for (U k = 0; k < 4; k++) dev_note(0x99ff30, h6_at((void *)(uintptr_t)part[k]));
    dev_note(0x99ff30, h6_at(part));
    part[1] = (U)(uintptr_t)arena<void>(0x1e800 + 0x200 * (dev_next() % 2));
}
// the latest a store has (0xA9F8C0) and a viewer refreshed (0x5F7710: holding something staged at 0x1EB00 after, at times)
static U __thiscall h9zi_latest(void *self) { dev_note(0xa9f8c0, h6_at(self)); return dev_next(); }
static void __thiscall h9zi_refresh(U *self) { dev_note(0x5f7710, h6_at(self)), dev_note(0x5f7710, self[0x278 / 4]); if (dev_next() % 2) self[0x278 / 4] = (U)(uintptr_t)arena<void>(0x1eb00); }
static Result h9zi_run(void *fn, U at, int arguments) {
    Result got = h9zh_run(fn, at, arguments);
    for (U g : h9zi_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
static void h9zi_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zh_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0x814480:
        // a name given or none; the window opened or none; the style
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.range(0, 3) ? A(0x7400) : 0, a[3] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0xac4a60:
        // a name given or none; the owner and what is given; the entries' store or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = r.next();
        h9h_give(0x13ce3dc, r.range(0, 2) ? A(0x7900) : 0);
        g_h9y_made_at = 0;
        break;
    case 0x6452f0:
        // a name given or none; the owner, a, b and c (other bytes above); the pictures' table filled already or not
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = r.next(), a[4] = r.next(), a[5] = r.next();
        for (U k = 0; k < 32; k++) h9h_give(0x12f7f08 + 4 * k, r.range(0, 2) ? r.next() : 0);
        g_h9y_made_at = 0;
        break;
    case 0x6804f0:
        // a name given or none; saving or not; the folder; how
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = A(0x7300), arena<U>(0x7300)[0] = (U)(uintptr_t)h9c_new(true), a[4] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x685e30:
        // a name given or none; the name box's style
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        g_h9y_made_at = 0;
        break;
    case 0x5facf0:
        // a name given or none; the setting (0 to 19 mostly, at times any)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.range(0, 5) ? r.range(0, 20) : r.next();
        g_h9y_made_at = 0;
        break;
    case 0x6456f0: {
        // a name given or none; the reference given: its handle (held some times already, its list empty or with one in it) and the
        // object it refers to (none at times; with the picturing part or not, at its own place); which (below 0 at times)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        U *const handle = arena<U>(0x1f600);
        a[2] = 0xf26ae0, a[3] = A(0x1f600), a[4] = r.next(), a[5] = r.next(), a[6] = r.next();
        handle[2] = r.range(1, 9), handle[3] = r.range(0, 4) ? A(0x1f680) : 0, handle[8] = A(0x1f640);
        if (r.range(0, 2)) arena<U>(0x1f640)[0] = A(0x1f640), arena<U>(0x1f644)[0] = A(0x1f640);
        else arena<U>(0x1f640)[0] = A(0x1f660), arena<U>(0x1f644)[0] = A(0x1f660), arena<U>(0x1f660)[0] = A(0x1f640), arena<U>(0x1f664)[0] = A(0x1f640);
        static U object_calls[2], part_calls[4];
        object_calls[1] = (U)(uintptr_t)h9zi_kinds, part_calls[3] = (U)(uintptr_t)h9zi_picture_for;
        arena<U>(0x1f680)[0] = (U)(uintptr_t)object_calls;
        const U kind = r.range(0, 4), offset = 4 * r.range(4, 12);
        h9h_give(0x12f0020, kind);
        U *const table = arena<U>(0x1f700);
        table[5] = A(0x1f740), table[6] = r.range(0, 5);
        for (U k = 0; k < 4; k++) arena<U>(0x1f740)[k] = r.range(0, 4) ? A(0x1f780 + 0x20 * k) : 0, arena<U>(0x1f790 + 0x20 * k)[0] = offset;
        arena<U>(0x1f680 + offset)[0] = (U)(uintptr_t)part_calls;
        a[7] = r.range(0, 3) ? r.range(0, 30) : (U)-(int)r.range(1, 5);
        h9h_give(0x12f93b0, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0x9bd9f0:
        // a name given or none; the folder, a, saving (1 or not) and how
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = r.next(), a[4] = r.range(0, 3) ? r.range(0, 3) : r.next(), a[5] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x4ddd80: {
        // a name given or none; which; the thing (with the part of the kind asked for or not, at its own place; its look); what is held
        // (none at times); c
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = A(0x1e000), a[4] = r.range(0, 3) ? r.next() : 0, a[5] = r.next();
        static U thing_calls[0x128 / 4];
        thing_calls[1] = (U)(uintptr_t)h9zi_thing_kinds, thing_calls[0x124 / 4] = (U)(uintptr_t)h9zi_thing_gives;
        U *const thing = arena<U>(0x1e000);
        thing[0] = (U)(uintptr_t)thing_calls, thing[0xa8 / 4] = A(0x1e300), arena<U>(0x1e334)[0] = r.next();
        h9h_give(0x12f5544, r.range(0, 4));
        U *const table = arena<U>(0x1e100);
        table[5] = A(0x1e140), table[6] = r.range(0, 5);
        const U offset = 4 * r.range(0, 0x60);
        for (U k = 0; k < 4; k++) arena<U>(0x1e140)[k] = r.range(0, 3) ? A(0x1e180 + 0x20 * k) : 0, arena<U>(0x1e190 + 0x20 * k)[0] = r.range(0, 4) ? offset : r.next();
        h9h_give(0x12f4f18, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0x4e2d80:
        // a name given or none; the window to hold (its sides); the store there or not
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = A(0x1e400);
        for (U k = 0; k < 4; k++)   // (far apart in size at times, so a difference rounded early shows)
            arena<float>(0x1e47c)[k] = r.range(0, 2) ? r.real(-500.0f, 900.0f) : k < 2 ? (float)(int32_t)r.next() * 2.3283064e-12f : r.real(-900.0f, 900.0f);
        h9h_give(0x12f8084, r.range(0, 2) ? A(0x1e600) : 0), arena<U>(0x1e62c)[0] = r.next();
        {
            const float *const inner = arena<float>(0x1e47c);
            float *const own = arena<float>(0x1e500);
            for (U k = 0; k < 4; k++) own[k] = r.real(-300.0f, 900.0f);
            if (r.range(0, 2)) own[0] = -(float)((double)inner[2] - inner[0]) + r.real(-0.01f, 0.01f), own[1] = -(float)((double)inner[3] - inner[1]) + r.real(-0.01f, 0.01f);
        }
        g_h9y_made_at = 0;
        break;
    case 0xa5e480:
        // a name given or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        g_h9y_made_at = 0;
        break;
    case 0x6a5370:
        // a name given or none; how; the sides (some far apart in size); the scope listened in already or not
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        for (U k = 0; k < 4; k++) arena<float>(0x60 + 12)[k] = r.range(0, 2) ? r.real(-500.0f, 900.0f) : k < 2 ? (float)(int32_t)r.next() * 2.3283064e-12f : r.real(-90000.0f, 90000.0f);
        arena<uint8_t>(0x1d44)[0] = (uint8_t)r.range(0, 2), arena<uint8_t>(0x1d04)[0] = (uint8_t)r.range(0, 2);
        g_h9y_made_at = 0;
        break;
    case 0x9a3920:
        // a name given or none; what is watched; what is told; what the two things found hold; the scope listened in already or not
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = r.next();
        arena<U>(0x1e800 + 0x18c)[0] = A(0x1ee00), arena<U>(0x1ea00 + 0x18c)[0] = A(0x1ef00);
        arena<uint8_t>(0x1d44)[0] = (uint8_t)r.range(0, 2), arena<uint8_t>(0x1d04)[0] = (uint8_t)r.range(0, 2);
        g_h9y_made_at = 0;
        break;
    case 0x607e70:
        // a name given or none; the binding (its byte +0x3C set or not)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = A(0x1e700), arena<uint8_t>(0x1e73c)[0] = (uint8_t)(r.range(0, 2) ? r.range(1, 256) : 0);
        h9h_give(0x10ec9e8, r.next());
        g_h9y_made_at = 0;
        break;
    case 0xa7afe0:
        // a name given or none; the store; where the game's latest is kept
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        h9h_give(0x13cdfe4, r.next());
        g_h9y_made_at = 0;
        break;
    }
    (void)A, (void)a;
}
static std::vector<std::pair<uint32_t, void *>> h9zi_stubs() {
    using Stub = std::pair<uint32_t, void *>;
    std::vector<Stub> own = h9zh_stubs();
    for (const Stub &o : std::initializer_list<Stub>{Stub{0x441030, (void *)&h9j_done<0x441030>}, Stub{0x620dd0, (void *)&h9j_done<0x620dd0>},
                                                         Stub{0x440fd0, (void *)h9zi_keys}, Stub{0x43ffb0, (void *)h9zi_held}, Stub{0x6b0990, (void *)&h9j_done<0x6b0990>},
                                                         Stub{0x6a2620, (void *)&h9d_named<0x6a2620, U, U>},
                                                         Stub{0xac3e30, (void *)h9zi_store}, Stub{0xac2ca0, (void *)h9zi_fill},
                                                         Stub{0x65b010, (void *)&h9d_named<0x65b010, U>}, Stub{0xddcdb5, (void *)h9zi_print},
                                                         Stub{0x69f710, (void *)h9i_list}, Stub{0x6846f0, (void *)&h9i_made<0x6846f0, U, U>}, Stub{0x69f370, (void *)h9ze_row_size}, Stub{0x688e50, (void *)h9zi_file_dialog},
                                                         Stub{0x6a8740, (void *)&h9d_named<0x6a8740, U>}, Stub{0x6a7b70, (void *)&h9j_done<0x6a7b70, U>}, Stub{0x6a7910, (void *)&h9j_done<0x6a7910, U, U>},
                                                         Stub{0x40f730, (void *)h9zi_let_go}, Stub{0x67b800, (void *)&h9j_done<0x67b800, U, U>}, Stub{0x6a9260, (void *)h9zi_files},
                                                         Stub{0x583ef0, (void *)&h9d_named<0x583ef0, U, U, U, U>}, Stub{0x582890, (void *)&h9j_done<0x582890, U, U>}, Stub{0x659770, (void *)h9zi_page_store}, Stub{0x63b780, (void *)h9zi_page}, Stub{0x69a280, (void *)&h9i_made<0x69a280, U, U>}, Stub{0x683060, (void *)h9zi_drag_tool},
                                                         Stub{0xbd1940, (void *)h9d_id}, Stub{0xbeca40, (void *)h9d_event}, Stub{0xbecc10, (void *)&h6t<0xbecc10, U>}, Stub{0xbec5e0, (void *)&h6t<0xbec5e0>},
                                                         Stub{0xaf2560, (void *)&h9d_named<0xaf2560>}, Stub{0x99ff30, (void *)h9zi_watch}, Stub{0xaf26f0, (void *)&h9j_done<0xaf26f0, U>},
                                                         Stub{0xcd2b30, (void *)&h9j_done<0xcd2b30, U>}, Stub{0xbd3810, (void *)&h9j_done<0xbd3810>},
                                                         Stub{0xa9f8c0, (void *)h9zi_latest}, Stub{0x5f7710, (void *)h9zi_refresh}, Stub{0x582a30, (void *)&h9j_done<0x582a30, U>}, Stub{0xa84d20, (void *)&h9j_done<0xa84d20, U, U>}})
        own.push_back(o);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZI(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zi_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zi_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZI(0x814480, 0x130b384, 4), H9ZI(0xac4a60, 0x13ce404, 4), H9ZI(0x6452f0, 0x12f7f8c, 6), H9ZI(0x6804f0, 0x12f83ec, 5), H9ZI(0x685e30, 0x12f843c, 2), H9ZI(0x5facf0, 0x12f5704, 3), H9ZI(0x6456f0, 0x12f7f94, 8), H9ZI(0x9bd9f0, 0x1341468, 6), H9ZI(0x4ddd80, 0x12f4f20, 6), H9ZI(0x4e2d80, 0x12f4f80, 3), H9ZI(0xa5e480, 0x1342994, 2), H9ZI(0x6a5370, 0x1305c70, 7), H9ZI(0x9a3920, 0x13413d0, 4), H9ZI(0x607e70, 0x12f5734, 3), H9ZI(0xa7afe0, 0x13cde50, 3)};
#undef H9ZI
        const std::vector<Stub> own = h9zi_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zi_all);
            quick(t);
        }
    }
#endif
