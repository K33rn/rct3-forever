// Hand-written batch 9zj (forever/src/rewrite/hand9zj.cpp): more windows, set up as hand9zi.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zj_globals() {
    std::vector<uint32_t> v = h9zi_all;
    for (U g : {0x1342910u, 0x12f4670u, 0x12f9570u, 0x13413d8u, 0x12f8448u, 0x13ce9e8u, 0x1306aecu, 0x10f2900u, 0x10ef98cu, 0x1306cc4u, 0x130615cu, 0x1103c00u, 0x1103b28u, 0x1106e38u, 0x13428a0u, 0x12f8468u, 0x1305c1cu, 0x10ef1a8u, 0x10ef1acu, 0x1302bd8u, 0x1301e2cu, 0x10ef1a4u, 0x1305cfcu, 0x10ef25cu})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zj_all = h9zj_globals();
// a table of pairs made n long (0x99BDE0): its entries put at 0x14000 (room for 5000 pairs, to 0x1DC40), noted by n and the storage it had (let go when there was one)
static void __thiscall h9zj_pairs(U *table, U n) { dev_note(0x99bde0, h6_at(table)), dev_note(0x99bde0, n), dev_note(0x99bde0, table[0]); table[0] = (U)(uintptr_t)arena<void>(0x14000); table[1] = n; }
// handles (0x805700 for an object: the one staged at 0x1E900; 0x805750 the empty one: at 0x1EA00), noted by what they were asked for
static void *__fastcall h9zj_handle_for(void *object) { dev_note(0x805700, h6_at(object)); return arena<void>(0x1e900); }
static void *__cdecl h9zj_null_handle() { dev_note(0x805750, 0); return arena<void>(0x1ea00); }
// the curved background (0x669750) given a reference by value, as details_titles.inc's stand-in: noted (its handle, its links, whether it is
// its own owner where it lies, whether it is first in the list), then out of the list again as its destructor would (no stack address left)
struct H9zjReference { U w[5]; };
static void *__thiscall h9zj_background(U *self, void *scope, H9cText **name, U value, U part, H9zjReference ref) {
    dev_note(0x669750, h6_at(self)), dev_note(0x669750, h6_at(scope)), h9c_note(0x669750, *name), dev_note(0x669750, value), dev_note(0x669750, h6_at((void *)(uintptr_t)part));
    dev_note(0x669750, ref.w[0]), dev_note(0x669750, h6_at((void *)(uintptr_t)ref.w[1])), dev_note(0x669750, h6_at((void *)(uintptr_t)ref.w[2]));
    dev_note(0x669750, h6_at((void *)(uintptr_t)ref.w[3])), dev_note(0x669750, ref.w[4] == (U)(uintptr_t)&ref);
    U *const next = (U *)(uintptr_t)ref.w[2], *const head = (U *)(uintptr_t)ref.w[3];
    dev_note(0x669750, head[0] == (U)(uintptr_t)&ref.w[2]), dev_note(0x669750, next[1] == (U)(uintptr_t)&ref.w[2]);
    head[0] = (U)(uintptr_t)next, next[1] = (U)(uintptr_t)head;
    h9d_window(self);
    return self;
}
// the game's list finding something for a number (0x45EEA0) and what an entry gives (0x465860)
static U __thiscall h9zj_find(void *self, int which) { dev_note(0x45eea0, h6_at(self)), dev_note(0x45eea0, (U)which); return dev_next(); }
static U __thiscall h9zj_entry_gives(void *self) { dev_note(0x465860, h6_at(self)); return dev_next(); }
static void h9zj_null_list(Rng &r) {   // the empty handle's list: empty, or one reference in it already
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    const U h = 0x1ea00;
    arena<U>(h + 0x20)[0] = A(h + 0x80);
    if (r.range(0, 2)) arena<U>(h + 0x80)[0] = A(h + 0x80), arena<U>(h + 0x84)[0] = A(h + 0x80);
    else arena<U>(h + 0x80)[0] = A(h + 0xa0), arena<U>(h + 0x84)[0] = A(h + 0xa0), arena<U>(h + 0xa0)[0] = A(h + 0x80), arena<U>(h + 0xa4)[0] = A(h + 0x80);
}
// a window's name part given its name (0x6A0F40: noted by it), and the fresh table a name is found in (0xBDBD90 made, giving one of the
// next numbers; 0xBD99E0 let go): on the stack, so not noted by place
static void __thiscall h9zj_name_part(void *self, H9cText **name) { dev_note(0x6a0f40, h6_at(self)), h9c_note(0x6a0f40, *name); }
static U __thiscall h9zj_fresh_table(void *) { dev_note(0xbdbd90, 1); return dev_next(); }
static void __thiscall h9zj_fresh_gone(void *) { dev_note(0xbd99e0, 1); }
static Result h9zj_run(void *fn, U at, int arguments) {
    Result got = h9zi_run(fn, at, arguments);
    for (U g : h9zj_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
static void h9zj_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zi_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0xa49240:
        // a name given or none; a to e; the text given (its holders)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        for (U k = 2; k < 7; k++) a[k] = r.next();
        a[7] = A(0x7300), arena<U>(0x7300)[0] = (U)(uintptr_t)h9c_new(true);
        g_h9y_made_at = 0;
        break;
    case 0x48fd90:
        // a name given or none; the game's colour
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9h_give(0x12f9570, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x99cf40:
        // a name given or none; the source
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0x68b1a0:
        // a name given or none; the byte kept (other bytes above it)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        g_h9y_made_at = 0;
        break;
    case 0xb4d470:
    case 0x78fec0:
        // a name given or none; the value; the object; the handles' lists (empty, or one reference in them already)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = A(0x1e000);
        for (U h : {0x1e900u, 0x1ea00u}) {
            arena<U>(h + 0x20)[0] = A(h + 0x80);
            if (r.range(0, 2)) arena<U>(h + 0x80)[0] = A(h + 0x80), arena<U>(h + 0x84)[0] = A(h + 0x80);
            else arena<U>(h + 0x80)[0] = A(h + 0xa0), arena<U>(h + 0x84)[0] = A(h + 0xa0), arena<U>(h + 0xa0)[0] = A(h + 0x80), arena<U>(h + 0xa4)[0] = A(h + 0x80);
        }
        h9h_give(at == 0xb4d470 ? 0x10f2900 : 0x10ef98c, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x7b1930: {
        // a name given or none; the empty handle's list (empty, or one reference in it already)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        const U h = 0x1ea00;
        arena<U>(h + 0x20)[0] = A(h + 0x80);
        if (r.range(0, 2)) arena<U>(h + 0x80)[0] = A(h + 0x80), arena<U>(h + 0x84)[0] = A(h + 0x80);
        else arena<U>(h + 0x80)[0] = A(h + 0xa0), arena<U>(h + 0x84)[0] = A(h + 0xa0), arena<U>(h + 0xa0)[0] = A(h + 0x80), arena<U>(h + 0xa4)[0] = A(h + 0x80);
        g_h9y_made_at = 0;
        break;
    }
    case 0x6ff630: {
        // a name given or none; a; the text given (held by the caller alone at times, so let go here)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        H9cText *const text = h9c_new(true);
        a[3] = (U)(uintptr_t)text, ((U *)text)[0] = r.range(0, 3) ? r.range(1, 4) : 0;
        g_h9y_made_at = 0;
        break;
    }
    case 0x42e060:
        // a name given or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9zj_null_list(r);
        g_h9y_made_at = 0;
        break;
    case 0x41d4c0: {
        // a name given or none; which (in the list's range or not); the owner; the game's list (its entries, how many, its spare)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        U *const list = arena<U>(0x1ec00);
        list[0x14 / 4] = A(0x1ec80), list[0x18 / 4] = r.range(0, 9), list[0x1c / 4] = A(0x1ed00);
        for (U k = 0; k < 8; k++) arena<U>(0x1ec80)[k] = A(0x1ed40 + 0x10 * k);
        a[2] = r.range(0, 4) ? r.range(0, 10) : (U)-(int)r.range(1, 3), a[3] = r.next();
        h9h_give(0x1106e38, A(0x1ec00));
        g_h9y_made_at = 0;
        break;
    }
    case 0xa36280:
    case 0x687f30:
    case 0x6a07e0:
        // a name given or none; the owner, or how (its bit 2 set or not); the game's values and colours
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        for (U g : {0x10ef1a8u, 0x10ef1acu, 0x1302bd8u, 0x1301e2cu, 0x10ef1a4u, 0x1305cfcu, 0x10ef25cu}) h9h_give(g, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x6af7e0:
        // a name given or none; the game's list of windows (empty, or one in it already)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        if (r.range(0, 2)) arena<U>(0x1ef80)[0] = A(0x1ef80), arena<U>(0x1ef84)[0] = A(0x1ef80);
        else arena<U>(0x1ef80)[0] = A(0x1efa0), arena<U>(0x1ef84)[0] = A(0x1efa0), arena<U>(0x1efa0)[0] = A(0x1ef80), arena<U>(0x1efa4)[0] = A(0x1ef80);
        h9h_give(0x10ef25c, A(0x1ef80));
        g_h9y_made_at = 0;
        break;
    }
    (void)A, (void)a;
}
static std::vector<std::pair<uint32_t, void *>> h9zj_stubs() {
    using Stub = std::pair<uint32_t, void *>;
    std::vector<Stub> own = h9zi_stubs();
    for (const Stub &o : std::initializer_list<Stub>{Stub{0x619180, (void *)&h9d_named<0x619180, U, U, U, U>}, Stub{0x99bde0, (void *)h9zj_pairs}, Stub{0x6ad0b0, (void *)&h9j_done<0x6ad0b0, U>},
                                                         Stub{0x805700, (void *)h9zj_handle_for}, Stub{0x805750, (void *)h9zj_null_handle}, Stub{0x669750, (void *)h9zj_background},
                                                         Stub{0x45eea0, (void *)h9zj_find}, Stub{0x465860, (void *)h9zj_entry_gives},
                                                         Stub{0x6a43e0, (void *)&h9d_named<0x6a43e0, U>}, Stub{0x6a0560, (void *)&h9j_done<0x6a0560>},
                                                         Stub{0x6a0f40, (void *)h9zj_name_part}, Stub{0xbdbd90, (void *)h9zj_fresh_table}, Stub{0xbd99e0, (void *)h9zj_fresh_gone}, Stub{0x4040f0, (void *)h9c_ref}})
        own.push_back(o);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZJ(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zj_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zj_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZJ(0xa49240, 0x1342910, 8), H9ZJ(0x48fd90, 0x12f4670, 2), H9ZJ(0x99cf40, 0x13413d8, 3), H9ZJ(0x68b1a0, 0x12f8448, 3), H9ZJ(0xb4d470, 0x13ce9e8, 4), H9ZJ(0x78fec0, 0x1306aec, 4), H9ZJ(0x7b1930, 0x1306cc4, 2), H9ZJ(0x6ff630, 0x130615c, 4), H9ZJ(0x42e060, 0x1103c00, 2), H9ZJ(0x41d4c0, 0x1103b28, 4), H9ZJ(0xa36280, 0x13428a0, 3), H9ZJ(0x687f30, 0x12f8468, 2), H9ZJ(0x6a07e0, 0x1305c1c, 3), H9ZJ(0x6af7e0, 0x1305cfc, 2)};
#undef H9ZJ
        const std::vector<Stub> own = h9zj_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (s.first != c.at && std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zj_all);
            quick(t);
        }
    }
#endif
