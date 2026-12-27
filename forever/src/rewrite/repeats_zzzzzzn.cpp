// Where a ride's own camera goes, where a group goes next, a track's end carried on, a camera that hangs behind, lines that show how a car goes, a show's end,
// a figure dropped (tested by tools/equiv/tests/repeats_zzzzzzn.inc).
#include "ways_there.h"

namespace {

volatile long g_repeats_zzzzzzn;

int32_t whole_part(Exact v) {   // as the FPU rounds; of a large one what is left in a word
    int64_t its;
    __asm__ volatile("fistpll %0" : "=m"(its) : "t"(v) : "st");
    return (int32_t)its;
}
constexpr uint32_t WHO = 0x13ce968;
const Place &UP = *(const Place *)0x10f2ea0, &RIGHT = *(const Place *)0x10f2e90, &AHEAD = *(const Place *)0x10f2eb0;   // (as the game keeps them)
void line_drawn(const void *from, const void *to, uint32_t one, uint32_t other) { tell(0x481620, called<void *>(0x481560), from, to, one, other); }
Place passed(const Place &from) {   // x as it is, the others through the FPU
    Place its;
    *(uint32_t *)&its.x = *(const uint32_t *)&from.x;
    its.y = kept(from.y), its.z = kept(from.z);
    return its;
}

// ---- 0x588260 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall view_goes_round(uint8_t *self, uint8_t *view, float seconds) {   // from one of its four places to the next
    g_repeats_zzzzzzn++;
    enum : uint32_t { ITS_PIECE = 0x1d4, DESIGN = 0x94, POSE = 0xf0 };
    enum View : uint32_t { TURN = 0x70, PLACE = 0xa0, KIND = 0xb4, LAST = 0xb8, STARTS = 0xbc, WHICH = 0xf0, STATE = 0xf4, SHOWS = 0xf8 };
    enum : uint32_t { STANDS, MOVES, IS_OVER, PLACES = 4 };
    const auto design = [self] { return design_of(piece_of(self, ITS_PIECE)); };
    uint8_t *const its = design();
    uint32_t room[16];
    const Matrix &pose = *tell<const Matrix *>(0x585870, self, room, in(view, WHICH));
    uint32_t place_room[4];
    const Place &at = *tell<const Place *>(0x585920, self, place_room, in(view, STATE));
    const float x = kept((((Exact)pose[4] * at.y + (Exact)pose[8] * at.z) + (Exact)at.x * pose[0]) + pose[12]);
    const float y = kept((((Exact)pose[5] * at.y + (Exact)pose[1] * at.x) + (Exact)pose[9] * at.z) + pose[13]);
    const Exact exact_z = (((Exact)pose[6] * at.y + (Exact)pose[2] * at.x) + (Exact)pose[10] * at.z) + pose[14];
    const float z = kept(exact_z);
    const Matrix &whole = in<Matrix>(its, POSE);
    const Exact to_z = ((exact_z * whole[10] + (Exact)y * whole[6]) + (Exact)x * whole[2]) + whole[14];
    const Exact to_y = (((Exact)z * whole[9] + (Exact)y * whole[5]) + (Exact)x * whole[1]) + whole[13];
    const Exact to_x = (((Exact)z * whole[8] + (Exact)y * whole[4]) + (Exact)x * whole[0]) + whole[12];
    const Place to = {kept(to_x), kept(to_y), kept(to_z)};
    const auto next = [view] {
        const int32_t which = in<int32_t>(view, WHICH) + 1;
        in(view, WHICH) = which < (int32_t)PLACES ? which : 0;
    };
    if (tell<uint8_t>(0x4d1c30, view, seconds, &to)) {
        const uint32_t kind = in(view, KIND), state = in(view, STATE);
        if (kind == 1 || kind == 5) {   // those go round for ever
            if (state == STANDS) {
                const uint32_t starts = in(view, STARTS);
                in(view, SHOWS) = 0;
                if (tell<uint8_t>(0x586880, self, starts)) return 1;
            } else if (state == MOVES) {
                const uint32_t starts = in(view, STARTS);
                const bool is_there = in(view, WHICH) == starts;
                in(view, SHOWS) = 1;
                if (!is_there) next();
                else if (tell<uint8_t>(0x586750, self, starts)) in(view, SHOWS) = 0, in(view, STATE) = STANDS;
            } else if (state == IS_OVER) in(view, SHOWS) = 2, in(view, STATE) = MOVES;
        } else if (state == STANDS) {
            if (tell<uint8_t>(0x586750, self, in(view, STARTS))) in(view, SHOWS) = 0, in(view, STATE) = MOVES;
        } else if (state == MOVES) {
            if (!in(view, SHOWS)) {
                tell(0x586880, self, in(view, STARTS));
                in(view, SHOWS) = 1;
            }
            if (in(view, WHICH) == in(view, LAST)) in(view, SHOWS) = 2, in(view, STATE) = IS_OVER;
            else next();
        } else if (state == IS_OVER) {
            in(view, SHOWS) = 2;
            return 1;
        }
    }
    if (in(view, SHOWS) != 1) return 0;
    Place &stands = in<Place>(view, PLACE);   // it looks at the middle from as far off as it should
    const Place &middle = in<Place>(design(), POSE + 0x30);
    Place way = {kept((Exact)stands.x - middle.x), kept((Exact)stands.y - middle.y), kept((Exact)stands.z - middle.z)};
    const Exact length = root(((Exact)way.x * way.x + (Exact)way.z * way.z) + (Exact)way.y * way.y);
    if (!(length > 0)) return 0;
    const Exact by = 1.0f / length;
    way = {kept(way.x * by), kept(way.y * by), kept(way.z * by)};
    const Exact reach = of<Exact>(0x5859f0, self);
    const Place off = {kept(way.x * reach), kept(way.y * reach), kept(way.z * reach)};
    const Place &again = in<Place>(design(), POSE + 0x30);
    stands = {kept((Exact)again.x + off.x), kept((Exact)again.y + off.y), kept((Exact)again.z + off.z)};
    const Exact none = (Exact)way.y * 0.0f;
    in<Place>(view, TURN) = way;
    in<Place>(view, TURN + 0x10) = {0, 1, 0};
    in<Place>(view, TURN + 0x20) = {kept(none - way.z), kept((Exact)way.z * 0.0f - (Exact)way.x * 0.0f), kept(way.x - none)};
    return 0;
}

// ---- 0x777990 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall group_goes_on(uint8_t *self, float seconds) {   // to the square that it goes to next, if there is one
    g_repeats_zzzzzzn++;
    enum : uint32_t { GUEST = 0x130654c, SHOP = 0x12f4c64, MANY = 0x48, FIRST = 0x50, ALL = 0x60, EACH = 0x14, DOES = 0x7c, SINCE = 0x80, WITH = 0x84, TO = 0x98, PART = 0xac, ITS_SHOP = 0x1a4, SHOP_OBJECT = 0x1b8, ITS_PART = 0x1c0 };
    enum : uint32_t { PLACE = 0x80, GOES_BY = 0x110, GUESTS_SHOP = 0x55c, IS_LEADER = 0x1d0, LEADER_X = 0x1d4, LEADER_Z = 0x1d8, SHOP_KIND = 0x70, SHOP_HOW = 0xe4, WAITS = 0xb, WALKS = 0x10 };
    enum : uint32_t { FOUND = 0x130692c, FOUND_MANY = 0x1306932, LOOKS = 0xf6d378 };
    constexpr float NEAR_IT = 2;
    uint8_t *const ground = grid_known();
    void *const map = called<void *>(0x40a010);
    uint8_t *const first = in(self, MANY) ? part_of(self + FIRST, GUEST) : nullptr;
    const Place place = passed(in<Place>(first, PLACE));
    float height;
    const void *const square = tell<const void *>(0x71b370, map, &place, &height);
    const auto shop = [self] { return reference(self, ITS_SHOP).its<SHOP>(); };
    const auto guest = [self](int32_t i) { return part_of(in<uint8_t *>(self, ALL) + i * EACH + 4, GUEST); };
    const auto let_shop_go = [self] {
        reference(self, ITS_SHOP).let_go();
        in(self, ITS_PART) = 0;
    };
    const auto goes_to = [&](const void *to) -> uint8_t {
        in(self, DOES) = WALKS, in(self, SINCE) = 0;
        forget(self + WITH);
        uint8_t *const handle = in<uint8_t *>(self, FIRST);
        in(handle, 8)++;
        refer(self + WITH, handle);
        refers_to(self + TO, (void *)to);
        return 1;
    };
    if (!square) {   // off the paths: the nearest
        Cell cell;
        tell(0x8bcc90, grid_known(), place.x, place.z, &cell.x, &cell.z);
        struct { uint32_t looks, unknown04[3]; Place from; uint32_t unknown1c; const void *found; uint8_t is_any; uint32_t none, unknown2c; } looked;
        looked.looks = LOOKS, looked.from = place, looked.found = nullptr, looked.is_any = 1, looked.none = 0;
        const uint32_t way = any() & 3;
        tell(0x7e8100, called<void *>(0x4becf0), &cell, 0u, way, &looked, 1.0f, 0.5f, 40u, 0u);
        if (looked.found) return goes_to(looked.found);
    } else if (shop()) {
        const auto how = [&](uint32_t bit) { return in(shop(), SHOP_HOW) >> bit & 1; };
        if (in(shop(), SHOP_KIND) == 2 && !how(2) && !how(4)) {
            const void *const to = ask<const void *>(shop(), 0x68, in(self, ITS_PART));
            if (to == square) {   // they are there
                in(self, DOES) = WAITS;
                refers_to(self + WITH, first);
                shop();
                refers_to(self + TO, in<void *>(self, SHOP_OBJECT));
                in(self, PART) = in(self, ITS_PART);
                for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
                    void *const its = reference(tell<void *>(0x773710, self, i), GUESTS_SHOP).its<SHOP>();
                    if (its == shop()) reference(tell<void *>(0x773710, self, i), GUESTS_SHOP).let_go();
                }
                let_shop_go();
                return 1;
            }
            if (to) return goes_to(to);
        } else {
            for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
                void *const its = reference(guest(i), GUESTS_SHOP).its<SHOP>();
                if (its == shop()) reference(guest(i), GUESTS_SHOP).let_go();
            }
            let_shop_go();
        }
    }
    if (square && __builtin_fabsl((Exact)height - place.y) < NEAR_IT) {
        int32_t steps = whole_part((Exact)seconds / in<float>(ground, WIDE));
        if (steps < 10) steps = 10;
        const uint8_t by = ((uint8_t(__stdcall *)(uint32_t))0x7c3080)(in(first, GOES_BY));
        if (tell<uint8_t>(0x7e6950, called<void *>(0x4becf0), (void *)FOUND, 0u, 0u, square, (uint32_t)by, steps, 1u, 1.0f, 4.0f, 1u)) {
            const void *const to = tell<const void *>(0x71b370, map, at<uint8_t *>(FOUND) + at<int16_t>(FOUND_MANY) * 0x10 - 0x10, 0u);
            if (to) return goes_to(to);
        }
    }
    float all_x = 0, all_z = 0, many = 0;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const its = guest(i);
        if (!(in<float>(its, IS_LEADER) >= 1.0f)) continue;
        all_x = kept((Exact)all_x + in<float>(its, LEADER_X));
        all_z = kept((Exact)all_z + in<float>(its, LEADER_Z));
        many = kept((Exact)many + 1.0f);
    }
    float way_x = 0, way_z = 0;
    if (many > 0) {
        const Exact by = 1.0f / (Exact)many;
        ((void(__fastcall *)(void *, float *, float, float, float *))0x7c3370)(ground, &way_x, kept(all_x * by * by), kept(all_z * by * by), &way_z);
    }
    struct { uint8_t x, z; } least, most;
    const auto cell = [&](float by, auto &to) {
        const float z = kept(((Exact)way_z + by) * seconds + place.z), x = kept(((Exact)way_x + by) * seconds + place.x);
        tell(0x8bcc90, ground, x, z, &to.x, &to.z);
    };
    cell(-1, least);
    cell(1, most);
    const void *const to = tell<const void *>(0x71ef40, map, (uint32_t)least.x, (uint32_t)least.z, (uint32_t)most.x, (uint32_t)most.z, 1u);
    return to ? goes_to(to) : 0;
}

// ---- 0x4f7140 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall track_pointed_at(uint8_t *self, void *thing, const Place *place) {   // a piece that has a free end is what the next is built on
    g_repeats_zzzzzzn++;
    enum : uint32_t { WHOLE = 0x134, OTHER_PIECE = 0x12f561c, INSIDE = 8, DOES = 0x10, SHAPE = 0x14, ITS_RIDE = 0x498, MARKS = 0x49c, TRACK = 0x4a0, FROM = 0x4d8, SHOWN = 0x4e0, ON = 0x52c, IS_END = 0x534 };
    enum : uint32_t { IS_WHOLE = 0xd4, IS_ONE_ONLY = 0x248, DESIGN = 0x6f4, IS_JOINED = 0xe8, CHOOSES = 3, IS_BUSY = 5, GOES_ON = 4 };
    uint8_t *const whole = self - WHOLE;
    uint8_t *const other_kind = thing ? part_in(thing, OTHER_PIECE) : nullptr;
    void *const pointed = other_kind ? of<void *>(0x4f0020, other_kind) : thing ? part_in(thing, PIECE) : nullptr;
    tell(0x4edf70, whole, pointed, 0u);
    uint8_t *&on = in<uint8_t *>(self, ON);
    if (in(self, DOES) == IS_BUSY && on && on[IS_WHOLE]) return;
    if (in(self, SHOWN)) tell(0x4f6200, whole, 0u);
    if (!on || !in(self, MARKS) || !in(self, TRACK)) return;
    float room[2][4];
    const Place &back = *(const Place *)room[0], &front = *(const Place *)room[1];
    tell(0x5beb30, on, room[0], 1u);
    tell(0x5beb30, on, room[1], 0u);
    const Exact ax = (Exact)back.x - place->x, ay = (Exact)back.y - place->y, az = (Exact)back.z - place->z;
    const float bx = kept((Exact)front.x - place->x), by = kept((Exact)front.y - place->y), bz = kept((Exact)front.z - place->z);
    const Exact to_back = root((ax * ax + az * az) + ay * ay), to_front = root(((Exact)bx * bx + (Exact)bz * bz) + (Exact)by * by);
    const uint8_t is_end = to_front >= to_back;
    uint8_t &was_end = self[IS_END];
    const auto track = [self] { return in<void *>(self, TRACK); };
    if (in<uint8_t *>(self, SHAPE)[IS_ONE_ONLY]) {
        if (in(self, DOES) != CHOOSES) return;
        uint8_t *its = on;
        if (piece_before(on) && piece_after(on)) {   // one with a free end is looked for
            its = of<uint8_t *>(0x5c6e30, on);
            if (!its || (piece_before(its) && piece_after(its))) return;
        }
        if (!its) return;
        void *const one = track();
        if (of<void *>(0x5bffe0, its) == one && !(of<void *>(0x5d4fd0, one) == its && was_end))
            if (of<void *>(0x5d5030, track()) != its || was_end) return;
        tell(0x4f4b70, whole, its, (uint32_t)!is_end);
        return;
    }
    const auto marked = [&] { tell(0x59da80, in<void *>(self, MARKS), whole ? self + INSIDE : nullptr); };
    const auto nothing_on = [&] {
        on = nullptr;
        tell(0x8bc450, grid_known(), 0u);
    };
    in(self, FROM) = 0;
    if (of<void *>(0x5bffe0, on) != track()) {
        in<void *>(self, TRACK) = of<void *>(0x5bffe0, on);
        marked();
    }
    bool goes_on = false;
    if (in(self, DOES) == IS_BUSY || !in(in<void *>(in<void *>(self, ITS_RIDE), DESIGN), IS_JOINED)) nothing_on();
    else if (!piece_before(on) && !piece_after(on)) {
        nothing_on();
        was_end = is_end;
    } else if (!piece_before(on)) {
        nothing_on();
        if (!was_end) marked();
        was_end = 1;
    } else if (!piece_after(on)) {
        nothing_on();
        if (was_end) marked();
        was_end = 0;
    } else {
        goes_on = true;
        was_end = is_end;
    }
    tell(0x4f3cf0, whole, goes_on ? (uint32_t)GOES_ON : (uint32_t)CHOOSES);
    if (goes_on) of(0x5dfe40, track());
    tell(0x4f5530, whole, 0u, 0u, 1u, 0u);
}

// ---- 0x98ed30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall camera_hangs(uint8_t *self, const float *seconds) {   // after what it looks at: turned with it, or pulled along
    g_repeats_zzzzzzn++;
    enum : uint32_t { SHOWN = 0x1341354, ALSO = 4, INSIDE = 8, SHOWS = 0x20, TURNS = 0x28, TURNED = 0x2c, ITS_SHOWN = 0x3c, CAMERA = 0x5c, IS_KEPT = 0x211, IS_TURNED = 0x212, STANDS = 0x21c, LEANS = 0x22c, PLACE = 0x23c, WAY = 0x24c, LEFT = 0x25c, LOWEST = 0x134, IS_GOING = 0xfc };
    constexpr float HARDLY = 9.99999968e-21f, LITTLE = 1.17549435e-38f, FARTHER = 0.00100000005f, PULLS = 5, LASTS = 10;
    const auto shown = [self] { return reference(self, ITS_SHOWN).its<SHOWN>(); };
    const auto ended = [self] {
        deleted(in<void *>(self, SHOWS));
        in(self, SHOWS) = 0;
        deleted(self - ALSO);
    };
    if (!shown()) {
        if (self[IS_KEPT]) return;
        ask(self + INSIDE, 0x20);
        if (void *const next = ((void *(__fastcall *)(uint32_t))0x98aec0)(0)) tell(0x98e9a0, self - ALSO, next, 1u);
        else ended();
        return;
    }
    const Bits stands = in<Bits>(self, STANDS);
    Turn turn = UNTURNED;
    if (self[IS_TURNED]) {
        const float by = in<float>(self, TURNS);
        tell(0xbedd30, &turn, -in<float>(self, TURNED));
        turn.counted();
        const Exact lean = ((Exact)by + in<float>(self, LEANS)) / ((Exact)1 + LITTLE), exact_z = lean * 0.0f;
        const float none = kept(exact_z), aside = kept(lean);
        const Exact exact_angle = root(((Exact)none * none + exact_z * exact_z) + (Exact)aside * aside);
        const float angle = kept(exact_angle);
        if (exact_angle > HARDLY) {
            const Exact part = 1.0f / (Exact)angle;
            const Place axis = {kept(none * part), kept(aside * part), kept(exact_z * part)};
            const float its_sine = kept(sine(angle)), its_cosine = kept(cosine(angle));
            for (auto &row : turn.rows) tell(0xbfb1c0, row, &axis, its_sine, its_cosine);
        }
        turn.counted();
    } else {
        uint32_t room[4] = {0, 0, 0, NO_NUMBER};
        Place &there = *(Place *)room;
        tell(0x98e350, shown(), room);
        const Exact slows = root((Exact)0.80000001192092896);
        const float time = *seconds;
        Place &place = in<Place>(self, PLACE), &way = in<Place>(self, WAY);
        const Exact ex = (Exact)there.x - place.x, ey = (Exact)there.y - place.y, ez = (Exact)there.z - place.z;
        const float share = kept(1.0f - 1.0f / (((ex * ex + ez * ez) + ey * ey) * FARTHER + 1.0f));
        const float slow_x = kept(slows * way.x), slow_y = kept(slows * way.y);
        const Exact slow_z = slows * way.z;
        const float off_y = kept(ey), off_z = kept(ez), pull_z = kept((Exact)off_z * share), pull_x = kept(ex * share);
        const float gain_x = kept((Exact)pull_x - slow_x), gain_z = kept((Exact)pull_z - slow_z);
        const Exact gain_y = (Exact)off_y * share - slow_y;
        const float more_x = kept((Exact)kept((Exact)gain_x * PULLS) * time), more_y = kept(gain_y * PULLS * time);
        const Exact more_z = (Exact)gain_z * PULLS * time;
        way.x = kept((Exact)more_x + way.x), way.y = kept((Exact)more_y + way.y), way.z = kept(more_z + way.z);
        const float again = *seconds;
        const Exact to_x = (Exact)again * way.x;
        const float to_y = kept((Exact)again * way.y), to_z = kept((Exact)again * way.z);
        place.x = kept(to_x + place.x), place.y = kept((Exact)to_y + place.y), place.z = kept((Exact)to_z + place.z);
        *(Bits *)room = (const Bits &)place;
        if (there.y < in<float>(shown(), LOWEST)) room[1] = in(shown(), LOWEST);
        const Place &from = in<Place>(self, STANDS);
        const Place up = {0, 1, 0}, ahead = {kept((Exact)there.x - from.x), kept((Exact)there.y - from.y), kept((Exact)there.z - from.z)};
        turn.square(&ahead, &up);
        turn.times = 0;
    }
    camera_put(self + CAMERA, stands);
    camera_turned(self + CAMERA, turn);
    float &left = in<float>(self, LEFT);
    if (shown()[IS_GOING]) {
        left = LASTS;
        return;
    }
    if (!(left >= 0)) return;
    const Exact still = (Exact)left - *seconds;
    left = kept(still);
    if (still < 0) ended();
}

// ---- 0x5725d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_lines_drawn(uint8_t *self, uint32_t) {   // for those who made the game: where it has been, its riders, the way ahead, which way it is up
    g_repeats_zzzzzzn++;
    enum : uint32_t { SHOWS = 0x12f54c0, SHOWS_WAY = 0x12f5385, SHOWS_TURN = 0x12f5384, REACH = 0x10ee8ec, SHOWS_ALL = 3, NOW = 0xffffffff, PAST = 0xffffff00 };
    enum : uint32_t { ALONG = 0x68, ITS_PIECE = 0x80, RIDERS = 0xc0, RIDERS_MANY = 0xc4, ITS_LINE = 0xd8, WHEELS_MANY = 0x11c, POINTS = 0x18c, POINTS_MANY = 0x192, POINTS_NOW = 0x194, LOOKS = 0x29c, LOOK = 0xb0, OTHER_LOOK = 0xb4 };
    constexpr float HALF = 0.5f, LONG = 10, NEXT = 0.200000003f;
    if (at(SHOWS) == SHOWS_ALL)
        for (int32_t i = 0; i < in<int16_t>(self, POINTS_MANY); i++) {
            const Place &point = in<Place *>(self, POINTS)[0], &its = *(const Place *)((const uint8_t *)&point + i * 0x10);
            const bool is_now = i == in<int16_t>(self, POINTS_NOW);
            Place from, to;
            from.x = kept(its.x), *(uint32_t *)&from.y = *(const uint32_t *)&its.y, from.z = kept(its.z);
            to = {from.x, kept((Exact)from.y + (is_now ? 20.0f : 10.0f)), from.z};
            const uint32_t colour = is_now ? NOW : PAST;
            line_drawn(&from, &to, colour, colour);
        }
    if (at(SHOWS) && in<int32_t>(self, RIDERS_MANY) > 0) {
        Matrix pose;
        tell(0x4cc210, other<RIDER>(in<void *>(self, RIDERS), 0), &pose);
        const auto drawn = [&](uint32_t at, uint32_t colour) {
            if (void *const look = in<void *>(in<void *>(self, LOOKS), at)) ((void(__fastcall *)(void *, const Matrix *, uint32_t))0x5d2ab0)(look, &pose, colour);
        };
        drawn(LOOK, NOW);
        drawn(OTHER_LOOK, PAST);
    }
    if (at<uint8_t>(SHOWS_WAY)) {
        float along = kept((Exact)at<float>(REACH) + in<float>(self, ALONG)), steep;
        if (tell<uint8_t>(0x5dbcd0, other<LINE>(self, ITS_LINE), &along)) {
            void *const its = other<PIECE>(self, ITS_PIECE);
            const float there = along;
            if (void *const piece = tell<void *>(0x5d9e80, of<void *>(0x564420, self), there, its, 0u, 0u, 0u)) {
                const Exact exact_part = tell<Exact>(0x5c6610, piece, along, &steep);
                const float part = kept(exact_part);
                struct { Place its; uint32_t none; } from;
                from.none = NO_NUMBER;
                Turn turn = UNTURNED;
                if (exact_part >= 0 && tell<uint8_t>(0x5da220, other<LINE>(self, ITS_LINE), part, piece, &from, &turn, 0u, HALF, 0u, 0u, 0u, 0u, 0u)) {
                    uint32_t room[4], other_room[4];
                    const uint32_t white = *tell<const uint32_t *>(0x402c40, room, 1.0f, 1.0f, 1.0f, 1.0f), pink = *tell<const uint32_t *>(0x402c40, other_room, 1.0f, 0u, 1.0f, 1.0f);
                    const Place &way = turn.row(2);
                    const Exact x = (Exact)way.x * steep, y = (Exact)way.y * steep;
                    const float z = kept((Exact)way.z * steep);
                    const Place to = {kept(from.its.x - x), kept(from.its.y - y), kept((Exact)from.its.z - z)};
                    line_drawn(&from.its, &to, pink, white);
                }
            }
        }
    }
    if (!at<uint8_t>(SHOWS_TURN) || !tell<void *>(0x569dc0, self, 0u)) return;
    uint8_t *const wheel = tell<uint8_t *>(0x569dc0, self, 0u);
    if (!wheel[0xc0] || (uintptr_t)wheel + 0x20 == 0) return;
    const Place &middle = in<Place>(wheel, 0x20);
    const float up_z = kept((Exact)UP.z * LONG);
    Place top = {kept((Exact)UP.x * LONG + middle.x), kept((Exact)UP.y * LONG + middle.y), kept((Exact)up_z + middle.z)};
    line_drawn(&middle, &top, NOW, NOW);
    for (int32_t i = 0; i < in<int32_t>(self, WHEELS_MANY); i++) {
        const Place *const axes[] = {&RIGHT, &AHEAD};
        for (const Place *const axis : axes) {
            const float x = kept((Exact)axis->x * HALF);
            const Exact y = (Exact)axis->y * HALF, z = (Exact)axis->z * HALF;
            const float less_z = kept(z);
            const Place to = {kept((Exact)x + top.x), kept(y + top.y), kept(z + top.z)}, from = {kept((Exact)top.x - x), kept(top.y - y), kept((Exact)top.z - less_z)};
            line_drawn(&from, &to, NOW, NOW);
        }
        const float down_z = kept((Exact)UP.z * NEXT);
        top = {kept(top.x - (Exact)UP.x * NEXT), kept(top.y - (Exact)UP.y * NEXT), kept((Exact)top.z - down_z)};
    }
}

// ---- 0xb02a00 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Quaternion { float x, y, z, w; };
Turn turn_of(const Quaternion &q) {   // made square
    const Exact two_x = (Exact)q.x + q.x, wx = two_x * q.w;
    const float xx = kept(q.x * two_x), xz = kept(q.z * two_x);
    const Exact two_y = (Exact)q.y + q.y;
    const float xy = kept(q.x * two_y), yy = kept(q.y * two_y), wy = kept(q.w * two_y);
    const Exact two_z = (Exact)q.z + q.z;
    const float yz = kept(q.y * two_z), zz = kept(q.z * two_z), wz = kept(q.w * two_z);
    const Exact but_x = (Exact)1 - xx;
    Turn turn = UNTURNED;
    *(Place *)turn.rows[0] = {kept(((Exact)1 - yy) - zz), kept((Exact)wz + xy), kept((Exact)xz - wy)};
    *(Place *)turn.rows[1] = {kept((Exact)xy - wz), kept(but_x - zz), kept(yz + wx)};
    *(Place *)turn.rows[2] = {kept((Exact)wy + xz), kept(yz - wx), kept(but_x - yy)};
    turn.square(turn.rows[2], turn.rows[1]);
    turn.times = 0;
    return turn;
}
void __thiscall camera_goes_over(uint8_t *self, float seconds) {   // to somebody else, in a second and a half
    g_repeats_zzzzzzn++;
    enum : uint32_t { SHOWS = 0x2c, CAMERA = 0x50, HOW = 0x204, SHOWN = 0x20c, IS_GOING = 0x2e0, NEXT = 0x2e4, SHARE = 0x300, TIME = 0x304, FROM = 0x310, TO = 0x320, PATH = 0x330, GROUND = 0x7c, START = 0x13d29c0 };
    constexpr float PER_SECOND = 0.666666687f, HALFWAY = 0.75f, BEFORE = 0.100000001f, ABOVE = 20;
    const auto next = [self] { return other<WHO>(self, NEXT); };
    if (!next()) {
        self[IS_GOING] = 0;
        return;
    }
    const Exact time = (Exact)seconds + in<float>(self, TIME);
    in<float>(self, TIME) = kept(time);
    const float part = kept((Exact)PER_SECOND * time);
    float &share = in<float>(self, SHARE);
    if (time < HALFWAY) {
        const Exact its = (Exact)part * part;
        share = kept(its + its);
    } else {
        const Exact left = (Exact)part - 1.0f, its = left * left;
        share = kept(1.0f - (its + its));
    }
    struct { Place its; uint32_t none; } to;
    to.none = NO_NUMBER;
    float unused;
    tell(0xb01420, self, next(), in(self, HOW), &unused, &to);
    Quaternion turned;
    ((void(__fastcall *)(Quaternion *, const void *, const void *, float))0xc2f650)(&turned, self + FROM, self + TO, share);
    Place place = at<Place>(START), after = place, before = place;
    const auto along = [&](float by, Place &its) { ((void(__fastcall *)(void *, const void *, float, void *))0xb47a30)(self + PATH, &to, by, &its); };
    along(share, place);
    const auto start = [&](Place &its) { *(Bits *)&its = at<Bits>(START); };
    start(after), start(before);
    float later = kept((Exact)share + BEFORE);
    later = later > 1 ? 1.0f : later;
    float sooner = kept((Exact)share - BEFORE);
    sooner = sooner >= 0 ? sooner : 0.0f;
    along(later, after);
    along(sooner, before);
    void *const ground = in<void *>(called<void *>(0x40a090), GROUND);
    struct { uint32_t its[3], none; } slope;
    slope.none = NO_NUMBER;
    const auto lowest_at = [&](const Place &its) { return tell<Exact>(0x8f6760, ground, its.x, its.z, &slope) + ABOVE; };
    const float one = kept(lowest_at(after)), other_one = kept(lowest_at(place));
    const Exact last = lowest_at(before);
    if (last > place.y) place.y = kept(last);
    if (other_one > place.y) place.y = other_one;
    if (one > place.y) place.y = one;
    camera_put(self + CAMERA, (const Bits &)place);
    camera_turned(self + CAMERA, turn_of(turned));
    const Turn again = turn_of(turned);
    tell(0xb015e0, self, &place, &again);
    if (!(in<float>(self, TIME) >= 1.4990000000000001)) return;
    self[IS_GOING] = 0;
    tell(0x44e540, self + SHOWN, self + NEXT);
    reference(self, NEXT).let_go();
    in(self, SHOWS) = in(self, SHOWS + 4) = 0;
}

// ---- 0x44fc80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall figure_put(uint8_t *self) {   // over somebody, turned to them, with a string from it to them; gone when it is nowhere
    g_repeats_zzzzzzn++;
    enum : uint32_t { ITS_WHO = 0x48, STRING = 0x80, STRING_TIMES = 0x9c, PLACE = 0xa0, TURN = 0xb0, OTHER_TURN = 0xf0, IS_PUT = 0x150, SHOWN = 0x1a4, STRINGS = 0x1103b50 };
    constexpr float FARTHEST = 200000000, ASIDE = 200, NEARER = 100, ABOVE = 15, HEAD = 4, THIRD = 0.333333343f;
    enum : uint32_t { EIGHTH = 0x3f490fd8, HALF_TURN = 0x40490fd8 };   // (a little less than they should be)
    Place &place = in<Place>(self, PLACE);
    if (!(((Exact)place.x * place.x + (Exact)place.y * place.y) + (Exact)place.z * place.z < FARTHEST)) return deleted(self);
    uint8_t *&shown = in<uint8_t *>(self, SHOWN);
    if (!shown)
        if (void *const kind = of<void *>(0x44e930, self)) {
            void *const made = made_new(0x190, 0x86d3a0, kind, 11u, 0u, 0u, 1u, 0u, 0u);
            shown = (uint8_t *)made;
            tell(0x869890, made, 0u, 1u);
            const Matrix pose = placed_at(in<Turn>(self, TURN), &place);
            tell(0x869400, shown, &pose);
            if (!(shown[0x14] & 1)) tell(0x861050, shown, 1u);
        }
    if (in(self, IS_PUT)) return;
    Turn &turn = in<Turn>(self, TURN);
    const auto rows_of = [](Turn &to, const Turn &from) {
        for (uint32_t r = 0; r < 3; r++) *(Bits *)to.rows[r] = *(const Bits *)from.rows[r];
        to.times = from.times;
    };
    rows_of(turn, UNTURNED);
    const float size = kept(of<Exact>(0x44ea10, self));
    uint8_t *const grid = grid_there();
    float room[2], high;
    ask(grid, 0x3c, room, &high);
    if (high < 0) high = 0;
    const Exact front = in<float>(grid, FRONT), left = in<float>(grid, LEFT), over = ((Exact)high + size) + ABOVE;
    place = {kept(left - ASIDE), kept(over), kept(front - NEARER)};
    if (other<WHO>(self, ITS_WHO)) {
        const Matrix &its = *of<const Matrix *>(0xb448b0, other<WHO>(self, ITS_WHO));
        struct { Place its; uint32_t none; } head;
        const float head_y = kept((Exact)place.y - HEAD);
        Turn pose = UNTURNED;
        for (uint32_t r = 0; r < 3; r++) *(Bits *)pose.rows[r] = *(const Bits *)&its.all[r * 4];
        head.its = {0, head_y, 0};
        *(uint32_t *)&head.its.x = its.all[12], *(uint32_t *)&head.its.z = its.all[14];
        const Exact dz = (Exact)place.z - head.its.z;
        const float dy = kept((Exact)place.y - head_y), dx = kept((Exact)place.x - head.its.x);
        const Exact exact_length = root(((Exact)dx * dx + (Exact)dy * dy) + dz * dz);
        const float length = kept(exact_length);
        Place way = {dx, dy, 1};
        if (exact_length != 0) {
            const Exact by = 1.0f / exact_length;
            way = {kept(dx * by), kept(dy * by), kept(dz * by)};
        }
        tell(0xbfb0b0, &way, &UP, (uint32_t)EIGHTH);
        const auto crossed = [](float a, float b, float c, float d) { return kept((Exact)a * b - (Exact)c * d); };
        const Place aside = {crossed(way.z, UP.y, way.y, UP.z), crossed(way.x, UP.z, way.z, UP.x), crossed(way.y, UP.x, way.x, UP.y)};
        const Place up = {crossed(way.y, aside.z, way.z, aside.y), crossed(way.z, aside.x, way.x, aside.z), crossed(way.x, aside.y, way.y, aside.x)};
        turn.square(&way, &up);
        turn.times = 0;
        in(self, STRING_TIMES) = 0;
        deleted(other<STRINGS>(self, STRING));
        void *const made = made_new(0x68, 0x424650, 0u, 0u, 0u);
        uint32_t reference_room[8];
        tell(0x44ec30, reference_room, made);
        tell(0x44e5c0, self + STRING, reference_room);
        of(0x40f730, reference_room);
        const Place &ahead = turn.row(2);
        const Place reach = {kept((Exact)length * ahead.x), kept((Exact)length * ahead.y), kept((Exact)length * ahead.z)};
        tell(0x4251c0, other<STRINGS>(self, STRING), &place, &reach);
        pose.square(pose.rows[2], pose.rows[1]);
        pose.times = 0;
        rows_of(in<Turn>(self, OTHER_TURN), pose);
        const Place &its_ahead = in<Turn>(self, OTHER_TURN).row(2);
        const float twice_z = kept((Exact)its_ahead.z + its_ahead.z);
        const Place reaches = {kept(((Exact)its_ahead.x + its_ahead.x) * length), 0, 0};
        const Exact y = ((Exact)its_ahead.y + its_ahead.y) * length, z = (Exact)twice_z * length;
        const Place its_reach = {kept((Exact)reaches.x * THIRD), kept(y * THIRD), kept(z * THIRD)};
        tell(0x4251c0, other<STRINGS>(self, STRING), &head.its, &its_reach);
    }
    Turn round = UNTURNED;
    rows_of(round, turn);
    tell(0xbeddc0, &round, (uint32_t)HALF_TURN);
    round.counted();
    const Matrix pose = placed_at(round, &place);
    tell(0x869400, shown, &pose);
    in(self, IS_PUT) = 1;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x588260[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x8b, 0xd9, 0x8a, 0x83};
REWRITE("RepeatsZZZZZZN::ViewGoesRound", 0x588260, first_0x588260, (&view_goes_round), &g_repeats_zzzzzzn);
static const uint8_t first_0x777990[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZN::GroupGoesOn", 0x777990, first_0x777990, (&group_goes_on), &g_repeats_zzzzzzn);
static const uint8_t first_0x4f7140[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0x75, 0x08};
REWRITE("RepeatsZZZZZZN::TrackPointedAt", 0x4f7140, first_0x4f7140, (&track_pointed_at), &g_repeats_zzzzzzn);
static const uint8_t first_0x98ed30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZN::CameraHangs", 0x98ed30, first_0x98ed30, (&camera_hangs), &g_repeats_zzzzzzn);
static const uint8_t first_0x5725d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x01, 0x00, 0x00, 0x83, 0x3d};
REWRITE("RepeatsZZZZZZN::CarLinesDrawn", 0x5725d0, first_0x5725d0, (&car_lines_drawn), &g_repeats_zzzzzzn);
static const uint8_t first_0xb02a00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x24, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZN::CameraGoesOver", 0xb02a00, first_0xb02a00, (&camera_goes_over), &g_repeats_zzzzzzn);
static const uint8_t first_0x44fc80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x52, 0xa5, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZN::FigurePut", 0x44fc80, first_0x44fc80, (&figure_put), &g_repeats_zzzzzzn);
