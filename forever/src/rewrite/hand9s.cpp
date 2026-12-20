// What a light takes in, and a fountain's drops: as flat pictures, and as ones that bend what is seen through them.
#include "shader_matrices.h"

namespace {
typedef float Spot[4];

// ---- ShadowLight::MakePlanes: the six planes round what a light takes in, from the corners of its view. ----
struct ShadowLight {
    uint8_t unknown[0x10];
    uint8_t plane[6][0x20];    // +0x10
    uint8_t unknown_d0[0x50];
    Matrix placed;             // +0x120 (its last row not used)
    float at[4];               // +0x160
    uint8_t unknown_170[0x10];
    float shift[2];            // +0x180
    float close, distant;      // +0x188
    float angle, shape;        // +0x190
    float scale;               // +0x198: of its view when parallel
    uint32_t unknown_19c;
    float zoom;                // +0x1a0
    uint8_t changed;           // +0x1a4
    uint8_t unknown_1a5, parallel;
};
static_assert(__builtin_offsetof(ShadowLight, placed) == 0x120 && __builtin_offsetof(ShadowLight, shift) == 0x180 && __builtin_offsetof(ShadowLight, zoom) == 0x1a0 && __builtin_offsetof(ShadowLight, parallel) == 0x1a6, "layout");

Exact tangent(Exact angle) {
    Exact one, t;
    __asm__("fptan" : "=t"(one), "=u"(t) : "0"(angle));
    return t;
}
// The corners are numbered by side: 1 for the right, 2 for the top, 4 for the far end. The game rounds in other places for each.
void light_corner(const ShadowLight *light, const Matrix &back, int which, float w, float *to) {
    const bool right = which & 1, top = which & 2, end = which & 4;
    Exact p[3];
    for (int k = 0; k < 3; k++) {
        const float depth = kept((Exact)back[2][k] * (end ? w : 0.0f)), straight = kept((Exact)back[3][k] * w), across = kept((Exact)back[0][k] * w);
        const Exact left = -(Exact)w * back[0][k], low = -(Exact)w * back[1][k];
        if (top) {
            const Exact rest = ((Exact)back[1][k] * w + straight) + depth, rounded = k ? (Exact)kept(rest) : rest;
            p[k] = rounded + (right ? (Exact)across : left);
        } else {
            p[k] = ((low + (right ? (Exact)across : left)) + straight) + depth;
            if (!right && k < 2) p[k] = kept(p[k]);
        }
    }
    const Matrix &m = light->placed;
    auto x = [&](int c) { return p[0] * m[0][c]; };
    auto y = [&](int c) { return p[1] * m[1][c]; };
    auto z = [&](int c) { return p[2] * m[2][c]; };
    Exact sum[3];
    if (top) {
        sum[0] = (Exact)kept(x(0) + kept(y(0))) + kept(z(0));
        sum[1] = kept((Exact)kept(x(1) + kept(y(1))) + kept(z(1)));
        sum[2] = kept((y(2) + kept(x(2))) + kept(z(2)));
    } else if (right) {
        sum[0] = ((Exact)kept(x(0)) + kept(y(0))) + kept(z(0));
        sum[1] = (Exact)kept((Exact)kept(x(1)) + kept(y(1))) + kept(z(1));
        sum[2] = kept((Exact)kept(x(2) + kept(y(2))) + kept(z(2)));
    } else {
        sum[0] = z(0) + kept(x(0) + y(0));
        sum[1] = (Exact)kept(kept(x(1)) + y(1)) + kept(z(1));
        sum[2] = kept((Exact)kept((Exact)kept(x(2)) + kept(y(2))) + kept(z(2)));
    }
    for (int c = 0; c < 3; c++) to[c] = (float)(sum[c] + light->at[c]);
}
volatile long g_light_planes;
void __fastcall make_light_planes(ShadowLight *light) {
    g_light_planes++;
    Matrix view = {};   // onto the light's picture
    const Exact tall = light->zoom / tangent((Exact)light->angle * 0.5f);
    view[0][0] = (float)tall, view[1][1] = (float)(tall * light->shape);
    for (int k = 0; k < 2; k++) view[2][k] = light->shift[k];
    const Exact deep = (light->parallel ? light->scale : light->distant) / ((Exact)light->distant - light->close);
    view[2][2] = (float)deep, view[3][2] = (float)-(deep * light->close);
    if (light->parallel) view[3][3] = light->scale;
    else view[2][3] = 1;
    const float w[2] = {kept((Exact)view[2][3] * light->close + view[3][3]), kept((Exact)view[2][3] * light->distant + view[3][3])};
    ((void(__fastcall *)(Matrix &))0xc1fc30)(view);   // (turned inside out)
    Spot corner[8];
    for (int k = 0; k < 8; k++) light_corner(light, view, k, w[k >> 2], corner[k]);
    static const uint8_t kPlanes[6][3] = {{0, 2, 1}, {4, 6, 0}, {1, 3, 5}, {2, 6, 3}, {4, 0, 5}, {5, 7, 4}};
    for (int k = 0; k < 6; k++)
        ((void(__thiscall *)(void *, const float *, const float *, const float *))0xc9b970)(light->plane[k], corner[kPlanes[k][0]], corner[kPlanes[k][1]], corner[kPlanes[k][2]]);
    light->changed &= ~2;
}
const uint8_t light_planes_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x2c, 0x01, 0x00, 0x00, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x90, 0x01, 0x00, 0x00};
REWRITE("ShadowLight::MakePlanes", 0xcd69c0, light_planes_original, make_light_planes, &g_light_planes);

// ---- The drops. ----
struct Shared {   // (the game's shared objects)
    void **table;
    int16_t users;

    template <class F> F call(int which) { return (F)table[which]; }
    void *lock(uint32_t count) { return call<void *(__thiscall *)(Shared *, uint32_t, uint32_t, uint32_t)>(2)(this, 0, count, 0); }
    void unlock() { call<void(__thiscall *)(Shared *)>(3)(this); }
    void leave() {
        if (--users == 0) call<void(__thiscall *)(Shared *, uint32_t)>(0)(this, 1);
    }
};
struct Drop {
    float at[3];
    uint32_t unknown_c;
    float moving[3];           // +0x10
    uint32_t unknown_1c[3];
    float size;                // +0x28
    uint32_t unknown_2c;
    float turned;              // +0x30
    uint32_t unknown_34[3];
    int32_t picture;           // +0x40
    float stretch;             // +0x44: longer the faster it goes; 0 for a round one
    uint32_t unknown_48[10];
    int32_t pass;              // +0x70
    uint8_t faces_its_way;     // +0x74
    uint8_t unknown_75[0xb];
};
struct FarDrop {
    int32_t which;
    float away;
};
struct Drops {
    const Drop *drop;
    int32_t count;
    uint32_t unknown;
    int32_t corners;           // +0xc
    uint32_t unknown_10;
    uint8_t to_sort;           // +0x14
    FarDrop *order;            // +0x18
};
struct PicturePart {
    float u0, v0, u1, v1;
};
struct DropPainter {           // (the fountain)
    uint32_t unknown[4];
    PicturePart part[1];       // +0x10: where in the picture each kind of drop is
    uint8_t unknown_20[0x1b8];
    void *plain;               // +0x1d8: what to draw them with
    uint32_t unknown_1dc;
    void *bending;             // +0x1e0
    uint32_t bending_corners;  // +0x1e4
    uint32_t unknown_1e8[4];
    uint32_t bending_how;      // +0x1f8
};
static_assert(sizeof(Drop) == 0x80 && sizeof(Drops) == 0x1c && __builtin_offsetof(DropPainter, plain) == 0x1d8 && __builtin_offsetof(DropPainter, bending_how) == 0x1f8, "layout");
const uint32_t kPale = 0xff596366;

void *device() { return *(void **)0x13d0db8; }
template <class F> F device_call(uint32_t offset) { return (F)(*(void ***)device())[offset / 4]; }

// two triangles for each four corners
Shared *drop_triangles(int32_t quads, uint16_t *&written) {
    Shared *triangles = ((Shared * (__fastcall *)(int32_t, uint32_t))0xbffb60)(quads * 6, 3);
    uint16_t *to = written = (uint16_t *)triangles->lock(quads * 6);
    if (!to) return triangles;
    static const uint8_t kOrder[6] = {0, 1, 2, 2, 1, 3};
    for (int32_t k = 0; k < quads; k++)
        for (int n = 0; n < 6; n++) *to++ = (uint16_t)(4 * k + kOrder[n]);
    triangles->unlock();
    return triangles;
}
void draw_triangles(Shared *corners, Shared *triangles) {
    enum { kTriangles = 3, kAll = 0x40000000 };
    Shared *drawing = ((Shared * (__fastcall *)(int32_t, Shared *, Shared *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(kTriangles, corners, triangles, kAll, 0, 0, 0, 0, 0, 0);
    device_call<void(__thiscall *)(void *, Shared *)>(0x44)(device(), drawing);
    if (--drawing->users == 0) drawing->call<void(__thiscall *)(Shared *)>(1)(drawing);
}
// across what is looked along, level; and across both
void level_across(const float *f, Exact *across) {
    const float still = kept((Exact)f[1] * 0.0f);
    across[0] = (Exact)f[2] - still, across[1] = kept((Exact)f[0] * 0.0f - (Exact)f[2] * 0.0f), across[2] = (Exact)still - f[0];
}
// across a drop's way and the way looked along
void across_its_way(const float *v, const float *f, float *across) {
    across[0] = kept((Exact)v[2] * f[1] - (Exact)v[1] * f[2]);
    across[1] = kept((Exact)v[0] * f[2] - (Exact)v[2] * f[0]);
    across[2] = kept((Exact)f[0] * v[1] - (Exact)v[0] * f[1]);
}
// makes it a unit, or (0, 1, 0) when it is nothing; the third is kept more exactly, and is 1 when it is too little to measure
template <int ORDER> Exact unit_across(float *across) {
    if (across[0] == 0.0f && across[1] == 0.0f && across[2] == 0.0f) {
        across[0] = 0, across[1] = 1;
        return 0;
    }
    const Exact length = root(squared<ORDER>(across[0], across[1], across[2]));
    if (length == 0.0f) return 1;
    const Exact by = 1.0f / length;
    across[0] = kept(across[0] * by), across[1] = kept(across[1] * by);
    return by * across[2];
}

// ---- Fountain::DrawDrops: each drop of a pass as a picture turned to the eye, or drawn out the way it moves. ----
struct DropCorner {
    float at[3];
    uint32_t colour;
    float u, v;
};
const float (&g_quarter_sines)[256] = *(const float (*)[256])0x1400368;
void sine_and_cosine(float turned, float &sine, float &cosine) {
    if (!*(int32_t *)0x1400768) {
        *(int32_t *)0x1400768 = 1;
        ((void(__fastcall *)(const float *))0xcdf020)(g_quarter_sines);
    }
    const uint32_t angle = (uint32_t)whole((Exact)turned * 162.974655151f) & 0x3ff, part = angle & 0xff;
    const float up = g_quarter_sines[part], down = g_quarter_sines[0xff - part];
    switch (angle >> 8) {
    case 0: sine = up, cosine = down; return;
    case 1: sine = down, cosine = -up; return;
    case 2: sine = -up, cosine = -down; return;
    default: sine = -down, cosine = up;
    }
}
DropCorner *turned_drop(DropCorner *to, const Drop &d, const PicturePart &part, const float *a, const float *b) {
    float sine, cosine;
    sine_and_cosine(d.turned, sine, cosine);
    const float less = kept(((Exact)sine - cosine) * d.size);
    const Exact more = ((Exact)sine + cosine) * d.size;
    for (int k = 0; k < 4; k++) to[k].colour = kPale, to[k].u = k & 1 ? part.u1 : part.u0, to[k].v = k & 2 ? part.v1 : part.v0;
    for (int c = 0; c < 3; c++) {
        const Exact a_more = a[c] * more, b_less = (Exact)b[c] * less, a_less = (Exact)a[c] * less, b_more = b[c] * more;
        if (c == 0) {
            to[0].at[0] = (float)((d.at[0] - a_more) + b_less), to[1].at[0] = (float)((a_less + b_more) + d.at[0]);
            to[2].at[0] = (float)((d.at[0] - a_less) - b_more), to[3].at[0] = (float)((a_more + d.at[0]) - b_less);
        } else {
            const float am = kept(a_more), bl = kept(b_less), al = kept(a_less), bm = kept(b_more);
            to[0].at[c] = (float)(((Exact)d.at[c] - am) + bl), to[1].at[c] = (float)((a_less + (c == 1 ? d.at[c] : bm)) + (c == 1 ? bm : d.at[c]));
            to[2].at[c] = (float)(((Exact)d.at[c] - al) - bm), to[3].at[c] = (float)(((Exact)am + d.at[c]) - bl);
        }
    }
    return to + 4;
}
DropCorner *long_drop(DropCorner *to, const Drop &d, const PicturePart &part, const float *looking) {
    float across[3], way[3];
    across_its_way(d.moving, looking, across);
    const Exact third = unit_across<210>(across);
    way[0] = kept((Exact)across[1] * looking[2] - third * looking[1]), way[1] = kept(third * looking[0] - (Exact)across[0] * looking[2]);
    const Exact way_2 = (Exact)across[0] * looking[1] - (Exact)across[1] * looking[0];
    way[2] = kept(way_2);
    const float speed = kept(((way_2 * d.moving[2] + (Exact)way[1] * d.moving[1]) + (Exact)way[0] * d.moving[0]) * d.stretch);
    const Exact side[3] = {kept((Exact)across[0] * d.size), kept((Exact)across[1] * d.size), third * d.size};
    const Exact ahead = (Exact)speed + d.size;
    for (int k = 0; k < 4; k++, to++) {   // behind and ahead on one side, then on the other
        for (int c = 0; c < 3; c++) {
            Exact from;
            if (k & 1) from = way[c] * ahead;
            else from = (Exact)way[c] * d.size;
            if (c) from = kept(from);
            from = k & 1 ? from + d.at[c] : d.at[c] - from;
            if (c) from = kept(from);
            to->at[c] = (float)(k & 2 ? from - side[c] : from + side[c]);
        }
        to->colour = k & 1 ? kPale : kPale & 0xffffff;   // (nothing to see at the tail)
        to->u = k & 1 ? part.u0 : part.u1, to->v = k & 2 ? part.v1 : part.v0;
    }
    return to;
}
volatile long g_drops_drawn;
void __fastcall draw_drops(const DropPainter *p, void *, const Drops *drops, void *picture, const float *looking, int32_t pass) {
    g_drops_drawn++;
    Exact level[3];
    level_across(looking, level);
    float a[3] = {kept(level[0]), kept(level[1]), 0}, b[3];
    b[0] = kept(level[2] * looking[1] - (Exact)a[1] * looking[2]);
    b[1] = kept((Exact)a[0] * looking[2] - level[2] * looking[0]);
    b[2] = kept((Exact)a[1] * looking[0] - (Exact)a[0] * looking[1]);
    const Exact a_long = root(((level[2] * level[2] + (Exact)a[1] * a[1]) + (Exact)a[0] * a[0]));
    if (a_long == 0.0f) a[2] = 1;
    else {
        const Exact by = 1.0f / a_long;
        a[0] = kept(a[0] * by), a[1] = kept(a[1] * by), a[2] = kept(level[2] * by);
    }
    const Exact b_long = root(squared<210>(b[0], b[1], b[2]));
    if (b_long == 0.0f) b[2] = 1;
    else {
        const Exact by = 1.0f / b_long;
        for (int c = 0; c < 3; c++) b[c] = kept(b[c] * by);
    }
    enum { kCornerKind = 0x1201, kUse = 3 };
    Shared *corners = ((Shared * (__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)(drops->corners, kCornerKind, kUse);
    DropCorner *to = (DropCorner *)corners->lock(drops->corners), *const first = to;
    int32_t count = 0;
    if (to) {
        for (int32_t k = 0; k < drops->count; k++) {
            const Drop &d = drops->drop[k];
            if (d.pass != pass) continue;
            const PicturePart &part = p->part[d.picture];
            to = d.stretch <= 0.0f ? turned_drop(to, d, part, a, b) : long_drop(to, d, part, looking);
            count++;
        }
        corners->unlock();
    }
    if (count * 6 > 0) {
        uint16_t *written;
        Shared *triangles = drop_triangles(count, written);
        if (first && written) {
            uint8_t material[0x120], none;
            uint8_t *n = &none;
            void *made = ((void *(__thiscall *)(void *, void *const *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *))0x431070)(
                material, &picture, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n);
            device_call<void(__thiscall *)(void *, void *, void *)>(0xb0)(device(), p->plain, made);
            draw_triangles(corners, triangles);
        }
        triangles->leave();
    }
    corners->leave();
}
const uint8_t draw_drops_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0x8b, 0x45, 0x10, 0xd9, 0x40, 0x04};
REWRITE("Fountain::DrawDrops", 0x9525d0, draw_drops_original, draw_drops, &g_drops_drawn);

// ---- Fountain::DrawBendingDrops: the same, furthest first, with the way each lies told to the shader that bends the light. ----
struct BendingCorner {
    float at[3], along[3], across[3];
    uint32_t colour;
    float u, v;                // in the picture
    float own[2];              // +0x30: in the drop
};
static_assert(sizeof(BendingCorner) == 0x38, "layout");
struct Lying {   // how a drop lies: two directions, the middle number of the second more exact
    float a[3], b[3];
    Exact b_1;
};

void furthest_first(const Drops *drops, const float *looking) {
    float eye[3];
    for (int c = 0; c < 3; c++) ((uint32_t *)eye)[c] = ((const uint32_t *)0x14002c0)[c];
    FarDrop *order = drops->order;
    for (int32_t k = 0; k < drops->count; k++) {
        const float *at = drops->drop[k].at;
        order[k].which = k;
        order[k].away = (float)((((Exact)at[2] - eye[2]) * looking[2] + ((Exact)at[1] - eye[1]) * looking[1]) + ((Exact)at[0] - eye[0]) * looking[0]);
    }
    for (int32_t k = 1; k < drops->count; k++) {
        if (!(order[k].away > order[k - 1].away)) continue;
        const FarDrop moved = order[k];
        int32_t to = k;
        do order[to] = order[to - 1], to--;
        while (to > 0 && !(order[to - 1].away >= moved.away));
        order[to] = moved;
    }
}
// lies the way it goes
Lying by_its_way(const float *v) {
    Lying l;
    Exact p[3];
    const Exact length = root(squared<12>(v[0], v[1], v[2]));
    if (length == 0.0f) p[0] = p[1] = 0, p[2] = 1;
    else {
        const float by = kept(1.0f / length);
        for (int c = 0; c < 3; c++) p[c] = (Exact)by * v[c];
    }
    for (int c = 0; c < 3; c++) l.a[c] = (float)p[c];
    const float still = kept(p[1] * 0.0f), b_0 = kept(still - p[2]), b_1 = kept(p[2] * 0.0f - p[0] * 0.0f);
    const Exact b_2 = p[0] - still;
    const Exact b_long = root((b_2 * kept(b_2) + (Exact)b_1 * b_1) + (Exact)b_0 * b_0);
    if (b_long == 0.0f) l.b[0] = 0, l.b_1 = 0, l.b[2] = 1;
    else {
        const float by = kept(1.0f / b_long);
        l.b[0] = kept((Exact)by * b_0), l.b_1 = (Exact)by * b_1, l.b[2] = kept((Exact)by * kept(b_2));
    }
    l.b[1] = kept(l.b_1);
    return l;
}
void bending_rest(BendingCorner *to, const PicturePart &part, const float *along, const float *across, int first_u) {
    const float wide = kept((Exact)part.u1 - part.u0), tall = kept((Exact)part.v1 - part.v0);
    for (int k = 0; k < 4; k++) {
        for (int c = 0; c < 3; c++) ((uint32_t *)to[k].along)[c] = ((const uint32_t *)along)[c], ((uint32_t *)to[k].across)[c] = ((const uint32_t *)across)[c];
        to[k].colour = kPale;
        to[k].own[0] = k & 1 ? 1.0f : 0.0f, to[k].own[1] = k & 2 ? 1.0f : 0.0f;
        to[k].u = (float)((k & 1) != first_u ? (Exact)wide + part.u0 : (Exact)wide * 0.0f + part.u0);
        to[k].v = (float)(k & 2 ? (Exact)tall + part.v0 : (Exact)tall * 0.0f + part.v0);
    }
}
void bending_turned(BendingCorner *to, const Drop &d, const PicturePart &part, const Lying &l) {
    Exact cosine, sine;
    __asm__("fcos" : "=t"(cosine) : "0"((Exact)d.turned));
    __asm__("fsin" : "=t"(sine) : "0"((Exact)d.turned));
    const float co = kept(cosine * d.size);
    const Exact si = sine * d.size;
    const Exact b[3] = {l.b[0], l.b_1, l.b[2]};
    float along[3], across[3];
    for (int c = 0; c < 3; c++) {
        const Exact a_co = (Exact)l.a[c] * co, b_si = b[c] * si, b_co = b[c] * co;
        along[c] = (float)(c ? (Exact)kept(a_co) + kept(b_si) : a_co + b_si);
        across[c] = (float)(kept((Exact)l.a[c] * -si) + (c == 2 ? (Exact)kept(b_co) : b_co));
    }
    bending_rest(to, part, along, across, 0);
    const float half_co = kept((Exact)co * 0.5f), half_si = kept(si * 0.5f);
    const Exact back = -si * 0.5f;
    const float half_back = kept(back);
    // each corner, so much along a and so much along b
    struct {
        Exact a, b;
    } const part_of[4] = {{back - half_co, (Exact)half_co - half_si}, {(Exact)half_co + half_back, (Exact)half_co + half_si}, {(Exact)co * -0.5f - half_back, si * -0.5f - half_co}, {(Exact)half_co - half_back, (Exact)half_si - half_co}};
    for (int k = 0; k < 4; k++) {
        const Exact by_a = part_of[k].a, by_b = part_of[k].b;
        const float b_rounded = kept(by_b);
        Exact from[3];
        if (k == 0) {
            from[0] = kept(l.a[0] * by_a + kept(b[0] * by_b)), from[1] = kept((Exact)kept(l.a[1] * by_a) + kept(b[1] * by_b)), from[2] = b[2] * by_b + kept(l.a[2] * by_a);
        } else if (k == 3) {
            from[0] = kept(l.a[0] * by_a + kept(b[0] * by_b)), from[1] = kept(kept(l.a[1] * by_a) + b[1] * b_rounded), from[2] = kept(l.a[2] * by_a) + b[2] * b_rounded;
        } else {
            from[0] = b[0] * by_b + kept(l.a[0] * by_a), from[1] = (Exact)kept(l.a[1] * by_a) + kept(b[1] * by_b), from[2] = kept((Exact)kept(l.a[2] * by_a) + kept(b[2] * by_b));
        }
        for (int c = 0; c < 3; c++) {
            const Exact twice = from[c] + from[c];
            to[k].at[c] = (float)((c == 2 ? twice : (Exact)kept(twice)) + d.at[c]);
        }
    }
}
void bending_long(BendingCorner *to, const Drop &d, const PicturePart &part, const Lying &l, const float *looking) {
    float side[3], way[3];
    Exact third, speed;
    if (d.faces_its_way) {
        for (int c = 0; c < 3; c++) side[c] = l.b[c], way[c] = l.a[c];
        third = l.b[2], speed = root(squared<12>(d.moving[0], d.moving[1], d.moving[2]));
    } else {
        across_its_way(d.moving, looking, side);
        third = unit_across<21>(side);
        const Exact w[3] = {(Exact)side[1] * looking[2] - third * looking[1], third * looking[0] - (Exact)side[0] * looking[2], (Exact)side[0] * looking[1] - (Exact)side[1] * looking[0]};
        for (int c = 0; c < 3; c++) way[c] = kept(w[c]);
        speed = (w[2] * d.moving[2] + w[1] * d.moving[1]) + w[0] * d.moving[0];
    }
    const float longer = kept(speed * d.stretch);
    const Exact half_long = (Exact)longer * 0.5f + d.size;
    float along[3], across[3];
    for (int c = 0; c < 3; c++) along[c] = kept((Exact)way[c] * d.size), across[c] = kept((c == 2 ? third : (Exact)side[c]) * half_long);
    bending_rest(to, part, along, across, 1);   // (the other way round)
    const float wide[3] = {kept((Exact)side[0] * d.size), kept((Exact)side[1] * d.size), kept(third * d.size)};
    Exact behind, ahead;
    if (d.stretch < 0.0f) {
        const Exact all = ((Exact)d.size + d.size) - longer;
        behind = all * -1.0f + d.size, ahead = (Exact)kept(all) * 0.0f + d.size;
    } else {
        const Exact all = ((Exact)d.size + d.size) + longer;
        behind = all * 0.0f - d.size, ahead = (Exact)kept(all) - d.size;
    }
    for (int k = 0; k < 4; k++)
        for (int c = 0; c < 3; c++) {
            const Exact out = (Exact)wide[c] * (k & 2 ? -0.5f : 0.5f), on = way[c] * (k & 1 ? ahead : behind);
            const float on_rounded = kept(on), out_rounded = kept(out);
            Exact from;
            switch (k) {
            case 0: from = c == 0 ? on + out_rounded : on_rounded + out; break;
            case 1: from = c == 2 ? on + out_rounded : (Exact)on_rounded + out_rounded; break;
            case 2: from = c == 0 ? (Exact)on_rounded + out_rounded : on_rounded + out; break;
            default: from = c == 1 ? on_rounded + out : (Exact)on_rounded + out_rounded;
            }
            to[k].at[c] = (float)((c == 2 ? from : (Exact)kept(from)) + d.at[c]);
        }
}
volatile long g_bending_drops;
void __fastcall draw_bending_drops(const DropPainter *p, void *, const Drops *drops, void *picture, const float *looking, int32_t) {
    g_bending_drops++;
    if (drops->to_sort) furthest_first(drops, looking);
    device_call<void(__thiscall *)(void *, uint32_t, uint32_t)>(0xa4)(device(), 9, 0xf);
    for (uint32_t k = 1; k <= 2; k++) device_call<void *(__thiscall *)(void *, uint32_t)>(0xb4)(device(), k);   // (what comes back is not used)

    Exact level[3];
    level_across(looking, level);
    Lying facing;
    const float a_2 = kept(level[2]);
    const Exact b[3] = {level[2] * looking[1] - level[1] * looking[2], level[0] * looking[2] - (Exact)a_2 * looking[0], kept(level[1] * looking[0] - level[0] * looking[1])};
    const Exact a_long = root((level[0] * level[0] + (Exact)a_2 * a_2) + level[1] * level[1]);
    if (a_long == 0.0f) facing.a[0] = kept(level[0]), facing.a[1] = kept(level[1]), facing.a[2] = 1;
    else {
        const Exact by = 1.0f / a_long;
        facing.a[0] = kept(level[0] * by), facing.a[1] = kept(level[1] * by), facing.a[2] = kept(by * a_2);
    }
    const Exact b_long = root((b[0] * b[0] + b[2] * b[2]) + b[1] * b[1]);
    if (b_long == 0.0f) facing.b[0] = kept(b[0]), facing.b[1] = kept(b[1]), facing.b[2] = 1;
    else {
        const Exact by = 1.0f / b_long;
        for (int c = 0; c < 3; c++) facing.b[c] = kept(b[c] * by);
    }
    facing.b_1 = facing.b[1];

    Shared *corners = ((Shared * (__fastcall *)(int32_t, uint32_t, uint32_t))0xbec370)(drops->count * 4, 3, p->bending_corners);
    BendingCorner *const first = (BendingCorner *)corners->lock(drops->count * 4);
    if (first) {
        BendingCorner *to = first;
        for (int32_t k = 0; k < drops->count; k++, to += 4) {
            const Drop &d = drops->drop[drops->to_sort ? drops->order[k].which : k];
            const PicturePart &part = p->part[d.picture];
            const Lying lies = d.faces_its_way ? by_its_way(d.moving) : facing;
            if (d.stretch > -1e-6f && d.stretch < 1e-6f) bending_turned(to, d, part, lies);
            else bending_long(to, d, part, lies, looking);
        }
        corners->unlock();
    }
    uint16_t *written;
    Shared *triangles = drop_triangles(drops->count, written);
    if (first && written) {
        void *const game = *(void **)0x12f018c;
        void *behind = ((void *(__fastcall *)(void *))0x4828b0)(*(void **)((uint8_t *)game + 0xdc));   // what is seen through them
        const Matrix moved = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, -0.25f, 1, 0}, {0, 0, 0, 0}};
        uint32_t how = p->bending_how;
        uint8_t material[0x60], none;
        uint8_t *n = &none;
        void *made = ((void *(__thiscall *)(void *, void *const *, void *const *, const uint32_t *, const Matrix *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *))0x9143c0)(
            material, &picture, &behind, &how, &moved, n, n, n, n, n, n, n, n, n, n, n, n);
        device_call<void(__thiscall *)(void *, void *, void *)>(0xb0)(device(), p->bending, made);
        draw_triangles(corners, triangles);
    }
    corners->leave();
    triangles->leave();
}
const uint8_t bending_drops_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x04, 0x00, 0x00};
REWRITE("Fountain::DrawBendingDrops", 0x954100, bending_drops_original, draw_bending_drops, &g_bending_drops);
}   // namespace
