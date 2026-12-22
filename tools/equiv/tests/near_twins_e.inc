// Functions in several nearly equal versions, the fifth lot (forever/src/rewrite/near_twins_e.cpp), on what the files before have.
#if EQUIV_PART == 1
static float ne_real(U bits) { return (float)(int32_t)bits * 1.1e-9f; }
static const float *__fastcall ne_between(U *to, const U *from, const U *end, U part) {
    dev_note(0xc5a1f0, h6_at(from)), dev_note(0xc5a1f0, h6_at(end)), dev_note(0xc5a1f0, part);
    float *const given = dev_next() & 1 ? (float *)to : arena<float>(0x1f00);
    for (int i = 0; i < 4; i++) given[i] = ne_real(dev_next());
    return given;
}
static void __thiscall ne_turned(float *own, const U *by) { h6_note<0xbee460>((U)(uintptr_t)own, by[0], by[1], by[2]); for (int i = 0; i < 11; i++) own[i] = ne_real(dev_next()); }
// bones: things 0 to 4 in a line of any length, the first only the start; what they give the skin at 0x1c800
static void ne_skeleton(Rng &r, bool may_have_none) {
    const int n = r.range(0, 4);
    ic_self(8) = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0xc) = may_have_none ? (U)r.range(0, 3) : r.next(), ic_self(0x10) = ic_p(0x1c000);
    for (int k = 0; k < 5; k++) {
        *arena<U>(0x1c000 + k * 4) = ic_p(ic_part_at(k));
        for (U f = 0x10; f < 0x50; f += 4) ic_part(k, f) = 0, *(float *)&ic_part(k, f) = nt_real(r);
        for (U f = 0x80; f < 0x180; f += 4) *(float *)&ic_part(k, f) = nt_real(r);
        ic_part(k, 0x50) = r.range(0, 5) ? r.next() : r.next() & ~0x23u;
        ic_part(k, 0x54) = ic_p(ic_part_at(r.range(0, k ? k - 1 : 0))), ic_part(k, 0x58) = k < n ? ic_p(ic_part_at(k + 1)) : 0, ic_part(k, 0x64) = ic_p(0x1c800 + k * 0x40);
        for (U f : {0x130u, 0x170u}) *(float *)&ic_part(k, f) = r.range(0, 3) ? (float)r.range(0, 9) * 0.13f : 1.0f;
        for (int i = 0; i < 16; i++) arena<float>(0x1c800 + k * 0x40)[i] = nt_real(r);
    }
    const int vertices = r.range(0, 4), pointers = r.range(0, 3);
    ic_self(0x18) = ic_p(0x1c100), ic_self(0x20) = (U)vertices, ic_self(0x24) = ic_p(0x1c400), ic_self(0x2c) = (U)pointers;
    for (int v = 0; v < 5; v++) {
        U *const at = arena<U>(0x1c100 + v * 0x50);
        for (int i = 0; i < 20; i++) ((float *)at)[i] = nt_real(r);
        for (int i = 5; i < 20; i += 2) at[i] = (U)r.range(0, 4);
        at[4] = (U)(v == vertices - 1 ? r.range(-1, 8) : r.range(-2, 4));
    }
    for (int i = 20; i < 40; i += 2) arena<float>(0x1c100 + (vertices ? vertices - 1 : 0) * 0x50)[i] = nt_real(r), arena<U>(0x1c100 + (vertices ? vertices - 1 : 0) * 0x50)[i + 1] = (U)r.range(0, 4);
    for (int p = 0; p < 3; p++) { for (int i = 0; i < 12; i++) arena<float>(0x1c400 + p * 0x30)[i] = nt_real(r); *arena<U>(0x1c410 + p * 0x30) = (U)r.range(0, 4); }
}
static void ne_card(Rng &r, int size, U shares, U bones = 0x18) {   // eight bones; up to four runs
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x1c000), a[1] = ic_p(0x1c200), ((float *)a)[2] = r.range(0, 3) ? (float)r.range(0, 100) * 0.0101f : nt_real(r), a[3] = ic_p(0x1c210), a[4] = ic_p(0x1c220), a[5] = ic_p(0x1c400), a[6] = ic_p(0x1d000);
    for (int i = 0; i < 128; i++) arena<float>(0x1c000)[i] = nt_real(r);
    for (int i = 0; i < 8; i++) arena<float>(0x1c200)[i] = nt_real(r);
    uint16_t *w = arena<uint16_t>(0x1c220);
    *w++ = (uint16_t)size, *w++ = (uint16_t)((bones > 0x18 ? 0x30 : 0x24) + r.range(0, 1) * 4), *w++ = (uint16_t)r.next();
    int in = 0;
    for (int n = r.range(0, 4); n--;) {
        if (r.range(0, 3) == 0) *w++ = 0, *w++ = (uint16_t)r.range(1, 2);
        else { const int c = r.range(0, 4); *w++ = (uint16_t)(c * 4 + r.range(c ? 0 : 1, 3)); }
    }
    *w++ = 0, *w++ = 0;
    for (; in < 24; in++) {
        uint8_t *const v = arena<uint8_t>(0x1c400 + in * size);
        for (int i = 0; i < size; i += 4) *(float *)(v + i) = nt_real(r);
        for (U i = bones; i < shares + 8; i++) v[i] = (uint8_t)(i < bones + 4 ? r.range(0, 7) : r.next());
        if (shares == bones + 2) v[shares] = (uint8_t)r.range(0, 7), v[shares + 1] = (uint8_t)r.range(0, 7);
        for (int i = 0; i < 2; i++) *(float *)(v + shares + (shares == bones + 2 ? 6 : 8) + i * 4) = nt_real(r);
    }
}
static float __cdecl ne_random() { dev_note(0x475180, 1); return (float)(dev_next() % 9) * 0.125f; }
template <U AT> static U *__thiscall ne_reference(U *to, U of) { dev_note(AT, of); for (int i = 0; i < 7; i++) to[i] = i == 5 ? of : dev_next(); return to; }
template <U AT> static void __thiscall ne_assigned(void *self, const U *from) { h6_note<AT>((U)(uintptr_t)self), dev_note(AT, from[5]), dev_note(AT, from[6] & 0xff); }
static void __thiscall ne_let_go(const U *of) { dev_note(0x40f730, of[5]); }
static void ne_line(Rng &r, U before, U after) {   // each of the things after the one with the lower number, whatever the way
    for (int k = -1; k < 6; k++)
        for (U side : {before, after}) {
            const U at = (k < 0 ? IC_SELF : ic_part_at(k)) + side;
            const int other = k < 0 ? r.range(-1, 5) : r.range(0, 1) ? r.range(k + 1, 6) : 6;
            const U it = other < 0 || other > 5 ? 0 : ic_p(ic_part_at(other));
            *arena<U>(at + 4) = ic_p(IC_HANDLES + (it ? other : 9) * 0x10);
            *arena<U>(at + 0x14) = it, *arena<uint8_t>(at + 0x18) = 0;
            if (r.range(0, 1)) *arena<uint8_t>(at + 0x18) = 1;
        }
}
// a new reference put in a slot: what it is, and that its handle's list has it
template <U AT> static void __thiscall ne_put(U *slot, const U *from) {
    h6_note<AT>((U)(uintptr_t)slot, from[0], h6_at((void *)(uintptr_t)from[1]), from[5]);
    dev_note(AT, from[4] == (U)(uintptr_t)from), dev_note(AT, from[6] & 0xff), dev_note(AT, ((U *)(uintptr_t)from[3])[0] == (U)(uintptr_t)(from + 2) && ((U *)(uintptr_t)from[2])[1] == (U)(uintptr_t)(from + 2));
    slot[5] = dev_next() % 4 ? from[5] : 0, *(uint8_t *)(slot + 6) = 1;
}
static void __thiscall ne_middle(void *self, float *to) { h6_note<0xaae430>((U)(uintptr_t)self); for (int i = 0; i < 3; i++) to[i] = ne_real(dev_next()); }
#else
    {
        const U NONE = 0x12f5544;
        auto arg = [](int i, U v) { arena<U>(0x60)[i] = v; };
        const std::vector<std::pair<uint32_t, void *>> bones = {{0xc5a1f0, (void *)ne_between}, {0xbee460, (void *)ne_turned}};
        auto line = [](U assign, U make) {
            return std::vector<std::pair<uint32_t, void *>>{{0x475180, (void *)ne_random}, {make, make == 0xa11af0 ? (void *)&ne_reference<0xa11af0> : (void *)&ne_reference<0xa15390>},
                {assign, assign == 0xa11350 ? (void *)&ne_assigned<0xa11350> : (void *)&ne_assigned<0xa14b70>}, {0x40f730, (void *)ne_let_go}, IC_T(a11680), IC_T(a11570)};
        };
        const std::vector<std::pair<uint32_t, void *>> looks = {{0xbcdfc0, (void *)nd_alloc}, {0x9900a0, (void *)&nc_same<0x9900a0, U, U, U>}, {0xae5ec0, (void *)&nc_same<0xae5ec0, U, U, U>}, {0xac6ed0, (void *)&nc_same<0xac6ed0, U, U, U, U>},
            {0xac7150, (void *)&nc_same<0xac7150, U, U, U, U>}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {0x98a770, (void *)&ne_put<0x98a770>}, {0xad8380, (void *)&ne_put<0xad8380>}, IC_T(991c30, U, U), IC_T(ad86a0), IC_T(af46c0)};
        auto slots = [](Rng &r, std::vector<U> at, U wide) {
            nt_handles();
            for (U s : at) ic_keep(r, IC_SELF + s + 4, true);
            *(float *)&ic_self(wide) = nt_real(r);
        };
        const std::vector<U> axes = {0x10f2e90, 0x10f2e94, 0x10f2e98, 0x10f2eb0, 0x10f2eb4, 0x10f2eb8, 0x1106d08};
        auto placed = [=](Rng &r) {
            for (U a : axes) *(float *)(uintptr_t)a = nt_real(r) * 0.2f;
            ic_self(0x130) = r.range(0, 4) ? 1u << r.range(0, 3) : (U)r.range(-1, 10), ic_self(0x134) = (U)r.range(-20, 20);
            for (int k = 0; k < 6; k++) ic_part(k, 0xc0) = ic_p(0x1c000), *arena<float>(0x1c1bc) = nt_real(r);
            arg(0, ic_p(0x1d000)), *arena<float>(0x64) = r.range(0, 4) ? nt_real(r) * 8 : (float)r.range(-5, 5);
        };
        const std::vector<std::pair<uint32_t, void *>> middle = {{0xaae430, (void *)ne_middle}};
        static const std::vector<NcCase> cases = {
            {{0xc26020, NONE, true, 1, {}, bones, {}, [=](Rng &r) { ne_skeleton(r, true), arg(0, (U)r.range(0, 1) * r.next()); }, 'v'}, 't', {}},
            {{0xc26ef0, NONE, true, 0, {}, bones, {}, [=](Rng &r) { ne_skeleton(r, false); }, 'v'}, 't', {}},
            {{0xbf2880, NONE, true, 0, {}, {}, {}, [](Rng &r) { ne_card(r, 0x2c, 0x1c); }, 'v'}, '7', {}},
            {{0xbf2290, NONE, true, 0, {}, {}, {}, [](Rng &r) { ne_card(r, 0x28, 0x1a); }, 'v'}, '7', {}},
            {{0xbf2e70, NONE, true, 0, {}, {}, {}, [](Rng &r) { ne_card(r, 0x38, 0x2a, 0x28); }, 'v'}, '7', {}},
            {{0xbf3500, NONE, true, 0, {}, {}, {}, [](Rng &r) { ne_card(r, 0x3c, 0x2c, 0x28); }, 'v'}, '7', {}},
            {{0xa123b0, 0x1342680, true, 0, {}, line(0xa11350, 0xa11af0), {}, [](Rng &r) { ne_line(r, 0x120, 0x13c); }, 'w'}, 't', {}},
            {{0xa158d0, 0x134269c, true, 0, {}, line(0xa14b70, 0xa15390), {}, [](Rng &r) { ne_line(r, 0x110, 0x12c); }, 'w'}, 't', {}},
            {{0xada110, 0x13ce450, true, 0, {}, looks, {}, [=](Rng &r) { *(U *)0x13ce55c = *(U *)0x13ce450; slots(r, {0x5c, 0x94, 0xb0, 0x78, 0xd0}, 0x44); }, 'v'}, 't', {0x13ce55c}},
            {{0xaf6d60, 0x13ce450, true, 0, {}, looks, {}, [=](Rng &r) { slots(r, {0x48, 0x64, 0x9c, 0x80}, 0x40); }, 'v'}, 't', {}},
            {{0xab3220, 0x13ce3f8, false, 2, {ic_kept(0x180)}, middle, {}, placed, 'w'}, 't', axes},
            {{0xab35b0, 0x13ce3f8, false, 2, {ic_kept(0x180)}, middle, {}, placed, 'w'}, 't', axes},
            {{0xab2ec0, 0x13ce3f8, false, 1, {ic_kept(0x180)}, middle, {}, placed, 'w'}, 't', axes},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : got;
            }};
            t1.iterations = 500;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id), globals.push_back(0x13d0db8);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
