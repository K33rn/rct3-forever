// Hand-written batch 9zg (forever/src/rewrite/hand9zg.cpp): more windows, set up as hand9zf.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zg_globals() {
    std::vector<uint32_t> v = h9zf_all;
    for (U g : {0x12f8208u, 0x1301a04u, 0x12ffaa0u, 0x130b47cu, 0x130b478u, 0x12f9b74u, 0x10f077cu, 0x12f53b0u, 0x134299cu, 0x134297cu, 0x130ac24u, 0x130ac28u})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zg_all = h9zg_globals();
static Result h9zg_run(void *fn, U at, int arguments) {
    Result got = h9zf_run(fn, at, arguments);
    for (U g : h9zg_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
// a point's name (0x81AFA0, made where asked)
static H9cText **__thiscall h9zg_point_name(void *self, H9cText **out) { dev_note(0x81afa0, h6_at(self)); *out = h9c_new(true); return out; }
// the cheat values (0xA5DE40, when the game has none: staged at 0x7400); whether one may go below nought (0xA5A650) and its group
// (0xA5A6A0: none, one of the first two, or later); its name (0xA5C260, made where asked)
static void *__cdecl h9zg_values() { dev_note(0xa5de40, 0); return arena<void>(0x7400); }
template <U TAG> static U __fastcall h9zg_of(int32_t k) { dev_note(TAG, (U)k); return TAG == 0xa5a6a0 ? (U)((int32_t)(dev_next() % 5) - 1) : dev_next(); }
static H9cText **__fastcall h9zg_cheat_name(H9cText **out, int32_t k) { dev_note(0xa5c260, (U)k); *out = h9c_new(true); return out; }
// how many are on a ride or queueing (0x4C13C0, 0x534FE0: often none to five, at times any); a number in figures (0xCD23D0, made where asked)
template <U TAG> static U __thiscall h9zg_people(void *self) { dev_note(TAG, h6_at(self)); return dev_next() % 3 ? dev_next() % 6 : dev_next(); }
static H9cText **__fastcall h9zg_figures(H9cText **out, U n) { dev_note(0xcd23d0, n); *out = h9c_new(true); return out; }
// the lighting's downward direction (0x4261F0: its up part any sign, at times nought, minus nought or not a number); fireworks' scaling
// (0x9FBD30 on 0x425920's: noting what it was given, each part times a staged number, the last kept)
static float h9zg_float() { return (float)(int32_t)(dev_next() % 30000) / 7000.0f - 2.0f; }
static float *__thiscall h9zg_down(void *self, float *out) {
    dev_note(0x4261f0, h6_at(self));
    const U pick = dev_next() % 8;
    U bits = pick == 0 ? 0 : pick == 1 ? 0x80000000u : pick == 2 ? 0x7fc00000u : 0;
    float y = h9zg_float();
    if (pick <= 2) memcpy(&y, &bits, 4);
    out[0] = h9zg_float(), out[1] = y, out[2] = h9zg_float();
    return out;
}
static void *__cdecl h9zg_fireworks() { dev_note(0x425920, 0); return arena<void>(0x7800); }
static float *__thiscall h9zg_scaled(void *self, float *out, const float *in) {
    dev_note(0x9fbd30, h6_at(self));
    for (int k = 0; k < 4; k++) { U b; memcpy(&b, &in[k], 4); dev_note(0x9fbd30, b); }
    const float by = h9zg_float() + 1.5f;
    for (int k = 0; k < 3; k++) out[k] = in[k] * by;
    out[3] = in[3];
    return out;
}
static void h9zg_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zf_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0x67be80: {
        // a name given or none; the action; the look (its sign bit and 0x300 at times)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next();
        static const U looks[] = {0, 1, 4, 0x80, 0x84, 0x100, 0x200, 0x300, 0x381, 0xffffffff};
        a[3] = r.range(0, 2) ? looks[r.range(0, 10)] : r.next();
        h9h_give(0x1301a04, r.next()), h9h_give(0x12ffaa0, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0x81bbd0:
        // a name given or none; the place; the point (its volume at +0x70); the label's text or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = r.next(), a[3] = A(0x7400), arena<U>(0x7470)[0] = r.next();
        h9h_give(0x12f9b74, r.range(0, 3) ? h9zc_wide(r, 0x7900) : 0);
        h9h_give(0x130b478, r.range(0, 3)), h9h_give(0x10f077c, r.next());
        g_h9y_made_at = 0;
        break;
    case 0x57d4d0:
        // a name given or none; the sizes buttons and texts say (their call 0x20)
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        g_h9h_calls[0x20 / 4] = (void *)h9ze_row_size;
        g_h9y_made_at = 0;
        break;
    case 0xa5e8a0:
        // a name given or none; the values or none; the table of which groups show, filled or not
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        h9h_give(0x134297c, r.range(0, 2) ? A(0x7400) : 0), arena<U>(0x7400 + 0x6c)[0] = A(0x7500);
        h9h_give(0x130ac24, r.next()), h9h_give(0x130ac28, r.next());
        g_h9h_calls[0x20 / 4] = (void *)h9ze_row_size;
        g_h9y_made_at = 0;
        break;
    }
    (void)A, (void)a;
}
static std::vector<std::pair<uint32_t, void *>> h9zg_stubs() {
    using Stub = std::pair<uint32_t, void *>;
    std::vector<Stub> own = h9zf_stubs();
    for (const Stub &o : std::initializer_list<Stub>{Stub{0x67bbb0, (void *)&h9i_made<0x67bbb0, U>}, Stub{0x81afa0, (void *)h9zg_point_name}, Stub{0x6a3540, (void *)&h9i_made<0x6a3540, U, U>},
                                                         Stub{0x6a2bb0, (void *)&h9j_done<0x6a2bb0, U, U>}, Stub{0x6a3140, (void *)&h9j_done<0x6a3140, U>},
                                                         Stub{0x6a07e0, (void *)&h9i_made<0x6a07e0, U>}, Stub{0x57acb0, (void *)&h9i_made<0x57acb0, U>},
                                                         Stub{0x9bd9f0, (void *)&h9i_made<0x9bd9f0, U, U, U, U>}, Stub{0x57ac20, (void *)h9h_file_name}, Stub{0x57bc40, (void *)&h9j_done<0x57bc40>},
                                                         Stub{0xa5de40, (void *)h9zg_values}, Stub{0xa5a650, (void *)&h9zg_of<0xa5a650>}, Stub{0xa5a6a0, (void *)&h9zg_of<0xa5a6a0>},
                                                         Stub{0xa5c260, (void *)h9zg_cheat_name}, Stub{0x67b4f0, (void *)&h9d_text<0x67b4f0>}, Stub{0x6abd90, (void *)&h9i_made<0x6abd90>},
                                                         Stub{0x6abd60, (void *)&h9j_done<0x6abd60, U, U>}, Stub{0x6a8350, (void *)&h9j_done<0x6a8350, U, U, U>},
                                                         Stub{0x6a8380, (void *)&h9j_done<0x6a8380, U>}, Stub{0x6a7910, (void *)&h9j_done<0x6a7910, U, U>}, Stub{0x80a7f0, (void *)&h9j_done<0x80a7f0>}})
        own.push_back(o);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZG(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zg_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zg_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZG(0x67be80, 0x12f8208, 4), H9ZG(0x81bbd0, 0x130b47c, 4), H9ZG(0x57d4d0, 0x12f53b0, 2), H9ZG(0xa5e8a0, 0x134299c, 2)};
#undef H9ZG
        const std::vector<Stub> own = h9zg_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zg_all);
            quick(t);
        }
        // a research kind's words: a kind of the twelve, or any number; what was made into out (its name noted by the stand-in)
        for (uint32_t at : {0x984ba0u, 0x984d30u, 0x984ec0u}) {
            Test t{at, [](Rng &r) { arena<U>(0x60)[0] = r.range(0, 3) ? (U)r.range(0, 13) : r.next(); },
                   [](void *fn) {
                       Result got;
                       U *const out = arena<U>(0x100);
                       got.i = (U)(uintptr_t)((U * (__fastcall *)(U *, U)) fn)(out, arena<U>(0x60)[0]) - (U)(uintptr_t)out;
                       return got;
                   }};
            h6_with(t, {Stub{0x41cb90, (void *)h9d_picture}, Stub{0x4040f0, (void *)h9c_ref}});
            quick(t);
        }
        // a colour lit as the sky is now: the lighting's ambient and sun colours (any, at times nought); the colour made at 0x100
        for (uint32_t at : {0x912840u, 0x912a30u}) {
            Test t{at,
                   [](Rng &r) {
                       *arena<U>(0x28) = r.next();   // (what the stand-ins give)
                       // (an ambient part tiny beside the sun's, so that a rounding kept or not shows)
                       for (int k = 0; k < 8; k++) {
                           const int pick = r.range(0, 8);
                           arena<float>(0x7400 + 0x130)[k] = pick == 0 ? 0.0f : pick == 1 ? -0.0f
                                                           : pick <= 4 ? (float)((int32_t)r.range(0, 2000) - 1000) / 8589934592.0f
                                                                       : (float)(int32_t)r.range(0, 30000) / 9000.0f - 1.0f;
                       }
                   },
                   [](void *fn) {
                       Result got;
                       *(U *)0x1103b6c = (U)(uintptr_t)arena<void>(0x7400);
                       got.i = ((U(__fastcall *)(float *))fn)(arena<float>(0x100));
                       return got;
                   }};
            h6_with(t, {Stub{0x4261f0, (void *)h9zg_down}, Stub{0x425920, (void *)h9zg_fireworks}, Stub{0x9fbd30, (void *)h9zg_scaled}}, {0x1103b6c});
            quick(t);
        }
        // how many are on a ride or queueing, in words: the text made, held in out
        for (uint32_t at : {0x5318c0u, 0x535020u}) {
            Test t{at, [](Rng &r) { *arena<U>(0x28) = r.next(); },   // (what the stand-ins give)
                  
                   [](void *fn) {
                       Result got;
                       U *const out = arena<U>(0x60);
                       got.i = (U)(uintptr_t)((U * (__thiscall *)(void *, U *)) fn)(arena<void>(0x100), out) - (U)(uintptr_t)out;
                       return got;
                   }};
            h6_with(t, h6_plus(h9c_texts(), Stub{0x4040f0, (void *)h9c_ref}, Stub{0x4c13c0, (void *)&h9zg_people<0x4c13c0>},
                               Stub{0x534fe0, (void *)&h9zg_people<0x534fe0>}, Stub{0xcd23d0, (void *)h9zg_figures}, Stub{0xcd23a0, (void *)h9c_take_out}));
            quick(t);
        }
    }
#endif
