// Hand-written rewrites, batch 10: the scenery renderer's four passes over the instances. Tests in tools/equiv/tests/hand9b.inc.
#include "scenery_instances.h"

// ---- SceneryRenderer::CollectInstances, for models of one to four levels of detail (0x891F40, 0x895A90, 0x8A2EF0, 0x8AB170)
// thiscall (nearest), ret 4. The renderer's instances (+0x14, 0x150 bytes each) come in runs of one model each (+0x50: the
// model, a word, where the run ends; a run starts where the one before ends), first the solid ones (+0x5C of them), then up to
// +0x54 the ones with see-through meshes. A run is passed over when its kind (its first instance's +0x28) isn't in the mask
// (0x10F07B8, 64 bits) or when it doesn't reach past `nearest`. Every instance near enough is added at the level of detail for
// its distance from the camera (0x14002C0), or for the one distance set for all (0x14002F8, when 0x1400306 is set and it isn't
// negative). See-through meshes are handed, instance by instance, to the sorting lists (0x853780, 0x865410).
//   The last level reaches as far as the model's own distance, the detail setting (0x10F093C) and the kind's (0x10F087C) say,
// at most 0x10EDA54 when the model's flag 8 is set; the others by 0x10F0938 and 0x10F07C0, and at least 0.25 less than the next.
//   Blending (0x10EDB80 set, 0x1310E84 not): from 95% of the way through a level the next one fades in, and for the first 5% of
// a level the one before fades out; the last level fades itself out at its end.
// The four differ a little in where they round and in the order they add squares up, which is kept.
namespace {
typedef long double Real;
inline Real real(uint32_t address) { return *(const float *)address; }

struct Level10 {
    Model9 model;
    uint8_t pad18[0x20];
    float reach;                   // +0x38
};
static_assert(offsetof(Level10, reach) == 0x38, "a level's reach");
struct Detailed10 {
    uint32_t flags, pad4[5];
    const Level10 *const *levels;  // +0x18
};
struct Run10 {
    const Detailed10 *model;
    uint32_t pad4;
    int32_t end;
};
struct Renderer10 {
    uint32_t pad0[5];
    uint8_t *instances;            // +0x14
    uint32_t pad18[14];
    const Run10 *runs;             // +0x50
    int32_t run_count;
    uint32_t pad58;
    int32_t solid_count;           // +0x5C
    const Instance9 &instance(int32_t i) const { return *(const Instance9 *)(instances + 0x150 * i); }
};
static_assert(offsetof(Renderer10, runs) == 0x50 && offsetof(Renderer10, solid_count) == 0x5c, "the renderer's layout");

// a number as a float in memory holds it (the compiler would keep the unrounded one in a register)
inline float stored(Real v) {
    volatile float f = (float)v;
    return f;
}
struct Fade10 {   // how solid at a distance: scale * distance + bias
    float scale, bias;
    uint32_t at(Real distance) const {
        const float solid = stored(distance * scale + bias);
        return *(const uint32_t *)&solid;
    }
    void set(Real s, float zero_at) { scale = stored(s), bias = stored(-(s * zero_at)); }
};
template <int LEVELS> struct Reach10 {   // how far each level reaches, and where it blends
    float to[LEVELS];
    float leaving[LEVELS], settled[LEVELS];   // the next level (the last: itself) fades from here; the one before is gone by here
    Fade10 next[LEVELS], before[LEVELS];

    void blend() {
        Real from = 0;
        for (int k = 0; k < LEVELS; k++) {
            if (k == 0) {
                leaving[0] = stored((Real)to[0] * real(0xf29660));
            } else {
                from = to[k - 1];
                const Real length = (Real)to[k] - from, settles = length * real(0xf270b4) + from;
                settled[k] = stored(settles);
                before[k].set(-1.0L / (settles - from), settled[k]);
                leaving[k] = stored(length * real(0xf29660) + from);
            }
            const Real rest = (Real)to[k] - leaving[k];
            if (k < LEVELS - 1)
                next[k].set(1.0L / rest, leaving[k]);
            else
                next[k].set(-1.0L / rest, to[k]);
        }
    }
};

inline Real root(Real v) {
    asm("fsqrt" : "+t"(v));
    return v;
}
inline Real squares(Real x, Real y, Real z, bool x_first) { return x_first ? x * x + z * z + y * y : z * z + y * y + x * x; }

// the caller's lists of one instance's see-through meshes, given to the sorter
void sort_later(void *sorter, const Instance9 &in, uint32_t layer, Sorted9 *const *entries, int32_t count) {
    if (count <= 0) return;
    uint8_t *const list = ((uint8_t * (__thiscall *)(void *, uint32_t, uint32_t, int32_t))0x853780)(sorter, 1, layer, count);
    Sorted9 **const to = *(Sorted9 ***)(list + 0x20);
    for (int32_t k = 0; k < count; k++) to[k] = entries[k];
    ((void(__thiscall *)(void *, void *, void *))0x865410)(*(void *const *)((const uint8_t *)&in + 8), list, list + 0x10);
}

template <int LEVELS> struct Collect10 {
    const Renderer10 &renderer;
    const float nearest;
    const bool blending;
    float camera[3];
    float fixed;                   // the distance set for all (squared for a single level), negative when there is none
    void *sorter;

    const Level10 *const *levels;
    Reach10<LEVELS> reach;
    Real single;                   // (a single level's reach isn't rounded)
    float single_to, single_leaving;   // both squared
    Fade10 single_fade;

    bool start_run(const Run10 &run, int32_t first, bool solid);
    void solid_instance(const Instance9 &in);
    void sorted_instance(const Instance9 &in);
    void add(const Instance9 &in, Real distance, Handed9 *to);
    void level_solid(const Instance9 &in, int k, Handed9 *to) {
        // (the pass of four levels calls AddInstance when blending, which takes only -1 for no ready-made list)
        add_solid_pass(&levels[k]->model, k, in, to, !(LEVELS == 4 && blending));
    }
    void level_fading(const Instance9 &in, int k, uint32_t fade, bool see_through) { add_fading_pass(&levels[k]->model, k, in, fade, see_through); }
    bool distance_fixed() const { return !(fixed < 0) && fixed == fixed; }
    int level_at(Real distance) const {
        int k = LEVELS > 2 && !(distance < reach.to[1]) ? 2 : 0;
        while (k < LEVELS && !(distance < reach.to[k])) k++;
        return k;
    }
};

// works out how far the run's levels reach; false when it isn't to be drawn
template <int LEVELS> bool Collect10<LEVELS>::start_run(const Run10 &run, int32_t first, bool solid) {
    const uint32_t kind = renderer.instance(first).pad28[0], bit = kind & 0xff;
    if (bit >= 64 || !(*(const uint64_t *)0x10f07b8 >> bit & 1)) return false;
    levels = run.model->levels;
    const Real detail = real(0x10f093c), of_kind = real(0x10f087c + 4 * kind), own = levels[LEVELS - 1]->reach;
    const bool limited = run.model->flags >> 3 & 1;
    const Real limit = real(0x10eda54);
    if (LEVELS == 1) {
        single = detail * of_kind * own;
        if (limited && limit < single) single = limit;
        if (!(single > nearest)) return false;
        single_to = stored(single * single);
        if (blending) {
            const Real leaving = real(0xf29660) * single;
            // (the game has 1 instead of the reach for the see-through ones: kept)
            single_fade.scale = stored(-1.0L / ((solid ? single : 1.0L) - leaving));
            single_fade.bias = stored(-(single * single_fade.scale));
            single_leaving = stored(leaving * leaving);
        }
        return true;
    }
    const bool other_order = !blending && solid && LEVELS < 4;   // (these two multiply in another order)
    float *const to = reach.to;
    to[LEVELS - 1] = stored(other_order ? of_kind * own * detail : detail * of_kind * own);
    if (limited && limit < to[LEVELS - 1]) to[LEVELS - 1] = stored(limit);
    if (!(to[LEVELS - 1] > nearest)) return false;
    const Real near_detail = real(0x10f0938), near_kind = real(0x10f07c0 + 4 * kind);
    const Real both = other_order && LEVELS == 3 ? (Real)stored(near_detail * near_kind) : near_detail * near_kind;
    for (int k = LEVELS - 2; k >= 0; k--) {
        to[k] = stored(other_order && LEVELS == 2 ? near_kind * levels[k]->reach * near_detail : both * levels[k]->reach);
        const Real most = (Real)to[k + 1] - 0.25L;
        if (to[k] > most) to[k] = stored(most);
    }
    if (blending) reach.blend();
    return true;
}

// one instance, at the level (or two, while they blend) for its distance (for a single level: its square)
template <int LEVELS> void Collect10<LEVELS>::add(const Instance9 &in, Real distance, Handed9 *to) {
    if (LEVELS == 1) {
        if (!(distance < single_to)) return;
        if (!blending || distance < single_leaving)
            level_solid(in, 0, to);
        else
            level_fading(in, 0, single_fade.at(root(distance)), to != nullptr);
        return;
    }
    const int k = level_at(distance);
    if (k == LEVELS) return;
    if (!blending) return level_solid(in, k, to);
    const bool last = k == LEVELS - 1;
    if (last && (LEVELS == 2 ? distance > reach.leaving[k] : !(distance < reach.leaving[k])))
        return level_fading(in, k, reach.next[k].at(distance), to != nullptr);
    level_solid(in, k, to);
    if (k > 0 && distance < reach.settled[k])
        level_fading(in, k - 1, reach.before[k].at(distance), to != nullptr);
    else if (!last && distance > reach.leaving[k])
        level_fading(in, k + 1, reach.next[k].at(distance), to != nullptr);
}

template <int LEVELS> void Collect10<LEVELS>::solid_instance(const Instance9 &in) {
    const float *const at = (const float *)in.matrix + 12;
    const bool squared = LEVELS == 1 || (!blending && LEVELS < 4);   // no root taken
    Real distance;
    if (distance_fixed()) {
        distance = squared && LEVELS > 1 ? (Real)fixed * fixed : (Real)fixed;
    } else {
        Real x = (Real)at[0] - camera[0];
        const Real y = (Real)at[1] - camera[1], z = (Real)at[2] - camera[2];
        if (LEVELS == 1) x = stored(x);
        distance = squares(x, y, z, LEVELS == 3 || (LEVELS == 2 && blending));
        if (!squared) distance = root(distance);
    }
    if (LEVELS > 1 && squared) {   // compared with the squares (only the one tried first is rounded)
        const float *const to = reach.to;
        const int first = LEVELS - 2;
        int k = 0;
        if (distance < stored((Real)to[first] * to[first]))
            k = first && !(distance < (Real)to[0] * to[0]) ? first : 0;
        else if (distance < (Real)to[LEVELS - 1] * to[LEVELS - 1])
            k = LEVELS - 1;
        else
            return;
        return level_solid(in, k, nullptr);
    }
    add(in, LEVELS > 1 && blending ? (Real)stored(distance) : distance, nullptr);
}

template <int LEVELS> void Collect10<LEVELS>::sorted_instance(const Instance9 &in) {
    const float *const at = (const float *)in.matrix + 12;
    const float away[3] = {stored((Real)at[0] - camera[0]), stored((Real)at[1] - camera[1]), stored((Real)at[2] - camera[2])};
    const uint32_t facing = ((uint32_t(__fastcall *)(const float *, const float *))0x8a08e0)(away, (const float *)in.matrix);
    Real distance = fixed;
    if (!distance_fixed()) {
        distance = squares(away[0], away[1], away[2], blending && (LEVELS == 2 || LEVELS == 3));
        if (LEVELS > 1) distance = root(distance);
    }
    if (LEVELS > 1 && blending) distance = stored(distance);
    const uint32_t layer = !(in.flags >> 5 & 1) && (in.flags >> 3 & 1) ? 0 : in.pad12c[1];
    Sorted9 *entries[32], *front[32];
    int32_t count = 0, front_count = 0;
    Handed9 to = {facing, entries, &count, front, &front_count};
    add(in, distance, &to);
    sort_later(sorter, in, layer, entries, count);
    sort_later(sorter, in, 0, front, front_count);
}

template <int LEVELS> void collect(const Renderer10 &renderer, float nearest) {
    Collect10<LEVELS> pass = {renderer, nearest, *(const uint32_t *)0x10edb80 && !*(const uint8_t *)0x1310e84};
    for (int k = 0; k < 3; k++) pass.camera[k] = ((const float *)0x14002c0)[k];
    const Real fixed = real(0x14002f8);
    pass.fixed = !*(const uint8_t *)0x1400306 ? -1.0f : LEVELS == 1 ? stored(fixed * fixed) : stored(fixed);
    int32_t run = 0, i = 0;
    for (; run < renderer.solid_count; run++) {
        if (pass.start_run(renderer.runs[run], i, true))
            for (; i < renderer.runs[run].end; i++) pass.solid_instance(renderer.instance(i));
        i = renderer.runs[run].end;
    }
    pass.sorter = *(void *const *)0x130bbf8;
    for (; run < renderer.run_count; run++) {
        if (pass.start_run(renderer.runs[run], i, false))
            for (; i < renderer.runs[run].end; i++) pass.sorted_instance(renderer.instance(i));
        i = renderer.runs[run].end;
    }
}
}   // namespace
static_assert(offsetof(Instance9, pad28) == 0x28 && offsetof(Instance9, pad12c) == 0x12c, "an instance's kind and layer");
static volatile long g_collected[4];
template <int LEVELS> static void __thiscall collect_instances(const Renderer10 *self, float nearest) {
    g_collected[LEVELS - 1]++;
    collect<LEVELS>(*self, nearest);
}
static const uint8_t collect1_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x01, 0x00, 0x00};
static const uint8_t collect2_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x03, 0x00, 0x00};
static const uint8_t collect3_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x34, 0x02, 0x00, 0x00};
static const uint8_t collect4_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x02, 0x00, 0x00};
REWRITE("SceneryRenderer::CollectInstances (pass 1)", 0x891f40, collect1_original, &collect_instances<1>, &g_collected[0]);
REWRITE("SceneryRenderer::CollectInstances (pass 2)", 0x895a90, collect2_original, &collect_instances<2>, &g_collected[1]);
REWRITE("SceneryRenderer::CollectInstances (pass 3)", 0x8a2ef0, collect3_original, &collect_instances<3>, &g_collected[2]);
REWRITE("SceneryRenderer::CollectInstances (pass 4)", 0x8ab170, collect4_original, &collect_instances<4>, &g_collected[3]);
