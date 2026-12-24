// Long functions that say the same thing again and again, the thirtieth lot (forever/src/rewrite/repeats_zd.cpp), on what the files before have.
#if EQUIV_PART == 1
// ---- a car's sounds ----
enum : U { RUH_SETTINGS = 0x10000 };
static void ruh_car(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, 0x10100);
    const auto sound = [&] { return r.range(0, 3) ? r.range(0, 1) ? r.next() & 0x7fffffff : ~0u : 0; };
    *arena<U>(0x60) = (U)r.range(0, 17), rpv_global(0x10ee438) = r.range(0, 3) ? ~0u : (U)r.range(0, 3);
    for (U at = 0x4c; at <= 0x7c; at += 4) *arena<U>(RUH_SETTINGS + at) = sound();
    for (U at : {0x390u, 0x394u, 0x398u}) *arena<U>(IC_SELF + at) = sound();
    if (!r.range(0, 5)) *arena<U>(IC_SELF + 0x398) = *arena<U>(RUH_SETTINGS + 0x58);
    for (U at : {0x7c4u, 0x7c8u, 0x7d0u, 0x7d4u, 0x7d8u}) *arena<U>(IC_SELF + at) = r.range(0, 1) ? r.next() | 1 : 0;
    *arena<U>(IC_SELF + 0x384) = (U)r.range(0, 3), *arena<U>(IC_SELF + 0x414) = ic_p(RUH_SETTINGS), *arena<U>(IC_SELF + 0x42c) = r.range(0, 7) ? r.next() | 1 : 0;
}
// ---- texts that are complained with, and a way out of what the game does not go on from ----
static void *rud_out[5];
static void __fastcall rud_told(U **message, U **title) {
    rtb_note_wide(0x468450, *message), rtb_note_wide(0x468450, *title);
    const uint16_t first = ((const uint16_t *)(uintptr_t)(*title)[3])[0];
    if (first == 'U' || first == 'B') __builtin_longjmp(rud_out, 1);
}
static U rud_chain() { U chain; __asm__("movl %%fs:0, %0" : "=r"(chain)); return chain; }
static void rud_chained(U chain) { __asm__("movl %0, %%fs:0" : : "r"(chain)); }
template <class F> static void rud_until_told(F f) {
    static U chain;
    chain = rud_chain();
    if (!__builtin_setjmp(rud_out)) f();
    rud_chained(chain);
}
// ---- a train of its cars ----
enum : U { RUD_RIDE = 0x10000, RUD_SETTINGS = 0x10800, RUD_KINDS = 0x10900, RUD_SIZES = 0x11200, RUD_ROW = 0x11300, RUD_NAMES = 0x11700, RUD_TRACK = 0x11780, RUD_CARS = 0x11800, RUD_MEMORY = 0x13900 };
static U rud_kind_at(U i) { return RUD_KINDS + i * 0x140; }
static U __thiscall rud_kind(U settings, U i) { h6_note<0xbcd1f0>(settings, i); return *arena<U>(RUD_ROW + i * 4); }
static U *__thiscall rud_letters(U **to, U *const *from) { re_note_bytes(0xbcfef0, *from), *to = re_text(re_one_of(RE_WORDS), true); return (U *)to; }
static U *__fastcall rud_empty(U which) { dev_note(0xbd0520, which & 0xff); return re_text("", true); }
static void __thiscall rud_named(U self, U *const *text) { h6_note<0xbd1430>(self), re_note_bytes(0xbd1430, *text); }
static U __fastcall rud_shapes(U svd) { dev_note(0xce21f0, svd); return dev_next() % 3 - 1; }
static U *__thiscall rud_car(U *car, U a, U b, U c) {
    h6_note<0x51bf70>((U)(uintptr_t)car, a, b, c);
    if (h6_v((U)(uintptr_t)car) == (U)(uintptr_t)car) ((float *)car)[0x64] = rpx_float(), ((float *)car)[0x65] = rpx_float(), car[0xe7] = dev_next();
    return car;
}
static void __thiscall rud_set(U car, U kind, U which, U train, U count, U at) { h6_note<0x519b30>(car, kind, which, train, count, at); if (kind) *(U *)(uintptr_t)(kind + 0xd4) = ic_p(RUD_SIZES + which * 0x20); }
static void __thiscall rud_row(U *cars, U count) { h6_note<0x56bee0>((U)(uintptr_t)cars, count), *cars = ic_p(RUD_CARS), cars[1] = count; }
static void __thiscall rud_put(U *slot, const U *from) {   // (its part to be looked for again, or known)
    ne_put<0x5068d0>(slot, from), slot[5] = from[5];
    if (!from[5] || dev_next() % 2) return;
    U *const b = (U *)rsw_take(0x40);
    const U object = (U)(uintptr_t)(b + 4);
    b[3] = object, b[4] = ic_p(RSR_TABLES), b[10] = (U)(uintptr_t)(b + 12), b[11] = 1, b[12] = (U)(uintptr_t)(b + 11), b[15] = from[5] - object;
    slot[1] = (U)(uintptr_t)b, slot[5] = dev_next(), *(uint8_t *)(slot + 6) = 0;
}
static void *__cdecl rud_memory(U size) { dev_note(0xbcdfc0, size); return rsw_take(size == 0x980 ? 0x3a0 : size); }   // (a car's is not used to its end)
#define RUD_GLOBALS {0x12f50d4}
// the train's settings are found by its name: until then the train has none, or others
static U __thiscall rud_found(U *kept, U name) { h6_note<0xbd14e0>((U)(uintptr_t)kept, name), kept[2] = ic_p(RUD_SETTINGS); return dev_next(); }
static void rud_train(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RSR_TABLES + 0x200), *arena<U>(0x2c) = RUD_MEMORY;
    rpv_global(0x12f50d4) = 0;
    U *const args = arena<U>(0x60);
    args[0] = r.next(), args[1] = ic_p(RUD_RIDE), args[2] = r.next(), args[3] = (U)r.range(0, 3), args[4] = r.next(), args[5] = (U)(r.next() & ~0xffu) | (U)r.range(0, 1), args[6] = (U)(r.next() & ~0xffu) | (r.range(0, 2) == 0);
    U *const self = arena<U>(IC_SELF);
    re_text_at(r, RUD_NAMES, "Old"), re_text_at(r, RUD_NAMES + 0x40, "None");
    for (U i = 0; i < 2; i++) arena<U>(RUD_NAMES + i * 0x40)[2] = 0x10, self[0x34 + i] = ic_p(RUD_NAMES + i * 0x40);
    U *const letters = arena<U>(RUD_TRACK + 0x40);
    char *const words = arena<char>(RUD_TRACK + 0x50);
    for (U i = 0; i < 0x20; i++) words[i] = i < 6 ? (char)('a' + i) : r.range(0, 1) ? 'x' : 0;
    letters[0] = 1, letters[1] = 6, letters[2] = (U)r.range(6, 7), letters[3] = ic_p(RUD_TRACK + 0x50), self[0xab] = ic_p(RUD_TRACK + 0x40);
    words[0x1f] = 0;
    self[0xa7] = ic_p(RUD_SETTINGS + 0x80), *arena<U>(RUD_RIDE + 0x6f4) = r.next(), ((float *)self)[0x1a] = rsr_near(r, 50);
    for (U i = 0; i < 6; i++) {
        const U kind = rud_kind_at(i);
        *arena<U>(RUD_ROW + i * 4) = r.range(0, 3) ? ic_p(kind) : 0;
        char *const name = arena<char>(kind + 0x40);
        name[0] = (char)('A' + i), name[1] = 'c', name[2] = 0;
        *arena<U>(kind) = r.range(0, 4) ? ic_p(kind + 0x40) : 0, *arena<uint8_t>(kind + 9) = (uint8_t)r.range(0, 4), *arena<U>(kind + 0x13c) = (U)r.range(0, 1);
        *arena<U>(kind + 0xc) = r.range(0, 3) ? r.next() | 1 : 0, *arena<U>(kind + 0x128) = r.range(0, 3) ? r.next() | 1 : 0, *arena<U>(kind + 0xd4) = args[6] & 0xff && r.range(0, 1) ? 0 : ic_p(RUD_SIZES + i * 0x20);
        for (U k = 0; k < 7; k++) arena<float>(RUD_SIZES + i * 0x20)[k] = k > 4 && !r.range(0, 5) ? (r.range(0, 1) ? -999.0f : -1000.0f) : rsr_near(r, 9);
    }
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
}
// ---- a piece of scenery to be drawn ----
enum : U {
    RUS_SELF = 0x10000, RUS_SHAPE = 0x10400, RUS_LEVELS = 0x10440, RUS_PLAIN = 0x10640, RUS_BONES = 0x10800, RUS_PARTS = 0x10a00, RUS_SKINS = 0x10f00, RUS_PICTURES = 0x11000, RUS_LISTS = 0x11100, RUS_ROWS = 0x11300, RUS_ANIMATED = 0x11500,
    RUS_OBJECT = 0x11800, RUS_KIND = 0x11840, RUS_PLACE = 0x118c0, RUS_SIGNS = 0x11900, RUS_TINT = 0x11980, RUS_MATRIX = 0x119a0, RUS_DRAWN = 0x11a00, RUS_MEMORY = 0x12400
};
#define RUS_GLOBALS {0x130bbf8, 0x1106e38, 0x1103be0, 0x12f46a4, 0x1310e60, 0x10ffa14}
static void __thiscall rus_begins(U self, U *piece) { h6_note<0x88dea0>(self, (U)(uintptr_t)piece), *piece |= dev_next() & 8, piece[0x4c] = ic_p(RUS_PLACE); }
static void *__thiscall rus_room(U pool, U *at) { h6_note<0x891680>(pool), *at = dev_next(); return rsw_take(0x30); }
static U __thiscall rus_same(U name, U *const *text) { h6_note<0xbcf040>(name), re_note_bytes(0xbcf040, *text); return dev_next() % 3 ? dev_next() | 1 : 0; }
static U *__thiscall rus_painted(U self, U skin, U picture, const U *tint, U shine) { h6_note<0x89c780>(self, skin, picture, shine), rpx_words<0x89c780, 3>(tint); U *const to = (U *)rsw_take(4); *to = dev_next(); return to; }
static U rus_thing() { return ic_p(RUS_DRAWN + dev_next() % 0x20 * 0x40); }
static U __thiscall rus_special(U scene, U turn, U where, U picture, U mesh, U depth, U last) { h6_note<0x8563b0>(scene, turn, where, picture, mesh, depth, last); return rus_thing(); }
static U __thiscall rus_common(U scene, U turn, U where, U picture, U mesh, U depth, U none, U lit) { h6_note<0x856350>(scene, turn, where, picture, mesh, depth, none, lit & 0xff); return rus_thing(); }
static U __thiscall rus_sign(U signs, U of) { h6_note<0x45e4f0>(signs, of); return dev_next() % 4 - 1; }
static void __fastcall rus_nothing(U *to) { dev_note(0x42d200, 1), *to = 0; }
static void __thiscall rus_screen(U all, U *to, U a, U b) { h6_note<0x42dea0>(all, *to, a, b), *to = dev_next(); }
static void __thiscall rus_box(U *to, const U *from) { h6_note<0xbe7450>((U)(uintptr_t)to), rpx_words<0xbe7450, 4>(from); for (U i = 0; i < 4; i++) to[i] = from[i]; }
static void rus_scenery(Rng &r) {
    h6_fresh(r), rc_noise(r, 0x10000, RUS_MEMORY + 0x1000), *arena<U>(0x2c) = RUS_MEMORY;
    for (U g : RUS_GLOBALS) rpv_global(g) = r.next();
    rpv_global(0x1310e60) = ic_p(RUS_SKINS), rpv_global(0x1106e38) = ic_p(RUS_SIGNS);
    *arena<U>(RUS_SIGNS + 0x14) = ic_p(RUS_SIGNS + 0x40), *arena<U>(RUS_SIGNS + 0x18) = 2;
    U *const shape = arena<U>(RUS_SHAPE);
    shape[5] = (U)r.range(0, 4), shape[6] = ic_p(RUS_SHAPE + 0x20);
    const auto list = [&](U at) { for (U i = 0; i < 4; i++) *arena<U>(at + i * 4) = ic_p(RUS_PARTS + (U)r.range(0, 15) * 0x40); return ic_p(at); };
    for (U i = 0; i < 16; i++) {
        U *const part = arena<U>(RUS_PARTS + i * 0x40);
        part[1] = r.range(0, 3) ? ic_p(RUS_SKINS + (U)r.range(0, 3) * 0x20) : 0, part[2] = ic_p(RUS_PICTURES + (U)r.range(0, 7) * 0x10), part[3] = (U)r.range(0, 3);
        part[4] = r.next() & ~0x900cu;
        if (r.range(0, 1)) part[4] |= 1u << (r.range(0, 1) ? 2 : r.range(0, 1) ? 12 : 15);
        if (r.range(0, 1)) part[4] |= 8;
        if (!r.range(0, 7)) part[4] |= r.next() & 0x9004;
    }
    for (U i = 0; i < 4; i++) {
        const U level = RUS_LEVELS + i * 0x80, plain = RUS_PLAIN + i * 0x40, bones = RUS_BONES + i * 0x60;
        shape[8 + i] = ic_p(level);
        U *const l = arena<U>(level), *const p = arena<U>(plain), *const b = arena<U>(bones);
        const int kind = r.range(0, 8);
        l[0] = kind < 4 ? 0 : kind < 7 ? 3 : kind == 7 ? 4 : (U)r.range(1, 5), l[1] = ic_p(level + 0x60), l[2] = ic_p(plain), l[5] = ic_p(bones), l[6] = r.range(0, 5) ? ic_p(RUS_SKINS + (U)r.range(0, 3) * 0x20) : 0;
        for (U k = 8; k < 10; k++) ((float *)l)[k] = rsr_near(r, 30);
        *arena<U>(level + 0x60) = 0x00626142 + i;
        p[9] = (U)r.range(0, 4), p[10] = list(RUS_LISTS + i * 0x40), b[14] = (U)r.range(-1, 3), b[15] = list(RUS_LISTS + i * 0x40 + 0x10), b[17] = (U)r.range(-1, 3), b[18] = list(RUS_LISTS + i * 0x40 + 0x20);
    }
    *arena<U>(0x1f80 + 8) = ic_p(RUS_ROWS);
    for (U i = 0; i < 4; i++) {
        *arena<U>(RUS_ROWS + i * 0x70 + 0x60) = ic_p(RUS_ANIMATED + i * 0x40);
        for (U k = 0; k < 4; k++) if (r.range(0, 1)) *arena<U>(RUS_ANIMATED + i * 0x40 + k * 0x10 + 8) = ~0u;
    }
    *arena<U>(RUS_OBJECT + 0xc) = ic_p(RUS_KIND), *arena<U>(RUS_KIND) = r.range(0, 2) ? r.next() & 0x7fffffff : r.next() & (r.range(0, 1) ? 0xffffff : ~0u), *arena<U>(RUS_KIND + 0x34) = (U)r.range(0, 1);
    *arena<float>(RUS_PLACE + 0x30) = rsr_near(r, 40);
    for (U i = 0; i < 16; i++) *arena<float>(RUS_MATRIX + i * 4) = rsr_near(r, 40);
    arena<U>(IC_SELF)[2] = ic_p(RUS_OBJECT);
    U *const args = arena<U>(0x60);
    for (U i = 0; i < 19; i++) args[i] = r.next();
    args[0] = ic_p(IC_SELF), args[2] = ic_p(RUS_SHAPE), args[3] = r.range(0, 3) ? (U)r.range(0, 0x12) : 0x13, args[4] = ic_p(RUS_MATRIX), args[5] = ic_p(RUS_TINT);
    for (U i = 0; i < 4; i++) args[10 + i] = (U)r.range(0, 3);
    args[17] = (args[17] & ~0xffu) | (U)r.range(0, 1), args[18] = (args[18] & ~0xffu) | (r.range(0, 2) == 0);
}
#else
    {
        const auto with_texts = [](RprStubs stubs) {
            for (const auto &s : RE_TEXTS) if (s.stand_in != (void *)re_alloc) stubs.push_back({s.at, s.stand_in});
            stubs.push_back({0xbcdfc0, (void *)rsw_memory}), stubs.push_back({0xbcdfd0, (void *)rsw_memory}), stubs.push_back({0x468450, (void *)rud_told}), stubs.push_back({0xddcdb5, (void *)rpm_print});
            return stubs;
        };
        const RprStubs heard = {IC_T(5242e0), IC_T(869890, U, U), IC_T(860530, U), IC_T(865610, U), IC_T(869950, U, U), IC_T(51bad0), IC_T(51de90, U), IC_T(50e980, U)};
        Test t{0x525a50, ruh_car, [](void *fn) { return rpw_with_globals({0x10ee438}, [&] { return ((void(__thiscall *)(void *, U))fn)(arena<void>(IC_SELF), *arena<U>(0x60)), Result{}; }); }};
        t.iterations = 60000;
        h6_with(t, heard, {0x10ee438});
        quick(t);

        const RprStubs train = with_texts({{0xbd14e0, (void *)rud_found}, {0xbcfef0, (void *)rud_letters}, {0xbd0520, (void *)rud_empty}, {0xbd1430, (void *)rud_named}, {0x805700, (void *)nt_handle}, {0x40f730, (void *)nt_plain_gone}, IC_T(8055c0, U), {0x4b52d0, (void *)&ne_put<0x4b52d0>},
            {0x560f00, (void *)&ne_put<0x560f00>}, {0x5068d0, (void *)rud_put}, {0x564420, (void *)&nc_maybe<0x564420>}, {0x5d4f10, (void *)&nc_maybe<0x5d4f10>}, {0x5be0c0, (void *)&ic_small<0x5be0c0, 4>}, {0xbcd1f0, (void *)rud_kind}, {0xce21f0, (void *)rud_shapes},
            {0xcd23d0, (void *)&re_number<0xcd23d0>}, {0x5601f0, (void *)&ic_small<0x5601f0, 2>}, {0x56bee0, (void *)rud_row}, {0x51bf70, (void *)rud_car}, {0x519b30, (void *)rud_set}, IC_T(5230f0), IC_T(bd02b0, U), {0x800860, (void *)rsw_ready}, IC_T(57a0d0, U), IC_T(bb4280),
            {0xbb3e70, (void *)&rtg_its<0xbb3e70, RUD_TRACK>}});
        Test t1{0x56dc80, [](Rng &r) { rud_train(r), nt_handles(); }, [](void *fn) {
            return rpw_with_globals(RUD_GLOBALS, [&] {
                static U *a;
                static void *f;
                a = arena<U>(0x60), f = fn;
                rud_until_told([] { ((void(__thiscall *)(void *, U, U, U, U, U, U, U))f)(arena<void>(IC_SELF), a[0], a[1], a[2], a[3], a[4], a[5], a[6]); });
                return Result{};
            });
        }};
        t1.iterations = 20000;
        RprStubs trains = train;
        for (auto &s : trains) if (s.first == 0xbcdfc0) s.second = (void *)rud_memory;
        h6_with(t1, trains, RUD_GLOBALS);
        quick(t1);

        const RprStubs scenery = with_texts({{0x88dea0, (void *)rus_begins}, {0x891680, (void *)rus_room}, {0xbcf040, (void *)rus_same}, {0x89c780, (void *)rus_painted}, {0x8563b0, (void *)rus_special}, {0x856350, (void *)rus_common}, {0x45e4f0, (void *)rus_sign}, IC_T(465860),
            {0x42d200, (void *)rus_nothing}, {0x42dea0, (void *)rus_screen}, IC_T(4983b0, U, U), IC_T(cc1c60), IC_T(853ad0), IC_T(856440), IC_T(87b250, U, U), IC_T(854a20, U, U, U), IC_T(856300, U, U, U), IC_T(853ab0), {0xbe7450, (void *)rus_box}, IC_T(813e00, U),
            {0x436030, (void *)&ic_single<0x436030>}, {0xcec500, (void *)&ic_single<0xcec500>}, {0xce7cc0, (void *)&ic_single<0xce7cc0>}, IC_T(cec560, U, U, U), IC_T(cec090, U, U, U, U), {0x40c3a0, (void *)&ic_small<0x40c3a0, 4, U>}});
        Test t2{0x89d190, rus_scenery, [](void *fn) {
            return rpw_with_globals(RUS_GLOBALS, [&] {
                static U *a;
                static void *f;
                a = arena<U>(0x60), f = fn;
                rud_until_told([] { ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U))f)(arena<void>(RUS_SELF), a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13], a[14], a[15], a[16], a[17], a[18]); });
                return Result{};
            });
        }};
        t2.iterations = 30000;
        h6_with(t2, scenery, RUS_GLOBALS);
        quick(t2);
    }
#endif
