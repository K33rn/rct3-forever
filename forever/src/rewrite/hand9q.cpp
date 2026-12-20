// The flat mesh of the water, cut to its shore; the matrices of a thing's lit parts; and two boxes.
#include "shader_matrices.h"

namespace {
struct Shared {   // (the game's shared objects)
    void **table;
    int16_t users;
};

// ---- Water::MakeMesh: the ground's triangles that are under water, each at its own level; one that the shore crosses is cut
// there. Corners and cuts are shared between the triangles that meet at them. ----
struct Ground {
    float x, y, z;
    uint32_t unknown;
};
struct ShoreEdge {
    uint32_t unknown[3];
    uint16_t corner;          // +0xc: of the mesh, where the shore crosses it
    uint16_t unknown_e;
};
struct WetTriangle {
    uint16_t corner[3];
    uint16_t unknown_6;
    uint16_t level_number;    // +0x8: or 0xffff
    uint8_t flags;            // +0xa: 1 for wet, then 2, 4 and 8 for each corner under water
    uint8_t unknown_b;
    float level;              // +0xc
};
struct Level {                // how many triangles are at each
    int32_t triangles;
    uint32_t height;
};
struct Water {
    const Ground *ground;
    int32_t ground_count;
    ShoreEdge *edges;         // +0x8
    int32_t unknown_c, edge_count;
    const WetTriangle *triangles;   // +0x14
    int32_t unknown_18, triangle_count;
    uint32_t unknown_20[2];
    uint16_t *corner_of;      // +0x28: which corner of the mesh each one of the ground is
    uint32_t unknown_2c;
    Shared *drawn;            // +0x30: what was made of the mesh before
    uint32_t unknown_34[6];
    Shared *indices;          // +0x4c
    Ground *corners;          // +0x50
    int32_t corner_count;
    uint32_t unknown_58;
    Level *levels;            // +0x5c
    int32_t level_count;
};
static_assert(sizeof(WetTriangle) == 0x10 && __builtin_offsetof(Water, corner_of) == 0x28 && __builtin_offsetof(Water, indices) == 0x4c && __builtin_offsetof(Water, level_count) == 0x60, "layout");

// Which corners of a triangle are kept, in the order they are numbered, and the odd one out: the one kept or the one cut off.
// The two edges from that one to the others are where the shore crosses.
struct Cut {
    int kept_count, kept[3];
    int odd, other[2];
};
const Cut *cut_of(uint8_t flags) {
    static const Cut kCuts[8] = {{},
                                 {1, {0}, 0, {1, 2}},
                                 {1, {1}, 1, {0, 2}},
                                 {2, {0, 1}, 2, {0, 1}},
                                 {1, {2}, 2, {0, 1}},
                                 {2, {2, 0}, 1, {0, 2}},
                                 {2, {1, 2}, 0, {1, 2}},
                                 {3, {0, 1, 2}, -1, {}}};
    const Cut *cut = &kCuts[flags >> 1 & 7];
    return flags & 1 && cut->kept_count ? cut : nullptr;
}
ShoreEdge &edge_between(Water *w, uint16_t from, uint16_t to) {
    return w->edges[((uint16_t(__thiscall *)(Water *, uint32_t, uint32_t))0x95a570)(w, from, to)];
}

enum { kNoCorner = 0xffff };
// Counts the triangles at each level, and numbers the corners of the mesh; how many corners and triangles it has.
void number_corners(Water *w, int32_t *corners, int32_t *triangles) {
    for (int32_t k = 0; k < w->triangle_count; k++) {
        const WetTriangle &t = w->triangles[k];
        if (!(t.flags & 1)) continue;
        if (t.level_number != 0xffff) {
            const int32_t had = w->level_count, room = (t.level_number + 4) & ~3;
            if (t.level_number >= had) {
                ((void(__thiscall *)(Level **, int32_t))0x95a210)(&w->levels, room);
                for (int32_t n = had; n < room; n++) w->levels[n].triangles = 0;
            }
            w->levels[t.level_number].triangles++;
            w->levels[t.level_number].height = *(const uint32_t *)&t.level;
        }
        const Cut *cut = cut_of(t.flags);
        if (!cut) continue;
        auto number = [&](uint16_t &corner) {
            if (corner == kNoCorner) corner = (uint16_t)(*corners)++;
        };
        for (int n = 0; n < cut->kept_count; n++) number(w->corner_of[t.corner[cut->kept[n]]]);
        if (cut->odd >= 0)
            for (int n = 0; n < 2; n++) number(edge_between(w, t.corner[cut->odd], t.corner[cut->other[n]]).corner);
        *triangles += cut->kept_count == 2 ? 2 : 1;
    }
}
// Places each corner the first time it comes up (they come in the order they were numbered), and fills in the triangles.
void fill_mesh(const Water *water, uint16_t *index) {
    Water *w = const_cast<Water *>(water);
    Ground *to = w->corners;
    int32_t next = 0;
    for (int32_t k = 0; k < w->triangle_count; k++) {
        const WetTriangle &t = w->triangles[k];
        const Cut *cut = cut_of(t.flags);
        if (!cut) continue;
        uint16_t kept_at[3], cut_at[2];
        const uint32_t level = *(const uint32_t *)&t.level;
        for (int n = 0; n < cut->kept_count; n++) {
            const uint16_t corner = t.corner[cut->kept[n]];
            kept_at[n] = w->corner_of[corner];
            if (kept_at[n] != next) continue;
            const uint32_t *from = (const uint32_t *)&w->ground[corner];
            ((uint32_t *)to)[0] = from[0], ((uint32_t *)to)[1] = level, ((uint32_t *)to)[2] = from[2];
            to++, next++;
        }
        if (cut->odd >= 0)
            for (int n = 0; n < 2; n++) {
                const uint16_t from = t.corner[cut->odd], other = t.corner[cut->other[n]];
                cut_at[n] = edge_between(w, from, other).corner;
                if (cut_at[n] != next) continue;
                const Ground &a = w->ground[from], &b = w->ground[other];
                const Exact part = ((Exact)t.level - a.y) / ((Exact)b.y - a.y);
                const float deep = kept((Exact)b.z - a.z);
                to->x = (float)(((Exact)b.x - a.x) * part + a.x);
                ((uint32_t *)to)[1] = level;
                to->z = (float)(deep * part + a.z);
                to++, next++;
            }
        auto triangle = [&](uint16_t a, uint16_t b, uint16_t c) { index[0] = a, index[1] = b, index[2] = c, index += 3; };
        if (cut->kept_count == 3) triangle(kept_at[0], kept_at[1], kept_at[2]);
        else if (cut->kept_count == 1) {   // (the middle one's cuts go round the other way)
            const bool turned = cut->odd == 1;
            triangle(kept_at[0], cut_at[turned], cut_at[!turned]);
        } else {
            const bool turned = cut->odd == 1;
            const uint16_t first = kept_at[turned], second = kept_at[!turned];
            triangle(first, second, cut_at[0]), triangle(cut_at[0], second, cut_at[1]);
        }
    }
}

void drop_indices(Water *w) {
    Shared *old = w->indices;
    if (!old) return;
    if (--old->users == 0) ((void(__thiscall *)(Shared *, uint32_t))old->table[0])(old, 1);
    w->indices = nullptr;
}

volatile long g_water_meshes;
void __fastcall make_water_mesh(Water *w) {
    g_water_meshes++;
    if (w->drawn) {
        if (--w->drawn->users == 0) ((void(__thiscall *)(Shared *))w->drawn->table[1])(w->drawn);
        w->drawn = nullptr;
    }
    for (int32_t k = 0; k < w->ground_count; k++) w->corner_of[k] = kNoCorner;
    for (int32_t k = 0; k < w->edge_count; k++) w->edges[k].corner = kNoCorner;
    int32_t corners = 0, triangles = 0;
    number_corners(w, &corners, &triangles);
    if (!corners || !triangles) return;
    ((void(__thiscall *)(Ground **, int32_t))0x417a20)(&w->corners, corners);
    drop_indices(w);
    w->indices = ((Shared * (__fastcall *)(int32_t, uint32_t))0xbffb60)(triangles * 3, 1);
    uint16_t *index = ((uint16_t * (__thiscall *)(Shared *, uint32_t, uint32_t, uint32_t)) w->indices->table[2])(w->indices, 0, triangles * 3, 0);
    if (index) fill_mesh(w, index);
    ((void(__thiscall *)(Shared *))w->indices->table[3])(w->indices);
    if (index) ((void(__thiscall *)(Water *))0x95ab70)(w);
    else drop_indices(w);
}
const uint8_t make_water_mesh_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00};
REWRITE("Water::MakeMesh", 0x95c490, make_water_mesh_original, make_water_mesh, &g_water_meshes);

// ---- Body::ShowParts: a thing made of parts is shown with all that hang from it, or hidden; and those of its parts that are
// placed by a node of their own get its matrix, as seen from the thing's. ----
template <class T> T &at(void *object, uint32_t offset) { return *(T *)((uint8_t *)object + offset); }
enum : uint32_t {
    kOwner = 0x16c, kShown = 0x17c, kShownKnown = 0x180, kPicture = 0x1a0, kHasPicture = 0x250, kHangingCount = 0x314, kChanged = 0x39c,
    kRepaint = 0x3b0, kNode = 0x418, kParts = 0x438, kOtherParts = 0x674
};
struct PlacedPart {
    void *node;
    uint32_t unknown;
    Matrix matrix;            // +0x8 (+0xc for the other kind)
};

// What the thing's owner has of one sort, found by the number that sort was given
void *sort_of(void *owner) {
    void *it = at<void *>(owner, 0xc);
    if (!it) return nullptr;
    struct Sorts {
        uint8_t unknown[0x14];
        void **entries;
        int32_t count;
    };
    const Sorts *sorts = ((const Sorts *(__thiscall *)(void *))(*(void ***)it)[1])(it);
    const int32_t number = *(const int32_t *)0x12f537c;
    if (!sorts || number >= sorts->count || !sorts->entries[number]) return nullptr;
    return (uint8_t *)it + at<int32_t>(sorts->entries[number], 0x10);
}
void show(void *body, uint32_t how) { ((void(__thiscall *)(void *, uint32_t))(*(void ***)body)[8])(body, how); }
void place_by_node(Matrix &to, const void *node, const Matrix &seen, const char *const orders[4]) {
    const Matrix &stands = *(const Matrix *)((const uint8_t *)node + 0x60);
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) to[r][c] = (float)row_by_column(stands[r], seen, c, orders[2 * (r > 0) + (c > 1)]);
}

volatile long g_parts_shown;
void __fastcall show_parts(void *body) {
    g_parts_shown++;
    enum { kShow = 1, kHide = 3 };
    auto hanging = [body](int32_t k) { return ((void *(__thiscall *)(void *, int32_t))0x510d90)(body, k); };
    auto on_its_own = [](void *one) { return at<uint8_t>(one, 0x1c1) != 0; };
    if (!at<uint8_t>(body, kShownKnown)) {
        at<void *>(body, kShown) = sort_of(at<void *>(body, kOwner));
        at<uint8_t>(body, kShownKnown) = 1;
    }
    void *shown = ((void *(__thiscall *)(void *))0x560f80)(at<void *>(body, kShown));
    if (at<uint8_t>(shown, 0x861)) {
        show(body, kHide);
        for (int32_t k = 0; k < at<int32_t>(body, kHangingCount); k++)
            if (!on_its_own(hanging(k))) show(hanging(k), kHide);
        return;
    }
    if (at<uint8_t>(body, kRepaint) || at<uint8_t>(body, kRepaint + 1))
        ((void(__thiscall *)(void *, uint32_t))0x511130)(body, at<uint8_t>(body, kHasPicture) ? at<uint32_t>(body, kPicture) : 0);
    if (at<uint32_t>(body, kChanged) & 4) ((void(__thiscall *)(void *))0x5113f0)(body);
    if (at<uint32_t>(body, kChanged) & 0x80) ((void(__thiscall *)(void *))0x511470)(body);
    show(body, kShow);
    for (int32_t k = 0; k < at<int32_t>(body, kHangingCount); k++) {
        if (on_its_own(hanging(k))) continue;
        ((void(__thiscall *)(void *, void *))0x506360)(hanging(k), body);
        show(hanging(k), kShow);
        ((void(__thiscall *)(void *, void *))0x50a550)(hanging(k), body);
    }

    struct Placed {
        uint32_t node_at;
        bool other_kind;
    };
    static const Placed kPlaced[6] = {{kParts, false}, {kParts + 0x90, false}, {kParts + 0x120, false}, {kParts + 0x1b0, false}, {kOtherParts, true}, {kOtherParts + 0x50, true}};
    bool any = false;
    for (const Placed &p : kPlaced) any |= at<void *>(body, p.node_at) != nullptr;
    if (any) {
        Matrix seen;
        const uint32_t *stands = (const uint32_t *)(at<uint8_t *>(body, kNode) + 0x60);
        for (int k = 0; k < 16; k++) ((uint32_t *)seen)[k] = stands[k];
        ((void(__fastcall *)(Matrix &))0xc1fc30)(seen);   // turned inside out
        // how the sums go: the first row by the first two columns and the last two, and the same for the other rows
        static const char *const kOrders[4] = {"3210", "3201", "1032", "1320"}, *const kOtherOrders[4] = {"3210", "3021", "0213", "2310"};
        for (const Placed &p : kPlaced)
            if (const void *node = at<void *>(body, p.node_at))
                place_by_node(at<Matrix>(body, p.node_at + (p.other_kind ? 0xc : 8)), node, seen, p.other_kind ? kOtherOrders : kOrders);
    }
    ((void(__thiscall *)(void *))0x523a00)(body);
}
const uint8_t show_parts_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x98, 0x00, 0x00, 0x00};
REWRITE("Body::ShowParts", 0x5242e0, show_parts_original, show_parts, &g_parts_shown);

// ---- Box::MakeInside: the corners and triangles of a box seen from inside, four corners to each of its six faces. ----
struct BoxCorner {
    float at[3], normal[3], picture[2];
};
template <class T> T *lock(Shared *buffer, uint32_t count) {
    return ((T * (__thiscall *)(Shared *, uint32_t, uint32_t, uint32_t)) buffer->table[2])(buffer, 0, count, 0);
}
void unlock(Shared *buffer) { ((void(__thiscall *)(Shared *))buffer->table[3])(buffer); }

volatile long g_boxes;
void __stdcall make_inside(Shared **corners, Shared **indices, const float *middle, const float *half) {
    g_boxes++;
    enum { kCorners = 24, kIndices = 36, kCornerKind = 0x1005, kUse = 7 };
    *corners = ((Shared * (__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)(kCorners, kCornerKind, kUse);
    *indices = ((Shared * (__fastcall *)(int32_t, uint32_t))0xbffb60)(kIndices, kUse);
    BoxCorner *to = lock<BoxCorner>(*corners, kCorners);
    uint16_t *index = lock<uint16_t>(*indices, kIndices);
    for (int face = 0; face < 6; face++) {   // the far sides first
        const float side = face < 3 ? -1.0f : 1.0f;
        const int through = 2 - face % 3;
        // of the two ways along the face, which the second corner goes and which the third; the last goes both
        int second = (through + 1) % 3, third = (through + 2) % 3;
        if (face >= 3) {
            const int s = second;
            second = third, third = s;
        }
        for (int c = 0; c < 4; c++, to++) {
            for (int k = 0; k < 3; k++) {
                const bool across = (c & 1 && k == second) || (c & 2 && k == third);
                to->at[k] = (float)((Exact)(half[k] * (across ? -side : side)) + middle[k]);
                to->normal[k] = k == through ? -side : 0.0f;
            }
            to->picture[0] = c & 2 ? 2.0f : 0.0f, to->picture[1] = c & 1 ? 2.0f : 0.0f;
        }
        static const uint8_t kTwo[6] = {3, 1, 2, 2, 1, 0};
        for (int n = 0; n < 6; n++) *index++ = (uint16_t)(4 * face + kTwo[n]);
    }
    unlock(*corners), unlock(*indices);
}
const uint8_t make_inside_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0xa1, 0x34, 0xe6, 0x0f, 0x01};
REWRITE("Box::MakeInside", 0xaf8fb0, make_inside_original, make_inside, &g_boxes);

// ---- Outlined::DrawBox: lines along the edges of the box something takes up, and across its faces both ways; what it has to
// say about it is an empty text. ----
struct TakenUp {
    uint8_t unknown[0x50];
    Matrix stands;            // +0x50
    uint8_t unknown_90[0x54];
    const struct {
        uint32_t unknown[2];
        float wide, high, deep;   // +0x8
    } *size;                  // +0xe4
};
static_assert(__builtin_offsetof(TakenUp, size) == 0xe4, "layout");

volatile long g_box_lines;
void **__fastcall draw_box(uint8_t *self, void *, void **text, uint32_t) {
    g_box_lines++;
    const TakenUp *it = ((const TakenUp *(__thiscall *)(void *))0xb44910)(self - 0xb0);
    const Matrix &m = it->stands;
    const float x = kept(it->size->wide * 0.5f), z = kept(it->size->deep * 0.5f), high = it->size->high;
    float corner[8][3];   // round the bottom, then round the top
    for (int c = 0; c < 8; c++) {
        const int round = c & 3;
        const float side = round == 0 || round == 3 ? x : -x, end = round < 2 ? z : -z;
        for (int k = 0; k < 3; k++) {
            const Exact across = (Exact)side * m[0][k], along = (Exact)end * m[2][k], up = c < 4 ? (Exact)m[1][k] * 0.0f : (Exact)m[1][k] * high;
            const bool up_first = c == 4 || (c == 5 && k > 0);   // (the order the game adds them in)
            corner[c][k] = (float)((up_first ? (up + along) + across : (across + along) + up) + m[3][k]);
        }
    }
    void *lines = ((void *(__cdecl *)())0x481560)();
    auto line = [&](int from, int to) { ((void(__thiscall *)(void *, const float *, const float *, int32_t, int32_t))0x481620)(lines, corner[from], corner[to], -1, -1); };
    for (int level = 0; level < 8; level += 4) {
        for (int c = 0; c < 4; c++) line(level + c, level + (c + 1 & 3));
        line(level, level + 2), line(level + 1, level + 3);
    }
    static const uint8_t kOn[3] = {0, 1, 3};   // straight up, then across the side to each side
    for (int on : kOn)
        for (int c = 0; c < 4; c++) line(c, 4 + (c + on & 3));
    void *made = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x10);
    *text = made ? ((void *(__thiscall *)(void *, const char *))0xbcf850)(made, (const char *)0xf264ad) : nullptr;
    return text;
}
const uint8_t draw_box_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xae, 0x34, 0xe9, 0x00};
REWRITE("Outlined::DrawBox", 0xb36ea0, draw_box_original, draw_box, &g_box_lines);
}   // namespace
