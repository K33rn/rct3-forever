// More of the larger ones: trails and glows that face who looks, a skeleton's poses, the heights of the land under things, cloth, strings of lights,
// labels above things, what the pointer's line meets, an animal let down.
#include "card_buffers.h"
#include "whereabouts.h"

namespace {
volatile long g_repeats_zzzzzzzzzzf;

// ---- what some of the below share ----
struct Known : Place { uint32_t no_number = NO_NUMBER; };
float within(float its, float least, float most) {
    const float low = least >= its ? least : its;
    return most > low ? low : most;
}
struct Direction { Exact x, y, z; };
// a direction made one long: straight along the third way when it has no length
Direction one_long(const Direction &v, Exact length) {
    if (length == 0) return {v.x, v.y, 1};
    const Exact scale = 1.0f / length;
    return {v.x * scale, v.y * scale, kept(v.z * scale)};
}
// how high a square of the land is at a place in it: its two triangles meet along the line from its second corner to its third
Exact height_in(const float *corners, Exact across, Exact along) {
    const Exact both = across + along;
    if (both > 1.0f) return ((1.0f - across) * corners[2] + (1.0f - along) * corners[1]) + (both - 1.0f) * corners[3];
    return ((1.0f - both) * corners[0] + across * corners[1]) + along * corners[2];
}
enum : uint32_t { SQUARES = 0x24, SQUARE_SIZE = 0x18, OWN_CORNERS = 0x14, SQUARES_A_UNIT = 0x1c };
template <bool OWN> float land_height(uint8_t *grid, float x, float z) {   // (far below where there is no land)
    const float across = kept(((Exact)x - in<float>(grid, LEFT)) * in<float>(grid, SQUARES_A_UNIT));
    const float along = kept(((Exact)z - in<float>(grid, FRONT)) * in<float>(grid, SQUARES_A_UNIT + 4));
    const float first_across = kept(below(across)), first_along = kept(below(along));
    const int32_t column = whole(first_across), row = whole(first_along);
    if (column < 0 || row < 0 || column >= grid[ACROSS] || row >= grid[ALONG]) return -32768.0f;
    const uint8_t *square = in<const uint8_t *>(grid, SQUARES) + (row * grid[ACROSS] + column) * (int32_t)SQUARE_SIZE;
    if (OWN)
        if (const uint8_t *const own = *(const uint8_t *const *)(square + OWN_CORNERS)) square = own;
    return kept(height_in((const float *)square, (Exact)across - first_across, (Exact)along - first_along));
}

// ---- 0x9645d0 ----
// Trails left behind things, as they grow old: each place on one with a side to it, level and as wide as the trail is there by now.
struct TrailPlace { Place at, side; float when; uint32_t unknown; };
struct Trail {
    enum : int32_t { PLACES = 0x80 };
    uint8_t is_there, unknown1[7];
    int32_t first, end;
    float now, width;
    TrailPlace places[PLACES];
    TrailPlace &operator[](int32_t i) { return places[i & (PLACES - 1)]; }
};
static_assert(sizeof(Trail) == 0x1018);
void __thiscall trails_grown(uint8_t *self, const uint8_t *time) {
    g_repeats_zzzzzzzzzzf++;
    enum : uint32_t { TRAILS = 8, MANY = 0x10, ELAPSED = 0xc };
    const float longest = 4.6f;
    int32_t seen = 0;
    for (int32_t i = 0; seen < in<int32_t>(self, MANY); i++) {
        Trail &trail = in<Trail *>(self, TRAILS)[i];
        if (!trail.is_there) continue;
        trail.now = kept((Exact)*(const float *)(time + ELAPSED) + trail.now);
        seen++;
        for (int32_t k = trail.end - 1; k >= trail.first; k--) {
            TrailPlace &its = trail[k];
            if ((Exact)trail.now - its.when > longest) trail.first = k + 1;
            const bool has_before = k != trail.first, has_after = k != trail.end - 1;
            if (!has_before && !has_after) continue;
            Exact x = 0, y = 0;
            float z = 0;
            if (has_before) {
                const Place &before = trail[k - 1].at;
                x = (Exact)its.at.x - before.x, y = kept((Exact)its.at.y - before.y), z = kept((Exact)its.at.z - before.z);
            }
            if (has_after) {
                const Place &after = trail[k + 1].at;
                x = x + kept((Exact)after.x - its.at.x), y = y + ((Exact)after.y - its.at.y), z = kept((Exact)kept((Exact)after.z - its.at.z) + z);
            }
            const Exact no_y = y * 0.0f;
            const float side_x = kept(no_y - z), side_y = kept((Exact)z * 0.0f - x * 0.0f);
            const Exact side_z = x - no_y, age = (Exact)trail.now - its.when;
            const float wide_now = kept((age + age) + trail.width);
            its.side = {kept((Exact)side_x * wide_now), kept((Exact)side_y * wide_now), kept(side_z * wide_now)};
            if (k == trail.first) continue;
            const Place &before = trail[k - 1].side;   // (turned slowly)
            const float by_x = kept((Exact)before.x * 3.0f);
            const float x_now = kept((Exact)by_x + its.side.x), y_now = kept((Exact)before.y * 3.0f + its.side.y);
            const Exact z_now = (Exact)before.z * 3.0f + its.side.z;
            its.side = {kept((Exact)x_now * 0.25f), kept((Exact)y_now * 0.25f), kept(z_now * 0.25f)};
        }
    }
}

// ---- 0xe02b70 ----
// The poses of a skeleton's bones put after those of the bones that they hang from.
// one of the numbers of two poses put together, what is added in the order of the four digits
Exact put_together(const Matrix &one, const Matrix &other, uint32_t row, uint32_t column, uint32_t order) {
    const auto product = [&](uint32_t k) { return (Exact)one[row * 4 + k] * other[k * 4 + column]; };
    return ((product(order / 1000) + product(order / 100 % 10)) + product(order / 10 % 10)) + product(order % 10);
}
void __thiscall bones_posed(const int32_t *self, Matrix *all, const Matrix *whole_pose, int32_t from, int32_t many) {
    g_repeats_zzzzzzzzzzf++;
    static const uint16_t ORDERS[4][4] = {{2130, 1320, 132, 3021}, {2310, 3210, 321, 1302}, {2301, 3210, 321, 1320}, {2301, 3210, 312, 1320}};
    const int32_t *const *const hangs_from = (const int32_t *const *)(self + 2);
    const int32_t end = many ? from + many : self[0];
    for (int32_t i = from; i < end; i++) {
        const int32_t other = (*hangs_from)[i];
        const Matrix &after = other < 0 ? *whole_pose : all[other];
        Matrix its;
        for (uint32_t k = 0; k < 16; k++) its[k] = (float)put_together(all[i], after, k / 4, k % 4, ORDERS[k / 4][k % 4]);
        all[i] = its;
    }
}

// ---- 0x446080 ----
// The corners of something flat laid on the one square of the land that it is on.
struct FlatCorner { float x, y, z; uint32_t others[6]; };
static_assert(sizeof(FlatCorner) == 0x24);
void __stdcall laid_on_land(const FlatCorner *from, FlatCorner *to, int32_t many, uint32_t, const Matrix *pose, uint32_t) {
    g_repeats_zzzzzzzzzzf++;
    uint8_t *const grid = grid_known();
    const float across = in<float>(grid, WIDE), deep = in<float>(grid, DEEP), left = in<float>(grid, LEFT), front = in<float>(grid, FRONT);
    const Exact by_across = 1.0f / (Exact)across;
    const float units_across = kept(by_across), units_deep = kept(1.0f / (Exact)deep);
    const float column_at = kept(below(kept(((Exact)(*pose)[12] - left) * by_across))), row_at = kept(below(kept(((Exact)(*pose)[14] - front) * units_deep)));
    const float x0 = kept((Exact)column_at * across + left), z0 = kept((Exact)row_at * deep + front);
    const int32_t column = whole(column_at), row = whole(row_at);
    if (column < 0 || column >= grid[ACROSS] || row < 0 || row >= grid[ALONG]) {
        for (int32_t i = 0; i < many; i++) memcpy(&to[i], &from[i], sizeof(FlatCorner));
        return;
    }
    float h[4];
    memcpy(h, in<const uint8_t *>(grid, SQUARES) + (row * grid[ACROSS] + column) * (int32_t)SQUARE_SIZE, sizeof(h));
    const float base = (*pose)[13];
    for (int32_t i = 0; i < many; i++, from++, to++) {
        const float x = from->x, y = from->y, z = from->z;
        const Exact u = ((Exact)x - x0) * units_across, v = ((Exact)z - z0) * units_deep, both = v + u;
        const Exact height = both > 1.0f ? ((both - 1.0f) * h[3] + (1.0f - u) * h[2]) + (1.0f - v) * h[1] : (((1.0f - u) - v) * h[0] + v * h[2]) + u * h[1];
        to->x = x;
        to->y = (float)(((Exact)y - base) + height);
        to->z = z;
        memcpy(to->others, from->others, sizeof(to->others));
    }
}

// ---- 0x7bb180 ----
// Things in an area put at the height of the path or the land below them, after either has changed.
void __thiscall things_settled(uint8_t *self, uint8_t left, uint8_t front, uint8_t right, uint8_t back) {
    g_repeats_zzzzzzzzzzf++;
    enum : uint32_t { TREE = 0x3c, FOUND = 0x1306d40, FOUND_LIST = 0x1306d50, FOUND_MANY = 0x1306d58, BOX_MADE = 0x7b2c80, LOOKED_IN = 0x7b91d0, PATHS = 0x40a010, PATH_AT = 0x71b370 };
    enum : uint32_t { MAY_SETTLE = 0xd0, CAN_DO = 0xcc, THING_X = 0x80, THING_Y = 0x84, THING_Z = 0x88, SETTLES = 0x35, DOES = 0x7c31e0 };
    uint8_t *const grid = grid_known();
    void *const paths = called<void *>(PATHS);
    const auto line_x = [&](int32_t i) { return (Exact)i * in<float>(grid, WIDE) + in<float>(grid, LEFT); };
    const auto line_z = [&](int32_t i) { return (Exact)i * in<float>(grid, DEEP) + in<float>(grid, FRONT); };
    const float margin = 0.01f;
    const Place low = {kept(line_x(left) - margin), -1000, kept(line_z(front) - margin)}, high = {kept(line_x(right + 1) + margin), 1000, kept(line_z(back + 1) + margin)};
    at(FOUND_MANY) = 0;
    at<Rect>(FOUND) = {low.x, low.z, high.x, high.z};
    void *const tree = in<void *>(self, TREE);
    uint32_t box[7];
    tell(BOX_MADE, box, &low, &high, (uint32_t)FOUND);
    tell(LOOKED_IN, tree, box);
    for (int32_t i = 0; i < at<int32_t>(FOUND_MANY); i++) {
        void *const thing = at<void **>(FOUND_LIST)[i];
        if (!ask<uint8_t>(thing, MAY_SETTLE)) continue;
        const Place there = {in<float>(thing, THING_X), in<float>(thing, THING_Y), in<float>(thing, THING_Z)};
        float height = there.y;
        if (!tell(PATH_AT, paths, &there, &height)) height = land_height<false>(grid, there.x, there.z);
        if (height == in<float>(thing, THING_Y)) continue;
        in<float>(thing, THING_Y) = height;
        if (ask<uint8_t>(thing, CAN_DO, (uint32_t)SETTLES)) tell(DOES, thing, (uint32_t)SETTLES, 0u);
    }
}

// ---- 0x7cc820 ----
// A way over the land to a place, kept as the places it goes by, each at the height that the land has there.
struct Spot2 { float x, y; };
uint8_t __thiscall way_planned(uint8_t *self, const Spot2 *to) {
    g_repeats_zzzzzzzzzzf++;
    enum At : uint32_t { X = 0x80, Y = 0x84, Z = 0x88, WAY = 0x198, GONE = 0x1a0, MANY = 0x1a2, IS_OVER_LAND = 0x29d };
    enum : uint32_t { PLAN_CLASS = 0xf71d4c, PLAN_BEGUN = 0x46f230, PLANNED = 0x46f8e0, WAY_LONGER = 0x7e5110 };
    struct Plan {
        uint32_t its_class = PLAN_CLASS;
        Spot2 *places = nullptr;
        uint32_t room = 0;
        int32_t many;
        ~Plan() { if (places) freed(places); }
    } plan;
    static_assert(sizeof(Plan) == 0x10);
    of(PLAN_BEGUN, &plan);
    const Spot2 from = {in<float>(self, X), in<float>(self, Z)};
    const uint8_t is_planned = tell<uint8_t>(PLANNED, &plan, &from, to);
    if (!is_planned) return is_planned;
    struct WayPlace { float x, y, z; uint32_t unknown; };
    const auto way = [&] { return in<WayPlace *>(self, WAY); };
    const Bits starts = in<Bits>(self, X);
    tell(WAY_LONGER, self + WAY, 1);
    memcpy(way(), &starts, sizeof(starts));
    in<uint16_t>(self, GONE) = 0;
    tell(WAY_LONGER, self + WAY, plan.many);
    in<uint16_t>(self, GONE) = 0;
    in<uint16_t>(self, MANY) = (uint16_t)plan.many;
    uint8_t *const grid = grid_there();
    for (int32_t i = 0; i < plan.many; i++) {
        const float z = plan.places[i].y, x = plan.places[i].x;
        const float y = land_height<true>(grid, x, z);
        WayPlace &its = way()[i];
        its.y = y, its.x = x, its.z = z;
    }
    self[IS_OVER_LAND] = 1;
    return is_planned;
}

// ---- 0x419100 ----
// A flat triangle filled with level rows eight apart, each from one side of it to another: what is done there is told which way it faces.
struct Corner4 { float x, y, z, unknown; };
int32_t rows_below(float height) {
    volatile double rows = (double)((Exact)height * 0.125f);
    const Exact its = rows;
    Exact r = its;
    __asm__("frndint" : "+t"(r));
    volatile double down = (double)(its >= r ? r : r - 1.0f);
    return whole(down);
}
void __thiscall triangle_filled(void *self, const Corner4 *corners, const uint32_t *at_corners, const uint32_t *at_sides, uint32_t given) {
    g_repeats_zzzzzzzzzzf++;
    enum : uint32_t { ROW_FILLED = 0x418da0 };
    const Corner4 &a = corners[0], &b = corners[1], &c = corners[2];
    const Exact ac_x = (Exact)c.x - a.x, ac_y = (Exact)c.y - a.y, ac_z = (Exact)c.z - a.z, ab_x = (Exact)b.x - a.x;
    const float ab_y = kept((Exact)b.y - a.y), ab_z = kept((Exact)b.z - a.z);
    const float z = kept(ab_x * ac_y - (Exact)ab_y * ac_x), y = kept((Exact)ab_z * ac_x - ab_x * ac_z), x = kept((Exact)ab_y * ac_z - (Exact)ab_z * ac_y);
    const Exact length = root(squared<12>(x, y, z));
    Place faces = {0, 0, 1};
    if (length != 0) {
        const float scale = kept(1.0f / length);
        faces = {kept((Exact)scale * x), kept((Exact)scale * y), kept((Exact)scale * z)};
    }
    // its corners from the lowest to the highest
    const bool is_up = b.y > a.y;
    uint32_t lowest = is_up ? 0 : 1, highest = is_up ? 1 : 0, middle = 2;
    if (c.y < corners[lowest].y) middle = lowest, lowest = 2;
    else if (c.y > corners[highest].y) middle = highest, highest = 2;
    const float top = corners[highest].y, bottom = corners[lowest].y, turns_at = corners[middle].y;
    const auto height_of = [](int32_t row) { return (Exact)row * 8.0f; };
    int32_t row = rows_below(top);
    if (height_of(row) == top) row--;
    const int32_t turns = rows_below(turns_at);
    int32_t last = rows_below(bottom);
    if (height_of(last) <= bottom) last++;
    for (; row >= last; row--) {
        const uint32_t from = at_sides[lowest + highest];
        const uint32_t to = row > turns ? at_sides[highest + middle] : row == turns && height_of(turns) == turns_at ? at_corners[middle] : at_sides[lowest + middle];
        tell(ROW_FILLED, self, row, from, to, &faces, given);
    }
}

// ---- 0xc5df60 ----
// What is drawn of a page moved by as much as is given, for what follows.
void __thiscall page_moved(uint8_t *self, const Spot2 *by) {
    g_repeats_zzzzzzzzzzf++;
    enum : uint32_t { GUI = 0x13e6d00, DEVICE = 0x108, POSE_OF = 0xb4, POSE_SET = 0xb8, OF_PICTURE = 3, KEPT = 0x150 };
    const auto device = [] { return in<void *>(at<void *>(GUI), DEVICE); };
    Matrix &pose = in<Matrix>(self, KEPT);
    pose = *ask<const Matrix *>(device(), POSE_OF, (uint32_t)OF_PICTURE);
    Matrix its;
    for (uint32_t row = 0; row < 4; row++)
        for (uint32_t k = 0; k < 4; k++) {
            const auto part = [&](uint32_t r, Exact how_much) { return how_much * pose[r * 4 + k]; };
            Exact all;
            if (row == 2) all = (part(1, by->y) + part(0, by->x)) + part(3, 0);
            else {
                const uint32_t others[4][3] = {{3, 2, 1}, {0, 3, 2}, {}, {0, 1, 2}};
                all = (part(others[row][0], 0) + part(others[row][1], 0)) + part(others[row][2], 0);
            }
            its[row * 4 + k] = (float)(all + pose[row * 4 + k]);
        }
    pose = its;
    ask(device(), POSE_SET, (uint32_t)OF_PICTURE, &pose);
}

// ---- 0xbb7140 ----
// The corners of a mesh whose shape changes, at a time between two of its shapes: mixed with what others have given for them, by how much each counts.
struct PartWay { uint16_t many, first; };
void __thiscall shape_mixed_in(uint8_t *self, Corner4 *to, float *shares, const uint8_t *is_wanted) {
    g_repeats_zzzzzzzzzzf++;
    enum At : uint32_t { MESH = 0x10, SHARE = 0x30, PART = 0x34, SHAPE = 0x3a, WHICH = 0x3c };
    enum Mesh : uint32_t { CORNERS_MANY = 0x18, CORNERS = 0x28, WAYS = 0x38, TIMES = 0x48, TIME_FOUND = 0xbb69e0 };
    const float &share = in<float>(self, SHARE);
    if (share <= 0.01f) return;
    const auto mesh = [&] { return in<void *>(self, MESH); };
    const uint32_t many = in(mesh(), CORNERS_MANY);
    for (uint32_t i = 0; i < many; i++) {
        const uint16_t which = (*in<const uint16_t *const *>(self, WHICH))[i];
        if (!is_wanted[which]) continue;
        const Place *from, *next;
        float part;
        if (const PartWay *const ways = in<const PartWay *>(mesh(), WAYS)) {   // (each corner has times of its own)
            const uint32_t first = ways[i].first;
            int32_t found;
            tell(TIME_FOUND, self, in<const uint16_t *>(mesh(), TIMES) + first, (uint32_t)ways[i].many, &found, &part);
            from = in<const Place *>(mesh(), CORNERS) + first + found;
            next = from + 1;
        } else {
            from = in<const Place *>(mesh(), CORNERS) + (in<uint16_t>(self, SHAPE) * many + i);
            part = in<float>(self, PART);
            next = from + many;
        }
        Exact x = from->x;
        float y = from->y, z = from->z;
        if (part != 0) {
            const float by_x = kept((Exact)next->x - x), to_z = next->z;
            const Exact by_y = (Exact)next->y - y, by_z = (Exact)to_z - z;
            x = x + kept((Exact)by_x * part), y = kept((Exact)kept(by_y * part) + y), z = kept(by_z * part + z);
        }
        Corner4 &its = to[which];
        if (shares[which] > 0) {
            const Exact sum = (Exact)shares[which] + share;
            shares[which] = kept(sum);
            const Exact off_x = x - its.x, off_y = (Exact)y - its.y;
            const float off_z = kept((Exact)z - its.z), counts = kept((Exact)share / kept(sum));
            its.x = kept((Exact)kept(off_x * counts) + its.x);
            its.y = kept(off_y * counts + its.y);
            its.z = kept((Exact)off_z * counts + its.z);
        } else {
            shares[which] = share;
            its.x = (float)x, its.y = y, its.z = z;
        }
    }
}

// ---- 0x93bd50 ----
// What swings from a piece of track as time goes on: each swinger's place, and the two ends of what its sounds and its wash go between.
struct Swinger { Place at; uint32_t unknownc; uint32_t unknown10[4]; Place now; uint32_t unknown2c; Place axis; uint32_t unknown3c; float leans, phase; uint32_t unknown48[2]; };
static_assert(sizeof(Swinger) == 0x50);
struct SwingRun { int32_t from, to; uint32_t its; };
void __thiscall swingers_moved(uint8_t *self, float elapsed) {
    g_repeats_zzzzzzzzzzf++;
    enum At : uint32_t { HOW = 8, RUNS = 0xc, RUNS_MANY = 0x14, SWINGERS = 0x1c, ONE_END = 0x24, OTHER_END = 0x2c, MANY = 0x34, PIECE_OF = 0x3c, DOWN = 0x50, TIME = 0x60 };
    enum : uint32_t { IS_MADE = 1, IS_BROKEN = 0xd4, MADE = 0x93b5f0, SETTINGS = 0x47dcb0, DETAIL = 0x10, HAS_WASH = 2, TURNED = 0xbfb0b0, SOUNDS = 0x133a380, SOUNDED = 0x94dec0 };
    enum : uint32_t { SWING_TIME = 0x10f0c44, SWING_FAR = 0x10f0c48, WIDE_OPEN = 0x10f0c4c, SOUND_WIDE = 0x10f0c58 };
    const float quarter = 1.5707964f, next_to_none = 1e-20f;
    uint8_t *const held = in<uint8_t *>(in<void *>(self, PIECE_OF), 0xc), *const piece = held ? part_in(held, PIECE) : nullptr;
    if (!(self[HOW] & IS_MADE) && !piece[IS_BROKEN]) {
        in(self, HOW) |= IS_MADE;
        tell(MADE, self, 0u);
    }
    if (!(called<uint8_t *>(SETTINGS)[DETAIL] & HAS_WASH)) return;
    float &time = in<float>(self, TIME);
    Exact now = (Exact)elapsed * 4.0f + time;
    time = kept(now);
    if (now > at<float>(SWING_TIME)) now = now - at<float>(SWING_TIME);
    time = kept(now);
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const auto its = [&]() -> Swinger & { return in<Swinger *>(self, SWINGERS)[i]; };
        const auto hangs = [&](Exact angle, float rounded) {   // the end of it, when it hangs at an angle
            Bits down = in<Bits>(self, DOWN);
            if (!(__builtin_fabsl(angle) < next_to_none)) tell(TURNED, &down, &its().axis, rounded);
            const Place &by = (const Place &)down, &from = its().at;
            return Place{kept((Exact)by.x + from.x), kept((Exact)by.y + from.y), kept((Exact)by.z + from.z)};
        };
        const float swings = kept(sine((((Exact)its().phase + time) * (2.0f / (Exact)at<float>(SWING_TIME))) * 3.1415927f) * its().leans * at<float>(SWING_FAR));
        const Exact leans = (Exact)swings + its().leans;
        its().now = hangs(leans, kept(leans));
        const float &own = its().leans;
        const Exact opens = at<float>(WIDE_OPEN) - __builtin_fabsl((Exact)own);
        const float most = kept((opens + own) + swings), least = kept(((Exact)swings + own) - opens);
        const float one = within(most, -quarter, quarter), other = within(least, -quarter, quarter);
        const Place one_end = hangs(one, one);
        (Place &)in<Corner4 *>(self, OTHER_END)[i] = one_end;
        const Place other_end = hangs(other, other);
        (Place &)in<Corner4 *>(self, ONE_END)[i] = other_end;
    }
    for (int32_t i = 0; i < in<int32_t>(self, RUNS_MANY); i++) {
        const SwingRun &run = in<const SwingRun *>(self, RUNS)[i];
        const int32_t many = run.to - run.from + 1;
        if (many > 1) tell(SOUNDED, at<void *>(SOUNDS), run.its, in<Corner4 *>(self, ONE_END) + run.from, in<Corner4 *>(self, OTHER_END) + run.from, many, at<float>(SOUND_WIDE));
    }
}

// ---- 0xa606c0 ----
// Something held by the pointer put where its line meets the park: a ride, the land or the level that it is at, and which way that is seen from it.
void __thiscall held_put(uint8_t *self, const Spot2 *pointer) {
    g_repeats_zzzzzzzzzzf++;
    enum At : uint32_t { CAMERA = 4, FAR_OFF = 8, TURN = 0x50, THERE = 0xb0, THERE_TOO = 0xc0, AHEAD = 0xd0 };
    enum : uint32_t { IS_CENTRED = 0x10edb60, IS_THROUGH_RIDES = 0x10edb58, LINE_FROM = 0xcd79c0, NEAREST = 0x48c300, ON_LAND = 0x8c5360, LOOKER_THERE = 0x44cc40 };
    float far_off = *in<const float *>(self, FAR_OFF);
    const bool is_centred = at(IS_CENTRED) != 0;
    void *const page = at<void *>(PAGE);
    const Spot2 spot = is_centred ? Spot2{kept(wide(page) * 0.5f), kept(high(page) * 0.5f)} : *pointer;
    const float page_wide = kept(wide(page)), page_high = kept(high(page));
    Known from, ahead;
    const float y = kept((((Exact)spot.y + spot.y) - page_high) / page_high), x = kept((Exact)kept(((Exact)spot.x + spot.x) - page_wide) / page_wide);
    tell(LINE_FROM, in<void *>(self, CAMERA), x, y, &from, &ahead);
    void *thing = nullptr;
    if (!at(IS_THROUGH_RIDES)) {
        const uint32_t none[2] = {0, 0}, kinds[2] = {0, 0};
        float ride_far;
        thing = tell<void *>(NEAREST, called<void *>(LOOKER_THERE), &from, &ahead, &ride_far, kinds, none);
        if (thing && ride_far > 0.1f) far_off = ride_far;
    }
    bool is_on_land = false;
    if (at(LAND)) {
        uint8_t *const grid = grid_known();
        Known there;
        float land_far;
        uint8_t unused[3];
        is_on_land = tell<uint8_t>(ON_LAND, grid, &from, &ahead, &land_far, &there, &unused[0], &unused[1], &unused[2], 0u) != 0;
        if (is_on_land && (!thing || land_far < far_off)) far_off = land_far;
    }
    if (!is_on_land && !thing) {   // (as far as where the line comes to its level)
        const Exact level = ((Exact)in<Place>(self, THERE).y - from.y) / ahead.y;
        if (level > 0) far_off = (float)level;
    }
    const Exact by_x = (Exact)ahead.x * far_off;
    const float by_y = kept((Exact)ahead.y * far_off), by_z = kept((Exact)ahead.z * far_off);
    const Place there = {kept(by_x + from.x), kept((Exact)by_y + from.y), kept((Exact)from.z + by_z)};
    in<Place>(self, THERE) = there;
    in<Place>(self, THERE_TOO) = there;
    *in<float *>(self, FAR_OFF) = far_off;
    Exact way_x = (Exact)there.x - from.x, way_y = (Exact)there.y - from.y, way_z = (Exact)there.z - from.z;
    const Exact length = root(squared<210>(way_x, way_y, way_z));
    if (length == 0) way_z = 1;
    else {
        const Exact scale = 1.0f / length;
        way_x = way_x * scale, way_y = way_y * scale, way_z = way_z * scale;
    }
    for (uint32_t row = 0; row < 3; row++) {
        const Place &its = in<Place>(self, TURN + row * 0x10);
        in<float>(self, AHEAD + row * 4) = kept((way_z * its.z + way_y * its.y) + way_x * its.x);
    }
}

// ---- 0x727050 ----
// A place at the edge between two corners of a path's piece: moved off it by as much as is given, or along the way from where two sides meet.
uint8_t __thiscall put_by_edge(uint8_t *self, Place *its, float by, int32_t one, int32_t other) {
    g_repeats_zzzzzzzzzzf++;
    enum : uint32_t { CORNERS_OF = 0x24, MIDDLE_OF = 0x726930 };
    if (one < 0 || one >= 4 || other < 0 || other >= 4 || one == other) return 0;
    Known corners[4];
    uint8_t *const grid = grid_known();
    ask(self, CORNERS_OF, corners, grid);
    const int32_t both = one + other;
    if (both == 5) {
        const Exact off = one == 3 ? -(Exact)by : by;
        its->x = kept(((Exact)corners[1].x + corners[0].x) * 0.5f + off);
        return 1;
    }
    if (both == 1) {
        const Exact off = one == 0 ? -(Exact)by : by;
        its->z = kept(((Exact)corners[2].z + corners[0].z) * 0.5f + off);
        return 1;
    }
    Place from;
    bool is_back;
    if (both == 2) from = corners[0], is_back = one == 0;
    else if (both == 4) from = corners[3], is_back = one == 1;
    else if (one - other == 1 || other - one == 1) from = corners[1], is_back = one == 2;
    else from = corners[2], is_back = one == 3;
    if (is_back) by = -by;
    const Exact off_x = (Exact)its->x - from.x, off_y = (Exact)its->y - from.y, off_z = (Exact)its->z - from.z;
    const Exact far_off = root(squared<210>(off_x, off_y, off_z));
    Exact way_x;
    float way_y, way_z;
    const auto goes = [&](Exact x, float y, float z, Exact scale) {
        const float rounded = kept(scale);
        way_x = x * scale, way_y = kept((Exact)y * rounded), way_z = kept((Exact)z * rounded);
    };
    if (far_off > 0) goes(off_x, kept(off_y), kept(off_z), 1.0f / (Exact)kept(far_off));
    else {   // (towards the middle of the piece)
        float room[4];
        const auto middle = [&] { return tell<const Place *>(MIDDLE_OF, self, room); };
        const Place &first = *middle();
        const float x = kept((Exact)first.x - from.x), y = kept((Exact)first.y - from.y), z = kept((Exact)first.z - from.z);
        const Place &again = *middle();
        goes((Exact)again.x - from.x, kept((Exact)again.y - from.y), kept((Exact)again.z - from.z), 1.0f / root(squared<210>((Exact)x, (Exact)y, (Exact)z)));
    }
    const Exact reach = (Exact)by + 2.0f;
    const float rounded = kept(reach), by_x = kept(reach * way_x), by_y = kept((Exact)way_y * rounded);
    const Exact by_z = (Exact)way_z * rounded;
    *its = {kept((Exact)by_x + from.x), kept((Exact)by_y + from.y), kept(by_z + from.z)};
    return 1;
}

// ---- 0xb487b0 ----
// An animal let down from the air: faster and faster, turned from how it hung to how it stands, and itself again once it is on the ground.
void __thiscall let_down(uint8_t *self, float elapsed) {
    g_repeats_zzzzzzzzzzf++;
    enum At : uint32_t { MODEL = 0xa8, ANIMAL_OF = 0xb4, STATE = 0xc4, X = 0xf0, Y = 0xf4, Z = 0xf8, SPEED = 0x110, FROM = 0x114, GROUND = 0x118, HUNG = 0x120, STANDS = 0x130 };
    enum : uint32_t { MODEL_POSE = 0x60, LANDED = 0xb47ad0, FOLLOWED = 0xb48060, MIXED = 0xb47a30, POSE_SET = 0x869400, MODEL_ENDED = 0x869890, IS_DONE = 2 };
    Exact speed = (Exact)elapsed * 45.0f + in<float>(self, SPEED);
    in<float>(self, SPEED) = kept(speed);
    const float &y = in<float>(self, Y);
    in<float>(self, Y) = kept(-(speed * elapsed) + y);
    Matrix pose = in<Matrix>(in<void *>(self, MODEL), MODEL_POSE);
    const float &ground = in<float>(self, GROUND);
    if (y < ground) {
        of(LANDED, self);
        of(FOLLOWED, self);
        uint8_t *const held = in<uint8_t *>(in<void *>(self, ANIMAL_OF), 0xc);
        if (uint8_t *const animal = held ? part_in(held, ANIMAL) : nullptr) {
            uint8_t *const moves = of<uint8_t *>(0xb44910, animal);
            ask(animal, 0x20, 0.5f);
            tell(0xb45270, animal, 1u);
            tell(0xb81c80, moves + 0x40, 1u);
            of(0xb46080, animal);
        }
        void *const model = in<void *>(self, MODEL);
        in(self, STATE) = IS_DONE;
        tell(MODEL_ENDED, model, 0u, 0u);
        return;
    }
    const float left = kept(((Exact)y - ground) / ((Exact)in<float>(self, FROM) - ground)), part = left > 1.0f ? 1.0f : left;
    Place up;
    {
        float its[4];
        ((void(__fastcall *)(void *, void *, float, float *))MIXED)(self + STANDS, self + HUNG, part, its);
        memcpy(&up, its, sizeof(up));
    }
    const float no_x = kept((Exact)up.x * 0.0f);
    const Direction ahead = {(Exact)up.y * 0.0f - (Exact)up.z * 0.0f, (Exact)up.z - no_x, (Exact)no_x - up.y};
    const Direction a = one_long(ahead, root(squared<210>(ahead.x, ahead.y, ahead.z)));
    const Direction side = {a.z * up.y - a.y * up.z, (Exact)up.z * a.x - a.z * up.x, a.y * up.x - (Exact)up.y * a.x};
    const Direction s = one_long(side, root(squared<210>(side.x, side.y, side.z)));
    pose[0] = (float)s.x, pose[1] = (float)s.y, pose[2] = (float)s.z;
    memcpy(&pose.all[4], &up, sizeof(up));
    pose[8] = (float)a.x, pose[9] = (float)a.y, pose[10] = (float)a.z;
    memcpy(&pose.all[12], self + X, sizeof(Place));
    tell(POSE_SET, in<void *>(self, MODEL), &pose);
    of(FOLLOWED, self);
}

// ---- 0x89f8f0 ----
// One of the things drawn together taken out: of its group, which goes when it was the last of it, and of the lists of their places; then their box again.
struct Drawn { uint8_t how, unknown1[3]; int32_t its; uint32_t unknown8; void *shape; uint32_t unknown10[8]; Matrix pose; uint32_t unknown70[0x38]; };
static_assert(sizeof(Drawn) == 0x150);
struct DrawnGroup { uint32_t unknown[2]; int32_t end; };
void __thiscall drawn_taken_out(uint8_t *self, int32_t which) {
    g_repeats_zzzzzzzzzzf++;
    enum At : uint32_t { ALL = 0x10, THINGS = 0x14, MANY = 0x18, PLAIN = 0x20, LOW = 0x30, HIGH = 0x40, GROUPS = 0x50, GROUPS_MANY = 0x54, PLAIN_GROUPS = 0x5c };
    enum : uint32_t { LET_GO = 0x89e620, GROUP_FOUND = 0x88fa10, TAKEN_FROM = 0x88d160, BOX_OF = 0x8645c0, GROUP_AT = 0x3b0, THING_AT = 0x3b4, IS_CLEAR = 1 };
    const auto things = [&] { return in<Drawn *>(self, THINGS); };
    const auto groups = [&] { return in<DrawnGroup *>(self, GROUPS); };
    const auto where = [&](uint32_t list, int32_t its) -> int32_t & { return in<int32_t *>(in<void *>(self, ALL), list)[its]; };
    int32_t &many = in<int32_t>(self, MANY), &groups_many = in<int32_t>(self, GROUPS_MANY);
    Drawn &gone = things()[which];
    tell(LET_GO, in<void *>(self, ALL), &gone);
    int32_t group;
    tell(GROUP_FOUND, self, gone.shape, (uint32_t)(gone.how & IS_CLEAR), &group);
    const int32_t starts = group > 0 ? groups()[group - 1].end : 0;
    if (groups()[group].end > starts + 1) {
        for (int32_t i = group; i < groups_many; i++) groups()[i].end--;
    } else {
        for (int32_t i = group; i < groups_many - 1; i++) {
            groups()[i] = groups()[i + 1];
            groups()[i].end--;
        }
        groups_many--;
        if (!(gone.how & IS_CLEAR)) in<int32_t>(self, PLAIN_GROUPS)--;
    }
    if (!(gone.how & IS_CLEAR)) in<int32_t>(self, PLAIN)--;
    where(GROUP_AT, gone.its) = -1;
    where(THING_AT, gone.its) = -1;
    for (int32_t i = which; i < many - 1; i++) {
        tell(TAKEN_FROM, &things()[i], &things()[i + 1]);
        where(THING_AT, things()[i].its) = i;
    }
    many--;
    float *const low = &in<float>(self, LOW), *const high = &in<float>(self, HIGH);
    for (uint32_t axis = 0; axis < 3; axis++) low[axis] = 1e9f;
    for (uint32_t axis = 0; axis < 3; axis++) high[axis] = -1e9f;
    for (int32_t i = 0; i < many; i++) {
        Known its_low, its_high;
        ((void(__fastcall *)(void *, Place *, Place *))BOX_OF)(things()[i].shape, &its_low, &its_high);
        const Matrix &m = things()[i].pose;
        const auto moved = [&](const Place &p, uint32_t axis) { return (((Exact)p.z * m[8 + axis] + (Exact)p.y * m[4 + axis]) + (Exact)p.x * m[axis]) + m[12 + axis]; };
        const auto put_there = [&](Place &p) {
            const Exact x = moved(p, 0);
            p = {(float)x, kept(moved(p, 1)), kept(moved(p, 2))};
            return x;
        };
        const Exact low_x = put_there(its_low), high_x = put_there(its_high);
        if (low_x > high_x) its_low.x = (float)high_x, its_high.x = (float)low_x;
        if (its_low.z > its_high.z) {
            const float z = its_low.z;
            its_low.z = its_high.z, its_high.z = z;
        }
        for (uint32_t axis = 0; axis < 3; axis++) {
            const float least = (&its_low.x)[axis];
            if (least < low[axis]) low[axis] = least;
        }
        for (uint32_t axis = 0; axis < 3; axis++) {
            const float most = (&its_high.x)[axis];
            if (most > high[axis]) high[axis] = most;
        }
    }
}

// ---- 0x751db0 ----
// A text above something in the park, with a picture beside it: where it is on the page, put into the list of those to draw.
struct PageLabel { float depth; Block text; uint32_t unknown[2]; float left, top, right, bottom, picture_left, picture_top, picture_right, picture_high; float text_left, text_top, text_right, text_bottom; };
static_assert(sizeof(PageLabel) == 0x40);
void __thiscall label_added(uint8_t *self, const float *there, Block given) {
    g_repeats_zzzzzzzzzzf++;
    enum At : uint32_t { VIEW = 0x10, HALF_WIDE = 0x50, HALF_HIGH = 0x54, LIMITS = 0x58, PICTURE = 0x60 };
    enum : uint32_t { NEAREST = 0x188, LABELS_MANY = 0x13064ec, LABELS = 0x13064f4, LABELS_ROOM = 0x13064f8, LONGER = 0x7518a0, MEASURED = 0x692710 };
    enum : int32_t { MORE = 16 };
    const Text text(given);
    void *const writer = writer_there();
    const float *const size = in<const float *>(in<void *>(self, PICTURE), 0xc);
    const float picture_wide = size[2], picture_high = size[3];
    const Matrix &m = in<Matrix>(self, VIEW);
    const auto seen = [&](uint32_t k) { return kept((((Exact)m[12 + k] * there[3] + (Exact)m[8 + k] * there[2]) + (Exact)m[4 + k] * there[1]) + (Exact)m[k] * there[0]); };
    const float x = seen(0), y = seen(1), depth = seen(2), w = seen(3);
    if (!(depth > in<float>(in<void *>(self, LIMITS), NEAREST))) return;
    int32_t &many = at<int32_t>(LABELS_MANY);
    if (many >= at<int32_t>(LABELS_ROOM)) tell(LONGER, &at(LABELS), many + MORE);
    const int32_t which = many++;
    PageLabel &its = at<PageLabel *>(LABELS)[which];
    const Exact by = 1.0f / (Exact)w;
    const float rounded = kept(by);
    its.depth = kept(by * depth);
    Spot2 text_size;
    tell(MEASURED, writer, &text_size, &text.block, 0u, 0u, 0u, 0u);
    const Exact all_wide = (Exact)text_size.x + 16.0f, all_high = ((Exact)text_size.y + picture_high) + 8.0f;
    const Exact left = (((Exact)rounded * x + 1.0f) * in<float>(self, HALF_WIDE)) * 0.5f - all_wide * 0.5f;
    const Exact top = (((Exact)rounded * y + 1.0f) * in<float>(self, HALF_HIGH)) * 0.5f;
    const float picture_left = kept((all_wide - picture_wide) * 0.5f);
    its.left = (float)left, its.top = (float)top, its.right = (float)(left + all_wide), its.bottom = (float)(top + all_high);
    its.picture_left = picture_left, its.picture_top = 0, its.picture_right = kept((Exact)picture_left + picture_wide), its.picture_high = picture_high;
    its.text_left = 8, its.text_top = kept((Exact)picture_high + 4.0f), its.text_right = (float)(all_wide - 8.0f), its.text_bottom = (float)(all_high - 4.0f);
    text_shared(its.text, text.block);
}

// ---- 0x4189a0 ----
// Strings of lights waiting to be put up: along the line of each, lights as far apart as makes them come out even.
struct LightString { uint32_t unknown[3]; int32_t points_many; const uint32_t *points; uint32_t unknown14; uint8_t (*parts)[0x10]; uint32_t unknown1c; int32_t lights_many; uint32_t *lights; int32_t lights_room; int32_t eighths; };
static_assert(offsetof(LightString, eighths) == 0x2c);
void __fastcall lights_strung(uint8_t *self) {
    g_repeats_zzzzzzzzzzf++;
    enum At : uint32_t { STRUNG = 0x30, WAITING = 0x38 };
    enum : uint32_t { PLACES_ROOM = 0x417a20, PLACE_OF = 0x417570, LIGHTS_ROOM = 0x417c20, LIGHTS = 0x1103c1c, LIGHTS_SIZE = 0x58, LIGHTS_MADE = 0x430010 };
    enum : uint32_t { LIGHT_NEW = 0x431e30, LIGHT_AT = 0x431f00, LIGHT_LIKE = 0x4300f0, LIGHT_ON = 0x430f70 };
    enum : int32_t { LEAST = 2, LEAST_ROOM = 16 };
    for (Node *node; (node = in<Node *>(self, WAITING)) && node->next;) {
        unlink(node);
        Node *const before = in<Node *>(self, STRUNG);
        node->next = before->next;
        before->next->prev = node;
        node->prev = before;
        before->next = node;
        LightString &its = *(LightString *)node->value;
        struct Places {
            Corner4 *all = nullptr;
            int32_t many = 0;
            ~Places() { if (all) freed(all); }
        } places;
        const float height = kept((Exact)its.eighths * 8.0f);
        tell(PLACES_ROOM, &places, its.points_many);
        for (int32_t i = 0; i < its.points_many; i++) {
            float room[4];
            memcpy(&places.all[i], tell<const Place *>(PLACE_OF, self, room, its.points[i], height), sizeof(Place));
        }
        const auto apart = [](const Corner4 &a, const Corner4 &b) { return root(squared<12>((Exact)b.x - a.x, (Exact)b.y - a.y, (Exact)b.z - a.z)); };
        Exact length = 0;
        for (int32_t i = 1; i < its.points_many; i++) length = length + apart(places.all[i - 1], places.all[i]);
        if (!(length > 0)) continue;
        const int32_t fits = whole(kept(below(kept(length * 0.041666668f)))), many = fits < LEAST ? LEAST : fits;
        const Exact each = (Exact)kept(length) / many;
        const float step = kept(each);
        float next = kept(each * 0.5f);   // (how far on from a point the next light is)
        for (int32_t i = 1; i < its.points_many; i++) {
            const Corner4 &from = places.all[i - 1], &to = places.all[i];
            const Exact part = apart(from, to), left = (Exact)next - part;
            next = kept(left);
            if (!(left < 0)) continue;
            const float scale = kept(1.0f / part);
            for (Exact further = next; further < 0;) {   // (back from its end)
                const float by_x = kept((Exact)to.x - from.x), by_z = kept(((Exact)to.z - from.z) * next);
                const Exact by_y = ((Exact)to.y - from.y) * next, x = (Exact)by_x * next;
                const float off_z = kept((Exact)scale * by_z), off_y = kept((Exact)scale * by_y), off_x = kept((Exact)scale * x);
                const Place there = {kept((Exact)off_x + to.x), kept((Exact)off_y + to.y), kept((Exact)off_z + to.z)};
                void *const like = &its.parts[i - 1];
                if (!at(LIGHTS)) {
                    at<void *>(LIGHTS) = made_new(LIGHTS_SIZE, LIGHTS_MADE, 0u, 0u, 0u);
                    made_known(at<void *>(LIGHTS));
                }
                void *const lights = at<void *>(LIGHTS);
                const uint32_t light = of(LIGHT_NEW, lights);
                tell(LIGHT_AT, lights, light, &there);
                tell(LIGHT_LIKE, lights, light, like);
                tell(LIGHT_ON, lights, light);
                if (its.lights_many >= its.lights_room) {
                    const int32_t room = its.lights_room * 2;
                    tell(LIGHTS_ROOM, &its.lights, room < LEAST_ROOM ? (int32_t)LEAST_ROOM : room);
                }
                further = (Exact)next + step;
                next = kept(further);
                its.lights[its.lights_many++] = light;
            }
        }
    }
}

// ---- 0x9f79f0 ----
// Bright spots drawn as flat pictures towards who looks, each as bright as it still is.
struct Spark { uint8_t is_there, unknown1[0xf]; Place at; uint32_t unknown1c, size; float red, green, blue, clear, bright; uint32_t unknown38[2]; };
static_assert(sizeof(Spark) == 0x40);
void __fastcall sparks_drawn(uint8_t *self) {
    g_repeats_zzzzzzzzzzf++;
    enum At : uint32_t { ALL = 0xc, MANY = 0x18, PICTURE = 0x20 };
    enum : uint32_t { EYE = 0x14002c0, SPARK_FORMAT = 0x1201, CORNER_SIZE = 0x18, CORNERS_OF = 0x9f7370, COLOUR_MADE = 0x435a40, PUT = 0x9f75f0, SHOWS_IT = 0x44 };
    const Place eye = at<Place>(EYE);
    const auto many = [&] { return in<int32_t>(self, MANY); };
    const auto spark = [&](int32_t i) -> Spark & { return in<Spark *>(self, ALL)[i]; };
    uint32_t lit = 0;
    for (int32_t i = 0; i < many(); i++)
        if (spark(i).is_there) spark(i).bright = 1, lit++;
    if (!lit) return;
    Known corners[4];
    tell(CORNERS_OF, self, corners, 1u);
    void *const vertices = card_vertices(lit * 4, SPARK_FORMAT);
    uint8_t *const first = card_opened<uint8_t>(vertices, lit * 4);
    uint32_t drawn = 0;
    if (first) {
        for (int32_t i = 0; i < many(); i++) {
            const Spark &its = spark(i);
            if (!its.is_there || !(its.bright > 0)) continue;
            const Exact x = (Exact)its.at.x - eye.x, z = (Exact)its.at.z - eye.z;
            const float y = kept((Exact)its.at.y - eye.y), rounded_z = kept(z);
            const Exact far_off = root((z * rounded_z + (Exact)y * y) + x * x);
            Exact way_x = 0, way_y = 0;
            float way_z = 1;
            if (far_off != 0) {
                const float scale = kept(1.0f / far_off);
                way_x = x * scale, way_y = (Exact)y * scale, way_z = kept((Exact)rounded_z * scale);
            }
            const float half_x = kept(way_x * 0.5f);   // (a little nearer)
            const Place there = {kept((Exact)its.at.x - half_x), kept((Exact)its.at.y - way_y * 0.5f), kept((Exact)its.at.z - (Exact)way_z * 0.5f)};
            const auto byte_of = [](Exact v) { return (uint32_t)whole(v * 255.0f); };
            const uint32_t colour = ((byte_of(its.clear) << 8 | byte_of(its.red)) << 8 | byte_of(its.green)) << 8 | byte_of(its.blue);
            const auto faded = [&](uint32_t shift) { return byte_of(((Exact)(int32_t)(colour >> shift & 0xff) * its.bright) * 0.0039215689f); };
            const uint32_t now = ((faded(16) | ~0xffu) << 8 | faded(8)) << 8 | faded(0);
            uint32_t made[4];
            tell(COLOUR_MADE, made, now);
            ((void(__fastcall *)(void *, const Known *, const Place *, uint32_t, const uint32_t *, void *))PUT)(first + drawn * 4 * CORNER_SIZE, corners, &there, its.size, made, self + PICTURE);
            drawn++;
        }
        card_closed(vertices);
    }
    if (const uint32_t numbers_many = drawn * 6) {
        void *const numbers = card_numbers(numbers_many);
        uint16_t *const order = card_opened<uint16_t>(numbers, numbers_many);
        if (order) {
            static const uint8_t BOTH[] = {0, 1, 2, 2, 1, 3};
            uint16_t *to = order;
            for (uint32_t i = 0; i < drawn; i++)
                for (uint8_t corner : BOTH) *to++ = (uint16_t)(i * 4 + corner);
            card_closed(numbers);
            void *const shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, vertices, numbers, numbers_many, 0, drawn * 4, 0, 0, 0, 0);
            ask(at<void *>(SCREEN), SHOWS_IT, shape);
            if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
        }
        card_dropped(numbers);
    }
    card_dropped(vertices);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9645d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0x8b, 0x51};
REWRITE("RepeatsZZZZZZZZZZF::TrailsGrown", 0x9645d0, first_0x9645d0, (&trails_grown), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0xe02b70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x8b, 0x55, 0x14, 0x85, 0xd2};
REWRITE("RepeatsZZZZZZZZZZF::BonesPosed", 0xe02b70, first_0xe02b70, (&bones_posed), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0x446080[] = {0x83, 0xec, 0x20, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x34, 0x57, 0x8b, 0x7c, 0x24};
REWRITE("RepeatsZZZZZZZZZZF::LaidOnLand", 0x446080, first_0x446080, (&laid_on_land), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0x7bb180[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZZF::ThingsSettled", 0x7bb180, first_0x7bb180, (&things_settled), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0x7cc820[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x13, 0x81, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZF::WayPlanned", 0x7cc820, first_0x7cc820, (&way_planned), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0x419100[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x8b, 0x55, 0x08, 0xd9, 0x42};
REWRITE("RepeatsZZZZZZZZZZF::TriangleFilled", 0x419100, first_0x419100, (&triangle_filled), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0xc5df60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xbc, 0x00, 0x00, 0x00, 0xa1, 0x00};
REWRITE("RepeatsZZZZZZZZZZF::PageMoved", 0xc5df60, first_0xc5df60, (&page_moved), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0xbb7140[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZZF::ShapeMixedIn", 0xbb7140, first_0xbb7140, (&shape_mixed_in), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0x93bd50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZZZZF::SwingersMoved", 0x93bd50, first_0x93bd50, (&swingers_moved), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0xa606c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZZZZF::HeldPut", 0xa606c0, first_0xa606c0, (&held_put), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0x727050[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZZF::PutByEdge", 0x727050, first_0x727050, (&put_by_edge), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0xb487b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0xd9, 0x45};
REWRITE("RepeatsZZZZZZZZZZF::LetDown", 0xb487b0, first_0xb487b0, (&let_down), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0x89f8f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x8b, 0x45, 0x08, 0x69, 0xc0};
REWRITE("RepeatsZZZZZZZZZZF::DrawnTakenOut", 0x89f8f0, first_0x89f8f0, (&drawn_taken_out), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0x751db0[] = {0x53, 0x8b, 0xdc, 0x83, 0xec, 0x08, 0x83, 0xe4, 0xf0, 0x83, 0xc4, 0x04, 0x55, 0x8b};
REWRITE("RepeatsZZZZZZZZZZF::LabelAdded", 0x751db0, first_0x751db0, (&label_added), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0x4189a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x13, 0x64, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZF::LightsStrung", 0x4189a0, first_0x4189a0, (&lights_strung), &g_repeats_zzzzzzzzzzf);
static const uint8_t first_0x9f79f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0xa1, 0xc0};
REWRITE("RepeatsZZZZZZZZZZF::SparksDrawn", 0x9f79f0, first_0x9f79f0, (&sparks_drawn), &g_repeats_zzzzzzzzzzf);
