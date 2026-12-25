// People made of five parts (forever/src/rewrite/repeats_zzza.cpp).
#if EQUIV_PART == 1
enum : U { MADE_GROUND = 0x11000, MADE_SQUARES = 0x11200, MADE_FAMILIES = 0x11300, MADE_LIST = 0x11400, MADE_POINTS = 0x11600, MADE_TIME = 0x11700, MADE_HANDLES = 0x11800, MADE_PATHS = 0x12000 };
template <U AT, U GLOBAL, U THING> static U __thiscall made_manager(void *room, U a, U b, U c) {   // (kept in memory of its own, not in what it is given)
    h6_note<AT>((U)(uintptr_t)room, a, b, c);
    if (GLOBAL) rpv_global(GLOBAL) = ic_p(THING);
    return ic_p(THING);
}
template <U AT> static U __thiscall made_person(U *self, U a, U b, U c) {   // its references each in a list, as they are made
    h6_note<AT>((U)(uintptr_t)self, a, b, c);
    for (U i = 0; i < 0x530 / 4; i++) self[i] = dev_next();
    self[0x104 / 4] = h6_v(rpx_float());
    self[0x198 / 4] = ic_p(MADE_POINTS);
    for (U k = 0; k < 5; k++) {
        U *const ref = self + (0x124 + k * 0x14) / 4, *const head = arena<U>(MADE_HANDLES + 0x100 + k * 0x10);
        ref[0] = *arena<U>(0x1c0), ref[2] = ref[3] = (U)(uintptr_t)head, head[0] = head[1] = (U)(uintptr_t)(ref + 2);
    }
    return (U)(uintptr_t)self;
}
static U __fastcall made_handle(U object) { return dev_note(0x805700, object), ic_p(MADE_HANDLES + dev_next() % 3 * 0x40); }
static void __fastcall made_told(U *ref) { h6_note<0x70016e8>((U)(uintptr_t)ref, ref[1]); }
static U __thiscall made_family(U all, U which) { return h6_note<0x7578c0>(all, which), dev_next() % 4 ? ic_p(MADE_LIST) : 0; }
static U __thiscall made_look(U all, U part) { return h6_note<0x7bbde0>(all, part), dev_next() % 6 ? dev_next() | 1 : 0; }
static uint8_t __fastcall made_looks(uint8_t kind, uint8_t none, U *looks) {
    dev_note(0x7c2ff0, kind), dev_note(0x7c2ff0, none);
    for (U k = 0; k < 5; k++) looks[k] = dev_next();
    return (uint8_t)(dev_next() % 6);
}
static U __thiscall made_start(U path, U *to) {
    h6_note<0x726930>(path);
    if (dev_next() % 2) to = arena<U>(0x1a0);
    for (int i = 0; i < 3; i++) to[i] = h6_v(rpx_float());
    return (U)(uintptr_t)to;
}
static void __thiscall made_named(U self, H9cText **name) { dev_note(0x7cd6e0, self), h9c_note(0x7cd6e0, (H9cText *)name), --((H9cText *)name)->holders; }
static U __cdecl made_time() { return dev_note(0x444090, 1), ic_p(MADE_TIME); }
static U __fastcall made_all(U room) { return dev_note(0x7be2f0, room), rpv_global(0x13070cc) = dev_next() | 1; }
static void people_scene(Rng &r) {
    au_fresh(r, 0x18000), *arena<U>(0x2c) = 0x14000;
    const auto maybe = [&](U at, U thing) { rpv_global(at) = r.range(0, 3) ? ic_p(thing) : 0; };
    maybe(0x1311650, MADE_GROUND), maybe(0x130625c, MADE_PATHS), maybe(0x1106c54, MADE_TIME);
    rpv_global(0x13070cc) = r.range(0, 3) ? r.next() | 1 : 0;
    *arena<U>(MADE_GROUND + 0x54) = ic_p(MADE_SQUARES), rpv_global(0x1306530) = ic_p(MADE_FAMILIES);
    *arena<U>(MADE_FAMILIES) = (U)r.range(1, 9), rpv_global(0x1306504) = r.next() & 0xffff, rpv_global(0x1306508) = r.next(), rpv_global(0x1306af8) = r.next();
    *arena<U>(MADE_LIST + 0xc) = (U)r.range(0, 6), *arena<U>(MADE_LIST + 0x10) = ic_p(MADE_LIST + 0x40);
    for (U k = 0; k < 3; k++) {
        const U it = MADE_HANDLES + k * 0x40, head = it + 0x80 * 0 + 0x24;
        *arena<U>(it + 0x20) = ic_p(head), *arena<U>(head) = *arena<U>(head + 4) = ic_p(head);
    }
    *arena<U>(0x1c0) = ic_p(0x1c4), *arena<U>(0x1c4) = (U)(uintptr_t)&made_told;
    *arena<U>(0x60) = (U)r.range(-2, 9);
}
#define MADE_STUBS {0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened}, {0xbd0490, (void *)h9c_none}, {0x403bb0, (void *)h9d_joined}, \
    {0x8d63a0, (void *)&made_manager<0x8d63a0, 0x1311650, MADE_GROUND>}, {0x7232c0, (void *)&made_manager<0x7232c0, 0, MADE_PATHS>}, AU(800860, AuAny, AuW), AU(8d41b0, AuAny, AuW, AuW, AuW), \
    AU(71ef40, AuMaybe<0x12100>, AuW, AuW, AuW, AuB, AuB, AuW), {0x7557d0, (void *)&made_person<0x7557d0>}, {0x7977f0, (void *)&made_person<0x7977f0>}, AU(8055c0, AuAny, AuW, AuW), {0x805700, (void *)&made_handle}, \
    {0x7578c0, (void *)&made_family}, {0x7be2f0, (void *)&made_all}, {0x7bbde0, (void *)&made_look}, {0x7c2ff0, (void *)&made_looks}, {0x444090, (void *)&made_time}, {0xddcdb5, (void *)rf_print}, \
    {0x7cd6e0, (void *)&made_named}, {0x726930, (void *)&made_start}, AU(7e5110, AuAny, AuW, AuW), {0x475180, (void *)&pane_chance}, AUC(4751e0, AuAny)
#else
    au_tests({
        {0x755bf0, people_scene, [](void *fn) { return ((U(__fastcall *)(U))fn)(*arena<U>(0x60)); }, {MADE_STUBS}, {0x1311650, 0x130625c, 0x1106c54, 0x13070cc, 0x1306530, 0x1306504, 0x1306508}, 6000},
        {0x797d70, people_scene, [](void *fn) { return ((U(__cdecl *)())fn)(); }, {MADE_STUBS}, {0x1311650, 0x130625c, 0x1106c54, 0x1306af8}, 6000},
    });
#endif
