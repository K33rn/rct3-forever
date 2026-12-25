// Doors looked for along a wall of one's own, room for a thing on its square, and what is on a square.
#include "land_heights.h"
#include "matrix_sums.h"

namespace {

volatile long g_repeats_zzj;

struct Point { float x, y, z; };

// what is looked for among the park's things: the first 0x1b8 bytes are the game's own search
struct Search {
    uint32_t table, unknown[9], room[100];
    uint8_t *found;
    int32_t count;
    int32_t own;

    void started(uint32_t with, uint32_t without) {   // (which sorts of things to look at, and which not)
        const uint32_t which[2] = {with, 0}, others[2] = {without, 0};
        tell(0x488290, this, 100u, room, which, others);
    }
};
static_assert(__builtin_offsetof(Search, room) == 0x28 && __builtin_offsetof(Search, found) == 0x1b8 && sizeof(Search) == 0x1c4);
struct SquareSearch {
    uint32_t table, unknown[9], room[100];
    uint8_t *found;
    float lowest, highest;
    uint8_t column, row;
};
static_assert(__builtin_offsetof(SquareSearch, column) == 0x1c4 && sizeof(SquareSearch) == 0x1c8);
void *searcher() {
    void *&it = at<void *>(0x12f4634);
    if (!it) {
        void *const room = memory(0x24);
        it = room ? of<void *>(0x48a400, room) : nullptr;
    }
    return it;
}
// ---- 0xb297f0: a search for one's own things ----
Search *__thiscall own_search(Search *self, int32_t own) {
    g_repeats_zzj++;
    self->started(0x200c, 0x2000);
    self->found = nullptr, self->count = 0, self->own = own;
    self->table = 0xf98c38;
    return self;
}
// ---- 0xb34810: a search on one square, and how low and high that is ----
SquareSearch *__thiscall square_search(SquareSearch *self, uint32_t column, uint32_t row) {
    g_repeats_zzj++;
    ((Search *)self)->started(0x8000000c, 0x80000000);
    self->table = 0xf99170;
    self->found = nullptr, self->lowest = 0, self->highest = 0, self->column = (uint8_t)column, self->row = (uint8_t)row;
    tell(0x8bcf80, (void *)&land_made(), column, row, &self->lowest, &self->highest);
    return self;
}
// ---- 0xb34950: what is on the square of a place ----
uint8_t *__fastcall on_square_of(const Point *place) {
    g_repeats_zzj++;
    const Square square = square_at(land_made(), place->x, place->z);
    SquareSearch search;
    tell(0xb34810, &search, (uint32_t)square.column, (uint32_t)square.row);
    tell(0x48c620, searcher(), (uint32_t)square.column, (uint32_t)square.row, &search);
    uint8_t *const found = search.found;
    of(0x4882d0, &search);
    return found;
}

// ---- 0xb2b260: a door for an animal looked for: one there is already, or a stretch of its own wall with room on both sides ---------------------------------------
struct Door {
    uint8_t unknown[0x78];
    uint32_t is_sought, side;
    int32_t column, row;
    uint8_t unknown_two[8];
    Matrix4 before, middle, behind;   // where the animal stands before it goes in, in the door, and behind it
    bool has_places;
    uint8_t unknown_six[3];
    uint8_t kept_door[12];   // a reference to the door there is

    enum Side : uint32_t { NONE, THERE_ALREADY, FIRST };
    uint8_t *animal() { return of<uint8_t *>(0xb7a5a0, this); }
    uint8_t *measures() { return of<uint8_t *>(0xb44cd0, animal()); }
    int32_t sort() { return field<int32_t>(field<uint8_t *>(measures(), 4), 0x1c); }
};
const Point &place_of(const Matrix4 &of_what) { return *(const Point *)of_what.m[3]; }
static_assert(__builtin_offsetof(Door, before) == 0x90 && __builtin_offsetof(Door, kept_door) == 0x154);
// ---- 0xb29a70: where an animal stands before, in and behind its door ------------------------------------------------------------------------------------------
const float LEAST_LENGTH = 1.17549435e-38f;
const void *const UP = (const void *)0x10f2ea0;
void put(Matrix4 &to, const float (&turned)[3][4], const Point &where) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) field(&to.m[r][c], 0) = field((void *)&turned[r][c], 0);
        to.m[r][3] = 0;
    }
    *(Point *)to.m[3] = where, to.m[3][3] = 1;
}
Point past(const Point &from, const Point &by) { return {kept((Exact)from.x + by.x), kept((Exact)from.y + by.y), kept((Exact)from.z + by.z)}; }
Point against(const Point &way) { return {-way.x, -way.y, -way.z}; }
Point times(const Point &way, Exact by) { return {kept(way.x * by), kept(way.y * by), kept(way.z * by)}; }
Exact inverse(const Point &way, float length) { return length / (root(((Exact)way.x * way.x + (Exact)way.z * way.z) + (Exact)way.y * way.y) + LEAST_LENGTH); }
bool __fastcall door_placed(Door *self) {
    g_repeats_zzj++;
    const LandHeights *land = land_heights();
    const float left = land->left, top = land->top;
    land = land_heights();
    const float square_wide = land->square_wide, square_deep = land->square_deep, length = field<float>(field<uint8_t *>(self->measures(), 4), 0x18);
    float thick = 0;
    const int32_t own = standing_at(self->column, self->row);
    if (own >= 0) thick = field<float>(field<uint8_t *>(tell<uint8_t *>(0xb9c990, singleton<void *>(0x491140), own), 0x50), 0x54);
    enum Sort : int32_t { ALONG_THE_WALL, ALONG_THE_WALL_BACK, STRAIGHT_IN };
    float turned[3][4] = {};
    Point place, way;
    const Exact middle_x = ((Exact)self->column + 0.5f) * square_wide + left, middle_z = ((Exact)self->row + 0.5f) * square_deep + top;
    const Point &down = at<Point>(0x10f2eb0), &across = at<Point>(0x10f2e90);
    switch (self->side) {
    case Door::THERE_ALREADY: {
        void *const object = field<void *>(field<void *>(self->kept_door, 4), 0xc);
        uint8_t *const door = object ? of<uint8_t *>(0x41b040, object) : nullptr;
        if (!door) return false;
        const Point here = *(const Point *)(of<uint8_t *>(0xb448b0, self->animal()) + 0x30);
        const float reach = kept(of<Exact>(0x838800, field<void *>(door, 0x9c)) + length);
        const Point &its = field<Point>(door, 0x120);
        const float off_x = kept((Exact)here.x - its.x);
        const Exact off_y = (Exact)here.y - its.y, off_z = (Exact)here.z - its.z;
        const Exact by = 4.0f / (root(((Exact)off_x * off_x + off_z * off_z) + off_y * off_y) + LEAST_LENGTH);
        way = {kept(by * off_x), kept(by * off_y), kept(by * off_z)};
        const Point back = against(way);
        tell(0xbed6e0, turned, UP, &back);
        put(self->before, turned, past(its, way));
        way = times(way, inverse(way, reach));
        const int32_t sort = self->sort();
        if (sort >= ALONG_THE_WALL && sort <= STRAIGHT_IN) tell(0xbfb0b0, &way, UP, sort == ALONG_THE_WALL ? -1.0f : 1.0f);
        place = past(its, way);
        Point beyond = times(way, inverse(way, 4));
        const int32_t sort_now = self->sort();
        if (sort_now == ALONG_THE_WALL || sort_now == ALONG_THE_WALL_BACK) tell(0xbfb0b0, &beyond, UP, sort_now == ALONG_THE_WALL ? -1.0f : 1.0f);
        tell(0xbed6e0, turned, UP, &beyond);
        put(self->behind, turned, past(its, beyond));
        break;
    }
    // (in the middle of a side of the square, as far in as the wall is thick and the animal long)
    case 2: way = against(down), place = {kept(middle_x), 0, kept(((((Exact)self->row + 1.0f) * square_deep + top) - length) - thick)}; break;
    case 3: way = down, place = {kept(middle_x), 0, kept((((Exact)self->row * square_deep + top) + thick) + length)}; break;
    case 4: way = across, place = {kept((((Exact)self->column * square_wide + left) + thick) + length), 0, kept(middle_z)}; break;
    case 5: way = against(across), place = {kept(((((Exact)self->column + 1.0f) * square_wide + left) - length) - thick), 0, kept(middle_z)}; break;
    default: return false;
    }
    const Point back = against(way);
    switch (self->sort()) {
    case ALONG_THE_WALL: tell(0xbed820, turned, UP, &way); break;
    case ALONG_THE_WALL_BACK: tell(0xbed820, turned, UP, &back); break;
    case STRAIGHT_IN: tell(0xbed6e0, turned, UP, &way); break;
    }
    put(self->middle, turned, place);
    if (self->side == Door::THERE_ALREADY) return true;
    self->before = self->behind = self->middle;
    // four before it, and four behind it turned by a quarter
    static const Matrix4 BEFORE = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, -4, 1}}}, BEHIND = {{{0, 0, -1, 0}, {0, 1, 0, 0}, {1, 0, 0, 0}, {4, 0, 4, 1}}}, BEHIND_BACK = {{{0, 0, 1, 0}, {0, 1, 0, 0}, {-1, 0, 0, 0}, {-4, 0, 4, 1}}};
    #define ORDER "0231"
    static constexpr Orders4 ORDERS = {{ORDER, ORDER, ORDER, ORDER}, {ORDER, ORDER, ORDER, ORDER}, {ORDER, ORDER, ORDER, ORDER}, {ORDER, ORDER, ORDER, ORDER}};
#undef ORDER
    const int32_t sort = self->sort();
    if (sort == ALONG_THE_WALL || sort == ALONG_THE_WALL_BACK) self->before = multiplied(BEFORE, self->middle, ORDERS);
    const int32_t sort_now = self->sort();
    if (sort_now == ALONG_THE_WALL || sort_now == ALONG_THE_WALL_BACK) self->behind = multiplied(sort_now == ALONG_THE_WALL ? BEHIND : BEHIND_BACK, self->middle, ORDERS);
    return true;
}
bool is_too_big(Door *self, int32_t own) {   // its wall is low, and the animal higher than fits
    if (own < 0) return false;
    uint8_t *const wall = field<uint8_t *>(tell<uint8_t *>(0xb9c990, singleton<void *>(0x491140), own), 0x50);
    if (!wall || !(field<float>(wall, 0x58) < 1.5f)) return false;
    const int32_t sort = self->sort();
    return sort >= 0 && sort <= 2 && field<float>(self->measures(), sort == 2 ? 0x10 : 0xc) > 2.6f;
}
void __thiscall door_sought(Door *self, void *near_what) {
    g_repeats_zzj++;
    const float &z = field<float>(of<void *>(0xb448b0, near_what), 0x38), &x = field<float>(of<void *>(0xb448b0, near_what), 0x30);
    const Square from = square_at(land_made(), x, z);
    const int32_t own = standing_at(from.column, from.row);
    Search search;
    tell(0xb297f0, &search, own);
    const Point where = *(const Point *)(of<uint8_t *>(0xb448b0, self->animal()) + 0x30);
    tell(0x48c8e0, searcher(), &where, 40.0f, &search);
    bool is_there = true;
    if (search.found) {
        self->side = Door::THERE_ALREADY;
        forget(self->kept_door);
        refer(self->kept_door, of<uint8_t *>(0x805700, search.found));
        self->column = field<int32_t>(search.found, 0xa0), self->row = field<int32_t>(search.found, 0xa4);
        self->is_sought = 1;
    }
    if (singleton<int32_t>(0x4751e0) % 4 >= search.count) {   // (the more doors there are, the seldomer another)
        is_there = false;
        const int32_t sort = self->sort(), near_by = sort == 0 ? -2 : sort == 1 || sort == 2 ? 2 : 0, further = sort == 0 ? -3 : sort == 1 ? 3 : near_by;
        bool is_over = is_too_big(self, own);
        // each side of the square: so many squares away from it, and so many along
        struct Place { int32_t column, row; };
        const auto place = [&](int side, int32_t away, int32_t along) -> Place {
            static const int8_t AWAY[4][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}}, ALONG[4][2] = {{0, 1}, {-1, 0}, {0, -1}, {1, 0}};
            return {from.column + AWAY[side][0] * away + ALONG[side][0] * along, from.row + AWAY[side][1] * away + ALONG[side][1] * along};
        };
        const auto is_own = [&](const Place &at) { return standing_at(at.column, at.row) == own; };
        const auto is_filled = [&](const Place &at) { return BuiltSquares::it()->filled_by(own, at.column, at.row, 0); };
        const auto is_way = [&](const Place &a, const Place &b) { return BuiltSquares::it()->is_way(a.column, a.row, b.column, b.row); };
        bool goes_on[4];
        for (int side = 0; side < 4; side++) goes_on[side] = is_own(place(side, near_by, 0));
        for (int32_t step = 1; step < 10 && !is_over; step++)
            for (int side = 0; side < 4 && !is_over; side++) {
                if (!goes_on[side] || is_own(place(side, near_by, step))) continue;
                // the last one of its own on this side
                const Place last = place(side, near_by, step - 1), beyond = place(side, further, step - 1), before = place(side, further, step - 2);
                if (is_filled(last) && is_filled(beyond) && is_filled(before) && is_way(last, beyond) && is_way(beyond, before)) {
                    static const uint8_t SIDES[4] = {2, 4, 3, 5};
                    self->side = SIDES[side], self->column = last.column, self->row = last.row;
                    self->is_sought = 1, is_over = true;
                } else goes_on[side] = false;
            }
        if (!BuiltSquares::it()->filled_by(own, self->column, self->row, 0)) self->side = Door::NONE;
    }
    const auto is_good = [&] {
        if (!of<uint8_t>(0xb29a70, self)) return false;
        self->has_places = true;
        const Square before = square_at(land_made(), place_of(self->before).x, place_of(self->before).z), behind = square_at(land_made(), place_of(self->behind).x, place_of(self->behind).z), middle = square_at(land_made(), place_of(self->middle).x, place_of(self->middle).z);
        if (!BuiltSquares::it()->filled_by(own, before.column, before.row, 0) || !BuiltSquares::it()->filled_by(own, behind.column, behind.row, 0)) return false;
        const float height = third_of(field<float>(field<void *>(of<uint8_t *>(0xb44910, self->animal()), 0xe4), 0x10));
        if (tell<uint8_t>(0x494960, BuiltSquares::it(), field(&self->middle.m[3][0], 0), field(&self->middle.m[3][2], 0), (uint32_t)middle.column, (uint32_t)middle.row, own, height)) return false;
        return !is_there || BuiltSquares::it()->is_way(middle.column, middle.row, behind.column, behind.row);
    };
    if (!is_good()) self->side = Door::NONE;
    of(0x4882d0, &search);
}

// ---- 0xb201a0: whether there is room for two animals beside each other: level ground, and nothing on either's square but their own land ----------------------------
bool __thiscall has_room(void *self, uint8_t *other) {
    g_repeats_zzj++;
    const bool is_lying = other[0xfd] == 0;
    const float wide = kept(of<Exact>(is_lying ? 0xb355f0 : 0xb355b0, other)), deep = kept(of<Exact>(is_lying ? 0xb35670 : 0xb35630, other));
    const Point here = *(const Point *)(of<uint8_t *>(0xb448b0, field<void *>(self, 0x10c)) + 0x30), there = *(const Point *)(of<uint8_t *>(0xb448b0, other) + 0x30);
    const Exact up_way = (Exact)there.z - here.z;
    const Point way = {kept((Exact)there.x - here.x), kept((Exact)there.y - here.y), kept(up_way)};
    const Exact length = root(((up_way * up_way) + (Exact)way.y * way.y) + (Exact)way.x * way.x);
    Point ahead = way;
    if (length == 0) ahead.z = 1;
    else {
        const Exact by = 1.0f / length;
        ahead = {kept((Exact)way.x * by), kept((Exact)way.y * by), kept(up_way * by)};
    }
    const Point side = {kept((Exact)ahead.y * 0.0f - ahead.z), kept((Exact)ahead.z * 0.0f - (Exact)ahead.x * 0.0f), kept((Exact)ahead.x - (Exact)ahead.y * 0.0f)};
    Point first, last, out = ahead;
    if (of<uint8_t>(0xb356b0, other)) {   // face to face
        first = here, out = {-ahead.x, -ahead.y, -ahead.z};
        const Point over = {kept((Exact)side.x * deep), kept((Exact)side.y * deep), kept((Exact)side.z * deep)};
        const Point corner = {kept((Exact)here.x - kept((Exact)out.x * wide)), kept((Exact)here.y - (Exact)out.y * wide), 0};
        last = {kept((Exact)corner.x + over.x), kept((Exact)corner.y + over.y), kept(((Exact)here.z - (Exact)out.z * wide) + over.z)};
    } else {   // each half of the way from the middle
        const float middle_x = kept((Exact)kept((Exact)way.x * 0.5f) + here.x), middle_y = kept((Exact)way.y * 0.5f + here.y);
        const Exact middle_z = (Exact)way.z * 0.5f + here.z, half_deep = (Exact)deep * 0.5f, half_wide = (Exact)wide * 0.5f;
        const Point over = {kept(half_deep * side.x), kept(half_deep * side.y), kept(half_deep * side.z)};
        const Exact out_x = half_wide * ahead.x;
        const float out_y = kept(half_wide * ahead.y), out_z = kept(half_wide * ahead.z);
        first = {kept((middle_x - out_x) + over.x), kept((Exact)kept((Exact)middle_y - out_y) + over.y), kept((Exact)kept(middle_z - out_z) + over.z)};
        last = {kept((Exact)kept(out_x + middle_x) - over.x), kept((Exact)kept((Exact)out_y + middle_y) - over.y), kept((middle_z + out_z) - over.z)};
    }
    const LandHeights &land = *land_heights();
    const Exact first_x = (Exact)first.x - out.x, first_z = (Exact)first.z - out.z, last_x = (Exact)last.x + out.x, last_z = (Exact)last.z + out.z;
    const float heights[4] = {kept(height_at<true>(land, kept((Exact)kept(first_x) + side.x), kept(first_z + side.z))), kept(height_at<true>(land, kept(first_x - side.x), kept(first_z - side.z))),
                              kept(height_at<true>(land, kept((Exact)kept(last_x) + side.x), kept(last_z + side.z))), kept(height_at<false>(land, kept(last_x - side.x), kept(last_z - side.z)))};
    float lowest = heights[3], highest = heights[3];
    for (int i = 2; i >= 0; i--) lowest = lowest > heights[i] ? heights[i] : lowest, highest = highest < heights[i] ? heights[i] : highest;
    if ((Exact)highest - lowest > 0.3f) return false;
    const Point *const places[2] = {&first, &last};
    for (const Point *const place : places) {
        const Square square = square_at(land, place->x, place->z);
        if (tell(0xb9b090, singleton<void *>(0x491140), (uint32_t)square.column, (uint32_t)square.row) || tell<uint8_t>(0xb9d990, singleton<void *>(0x491140), (uint32_t)square.column, (uint32_t)square.row)) return false;
        const int32_t own = standing_at(square.column, square.row);
        if (!BuiltSquares::it()->filled_by(own, square.column, square.row, 0) || of(0xb34950, place)) return false;
    }
    return true;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb297f0[] = {0x83, 0xec, 0x10, 0x56, 0x57, 0x8b, 0xf1, 0x8d, 0x44, 0x24, 0x08, 0x50, 0x8d, 0x4c};
REWRITE("RepeatsZZJ::OwnSearch", 0xb297f0, first_0xb297f0, (&own_search), &g_repeats_zzj);
static const uint8_t first_0xb34810[] = {0x6a, 0xff, 0x68, 0x53, 0x33, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZJ::SquareSearch", 0xb34810, first_0xb34810, (&square_search), &g_repeats_zzj);
static const uint8_t first_0xb34950[] = {0x6a, 0xff, 0x68, 0x87, 0x33, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZJ::OnSquare", 0xb34950, first_0xb34950, (&on_square_of), &g_repeats_zzj);
static const uint8_t first_0xb2b260[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x11, 0x26, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZJ::DoorSought", 0xb2b260, first_0xb2b260, (&door_sought), &g_repeats_zzj);
static const uint8_t first_0xb201a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZJ::HasRoom", 0xb201a0, first_0xb201a0, (&has_room), &g_repeats_zzj);
static const uint8_t first_0xb29a70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZJ::DoorPlaced", 0xb29a70, first_0xb29a70, (&door_placed), &g_repeats_zzj);
