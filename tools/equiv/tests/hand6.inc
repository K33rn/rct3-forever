// Hand-written batch 6 on (forever/src/rewrite/hand6.cpp): larger functions whose every callee is a stand-in.
// The generic stand-ins (h6t: thiscall, h6c: cdecl, h6f: fastcall, h6s: stdcall; any number of dword arguments) fold what
// they are given into the running sum at arena 0x20 (dev_note), with places on the stack noted only as such (the two runs'
// stacks differ, and a stack slot may hold anything). What they give back: a new block (its dwords pointing at itself, the
// first a count of 1 or 2: it can stand for an object or a shared text), or with the b suffix 0 or 1, the v suffix a
// number, the self suffix the object they were called on.
#if EQUIV_PART == 1
static uint32_t h6_word(uint32_t v) {
    volatile uint32_t here = 0;
    const uint32_t sp = (uint32_t)(uintptr_t)&here;
    return v - sp < 0x10000 ? 0x57ac57acu : v;
}
// (a float by its bits: made a whole number, most of what it says would be lost)
static uint32_t h6_v(float v) { return *(const uint32_t *)&v; }
template <class T> static uint32_t h6_v(T v) { return h6_word((uint32_t)v); }
static void *h6_block() {
    uint32_t *b = (uint32_t *)dev_take(0x40);
    for (int i = 0; i < 16; i++) b[i] = (uint32_t)(uintptr_t)b;
    b[0] = 1 + (dev_next() & 1);
    return b;
}
template <uint32_t TAG, class... A> static void h6_note(uint32_t self, A... a) {
    dev_note(TAG, h6_v(self));
    (dev_note(TAG, h6_v(a)), ...);
}
template <uint32_t TAG, class... A> static void *__thiscall h6t(void *s, A... a) { h6_note<TAG>((uint32_t)(uintptr_t)s, a...); return h6_block(); }
template <uint32_t TAG, class... A> static uint32_t __thiscall h6tb(void *s, A... a) { h6_note<TAG>((uint32_t)(uintptr_t)s, a...); return dev_next() & 1; }
template <uint32_t TAG, class... A> static uint32_t __thiscall h6tv(void *s, A... a) { h6_note<TAG>((uint32_t)(uintptr_t)s, a...); return dev_next(); }
template <uint32_t TAG, class... A> static void *__thiscall h6tself(void *s, A... a) { h6_note<TAG>((uint32_t)(uintptr_t)s, a...); return s; }
template <uint32_t TAG, class... A> static void *__cdecl h6c(A... a) { h6_note<TAG>(0, a...); return h6_block(); }
template <uint32_t TAG, class... A> static uint32_t __cdecl h6cv(A... a) { h6_note<TAG>(0, a...); return dev_next(); }
template <uint32_t TAG, class... A> static uint32_t __cdecl h6cb(A... a) { h6_note<TAG>(0, a...); return dev_next() & 1; }
template <uint32_t TAG, class... A> static void *__fastcall h6f(uint32_t c, uint32_t d, A... a) { h6_note<TAG>(c, d, a...); return h6_block(); }
template <uint32_t TAG, class... A> static uint32_t __fastcall h6fv(uint32_t c, uint32_t d, A... a) { h6_note<TAG>(c, d, a...); return dev_next(); }
template <uint32_t TAG, class... A> static uint32_t __fastcall h6fb(uint32_t c, uint32_t d, A... a) { h6_note<TAG>(c, d, a...); return dev_next() & 1; }
template <uint32_t TAG, class... A> static void *__stdcall h6s(A... a) { h6_note<TAG>(0, a...); return h6_block(); }
template <uint32_t TAG, class... A> static uint32_t __stdcall h6sv(A... a) { h6_note<TAG>(0, a...); return dev_next(); }
typedef uint32_t U;

// The shared texts' stand-ins: memory (never short), a text from a C text or a wide one (its count 1 or 2, its characters
// a mark of where it is), the frees, a lookup given the holder of a name (the name's text noted by its mark).
static void *__cdecl h6_alloc(uint32_t size) { dev_note(0xbcdfc0, size); return dev_take(size); }
template <uint32_t TAG = 0xbcfb10> static void *__thiscall h6_text(uint32_t *self, uint32_t from) {
    dev_note(TAG, (uint32_t)(uintptr_t)self), dev_note(TAG, from);
    self[0] = 1 + (dev_next() & 1), self[3] = 0xf4000000u | (uint32_t)((uintptr_t)self - (uintptr_t)arena<void>(0));
    return self;
}
static uint32_t h6_held(void *holder) {   // what a holder's text is: its mark
    const uint32_t *text = *(const uint32_t **)holder;
    return text ? text[3] : 0;
}
template <uint32_t TAG> static uint32_t __thiscall h6_lookup(void *table, void *holder) {
    dev_note(TAG, h6_v((uint32_t)(uintptr_t)table)), dev_note(TAG, h6_held(holder));
    return dev_next();
}

// A test of a hand6 rewrite: the arena random, the running sum, count, seed and memory (0x20-0x2C) set; the stand-ins put in
// for the test and the game globals named kept and put back after (they are not restored between the two runs, so the call
// sets what they should hold first).
static void h6_fresh(Rng &r) {   // (the first 0x2000 bytes random; the memory the stand-ins give starts there)
    for (int i = 0; i < 0x800; i++) arena<uint32_t>(0)[i] = r.next();
    arena<uint32_t>(CALL_LOG)[0] = 0;
    arena<uint32_t>(0x20)[0] = 0, arena<uint32_t>(0x24)[0] = 0, arena<uint32_t>(0x28)[0] = r.next(), arena<uint32_t>(0x2c)[0] = 0x2000;
}
static std::vector<std::pair<uint32_t, std::vector<uint32_t>>> g_h6_saved;
static std::vector<uint32_t> &h6_saved(uint32_t at) {
    for (auto &s : g_h6_saved)
        if (s.first == at) return s.second;
    g_h6_saved.push_back({at, {}});
    return g_h6_saved.back().second;
}
static void h6_with(Test &t, std::vector<std::pair<uint32_t, void *>> stubs, std::vector<uint32_t> globals = {}) {
    const uint32_t at = (uint32_t)t.at;
    t.prepare = [stubs, globals, at](const rewrite::Entry *) {
        auto &saved = h6_saved(at);
        saved.clear();
        for (uint32_t g : globals) saved.push_back(*(uint32_t *)(uintptr_t)g);
        stubs_for_now(stubs);
    };
    t.finish = [globals, at](const rewrite::Entry *) {
        unstub_many();
        auto &saved = h6_saved(at);
        for (size_t k = 0; k < globals.size(); k++) *(uint32_t *)(uintptr_t)globals[k] = saved[k];
    };
}
static uint32_t h6_at(const void *p) { return (uint32_t)((uintptr_t)p - (uintptr_t)arena<void>(0)); }
static std::vector<std::pair<uint32_t, void *>> h6_texts() {
    return {{0xbcdfc0, (void *)h6_alloc}, {0xbcfb10, (void *)&h6_text<>}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}};
}
template <class... L> static std::vector<std::pair<uint32_t, void *>> h6_plus(std::vector<std::pair<uint32_t, void *>> base, L... more) {
    (base.push_back(more), ...);
    return base;
}
// memory that sometimes runs out (when the case says so: arena 0x30)
static void *__cdecl h6_alloc_some(uint32_t size) {
    dev_note(0xbcdfc1, size);
    return arena<uint32_t>(0x30)[0] && dev_next() % 4 == 0 ? nullptr : dev_take(size);
}
static std::vector<std::pair<uint32_t, void *>> h6_names() {
    return {{0xbcdfc0, (void *)h6_alloc_some}, {0xbcf850, (void *)&h6_text<0xbcf850>}, {0xbcfb10, (void *)&h6_text<>}, {0xddc870, (void *)&h6cv<0xddc870, U>}};
}
static int32_t h6_value(Rng &r, int32_t n) {   // a number for a table of n: mostly in it, sometimes just outside or far off
    const int k = r.range(0, 9);
    return k < 7 ? r.range(0, n - 1) : k == 7 ? r.range(-3, -1) : k == 8 ? r.range(n, n + 3) : (int32_t)r.next();
}
#else
    {
        // ShapeShaders::Load: loaded already or not, each of the five asked for; the table and flag set in the call
        Test shapes{0xce1390,
                    [](Rng &r) {
                        h6_fresh(r);
                        arena<uint32_t>(0x60)[0] = r.range(0, 1), arena<uint32_t>(0x60)[1] = r.range(0, 4);
                        for (int k = 0; k < 5; k++) arena<uint32_t>(0x70)[k] = r.next();
                    },
                    [](void *fn) {
                        *(uint8_t *)0x1400808 = (uint8_t)arena<uint32_t>(0x60)[0];
                        *(void **)0x13d0e04 = arena<void>(0x1000);
                        for (int k = 0; k < 5; k++) ((uint32_t *)0x14007f4)[k] = arena<uint32_t>(0x70)[k];
                        U got = ((U(__fastcall *)(U))fn)(arena<uint32_t>(0x60)[1]);
                        U sum = got ^ *(uint8_t *)0x1400808;
                        for (int k = 0; k < 5; k++) sum = sum * 31 + ((uint32_t *)0x14007f4)[k];
                        return Result{sum};
                    }};
        shapes.data = false;
        h6_with(shapes, h6_plus(h6_texts(), std::pair<uint32_t, void *>{0xbdf160, (void *)&h6_lookup<0xbdf160>}),
                {0x1400808, 0x13d0e04, 0x14007f4, 0x14007f8, 0x14007fc, 0x1400800, 0x1400804});
        quick(shapes);

        // DepthOfField::DepthOfField: the object at 0x100
        Test dof{0xcb1650,
                 [](Rng &r) { h6_fresh(r); },
                 [](void *fn) {
                     *(void **)0x13d0e04 = arena<void>(0x1000);
                     return Result{h6_at(((void *(__thiscall *)(void *))fn)(arena<void>(0x100)))};
                 }};
        dof.data = false;
        h6_with(dof,
                h6_plus(h6_texts(), std::pair<uint32_t, void *>{0xbdf180, (void *)&h6_lookup<0xbdf180>},
                        std::pair<uint32_t, void *>{0xbd95b0, (void *)&h6f<0xbd95b0, U>}, std::pair<uint32_t, void *>{0xbec370, (void *)&h6fv<0xbec370, U>},
                        std::pair<uint32_t, void *>{0xbe8fe0, (void *)&h6fv<0xbe8fe0, U, U, U, U, U, U, U, U>}),
                {0x13d0e04});
        quick(dof);

        // GE_Device::LoadPassShaders: the device at 0x100, its shader table at 0x1000, +0x474 at 0x1100
        Test passes{0xc061d0,
                    [](Rng &r) {
                        h6_fresh(r);
                        *arena<void *>(0x100 + 0x448) = arena<void>(0x1000), *arena<void *>(0x100 + 0x474) = arena<void>(0x1100);
                    },
                    [](void *fn) { return Result{((U(__thiscall *)(void *))fn)(arena<void>(0x100))}; }};
        passes.data = false;
        h6_with(passes,
                h6_plus(h6_texts(), std::pair<uint32_t, void *>{0xbdf180, (void *)&h6_lookup<0xbdf180>},
                        std::pair<uint32_t, void *>{0xc0bed0, (void *)&h6t<0xc0bed0, U>}, std::pair<uint32_t, void *>{0xc16280, (void *)&h6t<0xc16280, U>},
                        std::pair<uint32_t, void *>{0xbe3820, (void *)&h6t<0xbe3820, U, U>}, std::pair<uint32_t, void *>{0xc0fdb0, (void *)&h6t<0xc0fdb0>},
                        std::pair<uint32_t, void *>{0xc9c210, (void *)&h6tv<0xc9c210, U>}));
        quick(passes);

        // names by number: the place for the name at 0x100, its object at 0x200
        struct NameCase { uint32_t at; int kind, n; };   // kind 0: fastcall (out, v); 1: thiscall (unused, out, v); 2: fastcall with a flag
        static const NameCase name_cases[] = {{0x6743c0, 0, 60}, {0xb21f60, 0, 18}, {0xb4b290, 0, 6}, {0xa20c50, 2, 6}, {0xbbefa0, 1, 9}, {0xbbeca0, 1, 6}};
        for (const NameCase &c : name_cases) {
            static int s_kind, s_n;
            Test t{c.at,
                   [](Rng &r) {
                       h6_fresh(r);
                       arena<uint32_t>(0x30)[0] = r.range(0, 1);
                       arena<int32_t>(0x60)[0] = h6_value(r, s_n), arena<uint32_t>(0x60)[1] = r.range(0, 1) ? r.next() & 0xffffff00u : r.next();
                   },
                   [](void *fn) {
                       void **out = arena<void *>(0x100);
                       const U v = arena<uint32_t>(0x60)[0], flag = arena<uint32_t>(0x60)[1];
                       void *back = s_kind == 0 ? ((void *(__fastcall *)(void *, U))fn)(out, v)
                                  : s_kind == 1 ? ((void *(__thiscall *)(void *, void *, U))fn)(arena<void>(0x200), out, v)
                                                : ((void *(__fastcall *)(void *, U, U))fn)(out, v, flag);
                       return Result{h6_at(back)};
                   }};
            t.data = false;
            const int kind = c.kind, n = c.n;
            h6_with(t, h6_names());
            auto inner = t.prepare;
            t.prepare = [inner, kind, n](const rewrite::Entry *e) { s_kind = kind, s_n = n; inner(e); };
            quick(t);
        }
        // Challenge::StateName: the state at +0x44
        Test challenge{0x6c4d80,
                       [](Rng &r) {
                           h6_fresh(r);
                           arena<uint32_t>(0x30)[0] = r.range(0, 1);
                           *arena<int32_t>(0x200 + 0x44) = h6_value(r, 7);
                       },
                       [](void *fn) { return Result{h6_at(((void *(__thiscall *)(void *, void *))fn)(arena<void>(0x200), arena<void>(0x100)))}; }};
        challenge.data = false;
        h6_with(challenge, h6_names());
        quick(challenge);
        // the units' names: the setting (set in the call) 0-3 or anything
        for (uint32_t at : {0x49d270u, 0x49ceb0u}) {
            Test t{at,
                   [](Rng &r) {
                       h6_fresh(r);
                       arena<uint32_t>(0x30)[0] = r.range(0, 1);
                       arena<int32_t>(0x60)[0] = h6_value(r, 4);
                   },
                   [](void *fn) {
                       *(uint32_t *)0x10ee248 = arena<uint32_t>(0x60)[0];
                       return Result{h6_at(((void *(__fastcall *)(void *, U))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[1]))};
                   }};
            t.data = false;
            h6_with(t, h6_names(), {0x10ee248});
            quick(t);
        }
        // the start-up name lists: their globals noted after (and put back)
        struct ListCase { uint32_t at, globals, n; };
        static const ListCase list_cases[] = {{0xf13da0, 0x1400778, 31}, {0xee6240, 0x1341874, 8}, {0xede240, 0x1310e88, 3}, {0xf03880, 0x13e6b94, 4}};
        for (const ListCase &c : list_cases) {
            static uint32_t s_globals, s_n;
            Test t{c.at,
                   [](Rng &r) {
                       h6_fresh(r);
                       arena<uint32_t>(0x30)[0] = r.range(0, 1);
                   },
                   [](void *fn) {
                       U sum = ((U(__cdecl *)())fn)();
                       for (uint32_t i = 0; i < s_n; i++) sum = sum * 31 + ((uint32_t *)(uintptr_t)s_globals)[i];
                       return Result{sum};
                   }};
            t.data = false;
            std::vector<uint32_t> globals;
            for (uint32_t i = 0; i < c.n; i++) globals.push_back(c.globals + 4 * i);
            h6_with(t, h6_names(), globals);
            auto inner = t.prepare;
            const uint32_t g = c.globals, n = c.n;
            t.prepare = [inner, g, n](const rewrite::Entry *e) { s_globals = g, s_n = n; inner(e); };
            quick(t);
        }
    }
#endif
