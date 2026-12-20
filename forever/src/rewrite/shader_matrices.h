// The shader constants that hold the matrices (where things are seen from, and each bone's), and what of them changed.
// Each place in the game that sets them adds the products up in its own order.
#pragma once
#include "exact_math.h"

namespace {
typedef float Matrix[4][4];
struct SeenFrom {
    uint32_t bones;          // how many matrices of bones follow
    uint32_t unknown[3];
    Matrix world;            // +0x10
    Matrix view;             // +0x50
    Matrix other;            // +0x90
    Matrix bone[1];          // +0xd0
};
struct ShaderConstants {
    uint8_t unknown[0x1d60];
    Matrix other;            // +0x1d60
    float seen[0xb8];        // +0x1da0: the matrices turned on their side, three rows for each bone
    uint32_t first, end;     // +0x2080: the constants changed
    uint8_t changed;         // +0x2088

    void changed_from(uint32_t from, uint32_t to) {
        if (first > from) first = from;
        if (end < to) end = to;
    }
};
static_assert(__builtin_offsetof(ShaderConstants, first) == 0x2080 && __builtin_offsetof(ShaderConstants, changed) == 0x2088, "layout");
enum { kOtherAt = 0x2f, kSeenAt = 0x33 };   // where each starts

// A row times a column, the products added in an order given as four digits
Exact row_by_column(const float *row, const Matrix &m, int column, const char *order) {
    Exact sum = (Exact)row[order[0] - '0'] * m[order[0] - '0'][column];
    for (int k = 1; k < 4; k++) sum += (Exact)row[order[k] - '0'] * m[order[k] - '0'][column];
    return sum;
}

struct SumOrders {
    const char *boned[4][4], *still[4][4];   // world by view: with bones, and without
    const char *bone[2][4];                  // a bone by those: its first row, and the others
};
void set_seen(ShaderConstants *to, const SeenFrom *from, const SumOrders &orders) {
    if (!from->bones) {
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++) to->seen[4 * c + r] = (float)row_by_column(from->world[r], from->view, c, orders.still[r][c]);
        to->changed_from(kSeenAt, kSeenAt + 3);
        return;
    }
    Matrix seen;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) seen[r][c] = kept(row_by_column(from->world[r], from->view, c, orders.boned[r][c]));
    for (uint32_t b = 0; b < from->bones; b++) {
        float *out = to->seen + 12 * b;   // (a fourth row is written too: the next bone's first takes its place)
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++) out[4 * c + r] = (float)row_by_column(from->bone[b][r], seen, c, orders.bone[r > 0][c]);
    }
    to->changed_from(kSeenAt, (from->bones + 0x11) * 3);
}
void set_other(ShaderConstants *to, const SeenFrom *from) {
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) to->other[c][r] = from->other[r][c];
    to->changed_from(kOtherAt, kSeenAt);
}
}   // namespace
