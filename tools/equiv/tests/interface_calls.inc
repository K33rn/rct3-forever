// Small functions that reach another object's part through its interface table (forever/src/rewrite/interface_calls.cpp). The
// holder is at arena 0x400, random but for what each test says: where its handles and kept references are, and the few fields
// that decide what it does. Handles at 0x1800 lead to six objects at 0x4000 (0x800 apart) whose part is 0x10-0x40 into them;
// parts and what they point to are full of noise, with tables of stand-ins that note who was called with what.
#if EQUIV_PART == 1
static const U IC_SELF = 0x400, IC_ITEMS = 0x1200, IC_HANDLES = 0x1800, IC_CLASSES = 0x1900, IC_TABLES = 0x1a80, IC_OBJECTS = 0x4000;
struct IcHolder { char how; U at, count, stride, in; };   // 'h' a handle in a field, 'k' a kept reference; 'H', 'K' an array of them
static IcHolder ic_handle(U at) { return {'h', at, 0, 0, 0}; }
static IcHolder ic_kept(U at) { return {'k', at, 0, 0, 0}; }
static IcHolder ic_handles(U items, U count, U stride, U in) { return {'H', items, count, stride, in}; }
static IcHolder ic_keeps(U items, U count, U stride, U in) { return {'K', items, count, stride, in}; }
struct IcSlot { U table, slot; void *stand_in; };         // a table at part + `table` (or, around 0x10000, that far from the holder)
struct IcCase {
    U at, id;
    bool none;                                            // may there be no such part?
    int args;
    std::vector<IcHolder> holders;
    std::vector<std::pair<U, void *>> stubs;
    std::vector<IcSlot> slots;
    std::function<void(Rng &)> more;                      // the fields that matter, after everything else
    char gives;                                           // what it returns: 'v' nothing, 'b' a byte, 'w' a word
};
static void *__thiscall ic_class(void *self) {            // (each object its own class, kept 4 into it)
    dev_note(0x1c1, h6_at(self));
    return *(void **)((uint8_t *)self + 4);
}
static U &ic_self(U at) { return *arena<U>(IC_SELF + at); }
static U ic_p(U at) { return (U)(uintptr_t)arena<void>(at); }
static U ic_part_at(int k) { return IC_OBJECTS + k * 0x800 + 0x10 + k * 8; }
static U &ic_part(int k, U at) { return *arena<U>(ic_part_at(k) + at); }
template <class... T> static U ic_one_of(Rng &r, T... t) { const U all[] = {(U)t...}; return all[r.range(0, (int)sizeof...(t) - 1)]; }
// a handle on one of the objects, its part there or (when allowed) missing in one of the ways there are
static void ic_hold(Rng &r, U at, bool none) {
    int k = r.range(0, 5);
    *arena<U>(at) = ic_p(IC_HANDLES + k * 0x10);
    if (none && r.range(0, 2) == 0) *arena<U>(at) = ic_p(IC_HANDLES + (6 + r.range(0, 3)) * 0x10);   // (four handles with nothing to find)
}
static void ic_keep(Rng &r, U at, bool none) {
    ic_hold(r, at, none);
    uint8_t *const p = arena<uint8_t>(at);
    p[0x14] = r.range(0, 2) ? 0 : (uint8_t)r.range(1, 255);
    if (p[0x14]) *(U *)(p + 0x10) = none && r.range(0, 3) == 0 ? 0 : ic_p(ic_part_at(r.range(0, 5)));
}
static void ic_set_up(Rng &r, const IcCase &c) {
    h6_fresh(r);
    *arena<U>(0x2c) = 0x8000;
    for (U i = 0x4000; i < 0x7c00; i += 4) *arena<U>(i) = r.next();
    const int which = r.range(0, 2);
    *(int32_t *)(uintptr_t)c.id = which;
    // the classes: 0-5 with the part; 6 none by that id, 7 fewer ids than that; 8 has no class; 9 has no object
    for (int k = 0; k < 10; k++) {
        const U object = k < 6 ? IC_OBJECTS + k * 0x800 : 0x7000 + (k - 6) * 0x20, cls = IC_CLASSES + k * 0x20;
        *arena<U>(IC_HANDLES + k * 0x10 + 0xc) = k == 9 ? 0 : ic_p(object);
        *arena<U>(object) = ic_p(IC_TABLES), *arena<U>(object + 4) = k == 8 ? 0 : ic_p(cls);
        *arena<U>(cls + 0x14) = ic_p(0x1b00 + k * 0x10), *arena<int32_t>(cls + 0x18) = k == 7 ? which : 3;
        for (int i = 0; i < 3; i++) *arena<U>(0x1b00 + k * 0x10 + i * 4) = k == 6 && i == which ? 0 : ic_p(0x1c00 + k * 0x20);
        *arena<U>(0x1c00 + k * 0x20 + 0x10) = k < 6 ? 0x10 + k * 8 : 0x10;
    }
    *arena<void *>(IC_TABLES + 4) = (void *)ic_class;
    U items = IC_ITEMS;
    for (const IcHolder &h : c.holders) {
        const bool kept = h.how == 'k' || h.how == 'K';
        if (h.how == 'h' || h.how == 'k') {
            kept ? ic_keep(r, IC_SELF + h.at, c.none) : ic_hold(r, IC_SELF + h.at, c.none);
            continue;
        }
        const int n = r.range(0, 4);
        ic_self(h.at) = ic_p(items), ic_self(h.count) = (U)n;
        for (int i = 0; i < 5; i++) kept ? ic_keep(r, items + i * h.stride + h.in, c.none) : ic_hold(r, items + i * h.stride + h.in, c.none);
        items += 5 * h.stride + 0x20;
    }
    U table = 0x1e00;
    std::vector<std::pair<U, U>> tables;
    for (const IcSlot &s : c.slots) {
        U t = 0;
        for (auto &o : tables) if (o.first == s.table) t = o.second;
        if (!t) tables.push_back({s.table, t = table}), table += 0x20;
        *arena<void *>(0x7400 + (t - 0x1e00) * 8 + s.slot) = s.stand_in;   // (tables 0x100 apart but for the deepest slots)
        if (s.table >= 0xf000) *arena<U>(IC_SELF + s.table - 0x10000) = ic_p(0x7400 + (t - 0x1e00) * 8);
        else for (int k = 0; k < 6; k++) ic_part(k, s.table) = ic_p(0x7400 + (t - 0x1e00) * 8);
    }
    if (c.more) c.more(r);
}
static Result ic_call(const IcCase &c, void *fn) {
    void *const self = arena<void>(IC_SELF);
    const U *const a = arena<U>(0x60);
    U got = c.args == 0   ? ((U(__thiscall *)(void *))fn)(self)
            : c.args == 1 ? ((U(__thiscall *)(void *, U))fn)(self, a[0])
            : c.args == 2 ? ((U(__thiscall *)(void *, U, U))fn)(self, a[0], a[1])
            : c.args == 3 ? ((U(__thiscall *)(void *, U, U, U))fn)(self, a[0], a[1], a[2])
                          : ((U(__thiscall *)(void *, U, U, U, U))fn)(self, a[0], a[1], a[2], a[3]);
    return Result{c.gives == 'v' ? 0 : c.gives == 'b' ? got & 0xff : got};
}
template <U AT, class... A> static U __thiscall ic_next(void *self, A... a) {   // the next of a chain: at most a few, then none
    h6_note<AT>((U)(uintptr_t)self, a...);
    return dev_next() % 3 ? ic_p(ic_part_at((int)(dev_next() % 6))) : 0;
}
template <U AT, class... A> static U __thiscall ic_a_part(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, a...); return ic_p(ic_part_at((int)(dev_next() % 6))); }
template <U AT> static U __cdecl ic_single() { dev_note(AT, 1); return ic_p(0x1f80); }
template <U AT> static int32_t __cdecl ic_number() { dev_note(AT, 1); return (int32_t)(dev_next() % 1000); }
template <U AT, U N, class... A> static U __thiscall ic_small(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, a...); return dev_next() % N; }
static U __thiscall ic_member_taken(void *self, U a) {   // the group's members given up; at last its holder has no object
    h6_note<0x773710>((U)(uintptr_t)self, a);
    if (dev_next() % 3 == 0) *(U *)(uintptr_t)(ic_self(0x4c) + 0xc) = 0;
    return dev_next() % 4 ? ic_p(0x1f80) : 0;
}
static U __thiscall ic_maybe_unusable(void *self, U a) { h6_note<0xaba650>((U)(uintptr_t)self, a); return (U)-(int32_t)(dev_next() % 4); }
static U __thiscall ic_track(void *self) {   // the holder itself, or none
    h6_note<0x5d4f10>((U)(uintptr_t)self);
    return arena<U>(0x60)[0] % 4 ? ic_p(IC_SELF) : 0;
}
static uint8_t *__fastcall ic_flag_found(void *self, void *, U a) {
    h6_note<0xaa3240>((U)(uintptr_t)self, a);
    *arena<uint8_t>(0x1f00) = dev_next() % 3 != 0;
    return arena<uint8_t>(0x1f00);
}
static void *ic_flag_at = (void *)ic_flag_found;
__attribute__((naked)) static void ic_flag() {   // (it leaves edx alone, which its caller counts on)
    __asm__ volatile("pushl %%edx\n\tpushl 8(%%esp)\n\tcall *%0\n\tpopl %%edx\n\tret $4" : : "m"(ic_flag_at));
}
static void ic_list(Rng &r, U at, bool may_be_none) {   // a list of 0-3 nodes at 0x1100 and its end, their items at IC_ITEMS (0x40 apart)
    const int n = r.range(may_be_none ? 0 : 1, 3);
    for (int i = 0; i <= n; i++) *arena<U>(0x1100 + i * 0x10) = i < n ? ic_p(0x1100 + (i + 1) * 0x10) : 0, *arena<U>(0x1108 + i * 0x10) = ic_p(IC_ITEMS + i * 0x40);
    *arena<U>(at) = ic_p(0x1100);
}
#define IC_T(at, ...) {0x##at, (void *)&h6tv<0x##at, ##__VA_ARGS__>}
#define IC_V(table, slot, ...) {table, slot, (void *)&h6tv<0x5000000u + (table) * 0x100 + (slot), ##__VA_ARGS__>}
#else
    {
        const U SELF = 0x10000, FLAGGED = 0x13ce3bc, MEMBER = 0x130654c;
        auto other = [](Rng &r, U at) {   // an object of its own in the field `at`, with a table of stand-ins taking one thing (slots 0-3)
            ic_self(at) = ic_p(0x1f80), *arena<U>(0x1f80) = ic_p(0x1fa0);
            for (int k = 0; k < 4; k++) *arena<void *>(0x1fa0 + k * 4) = (void *)&h6tv<0x6000001, U>;
        };
        auto member_states = [](Rng &r) {
            for (int k = 0; k < 6; k++) {
                ic_part(k, 0x190) = ic_one_of(r, 0, 0xd, 0xd, 0xd, 0x10, 0x10, 0x15), ic_part(k, 0x194) = ic_one_of(r, 2, 4, 4, 4, 6, 6);
                ic_part(k, 0x2ac) = 1u << r.range(0, 5), ic_part(k, 0x404) = r.range(0, 4) ? 0x100 : r.next(), ic_part(k, 0x45c) = (U)r.range(-6, 2);
            }
            arena<U>(0x60)[0] = r.range(0, 3) ? 1u << r.range(0, 5) : (U)r.range(0, 3);
        };
        const std::vector<IcHolder> members = {ic_handles(0x60, 0x48, 0x14, 4)}, seen_members = {ic_handles(0x20, 8, 0x14, 4)};
        const std::vector<IcHolder> flagged = {ic_kept(8)}, places = {ic_handle(0x60), ic_handle(0x74), ic_handle(0x88), ic_handle(0x9c), ic_handle(0xb0), ic_handle(0xc4), ic_handle(0xd8)};
        auto place_kinds = [](Rng &r) {
            for (int k = 0; k < 6; k++) {
                const U kind = 0x1f00 + k * 0x20;
                ic_part(k, 0xa0) = ic_p(kind - 0x20), *arena<U>(kind - 0x20 + 0x28) = (U)r.range(0, 7), *arena<U>(kind - 0x20 + 0x30) = r.next();
            }
            arena<U>(0x60)[0] = (U)r.range(1, 7), arena<U>(0x60)[1] = (U)r.range(0, 7);
        };
        auto index = [](Rng &r) { arena<U>(0x60)[0] = (U)r.range(0, 4); };
        auto shared_list = [](Rng &r, U in, bool kept, bool none) { for (int i = 0; i < 4; i++) kept ? ic_keep(r, IC_ITEMS + i * 0x40 + in, none) : ic_hold(r, IC_ITEMS + i * 0x40 + in, none); };
        static const std::vector<IcCase> cases = {
            {0xac5ee0, FLAGGED, true, 0, flagged, {IC_T(aba650, U)}, {}, {}, 'w'},
            {0xac5f40, FLAGGED, true, 0, flagged, {{0xaba650, (void *)ic_maybe_unusable}}, {}, {}, 'w'},
            {0xac5c40, FLAGGED, true, 1, flagged, {IC_T(aba730, U, U)}, {}, {}, 'w'},
            {0xac64e0, FLAGGED, true, 1, flagged, {IC_T(abb850, U, U)}, {}, {}, 'w'},
            {0xac6470, FLAGGED, true, 1, flagged, {IC_T(abb6f0, U, U, U)}, {}, {}, 'w'},
            {0xac6400, FLAGGED, true, 0, flagged, {IC_T(ab0780, U, U)}, {}, {}, 'w'},
            {0xac5bd0, FLAGGED, true, 0, flagged, {IC_T(aadf90, U)}, {}, {}, 'w'},
            {0xac62c0, FLAGGED, true, 1, flagged, {IC_T(aae920, U, U)}, {}, {}, 'w'},
            {0xac6250, FLAGGED, true, 1, flagged, {IC_T(ab23c0, U, U, U)}, {}, {}, 'w'},
            {0xb87720, 0x13d0218, true, 0, {ic_kept(0x84)}, {{0xb92840, (void *)&h6t<0xb92840>}}, {}, {}, 'w'},
            {0xb88200, 0x13d0188, false, 0, {ic_kept(0xe4)}, {}, {IC_V(0, 0x20)}, {}, 'w'},
            {0xb7bfa0, 0x13cee84, true, 0, {ic_kept(0x7c)}, {}, {IC_V(0, 0x24)}, {}, 'b'},
            {0xb1bb50, 0x13ce7e0, true, 0, {ic_kept(0x80)}, {IC_T(b7a5a0)}, {}, {}, 'w'},
            {0xb247e0, 0x13d0074, true, 1, {ic_kept(0xcc)}, {IC_T(b7c5f0, U)}, {}, {}, 'v'},
            {0x815230, 0x130b540, true, 2, {ic_kept(4)}, {IC_T(821020, U, U, U, U)}, {}, {}, 'w'},
            {0x8151c0, 0x130b540, true, 3, {ic_kept(4)}, {IC_T(8211f0, U, U, U, U, U)}, {}, {}, 'w'},
            {0x5f0590, 0x12f565c, true, 0, {ic_kept(0x44)}, {IC_T(5eb160, U)}, {}, {}, 'w'},
            {0x5f0600, 0x12f565c, true, 0, {ic_kept(0x44)}, {IC_T(4d1840), IC_T(7cadd0), IC_T(5f02b0, U)}, {}, {}, 'w'},
            {0x4ce0e0, 0x12f5544, true, 0, {ic_kept(0x3c)}, {{0x4cdf90, (void *)&ic_small<0x4cdf90, 2>}, IC_T(5a7300, U)}, {}, {}, 'w'},
            {0xacb570, 0x13ce468, false, 1, {ic_kept(0xec)}, {IC_T(acb0e0)}, {}, {}, 'w'},
            {0xb53b20, 0x13cea98, true, 1, {ic_kept(0x44)}, {IC_T(b53850, U, U)}, {}, [](Rng &r) { for (int k = 0; k < 6; k++) ic_part(k, 0xc8) = (U)r.range(0, 1) * r.next(); }, 'v'},
            {0x5ae3e0, 0x12f54e0, true, 1, {ic_kept(0x364)}, {IC_T(59e020, U), IC_T(5a52f0)}, {}, {}, 'w'},
            {0x5a4830, 0x12f54e0, false, 1, {ic_kept(0x324)}, {IC_T(534e60, U)}, {IC_V(0x40, 0x80, U)}, {}, 'w'},
            {0x5a6b50, 0x12f54e0, true, 0, {ic_kept(0x364)}, {IC_T(59c580, U)}, {}, [](Rng &r) { *arena<uint8_t>(IC_SELF + 0x860) = (uint8_t)r.range(0, 2); }, 'v'},
            {0xae96a0, 0x13ce628, true, 0, {}, {IC_T(af67e0, U)}, {}, [](Rng &r) { ic_self(0x108) = ic_p(IC_ITEMS), ic_self(0x128) = (U)r.range(0, 2) * r.next(); ic_keep(r, IC_ITEMS + 0xc0, true); }, 'v'},
            {0x5cc740, 0x12f537c, true, 1, {ic_kept(0x200)}, {IC_T(5cc680, U)}, {}, [](Rng &r) { arena<U>(0x60)[0] = r.range(0, 3) ? ic_p(ic_part_at(r.range(0, 5))) : 0; ic_self(0x210) = ic_p(ic_part_at(r.range(0, 1))); }, 'v'},
            {0x5d9720, 0x12f5608, true, 0, {ic_kept(0x178)}, {{0x5d4f10, (void *)ic_track}}, {}, {}, 'b'},
            {0xb8c070, 0x13d0188, true, 1, {ic_kept(0xe4)}, {{0xb89270, (void *)&ic_next<0xb89270, U>}}, {}, [](Rng &r) { for (int k = 0; k < 6; k++) ic_part(k, 0x94) = (U)r.range(-1, 2); }, 'b'},
            {0x5121d0, 0x12f537c, true, 0, {ic_kept(0x16c)}, {IC_T(560f80), IC_T(5aa650, U)}, {}, [](Rng &r) { ic_self(0x908) = (U)r.range(-3, -1); }, 'w'},
            {0xa9a900, 0x1310f90, true, 0, {ic_kept(0x12c)}, {{0x477870, (void *)&ic_single<0x477870>}, IC_T(ac2c50), {0xaadee0, (void *)&h6fv<0xaadee0>}}, {}, {}, 'w'},
            {0x563b30, 0x12f537c, true, 1, {ic_kept(0x240)}, {}, {IC_V(SELF, 0x34, U)}, [](Rng &r) { ic_self(0x250) = ic_p(ic_part_at(0)), arena<U>(0x60)[0] = ic_p(ic_part_at(r.range(0, 1))); if (r.range(0, 3)) arena<uint8_t>(IC_SELF + 0x254)[0] = 1; ic_self(0x60) = (U)r.range(9, 11); }, 'b'},
            {0x563da0, 0x12f537c, true, 1, {ic_kept(0x240)}, {}, {IC_V(SELF, 0x34, U)}, [](Rng &r) { ic_self(0x250) = ic_p(ic_part_at(0)), arena<U>(0x60)[0] = ic_p(ic_part_at(r.range(0, 1))); if (r.range(0, 3)) arena<uint8_t>(IC_SELF + 0x254)[0] = 1; ic_self(0x60) = (U)r.range(0x36, 0x38); }, 'b'},
            {0x59bf20, 0x12f5638, true, 1, {ic_kept(0x30)}, {{0x5d49d0, (void *)&ic_next<0x5d49d0>}}, {IC_V(0x40, 0x80, U)}, {}, 'v'},
            {0x59b9d0, 0x12f5638, true, 2, {ic_kept(0x70)}, {{0x5d4970, (void *)&ic_next<0x5d4970>}, IC_T(5d9bd0, U, U)}, {}, {}, 'v'},
            {0xab5d30, 0x13ce028, true, 0, {}, {{0xab0ad0, (void *)&ic_next<0xab0ad0>}, IC_T(aa8ac0)}, {}, [](Rng &r) {   // (each leads to a later one, or none)
                 for (int k = 0; k < 6; k++) { const U ref = ic_part_at(k) + 0x154; ic_hold(r, ref, true); *arena<uint8_t>(ref + 0x14) = (uint8_t)(k == 5 || r.range(0, 1)); *arena<U>(ref + 0x10) = k == 5 ? 0 : ic_p(ic_part_at(k + 1));
                     if (*arena<U>(ref) < ic_p(IC_HANDLES + 6 * 0x10)) *arena<U>(ref) = ic_p(IC_HANDLES + (k == 5 ? 9 : k + 1) * 0x10); } }, 'v'},
            {0x5a7dc0, 0x12f54e0, true, 1, {ic_kept(0x364)}, {IC_T(59b950, U)}, {}, {}, 'w'},
            {0x5a4f80, 0x12f54e0, true, 2, {ic_kept(0x364)}, {IC_T(59bd50, U, U)}, {}, {}, 'w'},
            {0x5aa7a0, 0x12f5300, true, 1, {ic_keeps(0x3d0, 0x3d4, 0x28, 0x10)}, {}, {}, index, 'w'},
            {0xb9c990, 0x13d05fc, true, 1, {ic_keeps(0x74, 0x78, 0xb8, 8)}, {}, {}, index, 'w'},
            {0xaa0250, 0x13cdf10, true, 1, {ic_keeps(0x30, 0x34, 0x2c, 0x14)}, {}, {}, [](Rng &r) { arena<U>(0x60)[0] = (U)r.range(-1, 4); }, 'w'},
            {0xb9f470, 0x13d0634, true, 1, {ic_keeps(0x74, 0x78, 0xb8, 0x60)}, {}, {}, [](Rng &r) { arena<U>(0x60)[0] = (U)r.range(0, 4); for (int i = 0; i < 5; i++) *arena<uint8_t>(IC_ITEMS + i * 0xb8) = (uint8_t)r.range(0, 2); }, 'w'},
            {0x518390, 0x12f5300, true, 1, {}, {{0x518300, (void *)&ic_next<0x518300, U>}}, {}, [](Rng &r) { for (int k = 0; k < 6; k++) ic_keep(r, ic_part_at(k) + 0x10, true); }, 'w'},
            {0x81f040, 0x130b540, true, 0, {ic_keeps(0x48, 0x6c, 0x1c, 4)}, {{0x4751e0, (void *)&ic_number<0x4751e0>}}, {}, [](Rng &r) { ic_self(0x6c) = (U)r.range(1, 5); }, 'w'},
            {0xb44e80, 0x13d0058, true, 0, {ic_keeps(0x7c, 0x78, 0x1c, 4)}, {}, {}, {}, 'w'},
            {0xbad5c0, 0x130bbec, true, 0, {ic_keeps(0x1d4, 0x1d8, 0x1c, 4)}, {}, {}, {}, 'w'},
            {0xb45bb0, 0x13d0058, true, 0, {ic_keeps(0x7c, 0x78, 0x1c, 4)}, {{0xb44da0, (void *)&ic_next<0xb44da0>}, IC_T(b7aad0, U)}, {}, {}, 'v'},
            {0xaf3ad0, 0x13ce600, true, 2, {ic_keeps(0x4c, 0x50, 0x1c, 4)}, {IC_T(af3530, U), IC_T(af3640, U, U)}, {}, index, 'w'},
            {0x929ab0, 0x133a158, true, 0, {}, {IC_T(9238e0)}, {}, [=](Rng &r) { ic_list(r, IC_SELF + 0x6c, true), shared_list(r, 4, true, true); }, 'v'},
            {0x92b960, 0x133a158, true, 1, {}, {IC_T(919be0, U)}, {}, [=](Rng &r) { ic_list(r, IC_SELF + 0x6c, true), shared_list(r, 4, true, true); }, 'v'},
            {0x86f6a0, 0x1310f90, true, 1, {}, {IC_T(86f5b0, U)}, {}, [=](Rng &r) {
                 ic_list(r, 0x1f00, true), ic_self(0x40) = ic_p(0x1f00), shared_list(r, 4, false, true);
                 const U visitor = ic_part_at(0); arena<U>(0x60)[0] = ic_p(visitor), *arena<U>(visitor) = ic_p(0x7800), *arena<void *>(0x78e4) = (void *)&h6tv<0xe4>, *arena<U>(visitor + 0xf8) = (U)r.range(0, 2); }, 'v'},
            {0x7371c0, 0x12f51b4, true, 0, {ic_handle(0x94)}, {IC_T(4ec320)}, {}, {}, 'w'},
            {0x758e60, 0x1306920, true, 0, {ic_handle(0x4f0)}, {IC_T(772ed0)}, {}, {}, 'w'},
            {0x7ab640, 0x1306c7c, true, 0, {ic_handle(0x44)}, {IC_T(7ab580)}, {}, {}, 'v'},
            {0x640ec0, 0x12f7ecc, true, 1, {ic_handle(0x44)}, {IC_T(640b20, U)}, {}, {}, 'v'},
            {0x773150, 0x1306910, true, 1, {ic_handle(0x148)}, {IC_T(7729f0, U)}, {}, {}, 'w'},
            {0x772b50, MEMBER, true, 0, {ic_handle(0x50)}, {}, {}, [](Rng &r) { ic_self(0x48) = (U)r.range(0, 2); }, 'w'},
            {0xba4b90, 0x1310f90, true, 1, {ic_handle(0x58), ic_handle(0x6c), ic_handle(0x80), ic_handle(0x94), ic_handle(0xa8)}, {}, {}, index, 'w'},
            {0x7c3190, 0x13070dc, true, 1, {ic_handle(0x128), ic_handle(0x13c), ic_handle(0x150), ic_handle(0x164), ic_handle(0x178)}, {}, {}, index, 'w'},
            {0x7cab10, 0x12f4c64, true, 0, {}, {}, {}, [=](Rng &r) { ic_list(r, IC_SELF + 0x2ec, true), shared_list(r, 4, false, true); }, 'w'},
            {0x79f770, 0x12f4f30, true, 0, {}, {}, {}, [=](Rng &r) { ic_list(r, IC_SELF + 0x540, true), shared_list(r, 0x18, false, true); }, 'w'},
            {0x7bbde0, 0x13070dc, true, 1, {ic_handles(0x14, 0x30, 0x24, 4)}, {{0x495220, (void *)&ic_small<0x495220, 5, U>}}, {}, {}, 'w'},
            {0x548bf0, 0x13417cc, true, 0, {ic_handle(0x4c)}, {IC_T(9d4e40, U), IC_T(9d4e50, U, U)}, {}, {}, 'v'},
            {0x548c40, 0x13417cc, true, 0, {ic_handle(0x4c)}, {IC_T(9d4e40, U), IC_T(9d4ea0)}, {}, [=](Rng &r) { other(r, 0x70); if (r.range(0, 1)) ic_self(0x70) = 0; }, 'v'},
            {0x8277a0, 0x1310f90, false, 0, {ic_handle(0x8c)}, {IC_T(800860)}, {}, {}, 'w'},
            {0xa30200, 0x1342780, false, 0, {ic_handle(0x44)}, {IC_T(800860)}, {}, {}, 'v'},
            {0x4d1bb0, 0x12f4c64, false, 0, {ic_handle(0x44)}, {IC_T(4d1ab0, U)}, {IC_V(0, 0x9c)}, {}, 'w'},
            {0x7134c0, 0x13063bc, true, 0, {ic_handle(0x23c)}, {}, {}, [](Rng &r) { ic_self(0x140) = ic_p(0x1f00); *arena<U>(0x1f0c) = (U)r.range(0, 1) * r.next(); for (int k = 0; k < 6; k++) ic_part(k, 0x78) = ic_p(0x1f10 + k * 8); }, 'w'},
            {0x9d4de0, 0x1341524, true, 0, {ic_handle(0x4c)}, {}, {}, {}, 'v'},
            {0x86fe60, 0x1310f90, true, 1, {ic_handle(0x130)}, {}, {}, [=](Rng &r) { other(r, 0x300); arena<U>(0x60)[0] = (U)r.range(0, 2) ? ic_p(0x1f80) : 0; }, 'v'},
            {0xa7ebe0, 0x13cde74, false, 0, {ic_handle(0x44)}, {}, {}, [](Rng &r) { for (int k = 0; k < 6; k++) ic_part(k, 0x1a8) = ic_p(0x1f00 + k * 8); }, 'w'},
            {0xaa3530, FLAGGED, true, 0, {ic_handle(0x148)}, {{0xaa3240, (void *)&ic_flag}}, {}, [](Rng &r) { *arena<uint8_t>(IC_SELF + 0x140) = (uint8_t)r.range(0, 3); }, 'w'},
            {0x552d70, 0x12f51b4, false, 0, {ic_handle(0x44)}, {IC_T(552c50), IC_T(4d2800, U, U)}, {IC_V(0, 0x178, U)}, {}, 'w'},
            {0x826760, 0x130b5c8, true, 1, {ic_handle(0x18)}, {{0x828540, (void *)&h6t<0x828540, U>}, IC_T(8294a0, U)}, {}, [](Rng &r) { *arena<uint8_t>(IC_SELF + 0x29) = (uint8_t)r.range(0, 3); }, 'v'},
            {0x671de0, 0x13412b8, false, 0, {ic_handle(0x18)}, {}, {IC_V(SELF - 0x118, 0xf4)}, [](Rng &r) { ic_self(0x10) = ic_p(0x1f00), *arena<U>(0x1f00) = ic_p(0x7800), *arena<void *>(0x78e4) = (void *)&h6tv<0xe4>; for (int k = 0; k < 6; k++) ((uint8_t *)&ic_part(k, 0))[0x4d] = (uint8_t)r.range(0, 2); }, 'w'},
            {0x746140, 0x13064bc, true, 0, {ic_handles(4, 0xc, 0x14, 4)}, {IC_T(7446d0, U, U)}, {}, [](Rng &r) { ic_self(0x10) = (U)r.range(0, 4); }, 'v'},
            {0x86fdf0, 0x1310f90, true, 0, {ic_handle(0x130)}, {IC_T(671630), {0x41b0b0, (void *)&ic_single<0x41b0b0>}, IC_T(6621b0, U)}, {}, [](Rng &r) { ic_self(0x16c) = r.range(0, 1) ? ic_p(0x1f80) : 0, *arena<U>(0x1f80) = ic_p(0x1fa0), *arena<void *>(0x1fa8) = (void *)&h6tv<8>; }, 'v'},
            {0x86fd70, 0x1310f90, true, 0, {ic_handle(0x130)}, {IC_T(671620), {0x41b0b0, (void *)&ic_single<0x41b0b0>}, IC_T(6621b0, U), IC_T(6630d0, U)}, {}, [=](Rng &r) { other(r, 0x16c); if (r.range(0, 1)) ic_self(0x16c) = 0; }, 'v'},
            {0x72eca0, 0x1306444, true, 0, {ic_handle(0xd8)}, {IC_T(7266b0), IC_T(72e7c0, U), IC_T(7291a0), IC_T(736a90, U)}, {}, [](Rng &r) { ic_self(0xe8) = ic_p(0x1f00), *arena<U>(0x1f00) = (U)r.range(0, 1); }, 'v'},
            {0x4d2b20, 0x1309020, true, 0, {ic_handle(0x58)}, {}, {IC_V(0, 0x108, U, U), IC_V(SELF, 0, U)}, {}, 'v'},
            {0xaa8a40, 0x130bbec, true, 1, {}, {IC_T(849d80, U)}, {{0x40, 0x48, (void *)&ic_small<0x40, 2>}, {SELF, 0x48, (void *)&ic_small<0x48, 2>}}, [](Rng &r) { arena<U>(0x60)[0] = ic_p(IC_ITEMS); ic_hold(r, IC_ITEMS + 0xbc, true); *arena<U>(IC_ITEMS + 0x9c) = ic_p(0x1f00), *arena<U>(0x1f48) = (U)r.range(0x26, 0x28); }, 'b'},
            {0x72d250, 0x130646c, true, 0, {ic_handle(0x78)}, {IC_T(71df50)}, {}, [](Rng &r) { *(U *)0x130647c = (U)r.range(0, 3); }, 'w'},
            {0x552c50, 0x12f51b4, false, 0, {ic_handle(0x44)}, {IC_T(5ae770, U)}, {IC_V(0, 0x12c, U), {SELF, 0x68, (void *)&ic_a_part<0x68>}}, [](Rng &r) { for (int k = 0; k < 6; k++) ic_part(k, 0x3d4) = (U)r.range(-1, 1); if (r.range(0, 3) == 0) *(void **)(uintptr_t)(ic_self(0) + 0x68) = (void *)&ic_small<0x68, 1>; }, 'v'},
            {0x741ff0, 0x1306920, false, 0, {ic_handle(0x4c)}, {{0x773710, (void *)ic_member_taken}}, {IC_V(0, 0, U)}, [=](Rng &r) { other(r, 0x300); for (int k = 0; k < 6; k++) ic_part(k, 0x48) = (U)r.range(0, 2); if (r.range(0, 5) == 0) ic_self(0x4c) = ic_p(IC_HANDLES + 0x90); }, 'v'},
            {0x774ec0, MEMBER, true, 0, members, {IC_T(7cd220, U, U)}, {}, {}, 'w'},
            {0x775130, MEMBER, true, 1, members, {IC_T(768f80, U)}, {}, {}, 'w'},
            {0x7745b0, MEMBER, false, 0, members, {IC_T(7cadd0)}, {}, member_states, 'w'},
            {0x7744b0, MEMBER, false, 0, members, {}, {}, member_states, 'w'},
            {0x774c60, MEMBER, false, 1, members, {}, {}, member_states, 'b'},
            {0x774e40, MEMBER, false, 0, members, {}, {}, member_states, 'b'},
            {0x774230, MEMBER, false, 0, members, {}, {}, member_states, 'b'},
            {0x7742b0, MEMBER, false, 0, members, {}, {}, member_states, 'w'},
            {0x773760, MEMBER, false, 0, seen_members, {}, {}, member_states, 'b'},
            {0x773a60, MEMBER, false, 0, seen_members, {}, {}, member_states, 'b'},
            {0x7737d0, MEMBER, true, 1, seen_members, {{0x7cab10, (void *)&ic_small<0x7cab10, 4>}}, {}, [](Rng &r) { arena<U>(0x60)[0] = (U)r.range(0, 3); }, 'b'},
            {0x774830, MEMBER, false, 0, seen_members, {}, {{0x400, 0x40, (void *)&ic_small<0x40, 2>}}, {}, 'b'},
            {0x773840, MEMBER, false, 1, seen_members, {}, {{0x400, 0x18, (void *)&ic_small<0x18, 2, U>}}, {}, 'b'},
            {0x829aa0, 0x13061d8, true, 0, {ic_handles(0x138, 0x13c, 0x14, 4)}, {}, {}, [](Rng &r) { if (r.range(0, 2) == 0) for (int i = 0; i < 5; i++) *arena<U>(IC_ITEMS + i * 0x14 + 4) = ic_p(IC_HANDLES + (6 + i % 4) * 0x10); }, 'w'},
            {0x8294a0, 0x130b5e8, true, 1, {ic_handles(0x138, 0x13c, 0x14, 4)}, {}, {}, [=](Rng &r) { other(r, 0x300), arena<U>(0x60)[0] = ic_p(0x1f80); }, 'w'},
            {0x829520, 0x130b5e8, true, 1, {ic_handles(0x138, 0x13c, 0x14, 4)}, {}, {IC_V(0, 0x3c, U)}, {}, 'w'},
            {0xa88d70, 0x12f4f30, true, 1, {ic_handles(0xd4, 0xd8, 0x14, 4)}, {}, {IC_V(0, 0x1c, U)}, {}, 'w'},
            {0xa88df0, 0x12f4f30, true, 1, {ic_handles(0xd4, 0xd8, 0x14, 4)}, {}, {IC_V(0, 0x20, U)}, {}, 'w'},
            {0x9d69b0, 0x13417cc, true, 0, {ic_handles(0x6c, 0x70, 0x28, 0x10)}, {IC_T(9c7a10, U)}, {}, {}, 'w'},
            {0x549a20, 0x13417cc, true, 0, {ic_handles(0x58, 0x5c, 0x14, 4)}, {IC_T(9d4e40, U), IC_T(9d4ea0)}, {}, {}, 'v'},
            {0x5499a0, 0x13417cc, true, 0, {ic_handles(0x58, 0x5c, 0x14, 4)}, {IC_T(9d4e40, U), IC_T(9d4e50, U, U)}, {}, {}, 'v'},
            {0xba4e40, 0x13d05fc, false, 0, {ic_handles(0, 8, 0x14, 4)}, {}, {IC_V(0, 0, U)}, [](Rng &r) { for (int k = 0; k < 6; k++) ic_part(k, 0x50) = (U)r.range(0, 1); }, 'v'},
            {0xa01550, 0x1310f90, true, 0, {ic_handles(0x68, 0x6c, 0x38, 4)}, {}, {IC_V(0x40, 0)}, {}, 'w'},
            {0xa06380, 0x130b5c8, true, 0, {ic_handles(0x44, 0x48, 0x14, 4)}, {{0x827eb0, (void *)&ic_a_part<0x827eb0>}}, {IC_V(0x40, 0)}, [](Rng &r) { ic_self(0) = ic_p(0x1f00), *arena<U>(0x1f6c) = (U)r.range(0, 5); }, 'w'},
            {0x7bc090, 0x13070dc, false, 4, {ic_handles(0x14, 0x30, 0x24, 4)}, {}, {}, [=](Rng &r) {
                 other(r, 0x300), arena<U>(0x60)[0] = ic_p(0x1f80);
                 for (int k = 1; k < 4; k++) arena<U>(0x60)[k] = (r.next() & ~0xffu) | (U)r.range(0, 1);
                 for (int k = 0; k < 6; k++) for (int b = 0; b < 3; b++) ((uint8_t *)&ic_part(k, 0))[0x4c + b] = (uint8_t)r.range(0, 1);
                 if (r.range(0, 1)) *arena<U>(IC_ITEMS + r.range(0, 3) * 0x24 + 4) = ic_p(IC_HANDLES + 0x90); }, 'v'},
            {0x7858c0, 0x1342768, true, 0, places, {IC_T(784320, U)}, {}, [=](Rng &r) { place_kinds(r); if (r.range(0, 1)) ic_part(r.range(0, 5), 0xa0) = 0; }, 'v'},
            {0x7837d0, 0x1342768, true, 2, places, {}, {}, place_kinds, 'b'},
            {0x783850, 0x1342768, true, 2, places, {}, {}, place_kinds, 'w'},
        };
        for (const IcCase &c : cases) {
            Test t1{c.at, [&c](Rng &r) { ic_set_up(r, c); }, [&c](void *fn) { return ic_call(c, fn); }};
            t1.iterations = 300;
            h6_with(t1, c.stubs, {c.id, 0x130647c});
            quick(t1);
        }
        // InterfaceCalls::OwnerInWorld: the world's list of things, one at times missing, their holder at +0xb4
        Test world{0xb4aee0,
                   [](Rng &r) {
                       static const IcCase c{0xb4aee0, 0x13ce968, true, 0, {}, {}, {}, {}, 'w'};
                       ic_set_up(r, c);
                       ic_list(r, 0x1f00, true);
                       for (int i = 0; i < 4; i++) {
                           *arena<U>(0x1108 + i * 0x10) = r.range(0, 7) ? ic_p(IC_ITEMS + i * 0xc0) : 0;
                           ic_hold(r, IC_ITEMS + i * 0xc0 + 0xb4, true);
                       }
                       arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
                   },
                   [](void *fn) {
                       *(U *)0x10f28e8 = *arena<U>(0x1f00);
                       return Result{((U(__fastcall *)(U))fn)(arena<U>(0x60)[0])};
                   }};
        h6_with(world, {}, {0x13ce968, 0x10f28e8});
        quick(world);
    }
#endif
