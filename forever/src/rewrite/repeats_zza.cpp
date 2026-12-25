// Things that turn as they go: one that flies after a place, two that change places on an arch, a body that is let go of and falls by itself,
// and a loose piece with its shadow and the box round it.
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zza;

struct Point { float x, y, z; };
struct Turned {   // three rows, and how often it has been used
    float rows[3][4];
    uint32_t uses;
};
Exact arccosine(Exact v) {   // (the game's own, which takes and gives it in the FPU)
    __asm__ volatile("call *%1" : "+t"(v) : "r"((uintptr_t)0xddebc0) : "eax", "ecx", "edx", "memory", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return v;
}
float less_of(float a, float b) { return a > b ? b : a; }    // (a when they cannot be told apart)
float more_of(float a, float b) { return a >= b ? a : b; }
float within(float v, float limit) { return v > 0 ? less_of(limit, v) : more_of(-limit, v); }
Exact squared_by_height_last(Exact x, Exact y, Exact z) { return (x * x + z * z) + y * y; }

struct Ground {   // the park's squares, each in two halves with the heights of its corners
    struct Square { float heights[4], unknown[2]; };
    uint8_t unknown[4], wide, high, unknown_two[6];
    float from[2], size[2], squares_by[2];
    const Square *squares;

    static const Ground &it() {
        uint8_t *const all = singleton<uint8_t *>(0x40a090);
        if (!(all[0x2c] & 1)) of(0x800860, all);
        return *field<const Ground *>(all, 0x54);
    }
    Exact height_at(float x, float z) const {
        const float across = kept(((Exact)x - from[0]) * squares_by[0]), down = kept(((Exact)z - from[1]) * squares_by[1]);
        const float square_x = kept(below(across)), square_z = kept(below(down));
        const int32_t i = whole(square_x), k = whole(square_z);
        if (i < 0 || k < 0 || i >= wide || k >= high) return -32768.0f;
        const float *const its = squares[k * wide + i].heights;
        const Exact dx = (Exact)across - square_x, dz = (Exact)down - square_z, both = dx + dz;
        if (both > 1) return ((both - 1.0f) * its[3] + (1.0f - dx) * its[2]) + (1.0f - dz) * its[1];
        return ((1.0f - both) * its[0] + dx * its[1]) + dz * its[2];
    }
};
static_assert(__builtin_offsetof(Ground, squares) == 0x24 && sizeof(Ground::Square) == 0x18);

// ---- 0xa19e30: one that flies after a place, no faster than it can turn, between the ground and what is over it --------------------------------------------
struct Flier {
    uint8_t unknown[0x80];
    float rows[3][4];
    Point place;
    float one;
    uint8_t unknown_two[0x40];
    float speed, tilts_by;
    uint8_t is_free;
    uint8_t unknown_three[3];
    float close;
};
static_assert(__builtin_offsetof(Flier, place) == 0xb0 && __builtin_offsetof(Flier, speed) == 0x100 && __builtin_offsetof(Flier, close) == 0x10c);

uint8_t __thiscall flies_after(Flier *self, const Point *to, float time, const float *under) {
    g_repeats_zza++;
    Point place = self->place, way = {kept((Exact)to->x - place.x), kept((Exact)to->y - place.y), kept((Exact)to->z - place.z)};
    const Exact length = root(squared_by_height_last(way.x, way.y, way.z)), far_off = length < 0.1f ? (Exact)0.1f : length;
    const float tilt = kept((Exact)time * self->tilts_by), turn = kept((Exact)time * 3.1415927f);
    float step = kept(far_off > 2 ? (Exact)self->speed + self->speed : far_off * self->speed);
    if (!self->is_free) {
        const Exact least = (Exact)self->speed * 0.5f;
        if (step < least) step = kept(least);
    }
    if (far_off <= self->close) return 0;
    if (length == 0) way.z = 1;
    else {
        const Exact by = 1.0f / length;
        way = {kept(way.x * by), kept(way.y * by), kept(way.z * by)};
    }

    const Point ahead = {self->rows[2][0], self->rows[2][1], self->rows[2][2]};
    const float along = kept(((Exact)ahead.x * way.x + (Exact)ahead.z * way.z) + (Exact)ahead.y * way.y);
    const float angle = kept(arccosine(less_of(1, along <= -1 ? -1 : along)));
    if (!(angle <= less_of(turn, tilt))) {
        const Exact x = (Exact)ahead.y * way.z - (Exact)ahead.z * way.y, y = (Exact)ahead.z * way.x - (Exact)way.z * ahead.x;
        const float z = kept((Exact)way.y * ahead.x - (Exact)ahead.y * way.x);
        Point about = {within(kept(x * angle), turn), within(kept(y * angle), tilt), within(kept((Exact)z * angle), turn)};
        const Exact whole_turn = root(((Exact)about.x * about.x + (Exact)about.y * about.y) + (Exact)about.z * about.z);
        way = ahead;
        if (!(whole_turn < 1e-20f)) {
            const float angle_now = kept(whole_turn);
            const Exact by = 1.0f / (Exact)angle_now;
            const float rounded = kept(by);
            about = {kept(by * about.x), kept((Exact)rounded * about.y), kept((Exact)rounded * about.z)};
            Point turned = ahead;
            way = *tell<const Point *>(0xbfb0b0, &turned, &about, angle_now);
        }
    }
    place.x = kept((Exact)way.x * step + place.x), place.y = kept((Exact)way.y * step + place.y), place.z = kept((Exact)kept((Exact)way.z * step) + place.z);

    const Exact most = (Exact)under[12] - self->close;
    if (place.y > most) place.y = kept(most);
    const Exact least = Ground::it().height_at(place.x, place.z) + self->close;
    if (place.y < least) place.y = kept(least);

    Turned now;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) now.rows[r][c] = self->rows[r][c];
    tell(0xbedac0, &now, &now.rows[2], &now.rows[1]);
    now.uses = 0;
    const Point up = {0, 1, 0};
    Point angles;
    tell(0xbedac0, &now, &way, &up);
    now.uses = 0;
    tell(0xbee5b0, &now, &angles);
    Turned to_be;
    tell(0xbee460, &to_be, &angles);
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 4; c++) self->rows[r][c] = c < 3 ? to_be.rows[r][c] : 0;
    self->place = place, self->one = 1;
    return 1;
}

// ---- 0x9ecc50: what goes between two on an arch, back and forth, turned about its way ------------------------------------------------------------------------
struct Between {
    uint32_t table;
    uint8_t *shape;
    uint8_t one[0x1c], other[0x1c];
    float when, turn, turns_by;
    uint32_t unknown;
    Point first;
    uint32_t unknown_two;
    Point second;
};
static_assert(__builtin_offsetof(Between, when) == 0x40 && __builtin_offsetof(Between, second) == 0x60);
void goes_toward(Point &place, const Point &to, float step) {
    const Exact dx = (Exact)to.x - place.x;
    const float dy = kept((Exact)to.y - place.y), dz = kept((Exact)to.z - place.z);
    const Exact length = root(squared_by_height_last(dx, dy, dz));
    if (length <= step) {
        place = to;
        return;
    }
    const float z = kept((Exact)dz * step);
    const Exact by = 1.0f / (Exact)kept(length);
    const float rounded = kept(by);
    place.x = kept((Exact)kept(by * (dx * step)) + place.x);
    place.y = kept((Exact)kept(((Exact)dy * step) * rounded) + place.y);
    place.z = kept((Exact)z * rounded + place.z);
}
void __thiscall goes_between(Between *self, float time) {
    g_repeats_zza++;
    constexpr float HALF_WAY = 0.5f, ALL_ROUND = 6.2831855f;
    const bool was_before = self->when < HALF_WAY;
    const Exact now = (Exact)time * 0.15f + self->when;
    self->when = kept(now);
    if (now > 1.5f) of(0x9ec8b0, self);
    if (self->when >= HALF_WAY && was_before) {
        const int32_t which = (int32_t)singleton<uint32_t>(0x4751e0) % 2;
        self->turns_by = kept((Exact)(which + which - 1) * 3.0f);
    }
    const auto place_of = [](uint8_t *reference) {
        uint8_t *const its = (uint8_t *)ref_interface<MEMBER>(reference);
        return its ? field<Point>(its, 0x80) : Point{0, 0, 0};
    };
    const Point first = place_of(self->one), second = place_of(self->other);
    const float step = kept((Exact)time * 10.0f);
    goes_toward(self->second, second, step);
    goes_toward(self->first, first, step);

    const Exact when = self->when > 1 ? (Exact)1.0f : (Exact)self->when, half = ((1.5f - when) * when) * when, past_half = when - 0.5f;
    const float share = kept(half + half);
    const Exact turn = ((past_half * self->turns_by) * past_half) * time + self->turn;
    self->turn = kept(turn >= ALL_ROUND ? turn - ALL_ROUND : turn);
    if (self->turn < 0) self->turn = kept((Exact)self->turn + ALL_ROUND);
    const Point angles = {0, self->turn, 0};
    Turned round;
    tell(0xbee460, &round, &angles);

    // where it is from the middle of its way: down and to the side by how far it is on the arch
    const Exact rest = 1.0f - (Exact)share;
    const float narrow = at<float>(0x10f1f10);
    const Exact arch = ((share * rest) * 4.0f) * ((Exact)at<float>(0x10f1f14) - narrow) + narrow, aside = (Exact)at<float>(0x10f1f18) * arch, down = -arch;
    const float(&rows)[3][4] = round.rows;
    const float down_x = kept(rows[2][0] * down), down_y = kept(rows[2][1] * down), down_z = kept(rows[2][2] * down);
    const float aside_x = kept(rows[1][0] * aside), aside_y = kept(rows[1][1] * aside);
    const Exact aside_z = aside * rows[1][2];
    const float off_x = kept((Exact)kept((Exact)rows[0][0] * 0.0f + aside_x) + down_x);
    const Exact off_y = ((Exact)rows[0][1] * 0.0f + aside_y) + down_y, off_z = (Exact)kept((Exact)kept((Exact)rows[0][2] * 0.0f) + aside_z) + down_z;

    const Point &one = self->first, &other = self->second;
    const float one_y = kept(rest * one.y), one_z = kept(rest * one.z), other_y = kept((Exact)share * other.y), other_z = kept((Exact)share * other.z);
    const Exact way_x = rest * one.x + (Exact)share * other.x;
    const float way_z = kept((Exact)other_z + one_z);
    const Point place = {kept(way_x + off_x), kept(((Exact)other_y + one_y) + off_y), kept((Exact)way_z + off_z)};
    const Point looks = {kept((Exact)kept((Exact)share * other.x + kept(rest * one.x)) - place.x), kept((Exact)kept((Exact)kept((Exact)other_y + one_y) + 1.0f) - place.y),
                         kept(((Exact)other_z + one_z) - place.z)},
                up = {0, 1, 0};
    Turned leans, straight;
    tell(0xbedac0, &leans, &looks, &up);

    uint8_t *const shape = self->shape;
    const auto changed = [&] { field<uint16_t>(shape, 0x1a4) |= field<uint8_t>(shape, 0x1a7) ? 3 : 2; };
    field<Point>(shape, 0x160) = place;
    changed();
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) straight.rows[r][c] = leans.rows[r][c];
    tell(0xbedac0, &straight, &straight.rows[2], &straight.rows[1]);
    for (int r = 0; r < 3; r++) field<Point>(shape, 0x120 + r * 0x10) = *(const Point *)straight.rows[r];
    field(shape, 0x150) = 0;
    changed();
}

// ---- 0x7c38d0, 0x7c6580: how one lies by what it did, and a body of its own made of it when it is let go of ---------------------------------------------------
struct Dropped {
    uint8_t unknown[0x50];
    Matrix4 stands;
    uint8_t unknown_two[0x28];
    int32_t doing;
    uint8_t unknown_three[0x64];
    uint8_t who, is_small;
};
static_assert(__builtin_offsetof(Dropped, doing) == 0xb8 && __builtin_offsetof(Dropped, who) == 0x120);
Matrix4 lies_when(const Dropped *self, int32_t doing) {
    enum Lies : uint8_t { ON_FACE, SITTING, LYING, STANDING };
    static constexpr uint8_t WAYS[45] = {ON_FACE,  STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, SITTING, STANDING,
                                         STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING,
                                         STANDING, STANDING, LYING,    LYING,    LYING,    STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, LYING,    LYING,   LYING};
    const uint8_t who = self->who, is_small = self->is_small;
    const float size = who == 0 ? 0.45f : who == 1 ? (is_small ? 0.83f : 0.73f) : (is_small ? 1.02f : 1.06f);
    const Point &up = at<Point>(0x10f2ea0), &ahead = at<Point>(0x10f2eb0);
    Matrix4 lies = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
    const auto row_is = [&](int r, float x, float y, float z) { lies.m[r][0] = x, lies.m[r][1] = y, lies.m[r][2] = z; };
    const auto put_up = [&] { row_is(3, kept((Exact)size * up.x), kept((Exact)size * up.y), kept((Exact)size * up.z)); };
    const uint32_t did = doing - 0x112;
    switch (did < sizeof WAYS ? WAYS[did] : (uint8_t)STANDING) {
        case ON_FACE:
            row_is(1, ahead.x, ahead.y, ahead.z), row_is(2, -up.x, -up.y, -up.z);
            put_up();
            break;
        case SITTING:
            if (who == 0) row_is(3, 0, 1.5f, -0.1f);
            else if (who == 1 && !is_small) row_is(3, 0, 0.5f, -1);
            else {
                row_is(1, -up.x, -up.y, -up.z), row_is(2, -ahead.x, -ahead.y, -ahead.z);
                row_is(3, 0, is_small == 1 ? 1 : 0.5f, 1);
            }
            break;
        case LYING: {
            const Point &its = at<Point>(0x10f2e90), angles = {kept((Exact)its.x * 0.6f), kept((Exact)its.y * 0.6f), kept((Exact)its.z * 0.6f)};
            Turned round;
            tell(0xbee460, &round, &angles);
            for (int r = 0; r < 3; r++) row_is(r, round.rows[r][0], round.rows[r][1], round.rows[r][2]);
            put_up();
            break;
        }
        default: break;
    }
    return lies;
}
void __thiscall lies_told(const Dropped *self, Matrix4 *to, int32_t doing) {
    g_repeats_zza++;
    *to = lies_when(self, doing < 0 ? self->doing : doing);
}
void __thiscall body_dropped(Dropped *self, uint32_t turned, float back, uint32_t kind, uint32_t given, uint32_t given_too) {
    g_repeats_zza++;
    enum : uint32_t { BODY = 0x3dc, SEEN = 0x3f4, IS_SEEN = 0x1e0 };
    field(self, SEEN) = field(self, __builtin_offsetof(Dropped, stands) + 0x34);
    field<uint8_t>(self, IS_SEEN) = 0;
    Matrix4 lies = lies_when(self, self->doing);
    of(0xc1fc30, &lies);   // (the other way round)
    static constexpr Orders4 ORDERS = {{"0132", "0321", "0132", "3210"}, {"1320", "0321", "1320", "3201"}, {"1320", "0321", "1320", "3201"}, {"1320", "0321", "1320", "3201"}};
    const Matrix4 place = multiplied(lies, self->stands, ORDERS);

    float weight = self->who == 1 ? 0.56f : self->who == 0 ? 0.28f : 0.8f;
    if (self->is_small == 1) weight = kept((Exact)weight * 0.9f);
    const Point box = {0.4f, 2, 0.4f};
    void *const room = memory(0xb0);
    uint8_t *const body = room ? tell<uint8_t *>(0xa77740, room, &place, 2u, &box, kept(1.0f / (Exact)weight)) : nullptr;
    field<uint8_t *>(self, BODY) = body;
    tell(0xa6c960, body, 0.995f);
    tell(0xa6c9a0, body, 0.95f);
    field<float>(body, 0x28) = 0.1f;
    field(body, 0x44) |= 0x400;
    tell(0xa7a000, body, kind);
    field(body, 0x1c) = given, field(body, 0x20) = given_too;

    const Exact by = (Exact)back * -1.0f;
    const float *const way = self->stands.m[1];
    const Point pushed = {kept(by * way[0]), kept(by * way[1]), kept(by * way[2])};
    for (int32_t i = 0; i < field<int32_t>(body, 0x10); i++) {
        uint8_t *const part = field<uint8_t **>(body, 0xc)[i];
        Point &moves = field<Point>(part, 0x10);
        moves = {kept((Exact)pushed.x + moves.x), kept((Exact)pushed.y + moves.y), kept((Exact)pushed.z + moves.z)};
        tell(0xa6b2a0, part, turned);
    }
}

// ---- 0xb57590: a loose piece: gone when it is spent, seen now and then, its box and its shadow kept where it is ---------------------------------------------
struct Loose {
    uint8_t unknown[0x68], shape[0x1c], *made_from;
    uint8_t unknown_two[0x10];
    void *body;
    uint8_t unknown_three[0x34];
    Matrix4 stands;
    float left, looks_in;
    uint8_t owner[0x1c];
    uint8_t is_quiet, is_far;
    uint8_t unknown_four[2];
    uint32_t doing;
    int32_t shadow, light;
};
static_assert(__builtin_offsetof(Loose, made_from) == 0x84 && __builtin_offsetof(Loose, stands) == 0xd0 && __builtin_offsetof(Loose, owner) == 0x118 && __builtin_offsetof(Loose, light) == 0x140);
void shadow_put(Loose *self, const Point &low, const Point &high, const Point &up) {
    void *const shadows = singleton<void *>(0x8ea330);
    if (self->shadow != -1) {
        tell(0x8e8140, shadows, self->shadow, &low, &high);
        return;
    }
    uint32_t name[7];
    tell(0x403f30, name, (const char *)0xf720ec, (void *)0x130bb48, 1u);
    uint8_t *const picture = tell<uint8_t *>(0x8ea090, shadows, name[2]);
    self->shadow = tell<int32_t>(0x8eb0f0, shadows, &low, &high, picture ? picture + 4 : nullptr, 1u, 1u, self->light, 0u);
    tell(0x8e8460, shadows, self->shadow, 1u);
    tell(0x8e83b0, shadows, self->shadow, kept(root(squared_by_height_last(up.x, up.y, up.z)) * 20.0f));
    tell(0x8e81e0, shadows, self->shadow, 1.0f);
    of(0xbd1880, name);
}
void __thiscall loose_piece_goes(Loose *self, float time) {
    g_repeats_zza++;
    enum : uint32_t { OWNER = 0x13ce864, SHAPE = 0x13ce730, FALLING = 1 };
    if (self->left <= 0.0001f) {
        ask(self, 0, 1u);
        return;
    }
    const auto is_followed = [&] {
        void *const camera = at<void *>(0x13ceaa4);
        return camera && of<Loose *>(0xb59d50, camera) == self;
    };
    const auto place = [&] { return Point{self->stands.m[3][0], self->stands.m[3][1], self->stands.m[3][2]}; };
    const Exact until = (Exact)self->looks_in - time;
    self->looks_in = kept(until);
    if (until <= 0) {
        const float often = at<float>(0x10f2920);
        self->looks_in = self->is_far && !is_followed() ? often : kept((Exact)often * 0.5f);
        if (of<uint8_t>(0xb55960, self)) {
            ask(self, 0, 1u);
            return;
        }
        if (!self->is_quiet && !field<uint8_t>(ref_interface<OWNER>(self->owner), 0x41)) {
            alignas(16) uint8_t seen[0x120];
            tell(0xb56ec0, seen, self, field(self->made_from, 0x50));
            if (seen[0x110]) {
                const Point where = place();
                tell(0xb75820, at<void *>(0x13ceee8), &where, 16.0f, seen);
            }
        }
    }
    const bool is_falling = self->doing == FALLING;
    if (time == 0 && is_falling) return;
    if (self->is_far && !is_followed() && self->doing != FALLING) return;
    if (self->doing == FALLING) {
        Matrix4 now;
        self->stands = *tell<const Matrix4 *>(0xa6d7b0, self->body, &now);
        Point room;
        const Point &speed = *tell<const Point *>(0xa6ed40, self->body, &room);
        const bool is_fast = root(((Exact)speed.x * speed.x + (Exact)speed.y * speed.y) + (Exact)speed.z * speed.z) > 20.0f;
        uint32_t &flags = field(self->body, 0x44);
        flags = is_fast ? flags | 0x200 : flags & ~0x200u;
    }

    const float *const half = field<const float *>(ref_interface<SHAPE>(self->shape), 0x48) + 11;
    const Point size = {half[0], half[1], half[2]}, middle = place();
    void *const owner = ref_interface<OWNER>(self->owner);
    if (owner && field<uint8_t>(owner, 0x41)) tell(0xb247e0, owner, &middle);
    Turned turned;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) turned.rows[r][c] = self->stands.m[r][c];
    tell(0xbedac0, &turned, &turned.rows[2], &turned.rows[1]);
    const auto side = [&](int r, float by) { return Point{kept((Exact)turned.rows[r][0] * by), kept((Exact)turned.rows[r][1] * by), kept((Exact)turned.rows[r][2] * by)}; };
    const Point up = side(1, size.y), ahead = side(2, size.z), aside = side(0, size.x);
    Point high = middle, low = middle;
    for (float u = 1; u >= -1; u -= 2)
        for (float x = 1; x >= -1; x -= 2)
            for (float a = 1; a >= -1; a -= 2) {
                const float at_x = kept((Exact)middle.x + u * up.x), at_z = kept(((Exact)middle.z + u * up.z) + a * ahead.z);
                const Point corner = {kept(((Exact)at_x + a * ahead.x) + x * aside.x), kept((((Exact)middle.y + u * up.y) + a * ahead.y) + x * aside.y), kept((Exact)at_z + x * aside.z)};
                high = {more_of(corner.x, high.x), more_of(corner.y, high.y), more_of(corner.z, high.z)};
                low = {less_of(corner.x, low.x), less_of(corner.y, low.y), less_of(corner.z, low.z)};
            }
    tell(0xb5d670, at<void *>(0x13cead8), self, &low, &high);
    shadow_put(self, low, high, up);
    if (self->light >= 0) tell(0x9fb360, field<void *>(singleton<void *>(0x425920), 0x78), self->light, &low, &high);
    if (self->doing == FALLING && (field(self->made_from, 0x28) == 1 ? 1.0f : 0.4f) < field<float>(self->body, 0x40)) of(0xb567a0, self);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa19e30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZA::FliesAfter", 0xa19e30, first_0xa19e30, (&flies_after), &g_repeats_zza);
static const uint8_t first_0x9ecc50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZA::GoesBetween", 0x9ecc50, first_0x9ecc50, (&goes_between), &g_repeats_zza);
static const uint8_t first_0x7c38d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x58, 0xd9, 0x05, 0xe0, 0x64, 0xf2};
REWRITE("RepeatsZZA::LiesTold", 0x7c38d0, first_0x7c38d0, (&lies_told), &g_repeats_zza);
static const uint8_t first_0x7c6580[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3e, 0x7a, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZA::BodyDropped", 0x7c6580, first_0x7c6580, (&body_dropped), &g_repeats_zza);
static const uint8_t first_0xb57590[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xbb, 0x64, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZA::LoosePieceGoes", 0xb57590, first_0xb57590, (&loose_piece_goes), &g_repeats_zza);
