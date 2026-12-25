// A train's length, where it is to stop, where one looks from on it, and how what is seen is lit when it is begun.
#include "exact_math.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zx;

struct Point {
    float x, y, z;
    float &operator[](int i) { return (&x)[i]; }
    const float &operator[](int i) const { return (&x)[i]; }
};
struct Turn3 {   // a turn as the game keeps one: three rows, and how often it has been used
    float rows[3][4];
    uint32_t uses;
};

// ---- cars ----------------------------------------------------------------------------------------------------------------------------------------
struct CarShape {
    uint8_t unknown[0xc];
    float before_all, after_all, to_next, to_last;   // (these two far below 0: none)
};
struct Car {
    uint8_t *it;
    enum : uint32_t { KIND = 0x164, LENGTH = 0x190, BETWEEN = 5 };
    float &length() const { return field<float>(it, LENGTH); }
    const CarShape &shape() const { return *field<const CarShape *>(field<void *>(it, 0x414), 0xd4); }
};
struct Train {
    uint8_t *self;
    enum : uint32_t { ALL = 0x6c, CARS = 0xc0, MANY = 0xc4 };
    int32_t many() const { return field<int32_t>(self, MANY); }
    Car operator[](int32_t i) const { return {(uint8_t *)ref_interface<0x12f50d4>(field<uint8_t *>(self, CARS) + i * 0x1c)}; }
    float &all() const { return field<float>(self, ALL); }
    void longer(float by) const { all() = kept((Exact)by + all()); }
};

// 0x565030: how long a train is: each car, the ends of the first and the last; one that only joins two is as long as it is from end to end
// but for what is theirs. It is kept with what it runs on, too.
void __fastcall train_length(uint8_t *self) {
    g_repeats_zx++;
    const Train train = {self};
    train.all() = 0;
    for (int32_t i = 0; i < train.many(); i++) {
        constexpr float NONE = -999;
        if (i > 0 && i + 1 < train.many() && field(train[i].it, Car::KIND) == Car::BETWEEN && train[i - 1].shape().to_last > NONE && train[i + 1].shape().to_next > NONE) {
            const float theirs = kept((Exact)train[i + 1].shape().to_next + train[i - 1].shape().to_last);
            float rooms[2][16];
            const Point &one = *(const Point *)(tell<const float *>(0x50b330, train[i].it, rooms[0]) + 12);
            const Point begins = one, &ends = *(const Point *)(tell<const float *>(0x50b310, train[i].it, rooms[1]) + 12);
            const Exact x = (Exact)ends.x - begins.x, y = (Exact)ends.y - begins.y, z = kept((Exact)ends.z - begins.z);
            train[i].length() = kept((Exact)kept(root((x * x + y * y) + z * z)) - theirs);
        }
        train.longer(train[i].length());
        if (i == 0) train.longer(train[0].shape().before_all);
        if (i == train.many() - 1) train.longer(train[i].shape().after_all);
    }
    enum : uint32_t { RUNS_ON = 0xd8 };
    if (ref_interface<0x12f5638>(self + RUNS_ON)) return;
    uint8_t *const ride = (uint8_t *)ref_interface<0x12f5544>(self + 0x44);
    kept_anew<true>(self + RUNS_ON, 0xf3b08c, of<void *>(0x59b030, ref_interface<0x12f54e0>(ride + 0x360)), 0x560f00);
}

// 0x5665f0: where a train is to stop by what is under it: let go on from there when it can, slowed when it is slow already, else said to be
// too fast.
struct Said {
    uint32_t unknown, track;
    uint8_t unknown_two[0x20];
    uint8_t is_too_fast;
    float how_fast;
};
void __thiscall train_stops(uint8_t *self, Said *said, uint8_t *moving) {
    g_repeats_zx++;
    enum : uint32_t { AT = 0x68, SPEED = 0x70, LENGTH = 0x6c, NEXT = 0x100 };
    uint8_t *const under = (uint8_t *)ref_interface<0x12f5608>(self + 0x80);
    if (!under) return;
    ref_interface<0x12f5608>(under + 0x158);
    uint8_t *const next = (uint8_t *)ref_interface<0x12f5608>(self + NEXT);
    const auto track = [&] { return ask<uint8_t *>(next + 0x40, 0x94); };
    const auto its_length = [&] { return of<Exact>(0xbc78f0, track()); };
    const float &begins = field<float>(next, 0x1c0);
    Exact stops;
    switch (field(track(), 0x10)) {
        case 0x25: stops = (its_length() + field<float>(self, LENGTH)) * 0.5f + begins; break;
        case 0x5d: case 0x5e: case 0x5f: stops = (Exact)begins + 16.0f; break;
        default: stops = (its_length() + begins) - 0.1f;
    }
    float place = kept(stops);
    tell(0x5dbcd0, of<void *>(0x564420, self), &place);
    const float &speed = field<float>(self, SPEED);
    if (((uint8_t(__stdcall *)(uint32_t, uint32_t, float, float))0x59a1e0)(said->track, field(self, AT), speed, place)) {
        if (speed > 15) {
            const Train train = {self};
            for (int32_t i = 0; i < train.many(); i++) tell(0x525a50, train[i].it, 6u);
            return;
        }
        ask(self, 0x34, 0x14u);
        field<float>(self, AT) = place;
        tell(0x5cbe70, next, 2u);
    } else if (__builtin_fabsl(speed) > 2.5f) {
        const float way = speed < 0 ? -1.0f : 1.0f;
        float &its = field<float>(moving, 0xc);
        its = kept(its - of<Exact>(0x5a1600, ref_interface<0x12f5544>(self + 0x44)) * way);
    } else {
        said->is_too_fast = 1;
        said->how_fast = 2.5f;
    }
}

// ---- 0x5094b0: where one looks from on a train: from the car, or from a seat of it --------------------------------------------------------------------
struct Seen {
    uint8_t unknown[0x40];
    uint32_t marks;
    float near_enough;
    uint8_t unknown_two[8];
    Point place;
    uint32_t unknown_three;
    Point moves;
    uint32_t unknown_four;
    Turn3 turned;
    uint8_t unknown_five[0xc];
    Point pull;
    uint32_t unknown_six;
    uint8_t car[0x1c];
    int32_t seat;
    uint8_t unknown_seven[0x14];
    uint8_t *carried_by;
    uint8_t has_moves;
    uint8_t unknown_eight[7];
    Point given_moves;
    uint32_t unknown_nine;
    uint8_t has_pull;
    uint8_t unknown_ten[0xf];
    Point given_pull;
    uint32_t unknown_eleven;
    uint8_t is_shaken;
};
static_assert(__builtin_offsetof(Seen, place) == 0x50 && __builtin_offsetof(Seen, turned) == 0x70 && __builtin_offsetof(Seen, pull) == 0xb0 && __builtin_offsetof(Seen, seat) == 0xdc &&
              __builtin_offsetof(Seen, carried_by) == 0xf4 && __builtin_offsetof(Seen, given_moves) == 0x100 && __builtin_offsetof(Seen, given_pull) == 0x120 && __builtin_offsetof(Seen, is_shaken) == 0x130);

void __fastcall seen_from_car(Seen *self) {
    g_repeats_zx++;
    self->is_shaken = at(0x10edcd8) != 0;
    uint8_t *const car = (uint8_t *)ref_interface<0x12f50d4>(self->car);
    const Point nowhere = {0, 0, 0};
    const auto turn_kept = [&](const Turn3 &from) {
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++) self->turned.rows[r][c] = from.rows[r][c];
        self->turned.uses = from.uses;
    };
    const auto square = [](Turn3 &turned) { tell(0xbedac0, &turned, turned.rows[2], turned.rows[1]); };
    const auto of_car = [&](uint32_t is_there, uint32_t where) -> const Point & { return field<uint8_t>(car, is_there) ? field<const Point>(car, where) : nowhere; };
    enum : uint32_t { HAS_PLACE = 0x250, PLACE = 0x1b0, TURNED = 0x1c0, HAS_MOVES = 0x280, MOVES = 0x260, PULL = 0x300 };
    if (self->seat < 0) {
        self->place = of_car(HAS_PLACE, PLACE);
        self->moves = of_car(HAS_MOVES, MOVES);
        if (field<uint8_t>(car, HAS_PLACE)) turn_kept(field<Turn3>(car, TURNED));
        else {
            Turn3 usual = {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, 0};
            square(usual);
            usual.uses = 0;
            turn_kept(usual);
        }
        self->pull = field<Point>(car, PULL);
    } else {
        const float(*const from)[4] = (const float(*)[4])(self->carried_by + 0x60);
        self->place = *(const Point *)from[3];
        uint8_t *const seat = tell<uint8_t *>(0x510d90, car, self->seat);
        const uint32_t kind = field(seat, 0x1c8);
        const Point &moves = kind == 2 || kind == 3 ? field<Point>(seat, 0x1e0) : nowhere;
        for (int i = 0; i < 3; i++) self->moves[i] = kept((Exact)moves[i] * 1.1f);
        Turn3 turned;
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++) turned.rows[r][c] = from[r][c];
        square(turned);
        turned.uses = 0;
        turn_kept(turned);
        self->pull = field<Point>(car, PULL);

        uint8_t *const kind_of_train = field<uint8_t *>(of<void *>(0x560f80, of<const void *>(0x510d30, car)), 0x6f4);
        if (of<const uint8_t *>(0xbb3e70, of<const void *>(0xbb4280, kind_of_train))[1] >= 2 && field(kind_of_train, 0x158) == 2 && of<int32_t>(0x518400, car) > 0) {
            // (looked at from above and behind)
            constexpr float ACROSS = 0, UP = -4.5f, ALONG = -3;
            const auto &rows = self->turned.rows;
            for (int c = 0; c < 3; c++) {
                const Exact across = (Exact)rows[0][c] * ACROSS, up = (Exact)rows[1][c] * UP, along = (Exact)rows[2][c] * ALONG;
                Exact by;
                if (c == 0) by = kept((Exact)kept(across + up) + along);
                else if (c == 1) by = ((Exact)kept(across) + up) + along;
                else by = (Exact)kept((Exact)kept(across) + kept(up)) + kept(along);
                self->moves[c] = kept(by + self->moves[c]);
            }
        }
    }
    if (self->has_moves) self->moves = self->given_moves, self->has_moves = 0;
    if (self->has_pull) self->pull = self->given_pull, self->has_pull = 0;
    self->near_enough = kept((Exact)field<float>(car, Car::LENGTH) * 0.25f);
    self->marks &= ~3u;
    of(0x506ed0, self);
}

// ---- 0x43a0c0: what shows a thing by itself, begun: how wide it is, its light, and its pictures by name -----------------------------------------------
struct Light {
    uint32_t kind, unknown;
    float colour[4], shine[4], everywhere[4];
    float unknown_too[6];
    volatile float way[3];
    float unknown_three, reach;
};
void made_unit(volatile float *way, Exact length) {   // (or up its last axis when there is nothing of it)
    if (length == 0) {
        way[2] = 1;
        return;
    }
    const Exact by = 1.0f / length;
    for (int i = 0; i < 3; i++) way[i] = kept(by * way[i]);
}

uint8_t __fastcall shown_by_itself(uint8_t *self) {
    g_repeats_zx++;
    at<uint8_t>(0x13d3170) = 0;
    of(0x9df950, at<void *>(0x1341840));
    void *const &screen = field<void *>(self, 0x50);
    void *const size = ask<void *>(screen, 0xcc);
    const float wide = kept(ask<int32_t>(size, 4));
    const float shape = kept(wide / (Exact)ask<int32_t>(size, 8));
    void *seen = at<void *>(0x13429a8);
    if (!seen) seen = singleton(0xa63450);
    field<float>(seen, 0x394) = shape;
    ask(screen, 0xa4, 0u, 0u);

    void *&lights = at<void *>(0x1106d8c);
    if (!lights) {
        uint32_t *const made = (uint32_t *)memory(0x10);
        if (made)
            for (int i = 0; i < 4; i++) made[i] = 0;
        lights = made;
    }
    Light *const light = tell<Light *>(0x454b20, lights, field(self, 0x330));
    light->kind = 3;
    for (int i = 0; i < 4; i++) light->colour[i] = light->shine[i] = 1, light->everywhere[i] = i == 3 ? 1 : 0.3f;
    volatile float *const way = light->way;
    way[0] = 0.5f, way[1] = -0.5f, way[2] = 0.2f;
    const auto square = [](Exact v) { return v * v; };
    made_unit(way, root((square(way[0]) + square(way[1])) + square(way[2])));
    light->reach = 999999.875f;
    volatile float across[3] = {kept(way[2] - (Exact)way[1] * 0.0f), kept((Exact)way[0] * 0.0f - (Exact)way[2] * 0.0f), kept((Exact)way[1] * 0.0f - way[0])};
    made_unit(across, root((square(across[0]) + square(across[1])) + square(across[2])));
    tell(0x8e6150, singleton(0x8ea330), way);
    tell(0x428090, at<void *>(0x1103b6c), across);

    static constexpr const char *PICTURES[8] = {"Texture0", "Texture1", "Texture2", "Texture3", "Texture4", "Texture5", "Texture6", "Texture7"};
    for (int i = 0; i < 8; i++) {
        const Text name(made_by(0xbcfb10, PICTURES[i]));
        field(self, 0x310 + i * 4) = tell(0xbdf1a0, at<void *>(0x13d0e04), &name.block);
    }
    return 1;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x565030[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xab, 0xf1, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZX::TrainLength", 0x565030, first_0x565030, (&train_length), &g_repeats_zx);
static const uint8_t first_0x5665f0[] = {0x51, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x98, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75};
REWRITE("RepeatsZX::TrainStops", 0x5665f0, first_0x5665f0, (&train_stops), &g_repeats_zx);
static const uint8_t first_0x5094b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZX::SeenFromCar", 0x5094b0, first_0x5094b0, (&seen_from_car), &g_repeats_zx);
static const uint8_t first_0x43a0c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x98, 0x87, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZX::ShownByItself", 0x43a0c0, first_0x43a0c0, (&shown_by_itself), &g_repeats_zx);
