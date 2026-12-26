// Many models put together into one list of corners and one of triangles, and drawn at once.
#pragma once
#include "references.h"

namespace {
enum : uint32_t { DEVICE = 0x13d0db8, STATS = 0x1400318, POOL = 0x10ffa14, WAY_SET = 0x13d2888, WAYS_PLACED = 0x10f2db0, WAYS = 0x10f2d70 };
struct Mesh { uint8_t unknown0[0x18]; int32_t corners, indices; void *points; const uint16_t *triangles; };
static_assert(sizeof(Mesh) == 0x28);
struct ModelOf {
    void **model;
    Mesh *mesh;
    const uint16_t *skin;
    ModelOf(uint32_t which, uint32_t mesh_of) {
        enum : uint32_t { MESHES = 0x3c, SKINS = 0x40 };
        model = tell<void **>(0x40c380, at<void *>(POOL), which);
        mesh = in<Mesh **>(*model, MESHES)[mesh_of];
        skin = in<const uint16_t **>(*model, SKINS)[mesh_of];
    }
    void ready() const { of(0xcc66b0, model); }
    uint32_t way(uint32_t ways) const { return at<uint32_t>(ways + (*skin + at<uint32_t>(WAY_SET) * 8) * 4); }
    void put(uint32_t *to) const { ((void(__fastcall *)(void *, const uint16_t *, void *, uint32_t *))(uintptr_t)way(WAYS))(model[1], skin + 1, mesh->points, to); }
    void put_at(void *place, uint32_t *to) const {
        const float moved[2] = {0, 0}, sized[2] = {1, 1};
        ((void(__fastcall *)(void *, const float *, void *, const float *, const uint16_t *, void *, uint32_t *))(uintptr_t)way(WAYS_PLACED))(model[1], sized, place, moved, skin + 1, mesh->points, to);
    }
};
struct Buffer {   // (counted; its first function ends it)
    void *its;
    uint32_t many;
    template <class T, class F> bool filled(F fill) {
        enum : uint32_t { FILLED = 8, FILLED_DONE = 0xc };
        T *const to = (T *)(uintptr_t)ask(its, FILLED, 0u, many, 0u);
        if (!to) return false;
        fill(to);
        ask(its, FILLED_DONE);
        return true;
    }
    void released() {
        if (!--in<uint16_t>(its, 4)) ask(its, 0, 1u);
    }
};
// put: each model's corners from `to`, by its number, giving its mesh; order: its corners' numbers, giving how many they are
template <class C, class I> void drawn_together(uint32_t corners, uint32_t indices, int32_t many, C put, I order) {
    const uint32_t FLOATS = 9, LIST = 3;   // (of a corner)
    Buffer vertices = {((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(corners, 0x1205, 3), corners};
    const bool are_corners = vertices.filled<uint32_t>([&](uint32_t *to) {
        for (int32_t i = 0; i < many; i++) to += put(i, to)->corners * FLOATS;
    });
    Buffer triangles = {((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(indices, LIST), indices};
    const bool are_indices = triangles.filled<uint16_t>([&](uint16_t *to) {
        uint32_t before = 0;
        for (int32_t i = 0; i < many; i++) before += order(i, to, (uint16_t)before)->corners;
    });
    if (are_corners && are_indices) {
        void *const drawn = (void *)(uintptr_t)((uint32_t(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(LIST, vertices.its, triangles.its, indices, 0, 0, 0, 0, 0, 0);
        ask(at<void *>(DEVICE), 0x44, drawn);
        tell(0xcd63a0, (void *)STATS, drawn, 1u);
        if (!--in<uint16_t>(drawn, 4)) ask(drawn, 4);
    }
    vertices.released();
    triangles.released();
}
void in_order(const Mesh *mesh, const uint16_t *from, uint16_t *&to, uint16_t before) {
    for (int32_t i = 0; i < mesh->indices; i++) *to++ = from[i] + before;
}
}   // namespace
