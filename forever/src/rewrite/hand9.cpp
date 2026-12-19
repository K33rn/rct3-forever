// Hand-written rewrites, batch 9: larger game functions written from what they do. Tests in tools/equiv/tests/hand9.inc
// (with hand6.inc's generic stand-ins).
#include "rewrite.h"
#include <stddef.h>
#include <initializer_list>

// ---- SceneryRenderer::AddInstance, four passes (0x8A0B90, 0x8A12E0, 0x8A1DE0, 0x8A2660) ----------------------------------
// Each adds one scenery instance, at one level of detail, to the batches its meshes are drawn from. fastcall: the model
// (ecx), the level (edx), the instance, then what the pass needs. By the model's kind (+0):
//   0: still; the meshes of its shape (+8: the meshes +0x28, +0x24 of them);
//   3: moving; its shape (+0x14) has plain meshes (+0x48, +0x44 of them) and skinned ones (+0x3C, +0x38 of them), and the
//      shape keeper (0x10FFA14) is told the instance's pose is used (0x40C300), and asked for its number where needed
//      (0x40C3A0);
//   4: a flat picture (a billboard), put in the instance's own list (+0xF4); the same for every pass;
//   any other: nothing.
// The mesh at place i goes to the batch group at place i of the instance's list for the level, and in it to the group's part
// that the instance's part numbers say (0x130 bytes a part). Only meshes in the instance's layers (+0xE0) are added.
//   Solid (0x8A0B90): a mesh with a ready-made list (its number, -1 for none) is added to that by pose and place; one with
//     its own colours (flags 0x9004) with its matrix and three colours; any other with its matrix and the level's value.
//   Solid and see-through (0x8A12E0; 6 more arguments): as Solid, but a mesh whose blending (+0xC) is 2 or more becomes an
//     entry of its group's sorted list instead, which is also handed out to the caller's list to sort by distance.
//   Fading (0x8A1DE0, 0x8A2660): the solid meshes without flag 1, each with how far the instance has faded.
namespace {
struct Mesh9 {
    uint32_t layers, pad4[2];
    int32_t blending;
    uint32_t flags, pad14, vertices, indices;   // (what a part adds up)
};
struct Shape9 {
    uint8_t pad0[0x24];
    int32_t still_count;
    Mesh9 **still;
    uint8_t pad2c[0xc];
    int32_t skinned_count;
    Mesh9 **skinned;
    uint32_t pad40;
    int32_t plain_count;
    Mesh9 **plain;
};
struct Model9 {
    int32_t kind;
    uint32_t pad4;
    Shape9 *still;
    uint32_t padc[2];
    Shape9 *moving;
};
struct Instance9 {
    uint32_t flags, pad4[7];
    uint32_t sort[2], pad28[2];
    uint32_t matrix[16];
    uint32_t pose[4];              // from here on one for each level of detail
    struct Group9 **groups[4];
    uint32_t pad90[4];
    const int32_t *ready[4];
    uint32_t padb0[4];
    const int32_t *parts[4];
    uint32_t padd0[4];
    uint32_t layers;
    uint32_t value[4];
    struct Group9 *pictures;
    uint32_t corner_a[4], corner_b[4], tint, pad11c, look[3], pad12c[2];
    uint32_t colours[3];
};
static_assert(offsetof(Instance9, layers) == 0xe0 && offsetof(Instance9, pictures) == 0xf4 && offsetof(Instance9, tint) == 0x118 &&
                  offsetof(Instance9, colours) == 0x134, "an instance's layout");
// a growing list in a part: its entries and how many (the memory is made beforehand), some with two sums after
struct List9 {
    uint8_t *entries;
    uint32_t pad4[2];
    uint32_t count, vertices, indices, pad18[2];
};
struct Ready9 {   // a ready-made list: what each copy of the mesh is drawn with
    uint32_t pad0[2];
    uint32_t *poses;
    uint32_t padc[4];
    uint32_t *places;
    uint32_t pad20[2];
    uint32_t count, indices;
};
static_assert(sizeof(List9) == 0x20 && sizeof(Ready9) == 0x30, "list layouts");
struct Sorted9 {   // a see-through mesh to be sorted
    uint32_t data[16], how, pad44, sort[2], owner;
    struct Group9 *group;
    uint32_t pad58[2];
};
static_assert(sizeof(Sorted9) == 0x60, "a sorted entry is 0x60 bytes");
struct Group9 {
    uint32_t pad0[10];
    uint8_t *parts;                // +0x28
    uint32_t pad2c[5];
    uint8_t *pictures;             // +0x40
    uint32_t pad44[2];
    uint32_t picture_count;        // +0x4C
    uint32_t pad50[3];
    Sorted9 *sorted;               // +0x5C
    uint32_t pad60[2];
    uint32_t sorted_count;         // +0x68
    Group9 *front;                 // +0x6C
};
static_assert(offsetof(Group9, front) == 0x6c, "a group's layout");

const uint32_t own_colours = 0x9004;
void *keeper() { return *(void **)0x10ffa14; }
inline uint32_t pose_number(uint32_t pose) { return ((uint32_t(__thiscall *)(void *, uint32_t))0x40c3a0)(keeper(), pose); }
inline void pose_used(uint32_t pose) { ((void(__thiscall *)(void *, uint32_t))0x40c300)(keeper(), pose); }
inline const Shape9 *pose_shape(uint32_t pose) { return *((const Shape9 *const *(__thiscall *)(void *, uint32_t))0x40c380)(keeper(), pose); }

inline void count_mesh(List9 &list, const Mesh9 &mesh) { list.vertices += mesh.vertices, list.indices += mesh.indices; }
// the next free entry of a part's list (the lists by where they start in the part)
inline uint32_t *next_entry(uint8_t *part, uint32_t list_at, uint32_t dwords, List9 *&list) {
    list = (List9 *)(part + list_at);
    return (uint32_t *)list->entries + dwords * list->count;
}
inline void put_matrix(uint32_t *to, const Instance9 &in) {
    for (int k = 0; k < 16; k++) to[k] = in.matrix[k];
}
inline uint8_t *part_of(const Instance9 &in, uint32_t level, Group9 *group, int32_t place) {
    return group->parts + 0x130 * in.parts[level][place];
}

// where each kind of entry's list starts in a part: solid, and fading (each entry a dword or so longer)
void add_solid(const Instance9 &in, uint32_t level, Group9 *group, const Mesh9 &mesh, int32_t place, uint32_t pose) {
    uint8_t *const part = part_of(in, level, group, place);
    const int32_t ready = in.ready[level][place];
    List9 *list;
    if (ready != -1) {
        ++*(uint32_t *)(part + 0x18);
        Ready9 &r = (*(Ready9 **)(part + 0x10))[ready];
        r.poses[r.count] = pose;
        r.places[r.count] = (uint32_t)place;
        r.count++;
        r.indices += mesh.indices;
    } else if (mesh.flags & own_colours) {
        uint32_t *e = next_entry(part, 0xb4, 24, list);
        e[0] = (uint32_t)(uintptr_t)&mesh;
        put_matrix(e + 4, in);
        for (int k = 0; k < 3; k++) e[20 + k] = in.colours[k];
        list->count++;
        count_mesh(*list, mesh);
    } else {
        uint32_t *e = next_entry(part, 0x24, 20, list);
        put_matrix(e, in);
        e[16] = in.value[level], e[17] = (uint32_t)place;
        list->count++;
    }
}
void add_fading(const Instance9 &in, uint32_t level, Group9 *group, const Mesh9 &mesh, int32_t place, uint32_t fade) {
    uint8_t *const part = part_of(in, level, group, place);
    List9 *list;
    if (in.ready[level][place] != -1) {
        uint32_t *e = next_entry(part, 0x3c, 20, list);
        put_matrix(e, in);
        e[16] = fade, e[17] = in.tint, e[18] = (uint32_t)(uintptr_t)&mesh;
        list->count++;
        count_mesh(*list, mesh);
    } else if (mesh.flags & own_colours) {
        uint32_t *e = next_entry(part, 0xd4, 24, list);
        e[0] = (uint32_t)(uintptr_t)&mesh;
        put_matrix(e + 4, in);
        for (int k = 0; k < 3; k++) e[20 + k] = in.colours[k];
        e[23] = fade;
        list->count++;
        count_mesh(*list, mesh);
    } else {
        uint32_t *e = next_entry(part, 0x5c, 20, list);
        put_matrix(e, in);
        e[16] = fade, e[17] = in.value[level], e[18] = (uint32_t)place;
        list->count++;
    }
}
// a skinned mesh (place j of them, place at of all): its pose and place, with its colours and how far faded when it has them.
// The sums are of the mesh the pose's shape has there.
void add_skinned(const Instance9 &in, uint32_t level, Group9 *group, const Mesh9 &mesh, int32_t j, int32_t at, const uint32_t *fade) {
    uint8_t *const part = part_of(in, level, group, at);
    const uint32_t pose = in.pose[level], extra = fade ? 1 : 0;
    List9 *list;
    uint32_t *e;
    if (mesh.flags & own_colours) {
        e = next_entry(part, fade ? 0x114 : 0xf4, 5 + extra, list);
        for (int k = 0; k < 3; k++) e[2 + k] = in.colours[k];
        if (fade) e[5] = *fade;
    } else {
        e = next_entry(part, fade ? 0x94 : 0x74, 2 + extra, list);
        if (fade) e[2] = *fade;
    }
    e[0] = pose, e[1] = (uint32_t)j;
    list->count++;
    count_mesh(*list, *pose_shape(pose)->skinned[j]);
}
// a flat picture's entry: its place, look, tint and two corners (copied by the game's 0xBE7450)
void add_picture(const Instance9 &in) {
    Group9 *const group = in.pictures;
    uint32_t *e = (uint32_t *)(group->pictures + 0x50 * group->picture_count);
    const uint32_t *at = in.matrix + 12;
    *(volatile float *)&e[0] = *(const volatile float *)&at[0];   // (these two through the FPU, as the game's)
    *(volatile float *)&e[1] = *(const volatile float *)&at[1];
    e[2] = at[2];
    for (int k = 0; k < 3; k++) e[4 + k] = in.look[k];
    e[8] = in.tint;
    const auto copy = (void(__thiscall *)(void *, const void *))0xbe7450;
    copy(e + 9, in.corner_a);
    copy(e + 13, in.corner_b);
    group->picture_count++;
}

// the caller's lists of see-through entries
struct Handed9 {
    uint32_t owner;
    Sorted9 **out;
    int32_t *count;
    Sorted9 **front_out;
    int32_t *front_count;
};
enum How9 { by_ready = 0, by_matrix = 1, by_layer = 2, by_skin = 3, by_colours = 4 };   // what a sorted entry's data is
Sorted9 *new_sorted(Group9 *group, How9 how) {
    Sorted9 *e = &group->sorted[group->sorted_count++];
    e->group = group;
    e->how = how;
    return e;
}
void hand_out(Sorted9 *e, const Instance9 &in, uint32_t owner, Sorted9 **&out, int32_t *count) {
    e->sort[0] = in.sort[0], e->sort[1] = in.sort[1];
    e->owner = owner;
    *out++ = e;
    ++*count;
}
// a placement as three columns of each of the matrix's four rows
void put_rows(Sorted9 *e, const Instance9 &in) {
    for (int k = 0; k < 12; k++) e->data[k] = in.matrix[k / 3 * 4 + k % 3];
}
void sorted_plain(const Instance9 &in, uint32_t level, Group9 *group, int32_t place, uint32_t pose, Handed9 &to) {
    const int32_t ready = in.ready[level][place];
    Sorted9 *e = new_sorted(group, ready != -1 ? by_ready : by_matrix);
    if (ready != -1) {
        e->data[0] = (uint32_t)ready, e->data[1] = pose, e->data[2] = (uint32_t)place;
    } else {
        put_rows(e, in);
        e->data[12] = in.value[level], e->data[13] = (uint32_t)place;
    }
    hand_out(e, in, to.owner, to.out, to.count);
}
// a still model's: in two layers when the instance's flag 0x20 says so (its ready-made place is then a pair: +0x10 the front
// one, for the group's front group and the caller's second list, +0x14 the back one), with its own colours, or as a plain one
void sorted_still(const Instance9 &in, uint32_t level, Group9 *group, const Mesh9 &mesh, int32_t place, Handed9 &to) {
    if (in.flags >> 5 & 1) {
        const uint32_t *pair = (const uint32_t *)(uintptr_t)in.ready[level][place];
        const uint32_t front = pair[4], back = pair[5];
        if (back) {
            Sorted9 *e = new_sorted(group, by_layer);
            put_rows(e, in);
            e->data[12] = back;
            hand_out(e, in, to.owner, to.out, to.count);
        }
        if (front) {
            Sorted9 *e = new_sorted(group->front, by_layer);
            put_rows(e, in);
            e->data[12] = front;
            hand_out(e, in, to.owner, to.front_out, to.front_count);
        }
    } else if (mesh.flags & own_colours) {
        Sorted9 *e = new_sorted(group, by_colours);
        put_rows(e, in);
        e->data[12] = (uint32_t)(uintptr_t)&mesh;
        for (int k = 0; k < 3; k++) e->data[13 + k] = in.colours[k];
        hand_out(e, in, to.owner, to.out, to.count);
    } else {
        sorted_plain(in, level, group, place, in.pose[level], to);
    }
}

// solid meshes, and (with `to`) the see-through ones handed out
void add_solid_pass(const Model9 *model, uint32_t level, const Instance9 &in, Handed9 *to) {
    if (model->kind == 4) return add_picture(in);
    if (model->kind != 0 && model->kind != 3) return;
    const bool moving = model->kind == 3;
    const Shape9 *shape = moving ? model->moving : model->still;
    const int32_t plain = moving ? shape->plain_count : shape->still_count, skinned = moving ? shape->skinned_count : 0;
    uint32_t pose = in.pose[level];
    if (moving) {
        const uint32_t number = pose_number(pose);
        pose_used(pose);
        pose = number;
    }
    for (int32_t i = 0; i < plain; i++) {
        const Mesh9 &mesh = *(moving ? shape->plain : shape->still)[i];
        if (!(mesh.layers & in.layers)) continue;
        Group9 *const group = in.groups[level][i];
        if (to && mesh.blending >= 2) {
            if (moving)
                sorted_plain(in, level, group, i, pose, *to);
            else
                sorted_still(in, level, group, mesh, i, *to);
        } else if (to || group) {   // (only the pass without see-through ones allows for no group)
            add_solid(in, level, group, mesh, i, pose);
        }
    }
    for (int32_t j = 0; j < skinned; j++) {
        const Mesh9 &mesh = *shape->skinned[j];
        if (!(mesh.layers & in.layers)) continue;
        Group9 *const group = in.groups[level][plain + j];
        if (to && mesh.blending >= 2) {
            Sorted9 *e = new_sorted(group, by_skin);
            e->data[0] = in.pose[level], e->data[1] = (uint32_t)j, e->data[2] = (uint32_t)(uintptr_t)&mesh;
            hand_out(e, in, to->owner, to->out, to->count);
        } else {
            add_skinned(in, level, group, mesh, j, plain + j, nullptr);
        }
    }
}
void add_fading_pass(const Model9 *model, uint32_t level, const Instance9 &in, uint32_t fade, bool ask_number) {
    if (model->kind == 4) return add_picture(in);
    if (model->kind != 0 && model->kind != 3) return;
    const bool moving = model->kind == 3;
    const Shape9 *shape = moving ? model->moving : model->still;
    const int32_t plain = moving ? shape->plain_count : shape->still_count, skinned = moving ? shape->skinned_count : 0;
    if (moving) {
        if (ask_number) pose_number(in.pose[level]);   // (its answer isn't used)
        pose_used(in.pose[level]);
    }
    auto shown = [&in](const Mesh9 &mesh) { return !(mesh.flags & 1) && (mesh.layers & in.layers) && mesh.blending < 2; };
    for (int32_t i = 0; i < plain; i++) {
        const Mesh9 &mesh = *(moving ? shape->plain : shape->still)[i];
        if (shown(mesh)) add_fading(in, level, in.groups[level][i], mesh, i, fade);
    }
    for (int32_t j = 0; j < skinned; j++) {
        const Mesh9 &mesh = *shape->skinned[j];
        if (shown(mesh)) add_skinned(in, level, in.groups[level][plain + j], mesh, j, plain + j, &fade);
    }
}
}   // namespace
static volatile long g_instances_solid, g_instances_sorted, g_instances_fading, g_instances_fading2;
static void __fastcall instance_solid(const Model9 *model, uint32_t level, const Instance9 *in) {
    g_instances_solid++;
    add_solid_pass(model, level, *in, nullptr);
}
static void __fastcall instance_sorted(const Model9 *model, uint32_t level, const Instance9 *in, uint32_t, uint32_t owner, Sorted9 **out,
                                       int32_t *count, Sorted9 **front_out, int32_t *front_count) {
    g_instances_sorted++;
    Handed9 to = {owner, out, count, front_out, front_count};
    add_solid_pass(model, level, *in, &to);
}
static void __fastcall instance_fading(const Model9 *model, uint32_t level, const Instance9 *in, uint32_t fade) {
    g_instances_fading++;
    add_fading_pass(model, level, *in, fade, false);
}
static void __fastcall instance_fading2(const Model9 *model, uint32_t level, const Instance9 *in, uint32_t, uint32_t fade, uint32_t, uint32_t,
                                        uint32_t) {
    g_instances_fading2++;
    add_fading_pass(model, level, *in, fade, true);
}
static const uint8_t instance_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x8b, 0x01};
static const uint8_t instance_sorted_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x57};
REWRITE("SceneryRenderer::AddInstance4", 0x8a0b90, instance_original, &instance_solid, &g_instances_solid);
REWRITE("SceneryRenderer::AddInstance", 0x8a12e0, instance_sorted_original, &instance_sorted, &g_instances_sorted);
REWRITE("SceneryRenderer::AddInstance3", 0x8a1de0, instance_original, &instance_fading, &g_instances_fading);
REWRITE("SceneryRenderer::AddInstance2", 0x8a2660, instance_original, &instance_fading2, &g_instances_fading2);

// ---- Terrain::TileQuarter728120(x, y, quarter, terrain, out) (0x728120): a quarter of a tile as four corners -------------
// fastcall, 3 more. The tile's four corners (the terrain's virtual +0x2C) and their normals (+0x30), then the middles of its
// edges and its own middle (Quad::EdgeMiddles, 0x727DE0) and the same for the normals (0x727EA0). The quarter (0 to 3; nothing
// put out for another) is the square between its corner, the two edge middles beside it and the tile's middle, its picture
// places from TileQuarter::Corners (0x727D30, by 0x3333); each corner goes out as place, normal and picture place (0x20
// bytes), and out moves on past the four. ret 0xC.
namespace {
struct Point9 {
    uint32_t at[3], w;
};
struct Corner9 {
    uint32_t at[3], normal[3], picture[2];
};
static_assert(sizeof(Corner9) == 0x20, "a corner is 0x20 bytes");
// a tile's nine points: its corners, the middles (the left, right, top and bottom edges, then the tile's)
struct Tile9 {
    Point9 corner[4], middle[5];
};
}   // namespace
static volatile long g_tile_quarters;
static void __fastcall tile_quarter(uint32_t x, uint32_t y, uint8_t quarter, void ***terrain, Corner9 **out) {
    g_tile_quarters++;
    Tile9 places, normals;
    for (Tile9 *t : {&places, &normals}) {
        for (Point9 &p : t->corner) p.w = 0x7f7fffff;
        for (Point9 &p : t->middle) p.w = 0x7f7fffff;
    }
    using Corners = void(__thiscall *)(void *, Point9 *, uint32_t, uint32_t);
    ((Corners)(*terrain)[0x2c / 4])(terrain, places.corner, x, y);
    ((Corners)(*terrain)[0x30 / 4])(terrain, normals.corner, x, y);
    using Middles = void(__fastcall *)(const Point9 *, Point9 *, Point9 *, Point9 *, Point9 *, Point9 *);
    ((Middles)0x727de0)(places.corner, &places.middle[0], &places.middle[1], &places.middle[2], &places.middle[3], &places.middle[4]);
    ((Middles)0x727ea0)(normals.corner, &normals.middle[0], &normals.middle[1], &normals.middle[2], &normals.middle[3], &normals.middle[4]);
    if (quarter > 3) return;
    uint32_t picture[4][2];
    ((void(__fastcall *)(void *, uint32_t, uint32_t))0x727d30)(picture, 0x3333, quarter);
    // each quarter's points: 0 to 3 the corners, 4 to 8 the middles
    static const uint8_t points[4][4] = {{0, 6, 4, 8}, {6, 1, 8, 5}, {4, 8, 2, 7}, {8, 5, 7, 3}};
    for (int k = 0; k < 4; k++) {
        const uint8_t p = points[quarter][k];
        const Point9 &at = p < 4 ? places.corner[p] : places.middle[p - 4], &normal = p < 4 ? normals.corner[p] : normals.middle[p - 4];
        Corner9 &c = (*out)[k];
        for (int i = 0; i < 3; i++) c.at[i] = at.at[i], c.normal[i] = normal.at[i];
        c.picture[0] = picture[k][0], c.picture[1] = picture[k][1];
    }
    *out += 4;
}
static const uint8_t tile_quarter_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00};
REWRITE("Terrain::TileQuarter728120", 0x728120, tile_quarter_original, &tile_quarter, &g_tile_quarters);

// ---- Mesh::Split87A7F0(mesh, height, above, below) (0x87A7F0): cuts a mesh in two at a height -----------------------------
// stdcall. The mesh: six dwords copied on to both parts, then its vertices' number +0x18, its indices' number +0x1C, the
// vertices +0x20 (0x24 bytes, the height second) and the indices +0x24. It works in the game's own tables: the vertices
// (0x1287FE0), the indices (0x12C7FE0), what is known of each vertex (0x111EFE0), the edges (0x1106E90, their number at
// 0x12DFFE8) and the triangles (0x126AFE0). Each triangle's three edges are looked up (0x466970, shared between triangles);
// an edge with one end below the height gets a new vertex where it crosses (0x87A370, given how far along). A triangle then
// goes to one side whole, or the corner alone on its side makes a triangle there and the other two a pair of triangles on the
// other. Each side with any triangles becomes a new mesh (0x28 bytes, made by 0xCDF3C0) of the vertices it uses, in the order
// they are first used, and is finished off (0xCDFED0); a side without is none.
namespace {
struct Vertex9 {
    uint32_t d[9];
};
struct SplitMesh9 {
    uint32_t head[6];
    int32_t vertices, indices;
    Vertex9 *vertex;
    int32_t *index;
};
struct VertexInfo9 {
    int32_t number;        // in the new mesh
    uint8_t pad4[0x140];
    float over;            // how far above the height
    uint8_t mark;          // below it; later: used by the new mesh
    uint8_t pad149[3];
};
struct Edge9 {
    int32_t a, b, crossing;
    uint8_t crossed, padd[3];
};
struct Triangle9 {
    int32_t edge[3], count[2], corner[2][6];   // (the two sides: 0 above, 1 below)
    void add(int side, int32_t v) { corner[side][count[side]++] = v; }
};
static_assert(sizeof(VertexInfo9) == 0x14c && offsetof(VertexInfo9, over) == 0x144 && sizeof(Triangle9) == 0x44 && sizeof(SplitMesh9) == 0x28,
              "the split tables' layouts");
Vertex9 *const split_vertex = (Vertex9 *)0x1287fe0;
int32_t *const split_index = (int32_t *)0x12c7fe0;
VertexInfo9 *const split_info = (VertexInfo9 *)0x111efe0;
Edge9 *const split_edge = (Edge9 *)0x1106e90;
Triangle9 *const split_triangle = (Triangle9 *)0x126afe0;

SplitMesh9 *split_part(const SplitMesh9 &mesh, int side, int32_t triangles, int32_t vertices, int32_t indices) {
    if (indices <= 0) return nullptr;
    void *memory = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(sizeof(SplitMesh9));
    SplitMesh9 *part = memory ? (SplitMesh9 *)((void *(__thiscall *)(void *))0xcdf3c0)(memory) : nullptr;
    for (int k = 0; k < 6; k++) part->head[k] = mesh.head[k];
    for (int32_t i = 0; i < vertices; i++) split_info[i].number = 0, split_info[i].mark = 0;
    int32_t used = 0;
    for (int32_t t = 0; t < triangles; t++)
        for (int32_t k = 0; k < split_triangle[t].count[side]; k++) {
            VertexInfo9 &v = split_info[split_triangle[t].corner[side][k]];
            if (!v.mark) v.number = used++, v.mark = 1;
        }
    const auto take = (void *(__cdecl *)(uint32_t))0xbcdfd0;
    part->vertices = used, part->indices = indices;
    part->vertex = (Vertex9 *)take((uint32_t)used * sizeof(Vertex9));
    part->index = (int32_t *)take((uint32_t)indices * 12);   // (three times what it needs)
    for (int32_t i = 0; i < vertices; i++)
        if (split_info[i].mark) part->vertex[split_info[i].number] = split_vertex[i];
    int32_t at = 0;
    for (int32_t t = 0; t < triangles; t++)
        for (int32_t k = 0; k < split_triangle[t].count[side]; k++) part->index[at++] = split_info[split_triangle[t].corner[side][k]].number;
    ((void(__thiscall *)(void *))0xcdfed0)(part);
    return part;
}
}   // namespace
static volatile long g_mesh_splits;
static void __stdcall mesh_split(const SplitMesh9 *mesh, float height, SplitMesh9 **above, SplitMesh9 **below) {
    g_mesh_splits++;
    int32_t &edges = *(int32_t *)0x12dffe8;
    const int32_t given = mesh->vertices, triangles = mesh->indices / 3;
    for (int32_t i = 0; i < given; i++) split_vertex[i] = mesh->vertex[i];
    for (int32_t i = 0; i < mesh->indices; i++) split_index[i] = mesh->index[i];
    edges = 0;
    for (int32_t i = 0; i < given; i++) split_info[i].number = 0;
    const auto edge_between = (int32_t(__fastcall *)(int32_t, int32_t))0x466970;
    for (int32_t t = 0; t < triangles; t++) {
        const int32_t *v = split_index + 3 * t;
        for (int k = 0; k < 3; k++) split_triangle[t].edge[k] = edge_between(v[k], v[(k + 1) % 3]);
        split_triangle[t].count[0] = split_triangle[t].count[1] = 0;
    }
    for (int32_t i = 0; i < given; i++) {
        const long double over = (long double)*(const float *)&split_vertex[i].d[1] - height;
        split_info[i].over = (float)over;
        split_info[i].mark = over < *(const float *)0xf264e0;   // (0)
    }
    int32_t vertices = given;
    for (int32_t k = 0; k < edges; k++) {
        Edge9 &e = split_edge[k];
        const VertexInfo9 &a = split_info[e.a], &b = split_info[e.b];
        e.crossed = 0, e.crossing = -1;
        if (a.mark == b.mark) continue;
        e.crossed = 1;
        const long double from = a.over;
        ((void(__fastcall *)(Vertex9 *, const Vertex9 *, const Vertex9 *, float))0x87a370)(&split_vertex[vertices], &split_vertex[e.a], &split_vertex[e.b],
                                                                                         (float)(from / (from - b.over)));
        e.crossing = vertices++;
    }
    int32_t total[2] = {0, 0};
    for (int32_t t = 0; t < triangles; t++) {
        Triangle9 &tri = split_triangle[t];
        const int32_t *v = split_index + 3 * t;
        int32_t crossing[3], below_count = 0;
        bool under[3];
        for (int k = 0; k < 3; k++) {
            under[k] = split_info[v[k]].mark != 0, below_count += under[k];
            crossing[k] = split_edge[tri.edge[k]].crossing;
        }
        if (below_count == 0 || below_count == 3) {
            for (int k = 0; k < 3; k++) tri.add(below_count == 3, v[k]);
        } else {
            const int alone = below_count == 1;   // the side with one corner
            int k = 0;
            while (under[k] != (alone == 1)) k++;
            const int next = (k + 1) % 3, last = (k + 2) % 3;
            for (int32_t c : {v[k], crossing[k], crossing[last]}) tri.add(alone, c);
            for (int32_t c : {crossing[k], v[next], v[last], v[last], crossing[last], crossing[k]}) tri.add(!alone, c);
        }
        total[0] += tri.count[0], total[1] += tri.count[1];
    }
    SplitMesh9 *const upper = split_part(*mesh, 0, triangles, vertices, total[0]);
    SplitMesh9 *const lower = split_part(*mesh, 1, triangles, vertices, total[1]);
    *above = upper;
    *below = lower;
}
static const uint8_t mesh_split_original[] = {0x6a, 0xff, 0x68, 0x66, 0x36, 0xe6, 0x00};
REWRITE("Mesh::Split87A7F0", 0x87a7f0, mesh_split_original, &mesh_split, &g_mesh_splits);

// ---- Line::Join4180E0(this, other) (0x4180E0): joins another line of points on to this one, end to end --------------------
// A line: its number of points +0xC, the points' ids +0x10, and for each step between two points three dwords (+0x18, 16
// bytes each); the bounds it lies in at +0x38, +0x40 (least) and +0x3C, +0x44 (most). When an end of one is an end of the
// other, this grows by the other's points but the shared one (room made by 0x418090), the right way round: at the front when
// it is this's first point (this's own moved up, the bounds widened here), else at the back (0x417010 then counts them in and
// widens the bounds). Gives whether they joined; an other of fewer than two points always does, with nothing to add.
namespace {
struct Step9 {
    uint32_t d[3], pad;
};
struct Line9 {
    uint32_t pad0[3];
    int32_t count;
    uint32_t *ids;
    uint32_t pad14;
    Step9 *steps;
    uint32_t pad1c[7];
    int32_t least_x, most_x, least_y, most_y;
};
static_assert(offsetof(Line9, least_x) == 0x38, "a line's layout");
inline void step_copy(Step9 &to, const Step9 &from) { to.d[0] = from.d[0], to.d[1] = from.d[1], to.d[2] = from.d[2]; }
}   // namespace
static volatile long g_line_joins;
static bool __fastcall line_join(Line9 *self, void *, const Line9 *other) {
    g_line_joins++;
    if (other->count < 2) return true;
    const int32_t more = other->count - 1;
    const uint32_t other_first = other->ids[0], other_last = other->ids[more];
    const uint32_t first = self->ids[0], last = self->ids[self->count - 1];
    const bool front = first == other_first || first == other_last;
    if (!front && last != other_first && last != other_last) return false;
    ((void(__thiscall *)(Line9 *, int32_t))0x418090)(self, more);
    if (front) {
        const bool turned = first == other_first;
        for (int32_t i = self->count - 1; i >= 0; i--) {
            self->ids[i + more] = self->ids[i];
            step_copy(self->steps[i + more], self->steps[i]);
        }
        for (int32_t k = 0; k < more; k++) {
            self->ids[k] = other->ids[turned ? more - k : k];
            step_copy(self->steps[k], other->steps[turned ? more - 1 - k : k]);
        }
        self->count += more;
        if (other->least_x < self->least_x) self->least_x = other->least_x;
        if (other->least_y < self->least_y) self->least_y = other->least_y;
        if (other->most_x > self->most_x) self->most_x = other->most_x;
        if (other->most_y > self->most_y) self->most_y = other->most_y;
    } else {
        const bool turned = last != other_first;
        for (int32_t k = 0; k < more; k++) {
            self->ids[self->count + k] = other->ids[turned ? more - 1 - k : k + 1];
            step_copy(self->steps[self->count + k - 1], other->steps[turned ? more - 1 - k : k]);
        }
        ((void(__thiscall *)(Line9 *, const Line9 *))0x417010)(self, other);
    }
    return true;
}
static const uint8_t line_join_original[] = {0x56, 0x57, 0x8b, 0x7c, 0x24, 0x0c, 0x8b, 0x47, 0x0c, 0x83, 0xf8, 0x02};
REWRITE("Line::Join4180E0", 0x4180e0, line_join_original, &line_join, &g_line_joins);

// ---- Save::WriteGrid946800(this, offset, s) (0x946800): a sparse grid of coloured cells saved, with the running checksum --
// The grid at this's store (+0x28) plus offset. Written to the save stream s: its size in the file (this's third virtual
// function, less 4), two bytes (+0x58, +0x59) and how many rows are in use (+0x68 less +0x74); then, unless none, each row there
// is (+0x64, from row +0x7C up to +0x80): its dword +0x30, its cells in use (+4 less +0x10) and, unless none, each cell there is
// (+0, from +0x18 up to +0x1C): the low three bytes of its colour, one by one, and its byte +0x14. ret 8.
namespace {
// SaveWriter::Write and the stream's checksum brought up to date (as in hand8.cpp)
void write_checked9(uint8_t *s, const void *p, uint32_t n) {
    if (!p) return;
    ((void(__thiscall *)(void *, const void *, uint32_t))0xbe4060)(s, p, n);
    for (uint32_t i = 0; i < n; i++) {
        const uint16_t check = *(uint16_t *)(s + 0x14);
        const uint8_t coded = (uint8_t)(check >> 8) ^ ((const uint8_t *)p)[i];
        *(uint16_t *)(s + 0x14) = (uint16_t)(0x58bf - (uint16_t)(coded + check) * 0x3193);
        *(uint32_t *)(s + 0x10) += coded;
    }
}
struct Cell9 {
    uint32_t colour, pad4[4];
    uint8_t value;
};
template <class T, int HEAD> struct Sparse9 {   // a table with room at both ends: only some places in use
    T **items;
    uint32_t in_use_to, pad8[2], in_use_from, pad14, first, end;
};
typedef Sparse9<Cell9, 0> Row9;
}   // namespace
static volatile long g_grid_saves;
static void __fastcall save_grid(uint8_t *self, void *, uint32_t offset, uint8_t *s) {
    g_grid_saves++;
    uint8_t *const grid = *(uint8_t **)(self + 0x28) + offset;
    const Sparse9<Row9, 1> &rows = *(const Sparse9<Row9, 1> *)(grid + 0x64);
    const uint32_t used = rows.in_use_to - rows.in_use_from;
    const uint32_t size = ((uint32_t(__thiscall *)(void *, uint32_t))(*(void ***)self)[2])(self, offset) - 4;
    write_checked9(s, &size, 4);
    write_checked9(s, grid + 0x58, 1);
    write_checked9(s, grid + 0x59, 1);
    write_checked9(s, &used, 4);
    if (rows.in_use_to == rows.in_use_from) return;
    for (Row9 **r = rows.items + rows.first; r < rows.items + rows.end; r++) {
        const Row9 *row = *r;
        if (!row) continue;
        const uint32_t cells = row->in_use_to - row->in_use_from;
        write_checked9(s, (const uint8_t *)row + 0x30, 4);
        write_checked9(s, &cells, 4);
        if (row->in_use_to == row->in_use_from) continue;
        for (Cell9 **c = row->items + row->first; c < row->items + row->end; c++) {
            const Cell9 *cell = *c;
            if (!cell) continue;
            const uint32_t colour = cell->colour;
            const uint8_t bytes[4] = {(uint8_t)colour, (uint8_t)(colour >> 8), (uint8_t)(colour >> 16), cell->value};
            for (int k = 0; k < 4; k++) write_checked9(s, &bytes[k], 1);
        }
    }
}
static const uint8_t save_grid_original[] = {0x83, 0xec, 0x1c, 0x8b, 0x44, 0x24, 0x20, 0x53, 0x55, 0x8b, 0x69, 0x28};
REWRITE("Save::WriteGrid946800", 0x946800, save_grid_original, &save_grid, &g_grid_saves);

// ---- Pool::Flush694C10() (0x694C10): the top of a stack of 0x40-byte states, and those under it, put in the waiting list --
// The stack: 0x12F8614, 0x12F861C deep. When the top one has nothing at +0x30 it is just dropped (gives 0). Else each one's place (copied by
// 0xBE7450) goes in a node from a pool (0x12F84CC, 0x12F84D0 of 0x40 bytes; a node's own number is its word +0x14, the next
// one's its word +0x16, 0xFFFF none; the first free one 0x10EEDB4; 256 more made when there is none, by 0x6930B0), put at the
// end of the waiting list (first 0x10EEDCC, last 0x10EEDCE): the top one as a start (its +0x34 and full strength 1), then each
// under it, from the top down, that has something at +0x30 with that, its +0x34 and its four dwords +0x10. Then the stack is
// one less deep; gives how deep.
namespace {
struct Node9 {
    uint32_t place[4], flags;
    uint16_t number, next;
    uint32_t at34, d1c[4], at30, unset, zero, pad38[2];
};
struct State9 {
    uint32_t place[4], d10[4], pad20[4], at30, at34, pad38[2];
};
static_assert(sizeof(Node9) == 0x40 && offsetof(Node9, at30) == 0x2c && sizeof(State9) == 0x40, "pool layouts");
Node9 *&node_pool = *(Node9 **)0x12f84cc;
Node9 &take_node(const State9 &from) {
    uint16_t &free_first = *(uint16_t *)0x10eedb4;
    if (free_first == 0xffff) {
        const uint32_t had = *(uint32_t *)0x12f84d0, now = had + 0x100;
        ((void(__thiscall *)(void *, uint32_t))0x6930b0)((void *)0x12f84cc, now);
        for (uint32_t i = had; i < now; i++) node_pool[i].number = (uint16_t)i, node_pool[i].next = (uint16_t)(i + 1);
        node_pool[now - 1].next = 0xffff;
        free_first = (uint16_t)had;
    }
    Node9 &node = node_pool[free_first];
    free_first = node.next;
    ((void(__thiscall *)(void *, const void *))0xbe7450)(&node, &from);
    node.at34 = from.at34;
    return node;
}
void node_waits(Node9 &node) {
    uint16_t &first = *(uint16_t *)0x10eedcc, &last = *(uint16_t *)0x10eedce;
    if (first == 0xffff)
        first = node.number;
    else
        node_pool[last].next = node.number;
    last = node.number;
    node.next = 0xffff;
}
}   // namespace
static volatile long g_pool_flushes;
static int32_t __cdecl pool_flush() {
    g_pool_flushes++;
    State9 *const &stack = *(State9 **)0x12f8614;
    int32_t &depth = *(int32_t *)0x12f861c;
    const State9 &top = stack[depth - 1];
    if (!top.at30) {
        depth--;
        return 0;
    }
    Node9 &start = take_node(top);
    start.flags = (start.flags & 0xffffff05) | 5;
    start.d1c[0] = 0x3f800000;
    node_waits(start);
    for (int32_t i = depth - 2; i >= 0; i--) {
        const State9 &state = stack[i];
        if (!state.at30) continue;
        Node9 &node = take_node(state);
        node.flags = (node.flags & 0xffffff04) | 4;
        node.at30 = state.at30;
        for (int k = 0; k < 4; k++) node.d1c[k] = state.d10[k];
        node.unset = 0xffffffff, node.zero = 0;
        node_waits(node);
    }
    return --depth;
}
static const uint8_t pool_flush_original[] = {0xa1, 0x1c, 0x86, 0x2f, 0x01, 0x8b, 0x0d, 0x14, 0x86, 0x2f, 0x01};
REWRITE("Pool::Flush694C10", 0x694c10, pool_flush_original, &pool_flush, &g_pool_flushes);

// ---- Fireworks::MakeShells2 (0x85FD90): the glows a firework shell starts with, by its kind -------------------------------
// The kind in eax, what makes them in edi and where they go in esi. The first place is -1 until made; kind 0 makes a light and
// a burst (two glows), kind 1 two puffs of smoke that differ only in their picture, kind 2 one light; any other none. Each is
// made by 0x950E10 from its picture, size and so on (all numbers are floats but the picture), about the middle.
extern "C" {
static volatile long g_shell_glows;
void __stdcall forever_shell_glows(uint32_t kind, void *maker, int32_t *out) {
    g_shell_glows++;
    struct Glow {
        int32_t picture;
        float f[8], g[5];
    };
    static const float never = 2e30f;
    static const Glow light[2] = {{15, {0.005f, 0.625f, 0.2f, 0.1f, 1, 0, 1, 0.5f}, {0, 1.8f, 0, 0.15f, never}},
                                  {5, {0.005f, 0.75f, 0.4f, 0.1f, 1, 0, 1, 0.5f}, {0, 0.5f, 0, 0.15f, never}}};
    static const Glow smoke[2] = {{5, {0.005f, 0, 0.08f, 0.03f, 0.04f, 0.15707964f, 0, 0.05f}, {0.3f, 2, 0, -0.25f, 10}},
                                  {6, {0.005f, 0, 0.08f, 0.03f, 0.04f, 0.15707964f, 0, 0.05f}, {0.3f, 2, 0, -0.25f, 10}}};
    static const Glow plain[1] = {{15, {0.005f, 0, 0.2f, 0.6f, 0.1f, 0, 0, 0.05f}, {0, 0.9f, 0, -0.15f, never}}};
    out[0] = -1;
    const Glow *glows = kind == 0 ? light : kind == 1 ? smoke : plain;
    const int n = kind > 2 ? 0 : kind == 2 ? 1 : 2;
    using Make = int32_t(__thiscall *)(void *, int32_t, float, float, float, float, float, float, float, float, const float *, float, float, float, float,
                                       float, uint32_t, uint32_t);
    for (int k = 0; k < n; k++) {
        const Glow &w = glows[k];
        alignas(16) const float middle[4] = {0, 0, 0, 0};
        out[k] = ((Make)0x950e10)(maker, w.picture, w.f[0], w.f[1], w.f[2], w.f[3], w.f[4], w.f[5], w.f[6], w.f[7], middle, w.g[0], w.g[1], w.g[2],
                                  w.g[3], w.g[4], 0, 0);
    }
}
__attribute__((naked)) void forever_shell_glows_regs() {
    __asm__("pushl %esi\n\tpushl %edi\n\tpushl %eax\n\tcalll _forever_shell_glows@12\n\tretl");
}
}
static const uint8_t shell_glows_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x50, 0x83, 0xe8, 0x00};
REWRITE("Fireworks::MakeShells2", 0x85fd90, shell_glows_original, (void *)&forever_shell_glows_regs, &g_shell_glows);

// ---- DataExport::WriteArrays(this, out, data) (0xC44720): packed values written out as C source text --------------------
// this: the values to write (their kinds +0, a word each; names +8; how many +0x10) and those only declared (+4, +0xC, +0x14).
// A kind's low byte is its type, its high byte how many: past 0x7F up to that less 0x7F of them in a list, for a declared one 1
// a list as long as the next byte of the data says (nothing when that is 0). A declaration is "extern const ", the type's
// name (0x10F2C40), the name and, for a list, its length in brackets. Then each value, read from the data bit by bit: a bool
// (type 2) one bit, an int of 8 (0x25) or 32 bits (0x1D), from a place that is a multiple of its size (a list of bools from
// a whole byte); a list has its length first (a byte, or 32 bits for 32-bit ones), is left out when that is 0, and takes up the room of
// the most it could have. Another type stops at a breakpoint, then is passed over. A blank line after each part. ret 8.
namespace {
struct Text9 {
    uint32_t pad0, length, pad8;
    char *chars;
};
struct Export9 {
    const uint16_t *kinds, *declared_kinds;
    const Text9 *const *names, *const *declared_names;
    uint32_t count, declared_count;
};
struct SourceText9 {   // the text being written, one piece after another
    Text9 **out;
    // up to n characters added, made room for first (0xBD02B0: the text may move); a 0 among them ends them early, but the
    // length still grows by n
    void add(const char *s, uint32_t n) {
        ((void(__thiscall *)(void *, uint32_t))0xbd02b0)(out, (*out)->length + n + 1);
        char *const to = (*out)->chars + (*out)->length;
        uint32_t i = 0;
        for (; i < n && s[i]; i++) to[i] = s[i];
        to[i] = 0;
        (*out)->length += n;
    }
    SourceText9 &operator<<(const char *s) {
        uint32_t n = 0;
        while (s[n]) n++;
        add(s, n);
        return *this;
    }
    SourceText9 &operator<<(const Text9 *t) {
        add(t->chars, t->length);
        return *this;
    }
    SourceText9 &operator<<(int32_t number) {   // in the game's way (its _itoa)
        char digits[36];
        return *this << (const char *)((char *(__cdecl *)(int32_t, char *, int))0xde07de)(number, digits, 10);
    }
};
struct Bits9 {   // where the data has been read up to, in bits
    const uint8_t *data;
    uint32_t at;
    void align(uint32_t bits) { at = (at + bits - 1) & ~(bits - 1); }
    int32_t take(uint32_t bits) {
        const uint32_t from = at;
        at += bits;
        if (bits == 1) return (int8_t)data[from >> 3] >> (from & 7) & 1;
        return bits == 8 ? (int8_t)data[from >> 3] : ((const int32_t *)data)[from >> 5];
    }
};
}   // namespace
static volatile long g_array_writes;
static void __fastcall write_arrays(const Export9 *self, void *, Text9 **out, const uint8_t *data) {
    g_array_writes++;
    SourceText9 text = {out};
    Bits9 bits = {data, 0};
    for (uint32_t i = 0; i < self->declared_count; i++) {
        const uint16_t kind = self->declared_kinds[i];
        const uint32_t many = kind >> 8;
        uint32_t length = 0;
        if (many > 0x7f) {
            length = many - 0x7f;
        } else if (many == 1) {
            length = (uint8_t)bits.take(8);
            if (!length) continue;
        }
        text << "extern const " << ((const char *const *)0x10f2c40)[kind & 0xff] << " " << self->declared_names[i];
        if (length) text << "[" << (int32_t)length << "]";
        text << ";\n";
    }
    text << "\n";
    for (uint32_t i = 0; i < self->count; i++) {
        const uint16_t kind = self->kinds[i];
        const uint32_t type = kind & 0xff, many = kind >> 8;
        if (type != 2 && type != 0x1d && type != 0x25) {
            asm volatile("int3");
            continue;
        }
        const uint32_t size = type == 2 ? 1 : type == 0x1d ? 32 : 8, length_size = size == 32 ? 32 : 8;
        const char *const start = size == 1 ? "static const bool " : "static const int ";
        if (many > 0x7f) {
            bits.align(length_size);
            const uint32_t length = (uint32_t)bits.take(length_size);
            if (length) {
                text << start << self->names[i] << "[" << (int32_t)length << "] = { ";
                for (uint32_t k = 0; k < length; k++) {
                    if (k) text << ", ";
                    text << bits.take(size);
                }
                text << " };\n";
            }
            bits.at += (many - 0x7f - length) * size;
        } else {
            bits.align(size);
            text << start << self->names[i] << " = " << bits.take(size) << ";\n";
        }
    }
    text << "\n";
}
static const uint8_t write_arrays_original[] = {0x83, 0xec, 0x5c, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x8b, 0x51, 0x14};
REWRITE("DataExport::WriteArrays", 0xc44720, write_arrays_original, &write_arrays, &g_array_writes);
