// How far ahead something is in the way, a bird that comes to sit and leaves again, a scene drawn in its window only, a leap that must end in the
// water, an animal going a given way (tested by tools/equiv/tests/repeats_zzzzzzzy.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzy;

constexpr float A_BIT = 0.01f;
Place side_of(const Place &way) {   // (level, to one side of it: crossed with straight up)
    const Exact none = (Exact)way.y * 0.0f;
    return {kept(none - way.z), kept((Exact)way.z * 0.0f - (Exact)way.x * 0.0f), kept((Exact)way.x - none)};
}
Place part_of(const Place &all, float part) { return {kept((Exact)all.x * part), kept((Exact)all.y * part), kept((Exact)all.z * part)}; }
Place off_from(const Place &a, const Place &b) { return {kept((Exact)a.x - b.x), kept((Exact)a.y - b.y), kept((Exact)a.z - b.z)}; }

// ---- 0x9278d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Wall {   // (all on the side that it does not look to are inside)
    Place at, looks;
    template <bool IS_FIRST> Exact beyond(const Place &corner) const {
        const Exact own_x = -looks.x * (Exact)at.x, own_y = -looks.y * (Exact)at.y, own_z = -looks.z * (Exact)at.z;
        const Exact x = (Exact)looks.x * corner.x, y = (Exact)looks.y * corner.y, z = (Exact)looks.z * corner.z;
        if (IS_FIRST) return x + z + y + own_x + kept(own_y) + kept(own_z);
        return x + own_x + z + y + own_z + own_y;
    }
};
float __thiscall room_ahead(uint8_t *self, const Place *place, const Place *other, const Place *way) {   // to the nearest corner between two lines along the way
    g_repeats_zzzzzzzy++;
    enum : uint32_t { REACH = 0x320, SHAPE = 0x32c, ITS_CORNERS = 0x20 };
    struct Corners { uint32_t unknown00[3]; const struct Corner { Place is; uint32_t unknown0c; } *all; uint32_t unknown10; int32_t many; };
    constexpr float NONE_NEAR = 1000000, BEHIND = 8;
    const Place side = side_of(*way), a_bit = part_of(side, A_BIT), behind = part_of(*way, BEHIND), ahead = part_of(*way, in<float>(self, REACH));
    const Wall one = {{kept((Exact)side.x * A_BIT + place->x), kept((Exact)a_bit.y + place->y), kept((Exact)a_bit.z + place->z)}, side}, two = {off_from(*other, a_bit), {-side.x, -side.y, -side.z}};
    const Wall back = {off_from(*place, behind), {-way->x, -way->y, -way->z}}, front = {{kept((Exact)ahead.x + place->x), kept((Exact)ahead.y + place->y), kept((Exact)way->z * in<float>(self, REACH) + place->z)}, *way};
    const Corners &corners = *in<const Corners *>(in<void *>(self, SHAPE), ITS_CORNERS);
    float nearest = NONE_NEAR;
    for (int32_t i = 0; i < corners.many; i++) {
        const Place &corner = corners.all[i].is;
        if (!(one.beyond<true>(corner) < 0) || !(two.beyond<false>(corner) < 0) || !(front.beyond<false>(corner) < 0)) continue;
        const Exact beyond = back.beyond<false>(corner);
        if (!(beyond < 0)) continue;
        const Exact off = __builtin_fabsl(beyond + BEHIND);
        if (off < nearest) nearest = kept(off);
    }
    return nearest < NONE_NEAR ? nearest : 1;
}

// ---- 0xa17a40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Flaps {   // (what its wings do)
    enum : uint32_t { WHICH = 0x30, DOES = 0xc4, DOES_FOR = 0xc8, HAS_BEGUN = 0xcc, TIMES = 0xd4 };
    static void does(uint8_t *bird, uint32_t sort, bool has_begun = false) {
        const uint32_t which = ask(bird, WHICH, sort);
        if (in(bird, DOES) == which) return;
        in(bird, DOES) = which, in(bird, DOES_FOR) = 0, bird[HAS_BEGUN] = has_begun, in(bird, TIMES) = 0;
    }
    static bool is_over(uint8_t *bird) { return in<int32_t>(bird, TIMES) > 0; }
};
class Perch {
    uint8_t *self, *bird;
    const float seconds;
    enum At : uint32_t { SEAT = 0x40, STATE = 0x50, PART = 0x54, HIGHER = 0x58, LONG = 0x5c, LOWER = 0x60, CAME = 0x70, GOES = 0x80, IS_LOW = 0x90 };
    enum Pose : uint32_t { POSE = 0x80, AHEAD = 0xa0, STANDS = 0xb0 };
    enum : uint32_t { GLIDES = 0, LANDS = 1, TAKES_OFF = 2, SETTLES = 3, RISES = 4 };

    const Place &seat() const { return in<Place>(self, SEAT); }
    void becomes(uint32_t state) const { in(self, STATE) = state; }
    Exact part_done() const {   // (of the curve, in that time)
        const float QUICKER = 4, SPEED = 8;
        return SPEED / ((Exact)in<float>(self, LONG) * QUICKER + in<float>(self, HIGHER)) * seconds;
    }
    void stands_on_curve(bool is_backwards) const {
        struct Padded { Place is; uint32_t unknown0c; } place, way, up;
        tell(0xa176b0, self, in(self, PART), &place, &way, &up);
        if (is_backwards) way.is = {-way.is.x, -way.is.y, -way.is.z};
        Turn turn;
        turn.square(&way, &up);
        in<Matrix>(bird, POSE) = placed_at(turn, &place);
    }
    void goes_to(float lower) const {
        const float step = kept((Exact)seconds * 0.5f);
        Place &is = in<Place>(bird, STANDS);
        const Place to = {seat().x, kept((Exact)seat().y - lower), seat().z};
        const float x = kept((Exact)to.x - is.x), y = kept((Exact)to.y - is.y);
        const Exact z = (Exact)to.z - is.z;
        const float off = kept(root(squared<21>(x, y, z)));
        const Exact part = off > step ? (Exact)step / off : (Exact)1;
        is = {kept((Exact)kept(part * x) + is.x), kept((Exact)kept(part * y) + is.y), kept(z * part + is.z)};
    }

  public:
    enum State : uint32_t { COMES = 1, LANDS_ON = 2, IS_GONE = 3, LEAVES = 4, SITS_DOWN = 5, GETS_UP = 6 };
    Perch(uint8_t *self, uint8_t *bird, float seconds) : self(self), bird(bird), seconds(seconds) {}
    bool is(State state) const { return in(self, STATE) == state; }

    void comes() const {   // till it is above the seat; then a curve is laid from there, its way turned to one side or the other
        const float QUICKER = 4, QUARTER = 1.57f;
        const Place above = {seat().x, kept((Exact)in<float>(self, HIGHER) + seat().y), seat().z};
        if (tell<uint8_t>(0xa0f990, bird, &above, kept((Exact)seconds * QUICKER))) return;
        becomes(LANDS_ON);
        in(self, PART) = 0;
        Place &came = in<Place>(self, CAME);
        came = in<Place>(bird, AHEAD);
        came.y = 0;
        const Exact scale = in<float>(self, LONG) / root(squared<12>(came.x, came.y, came.z));
        came = {kept(scale * came.x), kept(scale * came.y), kept(scale * came.z)};
        in<Bits>(self, GOES) = in<Bits>(self, CAME);
        const float angle = any() & 1 ? -QUARTER : QUARTER, size = kept(root((Exact)angle * angle));
        if (size < *(const float *)0xf27c70) return;
        const Exact once = 1.0f / (Exact)size;
        const Place about = {kept(once * 0.0f), kept(once * angle), kept(once * 0.0f)};
        tell(0xbfb0b0, self + GOES, &about, size);
    }
    void lands() const {
        const Exact part = part_done() + in<float>(self, PART);
        in<float>(self, PART) = kept(part);
        if (part > 1.0f) {
            in(self, PART) = ONE;
            becomes(SITS_DOWN);
            Flaps::does(bird, self[IS_LOW] ? GLIDES : LANDS);
        }
        stands_on_curve(false);
    }
    void sits_down() const {
        goes_to(in<float>(self, LOWER));
        if (Flaps::is_over(bird)) becomes(IS_GONE);
    }
    void gets_up() const {
        Flaps::does(bird, self[IS_LOW] ? SETTLES : RISES);
        goes_to(0);
        if (!Flaps::is_over(bird)) return;
        becomes(LEAVES);
        Flaps::does(bird, TAKES_OFF, true);
    }
    void leaves() const {   // back along the curve
        const Exact part = (Exact)in<float>(self, PART) - part_done();
        in<float>(self, PART) = kept(part);
        if (part < 0) in(self, PART) = 0, becomes(IS_GONE);
        stands_on_curve(true);
    }
};
bool __thiscall bird_settles(uint8_t *self, uint8_t *bird, float seconds) {
    g_repeats_zzzzzzzy++;
    const Perch perch(self, bird, seconds);
    if (perch.is(Perch::COMES)) perch.comes();
    if (perch.is(Perch::LANDS_ON)) perch.lands();
    if (perch.is(Perch::SITS_DOWN)) perch.sits_down();
    if (perch.is(Perch::GETS_UP)) perch.gets_up();
    if (perch.is(Perch::LEAVES)) perch.leaves();
    return !perch.is(Perch::IS_GONE);
}

// ---- 0x6ac080 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Device : uint32_t { DEVICE = 0x13d0db8, GOES_ON = 0x34, STOPS = 0x50, PLACED_OF = 0xb4, PLACED_AT = 0xb8, SCREEN_OF = 0xc0, SCREEN_SET = 0xc4, DRAWN_TO = 0xcc };
Exact above(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v <= r ? r : r + 1.0f;
}
struct Screen { int32_t x, y, wide, high; float nearest, farthest; };
void screen_becomes(void *device, const Screen &screen) {
    ask(device, STOPS);
    ask(device, SCREEN_SET, &screen);
    ask(device, GOES_ON);
}
struct Along {   // one direction of the picture: where the window is in it, and the whole dots of it that are shown
    float least, most, first, last;
    Along(float least, float most, float all) : least(least), most(most), first(kept(above(least))), last(kept(below(most))) {
        if (first < 0) first = 0;
        if (last > all) last = all;
    }
    int32_t from() const { return whole(first); }
    int32_t many() const { return whole(last) - whole(first); }
    Exact larger(int32_t dots) const { return ((Exact)most - least) / dots; }
    Exact moved() const { return (((Exact)most + least) * 0.5f - ((Exact)last + first) * 0.5f) / ((Exact)last - first); }
};
void __fastcall scene_in_window(uint8_t *self) {
    g_repeats_zzzzzzzy++;
    enum : uint32_t { HAS_GROUND = 0xd4, GROUND_COLOUR = 0xd8, WHOLE_PAGE = 0x12f83f0, LENS = 2, DRAWS = 0xf4, ITS_LENS = 0xf8, PICTURE_WIDE = 4, PICTURE_HIGH = 8 };
    void *const device = at<void *>(DEVICE), *const picture = ask<void *>(device, DRAWN_TO), *const drawer = called<void *>(0x402f70);
    if (self[HAS_GROUND]) {
        const Rect all = {0, 0, kept(wide(self)), kept(high(self))};
        tell(0x694e90, drawer, &all, self + GROUND_COLOUR);
    }
    of(0x697f90, drawer);
    Matrix were[3];
    for (const uint32_t which : (const uint32_t[]){2, 1, 0}) were[which] = *ask<const Matrix *>(device, PLACED_OF, which);
    Screen was;
    ask(device, SCREEN_OF, &was);

    float room[2];
    const auto corner = [&]() -> const float * { return tell<const float *>(0x6ad560, self, room); };
    const float *is = corner();
    const float left = is[0], top = is[1], its_wide = kept(wide(self)), its_high = kept(high(self));
    is = corner();
    const float right = kept((Exact)its_wide + is[0]), bottom = kept((Exact)its_high + is[1]);
    const float all_wide = kept(ask<int32_t>(picture, PICTURE_WIDE)), all_high = kept(ask<int32_t>(picture, PICTURE_HIGH));
    void *const page = at<void *>(WHOLE_PAGE);
    const auto across = [&](float x) { return kept(x / wide(page) * all_wide); };
    const auto upwards = [&](float y) { return kept(all_high - y / high(page) * all_high); };   // (the picture's rows count from the bottom)
    const Along x(across(left), across(right), all_wide), y(upwards(bottom), upwards(top), all_high);
    const Screen shown = {x.from(), y.from(), x.many(), y.many(), 0, 1};
    if (shown.wide <= 0 || shown.high <= 0) return;

    Matrix lens;   // so that the part that is shown is as it would be if all were
    ask(self, ITS_LENS, &lens);
    const Exact larger_x = x.larger(shown.wide), larger_y = y.larger(shown.high);
    const Exact moved_x = x.moved() + lens[8];
    lens[9] = kept(lens[9] - y.moved());
    lens[0] = kept(lens[0] * larger_x), lens[4] = kept(lens[4] * larger_x), lens[8] = kept(moved_x * larger_x);
    lens[1] = kept(lens[1] * larger_y), lens[5] = kept(lens[5] * larger_y), lens[9] = kept(lens[9] * larger_y);
    screen_becomes(device, shown);
    ask(device, PLACED_AT, (uint32_t)LENS, &lens);
    ask(self, DRAWS);
    for (const uint32_t which : (const uint32_t[]){2, 1, 0}) ask(device, PLACED_AT, which, &were[which]);
    screen_becomes(device, was);
}

// ---- 0x91a5d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spots {
    struct Spot { Place is; uint32_t unknown0c; } *all;
    int32_t room;
    void has_room(int32_t many, int32_t rather) { if (many >= room) tell(0x417a20, this, rather); }
};
Exact made_one(float &x, float &y, Exact z, Exact length) {   // (its third number is given back)
    if (length == 0) return 1;
    const Exact once = 1.0f / length;
    x = kept(once * x), y = kept(once * y);
    return z * once;
}
bool __thiscall leap_planned(uint8_t *self, float *speed, Spots *path, int32_t *many) {   // true when both its sides come down in water
    g_repeats_zzzzzzzy++;
    enum Leaper : uint32_t {
        FLAGS = 0x40, IS_TAIL_FIRST = 0x40, ONE_SIDE = 0xc0, OTHER_SIDE = 0xd0, WAY = 0xe0, LOW = 0xf4, HIGH = 0x104, LOOKS_LIKE = 0x154, LARGE = 0x31c, LASTS = 0x324,
        GOES = 0x330, NOSE = 0x340, EDGES = 0x388, EDGES_MANY = 0x390
    };
    const float STEP = 0.1f, *const PULL = (const float *)0x10f0bf8;
    const Place &way = in<Place>(self, WAY);
    Place &goes = in<Place>(self, GOES);
    goes = part_of(way, *speed);
    const float large = kept((Exact)in<float>(self, LARGE) * 0.0833333358f), at_most = large < 1.0f ? large : 1.0f;
    const Exact ahead = (Exact)at_most * 1.14999998f + 0.25f;
    in<Place>(self, NOSE) = {kept((Exact)kept(ahead * way.x) + goes.x), kept((Exact)kept(ahead * way.y) + goes.y), kept(ahead * way.z + goes.z)};
    in(self, LOOKS_LIKE) = in(self, FLAGS) & IS_TAIL_FIRST ? 6 : 9;
    in(self, LASTS) = 0;
    path->all[(*many)++].is = {};

    Place is = {};
    const float step_x = kept((Exact)goes.x * STEP), step_z = kept((Exact)goes.z * STEP);
    float rises = goes.y;
    for (int32_t below_twice = 0; below_twice < 2;) {   // until it is as far down as it is high, and once more
        const Exact now = (Exact)*PULL * STEP + rises;
        rises = kept(now);
        is = {kept((Exact)step_x + is.x), kept(now * STEP + is.y), kept((Exact)step_z + is.z)};
        in<float>(self, LASTS) = kept((Exact)in<float>(self, LASTS) + STEP);
        path->has_room(*many, *many + 0x40);
        path->all[(*many)++].is = is;
        if ((Exact)in<float>(self, HIGH) - in<float>(self, LOW) > is.y) below_twice++;
    }

    const Place aside = part_of(side_of(way), A_BIT);
    const Place &one = in<Place>(self, ONE_SIDE), &other = in<Place>(self, OTHER_SIDE);
    const Place &from = path->all[*many - 3].is;
    const auto one_edge = [&](const Place &at) { return Place{kept((Exact)one.x + at.x - aside.x), kept((Exact)one.y + at.y - aside.y), kept((Exact)kept((Exact)one.z + at.z) - aside.z)}; };
    const auto other_edge = [&](const Place &at) { return Place{kept((Exact)other.x + at.x + aside.x), kept((Exact)other.y + at.y + aside.y), kept((Exact)kept((Exact)other.z + at.z) + aside.z)}; };
    const Place one_from = one_edge(from), other_from = other_edge(from);
    Spots &edges = in<Spots>(self, EDGES);
    int32_t &edges_many = in<int32_t>(self, EDGES_MANY);
    if (edges_many >= edges.room - 1) tell(0x417a20, &edges, edges_many + 4);
    *(Bits *)&edges.all[edges_many++].is = *(const Bits *)&one_from;
    *(Bits *)&edges.all[edges_many++].is = *(const Bits *)&other_from;

    const Place &to = path->all[*many - 2].is;
    const float one_x = kept((Exact)one.x + to.x - aside.x);
    const Exact one_y = (Exact)one.y + to.y - aside.y, one_z = (Exact)kept((Exact)one.z + to.z) - aside.z;
    const Place other_to = other_edge(to);
    Place one_way = {kept((Exact)one_x - one_from.x), kept(one_y - one_from.y), 0}, other_way = off_from(other_to, other_from);
    const Exact one_way_z = one_z - one_from.z, one_long = root(squared<21>(one_way.x, one_way.y, one_way_z));
    const float one_length = kept(one_long), other_length = kept(root(squared<21>(other_way.x, other_way.y, other_way.z)));
    one_way.z = kept(made_one(one_way.x, one_way.y, one_way_z, one_long));
    other_way.z = kept(made_one(other_way.x, other_way.y, other_way.z, other_length));

    void *const pools = called<void *>(0x436770);
    float off = 0;   // (the second's stays when it finds one)
    const bool one_falls_in = tell(0x944250, pools, &one_from, &one_way, &off) != 0, other_falls_in = tell(0x944250, pools, &other_from, &other_way, &off) != 0;
    if (one_falls_in && off <= one_length && other_falls_in && off <= other_length) return true;
    *speed = kept((Exact)*speed + 1.0f);
    return false;
}

// ---- 0xb66290 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact long_is(const Place &v) { return root(squared<21>(v.x, v.y, v.z)); }
void __thiscall goes_that_way(uint8_t *self, const Place *wanted, float seconds, uint8_t *thing, uint32_t with) {
    g_repeats_zzzzzzzy++;
    enum Goer : uint32_t {
        HOW_FAST = 0x74, PUSHED_X = 0x7c, PUSHED_Z = 0x80, PUSHED_BACK_X = 0x84, PUSHED_BACK_Z = 0x88, HEADS = 0x90, IS_CROWDED = 0xbd, TURNS_LEFT = 0xbe, UNKNOWN_BF = 0xbf, HAS_ROOM = 0xc0, IS_LED = 0xfd
    };
    enum : uint32_t { ITS_POSE = 0x50, ITS_SHAPE = 0xe4, HOW_LARGE = 0x10, MANY_NEAR = 6 };
    const float SAME = 0.9f, PUSHES = 0.02f;
    const Matrix pose = in<Matrix>(thing, ITS_POSE);
    const Place &is = pose.place();
    const Bits was = pose.bits();
    Place way = *wanted;
    grid_known();
    Bits turn[3][2];   // (three rows of four, the last of each not used)
    uint32_t *const rows = (uint32_t *)turn;
    for (uint32_t r = 0; r < 3; r++) memcpy(rows + r * 4, &pose.all[r * 4], sizeof(Bits));
    const uint32_t large = in(in<void *>(thing, ITS_SHAPE), HOW_LARGE);
    for (const uint32_t at : (const uint32_t[]){PUSHED_X, PUSHED_Z, PUSHED_BACK_X, PUSHED_BACK_Z}) in(self, at) = 0;
    const int32_t others = tell<int32_t>(0xb63260, self, thing, with);
    self[UNKNOWN_BF] = 0;
    if (others < (int32_t)MANY_NEAR) self[HAS_ROOM] = 1;

    Place &heads = in<Place>(self, HEADS);   // mostly as before, a little that way, and away from those who are near
    const Exact ahead = made_one(way.x, way.y, way.z, long_is(way));
    const Exact x = ((Exact)in<float>(self, PUSHED_Z) - in<float>(self, PUSHED_BACK_Z)) * PUSHES + way.x;
    const float z = kept(((Exact)in<float>(self, PUSHED_X) - in<float>(self, PUSHED_BACK_X)) * PUSHES + ahead);
    const float same_y = kept((Exact)heads.y * SAME), same_z = kept((Exact)heads.z * SAME);
    way = {kept((Exact)heads.x * SAME + x), kept((Exact)same_y + way.y), kept((Exact)same_z + z)};
    const Place &looks = *(const Place *)(rows + 8);
    if (long_is(way) > 0 && root(squared<210>(looks.x, looks.y, looks.z)) > 0) {
        const auto angle = [](const Place &of) { return kept(((Exact(__fastcall *)(const Place *))0xb2e960)(&of)); };
        const float its = angle(way), now = angle(looks);
        if (((Exact(__stdcall *)(float, float))0xb2e940)(now, its) > *(const double *)0xf9b140) {   // too sharp: to one side first
            const Place &up = *(const Place *)0x10f2ea0;
            const Place &a = self[TURNS_LEFT] ? up : way, &b = self[TURNS_LEFT] ? way : up;
            const Exact side_x = (Exact)a.y * b.z - (Exact)a.z * b.y, side_y = (Exact)a.z * b.x - (Exact)a.x * b.z;
            const float side_z = kept((Exact)a.x * b.y - (Exact)a.y * b.x), by = kept((Exact)others * 20.0f);
            const float aside_x = kept(side_x * by);
            const Exact aside_y = side_y * by, aside_z = (Exact)side_z * by;
            const Exact scale = long_is(way) * 100.0f / (root(squared<21>(aside_x, aside_y, aside_z)) + *(const float *)0xf26e2c);
            way = {kept((Exact)kept(scale * aside_x) + way.x), kept((Exact)kept(scale * aside_y) + way.y), kept(scale * aside_z + way.z)};
        }
    }
    if (self[IS_CROWDED]) *(Bits *)&way = in<Bits>(self, HEADS);
    else in<Bits>(self, HEADS) = *(const Bits *)&way;
    if (!self[IS_LED]) tell(0xb61800, self, &way, large, rows, seconds);
    in<Bits>(self, HEADS) = *(const Bits *)&way;
    const Exact further = made_one(way.x, way.y, way.z, long_is(way));
    const float fast = in<float>(self, HOW_FAST), fast_x = kept((Exact)way.x * fast), fast_y = kept((Exact)way.y * fast);
    const Exact step_x = (Exact)fast_x * seconds;
    const float step_y = kept((Exact)fast_y * seconds), step_z = kept((Exact)fast * further * seconds);
    way = {kept(step_x), step_y, step_z};
    const Place next = {kept((Exact)is.x + step_x), kept((Exact)step_y + is.y), kept((Exact)step_z + is.z)};
    tell(0xb651d0, self, &was, &next, rows, &way, wanted, thing, seconds, with);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9278d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZY::RoomAhead", 0x9278d0, first_0x9278d0, (&room_ahead), &g_repeats_zzzzzzzy);
static const uint8_t first_0xa17a40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZY::BirdSettles", 0xa17a40, first_0xa17a40, (&bird_settles), &g_repeats_zzzzzzzy);
static const uint8_t first_0x6ac080[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZY::SceneInWindow", 0x6ac080, first_0x6ac080, (&scene_in_window), &g_repeats_zzzzzzzy);
static const uint8_t first_0x91a5d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x8b, 0x55};
REWRITE("RepeatsZZZZZZZY::LeapPlanned", 0x91a5d0, first_0x91a5d0, (&leap_planned), &g_repeats_zzzzzzzy);
static const uint8_t first_0xb66290[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZY::GoesThatWay", 0xb66290, first_0xb66290, (&goes_that_way), &g_repeats_zzzzzzzy);
