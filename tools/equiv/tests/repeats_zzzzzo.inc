// Twenty-three larger functions: shapes of a pool drawn, a first word taken, sliders, shapes that meet, messages, things handed out by size, a park read on, a heap, textures and models laid out, what is under a ray (forever/src/rewrite/repeats_zzzzzo.cpp).
#if EQUIV_PART == 1
static void clover_ring(U link, U node) { *arena<U>(link) = *arena<U>(link + 4) = ic_p(node), *arena<U>(node) = *arena<U>(node + 4) = ic_p(link); }   // (a link between one other and itself)
// a first word
static U __thiscall clover_space(U **text, U letter, U from) { return nb_note(0xbced70, *text), dev_note(letter, from), dev_next() % 3 ? dev_next() % 9 : ~0u; }
static void clover_word(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(AU_B), ic_self(0) = wordy_any(), *arena<U>(AU_B) = r.range(0, 4) ? wordy_any() : ic_self(0);
    if (*arena<U>(AU_B) == ic_self(0)) ++*(U *)(uintptr_t)ic_self(0);
}
// what is in a pool
static void clover_pool(Rng &r, U many, U page) {
    alkanet_device(r), ic_self(0x20) = ic_p(0x14800), ic_self(0x28) = (U)r.range(0, 2), apt_byte(r, IC_SELF + 0x34, 1), *arena<U>(0x14f08) = ic_p(0x14000);
    arena<U>(0x60)[0] = ic_p(0x14a00), arena<U>(0x60)[1] = ic_p(0x14a20), arena<U>(0x60)[many] = (U)r.range(-1, 5), arena<U>(0x60)[page] = (U)r.range(0, 1);
    for (U k = 0; k < 6; k++) *arena<U>(0x14a00 + k * 4) = (U)r.range(0, 2), *arena<U>(0x14a20 + k * 4) = (U)r.range(0, 3), *arena<U>(0x14a40 + k * 4) = (U)r.range(-1, 5);
    for (U k = 0; k < 3; k++) *arena<U>(0x14060 + k * 0x70) = ic_p(0x14200 + k * 0x40), *arena<U>(0x1441c + k * 0x40) = (U)r.range(1, 9), *arena<U>(0x14424 + k * 0x40) = ic_p(0x14600 + k * 4);
    for (U k = 0; k < 12; k++) *arena<U>(0x14200 + k * 0x10) = ic_p(0x14400 + (U)r.range(0, 2) * 0x40), *arena<U>(0x1420c + k * 0x10) = (U)r.range(0, 3);
    for (U k = 0; k < 0x60; k++) *arena<U>(0x14600 + k * 4) = (U)r.range(0, 0x7fff);
    for (U k = 0; k < 2; k++) *arena<U>(0x14800 + k * 4) = ic_p(0x14820 + k * 0x20), *arena<U>(0x14834 + k * 0x20) = ic_p(0x14900 + k * 0x40);
    for (U k = 0; k < 8; k++) *arena<U>(0x14908 + k * 0x10) = (U)r.range(0, 0x7000), *arena<U>(0x1490c + k * 0x10) = (U)r.range(0, 0x900);
}
static void clover_as_is(Rng &r) { strewn_args(r, 4), clover_pool(r, 2, 3); }
static void clover_seen(Rng &r) { strewn_args(r, 5), clover_pool(r, 3, 4), arena<U>(0x60)[2] = ic_p(0x14a40); }
static void clover_parts(Rng &r) {
    strewn_args(r, 1), tarn_models(r), arena<U>(0x60)[0] = (U)r.range(-1, 5), ic_self(0x140) = ic_p(0x14800);
    for (U k = 0; k < 5; k++) {
        const U part = 0x14820 + k * 0x60, mesh = (U)r.range(0, 2);
        *arena<U>(0x14800 + k * 4) = ic_p(part), *arena<U>(part + 4) = mesh, *arena<U>(part + 8) = ic_p(0x15200 + mesh * 0x40), *arena<U>(part + 0x50) = (U)r.range(-1, 5);
    }
}
static void clover_looks(Rng &r) {
    strewn_args(r, 0), tarn_models(r), ic_self(0x3c) = (U)r.range(0, 3), ic_self(0x38) = ic_p(0x14000);
    for (U k = 0; k < 3; k++) {
        const U list = 0x14000 + k * 0x38;
        *arena<U>(list) = (U)r.range(-1, 9), *arena<U>(list + 0x10) = ic_p(0x14200 + k * 0x80), *arena<U>(list + 0x14) = (U)r.range(-1, 3), *arena<U>(list + 0x18) = (U)r.range(1, 99), *arena<U>(list + 0x1c) = (U)r.range(1, 99);
        for (U j = 0; j < 4; j++) *arena<U>(0x14204 + k * 0x80 + j * 8) = (U)r.range(0, 2);
    }
}
static void clover_copies(Rng &r) {
    strewn_args(r, 0), alkanet_device(r), ic_self(0xc) = ic_p(0x14000), ic_self(0x10) = ic_p(0x14040), ic_self(0x1c) = ic_p(0x14060), *arena<U>(0x14060) = ic_p(0x14080), *arena<U>(0x14064) = (U)r.range(1, 3);
    ic_self(0x20) = (U)r.range(1, 4), ic_self(0x58) = (U)r.range(0, 7), ic_self(0x60) = ic_p(0x14100), ic_self(0x64) = (U)r.range(-1, 9), *arena<U>(0x14018) = (U)r.range(1, 5), *arena<U>(0x14180) = ic_p(0x14200);
    for (U k = 0; k < 8; k++) *arena<U>(0x14100 + k * 4) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) apt_byte(r, 0x14258 + k * 0x70, 2);
}
// a slider
struct CloverValue { typedef U T; static U out(U) { return dev_next() % 4 ? dev_next() % 0x110 + 8 : dev_next() % 2 ? 0x1f + dev_next() % 4 : 0xfc + dev_next() % 4; } };
static void clover_slider(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = 0x4089a00 + (U)r.range(-1, 8), ic_self(0xe4) = ic_p(0x14000), ic_self(0xe8) = ic_p(0x14100);
    rpq_table(0x14000, swift_table(0), {AUV(0xfc, 7003037, CloverValue, AuW)}), rpq_table(0x14100, swift_table(2), {AUV(0xfc, 7003038, CloverValue, AuW)}), rpq_table(IC_SELF, swift_table(4), {AUV(0xe4, 7003039, AuAny, AuW)});
}
// two shapes
static void clover_meet(Rng &r) {
    strewn_args(r, 3), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14100), rpq_table(0x14000, swift_table(0), {AUV(0x30, 7003040, AuUpTo<7>, AuW)}), rpq_table(0x14100, swift_table(1), {AUV(0x30, 7003041, AuUpTo<7>, AuW)});
    if (r.range(0, 1)) *arena<U>(0x140a4) = *arena<U>(0x141a4);
}
// a message
static void clover_message(Rng &r) {
    strewn_args(r, 1), nt_handles(), ic_self(0x40) = ic_p(0x14000), ic_self(0x44) = 3, ic_self(0x48) = (U)r.range(0, 2), ic_self(0x54) = (U)r.range(0x2c, 0x32);
    for (U k = 0; k < 3; k++) quick_link(0x14000 - IC_SELF + k * 0x14, k), *arena<U>(0x14004 + k * 0x14) = ic_p(0x14100 + k * 0x10), *arena<U>(0x1410c + k * 0x10) = r.range(0, 3) ? ic_p(0x14200 + k * 0x20) : 0, rpq_table(0x14200 + k * 0x20, swift_table(1), {AUV(0, 7003042, AuAny, AuW, AuW)});
    *arena<U>(0x1480c) = ic_p(0x14900), apt_byte(r, 0x14811, 1), *arena<U>(0x14818) = (U)r.range(0, 3), *arena<U>(0x14844) = wordy_any();
    for (U k = 0; k < 4; k++) rpv_global(0x12f0168 + k * 4) = r.range(0, 1) ? r.next() : 0, *(float *)(uintptr_t)(0x10edd40 + k * 4) = (float)r.range(0, 900) / 700;
}
// things handed out by size
template <U AT> static U __thiscall clover_grown(U *self, U many) { return h6_note<AT>((U)(uintptr_t)self, many), self[1] = many, dev_next(); }
static void clover_sizes(Rng &r) {
    const int many = r.range(0, 4);
    strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(-1, 6), ic_self(0) = ic_p(0x14000), ic_self(4) = (U)many;
    for (U k = 0; k < 7; k++) *arena<U>(0x14000 + k * 0x14) = (U)r.range(1, 4), *arena<U>(0x14004 + k * 0x14) = ic_p(0x14200 + k * 0x20), *arena<U>(0x14008 + k * 0x14) = (U)r.range(0, 3), *arena<U>(0x1400c + k * 0x14) = ic_p(0x14400 + k * 0x20), *arena<U>(0x14010 + k * 0x14) = (U)r.range(0, 2);
}
// reading on
static U __thiscall clover_reads(U file, U to, U size) {
    dev_note(0xbe5020, file), dev_note(0xbe5020, h6_at((void *)(uintptr_t)to)), dev_note(0xbe5020, size);
    uint8_t *const at = (uint8_t *)(uintptr_t)to;
    for (U k = 0; k < 0x40 && k < size && (int)size > 0; k++) at[k] = (uint8_t)dev_next(), at[size - 1 - k] = (uint8_t)dev_next();
    return dev_next() % 12 ? size : dev_next() % 2 ? size / 2 : 0;
}
struct CloverPlace { typedef U T; static U out(U) { return dev_next() % 2 ? ic_self(4) : dev_next(); } };
static U clover_read_on(void *fn) {   // (all tests have a stand-in over the original: its own first bytes are put back while it is called)
    static const uint8_t ITS[5] = {0x51, 0x53, 0x8b, 0xd9, 0x8b};
    const U *a = arena<U>(0x60);
    uint8_t was[5];
    const bool is_original = (U)(uintptr_t)fn == 0x809210;
    if (is_original) memcpy(was, fn, 5), memcpy(fn, ITS, 5);
    const U said = ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff;
    if (is_original) memcpy(fn, was, 5);
    return said;
}
static void clover_file(Rng &r) {
    const int first = r.range(0, 3) * 0x8000 + (r.range(0, 3) ? 0 : r.range(0, 0x7fff)), end = first + (r.range(0, 3) ? 0x8000 : r.range(0, 0x7fff));
    rowan_args(r, 2), arena<U>(0x60)[0] = ic_p(0xa000), arena<U>(0x60)[1] = (U)(r.range(0, 2) ? r.range(0, 0x60) : r.range(0, 0x9000));
    rc_noise(r, IC_SELF, IC_SELF + 0x8020), ic_self(8) = (U)first, ic_self(0xc) = (U)end, ic_self(0x10) = 0;
    const int at = (const int[]){first + r.range(0, 0x40), end - r.range(0, 0x60), end + r.range(0, 0x20), r.range(0, 0x20000), r.range(0, 4) * 0x8000, r.range(1, 4) * 0x8000 - r.range(0, 0x40)}[r.range(0, 5)];
    ic_self(4) = (U)(at < 0 ? 0 : at), ic_self(0x10) = ic_self(4) + (U)(r.range(0, 2) ? r.range(0, 0x20000) : r.range(0, 0x60));
}
// a map begun
static U __stdcall clover_squares(U *items, U size, U many, U made, U ended) {
    h6_note<0xddcf99>((U)(uintptr_t)items, size, many, made, ended);
    for (U k = 0; k < many; k++) {
        const U at = h6_at(items) + k * size;
        rpq_table(at, WORDY_TABLES + 0x40, {AUV(0, 7001050, AuAny, AuW)}), *arena<U>(at + 4) = dev_next(), clover_ring(at + 8, at + 0x20);
    }
    return dev_next();
}
static void clover_map(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14200), *arena<U>(0x14204) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), ic_self(0x60) = (U)r.range(0, 4), ic_self(0x64) = (U)r.range(0, 4), ic_self(0x68) = ic_p(0x14000), ic_self(0x6c) = (U)r.range(0, 3), ic_self(0x70) = r.range(0, 1) ? ic_self(0x6c) : (U)r.range(0, 3);
    apt_set(IC_SELF + 0x5c, (uint8_t)r.range(0, 80)), apt_set(IC_SELF + 0x5d, (uint8_t)r.range(0, 80)), quick_link(0x14000 - IC_SELF + ic_self(0x70) * 0x20, 0);
}
// a park looked at
static U __thiscall clover_number(U *file, U *to, U size) { return h6_note<0x809210>((U)(uintptr_t)file, size), *to = dev_next() % 4 ? dev_next() % 0x4000 : dev_next() % 2 ? 0x4000 : dev_next(), file[1] += dev_next() % 9, dev_next(); }
static U __thiscall clover_let_off(U *file) { return h6_note<0x8001b0>((U)(uintptr_t)file), file[1] += dev_next() % 9, (dev_next() & ~0xffu) | (dev_next() % 2); }
static void clover_park(Rng &r) {
    strewn_args(r, 4), ic_self(8) = (U)r.range(0, 0x30), ic_self(0xc) = ic_self(8) + (U)r.range(0, 0x30), ic_self(4) = (U)r.range(0, 0x50), arena<U>(0x60)[0] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    for (U k = 0; k < 0x18; k++) ic_self(0x14 + k * 4) = (U)r.range(0, 0x4800);
    for (U k = 1; k < 4; k++) arena<U>(0x60)[k] = r.range(0, 3) ? ic_p(0x14100 + k * 0x10) : 0;
    *arena<U>(0x14010) = (U)(r.range(0, 4) ? r.range(1, 3) : r.range(-2, 0)), *arena<U>(0x14018) = (U)(r.range(0, 4) ? r.range(-1, 6) : r.range(7, 0x64)), *arena<U>(0x14040) = (U)r.range(0, 3), *arena<U>(0x14044) = (U)r.range(0, 3);
    for (U k = 0; k < 6; k++) *arena<U>(0x14028 + k * 4) = r.range(0, 1) ? r.next() & r.next() & r.next() : 0;
    rpv_global(0x130ac24) = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x130ac28) = r.next(), rpv_global(0x1103ba0) = (r.next() & ~0xffu) | (U)(r.range(0, 4) == 0);
}
// a heap
template <U K> static int32_t __fastcall clover_compares(const U *one, const U *other) { return dev_note(7003043 + K, h6_at(one)), dev_note(7003043 + K, h6_at(other)), (int32_t)(one[K] - other[K]); }
static void clover_heap(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14100), *arena<U>(0x14100) = ic_p(0x14120), ic_self(0) = ic_p(0x14000), ic_self(8) = (U)r.range(0, 12);
    for (U k = 0; k < 13; k++) {
        *arena<U>(0x14000 + k * 4) = ic_p(0x14200 + (U)r.range(0, 15) * 0x20);
        for (U j = 0; j < 4; j++) *arena<U>(0x14200 + k * 0x20 + j * 4) = (U)r.range(0, 2);
    }
    for (U k = 0; k < 12; k++) *arena<U>(0x14120 + k * 4) = (U)(r.range(0, 3) ? 3 : r.range(0, 3));
    if (r.range(0, 1)) for (U k = 0; k < 16; k++) *arena<U>(0x1420c + k * 0x20) = (U)r.range(-9, 9);
    rpv_global(0x10f0668) = (U)(uintptr_t)&clover_compares<0>, rpv_global(0x10f066c) = (U)(uintptr_t)&clover_compares<1>, rpv_global(0x10f0670) = (U)(uintptr_t)&clover_compares<2>, rpv_global(0x10f0674) = (U)(uintptr_t)&clover_compares<3>;
}
// textures put in order
static U __thiscall clover_pages(U self) { return h6_note<7003047>(self), *arena<U>(0x90); }
static void clover_textures(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x90) = r.range(0, 5) ? ic_p(0x14100) : 0, arena<U>(0x60)[0] = r.range(0, 12) ? ic_p(0x14400) : 0, ic_self(0x14) = ic_p(0x14000), rpq_table(0x14000, swift_table(0), {{0x14, (void *)clover_pages}});
    *arena<U>(0x14118) = (U)r.range(1, 12) * 16, *arena<U>(0x1411c) = (U)r.range(0, 3), rpv_global(0x13e69b8) = ic_p(0x14200), rpv_global(0x13e69bc) = (U)r.range(0, 9);
    for (U k = 0; k < 9; k++) *arena<U>(0x14200 + k * 0xc) = (U)r.range(0, 5) * 16, *arena<U>(0x14204 + k * 0xc) = r.range(0, 3) ? r.next() : ~0u;
}
// a list written
static U __thiscall clover_writes(U file, const U *what, U size) { h6_note<0xbe4060>(file, size); for (U k = 0; k < size / 4; k++) dev_note(0xbe4060, what[k]); return dev_next(); }
static void clover_list(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x14300), ic_self(0x28) = (U)r.range(0, 9) * 4, *arena<U>(0x14000 + ic_self(0x28)) = ic_p(0x14100), *arena<U>(0x14100) = (U)r.range(0, 4), *arena<U>(0x14108) = ic_p(0x14120);
    for (U k = 0; k < 4; k++) *arena<U>(0x14120 + k * 4) = ic_p(0x14140 + k * 0x20), *arena<U>(0x14154 + k * 0x20) = ic_p(0x14240 + (U)r.range(0, 5) * 8);
}
// models laid out (what each part has is put where the function will look for it: a corner's size is four times its kind)
static U __thiscall clover_corner(U kind) { return dev_note(0xbd4060, kind), kind * 4; }
static void clover_models(Rng &r) {
    strewn_args(r, 3), ic_self(0x34) = ic_p(0x14000), ic_self(0x38) = ic_p(0x14100), ic_self(0x3c) = ic_p(0x14200);
    const U from = (U)r.range(0, 2), until = (U)r.range(0, 4), bones = *arena<U>(0x14000) = (U)r.range(0, 70);
    U to = 0x16000 + (U)r.range(0, 7) * 4;
    arena<U>(0x60)[0] = ic_p(to), arena<U>(0x60)[1] = from, arena<U>(0x60)[2] = until;
    for (U i = 0; i < 4; i++) {
        const U model = 0x14100 + i * 0x14, looks = (U)r.range(0, 3), parts = (U)r.range(0, 3);
        *arena<U>(model) = looks | parts << 16, *arena<U>(model + 0x10) = r.range(0, 1) ? r.next() | 1 : 0, *arena<U>(0x14200 + i * 4) = aspen_or_none(r, 0x14240 + i * 0x20), *arena<U>(0x14240 + i * 0x20) = (U)r.range(0, 9), *arena<uint16_t>(0x14248 + i * 0x20) = (uint16_t)r.range(0, 9);
        if (i < from || i >= until) continue;
        if (*arena<U>(model + 0x10)) to += (bones + 31) / 32 * 4;
        const U at = to;
        to = (U)(((uintptr_t)arena<void>(0) + to + parts * 0x20 + 15) & ~15u) - (U)(uintptr_t)arena<void>(0);
        for (U k = 0; k < parts; k++) {
            const U part = at + k * 0x20, kind = (U)r.range(1, 6), corners = (U)r.range(0, 3), indices = (U)r.range(0, 5), many = (U)r.range(0, 3);
            *arena<U>(part) = kind, *arena<U>(part + 4) = many, *arena<uint16_t>(part + 8) = (uint16_t)indices, *arena<uint16_t>(part + 0xa) = (uint16_t)corners;
            to = (to + kind * 4 * corners + indices * many * 2 + 3) & ~3u;
        }
        const U look = to;
        to += looks * 0x10;
        for (U k = 0; k < looks; k++) {
            const U one = (U)r.range(0, 5), other = (U)r.range(0, 5);
            *arena<uint16_t>(look + k * 0x10 + 2) = (uint16_t)one, *arena<uint16_t>(look + k * 0x10 + 4) = (uint16_t)other, to += (one + other) * 4;
        }
        if (*arena<U>(0x14200 + i * 4)) to += *arena<U>(0x14240 + i * 0x20) * *arena<uint16_t>(0x14248 + i * 0x20);
    }
}
// an archive's sections
static U __thiscall clover_room(U self, U kind, U size) { return h6_note<7003048>(self, kind, size), dev_next() % 5 || rpv_global(0x13d0df2) & 0xff ? ic_p(0x15000) : 0; }
static U __thiscall clover_placed(U self, U *to, U size, U kind) { return dev_note(0xc311c0, self), h6_note<0xc311c0>((U)(uintptr_t)to, size, kind), *to = ic_p(0x15000), dev_next(); }
static void clover_sections(Rng &r) {
    strewn_args(r, 4), arena<U>(0x60)[1] = (U)(r.range(0, 2) ? r.range(-2, 3) : -1), arena<U>(0x60)[3] = ic_p(0x14e00), rpq_table(0x14e00, swift_table(0), {{4, (void *)clover_room}}), ic_self(0x24) = wordy_text(re_one_of(RE_WORDS), true), ic_self(0x28) = ic_p(0x14000), *arena<U>(0x14008) = ic_p(0x14020);
    ic_self(0x2c) = (U)r.range(1, 3), ic_self(0x60) = (U)r.range(4, 6), ic_self(0x6c) = ic_p(0x14100), rpv_global(0x13d0df2) = (rpv_global(0x13d0df2) & ~0xffu) | (U)r.range(0, 1);
    for (U s = 0; s < 9; s++) {
        const U section = 0x14100 + s * 0x18, many = (U)r.range(0, 4);
        *arena<U>(section) = many, *arena<U>(section + 4) = (U)r.range(0, (int)many), *arena<U>(section + 8) = ic_p(0x14200 + s * 0x10), *arena<U>(section + 0xc) = ic_p(0x14300 + s * 0xa0);
        for (U k = 0; k < 4; k++) *arena<U>(0x14200 + s * 0x10 + k * 4) = (U)r.range(0, 2);
        for (U k = 0; k < 10; k++) *arena<U>(0x14300 + s * 0xa0 + k * 0x10) = r.range(0, 4) ? (U)r.range(1, 90) : 0, *arena<U>(0x14308 + s * 0xa0 + k * 0x10) = (s == 2 && k == 1) || r.range(0, 1) ? ic_p(0x15100) : 0;
    }
}
// what is beneath
static U __thiscall clover_inside(U shape, U x, U z, U *to_x, U *to_z) { return h6_note<0x827530>(shape, x, z), *to_x = dev_next() % 3, *to_z = dev_next() % 3, dev_next(); }
static U __thiscall clover_hole(U self, U from, U way, U turn, U *x, U *z) { return h6_note<0x8750c0>(self, from, way, turn), *x = dev_next() % 3, *z = dev_next() % 3, dev_next(); }
static void clover_beneath(Rng &r) {
    strewn_args(r, 6), arena<U>(0x60)[2] = (U)r.range(0, 2), arena<U>(0x60)[3] = (r.next() & ~0xffu) | (U)r.range(0, 1), arena<U>(0x60)[4] = ic_p(0x14d00), arena<U>(0x60)[5] = ic_p(0x14d04), ic_self(0x7c) = ic_p(0x14000), ic_self(0x80) = (U)r.range(1, 4), *arena<U>(0x14c2c) = r.next();
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 0xc) = ic_p(0x14100 + k * 0xc0), *arena<U>(0x14008 + k * 0xc) = (U)r.range(-3, 1), *arena<U>(0x1419c + k * 0xc0) = ic_p(0x14500 + k * 0x20), *arena<U>(0x14510 + k * 0x20) = (U)r.range(1, 4), *arena<U>(0x14518 + k * 0x20) = ic_p(0x14600);
}
// things ended
static void clover_layout(Rng &r) {
    strewn_args(r, 0), ic_self(0x9c) = r.range(0, 5) ? ic_p(0x14000) : 0, ic_self(0xa0) = ic_self(0x9c) ? (U)r.range(-1, 4) : 0, ic_self(0xa4) = aspen_id(r), ic_self(0xb0) = aspen_id(r), quick_link(0x48, 0), quick_link(0x64, 1), quick_link(0x80, 2), ic_self(0x40) = aspen_or_none(r, 0x14204);
    for (U k = 0; k < 4; k++) *arena<U>(0x14000 + k * 4) = aspen_or_none(r, 0x14100 + k * 8), *arena<U>(0x14100 + k * 8) = aspen_id(r);
}
static U __thiscall clover_referred(U self, U *room, U which) {
    dev_note(0x664810, self), dev_note(0x664810, which), clover_ring(0x15008, 0x15100);
    room[0] = 1, room[1] = ic_p(0x1c280 + dev_next() % 3 * 0x10), room[2] = room[3] = ic_p(0x15100), *arena<U>(0x15100) = *arena<U>(0x15104) = (U)(uintptr_t)&room[2];
    return (U)(uintptr_t)room;
}
static void clover_waiting(Rng &r) {
    strewn_args(r, 0), rpv_global(0x130b5c8) = 0, rpv_global(0x130b588) = 1, quick_link(0, 0), quick_link(0x14, 1), ic_self(0x18) = ic_p(0x1c240), *arena<U>(0x1c24c) = r.range(0, 9) ? ic_p(0x14000) : 0;
    tarn_class<0x10e00>(r, 0x14000, swift_table(0), {}, r.range(0, 9) ? 1 : 0, 0), *arena<U>(0x1413c) = (U)r.range(-1, 5);
    tarn_class<0x10e80>(r, 0x14400, swift_table(1), {}, 2, 0), tarn_class<0x10f00>(r, 0x14600, swift_table(2), {}, 0, 0), *arena<U>(0x10e98) = 7;
    *arena<U>(0x1c28c) = ic_p(0x14600), *arena<U>(0x1c29c) = r.range(0, 1) ? ic_p(0x14400) : 0, *arena<U>(0x1c2ac) = r.range(0, 1) ? ic_p(0x14400) : ic_p(0x14600);
}
static void clover_kept(Rng &r, U list, U at, bool is_text) {   // things in a list, each kept in a node of its own
    const U many = (U)r.range(0, 3);
    U before = IC_SELF + list;
    for (U k = 0; k <= many; k++) {
        const U node = at + k * 0x10, its = at + 0x80 + k * 0x20;
        *arena<U>(before) = ic_p(node), *arena<U>(node + 4) = ic_p(before), *arena<U>(node) = 0, *arena<U>(node + 8) = r.range(0, 5) ? ic_p(its) : 0, before = node;
        if (is_text) *arena<U>(its) = wordy_any(), clover_ring(its + 8, its + 0x10);
    }
}
static void clover_tool(Rng &r) {
    strewn_args(r, 0), clover_kept(r, 0x48, 0x14000, true), clover_kept(r, 0x60, 0x14200, false), apt_byte(r, IC_SELF + 0xa4, 1), rpv_global(0x12f83f0) = aspen_or_none(r, 0x14400), rpv_global(0x1342708) = r.next(), ic_self(0x78) = wordy_any(), ic_self(0x7c) = wordy_any(), ic_self(0xb4) = wordy_any();
    for (U k = 0; k < 2; k++) ic_self(0xa8 + k * 4) = aspen_or_none(r, 0x14500 + k * 0x40), rpq_table(0x14500 + k * 0x40, swift_table(k), {AUV(0, 7003049, AuAny, AuW, AuW)});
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
            {0x834260, clover_word, answers_of, wordy_texts({AU(834190, AuNo, AuW), {0xbced70, (void *)clover_space}, part}), {}, 20000},
            {0xce8330, clover_as_is, given_four, {AU(ce7df0, AuAny, AuW), AUC(ce7cc0, AuAt<0x14f00>), AUF(bffb60, AuAt<0x15040>, AuW, AuW), AUC(cefbb0, AuAny), AU(cef8d0, AuAt<0x14f40>, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}, AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8}, 30000},
            {0xce8760, clover_seen, given_five, {AU(ce7df0, AuAny, AuW), AUC(ce7cc0, AuAt<0x14f00>), AUF(bffb60, AuAt<0x15040>, AuW, AuW), AUC(cefbb0, AuAny), AU(cef8d0, AuAt<0x14f40>, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}, AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8}, 30000},
            {0x857090, clover_parts, given, {AUF(bec340, AuAt<AU_A>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_B>, AuW, AuW), AU(40c380, AuAt<0x15000>, AuW, AuW), AU(cc66b0, AuAny, AuW), AUF(be8fe0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x10ffa14, 0x13d2888, 0x10f2d70, 0x10f2d74, 0x10f2db0, 0x10f2db4}, 20000},
            {0x96a630, clover_looks, nothing, {AU(cc1c60, AuAny, AuW), {0x8534a0, (void *)alkanet_look}, AUC(425920, AuAt<0x14e00>), AU(9f8b40, AuAny, AuW, AuW, AuW), AU(cd6480, AuAny, AuW), AUF(bec340, AuAt<AU_A>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_B>, AuW, AuW), AU(40c380, AuAt<0x15000>, AuW, AuW), AU(cc66b0, AuAny, AuW), AUF(be8fe0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x10ffa14, 0x13d2888, 0x10f2d70, 0x10f2d74, 0x10f2db0, 0x10f2db4}, 20000},
            {0xcecc40, clover_copies, nothing, {AU(cc1c60, AuAny, AuW), {0x499160, (void *)tarn_begun}, AU(cd6480, AuAny, AuW), {0xbec340, (void *)alkanet_corners}, AU(ce9630, AuAny, AuW), AUC(cefbb0, AuAny), AU(cef8f0, AuAt<0x14f40>, AuW, AuW), AUC(cec500, AuAt<0x14180>), AU(ce9b30, AuAny, AuW, AuW, AuW, AuW, AuW, AuW), {0xbe8fe0, (void *)alkanet_shape}, AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8}, 30000},
            {0x45c520, clover_slider, says_two, {AUC(40a090, AuAny), AU(8d85c0, AuAny, AuW, AuW), AU(8d6fc0, AuAny, AuW, AuW), AU(8d8b40, AuAny, AuW, AuW), AU(8d7580, AuAny, AuW, AuW), AU(8d9060, AuAny, AuW, AuW), AU(8d7ac0, AuAny, AuW, AuW), AU(8d9600, AuAny, AuW, AuW), AU(8d8080, AuAny, AuW, AuW)}, {}, 30000},
            {0x71e6c0, clover_meet, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {AU(71d0a0, BasilSo, AuW, AuW, AuW, AuW), AU(71d0f0, BasilSo, AuW, AuW, AuW, AuW), AU(71d140, BasilSo, AuW, AuW, AuW, AuW), AU(71d190, BasilSo, AuW, AuW, AuW, AuW), AU(71d1e0, BasilSo, AuW, AuW, AuW, AuW), AU(71d250, BasilSo, AuW, AuW, AuW, AuW), AU(71d2c0, BasilSo, AuW, AuW, AuW, AuW), AU(71d520, BasilSo, AuW, AuW, AuW, AuW), AU(71d590, BasilSo, AuW, AuW, AuW, AuW), AU(71d600, BasilSo, AuW, AuW, AuW, AuW), AU(71d670, BasilSo, AuW, AuW, AuW, AuW), AU(71d330, BasilSo, AuW, AuW, AuW, AuW, AuW), AU(71d3d0, BasilSo, AuW, AuW, AuW, AuW, AuW), AU(71d480, BasilSo, AuW, AuW, AuW, AuW, AuW)}, {}, 40000},
            {0x61ffe0, clover_message, given, wordy_texts({handle, let_go, no_handle, AU(61ef90, AuAny, AuW, AuW), AU(47cee0, AuAt<0x14800>, AuW, AuW, AuW, AuW, AuW), AU(ce4770, AuAny, AuW, AuW), AU(61f3f0, AuAny, AuW)}), {0x12f0168, 0x12f016c, 0x12f0170, 0x12f0174, 0x10edd40, 0x10edd44, 0x10edd48, 0x10edd4c}, 20000},
            {0x854330, clover_sizes, answers_of, {{0x84e420, (void *)&clover_grown<0x84e420>}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0xddcf99, (void *)&h6sv<0xddcf99, U, U, U, U, U>}}, {}, 20000},
            {0x8ff790, clover_sizes, answers_of, {{0x8fe030, (void *)&clover_grown<0x8fe030>}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW), {0xddcf99, (void *)&h6sv<0xddcf99, U, U, U, U, U>}}, {}, 20000},
            {0x809210, clover_file, clover_read_on, {{0xbe5020, (void *)clover_reads}, AU(be40b0, CloverPlace, AuW), AU(be4090, AuAny, AuW, AuW)}, {}, 20000},
            {0x723c20, clover_map, given, {let_go, AU(7231b0, AuAny, AuW, AuW), {0xbcdfd0, (void *)re_alloc}, {0xddcf99, (void *)clover_squares}}, {}, 20000},
            {0x801fe0, clover_park, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); }, {AU(801e30, AuMaybe<0x14000>, AuW), packs, {0x809210, (void *)clover_number}, AUF(7fb420, BasilSo, AuW, AuW, AuW), {0x8001b0, (void *)clover_let_off}, AUC(bce000, AuAny, AuW)}, {0x130ac24, 0x130ac28, 0x1103ba0}, 60000},
            {0x7f0d00, clover_heap, given, {}, {0x10f0668, 0x10f066c, 0x10f0670, 0x10f0674}, 20000},
            {0xc303c0, clover_textures, given, {{0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {0x13e69b8, 0x13e69bc}, 20000},
            {0x8d9ef0, clover_list, given_two, {{0xbe4060, (void *)clover_writes}}, {}, 20000},
            {0xbc2ef0, clover_models, answers_three, {{0xbd4060, (void *)clover_corner}, AUC(bce010, AuAny, AuW), AUF(bf3ba0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUF(bce020, AuAny, AuW, AuW, AuW)}, {}, 30000},
            {0xc3ad70, clover_sections, given_four, wordy_texts({AU(c30fc0, AuAny, AuW), {0xc311c0, (void *)clover_placed}, AU(c51360, AuAny, AuW), AU(c53340, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0xc34850, (void *)lupin_warned}, bytes_room}), {0x13d0df2}, 30000},
            {0x875880, clover_beneath, given_six, {AU(8752e0, BasilMostly, AuW, AuW, AuW), {0x827530, (void *)clover_inside}, {0x8750c0, (void *)clover_hole}, AU(827930, AuAny, AuW), AUC(40a090, AuAt<0x14c00>), known, over, {0x85cae0, (void *)&basil_com<0x85cae0, U>}, AUC(40a010, AuAny), AU(71be20, BasilSo, AuW, AuW, AuW, AuW, AuW)}, {}, 40000},
            {0x5f2b20, clover_layout, nothing, {let_go, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(800940, AuAny, AuW)}, {}, 20000},
            {0x826a80, clover_waiting, nothing, {let_go, {0x664810, (void *)clover_referred}, AU(825b60, AuAny, AuW)}, {0x130b5c8, 0x130b588}, 20000},
            {0xa1f550, clover_tool, nothing, wordy_texts({AU(a1f840, AuAny, AuW, AuW), AU(a1cda0, AuAny, AuW), AU(a1eba0, AuAny, AuW), AU(cd2b50, AuAny, AuW), AU(800940, AuAny, AuW)}), {0x12f83f0, 0x1342708}, 20000},
        });
    }
#endif
