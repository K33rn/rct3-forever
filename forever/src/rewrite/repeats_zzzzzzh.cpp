// Cameras led and swung, a gull on its way, gauges, lists on a line of time, trails, cells seen through fog, slopes underfoot, poses, panels laid out, clouds of particles, what is under the pointer
// (tested by tools/equiv/tests/repeats_zzzzzzh.inc).
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzh;

enum Device : uint32_t { SETS = 0xb8, DRAWN_WITH = 0xac, HOW_IS = 0xa0, MADE_HOW = 0xa4, DRAWN = 0x44 };

// ---- 0x8b79c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
float held_in(float angle, float least, float most) { return angle > most ? most : angle < least ? least : angle; }
void __thiscall hand_camera_led(uint8_t *self, float) {   // behind and over the one it goes with, not into the ground
    g_repeats_zzzzzzh++;
    enum : uint32_t { WITH = 0x3c, WITH_KIND = 0x13112f0, ENDS = 8, ENDED = 0x18, LEAN = 0x28, SWING = 0x2c, DISTANCE = 0x30, CAMERA = 0x5c };
    enum : uint32_t { SKELETON = 0x84, POSE_OF = 8, HEAD = 0xf8, HAND = 0x104, ITS_ANGLES = 0xa8, GROUND = 0x7c };
    constexpr float MOST = 0.942477882f, LEAST_SWING = -0.314159274f, HIGHER = 0.5f, PART = 0.75f;
    if (!other<WITH_KIND>(self, WITH)) {
        ask(self + ENDS, ENDED, 1u);
        return;
    }
    const auto pose_of = [self](uint32_t bone) {
        uint8_t *const with = other<WITH_KIND>(self, WITH);
        uint8_t *const skeleton = in<uint8_t *>(of<void *>(0x833850, with), SKELETON) + 8;
        Matrix pose;
        ask(skeleton, POSE_OF, &pose, in(with, bone));
        return pose;
    };
    const Matrix head = pose_of(HEAD);
    const Place eye = {head[12], kept((Exact)head[13] + HIGHER), head[14]};
    pose_of(HAND);
    Turn turn = turn_in(head);
    in<float>(self, LEAN) = held_in(in<float>(self, LEAN), -MOST, MOST);
    in<float>(self, SWING) = held_in(in<float>(self, SWING), LEAST_SWING, MOST);
    const Bits angles = {in(self, LEAN), in(self, SWING), 0};
    tell(0xbedd30, &turn, kept(-(Exact)in<float>(self, SWING)));
    turn.counted();
    const Exact distant = (Exact)in<float>(self, DISTANCE) * in<float>(self, DISTANCE);   // (twice as far is four times as far)
    const Place &ahead = turn.row(2);
    const Exact back_x = ahead.x * distant * PART, back_y = (Exact)kept(ahead.y * distant) * PART;
    const float back_z = kept((Exact)kept(ahead.z * distant) * PART);
    Place place = {kept(eye.x - back_x), kept(eye.y - back_y), kept((Exact)eye.z - back_z)};
    const Exact ground = tell<Exact>(0x8f6760, in<void *>(called<void *>(0x40a090), GROUND), place.x, place.z, 0u) + HIGHER;
    if (place.y < ground) {
        place.y = kept(ground);
        const Place way = {kept((Exact)eye.x - place.x), kept((Exact)eye.y - place.y), kept((Exact)eye.z - place.z)};
        turn.square(&way, turn.rows[1]);
        turn.times = 0;
    }
    uint8_t *const with = other<WITH_KIND>(self, WITH);
    in(with, ITS_ANGLES) = angles.x, in(with, ITS_ANGLES + 4) = angles.y;
    camera_put(self + CAMERA, *(const Bits *)&place);
    camera_turned(self + CAMERA, turn);
}

// ---- 0xa13340 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall gull_goes(uint8_t *self, float time) {   // away to one side, lower when it can; then after the wing of the one it follows
    g_repeats_zzzzzzh++;
    enum : uint32_t { STATE = 0x68, STAGE = 0x6c, PLACE = 0xb0, FLAPS = 0xc4, FLAPS_FOR = 0xc8, HAS_FLAPPED = 0xcc, FLAPS_TIMES = 0xd4, GOAL = 0xf0, HAS_LEFT = 0x15c, HIGH = 0x158, RIGHT_ONE = 0x13c, LEFT_ONE = 0x120 };
    enum : uint32_t { FLIES = 0x200, GULL = 0x1342680, POSE = 0x80, ONE_SIDE = 0x10f1fa0, OTHER_SIDE = 0x10f1fb0, NOW = 0x48, SINCE = 0x54 };
    enum Stage : uint32_t { STARTS, LEAVES, WAITS, RIGHT_OF, LEFT_OF };
    constexpr float LOW = 10, DEGREE = 0.0111111114f, QUICKER = 4, SELDOM = -0.0299999993f, BEHIND = 0.6f, ASIDE = 0.9f;
    const Exact flaps_for = luck();
    if (in(self, FLAPS) != 2) {
        in<float>(self, FLAPS_FOR) = kept(flaps_for);
        in(self, FLAPS) = 2, self[HAS_FLAPPED] = 1, in(self, FLAPS_TIMES) = 0;
    }
    uint32_t &state = in(self, STATE), &stage = in(self, STAGE);
    if (state == FLIES && stage == WAITS) stage = STARTS;
    if (state == FLIES && stage == STARTS && !self[HAS_LEFT]) {
        if (of<uint8_t>(0xa113d0, self)) of(0xa11680, self);
        if (of<uint8_t>(0xa114a0, self)) of(0xa11570, self);
        self[HAS_LEFT] = 1;
    }
    if (state == FLIES && stage == STARTS) {
        uint8_t *const now = times();
        const float quarters = kept(((Exact)in<float>(now, NOW) - in<float>(now, SINCE)) * DEGREE);
        const int32_t eighth = whole(kept(below(quarters))) / 4 % 8;
        in<Bits>(self, GOAL) = at<Bits>(eighth < 4 ? ONE_SIDE : OTHER_SIDE);
        stage = LEAVES;
    }
    if (state != FLIES) return;
    if (stage == LEAVES && in<float>(self, HIGH) < LOW) {
        const Bits from = in<Bits>(self, PLACE);
        const Place down = {0, -1, 0};
        Place met;
        if (void *const there = tell<void *>(0x944250, called<void *>(0x436770), &from, &down, &met)) tell(0xa12ee0, self, there);
    }
    if (state != FLIES) return;
    if (stage == LEAVES) {
        if (!tell<uint8_t>(0xa0f990, self, self + GOAL, kept((Exact)time * QUICKER))) {
            of(0xa12990, self);
            return;
        }
        const Exact chance = luck();
        if (e_to((Exact)time * SELDOM) < chance) of(0xa123b0, self);
    }
    const auto beside = [=, &stage](void *with, bool is_right) {
        if (!with) {
            stage = STARTS;
            return;
        }
        const Matrix &pose = in<Matrix>(with, POSE);
        const auto part = [&](uint32_t axis) {
            const Exact behind = (Exact)pose[4 + axis] * 0.0f - (Exact)pose[8 + axis] * BEHIND, aside = (Exact)pose[axis] * ASIDE;
            return is_right ? behind + aside + pose[12 + axis] : axis ? behind - aside + pose[12 + axis] : behind + pose[12] - aside;
        };
        const Place to = {kept(part(0)), kept(part(1)), kept(part(2))};
        tell(0xa0ffe0, self, &to, time);
    };
    if (state != FLIES) return;
    if (stage == RIGHT_OF) beside(other<GULL>(self, RIGHT_ONE), true);
    if (state != FLIES || stage != LEFT_OF) return;
    beside(other<GULL>(self, LEFT_ONE), false);
}

// ---- 0xacef90 ------------------------------------------------------------------------------------------------------------------------------------------------------
float *corners_of(void *drawer, void *window, uint32_t many, uint32_t colour) {   // over a window: {x, y} each to be filled in
    const Rect all = {0, 0, kept(wide(window)), kept(high(window))};
    return tell<float *>(0x695e80, drawer, &all, many, &colour);
}
void __fastcall slanted_gauge_drawn(uint8_t *self) {   // what fills it as lines leaning as far as it says, white marks, a black one where it is
    g_repeats_zzzzzzh++;
    enum : uint32_t { GAUGE = 0xe8, GAUGE_KIND = 0x13ce434, LEANS = 0x40, FILL = 0xff99ccff, WHITE = 0xffffffff, BLACK = 0xff000000 };
    constexpr float TOP = 18;
    if (!other<GAUGE_KIND>(self, GAUGE)) return;
    of(0x6ace50, self);
    void *const drawer = called<void *>(0x402f70);
    const float tall = kept(high(self) - TOP), across = kept(wide(self));
    const float least = tall > across ? across : tall;
    const float left = kept(wide(self) * 0.5f - (Exact)least * 0.25f), leans = in<float>(other<GAUGE_KIND>(self, GAUGE), LEANS);
    const int32_t lines = whole(least);
    const float all = kept((Exact)lines), slope = kept((Exact)leans - 1.0f);
    for (int32_t i = 0; i < lines; i++) {
        float *const line = corners_of(drawer, self, 2, FILL);
        const Exact down = (Exact)i / all;
        const float aside = kept(slope * down);
        const Exact y = down * least + TOP;
        line[0] = kept((Exact)left - (Exact)least * aside);
        line[1] = kept(y);
        line[2] = kept(((Exact)aside + 0.5f) * least + left);
        line[3] = kept(y);
    }
    const float right = kept((Exact)least * 0.5f + left), bottom = kept((Exact)least + TOP);
    const auto outlined = [=](Exact leaning, float *corner) {
        corner[0] = kept((Exact)left - (Exact)least * leaning), corner[1] = bottom;
        corner[2] = left, corner[3] = TOP;
        corner[4] = right, corner[5] = TOP;
        corner[6] = kept((leaning + 0.5f) * least + left), corner[7] = bottom;
    };
    for (int32_t tenths = 10; tenths < 25; tenths += 5) {
        float *const corners = corners_of(drawer, self, 4, WHITE);
        const volatile int32_t now = tenths;   // (reckoned as the FPU is set, not beforehand)
        outlined((Exact)now * 0.1f - 1.0f, corners);
    }
    float *const corners = corners_of(drawer, self, 4, BLACK);
    outlined((Exact)leans - 1.0f, corners);
}

// ---- 0x99e8e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lines_of_time_laid_out(uint8_t *self) {   // a bar for each from when it begins, as long as it lasts; under them those of what is chosen
    g_repeats_zzzzzzh++;
    enum : uint32_t { MODEL = 0xf4, BARS = 0xe8, SCALE = 0xdc, ROW_HIGH = 0x13413b0, BARS_MANY = 0xec, LAST = 0x108, CURSOR = 0x104, PAPER = 0xe0, WIDEST = 0x114 };
    enum : uint32_t { BAR = 0x18c, WHICH = 0x194, SHOWS_IT = 0xfc, LASTS = 0xf4, STARTS = 0x30, ROW = 0x3c, CHOSEN = 0x98, CHOSEN_KIND = 0x13ce5ec, PARTS = 0x4c, PART_SIZE = 0x1c, PART_KIND = 0x13ce600, PART_LASTS = 0xbc };
    enum : uint32_t { DOWN = 0x164, ALONG = 0x168, VIEW = 0x158, ROW_NOW = 0x1b8 };
    struct Point { float x, y; };
    if (!in(self, MODEL)) return;
    const auto model = [self] { return in<uint8_t *>(self, MODEL); };
    const auto line = [self](int32_t i) { return in<uint8_t *>(in<uint8_t **>(self, BARS)[i], 4); };
    const auto bar = [=](int32_t i) { return in<void *>(line(i), BAR); };
    const auto row_high = [] { return (Exact)at<float>(ROW_HIGH); };
    const auto on_paper = [self](const Point &from) {
        Point to;
        tell(0x99c2a0, self, &to, &from);
        return to;
    };
    float widest = 0;
    int32_t last = 0;
    const int32_t many = of<int32_t>(0x989080, model());
    for (int32_t i = 0; i < many; i++) {
        void *const its = bar(i);
        if (in<int32_t>(line(i), WHICH) < 0) {
            hidden(its);
            continue;
        }
        ask(its, SHOWS_IT, model());
        uint8_t *const track = tell<uint8_t *>(0x989090, model(), in(line(i), WHICH));
        const int32_t row = in<int32_t>(track, ROW);
        const float lasts = kept(ask<Exact>(bar(i), LASTS)), starts = in<float>(track, STARTS), down = kept(row * row_high());
        last = last < row ? row : last;
        const Exact room = (Exact)lasts * in<float>(self, SCALE) + 4.0f;
        const float across = room < row_high() ? at<float>(ROW_HIGH) : kept(room);
        const Point to = on_paper({kept((Exact)starts * in<float>(self, SCALE) - 2.0f), down});
        const float right = kept((Exact)to.x + across);
        put_and_shown(bar(i), to.x, to.y, right, to.y + row_high());
        if (right > widest) widest = right;
    }
    if (other<CHOSEN_KIND>(model(), CHOSEN)) {
        float starts = 0;
        uint8_t *const parts = of<uint8_t *>(0x98a670, model()) + PARTS;
        for (int32_t i = many; i < in<int32_t>(self, BARS_MANY); i++) {
            const float lasts = in<float>(other<PART_KIND>(in<uint8_t *>(parts, 0) + (i - many) * PART_SIZE, 0), PART_LASTS);
            const float across = kept((Exact)lasts * in<float>(self, SCALE));
            const Point to = on_paper({kept((Exact)starts * in<float>(self, SCALE)), 0});
            const Exact end = (Exact)to.x + across;
            const float right = kept(end);
            if (end > widest) widest = right;
            ask(bar(i), SHOWS_IT, model());
            put_and_shown(bar(i), to.x, to.y, right, to.y + row_high());
            starts = kept((Exact)lasts + starts);
        }
    }
    enum : int32_t { SPARE = 9 };
    const int32_t rows = in<int32_t>(self, LAST) = last + SPARE;
    {
        void *const cursor = child(self, CURSOR);
        const float left = in<float>(cursor, X0), top = in<float>(cursor, Y0);
        put(cursor, left, top, (Exact)left + 2.0f, rows * row_high() + top);
    }
    uint8_t *const paper = in<uint8_t *>(self, PAPER);
    void *const down = child(paper, ALONG);
    const Exact all_rows = in<int32_t>(self, LAST);
    in<float>(paper, ROW_NOW) = kept(all_rows);
    tell(0x6a4b10, down, 16.0f, kept(all_rows * row_high()), kept(row_high() * 7.0f));
    const float all_wide = kept(wide(self) + widest + 1.0f);
    in<float>(self, WIDEST) = all_wide;
    uint8_t *const same_paper = in<uint8_t *>(self, PAPER);
    tell(0x6a4b10, child(same_paper, DOWN), 0u, all_wide, kept(wide(child(same_paper, VIEW))));
}

// ---- 0x9640f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall trails_drawn(uint8_t *self, uint8_t is_faint) {   // each a strip of two sides and a fold, waving, gone after some seconds
    g_repeats_zzzzzzh++;
    enum : uint32_t { DRAWER = 0x1106c60, STILL = 0x10f2fa0, ALL = 8, IN_USE_MANY = 0x10, PICTURE = 0x20, FAINT_PICTURE = 0x3c, SIZE = 0x1018, POINT_MASK = 0x7f };
    constexpr float LASTS = 4.29999971f, THIRD = 0.333333343f, WAVES = 0.833333313f, ALONG_WAVE = 0.555555582f;
    struct Point { Place at, side; float since; uint32_t unknown; };
    struct Trail { uint8_t is_used; uint32_t unknown; int32_t first, end; float now; uint32_t unknown14; Point points[0x80]; };
    static_assert(sizeof(Trail) == SIZE);
    struct Corner { Place at; uint32_t colour; float u, v; };
    void *const drawer = at<void *>(DRAWER);
    of(0x445270, drawer);
    placed_as(at<void *>(SCREEN), OF_WORLD, (const void *)STILL);
    const uint32_t picture = in(self, is_faint ? (uint32_t)FAINT_PICTURE : (uint32_t)PICTURE);
    const float strength = is_faint ? 0.1f : 0.8f;
    int32_t seen = 0;
    if (in<int32_t>(self, IN_USE_MANY) > 0) {
        uint32_t offset = 0;
        do {
            const Trail &trail = *(const Trail *)(in<uint8_t *>(self, ALL) + offset);
            offset += SIZE;
            if (!trail.is_used) continue;
            seen++;
            if (((trail.end - trail.first) & POINT_MASK) <= 1) continue;
            Corner one = {}, two = {}, fold = {};
            for (int32_t i = trail.first; i < *(const volatile int32_t *)&trail.end; i++) {
                const Corner one_before = one, two_before = two, fold_before = fold;
                const Point &point = trail.points[i & POINT_MASK];
                const float age = kept((Exact)trail.now - point.since);
                const float left_of_it = kept(((Exact)LASTS - age) * THIRD);
                const float some = 0 < left_of_it ? left_of_it : 0;
                const float clear = 1 > some ? some : 1;
                const float wave = kept((Exact)trail.now * WAVES);
                const Exact along = -((Exact)age * ALONG_WAVE - ((Exact)wave - kept(below(wave))));
                const uint32_t colour = (uint32_t)whole((Exact)clear * strength * 255.0f) << 24 | 0xffffff;
                const Place &side = point.side;
                const Exact none = (Exact)side.y * 0.0f;
                const Place out = {kept(none - (Exact)side.z * 0.25f), kept((Exact)side.z * 0.0f - (Exact)side.x * 0.0f), kept((Exact)side.x * 0.25f - none)};
                const auto corner = [&](Exact x, Exact y, Exact z, float across) { return Corner{{kept(x), kept(y), kept(z)}, colour, kept(along), across}; };
                one = corner((Exact)point.at.x + side.x, (Exact)side.y + point.at.y, (Exact)side.z + point.at.z, 0);
                two = corner((Exact)point.at.x - side.x, (Exact)point.at.y - side.y, (Exact)point.at.z - side.z, 1);
                fold = corner((Exact)out.x + point.at.x, (Exact)out.y + point.at.y, (Exact)out.z + point.at.z, 0.5f);
                if (i == trail.first) continue;
                tell(0x445d40, drawer, &one, &fold, &one_before, &fold_before, picture);
                tell(0x445d40, drawer, &fold, &two, &fold_before, &two_before, picture);
            }
        } while (seen < in<int32_t>(self, IN_USE_MANY));
    }
    of(0x445750, drawer);
}

// ---- 0x8cafd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall far_cells_fogged(uint8_t *self) {   // the cells of the land that reach into the fog, drawn once more with it
    g_repeats_zzzzzzh++;
    enum : uint32_t { FOG_IS = 0x90, LINEAR = 3, EYE = 0x1400160, EYE_IS_OLD = 0x1400304, HAS_MOVED = 2, AHEAD = 0x140, PLACE = 0x160, SCREENS = 0x1103c58, EFFECT = 0x310, WRITES_LESS = 0x1106dc1, FOG_LOOK = 0x13115c4, FOG_DRAWN = 0x1311364, CELL_DRAWN = 0x1311390 };
    enum : uint32_t { MIDDLE_X = 0xc, MIDDLE_Z = 0x10, CELL_WIDE = 0x14, CELL_DEEP = 0x18, ACROSS_MANY = 0x3c, CELLS = 0x40, WRITES = 9, ALL_OF_IT = 0xf, NOT_CLEAR = 7, ROWS = 8 };
    struct Cell { uint32_t unknown0; float low, high; uint32_t mesh; uint32_t unknown10[8]; uint8_t is_there; };
    static_assert(sizeof(Cell) == 0x34);
    struct { uint32_t how, unknown; uint32_t colour; float from, to; uint32_t unknown14[8]; } fog;
    void *const device = at<void *>(SCREEN);
    ask(device, FOG_IS, &fog);
    if (fog.how != LINEAR) return;
    alignas(16) const Matrix still = UNMOVED;
    placed_as(device, OF_WORLD, &still);
    if (at<uint8_t>(EYE_IS_OLD) & HAS_MOVED) of(0xcd69c0, &at(EYE));
    int32_t first, last, starts[ROWS], ends[ROWS];
    tell(0x8beef0, self, &at(EYE), &first, &last, starts, ends);
    const Place &eye = at<Place>(EYE + PLACE), ahead = at<Place>(EYE + AHEAD);
    const float to_middle = kept((((Exact)in<float>(self, MIDDLE_Z) - eye.z) * ahead.z + ((Exact)in<float>(self, MIDDLE_X) - eye.x) * ahead.x) + -(Exact)eye.y * ahead.y);
    const float x_step = kept((Exact)ahead.x * in<float>(self, CELL_WIDE) * 32.0f), z_step = kept((Exact)ahead.z * in<float>(self, CELL_DEEP) * 32.0f);
    uint8_t is_begun = 0;
    uint32_t wrote = ALL_OF_IT;
    for (int32_t z = first; z <= last; z++) {
        const Cell *const row = in<const Cell *>(self, CELLS) + self[ACROSS_MANY] * z;
        for (int32_t x = starts[z]; x <= ends[z]; x++) {
            const Cell &cell = row[x];
            if (!((const uint8_t *)&cell)[0x30]) continue;
            const float up = ahead.y > 0 ? cell.high : cell.low;
            const float x_more = x_step < 0 ? 0 : x_step, z_more = z_step < 0 ? 0 : z_step;
            if (!(((((x * (Exact)x_step + z * (Exact)z_step) + (Exact)ahead.y * up) + z_more) + x_more) + to_middle + 1.0f > fog.from)) continue;
            if (!is_begun) {
                const Exact part = 1.0f / ((Exact)fog.to - fog.from);
                Matrix by_depth = {};
                by_depth[9] = kept(part);
                by_depth[12] = 0.5f;
                by_depth[13] = kept(-(part * fog.from));
                by_depth[14] = by_depth[15] = 1;
                is_begun = 1;
                enum : uint32_t { FROM_VIEW = 0x1c };
                tell(0x4377e0, in<void *>(at<void *>(SCREENS), EFFECT), (uint32_t)FROM_VIEW, &by_depth);
                if (at<uint8_t>(WRITES_LESS)) {
                    wrote = ask(device, HOW_IS, (uint32_t)WRITES);
                    ask(device, MADE_HOW, (uint32_t)WRITES, (uint32_t)NOT_CLEAR);
                }
                const struct { uint32_t colour, look; } with = {fog.colour, at(FOG_LOOK)};
                uint32_t state[8];
                const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
                const uint32_t begun = tell(0x4164c0, state, &with, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
                ask(device, DRAWN_WITH, with.look, begun);
                of(0xcd6480, &at(FOG_DRAWN));
            }
            ask(device, DRAWN, cell.mesh);
            tell(0xcd63a0, &at(CELL_DRAWN), cell.mesh, 0u);
        }
    }
    if (is_begun && at<uint8_t>(WRITES_LESS)) ask(device, MADE_HOW, (uint32_t)WRITES, wrote);
}

// ---- 0xab1f20 ------------------------------------------------------------------------------------------------------------------------------------------------------
enum Side : uint32_t { SIDE_X = 1, SIDE_Z = 2, SIDE_BACK_X = 4, SIDE_BACK_Z = 8 };
Exact __thiscall pool_ground_at(uint8_t *self, const Place *where) {   // how high the ground of a tile of a pool is there
    g_repeats_zzzzzzh++;
    enum : uint32_t { SHAPE = 0x120, TALL = 0x124, X = 0x128, Z = 0x12c, SIDE = 0x130, LEVEL = 0x134, POOL = 0x17c, POOL_KIND = 0x13ce3f8, ITS_LOOK = 0xc0, UNDER = 0x1bc, OVER = 0x1c4 };
    enum Shape : uint32_t { STEP = 2, BOWL = 4, LONG_SLOPE = 6, SLOPE = 7, OUTER_CORNER = 8, INNER_CORNER = 9 };
    constexpr float QUARTER_TURN = 0.636619747f, STEEP = 1.8f, NEAR_IT = 1.1f, HOLE = 0.3f;
    uint8_t *const grid = grid_known();
    const float x = kept((Exact)where->x - (((Exact)in<int32_t>(self, X) + 0.5f) * in<float>(grid, WIDE) + in<float>(grid, LEFT)));
    const float z = kept((Exact)where->z - (((Exact)in<int32_t>(self, Z) + 0.5f) * in<float>(grid, DEEP) + in<float>(grid, FRONT)));
    const uint32_t side = in(self, SIDE);
    const auto up_to = [&](float part) {   // from the side that it rises from
        return side == SIDE_X ? kept(((Exact)x + 2.0f) * part) : side == SIDE_Z ? kept((2.0f - (Exact)z) * part) : side == SIDE_BACK_X ? kept((2.0f - (Exact)x) * part) : side == SIDE_BACK_Z ? kept(((Exact)z + 2.0f) * part) : 0;
    };
    const auto rounded = [&](bool is_inner) {
        const Exact right = (Exact)x + 2.0f, left = 2.0f - (Exact)x, distant = (Exact)z + 2.0f, close = 2.0f - (Exact)z;
        const Exact angle = side == SIDE_X ? turned_from(right, is_inner ? distant : close) : side == SIDE_Z ? turned_from(close, is_inner ? right : left) : side == SIDE_BACK_X ? turned_from(left, is_inner ? close : distant) : side == SIDE_BACK_Z ? turned_from(distant, is_inner ? left : right) : 0;
        return kept(angle * QUARTER_TURN + 0.05f);
    };
    float up = 0;
    switch (in(self, SHAPE)) {
    case STEP: {
        const int32_t tall = in<int32_t>(self, TALL);
        if (tall / 2 + in<int32_t>(self, LEVEL) < (Exact)where->y) up = kept((Exact)tall);
        break;
    }
    case BOWL: {
        const auto lowest = [self] { return -1.0f - (Exact)in<float>(in<void *>(of<void *>(0xaaf3c0, self), ITS_LOOK), UNDER); };
        const Exact out = root((Exact)z * z + (Exact)x * x);
        up = kept(out - STEEP);
        if ((out < NEAR_IT && __builtin_fabsl(x) > HOLE && __builtin_fabsl(z) > HOLE) || lowest() > up) up = kept(lowest());
        if (up > 0) up = 0;
        break;
    }
    case LONG_SLOPE: up = kept((Exact)up_to(0.25f) + 0.05f); break;
    case SLOPE: up = kept((Exact)up_to(0.5f) + 0.1f); break;
    case OUTER_CORNER: up = rounded(false); break;
    case INNER_CORNER: up = rounded(true); break;
    }
    for (const Row *row = in<const Row *>(self, OVER); row->next && row; row = row->next) up = kept(tell<Exact>(0xa96ee0, row->its, x, z) + up);
    return ((Exact)in<int32_t>(self, LEVEL) + in<float>(in<void *>(other<POOL_KIND>(self, POOL), ITS_LOOK), UNDER)) + up;
}

// ---- 0xb16010 ------------------------------------------------------------------------------------------------------------------------------------------------------
void moved_first(Matrix &to, const Matrix &move, const Matrix &pose) {   // one after the other
    Matrix both;
    for (uint32_t r = 0; r < 4; r++) {
        for (uint32_t axis = 0; axis < 3; axis++) {
            const Exact own = r < 3 ? (Exact)pose[r * 4 + axis] : (Exact)move[14] * pose[8 + axis];
            Exact none = r == 3 ? (Exact)pose[12 + axis] : (Exact)pose[12 + axis] * 0.0f;
            for (uint32_t other_row = 0; other_row < 3; other_row++)
                if (other_row != (r < 3 ? r : 2)) none = r == 3 ? none : none + (Exact)pose[other_row * 4 + axis] * 0.0f;
            both[r * 4 + axis] = r < 3 ? kept(none + own) : kept(((own + (Exact)pose[axis] * 0.0f) + (Exact)pose[4 + axis] * 0.0f) + none);
        }
        both.all[r * 4 + 3] = r == 3 ? ONE : 0;
    }
    to = both;
}
uint8_t __thiscall gate_stands(uint8_t *self, Matrix *pose, uint8_t is_inside) {   // on the edge of its square, two behind it or before it; false: it has no side
    g_repeats_zzzzzzh++;
    enum : uint32_t { X = 0x7c, Z = 0x80, SIDE = 0x84, ASIDE = 0x10f2e90, UP = 0x10f2ea0, AHEAD = 0x10f2eb0 };
    constexpr float ASIDE_BY = 2;
    bool has_side = true;
    uint8_t *grid = grid_known();
    const float left = in<float>(grid, LEFT), front = in<float>(grid, FRONT);
    grid = grid_known();
    const float square = in<float>(grid, WIDE);
    const Exact deep = in<float>(grid, DEEP);
    const float x = kept(((Exact)in<int32_t>(self, X) + 0.5f) * square + left), z = kept(((Exact)in<int32_t>(self, Z) + 0.5f) * deep + front);
    Place way = at<Place>(AHEAD);
    const auto back = [&way](uint32_t which) {
        const Place &its = at<Place>(which);
        way = {-its.x, -its.y, -its.z};
    };
    switch (in(self, SIDE)) {
    case 1: back(ASIDE); break;
    case 2: break;
    case 4: way = at<Place>(ASIDE); break;
    case 8: back(AHEAD); break;
    default: has_side = false;
    }
    Turn turn = UNTURNED;
    tell(0xbed6e0, &turn, (uint32_t)UP, &way);
    const Place edge = {kept((Exact)kept((Exact)way.x * square * 0.5f) + x), kept((Exact)kept((Exact)way.y * square) * 0.5f), kept((Exact)kept((Exact)way.z * square) * 0.5f + z)};
    *pose = placed_at(turn, &edge);
    Matrix move = UNMOVED;
    move[14] = is_inside ? ASIDE_BY : -ASIDE_BY;
    moved_first(*pose, move, *pose);
    return has_side;
}

// ---- 0x7c6e70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void unit_or_ahead(Place &way) {   // (only its z is set when it has no length)
    const Exact length = root(((Exact)way.z * way.z + (Exact)way.y * way.y) + (Exact)way.x * way.x);
    if (length == 0) {
        way.z = 1;
        return;
    }
    const Exact scale = 1.0f / length;
    way = {kept((Exact)way.x * scale), kept((Exact)way.y * scale), kept((Exact)way.z * scale)};
}
void __thiscall climber_set_up(uint8_t *self, const Matrix *from, Matrix *to, float part) {   // part of the way to upright, lower the more it leans; hanging, part of the way to head down
    g_repeats_zzzzzzh++;
    enum : uint32_t { SIZE = 0x120 };
    static constexpr float TALL[] = {0.8f, 0.9f, 1};
    Turn turn = turn_in(*from);
    const Place ahead = turn.row(2), up = turn.row(1);
    const Exact steep = ((Exact)turn.row(2).z + turn.row(2).x) * 0.0f + turn.row(2).y;
    const float steepness = kept(steep);
    const auto between = [part](Place &way, const Place &one, const Place &other) { ((void *(__fastcall *)(Place *, const Place *, const Place *, float))0xcc5c80)(&way, &one, &other, part); };
    Bits place = from->bits();
    Place way;
    if (steep > -0.5f) {
        const Place upright = {0, 1, 0};
        between(way, up, upright);
        unit_or_ahead(way);
        tell(0xbed6e0, &turn, &way, &ahead);
        turn.times = 0;
        if (steepness > 0.5f) {
            const Place &now = turn.row(2);
            const Place side = {kept((Exact)now.z * ahead.y - (Exact)now.y * ahead.z), kept((Exact)now.x * ahead.z - (Exact)now.z * ahead.x), kept((Exact)now.y * ahead.x - (Exact)now.x * ahead.y)};
            const int32_t size = self[SIZE];
            const Exact leans = root(((Exact)side.z * side.z + (Exact)side.y * side.y) + (Exact)side.x * side.x);
            ((Place &)place).y = kept((Exact)from->place().y - leans * TALL[size > 2 ? 2 : size]);
        }
    } else {
        const Place down = {0, -1, 0};
        between(way, ahead, down);
        unit_or_ahead(way);
        turn.square(&way, &up);
    }
    *to = placed_at(turn, &place);
}

// ---- 0x672df0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall message_laid_out(uint8_t *self) {   // its small pictures, its face as wide as its picture is, the text beside it in the letters that it has room for
    g_repeats_zzzzzzh++;
    enum : uint32_t { FACE = 0xd4, TEXT = 0xd8, SMALL = 0xdc, SMALL_MANY = 5, IS_SMALL = 0xe4, FOURTH = 0xe8, FIFTH = 0xec, HAS_SMALL = 0xf0, IS_THREE, IS_LIT, COLOUR = 0x10eed40, LIT_COLOUR = 0x10eed48 };
    enum : uint32_t { IS_LARGE = 0x118, PICTURE = 0xcc, ITS_SIZE = 0xc, WIDE_IT_IS = 8, HIGH_IT_IS = 0xc, SETS = 0x200, WRITTEN = 0xf4, FONT = 0xe4, FONT_TOO = 0xe8, HOW = 0xec };
    enum : uint32_t { LARGE = 0x1302bd8, LARGE_KIND = 0x13037e0, LARGE_HOW = 0x13037d8, LITTLE = 0x12fec4c, LITTLE_HOW = 0x1304744 };
    tell(0x6ad0b0, self, at(self[IS_LIT] ? (uint32_t)LIT_COLOUR : (uint32_t)COLOUR));
    const auto is_large = [self] { return ask<uint8_t>(self, IS_LARGE) != 0; };
    float left = 0;
    if (self[HAS_SMALL]) {
        for (uint32_t i = 0; i < SMALL_MANY; i++)
            if (void *const its = child(self, SMALL + i * 4)) hidden(its);
        if (is_large()) {
            for (int32_t i = 0; i < 3; i++) {
                void *const its = child(self, SMALL + i * 4);
                const Exact top = 58.0f - (Exact)i * 16.0f;
                put_and_shown(its, 0, top, wide(its), high(its) + top);
            }
            if (!self[IS_THREE]) {
                void *const its = child(self, FOURTH);
                put_and_shown(its, 0, 10, wide(its), high(its) + 10.0f);
                void *const last = child(self, FIFTH);
                put_and_shown(last, 0, 0, wide(last), high(last));
            }
        } else {
            void *const its = child(self, IS_SMALL);
            put_and_shown(its, 0, 0, wide(its), high(its));
        }
        left = 16;
    }
    float shape = 1;
    if (void *const picture = child(child(self, FACE), PICTURE)) {
        void *const its = in<void *>(picture, ITS_SIZE);
        if (in<float>(its, HIGH_IT_IS) > 0) shape = kept((Exact)in<float>(its, WIDE_IT_IS) / in<float>(its, HIGH_IT_IS));
    }
    const auto sets = [self](uint32_t which, uint32_t how) { tell(0x6a9e50, child(self, TEXT), which, how); };
    if (!is_large()) {
        sets(SETS, 0), sets(8, 0);
        const Exact x = (Exact)left + 1.0f, y = high(self) - 16.0f + 1.0f;
        put(child(self, FACE), x, y, (Exact)shape * 14.0f + x, y + 14.0f);
        void *const face = child(self, FACE);
        const Exact text_left = in<float>(face, X1), top = high(self) - 16.0f;
        put(child(self, TEXT), text_left, top, wide(self) - in<float>(face, X1) - 32.0f + text_left, top + 16.0f);
        return;
    }
    sets(SETS, 0), sets(8, 8);
    {
        const Exact x = (Exact)left + 2.0f, y = high(self) - 68.0f + 2.0f;
        put(child(self, FACE), x, y, (Exact)shape * 64.0f + x, y + 64.0f);
    }
    {
        const Exact x = in<float>(child(self, FACE), X1);
        const Exact across = wide(self) - x - 24.0f;
        const float down = kept(high(self) - 32.0f);
        put(child(self, TEXT), x, down, x + across, (Exact)down + 32.0f);
    }
    struct { float wide, high; } size;
    {
        Text its;
        void *const text = ask<void *>(child(self, TEXT), WRITTEN, &its.block);
        const uint32_t font = at(LARGE), kind = at(LARGE_KIND);
        void *const list = child(self, TEXT);
        void *const writer = writer_there();
        tell(0x692710, writer, &size, text, kind, font, font, kept(wide(list)));
    }
    uint8_t *const list = in<uint8_t *>(self, TEXT);
    const bool is_too_high = high(list) < size.high;
    tell(0xbd14e0, list + HOW, is_too_high ? (uint32_t)LITTLE_HOW : (uint32_t)LARGE_HOW);
    uint8_t *const same_list = in<uint8_t *>(self, TEXT);
    in(same_list, FONT) = in(same_list, FONT_TOO) = at(is_too_high ? (uint32_t)LITTLE : (uint32_t)LARGE);
}

// ---- 0x99efe0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall strip_of_time_drawn(uint8_t *self) {   // its picture again and again, the time over it wherever that is another one, arrows by what is being moved
    g_repeats_zzzzzzh++;
    enum : uint32_t { SCROLLED = 0x8c, SCALE = 0xdc, MOVED = 0x104, WIDEST = 0x114, IS_HELD = 0x94, STRIP = 0xf81638, ARROWS = 0xf81614, FORMAT = 0xf8162c, FONT = 0x1301978, HOW = 0x12f9cc4, BLACK = 0xff000000 };
    constexpr float EACH = 64, BEFORE = -32, HALF = 32, HIGH = 16;
    void *const writer = writer_there();
    uint32_t strip;
    {
        const Picture its(STRIP);
        strip = (uint32_t)(uintptr_t)its.its;
    }
    const uint32_t font = at(FONT), how = at(HOW);
    const auto along = [self](auto draws) {   // each part as far as the strip goes
        if (!(BEFORE < in<float>(self, WIDEST))) return;
        float at_x = 0, left = BEFORE;
        Exact next;
        do {
            const Rect where = {kept((Exact)left + in<float>(self, SCROLLED)), 0, kept((Exact)at_x + in<float>(self, SCROLLED) + HALF), HIGH};
            draws(where, at_x);
            const Exact after = (Exact)at_x + EACH;
            at_x = kept(after);
            next = after - HALF;
            left = kept(next);
        } while (next < in<float>(self, WIDEST));
    };
    along([=](const Rect &where, float) { tell(0x6957f0, writer, &where, strip, 0u, 0u); });
    int32_t minutes_before = -1, seconds_before = -1;
    along([&](const Rect &where, float x) {
        const Exact time = (Exact)x / in<float>(self, SCALE);
        const float seconds_all = kept(time);
        const int32_t minutes = whole(kept(below(kept(time * 0.0166666675f))));
        const float left_of_it = kept((Exact)seconds_all - minutes * 60);
        const int32_t seconds = whole(kept(below(left_of_it)));
        if (minutes_before != minutes || seconds_before != seconds) {
            char written[0x14];
            ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(written, words(FORMAT), minutes, seconds);
            const Text text(wide_text(written));
            const uint32_t black = BLACK;
            tell(0x695220, writer, &where, &text.block, &black, font, how, how, 1u, 2u, 0u, 0u);
        }
        seconds_before = seconds, minutes_before = minutes;
    });
    if (in<uint8_t>(child(self, MOVED), IS_HELD) & 1) {
        uint32_t arrows;
        {
            const Picture its(ARROWS);
            arrows = (uint32_t)(uintptr_t)its.its;
        }
        const Exact x = in<float>(child(self, MOVED), X0);
        const Rect where = {kept(x + in<float>(self, SCROLLED) - 8.0f), 0, kept(x + in<float>(self, SCROLLED) + 10.0f), HIGH};
        tell(0x6957f0, writer, &where, arrows, 0u, 0u);
    }
    of(0x6ace50, self);
}

// ---- 0xa9a030 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall pool_square_under(uint8_t *self, const Place *pointer, uint8_t *x, uint8_t *z, int32_t *level, uint32_t *side, uint8_t **tile) {   // the pointer: which square, which of its four sides is nearest, the tile when there is one
    g_repeats_zzzzzzh++;
    enum : uint32_t { TILE_X = 0x128, TILE_Z = 0x12c, TILE_LEVEL = 0x134, ITSELF = 0x144, OWN_TILE = 0x17c, IS_PLACED = 0xb8, PLACED_ON = 0x40, LEVELS = 0x1106d08 };
    enum : uint32_t { KINDS = 0xd, FARTHEST = 0x100000 };
    uint8_t *const grid = grid_known();
    void *const page = at<void *>(PAGE);
    const float across = kept(wide(page)), down = kept(high(page));
    const float pointer_x = pointer->x, pointer_y = pointer->y;
    struct Four { float x, y, z; uint32_t none; } from, way, met;
    from.none = way.none = NO_NUMBER;
    tell(0xcd79c0, camera_now(), kept(((Exact)pointer_x + pointer_x - across) / across), kept(((Exact)pointer_y + pointer_y - down) / down), &from, &way);
    *tile = nullptr;
    float distance;
    const uint32_t flags[2] = {KINDS, FARTHEST}, also[2] = {0, 0};
    if (void *const hit = tell<void *>(0x48c300, called<void *>(0x44cc40), &from, &way, &distance, flags, also)) {
        if (uint8_t *const attraction = part_in(hit, ATTRACTION)) {
            if (attraction == other<ATTRACTION>(self, ITSELF)) *tile = other<POOL_TILE>(self, OWN_TILE);
            else if (uint8_t *const placed = (uint8_t *)find_interface(in<uint8_t *>(attraction, IS_PLACED + 4), (const int32_t *)PLACED))
                if (void *const on = of<void *>(0x849d20, placed + PLACED_ON)) *tile = of<uint8_t *>(0x7c1e00, on);
        }
    }
    float there_x, there_z;
    if (uint8_t *const its = *tile) {
        const float far_z = kept((Exact)way.z * distance);
        *level = in<int32_t>(its, TILE_LEVEL);
        *x = (*tile)[TILE_X], *z = (*tile)[TILE_Z];
        there_x = kept((Exact)way.x * distance + from.x), there_z = kept((Exact)from.z + far_z);
    } else {
        met.none = NO_NUMBER;
        uint8_t its_side;
        if (!tell<uint8_t>(0x8c5360, grid, &from, &way, &distance, &met, x, z, &its_side, 1u)) return 0;
        const float far_y = kept((Exact)way.y * distance), far_z = kept((Exact)way.z * distance);
        there_x = kept((Exact)way.x * distance + from.x), there_z = kept((Exact)far_z + from.z);
        *level = whole(kept(below(kept(((Exact)far_y + from.y) * at<float>(LEVELS))))) + 1;
    }
    const Exact in_x = ((Exact)there_x - in<float>(grid, LEFT)) / in<float>(grid, WIDE) - *x, in_z = ((Exact)there_z - in<float>(grid, FRONT)) / in<float>(grid, DEEP) - *z;
    enum : uint32_t { BY_X0 = 1, BY_Z1 = 2, BY_X1 = 4, BY_Z0 = 8 };
    *side = in_z + in_x > 1.0f ? in_x > in_z ? BY_X1 : BY_Z1 : in_x > in_z ? BY_Z0 : BY_X0;
    return 1;
}

// ---- 0x438140 ------------------------------------------------------------------------------------------------------------------------------------------------------
float land_high_at(uint8_t *grid, float x, float z) {   // far below when it is off the land
    enum : uint32_t { SQUARES_X = 0x1c, SQUARES_Z = 0x20, CELLS = 0x24, CELL_SIZE = 0x18 };
    const float along_x = kept(((Exact)x - in<float>(grid, LEFT)) * in<float>(grid, SQUARES_X)), along_z = kept(((Exact)z - in<float>(grid, FRONT)) * in<float>(grid, SQUARES_Z));
    const float square_x = kept(below(along_x)), square_z = kept(below(along_z));
    const int32_t i = whole(square_x), j = whole(square_z);
    if (i < 0 || j < 0 || i >= grid[ACROSS] || j >= grid[ALONG]) return -32768;
    const Exact u = (Exact)along_x - square_x, v = (Exact)along_z - square_z, both = u + v;
    const float *const corners = (const float *)(in<const uint8_t *>(grid, CELLS) + (grid[ACROSS] * j + i) * CELL_SIZE);
    if (both > 1.0f) return kept(((1.0f - u) * corners[2] + (1.0f - v) * corners[1]) + (both - 1.0f) * corners[3]);
    return kept(((1.0f - both) * corners[0] + u * corners[1]) + v * corners[2]);
}
void __fastcall view_from_anywhere(uint8_t *self) {   // a camera of its own, high over some place, looking down
    g_repeats_zzzzzzh++;
    enum : uint32_t { ITS_CAMERA = 0x308, CAMERA_BEFORE = 0x30c, SIZE = 0x1b0, SHOW_CAMERA = 0x48, OWN_CAMERA = 0x200 };
    constexpr float TWO_PI = 6.28318548f, PI = 3.14159274f;
    uint8_t *const show = at(SHOWS) ? at<uint8_t *>(SHOWS) : called<uint8_t *>(0xa63450);
    uint8_t *const own = show + OWN_CAMERA;
    if (!in(self, ITS_CAMERA)) {
        void *const room = memory(SIZE);
        in<void *>(self, ITS_CAMERA) = room ? of<void *>(0xcd7bb0, room) : nullptr;
    }
    uint8_t *const shown_by = in<uint8_t *>(show, SHOW_CAMERA), *const now = shown_by ? shown_by : own;
    in<uint8_t *>(self, CAMERA_BEFORE) = now;
    if (now == in<uint8_t *>(self, ITS_CAMERA) || now == own) in(self, CAMERA_BEFORE) = 0;
    tell(0xcd6850, in<void *>(self, ITS_CAMERA), own);
    uint8_t *const grid = grid_there();
    const float left = in<float>(grid, LEFT), front = in<float>(grid, FRONT);
    const auto somewhere = [grid](uint32_t many, uint32_t size) {   // not on its edges
        const float each = in<float>(grid, size);
        const int32_t squares = grid[many];
        return (luck() * 0.8f + 0.1f) * squares * each;
    };
    const float x = kept(somewhere(ACROSS, WIDE) + left), z = kept(somewhere(ALONG, DEEP) + front);
    const float ground = land_high_at(grid, x, z);
    const float high_up = kept(luck() * 200.0f + ground + 10.0f);
    {
        const Place place = {x, high_up, z};
        camera_put(in<uint8_t *>(self, ITS_CAMERA), *(const Bits *)&place);
    }
    const float round = kept(luck() * TWO_PI), down = kept((-0.1f - luck() * 0.8f) * PI);
    const Exact s = sine(round), c = cosine(round), level = cosine(down);
    const Place ahead = {kept(level * c), kept(sine(down)), kept(level * s)}, side = {kept(c), 0, kept(-s)};
    Turn turn = UNTURNED;
    tell(0xbed970, &turn, &ahead, &side);
    turn.times = 0;
    camera_turned(in<uint8_t *>(self, ITS_CAMERA), turn);
    in<void *>(show, SHOW_CAMERA) = in<void *>(self, ITS_CAMERA);
}

// ---- 0xbbd970 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall looked_with(void *, const Matrix *frame, uint32_t, Matrix *pose, const Matrix *shape) {   // turned to look where it is told to, as its own shape is turned
    g_repeats_zzzzzzh++;
    enum : uint32_t { PLACE = 16, TOWARDS = 20 };
    const float from_x = kept((Exact)(*frame)[PLACE] + (*pose)[12]);
    const Exact from_y = (Exact)(*frame)[PLACE + 1] + (*pose)[13], from_z = (Exact)(*frame)[PLACE + 2] + (*pose)[14];
    const float x = kept((Exact)(*frame)[TOWARDS] - from_x), y = kept((Exact)(*frame)[TOWARDS + 1] - from_y);
    const Exact z = (Exact)(*frame)[TOWARDS + 2] - from_z;
    const Place &right = frame->row(1), &up = frame->row(2), &ahead = frame->row(3);
    const Place look = {kept((right.z * z + (Exact)right.y * y) + (Exact)right.x * x), kept(((Exact)up.x * x + up.z * z) + (Exact)up.y * y), kept(((Exact)ahead.x * x + ahead.z * z) + (Exact)ahead.y * y)};
    const Exact level = (Exact)look.y * 0.0f;
    const float side_x = kept(look.z - level), side_y = kept((Exact)look.x * 0.0f - (Exact)look.z * 0.0f);
    const Exact side_z = level - look.x;
    const Exact length = root((side_z * side_z + (Exact)side_y * side_y) + (Exact)side_x * side_x);
    Place side = {0, 0, 1};
    if (length != 0) {
        const Exact scale = 1.0f / length;
        side = {kept((Exact)side_x * scale), kept((Exact)side_y * scale), kept(side_z * scale)};
    }
    Turn turn;
    for (auto &row : turn.rows) row[3] = NO_NUMBER;
    tell(0xbed970, &turn, &look, &side);
    float own[3][4];
    for (uint32_t r = 0; r < 3; r++) memcpy(own[r], &shape->all[r * 4], 3 * sizeof(float));
    of(0xbee0c0, own);
    Matrix its;
    for (uint32_t axis = 0; axis < 3; axis++) {
        const auto part = [&](uint32_t r, uint32_t by) { return (Exact)own[r][by] * ((const float *)turn.rows[by])[axis]; };
        const auto summed_as = [&](uint32_t r, uint32_t a, uint32_t b, uint32_t c) { return kept((part(r, a) + part(r, b)) + part(r, c)); };
        its[axis] = summed_as(0, 0, 2, 1);
        its[4 + axis] = axis ? summed_as(1, 2, 1, 0) : summed_as(1, 0, 2, 1);
        its[8 + axis] = axis ? summed_as(2, 2, 1, 0) : summed_as(2, 0, 2, 1);
    }
    for (uint32_t r = 0; r < 3; r++) its.all[r * 4 + 3] = 0;
    memcpy(pose, &its, 12 * sizeof(uint32_t));
    pose->all[15] = ONE;
}

// ---- 0xa35890 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall list_beside_laid_out(uint8_t *self) {   // a bar at each end, the rows between them where the list says, a picture in the middle of a column
    g_repeats_zzzzzzh++;
    enum : uint32_t { LIST = 0xfc, SOURCE = 0x100, PICTURE = 0x104, COLUMN = 0x108, FIRST = 0x10c, MIDDLE = 0x110, LAST = 0x114, ROWS = 0x118, ROWS_MANY = 0x11c, LAID_OUT = 0xe4 };
    enum : uint32_t { ITEMS_OF = 0x9c, ITEMS_MANY = 0x5c, ITEMS = 0x60 };
    put(child(self, FIRST), 0, 0, 16, high(self));
    {
        const Exact left = in<float>(child(self, FIRST), X1);
        put(child(self, MIDDLE), left, 0, wide(self) - 192.0f - in<float>(child(self, FIRST), X1) + left, high(self));
    }
    {
        const Exact left = wide(self) - 96.0f;
        put(child(self, LAST), left, 0, left + 96.0f, high(self));
    }
    ask(child(self, LIST), LAID_OUT);
    for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++) {
        if (!in<void **>(self, ROWS)[i]) continue;
        void *const items = in<void *>(in<void *>(self, SOURCE), ITEMS_OF);
        void *const item = i < in<int32_t>(items, ITEMS_MANY) ? in<void **>(items, ITEMS)[i] : nullptr;
        Rect where;
        tell(0xa35440, child(self, LIST), &where, item);
        tell(0x6afaf0, in<void **>(self, ROWS)[i], &where);
    }
    {
        const Exact left = in<float>(child(self, MIDDLE), X1);
        put(child(self, COLUMN), left, 0, left + 20.0f, high(self));
    }
    void *const picture = child(self, PICTURE), *const column = child(self, COLUMN);
    const float spare = kept(wide(column) - wide(picture));
    const Exact left = (Exact)spare * 0.5f;
    const float top = kept((kept(high(column)) - high(picture)) * 0.5f);
    put(picture, left, top, wide(picture) + left, high(picture) + top);
}

// ---- 0x9c75e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall cloud_goes_on(uint8_t *self, const float *step) {   // each of its particles as they are moved, the last in place of one that is over; then the ball that they are all in
    g_repeats_zzzzzzh++;
    enum : uint32_t { WORLD = 0xc, LATE = 0x20, GIVEN_LATE = 0x24, GIVEN_TOO = 0x28, WHOLE = 0x40, ALL = 0x54, MANY = 0x5c, MOVERS = 0x8c, MOVERS_MANY = 0x90, ADDS = 0x94, LEAST = 0xa0, MOST = 0xb0, MIDDLE = 0xc0, REACH = 0xd0, NOWHERE = 0x13d29c0, LIVES = 8 };
    struct alignas(16) Particle { float age, lasts; uint32_t unknown8[2]; Place at; uint32_t unknown1c; uint32_t way[0x17]; uint8_t is_given; uint32_t own_time; uint32_t more[3]; };
    static_assert(sizeof(Particle) == 0x90 && offsetof(Particle, is_given) == 0x7c);
    float *const least = &in<float>(self, LEAST), *const most = &in<float>(self, MOST);
    for (uint32_t axis = 0; axis < 3; axis++) least[axis] = 1e9f;
    for (uint32_t axis = 0; axis < 3; axis++) most[axis] = -1e9f;
    int32_t &many = in<int32_t>(self, MANY);
    const auto all = [self] { return in<Particle *>(self, ALL); };
    for (int32_t i = 0; i < many; i++) {
        Particle its;
        tell(0x9c60c0, &its, all() + i);
        const Exact time = its.own_time ? step[0] : step[3];
        if (!(time > 0)) continue;
        const float older = kept(time / its.lasts + its.age);
        its.age = older > 1 ? 1 : older;
        for (int32_t k = 0; k < in<int32_t>(self, MOVERS_MANY); k++) tell(0x9cbdf0, in<void **>(self, MOVERS)[k], all() + i, &its, in(self, WORLD));
        if (void *const adds = in<void *>(self, ADDS))
            if (!its.is_given && its.age > in<float>(self, LATE)) {
                tell(0x9d26f0, adds, &its.at, its.way, in(self, GIVEN_LATE), in(self, GIVEN_TOO));
                its.is_given = 1;
            }
        if (!(its.age < 1)) {
            tell(0x9c6170, all() + i, all() + many - 1);
            many--, i--;
            continue;
        }
        const float *const place = &its.at.x;
        for (uint32_t axis = 0; axis < 3; axis++) least[axis] = place[axis] > least[axis] ? least[axis] : place[axis];
        for (uint32_t axis = 0; axis < 3; axis++) most[axis] = !(place[axis] >= most[axis]) ? most[axis] : place[axis];
        tell(0x9c6170, all() + i, &its);
    }
    Place &middle = in<Place>(self, MIDDLE);
    if (many <= 0) {
        in<Bits>(self, LEAST) = in<Bits>(self, MOST) = at<Bits>(NOWHERE);
        in(self, REACH) = 0;
        in<Bits>(self, MIDDLE) = at<Bits>(NOWHERE);
    } else {
        const float x = kept(((Exact)most[0] - least[0]) * 0.5f), y = kept(((Exact)most[1] - least[1]) * 0.5f);
        const Exact z = (Exact)kept((Exact)most[2] - least[2]) * 0.5f;
        in<float>(self, REACH) = kept(root((z * z + (Exact)y * y) + (Exact)x * x));
        middle = {kept((Exact)x + least[0]), kept((Exact)y + least[1]), kept(z + least[2])};
    }
    uint8_t *const cloud = self - WHOLE;
    of(0x9c6b90, cloud);
    if (in<int32_t>(cloud, LIVES + WHOLE) <= 0 && of<uint8_t>(0x9c69d0, cloud)) ask(cloud, 0, 1u);
}

// ---- 0x99a270 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t colour_of(uint32_t clear, uint32_t red, uint32_t green, uint32_t blue) { return ((clear << 8 | red) << 8 | green) << 8 | blue; }
void eye_nearer(float by) {   // so that what is drawn again is seen over itself
    enum : uint32_t { VIEW = 0x1400240, CAMERA = 0x1400160, IS_OLD = 0x1400304, NEARER = 0x14002fc };
    at<uint8_t>(IS_OLD) |= 1;
    void *const device = at<void *>(SCREEN);
    at<float>(NEARER) = by;
    of(0xcd75c0, &at(CAMERA));
    placed_as(device, OF_VIEW, &at(VIEW));
}
void __fastcall outlines_drawn(uint8_t *self) {   // of what is chosen, of what is under the pointer - the nearest in another colour - and of what was just built
    g_repeats_zzzzzzh++;
    enum : uint32_t { STATE = 0x1a0, BEGUN = 0x13d0e34, MODEL = 0x1b4, CHOSEN = 0x1b8, CHOSEN_WHICH = 0x1cc, NEAR_ALL = 0x1f4, NEAR_MANY = 0x1f8, OF_MODEL = 0xf4, NOW = 0x100, BUILT = 0x104, BUILT_MANY = 0x108, GROUP_OF = 0xd0, GROUP_KIND = 0x1341344 };
    enum : uint32_t { BUILT_SIZE = 0x58, BUILT_WHICH = 0x14, BUILT_AT = 0x30, MEMBERS = 0x40, MEMBERS_MANY = 0x48, MEMBER_SIZE = 0x28, WHITE = ~0u, GROUP_COLOUR = 0x2023302, NONE = ~0u };
    constexpr float FULL = 255, DARK = 63.75f;
    struct Near { uint32_t its, which; float distance; uint32_t unknown; };
    const auto outlined = [self](uint32_t its, uint32_t which, uint32_t colour) { tell(0x998ef0, self, its, which, colour); };
    const bool has_chosen = in(in<void *>(self, CHOSEN + 4), 0xc) && in(self, CHOSEN_WHICH) != NONE;
    uint8_t *const model = in<uint8_t *>(in<void *>(self, MODEL), OF_MODEL);
    const bool has_any = has_chosen || in<int32_t>(self, NEAR_MANY) > 0 || in(model, BUILT_MANY);
    if (has_any) {
        eye_nearer(0.1f);
        const uint32_t begun = at(BEGUN);
        ask(at<void *>(SCREEN), DRAWN_WITH, in(self, STATE), begun);
    }
    if (const int32_t many = in<int32_t>(self, NEAR_MANY); many > 0) {
        const Near *const all = in<const Near *>(self, NEAR_ALL);
        int32_t nearest = 0;
        for (int32_t i = 0; i < many; i++)
            if (all[nearest].distance > all[i].distance) nearest = i;
        for (int32_t i = 0; i < in<int32_t>(self, NEAR_MANY); i++) {
            const Near *const now = in<const Near *>(self, NEAR_ALL);
            const float left = kept(1.0f - (Exact)now[i].distance * 0.25f);
            const float some = left < 0 ? 0 : left;
            const Exact clear = (Exact)some * some;
            const uint32_t full = whole(clear * FULL), dark = whole(clear * DARK);
            outlined(now[i].its, now[i].which, i == nearest ? colour_of(full, dark, dark, full) : colour_of(full, full, dark, dark));
        }
    }
    for (int32_t i = 0; i < in<int32_t>(model, BUILT_MANY); i++) {
        const auto built = [=] { return in<uint8_t *>(model, BUILT) + i * BUILT_SIZE; };
        if (!of(0x9888f0, built())) continue;
        const Exact since = (Exact)in<float>(built(), BUILT_AT) - in<float>(model, NOW);
        const float since_it = kept(since);
        if (!(since > 0)) continue;
        const float part = 2e30f > since_it ? since_it : 2e30f;
        if (!(part < 1)) continue;
        const Exact clear = 1.0f - (Exact)part;
        const uint32_t which = in(built(), BUILT_WHICH), full = whole(clear * FULL), dark = whole(clear * DARK);
        outlined(of(0x9888f0, built()), which, colour_of(full, full, dark, dark));
    }
    if (has_chosen) outlined((uint32_t)(uintptr_t)find_interface(in<uint8_t *>(self, CHOSEN + 4), (const int32_t *)ATTRACTION), in(self, CHOSEN_WHICH), WHITE);
    if (model)
        if (uint8_t *const group = other<GROUP_KIND>(model, GROUP_OF))
            for (int32_t i = 0; i < in<int32_t>(group, MEMBERS_MANY); i++) outlined((uint32_t)(uintptr_t)other<ATTRACTION>(in<uint8_t *>(group, MEMBERS) + i * MEMBER_SIZE, 8), 0, GROUP_COLOUR);
    if (has_any) eye_nearer(0);
    of(0x999310, self);
}

// ---- 0x4c8740 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall swinger_moves(uint8_t *self, const float *step) {   // to and fro on what it sits on, stopped at both ends
    g_repeats_zzzzzzh++;
    enum : uint32_t { ON = 0x5c, ON_KIND = 0x12f5300, ALONG = 0x88, HALF_OWN = 0x94, GIVES = 0x98, QUICK = 0x9c, STAYS = 0xc0, HOW = 0xc4, HELD_FOR = 0xc8, RESTLESS = 0xd0, SIDE = 0x90, IS_RESTING = 1, IS_LOOSE = 2, STEP_ROOM = 1, STEP_WAY = 12 };
    constexpr float NEAR_END = 0.5f;
    const float time = step[0];
    float &quick = in<float>(self, QUICK), &along = in<float>(self, ALONG);
    const Exact room = (Exact)step[STEP_ROOM] * 0.5f - in<float>(self, HALF_OWN);
    const float half = kept(room);
    if (room <= 0) {
        along = 0;
        return;
    }
    if (in(self, HOW) == IS_LOOSE) {
        const Place &side = in<Place>(other<ON_KIND>(self, ON), SIDE);
        const float gives = in<float>(self, GIVES), x = kept((Exact)side.x * gives);
        const Exact pulled = ((Exact)side.z * gives * step[STEP_WAY + 2] + (Exact)side.y * gives * step[STEP_WAY + 1]) + (Exact)x * step[STEP_WAY];
        quick = kept(pulled);
        along = kept(pulled * time + along);
    } else if (quick > 0) {   // (slower)
        const Exact now = (Exact)quick - (Exact)time * 0.5f;
        quick = kept(now);
        if (now < 0) quick = 0;
    } else if (quick < 0) {
        const Exact now = (Exact)time * 0.5f + quick;
        quick = kept(now);
        if (now > 0) quick = 0;
    }
    const float to = kept((Exact)quick * time + along);
    along = to;
    const auto at_end = [=, &along](float end, uint32_t which) {
        along = end;
        tell(0x4c8110, self, step, which);
    };
    if (to < -half) at_end(-half, 0);
    else if (to > half) at_end(half, 1);
    else if (!in(self, STAYS) && in(self, HOW) == IS_LOOSE && ((Exact)NEAR_END - half > to || (Exact)half - NEAR_END < to) && in<float>(self, HELD_FOR) <= 0) of(0x4c58f0, self);
    if (in(self, HOW) == IS_RESTING && in<float>(self, HELD_FOR) <= 0) {
        const Exact chance = luck();
        if ((Exact)in<float>(self, RESTLESS) * step[0] > chance) of(0x4c4c00, self);
    }
}

// ---- 0x68d840 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *helper_there() {   // (none when it was ended)
    enum : uint32_t { HELPER = 0x1305be4, ENDED = ~0u };
    if (at(HELPER) == ENDED) return nullptr;
    if (!at(HELPER)) called(0x436190);
    return at<void *>(HELPER);
}
void __thiscall choices_shown(uint8_t *self, uint8_t shows) {   // under where one writes, or over it when that is low on the page
    g_repeats_zzzzzzh++;
    enum : uint32_t { FIELD = 0xe0, IS_SHOWN = 0xe4, MANY = 0xec, SINCE = 0xf4, WORD = 0xf8, WRITTEN = 0xfc, FIRST = 0x100, MOST = 0x104, WAS_HELPED = 0x108, KIND = 0x118, FLAGS = 0x94, IS_ALLOWED = 0x10edbb0 };
    enum : uint32_t { SCROLL_X = 0x8c, SCROLL_Y = 0x90, CURSOR = 0x128, WORD_LONG = 4, OF_WORD = 1, OF_TEXT = 2, OPENS = 0x18, HOW = 4 };
    struct Point { float x, y; };
    constexpr float LATEST = 3.2f, ROW = 18, LEAST = 30, SPARE = 40;
    self[IS_SHOWN] = self[IS_SHOWN] && shows && at(IS_ALLOWED) && in<int32_t>(self, MANY) > 0 && in<float>(self, SINCE) < LATEST;
    if (!shows) {
        of(0x68d750, self);
        of(0x69b140, helper_there());
    }
    void *const field = child(self, FIELD);
    if (!self[IS_SHOWN] || !field) {
        if (in(self, KIND) == OF_WORD && in<uint8_t>(self, FLAGS) & 1) {
            self[WAS_HELPED] = 0;
            of(0x69b150, helper_there());
        }
        hidden(self);
        return;
    }
    const auto letter_at = [self](uint32_t i) {   // where a letter of what is written is
        Point its;
        tell(0x6aac50, child(self, FIELD), &its, i);
        return its;
    };
    const auto rows = [self] {
        const int32_t left = in<int32_t>(self, MANY) - in<int32_t>(self, FIRST), most = in<int32_t>(self, MOST);
        return kept((most > left ? left : most) * (Exact)ROW);
    };
    const uint32_t kind = in(self, KIND);
    float across, tall;
    Point where;
    if (kind == OF_WORD || kind == OF_TEXT) {
        const Point begins = letter_at(in(field, CURSOR) - in(self, WRITTEN));
        if (kind == OF_WORD) {
            const Point ends = letter_at(in(in<void *>(self, WORD), WORD_LONG) + in(child(self, FIELD), CURSOR) - in(self, WRITTEN));
            const float word = kept((Exact)ends.x - begins.x);
            across = kept((Exact)(word < LEAST ? LEAST : word) + SPARE);
        } else across = SPARE;
        tall = rows();
        void *const same_field = child(self, FIELD);
        where = {kept((Exact)begins.x + in<float>(same_field, SCROLL_X)), kept((Exact)begins.y + in<float>(same_field, SCROLL_Y))};
    } else {
        tall = rows();
        across = kept(wide(field));
        where = {in<float>(field, SCROLL_X), in<float>(field, SCROLL_Y)};
    }
    {
        Point room;
        const Point &moved = *tell<const Point *>(0x6ad560, child(self, FIELD), &room);
        where = {kept((Exact)where.x + moved.x), kept((Exact)where.y + moved.y)};
    }
    void *const over = child(self, FIELD), *const page = at<void *>(PAGE);
    across = kept((Exact)across + 4.0f);
    const Exact full = (in(self, KIND) == OF_WORD ? 24.0f : 4.0f) + (Exact)tall, y = (Exact)where.y - 2.0f;
    const float left = kept((Exact)where.x - 2.0f);
    const Exact top = high(page) * 0.5f > high(over) * 0.5f + y ? high(over) + y : y - full;
    const Rect its = {left, kept(top), kept((Exact)left + across), kept(full + top)};
    tell(0x6b1640, self, (uint32_t)HOW, page, &its);
    in(self, FLAGS) |= OPENS;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8b79c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x08, 0x01, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZZZH::HandCameraLed", 0x8b79c0, first_0x8b79c0, (&hand_camera_led), &g_repeats_zzzzzzh);
static const uint8_t first_0xa13340[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x57, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZH::GullGoes", 0xa13340, first_0xa13340, (&gull_goes), &g_repeats_zzzzzzh);
static const uint8_t first_0xacef90[] = {0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x00, 0x01, 0x00, 0x00, 0x84};
REWRITE("RepeatsZZZZZZH::SlantedGaugeDrawn", 0xacef90, first_0xacef90, (&slanted_gauge_drawn), &g_repeats_zzzzzzh);
static const uint8_t first_0x99e8e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x40, 0x53, 0x55, 0x56, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZH::LinesOfTimeLaidOut", 0x99e8e0, first_0x99e8e0, (&lines_of_time_laid_out), &g_repeats_zzzzzzh);
static const uint8_t first_0x9640f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x54, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZH::TrailsDrawn", 0x9640f0, first_0x9640f0, (&trails_drawn), &g_repeats_zzzzzzh);
static const uint8_t first_0x8cafd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZH::FarCellsFogged", 0x8cafd0, first_0x8cafd0, (&far_cells_fogged), &g_repeats_zzzzzzh);
static const uint8_t first_0xab1f20[] = {0x83, 0xec, 0x10, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x64, 0x81, 0x95, 0xff, 0x8b, 0xf8};
REWRITE("RepeatsZZZZZZH::PoolGroundAt", 0xab1f20, first_0xab1f20, (&pool_ground_at), &g_repeats_zzzzzzh);
static const uint8_t first_0xb16010[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZH::GateStands", 0xb16010, first_0xb16010, (&gate_stands), &g_repeats_zzzzzzh);
static const uint8_t first_0x7c6e70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZH::ClimberSetUp", 0x7c6e70, first_0x7c6e70, (&climber_set_up), &g_repeats_zzzzzzh);
static const uint8_t first_0x672df0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x33, 0x85, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZZZH::MessageLaidOut", 0x672df0, first_0x672df0, (&message_laid_out), &g_repeats_zzzzzzh);
static const uint8_t first_0x99efe0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x41, 0xf9, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZH::StripOfTimeDrawn", 0x99efe0, first_0x99efe0, (&strip_of_time_drawn), &g_repeats_zzzzzzh);
static const uint8_t first_0xa9a030[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x57, 0x8b, 0xd9};
REWRITE("RepeatsZZZZZZH::PoolSquareUnder", 0xa9a030, first_0xa9a030, (&pool_square_under), &g_repeats_zzzzzzh);
static const uint8_t first_0x438140[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xec, 0x83, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZH::ViewFromAnywhere", 0x438140, first_0x438140, (&view_from_anywhere), &g_repeats_zzzzzzh);
static const uint8_t first_0xbbd970[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xcc, 0x00, 0x00, 0x00, 0x8b, 0x4a};
REWRITE("RepeatsZZZZZZH::LookedWith", 0xbbd970, first_0xbbd970, (&looked_with), &g_repeats_zzzzzzh);
static const uint8_t first_0xa35890[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x88, 0x00, 0x00, 0x00, 0x8b, 0x8e};
REWRITE("RepeatsZZZZZZH::ListBesideLaidOut", 0xa35890, first_0xa35890, (&list_beside_laid_out), &g_repeats_zzzzzzh);
static const uint8_t first_0x9c75e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x01, 0x00, 0x00, 0x53, 0xb8};
REWRITE("RepeatsZZZZZZH::CloudGoesOn", 0x9c75e0, first_0x9c75e0, (&cloud_goes_on), &g_repeats_zzzzzzh);
static const uint8_t first_0x99a270[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x20, 0x53, 0x8b, 0xd9, 0x8b, 0x83};
REWRITE("RepeatsZZZZZZH::OutlinesDrawn", 0x99a270, first_0x99a270, (&outlines_drawn), &g_repeats_zzzzzzh);
static const uint8_t first_0x4c8740[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x8b, 0x5d, 0x08, 0xd9};
REWRITE("RepeatsZZZZZZH::SwingerMoves", 0x4c8740, first_0x4c8740, (&swinger_moves), &g_repeats_zzzzzzh);
static const uint8_t first_0x68d840[] = {0x83, 0xec, 0x38, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xe4, 0x00, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZZZZH::ChoicesShown", 0x68d840, first_0x68d840, (&choices_shown), &g_repeats_zzzzzzh);
