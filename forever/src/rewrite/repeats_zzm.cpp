// The land: how its paints run into each other, what is drawn again where it was changed, where a ball first meets it; and water flowing between two patches.
#include "land_heights.h"
#include <cstring>

namespace {

volatile long g_repeats_zzm;

struct Point { float x, y, z; };
struct LandPatch {   // up to 32 squares each way, drawn at once
    uint8_t left, top, right, bottom;
    uint8_t unknown[0x14];
    void *corners[2];   // of its two layers, as the card has them
    uint32_t unknown_two;
    const uint32_t (*pictures[2])[2];
    uint32_t *paints;   // for each square, a bit for each paint there is some of
};
static_assert(__builtin_offsetof(LandPatch, corners) == 0x18 && __builtin_offsetof(LandPatch, pictures) == 0x24 && sizeof(LandPatch) == 0x30 || sizeof(void *) != 4);
struct LandSquare {
    float heights[4];
    uint8_t paint, unknown[2], broken;   // (to which of its neighbours it is not joined)
    uint32_t unknown_two;
};
static_assert(sizeof(LandSquare) == 0x18);
struct Land {
    void **table;
    uint8_t wide, deep, unknown[6];
    float left, top, square_wide, square_deep, by_wide, by_deep;
    LandSquare *squares;
    uint8_t unknown_two[0x14];
    uint8_t patches_wide, patches_deep, unknown_three[2];
    uint8_t *patches;
    int32_t paints;
    uint8_t unknown_four[0xc];
    uint8_t *strengths;   // of each paint at each square's corners
    float *room;          // for a square's
    uint8_t unknown_five[0x34];
    float across[4], unknown_six[4], down[4];

    LandSquare &square(int32_t column, int32_t row) const { return squares[row * wide + column]; }
    LandPatch &patch(int32_t column, int32_t row) const { return *(LandPatch *)(patches + (row * patches_wide + column) * 0x34); }
};
static_assert(__builtin_offsetof(Land, squares) == 0x24 && __builtin_offsetof(Land, patches_wide) == 0x3c && __builtin_offsetof(Land, paints) == 0x44 && __builtin_offsetof(Land, strengths) == 0x54);
static_assert(__builtin_offsetof(Land, across) == 0x90 && __builtin_offsetof(Land, down) == 0xb0);

// ---- 0x8c2e10: how strong each paint is at the corners of some squares: a paint that runs into others takes its share of those around a corner ----------------------
void __thiscall paints_mixed(Land *self, uint32_t left, uint32_t top, uint32_t right, uint32_t bottom) {
    g_repeats_zzm++;
    struct Paint { uint8_t unknown[0x10], runs; uint8_t unknown_two[3]; };
    // the squares round one: which way, and which of its corners (two bits: right, down) they share
    static const struct { int8_t column, row; uint8_t corners; } AROUND[8] = {{-1, 0, 0b0101}, {1, 0, 0b1010}, {0, -1, 0b0011}, {0, 1, 0b1100}, {-1, -1, 0b0001}, {1, -1, 0b0010}, {-1, 1, 0b0100}, {1, 1, 0b1000}};
    float *const weights[4] = {self->room, self->room + self->paints, self->room + self->paints * 2, self->room + self->paints * 3};
    for (int32_t row = (uint8_t)top; row <= (int32_t)(uint8_t)bottom; row++)
        for (int32_t column = (uint8_t)left; column <= (int32_t)(uint8_t)right; column++) {
            const LandSquare &square = self->square(column, row);
            const LandPatch &patch = self->patch(column / 32, row / 32);
            memset(self->room, 0, (uint32_t)self->paints * 16);
            const Paint *const paints = at<const Paint *>(0x1311614);
            for (float *const its : weights) its[square.paint] = kept((Exact)its[square.paint] + 1.0f);
            if (paints[square.paint].runs) {
                for (int i = 0; i < 8; i++) {
                    const int32_t c = column + AROUND[i].column, r = row + AROUND[i].row;
                    if (c < 0 || r < 0 || c >= self->wide || r >= self->deep) continue;
                    uint8_t paint = square.paint;
                    if (square.broken >> i & 1) {
                        const uint8_t other = self->square(c, r).paint;
                        if (paints[other].runs) paint = other;
                    }
                    for (int k = 0; k < 4; k++)
                        if (AROUND[i].corners >> k & 1) weights[k][paint] = kept((Exact)weights[k][paint] + 1.0f);
                }
                for (float *const its : weights) {
                    Exact sum = 0;
                    for (int32_t i = 0; i < self->paints; i++) sum += its[i];
                    const float by = kept(1.0f / sum);
                    for (int32_t i = 0; i < self->paints; i++) its[i] = kept((Exact)by * its[i]);
                }
            }
            uint32_t &there = patch.paints[(row - patch.top) * (patch.right - patch.left + 1) - patch.left + column];
            there = 0;
            for (int32_t i = 0; i < self->paints; i++) {
                uint8_t *const strengths = self->strengths + ((i * self->deep + row) * self->wide + column) * 4;
                for (int k = 0; k < 4; k++) {
                    const uint8_t much = (uint8_t)whole(kept(below(kept((Exact)weights[k][i] * 255.5f))));
                    if (much) there |= 1u << (i & 31);
                    strengths[k] = much;
                }
            }
        }
}

// ---- 0x8c3a10: land drawn anew where its heights were changed: the patches whose shadow falls there told, then the corners given to the card again --------------------
struct Range {   // a number's place in one: below, in and above it, of all those tried
    float least = 1e9f, most = -1e9f;
    bool is_below = false, is_in = false, is_above = false;
    void take(float v) { least = least > v ? v : least, most = most < v ? v : most; }
    void look(Exact v) {
        if (v < least) is_below = true;
        if (v >= least && v <= most) is_in = true;
        if (v > most) is_above = true;
    }
    bool crosses() const { return is_in || (is_below && is_above); }
};
struct CardCorner { float x, y, z; uint32_t colour, picture[2]; };
void __thiscall land_changed(Land *self, uint32_t left_given, uint32_t top_given, uint32_t right_given, uint32_t bottom_given) {
    g_repeats_zzm++;
    const uint8_t left = (uint8_t)left_given, top = (uint8_t)top_given, right = (uint8_t)right_given, bottom = (uint8_t)bottom_given;
    const auto across_at = [&](int32_t column) { return kept((Exact)column * self->square_wide + self->left); };
    const auto down_at = [&](int32_t row) { return (Exact)row * self->square_deep + self->top; };
    const auto on = [](const float (&way)[4], float x, Exact z) { return z * way[2] + (Exact)x * way[0]; };
    // (one more square on each side)
    const int32_t columns[2] = {left ? left - 1 : 0, (right >= self->wide - 1 ? right : right + 1) + 1}, rows[2] = {top ? top - 1 : 0, (bottom >= self->deep - 1 ? bottom : bottom + 1) + 1};
    Range across, down;
    for (int k = 0; k < 4; k++) {
        const float x = across_at(columns[k & 1]);
        const Exact z = down_at(rows[k >> 1]);
        across.take(kept(on(self->across, x, z))), down.take(kept(on(self->down, x, kept(z))));
    }
    for (int32_t j = 0; j < self->patches_deep; j++)
        for (int32_t i = 0; i < self->patches_wide; i++) {
            const LandPatch &patch = self->patch(i, j);
            Range over = across, along = down;
            for (int k = 0; k < 4; k++) {
                const float x = across_at(k & 1 ? patch.right + 1 : patch.left);
                const Exact z = down_at(k >> 1 ? patch.bottom + 1 : patch.top);
                over.look(on(self->across, x, z)), along.look(on(self->down, x, z));
            }
            if (!over.crosses()) continue;
            if (along.is_in || along.is_below) tell(0x8bfa60, self, (uint32_t)(j * self->patches_wide + i) | 0x10000000);
            if (along.is_in || along.is_above) tell(0x8bfa60, self, (uint32_t)(j * self->patches_wide + i));
        }
    const int32_t last_down = bottom >> 5, last_across = right >> 5;
    for (int32_t j = top >> 5; j <= last_down; j++)
        for (int32_t i = left >> 5; i <= last_across; i++) {
            LandPatch &patch = self->patch(i, j);
            const int32_t from_x = left > patch.left ? left : patch.left, from_z = top > patch.top ? top : patch.top, to_x = right < patch.right ? right : patch.right, to_z = bottom < patch.bottom ? bottom : patch.bottom;
            for (int layer = 0; layer < 2; layer++) {
                void *const corners = ask<void *>(patch.corners[layer], 0x10, 0u);
                const int32_t wide = patch.right - patch.left + 1, first = (from_z - patch.top) * wide + from_x - patch.left;
                CardCorner *row = ask<CardCorner *>(corners, 8, first * 4, ((to_z - from_z) * wide + to_x - from_x + 1) * 4, 0u);
                if (row)
                    for (int32_t z = from_z; z <= to_z; z++, row += ((int32_t)patch.right - patch.left + 1) * 4) {
                        CardCorner *to = row;
                        for (int32_t x = from_x; x <= to_x; x++) {
                            const LandSquare &square = self->square(x, z);
                            const int32_t its = ((z - patch.top) * (patch.right - patch.left + 1) - patch.left + x) * 4;
                            float upright[4][4];   // (found out, and not used)
                            ask(self, 0x30, upright, x, z);
                            for (int k = 0; k < 4; k++, to++) {
                                to->x = across_at(x + (k & 1)), field(&to->y, 0) = field((void *)&square.heights[k], 0), to->z = kept(down_at(z + (k >> 1)));
                                to->colour = ~0u;
                                to->picture[0] = patch.pictures[layer][its + k][0], to->picture[1] = patch.pictures[layer][its + k][1];
                            }
                        }
                    }
                ask(corners, 0xc);
            }
        }
}

// ---- 0x8bd5b0: where a ball on its way first meets the land: the two halves of each square, and the walls where two squares are not joined ----------------------------
bool __thiscall land_met(const Land *self, const Point *from, const Point *way, float size, Point *upright, float *when) {
    g_repeats_zzm++;
    const Point start = {kept((Exact)from->x - self->left), from->y, kept((Exact)from->z - self->top)};
    const auto back = [](float v) { return v < 0 ? v : 0.0f; };
    const auto on = [](float v) { return v > 0 ? v : 0.0f; };
    const Point low = {kept(((Exact)start.x + back(way->x)) - size), kept(((Exact)start.y + back(way->y)) - size), kept(((Exact)start.z + back(way->z)) - size)};
    const Point high = {kept(((Exact)on(way->x) + start.x) + size), kept(((Exact)start.y + on(way->y)) + size), 0};
    if (!(high.x >= 0) || !(((Exact)on(way->z) + start.z) + size >= 0) || !((Exact)self->wide * self->square_wide >= low.x) || !((Exact)self->deep * self->square_deep >= low.z)) return false;
    const float wide = self->square_wide, deep = self->square_deep;
    uint8_t first_column, first_row, last_column, last_row;
    tell(0x8bcc90, (void *)self, kept(((Exact)back(way->x) + from->x) - size), kept(((Exact)back(way->z) + from->z) - size), &first_column, &first_row);
    tell(0x8bcc90, (void *)self, kept(((Exact)on(way->x) + from->x) + size), kept(((Exact)on(way->z) + from->z) + size), &last_column, &last_row);
    *when = -1;
    if (first_row > last_row) return false;
    const auto touches = [&](const Point &corner, const Point &one, const Point &other) {
        Point its;
        float time;
        if (!((uint8_t(__fastcall *)(const Point *, const Point *, float, const Point *, const Point *, const Point *, Point *, float *))0xcd9840)(&start, way, size, &corner, &one, &other, &its, &time)) return;
        // (from within only when it goes further in)
        if (!(time > 0) && !(((Exact)its.y * way->y + (Exact)its.z * way->z) + (Exact)its.x * way->x < -0.00100000005f)) return;
        if (time < *when || *when < 0) *when = time, *upright = its;
    };
    uint8_t row = first_row;
    do {
        uint8_t column = first_column;
        for (int32_t c = first_column; column <= last_column; column++, c++) {
            const LandSquare &square = self->square(c, row);
            const float(&heights)[4] = square.heights;
            const auto apart = [](float a, float b) { return kept((Exact)a - b); };
            const Point near_corner = {kept((Exact)c * self->square_wide), heights[0], kept((Exact)row * self->square_deep)}, far_corner = {kept((Exact)(c + 1) * self->square_wide), heights[3], kept((Exact)(row + 1) * self->square_deep)};
            const Point right = {wide, apart(heights[1], heights[0]), 0}, down = {0, apart(heights[2], heights[0]), deep}, up = {0, apart(heights[1], heights[3]), -deep}, left = {-wide, apart(heights[2], heights[3]), 0};
            float lowest = heights[0], highest = heights[0];
            for (int i = 1; i < 4; i++) lowest = lowest > heights[i] ? heights[i] : lowest, highest = highest < heights[i] ? heights[i] : highest;
            if (high.y >= lowest && low.y <= highest) touches(near_corner, down, right), touches(far_corner, up, left);
            // the walls: to a neighbour it is not joined to, and that is higher or lower there
            const auto wall = [&](bool is_in, int bit, int32_t column_by, int32_t row_by, int its_corner, bool is_far, bool is_wall_first, const Point &edge) {
                if (!is_in || square.broken >> bit & 1) return;
                const Point &corner = is_far ? far_corner : near_corner;
                const Exact off = (Exact)self->squares[(uint8_t)(row + row_by) * self->wide + c + column_by].heights[its_corner] - corner.y;
                if (!(__builtin_fabsl(off) > 9.99999997e-07f)) return;
                const Point side = {0, kept(off), 0};
                if (is_wall_first) touches(corner, side, edge);
                else touches(corner, edge, side);
            };
            wall(column > first_column, 0, -1, 0, 1, false, true, down);
            wall(column < last_column, 1, 1, 0, 2, true, true, up);
            wall(row > first_row, 2, 0, -1, 2, false, false, right);
            wall(row < last_row, 3, 0, 1, 1, true, false, left);
        }
        row++;
    } while (row <= last_row);
    return *when > -1;
}

// ---- 0x906950: water run over from one patch to the next across the edge they share, the finer one's squares taken together where they are not as many ---------------
struct Water {
    int32_t across, stride;
    uint8_t unknown[0x28];
    float straight, slanted;   // how fast it goes
    uint8_t unknown_two[8];
    float *heights;
    uint32_t unknown_three;
    float *flows, *flows_back, *flows_on;
};
static_assert(__builtin_offsetof(Water, straight) == 0x30 && __builtin_offsetof(Water, heights) == 0x40 && __builtin_offsetof(Water, flows) == 0x48);
struct Edge {   // the squares of a patch along the edge, and the flows across it
    Water &of;
    int32_t height_at, flow_at;
    float &height(int32_t i) const { return of.heights[height_at + i * of.across]; }
    float &flow(float *Water::*which, int32_t i) const { return (of.*which)[flow_at + i * of.stride]; }
};
const float KEPT_OF_IT = 0.999899983f;
void __thiscall water_joined(Water *self, Water *next) {
    g_repeats_zzm++;
    const Edge left = {*self, self->across - 1, self->across}, right = {*next, 0, 0};
    if (self->across == next->across) {
        const auto flows = [&](float *Water::*which, int32_t i, float much, float from, float to) {
            left.flow(which, i) = right.flow(which, i) = kept((((Exact)from - to) * much + left.flow(which, i)) * KEPT_OF_IT);
        };
        for (int32_t i = 0; i < self->across || i == 0; i++) {
            flows(&Water::flows, i, self->straight, left.height(i), right.height(i));
            if (i + 1 >= self->across) break;
            flows(&Water::flows_back, i + 1, self->slanted, right.height(i), left.height(i + 1));
            flows(&Water::flows_on, i + 1, self->slanted, left.height(i), right.height(i + 1));
        }
        return;
    }
    const bool is_left_finer = self->across > next->across;
    const Edge &fine = is_left_finer ? left : right, &coarse = is_left_finer ? right : left;
    const int32_t many = fine.of.across / coarse.of.across;
    const float times = kept((Exact)many), times_twice = kept((Exact)(many * many));
    // between a square of the one and those of the other: as much as both have it, less a little
    const auto flow = [&](Exact fine_height, float height, float much, Exact fine_flow, float its_flow) {
        const Exact higher = is_left_finer ? fine_height - height : height - fine_height;
        return (higher * much + (fine_flow * times + its_flow) * 0.5f) * KEPT_OF_IT;
    };
    const Exact square_part = 1.0f / ((Exact)times * times), part = 1.0f / (Exact)times;
    for (int32_t i = 0; i < coarse.of.across; i++) {
        Exact heights = 0, flows = 0;
        for (int32_t k = 0; k < many; k++) {
            heights += fine.height(i * many + k);
            if (is_left_finer && k && k % 4 == 0 && k + 4 <= many) flows = kept(flows);   // (rounded between fours)
            flows += fine.flow(&Water::flows, i * many + k);
        }
        float &its_flow = coarse.flow(&Water::flows, i);
        const Exact now = flow(heights * times, coarse.height(i), coarse.of.straight, flows, its_flow);
        its_flow = kept(now);
        for (int32_t k = 0; k < many; k++) fine.flow(&Water::flows, i * many + k) = kept(now * square_part);
    }
    for (int32_t i = 1; i < coarse.of.across; i++)
        for (int way = 0; way < 2; way++) {   // (from the one's square before, or to it)
            float *Water::*const which = way ? &Water::flows_on : &Water::flows_back;
            const bool is_fine_before = (way == 1) == is_left_finer;
            float &fine_flow = fine.flow(which, i * many), &its_flow = coarse.flow(which, i);
            const Exact fine_height = (Exact)fine.height(is_fine_before ? i * many - 1 : i * many) * times_twice;
            const float height = coarse.height(is_fine_before ? i : i - 1);
            const Exact higher = is_fine_before ? fine_height - height : height - fine_height;
            const Exact now = (higher * coarse.of.slanted + ((Exact)times * fine_flow + its_flow) * 0.5f) * KEPT_OF_IT;
            its_flow = kept(now), fine_flow = kept(now * part);
        }
    for (int32_t i = 0; i < coarse.of.across; i++)
        for (int32_t k = 1; k < many; k++) fine.flow(&Water::flows_back, i * many + k) = fine.flow(&Water::flows_on, i * many + k) = 0;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8c2e10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x5c, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZM::PaintsMixed", 0x8c2e10, first_0x8c2e10, (&paints_mixed), &g_repeats_zzm);
static const uint8_t first_0x8c3a10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0x53, 0x8a};
REWRITE("RepeatsZZM::LandChanged", 0x8c3a10, first_0x8c3a10, (&land_changed), &g_repeats_zzm);
static const uint8_t first_0x8bd5b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZM::LandMet", 0x8bd5b0, first_0x8bd5b0, (&land_met), &g_repeats_zzm);
static const uint8_t first_0x906950[] = {0x83, 0xec, 0x30, 0x53, 0x8b, 0x19, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x40, 0x57, 0x8b};
REWRITE("RepeatsZZM::WaterJoined", 0x906950, first_0x906950, (&water_joined), &g_repeats_zzm);
