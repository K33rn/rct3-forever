// Models written into the card's memory (card_buffers.h): their vertices moved to where they are, their triangles' numbers after
// those of the models before. The orders in which sums are added differ from one of the game's copies to the next (exact_math.h).
#pragma once
#include "card_buffers.h"
#include "exact_math.h"

namespace {
struct ModelVertex { float at[3], normal[3]; uint32_t colour; float u, v; };
template <class NUMBER> struct ModelOf { uint32_t words[4]; uint32_t how; uint32_t word14; int32_t vertex_count, number_count; const ModelVertex *vertices; const NUMBER *numbers; };
using Model = ModelOf<uint32_t>;
static_assert(sizeof(ModelVertex) == 0x24, "as the card has it");
using Matrix = const float (*)[4];
enum How : uint32_t { ANIMATED = 0xa, FIRST = 0x10, SECOND = 0x20, THIRD = 0x40, ON_GROUND = 0x1000, UP_WALLS = 0x4000 };

// a normal's three sums
template <int X, int Y, int Z> struct Order {
    static void turn(const ModelVertex &from, Matrix m, ModelVertex &to) {
        const auto axis = [&](int i, int c) { return (Exact)from.normal[i] * m[i][c]; };
        const Exact none = 0.0f;
        const float x = kept(summed<X>(axis(0, 0), axis(1, 0), axis(2, 0)) + m[3][0] * none), y = kept(summed<Y>(axis(0, 1), axis(1, 1), axis(2, 1)) + m[3][1] * none),
                    z = kept(summed<Z>(axis(0, 2), axis(1, 2), axis(2, 2)) + m[3][2] * none);
        to.normal[0] = x, to.normal[1] = y, to.normal[2] = z;
    }
};
// where the vertex comes to; how far along the third axis is given before it is rounded
template <int X = 210, int Y = 210, int Z = 210> Exact vertex_moved(const ModelVertex &from, Matrix m, ModelVertex &to) {
    const auto axis = [&](int i, int c) { return (Exact)from.at[i] * m[i][c]; };
    const Exact z = summed<Z>(axis(0, 2), axis(1, 2), axis(2, 2)) + m[3][2];
    to.at[0] = kept(summed<X>(axis(0, 0), axis(1, 0), axis(2, 0)) + m[3][0]), to.at[1] = kept(summed<Y>(axis(0, 1), axis(1, 1), axis(2, 1)) + m[3][1]), to.at[2] = kept(z);
    return z;
}
inline uint32_t opaque_bits(float opaque) {   // (never quite all)
    const uint32_t level = opaque <= 0.0f ? 0 : opaque >= 1.0f ? 0xfe : (uint32_t)whole((Exact)opaque * 254.0f);
    return level << 24;
}
// NORMAL: an Order; PLACE_YZ: the order of the place's second and third sums; CLEAR: how much is seen through it is given
template <class NORMAL, bool CLEAR, int PLACE_YZ = 210> Exact vertex_put(const ModelVertex &from, Matrix where, uint32_t opaque, ModelVertex &to) {
    const Exact z = vertex_moved<210, PLACE_YZ, PLACE_YZ>(from, where, to);
    NORMAL::turn(from, where, to);
    to.colour = CLEAR ? (from.colour & 0xffffff) | opaque : from.colour;
    return z;
}
inline void part_of_picture(uint32_t in_picture, float *times, float *plus) { tell(0x498840, *(void **)0x12f46a4, in_picture, times, plus); }
struct Placed { uint32_t word0; float x, z, times_u, times_v; };   // where a picture lies on the ground
inline void place_on_ground(Placed &placed, uint32_t picture, uint32_t how) {
    tell(0x42d200, &placed);
    tell(0x42dea0, *(void **)0x1103be0, &placed, picture, how);
}
// what has a moving picture: the part of it that is shown now
template <class NORMAL, bool CLEAR, int PLACE_YZ = 210> ModelVertex *moving_written(const Model &model, Matrix where, uint32_t in_picture, uint32_t opaque, ModelVertex *to) {
    float times[2], plus[2];
    part_of_picture(in_picture, times, plus);
    const ModelVertex *from = model.vertices;
    for (int32_t k = 0; k < model.vertex_count; k++, from++, to++) {
        vertex_put<NORMAL, CLEAR, PLACE_YZ>(*from, where, opaque, *to);
        to->u = kept((Exact)times[0] * from->u + plus[0]), to->v = kept((Exact)times[1] * from->v + plus[1]);
    }
    return to;
}
// the others: one of the three ways its picture is moved, or none
template <class NORMAL, bool CLEAR> ModelVertex *still_written(const Model &model, Matrix where, const float (*moved)[4][4], uint32_t opaque, ModelVertex *to) {
    Matrix m = (Matrix)0x10f2fa0;
    if (moved && model.how & (FIRST | SECOND | THIRD)) m = moved[model.how & FIRST ? 0 : model.how & SECOND ? 1 : 2];
    const ModelVertex *from = model.vertices;
    for (int32_t k = 0; k < model.vertex_count; k++, from++, to++) {
        vertex_put<NORMAL, CLEAR>(*from, where, opaque, *to);
        const Exact u = from->u, v = from->v;
        to->u = kept((u * m[0][0] + v * m[1][0]) + m[2][0]), to->v = kept((v * m[1][1] + u * m[0][1]) + m[2][1]);
    }
    return to;
}
// the numbers of each model's triangles, after those of the models before
template <class MODEL_OF> bool numbers_copied(void *numbers, uint32_t count, const int32_t &pieces, MODEL_OF model_of) {
    uint16_t *to = card_opened<uint16_t>(numbers, count);
    if (!to) return false;
    uint16_t before = 0;
    for (int32_t i = 0; i < pieces; i++) {
        const auto *const model = model_of(i);
        for (int32_t k = 0; k < model->number_count; k++) *to++ = (uint16_t)(model->numbers[k] + before);
        before = (uint16_t)(before + model->vertex_count);
    }
    card_closed(numbers);
    return true;
}
}   // namespace
