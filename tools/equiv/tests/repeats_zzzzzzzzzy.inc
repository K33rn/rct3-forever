// Families of a few (forever/src/rewrite/repeats_zzzzzzzzzy.cpp).
#if EQUIV_PART == 1
enum : U { MEADOWSWEET_A = 0x14000, MEADOWSWEET_B = 0x15000, MEADOWSWEET_C = 0x16000, MEADOWSWEET_D = 0x17000, MEADOWSWEET_E = 0x18000, MEADOWSWEET_TO = 0x100 };
// libraries
static NhStream *__fastcall meadowsweet_opened(NhStream *to, const char *path, NhStream as) { return ra_letters(0xbdaa50, path), dev_note(0xbdaa50, as.w[0]), to->w[0] = dev_next(), to; }
#define MEADOWSWEET_LIBRARIES AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbdaa50, (void *)meadowsweet_opened}, {0xbd9c10, (void *)nh_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), AU(bdbe60, AuAny, AuW, AuW), {0xbd9ba0, (void *)dawn_stream_from}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, AU(bd1880, AuAny, AuIn<3>)
static U *__thiscall meadowsweet_found(U *to, const char *name, U library, U how) { h6_note<0x44e2a0>(library, how), ra_letters(0x44e2a0, name); for (U k = 0; k < 7; k++) to[k] = dev_next(); return to; }
static void meadowsweet_library(Rng &r) { strewn_args(r, 0); for (U at : {0x1cu, 0x24u}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, 1) * r.range(1, 255)); }
// classes
#define MEADOWSWEET_KINDS AU(966450, AuAny, AuW), AU(967c10, AuAny, AuW, AuW), {0xbeca40, (void *)h9d_event}, AU(becc10, AuAny, AuW, AuX), AU(bec5e0, AuAny, AuX), {0xbcdfd0, (void *)rc_room}, {0xddcf99, (void *)&knapweed_com<0xddcf99, U, U, U, U>}
template <U GLOBAL> static void meadowsweet_maker(Rng &r) {
    strewn_args(r, 0), rc_noise(r, IC_SELF, IC_SELF + 0x40), rpv_global(GLOBAL) = ic_p(MEADOWSWEET_A), *arena<U>(0x60) = r.range(0, 1) ? ic_p(MEADOWSWEET_B) : 0;
    for (U its : {(U)MEADOWSWEET_A, (U)MEADOWSWEET_B}) *arena<uint8_t>(its + 4) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
}
static U meadowsweet_made(void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); }
// a ride's ways in and out
static void meadowsweet_stations(Rng &r) {
    strewn_args(r, 1), rpv_global(0x12f5338) = 0, swift_ref(r, IC_SELF, 0x218, ic_p(MEADOWSWEET_A), 0, 0), *arena<U>(MEADOWSWEET_A + 0x44) = (U)r.range(-1, 4);
    rpq_table(IC_SELF, swift_table(0), {AUV(0x120, 7004522, AuAny, AuW)}), rpq_table(MEADOWSWEET_B, swift_table(3), {AUV(0, 7004523, AuAny, AuW, AuW)});
    if (r.range(0, 1)) *arena<U>(0x60) &= ~0xffu;
}
#define MEADOWSWEET_STATIONS {AU(5316a0, AuMaybe<MEADOWSWEET_B>, AuW, AuW), AU(531730, AuMaybe<MEADOWSWEET_B>, AuW, AuW), AU(534970, AuAny, AuW, AuW, AuW, AuW), AU(532e30, AuAny, AuW, AuW), AU(557c20, AuAny, AuW), AU(55ad30, AuAny, AuW, AuW), AU(5590a0, AuAny, AuW, AuW), AU(559140, AuAny, AuW, AuW)}, {0x12f5338}
static U meadowsweet_as(void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }
// tools for dragging
static void meadowsweet_tool(Rng &r) { strewn_args(r, 2), *arena<U>(0x2c) = 0x8000; }
#define MEADOWSWEET_TOOL {{0xbcdfc0, (void *)rc_room}, {0xbd1940, (void *)h9d_id}, AU(69a830, AuAny, AuW), AU(683060, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<1>, AuIn<1>)}, {}
// texts
static U *__thiscall meadowsweet_widened(U *to, const char *from) { return ra_letters(0xbcf850, from), to[0] = 1, to[1] = (U)strlen(from), to[2] = dev_next(), to[3] = dev_next(), to; }
static U *__thiscall meadowsweet_narrow(U *to, const char *from) { return ra_letters(0xbcfb10, from), to[0] = 1, to[1] = (U)strlen(from), to[2] = dev_next(), to[3] = dev_next(), to; }
static U *__thiscall meadowsweet_wide(U *to, const uint16_t *from) { for (; *from; from++) dev_note(0xbcf7d0, *from); return dev_note(0xbcf7d0, 0), to[0] = 1, to[1] = 0, to[2] = dev_next(), to[3] = dev_next(), to; }
static int __cdecl meadowsweet_printed(char *to, const char *form, ...) {
    ra_letters(0xddcdb5, form);
    const U *its = (const U *)(&form + 1);
    for (const char *one = form; *one; one++)
        if (*one == '%') for (U k = one[1] == 'f' ? 2 : 1; k; k--) dev_note(0xddcdb5, *its++);
    return to[0] = 'n', to[1] = (char)('a' + dev_next() % 26), to[2] = 0, 2;
}
#define MEADOWSWEET_TEXTS {0xbcdfc0, (void *)re_alloc}, {0xbcf850, (void *)meadowsweet_widened}, {0xbcfb10, (void *)meadowsweet_narrow}, {0xbcf7d0, (void *)meadowsweet_wide}, {0xddcdb5, (void *)meadowsweet_printed}, AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)
static void meadowsweet_given(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(0x60) = (U)r.range(-2, 4), ic_self(0x2c) = (U)r.range(-1, 4), ic_self(0x38) = ic_p(MEADOWSWEET_A), ic_self(0x124) = aspen_or_none(r, MEADOWSWEET_A), ic_self(0x34) = aspen_or_none(r, MEADOWSWEET_B);
    for (U k = 0; k < 5; k++) *arena<U>(MEADOWSWEET_A + k * 4) = ic_p(MEADOWSWEET_C + k * 0x20);
    *arena<U>(MEADOWSWEET_B + 0x24) = ic_p(MEADOWSWEET_C);
}
static U meadowsweet_gives(void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(MEADOWSWEET_TO)); }
static std::vector<U> meadowsweet_settings() {
    std::vector<U> all;
    for (U k = 0; k < 25; k++) all.push_back(0x10ed668 + k * 0x14), all.push_back(0x10ed66c + k * 0x14);
    for (U k = 0; k < 30; k++) all.push_back(0x10ed860 + k * 0x14), all.push_back(0x10ed864 + k * 0x14);
    for (U k = 0; k < 81; k++) all.push_back(0x10edab8 + k * 8), all.push_back(0x10edabc + k * 8);
    return all;
}
static void meadowsweet_lines(Rng &r) {
    strewn_args(r, 1), *arena<U>(0x2c) = 0x8000, *arena<U>(0x64) = (U)(r.range(0, 1) ? r.range(-2, 31) : r.range(0, 1) ? r.range(22, 31) : r.range(-1, 82));
    for (U k = 0; k < 25; k++) { const U its = 0x10ed668 + k * 0x14; rpv_global(its) = (U)r.range(-3, 3), rpv_global(its + 4) = (U)r.range(-3, 3); }
    for (U k = 0; k < 30; k++) { float *const its = (float *)(uintptr_t)(0x10ed860 + k * 0x14); its[0] = (float)r.range(-2, 2), its[1] = its[0] + (const float[]){0, 0, 0.001f, -0.001f, 0.00099f, 0.0011f, -3, 7}[r.range(0, 7)]; }
    for (U k = 0; k < 81; k++) { const U its = 0x10edab8 + k * 8; rpv_global(its) = (U)r.range(0, 1) * r.next(), rpv_global(its + 4) = (r.next() & ~0xffu) | (U)r.range(0, r.range(0, 9) ? 1 : 2); }
}
static U meadowsweet_line(void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }
static void meadowsweet_number(Rng &r) { strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(0x60) = (U)r.range(-3, 20); }
static U meadowsweet_named(void *fn) {   // (where it goes is in esi)
    U its = (U)(uintptr_t)fn;
    __asm__ volatile("pushl %2\n\tcall *%0" : "+a"(its) : "S"(arena<void>(MEADOWSWEET_TO)), "r"(*arena<U>(0x60)) : "ecx", "edx", "memory", "cc");
    return its;
}
// lists let go
template <U AT> static void meadowsweet_list(Rng &r) {
    const U many = (U)r.range(0, 4);
    strewn_args(r, 0), sumac_nodes(IC_SELF + AT, MEADOWSWEET_A, many, MEADOWSWEET_B, 0x40), *arena<U>(MEADOWSWEET_C) = (U)r.range(1, 2), ic_self(0) = ic_p(MEADOWSWEET_C);
    for (U k = 0; k < many; k++) { willow_beside(MEADOWSWEET_B + 8 + k * 0x40, MEADOWSWEET_B + 0x400 + k * 0x10); if (r.range(0, 4) == 0) *arena<U>(MEADOWSWEET_A + 8 + k * 0x10) = 0; }
    if (AT == 0x38) for (U k = 0; k < 2; k++) ic_self(0x50 + k * 4) = aspen_or_none(r, MEADOWSWEET_D + k * 0x40), rpq_table(MEADOWSWEET_D + k * 0x40, swift_table(0), {AUV(0, 7004524, AuAny, AuW, AuW)});
}
#define MEADOWSWEET_LISTS {AU(8055c0, AuAny, AuW, AuW), AUC(bce000, AuAny, AuW), AUC(bce010, AuAny, AuW), AU(7eb450, AuAny, AuW), AU(63ab90, AuAny, AuW), AU(bd99e0, AuAny, AuW)}, {}
// lights
template <U AT> static void meadowsweet_lights(Rng &r) {
    strewn_args(r, 0), ic_self(AT) = ic_p(MEADOWSWEET_A), ic_self(AT + 4) = (U)r.range(-1, 4), ic_self(AT + 8) = ic_p(MEADOWSWEET_B), *arena<U>(MEADOWSWEET_B + 4) = ic_p(MEADOWSWEET_C);
    ic_self(0xc8) = ic_p(MEADOWSWEET_B), *arena<U>(MEADOWSWEET_D + 4) = ic_p(MEADOWSWEET_A), *arena<U>(MEADOWSWEET_D + 0xc) = (U)r.range(-1, 4);
}
#define MEADOWSWEET_LIGHTS {AU(b0e0f0, AuAny, AuW, AuW), AU(b24190, AuAny, AuW, AuW)}, {}
// land
static void meadowsweet_edge(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), *arena<U>(0x14c24) = ic_p(MEADOWSWEET_E), au_floats(r, IC_SELF + 0x68, IC_SELF + 0x6c, 30), *arena<U>(0x60) = (U)r.range(0, *arena<uint8_t>(0x14c04) - 1), *arena<U>(0x64) = (U)r.range(-1, *arena<uint8_t>(0x14c05));
    for (U k = 0; k < 90; k++) au_floats(r, MEADOWSWEET_E + k * 0x18, MEADOWSWEET_E + k * 0x18 + 0x10, 9), *arena<U>(MEADOWSWEET_E + k * 0x18 + 0x14) = (U)r.range(0, 1) * r.next();
}
#define MEADOWSWEET_EDGE {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(8dce20, AuYes, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(8dcde0, AuAny, AuW, AuW, AuW), AU(41cd80, AuUpTo<3>, AuW, AuW)}, {0x1311650}
static U meadowsweet_two(void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; }
// what is referred to
static void meadowsweet_refers(Rng &r) {
    strewn_args(r, 2), nt_handles();
    U k = 0;
    for (U at : {0u, 0x88u, 0x9cu}) germander_reference(IC_SELF + at, swift_table(2), MEADOWSWEET_A + k++ * 0x10);
    rpq_table(0x1f0, swift_table(2), {AUV(0, 7004525, AuAny, AuW)}), rc_noise(r, 0x80, 0x94), *arena<U>(0x84) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
}
struct MeadowsweetGiven { U words[5]; };
#define MEADOWSWEET_REFERS {{0x805700, (void *)nt_handle}, AU(8055c0, AuAny, AuW, AuW), {0x40f730, (void *)reed_gone}}, {}
// keys of a cache
static void meadowsweet_keys(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13f7084) = (r.next() & ~0xffu) | (U)(r.range(0, 3) == 0);
    for (U k = 0; k < 6; k++) *arena<U>(MEADOWSWEET_A + k * 4) = (U)r.range(-1, 1), *arena<U>(MEADOWSWEET_B + k * 4) = r.range(0, 2) ? *arena<U>(MEADOWSWEET_A + k * 4) : (U)r.range(-1, 1);
}
static U meadowsweet_compared(void *fn) { return ((U(__fastcall *)(void *, void *))fn)(arena<void>(MEADOWSWEET_A), arena<void>(MEADOWSWEET_B)); }
#define MEADOWSWEET_KEYS {AU(644d20, AuAny, AuW), AU(cc47a0, AuAny, AuW), AUF(cc4aa0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {0x13f7084}
static void meadowsweet_cached(Rng &r) { strewn_args(r, 6), *arena<U>(0x2c) = 0x8000; }
#define MEADOWSWEET_CACHE {0xbcdfc0, (void *)rc_room}, AU(cc2110, AuAny, AuW)
// bones
static U __fastcall meadowsweet_hook(U its, U more, float *bone, U is_after) {
    h6_note<7004526>(its, more, h6_at(bone), is_after);
    for (U k = 0; k < 16; k++) dev_note(7004526, h6_v(bone[k]));
    return bone[dev_next() % 16] = rpx_float(), dev_next();
}
static void meadowsweet_bones(Rng &r) {
    strewn_args(r, 0);
    const int many = r.range(1, 6), leading = r.range(0, many), tracks = r.range(0, 3);
    U *const self = &ic_self(0), *const its = arena<U>(MEADOWSWEET_A);
    self[0] = ic_p(MEADOWSWEET_A), self[1] = ic_p(MEADOWSWEET_B), self[5] = ic_p(MEADOWSWEET_A + 0x100), self[6] = ic_p(MEADOWSWEET_A + 0x200), self[7] = ic_p(MEADOWSWEET_A + 0x300), self[8] = (U)r.range(0, 4);
    its[1] = (U)tracks, its[2] = ic_p(MEADOWSWEET_A + 0x400), its[9] = (U)many, its[10] = (U)leading, its[11] = ic_p(MEADOWSWEET_A + 0x500), its[12] = ic_p(MEADOWSWEET_C);
    for (U k = 0; k < 3; k++) *arena<uint8_t>(MEADOWSWEET_A + 0x100 + k * 8) = (uint8_t)(r.range(0, 1) * r.range(1, 255)), *arena<U>(MEADOWSWEET_A + 0x400 + k * 4) = ic_p(MEADOWSWEET_A + 0x600 + k * 0x20);
    for (U k = 0; k < 4; k++) *arena<void *>(MEADOWSWEET_A + 0x200 + k * 0x10) = (void *)meadowsweet_hook, *arena<uint8_t>(MEADOWSWEET_A + 0x20c + k * 0x10) = (uint8_t)r.range(0, 1);
    int bone = r.range(-1, 1);
    for (U k = 0; k < 7; k++, bone += r.range(1, 2)) *arena<U>(MEADOWSWEET_A + 0x300 + k * 8) = (U)bone, *arena<U>(MEADOWSWEET_A + 0x304 + k * 8) = (U)r.range(0, 3);
    for (U k = 0; k < 6; k++) *arena<U>(MEADOWSWEET_A + 0x500 + k * 4) = k ? (U)r.range(0, (int)k - 1) : 0;
    for (U from : {(U)MEADOWSWEET_B, (U)MEADOWSWEET_C}) au_floats(r, from, from + 0x180, 2);
}
// keys by time
static U __fastcall meadowsweet_blend(float *to, const float *from, const float *until, float part) { for (U k = 0; k < 3; k++) dev_note(0xc5a1f0, h6_v(from[k])), dev_note(0xc5a1f0, h6_v(until[k])), to[k] = rpx_float(); return dev_note(0xc5a1f0, h6_v(part)), dev_next(); }
static void meadowsweet_times(Rng &r) {
    strewn_args(r, 0);
    const U many = (U)r.range(0, 9);
    const bool is_packed = r.range(0, 1);
    ic_self(0) = many | (U)is_packed << 31, ic_self(4) = ic_p(MEADOWSWEET_A);
    int time = r.range(0, 900);
    float all = (float)time / 4096;
    for (U k = 0; k < 10; k++, time += r.range(0, 5) ? r.range(1, 5000) : 0) {
        if (is_packed) *arena<uint16_t>(MEADOWSWEET_A + k * 8 + 6) = (uint16_t)time;
        else au_floats(r, MEADOWSWEET_A + k * 0x10, MEADOWSWEET_A + k * 0x10 + 12, 7), *arena<float>(MEADOWSWEET_A + k * 0x10 + 12) = (float)time / 4096;
        if (k < many && r.range(0, 2)) all = (float)time / 4096;
    }
    *arena<float>(0x60) = r.range(0, 2) ? all + r.real(-0.5f, 1) : all;
}
static U meadowsweet_timed(void *fn) { return ((U(__thiscall *)(void *, void *, U, float))fn)(AU_SELF, arena<void>(MEADOWSWEET_TO), 0u, *arena<float>(0x60)); }
// sounds
static std::vector<U> meadowsweet_sounds_kept() {
    std::vector<U> all = {0x13e6cf4, 0x13e6cf0, 0x13e6cd8, 0x13e6c54, 0x13e6ce0, 0x13e6ce4, 0x10f3204, 0x10f32c0, 0x10f32bc, 0x13e6c38, 0x10f31fc, 0x13e6cec, 0x13e6ce8, 0x13e6c3c, 0x13e6c98};
    for (U k = 0; k < 32; k++) all.push_back(0x13e6bb8 + k * 4);
    return all;
}
static uint64_t __cdecl meadowsweet_now() { return dev_note(0xc1a8c0, 1), (uint64_t)dev_next() << 32 | (rpv_global(0x13e6ce0) + dev_next() % 200000); }
static U __fastcall meadowsweet_read_on(U which) { return dev_note(0xc52570, which & 0xff), rpv_global(0x10f3204) += dev_next() % 9000, dev_next(); }
static int __cdecl meadowsweet_says(const char *form, U many) { return ra_letters(0xde073a, form), dev_note(0xde073a, many), 0; }
static void meadowsweet_sounds(Rng &r) {
    strewn_args(r, 0), rpv_global(0x13e6cf4) = r.next(), rpv_global(0x13e6cd8) = ic_p(MEADOWSWEET_A), rpq_table(MEADOWSWEET_A, swift_table(0), {AUV(8, 7004527, AuAny, AuW), AUV(4, 7004528, AuAny, AuW)});
    for (U at : {0x13e6cf0u, 0x13e6c54u, 0x13e6ce0u, 0x13e6ce4u, 0x13e6c38u, 0x13e6ce8u, 0x13e6c3cu}) rpv_global(at) = r.next();
    const U clock = r.range(0, 9) ? r.next() : 0;
    rpv_global(0x10f3204) = clock, rpv_global(0x10f32c0) = (U)r.range(0, 2), rpv_global(0x10f32bc) = r.range(0, 3) ? 0xff : (U)r.range(0, 31), *(float *)(uintptr_t)0x10f31fc = r.real(0, 1), *(float *)(uintptr_t)0x13e6cec = r.real(0, r.range(0, 1) ? 0.1f : 0.5f), rpv_global(0x13e6c98) = ic_p(MEADOWSWEET_B + 0x40);
    const int none = r.range(0, 9);
    for (U k = 0; k < 32; k++) {
        U *const its = arena<U>(MEADOWSWEET_B + k * 0x40);
        rpv_global(0x13e6bb8 + k * 4) = ic_p(MEADOWSWEET_B + k * 0x40);
        its[2] = (U)r.range(0, 2), *(float *)&its[3] = (float)r.range(0, 2), its[4] &= ~0x2020u;
        if (r.range(0, 9) < none) its[4] |= 0x2000;
        if (r.range(0, 3) == 0) its[4] |= 0x20;
        its[5] = r.range(0, 4) ? 5 : 4, its[8] = clock + (U)r.range(-500000, 2000000), *(float *)&its[9] = (float)r.range(-1, 3);
    }
}
#define MEADOWSWEET_SOUNDS {0xc1a8c0, (void *)meadowsweet_now}, {0xc52570, (void *)meadowsweet_read_on}, {0xde073a, (void *)meadowsweet_says}
static void meadowsweet_coming(Rng &r) {
    meadowsweet_sounds(r), ic_self(0) = r.range(0, 4) ? 0 : (U)r.range(-1, 3), ic_self(4) = ic_p(MEADOWSWEET_D), ic_self(8) = ic_p(MEADOWSWEET_E), rpq_table(MEADOWSWEET_D, swift_table(1), {AUV(0, 7004529, AuAny, AuW, AuW)}), *arena<U>(MEADOWSWEET_D + 0x1c) = r.range(0, 7) ? 7 : (U)r.range(0, 9), *arena<U>(MEADOWSWEET_D + 0x34) = aspen_or_none(r, MEADOWSWEET_E + 0x400);
    for (U its : {(U)MEADOWSWEET_E, MEADOWSWEET_E + 0x400u}) *arena<U>(its + 0x28) = ic_p(MEADOWSWEET_A);
    sumac_nodes(MEADOWSWEET_E + 0xcc, MEADOWSWEET_E + 0x800, (U)r.range(0, 4), MEADOWSWEET_E + 0xa00, 0x20);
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
            {0x403130, meadowsweet_library, nothing, {MEADOWSWEET_LIBRARIES}, {}, 4000},
            {0x403780, meadowsweet_library, nothing, {MEADOWSWEET_LIBRARIES}, {}, 4000},
            {0x44e930, meadowsweet_library, [](void *fn) { return ((U(__thiscall *)(void *))fn)(AU_SELF); }, {MEADOWSWEET_LIBRARIES, {0x44e2a0, (void *)meadowsweet_found}}, {}, 4000},
            {0x92eb70, meadowsweet_library, nothing, {MEADOWSWEET_LIBRARIES}, {}, 4000},
            {0x9681d0, meadowsweet_maker<0x133d088>, meadowsweet_made, {MEADOWSWEET_KINDS}, {0x133d088}, 6000},
            {0x970b40, meadowsweet_maker<0x133d12c>, meadowsweet_made, {MEADOWSWEET_KINDS}, {0x133d12c}, 6000},
            {0x976880, meadowsweet_maker<0x133f36c>, meadowsweet_made, {MEADOWSWEET_KINDS}, {0x133f36c}, 6000},
            {0x979c30, meadowsweet_maker<0x133fddc>, meadowsweet_made, {MEADOWSWEET_KINDS}, {0x133fddc}, 6000},
            {0x534ce0, meadowsweet_stations, nothing, MEADOWSWEET_STATIONS, 10000},
            {0x534d80, meadowsweet_stations, nothing, MEADOWSWEET_STATIONS, 10000},
            {0x5376c0, meadowsweet_stations, meadowsweet_as, MEADOWSWEET_STATIONS, 10000},
            {0x537760, meadowsweet_stations, meadowsweet_as, MEADOWSWEET_STATIONS, 10000},
            {0x683810, meadowsweet_tool, meadowsweet_as, MEADOWSWEET_TOOL, 5000},
            {0x748f50, meadowsweet_tool, meadowsweet_as, MEADOWSWEET_TOOL, 5000},
            {0x9a9af0, meadowsweet_tool, meadowsweet_as, MEADOWSWEET_TOOL, 5000},
            {0xb42850, meadowsweet_tool, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U))fn)(a[1] % 4 ? AU_SELF : nullptr, a[0]), 0u; }, MEADOWSWEET_TOOL, 5000},
            {0x683e60, meadowsweet_given, meadowsweet_gives, {MEADOWSWEET_TEXTS}, {}, 5000},
            {0xc3c790, meadowsweet_given, [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(MEADOWSWEET_TO), *arena<U>(0x60)); }, {MEADOWSWEET_TEXTS}, {}, 5000},
            {0xcafb20, meadowsweet_given, meadowsweet_gives, {MEADOWSWEET_TEXTS}, {}, 5000},
            {0x479a20, meadowsweet_lines, meadowsweet_line, {MEADOWSWEET_TEXTS}, meadowsweet_settings(), 8000},
            {0x479b20, meadowsweet_lines, meadowsweet_line, {MEADOWSWEET_TEXTS}, meadowsweet_settings(), 8000},
            {0x479c30, meadowsweet_lines, meadowsweet_line, {MEADOWSWEET_TEXTS}, meadowsweet_settings(), 8000},
            {0x47a260, meadowsweet_lines, meadowsweet_line, {MEADOWSWEET_TEXTS}, meadowsweet_settings(), 8000},
            {0x510520, meadowsweet_number, meadowsweet_named, {MEADOWSWEET_TEXTS}, {}, 3000},
            {0x591220, meadowsweet_number, meadowsweet_named, {MEADOWSWEET_TEXTS}, {}, 3000},
            {0x81d120, meadowsweet_number, meadowsweet_named, {MEADOWSWEET_TEXTS}, {}, 3000},
            {0x6710b0, meadowsweet_list<0x40>, nothing, MEADOWSWEET_LISTS, 6000},
            {0x7ab680, meadowsweet_list<0x50c>, nothing, MEADOWSWEET_LISTS, 6000},
            {0x871940, meadowsweet_list<0x38>, nothing, MEADOWSWEET_LISTS, 6000},
            {0xa9d390, meadowsweet_list<0x54>, nothing, MEADOWSWEET_LISTS, 6000},
            {0xb24540, meadowsweet_lights<0x98>, nothing, MEADOWSWEET_LIGHTS, 5000},
            {0xb69f20, meadowsweet_lights<0x174>, nothing, MEADOWSWEET_LIGHTS, 5000},
            {0xb7b460, meadowsweet_lights<0x98>, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(MEADOWSWEET_D)), 0u; }, MEADOWSWEET_LIGHTS, 5000},
            {0x8ddaf0, meadowsweet_edge, meadowsweet_two, MEADOWSWEET_EDGE, 30000},
            {0x8ddea0, meadowsweet_edge, meadowsweet_two, MEADOWSWEET_EDGE, 30000},
            {0x4aa670, meadowsweet_refers, [](void *fn) { return ((void(__thiscall *)(void *, MeadowsweetGiven))fn)(AU_SELF, *arena<MeadowsweetGiven>(0x80)), 0u; }, {AU(8055c0, AuAny, AuW, AuW), AU(40f730, AuAny, AuIn<5>)}, {}, 5000},
            {0x82a7b0, meadowsweet_refers, meadowsweet_as, MEADOWSWEET_REFERS, 5000},
            {0x98b9f0, meadowsweet_refers, meadowsweet_two, MEADOWSWEET_REFERS, 5000},
            {0xcc1880, meadowsweet_keys, meadowsweet_compared, MEADOWSWEET_KEYS, 10000},
            {0xcc2d40, meadowsweet_keys, meadowsweet_compared, MEADOWSWEET_KEYS, 10000},
            {0xcc3eb0, meadowsweet_keys, meadowsweet_compared, MEADOWSWEET_KEYS, 10000},
            {0xcc4f80, meadowsweet_keys, meadowsweet_compared, MEADOWSWEET_KEYS, 10000},
            {0xcc1f30, meadowsweet_cached, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]); }, {MEADOWSWEET_CACHE, AUF(cc1990, AuNo, AuW, AuW, AuW, AuW, AuW, AuW), AU(cc1ab0, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW)}, {}, 5000},
            {0xcc4da0, meadowsweet_cached, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {MEADOWSWEET_CACHE, AUF(cc5050, AuUpTo<2>, AuW, AuW, AuW), AU(cc50e0, AuAny, AuW, AuW, AuW, AuW)}, {}, 5000},
            {0xcc5700, meadowsweet_cached, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); }, {MEADOWSWEET_CACHE, AUF(cc3f80, AuUpTo<2>, AuW, AuW, AuW), AU(cc4010, AuAny, AuW, AuW, AuW, AuW)}, {}, 5000},
            {0xcc8490, meadowsweet_bones, nothing, {AU(cc6f00, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 30000},
            {0xcc8810, meadowsweet_bones, nothing, {AU(cc6f00, AuAny, AuW, AuW, AuW, AuW, AuW)}, {}, 30000},
            {0xc5abc0, meadowsweet_times, meadowsweet_timed, {}, {}, 40000},
            {0xc5af00, meadowsweet_times, meadowsweet_timed, {{0xc5a1f0, (void *)meadowsweet_blend}}, {}, 40000},
            {0xc536d0, meadowsweet_sounds, [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; }, {MEADOWSWEET_SOUNDS}, meadowsweet_sounds_kept(), 40000},
            {0xc56320, meadowsweet_coming, nothing, {MEADOWSWEET_SOUNDS, AU(c55910, AuAny, AuW), AU(c50920, AuMaybe<MEADOWSWEET_E + 0xc00>, AuW), AU(c51260, AuAny, AuW, AuW, AuW), AU(c501d0, AuAny, AuW, AuW)}, meadowsweet_sounds_kept(), 40000},
        });
    }
#endif
