// Sixteen larger functions: a building's plan, litter, surfaces, a building bought, shaders, what a model lacks, a plan of the land, an entrance, a piece's opposite, a design allowed, a flight, objects read back, a piece drawn, jets, a batch (forever/src/rewrite/repeats_zzzzzf.cpp).
#if EQUIV_PART == 1
// a plan
template <U AT> static U __thiscall yarrow_listed(U self, U *place) {   // (put in a list, as a rule)
    h6_note<AT>(self, h6_at(place));
    if (dev_next() % 3) place[0] = ic_p(0x14900), place[1] = *arena<U>(0x14904), *(U *)(uintptr_t)place[1] = (U)(uintptr_t)place, *arena<U>(0x14904) = *(U *)(uintptr_t)place[1];
    return dev_next();
}
static void yarrow_plan(Rng &r) {
    strewn_args(r, 3), nt_handles(), arena<U>(0x60)[0] = ic_p(0x14000), rpv_global(0x1306444) = 0, rpv_global(0x10ef72c) = ic_p(0x14980), *arena<U>(0x14980) = ic_p(0x14990), *arena<U>(0x14994) = ic_p(0x14980), quick_link(0xd4, 0);
    for (U k : {1u, 2u}) arena<U>(0x60)[k] = (r.next() & ~0xffu) | (U)r.range(0, 1);
    tarn_class<0x10e00>(r, 0x14000, swift_table(0), {{0x20, (void *)&yarrow_listed<7002930>}, {0x1c, (void *)&yarrow_listed<7002931>}}, r.range(0, 2) ? 1 : 0, 0), apt_byte(r, 0x14040, 3);
    *arena<U>(0x14900) = ic_p(0x14910), *arena<U>(0x14904) = ic_p(0x14920), *arena<U>(0x14920) = ic_p(0x14900);   // (always in a list: the original stops where it is in none)
    ic_self(0xe8) = ic_p(0x149a0), ic_self(0xec) = ic_p(0x149b0), *arena<U>(0x149a4) = ic_p(IC_SELF + 0xe8), *arena<U>(0x149b0) = ic_p(IC_SELF + 0xe8);
    for (U k = 0; k < 4; k++) ic_self(0xf4 + k * 4) = r.range(0, 2) ? r.next() : ~0u;
}
// litter
static U __thiscall yarrow_found(U self, U **all, U **name) { return dev_note(0x661660, self), nb_note(0x661661, *all), nb_note(0x661662, *name), dev_next() % 3 ? ic_p(AU_B) : 0; }
static U __thiscall yarrow_asked(U self, U *all) { return dev_note(0x881f60, self), nb_note(0x881f61, all), dev_next(); }
static void yarrow_litter(Rng &r) { strewn_args(r, 1), arena<U>(0x60)[0] = (U)r.range(0, 3); for (U k = 0; k < 4; k++) rpv_global(0xf6fc78 + k * 4) = r.range(0, 4) ? (U)(uintptr_t)re_one_of(RE_WORDS) : 0; }
// surfaces
static U __thiscall yarrow_surface(U self, U **to, U which, U model) { return h6_note<7002932>(self, which, model), *to = re_text(re_one_of(RE_WORDS)), dev_next(); }
static void yarrow_surfaces(Rng &r) {
    strewn_args(r, 5), rpv_global(0x10ffa14) = r.next(), ic_self(0xc) = ic_p(0x14000), *arena<U>(0x14000) = r.range(0, 2) ? r.next() | 0x800 : r.next(), *arena<U>(0x14014) = (U)r.range(-1, 4), *arena<U>(0x14018) = ic_p(0x14040);
    for (U k = 0; k < 4; k++) *arena<U>(0x14040 + k * 4) = ic_p(0x14080 + k * 4), *arena<U>(0x14080 + k * 4) = r.range(0, 7) ? 3 : 2;
    rpq_table(IC_SELF + 8, swift_table(0), {{4, (void *)&yarrow_surface}, AUV(0xc, 7002933, AuUpTo<5>, AuW, AuW)});
}
// a building bought
static void yarrow_bought(Rng &r) {
    strewn_args(r, 1), apt_byte(r, IC_SELF + 0x8c, 9);
    if (r.range(0, 5)) apt_set(IC_SELF + 0x8c, (uint8_t)0);
    rpv_global(0x1305dd8) = r.range(0, 1) ? ic_p(AU_D) : 0, *arena<U>(AU_D + 0x58) = (U)r.range(-1, 4), *arena<U>(AU_D + 0x68) = (r.next() & ~1u) | (r.range(0, 4) == 0), rpv_global(0x1310ef8) = r.next(), rpv_global(0x12f56d4) = aspen_id(r), rpv_global(0x10edcb8) = aspen_id(r);
    rpq_table(IC_SELF, swift_table(0), {AUV(0, 7002934, AuAny, AuW, AuW), AUV(0x40, 7002935, AuUpTo<3>, AuW)});
}
// a shader
static U __thiscall yarrow_how(U self, U **to, U key, U version) { return h6_note<0xc4c570>(self, key, version), *to = re_text(re_one_of(RE_WORDS), true), dev_next(); }
static U __thiscall yarrow_shader(U maker, U self, U version, U **how, U a, U b, U c, U d) { return h6_note<7002936>(maker, self, version, a, b, c, d), nb_note(7002936, *how), dev_next() % 6 ? ic_p(0x15000) : 0; }
static U __thiscall yarrow_kept(U known, const U *key, const U *which) {
    h6_note<0xc47380>(known, key[0], key[1], key[2], key[3], *which);
    for (U k = 0; k < (key[3] >> 16); k++) dev_note(0xc47381, ((const uint8_t *)(uintptr_t)key[4])[k]);
    return dev_next();
}
static void yarrow_shaders(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14010) = ic_p(0x14060), *arena<uint16_t>(0x14040) = (uint16_t)r.range(0, 5);
    for (U k = 0; k < 7; k++) *arena<uint16_t>(0x14000 + k * 2) = (uint16_t)r.range(0, 5);
    if (r.range(0, 1)) *arena<uint16_t>(0x14000) = 0;
    *arena<uint16_t>(0x1400e) = (uint16_t)r.range(0, 20), ic_self(8) = ic_p(AU_A), ic_self(0x28) = ic_p(0x14200), ic_self(0x38) = ic_p(0x14240), ic_self(0x48) = ic_p(0x14280), ic_self(0x5c) = (U)r.range(0, 4), ic_self(0x68) = ic_p(0x14100), ic_self(0xc8) = (U)r.range(0, 7);
    rpq_table(AU_A, swift_table(0), {{0x1c, (void *)&yarrow_shader}});
    for (U k = 0; k < 6; k++) {
        const U its = 0x15000 + k * 0x40;
        *arena<U>(0x14100 + k * 4) = ic_p(0x15000 + (k ? k : 1) * 0x40), rpq_table(its, swift_table(1), {AUV(0, 7002937, AuAny, AuW, AuW)}), *arena<uint16_t>(its + 0x2c) = (uint16_t)(r.range(0, 5) == 0), *arena<uint16_t>(its + 0x2e) = (uint16_t)(r.range(0, 5) == 0);
    }
}
// what a model lacks
static U __thiscall yarrow_started(U **to, const char *from) { return nb_note(0x40a6e0, *to), h9c_note(0x40a6e0, from), dev_next(); }
static int __cdecl yarrow_print(char *to, const char *how, U lod, U a, U b, U c) {   // (a part is lacking: its kind, then which; or how many, its kind, and the ending)
    h9c_note(0xddcdb5, how), dev_note(0xddcdb6, lod);
    const bool is_fixed = strstr(how, "Fixed") != nullptr;
    const char *const kind = (const char *)(uintptr_t)(is_fixed ? a : b);
    dev_note(0xddcdb7, is_fixed ? b : a), h9c_note(0xddcdb8, kind);
    if (!is_fixed) h9c_note(0xddcdb9, (const char *)(uintptr_t)c);
    return strcpy(to, dev_next() % 9 ? kind : ""), (int)strlen(to);
}
static void yarrow_lacks(Rng &r) {
    strewn_args(r, 1), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14000) = wordy_any(), apt_set(IC_SELF + 0xf, (uint8_t)r.range(0, 4));
    for (U k = 0; k < 2; k++)
        for (U j = 0; j < 3; j++) {
            const U its = IC_SELF + (k ? 0x38 : 0x1c) + j * 8;
            apt_set(its, (uint8_t)r.range(0, 3)), apt_set(its + 1, (uint8_t)r.range(0, 4)), *arena<U>(its + 4) = ic_p(0x14100 + (k * 3 + j) * 0x40);
        }
    const int full = r.range(0, 9);
    for (U k = 0; k < 0x60; k++) *arena<U>(0x14100 + k * 4) = r.range(0, full) ? r.next() | 1 : 0;
}
// a plan of the land
static U __thiscall yarrow_world(U room, U a, U b, U c) { return h6_note<0x8d63a0>(room, a, b, c), rpv_global(0x1311650) = ic_p(AU_A), dev_next(); }
static U __thiscall yarrow_plan_room(U *to, U size) { return h6_note<0x671ab0>((U)(uintptr_t)to, size), *to = (U)(uintptr_t)re_alloc(size), dev_next(); }
static void yarrow_land(Rng &r, U at) { *arena<U>(at + 0x54) = ic_p(0x14000), apt_byte(r, at + 0x2c, 1), apt_set(0x14004, (uint8_t)r.range(1, 7)), apt_set(0x14005, (uint8_t)r.range(1, 7)), *arena<U>(0x14024) = ic_p(0x14100); }
static void yarrow_marked(Rng &r) {
    strewn_args(r, 0), rpv_global(0x1311650) = r.range(0, 2) ? ic_p(AU_A) : 0, rpv_global(0x1306c98) = ic_p(AU_B), yarrow_land(r, AU_A);
    const int few = r.range(0, 20);
    for (U k = 0; k < 64; k++) apt_byte(r, 0x14112 + k * 0x18, 0), *arena<uint8_t>(0x14112 + k * 0x18) = (uint8_t)((r.next() & ~0x10) | (r.range(0, few) == 0) * 0x10);
}
// an entrance
static U __thiscall yarrow_shape(int *to, U shape) { h6_note<0x8439b0>(shape); for (U k = 0; k < 6; k++) to[k] = (int)(dev_next() % 5) - 2; return to[2] = to[0] + (int)(dev_next() % 3), to[3] = to[1] + (int)(dev_next() % 3), dev_next(); }
static void yarrow_joins(Rng &r) {
    strewn_args(r, 9), arena<U>(0x60)[0] = (U)r.range(-1, 6), arena<U>(0x60)[1] = (U)r.range(-1, 6), arena<U>(0x60)[2] = ic_p(0x15000), arena<U>(0x60)[4] = ic_p(0x15010), arena<U>(0x60)[7] = ic_p(0x15020), arena<U>(0x60)[8] = (r.next() & ~0xffu) | (r.range(0, 2) != 0);
    ic_self(0) = (U)r.range(0, 4), ic_self(4) = (U)r.range(0, 4), ic_self(8) = ic_self(0) + (U)r.range(0, 3), ic_self(0xc) = ic_self(4) + (U)r.range(0, 3), ic_self(0x18) = r.range(0, 1) ? r.next() | 0xf : r.next(), apt_byte(r, IC_SELF + 0x28, 1), yarrow_land(r, AU_A);
    for (U k = 0; k < 64; k++) *arena<uint8_t>(0x14112 + k * 0x18) = (uint8_t)(r.next() | (r.range(0, 1) * 2));
}
// a piece's opposite
static U __thiscall yarrow_opposite(U *to, U **name, U from, U how) { return nb_note(0x5bfe80, *name), dev_note(0x5bfe81, from), dev_note(0x5bfe82, how), to[0] = dev_next(), to[1] = 1, to[2] = 2, to[3] = 3, to[4] = 4, to[5] = 5, to[6] = 6, dev_next(); }
static void yarrow_opposites(Rng &r) {
    strewn_args(r, 1), ic_self(8) = r.range(0, 9) ? ic_p(AU_A) : 0, *arena<U>(AU_A + 0x18) = r.range(0, 9) ? r.next() | 0x400000 : r.next(), *arena<U>(AU_A + 0xe4) = (U)r.range(r.range(0, 5) ? 3 : 1, 4), *arena<U>(AU_A + 0x170) = r.range(0, 9) ? ic_p(0x14000) : 0, *arena<U>(0x14000) = r.range(0, 4) ? (U)(uintptr_t)re_one_of(RE_WORDS) : 0;
    for (U at : {0x34u, 0x3cu}) ic_self(at) = aspen_id(r), *arena<U>(0x14800 + at) = r.range(0, 1) ? 0 : r.next();
}
// a design
static void *__stdcall yarrow_opened(const char *name, U a, U b, U c, U d, U e, U f) { return h9c_note(7002938, name), h6_note<7002938>(a, b, c, d, e, f), (void *)(uintptr_t)dev_next(); }
static U __stdcall yarrow_info(U file, U *to) { h6_note<7002939>(file); for (U k = 0; k < 13; k++) to[k] = dev_next(); return dev_next() % 3; }
static U __stdcall yarrow_closed(U file) { return h6_note<7002940>(file), dev_next(); }
static int __fastcall yarrow_checked(U file, U *packs, int *kind, uint8_t *is_not) { return h6_note<0x802330>(file), *packs = dev_next(), *kind = (int)dev_next(), *is_not = (uint8_t)dev_next(), (int)(dev_next() % 5) - 2; }
static void yarrow_design(Rng &r) {
    strewn_args(r, 1), ic_self(0xd4) = ic_p(0x14000), ic_self(0xd8) = (U)r.range(-1, 4), ic_self(0xe0) = wordy_any(), apt_byte(r, IC_SELF + 0xe4, 5), apt_byte(r, IC_SELF + 0xe6, 1), rpv_global(0x130ac24) = (r.next() & ~0xffu) | (U)r.range(0, 1), rpv_global(0x130ac28) = r.next() | r.next();
    if (r.range(0, 5)) apt_set(IC_SELF + 0xe4, (uint8_t)0);
    rpv_global(0xf26120) = (U)(uintptr_t)&yarrow_opened, rpv_global(0xf26124) = (U)(uintptr_t)&yarrow_info, rpv_global(0xf26144) = (U)(uintptr_t)&yarrow_closed;
    for (U k = 0; k < 4; k++) *arena<U>(0x14018 + k * 0x1c) = (U)r.range(-1, r.range(0, 5) ? 1 : 3);
    *arena<U>(0x1440c) = r.range(0, 2) ? r.next() & rpv_global(0x130ac28) : 1u << r.range(0, 31), *arena<U>(0x14410) = (U)r.range(-1, 3), apt_byte(r, 0x14414, 1), apt_byte(r, 0x14415, 1);
    if (r.range(0, 1)) apt_set(0x14414, (uint8_t)0);
}
// a flight
static void yarrow_flight(Rng &r) {
    strewn_args(r, 1), nt_handles(), arena<U>(0x60)[0] = r.range(0, 2) ? 0 : r.next() | 1, quick_link(0xe0, 0), quick_link(0xf8, 1), ic_self(0xfc) = ic_p(0x1c240), *arena<U>(0x1c24c) = r.range(0, 5) ? ic_p(0x14000) : 0, ic_self(0xe4) = ic_p(0x1c260), *arena<U>(0x1c26c) = r.range(0, 5) ? ic_p(0x14400) : 0;
    rpv_global(0x130b5c8) = 0, rpv_global(0x1310f90) = 1, rpv_global(0x12f83f0) = r.next(), ic_self(0x118) = (U)r.range(-1, 2), ic_self(0x124) = aspen_id(r);
    tarn_class<0x10e00>(r, 0x14000, swift_table(0), {AUV(0, 7002941, AuAny, AuW, AuW)}, r.range(0, 5) ? 1 : 0, 0), tarn_class<0x10e80>(r, 0x14400, swift_table(1), {}, r.range(0, 5) ? 2 : 0, 0);
}
// objects read back
static U __thiscall yarrow_past(U from, uint8_t *to, U size) {
    h6_note<0x809210>(from, size), ((U *)(uintptr_t)from)[1] += size;
    if (size == 2) *(uint16_t *)to = (uint16_t)(dev_next() % 5 ? dev_next() % 9 : 0xfd + dev_next() % 5);
    else if (size == 4) *(U *)to = dev_next() % 4;
    else for (U k = 0; k < size; k++) to[k] = (uint8_t)('a' + dev_next() % 26);
    return dev_next();
}
static U __fastcall yarrow_which(const char *const *name, U map, U last, U *which, U *also) { return h9c_note(0x7fb900, *name), h6_note<0x7fb900>(map, last), *which = dev_next() % 4, *also = *which, (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static U __thiscall yarrow_list(U *list, U many) { return h6_note<0x7fb620>((U)(uintptr_t)list, many), list[0] = ic_p(0x15800), list[1] = many, dev_next(); }
static U __fastcall yarrow_head(U from, U *to) { return h6_note<0x806610>(from), to[0] = dev_next(), to[1] = dev_next(), strcpy((char *)(to + 4), re_one_of(RE_WORDS)), strcpy((char *)(to + 0x60), re_one_of(RE_WORDS)), dev_next(); }
static U __thiscall yarrow_maker(U kind, const char *name) { return h6_note<0x808800>(kind), h9c_note(0x808801, name), dev_next() % 3 ? ic_p(0x15400) : 0; }
static U __thiscall yarrow_makes(U self, const char *name, U a, U b, U from) { return h6_note<7002942>(self, a, b, from), h9c_note(7002942, name), dev_next(); }
static U __fastcall yarrow_kind(const char *name) { return h9c_note(0x8061c0, name), dev_next() % 5 ? ic_p(0x15200) : 0; }
static U __stdcall yarrow_ready(U a, U b) { return h6_note<7002943>(a, b), dev_next() % 3 ? ic_p(AU_A) : 0; }
static void yarrow_objects(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14000), arena<U>(0x60)[1] = ic_p(0x15000);
    const U length = r.range(0, 3) ? (U)r.range(0, 9) : (U)r.range(0xfd, 0x102), before = (U)r.range(0, 5);
    *arena<U>(0x14008) = (U)r.range(-3, 50), *arena<U>(0x14004) = *arena<U>(0x14008) + before - (r.range(0, 5) == 0 ? 0x1000 : 0), *arena<U>(0x1400c) = *arena<U>(0x14008) + (r.range(0, 2) ? 0x200 : (U)r.range(0, 20));
    for (U k = 0; k < 0x200; k++) apt_set(0x14014 + k, (uint8_t)r.range('A', 'Z'));
    const U at = 0x14014 + before;
    *arena<uint16_t>(at) = (uint16_t)length, *arena<U>(at + 2 + length) = (U)r.range(0, 3);
    *arena<U>(0x15008) = ic_p(0x15100);
    for (U k = 0; k < 4; k++) *arena<U>(0x15100 + k * 4) = r.range(0, 3) ? ic_p(0x15200) : 0;
    apt_byte(r, 0x15204, 1), *arena<U>(0x15238) = (U)(uintptr_t)&yarrow_ready, rpq_table(0x15400, swift_table(0), {{4, (void *)&yarrow_makes}}), rpq_table(AU_A, swift_table(1), {AUV(0, 7002944, AuAny, AuW, AuW)});
}
static void yarrow_objects_of(Rng &r) { yarrow_objects(r), arena<U>(0x60)[1] = r.range(0, 1) ? 0 : (U)(uintptr_t)re_one_of(RE_WORDS); }
// a piece drawn
static void yarrow_drawn(Rng &r) {
    strewn_args(r, 2), arena<U>(0x60)[0] = ic_p(0x14600), *arena<U>(AU_B + 0x54) = ic_p(0x14000), *arena<U>(AU_B + 0x50) = (U)r.range(-1, 2), *arena<U>(0x14000) = ic_p(0x14010), *arena<U>(0x14028) = ic_p(0x14040), *arena<U>(0x14040) = ic_p(0x14080), *arena<U>(0x14080) = r.range(0, 3) ? 0 : (U)r.range(1, 4), *arena<U>(0x14088) = ic_p(0x140c0), *arena<U>(0x140e0) = (U)r.range(-1, 3), *arena<U>(0x140e8) = ic_p(0x14100);
    for (U k = 0; k < 4; k++) *arena<U>(0x14100 + k * 4) = ic_p(0x14140 + k * 0x20);
    apt_byte(r, 0x1466c, 1), *arena<U>(0x14668) = ic_p(0x14300), *arena<U>(0x14658) = ic_p(0x14200), *arena<U>(0x1420c) = r.next() | 1, rpv_global(0x13d0db8) = ic_p(0x14f00), rpv_global(0x130bb34) = r.next();
    rpq_table(0x14f00, swift_table(3), {AUV(0xac, 7002945, AuAny, AuW, AuW, AuW)});
}
// jets
static int __cdecl yarrow_said(U line, U across, const char *how, U what) {
    dev_note(0x496c60, line), dev_note(0x496c61, across), h9c_note(0x496c62, how);
    if (strstr(how, "%s")) h9c_note(0x496c63, (const char *)(uintptr_t)what);
    if (strstr(how, "%d")) dev_note(0x496c64, what);
    return 0;
}
static void yarrow_jets(Rng &r) { strewn_args(r, 0), rpv_global(0x1103b9c) = r.range(0, 9) ? r.next() | 1 : 0, ic_self(0x10) = r.range(0, 9) ? r.next() | 1 : r.next(), broom_list(IC_SELF + 0x14, 0x14000, (U)r.range(0, 4)), ic_self(0x30) = (U)r.range(-1, 3), ic_self(0x34) = (U)r.range(-1, 0x14); }
// a batch
static void yarrow_batch(Rng &r) {
    strewn_args(r, 1), tarn_models(r), arena<U>(0x60)[0] = ic_p(0x14000), *arena<U>(0x14074) = ic_p(0x14100), *arena<U>(0x14080) = (U)r.range(-1, 3), *arena<U>(0x14084) = (U)r.range(1, 99), *arena<U>(0x14088) = (U)r.range(1, 99);
    for (U k = 0; k < 4; k++) *arena<U>(0x14104 + k * 8) = (U)r.range(0, 2);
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
            {0x72e1e0, yarrow_plan, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; }, {handle, let_go, AU(72d2d0, AuAny, AuW), AUC(40a010, AuAt<AU_A>), AU(71bfe0, AuAny, AuW, AuB, AuB), AU(736010, AuAny, AuW), AU(72cde0, AuAny, AuW, AuW), AU(736060, AuAny, AuW), AU(729040, AuAny, AuW, AuW), AU(7371c0, AuAny, AuW), AU(72df40, AuAny, AuW, AuW), AU(735fd0, AuMaybe<0x14c00>, AuW), AUF(42e720, AuAny, AuW, AuW), AU(736a90, AuAny, AuW, AuW), AU(72e420, AuAny, AuW, AuB)}, {0x1306444, 0x10ef72c}, 20000},
            {0x79d4f0, yarrow_litter, [](void *fn) { return ((U(__fastcall *)(U))fn)(arena<U>(0x60)[0]); }, wordy_texts({all_there, AUC(8839b0, AuAt<AU_A>), {0x661660, (void *)yarrow_found}, {0x881f60, (void *)yarrow_asked}}), {0xf6fc78, 0xf6fc7c, 0xf6fc80, 0xf6fc84}, 10000},
            {0x867c80, yarrow_surfaces, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]) & 0xff; }, wordy_texts({all_there, same, AU(40c380, AuAny, AuW, AuW), AU(cc7200, AuYes, AuW, AuW, AuW, AuW, AuW, AuW)}), {0x10ffa14}, 20000},
            {0x72c280, yarrow_bought, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, wordy_texts({all_there, ref_gone, box, {0x6a6ac0, (void *)nb_told}, AU(7295e0, AuYes, AuW), AU(727380, AuUpTo<3>, AuW), AUC(6c1da0, AuAt<AU_D>), AU(6bdf10, AuAny, AuW), AU(727550, AuAny, AuW), AU(726930, AuAny, AuW, AuOutW<4>), AU(6bce00, AuYes, AuW, AuW, AuW, AuW, AuW), AU(874cf0, AuAny, AuW, AuW, AuW, AuW, AuW), AU(7261f0, AuYes, AuW), AU(717c80, AuAny, AuW, AuW), AU(726ea0, AuAny, AuW, AuW), AUF(6c34e0, AuAny, AuW, AuIn<4>)}), {0x1305dd8, 0x1310ef8, 0x12f56d4, 0x10edcb8}, 20000},
            {0xc4d7a0, yarrow_shaders, answers_of, wordy_texts({all_there, {0xbcdfd0, (void *)re_alloc}, AU(c47500, AuMaybe<0x14040>, AuW, AuW), AU(c48370, AuUpTo<2>, AuW, AuH), {0xc4c570, (void *)yarrow_how}, AU(c46ce0, AuUpTo<2>, AuW, AuW), AU(c46970, AuUpTo<2>, AuW, AuW), AU(c48db0, AuAny, AuW, AuW), {0xc47380, (void *)yarrow_kept}, AU(c484a0, AuAny, AuW), AU(c48640, AuAny, AuW)}), {}, 30000},
            {0x7bfff0, yarrow_lacks, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, wordy_texts({all_there, room, {0x40a6e0, (void *)yarrow_started}, {0xddcdb5, (void *)yarrow_print}}), {}, 10000},
            {0x7ae350, yarrow_marked, answers, {all_there, {0x8d63a0, (void *)yarrow_world}, AU(800860, AuAny, AuW), AU(8d41b0, AuAny, AuW, AuW, AuW), {0x671ab0, (void *)yarrow_plan_room}}, {0x1311650, 0x1306c98}, 20000},
            {0x80b260, yarrow_joins, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]) & 0xff; }, {{0x8439b0, (void *)yarrow_shape}, AU(843d10, AuAny, AuIn<6>, AuW, AuW), AUC(40a090, AuAt<AU_A>), AU(800860, AuAny, AuW)}, {}, 50000},
            {0x5d0a00, yarrow_opposites, answers_of, wordy_texts({all_there, narrow, source_gone, AU(bd14b0, AuAt<AU_B>, AuW, AuOutW<13>), {0x5bfe80, (void *)yarrow_opposite}, AU(5d08a0, AuAt<0x14800>, AuW, AuB, AuIn<7>, AuW, AuW, AuW, AuW, AuB, AuW, AuW, AuW, AuW), AU(5c6e30, AuYes, AuW), AU(59af70, AuAny, AuW, AuW, AuW, AuW, AuW, AuIn<7>, AuW, AuB, AuW, AuW, AuW), AU(bd1880, AuAny, AuIn<7>)}), {}, 20000},
            {0x6857f0, yarrow_design, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, arena<U>(0x60)[0]) & 0xff; }, wordy_texts({all_there, room, AU(80a7f0, AuAny, AuW), AU(456140, AuAt<0x14400>, AuW, AuW, AuW, AuW), {0x802330, (void *)yarrow_checked}}), {0xf26120, 0xf26124, 0xf26144, 0x130ac24, 0x130ac28}, 30000},
            {0x8424d0, yarrow_flight, given, {alloc, handle, let_go, AU(880f60, AuAny, AuW), AU(8417f0, AuFirst, AuW, AuW, AuW), AU(6b1330, AuAny, AuW, AuW, AuW), AU(6b0990, AuAny, AuW)}, {0x130b5c8, 0x1310f90, 0x12f83f0, 0x10f07c0, 0x10f07c4, 0x10f07c8, 0x10f087c, 0x10f0880, 0x10f0884}, 20000},
            {0x7fc100, yarrow_objects, answers_two, {alloc, {0x809210, (void *)yarrow_past}, {0x7fb900, (void *)yarrow_which}, {0x7fb620, (void *)yarrow_list}, {0x806610, (void *)yarrow_head}, {0x808800, (void *)yarrow_maker}, AU(806960, AuAny, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0x8015a0, yarrow_objects_of, answers_two, {alloc, {0x809210, (void *)yarrow_past}, {0x8061c0, (void *)yarrow_kind}, {0xde22df, (void *)broom_compared}, {0x7fb620, (void *)yarrow_list}, {0x806610, (void *)yarrow_head}, {0x808800, (void *)yarrow_maker}, AU(806960, AuAny, AuW, AuW, AuW, AuW)}, {}, 20000},
            {0x5ba900, yarrow_drawn, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]) & 0xff; }, {AU(846ae0, AuAt<AU_B>, AuW), AU(41b040, AuAt<0x14380>, AuW), AU(402c40, AuAny, AuOutW<4>, AuW, AuW, AuW, AuW), AUF(cccc70, AuAny, AuW, AuIn<16>, AuIn<4>), AUC(cec500, AuAt<AU_C>), AU(cec560, AuAny, AuW, AuW, AuW, AuW), {0x5bab50, (void *)kelp_begun}, AU(ceff50, AuAny, AuW, AuIn<16>, AuW)}, {0x13d0db8, 0x130bb34}, 10000},
            {0x93c6f0, yarrow_jets, nothing, {{0x496c60, (void *)yarrow_said}, AU(939870, AuAny, AuW, AuIn<1>, AuIn<1>)}, {0x1103b9c}, 10000},
            {0x858970, yarrow_batch, [](void *fn) { return ((void(__stdcall *)(U))fn)(arena<U>(0x60)[0]), 0u; }, {AUF(bec340, AuAt<AU_A>, AuW, AuW, AuW), AUF(bffb60, AuAt<AU_B>, AuW, AuW), AU(40c380, AuAt<0x15000>, AuW, AuW), AU(cc66b0, AuAny, AuW), AUF(be8fe0, AuAt<AU_C>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(cd63a0, AuAny, AuW, AuW, AuW)}, {0x13d0db8, 0x10ffa14, 0x13d2888, 0x10f2d70, 0x10f2d74, 0x10f2db0, 0x10f2db4}, 20000},
        });
    }
#endif
