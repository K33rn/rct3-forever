// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): a car's step along its track,
// an animal's step of time.
#include "exact_math.h"
#include "in_place_call.h"
#include "repeats.h"
#include <float.h>

namespace {

volatile long g_repeats_zc;

// ---- a car going on ----------------------------------------------------------------------------------------------------------------------------
// A car's step along the track: where its front is (and its back, when it stands on two places), how it is turned, what it drives over,
// then its body, its riders and everything that is moved with it.
struct Matrix34 { float rows[4][4]; };
struct Point { float x, y, z; };
struct Turned {   // three directions, and how often they were turned since they were last made square
    float rows[3][4];
    int32_t times;

    void square() { tell(0xbedac0, this, rows[2], rows[1]); }
    void turn(float angle) {
        tell(0xbeddc0, this, angle);
        if (++times <= 100) return;
        square();
        times = 0;
    }
    void set(const float (*from)[4]) {
        for (int row = 0; row < 3; row++)
            for (int i = 0; i < 3; i++) rows[row][i] = from[row][i];
    }
    static Turned none() { return {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, 0}; }
    static Turned squared_from(const float (*from)[4]) {
        Turned made = none();
        for (float (&row)[4] : made.rows) row[3] = __FLT_MAX__;
        made.set(from);
        made.square();
        made.times = 0;
        return made;
    }
};
struct CarGoes {
    enum : uint32_t {
        THE_TRAIN = 0x12f537c, THE_RIDER = 0x12f515c, TRAIN = 0x16c, ON_TRACK = 0x190, WEIGHT = 0x194, WAS_AT = 0x198, HAS_PLACE = 0x250, GOING = 0x290, HAS_GOING = 0x2c0, RIDERS = 0x310, RIDER_COUNT = 0x314,
        IS_SPUN = 0x3b0, IS_BACK_SPUN = 0x3b1, PLACE = 0x3b4, BACK_PLACE = 0x3b8, RATE = 0x3bc, BACK_RATE = 0x3c0, GEAR = 0x3c4, GEAR_RATE = 0x3c8, IN_GEAR = 0x3cc, IS_BACK_IN_GEAR = 0x3cd, FRONT_RATE = 0x3d0, REAR_RATE = 0x3d4,
        STATE = 0x384, LEANS = 0x3a0, MODEL = 0x404, BODY = 0x418, KIND = 0x414, FRAME = 0x420, SEAT_BONE = 0x740, HAS_BACK = 0x744, AHEAD = 0x74c, BEHIND = 0x750, BETWEEN = 0x754, OFF = 0x780, FRONT = 0x7e0, FRONT_TURNED = 0x7f0,
        BACK = 0x830, BACK_TURNED = 0x840, SHOWN_GEARS = 0x884
    };
    enum State : uint32_t { RESTING = 4, READY = 5, OFF_TRACK = 6, STUCK = 7 };
    enum : uint32_t { TRACK_KIND = 0x10, TRACK_FLAGS = 0x18, SPINS = 0x10000, HAS_GEARS = 0x400000 };
    uint8_t *const self;
    const float time, train_at;
    const uint32_t is_backwards;
    const float gain;
    const uint32_t size;
    float &pushed, &squeezed;
    uint8_t *line = nullptr, *ride = nullptr, *piece = nullptr, *back_piece = nullptr, *here = nullptr;
    void *was_on = nullptr, *back_was_on = nullptr;
    float length = 0, was_at = 0;
    uint32_t gear = 0, back_gear = 0;
    bool has_wheels = false;
    Turned turned = Turned::none();
    float middle[4], centre[3];

    template <class T> T &its(uint32_t at) const { return field<T>(self, at); }
    bool backwards() const { return (uint8_t)is_backwards != 0; }
    uint8_t *train() const { return kept_part<THE_TRAIN>(self + TRAIN); }
    void becomes(State state) const { tell(0x525a50, self, (uint32_t)state); }
    void leaves_track() const {
        if (its<uint32_t>(STATE) != OFF_TRACK) becomes(OFF_TRACK);
    }
    static uint8_t *track_of(uint8_t *on) { return ask<uint8_t *>(on + 0x40, 0x94); }
    uint8_t *track() const { return self + ON_TRACK; }

    void go_round(float &place) const {   // (a closed line has no end)
        if (!of<uint8_t>(0x5d97a0, line)) return;
        if (!(place < length)) place = kept((Exact)place - length);
        else if (place < 0) place = kept((Exact)length + place);
    }
    struct Joint { uint32_t left, right; };
    void *wheel(Joint joint) const { return has_wheels && its<uint32_t>(joint.left) ? self + joint.right : nullptr; }
    template <class K> bool found_at(float place, K known, uint32_t point, uint32_t directions, uint8_t *&on, uint32_t in_gear, Joint left, Joint right) const {
        void *const left_wheel = wheel(left), *const right_wheel = wheel(right);
        void *const before = known();
        return tell<uint8_t>(0x5da220, line, place, before, self + point, self + directions, &on, size, in_gear, 0u, right_wheel, 0u, left_wheel) != 0;
    }
    bool find_front() {
        return found_at(its<float>(PLACE), [&] { return of<void *>(0x512080, track()); }, FRONT, FRONT_TURNED, piece, gear, {0x438, 0x480}, {0x4c8, 0x510});
    }
    bool find_back() {
        return found_at(its<float>(BACK_PLACE), [&] { return (void *)piece; }, BACK, BACK_TURNED, back_piece, back_gear, {0x558, 0x5a0}, {0x5e8, 0x630});
    }
    bool fits_on(uint8_t *on, float place, uint32_t point, uint32_t directions) const { return tell<uint8_t>(0x5e0350, line, self, on, place, self + point, self + directions) != 0; }

    void begin();
    bool put_front();
    bool put_back();
    void find_middle();
    void lean() const;
    struct End { uint32_t spun, rate, in_gear, gear_rate; };
    void spins(End end, End other, bool may, const uint8_t *over) const;
    void changes_gear(End end, End other, bool tells) const;
    void drives_over() const;
    void shape() ;
    void weigh() const;
    uint32_t move_riders() const;
    void rest(uint32_t resting) const;
    void go();
};

void CarGoes::begin() {
    line = of<uint8_t *>(0x564420, train());
    of(0x5d4870, line);
    ride = of<uint8_t *>(0x560f80, train());
    of(0xbb3e70, of<void *>(0xbb4280, field<void *>(ride, 0x6f4)));
    pushed = 0;
    squeezed = 0;
    was_on = of<void *>(0x5120f0, track());
    back_was_on = of<void *>(0x512160, track());
    length = field<float>(line, 0x108);
    was_at = its<uint8_t>(HAS_PLACE) ? its<float>(WAS_AT) : 0;
}

bool CarGoes::put_front() {
    float &place = its<float>(PLACE);
    const bool is_free = its<uint8_t>(IS_SPUN) || its<uint8_t>(IS_BACK_SPUN) || its<uint8_t>(IN_GEAR) || its<uint8_t>(IS_BACK_IN_GEAR);
    if (is_free) place = kept((Exact)(its<int32_t>(GEAR) >= 0 ? its<float>(FRONT_RATE) : its<float>(RATE)) * time * gain + place);
    else place = kept(backwards() ? (Exact)train_at - its<float>(BEHIND) : (Exact)its<float>(AHEAD) + train_at);
    go_round(place);

    enum : uint32_t { SPINNING = 2, FIRST_GEAR = 6 };
    gear = its<uint8_t>(IN_GEAR) ? its<uint32_t>(GEAR) + FIRST_GEAR : its<uint8_t>(IS_SPUN) ? SPINNING : 0;
    back_gear = its<uint8_t>(IS_BACK_IN_GEAR) ? its<uint32_t>(GEAR) + FIRST_GEAR : its<uint8_t>(IS_BACK_SPUN) ? SPINNING : 0;
    for (uint32_t i = 0; i < 2; i++) its<uint32_t>(SHOWN_GEARS + i * 4) = gear;
    has_wheels = field<uint8_t>(of<void *>(0x560f80, train()), 0x86d) != 0;

    enum : uint32_t { ON_ITS_WAY_BACK = 0x1e };
    const auto lost = [&] {
        if (field<uint32_t>(train(), 0x60) == ON_ITS_WAY_BACK) of(0x562f70, train());
    };
    if (!find_front()) {
        const uint32_t kind = field<uint32_t>(ride, 0x38c);
        if (kind == 3 || kind == 0xc) {
            if (its<uint32_t>(STATE) != STUCK) becomes(STUCK);
        } else if (its<uint32_t>(STATE) != OFF_TRACK) {
            lost();
            find_front();
            becomes(OFF_TRACK);
        }
        return false;
    }
    if (fits_on(piece, its<float>(PLACE), FRONT, FRONT_TURNED)) return true;
    if (its<uint32_t>(STATE) != OFF_TRACK) {
        lost();
        becomes(OFF_TRACK);
    }
    return false;
}

// Its back is as far behind as it is long, or goes at a rate of its own; the car is turned as the line between them.
bool CarGoes::put_back() {
    Turned &front = its<Turned>(FRONT_TURNED), &back = its<Turned>(BACK_TURNED);
    float &place = its<float>(BACK_PLACE);
    if (!its<uint8_t>(HAS_BACK)) {
        place = its<float>(PLACE);
        turned.set(front.rows);
        turned.times = front.times;
        return true;
    }
    if (of<uint8_t>(0x50b610, self)) place = kept((Exact)(its<int32_t>(GEAR) >= 0 ? its<float>(REAR_RATE) : its<float>(BACK_RATE)) * time * gain + place);
    else place = kept((Exact)(backwards() ? -1.0f : 1.0f) * its<float>(BETWEEN) + its<float>(PLACE));
    go_round(place);
    if (!find_back() || !fits_on(back_piece, place, BACK, BACK_TURNED)) {
        leaves_track();
        return false;
    }
    if (backwards()) back.turn(3.14159274f);

    // up is as the end is that has the only axle to lean by, or as both are
    enum : uint32_t { FRONT_AXLE = 0x674, BACK_AXLE = 0x6c4, LEANS_FREELY = 3 };
    uint8_t *const kind = its<uint8_t *>(KIND);
    const bool has_front = its<uint32_t>(FRONT_AXLE) != 0, has_rear = its<uint32_t>(BACK_AXLE) != 0;
    const bool front_free = field<uint32_t>(kind, 0xcc) == LEANS_FREELY, rear_free = field<uint32_t>(kind, 0xd0) == LEANS_FREELY;
    const float *const up_front = front.rows[1], *const up_back = back.rows[1];
    float up[4];
    up[3] = __FLT_MAX__;
    for (int i = 0; i < 3; i++) {
        if (has_front && front_free && (!has_rear || rear_free)) up[i] = up_back[i];
        else if (has_rear && rear_free && (!has_front || front_free)) up[i] = up_front[i];
        else up[i] = kept((Exact)up_back[i] + up_front[i]);
    }
    const float *const at_front = &its<float>(FRONT), *const at_back = &its<float>(BACK);
    const float along[3] = {kept((Exact)at_front[0] - at_back[0]), kept((Exact)at_front[1] - at_back[1]), kept((Exact)at_front[2] - at_back[2])};
    tell(0x40b190, &turned, along, up);
    track_of(back_piece);
    return true;
}

void CarGoes::find_middle() {
    const float *const at_front = &its<float>(FRONT), *const at_back = &its<float>(BACK), *const off = &its<float>(OFF);
    for (int i = 0; i < 3; i++) middle[i] = its<uint8_t>(HAS_BACK) ? kept((Exact)kept((Exact)at_back[i] + at_front[i]) * 0.5f) : at_front[i];
    middle[3] = __FLT_MAX__;
    const auto &m = turned.rows;
    const auto part = [&](int row, int i) { return (Exact)off[row] * m[row][i]; };
    const Exact x = kept(part(0, 0)) + part(1, 0) + part(2, 0);
    const Exact y = (Exact)kept((Exact)kept(part(0, 1)) + kept(part(1, 1))) + kept(part(2, 1));
    const float z = kept((Exact)kept((Exact)kept(part(0, 2)) + kept(part(1, 2))) + kept(part(2, 2)));
    centre[0] = kept(middle[0] - x);
    centre[1] = kept(middle[1] - y);
    centre[2] = kept((Exact)middle[2] - z);
}

// What the track does to it sideways is taken up little by little.
void CarGoes::lean() const {
    if (!field(its<void *>(KIND), 0x3c)) return;
    enum : uint32_t { KEEPS_STILL = 2 };
    const bool is_flat = !(field<uint8_t>(here, TRACK_FLAGS) & KEEPS_STILL) && !(turned.rows[1][1] < 0.95f);
    const Point way = is_flat ? field<Point>(here, 0xbc) : Point{0, 0, 0};
    Point &leans = its<Point>(LEANS);
    const Exact stays = (Exact)1.0f - time;
    leans = {kept((Exact)kept(stays * leans.x) + kept((Exact)way.x * time)), kept((Exact)kept(stays * leans.y) + kept((Exact)way.y * time)), kept(kept(stays * leans.z) + (Exact)way.z * time)};
    tell(0x50b9b0, self, centre, &turned, gain);
}

// Over track that spins it, and over track with gears: each end by itself, let go when both are off it.
void CarGoes::spins(End end, End other, bool may, const uint8_t *over) const {
    uint8_t &is_spun = its<uint8_t>(end.spun);
    if (may) {
        if (is_spun) return;
        is_spun = 1;
        its<uint32_t>(end.rate) = *(const uint32_t *)(over + 0x88);
    } else if (is_spun) {
        is_spun = 0;
        its<float>(end.rate) = 1;
        if (!its<uint8_t>(other.spun)) tell(0x511130, self, gain);
    }
}
void CarGoes::changes_gear(End end, End other, bool tells) const {
    uint8_t &in_gear = its<uint8_t>(end.in_gear);
    if (field<uint32_t>(here, TRACK_FLAGS) & HAS_GEARS && field<int32_t>(here, 0xe4) >= 2 && field<int32_t>(here, 0x11c) > 0) {
        if (in_gear) return;
        if (tells) tell(0x50b690, self, gain, here);
        const uint32_t rate = its<uint32_t>(GEAR_RATE);
        in_gear = 1;
        its<uint32_t>(end.gear_rate) = rate;
    } else if (in_gear) {
        in_gear = 0;
        its<float>(end.gear_rate) = 1;
        if (its<uint8_t>(other.in_gear)) return;
        its<int32_t>(GEAR) = -1;
        its<float>(GEAR_RATE) = 1;
    }
}
void CarGoes::drives_over() const {
    static constexpr End AT_FRONT = {IS_SPUN, RATE, IN_GEAR, FRONT_RATE}, AT_BACK = {IS_BACK_SPUN, BACK_RATE, IS_BACK_IN_GEAR, REAR_RATE};
    const auto may_spin = [](uint8_t *on) { return of<uint8_t>(0x5c1590, on) != 0; };
    if (piece != was_on) {
        enum : uint32_t { TILTS = 0x1a };
        if (field<uint32_t>(here, TRACK_KIND) == TILTS) of(0x512250, self);
        const bool may = may_spin(piece) && field<uint32_t>(here, TRACK_FLAGS) & SPINS && !(its<uint8_t>(IS_BACK_SPUN) && piece == back_piece);
        spins(AT_FRONT, AT_BACK, may, here);
        changes_gear(AT_FRONT, AT_BACK, true);
    }
    if (back_piece && back_piece != back_was_on) {
        const uint8_t *const there = track_of(back_piece);
        const bool may = may_spin(back_piece) && field<uint32_t>(track_of(back_piece), TRACK_FLAGS) & SPINS && !(its<uint8_t>(IS_SPUN) && piece == back_piece);
        spins(AT_BACK, AT_FRONT, may, there);
        changes_gear(AT_BACK, AT_FRONT, false);   // (the front's track is looked at for both)
    }
}

void CarGoes::shape() {
    enum : uint32_t { TURNS = 0x1c0 };
    if (field<uint8_t>(train(), TURNS)) turned.turn(kept(of<Exact>(0x576b00, train() + TURNS)));
    Matrix34 whole_one = {{{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {centre[0], centre[1], centre[2], 1}}};
    for (int row = 0; row < 3; row++)
        for (int i = 0; i < 3; i++) whole_one.rows[row][i] = turned.rows[row][i];
    if (its<void *>(BODY)) {
        tell(0x869400, its<void *>(BODY), &whole_one);
        tell(0x868000, its<void *>(BODY), time);
    }
    if (uint8_t *const model = its<uint8_t *>(MODEL)) field<Matrix34>(model, 0x10) = whole_one;
}

// How its weight pulls it along the track, and presses it onto it.
void CarGoes::weigh() const {
    struct Falling { Point by; uint32_t unknown; uint32_t is_known; };
    Falling &falling = ::at<Falling>(0x12f50f0);
    if (!(field<uint8_t>(&falling, 0x10) & 1)) {
        falling.is_known |= 1;
        falling.by = {0, -9.81f, 0};
    }
    enum : uint32_t { MAY_BE_PULLED = 7, IS_HELD = 8, WAITS = 0x13 };
    const uint32_t kind = field<uint32_t>(ride, 0x38c);
    const bool is_pulled = kind == MAY_BE_PULLED ? field<uint8_t>(train(), 0x278) != 0 : kind != IS_HELD;
    const Point &by = falling.by;
    const float weight = its<float>(WEIGHT);
    if (field<uint32_t>(train(), 0x60) != WAITS && is_pulled) {
        const float *const ahead = turned.rows[2];
        const Exact along = summed<210>((Exact)ahead[0] * by.x, (Exact)ahead[1] * by.y, (Exact)ahead[2] * by.z);
        pushed = kept(along * field<float>(field<void *>(ride, 0x6f4), 0x8c) * weight * (backwards() ? -1.0f : 1.0f) + pushed);
    }
    const float *const up = turned.rows[1];
    const Exact down = summed<21>((Exact)by.x * weight * up[0], (Exact)weight * by.y * up[1], (Exact)weight * by.z * up[2]);
    squeezed = kept(__builtin_fabsl(down) + squeezed);
}

// Its riders, or the parts that hang behind one another: each is where the one before it ends. Gives back how many are at rest.
uint32_t CarGoes::move_riders() const {
    uint32_t resting = 0;
    Point place = {0, 0, 0};
    for (int32_t i = 0; i < its<int32_t>(RIDER_COUNT); i++) {
        uint8_t *const rider = kept_part<THE_RIDER>(its<uint8_t *>(RIDERS) + i * 0x1c + 4);
        uint8_t *const kind = its<uint8_t *>(KIND);
        Point going = {0, 0, 0};
        Turned as = Turned::none();
        if (i == 0) {
            if (its<uint8_t>(HAS_GOING)) going = its<Point>(GOING);
            Matrix34 room;
            const auto seat = [&] { return ask<const Matrix34 *>(its<void *>(FRAME), 8, &room, its<uint32_t>(SEAT_BONE)); };
            const float *const at = seat()->rows[3];
            place = {at[0], at[1], at[2]};
            if (field<uint8_t>(kind, 9) < 3) as = turned;
            else as = Turned::squared_from(seat()->rows);
            tell(0x5079b0, self, &place, &as);
        } else {
            uint8_t *const before = tell<uint8_t *>(0x510d90, self, i - 1);
            enum : uint32_t { FLIES = 3 };
            if (field<uint32_t>(before, 0x1c8) == FLIES) going = field<Point>(before, 0x1f0);
            const uint32_t hangs = field<uint32_t>(kind, 0x100);
            if (hangs <= 1) {
                const Matrix34 &body = field<Matrix34>(field<void *>(before, 0xf4), 0x60);
                place = hangs ? field<Point>(before, 0x170) : Point{body.rows[3][0], body.rows[3][1], body.rows[3][2]};
                as = Turned::squared_from(body.rows);
            }
        }
        const uint32_t over = field<uint32_t>(here, TRACK_KIND);
        if (over == 0x56 || over == 0x57) going = {0, 0, 0};
        if (!ask<uint8_t>(rider, 0x30, time, &place, &as, &going, piece, gain, train_at, here)) leaves_track();
        if (ask<uint8_t>(rider, 0x48)) resting++;
    }
    return resting;
}

void CarGoes::go() {
    if (time != ::at<float>(0x10ee44c)) {   // (what a second has of such steps, kept for others)
        ::at<float>(0x10ee44c) = time;
        ::at<float>(0x10ee448) = kept((Exact)1.0f / time);
    }
    begin();
}
void car_goes(CarGoes &car, uint8_t *&piece) {
    uint8_t *const self = car.self;
    car.go();
    if (!car.put_front()) return;
    if (car.backwards()) field<Turned>(self, CarGoes::FRONT_TURNED).turn(3.14159274f);
    piece = car.piece;
    car.here = CarGoes::track_of(car.piece);
    if (!car.put_back()) return;
    ask(self, 0x20, 0u);
    for (int32_t i = 0; i < field<int32_t>(self, CarGoes::RIDER_COUNT); i++) ask(tell<void *>(0x510d90, self, i), 0x20, 0u);
    car.find_middle();
    car.lean();
    car.drives_over();
    car.shape();
    car.weigh();
    const float time = car.time, train_at = car.train_at, gain = car.gain;
    tell(0x516e90, car.track(), self, time, train_at, car.is_backwards, gain, car.centre, &car.turned, self + CarGoes::FRONT, car.piece, car.back_piece);
    const uint32_t resting = car.move_riders();
    if (field<uint32_t>(self, CarGoes::STATE) == CarGoes::RESTING && !resting) car.becomes(CarGoes::READY);
    if (time > 0) {
        enum : uint32_t { THROWS_WATER = 0x42 };
        tell(0x513a60, self, time, car.size);
        tell(0x510e00, self, time, car.piece, gain, &car.pushed);
        const auto moves = [&](uint32_t what) { tell(what, self, time, car.piece, car.was_at, train_at, gain); };
        if (field<uint32_t>(car.here, CarGoes::TRACK_KIND) == THROWS_WATER) moves(0x51a5c0);
        tell(0x526100, self, time, car.piece, car.was_at, train_at, gain, car.middle, &car.pushed);
        moves(0x524220);
        moves(0x5268e0);
        moves(0x519ef0);
    }
    of(0x50bf80, self);
}

// 0x5274b0
void __thiscall car_goes_on(uint8_t *self, float time, float train_at, uint32_t is_backwards, float gain, uint32_t size, float *pushed, float *squeezed, uint8_t **piece) {
    g_repeats_zc++;
    CarGoes car{self, time, train_at, is_backwards, gain, size, *pushed, *squeezed};
    car_goes(car, *piece);
}
// ---- an animal's step of time ------------------------------------------------------------------------------------------------------------------
Exact raised(Exact value, Exact power) {   // (by the game's library)
    Exact given;
    uint32_t function = 0xddd040;
    __asm__ volatile("call *%1" : "=t"(given), "+a"(function) : "0"(power), "u"(value) : "st(1)", "ecx", "edx", "memory", "cc");
    return given;
}
struct Animal {
    enum : uint32_t {
        HAS_LEFT = 0xac, FLAGS = 0xa8, OLD_AT = 0xe8, UNHAPPY_FOR = 0xf4, IS_OLD = 0xfc, IS_WELL_KEPT = 0xfe, IS_REPORTED = 0xff, NAME = 0x10c, HEALTH = 0x130, FOOD = 0x134, WATER = 0x138, COMPANY = 0x13c, ROOM = 0x140, FUN = 0x144,
        STRAIN = 0x148, IS_ASLEEP = 0x14c, DIRT = 0x150, NEXT_NEEDS = 0x168, PLAYS_FOR = 0x18c, IS_PLAYING = 0x190, TOY = 0x198, SECOND_TOY = 0x1b4, IS_HIDDEN = 0x1f4, SINCE_SEEN = 0x1f8, HAS_NEWS = 0x228, NEXT_SOUND = 0x22c,
        NEXT_YOUNG = 0x230, YOUNG = 0x234
    };
    uint8_t *const self;
    const float time;

    template <class T = float> T &its(uint32_t at) const { return field<T>(self, at); }
    bool is(uint32_t at) const { return its<uint8_t>(at) != 0; }
    void add(uint32_t at, float much) const { its(at) = kept((Exact)its(at) + much); }
    void take(uint32_t at, float much) const { its(at) = kept((Exact)its(at) - much); }
    bool is_named(const char *name) const {   // (some names do things)
        Text own;
        const Block *const written = ((Block * (__fastcall *)(Block *, const void *))0xcd27d0)(&own.block, self + NAME);
        const Text wanted(wide_text(name));
        return tell(0xbce970, (void *)written, &wanted.block) == 0;
    }
    static float at_most_one(float v) { return v > 1.0f ? 1.0f : v; }
    static float within_one(float v) { return at_most_one(0.0f < v ? v : 0.0f); }
    static uint8_t *toy(uint8_t *holder) { return kept_part<0x13417cc>(holder); }

    void look_around() const;
    void needs() const;
    void names_that_help() const;
    float health_wanted() const;
    void heal(float wanted) const;
    void unhappiness() const;
    void play() const;
    void step() const;
};

// Who sees it, and whom it may hurt, every three seconds; what it walks into, always.
void Animal::look_around() const {
    const float *const size = field<const float *>(of<void *>(0xb44910, self), 0xe4);
    const float high = size[3], half = kept((Exact)size[4] * 0.5f);
    const float *const at = &field<float>(of<void *>(0xb44910, self), 0x80);
    const Point place = {at[0], at[1], at[2]};
    const Point lowest = {kept((Exact)place.x - half), place.y, kept((Exact)place.z - half)};
    const Point highest = {kept((Exact)half + place.x), kept((Exact)high + place.y), kept((Exact)place.z + half)};
    const Exact since = (Exact)time + its(SINCE_SEEN);
    its(SINCE_SEEN) = kept(since);
    if (since > 3.0f) {
        its(SINCE_SEEN) = 0;
        const auto fierceness = [&] { return field<int32_t>(of<void *>(0xb44cd0, self), 0x4c); };
        if (of<uint8_t>(0xb35330, self) && !is(IS_HIDDEN) && !is(HAS_LEFT) && fierceness() >= 2) {
            struct {   // who is asked about each guest that is near
                uint32_t functions, room[0x40], found;
                uint8_t *animal;
            } feared;
            static_assert(sizeof(feared) == 0x10c);
            feared.functions = 0xf9916c;
            feared.found = 0;
            feared.animal = self;
            const int32_t fierce = fierceness();
            const float *const from = &field<float>(of<void *>(0xb448b0, self), 0x30);
            const Point here = {from[0], from[1], from[2]};
            if (!::at(0x1306cd0))
                if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
            void *const guests = ::at<void *>(0x1306cd0);
            tell(0x7bb470, guests, &here, ((float(__fastcall *)(int32_t))0xcdf060)(fierce), &feared);
        }
        tell(0xb3ad10, self, of(0xb34950, &place));
    }
    tell(0xb71b90, ::at<void *>(0x13ceee8), self, &lowest, &highest);
}

// Every four seconds it is hungrier and thirstier, the less so the hungrier it is.
void Animal::needs() const {
    const auto slower = [](float need, Exact rate, float by) {
        for (Exact v = need; v < 0.5f; v += 0.1f) rate *= by;
        return rate;
    };
    constexpr float PER_TIME = 1 / 300.0f;
    const bool is_asleep = is(IS_ASLEEP);
    const float usual = is_asleep ? 0.1f : 1.0f;
    const Exact hunger = (Exact)usual * kept(its<int32_t>(YOUNG) > 0 ? 1.5f : 1.0f);
    its(FOOD) = kept(its(FOOD) - slower(its(FOOD), hunger, 0.6f) * PER_TIME);
    its(WATER) = kept(its(WATER) - slower(its(FOOD), usual, 0.9f) * PER_TIME);
    tell<Exact>(0xb3d250, self, 1u);
    if (is(IS_ASLEEP)) take(STRAIN, 1 / 30.0f);
    else its(STRAIN) = kept((Exact)kept(its<int32_t>(YOUNG) > 0 ? 1.3f : 1.0f) * (1 / 180.0f) + its(STRAIN));
    names_that_help();
    static constexpr uint32_t NEEDS[] = {FOOD, WATER, COMPANY, ROOM, FUN, STRAIN};
    for (const uint32_t need : NEEDS) its(need) = within_one(its(need));
    heal(health_wanted());
    its(HEALTH) = within_one(its(HEALTH));
}
void Animal::names_that_help() const {
    if (is_named("hungry joe")) take(FOOD, 0.1f);
    else if (is_named("thirsty bob")) take(WATER, 0.1f);
    else if (is_named("mustafa p")) {
        add(DIRT, 0.1f);
        its(DIRT) = at_most_one(its(DIRT));
    } else if (is_named("rick griffiths")) {
        if (!is(IS_ASLEEP)) add(STRAIN, 0.1f);
    } else if (is_named("happy camper")) {
        add(HEALTH, 0.1f);
        its(HEALTH) = at_most_one(its(HEALTH));
    } else if (is_named("sad panda")) {
        take(HEALTH, 0.1f);
        if (its(HEALTH) < 0) its(HEALTH) = 0;
    }
}
// What it lacks counts little at first and then more and more.
float Animal::health_wanted() const {
    const auto lack = [&](uint32_t need, double power) { return raised((Exact)1.0f - its(need), power); };
    const float food = kept(lack(FOOD, 4)), water = kept(lack(WATER, 4));
    const float company = kept((Exact)at_most_one(kept(lack(COMPANY, 2))) * 0.3f), room = kept((Exact)at_most_one(kept(lack(ROOM, 2))) * 0.3f);
    return within_one(kept(1.0f - (lack(FUN, 3) + room + company + water + food)));
}
void Animal::heal(float wanted) const {
    float &health = its(HEALTH);
    Exact step = 1 / 90.0f;
    const bool better = wanted > health;
    if (better) {
        if (is(IS_WELL_KEPT)) step = 1 / 180.0f;
        if (is(IS_ASLEEP)) step *= kept(1.25f);
    } else {
        if (is(IS_ASLEEP)) step = 1 / 120.0f;
        if (!is(IS_WELL_KEPT)) step *= kept(0.5f);
    }
    const Exact now = better ? step + health : health - step;
    health = kept(now);
    if (better ? now > wanted : now < wanted) health = wanted;
}

// An animal unhappy for long is taken away; its keeper is told first.
void Animal::unhappiness() const {
    float &unhappy_for = its(UNHAPPY_FOR);
    if (is_named("outta here")) add(UNHAPPY_FOR, 100);
    else if (is_named("outta here slower")) add(UNHAPPY_FOR, 10);
    else if ((is(IS_WELL_KEPT) ? 0.05f : 0.1f) > its(HEALTH)) unhappy_for = kept((Exact)time + unhappy_for);
    else unhappy_for = 0;

    constexpr float TOLD_AFTER = 360, TAKEN_AFTER = 720;
    const auto is_kept = [&] { return (its<uint32_t>(FLAGS) >> 3 & 1) != 0; };
    if (unhappy_for > TOLD_AFTER && (Exact)unhappy_for - time < TOLD_AFTER && !is_kept())
        call_in_place_fast(0x620470, (uint32_t)(uintptr_t)"WildAnimalMessage_AboutToBeConfiscated", 0, 0x14, [](uint8_t *area, void *animal) { tell(0x40f6e0, area, animal); }, self);
    if (!is(IS_REPORTED) && unhappy_for > TAKEN_AFTER && !is_kept()) its<uint8_t>(IS_REPORTED) = of(0x452800, self) != 0;
}

void Animal::play() const {
    if (!is(IS_PLAYING)) return;
    float &plays_for = its(PLAYS_FOR);
    plays_for = kept((Exact)time + plays_for);
    const auto first = [&] { return toy(self + TOY); };
    const auto second = [&] { return toy(self + SECOND_TOY); };
    const auto lasts = [&] { return field<float>(field<void *>(first(), 0xcc), 0x4c); };
    const auto begin = [](uint8_t *with) { tell(0x9d4e50, with, 0u, 0u); };
    if (first()) {
        if (!field<uint8_t>(first(), 0xc8)) begin(first());
        if (second()) {
            const Exact joins_at = (Exact)lasts() * 0.25f;
            if ((Exact)plays_for - time < joins_at && joins_at < plays_for) begin(second());
        }
    }
    if (!first() || (Exact)2.0f * lasts() < plays_for) ask(self, 0, 1u);
}

void Animal::step() const {
    take(NEXT_SOUND, time);
    if (its<int32_t>(YOUNG) > 0) {
        take(NEXT_YOUNG, time);
        if (is_named("commence output")) its(NEXT_YOUNG) = 0;
    }
    if (is(HAS_NEWS)) {
        if (!of(0xb4aee0, self)) ((void(__fastcall *)(void *, uint8_t, uint32_t))0xb4bea0)(self, 1, 0);
        its<uint8_t>(HAS_NEWS) = 0;
    }
    const int32_t age = of<int32_t>(0xb34b10, self);
    if (!is(IS_OLD) && age >= its<int32_t>(OLD_AT)) of(0xb3b230, self);
    tell(0xb462f0, self, time);
    look_around();
    take(NEXT_NEEDS, time);
    if (is(HAS_LEFT)) its(NEXT_NEEDS) = 0;
    else if (its(NEXT_NEEDS) <= 0) {
        add(NEXT_NEEDS, 4);
        needs();
    }
    unhappiness();
    play();
}

// 0xb3ec30
void __thiscall animal_goes_on(uint8_t *self, float time) {
    g_repeats_zc++;
    Animal{self, time}.step();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5274b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x03, 0x00, 0x00, 0xd9, 0x45};
REWRITE("RepeatsZC::CarGoesOn", 0x5274b0, first_0x5274b0, (&car_goes_on), &g_repeats_zc);
static const uint8_t first_0xb3ec30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf2, 0x40, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZC::AnimalGoesOn", 0xb3ec30, first_0xb3ec30, (&animal_goes_on), &g_repeats_zc);
