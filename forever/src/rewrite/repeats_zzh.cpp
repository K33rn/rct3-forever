// How a guest feels as time goes by, the land raised or lowered to a height, and a path shown as lines.
#include "exact_math.h"
#include "in_place_call.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzh;

// ---- 0x7ebd40: how a guest feels, a little better or worse each time; what stands out is told ---------------------------------------------------------------
struct Guest {
    void **table;
    uint8_t unknown[0x18c];
    int32_t state;
    uint8_t unknown_two[0xe4];
    uint8_t told[0x194];   // what they were told of, and when
    int32_t luck, unknown_three, patience, unknown_four[2];
    int32_t waits, walks, looks, gloom;
    uint8_t unknown_five[0xa8];
    float boredom, joy;
    uint8_t unknown_six[0x18];
    int32_t luck_before;
    enum : int32_t { MOVED_OUT = 8 };
};
static_assert(__builtin_offsetof(Guest, state) == 0x190 && __builtin_offsetof(Guest, told) == 0x278 && __builtin_offsetof(Guest, luck) == 0x40c && __builtin_offsetof(Guest, patience) == 0x414 &&
              __builtin_offsetof(Guest, waits) == 0x420 && __builtin_offsetof(Guest, gloom) == 0x42c && __builtin_offsetof(Guest, boredom) == 0x4d8 && __builtin_offsetof(Guest, luck_before) == 0x4f8);
enum Thought : uint32_t { WAITED = 0x2f, LOOKED = 0x30, BORED = 0x31, LOST = 0x32, SAD = 0x33, POOR = 0x34, WALKED = 0x37, HAPPY = 0x38, LIVELY = 0x39 };
void thinks(Guest *guest, Thought what) {   // (of nothing, to nobody)
    call_in_place(field<uint32_t>(guest->table, 0xe0), guest, 0x2c, [](uint8_t *area, void *context) {
        in_place::reference_null((uint32_t *)(area + 0x18)), in_place::reference_null((uint32_t *)(area + 4));
        *(uint32_t *)area = *(const Thought *)context;
    }, &what);
}
float between(float v, float high) {   // 0 at the least (what is no number is `high`)
    const float least = v <= 0 ? 0 : v;
    return high > least ? least : high;
}
Exact slowness(int32_t patience) { return patience == 1 ? 0.9f : patience == 2 ? 0.7f : patience == 3 ? 0.3f : 1.0f; }
void __fastcall guest_feels(Guest *self) {
    g_repeats_zzh++;
    self->waits++;
    self->joy = between(self->joy, 1), self->boredom = between(self->boredom, 1);
    const auto worse = [self](float bored, float sad) {
        const Exact slow = slowness(self->patience);
        self->boredom = kept(slow * bored + self->boredom), self->joy = kept(self->joy - slow * sad);
    };
    if (self->waits > 8) thinks(self, WAITED), worse(0.004f, 0.004f);
    else if (self->looks++ > 0x10) thinks(self, LOOKED), worse(0.002f, 0.001f);
    else if (self->walks++ > 0x10) thinks(self, WALKED);
    else if (self->joy < 0.5f) self->joy = kept((Exact)self->joy + 0.004f);

    const uint32_t money = of(0x7e9d20, self);
    if (money == 0) thinks(self, POOR), self->joy = kept(self->joy - slowness(self->patience) * 0.005f);
    else if (money == 2) self->joy = kept((Exact)self->joy + 0.005f);
    const int32_t luck = self->luck;
    if (luck == 2) self->joy = kept((Exact)self->joy + 0.005f);
    self->joy = kept((1.0f - slowness(self->patience)) * 0.004f + self->joy);
    const Exact patience = (uint32_t)self->patience;
    const float most = kept((luck == 1 ? 0.9f : luck == 2 ? 0.7f : 1.0f) - patience * 0.1f);
    self->boredom = between(kept(self->boredom - (patience * 0.001f + (luck == 1 ? 0.0002f : luck == 2 ? 0.001f : 0.0001f))), most);
    if (self->boredom > 0.9f) thinks(self, BORED);
    if (self->boredom < 0.1f) thinks(self, LIVELY), self->joy = kept((Exact)self->joy + 0.05f);

    if (self->joy < 0.2f && self->luck != 2 && self->patience == 0) {
        if (self->gloom < 0) thinks(self, SAD);
        self->gloom++;
    } else {
        self->gloom = -1;
        if (self->joy > 0.9f) thinks(self, HAPPY);
    }
    if (ask<uint8_t>(self, 0x16c)) {
        if (self->gloom > 0x28 && !tell<uint8_t>(0x49b610, self->told, 0x32u, 0u)) {
            call_in_place_fast(0x620470, 0xf73b90, 0, 0x14, [](uint8_t *area, void *guest) { in_place::reference_to((uint32_t *)area, guest); }, self);
            thinks(self, LOST);
        }
        if (self->gloom > 0x32) {
            call_in_place_fast(0x6205a0, 0xf73b78, 0, 0x18, [](uint8_t *area, void *guest) { tell(0x7c8700, guest, area + 0x14), in_place::reference_to((uint32_t *)area, guest); }, self);
            tell(0x7cd220, self, 6u, 0u);
        }
    }
    const int32_t change = self->luck - self->luck_before;
    if (change > 0) {
        const Exact by = (Exact)change * 0.1f;
        self->joy = kept(by + self->joy), self->boredom = kept(self->boredom - by);
    } else if (change < 0) {
        const Exact by = slowness(self->patience) * kept((Exact)change) * 0.1f;
        self->joy = kept(by + self->joy), self->boredom = kept(self->boredom - by);
    }
    self->luck_before = self->luck, self->joy = between(self->joy, 1), self->boredom = between(self->boredom, 1);
    if (self->state != Guest::MOVED_OUT) ask(self, 0x140, 0u, 0u);
}

// ---- 0x8fa0b0: a part of the land raised or lowered to a height: whole squares, their edges or corners; made even in steps, or to go on from the next one ----
struct Square {
    float corners[4];   // left top, right top, left bottom, right bottom
    uint32_t unknown;
    void *before;       // as it was, where that is kept
};
struct Grid {
    void **table;
    uint8_t wide, deep, unknown[0x1e];
    Square *squares;

    Square &square(int32_t column, int32_t row) const { return squares[wide * row + column]; }
};
static_assert(sizeof(Square) == 0x18 && __builtin_offsetof(Grid, squares) == 0x24);
struct Digger {
    uint8_t unknown[0x144];
    int32_t how, step, unknown_two;
    uint32_t part;
    enum : int32_t { AS_IT_IS, GOES_ON, IN_STEPS };
    uint8_t left, top, right, bottom;
    const float (*heights)[4];   // of each square in there, as they were
    uint32_t unknown_three;
    float low, high;
};
static_assert(__builtin_offsetof(Digger, part) == 0x150 && __builtin_offsetof(Digger, heights) == 0x158 && __builtin_offsetof(Digger, high) == 0x164);
const uint8_t PARTS[] = {0xf, 5, 0xa, 3, 0xc, 1, 2, 4, 8};   // which corners: all, an edge (left, right, top, bottom), or one
// what a part goes on from: a neighbour, and which of its corners stand where ours do
struct NextTo { int8_t column, row, ours[2], theirs[2]; };
const NextTo EDGES[4] = {{-1, 0, {2, 0}, {3, 1}}, {1, 0, {3, 1}, {2, 0}}, {0, -1, {1, 0}, {3, 2}}, {0, 1, {3, 2}, {1, 0}}};
struct Even {   // the heights it could have, and how far off what is wanted each of them is
    int32_t count = 1;
    float wanted[5], had[5], heights[5][4];
};

void __fastcall land_dug(Digger *self, uint32_t, float by, uint8_t is_kept) {
    g_repeats_zzh++;
    uint8_t *const land = singleton<uint8_t *>(0x40a090);
    if (!(land[0x2c] & 1)) of(0x800860, land);
    Grid *const grid = *(Grid **)(land + 0x54);
    const bool is_up = by >= 0;
    const float level = kept((Exact)by + (is_up ? self->low : self->high)), way = is_up ? 1 : -1;
    for (uint8_t row = self->top; row <= self->bottom; row++)
        for (uint8_t column = self->left; column <= self->right; column++) {
            const uint32_t which = self->part;
            const uint8_t corners = which < 9 ? PARTS[which] : 0;
            const float *const old = self->heights[(self->right - self->left + 1) * (row - self->top) - self->left + column];
            float now[4];
            for (int k = 0; k < 4; k++) {
                now[k] = old[k];
                if (corners >> k & 1 && (Exact)now[k] * way < (Exact)level * way) now[k] = level;
            }
            const int32_t how = self->how;
            if (how == Digger::IN_STEPS && by != 0) {
                const float step = kept((Exact)self->step);
                for (int k = 0; k < 4; k++)
                    if (corners >> k & 1 && now[k] != old[k]) now[k] = kept((Exact)kept(below(kept((Exact)now[k] / step))) * step);
            } else if (how == Digger::GOES_ON && by != 0) {
                Even even;
                for (int k = 0; k < 4; k++) even.heights[0][k] = old[k];
                const Exact lower = (Exact)now[3] + now[2];
                even.wanted[0] = kept((lower + now[1] + now[0]) * 0.25f), even.had[0] = kept(((Exact)old[3] + old[1] + old[0] + old[2]) * 0.25f);
                const auto square = [&](int across, int down) -> const float * {   // none outside the land
                    const int32_t c = column + across, r = row + down;
                    return c < 0 || r < 0 || c >= grid->wide || r >= grid->deep ? nullptr : grid->square(c, r).corners;
                };
                const auto like = [&](int across, int down) -> float * {   // one more, for now as it was
                    if (!square(across, down)) return nullptr;
                    float *const to = even.heights[even.count++];
                    for (int k = 0; k < 4; k++) to[k] = old[k];
                    return to;
                };
                if (which < 5) {
                    for (uint32_t edge = which ? which - 1 : 0; edge < (which ? which : 4); edge++) {
                        const NextTo &next = EDGES[edge];
                        const int32_t i = even.count;
                        float *const to = like(next.column, next.row);
                        if (!to) continue;
                        const float *const from = square(next.column, next.row);
                        to[next.ours[0]] = from[next.theirs[0]], to[next.ours[1]] = from[next.theirs[1]];
                        const Exact ours = edge == 3 ? (Exact)kept(lower) : (Exact)now[next.ours[0]] + now[next.ours[1]];
                        even.wanted[i] = kept(ours * 0.5f), even.had[i] = kept(((Exact)from[next.theirs[0]] + from[next.theirs[1]]) * 0.5f);
                    }
                } else if (which < 9) {
                    const int corner = which - 5, across = corner & 1 ? 1 : -1, down = corner & 2 ? 1 : -1;
                    const int nexts[3][3] = {{across, 0, corner ^ 1}, {0, down, corner ^ 2}, {across, down, corner ^ 3}};
                    for (const int(&next)[3] : nexts) {
                        const int32_t i = even.count;
                        float *const to = like(next[0], next[1]);
                        if (to) to[corner] = even.had[i] = square(next[0], next[1])[next[2]], even.wanted[i] = now[corner];
                    }
                }
                int32_t best = 0;
                float least = kept(__builtin_fabsl((Exact)even.wanted[0] - even.had[0]));
                for (int32_t i = 1; i < even.count; i++) {
                    const Exact off = __builtin_fabsl((Exact)even.wanted[i] - even.had[i]);
                    if (off < least) least = kept(off), best = i;
                }
                for (int k = 0; k < 4; k++) now[k] = even.heights[best][k];
            }
            const float lowest = field<float>(land, 0x84), highest = field<float>(land, 0x88);
            for (float &height : now) {
                if (!(height >= lowest)) height = lowest;
                if (height > highest) height = highest;
            }
            if (!((uint8_t(__fastcall *)(uint32_t, uint32_t, const float *, const float *))0x8fb1f0)(column, row, old, now)) continue;
            for (int k = 0; k < 4; k++) {
                Square &square = grid->square(column, row);
                if (is_kept && !square.before) square.before = tell<void *>(0x41cd80, (void *)0x10f0aa4, &square);
                square.corners[k] = now[k];
            }
        }
    ((void(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t))0x8fb270)(self->left, self->top, self->right, self->bottom);
    uint8_t seen[4][4] = {{self->left}, {self->top}, {self->right}, {self->bottom}};
    tell(0x8bcff0, grid, seen[0], seen[1], seen[2], seen[3]);
    ask(grid, 0xc, (uint32_t)seen[0][0], (uint32_t)seen[1][0], (uint32_t)seen[2][0], (uint32_t)seen[3][0], 7u);
}

// ---- 0x5d2ab0: a path shown as lines: from point to point, with their handles, the ways along it, or all along it in stripes --------------------------------
struct Point { float x, y, z; };
struct Point4 : Point { float unknown = 3.40282347e+38f; };
struct Vector { Exact x, y, z; };
struct PathPoint { Point at, comes, goes; };
struct Path {
    int32_t count;
    PathPoint *points;
    uint32_t unknown;
    float length;
};
struct Turned { Point4 rows[3]; Point at; };
enum : int { XZ_Y = 201, ZY_X = 210, XY_Z = 102 };
enum Rounded : int { NOT_X = 1, NOT_Z = 2, BY_PART = 4 };   // which are rounded before they are put where the path is: z alone; or all but one
template <int X, int Y, int Z, int HOW = 0, class P> Point place_of(const P &p, const Turned &by, const Point &from) {
    const auto part = [&](auto order, float Point::*to) { return summed<decltype(order)::value>((Exact)p.x * (by.rows[0].*to), (Exact)p.y * (by.rows[1].*to), (Exact)p.z * (by.rows[2].*to)) + by.at.*to; };
    struct OrderX { enum : int { value = X }; };
    struct OrderY { enum : int { value = Y }; };
    struct OrderZ { enum : int { value = Z }; };
    Exact x = part(OrderX(), &Point::x), y = part(OrderY(), &Point::y), z = part(OrderZ(), &Point::z);
    if (HOW & BY_PART) y = kept(y);
    if (HOW & BY_PART && !(HOW & NOT_X)) x = kept(x);
    if (!(HOW & NOT_Z)) z = kept(z);
    return {kept(x + from.x), kept(y + from.y), kept(z + from.z)};
}
void path_line(const Point &from, const Point &to, uint32_t colour, uint32_t other) { tell(0x481620, singleton(0x481560), &from, &to, colour, other); }
uint32_t colour_of(float red, float green, float blue) {
    uint32_t made;
    return *tell<uint32_t *>(0x402c40, &made, red, green, blue, 1.0f);
}
enum Shown : uint32_t { NOTHING, STRIPES, POINTS = 6, HANDLES, WAYS, ENDS, ENDS_TOO };
void __fastcall path_shown(const Path *path, const Turned *by, uint32_t colour) {
    g_repeats_zzh++;
    const uint32_t shown = *(const uint32_t *)0x12f54c0;
    if (!path || shown == NOTHING || path->count < 2) return;
    const Point &from = *singleton<const Point *>(0x59a1d0);
    // every second one in the colour, those between in one of their own
    const auto stripe = [&](int32_t i, const Point &one, const Point &other) {
        const uint32_t first = i & 1 ? colour : colour_of(1, 0, 1), second = i & 1 ? colour : colour_of(1, 0, 1);
        path_line(one, other, second, first);
    };
    const auto along = [&](int32_t i, Point4 &at, Point4 &way) { return tell<uint8_t>(0xbcc740, (void *)path, kept((Exact)i * path->length * 0.01f), &at, &way, 0u, 0u) != 0; };
    if (shown == POINTS) {
        Point before;
        for (int32_t i = 0; i < path->count; i++) {
            const Point at = path->points[i].at;
            if (i > 0) stripe(i, place_of<XZ_Y, XY_Z, XZ_Y>(before, *by, from), place_of<ZY_X, ZY_X, ZY_X>(at, *by, from));
            before = at;
        }
    } else if (shown == HANDLES) {
        for (int32_t i = 0; i < path->count; i++) {
            const PathPoint &point = path->points[i];
            const Point at = point.at;
            const Point comes = {kept((Exact)point.comes.x + at.x), kept((Exact)point.comes.y + at.y), kept((Exact)point.comes.z + at.z)}, goes = {kept((Exact)point.goes.x + at.x), kept((Exact)point.goes.y + at.y), kept((Exact)point.goes.z + at.z)};
            const auto handle = [&](const Point &one, const Point &other, float red, float green) {
                const uint32_t first = colour_of(red, green, 0), second = colour_of(red, green, 0);
                path_line(place_of<XZ_Y, XY_Z, XZ_Y>(one, *by, from), place_of<XZ_Y, XY_Z, XZ_Y>(other, *by, from), second, first);
            };
            handle(comes, at, 0, 1), handle(at, goes, 1, 0);
        }
    } else if (shown == WAYS) {
        for (int32_t i = 0; i < 100; i++) {
            Point4 at, way;
            if (!along(i, at, way)) return;
            const Exact length = root(squared<XZ_Y>(way.x, way.y, way.z));
            if (length == 0) way.z = 1;
            else {
                const Exact scale = 1.0f / length;
                way.x = kept(way.x * scale), way.y = kept(way.y * scale), way.z = kept(scale * way.z);
            }
            const Vector tip = {kept((Exact)way.x + at.x), (Exact)way.y + at.y, (Exact)at.z + way.z};
            path_line(place_of<XZ_Y, XY_Z, XZ_Y>(at, *by, from), place_of<XZ_Y, XY_Z, XZ_Y, BY_PART | NOT_Z>(tip, *by, from), colour, colour);
        }
    } else if (shown == STRIPES || shown == ENDS || shown == ENDS_TOO) {
        Point before;
        for (int32_t i = 0; i <= 100; i++) {
            Point4 at, way;
            if (!along(i, at, way)) break;
            if (i > 0) stripe(i, place_of<XZ_Y, ZY_X, XZ_Y>(before, *by, from), place_of<XZ_Y, ZY_X, XZ_Y>(at, *by, from));
            before = at;
        }
        if (shown == STRIPES) return;
        const auto end = [&](const Point &at, const Point &way, uint32_t one) {   // which way it would go on
            const Vector tip = {kept(at.x - (Exact)way.x), kept(at.y - (Exact)way.y), at.z - (Exact)way.z};
            const Point to = place_of<XZ_Y, XY_Z, XZ_Y, BY_PART | NOT_X>(tip, *by, from);
            path_line(place_of<XZ_Y, XY_Z, XZ_Y, BY_PART | NOT_Z>(at, *by, from), to, one, 0x7fffffff);
        };
        end(path->points[0].at, path->points[0].goes, 0xff00);
        const PathPoint &last = path->points[path->count - 1];
        end(last.at, last.comes, 0x7fff0000);
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7ebd40[] = {0x6a, 0xff, 0x68, 0x10, 0x9b, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZH::GuestFeels", 0x7ebd40, first_0x7ebd40, (&guest_feels), &g_repeats_zzh);
static const uint8_t first_0x8fa0b0[] = {0x81, 0xec, 0xd8, 0x00, 0x00, 0x00, 0x56, 0x57, 0x8b, 0xf9, 0x89, 0x7c, 0x24, 0x44};
REWRITE("RepeatsZZH::LandDug", 0x8fa0b0, first_0x8fa0b0, (&land_dug), &g_repeats_zzh);
static const uint8_t first_0x5d2ab0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x01, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZH::PathShown", 0x5d2ab0, first_0x5d2ab0, (&path_shown), &g_repeats_zzh);
