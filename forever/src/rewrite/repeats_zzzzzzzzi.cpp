// A cloth made of points held together, a way round what is ahead, the numbers of a view on the screen
// (tested by tools/equiv/tests/repeats_zzzzzzzzi.inc).
#include "whereabouts.h"
#include "card_buffers.h"

namespace {

volatile long g_repeats_zzzzzzzzi;

// ---- 0x4153c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Place2 { float x, y; };
constexpr float FAR_OFF = 3.40282347e+38f;
struct ClothPoint {
    struct { Place is; float w; } ways[4];   // (the first: where it is)
    float gives;                              // (none: it is held)
    Place2 on_picture;
    uint32_t unknown4c;
};
struct ClothFace {
    const ClothPoint *points[3];
    uint32_t unknown0c[4];
    float w;
};
struct Spring {
    const ClothPoint *from, *to;
    float length;
};
struct Cloth {
    uint32_t unknown00[5];
    ClothPoint *points;
    int32_t across, down, many;
    float step;
    uint32_t since;
    uint8_t unknown2c[0x54];
    Spring *springs;
    int32_t many_springs, many_straight, many_slanting, many_wide;
    ClothFace *faces;
    int32_t many_faces;
    uint8_t unknown9c[0x60];
    void *vertices, *shape;
    int32_t many_vertices;
    uint8_t unknown108[0x70];
    bool is_still, flags[4];
    uint8_t unknown17d[3];
    uint32_t sides;
};
static_assert(sizeof(ClothPoint) == 0x50 && sizeof(ClothFace) == 0x20 && sizeof(Spring) == 0xc);
static_assert(offsetof(Cloth, points) == 0x14 && offsetof(Cloth, springs) == 0x80 && offsetof(Cloth, faces) == 0x94 && offsetof(Cloth, vertices) == 0xfc && offsetof(Cloth, is_still) == 0x178 && offsetof(Cloth, sides) == 0x180);
template <class T> T *room_for_all(int32_t many) { return ((T *(__cdecl *)(uint32_t))0xbcdfd0)(many * sizeof(T)); }
template <uint32_t ORDER> Spring spring_between(const ClothPoint &from, const ClothPoint &to) {
    const Place &a = from.ways[0].is, &b = to.ways[0].is;
    return {&from, &to, kept(root(squared<ORDER>((Exact)a.x - b.x, (Exact)a.y - b.y, (Exact)a.z - b.z)))};
}
void __fastcall cloth_made(Cloth *self) {   // hung up by two corners and the middle between them
    g_repeats_zzzzzzzzi++;
    enum : uint32_t { HAS_PLACES = 0x1205, IN_ORDER = 0x40000000 };
    enum : int32_t { LEAST = 3 };
    const int32_t across = self->across < LEAST ? LEAST : self->across, down = self->down < LEAST ? LEAST : self->down;
    self->across = across, self->down = down, self->many = across * down;
    self->is_still = false, self->sides = 1;
    for (bool &flag : self->flags) flag = true;
    ClothPoint *const points = self->points = room_for_all<ClothPoint>(self->many);
    for (int32_t i = 0; i < self->many; i++) {
        for (auto &way : points[i].ways) way.w = FAR_OFF;
        points[i].gives = 1;
    }
    self->since = 0, self->step = 0.100000001f;
    points[0].gives = points[across - 1].gives = points[across / 2].gives = 0;
    self->many_faces = (down * 2 - 2) * (across - 1);
    ClothFace *const faces = room_for_all<ClothFace>(self->many_faces);
    for (int32_t i = 0; i < self->many_faces; i++) faces[i].w = FAR_OFF;
    self->faces = faces;
    tell(0x414d20, self);

    self->many_slanting = (down * 2 - 2) * (across - 1);
    self->many_straight = down * (across - 1) + across * (down - 1);
    self->many_wide = 0;   // (to every other point: the game could make these too, but has none)
    self->many_springs = self->many_straight + self->many_slanting;
    Spring *spring = self->springs = room_for_all<Spring>(self->many_springs);
    for (int32_t z = 0; z < down; z++)
        for (int32_t x = 0; x < across; x++) {
            const ClothPoint *const point = points + z * across + x;
            if (x < across - 1) *spring++ = spring_between<21>(*point, point[1]);
            if (z < down - 1) *spring++ = spring_between<210>(*point, point[across]);
        }
    for (int32_t z = 0; z < down - 1; z++)
        for (int32_t x = 0; x < across; x++) {
            const ClothPoint *const point = points + z * across + x;
            if (x > 0) *spring++ = spring_between<210>(*point, point[across - 1]);
            if (x < across - 1) *spring++ = spring_between<210>(*point, point[across + 1]);
        }

    const float each_across = kept((Exact)1.0f / (across - 1)), each_down = kept((Exact)1.0f / (down - 1));
    for (int32_t z = 0; z < down; z++)
        for (int32_t x = 0; x < across; x++) points[z * across + x].on_picture = {kept((Exact)x * each_across), kept((Exact)(down - 1 - z) * each_down)};
    ClothFace *face = faces;
    for (int32_t z = 0; z < down - 1; z++)
        for (int32_t x = 0; x < across - 1; x++) {
            const ClothPoint *const point = points + z * across + x, *const below = point + across;
            const ClothPoint *const halves[2][3] = {{point, point + 1, below}, {point + 1, below + 1, below}};
            for (const auto &half : halves) memcpy((face++)->points, half, sizeof half);
        }
    self->many_vertices = self->many_faces * 3;
    self->vertices = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(self->many_vertices, HAS_PLACES, 3);
    self->shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, self->vertices, nullptr, IN_ORDER, 0, 0, 0, 0, 0, 0);
}

// ---- 0xb62ce0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Walker {
    uint8_t unknown00[0x74];
    float pace;
    uint8_t unknown78[0x64];
    float turns_by;
};
static_assert(offsetof(Walker, pace) == 0x74 && offsetof(Walker, turns_by) == 0xdc);
Place turned_by(const Place &ahead, float angle) {
    enum : uint32_t { UP = 0x10f2ea0 };
    constexpr float NEXT_TO_NOTHING = 9.99999968e-21f;
    Place way = ahead;
    if (!(__builtin_fabsl(angle) < NEXT_TO_NOTHING)) tell(0xbfb0b0, &way, (uint32_t)UP, angle);
    return way;
}
Place as_long_as_one(Place way) {
    const Exact length = root(squared<210>(way.x, way.y, way.z));
    if (length == 0) way.z = 1;
    else {
        const Exact back = 1.0f / length;
        way = {kept(way.x * back), kept(way.y * back), kept(way.z * back)};
    }
    return way;
}
uint8_t __thiscall way_round_found(Walker *self, const Place *ahead, Place *way_round, const Place *here, const void *size, uint32_t, float reach, uint32_t height) {   // turned further and further until nothing is in the way
    g_repeats_zzzzzzzzi++;
    enum : uint32_t { BUILT = 0x12f468c };
    constexpr float WHOLE_TURN = 6.28318548f, LEAST_TURN = 0.34906587f, LEAST_PACE = 9.99999994e-09f;
    if (!at(BUILT)) called<void *>(0x494470);
    uint8_t *const grid = grid_known();
    const auto square_looked_up = [grid](const Place &place) {   // (not used)
        uint8_t column, row;
        tell(0x8bcc90, grid, place.x, place.z, &column, &row);
    };
    square_looked_up(*here);
    const float pace = self->pace > LEAST_PACE ? self->pace : 1.20000005f;
    const float step = self->turns_by > LEAST_TURN ? kept((Exact)self->turns_by + 9.99999975e-06f) : LEAST_TURN;
    const auto is_free = [&](const Place &way, const Place &there) {
        square_looked_up(there);
        return !tell<uint8_t>(0xb621b0, self, here, &there, size, &way, height);
    };
    const auto is_free_for = [&](float angle, float times) {
        const Place way = as_long_as_one(turned_by(*ahead, angle));
        const float x = kept((Exact)way.x * pace * times), z = kept((Exact)kept((Exact)way.z * pace) * times);
        return is_free(way, {kept((Exact)x + here->x), kept((Exact)way.y * pace * times + here->y), kept((Exact)z + here->z)});
    };
    const auto is_free_near = [&](float angle) {
        const Place way = as_long_as_one(turned_by(*ahead, angle));
        const float y = kept((Exact)way.y * pace), z = kept((Exact)way.z * pace);
        return is_free(way, {kept((Exact)way.x * pace + here->x), kept((Exact)y + here->y), kept((Exact)z + here->z)});
    };
    bool is_found = false;
    float angle = step;
    for (Exact next = step; next <= WHOLE_TURN && !is_found;) {
        is_found = is_free_for(angle, reach) && is_free_for(angle, 2) && is_free_near(angle);
        if (!is_found) next = (Exact)angle + step, angle = kept(next);
    }
    *way_round = is_found ? turned_by(*ahead, angle) : Place{-ahead->x, -ahead->y, -ahead->z};
    const float before = kept(of<Exact>(0xb2e960, (void *)ahead)), after = kept(of<Exact>(0xb2e960, way_round));
    ((Exact(__stdcall *)(float, float))0xb2e940)(after, before);   // (not used)
    return is_found;
}

// ---- 0x8aefd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Seen {   // summed up over what a view shows
    float far_off, far_off_squared, steep, steep_squared, high, high_squared;
    int32_t points;
    float people, built, slopes_match, sky, water, skirt_matches, nice, scenery, slopes, ground, skirt, of_all, of_scenery, of_ground, of_points;
    const float *themes;
    int32_t many_themes;
};
static_assert(offsetof(Seen, points) == 0x18 && offsetof(Seen, of_all) == 0x48 && offsetof(Seen, themes) == 0x58);
struct View {
    uint8_t unknown00[0x10];
    float rows[4][4];   // (the last: where from)
    float half_wide, half_high;
    Seen seen;
};
static_assert(offsetof(View, half_wide) == 0x50 && offsetof(View, seen) == 0x58);
Exact share(float sum, float many) { return many > 0 ? (Exact)sum / many : 0; }
Exact spread(float sum, float squares, float many) {   // how far from the middle they usually are
    if (!(many > 0)) return 0;
    const Exact back = (Exact)1.0f / many, middle = back * sum, by = back * squares - middle * middle;
    return by < 0 ? 0 : root(by);
}
const char *letters_after(TextBlock *&text) {   // its letters again as bytes, in the room behind it
    const auto room = [&text](uint32_t length) { tell(0xbcffe0, (void *)&text, length); };
    if (text->length >= text->room || text->wide[text->length]) {
        room(text->length);
        text->wide[text->length] = 0;
    }
    room((text->length + 1) * 3);
    const uint32_t many = text->length;
    const uint16_t *const from = text->wide;
    char *const to = (char *)(from + many + 1);
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = (char)from[i];
    to[i] = 0;
    return to;
}
template <class... T> void line_shown(uint32_t row, uint32_t column, uint32_t form, T... what) { ((void(__cdecl *)(uint32_t, uint32_t, uint32_t, ...))0x496c60)(row, column, form, what...); }
void __fastcall view_numbers_shown(const View *self) {   // its four edges drawn as well
    g_repeats_zzzzzzzzi++;
    constexpr float AHEAD = 10;
    static const struct { int8_t across, up; } CORNERS[] = {{1, 1}, {1, -1}, {-1, -1}, {-1, 1}};
    for (const auto &corner : CORNERS) {
        const float across = kept((Exact)self->half_wide * corner.across * AHEAD), up = kept((Exact)self->half_high * corner.up * AHEAD);
        const auto &rows = self->rows;
        const auto there = [&](uint32_t c) { return kept((((Exact)across * rows[0][c] + (Exact)up * rows[1][c]) + (Exact)rows[2][c] * AHEAD) + rows[3][c]); };
        const Place from = {rows[3][0], rows[3][1], rows[3][2]}, to = {there(0), there(1), there(2)};
        tell(0x481620, called<void *>(0x481560), &from, &to, -1, -1);
    }
    const Seen &seen = self->seen;
    enum : uint32_t { COLUMN = 0x28 };
    const auto line = [](uint32_t row, uint32_t form, auto... numbers) { line_shown(row, COLUMN, form, (double)numbers...); };
    line(2, 0xf7a390, share(seen.far_off, seen.of_points), spread(seen.far_off, seen.far_off_squared, seen.of_points));
    line(3, 0xf7a37c, share(seen.steep, seen.of_ground), spread(seen.steep, seen.steep_squared, seen.of_ground));
    line(4, 0xf7a368, share(seen.high, seen.of_points), spread(seen.high, seen.high_squared, seen.of_points));
    line_shown(5, COLUMN, 0xf7a35c, seen.points);
    line(6, 0xf7a338, share(seen.built, seen.of_all), share(seen.nice, seen.of_scenery), share(seen.scenery, seen.of_scenery));
    line(7, 0xf7a32c, share(seen.people, seen.of_all));
    line(8, 0xf7a300, share(seen.slopes_match, seen.of_all), share(seen.slopes, seen.of_ground), share(seen.ground, seen.of_ground));
    line(9, 0xf7a2f4, share(seen.sky, seen.of_all));
    line(10, 0xf7a2d8, share(seen.skirt_matches, seen.of_all), share(seen.skirt, seen.of_ground));
    line(11, 0xf7a2cc, share(seen.water, seen.of_all));
    for (int32_t i = 0; i < seen.many_themes; i++) {
        Text name;
        TextBlock *&its = *tell<TextBlock **>(0x6722d0, called<void *>(0x8839b0), &name, i);
        const float much = seen.of_scenery > 0 ? kept((Exact)seen.themes[i] / seen.of_scenery) : 0;
        const char *const letters = letters_after(its);
        line_shown(12 + i, COLUMN, 0xf7a2c4, letters, (double)much);
    }
    static const uint32_t DROPS[] = {0xf7a2b4, 0xf7a2a4, 0xf7a294, 0xf7a284};
    for (uint32_t i = 0; i < 4; i++) line_shown(1 + i, 0, DROPS[i], (double)tell<Exact>(0x8ae830, (void *)&seen, i));
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4153c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZZI::ClothMade", 0x4153c0, first_0x4153c0, (&cloth_made), &g_repeats_zzzzzzzzi);
static const uint8_t first_0xb62ce0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZZI::WayRoundFound", 0xb62ce0, first_0xb62ce0, (&way_round_found), &g_repeats_zzzzzzzzi);
static const uint8_t first_0x8aefd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb8, 0x51, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZI::ViewNumbersShown", 0x8aefd0, first_0x8aefd0, (&view_numbers_shown), &g_repeats_zzzzzzzzi);
