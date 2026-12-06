// Tests for forever/src/rewrite/hand3.cpp (hand-written rewrites, one at a time).
#if EQUIV_PART == 1
// a circular two-way list in the arena: a head at `at` and n more nodes after it, 16 bytes apart ({next, previous})
static void h3_ring(size_t at, int n) {
    uint32_t *const head = arena<uint32_t>(at);
    uint32_t *prev = head;
    for (int i = 1; i <= n; i++) {
        uint32_t *const node = arena<uint32_t>(at + i * 16);
        prev[0] = (uint32_t)(uintptr_t)node, node[1] = (uint32_t)(uintptr_t)prev;
        prev = node;
    }
    prev[0] = (uint32_t)(uintptr_t)head, head[1] = (uint32_t)(uintptr_t)prev;
}
static void h3_fill(Rng &r, size_t at, size_t bytes) {
    for (size_t k = 0; k < bytes; k += 4) *arena<uint32_t>(at + k) = r.next();
}
// a stand-in for Window::Mode6A7DF0 (0x6A7DF0): notes the window and answers by its value's place and limits
static uint32_t __thiscall h3_field_mode(uint8_t *self) {
    uint32_t *log = arena<uint32_t>(0x40);
    log[0]++, log[1] = (uint32_t)(uintptr_t)self;
    return *(uint32_t *)(self + 0xf8) * 3 ^ *(uint32_t *)(self + 0xfc) ^ log[0];
}
// a parser heap for Parser::Allocate / Free: blocks {size, next} from arena 0x1000 to 0x5000, each free or in use; the
// free ones listed in address order from the parser's own entry at +0x28 (the parser at arena 0x100). Gives the number of
// blocks in use, their places at arena 0x80.
static int h3_parser_heap(Rng &r) {
    h3_fill(r, 0x100, 0x40);
    h3_fill(r, 0x1000, 0x4000);
    *arena<uint32_t>(0x128) = r.range(0, 1) ? 0 : r.range(4, 64) * 4;
    uint32_t *link = arena<uint32_t>(0x12c);
    int used = 0;
    for (size_t at = 0x1000; at < 0x4f00;) {
        const uint32_t size = r.range(2, 0x40) * 4;
        uint32_t *const b = arena<uint32_t>(at);
        b[0] = size;
        if (r.range(0, 2) == 0 && used < 32) arena<uint32_t>(0x80)[used++] = (uint32_t)at;
        else *link = (uint32_t)(uintptr_t)b, link = b + 1;
        at += size;
    }
    *link = 0;
    *arena<uint32_t>(0x100) = r.range(0, 4) ? r.range(0, 0x4000) : 0;
    *arena<uint32_t>(0x138) = r.range(0, 0x4000);
    at<uint32_t>(0x13e6efc) = r.range(0, 100);
    return used;
}
// guest groups: the group at arena 0x100 with 0-5 members (entries at 0x200, their handles at 0x400), each member's object
// (0x1000 + 0x800 i) of the class at 0x3000 whose interface (the id in 0x130654C) is at +0x10; the part's +0x400 object has
// the table at 0x3500 (slots 17, 20, 21 answer from its +8)
static void *__thiscall h3_member_class(void *) { return arena<void>(0x3000); }
static long double __thiscall h3_part_float(uint8_t *self) { return *(float *)(self + 8); }
static int32_t __thiscall h3_part_int(uint8_t *self) { return *(int32_t *)(self + 8); }
static void h3_group(Rng &r) {
    h3_fill(r, 0x100, 0x40);
    const int n = r.range(0, 5);
    *arena<int32_t>(0x108) = n;
    *arena<uint32_t>(0x120) = (uint32_t)(uintptr_t)arena<void>(0x200);
    *arena<uint32_t>(0x3400 + 4) = (uint32_t)(uintptr_t)h3_member_class;
    *arena<uint32_t>(0x3000 + 0x14) = (uint32_t)(uintptr_t)arena<void>(0x3100);
    *arena<int32_t>(0x3000 + 0x18) = 3;
    for (int k = 0; k < 3; k++) *arena<uint32_t>(0x3100 + k * 4) = (uint32_t)(uintptr_t)arena<void>(0x3200);
    *arena<int32_t>(0x3200 + 0x10) = 0x10;
    at<int32_t>(0x130654c) = r.range(0, 2);
    *arena<uint32_t>(0x3500 + 0x44) = (uint32_t)(uintptr_t)h3_part_int;
    *arena<uint32_t>(0x3500 + 0x50) = (uint32_t)(uintptr_t)h3_part_float;
    *arena<uint32_t>(0x3500 + 0x54) = (uint32_t)(uintptr_t)h3_part_float;
    for (int i = 0; i < n; i++) {
        *arena<uint32_t>(0x200 + i * 0x14 + 4) = (uint32_t)(uintptr_t)arena<void>(0x400 + i * 0x20);
        *arena<uint32_t>(0x400 + i * 0x20 + 0xc) = (uint32_t)(uintptr_t)arena<void>(0x1000 + i * 0x800);
        uint8_t *const o = arena<uint8_t>(0x1000 + i * 0x800);
        *(uint32_t *)o = (uint32_t)(uintptr_t)arena<void>(0x3400);
        *(float *)(o + 0x10 + 0x4b0) = r.range(0, 9) ? r.real(-5, 5) : r.any_float();
        *(uint32_t *)(o + 0x10 + 0x400) = (uint32_t)(uintptr_t)arena<void>(0x3500);
        if (r.range(0, 1)) *(float *)(o + 0x10 + 0x408) = r.range(0, 9) ? r.real(-5, 5) : r.any_float();
        else *(int32_t *)(o + 0x10 + 0x408) = r.range(-50, 50);
    }
}
// calls a function taking a state in eax and answering in eax (the flex scanners' yy_try_NUL_trans)
static int32_t h3_call_eax(void *fn, int32_t s) {
    int32_t out;
    __asm__ volatile("calll *%2" : "=a"(out) : "a"(s), "r"(fn) : "ecx", "edx", "memory", "cc");
    return out;
}
// a flex text: 0-40 characters (random bytes, some NULs, mostly letters, digits and punctuation) at arena 0x2000
static void h3_flex_text(Rng &r, uintptr_t text, uintptr_t buf_p) {
    const int n = r.range(0, 40);
    uint8_t *const t = arena<uint8_t>(0x2000);
    static const char common[] = "abcxyz_019 \t\n#()[]{};,.+-*/=<>!&|\"'";
    for (int i = 0; i < n; i++) t[i] = r.range(0, 9) == 0 ? (uint8_t)r.next() : r.range(0, 30) == 0 ? 0 : (uint8_t)common[r.range(0, (int)sizeof common - 2)];
    at<uint32_t>(text) = (uint32_t)(uintptr_t)t;
    at<uint32_t>(buf_p) = (uint32_t)(uintptr_t)(t + n);
}
// kept interfaces: a holder at arena 0x100 (0x500 bytes) whose reference at `ref` is already looked up (its kept part, or
// null when allowed) or not yet: its handle (arena 0x700) on the object at 0x1000 (class 0x3000, its interfaces at +0x10
// for the ids 0-2), the id in `id`; with may_null, the lookup sometimes finds nothing (no object, the id past the count,
// no entry for it). The part's data (0x1010-0x1800) random; arena 0x2000-0x3000 random for what it points to.
static uint8_t *h3_part() { return arena<uint8_t>(0x1010); }
static void h3_kept(Rng &r, uint8_t *ref, uint32_t id, bool may_null) {
    *arena<uint32_t>(0x1000) = (uint32_t)(uintptr_t)arena<void>(0x3400);
    *arena<uint32_t>(0x3400 + 4) = (uint32_t)(uintptr_t)h3_member_class;
    *arena<uint32_t>(0x3000 + 0x14) = (uint32_t)(uintptr_t)arena<void>(0x3100);
    *arena<int32_t>(0x3000 + 0x18) = 3;
    for (int k = 0; k < 3; k++) *arena<uint32_t>(0x3100 + k * 4) = (uint32_t)(uintptr_t)arena<void>(0x3200);
    *arena<int32_t>(0x3200 + 0x10) = 0x10;
    at<int32_t>(id) = r.range(0, 2);
    *(uint32_t *)(ref + 4) = (uint32_t)(uintptr_t)arena<void>(0x700);
    *arena<uint32_t>(0x70c) = (uint32_t)(uintptr_t)arena<void>(0x1000);
    if (r.range(0, 2) == 0) {
        ref[0x18] = (uint8_t)r.range(1, 255);
        *(uint32_t *)(ref + 0x14) = may_null && r.range(0, 3) == 0 ? 0 : (uint32_t)(uintptr_t)h3_part();
        return;
    }
    ref[0x18] = 0;
    if (may_null) switch (r.range(0, 5)) {
            case 0: *arena<uint32_t>(0x70c) = 0; break;
            case 1: at<int32_t>(id) = r.range(0, 1) ? 3 : 100; break;
            case 2: *arena<uint32_t>(0x3100 + at<int32_t>(id) * 4) = 0; break;
        }
}
static void h3_holder_fill(Rng &r) {
    h3_fill(r, 0x100, 0x500);
    h3_fill(r, 0x1010, 0x7f0);
    h3_fill(r, 0x2000, 0x1000);
}
// a table at arena 0x800 of 0-5 references (stride bytes apart, each at +off) looked up or not, its count at `count`
static void h3_kept_table(Rng &r, uint32_t table, uint32_t count, int stride, int off, uint32_t id, bool may_null) {
    const int n = r.range(0, 9) ? r.range(0, 5) : r.range(-2, 0);
    *arena<uint32_t>(0x100 + table) = (uint32_t)(uintptr_t)arena<void>(0x800);
    *arena<int32_t>(0x100 + count) = n;
    for (int i = 0; i < n; i++) h3_kept(r, arena<uint8_t>(0x800 + i * stride + off), id, may_null);
}
// a list of 0-5 nodes at arena 0x900 (0x10 apart, then the end node) whose references (+8) are `item(i)`; the holder's
// +off points to its first node
static uint8_t *h3_kept_ref_at(int i) { return arena<uint8_t>(0xa00 + i * 0x20); }
static int h3_kept_list(Rng &r, uint8_t **head, uint8_t *(*item)(int)) {
    const int n = r.range(0, 5);
    *head = arena<uint8_t>(0x900);
    for (int i = 0; i <= n; i++) {
        uint8_t *const node = arena<uint8_t>(0x900 + i * 0x10);
        *(uint32_t *)node = i < n ? (uint32_t)(uintptr_t)arena<void>(0x900 + (i + 1) * 0x10) : 0;
        *(uint32_t *)(node + 8) = (uint32_t)(uintptr_t)item(i);
    }
    return n;
}
// a part of the part h3_part(): the part object's own table (at +0, 0x3600) answers slot 1 with the class at 0x3700, whose
// interfaces (ids 0-2) are at +0x20 of it (arena 0x1030); with may_null, sometimes none (the id past the count, or no entry)
static void *__thiscall h3_part_class(void *) { return arena<void>(0x3700); }
static uint8_t *h3_part2() { return arena<uint8_t>(0x1030); }
static void h3_part_of_part(Rng &r, uint32_t id, bool may_null) {
    *(uint32_t *)h3_part() = (uint32_t)(uintptr_t)arena<void>(0x3600);
    *arena<uint32_t>(0x3600 + 4) = (uint32_t)(uintptr_t)h3_part_class;
    *arena<uint32_t>(0x3700 + 0x14) = (uint32_t)(uintptr_t)arena<void>(0x3780);
    *arena<int32_t>(0x3700 + 0x18) = 3;
    for (int k = 0; k < 3; k++) *arena<uint32_t>(0x3780 + k * 4) = (uint32_t)(uintptr_t)arena<void>(0x37c0);
    *arena<int32_t>(0x37c0 + 0x10) = 0x20;
    at<int32_t>(id) = r.range(0, 2);
    if (may_null) switch (r.range(0, 3)) {
            case 0: at<int32_t>(id) = r.range(3, 50); break;
            case 1: *arena<uint32_t>(0x3780 + at<int32_t>(id) * 4) = 0; break;
        }
}
// a handle at `at_` straight on the object at 0x1000 (none sometimes, with may_null)
static void h3_handle(Rng &r, uint32_t at_, uint32_t id, bool may_null) {
    h3_kept(r, arena<uint8_t>(0xb00), id, false);   // (the class and the id)
    *arena<uint32_t>(at_) = (uint32_t)(uintptr_t)arena<void>(0x700);
    if (may_null && r.range(0, 4) == 0) *arena<uint32_t>(0x70c) = 0;
}
// listeners: their virtual slot 1 notes (part, value) at arena 0x40 onward, one pair each
static void __thiscall h3_listen(uint8_t *self, void *part, uint32_t value) {
    uint32_t *const log = arena<uint32_t>(0x40);
    const uint32_t n = log[0]++ % 3;
    log[1 + n * 3] = (uint32_t)(uintptr_t)self, log[2 + n * 3] = (uint32_t)(uintptr_t)part, log[3 + n * 3] = value;
}
// a part's virtual slot 1 making a matrix: into the room given, or (sometimes) answering with one of its own
static const uint32_t *__thiscall h3_make_matrix(uint8_t *self, uint32_t *room) {
    uint32_t *const own = arena<uint32_t>(0x2c00);
    uint32_t *const to = *(uint32_t *)(self + 8) & 1 ? own : room;
    for (int i = 0; i < 16; i++) to[i] = *(uint32_t *)(self + 0x10 + i * 4);
    return to;
}
#else
    // UpdateListMember::UpdateListMember: lists 0-5 (4 and 5 join nothing), first or last, the eight heads in rings of 0-2
    // other nodes
    Test updatelistmember_ctor{0x443ee0,
                               [=](Rng &r) {
                                   h3_fill(r, 0x100, 0x20);
                                   static const uintptr_t heads[8] = {0x10ec768, 0x10ec778, 0x10ec780, 0x10ec790, 0x10ec798, 0x10ec7a8, 0x10ec7b0, 0x10ec7c0};
                                   for (int k = 0; k < 8; k++) {
                                       h3_ring(0x400 + k * 0x40, r.range(0, 2));
                                       at<uint32_t>(heads[k]) = (uint32_t)(uintptr_t)arena<void>(0x400 + k * 0x40);
                                   }
                                   arena<uint32_t>(0x60)[0] = r.range(0, 5), arena<uint32_t>(0x60)[1] = r.range(0, 1) ? r.next() | 1 : r.next() & ~0xffu;
                               },
                               [](void *fn) {
                                   return Result{(uint32_t)(uintptr_t)((void *(__thiscall *)(void *, uint32_t, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0],
                                                                                                                            arena<uint32_t>(0x60)[1])};
                               }};
    quick(updatelistmember_ctor);
    // AttractionDetails::TabAvailable: tabs 0-13, attractions of kinds 0-5 (below 3 the flags aren't asked) and random flags
    // (the real 0x631C50); only al is used by the callers
    Test attractiondetails_tabavailable{0x631d30,
                                        [=](Rng &r) {
                                            h3_fill(r, 0x100, 0x400);
                                            *arena<uint32_t>(0x134) = (uint32_t)(uintptr_t)arena<void>(0x200);
                                            *arena<uint32_t>(0x2a8) = (uint32_t)(uintptr_t)arena<void>(0x300);
                                            *arena<uint8_t>(0x301) = (uint8_t)r.range(0, 5);
                                            arena<uint32_t>(0x60)[0] = r.range(0, 13);
                                        },
                                        [](void *fn) {
                                            return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0]) & 0xff};
                                        }};
    quick(attractiondetails_tabavailable);
    // Object0FA5B08::Object0FA5B08: owners whose list has 0-2 nodes, descriptions with a value of 0 or not and the flag byte
    // set or not, the global byte 0x13D3175 0 or not
    Test object_fa5b08_ctor{0xbfcb60,
                            [=](Rng &r) {
                                h3_fill(r, 0x100, 0x80);
                                h3_fill(r, 0x400, 0x500);
                                *arena<uint32_t>(0x400 + 0x46c) = (uint32_t)(uintptr_t)arena<void>(0x900);
                                *arena<uint32_t>(0x900 + 0x14) = (uint32_t)(uintptr_t)arena<void>(0xa00);
                                h3_ring(0xa00, r.range(0, 2));
                                h3_fill(r, 0xb00, 0x20);
                                *arena<uint32_t>(0xb10) = r.range(0, 2) ? r.next() : 0;
                                *arena<uint8_t>(0xb18) = r.range(0, 1) ? 0 : (uint8_t)r.range(1, 255);
                                at<uint8_t>(0x13d3175) = r.range(0, 1) ? 0 : (uint8_t)r.range(1, 255);
                                arena<uint32_t>(0x60)[0] = r.next();
                            },
                            [](void *fn) {
                                return Result{(uint32_t)(uintptr_t)((void *(__thiscall *)(void *, void *, uint32_t, void *))fn)(
                                    arena<void>(0x100), arena<void>(0x400), arena<uint32_t>(0x60)[0], arena<void>(0xb00))};
                            }};
    quick(object_fa5b08_ctor);
    // Units::Speed49CA10: unit settings 0-4, any floats
    Test units_speed_49ca10{0x49ca10,
                            [=](Rng &r) {
                                at<uint32_t>(0x10ee248) = r.range(0, 4);
                                arena<float>(0x60)[0] = r.any_float();
                            },
                            [](void *fn) {
                                Result x;
                                x.f = ((long double(__stdcall *)(float))fn)(arena<float>(0x60)[0]);
                                return x;
                            }};
    quick(units_speed_49ca10);
    // Units::Convert: kinds 0-7, unit settings 0-3, the global factor and the value any floats (the real 0x49CA10,
    // 0x49CA40 and 0x49CA80)
    Test units_convert{0x49cac0,
                       [=](Rng &r) {
                           at<uint32_t>(0x10ee248) = r.range(0, 3);
                           at<float>(0x12f4af4) = r.any_float();
                           arena<uint32_t>(0x60)[0] = r.range(0, 7);
                           arena<float>(0x60)[1] = r.any_float();
                       },
                       [](void *fn) {
                           Result x;
                           x.f = ((long double(__fastcall *)(uint32_t, uint32_t, float))fn)(arena<uint32_t>(0x60)[0], 0x5a5a5a5a, arena<float>(0x60)[1]);
                           return x;
                       }};
    quick(units_convert);
    // PixelShader11::RegisterName: random flag bytes (registers 0-15, swapped or not, ".a" or not), numbers 0-12, either
    // output missing; only al is used by the callers
    Test pixelshader11_registername{0xcb1e50,
                                    [=](Rng &r) {
                                        h3_fill(r, 0x200, 0x200);
                                        arena<uint32_t>(0x60)[0] = r.next() & ~0xffu | (uint8_t)(r.range(0, 2) ? r.range(0, 5) | (r.next() & 0x30) : r.next());
                                        arena<uint32_t>(0x60)[1] = r.range(0, 3) ? r.range(0, 12) : r.next();
                                        arena<uint32_t>(0x60)[2] = r.range(0, 3) ? (uint32_t)(uintptr_t)arena<void>(0x200) : 0;
                                        arena<uint32_t>(0x60)[3] = r.range(0, 2) ? (uint32_t)(uintptr_t)arena<void>(0x300) : 0;
                                    },
                                    [](void *fn) {
                                        uint32_t *a = arena<uint32_t>(0x60);
                                        return Result{((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t))fn)(a[0], a[1], a[2], a[3]) & 0xff};
                                    }};
    quick(pixelshader11_registername);
    // NumberField::Update: kinds 0-4, the value missing or there, inside, below and above the limits (floats of any bits),
    // Window::Mode6A7DF0 stood in for
    {
        Test x{0x6a8220,
               [=](Rng &r) {
                   h3_fill(r, 0x100, 0x110);
                   h3_fill(r, 0x300, 0x10);
                   arena<uint32_t>(0x40)[0] = 0;
                   const int kind = r.range(0, 4);
                   *arena<uint32_t>(0x1f0) = kind;
                   *arena<uint32_t>(0x1f4) = r.range(0, 5) ? (uint32_t)(uintptr_t)arena<void>(0x300) : 0;
                   if (kind == 1) {
                       const float lo = r.real(-100, 100), hi = lo + r.real(0, 100);
                       *arena<float>(0x1f8) = lo, *arena<float>(0x1fc) = hi;
                       *arena<float>(0x300) = r.range(0, 7) ? r.real(lo - 50, hi + 50) : r.range(0, 1) ? (r.range(0, 1) ? lo : hi) : r.any_float();
                   } else if (kind == 2) {
                       const int32_t lo = r.range(-1000, 1000), hi = lo + r.range(0, 1000);
                       *arena<int32_t>(0x1f8) = lo, *arena<int32_t>(0x1fc) = hi;
                       *arena<int32_t>(0x300) = r.range(lo - 500, hi + 500);
                   } else if (kind == 3) {
                       const int32_t lo = r.range(0, 200), hi = r.range(lo, 255);
                       *arena<uint8_t>(0x1f8) = (uint8_t)lo, *arena<uint8_t>(0x1f9) = (uint8_t)hi;
                       *arena<uint8_t>(0x300) = (uint8_t)r.range(0, 255);
                   }
               },
               [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(arena<void>(0x100))}; }};
        x.prepare = [](const rewrite::Entry *) { stubs_for_now({{0x6a7df0, (void *)h3_field_mode}}); };
        x.finish = [](const rewrite::Entry *) { unstub_many(); };
        quick(x);
    }
    // VertexData::SetElement: layouts of 0-6 elements (types 0-7, counts 0, 1, 2, 0x80-0x83), element numbers 0-7
    Test vertexdata_setelement{0xbe63b0,
                               [=](Rng &r) {
                                   h3_fill(r, 0x100, 0x200);
                                   h3_fill(r, 0x400, 0x40);
                                   h3_fill(r, 0x700, 0x100);
                                   *arena<uint32_t>(0x100) = (uint32_t)(uintptr_t)arena<void>(0x400);
                                   const int n = r.range(0, 6);
                                   *arena<uint32_t>(0x420) = n;
                                   for (int i = 0; i < n; i++) {
                                       static const uint8_t counts[] = {0, 0, 1, 2, 0x80, 0x81, 0x83};
                                       *arena<uint8_t>(0x400 + i * 2) = (uint8_t)r.range(0, 7);
                                       *arena<uint8_t>(0x401 + i * 2) = counts[r.range(0, 6)];
                                   }
                                   *arena<uint32_t>(0x604) = (uint32_t)(uintptr_t)arena<void>(0x700);
                                   arena<uint32_t>(0x60)[0] = r.range(0, 7);
                               },
                               [](void *fn) {
                                   ((void(__thiscall *)(void *, uint32_t, void *))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0], arena<void>(0x600));
                                   return Result{0};
                               }};
    quick(vertexdata_setelement);
    // Node::Unlink: a node in a ring of 1-3, its child list of 0-4 entries, each child in a ring of 1-2
    Test node_unlink{0xbd28a0,
                     [=](Rng &r) {
                         h3_fill(r, 0x100, 0x60);
                         h3_ring(0x200, r.range(1, 3));
                         // the node's link (+4) takes the head's place in its ring
                         uint32_t *const link = arena<uint32_t>(0x104), *const head = arena<uint32_t>(0x200);
                         link[0] = head[0], link[1] = head[1];
                         ((uint32_t *)(uintptr_t)head[0])[1] = (uint32_t)(uintptr_t)link;
                         *(uint32_t *)(uintptr_t)head[1] = (uint32_t)(uintptr_t)link;
                         const int n = r.range(0, 4);
                         *arena<uint32_t>(0x114) = (uint32_t)(uintptr_t)arena<void>(0x400);
                         for (int i = 0; i <= n; i++) {
                             uint32_t *const e = arena<uint32_t>(0x400 + i * 16);
                             e[0] = i < n ? (uint32_t)(uintptr_t)arena<void>(0x400 + (i + 1) * 16) : 0;
                             e[1] = r.next();
                             e[2] = (uint32_t)(uintptr_t)arena<void>(0x800 + i * 0x80);
                             h3_fill(r, 0x800 + i * 0x80, 0x20);
                             h3_ring(0x830 + i * 0x80, r.range(1, 2));
                             uint32_t *const cl = arena<uint32_t>(0x814 + i * 0x80), *const ch = arena<uint32_t>(0x830 + i * 0x80);
                             cl[0] = ch[0], cl[1] = ch[1];
                             ((uint32_t *)(uintptr_t)ch[0])[1] = (uint32_t)(uintptr_t)cl;
                             *(uint32_t *)(uintptr_t)ch[1] = (uint32_t)(uintptr_t)cl;
                         }
                     },
                     [](void *fn) {
                         ((void(__stdcall *)(void *))fn)(arena<void>(0x100));
                         return Result{0};
                     }};
    quick(node_unlink);
    // Parser::Allocate: random heaps, sizes 0-0x200, no alignment or 4, 8, 16, 0x20
    Test parser_allocate{0xca1eb0,
                         [=](Rng &r) {
                             h3_parser_heap(r);
                             arena<uint32_t>(0x60)[0] = r.range(0, 3) ? r.range(0, 0x80) : r.range(0, 0x200);
                             arena<uint32_t>(0x60)[1] = r.range(0, 1) ? 0 : 4u << r.range(0, 3);
                         },
                         [](void *fn) {
                             return Result{(uint32_t)(uintptr_t)((void *(__thiscall *)(void *, uint32_t, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0],
                                                                                                                      arena<uint32_t>(0x60)[1])};
                         }};
    t.push_back(parser_allocate);   // (writes game globals: .data compared)
    // Parser::Free: a block in use of a random heap, given by its +4 or (marked) by a place further in
    Test parser_free{0xca1f80,
                     [=](Rng &r) {
                         const int used = h3_parser_heap(r);
                         size_t b = 0x1000;
                         if (used) b = arena<uint32_t>(0x80)[r.range(0, used - 1)];
                         else {   // (none in use: the first block taken out of the list)
                             *arena<uint32_t>(0x12c) = *arena<uint32_t>(0x1004);
                         }
                         uint32_t p = (uint32_t)(uintptr_t)arena<uint8_t>(b + 4);
                         const uint32_t size = *arena<uint32_t>(b);
                         if (size >= 16 && r.range(0, 1)) {
                             p += 4 * r.range(1, (size - 8) / 4);
                             *(uint32_t *)(uintptr_t)(p - 4) = (uint32_t)(uintptr_t)arena<void>(b) | 1;
                         }
                         arena<uint32_t>(0x60)[0] = p;
                     },
                     [](void *fn) {
                         ((void(__thiscall *)(void *, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0]);
                         return Result{0};
                     }};
    t.push_back(parser_free);   // (writes game globals: .data compared)
    // WideString::FromInt: values of either sign up to 2^31 / 36, bases 2-36, digit limits 0-12
    Test widestring_fromint{0xbce310,
                            [=](Rng &r) {
                                h3_fill(r, 0x200, 0x100);
                                // (past 2^31 / base the game's power loop overflows and never ends, in the original too)
                                const int32_t v = r.range(0, 2) ? r.range(-1000, 1000) : r.range(-59000000, 59000000);
                                arena<int32_t>(0x60)[0] = v;
                                arena<uint32_t>(0x60)[1] = r.range(0, 3) ? 0 : r.range(1, 12);
                                arena<int32_t>(0x60)[2] = r.range(0, 2) ? 10 : r.range(2, 36);
                            },
                            [](void *fn) {
                                int32_t *a = arena<int32_t>(0x60);
                                return Result{(uint32_t)(uintptr_t)((void *(__fastcall *)(int32_t, uint32_t, void *, int32_t))fn)(a[0], a[1], arena<void>(0x200), a[2])};
                            }};
    quick(widestring_fromint);
    // Timers::CountDown: 0-10 timers, some just above or below the limit after the step, NaNs among them
    Test timers_countdown{0x90b410,
                          [=](Rng &r) {
                              h3_fill(r, 0x100, 0x10);
                              h3_fill(r, 0x400, 0x100);
                              *arena<float>(0x100) = r.real(0, 3);
                              *arena<uint32_t>(0x104) = (uint32_t)(uintptr_t)arena<void>(0x400);
                              const int n = r.range(0, 10);
                              *arena<int32_t>(0x10c) = n;
                              for (int i = 0; i < n; i++) *arena<float>(0x410 + i * 20) = r.range(0, 9) ? r.real(-1, 5) : r.any_float();
                              arena<float>(0x60)[0] = r.range(0, 4) ? r.real(0, 1) : r.any_float();
                          },
                          [](void *fn) {
                              ((void(__thiscall *)(void *, float))fn)(arena<void>(0x100), arena<float>(0x60)[0]);
                              return Result{0};
                          }};
    quick(timers_countdown);
    // Arrays::Compact: 0-20 entries, about a third of them empty, references to any entry
    Test arrays_compact{0x85aad0,
                        [=](Rng &r) {
                            for (int k = 0; k < 6; k++) {
                                *arena<uint32_t>(0x100 + k * 4) = (uint32_t)(uintptr_t)arena<void>(0x400 + k * 0x100);
                                h3_fill(r, 0x400 + k * 0x100, 0x100);
                            }
                            const int n = r.range(0, 20);
                            *arena<int32_t>(0x118) = n;
                            for (int i = 0; i < n; i++) {
                                if (r.range(0, 2) == 0) *arena<uint32_t>(0x400 + i * 4) = 0;
                                *arena<uint32_t>(0x900 + i * 4) = r.range(0, n - 1);
                            }
                        },
                        [](void *fn) {
                            ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                            return Result{0};
                        }};
    t.push_back(arrays_compact);   // (writes game globals: .data compared)
    // GuestGroup::AverageOfMembers4B0 / Slot20 / Slot21 / MostOfMembers: groups of 0-5 members, their values any floats
    // (or small numbers for slot 17)
    {
        static const uintptr_t averages[3] = {0x7749e0, 0x774a80, 0x774b20};
        for (uintptr_t a : averages) {
            Test x{a, [=](Rng &r) { h3_group(r); },
                   [](void *fn) {
                       Result v;
                       v.f = ((long double(__thiscall *)(void *))fn)(arena<void>(0x100));
                       return v;
                   }};
            quick(x);
        }
        Test most{0x774940, [=](Rng &r) { h3_group(r); }, [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(arena<void>(0x100))}; }};
        quick(most);
    }
    // Park::CountBelow: rings of 0-12 entries (some null, some marked), empty or not, limits about the values (NaNs among
    // both), with and without skipping the marked ones
    Test park_count_below{0x79c1a0,
                          [=](Rng &r) {
                              h3_fill(r, 0x400, 0x40);
                              at<uint32_t>(0x1306bc8) = (uint32_t)(uintptr_t)arena<void>(0x400);
                              at<uint32_t>(0x1306bcc) = r.next();
                              at<uint32_t>(0x1306bd8) = r.range(0, 5) ? r.next() : at<uint32_t>(0x1306bcc);
                              const int from = r.range(0, 4), to = r.range(0, 1) ? r.range(from, 15) : r.range(0, 15);
                              at<int32_t>(0x1306be0) = from, at<int32_t>(0x1306be4) = to;
                              for (int i = 0; i < 16; i++) {
                                  uint8_t *const o = arena<uint8_t>(0x1000 + i * 0x100);
                                  *arena<uint32_t>(0x400 + i * 4) = r.range(0, 5) ? (uint32_t)(uintptr_t)o : 0;
                                  *(float *)(o + 0xb0) = r.range(0, 9) ? r.real(0, 10) : r.any_float();
                                  o[0xb4] = (uint8_t)r.next();
                              }
                              arena<uint32_t>(0x60)[0] = r.next() & ~0xffu | (r.range(0, 1) ? 0 : (uint8_t)r.range(1, 255));
                              arena<float>(0x60)[1] = r.range(0, 9) ? r.real(0, 10) : r.any_float();
                          },
                          [](void *fn) {
                              return Result{(uint32_t)((int32_t(__fastcall *)(uint32_t, uint32_t, float))fn)(arena<uint32_t>(0x60)[0], 0x5a5a5a5a, arena<float>(0x60)[1])};
                          }};
    quick(park_count_below);
    // ShaderPreprocessorLexer::PreviousState / ScannerLexer::PreviousState: texts of 0-40 characters from start states 1-9
    // (and at the start of a line or not)
    Test shader_lexer_previous_state{0xcbbbc0,
                                     [=](Rng &r) {
                                         h3_flex_text(r, 0x13f6ffc, 0x13f7018);
                                         at<uint32_t>(0x13f7014) = (uint32_t)(uintptr_t)arena<void>(0x100);
                                         *arena<int32_t>(0x11c) = r.range(0, 1);
                                         at<int32_t>(0x13f701c) = 1 + 2 * r.range(0, 4);
                                     },
                                     [](void *fn) { return Result{(uint32_t)((int32_t(__cdecl *)())fn)()}; }};
    t.push_back(shader_lexer_previous_state);   // (writes game globals: .data compared)
    Test scanner_lexer_previous_state{0xc095a0,
                                      [=](Rng &r) {
                                          h3_flex_text(r, 0x13e32e4, 0x13e32fc);
                                          at<int32_t>(0x13e3300) = 1 + r.range(0, 9);
                                      },
                                      [](void *fn) { return Result{(uint32_t)((int32_t(__cdecl *)())fn)()}; }};
    t.push_back(scanner_lexer_previous_state);   // (writes game globals: .data compared)
    // ShaderPreprocessorLexer::TryNulTransition / ScannerLexer::TryNulTransition: every kind of state below the template
    // states (the state given in eax)
    Test shader_lexer_try_nul{0xcbbca0,
                              [=](Rng &r) {
                                  at<uint32_t>(0x13f7000) = (uint32_t)(uintptr_t)arena<void>(0x2000 + r.range(0, 8) * 4);
                                  arena<int32_t>(0x60)[0] = r.range(1, 0xfb);
                              },
                              [](void *fn) { return Result{(uint32_t)h3_call_eax(fn, arena<int32_t>(0x60)[0])}; }};
    t.push_back(shader_lexer_try_nul);   // (writes game globals: .data compared)
    Test scanner_lexer_try_nul{0xc09670,
                               [=](Rng &r) {
                                   at<uint32_t>(0x13e32d8) = (uint32_t)(uintptr_t)arena<void>(0x2000 + r.range(0, 8) * 4);
                                   arena<int32_t>(0x60)[0] = r.range(1, 0x5f7);
                               },
                               [](void *fn) { return Result{(uint32_t)h3_call_eax(fn, arena<int32_t>(0x60)[0])}; }};
    t.push_back(scanner_lexer_try_nul);   // (writes game globals: .data compared)
    // The kept interfaces: each with its reference looked up or not (and finding nothing where the game allows it),
    // the values around it random
    {
        auto holder = [](uint32_t ref, uint32_t id, bool may_null, void (*more)(Rng &)) {
            return [=](Rng &r) {
                h3_holder_fill(r);
                h3_kept(r, arena<uint8_t>(0x100 + ref), id, may_null);
                if (more) more(r);
            };
        };
        auto self_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(arena<void>(0x100))}; };
        auto out_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, void *))fn)(arena<void>(0x100), arena<void>(0x60))}; };
        Test labels_shared{0x46d850,
                           [=](Rng &r) {
                               h3_holder_fill(r);
                               at<uint32_t>(0x12f0028) = (uint32_t)(uintptr_t)arena<void>(0x100);
                               h3_kept(r, arena<uint8_t>(0x144), 0x1342768, true);
                           },
                           [](void *fn) { return Result{((uint32_t(__cdecl *)())fn)()}; }};
        quick(labels_shared);
        Test stall_item_value{0x4df150, holder(0x40, 0x12f4b54, true, [](Rng &r) { *arena<int32_t>(0x100 + 0x25c) = r.range(-1, 2); }), self_call};
        quick(stall_item_value);
        Test attraction_entry_value{0x5317c0,
                                    holder(0x204, 0x12f5338, false,
                                           [](Rng &r) {
                                               *(uint32_t *)(h3_part() + 0x40) = (uint32_t)(uintptr_t)arena<void>(0x2000);
                                               arena<uint32_t>(0x60)[0] = r.range(0, 7);
                                           }),
                                    [](void *fn) {
                                        Result v;
                                        v.f = ((long double(__thiscall *)(void *, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0]);
                                        return v;
                                    }};
        quick(attraction_entry_value);
        Test attraction_is_kind12{0x5612c0,
                                  holder(0x44, 0x12f5544, false,
                                         [](Rng &r) {
                                             *arena<int32_t>(0x100 + 0x60) = r.range(0x2e, 0x32);
                                             *(int32_t *)(h3_part() + 0x38c) = r.range(0, 1) ? 12 : r.range(10, 14);
                                         }),
                                  self_call};
        quick(attraction_is_kind12);
        Test holder_offset_5644e0{0x5644e0, holder(0xd8, 0x12f5638, false, nullptr), self_call};
        quick(holder_offset_5644e0);
        Test holder_value_5a5280{0x5a5280, holder(0x360, 0x12f54e0, false, nullptr), out_call};
        quick(holder_value_5a5280);
        Test track_piece_matrix{0x5c0720, holder(0x94, 0x130b5c8, false, nullptr), out_call};
        quick(track_piece_matrix);
        Test attraction_person_slot{0x5ebeb0,
                                    holder(0x100, 0x12f5608, false,
                                           [](Rng &r) {
                                               h3_part()[0x190] = r.range(0, 1) ? 0 : (uint8_t)r.range(1, 255);
                                               *arena<int32_t>(0x100 + 0x11c) = r.range(0, 3) ? r.range(-3, 4) : (int32_t)r.next();
                                           }),
                                    self_call};
        quick(attraction_person_slot);
        Test holder_shared{0x66bbb0, holder(0x164, 0x12f4b34, false, [](Rng &) { *(uint32_t *)(h3_part() + 0xb8) = (uint32_t)(uintptr_t)arena<void>(0x2800); }),
                           out_call};
        quick(holder_shared);
        Test scenery_behaviour_entry{0x81f4d0,
                                     [=](Rng &r) {
                                         h3_holder_fill(r);
                                         *arena<uint32_t>(0x100 + 0x48) = (uint32_t)(uintptr_t)arena<void>(0x800);
                                         const int i = r.range(0, 3);
                                         *arena<int32_t>(0x100 + 0x88) = i;
                                         h3_fill(r, 0x800, 0x80);
                                         h3_kept(r, arena<uint8_t>(0x800 + i * 0x1c), 0x130b540, true);
                                     },
                                     self_call};
        quick(scenery_behaviour_entry);
        Test holder_offset_ab1650{0xab1650, holder(0x198, 0x13ce028, false, nullptr), self_call};
        quick(holder_offset_ab1650);
        auto q54 = [](Rng &r) {
            *(uint32_t *)(h3_part() + 0x54) = (uint32_t)(uintptr_t)arena<void>(0x2800);
            *arena<uint32_t>(0x100 + 0xa4) = r.range(0, 4) ? r.range(0, 4) : r.next();
        };
        Test interface44c_get{0xb36e30, holder(0x40, 0x13ce94c, false, q54), self_call};
        quick(interface44c_get);
        Test interface44c_by_kind{0xb44cd0, holder(0x40, 0x13ce94c, false, q54), self_call};
        quick(interface44c_by_kind);
        Test wild_animal_interface60{0xb448b0, holder(0x5c, 0x13d0168, true, nullptr), self_call};
        quick(wild_animal_interface60);
        Test animal_check{0xb58950, holder(0x118, 0x13ce864, true, [](Rng &r) { arena<uint8_t>(0x100)[0x134] = r.range(0, 1) ? 0 : (uint8_t)r.range(1, 255); }),
                          self_call};
        quick(animal_check);
        Test holder_has_both{0xbad4d0, holder(0x1b0, 0x13d05fc, true, [](Rng &r) { *arena<int32_t>(0x100 + 0x1d8) = r.range(0, 1) ? 0 : (int32_t)r.next(); }),
                             self_call};
        quick(holder_has_both);
    }
    // More kept interfaces, by entries of tables and slots
    {
        auto with_ref = [](Rng &r, uint32_t at_, uint32_t id, bool may_null) { h3_kept(r, arena<uint8_t>(at_), id, may_null); };
        Test ride_slot{0x5f19c0,
                       [=](Rng &r) {
                           h3_holder_fill(r);
                           *arena<uint32_t>(0x100 + 0x40) = (uint32_t)(uintptr_t)arena<void>(0x800);
                           const int32_t slot = r.range(-2, 3);
                           arena<int32_t>(0x60)[0] = slot;
                           with_ref(r, slot == -2 ? 0x148 : slot == -1 ? 0x164 : 0x800 + slot * 0x1c, 0x12f565c, true);
                           const float v = r.range(0, 9) ? r.real(0, 10) : r.any_float();
                           *(float *)(h3_part() + 0x128) = v;
                           arena<float>(0x60)[1] = r.range(0, 4) ? r.real(0, 10) : r.range(0, 1) ? v : r.any_float();
                       },
                       [](void *fn) {
                           return Result{((uint32_t(__thiscall *)(void *, int32_t, float))fn)(arena<void>(0x100), arena<int32_t>(0x60)[0], arena<float>(0x60)[1])};
                       }};
        quick(ride_slot);
        Test scenery_check{0x81faf0,
                           [=](Rng &r) {
                               h3_holder_fill(r);
                               const int32_t from = r.range(0, 9) ? r.range(-5, 5) : (r.range(0, 1) ? INT32_MAX : INT32_MIN), to = r.range(0, 3);
                               arena<int32_t>(0x60)[0] = from, arena<int32_t>(0x60)[1] = to;
                               with_ref(r, 0x16c + to * 0x1c, 0x130b540, true);
                           },
                           [](void *fn) {
                               return Result{(uint8_t)((bool(__thiscall *)(void *, int32_t, int32_t))fn)(arena<void>(0x100), arena<int32_t>(0x60)[0], arena<int32_t>(0x60)[1])};
                           }};
        quick(scenery_check);
        Test indexed_entry{0xa9f090,
                           [=](Rng &r) {
                               h3_holder_fill(r);
                               const int32_t first = r.range(-3, 3), last = first + r.range(-1, 4), n = r.range(first - 2, last + 2);
                               *arena<int32_t>(0x11c) = first, *arena<int32_t>(0x120) = last, arena<int32_t>(0x60)[0] = n;
                               *arena<uint32_t>(0x124) = (uint32_t)(uintptr_t)arena<void>(0x800);
                               if (n >= first && n <= last) with_ref(r, 0x800 + (n - first) * 0x1c, 0x13ce3d8, true);
                           },
                           [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, int32_t))fn)(arena<void>(0x100), arena<int32_t>(0x60)[0])}; }};
        quick(indexed_entry);
        Test animal_entry{0xae1090,
                          [=](Rng &r) {
                              h3_holder_fill(r);
                              *arena<uint32_t>(0x100) = (uint32_t)(uintptr_t)arena<void>(0x800);
                              const int32_t n = r.range(0, 3);
                              arena<int32_t>(0x60)[0] = n;
                              with_ref(r, 0x800 + n * 0x1c, 0x13ce570, true);
                          },
                          [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, int32_t))fn)(arena<void>(0x100), arena<int32_t>(0x60)[0])}; }};
        quick(animal_entry);
        auto self_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(arena<void>(0x100))}; };
        Test wild_value{0xb44ef0, [=](Rng &r) { h3_holder_fill(r); with_ref(r, 0x140, 0x13ce94c, false); }, self_call};
        quick(wild_value);
        Test track_first{0xbad550,
                         [=](Rng &r) {
                             h3_holder_fill(r);
                             *arena<int32_t>(0x100 + 0x1d8) = r.range(-1, 4);
                             *arena<uint32_t>(0x100 + 0x1d4) = (uint32_t)(uintptr_t)arena<void>(0x800);
                             with_ref(r, 0x800, 0x130bbec, true);
                         },
                         self_call};
        quick(track_first);
        Test piece_time{0x5c17f0,
                        [=](Rng &r) {
                            h3_holder_fill(r);
                            with_ref(r, 0x194, 0x130b5c8, false);
                            // the chain: part +0x84 -> 0x2000, its +0xF4 -> 0x2100 (the list), first -> 0x2200, its +8 -> 0x2300
                            *(uint32_t *)(h3_part() + 0x84) = r.range(0, 5) ? (uint32_t)(uintptr_t)arena<void>(0x2000) : 0;
                            *arena<uint32_t>(0x20f4) = r.range(0, 5) ? (uint32_t)(uintptr_t)arena<void>(0x2100) : 0;
                            *arena<uint32_t>(0x2100) = (uint32_t)(uintptr_t)arena<void>(0x2200);
                            *arena<uint32_t>(0x2200) = r.range(0, 5) ? r.next() | 1 : 0;
                            *arena<uint32_t>(0x2208) = (uint32_t)(uintptr_t)arena<void>(0x2300);
                            *arena<int32_t>(0x100 + 0x220) = r.range(-2, 3);
                        },
                        [](void *fn) {
                            Result v;
                            v.f = ((long double(__thiscall *)(void *))fn)(arena<void>(0x100));
                            return v;
                        }};
        quick(piece_time);
    }
    // Kept interfaces of tables of references, and their checks
    {
        auto self_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(arena<void>(0x100))}; };
        Test scenery_part{0x81fb70,
                          [=](Rng &r) {
                              h3_holder_fill(r);
                              const int32_t n = r.range(0, 3);
                              arena<int32_t>(0x60)[0] = n;
                              h3_kept(r, arena<uint8_t>(0x16c + n * 0x1c), 0x130b540, true);
                              *(int32_t *)(h3_part() + 0x100) = r.range(0, 2);
                          },
                          [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, int32_t))fn)(arena<void>(0x100), arena<int32_t>(0x60)[0])}; }};
        quick(scenery_part);
        Test animal_set{0xadf440,
                        [=](Rng &r) {
                            h3_holder_fill(r);
                            h3_kept(r, arena<uint8_t>(0x1c0), 0x13ce508, false);
                            const float limit = r.range(0, 9) ? r.real(0, 10) : r.any_float();
                            *(float *)(h3_part() + 0x44) = limit;
                            arena<float>(0x60)[0] = r.range(0, 4) ? r.real(-3, 12) : r.range(0, 1) ? limit : r.range(0, 1) ? -0.0f : r.any_float();
                        },
                        [](void *fn) {
                            ((void(__thiscall *)(void *, float))fn)(arena<void>(0x100), arena<float>(0x60)[0]);
                            return Result{};
                        }};
        quick(animal_set);
        Test count_parts{0xa893b0, [=](Rng &r) { h3_holder_fill(r); h3_kept_table(r, 0xcc, 0xd0, 0x1c, 0, 0x13cde74, true); }, self_call};
        quick(count_parts);
        Test count_positive{0xaa08e0,
                            [=](Rng &r) {
                                h3_holder_fill(r);
                                h3_fill(r, 0x800, 0x100);
                                for (int i = 0; i < 5; i++) *arena<int32_t>(0x800 + i * 0x2c) = r.range(-2, 2);
                                h3_kept_table(r, 0x30, 0x34, 0x2c, 0x10, 0x13cdf10, true);
                            },
                            self_call};
        quick(count_positive);
        Test sum_54{0xae17b0, [=](Rng &r) { h3_holder_fill(r); h3_kept_table(r, 0x40, 0x4c, 0x1c, 0, 0x13ce570, false); },
                    [](void *fn) {
                        Result v;
                        v.f = ((long double(__thiscall *)(void *))fn)(arena<void>(0x100));
                        return v;
                    }};
        quick(sum_54);
        auto animal_refs = [=](Rng &r) {
            h3_holder_fill(r);
            h3_kept_table(r, 0x60, 0x64, 0x1c, 0, 0x13ce704, true);
            if (r.range(0, 1)) *(int32_t *)(h3_part() + 0x94) = *(int32_t *)(h3_part() + 0x90);
        };
        Test all_full{0xb89570, animal_refs, [](void *fn) { return Result{(uint8_t)((bool(__thiscall *)(void *))fn)(arena<void>(0x100))}; }};
        quick(all_full);
        Test sum_94{0xb89610, animal_refs, self_call};
        quick(sum_94);
        Test sum_90{0xb896b0, animal_refs, self_call};
        quick(sum_90);
    }
    // Lists of kept references
    {
        auto refs = [](Rng &r, uint32_t off, uint32_t id, bool may_null) {
            h3_holder_fill(r);
            h3_fill(r, 0x900, 0x200);
            const int n = h3_kept_list(r, arena<uint8_t *>(0x100 + off), h3_kept_ref_at);
            for (int i = 0; i < n; i++) h3_kept(r, h3_kept_ref_at(i), id, may_null);
        };
        auto self_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(arena<void>(0x100))}; };
        Test mark_matching{0x54c380,
                           [=](Rng &r) {
                               refs(r, 0x48, 0x12f5264, true);
                               if (r.range(0, 1)) arena<uint32_t>(0x60)[1] = *(uint32_t *)(h3_part() + 0x48);
                               else arena<uint32_t>(0x60)[1] = r.next();
                           },
                           [](void *fn) {
                               ((void(__thiscall *)(void *, void *))fn)(arena<void>(0x100), arena<void>(0x60));
                               return Result{};
                           }};
        quick(mark_matching);
        Test look_up_all{0x54de70,
                         [=](Rng &r) {
                             refs(r, 0x40, 0x12f5294, true);
                         },
                         [](void *fn) {
                             ((void(__thiscall *)(void *, void *, uint32_t))fn)(nullptr, arena<void>(0x140), 0x12345678);
                             return Result{};
                         }};
        quick(look_up_all);
        Test node_of{0x591c20,
                     [=](Rng &r) {
                         refs(r, 0x208, 0x134288c, true);
                         arena<uint32_t>(0x60)[0] = r.range(0, 2) ? (uint32_t)(uintptr_t)h3_part() : r.range(0, 1) ? 0 : r.next();
                     },
                     [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0])}; }};
        quick(node_of);
        Test count_kind5{0x5924d0,
                         [=](Rng &r) {
                             refs(r, 0x220, 0x13427cc, false);
                             *(int32_t *)(h3_part() + 0x54) = r.range(4, 6);
                         },
                         self_call};
        quick(count_kind5);
        Test reference_of{0x8b2170,
                          [=](Rng &r) {
                              h3_holder_fill(r);
                              h3_fill(r, 0x900, 0x200);
                              const int n = h3_kept_list(r, arena<uint8_t *>(0x164), [](int i) { return i == 1 ? (uint8_t *)nullptr : h3_kept_ref_at(i); });
                              for (int i = 0; i < n; i++)
                                  if (i != 1) h3_kept(r, h3_kept_ref_at(i), 0x130654c, true);
                              uint8_t *const o = r.range(0, 2) ? h3_part() : arena<uint8_t>(0x2800);
                              o[0x544] = r.range(0, 3) ? (uint8_t)r.range(1, 255) : 0;
                              arena<uint32_t>(0x60)[0] = (uint32_t)(uintptr_t)o;
                          },
                          [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0])}; }};
        quick(reference_of);
        Test clear_marks{0x92be40, [=](Rng &r) { refs(r, 0x6c, 0x133a158, false); },
                         [](void *fn) {
                             ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                             return Result{};
                         }};
        quick(clear_marks);
        Test shared_any{0x98ae10,
                        [=](Rng &r) {
                            h3_holder_fill(r);
                            h3_fill(r, 0x900, 0x200);
                            const int n = h3_kept_list(r, &at<uint8_t *>(0x10f0ce8), [](int i) { return arena<uint8_t>(0x2000 + i * 0x100); });
                            for (int i = 0; i < n; i++) {
                                arena<uint8_t>(0x2000 + i * 0x100)[0xfc] = r.range(0, 2) ? (uint8_t)r.range(1, 255) : 0;
                                h3_kept(r, arena<uint8_t>(0x2000 + i * 0x100 + 0x98), 0x13ce5ec, true);
                            }
                            arena<uint32_t>(0x60)[0] = r.next() & ~0xffu | (r.range(0, 1) ? 0 : (uint8_t)r.range(1, 255));
                        },
                        [](void *fn) { return Result{(uint8_t)((bool(__fastcall *)(uint32_t))fn)(arena<uint32_t>(0x60)[0])}; }};
        t.push_back(shared_any);   // (reads a game global: .data compared)
        Test place_a{0xac5ca0, [=](Rng &r) { h3_holder_fill(r); h3_kept(r, arena<uint8_t>(0x104), 0x13ce3bc, false); }, self_call};
        quick(place_a);
        Test place_b{0xac5d10, [=](Rng &r) { h3_holder_fill(r); h3_kept(r, arena<uint8_t>(0x104), 0x13ce3bc, false); }, self_call};
        quick(place_b);
    }
    // Parts of parts
    {
        auto self_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(arena<void>(0x100))}; };
        auto arg_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0])}; };
        Test part_of_part{0x552850,
                          [=](Rng &r) {
                              h3_holder_fill(r);
                              h3_handle(r, 0x144, 0x12f51b4, true);
                              h3_part_of_part(r, 0x12f5544, true);
                          },
                          self_call};
        quick(part_of_part);
        Test lacks_part{0x8752e0,
                        [=](Rng &r) {
                            h3_holder_fill(r);
                            h3_handle(r, 0x100 + 0xbc, 0x130bbec, true);
                            h3_part_of_part(r, 0x12f561c, true);
                        },
                        [](void *fn) { return Result{(uint8_t)((bool(__thiscall *)(void *, uint32_t, void *))fn)(nullptr, 0x5a5a5a5a, arena<void>(0x100))}; }};
        quick(lacks_part);
        Test mark_part{0xb1ed30,
                       [=](Rng &r) {
                           h3_holder_fill(r);
                           h3_kept(r, arena<uint8_t>(0x214), 0x13cee84, true);
                           h3_part_of_part(r, 0x13ce810, true);
                       },
                       [](void *fn) {
                           ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                           return Result{};
                       }};
        quick(mark_part);
        Test slot_part{0xb44ff0,
                       [=](Rng &r) {
                           h3_holder_fill(r);
                           *arena<int32_t>(0x178) = r.range(-2, 3);
                           *arena<uint32_t>(0x17c) = (uint32_t)(uintptr_t)arena<void>(0x800);
                           h3_kept(r, arena<uint8_t>(0x800), 0x13d0058, true);
                           h3_part_of_part(r, 0x13d0138, true);
                       },
                       self_call};
        quick(slot_part);
        auto flag90 = [=](Rng &r) {
            h3_holder_fill(r);
            h3_kept(r, arena<uint8_t>(0x15c), 0x13d0168, true);
            h3_part()[0x90] = r.range(0, 1) ? 0 : (uint8_t)r.range(1, 255);
            arena<uint32_t>(0x60)[0] = r.next();
        };
        Test flag90_get{0xb451c0, flag90, self_call};
        quick(flag90_get);
        Test flag90_set{0xb45270, flag90, [](void *fn) {
                            ((void(__thiscall *)(void *, uint32_t))fn)(arena<void>(0x100), arena<uint32_t>(0x60)[0]);
                            return Result{};
                        }};
        quick(flag90_set);
        Test part_by_time{0x561180,
                          [=](Rng &r) {
                              h3_holder_fill(r);
                              h3_kept(r, arena<uint8_t>(0x180), 0x12f5608, true);
                              h3_kept(r, arena<uint8_t>(0x19c), 0x12f5608, true);
                              if (r.range(0, 1)) *arena<uint32_t>(0x1b0) = (uint32_t)(uintptr_t)arena<void>(0x2a00), arena<uint8_t>(0x1b4)[0] = 1;   // (another part)
                              const float nan = __builtin_nanf("");
                              *arena<float>(0x170) = r.range(0, 4) ? r.real(-3, 3) : r.range(0, 2) == 0 ? (r.range(0, 1) ? 0.0f : -0.0f) : r.range(0, 1) ? nan : r.any_float();
                          },
                          self_call};
        quick(part_by_time);
        Test same{0x8152a0,
                  [=](Rng &r) {
                      h3_holder_fill(r);
                      h3_kept(r, arena<uint8_t>(0x100), 0x130b540, true);
                      h3_kept(r, arena<uint8_t>(0x200), 0x130b540, true);
                      if (r.range(0, 1)) *arena<uint32_t>(0x21c) = *arena<uint32_t>(0x11c);
                      arena<uint32_t>(0x60)[0] = (uint32_t)(uintptr_t)arena<void>(0x200);
                  },
                  arg_call};
        quick(same);
        Test part_matrix{0xb12d40,
                         [=](Rng &r) {
                             h3_holder_fill(r);
                             h3_handle(r, 0x184, 0x13ce74c, true);
                             *(uint32_t *)h3_part() = (uint32_t)(uintptr_t)arena<void>(0x3600);
                             *arena<uint32_t>(0x3600 + 4) = (uint32_t)(uintptr_t)h3_make_matrix;
                             arena<uint32_t>(0x60)[0] = (uint32_t)(uintptr_t)arena<void>(0x2e00);
                         },
                         [](void *fn) { return Result{(uint8_t)((bool(__thiscall *)(void *, void *))fn)(arena<void>(0x100), arena<void>(0x2e00))}; }};
        quick(part_matrix);
        Test tenth{0x9c1a20, [=](Rng &r) { h3_holder_fill(r); h3_kept(r, arena<uint8_t>(0x210), 0x1341524, true); }, self_call};
        quick(tenth);
        Test kind_value{0x4df670,
                        [=](Rng &r) {
                            h3_holder_fill(r);
                            h3_kept(r, arena<uint8_t>(0x134), 0x12f4b54, true);
                            *arena<int32_t>(0x350) = r.range(-1, 2);
                            *(int32_t *)(h3_part() + 0x380) = r.range(-1, 1);
                            *(int32_t *)(h3_part() + 0x388) = r.range(-1, 1);
                            at<uint32_t>(0x12f8a2c) = r.next(), at<uint32_t>(0x12faaa8) = r.next();
                            at<uint32_t>(0x13056f0) = r.next(), at<uint32_t>(0x12fa2c8) = r.next();
                        },
                        self_call};
        t.push_back(kind_value);   // (reads game globals: .data compared)
        Test tell{0x783da0,
                  [=](Rng &r) {
                      h3_holder_fill(r);
                      h3_kept(r, arena<uint8_t>(0x204), 0x1309020, true);
                      *arena<uint32_t>(0x40) = 0;
                      *arena<uint32_t>(0x3800 + 4) = (uint32_t)(uintptr_t)h3_listen;
                      for (int i = 0; i < 7; i++) {
                          *arena<uint32_t>(0x1e8 + i * 4) = r.range(0, 2) ? (uint32_t)(uintptr_t)arena<void>(0x3840 + i * 8) : 0;
                          *arena<uint32_t>(0x3840 + i * 8) = (uint32_t)(uintptr_t)arena<void>(0x3800);
                      }
                      arena<uint32_t>(0x60)[0] = r.next();
                  },
                  arg_call};
        quick(tell);
    }
    // Birds taking points, animals' averages, checks and sums, graph colours
    {
        auto self_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(arena<void>(0x100))}; };
        auto point = [](uint32_t ref) {
            return [=](Rng &r) {
                h3_holder_fill(r);
                h3_kept(r, arena<uint8_t>(0x100 + ref), 0x1342680, true);
                if (r.range(0, 3) == 0) *(uint32_t *)(h3_part() + 0xb0 + r.range(0, 1) * 4) = 0x7fa00000 | (r.next() & 0x1fffff);   // a signalling NaN
            };
        };
        Test point_a{0xa11570, point(0x120), self_call};
        quick(point_a);
        Test point_b{0xa11680, point(0x13c), self_call};
        quick(point_b);
        auto animal_refs = [=](Rng &r) {
            h3_holder_fill(r);
            h3_kept_table(r, 0xcc, 0xd0, 0x1c, 0, 0x13cde74, true);
            *(int32_t *)(h3_part() + 0x70) = r.range(1, 3);
            if (r.range(0, 1)) *(int32_t *)(h3_part() + 0x80) = r.range(-100, 100), *(int32_t *)(h3_part() + 0x84) = r.range(-100, 100);
        };
        Test average_80{0xa896b0, animal_refs, self_call};
        quick(average_80);
        Test average_84{0xa897d0, animal_refs, self_call};
        quick(average_84);
        Test any_kind2{0xa8a150, animal_refs, [](void *fn) { return Result{(uint8_t)((bool(__thiscall *)(void *))fn)(arena<void>(0x100))}; }};
        quick(any_kind2);
        Test colour{0xacafe0, [=](Rng &r) { h3_holder_fill(r); h3_kept(r, arena<uint8_t>(0x1e8), 0x13ce468, true); },
                    [](void *fn) {
                        ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                        return Result{};
                    }};
        quick(colour);
        Test sum_bc{0xaf11a0, [=](Rng &r) { h3_holder_fill(r); h3_kept_table(r, 0x4c, 0x50, 0x1c, 0, 0x13ce600, true); },
                    [](void *fn) {
                        Result v;
                        v.f = ((long double(__thiscall *)(void *))fn)(arena<void>(0x100));
                        return v;
                    }};
        quick(sum_bc);
    }
    // Birds following, wild animals' slots, an animal's track point, finding a marked track piece
    {
        auto self_call = [](void *fn) { return Result{((uint32_t(__thiscall *)(void *))fn)(arena<void>(0x100))}; };
        auto follow = [](uint32_t ref) {
            return [=](Rng &r) {
                h3_holder_fill(r);
                h3_kept(r, arena<uint8_t>(0x100 + ref), 0x134269c, true);
                if (r.range(0, 3) == 0) *(uint32_t *)(h3_part() + 0xb0 + r.range(0, 1) * 4) = 0x7fa00000 | (r.next() & 0x1fffff);
            };
        };
        Test follow_a{0xa14d90, follow(0x110), self_call};
        quick(follow_a);
        Test follow_b{0xa14ef0, follow(0x12c), self_call};
        quick(follow_b);
        auto slots = [](uint32_t id2) {
            return [=](Rng &r) {
                h3_holder_fill(r);
                const int last = r.range(-2, 3);
                *arena<int32_t>(0x178) = last;
                *arena<uint32_t>(0x17c) = (uint32_t)(uintptr_t)arena<void>(0x800);
                for (int i = 0; i <= last; i++) h3_kept(r, arena<uint8_t>(0x800 + i * 0x1c), 0x13d0058, true);
                h3_kept(r, arena<uint8_t>(0x184), 0x13d0058, true);
                h3_part_of_part(r, id2, true);
            };
        };
        Test slot_a{0xb45080, slots(0x13d00c0), self_call};
        quick(slot_a);
        Test slot_b{0xb45520, slots(0x13ce834), [](void *fn) { return Result{(uint8_t)((bool(__thiscall *)(void *))fn)(arena<void>(0x100))}; }};
        quick(slot_b);
        Test track_point{0xa7c6a0,
                         [=](Rng &r) {
                             h3_holder_fill(r);
                             for (int k = 0xf0; k < 0x130; k += 4) *(float *)(h3_part() + k) = r.range(0, 9) ? r.real(-50, 50) : r.any_float();
                             h3_kept(r, h3_part() + 0x94, 0x130b5c8, true);
                             // (the first part already looked up: the game reads it without checking)
                             *arena<uint32_t>(0x16c + 0x14) = (uint32_t)(uintptr_t)h3_part(), arena<uint8_t>(0x16c)[0x18] = 1;
                         },
                         [](void *fn) {
                             return Result{(uint8_t)((bool(__thiscall *)(void *, void *, uint32_t))fn)(arena<void>(0x100), arena<void>(0x60), 0x5a5a5a5a)};
                         }};
        quick(track_point);
        Test find_marked{0x5d6410,
                         [=](Rng &r) {
                             h3_holder_fill(r);
                             // pieces 0-3 at 0x2000 (0x300 apart) in a ring or a chain each way; a reference not looked up
                             // yet finds nothing
                             *arena<uint32_t>(0x70c) = 0;
                             const bool ring = r.range(0, 1);
                             for (int i = 0; i < 4; i++) {
                                 uint8_t *const piece = arena<uint8_t>(0x2000 + i * 0x300);
                                 const int next = i + 1 < 4 ? i + 1 : ring ? 0 : -1, prev = i > 0 ? i - 1 : ring ? 3 : -1;
                                 const int links[2] = {next, prev};
                                 for (int d = 0; d < 2; d++) {
                                     uint8_t *const ref = piece + (d ? 0x174 : 0x158);
                                     *(uint32_t *)(ref + 4) = (uint32_t)(uintptr_t)arena<void>(0x700);
                                     ref[0x18] = r.range(0, 5) ? 1 : 0;
                                     *(uint32_t *)(ref + 0x14) = links[d] < 0 ? 0 : (uint32_t)(uintptr_t)arena<void>(0x2000 + links[d] * 0x300);
                                 }
                                 piece[0x234] = r.range(0, 3) ? 0 : (uint8_t)r.range(1, 255);
                             }
                             arena<uint32_t>(0x60)[0] = r.range(0, 9) ? (uint32_t)(uintptr_t)arena<void>(0x2000 + r.range(0, 3) * 0x300) : 0;
                             arena<uint32_t>(0x60)[1] = r.next() & ~0xffu | (r.range(0, 1) ? 0 : (uint8_t)r.range(1, 255));
                         },
                         [](void *fn) {
                             return Result{((uint32_t(__thiscall *)(void *, uint32_t, uint32_t))fn)(nullptr, arena<uint32_t>(0x60)[0], arena<uint32_t>(0x60)[1])};
                         }};
        quick(find_marked);
    }
#endif
