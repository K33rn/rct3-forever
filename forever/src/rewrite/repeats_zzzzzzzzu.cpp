// The ways that the land round the park faces, smoothed over the rings it is made of, and the land's pieces filled in again for the card
// (tested by tools/equiv/tests/repeats_zzzzzzzzu.inc).
#include "whereabouts.h"
#include "bodies_apart.h"

namespace {

volatile long g_repeats_zzzzzzzzu;

enum : uint32_t { CORNERS_FACE = 0x30 };   // what a grid is asked for

// ---- 0x8f28b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Point &point_of(Plane &p) { return (Point &)p; }
struct Ring {   // of squares round the one before, each ring's corners in the order that one goes round it
    int32_t wide_within, deep_within, wide, deep;
    uint32_t unknown[2];
    Plane *ways;
    uint32_t unknown_two;
    const uint16_t (*faces)[3];   // first those with an edge within, then those with one outside
    uint32_t unknown_three[3];

    int32_t size() const { return (wide + deep) * 2; }
    int32_t size_within() const { return (wide_within + deep_within) * 2; }
};
static_assert(sizeof(Ring) == 0x30);
struct Rings {
    uint8_t *land;
    int32_t count;
    Ring *all;
    uint32_t unknown[4];
    Plane *ways;   // of the land's own corners at its edge, then those of each ring
};
static_assert(__builtin_offsetof(Rings, ways) == 0x1c);
void also(Plane &way, const Plane &face) { way.x = kept((Exact)way.x + face.x), way.y = kept((Exact)way.y + face.y), way.z = kept((Exact)way.z + face.z); }
void __thiscall rings_smoothed(Rings *self, const Plane *const *faces_within, const Plane *const *faces_outside) {
    g_repeats_zzzzzzzzu++;
    Plane *to = self->ways;
    const auto edge = [&](uint32_t column, uint32_t row, int first, int second) {
        Plane corners[4];
        ask(self->land, CORNERS_FACE, corners, column, row);
        point_of(*to++) = point_of(corners[first]), point_of(*to++) = point_of(corners[second]);
    };
    const uint32_t wide = self->land[ACROSS], deep = self->land[ALONG];
    for (uint32_t i = 0; i < wide; i++) edge(i, 0, 0, 1);
    for (uint32_t i = 0; i < deep; i++) edge(wide - 1, i, 1, 3);
    for (uint32_t i = wide; i-- > 0;) edge(i, deep - 1, 3, 2);
    for (uint32_t i = deep; i-- > 0;) edge(0, i, 2, 0);

    for (int32_t i = 0; i < self->count; i++) memset(self->all[i].ways, 0, (uint32_t)self->all[i].size() * sizeof(Plane));
    // the first ring has a face on each of its corners within, and one from corner to corner
    const int32_t size = self->all[0].size();
    Plane *const ways = self->all[0].ways;
    const auto after = [size](int32_t i) { return i + 1 < size ? i + 1 : 0; };
    for (int32_t i = 0; i < size; i++) also(ways[after(i)], faces_within[0][i]);
    for (int32_t i = 0; i < size; i++) also(ways[i], faces_outside[0][i]), also(ways[after(i)], faces_outside[0][i]);
    for (int32_t i = 1; i < self->count; i++) {
        const Ring &ring = self->all[i];
        const uint16_t (*corners)[3] = ring.faces;
        const auto add = [&](const Plane *faces, int32_t count) {
            for (int32_t k = 0; k < count; k++, corners++)
                for (const uint16_t corner : *corners) also(self->ways[corner], faces[k]);
        };
        add(faces_within[i], ring.size_within()), add(faces_outside[i], ring.size());
    }
    for (int32_t i = 0; i < self->count; i++)
        for (int32_t k = 0; k < self->all[i].size(); k++) {
            Plane &way = self->all[i].ways[k];
            made_one_long(way, root(squared<102>((Exact)way.x, (Exact)way.y, (Exact)way.z)));
        }
}

// ---- 0x8c8100 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct LandSquare { float heights[4]; uint32_t unknown[2]; };
struct LandPiece {   // some squares of the land, drawn from two buffers: as its slope across looks, and as its slope along does
    uint8_t left, top, right, bottom;
    uint32_t unknown[5];
    void *buffers[2];   // across, along
    uint8_t is_filled[2], unknown_two[2];
    struct Spot { float u, v; } *spots[2];
    uint32_t unknown_three[2];
};
static_assert(sizeof(LandPiece) == 0x34);
struct LandCorner { float x, y, z; uint32_t colour; LandPiece::Spot spot; };
static_assert(sizeof(LandCorner) == 0x18);
struct Land {
    enum : uint32_t { IS_ACROSS = 0x10000000 };
    void *table;
    uint8_t wide, deep, unknown[6];
    float left, front, square_wide, square_deep;
    uint32_t unknown_two[2];
    const LandSquare *squares;
    uint32_t unknown_three[6];
    LandPiece *pieces;
    uint8_t unknown_four[0x30];
    uint32_t *stale, *sorted;   // the pieces to be filled, by number, and which of the two
    int32_t stale_count;
    uint8_t unknown_five[4], is_all_filled, unknown_six[0x5f], looks_across;

    void those_seen_first();
    void fill(LandPiece &piece, bool is_across);
};
static_assert(__builtin_offsetof(Land, squares) == 0x24 && __builtin_offsetof(Land, pieces) == 0x40 && __builtin_offsetof(Land, stale) == 0x74 && __builtin_offsetof(Land, is_all_filled) == 0x84 &&
              __builtin_offsetof(Land, looks_across) == 0xe4);
void Land::those_seen_first() {
    int32_t count = 0;
    for (int pass = 0; pass < 2; pass++)
        for (int32_t i = 0; i < stale_count; i++)
            if ((((stale[i] & IS_ACROSS) != 0) == looks_across) == !pass) sorted[count++] = stale[i];
    for (int32_t i = 0; i < stale_count; i++) stale[i] = sorted[i];
}
struct Fade {   // over the three squares at each edge of the land
    enum : int32_t { SQUARES = 3 };
    float sides[2];

    Fade(int32_t at, int32_t last) {
        const auto set = [this](int near_edge, int32_t from_edge) {
            const Exact is = (Exact)from_edge * 0.333333343f;
            sides[near_edge] = kept(is), sides[!near_edge] = kept(is + 0.333333343f);
        };
        sides[0] = sides[1] = 1;
        if (at < SQUARES) set(0, at);
        else if (at > last - SQUARES) set(1, last - at);
    }
};
void Land::fill(LandPiece &piece, bool is_across) {
    enum : uint32_t { GIVES = 0x10, OPENS = 8, CLOSES = 0xc };
    const int32_t across = piece.right - piece.left + 1, which = is_across ? 0 : 1;
    void *const buffer = ask<void *>(piece.buffers[which], GIVES, 0u);
    LandCorner *corner = ask<LandCorner *>(buffer, OPENS, 0u, (piece.bottom - piece.top + 1) * across * 4, 0u);
    if (corner) {
        LandPiece::Spot *spot = piece.spots[which];
        for (int32_t z = piece.top; z <= piece.bottom; z++) {
            const Fade along(z, deep - 1);
            for (int32_t x = piece.left; x <= piece.right; x++) {
                const Fade fade(x, wide - 1);
                const LandSquare &square = squares[wide * z + x];
                Plane unused[4];
                ask(this, CORNERS_FACE, unused, x, z);
                for (int32_t k = 0; k < 4; k++, corner++, spot++) {
                    Plane way;
                    corner->x = kept((Exact)(x + (k & 1)) * square_wide + left);
                    corner->y = square.heights[k];
                    corner->z = kept((Exact)(z + (k >> 1)) * square_deep + front);
                    corner->colour = ~0u;
                    tell(0x8c4ac0, this, &way, x, z, k, (uint32_t)is_across);
                    const Exact slope = (Exact)way.y / way.x;
                    const float rounded_slope = kept(slope);
                    const Exact flat = 1.0f / root(slope * rounded_slope + 1.0f), steep = (Exact)rounded_slope * kept(flat);
                    const float aside = fade.sides[k & 1], ahead = along.sides[k >> 1], shows = aside < ahead ? aside : ahead;
                    corner->spot = {kept(is_across ? flat : -flat), kept(-(1.0f - (Exact)shows) + steep * shows)};
                    *spot = corner->spot;
                }
            }
        }
    }
    ask(buffer, CLOSES);
    piece.is_filled[which] = 1;
}
void __fastcall land_piece_filled(Land *self) {   // (one each time, so that it is not noticed)
    g_repeats_zzzzzzzzu++;
    enum : uint32_t { WAITS = 0x10edae8, IS_LAND_FILLED = 0x89 };
    if (at(WAITS)) return;
    self->those_seen_first();
    if (self->stale_count > 0) {
        const uint32_t first = self->stale[0];
        self->stale_count--;
        for (int32_t i = 0; i < self->stale_count; i++) self->stale[i] = self->stale[i + 1];
        self->fill(self->pieces[first & ~(uint32_t)Land::IS_ACROSS], first & Land::IS_ACROSS);
    }
    if (self->is_all_filled || self->stale_count > 0) return;
    self->is_all_filled = 1;
    called<uint8_t *>(0x440fd0)[IS_LAND_FILLED] = 1;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8f28b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZZU::RingsSmoothed", 0x8f28b0, first_0x8f28b0, (&rings_smoothed), &g_repeats_zzzzzzzzu);
static const uint8_t first_0x8c8100[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x34, 0x01, 0x00, 0x00, 0xa1, 0xe8};
REWRITE("RepeatsZZZZZZZZU::LandPieceFilled", 0x8c8100, first_0x8c8100, (&land_piece_filled), &g_repeats_zzzzzzzzu);
