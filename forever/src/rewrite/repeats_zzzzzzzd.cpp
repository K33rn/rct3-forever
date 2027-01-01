// Somebody to talk to found and joined, a thing set down and heard, how a guest likes where they stand, a train's car moved on, a light and what it
// lit ended, the page beside a film, the next free place on a ride, things drawn from one side (tested by tools/equiv/tests/repeats_zzzzzzzd.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "language_text.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzd;

struct Here {   // where somebody stands (as numbers, but for the first)
    uint32_t x;
    float y, z;
    explicit Here(void *guest) {
        enum : uint32_t { PLACE = 0x80 };
        x = in(guest, PLACE), y = kept((Exact)in<float>(guest, PLACE + 4)), z = kept((Exact)in<float>(guest, PLACE + 8));
    }
};
void refers_to_none(uint8_t *reference) {
    forget(reference);
    refer(reference, called<uint8_t *>(0x805750));
}
struct Linked { Linked *next, *before; void *its; };
void taken_out(Linked *link) {
    if (!link || !link->before || !link->next || link->next->before != link || link->before->next != link) return __debugbreak();
    link->next->before = link->before;
    link->before->next = link->next;
    link->next = link->before = nullptr;
}

// ---- 0x780b90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
union Spot { const void *square; Cell cell; };
bool spot_of(const Here &here, Spot &spot) {   // the square of a path that it is on, or else the tile of the land; which of the two
    spot.square = tell<const void *>(0x71b370, map_kept(), &here, 0u);
    if (spot.square) return true;
    tell(0x8bcc90, grid_there(), here.x, here.z, &spot.cell.x, &spot.cell.z);
    return false;
}
void *ways_kept() {
    enum : uint32_t { WAYS = 0x1309e20 };
    if (!at(WAYS)) {
        void *const room = memory(0x10);
        void *const made = room ? of<void *>(0x7e6ea0, room) : nullptr;
        at<void *>(WAYS) = made;
    }
    return at<void *>(WAYS);
}
void __thiscall group_looks_for(uint8_t *self, uint8_t *guest) {   // whom they all go to: the one they follow, one that each of them may reach, or whoever is the nearest
    g_repeats_zzzzzzzd++;
    enum : uint32_t { CLOCK = 0x1306588, GUEST_KIND = 0x130654c, GUIDE_KIND = 0x13063bc, SHOW_KIND = 0x12f4c64, MOVES_LAST = 0xfc35d8, ANYWHERE = 0x130692c };
    enum : uint32_t { MANY = 0x48, LEADER = 0x50, MEMBERS = 0x60, EACH = 0x14, KIND = 0x7c, STANDS_AT = 0x88, PHASE = 0xe4, SINCE = 0xe8, GOAL = 0xf0, FOUND = 0x100, ONE = 0x114, OTHER = 0x128, PLACES = 0x13c, MANY_PLACES = 0x140, SAYS = 0x148, GUIDE = 0x1c4 };
    enum Guest : uint32_t { AT = 0x20, MOVE = 0xb8, MOVED_FOR = 0xbc, DOES = 0x190, STEP = 0x194, SHOW = 0x55c };
    enum : uint32_t { MEETS = 0x10, FOLLOWS = 4, IN_GROUP = 0x10 };
    const Timed timed(CLOCK);
    const auto member = [self](int32_t i) { return part_of(in<uint8_t *>(self, MEMBERS) + i * EACH + 4, GUEST_KIND); };
    const auto many = [self] { return in<int32_t>(self, MANY); };
    const auto waits = [](void *one) { return in(one, DOES) == MEETS && in(one, STEP) == 2; };
    if (!guest) {
        int32_t i = 0;
        for (; i < many(); i++)
            if (waits(guest = member(i))) break;
        if (i == many()) return;
    }
    const float lasts = at<const float[]>(MOVES_LAST)[in(guest, MOVE)];
    float &moved_for = in<float>(guest, MOVED_FOR);
    if (moved_for >= lasts) moved_for = kept((Exact)moved_for - (Exact)kept(below(kept((Exact)moved_for / lasts + 1e-4f))) * lasts);
    const uint32_t *const stands_at = in<const uint32_t *>(self, STANDS_AT);
    if (in(guest, AT) == stands_at[0] && in(guest, AT + 4) == stands_at[1] && waits(guest))
        for (int32_t i = 0; i < many(); i++) tell(0x7cd220, member(i), 0u, 0u);
    if (!in(self, PHASE)) {
        deleted(in<void *>(in<void *>(self, SAYS), 0xc));
        Reference &guide = reference(self, GUIDE);
        if (!guide.its<GUIDE_KIND>()) {
            const auto leader = [&] { return many() ? part_of(self + LEADER, GUEST_KIND) : nullptr; };
            uint8_t *const first = leader();
            if (in(first, DOES) == FOLLOWS || (in(self, KIND) == IN_GROUP && waits(first)))
                if (reference(leader(), SHOW).its<SHOW_KIND>()) of(0x77d970, self);
        }
        void *found = guide.its<GUIDE_KIND>();
        refers_to_none(self + GUIDE);
        void *const ways = ways_kept();
        for (int32_t i = 0; !found && i < many(); i++) {
            void *const who = tell<void *>(0x7731f0, self, member(i));
            if (!who) continue;
            struct { uint32_t table; uint8_t is_any; } chooses = {0xf6d37c, 0};
            found = tell<void *>(0x7e8100, ways, &who, 1u, (uint32_t)any() & 3, &chooses, 1.0f, 0.0f, 0x14u, 0u);
            if (!found) continue;
            Ends ends = {{}, found, 0, 0, 0xff, 0, 0x14, 0, {}};
            Spot from;
            ends.is_cell = spot_of(Here(guest), from) ? 0 : 2;
            ends.square = from.square;
            if (!tell<uint8_t>(0x7e8ca0, ways_kept(), &ends, (uint32_t)ANYWHERE, 0u, 1.0f, 0u)) found = nullptr;
        }
        if (!found) {
            const Here here(guest);
            Spot from;
            const uint32_t is_path = spot_of(here, from);
            struct { uint32_t table, unknown[3]; Here near_to; uint32_t unknown1c; void *found; uint8_t is_any; uint32_t none; } chooses = {0xf6d378, {}, here, 0, nullptr, 1, 0};
            static_assert(offsetof(decltype(chooses), near_to) == 0x10 && offsetof(decltype(chooses), found) == 0x20 && offsetof(decltype(chooses), none) == 0x28);
            tell(0x7e8100, ways_kept(), &from, is_path, (uint32_t)any() & 3, &chooses, 1.0f, 0.5f, 0x14u, 0u);
            found = chooses.found;
        }
        if (found) {
            in(self, PHASE) = 1, in(self, SINCE) = 0;
            refers_to(self + FOUND, found);
            uint32_t room[4];
            const Bits *const goal = tell<const Bits *>(0x726930, found, room);
            of(0x7745b0, self);
            in<Bits>(self, GOAL) = *goal;
            refers_to_none(self + ONE);
            refers_to_none(self + OTHER);
            if (in<int32_t>(self, MANY_PLACES) != many()) tell(0x417a20, self + PLACES, many());
            for (int32_t i = 0; i < many(); i++) tell(0x773040, self, i, in<uint8_t *>(self, PLACES) + i * 0x10);
        }
    }
    if (in(self, PHASE) == 1) tell(0x7cd220, guest, (uint32_t)MEETS, 3u);
}

// ---- 0x820ba0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall set_down(uint8_t *self, uint32_t way, int32_t other) {   // thrown one of four ways, turned to another; heard when it is near the camera, and told to those who stand there
    g_repeats_zzzzzzzd++;
    enum : uint32_t { THROWER = 0x133a380, SPEED = 0x130b4e0, LASTS = 0x130b4d4, LOUD = 0x130b4fc, FROM = 0x64, COLUMN = 0xf8, ROW = 0xf9, SHAPE = 0x84, BONES = 8, WHERE = 8, THING_PLACE = 0x120 };
    const double SLOPE = 0.8796459436416626;
    const float QUARTER = 1.57079637f;
    if (other == -1) other = (int32_t)way;
    if (!tell<uint8_t>(0x81faf0, self, way, other)) return 0;
    void *const thrower = at<void *>(THROWER);
    const float speed = at<float>(SPEED);
    Place goes = {kept(cosine(SLOPE) * speed), kept(sine(SLOPE) * speed), kept((Exact)speed * 0.0f)};
    static const float WAYS[] = {0, 1.57079637f, 3.14159274f, 4.71238899f};
    float angle = way < 4 ? WAYS[way] : 0;
    if (other != (int32_t)way) {
        Exact turns = (int32_t)(other - way);
        if (turns < 0) turns += 4.0f;
        angle = kept(turns * QUARTER + angle);
    }
    if (!(__builtin_fabsl(angle) < 1e-20f)) {
        const Place up = {0, 1, 0};
        tell(0xbfb0b0, &goes, &up, angle);
    }
    struct From { uint32_t bone; uint8_t *slots; uint32_t unknown; };
    const auto from = [self, way]() -> const From & { return in<const From *>(self, FROM)[way]; };
    uint8_t *const bones = in<uint8_t *>(of<void *>(0x833850, self), SHAPE) + BONES;
    Matrix pose;
    ask(bones, WHERE, &pose, from().bone);
    const Bits place = pose.bits();
    void **const slot = (void **)(from().slots + other * 0x28);
    *slot = tell<void *>(0x950c50, thrower, &place, &goes, 0.05f, 0.001f, at(LASTS), 0u);
    const Place its = in<Place>(of<void *>(0x833850, self), THING_PLACE);
    const Place &eye = in<Place>(camera_now(), CAMERA_PLACE);
    const Exact z = (Exact)eye.z - its.z, y = (Exact)eye.y - its.y, x = (Exact)eye.x - its.x;
    if (!(root(x * x + y * y + z * z) < 200.0f)) return 1;
    void *const sound = made_new(0xb0, 0x9c48e0, 0u, 0u, 0u);
    tell(0x9c52b0, sound, &place, &goes, 0u, at(LOUD), 0.2f, 0.3f, at(LASTS), 3u, 0u);
    if (!(luck() < 0.75f)) return 1;
    float how_high;
    void *const square = tell<void *>(0x71b370, map_kept(), &place, &how_high);
    uint32_t heard[0x114 / 4];
    tell(0x81e4e0, heard, square, sound);
    if (!at(PEOPLE))
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    tell(0x7bb530, at<void *>(PEOPLE), (uint32_t)self[ROW], (uint32_t)self[COLUMN], heard);
    return 1;
}

// ---- 0x75ef80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall likes_it_here(uint8_t *guest) {   // 1 where there is much of one kind of scenery, 2 where there is next to no litter about, else 0
    g_repeats_zzzzzzzd++;
    enum : uint32_t { REMARKS = 0xe0, SAID = 0x278, LIKES = 0x40c, TIRED = 0x410, PLACE = 0x80, KINDS = 0xc8, KINDS_OF_LITTER = 6, DIRTY = 0xf, UNTIDY = 3 };
    const auto litter_about = [guest](int32_t *kinds, float reach) {
        const Here here(guest);
        return ((int32_t(__fastcall *)(const void *, int32_t *, float))0x79c0a0)(&here, kinds, reach);
    };
    const auto said_lately = [guest](uint32_t what) { return tell<uint8_t>(0x49b610, guest + SAID, what, 0u); };
    const auto says = [guest](uint32_t what) {   // (about nothing)
        call_in_place(in(*(void **)guest, REMARKS), guest, 0x2c, [](uint8_t *area, void *its) {
            in_place::reference_null((uint32_t *)(area + 0x18));
            in_place::reference_null((uint32_t *)(area + 4));
            *(uint32_t *)area = *(const uint32_t *)its;
        }, &what);
    };
    int32_t kinds[KINDS_OF_LITTER], all = 0;
    if (litter_about(kinds, 25))
        for (const int32_t its : kinds) all += its;
    if (litter_about(kinds, 3)) {
        if (kinds[0] && !said_lately(DIRTY)) {
            says(DIRTY);
            tell(0x7c31e0, guest, 0x12u, 0u);
            const float MOST = 0.3f, by = kept((Exact)kinds[0] * 0.05f);
            in<float>(guest, TIRED) = kept((Exact)(by > MOST ? MOST : by) + in<float>(guest, TIRED));
        } else if (kinds[2] + kinds[1] && !said_lately(UNTIDY)) says(UNTIDY);
        in<float>(guest, LIKES) = kept((Exact)in<float>(guest, LIKES) - 0.2f);
    }
    Cell cell;
    {
        const uint32_t x = in(guest, PLACE), z = in(guest, PLACE + 8);
        tell(0x8bcc90, grid_there(), x, z, &cell.x, &cell.z);
    }
    void *const map = called<void *>(0x841750);
    const int32_t many = in<int32_t>(map, KINDS);
    const auto there = [&](int32_t kind) { return tell<Exact>(0x840740, map, (uint32_t)cell.x, (uint32_t)cell.z, kind); };
    const float first = kept(there(0));
    int32_t most = 0;
    for (int32_t kind = 1; kind < many; kind++) {
        there(kind);
        const float its = kept(there(kind));
        if (there(most) < its) most = kind;
    }
    Exact its = there(most);
    if (most > 0) its += first;
    if (all < 8 && its > 40.0f) return 1;
    return all >= 2 ? 0 : 2;
}

// ---- 0x5706d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_moved_on(uint8_t *self, const float *passed) {   // (how long it was, where it was, and its end) up to the next car, which is pushed or stops it
    g_repeats_zzzzzzzd++;
    enum : uint32_t { RIDE_KIND = 0x12f5544, RIDE_IS = 0x44, GOES_AS = 0x38c, ALONE = 0xc, STATE = 0x60, AT = 0x68, SPEED = 0x70, STATION = 0xbc, WAITS = 0xf4, FLAGS = 0xf8, IS_PUSHED = 8, IS_STILL = 0x1c0, IS_ARRIVED = 0x238, STATIONS = 0x110, STATE_IS = 0x34 };
    if (self[IS_STILL]) return;
    const uint32_t state = in(self, STATE);
    if ((state >= 0x21 && state <= 0x2c) || state == 0x32 || state == 0x45) return;
    const auto track = [self] { return of<uint8_t *>(0x564420, self); };
    const auto end_of = [](void *car) { return of<Exact>(0x5657b0, car); };
    const auto next_car = [&](bool is_ahead) { return tell<uint8_t *>(0x5daa80, track(), self, (uint32_t)is_ahead); };
    const auto is_alone = [self] { return in(reference(self, RIDE_IS).its<RIDE_KIND>(), GOES_AS) == ALONE; };
    if (const int32_t waits = in<int32_t>(self, WAITS)) {   // for the other one to be far enough away
        if (waits < 0 || waits > 2) return;
        const bool is_ahead = waits == 1;
        uint8_t *const other = next_car(is_ahead);
        if (!other) {
            if (is_alone()) return (void)tell(0x56b040, self, passed[0]);
        } else {
            const float from = in<float>(is_ahead ? self : other, AT), to = kept(end_of(is_ahead ? other : self));
            if (!(tell<Exact>(0x5dbba0, track(), from, to) > 1.5f)) return;
        }
        in(self, WAITS) = 0;
        return;
    }
    float &speed = in<float>(self, SPEED);
    if (speed == 0) return;
    const bool is_ahead = speed > 0;
    uint8_t *const other = next_car(is_ahead);
    if (!other) {
        if (is_alone()) tell(0x56b040, self, passed[0]);
        return;
    }
    float from, to;
    if (is_ahead) from = passed[2], to = in<float>(self, AT);
    else from = kept(end_of(self)), to = passed[1];
    const float other_end = kept(end_of(other)), other_at = in<float>(other, AT);
    const auto is_slow = [](void *car) { return of<uint8_t>(0x5602f0, car) != 0; };
    const Exact further = is_slow(self) ? (Exact)speed * passed[0] + 1.0f : 0.5f;
    float &reaches = is_ahead ? to : from;
    reaches = kept(is_ahead ? further + to : from - further);
    tell(0x5dbcd0, track(), &reaches);
    if (!tell<uint8_t>(0x5dbc60, track(), from, to, other_end, other_at)) return;
    in(self, FLAGS) &= ~IS_PUSHED;
    float &its_speed = in<float>(other, SPEED);
    if (in(other, FLAGS) & IS_PUSHED) {
        in(other, FLAGS) &= ~IS_PUSHED;
        uint8_t *const pushed = tell<uint8_t *>(0x569dc0, other, 0u);
        const float *const by = pushed[0xc0] ? (const float *)(pushed + 0x10) : nullptr;
        its_speed = kept(-(Exact)*by + its_speed);
    }
    if (in(other, STATE) == 0xd && !is_slow(other)) its_speed = kept((Exact)speed * 0.5f + its_speed);
    tell(0x562eb0, self, is_ahead ? 1u : 2u);
    speed = 0;
    if (in(self, STATE) != 0x16) return;
    struct Station { uint32_t unknown, begins, unknown8[2], ends, unknown14[7]; };
    static_assert(sizeof(Station) == 0x30);
    const auto is_in_station = [&](auto where) {
        const auto station = [&]() -> const Station & { return in<const Station *>(track(), STATIONS)[in<int32_t>(self, STATION)]; };
        const uint32_t ends = station().ends, begins = station().begins;
        const float its = where();
        return tell<uint8_t>(0x5dbbf0, track(), its, begins, ends) != 0;
    };
    if (!is_in_station([&] { return kept(end_of(self)); }) || !is_in_station([&] { return in<float>(self, AT); }) || self[IS_ARRIVED]) return;
    self[IS_ARRIVED] = 1;
    ask(self, STATE_IS, 0x17u);
}

// ---- 0xab9bc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void each_ended(void *all, uint32_t each, uint32_t many) { ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, each, many, 0xa7b8f0); }
void references_ended(uint8_t *&all, uint32_t each, uint32_t by) {   // (how many there are is before them)
    if (!all) return;
    uint32_t *const room = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, each, *room, by);
    freed(room);
    all = nullptr;
}
void __fastcall hole_ended(uint8_t *self) {   // the land under it as high as it was, where it was not changed since
    g_repeats_zzzzzzzd++;
    enum : uint32_t { LIGHTS = 0x13cdfe4, EFFECT_KIND = 0x13ce028, TOOL_CUTS = 0x10, TOOL = 0x70, CHANGED = 0x23 };
    enum : uint32_t { SECOND = 4, THIRD = 0x40, FOURTH = 0x50, FILES = 0x108, COLUMN = 0x128, ROW = 0x12c, HIGH = 0x134, DEEP = 0x138, LIGHT = 0x13c, HAS_CUT = 0x144, WAS = 0x148, PARTS = 0x158, REFERENCES = 0x160, EFFECT = 0x198, ONES = 0x1dc, THINGS = 0x1c4, OTHERS = 0x1f4,
                      IS_ENDED = 0x20e, HAS_MORE = 0x210, MORE = 0x214, EACH_MORE = 0x1c, SOUND = 0x284, LINK = 0x28c };
    in(self, 0) = 0xf93390, in(self, SECOND) = 0xf9338c, in(self, THIRD) = 0xf93300, in(self, FOURTH) = 0xf933b8;
    const int32_t column = in<int32_t>(self, COLUMN), row = in<int32_t>(self, ROW);
    self[IS_ENDED] = 1;
    int32_t &light = in<int32_t>(self, LIGHT);
    if (light >= 0) {
        tell(0xa9ef10, at<void *>(LIGHTS), light);
        if (light >= 0) {
            tell(0xa9ef40, at<void *>(LIGHTS), light);
            light = -1;
        }
    }
    static const uint32_t LISTS[] = {ONES, OTHERS};
    for (const uint32_t list : LISTS)
        while (in<Linked *>(self, list)->next && in<Linked *>(self, list)) {
            Linked *const first = in<Linked *>(self, list);
            taken_out(first);
            deleted(first->its);
            destroyed(first);
        }
    while (reference(self, EFFECT).its<EFFECT_KIND>()) deleted(reference(self, EFFECT).its<EFFECT_KIND>());
    while (in<Linked *>(self, THINGS)->next && in<Linked *>(self, THINGS)) deleted(of<void *>(0x833850, in<Linked *>(self, THINGS)->its));   // (each takes itself out)
    if (in(self, HAS_MORE))
        for (uint32_t i = 0; i < 4; i++) of(0xab3d90, self + MORE + i * EACH_MORE);
    if (self[HAS_CUT]) {
        struct Tile { float heights[4]; uint32_t unknown; const float *shared; };
        static_assert(sizeof(Tile) == 0x18);
        uint8_t *const grid = grid_there();
        if (column >= 0 && column < grid[ACROSS] && row >= 0 && row < grid[ALONG]) {
            Tile &tile = in<Tile *>(grid, 0x24)[row * grid[ACROSS] + column];
            const Exact cut = (Exact)(in<int32_t>(self, HIGH) - in<int32_t>(self, DEEP)) * 1.0f;
            const float *const was = &in<float>(self, WAS);
            float old[4], now[4];
            bool is_changed = false;
            for (uint32_t k = 0; k < 4; k++) {
                const float its = (tile.shared ? tile.shared : tile.heights)[k];
                old[k] = now[k] = its;
                if (__builtin_fabsl(its - cut) < 1e-6f && its < was[k]) now[k] = was[k], is_changed = true;
            }
            if (is_changed && in(called<void *>(0x440fd0), TOOL) != TOOL_CUTS && ((uint8_t(__fastcall *)(uint32_t, uint32_t, const float *, const float *))0x8fb1f0)(column, row, old, now)) {
                for (uint32_t k = 0; k < 4; k++) tile.heights[k] = was[k];
                ask(grid_there(), 0xc, column, row, column, row, (uint32_t)CHANGED);
                ((void(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t))0x8fb270)(column, row, column, row);
            }
        }
    }
    deleted(in<void *>(self, SOUND));
    taken_out(&in<Linked>(self, LINK));
    each_ended(self + MORE, EACH_MORE, 4);
    for (uint32_t i = 3; i-- > 0;) of(0x40f730, self + REFERENCES + i * EACH_MORE);
    references_ended(in<uint8_t *>(self, PARTS), 0x18, 0xab4240);
    references_ended(in<uint8_t *>(self, FILES), 0x1c, 0x7a7090);
    of(0xcd2b50, self + FOURTH);
    in(self, THIRD) = 0xf31e20;
    of(0x800940, self);
}

// ---- 0x670c00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall film_told_of(uint8_t *self, void *film) {   // in a window of its own, higher where the letters are wide
    g_repeats_zzzzzzzd++;
    enum : uint32_t { WHOLE = 4, WINDOW = 0x54, TELLER = 0x58, HOW = 0x5c, IS_NAMED = 0x60, IS_LARGE = 0x61, NAME = 0x64, NAMES = 0x12f8190, TITLE = 0x30, ITS_FILM = 4, SHOWS_IT = 4, UPPER = 0x108, LOWER = 0x134, MORE = 0x20 };
    const float LEAST = 290, MORE_WIDE = 340, HIGH = 320;
    struct Now : Text { Now() { ((void(__fastcall *)(Block *))0x453630)(&block); } };
    bool is_usual;
    {
        const Now now;
        is_usual = same_text(now.block, "English");
        if (!is_usual) {
            const Now still;
            is_usual = same_text(still.block, "Chinese");
        }
    }
    const float least = is_usual ? LEAST : MORE_WIDE;
    const auto window = [self]() -> uint8_t *& { return in<uint8_t *>(self, WINDOW); };
    const auto laid_out = [&] {
        void *const its = window(), *const upper = in<void *>(its, UPPER), *const lower = in<void *>(its, LOWER);
        const float wanted = kept(wide(lower) + in<float>(upper, X1)), some = wanted < LEAST ? LEAST : wanted, all = some < least ? least : some;
        const float left = in<float>(its, X0), top = in<float>(its, Y0);
        put(its, left, top, (Exact)left + all, (Exact)top + HIGH);
    };
    if (window()) {
        shown(window());
        of(0x6b1670, window());
        return laid_out();
    }
    uint8_t *const whole_page = self - WHOLE;
    if (self[IS_NAMED]) {
        void *made = nullptr;
        Text name;
        if (void *const room = memory(0x154)) {
            const Block *its_name = nullptr;
            if (in(in<void *>(self, NAME), 4)) its_name = tell<const Block *>(0x4b7940, &name.block, self + NAME, at(NAMES));
            const uint32_t is_large = self[IS_LARGE];
            Block title;
            ask(film, TITLE, &title);
            const uint32_t lasts = of(0x67ab30, film);
            made = tell<void *>(0x676320, room, 0u, its_name, in(self, HOW), lasts, title, is_large, 0u);
        }
        window() = (uint8_t *)made;
        if (name.block) let_go(name.handed_over());
    } else window() = (uint8_t *)made_new(0x1a4, 0xa3a120, 0u, 0u);
    of(0x6708b0, whole_page);
    laid_out();
    ask(window() + ITS_FILM, SHOWS_IT, film);
    void *const room = memory(0x20);
    in<void *>(self, TELLER) = room ? tell<void *>(0x6af710, room, window(), whole_page ? whole_page + MORE : nullptr) : nullptr;
    of(0x6a1e20, self);
}

// ---- 0xb8c290 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Stand { Bits across; uint32_t none; Bits up; uint32_t none1c; Bits ahead; uint32_t none2c; };
uint8_t __thiscall place_taken(uint8_t *self, void *guest, uint8_t *to, uint8_t *bones, int32_t *how) {   // the first that is free from one by chance on; where they stand in its row
    g_repeats_zzzzzzzd++;
    enum : uint32_t { THING_KIND = 0x13ce968, ROW_BONES = 0x40, HAS_PLACES = 0x44, PLACES = 0x48, MANY = 0x4c, WIDE_IS = 0x50, IN_ROW = 0x54, KIND = 0x58, EACH = 0x1c, MAY_BE = 0x24, WHERE = 8 };
    enum How : int32_t { TAKEN = 0, NOT_FREE = 2, NONE_THERE = 3 };
    enum Kind : uint32_t { STANDS, SITS, LIES, LEANS, HANGS };
    enum To : uint32_t { ACROSS = 0x20, UP = 0x30, AHEAD = 0x40, PLACE = 0x50, SCALE = 0x5c, ITS_ROW = 0x60, ITS_KIND = 0x61 };
    const auto says = [how](int32_t what) { if (how) *how = what; };
    says(NONE_THERE);
    const int32_t many = in<int32_t>(self, MANY);
    if (!in(self, HAS_PLACES)) return 0;
    const int32_t first = any() % many;
    const auto place = [self](int32_t which) { return in<uint8_t *>(self, PLACES) + which * EACH; };
    int32_t which = first;
    for (bool is_round = false;; which = (which + 1) % many, is_round = true) {
        if (which == first && is_round) return 0;
        const int32_t why = ask<int32_t>(self, MAY_BE, which);
        says(why);
        if (why) continue;
        if (!reference(place(which), 0).its<THING_KIND>()) break;
        says(NOT_FREE);
    }
    kept_anew(place(which), 0xf29584, guest, 0x44e540);
    const auto in_row = [self] { return in<int32_t>(self, IN_ROW); };
    const int32_t row = whole(kept(below(kept((Exact)1.0f / in_row() * which))));
    const int32_t column = which - in_row() * row;
    Matrix pose;
    ask(bones + 8, WHERE, &pose, in<const uint32_t *>(self, ROW_BONES)[row]);
    const auto as_bits = [&pose](uint32_t r) { return *(const Bits *)&pose.all[r * 4]; };
    Stand stand = {as_bits(0), NO_NUMBER, as_bits(1), NO_NUMBER, as_bits(2), NO_NUMBER};
    tell(0xbedac0, &stand, &stand.ahead, &stand.up);
    const float its_wide = in<float>(self, WIDE_IS);
    const Exact each = (Exact)its_wide / in_row();
    const Exact aside = (each * column + each * 0.5f) - (Exact)its_wide * 0.5f;
    const Place &across = *(const Place *)&stand.across, &ahead = *(const Place *)&stand.ahead;
    const float aside_y = kept(aside * across.y), aside_z = kept(aside * across.z);
    const Place at_row = {kept(aside * across.x + pose[12]), kept((Exact)aside_y + pose[13]), kept((Exact)aside_z + pose[14])};
    const uint32_t kind = in(self, KIND);
    const Exact back = kind == STANDS ? of<Exact>(0xb44d60, guest) : kind == SITS ? of<Exact>(0xb44d80, guest) : 0.0f;
    const float back_x = kept(back * ahead.x), back_y = kept(back * ahead.y);
    const Exact back_z = back * ahead.z;
    in<Bits>(to, ACROSS) = stand.across, in(to, ACROSS + 0xc) = 0;
    in<Bits>(to, UP) = stand.up, in(to, UP + 0xc) = 0;
    in<Bits>(to, AHEAD) = stand.ahead, in(to, AHEAD + 0xc) = 0;
    in<Place>(to, PLACE) = {kept((Exact)at_row.x - back_x), kept((Exact)at_row.y - back_y), kept((Exact)at_row.z - back_z)};
    in(to, SCALE) = ::ONE;
    to[ITS_ROW] = (uint8_t)row;
    static const uint8_t KINDS[] = {2, 3, 4, 7, 8};
    if (kind <= HANGS) to[ITS_KIND] = KINDS[kind];
    says(TAKEN);
    return 1;
}

// ---- 0x811280 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall drawn_from_a_side(uint8_t *self) {   // all its things, as large near as far, as seen along one of the three axes
    g_repeats_zzzzzzzd++;
    enum Axis : uint32_t { FROM_BEFORE, FROM_ABOVE, FROM_BESIDE };
    enum : uint32_t { AT_LEVEL = 4, LEFT = 8, TOP = 0xc, RIGHT = 0x10, BOTTOM = 0x14, THINGS = 0x40, MANY = 0x48, EACH = 0x1c, ITS_THING = 0x10, CLEARED = 0x3c, DRAWS_WITH = 0xac, AS_SEEN = 1, AS_FLAT = 2, NO_LOOK = 0x1310e60 };
    enum Thing : uint32_t { LOOK = 0xc, COLOURS = 0x30, MORE_COLOURS = 0x48, POSE = 0x60, LOOK_MODEL = 0x18 };
    const float FAR_OFF = 100;
    void *const device = at<void *>(SCREEN);
    ask(device, CLEARED, 0u, 0u, 7u, 0u, 1.0f, 0u);
    const auto side = [self](uint32_t which) { return in<float>(self, which); };
    Matrix sees;
    tell(0x4664e0, &sees, 1.0f, 1000.0f, kept((Exact)side(RIGHT) - side(LEFT)), kept((Exact)side(BOTTOM) - side(TOP)));
    placed_as(device, AS_FLAT, &sees);
    const float level = side(AT_LEVEL), x = kept(((Exact)side(RIGHT) + side(LEFT)) * 0.5f), y = kept(((Exact)side(TOP) + side(BOTTOM)) * 0.5f);
    const uint32_t axis = in(self, 0);
    const Place middle = axis == FROM_BEFORE ? Place{x, y, level} : axis == FROM_BESIDE ? Place{level, y, x} : Place{x, level, y};
    Place from = middle, up = {0, 1, 0};
    if (axis == FROM_BEFORE) from.z = kept((Exact)from.z - FAR_OFF);
    else if (axis == FROM_ABOVE) {
        from.y = kept((Exact)from.y + FAR_OFF);
        up = {0, 0, 1};
    } else if (axis == FROM_BESIDE) from.x = kept((Exact)from.x + FAR_OFF);
    Matrix looks;
    ((void(__fastcall *)(void *, const Place *, const Place *, const Place *))0x466660)(&looks, &from, &middle, &up);
    placed_as(device, AS_SEEN, &looks);
    struct Mesh { uint32_t unknown, look, place, unknownc[2], light; };
    struct Meshes { uint8_t unknown[0x24]; int32_t many; Mesh *const *all; };
    struct Model { uint32_t is_apart, unknown; const Meshes *meshes; };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const thing = *(uint8_t **)(in<uint8_t *>(self, THINGS) + i * EACH + ITS_THING);
        void *const look = in<void *>(thing, LOOK);
        if (!look) continue;
        const Model *const model = *in<const Model *const *>(look, LOOK_MODEL);
        const uint32_t more = in(thing, MORE_COLOURS);
        placed_as(device, OF_WORLD, thing + POSE);
        if (model->is_apart) continue;
        for (int32_t k = 0; k < model->meshes->many; k++) {
            Mesh *const mesh = model->meshes->all[k];
            void *const its = mesh->look ? (void *)(uintptr_t)mesh->look : at<void *>(NO_LOOK);
            uint32_t colours[3];
            for (uint32_t c = 0; c < 3; c++) colours[c] = in(its, 0x10) >> c & 1 ? in(thing, COLOURS + c * 4) : 0;
            called(0xcc2ce0);
            struct Painted {
                void *its;
                uint32_t unknown[3];
                ~Painted() { of(0xcc2090, this); }
            } painted;
            tell(0xcc1f30, &painted, its, mesh->place, colours[0], colours[1], colours[2], more);
            void *const picture = of<void *>(0xcc1c60, painted.its);
            called(0xcc2ce0);
            const uint32_t light = mesh->light, one = 1, other = 1, colour = ~0u;
            const uint8_t none = 0;
            uint32_t room[8];
            void *const how = tell<void *>(0x5bab50, room, &light, &one, &other, &colour, &none, &none, &none, &none, &none, &none, &none, &none, &none, &none, &none, &none);
            ask(device, DRAWS_WITH, picture, how);
            of(0xccbbf0, mesh);
        }
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x780b90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xca, 0x1e, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZD::GroupLooksFor", 0x780b90, first_0x780b90, (&group_looks_for), &g_repeats_zzzzzzzd);
static const uint8_t first_0x820ba0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x7a, 0xe5, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZD::SetDown", 0x820ba0, first_0x820ba0, (&set_down), &g_repeats_zzzzzzzd);
static const uint8_t first_0x75ef80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x1b, 0x07, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZD::LikesItHere", 0x75ef80, first_0x75ef80, (&likes_it_here), &g_repeats_zzzzzzzd);
static const uint8_t first_0x5706d0[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xc0, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZZZZZD::CarMovedOn", 0x5706d0, first_0x5706d0, (&car_moved_on), &g_repeats_zzzzzzzd);
static const uint8_t first_0xab9bc0[] = {0x6a, 0xff, 0x68, 0x03, 0x84, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZD::HoleEnded", 0xab9bc0, first_0xab9bc0, (&hole_ended), &g_repeats_zzzzzzzd);
static const uint8_t first_0x670c00[] = {0x6a, 0xff, 0x68, 0xaa, 0x82, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZD::FilmToldOf", 0x670c00, first_0x670c00, (&film_told_of), &g_repeats_zzzzzzzd);
static const uint8_t first_0xb8c290[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x5b, 0x8e, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZD::PlaceTaken", 0xb8c290, first_0xb8c290, (&place_taken), &g_repeats_zzzzzzzd);
static const uint8_t first_0x811280[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xeb, 0xcf, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZD::DrawnFromASide", 0x811280, first_0x811280, (&drawn_from_a_side), &g_repeats_zzzzzzzd);
