// Water thrown through the air: the tubes drawn along the paths of the jets, eight corners to a ring, seen through where
// the light bends.
#include "exact_math.h"

namespace {
struct V3 {
    float x, y, z;
};
struct JetPoint {          // 0x60 bytes
    float now[4];          // where the water is, and where it was a step before
    float before[4];       // +0x10
    float width, width_before;   // +0x20
    uint8_t unknown[0x28];
    float strength;        // +0x50
    uint8_t unknown_54[0xc];
};
struct Jet {               // 0x60 bytes: points in a ring buffer
    uint8_t used;
    uint8_t unknown[0x37];
    const JetPoint *points;   // +0x38
    int32_t count;            // +0x3c
    int32_t first;            // +0x40
    float since;              // +0x44: time since the last step
    uint8_t unknown_48[8];
    int32_t pass;             // +0x50
    uint8_t shown;            // +0x54
    uint8_t unknown_55[0xb];
};
struct Drops {
    uint32_t unknown[3];
    int32_t count;            // +0xc
};
struct Fountain {
    uint8_t unknown[8];
    float step;               // +0x8
    uint32_t unknown_c;
    float dark;               // +0x10
    uint32_t unknown_14;
    float light;              // +0x18
    uint8_t unknown_1c[0x16c];
    Drops drops;              // +0x188
    uint8_t unknown_198[0x1c];
    const Jet *jets;          // +0x1b4
    uint8_t unknown_1b8[8];
    int32_t jet_count;        // +0x1c0
    int32_t corners, indices; // +0x1c4: as many as all its tubes may need
    uint8_t unknown_1cc[0x1c];
    float colour[3];          // +0x1e8
};
static_assert(__builtin_offsetof(Fountain, drops) == 0x188 && __builtin_offsetof(Fountain, jets) == 0x1b4 &&
                  __builtin_offsetof(Fountain, colour) == 0x1e8 && sizeof(Jet) == 0x60 && sizeof(JetPoint) == 0x60, "layout");

struct TubeCorner {
    V3 at;
    uint32_t unknown;
    uint32_t colour;          // +0x10: only how solid
    float bright;             // +0x14: how squarely it faces the eye
    float along;              // +0x18
    float screen[2];          // +0x1c: where the light that comes through it left
    uint32_t unknown_24[3];
};
struct TubeBatch {            // corners and triangles waiting to be drawn
    TubeCorner *corners;
    int32_t corners_room;
    uint16_t *indices;
    int32_t indices_room;
    uint32_t plain;           // +0x10
    float bend;               // +0x14
    void *picture;            // +0x18
    int32_t corner_count, index_count;   // +0x1c
    int32_t ring;             // +0x24: the first corner of the ring being drawn
    uint8_t unknown_28;
    uint32_t colour;          // +0x2c
};
static_assert(sizeof(TubeCorner) == 0x30 && __builtin_offsetof(TubeBatch, colour) == 0x2c, "layout");
TubeBatch &g_tubes = *(TubeBatch *)0x133a3c8;
const float (*const g_round)[2] = (const float (*)[2])0x133a388;              // cosine and sine, eight to a turn
const float (*const g_ripples)[8][4] = (const float (*)[8][4])0x133a400;      // 32 rings of normals: across, up, along
const V3 &g_eye = *(const V3 *)0x14002c0;

struct Along {   // one ring of a tube: where it is, its three directions, and those across it times its width
    V3 at, along, across, up, wide, tall;
    float from_start;
    uint32_t colour;
    const float (*ripple)[4];
};
struct View {   // park to screen (the third column is not needed)
    float m[4][4];
};

// Which of a sum's parts is added last, by tube kind and ring (the game's two kinds were compiled apart, and the first ring
// of each again)
template <bool BENT, bool FIRST> struct Order {
    static const int to_eye = BENT || FIRST ? 120 : 12;
    static const int facing = BENT && FIRST ? 21 : 210;
    static const int bend = FIRST ? 21 : 210;
    static const int bent_length = FIRST ? 120 : 12;
};

// Where the light through a corner meets the screen: bent by the water, then on for two.
template <bool FIRST> void bend_light(TubeCorner &c, const V3 &normal, const V3 &to_eye, const View &view) {
    using O = Order<true, FIRST>;
    const V3 in = {-to_eye.x, -to_eye.y, -to_eye.z};
    const Exact straight = summed<O::bend>(in.x * (Exact)normal.x, in.y * (Exact)normal.y, in.z * (Exact)normal.z);
    const float against = kept(straight);
    V3 rest;   // the part of it along the surface
    const Exact rest_x = (Exact)in.x - kept(normal.x * straight), rest_z = (Exact)in.z - kept(normal.z * straight);
    rest.y = kept((Exact)in.y - kept(normal.y * straight)), rest.z = kept(rest_z);
    Exact scale = quick_scale(kept(squared<120>(rest_x, rest.y, rest_z)));
    rest.y = kept(rest.y * scale), rest.z = kept(rest.z * scale);
    const Exact x = rest_x * scale;
    const Exact bent = summed<O::bend>(x * in.x, (Exact)rest.y * in.y, (Exact)rest.z * in.z) * 0.751879692f;   // 1 / 1.33: water

    Exact out_x;
    float out_y, out_z;
    if (bent < 1.0f) {
        const float sine = kept(bent);
        Exact through = root(1.0f - (Exact)sine * sine);
        if (against < 0.0f) through *= -1.0f;
        const float nx = kept(normal.x * through), ny = kept(normal.y * through), nz = kept(normal.z * through);
        out_y = kept((Exact)kept((Exact)rest.y * sine) + ny), out_z = kept((Exact)kept((Exact)rest.z * sine) + nz);
        out_x = x * sine + nx;
    } else {   // none comes through
        out_y = kept((Exact)rest.y + kept((Exact)normal.y * 0.0f)), out_z = kept((Exact)rest.z + kept((Exact)normal.z * 0.0f));
        out_x = x + kept((Exact)normal.x * 0.0f);
    }
    scale = quick_scale(kept(squared<O::bent_length>(out_x, out_y, out_z)));
    out_z = kept(out_z * scale);
    const Exact step_x = out_x * scale, step_y = out_y * scale;
    const float far_x = kept((Exact)kept(step_x + step_x) + c.at.x), far_y = kept((step_y + step_y) + c.at.y);
    const Exact far_z = ((Exact)out_z + out_z) + c.at.z;
    auto seen = [&](int column) {
        return summed<O::bend>((Exact)far_x * view.m[0][column], (Exact)far_y * view.m[1][column], far_z * view.m[2][column]) + view.m[3][column];
    };
    const float left = kept(seen(0)), up = kept(seen(1));
    const Exact depth = seen(3);
    const Exact closeness = 1.0f / depth;
    c.screen[0] = (float)((left * closeness) * 0.5f + 0.5f);
    c.screen[1] = (float)(0.5f - (closeness * up) * 0.5f);
}

template <bool BENT, bool FIRST> void add_ring(const Along &r, const View &view, float half, float middle) {
    using O = Order<BENT, FIRST>;
    for (int k = 0; k < 8; k++) {
        if (!FIRST) {   // two triangles back to the ring before
            const int next = k < 7 ? k + 1 : 0;
            const int corner[6] = {k, k - 8, next, next, k - 8, next - 8};
            for (int n = 0; n < 6; n++) g_tubes.indices[g_tubes.index_count + n] = (uint16_t)(g_tubes.ring + corner[n]);
            g_tubes.index_count += 6;
        }
        const float c = g_round[k][0], s = g_round[k][1];
        const V3 at = {kept(((Exact)r.at.x + (Exact)r.wide.x * c) + (Exact)r.tall.x * s),
                       kept((Exact)kept((Exact)kept((Exact)r.wide.y * c) + r.at.y) + kept((Exact)r.tall.y * s)),
                       kept((Exact)kept((Exact)kept((Exact)r.wide.z * c) + r.at.z) + kept((Exact)r.tall.z * s))};
        const float *e = r.ripple[k];
        const Exact normal_x = ((Exact)kept((Exact)r.across.x * e[0]) + (Exact)r.up.x * e[1]) + (Exact)r.along.x * e[2];
        const V3 normal = {kept(normal_x),
                           kept((Exact)kept((Exact)kept((Exact)r.across.y * e[0]) + kept((Exact)r.up.y * e[1])) + kept((Exact)r.along.y * e[2])),
                           kept((Exact)kept((Exact)kept((Exact)r.across.z * e[0]) + kept((Exact)r.up.z * e[1])) + kept((Exact)r.along.z * e[2]))};
        V3 to_eye = {kept((Exact)g_eye.x - at.x), kept((Exact)g_eye.y - at.y), 0};
        const Exact eye_z = (Exact)g_eye.z - at.z;
        to_eye.z = kept(eye_z);
        Exact scale = quick_scale(kept(squared<O::to_eye>(to_eye.x, to_eye.y, eye_z)));
        to_eye = {kept(to_eye.x * scale), kept(to_eye.y * scale), kept(to_eye.z * scale)};

        // how square it is to the flat side of the tube that faces the eye
        const Exact side_x = (Exact)to_eye.z * r.along.y - (Exact)to_eye.y * r.along.z, side_y = (Exact)to_eye.x * r.along.z - (Exact)r.along.x * to_eye.z,
                    side_z = (Exact)r.along.x * to_eye.y - (Exact)r.along.y * to_eye.x;
        scale = quick_scale(kept(squared<120>(side_x, side_y, side_z)), !BENT && !FIRST);
        const float facing = kept(summed<O::facing>((side_x * scale) * (BENT ? (Exact)normal.x : normal_x), (side_y * scale) * normal.y, (side_z * scale) * normal.z) * 0.75f);

        TubeCorner &to = g_tubes.corners[g_tubes.corner_count++];
        to.at = at, to.colour = r.colour, to.along = r.from_start;
        const float most = facing < -1.0f ? -1.0f : facing, square = most > 1.0f ? 1.0f : most;
        to.bright = (float)((Exact)half * square + middle);
        if (BENT) bend_light<FIRST>(to, normal, to_eye, view);
        else to.screen[0] = to.screen[1] = 0;
    }
}

template <bool BENT> void add_jet(const Fountain *f, const Jet &jet, const View &view, float half, float middle) {
    const int32_t n = jet.count;
    const float since = kept((Exact)jet.since / f->step), left = kept(1.0f - (Exact)since);
    auto between = [&](const JetPoint &p) {
        struct {
            V3 at;
            Exact y, z;
        } r;
        r.y = (Exact)kept((Exact)since * p.now[1]) + (Exact)left * p.before[1];
        r.z = (Exact)kept((Exact)since * p.now[2]) + kept((Exact)left * p.before[2]);
        r.at = {kept((Exact)since * p.now[0] + (Exact)left * p.before[0]), kept(r.y), kept(r.z)};
        return r;
    };
    int32_t now = jet.first < n ? jet.first : jet.first - n;
    Along r;
    r.at = between(jet.points[now]).at;
    V3 last = r.at;
    const float ring_length = n > 1 ? kept(4.0f / (Exact)n) : 4.0f, share = n > 2 ? kept(1.0f / (Exact)(n - 1)) : 1.0f;
    for (int32_t k = 0; k < n; k++) {
        const int32_t from_start = jet.first + k;
        int32_t next = from_start + 1;
        if (next >= n) next -= n;
        const JetPoint &p = jet.points[now];
        float strength = p.strength;
        const float width = kept((Exact)left * p.width_before + (Exact)since * p.width);

        // the way it goes: the mean of the way here and the way on, weaker where it turns
        const Exact z = (Exact)r.at.z - last.z;
        r.along = {kept((Exact)r.at.x - last.x), kept((Exact)r.at.y - last.y), kept(z)};
        Exact scale = quick_scale(kept(squared<120>(r.along.x, r.along.y, z)));
        r.along = {kept(r.along.x * scale), kept(r.along.y * scale), kept(r.along.z * scale)};
        V3 to = {};
        if (k + 1 < n) {
            const auto there = between(jet.points[next]);
            to = there.at;
            const Exact on_z = there.z - r.at.z;
            V3 on = {kept((Exact)to.x - r.at.x), kept(there.y - r.at.y), kept(on_z)};
            scale = quick_scale(kept(squared < BENT ? 12 : 120 > (on.x, on.y, on_z)));
            on = {kept(on.x * scale), kept(on.y * scale), kept(on.z * scale)};
            if (k > 0) {
                const float same = kept(summed < BENT ? 210 : 21 > ((Exact)on.x * r.along.x, (Exact)on.y * r.along.y, (Exact)on.z * r.along.z));
                strength = kept((Exact)(same < 0.0f ? 0.0f : same) * strength);
            }
            const Exact both = (Exact)on.z + r.along.z;
            r.along = {kept((Exact)on.x + r.along.x), kept((Exact)on.y + r.along.y), kept(both)};
            scale = quick_scale(kept(squared<120>(r.along.x, r.along.y, both)));
            r.along = {kept(r.along.x * scale), kept(r.along.y * scale), kept(r.along.z * scale)};
        }
        // solid until close to its end
        const Exact done = (Exact)k * share, done2 = done * done, done4 = done2 * done2, done8 = done4 * done4;
        const int32_t solid = whole(((1.0f - done8 * done8) * strength) * 255.5f);
        r.colour = (uint32_t)(solid < 0 ? 0 : solid > 255 ? 255 : solid) << 24;
        r.from_start = kept((Exact)from_start * ring_length);

        r.across = {r.along.z, 0, kept(-(Exact)r.along.x)};
        scale = quick_scale(kept((Exact)r.along.z * r.along.z + (Exact)r.across.z * r.across.z));
        r.across = {kept(r.across.x * scale), kept(0.0f * scale), kept(r.across.z * scale)};
        const V3 &a = r.across, &d = r.along;
        r.up = {kept((Exact)a.z * d.y - (Exact)a.y * d.z), kept((Exact)a.x * d.z - (Exact)d.x * a.z), kept((Exact)d.x * a.y - (Exact)a.x * d.y)};
        r.wide = {kept((Exact)a.x * width), kept((Exact)a.y * width), kept((Exact)a.z * width)};
        r.tall = {kept((Exact)width * r.up.x), kept((Exact)r.up.y * width), kept((Exact)r.up.z * width)};
        r.ripple = g_ripples[from_start & 31];
        if (k > 0) add_ring<BENT, false>(r, view, half, middle);
        else add_ring<BENT, true>(r, view, half, middle);
        g_tubes.ring = g_tubes.corner_count;
        last = r.at, r.at = to, now = next;
    }
}

int32_t rounded_up(int32_t n) { return (n + 0xfff) / 0x1000 * 0x1000; }
const float *device_matrix(uint32_t which) {
    void *device = *(void **)0x13d0db8;
    return ((const float *(__thiscall *)(void *, uint32_t))(*(void ***)device)[0xb4 / 4])(device, which);
}
void flush_tubes() { ((void(__thiscall *)(TubeBatch *))0x955750)(&g_tubes); }

volatile long g_water;
void __fastcall draw_water(const Fountain *f, void *, void *drop_picture, void *picture, uint8_t may_bend, int32_t pass) {
    g_water++;
    enum { kSeenFrom = 1, kOnScreen = 2 };
    const float *from = device_matrix(kSeenFrom);
    const bool bending = *(const uint32_t *)0x10edba0 && may_bend;   // the graphics options have it
    if (f->drops.count > 0) {
        const float looking[4] = {from[2], from[6], from[10], 3.4028235e38f};
        ((void(__thiscall *)(const Fountain *, const Drops *, void *, const float *, int32_t))(bending && drop_picture ? 0x954100 : 0x9525d0))(
            f, &f->drops, drop_picture, looking, pass);
    }
    if (f->corners <= 0) return;
    uint32_t colour;
    ((uint32_t * (__thiscall *)(uint32_t *, float, float, float, float))0x402c40)(
        &colour, (float)((Exact)f->colour[0] * 0.75f), (float)((Exact)f->colour[1] * 0.75f), (float)((Exact)f->colour[2] * 0.75f), 0.0f);
    const bool bent = bending && picture && pass == 0;
    g_tubes.plain = !bent;
    if (f->corners > g_tubes.corners_room) ((void(__thiscall *)(void *, int32_t))0x94e4b0)(&g_tubes.corners, rounded_up(f->corners));
    if (f->indices > g_tubes.indices_room) ((void(__thiscall *)(void *, int32_t))0x493860)(&g_tubes.indices, rounded_up(f->indices));
    g_tubes.colour = colour;
    g_tubes.unknown_28 = 0;
    g_tubes.picture = picture;
    g_tubes.bend = bent ? 0.5f : 0.0f;
    const float middle = kept(((Exact)f->light + f->dark) * 0.5f), half = kept(((Exact)f->light - f->dark) * 0.5f);
    const float *screen = device_matrix(kOnScreen);
    View view = {};
    if (bent) {
        static const char *const order[4][4] = {{"1023", "2103", "", "0321"}, {"0312", "0132", "", "3012"}, {"0231", "0132", "", "3201"}, {"1203", "1320", "", "3210"}};
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++) {
                const char *o = order[r][c];
                if (!*o) continue;
                Exact sum = 0;
                for (int k = 0; k < 4; k++) {
                    const int at = o[k] - '0';
                    const Exact part = (Exact)from[4 * r + at] * screen[4 * at + c];
                    sum = k ? sum + part : part;
                }
                view.m[r][c] = kept(sum);
            }
    }
    for (int32_t k = 0; k < f->jet_count; k++) {
        const Jet &jet = f->jets[k];
        if (!jet.used || jet.pass != pass || !jet.shown) continue;
        if (bent) add_jet<true>(f, jet, view, half, middle);
        else add_jet<false>(f, jet, view, half, middle);
        if (g_tubes.corner_count > 0x2000) flush_tubes();
    }
    flush_tubes();
}
const uint8_t draw_water_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x04, 0x00, 0x00};
REWRITE("Fountain::DrawWater", 0x955a10, draw_water_original, draw_water, &g_water);
}   // namespace
