// The renderer's queue of things to draw, and the walls where the ground steps.
#include "shader_matrices.h"

namespace {
struct Shared {   // (the game's shared objects)
    void **table;
    int16_t users;
};

// ---- Renderer::DrawQueued: draws what has been put aside, in lists by the order to draw them in, setting the material, the
// matrices and the lights only where the next thing's differ from the last's. ----
struct Material {
    uint32_t tint;             // blue, green, red from the bottom
    uint32_t solid;            // +0x4: a float, only copied
    uint32_t states[2];        // +0x8: two of Direct3D's render states
    uint32_t unknown_10[3];
    uint32_t wraps[8];         // +0x1c: and eight more, one for each picture
    uint32_t unknown_3c;
    uint32_t glint;            // +0x40
};
static_assert(__builtin_offsetof(Material, wraps) == 0x1c && __builtin_offsetof(Material, glint) == 0x40, "layout");
struct Light {
    uint32_t kind;             // 1: at a place, else from far off
    uint32_t colours[3][4];    // +0x4: three, each with its first word unused here
    uint32_t unknown_34[3];
    float at[4], towards[4];   // +0x40
    float reach;               // +0x60
    uint32_t unknown_64;
    uint32_t fades[3];         // +0x68
    uint32_t unknown_74[3];
    uint8_t on;                // +0x80
    uint8_t unknown_81[0xf];
};
static_assert(sizeof(Light) == 0x90 && __builtin_offsetof(Light, at) == 0x40 && __builtin_offsetof(Light, fades) == 0x68 && __builtin_offsetof(Light, on) == 0x80, "layout");
struct Lights {
    uint32_t count;
    uint32_t unknown[3];
    Light light[1];            // +0x10
};
struct Queued {
    uint32_t unknown[3];
    Shared *shape;             // +0xc
    const Material *material;
    const Lights *lights;
    const SeenFrom *from;
    uint32_t textures;         // +0x1c
};
struct QueueNode {             // the last one of a list has no next
    QueueNode *next, *previous;
    Queued *what;
};
struct Queue {                 // a list whose first and last nodes are in it
    QueueNode *first, *unknown;
    uint32_t unknown_8;
    QueueNode *end, *last;     // +0xc
};
struct LightConstants {        // what the shader is told of one
    uint32_t colours[3][4];    // (the last of each 0)
    uint32_t fades[3];         // +0x30
    float reach;               // +0x3c: squared
    float at[4], towards[4];   // +0x40: as the eye has them
};
static_assert(sizeof(LightConstants) == 0x60, "layout");

template <class T> T &at(void *object, uint32_t offset) { return *(T *)((uint8_t *)object + offset); }

struct Renderer : ShaderConstants {
    enum : uint32_t {
        kDevice = 0x24c, kFrame = 0x474, kQueueing = 0x4c1, kDrawing = 0x4c2, kTexturesChanged = 0x4e8, kTextures = 0x4ec,
        kMaterialIs = 0x67c, kFromIs = 0x680, kLightsAre = 0x684, kQueued = 0x19f0, kQueues = 0x1a60, kQueueCount = 0x1a64,
        kTint = 0x1a90, kGlint = 0x1aac, kLight = 0x1ad0, kLightCount = 0x20d4, kLightKind = 0x20d8, kLightUses = 0x20e8
    };
    // a state of the device, set only when it isn't what it was last set to
    void state(uint32_t which, uint32_t kept_at, uint32_t value) {
        if (value == at<uint32_t>(this, kept_at)) return;
        void *device = at<void *>(this, kDevice);
        enum { kSetRenderState = 0xe4 / 4 };
        ((uint32_t(__stdcall *)(void *, uint32_t, uint32_t))(*(void ***)device)[kSetRenderState])(device, which, value);
        at<uint32_t>(this, kept_at) = value;
    }
    void set_material(const Material *m) {
        at<int32_t>(this, kMaterialIs) = -1;
        changed = 1;
        float *tint = &at<float>(this, kTint);
        for (int k = 0; k < 3; k++) tint[k] = (float)((Exact)(int32_t)(m->tint >> (16 - 8 * k) & 0xff) * 0.003921569f);
        at<uint32_t>(this, kTint + 0xc) = m->solid;
        at<uint8_t>(this, kTexturesChanged) = 1;
        state(8, 0x414, m->states[0]), state(0x9a, 0x410, m->states[1]);
        for (uint32_t k = 0; k < 8; k++) state(0x34 + k, 0x428 + 4 * k, m->wraps[k]);
        at<uint32_t>(this, kGlint) = m->glint;
        changed_from(2, 3);
    }
    // A place, or a direction (which doesn't move with the view), as the eye has it. Only the order of the sums differs
    // between lights that are new and ones only seen from elsewhere.
    static void see(float *to, const float *v, const Matrix &view, bool place, bool is_new) {
        for (int c = 0; c < 4; c++) {
            const Exact x = (Exact)v[0] * view[0][c], y = (Exact)v[1] * view[1][c], z = (Exact)v[2] * view[2][c];
            const Exact by = place ? (Exact)view[3][c] : (Exact)view[3][c] * 0.0f;
            if (is_new && c) to[c] = (float)((x + z) + y + by);
            else if (is_new && !place) to[c] = (float)((z + y) + by + x);
            else to[c] = (float)((z + y) + x + by);
        }
    }
    LightConstants *light(uint32_t k) { return &at<LightConstants>(this, kLight + sizeof(LightConstants) * k); }
    void set_lights(const Lights *l, const SeenFrom *from, bool are_new) {
        at<int32_t>(this, kLightsAre) = -1;
        if (are_new) changed = 1;
        for (uint32_t k = 0; k < l->count; k++) {
            const Light &in = l->light[k];
            uint32_t &kind = at<uint32_t>(this, kLightKind + 4 * k);
            if (!in.on) {
                kind = 0;
                continue;
            }
            LightConstants *to = light(k);
            if (are_new) {
                for (int part = 0; part < 3; part++) {
                    const uint32_t *colour = &in.colours[part][1];
                    for (int n = 0; n < 3; n++) to->colours[part][n] = colour[n];
                    to->colours[part][3] = 0;
                    const float *value = (const float *)colour;
                    const bool black = value[0] == 0.0f && value[1] == 0.0f && value[2] == 0.0f;
                    const uint32_t flag = part == 0 ? 4 : part == 1 ? 8 : 0;   // whether each is of use
                    at<uint8_t>(this, kLightUses + flag + k) = !black;
                }
                kind = in.kind;
                if (in.kind == 1) {
                    for (int n = 0; n < 3; n++) to->fades[n] = in.fades[n];
                    to->reach = (float)((Exact)in.reach * in.reach);
                }
            }
            if (in.kind == 1) see(to->at, in.at, from->view, true, are_new);
            see(to->towards, in.towards, from->view, false, are_new);
            changed_from(6 * k + (are_new ? 6 : 10), 6 * k + 12);
        }
        at<uint32_t>(this, kLightCount) = l->count;
    }
    void set_textures(uint32_t textures) {
        if (at<uint32_t>(this, kTextures) == textures) return;
        at<uint32_t>(this, kTextures) = textures;
        at<uint8_t>(this, kTexturesChanged) = 1;
    }
    void set_from(const SeenFrom *from, const SumOrders &orders) {
        at<int32_t>(this, kFromIs) = -1;
        set_seen(this, from, orders);
        set_other(this, from);
        changed = 1;
    }
    void draw_shape(Shared *shape, const Material *material, const SeenFrom *from, const Lights *lights) {
        ((void(__thiscall *)(Renderer *, Shared *, const Material *, const SeenFrom *, const Lights *))0xc8ba70)(this, shape, material, from, lights);
    }
    void draw_queued();
    void draw_list(int32_t pass, const Matrix &view, const Matrix &other, Queue *queue);
};
// a thing that was queued has been drawn
void done_with(Shared *shape) {
    if (--shape->users == 0) ((void(__thiscall *)(Shared *))shape->table[1])(shape);
}
void empty(Queue *queue) {
    queue->unknown = nullptr;
    queue->first = (QueueNode *)&queue->end;
    queue->last = (QueueNode *)queue;
    queue->end = nullptr;
}
const SumOrders kQueueOrders = {
    {{"3210", "2013", "3102", "0231"}, {"1032", "0321", "1032", "1032"}, {"1032", "0321", "1320", "1032"}, {"1032", "0321", "1230", "0132"}},
    {{"2103", "3120", "1320", "2013"}, {"1230", "1032", "2301", "3210"}, {"1230", "1032", "3201", "1320"}, {"1230", "1032", "3201", "1320"}},
    {{"3102", "3102", "3102", "3102"}, {"3210", "3210", "3210", "3210"}}};

volatile long g_queues_drawn;
void Renderer::draw_queued() {
    if (!at<uint8_t>(this, kQueueing)) return;
    const uint32_t textures = at<uint32_t>(this, kTextures);
    at<uint8_t>(this, kDrawing) = 1;
    const Material *material = nullptr;
    const SeenFrom *from = nullptr;
    const Lights *lights = nullptr;
    for (int32_t k = 0; k < at<int32_t>(this, kQueueCount); k++) {
        const QueueNode *node = at<Queue **>(this, kQueues)[k]->first;
        for (; node && node->next; node = node->next) {
            const Queued *q = node->what;
            if (q->material != material) set_material(q->material);
            if (q->from != from) set_from(q->from, kQueueOrders);
            if (q->lights != lights) set_lights(q->lights, q->from, true);
            else if (q->from != from) set_lights(q->lights, q->from, false);
            set_textures(q->textures);
            material = q->material, from = q->from, lights = q->lights;
            draw_shape(q->shape, material, from, lights);
            done_with(q->shape);
        }
        empty(at<Queue **>(this, kQueues)[k]);
    }
    ((void(__thiscall *)(void *, Renderer *))0xc9d280)(at<void *>(this, kFrame), this);
    set_textures(textures);
    ((void(__thiscall *)(Renderer *))0xc05d20)(this);
    for (int k = 0; k < 3; k++) at<uint32_t>(this, kQueued + 4 * k) = 0;
    at<uint8_t>(this, kDrawing) = 0;
}
void __fastcall draw_queued(Renderer *r) {
    g_queues_drawn++;
    r->draw_queued();
}
const uint8_t draw_queued_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x02, 0x00, 0x00};
REWRITE("Renderer::DrawQueued", 0xc8c160, draw_queued_original, draw_queued, &g_queues_drawn);

// ---- Renderer::DrawList: draws what is in one list, all of it seen from one place, with an effect for the pass that is found
// by a number of each thing's; and empties it. ----
const SumOrders kListOrders = {
    {{"2103", "3120", "2031", "1032"}, {"2031", "1320", "1320", "3210"}, {"2031", "1320", "1320", "3210"}, {"2031", "2130", "1302", "3210"}},
    {{"2130", "3102", "0132", "2130"}, {"1230", "1032", "2301", "3210"}, {"1230", "1032", "3201", "1320"}, {"1230", "1032", "3201", "1320"}},
    {{"2310", "0231", "2301", "2310"}, {"3210", "0321", "3201", "3210"}}};
struct Listed {
    uint32_t unknown[3];
    Shared *shape;             // +0xc
    SeenFrom *from;
    uint32_t effect;           // +0x14
};
struct EffectKey {   // what an effect is found by: the thing's own number for it and the pass
    uint32_t words[3];
    EffectKey(const uint32_t &effect, const uint32_t &pass) {
        const char unused = 0, *const u = &unused;
        typedef const char *U;
        typedef void(__thiscall * Make)(EffectKey *, const uint32_t *, const uint32_t *, U, U, U, U, U, U, U, U, U, U, U, U, U, U);
        ((Make)0xc73150)(this, &effect, &pass, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    }
};

volatile long g_lists_drawn;
void Renderer::draw_list(int32_t pass, const Matrix &view, const Matrix &other, Queue *queue) {
    enum : uint32_t { kPass = 0x69c, kMaterial = 0x688, kPassLights = 0x17a0, kEffects = 0x500 };
    const uint32_t pass_before = at<uint32_t>(this, kPass);
    at<uint32_t>(this, kPass) = 1u << (pass & 31);
    SeenFrom *from = nullptr;
    for (const QueueNode *node = queue->first; node && node->next; node = node->next) {
        const Listed *q = (const Listed *)node->what;
        if (q->from != from) {
            from = q->from;
            for (int k = 0; k < 16; k++) ((uint32_t *)from->view)[k] = ((const uint32_t *)view)[k];
            for (int k = 0; k < 16; k++) ((uint32_t *)from->other)[k] = ((const uint32_t *)other)[k];
            set_from(from, kListOrders);
        }
        const uint32_t effect = q->effect, this_pass = at<uint32_t>(this, kPass);
        const EffectKey key(effect, this_pass);
        enum { kUseEffect = 0xb0 / 4 };
        ((void(__thiscall *)(Renderer *, void *, const EffectKey *))(*(void ***)this)[kUseEffect])(this, at<void *>(this, kEffects), &key);
        draw_shape(q->shape, &at<Material>(this, kMaterial), from, &at<Lights>(this, kPassLights));
        done_with(q->shape);
    }
    empty(queue);
    at<uint32_t>(this, kPass) = pass_before;
}
void __fastcall draw_list(Renderer *r, void *, int32_t pass, const Matrix &view, const Matrix &other, Queue *queue) {
    g_lists_drawn++;
    r->draw_list(pass, view, other, queue);
}
const uint8_t draw_list_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x01, 0x00, 0x00};
REWRITE("Renderer::DrawList", 0xc8da50, draw_list_original, draw_list, &g_lists_drawn);

// ---- TerrainPatch::MakeWalls: where the ground steps down from one cell along the edge of a patch to the next, a triangle
// closes the gap; all those of one texture go in one buffer. ----
struct GroundCell {
    float height[4];          // its corners: 0 and 1 across one side, 2 and 3 across the other
    uint8_t unknown;
    uint8_t wall;             // +0x11: the texture of its walls
    uint8_t unknown_12[6];
};
struct PatchCells {
    uint32_t unknown;
    uint8_t across, down;     // +0x4: how many cells each way (two or more)
    uint8_t unknown_6[6];
    float corner_x, corner_z; // +0xc
    uint8_t unknown_14[0x10];
    const GroundCell *cells;  // +0x24
};
struct PatchEdge {
    uint8_t unknown[0x14];
    const float (*corners)[4];
};
struct TerrainPatch {
    const PatchCells *cells;
    uint32_t unknown_4;
    const PatchEdge *edge;        // +0x8: the corners between the cells, going round
    uint32_t unknown_c[3];
    const float (*drawn)[4];      // +0x18: both corners of each cell, going round
    uint32_t unknown_1c[3];
    Shared **walls;               // +0x28: one for each texture
};
struct WallTexture {
    uint32_t unknown;
    float wide, high;
    uint32_t unknown_c[2];
};
struct WallCorner {
    float at[3], normal[3], picture[2];
};
static_assert(sizeof(GroundCell) == 0x18 && __builtin_offsetof(PatchCells, cells) == 0x24 && __builtin_offsetof(TerrainPatch, walls) == 0x28, "layout");

// Going round the patch: the four sides in turn, each from its first cell to its last (so a corner cell comes twice). On
// each, the corner a cell has in common with the next one, and the one with the last.
struct EdgeSide {
    int ahead, behind;        // which corner
    int faces_x, faces_z;     // which way a wall down to the next cell faces (one down to the last faces the other way)
};
const EdgeSide kEdgeSides[4] = {{1, 0, 1, 0}, {3, 1, 0, 1}, {2, 3, -1, 0}, {0, 2, 0, -1}};
template <class FOUND> void each_step(const PatchCells *p, FOUND found) {
    const int across = p->across, down = p->down;
    const int first[4] = {0, across - 1, across * down - 1, across * (down - 1)}, step[4] = {1, across, -1, -across};
    int corner = 0;   // how many cells round
    for (int side = 0; side < 4; side++) {
        const EdgeSide &s = kEdgeSides[side];
        const int last = (side & 1 ? down : across) - 1;
        const GroundCell *cell = p->cells + first[side];
        for (int k = 0; k <= last; k++, cell += step[side], corner++) {
            if (k < last && cell->height[s.ahead] > cell[step[side]].height[s.behind]) found(cell, side, corner, true);
            if (k > 0 && cell->height[s.behind] > cell[-step[side]].height[s.ahead]) found(cell, side, corner, false);
        }
    }
}

volatile long g_walls;
void __fastcall make_walls(TerrainPatch *patch) {
    g_walls++;
    const int32_t count = *(const int32_t *)0x1311620;   // of textures
    int32_t *counts = ((int32_t * (__cdecl *)(uint32_t))0xbcdfd0)(4 * count);
    for (int32_t k = 0; k < count; k++) counts[k] = 0;
    const PatchCells *cells = patch->cells;
    // A mistake of the game's: the last wall of the third side is counted for the texture of the first side's first cell. When
    // the two cells' differ, one buffer has three corners too many and the other too few (or isn't made at all).
    const int miscounted = 2 * cells->across + cells->down - 1;
    each_step(cells, [&](const GroundCell *cell, int, int corner, bool ahead) { counts[corner == miscounted && !ahead ? cells->cells->wall : cell->wall]++; });
    for (int32_t k = 0; k < count; k++) {
        if (Shared *old = patch->walls[k]) {
            if (--old->users == 0) ((void(__thiscall *)(Shared *))old->table[1])(old);
            patch->walls[k] = nullptr;
        }
        if (!counts[k]) continue;
        const float x0 = patch->cells->corner_x, z0 = patch->cells->corner_z;
        const WallTexture texture = (*(const WallTexture *const *)0x131161c)[(uint8_t)k];
        const float(*drawn)[4] = patch->drawn, (*edge)[4] = patch->edge->corners;
        enum { kCornerKind = 0x1005, kTriangles = 3 };
        Shared *buffer = ((Shared * (__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)(counts[k] * 3, kCornerKind, 0);
        const uint32_t corners = ((const uint32_t *)buffer)[4];
        WallCorner *to = ((WallCorner * (__thiscall *)(Shared *, uint32_t, uint32_t, uint32_t)) buffer->table[2])(buffer, 0, corners, 0);
        each_step(patch->cells, [&](const GroundCell *cell, int side, int corner, bool ahead) {
            if (cell->wall != k) return;
            const int turn = ahead ? 1 : -1, faces_x = turn * kEdgeSides[side].faces_x, faces_z = turn * kEdgeSides[side].faces_z;
            const int near_one = ahead ? 2 * corner + 1 : 2 * corner - 1;
            const float *const three[3] = {drawn[near_one], drawn[near_one + 1], edge[ahead ? corner + 1 : corner]};
            for (const float *v : three) {
                for (int n = 0; n < 3; n++) ((uint32_t *)to->at)[n] = ((const uint32_t *)v)[n];
                to->normal[0] = (float)faces_x, to->normal[1] = 0, to->normal[2] = (float)faces_z;
                // the picture goes along the wall, whichever way it faces, and up it
                const Exact along = faces_x > 0 ? (Exact)v[2] - z0 : faces_x < 0 ? (Exact)z0 - v[2] : faces_z > 0 ? (Exact)x0 - v[0] : (Exact)v[0] - x0;
                to->picture[0] = (float)(along * texture.wide), to->picture[1] = (float)((Exact)texture.high * v[1]);
                to++;
            }
        });
        ((void(__thiscall *)(Shared *))buffer->table[3])(buffer);
        typedef Shared *(__fastcall *MakePrimitive)(int32_t, Shared *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
        patch->walls[k] = ((MakePrimitive)0xbe8fe0)(kTriangles, buffer, 0, 0x40000000, 0, 0, 0, 0, 0, 0);
        if (--buffer->users == 0) ((void(__thiscall *)(Shared *, uint32_t))buffer->table[0])(buffer, 1);
    }
    ((void(__cdecl *)(void *))0xbce010)(counts);
}
const uint8_t make_walls_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53};
REWRITE("TerrainPatch::MakeWalls", 0x8f4df0, make_walls_original, make_walls, &g_walls);
}   // namespace
