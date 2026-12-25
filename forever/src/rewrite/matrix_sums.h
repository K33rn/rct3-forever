// Matrices multiplied as the game's compiler laid each sum out: the order its four products are added in, which the last bit depends on.
#pragma once
#include "exact_math.h"

namespace {
struct Matrix4 { float m[4][4]; };
using Orders4 = const char *const[4][4];   // for each number, the order of its products ("3210": the last first)

inline Exact row_by(const float *row, const Matrix4 &by, int column, const char *order) {
    Exact sum = (Exact)row[order[0] - '0'] * by.m[order[0] - '0'][column];
    for (int k = 1; order[k]; k++) sum += (Exact)row[order[k] - '0'] * by.m[order[k] - '0'][column];
    return sum;
}
inline Matrix4 multiplied(const Matrix4 &a, const Matrix4 &b, Orders4 &orders) {
    Matrix4 to;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) to.m[r][c] = kept(row_by(a.m[r], b, c, orders[r][c]));
    return to;
}
}   // namespace
