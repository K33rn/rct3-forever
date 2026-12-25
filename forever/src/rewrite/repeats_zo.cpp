// Near twins once more: small pictures of water the game makes for itself, 64 by 64 dots each: the way the water leans is worked out
// four times as fine, averaged, and lit or kept as it is.
#include "exact_math.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zo;

// ---- pictures of ripples --------------------------------------------------------------------------------------------------------------------
constexpr int FINE = 128, DOTS = 64;
constexpr float EACH = 1.0f / 127, SHOWN_LEAN = 0.4f, A_FIFTH = 0.2f, FOUR_FIFTHS = 0.8f;

struct Lean {   // which way the water faces: y is up
    float x, y, z;
    void put(Exact to_x, Exact to_y, Exact to_z) { x = kept(to_x), y = kept(to_y), z = kept(to_z); }
};
struct LongLean { Exact x, y, z; };

// `v` made one long; what has no length gets 1 for its last number
template <int ORDER> inline LongLean one_long(const LongLean &v) {
    const Exact length = root(squared<ORDER>(v.x, v.y, v.z));
    if (length == 0) return {v.x, v.y, 1.0f};
    const Exact by = 1.0f / length;
    return {v.x * by, v.y * by, v.z * by};
}

struct Fine {   // the fine squares, and the dots each made of four of them
    Lean fine[FINE][FINE], lean[DOTS][DOTS];
    float fine_height[FINE][FINE], height[DOTS][DOTS];

    // `f` for every fine square but the outermost: where it is from the middle (-1 to 1), and how far away
    template <bool IS_ROUNDED, class F> void each_fine(F f) {
        for (int row = 1; row < FINE - 1; row++) {
            Exact down = row * (Exact)EACH;
            down = down + down - 1.0f;
            if (IS_ROUNDED) down = kept(down);
            for (int column = 1; column < FINE - 1; column++) {
                Exact across = column * (Exact)EACH;
                across = across + across - 1.0f;
                const Exact square = down * down + across * across, away = root(square);
                Lean outward = {kept(across), 0, 1};
                if (away != 0) {
                    const Exact by = 1.0f / away;
                    outward.put(by * across, 0.0f * by, by * down);
                }
                f(fine[row][column], fine_height[row][column], outward, square, across, down);
            }
        }
    }
    static float average(float a, float b, float c, float d) { return kept(((Exact)a + b + c + d) * 0.25f); }
    void averaged(bool with_height) {
        for (int row = 0; row < DOTS; row++)
            for (int column = 0; column < DOTS; column++) {
                const Lean *const top = &fine[row * 2][column * 2], *const under = top + FINE;
                const float x = kept(kept((Exact)top[0].x + top[1].x + under[0].x) + (Exact)under[1].x), y = kept((Exact)top[0].y + top[1].y + under[0].y + under[1].y);
                const Exact z = kept((Exact)top[0].z + top[1].z) + (Exact)under[0].z + under[1].z;
                lean[row][column].put((Exact)x * 0.25f, (Exact)y * 0.25f, z * 0.25f);
                if (!with_height) continue;
                const float *const high = &fine_height[row * 2][column * 2];
                const bool is_first = column % 8 == 0;   // (the game's compiler wrote eight out, and added seven of them in another order)
                height[row][column] = average(high[0], high[1], high[FINE + !is_first], high[FINE + is_first]);
            }
    }

    // Rings that lean up and down three times on the way out, with the direction turned as one goes round.
    template <class M> void swirled(bool with_height, M mixed) {
        each_fine<true>([&](Lean &to, float &high, const Lean &outward, Exact square, Exact across, Exact down) {
            const float away = kept(root(square)), clipped = kept(square);
            Exact turn = down / across;
            const Exact one = 1.0f;
            __asm__("fpatan" : "=t"(turn) : "0"(one), "u"(turn) : "st(1)");
            const float turned = kept((turn * 0.31830996f + 0.5f) * 3.0f + ((Exact)away + away)), part = kept((Exact)turned - kept(below(turned)));
            Lean along = {0, 1, 0};
            const Exact x = outward.x, y = outward.y, z = outward.z;
            if (part < A_FIFTH) along.put(y * 0.0f - z, z * 0.0f - x * 0.0f, x - y * 0.0f);
            else if (part > FOUR_FIFTHS) along.put(z - y * 0.0f, x * 0.0f - z * 0.0f, y * 0.0f - x);
            const float middle = clipped > 1 ? 1.0f : clipped;
            Lean sum;   // (its last number is wanted unrounded only where the length is)
            mixed(sum, along, outward, middle);
            const Exact by_y = sum.y;
            const float length = kept(root(((Exact)sum.x * sum.x + (Exact)sum.z * sum.z) + (Exact)sum.y * sum.y));
            if (length == 0) to.put((Exact)sum.x * SHOWN_LEAN, by_y * SHOWN_LEAN, 1.0f * (Exact)SHOWN_LEAN);
            else {
                const Exact by = 1.0f / (Exact)length;
                const float round_by = kept(by);
                to.put((Exact)kept(by * sum.x) * SHOWN_LEAN, by_y * round_by * SHOWN_LEAN, (Exact)sum.z * round_by * SHOWN_LEAN);
            }
            if (!with_height) return;
            const Exact left = 1.0f - (Exact)part * 5.0f;
            const float least = kept(left), edge = least < 0 ? 0 : least;
            high = kept(((1.0f - (Exact)(middle > 1 ? 1.0f : middle)) * 0.5f + edge) * 1.5f);
        });
        averaged(with_height);
    }
    // One ring at `middle` from the centre, steep by `steep` on both sides of it.
    template <bool IS_ROUND_TOPPED> void ringed(bool with_height, float middle, float steep) {
        each_fine<false>([&](Lean &to, float &high, const Lean &outward, Exact square, Exact, Exact) {
            const float away = kept(root(square));
            LongLean v = {0, 1, 0};
            const bool is_inside = away < middle;
            const Exact off = is_inside ? ((Exact)middle - away) * steep : ((Exact)away - middle) * steep;
            if (off <= 1) {
                float part = kept(off);
                if (IS_ROUND_TOPPED) {
                    const Exact from_half = (Exact)part - 0.5f;
                    part = kept(1.0f - from_half * from_half * 4.0f);
                }
                const Exact up = 1.0f - (Exact)part, by = is_inside ? -part : part;
                const float level = kept(up * 0.0f), upright = kept(up);
                const Exact x = level + (is_inside ? (Exact)kept(outward.x * by) : outward.x * by), z = level + (is_inside ? outward.z * by : (Exact)kept(outward.z * by));
                v = one_long<20 + 1>({is_inside ? (Exact)kept(x) : x, kept((Exact)upright + kept(outward.y * by)), z});
            }
            to.put((Exact)kept(v.x) * SHOWN_LEAN, (Exact)kept(v.y) * SHOWN_LEAN, v.z * SHOWN_LEAN);
            if (!with_height) return;
            const Exact left = 1.0f - __builtin_fabsl((Exact)away - middle) * steep;
            high = left < 0 ? 0 : kept(left);
        });
        averaged(with_height);
    }
};

// A picture of the card's, 64 by 64.
void *new_picture() { return ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbfacb0)(2, DOTS, DOTS, 0, 0, 1); }
// its dots written by `dot_of(row, column)`; the outermost are `edge`
template <class F> void painted(void *volatile &picture, uint32_t edge, F dot_of) {
    uint32_t opened[4];
    ask(picture, 0x18, opened, 0u, 0u, 0u);
    uint32_t *to = (uint32_t *)(uintptr_t)opened[1];
    for (int row = 0; row < DOTS; row++)
        for (int column = 0; column < DOTS; column++) {
            const bool is_edge = row == 0 || row == DOTS - 1 || column == 0 || column == DOTS - 1;
            *to++ = is_edge ? edge : dot_of(row, column);
        }
    ask(picture, 0x1c);
    ask(picture, 0x20, 0u);
}
inline uint32_t colour(uint32_t alpha, Exact red, Exact green, Exact blue) {
    return (((alpha << 8 | (uint32_t)whole(red * 255.0f)) << 8 | (uint32_t)whole(green * 255.0f)) << 8) | (uint32_t)whole(blue * 255.0f);
}

Exact raised(Exact to_power, Exact v) {
    uint32_t function = 0xddd040;
    __asm__ volatile("call *%1" : "+t"(to_power), "+r"(function) : "u"(v) : "st(1)", "eax", "ecx", "edx", "memory", "cc");
    return to_power;
}
// Lit from above to one side; how much of what is behind shows through is by its height.
void paint_lit(const Fine &water, void *volatile &picture) {
    Lean light = {-1, 1, 1};
    const Exact length = root(at<const double>(0xf7e228));
    if (length != 0) {
        const Exact by = 1.0f / length;
        light.put(by * -1.0f, by, by * 0.5f);
    }
    constexpr float DIM = 0.1f;
    painted(picture, 0, [&](int row, int column) {
        const Lean &lean = water.lean[row][column];
        const LongLean v = one_long<210>({lean.x, lean.y, lean.z});
        const Exact lit = v.z * light.z + v.y * light.y + v.x * light.x;
        const float bright = lit < 0 ? 0 : kept(lit);
        const Exact shine = raised(at<const double>(0xf7e220), at<const double>(0xf2c870)) * 0.6f;
        const Exact by = bright * (Exact)0.3f + shine;
        float red = kept(DIM + by), green = kept(by + DIM);
        Exact blue = shine + bright * (Exact)0.35f + DIM;
        if (red > 1) red = 1;
        if (green > 1) green = 1;
        if (blue > 1) blue = 1;
        return colour((uint32_t)whole(water.height[row][column] * (Exact)FOUR_FIFTHS * blue * 255.0f), red, green, blue);
    });
}
// The lean itself, sideways and down; twice: from nothing upwards, and either side of the middle.
void paint_leans(const Fine &water, void *volatile &half, void *volatile &both_ways) {
    const auto at_least_none = [](Exact v) { return v < 0 ? (Exact)0 : v; };
    constexpr uint32_t OPAQUE_EDGE = 0xff000000;
    painted(half, OPAQUE_EDGE, [&](int row, int column) {
        const Lean &lean = water.lean[row][column];
        const Exact across = kept((Exact)lean.x * 0.5f), down = (Exact)lean.z * 0.5f;
        return colour(0xffffffff, at_least_none(across), at_least_none(kept(down)), at_least_none(down));
    });
    painted(both_ways, OPAQUE_EDGE, [&](int row, int column) {
        const Lean &lean = water.lean[row][column];
        const auto shown = [](float v) {
            const Exact part = (Exact)v * 0.15f + 0.5f;
            return part + part;
        };
        const auto bounded = [&](Exact v) {
            const Exact it = at_least_none(v);
            return it > 1 ? (Exact)1.0f : it;
        };
        const float down = kept(shown(lean.z));
        const float across = kept(1.0f - shown(lean.x));
        const Exact left = 1.0f - (Exact)down;
        return colour(0xffffffff, bounded(across), bounded(kept(left)), bounded(left));
    });
}

// Made when it is wanted and missing, given up when it is not wanted; whether it is to be painted.
bool is_wanted_anew(uint8_t *self, uint32_t slot) {
    void *volatile &picture = field<void *volatile>(self, slot);
    if (field(self, 0xa8)) {
        if (picture) {
            ask(picture, 0x4c);
            picture = nullptr;
        }
        return false;
    }
    if (picture) return false;
    picture = new_picture();
    return true;
}

// 0x93f4f0
void __fastcall swirl_lit(uint8_t *self) {
    g_repeats_zo++;
    if (!is_wanted_anew(self, 0xe4)) return;
    Fine water;
    water.swirled(true, [](Lean &sum, const Lean &along, const Lean &, float middle) {
        const Exact half = (Exact)middle * 0.5f, up = half + A_FIFTH, level = up * 0.0f, by = FOUR_FIFTHS - half;
        sum.put(along.x * by + kept(level), (Exact)kept(along.y * by) + kept(up), (Exact)kept(along.z * by) + level);
    });
    paint_lit(water, field<void *volatile>(self, 0xe4));
}
// 0x93e840
void __fastcall ring_lit(uint8_t *self) {
    g_repeats_zo++;
    if (!is_wanted_anew(self, 0xe0)) return;
    Fine water;
    water.ringed<true>(true, 0.55f, 2.5f);
    paint_lit(water, field<void *volatile>(self, 0xe0));
}
// 0x910ff0
void __fastcall swirl_leans(uint8_t *self) {
    g_repeats_zo++;
    field<void *volatile>(self, 0x48) = new_picture();
    field<void *volatile>(self, 0x44) = new_picture();
    Fine water;
    water.swirled(false, [](Lean &sum, const Lean &along, const Lean &outward, float middle) {
        const Exact out = 1.0f - (Exact)middle, level = (Exact)middle * 0.0f, half = (Exact)middle * 0.5f;
        const Exact x = level - kept(outward.x * out), y = kept((Exact)middle - kept(outward.y * out)), z = kept(kept(level) - outward.z * out);
        const float up = kept(half + A_FIFTH);
        const Exact by = FOUR_FIFTHS - (Exact)kept(half);
        sum.put(along.x * by + x * up, kept(along.y * by) + y * up, (Exact)kept(along.z * by) + kept(z * up));
    });
    paint_leans(water, field<void *volatile>(self, 0x48), field<void *volatile>(self, 0x44));
}
// 0x910490
void __fastcall ring_leans(uint8_t *self) {
    g_repeats_zo++;
    field<void *volatile>(self, 0x40) = new_picture();
    field<void *volatile>(self, 0x3c) = new_picture();
    Fine water;
    water.ringed<false>(false, 0.75f, 10.0f);
    paint_leans(water, field<void *volatile>(self, 0x40), field<void *volatile>(self, 0x3c));
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x93f4f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0xb8, 0xe4, 0x40, 0x06, 0x00, 0xe8, 0x70, 0xe2};
REWRITE("RepeatsZO::SwirlLit", 0x93f4f0, first_0x93f4f0, (&swirl_lit), &g_repeats_zo);
static const uint8_t first_0x93e840[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0xb8, 0xc4, 0x40, 0x06, 0x00, 0xe8, 0x20, 0xef};
REWRITE("RepeatsZO::RingLit", 0x93e840, first_0x93e840, (&ring_lit), &g_repeats_zo);
static const uint8_t first_0x910ff0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0xb8, 0xf4, 0x00, 0x05, 0x00, 0xe8, 0x70, 0xc7};
REWRITE("RepeatsZO::SwirlLeans", 0x910ff0, first_0x910ff0, (&swirl_leans), &g_repeats_zo);
static const uint8_t first_0x910490[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0xb8, 0xb4, 0x00, 0x05, 0x00, 0xe8, 0xd0, 0xd2};
REWRITE("RepeatsZO::RingLeans", 0x910490, first_0x910490, (&ring_leans), &g_repeats_zo);
