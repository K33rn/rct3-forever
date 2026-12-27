// Windows laid out and drawn in, lamps on what is carried, how a picture is thrown on the screen, the nearest piece and what is along it, cameras that ride along, animals out of the world, brakes, sparks, lights, bones
// (tested by tools/equiv/tests/repeats_zzzzzzf.inc).
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzf;

float *line_of(void *drawer, void *window, uint32_t colour) {   // a line over a window: {x, y, x, y} to be filled in
    const Rect all = {0, 0, kept(wide(window)), kept(high(window))};
    return tell<float *>(0x695e80, drawer, &all, 2u, &colour);
}
enum Gauge : uint32_t { GAUGE = 0xe8, GAUGE_KIND = 0x13ce434, HOW_FULL = 0x40 };
enum GaugeColour : uint32_t { FULL_COLOUR = 0xff99ccff, EMPTY_COLOUR = 0xff3366b2 };
constexpr float GAUGE_TOP = 18;

// ---- 0xaebd40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall bar_gauge_drawn(uint8_t *self) {   // line by line, twenty wide in the middle, down to how full it is in one colour
    g_repeats_zzzzzzf++;
    constexpr float HALF_BAR = 10, PART = 0.05f;
    if (!other<GAUGE_KIND>(self, GAUGE)) return;
    of(0x6ace50, self);
    void *const drawer = called<void *>(0x402f70);
    const float full = kept((high(self) - GAUGE_TOP) * in<float>(other<GAUGE_KIND>(self, GAUGE), HOW_FULL) * PART);
    const float tall = kept(high(self) - GAUGE_TOP), across = kept(wide(self));
    const float least = tall > across ? across : tall;
    const Exact middle = wide(self) * 0.5f;
    if (!(0 < least)) return;
    const float right = kept(middle + HALF_BAR), left = kept(middle - HALF_BAR);
    float y = 0;
    int32_t i = 0;
    do {
        float *const line = line_of(drawer, self, y < full ? FULL_COLOUR : EMPTY_COLOUR);
        line[0] = right;
        line[1] = line[3] = kept((Exact)y + GAUGE_TOP);
        line[2] = left;
        y = kept((Exact)++i);
    } while ((Exact)i < least);
}

// ---- 0xaea080 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall round_gauge_drawn(uint8_t *self) {   // a disc line by line, and over it one as large as it is full
    g_repeats_zzzzzzf++;
    constexpr float PART = 0.2f;
    if (!other<GAUGE_KIND>(self, GAUGE)) return;
    of(0x6ace50, self);
    void *const drawer = called<void *>(0x402f70);
    const auto disc = [=](float radius, uint32_t colour, auto y_of) {
        const float middle = kept(wide(self) * 0.5f), across = kept((Exact)radius + radius);
        if (!(0 < across)) return;
        const float square = kept((Exact)radius * radius);
        float at = 0;
        int32_t i = 0;
        do {
            float *const line = line_of(drawer, self, colour);
            const Exact off = (Exact)at - radius;
            const Exact half = raised((Exact)square - off * kept(off), 0.5);
            line[0] = kept(half + middle);
            line[1] = kept(y_of(at));
            line[2] = kept((Exact)middle - half);
            line[3] = kept(y_of(at));
            at = kept((Exact)++i);
        } while ((Exact)i < across);
    };
    const auto room = [self] {
        const float tall = kept(high(self) - GAUGE_TOP), across = kept(wide(self));
        return tall > across ? across : tall;
    };
    disc(kept((Exact)room() * 0.5f), EMPTY_COLOUR, [](float at) { return (Exact)at + GAUGE_TOP; });
    const float full = in<float>(other<GAUGE_KIND>(self, GAUGE), HOW_FULL);
    const float radius = kept((Exact)full * PART * ((Exact)room() * 0.5f));
    disc(radius, FULL_COLOUR, [=](float at) { return (((high(self) - GAUGE_TOP) * 0.5f - radius) + at) + GAUGE_TOP; });
}

// ---- 0x7d4450 ------------------------------------------------------------------------------------------------------------------------------------------------------
Exact made_unit(Place &way, const Place &from) {   // its x and y as floats; z, given back, is not rounded. No length: ahead
    const Exact length = root(((Exact)from.z * from.z + (Exact)from.y * from.y) + (Exact)from.x * from.x);
    if (length == 0) return 1;
    const Exact scale = 1.0f / length;
    way.x = kept((Exact)from.x * scale), way.y = kept((Exact)from.y * scale);
    return scale * from.z;
}
void __fastcall lamp_carried(uint8_t *self) {   // where the hand is, a bit back and up, shining to the side
    g_repeats_zzzzzzf++;
    enum : uint32_t { LAMP = 0x37c, LAMP_KIND = 0x13417cc, HAND = 2, QUARTER_TURN = 0x3fc90fdb };
    constexpr float BACK = 0.25f, UP = 0.3f;
    if (!other<LAMP_KIND>(self, LAMP)) return;
    Matrix hand;
    tell(0x7ce320, self, &hand, (uint32_t)HAND);
    Turn turn = turn_in(hand);
    tell(0xbedd30, &turn, (uint32_t)QUARTER_TURN);
    turn.counted();
    Place side = turn.row(0), up = turn.row(1);
    const Exact side_z = made_unit(side, turn.row(0));
    const Exact back_x = (Exact)side.x * BACK;
    const float back_y = kept((Exact)side.y * BACK), back_z = kept(side_z * BACK);
    const float x = kept(hand[12] - back_x), y = kept((Exact)hand[13] - back_y);
    const Exact z = (Exact)hand[14] - back_z;
    const Place &above = turn.row(1);
    const Exact length = root(((Exact)above.y * above.y + (Exact)above.x * above.x) + (Exact)above.z * above.z);
    Exact up_z = 1;
    if (length != 0) {
        const Exact scale = 1.0f / length;
        up.x = kept((Exact)above.x * scale), up.y = kept((Exact)above.y * scale);
        up_z = scale * above.z;
    }
    const Place place = {kept((Exact)kept((Exact)up.x * UP) + x), kept((Exact)kept((Exact)up.y * UP) + y), kept(up_z * UP + z)};
    tell(0x9d4fc0, other<LAMP_KIND>(self, LAMP), &place);
    tell(0x9d5040, other<LAMP_KIND>(self, LAMP), &turn);
}

// ---- 0xbd6bb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall thrown_flat(void *self, float across, float down) {   // so that numbers on the screen are where things are, a bit behind what is nearest
    g_repeats_zzzzzzf++;
    enum : uint32_t { SETS = 0xb8, GIVES = 0xb4, VIEW = 0xc0 };
    enum Which : uint32_t { WORLD = 0, EYE = 1, SCREEN_OF_IT = 2, PICTURE = 3 };
    constexpr float A_BIT = 1.0001f;
    struct Shown { uint32_t x, y; int32_t wide, high; float least, most; } view;
    alignas(16) Matrix pose = UNMOVED;
    ask(self, SETS, (uint32_t)EYE, &pose);
    pose = UNMOVED;
    ask(self, SETS, (uint32_t)WORLD, &pose);
    const float *const by = ask<const float *>(self, GIVES, (uint32_t)SCREEN_OF_IT);
    const Exact nearest = -1.0f / (Exact)by[10] * by[14] * A_BIT;
    const float z = kept(nearest);
    const float x = kept(nearest / by[0]), y = kept((Exact)z / by[5]);
    ask(self, VIEW, &view);
    Matrix flat = {};
    Exact part = (Exact)x / across;
    flat[0] = kept(part + part);
    part = (Exact)y / down;
    flat[5] = kept(part + part);
    flat[8] = kept(-(Exact)x - (Exact)x / view.wide);
    flat[9] = kept(-(Exact)y - (Exact)y / view.high);
    flat[10] = z;
    flat.all[15] = ONE;
    pose = flat;
    ask(self, SETS, (uint32_t)PICTURE, &pose);
}

// ---- 0x4c5b60 ------------------------------------------------------------------------------------------------------------------------------------------------------
enum Body : uint32_t { BODY = 0x5c, BODY_KIND = 0x12f5300, POSE = 0x70 };
void __thiscall nearest_piece(uint8_t *self, uint8_t *first, float *along, float *aside, uint8_t **which) {   // of those one before another, by their middles; how far along it and to its side
    g_repeats_zzzzzzf++;
    enum : uint32_t { STARTS = 0x1c0 };
    const Place here = in<Matrix>(other<BODY_KIND>(self, BODY), POSE).place();
    float least = 0;
    uint8_t *nearest = nullptr, *piece = first;
    do {
        Place end, start;
        const Place &a = *tell<const Place *>(0x5beb30, piece, &end, 1u);
        const Place &b = *tell<const Place *>(0x5beb30, piece, &start, 0u);
        const float twice_z = kept((Exact)b.z + a.z);
        const float x = kept(((Exact)b.x + a.x) * 0.5f);
        const Exact y = ((Exact)a.y + b.y) * 0.5f, z = (Exact)twice_z * 0.5f;
        const float dx = kept((Exact)here.x - x), dy = kept(here.y - y);
        const Exact dz = here.z - z;
        const Exact distance = (dz * dz + (Exact)dy * dy) + (Exact)dx * dx;
        if (!nearest || distance < least) {
            least = kept(distance);
            nearest = piece;
        }
        piece = piece_before(piece);
    } while (piece && piece != first);
    if (!nearest) return;
    Place start;
    tell(0x5beb30, nearest, &start, 0u);
    const Place off = {kept((Exact)here.x - start.x), kept((Exact)here.y - start.y), kept((Exact)here.z - start.z)};
    Matrix pose;
    tell(0x5c07f0, nearest, &pose, 1u);
    const auto how_far = [&](const Place &way) { return ((Exact)way.z * off.z + (Exact)way.y * off.y) + (Exact)way.x * off.x; };
    if (along) *along = kept(how_far(pose.row(2)) + in<float>(nearest, STARTS));
    if (aside) *aside = kept(how_far(pose.row(0)));
    if (which) *which = nearest;
}

// ---- 0x5f07b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall camera_faces(uint8_t *self, uint32_t anyway) {   // level, towards where it is to look, unless it does already
    g_repeats_zzzzzzf++;
    enum : uint32_t { CAMERA = 0x40, CAMERA_KIND = 0x12f565c, SEEN_FROM = 0xe0, GIVES_POSE = 0x1c, LOOKS_AT = 0x80 };
    constexpr float VERY_NEAR = 0.1f;
    constexpr double NEARLY = 0.7;
    const Matrix pose = *ask<const Matrix *>(other<CAMERA_KIND>(self, CAMERA) + SEEN_FROM, GIVES_POSE);
    Turn turn = turn_in(pose);
    const Place &to = in<Place>(self, LOOKS_AT);
    Exact x = (Exact)to.x - pose[12];
    const float dz = kept((Exact)to.z - pose[14]);
    const Exact square = (Exact)dz * dz + x * x;
    if (square < VERY_NEAR) return;
    const Exact scale = 1.0f / root(square);
    x *= scale;
    const float y = kept(scale * 0.0f);
    const Exact z = scale * dz;
    const Place &ahead = turn.row(2), &up = turn.row(1);
    if (!(uint8_t)anyway && ((Exact)ahead.z * z + (Exact)ahead.y * y) + (Exact)ahead.x * x > NEARLY) return;
    const Place upright = up, side = {kept((Exact)up.y * z - (Exact)up.z * y), kept((Exact)up.z * x - (Exact)up.x * z), kept((Exact)up.x * y - (Exact)up.y * x)};
    tell(0xbed820, &turn, &upright, &side);
    alignas(16) const Matrix faced = placed_at(turn, &pose.all[12]);
    tell(0x5eb1b0, other<CAMERA_KIND>(self, CAMERA), &faced);
}

// ---- 0xacb270 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall colours_laid_out(uint8_t *self) {   // four side by side, two over them that are larger than they are, one below
    g_repeats_zzzzzzf++;
    enum : uint32_t { FIRST = 0x118, FULL_ONE = 0x128, OPEN_ONE = 0x12c, BELOW = 0x130, FULL_PICTURE = 0xf940d4, OPEN_PICTURE = 0xf940bc };
    constexpr float GAP = 3, TOP = 17, BOTTOM = 85, UNDER = 90, X = 100, Y = 50;
    static constexpr float STARTS[] = {0, 1.0f / 6, 1.0f / 3, 0.5f};
    of(0xacb0e0, self);
    for (uint32_t i = 0; i < 4; i++) {
        const Exact each = wide(self) * STARTS[1] - GAP, left = wide(self) * STARTS[i];
        put(child(self, FIRST + i * 4), left, TOP, each + left, BOTTOM);
    }
    const auto pictured = [self](uint32_t which, uint32_t name) {
        {
            const Picture its(name);
            tell(0x6b0230, child(self, which), &its, 1u);
        }
        void *const window = child(self, which);
        put(window, X, Y, wide(window) + X, high(window) + Y);
    };
    pictured(FULL_ONE, FULL_PICTURE);
    pictured(OPEN_ONE, OPEN_PICTURE);
    void *const below = child(self, BELOW);
    put(below, 0, UNDER, wide(below), high(below) + UNDER);
}

// ---- 0xb3ea20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_let_live(uint8_t *self) {   // unless it is out of the world or nowhere at all
    g_repeats_zzzzzzf++;
    enum : uint32_t { HERD = 0x114, HERD_KIND = 0x13cea98, ANIMALS = 0x13ceee8, MIND = 0x10c, THINKS = 4, WAITS = 0x1ec, UNTIL = 0x1f8 };
    constexpr float WORLD_FROM = -999999.875f, WORLD_TO = 999999.875f, HIGH_FROM = -32767.900390625f, HIGH_TO = 32766.900390625f, AT_MOST = -10;
    of(0xb45c30, self);
    if (other<HERD_KIND>(self, HERD)) made_known(other<HERD_KIND>(self, HERD));
    const Place its = of<const Matrix *>(0xb448b0, self)->place();
    const auto is_out = [](float v, float from, float to) { return v < from || v > to; };
    const auto is_none = [](float v) { return v != v; };
    if (is_out(its.x, WORLD_FROM, WORLD_TO) || is_out(its.y, HIGH_FROM, HIGH_TO) || is_out(its.z, WORLD_FROM, WORLD_TO) || is_none(its.x) || is_none(its.y) || is_none(its.z)) return deleted(self);
    tell(0xb718a0, at<void *>(ANIMALS), self);
    if (!in(in<void *>(self, MIND), THINKS)) of(0xb3d8b0, self);
    const float until = kept(luck() * AT_MOST);
    in(self, WAITS) = 0;
    in<float>(self, UNTIL) = until;
}

// ---- 0x50e210 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_between(uint8_t *self, const Matrix *front, const Matrix *back) {   // its box in the middle of the two bogies, turned from one to the other
    g_repeats_zzzzzzf++;
    enum : uint32_t { STATE_OF_IT = 0x384, HAS_NONE = 6, DRAWN = 0x418, BOX_LEAST = 0x790, BOX_MOST = 0x7a0, NEXT_TO_NOTHING = 0x3727c5ac };
    if (in(self, STATE_OF_IT) == HAS_NONE) return;
    const Place &a = front->row(1), &b = back->row(1);
    const Place up = {kept((Exact)kept((Exact)b.x + a.x) * 0.5f), kept(((Exact)b.y + a.y) * 0.5f), kept(((Exact)b.z + a.z) * 0.5f)};
    const Place &to = front->place(), &from = back->place();
    const Place ahead = {kept((Exact)to.x - from.x), kept((Exact)to.y - from.y), kept((Exact)to.z - from.z)};
    Turn turn = UNTURNED;
    turn.square(&ahead, &up);
    turn.times = 0;
    const float middle_x = kept((Exact)kept((Exact)from.x + to.x) * 0.5f), middle_y = kept(((Exact)from.y + to.y) * 0.5f);
    const Exact middle_z = ((Exact)from.z + to.z) * 0.5f;
    const Place &least = in<Place>(self, BOX_LEAST), &most = in<Place>(self, BOX_MOST);
    const float centre_x = kept(((Exact)most.x + least.x) * 0.5f), twice_z = kept((Exact)most.z + least.z);
    const Exact centre_y = ((Exact)most.y + least.y) * 0.5f, centre_z = (Exact)twice_z * 0.5f;
    const Place &side = turn.row(0), &above = turn.row(1), &along = turn.row(2);
    const float forth_x = kept(centre_z * along.x), forth_y = kept(centre_z * along.y);
    const Exact forth_z = centre_z * along.z, high_x = centre_y * above.x, high_y = centre_y * above.y;
    const float high_z = kept(centre_y * above.z), side_y = kept((Exact)side.y * centre_x), side_z = kept((Exact)side.z * centre_x);
    const float x = kept((Exact)centre_x * side.x + high_x);
    const Exact y = side_y + high_y;
    const float z = kept((Exact)side_z + high_z);
    const Place off = {kept((Exact)x + forth_x), kept(y + forth_y), kept(z + forth_z)};
    const Place place = {kept((Exact)middle_x - off.x), kept((Exact)middle_y - off.y), kept(middle_z - off.z)};
    alignas(16) const Matrix pose = placed_at(turn, &place);
    tell(0x869400, in<void *>(self, DRAWN), &pose);
    tell(0x868000, in<void *>(self, DRAWN), (uint32_t)NEXT_TO_NOTHING);
}

// ---- 0x5703e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pushed { uint32_t unknown0; int32_t many; int32_t others; float by, heavy, grip; };
void __thiscall brake_pushes(uint8_t *self, const uint8_t *track, Pushed *all) {   // a train on a braking piece, until it is as slow as it is to be
    g_repeats_zzzzzzf++;
    enum : uint32_t { KIND = 0x60, BRAKES = 0xd, SPEED = 0x70, TRAINS = 0x78, IS_OFF = 0x1c0, IS_WORKING = 0x284, SPEED_TO_BE = 0x288, STRENGTH = 0x28c, IS_ALONE = 0x2e0, PIECE_KIND = 0x10, TRAIN_AT = 0x44 };
    enum PieceKind : uint32_t { PLAIN = 0, SLOWS = 6, SLOWS_LESS = 7, LETS_GO = 0xe };
    self[IS_ALONE] = 0;
    if (in(self, KIND) != BRAKES || self[IS_OFF] || !(all->many > 0 || all->others > 0)) {
        self[IS_WORKING] = 0;
        return;
    }
    of(0x56b690, self);
    const float speed = in<float>(self, SPEED), to_be = in<float>(self, SPEED_TO_BE), strength = in<float>(self, STRENGTH);
    const int32_t trains = in<int32_t>(self, TRAINS);
    float by = strength;
    const auto shared = [&](double part) {   // (less for each train after the first)
        if (trains > 1 && speed >= 0) by = kept(raised(part, (Exact)(trains - 1)) * by);
    };
    const auto pushes = [&] { all->by = kept((Exact)by + all->by); };
    const auto goes_on = [&](float how) { return (how > 0 && speed < to_be) || (how < 0 && speed > to_be); };
    switch (in((void *)track, PIECE_KIND)) {
        case PLAIN: break;
        case SLOWS: shared(0.89999997615814209); break;
        case SLOWS_LESS: shared(0.94999998807907104); break;
        case LETS_GO:
            if (goes_on(strength)) pushes();
            return;
        default:
            if (trains) return;
    }
    if (!all->many) self[IS_ALONE] = 1;
    if (!goes_on(to_be)) return;
    if (!all->many) {
        const auto fastest = [self] { return of<Exact>(0x5a15c0, other<TRAIN>(self, TRAIN_AT)); };
        if (in<float>(self, STRENGTH) > 0 && in<float>(self, SPEED) < 0 && -fastest() < in<float>(self, SPEED)) return;
        if (in<float>(self, STRENGTH) < 0 && in<float>(self, SPEED) > 0 && fastest() > in<float>(self, SPEED)) return;
    }
    pushes();
}

// ---- 0xbafef0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sparks_go_on(uint8_t *self, float time) {   // and every fifteen seconds those near it are told, on both sides
    g_repeats_zzzzzzf++;
    enum : uint32_t { WATER = 0x1cc, SOUNDS = 0x140, SINCE = 0x220, OWNER = 0x1f0, OWNER_KIND = 0x1306c44, NEWS_OF_IT = 0x40, NEWS = 0xf9dba0, ANIMALS = 0x13ceee8 };
    constexpr float EVERY = 15, BESIDE = 56, REACH = 60;
    tell(0x4c0450, self, time);
    tell(0x4de250, self + SOUNDS, kept(of<Exact>(0x4c3610, in<void *>(self, WATER))));
    const Exact now = (Exact)time + in<float>(self, SINCE);
    in<float>(self, SINCE) = kept(now);
    if (!(now > EVERY)) return;
    in(self, SINCE) = 0;
    struct { uint32_t table, unknown4[0x40], none; void *who; uint32_t what; } news;
    static_assert(offsetof(decltype(news), none) == 0x104);
    uint8_t *const owner = other<OWNER_KIND>(self, OWNER);
    news.who = owner ? owner + NEWS_OF_IT : nullptr;
    news.what = of(0xbaef20, self);
    news.none = 0;
    news.table = NEWS;
    for (uint32_t side = 0; side < 2; side++) {
        Matrix pose;
        tell(0xbae8e0, self, side, &pose);
        const auto beside = [&pose](uint32_t i) { return kept((((Exact)pose[8 + i] + pose[4 + i]) * 0.0f - (Exact)pose[i] * BESIDE) + pose[12 + i]); };
        const Place place = {beside(0), beside(1), beside(2)};
        tell(0xb75820, at<void *>(ANIMALS), &place, REACH, &news);
    }
}

// ---- 0x454cb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Light {
    uint32_t kind, unknown4;
    float colour[4], glint[4], shade[4];
    uint32_t unknown38[2];
    Place place;
    uint32_t unknown4C;
    Place way;
    uint32_t unknown5C, reach[7];
    uint8_t casts;
};
static_assert(offsetof(Light, place) == 0x40 && offsetof(Light, way) == 0x50 && offsetof(Light, casts) == 0x7c);
void __cdecl two_lights_only() {   // dim, from two sides; all others off
    g_repeats_zzzzzzf++;
    enum : uint32_t { SAYS_MOST = 0x14, SETS = 0x88, LIT = 0x8c, FAR_OFF = 3 };
    constexpr float DIM = 0.12941177189350128f;
    static constexpr Place WAYS[] = {{8, 7, 10}, {-10, -7, -8}};
    void *const device = at<void *>(SCREEN);
    const int32_t many = ask<int32_t>(device, SAYS_MOST, 1u);
    int32_t i = 0;
    for (; i < 2; i++) {
        const Place &way = WAYS[i];
        const float scale = kept(1.0f / root(((Exact)way.x * way.x + (Exact)way.y * way.y) + (Exact)way.z * way.z));
        Light light = {FAR_OFF, FAR_OFF, {DIM, DIM, DIM, 1}, {}, {0, 0, 0, 1}, {}, {}, 0, {kept((Exact)scale * way.x), kept((Exact)scale * way.y), kept((Exact)scale * way.z)}, 0, {}, 0};
        ask(device, SETS, i, &light);
        ask(device, LIT, i, 1u);
    }
    for (; i < many; i++) ask(device, LIT, i, 0u);
}

// ---- 0x5864e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall path_before_door(uint8_t *self, int32_t which) {   // of a building's doors: the path on the square that the door leads to
    g_repeats_zzzzzzf++;
    enum : uint32_t { ITS_PLACE = 0x1d4, ITS_ATTRACTION = 0x94, X = 0xa0, Z = 0xa4, HEIGHT = 0xa8, WAY = 0xac, POSE_OF_IT = 0xf0 };
    constexpr float BEFORE_IT = 4;
    static constexpr uint32_t WAYS[] = {2, 0, 3, 1};
    uint8_t *const attraction = other<ATTRACTION>(other<PLACED>(self, ITS_PLACE), ITS_ATTRACTION);
    if (!attraction) return 0;
    Matrix room;
    const Matrix &door = *tell<const Matrix *>(0x585870, self, &room, which);
    const auto before = [&door](uint32_t i) { return (((Exact)door[4 + i] + door[i]) * 0.0f + (Exact)door[8 + i] * BEFORE_IT) + door[12 + i]; };
    const Exact x = before(0), y = before(1), z = before(2);
    const Matrix &pose = in<Matrix>(attraction, POSE_OF_IT);
    const auto in_park = [&](uint32_t i) { return kept(((z * pose[8 + i] + y * pose[4 + i]) + x * pose[i]) + pose[12 + i]); };
    const Place place = {in_park(0), in_park(1), in_park(2)};
    tell(0x71b370, called<void *>(0x40a010), &place, 0u);
    const uint32_t way = WAYS[(in(attraction, WAY) - which) & 3], height = in(attraction, HEIGHT), its_z = in(attraction, Z), its_x = in(attraction, X);
    return tell(0x71c730, called<void *>(0x40a010), its_x, its_z, way, height);
}

// ---- 0x98bc80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall balloon_view_begun(uint8_t *self) {   // behind what it follows and a bit over the ground there, or over what stands on it
    g_repeats_zzzzzzf++;
    enum : uint32_t { FOLLOWS = 0x40, FOLLOWS_KIND = 0x1341354, PLACE = 0x130, ROUND = 0x230, EYE = 0x220, GOAL = 0x240, MOVES = 0x250, PAUSES = 0x215, WAS_PAUSED = 0x217, IS_PAUSED = 0x10edcf8, PAUSE = 0x48, OWN = 0xc, BEGINS = 0x14, HEIGHTS = 0x7c };
    constexpr float BEHIND = -50, OVER_IT = 2.5f, NONE = 9.99999968e-21f;
    Place way = {0, 0, BEHIND};
    const float round = in<float>(self, ROUND);
    const Exact turned = root((Exact)round * round);
    if (!(turned < NONE)) {
        const float much = kept(turned);
        const Exact scale = 1.0f / (Exact)much, none = scale * 0.0f;
        const Place axis = {kept(none), kept(scale * round), kept(none)};
        tell(0xbfb0b0, &way, &axis, much);
    }
    const Place &from = in<Place>(other<FOLLOWS_KIND>(self, FOLLOWS), PLACE);
    Place &eye = in<Place>(self, EYE);
    const Place to = {kept((Exact)from.x + way.x), kept((Exact)from.y + way.y), kept((Exact)from.z + way.z)};
    eye.z = to.z, eye.x = to.x, eye.y = to.y;
    const float ground = kept(tell<Exact>(0x8f6760, in<void *>(called<void *>(0x40a090), HEIGHTS), to.x, to.z, 0u));
    float over = 0;
    const float z = eye.z, x = eye.x;
    const bool is_over = tell<uint8_t>(0x93e7d0, called<void *>(0x436770), x, z, &over, 0u) != 0;
    eye.y = kept((Exact)(is_over && !(over < ground) ? over : ground) + OVER_IT);
    in<Bits>(self, GOAL) = in<Bits>(other<FOLLOWS_KIND>(self, FOLLOWS), PLACE);
    in<Bits>(self, MOVES) = {0, 0, 0};
    if (self[PAUSES]) {
        self[PAUSES] = 0;
        self[WAS_PAUSED] = at(IS_PAUSED) != 0;
        ((void(__fastcall *)(uint32_t, uint32_t))0x4797b0)(PAUSE, 0);
    }
    ask(self + OWN, BEGINS);
}

// ---- 0x4b7360 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall list_laid_out(uint8_t *self) {   // the title at the right, two lists below side by side, what is chosen at their foot
    g_repeats_zzzzzzf++;
    enum : uint32_t { TITLE = 0xfc, SIZE_OF_IT = 0xf4, LEFT_LIST = 0x124, RIGHT_LIST = 0x128, PICTURES = 0x12c, BUTTON = 0x130, NAME = 0x134, ALL = 0x158, ROW = 0x140, SCALE = 0x144, LEFT_X = 0x148, LEFT_WIDE = 0x14c, RIGHT_X = 0x150, RIGHT_WIDE = 0x154 };
    constexpr float LEAST_TITLE = 150, LEAST_LIST = 250, HEAD = 61, FOOT = 24, GAP = 8, BIG = 32, EDGE_OF_IT = 9;
    const float across = kept(wide(self)), down = kept(high(self));
    const auto title_size = [self](uint32_t which) {
        Place room;
        return ask<const float *>(child(self, TITLE), SIZE_OF_IT, &room)[which];
    };
    const float its_wide = title_size(0), side = its_wide < LEAST_TITLE ? LEAST_TITLE : its_wide, low = title_size(1);
    in<float>(self, ROW) = 16;
    in<float>(self, SCALE) = 1;
    const float tall = kept(((((((Exact)down - FOOT) - low) - GAP) - GAP) - BIG - 20.0f) - EDGE_OF_IT);
    const float title_x = kept((Exact)across - side), button_x = kept(((Exact)across - BIG) - EDGE_OF_IT);
    const Exact first = (Exact)tall + HEAD, second = first + FOOT;
    const float lists_end = kept(first), chosen_end = kept(second), title_y = kept(second + GAP);
    const float large = LEAST_LIST < side ? side : LEAST_LIST;
    const float right_x = kept(((Exact)across - large) - 4.0f);
    in<float>(self, RIGHT_WIDE) = large;
    in<float>(self, LEFT_WIDE) = in<float>(self, RIGHT_X) = right_x;
    in(self, LEFT_X) = 0;
    put(child(self, TITLE), title_x, title_y, (Exact)side + title_x, (Exact)title_y + low);
    put(child(self, PICTURES), 2, 63, ((Exact)across - 4.0f) + 2.0f, ((Exact)tall - 4.0f) + 63.0f);
    put(child(self, LEFT_LIST), in<float>(self, LEFT_X), lists_end, (Exact)in<float>(self, LEFT_X) + right_x, chosen_end);
    put(child(self, RIGHT_LIST), in<float>(self, RIGHT_X), lists_end, (Exact)in<float>(self, RIGHT_X) + large, chosen_end);
    put(child(self, BUTTON), button_x, 9, (Exact)button_x + BIG, 41);
    put(child(self, NAME), 0, 9, (Exact)button_x - 2.0f, 41);
    put(child(self, ALL), 0, HEAD, across, lists_end);
}

// ---- 0x4ef6c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_view_before(uint8_t *self, uint8_t *train) {   // from where the car is not yet, looking at where it goes
    g_repeats_zzzzzzf++;
    enum : uint32_t { RIDE_OF_IT = 0x5d4, HOW_LONG = 0x108, CARS = 0x40, FIRST_CAR = 0x94, TURN = 0x700, EYE = 0x6f0, HALF = 0x3f000000 };
    constexpr float BEFORE_IT = 6, OVER_IT = 1.5f, PART = 0.660000026f;
    Bits words;
    Place &eye = (Place &)words;
    Turn there = UNTURNED, ahead = UNTURNED;
    Place to;
    float unused;
    void *const ride = in<void *>(self, RIDE_OF_IT);
    const float length = in<float>(ride, HOW_LONG);
    const float along = kept((BEFORE_IT > length ? (Exact)0 : (Exact)length) - BEFORE_IT);
    if (!tell<uint8_t>(0x5da220, ride, along, 0u, &eye, &there, &unused, (uint32_t)HALF, 0u, 0u, 0u, 0u, 0u)) tell(0x5c58b0, train, 1u, &eye, &there);
    const Exact part = of<Exact>(0xbc78f0, ask<void *>(train + CARS, FIRST_CAR)) * PART;
    tell(0x5c4eb0, train, kept(part), &to, &ahead, (uint32_t)HALF, 0u, 0u, 0u, 0u, 0u);
    const Place &over = there.row(1), &later = ahead.row(1);
    const float up_z = kept((Exact)over.z * OVER_IT);
    eye.x = kept((Exact)over.x * OVER_IT + eye.x);
    eye.y = kept((Exact)over.y * OVER_IT + eye.y);
    eye.z = kept((Exact)eye.z + up_z);
    const Place up = {kept((Exact)later.x + over.x), kept((Exact)later.y + over.y), kept((Exact)later.z + over.z)};
    const Place way = {kept((Exact)to.x - eye.x), kept((Exact)to.y - eye.y), kept((Exact)to.z - eye.z)};
    Turn &turn = in<Turn>(self, TURN);
    turn.square(&way, &up);
    turn.times = 0;
    in<Bits>(self, EYE) = words;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xaebd40[] = {0x83, 0xec, 0x2c, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x00, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZZZZF::BarGaugeDrawn", 0xaebd40, first_0xaebd40, (&bar_gauge_drawn), &g_repeats_zzzzzzf);
static const uint8_t first_0xaea080[] = {0x83, 0xec, 0x2c, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x00, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZZZZF::RoundGaugeDrawn", 0xaea080, first_0xaea080, (&round_gauge_drawn), &g_repeats_zzzzzzf);
static const uint8_t first_0x7d4450[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc8, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZZZF::LampCarried", 0x7d4450, first_0x7d4450, (&lamp_carried), &g_repeats_zzzzzzf);
static const uint8_t first_0xbd6bb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x6c, 0x56, 0x8b, 0xf1, 0x8b, 0x06};
REWRITE("RepeatsZZZZZZF::ThrownFlat", 0xbd6bb0, first_0xbd6bb0, (&thrown_flat), &g_repeats_zzzzzzf);
static const uint8_t first_0x4c5b60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZF::NearestPiece", 0x4c5b60, first_0x4c5b60, (&nearest_piece), &g_repeats_zzzzzzf);
static const uint8_t first_0x5f07b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc8, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZZZF::CameraFaces", 0x5f07b0, first_0x5f07b0, (&camera_faces), &g_repeats_zzzzzzf);
static const uint8_t first_0xacb270[] = {0x6a, 0xff, 0x68, 0x80, 0x96, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZF::ColoursLaidOut", 0xacb270, first_0xacb270, (&colours_laid_out), &g_repeats_zzzzzzf);
static const uint8_t first_0xb3ea20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x57, 0x8b, 0xf1, 0xe8};
REWRITE("RepeatsZZZZZZF::AnimalLetLive", 0xb3ea20, first_0xb3ea20, (&animal_let_live), &g_repeats_zzzzzzf);
static const uint8_t first_0x50e210[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZF::CarBetween", 0x50e210, first_0x50e210, (&car_between), &g_repeats_zzzzzzf);
static const uint8_t first_0x5703e0[] = {0x55, 0x56, 0x8b, 0xf1, 0x83, 0x7e, 0x60, 0x0d, 0xc6, 0x86, 0xe0, 0x02, 0x00, 0x00};
REWRITE("RepeatsZZZZZZF::BrakePushes", 0x5703e0, first_0x5703e0, (&brake_pushes), &g_repeats_zzzzzzf);
static const uint8_t first_0xbafef0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x68, 0x01, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZF::SparksGoOn", 0xbafef0, first_0xbafef0, (&sparks_go_on), &g_repeats_zzzzzzf);
static const uint8_t first_0x454cb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZF::TwoLightsOnly", 0x454cb0, first_0x454cb0, (&two_lights_only), &g_repeats_zzzzzzf);
static const uint8_t first_0x5864e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x8b, 0xd9, 0x8a, 0x83};
REWRITE("RepeatsZZZZZZF::PathBeforeDoor", 0x5864e0, first_0x5864e0, (&path_before_door), &g_repeats_zzzzzzf);
static const uint8_t first_0x98bc80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0xd9};
REWRITE("RepeatsZZZZZZF::BalloonViewBegun", 0x98bc80, first_0x98bc80, (&balloon_view_begun), &g_repeats_zzzzzzf);
static const uint8_t first_0x4b7360[] = {0x83, 0xec, 0x4c, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x8e};
REWRITE("RepeatsZZZZZZF::ListLaidOut", 0x4b7360, first_0x4b7360, (&list_laid_out), &g_repeats_zzzzzzf);
static const uint8_t first_0x4ef6c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd8, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZZZF::RideViewBefore", 0x4ef6c0, first_0x4ef6c0, (&ride_view_before), &g_repeats_zzzzzzf);
