// Tests for forever/src/rewrite/hand5.cpp (hand-written rewrites, one at a time). They use hand4.inc's stand-ins and
// helpers (h4_*): every test file is part of one program.
#if EQUIV_PART == 1
// a shared text at `at`: {uses 1-3 (or 0-5 when `any`), ..., +0xC its block}
static void h5_text(Rng &r, size_t at, bool any = false) {
    h4_fill(r, at, 0x20);
    *arena<int32_t>(at) = any ? r.range(0, 5) : r.range(1, 3);
}
// constructors that keep their object in a global (the terrain's, the clock's): note it and keep it
template <uintptr_t GLOBAL, uint32_t TAG> static void *__thiscall h5_ctor_keeps(void *self, uint32_t a, uint32_t b, uint32_t c) {
    record(TAG, self);
    for (uint32_t v : {a, b, c}) record(TAG, (void *)(uintptr_t)v);
    *(void **)GLOBAL = self;
    return self;
}
static void *__thiscall h5_ctor_path(void *self, uint32_t a, uint32_t b, uint32_t c) {
    record(0x7232c0, self);
    for (uint32_t v : {a, b, c}) record(0x7232c0, (void *)(uintptr_t)v);
    return arena<uint8_t>(0x90)[0] ? self : arena<void>(0x900);
}
// the aligned allocation: places one after another from arena 0x4000 (0x400 apart), noting each size
static void *__cdecl h5_alloc_aligned(uint32_t size) {
    record(0xbcdfd0, (void *)(uintptr_t)size);
    uint32_t &next = *arena<uint32_t>(0x8c);
    return arena<void>(0x4000 + 0x400 * (next++ & 3));
}
static void *__thiscall h5_wide_create(void *self, const char *text) {
    record(0xbcf850, self), record(0xbcf850, (void *)text);
    return arena<uint8_t>(0x90)[0] ? self : arena<void>(0x900);
}
static void *__fastcall h5_wide_empty(uint32_t flag) {
    record(0xbd0490, (void *)(uintptr_t)(flag & 0xff));
    return arena<void>(0xa00);
}
// TextRef::Assign's stand-in for Window::SetFlagsDC: notes the reference and what it is given
static void *__thiscall h5_text_assign(void *self, uint32_t other) {
    record(0xbd14e0, self), record(0xbd14e0, (void *)(uintptr_t)other);
    return self;
}
static uint32_t g_h5_saved[3];
// a children's list for Window::ForEachChild: a start node (arena 0x1000), nodes 1..n (0x1000 + 0x20 i), an end node
// (next null); each node's child (+8) none or an object (0x2000 + 0x40 i) whose +0x1C object (0x2800 + 0x20 i) has a
// value at +0x1C. The window's +0x24 is node 1 (or the end when there are none).
static void h5_children(Rng &r) {
    const int n = r.range(0, 4);
    h4_fill(r, 0x1000, 0x200);
    h4_fill(r, 0x2000, 0x1000);
    for (int i = 0; i <= n + 1; i++) {
        uint32_t *const node = arena<uint32_t>(0x1000 + 0x20 * i);
        node[0] = i <= n ? (uint32_t)(uintptr_t)arena<void>(0x1000 + 0x20 * (i + 1)) : 0;
        node[1] = i > 0 ? (uint32_t)(uintptr_t)arena<void>(0x1000 + 0x20 * (i - 1)) : 0;
        node[2] = r.range(0, 3) ? (uint32_t)(uintptr_t)arena<void>(0x2000 + 0x40 * i) : 0;
        *arena<uint32_t>(0x2000 + 0x40 * i + 0x1c) = (uint32_t)(uintptr_t)arena<void>(0x2800 + 0x20 * i);
    }
    *arena<uint32_t>(0x100 + 0x24) = (uint32_t)(uintptr_t)arena<void>(0x1020);
}
// the request's slot 0: notes the value; sometimes the child's node leaves the list (the one before the cursor)
static void __thiscall h5_request_slot(void *self, uint32_t value) {
    // (the walk's own marker in the list, a node not of the arena's: its value too, as another walk of the list reads it)
    for (const uint32_t *n = *(const uint32_t **)((uint8_t *)h4_self() + 0x24); n && n[0]; n = (const uint32_t *)(uintptr_t)n[0])
        if ((uint32_t)(uintptr_t)n - (uint32_t)(uintptr_t)arena<void>(0) >= sizeof g_arena) record(0x6ae7c0, (void *)(uintptr_t)n[2]);
    record(0x6ae7c1, self), record(0x6ae7c1, (void *)(uintptr_t)value);
    if (!(h4_answer(0x6ae7c1) & 0x300)) return;
    // the node just passed is the cursor's previous: take it out (its neighbours joined)
    for (int i = 1; i < 6; i++) {
        uint32_t *const node = arena<uint32_t>(0x1000 + 0x20 * i);
        if (!node[0] || !node[1]) continue;
        uint32_t *const after = (uint32_t *)(uintptr_t)node[0];
        if ((uint8_t *)after >= arena<uint8_t>(0) && (uint8_t *)after < arena<uint8_t>(0x8000)) continue;   // (followed by a node, not the cursor)
        uint32_t *const before = (uint32_t *)(uintptr_t)node[1];
        before[0] = node[0], after[1] = node[1];
        node[0] = node[1] = 0;
        return;
    }
}
// RenderStats::AddBatch's buffers: the vertex buffer (arena 0x900) or none, the index buffer or none (flags at 0x94)
static void *__thiscall h5_vertices(void *self, uint32_t a) {
    record(0xcd63a1, self), record(0xcd63a1, (void *)(uintptr_t)a);
    return arena<uint8_t>(0x94)[0] ? arena<void>(0x900) : nullptr;
}
static void *__thiscall h5_indices(void *self) {
    record(0xcd63a2, self);
    return arena<uint8_t>(0x94)[1] ? arena<void>(0xa00) : nullptr;
}
static void *__cdecl h5_alloc_holder(uint32_t size) {
    record(0xbcdfc0, (void *)(uintptr_t)size);
    return arena<void>(0x1800);
}
// 0xBCF940's stand-in (an empty wide string with room for n): notes n, gives the arena's at 0x1800 (characters at 0x1900)
static void *__thiscall h5_wide_room(void *self, uint32_t n) {
    record(0xbcf940, self), record(0xbcf940, (void *)(uintptr_t)n);
    *arena<uint32_t>(0x1800 + 0xc) = (uint32_t)(uintptr_t)arena<void>(0x1900);
    return arena<void>(0x1800);
}
static uint32_t g_h5_more[4];
#else
    {
        auto text_ref = [](Rng &r) {
            h4_objects(r);
            // entries: none, or objects (0x600, 0x900) with the table, low bits of +4 random
            const uint32_t entries[3] = {0, (uint32_t)(uintptr_t)arena<void>(0x600), (uint32_t)(uintptr_t)arena<void>(0x900)};
            *arena<uint32_t>(0x100 + 4) = entries[r.range(0, 2)] | r.range(0, 3);
            *arena<uint32_t>(0xc00 + 4) = entries[r.range(0, 2)] | r.range(0, 3);
            h4_slot_is(4, (void *)&h4_s1<0x4a04>);
            h4_slot_is(8, (void *)&h4_s1<0x4a08>);
            h5_text(r, 0x1400), h5_text(r, 0x1500);
            *arena<uint32_t>(0x100 + 0x18) = (uint32_t)(uintptr_t)arena<void>(0x1400);
            *arena<uint32_t>(0xc00 + 0x18) = (uint32_t)(uintptr_t)arena<void>(r.range(0, 3) ? 0x1500 : 0x1400);
        };
        Test assign{0xbd14e0, text_ref,
                    [](void *fn) {
                        void *back = ((void *(__thiscall *)(void *, void *))fn)(h4_self(), arena<void>(0xc00));
                        return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0))};
                    }};
        assign.data = false;
        h4_stubbed(assign, {{0xbce010, (void *)stub_free_aligned}, {0xbce000, (void *)&h4_free}});
        quick(assign);
        Test text_dtor{0xbd1880, text_ref, [](void *fn) { ((void(__thiscall *)(void *))fn)(h4_self()); return Result{}; }};
        text_dtor.data = false;
        h4_stubbed(text_dtor, {{0xbce010, (void *)stub_free_aligned}, {0xbce000, (void *)&h4_free}});
        quick(text_dtor);

        // SharedText::Copy1106DC4: the global set in the call (globals aren't put back between runs)
        Test shared_copy{0x458150,
                         [](Rng &r) {
                             h4_objects(r);
                             h5_text(r, 0x1400);
                         },
                         [](void *fn) {
                             at<uint32_t>(0x1106dc4) = (uint32_t)(uintptr_t)arena<void>(0x1400);
                             void *back = ((void *(__thiscall *)(void *))fn)(h4_self());
                             return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0))};
                         }};
        shared_copy.prepare = [](const rewrite::Entry *) { g_h5_saved[0] = at<uint32_t>(0x1106dc4); };
        shared_copy.finish = [](const rewrite::Entry *) { at<uint32_t>(0x1106dc4) = g_h5_saved[0]; };
        quick(shared_copy);

        // WideString::Copy: a C text or none; out of memory sometimes
        Test wide_copy{0x41c740,
                       [](Rng &r) {
                           h4_objects(r);
                           arena<uint32_t>(0x84)[0] = r.range(0, 4), arena<uint8_t>(0x90)[0] = (uint8_t)r.range(0, 1);
                           *arena<uint32_t>(0x600 + 8) = r.range(0, 3) ? (uint32_t)(uintptr_t)arena<void>(0xb00) : 0;
                       },
                       [](void *fn) {
                           void *back = ((void *(__thiscall *)(void *, void *))fn)(h4_self(), arena<void>(0x600));
                           return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0))};
                       }};
        wide_copy.data = false;
        h4_stubbed(wide_copy, {{0xbcdfc0, (void *)&h4_alloc}, {0xbcf850, (void *)&h5_wide_create}, {0xbd0490, (void *)&h5_wide_empty}});
        quick(wide_copy);

        // The singletons: made already or not (the global set in the call), activated already or not, out of memory sometimes
        // (never: the game reads the object regardless)
        auto singleton = [](uintptr_t global, bool always_memory) {
            return [=](Rng &r) {
                h4_objects(r);
                h4_fill(r, 0x1400, 0x40);
                *arena<uint32_t>(0x1400) = (uint32_t)(uintptr_t)arena<void>(0x3000);
                arena<uint32_t>(0x84)[0] = always_memory ? 1 : r.range(0, 4);
                arena<uint8_t>(0x90)[0] = (uint8_t)r.range(0, 3);
                arena<uint32_t>(0x68)[0] = r.range(0, 2) ? 0 : (uint32_t)(uintptr_t)arena<void>(0x600);
                arena<uint32_t>(0x68)[1] = (uint32_t)global;
            };
        };
        auto singleton_call = [](void *fn) {
            uint32_t &global = at<uint32_t>(arena<uint32_t>(0x68)[1]);
            global = arena<uint32_t>(0x68)[0];
            const uint32_t got = (uint32_t)(uintptr_t)((void *(__cdecl *)())fn)();
            return Result{got ^ global * 3};
        };
        Test terrain{0x40a090, singleton(0x1311650, true), singleton_call};
        terrain.prepare = [](const rewrite::Entry *) {
            g_h5_saved[1] = at<uint32_t>(0x1311650);
            stubs_for_now({{0xbcdfc0, (void *)&h4_alloc}, {0x8d63a0, (void *)&h5_ctor_keeps<0x1311650, 0x8d63a0>}, {0x800860, (void *)&h4_s0<0x800860>},
                           {0x8d41b0, (void *)&h4_s2<0x8d41b0>}});
        };
        terrain.finish = [](const rewrite::Entry *) { unstub_many(); at<uint32_t>(0x1311650) = g_h5_saved[1]; };
        quick(terrain);
        Test path_manager{0x40a010, singleton(0x130625c, true), singleton_call};
        path_manager.prepare = [](const rewrite::Entry *) {
            g_h5_saved[1] = at<uint32_t>(0x130625c);
            stubs_for_now({{0xbcdfc0, (void *)&h4_alloc}, {0x7232c0, (void *)&h5_ctor_path}, {0x800860, (void *)&h4_s0<0x800860>}});
        };
        path_manager.finish = [](const rewrite::Entry *) { unstub_many(); at<uint32_t>(0x130625c) = g_h5_saved[1]; };
        quick(path_manager);
        Test game_time{0x444090, singleton(0x1106c54, true), singleton_call};
        game_time.prepare = [](const rewrite::Entry *) {
            g_h5_saved[1] = at<uint32_t>(0x1106c54);
            stubs_for_now({{0xbcdfc0, (void *)&h4_alloc}, {0x442230, (void *)&h5_ctor_keeps<0x1106c54, 0x442230>}, {0x800860, (void *)&h4_s0<0x800860>}});
        };
        game_time.finish = [](const rewrite::Entry *) { unstub_many(); at<uint32_t>(0x1106c54) = g_h5_saved[1]; };
        quick(game_time);

        // Callback::~Callback: something held or not
        Test callback{0xbe47b0,
                      [](Rng &r) {
                          h4_objects(r);
                          h4_slot_is(0, (void *)&h4_s1<0x4a00>);
                          *arena<uint32_t>(0x100 + 4) = r.range(0, 3) ? (uint32_t)(uintptr_t)arena<void>(0x600) : 0;
                      },
                      [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(h4_self())}; }};
        callback.data = false;
        h4_stubbed(callback, {{0xbcddf0, (void *)&h4_s0<0xbcddf0>}});
        quick(callback);

        auto place = [](void *back) { return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0))}; };
        Test idset{0x48a400, [](Rng &r) { h4_objects(r); }, [=](void *fn) { return place(((void *(__thiscall *)(void *))fn)(h4_self())); }};
        idset.data = false;
        h4_stubbed(idset, {{0xcded30, (void *)&h4_s2<0xcded30>}});
        quick(idset);

        Test table_402970{0x402970, [](Rng &r) { h4_objects(r); }, [](void *fn) { return h4_wide(((uint64_t(__thiscall *)(void *))fn)(h4_self())); }};
        table_402970.data = false;
        h4_stubbed(table_402970, {{0xbd36c0, (void *)&h4_s0<0xbd36c0>}});
        quick(table_402970);

        // SlotPool::Init: 0-40 slots, a step of 1-64
        Test pool_init{0xcded30,
                       [](Rng &r) {
                           h4_objects(r);
                           h4_fill(r, 0x4000, 0x1000);
                           *arena<uint32_t>(0x8c) = 0;
                           arena<int32_t>(0x60)[0] = r.range(0, 40), arena<int32_t>(0x60)[1] = r.range(1, 64);
                       },
                       [=](void *fn) { return place(((void *(__thiscall *)(void *, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1))); }};
        pool_init.data = false;
        h4_stubbed(pool_init, {{0xbcdfd0, (void *)&h5_alloc_aligned}});
        quick(pool_init);

        // SlotPool::Remove: 16 slots (arena 0x4000) mostly used, the free list (0x4400) full or not, the lowest and highest
        // at n or n + 1 or elsewhere
        Test pool_remove{0xcdede0,
                         [](Rng &r) {
                             h4_objects(r);
                             h4_fill(r, 0x4000, 0x800);
                             int32_t *const pool = arena<int32_t>(0x100);
                             const int32_t n = r.range(0, 15);
                             for (int i = 0; i < 16; i++) arena<int32_t>(0x4000)[i] = r.range(0, 2) ? r.range(1, 99) : 0;
                             pool[0] = (int32_t)(uintptr_t)arena<void>(0x4000), pool[1] = 16;
                             pool[2] = (int32_t)(uintptr_t)arena<void>(0x4400), pool[3] = r.range(4, 12);
                             pool[4] = r.range(0, 1) ? pool[3] : r.range(0, pool[3] - 1), pool[5] = r.range(1, 8);
                             pool[6] = r.range(0, 1) ? n : r.range(0, 16);
                             pool[7] = r.range(0, 1) ? n + 1 : r.range(0, 17);
                             arena<int32_t>(0x60)[0] = n;
                         },
                         [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))}; }};
        pool_remove.data = false;
        h4_stubbed(pool_remove, {{0x417c20, (void *)&h4_s1<0x417c20>}});
        quick(pool_remove);

        // Window::SetFlagsDC: any mask and values (bit 0 asked about or not); the colours set in the call
        Test flags_dc{0x6a9e50,
                      [](Rng &r) {
                          h4_objects(r);
                          h4_args(r);
                          arena<uint32_t>(0x60)[2] = r.next(), arena<uint32_t>(0x60)[3] = r.next();
                      },
                      [](void *fn) {
                          at<uint32_t>(0x1301e2c) = h4_arg(2), at<uint32_t>(0x1302bd8) = h4_arg(3);
                          return Result{((uint32_t(__thiscall *)(void *, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1))};
                      }};
        flags_dc.prepare = [](const rewrite::Entry *) {
            g_h5_saved[1] = at<uint32_t>(0x1301e2c), g_h5_saved[2] = at<uint32_t>(0x1302bd8);
            stubs_for_now({{0xbd14e0, (void *)&h5_text_assign}});
        };
        flags_dc.finish = [](const rewrite::Entry *) {
            unstub_many();
            at<uint32_t>(0x1301e2c) = g_h5_saved[1], at<uint32_t>(0x1302bd8) = g_h5_saved[2];
        };
        quick(flags_dc);

        // Window::ForEachChild: 0-4 children, some nodes without one; a told child sometimes leaves the list
        Test each_child{0x6ae7c0,
                        [](Rng &r) {
                            h4_objects(r);
                            h5_children(r);
                            *arena<uint32_t>(0x600) = (uint32_t)(uintptr_t)arena<void>(0x3100);
                            *arena<uint32_t>(0x3100) = (uint32_t)(uintptr_t)&h5_request_slot;
                        },
                        [](void *fn) {
                            void *back = ((void *(__thiscall *)(void *, void *))fn)(h4_self(), arena<void>(0x600));
                            return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0))};
                        }};
        each_child.data = false;
        quick(each_child);

        // String::String: no text, or a C text of 0-40 characters (letters, other bytes, signed ones) copied or borrowed
        Test string_ctor{0xbec4b0,
                         [](Rng &r) {
                             h4_objects(r);
                             *arena<uint32_t>(0x8c) = 0;
                             const int n = r.range(0, 40);
                             char *const text = arena<char>(0x1400);
                             for (int i = 0; i < n; i++) text[i] = (char)(r.range(0, 2) ? r.range('a', 'z') : r.range(1, 255));
                             text[n] = 0;
                             arena<uint32_t>(0x60)[0] = r.range(0, 5) ? (uint32_t)(uintptr_t)text : 0;
                             arena<uint32_t>(0x60)[1] = r.range(0, 1) ? 0 : r.next() | 1;
                         },
                         [=](void *fn) { return place(((void *(__thiscall *)(void *, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1))); }};
        string_ctor.data = false;
        h4_stubbed(string_ctor, {{0xbcdfd0, (void *)&h5_alloc_aligned}});
        quick(string_ctor);

        // NameTable::Set: numbers within the table or past it; a table with entries (some empty) or none yet; out of memory
        // sometimes
        Test name_set{0xbecc10,
                      [](Rng &r) {
                          h4_objects(r);
                          h4_fill(r, 0x4000, 0x1000);
                          *arena<uint32_t>(0x8c) = 0;
                          arena<uint32_t>(0x84)[0] = r.range(0, 5);
                          // (a table without a block has no entries: the game would read through null otherwise)
                          const bool block = r.range(0, 4) != 0;
                          const int32_t count = block ? r.range(1, 12) : 0;
                          *arena<int32_t>(0x100 + 0x18) = count;
                          *arena<uint32_t>(0x100 + 0x14) = block ? (uint32_t)(uintptr_t)arena<void>(0x3400) : 0;
                          for (int i = 0; i < 12; i++) arena<uint32_t>(0x3400)[i] = r.range(0, 1) ? 0 : r.next();
                          *arena<int32_t>(0x600 + 0xc) = r.range(0, 1) ? r.range(0, count) : r.range(0, 30);
                      },
                      [](void *fn) { ((void(__thiscall *)(void *, void *))fn)(h4_self(), arena<void>(0x600)); return Result{}; }};
        name_set.data = false;
        h4_stubbed(name_set, {{0xbcdfd0, (void *)&h5_alloc_aligned}, {0xbce010, (void *)stub_free_aligned}, {0xbcdfc0, (void *)&h4_alloc},
                              {0xbec570, (void *)&h4_s1<0xbec570>}});
        quick(name_set);

        // Section::Enter: a parent (whose children's list is a ring at arena 0x1400) or none; the top sections' holder made
        // already (arena 0x1800, its head the same ring) or not. The globals are set in the call.
        Test section{0x46fc00,
                     [](Rng &r) {
                         h4_objects(r);
                         h4_fill(r, 0x1400, 0x40), h4_fill(r, 0x1800, 0x40);
                         uint32_t *const head = arena<uint32_t>(0x1400), *const other = arena<uint32_t>(0x1410);
                         head[0] = head[1] = (uint32_t)(uintptr_t)other;
                         other[0] = other[1] = (uint32_t)(uintptr_t)head;
                         *arena<uint32_t>(0x600 + 0x348) = (uint32_t)(uintptr_t)head;
                         arena<uint32_t>(0x1800)[4] = (uint32_t)(uintptr_t)head;
                         arena<uint32_t>(0x68)[0] = r.range(0, 1) ? (uint32_t)(uintptr_t)arena<void>(0x600) : 0;
                         arena<uint32_t>(0x68)[1] = r.range(0, 1) ? (uint32_t)(uintptr_t)arena<void>(0x1800) : 0;
                     },
                     [](void *fn) {
                         at<uint32_t>(0x12f0058) = arena<uint32_t>(0x68)[0], at<uint32_t>(0x12f005c) = arena<uint32_t>(0x68)[1];
                         ((void(__thiscall *)(void *))fn)(h4_self());
                         return Result{at<uint32_t>(0x12f005c)};
                     }};
        section.prepare = [](const rewrite::Entry *) {
            g_h5_saved[1] = at<uint32_t>(0x12f0058), g_h5_saved[2] = at<uint32_t>(0x12f005c);
            stubs_for_now({{0xbcdfc0, (void *)&h5_alloc_holder}});
        };
        section.finish = [](const rewrite::Entry *) {
            unstub_many();
            at<uint32_t>(0x12f0058) = g_h5_saved[1], at<uint32_t>(0x12f005c) = g_h5_saved[2];
        };
        quick(section);

        // RenderStats::AddBatch: every primitive type 0-7 (sometimes any), counts of any size, detail or not, buffers or none
        Test render_batch{0xcd63a0,
                          [](Rng &r) {
                              h4_objects(r);
                              h4_args(r);
                              *arena<uint16_t>(0x600 + 6) = (uint16_t)(r.range(0, 3) ? r.range(0, 7) : r.next());
                              *arena<int32_t>(0x600 + 8) = r.range(0, 1) ? r.range(-5, 3000) : (int32_t)r.next();
                              if (r.range(0, 1)) arena<uint32_t>(0x60)[0] &= ~0xffu;
                              arena<uint8_t>(0x94)[0] = (uint8_t)r.range(0, 1), arena<uint8_t>(0x94)[1] = (uint8_t)r.range(0, 1);
                              h4_slot_is(0x10, (void *)&h5_vertices);
                              h4_slot_is(0x14, (void *)&h5_indices);
                          },
                          [](void *fn) { ((void(__thiscall *)(void *, void *, uint32_t))fn)(h4_self(), arena<void>(0x600), h4_arg(0)); return Result{}; }};
        render_batch.data = false;
        quick(render_batch);

        // ---- batch 5 ----
        // Array4::SetCapacity: the same size or another (0-40), a block or none
        Test array4{0x423de0,
                    [](Rng &r) {
                        h4_objects(r);
                        h4_fill(r, 0x1400, 0x100), h4_fill(r, 0x4000, 0x1000);
                        *arena<uint32_t>(0x8c) = 0;
                        const int32_t count = r.range(0, 40);
                        *arena<uint32_t>(0x100) = count ? (uint32_t)(uintptr_t)arena<void>(0x1400) : (r.range(0, 1) ? 0 : (uint32_t)(uintptr_t)arena<void>(0x1400));
                        *arena<int32_t>(0x104) = count;
                        arena<int32_t>(0x60)[0] = r.range(0, 3) ? r.range(0, 40) : count;
                    },
                    [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))}; }};
        array4.data = false;
        h4_stubbed(array4, {{0xbcdfd0, (void *)&h5_alloc_aligned}, {0xbce010, (void *)stub_free_aligned}});
        quick(array4);

        // ManagedObject::ManagedObject: an owner (ready or not) or none (the shared one); an id or 0; the counter below, at or
        // above the id. The globals are set in the call.
        Test managed{0x800a80,
                     [](Rng &r) {
                         h4_objects(r);
                         h4_fill(r, 0x1400, 0x40);
                         uint32_t *const head = arena<uint32_t>(0x1400), *const other = arena<uint32_t>(0x1410);
                         head[0] = head[1] = (uint32_t)(uintptr_t)other;
                         other[0] = other[1] = (uint32_t)(uintptr_t)head;
                         arena<uint8_t>(0x600)[4] = (uint8_t)r.range(0, 1), arena<uint8_t>(0x900)[4] = (uint8_t)r.range(0, 1);
                         h4_slot_is(4, (void *)&h4_s0<0x4a04>);
                         arena<uint32_t>(0x60)[0] = r.range(0, 1) ? (uint32_t)(uintptr_t)arena<void>(0x600) : 0;
                         const bool given = r.range(0, 1);
                         arena<uint32_t>(0x60)[1] = given ? r.range(0, 50) : 0, arena<uint32_t>(0x60)[2] = given && r.range(0, 3) == 0 ? r.next() : 0;
                         arena<uint32_t>(0x68)[0] = r.range(0, 60), arena<uint32_t>(0x68)[1] = r.range(0, 5) ? 0 : r.next();
                         if (given && r.range(0, 2) == 0) arena<uint32_t>(0x68)[0] = arena<uint32_t>(0x60)[1], arena<uint32_t>(0x68)[1] = arena<uint32_t>(0x60)[2];   // (the id at the counter)
                     },
                     [](void *fn) {
                         at<uint32_t>(0x10f06c8) = arena<uint32_t>(0x68)[0], at<uint32_t>(0x10f06cc) = arena<uint32_t>(0x68)[1];
                         at<uint32_t>(0x130abec) = (uint32_t)(uintptr_t)arena<void>(0x900);
                         at<uint32_t>(0x10f06e0) = (uint32_t)(uintptr_t)arena<void>(0x1400);
                         void *back = ((void *(__thiscall *)(void *, uint32_t, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1), h4_arg(2));
                         return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0)) ^ at<uint32_t>(0x10f06c8) * 3 ^ at<uint32_t>(0x10f06cc) * 5};
                     }};
        managed.prepare = [](const rewrite::Entry *) {
            g_h5_more[0] = at<uint32_t>(0x10f06c8), g_h5_more[1] = at<uint32_t>(0x10f06cc), g_h5_more[2] = at<uint32_t>(0x130abec), g_h5_more[3] = at<uint32_t>(0x10f06e0);
            stubs_for_now({{0x805700, (void *)&h4_handle_of}});
        };
        managed.finish = [](const rewrite::Entry *) {
            unstub_many();
            at<uint32_t>(0x10f06c8) = g_h5_more[0], at<uint32_t>(0x10f06cc) = g_h5_more[1], at<uint32_t>(0x130abec) = g_h5_more[2], at<uint32_t>(0x10f06e0) = g_h5_more[3];
        };
        quick(managed);

        // WideString::FromCAndWide: C texts of 0-20 bytes, wide strings of 0-20 characters (some 0 inside)
        Test wide_join{0x403ce0,
                       [](Rng &r) {
                           h4_objects(r);
                           h4_fill(r, 0xa00, 0x400), h4_fill(r, 0x1800, 0x200);
                           arena<uint32_t>(0x84)[0] = 1;
                           const int n = r.range(0, 20);
                           for (int i = 0; i < n; i++) arena<char>(0xc00)[i] = (char)r.range(1, 255);
                           arena<char>(0xc00)[n] = 0;
                           *arena<uint32_t>(0xa00 + 4) = r.range(0, 20);
                           *arena<uint32_t>(0xa00 + 0xc) = (uint32_t)(uintptr_t)arena<void>(0xb00);
                           for (int i = 0; i < 24; i++) arena<uint16_t>(0xb00)[i] = (uint16_t)(r.range(0, 9) ? r.range(1, 0xffff) : 0);
                           arena<uint32_t>(0x60)[0] = (uint32_t)(uintptr_t)arena<void>(0xa00);
                       },
                       [](void *fn) {
                           void *back = ((void *(__fastcall *)(void *, const char *, void *))fn)(arena<void>(0x70 + 0x10), arena<char>(0xc00), arena<void>(0x60));
                           return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0))};
                       }};
        wide_join.data = false;
        h4_stubbed(wide_join, {{0xbcdfc0, (void *)&h4_alloc}, {0xbcf940, (void *)&h5_wide_room}});
        quick(wide_join);
    }
#endif
