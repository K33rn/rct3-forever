// Hand-written batch 9u (forever/src/rewrite/hand9u.cpp). Uses hand9c.inc's texts and hand9d.inc's controls.
#if EQUIV_PART == 1
// EffectDesigner::Build's: the page's object at 0xA00, taken as the effect at 0x1000 by its class info (or already kept), the
// effect's numbers at 0x1100, and controls made with no name or a scope's
static U *__thiscall h9u_info(void *self) {
    dev_note(0xe7, h6_at(self));
    return arena<U>(0x1e40)[0] ? arena<U>(0xa80) : nullptr;
}
static void *g_h9u_object_calls[2] = {nullptr, (void *)h9u_info};
static U *__thiscall h9u_drawn(U *self, U a, H9cText **name, void *number, void *drawn, void *listener) {
    if (name) h9c_note(0xac8300, *name);
    for (U v : {h6_at(self), a, (U)(name != nullptr), h6_at(number), h6_at(drawn), h6_at(listener)}) dev_note(0xac8300, v);
    h9d_window(self);
    return self;
}
static const std::vector<uint32_t> h9u_effect_globals = {0x13ce628, 0x13ce490, 0xf516dc, 0x1305dd8};
// DebugMenu::Make's: the window at 0x100, its box (+0x10C) at 0x900, the shared debugging state at 0xA00; what is made noted
// with its texts, the buttons sometimes keeping their listeners
template <uint32_t TAG> static void __thiscall h9u_given(void *self, void *what) { dev_note(TAG, h6_at(self)), dev_note(TAG, h6_at(what)); }
static void *g_h9u_box_calls[48];
static void __thiscall h9u_state_used(void *self) { dev_note(0xe9, h6_at(self)); }
static void *g_h9u_state_calls[3] = {nullptr, nullptr, (void *)h9u_state_used};
static void *__cdecl h9u_state() { dev_note(0xc345e0, 0); return arena<void>(0xa00); }
static U *__thiscall h9u_now(U *self) { dev_note(0xc03a50, 0); self[0] = dev_next(), self[1] = dev_next(); return self; }
static void __thiscall h9u_empty(H9cText **to, U a) { dev_note(0xbd05b0, a); *to = h9c_new(true); }
template <uint32_t TAG, class... A> static U *__thiscall h9u_titled(U *self, H9cText **name, A... a) {
    h9c_note(TAG, *name), h6_note<TAG>((U)(uintptr_t)self, a...);
    self[0] = (U)(uintptr_t)g_h9u_box_calls;
    return self;
}
static U *__thiscall h9u_button(U *self, H9cText **name, void *top, U **held, U flags, U f, U g, U colour, U z) {
    h9c_note(0xc6caa0, *name);
    for (U v : {h6_at(self), h6_at(top), (*held)[0], (*held)[2], flags, f, g, colour, z}) dev_note(0xc6caa0, v);
    if (dev_next() % 3 == 0) (*held)[1]++;
    return self;
}
static void __thiscall h9u_frame(void *self, H9cText **name, U a, const U *at, const U *size, U flags, U f, U z, U c, U d) {
    h9c_note(0xc6c590, *name);
    for (U v : {h6_at(self), a, at[0], at[1], size[0], size[1], flags, f, z, c, d}) dev_note(0xc6c590, v);
}
static const std::vector<uint32_t> h9u_menu_globals = {0x13e6a20};
// Person::StatusText's: the person at 0x100, its thing (+0x1C0) at 0x900 and the thing's object at 0xA00 (its class info at
// 0xA80, found or not); the game's text globals pointing at words in the arena (0x1800 on) or at none
static U *__thiscall h9u_person_info(void *self) {
    dev_note(0xea, h6_at(self));
    return arena<U>(0x1e40)[0] ? arena<U>(0xa80) : nullptr;
}
static void *g_h9u_person_calls[2] = {nullptr, (void *)h9u_person_info};
static H9cText **__thiscall h9u_own_name(void *part) {
    dev_note(0x4c0850, h6_at(part));
    H9cText **held = (H9cText **)dev_take(4);
    *held = h9c_new(true);
    (*held)->holders += dev_next() % 2;
    return held;
}
static H9cText **__fastcall h9u_written(H9cText **out, U how, H9cText **with) {
    dev_note(0x442120, how), h9c_note(0x442120, *with);
    *out = h9c_new(true);
    return out;
}
static void *__thiscall h9u_ride(void *self) { dev_note(0x44c990, h6_at(self)); return arena<U>(0x1e44)[0] ? arena<void>(0xc00) : nullptr; }
static H9cText **__thiscall h9u_ride_name(void *self, H9cText **out) { dev_note(0xeb, h6_at(self)); *out = h9c_new(true); return out; }
static void *g_h9u_ride_name_calls[1] = {(void *)h9u_ride_name};
static const std::vector<uint32_t> h9u_person_globals = {
    0x1103b9c, 0x12f4c64, 0x12f9474, 0x12fc01c, 0x12fb42c, 0x12fb330, 0x12fa824, 0x12fea54, 0x12ffb9c, 0x1303a10, 0x12fc0a8, 0x12f8690,
    0x12f9538, 0x12f96a4, 0x12fa5bc, 0x1300dc4, 0x1303150, 0x12f95fc, 0x12fd6c0, 0x130260c, 0x12fdb74, 0x12f8c24, 0x12f87fc, 0x12fcb0c,
    0x12ff9c0, 0x12f9c70, 0x12fdf48, 0x12faae0, 0x130267c, 0x12ff598};
// QuestionBox::QuestionBox's: the box at 0x100, the question at 0xD00, its owner at 0xD20 (held from 0xD10), the windows'
// keeper at 0xE00; the parts' own calls (putting in, sizing) stood in for
static float *__thiscall h9u_size(void *self, float *out, const U *whole) {
    for (U v : {h6_at(self), whole[0], whole[1], whole[2], whole[3]}) dev_note(0xc636a0, v);
    for (int k = 0; k < 4; k++) out[k] = (float)(int32_t)(dev_next() % 2000) / 1024.0f - 0.5f;
    return out;
}
static void __thiscall h9u_placed(void *self, const U *where) { for (U v : {h6_at(self), where[0], where[1], where[2], where[3]}) dev_note(0xbe7450, v); }
static void *g_h9u_keeper_calls[62];
static U *__thiscall h9u_framed(U *self, H9cText **name, void *inside, const U *pair, U a, U b, U f, U colour, U z) {
    h9c_note(0xc699c0, *name);
    for (U v : {h6_at(self), h6_at(inside), pair[0], pair[1], a, b, f, colour, z}) dev_note(0xc699c0, v);
    self[0] = (U)(uintptr_t)g_h9u_box_calls;
    return self;
}
#else
        // EffectDesigner::Build: the page at 0x100, its effect looked up or kept, found or not
        Test effects{0xaed820,
                     [](Rng &r) {
                         h6_fresh(r);
                         U *self = arena<U>(0x100), *holder = arena<U>(0x900), *object = arena<U>(0xa00), *effect = arena<U>(0x1000);
                         self[0x108 / 4] = (U)(uintptr_t)holder;
                         const bool kept = r.range(0, 2) == 0;
                         arena<uint8_t>(0x900)[0xd4] = kept;
                         holder[0xd0 / 4] = (U)(uintptr_t)effect;
                         holder[0xc0 / 4] = (U)(uintptr_t)arena<void>(0x980);
                         arena<U>(0x980)[3] = (U)(uintptr_t)object;
                         object[0] = (U)(uintptr_t)g_h9u_object_calls;
                         // the class info: the number (0..3) in it or not, its entry there or not; the effect found unless kept
                         const U number = r.range(0, 3);
                         U *info = arena<U>(0xa80), *table = arena<U>(0xac0), *entry = arena<U>(0xb00);
                         info[0x18 / 4] = kept ? r.range(0, 5) : number + 1 + r.range(0, 2);
                         info[0x14 / 4] = (U)(uintptr_t)table;
                         for (int k = 0; k < 4; k++) table[k] = kept && r.range(0, 1) ? 0 : (U)(uintptr_t)entry;
                         entry[0x10 / 4] = 0x600;
                         arena<U>(0x1e40)[0] = kept ? r.range(0, 1) : 1;
                         effect[0] = (U)(uintptr_t)g_h9d_laser_calls;
                         ((float *)effect)[0x40 / 4] = (float)r.range(1, 9600) / 16.0f;
                         U *t = arena<U>(0x1e00);
                         t[0] = r.range(1, 2), t[1] = 1, t[2] = 4, t[3] = (U)(uintptr_t)arena<void>(0x1e20);
                         self[0x12c / 4] = (U)(uintptr_t)t;
                         const U g[4] = {number, (U)(uintptr_t)arena<void>(0x940), r.next(), (U)r.range(0, 1)};
                         memcpy(arena<U>(0x1f00), g, sizeof g);
                     },
                     [](void *fn) {
                         DWORD old;
                         VirtualProtect((void *)0xf516dc, 4, PAGE_READWRITE, &old);
                         for (size_t k = 0; k < 4; k++) *(U *)(uintptr_t)h9u_effect_globals[k] = arena<U>(0x1f00)[k];
                         ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                         return Result{0};
                     }};
        h6_with(effects,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
                 {0xbcf7d0, (void *)h9c_wide_copy}, {0xbd0490, (void *)h9c_none}, {0xbd1880, (void *)h9c_ref_end}, {0x4040f0, (void *)h9c_ref},
                 {0xaecb60, (void *)&h6t<0xaecb60>}, {0x6af7e0, (void *)&h9d_made<0x6af7e0, U, U>}, {0x6b1640, (void *)h9d_put}, {0xacd810, (void *)h9d_keep},
                 {0x6ab2a0, (void *)&h9d_titled<0x6ab2a0, U, U, U>}, {0xac9a00, (void *)&h9d_made<0xac9a00, U, U, U>}, {0xac94f0, (void *)&h9d_made<0xac94f0, U, U, U>},
                 {0xae8c80, (void *)&h9d_number_of<0xae8c80>}, {0xae8ce0, (void *)&h9d_number_of<0xae8ce0>}, {0xae8d40, (void *)&h9d_number_of<0xae8d40>},
                 {0xae8da0, (void *)&h9d_number_of<0xae8da0>}, {0xac8300, (void *)h9u_drawn}, {0xac8900, (void *)&h6t<0xac8900>},
                 {0x41c740, (void *)h9d_scope_name}, {0x6abd90, (void *)&h9d_made<0x6abd90, U, U>}, {0x67b4f0, (void *)&h9d_text<0x67b4f0>},
                 {0x6abd60, (void *)&h6t<0x6abd60, U, U>}, {0x6a8d00, (void *)&h9d_made<0x6a8d00, U, U, U>}, {0x6a7920, (void *)&h6t<0x6a7920, U, U>},
                 {0x6a82d0, (void *)&h6t<0x6a82d0, U, U, U>}, {0x6a8300, (void *)&h6t<0x6a8300, U>}, {0x6c1da0, (void *)&h6c<0x6c1da0>},
                 {0x6be770, (void *)h9d_money}, {0x6ab730, (void *)&h9d_made<0x6ab730, U, U, U>}, {0x6846f0, (void *)&h9d_made<0x6846f0, U, U, U, U>},
                 {0x9ae410, (void *)&h9d_made<0x9ae410, U, U, U>}, {0x9af040, (void *)&h6t<0x9af040, U>}},
                h9u_effect_globals);
        quick(effects);
        // DebugMenu::Make: the window at 0x100, the debugging state there before or not
        Test menus{0xc348f0,
                   [](Rng &r) {
                       h6_fresh(r);
                       for (void *&c : g_h9u_box_calls) c = nullptr;
                       g_h9u_box_calls[0xbc / 4] = (void *)&h9u_given<0xbc>;
                       arena<U>(0x100)[0x10c / 4] = (U)(uintptr_t)arena<void>(0x900);
                       arena<U>(0x900)[0] = (U)(uintptr_t)g_h9u_box_calls;
                       arena<U>(0xa00)[0] = (U)(uintptr_t)g_h9u_state_calls;
                       arena<U>(0x1f00)[0] = r.range(0, 1) ? r.next() : 0;
                   },
                   [](void *fn) {
                       *(U *)(uintptr_t)0x13e6a20 = arena<U>(0x1f00)[0];
                       return Result{(U)(uintptr_t)((void *(__thiscall *)(void *))fn)(arena<void>(0x100)) - (U)(uintptr_t)arena<void>(0)};
                   }};
        h6_with(menus,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
                 {0xbd05b0, (void *)h9u_empty}, {0xc6c590, (void *)h9u_frame}, {0xc32f60, (void *)&h6tself<0xc32f60>}, {0xc03a50, (void *)h9u_now},
                 {0xc345e0, (void *)h9u_state}, {0xc32e80, (void *)&h6t<0xc32e80>}, {0xc661d0, (void *)&h9u_titled<0xc661d0, U, U>},
                 {0xc6caa0, (void *)h9u_button}, {0xc69eb0, (void *)&h9u_titled<0xc69eb0, U, U, U>}, {0xc69ab0, (void *)&h9u_titled<0xc69ab0, U, U, U, U, U>},
                 {0xc66d30, (void *)&h9u_titled<0xc66d30, U, U>}, {0xc69f90, (void *)&h9u_titled<0xc69f90, U, U>}, {0xc6a040, (void *)&h6t<0xc6a040, U, U, U, U, U>},
                 {0xc69de0, (void *)&h6t<0xc69de0, U>}},
                h9u_menu_globals);
        quick(menus);
        // Person::StatusText: every kind of doing (and some that are none), with each detail, the name there or not
        Test people{0x7c8b10,
                    [](Rng &r) {
                        h6_fresh(r);
                        U *self = arena<U>(0x100), *object = arena<U>(0xa00);
                        static const int32_t doings[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, -1, 0x100, 0x101, 0x102, 0x103, 0x104, 0x105, 0x106, 0x107, 0xff};
                        self[0x190 / 4] = (U)doings[r.range(0, sizeof doings / sizeof *doings - 1)];
                        self[0x194 / 4] = r.range(0, 3) ? r.range(0, 9) : r.next();
                        self[0x1c0 / 4] = (U)(uintptr_t)arena<void>(0x900);
                        arena<U>(0x900)[3] = r.range(0, 5) ? (U)(uintptr_t)object : 0;
                        object[0] = (U)(uintptr_t)g_h9u_person_calls;
                        const U number = r.range(0, 3);
                        U *info = arena<U>(0xa80), *table = arena<U>(0xac0);
                        info[0x18 / 4] = r.range(0, 5);
                        info[0x14 / 4] = (U)(uintptr_t)table;
                        for (int k = 0; k < 4; k++) table[k] = r.range(0, 3) ? (U)(uintptr_t)arena<void>(0xb00) : 0;
                        arena<U>(0xb00)[4] = r.range(0, 3) ? 0x600 : (U)(0u - (U)(uintptr_t)object);   // (at times the part comes to nothing)
                        arena<U>(0x1e40)[0] = r.range(0, 3) != 0, arena<U>(0x1e44)[0] = r.range(0, 2) != 0;
                        arena<U>(0xc00 + 0xb8)[0] = (U)(uintptr_t)g_h9u_ride_name_calls;
                        U *g = arena<U>(0x1f00);
                        g[0] = r.range(0, 1) ? r.next() : 0, g[1] = number;
                        for (size_t k = 2; k < h9u_person_globals.size(); k++) {
                            uint16_t *words = arena<uint16_t>(0x1800 + 0x10 * (U)k);
                            const U n = r.range(0, 6);
                            for (U j = 0; j < n; j++) words[j] = (uint16_t)('a' + r.range(0, 25));
                            words[n] = 0;
                            g[k] = r.range(0, 3) ? (U)(uintptr_t)words : 0;
                        }
                    },
                    [](void *fn) {
                        for (size_t k = 0; k < h9u_person_globals.size(); k++) *(U *)(uintptr_t)h9u_person_globals[k] = arena<U>(0x1f00)[k];
                        U *out = arena<U>(0xd00);
                        ((void *(__thiscall *)(void *, void *))fn)(arena<void>(0x100), out);
                        H9cText *t = (H9cText *)(uintptr_t)out[0];
                        h9c_note(0xff, t);
                        return Result{t ? t->holders : 7};
                    }};
        h6_with(people,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
                 {0xbcf7d0, (void *)h9c_wide_copy}, {0xbd0490, (void *)h9c_none}, {0x4c0850, (void *)h9u_own_name}, {0x403bb0, (void *)h9d_joined},
                 {0x442120, (void *)h9u_written}, {0x44c990, (void *)h9u_ride}, {0xcd25c0, (void *)h9c_replaced}},
                h9u_person_globals);
        quick(people);
        // QuestionBox::QuestionBox: the box at 0x100 asking the question at 0xD00
        Test questions{0xc6ddc0,
                       [](Rng &r) {
                           h6_fresh(r);
                           for (void *&c : g_h9u_keeper_calls) c = nullptr;
                           g_h9u_keeper_calls[0xf4 / 4] = (void *)&h9u_given<0xf4>;
                           arena<U>(0xd00)[0] = (U)(uintptr_t)arena<void>(0xd40);
                           U *t = arena<U>(0xd40);
                           t[0] = r.range(1, 2), t[1] = 3, t[2] = 8, t[3] = (U)(uintptr_t)arena<void>(0xd60);
                           arena<U>(0xd10)[0] = (U)(uintptr_t)arena<void>(0xd20);
                           arena<U>(0xd20)[1] = r.range(0, 3);
                           arena<U>(0xe00)[0] = (U)(uintptr_t)g_h9u_keeper_calls;
                           arena<U>(0xe00)[0x10c / 4] = (U)(uintptr_t)arena<void>(0xf00);
                       },
                       [](void *fn) {
                           *(U *)(uintptr_t)0x13e6d00 = (U)(uintptr_t)arena<void>(0xe00);
                           void *const got = ((void *(__thiscall *)(void *, void *, void *))fn)(arena<void>(0x100), arena<void>(0xd00), arena<void>(0xd10));
                           return Result{(U)(uintptr_t)got - (U)(uintptr_t)arena<void>(0)};
                       }};
        h6_with(questions,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
                 {0xbd05b0, (void *)h9u_empty}, {0xc65f20, (void *)&h9u_titled<0xc65f20, U>}, {0xc69910, (void *)&h9u_titled<0xc69910, U, U>},
                 {0xc661d0, (void *)&h9u_titled<0xc661d0, U, U>}, {0xc66d30, (void *)&h9u_titled<0xc66d30, U, U>}, {0xc6caa0, (void *)h9u_button},
                 {0xc69f00, (void *)&h9u_given<0xc69f00>}, {0xc67710, (void *)&h9u_given<0xc67710>}, {0xc636a0, (void *)h9u_size},
                 {0xbe7450, (void *)h9u_placed}},
                {0x13e6d00});
        quick(questions);
        // MessageBox::MessageBox: the box at 0x100 with the text at 0xD00, of each kind, set wide or narrow
        Test messages{0xc6cee0,
                      [](Rng &r) {
                          h6_fresh(r);
                          for (void *&c : g_h9u_keeper_calls) c = nullptr;
                          g_h9u_keeper_calls[0xf4 / 4] = (void *)&h9u_given<0xf4>;
                          arena<U>(0xd00)[0] = (U)(uintptr_t)arena<void>(0xd40);
                          U *t = arena<U>(0xd40);
                          t[0] = r.range(1, 2), t[1] = 3, t[2] = 8, t[3] = (U)(uintptr_t)arena<void>(0xd60);
                          arena<U>(0xe00)[0] = (U)(uintptr_t)g_h9u_keeper_calls;
                          arena<U>(0xe00)[0x10c / 4] = (U)(uintptr_t)arena<void>(0xf00);
                          arena<U>(0x1e48)[0] = r.range(0, 3) == 3 ? r.next() : r.range(0, 2);
                      },
                      [](void *fn) {
                          *(U *)(uintptr_t)0x13e6d00 = (U)(uintptr_t)arena<void>(0xe00);
                          void *const got = ((void *(__thiscall *)(void *, void *, U))fn)(arena<void>(0x100), arena<void>(0xd00), arena<U>(0x1e48)[0]);
                          return Result{(U)(uintptr_t)got - (U)(uintptr_t)arena<void>(0)};
                      }};
        h6_with(messages,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
                 {0xbd05b0, (void *)h9u_empty}, {0xc65f20, (void *)&h9u_titled<0xc65f20, U>}, {0xc699c0, (void *)&h9u_framed},
                 {0xc661d0, (void *)&h9u_titled<0xc661d0, U, U>}, {0xc66d30, (void *)&h9u_titled<0xc66d30, U, U>}, {0xc6caa0, (void *)h9u_button},
                 {0xc69f00, (void *)&h9u_given<0xc69f00>}, {0xc67710, (void *)&h9u_given<0xc67710>}, {0xc636a0, (void *)h9u_size},
                 {0xbe7450, (void *)h9u_placed}},
                {0x13e6d00});
        quick(messages);
#endif
