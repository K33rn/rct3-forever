// More of the larger ones: a bar with two marks, a guest let fall, the events of a piece of music put into its bars, squares made level for a building,
// shadows and animations of a model, the tool that lays track, a path joined on, a way wandered, which ride goes by which stops, the squares around
// the park, corners made from bytes, a skin on its bones, a turn by its keys, a cloth's directions.
#include "card_buffers.h"
#include "whereabouts.h"

namespace {
volatile long g_repeats_zzzzzzzzzzg;

// ---- what some of the below share ----
struct Spot2 { float x, y; };
struct Known : Place { uint32_t no_number = NO_NUMBER; };
struct Corner4 { float x, y, z, unknown; };
Exact above(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v <= r ? r : r + 1.0f;
}
float in_one(float its) {   // between none and all
    const float low = its > 1.0f ? 1.0f : its;
    return 0 < low ? low : 0;
}
Exact chance() { return called<Exact>(0x475180); }
enum : uint32_t { SQUARES = 0x24, SQUARE_SIZE = 0x18, SQUARES_A_UNIT = 0x1c };
struct LandSquare { float corners[4]; uint8_t unknown10[2], flags, unknown13[5]; };
static_assert(sizeof(LandSquare) == SQUARE_SIZE);
LandSquare &square_of(uint8_t *grid, uint8_t column, uint8_t row) { return in<LandSquare *>(grid, SQUARES)[row * grid[ACROSS] + column]; }
float land_height(uint8_t *grid, float x, float z) {   // (far below where there is no land)
    const float across = kept(((Exact)x - in<float>(grid, LEFT)) * in<float>(grid, SQUARES_A_UNIT));
    const float along = kept(((Exact)z - in<float>(grid, FRONT)) * in<float>(grid, SQUARES_A_UNIT + 4));
    const float first_across = kept(below(across)), first_along = kept(below(along));
    const int32_t column = whole(first_across), row = whole(first_along);
    if (column < 0 || row < 0 || column >= grid[ACROSS] || row >= grid[ALONG]) return -32768.0f;
    const float *const h = square_of(grid, (uint8_t)column, (uint8_t)row).corners;
    const Exact u = (Exact)across - first_across, v = (Exact)along - first_along, both = u + v;
    if (both > 1.0f) return kept(((1.0f - u) * h[2] + (1.0f - v) * h[1]) + (both - 1.0f) * h[3]);
    return kept(((1.0f - both) * h[0] + u * h[1]) + v * h[2]);
}

// ---- 0x617a00 ----
// A bar on the page that shows two shares: one in its upper half, one in its lower half, with a line around each.
void __stdcall shares_shown(float upper, float lower, uint32_t, const Spot2 *at_, const Spot2 *size) {
    g_repeats_zzzzzzzzzzg++;
    enum : uint32_t { MIDDLE = 0xf430a0, LEFT_END = 0xf4308c, RIGHT_END = 0xf43078, PICTURE_PUT = 0x6957f0, FILLED = 0x694e90, LINE_MADE = 0x695e80, ITS_SIZE = 0xc };
    { const Picture middle(MIDDLE); }
    const auto picture = [](uint32_t name) { return Picture(name).its; };
    void *const left_end = picture(LEFT_END), *const right_end = picture(RIGHT_END);
    const float to_lower = in_one(lower), to_upper = in_one(upper);
    void *const writer = writer_there();
    const uint32_t ends = 0xffadd1ff, back = 0xffa5d0f2, front = 0xff70abf1, edge = 0xff3578ac, as_it_is = 0xffffffff;
    struct Size { float unknown[2], wide, high; };
    const auto size_of = [](void *its) -> const Size & { return *in<const Size *>(its, ITS_SIZE); };
    const Size &l = size_of(left_end), &r = size_of(right_end);
    const Rect inner = {kept((Exact)l.wide + at_->x), at_->y, kept(((Exact)at_->x + size->x) - r.wide), kept(((Exact)l.high + at_->y) - 2.0f)};
    const Rect left_at = {at_->x, at_->y, kept((Exact)l.wide + at_->x), kept((Exact)l.high + at_->y)};
    tell(PICTURE_PUT, writer, &left_at, left_end, &ends, 0u);
    const Exact right_from = ((Exact)at_->x + size->x) - r.wide;
    const Rect right_at = {kept(right_from), at_->y, kept(right_from + r.wide), kept((Exact)at_->y + r.high)};
    tell(PICTURE_PUT, writer, &right_at, right_end, &as_it_is, 0u);
    tell(FILLED, writer, &inner, &back);
    const auto across = [&](float share) { return kept(((Exact)inner.right - inner.left) * share + inner.left); };
    const auto halfway = [&] { return kept(((Exact)inner.bottom - inner.top) * 0.5f + inner.top); };
    const Rect below_it = {inner.left, halfway(), across(to_lower), inner.bottom};
    tell(FILLED, writer, &below_it, &front);
    const Rect above_it = {inner.left, inner.top, across(to_upper), halfway()};
    tell(FILLED, writer, &above_it, &front);
    const auto line = [&](float x, float y, float to_x, float to_y) {
        Spot2 *const ends_of = tell<Spot2 *>(LINE_MADE, writer, &inner, 2u, &edge);
        ends_of[0] = {x, y}, ends_of[1] = {to_x, to_y};
    };
    line(inner.left, inner.top, inner.right, inner.top);
    line(inner.left, inner.bottom, inner.right, inner.bottom);
    line(below_it.right, below_it.top, below_it.right, below_it.bottom);
    line(above_it.right, above_it.top, above_it.right, above_it.bottom);
    if (to_lower != to_upper) {
        const float further = above_it.right < below_it.right ? below_it.right : above_it.right;
        line(inner.left, below_it.top, inner.left < further ? further : inner.left, below_it.top);
    }
}

// ---- 0x7d5f80 ----
// A guest let fall, faster and faster but no faster than their kind does: onto a path, a piece of scenery, into water or onto the land.
void __thiscall guest_falls(uint8_t *self, float elapsed) {
    g_repeats_zzzzzzzzzzg++;
    enum At : uint32_t { X = 0x80, Y = 0x84, Z = 0x88, DOES = 0xb8, KIND = 0x120, KIND_TOO = 0x121, STATE = 0x190, HAS_BEGUN = 0x194, WAITS = 0x1a4, WHAT_IT_DOES = 0x318, SPEED = 0x39c, IS_THROWN = 0x3d4 };
    enum : uint32_t { FALLS = 2, GETS_UP = 0x7d56d0, DOES_NEXT = 0x7cd220, PATHS = 0x40a010, PATH_AT = 0x71b370, THINGS = 0x13cdfe4, THING_AT = 0xa9f170, THING_LEVEL = 0x134, THING_TOP = 0xab1f20 };
    enum : uint32_t { ON_THING = 0x103, SWIMS = 3, WATERS = 0x436770, WATER_AT = 0x93e7d0, STANDS_IN = 0x7b05e0 };
    const float a_bit = 0.01f;
    in(self, DOES) = in(self, WHAT_IT_DOES);
    float &speed = in<float>(self, SPEED);
    if (!in(self, HAS_BEGUN)) speed = 0, in(self, HAS_BEGUN) = 1;
    const float fastest = self[KIND] == 0 ? 4.0f : self[KIND] == 1 ? 4.5f : 5.0f;
    const Exact faster = (Exact)elapsed * 8.0f + speed;
    speed = kept(faster);
    if (faster > fastest) speed = fastest;
    const float down = kept((Exact)elapsed * speed);
    const Place there = in<Place>(self, X);
    float y = kept((Exact)there.y - down);
    const float land = land_height(grid_known(), there.x, there.z);
    const auto falls = [&] { return in(self, STATE) == FALLS; };
    const auto stands = [&] {   // (or goes on with what it did)
        if (in(self, IS_THROWN)) of(GETS_UP, self);
        else {
            in(self, WAITS) = 0;
            tell(DOES_NEXT, self, 0u, 0u);
        }
    };
    const auto goes_through = [&](Exact over) { return !(over < -a_bit) && over <= (Exact)down + a_bit; };   // what is this far above where it will be
    bool is_under_path = false;
    float height;
    if (falls() && tell(PATH_AT, called<void *>(PATHS), &there, &height)) {
        is_under_path = height < y;
        if (goes_through((Exact)height - y)) {
            stands();
            y = height;
        }
    }
    if (falls())
        if (void *const thing = tell<void *>(THING_AT, at<void *>(THINGS), &there); thing && (Exact)in<int32_t>(thing, THING_LEVEL) > y) {
            y = kept(tell<Exact>(THING_TOP, thing, &there));
            tell(DOES_NEXT, self, (uint32_t)ON_THING, 0u);
        }
    if (falls() && tell<uint8_t>(WATER_AT, called<void *>(WATERS), there.x, there.z, &height, 0u)) {
        const float deep = kept((Exact)height - land), stands_in = kept(((Exact(__fastcall *)(uint32_t, uint32_t, uint32_t))STANDS_IN)(self[KIND], self[KIND_TOO], 0));
        if (goes_through(((Exact)height - y) - stands_in)) {
            if (deep < stands_in) {
                stands();
                y = land;
            } else {
                y = kept((Exact)height - stands_in);
                tell(DOES_NEXT, self, (uint32_t)SWIMS, 0u);
            }
        }
    }
    if (falls() && !(land < y) && (!is_under_path || ((Exact)land - down) - a_bit <= y)) {
        y = land;
        stands();
    }
    in<Place>(self, X) = {there.x, y, there.z};
}

// ---- 0xa92520 ----
// The tool that puts things on the land as the pointer moves: the square that it is on and the height that it is held at, what was shown before taken
// away and what would be there now shown.
void __thiscall tool_moved(uint8_t *self, const Spot2 *pointer) {
    g_repeats_zzzzzzzzzzg++;
    enum At : uint32_t { IS_ON = 0x114, IS_RAISING = 0x12c, RAISED_AT = 0x130, KIND = 0x140, RIDE = 0x144, COLOUR = 0x148, OTHER = 0x14c, PICTURE = 0x198, IS_HELD = 0x1dc, WAS_HELD = 0x1e0, HELD_Y = 0x1e4, HELD_LEVEL = 0x1e8, HELD_HOW = 0x1ec };
    enum More : uint32_t { COLUMN = 0x1f0, ROW = 0x1f1, FOUND = 0x200, IS_FREE = 0x211, PLACE = 0x218, FROM_CAMERA = 0x140 };
    enum : uint32_t { NOW = 0x13cdf88, PICTURES = 0x13cdfe4, ONES_OWN = 0x12f56d8, FLAGS = 0x10f24fc, FIRST = 0x10f2500, HOW_HELD = 0xa92360, TOOL_SEEN = 0x5f79d0, LINE_FROM = 0xcd79c0, SQUARE_UNDER = 0xa91e70 };
    enum : uint32_t { LIGHTS = 0x436100, LIT_AGAIN = 0x8dd710 };
    const auto column = [self] { return (uint32_t)self[COLUMN]; };
    const auto row = [self] { return (uint32_t)self[ROW]; };
    const uint32_t old_column = column(), old_row = row(), old_colour = in(self, COLOUR), old_level = at(NOW);
    const auto is_moved = [&] { return column() != old_column || row() != old_row || at(NOW) != old_level; };
    const uint8_t is_held = self[IS_HELD];
    if (is_held && !self[WAS_HELD]) {
        in<float>(self, HELD_Y) = pointer->y;
        in(self, HELD_LEVEL) = at(NOW);
        in<float>(self, HELD_HOW) = kept(tell<Exact>(HOW_HELD, self, pointer));
    }
    self[WAS_HELD] = is_held;
    bool is_level_kept = at(FLAGS) >> 1 & 1;
    of(TOOL_SEEN, self);
    if (self[IS_ON] && !self[WAS_HELD] && !self[IS_FREE]) at(NOW) = at(ONES_OWN), is_level_kept = false;
    if (self[WAS_HELD]) {
        const Spot2 spot = *pointer;
        uint8_t *const camera = camera_now();
        void *const page = at<void *>(PAGE);
        const Exact page_wide = wide(page), page_high = high(page);
        Known from, ahead;
        const float y = kept((((Exact)spot.y + spot.y) - page_high) / page_high), x = kept((((Exact)spot.x + spot.x) - page_wide) / page_wide);
        tell(LINE_FROM, camera, x, y, &from, &ahead);
        grid_known();
        Place &raised_at = in<Place>(self, RAISED_AT);
        if (self[IS_RAISING]) {   // (on the upright plane there that faces the camera)
            const Exact way_x = -(Exact)in<float>(camera, FROM_CAMERA);
            const float way_z = kept(-(Exact)in<float>(camera, FROM_CAMERA + 8));
            const float length = kept(root((Exact)way_z * way_z + way_x * way_x));
            Exact x1 = way_x, y1 = 0, z1 = 1;
            if (length != 0) {
                const Exact scale = 1.0f / (Exact)length;
                const float rounded = kept(scale);
                x1 = way_x * scale, y1 = (Exact)rounded * 0.0f, z1 = (Exact)way_z * rounded;
            }
            const Exact off_x = (Exact)raised_at.x - from.x, off_y = (Exact)raised_at.y - from.y, off_z = (Exact)raised_at.z - from.z;
            const Exact far_off = ((off_z * z1 + off_y * y1) + off_x * x1) / ((z1 * ahead.z + y1 * ahead.y) + x1 * ahead.x);
            at<int32_t>(NOW) = whole(far_off * ahead.y + from.y);
        } else if (__builtin_fabsl((Exact)ahead.y) > 1e-5f) {
            self[IS_RAISING] = 1;
            const Exact far_off = ((Exact)in<int32_t>(self, HELD_LEVEL) - from.y) / ahead.y;
            const float by_x = kept(ahead.x * far_off), by_y = kept(ahead.y * far_off);
            const Exact by_z = far_off * ahead.z;
            raised_at = {kept((Exact)by_x + from.x), kept((Exact)by_y + from.y), kept(by_z + from.z)};
        }
    } else {
        self[IS_RAISING] = 0;
        const uint32_t is_kept = is_level_kept || in(self, KIND) == 1;
        tell(SQUARE_UNDER, self, pointer, self + COLUMN, self + ROW, &at(NOW), self + COLOUR, self + FOUND, is_kept);
    }
    if (!is_moved() && in(self, COLOUR) == old_colour) return;
    const auto shown_now = [self] { return in<void *>(self, PICTURE); };
    if (shown_now()) {
        tell(0xabff60, shown_now(), old_column, old_row, old_column, old_row);
        tell(0xac0a50, shown_now(), 0u, old_column, old_row, old_column, old_row);
        if (is_moved()) of(LIT_AGAIN, called<void *>(LIGHTS));
    }
    in(self, PICTURE) = tell(0xa9f290, at<void *>(PICTURES), at(NOW));
    if (in<int32_t>(self, RIDE) >= 0) {
        if ((in(self, KIND) == 2 || in(self, KIND) == 3) && is_moved()) {
            uint32_t levels[6];
            const uint32_t now = at(NOW);
            tell(0x843920, levels, column(), row(), column(), row(), now - at(FIRST), now);
            const uint32_t since = at(NOW) - at(FIRST);
            tell(0x8dee80, called<void *>(LIGHTS), levels, since, 0u);
        }
        uint32_t place[3];
        ask(in<uint8_t *>(self, PLACE) + 0x10, 4, place, 0u);
        const uint32_t flags = at(FLAGS);
        const auto is_set = [flags](uint32_t bit) { return flags >> bit & 0xffffff01; };
        tell(0xac2830, shown_now(), in(self, OTHER), at(FIRST), in(self, RIDE), column(), row(), is_set(0), is_set(2), is_set(3), in(self, COLOUR), place);
    }
    if (in(self, KIND) == 1)
        if (void *const picture = shown_now()) tell(0xac0a50, picture, 1u, column(), row(), column(), row());
}

// ---- 0x7143c0 ----
// How the path that is begun would be joined to what the pointer is on: from its middle, or going on from one of its sides, as high and as steep as is asked.
struct Joint {
    uint8_t is_there, is_new, unknown02[2];
    int32_t column, row;
    uint32_t how;
    uint32_t from[5];
    uint32_t bend, side;
    int32_t high;
};
static_assert(offsetof(Joint, high) == 0x2c);
void __thiscall joint_found(uint8_t *self, Joint *joint) {
    g_repeats_zzzzzzzzzzg++;
    enum At : uint32_t { ON = 0x150, ON_EDGE = 0x154, COLUMN = 0x160, ROW = 0x164, SIDES = 0x168, STEEPER = 0x20c, HIGHER = 0x2f0 };
    enum : uint32_t { NOT_THERE = 0x714120, WHAT_IT_IS = 0x713460, HANDLE_OF = 0x805700, PATH_PART = 0x13063f0, IS_PATH = 0x713080, NEAREST_SIDE = 0x713520, TO_NEXT = 0x713650, LEVELS = 0x8bcf80 };
    enum : uint32_t { PATHS = 0x40a010, ENDS_AT = 0x71da80, IS_RAISED = 0x1306224, MAY_BE = 0x713180, MADE_TO_FIT = 0x713f10 };
    enum On : uint32_t { NOTHING, ON_SQUARE, FIRST_SIDE = 3, LAST_SIDE = 5 };
    enum How : uint32_t { LEVEL, UP_OR_DOWN, TO_OTHER };
    enum Bend : uint32_t { STRAIGHT, AS_IT_IS = 3, BENDS = 6 };
    of(NOT_THERE, joint);
    uint8_t *const what = of<uint8_t *>(WHAT_IT_IS, self);
    if (!what) return;
    forget((uint8_t *)joint->from);
    refer((uint8_t *)joint->from, of<uint8_t *>(HANDLE_OF, what));
    const uint32_t on = in(self, ON);
    if (on == ON_SQUARE) {
        joint->is_there = joint->is_new = 1;
        joint->column = in<int32_t>(self, COLUMN), joint->row = in<int32_t>(self, ROW);
        joint->side = 0, joint->bend = AS_IT_IS;
        joint->high = whole((Exact)square_of(grid_known(), self[COLUMN], self[ROW]).corners[0] * 4.0f * 0.25f);
        joint->how = part_in(what, PATH_PART) ? LEVEL : TO_OTHER;
        joint->high += in<int32_t>(self, HIGHER);
        if (in<int32_t>(self, HIGHER) > 0 && joint->how == LEVEL) joint->bend = STRAIGHT, joint->how = UP_OR_DOWN;
        return;
    }
    if (on == NOTHING) return;
    joint->column = in<int32_t>(self, COLUMN), joint->row = in<int32_t>(self, ROW);
    struct Side { uint8_t is_met, unknown1[3]; int32_t high; uint32_t bend; };
    const Side *const sides = &in<const Side>(self, SIDES);
    const int32_t kind = in<int32_t>(self, ON);
    if (kind >= FIRST_SIDE && kind <= LAST_SIDE) {
        joint->side = 0;
        while (!sides[joint->side].is_met && (int32_t)++joint->side < 3) {}
    } else joint->side = of(NEAREST_SIDE, self + ON_EDGE);
    tell(TO_NEXT, self, joint);
    const Side &its = sides[(int32_t)joint->side];
    if (its.is_met) {
        joint->is_there = joint->is_new = 1;
        joint->high = its.high;
        joint->bend = its.bend;
        joint->how = of(IS_PATH, what) ? joint->bend != AS_IT_IS : (uint32_t)TO_OTHER;
    } else of(NOT_THERE, joint);
    if (!joint->is_there) return;
    const float turns = kept((Exact)in<float>(self, STEEPER) * -0.06666667f);
    static const uint32_t STEEPER_THAN[BENDS] = {5, 4, 2, 5, 0, 2}, LESS_STEEP_THAN[BENDS] = {4, 1, 5, 4, 1, 0};
    for (int32_t left = whole(kept(in<float>(self, STEEPER) < 0 ? below(turns) : above(turns))); left; left += left > 0 ? -1 : 1) joint->bend = (left > 0 ? STEEPER_THAN : LESS_STEEP_THAN)[joint->bend];
    if (joint->how == LEVEL && joint->bend != AS_IT_IS) joint->how = UP_OR_DOWN;
    const auto is_raised = [] { return at<uint8_t>(IS_RAISED) != 0; };
    const auto ends = [&](void *paths, float (&to)[4], uint8_t column, uint8_t row) { tell(ENDS_AT, paths, to, (uint32_t)row, (uint32_t)column, (uint32_t)(uint8_t)joint->side); };
    const auto apart = [](float one, float other) { return __builtin_fabsl((Exact)one - other); };
    if (joint->bend == AS_IT_IS) {
        float lowest, highest;
        tell(LEVELS, grid_known(), (uint32_t)(uint8_t)joint->column, (uint32_t)(uint8_t)joint->row, &lowest, &highest);
        bool is_too_steep = (Exact)highest - lowest > 2.0f && !is_raised();
        if (!is_too_steep) {
            float there[4], here[4];
            void *const paths = called<void *>(PATHS);
            ends(paths, there, (uint8_t)joint->column, (uint8_t)joint->row);
            ends(paths, here, self[COLUMN], self[ROW]);
            if (is_raised()) is_too_steep = (Exact)there[0] - here[2] > 3.0f && (Exact)there[1] - here[3] > 3.0f;
            else is_too_steep = apart(there[0], here[2]) > 2.0f || apart(there[1], here[3]) > 2.0f;
        }
        if (is_too_steep) {
            joint->bend = STRAIGHT;
            if (joint->how == LEVEL) joint->how = UP_OR_DOWN;
        }
    } else if (joint->bend == STRAIGHT) {
        const float level = (float)joint->high;
        float there[4];
        ends(called<void *>(PATHS), there, (uint8_t)joint->column, (uint8_t)joint->row);
        if (apart(there[0], level) < 1.0f && apart(there[1], level) < 1.0f && apart(level, there[2]) < 2.0f && apart(level, there[3]) < 2.0f) {
            if (joint->how == UP_OR_DOWN) joint->how = LEVEL;
            else if (joint->how == TO_OTHER) joint->bend = AS_IT_IS;
        }
    }
    if (!tell<uint8_t>(MAY_BE, joint, (uint32_t)at<uint8_t>(IS_RAISED))) tell(MADE_TO_FIT, self, joint);
}

// ---- 0x8854b0 ----
// What happens in a piece of music put in order into its bars: the beats of two tracks, and the events of two more with what each of them is.
struct Clock { float all; int32_t many; uint32_t unknown8; const float *bars; };
struct MusicEvent { float when; uint32_t kind; };
struct Happening { float when; uint32_t its; };
int32_t bar_of(const Clock &clock, Exact when) {
    Exact so_far = 0;
    int32_t bar = 0;
    for (; bar < clock.many; bar++) {
        so_far = so_far + clock.bars[bar];
        if (when < so_far) break;
    }
    return bar;
}
void __fastcall music_barred(uint8_t *self) {
    g_repeats_zzzzzzzzzzg++;
    enum At : uint32_t { BARS = 0xd4, WHICH = 0xdc, PLAYER = 0xe0, TRACK = 0xfc, SECOND = 0x108, THIRD = 0x110, FOURTH = 0x11c };
    enum Track : uint32_t { CLOCK = 0xdc, BEATS_MANY = 0xf4, EVENTS_MANY = 0xf8, BEATS = 0xfc, EVENTS = 0x100 };
    enum : uint32_t { BEGINS_AT = 0x884680, TRACK_RESET = 0x82b320, THIRD_RESET = 0x8278b0, FOURTH_RESET = 0x8278f0, MIXER = 0x170, VOICES = 0x158 };
    enum Kind : uint32_t { NONE, BEAT, SECOND_BEAT, THIRD_EVENT, FOURTH_EVENT };
    struct Bars { uint32_t unknown[2]; int32_t many; uint32_t **all; };
    const auto bars = [&]() -> const Bars & { return *in<const Bars *>(self, BARS); };
    const auto track = [&](uint32_t which) { return in<uint8_t *>(self, which); };
    const auto events = [&](uint32_t which) { return in<const Happening *>(track(which), EVENTS); };
    const auto clock = [&]() -> const Clock & { return in<const Clock>(track(TRACK), CLOCK); };
    uint32_t *to = bars().all[0];
    int32_t beat = 0, second_beat = 0, third = 0, fourth = 0, bar = 0;
    Exact third_from = 0;   // (when the one before was, or the bar began)
    float fourth_from = 0, bar_from = 0, last = 0;
    for (;;) {
        float when = clock().all;
        uint32_t kind = NONE;
        if (in<int32_t>(track(TRACK), BEATS_MANY) > beat) when = in<const float *>(track(TRACK), BEATS)[beat], kind = BEAT;
        if (in<int32_t>(track(SECOND), BEATS_MANY) > second_beat)
            if (const float its = in<const float *>(track(SECOND), BEATS)[second_beat]; its <= when) when = its, kind = SECOND_BEAT;
        const auto sounds_at = [&](float its, Exact from) { const int32_t in_bar = bar_of(clock(), its); return bar_of(clock(), from) == in_bar ? from : tell<Exact>(BEGINS_AT, (void *)&clock(), in_bar); };
        if (in<int32_t>(track(THIRD), EVENTS_MANY) > third)
            if (const Exact its = sounds_at(events(THIRD)[third].when, third_from); its <= when) when = kept(its), kind = THIRD_EVENT;
        if (in<int32_t>(track(FOURTH), EVENTS_MANY) > fourth)
            if (const Exact its = sounds_at(events(FOURTH)[fourth].when, fourth_from); its <= when) when = kept(its), kind = FOURTH_EVENT;
        if (kind == NONE) break;
        int32_t in_bar = bar_of(clock(), when);
        if (in_bar >= bars().many) in_bar = bars().many - 1;
        while (bar < in_bar) {   // (the rest of a bar is nothing)
            *(MusicEvent *)to = {kept(third_from - bar_from), NONE};
            Exact begins = 0;
            for (int32_t i = 0; i <= bar; i++) begins = begins + clock().bars[i];
            third_from = begins, fourth_from = bar_from = kept(begins);
            to = bars().all[++bar];
        }
        last = kept((Exact)when - bar_from);
        *(MusicEvent *)to = {last, kind};
        to += 2;
        if (kind == BEAT) beat++;
        else if (kind == SECOND_BEAT) second_beat++;
        else {
            const Happening &its = events(kind == THIRD_EVENT ? THIRD : FOURTH)[kind == THIRD_EVENT ? third++ : fourth++];
            to[0] = its.its;
            *(float *)&to[1] = kept((Exact)its.when - bar_from);
            to += 2;
            if (kind == THIRD_EVENT) third_from = its.when;
            else fourth_from = its.when;
        }
    }
    for (float left = last; bar < bars().many; left = 0) {
        *(MusicEvent *)to = {left, NONE};
        if (++bar < bars().many) to = bars().all[bar];
    }
    const auto reset = [&](uint32_t how) { tell(how, in<void *>(in<void *>(track(PLAYER), MIXER), VOICES), in(self, WHICH)); };
    if (!in(track(TRACK), BEATS_MANY)) reset(TRACK_RESET);
    if (!in(track(THIRD), EVENTS_MANY)) reset(THIRD_RESET);
    if (!in(track(FOURTH), EVENTS_MANY)) reset(FOURTH_RESET);
}

// ---- 0xb83510 ----
// A model's animations mixed as much as each of them counts now, then its box, for its shadow and its light.
void __fastcall model_kept_up(uint8_t *self) {
    g_repeats_zzzzzzzzzzg++;
    enum At : uint32_t { MOVES = 4, MOVES_MANY = 8, PLACE = 0x40, HAS_SHADOW = 0x51, LIGHT = 0x9c, SHADOW = 0xa0, SHAPE = 0xa4, MODEL = 0xa8, MIXER = 0xb0 };
    enum : uint32_t { ANIMATED = 0xbbd140, MIXED = 0xbbd020, POSED = 0xbbbfe0, SHARE_SET = 0xbb7670, PLACE_SET = 0xbb7660, SPEED_SET = 0xbb7650, GOES_ROUND = 0xbb7630, LET_GO = 0xbbcf90 };
    enum : uint32_t { SHADOWS = 0x8ea330, BLOB = 0xf720ec, KINDS = 0x130bb48, LIKE = 0x8ea090, SHADOW_MADE = 0x8eb0f0, SHADOW_SHOWN = 0x8e8460, HIGH_UP = 0x8e83b0, DARK = 0x8e81e0, SHADOW_MOVED = 0x8e8140, IS_PLAIN = 0x10f2958 };
    struct Move { int32_t which; float when, share; void *its; void **animation; };
    struct Kinds { uint32_t unknown[2]; int32_t many; void *const *all; const float *lengths; };
    struct Shape { uint32_t unknown0; const Kinds *kinds; float wide, high, deep; };
    struct How { uint8_t goes_round, is_mixed; uint32_t unknown4; float speed; uint32_t order; float share; uint32_t unknown14; };
    static_assert(sizeof(Move) == 0x14 && sizeof(How) == 0x18);
    if (!in(self, MODEL)) return;
    const auto shape = [&]() -> const Shape & { return *in<const Shape *>(self, SHAPE); };
    for (int32_t i = 0; i < in<int32_t>(self, MOVES_MANY); i++) {
        const auto its = [&]() -> Move & { return in<Move *>(self, MOVES)[i]; };
        const auto animation = [&] { return *its().animation; };
        if (its().share > 0) {
            const Kinds &kinds = *shape().kinds;
            its().its = its().which < kinds.many ? kinds.all[its().which] : nullptr;
            if (!its().its) continue;
            if (!its().animation) {
                void **const kept_in = (void **)memory(4);
                if (kept_in) *kept_in = nullptr;
                its().animation = kept_in;
            }
            if (!animation()) {
                const How how = {1, 1, 0, 1, 4, its().share, 0};
                tell(ANIMATED, in<void *>(self, MIXER), its().animation, its().its, &how);
            }
            if (animation()) tell(SPEED_SET, animation(), 1.0f);
            if (animation()) tell(GOES_ROUND, animation(), 1u);
            if (const float share = its().share; animation()) tell(SHARE_SET, animation(), share);
            const float place = kept((Exact)its().when / shape().kinds->lengths[its().which]);
            if (animation()) tell(PLACE_SET, animation(), place);
        } else if (its().its) {
            its().its = nullptr;
            if (animation()) tell(SHARE_SET, animation(), 0.0f);
            if (animation()) of(LET_GO, animation());
            if (void **const kept_in = its().animation) {
                if (*kept_in) of(LET_GO, *kept_in);
                destroyed(kept_in);
            }
            its().animation = nullptr;
        }
    }
    tell(MIXED, in<void *>(self, MIXER), 0u, 1u);
    tell(POSED, in<void *>(self, MIXER), 0u);
    const Place there = in<Place>(self, PLACE);
    const float tall = shape().high;
    Known low, high;
    low.y = there.y;
    if (!at<uint8_t>(IS_PLAIN)) {   // (as wide as it is deep)
        const Exact half = __builtin_fabsl((Exact)shape().deep) * 0.5f;
        low.x = kept(there.x - half), low.z = kept(there.z - half);
        high.x = kept(there.x + half), high.y = kept(__builtin_fabsl((Exact)tall) + there.y), high.z = kept(half + there.z);
    } else {   // (less when it is low)
        const float half_tall = kept((Exact)tall * 0.5f), share = half_tall > 1.0f ? 1.0f : half_tall;
        const Exact half_deep = __builtin_fabsl((Exact)shape().deep) * share * 0.5f, half_wide = __builtin_fabsl((Exact)shape().wide) * share * 0.5f;
        low.x = kept((Exact)there.x - kept(half_wide)), low.z = kept((Exact)there.z - kept(half_deep));
        high.x = kept((Exact)there.x + kept(half_wide)), high.y = kept((Exact)kept(__builtin_fabsl((Exact)tall) * share) + there.y), high.z = kept(half_deep + there.z);
    }
    if (self[HAS_SHADOW]) {
        void *const shadows = called<void *>(SHADOWS);
        int32_t &shadow = in<int32_t>(self, SHADOW);
        if (shadow < 0) {
            Found blob;
            tell(0x403f30, &blob, words(BLOB), (uint32_t)KINDS, 1u);
            uint8_t *const like = tell<uint8_t *>(LIKE, shadows, blob.its);
            shadow = tell<int32_t>(SHADOW_MADE, shadows, &low, &high, like ? like + 4 : nullptr, 1u, 1u, in(self, LIGHT), 0u);
            tell(SHADOW_SHOWN, shadows, shadow, 1u);
            tell(HIGH_UP, shadows, shadow, kept((Exact)tall * 10.0f));
            tell(DARK, shadows, shadow, 1.0f);
        } else tell(SHADOW_MOVED, shadows, shadow, &low, &high);
    }
    enum : uint32_t { MODELS = 0x425920, LIGHTS = 0x78, LIT_IN = 0x9fb360 };
    tell(LIT_IN, in<void *>(called<void *>(MODELS), LIGHTS), in(self, LIGHT), &low, &high);
}

// ---- 0x82f120 ----
// The squares that a building would stand on made level, or how much of the land would have to be moved for it.
Exact __fastcall made_level(int32_t x, int32_t z, uint32_t way, float height, const uint8_t *plan, uint8_t is_done) {
    g_repeats_zzzzzzzzzzg++;
    enum Plan : uint32_t { FLAGS = 4, PLAN_WIDE = 0x10, PLAN_DEEP = 0x14, PLAN_SQUARES = 0x18, EDGES_TOO = 2, HOW_CHANGED = 3, CHANGED = 0xc };
    enum : uint32_t { TURNED = 0x8275d0, WIDENED = 0x8bcff0, LAND_CHANGED = 0x8fb270 };
    enum : int32_t { NONE_YET = 99999999 };
    struct PlanSquare { uint8_t is_used, unknown1[0x13]; };
    const bool has_edges = in((void *)plan, FLAGS) >> EDGES_TOO & 1;
    uint8_t *const grid = grid_known();
    Exact moved = 0;
    int32_t left = NONE_YET, top = NONE_YET, right = -NONE_YET, bottom = -NONE_YET;
    const auto levelled = [&](int32_t column, int32_t row, uint32_t corner) {
        float &its = square_of(grid, (uint8_t)column, (uint8_t)row).corners[corner];
        if (is_done) its = height;
        else moved = moved + __builtin_fabsl((Exact)height - its);
    };
    const auto plan_wide = [&] { return in<int32_t>((void *)plan, PLAN_WIDE); };
    for (int32_t b = 0; b < in<int32_t>((void *)plan, PLAN_DEEP); b++) {
        for (int32_t a = 0; a < plan_wide(); a++) {
            if (!(in<const PlanSquare *>((void *)plan, PLAN_SQUARES)[plan_wide() * b + a].is_used & 1)) continue;
            int32_t column, row;
            ((void(__fastcall *)(int32_t, int32_t, int32_t, int32_t, int32_t *, int32_t *, uint32_t, const uint8_t *))TURNED)(x, z, a, b, &column, &row, way, plan);
            for (uint32_t corner = 0; corner < 4; corner++) levelled(column, row, corner);
            if (has_edges) {   // (the corners of the squares around it that are the same ones)
                const bool has_left = column > 0, has_right = column < grid[ACROSS], has_above = row > 0, has_below = row < grid[ALONG];
                if (has_left) levelled(column - 1, row, 3), levelled(column - 1, row, 1);
                if (has_above) levelled(column, row - 1, 2), levelled(column, row - 1, 3);
                if (has_right) levelled(column + 1, row, 2), levelled(column + 1, row, 0);
                if (has_below) levelled(column, row + 1, 0), levelled(column, row + 1, 1);
                if (has_left && has_above) levelled(column - 1, row - 1, 3);
                if (has_left && has_below) levelled(column - 1, row + 1, 1);
                if (has_right && has_above) levelled(column + 1, row - 1, 2);
                if (has_right && has_below) levelled(column + 1, row + 1, 0);
            }
            if (column < left) left = column;
            if (row < top) top = row;
            if (column > right) right = column;
            if (row > bottom) bottom = row;
        }
    }
    if (!is_done) return moved;
    if (has_edges) {
        uint8_t its[4] = {(uint8_t)left, (uint8_t)top, (uint8_t)right, (uint8_t)bottom};
        for (uint32_t i = 0; i < 2; i++) tell(WIDENED, grid, &its[0], &its[1], &its[2], &its[3]);
        left = its[0], top = its[1], right = its[2], bottom = its[3];
    }
    ask(grid, CHANGED, left, top, right, bottom, (uint32_t)HOW_CHANGED);
    ((void(__fastcall *)(uint8_t, uint8_t, int32_t, int32_t))LAND_CHANGED)((uint8_t)left, (uint8_t)top, right, bottom);
    return 0;
}

// ---- 0x7e5fa0 ----
// A way to wander along, square by square: of those that can be gone to from each, one by chance, those further round less often. None when it came to too few.
struct Step {
    union { uint8_t *piece; uint8_t at[4]; };
    int32_t unknown4;
    float cost;
    uint16_t many;
    uint8_t turn, how;
    uint32_t unknown10;
};
static_assert(sizeof(Step) == 0x14);
uint8_t __stdcall way_wandered(uint32_t *way, void *within, uint32_t who, const Step *start, uint8_t may_leave, int32_t least, int32_t most, float costs, float costs_more, uint8_t goes_straight) {
    g_repeats_zzzzzzzzzzg++;
    enum : uint32_t { TIMER = 0x130a1a0, PLACES = 0x130a194, PLACES_ROOM = 0x130a198, ROOM_MADE = 0x7e5350, LONGER = 0x417a20, WAY_LONGER = 0x7e5110, MIDDLE_OF = 0x726930, IS_WITHIN = 0x7ae680, CAN_GO = 0x7e55d0 };
    enum : uint32_t { TURN_COSTS = 0xf733f8, TURNS = 8, WAYS = 4, MORE = 0x40, ON_PIECE = 6, COLUMN = 0x88, ROW = 0x89, PIECE_KIND = 0x8b, QUEUE = 2, FREE = 2, BY_PIECE = 2 };
    const Timed timed(TIMER);
    uint8_t *const grid = grid_there();
    Step step = *start;
    const bool is_from_queue = start->how & ON_PIECE && start->piece[PIECE_KIND] == QUEUE;
    tell(ROOM_MADE, &at(PLACES), (uint32_t)MORE);
    const auto place = [](int32_t i) -> Place & { return (Place &)at<Corner4 *>(PLACES)[i]; };
    const auto put_at = [&](Place &to, const Step &its) {
        if (its.how & ON_PIECE) {
            float room[4];
            to = *tell<const Place *>(MIDDLE_OF, its.piece, room);
            return;
        }
        const uint8_t column = its.at[0], row = its.at[1];
        const float *const h = square_of(grid, column, row).corners;
        to.x = kept(((Exact)column + 0.5f) * in<float>(grid, WIDE) + in<float>(grid, LEFT));
        to.y = kept(((Exact)h[2] + h[1]) * 0.5f);
        to.z = kept(((Exact)row + 0.5f) * in<float>(grid, DEEP) + in<float>(grid, FRONT));
    };
    const auto is_taken = [&](uint8_t column, uint8_t row) { return !(square_of(grid, column, row).flags & FREE); };
    int32_t many = 1;
    const bool starts_on_piece = start->how & ON_PIECE;
    const uint8_t column = starts_on_piece ? start->piece[COLUMN] : start->at[0], row = starts_on_piece ? start->piece[ROW] : start->at[1];
    put_at(place(0), *start);
    const bool is_start_taken = is_taken(column, row);
    while (many < most) {
        struct Next { uint8_t *piece; uint8_t is_square, can, is_taken; float share; } next[WAYS];
        bool has_free = false;
        for (uint32_t i = 0; i < WAYS; i++) {
            Next &its = next[i];
            void *const inside = within && tell<uint8_t>(IS_WITHIN, within, (uint32_t)column, (uint32_t)row) ? within : nullptr;
            its.is_square = may_leave;
            uint8_t unused = 0, turn = (uint8_t)i;
            its.can = tell<uint8_t>(CAN_GO, &step, &its.piece, &its.is_square, &unused, &turn, grid, inside, who, -1, 0u);
            its.is_taken = 0;
            if (its.can && !is_from_queue && !its.is_square && its.piece[PIECE_KIND] == QUEUE) its.can = 0;
            if (its.can) {
                const uint8_t *const square = (const uint8_t *)&its.piece;
                its.is_taken = its.is_square ? is_taken(square[0], square[1]) : is_taken(its.piece[COLUMN], its.piece[ROW]);
                if (!is_start_taken) its.can = !its.is_taken;
            }
            if (goes_straight && (step.turn ^ i) == 1 && many > 1) its.can = 0;   // (not back again)
            if (its.can) {
                its.share = kept(1.0f / ((Exact)costs_more * at<float>(TURN_COSTS + (step.turn + i * TURNS) * 4) + costs));
                if (!its.is_taken) has_free = true;
            }
        }
        if (has_free)
            for (Next &its : next)
                if (its.is_taken) its.can = 0;
        Exact all = 0;
        for (const Next &its : next)
            if (its.can) all = all + its.share;
        if (!(all > 0)) break;
        const float rounded = kept(all);
        Exact left = chance() * rounded;
        int32_t chosen = -1;
        for (uint32_t i = 0; i < WAYS; i++) {
            if (!next[i].can) continue;
            left = left - next[i].share;
            chosen = (int32_t)i;
            if (left <= 0) break;
        }
        const Next &its = next[chosen];
        step.cost = kept((Exact)step.cost + 1.0f / (Exact)its.share);
        step.piece = its.piece;
        step.unknown4 = -1;
        step.many++;
        step.turn = (uint8_t)chosen;
        step.how = its.is_square ? 0 : BY_PIECE;
        if (many >= at<int32_t>(PLACES_ROOM)) tell(LONGER, &at(PLACES), at(PLACES_ROOM) + MORE);
        put_at(place(many++), step);
        if (many > least) {
            const float so_far = kept((Exact)(many + 1 - least) / (most - least + 1));
            if (const Exact limit = chance(); (Exact)so_far * so_far > limit) break;
        }
    }
    if (many <= least) return 0;
    tell(WAY_LONGER, way, many);
    for (int32_t i = 0; i < many; i++) memcpy((*(Corner4 **)way) + i, &place(i), sizeof(Place));
    return 1;
}

// ---- 0x58ee80 ----
// Which ways go between which stops: the way that is nearest to each place asked for, and for each way the stops nearest to where it begins and ends.
// 0 when all is well, otherwise what was wrong last.
struct Marks {   // (one bit each)
    uint32_t many, room;
    uint32_t *all;
    static uint32_t words_for(uint32_t bits) { return (bits + 31) >> 5; }
    void cleared() { if (all) memset(all, 0, words_for(many) * 4); }
    void set(uint32_t i) {
        if (i + 1 > many) {
            if (i + 1 > room) {
                const uint32_t wanted = words_for(i + 1), had = room >> 5;
                uint32_t *const longer = (uint32_t *)room_for_many(wanted * 4);
                memcpy(longer, all, had * 4);
                memset(longer + had, 0, (wanted - had) * 4);
                freed(all);
                all = longer, room = wanted << 5;
            }
            many = i + 1;
        }
        all[i >> 5] |= 1u << (i & 31);
    }
    void copied(const Marks &from) {
        freed(all);
        room = from.room, many = from.many;
        all = (uint32_t *)room_for_many((from.room >> 5) * 4);
        memcpy(all, from.all, words_for(many) * 4);
    }
};
struct Stop { int32_t way; Marks wanted; uint8_t is_end, unknown11[3]; };
static_assert(sizeof(Stop) == 0x14);
uint32_t __fastcall ways_matched(uint8_t *self) {
    g_repeats_zzzzzzzzzzg++;
    enum At : uint32_t { STOPS = 0, FURTHEST = 8, NETWORK = 0xc, IS_KNOWN = 0x10 };
    enum Network : uint32_t { WAYS = 4, WAYS_MANY = 8, STATIONS = 0xc, BROUGHT_UP = 0x58ea70, PLACES_MANY = 8, PLACE_AT = 0xc };
    enum Line : uint32_t { POINTS_MANY = 0x20, POINT_AT = 0x24, STOPS_ROOM = 0x58eb20 };
    enum Wrong : uint32_t { NOTHING, NO_WAY, BEGINS_TWICE, NO_BEGINNING, ENDS_TWICE, NO_ENDS };
    const float very_far = 1000000, near_enough = 1;
    const auto network = [&] {
        void *const its = in<void *>(self, NETWORK);
        of(BROUGHT_UP, its);
        return its;
    };
    const auto way = [&](int32_t i) { return in<void *const *>(network(), WAYS)[i]; };
    const auto stations = [&] { return in<void *>(network(), STATIONS); };
    const auto apart = [](const float *a, const float *b) { return squared<12>((Exact)a[0] - b[0], (Exact)a[1] - b[1], (Exact)a[2] - b[2]); };
    uint32_t wrong = NOTHING;
    network();
    self[IS_KNOWN] = 1;
    const int32_t places = ask<int32_t>(in<void *>(self, NETWORK), PLACES_MANY);
    const int32_t ways = in<int32_t>(network(), WAYS_MANY);
    int32_t *const nearest_to = places ? (int32_t *)room_for_many(places * 4) : nullptr;
    float &furthest = in<float>(self, FURTHEST);
    furthest = 0;
    for (int32_t i = 0; i < places; i++) {
        nearest_to[i] = -1;
        float nearest = very_far;
        for (int32_t k = 0; k < ways; k++)
            for (int32_t n = 0; n < ask<int32_t>(way(k), POINTS_MANY); n++) {
                float point[4], place[4];
                ask(way(k), POINT_AT, point, n, 0u);
                ask(in<void *>(self, NETWORK), PLACE_AT, place, i);
                if (const Exact far_off = apart(place, point); far_off < nearest) nearest = kept(far_off), nearest_to[i] = k;
            }
        if (nearest > furthest) furthest = nearest;
        if (nearest_to[i] == -1) wrong = NO_WAY;
    }
    const int32_t stops_many = ask<int32_t>(stations(), POINTS_MANY);
    const auto stop = [&](int32_t i) -> Stop & { return in<Stop *>(self, STOPS)[i]; };
    Marks wanted = {};
    tell(STOPS_ROOM, self, stops_many);
    for (int32_t i = 0; i < stops_many; i++) {
        stop(i).wanted.cleared();
        stop(i).way = -1;
        stop(i).is_end = 0;
    }
    const auto nearest_stop = [&](int32_t k, bool is_last) {   // (none that is not close to it)
        float nearest = very_far;
        int32_t found = -1;
        for (int32_t i = 0; i < stops_many; i++) {
            float there[4], point[4];
            ask(stations(), POINT_AT, there, i, 0u);
            const int32_t n = is_last ? ask<int32_t>(way(k), POINTS_MANY) - 1 : 0;
            ask(way(k), POINT_AT, point, n, 0u);
            if (const Exact far_off = apart(point, there); far_off < nearest && far_off < near_enough) nearest = kept(far_off), found = i;
        }
        return found;
    };
    const auto goes_by = [&](int32_t k, int32_t i, uint8_t is_end) {   // whether nothing else did
        Stop &its = stop(i);
        if (its.way != -1) return false;
        its.way = k;
        its.wanted.copied(wanted);
        stop(i).is_end = is_end;
        return true;
    };
    for (int32_t k = 0; k < ways; k++) {
        wanted.cleared();
        for (int32_t i = 0; i < places; i++)
            if (nearest_to[i] == k) wanted.set(i);
        if (const int32_t first = nearest_stop(k, false); first < 0) wrong = NO_BEGINNING;
        else if (!goes_by(k, first, 0)) wrong = BEGINS_TWICE;
        if (const int32_t last = nearest_stop(k, true); last >= 0) {
            if (!goes_by(k, last, 1)) wrong = ENDS_TWICE;
            else if (wrong == NO_BEGINNING) wrong = NOTHING;
        } else if (wrong == NO_BEGINNING) wrong = NO_ENDS;
    }
    furthest = kept((Exact)furthest * 1.01f);
    freed(wanted.all);
    if (nearest_to) freed(nearest_to);
    return wrong;
}

// ---- 0x8f3750 ----
// Where a place outside the land is in the rings of squares around it, each twice as wide as the one within: the ring, or one below none when it is on the
// land or beyond them all.
struct Ring { int32_t many[2], across[2]; uint32_t unknown[8]; };
static_assert(sizeof(Ring) == 0x30);
int32_t __thiscall ring_of(uint8_t *const *self, float x, float z, uint32_t *side, int32_t *column, float *along, float *out) {
    g_repeats_zzzzzzzzzzg++;
    enum At : uint32_t { RINGS_MANY = 4, RINGS = 8 };
    enum Side : uint32_t { AT_FRONT, AT_RIGHT, AT_BACK, AT_LEFT };
    enum : int32_t { ON_LAND = -1, BEYOND = -2 };
    uint8_t *const grid = *self;
    float left = in<float>(grid, LEFT), front = in<float>(grid, FRONT);
    float wide_now = kept((Exact)grid[ACROSS] * in<float>(grid, WIDE)), deep_now = kept((Exact)grid[ALONG] * in<float>(grid, DEEP));
    float right = kept((Exact)wide_now + left), back = kept((Exact)deep_now + front);
    if (x <= left || x >= right) {
        const Exact off = x <= left ? (Exact)left - x : (Exact)x - right;
        *side = x <= left ? AT_LEFT : AT_RIGHT;
        if ((Exact)front - z > off) *side = AT_FRONT;
        else if ((Exact)z - back > off) *side = AT_BACK;
    } else if (z <= front) *side = AT_FRONT;
    else if (z >= back) *side = AT_BACK;
    else return ON_LAND;
    float ring_wide = 4, ring_deep = 4;
    const int32_t rings = in<int32_t>((void *)self, RINGS_MANY);
    int32_t which = 0;
    for (;; which++) {
        if (which >= rings) return BEYOND;
        left = kept((Exact)left - ring_wide), front = kept((Exact)front - ring_deep);
        ring_wide = kept((Exact)ring_wide + ring_wide), ring_deep = kept((Exact)ring_deep + ring_deep);
        wide_now = kept((Exact)ring_wide + wide_now), deep_now = kept((Exact)ring_deep + deep_now);
        right = kept((Exact)wide_now + left), back = kept((Exact)deep_now + front);
        if (x > left && x < right && z > front && z < back) break;
    }
    const float half_wide = kept((Exact)ring_wide * 0.5f), half_deep = kept((Exact)ring_deep * 0.5f);
    const Ring &ring = in<const Ring *>((void *)self, RINGS)[which];
    const bool is_level = *side == AT_FRONT || *side == AT_BACK;
    if (*side == AT_FRONT) *out = (float)-(((Exact)z - front) - half_deep), *along = (float)((Exact)x - left);
    else if (*side == AT_BACK) *out = (float)(((Exact)z - back) + half_deep), *along = (float)((Exact)right - x);
    else if (*side == AT_LEFT) *out = (float)-(((Exact)x - left) - half_wide), *along = (float)((Exact)back - z);
    else *out = (float)(((Exact)x - right) + half_wide), *along = (float)((Exact)z - front);
    const int32_t here = ring.many[is_level ? 0 : 1], many = ring.across[is_level ? 0 : 1];
    const float length = is_level ? wide_now : deep_now, half = is_level ? half_wide : half_deep;
    Exact inner = is_level ? (Exact)wide_now - ring_wide : (Exact)deep_now - ring_deep;
    const Exact outward = (Exact)*out / half;
    *out = (float)outward;
    if (many == 1 || many != here) inner = inner * (((Exact)many + many) / here);
    // (its sides come together towards the land)
    const Exact its = ((Exact)*along - (1.0f - outward) * half) / (1.0f - (1.0f - (Exact)length / inner) * outward);
    *along = (float)its;
    const float each = kept(inner / many), a_unit = kept(1.0f / (Exact)each);
    int32_t at_column = whole(kept(below(kept(its * a_unit))));
    at_column = at_column < 0 ? 0 : at_column >= many ? many - 1 : at_column;
    *column = at_column;
    *along = (float)(((Exact)*along - (Exact)at_column * each) * a_unit);
    return which;
}

// ---- 0xccf100 ----
// Directions kept in bytes, between two of each and turned.
void __fastcall bytes_turned(int32_t many, const Matrix *turn, float part, const uint8_t *from, const uint8_t *to, Corner4 *its) {
    g_repeats_zzzzzzzzzzg++;
    const float a_byte = 0.007843138f;
    const float of_to = kept((Exact)part * a_byte), of_from = kept((1.0f - (Exact)part) * a_byte);
    const Matrix &m = *turn;
    for (int32_t i = 0; i < many; i++, from += 3, to += 3) {
        const auto mixed = [&](uint32_t k) { return ((Exact)from[k] * of_from + (Exact)to[k] * of_to) - 1.0f; };
        const Exact x = mixed(0), y = mixed(1), z = mixed(2);
        its[i].x = (float)((y * m[4] + x * m[0]) + z * m[8]);
        its[i].y = (float)((z * m[9] + x * m[1]) + y * m[5]);
        its[i].z = (float)((z * m[10] + x * m[2]) + y * m[6]);
    }
}

// ---- 0xc25b50 ----
// The corners of a skin where the bones that hold each have them, by how much each bone holds it, then the directions that go with one bone.
struct Hold { int32_t bone; float share; };
struct SkinCorner { Place at; uint32_t unknownc; int32_t last; Hold holds[5]; uint32_t unknown3c; Place now; uint32_t unknown4c; };
struct SkinWay { Place way; uint32_t unknownc; int32_t bone; uint32_t unknown14[3]; Place now; uint32_t unknown2c; };
static_assert(sizeof(SkinCorner) == 0x50 && offsetof(SkinCorner, now) == 0x40 && sizeof(SkinWay) == 0x30);
void __fastcall skin_posed(uint8_t *self) {
    g_repeats_zzzzzzzzzzg++;
    enum At : uint32_t { BONES = 0x10, CORNERS = 0x18, CORNERS_MANY = 0x20, SKIN_WAYS = 0x24, WAYS_MANY = 0x2c, POSE = 0x64 };
    enum Rounded : uint8_t { PART_Y = 1, PART_Z = 2, SUM_X = 4, SUM_Y = 8, SUM_Z = 16 };
    // what was rounded in each of four taken together, and in each of those left over
    static const uint8_t ROUNDED[5] = {PART_Y | PART_Z | SUM_Z, PART_Z | SUM_X, PART_Z | SUM_X | SUM_Y | SUM_Z, PART_Y | PART_Z | SUM_Y | SUM_Z, SUM_Y | SUM_Z};
    const auto pose = [&](int32_t bone) -> const Matrix & { return *in<const Matrix *>(in<void *const *>(self, BONES)[bone], POSE); };
    const auto rounded = [](bool is, Exact v) { return is ? (Exact)kept(v) : v; };
    for (int32_t i = 0; i < in<int32_t>(self, CORNERS_MANY); i++) {
        SkinCorner &its = in<SkinCorner *>(self, CORNERS)[i];
        const int32_t many = its.last + 1, in_fours = many < 4 ? 0 : many & ~3;
        Exact x = 0, y = 0, z = 0;
        for (int32_t k = 0; k < many; k++) {
            const uint8_t how = ROUNDED[k < in_fours ? k & 3 : 4];
            const Matrix &m = pose(its.holds[k].bone);
            const float share = its.holds[k].share;
            const Place &p = its.at;
            const Exact to_x = (((Exact)p.z * m[8] + (Exact)p.y * m[4]) + (Exact)p.x * m[0]) + m[12];
            const Exact to_y = (((Exact)p.x * m[1] + (Exact)p.z * m[9]) + (Exact)p.y * m[5]) + m[13];
            const float to_z = kept((((Exact)p.x * m[2] + (Exact)p.z * m[10]) + (Exact)p.y * m[6]) + m[14]);
            x = rounded(how & SUM_X, x + kept(to_x * share));
            y = rounded(how & SUM_Y, y + rounded(how & PART_Y, to_y * share));
            z = rounded(how & SUM_Z, z + rounded(how & PART_Z, (Exact)to_z * share));
        }
        its.now = {(float)x, kept(y), kept(z)};
    }
    for (int32_t i = 0; i < in<int32_t>(self, WAYS_MANY); i++) {
        SkinWay &its = in<SkinWay *>(self, SKIN_WAYS)[i];
        const Matrix &m = pose(its.bone);
        const auto part = [](float a, float b) { return kept((Exact)a * b); };
        const float x = its.way.x, y = its.way.y, z = its.way.z;
        const float to_x = kept((Exact)part(x, m[0]) + part(y, m[4])), to_y = kept((Exact)x * m[1] + part(y, m[5]));
        const Exact to_z = (Exact)x * m[2] + part(y, m[6]);
        its.now = {kept((Exact)to_x + part(z, m[8])), kept((Exact)to_y + part(z, m[9])), kept(to_z + part(z, m[10]))};
    }
}

// ---- 0xc5b220 ----
// Where something is at a time, between the keys before and after it; round again from the last to the first.
struct PlaceKey { float x, y, z, when; };
struct SmallKey { int16_t x, y, z; uint16_t when; };
struct PlaceKeys { int32_t many; const void *all; };   // (below none when they are small ones)
void __thiscall place_at_time(const PlaceKeys *self, Place *to, const uint8_t *animation, float when) {
    g_repeats_zzzzzzzzzzg++;
    enum : uint32_t { LENGTH = 0xf0 };
    const int32_t many = self->many & 0x7fffffff;
    const bool is_small = self->many < 0;
    if (!many) {
        *to = {0, 0, 0};
        return;
    }
    const float length = in<float>((void *)animation, LENGTH);
    if (length == 0) when = 0;
    else {
        const volatile double rounds = (double)((Exact)when / length);
        const Exact its = rounds;
        Exact r = its;
        __asm__("frndint" : "+t"(r));
        const volatile double whole_ones = (double)(its >= r ? r : r - 1.0f);
        when = kept((Exact)when - (Exact)whole_ones * length);
    }
    const auto key = [&](int32_t i) {
        if (!is_small) return ((const PlaceKey *)self->all)[i];
        const SmallKey &its = ((const SmallKey *)self->all)[i];
        const auto large = [](int32_t v) { return kept((Exact)v * (1.0f / 4096)); };
        return PlaceKey{large(its.x), large(its.y), large(its.z), large(its.when)};
    };
    int32_t before = 0;   // how many keys are not after it
    for (uint32_t step = 1u << (31 - __builtin_clz((uint32_t)many)); step; step >>= 1)
        if (const int32_t i = before + (int32_t)step; i <= many && key(i - 1).when <= when) before = i;
    const bool is_first = !before, is_last = before >= many;
    const PlaceKey a = key(is_first ? many : before - 1), b = key(is_first || is_last ? 0 : before);   // (before the first: one past the last, as it is in the game)
    const Exact from = is_first ? (Exact)a.when - length : a.when, until = !is_first && is_last ? (Exact)length + b.when : b.when;
    const float part = kept(((Exact)when - from) / (until - from));
    const Exact by_x = (Exact)b.x - a.x, by_y = ((Exact)b.y - a.y) * part;
    const float by_z = kept((Exact)b.z - a.z);
    *to = {kept((Exact)kept(by_x * part) + a.x), (float)(by_y + a.y), kept((Exact)kept((Exact)by_z * part) + a.z)};
}

// ---- 0x414770 ----
// Which way each corner of a cloth faces: between the triangles around it, two to a square.
struct ClothCorner { uint32_t unknown[0xc]; Place way; uint32_t unknown3c[5]; };
struct ClothSide { uint32_t unknown[4]; Place way; uint32_t unknown1c; };
static_assert(sizeof(ClothCorner) == 0x50 && sizeof(ClothSide) == 0x20);
void __fastcall cloth_faced(uint8_t *self) {
    g_repeats_zzzzzzzzzzg++;
    enum At : uint32_t { CORNERS = 0x14, COLUMNS = 0x18, ROWS = 0x1c, SIDES = 0x94 };
    const float half = 0.5f, third = 0.33333334f, sixth = 0.16666667f;
    const auto columns = [&] { return in<int32_t>(self, COLUMNS); };
    const auto rows = [&] { return in<int32_t>(self, ROWS); };
    int32_t i = 0;
    for (int32_t row = 0; row < rows(); row++)
        for (int32_t column = 0; column < columns(); column++, i++) {
            const int32_t squares = columns() - 1;
            const ClothSide *const sides = in<const ClothSide *>(self, SIDES);
            const ClothSide *const above_it = sides + 2 * (squares * (row - 1) + column) - 1, *const below_it = sides + 2 * (squares * row + column) - 2;
            Place &to = in<ClothCorner *>(self, CORNERS)[i].way;
            const auto two = [&](const ClothSide &a, const ClothSide &b) {
                to = {kept((Exact)a.way.x + b.way.x), kept((Exact)a.way.y + b.way.y), kept((Exact)a.way.z + b.way.z)};
                return half;
            };
            const auto three = [&](const ClothSide &a, const ClothSide &b, const ClothSide &c) {
                to = {kept(((Exact)a.way.x + b.way.x) + c.way.x), kept((Exact)kept((Exact)a.way.y + b.way.y) + c.way.y), kept((Exact)kept((Exact)a.way.z + b.way.z) + c.way.z)};
                return third;
            };
            const bool has_left = column > 0, has_right = column < squares, has_above = row > 0, has_below = row < rows() - 1;
            float share;
            if (has_left && has_above && has_right && has_below) {
                const Place &a = above_it[1].way, &b = above_it[0].way, &c = above_it[2].way, &d = below_it[0].way, &e = below_it[1].way, &f = below_it[2].way;
                const float x3 = kept(((Exact)a.x + b.x) + c.x), x4 = kept((Exact)x3 + d.x), x5 = kept((Exact)x4 + e.x);
                const float y4 = kept((((Exact)a.y + b.y) + c.y) + d.y), y5 = kept((Exact)y4 + e.y), z2 = kept((Exact)a.z + b.z);
                to = {kept((Exact)x5 + f.x), kept((Exact)y5 + f.y), kept(((((Exact)z2 + c.z) + d.z) + e.z) + f.z)};
                share = sixth;
            } else if (has_left && has_above && has_right) share = three(above_it[1], above_it[0], above_it[2]);
            else if (has_left && has_above && has_below) share = three(below_it[0], above_it[0], below_it[1]);
            else if (has_left && has_above) {
                to = above_it[0].way;
                continue;
            } else if (has_left) share = has_right ? three(below_it[1], below_it[0], below_it[2]) : two(below_it[1], below_it[0]);
            else if (has_above) share = has_below ? three(above_it[2], above_it[1], below_it[2]) : two(above_it[2], above_it[1]);
            else {
                to = below_it[2].way;
                continue;
            }
            to = {kept((Exact)to.x * share), kept((Exact)to.y * share), kept((Exact)to.z * share)};
            const Exact length = root(squared<12>(to.x, to.y, to.z));
            if (length == 0) {
                to.z = 1;
                continue;
            }
            const Exact scale = 1.0f / length;
            to = {kept(scale * to.x), kept(scale * to.y), kept(scale * to.z)};
        }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x617a00[] = {0x6a, 0xff, 0x68, 0x9b, 0xb3, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZG::SharesShown", 0x617a00, first_0x617a00, (&shares_shown), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0x7d5f80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZZZZG::GuestFalls", 0x7d5f80, first_0x7d5f80, (&guest_falls), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0xa92520[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x8b, 0xf1, 0x0f};
REWRITE("RepeatsZZZZZZZZZZG::ToolMoved", 0xa92520, first_0xa92520, (&tool_moved), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0x7143c0[] = {0x83, 0xec, 0x38, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x44, 0x8b, 0xe9, 0x8b, 0xce, 0xe8};
REWRITE("RepeatsZZZZZZZZZZG::JointFound", 0x7143c0, first_0x7143c0, (&joint_found), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0x8854b0[] = {0x83, 0xec, 0x48, 0xd9, 0x05, 0xe0, 0x64, 0xf2, 0x00, 0x53, 0x55, 0x33, 0xdb, 0x8b};
REWRITE("RepeatsZZZZZZZZZZG::MusicBarred", 0x8854b0, first_0x8854b0, (&music_barred), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0xb83510[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x68, 0x88, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZG::ModelKeptUp", 0xb83510, first_0xb83510, (&model_kept_up), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0x82f120[] = {0x83, 0xec, 0x2c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x48, 0x8b, 0x47, 0x04};
REWRITE("RepeatsZZZZZZZZZZG::MadeLevel", 0x82f120, first_0x82f120, (&made_level), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0x7e5fa0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xc6, 0x95, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZG::WayWandered", 0x7e5fa0, first_0x7e5fa0, (&way_wandered), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0x58ee80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf0, 0x14, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZG::WaysMatched", 0x58ee80, first_0x58ee80, (&ways_matched), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0x8f3750[] = {0x83, 0xec, 0x28, 0x8b, 0x01, 0x8b, 0x50, 0x0c, 0x89, 0x54, 0x24, 0x08, 0x8b, 0x50};
REWRITE("RepeatsZZZZZZZZZZG::RingOf", 0x8f3750, first_0x8f3750, (&ring_of), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0xccf100[] = {0x83, 0xec, 0x08, 0xd9, 0x44, 0x24, 0x0c, 0x53, 0xd8, 0x0d, 0x4c, 0x34, 0xfc, 0x00};
REWRITE("RepeatsZZZZZZZZZZG::BytesTurned", 0xccf100, first_0xccf100, (&bytes_turned), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0xc25b50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZZG::SkinPosed", 0xc25b50, first_0xc25b50, (&skin_posed), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0xc5b220[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0xf7, 0x01, 0xff, 0xff, 0xff};
REWRITE("RepeatsZZZZZZZZZZG::PlaceAtTime", 0xc5b220, first_0xc5b220, (&place_at_time), &g_repeats_zzzzzzzzzzg);
static const uint8_t first_0x414770[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZZZZZG::ClothFaced", 0x414770, first_0x414770, (&cloth_faced), &g_repeats_zzzzzzzzzzg);
