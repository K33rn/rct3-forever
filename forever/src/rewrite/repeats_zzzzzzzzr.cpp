// All bodies made of points moved on by one step: held together, off one another, off the land and what stands on it, and kept inside their world
// (tested by tools/equiv/tests/repeats_zzzzzzzzr.inc).
#include "ways_there.h"
#include "bodies_apart.h"

namespace {

volatile long g_repeats_zzzzzzzzr;

const float STEP = 0.0166666675f;
struct Spring {
    Node *one, *other;
    float length, unknown;
    uint8_t only_pulls, unknown_two[0xb];
    float stiff;

    void eased() const {
        const Point away = {kept((Exact)other->at.x - one->at.x), kept((Exact)other->at.y - one->at.y), kept((Exact)other->at.z - one->at.z)};
        const float is_long = kept(root(squared<XZ_Y>((Exact)away.x, (Exact)away.y, (Exact)away.z)));
        const Exact over = (Exact)is_long - length;
        if (only_pulls ? !(is_long > length) : !(__builtin_fabsl(over) / length > 0.00100000005f)) return;
        const Exact by = over * stiff / is_long, x = away.x * by;
        const float y = kept(away.y * by), z = kept(away.z * by);
        const auto moved = [](float &its, Exact more) { its = kept(its + more); };
        const Exact first = one->heaviness;
        moved(one->at.x, first * x), moved(one->at.y, kept(first * y)), moved(one->at.z, kept(first * z));
        const Exact second = other->heaviness;
        moved(other->at.x, -(second * x)), moved(other->at.y, -(second * y)), moved(other->at.z, -(Exact)kept(second * z));
    }
};
static_assert(__builtin_offsetof(Spring, only_pulls) == 0x10 && __builtin_offsetof(Spring, stiff) == 0x1c);
struct Springs {
    const Spring *const *all;
    int32_t count;
    uint32_t unknown;
};
struct World {
    uint8_t unknown[0x20];
    float low[4], high[4];
    Node **nodes;
    uint32_t unknown_two;
    int32_t node_count;
    const Springs *springs;
    int32_t spring_count;
    void **others;
    uint32_t unknown_three;
    int32_t other_count;
    uint32_t unknown_four[3];
    Body **bodies;
    uint32_t unknown_five;
    int32_t body_count;

    void held_together();
    void bodies_kept_apart();
    void off_what_it_meets(Body &body) {
        float deepest;
        tell(body.flags >> 8 & 1 ? 0xa73df0 : 0xa72f80, this, &body, &deepest);
    }
    void swept(Body &body);
    void moved(Body &body, const uint8_t *grid, int32_t wide, int32_t deep);
    void kept_inside(Node &node);
    void now();
};
static_assert(__builtin_offsetof(World, nodes) == 0x40 && __builtin_offsetof(World, springs) == 0x4c && __builtin_offsetof(World, other_count) == 0x5c && __builtin_offsetof(World, bodies) == 0x6c && __builtin_offsetof(World, body_count) == 0x74);
enum Is : uint32_t { AT_REST = 0x800, IS_ALONE = 0x2000, IS_SWEPT = 0x200, IS_QUIET = 0x400, IS_LOW = 0x1000, IS_IN = 4, IS_UNDER = 8, IS_NEW = 1 };
float &of_body(Body &body, uint32_t at) { return field<float>(&body, at); }
uint32_t its_own(const Body &body, uint32_t at) { return field((void *)&body, at); }
enum : uint32_t { NOT_WITH = 0x1c, NOT_WITH_EITHER = 0x20, OF_GROUP = 0x24, IN_AIR = 0x30, IN_WATER = 0x34, PUSHED_FOR = 0x38, RESTED_FOR = 0x40, IS_UNHEARD = 0xa2, DRAG = 0x30 };

// later rounds leave out the first of them, so that the last are held best
void World::held_together() {
    for (int32_t round = 0; round < spring_count; round++)
        for (int32_t i = round; i < spring_count; i++)
            for (int32_t k = 0; k < springs[i].count; k++) springs[i].all[k]->eased();
}
bool may_meet(const Body &one, const Body &other) {
    const auto leaves_out = [](const Body &body, const Body &from) { return its_own(body, NOT_WITH) == (uint32_t)(uintptr_t)&from || its_own(body, NOT_WITH_EITHER) == (uint32_t)(uintptr_t)&from; };
    return !(other.flags & IS_ALONE) && !leaves_out(one, other) && !leaves_out(other, one) && !(its_own(one, OF_GROUP) && its_own(one, OF_GROUP) == its_own(other, OF_GROUP));
}
void World::bodies_kept_apart() {
    for (int32_t i = 0; i < body_count; i++) bodies[i]->is_moved = true;
    for (int32_t i = 0; i < body_count - 1; i++) {
        Body *const one = bodies[i];
        if (one->flags & IS_ALONE) continue;
        for (int32_t k = i + 1; k < body_count; k++)
            if (may_meet(*one, *bodies[k])) tell(0xa705b0, this, one, bodies[k]);
    }
}

// ---- what a body runs into ----
enum : uint32_t { FACES = 0x1342a00, FACE_COUNT = 0x13429e8 };
int32_t &face_count() { return at<int32_t>(FACE_COUNT); }
void face_added(const Point &a, const Point &b, const Point &c) {
    Face &face = ((Face *)FACES)[face_count()++];
    (Point &)face.corners[0] = a, (Point &)face.corners[1] = b, (Point &)face.corners[2] = c;
    face.ways = Face::AS_IT_IS;
}
// the step there is from a square to the next along their edge: where that crosses over it is two triangles, one up and one down
void step_added(const Point &a, const Point &b, float next_a, float next_b) {
    const Point over_a = {a.x, next_a, a.z}, over_b = {b.x, next_b, b.z};
    const bool is_higher = next_a > a.y, is_higher_too = next_b > b.y;
    if (is_higher && is_higher_too) face_added(b, over_b, a), face_added(a, over_b, over_a);
    else if (!is_higher && !is_higher_too) face_added(over_a, a, over_b), face_added(over_b, a, b);
    else {
        const Exact rises = (Exact)b.y - a.y, there = ((Exact)next_a - a.y) / (rises - ((Exact)next_b - next_a));
        const Point cross = {kept((Exact)a.x + kept(there * kept((Exact)b.x - a.x))), kept(a.y + there * rises), kept((Exact)a.z + kept(there * ((Exact)b.z - a.z)))};
        face_added(a, cross, over_a), face_added(over_b, cross, b);
    }
}
struct LandSquare {
    float heights[4];
    uint8_t unknown[3], is_joined, unknown_two[4];
    enum : uint8_t { TO_THE_NEXT = 2, TO_THE_ONE_BELOW = 8 };
};
static_assert(sizeof(LandSquare) == 0x18);
struct Squares { int32_t left, top, right, bottom; };
int32_t square_of(float place, float start, float size) { return whole(kept(below(kept(((Exact)place - start) / size)))); }
void land_added(const Body &body, const uint8_t *grid, const Squares &under) {
    enum : uint32_t { SQUARES_AT = 0x24, CORNERS = 0x2c };
    const LandSquare *const squares = *(const LandSquare *const *)(grid + SQUARES_AT);
    const auto square = [&](int32_t column, int32_t row) -> const LandSquare & { return squares[(uint8_t)row * grid[ACROSS] + (uint8_t)column]; };
    const float low = body.low[1], high = body.high[1];
    for (int32_t row = under.top; row <= under.bottom; row++)
        for (int32_t column = under.left; column <= under.right; column++) {
            Plane corners[4];
            ask((void *)grid, CORNERS, corners, column, row);
            const Point *const at[4] = {(const Point *)&corners[0], (const Point *)&corners[1], (const Point *)&corners[2], (const Point *)&corners[3]};
            bool is_over = false, is_below = false;
            for (const Point *one : at) is_over |= one->y > low, is_below |= high > one->y;
            if (is_over && is_below) face_added(*at[0], *at[2], *at[1]), face_added(*at[1], *at[2], *at[3]);
            if (column < under.right && !(square(column, row).is_joined & LandSquare::TO_THE_NEXT)) {
                const LandSquare &next = square(column + 1, row);
                step_added(*at[1], *at[3], next.heights[0], next.heights[2]);
            }
            if (row < under.bottom && !(square(column, row).is_joined & LandSquare::TO_THE_ONE_BELOW)) {
                const LandSquare &next = square(column, row + 1);
                step_added(*at[3], *at[2], next.heights[1], next.heights[0]);
            }
        }
}
void *water_there() {
    enum : uint32_t { WATER = 0x133a270 };
    if (!at(WATER)) {
        made_new(0x178, 0x947720, 0u, 0u, 0u);
        made_known(at<void *>(WATER));
    }
    return at<void *>(WATER);
}
// whether it is in water, on the land or along a line of pieces; it is held back otherwise there
void wetted(Body &body, const Squares &under) {
    enum : uint32_t { PIECES = 0x13cdfe4, HAS_BANKS = 0x120, HEIGHT = 0x134 };
    const bool was_in = body.flags & IS_IN;
    body.flags &= ~(uint32_t)IS_IN;
    const int32_t column = (under.right + under.left) >> 1, row = (under.top + under.bottom) >> 1;
    uint32_t which;
    float level;
    if (tell<uint8_t>(0x93da00, water_there(), column, row, &which, &level)) {
        const uint8_t *const grid = grid_there();
        const float *const heights = (*(const LandSquare *const *)(grid + 0x24))[(uint8_t)row * grid[ACROSS] + column].heights;
        float lowest = heights[0];
        for (int k = 1; k < 4; k++)
            if (lowest > heights[k]) lowest = heights[k];
        if (body.high[1] < level && body.high[1] > lowest) body.flags |= IS_IN;
    }
    body.flags &= ~(uint32_t)IS_UNDER;
    if (void *const piece = tell<void *>(0xa9f170, at<void *>(PIECES), &body.middle)) {
        const Exact height = field<int32_t>(piece, HEIGHT);
        if (field(piece, HAS_BANKS)) {
            if (body.low[1] < height) body.flags |= IS_UNDER;
        } else if (body.middle.y < height - (body.flags & IS_LOW ? 0.300000012f : 0.0f)) body.flags |= IS_IN | IS_UNDER;
    }
    const bool is_in = body.flags & IS_IN;
    if (is_in == was_in) return;
    const float drag = of_body(body, is_in ? IN_WATER : IN_AIR);
    for (int32_t i = 0; i < body.node_count; i++) field<float>(body.nodes[i], DRAG) = drag;
}

// whoever is in its way is told, and where it will be before they can step aside
struct Pushed {
    enum : uint32_t { MOST = 0x40, TABLE = 0xf8f97c };
    uint32_t table = TABLE, unknown[MOST], many = 0;
    uint8_t is_full = 0;
};
static_assert(__builtin_offsetof(Pushed, many) == 0x104);
void people_warned(const Body &body) {
    enum : uint32_t { IS_LOUD = 0x10f20f1, IS_WARNED = 0x13429ec, FROM = 0x10f2120 };
    const int32_t count = body.node_count;
    Vector now = {0, 0, 0}, before = {0, 0, 0};
    for (int32_t i = 0; i < count; i++) {
        const Node &node = *body.nodes[i];
        now = {now.x + node.at.x, now.y + node.at.y, now.z + node.at.z}, before = {before.x + node.was.x, before.y + node.was.y, before.z + node.was.z};
    }
    const float share = kept(1.0f / (Exact)count), x = kept(now.x * share);
    const Exact y = now.y * share, z = (Exact)kept(now.z) * share;
    Point low = {body.low[0], body.low[1], body.low[2]}, high = {body.high[0], body.high[1], body.high[2]};
    const auto reaches = [](float &its_low, float &its_high, Exact ahead) {
        float &its = ahead < 0 ? its_low : its_high;
        its = kept(ahead + its);
    };
    const float ahead_x = kept(((Exact)x - (Exact)kept(before.x) * share) * 10.0f), ahead_z = kept((Exact)kept(z - (Exact)kept(before.z) * share) * 10.0f);
    reaches(low.x, high.x, ahead_x), reaches(low.y, high.y, (y - (Exact)kept(before.y) * share) * 10.0f), reaches(low.z, high.z, ahead_z);
    at<Point>(FROM) = {x, kept(y), kept(z)};
    at<uint8_t>(IS_LOUD) = !(body.flags & IS_QUIET), at<uint8_t>(IS_WARNED) = 1;
    if (field<uint8_t>((void *)&body, IS_UNHEARD)) return;
    if (!at(PEOPLE)) made_new(0xe4, 0x7b6180, 0u);
    Pushed pushed;
    tell(0x7bb4d0, at<void *>(PEOPLE), &low, &high, &pushed);
}
struct Around {   // what stands near it, each told to add its faces
    enum : int32_t { MOST = 0x10 };
    uint32_t table, unknown[9], room[MOST], told;

    Around() {
        enum : uint32_t { TABLE = 0xf2dd6c, FACES_ADDED = 0xa68080 };
        const uint32_t with[2] = {0, 0}, without[2] = {~0u, ~0u};
        tell(0x488290, this, (int32_t)MOST, room, with, without);
        table = TABLE, told = FACES_ADDED;
    }
    Around(const Around &) = delete;
    ~Around() { of(0x4882d0, this); }
};
static_assert(__builtin_offsetof(Around, room) == 0x28 && __builtin_offsetof(Around, told) == 0x68);
// one that goes fast is moved a quarter of its reach at a time, so that it does not pass through what is in its way
void World::swept(Body &body) {
    Vector sum = {0, 0, 0};
    for (int32_t i = 0; i < body.node_count; i++) {
        const Point &was = body.nodes[i]->was;
        sum = {sum.x + was.x, sum.y + was.y, sum.z + was.z};
    }
    const Exact share = 1.0f / (Exact)body.node_count;
    const float rounded_share = kept(share);
    const Exact x = (Exact)body.middle.x - kept(share * sum.x), y = body.middle.y - sum.y * rounded_share, z = body.middle.z - (Exact)kept(sum.z) * rounded_share;
    const float distance = kept(root(squared<XY_Z>(x, y, z))), step = kept((Exact)body.reach * 0.25f);
    if (!(distance > step)) return off_what_it_meets(body);

    enum : int32_t { MOST = 0x40 };
    Point from[MOST], way[MOST];
    for (int32_t i = 0; i < body.node_count; i++) {
        const Node &node = *body.nodes[i];
        const Exact by = (Exact)step / distance;
        from[i] = node.was;
        way[i] = {kept((Exact)kept((Exact)node.at.x - node.was.x) * by), kept((Exact)kept((Exact)node.at.y - node.was.y) * by), kept(((Exact)node.at.z - node.was.z) * by)};
    }
    const float per_step = kept(1.0f / (Exact)step);
    float there = step;
    for (Exact before = 0;; before = there, there = kept((Exact)there + step)) {
        const bool is_last = !(there < distance);
        if (is_last) there = distance;
        const float part = kept((there - before) * per_step);
        for (int32_t i = 0; i < body.node_count; i++)
            body.nodes[i]->at = {kept((Exact)kept((Exact)part * way[i].x) + from[i].x), kept((Exact)kept((Exact)part * way[i].y) + from[i].y), kept((Exact)part * way[i].z + from[i].z)};
        body.is_moved = true;
        off_what_it_meets(body);
        if (is_last) return;
        for (int32_t i = 0; i < body.node_count; i++) {
            const Point &now = body.nodes[i]->at;
            way[i] = {kept((Exact)now.x - from[i].x), kept((Exact)now.y - from[i].y), kept((Exact)now.z - from[i].z)}, from[i] = now;
        }
    }
}
void World::moved(Body &body, const uint8_t *grid, int32_t wide, int32_t deep) {
    enum : uint32_t { IS_NEWLY_PUSHED = 0x10f20f0, LOW = 0x10f2100, HIGH = 0x10f2110 };
    body.box_found();
    float &rested = of_body(body, RESTED_FOR), &pushed_for = of_body(body, PUSHED_FOR);
    if (tell<uint8_t>(0xa6ef50, &body)) rested = kept((Exact)rested + STEP);
    else {
        rested = 0;
        if (!(body.flags & AT_REST)) people_warned(body);
    }
    face_count() = 0;
    const auto of_grid = [grid](uint32_t which) { return *(const float *)(grid + which); };
    Squares under = {square_of(body.low[0], of_grid(LEFT), of_grid(WIDE)), square_of(body.low[2], of_grid(FRONT), of_grid(DEEP)), square_of(body.high[0], of_grid(LEFT), of_grid(WIDE)),
                     square_of(body.high[2], of_grid(FRONT), of_grid(DEEP))};
    if (under.left < 0) under.left = 0;
    if (under.right >= wide) under.right = wide - 1;
    if (under.top < 0) under.top = 0;
    if (under.bottom >= deep) under.bottom = deep - 1;
    wetted(body, under);
    land_added(body, grid, under);

    const Exact left = (Exact)pushed_for - STEP;
    pushed_for = left > 0 ? kept(left) : 0;
    at<uint8_t>(IS_NEWLY_PUSHED) = !(left > 0);
    at<Point>(LOW) = {body.low[0], body.low[1], body.low[2]}, at<Point>(HIGH) = {body.high[0], body.high[1], body.high[2]};
    Around around;
    tell(0x48c5d0, looker(), body.low, body.high, &around);
    body.flags &= ~(uint32_t)IS_NEW;
    if (face_count() <= 0) return;
    if (body.flags & IS_SWEPT) swept(body);
    else off_what_it_meets(body);
}
// back towards the inside by half of what it is out, and it rubs along the side
void World::kept_inside(Node &node) {
    const Point from = node.at;
    bool is_out = false;
    float *const its = &node.at.x;
    for (int k = 0; k < 3; k++)
        for (int side = 0; side < 2; side++) {
            const float edge = side ? high[k] : low[k];
            if (side ? its[k] > edge : its[k] < edge) its[k] = kept(((Exact)edge - its[k]) * 0.5f + its[k]), is_out = true;
        }
    if (!is_out) return;
    Exact x = (Exact)node.at.x - from.x, y = (Exact)node.at.y - from.y;
    const Exact exact_z = (Exact)node.at.z - from.z;
    float z = kept(exact_z);
    const Exact deep = root((exact_z * z + y * y) + x * x), by = 1.0f / deep;
    // how it went, and how much of that was along the side
    const Exact in_x = by * x;
    const float in_y = kept(y * by), in_z = kept(z * by);
    const Exact went_z = (Exact)from.z - node.was.z;
    const float went_x = kept((Exact)from.x - node.was.x), went_y = kept((Exact)from.y - node.was.y), rounded_z = kept(went_z);
    const float in = kept((went_z * in_z + (Exact)went_y * in_y) + in_x * went_x);
    const Exact slides_z = (Exact)rounded_z - kept((Exact)in_z * in);
    const float slides_x = kept(went_x - in_x * in), slides_y = kept(went_y - (Exact)in_y * in), rounded_slides_z = kept(slides_z);
    const Exact slides = root((slides_z * rounded_slides_z + (Exact)slides_y * slides_y) + (Exact)slides_x * slides_x);
    if (slides > 0) {
        Exact held = deep * 8.0f / slides;
        if (held > 1) held = 1;
        x = x - kept(slides_x * held), y = y - kept(slides_y * held), z = kept(z - held * rounded_slides_z);
    }
    node.at = {kept(x + from.x), kept(y + from.y), kept((Exact)z + from.z)};
}
void World::now() {
    const uint8_t *const grid = grid_there();
    const int32_t wide = grid[ACROSS], deep = grid[ALONG];
    held_together();
    for (int32_t i = 0; i < other_count; i++) ask(others[i], 0);
    bodies_kept_apart();
    for (int32_t i = 0; i < body_count; i++) moved(*bodies[i], grid, wide, deep);
    for (int32_t i = 0; i < node_count; i++)
        if (nodes[i]->heaviness > 0) kept_inside(*nodes[i]);
}
void __fastcall bodies_moved(World *self) {
    g_repeats_zzzzzzzzr++;
    self->now();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa75a00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x31, 0x37, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZR::BodiesMoved", 0xa75a00, first_0xa75a00, (&bodies_moved), &g_repeats_zzzzzzzzr);
