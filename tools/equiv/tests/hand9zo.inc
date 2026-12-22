// Hand-written batch 9zo (forever/src/rewrite/hand9zo.cpp): constructors and destructors, set up as hand9zn.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zo_globals() {
    std::vector<uint32_t> v = h9zn_all;
    for (U g : {0x12f84c8u, 0x12f84b0u, 0x12f84b4u, 0x12f84b8u, 0x12f861cu, 0x10eedb4u, 0x10eedccu, 0x1341470u, 0x10eee90u, 0x13cde54u, 0x12f4620u, 0x10ec9e8u})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zo_all = h9zo_globals();
// the empty handle (0x805750: its list of references at +0x20), the movers' list (0x846590) and a mover put in it (0x846410)
static U __cdecl h9zo_empty_handle() { dev_note(0x805750, 1); return (U)(uintptr_t)arena<void>(0x1f680); }
static U __cdecl h9zo_movers() { dev_note(0x846590, 1); return (U)(uintptr_t)arena<void>(0x1f800); }
static U __thiscall h9zo_listed(void *list, void *item) { dev_note(0x846410, h6_at(list)), dev_note(0x846410, h6_at(item)); return dev_next(); }
// a reference kept (each ObjectRef::Assign): what it was given noted, by what is in it (it may be made for the moment, on the stack); and one let go
// (0x40F730): taken out of its handle's list
template <U AT> static void __thiscall h9zo_assigned(void *to, const U *from) {
    dev_note(AT, h6_at(to)), dev_note(AT, h9zm_where(from)), dev_note(AT, from[0]), dev_note(AT, h6_at((void *)(uintptr_t)from[1]));
    dev_note(AT, h6_at((void *)(uintptr_t)from[5])), dev_note(AT, from[6] & 0xff);
}
static void __thiscall h9zo_let_go(U *reference) {
    dev_note(0x40f730, reference[0]), dev_note(0x40f730, h6_at((void *)(uintptr_t)reference[5]));
    U *const next = (U *)(uintptr_t)reference[2], *const before = (U *)(uintptr_t)reference[3];
    before[0] = reference[2], next[1] = reference[3];
}
template <U AT> static void *__thiscall h9zo_made4(void *self, U a, U b, U c, U d) {
    dev_note(AT, h6_at(self)), dev_note(AT, a), dev_note(AT, b), dev_note(AT, c), dev_note(AT, d);
    return self;
}
template <U AT> static void *__thiscall h9zo_made(void *self, U a, U b, U c) { dev_note(AT, h6_at(self)), dev_note(AT, a), dev_note(AT, b), dev_note(AT, c); return self; }
// the two fastcall makers, called with all their arguments from the stack
static void *g_h9zo_fn;
static U __thiscall h9zo_fast4(void *, U a, U b, U c, U d) { return ((U(__fastcall *)(U, U, U, U))g_h9zo_fn)(a, b, c, d); }
static U __thiscall h9zo_fast3(void *, U a, U b, U c) { return ((U(__fastcall *)(U, U, U))g_h9zo_fn)(a, b, c); }
static U __thiscall h9zo_fast2(void *, U a, U b) { return ((U(__fastcall *)(U, U))g_h9zo_fn)(a, b); }
static U __thiscall h9zo_fast5(void *, U a, U b, U c, U d, U e) { return ((U(__fastcall *)(U, U, U, U, U))g_h9zo_fn)(a, b, c, d, e); }
// a text named in a stream (0x403F30): what it was given noted and what it found (at 0x1F900, its third word fresh) given back; a picture placed
// (0x6B1640), by what is in the area given
static U __thiscall h9zo_named(void *self, U name, U table, U flag) {
    dev_note(0x403f30, h9zm_where(self)), dev_note(0x403f30, name), dev_note(0x403f30, table), dev_note(0x403f30, flag);
    U *const found = arena<U>(0x1f900);
    found[2] = dev_next();
    return (U)(uintptr_t)found;
}
static void __thiscall h9zo_placed(void *self, U how, U where, const U *area) {
    dev_note(0x6b1640, h6_at(self)), dev_note(0x6b1640, how), dev_note(0x6b1640, where);
    for (U k = 0; k < 4; k++) dev_note(0x6b1640, area[k]);
}
static U __cdecl h9zo_table() { dev_note(0x454800, 1); return (U)(uintptr_t)arena<void>(0x1fa00); }
static U __cdecl h9zo_block(U size) { dev_note(0xbcdfd0, size); return (U)(uintptr_t)arena<void>(0x1fb00); }
template <U AT> static void __thiscall h9zo_reserve(void *list, U count) { dev_note(AT, h6_at(list)), dev_note(AT, count); }
static U __thiscall h9zo_ready(void *self) { dev_note(0xc4f280, h6_at(self)); return dev_next(); }
static void __thiscall h9zo_records(void *source, const U *records) {
    dev_note(0xbd9a90, h6_at(source)), dev_note(0xbd9a90, records[0]), dev_note(0xbd9a90, records[1]);
    dev_note(0xbd9a90, h6_at((void *)(uintptr_t)records[2])), dev_note(0xbd9a90, h6_at((void *)(uintptr_t)records[3]));
}
template <U AT> static void *__thiscall h9zo_made2(void *self, U a, U b) { dev_note(AT, h6_at(self)), dev_note(AT, a), dev_note(AT, b); return self; }
// (what a function with no arguments gives back, kept)
static U g_h9zo_given;
static void __thiscall h9zo_given_by_self(void *self) { g_h9zo_given = ((U(__thiscall *)(void *))g_h9zo_fn)(self); }
static Result h9zo_run(void *fn, U at, int arguments) {
    g_h9zo_fn = fn, g_h9zo_given = 0;
    void *const run = at == 0xb31b20 ? (void *)h9zo_fast4 : at == 0xb23700 ? (void *)h9zo_fast3 : at == 0xb55590 ? (void *)h9zo_fast2
                      : at == 0xb25c60                       ? (void *)h9zo_fast5
                      : at == 0x84ae30 || at == 0x55b1b0 || at == 0x699ea0 || at == 0x9830a0 || at == 0xc4f590 ? (void *)h9zo_given_by_self
                                                             : fn;
    Result got = h9zn_run(run, at, arguments);
    got.i = got.i * 31 + g_h9zo_given;
    for (U g : {0x12f84c8u, 0x12f84b0u, 0x12f84b4u, 0x12f84b8u, 0x12f861cu, 0x10eedb4u, 0x10eedccu, 0x13cde54u, 0x12f4620u}) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
static void h9zo_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zn_set_up(r, at, scope);
    switch (at) {
    case 0x84ae30:
    case 0x84bf60:
    case 0x84c160:
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x1f600 + 0x20)[0] = A(0x1f700), arena<U>(0x1f700)[0] = A(0x1f740);
        arena<U>(0x1f680 + 0x20)[0] = A(0x1f780), arena<U>(0x1f780)[0] = A(0x1f7c0);
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x1f000 + k)[0] = r.next();
        arena<U>(0x60)[0] = A(0x1f000), arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = r.next();
        arena<U>(0x1f000 + 0x20)[0] = A(0x1f200), arena<U>(0x1f000 + 8)[0] = A(0x1f210), arena<U>(0x1f210 + 4)[0] = A(0x1f220);
        break;
    case 0x4161f0:
        for (U k = 0; k < 0x180; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.next();
        break;
    case 0x699ea0:
        for (U k = 0; k < 0x40; k += 4) arena<U>(0x100 + k)[0] = r.next();
        for (U g : {0x12f84c8u, 0x12f84b0u, 0x12f84b4u, 0x12f84b8u, 0x12f861cu, 0x10eedb4u, 0x10eedccu}) h9h_give(g, r.next());
        break;
    case 0x9be5e0:
        for (U k = 0; k < 0x60; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = r.next();
        g_h9zn_memory = r.range(0, 3) ? A(0x1f400) : 0;
        h9h_give(0x1341470, r.next()), h9h_give(0x10eee90, r.next());
        arena<U>(0x1f600 + 0x20)[0] = A(0x1f700), arena<U>(0x1f700)[0] = A(0x1f740);
        break;
    case 0xa7cc20:
    case 0x4840b0:
        for (U k = 0; k < 0x120; k += 4) arena<U>(0x100 + k)[0] = r.next();
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x1f400 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.next(), g_h9zn_memory = A(0x1f400);
        for (U g : {0x13cde54u, 0x12f4620u, 0x10ec9e8u}) h9h_give(g, r.next());
        arena<U>(0x1f680 + 0x20)[0] = A(0x1f780), arena<U>(0x1f780)[0] = A(0x1f7c0);
        break;
    case 0x9830a0:
        for (U k = 0; k < 0x60; k += 4) arena<U>(0x100 + k)[0] = r.next();
        break;
    case 0xc4f590:
        for (U k = 0; k < 0xd0; k += 4) arena<U>(0x100 + k)[0] = r.next();
        for (U k = 0; k < 0x40; k += 4) arena<U>(0x1fb00 + k)[0] = r.next();
        break;
    case 0xb27680:
    case 0xb55590:
    case 0xb25c60:
    case 0x4d4f70:
    case 0x55b1b0:
    case 0x84bb60:
    case 0x55a530:
    case 0xb31b20:
    case 0xb23700:
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x100 + k)[0] = r.next(), arena<U>(0x1f100 + k)[0] = r.next();
        for (U k = 0; k < 0x140; k += 4) arena<U>(0x1f400 + k)[0] = r.next();
        g_h9zn_memory = A(0x1f400);
        arena<U>(0x1f600 + 0x20)[0] = A(0x1f700), arena<U>(0x1f700)[0] = A(0x1f740);
        for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = r.next();
        if (at == 0x84bb60) arena<U>(0x60)[0] = r.range(0, 2) ? A(0x1f000) : 0, arena<U>(0x60)[1] = A(0x1f100);
        if (at == 0x55a530) arena<U>(0x60)[0] = A(0x1f100);
        if (at == 0xb31b20) arena<U>(0x60)[2] = r.range(0, 2) ? A(0x1f000) : 0, arena<U>(0x60)[3] = r.range(0, 2) ? A(0x1f080) : 0;
        arena<U>(0x1f680 + 0x20)[0] = A(0x1f780), arena<U>(0x1f780)[0] = A(0x1f7c0);
        if (at == 0xb55590 || at == 0x4d4f70 || at == 0xb27680) arena<U>(0x60)[0] = r.range(0, 2) ? A(0x1f000) : 0, arena<U>(0x60)[1] = r.range(0, 2) ? A(0x1f080) : 0;
        if (at == 0xb25c60) arena<U>(0x60)[0] = r.range(0, 2) ? A(0x1f000) : 0, arena<U>(0x60)[1] = A(0x1f100), arena<U>(0x60)[2] = A(0x1f140);
        if (at == 0xb23700) arena<U>(0x60)[0] = r.range(0, 2) ? A(0x1f000) : 0, arena<U>(0x60)[1] = r.range(0, 2) ? A(0x1f080) : 0;
        break;
    }
}
static std::vector<std::pair<uint32_t, void *>> h9zo_stubs() {
    std::vector<std::pair<uint32_t, void *>> own = h9zn_stubs();
    for (const auto &s : std::initializer_list<std::pair<uint32_t, void *>>{
             {0x805750, (void *)h9zo_empty_handle}, {0x827510, (void *)&h9zm_on<0x827510>}, {0x84afe0, (void *)&h9zl_noted<0x84afe0, U, U, U, U, U, U, U>},
             {0x40f730, (void *)h9zo_let_go}, {0xb30f30, (void *)&h9zo_made<0xb30f30>}, {0xb22930, (void *)&h9zo_made<0xb22930>},
             {0x73e520, (void *)&h9zl_noted<0x73e520, U>}, {0x8487c0, (void *)&h9zo_assigned<0x8487c0>}, {0x532a80, (void *)&h9zo_assigned<0x532a80>},
             {0x733a90, (void *)&h9zo_assigned<0x733a90>}, {0x4aa7e0, (void *)&h9zo_assigned<0x4aa7e0>}, {0x4e6410, (void *)&h9zo_assigned<0x4e6410>},
             {0x73e100, (void *)&h9zo_assigned<0x73e100>}, {0xb1b930, (void *)&h9zo_assigned<0xb1b930>}, {0x44e540, (void *)&h9zo_assigned<0x44e540>},
             {0xb21200, (void *)&h9zo_assigned<0xb21200>}, {0xb53610, (void *)&h9zo_assigned<0xb53610>}, {0xb24230, (void *)&h9zo_assigned<0xb24230>},
             {0x4b52d0, (void *)&h9zo_assigned<0x4b52d0>}, {0x4c5240, (void *)&h9zo_assigned<0x4c5240>}, {0xb543d0, (void *)&h9zo_made<0xb543d0>},
             {0xb24d70, (void *)&h9zo_made<0xb24d70>}, {0x403f30, (void *)h9zo_named}, {0x6b1640, (void *)h9zo_placed},
             {0x685070, (void *)&h9zl_noted<0x685070, U, U>}, {0x4153c0, (void *)&h9zm_on<0x4153c0>}, {0x414d20, (void *)&h9zm_on<0x414d20>},
             {0x685140, (void *)&h9zl_noted<0x685140, U>}, {0x6930b0, (void *)&h9zl_noted<0x6930b0, U>}, {0x696130, (void *)&h9zm_on<0x696130>},
             {0x67be80, (void *)&h9zo_made4<0x67be80>}, {0x67b4b0, (void *)&h9zl_noted<0x67b4b0, U, U>}, {0x67a8e0, (void *)&h9zl_noted<0x67a8e0, U>},
             {0x67a7a0, (void *)&h9zl_noted<0x67a7a0, U>}, {0x441030, (void *)&h9zm_on<0x441030>}, {0x6a5e20, (void *)&h9zl_noted<0x6a5e20, U, U, U>},
             {0x6af7e0, (void *)&h9zo_made2<0x6af7e0>}, {0x454800, (void *)h9zo_table}, {0x4040f0, (void *)&h9zl_noted<0x4040f0, U, U, U>},
             {0x6b1330, (void *)&h9zl_noted<0x6b1330, U, U>}, {0xbcdfd0, (void *)h9zo_block}, {0xbd9a90, (void *)h9zo_records},
             {0xc48950, (void *)&h9zl_noted<0xc48950, U>}, {0xc48a50, (void *)&h9zl_noted<0xc48a50, U>}, {0xc48bd0, (void *)&h9zo_reserve<0xc48bd0>},
             {0xc48c30, (void *)&h9zo_reserve<0xc48c30>}, {0xc48c90, (void *)&h9zo_reserve<0xc48c90>}, {0xc48cf0, (void *)&h9zo_reserve<0xc48cf0>},
             {0xc48d50, (void *)&h9zo_reserve<0xc48d50>}, {0xc48db0, (void *)&h9zo_reserve<0xc48db0>}, {0xc4f280, (void *)h9zo_ready},
             {0xc4da10, (void *)&h9zl_noted<0xc4da10, U, U>}, {0x6b0990, (void *)&h9zm_on<0x6b0990>}, {0x846590, (void *)h9zo_movers}, {0x846410, (void *)h9zo_listed}})
        own.push_back(s);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZO(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zo_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zo_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZO(0x84ae30, 0, 0), H9ZO(0x84bf60, 0, 1), H9ZO(0x84c160, 0, 3), H9ZO(0x84bb60, 0, 2), H9ZO(0x55a530, 0, 1), H9ZO(0xb31b20, 0, 4), H9ZO(0xb23700, 0, 3), H9ZO(0xb55590, 0, 2), H9ZO(0xb25c60, 0, 5), H9ZO(0x4d4f70, 0, 2), H9ZO(0x55b1b0, 0, 0), H9ZO(0x4161f0, 0, 2), H9ZO(0x699ea0, 0, 0), H9ZO(0x9be5e0, 0, 2), H9ZO(0xa7cc20, 0, 1), H9ZO(0x4840b0, 0, 1), H9ZO(0xb27680, 0, 2), H9ZO(0x9830a0, 0, 0), H9ZO(0xc4f590, 0, 0)};
#undef H9ZO
        const std::vector<Stub> own = h9zo_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (s.first != c.at && std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zo_all);
            quick(t);
        }
    }
#endif
