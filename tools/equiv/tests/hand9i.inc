// Hand-written batch 9i (forever/src/rewrite/hand9i.cpp): more windows made whole, set up and run as hand9h.inc's are. What each
// needs besides its window is at 0x7800 to 0x9000; what the stand-ins give comes after that.
#if EQUIV_PART == 1
// any control, named or not, with sides no float keeps exactly when they are added up
static void h9i_window(U *self) {
    h9d_window(self);
    self[0] = (U)(uintptr_t)g_h9h_calls, self[0x94 / 4] = dev_next();
    for (int k = 0; k < 4; k++) ((float *)self)[0x7c / 4 + k] = h9g_number();
}
template <uint32_t TAG, class... A> static U *__thiscall h9i_made(U *self, U a, H9cText **name, A... more) {
    h6_note<TAG>((U)(uintptr_t)self, a, more...);
    if (name) h9c_note(TAG, *name);
    h9i_window(self);
    return self;
}
static U *__thiscall h9i_list(U *self, U a, H9cText **name) { h9i_made<0x69f710>(self, a, name), h9d_listed(self); return self; }
static U *__thiscall h9i_text(U *self, U a, H9cText **name, U how) {
    h9i_made<0x6ab2a0, U>(self, a, name, how);
    self[0x114 / 4] = (U)(uintptr_t)h9c_new(true);
    return self;
}
static U *__thiscall h9i_label(U *self, U a, U b, const U *found, U c) { h9f_label(self, a, b, found, c), h9i_window(self); return self; }
static U *__thiscall h9i_money(U *self, U a, H9cText **name, U on) {   // (with the flags its box turns on)
    h9i_made<0x6ea0f0, U>(self, a, name, on);
    self[0x13c / 4] = (U)(uintptr_t)dev_take(0x10);
    *(U *)(uintptr_t)self[0x13c / 4] = dev_next();
    return self;
}
static U *__thiscall h9i_animal(U *self, U a, U b, U c, H9fReference ref, U how) {   // (as h9f_shown)
    const U place = (U)(uintptr_t)&ref.next;
    U *const list = (U *)(uintptr_t)ref.before;
    for (U v : {h6_at(self), a, b, c, ref.calls, ref.handle, (U)(ref.owner == (U)(uintptr_t)&ref), (U)(list[0] == place), (U)(((U *)(uintptr_t)ref.next)[1] == place), how})
        dev_note(0xb80020, v);
    list[0] = ref.next, ((U *)(uintptr_t)ref.next)[1] = ref.before;
    h9i_window(self);
    return self;
}
struct H9iKindReference { H9fReference to; U as_kind; uint8_t looked; };
static void __thiscall h9i_refer(H9iKindReference *to, const H9iKindReference *from) {
    for (U v : {h6_at(to), from->to.calls, from->to.handle, (U)(from->to.owner == (U)(uintptr_t)from), from->as_kind, (U)from->looked}) dev_note(0x44e540, v);
    to->looked = dev_next() & 1, to->as_kind = (U)(uintptr_t)arena<void>(0x8100);
}
static void __thiscall h9i_let_go(H9iKindReference *ref) {
    dev_note(0x40f730, (U)(((U *)(uintptr_t)ref->to.next)[1] == (U)(uintptr_t)&ref->to.next));
    ((U *)(uintptr_t)ref->to.before)[0] = ref->to.next, ((U *)(uintptr_t)ref->to.next)[1] = ref->to.before;
}
// a text given back in the place given for it
template <uint32_t TAG, class... A> static H9cText **__thiscall h9i_called(void *self, H9cText **out, A... a) {
    h6_note<TAG>((U)(uintptr_t)self, a...);
    *out = h9c_new(true);
    return out;
}
// what is there or isn't, from its calls: noted, at random
template <uint32_t TAG, uint32_t AT, class... A> static void *__thiscall h9i_maybe(void *self, A... a) {
    h6_note<TAG>((U)(uintptr_t)self, a...);
    return dev_next() % 3 ? arena<void>(AT) : nullptr;
}
template <uint32_t TAG, class... A> static U __thiscall h9i_number(void *self, A... a) { h6_note<TAG>((U)(uintptr_t)self, a...); return dev_next(); }
static void *__thiscall h9i_challenge(void *self, U k) {
    h6_note<0x6c8160>((U)(uintptr_t)self, k);
    if (dev_next() % 4 == 0) return nullptr;
    U *c = (U *)dev_take(0x50);
    c[0x44 / 4] = dev_next() % 4;
    return c;
}
static const uint8_t *__thiscall h9i_vip(void *self, U k) { h6_note<0x7fa730>((U)(uintptr_t)self, k); return (const uint8_t *)(uintptr_t)arena<U>(0x7880)[k]; }
static void __thiscall h9i_rewards(U *self, U a) { h6_note<0x6ef4f0>((U)(uintptr_t)self, a); *(U *)0x13060fc = (U)(uintptr_t)self; }
static void *__cdecl h9i_scenario() { dev_note(0x708520, 0); return arena<void>(0x7900); }
static void *__cdecl h9i_pictures() { dev_note(0x477680, 0); return arena<void>(0x7800); }
static void *__cdecl h9i_kept_object() { dev_note(0x805750, 0); return arena<void>(0x1780); }
static void __thiscall h9i_joints(U *self, U n) {
    h6_note<0x57fe10>((U)(uintptr_t)self, n);
    self[0] = (U)(uintptr_t)dev_take(0x30), self[1] = dev_next() % (n + 1);
}
static void *__thiscall h9i_logo(U *self, U a, H9cText **name, const U *picture, U how) {
    h6_note<0x69a4d0>((U)(uintptr_t)self, a, (U)(uintptr_t)name, picture[3], how);
    h9i_window(self);
    return self;
}
static void *__cdecl h9i_alloc(uint32_t size) {   // (the two kinds of window made in place here are whole)
    void *const p = h6_alloc(size);
    if (size == 0x584 || size == 0x14c) arena<U>(0x2c)[0] += size - 0xf0 & ~15u;
    return p;
}
static void *__thiscall h9i_maker(void *self) { dev_note(0x98a670, h6_at(self)); return arena<U>(0x7ff0)[0] ? arena<void>(0x7c00) : nullptr; }   // (the same each time)
static void *__thiscall h9i_display_name(void *self) { dev_note(0x98da70, h6_at(self)); return arena<void>(0x7e00); }
static void *__thiscall h9i_call_at(U *self, U a) { h6_note<0xec>((U)(uintptr_t)self, a); return nullptr; }
static float *__thiscall h9i_middle(void *self, float *to, const U *of) {
    h6_note<0xa455d0>((U)(uintptr_t)self, of[0], of[1]);
    to[0] = h9g_number(), to[1] = h9g_number();
    return to;
}
static void __thiscall h9i_round(void *self, const U *found, U how) {
    const U at = (U)(uintptr_t)found;
    h6_note<0x6b0230>((U)(uintptr_t)self, at > 0x12f0000 && at < 0x1400000 ? at : found[2], how);
}
static U __fastcall h9i_land(U a, U b) { dev_note(0xaadee0, a), dev_note(0xaadee0, b & 0xff); return dev_next(); }
static void *__thiscall h9i_ids(U *self, const char *file, U line, U a, void *on, const U *first, const U *last) {
    h9c_note(0x6b2ff0, file);
    for (U v : {h6_at(self), line, a, h6_at(on), first[0], last[0]}) dev_note(0x6b2ff0, v);
    return self;
}
static U __fastcall h9i_is_kind(U k) { dev_note(0x9846f0, k); return dev_next() & 0xffffff01u; }
template <uint32_t TAG> static U *__fastcall h9i_kind_picture(U *ref, U k) { dev_note(TAG, k); return h9d_pictured(ref); }
static void __fastcall h9i_nothing_chosen(void *self, U how) { dev_note(0x981a10, h6_at(self)), dev_note(0x981a10, how & 0xff); }
static void __thiscall h9i_chosen(U *self) {
    dev_note(0x97e200, h6_at(self));
    self[0xd8 / 4] = dev_next() % 2 ? (U)(uintptr_t)arena<void>(0x7900) : 0;
}
static void __thiscall h9i_room_for(U *self) {   // (what its third line says, or nothing)
    dev_note(0x57d170, h6_at(self));
    ((H9cText *)(uintptr_t)((U *)(uintptr_t)self[0x108 / 4])[0x114 / 4])->length = dev_next() % 3;
}
static void *__thiscall h9i_object_kinds(void *self) { dev_note(4, h6_at(self)); return dev_next() % 5 ? arena<void>(0x8700) : nullptr; }
static void *__thiscall h9i_always_kinds(void *self) { dev_note(4, h6_at(self)); return arena<void>(0x8700); }
static void *g_h9i_object[70], *g_h9i_animal[70];
static const char *h9i_chars(U at, Rng &r) {   // (16-bit letters, at a place of 0x20)
    const int n = r.range(0, 6);
    for (int k = 0; k <= n; k++) arena<uint16_t>(at)[k] = k < n ? (uint16_t)r.range('a', 'z') : 0;
    return arena<char>(at);
}
static U h9i_held(U at, Rng &r) {   // a text of 0x30, held by someone
    U *t = arena<U>(at);
    t[0] = r.range(1, 2), t[1] = r.range(0, 6), t[2] = 8, t[3] = (U)(uintptr_t)arena<void>(at + 0x10);
    for (U k = 0; k <= t[1]; k++) arena<uint16_t>(at + 0x10)[k] = k < t[1] ? (uint16_t)r.range('a', 'z') : 0;
    return (U)(uintptr_t)t;
}
static std::vector<uint32_t> h9i_globals() {
    std::vector<uint32_t> v = {
        0x12f83f0, 0x10ec9e8, 0x130ac24, 0x130ac28, 0x1306194, 0x1303f34, 0x12ffa68, 0x12fe93c, 0x130abd8, 0x1300328, 0x1305f4c, 0x13060fc, 0x1103b9c, 0x1305e20, 0x1305e3c,
        0x10ef3cc, 0x12f87c4, 0x10f0e0c, 0x1342708, 0x10f2190, 0x10f24fc, 0x10f2500, 0x10edcd0, 0x10f24d4, 0x10f24dc, 0x10f24e8, 0x10f24e0, 0x10f24ec, 0x10f255c, 0x10f2564,
        0x10eeab0, 0x10f0ca0, 0x1303930, 0xf516dc, 0x12fab34, 0x12fb090, 0x13038dc, 0x1106c54, 0x12f5544, 0x12f54e0, 0x13ce968, 0x10f2900,
        0x13016bc, 0x12fdb90, 0x12fcc24, 0x1301b70, 0x12fbd7c, 0x1302a34, 0x13050d0, 0x12fc86c, 0x130308c, 0x12fb724, 0x1303188, 0x12f88a4, 0x1301668, 0x1301940, 0x12f91b8,
        0x12fbc48, 0x1304a94, 0x13003d0, 0x12f8fa4, 0x1304a78, 0x12ffffc,
        0x1305ee4, 0x1305f34, 0x130610c, 0x1306114, 0x13060d8, 0x12f53bc, 0x134143c, 0x1341378, 0x1305e48, 0x13414a0, 0x13cdfa0, 0x13cdff8, 0x1341294, 0x1342968, 0x1306a80,
        0x12f4fa8, 0x12f4fa4, 0x12f80b4, 0x12f53ac, 0x13ce6bc};
    for (U k = 0; k < 64; k++) v.push_back(0x10ef4d0 + 4 * k);
    return v;
}
static const std::vector<uint32_t> h9i_all = h9i_globals();
static void h9i_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    auto R = [&r](uint32_t o, float lo, float hi) { *arena<float>(o) = r.real(lo, hi); };
    h9h_set_up(r, at, scope, {});
    for (U o = 0x7800; o < 0x9000; o += 4) arena<U>(o)[0] = r.next();
    arena<U>(0x2c)[0] = 0x9000;
    g_h9h_calls[0xec / 4] = (void *)h9i_call_at, g_h9h_calls[0x10c / 4] = (void *)&h6t<0x10c>;
    g_h9i_object[1] = (void *)h9i_object_kinds, g_h9i_object[5] = (void *)&h9i_number<0x14, U>, g_h9i_object[0x4c / 4] = (void *)&h9i_maybe<0x4c, 0x7900>;
    g_h9i_object[0x60 / 4] = (void *)&h9i_number<0x60>, g_h9i_object[0x104 / 4] = (void *)&h9i_called<0x104>;
    g_h9i_animal[1] = (void *)h9i_always_kinds, g_h9i_animal[0] = (void *)&h9i_called<0xb8>;
    const U object = (U)(uintptr_t)g_h9i_object;
    U *self = arena<U>(0x100), *a = arena<U>(0x60);
    h9h_give(0x1103b9c, r.range(0, 1)), h9h_give(0x1306194, r.range(0, 1) ? A(0x7a00) : 0), h9h_give(0x1106c54, r.range(0, 1) ? A(0x7b00) : 0);
    for (U g : {0x10ec9e8, 0x10ef3cc, 0x12f87c4, 0x10f0e0c, 0x10f255c, 0x10f2564, 0x10f24d4, 0x10f24dc, 0x10f24e8, 0x10f24e0, 0x10f0ca0, 0x1303930, 0xf516dc, 0x12fab34, 0x12fb090,
                0x13038dc, 0x10eeab0, 0x10f2190, 0x10f2900, 0x1300328, 0x1305e20, 0x130ac28})
        h9h_give(g, r.next());
    // a text kept in one of the window's parts (which overlap here: the text is past what is used of the next one)
    const auto part_text = [&](U part, U offset, U place) { arena<U>(0x4000 + (part - 0xd4) / 4 * 0x100 + offset)[0] = h9i_held(place, r); };
    // a table of kinds at 0x8700, each where in the object its part is
    const auto kinds = [&](std::initializer_list<std::pair<U, U>> known) {
        arena<U>(0x8700)[5] = A(0x8720), arena<U>(0x8700)[6] = r.range(0, 5) ? 4 : r.range(0, 4);
        U n = 0;
        for (const auto &k : known) {
            h9h_give(k.first, n), arena<U>(0x8720)[n] = r.range(0, 7) ? A(0x8740 + 0x20 * n) : 0;
            arena<U>(0x8740 + 0x20 * n++)[4] = k.second;
        }
    };
    switch (at) {
    case 0x6d3b00:
        a[2] = A(0x7800), arena<uint8_t>(0x7854)[0] = r.range(0, 1);
        if (r.range(0, 1)) arena<U>(0x7870)[0] = (arena<U>(0x7870)[0] & ~0x1c0) | 0x40;
        for (U k = 0; k < 16; k++) {
            h9h_give(0x10ef4d0 + 0x10 * k, r.range(0, 2) ? 0x1000 * r.range(0, 8) : 0x5000);
            for (U i = 1; i < 4; i++) h9h_real(0x10ef4d0 + 0x10 * k + 4 * i, r, -100, 1000);
        }
        break;
    case 0x6d4c10:
        a[2] = A(0x7800), arena<U>(0x7800)[0] = object, arena<U>(0x7860)[0] = r.range(-2, 3);
        h9h_give(0x12ffa68, r.range(0, 3) ? (U)(uintptr_t)h9i_chars(0x7a00, r) : 0), h9h_give(0x1303f34, r.range(0, 3) ? (U)(uintptr_t)h9i_chars(0x7a20, r) : 0);
        break;
    case 0x6f2d40: {
        a[2] = A(0x7a00);
        U *vips = arena<U>(0x7800);
        vips[0] = r.range(0, 8), vips[2] = 0;
        for (U k = 0; k < 8; k++) {
            arena<U>(0x7880)[k] = r.range(0, 3) ? A(0x7c00 + 0x20 * k) : 0;
            arena<U>(0x7c00 + 0x20 * k)[7] = r.range(0, 4) ? (U)(uintptr_t)h9i_chars(0x7e00 + 0x20 * k, r) : 0;
            vips[2] += k < vips[0] && arena<U>(0x7880)[k];
        }
        arena<uint8_t>(0x7a6c)[0] = r.range(0, 8);
        h9h_give(0x130abd8, A(0x7800)), h9h_give(0x1306114, A(0x1dc0));
        break;
    }
    case 0x6ebed0: h9h_give(0x1305f4c, r.range(0, 12)), h9h_give(0x13060fc, r.range(0, 1) ? A(0x7c00) : 0); break;
    case 0x5802b0: a[2] = A(0x7800); break;
    case 0x9b8b40:
        arena<U>(0x78a8)[0] = A(0x7900), arena<U>(0x78b8)[0] = r.range(0, 8);
        for (U k = 0; k < 8; k++) arena<U>(0x7900)[k] = A(0x7940 + 4 * k), arena<U>(0x7940)[k] = h9i_held(0x7a00 + 0x30 * k, r);
        break;
    case 0x996790:
        a[2] = A(0x7800), a[3] = A(0x7a00), arena<U>(0x7ff0)[0] = r.range(0, 1);
        arena<U>(0x78e8)[0] = A(0x7980), arena<U>(0x7980)[0] = arena<U>(0x7980)[1] = A(r.range(0, 1) ? 0x7980 : 0x7988);
        arena<U>(0x7988)[0] = arena<U>(0x7988)[1] = A(0x7980);
        arena<U>(0x78f0)[0] = A(0x1000);
        arena<U>(0x7aec)[0] = h9i_held(0x7b00, r), arena<U>(0x7c00 + 0xb0)[0] = h9i_held(0x7d00, r), arena<U>(0x7e00)[0] = h9i_held(0x7e10, r);
        if (!r.range(0, 7)) a[3] = 0, h9h_give(0x1103b9c, 0);
        break;
    case 0x6cd960: self[0x3c / 4] = r.range(0, 1) ? A(0x1000) : 0; break;
    case 0x606960:
        part_text(0x114, 0x114, 0x7800);
        arena<U>(0x4000 + (0x118 - 0xd4) / 4 * 0x100 + 0x2cc)[0] = A(0x7900);
        for (U k = 0; k < 4; k++) arena<U>(0x7900)[k] = h9i_held(0x7a00 + 0x30 * k, r);
        break;
    case 0x747fe0: for (U o = 0xdc; o <= 0xfc; o += 4) if (o != 0xec && !r.range(0, 3)) self[o / 4] = 0; break;
    case 0xa957a0:
        h9h_give(0x1342708, r.range(0, 4) ? A(0x7800) : 0), arena<U>(0x7800)[0] = r.range(0, 4) ? A(0x7810) : 0, arena<uint8_t>(0x78b4)[0] = r.range(0, 1);
        h9h_give(0x10f24fc, r.next() & ~2 | (r.range(0, 1) ? 2 : 0)), h9h_give(0x10f2500, r.range(0, 4)), h9h_give(0x10edcd0, r.range(0, 1));
        for (U g : {0x13016bc, 0x12fdb90, 0x12fcc24, 0x1301b70, 0x12fbd7c, 0x1302a34, 0x13050d0, 0x12fc86c, 0x130308c, 0x12fb724, 0x1303188, 0x12f88a4, 0x1301668, 0x1301940,
                    0x12f91b8, 0x12fbc48, 0x1304a94, 0x13003d0, 0x12f8fa4, 0x1304a78, 0x12ffffc})
            h9h_give(g, r.next());
        break;
    case 0xaa2650:
        a[3] = A(0x7a00), h9h_real(0x10f24ec, r, -5, 50);
        R(0x7860, -3, 60), R(0x7864, -100, 2000), arena<U>(0x78b8)[0] = r.range(0, 1);
        if (!r.range(0, 4)) *arena<float>(0x7860) = (float)r.range(0, 9), *arena<float>(0x7864) = 60.0f * r.range(0, 9);
        break;
    case 0x97e520:
        arena<U>(0x1200)[4] = A(0x7a00), arena<U>(0x1200)[5] = r.range(0, 5), arena<U>(0x7a04)[0] = A(0x1000);
        for (U k = 0; k < 6; k++) arena<U>(0x7a00 + 0x4c * k)[0] = A(0x7c00 + 8 * k), arena<U>(0x7c00)[2 * k + 1] = r.range(0, 2) ? r.next() | 1 : 0;
        arena<U>(0x7a00 - 0x100 + 0x104)[0] = A(0x1000);
        break;
    case 0x4b8760: for (U o : {0x100, 0x104}) if (r.range(0, 1)) self[o / 4] = 0; break;
    case 0xa56cc0:
        a[2] = h9i_held(0x7a00, r), a[3] = A(0x7800);
        arena<U>(0x78e0)[0] = A(0x7980), arena<U>(0x7980)[0] = arena<U>(0x7980)[1] = A(r.range(0, 1) ? 0x7980 : 0x7988);
        arena<U>(0x7988)[0] = arena<U>(0x7988)[1] = A(0x7980);
        arena<U>(0x78fc)[0] = A(0x1000);
        break;
    case 0x78a960: h9h_give(0x12fe93c, r.range(0, 3) ? (U)(uintptr_t)h9i_chars(0x7c00, r) : 0); break;
    case 0x4e4db0: h9h_give(0x12f4fa4, A(0x1dc0)); break;
    case 0x65c1a0:
        a[2] = r.range(1, 12), a[3] = A(0x7800), arena<U>(0x7800)[0] = object, arena<U>(0x7824)[0] = A(0x7900);
        for (U k = 0; k < 12; k++) arena<uint8_t>(0x7900)[k] = r.range(0, 1);
        break;
    case 0x658620: part_text(0x14c, 0x124, 0x7800), part_text(0x150, 0x124, 0x7900); break;
    case 0x57e180:
        a[3] = A(0x7800), arena<U>(0x7800)[0] = object, arena<U>(0x7840)[0] = object;
        kinds({{0x12f5544, 0x400}, {0x12f54e0, 0x40}});
        arena<uint8_t>(0x7c00 + 0x378)[0] = r.range(0, 1), arena<U>(0x7c00 + 0x364)[0] = A(0x8100);
        arena<U>(0x810c)[0] = r.range(0, 5) ? A(0x8200) : 0, arena<U>(0x8200)[0] = object;
        break;
    case 0xb097d0:
        a[3] = A(0x7800);
        arena<U>(0x1780)[8] = A(0x17c0), arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17c0);
        if (r.range(0, 1)) arena<U>(0x17c0)[0] = arena<U>(0x17c0)[1] = A(0x17d0), arena<U>(0x17d0)[0] = arena<U>(0x17d0)[1] = A(0x17c0);
        arena<U>(0x178c)[0] = A(0x8000), arena<U>(0x8000)[0] = (U)(uintptr_t)g_h9i_animal;
        arena<U>(0x8700)[5] = A(0x8720), arena<U>(0x8700)[6] = 3;
        for (U k = 0; k < 3; k++) arena<U>(0x8720)[k] = A(0x8740 + 0x20 * k), arena<U>(0x8740 + 0x20 * k)[4] = 0x100 * k;
        h9h_give(0x13ce968, r.range(0, 2));
        for (U k = 0; k < 3; k++) arena<U>(0x80b8 + 0x100 * k)[0] = (U)(uintptr_t)g_h9i_animal;
        break;
    }
}
static Result h9i_run(void *fn, U at, int arguments) {
    if (arguments < 5) return h9h_run(fn, at, arguments, h9i_all);
    const U *n = arena<U>(0x3000), *a = arena<U>(0x60);
    for (U k = 0; k < n[0]; k++) *(U *)(uintptr_t)n[1 + 2 * k] = n[2 + 2 * k];
    const U got = ((U(__thiscall *)(void *, U, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3], a[4]);
    U sum = 0;
    for (U g : h9i_all) sum = sum * 31 + *(U *)(uintptr_t)g;
    return Result{got, (long double)sum};
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9I(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9i_set_up(r, AT, SCOPE); }, [](void *fn) { return h9i_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {
            H9I(0x6d3b00, 0x1305ee4, 3), H9I(0x6d4c10, 0x1305f34, 3), H9I(0x6f2d40, 0x130610c, 3), H9I(0x6ebed0, 0x13060d8, 4), H9I(0x5802b0, 0x12f53bc, 3),
            H9I(0x9b8b40, 0x134143c, 2), H9I(0x996790, 0x1341378, 4), H9I(0x6cd960, 0x1305e48, 2), H9I(0x606960, 0, 0), H9I(0x9c3b50, 0x13414a0, 2), H9I(0x747fe0, 0, 0),
            H9I(0xa957a0, 0x13cdfa0, 4), H9I(0xaa2650, 0x13cdff8, 4), H9I(0x97e520, 0x1341294, 2), H9I(0x4b8760, 0, 0), H9I(0xa56cc0, 0x1342968, 4), H9I(0x78a960, 0x1306a80, 2),
            H9I(0x4e4db0, 0x12f4fa8, 2), H9I(0x65c1a0, 0x12f80b4, 4), H9I(0x658620, 0, 0), H9I(0x57e180, 0x12f53ac, 5), H9I(0xb097d0, 0x13ce6bc, 4)};
#undef H9I
#define SAME(AT, ...) Stub{AT, (void *)&h6t<AT __VA_OPT__(, ) __VA_ARGS__>}
#define MADE(AT, ...) Stub{AT, (void *)&h9i_made<AT __VA_OPT__(, ) __VA_ARGS__>}
        const std::vector<Stub> own = {
            MADE(0x6d4c10, U), MADE(0x6d4920, U), MADE(0x67dac0, U), MADE(0x63b780, U), MADE(0x63a3a0, U), MADE(0x6af7e0), MADE(0x6abd90), MADE(0x6a8d00, U), MADE(0x67be80, U, U),
            MADE(0x6846f0, U, U), MADE(0x6a07e0, U), MADE(0x69a280, U, U), MADE(0x6ea360), MADE(0x67f3b0), MADE(0x6a3540, U, U), MADE(0x9965e0, U, U), MADE(0xa94a30, U, U),
            MADE(0x97d9b0), MADE(0x6a1b50, U), MADE(0x63ffd0, U), MADE(0x5facf0, U), MADE(0x6a43e0, U), MADE(0x6452f0, U, U, U, U),
            {0x69f710, (void *)h9i_list}, {0x6ab2a0, (void *)h9i_text}, {0x6ab4e0, (void *)h9i_label}, {0x6ea0f0, (void *)h9i_money}, {0xb80020, (void *)h9i_animal},
            {0x69a4d0, (void *)h9i_logo}, {0x44e540, (void *)h9i_refer}, {0x40f730, (void *)h9i_let_go}, {0x805700, (void *)h9f_handle}, {0x805750, (void *)h9i_kept_object},
            {0xbd01c0, (void *)h9c_narrowed}, {0x403ce0, (void *)h9d_numbered}, {0x41cab0, (void *)h9d_picture_text}, {0x453630, (void *)h9d_language},
            {0x6f07f0, (void *)&h9i_called<0x6f07f0, U>}, {0x672350, (void *)&h9i_called<0x672350, U>}, {0x6722d0, (void *)h9f_theme}, {0x8839b0, (void *)h9f_themes},
            {0x98a670, (void *)h9i_maker}, {0x6abbd0, (void *)&h9g_point<0x6abbd0>}, {0x69f370, (void *)&h9g_point<0x69f370>}, {0xbcdfc0, (void *)h9i_alloc}, {0x98da70, (void *)h9i_display_name}, {0xa7c440, (void *)&h9i_maybe<0xa7c440, 0x7800>},
            {0x6c8160, (void *)h9i_challenge}, {0x7fa730, (void *)h9i_vip}, {0x6ef4f0, (void *)h9i_rewards}, {0x708520, (void *)h9i_scenario}, {0x477680, (void *)h9i_pictures},
            {0x57fe10, (void *)h9i_joints}, {0xa455d0, (void *)h9i_middle}, {0xa45310, (void *)&h9g_point<0xa45310, U, U>}, {0xa457a0, (void *)&h9g_point<0xa457a0, U, U, U>},
            {0xa45700, (void *)&h9g_point<0xa45700, U, U>}, {0x65bc10, (void *)&h9g_point<0x65bc10>}, {0x6adcc0, (void *)&h9g_point<0x6adcc0, U>}, {0x6b0230, (void *)h9i_round},
            {0xa85490, (void *)&h9i_number<0xa85490>}, {0xaadee0, (void *)h9i_land}, {0x4414d0, (void *)&h9i_number<0x4414d0>}, {0x5a7240, (void *)&h9i_number<0x5a7240>},
            {0xbd1940, (void *)h9d_id}, {0x6b2ff0, (void *)h9i_ids}, {0x9846f0, (void *)h9i_is_kind}, {0x984ba0, (void *)&h9i_kind_picture<0x984ba0>},
            {0x984d30, (void *)&h9i_kind_picture<0x984d30>}, {0x984ec0, (void *)&h9i_kind_picture<0x984ec0>}, {0x981a10, (void *)h9i_nothing_chosen}, {0x97e200, (void *)h9i_chosen},
            {0x57d170, (void *)h9i_room_for}, {0x440fd0, (void *)h9g_mode}, {0x444090, (void *)h9h_clock}, {0xbd14e0, (void *)h9h_tooltip}, {0x41cb90, (void *)h9d_picture},
            {0x6b1640, (void *)h9f_put}, {0xbe7450, (void *)&h9d_rect<0xbe7450>}, {0x67bb20, (void *)&h9h_c_text<0x67bb20>}, {0x67b4f0, (void *)&h9d_text<0x67b4f0>},
            {0x6ae070, (void *)h9f_tells},
            SAME(0x67b710, U, U, U, U, U, U, U), SAME(0x67b800, U, U), SAME(0x67b4b0, U, U), SAME(0x67a7a0, U), SAME(0x67a580, U), SAME(0x67a8c0, U), SAME(0x67a8a0, U), SAME(0x67b3c0, U, U),
            SAME(0x6b0990), SAME(0x6a3e90), SAME(0xcd2b30, U), SAME(0x4535c0), SAME(0x6a82d0, U, U, U), SAME(0x6a7920, U, U), SAME(0x6a8300, U), SAME(0x6a2b80, U, U), SAME(0x6a3120, U),
            SAME(0x6e9ec0, U, U), SAME(0x6aba30), SAME(0x6eb470), SAME(0x581220), SAME(0x7fade0, U, U), SAME(0x6ccf70), SAME(0xa84d20, U, U), SAME(0x97cd00, U), SAME(0x97dc80),
            SAME(0x97c630), SAME(0x63aab0), SAME(0x59ab30, U), SAME(0x57ca10), SAME(0x644e90, U), SAME(0x57ce30, U)};
#undef SAME
#undef MADE
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;
            for (const Stub &s : own)
                if (s.first != c.at) stubs.push_back(s);
            for (const Stub &s : h9f_stubs())
                if (std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9i_all);
            quick(t);
        }
    }
#endif
