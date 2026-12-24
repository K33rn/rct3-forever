// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): what a piece of track does to a
// train, the park's paths drawn, a car's parts drawn as lines.
#include "exact_math.h"
#include "repeats.h"
#include "trains.h"

namespace {

volatile long g_repeats_za;

struct Matrix34 { float rows[4][4]; };

// ---- what a piece of track does to a train ------------------------------------------------------------------------------------------------
// The pieces a train's cars are on hold it, drive it, brake it or let it roll, each by the train's state; some ask for a speed of their own.
struct Asked {   // what the train is to do next
    float time;
    uint32_t unknown[3], kind, others[3];
    uint8_t must_stop;
    float stops_at;
    uint8_t has_speed;
    float speed;
    void set(float to) { has_speed = 1, speed = to; }
    void stop(float at) { must_stop = 1, stops_at = at; }
};
static_assert(__builtin_offsetof(Asked, kind) == 0x10 && __builtin_offsetof(Asked, stops_at) == 0x24 && __builtin_offsetof(Asked, speed) == 0x2c);
struct Found {   // about all its cars
    uint32_t unknown;
    int32_t held, on_nothing;
    float force;
    void push(Exact by) { force = kept(by + force); }
    void hold(Exact by) { force = kept(force - by); }
};

struct Pulls {
    enum : uint32_t { LINE = 0xdc, STOP = 0xbc, WAITS_AT = 0x27c, SPECIALS = 0x300, PIECES = 0x304 };
    enum : uint32_t { TO_STATION = 0x0f, STOPPING = 0x16, IN_QUEUE = 0x1e, TO_FREE = 0x22, FREE = 0x24, BY_SETTING = 0x34, SLOWS_DOWN = 0x46 };
    enum : uint32_t { STATION_SPEED = 0x398, RUNS_AT = 0x3a0, STEADY = 0x3a4, KIND = 0x6f4 };
    enum : uint32_t { TRACK_KIND = 0x10, FLAGS = 0x18, HOW_HELD = 0x64 };
    enum : uint32_t { FAST = 0x5a15c0, SLOWER = 0x5a15d0, STATION_PULL = 0x5a15e0, SLOWER_AT_FIRST = 0x5a15f0, BRAKES = 0x5a1600, DRIVES = 0x5a1610 };
    uint8_t *const self;
    Asked &asked;
    Found &found;
    uint8_t *const piece;
    const bool is_first, is_last;
    uint8_t *const track;

    template <class T> T &its(uint32_t at) const { return field<T>(self, at); }
    float speed() const { return its<float>(Train::SPEED); }
    float how_fast() const { return __builtin_fabsf(speed()); }
    uint32_t state() const { return its<uint32_t>(Train::STATE); }
    uint8_t *ride() const { return kept_part<THE_RIDE>(self + Train::RIDE); }
    Exact value(uint32_t which) const { return of<Exact>(which, ride()); }
    float forwards() const { return speed() < 0 ? -1 : 1; }
    uint8_t *line() const { return of<uint8_t *>(0x564420, self); }
    int32_t setting() const { return of<int32_t>(0x5c0120, piece); }
    uint32_t track_kind() const { return field<uint32_t>(track, TRACK_KIND); }
    uint32_t flags() const { return field<uint32_t>(track, FLAGS); }
    bool holds() const { return (track_kind() == 3 || flags() & 0x40) && field<uint32_t>(track, HOW_HELD) != 7; }
    // The ride's kind has a second part to its settings.
    static bool has_more(uint8_t *kind) { return field<uint8_t>(of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, kind)), 1) >= 2; }
    bool rolls(float where) const {   // (by the slope)
        float pull, more[2];
        if (!tell<uint8_t>(0xbc5090, track, speed(), where, &pull, &more[0], &more[1])) return false;
        found.push(pull);
        return true;
    }
    float along(float place) const {   // the place on this piece
        float where = kept((Exact)place - field<float>(piece, 0x1c0));
        tell(0x5dbcd0, kept_part<0x12f5638>(self + LINE), &where);
        return where;
    }
    bool on_station(float where) const;
    void driven() const;
    void rolled(float where) const;
    void on_track(uint8_t *car) const;
    void stopping() const;
    void in_queue() const;
    void then() const;
};

// A station: the train stops there with its first car (its last, at one gone through backwards).
bool Pulls::on_station(float where) const {
    if (!tell<uint8_t>(0x5bf000, piece, where, speed())) return false;
    its<uint32_t>(SPECIALS)++;
    const bool backwards = field<uint8_t>(piece, 0x190) != 0;
    if (backwards ? !(speed() < 0) : !(speed() >= 0)) return true;
    const auto station_speed = [&] { return backwards ? -field<float>(ride(), STATION_SPEED) : field<float>(ride(), STATION_SPEED); };
    if (its<uint8_t>(Train::STOPS)) asked.set(station_speed());
    else if (!backwards && speed() < station_speed()) found.push(value(STATION_PULL));
    else if (backwards && station_speed() < speed()) found.hold(value(STATION_PULL));
    if (backwards ? is_last : is_first) asked.stop(station_speed());
    return true;
}

// A chain, or wheels that drive it.
void Pulls::driven() const {
    float brakes = kept(value(BRAKES));
    uint8_t *const next = kept_part<THE_PIECE>(piece + 0x15c);
    if (!next || field<uint32_t>(ask<void *>(next + 0x40, 0x94), TRACK_KIND) != 2) brakes = kept((Exact)brakes + brakes);   // (the last of them)
    if (state() == TO_STATION) {
        if (how_fast() > 2.0f) found.hold((Exact)forwards() * brakes);
        else asked.set(2);
    } else if (state() == BY_SETTING) {
        const int32_t set = setting();
        if (how_fast() > (Exact)set) found.hold((Exact)forwards() * brakes);
        else asked.set(kept(set));
    } else if (state() == Train::RUNS) {
        const int32_t set = setting();
        if (how_fast() < (set < 0 ? (Exact)field<float>(ride(), RUNS_AT) : (Exact)set)) found.push(value(DRIVES));
    }
}

// Neither held nor driven. Some kinds of ride push a slow train on over certain pieces.
void Pulls::rolled(float where) const {
    enum : uint32_t { PUSH_FLAG = 0x1000, SLOW = 0x188, PUSH = 0x18c, NO_SLOPE = 0x184 };
    const auto kind = [&] { return field<uint8_t *>(of<uint8_t *>(0x560f80, self), KIND); };
    uint8_t *const its_kind = kind();
    if (!has_more(its_kind) || !field<uint32_t>(its_kind, NO_SLOPE)) rolls(where);
    if (field<uint32_t>(track, 0x48) && field<uint32_t>(track, HOW_HELD)) return;
    if (!field<uint32_t>(track, 0xd8) && !(flags() & PUSH_FLAG)) return;
    uint8_t *const again = kind();
    if (!has_more(again)) return;
    const float slow = field<float>(again, SLOW);
    if (!(slow >= 0) || !(slow > speed())) return;
    uint8_t *const last = kind();
    found.push(has_more(last) ? field<float>(last, PUSH) : 0.0f);
}

void Pulls::on_track(uint8_t *car) const {
    its<uint32_t>(PIECES)++;
    const float *const place = field<uint8_t>(car, 0x250) ? &field<float>(car, 0x198) : nullptr;
    const float of_car = place ? along(*place) : 0, of_train = along(its<float>(Train::PLACE));
    const uint32_t kind = track_kind();
    if ((kind == 0x56 || kind == 0x57) && rolls(of_train)) return;
    if (place && on_station(of_car)) return;
    if (holds()) {
        found.held++;
    } else if (flags() & 0x4000) {
        found.on_nothing++;
    } else if (kind == 2) {
        driven();
    } else if (kind == 1) {
        if (how_fast() > (Exact)setting()) {
            const float way = forwards();
            found.hold(value(BRAKES) * way);
        }
    } else {
        rolled(of_train);
    }
}

// A train that is to stop at one of the track's stops: how fast it may still go.
void Pulls::stopping() const {
    enum : uint32_t { STOPS = 0x110, STOP_COUNT = 0x114, STOP_SIZE = 0x30 };
    float fastest = kept(value(FAST));
    if (asked.kind == 3 || asked.kind == 12) fastest = 1;
    const float slower = kept(value(asked.kind == 1 ? SLOWER_AT_FIRST : SLOWER));
    if (field<float>(ride(), STEADY) >= 0 && field<float>(ride(), STEADY) < fastest) fastest = field<float>(ride(), STEADY);
    if (its<int32_t>(STOP) < 0 || its<int32_t>(STOP) >= field<int32_t>(line(), STOP_COUNT)) return;

    const auto stop = [&] {
        const uint32_t which = its<uint32_t>(STOP);
        return field<uint8_t *>(line(), STOPS) + which * STOP_SIZE;
    };
    float place = 0;
    const float further = kept(of<Exact>(0x5d37d0, stop()));
    switch (of(0x5d37b0, stop())) {
    case 0: place = kept((Exact)further + field<float>(stop(), 0x10)); break;
    case 1: place = kept((Exact)field<float>(stop(), 4) + its<float>(Train::LENGTH) + further); break;
    }
    tell(0x5dbcd0, line(), &place);
    const Exact may = tell<Exact>(0x5606a0, self, fastest, its<float>(Train::PLACE), place);
    fastest = may < 0.5f ? 0.5f : kept(may);
    if (value(FAST) != fastest) {
        asked.set(kept((Exact)forwards() * fastest));
    } else if (speed() >= 0) {
        if (speed() > fastest) found.hold(slower);
        else asked.set(fastest);
    } else {
        if (-fastest > speed()) found.push(slower);
        else asked.set(-fastest);
    }
    if (!asked.has_speed) return;
    // Not all of it at once.
    uint8_t *const kind = field<uint8_t *>(ride(), KIND);
    const float gains = has_more(kind) ? field<float>(kind, 0x194) : 4.0f;
    if (asked.speed > 0 && speed() < asked.speed) asked.set(kept((Exact)gains * asked.time + speed()));
    if (asked.speed < 0 && speed() > asked.speed) asked.set(kept(speed() - (Exact)gains * asked.time));
}

// One that goes up to where it waits, slower for the last bit.
void Pulls::in_queue() const {
    float most = 4;
    const uint32_t which = its<uint32_t>(WAITS_AT);
    uint8_t *const its_line = line();
    uint8_t *const the_ride = ride();
    float place = kept(of<Exact>(0x5ae460, the_ride) + field<float>(field<uint8_t *>(its_line, 0x13c), which * 0x20 + 4));
    place = kept(place - of<Exact>(0x5a1dc0, the_ride));
    if (tell<uint8_t>(0x5dbbf0, line(), its<float>(Train::PLACE), kept((Exact)place - 1.0f), place)) most = 0.5f;
    const Exact slower = value(SLOWER);
    if (speed() > most) found.hold(slower);
    else asked.set(most);
}

// What it does by its state, whatever it is on.
void Pulls::then() const {
    if (state() == STOPPING) stopping();
    if (state() == IN_QUEUE) {
        in_queue();
    } else if (state() == TO_FREE) {
        if (is_first && !(flags() & 0x20) && track_kind() != 0x1d && track_kind() != 2 && !holds()) ask(self, Train::SET_STATE, (uint32_t)FREE);
    } else if (state() == SLOWS_DOWN) {
        const float way = forwards();
        found.hold(value(BRAKES) * way);
    }
}

// 0x568b80: one car of a train on its piece.
void __thiscall train_pulled(uint8_t *self, Asked *asked, Found *found, uint8_t *piece, uint32_t is_first, uint32_t is_last, uint8_t *car) {
    g_repeats_za++;
    if (!piece) return;
    const Pulls pulls{self, *asked, *found, piece, (uint8_t)is_first != 0, (uint8_t)is_last != 0, ask<uint8_t *>(piece + 0x40, 0x94)};
    pulls.on_track(car);
    pulls.then();
}

// ---- the park's paths drawn ----------------------------------------------------------------------------------------------------------------
// The paths are cut into tiles, for each type of path: those in view are drawn, first their tops, then their sides, then the queues.
struct PathTiles {
    enum : uint32_t { COLUMNS = 0x60, ROWS = 0x64, TYPES = 0x68, TYPE_COUNT = 0x70, ALL_CHANGED = 0x90 };
    enum : uint32_t { DEVICE = 0x13d0db8, CAMERA = 0x1400160, CAMERA_CHANGED = 0x1400304, NEARER_BY = 0x14002fc, IN_VIEW = 0x1400240, STATISTICS = 0x1306280, MAXIMUM_ROWS = 32 };
    struct Tile {
        uint32_t unknown[6];
        uint8_t has_changed;
        void *buffers[3];
        struct Squares { const void *corners; uint32_t more, count; } squares[3];   // (each of four corners of 32 bytes)
    };
    static_assert(sizeof(Tile) == 0x4c && __builtin_offsetof(Tile, squares) == 0x28);
    struct Type {
        uint32_t reference;
        void *kind;
        uint32_t others[3];
        Tile *tiles;
        uint32_t more[2];
    };
    static_assert(sizeof(Type) == 0x20);
    struct Land {
        void *functions;
        uint8_t wide;
        uint32_t other;
        float x0, z0, cell_x, cell_z;
    };
    struct Point { float x, y, z; };
    uint8_t *const self;
    void *const device;
    Land *land = nullptr;
    int32_t first_row = 0, last_row = 0;
    int32_t first[MAXIMUM_ROWS], last[MAXIMUM_ROWS];

    explicit PathTiles(uint8_t *paths) : self(paths), device(::at<void *>(DEVICE)) {}
    int32_t columns() const { return field<int32_t>(self, COLUMNS); }
    template <class F> void each_type(F f) const {
        for (int32_t i = 0; i < field<int32_t>(self, TYPE_COUNT); i++) f(field<Type *>(self, TYPES)[i]);
    }
    template <class F> void each_in_view(const Type &type, F f) const {
        for (int32_t row = first_row; row <= last_row; row++)
            for (int32_t column = first[row]; column <= last[row]; column++) f(type.tiles[row * columns() + column]);
    }
    static void nearer(void *to_device, float by) {
        ::at<uint32_t>(CAMERA_CHANGED) |= 1;
        ::at<float>(NEARER_BY) = by;
        of(0xcd75c0, (void *)CAMERA);
        ask(to_device, 0xb8, 2u, (const void *)IN_VIEW);
    }
    void look();
    void draw_layer(uint32_t which, uint32_t sky) const;
    void draw();
};

// Which tiles are in view: the rows, then the columns of each.
void PathTiles::look() {
    constexpr float TILE = 16;
    uint8_t *const terrain = singleton<uint8_t *>(0x40a090);
    if (!(field<uint8_t>(terrain, 0x2c) & 1)) of(0x800860, terrain);
    land = field<Land *>(terrain, 0x54);
    float lowest, highest;
    ask(land, 0x3c, &lowest, &highest);
    const auto seen = [](const Point &from, const Point &to, const Point &step, int32_t steps, int32_t &first_seen, int32_t &last_seen) {
        float begin = 0, end = (float)steps;
        ask((void *)CAMERA, 0x20, &from, &to, &step, &begin, &end);
        const Exact down = below(end), up = below(begin);
        first_seen = whole(kept(begin <= up ? up : up + 1.0f));
        last_seen = whole(kept(down));
    };
    const Point across = {kept((Exact)land->cell_x * TILE), 0, 0};
    seen({land->x0, lowest, land->z0}, {kept((Exact)land->wide * land->cell_x + land->x0), highest, kept((Exact)land->cell_z * TILE + land->z0)}, {0, 0, kept((Exact)land->cell_z * TILE)}, field<int32_t>(self, ROWS) - 1, first_row, last_row);
    for (int32_t row = first_row; row <= last_row; row++) {
        const auto side = [&](int32_t of_row) { return kept((Exact)(of_row * 16) * land->cell_z + land->z0); };
        seen({land->x0, lowest, side(row)}, {kept((Exact)land->cell_x * TILE + land->x0), highest, side(row + 1)}, across, columns() - 1, first[row], last[row]);
    }
}

// One layer of every type: the buffers there are, then what is still in memory in one that is made for it.
void PathTiles::draw_layer(uint32_t which, uint32_t sky) const {
    void *const counts = (void *)STATISTICS;
    const auto picture = [which](const Type &type) -> uint32_t {
        uint8_t *const kind = part_of((void *)&type.kind, which == 2 ? 0x130647c : 0x13063f0);
        if (which != 2) {
            const uint32_t *const its = field<const uint32_t *>(kind, which ? 0xd8 : 0xd4);
            return its ? its[2] : 0;
        }
        enum : uint32_t { TEXTURE = 0x70, TEXTURE_NAME = 0x74 };
        if (!field(kind, TEXTURE) && field(kind, TEXTURE_NAME)) of(0x738d10, kind);
        uint32_t *const loaded = field<uint32_t *>(kind, TEXTURE);
        return loaded ? of(0xcc1c60, (const void *)loaded[0]) : 0;
    };
    const auto drawn = [&](void *buffer, uint32_t is_ours) {
        ask(device, 0x44, buffer);
        tell(0xcd63a0, counts, buffer, is_ours);
    };
    each_type([&](const Type &type) {
        bool begun = false;
        int32_t squares = 0;
        each_in_view(type, [&](const Tile &tile) {
            if (void *const &buffer = tile.buffers[which]) {
                if (!begun) {
                    uint16_t shown_with[0x10];
                    const uint32_t its_picture = picture(type);
                    ask(device, 0xac, its_picture, tell(0x431070, shown_with, &sky, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun));
                    of(0xcd6480, counts);
                    begun = true;
                }
                drawn(buffer, 0);
            }
            squares += tile.squares[which].count;
        });
        if (!squares) return;
        const uint32_t most = 0x7fffffff, one = 1;
        uint16_t shown_with[0x10];
        const uint32_t its_picture = picture(type);
        ask(device, 0xac, its_picture, tell(0x71f340, shown_with, &sky, &one, &most, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun, &begun));
        of(0xcd6480, counts);

        void *const corners = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(squares * 4, 0x1005, 3);
        if (void *const to = ask<void *>(corners, 8, 0u, (uint32_t)squares * 4, 0u))
            each_in_view(type, [&](const Tile &tile) {   // (the game puts them all in the same place, the last one's over the others)
                const Tile::Squares &its = tile.squares[which];
                if (its.count) __builtin_memcpy(to, its.corners, its.count * 0x80);
            });
        ask(corners, 0xc);
        static constexpr int TWO_TRIANGLES[] = {0, 2, 1, 1, 2, 3};
        void *const order = ((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(squares * 6, 3);
        if (uint16_t *to = ask<uint16_t *>(order, 8, 0u, (uint32_t)squares * 6, 0u))
            for (int32_t i = 0; i < squares; i++)
                for (const int corner : TWO_TRIANGLES) *to++ = (uint16_t)(i * 4 + corner);
        ask(order, 0xc);
        void *const made = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, corners, order, 0x40000000, 0, 0, 0, 0, 0, 0);
        drawn(made, 1);
        if (!--field<uint16_t>(made, 4)) ask(made, 4);
        if (!--field<uint16_t>(corners, 4)) ask(corners, 0, 1u);
        if (!--field<uint16_t>(order, 4)) ask(order, 0, 1u);
    });
}

void PathTiles::draw() {
    nearer(device, 0.01f);
    if (::at<uint8_t>(CAMERA_CHANGED) & 2) of(0xcd69c0, (void *)CAMERA);
    look();
    each_type([&](const Type &type) {
        each_in_view(type, [&](Tile &tile) {
            if (!field<uint8_t>(self, ALL_CHANGED)) {
                if (!tile.has_changed) return;
                tile.has_changed = 0;
            }
            of(0x725150, &tile);
        });
    });
    field<uint8_t>(self, ALL_CHANGED) = 0;

    const auto lighting = [] { return singleton(0x425920); };
    of(0x9fcaf0, lighting());
    float placed[16];
    const void *const from = tell<const void *>(0x8bdf80, land, placed);
    // where the drawing keeps such a value, and how big it is there
    struct Slot { const uint8_t *base; uint32_t other; uint8_t type, many; uint16_t at; };
    const Slot *const slot = field<const Slot *>(::at<void *>(0x1103c58), 0x310);
    const auto size = [&]() -> uint32_t {
        const uint32_t each = ::at<uint32_t>(0x10f2ba8 + slot->type * 4);
        if (slot->many == 0) return each;
        if (slot->many == 1) return 0x10;
        return slot->many > 0x7f ? (slot->many - 0x7f) * each + 4 : 0;
    };
    __builtin_memcpy(field<uint8_t *>((void *)slot->base, 0x14) + slot->at, from, size());
    const uint32_t sky = of(0x9fbf10, lighting());
    for (uint32_t which = 0; which < 3; which++) draw_layer(which, sky);
    nearer(::at<void *>(DEVICE), 0);
}

// 0x71f4c0
void __fastcall paths_drawn(uint8_t *self) {
    g_repeats_za++;
    PathTiles(self).draw();
}

// ---- a car's parts drawn as lines ----------------------------------------------------------------------------------------------------------
// The makers' own view of a car: the places of its joints, wheels, seats and lights, how it moves and what pulls at it, each with a size
// that can be set (none at all, below nothing).
struct CarLines {
    enum : uint32_t { SETTINGS = 0x12f4f94, ONE_ONLY = 0x12f4f98, THAT_ONE = 0x12f4f9c, NUMBER = 0x188 };
    enum : uint32_t { GREEN = 0xff00ff00, BLACK = 0xff000000, WHITE = 0xffffffff };
    enum : uint32_t { BODY = 0x418, OTHER_BODY = 0x41c, FRAME = 0x420, FRAME_BACK = 0x424, SEATS = 0x8c0, LIGHTS = 0x8b8 };
    enum Shown : uint32_t { RIDERS = 0x16, WEIGHT_AT = 0x17, GOING = 0x18, GOING_SPLIT = 0x19, PULLED = 0x1a, SEAT_PLACES = 0x1b, LIGHT_PLACES = 0x2a };
    struct Point { float x, y, z; };
    uint8_t *const self;
    void *const settings;

    template <class T> T &its(uint32_t at) const { return field<T>(self, at); }
    static void *now() { return ::at<void *>(SETTINGS); }
    static Exact size_of(void *set, uint32_t which) { return tell<Exact>(0x4e4a00, set, which); }
    bool is_shown(uint32_t which) const { return size_of(settings, which) >= 0; }
    static void *lines() { return singleton(0x481560); }
    static void line(const Point &from, const Point &to, uint32_t from_colour, uint32_t to_colour) { tell(0x481620, lines(), &from, &to, from_colour, to_colour); }
    static void axes(const void *matrix, float size) { tell(0x481d40, lines(), matrix, size); }
    struct Colour {
        uint32_t made;
        const uint32_t *const it;
        Colour(float red, float green, float blue) : it(tell<const uint32_t *>(0x402c40, &made, red, green, blue, 1.0f)) {}
    };
    static Point between(const Point &a, const Point &b) { return {kept((Exact)a.x + b.x), kept((Exact)a.y + b.y), kept((Exact)a.z + b.z)}; }
    static void bone(void *model, Matrix34 &placed, int32_t which) { ask(model, 8, &placed, which); }
    static void whole_part(uint8_t *part, uint32_t which) {
        void *const set = now();
        if (!set || !part) return;
        const Exact size = size_of(set, which);
        if (size > 0) axes(part + 0x60, kept(size));
    }
    static void bone_shown(uint8_t *body, int32_t which_bone, uint32_t which) {
        void *const set = now();
        if (!set || which_bone < 0 || !body) return;
        const Exact size = size_of(set, which);
        if (!(size > 0)) return;
        const float kept_size = kept(size);
        Matrix34 placed;
        bone(body + 8, placed, which_bone);
        axes(&placed, kept_size);
    }
    void parts() const;
    void motion() const;
    void seats() const;
    void draw() const;
};

void CarLines::parts() const {
    const auto on_bone = [&](uint32_t which, uint32_t bone_at, uint32_t model_at) { tell(0x50bbe0, self, which, its<uint32_t>(bone_at), its<uint32_t>(model_at)); };
    const auto whole_one = [&](uint32_t which, uint32_t part_at) { whole_part(its<uint8_t *>(part_at), which); };
    whole_one(0, BODY);
    on_bone(1, 0x710, FRAME);
    on_bone(2, 0x714, FRAME);
    on_bone(3, 0x718, 0x720);
    on_bone(4, 0x71c, 0x724);
    on_bone(5, 0x72c, FRAME_BACK);
    on_bone(6, 0x730, its<uint8_t>(0x734) ? FRAME : FRAME_BACK);
    on_bone(7, 0x738, its<uint8_t>(0x73c) ? FRAME : FRAME_BACK);
    static constexpr uint32_t WHEELS[4] = {0x430, 0x4c0, 0x550, 0x5e0};
    for (uint32_t i = 0; i < 4; i++) on_bone(8 + i, WHEELS[i], WHEELS[i] + 4);
    for (uint32_t i = 0; i < 4; i++) whole_one(0xc + i, WHEELS[i] + 8);
    on_bone(0x10, 0x670, FRAME);
    on_bone(0x11, 0x6c0, FRAME);
    whole_one(0x12, 0x674);
    whole_one(0x13, 0x6c4);
    on_bone(0x14, 0x740, FRAME);
    on_bone(0x15, 0x740, FRAME);
    for (int32_t i = 0; i < its<int32_t>(0x314); i++) {
        uint8_t *const rider = kept_part<0x12f515c>(its<uint8_t *>(0x310) + i * 0x1c + 4);
        if (rider) whole_part(field<uint8_t *>(rider, 0xf4), RIDERS);
    }
}

// How it goes, split along its own three ways, and what pulls at it.
void CarLines::motion() const {
    struct Turned { float rows[3][4]; };
    const Point *const place = its<uint8_t>(0x250) ? &its<Point>(0x1b0) : nullptr;
    const Point *const going = its<uint8_t>(0x2c0) ? &its<Point>(0x290) : nullptr;
    const auto arrow = [&](const Point &to, const Colour &a, const Colour &b, float gauge) { tell(0x481b90, lines(), place, &to, b.it, a.it, gauge); };
    if (place && going) {
        const Turned &turned = its<Turned>(0x1c0);
        if (is_shown(GOING)) {
            const Point to = between(*going, *place);
            const Colour a(0, 1, 0), b(1, 1, 1);
            arrow(to, a, b, 9.81f);
        }
        if (is_shown(GOING_SPLIT)) {
            const Point from = *place, by = *going;
            const auto along = [&](int row, Exact much) { return Point{kept(much * turned.rows[row][0]), kept(much * turned.rows[row][1]), kept(much * turned.rows[row][2])}; };
            const auto part = [&](int row) { return Point{turned.rows[row][0], turned.rows[row][1], turned.rows[row][2]}; };
            const Point way = part(0), up = part(1), side = part(2);
            const Point ahead = along(0, summed<12>((Exact)by.x * way.x, (Exact)by.y * way.y, (Exact)by.z * way.z));
            const Point sideways = along(2, summed<210>((Exact)by.x * side.x, (Exact)by.y * side.y, (Exact)by.z * side.z));
            const Point upwards = along(1, summed<210>((Exact)by.x * up.x, (Exact)by.y * up.y, (Exact)by.z * up.z));
            const auto shown = [&](const Point &much, float red, float green, float blue) {
                const uint32_t to_colour = *Colour(red, green, blue).it, from_colour = *Colour(red, green, blue).it;
                line(from, between(much, from), from_colour, to_colour);
            };
            shown(ahead, 1, 0, 0);
            shown(sideways, 0, 1, 0);
            shown(upwards, 0, 0, 1);
        }
        if (is_shown(PULLED) && its<uint8_t>(0x280)) {
            const Point to = between(*place, its<Point>(0x260));
            const Colour a(1, 1, 1), b(1, 0, 0);
            arrow(to, a, b, 1);
        }
    }
    if (is_shown(WEIGHT_AT) && its<uint8_t>(0x31c)) {
        const Point &at = its<Point>(0x320), &off = its<Point>(0x370);
        const float size = kept(size_of(settings, WEIGHT_AT));
        const Point to = between(off, at);
        tell(0x481ef0, lines(), &to, self + 0x330, size);
        const Point again = between(at, off);
        line(at, again, WHITE, WHITE);
    }
}

// Each seat: green when someone in it is free to go, blue with a rider, red and black otherwise.
void CarLines::seats() const {
    if (!is_shown(SEAT_PLACES)) return;
    const auto ride = [&] { return of<void *>(0x560f80, of<void *>(0x510d30, self)); };
    const int32_t before = tell<int32_t>(0x5aa650, ride(), self);   // (how many seats the cars before it have)
    if (before < 0) return;
    struct Seat { int32_t rider; uint32_t more[2]; int32_t bone, open; };
    static_assert(sizeof(Seat) == 0x14);
    for (int32_t i = 0; i < its<int32_t>(SEATS); i++) {
        const auto seat = [&]() -> const Seat & { return its<const Seat *>(SEATS + 4)[i]; };
        if (seat().bone == -1) continue;
        Matrix34 placed;
        bone(its<void *>(FRAME_BACK), placed, seat().bone);
        uint32_t colour = GREEN;
        if (!tell(0x5aa7a0, ride(), before + i)) colour = BLACK;
        else if (seat().rider != -1) colour = *Colour(0, 0, 1).it;
        else if (seat().open <= 0) colour = *Colour(1, 0, 0).it;
        const Point from = {placed.rows[3][0], placed.rows[3][1], placed.rows[3][2]};
        line(from, between(from, {placed.rows[1][0], placed.rows[1][1], placed.rows[1][2]}), colour, colour);
    }
}

void CarLines::draw() const {
    parts();
    motion();
    seats();
    // the bones of its lists, each of them on one body or the other
    struct Listed { int32_t bone; uint32_t more[2]; uint8_t on_other; uint32_t rest[4]; };
    static_assert(sizeof(Listed) == 0x20);
    static constexpr struct { uint16_t list, which; } LISTS[] = {{0x90c, 0x1d}, {0x914, 0x1e}, {0x91c, 0x1f}, {0x928, 0x20}, {0x930, 0x21}, {0x938, 0x22}, {0x944, 0x23}, {0x94c, 0x24}, {0x954, 0x25}, {0x964, 0x26}};
    for (const auto &list : LISTS)
        for (int32_t i = 0; i < its<int32_t>(list.list + 4); i++) {
            const Listed &one = its<const Listed *>(list.list)[i];
            bone_shown(its<uint8_t *>(one.on_other ? OTHER_BODY : BODY), one.bone, list.which);
        }
    for (uint32_t i = 0; i < 2; i++) tell(0x515890, self, its<uint32_t>(0x3b4 + i * 4), its<uint32_t>(0x884 + i * 4));
    for (uint32_t i = 0; i < 4; i++) {
        const int32_t light = field<int32_t>(its<uint8_t *>(LIGHTS), i * 0xc);
        if (light >= 0) bone_shown(its<uint8_t *>(BODY), light, LIGHT_PLACES);
    }
}

// 0x515bc0: the view, when it is on (for one car, or for all).
void __thiscall car_lines(uint8_t *self, uint32_t) {
    g_repeats_za++;
    const CarLines lines{self, CarLines::now()};
    if (!lines.settings) return;
    if (at<uint32_t>(CarLines::ONE_ONLY) && lines.its<uint32_t>(CarLines::NUMBER) != at<uint32_t>(CarLines::THAT_ONE)) return;
    lines.draw();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x568b80[] = {0x83, 0xec, 0x1c, 0x55, 0x8b, 0x6c, 0x24, 0x2c, 0x85, 0xed, 0x56, 0x8b, 0xf1, 0x0f};
REWRITE("RepeatsZA::TrainPulled", 0x568b80, first_0x568b80, (&train_pulled), &g_repeats_za);
static const uint8_t first_0x71f4c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0xa1, 0xb8};
REWRITE("RepeatsZA::PathsDrawn", 0x71f4c0, first_0x71f4c0, (&paths_drawn), &g_repeats_za);
static const uint8_t first_0x515bc0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZA::CarLines", 0x515bc0, first_0x515bc0, (&car_lines), &g_repeats_za);
