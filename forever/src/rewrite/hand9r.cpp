// Poses and placing, cutting a mesh with a plane, what a camera takes in, the blending of the ground's textures, the
// renderer's states and a window's frame.
#include "shader_matrices.h"

namespace {
typedef float Spot[4];
void copy3(float *to, const float *from) {
    for (int k = 0; k < 3; k++) ((uint32_t *)to)[k] = ((const uint32_t *)from)[k];
}
template <class T> T &at(void *object, uint32_t offset) { return *(T *)((uint8_t *)object + offset); }
const float kOver255 = 0.003921569f;

// ---- Keyframes::Pose: the bones' matrices at a time, part of the way from one frame to the next. Two of a bone's directions
// are kept, as whole numbers; the third goes across them. ----
struct BoneKey {
    float at[3];
    int16_t along[2][3];       // +0xc
};
struct Keyframes {
    int32_t frames, bones;
    const float *ends;         // when each frame ends
    const BoneKey *keys;       // a frame's bones, then the next frame's
};
static_assert(sizeof(BoneKey) == 0x18, "layout");
const float kOver32767 = 1 / 32767.0f;

void third_direction(Matrix &m) {
    const float *x = m[0], *y = m[1];
    for (int k = 0; k < 3; k++) {
        const int a = (k + 1) % 3, b = (k + 2) % 3;
        m[2][k] = (float)((Exact)x[a] * y[b] - (Exact)x[b] * y[a]);
    }
    m[0][3] = m[1][3] = m[2][3] = 0, m[3][3] = 1;
}
volatile long g_poses;
void __fastcall pose(const Keyframes *f, void *, Matrix *bones, float time, uint8_t again, const uint8_t *numbers) {
    g_poses++;
    auto bone = [&](int32_t k) -> Matrix & { return bones[numbers ? numbers[k] : k]; };
    auto still = [&](const BoneKey *key) {
        for (int32_t k = 0; k < f->bones; k++, key++) {
            Matrix &m = bone(k);
            for (int d = 0; d < 2; d++)
                for (int n = 0; n < 3; n++) m[d][n] = (float)((Exact)key->along[d][n] * kOver32767);
            third_direction(m);
            copy3(m[3], key->at);
        }
    };
    if (time <= 0.0f) return still(f->keys);
    Exact into = time;
    const float all = f->ends[f->frames - 1];
    if (time >= all) {
        if (!again) return still(f->keys + (f->frames - 1) * f->bones);
        const float turns = kept((Exact)time / all + 0.0001f);
        Exact done = turns;   // rounded down
        __asm__("frndint" : "+t"(done));
        if (turns < done) done -= 1.0f;
        into = (Exact)time - (Exact)kept(done) * all;
    }
    int32_t low = 0, high = f->frames - 1;
    while (low != high) {
        const int32_t middle = (low + high) >> 1;
        if (into < f->ends[middle]) high = middle;
        else low = middle + 1;
    }
    const float began = low ? f->ends[low - 1] : 0.0f;
    const float on = kept((into - began) / ((Exact)f->ends[low] - began)), off = kept(1.0f - (Exact)on);
    const BoneKey *a = f->keys + low * f->bones, *b = f->keys + (low + 1 < f->frames ? (low + 1) * f->bones : 0);
    const Exact a_share = (Exact)off * kOver32767, b_share = (Exact)on * kOver32767;
    for (int32_t k = 0; k < f->bones; k++, a++, b++) {
        Matrix &m = bone(k);
        for (int d = 0; d < 2; d++)
            for (int n = 0; n < 3; n++) m[d][n] = (float)((Exact)a->along[d][n] * a_share + (Exact)b->along[d][n] * b_share);
        third_direction(m);
        for (int n = 0; n < 3; n++) m[3][n] = (float)((Exact)off * a->at[n] + (Exact)on * b->at[n]);
    }
}
const uint8_t pose_original[] = {0xd9, 0x44, 0x24, 0x08, 0x83, 0xec, 0x08, 0xd8, 0x1d, 0xe0, 0x64, 0xf2, 0x00};
REWRITE("Keyframes::Pose", 0xe030b0, pose_original, pose, &g_poses);

// ---- Moving::PlaceAll: each thing of a list is turned and moved part of the way from one place to another, then put by
// what it hangs from, and the bone it moves placed. ----
struct MovingThing {
    uint8_t unknown[0x10];
    Matrix own;               // +0x10
    uint32_t flags;           // +0x50: 8 to move it, 0x100 moved, either of 0x22 to leave it alone
    uint8_t *hangs_from;      // +0x54
    MovingThing *next;        // +0x58
    uint32_t unknown_5c[2];
    Matrix *bone;             // +0x64
    uint32_t unknown_68[6];
    Matrix rest;              // +0x80
    Matrix placed;            // +0xc0
    Spot turn, turn_to, turn_from;   // +0x100
    float turned;             // +0x130: 0 to 1
    uint32_t unknown_134[3];
    Spot place, place_to, place_from;   // +0x140
    float moved;              // +0x170
};
static_assert(__builtin_offsetof(MovingThing, rest) == 0x80 && __builtin_offsetof(MovingThing, turned) == 0x130 && __builtin_offsetof(MovingThing, moved) == 0x170, "layout");

void move(MovingThing *t) {
    if (t->turned >= 1.0f) copy3(t->turn, t->turn_to);
    else {
        Spot between;
        copy3(t->turn, ((const float *(__fastcall *)(float *, const float *, const float *, float))0xc5a1f0)(between, t->turn_from, t->turn_to, t->turned));
    }
    if (t->moved >= 1.0f) copy3(t->place, t->place_to);
    else {
        const Exact left = 1.0f - (Exact)t->moved;
        const float x = kept((Exact)t->moved * t->place_to[0]), y = kept((Exact)t->moved * t->place_to[1]);
        const float from_x = kept(left * t->place_from[0]), from_y = kept(left * t->place_from[1]), from_z = kept(left * t->place_from[2]);
        t->place[2] = (float)(from_z + (Exact)t->moved * t->place_to[2]);
        t->place[0] = (float)((Exact)from_x + x), t->place[1] = (float)((Exact)from_y + y);
    }
    copy3(t->own[3], t->place);
    ((void(__thiscall *)(Matrix *, const float *))0xbee460)(&t->own, t->turn);
    t->flags |= 0x100;
}
volatile long g_things_moved;
void __fastcall place_all(uint8_t *self) {
    g_things_moved++;
    for (MovingThing *t = (*at<MovingThing **>(self, 0x10))->next; t; t = t->next) {
        if (t->flags & 0x22) continue;
        if (t->flags & 8) move(t);
        const Matrix &by = *(const Matrix *)(t->hangs_from + 0xc0);
        static const char *const kPlaced[4][4] = {{"201", "012", "021", "102"}, {"201", "102", "210", "012"}, {"201", "102", "210", "012"}, {"201", "102", "210", "012"}};
        static const char *const kBone[4][4] = {{"0321", "2130", "3012", "2301"}, {"1032", "0321", "1032", "1032"}, {"1032", "0321", "1320", "1032"}, {"1032", "0321", "1230", "0132"}};
        Matrix m;
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++) {
                const char *o = kPlaced[r][c];
                auto part = [&](int k) { return (Exact)t->own[r][o[k] - '0'] * by[o[k] - '0'][c]; };
                m[r][c] = kept(part(0) + part(1) + part(2) + (r == 3 ? (Exact)by[3][c] : (Exact)by[3][c] * 0.0f));
            }
        for (int k = 0; k < 16; k++) t->placed[k / 4][k % 4] = m[k / 4][k % 4];
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++) m[r][c] = kept(row_by_column(t->rest[r], t->placed, c, kBone[r][c]));
        for (int k = 0; k < 16; k++) (*t->bone)[k / 4][k % 4] = m[k / 4][k % 4];
    }
}
const uint8_t place_all_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x18, 0x01, 0x00, 0x00};
REWRITE("Moving::PlaceAll", 0xc27d80, place_all_original, place_all, &g_things_moved);

// ---- Mesh::SortThreeWays: a mesh's triangles listed three times, sorted along x, y and z, so that they can be drawn back to
// front from any side. ----
struct SortedTriangle {
    uint32_t corner[3];
    uint32_t unknown;
    float facing[4];           // (the fourth unused)
};
struct MeshToSort {
    uint8_t unknown[0x18];
    int32_t corner_count, index_count;
    const uint8_t *corners;    // +0x20: 0x24 bytes each
    uint32_t *indices;         // room for three times as many
};
const uint32_t kUnset = 0x7f7fffff;   // (what the game fills a spare fourth number with)

volatile long g_meshes_sorted;
void __fastcall sort_three_ways(MeshToSort *mesh) {
    g_meshes_sorted++;
    auto take = [](uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(size); };
    auto give_back = [](void *p) { ((void(__cdecl *)(void *))0xbce010)(p); };
    Spot *at = (Spot *)take(sizeof(Spot) * mesh->corner_count);
    for (int32_t k = 0; k < mesh->corner_count; k++) {
        copy3(at[k], (const float *)(mesh->corners + 0x24 * k));
        ((uint32_t *)at[k])[3] = kUnset;
    }
    const int32_t count = mesh->index_count / 3;
    SortedTriangle *triangles = (SortedTriangle *)take(sizeof(SortedTriangle) * count);
    for (int32_t k = 0; k < count; k++) {
        SortedTriangle &t = triangles[k];
        for (int n = 0; n < 3; n++) t.corner[n] = mesh->indices[3 * k + n];
        const float *a = at[t.corner[0]], *b = at[t.corner[1]], *c = at[t.corner[2]];
        const float bx = kept((Exact)b[0] - a[0]), bz = kept((Exact)b[2] - a[2]), cx = kept((Exact)c[0] - a[0]), cy = kept((Exact)c[1] - a[1]);
        const Exact by = (Exact)b[1] - a[1], cz = (Exact)c[2] - a[2];
        t.facing[0] = (float)(cz * by - (Exact)cy * bz);
        t.facing[1] = (float)((Exact)bz * cx - (Exact)kept(cz) * bx);
        t.facing[2] = (float)((Exact)cy * bx - by * cx);
        ((uint32_t *)t.facing)[3] = kUnset;
    }
    uint32_t *to = mesh->indices;
    for (int way = 0; way < 3; way++) {
        Spot along = {};
        along[way] = 1;
        ((void(__fastcall *)(int32_t, SortedTriangle *, const Spot *, const float *))0xcdf690)(count, triangles, at, along);
        for (int32_t k = 0; k < count; k++)
            for (int n = 0; n < 3; n++) *to++ = triangles[k].corner[n];
    }
    give_back(triangles), give_back(at);
}
const uint8_t sort_three_ways_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53};
REWRITE("Mesh::SortThreeWays", 0xcdfed0, sort_three_ways_original, sort_three_ways, &g_meshes_sorted);

// ---- Ground::SmoothHeights: each corner of each cell of part of a patch, at the mean height of the corners that meet
// there. ----
struct HeightCell {
    float height[4];           // 0 and 1 along one side, 2 and 3 along the other
    uint32_t unknown[2];
};
struct HeightPatch {
    uint32_t unknown;
    uint8_t across, down;      // +0x4
    uint8_t unknown_6[0x1e];
    const HeightCell *cells;   // +0x24
};
struct HeightsWanted {
    const HeightPatch *patch;
    uint8_t first_x, first_y, last_x, last_y;   // +0x4
    float (*to)[4];
};
volatile long g_heights;
void __stdcall smooth_heights(const HeightsWanted *w) {
    g_heights++;
    const HeightPatch *p = w->patch;
    float(*to)[4] = w->to;
    for (int y = w->first_y; y <= w->last_y; y++)
        for (int x = w->first_x; x <= w->last_x; x++, to++) {
            float sum[4], share[4];
            const float *own = p->cells[p->across * y + x].height;
            for (int k = 0; k < 4; k++) sum[k] = kept((Exact)own[k ^ 1] + own[k] + own[k ^ 2]), share[k] = 3.0f;
            const bool left = x > 0, right = x < p->across - 1, up = y > 0, below = y < p->down - 1;
            // three of a cell nearby's corners: the one that meets this one's, and the two next to it
            auto add = [&](int k, int by_x, int by_y, int a, int b, int c) {
                const float *h = p->cells[p->across * (y + by_y) + x + by_x].height;
                sum[k] = kept((Exact)h[a] + sum[k] + h[b] + h[c]), share[k] = kept((Exact)share[k] + 3.0f);
            };
            if (left) add(0, -1, 0, 1, 0, 3), add(2, -1, 0, 3, 2, 1);
            if (right) add(1, 1, 0, 0, 1, 2), add(3, 1, 0, 0, 2, 3);
            if (up) add(0, 0, -1, 2, 0, 3), add(1, 0, -1, 2, 3, 1);
            if (below) add(2, 0, 1, 0, 2, 1), add(3, 0, 1, 0, 1, 3);
            if (left && up) add(0, -1, -1, 1, 2, 3);
            if (right && up) add(1, 1, -1, 0, 2, 3);
            if (left && below) add(2, -1, 1, 0, 1, 3);
            if (right && below) add(3, 1, 1, 0, 1, 2);
            for (int k = 0; k < 4; k++) (*to)[k] = (float)((Exact)sum[k] / share[k]);
        }
}
const uint8_t smooth_heights_original[] = {0x83, 0xec, 0x38, 0x8b, 0x44, 0x24, 0x3c, 0x8b, 0x48, 0x08};
REWRITE("Ground::SmoothHeights", 0x8dc170, smooth_heights_original, smooth_heights, &g_heights);

// ---- Ground::ColourCorners: the colour of each corner of the cells from one to another, the colours of the textures there by
// how much of each there is. The ground is in tiles of 32 cells each way, each with its own corners. ----
struct GroundTile {
    uint8_t left, top, right, bottom;
    uint32_t unknown[2];
    void **corners;            // +0xc
    uint8_t unknown_10[0x24];
};
struct GroundCorner {
    uint8_t unknown[0x18];
    uint32_t colour;
};
struct ColouredGround {
    uint32_t unknown;
    uint8_t across, down;      // +0x4
    uint8_t unknown_6[0x36];
    uint8_t tiles_across;      // +0x3c
    uint8_t unknown_3d[3];
    const GroundTile *tiles;   // +0x40
    int32_t textures;          // +0x44
    uint8_t unknown_48[0xc];
    const uint8_t (*much)[4];  // +0x54: of each texture at each corner, all the cells for one and then the next
};
static_assert(sizeof(GroundTile) == 0x34 && sizeof(GroundCorner) == 0x1c && __builtin_offsetof(ColouredGround, much) == 0x54, "layout");
struct GroundTexture {
    uint8_t unknown[0xc];
    uint32_t colour;
    uint32_t unknown_10;
};

uint32_t colour_there(const ColouredGround *g, const uint8_t *much) {
    const GroundTexture *textures = *(const GroundTexture *const *)0x1311614;
    float red = 0, green = 0, blue = 0;
    for (int32_t k = 0; k < g->textures; k++, much += 4 * g->down * g->across) {
        if (!*much) continue;
        const uint32_t c = textures[(uint8_t)k].colour;
        const float share = kept((Exact)(int32_t)*much * kOver255), b = kept((Exact)(int32_t)(c & 0xff) * kOver255);
        red = kept((Exact)kept((Exact)(int32_t)(c >> 16 & 0xff) * kOver255 * share) + red);
        green = kept((Exact)(int32_t)(c >> 8 & 0xff) * kOver255 * share + green);
        blue = kept((Exact)b * share + blue);
    }
    uint32_t colour = 0xffffff00u | (uint32_t)whole((Exact)red * 255.0f);
    colour = colour << 8 | (uint32_t)whole((Exact)green * 255.0f);
    return colour << 8 | (uint32_t)whole((Exact)blue * 255.0f);
}
volatile long g_ground_colours;
void __fastcall colour_corners(const ColouredGround *g, void *, uint8_t left, uint8_t top, uint8_t right, uint8_t bottom) {
    g_ground_colours++;
    for (int ty = top >> 5; ty <= bottom >> 5; ty++)
        for (int tx = left >> 5; tx <= right >> 5; tx++) {
            const GroundTile &t = g->tiles[g->tiles_across * ty + tx];
            const int x0 = left > t.left ? left : t.left, y0 = top > t.top ? top : t.top;
            const int x1 = right < t.right ? right : t.right, y1 = bottom < t.bottom ? bottom : t.bottom;
            void **corners = ((void **(__thiscall *)(void **, uint32_t))((void **)*t.corners)[4])(t.corners, 0);
            const int row = 4 * (t.right - t.left + 1), from = (y0 - t.top) * row + (x0 - t.left) * 4;
            GroundCorner *line = ((GroundCorner * (__thiscall *)(void **, int32_t, int32_t, uint32_t))((void **)*corners)[2])(corners, from, (y1 - y0) * row + (x1 - x0 + 1) * 4, 0);
            for (int y = y0; y <= y1; y++, line += row) {
                GroundCorner *to = line;
                for (int x = x0; x <= x1; x++)
                    for (int k = 0; k < 4; k++, to++) to->colour = colour_there(g, &g->much[g->across * y + x][k]);
            }
            ((void(__thiscall *)(void **))((void **)*corners)[3])(corners);
        }
}
const uint8_t colour_corners_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x81, 0xec, 0x9c, 0x00, 0x00, 0x00};
REWRITE("Ground::ColourCorners", 0x8c2590, colour_corners_original, colour_corners, &g_ground_colours);

// ---- Device::PartOfView: the eight corners of the part of the park seen in part of the screen, the near four first. ----
volatile long g_views;
void __fastcall part_of_view(void *device, void *, Spot *to, float x0, float y0, float x1, float y1) {
    g_views++;
    enum { kGetMatrix = 0xb4 / 4, kView = 1, kOnScreen = 2 };
    Matrix screen, view;
    auto get = [device](Matrix &m, uint32_t which) {
        const uint32_t *is = ((const uint32_t *(__thiscall *)(void *, uint32_t))(*(void ***)device)[kGetMatrix])(device, which);
        for (int k = 0; k < 16; k++) ((uint32_t *)m)[k] = is[k];
    };
    auto inside_out = [](Matrix &m) { ((void(__fastcall *)(Matrix &))0xc1fc30)(m); };
    get(screen, kOnScreen), get(view, kView);
    inside_out(view);
    const float depth[2] = {kept(((-1.0f / (Exact)screen[2][2]) * screen[3][2]) * screen[2][3] + screen[3][3]),
                            kept((((Exact)screen[3][3] - screen[3][2]) / ((Exact)screen[2][2] - screen[2][3])) * screen[2][3] + screen[3][3])};
    inside_out(screen);
    for (int end = 0; end < 2; end++) {
        const float w = depth[end];
        float middle[3];
        for (int c = 0; c < 3; c++) middle[c] = kept(end ? ((Exact)screen[3][c] + screen[2][c]) * w : (Exact)screen[3][c] * w + (Exact)screen[2][c] * 0.0f);
        for (int k = 0; k < 4; k++) {
            const Exact x = (Exact)w * (k & 1 ? x1 : x0), y = (Exact)w * (k & 2 ? y1 : y0);
            float *v = to[4 * end + k];
            for (int c = 0; c < 3; c++) {
                const Exact by_x = c == 0 && k == 1 ? x : (Exact)kept(x), by_y = end == 0 && k == 0 ? (Exact)kept(y) : y;   // (where the game rounds)
                v[c] = (float)((by_x * screen[0][c] + by_y * screen[1][c]) + middle[c]);
            }
        }
    }
    for (int k = 0; k < 8; k++) {
        const Exact x = to[k][0], y = to[k][1], z = to[k][2];
        for (int c = 0; c < 3; c++)
            to[k][c] = (float)((k ? x * view[0][c] + z * view[2][c] + y * view[1][c] : z * view[2][c] + y * view[1][c] + x * view[0][c]) + view[3][c]);
    }
}
const uint8_t part_of_view_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xcc, 0x00, 0x00, 0x00};
REWRITE("Device::PartOfView", 0xbd5360, part_of_view_original, part_of_view, &g_views);

// ---- Slicer::CutOff: cuts what is above a plane off the mesh held in the game's own tables: each edge that crosses the plane
// gets a corner there, each triangle that does is cut or made into two, and the corners no longer used are dropped. ----
struct SliceCorner {
    uint32_t edges;           // how many of its edges were found
    uint8_t unknown[0x140];
    float above;              // +0x144
    uint8_t below;            // +0x148
    uint8_t unknown_149[3];
};
struct SliceEdge {
    uint32_t from, to, cut;   // cut: the corner where it crosses
    uint8_t is_cut;
    uint8_t unknown[3];
};
static_assert(sizeof(SliceCorner) == 0x14c && sizeof(SliceEdge) == 0x10, "layout");
struct Slicer {
    static int32_t &corner_count() { return *(int32_t *)0x12dffe0; }
    static int32_t &index_count() { return *(int32_t *)0x12dffe4; }
    static int32_t &edge_count() { return *(int32_t *)0x12dffe8; }
    static Spot *at() { return (Spot *)0x12dfff0; }
    static SliceCorner *corner() { return (SliceCorner *)0x111efe0; }
    static SliceEdge *edge() { return (SliceEdge *)0x1106e90; }
    static uint32_t (*triangle())[3] { return (uint32_t(*)[3])0x12c7fe0; }
    static uint32_t (*edges_of())[3] { return (uint32_t(*)[3])0x126afe0; }   // each triangle's
    static uint8_t *used() { return (uint8_t *)0x1282fe0; }
    static int32_t *now() { return (int32_t *)0x1283fe0; }                  // which each corner becomes
};
typedef Slicer S;

void cut_edges() {
    for (int32_t k = 0; k < S::edge_count(); k++) {
        SliceEdge &e = S::edge()[k];
        const SliceCorner &from = S::corner()[e.from], &to = S::corner()[e.to];
        e.is_cut = from.below != to.below;
        if (!e.is_cut) continue;
        const float *a = S::at()[e.from], *b = S::at()[e.to];
        float *cut = S::at()[S::corner_count()];
        const Exact part = from.above / ((Exact)from.above - to.above);
        const float z = kept((Exact)b[2] - a[2]), x = kept(kept((Exact)b[0] - a[0]) * part), y = kept(((Exact)b[1] - a[1]) * part);
        cut[2] = (float)(part * z + a[2]);
        cut[0] = (float)((Exact)x + a[0]), cut[1] = (float)((Exact)y + a[1]);
        e.cut = S::corner_count()++;
    }
}
void cut_triangles() {
    int32_t indices = S::index_count();
    int32_t left = indices / 3;
    uint32_t(*const t)[3] = S::triangle(), (*const edges)[3] = S::edges_of();
    if (left <= 0) return;
    for (int32_t k = 0; k < left; k++) {
        bool below[3];
        for (int n = 0; n < 3; n++) below[n] = S::corner()[t[k][n]].below != 0;
        if (!below[0] && !below[1] && !below[2]) {   // gone: the rest move up
            const int32_t last = indices / 3 - 1;
            for (int32_t n = k; n < last; n++)
                for (int c = 0; c < 3; c++) edges[n][c] = edges[n + 1][c];
            for (int32_t n = k; n < last; n++)
                for (int c = 0; c < 3; c++) t[n][c] = t[n + 1][c];
            indices -= 3, left--, k--;
            continue;
        }
        if (below[0] && below[1] && below[2]) continue;
        const SliceEdge *e[3];
        for (int n = 0; n < 3; n++) e[n] = &S::edge()[edges[k][n]];
        // the corner whose two edges are cut: on its own below (then the triangle gets smaller), or the only one above
        const int lone = !e[0]->is_cut ? 2 : e[1]->is_cut ? 1 : 0, next = (lone + 1) % 3, before = (lone + 2) % 3;
        const SliceEdge &on = *e[lone], &back = *e[before];
        if (!on.is_cut || !back.is_cut) continue;
        if (below[lone]) {
            t[k][before] = back.cut, t[k][next] = on.cut;
            continue;
        }
        uint32_t *more = (uint32_t *)t + indices;
        more[0] = t[k][before], more[1] = back.cut, more[2] = on.cut;
        t[k][lone] = on.cut;
        indices += 3;
    }
    S::index_count() = indices;
}
volatile long g_slices;
void __fastcall cut_off(const float *normal, void *, float distance) {
    g_slices++;
    for (int32_t k = 0; k < S::corner_count(); k++) S::corner()[k].edges = 0;
    S::edge_count() = 0;
    for (int32_t k = 0; k < S::index_count() / 3; k++) {
        const uint32_t a = S::triangle()[k][0], b = S::triangle()[k][1], c = S::triangle()[k][2];
        auto edge = [](uint32_t from, uint32_t to) { return ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x466970)(from, to); };
        S::edges_of()[k][0] = edge(a, b), S::edges_of()[k][1] = edge(b, c), S::edges_of()[k][2] = edge(c, a);
    }
    for (int32_t k = 0; k < S::corner_count(); k++) {
        const float *v = S::at()[k];
        const Exact x = (Exact)v[0] * normal[0], y = (Exact)v[1] * normal[1], z = (Exact)v[2] * normal[2];
        const bool x_last = k & 3 && k < (S::corner_count() & ~3);   // (the game adds up four at a time)
        const Exact above = (x_last ? (y + z) + x : (x + z) + y) + distance;
        S::corner()[k].above = (float)above, S::corner()[k].below = above < 0.0f;
    }
    cut_edges();
    cut_triangles();
    for (int32_t k = 0; k < S::corner_count(); k++) S::now()[k] = -1, S::used()[k] = 0;
    uint32_t *index = S::triangle()[0];
    for (int32_t k = 0; k < S::index_count(); k++) S::used()[index[k]] = 1;
    int32_t left = 0;
    for (int32_t k = 0; k < S::corner_count(); k++)
        if (S::used()[k]) copy3(S::at()[left], S::at()[k]), S::now()[k] = left++;
    for (int32_t k = 0; k < S::index_count(); k++) index[k] = S::now()[index[k]];
    S::corner_count() = left;
}
const uint8_t cut_off_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53};
REWRITE("Slicer::CutOff", 0x466b30, cut_off_original, cut_off, &g_slices);

// ---- Renderer::SetState: one of the renderer's own states, some of them Direct3D's and the others told to the shaders. ----
struct ShaderStates {          // at +0x1a40 of the renderer
    uint8_t unknown[0x18];
    int32_t fog_kind;          // +0x18
    uint8_t unknown_1c;
    uint8_t fades;             // +0x1d
    uint8_t lit, unlit_1f;     // +0x1e
    uint8_t fogged;            // +0x20
    uint8_t coloured[4];       // +0x21: whether each of the four colours is of use
    uint8_t flags[4];          // +0x25
    uint8_t unknown_29[3];
    uint32_t value_2c;         // +0x2c
    uint32_t unknown_30;
    uint32_t cull;             // +0x34
    uint8_t unknown_38[0x20];
    uint32_t first, end;       // +0x58: the constants changed
    float fade, rest;          // +0x60
    uint32_t unknown_68, shine;   // +0x68
    float colour[4][4];        // +0x70: what it gives out, all around, shine, and its own
    uint8_t unknown_b0[0xc0];
    uint32_t value_170, value_174;

    void changed(uint32_t from) {
        if (first > from) first = from;
        if (end < from + 1) end = from + 1;
    }
    void set_colour(int which, uint32_t c, bool with_solid) {
        for (int k = 0; k < 3; k++) colour[which][k] = (float)((Exact)(int32_t)(c >> (16 - 8 * k) & 0xff) * kOver255);
        colour[which][3] = with_solid ? (float)((Exact)(int32_t)(c >> 24) * kOver255) : 0.0f;
        changed(1 + which);
    }
};
static_assert(__builtin_offsetof(ShaderStates, first) == 0x58 && __builtin_offsetof(ShaderStates, colour) == 0x70 && __builtin_offsetof(ShaderStates, value_170) == 0x170 && __builtin_offsetof(ShaderStates, cull) == 0x34, "layout");

volatile long g_states;
void __fastcall set_state(void *renderer, void *, uint32_t which, const uint32_t *to) {
    g_states++;
    if (!to) return;
    ShaderStates *s = at<ShaderStates *>(renderer, 0x1a40);
    auto device = [&](uint32_t state) {
        void *d = at<void *>(renderer, 0x24c);
        enum { kSetRenderState = 0xe4 / 4 };
        ((uint32_t(__stdcall *)(void *, uint32_t, uint32_t))(*(void ***)d)[kSetRenderState])(d, state, *to);
    };
    const uint32_t value = *to;
    const bool any = value != 0, any_colour = (value & 0xffffff) != 0;
    switch (which) {
    // Direct3D's own
    case 0x00: return device(0x1b);
    case 0x01: return device(0x19);
    case 0x02: return device(0x18);
    case 0x03: return device(0xf);
    case 0x08: return device(0x14);
    case 0x14: return device(0x13);
    case 0x15: return device(0x3c);
    case 0x1a: return device(7);
    case 0x1b: return device(0x17);
    case 0x06: device(0x16), at<ShaderStates *>(renderer, 0x1a40)->cull = *to; return;
    case 0x0f: device(0x1d), at<ShaderStates *>(renderer, 0x1a40)->fogged |= *to != 0; return;
    // colours
    case 0x07: s->coloured[1] = any_colour, s->set_colour(0, value, true); return;
    case 0x04: s->coloured[0] = any_colour, s->set_colour(1, value, false); return;
    case 0x0e: s->coloured[3] = any_colour, s->set_colour(2, value, false); return;
    case 0x09: s->coloured[2] = any_colour, s->set_colour(3, value, false); return;
    case 0x0b: {   // how far it has faded, 0 to 1
        const float wanted = *(const float *)to, more = 0.0f >= wanted ? 0.0f : wanted;
        s->fade = 1.0f > more ? more : 1.0f;
        s->rest = (float)(1.0f - (Exact)s->fade);
        s->changed(0), s->fades = 1;
        return;
    }
    case 0x11: s->shine = value, s->changed(0); return;
    case 0x0d:
        s->fog_kind = (int32_t)value;
        if (s->fog_kind > 0 && (s->fog_kind <= 2 || s->fog_kind == 6)) s->fogged = 1;
        return;
    case 0x0a: s->lit = any; return;
    case 0x0c: s->unlit_1f = any; return;
    case 0x16: case 0x17: case 0x18: case 0x19: s->flags[which - 0x16] = any; return;
    case 0x05: s->value_170 = value; return;
    case 0x10: s->value_2c = value; return;
    case 0x1c: s->value_174 = value; return;
    }
}
const uint8_t set_state_original[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x1c};
REWRITE("Renderer::SetState", 0xc75800, set_state_original, set_state, &g_states);

// ---- Painter::DrawFrame: a window's background: one picture, or its corners and sides each from its own part of it. ----
struct FramePiece {
    float unknown[4];
    float wide, high;          // +0x10
};
struct FramePicture {
    enum : uint32_t { kPlain, kPlainToo, kNine, kEight, kAcross, kDown };
    uint32_t kind;
    void *picture;
    uint32_t unknown;
    const struct {
        uint32_t unknown;
        const FramePiece *piece;
    } *pieces;
};
struct Area {
    float left, low, right, high;
};
volatile long g_frames;
void __fastcall draw_frame(void *painter, void *, const Area *all, const FramePicture *f, uint32_t colour, uint32_t how) {
    g_frames++;
    if (f->kind > FramePicture::kDown) return;
    auto piece = [&](int k) -> const FramePiece & { return f->pieces->piece[k]; };
    auto draw = [&](int k, const Area &where) { ((void(__thiscall *)(void *, const Area *, void *, const FramePiece *, uint32_t, uint32_t))0x6950b0)(painter, &where, f->picture, &piece(k), colour, how); };
    auto past = [](float a, float b) { return (float)((Exact)a + b); };
    auto short_of = [](float a, float b) { return (float)((Exact)a - b); };
    const Area &a = *all;
    if (f->kind == FramePicture::kPlain || f->kind == FramePicture::kPlainToo) {
        ((void(__thiscall *)(void *, const Area *, void *, const FramePiece *, uint32_t, uint32_t))0x6950b0)(painter, all, f->picture, &piece(0), colour, how);
    } else if (f->kind == FramePicture::kAcross) {   // left end, middle, right end
        draw(0, {a.left, a.low, past(a.left, piece(0).wide), a.high});
        draw(1, {past(a.left, piece(0).wide), a.low, short_of(a.right, piece(2).wide), a.high});
        draw(2, {short_of(a.right, piece(2).wide), a.low, a.right, a.high});
    } else if (f->kind == FramePicture::kDown) {   // top, middle, bottom
        draw(0, {a.left, short_of(a.high, piece(0).high), a.right, a.high});
        draw(1, {a.left, past(a.low, piece(2).high), a.right, short_of(a.high, piece(0).high)});
        draw(2, {a.left, a.low, a.right, past(a.low, piece(2).high)});
    } else {   // along the top, the sides, along the bottom, and the middle
        draw(0, {a.left, short_of(a.high, piece(0).high), past(a.left, piece(0).wide), a.high});
        draw(1, {past(a.left, piece(0).wide), short_of(a.high, piece(1).high), short_of(a.right, piece(2).wide), a.high});
        draw(2, {short_of(a.right, piece(2).wide), short_of(a.high, piece(2).high), a.right, a.high});
        draw(3, {a.left, past(a.low, piece(5).high), past(a.left, piece(3).wide), short_of(a.high, piece(0).high)});
        draw(4, {short_of(a.right, piece(4).wide), past(a.low, piece(7).high), a.right, short_of(a.high, piece(2).high)});
        draw(5, {a.left, a.low, past(a.left, piece(5).wide), past(a.low, piece(5).high)});
        draw(6, {past(a.left, piece(5).wide), a.low, short_of(a.right, piece(7).wide), past(a.low, piece(6).high)});
        draw(7, {short_of(a.right, piece(7).wide), a.low, a.right, past(a.low, piece(7).high)});
        if (f->kind == FramePicture::kNine)
            draw(8, {past(a.left, piece(3).wide), past(a.low, piece(6).high), short_of(a.right, piece(4).wide), short_of(a.high, piece(1).high)});
    }
}
const uint8_t draw_frame_original[] = {0x83, 0xec, 0x10, 0x53, 0x56, 0x8b, 0x74, 0x24, 0x20, 0x8b, 0x06};
REWRITE("Painter::DrawFrame", 0x6957f0, draw_frame_original, draw_frame, &g_frames);
}   // namespace
