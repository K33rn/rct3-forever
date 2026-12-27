// A thing that shoots a stream of drops, how hard a train's motor drives a car, a camera that rides along, the ground under a piece of track, somebody who gets on and off, a mate looked for, a car's piece as time goes on, an arrow drawn, how those in a car sit
// (tested by tools/equiv/tests/repeats_zzzzzzm.inc).
#include "in_place_call.h"
#include "ways_there.h"

namespace {

volatile long g_repeats_zzzzzzm;

uint32_t whole_part(Exact v) {   // as the FPU rounds; of a large one what is left in a word
    int64_t its;
    __asm__ volatile("fistpll %0" : "=m"(its) : "t"(v) : "st");
    return (uint32_t)its;
}
float least_of(float a, float b) { return b > a ? a : b; }   // (b when either is no number)
constexpr float NEXT_TO_NONE = 9.99999968e-21f;
void turned_about(Place &way, const void *axis, float angle) {   // nothing at all when it is hardly an angle
    if (!(__builtin_fabsl(angle) < NEXT_TO_NONE)) tell(0xbfb0b0, &way, axis, angle);
}
template <class R = uint8_t *> R once_made(uint32_t global, uint32_t maker) { return at(global) ? at<R>(global) : called<R>(maker); }

// ---- 0xadb3a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall stream_goes_on(uint8_t *self, const float *times) {   // whose drops stay where they hit for a while
    g_repeats_zzzzzzm++;
    enum : uint32_t { AXIS = 0x30, PLACE = 0x20, WAY = 0x40, OTHER_AXIS = 0x50, IS_ON = 0x70, TIME = 0x74, IS_SHOWN = 0x78, COSTS = 0x7c, ITS_DESIGN = 0x80, TURNED = 0xac, ITS_STALL = 0xbc, FIRST = 0xc0e0, AFTER = 0xc0e4, LEFT = 0xc0e8 };
    enum : uint32_t { DESIGN = 0x13ce508, STALL = 0x1341354, SHAPE = 0x13ce55c, LASTS = 0x44, REACH = 0x4c, DESIGN_KIND = 0x50, IN_MIDDLE = 0x58, WIDE_BY = 0xcc, ITS_SHAPE = 0xd0, COST = 0x24, SHOOTS = 2, SEEN_BY = 0x1306cd0 };
    struct Drop { Place at; uint32_t unknown0c; Place from; uint32_t unknown1c; float age, size; uint8_t is_there, unknown29[3]; uint32_t colour; };
    static_assert(sizeof(Drop) == 0x30);
    enum : int32_t { DROPS = 1024 };
    constexpr float DROP_LASTS = 3, EACH = 0.00499999989f, HALF = 0.5f, FORWARD = 0.0199999996f, ANGLE_PART = 0.03125f, ANGLE = -0.0174532887f, BEFORE_IT = 0.100000001f, CLEARER = 0.00352941174f, FULL = 255, NEARER = 0.200000003f;
    const auto design = [self] { return reference(self, ITS_DESIGN).its<DESIGN>(); };
    const bool is_shown = in(self, IS_SHOWN) != 0;
    const float step = is_shown ? times[0] : times[3];
    float &time = in<float>(self, TIME), &left = in<float>(self, LEFT);
    if (self[IS_ON]) {
        time = kept((Exact)step + time);
        in<float>(self, TURNED) = kept(tell<Exact>(0xad88e0, design(), time) * step + in<float>(self, TURNED));
        if (!in(self, IS_SHOWN)) {
            float &costs = in<float>(self, COSTS);
            const Exact exact_costs = ask<Exact>(design(), COST) * step + costs;
            costs = kept(exact_costs);
            if (const int32_t whole_costs = whole_part(exact_costs)) {
                enum : uint32_t { MONEY = 0x1305dd8, KIND = 0x12 };
                tell(0x6bce00, once_made(MONEY, 0x6c1da0), whole_costs, (uint32_t)KIND, 1u, 0u);
                costs = kept((Exact)costs - whole_costs);
            }
            const float seldom = kept(raised(0.5, step));
            const Exact chance = luck();
            if (1.0f - (Exact)seldom > chance) {
                void *seen = nullptr;
                if (void *const room = memory(0x30)) {
                    const float reach = in<float>(design(), REACH);
                    void *const stall = reference(self, ITS_STALL).its<STALL>();
                    seen = tell<void *>(0x9883d0, room, stall, self + PLACE, kept((Exact)reach * NEARER), 0u, 1u, 0u);
                }
                if (!at(SEEN_BY)) made_new(0xe4, 0x7b6180, 0u);
                tell(0x7b5010, at<void *>(SEEN_BY), seen);
                deleted(seen);
            }
        }
        if (time > in<float>(design(), LASTS)) time = 0, in(self, COSTS) = 0, self[IS_ON] = 0;
    }
    Drop *const drops = &in<Drop>(self, 0xe0);
    int32_t &first = in<int32_t>(self, FIRST), &after = in<int32_t>(self, AFTER);
    for (int32_t i = first; i < after; i++) {
        Drop &its = drops[i % DROPS];
        if (its.is_there) {
            const Exact age = (Exact)step + its.age;
            its.age = kept(age);
            if (age > DROP_LASTS) its.is_there = 0;
        } else first = i;
    }
    if (!self[IS_ON] || in(design(), DESIGN_KIND) != SHOOTS || in(self, IS_SHOWN)) return;
    float middle_x = 0, middle_y = 0;
    left = kept((Exact)step + left);
    if (in(design(), IN_MIDDLE)) {
        const float *const area = of<const float *>(0xae1850, of<void *>(0xaccdc0, design()));
        const float wide = kept((Exact)kept((Exact)area[2] - area[0]) * HALF), high = kept(((Exact)area[3] - area[1]) * HALF);
        middle_x = kept(-(Exact)area[0] - wide), middle_y = kept(-(Exact)area[1] - high);
    }
    while (left > EACH) {
        left = kept((Exact)left - EACH);
        uint32_t colour;
        tell(0xad8aa0, design(), &colour, kept((Exact)time - left));
        colour = whole_part((Exact)(int32_t)(colour >> 24) * CLEARER * FULL) << 24 | (colour & 0xffffff);
        const Place &way = in<Place>(self, WAY), &place = in<Place>(self, PLACE);
        const Place from = {kept((Exact)way.x * FORWARD + place.x), kept((Exact)way.y * FORWARD + place.y), kept((Exact)kept((Exact)way.z * FORWARD) + place.z)};
        const float reach = in<float>(design(), REACH);
        struct { float x, y; } point;
        void *const shape = reference(design(), ITS_SHAPE).its<SHAPE>();
        if (!tell<uint8_t>(0xae1b40, shape, kept((Exact)time - left), &point)) continue;
        point = {kept((Exact)point.x + middle_x), kept((Exact)point.y + middle_y)};
        const auto angle_by = [&](float by) { return kept((((Exact)by * ANGLE_PART) * in<float>(design(), WIDE_BY)) * ANGLE); };
        const float up = angle_by(point.y), aside = angle_by(point.x);
        Place its_way;
        *(Bits *)&its_way = (const Bits &)way;
        turned_about(its_way, self + AXIS, up);
        turned_about(its_way, self + OTHER_AXIS, aside);
        const Place starts = {kept((Exact)its_way.x * HALF + from.x), kept((Exact)its_way.y * HALF + from.y), kept((Exact)kept((Exact)its_way.z * HALF) + from.z)};
        const Exact exact_hit = tell<Exact>(0xada9c0, self - 0x40, &starts, &its_way) + HALF;
        const float hit = kept(exact_hit);
        if (!(exact_hit >= 0) || !(hit < reach)) continue;
        const Exact to = (Exact)hit - BEFORE_IT;
        const float off_x = kept(its_way.x * to), off_y = kept(its_way.y * to);
        Drop &made = drops[after % DROPS];
        made.at = {kept((Exact)off_x + from.x), kept((Exact)off_y + from.y), kept(to * its_way.z + from.z)};
        made.from = from;
        made.age = 0, made.size = 2.5f, made.is_there = 1, made.colour = colour;
        after++;
    }
}

// ---- 0x56b690 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_is_driven(uint8_t *self) {   // how fast it should go, and how hard it is pushed for that
    g_repeats_zzzzzzm++;
    enum : uint32_t { ITS_TRAIN = 0x44, ALONG = 0x68, MOVED = 0x6c, SPEED = 0x70, WHERE = 0x78, PART = 0xbc, HEAVY = 0x124, IS_HELD = 0x274, IS_DRIVEN = 0x284, WANTED = 0x288, PUSHED = 0x28c };
    enum : uint32_t { ITS_RIDE = 0x360, KIND = 0x38c, CARS = 0x280, FORWARD = 0x394, GIVEN = 0x3a4, PARTS = 0x110, PART_SIZE = 0x30, PART_STARTS = 0x18, PART_ENDS = 0x1c, SLOW_CARS = 0x10ee8f0 };
    enum Kind : int32_t { BACKWARDS = 2, SLOW = 3, HELD = 5, LAUNCHED = 6, SHOT = 7, PULLED = 8, SLOW_TOO = 0xc, SWINGS = 0xe };
    constexpr float HALF = 0.5f, NEXT_TO = 0.200000003f, HARD = -2, HARDER = 1.5f, FALLS = 9.81000042f;
    const auto train = [self] { return reference(self, ITS_TRAIN).its<TRAIN>(); };
    const auto track = [self] { return of<uint8_t *>(0x564420, self); };
    const auto most = [&] { return of<Exact>(0x5a15c0, train()); };
    const auto stop = [&](float &its) { tell(0x5dbcd0, track(), &its); };
    reference(train(), ITS_RIDE).its<RIDE>();
    const uint32_t which = in(self, PART);
    uint8_t *const part = in<uint8_t *>(track(), PARTS) + which * PART_SIZE;
    const int32_t kind = in<int32_t>(train(), KIND), where = in<int32_t>(self, WHERE);
    const bool is_launched = (kind == LAUNCHED || kind == SHOT) && where > 0;
    if (is_launched && self[IS_DRIVEN]) return;
    bool is_ahead = kind == BACKWARDS ? false : kind == HELD ? in(self, IS_HELD) == 0 : true;
    float &wanted = in<float>(self, WANTED);
    if (in<float>(train(), GIVEN) >= 0) wanted = kind == SLOW || kind == SLOW_TOO ? 1.0f : in<float>(train(), GIVEN);
    else if (((uint8_t(__fastcall *)(int32_t))0xbb41f0)(kind)) wanted = in<float>(train(), FORWARD);
    else wanted = kept(most());
    if (kind == SWINGS) {   // the farther out the slower
        const int32_t slow = at<int32_t>(SLOW_CARS) * 2, all = (in<int32_t>(train(), CARS) + slow) * 2;
        int32_t its = where;
        if (its >= all / 2) its = all - its - 1;
        const Exact by = its < slow ? (Exact)(its + 1) / (slow + 1) : (Exact)1;
        const Exact exact = by * wanted;
        wanted = kept(exact);
        if (in<float>(self, SPEED) < 0) is_ahead = false;
        if (exact < 0 && -most() < wanted) wanted = kept(-most());
        else if (wanted > 0 && most() > wanted) wanted = kept(most());
    }
    Exact off;
    if (is_launched) {
        wanted = 0;
        uint8_t *const one = track(), *const other = track();
        float to = kept((of<Exact>(0x5d37d0, in<void *>(other, PARTS)) + in<float>(in<void *>(one, PARTS), 4)) + HALF);
        stop(to);
        float from = kept((Exact)in<float>(self, ALONG) - in<float>(self, MOVED));
        stop(from);
        off = (Exact)from - to;
    } else if (is_ahead) {
        float from = kept((Exact)in<float>(self, ALONG) - in<float>(self, MOVED));
        stop(from);
        float to = kept((Exact)in<float>(part, PART_ENDS) - from);
        stop(to);
        off = to;
    } else off = (Exact)in<float>(self, ALONG) - in<float>(part, PART_STARTS);
    const float reach = kept(__builtin_fabsl(off));
    Exact pushed = 0;
    if (reach >= NEXT_TO) {
        const float speed = in<float>(self, SPEED);
        pushed = ((Exact)wanted * wanted - (Exact)speed * speed) / ((Exact)reach + reach);
    }
    if (is_launched) pushed *= HARD, wanted = -in<float>(self, SPEED);
    else pushed *= HARDER;
    if (kind >= LAUNCHED && kind <= PULLED) pushed += FALLS;
    pushed *= in<float>(self, HEAVY);
    in<float>(self, PUSHED) = kept(is_ahead ? pushed : -pushed);
    if (!is_ahead) wanted = -wanted;
    self[IS_DRIVEN] = 1;
}

// ---- 0x4d56a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall rides_along(uint8_t *self, float seconds) {   // a picture taken along the whole track, turned as the seat is
    g_repeats_zzzzzzm++;
    enum : uint32_t { ITS_TRAIN = 0x40, ITS_SEAT = 0x5c, ALONG = 0x78, SPEED = 0x7c, ITS_RIDE = 0x360, LENGTH = 0x108, SEATS = 0x12f5300, POSE = 0x70, IS_MIDDLE = 0xbc, ONE_BEHIND = 2 };
    constexpr float HALF = 0.5f, BEFORE_END = 0.00999999978f;
    float &along = in<float>(self, ALONG);
    along = kept((Exact)seconds * in<float>(self, SPEED) + along);
    const auto train = [self] { return reference(self, ITS_TRAIN).its<TRAIN>(); };
    const auto seat = [self] { return reference(self, ITS_SEAT).its<SEATS>(); };
    void *const track = of<void *>(0x59b030, reference(train(), ITS_RIDE).its<RIDE>());
    const uint32_t length = in(track, LENGTH);
    const Exact end = (Exact)in<float>(track, LENGTH) - BEFORE_END;
    bool is_over = false;
    if (end <= along) along = kept(end), is_over = true;
    struct { Place its; uint32_t none; } place;
    place.none = NO_NUMBER;
    Turn turn = UNTURNED;
    uint32_t more;
    const int32_t kind = of<int32_t>(0x4d45c0, train());
    uint8_t *const now = seat();
    const float up = kind != ONE_BEHIND ? HALF : in(now, IS_MIDDLE) ? 1.0f : 0.0f;
    if (!tell<uint8_t>(0x5da220, track, along, 0u, &place, &turn, &more, up, 0u, 0u, 0u, 0u, 0u)) is_over = true;
    else {
        Place &its = place.its;
        if (kind > ONE_BEHIND) {   // as far aside as it was
            const Place &was = in<Matrix>(seat(), POSE).place(), &up_there = turn.row(1), &ahead = turn.row(2);
            const float x = kept((Exact)was.x - its.x);
            const Exact y = (Exact)was.y - its.y, z = (Exact)was.z - its.z;
            const Exact by_up = ((Exact)up_there.x * x + z * up_there.z) + y * up_there.y, by_ahead = ((Exact)ahead.x * x + z * ahead.z) + y * ahead.y;
            const float up_y = kept(up_there.y * by_up), up_z = kept(up_there.z * by_up), ahead_x = kept(ahead.x * by_ahead), ahead_y = kept(ahead.y * by_ahead), ahead_z = kept(ahead.z * by_ahead);
            const Exact other_x = ahead_x + up_there.x * by_up, other_y = (Exact)ahead_y + up_y;
            const float other_z = kept((Exact)ahead_z + up_z);
            its = {kept((Exact)kept(x - other_x) + its.x), kept((Exact)kept(y - other_y) + its.y), kept((z - other_z) + its.z)};
        }
        in<Matrix>(seat(), POSE) = placed_at(turn, &its);
    }
    tell(0x4d4650, self, seconds, more, length, &turn);
    if (is_over) of(0x4d50a0, self);
    return 1;
}

// ---- 0x5cb500 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ground_dug(uint8_t *self) {   // the area that a piece needs free, at what height, for the piece and those it is joined to
    g_repeats_zzzzzzm++;
    enum : uint32_t { TILES = 0x40, IS_WHOLE = 0xd4, HOLE = 0x31c, KNOWN = 0x320, KIND = 0x324, HOLES = 0x13ce668, KNOWN_ALL = 0x13ce65c, IS_BUSY = 0x13ce664, HEIGHTS = 0x24, CORNERS_SIZE = 0x18 };
    enum : uint32_t { AREA = 0x1c, TILE = 0x20, HAS_NONE = 0x28, TRIES = 20 };
    constexpr float NEXT_TO = 0.200000003f, HALF = 0.5f;
    uint8_t *const grid = grid_there();
    void *&hole = in<void *>(self, HOLE);
    if (hole) {
        tell(0xafd9d0, at<void *>(HOLES), hole);
        ((void(__cdecl *)(void *))0xbce000)(hole);
        hole = nullptr;
    }
    if (in(self, KNOWN) != ~0u) tell(0xaf7890, at<void *>(KNOWN_ALL), in(self, KNOWN));
    void *const tiles = self + TILES;
    if (ask<uint8_t>(tiles, HAS_NONE)) return;
    in(self, KNOWN) = tell<uint32_t>(0xaf7830, at<void *>(KNOWN_ALL), self);
    struct { int32_t left, front, right, back; uint32_t more[2]; } area;
    of(0x843900, &area);
    ask(tiles, AREA, &area);
    float lowest = 100000000, highest = -100000000;
    for (int32_t z = area.front; z < area.back + 1; z++)
        for (int32_t x = area.left; x < area.right + 1; x++) {
            float under, over;
            if (!ask<uint8_t>(tiles, TILE, x, z, &under, &over)) continue;
            const float *const corners = (const float *)(in<uint8_t *>(grid, HEIGHTS) + ((uint32_t)grid[ACROSS] * (uint8_t)z + x) * CORNERS_SIZE);
            float land = corners[0];
            for (uint32_t k = 1; k < 4; k++)
                if (land > corners[k]) land = corners[k];
            if ((Exact)under + NEXT_TO < land) under = kept((Exact)under - HALF);
            lowest = under > lowest ? lowest : under;
            highest = !(over >= highest) ? highest : over;
        }
    if (lowest > highest) return;
    struct { int32_t left = 1000, front = 1000, right = -1000, back = -1000; } box;
    struct Corner { Place its; uint32_t none = NO_NUMBER; } one, other;
    if (tell<uint8_t>(0x5c79a0, self, &one, &other, -1, 1u)) {
        Cell from, to;
        tell(0x8bcc90, grid, one.its.x, one.its.z, &from.x, &from.z);
        tell(0x8bcc90, grid, other.its.x, other.its.z, &to.x, &to.z);
        box.left = from.x, box.front = from.z, box.right = to.x, box.back = to.z;
        lowest = one.its.y > lowest ? lowest : one.its.y;
        highest = !(other.its.y >= highest) ? highest : other.its.y;
    }
    const auto less = [](int32_t a, int32_t b) { return a > b ? b : a; };
    const auto more = [](int32_t a, int32_t b) { return a < b ? b : a; };
    box.left = less(box.left, area.left), box.front = less(box.front, area.front), box.right = more(box.right, area.right), box.back = more(box.back, area.back);
    const auto dug = [](uint8_t *piece, uint32_t again) { return tell<uint8_t>(0x5ca9a0, piece, 0u, again) != 0; };
    if (dug(self, 0) && !self[IS_WHOLE]) {   // and those after and before it, until nothing changes any more
        uint8_t *last = self;
        while (piece_after(last) && piece_after(last) != self) last = piece_after(last);
        for (uint32_t i = 0; i < TRIES; i++) {
            bool is_changed = false;
            uint8_t *piece = self;
            if (piece_after(last))
                for (; piece_after(piece) != last; piece = piece_after(piece)) is_changed |= dug(piece, 1);
            else {
                for (; piece_after(piece) && piece_after(piece) != self; piece = piece_after(piece)) is_changed |= dug(piece, 1);
                for (piece = self; piece_before(piece) && piece_before(piece) != self; piece = piece_before(piece)) is_changed |= dug(piece, 1);
            }
            if (!is_changed) break;
        }
    }
    struct Hole { int32_t which; uint32_t unknown, state; };
    if (!hole) {
        Hole *const made = (Hole *)memory(sizeof(Hole));
        if (made) *made = {-1, 0, 0};
        hole = made;
    }
    at<uint8_t>(IS_BUSY) = 1;
    ((Hole *)hole)->state = 1;
    tell(0xafd7f0, at<void *>(HOLES), box.left, box.front, box.right, box.back, lowest, highest, hole);
    ((Hole *)hole)->state = 2;
    at<uint8_t>(IS_BUSY) = 0;
    tell(0xafa080, at<void *>(HOLES), hole, 0u, in(self, KIND));
}

// ---- 0x509c50 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall seat_state_put(uint8_t *self, uint32_t to) {   // sits down, sits, gets up, is out
    g_repeats_zzzzzzm++;
    enum : uint32_t { PLACE = 0x60, AT = 0xb0, ITS_RIDER = 0xc0, TURNS = 0x98, WHICH = 0xdc, STATE = 0xe0, FALLS = 0xe4, FALLS_TOO = 0xe8, LASTS = 0xec, SHOWN = 0xf4, SHAKES = 0x130, SOUND = 0x134, GOES_ON = 0x20 };
    enum : uint32_t { RIDERS = 0x12f50d4, ITS_CAR = 0x414, IS_FREE = 0x250, FREE_AT = 0x200, KIND = 9, WAYS = 0x110, IS_FAR = 0x14 };
    enum State : uint32_t { STANDS, FALLS_OFF, SITS, IS_OUT };
    constexpr float RANDOM_PART = 3.05185094e-05f;
    if (!in(self, SHOWN)) return;
    const auto rider = [self] { return reference(self, ITS_RIDER).its<RIDERS>(); };
    if (in(self, STATE) == IS_OUT) {
        if (to == FALLS_OFF || to == SITS) return;
    } else if (to == SITS) {
        void *const car = in<void *>(rider(), ITS_CAR);
        if (in<uint8_t>(car, KIND) > 1 && !(in(car, WAYS) & 1)) {
            ask(self, GOES_ON, (uint32_t)IS_OUT);
            return;
        }
    }
    if (in(self, STATE) == to) return;
    in(self, STATE) = to;
    const auto quiet = [self] {
        if (void *const sound = in<void *>(self, SOUND)) {
            of(0xa7a100, sound);
            if (void *const its = in<void *>(self, SOUND)) of(0xa79ee0, its), ((void(__cdecl *)(void *))0xbce000)(its);
            in(self, SOUND) = 0;
        }
    };
    const auto riders = [] { return called<void *>(0x4779c0); };
    const auto let_out = [&] {
        void *const who = rider();
        tell(0x54c410, riders(), who);
    };
    if (to == IS_OUT) {
        quiet();
        let_out();
        return;
    }
    if (to == SITS) {
        tell(0x518490, rider(), 0u);
        void *const who = rider();
        const uint32_t which = in(self, WHICH);
        tell(0x54f880, riders(), who, which);
        const uint8_t shakes = self[SHAKES];
        in<float>(self, LASTS) = 3;
        if (!shakes) return;
        const uint8_t *const how = called<const uint8_t *>(0x40e3f0);
        uint8_t *const shown = in<uint8_t *>(self, SHOWN);
        const Place &stands = in<Place>(shown, 0x90);
        Place place;
        in<uint32_t>(&place, 0) = in(shown, 0x90), place.y = kept(stands.y), place.z = kept(stands.z);
        const bool is_far = how[IS_FAR] != 0;
        tell(0xa70400, called<void *>(0x477b20), &place, is_far ? 50.0f : 8.0f, is_far ? 5.0f : 1.0f);
        return;
    }
    if (to != FALLS_OFF) {
        quiet();
        let_out();
        tell(0x518490, rider(), 1u);
        return;
    }
    if (!of<uint8_t>(0x5094b0, self)) {
        in(self, STATE) = IS_OUT;
        return;
    }
    in(self, FALLS) = in(self, FALLS_TOO) = 0;
    const Place &way = in<Place>(self, PLACE);
    if (of<uint8_t>(0x505f40, in<void *>(rider(), ITS_CAR))) {   // thrown a little aside
        void *const who = rider();
        const uint32_t which = in(self, WHICH);
        tell(0x54f670, riders(), who, 1u, which);
        const Exact none = (Exact)way.y * 0.0f, exact_z = none - way.x;
        float x = kept((Exact)way.z - none), y = kept((Exact)way.x * 0.0f - (Exact)way.z * 0.0f), z;
        const Exact length = root(((Exact)x * x + exact_z * exact_z) + (Exact)y * y);
        if (length == 0) z = 1;
        else {
            const Exact by = 1.0f / length;
            x = kept(x * by), y = kept(y * by), z = kept(exact_z * by);
        }
        const Exact much = (Exact)called<int32_t>(0xddedd7) * RANDOM_PART;
        Place &place = in<Place>(self, AT);
        const float by_y = kept(y * much), by_z = kept(z * much);
        place.x = kept(x * much + place.x), place.y = kept((Exact)by_y + place.y), place.z = kept((Exact)by_z + place.z);
    }
    in<float>(self, LASTS) = 10;
    uint8_t *const who = rider();
    if (!who[IS_FREE]) return;
    const Place &free = in<Place>(who, FREE_AT);
    const Exact length = root(((Exact)way.x * way.x + (Exact)way.y * way.y) + (Exact)way.z * way.z);
    Exact x = 0, y = 0;
    float z = 1;
    if (length != 0) {
        const float by = kept(1.0f / length);
        x = (Exact)by * way.x, y = (Exact)by * way.y, z = kept((Exact)by * way.z);
    }
    const Place there = {kept(x + free.x), kept(y + free.y), kept((Exact)z + free.z)};
    uint8_t *const grid = grid_known();
    const int32_t square_z = whole_part(((Exact)there.z - in<float>(grid, FRONT)) / in<float>(grid, DEEP)), square_x = whole_part(((Exact)there.x - in<float>(grid, LEFT)) / in<float>(grid, WIDE));
    if (square_z < 0 || square_x < 0 || square_z >= grid[ALONG] || square_x >= grid[ACROSS]) return;
    const float *const corners = (const float *)(in<uint8_t *>(grid, 0x24) + ((uint32_t)(uint8_t)square_z * grid[ACROSS] + square_x) * 0x18);
    float land = corners[0];
    for (uint32_t k = 1; k < 4; k++)
        if (land < corners[k]) land = corners[k];
    if (there.y < land) in(self, LASTS) = 0;
}

// ---- 0xb180c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall goes_to_mate(void *self, void *mate, uint32_t how) {   // what it does for that, or nothing where no way goes there
    g_repeats_zzzzzzm++;
    enum : uint32_t { FINDER = 0x13d0038, PLACE = 0x30, WHO = 0x13ce968, KIND_AT = 0xa4, WIDE_BY = 0x10, STEPS = 0x1e, KNOWN_REFERENCE = 0xf29584 };
    enum Finder : uint32_t { FINDS = 4, TO = 0x14, STARTS = 0x18, CLOSE = 0x1c };
    enum Made : uint32_t { TARGET = 0xa0, ITS_MATE = 0xb4, HOW = 0xd0, NUMBER = 0xf4, IS_READY = 0xf0, IS_OLD = 0xf1, STARTED = 0x100, ITS_SELF = 0x110 };
    constexpr float PART = 0.333330005f, MOST = 1.5f;
    uint8_t *const grid = grid_there();
    uint8_t *const finder = once_made(FINDER, 0xb79110);
    struct Spot { Bits its; uint32_t none = NO_NUMBER; } target;
    const Bits here = in<Bits>(of<void *>(0xb448b0, self), PLACE);
    const auto through = [&target](uint32_t at, const Bits &from) { in<volatile float>(&target, at) = kept(in<volatile float>((void *)&from, at)); };
    target.its = here;   // (the height, and how far along a mate is, go through the FPU)
    through(4, here);
    if (mate) {
        const Bits &its = in<Bits>(of<void *>(0xb448b0, mate), PLACE);
        target.its.x = its.x;
        through(4, its), through(8, its);
    }
    struct Found {
        uint32_t unknown00[8];
        uint8_t is_whole;
        uint32_t unknown24[10], none, unknown50[3], first, many;
        void *all;
    } found;
    static_assert(sizeof(Found) == 0x68);
    found.is_whole = 0, found.none = NO_NUMBER, found.first = found.many = 0, found.all = &found;
    uint8_t x, z;
    tell(0x8bcc90, grid, here.x, here.z, &x, &z);
    ask(finder, TO, &target);
    uint32_t room[4];
    ask(finder, STARTS, tell<void *>(0xb354d0, self, room));
    const float exact_close = kept((Exact)in<float>(in<void *>(of<uint8_t *>(0xb44910, self), 0x40 + KIND_AT), WIDE_BY) * PART);
    const float close = exact_close < 0 ? 0.0f : exact_close;
    ask(finder, CLOSE, MOST > close ? close : MOST);
    if (!ask<uint8_t>(finder, FINDS, (uint32_t)x, (uint32_t)z, (uint32_t)STEPS, &found) || !mate) return nullptr;
    uint8_t *const made = (uint8_t *)made_new(0x130, 0xb17c70, 0u, 0u, 0u);
    const auto refers = [made](uint32_t at, void *object) {   // (it knows whom already)
        uint32_t reference[7];
        in_place::reference_to(reference, object);
        reference[0] = KNOWN_REFERENCE, reference[5] = (uint32_t)(uintptr_t)object, *(uint8_t *)&reference[6] = 1;
        tell(0x44e540, made + at, reference);
        of(0x40f730, reference);
    };
    refers(ITS_MATE, mate);
    refers(ITS_SELF, self);
    in(made, HOW) = how;
    in<Bits>(made, TARGET) = target.its;
    const auto who = [made] { return reference(made, ITS_SELF).its<WHO>(); };
    in(made, NUMBER) = in(who(), 0xec);
    in<Bits>(made, STARTED) = *tell<const Bits *>(0xb354d0, who(), room);
    void *const one = who();
    const int32_t least = of<int32_t>(0xb34b80, who());
    if (of<int32_t>(0xb34b10, one) < least) made[IS_OLD] = 1;
    else if (!who()[0xfd] && of<int32_t>(0xb17c50, of<void *>(0xb37ca0, who())) > 0) made[IS_READY] = 1;
    return made;
}

// ---- 0x5cd4f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_goes_on(uint8_t *self, const float *seconds) {   // what a piece of track does by itself: lifts, brakes, doors, splashes
    g_repeats_zzzzzzm++;
    enum : uint32_t { TILES = 0x40, ITS_DESIGN = 0x94, IS_BLOCKED = 0x190, STARTS = 0x1c0, ITS_CAR = 0x1fc, IS_NEW_STATE = 0x218, STATE = 0x21c, NEXT_STATE = 0x224, SITUATION = 0x228, TIME = 0x22c, SPEED = 0x230, IS_LIT = 0x234 };
    enum : uint32_t { MOVES = 0x2b0, MOTION = 0x2b4, SOUND = 0x2fc, CORNERS = 0x350, SPLASHES = 0x390, SPLASH_TIME = 0x394, SHAPE = 0x94, SHAPE_KIND = 0x10, MOTION_AT = 0x24, HAS_LIGHTS = 0x15c, HAS_CLOCK = 0x86c, RATE = 0x864 };
    enum Kind : uint32_t { LIFT = 0x4a, STEEP_LIFT, CURVED_LIFT, WATCHED = 0x5d, WATCHED_TOO, WATCHED_LAST };
    enum : uint32_t { TURNS = 1, REPEATS = 2, SPLASHED = 4, STEPS_AT = 0x10ee9e0, NEWS = 0x133a0f4, HAS_SPLASHED = 0x14 };
    constexpr float NEXT_TO = 0.100000001f, NEAR_IT = 2, AGAIN = 0.200000003f;
    void *const tiles = self + TILES;
    const auto track = [self] { return of<uint8_t *>(0x5bffe0, self); };
    const auto settings = [&] { return of<uint8_t *>(0x5d4940, track()); };
    const auto shape = [&] { return ask<void *>(tiles, SHAPE); };
    const auto length = [&] { return of<Exact>(0xbc78f0, shape()); };
    const auto now = [self](uint32_t state) {
        tell(0x5c9640, self, state);
        of(0x5c1070, self);
    };
    if (self[IS_NEW_STATE]) now(in(self, STATE)), self[IS_NEW_STATE] = 0;
    if (in<int32_t>(self, NEXT_STATE) >= 0) now(in(self, NEXT_STATE)), in(self, NEXT_STATE) = ~0u;
    in<float>(self, TIME) = kept((Exact)in<float>(self, TIME) + *seconds);
    if (settings()[HAS_CLOCK])
        if (void *const design = other<ATTRACTION>(self, ITS_DESIGN)) tell(0x82f710, design, *seconds);
    const auto car = [self] { return other<CAR>(self, ITS_CAR); };
    if (void *const its = car()) {
        const float along = kept(of<Exact>(0x55f590, its)), car_length = kept(of<Exact>(0x5657b0, car()));
        const float to = kept((length() + in<float>(self, STARTS)) + NEXT_TO), from = kept((Exact)in<float>(self, STARTS) - NEXT_TO);
        if (!tell<uint8_t>(0x5dbc60, track(), from, to, car_length, along)) tell(0x5cc680, self, car());
    }
    if (in(self, STATE) == 5 && in(self, SITUATION) == 2 && of<uint8_t>(0x5c1330, self)) tell(0x5cbe70, self, 3u);
    if (in(self, MOVES) == TURNS) {
        const float way = self[IS_BLOCKED] ? -1.0f : 1.0f;
        const Exact by = (Exact)way * in<float>(settings(), RATE);
        in<float>(in<void *>(self, MOTION), MOTION_AT) = kept(by);
    } else if (in(self, MOVES) == REPEATS) {
        float &at = in<float>(in<void *>(self, MOTION), MOTION_AT);
        const Exact left = (Exact)at - *seconds;
        at = kept(left < 0 ? left + 1.0f : left);
    }
    const uint32_t kind = in(shape(), SHAPE_KIND);
    if (kind >= LIFT && kind <= CURVED_LIFT) {   // so fast that it comes to the next car in time
        const Exact exact_way = of<Exact>(0x5c1770, self);
        const float way = kept(exact_way);
        float part = -1;
        if (!(exact_way <= 0)) {
            const Exact time = of<Exact>(0x5c17f0, self);
            if (!(time <= 0)) part = kept(time / way);
        }
        float &speed = in<float>(self, SPEED);
        speed = kept(length() * part);
        if (length() * at<float>(STEPS_AT) <= speed) {
            const Exact all = length();
            speed = kept(speed - all);
        }
    }
    float &splash = in<float>(self, SPLASH_TIME);
    if (in(self, SPLASHES) == SPLASHED) {
        const Exact left = (Exact)splash - *seconds;
        splash = kept(left);
        if (left < 0) {   // told when one looks from near by, now and again
            struct { Place its; uint32_t none; } eye;
            *(Bits *)&eye.its = in<Bits>(camera_now(), CAMERA_PLACE);
            const auto away = [&](uint32_t one, uint32_t other) {
                const Bits a = in<Bits>(self, CORNERS + one * 0x10), b = in<Bits>(self, CORNERS + other * 0x10);
                return ((Exact(__fastcall *)(const void *, const void *, const void *))0xcdb390)(&eye, &a, &b);
            };
            Exact off = away(0, 1);
            if (off > NEAR_IT) off = away(2, 3);
            if (off <= NEAR_IT) tell(0x916240, at<void *>(NEWS), (uint32_t)HAS_SPLASHED);
            splash = kept((Exact)splash + AGAIN);
        }
    }
    tell(0x5be200, self, (uint32_t)(track()[HAS_LIGHTS] && self[IS_LIT]));
    if (void *const sound = in<void *>(self, SOUND)) tell(0x582390, sound, *seconds);
    const uint32_t watched = in(shape(), SHAPE_KIND);
    if (watched >= WATCHED && watched <= WATCHED_LAST) tell(0x5ca270, self, *seconds);
    tell(0x5c1410, self, *seconds);
}

// ---- 0xacfdb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall compass_drawn(uint8_t *self) {   // the three ways, seen from a little above, and one between them
    g_repeats_zzzzzzm++;
    enum : uint32_t { SHOWS = 0xf0, WHAT = 0x13ce434, ANGLE = 0x118, BLACK = 0xff000000, WHITE = 0xffffffff };
    constexpr float HALF = 0.5f, ABOVE = 0.800000012f, MIDDLE_X = 1, MIDDLE_Y = 1.20000005f;
    if (!other<WHAT>(self, SHOWS)) return;
    of(0x6ace50, self);
    void *const canvas = called<void *>(0x402f70);
    const float half = kept((Exact)least_of(kept(wide(self)), kept(high(self))) * HALF);
    static constexpr Place RIGHT = {1, 0, 0}, UP = {0, 1, 0}, AHEAD = {0, 0, 1};
    struct Point { float x, y; };
    const auto seen = [=](Place its) {
        const Place up = UP, right = RIGHT;
        turned_about(its, &up, in<float>(self, ANGLE));
        turned_about(its, &right, ABOVE);
        return Point{kept((wide(self) * HALF - half) + ((Exact)its.x + MIDDLE_X) * half), kept(((Exact)its.y + MIDDLE_Y) * half)};
    };
    const auto line = [&](const Place &to, uint32_t colour) {
        const Rect all = {0, 0, kept(wide(self)), kept(high(self))};
        Point *const points = tell<Point *>(0x695e80, canvas, &all, 2u, &colour);
        points[0] = seen({0, 0, 0});
        points[1] = seen(to);
    };
    line(AHEAD, BLACK), line(UP, BLACK), line(RIGHT, BLACK);
    line({HALF, HALF, HALF}, WHITE);
}

// ---- 0x523a00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall riders_sit(uint8_t *self) {   // everybody in a car where their seat is, leaned as the car is
    g_repeats_zzzzzzm++;
    enum : uint32_t { ITS_CAR = 0x168, SEATS_MANY = 0x7b4, SHOWN_AT = 0x260, IS_SHOWN = 0x280, FIGURES = 0x310, FIGURES_MANY = 0x314, WHERE = 0x134, SWING = 0x414 };
    enum : uint32_t { LIST = 0x12f50e4, LIST_ROOM = 0x12f50e8, IS_MADE = 0x12f50ec, LIST_ENDS = 0xf15ab0, SEAT = 0x12f5300, FIGURE = 0x12f515c, STAGE = 0x134297c, STAGED = 0x80 };
    enum : uint32_t { DESIGN = 0x6f4, SEAT_AT = 0x94, SEAT_PLACE = 0xbc, SWINGS = 0x158, DOES = 0x190, HOW = 0x194, RIDES = 8, POSE = 0x50, IS_PUT = 0xc8, MANY = 9, LEANS = 0x120, OF_WATER = 0x13 };
    constexpr float NO_LEAN = -999.900024f, UPRIGHT = -0.5f, WIDER = 1.10000002f;
    tell(0x523910, self, 0u);
    if (!(at(IS_MADE) & 1)) {   // (one list for all of them, made the first time)
        at(IS_MADE) |= 1;
        at(LIST) = at(LIST_ROOM) = 0;
        ((void(__cdecl *)(uint32_t))0xddc870)(LIST_ENDS);
    }
    const auto ride = [self] { return of<uint8_t *>(0x560f80, other<CAR>(self, ITS_CAR)); };
    const auto kind_of = [](void *design) { return of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, design)); };
    const auto somebody = [](void *seat) { return of<uint8_t *>(0x4d1840, seat); };
    int32_t many = 0;
    ride();
    for (int32_t i = 0; i < in<int32_t>(self, SEATS_MANY); i++) {
        void *const place = tell<void *>(0x518300, self, i);
        void *const seat = place ? other<SEAT>(place, 0xc) : nullptr;
        uint8_t *const who = seat ? somebody(seat) : nullptr;
        if (!who || in(who, DOES) != RIDES || in(who, HOW) == ~0u) continue;
        const int32_t room = at<int32_t>(LIST_ROOM);
        if (many >= room) tell(0x50cbb0, (void *)LIST, room > 0 ? room * 2 : 32);
        at<void **>(LIST)[many++] = seat;
    }
    if (many <= 0) return;
    if (kind_of(in<void *>(ride(), DESIGN))[0] != OF_WATER) in(once_made(STAGE, 0xa5de40), STAGED)++;
    const uint32_t where = in(self, WHERE);
    uint32_t held = 0;
    for (int32_t i = in<int32_t>(self, FIGURES_MANY) - 1; i >= 0 && !held; i--) held = in(other<FIGURE>(in<void *>(self, FIGURES), i * sizeof(Reference)), 0x134);
    struct { Place its; uint32_t unused; } shown;
    *(Bits *)&shown.its = *(const Bits *)(self[IS_SHOWN] ? self + SHOWN_AT : nullptr);
    uint8_t *const design = in<uint8_t *>(ride(), DESIGN);
    if (kind_of(design)[1] >= 2 && in(design, SWINGS) == 2) {
        const Exact y = (Exact)shown.its.y * WIDER;
        shown.its = {kept((Exact)shown.its.x * WIDER), y < 0 ? 0.0f : kept(y), kept((Exact)shown.its.z * WIDER)};
    }
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const car = ride();
        Matrix pose;
        ask(car, SEAT_AT, &pose, in(at<void **>(LIST)[i], SEAT_PLACE));
        uint8_t *const who = somebody(at<void **>(LIST)[i]);
        in<Matrix>(who, POSE) = pose;
        ask(who, IS_PUT);
        void *const its = in<void *>(ride(), DESIGN);
        const uint32_t swings = kind_of(its)[1] >= 2 ? in(its, SWINGS) : 0;
        uint8_t *const swing = in<uint8_t *>(self, SWING);
        const bool is_leaned = swing[MANY] > 1 && in<float>(swing, LEANS) > NO_LEAN;
        if (swings == 2) {
            const float lean = -(is_leaned ? in<float>(swing, LEANS) : 0.0f);
            tell(0x7cfcc0, who, &shown, ride(), lean, 0u, where, held);
        } else tell(0x7cfbe0, who, &shown, -(is_leaned ? in<float>(swing, LEANS) : UPRIGHT), 0u, where, held);
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xadb3a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xcc, 0xb6, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZZZM::StreamGoesOn", 0xadb3a0, first_0xadb3a0, (&stream_goes_on), &g_repeats_zzzzzzm);
static const uint8_t first_0x56b690[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x5c, 0x84, 0xc0, 0x57};
REWRITE("RepeatsZZZZZZM::CarIsDriven", 0x56b690, first_0x56b690, (&car_is_driven), &g_repeats_zzzzzzm);
static const uint8_t first_0x4d56a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0xd9, 0x45};
REWRITE("RepeatsZZZZZZM::RidesAlong", 0x4d56a0, first_0x4d56a0, (&rides_along), &g_repeats_zzzzzzm);
static const uint8_t first_0x5cb500[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xfb, 0x51, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZZM::GroundDug", 0x5cb500, first_0x5cb500, (&ground_dug), &g_repeats_zzzzzzm);
static const uint8_t first_0x509c50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZM::SeatStatePut", 0x509c50, first_0x509c50, (&seat_state_put), &g_repeats_zzzzzzm);
static const uint8_t first_0xb180c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x42, 0x13, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZM::GoesToMate", 0xb180c0, first_0xb180c0, (&goes_to_mate), &g_repeats_zzzzzzm);
static const uint8_t first_0x5cd4f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZZZZZZM::PieceGoesOn", 0x5cd4f0, first_0x5cd4f0, (&piece_goes_on), &g_repeats_zzzzzzm);
static const uint8_t first_0xacfdb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZM::CompassDrawn", 0xacfdb0, first_0xacfdb0, (&compass_drawn), &g_repeats_zzzzzzm);
static const uint8_t first_0x523a00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x57, 0x33, 0xff};
REWRITE("RepeatsZZZZZZM::RidersSit", 0x523a00, first_0x523a00, (&riders_sit), &g_repeats_zzzzzzm);
