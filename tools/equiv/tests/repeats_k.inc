// Long functions that say the same thing again and again, the eleventh lot (forever/src/rewrite/repeats_k.cpp), on what the files before have.
#if EQUIV_PART == 1
template <U AT, U GIVES> static U __thiscall rpk_place(void *self) { h6_note<AT>((U)(uintptr_t)self); return ic_p(GIVES); }
template <U AT, int N> static U __thiscall rpk_few(void *self) { h6_note<AT>((U)(uintptr_t)self); return dev_next() % N; }
template <U AT, int N> static U __thiscall rpk_part(void *self) {   // one of the first of the parts, itself or none
    h6_note<AT>((U)(uintptr_t)self);
    const U n = dev_next() % (N + 2);
    return n == 0 ? 0 : n == 1 ? ic_p(IC_SELF) : ic_p(ic_part_at((int)n - 2));
}
static U __cdecl rpk_station() { dev_note(0x40e0b0, 1); return ic_p(0x1c300); }
// where a piece may be joined
static U __fastcall rpk_angle(U of) { dev_note(0x59a2d0, of); return dev_next(); }
static U __thiscall rpk_meets(void *self, U a, U type, U b, U back, U end, U slope, U how, U *x, U *y, U *z, U kind) {
    h6_note<0xbc9490>((U)(uintptr_t)self, a, type, b, back & 0xff, end, slope, how & 0xff, kind);
    *x = dev_next() % 2, *y = dev_next() % 2, *z = dev_next() % 2;
    return (dev_next() & ~0xffu) | (dev_next() % 8 != 0);
}
static void rpk_joint(Rng &r) {
    rc_same_ids(0x12f54e0, {0x12f5608, 0x12f5638}), rc_chain(r, 0xc4), rc_noise(r, 0x1c800, 0x1cd00);
    for (U kind : {0x1c800u, 0x1ca00u}) {
        for (U at : {0xd4u, 0xd8u, 0xdcu, 0xe0u, 0x134u, 0x138u, 0x13cu, 0x140u}) *arena<U>(kind + at) = (U)r.range(0, 3);
        *arena<U>(kind + 0x1a8) = (U)r.range(0, 1) * r.next(), *arena<U>(kind + 0xbc) = (U)r.range(0, 1) * r.next();
    }
    *arena<U>(0x1d6f4) = ic_p(0x1c800), *arena<U>(0x1c1f4) = ic_p(0x1ca00);
    for (int k = 0; k < 6; k++) {
        ic_keep(r, ic_part_at(k) + 0x70, true), ic_keep(r, ic_part_at(k) + 0x8c, true);
        for (U at : {0x64u, 0x68u, 0x6cu}) ic_part(k, at) = r.range(0, 7) ? 1 : 2;
        *(uint8_t *)&ic_part(k, 0xb4) = (uint8_t)r.range(0, 2);
    }
    U *const a = arena<U>(0x60);
    for (int i = 0; i < 3; i++) a[i] = (U)r.range(0, 1);
    for (int i : {3, 7, 8}) a[i] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    a[4] = ic_p(0x1c300), *arena<U>(0x1c308) = r.next(), a[5] = r.next(), a[6] = r.next(), a[9] = ic_p(0x1c310);
}
// a piece in another's place
static U __thiscall rpk_end(void *self) { h6_note<0x5d5030>((U)(uintptr_t)self); return dev_next() % 2 ? arena<U>(0x60)[1] : dev_next(); }
static U __thiscall rpk_stood(void *self, U how, U x, U z, U *y, U *way, U a, U b, U c, U d, U e, U f) { h6_note<0x843d60>((U)(uintptr_t)self, how & 0xff, x, z, *y, *way, a, b, c, d, e, f); return 0; }
static void rpk_piece(Rng &r) {
    rc_same_ids(0x12f5608, {0x130b5c8}), nt_handles(), rc_noise(r, 0x1cf00, 0x1d000), rc_noise(r, 0x1c300, 0x1c340);
    arena<U>(0x60)[0] = ic_p(ic_part_at(r.range(0, 2))), arena<U>(0x60)[1] = ic_p(ic_part_at(r.range(3, 5))), arena<U>(0x60)[2] = (r.next() & ~0xffu) | (U)(r.range(0, 3) != 0);
    *arena<uint8_t>(0x1c314) = (uint8_t)r.range(0, 1);
    for (int k = 0; k < 6; k++) {
        for (U at : {0x98u, 0x15cu, 0x178u}) ic_keep(r, ic_part_at(k) + at, true);
        ic_part(k, 0x2b8) = r.range(0, 1) ? ic_p(0x1c400) : 0;
    }
}
// texts
static const char *const RPK_FACES[] = {"DefaultFlexiColours", "Face", "", "DefaultFlexiColour", "Guest_"};
static U **__thiscall rpk_face(void *self, U **to) { h6_note<0xa30860>((U)(uintptr_t)self), *to = re_text(re_one_of(RPK_FACES)); return to; }
static void rpk_bytes(Rng &r, U at, const char *words) {   // with or without room for its end
    U *const t = arena<U>(at);
    U n = 0;
    for (; words[n]; n++) arena<char>(at + 0x10)[n] = words[n];
    arena<char>(at + 0x10)[n] = (char)(r.range(0, 1) * 'z'), t[0] = (U)r.range(1, 2), t[1] = n, t[2] = n + (U)r.range(0, 2), t[3] = ic_p(at + 0x10);
}
static void __fastcall rpk_told(U **a, U **b) { nb_note(0x468450, *a), nb_note(0x468450, *b); }
static void rpk_picture(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c200);
    const auto some = [&r](U at) { return r.range(0, 3) ? ic_p(at) : 0; };
    ic_self(0x1bc) = r.range(0, 9) ? ic_p(0x1c000) : 0, *arena<U>(0x1c00c) = r.range(0, 2) ? 0 : ic_p(0x1c020), ic_self(0xbc) = r.range(0, 5) ? ic_one_of(r, 1u, 4u, 5u, 8u) : (U)r.range(0, 9);
    *arena<U>(0x1c024) = (U)r.range(0, 1) * r.next(), *arena<U>(0x1c034) = (U)r.range(0, 1) * r.next();
    for (U i = 0; i < 12; i++) *arena<U>(0x1c100 + i * 4) = some(0x1c140 + i * 4), *arena<U>(0x1c198 + i * 4) = r.range(0, 5) ? r.range(0, 1) ? ic_p(0x1c020) : ic_p(0x1c030) : 0;
    ic_self(0x18c) = ic_p(0x1c100);
    U at = 0x1c200;
    static const char *const NAMES[] = {"Coaster", "", "Shop", "x", "Pool"};
    for (U i : {0xd8u, 0x110u, 0x148u, 0x180u, 0x19cu}) rpk_bytes(r, at, NAMES[r.range(0, 4)]), ic_self(i) = ic_p(at), at += 0x40;
}
static U __thiscall rpk_side(void *self) { h6_note<0xbb5160>((U)(uintptr_t)self); *arena<uint8_t>(0x1cf01) = (uint8_t)(dev_next() % 4); return ic_p(0x1cf00); }
// scenery
static void rpk_scenery(Rng &r) {
    U next = 0x1c200;
    const auto some = [&](U size) {   // room for another, or (rarely) none
        const U at = next;
        next += size;
        return r.range(0, 60) ? at : 0;
    };
    const auto kept_at = [](U at, U is) { *arena<U>(at) = is ? ic_p(is) : 0; };
    const auto shape = [&](U s) {
        const int n = r.range(0, 2);
        const U all = next;
        next += 8, *arena<int32_t>(s + 0x24) = n, *arena<U>(s + 0x28) = ic_p(all);
        for (U i = 0; i < 2; i++) {
            const U one = some(0xc);
            kept_at(all + i * 4, one);
            if (one) *arena<U>(one + 4) = r.range(0, 30) ? 1 : 0, *arena<U>(one + 8) = r.range(0, 30) ? 1 : 0;
        }
    };
    arena<U>(0x60)[0] = r.range(0, 30) ? ic_p(0x1c000) : 0, arena<U>(0x60)[1] = r.range(0, 4) ? ic_p(0x1c100) : 0;
    *arena<U>(0x1c100) = ic_p(0x1c110), re_text_at(r, 0x1c110, "old"), *arena<U>(0x1c050) = (U)r.range(-1, 2), *arena<U>(0x1c054) = ic_p(0x1c080);
    const int moves = r.range(1, 2);
    for (U i = 0; i < 2; i++) {
        const U looks = some(0x1c);
        kept_at(0x1c080 + i * 4, looks);
        if (!looks) continue;
        *arena<int32_t>(looks + 0x14) = r.range(-1, 3), *arena<U>(looks + 0x18) = ic_p(next);
        const U ones = next;
        next += 12;
        for (U k = 0; k < 3; k++) {
            const U one = some(0x48);
            kept_at(ones + k * 4, one);
            if (!one) continue;
            const U kind = ic_one_of(r, 0u, 3u, 3u, 4u, 1u);
            *arena<U>(one) = kind;
            const U s = some(0x2c);
            if (kind == 4) *arena<U>(one + 0x18) = r.range(0, 9), *arena<U>(one + 0x1c) = r.range(0, 9);
            else kept_at(one + (kind == 0 ? 8 : 0x10), s);
            if (s) shape(s);
            *arena<int32_t>(one + 0x3c) = r.range(0, 12) ? moves : r.range(-1, 2), *arena<U>(one + 0x44) = ic_p(next);
            const U all = next;
            next += 8;
            for (U m = 0; m < 2; m++) *arena<U>(all + m * 4) = ic_p(next), *arena<U>(next) = r.range(0, 30), next += 4;
        }
    }
}
// a career
static void rpk_career(Rng &r) {
    static const U BUTTONS[] = {0x26c, 0x270, 0x254, 0x25c, 0x274, 0x278, 0x258}, NAMES[] = {0x12f904c, 0x13000c0, 0x12f92ec, 0x12f8984, 0x13010f0, 0x1300478, 0x12fbdec, 0x12f9340, 0x1303594, 0x12ff3bc, 0x12fd27c};
    for (U i = 0; i < 11; i++) { const char name[] = {(char)('a' + i), '%', 0}; rpj_words(r, NAMES[i], 0x1c400 + i * 0x30, name); }
    const bool any = r.range(0, 1);
    for (U i = 0; i < 12; i++) *arena<U>(0x1c094 + i * 4) = (r.next() & ~0x20u) | (any && !r.range(0, 3) ? 0x20u : 0), *arena<U>(0x1c300 + i * 4) = ic_p(0x1c000 + (7 + i % 5) * 4);
    if (r.range(0, 1)) for (U i = 0; i < 7; i++) *arena<U>(0x1c094 + i * 4) &= ~0x20u;
    for (U i = 0; i < 7; i++) ic_self(BUTTONS[i]) = ic_p(0x1c000 + i * 4);
    ic_self(0x244) = (U)r.range(-1, 5), ic_self(0x240) = ic_p(0x1c300), ic_self(0x248) = (U)r.range(0, 12);
    *(U *)0x134292c = ic_p(0x1c200), *arena<U>(0x1c220) = ic_p(0x1c340), *arena<U>(0x1c224) = (U)r.range(1, 7), *arena<U>(0x1c228) = r.next();
    for (U i = 0; i < 10; i++) *arena<U>(0x1c340 + i * 4) = (U)(r.range(0, 3) == 0) * r.next();
    arena<U>(0x60)[0] = ic_p(0x1c3f0), arena<U>(0x60)[1] = (U)r.range(0, 2);
}
// names
template <U AT> static U **__thiscall rpk_named(void *self, U **to) { h6_note<AT>((U)(uintptr_t)self), *to = re_text(re_one_of(RE_WORDS)); return to; }
static void __thiscall rpk_ended(void *self, U how) { h6_note<0x7000004>((U)(uintptr_t)self, how); }
static void rpk_order(Rng &r) {
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(-1, 2), a[1] = (r.next() & ~0xffu) | (U)r.range(0, 1), a[2] = ic_p(0x1c000), a[3] = ic_p(0x1c100), *arena<void *>(0x1c3f4) = (void *)&rpk_named<0x7000005>;
    U thing = 0x1c200;
    for (U at : {0x1c0ecu, 0x1c0f0u, 0x1c1ecu, 0x1c1f0u}) *arena<U>(at) = ic_p(thing), *arena<U>(thing) = ic_p(0x1c300), thing += 0x10;
}
// references in their handles' lists
static void rpk_refer(Rng &r, U at) {
    const U handle = 0x1c000 + (U)r.range(0, 2) * 0x40, head = *arena<U>(handle + 0x20);
    U *const h = (U *)(uintptr_t)head, *const link = arena<U>(at + 8);
    *arena<U>(at) = r.next(), *arena<U>(at + 4) = ic_p(handle), link[0] = h[0], link[1] = head, ((U *)(uintptr_t)h[0])[1] = ic_p(at + 8), h[0] = ic_p(at + 8);
}
static void rpk_kept(Rng &r) {
    rc_same_ids(0x13d0188, {0x13d0198}), nt_handles(), rpk_refer(r, 0x1c300);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(-1, 5), a[1] = r.next(), a[2] = ic_p(0x1c300), a[3] = r.range(0, 3) ? ic_p(0x1c340) : 0, *arena<U>(0x1c300) = ic_p(0x1c360), *arena<void *>(0x1c360) = (void *)rpj_anew;
}
// a keeper
static void __thiscall rpk_field(void *self, const char *name, const char *as, U size, U place) { h6_note<0x8088c0>((U)(uintptr_t)self, size, place), ra_letters(0x8088c0, name), ra_letters(0x8088c0, as), *(U *)self = 0; }
static void __thiscall rpk_put(void *self, U *field) { h6_note<0x8087e0>((U)(uintptr_t)self, (U)(uintptr_t)field), dev_note(0x8087e0, field ? field[0] : 0); }
static void __thiscall rpk_started(U *self, U a, U b) { h6_note<0x7cd220>((U)(uintptr_t)self, a, b); if (dev_next() % 5) self[0x51c / 4] = dev_next() % 4; }
static void rpk_keeper(Rng &r) {
    rpi_ids({0x130ac18}), rc_noise(r, IC_SELF, IC_SELF + 0x620);
    for (U at : {0x1c200u, 0x1c300u}) rpi_thing(at, (U)(r.range(0, 5) != 0)), *arena<U>(at + 4) = (r.next() & ~0xffu) | (U)(r.range(0, 2) == 0);
    *(U *)0x1306490 = ic_p(0x1c300), arena<U>(0x60)[0] = r.range(0, 1) ? ic_p(0x1c200) : 0;
    *(U *)0x10ef7a4 = ic_p(0x1c400), *arena<U>(0x1c400) = ic_p(0x1c410), *arena<U>(0x1c410) = 0, *arena<U>(0x1c414) = ic_p(0x1c400);
    *(U *)0x10ef794 = ic_p(0x1c420), *arena<U>(0x1c420) = r.range(0, 1) ? ic_p(0x1c430) : 0, *arena<U>(0x1c430) = 0, *(U *)0x1306488 = r.next();
}
static void rpk_window(Rng &r) {
    nt_handles(), *(U *)0x1310ee8 = r.next();
    for (U i = 0x150; i <= 0x1ac; i += 4) ic_self(i) = r.range(0, 2) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
    U next = 0x1c200;
    for (U list = IC_SELF + 0x1b0; list < IC_SELF + 0x228; list += 0x18) {
        *arena<U>(list) = ic_p(list + 0xc), *arena<U>(list + 0xc) = 0, *arena<U>(list + 0x10) = ic_p(list);
        for (int n = r.range(0, 2); n--; next += 0x40) {
            U *const node = arena<U>(next), *const head = arena<U>(list);
            node[0] = head[0], node[1] = ic_p(list), ((U *)(uintptr_t)head[0])[1] = ic_p(next), head[0] = ic_p(next);
            node[2] = r.range(0, 3) ? ic_p(next + 0x10) : 0;
            if (node[2]) rpk_refer(r, next + 0x10);
        }
    }
    rpk_refer(r, IC_SELF + 0x228);
    *arena<U>(IC_SELF + 0x144) = ic_p(0x1c700), *arena<U>(IC_SELF + 0x148) = ic_p(0x1c720), *arena<U>(0x1c704) = *arena<U>(0x1c720) = ic_p(IC_SELF + 0x144);
    *arena<U>(IC_SELF + 0x228) = ic_p(0x1c740), *arena<void *>(0x1c740) = (void *)rpj_anew;
}
#else
    {
        const U NONE = 0x12f5544;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.insert(more.begin(), {s.at, s.stand_in});
            return more;
        };
        static const std::vector<NcCase> cases = {
            {{0x5d7d70, 0x12f54e0, false, 9, {ic_kept(0x54)}, {{0x59ac60, (void *)&rpk_place<0x59ac60, 0x1bb00>}, {0x59acc0, (void *)&rpk_place<0x59acc0, 0x1d000>}, {0x59a2d0, (void *)rpk_angle}, {0x59b030, (void *)&nc_maybe<0x59b030>}, {0xbb4280, (void *)&nc_maybe<0xbb4280>},
                {0xbb3e70, (void *)rpj_sides}, {0xbc9490, (void *)rpk_meets}, {0x5d5450, (void *)&rpj_more<0x5d5450>}, {0x5bffe0, (void *)&rpk_part<0x5bffe0, 1>}, {0x5d48d0, (void *)&nc_maybe<0x5d48d0>}},
                {{0x40, 0x94, (void *)&rpk_few<0x5004094, 4>}, {0x40, 0x24, (void *)&rpk_few<0x5004024, 4>}}, rpk_joint, 'w'}, 't', {0x12f5608, 0x12f5638}},
            {{0x5d9000, 0x12f5608, true, 3, {}, {IC_T(846a90, U), IC_T(5c45e0, U), {0x40e0b0, (void *)&rpk_station}, {0x5d48d0, (void *)&nc_maybe<0x5d48d0>}, {0x59acc0, (void *)&rpk_place<0x59acc0, 0x1d000>}, {0xbb4280, (void *)&nc_maybe<0xbb4280>}, {0xbb3e70, (void *)rpj_sides},
                {0x843d60, (void *)rpk_stood}, {0x4e6410, (void *)&ne_put<0x4e6410>}, {0x4ea450, (void *)&rb_reference<0x4ea450>}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, {0x5d5030, (void *)rpk_end}, {0x5d4fd0, (void *)rpk_end}},
                {{0x40, 0x10, (void *)&h6tv<0x5004010, U, U>}, {0x40, 0x24, (void *)&rpk_few<0x5004024, 4>}}, rpk_piece, 'v'}, 't', {0x130b5c8}},
            {{0x4eb3d0, 0x12f5608, true, 0, {ic_kept(0x104)}, {{0x4e6410, (void *)&ne_put<0x4e6410>}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, IC_T(4e9060, U, U)}, {}, [](Rng &r) { nt_handles(), rc_chain(r, 0x15c); }, 'v'}, 't', {}},
            {{0xa30ae0, NONE, true, 4, {}, texts({{0xa30860, (void *)rpk_face}, {0xddcdb5, (void *)rf_print}}), {}, [](Rng &r) {
                arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = (U)r.range(-1, 3), arena<U>(0x60)[2] = (U)r.range(-1, 2), arena<U>(0x60)[3] = (U)r.range(-2, 300), ic_self(0x9c) = r.next();
            }, 'w'}, 't', {}},
            {{0x8410f0, NONE, true, 0, {}, texts({}), {}, rpk_scenery, 'b'}, 'f', {}},
            {{0x4a4030, NONE, true, 0, {}, texts({{0x4a1800, (void *)&rpk_place<0x4a1800, 0x1c100>}, {0x4a1880, (void *)&rpk_place<0x4a1880, 0x1c100>}, {0x4a18b0, (void *)&rpk_place<0x4a18b0, 0x1c100>}, {0xbb5120, (void *)&rb_once_in<0xbb5120, 2>}, {0xbb5180, (void *)&rb_once_in<0xbb5180, 2>},
                {0xbb5160, (void *)rpk_side}, {0x468450, (void *)rpk_told}}), {}, rpk_picture, 'w'}, 't', {}},
            {{0xa44570, NONE, true, 1, {}, texts({IC_T(6a65b0), {0x4040f0, (void *)rpg_found}, {0x49b9f0, (void *)rd_looked_at}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, {0x6a6ac0, (void *)rd_asked}}), {}, [](Rng &r) {
                U at = 0x1c200;
                for (U g : {0x1300b78u, 0x12fbadcu, 0x13045c4u, 0x1300e88u, 0x12fdf9cu, 0x1301c18u, 0x12fd650u, 0x1302f20u}) { const char name[] = {(char)('a' + (at >> 6 & 7)), 0}; rpj_words(r, g, at, name), at += 0x40; }
                arena<U>(0x60)[0] = (U)r.range(0, 6), ic_self(0x1c0) = (U)r.range(0, 1) * r.next(), *arena<uint8_t>(IC_SELF + 0x250) = (uint8_t)r.range(0, 1);
            }, 'v'}, 't', {0x1300b78, 0x12fbadc, 0x13045c4, 0x1300e88, 0x12fdf9c, 0x1301c18, 0x12fd650, 0x1302f20}},
            {{0xa41c40, NONE, true, 2, {}, texts({{0xddcdb5, (void *)rf_print}, {0xcd23a0, (void *)rpg_put_for}, {0xa517a0, (void *)&h6tv<0xa517a0, U>}, {0xa51d90, (void *)&rh_wrote<0xa51d90, U, U>}}), {}, rpk_career, 'w'}, 't',
                {0x12f904c, 0x13000c0, 0x12f92ec, 0x12f8984, 0x13010f0, 0x1300478, 0x12fbdec, 0x12f9340, 0x1303594, 0x12ff3bc, 0x12fd27c, 0x134292c}},
            {{0x61d000, 0x12f0020, true, 1, {ic_handle(0x74), ic_handle(0x94)}, texts({{0x61cb70, (void *)&rpg_says<0x61cb70>}, {0xcd23a0, (void *)rpg_put_for}}), {{0, 0, (void *)&rpk_named<0x5000000>}}, [](Rng &r) {
                arena<U>(0x60)[0] = ic_p(0x1c000), ic_self(0x8c) = (U)r.range(-1, 3), re_text_at(r, 0x1c200, r.range(0, 1) ? "Old name" : ""), ic_self(0x88) = ic_p(0x1c200);
                ic_self(0x64) = r.range(0, 1) ? ic_p(0x1c100) : 0, *arena<U>(0x1c100) = ic_p(0x1c110), *arena<void *>(0x1c110) = (void *)rpk_ended;
                if (!r.range(0, 2)) ic_self(0x74) = ic_p(IC_HANDLES + 0x90);
            }, 'w'}, 't', {}},
            {{0x98d860, NONE, true, 1, {}, texts({{0x98a870, (void *)&rpg_says<0x98a870>}, {0xcd23a0, (void *)rpg_put_for}}), {}, [](Rng &r) {
                re_text_at(r, 0x1c200, "#ME# is here"), re_text_at(r, 0x1c280, "old"), *arena<U>(0x1c000) = ic_p(0x1c200), arena<U>(0x60)[0] = ic_p(0x1c000), ic_self(0xec) = r.range(0, 3) ? ic_p(0x1c280) : ic_p(0x1c200), *arena<U>(0x1c200) = 2;
            }, 'v'}, 't', {}},
            {{0xa5c970, NONE, true, 0, {}, texts({}), {}, [](Rng &r) {
                U at = 0x1c200;
                for (U g : {0x1302468u, 0x12fca10u, 0x1300718u, 0x1304be4u, 0x12fe840u, 0x12ffc44u, 0x12ff608u, 0x1301518u, 0x12fb0acu, 0x13006c4u}) { const char name[] = {(char)('a' + (at >> 6 & 15)), 0}; rpj_words(r, g, at, name), at += 0x40; }
                arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = (U)r.range(-1, 11);
            }, 'w'}, 'f', {0x1302468, 0x12fca10, 0x1300718, 0x1304be4, 0x12fe840, 0x12ffc44, 0x12ff608, 0x1301518, 0x12fb0ac, 0x13006c4}},
            {{0x7895a0, NONE, true, 0, {}, texts({}), {}, rpk_order, 'w'}, '4', {}},
            {{0xb8dbd0, 0x13d0188, true, 4, {ic_kept(0xe4), ic_kept(0x100), ic_kept(0x11c), ic_kept(0x138), ic_kept(0x154)}, {{0x805700, (void *)nt_handle}, IC_T(8055c0, U), IC_T(b87eb0), {0xb8c290, (void *)&rb_once_in<0xb8c290, 2, U, U, U, U>}}, {}, rpk_kept, 'b'}, 't', {0x13d0198}},
            {{0x7406b0, NONE, true, 3, {}, {IC_T(7eac20, U, U, U), IC_T(7404f0, U), {0x805750, (void *)rpj_nothing}, {0xbeca40, (void *)rpi_name_made}, {0xbecc10, (void *)&rpg_takes<0xbecc10>}, {0xbec5e0, (void *)&re_struct_gone<0xbec5e0>}, {0xbcdfc0, (void *)re_alloc}, {0x8088c0, (void *)rpk_field},
                {0x8087e0, (void *)rpk_put}, {0x7cd220, (void *)rpk_started}, {*(U *)0xf6ac60, (void *)&h6tv<0x7000006>}, {*(U *)0xf27b20, (void *)&h6tv<0x7000007>}}, {}, rpk_keeper, 'w'}, 't', {0x1306490, 0x10ef7a4, 0x10ef794, 0x1306488, 0x130ac18}},
            {{0x57c7a0, 0x12f54e0, true, 0, {}, {IC_T(59ab70, U), IC_T(4535f0), IC_T(63a9c0)}, {IC_V(0, 0, U)}, [](Rng &r) {
                for (U at = 0xfc; at < 0x148; at += 4) ic_self(at) = r.range(0, 2) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
                ic_self(0xf8) = r.range(0, 4) ? ic_p(0x1c200) : 0, rc_noise(r, 0x1c500, 0x1c600), ic_keep(r, 0x1c564, true), *(U *)0x10eeab0 = r.next();
            }, 'v'}, 't', {0x10eeab0}},
            {{0x8742d0, NONE, true, 0, {}, {IC_T(8055c0, U), {0x805750, (void *)rpj_nothing}, {0xbce000, (void *)&h6cv<0xbce000, U>}, IC_T(440ed0), IC_T(679330)}, {IC_V(0, 0, U)}, rpk_window, 'v'}, 't', {0x1310ee8}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                if (n.c.at == 0x5d7d70) {
                    const U *const a = arena<U>(0x60);
                    return Result{((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U))fn)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9])};
                }
                const Result got = nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0x5d7d70 || n.c.at == 0x8410f0 || n.c.at == 0x4a4030 || n.c.at == 0xa41c40 ? 4000 : 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
