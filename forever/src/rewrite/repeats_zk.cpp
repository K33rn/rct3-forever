// Long functions of sums written out: matrices multiplied (where a seat, a part or a light is), boxes turned, drawn and looked into, and the
// quadtree of what is on the ground.
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zk;

constexpr Matrix4 NO_TURN = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};

// ---- where a seat is ----------------------------------------------------------------------------------------------------------------------
// Its own place on the bone of the model it is on; the model's own place when it is on none, or that is asked for.
struct Seat {
    enum : uint32_t { MODEL = 0x98, BONE = 0x26c, PLACE = 0x270 };
    enum : uint32_t { MODEL_BONES = 0x84, MODEL_PLACE = 0xf0 };
};

// 0x5c0200
void __thiscall seat_place(uint8_t *self, Matrix4 *to, bool is_model) {
    g_repeats_zk++;
    static constexpr Orders4 ORDERS = {{"1203", "3012", "3012", "3012"}, {"3012", "0312", "0312", "0312"}, {"3012", "0312", "0312", "0312"}, {"3012", "0312", "0312", "0312"}};
    uint8_t *const model = kept_part<0x130b5c8>(self + Seat::MODEL);
    if (!model) {
        *to = NO_TURN;
        return;
    }
    const int32_t bone = field<int32_t>(self, Seat::BONE);
    if (bone < 0 || is_model) {
        *to = field<Matrix4>(model, Seat::MODEL_PLACE);
        return;
    }
    Matrix4 its_bone;
    ask(field<uint8_t *>(model, Seat::MODEL_BONES) + 8, 8, &its_bone, bone);
    *to = multiplied(field<Matrix4>(self, Seat::PLACE), its_bone, ORDERS);
}

// ---- where a named point of a thing is ----------------------------------------------------------------------------------------------------
// A thing has points in two sets, each with things in it that have points of their own.
struct Bones { uint32_t unknown[6]; const Matrix4 *places; };
struct PointSet {
    enum Kind : uint32_t { ITS_START = 2, ITS_END = 3 };
    struct Point { Matrix4 start, end; uint32_t unknown; const uint32_t *bone; };
    uint32_t unknown[4];
    uint8_t count, rest[3];   // (of the things of the first kind; those of the second, as many as the thing says, come after them)
    void **things;
    const Point *point;
};
static_assert(__builtin_offsetof(PointSet, point) == 0x18 && __builtin_offsetof(PointSet::Point, bone) == 0x84);

// 0x7bf550
bool __thiscall point_place(uint8_t *self, Matrix4 *to, uint32_t kind, uint8_t which, uint32_t with, const Bones *bones, const Matrix4 *by, bool is_first) {
    g_repeats_zk++;
    static constexpr Orders4 START = {{"3021", "2103", "1032", "1302"}, {"1320", "3210", "3201", "0321"}, {"1320", "3210", "3201", "0321"}, {"1320", "3210", "3201", "0321"}},
                             END = {{"3021", "2130", "1302", "1320"}, {"0132", "3210", "3201", "0321"}, {"0132", "3210", "3201", "0321"}, {"0132", "3210", "3201", "0321"}},
                             ON = {{"0132", "2130", "3021", "2103"}, {"0132", "2013", "3201", "2103"}, {"0132", "2013", "3201", "2103"}, {"0132", "2013", "3201", "2103"}};
    const PointSet &its = *(const PointSet *)(self + (is_first ? 0x38 : 0x1c));
    if (const PointSet::Point *const point = its.point; point && (kind == PointSet::ITS_START || kind == PointSet::ITS_END)) {
        const Matrix4 &bone = bones->places[*point->bone];
        *to = kind == PointSet::ITS_START ? multiplied(point->start, bone, START) : multiplied(point->end, bone, END);
        return true;
    }
    const auto found_in = [&](void *thing) {
        if (!tell<uint8_t>(0xbbe5c0, thing, to, kind, (uint32_t)which, with)) return false;
        *to = multiplied(*to, *by, ON);
        return true;
    };
    for (uint8_t i = 0; i < its.count; i++)
        if (found_in(its.things[i])) return true;
    for (uint8_t i = 0; i < self[0xf]; i++) {
        void *const thing = its.things[its.count + i];
        if (thing && found_in(thing)) return true;
    }
    return false;
}

// ---- the quadtree of what is on the ground ------------------------------------------------------------------------------------------------
// Each square has the box around what it holds itself (up to four things) and the four squares under it.
struct GroundTree {
    struct Box { float low[4], high[4]; };
    struct Thing { uint32_t unknown[12]; Box box; };
    struct Square { Thing *things[4]; Box box; int32_t count, unknown[3]; };
    static_assert(sizeof(Square) == 0x40);
    struct Level { int32_t wide, unknown; Square *squares; };
    enum : uint32_t { LEVELS = 0x390, LEVEL_COUNT = 0x394 };
    uint8_t *const self;

    const Level &level(int32_t i) const { return *field<const Level *const *>(self, LEVELS)[i]; }
    Square &square(int32_t i, int32_t x, int32_t y) const { return level(i).squares[level(i).wide * y + x]; }
    static void takes_in(Box &box, const Box &other) {
        for (int i = 0; i < 3; i++)
            if (other.low[i] < box.low[i]) box.low[i] = other.low[i];
        for (int i = 0; i < 3; i++)
            if (other.high[i] > box.high[i]) box.high[i] = other.high[i];
    }
    void with_those_under(int32_t i, int32_t x, int32_t y) const {
        if (i < 1) return;
        Box &box = square(i, x, y).box;
        const Square *const under = &level(i - 1).squares[(level(i - 1).wide * y + x) * 2], *const next = under + level(i - 1).wide;
        const Square *const four[] = {under, under + 1, next, next + 1};
        for (const Square *one : four) takes_in(box, one->box);
    }
    static bool one_less(Square &square) {   // (is there any left?)
        constexpr float NONE = 1e9f;
        square.count--;
        for (int i = 0; i < 3; i++) square.box.low[i] = NONE, square.box.high[i] = -NONE;
        if (square.count <= 0) return false;
        for (const Thing *thing : square.things)
            if (thing) takes_in(square.box, thing->box);
        return true;
    }
};

// 0x88f4f0
void __thiscall square_with_those_under(uint8_t *self, int32_t level, int32_t x, int32_t y) {
    g_repeats_zk++;
    GroundTree{self}.with_those_under(level, x, y);
}

// 0x891100
void __thiscall thing_gone_from_square(uint8_t *self, int32_t level, int32_t x, int32_t y, uint32_t) {
    g_repeats_zk++;
    const GroundTree tree{self};
    tree.one_less(tree.square(level, x, y));
    tell(0x88f4f0, self, level, x, y);
    while (++level < field<int32_t>(self, GroundTree::LEVEL_COUNT)) {
        x >>= 1, y >>= 1;
        if (tree.one_less(tree.square(level, x, y))) tell(0x88f4f0, self, level, x, y);
    }
}

// ---- pictures on what is seen -------------------------------------------------------------------------------------------------------------
struct Sheet {   // a picture of so many by so many, each so large
    uint32_t unknown;
    uint8_t wide, high, rest[6];
    float from[2], size[2];
};
static_assert(__builtin_offsetof(Sheet, size) == 0x14);
void *device() { return at<void *>(0x13d0db8); }
void scaled(Matrix4 &to, const float *from, const float (&by)[2]) { ((void(__fastcall *)(Matrix4 *, const float *, const float *))0x4668d0)(&to, from, by); }

// 0x8bdf80: from where one looks to a place on the sheet, upside down as pictures are.
Matrix4 *__thiscall seen_to_sheet(const Sheet *self, Matrix4 *to) {
    g_repeats_zk++;
    static constexpr Orders4 ORDERS = {{"3210", "3120", "3210", "3210"}, {"3210", "1032", "3210", "3210"}, {"3210", "1032", "3210", "3210"}, {"3210", "1032", "3210", "3210"}};
    Matrix4 view = *ask<const Matrix4 *>(device(), 0xb4, 1u), sheet;
    of(0xc1fc30, &view);   // (the other way round)
    const float by[2] = {kept(1.0f / ((Exact)self->wide * self->size[0])), kept(1.0f / ((Exact)self->high * self->size[1]))};
    scaled(sheet, self->from, by);
    sheet.m[2][1] *= -1.0f;
    sheet.m[3][1] = 1.0f - sheet.m[3][1];
    *to = multiplied(view, sheet, ORDERS);
    return to;
}

// 0x447740: the ground's two pictures (its colours and its light) placed for what is drawn next, a little nearer than usual meanwhile.
struct NearerNow {   // (how near what is drawn is taken to be, in the camera)
    static constexpr uint32_t CAMERA = 0x1400160, SHARE = 0x14002fc, CHANGED = 0x1400304, PLACE = 0x1400240, TURN = 0x1400280;
    static void is(float share) {
        at<float>(SHARE) = share;
        at<uint16_t>(CHANGED) |= 1;
        of(0xcd75c0, (void *)CAMERA);
    }
    static uint32_t placed(void *to) { return ask(to, 0xb8, 2u, (const void *)PLACE); }
};
struct GroundPainter { uint32_t unknown; int32_t across; uint32_t colour, more, kind; };

uint32_t __thiscall ground_pictures(const GroundPainter *self) {
    g_repeats_zk++;
    void *const to = device();
    uint8_t *const all = singleton<uint8_t *>(0x40a090);
    if (!(all[0x2c] & 1)) of(0x800860, all);
    Sheet *const sheet = field<Sheet *>(all, 0x54);
    NearerNow::is(0.01f);
    NearerNow::placed(to);
    // (of the camera's turn, its rows are used as those of a flat picture's: the third the one that moves it)
    Matrix4 turn;
    static constexpr struct { uint32_t from; float last; } ROWS[4] = {{0, 0}, {0x10, 0}, {0x20, 0}, {0x40, 1}};
    for (int r = 0; r < 4; r++) {
        const float *const its = &at<const float>(NearerNow::TURN + ROWS[r].from);
        for (int c = 0; c < 3; c++) turn.m[r][c] = its[c];
        turn.m[r][3] = ROWS[r].last;
    }
    static constexpr Orders4 COLOURS = {{"2103", "0213", "0213", "0213"}, {"0213", "2103", "2103", "2103"}, {"0213", "2103", "2103", "2103"}, {"0213", "2103", "2103", "2103"}},
                             LIGHT = {{"0213", "0213", "0213", "0213"}, {"2103", "2103", "2103", "2103"}, {"2103", "2103", "2103", "2103"}, {"2103", "2103", "2103", "2103"}};
    Matrix4 colours, light;
    const float one[2] = {kept(1.0f / (Exact)sheet->size[0]), kept(1.0f / (Exact)sheet->size[1])};
    scaled(colours, sheet->from, one);
    colours = multiplied(turn, colours, COLOURS);
    const float across[2] = {kept(1.0f / ((Exact)self->across * sheet->size[0])), kept(1.0f / ((Exact)self->across * sheet->size[1]))};
    scaled(light, sheet->from, across);
    light = multiplied(turn, light, LIGHT);
    struct Place { uint8_t constant, which; uint16_t unknown; };
    const auto given = [](uint32_t which, const Matrix4 &place) { tell(0x4377e0, field<void *>(at<void *>(0x1103c58), which), Place{0x1c, 0, 0}, &place); };
    given(0x310, colours);
    given(0x314, light);
    struct { uint32_t words[3]; } paint;
    const uint32_t more = self->more, colour = self->colour;
    const char usual = 0;
    const char *const u = &usual;
    void *const its_paint = tell<void *>(0x447610, &paint, &more, &colour, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    ask(to, 0xb0, self->kind, its_paint);
    ask(sheet, 0x28, 0u, 0u, (uint32_t)(uint8_t)(sheet->wide - 1), (uint32_t)(uint8_t)(sheet->high - 1), 0u);
    NearerNow::is(0);
    return NearerNow::placed(to);
}

// ---- a box turned any way -----------------------------------------------------------------------------------------------------------------
struct TurnedBox {
    float middle[4], half[4];
    float axis[3][4];
    enum Rounded : uint8_t { X = 1, Y = 2, Z = 4, XY = 8, XYZ = 16 };   // what of a sum is rounded on its way: each axis's share, those of two, of three

    void corner(uint32_t which, float (&to)[3]) const {   // (which: bit by bit, the far end of each axis)
        static constexpr uint8_t HOW[8][3] = {{Y | Z | XY, Y | Z | XY | XYZ, X | Z | XYZ}, {Z | XY | XYZ, X | Z | XYZ, X | Y | XY}, {Z | XY | XYZ, X | Z | XYZ, X | Y | XY}, {XY, X | Z | XY, 31},
                                              {Y | Z | XY, Y | Z | XY | XYZ, X | Z | XYZ}, {XY, X | Z | XY, 31}, {XY, X | Z | XY, 31}, {XY | XYZ, X, X | Y | Z | XY}};
        const auto as = [](Exact v, bool is_rounded) -> Exact { return is_rounded ? (Exact)kept(v) : v; };
        for (int c = 0; c < 3; c++) {
            const uint8_t how = HOW[which][c];
            Exact share[3];
            for (int a = 0; a < 3; a++) share[a] = as((Exact)(which >> a & 1 ? half[a] : -half[a]) * axis[a][c], how >> a & 1);
            const Exact two = as(share[0] + share[1], how & XY);
            to[c] = kept(as(two + share[2], how & XYZ) + middle[c]);
        }
    }
};

// 0x9183b0: its twelve edges, each a line.
void __fastcall box_drawn(const TurnedBox *self) {
    g_repeats_zk++;
    static constexpr uint8_t EDGES[][2] = {{6, 7}, {7, 5}, {5, 4}, {4, 6}, {2, 3}, {3, 1}, {1, 0}, {0, 2}, {6, 2}, {7, 3}, {5, 1}, {4, 0}};
    for (const auto &edge : EDGES) {
        float ends[2][3];
        for (int i = 0; i < 2; i++) self->corner(edge[i], ends[i]);
        tell(0x481620, singleton(0x481560), (const float *)ends[0], (const float *)ends[1], 0xffffffffu, 0xffffffffu);
    }
}

// 0x9177b0: is a point in it (or as good as)?
bool __thiscall box_has(const TurnedBox *self, const float *point) {
    g_repeats_zk++;
    // how far the point is past each side, the sum in the game's order: x y z of the point, X Y Z of the side's middle
    static constexpr const char *PAST[] = {"ZYyxXz", "ZYyXzx", "yXzxZY", "XyzxZY", "yzxXZY", "yzxXZY"};
    constexpr float AS_GOOD_AS = 0.0001f;
    for (int side = 0; side < 6; side++) {
        const int a = side / 2;
        const bool is_near = side == 0 || side == 3 || side == 5;
        float out[3], middle[3];
        for (int c = 0; c < 3; c++) {
            out[c] = is_near ? -self->axis[a][c] : self->axis[a][c];
            const Exact by = (Exact)(is_near ? -self->half[a] : self->half[a]) * self->axis[a][c];
            middle[c] = kept((side == 5 && c == 0 ? by : (Exact)kept(by)) + self->middle[c]);
        }
        Exact past = 0;
        for (const char *p = PAST[side]; *p; p++) past += *p >= 'x' ? (Exact)out[*p - 'x'] * point[*p - 'x'] : (Exact)-out[*p - 'X'] * middle[*p - 'X'];
        if (past > AS_GOOD_AS) return false;
    }
    return true;
}

// ---- does something fit on its square, beside its neighbours? -----------------------------------------------------------------------------
struct Grid {
    struct Square { uint32_t unknown; uint8_t *lower; uint32_t more[5]; uint8_t *upper; uint32_t rest[4]; };
    static_assert(sizeof(Square) == 0x30);
    uint32_t unknown[6];
    uint8_t wide, high, more[2];
    Square *squares;
    uint32_t more_unknown;
    uint8_t **all;
    uint32_t end, unknown_2c[2], begin, unknown_38;
    int32_t first, last;

    bool any_there() const {
        if (end == begin) return false;
        bool is_any = false;
        for (uint8_t **one = all + first; one < all + last; one++)
            if (*one && field(*one, 0x38)) is_any = true;
        return is_any;
    }
};
static_assert(__builtin_offsetof(Grid, first) == 0x3c);
struct Fitting {
    const Grid &grid;
    const float *const now, *const wanted;   // (how high each corner is and would be: x less or more, then z less or more)

    static bool is_solid(void *thing) { return of<uint8_t>(0x90c240, thing) != 0; }
    bool hits(uint8_t *thing, uint32_t corners) const {   // (corners: a bit for each that touches the thing's square)
        if (!thing || !is_solid(thing)) return false;
        const float top = kept((Exact)field<float>(thing, 0x30) + 1.0f);
        for (int i = 0; i < 4; i++)
            if (corners >> i & 1 && wanted[i] < top && (!now || (Exact)now[i] + 0.01f > wanted[i])) return true;
        return false;
    }
    bool hits_at(int32_t x, int32_t y, uint32_t corners) const {
        const Grid::Square &square = grid.squares[grid.wide * y + x];
        uint8_t *const upper = square.upper;
        return hits(square.lower, corners) || hits(upper, corners);
    }
};

// 0x945ae0
bool __thiscall fits_on_square(const Grid *self, uint8_t x, uint8_t y, const float *now, const float *wanted) {
    g_repeats_zk++;
    if (!self->any_there()) return true;
    const Grid::Square &own = self->squares[self->wide * y + x];
    uint8_t *const upper = own.upper;
    if ((own.lower && Fitting::is_solid(own.lower)) || (upper && Fitting::is_solid(upper))) return false;
    const Fitting its{*self, now, wanted};
    struct Beside { int8_t x, y; uint8_t corners; };
    static constexpr Beside BESIDE[] = {{-1, 0, 5}, {1, 0, 10}, {0, -1, 3}, {0, 1, 12}, {-1, -1, 1}, {1, -1, 2}, {-1, 1, 4}, {1, 1, 8}};
    for (const Beside &one : BESIDE) {
        const int32_t at_x = x + one.x, at_y = y + one.y;
        if (at_x < 0 || at_y < 0 || (one.x > 0 && at_x >= self->wide) || (one.y > 0 && at_y >= self->high)) continue;
        if (its.hits_at(at_x, at_y, one.corners)) return false;
    }
    return true;
}

// ---- what hangs from a cable ---------------------------------------------------------------------------------------------------------------
// Its place is where the cable is so far along, leaning as the cable does and swung by how far it has gone.
struct Hanging {
    enum : uint32_t { MODEL = 0x104, WAY = 0x134, ALONG = 0x138, IS_BACK = 0x13c, PLACE = 0x20 };
    struct Vec { float x, y, z, unused; };
    struct Turn { Vec row[3]; };
    static constexpr float UNUSED = 3.4028234663852886e+38f;
    static const float &size() { return at<const float>(0x10ee30c); }

    static uint8_t *seen(uint8_t *self) {
        void *const one = of<void *>(0x4d1840, self);
        return one ? of<uint8_t *>(0x783be0, of<void *>(0x7caea0, one)) : nullptr;
    }
    static Turn no_turn() { return {{{0, 0, 0, UNUSED}, {0, 0, 0, UNUSED}, {0, 0, 0, UNUSED}}}; }
};

// 0x4e7590
void __fastcall hanging_placed(uint8_t *self) {
    g_repeats_zk++;
    uint8_t *const seen = Hanging::seen(self);
    if (!field(self, Hanging::WAY) || !kept_part<0x12f5608>(self + Hanging::MODEL) || !seen) return;
    const bool &is_back = field<bool>(self, Hanging::IS_BACK);
    const float &gone = field<float>(self, Hanging::ALONG);
    uint8_t *const way = field<uint8_t *>(self, Hanging::WAY);
    const float along = is_back ? kept((Exact)field<float>(way, 0xc) - gone) : gone;
    Hanging::Vec at = {0, 0, 0, Hanging::UNUSED}, ahead = at;
    if (!tell<uint8_t>(0xbcc740, way, along, &at, &ahead, 0u, 0u)) return;
    if (is_back) ahead.x = -ahead.x, ahead.y = -ahead.y, ahead.z = -ahead.z;
    at.y = kept((Exact)at.y + Hanging::size());
    Hanging::Turn leaning = Hanging::no_turn(), swung = Hanging::no_turn();
    const Hanging::Vec up = {0, 1, 0, 0};
    tell(0xbed6e0, &leaning, &up, &ahead);
    const Hanging::Vec angles = {kept((Exact)gone / Hanging::size()), 0, 0, 0};
    tell(0xbee460, &swung, &angles);
    uint8_t *const model = kept_part<0x130b5c8>(kept_part<0x12f5608>(self + Hanging::MODEL) + 0x98);
    const Matrix4 its = field<Matrix4>(model, 0xf0);
    // the two turns, then the model's own place
    const auto order = [](int c) { return c ? "210" : "021"; };
    const auto turn = [](const Hanging::Turn &t, int r, int c) { return (Exact)(&t.row[r].x)[c]; };
    float both[4][3];
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) {
            const char *const o = order(c);
            const auto share = [&](int k) { return turn(swung, r, k) * turn(leaning, k, c); };
            both[r][c] = kept((share(o[0] - '0') + share(o[1] - '0')) + share(o[2] - '0'));
        }
    both[3][0] = at.x, both[3][1] = at.y, both[3][2] = at.z;
    Matrix4 place;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) place.m[r][c] = kept(row_by(both[r], its, c, order(c)) + (Exact)its.m[3][c] * (r == 3 ? 1.0f : 0.0f));
    field<Matrix4>(seen, Hanging::PLACE) = place;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5c0200[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZK::SeatPlace", 0x5c0200, first_0x5c0200, (&seat_place), &g_repeats_zk);
static const uint8_t first_0x7bf550[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x8a, 0x45, 0x20, 0x84, 0xc0};
REWRITE("RepeatsZK::PointPlace", 0x7bf550, first_0x7bf550, (&point_place), &g_repeats_zk);
static const uint8_t first_0x88f4f0[] = {0x8b, 0x54, 0x24, 0x04, 0x55, 0x8d, 0x6a, 0xff, 0x85, 0xed, 0x0f, 0x8c, 0x17, 0x02};
REWRITE("RepeatsZK::SquareWithUnder", 0x88f4f0, first_0x88f4f0, (&square_with_those_under), &g_repeats_zk);
static const uint8_t first_0x891100[] = {0x53, 0x8b, 0x5c, 0x24, 0x0c, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0x90, 0x03, 0x00, 0x00};
REWRITE("RepeatsZK::ThingGoneFromSquare", 0x891100, first_0x891100, (&thing_gone_from_square), &g_repeats_zk);
static const uint8_t first_0x8bdf80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xec, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZK::SeenToSheet", 0x8bdf80, first_0x8bdf80, (&seen_to_sheet), &g_repeats_zk);
static const uint8_t first_0x447740[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x54, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZK::GroundPictures", 0x447740, first_0x447740, (&ground_pictures), &g_repeats_zk);
static const uint8_t first_0x9183b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x6c, 0x56, 0x8b, 0xf1, 0x8b, 0x56};
REWRITE("RepeatsZK::BoxDrawn", 0x9183b0, first_0x9183b0, (&box_drawn), &g_repeats_zk);
static const uint8_t first_0x9177b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xec, 0x01, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZK::BoxHas", 0x9177b0, first_0x9177b0, (&box_has), &g_repeats_zk);
static const uint8_t first_0x945ae0[] = {0x83, 0xec, 0x0c, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x28, 0x8b, 0x4e, 0x34, 0x32};
REWRITE("RepeatsZK::FitsOnSquare", 0x945ae0, first_0x945ae0, (&fits_on_square), &g_repeats_zk);
static const uint8_t first_0x4e7590[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x54, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZK::HangingPlaced", 0x4e7590, first_0x4e7590, (&hanging_placed), &g_repeats_zk);
