// How a thing stands between two moments of a movement: turned from one way to the other the short way round, and put between two places.
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzy;

struct Point { float x, y, z; };
struct Matrix { float m[4][4]; };

// the game's own sines, 1024 to a whole turn
const float (&QUARTER)[256] = *(const float (*)[256])0x1400368;
void sines_made() {
    if (*(volatile int32_t *)0x1400768) return;
    *(volatile int32_t *)0x1400768 = 1;
    of(0xcdf020, (void *)QUARTER);
}
float sine(uint32_t turned) {
    const uint32_t part = turned & 0xff;
    const float up = QUARTER[turned & 0x100 ? 0xff - part : part];
    return turned & 0x200 ? -up : up;
}
const float FULL = 162.974655f;   // as many of them to one radian
struct Turned { Exact by; float whole_of_it; };   // what a turn's three numbers are to be taken times, and the fourth
Turned turned(const Point &it) {   // (the way is what it turns about, the length is how far)
    const Exact length = root(squared<12>(it.x, it.y, it.z));
    if (!(__builtin_fabsl(length) > 9.99999997e-07f)) return {0.5f, 1};
    const uint32_t half = (uint32_t)whole(length * 81.4873276f);
    return {sine(half) / length, sine(half + 0x100)};
}

// AS_IS: some sums are not rounded first, and are taken in another order
template <bool AS_IS> void between(const Point &first, const Point &second, float part, float (*to)[4]) {
    sines_made();
    const Turned from = turned(first), there = turned(second);
    const Point a = {kept(from.by * first.x), kept(from.by * first.y), kept(from.by * first.z)};
    const Exact raw_z = there.by * second.z;
    const Point b = {kept(there.by * second.x), kept(there.by * second.y), kept(raw_z)};
    const Exact x = (Exact)a.x * b.x, y = (Exact)a.y * b.y, w = (Exact)from.whole_of_it * there.whole_of_it;
    const Exact alike = AS_IS ? ((raw_z * a.z + y) + x) + w : ((x + w) + (Exact)b.z * a.z) + y;
    const bool is_other_way = alike < 0;
    const float cosine = is_other_way ? -kept(alike) : kept(alike);
    float of_first = kept(1.0f - (Exact)part);
    Exact of_second = part;
    if (cosine < 0.999899983f) {
        Exact it = cosine;
        __asm__ volatile("call *%1" : "+t"(it) : "r"((uintptr_t)0xddebc0) : "eax", "ecx", "edx", "memory", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
        const Exact angle = it;
        const float turn = kept(angle);
        const Exact by = 1.0f / (Exact)sine((uint32_t)whole(angle * FULL));
        of_first = kept(sine((uint32_t)whole((Exact)turn * of_first * FULL)) * by);
        of_second = sine((uint32_t)whole((Exact)turn * part * FULL)) * by;
    }
    if (is_other_way) of_second = -of_second;
    float to_x = kept((Exact)a.x * of_first + kept(of_second * b.x));
    Exact to_y = (Exact)a.y * of_first + kept(of_second * b.y);
    const float to_z = kept((Exact)kept((Exact)a.z * of_first) + kept(of_second * b.z));
    const Exact raw_w = (Exact)kept((Exact)from.whole_of_it * of_first) + of_second * there.whole_of_it;
    const float to_w = kept(raw_w);
    const Exact xx_ = (Exact)to_x * to_x, yy_ = to_y * to_y, zz_ = (Exact)to_z * to_z;
    const float by = kept(1.0f / root(AS_IS ? ((raw_w * to_w + zz_) + yy_) + xx_ : ((xx_ + (Exact)to_w * to_w) + zz_) + yy_));
    to_x = kept((Exact)to_x * by), to_y = to_y * by;
    const Exact z = (Exact)to_z * by;
    const float turn_w = kept((Exact)to_w * by);
    const float twice_x = kept((Exact)to_x + to_x), twice_y = kept(to_y + to_y), twice_z = kept(z + z);
    const float xx = kept((Exact)to_x * twice_x), xy = kept((Exact)to_x * twice_y), xz = kept((Exact)to_x * twice_z), yy = kept(to_y * twice_y), yz = kept(to_y * twice_z);
    const Exact zz = z * twice_z, wx = (Exact)turn_w * twice_x, wy = (Exact)turn_w * twice_y, wz = (Exact)turn_w * twice_z, rest = 1.0f - (Exact)xx;
    to[0][0] = kept(1.0f - (Exact)yy - zz), to[0][1] = kept(xy + wz), to[0][2] = kept(xz - wy), to[0][3] = 0;
    to[1][0] = kept(xy - wz), to[1][1] = kept(rest - zz), to[1][2] = kept(wx + yz), to[1][3] = 0;
    to[2][0] = kept(wy + xz), to[2][1] = kept(yz - wx), to[2][2] = kept((Exact)kept(rest) - yy), to[2][3] = 0;
}

// ---- 0xcd06d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl turn_between(Matrix *to, float part, Point first, Point second) {   // (its last row is left alone)
    g_repeats_zzy++;
    between<true>(first, second, part, to->m);
}

__attribute__((naked)) void turn_between_regs() {   // where to in esi
    __asm__("pushl 28(%%esp)\n\tpushl 28(%%esp)\n\tpushl 28(%%esp)\n\tpushl 28(%%esp)\n\tpushl 28(%%esp)\n\tpushl 28(%%esp)\n\tpushl 28(%%esp)\n\t"
            "pushl %%esi\n\tcall %P0\n\taddl $32, %%esp\n\tret $28" : : "i"(&turn_between));
}

// ---- 0xcd0cf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Moment { Point turn; uint32_t place; };   // the place in 11, 10 and 11 bits
struct Track {   // how one of a movement's moves
    Point least; uint32_t unknown;
    Point step; uint32_t unknown_two;
    uint32_t unknown_three;
    int32_t many;
    const float *when;
    uint32_t unknown_four;
    const Moment *moments;   // so many for each that moves
    uint32_t unknown_five[3];
};
static_assert(sizeof(Track) == 0x40 && __builtin_offsetof(Track, moments) == 0x30);
void __thiscall stood_between(const uint8_t *self, int32_t track, int32_t which, uint32_t when, uint32_t is_over_again, Matrix *to) {
    g_repeats_zzy++;
    float part;
    int32_t first, second;
    tell(0xcd0510, (void *)self, track, when, is_over_again, &part, &first, &second);
    const Track &its = (*(const Track *const *)(self + 0x24))[track];
    const Moment &from = its.moments[first + its.many * which], &there = its.moments[second + its.many * which];
    between<false>(from.turn, there.turn, part, to->m);
    const auto along = [part](uint32_t one, uint32_t other) { return ((Exact)(int32_t)other - (Exact)(int32_t)one) * part; };
    const uint32_t one = from.place, other = there.place;
    const float x = kept((Exact)kept(along(one >> 21, other >> 21)) + (int32_t)(one >> 21));
    const float y = kept(along(one >> 11 & 0x3ff, other >> 11 & 0x3ff) + (int32_t)(one >> 11 & 0x3ff));
    const Exact z = along(one & 0x7ff, other & 0x7ff) + (int32_t)(one & 0x7ff);
    to->m[3][0] = kept((Exact)x * its.step.x + its.least.x), to->m[3][1] = kept((Exact)y * its.step.y + its.least.y), to->m[3][2] = kept(z * its.step.z + its.least.z), to->m[3][3] = 1;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xcd06d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x4c, 0xa1, 0x68, 0x07, 0x40, 0x01};
REWRITE("RepeatsZZY::TurnBetween", 0xcd06d0, first_0xcd06d0, (&turn_between_regs), &g_repeats_zzy);
static const uint8_t first_0xcd0cf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZY::StoodBetween", 0xcd0cf0, first_0xcd0cf0, (&stood_between), &g_repeats_zzy);
