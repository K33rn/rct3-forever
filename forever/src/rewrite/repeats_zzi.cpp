// The runner of the small programs that move things, and how open a ride is on each of its sides.
#include "land_heights.h"
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzi;

struct Point { float x, y, z; };
struct Vector { Exact x, y, z; };
enum : int { ZY_X = 210, XZ_Y = 201 };

// ---- 0xc2cb20: a program run: words of code, a stack, and numbers in banks (a place is a bank and which number there) ---------------------------------------
struct Arguments {   // what a program gives to a function of the game's
    uint32_t calls = 0xfb01c8;
    float *all;
    uint32_t unknown = 1;
    explicit Arguments(float *from) : all(from) {}
};
struct Shared {
    uint32_t unknown[2];
    Matrix4 *first;
    int32_t times;
};
struct Runner {
    void **table;
    float **banks;
    struct { uint32_t unknown[2]; const int32_t *code; } *program;
    uint32_t unknown[6];
    Shared *shared;
    float *stack;

    float *place(int32_t which) const { return banks[which >> 16] + (which & 0xffff); }
    Matrix4 &matrix(int32_t which) const { return *(Matrix4 *)place(which); }
};
static_assert(__builtin_offsetof(Runner, shared) == 0x24 && __builtin_offsetof(Runner, stack) == 0x28);
enum Code : uint8_t {
    STORE = 0, STORE_POINT = 2, STORE_MANY, JUMP_IF_NOT, END = 6, NUMBER, NUMBERS = 10, LOAD, LOAD_POINT = 13, LOAD_MANY, AGAIN = 20, BURY = 24, ADD = 27, ADD_POINTS, SUBTRACT = 30, MULTIPLY = 33, SCALE_POINT,
    EQUAL = 38, GREATER = 46, SHIFTED = 55, NOT = 81, TO_WHOLE = 88, FROM_WHOLE, SINE, COSINE, ASK, ASK_POINT, TELL_MATRIX = 95, BONE = 98, JOINT = 100, MOVED, MOVED_BY_TWO, MOVED_BY_THREE, MOVED_BY_FOUR
};
const float HALF_TURN = 3.14159274f;
Point rounded(const Vector &v) { return {kept(v.x), kept(v.y), kept(v.z)}; }
template <int X, int Y, int Z> Vector moved(const Point &p, const Matrix4 &by) {
    const float(&m)[4][4] = by.m;
    return {summed<X>((Exact)p.x * m[0][0], (Exact)p.y * m[1][0], (Exact)p.z * m[2][0]) + m[3][0], summed<Y>((Exact)p.x * m[0][1], (Exact)p.y * m[1][1], (Exact)p.z * m[2][1]) + m[3][1],
            summed<Z>((Exact)p.x * m[0][2], (Exact)p.y * m[1][2], (Exact)p.z * m[2][2]) + m[3][2]};
}
// a point as two to four matrices move it, each by its weight; the last has what is left
struct Weighed {
    Point at;
    int32_t to;
    struct { int32_t matrix; float weight; } by[4];
};
Point moved_by_all(const Runner &runner, const Weighed &code, int count) {
    Vector parts[4];
    Exact left = 1.0f;
    for (int i = 0; i < count; i++) {
        const bool is_last = i == count - 1;
        const Exact weight = is_last ? left : (Exact)code.by[i].weight;
        const Matrix4 &by = runner.matrix(code.by[i].matrix);
        Vector v = count == 4 ? moved<ZY_X, XZ_Y, XZ_Y>(code.at, by) : moved<ZY_X, ZY_X, ZY_X>(code.at, by);
        // (which steps were rounded, as the compiler left them)
        if (count > 2 || is_last) v.z = kept(v.z);
        if (count == 2) v.y = kept(v.y);
        if (count == 2 && !is_last) v.x = kept(v.x);
        v = {kept(v.x * weight), v.y * weight, v.z * weight};
        if (count == 2 || i) v.y = kept(v.y);
        if (i != (count == 2 ? 0 : 1)) v.z = kept(v.z);
        parts[i] = v, left = left - weight;
    }
    Vector sum = parts[0];
    for (int i = 1; i < count; i++) sum = {kept(sum.x + parts[i].x), kept(sum.y + parts[i].y), sum.z + parts[i].z};
    return rounded(sum);
}
// a bone put where its first joint is, turned by its two others
void bone_placed(const Runner &runner, const int32_t *code) {
    const Point &at = *(const Point *)runner.place(code[13]), &one = *(const Point *)runner.place(code[14]), &other = *(const Point *)runner.place(code[15]);
    const float(&rest)[4][3] = *(const float(*)[4][3])(code + 1);
    const Point ahead = {kept((Exact)one.x - at.x), kept((Exact)one.y - at.y), kept((Exact)one.z - at.z)}, across = {kept((Exact)other.x - at.x), kept((Exact)other.y - at.y), kept((Exact)other.z - at.z)};
    float turned[3][4] = {{0, 0, 0, 3.40282347e+38f}, {0, 0, 0, 3.40282347e+38f}, {0, 0, 0, 3.40282347e+38f}};
    tell(0xbedac0, turned, &ahead, &across);
    const float from[3] = {at.x, at.y, at.z};
    Matrix4 made;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 3; c++) made.m[r][c] = kept(summed<ZY_X>((Exact)rest[r][0] * turned[0][c], (Exact)rest[r][1] * turned[1][c], (Exact)rest[r][2] * turned[2][c]) + (r == 3 ? (Exact)from[c] : c == 2 ? (Exact)from[c] * 0.0f : (Exact)kept((Exact)from[c] * 0.0f)));
        const Exact none = summed<ZY_X>(rest[r][0], rest[r][1], rest[r][2]) * 0.0f;
        made.m[r][3] = kept(r == 3 ? none + 1.0f : none);
    }
    runner.matrix(code[0]) = made;
}
// a joint put at a point: at rest it lies in its parent's as a turn says; first turned back, turned about its own axes, then put there
void joint_placed(const Runner &runner, const int32_t *code, uint32_t axes, float *&top) {
    const float *const back = (const float *)code + 1, (&rest)[3][3] = *(const float(*)[3][3])(code + 5);
    const Matrix4 &parent = runner.matrix(code[14]);
    Matrix4 at;
    static const char *const ORDERS[3][4] = {{"102", "210", "201", "102"}, {"210", "210", "201", "102"}, {"201", "102", "201", "210"}};
    for (int c = 0; c < 4; c++) {
        const float none = kept((Exact)parent.m[3][c] * 0.0f);
        for (int r = 0; r < 3; r++) at.m[r][c] = kept(row_by(rest[r], parent, c, ORDERS[r][c]) + none);
        at.m[3][c] = kept(((Exact)parent.m[0][c] + parent.m[1][c] + parent.m[2][c]) * 0.0f + parent.m[3][c]);
    }
    const uint32_t TURNS[3] = {0xc20710, 0xc20680, 0xc207a0};
    for (int i = 0; i < 3; i++)
        if (axes >> i & 1) tell(TURNS[i], &at, kept((Exact)*top-- * HALF_TURN));
    const Point &to = *(const Point *)runner.place(code[4]);
    at.m[3][0] = to.x, at.m[3][1] = to.y, at.m[3][2] = to.z;
    Matrix4 made;
    for (int c = 0; c < 4; c++) {
        const Exact exact_none = (Exact)at.m[3][c] * 0.0f, none = c == 1 ? (Exact)kept(exact_none) : exact_none;
        for (int r = 0; r < 3; r++) {
            const float column[3] = {rest[0][r], rest[1][r], rest[2][r]};
            made.m[r][c] = kept(row_by(column, at, c, r == 0 && c ? "201" : "210") + none);
        }
        made.m[3][c] = kept(row_by(back, at, c, "210") + at.m[3][c]);
    }
    runner.matrix(code[0]) = made;
}
void __fastcall program_run(Runner *self) {
    g_repeats_zzi++;
    if (!self->program) return;
    const uint32_t began = singleton<uint32_t>(0xc1a8c0);
    if (Shared *const shared = self->shared) {
        *shared->first = *(const Matrix4 *)self->banks[0];
        shared->times++;
    }
    const int32_t *code = self->program->code;
    float *top = self->stack - 1;
    const auto whole_at = [](float *at) -> int32_t & { return *(int32_t *)at; };
    const auto moves = [](uint32_t *to, const uint32_t *from, int32_t count) { for (int32_t i = 0; i < count; i++) to[i] = from[i]; };
    for (bool is_done = false; !is_done;) {
        const uint32_t word = (uint32_t)*code++;
        switch (word & 0xff) {
        case STORE: whole_at(self->place(code[0])) = whole_at(top--), code++; break;
        case STORE_POINT: moves((uint32_t *)self->place(code[0]), (const uint32_t *)top - 2, 3), top -= 3, code++; break;
        case STORE_MANY: moves((uint32_t *)self->place(code[1]), (const uint32_t *)top - code[0] + 1, code[0]), top -= code[0], code += 2; break;
        case JUMP_IF_NOT: code += whole_at(top--) ? 1 : 1 + code[0]; break;
        case END: is_done = true; break;
        case NUMBER: whole_at(++top) = *code++; break;
        case NUMBERS: moves((uint32_t *)top + 1, (const uint32_t *)code + 1, code[0]), top += code[0], code += 1 + code[0]; break;
        case LOAD: whole_at(++top) = whole_at(self->place(*code++)); break;
        case LOAD_POINT: moves((uint32_t *)top + 1, (const uint32_t *)self->place(*code++), 3), top += 3; break;
        case LOAD_MANY: moves((uint32_t *)top + 1, (const uint32_t *)self->place(code[1]), code[0]), top += code[0], code += 2; break;
        case AGAIN: top++, whole_at(top) = whole_at(top - 1); break;
        case BURY: {   // the second put under so many
            const int32_t second = whole_at(top - 1), count = *code++;
            for (int32_t i = 0; i < count - 1; i++) whole_at(top - i) = whole_at(top - i - 1);
            whole_at(top - count + 1) = second;
            break;
        }
        case ADD: top--, *top = kept((Exact)top[0] + top[1]); break;
        case ADD_POINTS: top -= 3; for (int i = -2; i <= 0; i++) top[i] = kept((Exact)top[i + 3] + top[i]); break;
        case SUBTRACT: top--, *top = kept((Exact)top[0] - top[1]); break;
        case MULTIPLY: top--, *top = kept((Exact)top[0] * top[1]); break;
        case SCALE_POINT: top--; for (int i = -2; i <= 0; i++) top[i] = kept((Exact)top[i] * top[1]); break;
        case EQUAL: top--, whole_at(top) = whole_at(top) == whole_at(top + 1); break;
        case GREATER: top--, whole_at(top) = top[0] > top[1]; break;
        case SHIFTED: top--, whole_at(top) = (int32_t)((uint32_t)whole_at(top) << (whole_at(top + 1) & 31)); break;
        case NOT: whole_at(top) = whole_at(top) == 0; break;
        case TO_WHOLE: whole_at(top) = whole(*top); break;
        case FROM_WHOLE: *top = kept((Exact)whole_at(top)); break;
        case SINE:
        case COSINE: {
            Exact v = (Exact)*top * HALF_TURN;
            if ((word & 0xff) == SINE) __asm__("fsin" : "+t"(v));
            else __asm__("fcos" : "+t"(v));
            *top = kept(v);
            break;
        }
        case ASK: {
            top -= code[0] - 1;
            const Arguments given(top);
            *top = kept(ask<Exact>(self, 0x10, code[1], &given)), code += 2;
            break;
        }
        case ASK_POINT: {
            top -= code[0];
            const Arguments given(top + 1);
            struct { Point at; float unknown = 3.40282347e+38f; } found;
            ask(self, 0xc, &found, code[1], &given);
            for (int i = 2; i < 4; i++)
                if (code[i] >= 0) *(Point *)self->place(code[i]) = found.at;
            code += 4;
            break;
        }
        case TELL_MATRIX: ask(self, 8, self->place(code[1]), code[0]), code += 2; break;
        case BONE: bone_placed(*self, code), code += 16; break;
        case JOINT: joint_placed(*self, code, word >> 16 & 7, top), code += 15; break;
        case MOVED:
        case MOVED_BY_TWO:
        case MOVED_BY_THREE:
        case MOVED_BY_FOUR: {
            code = (const int32_t *)(((uintptr_t)code + 15) & ~(uintptr_t)15);
            const Weighed &by = *(const Weighed *)code;
            const int count = (int)(word & 0xff) - MOVED + 1;
            *(Point *)self->place(by.to) = count == 1 ? rounded(moved<ZY_X, XZ_Y, XZ_Y>(by.at, self->matrix(by.by[0].matrix))) : moved_by_all(*self, by, count);
            code += 3 + 2 * count;
            break;
        }
        default: ((void(__cdecl *)(uint32_t, uint32_t))0xc34850)(0xfb01e8, word);
        }
    }
    *(volatile uint32_t *)0x13e4944 = *(volatile uint32_t *)0x13e4944 + (singleton<uint32_t>(0xc1a8c0) - began), ++*(volatile uint32_t *)0x13e4940;
}

// ---- 0xb63260: how open a ride is on each side: more for each square near it that nothing of its own stands on, and for each from where there is much to see --
struct OpenSides {
    uint8_t unknown[0x7c];
    float sides[4];   // up, left, down, right
    uint8_t unknown_two[0x2c];
    int32_t ride;
};
static_assert(__builtin_offsetof(OpenSides, ride) == 0xb8);
int32_t __fastcall open_sides(OpenSides *self, uint32_t, uint8_t *thing, uint32_t what) {
    g_repeats_zzi++;
    int32_t open = 0;
    const uint32_t x = field(thing, 0x80), z = field(thing, 0x88);
    const LandHeights &land = *land_heights();
    uint8_t column_at, row_at;
    tell(0x8bcc90, (void *)&land, x, z, &column_at, &row_at);
    const uint8_t last_row = (uint8_t)(land.deep - 1), last_column = (uint8_t)(land.wide - 1);
    const float height = third_of(field<float>(field<void *>(thing, 0xe4), 0x10));
    BuiltSquares *const map = BuiltSquares::it();
    const volatile int32_t &half = at<const volatile int32_t>(0x10f294c), &most = at<const volatile int32_t>(0x10f2944), &nearest = at<const volatile int32_t>(0x10f2948);
    // each side: which way it is, and where its number is
    static const struct { int8_t column, row, side; } SIDES[4] = {{0, -1, 0}, {0, 1, 2}, {1, 0, 3}, {-1, 0, 1}};
    for (const auto &side : SIDES) {
        const auto first = [&](int way) -> int32_t { return way == 0 ? -half : way > 0 ? nearest : -most; };
        const auto last = [&](int way) -> int32_t { return way == 0 ? half : way > 0 ? most : -nearest; };
        for (int32_t column = column_at + first(side.column); column <= column_at + last(side.column); column++)
            for (int32_t row = row_at + first(side.row); row <= row_at + last(side.row); row++) {
                float &much = self->sides[side.side];
                if (!(row < last_row && row >= 1 && column < last_column && column >= 1 && map->is_way(column_at, row_at, column, row) && map->filled_by(self->ride, column, row, height))) much = kept((Exact)at<float>(0x10f2938) + much), open++;
                const bool is_next = side.row ? row == row_at + side.row : column == column_at + side.column;
                singleton(0x491140);
                if (((uint8_t(__fastcall *)(int32_t, int32_t, uint32_t, uint32_t))0xb98d70)(column, row, is_next ? 2 : 1, what)) much = kept((Exact)at<float>(0x10f293c) + much);
            }
    }
    return open;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc2cb20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x06, 0x00, 0xea, 0x00, 0x64};
REWRITE("RepeatsZZI::ProgramRun", 0xc2cb20, first_0xc2cb20, (&program_run), &g_repeats_zzi);
static const uint8_t first_0xb63260[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x57, 0x8b, 0x7d};
REWRITE("RepeatsZZI::OpenSides", 0xb63260, first_0xb63260, (&open_sides), &g_repeats_zzi);
