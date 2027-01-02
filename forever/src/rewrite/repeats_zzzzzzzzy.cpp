// A puddle's squares made anew, finer or coarser than they were, and the park's water gathered from near to far and shown
// (tested by tools/equiv/tests/repeats_zzzzzzzzy.inc).
#include "drawn_alike.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzy;

// ---- 0x90a290 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Pools : uint32_t { NUMBERS = 0x133a0ac, STEPS = 0x133a0b4, NUMBERS_TAKEN = 0x909c10, NUMBERS_GIVEN = 0x909dc0, STEPS_TAKEN = 0x909f10, STEPS_GIVEN = 0x90a0d0 };
// How deep the water is on each square, how fast it goes over the sides between them (across and along), and two numbers for each corner.
struct Puddle {
    int32_t many, corners;   // squares along a side, and one more
    Rect place;
    uint32_t which;
    float level;
    uint32_t steps_done;
    float square, area, by_area, speed_by, slant_speed_by, push_by, slant_push_by;
    float *depths, *across, *along, *one, *other;
    uint32_t unknown54;
    void *steps;

    int32_t squares_many() const { return many * many; }
    int32_t sides_many() const { return many * many + many; }
    int32_t corners_many() const { return corners * corners; }
    int32_t steps_many() const { return many > 1 ? many * 4 - 3 : 1; }

    void given_back() {
        const auto give = [](int32_t count, float *numbers) { tell(NUMBERS_GIVEN, (void *)NUMBERS, count, numbers); };
        give(squares_many(), depths), give(sides_many(), across), give(sides_many(), along), give(corners_many(), one), give(corners_many(), other);
        tell(STEPS_GIVEN, (void *)STEPS, steps_many(), steps);
    }
    void taken() {
        const auto take = [](int32_t count) { return tell<float *>(NUMBERS_TAKEN, (void *)NUMBERS, count); };
        depths = take(squares_many()), across = take(sides_many()), along = take(sides_many()), one = take(corners_many()), other = take(corners_many());
        steps = tell<void *>(STEPS_TAKEN, (void *)STEPS, steps_many());
    }
    void measured(float time) {
        const float HEAVY = 9.80000019f, WIDE_BY = 6.42857122f, TIME_BY = 0.622222245f;
        const Exact its = ((Exact)place.right - place.left) / many;
        square = kept(its), area = kept(its * its), by_area = kept(1.0f / (its * its));
        const Exact side = square, slant = root(side * side + side * side), by_side = 1.0f / side, by_slant = 1.0f / slant;
        const float passes = kept((Exact)time * TIME_BY), by_side_kept = kept(by_side);
        const Exact wide = side * WIDE_BY;
        const float flow = kept(wide * wide * passes);
        push_by = kept(by_side * flow), slant_push_by = kept((Exact)flow * by_slant);
        speed_by = kept((Exact)by_side_kept * HEAVY * passes), slant_speed_by = kept(by_slant * HEAVY * passes);
    }
    void emptied() {
        for (int32_t i = 0; i < sides_many(); i++) across[i] = along[i] = 0;
        for (int32_t i = 0; i < corners_many(); i++) one[i] = other[i] = 0;
    }
    void coarser(const Puddle &from);
    void finer(const Puddle &from);
};
static_assert(__builtin_offsetof(Puddle, square) == 0x24 && __builtin_offsetof(Puddle, depths) == 0x40 && __builtin_offsetof(Puddle, steps) == 0x58);
void Puddle::coarser(const Puddle &from) {   // each square is so many of those before, each way
    const int32_t by = from.many / many;
    float *to = depths;
    for (int32_t z = 0; z < many; z++)
        for (int32_t x = 0; x < many; x++, to++) {
            *to = 0;
            for (int32_t row = 0; row < by; row++) {
                const float *const its = from.depths + (z * by + row) * from.many + x * by;
                int32_t i = 0;
                for (; i + 4 <= by; i += 4) *to = kept((((Exact)*to + its[i]) + its[i + 1]) + its[i + 2] + its[i + 3]);   // (rounded after each four)
                for (; i < by; i++) *to = kept((Exact)*to + its[i]);
            }
        }
    enum : uint32_t { ROW_SUM = 0x9060f0, COLUMN_SUM = 0x9061c0 };
    to = across;
    for (int32_t z = 0; z < corners; z++)
        for (int32_t x = 0; x < many; x++) *to++ = kept(tell<Exact>(ROW_SUM, (void *)&from, x * by, z * by, by));
    to = along;
    for (int32_t z = 0; z < many; z++)
        for (int32_t x = 0; x < corners; x++) *to++ = kept(tell<Exact>(COLUMN_SUM, (void *)&from, x * by, z * by, by));
    uint32_t *ones = (uint32_t *)one, *others = (uint32_t *)other;
    for (int32_t z = 0; z < corners; z++)
        for (int32_t x = 0; x < corners; x++) {
            const int32_t at = (from.corners * z + x) * by;
            *ones++ = ((const uint32_t *)from.one)[at], *others++ = ((const uint32_t *)from.other)[at];
        }
}
void Puddle::finer(const Puddle &from) {
    // each square's water into four, a quarter of it: mostly its own, some of the two it touches, a little of the one at its corner
    const int32_t was = from.many, by = many / was;
    const float OWN = 0.140625f, BESIDE = 0.046875f, CORNER = 0.015625f;
    float *to = depths;
    for (int32_t z = 0; z < was; z++, to += many) {
        const int32_t rows[2] = {z > 0 ? z - 1 : 0, z < was - 1 ? z + 1 : was - 1};
        for (int32_t x = 0; x < was; x++, to += 2) {
            const int32_t columns[2] = {x > 0 ? x - 1 : 0, x < was - 1 ? x + 1 : was - 1};
            const auto depth = [&](int32_t column, int32_t row) { return from.depths[was * row + column]; };
            const float own = kept((Exact)depth(x, z) * OWN), left = kept((Exact)depth(columns[0], z) * BESIDE), right = kept((Exact)depth(columns[1], z) * BESIDE);
            const Exact front = (Exact)depth(x, rows[0]) * BESIDE, back = (Exact)depth(x, rows[1]) * BESIDE;
            const float corner[4] = {depth(columns[0], rows[0]), depth(columns[1], rows[0]), depth(columns[0], rows[1]), depth(columns[1], rows[1])};
            to[0] = kept((Exact)corner[0] * CORNER + front + own + left), to[1] = kept((Exact)corner[1] * CORNER + right + front + own);
            to[many] = kept((Exact)corner[2] * CORNER + back + own + left), to[many + 1] = kept((Exact)corner[3] * CORNER + back + right + own);
        }
    }
    emptied();

    // what goes over a side goes over each of its parts
    const Exact share = 1.0f / (Exact)(by * by);
    const float slower = kept((Exact)from.slant_speed_by / slant_speed_by * share);
    for (int32_t z = 0, i = 0; z < from.corners; z++)
        for (int32_t x = 0; x < from.corners; x++, i++) {
            const int32_t at = z * by * corners + x * by;
            one[at] = kept((Exact)slower * from.one[i]), other[at] = kept((Exact)slower * from.other[i]);
        }
    const float slowed = kept((Exact)from.speed_by / speed_by * share);
    for (int32_t z = 0, i = 0; z < from.corners; z++)
        for (int32_t x = 0; x < was; x++, i++)
            for (int32_t k = 0; k < by; k++) across[z * by * many + x * by + k] = kept((Exact)slowed * from.across[i]);
    for (int32_t z = 0, i = 0; z < was; z++)
        for (int32_t x = 0; x < from.corners; x++, i++)
            for (int32_t k = 0; k < by; k++) along[(corners * z + x) * by + k * corners] = kept((Exact)slowed * from.along[i]);

    // and over the new sides between them what goes over the two beside
    for (int32_t z = 1; z < many; z += 2)
        for (int32_t x = 0; x < many; x++) across[z * many + x] = kept(((Exact)across[(z + 1) * many + x] + across[(z - 1) * many + x]) * 0.5f);
    for (int32_t z = 0; z < many; z++)
        for (int32_t x = 1; x < many; x += 2) {
            float *const side = along + corners * z + x;
            *side = kept(((Exact)side[-1] + side[1]) * 0.5f);
        }
}
void __thiscall puddle_sized(Puddle *self, int32_t many, Rect place, uint32_t which, float level, float time, const Puddle *from) {
    g_repeats_zzzzzzzzy++;
    if (self->many > 0) self->given_back();
    self->many = many, self->corners = many + 1;
    tell(0xbe7450, &self->place, &place);
    self->which = which, self->level = level, self->steps_done = 0;
    self->measured(time);
    self->taken();
    if (!from) {
        for (int32_t i = 0; i < self->squares_many(); i++) self->depths[i] = kept((Exact)level * self->area);
        self->emptied();
    } else if (many < from->many) self->coarser(*from);
    else self->finer(*from);
}

// ---- 0x904170 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Surface {
    int32_t corners;   // along a side
    uint32_t unknown04[0x14];
    uint8_t is_seen;
};
struct Tile {
    struct Seam { uint32_t unknown00[3]; const Tile *one, *other; };   // between two
    struct Knot { uint32_t unknown00[2]; const Tile *all[4]; int32_t triangles; };   // where four meet
    int32_t x, z;
    uint32_t unknown08;
    Surface *surface;
    const Seam *seams[4];   // by its sides
    const Knot *knots[4];
};
static_assert(__builtin_offsetof(Surface, is_seen) == 0x54 && __builtin_offsetof(Tile, knots) == 0x20 && __builtin_offsetof(Tile::Knot, triangles) == 0x18);
struct Pool {
    struct Sprites { uint32_t unknown00[4]; uint32_t many; uint32_t of; uint32_t unknown18[4]; };
    uint32_t unknown00;
    float level;
    uint32_t unknown08[2];
    Tile *const *by_rows, *const *by_columns;   // in order, the one way and the other
    int32_t tiles_many;
    uint32_t unknown1c;
    const Sprites *sprites;
    int32_t sprites_many;
    uint32_t unknown28[3];
    int32_t seams_many;
    uint32_t unknown38[2];
    int32_t knots_many;
};
static_assert(__builtin_offsetof(Pool, seams_many) == 0x34 && __builtin_offsetof(Pool, knots_many) == 0x40 && sizeof(Pool::Sprites) == 0x28);
struct Shown { uint32_t kind; const void *what; };   // for one call of the card
enum ShownAs : uint32_t { A_SURFACE, A_SEAM, A_KNOT };
struct Outlined {   // where water is being made: an outline, and how far it was drawn with the pointer
    uint32_t unknown00;
    float level;
};
struct Corner { uint32_t x, z, unknown; };
struct Waters {
    Pool *const *pools;
    int32_t pools_many;
    uint32_t unknown08[2];
    uint8_t is_outline_shown, unknown11[3];
    const Outlined *outlined;
    uint8_t has_outline, is_bare, unknown1a[2];
    int32_t how, how_now;
    uint32_t unknown24[6];
    const Pool *pool_now;
    int32_t cards_set, pools_shown;
    Shown *shown;
    int32_t room;
    const Corner *corners;
    uint32_t unknown54;
    int32_t corners_many;
    uint32_t unknown5c[8];
    uint8_t is_moving, unknown7d[7];
    int32_t moved_how;
    uint32_t least_x, most_x, z;   // at 0x88
    uint32_t unknown94[4];
    int32_t splash;

    void outline_shown() const;
    bool splash_moved();
    void gathered(const Pool &pool, const uint8_t *grid, const struct Seen &seen);
};
static_assert(__builtin_offsetof(Waters, how) == 0x1c && __builtin_offsetof(Waters, pool_now) == 0x3c && __builtin_offsetof(Waters, is_moving) == 0x7c && __builtin_offsetof(Waters, moved_how) == 0x84 && __builtin_offsetof(Waters, splash) == 0xa4);
enum : uint32_t { SPLASHES = 0x133a380, ALL_CORNERS = 0x10000, ROOM_LEAST = 0x40 };
void Waters::outline_shown() const {
    if (!has_outline || !outlined) return;
    const float level = kept((Exact)outlined->level + 0.2f);
    for (int32_t i = 1; i < corners_many; i++) {
        const auto at = [&](int32_t which) { return Bits{corners[which].x, *(const uint32_t *)&level, corners[which].z}; };
        const Bits from = at(i - 1), to = at(i);
        tell(0x481620, called<void *>(0x481560), &from, &to, ~0u, ~0u);
    }
}
bool Waters::splash_moved() {   // along the side that is moved, or in the middle
    enum : int32_t { LEFT_MOVES = 4, RIGHT_MOVES = 5, FRONT_MOVES = 6, BACK_MOVES = 7, TURNED = 8 };
    enum : uint32_t { ALONG_A_LINE = 0x94de10, AT_A_PLACE = 0x94de60, SPLASH_MADE = 0x8fd690 };
    if (!outlined || !is_outline_shown) return false;
    const float level = kept((Exact)outlined->level + 0.5f);
    if (corners_many <= 1 || !is_moving || moved_how < LEFT_MOVES || moved_how > TURNED) return false;
    of(SPLASH_MADE, this);
    const uint32_t high = *(const uint32_t *)&level;
    const Bits from = {most_x, high, z};
    if (moved_how == TURNED) {
        const Bits up = {0, ONE, 0};
        tell(AT_A_PLACE, at<void *>(SPLASHES), splash, &from, &up, least_x);
    } else {
        const Bits to = moved_how <= RIGHT_MOVES ? Bits{least_x, high, z} : Bits{most_x, high, least_x};
        tell(ALONG_A_LINE, at<void *>(SPLASHES), splash, &from, &to);
    }
    return true;
}
struct Seen {   // from where the camera looks: which way the tiles are gone through, nearest first
    bool is_by_rows;
    int32_t step, step_in_line, seams[2], knot;
};
Seen seen_from() {
    enum : uint32_t { AHEAD_X = 0x14002a0, AHEAD_Z = 0x14002a8 };
    const float x = at<float>(AHEAD_X), z = at<float>(AHEAD_Z);
    const bool is_left = x < 0, is_front = z < 0;
    const int32_t step_x = is_left ? 1 : -1, step_z = is_front ? 1 : -1, side_x = is_left ? 0 : 1, side_z = is_front ? 3 : 2;
    Seen its;
    its.is_by_rows = __builtin_fabsl(x) < __builtin_fabsl(z);
    its.step = its.is_by_rows ? step_z : step_x, its.step_in_line = its.is_by_rows ? step_x : step_z;
    its.seams[0] = its.is_by_rows ? side_z : side_x, its.seams[1] = its.is_by_rows ? side_x : side_z;
    its.knot = (is_front ? 2 : 0) + (is_left ? 0 : 1);
    return its;
}
// A call's worth of what is shown: shown when no more fits
struct Gathered {
    enum : uint32_t { SHOW = 0x902b80 };
    Waters &waters;
    int32_t many = 0, points = 0, numbers = 0;
    void show() { tell(SHOW, &waters, many, points, numbers); }
    void add(ShownAs kind, const void *what, int32_t its_points, int32_t its_numbers) {
        if (points + its_points > (int32_t)ALL_CORNERS) {
            if (many > 0) show();
            many = points = numbers = 0;
        }
        waters.shown[many++] = {kind, what};
        points += its_points, numbers += its_numbers;
    }
};
// the tiles of a line from one end of the grid to the other, as far as the camera sees them
void in_sight(const uint8_t *grid, bool is_row, int32_t line, float low, float high, int32_t (&its)[2]) {
    const auto number = [grid](uint32_t which) { return *(const float *)(grid + which); };
    const float left = number(LEFT), front = number(FRONT), wide = number(WIDE), deep = number(DEEP);
    float first = 0, last = (float)(is_row ? grid[ACROSS] : grid[ALONG]);
    const Exact x = is_row ? (Exact)left : (Exact)line * wide + left, z = is_row ? (Exact)line * deep + front : (Exact)front;
    const Place from = {kept(x), low, kept(z)}, to = {kept(x + wide), high, kept(z + deep)}, step = {is_row ? wide : 0, 0, is_row ? 0 : deep};
    enum : uint32_t { CAMERA = 0x1400160, SEES_BETWEEN = 0x20 };
    ask((void *)CAMERA, SEES_BETWEEN, &from, &to, &step, &first, &last);
    Exact above = last;
    __asm__("frndint" : "+t"(above));
    if (!(last <= above)) above = above + 1.0f;
    its[0] = whole(kept(below(first))), its[1] = whole(kept(above));
}
void Waters::gathered(const Pool &pool, const uint8_t *grid, const Seen &seen) {
    enum : uint32_t { ITS_MIDDLE = 0x9095b0, ITS_SKIRT = 0x908c00 };
    const float lowest = kept((Exact)pool.level - 4.0f), highest = kept((Exact)pool.level + 2.0f);
    const int32_t needed = pool.knots_many + pool.seams_many + pool.tiles_many;
    if (needed >= room) {
        int32_t larger = room > 0 ? room * 2 : (int32_t)ROOM_LEAST;
        while (larger < needed) larger *= 2;
        if (shown) freed(shown), shown = nullptr;
        if (larger) shown = (Shown *)room_for_many((uint32_t)larger * sizeof(Shown));
        room = larger;
    }
    Tile *const *const tiles = seen.is_by_rows ? pool.by_rows : pool.by_columns;
    const auto line_of = [&](int32_t which) { return seen.is_by_rows ? tiles[which]->z : tiles[which]->x; };
    Gathered together = {*this};
    int32_t start = seen.step > 0 ? 0 : pool.tiles_many - 1;
    do {
        const int32_t line = line_of(start);
        int32_t last = start;
        for (int32_t k = start + seen.step; k >= 0 && k < pool.tiles_many && line_of(k) == line; k += seen.step) last = k;
        int32_t sight[2];
        in_sight(grid, seen.is_by_rows, line, lowest, highest, sight);
        const int32_t least = start < last ? start : last, most = start < last ? last : start;
        const int32_t from = seen.step_in_line > 0 ? least : most, end = seen.step_in_line > 0 ? most + 1 : least - 1;
        for (int32_t k = from; k != end; k += seen.step_in_line) {
            const Tile &tile = *tiles[k];
            const int32_t place = seen.is_by_rows ? tile.x : tile.z;
            Surface &surface = *tile.surface;
            surface.is_seen = place >= sight[0] && place <= sight[1];
            if (!surface.is_seen) continue;
            of(how >= 1 ? ITS_MIDDLE : ITS_SKIRT, &surface);
            // what joins it to those that were shown already, then itself
            const Tile::Knot *const knot = tile.knots[seen.knot];
            if (knot && knot->triangles > 0 && knot->all[0]->surface->is_seen && knot->all[1]->surface->is_seen && knot->all[2]->surface->is_seen && knot->all[3]->surface->is_seen)
                together.add(A_KNOT, knot, 4, 6);
            for (const int32_t side : seen.seams) {
                const Tile::Seam *const seam = tile.seams[side];
                if (!seam || !seam->one->surface->is_seen || !seam->other->surface->is_seen) continue;
                const int32_t points = seam->other->surface->corners + seam->one->surface->corners;
                together.add(A_SEAM, seam, points, points * 3 - 6);
            }
            const int32_t corners = surface.corners;
            together.add(A_SURFACE, &surface, corners * corners, (corners - 1) * (corners * 6 - 6));
        }
        start = last + seen.step;
    } while (start >= 0 && start < pool.tiles_many);
    if (together.many > 0 && together.points > 0 && together.numbers > 0) together.show();
}
void __fastcall water_seen(Waters *self) {
    g_repeats_zzzzzzzzy++;
    enum : uint32_t { CARD = 0x13d3184, MAY_MIRROR = 0x1106dc2, HAS_SHADERS = 3, CAMERA = 0x1400160, CAMERA_IS = 0x1400304, IS_TURNED = 2, CAMERA_TURNED = 0xcd69c0, SETS = 0xa4, PAINTED = 0x9026f0, SPRITES = 0x8fd290 };
    enum : int32_t { PLAIN, SHADED, MIRRORED };
    self->outline_shown();
    if (!self->splash_moved() && self->splash != -1) tell(0x94ef60, at<void *>(SPLASHES), self->splash), self->splash = -1;

    self->how = self->how_now = at<int32_t>(CARD) < (int32_t)HAS_SHADERS ? PLAIN : at<uint8_t>(MAY_MIRROR) ? MIRRORED : SHADED;
    self->cards_set = 0;
    if (self->is_bare) ask(at<void *>(SCREEN), SETS, 5u, 2u);
    if (at<uint8_t>(CAMERA_IS) & IS_TURNED) of(CAMERA_TURNED, (void *)CAMERA);
    const uint8_t *const grid = grid_known();
    const Seen seen = seen_from();
    self->pools_shown = 0;
    for (int32_t i = 0; i < self->pools_many; i++) {
        const Pool &pool = *self->pools[i];
        if (self->how == MIRRORED) {
            tell(PAINTED, self, 4u);
            for (int32_t k = 0; k < pool.sprites_many; k++) tell(SPRITES, self, pool.sprites[k].many, pool.sprites[k].of, kept((Exact)pool.level - 1.4f));
        }
        if (self->how >= SHADED) self->pool_now = &pool, self->cards_set = 0;
        self->gathered(pool, grid, seen);
        enum : int32_t { MOST_SHOWN = 0x7e };
        if (++self->pools_shown > MOST_SHOWN) self->pools_shown = 0;
    }
    if (self->cards_set == 4) ask(at<void *>(SCREEN), SETS, 0xbu, 0u);
    if (self->is_bare) ask(at<void *>(SCREEN), SETS, 5u, 3u);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x90a290[] = {0x83, 0xec, 0x28, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x85, 0xc0, 0x57, 0x7e};
REWRITE("RepeatsZZZZZZZZY::PuddleSized", 0x90a290, first_0x90a290, (&puddle_sized), &g_repeats_zzzzzzzzy);
static const uint8_t first_0x904170[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x01, 0x00, 0x00, 0x8a, 0x41};
REWRITE("RepeatsZZZZZZZZY::WaterSeen", 0x904170, first_0x904170, (&water_seen), &g_repeats_zzzzzzzzy);
