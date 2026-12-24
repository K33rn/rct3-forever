#if EQUIV_PART == 1
static void rtb_note_wide(U at, const U *t) { dev_note(at, t[0]), dev_note(at, t[1]); for (U i = 0; i < t[1] && i < 0x80; i++) dev_note(at, ((const uint16_t *)(uintptr_t)t[3])[i]); }
template <U AT, U THERE> static U __cdecl rtb_the() { dev_note(AT, 1); return ic_p(THERE); }   // (the one of a kind)
// ---- the crowd's murmur ----
enum : U { RTM_STATE = 0x10000, RTM_CAMERAS = 0x10100, RTM_VIEW = 0x10500, RTM_SOUNDS = 0x10700, RTM_MEMORY = 0x11000 };
#define RTM_GLOBALS {0x1305028, 0x1301aac, 0x12fdc70, 0x13429a8, 0x1306ce0, 0x1306ce4, 0x1306ce8, 0x1306cf0, 0x1306cf4, 0x1306cf8, 0x1306d00, 0x1306d04, 0x1306d08, 0x1306d10, 0x1306d14, 0x1306d18, 0x1306d24, 0x1306d28, 0x1306d2c, \
    0x12f0168, 0x12f016c, 0x12f0170, 0x10edd40, 0x10edd44, 0x10edd48}
static void rtm_sound(U *sound, U *settings, U kind, U flags, float speed, float length) {
    sound[3] = (U)(uintptr_t)settings, sound[4] = flags, sound[6] = kind, ((float *)sound)[10] = speed, ((float *)sound)[13] = length, sound[17] = (U)(uintptr_t)re_text(re_one_of(RE_WORDS));
}
static U __thiscall rtm_made(U *sound, U a, U b, U what, const U *place, const U *still, U how) {
    h6_note<0x47d160>((U)(uintptr_t)sound, a, b, what, how), rpx_words<0x47d160, 3>(place), rpx_words<0x47d160, 3>(still);
    for (U i = 0; i < 25; i++) sound[i] = dev_next();
    U *const settings = (U *)rsw_take(0x90);
    for (U i = 0; i < 36; i++) settings[i] = i;
    const float speed = rpx_float(), length = rpx_float();
    rtm_sound(sound, settings, dev_next() % 3, dev_next() & 0x01010101, speed, length);
    return (U)(uintptr_t)sound;
}
static float __cdecl rtm_random() { dev_note(0x475180, 1); return (float)(dev_next() % 100) / 99; }
static void __thiscall rtm_listens(void *self, const U *box) { h6_note<0x7b90a0>((U)(uintptr_t)self), rpx_words<0x7b90a0, 7>(box); }
static void __fastcall rtm_looks(float *heard) { dev_note(0x7b3b20, (U)(uintptr_t)heard); for (U i : {0u, 1u, 2u, 4u, 5u, 6u}) heard[i] = rpx_float() / 3; }
static void rtm_murmur(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RTM_MEMORY), *arena<U>(0x2c) = RTM_MEMORY;
    static const U STATES[] = {6, 4, 7, 6, 5, 3};
    for (U at : {0x1305028u, 0x1301aacu, 0x12fdc70u}) rpv_global(at) = r.range(0, 5) ? r.next() | 1 : 0;
    rpv_global(0x13429a8) = r.range(0, 3) ? ic_p(RTM_CAMERAS) : 0;
    for (U at = 0x1306d00; at <= 0x1306d18; at += 4) if (at != 0x1306d0c) rpv_global(at) = r.next();
    *(float *)&rpv_global(0x1306d24) = (float)r.range(0, 200) / 90, *(float *)&rpv_global(0x1306d28) = rsr_near(r, 30), rpv_global(0x1306d2c) = (U)(r.range(0, 1) ? r.range(0, 4) : r.range(0, 60));
    for (U i = 0; i < 3; i++) rpv_global(0x12f0168 + i * 4) = r.range(0, 3) ? 0 : r.next(), *(float *)&rpv_global(0x10edd40 + i * 4) = (float)r.range(0, 100) / 77;
    *arena<U>(RTM_STATE + 0x70) = STATES[r.range(0, 5)], *arena<uint8_t>(RTM_STATE + 0x6c) = (uint8_t)(r.range(0, 5) ? 0 : r.range(1, 255));
    *arena<U>(RTM_CAMERAS + 0x48) = r.range(0, 2) ? ic_p(RTM_VIEW) : 0;
    for (const U view : {(U)RTM_VIEW, (U)RTM_CAMERAS + 0x200}) for (U k = 0; k < 3; k++) *arena<float>(view + 0x120 + k * 4) = rsr_near(r, 1);
    *arena<float>(0x60) = (float)r.range(0, 60) / 40;
    *arena<U>(IC_SELF + 0x4c) = r.range(0, 2) ? r.next() | 1 : 0;
    *arena<float>(IC_SELF + 0x50) = (float)r.range(0, 100) / 99, *arena<float>(IC_SELF + 0x54) = r.range(0, 6) ? (float)r.range(0, 100) / 99 : *arena<float>(IC_SELF + 0x50);
    *arena<U>(IC_SELF + 0x70) = (U)r.range(1, 3), *arena<U>(IC_SELF + 0x74) = (U)r.range(1, 3);
    for (U i = 0; i < 6; i++) {
        const U at = RTM_SOUNDS + i * 0x100;
        rtm_sound(arena<U>(at), arena<U>(at + 0x68), (U)r.range(0, 2), 0, 1, 1), *arena<U>(IC_SELF + 0x58 + i * 4) = r.range(0, 2) ? ic_p(at) : 0;
    }
}

// ---- the park's bar ----
enum : U { RTR_CONTROLS = 0x10000, RTR_TABLES = 0x10c00, RTR_GAME = 0x10d00, RTR_STATE = 0x10e00, RTR_CLOCK = 0x10f00, RTR_SCENARIO = 0x11000, RTR_FIGURES = 0x11300, RTR_SEASONS = 0x11340, RTR_NAMES = 0x113c0, RTR_KEPT = 0x11700, RTR_LINE = 0x11780, RTR_MEMORY = 0x11800 };
#define RTR_GLOBALS {0x1103c58, 0x1106c54, 0x1306194, 0x1341930, 0x12f84c8, 0x1302bd8, 0x12fec4c, 0x13037e0, 0x1103b9c, 0x10eee50, 0x10eee54, 0x10eee58, 0x10eee5c, 0x10eee60, 0x10eee64, 0x10eee68, 0x10eee6c}
static const char *const RTR_WORDS[] = {"1 May", "2 June", "3 July, Year 4", "", "1 May"};
template <U AT> static U *__thiscall rtr_found(U *ref, const char *name, U table, U one) {
    ra_letters(AT, name), dev_note(AT, table), dev_note(AT, one), ref[0] = dev_next(), ref[2] = dev_next() % 6 ? re_text(re_one_of(RE_WORDS))[3] : 0;
    return ref;
}
static U **__fastcall rtr_time(U **to, U minutes) { dev_note(0x444b10, minutes), *to = re_text(re_one_of(RE_WORDS)); return to; }
static U **__fastcall rtr_date(U **to, U how, U day) { dev_note(0x444f10, how & 0xff), dev_note(0x444f10, day), *to = re_text(re_one_of(RTR_WORDS)); return to; }
template <U AT> static void __thiscall rtr_says(void *self, U **text) { h6_note<AT>((U)(uintptr_t)self), rtb_note_wide(AT, *text); }
template <U AT> static U **__thiscall rtr_text(void *self, U **to) { h6_note<AT>((U)(uintptr_t)self), *to = re_text(re_one_of(RE_WORDS)); return to; }
static U **__fastcall rtr_with(U **to, U start, U **text) { dev_note(0x442120, start), rtb_note_wide(0x442120, *text), *to = re_text(re_one_of(RE_WORDS)); return to; }
static U __fastcall rtr_fonts(U self) { dev_note(0x699ea0, self), rpv_global(0x12f84c8) = self; return self; }
static void __thiscall rtr_size(void *self, float *size, U **text, U font, U a, U b, U c) {
    h6_note<0x692710>((U)(uintptr_t)self, font, a, b, c), rtb_note_wide(0x692710, *text);
    size[0] = *arena<float>(RTR_CONTROLS + 0x500 + 0x84) - *arena<float>(RTR_CONTROLS + 0x500 + 0x7c) + (float)((int)(dev_next() % 3) - 1), size[1] = 1;
}
static void __thiscall rtr_named(void *self, const U *name) {   // (one of the game's own, or one just found)
    const U at = (U)(uintptr_t)name;
    h6_note<0xbd14e0>((U)(uintptr_t)self, at >= 0x12f0000 && at < 0x1400000 ? at : name[0]);
}
static void rtr_bar(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RTR_MEMORY), *arena<U>(0x2c) = RTR_MEMORY;
    const U self = IC_SELF + 0x60;
    if (r.range(0, 9)) *arena<uint8_t>(IC_SELF) |= 1;
    U i = 0;
    for (U at : {0x1cu, 0x20u, 0x24u, 0x28u, 0x2cu, 0x30u, 0x38u, 0x44u, 0x48u, 0x4cu, 0x50u}) *arena<U>(self + at) = ic_p(RTR_CONTROLS + (at == 0x2c ? 5 : i < 5 ? i : i + 1) * 0x100), i++;
    rpq_table(RTR_CONTROLS + 0x500, RTR_TABLES, {{0xf4, (void *)&rtr_text<0x7000850>}});
    for (U at : {0x84u, 0x7cu}) *arena<float>(RTR_CONTROLS + 0x500 + at) = (float)r.range(0, 200);
    rpv_global(0x1103c58) = ic_p(RTR_GAME) - 0x2dc, rpv_global(0x1106c54) = r.range(0, 1) ? ic_p(RTR_CLOCK) : 0, rpv_global(0x1306194) = r.range(0, 1) ? ic_p(RTR_SCENARIO) : 0, rpv_global(0x1341930) = r.range(0, 1) ? r.next() | 1 : 0;
    rpv_global(0x12f84c8) = r.range(0, 1) ? r.next() | 1 : 0, rpv_global(0x1302bd8) = r.next(), rpv_global(0x12fec4c) = r.next(), rpv_global(0x13037e0) = r.next(), rpv_global(0x1103b9c) = (U)r.range(0, 1);
    *arena<U>(RTR_STATE + 0x74) = (U)r.range(0x12, 0x18);
    *arena<float>(RTR_CLOCK + 0x4c) = (float)r.range(0, 999) / 999, *arena<float>(RTR_CLOCK + 0x54) = (float)r.range(0, 50) / 3, *arena<float>(RTR_CLOCK + 0x48) = *arena<float>(RTR_CLOCK + 0x54) + (float)r.range(0, 9000) / (float)r.range(1, 3);
    *arena<U>(RTR_SCENARIO + 0x128) = ic_p(RTR_FIGURES), *arena<U>(RTR_SCENARIO + 0x12c) = (U)r.range(0, 7), *arena<float>(RTR_SCENARIO + 0x18c) = (float)r.range(0, 90000) / 7;
    for (U k = 0; k < 8; k++) *arena<float>(RTR_FIGURES + k * 4) = (float)r.range(-9000, 99000) / 8;
    re_text_at(r, RTR_LINE, "3 Stars"), *arena<U>(RTR_SCENARIO + 0x1e8) = ic_p(RTR_LINE);
    re_text_at(r, RTR_KEPT, RTR_WORDS[r.range(0, 4)]), *arena<U>(self + 0x60) = ic_p(RTR_KEPT);
    static const char *const SEASONS[] = {"Spring", "Summer!", "Autumn, or so", "Win", "", "Year's end", "Easter", "Harvest"};
    for (U k = 0; k < 8; k++) {
        re_text_at(r, RTR_NAMES + k * 0x40, SEASONS[r.range(0, 7)]);
        rpv_global(0x10eee50 + k * 4) = ic_p(RTR_SEASONS + k * 0x10), *arena<U>(RTR_SEASONS + k * 0x10 + 8) = r.range(0, 9) ? ic_p(RTR_NAMES + k * 0x40 + 0x10) : 0;
    }
}

// ---- something coming down ----
enum : U { RTL_MODEL = 0x10000, RTL_TABLES = 0x10100, RTL_TERRAIN = 0x10200, RTL_WATER = 0x10300, RTL_PATHS = 0x10380, RTL_SQUARES = 0x10400, RTL_BONES = 0x10800, RTL_MEMORY = 0x11000 };
#define RTL_GLOBALS {0x1311650, 0x133a270}
static U __thiscall rtl_bone(void *model, U **name, U how) { h6_note<0x7000860>((U)(uintptr_t)model, how), rtb_note_wide(0x7000860, *name); return dev_next() % 40 ? dev_next() % 12 : ~0u; }
static U __thiscall rtl_placed(void *model, U bone, uint8_t *is_placed) { h6_note<0x8619e0>((U)(uintptr_t)model, bone, *is_placed), *is_placed = (uint8_t)(dev_next() % 2); return ic_p(RTL_BONES + bone * 0x40); }
template <U AT, U GLOBAL, U THERE> static U __thiscall rtl_made(void *self, U a, U b, U c) { h6_note<AT>((U)(uintptr_t)self, a, b, c), rpv_global(GLOBAL) = ic_p(THERE); return 0; }
static float __thiscall rtl_height(void *ground, U x, U z, const U *slope) { h6_note<0x8f6760>((U)(uintptr_t)ground, x, z, slope[3]); return (float)(dev_next() % 10) / *arena<float>(0x60); }
static void __thiscall rtl_square(void *land, U x, U z, uint8_t *to_x, uint8_t *to_z) { h6_note<0x8bcc90>((U)(uintptr_t)land, x, z), *to_x = (uint8_t)(dev_next() % *arena<U>(0x64)), *to_z = (uint8_t)(dev_next() % *arena<U>(0x64)); }
static U __thiscall rtl_wet(void *water, U x, U z, U *depth, uint8_t *what) { h6_note<0x93dbf0>((U)(uintptr_t)water, x, z, *depth, *what), *depth = dev_next(), *what = (uint8_t)dev_next(); return dev_next() % 60 ? 0 : dev_next() | 1; }
static void rtl_landing(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RTL_MEMORY), *arena<U>(0x2c) = RTL_MEMORY;
    rpv_global(0x1311650) = r.range(0, 1) ? ic_p(RTL_TERRAIN) : 0, rpv_global(0x133a270) = r.range(0, 1) ? ic_p(RTL_WATER) : 0;
    *arena<U>(IC_SELF + 0xa8) = r.range(0, 20) ? ic_p(RTL_MODEL) : 0;
    rpq_table(RTL_MODEL, RTL_TABLES, {{4, (void *)rtl_bone}});
    for (U at : {0x90u, 0x94u, 0x98u}) *arena<float>(RTL_MODEL + at) = rsr_near(r, 90);
    for (U i = 0; i < 12; i++) for (U k = 0; k < 16; k++) *arena<float>(RTL_BONES + i * 0x40 + k * 4) = rsr_near(r, 9);
    *arena<float>(0x60) = r.range(0, 3) ? 18 : 15, *arena<U>(0x64) = (U)r.range(4, 9);
    const U columns = (U)r.range(4, 6), rows = (U)r.range(4, 6), usual = r.range(0, 1) ? r.next() : ~0u;
    *arena<U>(RTL_PATHS + 0x64) = columns, *arena<U>(RTL_PATHS + 0x68) = rows, *arena<U>(RTL_PATHS + 0x6c) = ic_p(RTL_SQUARES);
    for (U i = 0; i < columns * rows; i++) *arena<U>(RTL_SQUARES + i * 0x18) = r.range(0, 30) ? usual : r.next();
}
#else
    {
        const auto with_texts = [](RprStubs stubs) {
            for (const auto &s : RE_TEXTS) if (s.stand_in != (void *)re_alloc) stubs.push_back({s.at, s.stand_in});
            stubs.push_back({0xbcdfc0, (void *)rsw_memory}), stubs.push_back({0xbcdfd0, (void *)rsw_memory});
            return stubs;
        };
        const RprStubs murmur = with_texts({{0x47d160, (void *)rtm_made}, IC_T(ce4770, U), {0x440fd0, (void *)&rtb_the<0x440fd0, RTM_STATE>}, {0xa63450, (void *)&rtb_the<0xa63450, RTM_CAMERAS>}, {0x475180, (void *)rtm_random}, IC_T(7b2730, U, U), {0x7b90a0, (void *)rtm_listens}, {0x7b3b20, (void *)rtm_looks}});
        Test t{0x7b9ee0, rtm_murmur, [](void *fn) { return rpw_with_globals(RTM_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)), Result{}; }); }};
        t.iterations = 15000;
        h6_with(t, murmur, RTM_GLOBALS);
        quick(t);

        const RprStubs bar = with_texts({{0x41cb90, (void *)&rtr_found<0x41cb90>}, {0x4040f0, (void *)&rtr_found<0x4040f0>}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, IC_T(67b800, U, U), {0x440fd0, (void *)&rtb_the<0x440fd0, RTR_STATE>}, {0x444090, (void *)&rtb_the<0x444090, RTR_CLOCK>},
            {0x708520, (void *)&rtb_the<0x708520, RTR_SCENARIO>}, {0x9ead70, (void *)&rtb_the<0x9ead70, 0x100>}, {0x444b10, (void *)rtr_time}, {0x444f10, (void *)rtr_date}, {0x41bea0, (void *)&rtr_says<0x41bea0>}, {0x6ae070, (void *)&rtr_says<0x6ae070>}, IC_T(9e8df0), IC_T(9e8e00), IC_T(6b0230, U, U),
            {0x9eaf10, (void *)&rtr_text<0x9eaf10>}, {0x9eaf30, (void *)&rtr_text<0x9eaf30>}, {0x9e8e10, (void *)&rsr_says<0x9e8e10, 2>}, IC_T(6afc20), IC_T(6b0990), {0xddcdb5, (void *)rpm_print}, {0x442120, (void *)rtr_with}, {0x699ea0, (void *)rtr_fonts}, {0x692710, (void *)rtr_size}, {0xbd14e0, (void *)rtr_named}});
        Test t1{0x6575b0, rtr_bar, [](void *fn) { return rpw_with_globals(RTR_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF + 0x60), 5), Result{}; }); }};
        t1.iterations = 8000;
        h6_with(t1, bar, RTR_GLOBALS);
        quick(t1);

        const RprStubs landing = with_texts({{0x8619e0, (void *)rtl_placed}, {0x8d63a0, (void *)&rtl_made<0x8d63a0, 0x1311650, RTL_TERRAIN>}, {0x947720, (void *)&rtl_made<0x947720, 0x133a270, RTL_WATER>}, {0x800860, (void *)rsw_ready}, IC_T(8d41b0, U, U), {0x8f6760, (void *)rtl_height},
            {0x8bcc90, (void *)rtl_square}, {0x93dbf0, (void *)rtl_wet}, {0x491140, (void *)&rtb_the<0x491140, RTL_PATHS>}});
        Test t2{0xb49e90, rtl_landing, [](void *fn) { return rpw_with_globals(RTL_GLOBALS, [&] { return Result{((U(__thiscall *)(void *))fn)(arena<void>(IC_SELF)) & 0xff}; }); }};
        t2.iterations = 25000;
        h6_with(t2, landing, RTL_GLOBALS);
        quick(t2);
    }
#endif
