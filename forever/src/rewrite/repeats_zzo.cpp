// An animal's next step: whether its line is free, turning round what is in the way, and going with another along a way.
#include "interfaces.h"
#include "land_heights.h"
#include "matrix_sums.h"

namespace {

volatile long g_repeats_zzo;

struct Point { float x, y, z; };
struct Spot { float x, z; };
struct Turned { float rows[3][4]; uint32_t kind; };
const Point &up() { return at<const Point>(0x10f2ea0); }
uint32_t raw(const float &v) { return field((void *)&v, 0); }
Turned upright() { return {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}, 0}; }
struct Placed { uint8_t unknown[0x50]; float rows[3][4]; Point where; float one; };
static_assert(__builtin_offsetof(Placed, where) == 0x80);
void place(void *what, const float (*rows)[4], const Point &where) {
    Placed &its = *(Placed *)what;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) its.rows[r][c] = rows[r][c];
        its.rows[r][3] = 0;
    }
    its.where = where, its.one = 1;
}
// a way made one long: its parts' squares summed in this order ("xyz"), and straight on where there is none
template <char A, char B, char C> void make_one_long(Point &way) {
    const auto part = [&](char c) { return (Exact) * (c == 'x' ? &way.x : c == 'y' ? &way.y : &way.z); };
    const Exact length = root((part(A) * part(A) + part(B) * part(B)) + part(C) * part(C));
    if (length == 0) {
        way.z = 1;
        return;
    }
    const Exact by = 1.0f / length;
    way = {kept(way.x * by), kept(way.y * by), kept(way.z * by)};
}

// ---- 0xb619b0: whether something as long and wide as so cannot go straight from one place to another: its middle, its ends and its sides looked at -----------------------
bool __thiscall line_blocked(uint8_t *self, const Point *to, const Point *from, const float *measures, const Point *way, uint32_t height) {
    g_repeats_zzo++;
    const LandHeights &land = *land_heights();
    const Square from_square = square_at(land, from->x, from->z), to_square = square_at(land, to->x, to->z);
    BuiltSquares *const built = BuiltSquares::it();
    // on along the ground, and to the side
    Spot on = {way->x, way->z};
    const Exact length = root(((Exact)on.x * on.x + (Exact)on.z * on.z) + (Exact)way->y * way->y);
    if (length == 0) on.z = 1;
    else {
        const Exact by = 1.0f / length;
        on = {kept(on.x * by), kept(on.z * by)};
    }
    const Exact across_x = (Exact)up().y * way->z - (Exact)up().z * way->y, across_y = (Exact)up().z * way->x - (Exact)up().x * way->z;
    const float across_z = kept((Exact)up().x * way->y - (Exact)up().y * way->x);
    const Exact wide = root((across_x * across_x + (Exact)across_z * across_z) + across_y * across_y);
    Exact side_x = across_x, side_z = 1;
    if (wide != 0) {
        const Exact by = 1.0f / wide;
        side_x = across_x * by, side_z = by * across_z;
    }
    const Exact far_on = (Exact)measures[2] * 0.65f, far_out = (Exact)measures[0] * 0.65f;
    const Exact out_x = far_out * side_x;
    const Spot ahead = {kept(on.x * far_on), kept(on.z * far_on)}, out = {kept(out_x), kept(side_z * far_out)};
    const auto less = [](float a, float b) { return kept((Exact)a - b); };
    const auto more = [](float a, float b) { return kept((Exact)a + b); };
    // from here on: each of the two places, and the places round it
    const Spot from_ahead = {kept(on.x * far_on + from->x), more(ahead.z, from->z)}, to_ahead = {more(ahead.x, to->x), more(ahead.z, to->z)};
    const Spot from_left = {kept((ahead.x - out_x) + from->x), kept(((Exact)ahead.z - out.z) + from->z)}, to_left = {kept(((Exact)ahead.x - out.x) + to->x), more(less(ahead.z, out.z), to->z)};
    const Spot from_right = {kept(((Exact)ahead.x + out.x) + from->x), more(more(ahead.z, out.z), from->z)}, to_right = {kept(((Exact)ahead.x + out.x) + to->x), more(more(ahead.z, out.z), to->z)};
    const Spot from_side = {less(from->x, out.x), less(from->z, out.z)}, to_side = {less(to->x, out.x), less(to->z, out.z)};
    const Spot from_other = {more(out.x, from->x), more(out.z, from->z)}, to_other = {more(out.x, to->x), kept(side_z * far_out + to->z)};
    const auto stands_in = [&](const float &x, const float &z, const Square &square) {
        return tell<uint8_t>(0x494960, built, raw(x), raw(z), (uint32_t)square.column, (uint32_t)square.row, field<uint32_t>(self, 0xb8), height) != 0;
    };
    const auto is_way = [&](const Square &a, const Square &b) { return built->is_way(a.column, a.row, b.column, b.row); };
    const auto goes = [&](const Spot &a, const Spot &b, bool is_way_needed) {
        const Square start = square_at(land, a.x, a.z), end = square_at(land, b.x, b.z);
        return !stands_in(a.x, a.z, start) && (!is_way_needed || is_way(end, start));
    };
    if (stands_in(from->x, from->z, from_square) || !is_way(to_square, from_square)) return true;
    const Square left = square_at(land, from_left.x, from_left.z), right = square_at(land, from_right.x, from_right.z);
    if (!is_way(left, right)) return true;
    return !(goes(from_ahead, to_ahead, true) && goes(from_left, to_left, true) && goes(from_right, to_right, true) && goes(from_side, to_side, false) && goes(from_other, to_other, false));
}

// ---- 0xb651d0: an animal on its way, turned aside when it cannot go on: 0, or 2 when it has to give up ------------------------------------------------------------------
struct Goer {   // what of an animal is used here
    uint8_t unknown[0x74];
    float speed;
    uint8_t unknown_two[0x18];
    Point aside;
    uint8_t unknown_three[0x1c];
    int32_t own;
    uint8_t unknown_four, is_aside_new, is_other_side, unknown_five, sees_far, unknown_six[3];
    int32_t stuck;
    uint8_t is_steady, is_turned;
    uint8_t unknown_seven[0x33];
    uint8_t is_followed;
};
static_assert(__builtin_offsetof(Goer, aside) == 0x90 && __builtin_offsetof(Goer, own) == 0xb8 && __builtin_offsetof(Goer, stuck) == 0xc4 && __builtin_offsetof(Goer, is_followed) == 0xfd);
Point past(const Point &way, Exact much, const Point &from) {
    return {kept(way.x * much + from.x), kept((Exact)kept(way.y * much) + from.y), kept((Exact)kept(way.z * much) + from.z)};
}
// the way aside: a good way to one side of the way ahead (from its own, made one long)
void turn_aside(Goer *self, const Point *way, const Point *way_before, bool is_first) {
    make_one_long<'x', 'y', 'z'>(self->aside);
    const Exact x = way_before->x, y = way_before->y, z = way_before->z;
    const bool is_moving = (is_first ? (x * x + y * y) + z * z : (y * y + z * z) + x * x) > 9.99999975e-06f;
    const bool is_other = (!is_moving || of<int32_t>(0xb2e900, way, way_before) > 0) && self->is_other_side;
    const Point &u = up();
    const Exact one = (Exact)u.y * way->z, two = (Exact)u.z * way->y, three = (Exact)u.z * way->x, four = (Exact)u.x * way->z, five = (Exact)u.x * way->y, six = (Exact)u.y * way->x;
    const Exact side_x = is_other ? two - one : one - two, side_y = is_other ? four - three : three - four;
    const float side_z = kept(is_other ? six - five : five - six), off_x = kept(side_x * 10.0f);
    self->aside.x = kept((Exact)off_x + self->aside.x);
    self->aside.y = kept(side_y * 10.0f + self->aside.y);
    self->aside.z = kept((Exact)side_z * 10.0f + self->aside.z);
    self->is_other_side = is_first ? is_other : 1;   // (the second time always so)
    self->is_aside_new = self->is_turned = 1;
}
int32_t __thiscall gone_on(Goer *self, const Point *here, const Point *there, const float (*turned)[4], const Point *way, const Point *way_before, void *body, uint32_t passed, uint32_t whose) {
    g_repeats_zzo++;
    enum { GOES = 0, GIVES_UP = 2 };
    const int32_t MOST_STUCK = 30;
    const float *const its_measures = (const float *)(field<uint8_t *>(body, 0xe4) + 8);
    const float measures[3] = {its_measures[0], its_measures[1], its_measures[2]};
    const uint32_t height = raw(third_of(measures[2]));
    const Point &ahead = *(const Point *)turned[2];
    const Exact half = (Exact)measures[2] * 0.5f;
    const Point front = past(ahead, half, *there), front_before = past(ahead, half, *here);
    const LandHeights &land = *land_heights();
    const Square square = square_at(land, here->x, here->z);
    square_at(land, front_before.x, front_before.z), square_at(land, front.x, front.z);   // (not used)
    BuiltSquares::it();
    self->own = standing_at(square.column, square.row);
    uint8_t *const sizes = field<uint8_t *>(field<uint8_t *>(body, 0xe4), 4);
    const float far_on = kept((((Exact)at<float>(0x10f2934) + at<float>(0x10f292c)) + field<float>(field<uint8_t *>(sizes, 0x10), 8)) * field<float>(field<uint8_t *>(sizes, 0x14), 8));
    const auto given_up = [&] { return self->stuck > MOST_STUCK ? self->stuck = 0, GIVES_UP : GOES; };
    if (self->is_followed) {
        tell(0xb64800, self, way, passed, body);
        return given_up();
    }
    const auto is_blocked = [&](const Point &to, const Point &from) { return tell<uint8_t>(0xb619b0, self, &to, &from, measures, &ahead, height) != 0; };
    bool goes_round = self->is_steady && tell<uint8_t>(0xb621b0, self, here, there, measures, &ahead, height);
    if (!self->is_steady && (is_blocked(front_before, front) || is_blocked(*here, *there))) goes_round = true;
    if (goes_round) {
        Point way_round = *way;
        const uint8_t is_found = tell<uint8_t>(0xb62ce0, self, &ahead, &way_round, here, measures, turned, passed, height);
        self->aside = way_round;
        if (!is_found) return self->is_followed = 0, GIVES_UP;
        self->is_steady = self->is_followed = self->is_aside_new = 1;
        tell(0xb64800, self, &way_round, passed, body);
        return given_up();
    }
    const float reach = self->sees_far ? far_on : 6.0f;
    const Point next = past(ahead, reach, front);
    const Exact shorter = reach - (Exact)field<float>(&passed, 0) * self->speed;
    const Point before_next = {kept((Exact)kept(ahead.x * shorter) + front.x), kept((Exact)kept(ahead.y * shorter) + front.y), kept(ahead.z * shorter + front.z)};
    const Square next_square = square_at(land, next.x, next.z);
    const auto is_free = [&] {
        if (is_blocked(before_next, next) || is_blocked(front_before, front)) return false;
        singleton<void *>(0x491140);
        return !((uint8_t(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t))0xb98d70)(next_square.column, next_square.row, 1, whose);
    };
    if (is_free()) self->is_turned = self->is_steady = 0;
    else if (self->is_turned) {
        if (!self->is_aside_new) turn_aside(self, way, way_before, false);
    } else if (!self->is_steady) turn_aside(self, way, way_before, true);
    self->stuck = 0;
    if (root(((Exact)way->x * way->x + (Exact)way->y * way->y) + (Exact)way->z * way->z) > 9.99999994e-09f) {
        Turned its = {};
        for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) its.rows[r][c] = turned[r][c];
        tell(0xbedac0, &its, its.rows[2], its.rows[1]);
        tell(0xbed6e0, &its, &up(), way);
        place(body, its.rows, *there);
    } else place(body, turned, *there);
    return given_up();
}

// ---- 0xb277a0: an animal going with another: to where its way begins, along it, and off again at its end; 1 when that is over ---------------------------------------------
struct Companion {
    uint8_t unknown[0x51];
    uint8_t is_held;
    uint8_t unknown_two[0x22];
    float speed;
    uint8_t unknown_three[0x48];
    uint8_t is_on_way, unknown_four, is_past_way;
    uint8_t unknown_five[0x4d];
    int32_t goes;
    uint8_t unknown_six[4], after[0x1c], with[0x1c], leader[0x20], which[0x70];   // (three references, and what is sought)
    float along;
    uint8_t is_over;
    float waited;
};
static_assert(__builtin_offsetof(Companion, is_on_way) == 0xc0 && __builtin_offsetof(Companion, goes) == 0x110 && __builtin_offsetof(Companion, after) == 0x118 && __builtin_offsetof(Companion, with) == 0x134);
static_assert(__builtin_offsetof(Companion, leader) == 0x150 && __builtin_offsetof(Companion, which) == 0x170 && __builtin_offsetof(Companion, along) == 0x1e0 && __builtin_offsetof(Companion, waited) == 0x1e8);
Point upright_to(const Point &way) {   // across a way and the way's side
    const Exact level = (Exact)way.y * 0.0f, side_x = way.z - level, side_y = (Exact)way.x * 0.0f - (Exact)way.z * 0.0f, side_z = level - way.x;
    Point its = {kept(way.y * side_z - side_y * way.z), kept(way.z * side_x - side_z * way.x), 1};
    const Exact z = side_y * way.x - way.y * side_x, length = root((z * z + (Exact)its.y * its.y) + (Exact)its.x * its.x);
    if (length != 0) {
        const Exact by = 1.0f / length;
        its = {kept(its.x * by), kept(its.y * by), kept(z * by)};
    }
    return its;
}
Exact in_place(const Point &p, const Matrix4 &its, int c, const char *order) {
    const float parts[3] = {p.x, p.y, p.z};
    const auto part = [&](int k) { return (Exact)parts[order[k] - '0'] * its.m[order[k] - '0'][c]; };
    return ((part(0) + part(1)) + part(2)) + its.m[3][c];
}
uint32_t __thiscall gone_along(Companion *self, float passed, uint8_t *body) {
    g_repeats_zzo++;
    enum { TO_IT = 0, ALONG = 1, OFF_IT = 2 };
    const uint32_t IS_OVER = 1;
    const uint32_t passed_word = raw(passed);
    self->waited = kept((Exact)passed + self->waited);
    Point away = {0, 0, 0};
    if (self->is_over || (!kept_part<0x13ce968>(self->with) && !self->goes)) return IS_OVER;
    void *way = nullptr;   // the leader's
    Matrix4 its;           // and how that is placed
    const auto look_up = [&] {
        uint8_t *const leader = kept_part<0x13d01dc>(self->leader);
        way = tell<void *>(0xb856e0, leader, self->which);
        its = *(const Matrix4 *)(of<uint8_t *>(0xb87eb0, leader) + 0x60);
    };
    const auto length = [&]() -> const float & { return field<float>(way, 0xc); };
    const auto find = [&](uint32_t along, Point &where, Point &ahead) { tell(0xbcc740, way, along, &where, &ahead, 0u, 0u); };
    const auto turn = [&](const Point &before, Point &to, uint32_t much) { ((void(__fastcall *)(const Point *, Point *, uint32_t))0xb1c940)(&before, &to, much); };
    const auto move = [&](uint32_t function, const Point &ahead, const Point &where) {
        const Point upwards = upright_to(ahead);
        Point one_long = ahead;
        if (function == 0xbedac0) make_one_long<'y', 'z', 'x'>(one_long);
        else if (self->goes == OFF_IT) make_one_long<'x', 'y', 'z'>(one_long);
        else make_one_long<'z', 'y', 'x'>(one_long);
        Turned turned = upright();
        tell(function, &turned, &one_long, &upwards);
        place(body, turned.rows, where);
    };
    const auto placed_ahead = [&] { return *(const Point *)(body + 0x70); };
    const auto run = [&] { tell(0xb828d0, body + 0x40, passed_word); };
    const auto go_on = [&] { self->is_held = 0, self->along = kept((Exact)passed * self->speed + self->along); };
    switch (self->goes) {
    case OFF_IT: {   // (backwards along it)
        if (!kept_part<0x13d01dc>(self->leader)) return IS_OVER;
        const Point before = placed_ahead();
        look_up();
        if (self->along > length()) return IS_OVER;
        self->is_past_way = 0, self->is_on_way = 0;
        Point found = {}, ahead = {};
        find(raw(kept((Exact)length() - self->along)), found, ahead);
        const Point where = {kept(in_place(found, its, 0, "021")), kept(in_place(found, its, 1, "021")), kept(in_place(found, its, 2, "021"))};
        const Exact x = -ahead.x, y = -ahead.y, z = -ahead.z;
        const auto by = [&](int row, int c, Exact much) { return its.m[row][c] * much; };
        ahead.x = kept((Exact)kept(by(0, 0, x) + kept(by(1, 0, y))) + kept(by(2, 0, z)));
        ahead.y = kept((Exact)kept(by(0, 1, x) + kept(by(1, 1, y))) + kept(by(2, 1, z)));
        ahead.z = kept((kept(by(0, 2, x)) + by(1, 2, y)) + kept(by(2, 2, z)));
        go_on();
        turn(before, ahead, raw(kept((Exact)passed * 4.0f)));
        move(0x40b190, ahead, where);
        tell(0xb848f0, body + 0x40, 0u, passed_word);
        run();
        return 0;
    }
    case ALONG: {
        if (!kept_part<0x13d01dc>(self->leader)) {
            self->goes = TO_IT;
            break;
        }
        const Point before = placed_ahead();
        look_up();
        if (self->along > length()) {
            self->along = length();
            tell(0xb848f0, body + 0x40, 4u, passed_word);
            self->is_on_way = 0, self->is_past_way = 0;
            if (!kept_part<0x13ce968>(self->with)) {
                self->along = 0, self->goes = OFF_IT;
                return 0;
            }
        } else self->is_past_way = 0, self->is_on_way = 1;
        Point found = {}, on = {};
        find(raw(self->along), found, on);
        const Point where = {kept(in_place(found, its, 0, "021")), kept(in_place(found, its, 1, "210")), kept(in_place(found, its, 2, "210"))};
        const auto by = [&](int row, int c) { return (Exact)(row == 0 ? on.x : row == 1 ? on.y : on.z) * its.m[row][c]; };
        Point ahead;
        ahead.x = kept(by(2, 0) + kept(by(0, 0) + by(1, 0)));
        ahead.y = kept((Exact)kept(kept(by(0, 1)) + by(1, 1)) + kept(by(2, 1)));
        ahead.z = kept((Exact)kept((Exact)kept(by(0, 2)) + kept(by(1, 2))) + kept(by(2, 2)));
        go_on();
        turn(before, ahead, passed_word);
        move(0xbedac0, ahead, where);
        run();
        return 0;
    }
    case TO_IT: {
        self->is_on_way = 1;
        const Point before = placed_ahead(), here = *(const Point *)(body + 0x80);
        void *const other = kept_part<0x13ce968>(self->with);
        const auto place_of = [&] { return *(const Point *)(of<uint8_t *>(0xb448b0, other) + 0x30); };
        const Point there = place_of();
        const float z_off = kept((Exact)here.z - there.z);
        const Exact x_off = (Exact)here.x - there.x, y_off = (Exact)here.y - there.y;
        const float far_off = kept((x_off * x_off + y_off * y_off) + (Exact)z_off * z_off);
        {   // away from the other
            const Point there_now = place_of();
            const float z = kept((Exact)there_now.z - here.z);
            const Exact x = (Exact)there_now.x - here.x, y = (Exact)there_now.y - here.y, distance = root((x * x + y * y) + (Exact)z * z);
            if (distance == 0) away = {-0.0f, -0.0f, -1};
            else {
                const Exact by = 1.0f / distance;
                away = {kept(-(by * x)), -kept(by * y), -kept(z * by)};
            }
        }
        if (kept_part<0x13d01dc>(self->leader) && far_off > 144.0f) {
            look_up();
            Point found = {}, on = {};
            find(0, found, on);
            const Exact x = in_place(found, its, 0, "210"), y = in_place(found, its, 1, "210");
            const float z = kept(in_place(found, its, 2, "210"));
            const Exact z_left = (Exact)z - here.z;
            const Point left = {kept(x - here.x), kept(y - here.y), kept(z_left)};
            const Exact exactly = (z_left * left.z + (Exact)left.y * left.y) + (Exact)left.x * left.x;
            const float to_go = kept(exactly);
            if (to_go < 1.0f) {
                self->along = 0, self->goes = ALONG;
                break;
            }
            const Exact distance = root(exactly);
            if (to_go < 32.0f) {   // the last of the way there: straight on
                Point ahead = {0, 0, 1};
                if (distance != 0) {
                    const float by = kept(1.0f / distance);
                    ahead = {kept((Exact)by * left.x), kept((Exact)by * left.y), kept((Exact)by * left.z)};
                }
                turn(before, ahead, raw(kept((Exact)passed * 3.0f)));
                const Exact speed = self->speed;
                Exact x_on = (Exact)kept(ahead.x * speed) * passed, y_on = (Exact)kept(ahead.y * speed) * passed;
                const Exact z_exactly = (Exact)kept(ahead.z * speed) * passed;
                float z_on = kept(z_exactly);
                const Exact far_on = (z_exactly * z_on + y_on * y_on) + x_on * x_on;
                if (far_on > to_go) {   // (no further than that)
                    const Exact part = root(to_go) / (root(far_on) + 1.17549435e-38f);
                    x_on *= part, y_on *= part, z_on = kept(z_on * part);
                }
                move(0x40b190, ahead, {kept(x_on + here.x), kept(y_on + here.y), kept((Exact)z_on + here.z)});
                run();
                return 0;
            }
            Point ahead = left;
            Exact z_ahead = 1;
            if (distance != 0) {
                const Exact by = 1.0f / distance;
                ahead.x = kept(left.x * by), ahead.y = kept(left.y * by), z_ahead = left.z * by;
            }
            if ((away.z * z_ahead + (Exact)ahead.y * away.y) + (Exact)ahead.x * away.x > 0) {
                away = {ahead.x, ahead.y, kept(z_ahead)};
                if ((before.z * z_ahead + (Exact)ahead.y * before.y) + (Exact)ahead.x * before.x < 0.600000024f) self->is_on_way = 0;
            }
            break;
        }
        if (far_off > 2500.0f) return IS_OVER;
        if (!(far_off > 256.0f) || !(self->waited > 1.0f)) break;
        // too long far from it: another to go with looked for, of those where the one after is
        void *const after = kept_part<0x13ce968>(self->after);
        const int32_t own = tell<int32_t>(0xb9aae0, singleton<void *>(0x491140), after);
        if (own < 0) break;
        const auto next_after = [&](uint8_t *one) {
            void *const list = at<void *>(0x13d01e8);
            return tell<uint8_t *>(0xb91550, list, of<void *>(0xb44ef0, after), own, one);
        };
        uint32_t none[0x28], one_kept[0x10];
        uint8_t *one = next_after(nullptr);
        of(0x73d7f0, none);
        for (bool is_found = false; one && !is_found;) {
            uint32_t what[0x1c];
            of(0x73d7f0, what);
            if (of<uint8_t>(0xb88260, one)) {
                is_found = tell<uint8_t>(0xb8dbd0, one, 2u, after, what, 0u);
                tell(0x73e520, self->which, what);
            }
            if (!is_found) one = next_after(one);
            of(0x40f730, what);
        }
        tell(0x73ec20, one_kept, one);
        tell(0x73e100, self->leader - 4, one_kept);
        of(0x40f730, one_kept);
        of(0x40f730, none);
        break;
    }
    }
    return tell<uint32_t>(0xb66290, self, &away, passed_word, body, 0u);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb619b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZO::LineBlocked", 0xb619b0, first_0xb619b0, (&line_blocked), &g_repeats_zzo);
static const uint8_t first_0xb651d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZO::GoneOn", 0xb651d0, first_0xb651d0, (&gone_on), &g_repeats_zzo);
static const uint8_t first_0xb277a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xce, 0x23, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZO::GoneAlong", 0xb277a0, first_0xb277a0, (&gone_along), &g_repeats_zzo);
