// Larger ones, one by one (forever/src/rewrite/repeats_zzzzzzzzzza.cpp).
#if EQUIV_PART == 1
enum : U { B232_A = 0x14000, B232_B = 0x15000, B232_C = 0x16000, B232_D = 0x17000, B232_T = 0x17800, B232_E = 0x18000 };
static void b232_begin(Rng &r, U args) { strewn_args(r, args), *arena<U>(0x2c) = 0x8000; }
template <U NONE> static void *__cdecl b232_room(U size) { return size == NONE && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
template <U N> static void b232_words(U at, const U *from) { for (U k = 0; k < N; k++) dev_note(at, from[k]); }
struct B232Mostly { typedef U T; static U out(U) { return (dev_next() & ~0xffu) | (dev_next() % 8 != 0); } };
static U b232_given(void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }
static U b232_one(void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }
static U b232_two(void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }
// a shader
static void b232_shaded(Rng &r) {
    b232_begin(r, 0);
    U *const a = arena<U>(0x60);
    a[0] = ic_p(B232_A), a[1] = ic_p(B232_B), a[2] = ic_p(B232_C);
    for (U k = 0x10; k < 0x17; k++) *arena<uint8_t>(B232_A + k) = (uint8_t)(r.range(0, 4) == 0 ? 0xff : r.range(0, 1) ? r.range(2, 3) : r.range(0, 9));
    *arena<uint8_t>(B232_A + 0x12) = r.range(0, 9) ? 0xff : (uint8_t)r.range(0, 9);
    if (r.range(0, 2)) *arena<uint8_t>(B232_A + 0x17) = 0xf;
    *arena<U>(B232_B + 0x10) = (U)r.range(0, 1), *arena<U>(B232_C + 4) = (U)r.range(0, 4);
    for (U k = 0x1c; k < 0x2c; k++) *arena<uint8_t>(B232_D + k) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
    *arena<U>(B232_D + 0x18) = (U)r.range(0, 7), *arena<U>(B232_D + 0x30) = (U)r.range(0, 4);
    static const U FROM[] = {0, 1, 2, 3, 0x10, 0x11, 0x12, 0xff, 1, 0x11, 0x12, 2};
    for (U k = 0; k < 4; k++) *arena<U>(B232_D + 0x38 + k * 4) = (U)r.range(0, 3);
    for (U k = 0; k < 6; k++) *arena<U>(B232_D + 0x44 + k * 4) = k && r.range(0, 2) == 0 ? *arena<U>(B232_D + 0x40 + k * 4) : r.range(0, 40) ? FROM[r.range(0, 11)] : (U)r.range(-2, 0x14);
    ic_self(0x24c) = ic_p(B232_E), ic_self(0x1a00) = (U)r.range(2, 3), *arena<uint8_t>(IC_SELF + 0x1a04) = (uint8_t)r.range(0, 1), ic_self(0x1a40) = ic_p(B232_D), ic_self(0x20d4) = (U)r.range(0, 4);
    for (U k = 0; k < 4; k++) ic_self(0x20d8 + k * 4) = (U)r.range(-1, 4);
    for (U k = 0; k < 12; k++) *arena<uint8_t>(IC_SELF + 0x20e8 + k) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
    ic_self(0x2490) = r.range(0, 1) ? ic_p(B232_E + 0x100) : 0;
    rpq_table(B232_E, B232_T, {{0x170, (void *)&knapweed_com<7004533, U>}});
}
static U b232_shader() { U *const its = (U *)re_alloc(0x2c); return its[1] = dev_next() % 6 ? dev_next() % 3 ? dev_next() : ic_p(B232_E + 0x100) : 0, ic_p(0) + (U)((uint8_t *)its - arena<uint8_t>(0)); }
static U __thiscall b232_found(U all, const U *by) { return dev_note(0xbe82b0, all), b232_words<8>(0xbe82b0, (const U *)(uintptr_t)by[2]), dev_next() % 2 ? b232_shader() : 0; }
static U *__thiscall b232_shader_made(U *to, U card, U maker, const U *asked) { return h6_note<0xcb0e70>(h6_at(to), card, maker), b232_words<8>(0xcb0e70, asked), to[1] = dev_next() % 6 ? dev_next() : 0, to; }
// edges
static void b232_edges(Rng &r) {
    b232_begin(r, 0);
    const int side = r.range(1, 5);
    ic_self(0) = (U)side, ic_self(4) = (U)side + 1, ic_self(0x20) = r.range(0, 3) ? r.next() : 0xff;
    au_floats(r, IC_SELF + 0x38, IC_SELF + 0x40, 3), au_floats(r, B232_A, B232_A + 0x1000, 20);
    for (U k = 0; k < 4; k++) ic_self(0x44 + k * 4) = ic_p(B232_A + 0x100 + k * 0x200);
    arena<U>(0x60)[0] = (U)r.range(-2, side + 1), arena<U>(0x60)[1] = (U)r.range(-2, side + 1), *arena<float>(0x68) = r.real(-9, 9);
}
// products
static int64_t b232_wide(Rng &r) {
    static const int64_t EDGES[] = {0, 1, -1, INT64_MAX, INT64_MIN, INT64_MIN + 1, 0x100000000, -0x100000000, 0xffffffff};
    if (r.range(0, 4) == 0) return EDGES[r.range(0, 8)];
    const int64_t any = (int64_t)((uint64_t)r.next() << 32 | r.next());
    return any >> r.range(0, 62);
}
static void b232_products(Rng &r) { b232_begin(r, 0); for (U k = 0; k < 4; k++) *arena<int64_t>(0x60 + k * 8) = b232_wide(r); if (r.range(0, 1)) *arena<int64_t>(0x78) = 0; }
static U b232_scaled(void *fn) {
    const int64_t *a = arena<int64_t>(0x60);
    const int64_t its = ((int64_t(__stdcall *)(int64_t, int64_t, int64_t, int64_t))fn)(a[0], a[1], a[2], a[3]);
    return *arena<int64_t>(0x80) = its, (U)its;
}
// techniques
static U b232_list(Rng &r, U at, U many, U first, U each) {   // (from one to the next, a last one after them)
    for (U k = 0; k <= many; k++) *arena<U>(at + k * 0x10) = k < many ? ic_p(at + k * 0x10 + 0x10) : 0, *arena<U>(at + k * 0x10 + 8) = ic_p(first + k * each);
    return ic_p(at);
}
static void b232_technique(Rng &r) {
    b232_begin(r, 0);
    U *const a = arena<U>(0x60), *const its = arena<U>(B232_A);
    a[0] = ic_p(B232_D), a[1] = ic_p(B232_E), a[2] = r.next(), a[3] = ic_p(B232_A);
    its[1] = r.range(0, 2) ? ic_p(B232_A + 0x80) : 0, strcpy(arena<char>(B232_A + 0x80), "Lit");
    for (U k = 0; k < 2; k++) {
        const U all = B232_A + 0x100 + k * 0x200, many = (U)r.range(0, 4);
        its[2 + k * 2] = ic_p(all), its[3 + k * 2] = many;
        for (U i = 0; i < many; i++) *arena<U>(all + i * 4) = ic_p(all + 0x40 + i * 0x10), *arena<U>(all + 0x48 + i * 0x10) = i + 1 == many || r.range(0, 1) ? r.range(0, 3) ? r.next() : 0 : 0;
    }
    const U states = (U)r.range(0, 4);
    its[7] = b232_list(r, B232_A + 0x640, states, B232_B, 0x100);
    for (U k = 0; k < states; k++) {
        const U state = B232_B + k * 0x100;
        *arena<U>(state + 0x40) = (U)r.range(0, 1) * r.next(), *arena<U>(state + 0x1c) = b232_list(r, state + 0x50, (U)r.range(0, 3), B232_C + k * 0x40, 0x10);
    }
    rpq_table(B232_E, B232_T, {});
}
static void b232_coded(U at, const U *its) {   // what has been written so far
    b232_words<3>(at, its), dev_note(at, its[0x83]);
    const U many = its[0x284], depth = its[0x305];
    dev_note(at, many), dev_note(at, depth), dev_note(at, its[0x306]), dev_note(at, its[0x307]), dev_note(at, its[0x908]), dev_note(at, its[0x909] & 0xff);
    for (U k = 0; k < many && k < 0x400; k++) dev_note(at, ((const uint16_t *)(its + 0x84))[k]);
}
static void b232_writes(U *its) {
    for (U n = dev_next() % 3; n--;) ((uint16_t *)(its + 0x84))[its[0x284]++] = (uint16_t)dev_next();
    its[0x306] += dev_next() % 3, its[0x307] = dev_next(), its[0x908] += dev_next() % 3;
    if (dev_next() % 4 == 0) *(uint8_t *)(its + 0x909) = (uint8_t)dev_next();
}
static U __thiscall b232_written(U *its, U what) { return dev_note(0xbe1bd0, what), b232_coded(0xbe1bd0, its), b232_writes(its), dev_next(); }
static U *__thiscall b232_transition(U *to, U *its, U what) { return h6_note<0xbe2fd0>(h6_at(to), what), b232_coded(0xbe2fd0, its), b232_writes(its), to; }
static U __thiscall b232_can_do(U, U *asked) { return dev_note(7004534, asked[0]), dev_note(7004534, asked[1]), dev_note(7004534, asked[3]), b232_coded(7004534, (const U *)(uintptr_t)asked[2]), (dev_next() & ~0xffu) | (dev_next() % 3 == 0); }
// boxes
static void b232_boxes(Rng &r) {
    b232_begin(r, 0);
    const U many = (U)r.range(0, 14);
    ic_self(4) = ic_p(B232_A), ic_self(0x10) = ic_p(B232_B), ic_self(0x14) = (U)r.range(-1, 20), ic_self(0x18) = many, rpv_global(0x133b520) = r.next();
    for (U k = 0; k < 6; k++) *arena<U>(B232_A + k * 0x30 + 0x20) = ic_p(B232_C + k * 0x10), *arena<U>(B232_A + k * 0x30 + 0x24) = (U)r.range(0, 3);
    for (U k = 0; k < many; k++) {
        float *const box = arena<float>(B232_B + k * 0x18);
        box[0] = (float)r.range(-6, 6), box[1] = (float)r.range(-6, 6), box[2] = box[0] + (float)r.range(0, 6), box[3] = box[1] + (float)r.range(0, 6), box[4] = (float)r.range(0, 3), ((U *)box)[5] = (U)r.range(0, 5);
    }
}
// a pool's piece
static void b232_piece(Rng &r) {
    b232_begin(r, 0), nt_handles(), arena<U>(0x60)[0] = (U)r.range(0, 4), sweetflag_kind(r, 0x13ce3bc, B232_A, r.range(0, 4) != 0), tarragon_ref(r, IC_SELF + 4, 0, r.range(0, 4) ? B232_A : 0);
    *arena<U>(B232_A + 0x120) = (U)r.range(5, 9), *arena<U>(B232_A + 0x130) = 1u << r.range(0, 3), ic_self(0x20) = 1u << r.range(0, 3), rpv_global(0x13cdfe4) = ic_p(B232_D), apt_byte(r, IC_SELF, 9);
    if (*arena<U>(0x60) == 4) *arena<U>(0x60) = 1;
    for (U k = 0; k < 5; k++) apt_byte(r, IC_SELF + 0x30 + k * 12);
}
static U __thiscall b232_side(U *to, U its, U side, U how) { return h6_note<0xaa3100>(h6_at(to), its, side, how), *(uint8_t *)to = (uint8_t)(dev_next() % 4), to[1] = dev_next(), dev_next(); }
// money
static void b232_money(Rng &r) {
    b232_begin(r, 0);
    U *const a = arena<U>(0x60);
    a[0] = (U)(r.range(0, 3) ? r.range(-30000, 30000) : r.range(-3, 3)), a[1] = (U)r.range(-1, 0x1a), apt_byte(r, 0x68, 1), a[3] = r.range(0, 3) ? ic_p(B232_D) : 0;
    if (r.range(0, 5) == 0) a[1] = 0x13;
    ic_self(0x58) = (U)r.range(-20000, 60000), ic_self(0x5c) = (U)r.range(0, 60000), ic_self(0x68) = r.next() & ~(U)(r.range(0, 6) != 0), ic_self(0x118) = ic_p(B232_A), rpv_global(0x13ce934) = ic_p(B232_E);
    *arena<U>(B232_A + 0x50) = (U)r.range(-20000, 1000), *arena<U>(B232_A + 0x6c) = ic_p(B232_B), *arena<U>(B232_A + 0x70) = (U)r.range(0, 4);
    au_floats(r, B232_C, B232_C + 0x200, 90000);
    for (U k = 0; k < 7; k++) ic_self(0x88 + k * 0x14) = ic_p(B232_C + k * 0x20), ic_self(0x8c + k * 0x14) = (U)r.range(0, 7);
}
// a letter
static void b232_letter(Rng &r) {
    b232_begin(r, 0);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0x20, 0x60) | (r.next() & ~0xffu), a[1] = aspen_or_none(r, B232_B), a[2] = ic_p(B232_B + 4), a[3] = ic_p(B232_B + 8), a[4] = aspen_or_none(r, B232_B + 0xc), a[5] = (U)r.range(0, 1) | (r.next() & ~0xffu);
    ic_self(4) = (U)r.range(1, 4), ic_self(0x18) = (U)r.range(0, 3), ic_self(0x1c) = (U)r.range(0, 1), ic_self(0x30) = ic_p(B232_C), *arena<U>(0x70 + 0x10) = (U)r.range(0, 5);
    uint8_t *const all = arena<uint8_t>(B232_A);
    const auto word = [](uint8_t *at, U v) { at[0] = (uint8_t)(v >> 8), at[1] = (uint8_t)v; };
    const U tables = (U)r.range(0, 3), runs = (U)r.range(1, 4);
    word(all + 2, tables);
    for (U k = 0; k < tables; k++) word(all + 4 + k * 8, (U)r.range(2, 3)), word(all + 6 + k * 8, (U)r.range(0, 1)), word(all + 8 + k * 8, 0), word(all + 10 + k * 8, 0x40);
    uint8_t *const table = all + 0x40;
    word(table, r.range(0, 9) ? 4 : 6), word(table + 2, r.range(0, 9) ? 0x80 + (U)r.range(0, 1) : 0x380), word(table + 6, runs * 2);
    U at = 0x18;
    for (U k = 0; k < runs; k++) {
        const U from = at + (U)r.range(0, 0x20), until = from + (U)r.range(0, 0x60);
        word(table + 14 + k * 2, until), word(table + 16 + (runs + k) * 2, from), word(table + 16 + (runs * 2 + k) * 2, (U)r.range(0, 1) * (U)r.range(0, 40)), word(table + 16 + (runs * 3 + k) * 2, (U)r.range(0, 1) * (U)r.range(1, 20)), at = until + 1;
    }
}
static U __stdcall b232_font(U on, U what, U from, U *to, U size) {
    h6_note<0xf26074>(on, what, from, to ? 1 : 0, size);
    if (to) memcpy(to, arena<U>(B232_A), size < 0x400 ? size : 0x400);
    return 0x400;
}
static void b232_drawn() {
    const U side = ic_self(4) * 4;
    for (U n = dev_next() % 5; n--;) { const U at = B232_C + (dev_next() % side * side + dev_next() % side) * 4; arena<uint8_t>(at)[dev_next() % 4] = (uint8_t)dev_next(), arena<uint8_t>(at)[0] |= (uint8_t)(dev_next() & 1); }
}
static U __stdcall b232_glyph(U on, U x, U y, U how, U where, const U *glyph, U many, U apart) { return h6_note<0xf26070>(on, x, y, how, where, *glyph, many), dev_note(0xf26070, apart), b232_drawn(), dev_next(); }
static U __stdcall b232_char(U on, U x, U y, const char *its, U many) { return h6_note<0xf2606c>(on, x, y, (U)(uint8_t)*its, many), b232_drawn(), dev_next(); }
static U b232_lettered(void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]), 0u; }
static void b232_letters(Rng &r) { b232_letter(r), *(void **)0xf26074 = (void *)b232_font, *(void **)0xf26070 = (void *)b232_glyph, *(void **)0xf2606c = (void *)b232_char; }
// how closely two are related
static void b232_related(Rng &r) {
    b232_begin(r, 0), nt_handles(), sweetflag_kind(r, 0x13cea88, B232_A), tarragon_ref(r, IC_SELF + 0xac, 0, B232_A), tarragon_ref(r, B232_B + 0xac, 1, r.range(0, 5) ? B232_A : B232_A + 0x400), *arena<U>(0x6c) = 0x9000, *arena<U>(0x70) = (U)r.range(0, 3);
    *arena<U>(B232_A + 0x400) = *arena<U>(B232_A);
}
static void __thiscall b232_ancestors(U who, U *list, U how) {   // (each once)
    dev_note(0xb539b0, who), dev_note(0xb539b0, how);
    U &room = *arena<U>(0x6c), seen = dev_next() | dev_next() % 2 * 0xff;
    for (U k = 0; k < 7; k++) {
        if (seen >> k & 1) continue;
        if (k >= 5 && dev_next() % 6) continue;
        U *const one = arena<U>(room), *const its = arena<U>(room + 0x10), *const last = (U *)(uintptr_t)list[4];
        room += 0x20, one[2] = ic_p(room - 0x10), its[0] = k == 5 ? ic_p(IC_SELF) : k == 6 ? ic_p(B232_B) : ic_p(B232_C + k * 4), its[1] = 1 + dev_next() % (*arena<U>(0x70) + 2);
        one[0] = last[0], one[1] = (U)(uintptr_t)last, ((U *)(uintptr_t)last[0])[1] = (U)(uintptr_t)one, last[0] = (U)(uintptr_t)one;
    }
}
__attribute__((naked)) static void b232_power() { __asm__ volatile("fchs\n\tfld1\n\tfscale\n\tfstp %st(1)\n\tfmulp\n\tfadd %st(0), %st\n\tret"); }   // (a half to some whole number)
static U b232_pair(void *fn) { return ((U(__fastcall *)(void *, void *))fn)(AU_SELF, arena<void>(B232_B)) & 0xff; }
// a mesh's squares
static void b232_squares(Rng &r) {
    b232_begin(r, 0);
    U *const a = arena<U>(0x60), *const used = arena<U>(B232_B), *const from = arena<U>(B232_A);
    a[0] = ic_p(B232_A), a[1] = ic_p(B232_B);
    const auto seldom = [&](U at) { return r.range(0, 9) ? ic_p(at) : 0; };
    used[1] = seldom(B232_C), used[6] = r.next(), used[8] = seldom(B232_D), used[9] = seldom(B232_D + 0x20), *arena<U>(B232_C + 0x10) = (U)r.range(0, 3), *arena<U>(B232_C + 0x14) = (U)r.range(0, 3);
    for (U at : {B232_D + 0xcu, B232_D + 0x2cu}) *arena<float>(at) = r.range(0, 2) ? r.real(0, 400) : (float)r.range(0, 12);
    from[0x45] = seldom(B232_E), from[0x46] = r.range(0, 1) ? ic_p(B232_E + 0x40) : 0, from[0x47] = seldom(B232_E + 0x80), from[0x48] = r.range(0, 1) ? ic_p(B232_E + 0xc0) : 0;
    *arena<U>(B232_E + 0xc0) = (U)r.range(0, 5), ic_self(0x5c) = (U)r.range(0, 1) * 0x100;
}
static void __thiscall b232_faces(U self, U faces, U *to, U *many) { h6_note<0xcdbbf0>(self, faces, *many), *many = dev_next() % 5; for (U k = 0; k < *many; k++) to[k] = dev_next(); }
static void __thiscall b232_pieces(U self, U a, U b, U faces, U near_by, float *w0, float *w1, float *w2, float *w3, float *w4, float *w5, const U *corners, U count, U *to, U *many) {
    h6_note<0xcdcf50>(self, a, b, faces, near_by, count, *many);
    for (U k = 0; k < count + (faces == ic_p(B232_E + 0xc0) ? *(U *)(uintptr_t)faces : 0); k++) dev_note(0xcdcf50, corners[k]);
    for (float *w : {w0, w1, w2, w3, w4, w5}) dev_note(0xcdcf50, h6_at(w)), *w = rpx_float();
    *many = dev_next() % 4;
    for (U k = 0; k < *many * 8; k++) to[k] = dev_next();
}
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_two = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; };
        const auto given_three = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; };
        const auto answers_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); };
        const auto row_of = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U))fn)(a[0], a[1], a[2]); };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); };
        const auto answers_three = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto says_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; };
        const auto says_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; };
        const auto writes = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(BRIGHT_OUT)); };
        const auto writes_of = [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(BRIGHT_OUT), *arena<U>(0x60)); };
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)broom_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                                      handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW), no_handle = {0x805750, (void *)ra_no_handle}, is_there = {0xbd1420, (void *)glad_there}, chance = {0x475180, (void *)rpu_chance}, any = AUC(4751e0, AuUpTo<0x8000>), money = {0x6be770, (void *)quick_money}, same = {0xbce970, (void *)due_compared},
                                      room = {0xbcffe0, (void *)nb_room}, along = {0xbedac0, (void *)bright_along}, turned = {0xbeddc0, (void *)&dawn_turned<0xbeddc0>}, listens = AU(cd2b30, AuAny, AuW, AuW), found = {0x403f30, (void *)&bright_ref<0x403f30>}, unlistened = AU(cd2b50, AuAny, AuW), number = {0xcd23d0, (void *)&re_number<0xcd23d0>},
                                      lookup = {0xbdf160, (void *)&h6_lookup<0xbdf160>}, empty = {0xbd05b0, (void *)&rh_writes<0xbd05b0>}, column = {0xc661d0, (void *)quick_column}, side_kept = {0x8156c0, (void *)&auc_assigned<0x8156c0>}, side_of = {0x815910, (void *)&bright_given<0x815910>}, paths = AUC(40a010, AuAny), loads = {0x803d30, (void *)calm_loads}, row = AU(c69f00, AuAny, AuW, AuW);
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}}, makers = {{0xbeca40, (void *)makers_event}, {0xbecc10, (void *)makers_listens}, {0xbec5e0, (void *)&re_struct_gone<0xbec5e0>}, listens, found},
                       streams = {AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbdaa50, (void *)nh_opened}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)spelt_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), AU(bdbe60, AuAny, AuW, AuW), {0xbd9ba0, (void *)dawn_stream_from}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        const std::pair<U, void *> gone_any = {0x40f730, (void *)reed_gone}, narrows = {0xbd01c0, (void *)quick_narrowed}, hides = AU(6b0990, AuAny, AuW), shows = AU(6afc20, AuAny, AuW), ends = AU(bd1880, AuAny, AuW), source_gone = {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, prints = {0xddcdb5, (void *)rf_print}, says_so = {0x468450, (void *)swift_said}, file_is = {0xbdac20, (void *)re_is_file},
                                   lights = AUC(a63450, AuAt<AU_A>), search = {0xbe5570, (void *)wordy_search}, searched = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, file_name = {0x4042d0, (void *)re_file_name}, train_leaves = AU(5b0370, AuAny, AuW), called = {0x4040f0, (void *)moss_style};
        const RprStubs libraries = {{0xbdbd90, (void *)reed_library}, AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbd9ad0, (void *)spelt_none}, {0xbdaa50, (void *)reed_file}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)reed_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), {0xbdbe60, (void *)reed_place}, {0xbd9ba0, (void *)dawn_stream_from}, source_gone, {0xbd9a90, (void *)reed_told}, narrows, file_is, ref_gone, is_there};
        const auto given_six = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]) & 0xff; };
        const auto given_eleven = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]), 0u; };
        const auto given_four = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; };
        const auto answers_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); };
        const auto inside = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)((uint8_t *)AU_SELF + 0xd4, a[0], a[1]) & 0xff; };
        const auto cornered = [](void *fn) { return call_in_place((uintptr_t)fn, AU_SELF, 0x48, flax_corners, nullptr), 0u; };
        const std::pair<U, void *> all_there = {0xbcdfc0, (void *)re_alloc}, some_there = {0xbcdfc0, (void *)flax_alloc}, array = {0xddcf99, (void *)flax_array}, starts = AU(441030, AuAny, AuW);
        const auto sixteen = [](void *fn) { const U a = ic_p(AU_A), n = 0x1234; return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a, a + 4, a + 8, a + 12, n, n, n, n, n, n, n, n, n, n, n, n); };
        const auto read_two = [](void *fn) { return ((U(__fastcall *)(void *, void *))fn)(arena<void>(BRIGHT_OUT), arena<void>(BRIGHT_OUT + 4)); };
        const auto pair_of = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]); };
        const auto row_with = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); };
        const auto given_five = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; };
        const RprStubs rows = with(joins, {alloc, AUC(ddc870, AuAny, AuW), narrow, {0x410c90, (void *)&keen_ref<0x410c90>}, ref_gone, handle, {0x4d14b0, (void *)rpr_sign}, AU(6159a0, AuAny, AuW, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuB, AuW, AuW)});
        const std::pair<U, void *> window_title = {0x6a39d0, (void *)moss_titled}, child = AU(6b1330, AuAny, AuW, AuW, AuW), puts = {0xcd23a0, (void *)flax_put}, no_bytes = {0xbd0520, (void *)rf_empty};
        const auto thinks = [](void *fn) { return ((void(__fastcall *)(U, U))fn)(*arena<U>(0x60), ic_p(AU_A)), 0u; };
        const auto message = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]) & 0xff; };
        const auto answers_five = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); };
        const auto says_twelve = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]) & 0xff; };
        const auto by_itself = [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; };
        const std::pair<U, void *> tip = {0x6ae070, (void *)rpq_named}, pictured = {0x41cb90, (void *)brief_picture}, icon = AU(67b4b0, AuAny, AuW, AuW, AuW), looked_at = {0x49b9f0, (void *)rd_looked_at}, packs = AU(80a7f0, AuAny, AuW), arrays = {0xddcf39, (void *)keen_each_ended}, part_gone = AU(6835a0, AuAny, AuW), tipped = AU(bd14e0, AuAny, AuW, AuW), part = {0xbd0810, (void *)due_part}, bytes_room = {0xbd02b0, (void *)whin_bytes_room};
        const std::pair<U, void *> odds = {0x475180, (void *)broom_chance}, way = {0x48c620, (void *)broom_way}, finds = {0x488290, (void *)broom_finder}, found_gone = {0x4882d0, (void *)&re_struct_gone<0x4882d0>}, ways_made = AU(48a400, AuFirst, AuW), ground = {0x8d63a0, (void *)gorse_land}, ground_ready = AU(8d41b0, AuAny, AuW, AuW, AuW), over = AU(8bcf80, AuAny, AuW, AuW, AuW, AuOut<1>, AuOut<1>), paths_made = AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), path_free = AU(71be20, AuYes, AuW, AuW, AuW, AuW, AuW),
                                   time = {0x4363d0, (void *)broom_time}, camera = AU(cd75c0, AuAny, AuW), kept_part = {0x4aa7e0, (void *)&auc_assigned<0x4aa7e0>}, number_read = {0xdde5eb, (void *)broom_number}, asked = {0x6a6ac0, (void *)rpg_asked}, box = AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), framed = {0xc699c0, (void *)gorse_framed}, compares = {0xde22df, (void *)broom_compared};
        const auto shown_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint16_t>(IC_SELF + 0x32) = 0; return 0u; };
        const auto boards_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint8_t>(IC_SELF + 0x6f) = 0; return 0u; };
        const auto glows_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint16_t>(IC_SELF + 0x1e) = 0; return 0u; };
        const auto given_seven = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]), 0u; };
        const auto from_part = [](void *fn) { return ((void(__fastcall *)(void *))fn)(arena<void>(0x10d78)), 0u; };
        const auto both_fast = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U))fn)(a[0], a[1]); };
        const auto four_said = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]) & 0xff; };
        const auto four_done = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]), 0u; };
        au_tests({
            {0xc8abc0, b232_shaded, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {{0xbe82b0, (void *)b232_found}, {0xcb0e70, (void *)b232_shader_made}, AU(be8230, AuAny, AuW, AuW, AuW), {0xbcdfc0, (void *)re_alloc}}, {}, 60000},
            {0x907cc0, b232_edges, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, float))fn)(AU_SELF, a[0], a[1], *arena<float>(0x68)), 0u; }, {}, {}, 30000},
            {0xbe30e0, [](Rng &r) { b232_technique(r), *arena<void *>(B232_T + 0x124) = (void *)b232_can_do; }, b232_given, {{0xbcdfc0, (void *)&b232_room<8>}, {0xbcdfd0, (void *)re_alloc}, AUC(bce000, AuAny, AuW), AU(bcfb10, AuFirst, AuW, AuStr), AU(bd0520, AuAny, AuB), {0xbe1bd0, (void *)b232_written}, {0xbe2fd0, (void *)b232_transition}, AU(bdead0, AuAny, AuW)}, {}, 20000},
            {0x970040, b232_boxes, [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); }, {AU(9670d0, AuAny, AuW, AuW, AuW), AU(96f7f0, AuAny, AuW, AuW), AUC(9653c0, AuAny), AU(9653a0, AuAny, AuW)}, {0x133b520}, 20000},
            {0xaa4180, b232_piece, b232_one, {{0xaa3100, (void *)b232_side}, AU(aa0ce0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(abbab0, AuAny, AuW, AuW, AuW), AU(aa3f80, AuAny, AuW, AuW, AuW, AuW)}, {0x13ce3bc, 0x13cdfe4}, 40000},
            {0x6bce00, b232_money, [](void *fn) { return b232_given(fn) & 0xff; }, {AUC(440fd0, AuAny), AU(43ffb0, B232Mostly, AuW, AuW), AU(b329f0, AuAny, AuW, AuW), AU(403c20, AuNo, AuW, AuW)}, {0x13ce934}, 40000},
            {0xca1530, b232_letters, b232_lettered, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {0xf26074, 0xf26070, 0xf2606c}, 40000},
            {0xb54ae0, b232_related, b232_pair, {{0xb539b0, (void *)b232_ancestors}, {0xddd040, (void *)b232_power}, AUC(bce000, AuAny, AuW)}, {0x13cea88}, 40000},
            {0xcde660, b232_squares, b232_two, {{0xcdbbf0, (void *)b232_faces}, {0xcdcf50, (void *)b232_pieces}, {0xbcdfd0, (void *)re_alloc}, AUC(40a090, AuAt<B232_E + 0x100>), AU(800860, AuAny, AuW), AUF(85cb30, AuAny, AuW, AuW)}, {}, 20000},
        });
    }
#endif
