// Scenery instances and the batches their meshes are drawn from: shared by SceneryRenderer::AddInstance (hand9.cpp, which
// explains the layouts) and SceneryRenderer::CollectInstances (hand9b.cpp).
#pragma once
#include "rewrite.h"
#include <stddef.h>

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
void add_solid(const Instance9 &in, uint32_t level, Group9 *group, const Mesh9 &mesh, int32_t place, uint32_t pose, bool no_negative = false) {
    uint8_t *const part = part_of(in, level, group, place);
    const int32_t ready = in.ready[level][place];
    List9 *list;
    if (no_negative ? ready >= 0 : ready != -1) {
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

// solid meshes, and (with `to`) the see-through ones handed out. no_negative: a still mesh's ready-made number may be any
// negative one for none, not only -1 (as in CollectInstances).
void add_solid_pass(const Model9 *model, uint32_t level, const Instance9 &in, Handed9 *to, bool no_negative = false) {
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
            add_solid(in, level, group, mesh, i, pose, no_negative && !moving);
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
