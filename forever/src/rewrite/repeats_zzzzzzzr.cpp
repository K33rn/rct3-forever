// Whether there is a reason to say a piece of advice, an animal that goes up to another over the squares it may walk on, and how a car is moving
// kept with what it is on (tested by tools/equiv/tests/repeats_zzzzzzzr.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzr;

// ---- 0xa5a840 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { RIDES = 0x12f4e4c, STATISTICS = 0x1306194, ANIMALS = 0x13ceee8 };
uint8_t *statistics() {
    uint8_t *const its = at<uint8_t *>(STATISTICS);
    return its ? its : called<uint8_t *>(0x708520);
}
enum Series : uint32_t { GUESTS = 0x60, PRESTIGE = 0x128, WORTH = 0x13c };   // (each with which month is the last, after it)
float latest(Series which) {
    enum : uint32_t { LAST = 4 };
    uint8_t *const its = statistics();
    return in<const float *>(its, which)[in<int32_t>(its, which + LAST)];
}
Exact share_who_think(uint32_t what) { return of<Exact>(0x49ade0, (const void *)what); }
int32_t many_who_think(uint32_t what) { return of<int32_t>(0x49ad30, (const void *)what); }
enum Thought : uint32_t { LITTERED = 3, TOO_DEAR = 4, LOST = 8, NO_TOILET = 0xe, DIRTY = 0xf };
int32_t many_who_mind_the_dirt() {
    const int32_t dirty = many_who_think(DIRTY), smells = many_who_think(NO_TOILET);
    return dirty + smells + many_who_think(LITTERED);
}
int32_t rides_of(uint32_t kind) { return tell<int32_t>(0x4cd590, at<void *>(RIDES), kind); }
int32_t rides_older_than(float age) { return tell<int32_t>(0x4cd660, at<void *>(RIDES), age); }
Exact how_good_rides_are() { return of<Exact>(0x4cd6e0, at<void *>(RIDES)); }
bool now_and_then(float once_in, float among) { return !(luck() * once_in > among); }   // (the oftener the more there are)
bool __thiscall is_to_be_said(uint8_t *self, uint32_t which) {
    g_repeats_zzzzzzzr++;
    enum Advisor : uint32_t { SAID = 0x68, SMALL_ONES = 0x7c, LARGE_ONES = 0x80 };
    enum ItsPark : uint32_t { HELP_OFF = 0x68, TICKETS = 0x114 };
    enum What : uint32_t {
        LITTER_SOON, LITTER_NOW, TICKETS_TOO_DEAR, TICKETS_TOO_CHEAP, NEEDS_FOOD, TOO_MUCH_FOOD, TOO_EXCITING, IS_IN_A_BAD_WAY, GUESTS_ARE_LOST, NEEDS_RIDES, NEEDS_BINS, NEEDS_STALLS, MANY_KINDS, MANY_COASTERS, FINE_COASTERS, OLD_RIDES,
        SAME_FOURTH, SAME_THIRD, SAME_SECOND, SAME_FIFTH, SAME_SIXTH, SAME_SEVENTH, HAPPY_GUESTS, WORKS_HARD, MANY_SMALL, WORKS_HARDER, SAME_EIGHTH, SAME_NINTH, ANIMALS_HUNGRY, ANIMALS_LOOSE, ANIMALS_MANY
    };
    enum : uint32_t { FOOD = 7, STALL = 0xb };
    const float A_128TH = 0.0078125f;
    const int32_t food = rides_of(FOOD), stalls = rides_of(STALL);
    const int32_t kinds_of_food = of<int32_t>(0x4cd820, at<void *>(RIDES));
    const int32_t guests = whole(latest(GUESTS));
    const int32_t rides = of<int32_t>(0x4ce790, at<void *>(RIDES)), coasters = of<int32_t>(0x4ce800, at<void *>(RIDES));
    const auto said = [self](uint32_t any_of) { return (in(self, SAID) & any_of) != 0; };
    const auto many_of_one = [](uint32_t kind) { return tell<int32_t>(0x4cd9a0, at<void *>(RIDES), kind, 0.4f, 0u) >= 6; };
    const auto is_helped = [](uint32_t how) { return (in(the_park(), HELP_OFF) >> how & 1) == 0; };
    switch (which) {
    case LITTER_SOON: {
        if (said(0x82) || guests < 200 || !now_and_then(500, kept(guests))) return false;
        const uint32_t since = in(times(), 0x48);
        const int32_t litter = ((int32_t(__fastcall *)(uint32_t, uint32_t, uint32_t))0x79c1a0)(1, 0, since);
        return guests >= litter * 10 && share_who_think(6) > 0.015625f && many_who_mind_the_dirt() <= 5;
    }
    case LITTER_NOW: {
        if (said(0x501)) return false;
        float share = kept(share_who_think(DIRTY));
        share = kept(share_who_think(NO_TOILET) + share);
        return share_who_think(LITTERED) + share >= 0.0625f;
    }
    case TICKETS_TOO_DEAR: {
        if (said(8) || !is_helped(0) || !is_helped(1)) return false;
        uint8_t *const park = the_park();
        return (Exact)in<int32_t>(park, TICKETS) > latest(WORTH);
    }
    case TICKETS_TOO_CHEAP: {
        if (said(0x84) || !is_helped(0) || latest(WORTH) < 100.0f) return false;
        uint8_t *const park = the_park();
        const Exact half = (Exact)latest(WORTH) * 0.5f;
        return half > (Exact)(in<int32_t>(park, TICKETS) + 10);
    }
    case NEEDS_FOOD: return !said(0x20) && !(share_who_think(TOO_DEAR) > 0.25f) && food >= 7 && kinds_of_food >= 4 && !((Exact)latest(GUESTS) * A_128TH > (Exact)food);
    case TOO_MUCH_FOOD: return !said(0x10) && kinds_of_food <= 4 && !((Exact)latest(GUESTS) * A_128TH < (Exact)food) && share_who_think(TOO_DEAR) > 0.3f;
    case TOO_EXCITING: return !said(0x80) && tell<int32_t>(0x4cd910, at<void *>(RIDES), 5.0f, 5.0f) >= 6;
    case IS_IN_A_BAD_WAY: {
        if (said(8) || latest(PRESTIGE) > 500.0f) return false;
        static const uint32_t FIRST_ONES[] = {0xb6, 0xb4, 0x69, 0x2d, 0x2c, 0x28, 0x1b};
        float share = 0;
        for (const uint32_t what : FIRST_ONES) share = kept(share_who_think(what) + share);
        return share_who_think(NO_TOILET) + share > 0.25f;
    }
    case GUESTS_ARE_LOST: return !said(0x82) && share_who_think(LOST) > A_128TH && many_who_mind_the_dirt() <= 15;
    case NEEDS_RIDES:
        if (said(0x3c00000) || !now_and_then(500, kept(guests)) || rides < 5 || !now_and_then(12, kept(rides))) return false;
        return many_who_think(NO_TOILET) <= 2 && in<int32_t>(self, LARGE_ONES) + in<int32_t>(self, SMALL_ONES) <= 2 && !of(0x4cd600, at<void *>(RIDES)) && how_good_rides_are() > 80.0f;
    case NEEDS_BINS: {   // what the guests carry, all of it asked for at once
        if (said(2) || many_who_mind_the_dirt() > 10) return false;
        struct { uint32_t unknown[3]; int32_t many[4]; } carried;
        of(0xa5a730, &carried);
        if (!at(PEOPLE))
            if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
        tell(0x7b5010, at<void *>(PEOPLE), &carried);
        int32_t all = 0;
        for (const int32_t many : carried.many) {
            if (!many) return false;
            all += many;
        }
        return all * 32 > whole(latest(GUESTS)) && rides_older_than(25) <= 0;
    }
    case NEEDS_STALLS: return stalls >= 4 && !((Exact)latest(GUESTS) * A_128TH > (Exact)stalls) && share_who_think(0xc) < 0.25f;
    case MANY_KINDS: {
        if (said(0x80)) return false;
        int32_t many = 0;
        for (const uint32_t kind : (const uint32_t[]){3, 0xf, 0x10, 0x11}) many += rides_of(kind);
        return many >= 6;
    }
    case MANY_COASTERS: return rides_of(2) >= 6;
    case FINE_COASTERS: return !said(0x8000) && coasters >= 5 && now_and_then(20, kept(coasters)) && !rides_older_than(15) && how_good_rides_are() > 75.0f;
    case OLD_RIDES: return !said(0x4000) && rides >= 3 && now_and_then(10, kept(rides)) && (rides_older_than(75) > 2 || rides_older_than(30) > 6 || how_good_rides_are() < 40.0f);
    case SAME_FOURTH: return many_of_one(3);
    case SAME_THIRD: return many_of_one(2);
    case SAME_SECOND: return many_of_one(1);
    case SAME_FIFTH: return many_of_one(4);
    case SAME_SIXTH: return many_of_one(5);
    case SAME_SEVENTH: return many_of_one(6);
    case SAME_EIGHTH: return many_of_one(7);
    case SAME_NINTH: return many_of_one(8);
    case HAPPY_GUESTS: return many_who_think(0xb4) > 15;
    case WORKS_HARD: return in<int32_t>(self, LARGE_ONES) * 3 + in<int32_t>(self, SMALL_ONES) > 20;
    case MANY_SMALL: return in<int32_t>(self, SMALL_ONES) > 10;
    case WORKS_HARDER: return in<int32_t>(self, LARGE_ONES) * 3 + in<int32_t>(self, SMALL_ONES) > 50;
    case ANIMALS_HUNGRY: return of<uint8_t>(0xb6cd90, at<void *>(ANIMALS)) != 0;
    case ANIMALS_LOOSE: return of<uint8_t>(0xb6ce40, at<void *>(ANIMALS)) != 0;
    case ANIMALS_MANY: return tell<int32_t>(0xb6cbd0, at<void *>(ANIMALS), 40.0f, 0u) > 4;
    }
    return false;
}

// ---- 0xb19e20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t standing_on(uint8_t column, uint8_t row) {   // what stands on a square of the park (-1 off it)
    enum : uint32_t { ACROSS = 0x64, ALONG = 0x68, ALL = 0x6c, EACH = 6 };
    uint8_t *const park = called<uint8_t *>(0x491140);
    const int32_t across = in<int32_t>(park, ACROSS);
    return column >= across || row >= in<int32_t>(park, ALONG) ? -1 : in<const int32_t *>(park, ALL)[(across * row + column) * EACH];
}
struct Built {   // what is built on each square: found out when it is first asked for, and kept
    enum : uint32_t { IT = 0x12f468c, ACROSS = 8, FLAGS = 0x10, HEIGHTS = 0x30 };
    enum : uint16_t { SEEN_THROUGH_IS_KNOWN = 0x40, IS_SEEN_THROUGH = 0x80, HEIGHT_IS_KNOWN = 0x100, IS_BUILT_ON = 0x200, BUILT_ON_IS_KNOWN = 0x400 };
    static uint8_t *it() { return at(IT) ? at<uint8_t *>(IT) : called<uint8_t *>(0x494470); }
    // level ground that belongs to one's own, and that may be walked on
    static bool is_level(int32_t own, uint32_t column, uint32_t row) {
        uint8_t *const all = it();
        const auto which = [&] { return in<uint32_t>(all, ACROSS) * row + column; };
        uint16_t &flags = in<uint16_t *>(all, FLAGS)[which()];
        const auto known = [&](uint32_t function, uint32_t is_so, uint32_t is_known) {
            if (!(flags & is_known)) flags |= tell<uint8_t>(function, all, column, row) ? is_known | is_so : is_known;
            return (flags & is_so) != 0;
        };
        if (!known(0x494920, IS_BUILT_ON, BUILT_ON_IS_KNOWN) || tell<int32_t>(0x4948d0, all, column, row) != own) return false;
        if (!(flags & HEIGHT_IS_KNOWN)) {
            flags |= HEIGHT_IS_KNOWN;
            float &height = in<float *>(all, HEIGHTS)[which()];
            height = kept(tell<Exact>(0x492ed0, all, column, row));
        }
        if (in<const float *>(all, HEIGHTS)[which()] > 0) return false;
        return known(0x492730, IS_SEEN_THROUGH, SEEN_THROUGH_IS_KNOWN);
    }
};
enum Approach : uint32_t {
    GOING = 0x60, GONE_FOR = 0x68, IS_MET = 0xc1, LOOKS_AWAY = 0xfd, STAGE = 0x110, WHO = 0x114, ITS_PLACE = 8, ITS_LENGTH = 0x10, GOES_TO_WHOM = 0x134, SINCE = 0x144, WAITED = 0x148
};
uint32_t __thiscall goes_up_to(uint8_t *self, float time, uint8_t *body) {   // 1 when that is over: too far off for too long, or no way there
    g_repeats_zzzzzzzr++;
    enum Body : uint32_t { AHEAD = 0x70, PLACE = 0x80, BODY_POSE = 0x50, MOVES = 0xe4 };
    enum : uint32_t { IS_A_PLACE = 0x13ce74c, IS_GONE = 0xac, GIVES_UP = 0x1d0, IS_TOLD = 0xc, ARRIVES = 7, IS_DONE = 2, OBJECT = 0xc };
    enum Stages : uint32_t { LOOKS, GOES };
    float &since = in<float>(self, SINCE);
    since = kept((Exact)time + since);
    uint8_t *const holder = self + GOES_TO_WHOM;
    if (!in(in<void *>(holder, 0), OBJECT)) return 1;
    if (const uint8_t *const other = part_of(holder, ANIMAL); other && other[IS_GONE]) return 1;
    const auto own = [self] { return reference(self, WHO).its<ANIMAL>(); };
    if (own() && own()[IS_GONE]) return 1;
    void *const target = in(in<void *>(holder, 0), OBJECT) ? part_of(holder, IS_A_PLACE) : nullptr;
    const auto target_is = [target](Place &room) { return ask<const Place *>(target, ITS_PLACE, &room); };
    const Place &here = in<Place>(body, PLACE), &ahead = in<Place>(body, AHEAD);
    const uint32_t stage = in(self, STAGE);
    if (stage > GOES) return 0;
    if (stage == LOOKS) {
        if (in(self, GOING) == IS_DONE) in(self, WAITED) = 0;
        else {
            const Exact waited = (Exact)time + in<float>(self, WAITED);
            in<float>(self, WAITED) = kept(waited);
            if (waited > 6.0f) {
                own()[GIVES_UP] = 1;
                return 1;
            }
        }
        const Place was = here, way = ahead;
        Place room, other_room, to = {0, 0, 1};
        {
            const Place &its = *target_is(room);
            const Exact x = (Exact)its.x - was.x;
            const float y = kept((Exact)its.y - was.y), z = kept((Exact)its.z - was.z);
            const Exact far_off = root((x * x + (Exact)z * z) + (Exact)y * y);
            if (far_off != 0) {
                const float by = kept(1.0f / far_off);
                to = {kept(x * by), kept((Exact)y * by), kept((Exact)z * by)};
            }
        }
        const auto squares = [](Exact x, Exact y, Exact z) { return (z * z + y * y) + x * x; };
        const Place &its = *target_is(other_room);
        const bool is_near = squares((Exact)was.x - its.x, (Exact)was.y - its.y, (Exact)was.z - its.z) < 64.0f;
        if (!is_near || !(squares((Exact)to.x - way.x, (Exact)to.y - way.y, (Exact)to.z - way.z) < 0.4f)) {   // (or it does not face that way yet)
            if (since > 180.0f) return 1;
            Place unused;
            target_is(unused);
            return tell(0xb66290, self, &to, time, body, ask(target, ITS_LENGTH));
        }
        self[IS_MET] = 1;
        in(self, GONE_FOR) = 0;
        in(self, STAGE) = GOES;
    }
    Turn turn = UNTURNED;
    for (uint32_t r = 0; r < 3; r++) memcpy(turn.rows[r], body + BODY_POSE + r * 0x10, sizeof(Bits));
    const Place was = here;
    Place to, room, other_room;
    {
        const Place &its = *target_is(room);
        const Exact x = (Exact)its.x - was.x, z = (Exact)its.z - was.z;
        const float y = kept((Exact)its.y - was.y);
        const Exact far_off = root((z * z + (Exact)y * y) + x * x);
        if (far_off == 0) to = {0, 0, 1};
        else {
            const Exact by = 1.0f / far_off;
            to = {kept(by * x), kept((Exact)y * by), kept(z * by)};
        }
    }
    Place faces = to;
    // so far before it that its head is there, and a part of the way at each step while the move lasts
    const Place &front = turn.row(2);
    const Place head = {kept((Exact)front.x * 1.5f), kept((Exact)front.y * 1.5f), kept((Exact)front.z * 1.5f)};
    const Place &its = *target_is(other_room);
    const Exact goal_x = (Exact)its.x - head.x;
    const float goal_y = kept((Exact)its.y - head.y), goal_z = kept((Exact)its.z - head.z);
    self[LOOKS_AWAY] = 0;
    const void *const move = in<void *>(in<void *>(in<void *>(body, MOVES), 4), 0x10);
    const Place whole_way = {kept(goal_x - was.x), kept((Exact)goal_y - was.y), kept((Exact)goal_z - was.z)};
    const Exact left = (Exact)in<float>((void *)move, 0xc) - in<float>(self, GONE_FOR);
    const float time_left = kept(left);
    Place next = {kept(goal_x), goal_y, goal_z};
    if (left > 0.01f && self[IS_MET]) {
        const Exact far_off = root(((Exact)whole_way.z * whole_way.z + (Exact)whole_way.y * whole_way.y) + (Exact)whole_way.x * whole_way.x);
        Exact step = far_off * ((Exact)time / time_left);
        if (__builtin_fabsl(step) > 1.0f) step = 1;
        const float x = kept(step * to.x), y = kept(step * to.y);
        next = {kept((Exact)x + was.x), kept((Exact)y + was.y), kept(step * to.z + was.z)};
    }
    // only over squares of one's own, one to the next
    Cell from, into;
    uint8_t *const grid = grid_known();
    tell(0x8bcc90, grid, was.x, was.z, &from.x, &from.z);
    const int32_t stands_on = from.x < grid[ACROSS] && from.z < grid[ALONG] ? standing_on(from.x, from.z) : -1;
    tell(0x8bcc90, grid, next.x, next.z, &into.x, &into.z);
    if (!Built::is_level(stands_on, into.x, into.z)) return 1;
    if (!tell<uint8_t>(0x493200, Built::it(), (uint32_t)from.x, (uint32_t)from.z, (uint32_t)into.x, (uint32_t)into.z)) return 1;
    ((void(__fastcall *)(const void *, void *, float))0xb1c940)(&front, &faces, time);
    // turned that way, upright
    const Exact none_of_y = (Exact)faces.y * 0.0f;
    const Exact side_x = (Exact)faces.z - none_of_y, side_y = (Exact)faces.x * 0.0f - (Exact)faces.z * 0.0f, side_z = none_of_y - faces.x;
    Place up = {kept((Exact)faces.y * side_z - side_y * faces.z), kept((Exact)faces.z * side_x - side_z * faces.x), 1};
    const Exact up_z = side_y * faces.x - (Exact)faces.y * side_x;
    const Exact length = root((up_z * up_z + (Exact)up.y * up.y) + (Exact)up.x * up.x);
    if (length != 0) {
        const Exact by = 1.0f / length;
        up = {kept(by * up.x), kept(by * up.y), kept(up_z * by)};
    }
    turn.square(&faces, &up);
    in<Matrix>(body, BODY_POSE) = placed_at(turn, &next);
    if (!self[IS_MET]) {
        uint8_t *const its_own = own();
        if (ask<uint8_t>(target, IS_TOLD, (uint32_t)ARRIVES, its_own)) return 1;
        in(self, STAGE) = LOOKS;
    }
    return 0;
}

// ---- 0x516e90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Motion {   // in the park's directions, and in one's own
    Place all;
    uint32_t unused;
    Place own;
    static Place seen_from(const Turn &turn, const Place &all) {
        const auto along = [&](const Place &row) { return kept(((Exact)all.z * row.z + (Exact)all.y * row.y) + (Exact)all.x * row.x); };
        return {along(turn.row(0)), along(turn.row(1)), along(turn.row(2))};
    }
};
void __thiscall car_moved(uint8_t *self, void *car, float time, uint32_t along, uint8_t is_backwards, float speed, const Bits *place, const Turn *turn, const Bits *other_place, void *piece, void *next_piece) {
    g_repeats_zzzzzzzr++;
    enum Kept : uint32_t {
        ALONG = 8, IS_BACKWARDS = 0xc, SPEED = 0x10, PLACE = 0x20, TURN = 0x30, OTHER_PLACE = 0x70, OTHER_TURN = 0x80, IS_KNOWN = 0xc0, MOVES = 0xd0, MOVES_IS_KNOWN = 0xf0, PUSHED = 0x100, PUSHED_AS_RIDER = 0x120, PUSHED_IS_KNOWN = 0x130,
        PIECE = 0x138, NEXT_PIECE = 0x154, PIECE_KEPT = 0xf35618, KEEPS = 0x4e6410
    };
    enum : uint32_t { LAST_TIME = 0x10ee444, ONCE_BY_IT = 0x10ee440, RIDERS_MANY = 0x7b4, RIDER_POSE = 0x50e6a0 };
    if (time <= 0) return;
    if (self[IS_KNOWN]) {
        if (time != at<float>(LAST_TIME)) {   // (the same for every car at a time)
            at<float>(ONCE_BY_IT) = kept(1.0f / (Exact)time);
            at<float>(LAST_TIME) = time;
        }
        const Place &front = turn->row(2);
        Place moves = {kept((Exact)speed * front.x), kept((Exact)speed * front.y), kept((Exact)speed * front.z)};
        if (self[IS_BACKWARDS]) moves = {-moves.x, -moves.y, -moves.z};
        Motion &motion = in<Motion>(self, MOVES);
        if (self[MOVES_IS_KNOWN]) {   // how it is pushed: how much that has changed in the time
            Motion &pushed = in<Motion>(self, PUSHED);
            const Place &was = motion.all;
            const Exact more_z = (Exact)moves.z - was.z;
            const float more_y = kept((Exact)moves.y - was.y), more_x = kept((Exact)moves.x - was.x), by = at<float>(ONCE_BY_IT);
            pushed.all = {kept((Exact)more_x * by), kept((Exact)more_y * by), kept(more_z * by)};
            pushed.own = Motion::seen_from(*turn, pushed.all);
            if (in<int32_t>(car, RIDERS_MANY) > 0) {
                Matrix room;
                in<Place>(self, PUSHED_AS_RIDER) = Motion::seen_from(turn_in(*tell<const Matrix *>(RIDER_POSE, car, &room, 0u)), pushed.all);
            } else in<Bits>(self, PUSHED_AS_RIDER) = *(const Bits *)&pushed.own;
            self[PUSHED_IS_KNOWN] = 1;
        }
        motion.all = moves;
        motion.own = Motion::seen_from(*turn, motion.all);
        self[MOVES_IS_KNOWN] = 1;
    }
    in<float>(self, SPEED) = speed;
    in(self, ALONG) = along;
    self[IS_BACKWARDS] = is_backwards;
    const auto kept_at = [self, turn](uint32_t where, const Bits &is, uint32_t turned) {
        in<Bits>(self, where) = is;
        Turn &to = in<Turn>(self, turned);
        for (uint32_t r = 0; r < 3; r++) memcpy(to.rows[r], turn->rows[r], sizeof(Bits));
        to.times = turn->times;
    };
    kept_at(PLACE, *place, TURN);
    kept_at(OTHER_PLACE, *other_place, OTHER_TURN);
    kept_anew(self + PIECE, PIECE_KEPT, piece, KEEPS);
    kept_anew(self + NEXT_PIECE, PIECE_KEPT, next_piece, KEEPS);
    self[IS_KNOWN] = 1;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa5a840[] = {0x6a, 0xff, 0x68, 0x23, 0x26, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZR::IsToBeSaid", 0xa5a840, first_0xa5a840, (&is_to_be_said), &g_repeats_zzzzzzzr);
static const uint8_t first_0xb19e20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x24, 0x01, 0x00, 0x00, 0xd9, 0x45};
REWRITE("RepeatsZZZZZZZR::GoesUpTo", 0xb19e20, first_0xb19e20, (&goes_up_to), &g_repeats_zzzzzzzr);
static const uint8_t first_0x516e90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x83, 0x9a, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZR::CarMoved", 0x516e90, first_0x516e90, (&car_moved), &g_repeats_zzzzzzzr);
