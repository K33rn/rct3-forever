// A picture in the middle of its window, where a rider looks, frames and rulers drawn, looks weighed, what falls off the track, one who puts things in order, who goes in at a door, gulls that glide, trains that are near, light that fades
// (tested by tools/equiv/tests/repeats_zzzzzzi.inc).
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzi;

// ---- 0x6a9600 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall tip_laid_out(uint8_t *self) {   // a box round what is written, it and its shadow in the middle of where it points to, inside the window
    g_repeats_zzzzzzi++;
    enum : uint32_t { TEXT = 0xd8, BOX = 0xdc, SHADOW = 0xe0, MIDDLE = 0xe4, TOP = 0xe8, IS_SMALL = 0xd8, WRITTEN = 0x20 };
    struct { float wide, high; } size;
    ask(child(self, TEXT), WRITTEN, &size);
    void *const text = child(self, TEXT);
    const bool is_small = in<uint8_t>(text, IS_SMALL) != 0;
    const float aside = is_small ? 7 : 10, down = is_small ? 10 : 18, more_wide = is_small ? 17 : 20, more_high = is_small ? 17 : 28;
    put(text, aside, down, (Exact)size.wide + aside, (Exact)size.high + down);
    {
        void *const box = child(self, BOX);
        const float left = in<float>(box, X0), top = in<float>(box, Y0);
        put(box, left, top, ((Exact)size.wide + more_wide) + left, ((Exact)size.high + top) + more_high);
    }
    void *const box = child(self, BOX);
    Exact x = in<float>(self, MIDDLE) - wide(box) * 0.5f;
    if (x < 0) x = 0;
    if (wide(self) < wide(box) + x) x = wide(self) - wide(box);
    float y = in<float>(self, TOP);
    if (y < 0) y = 0;
    if (high(self) < high(box) + y) y = kept(high(self) - high(box));
    put(box, x, y, wide(box) + x, high(box) + y);
    void *const shadow = child(self, SHADOW);
    const Exact left = in<float>(self, MIDDLE) - wide(shadow) * 0.5f;
    put(shadow, left, y, wide(shadow) + left, high(shadow) + y);
}

// ---- 0x52d5d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall sees_the_track_turn(uint8_t *self, uint32_t, const Place *eye, uint32_t, uint32_t, void *track, uint32_t, float ahead_by, void *train) {   // whether what comes is farther to the side than one looks, a bit ahead
    g_repeats_zzzzzzi++;
    enum : uint32_t { RIDES = 0x1c0, RIDER_REF = 0xc0, SEATED = 0x164, FAR_AHEAD = 0x768, CAR_OF = 0x414, CAR_SEATS = 9, CAR_FLAGS = 0x110, HAS_VIEW = 0x200, SIDE = 0x220, AHEAD = 0x230, UP = 0x240, WIDEST = 0x2a0 };
    enum : uint32_t { FLAGS = 0x18, IS_OVER = 8, IS_JOINED = 0x400000, JOINED_MANY = 0xe4, JOINED_HOW = 0x128, LINES = 0x1c, FIRST_COLOUR = ~0u, SECOND_COLOUR = 0xffffff00 };
    constexpr float NEXT_TO_NONE = 1e-20f;
    if (!self[RIDES]) return 0;
    uint8_t *const car = in<uint8_t *>(other<RIDER>(self, RIDER_REF), CAR_OF);
    if (car[CAR_SEATS] <= 1 || !(in(car, CAR_FLAGS) & HAS_VIEW)) return 0;
    if (in(self, SEATED) != 1 && in(self, SEATED) != 3) return 0;
    const uint32_t flags = in(train, FLAGS);
    if (flags & IS_OVER || (flags & IS_JOINED && in<int32_t>(train, JOINED_MANY) >= 2 && in(train, JOINED_HOW) >> 2 & 1)) return 0;
    float along = kept((Exact)ahead_by + in<float>(other<RIDER>(self, RIDER_REF), FAR_AHEAD));
    if (!tell<uint8_t>(0x5dbcd0, of<void *>(0x5c0040, track), &along)) return 0;
    struct { float x, y, z; uint32_t none; } first, second;
    first.none = second.none = NO_NUMBER;
    float more;
    if (!tell<uint8_t>(0x5da220, of<void *>(0x5c0040, track), along, track, 0u, 0u, &more, 0.5f, 0u, &first, 0u, &second, 0u)) return 0;
    Place to_first = {0, 0, 1};
    {
        const Exact x = (Exact)first.x - eye->x, z = (Exact)first.z - eye->z;
        const float y = kept((Exact)first.y - eye->y);
        const Exact length = root((z * z + (Exact)y * y) + x * x);
        if (length != 0) {
            const Exact scale = 1.0f / length;
            to_first = {kept(x * scale), kept((Exact)y * scale), kept(z * scale)};
        }
    }
    Exact x = (Exact)second.x - eye->x, y = 0, z = (Exact)second.z - eye->z;
    {
        const float up = kept((Exact)second.y - eye->y), kept_z = kept(z);
        const Exact length = root((z * kept_z + (Exact)up * up) + x * x);
        if (length == 0) x = 0, z = 1;
        else {
            const float scale = kept(1.0f / length);
            x *= scale, y = (Exact)up * scale, z = (Exact)kept_z * scale;
        }
    }
    const Place &side = in<Place>(self, SIDE), &back = in<Place>(self, AHEAD);
    const Place ahead = {kept(-(Exact)back.x), kept(-(Exact)back.y), kept(-(Exact)back.z)};
    const auto along_it = [](const Place &axis, Exact to_x, Exact to_y, Exact to_z) { return (axis.z * to_z + axis.y * to_y) + axis.x * to_x; };
    const float first_angle = kept(turned_from(along_it(side, to_first.x, to_first.y, to_first.z), along_it(ahead, to_first.x, to_first.y, to_first.z)));
    const float second_angle = kept(turned_from(along_it(side, x, y, z), along_it(ahead, x, y, z)));
    if (void *const lines = called<void *>(0x4e4670)) {
        const Exact length_exact = tell<Exact>(0x4e4a00, lines, (uint32_t)LINES);
        const float length = kept(length_exact);
        if (length_exact > 0) {
            const auto shown_at = [&](float angle, uint32_t colour) {
                Place way = ahead;
                if (!(__builtin_fabsl(angle) < NEXT_TO_NONE)) tell(0xbfb0b0, &way, self + UP, angle);
                const Place to = {kept((Exact)way.x * length + eye->x), kept((Exact)way.y * length + eye->y), kept((Exact)kept((Exact)way.z * length) + eye->z)};
                tell(0x481620, called<void *>(0x481560), eye, &to, colour, colour);
            };
            shown_at(first_angle, FIRST_COLOUR);
            shown_at(second_angle, SECOND_COLOUR);
        }
    }
    const float widest = in<float>(self, WIDEST);
    return widest < first_angle || widest > second_angle;
}

// ---- 0x9aa2d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
float *corners_of(void *drawer, void *window, uint32_t many, uint32_t colour) {   // over a window: {x, y} each to be filled in
    const Rect all = {0, 0, kept(wide(window)), kept(high(window))};
    return tell<float *>(0x695e80, drawer, &all, many, &colour);
}
void __fastcall framed_picture_drawn(uint8_t *self) {   // inside two lines all round
    g_repeats_zzzzzzi++;
    enum : uint32_t { COLOUR = 0xd0, PICTURE = 0xdc, ITS = 0x40 };
    constexpr float FRAME = 3;
    if (void *const picture = in<void *>(self, PICTURE)) {
        const Rect where = {FRAME, FRAME, kept(wide(self) - FRAME), kept(high(self) - FRAME)};
        tell(0x6950b0, called<void *>(0x402f70), &where, in(picture, ITS), 0u, 0u, 0u);
    }
    static constexpr float IN_BY[] = {0, 2};
    for (const float in_by : IN_BY) {
        float *const corners = corners_of(called<void *>(0x402f70), self, 5, in(self, COLOUR));
        const float right = kept(wide(self) - (in_by + 1)), bottom = kept(high(self) - (in_by + 1));
        const float all[] = {in_by, in_by, right, in_by, right, bottom, in_by, bottom, in_by, in_by};
        memcpy(corners, all, sizeof all);
    }
}

// ---- 0xac8ff0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ruler_drawn(uint8_t *self) {   // a line and a number every so often, a mark where it is now
    g_repeats_zzzzzzi++;
    enum : uint32_t { LASTS = 0xd4, NOW = 0xd8, FONT = 0x1301978, HOW = 0x12f9cc4, FORMAT = 0xf4cf9c, RED = 0xff0000ff, BLACK = 0xff000000 };
    constexpr float FIFTH = 0.200000003f, PART = 0.0833333358f;
    of(0x6ace50, self);
    const float across = kept(wide(self)), fifth = kept((Exact)in<float>(self, LASTS) * FIFTH);
    const Exact over = below(-fifth);
    const float every = kept(-over);
    const float step = kept((Exact)across / in<float>(self, LASTS) * every);
    void *const writer = writer_there();
    const uint32_t font = at(FONT), how = at(HOW);
    if (const float *const now = in<const float *>(self, NOW)) {
        const float x = kept((Exact)across / in<float>(self, LASTS) * *now);
        float *const mark = corners_of(writer, self, 4, RED);
        const float bottom = kept(high(self)), before = kept((Exact)x - 1.0f);
        const float all[] = {x, bottom, x, 0, before, 0, before, bottom};
        memcpy(mark, all, sizeof all);
    }
    if (!(0 < across)) return;
    const float room = kept((Exact)across * PART), each = kept(1.0f / (Exact)across);
    float x = 0, number = 0;
    Exact next;
    do {
        float *const line = corners_of(writer, self, 2, BLACK);
        line[0] = x, line[1] = kept(high(self));
        line[2] = x, line[3] = kept(high(self) * 0.5f);
        const Rect where = {x, -2, kept((Exact)room + x), kept(high(self))};
        char written[0x20];
        ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(written, words(FORMAT), (double)number);
        {
            const Text text(wide_text(written));
            const uint32_t black = BLACK;
            tell(0x695220, writer, &where, &text.block, &black, font, how, how, 1u, 2u, 0u, 0u);
        }
        number = kept((Exact)each * in<float>(self, LASTS) * step + number);
        next = (Exact)x + step;
        x = kept(next);
    } while (next < across);
}

// ---- 0x773ad0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall looks_weighed(uint8_t *self) {   // of a crowd: what is far from the middle counts more; the least and the most of others
    g_repeats_zzzzzzi++;
    enum : uint32_t { ALL = 0x60, MANY = 0x48, WEIGHED = 0x13068f8, WEIGHED_ROOM = 0x13068fc, LOOKS_KIND = 0x130654c, SIZE = 0x14, LEAST = 0xc0, LEAST_TOO = 0xc4, MOST = 0xc8, ITS_LEAST = 0x428, ITS_LEAST_TOO = 0x42c, ITS_MOST = 0x430, KINDS = 6 };
    struct Weighed { float value, weight; };
    static constexpr uint16_t FROM[] = {0x418, 0x41c, 0x420, 0x424, 0x43c, 0x438}, TO[] = {0xb0, 0xb4, 0xb8, 0xbc, 0xcc, 0xd0};
    constexpr float MIDDLE = 0.5f, LARGE_MIDDLE = 5, SOME = 0.25f, LARGE_SOME = 10, NEXT_TO_NONE = 9.99999975e-05f;
    const int32_t many = in<int32_t>(self, MANY), room = at<int32_t>(WEIGHED_ROOM);
    if (many > room) {
        int32_t size = 1;
        while (size < many) size *= 2;
        tell(0x773510, &at(WEIGHED), size);
    }
    in<float>(self, LEAST) = in<float>(self, LEAST_TOO) = 1;
    in<float>(self, MOST) = 0;
    float all[KINDS] = {};
    const auto row = [](int32_t i) { return at<Weighed *>(WEIGHED) + i * KINDS; };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const looks = (uint8_t *)find_interface(in<uint8_t *>(in<uint8_t *>(self, ALL) + i * SIZE, 4), (const int32_t *)LOOKS_KIND);
        for (uint32_t k = 0; k < KINDS; k++) {
            Weighed &its = row(i)[k];
            its.value = in<float>(looks, FROM[k]);
            const Exact off = (Exact)its.value - (k < 4 ? MIDDLE : LARGE_MIDDLE);
            its.weight = kept(off * off + (k < 4 ? SOME : LARGE_SOME));
            all[k] = kept((Exact)all[k] + its.weight);
        }
        const auto least = [=](uint32_t of_all, uint32_t of_it) {
            if (!(in<float>(self, of_all) < in<float>(looks, of_it))) in<float>(self, of_all) = in<float>(looks, of_it);
        };
        least(LEAST, ITS_LEAST);
        least(LEAST_TOO, ITS_LEAST_TOO);
        if (!(in<float>(self, MOST) > in<float>(looks, ITS_MOST))) in<float>(self, MOST) = in<float>(looks, ITS_MOST);
    }
    Exact parts[KINDS];
    for (uint32_t k = 0; k < KINDS; k++) parts[k] = all[k] > NEXT_TO_NONE ? 1.0f / (Exact)all[k] : 0;
    for (const uint16_t to : TO) in<float>(self, to) = 0;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++)
        for (uint32_t k = 0; k < KINDS; k++) in<float>(self, TO[k]) = kept(parts[k] * row(i)[k].weight * row(i)[k].value + in<float>(self, TO[k]));
}

// ---- 0x563e20 ------------------------------------------------------------------------------------------------------------------------------------------------------
Exact nearer_by(Exact now, Exact to, Exact part) { return (1.0f - part) * now + to * part; }
void *__thiscall loose_car_goes(uint8_t *self, float time) {   // on over the ground, slower and slower, onto what is there; one that finds nothing for three seconds loses who is in it
    g_repeats_zzzzzzi++;
    enum : uint32_t { STATE = 0x60, SPEED = 0x70, ALL_IN = 0xc0, MANY_IN = 0xc4, WHERE = 0x130, TURNED = 0x140, AHEAD = 0x160, TURNS = 0x184, CAN_GO = 0x194, LEANS = 0x19c, SLOWS = 0x1a0, SINCE = 0x1a4, KIND = 0x29c };
    enum : uint32_t { LEANING = 0x6c, LEANS_BY = 0x18, LEANS_MOST = 0x1c, VERSION = 0, HAS_MORE = 0xbc, SLOWS_BY = 0xd0, SLOWS_MOST = 0xd4, REF_SIZE = 0x1c, THROWN = 6, ENDS = 0x20, HOW = 2 };
    enum State : uint32_t { STARTS = 0x2e, ROLLS = 0x2f, STANDS = 0x30, STOOD = 0x31 };
    constexpr float LONG = 3;
    float &speed = in<float>(self, SPEED), &leans = in<float>(self, LEANS), &slows = in<float>(self, SLOWS);
    if ((in(self, STATE) == STARTS || in(self, STATE) == ROLLS) && in<int16_t>(self, CAN_GO) < 0) in(self, SPEED) = in(self, TURNS) = 0;
    uint8_t *const leaning = in<uint8_t *>(self, KIND) + LEANING;
    void *const grid = grid_known();
    Turn &turn = in<Turn>(self, TURNED);
    tell(0xbeddc0, &turn, kept((Exact)time * in<float>(self, TURNS)));
    turn.counted();
    {
        const Place &side = turn.row(0), up = {0, 1, 0};   // (kept level)
        const Exact none = (Exact)side.y * 0.0f;
        const Place ahead = {kept(none - side.z), kept((Exact)side.z * 0.0f - (Exact)side.x * 0.0f), kept((Exact)side.x - none)};
        turn.square(&ahead, &up);
        turn.times = 0;
    }
    const Exact twice = (Exact)time + time;
    const float twice_kept = kept(twice);
    {
        const Exact to = -((Exact)in<float>(leaning, LEANS_BY) * in<float>(self, TURNS));
        const Exact now = nearer_by(leans, to, twice > 1.0f ? 1 : twice);
        leans = kept(now);
        const float most = in<float>(leaning, LEANS_MOST);
        if (now > most) leans = now > 0 ? most : -most;
    }
    void *const kind = in<void *>(self, KIND);
    const auto stands = [self] { return in(self, STATE) == STANDS || in(self, STATE) == STOOD; };
    if (in<int32_t>(kind, VERSION) == -1 && in<int32_t>(kind, HAS_MORE) >= 3) {
        const float most = in<float>(kind, SLOWS_MOST);
        if (most > 0) {
            Exact by = (Exact)in<float>(kind, SLOWS_BY) * speed;
            if (stands() || by < 0) by = 0;
            const Exact now = nearer_by(slows, by, twice_kept > 1.0f ? 1 : twice_kept);
            slows = kept(now);
            if (now > most) slows = most;
        }
    }
    Place &where = in<Place>(self, WHERE);
    if (!stands()) {
        const Place ahead = in<Place>(self, AHEAD);
        const Exact x = (Exact)ahead.x * speed * time, y = (Exact)kept((Exact)ahead.y * speed) * time;
        const float z = kept((Exact)kept((Exact)ahead.z * speed) * time);
        where = {kept(x + where.x), kept(y + where.y), kept((Exact)z + where.z)};
    }
    uint8_t x, z, unknown;
    tell(0x8bcc90, grid, where.x, where.z, &x, &z);
    uint32_t height;
    void *const under = tell<void *>(0x93dbf0, called<void *>(0x436770), (uint32_t)x, (uint32_t)z, &height, &unknown);
    if (under) {
        in(self, SINCE) = 0;
        in(self, WHERE + 4) = height;
        return under;
    }
    const Exact since = (Exact)time + in<float>(self, SINCE);
    in<float>(self, SINCE) = kept(since);
    if (!(since < LONG))
        for (int32_t i = 0; i < in<int32_t>(self, MANY_IN); i++) {
            const auto rider = [=] { return other<RIDER>(in<uint8_t *>(self, ALL_IN) + i * REF_SIZE, 0); };
            tell(0x525a50, rider(), (uint32_t)THROWN);
            ask(rider(), ENDS, (uint32_t)HOW);
        }
    return under;
}

// ---- 0x798650 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *map_kept() {
    if (!at(MAP)) {
        void *const made = made_new(0xd0, 0x7232c0, 0u, 0u, 0u);
        at<void *>(MAP) = made;
        made_known(made);
    }
    return at<void *>(MAP);
}
void __thiscall sweeper_works(uint8_t *self, float time) {   // to what lies there, sweeps it up with a brush, then back onto the path
    g_repeats_zzzzzzi++;
    enum : uint32_t { WHERE = 0x80, MOVES = 0xb8, MOVES_SINCE = 0xbc, QUICK = 0x118, WORK = 0x190, STAGE = 0x194, WAY = 0x198, WAY_NOW = 0x1a0, WAITS = 0x1a4, LITTER = 0x1bc, WALKING = 0x318, SKILL = 0x414, DONE_MANY = 0x500, HOLDS = 0x51c, BESIDE = 0x520 };
    enum : uint32_t { LITTER_KIND = 0x1306bf8, ITS_PLACE = 0x50, IS_TAKEN = 0xa8, SWEEPS = 0xe, SWEEPING = 0xcb, STARTS_TO = 0xdc, MOVES_ON = 0x13c, BRUSH = 0xf6f9ec };
    enum Stage : uint32_t { FINDS, GOES, NEAR_IT, TURNS, THERE, BRUSHES, WALKS_BACK, RETURNS };
    constexpr float BY_IT = 1.5f, TAKES = 1.33333337f;
    const float quick = kept(4.0f - (Exact)in(self, SKILL));
    uint32_t &work = in(self, WORK), &stage = in(self, STAGE);
    uint8_t *litter = nullptr;
    if (in(in<void *>(self, LITTER + 4), 0xc)) litter = (uint8_t *)find_interface(in<uint8_t *>(self, LITTER + 4), (const int32_t *)LITTER_KIND);
    else if (stage != WALKS_BACK && stage != RETURNS) work = 0;
    const auto given_up = [&] { work = 0, in(litter, IS_TAKEN) = 0; };
    const auto moves = [self](uint32_t which) { in(self, MOVES) = which, in(self, MOVES_SINCE) = 0; };
    const auto step = [=] { return kept((Exact)time * in<float>(self, QUICK)); };
    const auto let_go_of = [self] {
        if (void *const held = in<void *>(self, HOLDS)) ask(held, 0, 1u);
    };
    if (work == SWEEPS) {
        if (stage == FINDS) {
            if (tell<uint8_t>(0x7c9e60, self, litter + ITS_PLACE)) {
                work = SWEEPS, stage = GOES, in(self, MOVES) = 0;
                ask(self, STARTS_TO);
            } else given_up();
        }
        if (work == SWEEPS && stage == GOES) {
            enum : uint32_t { NO_WAY = 1, ARRIVED = 2 };
            in(self, MOVES) = 0;
            const uint32_t how = tell(0x7c4970, self, time);
            if (how == NO_WAY) given_up();
            else if (how == ARRIVED) {
                stage = NEAR_IT;
                ask(self, MOVES_ON);
                moves(in(self, WALKING));
                const Place &from = in<Place>(self, WHERE), &to = in<Place>(litter, ITS_PLACE);
                const Exact x = (Exact)to.x - from.x, y = (Exact)to.y - from.y, z = (Exact)to.z - from.z;
                const float x_kept = kept(x);
                const Exact far_it_is = root((x * x_kept + y * y) + z * z);
                const float part = kept((far_it_is - BY_IT) / far_it_is);
                in<Place>(self, BESIDE) = {kept((Exact)kept((Exact)x_kept * part) + from.x), kept((Exact)kept(y * part) + from.y), kept((Exact)kept(z * part) + from.z)};
            }
        }
    }
    if (work == SWEEPS && stage == NEAR_IT) stage = TURNS;
    if (work == SWEEPS && stage == TURNS) {
        of(0x7c3100, self);
        const Place &from = in<Place>(self, BESIDE), &to = in<Place>(litter, ITS_PLACE);
        const Place way = {kept((Exact)to.x - from.x), kept((Exact)to.y - from.y), kept((Exact)to.z - from.z)};
        if (!tell<uint8_t>(0x7c2f40, self, &from, &way, step())) {
            stage = THERE;
            ask(self, MOVES_ON);
            moves(in(self, WALKING));
        }
    }
    if (work == SWEEPS && stage == THERE) {
        stage = BRUSHES;
        moves(SWEEPING);
        const Text brush(wide_text(words(BRUSH)));
        void *const held = of<void *>(0x754540, (void *)&brush.block);
        let_go_of();
        in<void *>(self, HOLDS) = held;
    }
    if (work == SWEEPS && stage == BRUSHES && (Exact)TAKES * quick <= in<float>(self, MOVES_SINCE)) {
        if (litter) ask(litter, 0, 1u);
        in(self, DONE_MANY)++;
        tell(0x7975c0, self, 0u);
        const Bits where = in<Bits>(self, WHERE);
        if (tell(0x71b370, map_kept(), &where, 0u)) tell(0x7cd220, self, 0u, 0u);
        else stage = RETURNS;
    }
    if (work == SWEEPS && stage == WALKS_BACK) stage = RETURNS;
    if (work == SWEEPS && stage == RETURNS) {
        enum : uint32_t { STEP_SIZE = 0x10 };
        of(0x7c3100, self);
        if (!tell<uint8_t>(0x7c2ac0, self, in<uint8_t *>(self, WAY) + in<int16_t>(self, WAY_NOW) * STEP_SIZE, step())) tell(0x7cd220, self, 0u, 0u);
    }
    if (!work) {
        in(self, WAITS) = 0;
        let_go_of();
        in(self, HOLDS) = 0;
    }
}

// ---- 0xb1ca90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall keeper_finds_the_door(uint8_t *self) {   // of a house for animals, or of what stands there; as far from it as it takes, before it
    g_repeats_zzzzzzi++;
    enum : uint32_t { IS_AWAY = 0x51, HERE = 0x60, POSE = 0x80, WHERE = 0xb0, STATE = 0xc1, IS_AT_DOOR = 0xd8, DOOR = 0xe0, LEFT_OF_IT = 0xe4, HOUSE_KIND = 0x13d01dc, OTHER_KIND = 0x1103b50, OTHER_DOOR = 0x40, NO_DOOR = 1, OTHERS = 6 };
    enum : uint32_t { HIGH_AT = 0xc, BEFORE_IT = 0x18, MIDDLE = 0x34, SIZE = 0x50, ITS_POSE = 0x60, UP = 0x10f2ea0, AHEAD = 0x10f2eb0 };
    constexpr float AWAY = 1.5f, LEAST = 2;
    struct Four { float x, y, z; uint32_t none; };
    of(0xb5f790, self);
    if (self[STATE] != NO_DOOR) {
        uint8_t *const here = in<uint8_t *>(self, HERE + 4);
        if (uint8_t *const house = (uint8_t *)find_interface(here, (const int32_t *)HOUSE_KIND)) {
            made_known(house);
            if (void *const square = tell<void *>(0xb856e0, house, self + HERE)) {
                void *const room = memory(SIZE);
                in<void *>(self, DOOR) = room ? tell<void *>(0x58a6c0, room, square, of<uint8_t *>(0xb87eb0, house) + ITS_POSE) : nullptr;
            }
        }
        if (!in(self, DOOR))
            if (uint8_t *const its = (uint8_t *)find_interface(in<uint8_t *>(self, HERE + 4), (const int32_t *)OTHER_KIND)) {
                in<void *>(self, DOOR) = its + OTHER_DOOR;
                self[STATE] = OTHERS;
            }
        const auto door = [self] { return in<void *>(self, DOOR); };
        if (!door()) self[STATE] = NO_DOOR;
        else {
            const Place from = in<Place>(self, WHERE);
            Four room;
            const Place &middle = *ask<const Place *>(door(), MIDDLE, &room, 0u);
            const Exact x = (Exact)middle.x - from.x, y = (Exact)middle.y - from.y, z = (Exact)middle.z - from.z;
            const Exact distance = root((z * z + y * y) + x * x), twice = distance + distance;
            const float takes = twice < LEAST ? LEAST : kept(twice);
            in<float>(self, LEFT_OF_IT) = ask<Exact>(door(), HIGH_AT) > takes ? kept(ask<Exact>(door(), HIGH_AT) - takes) : -1;
            if (self[IS_AT_DOOR]) {
                Four place, way;
                place.none = way.none = NO_NUMBER;
                ask(door(), BEFORE_IT, 0u, 0u, &place, &way);
                const Place back = {-way.x, -way.y, -way.z};
                Turn turn = UNTURNED;
                tell(0xbed6e0, &turn, (uint32_t)UP, &back);
                const Place &ahead = at<Place>(AHEAD);
                const Exact aside = (Exact)ahead.x * AWAY, up = (Exact)ahead.y * AWAY, along = (Exact)ahead.z * AWAY;
                const auto part = [&](uint32_t axis) {
                    const float *const side = &turn.row(0).x, *const above = &turn.row(1).x, *const before = &turn.row(2).x;
                    const float by_ahead = kept(before[axis] * along);
                    if (axis == 2) return ((Exact)kept(side[2] * aside) + above[2] * up) + by_ahead;
                    return (Exact)kept((Exact)kept(side[axis] * aside + kept(above[axis] * up)) + by_ahead);
                };
                const Place to = {kept(part(0) + place.x), kept(part(1) + place.y), kept((Exact)place.z + part(2))};
                in<Matrix>(self, POSE) = placed_at(turn, &to);
            }
        }
    }
    self[IS_AWAY] = !(in(self, DOOR) && self[STATE] != OTHERS);
}

// ---- 0xa16740 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall gull_glides(uint8_t *self, float time) {   // round the one it is with, or along its own way from point to point
    g_repeats_zzzzzzi++;
    enum : uint32_t { STATE = 0x68, WHERE = 0xb0, GOAL = 0xf0, STEP = 0x100, SINCE = 0x148, IS_WITH = 0x14c, HIGHER = 0x150, ASIDE = 0x154, BEFORE = 0x158, QUICK = 0x15c, HOW = 0x160, POINTS = 0x164, POINTS_LEFT = 0x16c, CRY = 0x170, CRIES = 0x133b4cc, POSE = 0x80, POINT_SIZE = 0x10 };
    enum State : uint32_t { GLIDES = 0x100, SETTLES = 0x101 };
    constexpr float SWAYS = 0.100000001f, SELDOM = 0.300000012f, LONG = 315;
    void *ground;
    {
        const uint32_t z = in(self, WHERE + 8), x = in(self, WHERE);
        ground = tell<void *>(0x941d00, called<void *>(0x436770), x, z);
    }
    if (!ground) {
        of(0xa15ea0, self);
        return;
    }
    in<float>(self, SINCE) = kept((Exact)time + in<float>(self, SINCE));
    if (!of(0xa151f0, self)) self[IS_WITH] = 1;
    const auto is_round_it = [self] { return in(self, STATE) == GLIDES && !self[IS_WITH]; };
    Place &goal = in<Place>(self, GOAL);
    if (is_round_it()) {
        const Matrix pose = in<Matrix>(of<void *>(0xa151f0, self), POSE);
        const Turn turn = turn_in(pose);
        const Exact now = (Exact)in<float>(self, SINCE) + in<float>(self, SINCE);
        const Place &side = turn.row(0), &up = turn.row(1), &ahead = turn.row(2), &its = pose.place();
        const float before = in<float>(self, BEFORE);
        const Place far_before = {kept((Exact)ahead.x * before), kept((Exact)ahead.y * before), kept((Exact)ahead.z * before)};
        const Exact aside = sine(now) * SWAYS + in<float>(self, ASIDE), higher = cosine(now) * SWAYS + in<float>(self, HIGHER);
        const float x = kept(((Exact)its.x + up.x * higher) + kept(side.x * aside));
        const float y = kept(((Exact)kept(up.y * higher) + its.y) + kept(side.y * aside));
        const Exact z = side.z * aside + kept((Exact)kept(up.z * higher) + its.z);
        goal = {kept((Exact)x + far_before.x), kept((Exact)y + far_before.y), kept(z + far_before.z)};
    }
    const auto settles = [=] { return tell<uint8_t>(0xa16210, self, ground); };
    if (!tell<uint8_t>(0xa14660, self, &goal, 0u, ground, 1u)) {
        if (!is_round_it() && !settles() && in(self, STATE) == GLIDES) tell(0xa15050, self, (uint32_t)SETTLES);
    } else {
        const Exact step = (Exact)time * in<float>(self, QUICK);
        in<float>(self, STEP) = kept(in(self, STATE) == GLIDES && self[IS_WITH] ? step * 0.5f : step);
        if (!tell<uint8_t>(0xa19e30, self, &goal, time, ground)) {
            const int32_t left = in<int32_t>(self, POINTS_LEFT);
            if (left < 0) {
                void *who = self;
                const uint8_t is_with = self[IS_WITH];
                if (in(self, STATE) == GLIDES && is_with) who = of<void *>(0xa158d0, self);
                if (is_with && luck() < SELDOM) tell(0xa15050, self, (uint32_t)(in(self, STATE) == GLIDES ? SETTLES : GLIDES));
                if (who && !(in(self, STATE) == GLIDES && !is_with)) tell(0xa16210, who, ground);
            } else {
                in<int32_t>(self, POINTS_LEFT) = left - 1;
                (Bits &)goal = in<Bits>(in<uint8_t *>(self, POINTS) + left * POINT_SIZE, 0);
            }
        }
    }
    if (self[IS_WITH] && in<float>(self, SINCE) > LONG) of(0xa15ea0, self);
    if (in(self, HOW) == 2) {
        const Bits where = in<Bits>(self, WHERE);
        tell(0x963fa0, at<void *>(CRIES), in(self, CRY), &where, 1u);
    }
}

// ---- 0x5edbe0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall train_waits_there(uint8_t *self) {   // how far along it is, how far the station is, and which of the two ways round is shorter
    g_repeats_zzzzzzi++;
    enum : uint32_t { WHERE = 0xa0, WAITS = 0x11c, WAITS_SINCE = 0x120, ALONG = 0x124, ALONG_BEFORE = 0x128, IS_LEAVING = 0x12e, STATION_ALONG = 0x130, STATE = 0x134, STATION = 0x18c, IS_BEFORE = 0x190, STATIONS = 0x68, ITS_SHAPE = 0x94, POSE = 0xf0, NEXT = 0xb8, ALL_OF_IT = ~0u - 1 };
    constexpr float ASIDE = 2.0999999f;
    in(self, WAITS) = ~0u, in(self, WAITS_SINCE) = 0;
    self[IS_LEAVING] = 0;
    const auto along_at = [self](const void *place) { return tell<Exact>(0x5f2560, of<void *>(0x5ec260, self), place, 0u); };
    {
        const Bits where = in<Bits>(self, WHERE);
        const Exact along = along_at(&where);
        in<float>(self, ALONG_BEFORE) = in<float>(self, ALONG) = kept(along);
    }
    void *const station = tell<void *>(0x531730, ask<void *>(self, STATIONS), in(self, STATION));
    {
        const Matrix &pose = in<Matrix>(other<ATTRACTION>(station, ITS_SHAPE), POSE);
        const auto beside = [&pose](uint32_t axis) { return kept((((Exact)pose[8 + axis] + pose[4 + axis]) * 0.0f - (Exact)pose[axis] * ASIDE) + pose[12 + axis]); };
        const Place place = {beside(0), beside(1), beside(2)};
        in<float>(self, STATION_ALONG) = kept(along_at(&place));
    }
    const Exact half = tell<Exact>(0x5f1a80, of<void *>(0x5ec260, self), (uint32_t)ALL_OF_IT) * 0.5f;
    const float its = in<float>(self, STATION_ALONG), now = in<float>(self, ALONG);
    self[IS_BEFORE] = its < now ? (Exact)now - its < half : (Exact)its - now > half;
    if (void *const next = of<void *>(0x4d1840, self)) in(next, NEXT) = in(next, NEXT + 4) = 0;
    in(self, STATE) = 3;
}

// ---- 0x9fe380 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall light_falloff_made(uint8_t *self) {   // a picture, white in the middle, darker outwards
    g_repeats_zzzzzzi++;
    enum : uint32_t { PICTURE = 0x8c, NAME = 0xf86cbc, NAMES = 0x13d0e04, SIZE = 0x44, SQUARES = 0x40, HOW = 6, BITS = 4, BLACK = 0xff000000 };
    constexpr float EACH = 0.0158730168f, QUICKER = 3, FULL = 255;
    void *named;
    {
        const Text name(made_by(0xbcfb10, words(NAME)));
        named = tell<void *>(0xbdf160, at<void *>(NAMES), &name.block);
    }
    void *const room = memory(SIZE);
    void *const picture = room ? tell<void *>(0xbe6d40, room, named, (uint32_t)HOW, SQUARES / 2u, 1u, 0u, 1u, 1u, 1.0f) : nullptr;
    in<void *>(self, PICTURE) = picture;
    uint32_t held[4];
    uint32_t *colour = in<uint32_t *>(tell<void *>(0xbe6920, picture, held, 0u, 0u, 0u, 0u), BITS);
    const auto squared_at = [](int32_t i) {
        const Exact there = (Exact)i * EACH, off = there + there - 1.0f;
        return off * off;
    };
    for (int32_t row = 0; row < (int32_t)SQUARES; row++) {
        const Exact down = squared_at(row);
        for (int32_t i = 0; i < (int32_t)SQUARES; i++) {
            const Exact away = squared_at(i) + down;
            uint32_t its = BLACK;
            if (away < 1.0f) {
                const uint32_t bright = whole((1.0f - away * away) * (1.0f / ((root(away) + away * QUICKER) + 1.0f)) * FULL);
                its = ((bright | 0xffffff00) << 8 | bright) << 8 | bright;
            }
            *colour++ = its;
        }
    }
    tell(0xbe6970, in<void *>(self, PICTURE), 0u, 0u);
}

// ---- 0xb66ad0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall herd_animal_steps(uint8_t *self, float time, uint8_t *animal, const Place *towards, uint8_t can_be_stopped) {   // on level ground, facing where it goes; 2: something is in its way
    g_repeats_zzzzzzi++;
    enum : uint32_t { SPEED = 0x74, STATE = 0x180, IS_STOPPED = 6, POSE = 0x50, SHAPE = 0xe4, SIZE = 8, UP = 0x10f2ea0 };
    constexpr float NEXT_TO_NONE = 9.99999994e-09f;
    Matrix &pose = in<Matrix>(animal, POSE);
    Turn turn;
    for (uint32_t r = 0; r < 3; r++) memcpy(turn.rows[r], &pose.all[r * 4], sizeof(Bits)), turn.rows[r][3] = NO_NUMBER;
    turn.times = 0;
    const Place place = pose.place();
    void *const grid = grid_known();
    Place size = in<Place>(in<void *>(animal, SHAPE), SIZE);
    const float part = kept((Exact)size.z * 0.333330005f);
    const float some = 0 < part ? part : 0, room = 1.5f > some ? some : 1.5f;
    size.x = kept((Exact)size.x * 0.333333343f);
    uint8_t x, z, next_x, next_z;
    tell(0x8bcc90, grid, place.x, place.z, &x, &z);
    Place way = {towards->x, 0, 1};
    {
        const Exact across = towards->z, length = root(across * across + (Exact)way.x * way.x);
        if (length != 0) {
            const Exact scale = 1.0f / length;
            way = {kept((Exact)way.x * scale), kept(0.0f * scale), kept(across * scale)};
        }
    }
    const float speed = in<float>(self, SPEED);
    const Exact step_x = (Exact)way.x * speed * time, step_y = (Exact)kept((Exact)way.y * speed) * time;
    const float step_z = kept((Exact)kept((Exact)way.z * speed) * time);
    const Place next = {kept(step_x + place.x), kept(step_y + place.y), kept((Exact)step_z + place.z)};
    tell(0x8bcc90, grid, next.x, next.z, &next_x, &next_z);
    if (can_be_stopped && tell<uint8_t>(0xb621b0, self, &place, &next, &size, towards, room)) {
        in(self, STATE) = IS_STOPPED;
        return 2;
    }
    if (root(((Exact)way.z * way.z + (Exact)way.y * way.y) + (Exact)way.x * way.x) > NEXT_TO_NONE) tell(0xbed6e0, &turn, (uint32_t)UP, &way);
    pose = placed_at(turn, &next);
    return 0;
}

// ---- 0x8e7260 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall squares_in_sight_gathered(void *sight) {   // row by row, square by square, then how high it is there: two triangles of each that is seen
    g_repeats_zzzzzzi++;
    enum : uint32_t { MANY_CORNERS = 0x12dffe0, MANY_ORDERED = 0x12dffe4, CORNERS = 0x12dfff0, ORDER = 0x12c7fe0, CORNER_SIZE = 0x10, OF_A_SQUARE = 4 };
    enum : uint32_t { NARROWED = 0x20, CORNERS_PUT = 0x2c };
    constexpr float LOWEST = -32768, HIGHEST = 32767;
    struct Box { float x, y, z; uint32_t none; };
    struct Range { float first, last; };
    at(MANY_CORNERS) = at(MANY_ORDERED) = 0;
    uint8_t *const grid = grid_known();
    const int32_t across = grid[ACROSS], along = grid[ALONG];
    const float &left = in<float>(grid, LEFT), &front = in<float>(grid, FRONT), &each_wide = in<float>(grid, WIDE), &each_deep = in<float>(grid, DEEP);
    const auto narrowed = [sight](Place from, Place to, Place step, Range range) {   // how often a box may step on and be in sight
        const Box first = {from.x, from.y, from.z, 0}, last = {to.x, to.y, to.z, 0}, by = {step.x, step.y, step.z, 0};
        ask(sight, NARROWED, &first, &last, &by, &range.first, &range.last);
        return range;
    };
    const auto x_of = [&](int32_t column) { return kept((Exact)column * each_wide + left); };
    const auto z_of = [&](int32_t row) { return kept((Exact)row * each_deep + front); };
    const auto above = [](float v) { return -below(-v); };
    const Range rows = narrowed({left, LOWEST, front}, {x_of(across), HIGHEST, kept((Exact)front + each_deep)}, {0, 0, each_deep}, {0, (float)(along - 1)});
    const int32_t last_row = whole(below(rows.last));
    for (int32_t row = whole(above(rows.first)); row <= last_row; row++) {
        const Range columns = narrowed({left, LOWEST, z_of(row)}, {kept((Exact)left + each_wide), HIGHEST, z_of(row + 1)}, {each_wide, 0, 0}, {0, (float)(across - 1)});
        const int32_t last_column = whole(below(columns.last));
        for (int32_t column = whole(above(columns.first)); column <= last_column; column++) {
            const Range heights = narrowed({x_of(column), 0, z_of(row)}, {x_of(column + 1), 0, z_of(row + 1)}, {0, 1, 0}, {LOWEST, HIGHEST});
            float lowest, highest;
            tell(0x8bcf80, grid, column, row, &lowest, &highest);
            if (!(lowest <= heights.last) || !(highest >= heights.first)) continue;
            ask(grid, CORNERS_PUT, CORNERS + at(MANY_CORNERS) * CORNER_SIZE, column, row);
            static constexpr uint8_t TRIANGLES[] = {0, 2, 1, 1, 2, 3};
            const uint32_t first = at(MANY_CORNERS);
            for (const uint8_t corner : TRIANGLES) at(ORDER + at(MANY_ORDERED)++ * sizeof(uint32_t)) = first + corner;
            at(MANY_CORNERS) = first + OF_A_SQUARE;
        }
    }
}

// ---- 0x88b0a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
Exact clip_time(void *self) {   // of what is played there, when something is
    enum : uint32_t { SHOW = 0xf0, ITS = 0xe0, PLAYER = 0x170, PLAYED = 0x158, CLOCK = 0x15c, PARTS = 0x84, ROWS = 0xf4 };
    struct Began { uint32_t which; float when; };
    uint8_t *const player = in<uint8_t *>(in<void *>(in<void *>(self, SHOW), ITS), PLAYER);
    void *const played = in<void *>(player, PLAYED);
    if (!played) return 0;
    const Row *const first = *in<const Row **>(in<void *>(played, PARTS), ROWS);
    if (!first->next) return 0;
    const Began *const its = (const Began *)first->its;
    return tell<Exact>(0x884680, player + CLOCK, its->which) + its->when;
}
void __fastcall strip_of_clips_drawn(uint8_t *self) {   // one lighter, one darker, a line where it is now, small squares where something happens
    g_repeats_zzzzzzi++;
    enum : uint32_t { ABOVE = 0x3c, SEEN = 0xc4, LASTS = 0xdc, MANY = 0xe0, LENGTHS = 0xe8, MARK_COLOUR = 0xec, MARKS = 0xf4, MARKED = 0xfc, BEHIND = 0xb2b2b2, LIGHT = 0xffffff, DARK = 0xcccccc, LINE = 0xff7f7f7f };
    constexpr float EDGES = 8, IN_BY = 4, HALF_MARK = 3, FULL = 255;
    void *const drawer = called<void *>(0x402f70);
    const auto filled = [=](const Rect &where, uint32_t colour) {
        void *const above = in<void *>(self, ABOVE);
        const Exact seen = above ? of<Exact>(0x484c70, above) * in<float>(self, SEEN) : (Exact)in<float>(self, SEEN);
        const uint32_t its = (uint32_t)whole(seen * FULL) << 24 | colour;
        tell(0x694e90, drawer, &where, &its);
    };
    const auto room = [self] { return wide(self) - EDGES; };
    filled({0, 0, kept(wide(self)), kept(high(self))}, BEHIND);
    float along = 0;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const Exact each = 1.0f / (Exact)in<float>(self, LASTS);
        const float left = kept(room() * each * along + IN_BY);
        along = kept((Exact)in<const float *>(self, LENGTHS)[i] + along);
        filled({left, IN_BY, kept((room() * each * along + left) + IN_BY), kept(high(self) - IN_BY)}, i & 1 ? DARK : LIGHT);
    }
    if (float *const line = corners_of(drawer, self, 2, LINE)) {
        const auto now = [=] {
            const Exact time = clip_time(self);
            return kept(room() / in<float>(self, LASTS) * time + IN_BY);
        };
        line[0] = now(), line[1] = 0;
        line[2] = now(), line[3] = kept(high(self));
    }
    for (int32_t i = 0; i < in<int32_t>(self, MARKS); i++) {
        const Rect all = {0, 0, kept(wide(self)), kept(high(self))};
        float *const corners = tell<float *>(0x695e80, drawer, &all, 5u, self + MARK_COLOUR);
        if (!corners) continue;
        const float x = kept((Exact)in<const float *>(self, MARKED)[i] / in<float>(self, LASTS) * room() + IN_BY), y = kept(high(self) * 0.5f);
        const float left = kept((Exact)x - HALF_MARK), right = kept((Exact)x + HALF_MARK), top = kept((Exact)y - HALF_MARK), bottom = kept((Exact)y + HALF_MARK);
        const float its[] = {right, top, left, top, left, bottom, right, bottom, right, top};
        memcpy(corners, its, sizeof its);
    }
}

// ---- 0x6304a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall view_from_behind_set(uint8_t *self) {   // its own camera, above and behind what it looks at
    g_repeats_zzzzzzi++;
    enum : uint32_t { DISTANCE = 0x100, ANGLE = 0x104, HAS_OTHER = 0xec, AT = 0xf0, CAMERA = 0x110, NEAREST = 0x188, FARTHEST = 0x18c, LENS = 0x190, SCALE = 0x194, EIGHTH_TURN = 0x3ec90fdb };
    constexpr float FARTHER = 10, NEXT_TO_NONE = 9.99999968e-21f;
    if (in(self, HAS_OTHER)) return;
    uint8_t *const camera = self + CAMERA;
    in<uint16_t>(camera, CAMERA_CHANGED) |= 3;
    in(camera, LENS) = EIGHTH_TURN;
    in(camera, NEAREST) = in(camera_now(), NEAREST);
    const Exact distance = in<float>(self, DISTANCE);
    in<float>(camera, FARTHEST) = kept((in<float>(camera_now(), NEAREST) + distance) + FARTHER);
    in<float>(camera, SCALE) = 1;
    const float part = kept(1.0f / (Exact)kept(root(2)));
    Place off = {kept((Exact)part * 0.0f * distance), kept(part * distance), kept(-(Exact)part * distance)};
    const Place up = {0, 1, 0}, &middle = in<Place>(self, AT);
    const float angle = in<float>(self, ANGLE);
    if (!(__builtin_fabsl(angle) < NEXT_TO_NONE)) tell(0xbfb0b0, &off, &up, angle);
    const Exact x = (Exact)off.x + middle.x, y = (Exact)off.y + middle.y;
    const Place from = {kept(x), kept(y), kept((Exact)off.z + middle.z)};
    Exact to_x = middle.x - x, to_y = middle.y - y, to_z = (Exact)middle.z - from.z;
    const Exact length = root((to_z * to_z + to_y * to_y) + to_x * to_x);
    if (length == 0) to_z = 1;
    else {
        const Exact scale = 1.0f / length;
        to_x *= scale, to_y *= scale, to_z *= scale;
    }
    const Place way = {kept(to_x), kept(to_y), kept(to_z)};
    camera_put(camera, (const Bits &)from);
    Turn &turn = in<Turn>(camera, CAMERA_TURN);
    turn.square(&way, &up);
    turn.times = 0;
    camera_changed(camera);
}

// ---- 0x436eb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall latest_times_kept(uint8_t *self, float time) {   // the last sixty-four, and which is the least and the most of them
    g_repeats_zzzzzzi++;
    enum : uint32_t { TIMES = 0x1d0, NEXT = 0x2d0, LEAST = 0x2d4, MOST = 0x2d8, MANY = 64 };
    float *const all = &in<float>(self, TIMES);
    uint32_t &next = in(self, NEXT), &least = in(self, LEAST), &most = in(self, MOST);
    bool is_lost = false;   // (the least or the most is written over)
    if (!(time > all[least])) least = next;
    else is_lost = least == next;
    if (!(time < all[most])) most = next;
    else if (most == next) is_lost = true;
    all[next] = time;
    if (++next >= MANY) next = 0;
    if (!is_lost) return;
    least = most = 0;
    for (uint32_t i = 1; i < MANY; i++) {
        if (all[i] < all[least]) least = i;
        if (all[i] > all[most]) most = i;
    }
}

// ---- 0x58c800 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall walks_towards(uint8_t *self, float time, const Place *to) {   // no farther than there; true when it is there
    g_repeats_zzzzzzi++;
    enum : uint32_t { POSE = 0x70, WHERE = 0xa0, SPEED = 0x118 };
    void *const its = of<void *>(0x4d1840, self);
    if (!its) return 0;
    const float speed = in<float>(its, SPEED);
    const Place from = in<Place>(self, WHERE);
    const Exact x = (Exact)from.x - to->x, y = (Exact)from.y - to->y, z = (Exact)from.z - to->z;
    const float distance = kept(root((z * z + y * y) + x * x));
    const Exact step = (Exact)(speed > 0 ? speed : 1) * time;
    if (distance < step) {
        in<Bits>(self, WHERE) = *(const Bits *)to;
        return 1;
    }
    const Exact part = step / distance;
    const Place way = {kept((Exact)to->x - from.x), kept((Exact)to->y - from.y), kept((Exact)to->z - from.z)}, up = {0, 1, 0};
    const Place place = {kept((Exact)way.x * part + from.x), kept((Exact)kept((Exact)way.y * part) + from.y), kept((Exact)kept((Exact)way.z * part) + from.z)};
    Turn turn = UNTURNED;
    tell(0xbed6e0, &turn, &up, &way);
    in<Matrix>(self, POSE) = placed_at(turn, &place);
    return 0;
}

// ---- 0x667990 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall round_buttons_put(uint8_t *self) {   // one or two of them, on a circle round the middle
    g_repeats_zzzzzzi++;
    enum : uint32_t { ASIDE = 0x8c, DOWN = 0x90, ANGLE = 0x168, MANY = 0x16c, WHICH = 0x170, FIRST = 0x174, SECOND = 0x178, SIZE = 0x16c, HOW = 4 };
    constexpr float EACH = 0.349999994f, ACROSS_IT = 18, FAR_OUT = 25, BACK = 0.699999988f;
    struct Point { float x, y; };
    float angle = kept((Exact)(in<int32_t>(self, WHICH) - 1) * EACH + in<float>(self, ANGLE));
    const float down = kept((Exact)kept(high(self) - ACROSS_IT) * 0.5f + in<float>(self, DOWN));
    const float aside = kept((Exact)kept((wide(self) - ACROSS_IT) * 0.5f) + in<float>(self, ASIDE));
    Point room;
    const Point &off = *tell<const Point *>(0x6ad560, self, &room);
    const Point middle = {kept((Exact)aside + off.x), kept((Exact)down + off.y)};
    const auto button_put = [&](uint32_t at_it, uint32_t which) {
        if (!in(self, at_it)) {
            void *const made = made_new(SIZE, 0x667710, 0u, 0u, self, which);
            in<void *>(self, at_it) = made;
        }
        const Exact y = sine(angle) * FAR_OUT + middle.y, x = cosine(angle) * FAR_OUT + middle.x;
        const Rect where = {kept(x), kept(y), kept(x + ACROSS_IT), kept(y + ACROSS_IT)};
        tell(0x6b1640, in<void *>(self, at_it), (uint32_t)HOW, at(PAGE), &where);
    };
    if (in<int32_t>(self, MANY) > 1) {
        button_put(FIRST, 2);
        angle = kept((Exact)angle - BACK);
    }
    if (in<int32_t>(self, MANY) == 2) button_put(SECOND, 1);
}

// ---- 0x6daec0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall panel_beside_laid_out(uint8_t *self) {   // a title, a list next to it, then what goes with the kind, one under another
    g_repeats_zzzzzzi++;
    enum : uint32_t { BESIDE = 0xf4, TITLE = 0x18c, LIST = 0x168, SOURCE = 0x190, FIRST = 0x120, SECOND = 0x144, KIND = 0x78, WRITTEN = 0x20, WANTS = 0xf4 };
    enum Kind : uint32_t { ONLY_FIRST, ONLY_SECOND, BOTH };
    constexpr float AWAY = 10, BETWEEN = 5, EACH = 16;
    struct { float wide, high; } room;
    using Size = decltype(room);
    of(0x6d4870, self);
    void *const beside = child(self, BESIDE);
    const float x = kept((Exact)in<float>(beside, X1) + AWAY);
    float y = in<float>(beside, Y0);
    {
        const Size &size = *ask<const Size *>(child(self, TITLE), WRITTEN, &room);
        put(child(self, TITLE), x, y, (Exact)x + size.wide, (Exact)y + size.high);
    }
    const auto put_there = [&](void *window, Exact left) {   // as large as it wants to be
        put(window, left, y, wide(window) + left, high(window) + y);
    };
    const auto fitted = [&](uint32_t which) {
        const Size &size = *ask<const Size *>(child(self, which), WANTS, &room);
        void *const window = child(self, which);
        const float left = in<float>(window, X0), top = in<float>(window, Y0);
        put(window, left, top, (Exact)left + size.wide, (Exact)top + size.high);
    };
    put_there(child(self, LIST), (Exact)in<float>(child(self, TITLE), X1) + BETWEEN);
    fitted(LIST);
    y = kept((Exact)y + EACH);
    const auto with_the_kind = [&](uint32_t which, Kind only) {
        const uint32_t kind = in(in<void *>(self, SOURCE), KIND);
        if (kind != only && kind != BOTH) return hidden(child(self, which));
        put_there(child(self, which), x);
        fitted(which);
        shown(child(self, which));
        y = kept((Exact)y + EACH);
    };
    with_the_kind(FIRST, ONLY_FIRST);
    with_the_kind(SECOND, ONLY_SECOND);
}

// ---- 0x473320 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *looked_up(uint8_t *kept_at, uint32_t finder) {   // what a reference leads to, looked for once
    enum : uint32_t { ITS = 0xc, FOUND = 0x10, IS_KNOWN = 0x14 };
    if (!kept_at[IS_KNOWN]) {
        void *const its = in<void *>(in<void *>(kept_at, 0), ITS);
        void *const found = its ? of<void *>(finder, its) : nullptr;
        in<void *>(kept_at, FOUND) = found;
        kept_at[IS_KNOWN] = 1;
    }
    return in<void *>(kept_at, FOUND);
}
void looks_there(const void *place) {
    void *const show = at(SHOWS) ? at<void *>(SHOWS) : called<void *>(0xa63450);
    tell(0xa62ef0, show, place);
}
void __thiscall link_followed(uint8_t *self, void *pressed) {   // the camera goes there, or its window opens
    g_repeats_zzzzzzi++;
    enum : uint32_t { GOES = 0x64, OPENS = 0x68, RIDE_KEPT = 0x74, PERSON_KEPT = 0x90, STALL_KEPT = 0xac, ANIMAL_KEPT = 0xc8, KIND = 0xe0, WHERE = 0x80, MOVES = 0x40, DOES = 0x50 };
    enum Kind : uint32_t { A_RIDE = 1, A_PERSON = 2, AN_ANIMAL = 3 };
    struct { uint32_t x, y, z, none; } room = {0, 0, 0, NO_NUMBER};
    const uint32_t kind = in(self, KIND);
    if (pressed == in<void *>(self, GOES)) {
        if (kind == A_RIDE)
            if (uint8_t *const ride = (uint8_t *)looked_up(self + RIDE_KEPT, 0x4712b0)) {
                const Bits where = in<Bits>(ride, WHERE);
                looks_there(&where);
                const Bits none = {0, 0, 0};
                ask(ride + MOVES, 0xc, &none);
                return;
            }
        void *const person = looked_up(self + PERSON_KEPT, 0x4719f0);
        if (!person || (kind != A_PERSON && kind != AN_ANIMAL)) return;
        const Bits where = in<Bits>(of<void *>(0x772b50, person), WHERE);
        looks_there(&where);
        if (void *const window = memory(0x180)) tell(0x652c50, window, 0u, person, of<void *>(0x772b50, person));
    } else if (pressed == in<void *>(self, OPENS)) {
        if (kind == A_RIDE) {
            uint8_t *const stall = (uint8_t *)looked_up(self + STALL_KEPT, 0x448200);
            if (!stall) return;
            ask(stall + DOES, 8, 0u, 0u);
            tell(0x843c30, stall + MOVES, &room);
            room.none = NO_NUMBER;
            looks_there(&room);
        } else if (kind == AN_ANIMAL) {
            void *const animal = looked_up(self + ANIMAL_KEPT, 0x471be0);
            if (!animal) return;
            if (void *const window = memory(0x64)) tell(0x664da0, window, 0u, of<void *>(0x833850, animal));
            void *const show = at(SHOWS) ? at<void *>(SHOWS) : called<void *>(0xa63450);
            tell(0xa62ef0, show, tell<void *>(0x8b0320, animal, &room));
        }
    }
}

// ---- 0x719080 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall raised_by_hand(uint8_t *self, uint32_t how) {   // as high as the pointer is, over where it was taken hold of
    g_repeats_zzzzzzi++;
    enum : uint32_t { IS_FROM_GROUND = 0x114, IS_HELD = 0x298, IS_HELD_TOO = 0x2dc, HEIGHT = 0x2f0, IS_TAKEN = 0x2f9, TAKEN_AT = 0x300, LOWEST = 0x12f56d8, POINTER = 0xdc, OFF = 0xd4, CAMERA_BACK = 0x140 };
    constexpr float NEXT_TO_NONE = 9.99999975e-06f;
    int32_t &height = in<int32_t>(self, HEIGHT);
    of(0x5f79d0, self);
    if (self[IS_FROM_GROUND]) {
        const int32_t lowest = at<int32_t>(LOWEST);
        height = lowest < 0 ? 0 : lowest;
        of(0x717260, self);
    }
    if (!self[IS_HELD] && !self[IS_HELD_TOO]) {
        self[IS_TAKEN] = 0;
        tell(0x718d90, self, how);
        return;
    }
    void *const pointer = in<void *>(at<void *>(PAGE), POINTER);
    const float y = kept((Exact)in<float>(pointer, Y0) - in<float>(pointer, OFF + 4)), x = kept((Exact)in<float>(pointer, X0) - in<float>(pointer, OFF));
    uint8_t *const camera = camera_now();
    void *const page = at<void *>(PAGE);
    struct { Place its; uint32_t none; } way, from;
    way.none = from.none = NO_NUMBER;
    const auto across = [](float v, Exact all) { return kept((((Exact)v + v) - all) / all); };
    tell(0xcd79c0, camera, across(x, wide(page)), across(y, high(page)), &from, &way);
    struct { uint32_t unknown[4], land[7]; int32_t high; } there;
    land_there();
    in_place::reference_null(there.land);
    tell(0x7143c0, self, &there);
    const float high_there = (float)there.high;
    Place &taken = in<Place>(self, TAKEN_AT);
    if (self[IS_TAKEN]) {   // where the way meets an upright plane through there, facing the camera
        const Exact back_x = -(Exact)in<float>(camera, CAMERA_BACK);
        const float back_z = kept(-(Exact)in<float>(camera, CAMERA_BACK + 8));
        const float length = kept(root(back_x * back_x + (Exact)back_z * back_z));
        Exact side_x = back_x, side_y = 0, side_z = 1;
        if (length != 0) {
            const Exact scale = 1.0f / (Exact)length;
            const float scale_kept = kept(scale);
            side_x = scale * back_x, side_y = (Exact)scale_kept * 0.0f, side_z = (Exact)scale_kept * back_z;
        }
        const Exact to_z = (Exact)taken.z - from.its.z, to_y = (Exact)taken.y - from.its.y;
        const float to_x = kept((Exact)taken.x - from.its.x);
        const auto facing = [&](Exact its_x, Exact its_y, Exact its_z) { return (its_z * side_z + its_y * side_y) + its_x * side_x; };
        const float far_it_is = kept(facing(to_x, to_y, to_z) / facing(way.its.x, way.its.y, way.its.z));
        const Exact now = (Exact)way.its.y * far_it_is + from.its.y;
        height = whole(now - ((Exact)high_there - height));
    } else if (__builtin_fabsl(way.its.y) > NEXT_TO_NONE) {   // taken hold of where the way comes down to the ground
        self[IS_TAKEN] = 1;
        const Exact far_it_is = ((Exact)high_there - from.its.y) / way.its.y;
        taken = {kept((Exact)kept((Exact)way.its.x * far_it_is) + from.its.x), kept((Exact)kept((Exact)way.its.y * far_it_is) + from.its.y), kept((Exact)kept((Exact)way.its.z * far_it_is) + from.its.z)};
    }
    if (self[IS_FROM_GROUND]) height += at<int32_t>(LOWEST);
    of(0x717260, self);
    reference_gone(there.land, 0);
}

// ---- 0x6a3e90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall bars_laid_out(uint8_t *self) {   // of a list that may be moved: each only when there is more than has room; what is moved too far comes back
    g_repeats_zzzzzzi++;
    enum : uint32_t { ASIDE = 0x8c, DOWN = 0x90, KEEPS = 0xd4, CONTENT = 0x154, BELOW = 0x164, BESIDE = 0x168, INSIDE = 0xf4, KEEPS_RIGHT = 2, KEEPS_TOP = 1 };
    Rect all;
    ask(self, INSIDE, &all);
    const float bar_wide = kept(of<Exact>(0x6a4ab0, child(self, BESIDE))), bar_high = kept(of<Exact>(0x6a4ab0, child(self, BELOW)));
    const Rect &content = in<Rect>(self, CONTENT);
    const float whole_wide = kept((Exact)all.right - all.left), old_top = all.top;
    float room_wide = whole_wide, room_high = kept((Exact)all.bottom - all.top), bar_long = room_high;
    const float bar_left = kept((Exact)all.right - bar_wide);
    const auto is_wider = [&] { return (Exact)content.right - content.left > room_wide; };
    bool has_below = is_wider();
    if (has_below) room_high = kept((Exact)room_high - bar_high);
    const bool has_beside = (Exact)content.bottom - content.top > room_high;
    if (has_beside) {
        room_wide = kept((Exact)room_wide - bar_wide);
        if (!has_below && is_wider()) {
            has_below = true;
            room_high = kept((Exact)room_high - bar_high);
        }
    }
    const auto held_in = [self](uint32_t which, Exact most, Exact least) {
        float &its = in<float>(self, which);
        if (its > most) its = kept(most);
        else if (least > its) its = kept(least);
    };
    if (has_below) {
        all.top = kept((Exact)all.top + bar_high);
        bar_long = kept((Exact)bar_long - bar_high);
        const float most = kept((Exact)all.left - content.left);
        held_in(ASIDE, most, (Exact)all.right - content.right);
        tell(0x6a4b10, child(self, BELOW), most, kept((Exact)content.right - content.left), room_wide);
        put_and_shown(child(self, BELOW), all.left, old_top, (Exact)whole_wide + all.left, (Exact)old_top + bar_high);
    } else {
        hidden(child(self, BELOW));
        in<float>(self, ASIDE) = kept(in(self, KEEPS) & KEEPS_RIGHT ? (Exact)all.right - content.right : (Exact)all.left - content.left);
    }
    if (has_beside) {
        held_in(DOWN, (Exact)all.top - content.top, (Exact)all.bottom - content.bottom);
        tell(0x6a4b10, child(self, BESIDE), kept((Exact)all.top - content.top), kept((Exact)content.bottom - content.top), room_high);
        put_and_shown(child(self, BESIDE), bar_left, all.top, (Exact)bar_left + bar_wide, (Exact)bar_long + all.top);
    } else {
        hidden(child(self, BESIDE));
        in<float>(self, DOWN) = kept(in(self, KEEPS) & KEEPS_TOP ? (Exact)all.top - content.top : (Exact)all.bottom - content.bottom);
    }
}

// ---- 0xc603a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall slider_laid_out(uint8_t *self, uint32_t how) {   // the groove in the middle, the knob where the value is; the one held swells and shrinks
    g_repeats_zzzzzzi++;
    enum : uint32_t { ALL = 0x13e6d00, HELD = 0x190, GROOVE = 0x194, TIME = 0x19c, FLAGS = 0x1c, IS_LYING = 4, IS_HIDDEN = 0x80000, VALUE = 0xbc, KNOB_LONG = 0xc0, KNOB = 0xc4, GROOVE_ITS = 0xc8, INSIDE = 0x70, PUT = 0x68, NOW = 0x14, IS_CHANGED = 0x9c };
    constexpr float QUICK = 16, PART = 0.125f;
    const float half_wide = in<float>(at<void *>(ALL), GROOVE), half_high = in<float>(at<void *>(ALL), GROOVE + 4);
    float all[4];
    enum : uint32_t { FIRST_X, FIRST_Y, LAST_X, LAST_Y };
    ask(self, INSIDE, all, how);
    const uint32_t flags = in(self, FLAGS);
    if (flags & IS_HIDDEN) return;
    const bool is_lying = (flags & IS_LYING) != 0;
    const uint32_t along = is_lying ? 0 : 1, aside = 1 - along;   // which way it goes
    const float half = is_lying ? half_high : half_wide;
    {
        float groove[4];
        memcpy(groove, all, sizeof groove);
        const Exact middle = ((Exact)all[2 + aside] - all[aside]) * 0.5f + all[aside];
        groove[aside] = kept(middle - half), groove[2 + aside] = kept(middle + half);
        ask(in<void *>(self, GROOVE_ITS), PUT, groove);
    }
    const float length = kept((Exact)all[2 + along] - all[along]);
    const Exact now = ask<Exact>(in<void *>(self, VALUE), NOW);
    float knob[4];
    memcpy(knob, all, sizeof knob);
    const float &knob_long = in<float>(self, KNOB_LONG);
    const Exact from = ((Exact)length - knob_long) * now + all[along];
    knob[along] = kept(from), knob[2 + along] = kept(from + knob_long);
    if (self == at<uint8_t *>(at(ALL) + HELD)) {
        const Exact in_by = (sine((Exact)at<float>(at(ALL) + TIME) * QUICK) + 1.0f) * knob_long * PART;
        knob[aside] = kept(all[aside] + in_by), knob[2 + aside] = kept(all[2 + aside] - in_by);
    }
    in<uint8_t *>(self, KNOB)[IS_CHANGED] = 0;
    ask(in<void *>(self, KNOB), PUT, knob);
}

// ---- 0xa0f6f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall gull_keeps_off_the_ground(uint8_t *self, Place *way, float time) {   // up when it is low here or a bit ahead, to the side that is lower
    g_repeats_zzzzzzi++;
    enum : uint32_t { TURNED = 0x80, LEAST_HIGH = 0xb4 };
    constexpr float NEAR_BY = 4;
    const auto low_at = [self](float x, float z) {
        const Place there = {x, 0, z};
        return kept(tell<Exact>(0xa0f590, self, &there));
    };
    const float here = low_at(0, 0), ahead = low_at(0, NEAR_BY), left = low_at(-NEAR_BY, NEAR_BY), right = low_at(NEAR_BY, NEAR_BY);
    const float least = in<float>(self, LEAST_HIGH);
    Exact more_up = 0;
    float more_aside = 0;
    if (here > least) more_up = (Exact)here - least;
    else if (ahead > least) {
        more_up = (Exact)ahead - least;
        more_aside = kept((Exact)left - right);
    }
    const Matrix &pose = in<Matrix>(self, TURNED);
    const Place &side = pose.row(0), &up = pose.row(1), &front = pose.row(2);
    const float by_side = kept((Exact)more_aside * time);
    const Exact by_up = more_up * time, by_front = (Exact)time * 0.0f;
    const float x = kept((Exact)kept((Exact)by_side * side.x + up.x * by_up) + kept(front.x * by_front)) ;
    const float y = kept(((Exact)kept((Exact)side.y * by_side) + up.y * by_up) + kept(front.y * by_front));
    const Exact z = (Exact)kept((Exact)kept((Exact)side.z * by_side) + kept(up.z * by_up)) + front.z * by_front;
    way->x = kept((Exact)x + way->x), way->y = kept((Exact)y + way->y);
    const Exact way_z = z + way->z;
    way->z = kept(way_z);
    const Exact length = root((way_z * way_z + (Exact)way->y * way->y) + (Exact)way->x * way->x);
    if (length == 0) way->z = 1;
    else {
        const Exact scale = 1.0f / length;
        *way = {kept((Exact)way->x * scale), kept((Exact)way->y * scale), kept(way_z * scale)};
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6a9600[] = {0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xd8, 0x00, 0x00, 0x00, 0x8b, 0x01};
REWRITE("RepeatsZZZZZZI::TipLaidOut", 0x6a9600, first_0x6a9600, (&tip_laid_out), &g_repeats_zzzzzzi);
static const uint8_t first_0x52d5d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x78, 0x56, 0x8b, 0xf1, 0x8a, 0x86};
REWRITE("RepeatsZZZZZZI::SeesTheTrackTurn", 0x52d5d0, first_0x52d5d0, (&sees_the_track_turn), &g_repeats_zzzzzzi);
static const uint8_t first_0x9aa2d0[] = {0x83, 0xec, 0x14, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xdc, 0x00, 0x00, 0x00, 0x57, 0x33};
REWRITE("RepeatsZZZZZZI::FramedPictureDrawn", 0x9aa2d0, first_0x9aa2d0, (&framed_picture_drawn), &g_repeats_zzzzzzi);
static const uint8_t first_0xac8ff0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x7e, 0x92, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZZZI::RulerDrawn", 0xac8ff0, first_0xac8ff0, (&ruler_drawn), &g_repeats_zzzzzzi);
static const uint8_t first_0x773ad0[] = {0xa1, 0xfc, 0x68, 0x30, 0x01, 0x83, 0xec, 0x1c, 0x57, 0x8b, 0xf9, 0x8b, 0x4f, 0x48};
REWRITE("RepeatsZZZZZZI::LooksWeighed", 0x773ad0, first_0x773ad0, (&looks_weighed), &g_repeats_zzzzzzi);
static const uint8_t first_0x563e20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZI::LooseCarGoes", 0x563e20, first_0x563e20, (&loose_car_goes), &g_repeats_zzzzzzi);
static const uint8_t first_0x798650[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xde, 0x4e, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZI::SweeperWorks", 0x798650, first_0x798650, (&sweeper_works), &g_repeats_zzzzzzi);
static const uint8_t first_0xb1ca90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xfe, 0x18, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZI::KeeperFindsTheDoor", 0xb1ca90, first_0xb1ca90, (&keeper_finds_the_door), &g_repeats_zzzzzzi);
static const uint8_t first_0xa16740[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZI::GullGlides", 0xa16740, first_0xa16740, (&gull_glides), &g_repeats_zzzzzzi);
static const uint8_t first_0x5edbe0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x33};
REWRITE("RepeatsZZZZZZI::TrainWaitsThere", 0x5edbe0, first_0x5edbe0, (&train_waits_there), &g_repeats_zzzzzzi);
static const uint8_t first_0x9fe380[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x0e, 0x82, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZI::LightFalloffMade", 0x9fe380, first_0x9fe380, (&light_falloff_made), &g_repeats_zzzzzzi);
static const uint8_t first_0xb66ad0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZI::HerdAnimalSteps", 0xb66ad0, first_0xb66ad0, (&herd_animal_steps), &g_repeats_zzzzzzi);
static const uint8_t first_0x8e7260[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZI::SquaresInSightGathered", 0x8e7260, first_0x8e7260, (&squares_in_sight_gathered), &g_repeats_zzzzzzi);
static const uint8_t first_0x88b0a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x38, 0x53, 0x55, 0x56, 0x57, 0x8b};
REWRITE("RepeatsZZZZZZI::StripOfClipsDrawn", 0x88b0a0, first_0x88b0a0, (&strip_of_clips_drawn), &g_repeats_zzzzzzi);
static const uint8_t first_0x6304a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x48, 0x56, 0x8b, 0xf1, 0x8b, 0x86};
REWRITE("RepeatsZZZZZZI::ViewFromBehindSet", 0x6304a0, first_0x6304a0, (&view_from_behind_set), &g_repeats_zzzzzzi);
static const uint8_t first_0x436eb0[] = {0xd9, 0x44, 0x24, 0x04, 0x8b, 0x91, 0xd0, 0x02, 0x00, 0x00, 0x53, 0x56, 0x8b, 0xb1};
REWRITE("RepeatsZZZZZZI::LatestTimesKept", 0x436eb0, first_0x436eb0, (&latest_times_kept), &g_repeats_zzzzzzi);
static const uint8_t first_0x58c800[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x7c, 0x56, 0x8b, 0xf1, 0xe8, 0x2f};
REWRITE("RepeatsZZZZZZI::WalksTowards", 0x58c800, first_0x58c800, (&walks_towards), &g_repeats_zzzzzzi);
static const uint8_t first_0x667990[] = {0x6a, 0xff, 0x68, 0x86, 0x70, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZI::RoundButtonsPut", 0x667990, first_0x667990, (&round_buttons_put), &g_repeats_zzzzzzi);
static const uint8_t first_0x6daec0[] = {0x83, 0xec, 0x20, 0x56, 0x8b, 0xf1, 0xe8, 0xa5, 0x99, 0xff, 0xff, 0x8b, 0x86, 0xf4};
REWRITE("RepeatsZZZZZZI::PanelBesideLaidOut", 0x6daec0, first_0x6daec0, (&panel_beside_laid_out), &g_repeats_zzzzzzi);
static const uint8_t first_0x473320[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x76, 0xd0, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZI::LinkFollowed", 0x473320, first_0x473320, (&link_followed), &g_repeats_zzzzzzi);
static const uint8_t first_0x719080[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa3, 0xba, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZI::RaisedByHand", 0x719080, first_0x719080, (&raised_by_hand), &g_repeats_zzzzzzi);
static const uint8_t first_0x6a3e90[] = {0x83, 0xec, 0x5c, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x8d, 0x4c, 0x24, 0x54, 0x51};
REWRITE("RepeatsZZZZZZI::BarsLaidOut", 0x6a3e90, first_0x6a3e90, (&bars_laid_out), &g_repeats_zzzzzzi);
static const uint8_t first_0xc603a0[] = {0x83, 0xec, 0x38, 0xa1, 0x00, 0x6d, 0x3e, 0x01, 0x8b, 0x90, 0x98, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZZZI::SliderLaidOut", 0xc603a0, first_0xc603a0, (&slider_laid_out), &g_repeats_zzzzzzi);
static const uint8_t first_0xa0f6f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x9c, 0x00, 0x00, 0x00, 0x56, 0x8d};
REWRITE("RepeatsZZZZZZI::GullKeepsOffTheGround", 0xa0f6f0, first_0xa0f6f0, (&gull_keeps_off_the_ground), &g_repeats_zzzzzzi);
