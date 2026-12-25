// Long functions of sums written out (forever/src/rewrite/repeats_zk.cpp), and stand-ins said by what they are given (au_*), for the files after too.
#if EQUIV_PART == 1
// ---- a stand-in by its arguments: each a kind that notes it (never an address on the stack: what is there, or that it is one) ----
static bool au_on_stack(U v) { U here; const U at = (U)(uintptr_t)&here; return v - (at - 0x1000) < 0x20000; }
template <U AT> static void au_note(U v) { dev_note(AT, au_on_stack(v) ? 0x57ac : v); }
struct AuW { template <U AT> static void in(U v) { au_note<AT>(v); } };                                       // a word
struct AuB { template <U AT> static void in(U v) { dev_note(AT, v & 0xff); } };                               // a byte, the rest left over
struct AuH { template <U AT> static void in(U v) { dev_note(AT, v & 0xffff); } };
struct AuX { template <U AT> static void in(U) {} };                                                          // left over altogether
template <U N> struct AuIn { template <U AT> static void in(U v) { for (U i = 0; i < N; i++) au_note<AT>(((U *)(uintptr_t)v)[i]); } };
template <U N> struct AuOut { template <U AT> static void in(U v) { au_note<AT>(v); for (U i = 0; i < N; i++) ((float *)(uintptr_t)v)[i] = rpx_float(); } };
template <U N> struct AuOutW { template <U AT> static void in(U v) { au_note<AT>(v); for (U i = 0; i < N; i++) ((U *)(uintptr_t)v)[i] = dev_next(); } };
template <U N> struct AuInOut { template <U AT> static void in(U v) { AuIn<N>::template in<AT>(v), AuOut<N>::template in<AT>(v); } };
struct AuStr { template <U AT> static void in(U v) { h9c_note(AT, v ? (const char *)(uintptr_t)v : "none"); } };
// what it gives back
struct AuAny { typedef U T; static U out(U) { return dev_next(); } };
struct AuYes { typedef U T; static U out(U) { return (dev_next() & ~0xffu) | (dev_next() % 4 != 0); } };      // (a byte: mostly true)
struct AuNo { typedef U T; static U out(U) { return (dev_next() & ~0xffu) | (dev_next() % 4 == 0); } };
struct AuFloat { typedef float T; static float out(U) { return rpx_float(); } };
struct AuFirst { typedef U T; static U out(U first) { return first; } };                                     // its first argument (ecx, or on the stack)
template <U THERE> struct AuAt { typedef U T; static U out(U) { return ic_p(THERE); } };
template <U THERE> struct AuMaybe { typedef U T; static U out(U) { return dev_next() % 8 ? ic_p(THERE) : 0; } };
template <U N> struct AuUpTo { typedef U T; static U out(U) { return dev_next() % N; } };
template <class A> using au_u = U;
template <U AT, class R, class S, class... A> static typename R::T __thiscall au_this(U self, au_u<A>... a) { S::template in<AT>(self), (A::template in<AT>(a), ...); return R::out(self); }
template <U AT, class R, class S, class E, class... A> static typename R::T __fastcall au_fast(U self, U edx, au_u<A>... a) { S::template in<AT>(self), E::template in<AT>(edx), (A::template in<AT>(a), ...); return R::out(self); }
template <U AT, class R, class... A> static typename R::T __cdecl au_c(au_u<A>... a) { dev_note(AT, 1), (A::template in<AT>(a), ...); U first = 0; (void)first; return R::out(0); }
#define AU(at, r, ...) {0x##at, (void *)&au_this<0x##at, r, __VA_ARGS__>}
#define AUF(at, r, ...) {0x##at, (void *)&au_fast<0x##at, r, __VA_ARGS__>}
#define AUC(at, r, ...) {0x##at, (void *)&au_c<0x##at, r, ##__VA_ARGS__>}
#define AUV(slot, at, r, ...) {slot, (void *)&au_this<0x##at, r, __VA_ARGS__>}
static void au_floats(Rng &r, U from, U to, float most) { for (U at = from; at < to; at += 4) *arena<float>(at) = r.real(-most, most); }
// a start for each: everything random, the tables of what has a class at RSR_TABLES
static void au_fresh(Rng &r, U to = 0x10800) {
    h6_fresh(r), rc_noise(r, 0x10000, to), rc_noise(r, 0x13f00, 0x14000), *arena<U>(0x2c) = 0x14000;
    rpq_table(RSR_TABLES + 0x100, RSR_TABLES, {{4, (void *)rsr_class}});
}
struct AuTest { U at; std::function<void(Rng &)> setup; std::function<U(void *fn)> call; RprStubs stubs; std::vector<U> globals; int many; };
#define AU_SELF arena<void>(IC_SELF)
enum : U { AU_A = 0x10000, AU_B = 0x10200, AU_C = 0x10400, AU_D = 0x10600, AU_T = 0x13000 };

// ---- squares of the quadtree ----
static void aua_tree(Rng &r) {
    au_fresh(r);
    U *const self = arena<U>(IC_SELF), *const levels = arena<U>(AU_A);
    const U count = (U)r.range(1, 4);
    self[0x390 / 4] = ic_p(AU_A), self[0x394 / 4] = count;
    U at = 0x10800;
    for (U i = 0; i < 4; i++) {
        const U wide = 8u >> i;
        levels[i] = ic_p(AU_B + i * 0x10);
        U *const level = arena<U>(AU_B + i * 0x10);
        level[0] = wide, level[2] = ic_p(at);
        for (U k = 0; k < wide * wide; k++, at += 0x40) {
            U *const square = arena<U>(at);
            for (U n = 0; n < 4; n++) square[n] = r.range(0, 2) ? ic_p(AU_C + (U)r.range(0, 3) * 0x50) : 0;
            au_floats(r, at + 0x10, at + 0x30, 100), square[12] = (U)r.range(-1, 4);
        }
    }
    au_floats(r, AU_C, AU_C + 0x200, 90);
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, (int)count - 1), a[1] = (U)r.range(0, (7 >> a[0])), a[2] = (U)r.range(0, (7 >> a[0])), a[3] = r.next();
}
// ---- the camera's own matrices ----
static void aua_camera(Rng &r) { for (U i = 0; i < 20; i++) *(float *)(uintptr_t)(0x1400280 + i * 4) = r.real(-3, 3); }
static std::vector<U> aua_camera_globals() { std::vector<U> all = {0x13d0db8, 0x1103c58, 0x14002fc, 0x1400304}; for (U i = 0; i < 20; i++) if (i < 12 || i > 15) all.push_back(0x1400280 + i * 4); return all; }
static void aua_sheet(Rng &r) {
    au_fresh(r), au_floats(r, AU_B, AU_B + 0x100, 5);
    rpq_table(AU_A, AU_T, {AUV(0xb4, 7000a00, AuAt<AU_B>, AuW, AuW), AUV(0xb8, 7000a01, AuAny, AuW, AuW, AuW), AUV(0xb0, 7000a02, AuAny, AuW, AuW, AuW)});
    rpv_global(0x13d0db8) = ic_p(AU_A), rpv_global(0x1103c58) = ic_p(AU_A + 0x80), aua_camera(r);
    *arena<U>(AU_C + 0x54) = ic_p(AU_C + 0x100);
    rpq_table(AU_C + 0x100, AU_T + 0x100, {AUV(0x28, 7000a03, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)});
    for (U at : {(U)(AU_C + 0x100), (U)IC_SELF}) au_floats(r, at + 0xc, at + 0x1c, 9);
    *arena<U>(IC_SELF + 4) = (U)r.range(1, 0xffff);
}
static U *__thiscall aua_paint(U *to, const U *more, const U *colour, U, U, U, U, U, U, U, U, U, U, U, U, U, U) { dev_note(0x447610, *more), dev_note(0x447610, *colour); return arena<U>(AU_D + 0x40); }
static void __thiscall aua_given(U it, U place, const U *matrix) { h6_note<0x4377e0>(it, place & 0xffff), rpx_words<0x4377e0, 16>(matrix); }
// ---- does it fit on its square? ----
static void aua_grid(Rng &r) {
    au_fresh(r, 0x11000);
    U *const self = arena<U>(IC_SELF);
    const U wide = (U)r.range(1, 5), high = (U)r.range(1, 5);
    *arena<uint8_t>(IC_SELF + 0x18) = (uint8_t)wide, *arena<uint8_t>(IC_SELF + 0x19) = (uint8_t)high;
    self[7] = ic_p(0x10800), self[9] = ic_p(AU_A), self[10] = r.range(0, 9) ? self[13] + 4 : self[13], self[15] = (U)r.range(0, 3), self[16] = (U)r.range(0, 6);
    for (U i = 0; i < 8; i++) *arena<U>(AU_A + i * 4) = r.range(0, 2) ? ic_p(AU_B) : 0;
    if (r.range(0, 5) == 0) *arena<U>(AU_B + 0x38) = 0;
    for (U i = 0; i < 8; i++) *arena<float>(AU_C + i * 0x40 + 0x30) = (float)r.range(0, 60) / 10;
    for (U i = 0; i < wide * high; i++) for (U k : {4u, 0x1cu}) *arena<U>(0x10800 + i * 0x30 + k) = r.range(0, 3) == 0 ? ic_p(AU_C + (U)r.range(0, 7) * 0x40) : 0;
    U *const a = arena<U>(0x60);
    a[0] = (U)r.range(0, (int)wide - 1), a[1] = (U)r.range(0, (int)high - 1), a[2] = r.range(0, 3) ? ic_p(0x80) : 0, a[3] = ic_p(0xa0);
    for (U i = 0; i < 4; i++) *arena<float>(0x80 + i * 4) = (float)r.range(-10, 70) / 10 - 0.01f * (float)r.range(0, 1), *arena<float>(0xa0 + i * 4) = (float)r.range(0, 90) / 10;
}
// ---- what hangs from a cable ----
#define AUA_HANGING {0x12f5608, 0x130b5c8, 0x10ee30c}
static void aua_hanging(Rng &r) {
    au_fresh(r);
    rpv_global(0x12f5608) = 0, rpv_global(0x130b5c8) = 1, *(float *)0x10ee30c = r.real(0.5f, 9);
    rsr_ref(r, IC_SELF + 0x104, r.range(0, 9) ? ic_p(AU_A) : 0, 0, AU_D), rsr_ref(r, AU_A + 0x98, ic_p(AU_B), 1, AU_D + 0x40);
    au_floats(r, AU_B + 0xf0, AU_B + 0x130, 4);
    *arena<U>(IC_SELF + 0x134) = r.range(0, 9) ? ic_p(AU_C) : 0, *arena<float>(AU_C + 0xc) = r.real(0, 90), *arena<float>(IC_SELF + 0x138) = r.real(0, 90), *arena<uint8_t>(IC_SELF + 0x13c) = (uint8_t)r.range(0, 1);
}
#else
    const auto au_tests = [&](const std::vector<AuTest> &all) {
        for (const AuTest &one : all) {
            Test t{one.at, one.setup, [globals = one.globals, call = one.call](void *fn) { return rpw_with_globals(globals, [&] { return Result{call(fn)}; }); }};
            t.iterations = one.many;
            h6_with(t, one.stubs, one.globals);
            quick(t);
        }
    };
    au_tests({
        {0x5c0200, [](Rng &r) {
             au_fresh(r), rpv_global(0x130b5c8) = 0;
             rsr_ref(r, IC_SELF + 0x98, r.range(0, 5) ? ic_p(AU_A) : 0, 0, AU_D), au_floats(r, IC_SELF + 0x270, IC_SELF + 0x2b0, 9);
             *arena<U>(IC_SELF + 0x26c) = (U)r.range(-1, 9), *arena<U>(AU_A + 0x84) = ic_p(AU_B), *arena<U>(0x60) = (r.next() & ~0xffu) | (r.range(0, 3) == 0);
             rpq_table(AU_B + 8, AU_T, {AUV(8, 7000a04, AuAny, AuW, AuOut<16>, AuW)});
         }, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x100), *arena<U>(0x60)), 0u; }, {}, {0x130b5c8}, 3000},
        {0x7bf550, [](Rng &r) {
             au_fresh(r), au_floats(r, AU_A, AU_A + 0x80, 9), au_floats(r, AU_B, AU_B + 0x100, 9), au_floats(r, 0x80, 0x100, 9);
             for (U set : {0x1cu, 0x38u}) {
                 *arena<uint8_t>(IC_SELF + set + 0x10) = (uint8_t)r.range(0, 3), *arena<U>(IC_SELF + set + 0x14) = ic_p(AU_C), *arena<U>(IC_SELF + set + 0x18) = r.range(0, 1) ? ic_p(AU_A) : 0;
             }
             *arena<uint8_t>(IC_SELF + 0xf) = (uint8_t)r.range(0, 3);
             for (U i = 0; i < 8; i++) *arena<U>(AU_C + i * 4) = r.range(0, 3) ? ic_p(AU_D + i * 4) : 0;
             *arena<U>(AU_A + 0x84) = ic_p(AU_D + 0x80), *arena<U>(AU_D + 0x80) = (U)r.range(0, 3), *arena<U>(0x78) = ic_p(AU_B);
             U *const a = arena<U>(0x40);
             a[0] = (U)r.range(1, 4), a[1] = r.next(), a[2] = r.next(), a[3] = (r.next() & ~0xffu) | (U)r.range(0, 1);
         }, [](void *fn) { const U *a = arena<U>(0x40); return ((U(__thiscall *)(void *, void *, U, U, U, void *, void *, U))fn)(AU_SELF, arena<void>(0xc0), a[0], a[1], a[2], arena<void>(0x60), arena<void>(0x80), a[3]) & 0xff; },
         {AU(bbe5c0, AuNo, AuW, AuW, AuW, AuB, AuW)}, {}, 4000},
        {0x88f4f0, aua_tree, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1] >> 1, a[2] >> 1), 0u; }, {}, {}, 3000},
        {0x891100, aua_tree, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; }, {AU(88f4f0, AuAny, AuW, AuW, AuW, AuW)}, {}, 3000},
        {0x8bdf80, aua_sheet, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)); },
         {AU(c1fc30, AuAny, AuInOut<16>), AUF(4668d0, AuAny, AuOut<16>, AuW, AuIn<2>)}, aua_camera_globals(), 3000},
        {0x447740, aua_sheet, [](void *fn) { return ((U(__thiscall *)(void *))fn)(AU_SELF); },
         {AUC(40a090, AuAt<AU_C>), AU(800860, AuAny, AuW), {0xcd75c0, (void *)rus_made}, AUF(4668d0, AuAny, AuOut<16>, AuW, AuIn<2>), {0x4377e0, (void *)aua_given}, {0x447610, (void *)aua_paint}}, aua_camera_globals(), 3000},
        {0x9183b0, [](Rng &r) { au_fresh(r), au_floats(r, IC_SELF, IC_SELF + 0x50, 9); }, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
         {AUC(481560, AuAt<AU_A>), AU(481620, AuAny, AuW, AuIn<3>, AuIn<3>, AuW, AuW)}, {}, 3000},
        {0x9177b0, [](Rng &r) {
             au_fresh(r), au_floats(r, IC_SELF, IC_SELF + 0x50, 1), au_floats(r, 0x100, 0x10c, 1);
             const U side = (U)r.range(0, 2);   // (a real box, its axes along the world's or turned a little about one; the point near a side)
             for (U a = 0; a < 3; a++) for (U c = 0; c < 3; c++) arena<float>(IC_SELF + 0x20 + a * 0x10)[c] = a == c ? 1 : r.range(0, 1) ? r.real(-0.2f, 0.2f) : 0;
             for (U a = 0; a < 3; a++) arena<float>(IC_SELF + 0x10)[a] = r.real(0.5f, 2);
             if (r.range(0, 1)) arena<float>(0x100)[side] = arena<float>(IC_SELF)[side] + (r.range(0, 1) ? 1 : -1) * (arena<float>(IC_SELF + 0x10)[side] + r.real(-0.0004f, 0.0004f));
         }, [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)) & 0xff; }, {}, {}, 3000},
        {0x945ae0, aua_grid, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; }, {AU(90c240, AuNo, AuW)}, {}, 3000},
        {0x4e7590, aua_hanging, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
         {AU(4d1840, AuMaybe<AU_B + 0x180>, AuW), AU(7caea0, AuAny, AuW), AU(783be0, AuAt<0x100>, AuW), AU(bcc740, AuYes, AuW, AuW, AuOut<3>, AuOut<3>, AuW, AuW), AU(bed6e0, AuAny, AuOut<12>, AuIn<3>, AuIn<3>), AU(bee460, AuAny, AuOut<12>, AuIn<3>)}, AUA_HANGING, 3000},
    });
#endif
