// Someone who swims about a pool and turns away from its edges, what stands where something is to be built, a picture made as large as its window,
// someone upright again after a fall, what the wet ones say, an animal on its way to something (tested by tools/equiv/tests/repeats_zzzzzzzz.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "interfaces.h"
#include "made_and_ended.h"
#include "park_sounds.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzz;

enum Someone : uint32_t { POSE = 0x50, PLACE = 0x80, KIND = 0x120, KIND_TOO };
Exact angle_of(Exact cosine) {   // (by the game's library)
    uint32_t a, c, d;
    __asm__ volatile("movl $0xddebc0, %%eax\n\tcall *%%eax" : "+t"(cosine), "=a"(a), "=c"(c), "=d"(d) : : "memory", "cc", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return cosine;
}

// ---- 0x7c5cb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Level { float x, z; };   // (a way on the water)
class Swimmer {
    uint8_t *self;
    const float seconds;
    enum At : uint32_t { LEAVES = 0x98, DOES_NEXT = 0x190, THEN = 0x194, WAVES = 0x3a0, HIGH = 0x3a4, SAME_WAY = 0x3a8, WAY = 0x3ac, WANTED = 0x3b4, SPLASHED = 0x3bc, IS_STUCK = 0x3c0, POOL = 0x3f8 };
    const float FAR_ROUND = 12.566371f, EIGHTH = 0.785398185f, QUARTER = 1.57079637f;

    float &its(At which) const { return in<float>(self, which); }
    Level &way() const { return in<Level>(self, WAY); }
    Level &wanted() const { return in<Level>(self, WANTED); }
    Level turned(float angle) const {
        Matrix pose;
        const Matrix &to = *tell<const Matrix *>(0x7c58a0, self, &pose, angle);
        return {to[8], to[10]};
    }
    bool is_clear(const Place &place) const { return tell<Exact>(0x7c53e0, self, &place) == 0; }

  public:
    Swimmer(uint8_t *self, float seconds) : self(self), seconds(seconds) {}
    bool stays_in() const {   // (or gets out, when it may)
        if (ask<uint8_t>(self, LEAVES)) return false;
        in(self, DOES_NEXT) = 3, in(self, THEN) = 2;
        return true;
    }
    float floats() const {   // how high it is, up and down with the waves
        const Exact now = (Exact)seconds + its(WAVES);
        its(WAVES) = kept(now);
        if (!(now < 180.0f)) its(WAVES) = 0;
        const Exact wave = (Exact)its(WAVES) * 10.0f;
        const float high = kept((cosine(wave * 0.5f) + sine(wave * 0.699999988f)) * 0.0500000007f + its(HIGH));
        return kept(high - ((Exact(__fastcall *)(uint32_t, uint32_t, uint32_t))0x7b05e0)(self[KIND], self[KIND_TOO], 1));
    }
    void thinks_again() const {   // (now and then it wants to go another way)
        its(SAME_WAY) = kept((Exact)seconds + its(SAME_WAY));
        if ((Exact)seconds * 0.1f < luck()) return;
        wanted() = turned(kept(luck() * QUARTER - EIGHTH));
        its(SAME_WAY) = 0;
    }
    void turns(float &angle, float &across) const {   // as far as it can in that time
        Level &is = way(), &to = wanted();
        const Exact dot = (Exact)to.z * is.z + (Exact)is.x * to.x;
        const float along = kept(dot);
        if (dot > 0.999000013f && along < *(const double *)0xf71d20) {
            to = is;
            return;
        }
        across = kept((Exact)to.z * is.x - (Exact)is.z * to.x);
        const float wanted_long = kept(root((Exact)to.x * to.x + (Exact)to.z * to.z));
        const Exact off = angle_of(along / (wanted_long * root((Exact)is.x * is.x + (Exact)is.z * is.z)));
        const float most = kept((Exact)seconds * 1.0995574f);
        if ((off < 0 && off > most) || (off > 0 && off < most)) {
            is = to;
            angle = kept(off);
            return;
        }
        angle = across > 0 ? -most : most;
        is = turned(angle);
    }
    bool turns_away(const Place &place, float angle, float across) const {   // till nothing is ahead, twice round at most
        if (is_clear(place)) return true;
        const float most = kept((Exact)seconds * EIGHTH), step = across < 0 ? -most : most;
        bool is_free;
        do {
            way() = turned(step);
            angle = kept((Exact)angle + step);
            is_free = is_clear(place);
        } while (!is_free && angle < FAR_ROUND && angle > -FAR_ROUND);
        if (!(angle < FAR_ROUND) || angle <= -FAR_ROUND) return false;
        way() = turned(QUARTER);
        wanted() = way();
        its(SAME_WAY) = 0;
        return true;
    }
    void stuck() const { self[IS_STUCK] = 1; }
    void goes(const Place &from, float high) const {
        const Exact step = (Exact)seconds * 1.5f, x = step * way().x;
        const float z = kept(step * way().z);
        const Place to = {kept(x + from.x), high, kept((Exact)z + from.z)};
        Matrix pose;
        tell(0x7c58a0, self, &pose, 0.0f);
        for (uint32_t r = 0; r < 3; r++) in(&pose, r * 0x10 + 0xc) = 0;
        *(Bits *)&pose.all[12] = *(const Bits *)&to;
        in(&pose, 0x3c) = ONE;
        in<Matrix>(self, POSE) = pose;
        const Exact since = (Exact)seconds + its(SPLASHED);
        its(SPLASHED) = kept(since);
        if (!(since < 0.800000012f)) its(SPLASHED) = 0;
        const Bits there = in<Bits>(self, PLACE);
        tell(0x963fa0, at<void *>(0x133b4cc), in(self, POOL), &there, 1u);
    }
};
void __thiscall swims_about(uint8_t *self, float seconds, const Place *place) {
    g_repeats_zzzzzzzz++;
    const Swimmer swimmer(self, seconds);
    if (!of<uint8_t>(0x7c3480, (void *)place) && !((Exact)seconds * 0.00416666688f < luck()) && !swimmer.stays_in()) return;
    const Place from = *place;
    const float high = swimmer.floats();
    swimmer.thinks_again();
    float angle = 0, across = 0;
    swimmer.turns(angle, across);
    if (!swimmer.turns_away(from, angle, across)) return swimmer.stuck();
    swimmer.goes(from, high);
}

// ---- 0x491fa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool is_low_path(uint8_t *place, float most) {   // (that one can build over)
    enum : uint32_t { ITS_WORLD = 0xc, POSE_OF = 0x40 };
    enum : uint8_t { MANY_KINDS = 3, LOW_KIND = 0x15 };
    uint8_t *const world = of<uint8_t *>(0x491390, in<void *>(place, ITS_WORLD));
    const auto path = [world] { return of<void *>(0x5c0040, world); };
    if (!world || !path() || !of<void *>(0x5d4950, path())) return false;
    void *const kind = of<void *>(0x5d4950, path());
    const auto looks = [kind] { return of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, kind)); };
    if (looks()[1] < MANY_KINDS || looks()[0] != LOW_KIND) return false;
    float high = 0;   // (the higher of its two ends)
    for (uint32_t i = 0; i < 2; i++) {
        Matrix pose = UNMOVED;
        tell(0x847530, world + POSE_OF, i != 0, &pose);
        if (!i || high < pose[5]) high = pose[5];
    }
    return !((Exact)most + 1.20000005f < high);
}
bool __thiscall is_taken_there(uint8_t *self, float x, float z) {   // by something that is in the way of what is to be built
    g_repeats_zzzzzzzz++;
    enum : uint32_t { THINGS = 0x28, COLUMN = 0x22c, ROW = 0x230, THINGS_MANY = 0x23c, HIGH = 0x240, BUILT = 0x130b5c8 };
    enum Built : uint32_t { MODEL = 0x84, SHAPE = 0x9c, STANDS_ON = 0xbc, IS_AT = 0x120, SQUARES = 0x48 };
    Place least = {}, most = {};
    const auto is_in_way = [&](uint8_t *built) {
        tell(0x865410, in<void *>(built, MODEL), &least, &most);
        uint8_t *const shape = built + SHAPE;
        if (!in(in<void *>(shape, 0), SQUARES)) {
            const Place &is = in<Place>(built, IS_AT);
            const float off_x = kept((Exact)is.x - x);
            const Exact off_z = (Exact)is.z - z;
            const float off = kept(root(squared<210>(off_x, is.y, off_z)));
            return of<Exact>(0x838800, in<void *>(shape, 0)) > off;
        }
        if (!(x < most.x && x > least.x && z < most.z && z > least.z)) return false;
        float in_x, in_z;
        return tell<uint8_t>(0x827530, shape, in(self, COLUMN), in(self, ROW), &in_x, &in_z) && !is_low_path(in<uint8_t *>(built, STANDS_ON), in<float>(self, HIGH));
    };
    for (int32_t i = 0; i < in<int32_t>(self, THINGS_MANY); i++) {
        void *const thing = in<void *>(self, THINGS + i * 4);
        uint8_t *const built = thing ? part_in(thing, BUILT) : nullptr;
        if (built && is_in_way(built)) return true;
    }
    return false;
}

// ---- 0xbd4940 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall picture_sized(uint8_t *self, float right, float bottom, const Rect *part) {   // its four corners made again, when it is another size now
    g_repeats_zzzzzzzz++;
    enum At : uint32_t { RIGHT = 0x50, BOTTOM = 0x54, CORNERS = 0xb0, SHAPE = 0xb4, EACH = 0xb8, HAS_COLOURS = 0x1a8, HAS_MORE_COLOURS, COLOURS = 0x1ac, SHAPE_IS = 0x44 };
    enum : uint32_t { MADE = 0xbec340, ONCE = 3, MANY = 4, OPENED = 8, CLOSED = 0xc, SHAPE_MADE = 0xbe8fe0, IN_ORDER_ALL = 0x40000000, PLAIN = 0x1005, COLOURED = 0x1205, COLOURED_TWICE = 0x1605 };
    if (in<float>(self, RIGHT) == right && in<float>(self, BOTTOM) == bottom) return;
    of(0xbd48f0, self);
    const Rect all = {0, 0, 1, 1}, shown = part ? *part : all;
    const float left = in<float>(self, RIGHT), top = in<float>(self, BOTTOM);   // (none, once it is emptied)
    const Place corners[MANY] = {{left, top, 1}, {right, top, 1}, {left, bottom, 1}, {right, bottom, 1}};
    if (in(self, CORNERS) && in(self, SHAPE)) {
        void *const made = in<void *>(self, CORNERS);
        const uint32_t each = in(self, EACH);
        uint8_t *const to = ask<uint8_t *>(made, OPENED, 0u, (uint32_t)MANY, 0u);
        for (uint32_t i = 0; i < MANY; i++) in<Place>(to, i * each) = corners[i];
        ask(in<void *>(self, CORNERS), CLOSED);
    } else {
        const uint32_t colours = !self[HAS_COLOURS] ? 0 : self[HAS_MORE_COLOURS] ? 2 : 1, on_picture = 0x18 + colours * 4, each = on_picture + 8;
        void *const made = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))MADE)(MANY, colours == 0 ? PLAIN : colours == 1 ? COLOURED : COLOURED_TWICE, ONCE);
        if (uint8_t *const to = ask<uint8_t *>(made, OPENED, 0u, (uint32_t)MANY, 0u)) {
            static const uint32_t COLOUR_OF[MANY] = {0, 1, 3, 2};   // (round the edge, two for each)
            for (uint32_t i = 0; i < MANY; i++) {
                uint8_t *const corner = to + i * each;
                in<Place>(corner, 0) = corners[i];
                in<Place>(corner, 0xc) = {0, 0, -1};
                in<float>(corner, on_picture) = i & 1 ? shown.right : shown.left;
                in<float>(corner, on_picture + 4) = i & 2 ? shown.bottom : shown.top;
                for (uint32_t c = 0; c < colours; c++) in(corner, 0x18 + c * 4) = in(self, COLOURS + COLOUR_OF[i] * 8 + c * 4);
            }
            ask(made, CLOSED);
        }
        in(self, EACH) = each, in<void *>(self, CORNERS) = made;
        in(self, SHAPE) = ((uint32_t(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))SHAPE_MADE)(MANY, made, 0, IN_ORDER_ALL, 0, 0, 0, 0, 0, 0);
        in<float>(self, RIGHT) = right, in<float>(self, BOTTOM) = bottom;
    }
    ask(self, SHAPE_IS, in(self, SHAPE));
}

// ---- 0x7d65f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t square_of_park(void *park, int32_t x, int32_t z) {   // what is on it, none outside
    enum : uint32_t { PARK_WIDE = 0x64, PARK_DEEP = 0x68, SQUARES = 0x6c, SIZE = 0x18 };
    if (x < 0 || z < 0 || x >= in<int32_t>(park, PARK_WIDE) || z >= in<int32_t>(park, PARK_DEEP)) return ~0u;
    return in(in<uint8_t *>(park, SQUARES), (in<int32_t>(park, PARK_WIDE) * z + x) * SIZE);
}
struct Square {
    uint8_t x, z;
    Square(void *grid, const Place &place) { tell(0x8bcc90, grid, place.x, place.z, &x, &z); }
    bool is_own() const {   // (asked about once)
        enum : uint32_t { IT = 0x12f468c, ACROSS_MAP = 8, FLAGS = 0x10 };
        enum : uint16_t { IS_KNOWN = 1, IS_OWN = 2 };
        uint8_t *const map = at(IT) ? at<uint8_t *>(IT) : called<uint8_t *>(0x494470);
        uint16_t &flags = in<uint16_t *>(map, FLAGS)[in(map, ACROSS_MAP) * z + x];
        if (!(flags & IS_KNOWN)) flags |= tell<uint8_t>(0x492350, map, (uint32_t)x, (uint32_t)z) ? IS_KNOWN | IS_OWN : IS_KNOWN;
        return (flags & IS_OWN) != 0;
    }
};
void __thiscall stands_up_again(uint8_t *self, float seconds) {   // upright, and when it is time it goes on, off a ride's ground or to who cleans the paths
    g_repeats_zzzzzzzz++;
    enum At : uint32_t { MOVE = 0xb8, MOVED_FOR = 0xbc, WAITS_FOR = 0x1a4, NEXT_MOVE = 0x318, MOVE_ENDS = 0x13c };
    enum : uint32_t { LASTS = 0xfc35d8, UP = 0x10f2ea0, DOES_NEXT = 0x7cd220, WALKS = 0, IS_LOST = 0x103, CALLERS = 0x436350 };
    if (of<uint8_t>(0x7d3ea0, self)) return;
    if (in(self, MOVE) != in(self, NEXT_MOVE)) {
        ask(self, MOVE_ENDS);
        in(self, MOVED_FOR) = 0;
    } else {
        const float lasts = at<const float[]>(LASTS)[in(self, MOVE)];
        if (lasts <= in<float>(self, MOVED_FOR)) {
            in<float>(self, MOVED_FOR) = kept((Exact)in<float>(self, MOVED_FOR) - lasts);
            ask(self, MOVE_ENDS);
        }
    }
    in(self, MOVE) = in(self, NEXT_MOVE);
    of(0x7c2f90, self);
    Turn turn;
    const Bits ahead = in<Bits>(self, POSE + 0x20), is = in<Bits>(self, PLACE);
    tell(0xbed6e0, &turn, (uint32_t)UP, &ahead);
    in<Matrix>(self, POSE) = placed_at(turn, &is);
    const Exact left = (Exact)in<float>(self, WAITS_FOR) - seconds;
    in<float>(self, WAITS_FOR) = kept(left);
    if (left > 0) return;
    in(self, WAITS_FOR) = 0;
    tell(DOES_NEXT, self, (uint32_t)WALKS, 0u);
    const Square square(grid_known(), in<Place>(self, PLACE));
    if (!square.is_own()) {
        const Bits place = in<Bits>(self, PLACE);
        if (tell<void *>(0xa9f170, at<void *>(0x13cdfe4), &place)) tell(DOES_NEXT, self, (uint32_t)IS_LOST, 0u);
        return;
    }
    if ((int32_t)square_of_park(called<void *>(0x491140), square.x, square.z) < 0) return;
    if (!called<void *>(CALLERS)) return;
    if (void *const keepers = of<void *>(0x7a66b0, called<void *>(CALLERS))) tell(0x7a9400, keepers, self);
}

// ---- 0x7cc440 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall heard_when_wet(uint8_t *self, float loudness) {   // one of two or three sounds for each kind of person, some times, and not soon after another
    g_repeats_zzzzzzzz++;
    enum : uint32_t { NOW = 0x48, HEARD_AT = 0x3e4, SIZE = 0x64, MADE = 0x47d160, HOW = 3 };
    enum Kind : uint8_t { CHILD, GROWN, OLD };
    if (luck() > 0.300000012f) return;
    const float now = in<float>(times(), NOW);
    if ((Exact)now - 5.0f < in<float>(self, HEARD_AT)) return;
    in<float>(self, HEARD_AT) = now;
    static const uint32_t SOUNDS[2][2][3] = {{{0x1305098, 0x1301a3c, 0x1301454}, {0x1304e14, 0x12f8f18, 0x12fc1f8}}, {{0x12ffe58, 0x1304650}, {0x1300884, 0x12fc754, 0x1300d70}}};
    if (self[KIND] > OLD) return;
    const bool is_grown = self[KIND] != CHILD, is_second = self[KIND_TOO] == 1;
    const uint32_t which = at(SOUNDS[is_grown][is_second][any() % (is_grown && !is_second ? 2 : 3)]);
    if (!which) return;
    Place place = in<Place>(self, PLACE);
    Sound *const sound = sound_made(SIZE, MADE, which, &place, HOW);
    sound_named(sound, "MadeWet");
    sound->is_kept = sound->is_begun = 1;
    if (!sound->kind) sound->is_single = 1;
    else if (!sound->is_marked) {
        tell(0xce4770, sound->settings, sound->settings + 0x50);
        sound->is_marked = 1;
        sound->from_start = 0;
    }
    heard_from(sound, 5, 75);
    sound->reach = 85;
    sound->loudness = loudness;
    in<float>(sound->settings, 0x58) = loudness_of(sound->kind, loudness);
}

// ---- 0xb15c80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall goes_for_it(uint8_t *self, void *animal) {   // what there is for it in its area: just before that, and a way to there
    g_repeats_zzzzzzzz++;
    enum At : uint32_t { GOAL = 0x80, HOW_FAR = 0x90, HAS_WAY = 0x94, IS_OVER = 0x95, WHAT = 0x98 };
    enum : uint32_t { FINDER = 0x13d0038, KEEPERS = 0x13ceee8, AHEAD = 0x20, STANDS = 0x30, ITS_PLACE = 0x40, FINDS = 0, TO = 0x14, FROM = 0x18, AS_LARGE_AS = 0x1c, LONGEST = 0x14, KEPT = 0xf98100, KEEPS = 0xb153b0 };
    uint8_t *const grid = grid_there();
    void *const park = called<void *>(0x491140), *const finder = at(FINDER) ? at<void *>(FINDER) : called<void *>(0xb79110);
    const auto pose = [animal] { return of<uint8_t *>(0xb448b0, animal); };
    const Square square(grid, in<Place>(pose(), STANDS));
    const uint32_t area = square_of_park(park, square.x, square.z);
    const Place from = in<Place>(pose(), STANDS);
    uint8_t *const what = tell<uint8_t *>(0xb6f6d0, at<void *>(KEEPERS), &from, area);
    kept_anew(self + WHAT, KEPT, what, KEEPS);
    if (!what) {
        self[IS_OVER] = 1;
        return;
    }
    const Place there = in<Place>(what, ITS_PLACE), &ahead = in<Place>(pose(), AHEAD);
    const float BEFORE = 1.5f, before_x = kept((Exact)ahead.x * BEFORE), before_y = kept((Exact)ahead.y * BEFORE);
    in<Place>(self, GOAL) = {kept((Exact)there.x - before_x), kept((Exact)there.y - before_y), kept(there.z - (Exact)ahead.z * BEFORE)};
    ask(finder, TO, self + GOAL);
    uint32_t room[16];
    ask(finder, FROM, tell<const void *>(0xb354d0, animal, room));
    ask(finder, AS_LARGE_AS, 0u);
    const bool is_found = ask<uint8_t>(finder, FINDS, (uint32_t)square.x, (uint32_t)square.z, (uint32_t)LONGEST, in(self, HOW_FAR), 1u) != 0;
    if (is_found) self[HAS_WAY] = 1;
    self[IS_OVER] = !is_found;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7c5cb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZ::SwimsAbout", 0x7c5cb0, first_0x7c5cb0, (&swims_about), &g_repeats_zzzzzzzz);
static const uint8_t first_0x491fa0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZ::IsTakenThere", 0x491fa0, first_0x491fa0, (&is_taken_there), &g_repeats_zzzzzzzz);
static const uint8_t first_0xbd4940[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0xd9};
REWRITE("RepeatsZZZZZZZZ::PictureSized", 0xbd4940, first_0xbd4940, (&picture_sized), &g_repeats_zzzzzzzz);
static const uint8_t first_0x7d65f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZ::StandsUpAgain", 0x7d65f0, first_0x7d65f0, (&stands_up_again), &g_repeats_zzzzzzzz);
static const uint8_t first_0x7cc440[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xee, 0x80, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZ::HeardWhenWet", 0x7cc440, first_0x7cc440, (&heard_when_wet), &g_repeats_zzzzzzzz);
static const uint8_t first_0xb15c80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x76, 0x10, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZ::GoesForIt", 0xb15c80, first_0xb15c80, (&goes_for_it), &g_repeats_zzzzzzzz);
