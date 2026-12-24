// Long functions that say the same thing again and again, the thirty-fourth lot (forever/src/rewrite/repeats_zh.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- a guest's way to a ride that is swum (the pieces and seats are those of repeats_zf.inc) ----
static float __fastcall ruz_far(U self) { static const float HOW[] = {0, 0.5f, 1, 1.0001f, 7}; dev_note(0x4e5ee0, self); return HOW[dev_next() % 5]; }
static U __thiscall ruz_busy(U self, U with) { h6_note<0x4eb0a0>(self, with); if (dev_next() % 5 == 0) *arena<U>(IC_SELF + 0x144) ^= 4; return (dev_next() & ~0xffu) | dev_next() % 2; }
static void ruz_swimming(Rng &r) {
    rug_boarding(r);
    U *const self = arena<U>(IC_SELF);
    self[0x140 / 4] = r.range(0, 9) ? (U)r.range(0, 12) : (U)r.range(-1, 14);
}
// ---- a number in words ----
enum : U { RUY_OWN = 0x10000, RUY_PARK = 0x10100 };
#define RUY_GLOBALS {0x1305dd8}
template <U AT> static U *__fastcall ruy_whole(U *to, U number) { dev_note(AT, number), *to = dev_next(); return to; }
template <U AT> static U *__thiscall ruy_real(U *to, U number) { dev_note(AT, number), *to = dev_next(); return to; }
static U *__fastcall ruy_speed(U *to, U how, U number) { dev_note(0x444f10, how & 0xff), dev_note(0x444f10, number), *to = dev_next(); return to; }
static U *__fastcall ruy_money(U *to, U number, U how) { dev_note(0x6be770, number), dev_note(0x6be770, how), *to = dev_next(); return to; }
template <U AT> static U __thiscall ruy_own(U own, U *to, U number) { h6_note<AT>(own, number), *to = dev_next(); return 0; }
static void __fastcall ruy_tidied(const char *letters) { h9c_note(0x49d480, letters); }
static void ruy_number(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10200), *arena<U>(0x2c) = 0x10400;
    rpq_table(RUY_OWN, 0x10300, {{0, (void *)&ruy_own<0x7000970>}, {4, (void *)&ruy_own<0x7000971>}});
    rpv_global(0x1305dd8) = r.range(0, 2) ? ic_p(RUY_PARK) : 0;
    U *const self = arena<U>(IC_SELF);
    self[0xdc / 4] = (r.next() & ~0x1f000u) | (U)r.range(0, 19) << 12;
    if (r.range(0, 1)) self[0xdc / 4] ^= 0x800;
    self[0x148 / 4] = (U)r.range(0, 9), self[0x14c / 4] = (U)r.range(0, 5), self[0x150 / 4] = r.range(0, 3) ? ic_p(RUY_OWN) : 0;
    const float real = r.range(0, 4) ? (float)r.range(-90000, 90000) / 16 : 0;
    *arena<U>(0x60) = r.range(0, 4) ? r.next() >> r.range(0, 31) : 0, *arena<float>(0x64) = real;
}
// ---- what is shown of a guest ----
enum : U { RUX_GUEST = 0x10000, RUX_MIND = 0x10100, RUX_SEAT = 0x10400, RUX_CLOCK = 0x10900 };
#define RUX_GLOBALS {0x1106c54}
template <U AT> static U __fastcall rux_age(U guest) { dev_note(AT, guest); return dev_next() % 90; }
template <U AT> static const char *__fastcall rux_letters(U of_it) { static const char *const WHAT[] = {"Adult", "", "walks:to"}; dev_note(AT, of_it); return WHAT[dev_next() % 3]; }
static void __thiscall rux_says(U line, U **text) { h6_note<0x615d70>(line), rtb_note_wide(0x615d70, *text); }
static void __thiscall rux_says_bytes(U line, const char *text) { h6_note<0x616260>(line), h9c_note(0x616260, text); }
static U *__thiscall rux_name(U guest, U **to) { h6_note<0x4c12a0>(guest), *to = re_text(re_one_of(RE_WORDS)); return (U *)to; }
template <U AT> static U *__fastcall rux_words(U **to, U which) { dev_note(AT, which), *to = re_text(re_one_of(RE_WORDS)); return (U *)to; }
static void rux_guest(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10a00), *arena<U>(0x2c) = 0x10b00;
    U *const self = arena<U>(IC_SELF);
    self[2] = r.range(0, 4) ? ic_p(RUX_GUEST) : 0, self[3] = r.range(0, 4) ? ic_p(RUX_MIND) : 0, self[4] = r.range(0, 4) ? ic_p(RUX_SEAT) : 0;
    rpv_global(0x1106c54) = r.range(0, 2) ? ic_p(RUX_CLOCK) : 0;
    *arena<float>(RUX_GUEST + 0x7c) = rsr_near(r, 900), *arena<float>(RUX_CLOCK + 0x48) = rsr_near(r, 900);
}
// ---- the end of a water slide ----
enum : U { RUV_MODEL = 0x10000, RUV_BONES = 0x10200, RUV_STATION = 0x10300, RUV_KIND = 0x10340, RUV_PEOPLE = 0x10380, RUV_REFS = 0x10400 };
#define RUV_GLOBALS {0x130b5c8}
static U __thiscall ruv_bone(U bones, U **name) { h6_note<0x7000980>(bones), rtb_note_wide(0x7000980, *name); return dev_next() % 5 ? dev_next() & 0xffff : ~0u; }
static float *__thiscall ruv_place(U bones, float *to, U which) { h6_note<0x7000981>(bones, which); for (U i = 0; i < 16; i++) to[i] = rpx_float(); return to; }
template <U AT, U THERE> static U __fastcall ruv_maybe(U self) { dev_note(AT, self); return *arena<U>(THERE); }
static void __fastcall ruv_box(U *box) { dev_note(0x843900, 1); for (U i = 0; i < 8; i++) box[i] = dev_next(); }
static void __thiscall ruv_around(U self, U *box) { h6_note<0x7000982>(self), rpx_words<0x7000982, 8>(box); for (U i = 0; i < 4; i++) box[i] = dev_next() % 100; }
static void ruv_slide(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10500), *arena<U>(0x2c) = 0x14000, *arena<U>(0x60) = r.range(0, 4) ? 0 : r.next() | 1;
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}}), rpv_global(0x130b5c8) = 0;
    rsr_ref(r, IC_SELF + 0x58, ic_p(RUV_MODEL), 0, RUV_REFS), *arena<U>(RUV_MODEL + 0x84) = ic_p(RUV_BONES);
    rpq_table(RUV_BONES + 8, 0x10600, {{0, (void *)ruv_bone}, {8, (void *)ruv_place}}), rpq_table(IC_SELF, 0x10640, {{0x1c, (void *)ruv_around}});
    *arena<U>(IC_SELF + 0x350) = r.range(0, 4) ? 0 : (U)r.range(1, 4);
    *arena<U>(0x68) = r.range(0, 5) ? r.next() | 1 : 0, *arena<U>(0x6c) = r.range(0, 5) ? r.next() | 1 : 0;
    *arena<uint8_t>(RUV_KIND) = r.range(0, 3) ? 0x15 : (uint8_t)r.next(), *arena<uint8_t>(RUV_KIND + 1) = (uint8_t)r.range(0, 5);
}
// ---- the looks of people, in folders ----
enum : U { RUU_SEARCH = 0x10000, RUU_LEFT = 0x10040 };
static void __thiscall ruu_look(U *search, U **folder, U **pattern) { re_note_bytes(0xbe5570, *folder), re_note_bytes(0xbe5570, *pattern), search[0] = dev_next(), search[1] = ic_p(RUU_SEARCH); }
static U __thiscall ruu_more(U) {   // (a number of files in all, however many folders)
    U &left = *arena<U>(RUU_LEFT);
    dev_note(0x7000990, left);
    if (!left || dev_next() % 5 == 0) return dev_next() & ~0xffu;
    left--;
    return dev_next() | 1;
}
static U *__thiscall ruu_name(U *, U **to) { static const char *const NAMES[] = {"Adult_Stub.common.ovl", ".", "..", "Teen", "a_b_c", ""}; dev_note(0x4042d0, 1), *to = re_text(re_one_of(NAMES), true); return (U *)to; }
static U __thiscall ruu_found(U **text, U letter, U from) {
    dev_note(0xbcf540, letter & 0xffff), dev_note(0xbcf540, from), re_note_bytes(0xbcf540, *text);
    for (U i = 0; i < (*text)[1]; i++) if (((const char *)(uintptr_t)(*text)[3])[i] == '_') return i;
    return ~0u;
}
static U *__thiscall ruu_part(U **text, U **to, U from, U count) { re_note_bytes(0xbd0e90, *text), dev_note(0xbd0e90, from), dev_note(0xbd0e90, count), *to = re_text(re_one_of(RE_WORDS), true); return (U *)to; }
static U *__fastcall ruu_path(U **to, const char *folder, U **name) { h9c_note(0x438960, folder ? folder : "none"), re_note_bytes(0x438960, *name), *to = re_text(re_one_of(RE_WORDS), true); if (dev_next() % 3 == 0) (*to)[2] = (*to)[1]; return (U *)to; }
static U *__thiscall ruu_joined(U **text, U **to, const char *more) { re_note_bytes(0x403e10, *text), h9c_note(0x403e10, more), *to = re_text(re_one_of(RE_WORDS), true); if (dev_next() % 3 == 0) (*to)[2] = (*to)[1]; return (U *)to; }
static U __thiscall ruu_same(U **text, U **other) { re_note_bytes(0xbcf040, *text), re_note_bytes(0xbcf040, *other); return dev_next() % 3 - 1; }
static void __thiscall ruu_room(U **text, U length) { re_note_bytes(0xbd02b0, *text), dev_note(0xbd02b0, length), (*text)[2] = length + 1, ((char *)(uintptr_t)(*text)[3])[length] = '#'; }
static void __thiscall ruu_taken(U self, const char *path) { h6_note<0x7bcb20>(self), h9c_note(0x7bcb20, path); }
static U __cdecl ruu_top(const char *folder, const char *top) { h9c_note(0xde22df, folder), h9c_note(0xde22df, top); return dev_next() % 2; }
static void __thiscall ruu_loaded(U bar, U **text, U share, U how) { h6_note<0x617eb0>(bar, share, how), rtb_note_wide(0x617eb0, *text); }
#define RUU_GLOBALS {0x12f5770}
static void ruu_looks(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10080), *arena<U>(0x2c) = 0x10200, *arena<U>(RUU_LEFT) = (U)r.range(0, 9), *arena<U>(0x60) = (U)r.range(0, 1), rpv_global(0x12f5770) = r.next();
    rpq_table(RUU_SEARCH, 0x10100, {{4, (void *)ruu_more}, {8, (void *)&h6t<0x7000991>}, {0x10, (void *)&rug_says<0x7000992>}});
    *arena<U>(IC_SELF + 0x64) = (U)r.range(1, 40), *arena<U>(IC_SELF + 0x68) = (U)r.range(0, 40);
}
// ---- a park made ready ----
#define RUN2_GLOBALS {0x1311650, 0x130625c, 0x130aad8, 0x12f5770, 0x12f575c, 0x12f5768, 0x1341408, 0x1106e38, 0x13064a4, 0x12f4b1c, 0x13d0200, 0x13ce934, 0x13ce71c, 0x1310ef8, 0x1342788, 0x134276c}
template <U AT> static U __cdecl run2_done() { dev_note(AT, 1); return dev_next() | 0x80000000; }
static void run2_park(Rng &r) {
    h6_fresh(r), rc_noise(r, RUP_TERRAIN, 0x10300), *arena<U>(0x2c) = 0x10400;
    for (U at : std::vector<U>RUN2_GLOBALS) rpv_global(at) = r.next();
    rpv_global(0x1311650) = r.range(0, 2) ? ic_p(RUP_TERRAIN) : 0, rpv_global(0x130625c) = r.range(0, 2) ? ic_p(RUP_WAYS) : 0, rpv_global(0x130aad8) = r.range(0, 2) ? ic_p(RUP_PATHS) : 0;
}
#else
    {
        const RprStubs swimming = {{0x4d1c30, (void *)rug_there}, IC_T(4d2800, U, U), {0x5316a0, (void *)&rug_seat<0x5316a0>}, IC_T(5355b0, U), {0x531730, (void *)&rug_seat<0x531730>}, IC_T(5355e0, U), {0x4eb0a0, (void *)ruz_busy}, IC_T(4ea3c0), {0x4e7e00, (void *)&rug_says<0x4e7e00, U>},
            IC_T(4eb1f0), IC_T(4eb3d0), IC_T(4ea320), {0x4e5ee0, (void *)ruz_far}, IC_T(4ea380), {0x4e5f20, (void *)&rug_says<0x4e5f20>}, {0x4e6ca0, (void *)&rug_says<0x4e6ca0, U>}, IC_T(4e5f00, U), {0x4e6670, (void *)&rug_says<0x4e6670, U>}, {0x4e9e50, (void *)&rug_says<0x4e9e50, U, U>}, IC_T(4e5f80)};
        Test t{0x4eb650, ruz_swimming, [](void *fn) { return rpw_with_globals(RUG_GLOBALS, [&] { return Result{((U(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)) & 0xff}; }); }};
        t.iterations = 60000;
        h6_with(t, swimming, RUG_GLOBALS);
        quick(t);

        const auto with_texts = [](RprStubs stubs) {
            for (const auto &s : RE_TEXTS) if (s.stand_in != (void *)re_alloc) stubs.push_back({s.at, s.stand_in});
            stubs.push_back({0xbcdfc0, (void *)rsw_memory}), stubs.push_back({0xbcdfd0, (void *)rsw_memory}), stubs.push_back({0xddcdb5, (void *)rpm_print});
            return stubs;
        };
        const RprStubs number = with_texts({{0x442c60, (void *)&ruy_whole<0x442c60>}, {0x443b70, (void *)&ruy_whole<0x443b70>}, {0x443ae0, (void *)&ruy_whole<0x443ae0>}, {0x442fd0, (void *)&ruy_whole<0x442fd0>}, {0x443340, (void *)&ruy_whole<0x443340>}, {0x9ea1f0, (void *)&ruy_real<0x9ea1f0>},
            {0x49dd30, (void *)&ruy_real<0x49dd30>}, {0x430be0, (void *)&ruy_real<0x430be0>}, {0x49ddb0, (void *)&ruy_real<0x49ddb0>}, {0x49de30, (void *)&ruy_real<0x49de30>}, {0x444f10, (void *)ruy_speed}, {0x6be770, (void *)ruy_money}, {0x49d480, (void *)ruy_tidied},
            {0x6c1da0, (void *)&rtb_the<0x6c1da0, RUY_PARK>}});
        Test t1{0x6a1120, ruy_number, [](void *fn) { return rpw_with_globals(RUY_GLOBALS, [&] { return Result{((U(__thiscall *)(void *, void *, U, U))fn)(arena<void>(IC_SELF), arena<void>(0x70), *arena<U>(0x60), *arena<U>(0x64))}; }); }};
        t1.iterations = 60000;
        h6_with(t1, number, RUY_GLOBALS);
        quick(t1);

        const RprStubs guest = with_texts({{0x4bf100, (void *)&rux_age<0x4bf100>}, {0x4bf0b0, (void *)&rux_age<0x4bf0b0>}, {0x444090, (void *)&rtb_the<0x444090, RUX_CLOCK>}, {0x615d70, (void *)rux_says}, {0x616260, (void *)rux_says_bytes}, IC_T(6162d0, U), {0x4bef70, (void *)&rux_letters<0x4bef70>},
            {0x4de1c0, (void *)&rux_letters<0x4de1c0>}, {0x4c12a0, (void *)rux_name}, {0x532110, (void *)&rux_words<0x532110>}, {0x4c3eb0, (void *)&rux_words<0x4c3eb0>}});
        Test t2{0x4b9d60, rux_guest, [](void *fn) { return rpw_with_globals(RUX_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), 3), Result{}; }); }};
        t2.iterations = 20000;
        h6_with(t2, guest, RUX_GLOBALS);
        quick(t2);

        const RprStubs slide = with_texts({IC_T(5c9640, U), IC_T(5c1070), IC_T(5c7450), IC_T(5cb500), {0x5bffe0, (void *)&ruv_maybe<0x5bffe0, 0x68>}, {0x5d4950, (void *)&ruv_maybe<0x5d4950, 0x6c>}, IC_T(bb4280), {0xbb3e70, (void *)&rtg_its<0xbb3e70, RUV_KIND>}, {0x843900, (void *)ruv_box},
            {0x491140, (void *)&rtb_the<0x491140, RUV_PEOPLE>}, IC_T(b98870, U, U, U, U), IC_T(5c83a0, U, U)});
        Test t3{0x5cc010, ruv_slide, [](void *fn) { return rpw_with_globals(RUV_GLOBALS, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)), Result{}; }); }};
        t3.iterations = 30000;
        h6_with(t3, slide, RUV_GLOBALS);
        quick(t3);

        RprStubs looks = with_texts({{0xbe5570, (void *)ruu_look}, {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, {0x4042d0, (void *)ruu_name}, {0xbcf540, (void *)ruu_found}, {0xbd0e90, (void *)ruu_part}, {0x438960, (void *)ruu_path}, {0x403e10, (void *)ruu_joined}, {0xbcf040, (void *)ruu_same},
            {0xbd02b0, (void *)ruu_room}, {0x7bcb20, (void *)ruu_taken}, {0xde22df, (void *)ruu_top}, {0x617eb0, (void *)ruu_loaded}});
        looks.push_back({0xbd0520, (void *)rud_empty});
        Test t4{0x7bd760, ruu_looks, [](void *fn) { return rpw_with_globals(RUU_GLOBALS, [&] { return ((void(__thiscall *)(void *, const char *, U))fn)(arena<void>(IC_SELF), *arena<U>(RUU_LEFT) % 4 || *arena<U>(0x60) ? "Characters\\" : nullptr, *arena<U>(0x60)), Result{}; }); }};
        t4.iterations = 20000;
        h6_with(t4, looks, RUU_GLOBALS);
        quick(t4);

        const RprStubs park = with_texts({IC_T(617e40, U, U), IC_T(9b0890, U, U), {0x617eb0, (void *)ruu_loaded}, {0x733270, (void *)&run2_done<0x733270>}, {0x73b7c0, (void *)&run2_done<0x73b7c0>}, {0xac4980, (void *)&run2_done<0xac4980>}, {0xba68d0, (void *)&run2_done<0xba68d0>}, IC_T(4632e0, U),
            {0x7bea50, (void *)&run2_done<0x7bea50>}, IC_T(744a90), {0x8d63a0, (void *)rup_terrain}, {0x800860, (void *)rsw_ready}, IC_T(8d41b0, U, U), {0x7232c0, (void *)&rtl_one<0x7232c0, RUP_WAYS, U, U, U>}, {0x7f0060, (void *)&rtb_the<0x7f0060, RUP_PATHS>}, {0x8839b0, (void *)&run2_done<0x8839b0>},
            IC_T(87f2b0), IC_T(4a4950), IC_T(b935a0), IC_T(b329c0), IC_T(b11320), IC_T(875e40), IC_T(a2aef0), IC_T(a2a200)});
        Test t5{0x809be0, run2_park, [](void *fn) { return rpw_with_globals(RUN2_GLOBALS, [&] { return ((void(__cdecl *)())fn)(), Result{}; }); }};
        t5.iterations = 6000;
        h6_with(t5, park, RUN2_GLOBALS);
        quick(t5);
    }
#endif
