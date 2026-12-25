// A thing carried along behind what it follows, and the spots of light kept under water along slides.
#include "land_heights.h"
#include "slide_edges.h"

namespace {

volatile long g_repeats_zzu;

Exact raised(Exact to_power, Exact v) {
    uint32_t function = 0xddd040;
    __asm__ volatile("call *%1" : "+t"(to_power), "+r"(function) : "u"(v) : "st(1)", "eax", "ecx", "edx", "memory", "cc");
    return to_power;
}
// a way made one long, of the sum of its squares; straight on when it had none
Exactly one_long(const Point &way, Exact squares) {
    const Exact length = root(squares);
    if (length == 0) return {0, 0, 1};
    const float by = kept(1.0f / length);
    return {(Exact)way.x * by, (Exact)way.y * by, kept((Exact)way.z * by)};
}

// ---- 0xa64800 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Place4 { float m[4][4]; };
struct Follower {
    uint8_t unknown[0x15c];
    Turned turned;   // (its last number at 0x18c)
    uint8_t unknown_two[0xc];
    Point at;
    uint8_t unknown_three[0x38];
    uint16_t changed;
    uint8_t unknown_four, is_seen, unknown_five[0xc];
    void *followed;
    uint8_t is_kept, unknown_six[7];
    Place4 held;   // where it is on what it follows
    uint8_t is_level, unknown_seven[3];
    float slow, slow_to_turn;
    uint8_t is_new, unknown_eight[3];
    Place4 now;
};
static_assert(__builtin_offsetof(Follower, at) == 0x19c && __builtin_offsetof(Follower, changed) == 0x1e0 && __builtin_offsetof(Follower, followed) == 0x1f0 && __builtin_offsetof(Follower, held) == 0x1fc);
static_assert(__builtin_offsetof(Follower, is_level) == 0x23c && __builtin_offsetof(Follower, is_new) == 0x248 && __builtin_offsetof(Follower, now) == 0x24c);
struct Exact4 { Exact m[4][4]; };
using Order4 = const char *const[4][4];
Place4 put_on(const Place4 &held, const Exact4 &on, Order4 &orders) {
    Place4 to;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) {
            const char *const order = orders[r][c];
            const auto part = [&](int k) { return (Exact)held.m[r][order[k] - '0'] * on.m[order[k] - '0'][c]; };
            to.m[r][c] = kept(((part(0) + part(1)) + part(2)) + part(3));
        }
    return to;
}
// the same, but level: up is up, however what it follows leans
Exact4 made_level(const Place4 &it) {
    const float *const up = it.m[1], *const ahead = it.m[2];
    Point way = {ahead[0], ahead[1], ahead[2]};
    if (!(__builtin_fabsl(up[1]) >= __builtin_fabsl(ahead[1]))) {   // it goes up or down more than it leans: its top tells where it goes
        way = {up[0], up[1], up[2]};
        if (ahead[1] > 0) way = {-way.x, -way.y, -way.z};
    }
    const Exact none = (Exact)way.y * 0.0f;
    const Point across = {kept(way.z - none), kept((Exact)way.x * 0.0f - (Exact)way.z * 0.0f), kept(none - way.x)};
    const float length = kept(root(((Exact)across.x * across.x + (Exact)across.z * across.z) + (Exact)across.y * across.y));
    Exactly side = {across.x, across.y, 1};
    if (length != 0) {
        const Exact by = 1.0f / (Exact)length;
        const float by_kept = kept(by);
        side = {by * across.x, kept((Exact)across.y * by_kept), (Exact)across.z * by_kept};
    }
    const Exact flat = side.y * 0.0f;
    const Point on = {kept(flat - side.z), kept(side.z * 0.0f - side.x * 0.0f), kept(side.x - flat)};
    return {{{side.x, side.y, side.z, it.m[0][3]}, {0, 1, 0, it.m[1][3]}, {on.x, on.y, on.z, it.m[2][3]}, {it.m[3][0], it.m[3][1], it.m[3][2], it.m[3][3]}}};
}
struct Row { float x, y, z, unknown; };
struct Turn { Row rows[3]; };
Turn rows_of(const Place4 &it) {
    Turn to;
    for (int r = 0; r < 3; r++) to.rows[r].x = it.m[r][0], to.rows[r].y = it.m[r][1], to.rows[r].z = it.m[r][2];
    return to;
}
void now_changed(Follower *self) {
    if (self->is_seen) *(uint8_t *)&self->changed |= 3;
    else self->changed |= 2;
}
void __thiscall carried_along(Follower *self, const float *seconds) {
    g_repeats_zzu++;
    if (!self->followed) {   // what it followed is gone: so is it
        if (self->is_kept) return;
        ask((uint8_t *)self + 8, 0x20);
        void *&own = field<void *>(self, 0x20);
        if (own) ask(own, 0, 1u);
        own = nullptr;
        ask((uint8_t *)self - 4, 0, 1u);
        return;
    }
    Place4 on;
    tell(0xa637e0, self->followed, &on);
    static const Order4 LEVEL = {{"3201", "3021", "3021", "0312"}, {"0321", "2301", "2301", "2031"}, {"0321", "2301", "2301", "2031"}, {"0321", "2301", "2301", "2031"}};
    static const Order4 LEANING = {{"2310", "0231", "0231", "0231"}, {"3102", "3012", "3012", "0312"}, {"3102", "3012", "3012", "0312"}, {"3102", "3012", "3012", "0312"}};
    Exact4 as_is;
    if (!self->is_level) for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) as_is.m[r][c] = on.m[r][c];
    const Place4 to = self->is_level ? put_on(self->held, made_level(on), LEVEL) : put_on(self->held, as_is, LEANING);
    if (self->is_new) self->now = to, self->is_new = 0;

    // part of the way there, less the slower it is
    const auto part_of = [seconds](Exact slow) { return 1.0f - raised(*seconds * (Exact)111.111115f, slow); };
    const Exact much = part_of(1.0f - (Exact)self->slow);
    const float turn_slow = kept(1.0f - (Exact)self->slow_to_turn);
    const float (&from)[4] = self->now.m[3];
    const Point off = {kept(((Exact)to.m[3][0] - from[0]) * much), kept(((Exact)to.m[3][1] - from[1]) * much), kept((Exact)kept((Exact)to.m[3][2] - from[2]) * much)};
    const Point moved = {kept((Exact)off.x + from[0]), kept((Exact)off.y + from[1]), kept((Exact)off.z + from[2])};
    float was[4], will[4], between[4];
    Turn turn = rows_of(self->now);
    tell(0xbee5b0, &turn, was);
    turn = rows_of(to);
    tell(0xbee5b0, &turn, will);
    ((void *(__fastcall *)(void *, const void *, const void *, float))0xcc5c80)(between, was, will, kept(part_of(turn_slow)));
    tell(0xbee460, &turn, between);
    for (int r = 0; r < 3; r++) {
        float *const row = self->now.m[r];
        row[0] = turn.rows[r].x, row[1] = turn.rows[r].y, row[2] = turn.rows[r].z, row[3] = 0;
    }
    float *const last = self->now.m[3];
    last[0] = moved.x, last[1] = moved.y, last[2] = moved.z, last[3] = 1;
    self->at = moved;
    now_changed(self);
    Turned square;
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) square.rows[r][c] = self->now.m[r][c];
    squared(square, square.rows[2], square.rows[1]);
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) self->turned.rows[r][c] = square.rows[r][c];
    self->turned.turns = 0;
    now_changed(self);
}

// ---- 0x5a52f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Lights {
    uint8_t unknown[0x354];
    struct Kept { uint32_t id, unknown; } *its;
    int32_t room, many;
    uint8_t unknown_two[4], slides[0x14];
};
static_assert(__builtin_offsetof(Lights, slides) == 0x364);
struct Piece {
    uint8_t unknown[0x40], kind[0x58], placed[0xc4], next[0x34], is_backward;
};
static_assert(__builtin_offsetof(Piece, placed) == 0x98 && __builtin_offsetof(Piece, next) == 0x15c && __builtin_offsetof(Piece, is_backward) == 0x190);
struct Way { uint8_t unknown[0xc]; float length; };
struct Light {
    uint32_t is_lit, unknown;
    float red, green, blue, alpha;
    uint8_t unknown_two[0x28];
    Point at;
    uint8_t unknown_three[0x14];
    float wide;
};
static_assert(__builtin_offsetof(Light, at) == 0x40 && __builtin_offsetof(Light, wide) == 0x60);
struct Frame { const float *across, *up, *on, *where; };
template <int ORDER> Exact turned_in(const Frame &by, int c, const Point &v) { return summed<ORDER>((Exact)v.x * by.across[c], (Exact)v.y * by.up[c], (Exact)v.z * by.on[c]); }
void *all_lights() { return singleton<void *>(0x425920); }
bool is_under(const Point &at) {   // under the lowest corner of its square, and by more than a metre
    const LandHeights &land = *land_heights();
    const auto square_of = [](float at, float from, float size) { return whole(kept(below(kept(((Exact)at - from) / size)))); };
    const int32_t column = square_of(at.x, land.left, land.square_wide), row = square_of(at.z, land.top, land.square_deep);
    if (row < 0 || column < 0 || row >= land.deep || column >= land.wide) return false;
    const float *const corners = land.squares[(uint8_t)row * land.wide + column];
    float lowest = corners[0];
    for (int i = 1; i < 4; i++) if (lowest > corners[i]) lowest = corners[i];
    return (Exact)at.y + 1.0f < lowest;
}
void lit(Lights *self, const Point &first, const Point &second, int32_t colour) {
    if (self->many + 2 >= self->room) tell(0x5a23f0, &self->its, self->many + 0x20);
    const auto part = [colour](int by) { return kept((Exact)(colour >> by & 0xff) * 0.00392156886f); };
    for (int i = 0; i < 4; i++) {
        const uint32_t id = tell(0x9fea10, all_lights(), 0u, 0u);
        Light *const light = tell<Light *>(0x9fc8f0, all_lights(), id);
        light->is_lit = 1;
        light->at = i < 2 ? first : second;
        light->red = part(16), light->green = part(8), light->blue = part(0), light->alpha = part(24);
        light->wide = 3;
        tell(0x9fc980, all_lights(), id);
        self->its[self->many].id = id;
        self->many++;
    }
}
void __fastcall lights_put(Lights *self) {
    g_repeats_zzu++;
    const auto slides = [self] { return part<uint8_t, 0x12f54e0>(self->slides); };
    of(0x59be00, slides());
    while (self->many) {
        self->many--;
        tell(0x9fe2a0, all_lights(), self->its[self->many].id);
    }
    const int32_t colour = field<int32_t>(slides(), 0xb0);
    const auto is_bright = [colour](int by) { return (Exact)(colour >> by & 0xff) * 0.00392156886f > 0.300000012f; };
    if (!is_bright(16) && !is_bright(8) && !is_bright(0)) return;
    float phase = 0;
    for (void *slide = of<void *>(0x59b030, slides()); slide; slide = of<void *>(0x5d49d0, slide)) {
        for (Piece *piece = of<Piece *>(0x5d4fd0, slide); piece; piece = part<Piece, 0x12f5608>(piece->next)) {
            const auto kind = [piece] { return ask<void *>(piece->kind, 0x94, 0u); };
            Way *const one = of<Way *>(0xbc5ab0, kind());
            const float one_length = one->length;
            Way *const other = of<Way *>(0xbc5b40, kind());
            const float other_length = other->length, shorter = other_length > one_length ? one_length : other_length;
            const Exact inverse = 1.0f / (Exact)shorter;
            const float one_by = kept(one_length * inverse), other_by = kept(inverse * other_length);
            phase = kept((Exact)shorter + phase);
            const float *const placed = (const float *)(part<uint8_t, 0x130b5c8>(piece->placed) + 0xf0);
            const Frame by = {placed, placed + 4, placed + 8, placed + 12};
            const bool is_backward = piece->is_backward;
            Exact left = phase;
            while (left > 0) {
                const float along = is_backward ? phase : kept((Exact)shorter - phase);
                Point one_at, one_ahead, other_at, other_ahead;
                if (tell<uint8_t>(0xbcc740, one, kept((Exact)along * one_by), &one_at, &one_ahead, 0u, 0u) && tell<uint8_t>(0xbcc740, other, kept((Exact)along * other_by), &other_at, &other_ahead, 0u, 0u)) {
                    const Point near_at = {kept(turned_in<21>(by, 0, one_at) + by.where[0]), kept(turned_in<21>(by, 1, one_at) + by.where[1]), kept(turned_in<21>(by, 2, one_at) + by.where[2])};
                    const float far_x = kept(turned_in<210>(by, 0, other_at) + by.where[0]), far_z = kept(turned_in<21>(by, 2, other_at) + by.where[2]);
                    const Exact far_y = turned_in<21>(by, 1, other_at) + by.where[1];
                    const Point across = {kept((Exact)far_x - near_at.x), kept(far_y - near_at.y), kept((Exact)far_z - near_at.z)};
                    const Point middle = {kept(((Exact)far_x + near_at.x) * 0.5f), kept((far_y + near_at.y) * 0.5f), kept((Exact)kept((Exact)far_z + near_at.z) * 0.5f)};
                    const Exact squares = squared<210>(across.x, across.y, across.z);
                    Exactly out, out_there;   // how far out from each edge
                    if (squares == 0) {
                        const auto beside = [&by](const Point &ahead) {
                            const Exact x = turned_in<210>(by, 0, ahead), y = turned_in<21>(by, 1, ahead), z = turned_in<21>(by, 2, ahead);
                            const Exact none = y * 0.0f;
                            const Point way = {kept(none - z), kept(z * 0.0f - x * 0.0f), kept(x - kept(none))};
                            return one_long(way, squared<21>(way.x, way.y, way.z));
                        };
                        out = beside(one_ahead), out_there = beside(other_ahead);
                    } else {
                        const Exactly way = one_long(across, squares);
                        out = {kept(way.x * 0.5f), way.y * 0.5f, way.z * 0.5f}, out_there = out;
                    }
                    const Point first = {kept(near_at.x - out.x), kept(near_at.y - out.y), kept(near_at.z - out.z)};
                    const Point second = {kept(out_there.x + far_x), kept(out_there.y + far_y), kept(out_there.z + far_z)};
                    if (is_under(middle)) lit(self, first, second, colour);
                }
                left = (Exact)phase - 3.0f;
                phase = kept(left);
            }
            if (of<Piece *>(0x5d5030, slide) == piece) break;
        }
        if (of<void *>(0x59b090, slides()) == slide) break;
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa64800[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZU::CarriedAlong", 0xa64800, first_0xa64800, (&carried_along), &g_repeats_zzu);
static const uint8_t first_0x5a52f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x01, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZU::LightsPut", 0x5a52f0, first_0x5a52f0, (&lights_put), &g_repeats_zzu);
