// Tests for forever/src/rewrite/hand4.cpp (hand-written rewrites, one at a time).
#if EQUIV_PART == 1
// Objects at arena 0x100 (self), 0x600 and 0x900, each with the table at arena 0x3000 (64 slots). Stand-ins note who
// called them and with what, flip the object's flags at +0x2C by the value at arena 0x78 (so a function that reads them
// again after a call is told from one that doesn't), and answer from a seed (0x74) and a count of calls (0x70): 64 bits,
// the low byte sometimes 0.
static uint64_t h4_answer(uint32_t tag) {
    uint32_t &count = *arena<uint32_t>(0x70);
    uint32_t x = (*arena<uint32_t>(0x74) ^ tag) + 0x9e3779b9u * ++count;
    x ^= x >> 15; x *= 0x2c1b3c6du; x ^= x >> 12;
    if (*arena<uint32_t>(0x74) >> 3 & 1 && count & 1) x &= ~0xffu;
    return (uint64_t)(x * 0x297a2d39u) << 32 | x;
}
static bool h4_in_arena(const void *p) { return (const uint8_t *)p >= arena<uint8_t>(0) && (const uint8_t *)p < arena<uint8_t>(0x8000); }
static void h4_touch(uint32_t tag, void *self) {
    record(tag, self);
    if (!h4_in_arena(self)) return;
    uint32_t &flags = ((uint32_t *)self)[0x2c / 4];
    record(tag, (void *)(uintptr_t)flags);
    flags ^= *arena<uint32_t>(0x78);
}
template <uint32_t TAG> static uint64_t __thiscall h4_s0(void *self) { h4_touch(TAG, self); return h4_answer(TAG); }
template <uint32_t TAG> static uint64_t __thiscall h4_s1(void *self, uint32_t a) {
    h4_touch(TAG, self); record(TAG, (void *)(uintptr_t)a);
    return h4_answer(TAG);
}
template <uint32_t TAG> static uint64_t __thiscall h4_s2(void *self, uint32_t a, uint32_t b) {
    h4_touch(TAG, self); record(TAG, (void *)(uintptr_t)a); record(TAG, (void *)(uintptr_t)b);
    return h4_answer(TAG);
}
static uint64_t __thiscall h4_images(void *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g) {
    h4_touch(0x67b710, self);
    for (uint32_t v : {a, b, c, d, e, f, g}) record(0x67b710, (void *)(uintptr_t)v);
    return h4_answer(0x67b710);
}
// Resource::FindCD21E0's stand-in: notes what it is given; gives -1 once it has been called the number of times at 0x7C
static int32_t __fastcall h4_find(int32_t last, int32_t b, int32_t a, int32_t c) {
    for (int32_t v : {last, b, a, c}) record(0xcd21e0, (void *)(uintptr_t)v);
    const uint32_t n = ++*arena<uint32_t>(0x7c);
    if (n >= *arena<uint32_t>(0x80)) return -1;
    return (int32_t)(uint32_t)h4_answer(0xcd21e0);
}
static void h4_fill(Rng &r, size_t at, size_t bytes) {
    for (size_t k = 0; k < bytes; k += 4) *arena<uint32_t>(at + k) = r.next();
}
// the common setup: random objects, each with the table; every slot an h4_s0 unless the test says otherwise
static void h4_objects(Rng &r) {
    h4_fill(r, 0x100, 0x1000);
    for (size_t at : {0x100, 0x600, 0x900}) *arena<uint32_t>(at) = (uint32_t)(uintptr_t)arena<void>(0x3000);
    for (int k = 0; k < 64; k++) arena<uint32_t>(0x3000)[k] = (uint32_t)(uintptr_t)&h4_s0<0x4a00>;
    *arena<uint32_t>(0x70) = 0, *arena<uint32_t>(0x74) = r.next(), *arena<uint32_t>(0x78) = r.range(0, 1) ? 0 : r.next();
    *arena<uint32_t>(0x7c) = 0, *arena<uint32_t>(0x80) = r.range(1, 6);
    arena<uint32_t>(CALL_LOG)[0] = 0;
}
static void h4_slot_is(int offset, void *fn) { arena<uint32_t>(0x3000)[offset / 4] = (uint32_t)(uintptr_t)fn; }
static Result h4_wide(uint64_t v) { return Result{(uint32_t)v ^ (uint32_t)(v >> 32) * 3}; }
static void *h4_self() { return arena<void>(0x100); }
static uint32_t h4_arg(int k) { return arena<uint32_t>(0x60)[k]; }
static void h4_args(Rng &r) {
    for (int k = 0; k < 4; k++) arena<uint32_t>(0x60)[k] = r.next();
}
// a test with the game functions given stood in for while each copy is checked
static void h4_stubbed(Test &t, std::vector<std::pair<uint32_t, void *>> stubs) {
    t.prepare = [stubs](const rewrite::Entry *) { stubs_for_now(stubs); };
    t.finish = [](const rewrite::Entry *) { unstub_many(); };
}
// ---- batch 2's stand-ins ----
static uint32_t __cdecl h4_free(void *p) { record(0xbce000, p); return (uint32_t)h4_answer(0xbce000); }
static void *__cdecl h4_alloc(uint32_t size) {
    record(0xbcdfc0, (void *)(uintptr_t)size);
    return arena<uint32_t>(0x84)[0] ? arena<void>(0x1400) : nullptr;
}
static void *__stdcall h4_handle_by_id(uint32_t lo, uint32_t hi) {
    record(0x805650, (void *)(uintptr_t)lo), record(0x805650, (void *)(uintptr_t)hi);
    return arena<void>(0xc00);
}
// the text size: two floats from arena 0x88, put where asked; that place given back, or one of the arena's
static void *__thiscall h4_text_size(void *self, float *out, float scale) {
    uint32_t bits;
    memcpy(&bits, &scale, 4);
    record(0x6adcc0, self), record(0x6adcc0, (void *)(uintptr_t)bits);
    if (arena<uint32_t>(0x74)[0] & 1) return arena<void>(0x88);
    memcpy(out, arena<void>(0x88), 8);
    return out;
}
static uint32_t __thiscall h4_layout_rect(void *self, const uint32_t *rect) {
    record(0x6afaf0, self);
    for (int k = 0; k < 4; k++) record(0x6afaf0, (void *)(uintptr_t)rect[k]);
    return (uint32_t)h4_answer(0x6afaf0);
}
static uint32_t g_h4_registry;
// ---- batch 3's stand-ins ----
static void __thiscall h4_request(void *self, const uint32_t *request) {
    record(0x6ae7c0, self);
    for (int k = 0; k < 4; k++) record(0x6ae7c0, (void *)(uintptr_t)request[k]);
}
// a member's class: the arena's at 0x2000, or none (byte 0x84)
static void *__thiscall h4_member_class(void *self) {
    record(0x4a04, self);
    return arena<uint8_t>(0x84)[0] ? arena<void>(0x2000) : nullptr;
}
static void *__fastcall h4_ready(uint32_t what) {
    record(0xbe8e40, (void *)(uintptr_t)what);
    return arena<uint8_t>(0x84)[0] ? arena<void>(0x600) : nullptr;
}
static uint64_t __thiscall h4_call10(void *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h,
                                     uint32_t i, uint32_t j) {
    h4_touch(0xbe8ea0, self);
    for (uint32_t v : {a, b, c, d, e, f, g, h, i, j}) record(0xbe8ea0, (void *)(uintptr_t)v);
    return h4_answer(0xbe8ea0);
}
static void *__thiscall h4_handle_of(void *object) {
    record(0x805700, object);
    return arena<void>(0xc00);
}
// calls a function taking a cell in edi and a direction in esi, answering in eax (Grid3::RotateIndex)
static int32_t h4_call_edi_esi(void *fn, int32_t cell, uint32_t direction) {
    int32_t out;
    __asm__ volatile("calll *%3" : "=a"(out), "+D"(cell), "+S"(direction) : "r"(fn) : "ecx", "edx", "memory", "cc");
    return out;
}
static uint32_t g_h4_group_id;
#else
    {
        // ManagedObject::Activate: slots 2 and 3; flags with bit 1 set or clear
        Test activate{0x800860,
                      [](Rng &r) {
                          h4_objects(r);
                          h4_slot_is(8, (void *)&h4_s0<0x4a08>);
                          h4_slot_is(0xc, (void *)&h4_s0<0x4a0c>);
                          *arena<uint32_t>(0x100 + 0x2c) = r.next();
                      },
                      [](void *fn) { return h4_wide(((uint64_t(__thiscall *)(void *))fn)(h4_self())); }};
        activate.data = false;
        quick(activate);

        // Window::HandleEvent: the own handler (sometimes al 0), a parent or none
        Test handle_event{0x6ad520,
                          [](Rng &r) {
                              h4_objects(r);
                              h4_args(r);
                              h4_slot_is(0xc4, (void *)&h4_s2<0x4ac4>);
                              h4_slot_is(0xc0, (void *)&h4_s2<0x4ac0>);
                              *arena<uint32_t>(0x100 + 0x3c) = r.range(0, 2) ? (uint32_t)(uintptr_t)arena<void>(0x600) : 0;
                          },
                          [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1))}; }};
        handle_event.data = false;
        quick(handle_event);

        Test relation{0x6b1640, [](Rng &r) { h4_objects(r); h4_args(r); },
                      [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1), h4_arg(2))}; }};
        relation.data = false;
        h4_stubbed(relation, {{0x6afaf0, (void *)&h4_s1<0x6afaf0>}, {0x6b1330, (void *)&h4_s2<0x6b1330>}});
        quick(relation);

        Test zero_pair{0x6acda0, [](Rng &r) { h4_objects(r); },
                       [](void *fn) {
                           void *back = ((void *(__thiscall *)(void *, void *))fn)(h4_self(), arena<void>(0x600 + 8));
                           return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0))};
                       }};
        zero_pair.data = false;
        quick(zero_pair);

        Test thunk_67b3c0{0x67b4b0, [](Rng &r) { h4_objects(r); h4_args(r); },
                          [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, void *, uint32_t))fn)(h4_self(), arena<void>(0x600), h4_arg(0))}; }};
        thunk_67b3c0.data = false;
        h4_stubbed(thunk_67b3c0, {{0x67b3c0, (void *)&h4_s2<0x67b3c0>}});
        quick(thunk_67b3c0);

        Test single_image{0x67b800, [](Rng &r) { h4_objects(r); h4_args(r); },
                          [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1))}; }};
        single_image.data = false;
        h4_stubbed(single_image, {{0x67b710, (void *)&h4_images}});
        quick(single_image);

        Test value_ec{0x67a8a0,
                      [](Rng &r) {
                          h4_objects(r);
                          h4_args(r);
                          h4_slot_is(0xe4, (void *)&h4_s0<0x4ae4>);
                      },
                      [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))}; }};
        value_ec.data = false;
        quick(value_ec);

        // RunUntilDone: 1-6 rounds
        Test until_done{0xcd23a0, [](Rng &r) { h4_objects(r); h4_args(r); },
                        [](void *fn) { return Result{(uint32_t)((int32_t(__fastcall *)(uint32_t, uint32_t, uint32_t))fn)(h4_arg(0), h4_arg(1), h4_arg(2))}; }};
        until_done.data = false;
        h4_stubbed(until_done, {{0xcd21e0, (void *)&h4_find}});
        quick(until_done);

        // Table2C::Value and Effect::Entry40C3A0: entry 0-20 of a table at arena 0x1000
        auto table2c = [](Rng &r) {
            h4_objects(r);
            *arena<uint32_t>(0x100 + 0x2c) = (uint32_t)(uintptr_t)arena<void>(0x1000);
            arena<uint32_t>(0x60)[0] = r.range(0, 20);
        };
        auto table2c_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))}; };
        Test table2c_value{0x40c380, table2c, table2c_call};
        table2c_value.data = false;
        quick(table2c_value);
        Test table2c_entry{0x40c3a0, table2c, table2c_call};
        table2c_entry.data = false;
        quick(table2c_entry);

        Test forward3{0x4042d0,
                      [](Rng &r) {
                          h4_objects(r);
                          h4_args(r);
                          *arena<uint32_t>(0x100 + 4) = (uint32_t)(uintptr_t)arena<void>(0x600);
                          h4_slot_is(0xc, (void *)&h4_s1<0x4a0c>);
                      },
                      [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))}; }};
        forward3.data = false;
        quick(forward3);

        Test delete_child{0x63acb0,
                          [](Rng &r) {
                              h4_objects(r);
                              h4_args(r);
                              h4_slot_is(0, (void *)&h4_s1<0x4a00>);
                              *arena<uint32_t>(0x100 + 0x40) = r.range(0, 2) ? (uint32_t)(uintptr_t)arena<void>(0x600) : 0;
                          },
                          [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))}; }};
        delete_child.data = false;
        h4_stubbed(delete_child, {{0x6a1e20, (void *)&h4_s0<0x6a1e20>}});
        quick(delete_child);

        // Window::ChildrenSlot4ThenDelete: a window, or null
        Test children_delete{0x63aa90,
                             [](Rng &r) {
                                 h4_objects(r);
                                 h4_slot_is(0, (void *)&h4_s1<0x4a00>);
                                 arena<uint32_t>(0x60)[0] = r.range(0, 4) ? (uint32_t)(uintptr_t)h4_self() : 0;
                             },
                             [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)((void *)(uintptr_t)h4_arg(0))}; }};
        children_delete.data = false;
        h4_stubbed(children_delete, {{0x6afd90, (void *)&h4_s0<0x6afd90>}});
        quick(children_delete);

        // String::~String: owned (any non-zero byte) or not
        Test string_dtor{0xbec5e0,
                         [](Rng &r) {
                             h4_objects(r);
                             arena<uint8_t>(0x100)[8] = r.range(0, 1) ? 0 : (uint8_t)r.range(1, 255);
                         },
                         [](void *fn) { ((void(__thiscall *)(void *))fn)(h4_self()); return Result{}; }};
        string_dtor.data = false;
        h4_stubbed(string_dtor, {{0xbce010, (void *)stub_free_aligned}});
        quick(string_dtor);

        auto setter1 = [](Rng &r) { h4_objects(r); h4_args(r); };
        auto call1 = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))}; };
        auto call1_void = [](void *fn) { ((void(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0)); return Result{}; };
        auto call2 = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1))}; };
        auto call0 = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(h4_self())}; };
        auto call0_void = [](void *fn) { ((void(__thiscall *)(void *))fn)(h4_self()); return Result{}; };
        auto call0_place = [](void *fn) {
            void *back = ((void *(__thiscall *)(void *))fn)(h4_self());
            return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0))};
        };
        Test set10c{0x6a3120, setter1, call1};
        Test pair_e4{0x6a2b80, setter1, call2};
        Test set20{0xce4770, setter1, call1_void};
        Test offsets148{0x6a7920,
                        [](Rng &r) {
                            h4_objects(r);
                            h4_args(r);
                            *arena<uint32_t>(0x100 + 0xe4) = (uint32_t)(uintptr_t)arena<void>(0x600);
                        },
                        [](void *fn) {
                            void *back = ((void *(__thiscall *)(void *, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1));
                            return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0))};
                        }};
        Test zero6{0x843900, setter1, call0_place};
        Test buffer16{0x7e50e0, setter1, call0_place};
        Test set_fc{0x860530, setter1, call1};
        Test set_c0{0x9d4e40, setter1, call1_void};
        Test clear_10c{0x6c2090, setter1, call0_void};
        Test is_set{0xbb5120,
                    [](Rng &r) {
                        h4_objects(r);
                        if (r.range(0, 1)) *arena<int32_t>(0x100) = -1;
                    },
                    call0};
        Test value_e8cc{0x67ab30,
                        [](Rng &r) {
                            h4_objects(r);
                            *arena<uint32_t>(0x100 + 0xe8) = (uint32_t)(uintptr_t)arena<void>(0x600);
                        },
                        call0};
        for (Test *t : {&set10c, &pair_e4, &set20, &offsets148, &zero6, &buffer16, &set_fc, &set_c0, &clear_10c, &is_set, &value_e8cc}) {
            t->data = false;
            quick(*t);
        }

        // Sides::Rotate: mostly 4-bit sets and quarter turns 0-4, sometimes any values
        Test rotate{0x8438e0,
                    [](Rng &r) {
                        h4_objects(r);
                        arena<uint32_t>(0x60)[0] = r.range(0, 3) ? r.range(0, 15) : r.next();
                        arena<uint32_t>(0x60)[1] = r.range(0, 3) ? r.range(0, 4) : r.next();
                    },
                    [](void *fn) { return Result{((uint32_t(__fastcall *)(uint32_t, uint32_t))fn)(h4_arg(0), h4_arg(1))}; }};
        rotate.data = false;
        quick(rotate);

        Test rect_refresh{0x6afd40, setter1, call1};
        rect_refresh.data = false;
        h4_stubbed(rect_refresh, {{0x6afaf0, (void *)&h4_s1<0x6afaf0>}, {0x6afc20, (void *)&h4_s0<0x6afc20>}});
        quick(rect_refresh);

        Test slot48{0x67a3b0,
                    [](Rng &r) {
                        h4_objects(r);
                        h4_slot_is(0xc0, (void *)&h4_s2<0x4ac0>);
                    },
                    call0};
        slot48.data = false;
        quick(slot48);

        auto member = [](int at) {
            return [=](Rng &r) {
                h4_objects(r);
                h4_args(r);
                *arena<uint32_t>(0x100 + at) = (uint32_t)(uintptr_t)arena<void>(0x600);
            };
        };
        Test thunk_d8{0x616260, member(0xd8), [](void *fn) { return h4_wide(((uint64_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))); }};
        thunk_d8.data = false;
        h4_stubbed(thunk_d8, {{0x4d7e70, (void *)&h4_s1<0x4d7e70>}});
        quick(thunk_d8);
        Test thunk_e4{0x6a7910, member(0xe4),
                      [](void *fn) { return h4_wide(((uint64_t(__thiscall *)(void *, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1))); }};
        thunk_e4.data = false;
        h4_stubbed(thunk_e4, {{0x6a9e50, (void *)&h4_s2<0x6a9e50>}});
        quick(thunk_e4);

        Test middle{0xbc78f0,
                    [](Rng &r) {
                        h4_objects(r);
                        *arena<uint32_t>(0x100 + 0x20) = (uint32_t)(uintptr_t)arena<void>(0x600);
                        *arena<uint32_t>(0x100 + 0x24) = (uint32_t)(uintptr_t)arena<void>(0x900);
                        *arena<float>(0x600 + 0xc) = r.any_float();
                        *arena<float>(0x900 + 0xc) = r.any_float();
                    },
                    [](void *fn) { return Result{0, ((long double(__thiscall *)(void *))fn)(h4_self())}; }};
        middle.data = false;
        quick(middle);

        // Random::Ran0Range: the game's own generator (its state in .data, compared too); equal, ordered either way, NaNs
        Test ran0_range{0x475230,
                        [](Rng &r) {
                            h4_objects(r);
                            float lo = r.any_float(), hi = r.range(0, 5) ? r.any_float() : lo;
                            memcpy(arena<void>(0x60), &lo, 4), memcpy(arena<void>(0x64), &hi, 4);
                            arena<uint32_t>(0x68)[0] = r.next();
                        },
                        [](void *fn) {
                            at<uint32_t>(0x10ec9e0) = arena<uint32_t>(0x68)[0];   // (the generator's state, not put back between runs)
                            return Result{0, ((long double(__stdcall *)(float, float))fn)(*arena<float>(0x60), *arena<float>(0x64))};
                        }};
        ran0_range.prepare = [](const rewrite::Entry *) { g_h4_registry = at<uint32_t>(0x10ec9e0); };
        ran0_range.finish = [](const rewrite::Entry *) { at<uint32_t>(0x10ec9e0) = g_h4_registry; };
        quick(ran0_range);

        Test first_listed{0x4bf970,
                          [](Rng &r) {
                              h4_objects(r);
                              *arena<uint32_t>(0x100 + 0xb0) = r.range(0, 3) ? (uint32_t)(uintptr_t)arena<void>(0x600) : 0;
                              *arena<uint32_t>(0x600) = (uint32_t)(uintptr_t)arena<void>(0x900);
                              if (r.range(0, 2) == 0) *arena<uint32_t>(0x900) = 0;
                          },
                          call0};
        first_listed.data = false;
        quick(first_listed);

        // Node::TotalScale: a chain of 1-5 nodes (0x200 apart from arena 0x100), scales mostly ordinary
        Test total_scale{0x484c70,
                         [](Rng &r) {
                             h4_objects(r);
                             const int n = r.range(1, 5);
                             for (int i = 0; i < n; i++) {
                                 uint8_t *const node = arena<uint8_t>(0x100 + i * 0x200);
                                 *(uint32_t *)(node + 0x3c) = i + 1 < n ? (uint32_t)(uintptr_t)(node + 0x200) : 0;
                                 *(float *)(node + 0xc4) = r.range(0, 7) ? r.real(-4, 4) : r.any_float();
                             }
                         },
                         [](void *fn) { return Result{0, ((long double(__thiscall *)(void *))fn)(h4_self())}; }};
        total_scale.data = false;
        quick(total_scale);

        // Table104::Entry: a count of -2 to 20, n of -3 to 25
        Test table104{0x989090,
                      [](Rng &r) {
                          h4_objects(r);
                          *arena<uint32_t>(0x100 + 0x104) = (uint32_t)(uintptr_t)arena<void>(0x1000);
                          *arena<int32_t>(0x100 + 0x108) = r.range(-2, 20);
                          arena<int32_t>(0x60)[0] = r.range(0, 9) ? r.range(-3, 25) : (int32_t)r.next();
                      },
                      call1};
        table104.data = false;
        quick(table104);

        // MainCamera::UpdateMode: mode 0-3 of the list, each mode an object of its own
        Test camera_mode{0xa62ef0,
                         [](Rng &r) {
                             h4_objects(r);
                             h4_args(r);
                             h4_slot_is(0xc, (void *)&h4_s1<0x4a0c>);
                             const uint32_t n = r.range(0, 3);
                             *arena<uint32_t>(0x100 + 0x3b4) = n;
                             for (int i = 0; i < 4; i++) {
                                 uint8_t *const mode = arena<uint8_t>(0x1400 + i * 0x40);
                                 *(uint32_t *)mode = (uint32_t)(uintptr_t)arena<void>(0x3000);
                                 *arena<uint32_t>(0x100 + 0x3b8 + i * 4) = (uint32_t)(uintptr_t)mode;
                             }
                         },
                         [](void *fn) { return h4_wide(((uint64_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))); }};
        camera_mode.data = false;
        quick(camera_mode);

        // ---- batch 2 ----
        // ObjectRef::~ObjectRef: its link in a ring of 2 or 3 (the others at arena 0x600 and 0x900)
        Test objectref_dtor{0x40f730,
                            [](Rng &r) {
                                h4_objects(r);
                                *arena<uint32_t>(0x100 + 4) = (uint32_t)(uintptr_t)arena<void>(0xc00);
                                uint32_t *const nodes[3] = {arena<uint32_t>(0x100 + 8), arena<uint32_t>(0x600 + 0x40), arena<uint32_t>(0x900 + 0x40)};
                                const int n = r.range(2, 3);
                                for (int i = 0; i < n; i++) {
                                    nodes[i][0] = (uint32_t)(uintptr_t)nodes[(i + 1) % n];
                                    nodes[(i + 1) % n][1] = (uint32_t)(uintptr_t)nodes[i];
                                }
                            },
                            [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(h4_self())}; }};
        objectref_dtor.data = false;
        h4_stubbed(objectref_dtor, {{0x8055c0, (void *)&h4_s1<0x8055c0>}});
        quick(objectref_dtor);

        // Handle::For: an object or none; the handle at arena 0xC00 already on it or not; 0-4 references in its list
        Test handle_for{0x805700,
                        [](Rng &r) {
                            h4_objects(r);
                            h4_fill(r, 0xc00, 0x40);
                            h4_fill(r, 0x1400, 0x800);
                            void *const object = r.range(0, 4) ? h4_self() : nullptr;
                            arena<uint32_t>(0x60)[0] = (uint32_t)(uintptr_t)object;
                            if (r.range(0, 2) == 0) *arena<uint32_t>(0xc00 + 0xc) = (uint32_t)(uintptr_t)object;
                            const int n = r.range(0, 4);
                            *arena<uint32_t>(0xc00 + 0x10) = (uint32_t)(uintptr_t)arena<void>(0x1400);
                            for (int i = 0; i <= n; i++) {
                                uint32_t *const node = arena<uint32_t>(0x1400 + i * 0x20);
                                node[0] = i < n ? (uint32_t)(uintptr_t)arena<void>(0x1400 + (i + 1) * 0x20) : 0;
                                node[2] = (uint32_t)(uintptr_t)arena<void>(0x1800 + i * 0x40);
                                *arena<uint32_t>(0x1800 + i * 0x40) = (uint32_t)(uintptr_t)arena<void>(0x3000);
                            }
                        },
                        [](void *fn) { return Result{(uint32_t)(uintptr_t)((void *(__thiscall *)(void *))fn)((void *)(uintptr_t)h4_arg(0))}; }};
        handle_for.data = false;
        h4_stubbed(handle_for, {{0x805650, (void *)&h4_handle_by_id}});
        quick(handle_for);

        // Window::SetHeight: any place and size (NaNs, signalling ones, infinities among them)
        Test set_height{0x6b0940,
                        [](Rng &r) {
                            h4_objects(r);
                            for (int k : {0x17c, 0x180}) *arena<float>(k) = r.any_float();
                            *arena<float>(0x88) = r.any_float(), *arena<float>(0x8c) = r.any_float();
                        },
                        [](void *fn) { ((void(__thiscall *)(void *, uint32_t))fn)(h4_self(), 0x5a5a5a5a); return Result{}; }};
        set_height.data = false;
        h4_stubbed(set_height, {{0x6adcc0, (void *)&h4_text_size}, {0x6afaf0, (void *)&h4_layout_rect}});
        quick(set_height);

        // Registry::Ensure: made already (a place in the arena) or not; out of memory sometimes
        Test registry{0x481560,
                      [](Rng &r) {
                          h4_objects(r);
                          h4_fill(r, 0x1400, 0x40);
                          arena<uint32_t>(0x68)[0] = r.range(0, 2) ? 0 : (uint32_t)(uintptr_t)arena<void>(0x600);
                          arena<uint32_t>(0x84)[0] = r.range(0, 4);
                      },
                      [](void *fn) {
                          at<uint32_t>(0x12f4604) = arena<uint32_t>(0x68)[0];   // (the global, not put back between runs)
                          const uint32_t made = (uint32_t)(uintptr_t)((void *(__cdecl *)())fn)();
                          return Result{made ^ at<uint32_t>(0x12f4604) * 3};
                      }};
        registry.prepare = [](const rewrite::Entry *) {
            g_h4_registry = at<uint32_t>(0x12f4604);
            stubs_for_now({{0xbcdfc0, (void *)&h4_alloc}});
        };
        registry.finish = [](const rewrite::Entry *) {
            unstub_many();
            at<uint32_t>(0x12f4604) = g_h4_registry;
        };
        quick(registry);

        // Label::SetText: the same text or another; the old one's last use or not
        Test label_text{0x67b4f0,
                        [](Rng &r) {
                            h4_objects(r);
                            h4_fill(r, 0x1400, 0x200);
                            *arena<uint32_t>(0x100 + 0xf0) = (uint32_t)(uintptr_t)arena<void>(0x600);
                            *arena<uint32_t>(0x600 + 0x114) = (uint32_t)(uintptr_t)arena<void>(0x1400);
                            *arena<int32_t>(0x1400) = r.range(1, 3);
                            *arena<int32_t>(0x1500) = r.range(0, 5);
                            arena<uint32_t>(0x60)[0] = (uint32_t)(uintptr_t)arena<void>(r.range(0, 3) ? 0x1500 : 0x1400);
                        },
                        [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, void *))fn)(h4_self(), arena<void>(0x60))}; }};
        label_text.data = false;
        h4_stubbed(label_text, {{0xbce010, (void *)stub_free_aligned}, {0xbce000, (void *)&h4_free}, {0x6afc20, (void *)&h4_s0<0x6afc20>}});
        quick(label_text);

        // NumberField::BindFloat / BindInt: a value or none
        auto bind = [](Rng &r) {
            h4_objects(r);
            h4_args(r);
            if (r.range(0, 3) == 0) arena<uint32_t>(0x60)[0] = 0;
            *arena<uint32_t>(0x100 + 0xe4) = (uint32_t)(uintptr_t)arena<void>(0x600);
        };
        auto bind_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))}; };
        Test bind_float{0x6a8300, bind, bind_call};
        bind_float.data = false;
        h4_stubbed(bind_float, {{0x6a9e50, (void *)&h4_s2<0x6a9e50>}, {0x6a8220, (void *)&h4_s0<0x6a8220>}});
        quick(bind_float);
        Test bind_int{0x6a8380, bind, bind_call};
        bind_int.data = false;
        h4_stubbed(bind_int, {{0x6a8220, (void *)&h4_s0<0x6a8220>}});
        quick(bind_int);

        // ---- batch 3 ----
        // ListWindow::SetSelection: the same entry or another
        Test selection{0x6a0040,
                       [](Rng &r) {
                           h4_objects(r);
                           *arena<int32_t>(0x100 + 0x174) = r.range(-1, 5);
                           arena<int32_t>(0x60)[0] = r.range(-1, 5);
                       },
                       [](void *fn) { ((void(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0)); return Result{}; }};
        selection.data = false;
        h4_stubbed(selection, {{0x6ae7c0, (void *)&h4_request}});
        quick(selection);

        // ListWindow::SetCount: the same count or another, the selection below it or not (the game's SetSelection runs)
        Test list_count{0x6a0b20,
                        [](Rng &r) {
                            h4_objects(r);
                            *arena<int32_t>(0x100 + 0x170) = r.range(0, 6);
                            *arena<int32_t>(0x100 + 0x174) = r.range(-1, 6);
                            arena<int32_t>(0x60)[0] = r.range(0, 6);
                        },
                        [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))}; }};
        list_count.data = false;
        h4_stubbed(list_count, {{0x460f20, (void *)&h4_s1<0x460f20>}, {0x6ae7c0, (void *)&h4_request}, {0x6a0560, (void *)&h4_s0<0x6a0560>}});
        quick(list_count);

        // Window::SetContent: a content or none, fit or not (a byte); any floats
        Test content{0x6b01e0,
                     [](Rng &r) {
                         h4_objects(r);
                         h4_args(r);
                         if (r.range(0, 1)) arena<uint32_t>(0x60)[1] &= ~0xffu;
                         arena<uint32_t>(0x60)[0] = r.range(0, 4) ? (uint32_t)(uintptr_t)arena<void>(0x600) : 0;
                         *arena<uint32_t>(0x600 + 0xc) = (uint32_t)(uintptr_t)arena<void>(0x900);
                         for (int k : {0x17c, 0x180, 0x908, 0x90c}) *arena<float>(k) = r.any_float();
                     },
                     call2};
        content.data = false;
        h4_stubbed(content, {{0x6afaf0, (void *)&h4_layout_rect}});
        quick(content);

        // Person::SetAnimation: forced (a byte) or asked; animation 0x2A sometimes. Only al is compared: when forced the game
        // leaves the rest of eax as it came in.
        Test animation{0x7c31e0,
                       [](Rng &r) {
                           h4_objects(r);
                           h4_args(r);
                           if (r.range(0, 1)) arena<uint32_t>(0x60)[1] &= ~0xffu;
                           if (r.range(0, 2) == 0) arena<uint32_t>(0x60)[0] = 0x2a;
                           h4_slot_is(0xcc, (void *)&h4_s1<0x4acc>);
                       },
                       [](void *fn) { return Result{(uint8_t)((uint32_t(__thiscall *)(void *, uint32_t, uint32_t))fn)(h4_self(), h4_arg(0), h4_arg(1))}; }};
        animation.data = false;
        quick(animation);

        // GuestGroup::Member: member 0-4 (arena 0x1000), its object or none, a class or none, the interface's id within the
        // class's count or not, an entry or none
        Test group_member{0x773710,
                    [](Rng &r) {
                        h4_objects(r);
                        h4_fill(r, 0x1000, 0x1400);
                        const int n = r.range(0, 4);
                        arena<uint32_t>(0x60)[0] = n;
                        *arena<uint32_t>(0x100 + 0x60) = (uint32_t)(uintptr_t)arena<void>(0x1000);
                        *arena<uint32_t>(0x1000 + n * 20 + 4) = (uint32_t)(uintptr_t)arena<void>(0x1400);
                        *arena<uint32_t>(0x1400 + 0xc) = r.range(0, 4) ? (uint32_t)(uintptr_t)arena<void>(0x600) : 0;
                        h4_slot_is(4, (void *)&h4_member_class);
                        arena<uint8_t>(0x84)[0] = (uint8_t)r.range(0, 4);
                        *arena<uint32_t>(0x2000 + 0x14) = (uint32_t)(uintptr_t)arena<void>(0x2100);
                        *arena<int32_t>(0x2000 + 0x18) = r.range(0, 4);
                        at<int32_t>(0x130654c) = r.range(0, 3);
                        for (int k = 0; k < 4; k++) *arena<uint32_t>(0x2100 + k * 4) = r.range(0, 3) ? (uint32_t)(uintptr_t)arena<void>(0x2200) : 0;
                    },
                    [](void *fn) { return Result{(uint32_t)(uintptr_t)((void *(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0))}; }};
        group_member.prepare = [](const rewrite::Entry *) { g_h4_group_id = at<uint32_t>(0x130654c); };
        group_member.finish = [](const rewrite::Entry *) { at<uint32_t>(0x130654c) = g_h4_group_id; };
        quick(group_member);

        // KeyState::Held: codes around the masks' range, sometimes any
        Test key_held{0x43ffb0,
                      [](Rng &r) {
                          h4_objects(r);
                          *arena<uint32_t>(0x100 + 0x84) = (uint32_t)(uintptr_t)arena<void>(0x1000);
                          *arena<uint32_t>(0x100 + 0x70) = r.range(0, 15);
                          *arena<uint32_t>(0x100 + 0x74) = r.range(0, 15);
                          arena<uint32_t>(0x60)[0] = r.range(0, 3) ? r.range(0x1a, 0x3a) : r.next();
                          for (int k = 0; k < 16; k++)
                              if (r.range(0, 1)) arena<uint32_t>(0x1000)[k] = 0;
                      },
                      call1};
        key_held.data = false;
        quick(key_held);

        // Grid3::RotateIndex: cells -2 to 10 (sometimes any), every direction it knows and others
        Test rotate_index{0xaad5a0,
                          [](Rng &r) {
                              h4_objects(r);
                              static const uint32_t known[] = {0, 1, 2, 4, 8, 0x40, 0x80, 0xc0};
                              arena<int32_t>(0x60)[0] = r.range(0, 7) ? r.range(-2, 10) : (int32_t)r.next();
                              arena<uint32_t>(0x60)[1] = r.range(0, 3) ? known[r.range(0, 7)] : r.range(0, 2) ? r.range(0, 0xff) : r.next();
                          },
                          [](void *fn) { return Result{(uint32_t)h4_call_edi_esi(fn, (int32_t)h4_arg(0), h4_arg(1))}; }};
        rotate_index.data = false;
        quick(rotate_index);

        // Call10IfReady: an object or none
        Test call10{0xbe8fe0,
                    [](Rng &r) {
                        h4_objects(r);
                        h4_fill(r, 0x60, 0x10);
                        h4_fill(r, 0x90, 0x20);
                        arena<uint8_t>(0x84)[0] = (uint8_t)r.range(0, 3);
                    },
                    [](void *fn) {
                        const uint32_t *v = arena<uint32_t>(0x90);
                        return Result{((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))fn)(
                            h4_arg(0), h4_arg(1), v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7])};
                    }};
        call10.data = false;
        h4_stubbed(call10, {{0xbe8e40, (void *)&h4_ready}, {0xbe8ea0, (void *)&h4_call10}});
        quick(call10);

        // Reference::ToObject: the handle's list a ring of its head (arena 0x1400) and one more
        Test to_object{0x40f6e0,
                       [](Rng &r) {
                           h4_objects(r);
                           h4_fill(r, 0xc00, 0x40);
                           *arena<uint32_t>(0xc00 + 0x20) = (uint32_t)(uintptr_t)arena<void>(0x1400);
                           uint32_t *const head = arena<uint32_t>(0x1400), *const other = arena<uint32_t>(0x1410);
                           head[0] = head[1] = (uint32_t)(uintptr_t)other;
                           other[0] = other[1] = (uint32_t)(uintptr_t)head;
                           arena<uint32_t>(0x60)[0] = (uint32_t)(uintptr_t)arena<void>(0x600);
                       },
                       [](void *fn) {
                           void *back = ((void *(__thiscall *)(void *, uint32_t))fn)(h4_self(), h4_arg(0));
                           return Result{(uint32_t)((uintptr_t)back - (uintptr_t)arena<void>(0))};
                       }};
        to_object.data = false;
        h4_stubbed(to_object, {{0x805700, (void *)&h4_handle_of}});
        quick(to_object);
    }
#endif
