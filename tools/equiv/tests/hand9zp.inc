// Hand-written batch 9zp (forever/src/rewrite/hand9zp.cpp), set up as hand9zo.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zp_globals() {
    std::vector<uint32_t> v = h9zo_all;
    for (U g : {0x10f0ad4u, 0x10f0ad8u, 0x12f5228u, 0x12f537cu, 0x10edae0u, 0x134292cu})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zp_all = h9zp_globals();
static U r_h9zp_signed() { const U v = dev_next(); return (v & 1) ? v : (U)((int32_t)(v >> 8) % 5000); }
template <U AT> static U __thiscall h9zp_got(void *self) { dev_note(AT, h6_at(self)); return r_h9zp_signed(); }
template <U AT> static U __thiscall h9zp_set1(void *self, U a) { dev_note(AT, h6_at(self)), dev_note(AT, a); return dev_next(); }
template <U AT> static U __thiscall h9zp_set2(void *self, U a, U b) { dev_note(AT, h6_at(self)), dev_note(AT, a), dev_note(AT, b); return dev_next(); }
// news told (0x620470, fastcall: a name, a word, and a reference given by value, which it lets go)
static void __fastcall h9zp_told(U name, U word, U r0, U r1, U r2, U r3, U r4) {
    dev_note(0x620470, name), dev_note(0x620470, word), dev_note(0x620470, r0), dev_note(0x620470, h6_at((void *)(uintptr_t)r1));
    U *const next = (U *)(uintptr_t)r2, *const before = (U *)(uintptr_t)r3;
    before[0] = r2, next[1] = r3;
    (void)r4;
}
// a text looked up by name, where the name may be none (noted as such)
static uint32_t *__thiscall h9zp_looked_up(uint32_t *ref, const char *name, uint32_t table, uint32_t flag) {
    if (name) return h9zc_named(ref, name, table, flag);
    dev_note(0x4040f0, 0xffffffff);
    return h9zc_named(ref, "", table, flag);
}
// an item's own part or its other (0x4A1880, 0x4A18B0: one or none), and its description (0xBB5160, 0xBB5190: its kind first)
template <U AT> static U __thiscall h9zp_maybe(void *self) { dev_note(AT, h6_at(self)); return (dev_next() & 3) ? (U)(uintptr_t)arena<void>(0x1f400) : 0; }
template <U AT> static U __thiscall h9zp_described(void *self) { dev_note(AT, h6_at(self)); return (U)(uintptr_t)arena<void>(AT == 0xbb5160 ? 0x1f500 : 0x1f580); }
static U __thiscall h9zp_name_set(void *self, U a) { dev_note(0xbd1420, h6_at(self)), dev_note(0xbd1420, a); return dev_next() & ((dev_next() & 3) ? ~0u : ~0xffu); }
// a thing's kind (its own function at +0x30), and a car's figure (its own functions from +0x50)
static U __thiscall h9zp_kind(void *self) { dev_note(0x30, h6_at(self)); return (dev_next() & 3) ? dev_next() % 7 : dev_next(); }
static U __thiscall h9zp_figure(void *self) { dev_note(0x50, h6_at(self)); return dev_next(); }
static U __thiscall h9zp_car(void *self, U k) { dev_note(0x773710, h6_at(self)), dev_note(0x773710, k); return (U)(uintptr_t)arena<void>(0x1f800 + 0x10 * (k & 7)); }
// whether a part may be refreshed (0x631D30, thiscall; edx is left as it was, which its caller counts on)
static U __cdecl h9zp_allowed(void *self, U which) { dev_note(0x631d30, h6_at(self)), dev_note(0x631d30, which); return dev_next() & ((dev_next() & 3) ? ~0u : ~0xffu); }
__attribute__((naked)) static void h9zp_allowed_keeping_edx() {
    __asm__("pushl %%edx\n\tpushl 8(%%esp)\n\tpushl %%ecx\n\tcall %P0\n\taddl $8, %%esp\n\tpopl %%edx\n\tretl $4" : : "i"(&h9zp_allowed));
}
template <U AT, U OFF> static U __thiscall h9zp_at(void *self) { dev_note(AT, h6_at(self)); return (U)(uintptr_t)arena<void>(OFF); }
static U __cdecl h9zp_terrain() { dev_note(0x40a090, 0); return (U)(uintptr_t)arena<void>(0x1f000); }
// a thing looked for (0x5D1D80: by what is wanted, noted by its words, since the second try's copy is the function's own)
static U __thiscall h9zp_look_for(void *where, U kind, U set, const U *wanted) {
    dev_note(0x5d1d80, h6_at(where)), dev_note(0x5d1d80, kind), dev_note(0x5d1d80, set);
    for (int k = 0; k < 10; k++) dev_note(0x5d1d80, wanted[k]);
    return (dev_next() & 1) ? (U)(uintptr_t)arena<void>(0x1f000) : 0;
}
// a footprint's size box (on the stack): zeroed (0x843900), filled by the footprint's own function (+0x1C) and turned (0x843A30)
static void __thiscall h9zp_box_zero(U *box) { for (int k = 0; k < 6; k++) box[k] = 0; }
static void __thiscall h9zp_box_fill(void *self, U *box) {
    dev_note(0x1c, h6_at(self));
    for (int k = 0; k < 6; k++) dev_note(0x1c, box[k]), box[k] = dev_next() % 64;
}
static void __thiscall h9zp_box_turn(U *box, U turn) {
    dev_note(0x843a30, turn);
    for (int k = 0; k < 6; k++) dev_note(0x843a30, box[k]);
    const U t = box[0];
    box[0] = box[1], box[1] = box[3], box[3] = box[2], box[2] = t;
}
// a triangle handed on (0x95DF40, 0x95E160 with one more word; 0x95DD10): what it is given noted, and the nearest moved on
template <U AT> static void __fastcall h9zp_tri7(U a, U b, U c, U also, void *p0, void *p1, void *p2, U *found, U *nearest) {
    for (U v : {a, b, c, also, h6_at(p0), h6_at(p1), h6_at(p2), h6_at(found), h6_at(nearest), *found, *nearest}) dev_note(AT, v);
    *found += 1, *nearest = dev_next();
}
static void __fastcall h9zp_tri6(U a, U b, U c, void *p0, void *p1, void *p2, U *found, U *nearest) {
    for (U v : {a, b, c, h6_at(p0), h6_at(p1), h6_at(p2), h6_at(found), h6_at(nearest), *found, *nearest}) dev_note(0x95dd10, v);
    *found += 1, *nearest = dev_next();
}
// a list grown (0x7F0660: to the room asked, its things moved to fresh room); what a thing seen is part of (0x7EB8D0: one or none)
static void __thiscall h9zp_grow(U *list, U room) { dev_note(0x7f0660, room); list[1] = room, list[0] = (U)(uintptr_t)arena<void>(0x1f400); }
static U __thiscall h9zp_part_of(void *thing, void *whole) {
    dev_note(0x7eb8d0, h6_at(thing)), dev_note(0x7eb8d0, h6_at(whole));
    return (dev_next() & 1) ? (U)(uintptr_t)arena<void>(0x1f7f0) : 0;
}
template <U AT> static U __thiscall h9zp_maker(void *room) { dev_note(AT, h6_at(room)); return (U)(uintptr_t)room; }
// a thing chosen to follow (by id -1, or none): one or none; its place asked for (its own function, into three cleared words on the stack)
template <U AT> static U __thiscall h9zp_chosen(void *id) { dev_note(AT, (U)(uintptr_t)id); return (dev_next() & 3) ? (U)(uintptr_t)arena<void>(0x1f000) : 0; }
static void __thiscall h9zp_place(void *part, U *place) {
    dev_note(0xc, h6_at(part));
    for (int k = 0; k < 3; k++) dev_note(0xc, place[k]), place[k] = dev_next();
}
static U __cdecl h9zp_camera() { dev_note(0x40da80, 0); return (U)(uintptr_t)arena<void>(0x1f200); }
// the ledger's reader is a fastcall: the ledger and which from the stack
static void *g_h9zp_fn;
static U __thiscall h9zp_named(void *self, U kind) { return ((U(__fastcall *)(void *, U))g_h9zp_fn)(self, kind); }
static U __thiscall h9zp_described_for(void *self, U kind, U what) { return ((U(__fastcall *)(void *, U, U))g_h9zp_fn)(self, kind, what); }
static U g_h9zp_given;
static void __thiscall h9zp_given_by_self(void *self) { g_h9zp_given = ((U(__thiscall *)(void *))g_h9zp_fn)(self); }
static U __thiscall h9zp_ledger(void *self, U which, U whole) { return ((U(__fastcall *)(void *, U, U))g_h9zp_fn)(self, which, whole); }
static Result h9zp_run(void *fn, U at, int arguments) {
    g_h9zp_fn = fn, g_h9zp_given = 0;
    Result got = h9zo_run(at == 0x6b98d0 ? (void *)h9zp_ledger : at == 0x4cb940 ? (void *)h9zp_named : at == 0x49dc50 ? (void *)h9zp_described_for : at == 0x7f2e20 || at == 0x525fc0 || at == 0x9eade0 || at == 0x7e2180 || at == 0xc5c060 || at == 0xc5bec0 ? (void *)h9zp_given_by_self : fn, at, arguments);
    got.i = got.i * 31 + g_h9zp_given;
    for (U g : {0x10f0ad4u, 0x10f0ad8u}) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
static void h9zp_set_up(Rng &r, U at, U scope) {
    h9zo_set_up(r, at, scope);
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9h_give(0x10f0ad4, r.next()), h9h_give(0x10f0ad8, r.next()), h9h_give(0x12f5228, A(0x1fc00)), h9h_give(0x12f537c, r.range(-1, 4)),
        h9h_give(0x10edae0, r.range(0, 4) ? 0 : r.next()), h9h_give(0x134292c, r.range(0, 4) ? A(0x1fe00) : 0);
    switch (at) {
    case 0x8d0170:
        for (U k = 0; k < 0x160; k += 4) arena<U>(0x100 + k)[0] = r.next();
        for (U k = 0; k < 0x160; k += 4) arena<U>(0x1f000 + k)[0] = r.next();
        arena<U>(0x100 + 0x12c)[0] = r.range(0, 5) ? A(0x1f000) : A(0x100);
        for (U k = 0; k < 6; k++) arena<U>(0x100 + 0x130 + 4 * k)[0] = A(0x1f200 + 0x20 * k);
        arena<U>(0x100 + 0x150)[0] = A(0x1f300);
        arena<U>(0x60)[0] = 0x4706c6 + (r.range(0, 7) ? r.range(0, 5) : r.range(-3, 9));
        break;
    case 0x8db980:
        for (U k = 0; k < 0x160; k += 4) arena<U>(0x100 + k)[0] = r.next(), arena<U>(0x1f000 + k)[0] = r.next();
        arena<U>(0x100 + 0x12c)[0] = A(0x1f000);
        for (U k = 0; k < 6; k++) arena<U>(0x100 + 0x134 + 4 * k)[0] = A(0x1f200 + 0x20 * k);
        arena<U>(0x60)[0] = 0x4706be + (r.range(0, 7) ? r.range(0, 6) : r.range(-3, 9));
        break;
    case 0x7f92c0:
        for (U k = 0; k < 0x5d0; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.range(0, 5) ? r.range(0, 12) : r.next();
        arena<U>(0x1f600 + 0x20)[0] = A(0x1f700), arena<U>(0x1f700)[0] = A(0x1f740);
        break;
    case 0xaa5400:
        for (U k = 0; k < 0x1c0; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.range(0, 9) ? r.range(0, 9) : r.next(), arena<U>(0x60)[1] = r.next();
        break;
    case 0x555420:
        for (U k = 0; k < 0x160; k += 4) arena<U>(0x100 + k)[0] = r.next();
        for (U k = 0; k < 8; k++) arena<U>(0x100 + 0x134 + 4 * k)[0] = A(0x1f200 + 0x20 * k);
        arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = A(0x1f000), arena<U>(0x1f000)[0] = r.next() & ~0xffu | (r.range(0, 9) ? r.range(0, 21) : r.range(0, 255));
        break;
    case 0xa8ab50:
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x100 + k)[0] = r.range(0, 2) ? r.next() : r.range(-3, 3);
        arena<U>(0x60)[0] = r.range(0, 9) ? r.range(0, 11) : r.next();
        break;
    case 0x5f9660:
    case 0x543730:
        for (U k = 0; k < 0x160; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.range(0, 1) ? 0 : r.next(), arena<U>(0x60)[1] = r.next();
        arena<U>(0x60)[2] = r.range(0, 9) ? r.range(0, at == 0x543730 ? 4 : 10) : r.next(), arena<U>(0x60)[3] = r.next();
        g_h9zn_memory = r.range(0, 5) ? A(0x1fd00) : 0;
        break;
    case 0xbbee40:
        for (U k = 0; k < 0x20; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = A(0x1f000), arena<U>(0x1f000)[0] = r.next(), arena<U>(0x60)[1] = r.range(0, 7) ? r.range(0, 5) : r.next();
        g_h9zn_memory = r.range(0, 5) ? A(0x1fd00) : 0;
        break;
    case 0x4cb940:
        arena<U>(0x60)[0] = r.range(0, 9) ? r.range(0, 16) : r.next();
        g_h9zn_memory = r.range(0, 5) ? A(0x1fd00) : 0;
        break;
    case 0x584ce0:
    case 0x584bb0:
        for (U k = 0; k < 0x160; k += 4) arena<U>(0x100 + k)[0] = r.next();
        for (U k = 0; k < 4; k++) {
            const U box = 0x1f200 + 0x40 * k;
            arena<U>(0x100 + 0x140 + 4 * k)[0] = A(box), arena<U>(0x100 + 0x150 + 4 * k)[0] = r.next();
            arena<U>(box + 4)[0] = A(0x1f300), arena<U>(box)[0] = r.next();
        }
        arena<U>(0x1f304)[0] = (U)(uintptr_t)&h9zp_set1<0x1f304>;
        arena<U>(0x1f500)[0] = r.next() & ~0xffu | (r.range(0, 5) ? r.range(5, 16) : r.next() & 0xff);
        arena<U>(0x1f580)[0] = r.next() & ~0xffu | (r.range(0, 5) ? r.range(5, 16) : r.next() & 0xff);
        arena<U>(0x60)[0] = A(0x1f600), arena<U>(0x60)[1] = r.next();
        break;
    case 0x871f20:
        for (U k = 0; k < 0x1b0; k += 4) arena<U>(0x100 + k)[0] = r.next();
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x1f000 + k)[0] = r.next(), arena<U>(0x1f400 + k)[0] = r.next();
        arena<U>(0x1f000 + 0xcc)[0] = A(0x1f400);
        arena<U>(0x1f400 + 0x58)[0] = r.range(0, 4) ? r.next() : 0, arena<U>(0x1f400 + 0x48)[0] = r.range(0, 9) ? r.range(0, 44) : r.next();
        arena<U>(0x60)[0] = A(0x1f000);
        break;
    case 0x49dc50:
        arena<U>(0x60)[0] = r.range(0, 7) ? r.range(0, 5) : r.next(), arena<U>(0x60)[1] = r.next();
        break;
    case 0xc57e40:
        arena<U>(0x60)[0] = r.range(0, 3) ? r.range(-8, 2) : r.next();
        break;
    case 0xb98420:
        for (U k = 0; k < 0x1e0; k += 4) arena<U>(0x100 + k)[0] = r.next();
        for (U k = 0; k < 3; k++) arena<U>(0x60)[k] = r.next();
        arena<U>(0x60)[3] = r.range(0, 7) ? r.range(0, 3) : r.next();
        break;
    case 0x4c7a90:
        for (U k = 0; k < 0xd0; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.range(0, 7) ? r.range(0, 6) : r.next();
        if (r.range(0, 5) == 0) arena<U>(0x100 + 0xc4)[0] = arena<U>(0x60)[0];
        break;
    case 0x7e2180:
        for (U k = 0; k < 0x160; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0x158)[0] = A(0x1f000), arena<U>(0x1f000 + 0x48)[0] = r.range(-1, 6);
        arena<U>(0x100 + 0x154)[0] = r.range(0, 5) ? r.range(0, 7) : r.next();
        for (U k = 0; k < 8; k++) arena<U>(0x1f800 + 0x10 * k)[0] = A(0x1f900);
        for (U k = 0; k < 8; k++) arena<U>(0x1f900 + 0x50 + 4 * k)[0] = (U)(uintptr_t)h9zp_figure;
        break;
    case 0x720f70:
        for (U k = 0; k < 0x40; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.next(), arena<U>(0x60)[1] = A(0x1f000), arena<U>(0x60)[2] = r.next();
        arena<U>(0x1f000)[0] = A(0x1f100), arena<U>(0x1f100 + 0x30)[0] = (U)(uintptr_t)h9zp_kind;
        break;
    case 0xb4cdc0:
    case 0x632ef0:
        for (U k = 0; k < 0x300; k += 4) arena<U>(0x100 + k)[0] = r.next();
        for (U k = 0; k < 5; k++) arena<U>(0x100 + 0x38 + 0x54 * k)[0] = A(0x1f000);
        for (U o : {0x19cu, 0x1f4u, 0x248u, 0x29cu}) arena<U>(0x100 + o)[0] = A(0x1f000);
        arena<U>(0x1f004)[0] = (U)(uintptr_t)&h9zp_set1<0x1f004>;
        arena<U>(0x60)[0] = r.range(0, 7) ? r.range(0, 9) : r.next();
        break;
    case 0x555740:
    case 0x555520:
    case 0x871cb0:
        for (U k = 0; k < 0x1b0; k += 4) arena<U>(0x100 + k)[0] = r.next();
        for (U k = 0; k < 0x80; k += 4) {
            const U box = 0x1e000 + 0x20 * k;
            arena<U>(0x100 + 0x130 + k)[0] = A(box), arena<U>(box + 4)[0] = A(0x1f300), arena<U>(box)[0] = r.next();
        }
        arena<U>(0x1f304)[0] = (U)(uintptr_t)&h9zp_set1<0x1f304>;
        for (U o : {0x1f500u, 0x1f580u, 0x1f5c0u}) arena<U>(o)[0] = r.next() & ~0xffu | (r.range(0, 5) ? r.range(0, 23) : r.next() & 0xff);
        for (U k = 0; k < 0x100; k += 4) arena<U>(0x1f000 + k)[0] = r.next(), arena<U>(0x1f400 + k)[0] = r.next();
        arena<U>(0x1f000 + 0xcc)[0] = A(0x1f400);
        arena<U>(0x1f400 + 0x58)[0] = r.range(0, 4) ? r.next() : 0, arena<U>(0x1f400 + 0x48)[0] = r.range(0, 9) ? r.range(0, 44) : r.next();
        arena<U>(0x60)[0] = A(0x1f000), arena<U>(0x60)[1] = r.next();
        break;
    case 0x7a0860:
        arena<U>(0x60)[0] = r.range(0, 7) ? r.range(0, 24) : r.next();
        break;
    case 0xc5c060:
    case 0xc5bec0:
        for (U k = 0; k < 0x30; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0x14)[0] = r.range(0, 3) ? 1u << r.range(0, 12) : r.next() >> r.range(0, 31);
        arena<U>(0x100 + 0x18)[0] = r.range(0, 3) ? 1u << r.range(0, 12) : r.next() >> r.range(0, 31);
        arena<U>(0x100 + (at == 0xc5c060 ? 0x18 : 0x1c))[0] = r.range(0, 40);
        arena<U>(0x100 + (at == 0xc5c060 ? 0x20 : 0x24))[0] = r.range(0, 9) ? r.range(0, 30) : r.next();
        arena<U>(0x100 + (at == 0xc5c060 ? 0x24 : 0x28))[0] = r.range(0, 5) ? r.next() : 0;
        break;
    case 0x71da80:
        for (U k = 0; k < 0x60; k += 4) arena<U>(0x1f000 + k)[0] = r.next(), arena<U>(0x1f100 + k)[0] = r.next();
        arena<U>(0x1f000 + 0x54)[0] = A(0x1f100), arena<U>(0x1f100 + 0x24)[0] = A(0x18000);
        arena<U>(0x1f100 + 4)[0] = r.next() & ~0xffu | r.range(0, 12);
        for (U k = 0; k < 0x1000; k += 4) arena<U>(0x18000 + k)[0] = r.next();
        arena<U>(0x60)[0] = A(0x1f400), arena<U>(0x60)[1] = r.next() & ~0xffu | r.range(0, 12), arena<U>(0x60)[2] = r.next() & ~0xffu | r.range(0, 12);
        arena<U>(0x60)[3] = r.range(0, 7) ? (r.next() & ~0xffu) | r.range(0, 3) : r.next();
        break;
    case 0x58a400:
        for (U k = 0; k < 0x110; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0xf4)[0] = r.range(0, 7) ? r.range(0x13, 0x80) : r.next();
        for (U k = 0; k < 0x40; k += 4) arena<U>(0x1f000 + k)[0] = r.next(), arena<U>(0x1f100 + k)[0] = r.next();
        arena<U>(0x1f000 + 0x18)[0] = A(0x1f100), arena<U>(0x1f100 + 8)[0] = A(0x1f200), arena<U>(0x1f200 + 4)[0] = A(0x1f300);
        arena<U>(0x1f300)[0] = A(0x1f400);
        arena<U>(0x1f100 + 0x30)[0] = r.next() & ~0xffu | (r.range(0, 1) ? r.next() & 0xff : 0);
        for (U k = 0; k < 10; k++) arena<U>(0x1f800 + 4 * k)[0] = r.range(0, 2) ? r.next() : 0;
        arena<U>(0x60)[0] = A(0x1f600), arena<U>(0x60)[1] = A(0x1f800);
        break;
    case 0xa065f0:
        for (U k = 0; k < 0x50; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100)[0] = A(0x1f100), arena<U>(0x1f100 + 0x44)[0] = r.range(-50, 50), arena<U>(0x1f100 + 0x48)[0] = r.range(-50, 50);
        arena<U>(0x100 + 0x14)[0] = r.range(0, 7) ? r.range(0, 3) : r.next();
        for (U k = 0; k < 0x30; k += 4) arena<U>(0x1f000 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.next();
        break;
    case 0x8470f0:
        for (U k = 0; k < 0x40; k += 4) arena<U>(0x100 + k)[0] = r.range(0, 3) ? r.next() : r.range(-100, 100);
        arena<U>(0x100)[0] = A(0x1f000), arena<U>(0x1f000 + 0x1c)[0] = (U)(uintptr_t)h9zp_box_fill;
        for (U k = 0; k < 0x18; k += 4) arena<U>(0x1f400 + k)[0] = r.range(-100, 100), arena<U>(0x1f800 + k)[0] = r.next();
        for (U k = 0; k < 4; k++) arena<U>(0x60)[k] = r.next();
        arena<U>(0x60)[0] = A(0x1f800), arena<U>(0x60)[4] = A(0x1f400), arena<U>(0x60)[5] = r.range(0, 7) ? r.range(-4, 3) : r.next();
        break;
    case 0x95b6b0:
        for (U k = 0; k < 0x20; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100)[0] = A(0x18000), arena<U>(0x100 + 0x14)[0] = A(0x1c000), arena<U>(0x100 + 0x1c)[0] = r.range(-2, 24);
        for (U k = 0; k < 0x200; k += 4) arena<U>(0x1c000 + k)[0] = r.next();
        for (U k = 0; k < 25; k++) {
            uint16_t *const tri = (uint16_t *)arena<void>(0x1c000 + 16 * k);
            for (int c = 0; c < 3; c++) tri[c] = (uint16_t)r.range(0, 255);
            tri[4] = (uint16_t)(r.range(0, 2) ? r.range(0, 2) : r.next());
        }
        arena<U>(0x60)[0] = r.range(0, 5) ? r.range(0, 2) : (r.next() & ~0xffffu) | r.range(0, 2);
        for (U k = 1; k < 4; k++) arena<U>(0x60)[k] = r.next();
        arena<U>(0x60)[4] = A(0x1f000), arena<U>(0x60)[5] = A(0x1f010), arena<U>(0x1f000)[0] = r.next(), arena<U>(0x1f010)[0] = r.next();
        break;
    case 0x7f1ed0:
        for (U k = 0; k < 0x50; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0x38)[0] = A(0x1f000), arena<U>(0x100 + 0x3c)[0] = r.range(0, 8), arena<U>(0x100 + 0x40)[0] = r.range(0, 8);
        for (U k = 0; k < 0x130; k += 4) arena<U>(0x1e000 + k)[0] = r.next();
        arena<U>(0x1e000 + 0x120)[0] = r.next() & ~0xffu | (r.range(0, 5) ? r.range(3, 14) : r.next() & 0xff);
        arena<U>(0x1f7f0)[0] = A(0x1f800), arena<U>(0x1f800)[0] = (U)(uintptr_t)&h9zp_set1<0x1f800>;
        arena<U>(0x60)[0] = A(0x1e000);
        break;
    case 0x89caf0:
        for (U k = 0; k < 0x10; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100)[0] = r.range(1, 4), arena<U>(0x100 + 8)[0] = A(0x18000);
        for (U k = 0; k < 0x400; k += 4) arena<U>(0x18000 + k)[0] = r.range(0, 1) ? A(0x1f000) : 0;
        for (U k = 0; k < 0x20; k += 4) arena<U>(0x1f000 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.range(0, 3), arena<U>(0x60)[1] = r.range(0, 3), arena<U>(0x60)[2] = r.range(0, 3), arena<U>(0x60)[3] = r.next();
        g_h9zn_memory = A(0x1fd00);   // (with none, the game's own writes through nothing)
        break;
    case 0x5d1270:
        for (U k = 0; k < 0x28; k += 4) arena<U>(0x100 + k)[0] = r.range(0, 3) ? r.range(1, 9) : r.next();
        arena<U>(0x100 + 8)[0] = r.range(7, 8);
        arena<U>(0x60)[0] = r.range(0, 3) ? 1u << r.range(0, 10) : r.range(0, 3) ? r.range(-3, 0x210) : r.next();
        break;
    case 0x525fc0:
        for (U k = 0; k < 0x190; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0x180)[0] = r.next() & ~0xffu | (r.range(0, 2) ? 0 : 1);
        // (the part is always there to be found: with none, the game's own reads through nothing)
        h9h_give(0x12f537c, r.range(0, 3));
        arena<U>(0x100 + 0x16c)[0] = A(0x1f000), arena<U>(0x1f000 + 0xc)[0] = A(0x1f100);
        arena<U>(0x1f100)[0] = A(0x1f200), arena<U>(0x1f204)[0] = (U)(uintptr_t)&h9zp_at<0x4, 0x1f300>;
        arena<U>(0x1f300 + 0x14)[0] = A(0x1f400), arena<U>(0x1f300 + 0x18)[0] = 4;
        for (U k = 0; k < 4; k++) arena<U>(0x1f400 + 4 * k)[0] = A(0x1f500 + 0x20 * k), arena<U>(0x1f510 + 0x20 * k)[0] = 0x100 * k;
        arena<U>(0x100 + 0x17c)[0] = A(0x1f800), arena<U>(0x1f100 + 0x60)[0] = r.range(0, 70), arena<U>(0x1f800 + 0x60)[0] = r.range(0, 70);
        for (U k = 0; k < 4; k++) arena<U>(0x1f100 + 0x100 * k + 0x60)[0] = r.range(0, 1) ? r.range(0, 70) : (U[]){3, 4, 13, 22, 24, 27, 28, 68}[r.range(0, 7)];
        break;
    case 0x9eade0:
        for (U k = 0; k < 0xa0; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0x9c)[0] = r.range(0, 1) ? 0 : r.next();
        for (U k = 0; k < 0x30; k += 4) arena<U>(0x1fe00 + k)[0] = r.next();
        arena<U>(0x1fe00 + 0x28)[0] = r.range(0, 3) ? 0xffffffff : r.next(), arena<U>(0x1fe00 + 0x1c)[0] = r.range(0, 7) ? r.range(0, 17) : r.next();
        g_h9zn_memory = r.range(0, 5) ? A(0x1fd00) : 0;
        for (U k = 0; k < 0x20; k += 4) arena<U>(0x1fd00 + k)[0] = r.next();
        break;
    case 0xa431b0:
        for (U k = 0; k < 0xd0; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0xc0)[0] = r.range(0, 7) ? r.range(0, 6) : r.next();
        arena<U>(0x60)[0] = r.range(0, 7) ? A(0x100 + 0x28) : A(0x1f000);
        arena<U>(0x60)[1] = r.range(0, 5) ? (U[]){1, 2, 4, 8, 0x400}[r.range(0, 4)] : r.range(-3, 12);
        break;
    case 0x7f2e20:
        for (U k = 0; k < 0x140; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x100 + 0x13c)[0] = r.range(0, 7) ? r.range(0, 4) : r.next();
        arena<U>(0x1f040)[0] = A(0x1f100), arena<U>(0x1f10c)[0] = (U)(uintptr_t)h9zp_place;
        break;
    case 0x6b98d0:
        for (U k = 0; k < 0x60; k += 4) arena<U>(0x100 + k)[0] = r.range(0, 2) ? r.next() : r.range(-1000, 1000);
        arena<U>(0x60)[0] = r.range(0, 9) ? r.range(0, 24) : r.next(), arena<U>(0x60)[1] = r.next() & ~0xffu | r.range(0, 1);
        break;
    case 0x6e9ec0:
        for (U k = 0; k < 0x120; k += 4) arena<U>(0x100 + k)[0] = r.next();
        arena<U>(0x60)[0] = r.range(0, 4) ? A(0x1f000) : r.next(), arena<U>(0x60)[1] = r.range(0, 9) ? r.range(1, 23) : r.range(0, 0x40) - 8;
        break;
    case 0xc04bb0:
    case 0xc04d00: {
        for (U k = 0; k < 0x500; k += 4) arena<U>(0x100 + k)[0] = r.next();
        const U value = r.range(0, 3) == 0 ? 0 : r.range(0, 3) == 0 ? r.next() & ~0xffu : r.next();
        arena<U>(0x60)[0] = r.range(0, 9) ? r.range(0x13, at == 0xc04bb0 ? 0x41 : 0x3e) : r.range(0, 0x60), arena<U>(0x60)[1] = value;
        break;
    }
    }
}
static std::vector<std::pair<uint32_t, void *>> h9zp_stubs() {
    std::vector<std::pair<uint32_t, void *>> own = h9zo_stubs();
    for (const auto &s : std::initializer_list<std::pair<uint32_t, void *>>{
             {0xbd6b70, (void *)&h9zp_set2<0xbd6b70>}, {0xbd6b10, (void *)&h9zp_set1<0xbd6b10>}, {0xbd6aa0, (void *)&h9zp_set2<0xbd6aa0>}, {0x67a580, (void *)&h9zp_set1<0x67a580>}, {0x8cd5b0, (void *)&h9zp_set1<0x8cd5b0>},
             {0x6a8350, (void *)&h9zl_noted<0x6a8350, U, U, U>}, {0x6a7910, (void *)&h9zl_noted<0x6a7910, U, U>}, {0x6a8380, (void *)&h9zp_set1<0x6a8380>},
             {0x6bc8b0, (void *)&h9zp_got<0x6bc8b0>}, {0x6bc880, (void *)&h9zp_got<0x6bc880>}, {0x6bc8f0, (void *)&h9zp_got<0x6bc8f0>},
             {0x6bc850, (void *)&h9zp_got<0x6bc850>}, {0x6bc7f0, (void *)&h9zp_got<0x6bc7f0>}, {0x620470, (void *)h9zp_told},
             {0xaa3970, (void *)&h9zp_set1<0xaa3970>}, {0xaa4180, (void *)&h9zp_set1<0xaa4180>}, {0xaa3a40, (void *)&h9zp_set1<0xaa3a40>},
             {0xaa4ff0, (void *)&h9zp_got<0xaa4ff0>}, {0xaa53c0, (void *)&h9zp_set1<0xaa53c0>}, {0xaa3cd0, (void *)&h9zp_got<0xaa3cd0>},
             {0xaa3de0, (void *)&h9zp_got<0xaa3de0>}, {0x670910, (void *)&h9zp_set1<0x670910>},
             {0xa893b0, (void *)&h9zp_got<0xa893b0>}, {0x6a18b0, (void *)&h9d_made<0x6a18b0, U, U, U>}, {0x6a9e50, (void *)&h9zl_noted<0x6a9e50, U, U>},
             {0x4040f0, (void *)h9zp_looked_up}, {0xbd1880, (void *)h9c_ref_end}, {0xbcf850, (void *)h9c_widened}, {0xbcf7d0, (void *)h9c_wide_copy},
             {0xbd0490, (void *)h9c_none}, {0xcd23d0, (void *)h9h_number},
             {0x4a1880, (void *)&h9zp_maybe<0x4a1880>}, {0x4a18b0, (void *)&h9zp_maybe<0x4a18b0>}, {0xbb5160, (void *)&h9zp_described<0xbb5160>},
             {0xbb5190, (void *)&h9zp_described<0xbb5190>}, {0x67ab30, (void *)&h9zp_got<0x67ab30>}, {0x670730, (void *)&h9zp_set2<0x670730>},
             {0xbd1420, (void *)h9zp_name_set}, {0x49d5a0, (void *)&h9zp_set1<0x49d5a0>}, {0x49cd90, (void *)&h9zp_set1<0x49cd90>},
             {0x49d650, (void *)&h9zp_set1<0x49d650>}, {0x49d7d0, (void *)&h9zp_set1<0x49d7d0>}, {0x49d950, (void *)&h9zp_set1<0x49d950>},
             {0x49dad0, (void *)&h9zp_set1<0x49dad0>},
             {0xc50a80, (void *)&h9zp_set1<0xc50a80>}, {0xb982d0, (void *)&h9zl_noted<0xb982d0, U, U, U>}, {0x4c7140, (void *)&h9zp_got<0x4c7140>},
             {0x4c6a40, (void *)&h9zp_got<0x4c6a40>}, {0x4c5890, (void *)&h9zp_set2<0x4c5890>}, {0x7d6560, (void *)&h9zp_got<0x7d6560>},
             {0x773710, (void *)h9zp_car}, {0x71ea30, (void *)&h9zl_noted<0x71ea30, U, U, U>}, {0x71ea70, (void *)&h9zl_noted<0x71ea70, U, U, U>},
             {0x71eae0, (void *)&h9zl_noted<0x71eae0, U, U, U>}, {0x71eb50, (void *)&h9zl_noted<0x71eb50, U, U, U>},
             {0x71ebc0, (void *)&h9zl_noted<0x71ebc0, U, U, U>}, {0x631d30, (void *)h9zp_allowed_keeping_edx}, {0x632930, (void *)&h9zp_set1<0x632930>},
             {0x4a1800, (void *)&h9zp_maybe<0x4a1800>}, {0x4a1840, (void *)&h9zp_maybe<0x4a1840>}, {0xbb5130, (void *)&h9zp_at<0xbb5130, 0x1f5e0>},
             {0xbb4280, (void *)&h9zp_at<0xbb4280, 0x1f5f0>}, {0xbb3e70, (void *)&h9zp_at<0xbb3e70, 0x1f5c0>},
             {0x7a0000, (void *)&h9zp_got<0x7a0000>}, {0x79df20, (void *)&h9zp_got<0x79df20>}, {0x79df80, (void *)&h9zp_got<0x79df80>},
             {0x7a0030, (void *)&h9zp_set1<0x7a0030>}, {0x7a0180, (void *)&h9zp_got<0x7a0180>}, {0x7a02b0, (void *)&h9zp_got<0x7a02b0>},
             {0x79df50, (void *)&h9zp_got<0x79df50>}, {0x79dfb0, (void *)&h9zp_got<0x79dfb0>}, {0x7a03a0, (void *)&h9zp_got<0x7a03a0>},
             {0x7a0480, (void *)&h9zp_got<0x7a0480>},
             {0x40a090, (void *)h9zp_terrain}, {0x800860, (void *)&h9zp_got<0x800860>},
             {0x5d1d80, (void *)h9zp_look_for}, {0x981700, (void *)&h9zp_got<0x981700>}, {0x589440, (void *)&h9zp_got<0x589440>},
             {0x589180, (void *)&h9zp_got<0x589180>},
             {0x843900, (void *)h9zp_box_zero}, {0x843a30, (void *)h9zp_box_turn},
             {0x95df40, (void *)&h9zp_tri7<0x95df40>}, {0x95e160, (void *)&h9zp_tri7<0x95e160>}, {0x95dd10, (void *)h9zp_tri6},
             {0x7f0660, (void *)h9zp_grow}, {0x7eb8d0, (void *)h9zp_part_of}, {0x891920, (void *)&h9zp_maker<0x891920>},
             {0x891960, (void *)&h9zp_maker<0x891960>}, {0x8919a0, (void *)&h9zp_maker<0x8919a0>}, {0x8919e0, (void *)&h9zp_maker<0x8919e0>},
             {0x525a50, (void *)&h9zp_set1<0x525a50>}, {0x9ea300, (void *)&h9zp_got<0x9ea300>}, {0x4278b0, (void *)&h9zp_got<0x4278b0>},
             {0xa41870, (void *)&h9zp_set1<0xa41870>}, {0x797d70, (void *)&h9zp_chosen<0x797d70>}, {0x79eb70, (void *)&h9zp_chosen<0x79eb70>},
             {0x7e93d0, (void *)&h9zp_chosen<0x7e93d0>}, {0x755bf0, (void *)&h9zp_chosen<0x755bf0>}, {0x741280, (void *)&h9zp_chosen<0x741280>},
             {0x40da80, (void *)h9zp_camera}, {0x7b28f0, (void *)&h9zp_set1<0x7b28f0>}})
        own.push_back(s);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZP(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zp_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zp_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZP(0xc04d00, 0, 2), H9ZP(0x8d0170, 0, 1), H9ZP(0xc04bb0, 0, 1), H9ZP(0x6e9ec0, 0, 2), H9ZP(0x6b98d0, 0, 2), H9ZP(0x8db980, 0, 1), H9ZP(0x7f92c0, 0, 1), H9ZP(0xaa5400, 0, 2), H9ZP(0x555420, 0, 2), H9ZP(0xa8ab50, 0, 1), H9ZP(0x5f9660, 0, 3), H9ZP(0x543730, 0, 4), H9ZP(0xbbee40, 0, 2), H9ZP(0x4cb940, 0, 1), H9ZP(0x584ce0, 0, 1), H9ZP(0x584bb0, 0, 2), H9ZP(0x871f20, 0, 1), H9ZP(0x49dc50, 0, 2), H9ZP(0xc57e40, 0, 1), H9ZP(0xb98420, 0, 4), H9ZP(0x4c7a90, 0, 1), H9ZP(0x7e2180, 0, 0),
                              H9ZP(0x720f70, 0, 3), H9ZP(0xb4cdc0, 0, 1), H9ZP(0x632ef0, 0, 1), H9ZP(0x555740, 0, 1), H9ZP(0x555520, 0, 2), H9ZP(0x871cb0, 0, 2), H9ZP(0x7a0860, 0, 1), H9ZP(0xc5c060, 0, 0), H9ZP(0xc5bec0, 0, 0), H9ZP(0x71da80, 0, 4), H9ZP(0x58a400, 0, 2), H9ZP(0xa065f0, 0, 1), H9ZP(0x8470f0, 0, 7), H9ZP(0x95b6b0, 0, 6), H9ZP(0x7f1ed0, 0, 1), H9ZP(0x89caf0, 0, 4), H9ZP(0x5d1270, 0, 1), H9ZP(0x525fc0, 0, 0), H9ZP(0x9eade0, 0, 0), H9ZP(0xa431b0, 0, 2), H9ZP(0x7f2e20, 0, 0)};
#undef H9ZP
        const std::vector<Stub> own = h9zp_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (s.first != c.at && std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zp_all);
            quick(t);
        }
    }
#endif
