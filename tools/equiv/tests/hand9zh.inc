// Hand-written batch 9zh (forever/src/rewrite/hand9zh.cpp): more windows, set up as hand9zg.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zh_globals() {
    std::vector<uint32_t> v = h9zg_all;
    for (U g : {0x1306af0u, 0x1306a88u, 0x12f8144u, 0x10ef990u, 0x1306a8cu, 0x1306a90u, 0x10ef9b0u, 0x10ef9b4u, 0x10ef9a8u, 0x10ef9acu, 0x1306c7cu, 0x10ef98cu, 0x1342260u, 0x1341dccu, 0x12f8498u, 0x12f849cu, 0x12f7ea4u, 0x12f9420u, 0x1303524u, 0x13cea4cu, 0x12f5724u, 0x10ed834u, 0x10eca08u, 0x10edd40u, 0x10edd48u, 0x1341374u, 0x12f5238u, 0x1341488u, 0x12f83fcu, 0x134148cu, 0x10eee90u, 0x10eee94u, 0x10eee98u, 0x10eee9cu, 0x10eeea0u, 0x1305f38u, 0x12f7e10u, 0x10eea9cu, 0x10eeaa0u, 0x10eeaa4u, 0x10eeaa8u})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    for (U g = 0x10f2fa0; g <= 0x10f2fdc; g += 4)
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zh_all = h9zh_globals();
// a float place or size, as bits
static U h9zh_bits(Rng &r) {
    const float f = (float)(int32_t)r.range(0, 60000) / 37.0f - 400.0f;
    U b;
    memcpy(&b, &f, 4);
    return b;
}
// the load and save dialog (0x688E50: noting all it is given, letting go the file given by value); the building store (0xA048F0, making it
// the game's) and its folder (0xA06EA0, made where asked)
static void *__thiscall h9zh_file_dialog(void *self, void *scope, H9cText **name, U saving, H9cText **folder, H9cText **kind, U found, H9cText *file) {
    dev_note(0x688e50, h6_at(self)), dev_note(0x688e50, h6_at(scope)), h9c_note(0x688e50, *name), dev_note(0x688e50, saving);
    h9c_note(0x688e50, *folder), h9c_note(0x688e50, *kind), dev_note(0x688e50, found != 0), h9c_note(0x688e50, file);   // (the picture's place is on the stack: not noted)
    h9d_drop(file);
    return self;
}
static void *__thiscall h9zh_store(void *self) { dev_note(0xa048f0, h6_at(self)); *(U *)0x1341dcc = (U)(uintptr_t)self; return self; }
static H9cText **__thiscall h9zh_folder(void *self, H9cText **out) { dev_note(0xa06ea0, h6_at(self)); *out = h9c_new(true); return out; }
// a picture looked up by name (0x41CB90, as hand9d's stand-in), there or not (its word 1, which 0xBD1420's stand-in gives)
static U *__thiscall h9zh_picture(U *ref, const char *name, U table, U flag) {
    h9d_picture(ref, name, table, flag);
    ref[1] = dev_next() % 2, ref[6] = (U)(uintptr_t)h9c_new(true);   // (and its name, copied when it is missing)
    return ref;
}
// a label (0x6AB2A0, as hand9i's stand-in) holding a text of its own or, at times, the one staged at 0x7300 (held once more)
static U *__thiscall h9zh_label(U *self, U a, H9cText **name, U how) {
    h9i_text(self, a, name, how);
    if (dev_next() % 3 == 0) {
        H9cText *const staged = *arena<H9cText *>(0x7300);
        staged->holders++, self[0x114 / 4] = (U)(uintptr_t)staged;
    }
    return self;
}
// what a thing says it is called (its call 0x34: made where asked)
static H9cText **__thiscall h9zh_called(void *self, H9cText **out) { dev_note(0x34, h6_at(self)); *out = h9c_new(true); return out; }
// a menu's entry (0x62E550: its picture, two noughts and a look)
static U *__thiscall h9zh_entry(U *self, U picture, U a, U b, U look) { h6_note<0x62e550>((U)(uintptr_t)self, picture, a, b, look), h9i_window(self); return self; }
static Result h9zh_run(void *fn, U at, int arguments) {
    Result got = h9zg_run(fn, at, arguments);
    for (U g : h9zh_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
static void h9zh_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zg_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    // (a scope given at times, and either scope known already or not: the earlier set-ups give neither)
    a[0] = r.range(0, 2) ? A(0x1d00) : 0;
    for (U in : {0x1d00u, 0x1d40u}) arena<U>(in)[1] = r.range(0, 2);
    switch (at) {
    case 0x791670:
        // a name given or none; the owner; the employee (of the kind 0x1306C7C or not); where the game keeps the background, its size, the content's place
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = A(0x7400);
        h9ze_thing_of_kinds(r);
        h9h_give(0x1306c7c, r.range(0, 3)), h9h_give(0x10ef990, r.next());
        for (U g : {0x1306a8cu, 0x1306a90u, 0x10ef9b0u, 0x10ef9b4u, 0x10ef9a8u, 0x10ef9acu}) h9h_give(g, h9zh_bits(r));
        g_h9h_calls[0x20 / 4] = (void *)h9ze_row_size;
        g_h9y_made_at = 0;
        break;
    case 0xa08010:
        // a name given or none; saving or not (other bytes above); the two kept; a building store or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.range(0, 2) | (r.next() & 0xffffff00), a[3] = r.next(), a[4] = r.next();
        h9h_give(0x1341dcc, r.range(0, 2) ? A(0x7400) : 0);
        g_h9y_made_at = 0;
        break;
    case 0x690580:
        // a name given or none; the look (any bits); the window's own scope (known or not yet)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        h9h_give(0x12f8498, A(0x1e00)), arena<U>(0x1e00)[1] = r.range(0, 2), arena<U>(0x1e00)[2] = r.range(0, 2) ? A(0x1d80) : 0;
        g_h9y_made_at = 0;
        break;
    case 0x63ccb0:
        // a name given or none; the owner, a and b; dark or not (other bytes above)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = r.next(), a[4] = r.next(), a[5] = r.range(0, 2) | (r.next() & 0xffffff00);
        h9h_give(0x12f9420, r.next()), h9h_give(0x1303524, r.next());
        g_h9y_made_at = 0;
        break;
    case 0xb522e0:
        // a name given or none; the sixteen words copied
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        for (U k = 0; k < 16; k++) h9h_give(0x10f2fa0 + 4 * k, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x608b40:
        // a name given or none; the owner; sound on or off; the volumes
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        h9h_give(0x10ed834, r.range(0, 2) ? r.next() : r.range(0, 3) - 1), h9h_give(0x10eca08, r.next());
        for (U g : {0x10edd40u, 0x10edd48u, 0x1341374u, 0x12f5238u, 0x1341488u, 0x12f83fcu, 0x134148cu, 0x10eee90u, 0x10eee94u, 0x10eee98u, 0x10eee9cu, 0x10eeea0u, 0x1305f38u, 0x12f7e10u, 0x10eea9cu, 0x10eeaa0u, 0x10eeaa4u, 0x10eeaa8u}) h9h_give(g, h9zh_bits(r));
        g_h9y_made_at = 0;
        break;
    case 0x994e60:
        // a name given or none; the owner
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x544250:
        // a name given or none; what it is for (the picture there or not: its stand-in)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x9c1af0:
        // a name given or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        g_h9y_made_at = 0;
        break;
    case 0x681cc0:
        // a name given or none; the text (held by its giver)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = A(0x7300), arena<U>(0x7300)[0] = (U)(uintptr_t)h9c_new(true);
        g_h9y_made_at = 0;
        break;
    case 0x9c34b0:
        // a name given or none; the five pictures
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        for (U k = 0; k < 5; k++) h9h_give(0x10eee90 + 4 * k, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x6d4920:
        // a name given or none; the thing (its calls at 0x7480)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = A(0x7400), arena<U>(0x7400)[0] = A(0x7480), arena<void *>(0x7480)[0x34 / 4] = (void *)h9zh_called;
        g_h9y_made_at = 0;
        break;
    case 0x62e0b0:
        // a name given or none; the entries' pictures and words
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        for (U k = 0; k < 2; k++) h9h_give(0x10eeaa0 + 8 * k, r.next()), h9h_give(0x10eea9c + 8 * k, A(0x7500 + 0x20 * k));
        strcpy(arena<char>(0x7500), "First"), strcpy(arena<char>(0x7520), "Second");
        g_h9y_made_at = 0;
        break;
    }
    (void)A, (void)a;
}
static std::vector<std::pair<uint32_t, void *>> h9zh_stubs() {
    using Stub = std::pair<uint32_t, void *>;
    std::vector<Stub> own = h9zg_stubs();
    for (const Stub &o : std::initializer_list<Stub>{Stub{0x665af0, (void *)&h9i_made<0x665af0, U>}, Stub{0x6aae60, (void *)&h9i_made<0x6aae60, U>},
                                                         Stub{0x7e36e0, (void *)&h9i_made<0x7e36e0, U, U>}, Stub{0x7e2e60, (void *)&h9i_made<0x7e2e60, U, U>},
                                                         Stub{0x6ab170, (void *)h9ze_row_size},
                                                         Stub{0x688e50, (void *)h9zh_file_dialog}, Stub{0xa048f0, (void *)h9zh_store}, Stub{0xa06ea0, (void *)h9zh_folder}, Stub{0x800250, (void *)&h9j_done<0x800250>},
                                                         Stub{0x67c370, (void *)&h9i_made<0x67c370, U>}, Stub{0x5f7c50, (void *)&h9i_made<0x5f7c50, U, U, U>}, Stub{0x5fe8a0, (void *)&h9j_done<0x5fe8a0>},
                                                         Stub{0xbd2740, (void *)&h9j_done<0xbd2740>}, Stub{0xbd1940, (void *)h9d_id}, Stub{0xbd34e0, (void *)h9zb_key},
                                                         Stub{0xbd1420, (void *)h9k_is_well}, Stub{0xbcfef0, (void *)h9d_wide}, Stub{0x468450, (void *)h9j_says},
                                                         Stub{0x543ea0, (void *)&h9j_done<0x543ea0>}, Stub{0x67be80, (void *)h9k_button}, Stub{0x41cb90, (void *)h9zh_picture},
                                                         Stub{0x9b2340, (void *)&h9i_made<0x9b2340>},
                                                         Stub{0x6ab2a0, (void *)h9zh_label}, Stub{0x4533c0, (void *)h9g_flag}, Stub{0x681c00, (void *)h9ze_row_size},
                                                         Stub{0x6a9e50, (void *)&h6t<0x6a9e50, U, U>}, Stub{0x67dac0, (void *)&h9i_made<0x67dac0, U>},
                                                         Stub{0x679fb0, (void *)&h9d_named<0x679fb0, U>}, Stub{0x62e550, (void *)h9zh_entry}, Stub{0x67bb20, (void *)&h9h_c_text<0x67bb20>}})   // (the date's size, through its own vtable)
        own.push_back(o);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZH(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zh_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zh_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZH(0x791670, 0x1306af0, 4), H9ZH(0xa08010, 0x1342260, 5), H9ZH(0x690580, 0x12f849c, 3), H9ZH(0x63ccb0, 0x12f7ea4, 6), H9ZH(0xb522e0, 0x13cea4c, 2), H9ZH(0x608b40, 0x12f5724, 3), H9ZH(0x994e60, 0x1341374, 3), H9ZH(0x544250, 0x12f5238, 3), H9ZH(0x9c1af0, 0x1341488, 2), H9ZH(0x681cc0, 0x12f83fc, 3), H9ZH(0x9c34b0, 0x134148c, 2), H9ZH(0x6d4920, 0x1305f38, 3), H9ZH(0x62e0b0, 0x12f7e10, 2)};
#undef H9ZH
        const std::vector<Stub> own = h9zh_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zh_all);
            quick(t);
        }
    }
#endif
