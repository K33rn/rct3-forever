// The light on the land where it has changed: which way each square's corners face. And what falls from the sky, drawn all about whoever looks
// (tested by tools/equiv/tests/repeats_zzzzzzzzz.inc).
#include "land_levels.h"
#include "made_and_ended.h"
#include "squares_shown.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzz;

// ---- 0x8c1990 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Normal {
    float x, y, z, spare;
    void add(const Normal &its) { x = kept((Exact)x + its.x), y = kept((Exact)y + its.y), z = kept((Exact)z + its.z); }
};
struct LandSquare {
    float heights[4];   // at the left top, right top, left bottom and right bottom
    uint8_t unknown[3], joined, unknown_two[4];
};
static_assert(sizeof(LandSquare) == 0x18 && __builtin_offsetof(LandSquare, joined) == 0x13);
struct LandChunk {   // of the land as it is shown, 32 squares a side
    uint8_t left, top, right, bottom, unknown[8];
    void *shape;
    uint8_t unknown_two[0x24];
};
static_assert(sizeof(LandChunk) == 0x34);
struct LandShown {
    uint8_t unknown[4], wide, deep, unknown_two[0xe];
    float square_wide, square_deep;
    uint8_t unknown_three[8];
    const LandSquare *squares;
    uint8_t unknown_four[0x14], chunks_across, unknown_five[3];
    const LandChunk *chunks;
    uint8_t unknown_six[0x18];
    Normal (*normals)[4];   // for each square, at the corners in the order of its heights
    uint8_t unknown_seven[0x10], has_small_corners;
};
static_assert(__builtin_offsetof(LandShown, square_wide) == 0x14 && __builtin_offsetof(LandShown, squares) == 0x24 && __builtin_offsetof(LandShown, chunks_across) == 0x3c &&
              __builtin_offsetof(LandShown, normals) == 0x5c && __builtin_offsetof(LandShown, has_small_corners) == 0x70);
// A square is two triangles, either side of the line from its right top to its left bottom.
void triangles_face(Normal *to, const LandShown &land, const LandSquare &square) {
    const float *const high = square.heights, wide = land.square_wide, deep = land.square_deep;
    const float back = kept((Exact)high[0] - high[2]), over = kept((Exact)high[1] - high[2]), along = kept((Exact)high[3] - high[2]), none = kept(over * (Exact)0.0f);
    const float level = kept((Exact)deep * wide);
    to[0].x = kept((Exact)back * deep - (Exact)deep * over), to[0].y = level, to[0].z = kept((Exact)back * wide - none);
    to[1].x = kept(-(Exact)deep * along - none), to[1].y = level, to[1].z = kept((Exact)over * wide - (Exact)along * wide);
}
void made_one_long(Normal &v) {
    const Exact length = root(squared<210>(v.x, v.y, v.z));
    if (length == 0) return (void)(v.z = 1);
    const Exact by = 1.0f / length;
    v.x = kept(by * v.x), v.y = kept(by * v.y), v.z = kept(by * v.z);
}
void __fastcall land_lit(LandShown *self, uint32_t, uint8_t left, uint8_t top, uint8_t right, uint8_t bottom) {
    g_repeats_zzzzzzzzz++;
    enum : uint8_t { TO_LEFT = 1, TO_RIGHT = 2, TO_TOP = 4, TO_BOTTOM = 8, TO_LEFT_TOP = 0x10, TO_RIGHT_TOP = 0x20, TO_LEFT_BOTTOM = 0x40, TO_RIGHT_BOTTOM = 0x80 };
    // what every triangle faces, of these squares and those around them
    const int32_t wide = right - left + 3, count = (bottom - top + 3) * wide * 2;
    Normal *const faces = ((Normal *(__cdecl *)(uint32_t))0xbcdfd0)(count * sizeof(Normal));
    if (faces)
        for (int32_t i = 0; i < count; i++) *(uint32_t *)&faces[i].spare = NO_NUMBER;
    Normal *face = faces;
    for (int32_t z = top - 1; z <= bottom + 1; z++)
        for (int32_t x = left - 1; x <= right + 1; x++, face += 2) {
            if (x >= 0 && x < self->wide && z >= 0 && z < self->deep) triangles_face(face, *self, self->squares[self->wide * z + x]);
            else
                for (int i = 0; i < 2; i++) face[i].x = face[i].y = face[i].z = 0;
        }
    // each corner faces as the triangles about it do together, but for those the square is not joined to; the land goes on level beyond its edges
    const float level = kept((Exact)self->square_deep * self->square_wide);
    const uint8_t last_x = self->wide - 1, last_z = self->deep - 1;
    for (int32_t z = top; z <= bottom; z++)
        for (int32_t x = left; x <= right; x++) {
            const uint8_t joined = self->squares[self->wide * z + x].joined;
            Normal *const to = self->normals[self->wide * z + x];
            const auto about = [&](int32_t over, int32_t down, int32_t which) -> const Normal & { return faces[((z - top + 1 + down) * wide + x - left + 1 + over) * 2 + which]; };
            const bool is_left = x == 0, is_right = x == last_x, is_top = z == 0, is_bottom = z == last_z;
            // a square beside: both its triangles meet the corner, or only one
            const auto both = [&](Normal &sum, uint8_t way, bool is_edge, int32_t over, int32_t down) {
                if (joined & way) sum.add(about(over, down, 0)), sum.add(about(over, down, 1));
                else if (is_edge) sum.y = kept((Exact)level + level + sum.y);
            };
            const auto one = [&](Normal &sum, uint8_t way, bool is_edge, int32_t over, int32_t down, int32_t which) {
                if (joined & way) sum.add(about(over, down, which));
                else if (is_edge) sum.y = kept((Exact)level + sum.y);
            };
            const auto begun = [](Normal &sum, const Normal &its) { *(Bits *)&sum = *(const Bits *)&its; };
            // (the sum of its own two and the one to the side is rounded once across)
            const auto begun_with_both = [&](Normal &sum, uint8_t way, bool is_edge, int32_t over, int32_t which) {
                const Normal &first = about(0, 0, 0), &second = about(0, 0, 1);
                const Exact across = (Exact)first.x + second.x;
                sum.x = kept(across), sum.y = kept((Exact)first.y + second.y), sum.z = kept((Exact)first.z + second.z);
                one(sum, way, is_edge, over, 0, which);
                if (joined & way) sum.x = kept(across + about(over, 0, which).x);
            };
            begun(to[0], about(0, 0, 0));
            both(to[0], TO_LEFT, is_left, -1, 0), both(to[0], TO_TOP, is_top, 0, -1), one(to[0], TO_LEFT_TOP, is_left && is_top, -1, -1, 1);
            made_one_long(to[0]);
            begun_with_both(to[1], TO_RIGHT, is_right, 1, 0);
            one(to[1], TO_TOP, is_top, 0, -1, 1), both(to[1], TO_RIGHT_TOP, is_right && is_top, 1, -1);
            made_one_long(to[1]);
            begun_with_both(to[2], TO_LEFT, is_left, -1, 1);
            one(to[2], TO_BOTTOM, is_bottom, 0, 1, 0), both(to[2], TO_LEFT_BOTTOM, is_left && is_bottom, -1, 1);
            made_one_long(to[2]);
            begun(to[3], about(0, 0, 1));
            both(to[3], TO_RIGHT, is_right, 1, 0), both(to[3], TO_BOTTOM, is_bottom, 0, 1), one(to[3], TO_RIGHT_BOTTOM, is_right && is_bottom, 1, 1, 0);
            made_one_long(to[3]);
        }
    // and told to the card
    enum : uint32_t { CORNERS = 0x10, NORMAL_AT = 0xc, SMALL = 0x18, LARGE = 0x1c, A_SIDE = 32 };
    const int32_t size = self->has_small_corners ? SMALL : LARGE;
    const auto higher = [](uint8_t a, uint8_t b) { return (int32_t)(a > b ? a : b); };
    const auto lower = [](uint8_t a, uint8_t b) { return (int32_t)(a < b ? a : b); };
    for (int32_t down = top / A_SIDE; down <= bottom / (int32_t)A_SIDE; down++)
        for (int32_t over = left / A_SIDE; over <= right / (int32_t)A_SIDE; over++) {
            const LandChunk &chunk = self->chunks[self->chunks_across * down + over];
            const int32_t from_x = higher(left, chunk.left), from_z = higher(top, chunk.top), to_x = lower(right, chunk.right), to_z = lower(bottom, chunk.bottom);
            void *const corners = ask<void *>(chunk.shape, CORNERS, 0u);
            const int32_t row = (chunk.right - chunk.left + 1) * 4, first = (from_z - chunk.top) * row + (from_x - chunk.left) * 4, many = (to_x - from_x + 1) * 4 + (to_z - from_z) * row;
            uint8_t *const memory = ask<uint8_t *>(corners, 8, first, many, 0u);
            for (int32_t z = from_z; z <= to_z; z++) {
                uint8_t *to = memory + (z - from_z) * row * size + NORMAL_AT;
                for (int32_t x = from_x; x <= to_x; x++)
                    for (const Normal &its : self->normals[self->wide * z + x]) {
                        for (int i = 0; i < 3; i++) ((uint32_t *)to)[i] = ((const uint32_t *)&its)[i];
                        to += size;
                    }
            }
            card_closed(corners);
        }
    freed(faces);
}

// ---- 0x986d40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Falling {
    Point at;
    float unknown[5], size, turn, unknown_two[2];
};
static_assert(sizeof(Falling) == 0x30 && __builtin_offsetof(Falling, size) == 0x20);
struct FallingKind {   // they fill a box, again and again in each direction
    Point box;
    float unknown[3];
    int32_t count;
    const Falling *all;
    uint32_t unknown_two[4];
};
static_assert(sizeof(FallingKind) == 0x30);
struct Splashes {   // on the ground, close together
    Falling all[16];
    int32_t count;
    uint32_t unknown[3];
    Point at;
    uint32_t unknown_two[5];
};
static_assert(sizeof(Splashes) == 0x330);
struct Sky {
    uint8_t unknown[0x10];
    FallingKind kinds[3];
    uint32_t unknown_two, drawn_with, unknown_three[2];
    Splashes splashes[8];
    int32_t splash_count;   // of them all
    float splash_box;
    uint32_t splash_picture;
    uint32_t splash_square[4];
};
static_assert(__builtin_offsetof(Sky, drawn_with) == 0xa4 && __builtin_offsetof(Sky, splashes) == 0xb0 && __builtin_offsetof(Sky, splash_count) == 0x1a30);
struct Looker {
    Point side, up, ahead, at;
};
struct Light { float red, green, blue; };
uint32_t coloured(const Light &light, uint32_t shows, Exact by) { return colour_bytes(shows, light.red * by, kept(light.green * by), kept(light.blue * by)); }
template <class Put> void numbers_put(void *numbers, int32_t count, Put &&done) {
    uint16_t *to = card_opened<uint16_t>(numbers, count * 6);
    if (!to) return;
    for (int32_t i = 0; i < count; i++) to = square_numbers(to, i * 4);
    card_closed(numbers);
    done();
}
void splashes_drawn(const Sky &self, const Looker &looker, const Light &light) {
    const float size = self.splash_box, half = halfway(size);
    const float x = kept((Exact)looker.ahead.x * size + looker.at.x);
    const Exact z = (Exact)kept((Exact)looker.ahead.z * size) + looker.at.z, half_z = (Exact)size * 0.5f;
    const float least_x = kept((Exact)x - half), least_z = kept(z - half_z), most_x = kept((Exact)half + x), most_z = kept(half_z + z);
    const float box_x = box_at(x, size), box_z = box_at(z, size);
    const uint32_t *const square = self.splash_square;
    const LandHeights &land = *land_heights();
    const int32_t count = self.splash_count;
    void *const corners = card_vertices(count * 4, SquareCorner::KIND);
    SquareCorner *const memory = card_opened<SquareCorner>(corners, count * 4);
    if (SquareCorner *to = memory) {
        for (const Splashes &group : self.splashes) {
            const float at_x = kept(back_in(kept((Exact)box_x + group.at.x), least_x, most_x)), at_z = kept(back_in(kept((Exact)box_z + group.at.z), least_z, most_z));
            const Exact ground = height_at<false>(land, at_x, at_z);
            if (group.count <= 0) continue;
            const uint32_t colour = coloured(light, 0xbf, 0.75f);
            const Exact side_x = (Exact)looker.side.x * 0.100000001f;
            const float side_y = kept((Exact)looker.side.y * 0.100000001f), side_z = kept((Exact)looker.side.z * 0.100000001f);
            const Point up = {kept((Exact)looker.up.x * 0.100000001f), kept((Exact)looker.up.y * 0.100000001f), kept((Exact)looker.up.z * 0.100000001f)};
            for (const Falling *its = group.all; its < group.all + group.count; its++, to += 4) {
                const float x = kept((Exact)at_x + its->at.x), y = kept(ground + its->at.y), z = kept((Exact)at_z + its->at.z);
                const Exact left_z = (Exact)z - side_z, right_x = side_x + x;
                const Point left = {kept(x - side_x), kept((Exact)y - side_y), kept(left_z)}, right = {kept(right_x), kept((Exact)side_y + y), kept((Exact)side_z + z)};
                to[0] = {kept((Exact)left.x + up.x), kept((Exact)left.y + up.y), kept(left_z + up.z), colour, square[0], square[1]};
                to[1] = {kept(right_x + up.x), kept((Exact)right.y + up.y), kept((Exact)right.z + up.z), colour, square[2], square[1]};
                to[2] = {kept((Exact)left.x - up.x), kept((Exact)left.y - up.y), kept((Exact)left.z - up.z), colour, square[0], square[3]};
                to[3] = {kept((Exact)right.x - up.x), kept((Exact)right.y - up.y), kept((Exact)right.z - up.z), colour, square[2], square[3]};
            }
        }
        card_closed(corners);
    }
    void *const numbers = card_numbers(count * 6);
    numbers_put(numbers, count, [&] {
        if (!memory) return;
        plainly_pictured(self.splash_picture);
        squares_drawn(corners, numbers);
    });
    card_dropped(corners), card_dropped(numbers);
}
// (the colour of a kind that has none of its own is that of the last drawn)
void kind_drawn(const Sky &self, int32_t which, const Looker &looker, const Light &light, uint32_t &colour) {
    enum : int32_t { SNOW = 0, RAIN = 1 };
    const FallingKind &kind = self.kinds[which];
    const Point &box = kind.box;
    const Exact away = (Exact)box.x * 1.25f;
    const Point middle = {kept(looker.ahead.x * away + looker.at.x), kept((Exact)kept(looker.ahead.y * away) + looker.at.y), kept((Exact)kept(looker.ahead.z * away) + looker.at.z)};
    const float half = halfway(box.x);
    const Exact half_y = (Exact)box.y * 0.5f, half_z = (Exact)box.z * 0.5f;
    const Point least = {kept((Exact)middle.x - half), kept(middle.y - half_y), kept(middle.z - half_z)}, most = {kept((Exact)half + middle.x), kept(half_y + middle.y), kept(half_z + middle.z)};
    const Point from = {box_at(middle.x, box.x), box_at(middle.y, box.y), box_at(middle.z, box.z)};
    const float half_squared = kept((Exact)half * half);
    uint32_t square[4] = {0x3f000000, 0, 0x3f400000, 0x3e800000};   // .5, 0, .75, .25 of the picture
    if (which != RAIN) {
        enum : uint32_t { WEATHER = 0x133a380, SQUARE_AT = 0xb0 };
        uint32_t its[4];
        for (int i = 0; i < 4; i++) its[i] = at<const uint32_t *>(WEATHER)[SQUARE_AT / 4 + i];
        tell(0xbe7450, square, its);
    }
    void *const corners = card_vertices(kind.count * 4, SquareCorner::KIND);
    SquareCorner *const memory = card_opened<SquareCorner>(corners, kind.count * 4);
    if (SquareCorner *to = memory) {
        const Exact by_half = 1.0f / (Exact)half_squared;
        for (const Falling *its = kind.all; its < kind.all + kind.count; its++, to += 4) {
            const float x = kept(back_in(kept((Exact)from.x + its->at.x), least.x, most.x)), y = kept(back_in(kept((Exact)from.y + its->at.y), least.y, most.y));
            const Exact z = back_in((Exact)from.z + its->at.z, least.z, most.z);
            // fainter the farther from the middle
            Exact far_off = squared<201>((Exact)x - middle.x, (Exact)y - middle.y, z - middle.z) * by_half;
            if (far_off > 1.0f) far_off = 1.0f;
            const Exact shows = 1.0f - far_off * far_off;
            if (which == SNOW) colour = coloured(light, 0xff, shows * 0.200000003f);
            else if (which == RAIN) colour = coloured(light, 0xff, shows * 0.125f);
            const Exact along = cosine(its->turn) * its->size, over = sine(its->turn) * its->size;
            const float back = kept(-over);
            const Point &side = looker.side, &above = looker.up;
            const Point across = {kept(side.x * along + above.x * over), kept((Exact)kept(side.y * along) + kept(above.y * over)), kept((Exact)kept(side.z * along) + kept(above.z * over))};
            const Point up = {kept((Exact)side.x * back + kept(above.x * along)), kept((Exact)side.y * back + kept(above.y * along)), kept(kept((Exact)side.z * back) + above.z * along)};
            const Exact left_x = (Exact)x - across.x, right_x = (Exact)across.x + x;
            const float left_y = kept((Exact)y - across.y), left_z = kept(z - across.z), right_y = kept((Exact)across.y + y), right_z = kept(across.z + z);
            to[0] = {kept(left_x + up.x), kept((Exact)left_y + up.y), kept((Exact)left_z + up.z), colour, square[0], square[1]};
            to[1] = {kept(right_x + up.x), kept((Exact)right_y + up.y), kept((Exact)right_z + up.z), colour, square[2], square[1]};
            to[2] = {kept(left_x - up.x), kept((Exact)left_y - up.y), kept((Exact)left_z - up.z), colour, square[0], square[3]};
            to[3] = {kept((Exact)kept(right_x) - up.x), kept((Exact)right_y - up.y), kept((Exact)right_z - up.z), colour, square[2], square[3]};
        }
        card_closed(corners);
    }
    void *const numbers = card_numbers(kind.count * 6);
    numbers_put(numbers, kind.count, [&] {
        if (!memory) return;
        const uint32_t scene = of<uint32_t>(0x941010, called<void *>(0x436770));
        void *const device = at<void *>(SCREEN);
        uint32_t how[0x120 / 4];
        uint8_t none;
        const auto n = &none;
        ask(device, 0xb0, self.drawn_with, tell(0x431070, how, &scene, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n));
        squares_drawn(corners, numbers);
    });
    card_dropped(corners), card_dropped(numbers);
}
void __fastcall sky_drawn(const Sky *self, uint32_t, int32_t first, int32_t last) {
    g_repeats_zzzzzzzzz++;
    enum : uint32_t { LOOKS_FROM = 0x14002c0, WEATHER = 0x133a380, LIGHT = 0x1e8 };
    const float(*const turned)[4] = ask<const float(*)[4]>(at<void *>(SCREEN), 0xb4, 1u);
    const auto row = [turned](int i) { return Point{turned[0][i], turned[1][i], turned[2][i]}; };
    const Looker looker = {row(0), row(1), row(2), *(const Point *)LOOKS_FROM};
    const Light light = *(const Light *)(at<const uint8_t *>(WEATHER) + LIGHT);
    if (first <= 0 && last >= 0 && self->splash_count > 0) splashes_drawn(*self, looker, light);
    uint32_t colour = 0;
    for (int32_t which = first; which <= last; which++)
        if (self->kinds[which].count > 0) kind_drawn(*self, which, looker, light, colour);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8c1990[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZ::LandLit", 0x8c1990, first_0x8c1990, (&land_lit), &g_repeats_zzzzzzzzz);
static const uint8_t first_0x986d40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x02, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZ::SkyDrawn", 0x986d40, first_0x986d40, (&sky_drawn), &g_repeats_zzzzzzzzz);
