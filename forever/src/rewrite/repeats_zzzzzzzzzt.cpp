// More larger ones on their own: water let out into the squares beside it, a land's corners for a slope, a glyph made a picture, which ride a guest
// goes to, something moved along a path, a path's square drawn before it is laid, how many guests may come, what a park's file says of it, an
// animal that walks to where it is going (tested by tools/equiv/tests/repeats_zzzzzzzzzt.inc).
#include "exact_math.h"
#include "ground_kinds.h"
#include "made_and_ended.h"
#include "near_squares.h"

namespace {

volatile long g_repeats_zzzzzzzzzt;

// ---- 0x9485c0 ----
// A body of water that is ended: the squares it was in are filled from those at its edges, highest last, until all of them have been.
struct Square { uint32_t at; void *whose; };
struct ToFill { Square *square; float level; };
struct ToFillAll {   // (kept in one list, put in order when one is next taken)
    ToFill *all;
    int32_t room, many;
    uint8_t is_in_order;
    void add(Square *square, float level) {
        enum : uint32_t { LONGER = 0x940800 };
        const int32_t needed = many + 1;
        if (needed > room) tell(LONGER, this, (needed + 0xff) / 0x100 * 0x100);
        is_in_order = 0;
        all[many++] = {square, level};
    }
    ToFill next() {
        enum : uint32_t { PUT_IN_ORDER = 0x940ae0 };
        if (!is_in_order) of(PUT_IN_ORDER, this);
        return all[--many];
    }
};
struct Body { Square **all; int32_t until, unknown[2], from, unknown_two, first, last, unknown_three[4]; float level; };
static_assert(__builtin_offsetof(Body, level) == 0x30);
void __thiscall body_let_out(void *self, Body *body, const float *levels, int32_t many) {
    g_repeats_zzzzzzzzzt++;
    enum : uint32_t { LIST = 0x133a2e0, SQUARES = 0x24, HEIGHT = 0x1106d08, FILLED = 0x942a70, CHANGED = 0x943360, ENDED = 0x90dc10 };
    ToFillAll &list = at<ToFillAll>(LIST);
    uint8_t *const grid = grid_known();
    list.many = 0;
    list.add(body->all[body->first], body->level);
    for (int32_t i = 0; i < many; i++) list.add(body->all[body->first], levels[i]);
    if (body->until != body->from)
        for (Square **its = body->all + body->first; its < body->all + body->last; its++) {
            if (!*its) continue;
            const uint32_t at = (*its)->at;
            typedef float Corners[6];
            const Corners &corners = in<const Corners *>(grid, SQUARES)[(at >> 8 & 0xff) * grid[ACROSS] + (at & 0xff)];
            float top = corners[at >> 16 & 0xff ? 3 : 0], mid = corners[2], low = corners[1];   // (of the one half of it)
            const auto in_order = [](float &more, float &less) {
                if (!(more < less)) return;
                const float its = more;
                more = less, less = its;
            };
            in_order(top, mid);
            in_order(mid, low);
            in_order(top, mid);
            top = kept((Exact)top - 0.01f), mid = kept((Exact)mid - 0.01f);
            if (top < body->level && top > low) list.add(*its, top);
            if (mid < body->level && mid > low) list.add(*its, mid);
        }
    const int32_t all = body->until - body->from;
    int32_t done = 0;
    while (list.many) {
        const ToFill next = list.next();
        if (next.square->whose != body) continue;
        const float step = kept((Exact)at<float>(HEIGHT) * next.level);
        const float level = kept((Exact)whole(kept(below(step))));
        const int32_t filled = tell<int32_t>(FILLED, self, next.square->at, level, next.square->whose);
        if (filled) tell(CHANGED, self, level, ~0u);
        done += filled;
        if (done == all) break;
    }
    if (done < all) {
        of(ENDED, body);
        destroyed(body);
    }
}

// ---- 0x417180 ----
// The two corners of the land that an edge or a slope goes between, or the lowest and the highest of all that meet at a corner.
void __thiscall land_corners(uint8_t *self, Place *from, Place *to, int32_t where) {
    g_repeats_zzzzzzzzzt++;
    enum : uint32_t { LAND = 0x50, ITS = 0x54, CORNERS = 0x2c, LAND_OF = 0x417140 };
    enum Which : int32_t { NEAR_EDGE = 1, ACROSS_IT, TURNED_ACROSS, FAR_EDGE, LAST_EDGE, AT_CORNER, UP_TO_BOTH, UP_TO_ONE };
    struct { Place at; uint32_t unknown; } its[4], others[4];
    void *const land = in<void *>(self, LAND);
    if (land) made_known(land);
    const int32_t row = where >> 8;
    ask(land ? in<void *>(land, ITS) : nullptr, CORNERS, its, where, row);
    const auto at_other = [&](int32_t column, int32_t along) { ask(of<void *>(LAND_OF, self), CORNERS, others, column, along); };
    const auto with = [&](const Place &other) {
        if (other.y < from->y) *from = other;
        else if (other.y > to->y) *to = other;
    };
    switch (where >> 16) {
    case NEAR_EDGE: *from = its[0].at, *to = its[1].at; break;
    case ACROSS_IT: *from = its[0].at, *to = its[2].at; break;
    case TURNED_ACROSS: *from = its[2].at, *to = its[1].at; break;
    case FAR_EDGE: *from = its[3].at, *to = its[1].at; break;
    case LAST_EDGE: *from = its[2].at, *to = its[3].at; break;
    case AT_CORNER: {
        *to = its[0].at;
        *from = *to;
        const bool has_before = row & 0xff, has_beside = where & 0xff;
        if (has_before) at_other(where, row - 1), with(others[2].at);
        if (has_beside) at_other(where - 1, row), with(others[1].at);
        if (has_before && has_beside) at_other(where - 1, row - 1), with(others[3].at);
        break;
    }
    case UP_TO_BOTH:
        at_other(where - 1, row);
        *from = its[0].at, *to = others[3].at;
        break;
    case UP_TO_ONE:
        at_other(where, row - 1);
        *from = its[1].at, *to = others[2].at;
        break;
    }
}

// ---- 0x6787b0 ----
// A picture made of a letter's shape, kept as it is or in lengths, each dot as strong as it says.
struct Shape {
    uint8_t unknown[0x44];
    int32_t across, along;
    const uint8_t *dots;
    int32_t dots_many;
    const uint8_t *packed;
    int32_t packed_many;
};
static_assert(__builtin_offsetof(Shape, packed_many) == 0x58);
void __thiscall shape_shown(uint8_t *self, const Shape *shape) {
    g_repeats_zzzzzzzzzt++;
    enum At : uint32_t { PICTURE = 0xe4, PART_ACROSS = 0xe8, PART_ALONG = 0xec };
    enum : uint32_t { ENDED = 0xbe69d0, SIZE = 0x44, LOOK_OF = 0xbdf160, LOOKS = 0x13d0e04, NAME = 0xf3ef40, MADE = 0xbe6d40, OPENED_AS = 0xbe6920, SIZE_OF = 0xbe68a0, CLOSED_AS = 0xbe6970, FORMAT = 0x15, WIDTH = 9, MOST = 0x200, SKIPS = 0x40 };
    if (void *const was = in<void *>(self, PICTURE)) {
        of(ENDED, was);
        destroyed(was);
        in(self, PICTURE) = 0;
    }
    if (!shape) return;
    {
        void *const room = memory(SIZE);
        if (room) {
            const Text name(made_by(0xbcfb10, words(NAME)));
            tell(MADE, room, tell(LOOK_OF, at<void *>(LOOKS), &name), 9u, 0x20u, 1u, 0u, 1u, 1u, 1.0f);
        }
        in<void *>(self, PICTURE) = room;
    }
    const auto picture = [self] { return in<void *>(self, PICTURE); };
    struct { int32_t row; uint8_t *dots; } open;
    tell(OPENED_AS, picture(), &open, 0u, 2u, 0u, 0u);
    const auto side = [&](uint32_t which) {
        float room[2];
        return whole(tell<const float *>(SIZE_OF, picture(), room)[which]);
    };
    const int32_t across = side(0), along = side(1);
    {
        uint32_t *to = (uint32_t *)open.dots;
        for (int32_t row = 0; row < along; row++)
            for (int32_t i = 0; i < across; i++) *to++ = 0;
    }
    const auto at_most = [](int32_t its) { return its > (int32_t)MOST ? (int32_t)MOST : its; };
    const int32_t rows = at_most(shape->along), columns = at_most(shape->across);
    const auto dot = [](uint8_t strength, float times) {
        const uint32_t its = whole((Exact)strength * times * 255.0f);
        return its | (uint32_t)whole((Exact)255.0f * (strength ? 1.0f : 0.0f)) << 24;
    };
    uint8_t *line = open.dots;
    if (shape->packed_many > 0) {   // (a dot, so many dots passed over, or with two noughts the end)
        int32_t row = 0, column = 0;
        bool is_over = false;
        for (int32_t i = 0; !is_over && i < shape->packed_many; i++) {
            const uint8_t its = shape->packed[i];
            if (!its) {
                i++;
                if (i < shape->packed_many && !shape->packed[i]) is_over = true, i++;
            } else if (its < SKIPS) {
                if (row < rows && column < columns) ((uint32_t *)line)[column] = dot(its, 1.0f / 63);
                column++;
            } else column += its - (SKIPS - 1);
            if (column >= shape->across) column -= shape->across, row++, line += open.row;
        }
    } else if (shape->across * shape->along == shape->dots_many) {
        for (int32_t row = 0; row < rows; row++, line += open.row)
            for (int32_t i = 0; i < columns; i++) ((uint32_t *)line)[i] = dot(shape->dots[shape->across * row + i], 1.0f / 255);
    }
    in<float>(self, PART_ACROSS) = kept((Exact)columns / across);
    in<float>(self, PART_ALONG) = kept((Exact)rows / along);
    tell(CLOSED_AS, picture(), 0u, 0u);
}

// ---- 0x76f560 ----
// The ride that a guest likes best of those they may go on, by what it is, what it costs and how far it is; by chance as often as it is liked.
uint8_t __thiscall ride_chosen(void *self, void *guest, void *likes, void **ride, int32_t *way_in, uint8_t is_checked) {
    g_repeats_zzzzzzzzzt++;
    enum : uint32_t { WORLD = 0x12f4e4c, AFTER = 0x4cce80, RIDES = 0x12f51b4, MAY = 0xa887b0, LIKED = 0x76e3a0, WAY_IN = 0x532e30, IS_OPEN = 0x559bc0, WHERE = 0x559e00, NOTED = 0x4bfc00, PRICE_COUNTS = 0x10ef890, FAR_COUNTS = 0x10ef894 };
    enum Guest : uint32_t { ITS_PLACE = 0xc, MONEY = 0x6c };
    enum Ride : uint32_t { IS_FIT = 0x140, DOES = 0x64, STANDS = 0x140, IS_SHUT = 0x3c, IS_BROKEN = 0x5c, WAYS_IN = 0x138, LETS_IN = 0x70, PRICES = 0xc0, PRICE = 0xc };
    enum Noted : uint32_t { HOW_FAR = 3, HOW_DEAR = 6, IN_ALL = 9 };
    Place from;
    ask(guest, ITS_PLACE, &from);
    void *const world = at<void *>(WORLD);
    *ride = nullptr;
    float all = 0;
    for (void *its = tell<void *>(AFTER, world, 0u); its; its = tell<void *>(AFTER, world, its)) {
        uint8_t *const part = part_in(its, RIDES);
        if (!part || !tell<uint8_t>(MAY, likes, part) || (is_checked && !ask<uint8_t>(part, IS_FIT)) || ask<int32_t>(part, DOES) < 1 || ask<uint8_t>(part + STANDS, IS_SHUT) || ask<uint8_t>(part + STANDS, IS_BROKEN)) continue;
        const float liked = tell<float>(LIKED, self, guest, part, 1u);
        if (liked == 0) continue;
        for (int32_t i = ask<int32_t>(part, WAYS_IN) - 1; i >= 0; i--) {
            void *const way = tell<void *>(WAY_IN, part, i);
            Place there;
            if (!of<uint8_t>(IS_OPEN, way) || !tell<uint8_t>(WHERE, way, &there)) continue;
            const Exact x = (Exact)there.x - from.x, y = (Exact)there.y - from.y, z = (Exact)there.z - from.z;
            const float far_off = kept(root(z * z + y * y + x * x) * 0.25f);
            if (!ask<uint8_t>(part, LETS_IN, i, ask(guest, MONEY))) continue;
            float dear = 0;
            if (void *const prices = ask<void *>(part, PRICES)) {
                dear = kept(ask<float>(prices, PRICE, i));
                tell(NOTED, part, (uint32_t)HOW_DEAR, dear);
                dear = kept((Exact)at<float>(PRICE_COUNTS) * dear);
            }
            const float close = kept(far_off <= 2500 ? (Exact)far_off * far_off * 1.6e-7f - (Exact)far_off * 0.0008f + 1.0f : (0.0008f - (Exact)far_off * 1.6e-7f) * far_off - 1.0f);
            tell(NOTED, part, (uint32_t)HOW_FAR, close);
            const float good = kept((Exact)at<float>(FAR_COUNTS) * close + dear + liked);
            tell(NOTED, part, (uint32_t)IN_ALL, good);
            if (!(good > 0)) continue;
            all = kept((Exact)good + all);
            if (luck() * all < good) *ride = part, *way_in = i;
        }
    }
    return *ride != nullptr;
}

// ---- 0x58ca20 ----
// What moves along a path goes on for so long, forward or back, from one length of it to the next: 0 where it can't, 2 at the end, 1 past a length.
uint32_t __thiscall path_followed(uint8_t *self, float time, void *path, int32_t *which) {
    g_repeats_zzzzzzzzzt++;
    enum At : uint32_t { POSE = 0x70, SINCE = 0x110, IS_BACK = 0x114, HOW_IT_LIES = 0x58 };
    enum Path : uint32_t { LENGTHS = 4, GOES_ROUND = 8, LENGTH = 0x14, THERE = 0x1c };
    enum : uint32_t { MOVER = 0x4d1840, SPEED = 0x118, TURNED_TO = 0xbed6e0 };
    enum Result : uint32_t { ON_IT, ON_NEXT, AT_END };
    void *const mover = of<void *>(MOVER, self);
    if (!mover) return ON_IT;
    const float speed = in<float>(mover, SPEED) <= 0 ? 1 : in<float>(mover, SPEED);
    const bool goes_round = ask<uint8_t>(path, GOES_ROUND);
    const bool is_back = self[IS_BACK];
    const auto lengths = [path] { return ask<int32_t>(path, LENGTHS); };
    float since = in<float>(self, SINCE) = kept((Exact)speed * time + in<float>(self, SINCE));
    int32_t i = *which;
    if (is_back) {
        if (!goes_round || i) i--;
        else i = lengths() - 1;
    }
    if (i < 0 || i >= lengths()) return AT_END;
    if (is_back) since = kept(ask<float>(path, LENGTH, i) - since);
    Place place, way;
    Result result = ON_IT;
    if (!ask<uint8_t>(path, THERE, i, since, ask(self, HOW_IT_LIES), &place, &way)) {
        result = ON_NEXT;
        if (is_back) {
            ask(path, THERE, i, 0.0f, ask(self, HOW_IT_LIES), &place, &way);
            --*which;
            if (goes_round) {
                if (*which < 0) *which = lengths() - 1;
            } else if (*which <= 0) result = AT_END;
        } else {
            const uint32_t lies = ask(self, HOW_IT_LIES);
            ask(path, THERE, i, ask<float>(path, LENGTH, i), lies, &place, &way);
            ++*which;
            if (*which >= lengths()) {
                if (goes_round) *which = 0;
                else result = AT_END;
            }
        }
        in<float>(self, SINCE) = 0;
    }
    if (is_back) way = {-way.x, -way.y, -way.z};
    const Place up = {0, 1, 0};
    struct { Place its; uint32_t unknown; } rows[3];
    tell(TURNED_TO, rows, &up, &way);
    Matrix &pose = in<Matrix>(self, POSE);
    for (uint32_t r = 0; r < 4; r++) {
        const Place &row = r < 3 ? rows[r].its : place;
        pose[r * 4] = row.x, pose[r * 4 + 1] = row.y, pose[r * 4 + 2] = row.z, pose[r * 4 + 3] = r == 3;
    }
    return result;
}

// ---- 0x720670 ----
// The square of a path that would be laid next, drawn over the land.
void __fastcall path_square_drawn(uint8_t *self) {
    g_repeats_zzzzzzzzzt++;
    enum At : uint32_t { SHAPE = 0x7c, STANDS = 0x80, WAY = 0x84, IS_ALLOWED = 0x98, LOOK = 0xc8 };
    enum : uint32_t { PROJECTION_SET = 0xb8, AS_IT_IS = 0x10f2fa0, CORNERS_OF = 0x10, SQUARE_OF = 0x24, SLOPES = 0x130638c, SLOPE = 0x30, IS_FLAT = 3, SPOTS = 0x10ef698, NEAR_BY = 0x3c23d70a, PICTURE = 0x1306268, PICTURE_TOO = 0x13062e8, LIGHTS = 0x1306280, LIGHTS_SET = 0xcd6480, LIGHTS_ENDED = 0xcd63a0 };
    void *const screen = at<void *>(SCREEN);
    uint8_t *const grid = grid_known();
    ask(at<void *>(SCREEN), PROJECTION_SET, 0u, (uint32_t)AS_IT_IS);
    if (in<void *>(self, STANDS)) {
        void *const held = ask<void *>(in<void *>(self, SHAPE), CORNERS_OF, 0u);
        Corner *const corners = ask<Corner *>(held, OPENED, 0u, 4u, 0u);
        struct { Place at; uint32_t unknown; } square[4];
        ask(in<void *>(self, STANDS), SQUARE_OF, square, grid);
        void *const stands = in<void *>(self, STANDS);
        if (void *const slope = stands ? part_in(stands, SLOPES) : nullptr) {
            const uint32_t which = ask(slope, SLOPE);
            const float over = which <= 5 && which != IS_FLAT ? 0.2f : 0;
            for (uint32_t i = 0; i < 4; i++) square[i].at.y = kept((Exact)square[i].at.y + over);
        }
        for (uint32_t i = 0; i < 4; i++) corners[i] = {square[i].at, ((const Spot(*)[4])SPOTS)[self[WAY]][i]};
        ask(held, CLOSED);
        drawn_nearer(NEAR_BY);
        const PictureLooks its(at<void *>(in(self, IS_ALLOWED) ? PICTURE_TOO : PICTURE));
        ask(screen, LOOKS_PICKED, in(self, LOOK), its.picked);
        of(LIGHTS_SET, (void *)LIGHTS);
        ask(screen, DRAWS, in(self, SHAPE));
        tell(LIGHTS_ENDED, (void *)LIGHTS, in(self, SHAPE), 1u);
    }
    drawn_nearer(0);
}

// ---- 0x437a10 ----
// How many guests may be in the park: by what it has for them to do, what it is worth and how well it is thought of.
struct Kept { float *all; int32_t unknown, now; };   // (a figure of the park, for each of the times it is kept for)
uint8_t *made_if_none(uint32_t which, uint32_t maker) {
    uint8_t *const its = at<uint8_t *>(which);
    return its ? its : called<uint8_t *>(maker);
}
uint8_t *figures() { return made_if_none(0x1306194, 0x708520); }
enum Figure : uint32_t { MONEY = 0x60, MONEY_TOO = 0x74, LIKED = 0x114, PARK_LIKED = 0x128, CAN_STAND = 0x13c, CAN_HOLD = 0x150 };
float &figure(uint8_t *figures, Figure which) { return in<float *>(figures, which)[in<int32_t>(figures, which + 4)]; }
int32_t money_in_all() {
    uint8_t *const one = figures(), *const other = figures();
    return whole((Exact)figure(other, MONEY_TOO) + figure(one, MONEY));
}
int32_t __cdecl guests_most() {
    g_repeats_zzzzzzzzzt++;
    enum : uint32_t { WORLD = 0x12f4e4c, AFTER = 0x4cce80, RIDES = 0x12f51b4, POOLS = 0x13cdfe4, POOLS_MANY = 0x34, POOL = 0xaa0250, POOL_HOLDS = 0xa88450, POOL_HAS = 0xa88340, OTHERS = 0x13ceee8, OTHERS_HOLD = 0xb6cab0, TIMES = 0x1305dd8, TIMES_MADE = 0x6c1da0 };
    enum Ride : uint32_t { STATE = 0x70, IS_OPEN = 2, STANDS = 0x140, IS_SHUT = 0x3c, IS_BROKEN = 0x5c, HOLDS = 0x54, WAITING_MOST = 0x240, HAS_LINE = 0x24c, WAITING = 0x84 };
    int32_t holds = 0, stand = 0;
    void *const world = at<void *>(WORLD);
    for (void *its = tell<void *>(AFTER, world, 0u); its; its = tell<void *>(AFTER, world, its)) {
        uint8_t *const ride = part_in(its, RIDES);
        if (!ride || in(ride, STATE) != IS_OPEN || ask<uint8_t>(ride + STANDS, IS_SHUT) || ask<uint8_t>(ride + STANDS, IS_BROKEN)) continue;
        holds += ask<int32_t>(ride, HOLDS);
        if (!ride[HAS_LINE]) continue;
        const float most = in<float>(ride, WAITING_MOST);
        const int32_t waiting = ask<int32_t>(ride, WAITING), more = whole(most) - waiting;
        if (more > 0) stand += more;
    }
    for (int32_t i = 0; i < in<int32_t>(at<void *>(POOLS), POOLS_MANY); i++) {
        uint8_t *const pool = tell<uint8_t *>(POOL, at<void *>(POOLS), i);
        if (!pool) continue;
        holds += of<int32_t>(POOL_HOLDS, pool);
        void *const its = pool + 0x44;
        if (!ask<uint8_t>(its, 0)) continue;
        const int32_t most = whole(ask<float>(its, 0x18)), more = most - of<int32_t>(POOL_HAS, pool);
        if (more > 0) stand += more;
    }
    {
        int32_t others_stand = 0, others_hold = 0;
        tell(OTHERS_HOLD, at<void *>(OTHERS), &others_stand, &others_hold);
        holds += others_hold, stand += others_stand;
    }
    if (holds > 0xffff) holds = 0xffff;
    figure(figures(), CAN_STAND) = (float)(stand * 2);
    figure(figures(), CAN_HOLD) = (float)holds;
    const auto within = [](int32_t its, int32_t least, int32_t most) { return its < least ? least : its > most ? most : its; };
    int32_t may = within(whole(figure(figures(), PARK_LIKED)) - 200, 0, 650) + 50;
    const int32_t money = money_in_all();
    if (money > holds) may /= 4;
    if (money > 800) may /= 4;
    const auto times = [] { return made_if_none(TIMES, TIMES_MADE); };
    if (!(times()[0x68] & 1)) {
        const auto now = [&] { return (Exact)in<int32_t>(times(), 0x114); };
        const auto stands = [] { return (Exact)figure(figures(), CAN_STAND); };
        const Exact first = now();
        if (first > stands()) {
            may /= 4;
            const Exact second = now(), most = stands();
            if (most + most < second) may /= 4;
        }
    }
    return within(whole(figure(figures(), LIKED)), 25, 400) * may / 100;
}

// ---- 0x63f710 ----
// What a park's file says of it: the time, the day, the month and the year, its money and its name, and a picture of it.
void __thiscall park_told(uint8_t *self, uint32_t) {
    g_repeats_zzzzzzzzzt++;
    enum : uint32_t { CLOCK = 0x1106c54, CLOCK_MADE = 0x444090, MONTH = 0x4414f0, TOLD_TO = 0x12f7ecc, NAME = 0x707230, PICTURE = 0x12f8434, PICTURE_OPENED = 0x18, PICTURE_CLOSED = 0x1c, PICTURE_WIDE = 0x10eeacc, PICTURE_HIGH = 0x10eead0 };
    enum Clock : uint32_t { NOW = 0x48, PART_OF_DAY = 0x4c, BEGAN = 0x54 };
    enum Told : uint32_t { ITS_NAME = 0x40, ITS_MONTH = 0x44, ITS_DAY = 0x48, ITS_YEAR = 0x4c, ITS_TIME = 0x50, ITS_MONEY = 0x54, ITS_PICTURE = 0x5c };
    const auto clock = [] { return made_if_none(CLOCK, CLOCK_MADE); };
    const int32_t time = whole((Exact)in<float>(clock(), PART_OF_DAY) * 1440.0f);
    const uint32_t month = of(MONTH, clock());
    const auto days = [&] {
        uint8_t *const its = clock();
        return whole(kept(below(kept(((Exact)in<float>(its, NOW) - in<float>(its, BEGAN)) * (1.0f / 90)))));
    };
    const int32_t day = days() / 4 % 8, year = days() / 32 + 1;
    const int32_t money = money_in_all();
    void *const about = in<void *>(in<void *>(self, 0x44), 0xc);
    uint8_t *const told = about ? part_in(about, TOLD_TO) : nullptr;
    {
        Text name;
        text_shared(in<Block>(told, ITS_NAME), *tell<Block *>(NAME, figures(), &name));
    }
    in(told, ITS_MONTH) = month;
    in<int32_t>(told, ITS_MONEY) = money;
    in<int32_t>(told, ITS_DAY) = day;
    in<int32_t>(told, ITS_YEAR) = year;
    in<int32_t>(told, ITS_TIME) = time;
    void *const picture = at<void *>(PICTURE);
    if (!picture) return;
    struct { int32_t row; const uint8_t *dots; } open;
    ask(picture, PICTURE_OPENED, &open, 0u, 0u, 1u);
    const int32_t across = whole(at<float>(PICTURE_WIDE)), along = whole(at<float>(PICTURE_HIGH));
    for (int32_t row = along - 1; row >= 0; row--, open.dots += open.row)   // (the last row first)
        for (int32_t i = 0; i < across; i++) {
            const uint32_t dot = ((const uint32_t *)open.dots)[i];
            const int32_t to = (row * across + i) * 3;
            in<uint8_t *>(told, ITS_PICTURE)[to] = (uint8_t)(dot >> 16);
            in<uint8_t *>(told, ITS_PICTURE)[to + 1] = (uint8_t)(dot >> 8);
            in<uint8_t *>(told, ITS_PICTURE)[to + 2] = (uint8_t)dot;
        }
    ask(picture, PICTURE_CLOSED);
}

// ---- 0xb67960 ----
// An animal that goes somewhere: its way there found, or found again when it is no longer where the way begins or ends; 2 when there is none.
uint32_t __thiscall animal_goes_there(uint8_t *self, uint32_t time, uint8_t *animal) {
    g_repeats_zzzzzzzzzt++;
    enum At : uint32_t { STANDS_ON = 0xb8, IS_LED = 0xbf, IS_LED_TOO = 0xc2, IS_SURE = 0xd4, CHANCE = 0xd8, GOES_TO = 0x110, WAS_AT = 0x120, ABOUT = 0x130, ABOUT_TOO = 0x140, STEP = 0x158, WAY = 0x17c, IS_FOUND = 0x184, IS_TIRED = 0x185, IS_LOST = 0x186, LOOKS_ROUND = 0x1a4 };
    enum : uint32_t { KEEPER = 0x13d0038, KEEPER_MADE = 0xb79110, FROM = 0x10, HOW = 0x18, HOW_WIDE = 0x1c, AT_MOST = 50, WIDTH_OF = 0xb16d60, KIND = 0xe4, SIZE = 0x10, GAVE_UP = 0x20, GOES_ON = 0x4c, WHERE = 0x80 };
    struct Node { uint32_t unknown[3]; int32_t column, row; uint32_t rest[0x17]; };
    static_assert(sizeof(Node) == 0x70);
    struct Way { uint32_t unknown; Node *all; uint32_t unknown_two; int32_t many; };
    enum Result : uint32_t { GOES, NO_WAY = 2 };
    const Place from = in<Place>(animal, WHERE);
    uint8_t *const grid = grid_known();
    const SquareAt here = square_at(grid, from.x, from.z);
    in<Place>(self, WAS_AT) = from;
    in<int32_t>(self, STANDS_ON) = ground_kind(here);
    const Place &to = in<Place>(self, GOES_TO);
    const SquareAt there = square_at(grid, to.x, to.z);
    void *const keeper = made_if_none(KEEPER, KEEPER_MADE);
    const auto looked = [&](auto how_wide) {
        ask(keeper, FROM, self + GOES_TO, self + ABOUT_TOO);
        ask(keeper, HOW, self + ABOUT);
        ask(keeper, HOW_WIDE, how_wide());
        return ask<uint8_t>(keeper, 0, (uint32_t)here.column, (uint32_t)here.row, (uint32_t)AT_MOST, in(self, WAY), 1u) != 0;
    };
    const Way &way = *in<const Way *>(self, WAY);
    bool is_set = true;
    if (way.many <= 0 && self[IS_FOUND]) is_set = false;
    else {
        bool is_found;
        if (way.many <= 0) is_found = looked([&] { return of<float>(WIDTH_OF, in<void *>(animal, KIND)); });
        else {
            const auto is_at = [](const Node &node, SquareAt its) { return its.column == node.column && its.row == node.row; };
            const int32_t step = in<int32_t>(self, STEP);
            if (is_at(way.all[0], here) && is_at(way.all[way.many - 1], there) && step > 0 && step < way.many) goto set;
            is_found = looked([&] {
                const float size = kept((Exact)in<float>(in<void *>(animal, KIND), SIZE) * 0.33333f), least = size > 0 ? size : 0;
                return least < 1.5f ? least : 1.5f;
            });
        }
        if (!is_found) {
            ask(self, GAVE_UP, animal);
            self[IS_TIRED] = 0, self[IS_LOST] = 1;
            return NO_WAY;
        }
        in(self, STEP) = 1;
    }
set:
    if (is_set) self[IS_TIRED] = self[IS_LOST] = 0;
    ask(self, GOES_ON, time, animal);
    self[LOOKS_ROUND] = self[IS_SURE] || (int32_t)any() % 10 < in<int32_t>(self, CHANCE);
    if (self[IS_LED_TOO]) self[IS_LED] = 1;
    return GOES;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9485c0[] = {0x83, 0xec, 0x14, 0x53, 0x56, 0x57, 0x89, 0x4c, 0x24, 0x10, 0xe8, 0xc1, 0x1a, 0xac};
REWRITE("RepeatsZZZZZZZZZT::BodyLetOut", 0x9485c0, first_0x9485c0, (&body_let_out), &g_repeats_zzzzzzzzzt);
static const uint8_t first_0x417180[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZT::LandCorners", 0x417180, first_0x417180, (&land_corners), &g_repeats_zzzzzzzzzt);
static const uint8_t first_0x6787b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x0f, 0x92, 0xe3, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZT::ShapeShown", 0x6787b0, first_0x6787b0, (&shape_shown), &g_repeats_zzzzzzzzzt);
static const uint8_t first_0x76f560[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x89, 0x4c, 0x24};
REWRITE("RepeatsZZZZZZZZZT::RideChosen", 0x76f560, first_0x76f560, (&ride_chosen), &g_repeats_zzzzzzzzzt);
static const uint8_t first_0x58ca20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x57, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZZZZT::PathFollowed", 0x58ca20, first_0x58ca20, (&path_followed), &g_repeats_zzzzzzzzzt);
static const uint8_t first_0x720670[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0xa1, 0xb8, 0x0d, 0x3d, 0x01};
REWRITE("RepeatsZZZZZZZZZT::PathSquareDrawn", 0x720670, first_0x720670, (&path_square_drawn), &g_repeats_zzzzzzzzzt);
static const uint8_t first_0x437a10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x20, 0x53, 0x8b, 0x1d, 0x4c, 0x4e};
REWRITE("RepeatsZZZZZZZZZT::GuestsMost", 0x437a10, first_0x437a10, (&guests_most), &g_repeats_zzzzzzzzzt);
static const uint8_t first_0x63f710[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x18, 0x18, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZT::ParkTold", 0x63f710, first_0x63f710, (&park_told), &g_repeats_zzzzzzzzzt);
static const uint8_t first_0xb67960[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x8b, 0x45, 0x0c, 0x8b, 0x90};
REWRITE("RepeatsZZZZZZZZZT::AnimalGoesThere", 0xb67960, first_0xb67960, (&animal_goes_there), &g_repeats_zzzzzzzzzt);
