// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the surface of some water,
// a train, the lines over a golf course.
#include "exact_math.h"
#include "golf_paths.h"
#include "repeats.h"
#include "trains.h"

namespace {

volatile long g_repeats_z;

// ---- the surface of some water ---------------------------------------------------------------------------------------------------------
// Water lies over half squares of land, each with one, two or all three of its corners under. Its surface is made of triangles cut off
// where the land comes up through it, whose edges there are the shore. Where the half square next to it is one of the water's too, the
// corners they share are kept; from all those the water knows how big it is.
struct Water {
    enum : uint32_t { CELLS = 0, PLACES = 4, FREE_PLACES = 0x10, FIRST = 0x18, END = 0x1c, SURFACE = 0x20, CORNERS = 0x24, CORNER_COUNT = 0x28, IS_DRAWN = 0x2c, LEVEL = 0x30, WATCHERS = 0x58, TOLD_WITH = 0x70, SIZE = 0x74 };
};
struct Land {
    uint32_t unknown;
    uint8_t wide;
    uint32_t other;
    float x0, z0, cell_x, cell_z;   // (where it starts, and how big a square is)
    uint32_t more[2];
    struct Corners { float heights[4], unused[2]; } *squares;   // (by z, then x)
};
static_assert(sizeof(Land::Corners) == 0x18);
struct Half {   // of a square: the one at its first corner, or the one at its last
    uint8_t x, z, is_last, unused;
    uint32_t more[4];
    uint32_t under;
};
static_assert(__builtin_offsetof(Half, under) == 0x14);
struct Corner { uint32_t words[4]; };   // (its place, and what else there is)
struct Points {
    Corner *all = nullptr;
    int32_t room = 0;

    Points() = default;
    Points(const Points &) = delete;
    ~Points() { if (all) ((void(__cdecl *)(void *))0xbce010)(all); }
};

struct Surface {   // the game's own maker of such surfaces
    uint32_t words[4];
    Corner *corners;
    uint32_t more[0x11];

    Surface(float level, Land *land, uint32_t room) { tell(0x937930, this, level, land, room); }
    Surface(const Surface &) = delete;
    ~Surface() { of(0x937a00, this); }
    uint32_t at(uint8_t x, uint8_t z) { return tell(0x938cd0, this, (uint32_t)x, (uint32_t)z); }
    Corner *corner(uint32_t which) const { return corners + (which & 0xffff); }
    void triangle(uint32_t a, uint32_t b, uint32_t c) { tell(0x937ac0, this, a, b, c); }
    void shore(uint32_t from, uint32_t to) { tell(0x938d80, this, from, to); }
};

// Which corners of a half are under. Its corners are the one across from the slanting edge, and the two on that edge: the one along x from
// it for the first half (along x backwards for the last), and the one along z.
enum Under : uint32_t { ACROSS = 1, ALONG_X = 2, ALONG_Z = 4 };

struct SurfaceMade {
    struct Place { uint8_t x, z; };
    uint8_t *const water;
    Land *const land;
    Points points;
    int32_t count = 0;
    Surface surface;
    Half *half = nullptr;

    static Land *the_land() {
        enum : uint32_t { STATE = 0x2c, LAND = 0x54 };
        const auto terrain = [] { return ::at<uint8_t *volatile>(0x1311650); };
        const auto made_ready = [&] { if (!(field<uint8_t>(terrain(), STATE) & 1)) of(0x800860, terrain()); };
        if (!terrain()) {
            void *const room = memory(0x98);
            if (room) tell(0x8d63a0, room, 0u, 0u, 0u);   // (it makes itself known)
            made_ready();
            tell(0x8d41b0, terrain(), 0x5au, 0x5au);
        }
        uint8_t *const it = terrain();
        made_ready();
        return field<Land *>(it, LAND);
    }
    explicit SurfaceMade(uint8_t *of_water) : water(of_water), land(the_land()), surface(level(), land, 0x400) {}
    SurfaceMade(const SurfaceMade &) = delete;

    float level() const { return field<float>(water, Water::LEVEL); }
    uint32_t at(Place place) { return surface.at(place.x, place.z); }
    void keep(Place place) { tell(0x90ceb0, water, &points.all, &count, surface.corner(at(place))); }
    bool goes_on(int x, int z, int is_last) const {   // (whether that half is the water's as well)
        const uint8_t which[4] = {(uint8_t)x, (uint8_t)z, (uint8_t)is_last, 0};
        return tell<uint8_t>(0x90c2a0, water, half, which) != 0;
    }
    float reached(float from, float to) const {   // how far along an edge the shore is
        const float share = kept(((Exact)level() - from) / ((Exact)to - from));
        const float above = share >= 0 ? share : 0;
        return above > 1 ? 1 : above;
    }
    uint32_t crossed(Exact x, Exact z, Place from, Place to) {   // a corner on the edge between two others
        const float place[3] = {kept(x * land->cell_x + land->x0), level(), kept(z * land->cell_z + land->z0)};
        const uint32_t which = tell(0x938b70, &surface, place, (uint32_t)from.x, (uint32_t)from.z, (uint32_t)to.x, (uint32_t)to.z);
        if (count >= points.room) tell(0x417a20, &points, count + 0x20);
        const Corner *const corner = surface.corner(which);
        Corner &added = points.all[count++];
        for (int i = 0; i < 3; i++) added.words[i] = corner->words[i];
        return which;
    }
    void covers(Half *next);
    void ends();
};

void SurfaceMade::covers(Half *next) {
    half = next;
    const uint8_t x = half->x, z = half->z;
    const bool is_last = half->is_last != 0;
    const float *const heights = land->squares[land->wide * z + x].heights;   // (of its corners: by z, then x)
    const float first_height = heights[0], x_height = heights[1], z_height = heights[2], last_height = heights[3];
    const uint8_t x1 = x + 1, z1 = z + 1;
    const Exact one = 1.0f;
    const uint32_t under = half->under;
    const auto one_of = [&](uint32_t a, uint32_t b, uint32_t c, uint32_t d) { return under == a || under == b || under == c || under == d; };

    const Place across = is_last ? Place{x1, z1} : Place{x, z}, along_x = is_last ? Place{x, z1} : Place{x1, z}, along_z = is_last ? Place{x1, z} : Place{x, z1};
    // The shore over each edge with one end under and one out.
    uint32_t over_x = 0xffff, over_z = 0xffff, over_slant = 0xffff;
    if (one_of(ACROSS, ALONG_X, ACROSS | ALONG_Z, ALONG_X | ALONG_Z)) {
        if (is_last) over_x = crossed(x + one - reached(last_height, z_height), z + one, along_x, across);
        else over_x = crossed((Exact)x + reached(first_height, x_height), z, across, along_x);
    }
    if (one_of(ACROSS, ALONG_Z, ACROSS | ALONG_X, ALONG_X | ALONG_Z)) {
        if (is_last) over_z = crossed(x + one, z + one - reached(last_height, x_height), along_z, across);
        else over_z = crossed(x, (Exact)z + reached(first_height, z_height), across, along_z);
    }
    if (one_of(ALONG_X, ALONG_Z, ACROSS | ALONG_X, ACROSS | ALONG_Z)) {
        const float share = reached(x_height, z_height);
        over_slant = crossed(x + one - share, (Exact)z + share, {x1, z}, {x, z1});
    }

    const auto differ = [](uint32_t a, uint32_t b) { return (uint16_t)a != (uint16_t)b; };
    // One side of it alone is asked about unless all of it is under: along x for the last half, along z for the first.
    const auto keep_if_on = [&](Place place) { if (is_last ? goes_on(x, z + 1, 0) : goes_on(x - 1, z, 1)) keep(place); };
    switch (under) {
    case ACROSS: {
        if (!differ(over_x, over_z)) break;
        const uint32_t corner = at(across);
        if (is_last) surface.triangle(over_x, corner, over_z);
        else surface.triangle(corner, over_z, over_x);
        surface.shore(over_z, over_x);
        break;
    }
    case ALONG_X: {
        if (!differ(over_x, over_slant)) break;
        const uint32_t corner = at(along_x);
        if (is_last) surface.triangle(corner, over_x, over_slant);
        else surface.triangle(over_x, over_slant, corner);
        surface.shore(over_x, over_slant);
        keep_if_on(along_x);
        break;
    }
    case ALONG_Z: {
        if (!differ(over_z, over_slant)) break;
        const uint32_t corner = at(along_z);
        if (is_last) surface.triangle(over_slant, over_z, corner);
        else surface.triangle(over_z, corner, over_slant);
        surface.shore(over_slant, over_z);
        keep_if_on(along_z);
        break;
    }
    case ACROSS | ALONG_X:
        if (differ(over_z, over_slant)) {
            surface.triangle(at(across), over_z, over_slant);
            surface.shore(over_z, over_slant);
            keep_if_on(across);
        }
        if (is_last) {
            const uint32_t corner = at(across);
            surface.triangle(at(along_x), corner, over_slant);
        } else {
            const uint32_t corner = at(along_x);
            surface.triangle(at(across), over_slant, corner);
        }
        break;
    case ACROSS | ALONG_Z: {
        if (differ(over_x, over_slant)) {
            surface.triangle(at(across), over_slant, over_x);
            surface.shore(over_slant, over_x);
            keep_if_on(across);
        }
        const uint32_t corner = at(along_z);
        surface.triangle(at(across), corner, over_slant);
        break;
    }
    case ALONG_X | ALONG_Z:
        if (differ(over_x, over_z)) {
            if (is_last) surface.triangle(at(along_x), over_x, over_z);
            else surface.triangle(over_z, at(along_z), over_x);
            surface.shore(over_x, over_z);
        }
        if (is_last) {
            const uint32_t corner = at(along_z);
            surface.triangle(at(along_x), over_z, corner);
        } else {
            const uint32_t corner = at(along_x);
            surface.triangle(over_x, at(along_z), corner);
        }
        break;
    case ACROSS | ALONG_X | ALONG_Z: {
        const uint32_t by_x = at(along_x), by_z = at(along_z);
        surface.triangle(at(across), by_z, by_x);
        if (is_last ? goes_on(x, z + 1, 0) : goes_on(x, z - 1, 1)) {
            keep(across);
            keep(along_x);
        }
        if (is_last ? goes_on(x + 1, z, 0) : goes_on(x - 1, z, 1)) {
            keep(across);
            keep(along_z);
        }
        if (is_last && goes_on(x + 1, z - 1, 1)) keep(along_z);   // (across its corner; the first half doesn't ask)
        break;
    }
    }
}

void SurfaceMade::ends() {
    of(0x937e90, &surface);
    const uint32_t from[2] = {::at<uint32_t>(0x133a2cc), ::at<uint32_t>(0x133a2d0)}, size[2] = {::at<uint32_t>(0x133a2d4), ::at<uint32_t>(0x133a2d4)};
    field<uint32_t>(water, Water::SURFACE) = tell(0x9384a0, &surface, from, size);
    field<uint32_t>(water, Water::CORNERS) = tell(0x938030, &surface, water + Water::CORNER_COUNT);
    field<float>(water, Water::SIZE) = kept(tell<Exact>(0x90c170, water));
    struct Watcher {
        Watcher *next, *before;
        void *it;
    };
    for (Watcher *watcher = field<Watcher *>(water, Water::WATCHERS); watcher && watcher->next; watcher = watcher->next)
        ask<void>(watcher->it, 0, water, &points, count, field<uint32_t>(water, Water::TOLD_WITH));
}

// 0x90dea0: make the surface of some water again, and tell those that watch it.
void __fastcall water_surface(uint8_t *self) {
    g_repeats_z++;
    field<uint8_t>(self, Water::IS_DRAWN) = 0;
    if (void *const old = field<void *>(self, Water::SURFACE)) {
        if (!--field<uint16_t>(old, 4)) ask<void>(old, 4);
        field<void *>(self, Water::SURFACE) = nullptr;
    }
    ((void(__cdecl *)(void *))0xbce010)(field<void *>(self, Water::CORNERS));
    field<uint32_t>(self, Water::CORNER_COUNT) = 0;
    SurfaceMade made(self);
    if (field<uint32_t>(self, Water::PLACES) != field<uint32_t>(self, Water::FREE_PLACES)) {
        for (Half **half = field<Half **>(self, Water::CELLS) + field<uint32_t>(self, Water::FIRST); half < field<Half **>(self, Water::CELLS) + field<uint32_t>(self, Water::END); half++)
            if (*half) made.covers(*half);
    }
    made.ends();
}

// ---- a train ----------------------------------------------------------------------------------------------------------------------------
// A train goes along its track by its speed, and each of its cars finds out what pulls or holds it there: the slope, the wear, brakes,
// chains, stations. From all that comes the speed it has next.
struct Car {
    enum : uint32_t { TILTS = 0x164, STEP = 0x190, WEIGHT = 0x194, LOOK = 0x190, HAS_LOOK = 0x250, MODE = 0x384, WRECK_STATE = 0xe0, FRONT_JOINT = 0x710, BACK_JOINT = 0x71c, FRONT_ALT = 0x718, SIZE = 0x1c };
    enum : uint32_t { OFF_TRACK = 6 };
};
struct Matrix34 { float rows[4][4]; };

struct TrainGoes {
    enum : uint32_t { RIDE_KIND = 0x38c, STATION_SPEED = 0x398, RUNS_AT = 0x3a0, STEADY = 0x3a4, KIND = 0x6f4, SUB_PART = 0x140 };
    enum : uint32_t { PIECE_START = 0x1c0, PIECE_TRACK = 0x40, PIECE_SPECIAL = 0x190, PIECE_ON = 0x158 };
    uint8_t *const self;
    const float time;
    uint32_t ride_kind = 0;
    float round = 0;   // (how long the track is)
    float forwards = 1, how_fast = 0;
    float place = 0;   // (of the next car)
    float force = 0, weight = 0, rubs = 0;
    int32_t held = 0, wrecked = 0;
    bool must_stop = false, turns = false;   // (at a station)
    float stops_at = 0, turns_at = 0;

    template <class T> T &its(uint32_t at) const { return field<T>(self, at); }
    float &speed() const { return its<float>(Train::SPEED); }
    float &at() const { return its<float>(Train::PLACE); }
    uint32_t state() const { return its<uint32_t>(Train::STATE); }
    void become(uint32_t state) const { ask(self, Train::SET_STATE, state); }
    uint8_t *ride() const { return kept_part<THE_RIDE>(self + Train::RIDE); }
    uint8_t *line() const { return of<uint8_t *>(0x564420, self); }
    bool is_closed() const { return of<uint8_t>(0x5d97a0, line()) != 0; }
    float tail() const { return kept(of<Exact>(0x5657b0, self)); }
    uint8_t *car(int32_t which) const { return kept_part<THE_CAR>(its<uint8_t *>(Train::CARS) + which * Car::SIZE + 4); }
    static uint8_t *track_of(uint8_t *piece) { return ask<uint8_t *>(piece + PIECE_TRACK, 0x94); }
    static float *look(uint8_t *car) { return field<uint8_t>(car, Car::HAS_LOOK) ? (float *)(car + Car::LOOK + 0x30) : nullptr; }

    // The pieces its front and its back are on.
    void find_ends(float back) const {
        struct { float words[3], nearest; } hit;
        Matrix34 turned;
        hit.nearest = __FLT_MAX__;
        for (int row = 0; row < 3; row++)
            for (int i = 0; i < 3; i++) turned.rows[row][i] = row == i;
        turned.rows[3][0] = 0;
        uint8_t *piece;
        const auto keep = [&](float where, uint32_t now, uint32_t slot) {
            const uint32_t known = of(now, self);
            if (!tell<uint8_t>(0x5da220, line(), where, known, &hit, &turned, &piece, 0.5f, 0u, 0u, 0u, 0u, 0u)) return;
            uint32_t found[7];
            tell(0x4ea450, found, piece);
            tell(0x4e6410, self + slot, found);
            of(0x40f730, found);
        };
        keep(at(), 0x5610c0, Train::FRONT);
        keep(back, 0x561120, Train::BACK);
    }
    bool is_limited() const { return ride_kind == 8 || (ride_kind == 7 && !its<uint32_t>(Train::UNLIMITED)); }   // (it stops before the end)
    void moves();
    void car_goes(uint8_t *car, bool is_first, bool is_last);
    void car_on(uint8_t *piece, bool is_first, bool is_last);
    void wreck(uint8_t *car, int32_t which);
    void tilts();
    void speeds_up(float before);
    void keeps_steady() const;
    void update();
};

// Where it is, and the pieces it is on; it may turn round on some of them.
void TrainGoes::moves() {
    uint8_t *const the_ride = ride();
    ride_kind = field<uint32_t>(the_ride, RIDE_KIND);
    round = field<float>(line(), 0x108);
    if (state() == Train::LEAVES) round = kept((Exact)round + its<float>(Train::LENGTH));
    const float before = at(), back_before = tail();
    float back = back_before;
    if (speed() < 0) forwards = -1;
    how_fast = __builtin_fabsf(speed());
    if (Train::goes(state())) {
        at() = kept((Exact)time * speed() + at());
        back = tail();
    }
    if (is_limited()) {
        const Exact end = (Exact)round - 0.001f;
        if (end <= at()) at() = kept(end);
    }
    if (back <= 0 && !is_closed() && speed() < 0 && its<uint8_t>(Train::STOPS) && ride_kind == 2) {
        speed() = 0;
        at() = kept((Exact)its<float>(Train::LENGTH) + 0.1f);
        its<uint8_t>(Train::STOPS) = 0;
    }
    if (is_closed()) {
        if (at() >= round) at() = kept((Exact)at() - round);
        else if (at() < 0) at() = kept((Exact)round + at());
    }
    of(0x561180, self);
    find_ends(back);
    of(0x561180, self);

    if (Train::goes(state())) {
        uint8_t *const front = self + Train::FRONT + 4;
        if (uint8_t *const piece = kept_part<THE_PIECE>(front)) {
            const float start = field<float>(piece, PIECE_START);
            const auto passes = [&](float now, float then) { return tell<uint8_t>(0x5bd670, piece, kept((Exact)now - start), kept((Exact)then - start)) != 0; };
            const auto turn_round = [&] {
                its<uint8_t>(Train::BACKWARDS) = !its<uint8_t>(Train::BACKWARDS);
                const Exact gap = ::at<float>(0x10ee9a4);   // (between trains)
                return gap + gap + its<float>(Train::LENGTH);
            };
            if (speed() > 0) {
                if (passes(at(), before)) at() = kept(turn_round() + at()), find_ends(back);
            } else if (speed() < 0) {
                if (passes(back, back_before)) at() = kept(at() - turn_round()), find_ends(back);
            }
            if (is_limited()) {
                float stop = kept((Exact)round - field<float>(field<uint8_t *>(ride(), KIND), 0xb8));
                if (tell<uint8_t>(0x5dbcd0, line(), &stop) && speed() > 0 && ((uint8_t(__stdcall *)(float, float, float, float))0x59a1e0)(before, at(), speed(), stop)) become(Train::STARTS);
            }
        }
    }
    if (!ask<uint8_t>(ride() + SUB_PART, 0x3c)) ask(ride() + SUB_PART, 0x5c);
}

// A car that has left the track, with what is on it. Cars next to it that tilt come off as well.
void TrainGoes::wreck(uint8_t *car_off, int32_t which) {
    become(Train::LEAVES);
    ask(car_off, 0x1c, time);
    const auto on_it = [&] { return tell<uint8_t *>(0x510d90, car_off, 0u); };
    if (on_it() && !field<uint8_t>(on_it(), 0x1c1)) ask(on_it(), 0x1c, time);
    tell(0x513a60, car_off, time, 0.5f);
    for (int32_t next = which - 1; next <= which + 1; next += 2) {
        if (next < 0 || next >= its<int32_t>(Train::CAR_COUNT)) continue;
        uint8_t *const other = car(next);
        if (field<uint32_t>(other, Car::TILTS) == 5 && field<uint32_t>(other, Car::MODE) != Car::OFF_TRACK) tell(0x525a50, other, Car::OFF_TRACK);
    }
}

// What the piece a car is on does to the train.
void TrainGoes::car_on(uint8_t *piece, bool is_first, bool is_last) {
    enum : uint32_t { STATION = 2, HOLDS = 0x40, NOTHING = 0x4000 };
    enum : uint32_t { TRACK_KIND = 0x10, FLAGS = 0x18, HOW_HELD = 0x64 };
    uint8_t *const track = track_of(piece);
    if (!track) return;
    const uint32_t flags = field<uint32_t>(track, FLAGS), kind = field<uint32_t>(track, TRACK_KIND);
    if (flags & STATION) {
        if (!field<uint8_t>(piece, PIECE_SPECIAL)) {
            if (speed() >= 0 && is_first) must_stop = true, stops_at = field<float>(ride(), STATION_SPEED);
            return;
        }
        if (!(speed() < 0)) return;
        if (its<uint8_t>(Train::STOPS)) {
            turns = true;
            turns_at = -field<float>(ride(), STATION_SPEED);
        } else if (-field<float>(ride(), STATION_SPEED) < speed()) {
            force = kept((Exact)force - of<Exact>(0x5a15e0, ride()));
        }
        if (is_last) must_stop = true, stops_at = -field<float>(ride(), STATION_SPEED);
        return;
    }
    if ((kind == 3 || flags & HOLDS) && field<uint32_t>(track, HOW_HELD) != 7) {
        held++;
        return;
    }
    if (flags & NOTHING) return;
    if (kind == 2) {   // it is driven
        of<Exact>(0x5a1600, ride());   // (these two are asked for, and not used)
        if (uint8_t *const on = kept_part<THE_PIECE>(piece + PIECE_ON + 4)) track_of(on);
        if (state() != Train::RUNS) return;
        const int32_t set = of<int32_t>(0x5c0120, piece);
        const Exact up_to = set < 0 ? (Exact)field<float>(ride(), RUNS_AT) : (Exact)set;
        if (how_fast < up_to) force = kept(of<Exact>(0x5a1610, ride()) + force);
    } else if (kind == 1) {   // it is braked
        if ((Exact)of<int32_t>(0x5c0120, piece) < how_fast) force = kept((Exact)force - of<Exact>(0x5a1600, ride()) * forwards);
    } else {
        float pull, more[2];
        if (tell<uint8_t>(0xbc5090, track, speed(), kept((Exact)place - field<float>(piece, PIECE_START)), &pull, &more[0], &more[1])) force = kept((Exact)pull + force);
    }
}

void TrainGoes::car_goes(uint8_t *the_car, bool is_first, bool is_last) {
    if (its<uint8_t>(Train::BACKWARDS)) {
        const Exact next = (Exact)place + field<float>(the_car, Car::STEP);
        place = kept(next);
        if (next >= round) place = kept((Exact)place - round);
    }
    uint8_t *piece = nullptr;
    float pull, rub;
    tell(0x5274b0, the_car, time, place, (uint32_t)its<uint8_t>(Train::BACKWARDS), speed(), 0.5f, &pull, &rub, &piece);
    weight = kept((Exact)weight + field<float>(the_car, Car::WEIGHT));
    force = kept((Exact)pull + force);
    rubs = kept((Exact)rub + rubs);
    if (piece) car_on(piece, is_first, is_last);
}

// A car that tilts points from the car before it to the one after.
void TrainGoes::tilts() {
    for (int32_t i = 0; i < its<int32_t>(Train::CAR_COUNT); i++) {
        if (field<uint32_t>(car(i), Car::TILTS) != 5 || i <= 0 || i >= its<int32_t>(Train::CAR_COUNT) - 1) continue;
        uint8_t *const before = car(i - 1);
        const float *const its_look = look(before);
        uint8_t *const after = car(i + 1);
        const float *const next_look = look(after);
        if (!its_look || !next_look) continue;
        Matrix34 room, from, to;
        const auto placed = [](Matrix34 &made, const float *turned, const Matrix34 *joint) {
            for (int row = 0; row < 3; row++) {
                for (int k = 0; k < 3; k++) made.rows[row][k] = turned[row * 4 + k];
                made.rows[row][3] = 0;
            }
            for (int k = 0; k < 3; k++) made.rows[3][k] = joint->rows[3][k];
            made.rows[3][3] = 1;
        };
        placed(from, its_look, tell<const Matrix34 *>(field<int32_t>(before, Car::BACK_JOINT) >= 0 ? 0x50b370 : 0x50b330, before, &room));
        placed(to, next_look, tell<const Matrix34 *>(field<int32_t>(after, Car::FRONT_ALT) >= 0 ? 0x50b350 : 0x50b310, after, &room));
        tell(0x50e210, car(i), &from, &to);
    }
}

// The speed it has next, from all its cars found.
void TrainGoes::speeds_up(float before) {
    int32_t rising = 0, falling = 0;
    for (int32_t i = 0; i < its<int32_t>(Train::CAR_COUNT); i++) {
        const float *const turned = look(car(i));
        if (!turned) continue;
        if (turned[9] > 0.05f) rising++;
        else if (turned[9] < -0.05f) falling++;
    }
    if (wrecked >= its<int32_t>(Train::CAR_COUNT)) {
        become(Train::WRECKED);
        return;
    }
    float &gains = its<float>(Train::GAINS);
    const auto stands = [&] { gains = 0, speed() = 0; };
    const auto steady = [&] { return field<float>(ride(), STEADY); };
    if (!Train::may_go(state())) {
        stands();
    } else if (turns) {
        speed() = turns_at;
        gains = 0;
    } else if (__builtin_fabsf(speed()) < (Exact)0.001 && !held && (Exact)rubs * its<float>(Train::STICKS) > __builtin_fabsf(force)) {
        stands();
    } else {
        Exact all = force;
        const float slows = kept((Exact)rubs * its<float>(Train::SLOWS));
        if (!held) {
            if (speed() < 0) all += slows;
            else if (speed() > 0) all -= slows;
        }
        const Exact air = (Exact)field<float>(its<uint8_t *>(Train::SETTINGS), 0x34) * speed() * speed();
        all = speed() >= 0 ? all - air : all + air;
        gains = weight > 0 ? kept(all / weight) : 0;
        speed() = kept((Exact)time * gains + speed());
        if (steady() >= 0 && speed() < 0) speed() = 0;
    }

    if (steady() >= 0 && state() == Train::RUNS) {   // (one kept between two speeds, less uphill and more downhill)
        float fast = speed();
        if (ride_kind == 5 || ride_kind == 8) fast = __builtin_fabsf(speed());
        float least = steady(), most = steady();
        const float set = field<float>(field<uint8_t *>(ride(), KIND), 0x128);
        const Exact change = set < 0 ? (Exact)steady() * 0.25f : (Exact)set;
        if (rising > 0) least = kept((Exact)least - change);
        if (falling > 0) most = kept(change + most);
        if (least < 1) least = 1;
        speed() = fast < least ? least : fast > most ? most : fast;
    }
    if (!must_stop) its<uint8_t>(Train::STOPS) = 0;
    else if ((before <= stops_at && stops_at <= speed()) || (speed() <= stops_at && stops_at <= before)) its<uint8_t>(Train::STOPS) = 1;
}

void TrainGoes::update() {
    its<float>(Train::IN_STATE) = kept((Exact)time + its<float>(Train::IN_STATE));
    if (state() == Train::WRECKED) return;
    moves();

    const float before = speed();
    place = at();
    const bool backwards = its<uint8_t>(Train::BACKWARDS) != 0;
    if (backwards) place = kept((Exact)place - its<float>(Train::LENGTH));
    const Exact first = backwards ? of<Exact>(0x565770, self) + place : (Exact)place - of<Exact>(0x565740, self);
    place = kept(first);
    if (first < 0) place = kept((Exact)place + round);
    for (int32_t i = 0; i < its<int32_t>(Train::CAR_COUNT); i++) {
        uint8_t *const the_car = tell<uint8_t *>(0x561240, self, i);
        const bool is_last = i == its<int32_t>(Train::CAR_COUNT) - 1;
        if (field<uint32_t>(the_car, Car::MODE) == Car::OFF_TRACK) wreck(the_car, i);
        else car_goes(the_car, i == 0, is_last);
        if (!its<uint8_t>(Train::BACKWARDS)) {
            const Exact next = (Exact)place - field<float>(the_car, Car::STEP);
            place = kept(next);
            if (next < 0) place = kept((Exact)place + round);
        }
        if (field<uint32_t>(the_car, Car::MODE) == Car::OFF_TRACK && field<uint32_t>(the_car, Car::WRECK_STATE) == 3) wrecked++;
        tell(0x526a70, the_car, time);
    }
    tilts();
    speeds_up(before);
}

// 0x577d00: a train, a step of time on.
void __thiscall train_goes(uint8_t *self, float time) {
    g_repeats_z++;
    TrainGoes{self, time}.update();
}

// ---- a golf course's lines ---------------------------------------------------------------------------------------------------------------
// What the game's makers could have drawn over a course of golf (nothing in the game asks for it): the ways of its animations, the ends of
// each piece's track, its middle line, its holes, or a queue at its start and end.
struct GolfLines {
    enum : uint32_t { WHAT = 0x12f54c0, WHICH_WAY = 0x12f54c4, WHITE = 0xffffffff, YELLOW = 0xffffff00, RED = 0xffff0000, GREEN = 0xff00ff00, BLUE = 0xff0000ff, CYAN = 0xff00ffff };
    enum What : uint32_t { MIDDLE_LINE = 2, HOLES = 3, QUEUE = 5, ENDS = 10 };
    enum : uint32_t { TRACK = 0x54, LAST_PIECE = 0x70, LENGTH = 0x108, STOPS = 0x154, STOP_COUNT = 0x158 };
    struct Stop {
        uint32_t unknown;
        float ends, more[2], begins;
        uint32_t others, kind, rest[2];
    };
    static_assert(sizeof(Stop) == 0x24);
    struct Point { float x, y, z; };
    struct Hit { Point place; float nearest; };
    struct Side {   // of a track: its line, each point with a way at either end
        int32_t count;
        const struct Knot { Point place, way_out, way_in; } *knots;
        const Knot &last() const { return knots[count - 1]; }
    };
    struct Track { uint32_t unknown[10]; const Side *right, *left; };
    uint8_t *const self;
    const uint32_t what;

    float length() const { return field<float>(self, LENGTH); }
    static void line(const Point &from, const Point &to, uint32_t colour, uint32_t other) { tell(0x481620, singleton(0x481560), &from, &to, colour, other); }
    static void line(const Point &from, const Point &to, uint32_t colour) { line(from, to, colour, colour); }
    static void along(const void *path, const Matrix34 &where, uint32_t colour) { ((void(__fastcall *)(const void *, const Matrix34 *, uint32_t))0x5d2ab0)(path, &where, colour); }
    static uint32_t coloured(float red, float green, float blue) {
        uint32_t made;
        return *tell<uint32_t *>(0x402c40, &made, red, green, blue, 1.0f);
    }
    static void begin(Hit &hit, Matrix34 &turned) {
        hit.nearest = __FLT_MAX__;
        for (int row = 0; row < 3; row++)
            for (int i = 0; i < 3; i++) turned.rows[row][i] = row == i;
        turned.rows[3][0] = 0;
    }
    bool place_at(float along, Hit &hit, Matrix34 &turned, uint32_t way = 0) const { return tell<uint8_t>(0x5da220, self, along, 0u, &hit, &turned, 0u, 0.5f, way, 0u, 0u, 0u, 0u) != 0; }
    void ways(uint8_t *piece, const Matrix34 &where) const;
    void ends(uint8_t *track_part, const Matrix34 &where) const;
    void piece(uint8_t *it) const;
    void holes() const;
    void queue(int32_t many) const;
};

// The ways of a hole's animations: on and off it and round, then each stroke's, as many as there are.
void GolfLines::ways(uint8_t *piece, const Matrix34 &where) const {
    uint8_t *const the_ride = of<uint8_t *>(0x59acc0, kept_part<0x12f54e0>(self + TRACK));
    const auto drawn = [&](const Animation &way, uint32_t colour) { if (way.path) along(way.path, where, colour); };
    Text path;
    ask(the_ride, 0x40, &path.block);
    const OpenFile file(path.block);
    Text name;
    tell(0x4e63e0, piece, &name.block);
    first_part_only(name.block);
    const auto found = [&](const char *which) {
        Text whole;
        return Animation(*joined(name.block, &whole.block, which), file.room);
    };
    const Animation on(found("WalkOn")), off(found("WalkOff")), round(found("Loop"));
    drawn(on, RED);
    drawn(off, GREEN);
    drawn(round, WHITE);
    for (int hole = 1; hole;) {
        for (int stroke = 1; stroke;) {
            char number[0x20];
            print(number, "%02dStroke%02d", hole, stroke);
            const auto of_stroke = [&](const char *which) {
                Text start, whole;
                return Animation(*joined(*joined(name.block, &start.block, which), &whole.block, number), file.room);
            };
            const Animation walk(of_stroke("Walk")), ball(of_stroke("Ball"));
            drawn(walk, BLUE);
            drawn(ball, CYAN);
            if (walk.path || ball.path) {
                stroke++;
            } else {
                hole = stroke == 1 ? 0 : hole + 1;   // (a hole without a stroke is past the last)
                stroke = 0;
            }
        }
    }
}

// An arrow out of either end of a piece's track, and one across it. The sums are in the order the game's compiler left them in.
template <int X, int Y, int Z> struct Placed {
    Exact x, y;
    float z;
    Placed(const Matrix34 &m, Exact px, Exact py, Exact pz) {
        const auto one = [&](int i, auto sum) { return sum(px * m.rows[0][i], py * m.rows[1][i], pz * m.rows[2][i]) + m.rows[3][i]; };
        x = one(0, summed<X>);
        y = one(1, summed<Y>);
        z = kept(one(2, summed<Z>));
    }
};
void GolfLines::ends(uint8_t *track_part, const Matrix34 &where) const {
    const Point *const off = singleton<const Point *>(0x59a1d0);
    const auto track = [&] { return ask<const Track *>(track_part, 0x94); };
    const auto middle = [](const Point &left, const Point &right) { return Point{kept(((Exact)right.x + left.x) * 0.5f), kept(((Exact)right.y + left.y) * 0.5f), kept(((Exact)right.z + left.z) * 0.5f)}; };
    // From the middle, `reach` along a way made a unit (of the given squared length).
    struct Tip { float x, y; Exact z; };
    const auto tip = [](const Point &from, const Point &way, Exact squared_length, float reach) {
        const Exact long_ = root(squared_length);
        Exact x = 0, y = 0;
        float z = 1;
        if (long_ != 0) {
            const float scale = kept(1.0f / long_);
            x = (Exact)scale * way.x, y = (Exact)scale * way.y, z = kept((Exact)scale * way.z);
        }
        return Tip{kept((Exact)kept(x * reach) + from.x), kept(y * reach + from.y), (Exact)z * reach + from.z};
    };
    const auto arrow = [&](const auto &from, const auto &to, uint32_t colour) {
        const Point tail = {kept(from.x + off->x), kept(from.y + off->y), kept((Exact)from.z + off->z)};
        // (the tip's second one is rounded before it is moved)
        const Point head = {kept(to.x + off->x), kept((Exact)kept(to.y) + off->y), kept((Exact)to.z + off->z)};
        line(tail, head, colour, WHITE);
    };
    constexpr int XYZ_BACK = 210, X_Z_Y = 21;
    const auto against = [](const Point &left, const Point &right) { return Point{kept(-(Exact)right.x - left.x), kept(-(Exact)right.y - left.y), kept(-(Exact)right.z - left.z)}; };
    {
        const Track *const at = track();
        const Point from = middle(at->left->knots->place, at->right->knots->place);
        const Track *const again = track();
        const Point way = against(again->left->knots->way_in, again->right->knots->way_in);
        const Tip to = tip(from, way, squared<X_Z_Y>(way.x, way.y, way.z), 5);
        arrow(Placed<XYZ_BACK, X_Z_Y, X_Z_Y>(where, from.x, from.y, from.z), Placed<XYZ_BACK, X_Z_Y, X_Z_Y>(where, to.x, to.y, to.z), GREEN);
    }
    {
        const Track *const at = track();
        const Point from = middle(at->left->last().place, at->right->last().place);
        const Track *const again = track();
        const Point way = against(again->left->last().way_out, again->right->last().way_out);
        const Tip to = tip(from, way, squared<XYZ_BACK>(way.x, way.y, way.z), 5);
        arrow(Placed<X_Z_Y, XYZ_BACK, XYZ_BACK>(where, from.x, from.y, from.z), Placed<XYZ_BACK, XYZ_BACK, XYZ_BACK>(where, to.x, to.y, to.z), RED);
    }
    {
        const Track *const at = track();
        const Point from = middle(at->left->knots->place, at->right->knots->place);
        const Track *const again = track();
        const Point &a = again->left->knots->place, &b = again->right->knots->place;
        const Point way = {kept((Exact)b.x - a.x), kept((Exact)b.y - a.y), kept((Exact)b.z - a.z)};
        const Tip to = tip(from, way, squared<X_Z_Y>(way.x, way.y, way.z), 2.5f);
        arrow(Placed<XYZ_BACK, XYZ_BACK, XYZ_BACK>(where, from.x, from.y, from.z), Placed<XYZ_BACK, XYZ_BACK, XYZ_BACK>(where, to.x, to.y, to.z), GREEN);
    }
    {
        const Track *const at = track();
        const Point from = middle(at->left->last().place, at->right->last().place);
        const Track *const again = track();
        const Point &a = again->right->last().place, &b = again->left->last().place;
        const Exact z = (Exact)b.z - a.z;
        const Point way = {kept((Exact)b.x - a.x), kept((Exact)b.y - a.y), kept(z)};
        const Tip to = tip(from, way, summed<XYZ_BACK>((Exact)way.x * way.x, (Exact)way.y * way.y, z * way.z), 2.5f);
        arrow(Placed<XYZ_BACK, X_Z_Y, X_Z_Y>(where, from.x, from.y, from.z), Placed<X_Z_Y, X_Z_Y, X_Z_Y>(where, to.x, to.y, to.z), RED);
    }
}

void GolfLines::piece(uint8_t *it) const {
    enum : uint32_t { LOOK = 0x98, TRACK_PART = 0x40, SPECIAL = 0x190, PLACED = 0xf0 };
    const Matrix34 where = field<Matrix34>(kept_part<0x130b5c8>(it + LOOK), PLACED);
    const auto ride_kind = [&] { return field<uint32_t>(of<uint8_t *>(0x59acc0, kept_part<0x12f54e0>(self + TRACK)), 0x38c); };
    if (ride_kind() == 9 || ride_kind() == 13) ways(it, where);

    int32_t way = at<int32_t>(WHICH_WAY);
    const bool special = field<uint8_t>(it, SPECIAL) != 0;
    if (way == 3) way = of<uint8_t>(0x5c1590, it) ? 2 : 0;
    const auto track = [&] { return ask(it + TRACK_PART, 0x94); };
    void *const first = tell<void *>(0xbc5ab0, (void *)track(), way);
    void *const second = tell<void *>(0xbc5b40, (void *)track(), way);
    along(first, where, special ? YELLOW : WHITE);
    along(second, where, special ? WHITE : YELLOW);
    if (what == ENDS) ends(it + TRACK_PART, where);
}

// Each stop, where it begins and where it ends, with a stroke for its number, and a taller line half way between.
void GolfLines::holes() const {
    uint32_t colour = what;   // (a stop of another kind has the last one used)
    for (int32_t i = 0; i < field<int32_t>(self, STOP_COUNT); i++) {
        const Stop &stop = field<const Stop *>(self, STOPS)[i];
        switch (stop.kind) {
        case 0: colour = coloured(0, 1, 0); break;
        case 1: colour = coloured(1, 0, 0); break;
        case 2: colour = coloured(0, 0, 1); break;
        case 3: colour = coloured(0, 1, 1); break;
        case 5: colour = coloured(1, 1, 0); break;
        }
        Hit hit;
        Matrix34 turned;
        begin(hit, turned);
        const auto &along = turned.rows[0], &up = turned.rows[1], &across = turned.rows[2];
        const auto post = [&](float to_side) {   // (a step along and ten up; the strokes go to one side, each lower)
            const float step = to_side * 0.2f;
            hit.place = {kept((Exact)along[0] * step + hit.place.x), kept((Exact)along[1] * step + hit.place.y), kept((Exact)kept((Exact)along[2] * step) + hit.place.z)};
            Point top = {kept((Exact)up[0] * 10.0f + hit.place.x), kept((Exact)up[1] * 10.0f + hit.place.y), kept((Exact)kept((Exact)up[2] * 10.0f) + hit.place.z)};
            line(hit.place, top, colour);
            for (int32_t k = 0; k < i; k++) {
                line(top, {kept((Exact)across[0] * to_side + top.x), kept((Exact)across[1] * to_side + top.y), kept((Exact)across[2] * to_side + top.z)}, colour);
                top = {kept(top.x - (Exact)up[0] * 0.2f), kept(top.y - (Exact)up[1] * 0.2f), kept((Exact)top.z - kept((Exact)up[2] * 0.2f))};
            }
        };
        if (place_at(stop.ends, hit, turned)) post(1);
        if (place_at(stop.begins, hit, turned)) post(-1);

        colour = tell(0x5d67e0, self, i) ? coloured(1, 0, 0) : coloured(0, 1, 0);
        float middle = kept(((Exact)stop.begins + stop.ends) * 0.5f);
        if (stop.begins < stop.ends) middle = kept((Exact)length() * 0.5f + middle);   // (it goes over the start)
        if (middle >= length()) middle = kept((Exact)middle - length());
        if (place_at(middle, hit, turned))
            line(hit.place, {kept((Exact)up[0] * 20.0f + hit.place.x), kept((Exact)up[1] * 20.0f + hit.place.y), kept((Exact)kept((Exact)up[2] * 20.0f) + hit.place.z)}, colour);
    }
}

// A post at the start of the course and one at its end, each with so many strokes.
void GolfLines::queue(int32_t many) const {
    Hit hit;
    Matrix34 turned;
    begin(hit, turned);
    const auto post = [&](float to_side, uint32_t colour) {
        const auto moved = [&](const Point &from, const float *by) { return Point{kept((Exact)by[0] * to_side + from.x), kept((Exact)by[1] * to_side + from.y), kept((Exact)by[2] * to_side + from.z)}; };
        hit.place = moved(hit.place, turned.rows[0]);
        Point top = {hit.place.x, kept((Exact)hit.place.y + 10.0f), hit.place.z};
        line(hit.place, top, colour);
        for (int32_t k = 0; k < many; k++) {
            line(top, moved(top, turned.rows[2]), colour);
            top.y = kept((Exact)top.y - 0.5f);
        }
    };
    if (place_at(0, hit, turned)) post(1, coloured(0, 1, 0));
    if (place_at(kept((Exact)length() - 0.001f), hit, turned)) post(-1, coloured(1, 0, 0));
}

// 0x5dc5b0: the lines asked for, if any.
void __thiscall golf_lines(uint8_t *self, int32_t many) {
    g_repeats_z++;
    const GolfLines lines{self, at<uint32_t>(GolfLines::WHAT)};
    if (!lines.what) return;
    SurfaceMade::the_land();   // (only to have it ready)
    if (uint8_t *const first = of<uint8_t *>(0x5d4f10, self)) {
        for (uint8_t *piece = first;;) {
            lines.piece(piece);
            piece = kept_part<THE_PIECE>(piece + 0x15c);
            if (!piece || piece == kept_part<THE_PIECE>(self + GolfLines::LAST_PIECE)) break;
        }
    }
    if (lines.what == GolfLines::MIDDLE_LINE) {
        uint32_t way = at<uint32_t>(GolfLines::WHICH_WAY);
        if (way < 6 || way > 25) way = 0;
        Exact next = 0;
        while (next < lines.length()) {
            const float along = kept(next);
            GolfLines::Hit hit;
            Matrix34 turned;
            GolfLines::begin(hit, turned);
            if (lines.place_at(along, hit, turned, way)) tell(0x481ef0, singleton(0x481560), &hit, &turned, 0.5f);
            next = (Exact)along + 1.0f;
        }
    } else if (lines.what == GolfLines::HOLES) {
        lines.holes();
    } else if (lines.what == GolfLines::QUEUE) {
        lines.queue(many);
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x90dea0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x24, 0x91, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZ::WaterSurface", 0x90dea0, first_0x90dea0, (&water_surface), &g_repeats_z);
static const uint8_t first_0x577d00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x7c, 0xfc, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZ::TrainGoes", 0x577d00, first_0x577d00, (&train_goes), &g_repeats_z);
static const uint8_t first_0x5dc5b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x17, 0x5b, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZ::GolfLines", 0x5dc5b0, first_0x5dc5b0, (&golf_lines), &g_repeats_z);
