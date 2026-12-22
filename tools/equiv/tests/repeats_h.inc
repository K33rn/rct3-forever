// Long functions that say the same thing again and again, the eighth lot (forever/src/rewrite/repeats_h.cpp), on what the files before have.
#if EQUIV_PART == 1
template <U AT, class... A> static U **__fastcall rh_wrote(U **to, A... a) { (dev_note(AT, (U)a), ...), *to = re_text(re_one_of(RE_WORDS)); return to; }
template <U AT> static U **__thiscall rh_writes(U **to, U value) { dev_note(AT, value), *to = re_text(re_one_of(RE_WORDS)); return to; }
static void __thiscall rh_says(void *label, const char *words) { h6_note<0x616260>((U)(uintptr_t)label), ra_letters(0x616260, words); }
static void __thiscall rh_says_text(void *label, U **words) { h6_note<0x615d70>((U)(uintptr_t)label), nb_note(0x615d70, *words); }
static void __fastcall rh_shortened(char *words) { ra_letters(0x49d480, words); if (dev_next() & 1) words[dev_next() % 3] = 0; }
static void rh_labels(Rng &r) { for (U at : {0xe0u, 0xe4u}) ic_self(at) = r.next(); for (U at = 0xec; at < 0x128; at += 4) ic_self(at) = r.next(); }
static U rh_bits(float v) { U w; memcpy(&w, &v, 4); return w; }
// a pass of an effect
static U __stdcall rh_told(void *device, U what, U value) { h6_note<0x50000e4>((U)(uintptr_t)device, what, value); return dev_next(); }
static void rh_pass(Rng &r) {
    rc_noise(r, 0x1c000, 0x1c200);
    ic_self(0x24c) = ic_p(0x1c000), *arena<U>(0x1c000) = ic_p(0x1c100), *arena<void *>(0x1c1e4) = (void *)rh_told;
    ic_self(0x2134) = ic_p(0x1c040), ic_self(0x2140) = ic_p(0x1c080);
    U *const look = arena<U>(0x1c040);
    *(float *)(look + 2) = r.range(0, 2) ? (float)r.range(0, 1000) * 0.001f : r.range(0, 1) ? 1.0f : 1.5f;
    for (U at : {0xcu, 0x10u, 0x18u, 0x20u, 0x24u, 0x28u, 0x2cu, 0x30u, 0x34u, 0x38u, 0x3cu}) look[at / 4] = (U)r.range(0, 3);
    look[6] = (U)r.range(0, 15), look[7] = (U)r.range(0, 1) * r.next(), look[16] = r.range(0, 3) ? r.next() : 0;
    for (U i = 0; i < 0x14; i++) arena<uint8_t>(0x1c080)[i] = (uint8_t)(r.range(0, 1) * r.range(0, 3));
    arena<uint8_t>(0x1c080)[6] = (uint8_t)r.range(0, 15), arena<uint8_t>(0x1c080)[0xd] = (uint8_t)r.range(0, 255);
    for (U at : {0x420u, 0x404u, 0x2274u, 0x2278u, 0x227cu, 0x2280u, 0x2284u, 0x2288u, 0x2270u, 0x228cu, 0x2290u, 0x2294u, 0x414u, 0x410u}) ic_self(at) = (U)r.range(0, 3);
    for (U at = 0x428; at <= 0x444; at += 4) ic_self(at) = (U)r.range(0, 3);
    ic_self(0x4ec) = r.next(), ic_self(0x21a8) = r.range(0, 1) ? ic_self(0x4ec) : r.next(), ic_self(0x6f0) = (U)r.range(0, 3);
    ic_self(0x1cb8) = (U)r.range(0, 3), ic_self(0x1cac) = (U)r.range(0, 3);
    arena<U>(0x60)[0] = ic_p(0x1c0c0), arena<U>(0x60)[1] = ic_p(0x1c0c4);
}
static const char *const RH_FILES[] = {"a.jpg", "b.JPEG", "c.bmp", "d.Dds", "e.dib", "f.hdr", "g.pfm", "h.png", "i.PPM", "j.tga", "k.wmv", "l.mpg", "m.mpeg", "n.avi", "o.txt", "p", ".", "", "q.png.bak", ".avi", "r.jp"};
// (as the game's does: the tester's own only notes it)
static void __stdcall rh_each_gone(uint8_t *items, U size, U count, void(__thiscall *gone)(void *)) { while (count--) gone(items + count * size); }
static U **__fastcall rh_language(U **to) {
    static const char *const ALL[] = {"Korean", "Chinese", "Japanese", "SChinese", "English"};
    dev_note(0x453630, 1), *to = re_text(ALL[*arena<U>(0x1d3f0)]);
    return to;
}
static U *__thiscall rh_word(U *ref, const char *name, U table, U one) {   // (always there)
    ra_letters(0x4040f0, name), dev_note(0x4040f0, table), dev_note(0x4040f0, one), ref[0] = dev_next(), ref[2] = re_text(re_one_of(RE_WORDS))[3];
    return ref;
}
// a scene's lists
static void rh_scene(Rng &r) {
    rc_noise(r, 0x1c200, 0x1d200), nt_handles(), rc_same_ids(0x12f5264, {0x12f52bc, 0x12f5284, 0x12f5294});
    U node = 0x1c200;
    for (U at : {0x48u, 0x78u, 0xc0u, 0xd8u}) {
        U before = IC_SELF + at;
        const int count = r.range(0, 4);
        for (int i = 0; i <= count; i++, node += 0x40) {   // (the last one is the list's end)
            *arena<U>(before) = ic_p(node), *arena<U>(node + 4) = ic_p(before), *arena<U>(node) = 0, *arena<U>(node + 8) = ic_p(node + 0x10);
            ic_keep(r, node + 0x14, true), before = node;
        }
    }
    for (int k = 0; k < 6; k++) ic_part(k, 0x40) = r.next(), ic_part(k, 0x48) = r.next(), ic_part(k, 0x70) = r.range(0, 1) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
}
// a ride's strengths
static U **__fastcall rh_number(U **to, const char *how, float value) { ra_letters(0xcd2520, how), h6_note<0xcd2520>(rh_bits(value)), *to = re_text(re_one_of(RE_WORDS)); return to; }
static void rh_strengths(Rng &r) {
    ic_self(0x54) = (U)r.range(0, 7), ic_self(0x58) = ic_p(0x1c000);
    for (U at : {0x10u, 0x14u, 0x18u}) *arena<float>(0x1c000 + at) = r.range(0, 2) ? ne_real(r.next()) : 0.0f;
    *arena<int32_t>(0x1c00c) = r.range(-3, 3) * (r.range(0, 1) ? 1 : r.range(1, 1000));
    U k = 0;
    for (U g : {0x12fba88u, 0x1304cfcu, 0x1304714u, 0x12f9810u}) re_text_at(r, 0x1c100 + k * 0x40, re_one_of(RE_WORDS)), *(U *)(uintptr_t)g = ic_p(0x1c110 + k++ * 0x40);
}
// a flare
static float __fastcall rh_angle(const float *of) { h6_note<0xb2e960>(rh_bits(of[0]), rh_bits(of[1]), rh_bits(of[2])); return ne_real(dev_next()); }
static float __stdcall rh_between(float a, float b) { h6_note<0xb2e940>(rh_bits(a), rh_bits(b)); return ne_real(dev_next()); }
static int32_t __fastcall rh_side(const float *a, const float *b) { h6_note<0xb2e900>(rh_bits(a[0]), rh_bits(a[1]), rh_bits(a[2]), h6_at(b)); return (int32_t)(dev_next() % 3) - 1; }
static U __thiscall rh_placed(void *self, const float *a, const float *b) { h6_note<0xb615d0>((U)(uintptr_t)self, rh_bits(a[0]), rh_bits(a[1]), rh_bits(a[2]), h6_at(b)); return dev_next(); }
static U *__thiscall rh_referred(U *ref, U thing) { h6_note<0xb63e40>(thing), ref[0] = dev_next(), ref[5] = thing; return ref; }
static void __thiscall rh_assigned(U *slot, const U *from) { h6_note<0xb63dc0>((U)(uintptr_t)slot, from[0], from[5]), slot[5] = from[5] || !*arena<U>(0x1c2f0) ? ic_p(ic_part_at((int)(from[0] % 6))) : 0, *(uint8_t *)(slot + 6) = 1; }
static U __thiscall rh_runs(void *self, U since, U from) { h6_note<0xb61420>((U)(uintptr_t)self, since, from), *arena<U>(0x1c2f0) = 1; return dev_next() % 3; }   // (only after this may there be none)
static void rh_flare(Rng &r) {
    rc_noise(r, 0x1c200, 0x1c400), *arena<U>(0x1c2f0) = 0;
    arena<U>(0x60)[0] = ic_p(0x1c200), arena<U>(0x60)[1] = r.next(), arena<U>(0x60)[2] = ic_p(0x1c300);
    for (U at = 0x50; at < 0x80; at += 4) *arena<float>(0x1c300 + at) = ne_real(r.next());
    *arena<float>(IC_SELF + 0xdc) = r.range(0, 3) ? 0.2f : 2.0f;
    for (U at : {0xfcu, 0xbeu, 0xc2u}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, 2) ? r.range(0, 1) * r.range(1, 255) : 0);
}
static void __thiscall rh_ended(void *self, U how) { h6_note<0x5000000>((U)(uintptr_t)self, how, *arena<uint8_t>(IC_SELF + 0xfc)); }
// a line and a box
static void rh_line(Rng &r) {
    U *const a = arena<U>(0x60);
    for (U i = 0; i < 5; i++) a[i] = ic_p(0x1c000 + i * 0x20);
    *arena<U>(0x1c080) = r.next();
    const bool plain = r.range(0, 1);
    for (U i = 0; i < 3; i++) {
        float *const from = arena<float>(0x1c000) + i, *const along = arena<float>(0x1c020) + i, *const low = arena<float>(0x1c040) + i, *const high = arena<float>(0x1c060) + i;
        *low = plain ? (float)r.range(-3, 0) : -1.3f + ne_real(r.next()) * 0.2f, *high = plain ? (float)r.range(0, 3) : 1.3f + ne_real(r.next()) * 0.2f;
        *from = plain ? (float)r.range(-5, 5) : ne_real(r.next()) * 2.5f;
        const float to = plain ? (float)r.range(-2, 2) : ne_real(r.next()) * 0.8f;   // (mostly towards the box)
        *along = r.range(0, 9) ? to - *from : plain ? (float)r.range(-1, 1) : ne_real(r.next());
    }
}
// a camera; a car's body
template <U AT> static void __thiscall rh_where(void *self, U *to) { h6_note<AT>((U)(uintptr_t)self, to[3]); for (int i = 0; i < 3; i++) ((float *)to)[i] = ne_real(dev_next()) * 300; }
static void __thiscall rh_turned(float *m, const float *a, const float *b) {
    for (U i : {0u, 1u, 2u, 4u, 5u, 6u, 8u, 9u, 10u, 12u}) dev_note(0xbed970, rh_bits(m[i])), m[i] = ne_real(dev_next());
    for (U i = 0; i < 3; i++) dev_note(0xbed970, rh_bits(a[i])), dev_note(0xbed970, rh_bits(b[i]));
}
template <U AT> static float *__fastcall rh_matrix(float *, void *path, U a, U b, U c, U d, U e) {
    h6_note<AT>((U)(uintptr_t)path, a, b, c, d), dev_note(AT, e);
    for (int i = 0; i < 16; i++) arena<float>(0x1d200)[i] = ne_real(dev_next());
    return arena<float>(0x1d200);
}
#else
    {
        const U NONE = 0x12f5544;
        typedef std::vector<std::pair<uint32_t, void *>> Stubs;
        const auto texts = [](Stubs more) {
            for (const auto &s : RE_TEXTS) more.push_back({s.at, s.stand_in});
            return more;
        };
        static const std::vector<NcCase> cases = {
            {{0x66d5c0, NONE, true, 1, {}, texts({{0x6be770, (void *)&rh_wrote<0x6be770, U, U>}, {0x615d70, (void *)rh_says_text}, {0x616260, (void *)rh_says}, IC_T(616270, U), IC_T(66ce00, U), {0x49d480, (void *)rh_shortened}, {0xddcdb5, (void *)rf_print},
                {0x49dd30, (void *)&rh_writes<0x49dd30>}, {0x49d580, (void *)&rh_writes<0x49d580>}, {0x430be0, (void *)&rh_writes<0x430be0>}, {0x49de30, (void *)&rh_writes<0x49de30>}}), {}, [](Rng &r) {
                rc_noise(r, 0x1c000, 0x1c200), rh_labels(r), arena<U>(0x60)[0] = r.range(0, 5) ? ic_p(0x1c000) : 0;
                *arena<uint8_t>(0x1c05c) = (uint8_t)(r.range(0, 2) ? r.range(1, 255) : 0), *arena<U>(0x1c0fc) = r.range(0, 3) ? r.next() : 0;
                for (U i = 0; i < 3; i++) *arena<float>(0x1c040 + i * 4) = ne_real(r.next()) * 100;
            }, 'v'}, 't', {}},
            {{0xc90990, NONE, true, 2, {}, {}, {}, rh_pass, 'v'}, 't', {}},
            {{0x41d080, NONE, true, 1, {}, texts({{0xddcf39, (void *)rh_each_gone}}), {}, [](Rng &r) { re_text_at(r, 0x1c000, RH_FILES[r.range(0, 20)]), *arena<U>(0x1c080) = ic_p(0x1c000), arena<U>(0x60)[0] = ic_p(0x1c080); }, 'b'}, 'O', {}},
            {{0x442570, NONE, true, 0, {}, texts({{0x453630, (void *)rh_language}, {0x4040f0, (void *)rh_word}, {0xbd1880, (void *)&re_struct_gone<0xbd1880>}}), {}, [](Rng &r) {
                arena<U>(0x60)[0] = ic_p(0x1c000), arena<U>(0x60)[1] = r.range(0, 1) ? (U)r.range(-1, 31) : r.next(), *arena<U>(0x1d3f0) = (U)r.range(0, 4);
            }, 'w'}, 'f', {}},
            {{0x4d7fc0, NONE, true, 0, {}, texts({IC_T(484780), IC_T(6af760), IC_T(6b0150), IC_T(63a9c0)}), {IC_V(0, 0, U), IC_V(0, 0xfc)}, [](Rng &r) {
                for (U at = 0x100; at < 0x198; at += 4) ic_self(at) = r.range(0, 3) ? ic_p(ic_part_at(r.range(0, 5))) : 0;
                ic_self(0x12c) = ic_p(ic_part_at(r.range(0, 5)));
                for (U at : {0x14cu, 0x10cu, 0x108u}) re_text_at(r, 0x1c000 + at * 0x10, "text"), ic_self(at) = ic_p(0x1c000 + at * 0x10);
                *(U *)0x12f4620 = r.range(0, 3) ? ic_p(ic_part_at(r.range(0, 5))) : 0, *(U *)0x10eeab0 = r.next();
                for (int k = 0; k < 6; k++) ic_part(k, 0x58) = (U)r.range(0, 1) * r.next();
            }, 'v'}, 't', {0x12f4620, 0x10eeab0}},
            {{0x552240, 0x12f5264, true, 0, {}, {IC_T(54c7a0, U), IC_T(54e110), IC_T(54e120), IC_T(54e130), IC_T(54e140), {0xbce000, (void *)&h6cv<0xbce000, U>}}, {IC_V(0, 0, U)}, rh_scene, 'v'}, 't', {0x12f52bc, 0x12f5284, 0x12f5294}},
            {{0xa31430, NONE, true, 1, {}, texts({{0xcd2520, (void *)rh_number}, {0x6be770, (void *)&rh_wrote<0x6be770, U, U>}}), {}, [](Rng &r) { rh_strengths(r), arena<U>(0x60)[0] = ic_p(0x1c800); }, 'w'}, 't', {0x12fba88, 0x1304cfc, 0x1304714, 0x12f9810}},
            {{0xb64800, 0x13ceedc, true, 3, {ic_kept(0xe4)}, {{0xb2e960, (void *)rh_angle}, {0xb2e940, (void *)rh_between}, {0xb2e900, (void *)rh_side}, {0xb6b0e0, (void *)&nc_same<0xb6b0e0, U, U, U>}, {0xbcdfc0, (void *)rc_room}, {0xb63e40, (void *)rh_referred}, {0xb63dc0, (void *)rh_assigned},
                {0x40f730, (void *)&re_struct_gone<0x40f730>}, {0xb615d0, (void *)rh_placed}, IC_T(b61580), {0xb61420, (void *)rh_runs}, IC_T(800860)}, {{0, 0, (void *)rh_ended}, IC_V(0, 0x1c, U)}, rh_flare, 'w'}, 't', {}},
            {{0xcda7f0, NONE, true, 0, {}, {}, {}, rh_line, 'b'}, '5', {}},
            {{0x4ef280, NONE, true, 1, {}, {{0x843c30, (void *)&rh_where<0x843c30>}, {0x4bbd40, (void *)&rh_where<0x4bbd40>}, {0xbed970, (void *)rh_turned}}, {}, [](Rng &r) {
                rc_noise(r, 0x1c000, 0x1c200), arena<U>(0x60)[0] = ic_p(0x1c000), *arena<uint8_t>(0x1c1a7) = (uint8_t)r.range(0, 1), ic_self(0x144) = (U)r.range(-1, 6), ic_self(0x5c4) = ic_p(0x1d000), ic_self(0x148) = ic_p(0x1d100);
                for (U at = 0x6f0; at < 0x734; at += 4) *arena<float>(IC_SELF + at) = ne_real(r.next());
            }, 'v'}, 't', {}},
            {{0x83a160, 0x13063bc, true, 1, {ic_kept(0x1f0)}, {IC_T(838b60), IC_T(838ac0), {0x85cc50, (void *)&rh_matrix<0x85cc50>}, {0x85db30, (void *)&rh_matrix<0x85db30>}}, {{0, 0x30, (void *)&ic_small<0x5000030, 5>}}, [](Rng &r) {
                rc_noise(r, 0x1c000, 0x1c100), arena<U>(0x60)[0] = ic_p(0x1c080), ic_self(0x16c) = r.range(0, 5) ? ic_p(0x1c000) : 0, *arena<uint16_t>(0x1c008) = (uint16_t)r.range(0, 9);
                *arena<uint8_t>(IC_SELF + 0x114) = (uint8_t)r.range(0, 1), *arena<float>(IC_SELF + 0x218) = ne_real(r.next());
                for (int k = 0; k < 6; k++) *((uint8_t *)&ic_part(k, 0x88) + 3) = (uint8_t)r.range(0, 1);
            }, 'w'}, 't', {}},
        };
        for (const NcCase &n : cases) {
            Test t1{n.c.at, [&n](Rng &r) { ic_set_up(r, n.c); }, [&n](void *fn) {
                const U *const a = arena<U>(0x60);
                const Result got = n.c.at == 0xcda7f0 ? Result{((U(__fastcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4])} : nc_call(n, fn);
                return n.c.gives == 'v' ? Result{} : n.c.gives == 'b' ? Result{got.i & 0xff} : got;
            }};
            t1.iterations = n.c.at == 0xcda7f0 || n.c.at == 0xc90990 || n.c.at == 0xb64800 ? 4000 : 1000;
            std::vector<U> globals = n.globals;
            globals.push_back(n.c.id);
            h6_with(t1, n.c.stubs, globals);
            quick(t1);
        }
    }
#endif
