// Hand-written batch 9zn (forever/src/rewrite/hand9zn.cpp): destructors and the like, set up as hand9zm.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zn_globals() {
    std::vector<uint32_t> v = h9zm_all;
    for (U g : {0x10ff9c4u, 0x13ce688u, 0x1341850u, 0x1106d20u, 0x1106d34u, 0x1106d38u, 0x130aad8u, 0x133a274u, 0x1306190u, 0x10ec9f8u, 0x12f4b78u, 0x12f4f50u, 0x13429d4u, 0x1341324u, 0x13429b8u, 0x134131cu})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zn_all = h9zn_globals();
// a thing deleted (its table's slot 0): noted; and one in a list (at 0x1F000: how many are left, the first at +8) that takes itself off
static void __thiscall h9zn_deleted(void *self, U how) { dev_note(0xde1e7e, h6_at(self)), dev_note(0xde1e7e, how); }
static void __thiscall h9zn_unlinks(void *self, U how) {
    dev_note(0x115c, h6_at(self)), dev_note(0x115c, how);
    U *const list = arena<U>(0x1f000);
    if (--list[0]) list[2] = (U)(uintptr_t)arena<void>(0x1f200 + 0x40 * list[0]);
}
static void *g_h9zn_deleting[1] = {(void *)h9zn_deleted}, *g_h9zn_unlinking[1] = {(void *)h9zn_unlinks}, *g_h9zn_deleting4[2] = {nullptr, (void *)h9zn_deleted};
static void __thiscall h9zn_let_go(void *self, U handle) { dev_note(0x409c80, h6_at(self)), dev_note(0x409c80, handle); }
static void __stdcall h9zn_array_ended(void *items, U size, U count, U ends) { for (U v : {h6_at(items), size, count, ends}) dev_note(0xddcf39, v); }
// a member at times holding a thing (at ROOM, deleted through its table when DELETES), at times none
static void h9zn_maybe(Rng &r, U member, U room, bool deletes = false) {
    arena<U>(0x100 + member)[0] = r.range(0, 3) ? (U)(uintptr_t)arena<void>(room) : 0;
    if (deletes) arena<U>(room)[0] = (U)(uintptr_t)g_h9zn_deleting;
}
// a stream copied (0xBD9C10: the copy, made on the stack, remembers what it copies), a file opened by its path as that copy is (0xBDAA50: it takes
// the copy by value) and a stream made as another (0xBD9BA0)
struct H9znCopy { U w[13]; };
static void *__thiscall h9zn_copied(U *copy, const void *from) { dev_note(0xbd9c10, h6_at(from)); copy[0] = h6_at(from) ^ 0xc0c0; return copy; }
static void *__fastcall h9zn_named_file(void *out, const char *path, H9znCopy copy) { dev_note(0xbdaa50, (U)(uintptr_t)path), dev_note(0xbdaa50, copy.w[0]), ((U *)out)[13] = 0xf11e; return out; }
static void *__thiscall h9zn_made_as(void *self, U as) { dev_note(0xbd9ba0, as); return self; }
// the setting asked (0x40EF90: its byte +0x14 says themed), a name looked up in a stream (0x44E2A0), memory (0xBCDFC0, none when asked) and a
// model made (0x86D3A0)
static U g_h9zn_memory;
static U __cdecl h9zn_setting() { dev_note(0x40ef90, 1); return (U)(uintptr_t)arena<void>(0x1f000); }
static U __thiscall h9zn_name(void *room, U name, U table, U flag) { dev_note(0x44e2a0, h9zm_where(room)), dev_note(0x44e2a0, name), dev_note(0x44e2a0, h9zm_where((void *)(uintptr_t)table)), dev_note(0x44e2a0, flag); return (U)(uintptr_t)arena<void>(0x1f100); }
static U __cdecl h9zn_memory(U size) { dev_note(0xbcdfc0, size); return g_h9zn_memory; }
static U __thiscall h9zn_model(void *self, U a, U b, U c, U d, U e, U f, U g) {
    dev_note(0x86d3a0, h6_at(self));
    for (U v : {a, b, c, d, e, f, g}) dev_note(0x86d3a0, v);
    return dev_next();
}
// a text named in a stream (0x403F30, 0x703A90), an event name made (0xBECA40) and heard in a scope (0xBECC10)
template <U AT> static void *__thiscall h9zn_named(void *self, U name, U stream, U flag) {
    dev_note(AT, h6_at(self)), dev_note(AT, name), dev_note(AT, h9zm_where((void *)(uintptr_t)stream)), dev_note(AT, flag);
    return self;
}
static void *__thiscall h9zn_event(void *room, U event, U part) { dev_note(0xbeca40, event), dev_note(0xbeca40, part); return room; }
static void __thiscall h9zn_heard(void *scope, void *) { dev_note(0xbecc10, h6_at(scope)); }
// an object's handle (0x805700: its list of references at +0x20) and a part made given a value (0xCD2B30)
static U __fastcall h9zn_handle(void *object) { dev_note(0x805700, h6_at(object)); return (U)(uintptr_t)arena<void>(0x1f600); }
static void __thiscall h9zn_made_given(void *self, U value) { dev_note(0xcd2b30, h6_at(self)), dev_note(0xcd2b30, value); }
static void *g_h9zn_fn;
static U g_h9zn_given;
static void __thiscall h9zn_given_by_self(void *self) { g_h9zn_given = ((U(__thiscall *)(void *))g_h9zn_fn)(self); }
static Result h9zn_run(void *fn, U at, int arguments) {
    g_h9zn_fn = fn, g_h9zn_given = 0;
    const bool keeps = at == 0x702fa0 || at == 0xb046c0 || at == 0x9e24b0 || at == 0xb11f20 || at == 0x7e4230 || at == 0xb03470 || at == 0x7efa20 || at == 0x730800 || at == 0x982dc0 || at == 0x403210 || at == 0x403020;
    Result got = h9zm_run(keeps ? (void *)h9zn_given_by_self : fn, at, arguments);
    got.i = got.i * 31 + g_h9zn_given;
    for (U g : {0x10ff9c4u, 0x13ce688u, 0x1341850u, 0x1106d20u, 0x1106d34u, 0x1106d38u, 0x130aad8u, 0x133a274u, 0x1306190u, 0x10ec9f8u, 0x12f4b78u, 0x12f4f50u, 0x13429d4u, 0x1341324u, 0x13429b8u, 0x134131cu}) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
static void h9zn_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zm_set_up(r, at, scope);
    for (U g : {0x10ff9c4u, 0x13ce688u, 0x1341850u, 0x1106d20u, 0x1106d34u, 0x1106d38u, 0x130aad8u, 0x133a274u, 0x1306190u, 0x10ec9f8u, 0x12f4b78u, 0x12f4f50u, 0x13429d4u, 0x1341324u, 0x13429b8u, 0x134131cu}) h9h_give(g, r.next());
    switch (at) {
    case 0xa0acb0:
    case 0x452bd0:
        break;
    case 0x702fa0: {
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x100 + k)[0] = r.next();
        const U rows = r.range(0, 4), columns = r.range(0, 4);
        arena<U>(0x100 + 0x70)[0] = rows, arena<U>(0x100 + 0x6c)[0] = columns, arena<U>(0x100 + 0x94)[0] = A(0x1f300);
        for (U k = 0; k < rows * columns; k++) arena<U>(0x1f300)[k] = r.range(0, 3) ? r.next() : 0xffffffff;
        h9zn_maybe(r, 0x60, 0x1f400);
        for (U k = 0; k < 4; k++) h9zn_maybe(r, 0x98 + 4 * k, 0x1f500 + 0x40 * k, true);
        break;
    }
    case 0xb046c0: {
        for (U k = 0; k < 0x300; k += 4) arena<U>(0x100 + k)[0] = r.next();
        const U things = r.range(0, 3);
        arena<U>(0x100 + 0x22c)[0] = A(0x1f000), arena<U>(0x1f000)[0] = things, arena<U>(0x1f000)[2] = things ? A(0x1f200 + 0x40 * things) : 0;
        for (U k = 1; k <= 3; k++) arena<U>(0x1f200 + 0x40 * k)[0] = (U)(uintptr_t)g_h9zn_unlinking;
        h9zn_maybe(r, 0x2d4, 0x1f400);
        break;
    }
    case 0x7bb970:
        arena<U>(0x60)[0] = A(0x1f000);
        arena<U>(0x1f000 + 0x18)[0] = r.range(0, 3) ? A(0x1f100) : 0, arena<U>(0x1f100)[0] = (U)(uintptr_t)g_h9zn_deleting;
        break;
    case 0xb11f20: {
        for (U k = 0; k < 0x80; k += 4) arena<U>(0x100 + k)[0] = r.next();
        const U parts = r.range(0, 3);
        arena<U>(0x100 + 0x60)[0] = parts, arena<U>(0x100 + 0x54)[0] = A(0x1f300);
        for (U k = 0; k < parts; k++) arena<U>(0x1f300)[k] = r.range(0, 3) ? A(0x1f500 + 0x40 * k) : 0, arena<U>(0x1f500 + 0x40 * k)[0] = (U)(uintptr_t)g_h9zn_deleting;
        h9zn_maybe(r, 0x40, 0x1f410), arena<U>(0x1f40c)[0] = r.range(0, 5);
        break;
    }
    case 0x617440:
        arena<uint8_t>(0x100)[0] = (uint8_t)r.range(0, 1), arena<U>(0x60)[0] = r.next() & ~0xffu | r.range(0, 1);
        break;
    case 0x7e4230:
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0xc0)[0] = r.range(0, 2) ? r.range(0, 9) : r.next() | 0x80000000u;
        h9zn_maybe(r, 0xbc, 0x1f000, true), h9zn_maybe(r, 0xa4, 0x1f100);
        break;
    case 0xb03470:
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0x90)[0] = A(0x1f000), arena<U>(0x100 + 0x94)[0] = A(0x1f100), arena<U>(0x1f000)[1] = A(0x190), arena<U>(0x1f100)[0] = A(0x190);
        h9zn_maybe(r, 0x8c, 0x1f200);
        break;
    case 0x7efa20:
        for (U k = 0; k < 0x60; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0x40)[0] = A(0x1f000), arena<U>(0x1f000)[0] = r.range(1, 2), arena<U>(0x1f000)[3] = r.next();
        break;
    case 0x730800:
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x100 + k)[0] = r.next();
        h9zn_maybe(r, 0xd0, 0x1f000, true);
        for (U k = 0; k < 2; k++) h9zn_maybe(r, 0xd4 + 4 * k, 0x1f100 + 0x40 * k), arena<U>(0x1f100 + 0x40 * k)[0] = (U)(uintptr_t)g_h9zn_deleting4;
        break;
    case 0x982dc0: {
        for (U k = 0; k < 0x60; k += 4) arena<U>(0x100 + k)[0] = r.next();
        const U sounds = r.range(0, 3);
        arena<U>(0x100 + 0x40)[0] = sounds;
        h9zn_maybe(r, 0x38, 0x1f300);
        if (!arena<U>(0x100 + 0x38)[0]) arena<U>(0x100 + 0x40)[0] = 0;
        for (U k = 0; k < sounds; k++) arena<U>(0x1f300)[k] = r.range(0, 3) ? A(0x1f500 + 0x40 * k) : 0, arena<U>(0x1f500 + 0x40 * k)[0] = (U)(uintptr_t)g_h9zn_deleting4;
        break;
    }
    case 0x93d580:
        h9h_give(0x133a274, r.range(0, 3) ? A(0x1f000) : 0), arena<U>(0x1f000)[0] = (U)(uintptr_t)g_h9zn_deleting;
        break;
    case 0x403210:
    case 0x403020:
        for (U k = 0; k < 0x30; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<uint8_t>(0x100 + 0x1c)[0] = (uint8_t)(r.range(0, 1) * r.range(1, 255)), arena<uint8_t>(0x100 + 0x24)[0] = (uint8_t)(r.range(0, 1) * r.range(1, 255));
        break;
    case 0xb03220:
        for (U k = 0; k < 0xa0; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = A(0x1f400), arena<U>(0x60)[1] = A(0x1f410), arena<U>(0x60)[2] = A(0x1f200);
        for (U k = 0; k < 6; k++) arena<float>(0x1f400)[k] = (float)r.range(-4000, 4000) / 7.0f;
        arena<U>(0x1f200)[0] = A(0x1f300), arena<U>(0x1f300)[1] = A(0x1f340);
        arena<uint8_t>(0x1f000 + 0x14)[0] = (uint8_t)(r.range(0, 1) * r.range(1, 255));
        g_h9zn_memory = r.range(0, 3) ? A(0x1f500) : 0;
        break;
    case 0x703c70:
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.range(0, 1) ? A(0x1f000) : 0, arena<uint8_t>(0x1f004)[0] = (uint8_t)r.range(0, 1);
        h9h_give(0x1306190, A(0x1f100)), arena<uint8_t>(0x1f104)[0] = (uint8_t)r.range(0, 1);
        break;
    case 0x4b6890:
    case 0x4df960:
    case 0xa644a0:
    case 0x98e760: {
        for (U k = 0; k < 0x280; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.range(0, 1) ? A(0x1f000) : 0, arena<uint8_t>(0x1f004)[0] = (uint8_t)r.range(0, 1);
        const U own = at == 0x4b6890 ? 0x12f4b78 : at == 0x4df960 ? 0x12f4f50 : at == 0xa644a0 ? 0x13429d4 : 0x1341324;
        h9h_give(own, A(0x1f100)), arena<uint8_t>(0x1f104)[0] = (uint8_t)r.range(0, 1);
        h9h_give(0x10ec9f8, r.next());
        arena<U>(0x1f600 + 0x20)[0] = A(0x1f700), arena<U>(0x1f700)[0] = A(0x1f740);
        break;
    }
    case 0x9e24b0:
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x100 + k)[0] = r.next();
        h9h_give(0x1341850, r.range(0, 2) ? A(0x100) : r.next());
        h9zn_maybe(r, 0x4c, 0x1f400);
        h9zn_maybe(r, 0x2c, 0x1f510), arena<U>(0x1f500)[0] = r.range(0, 5);
        h9zn_maybe(r, 0x20, 0x1f610), arena<U>(0x1f600)[0] = r.range(0, 5);
        break;
    }
}
static std::vector<std::pair<uint32_t, void *>> h9zn_stubs() {
    std::vector<std::pair<uint32_t, void *>> own = h9zm_stubs();
    for (const auto &s : std::initializer_list<std::pair<uint32_t, void *>>{
             {0x409c80, (void *)h9zn_let_go}, {0xddcf39, (void *)h9zn_array_ended}, {0xcc2090, (void *)&h9zm_on<0xcc2090>}, {0x8fb110, (void *)&h9zm_on<0x8fb110>},
             {0xb02320, (void *)&h9zm_on<0xb02320>}, {0x86a0d0, (void *)&h9zm_on<0x86a0d0>}, {0x40f730, (void *)&h9zm_on<0x40f730>}, {0x4b48a0, (void *)&h9zm_on<0x4b48a0>},
             {0xb11ea0, (void *)&h9zm_on<0xb11ea0>}, {0xbd9c10, (void *)h9zn_copied}, {0xbdaa50, (void *)h9zn_named_file}, {0xbd9ba0, (void *)h9zn_made_as}, {0x49ebd0, (void *)h9zn_let_go}, {0x982d50, (void *)&h9zm_on<0x982d50>},
             {0xbdbd90, (void *)&h9zm_on<0xbdbd90>}, {0xbd1550, (void *)&h9zm_on<0xbd1550>}, {0x40ef90, (void *)h9zn_setting}, {0x44e2a0, (void *)h9zn_name},
             {0xbd14e0, (void *)&h9zl_noted<0xbd14e0, U>}, {0xbcdfc0, (void *)h9zn_memory}, {0x86d3a0, (void *)h9zn_model},
             {0x8fb150, (void *)&h9zm_on<0x8fb150>}, {0x403f30, (void *)&h9zn_named<0x403f30>}, {0x703a90, (void *)&h9zn_named<0x703a90>},
             {0xbeca40, (void *)h9zn_event}, {0xbecc10, (void *)h9zn_heard}, {0xbec5e0, (void *)&h9zm_on<0xbec5e0>},
             {0x805700, (void *)h9zn_handle}, {0xcd2b30, (void *)h9zn_made_given}, {0x4b4740, (void *)&h9zm_on<0x4b4740>}, {0xcd7bb0, (void *)&h9zm_on<0xcd7bb0>}})
        own.push_back(s);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZN(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zn_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zn_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZN(0xa0acb0, 0, 0), H9ZN(0x452bd0, 0, 0), H9ZN(0x702fa0, 0, 0), H9ZN(0xb046c0, 0, 0), H9ZN(0x9e24b0, 0, 0), H9ZN(0x7bb970, 0, 1), H9ZN(0xb11f20, 0, 0), H9ZN(0x617440, 0, 1), H9ZN(0x7e4230, 0, 0), H9ZN(0xb03470, 0, 0), H9ZN(0x7efa20, 0, 0), H9ZN(0x730800, 0, 0), H9ZN(0x982dc0, 0, 0), H9ZN(0x93d580, 0, 0), H9ZN(0x403210, 0, 0), H9ZN(0x403020, 0, 0), H9ZN(0xb03220, 0, 3), H9ZN(0x703c70, 0, 1), H9ZN(0x4b6890, 0, 1), H9ZN(0x4df960, 0, 1), H9ZN(0xa644a0, 0, 1), H9ZN(0x98e760, 0, 1)};
#undef H9ZN
        const std::vector<Stub> own = h9zn_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (s.first != c.at && std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zn_all);
            quick(t);
        }
    }
#endif
