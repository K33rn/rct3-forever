// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): a guest's way to a seat of a
// ride and back, an animal's way through a door in a fence.
#include "exact_math.h"
#include "repeats.h"
#include "trains.h"

namespace {

volatile long g_repeats_zf;

struct Point { float x, y, z; };

// ---- a guest's way to a seat and back --------------------------------------------------------------------------------------------------------
struct Boarding {
    enum : uint32_t { SEAT = 0xb8, PIECE = 0x100, WAY = 0x11c, GROUP = 0x120, STROKE = 0x124, STATE = 0x134, LINE = 0x138, OTHER_SEAT = 0x18c };
    enum State : uint32_t { LOST, TO_PIECE, OFF_THE_CAR, WALKS, STANDS, IN_LINE, STANDS_IN_LINE, TO_SEAT, BESIDE_SEAT, SWIMS };
    enum Way : int32_t { AWAY = -2, NONE = -1, ON = 0, OFF = 1 };
    static constexpr uint32_t THE_LINE = 0x12f5678, THE_MODEL = 0x130b5c8;
    uint8_t *const self;
    const uint32_t with;   // (whatever the step is given, handed on)

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    uint8_t *piece() const { return (uint8_t *)ref_interface<THE_PIECE>(self + PIECE); }
    void *line() const { return ref_interface<THE_LINE>(self + LINE); }
    void *ways() const { return of<void *>(0x5ec260, self); }
    void *car() const { return ask<void *>(self, 0x68); }
    void ends() const { tell(0x4d2800, self, 0xdu, 0u); }
    void becomes(State state) const { its(STATE) = state; }
    bool is_there(const Point &to) const { return tell<uint8_t>(0x4d1c30, self, with, &to) != 0; }
    static const float *place_of(uint8_t *thing) { return &field<float>(ref_interface<THE_MODEL>(thing + 0x94), 0xf0); }

    // the middle of a seat, or beside it: the axes each count for nothing there but the first one, turned back
    static constexpr float NOTHING = 0, BESIDE = 2.1f;
    static Point middle(const float *m) {
        const auto along = [m](uint32_t i) { return kept((((Exact)m[8 + i] + m[4 + i]) + m[i]) * NOTHING + m[12 + i]); };
        return {along(0), along(1), along(2)};
    }
    static float beside(const float *m, uint32_t i) { return kept((((Exact)m[8 + i] + m[4 + i]) * NOTHING - (Exact)m[i] * BESIDE) + m[12 + i]); }

    struct Seats { uint32_t which, found, let_go; };   // (one of a car's seats, and what is told that it is left)
    uint8_t *seat_left(const Seats &seats) const {
        if (!car() || !tell(seats.found, car(), its(seats.which))) return nullptr;
        tell(seats.let_go, car(), its(seats.which));
        return tell<uint8_t *>(seats.found, car(), its(seats.which));
    }
    void to_seat(State state) const {
        static constexpr Seats OWN = {SEAT, 0x5316a0, 0x5355b0}, OTHER = {OTHER_SEAT, 0x531730, 0x5355e0};
        uint8_t *const seat = seat_left(state == OFF_THE_CAR ? OTHER : OWN);
        if (!seat) return ends();
        const float *const m = place_of(seat);
        Point to;
        if (state == TO_SEAT) to = middle(m);
        else to = {beside(m, 0), beside(m, 1), beside(m, 2)};
        if (state == OFF_THE_CAR) to.x = kept((((Exact)m[8] + m[4]) * NOTHING + m[12]) - (Exact)m[0] * BESIDE);   // (worked out the other way round)
        if (is_there(to)) ends();
    }

    void leaves() const {
        becomes(OFF_THE_CAR);
        tell(0x5f22f0, ways(), self);
    }
    void to_piece() const {
        const float *const at = place_of(piece()) + 12;
        if (!is_there({at[0], at[1], at[2]})) return;
        if (of<uint8_t>(0x5eba30, self)) leaves();
        else of(0x5eecb0, self);
    }
    void swims() const {
        Point at;
        void *const strokes = tell<void *>(0x5f2460, ways(), its(WAY), its(GROUP));
        if (!tell<uint8_t>(0xbcc740, strokes, its(STROKE), &at, 0u, 0u, 0u)) return ends();
        float turned[16];
        const float *const m = tell<const float *>(0x5c0720, piece(), (float *)turned);
        const auto along = [&](uint32_t i) { return kept((((Exact)at.z * m[8 + i] + (Exact)at.y * m[4 + i]) + (Exact)at.x * m[i]) + m[12 + i]); };
        if (is_there({along(0), along(1), along(2)})) of(0x5ed900, self);
    }

    static float speed() { return at<float>(0x10ee9fc); }
    bool goes_on(float by) const {   // (whether it is at its way's end)
        const float at = ((float(__fastcall *)(void *))0x5ede10)(self);
        return tell<uint8_t>(0x5f1fd0, ways(), self, at, by) != 0;
    }
    bool goes_on_fast() const { return goes_on(kept((Exact)speed() + speed())); }
    void stands_as(uint32_t how) const {
        uint8_t *const looks = of<uint8_t *>(0x4d1840, self);
        if (looks) field(looks, 0xb8) = how, field(looks, 0xbc) = 0;
    }
    void walks_again() const {
        stands_as(0);
        becomes(WALKS);
    }
    bool is_line_long() const { return ask<uint8_t>(line(), 0x20) != 0; }
    void next_stroke() const { of(0x5eeee0, self); }
    void walks() const {
        const int32_t way = its<int32_t>(WAY);
        if (!goes_on(speed())) {
            if (way != AWAY && way != NONE && is_line_long()) return becomes(STANDS_IN_LINE);
            stands_as(0x23);
            return becomes(STANDS);
        }
        if (!tell<uint8_t>(0x5ee150, self, with)) return;
        switch (its<int32_t>(WAY)) {
        case OFF: of(0x5eed40, self); return;
        case ON: of(field<int32_t>(ways(), 0xa8) > 0 ? 0x5edbe0 : 0x5ee9a0, self); return;
        case AWAY: of(0x5eebe0, self); return;
        case NONE: return leaves();
        }
        const int32_t groups = of<int32_t>(0x5eddf0, self);
        if (its<int32_t>(GROUP) + 1 < groups && is_line_long()) becomes(IN_LINE);
        else next_stroke();
    }

    void step() const {
        if (!piece()) return ends();
        switch (const State state = its<State>(STATE)) {
        case LOST: return ends();
        case TO_PIECE: return to_piece();
        case OFF_THE_CAR: case TO_SEAT: case BESIDE_SEAT: return to_seat(state);
        case WALKS: return walks();
        case STANDS:
            if (goes_on_fast()) walks_again();
            return;
        case IN_LINE:
            if (!ask<uint8_t>(line(), 0x24, with)) next_stroke();
            return;
        case STANDS_IN_LINE:
            if (goes_on_fast()) {
                line();
                walks_again();
            } else if (!ask<uint8_t>(line(), 0x24, with)) is_line_long();
            return;
        case SWIMS: return swims();
        }
    }
};

// 0x5eef60: never the end of it, as far as whoever asks can tell.
uint32_t __thiscall boarding_goes_on(uint8_t *self, uint32_t with) {
    g_repeats_zf++;
    Boarding{self, with}.step();
    return 0;
}

// ---- an animal's way through a door -----------------------------------------------------------------------------------------------------------
// In five steps: to the door, through it, a while there, on to where it leads. It gives up when the squares on both sides are of one
// and the same enclosure, or when it is no more in the one it began in.
void activated(uint8_t *object) {
    if (!(object[0x2c] & 1)) of(0x800860, object);
}
uint8_t *the_land() {   // its squares
    if (!at(0x1311650)) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        activated(at<uint8_t *>(0x1311650));
        tell(0x8d41b0, at<void *>(0x1311650), 0x5au, 0x5au);
    }
    uint8_t *const ground = at<uint8_t *>(0x1311650);
    activated(ground);
    return field<uint8_t *>(ground, 0x54);
}
struct ThroughDoor {
    enum : uint32_t { STEP = 0x78, SIDE = 0x7c, SQUARE_X = 0x80, SQUARE_Z = 0x84, FACES = 0xb0, DOOR = 0xc0, INSIDE = 0xd0, INSIDE_AT = 0x100, BEYOND = 0x110, IS_BEGUN = 0x150, FENCE = 0x158 };
    enum Step : uint32_t { NOT_BEGUN, TO_DOOR, INTO_IT, RESTS, OUT_OF_IT, DONE };
    uint8_t *const self;

    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    void *animal() const { return of<void *>(0xb7a5a0, self); }
    void gives_up() const { tell(0xb7aad0, self, 0u); }
    static int32_t enclosure_at(int32_t x, int32_t z) {
        void *const all = singleton(0x491140);
        const int32_t wide = field<int32_t>(all, 0x64);
        if (x < 0 || z < 0 || x >= wide || z >= field<int32_t>(all, 0x68)) return -1;
        struct Square { int32_t enclosure; uint32_t rest[5]; };
        return field<const Square *>(all, 0x6c)[wide * z + x].enclosure;
    }
    bool is_possible() const {
        void *const its_animal = animal();
        const int32_t here = tell<int32_t>(0xb9aae0, singleton(0x491140), its_animal);
        const int32_t x = its<int32_t>(SQUARE_X), z = its<int32_t>(SQUARE_Z);
        if (enclosure_at(x, z) != here) return false;
        switch (its(SIDE)) {
        case 1: return field(its<void *>(FENCE), 0xc) != 0;
        case 2: return enclosure_at(x, z + 1) != here;
        case 3: return enclosure_at(x, z - 1) != here;
        case 4: return enclosure_at(x - 1, z) != here;
        case 5: return enclosure_at(x + 1, z) != here;
        }
        return false;
    }

    void does(void *what, Step next) const {
        tell(0xb47380, animal(), what);
        its(STEP) = next;
    }
    struct Goal {   // a place to walk to, all of it: made and let go by the game
        uint32_t own[8], place[16];
        uint8_t others, is_exact;
        uint32_t rest[3];
        explicit Goal(const uint32_t *to) {
            of(0x73d7f0, this);
            for (uint32_t i = 0; i < 16; i++) place[i] = to[i];
            is_exact = 1;
        }
        ~Goal() { of(0x40f730, this); }
    };
    static_assert(__builtin_offsetof(Goal, place) == 0x20 && __builtin_offsetof(Goal, is_exact) == 0x61);
    void walks_to(const Goal &goal, Step next) const {
        void *const room = memory(0x130);
        void *const walk = room ? tell<void *>(0xb1f040, room, 0u, 0u, 0u) : nullptr;
        tell(0xb169a0, walk, &goal, 0u, 1u);
        does(walk, next);
    }
    void to_door() const {
        const Point door = its<Point>(DOOR), facing = its<Point>(FACES);
        void *const walk = tell<void *>(0xb7e8a0, (void *)&door, 3.0f);
        tell(0xb1f6e0, walk, &facing);
        does(walk, INTO_IT);
    }

    struct Square { uint8_t x, z; };
    static Square square_of(uint32_t x, uint32_t z) {
        Square its;
        tell(0x8bcc90, the_land(), x, z, &its.x, &its.z);
        return its;
    }
    static bool is_open(Square from, Square to) {   // (for an animal to walk)
        void *const fences = at<void *>(0x12f468c);
        return tell<uint8_t>(0x493200, fences ? fences : singleton(0x494470), (uint32_t)from.x, (uint32_t)from.z, (uint32_t)to.x, (uint32_t)to.z) != 0;
    }
    void into_it() const {
        const Goal goal(&its(INSIDE));
        const uint32_t from_z = field(of<void *>(0xb448b0, animal()), 0x38), from_x = field(of<void *>(0xb448b0, animal()), 0x30);
        const Square from = square_of(from_x, from_z), door = square_of(its(DOOR), its(DOOR + 8)), inside = square_of(its(INSIDE_AT), its(INSIDE_AT + 8));
        void *const now = of<void *>(0xb448b0, animal());
        const float along_z = kept((Exact)its<float>(DOOR + 8) - field<float>(now, 0x38));
        const Exact along_x = (Exact)its<float>(DOOR) - field<float>(now, 0x30);
        constexpr float NEAR_BY = 10;   // (squared)
        if (along_x * along_x + (Exact)along_z * along_z < NEAR_BY && is_open(from, door) && is_open(door, inside)) walks_to(goal, RESTS);
        else its(STEP) = DONE;
    }
    void rests() const {
        void *const room = memory(0x98);
        does(room ? tell<void *>(0xb29720, room, 0u, 0u, 0u) : nullptr, OUT_OF_IT);
    }
    void out_of_it() const {
        const Goal goal(&its(BEYOND));
        walks_to(goal, DONE);
    }
    void step() const {
        if (!its<uint8_t>(IS_BEGUN) || !is_possible()) return gives_up();
        switch (its<Step>(STEP)) {
        case TO_DOOR: return to_door();
        case INTO_IT: return into_it();
        case RESTS: return rests();
        case OUT_OF_IT: return out_of_it();
        case NOT_BEGUN: case DONE: return gives_up();
        }
    }
};

// 0xb2c680
void __thiscall through_door_goes_on(uint8_t *self, uint32_t) {
    g_repeats_zf++;
    ThroughDoor{self}.step();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5eef60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZF::BoardingGoesOn", 0x5eef60, first_0x5eef60, (&boarding_goes_on), &g_repeats_zf);
static const uint8_t first_0xb2c680[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x07, 0x27, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZF::ThroughDoorGoesOn", 0xb2c680, first_0xb2c680, (&through_door_goes_on), &g_repeats_zf);
