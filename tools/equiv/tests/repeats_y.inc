// Long functions that say the same thing again and again, the twenty-fifth lot (forever/src/rewrite/repeats_y.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- how a guest is getting on: themselves at 0x400; handles from 0x1c000, one object with everything, and what else there is after it
static const U RQA_OBJECT = 0x1c300, RQA_BAG = 0x1c400, RQA_GROUP = 0x1c480, RQA_THINGS = 0x1c500, RQA_USES = 0x1c800, RQA_PARK = 0x1c900, RQA_WEATHER = 0x1ca00, RQA_SKY = 0x1ca80, RQA_POOLS = 0x1cc00, RQA_SECTION = 0x1cd00,
               RQA_PIECE = 0x1ce80, RQA_ON_THEM = 0x1cf40, RQA_OTHER = 0x1cf80, RQA_TABLES = 0x1d000;
static const std::vector<U> RQA_GLOBALS = {0x1341930, 0x1306194, 0x1306cd0, 0x1103b6c, 0x12f4e4c, 0x13417d0, 0x133a380, 0x1305dd8, 0x13cdfe4, 0x1106c54, 0x130ac24, 0x130ac28, 0x10edbd8, 0x130694c, 0x1306920, 0x1342768};
static const char *const RQA_NAMES[] = {"thirsty bob", "vomit man", "flameboy", "lobster face", "slow burner", "happy camper", "sad panda", "make like a tree", "bob", ""};
static float __cdecl rqa_chance() {
    dev_note(0x475180, 1);
    const float any = (float)(dev_next() & 0xffff) / 65536.0f;
    return dev_next() % 3 ? any : any * (dev_next() % 2 ? 0.05f : 0.002f);
}
static U __fastcall rqa_class_of(U object) { dev_note(0x7000404, object); return dev_next() % 30 ? ic_p(0x1c200) : 0; }
template <U AT, U GIVES, U ONE_IN, class... A> static U __thiscall rqa_part(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, a...); return dev_next() % ONE_IN ? ic_p(GIVES) : 0; }
template <U AT, U GIVES, class... A> static U __thiscall rqa_gives(void *self, A... a) { h6_note<AT>((U)(uintptr_t)self, a...); return ic_p(GIVES); }
template <U AT, U GIVES> static U __cdecl rqa_single() { dev_note(AT, 1); return ic_p(GIVES); }
struct RqaTwo { U words[10]; };
static void __thiscall rqa_thinks(void *self, U what, RqaTwo refs) {
    h6_note<0x70000e0>((U)(uintptr_t)self, what);
    for (U *ref : {refs.words, refs.words + 5}) nt_plain_gone(ref);
}
static void __thiscall rqa_people(U *self, U none) { h6_note<0x7b6180>((U)(uintptr_t)self, none), rpv_global(0x1306cd0) = (U)(uintptr_t)self; }
static U __cdecl rqa_weather() { dev_note(0x9ead70, 1); if (dev_next() % 2) rpv_global(0x1341930) = ic_p(RQA_WEATHER); return ic_p(RQA_WEATHER); }
static U **__fastcall rqa_lower(U **to, U name) { dev_note(0xcd27d0, name), *to = re_text(RQA_NAMES[*arena<U>(0x64)]); return to; }
static float __cdecl rqa_rule() { dev_note(0x7e9130, 1); return (float)(dev_next() % 100) / 70; }
static void __fastcall rqa_dirtier(U pools) { dev_note(0xa887f0, pools), *(float *)(uintptr_t)(pools + 0x50) += 1; }
static U __stdcall rqa_how_dirty(U share) { dev_note(0xa883a0, share); return dev_next() % 7; }
static U __thiscall rqa_at(void *map, const U *place) { h6_note<0xa9f170>((U)(uintptr_t)map), rpx_words<0xa9f170, 3>(place); return dev_next() % 6 ? ic_p(RQA_SECTION) : 0; }
static U __thiscall rqa_effect(void *self, U *const *path) { h6_note<0x9c5d50>((U)(uintptr_t)self), re_note_bytes(0x9c5d50, *path); return dev_next(); }
static void __fastcall rqa_codes(U at) { dev_note(0x80a7f0, at), rpv_global(0x130ac28) = dev_next(); }
static U __thiscall rqa_shells(void *self, U a, U b, U c, U d, U e, U f, U g, U h, U i, const U *way, U k, U l, U m, U n, U o, U p, U q) {
    h6_note<0x950e10>((U)(uintptr_t)self, a, b, c, d, e, f, g), h6_note<0x950e10>(h, i, k, l, m, n, o, p), dev_note(0x950e10, q), rpx_words<0x950e10, 3>(way);
    return dev_next();
}
static U __thiscall rqa_find(void *bag, U kind, U from) { h6_note<0x783850>((U)(uintptr_t)bag, kind, from); return dev_next() % 5 - 1; }
static U __thiscall rqa_thing(void *bag, U which) { h6_note<0x783750>((U)(uintptr_t)bag, which); return which == 5 ? 0 : ic_p(RQA_THINGS + dev_next() % 2 * 0x100); }
static U __thiscall rqa_held(U *ref, U thing) {
    h6_note<0x46d9d0>(0, thing), ref[0] = ic_p(RQA_TABLES + 0x200), rpw_joined(ref, rpw_some_handle());
    const U how = dev_next() % 8;
    ref[5] = how == 7 ? 0 : thing, ref[6] = how != 6;
    return (U)(uintptr_t)ref;
}
static void __thiscall rqa_ref_changed(const U *ref) { dev_note(0x7000800, ref[0]), dev_note(0x7000800, h6_v(ref[1])), dev_note(0x7000800, ref[3] == ref[1] + 0x20 || ref[3] == *(U *)(uintptr_t)(ref[1] + 0x20)); }
static void rqa_guest(Rng &r) {
    h6_fresh(r), *arena<U>(0x2c) = 0x8000, rc_noise(r, 0x8000, 0x9000), rc_noise(r, 0x1c000, 0x1d300), nt_handles();
    const auto put = [&](U at, int from, int to, float by) { *arena<float>(at) = (float)r.range(from, to) / by; };
    for (U k = 0; k < 3; k++) *arena<U>(0x1c00c + k * 0x40) = k == 0 || r.range(0, 1) ? ic_p(RQA_OBJECT) : 0;
    rpq_table(RQA_OBJECT, RQA_TABLES, {{4, (void *)rqa_class_of}});
    *arena<U>(0x1c214) = ic_p(0x1c224), *arena<U>(0x1c218) = 3;
    static const U PARTS[] = {RQA_BAG, RQA_GROUP, RQA_THINGS + 0x200};
    for (U i = 0; i < 3; i++) *arena<U>(0x1c224 + i * 4) = i < 2 || r.range(0, 1) ? ic_p(0x1c240 + i * 0x14) : 0, *arena<U>(0x1c250 + i * 0x14) = PARTS[i] - RQA_OBJECT, rpv_global(RQA_GLOBALS[13 + i]) = i;
    // themselves
    rpq_table(IC_SELF, RQA_TABLES + 0x20, {{0xe0, (void *)rqa_thinks}, {0x140, (void *)&h6tv<0x7000140, U, U>}, {0x158, (void *)&rpz_seldom<0x7000158, 5>}});
    rpw_joined(&ic_self(0x1bc), ic_p(0x1c000 + (U)r.range(0, 2) * 0x40));
    static const U STATES[] = {2, 4, 7, 8, 0xc, 0xd, 0xe, 0x10, 0x11, 0x13, 0x14, 0x15, 0x100, 0x103, 0x105, 0x104, 4, 0x10, 0xc, 7, 0x103, 0x10};
    ic_self(0x190) = r.range(0, 30) ? STATES[r.range(0, 21)] : r.next(), ic_self(0x194) = (U)r.range(0, 7);
    if (ic_self(0x190) == 0xc && r.range(0, 1)) ic_self(0x194) = 1;
    ic_self(0x2e4) = r.next(), ic_self(0x2e4) -= r.range(0, 3) ? ic_self(0x2e4) % 4 + 1 : 0;
    const auto flag = [&](U at, int one_in) { *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(1, one_in) == 1 ? r.range(1, 255) : 0); };
    flag(0xc7, 2), flag(0x224, 2), flag(0x404, 4), flag(0x4a4, 2), flag(0x4b4, 2), flag(0x558, 3), *arena<uint8_t>(IC_SELF + 0x444) = r.range(0, 4) != 0;
    *arena<uint8_t>(IC_SELF + 0x120) = (uint8_t)r.range(0, 3), *arena<uint8_t>(IC_SELF + 0x314) = (uint8_t)r.range(0, 40), *arena<uint8_t>(IC_SELF + 0x498) = (uint8_t)r.range(0, 3), *arena<uint8_t>(IC_SELF + 0x499) = (uint8_t)r.range(10, 24);
    for (U at = 0x408; at < 0x434; at += 4) put(IC_SELF + at, r.range(0, 9) ? 0 : -20, r.range(0, 9) ? 1000 : 1100, 1000);
    if (r.range(0, 2) == 0) for (U i = 0; i < 4; i++) *arena<float>(IC_SELF + 0x418 + i * 4) = *arena<float>(IC_SELF + 0x408 + i * 4) + (float)r.range(-20, 20) / 1000;
    if (r.range(0, 2) == 0) for (U at : {0x428u, 0x42cu, 0x418u, 0x424u}) put(IC_SELF + at, 0, 400, 1000);
    for (U at : {0x80u, 0x84u, 0x88u}) put(IC_SELF + at, -9000, 9000, 7);
    put(IC_SELF + 0x2dc, 0, 100, 1), put(IC_SELF + 0x2e0, r.range(0, 1) ? 0 : 480, r.range(0, 1) ? 100 : 700, 1), put(IC_SELF + 0x508, 0, 100, 77), put(IC_SELF + 0x50c, 0, 100, 77);
    if (r.range(0, 3) == 0) put(IC_SELF + 0x41c, 0, 300, 1000);
    ic_self(0x54c) = r.range(0, 2) ? (U)r.range(1, 5) : 0, put(IC_SELF + 0x548, 0, r.range(0, 1) ? 30 : 6000, 1);
    ic_self(0x304) = r.range(0, 1) ? 0x1a : r.next(), ic_self(0x310) = (U)r.range(0, 2500), ic_self(0x44c) = (U)(r.range(0, 1) ? r.range(0, 2000) : r.range(495, 505)), ic_self(0x468) = (U)r.range(0, 2000), ic_self(0x494) = (U)r.range(0, 120);
    if (r.range(0, 3) == 0) {   // (just at where something changes)
        static const U CASH[] = {499, 500, 1499, 1500}, TIMES[] = {900, 901, 1800, 1801}, SHOWN[] = {16, 20, 4996, 4995};
        ic_self(0x44c) = CASH[r.range(0, 3)], ic_self(0x310) = TIMES[r.range(0, 3)], ic_self(0x468) = 999 + (U)r.range(0, 1), ic_self(0x494) = 60 + (U)r.range(0, 1), *arena<float>(IC_SELF + 0x548) = (float)SHOWN[r.range(0, 3)];
    }
    ic_self(0x504) = (U)(r.range(0, 1) ? 0 : r.range(-1, 7)), ic_self(0x350) = (U)(r.range(0, 1) ? 0 : r.range(1, 6)), ic_self(0x358) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40);
    for (U at : {0x36cu, 0x370u}) put(IC_SELF + at, r.range(0, 1) ? 0 : -9, r.range(0, 1) ? 0 : 9, 7);
    put(IC_SELF + 0x4a0, r.range(0, 1) ? 0 : -9, 9, 7), put(IC_SELF + 0x4e4, 0, 1000, 1000);
    ic_self(0x4ac) = r.range(0, 2) ? 0 : ic_p(RQA_ON_THEM), rpq_table(RQA_ON_THEM, RQA_TABLES + 0x280, {{0, (void *)&h6tv<0x7000900, U>}});
    ic_self(0x4f0) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), ic_self(0x320) = ic_p(0x1c000), ic_self(0x330) = ic_p(RQA_BAG), *arena<uint8_t>(IC_SELF + 0x334) = 1;
    // what they carry, and the world
    *arena<U>(RQA_BAG + 0x40) = (U)(r.range(0, 2) ? r.range(0, 5) : -1), *arena<U>(RQA_GROUP + 0xe4) = r.range(0, 1);
    for (U k = 0; k < 3; k++) {
        const U thing = RQA_THINGS + k * 0x100;
        for (U at : {0x58u, 0x5cu}) put(thing + at, -300, 900, 100);
        put(thing + 0x60, 1, 50, 7), *arena<U>(thing + 0x6c) = ic_p(0x1c000 + (U)r.range(0, 2) * 0x40), *arena<uint8_t>(thing + 0x80) = r.range(0, 2) != 0, *arena<U>(thing + 0x7c) = r.range(0, 2) ? ic_p(RQA_THINGS + 0x200) : 0;
        *arena<uint8_t>(thing + 0x9c) = (uint8_t)r.range(0, 1), *arena<U>(thing + 0xa0) = k < 2 && r.range(0, 5) == 0 ? 0 : ic_p(RQA_USES + k * 0x40), *arena<U>(RQA_USES + k * 0x40 + 0x28) = r.range(0, 4) ? r.next() | 1 : r.next() & ~3u;
    }
    *arena<U>(RQA_TABLES + 0x200) = (U)(uintptr_t)rqa_ref_changed;
    *arena<uint8_t>(RQA_PARK + 0x5c) = (uint8_t)(r.range(0, 5) ? r.next() | 1 : r.next()), *arena<U>(RQA_PARK + 0x60) = ic_p(RQA_PARK + 0x80), *arena<U>(RQA_PARK + 0x64) = (U)r.range(0, 7), *arena<uint8_t>(RQA_PARK + 0x68) = (uint8_t)r.range(0, 3);
    for (U i = 0; i < 8; i++) put(RQA_PARK + 0x80 + i * 4, 0, 400, 100);
    put(RQA_WEATHER + 0x5c, 0, 400, 10), r.range(0, 3) ? (void)0 : put(RQA_WEATHER + 0x5c, 100, 300, 10), *arena<U>(RQA_WEATHER + 0x6c) = (U)r.range(0, 4), put(RQA_SKY + 0x114, 0, 100, 100);
    put(RQA_POOLS + 0x50, 0, 100, 7), put(RQA_POOLS + 0xdc, 0, 100, 7), *arena<U>(RQA_POOLS + 0x6c) = (U)r.range(1, 20);
    *arena<U>(RQA_PIECE + 0x7c) = r.next(), *arena<U>(RQA_PIECE + 0x58) = r.next();
    *arena<U>(0x64) = (U)r.range(0, 9), *arena<uint8_t>(0x68) = (uint8_t)r.range(0, 1);
    rpv_global(0x1341930) = r.range(0, 5) ? ic_p(RQA_WEATHER) : 0, rpv_global(0x1306194) = r.range(0, 5) ? ic_p(RQA_PARK) : 0, rpv_global(0x1305dd8) = r.range(0, 5) ? ic_p(RQA_PARK) : 0, rpv_global(0x1306cd0) = r.range(0, 5) ? r.next() | 1 : 0;
    rpv_global(0x1103b6c) = ic_p(RQA_SKY), rpv_global(0x1106c54) = r.range(0, 5) ? ic_p(RQA_POOLS) : 0, rpv_global(0x130ac24) = r.range(0, 2) ? r.next() | 1 : 0, rpv_global(0x130ac28) = r.next(), rpv_global(0x10edbd8) = r.range(0, 4) ? 0 : r.next();
    for (U at : {0x12f4e4cu, 0x13417d0u, 0x133a380u, 0x13cdfe4u}) rpv_global(at) = r.next();
}
// ---- a graph: itself at 0x400; the park at 0x1c000 and its guests at 0x1c200 with their records, what those hold from 0x1c400; buttons from 0x1cc00; a ride at 0x1d600
static const U RQG_PARK = 0x1c000, RQG_GUESTS = 0x1c200, RQG_VALUES = 0x1c400, RQG_BUTTONS = 0x1cc00, RQG_RIDE = 0x1d600, RQG_RECORDS = 0x1d640, RQG_FONT = 0x1d700, RQG_TEXTS = 0x1d800, RQG_LISTS = 0x1da00, RQG_MONTHS = 0x1db00;
static const std::vector<U> RQG_GLOBALS = {0x10eea60, 0x13037e0, 0x1302bd8, 0x12f84c8, 0x1305dd8, 0x1306194, 0x1106c54, 0x10eee70, 0x10eee74, 0x10eee78, 0x10eee7c, 0x10eee80, 0x10eee84, 0x10eee88, 0x10eee8c};
static float __fastcall rqg_opacity(U parent) { dev_note(0x484c70, parent); return (float)(dev_next() % 1000) / 999; }
static void __fastcall rqg_renderer(U self) { dev_note(0x699ea0, self), rpv_global(0x12f84c8) = self; }
static U __cdecl rqg_guests() { dev_note(0x708520, 1); if (dev_next() % 2) rpv_global(0x1306194) = ic_p(RQG_GUESTS); return ic_p(RQG_GUESTS); }
static void __thiscall rqg_ground(void *self, const U *box, const U *colour) { h6_note<0x694e90>((U)(uintptr_t)self, colour[0]), rpx_words<0x694e90, 4>(box); }
static U __thiscall rqg_lines(void *self, const U *box, U points, const U *colour) {
    h6_note<0x695e80>((U)(uintptr_t)self, points, colour[0]), rpx_words<0x695e80, 4>(box);
    U &next = *arena<U>(0x2c);
    if (dev_next() % 6 == 0) return 0;
    next += next < 0x13f00 ? points * 8 : 0;
    return ic_p(next - points * 8);
}
static U __thiscall rqg_colour(void *self, U *to, U what) { h6_note<0x611c20>((U)(uintptr_t)self, what), to[0] = dev_next(); return (U)(uintptr_t)to; }
static long double __fastcall rqg_in_units(U unit, U, float v) { dev_note(0x49cac0, unit), dev_note(0x49cac0, *(U *)&v); return (long double)v * 1.7f; }
static U **rqg_text(U **to) { *to = re_text(re_one_of(RE_WORDS)); return to; }
static U **__fastcall rqg_money(U **to, U amount, U none) { dev_note(0x6be770, amount), dev_note(0x6be770, none); return rqg_text(to); }
static U **__fastcall rqg_units(U **to, U unit, U v) { dev_note(0x49dc50, unit), dev_note(0x49dc50, v); return rqg_text(to); }
static U **__thiscall rqg_warmth(U **to, U v) { dev_note(0x9ea1f0, v); return rqg_text(to); }
static void __thiscall rqg_measured(void *self, float *size, U *const *text, U font, U a, U b, U room) { h6_note<0x692710>((U)(uintptr_t)self, font, a, b, room), nb_note(0x692710, *text), size[0] = (float)(dev_next() % 1000) / 7, size[1] = (float)(dev_next() % 100) / 7; }
static void __thiscall rqg_placed(void *self, const U *box, U *const *text, const U *colour, U font, U a, U b, U c, U d, U e, U f) { h6_note<0x695220>((U)(uintptr_t)self, colour[0], font, a, b, c, d, e), dev_note(0x695220, f), nb_note(0x695220, *text), rpx_words<0x695220, 4>(box); }
template <U AT> static U __thiscall rqg_record(void *self) { h6_note<AT>((U)(uintptr_t)self); return dev_next() % 8 ? ic_p(RQG_RECORDS + dev_next() % 3 * 0x14) : 0; }
static U __thiscall rqg_every(void *self) { h6_note<0x7000314>((U)(uintptr_t)self); return dev_next() % 3 + 1; }
static U __thiscall rqg_has(void *self) { h6_note<0x7000318>((U)(uintptr_t)self); return dev_next() % 3 ? dev_next() % 24 : dev_next() % 1200; }
static void rqg_records(Rng &r, U at) {
    const int room = r.range(1, 16);
    *arena<U>(at) = ic_p(RQG_VALUES + (U)r.range(0, 7) * 0x40), *arena<U>(at + 4) = (U)r.range(0, room - 1), *arena<U>(at + 8) = (U)room, *arena<U>(at + 0xc) = (U)r.range(r.range(0, 3) ? 5 : 0, 16), *arena<U>(at + 0x10) = r.range(0, 1) ? r.next() & ~0xffu : r.next();
}
static void rqg_graph(Rng &r) {
    h6_fresh(r), *arena<U>(0x2c) = 0x8000, rc_noise(r, 0x8000, 0x9000), rc_noise(r, 0x1c000, 0x1de00);
    for (U k = 0; k < 11; k++) rqg_records(r, RQG_PARK + 0x60 + k * 0x14), rqg_records(r, RQG_GUESTS + 0x60 + k * 0x14);
    for (U k = 0; k < 3; k++) rqg_records(r, RQG_RECORDS + k * 0x14);
    static const float BY[] = {1000, 100, 10, 1, 0.01f, 300};
    for (U k = 0; k < 8; k++) {
        const float by = BY[r.range(0, 5)];
        const int least = r.range(0, 1) ? 0 : -1000;
        for (U i = 0; i < 16; i++) *arena<float>(RQG_VALUES + k * 0x40 + i * 4) = (float)r.range(least, 1000) / by;
    }
    ic_self(0x3c) = r.range(0, 1) ? ic_p(RQG_FONT) : 0, *arena<float>(IC_SELF + 0xc4) = (float)r.range(0, 1000) / 999;
    const float s = (float)r.range(1, 40) / 20;
    const int left = r.range(-100, 300), top = r.range(-100, 300);
    const float area[] = {(float)left / 3, (float)top / 3, (float)(left + r.range(100, 1500)) / 3, (float)(top + r.range(200, 1200)) / 3};
    for (U i = 0; i < 4; i++) *arena<float>(IC_SELF + 0x7c + i * 4) = area[i];
    // the buttons and what they are for
    U can = 0;
    const int first = r.range(0, 28);
    for (int i = 0; i < 6; i++) can |= 1u << (r.range(0, 2) ? r.range(0, 28) : r.range(0, 3) ? (first + i) % 29 : r.range(0, 31));
    ic_self(0xd8) = can, ic_self(0xf8) = (r.range(0, 1) ? can : can & r.next()) | (r.range(0, 5) ? 0 : 1u << r.range(0, 31)), ic_self(0xfc) = r.range(0, 1) ? ic_self(0xf8) : r.next(), ic_self(0xdc) = r.range(0, 1) ? 1u << r.range(0, 31) : r.next();
    const int count = r.range(0, 6);
    ic_self(0xe4) = ic_p(RQG_LISTS), ic_self(0xe8) = ic_p(RQG_LISTS + 0x40), ic_self(0xf4) = (U)count, ic_self(0xec) = (U)r.range(-1, 5), ic_self(0xf0) = (U)r.range(-1, 6);
    for (U i = 0; i < 6; i++) {
        const U button = RQG_BUTTONS + i * 0x180;
        *arena<U>(RQG_LISTS + i * 4) = ic_p(button), *arena<U>(RQG_LISTS + 0x40 + i * 4) = (U)r.range(-1, 5), *arena<U>(button + 0x13c) = ic_p(RQG_LISTS + 0x80), *arena<U>(button + 0x140) = 1u << r.range(0, 3);
        for (U at : {0x80u, 0x88u}) *arena<float>(button + at) = (float)r.range(0, 3000) / 7;
    }
    *arena<U>(RQG_LISTS + 0x80) = r.next();
    for (U i = 0; i < 5; i++) re_text_at(r, RQG_TEXTS + i * 0x40, RE_WORDS[r.range(0, 4)]), ic_self(0x100 + i * 4) = ic_p(RQG_TEXTS + i * 0x40);
    ic_self(0xe0) = r.range(0, 2) || (can >> 24) ? ic_p(RQG_RIDE) : 0;
    rpq_table(RQG_RIDE, RQG_RIDE + 0x10, {{0, (void *)&rqg_record<0x7000300>}, {4, (void *)&rqg_record<0x7000304>}, {8, (void *)&rqg_record<0x7000308>}, {0xc, (void *)&rqg_record<0x700030c>}, {0x10, (void *)&rqg_record<0x7000310>}, {0x14, (void *)rqg_every}, {0x18, (void *)rqg_has}});
    *arena<float>(RQG_FONT + 4) = (float)r.range(1, 100) / 7, *arena<float>(RQG_FONT + 8) = (float)r.range(1, 100) / 9;
    for (U i = 0; i < 8; i++) {
        rpv_global(0x10eee70 + i * 4) = ic_p(RQG_MONTHS + i * 0x20), *arena<U>(RQG_MONTHS + i * 0x20 + 8) = r.range(0, 5) ? ic_p(RQG_MONTHS + i * 0x20 + 0x10) : 0;
        for (U j = 0; j < 4; j++) *arena<uint16_t>(RQG_MONTHS + i * 0x20 + 0x10 + j * 2) = j < 3 ? (uint16_t)r.range('a', 'z') : 0;
    }
    rpv_global(0x10eea60) = r.next(), rpv_global(0x13037e0) = ic_p(RQG_FONT), *(float *)0x1302bd8 = s, rpv_global(0x12f84c8) = r.range(0, 3) ? ic_p(0x1dc00) : 0, rpv_global(0x1305dd8) = r.range(0, 3) ? ic_p(RQG_PARK) : 0;
    rpv_global(0x1306194) = r.range(0, 3) ? ic_p(RQG_GUESTS) : 0, rpv_global(0x1106c54) = r.range(0, 3) ? ic_p(0x1dc80) : 0;
    *arena<float>(0x1dcc8) = (float)r.range(-3000, 9000), *arena<float>(0x1dcd4) = (float)r.range(0, 300);
}
#else
    {
        RprStubs goes = {{0x475180, (void *)rqa_chance}, {0x708520, (void *)&rqa_single<0x708520, RQA_PARK>}, {0x6c1da0, (void *)&rqa_single<0x6c1da0, RQA_PARK>}, {0x444090, (void *)&rqa_single<0x444090, RQA_POOLS>}, {0x9c5560, (void *)&rqa_single<0x9c5560, RQA_OTHER>}, {0x9ead70, (void *)rqa_weather},
            IC_T(758e60, U), {0x7caea0, (void *)&rqa_part<0x7caea0, RQA_BAG, 5>}, {0x7837d0, (void *)&rpz_seldom<0x7837d0, 3, U, U>}, {0x7c31e0, (void *)&rpz_seldom<0x7c31e0, 2, U, U>}, {0x950e10, (void *)rqa_shells}, {0x9d5de0, (void *)&h6t<0x9d5de0, U, U, U, U, U>}, IC_T(9d5cb0, U), IC_T(7cadd0),
            {0x773150, (void *)&rqa_part<0x773150, RQA_OBJECT, 3, U>}, IC_T(7cf660, U, U), {0x7b6180, (void *)rqa_people}, {0x7b9aa0, (void *)&rqa_part<0x7b9aa0, RQA_OTHER, 3, U, U, U, U>}, {0x786340, (void *)&rpz_seldom<0x786340, 2>}, {0x49b610, (void *)&rpz_seldom<0x49b610, 4, U, U>},
            {0x75ef80, (void *)&ic_small<0x75ef80, 6>}, {0x7854e0, (void *)&rpz_seldom<0x7854e0, 2>}, {0x7e9130, (void *)rqa_rule}, IC_T(785560), IC_T(7855e0), IC_T(784640, U), {0x4a87a0, (void *)&rqa_part<0x4a87a0, RQA_OTHER, 2>}, {0x4cd590, (void *)&ic_small<0x4cd590, 3, U>}, IC_T(773ad0), IC_T(760810),
            {0x758b10, (void *)&rqa_part<0x758b10, RQA_GROUP, 4>}, {0x758150, (void *)&rqa_gives<0x758150, RQA_OTHER>}, {0x833850, (void *)&rqa_gives<0x833850, RQA_PIECE>}, {0x81ce00, (void *)&rpz_seldom<0x81ce00, 2, U>}, IC_T(7cd220, U, U), IC_T(75e4c0), IC_T(7ce720), {0xcd27d0, (void *)rqa_lower}, IC_T(75e740),
            {0xa9f170, (void *)rqa_at}, {0xaa0250, (void *)&rqa_part<0xaa0250, RQA_POOLS, 6, U>}, {0xa887f0, (void *)rqa_dirtier}, {0xa883a0, (void *)rqa_how_dirty}, IC_T(758370), {0x9c5d50, (void *)rqa_effect}, IC_T(9d4e50, U, U), {0x80a7f0, (void *)rqa_codes}, {0x783850, (void *)rqa_find},
            {0x783750, (void *)rqa_thing}, IC_T(784320, U), IC_T(784dd0, U), IC_T(783e40, U, U), IC_T(75e0d0), {0x46d9d0, (void *)rqa_held}, IC_T(8055c0, U), {0x805750, (void *)rpw_none}, {0x40f730, (void *)nt_plain_gone}};
        for (const auto &s : RE_TEXTS) goes.push_back({s.at, s.stand_in});
        Test t1{0x765990, rqa_guest, [](void *fn) { return rpw_with_globals(RQA_GLOBALS, [&] { return ((void(__thiscall *)(void *))fn)(arena<void>(IC_SELF)), Result{}; }); }};
        t1.iterations = 60000;
        h6_with(t1, goes, RQA_GLOBALS);
        quick(t1);
        RprStubs graph = {{0x484c70, (void *)rqg_opacity}, {0x699ea0, (void *)rqg_renderer}, {0x6c1da0, (void *)&rqa_single<0x6c1da0, RQG_PARK>}, {0x708520, (void *)rqg_guests}, {0x444090, (void *)&rqa_single<0x444090, 0x1dc80>}, {0x694e90, (void *)rqg_ground}, {0x695e80, (void *)rqg_lines},
            {0x611c20, (void *)rqg_colour}, {0x49cac0, (void *)rqg_in_units}, {0x6be770, (void *)rqg_money}, {0x49dc50, (void *)rqg_units}, {0x9ea1f0, (void *)rqg_warmth}, {0x692710, (void *)rqg_measured}, {0x695220, (void *)rqg_placed}, {0xddcdb5, (void *)rpm_print}};
        for (const auto &s : RE_TEXTS) graph.push_back({s.at, s.stand_in});
        Test t2{0x612250, rqg_graph, [](void *fn) { return rpw_with_globals(RQG_GLOBALS, [&] { return ((void(__thiscall *)(void *))fn)(arena<void>(IC_SELF)), Result{}; }); }};
        t2.iterations = 30000;
        h6_with(t2, graph, RQG_GLOBALS);
        quick(t2);
    }
#endif
