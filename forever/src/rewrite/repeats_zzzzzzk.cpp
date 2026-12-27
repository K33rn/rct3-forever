// How high it is free over a square, whether a place is seen or built over, who is nearest, what stands in the way of a line, a window's title and rows, a table of texts, something that swings behind its owner, a ring of fog, music that takes over from other music, looks taken at random, which way a camera goes, a window that grows
// (tested by tools/equiv/tests/repeats_zzzzzzk.inc).
#include "ways_there.h"

namespace {

volatile long g_repeats_zzzzzzk;

template <class R, class... A> R by_two(uintptr_t fn, uintptr_t first, uint32_t second, A... a) { return ((R(__fastcall *)(uintptr_t, uint32_t, A...))fn)(first, second, a...); }
struct Kinds { uint32_t these, others; };   // (of things, each a bit)
Exact least_of(float a, float b) { return b > a ? a : b; }   // (b when either is no number)
Exact most_of(float a, float b) { return !(b >= a) ? a : b; }

class Square {   // of the land: a little less than all of it, so that nothing beside it counts
    const uint8_t *grid;
    int32_t x, z;
    float side_x(int32_t at, float in_by) const { return kept(((Exact)at * its(WIDE) + its(LEFT)) + in_by); }
    float side_z(int32_t at, float in_by) const { return kept(((Exact)at * its(DEEP) + its(FRONT)) + in_by); }
    float its(uint32_t at) const { return *(const float *)(grid + at); }

  public:
    Square(const uint8_t *grid, int32_t x, int32_t z) : grid(grid), x(x), z(z) {}
    Place least(float y, float in_by) const { return {side_x(x, in_by), y, side_z(z, in_by)}; }
    Place most(float y, float in_by) const { return {side_x(x + 1, -in_by), y, side_z(z + 1, -in_by)}; }
};
enum : uint32_t { WATER = 0x133a270 };

// ---- 0x492f40 ------------------------------------------------------------------------------------------------------------------------------------------------------
float __stdcall free_height_over(int32_t x, int32_t z) {   // from the ground to the lowest thing over it
    g_repeats_zzzzzzk++;
    enum : uint32_t { TABLE = 0xf2e9bc };
    constexpr float A_LITTLE = 9.99999975e-06f;
    uint8_t *const grid = grid_there();
    if (x < 0 || z < 0 || x >= grid[ACROSS] || z >= grid[ALONG]) return 0;
    float ground, highest;
    tell(0x8bcf80, grid, x, z, &ground, &highest);
    const Square square(grid, x, z);
    const Place least = square.least(ground, A_LITTLE), most = square.most(Overhead::HIGHEST, A_LITTLE);
    const Kinds wanted = {0x101c00c, 0x4000004}, unwanted = {0, 0};
    Overhead over;
    tell(0x488290, &over, (uint32_t)Overhead::ROOM, over.room, &wanted, &unwanted);
    over.table = TABLE, over.x = x, over.z = z, over.lowest = Overhead::HIGHEST, over.is_found = 0;
    over.looked_for(least, most);
    return over.is_found ? kept((Exact)over.lowest - ground) : Overhead::HIGHEST;
}

// ---- 0x494590 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall free_over_water(uint8_t *self, int32_t x, int32_t z) {   // how high, kept for every square; is it as much as one
    g_repeats_zzzzzzk++;
    enum : uint32_t { ROW = 8, ALL = 0x40 };
    constexpr float HALF = 0.5f, LEAST = 1;
    const int32_t which = in<int32_t>(self, ROW) * z + x;
    float level;
    uint8_t is_whole;
    if (!tell(0x93dbf0, one_of(WATER, 0x178, 0x947720), x, z, &level, &is_whole) || !is_whole) {
        in<float *>(self, ALL)[which] = 0;
        return false;
    }
    const Square square(grid_there(), x, z);
    const Kinds wanted = {0xc, 0}, unwanted = {0, 0};
    const Place least = square.least(kept((Exact)level - LEAST), HALF), most = square.most(kept((Exact)level + Overhead::HIGHEST), HALF);
    Overhead over;
    tell(0x491db0, &over, x, z, &wanted, &unwanted);
    over.looked_for(least, most);
    if (!over.is_found) {
        in<float *>(self, ALL)[which] = Overhead::HIGHEST;
        return true;
    }
    const Exact free = (Exact)over.lowest - level;
    in<float *>(self, ALL)[which] = kept(free);
    return free >= LEAST;
}

// ---- 0xb98d70 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall square_is_taken(int32_t x, int32_t z, int32_t most_animals, uint32_t whose) {   // by something, or by as many animals as there may be
    g_repeats_zzzzzzk++;
    enum : uint32_t { HERDS = 0x13ceee8, ANY_TABLE = 0xf9cce8, HERD_TABLE = 0xf9cd24, ROOM = 0x10 };
    constexpr float HALF = 0.5f, AS_HIGH = 10;
    struct Things {
        uint32_t table, unknown04[9], room[ROOM];
        uint8_t is_found;
        uint32_t unknown6c;
        struct { uint32_t table, unknown[0x40], none; int32_t many; uint32_t unknown10c, whose; } animals;
        Things() {}
        Things(const Things &) = delete;
        ~Things() { of(0x4882d0, this); }
    } things;
    static_assert(offsetof(Things, is_found) == 0x68 && offsetof(Things, animals) == 0x70);
    const Kinds wanted = {0x8000000c, 0}, unwanted = {0x80000000, 0};
    tell(0x488290, &things, (uint32_t)ROOM, things.room, &wanted, &unwanted);
    things.table = ANY_TABLE, things.is_found = 0;
    things.animals.table = HERD_TABLE, things.animals.none = 0, things.animals.many = 0, things.animals.whose = whose;
    uint8_t *const grid = grid_there();
    float ground, highest;
    tell(0x8bcf80, grid, x, z, &ground, &highest);
    const Square square(grid, x, z);
    const Place least = square.least(ground, HALF), most = square.most(kept((Exact)highest + AS_HIGH), HALF);
    tell(0xb758e0, at<void *>(HERDS), x, z, &things.animals);
    tell(0x48c5d0, looker(), &least, &most, &things);
    return things.is_found || things.animals.many >= most_animals;
}

// ---- 0x8b4b70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall nearest_with_a_place(const Place *from, void *where, float reach) {   // of those that are free, by any of four ways in, and that way in taken
    g_repeats_zzzzzzk++;
    enum : uint32_t { ALL = 0x1311290, ALL_END = 0x1311294, ALL_BEGIN = 0x13112a0, FIRST = 0x13112a8, LAST = 0x13112ac, BUSY = 0x64, WAITS = 0x6c, PLACE = 0x70, WAYS_IN = 4, HOW = 1 };
    constexpr float HALF = 0.5f;
    const Near around(from, reach);
    if (at(ALL_END) == at(ALL_BEGIN)) return nullptr;
    void *found = nullptr;
    int32_t nearest = Near::FARTHEST;
    uint8_t its_way_in = 0xff;
    for (void *const *its = at<void **>(ALL) + at<int32_t>(FIRST); its < at<void **>(ALL) + at<int32_t>(LAST); its++) {
        if (!*its || in(*its, BUSY) || in<float>(*its, WAITS) != 0) continue;
        for (uint32_t i = 0; i < WAYS_IN; i++) {
            if (!tell<uint8_t>(0x8b4530, *its, i)) continue;
            const void *const its_square = around.square_at(&in(*its, PLACE), where);
            if (!its_square) continue;
            const int32_t distance = around.far_to(its_square, HOW, 0, HALF);
            if (distance < nearest) found = *its, nearest = distance, its_way_in = (uint8_t)i;
            if (!nearest) break;
        }
    }
    if (found) tell(0x8b4530, found, (uint32_t)its_way_in);
    return found;
}

// ---- 0x71cc40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall first_in_the_way(uint8_t *self, const Place *from, const Place *way, float *distance, uint8_t is_any) {   // the paths' squares under a line one after another, each path's two halves
    g_repeats_zzzzzzk++;
    enum : uint32_t { ROW = 0x54, ALL = 0x58, LAST_X = 0x5c, LAST_Z = 0x5d, IS_HIDDEN = 0x8c, CORNERS = 0x24 };
    struct Corner { Place at; uint32_t none; } corners[4];
    uint8_t *const grid = grid_known();
    float off_x, off_z;
    uint8_t x, z;
    if (!tell<uint8_t>(0x8bc700, grid, from, way, &off_x, &off_z, &x, &z)) return nullptr;
    const auto along = [grid](float by, uint32_t size, float off, float &each, int32_t &step) {   // how much of the first square is left
        const Exact part = 1.0f / (Exact)in<float>(grid, size), its = part * by;
        each = kept(its);
        if (!(its < 0)) {
            step = 1;
            return size == WIDE ? ((Exact)in<float>(grid, size) - off) * part : ((Exact)in<float>(grid, size) - off) / in<float>(grid, size);
        }
        step = -1, each = kept(-(Exact)each);
        return part * off;
    };
    float across, deep;
    int32_t step_x, step_z;
    const Exact left_x = along(way->x, WIDE, off_x, across, step_x), left_z = along(way->z, DEEP, off_z, deep, step_z);
    float ahead = kept(left_z * across - (Exact)deep * left_x);
    do {
        if (void *const square = in<void **>(self, ALL)[(uint32_t)self[ROW] * z + x]) {
            void **all = nullptr;
            const int32_t many = tell<int32_t>(0x72f060, square, &all);
            float nearest = 1e20f;
            int32_t found = many;
            for (int32_t i = 0; i < many; i++) {
                if (!is_any && in<uint8_t>(all[i], IS_HIDDEN)) continue;
                for (Corner &corner : corners) corner.none = NO_NUMBER;
                ask(all[i], CORNERS, corners, grid);
                const Place &pivot = corners[2].at;
                const auto side = [&](uint32_t which) {
                    const Place &its = corners[which].at;
                    return Place{kept((Exact)its.x - pivot.x), kept((Exact)its.y - pivot.y), kept((Exact)its.z - pivot.z)};
                };
                const auto is_hit = [&](const Place &one, const Place &other) { return by_two<uint8_t>(0x71c470, (uintptr_t)&pivot, (uint32_t)(uintptr_t)&one, &other, from, way, &nearest) != 0; };
                const Place first = side(0), shared = side(1);
                if (is_hit(shared, first) || is_hit(side(3), shared)) found = i;
            }
            if (found < many) {
                *distance = nearest;
                return all[found];
            }
        }
        if (ahead < 0) z += (uint8_t)step_z, ahead = kept((Exact)ahead + across);
        else x += (uint8_t)step_x, ahead = kept((Exact)ahead - deep);
    } while (x <= self[LAST_X] && z <= self[LAST_Z]);
    return nullptr;
}

// ---- 0x6218d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall title_and_rows_put(uint8_t *self) {   // as large as each would be, one under the other from the top; how high and how wide all are
    g_repeats_zzzzzzk++;
    enum : uint32_t { SIZE = 0x20, TITLE = 0xe8, ROWS = 0xf0, ROWS_MANY = 0xf4, WIDEST = 0xf8, ALL_HIGH = 0xfc, WITHIN = 6 };
    constexpr float APART = 5;
    const auto as_it_would_be = [](void *window) {
        float room[2];
        const float *const size = ask<const float *>(window, SIZE, room);
        const float left = in<float>(window, X0), top = in<float>(window, Y0);
        put(window, left, top, (Exact)left + size[0], (Exact)top + size[1]);
    };
    const auto put_within = [self](void *window, const Rect &where) { tell(0x6b1640, window, (uint32_t)WITHIN, self, &where); };
    as_it_would_be(self);
    as_it_would_be(child(self, TITLE));
    void *title = child(self, TITLE);
    const Exact top = high(self) - high(title);
    put_within(title, {0, kept(top), kept(wide(title)), kept(high(title) + top)});
    title = child(self, TITLE);
    in<float>(self, ALL_HIGH) = kept(high(title) + APART);
    const auto next_under = [](void *window) { return kept(((Exact)in<float>(window, Y0) - APART) - high(window)); };
    float y = next_under(title);
    for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++) {
        void *const row = in<void **>(self, ROWS)[i];
        float room[2];
        const float *const size = ask<const float *>(row, SIZE, room);
        put_within(row, {0, y, size[0], kept((Exact)y + size[1])});
        y = next_under(row);
        in<float>(self, ALL_HIGH) = kept((high(row) + in<float>(self, ALL_HIGH)) + APART);
        const float widest = in<float>(self, WIDEST), right = in<float>(row, X1);
        in<float>(self, WIDEST) = kept(most_of(widest, right));
    }
}

// ---- 0x6a0100 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall text_table_drawn(uint8_t *self) {   // every other row darker, the one that is chosen in a colour of its own, a frame round them
    g_repeats_zzzzzzk++;
    enum : uint32_t { WHERE_X = 0x8c, WHERE_Y = 0x90, LEAST_X = 0x154, LEAST_Y = 0x158, MOST_X = 0x15c, MOST_Y = 0x160, ROWS = 0x170, CHOSEN = 0x174, CHOSEN_COLOUR = 0x178, INK = 0x17c, FONT = 0x188, HOW = 0x19c, TIMES = 0x1a0, APART = 0x1a4, MARGIN = 0x1a8, TOP_MARGIN = 0x1ac, TEXTS_ALL = 0x1c8 };
    enum : uint32_t { STYLE = 0x13037e0, ABOVE = 4, BELOW = 8, ODD_COLOUR = 0x10ef18c, EVEN_COLOUR = 0x10ef194 };
    void *const writer = called<void *>(0x402f70);
    const Exact room_x = (Exact)in<float>(self, MOST_X) - in<float>(self, LEAST_X), room_y = (Exact)in<float>(self, MOST_Y) - in<float>(self, LEAST_Y);
    const float own_wide = kept(wide(self)), own_high = kept(high(self));
    const float tall = room_y > own_high ? kept(room_y) : own_high, across = room_x > own_wide ? kept(room_x) : own_wide;
    const float from[2] = {-in<float>(self, WHERE_X), -in<float>(self, WHERE_Y)};
    const Rect all = {0, -tall, across, 0};
    if (tell<uint8_t>(0x6948f0, writer, &all, from, 0u, 0u, 0u, -1.0f)) {
        of(0x6a4260, self);
        of(0x694c10, writer);
    }
    void *const style = at<void *>(STYLE);
    const float line = kept((Exact)in<float>(style, ABOVE) * in<float>(self, TIMES) + (Exact)in<float>(style, BELOW) * in<float>(self, TIMES));
    const auto filled = [&](const Rect &where, const uint32_t *colour) { tell(0x694e90, writer, &where, colour); };
    const auto row_filled = [&](int32_t row, const uint32_t *colour) {
        const float left = in<float>(self, MARGIN), bottom = kept(-(((Exact)line + in<float>(self, APART)) * row + in<float>(self, TOP_MARGIN)));
        filled({left, kept((Exact)bottom - line), kept((Exact)across - left), bottom}, colour);
    };
    for (int32_t i = 0; i < in<int32_t>(self, ROWS); i++) {
        uint32_t colour = at(i & 1 ? ODD_COLOUR : EVEN_COLOUR);
        if (i == in<int32_t>(self, CHOSEN)) colour = in(self, CHOSEN_COLOUR);
        row_filled(i, &colour);
    }
    if (in<int32_t>(self, CHOSEN) >= 0) row_filled(in<int32_t>(self, CHOSEN), &in(self, CHOSEN_COLOUR));
    const uint32_t *const ink = &in(self, INK);
    filled({0, -tall, across, kept(1.0f - (Exact)tall)}, ink);
    filled({0, -tall, 1, -1}, ink);
    filled({kept((Exact)across - 1.0f), -tall, across, 0}, ink);
    filled({0, -1, across, 0}, ink);
    Rect where = {in<float>(self, MARGIN), 0, kept((Exact)across - in<float>(self, MARGIN)), -in<float>(self, TOP_MARGIN)};
    for (int32_t i = 0; i < in<int32_t>(self, ROWS); i++) {
        where.top = kept((Exact)where.bottom - line);
        tell(0x695220, writer, &where, &in<uint32_t *>(self, TEXTS_ALL)[i], ink, in(self, FONT), in(self, TIMES), in(self, HOW), 0u, 0u, 0u, 0u);
        where.bottom = kept((Exact)where.top - in<float>(self, APART));
    }
}

// ---- 0xa27600 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall hanger_follows(uint8_t *self, uint8_t *owner, float seconds) {   // it swings after where its owner is, no farther than its rope
    g_repeats_zzzzzzk++;
    enum : uint32_t { POSE = 0x20, PLACE = 0x50, SIZE = 0x90, SIZE_ROUND = 0xc, SIZE_HIGH = 0x10, BOX = 0xa8, WAS = 0xd0, IS_KNOWN = 0xe0, CLOCK = 0xf0, ROPE = 0xf4 };
    enum : uint32_t { OWNER_DOES = 0x190, RIDES = 0xa, RIDE = 0x1c0, ITS_CAR = 0xc };
    constexpr float FULL_CLOCK = 300, LONGEST = 1.75f, SHORTEST = 1.10000002f, ROPE_RATE = 0.200000003f, STIFF = 870, SWAY = 0.5f;
    if (seconds == 0) return;
    tell(0x752680, self, owner, seconds);
    const Exact clock = (Exact)seconds + in<float>(self, CLOCK);
    in<float>(self, CLOCK) = kept(clock);
    if (!(clock < FULL_CLOCK)) in<float>(self, CLOCK) = 0;
    const Place place = in<Place>(self, PLACE);
    void *const car = in(owner, OWNER_DOES) == RIDES ? in<void *>(in<void *>(owner, RIDE), ITS_CAR) : nullptr;
    float &rope = in<float>(self, ROPE);
    if (car && of(0x4bd9d0, car)) {   // (shorter, not to be caught by anything)
        if (rope > SHORTEST) rope = kept((Exact)rope - (Exact)seconds * ROPE_RATE);
    } else if (rope < LONGEST) rope = kept((Exact)seconds * ROPE_RATE + rope);
    const Place over = {place.x, kept((Exact)rope + place.y), place.z};
    Place &was = in<Place>(self, WAS);
    const float pull = kept((Exact)seconds * STIFF);
    Place wind;
    by_two<void>(0xa27260, (uintptr_t)&wind, 0, seconds, was.x, was.z, in<float>(self, CLOCK));
    if (self[IS_KNOWN]) {
        const Exact rest = (Exact)pull - 1.0f, exact_part = 1.0f / (Exact)pull;
        const float part = kept(exact_part);
        const float by_y = kept(rest * was.y), by_z = kept(rest * was.z);
        const Exact new_x = (rest * was.x + over.x) * exact_part;
        const float all_y = kept((Exact)by_y + over.y), all_z = kept((Exact)by_z + over.z);
        const float new_y = kept((Exact)all_y * part);
        const Exact new_z = (Exact)all_z * part;
        const Exact up = (Exact)seconds * SWAY;
        const float x = kept((Exact)kept(new_x) + wind.x), y = kept((Exact)wind.y + kept(up + new_y));
        const Exact z = new_z + wind.z;
        float off_x = kept((Exact)x - place.x), off_y = kept((Exact)y - place.y);
        const Exact exact_z = z - place.z;
        const float off_z = kept(exact_z);
        const Exact exact_long = root((exact_z * off_z + (Exact)off_y * off_y) + (Exact)off_x * off_x);
        const float how_long = kept(exact_long);
        if (exact_long >= rope) {
            Exact its_z = 1;
            if (how_long != 0) {
                const Exact scale = 1.0f / (Exact)how_long;
                off_x = kept(scale * off_x), off_y = kept(scale * off_y), its_z = scale * off_z;
            }
            const float at_x = kept((Exact)rope * off_x), at_y = kept((Exact)rope * off_y);
            was = {kept((Exact)at_x + place.x), kept((Exact)at_y + place.y), kept(its_z * rope + place.z)};
        } else was = {x, y, kept(z)};
    } else {
        was = place;
        self[IS_KNOWN] = 1;
    }
    Matrix &pose = in<Matrix>(self, POSE);
    pose = UNMOVED;
    in<Place>(self, PLACE) = was;
    void *const size = in<void *>(self, SIZE);
    const float tall = in<float>(size, SIZE_HIGH), round = in<float>(size, SIZE_ROUND);
    const Place low = {kept((Exact)was.x - round), kept((Exact)was.y - tall), kept((Exact)was.z - round)}, high = {kept((Exact)was.x + round), kept((Exact)was.y + tall), kept((Exact)was.z + round)};
    tell(0x48ca20, self + BOX, &low, &high);
}

// ---- 0x425d40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ring_drawn(uint8_t *self) {   // one of its three parts each time, as bright as it is outside
    g_repeats_zzzzzzk++;
    enum : uint32_t { COLOUR = 0x130, MORE = 0x140, MESHES = 0x400, SHAPES = 0x40c, DRAWER = 0x418, TURN = 0x41c, PARTS = 3, ITS_COLOUR = 0x20, HOW_DRAWN = 0x13d0e34 };
    enum : uint32_t { BEGUN = 0x34, ENDED = 0x50, DEPTHS = 0x6c, MESH_PUT = 0xac, PLACED = 0xb4, SHAPE_PUT = 0xc8 };
    constexpr float BRIGHT = 0.75f, FULL = 255;
    static constexpr uint32_t WHICH[] = {3, 0, 1};
    void *const device = at<void *>(SCREEN);
    Matrix before[3];
    for (uint32_t i = 0; i < 3; i++) before[i] = *ask<const Matrix *>(device, PLACED, WHICH[i]);
    ask(device, DEPTHS, 1.0f, 1.0f);
    const float *const own = &in<float>(self, COLOUR), *const more = &in<float>(self, MORE);
    float red = kept((Exact)own[0] + more[0]), green = kept((Exact)own[1] + more[1]);
    const float blue_there = kept((Exact)own[2] + more[2]), clear = own[3];
    const Exact light = of<Exact>(0x9fbed0, called<void *>(0x425920)) * BRIGHT;
    red = kept(light * red), green = kept(light * green);
    Exact blue = light * blue_there;
    if (red > 1) red = 1;
    if (green > 1) green = 1;
    if (blue > 1) blue = 1;
    const auto byte_of = [](Exact v) { return (uint32_t)whole(v * FULL); };
    in(in<void *>(self, DRAWER), ITS_COLOUR) = ((byte_of(clear) << 8 | byte_of(red)) << 8 | byte_of(green)) << 8 | byte_of(blue);
    const uint32_t part = in(self, TURN);
    if (part < PARTS) {
        ask(device, SHAPE_PUT, in(self, SHAPES + part * 4));
        ask(device, BEGUN);
        ask(device, MESH_PUT, in(self, MESHES + part * 4), at(HOW_DRAWN));
        of(0x6a3c00, in<void *>(self, DRAWER));
        ask(device, ENDED);
    }
    if (++in<int32_t>(self, TURN) >= (int32_t)PARTS) in(self, TURN) = 0;
    for (uint32_t i = 0; i < 3; i++) placed_as(device, WHICH[i], &before[i]);
}

// ---- 0x9eb030 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall music_goes_on(uint8_t *self, float seconds) {   // one comes up while the one before goes down, softer from high above
    g_repeats_zzzzzzk++;
    enum : uint32_t { STATE = 0x64, COMES = 0x8c, GOES = 0x90, LOUD = 0x94, WAITS = 0x98, OTHER = 0x9c, IN_THE_PARK = 2, CAMERA_HIGH = 0x14002c4, HEIGHTS = 0x3c };
    enum : uint32_t { NOW = 0x1341934, BEFORE = 0x1341938, FULL = 0x10f0ec4, IS_SILENT = 0x12f0168, LOUD_OF = 0x10edd40, CHANNEL = 0xc, HOW_LOUD = 0x14, KIND = 0x18, ITS_LOUD = 0x58 };
    constexpr float NEAR_GROUND = 30, FAR_PART = 0.00833333377f, SOFTEST = 0.0500000007f, RATE = 0.5f, RANDOM_PART = 0.000152592547f, LEAST_WAIT = 3;
    const auto put_loud = [](uint8_t *sound, Exact how_loud) {
        const uint32_t kind = in(sound, KIND) * 4;
        in<float>(sound, HOW_LOUD) = kept(how_loud);
        const float its = at(IS_SILENT + kind) ? 0 : kept((Exact)at<float>(LOUD_OF + kind) * in<float>(sound, HOW_LOUD));
        in<float>(in<void *>(sound, CHANNEL), ITS_LOUD) = its;
    };
    float &comes = in<float>(self, COMES), &goes = in<float>(self, GOES), &loud = in<float>(self, LOUD), &waits = in<float>(self, WAITS);
    uint8_t *const grid = grid_known();
    const float camera = at<float>(CAMERA_HIGH);
    float low, high_there;
    ask(grid, HEIGHTS, &low, &high_there);
    const Exact above = (Exact)camera - high_there;
    const float softer = kept(above < NEAR_GROUND ? (Exact)1 : 1.0f - (above - NEAR_GROUND) * FAR_PART);
    loud = kept(least_of(softer > SOFTEST || softer != softer ? softer : SOFTEST, 1));
    if (!(comes < 1) && at(NOW)) put_loud(at<uint8_t *>(NOW), (Exact)at<float>(FULL) * loud);
    if (goes > 0 && at(BEFORE)) put_loud(at<uint8_t *>(BEFORE), (Exact)at<float>(FULL) * loud);
    if (comes < 1 && at(NOW)) {
        comes = kept((Exact)seconds * RATE + comes);
        comes = kept(least_of(comes, 1));
        put_loud(at<uint8_t *>(NOW), ((Exact)comes * loud) * at<float>(FULL));
    }
    if (goes > 0 && at(BEFORE)) {
        const Exact left = (Exact)goes - (Exact)seconds * RATE;
        goes = kept(left);
        if (left < 0) {
            goes = 0;
            deleted(at<void *>(BEFORE));
            at(BEFORE) = 0;
            if (!at(NOW)) of(0x9e3190, called<void *>(0x6243d0));
        } else put_loud(at<uint8_t *>(BEFORE), (left * loud) * at<float>(FULL));
    }
    if (in(self, STATE) != IN_THE_PARK) return;
    const Exact left = (Exact)waits - seconds;
    waits = kept(left);
    if (!(left < 0)) return;
    if (void *const other = in<void *>(self, OTHER)) of(0x9eafa0, other);
    waits = kept((Exact)called<int32_t>(0xddedd7) * RANDOM_PART + LEAST_WAIT);
}

// ---- 0x8b0000 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall looks_around(uint8_t *kept_by, void *passed) {   // ten looks, each a little off the way ahead (kept_by: the class's second part, 4 in)
    g_repeats_zzzzzzk++;
    enum : uint32_t { SECONDS = 0xc, ALL_TIME = 8, SIDE = 0xc, UP = 0x1c, AHEAD = 0x2c, PLACE = 0x3c, OFF_SIDE = 0x4c, OFF_UP = 0x50, LOOKS = 10, SECOND_PART = 4 };
    struct Seen {
        float far_it_is, unknown04[3], high, unknown14[0x11];
        void *all;
        uint32_t many, unknown60[2];
        Seen() : all(nullptr), many(0) {}
        Seen(const Seen &) = delete;
        ~Seen() { if (all) freed(all); }
    };
    static_assert(offsetof(Seen, all) == 0x58);
    in<float>(kept_by, ALL_TIME) = kept((Exact)in<float>(passed, SECONDS) + in<float>(kept_by, ALL_TIME));
    uint8_t *const self = kept_by - SECOND_PART;
    for (uint32_t look = 0; look < LOOKS; look++) {
        const float most_up = in<float>(kept_by, OFF_UP), most_side = in<float>(kept_by, OFF_SIDE);
        const auto either_way = [] {
            const Exact by = luck();
            return (by + by) - 1.0f;
        };
        float up = kept(either_way() * most_up);
        Exact side = either_way() * most_side;
        const Exact far_it_is = root((side * side + (Exact)up * up) + 1.0f);
        Exact ahead = 1;
        if (far_it_is != 0) {
            ahead = 1.0f / far_it_is;
            side *= ahead;
            up = kept((Exact)up * ahead);
        }
        const auto part = [=](uint32_t row, uint32_t axis, Exact by) { return by * in<float>(kept_by, row + axis * 4); };
        const auto along = [&](uint32_t axis) { return kept((Exact)kept((Exact)kept(part(SIDE, axis, side)) + kept(part(UP, axis, up))) + kept(part(AHEAD, axis, ahead))); };
        const Place way = {along(0), along(1), kept((part(SIDE, 2, side) + part(UP, 2, up)) + kept(part(AHEAD, 2, ahead)))};
        const Place place = in<Place>(kept_by, PLACE);
        Seen seen;
        tell(0x8af980, self, &place, &way, &seen);
        seen.high = kept((Exact)way.y * seen.far_it_is);
        tell(0x8ae570, self, &seen);
    }
}

// ---- 0x8c4730 ------------------------------------------------------------------------------------------------------------------------------------------------------
Exact arc_cosine(Exact v) {   // (by the game's library)
    __asm__ volatile("call *%1" : "+t"(v) : "r"((uintptr_t)0xddee00) : "eax", "ecx", "edx", "memory", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return v;
}
void __thiscall way_and_tilt_put(uint8_t *self, const Place *to, uint8_t is_turned) {   // which way it goes; what is beside it, level; how far it tilts from that
    g_repeats_zzzzzzk++;
    enum : uint32_t { BESIDE = 0x90, UP = 0xb0, WAY = 0xd0, ANGLE = 0xe0, IS_OVER = 0xe4 };
    constexpr float A_LITTLE = 0.157079637f;
    Place way = *to;
    const Exact length = root(((Exact)way.z * way.z + (Exact)way.y * way.y) + (Exact)way.x * way.x);
    if (length == 0) way.z = 1;
    else {
        const Exact scale = 1.0f / length;
        way = {kept(scale * way.x), kept(scale * way.y), kept(scale * way.z)};
    }
    if (is_turned) {
        Place &beside = in<Place>(self, BESIDE);
        const auto unit = [&beside] {
            const Exact its = root(((Exact)beside.x * beside.x + (Exact)beside.y * beside.y) + (Exact)beside.z * beside.z);
            if (its == 0) {
                beside.z = 1;
                return;
            }
            const Exact scale = 1.0f / its;
            beside.x = kept(scale * beside.x), beside.y = kept(scale * beside.y), beside.z = kept(scale * beside.z);
        };
        beside = way;
        beside.y = 0;
        unit();
        const Exact none = (Exact)beside.y * 0.0f, x = beside.z - none, y = (Exact)beside.x * 0.0f - (Exact)beside.z * 0.0f;
        beside.z = kept(none - beside.x), beside.x = kept(x), beside.y = kept(y);
        unit();
        of(0x8bfb10, self);
    }
    way = {-way.x, -way.y, -way.z};
    in<Place>(self, WAY) = way;
    const Place &up = in<Place>(self, UP);
    const Exact angle = arc_cosine(((Exact)way.z * up.z + (Exact)way.y * up.y) + (Exact)way.x * up.x);
    float &its_angle = in<float>(self, ANGLE);
    its_angle = kept(angle);
    const bool is_over = !(angle < 0);
    self[IS_OVER] = is_over;
    its_angle = is_over ? kept((Exact)its_angle + A_LITTLE) : kept((Exact)its_angle - A_LITTLE);
}

// ---- 0x681810 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall window_sized(uint8_t *self, float to_wide, float to_high) {   // when it is made smaller, what is in it moves in with its sides
    g_repeats_zzzzzzk++;
    enum : uint32_t { SIZED = 0xe4, WINDOWS = 0x4c, MORE_WINDOWS = 0x64, HEARD = 0xf51278 };
    constexpr float NEXT_TO_NONE = 0.00999999978f, HALF = 0.5f;
    const float was_wide = kept(wide(self)), was_high = kept(high(self));
    const Exact more_wide = (Exact)to_wide - was_wide, more_high = (Exact)to_high - was_high;
    if (!(more_high * more_high + more_wide * more_wide > NEXT_TO_NONE)) return;
    const auto rounded = [](float v) { return kept(below(kept((Exact)v + HALF))); };
    const float bottom = rounded(to_high), right = rounded(to_wide);
    in<Rect>(self, X0) = {0, 0, right, bottom};
    ask(self, SIZED);
    struct { uint32_t table; void *window; } heard = {HEARD, self};
    tell(0x6ae7c0, self, &heard);
    if (!(to_wide < was_wide) && !(to_high < was_high)) return;
    static constexpr uint32_t LISTS[] = {WINDOWS, MORE_WINDOWS};
    for (const uint32_t list : LISTS)
        for (Row *row = in<Row *>(self, list); row && row->next; row = row->next) {
            if (!row->its) continue;
            const Rect its = in<Rect>(row->its, X0);
            const auto moved_in = [](float first, float last, float to, float was) {   // as far as it is past the side, and not past the first
                if (!(last > to) || !(to < was)) return 0.0f;
                const float farthest = kept(least_of(last, was));
                const float over = kept(below(kept((Exact)farthest - to)));
                const auto not_less = [](float v) { return kept(v < 0 || v != v ? (Exact)0 : (Exact)v); };
                return not_less(kept(least_of(first, not_less(over))));
            };
            const float by_x = moved_in(its.left, its.right, to_wide, was_wide), by_y = moved_in(its.top, its.bottom, to_high, was_high);
            if (!(by_x > 0) && !(by_y > 0)) continue;
            const Exact its_wide = (Exact)its.right - its.left, its_high = (Exact)its.bottom - its.top, left = (Exact)its.left - by_x, top = (Exact)its.top - by_y;
            put(row->its, left, top, left + its_wide, its_high + top);
        }
}

// ---- 0xb42f50 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall figure_put_in(uint8_t *self, uint8_t *what, uint32_t which, uint32_t how, void *plan, TextBlock *its_name, uint32_t more) {   // one of its four, with its name or the one that is given
    g_repeats_zzzzzzk++;
    enum : uint32_t { DRAWN = 0x124, HOW = 0x120, NONE = 0x11c, BUILT = 0x128, IN_BUILT = 0x40, IS_IN = 0xbd, OFF_X = 0x1e0, OFF_Y = 0x1e4, OFF_Z = 0x1e8, EYE_X = 0xf8, EYE_Z = 0xfc, GONE = 0x14, BEGUN = 0x18 };
    enum : uint32_t { WHOLE = 4, NAME = 0x14, FIGURES = 0x18, FIGURES_MANY = 4, SIZE = 0x14, AT_X = 0x28, AT_Z = 0x2c };
    constexpr float MOSTLY = 0.800000012f, A_LITTLE = 0.200000003f;
    const Text name_given(its_name);
    if (void *const before = in<void *>(self, DRAWN)) ask(before, GONE, 1u);
    in(self, DRAWN) = in(self, NONE) = 0;
    in(self, HOW) = how;
    uint8_t *const figure = which < FIGURES_MANY ? in<uint8_t *>(what, FIGURES + which * 4) : nullptr;
    in(self, OFF_X) = in(figure, 8), in<float>(self, OFF_Y) = in<float>(figure, 0xc), in<float>(self, OFF_Z) = in<float>(figure, 0x10);
    if (plan) {
        uint8_t *const built = (uint8_t *)made_new(0x100, 0xb849b0, 0u, 0u, 0u);
        in<uint8_t *>(self, BUILT) = built;
        made_known(built);
        uint8_t *const its_built = in<uint8_t *>(self, BUILT), *const drawn = its_built ? its_built + IN_BUILT : nullptr;
        in<uint8_t *>(self, DRAWN) = drawn;
        drawn[IS_IN] = 1;
    } else {
        void *const room = memory(0xc0);
        void *const drawn = room ? of<void *>(0xb82750, room) : nullptr;
        in<void *>(self, DRAWN) = drawn;
        ask(drawn, BEGUN);
    }
    const auto named = [&](const Text &name) { tell(0xb84390, in<void *>(self, DRAWN), figure, 0u, &name); };
    if (name_given.block->length) named(name_given);
    else {
        const char *const its = in<const char *>(what, NAME);
        named(Text(its ? wide_text(its) : no_wide_text()));
    }
    tell(0xb81c80, in<void *>(self, DRAWN), more);
    uint8_t *const all = in<uint8_t *>(figure, WHOLE);
    if (plan) {
        const Bits size = *in<const Bits *>(all, SIZE);
        tell(0xb80330, plan, size.x, size.z);
    }
    const float x = in<float>(all, AT_X), z = in<float>(all, AT_Z);
    in<float>(self, EYE_X) = x, in<float>(self, EYE_Z) = z;
    const auto within = [=](float by_x, float by_z) {   // (when it says nothing itself)
        const Place &size = *in<const Place *>(all, SIZE);
        return kept((Exact)size.z * by_z + (Exact)size.x * by_x);
    };
    if (x < 0) in<float>(self, EYE_X) = within(A_LITTLE, MOSTLY);
    if (z < 0) in<float>(self, EYE_Z) = within(MOSTLY, A_LITTLE);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x492f40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xc7, 0xf1, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZK::FreeHeightOver", 0x492f40, first_0x492f40, (&free_height_over), &g_repeats_zzzzzzk);
static const uint8_t first_0x494590[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf5, 0xf2, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZK::FreeOverWater", 0x494590, first_0x494590, (&free_over_water), &g_repeats_zzzzzzk);
static const uint8_t first_0xb98d70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x97, 0xa5, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZK::SquareIsTaken", 0xb98d70, first_0xb98d70, (&square_is_taken), &g_repeats_zzzzzzk);
static const uint8_t first_0x8b4b70[] = {0x6a, 0xff, 0x68, 0xf9, 0x58, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZK::NearestWithAPlace", 0x8b4b70, first_0x8b4b70, (&nearest_with_a_place), &g_repeats_zzzzzzk);
static const uint8_t first_0x71cc40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZK::FirstInTheWay", 0x71cc40, first_0x71cc40, (&first_in_the_way), &g_repeats_zzzzzzk);
static const uint8_t first_0x6218d0[] = {0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x8d, 0x4c, 0x24, 0x14, 0x51};
REWRITE("RepeatsZZZZZZK::TitleAndRowsPut", 0x6218d0, first_0x6218d0, (&title_and_rows_put), &g_repeats_zzzzzzk);
static const uint8_t first_0x6a0100[] = {0x83, 0xec, 0x64, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x62, 0x2e, 0xd6, 0xff};
REWRITE("RepeatsZZZZZZK::TextTableDrawn", 0x6a0100, first_0x6a0100, (&text_table_drawn), &g_repeats_zzzzzzk);
static const uint8_t first_0xa27600[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0xd9, 0x05};
REWRITE("RepeatsZZZZZZK::HangerFollows", 0xa27600, first_0xa27600, (&hanger_follows), &g_repeats_zzzzzzk);
static const uint8_t first_0x425d40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd8, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZZZK::RingDrawn", 0x425d40, first_0x425d40, (&ring_drawn), &g_repeats_zzzzzzk);
static const uint8_t first_0x9eb030[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x57, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZK::MusicGoesOn", 0x9eb030, first_0x9eb030, (&music_goes_on), &g_repeats_zzzzzzk);
static const uint8_t first_0x8b0000[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xdb, 0x51, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZK::LooksAround", 0x8b0000, first_0x8b0000, (&looks_around), &g_repeats_zzzzzzk);
static const uint8_t first_0x8c4730[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x2c, 0x8b, 0x45, 0x08, 0xd9, 0x40};
REWRITE("RepeatsZZZZZZK::WayAndTiltPut", 0x8c4730, first_0x8c4730, (&way_and_tilt_put), &g_repeats_zzzzzzk);
static const uint8_t first_0x681810[] = {0x81, 0xec, 0x90, 0x00, 0x00, 0x00, 0x57, 0x8b, 0xf9, 0xd9, 0x87, 0x84, 0x00, 0x00};
REWRITE("RepeatsZZZZZZK::WindowSized", 0x681810, first_0x681810, (&window_sized), &g_repeats_zzzzzzk);
static const uint8_t first_0xb42f50[] = {0x6a, 0xff, 0x68, 0x12, 0x46, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZK::FigurePutIn", 0xb42f50, first_0xb42f50, (&figure_put_in), &g_repeats_zzzzzzk);
