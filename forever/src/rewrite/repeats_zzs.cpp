// The squares of land chosen shown with moving edges, and streaks of light drawn from what is bright in a picture.
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzs;

struct Point { float x, y, z; };

// ---- 0xa93a50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Tool {
    uint8_t unknown[0x15c];
    struct Square { uint8_t column, row; } from, to;   // as pulled over
    uint8_t unknown_two[8];
    void *edge_picture;
    uint8_t unknown_three[0x18];
    void *grid_picture;
    uint8_t unknown_four[0x10];
    void *more;
    uint8_t unknown_five[0x54];
    Square at;
    uint8_t unknown_six[0xe];
    Point middle;
    uint8_t unknown_seven[5], is_pulled;
};
static_assert(__builtin_offsetof(Tool, edge_picture) == 0x168 && __builtin_offsetof(Tool, grid_picture) == 0x184 && __builtin_offsetof(Tool, more) == 0x198 && __builtin_offsetof(Tool, at) == 0x1f0);
static_assert(__builtin_offsetof(Tool, middle) == 0x200 && __builtin_offsetof(Tool, is_pulled) == 0x211);
struct Land {
    void *functions;
    uint8_t columns, rows, unknown[6];
    float x, z, wide, deep;
};
Land *land_now() {
    void *const all = singleton<void *>(0x40a090);
    if (!(field<uint8_t>(all, 0x2c) & 1)) of(0x800860, all);
    return field<Land *>(all, 0x54);
}
// something drawn once: its places and corners filled, then given up
struct Drawn {
    void *places, *corners;
    void *to_places, *to_corners;
    Drawn(uint32_t many_places, uint32_t of_kind, uint32_t many_corners) {
        const auto open = [](void *it, uint32_t many) { return ask<void *>(it, 8, 0u, many, 0u); };
        places = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(many_places, of_kind, 3), to_places = open(places, many_places);
        corners = ((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(many_corners, 3), to_corners = open(corners, many_corners);
    }
    void draw(void *device) {
        typedef uint32_t U;
        ask(places, 0xc), ask(corners, 0xc);
        void *const shape = ((void *(__fastcall *)(U, void *, void *, U, U, U, U, U, U, U))0xbe8fe0)(3, places, corners, 0x40000000, 0, 0, 0, 0, 0, 0);
        ask(device, 0x44, shape);
        const auto is_last = [](void *it) { return !--field<uint16_t>(it, 4); };
        if (is_last(places)) ask(places, 0, 1u);
        if (is_last(corners)) ask(corners, 0, 1u);
        if (is_last(shape)) ask(shape, 4);
    }
};
void *device_set(void *picture) {
    if (at<uint8_t>(0x1400304) & 1) of(0xcd75c0, (void *)0x1400160);
    void *const device = at<void *>(0x13d0db8);
    ask(device, 0xb8, 2u, 0x1400240u);
    ask(device, 0xac, picture, at<uint32_t>(0x13d0e34));
    return device;
}
void grid_drawn(Tool *self) {   // the whole of the land under a grid, twice over
    at<uint8_t>(0x1400304) |= 1, at<float>(0x14002fc) = 0.01f;
    void *const device = device_set(self->grid_picture);
    Drawn drawn(8, 0x2201, 12);
    const Land &land = *land_now();
    struct Corner { Point at; uint32_t colour; float u, v, u_far, v_far; } *const to = (Corner *)drawn.to_places;
    const float x = land.x, z = land.z, columns = land.columns, rows = land.rows;
    const Exact xs[] = {(Exact)land.wide * 0.0f + x, (Exact)columns * land.wide + x}, zs[] = {(Exact)land.deep * 0.0f + z, (Exact)rows * land.deep + z};
    const auto far_off = [](Exact at, bool is_new, float middle) { return kept(((is_new ? at : (Exact)kept(at)) - middle) * 0.0125000002f + 0.5f); };   // (rounded once it was kept)
    const uint32_t colours[] = {(at<uint32_t>(0x10f2514) & 0xffffff) | 0x7f000000, (at<uint32_t>(0x10f2518) & 0xffffff) | 0x4c000000};
    const int32_t now = at<int32_t>(0x13cdf88);
    const float heights[] = {kept((Exact)now + 0.25f), kept((Exact)(now - at<int32_t>(0x10f2500)) + 0.25f)};
    for (int which = 0; which < 2; which++) {
        for (int corner = 0; corner < 4; corner++) {
            const bool is_right = corner >= 2, is_far = corner % 2;
            to[which * 4 + corner] = {{is_right ? kept(xs[1]) : x, heights[which], is_far ? kept(zs[1]) : z}, colours[which], is_right ? columns : 0, is_far ? rows : 0,
                far_off(xs[is_right], !which && !is_far, self->middle.x), far_off(zs[is_far], !which && !is_right, self->middle.z)};
        }
    }
    static const uint8_t CORNERS[] = {4, 5, 6, 6, 5, 7, 0, 1, 2, 2, 1, 3};
    for (int i = 0; i < 12; i++) ((uint16_t *)drawn.to_corners)[i] = CORNERS[i];
    drawn.draw(device);
    at<uint8_t>(0x1400304) |= 1, at<float>(0x14002fc) = 0;
}
void __fastcall chosen_shown(Tool *self) {
    g_repeats_zzs++;
    void *const device = device_set(self->edge_picture);
    int32_t left = self->at.column, right = left, top = self->at.row, bottom = top;
    if (self->is_pulled) {
        const auto in_order = [](int32_t a, int32_t b, int32_t &least, int32_t &most) { least = a < b ? a : b, most = a < b ? b : a; };
        in_order(self->from.column, self->to.column, left, right);
        in_order(self->from.row, self->to.row, top, bottom);
    }
    const int32_t columns = right - left + 1, rows = bottom - top + 1, edges = (columns + rows) * 2;
    Drawn drawn(edges * 4, 0x1201, edges * 6);
    Land *const land = land_now();
    const float moved = kept((Exact)(at<int32_t>(0x13cdf88) - at<int32_t>(0x10f2500)));
    struct { Point at; uint32_t unknown; } corners[4];   // of a square
    const auto look = [&](int32_t column, int32_t row) { ask(land, 0x2c, corners, column, row); };
    const auto edge = [&](int32_t which, int from, int to) {
        ((uint32_t(__thiscall *)(void *, int32_t, void *, void *, uint32_t, float, Point, Point))0xa91d70)(self, which, drawn.to_places, drawn.to_corners, 0x4cffff00, moved, corners[from].at, corners[to].at);
    };
    for (int32_t column = left; column <= right; column++) {
        const int32_t which = column - left;
        look(column, top), edge(which, 0, 1);
        if (top != bottom) look(column, bottom);
        edge(which + columns, 3, 2);
    }
    for (int32_t row = top; row <= bottom; row++) {
        const int32_t which = columns * 2 + row - top;
        look(left, row), edge(which, 2, 0);
        if (left != right) look(right, row);
        edge(which + rows, 1, 3);
    }
    drawn.draw(device);
    if (at<uint32_t>(0x10edcd0)) grid_drawn(self);
    if (self->more) of(0xabe230, self->more);
}

// ---- 0xc1d7e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Streaks {
    uint8_t unknown[8];
    uint32_t wide, high;
    uint8_t unknown_two[0x10];
    void *bright, *shown, *from, *into;   // pictures
    uint8_t unknown_three[4];
    void *places, *shape;
    uint8_t unknown_four[0x10];
    uint32_t drawing;
    uint8_t unknown_five[0x14];
    uint8_t is_added;
    uint8_t unknown_six[0x1f];
    uint32_t times, many;
    float fading, spread, turned;
};
static_assert(__builtin_offsetof(Streaks, bright) == 0x20 && __builtin_offsetof(Streaks, places) == 0x34 && __builtin_offsetof(Streaks, drawing) == 0x4c && __builtin_offsetof(Streaks, is_added) == 0x64 && __builtin_offsetof(Streaks, times) == 0x84);
struct Spot { float u, v; };
struct Colour { float r, g, b, a; };
struct Three { Spot at[3]; };   // a triangle that covers all of a picture
Three covering(Spot from, Spot across, Spot down) {
    Three its;
    tell(0xc1c2e0, &its, &from, &across, &down);
    return its;
}
Exact raised(Exact value, Exact power) {   // (by the game's library)
    Exact given;
    uint32_t function = 0xddd040;
    __asm__ volatile("call *%1" : "=t"(given), "+a"(function) : "0"(power), "u"(value) : "st(1)", "ecx", "edx", "memory", "cc");
    return given;
}
Exact as_many(uint32_t it) {   // (as the game's compiler does it: rounded in the sum, when that is not exact)
    const int32_t taken = (int32_t)it;
    return taken >= 0 ? (Exact)taken : (Exact)taken + 4294967296.0f;
}
uint32_t packed(const Colour &its) {
    const auto part = [](float of_one) { return (uint32_t)whole((Exact)of_one * 255.0f); };
    return ((part(its.r) | 0xffffff00) << 8 | part(its.g)) << 8 | part(its.b);
}
void __thiscall streaks_drawn(Streaks *self, void **device) {
    g_repeats_zzs++;
    enum { DOTS = 4 };
    Colour *const rainbow = (Colour *)0x13e4880;   // white, blue, green, red, black (and what is kept after them)
    if (!(at<uint8_t>(0x13e48d0) & 1)) {
        static const float COLOURS[5][3] = {{1, 1, 1}, {0.75f, 0.75f, 1}, {0.5f, 1, 0.5f}, {1, 0.25f, 0.25f}, {0, 0, 0}};
        at<uint32_t>(0x13e48d0) |= 1;
        for (int i = 0; i < 5; i++) rainbow[i].r = COLOURS[i][0], rainbow[i].g = COLOURS[i][1], rainbow[i].b = COLOURS[i][2];
    }
    const Exact wide = as_many(self->wide), high = as_many(self->high);
    const float column = kept(1.0f / wide), row = kept(1.0f / high);
    const Three on_screen = covering({-0.53125f, -0.53125f}, {kept(wide), 0}, {0, kept(high)}), in_picture = covering({0, 0}, {1, 0}, {0, 1});
    for (uint32_t streak = 0; streak < self->many; streak++) {
        const Exact angle = as_many(streak) * 6.28318548f / as_many(self->many) + self->turned;
        Exact cosine = angle, sine = angle;
        __asm__("fcos" : "+t"(cosine));
        __asm__("fsin" : "+t"(sine));
        const Spot step = {kept(cosine * column), kept(sine * row)};
        float far_apart = 1;
        for (uint32_t time = 1; time <= self->times; time++) {
            float how_far[DOTS], strengths[DOTS], all = 0;
            Spot off[DOTS];
            for (int i = 0; i < DOTS; i++) {
                how_far[i] = kept((Exact)i * far_apart + 0.5f);
                off[i] = {kept((Exact)how_far[i] * step.u), kept((Exact)how_far[i] * step.v)};
                const Exact strength = raised(self->fading, how_far[i]);
                strengths[i] = kept(strength), all = kept(strength + all);
            }
            all = kept(1.0f / (Exact)all);
            uint32_t colours[DOTS];
            for (int i = 0; i < DOTS; i++) {
                const Exact exactly = root(how_far[i]) * self->spread * 4.0f;
                const float so_far = kept(exactly);
                uint32_t which = (uint32_t)whole(exactly);
                if (which > 4) which = 4;
                const Colour &from = rainbow[which], &to = rainbow[which + 1];
                const float part = kept(so_far - (Exact)which), b_on = kept((Exact)to.b - from.b), r_on = kept(((Exact)to.r - from.r) * part), strength = kept((Exact)all * strengths[i]);
                const float r = kept((Exact)r_on + from.r), g = kept(((Exact)to.g - from.g) * part + from.g);
                colours[i] = packed({kept((Exact)r * strength), kept((Exact)g * strength), kept(((Exact)b_on * part + from.b) * strength), 1});
            }
            struct Corner { float x, y, z, w; Spot dot; struct { Spot dot; float none; } others[DOTS - 1]; } *const to = ask<Corner *>(self->places, 8, 0u, 3u, 0u);
            for (int k = 0; k < 3; k++) {
                const auto dot = [&](int i) { return Spot{kept((Exact)off[i].u + in_picture.at[k].u), kept((Exact)off[i].v + in_picture.at[k].v)}; };
                to[k].x = on_screen.at[k].u, to[k].y = on_screen.at[k].v, to[k].z = 0, to[k].w = 1, to[k].dot = dot(0);
                for (int i = 1; i < DOTS; i++) to[k].others[i - 1] = {dot(i), 0};
            }
            ask(self->places, 0xc);
            const bool is_last = time == self->times;
            const uint32_t is_put_over = is_last && (self->is_added || streak > 0);
            void *const picture = of<void *>(0xbfc470, time == 1 ? self->bright : self->from);
            uint8_t none[1], room[0x100];
            typedef const void *P;
            void *const drawing = ((void *(__thiscall *)(void *, P, P, P, P, P, P, P, P, P, P, P, P, P, P, P, P))0xc1cd50)(room, &picture, &is_put_over, &colours[0], &colours[1], &colours[2], &colours[3], none, none, none, none, none,
                none, none, none, none, none);
            ask(device, 0xb0, self->drawing, drawing);
            ask(device, 0xc8, is_last ? self->shown : self->into);
            ask(device, 0x34);
            ask(device, 0x44, self->shape);
            ask(device, 0x50);
            ask(self->places, 0x14);
            far_apart = kept((Exact)far_apart * 4.0f);
            void *const other = self->into;
            self->into = self->from, self->from = other;
        }
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa93a50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0xf6, 0x05};
REWRITE("RepeatsZZS::ChosenShown", 0xa93a50, first_0xa93a50, (&chosen_shown), &g_repeats_zzs);
static const uint8_t first_0xc1d7e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x01, 0x00, 0x00, 0xf6, 0x05};
REWRITE("RepeatsZZS::StreaksDrawn", 0xc1d7e0, first_0xc1d7e0, (&streaks_drawn), &g_repeats_zzs);
