// Long functions that say the same thing again and again, the twenty-third lot (forever/src/rewrite/repeats_w.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- what is about to be built, drawn: the plan at 0x400, what it draws with from 0x1c000, its shapes from 0x1d800
static const U RPX_DEVICE = 0x1c000, RPX_GROUND = 0x1c200, RPX_GRID = 0x1c300, RPX_POINTED = 0x1c400, RPX_WATER = 0x1c600, RPX_BUFFERS = 0x1c700, RPX_CORNERS = 0x1c800, RPX_NUMBERS = 0x1ca00, RPX_PICTURES = 0x1cb00, RPX_SETTINGS = 0x1d000,
               RPX_ADVERTS = 0x1d200, RPX_THING = 0x1d300, RPX_SHOWN = 0x1d800, RPX_SHAPES = 0x1da00, RPX_MESHES = 0x1dc00, RPX_LISTS = 0x1de00, RPX_PIECES = 0x1df00, RPX_WHOSE = 0x1e200, RPX_SQUARES = 0x1e600, RPX_FLAGS = 0x1e700;
static const std::vector<U> RPX_GLOBALS = {0x13d0db8, 0x1400304, 0x14002fc, 0x1311650, 0x1342708, 0x133a270, 0x13d0e34, 0x1103c58, 0x13d0e04, 0x1106e38, 0x1103b60, 0x1103be0, 0x10ffa14, 0x10ff9c4, 0x10f2bac, 0x10f2bb0};
static U rpx_picture() { return ic_p(RPX_PICTURES + dev_next() % 4 * 0x40); }
template <U AT, U MANY> static void rpx_words(const void *from) { for (U i = 0; i < MANY; i++) dev_note(AT, ((const U *)from)[i]); }
static float rpx_float() { return (float)(int32_t)(dev_next() % 2001 - 1000) / 7; }
static void __thiscall rpx_lamp(void *self, float *to, U a) { h6_note<0x700007c>((U)(uintptr_t)self, a); for (U c = 0; c < 3; c++) for (U k = 0; k < 4; k++) to[2 + c * 4 + k] = rpx_float(); }
static void __thiscall rpx_lit(void *self, U a, const U *lamp) { h6_note<0x7000088>((U)(uintptr_t)self, a), rpx_words<0x7000088, 13>(lamp); }
static void __thiscall rpx_placed(void *self, U a, const U *matrix) { h6_note<0x70000b8>((U)(uintptr_t)self, a); if (a == 2) dev_note(0x70000b8, (U)(uintptr_t)matrix); else rpx_words<0x70000b8, 16>(matrix); }
static void __fastcall rpx_nearer(U self) { dev_note(0xcd75c0, self), dev_note(0xcd75c0, rpv_global(0x14002fc)), dev_note(0xcd75c0, rpv_global(0x1400304)); }
static void __fastcall rpx_begins(U self) { dev_note(0x9fcaf0, self); if (dev_next() % 2) rpv_global(0x13d0db8) = ic_p(RPX_DEVICE + 0x40); }   // (another device from here on)
static void __thiscall rpx_corners(void *self, float *to, U x, U y) {
    h6_note<0x700002c>((U)(uintptr_t)self, x, y);
    for (U i = 0; i < 4; i++) dev_note(0x700002c, ((U *)to)[i * 4 + 3]), to[i * 4] = rpx_float(), to[i * 4 + 1] = rpx_float(), to[i * 4 + 2] = rpx_float();
}
static U __thiscall rpx_wet(void *self, U x, U y, U *which, float *level) {
    h6_note<0x93da00>((U)(uintptr_t)self, x, y);
    *which = dev_next(), *level = rpx_float();
    return (dev_next() & ~0xffu) | (dev_next() % 3 == 0);
}
static U rpx_shared(U k) { return *arena<U>(RPX_BUFFERS + k * 0x40 + 4) = (dev_next() & 0xffff0000) | (1 + dev_next() % 2), ic_p(RPX_BUFFERS + k * 0x40); }
static U __fastcall rpx_vertices(U many, U kind, U how) { dev_note(0xbec340, many), dev_note(0xbec340, kind), dev_note(0xbec340, how); return rpx_shared(0); }
static U __fastcall rpx_numbers(U many, U how) { dev_note(0xbffb60, many), dev_note(0xbffb60, how); return rpx_shared(1); }
static U __fastcall rpx_drawn(U kind, U a, U b, U c, U d, U e, U f, U g, U h, U i) { h6_note<0xbe8fe0>(a, kind, b, c, d, e, f, g, h), dev_note(0xbe8fe0, i); return rpx_shared(2); }
static U __thiscall rpx_opened(void *self, U a, U many, U b) {
    h6_note<0x7000008>((U)(uintptr_t)self, a, many, b);
    return dev_next() % 6 ? ic_p(self == arena<void>(RPX_BUFFERS) ? RPX_CORNERS : RPX_NUMBERS) : 0;
}
static U __thiscall rpx_named(U *self, const char *name, U a, U b) { h6_note<0x403f30>(0, (U)(uintptr_t)name[0], (U)(uintptr_t)name[9], (U)strlen(name), a, b & 0xff), self[2] = rpx_picture(); return (U)(uintptr_t)self; }
static void __fastcall rpx_named_gone(U *self) { h6_note<0xbd1880>(0, self[2]); }
static U __thiscall rpx_setting(void *self, U *const *name) {
    const char *const chars = (const char *)(uintptr_t)(*name)[3];
    h6_note<0xbdf1a0>((U)(uintptr_t)self, (U)strlen(chars), (U)chars[0], (U)chars[9]);
    return ic_p(RPX_SETTINGS + (U)(strlen(chars) / 4 - 2) * 0x20);
}
static void __thiscall rpx_set(void *self, U kind, const U *to) {
    h6_note<0x4377e0>((U)(uintptr_t)self, kind & 0xffff);
    if ((kind & 0xff) == 0x1c) rpx_words<0x4377e0, 16>(to);
    else rpx_words<0x4377e0, 1>(to);
}
static U __thiscall rpx_advert(void *self, U which, U how) { h6_note<0x463530>((U)(uintptr_t)self, which, how); return dev_next() % 5 ? ic_p(RPX_THING) : 0; }
static U __thiscall rpx_kind_of(void *self) { h6_note<0x7000004>((U)(uintptr_t)self); return dev_next() % 5 ? ic_p(RPX_THING + 0x60) : 0; }
static U __thiscall rpx_part_place(void *self) { h6_note<0x7000005>((U)(uintptr_t)self); return ic_p(RPX_THING + 0x100); }
template <U AT> static U __fastcall rpx_own(U whose) { dev_note(AT, h6_v(whose)); return AT == 0xcc1c60 && *arena<U>(RPX_FLAGS) && dev_next() % 3 == 0 ? 0 : rpx_picture(); }
static void __thiscall rpx_coloured(void *self, U *to, U flags) { h6_note<0x42dd30>((U)(uintptr_t)self, *to, flags); if (dev_next() % 3) *to = rpx_picture(); }
template <U AT, U MANY> static U __thiscall rpx_way(U *self, const U *a, const U *b, const U *c, const U *d, const U *e, const U *f, U, U, U, U, U, U, U, U, U, U) {
    const U *const all[] = {a, b, c, d, e, f};
    for (U i = 0; i < MANY; i++) dev_note(AT, h6_v(*all[i]));
    return (U)(uintptr_t)self;
}
static U __cdecl rpx_factory() { dev_note(0xcec500, 1); return ic_p(RPX_FLAGS + 0x40); }
static U __cdecl rpx_lighting() { dev_note(0x425920, 1); return ic_p(RPX_FLAGS + 0x60); }
static U __thiscall rpx_mesh(void *self, U mesh, U none, const U *place) { h6_note<0xcec560>((U)(uintptr_t)self, mesh, none), rpx_words<0xcec560, 16>(place); return ic_p(RPX_FLAGS + 0x80); }
static U __thiscall rpx_bent(void *self, U each, U many, U none, const U *place) { h6_note<0xcec090>((U)(uintptr_t)self, each, many, none), rpx_words<0xcec090, 16>(place); return ic_p(RPX_FLAGS + 0xa0); }
static void __thiscall rpx_piece(void *self, const U *place, U which) { h6_note<0xceff50>((U)(uintptr_t)self, which), rpx_words<0xceff50, 16>(place); }
static void __fastcall rpx_posed(U pose, U which) { dev_note(0xccc5d0, pose), dev_note(0xccc5d0, which); }
static void __thiscall rpx_ground_lit(void *self, float *to) { h6_note<0x8bdf80>((U)(uintptr_t)self); for (U i = 0; i < 16; i++) to[i] = rpx_float(); }
static void __thiscall rpx_billboard(void *self, const U *where, U width, U height, U colour, const U *up, const U *part) {
    h6_note<0x4093d0>((U)(uintptr_t)self, width, height, colour), rpx_words<0x4093d0, 3>(where), rpx_words<0x4093d1, 3>(up), rpx_words<0x4093d2, 4>(part);
}
static void rpx_floats(Rng &r, U from, U to) { for (U at = from; at < to; at += 4) *arena<float>(at) = (float)r.range(-9000, 9000) / 11; }
static void rpx_plan(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x1c000, 0x1e800);
    for (U k : {0u, 0x40u}) rpq_table(RPX_DEVICE + k, 0x1c080, {{0x44, (void *)&h6tv<0x7000044, U>}, {0x7c, (void *)rpx_lamp}, {0x88, (void *)rpx_lit}, {0xac, (void *)&h6tv<0x70000ac, U, U>}, {0xb0, (void *)&h6tv<0x70000b0, U, U>}, {0xb8, (void *)rpx_placed}});
    rpv_global(0x13d0db8) = ic_p(RPX_DEVICE), rpv_global(0x1400304) = r.next(), rpv_global(0x14002fc) = r.next();
    rpv_global(0x1311650) = r.range(0, 5) ? ic_p(RPX_GROUND) : 0, *arena<U>(RPX_GROUND + 0x54) = ic_p(RPX_GRID);
    rpq_table(RPX_GRID, 0x1c320, {{0x2c, (void *)rpx_corners}}), rpq_table(rpv_at(RPV_LAST), 0x1c320, {{0x2c, (void *)rpx_corners}});
    // the pointer over an area, the water
    rpv_global(0x1342708) = r.range(0, 5) ? ic_p(RPX_POINTED) : 0, *arena<U>(RPX_POINTED) = r.range(0, 5) ? ic_p(RPX_POINTED + 0x20) : 0;
    *arena<uint8_t>(RPX_POINTED + 0x20 + 0xa4) = r.range(0, 5) != 0, *arena<U>(RPX_POINTED + 0x20 + 0x84) = r.range(0, 7) ? ic_p(RPX_POINTED + 0x100) : 0, *arena<U>(RPX_POINTED + 0x108) = ic_p(RPX_POINTED + 0x120);
    for (U k = 0; k < 4; k++) *arena<int32_t>(RPX_POINTED + 0x120 + 0x48 + k * 4) = r.range(0, 7) ? r.range(k < 2 ? 0 : 1, 3) : -1;
    rpv_global(0x133a270) = r.range(0, 3) ? ic_p(RPX_WATER) : 0;
    for (U k = 0; k < 3; k++) rpq_table(RPX_BUFFERS + k * 0x40, 0x1c7c0, {{0, (void *)&h6tv<0x7000000, U>}, {8, (void *)rpx_opened}, {0xc, (void *)&h6tv<0x700000c>}});
    rpq_table(RPX_BUFFERS + 0x80, 0x1c7e0, {{4, (void *)&h6tv<0x7000104>}});
    // pictures, settings, adverts
    for (U k = 0; k < 4; k++) {
        const U at = RPX_PICTURES + k * 0x40, frames = RPX_PICTURES + 0x100 + k * 0x20;
        *arena<uint16_t>(at + 0x30) = (uint16_t)r.range(1, 3), *arena<U>(at + 0x34) = ic_p(frames), *arena<U>(frames) = ic_p(frames + 8), *arena<U>(frames + 8) = ic_p(frames + 0x10);
    }
    rpv_global(0x10f2bac) = 4, rpv_global(0x10f2bb0) = 0;
    for (U k = 0; k < 3; k++) {
        const U at = RPX_SETTINGS + k * 0x20;
        *arena<U>(at) = ic_p(0x1d080), *arena<uint8_t>(at + 8) = (uint8_t)r.range(1, 2), *arena<uint8_t>(at + 9) = (uint8_t)(r.range(0, 2) == 0 ? r.range(2, 0x7f) : 0), *arena<uint16_t>(at + 0xa) = (uint16_t)(k * 0x10);
        if (arena<uint8_t>(at)[8] == 2 && r.range(0, 1)) arena<uint8_t>(at)[9] = 0x80;
    }
    *arena<U>(0x1d080 + 0x14) = ic_p(0x1d100);
    rpv_global(0x1103c58) = ic_p(RPX_FLAGS + 0x100 - 0x310), rc_noise(r, RPX_FLAGS + 0x100, RPX_FLAGS + 0x120);
    for (U at : {0x13d0e34u, 0x13d0e04u, 0x1103be0u, 0x10ffa14u, 0x10ff9c4u}) rpv_global(at) = r.next();
    rpv_global(0x1106e38) = ic_p(RPX_ADVERTS), *arena<U>(RPX_ADVERTS + 0x14) = ic_p(RPX_ADVERTS + 0x40), *arena<U>(RPX_ADVERTS + 0x18) = 3;
    rpq_table(RPX_THING, 0x1d3c0, {{4, (void *)rpx_kind_of}}), rpq_table(RPX_THING + 0x40, 0x1d3e0, {{0, (void *)rpx_part_place}});
    rpv_global(0x1103b60) = (U)r.range(0, 3), *arena<U>(RPX_THING + 0x60 + 0x14) = ic_p(RPX_THING + 0x90), *arena<U>(RPX_THING + 0x60 + 0x18) = 3;
    for (U k = 0; k < 4; k++) *arena<U>(RPX_THING + 0x90 + k * 4) = r.range(0, 3) ? ic_p(RPX_THING + 0xa0) : 0;
    *arena<U>(RPX_THING + 0xb0) = 0x40, rpx_floats(r, RPX_THING + 0x100, RPX_THING + 0x140);
    // the plan
    const bool only_mesh = r.range(0, 2) == 0;
    *arena<U>(RPX_FLAGS) = only_mesh;
    *arena<uint8_t>(0x60) = r.range(0, 3) != 0;
    ic_self(0xc) = ic_p(RPX_SHOWN), ic_self(0x14) = (U)(r.range(0, 9) ? r.range(1, 9) : r.range(-1, 0)), ic_self(0x18) = (U)r.range(0, 3), ic_self(0x3c) = ic_p(RPX_SQUARES), ic_self(0x44) = (U)(r.range(0, 2) ? r.range(1, 5) : r.range(-1, 0));
    for (U k = 0; k < 4; k++) {
        const U at = RPX_SHOWN + k * 0x80, shape = RPX_SHAPES + k * 0x40, mesh = RPX_MESHES + k * 0x60, lists = RPX_LISTS + k * 0x20;
        static const int KINDS[] = {0, 0, 3, 3, 4, 2, 5};
        *arena<uint8_t>(at) = r.range(0, 9) != 0, *arena<U>(at + 4) = ic_p(shape), rpx_floats(r, at + 0x20, at + 0x60);
        for (U b : {0x64u, 0x65u, 0x66u}) *arena<uint8_t>(at + b) = b == 0x64 ? r.range(0, 9) != 0 : r.range(0, 2) == 0;
        *arena<int32_t>(at + 0x68) = r.range(0, 1) ? r.range(0, 5) : -1, *arena<U>(at + 0x6c) = ic_p(RPX_WHOSE + k * 0x20), *arena<int32_t>(at + 0x74) = r.range(-2, 4);
        *arena<U>(shape) = only_mesh ? 0 : (U)KINDS[r.range(0, 6)], *arena<U>(shape + 8) = ic_p(mesh), *arena<U>(shape + 0x14) = ic_p(mesh), rpx_floats(r, shape + 0x20, shape + 0x38);
        for (U i = 0; i < 8; i++) {
            const U piece = RPX_PIECES + (U)r.range(0, 15) * 0x20;
            *arena<U>(lists + i * 4) = ic_p(piece), *arena<U>(RPX_WHOSE + k * 0x20 + i * 4) = r.range(0, 1) ? ic_p(RPX_WHOSE + 0x100 + (U)r.range(0, 7) * 4) : 0;
        }
        *arena<U>(mesh + 0x24) = (U)r.range(0, 4), *arena<U>(mesh + 0x28) = ic_p(lists);
        *arena<U>(mesh + 0x38) = (U)r.range(0, 3), *arena<U>(mesh + 0x3c) = ic_p(lists), *arena<U>(mesh + 0x44) = (U)r.range(0, 3), *arena<U>(mesh + 0x48) = ic_p(lists + 0x10);
    }
    for (U k = 0; k < 16; k++) *arena<U>(RPX_PIECES + k * 0x20 + 0xc) = (U)r.range(0, 3);
}
// ---- a piece of scenery made ready: itself at 0x400, its model at 0x1c000, what moves at 0x1c300, what the game has from 0x1c600
enum RpyAsked : U { RPY_START, RPY_END, RPY_COLOUR, RPY_WATER_START, RPY_WATER_END, RPY_WATER_BONE };
static const U RPY_MODEL = 0x1c000, RPY_LIST = 0x1c300, RPY_MOVING = 0x1c500, RPY_THINGS = 0x1c600, RPY_ASKED = 0x1c800, RPY_MOST = 0x1c804;   // (how many there are of each)
static const std::vector<U> RPY_GLOBALS = {0x1106c54, 0x1103b6c, 0x10ffa14, 0x12f46a4, 0x12f018c, 0x1341d48, 0x13d3184, 0x10edc30, 0x1310e88, 0x1310e8c, 0x1310e90};
static const char *const RPY_NAMES[][10] = {
    {"LightStart01_radius12", "simple_lightstart01_radius3cm", "medium_lightstart01_Lamp_r255g0b10_radius5", "lightstart01_medium_flexi0_radius7c", "nb_lightstart01_torch_flexi1_radius40CM", "mediumlightstart02_streetlamp_r1g22_radius9", "lightstart02_none_flexi2_radius1cm2", "lightstart01__torch", "simplelightstart01_torch_flexi3_radius2", "nblightstart03_lamps_R12B7G3_radius88m"},
    {"lightend01", "x", "lightend02_r1g1b1", "LightEnd01", "lightend01_flexi1", "", "y", "z", "q", "w"},
    {"lightcolour01_r10g20b30", "lightcolour01_flexi0", "LightColour01_Flexi1", "lightcolour02_flexi2", "lightcolour01_flexi3", "lightcolour01", "lightcolour_b1r2g345", "lightcolour01_r1g2", "lightcolour01_g1b2", "r9g9_r9b9x"},
    {"waterstart01_spout_500", "waterstart01_jet_", "waterstart02_mist_25", "waterstart01_other_7", "waterstart01", "waterstart01_spout", "WaterStart_jet_1200x", "_mist_1", "__3", ""},
    {"waterend01", "e", "f", "waterend01_jet_1", "", "g", "h", "i", "j", "k"}, {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j"}};
static void rpy_note(U at, const U *text) { dev_note(at, text[1]); for (U i = 0; i <= text[1] && i < 0x100; i++) dev_note(at, ((const uint16_t *)(uintptr_t)text[3])[i]); }
static void rpy_note_letters(U at, const char *letters) { do dev_note(at, (uint8_t)*letters); while (*letters++); }
static int __cdecl rpy_print(char *to, const char *form, U a, U b) {
    rpy_note_letters(0xddcdb5, form);
    char *const start = to;
    U given[] = {a, b}, *next = given;
    for (; *form; form++)
        if (*form != '%') *to++ = *form;
        else if (*++form == 's') for (const char *from = (const char *)(uintptr_t)*next++; *from; from++) *to++ = *from;
        else { const U n = *next++; dev_note(0xddcdb5, n); if (n > 9) *to++ = (char)('0' + n / 10 % 10); *to++ = (char)('0' + n % 10); }
    return *to = 0, (int)(to - start);
}
static int __cdecl rpy_number(const char *letters) { rpy_note_letters(0xdde5eb, letters); int n = 0; while (*letters >= '0' && *letters <= '9') n = n * 10 + (*letters++ - '0'); return n; }
static U __cdecl rpy_small(U letter) { dev_note(0xdde005, letter); return letter >= 'A' && letter <= 'Z' ? letter + 32 : letter; }
static U __thiscall rpy_bone(void *self, U *const *name, U which) {
    h6_note<0x7000004>((U)(uintptr_t)self, which), rpy_note(0x7000004, *name);
    char letters[0x40] = {};
    for (U i = 0; i < (*name)[1] && i < 0x3f; i++) letters[i] = (char)((const uint16_t *)(uintptr_t)(*name)[3])[i];
    U number = 0;
    const size_t length = strlen(letters);
    if (length > 1 && letters[length - 2] >= '0' && letters[length - 2] <= '9') number = (U)(letters[length - 2] - '0') * 10 + (U)(letters[length - 1] - '0');
    const U *const most = arena<U>(RPY_MOST);
    U &asked = *arena<U>(RPY_ASKED);
    bool is = false;
    if (!strncmp(letters, "lightstart", 10)) asked = RPY_START, is = number <= most[0];
    else if (!strncmp(letters, "lightend", 8)) asked = RPY_END, is = dev_next() % 3 != 0;
    else if (!strncmp(letters, "lightcolour", 11)) asked = RPY_COLOUR, is = which < dev_next() % 5;
    else if (!strncmp(letters, "waterstart", 10)) asked = RPY_WATER_START, is = number <= most[1];
    else if (!strncmp(letters, "waterend", 8)) asked = RPY_WATER_END, is = dev_next() % 5 != 0;
    else if (!strncmp(letters, "watertrail", 10)) asked = RPY_WATER_BONE, is = number <= most[2];
    else asked = RPY_WATER_BONE, is = number <= most[3];
    return is ? dev_next() % 1000 : ~0u;
}
static const char *__thiscall rpy_name(void *self, U bone) { h6_note<0x862480>((U)(uintptr_t)self, bone); return dev_next() % 12 ? RPY_NAMES[*arena<U>(RPY_ASKED)][dev_next() % 10] : nullptr; }
static U __thiscall rpy_place(void *self, U bone, uint8_t *kind) { h6_note<0x8619e0>((U)(uintptr_t)self, bone, (U)(uintptr_t)kind); *kind = (uint8_t)(dev_next() % 3); return dev_next(); }
static void __fastcall rpy_says(U *const *text, U *const *title) { rpy_note(0x468450, *text), rpy_note(0x468451, *title); }
static U **__fastcall rpy_named(U **to, U model) { dev_note(0xbdb590, model); *to = re_text(re_one_of(RE_WORDS)); return to; }
static U __thiscall rpy_sound(void *self, U *const *text) { h6_note<0x499e40>((U)(uintptr_t)self), rpy_note(0x499e40, *text); return dev_next(); }
template <U AT> static float __thiscall rpy_hour(void *self) { h6_note<AT>((U)(uintptr_t)self); return (float)(dev_next() % 240) / 10; }
static U __cdecl rpy_time() { dev_note(0x444090, 1); return ic_p(RPY_THINGS); }
static U __cdecl rpy_factory() { dev_note(0x425920, 1); return ic_p(RPY_THINGS + 0x20 - 0x78); }
static void __thiscall rpy_own_place(void *self, float *to) { h6_note<0x860790>((U)(uintptr_t)self); for (U i = 0; i < 16; i++) to[i] = rpx_float(); }
static U __thiscall rpy_shown_light(void *self, U a, U b, U c, U is, U where) { h6_note<0x9f9da0>((U)(uintptr_t)self, a, b, c, is & 0xff, where); return dev_next() % 3 ? dev_next() % 3 : ~0u; }
static void rpy_vector(U at, const U *v) { for (U i = 0; i < 4; i++) dev_note(at, v[i]); }
static void rpy_put(float *v) { for (U i = 0; i < 3; i++) v[i] = rpx_float(); }
static void rpy_put_anew(U at, float *v) { dev_note(at, ((U *)v)[3]), rpy_put(v); }   // (the rest is not set yet)
static void __fastcall rpy_box_turned(U model, float *a, float *b) { dev_note(0x864150, model), rpy_put_anew(0x864150, a), rpy_put_anew(0x864150, b); }
static void __fastcall rpy_box_placed(const U *a, const U *b, U where, float *c, float *d) { dev_note(0x85d2f0, where), rpy_vector(0x85d2f0, a), rpy_vector(0x85d2f0, b), rpy_put_anew(0x85d2f0, c), rpy_put_anew(0x85d2f0, d); }
static void __fastcall rpy_box(U model, float *a, float *b, U where) { dev_note(0x864620, model), dev_note(0x864620, where), rpy_put_anew(0x864620, a), rpy_put_anew(0x864620, b); }
static void __thiscall rpy_boxed(void *self, U which, const U *a, const U *b) { h6_note<0x9fb360>((U)(uintptr_t)self, which), rpy_vector(0x9fb360, a), rpy_vector(0x9fb360, b); }
static U __thiscall rpy_moves(void *self, const U *place, U turn, U mesh, U where, U c, U d, U is) { h6_note<0x40d840>((U)(uintptr_t)self, turn, mesh, where, c, d, is & 0xff), rpx_words<0x40d840, 16>(place); return dev_next(); }
static float __thiscall rpy_length(void *self, U made, U which, U part) { h6_note<0x40d010>((U)(uintptr_t)self, made, which, part); return rpx_float(); }
static U __thiscall rpy_shown(void *self, U a, U b, U c, const U *place, U d, U e, U f, U g, U h, U i, U j, U k, U l, U m, U n, U o, U casts, U is) {
    h6_note<0x89fef0>((U)(uintptr_t)self, a, b, c, d, e, f, g, h), h6_note<0x89fef0>(i, j, k, l, m, n, o, casts, is & 0xff), rpx_words<0x89fef0, 16>(place);
    return dev_next();
}
static U __thiscall rpy_lights_made(U *self, U a) { h6_note<0x9fe5a0>((U)(uintptr_t)self, a), self[0x78 / 4] = ic_p(RPY_THINGS + 0x40); return (U)(uintptr_t)self; }
static void __thiscall rpy_sides(void *self, U *a, U *b, U *sides) {
    h6_note<0x863140>((U)(uintptr_t)self, sides[0], sides[1]);
    for (U i = 0; i < 3; i++) a[i] = dev_next(), b[i] = dev_next();
    if (dev_next() % 2) sides[0] = dev_next() | 1, sides[1] = 1;
}
static void rpy_scenery(Rng &r) {
    h6_fresh(r), *arena<U>(0x2c) = 0x8000, rc_noise(r, 0x1c000, 0x1ca00), rc_noise(r, 0x8000, 0xa000);   // (new memory holds anything)
    if (r.range(0, 1)) ic_self(0x28) = (U)r.range(-1, 1);
    rpq_table(IC_SELF, 0x1c900, {{4, (void *)rpy_bone}});
    ic_self(0xc) = ic_p(RPY_MODEL), ic_self(0x4c) = r.range(0, 1) ? 0 : r.next(), ic_self(0xf4) = 0, ic_self(0x100) = (U)r.range(-1, 2);
    for (U at : {0x104u, 0x110u, 0x118u, 0x128u}) ic_self(at) = 0, ic_self(at + 4) = 0;
    static const int KINDS[] = {0, 1, 3, 4, 4};
    U *const model = arena<U>(RPY_MODEL);
    for (U i = 1; i < 5; i++) *(float *)&model[i] = (float)r.range(i == 1 ? -3 : 0, 400) / 170;
    model[5] = (U)(r.range(0, 7) ? r.range(1, 4) : r.range(-1, 0)), model[6] = ic_p(RPY_MODEL + 0x20);
    for (U i = 0; i < 4; i++) {
        const U mesh = RPY_MODEL + 0x40 + i * 0x80;
        *arena<U>(RPY_MODEL + 0x20 + i * 4) = ic_p(mesh), *arena<U>(mesh) = (U)KINDS[r.range(0, 4)], *arena<U>(mesh + 4) = (U)(uintptr_t)RPY_NAMES[5][i], *arena<int32_t>(mesh + 0x3c) = r.range(-1, 2);
    }
    if (r.range(0, 1)) {   // the list of what moves: its first, each, its last
        const U each = (U)r.range(0, 3), first = RPY_LIST, last = RPY_LIST + 0xc;
        U before = first;
        for (U i = 0; i < each; i++) {
            const U node = RPY_LIST + 0x40 + i * 0x10, moving = RPY_MOVING + i * 0x10;
            *arena<U>(before) = ic_p(node), *arena<U>(node + 4) = ic_p(before), *arena<U>(node + 8) = ic_p(moving), *arena<int32_t>(moving) = r.range(-1, 3), before = node;
        }
        *arena<U>(before) = ic_p(last), *arena<U>(last) = 0, *arena<U>(last + 4) = ic_p(before), ic_self(0xf4) = ic_p(RPY_LIST);
    }
    U *const things = arena<U>(RPY_THINGS);
    *(float *)&things[0x4c / 4] = (float)r.range(0, 2400) / 2400;
    things[0x20 / 4] = r.next(), things[0x50 / 4] = ic_p(RPY_THINGS + 0x80);
    rpv_global(0x1106c54) = r.range(0, 3) ? ic_p(RPY_THINGS) : 0, rpv_global(0x12f018c) = ic_p(RPY_THINGS), rpv_global(0x1341d48) = r.range(0, 3) ? ic_p(RPY_THINGS + 0x100) : 0;
    things[0x178 / 4] = ic_p(RPY_THINGS + 0x40);
    for (U at : {0x1103b6cu, 0x10ffa14u, 0x12f46a4u}) rpv_global(at) = r.next();
    rpv_global(0x13d3184) = (U)r.range(0, 2), rpv_global(0x10edc30) = (U)r.range(0, 1) * r.next();
    static const char *const WATERS[] = {"spout", "jet", "mist"};
    for (U i = 0; i < 3; i++) re_text_at(r, 0x1c980 + i * 0x20, WATERS[i]), rpv_global(0x1310e88 + i * 4) = ic_p(0x1c980 + i * 0x20);
    for (U i = 0; i < 4; i++) arena<U>(RPY_MOST)[i] = (U)(r.range(0, 9) ? r.range(0, i ? 3 : 4) : r.range(8, 12));
    *arena<U>(0x60) = (r.next() & ~0xffu) | (U)(r.range(0, 2) == 0);
}
// ---- a shape's box and its flat sides: itself at 0x400, its model at 0x1c000, pieces from 0x1c200, corners at 0x1c400, numbers at 0x1ce00
static void rpy_boxes(Rng &r) {
    h6_fresh(r), *arena<U>(0x2c) = 0x8000, rc_noise(r, 0x1c000, 0x1d000);
    const U mesh = RPY_MODEL + 0x40;
    ic_self(0xc) = ic_p(RPY_MODEL), ic_self(0x180) = r.range(0, 1) ? ic_p(0x1cf00) : 0, ic_self(0x184) = (U)r.range(0, 2), *arena<uint8_t>(IC_SELF + 0x188) = r.range(0, 7) == 0;
    if (!ic_self(0x180)) ic_self(0x184) = 0;
    *arena<U>(RPY_MODEL + 0x18) = ic_p(RPY_MODEL + 0x20), *arena<U>(RPY_MODEL + 0x20) = ic_p(mesh), *arena<U>(mesh) = (U)(r.range(0, 5) ? r.range(0, 1) * 3 : r.range(1, 5));
    *arena<U>(mesh + 8) = r.range(0, 3) ? ic_p(0x1c100) : 0, *arena<U>(mesh + 0x14) = r.range(0, 2) ? ic_p(0x1c100) : 0;
    *arena<U>(0x1c124) = (U)r.range(0, 3), *arena<U>(0x1c128) = ic_p(0x1c1a0), *arena<U>(0x1c138) = (U)r.range(0, 3), *arena<U>(0x1c13c) = ic_p(0x1c1b0);
    const bool is_flat = r.range(0, 1);   // (with sides that face the same way)
    for (U at = 0x1c400; at < 0x1cdf8; at += 4) *arena<float>(at) = is_flat ? (float)r.range(-2, 2) : (float)r.range(-900, 900) / 77;
    for (U i = 0; i < 8; i++) {
        const U piece = 0x1c200 + i * 0x40, corners = (U)r.range(1, 12);
        *arena<U>(0x1c1a0 + i * 4) = ic_p(piece), *arena<U>(piece + 0x10) = r.range(0, 3) ? r.next() | 0x8000 : r.next() & ~0x8000u, *arena<U>(piece + 0x18) = r.range(0, 9) ? corners : 0;
        *arena<U>(piece + 0x1c) = (U)r.range(0, 5) * 3, *arena<U>(piece + 0x20) = ic_p(0x1c400 + (U)r.range(0, 30) * 0x24), *arena<U>(piece + 0x24) = ic_p(0x1ce00 + i * 0x40 % 0x100);
        if (i >= 4) *arena<U>(piece + 0x24) = ic_p(0x1cf40 + (i - 4) * 0x20);
        for (U k = 0; k < 16; k++) if (i < 4) arena<U>(0x1ce00 + i * 0x40)[k] = (U)r.range(0, 11); else arena<uint16_t>(0x1cf40 + (i - 4) * 0x20)[k] = (uint16_t)r.range(0, 11);
    }
    U *const a = arena<U>(0x60);
    a[0] = ic_p(0x200), a[1] = ic_p(0x210), a[2] = ic_p(0x220), a[8] = a[9] = 0, *arena<U>(0x220) = r.range(0, 1) ? ic_p(0x1cf20) : 0, *arena<U>(0x224) = r.next();
}
#else
    {
        RprStubs all = {IC_T(9fbf10), IC_T(800860), {0x9fcaf0, (void *)rpx_begins}, {0x425920, (void *)rpx_lighting}, {0xcd75c0, (void *)rpx_nearer}, {0x8d63a0, (void *)&rpv_new<0x8d63a0, 0x1311650, 0x98, U, U, U>}, IC_T(8d41b0, U, U),
            {0x947720, (void *)&rpv_new<0x947720, 0x133a270, 0x178, U, U, U>}, {0x93da00, (void *)rpx_wet}, {0xbec340, (void *)rpx_vertices}, {0xbffb60, (void *)rpx_numbers}, {0xbe8fe0, (void *)rpx_drawn}, {0x403f30, (void *)rpx_named}, {0xbd1880, (void *)rpx_named_gone},
            {0xbdf1a0, (void *)rpx_setting}, {0x4377e0, (void *)rpx_set}, {0x463530, (void *)rpx_advert}, {0xcc1c60, (void *)&rpx_own<0xcc1c60>}, {0x465860, (void *)&rpx_own<0x465860>}, {0x42dd30, (void *)rpx_coloured}, {0x5bab50, (void *)&rpx_way<0x5bab50, 4>},
            {0x87c6b0, (void *)&rpx_way<0x87c6b0, 6>}, {0x87c800, (void *)&rpx_way<0x87c800, 2>}, {0xcec500, (void *)rpx_factory}, {0xcec560, (void *)rpx_mesh}, {0xcec090, (void *)rpx_bent}, {0xceff50, (void *)rpx_piece}, IC_T(ccbbf0), IC_T(ccc250), IC_T(40c300, U), IC_T(40c380, U),
            {0xccc5d0, (void *)rpx_posed}, {0x8bdf80, (void *)rpx_ground_lit}, {0x4093d0, (void *)rpx_billboard}};
        for (const auto &s : RE_TEXTS) if (s.at != 0xbd1880) all.insert(all.begin(), {s.at, s.stand_in});
        Test t1{0x87cf90, rpx_plan, [](void *fn) { return rpw_with_globals(RPX_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)), Result{}; }); }};
        t1.iterations = 8000;
        h6_with(t1, all, RPX_GLOBALS);
        quick(t1);
        RprStubs ready = {{0xdde005, (void *)rpy_small}, {0xddcdb5, (void *)rpy_print}, {0xdde5eb, (void *)rpy_number}, {0x862480, (void *)rpy_name}, {0x8619e0, (void *)rpy_place}, {0x468450, (void *)rpy_says}, {0xbdb590, (void *)rpy_named}, {0x499e40, (void *)rpy_sound},
            {0x4261e0, (void *)&rpy_hour<0x4261e0>}, {0x4261d0, (void *)&rpy_hour<0x4261d0>}, {0x444090, (void *)rpy_time}, {0x425920, (void *)rpy_factory}, {0x860790, (void *)rpy_own_place}, {0x9f9da0, (void *)rpy_shown_light}, {0x864150, (void *)rpy_box_turned},
            {0x85d2f0, (void *)rpy_box_placed}, {0x864620, (void *)rpy_box}, {0x9fb360, (void *)rpy_boxed}, {0x40d840, (void *)rpy_moves}, {0x40d010, (void *)rpy_length}, {0x89fef0, (void *)rpy_shown}, {0x9fe5a0, (void *)rpy_lights_made}, {0x863140, (void *)rpy_sides},
            {0x475180, (void *)rpu_chance}, IC_T(ce24d0, U), IC_T(40c2b0, U), IC_T(869bf0), IC_T(869890, U, U), IC_T(8603c0, U), {0x8606e0, (void *)&rpq_yes<0x8606e0>}, IC_T(867ec0), IC_T(8625d0, U), IC_T(8656e0)};
        for (const auto &s : RE_TEXTS) if (s.at != 0xdde005) ready.insert(ready.begin(), {s.at, s.stand_in});
        Test t2{0x86a430, rpy_scenery, [](void *fn) { return rpw_with_globals(RPY_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)), Result{}; }); }};
        t2.iterations = 8000;
        h6_with(t2, ready, RPY_GLOBALS);
        quick(t2);
        RprStubs boxes;
        for (const auto &s : RE_TEXTS) boxes.push_back({s.at, s.stand_in});
        Test t3{0x863140, rpy_boxes, [](void *fn) { const U *const a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(arena<void>(IC_SELF), a[0], a[1], a[2]), Result{}; }};
        t3.iterations = 20000;
        h6_with(t3, boxes);
        quick(t3);
    }
#endif
