// More of the larger ones: a curve's length measured, glows and ribbons and shadows drawn, a calendar laid out, sounds of a car, what the pointer is over,
// the land put level with a path, things played, things drawn in the distance.
#include "card_buffers.h"
#include "whereabouts.h"

namespace {
volatile long g_repeats_zzzzzzzzzze;

// ---- what some of the below share ----
Exact above(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v > r ? r + 1.0f : r;
}
Exact left_over(Exact v, float by) {   // of whole times
    uint32_t a, c, d;
    __asm__ volatile("flds %4\n\tmovl $0xddd39a, %%eax\n\tcalll *%%eax" : "+t"(v), "=a"(a), "=c"(c), "=d"(d) : "m"(by) : "memory", "cc", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return v;
}
void *shape_of(void *vertices, void *numbers, uint32_t count, uint32_t corners) {
    return ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, vertices, numbers, count, 0, corners, 0, 0, 0, 0);
}
struct Known : Place { uint32_t no_number = NO_NUMBER; };
uint8_t *the_view() { return called<uint8_t *>(0x8ea330); }

// ---- 0xbcc1f0 ----
// How long each piece of a curve is, and where along each piece its fifteenths are: looked up when something goes along it at one speed.
struct CurvePoint { float there[3], before[3], after[3]; };
struct Curve {
    int32_t many;
    const CurvePoint *points;
    uint8_t is_closed, unknown9[3];
    float length;
    uint32_t unknown;
    float *lengths;
    uint8_t *steps;
    float highest;
    int32_t pieces() const { return is_closed ? many : many - 1; }
};
static_assert(sizeof(Curve) == 0x20);
bool is_anywhere(const float (&v)[3]) { return v[0] != 0 || v[1] != 0 || v[2] != 0; }
void __fastcall curve_measured(Curve *curve) {
    g_repeats_zzzzzzzzzze++;
    enum : int32_t { SAMPLES = 0x100, FIFTEENTHS = 14 };
    curve->is_closed = is_anywhere(curve->points[0].before) && is_anywhere(curve->points[curve->many - 1].after);
    curve->lengths = (float *)room_for_many((uint32_t)curve->pieces() * sizeof(float));
    curve->steps = (uint8_t *)room_for_many((uint32_t)(curve->pieces() * FIFTEENTHS));
    uint32_t step = 0;
    curve->length = 0;
    float highest = -1;
    for (int32_t i = 0; i < curve->pieces(); i++) {
        Known from, leaves, arrives, to;
        tell(0xbcbe20, curve, i, &from, &leaves, &arrives, &to);
        float length = 0, samples[SAMPLES];
        Place last;
        for (int32_t k = 0; k < SAMPLES; k++) {
            float its[4];
            ((void(__fastcall *)(float *, const Place *, const Place *, const Place *, const Place *, float))0xbcbf90)(its, &from, &leaves, &arrives, &to, kept((Exact)k * 0.0039215689f));
            highest = its[1] >= highest ? its[1] : highest;
            if (k > 0) length = kept(root(squared<210>((Exact)its[0] - last.x, (Exact)its[1] - last.y, (Exact)its[2] - last.z)) + length);
            samples[k] = length;
            memcpy(&last, its, sizeof(last));
        }
        curve->lengths[i] = length;
        curve->length = kept((Exact)length + curve->length);
        int32_t at = 0;
        for (int32_t k = 1; k <= FIFTEENTHS; k++) {
            const float wanted = kept((Exact)k * length * 0.066666669f);
            while (samples[at] < wanted) at++;
            curve->steps[step++] = (uint8_t)at;
        }
    }
    curve->highest = highest;
}

// ---- 0x864760 ----
// The flat piece that what something looks like from afar is drawn on: its corner and its two sides.
void __fastcall flat_piece(uint8_t *self, void *pose, Known *to) {
    g_repeats_zzzzzzzzzze++;
    enum : uint32_t { MODEL = 0x18, IS_FLAT = 4, WIDTH = 0x20, HEIGHT = 0x24, EYE = 0xe0, SIDEWAYS = 0xf0, UPWARDS = 0x100 };
    uint8_t *const model = *in<uint8_t **>(self, MODEL);
    if (in<uint32_t>(model, 0) == IS_FLAT) {
        const float width = in<float>(model, WIDTH), height = in<float>(model, HEIGHT);
        const auto side = [](uint32_t which, float by) {
            const Place &its = in<Place>(the_view(), which);
            return Place{kept((Exact)its.x * by), kept((Exact)its.y * by), kept((Exact)its.z * by)};
        };
        (Place &)to[1] = side(SIDEWAYS, width);
        (Place &)to[2] = side(UPWARDS, height);
        (Place &)to[0] = {kept((Exact)to[1].x * -0.5f), kept((Exact)to[1].y * -0.5f), kept((Exact)to[1].z * -0.5f)};
        const Place &eye = in<Place>(the_view(), EYE);
        (Place &)to[0] = {kept((Exact)to->x - eye.x), kept((Exact)to->y - eye.y), kept((Exact)to->z - eye.z)};
        return;
    }
    Known low, high;
    ((void(__fastcall *)(void *, Place *, Place *))0x864150)(self, &low, &high);
    Matrix m;
    ((void(__fastcall *)(Matrix *, void *))0x85cb30)(&m, pose);
    const auto moved = [&](const Place &p, uint32_t axis) { return (((Exact)p.z * m[8 + axis] + (Exact)p.y * m[4 + axis]) + (Exact)p.x * m[axis]) + m[12 + axis]; };
    const auto put_there = [&](Place &p) {
        const Exact x = moved(p, 0);
        p = {(float)x, kept(moved(p, 1)), kept(moved(p, 2))};
        return x;
    };
    const Exact low_x = put_there(low), high_x = put_there(high);
    if (low_x > high_x) low.x = (float)high_x, high.x = (float)low_x;
    if (low.z > high.z) {
        const float z = low.z;
        low.z = high.z, high.z = z;
    }
    tell(0x8e6980, the_view(), (const Place *)&low, (const Place *)&high, to, 0u);
}

// ---- 0x7286f0 ----
// The box around the four corners of a thing on the land, and its picture above its middle.
void __fastcall box_around(uint8_t *self) {
    g_repeats_zzzzzzzzzze++;
    enum : uint32_t { SHAPE = 0x38, BOX = 8, CORNERS_OF = 0x24, PICTURE = 0x90, PICTURES = 0x1106cf8, BOX_SET = 0x48ca20, PICTURE_PUT = 0x44b2a0, PICTURE_DIM = 0x4499e0, PICTURE_SHOWN = 0x449a00 };
    if (!in(self, SHAPE)) return;
    Known corners[4];
    uint8_t *const grid = grid_known();
    ask(in<void *>(self, SHAPE), CORNERS_OF, corners, grid);
    float low[4], high[4];
    memcpy(low, &corners[0], sizeof(Place));
    memcpy(high, &corners[0], sizeof(Place));
    for (uint32_t i = 1; i < 4; i++)
        for (uint32_t axis = 0; axis < 3; axis++) {
            const float its = (&corners[i].x)[axis];
            if (its < low[axis]) low[axis] = its;
            if (its > high[axis]) high[axis] = its;
        }
    tell(BOX_SET, self + BOX, low, high);
    void *const pictures = at<void *>(PICTURES);
    if (!pictures) return;
    const float top = low[1] > high[1] ? low[1] : high[1];
    Place middle;
    middle.x = kept(((Exact)high[0] + low[0]) * 0.5f);
    middle.y = kept((Exact)top + 0.3f);
    middle.z = kept(((Exact)high[2] + low[2]) * 0.5f);
    const auto picture = [&] { return in(in<void *>(self, SHAPE), PICTURE); };
    tell(PICTURE_PUT, pictures, picture(), top, &middle);
    tell(PICTURE_DIM, pictures, picture(), 0u);
    tell(PICTURE_SHOWN, pictures, picture(), 1u);
}

// ---- 0x51b7d0 ----
// Where the middle of all the places is that a car's sounds come from.
struct SoundPlaces { uint8_t (*all)[0x20]; int32_t many; };
Place *__thiscall sounds_middle(uint8_t *self, Place *to) {
    g_repeats_zzzzzzzzzze++;
    enum : uint32_t { FIRST = 0x90c, HAS_FIRST = 0x924, SECOND = 0x928, HAS_SECOND = 0x940, KINDS = 3, SOUND_AT = 0x51b590 };
    Place sum = {0, 0, 0};
    const auto lists_of = [&](uint32_t from) { return &in<SoundPlaces>(self, from); };
    const auto summed_up = [&](uint32_t from) {
        for (uint32_t kind = 0; kind < KINDS; kind++) {
            const SoundPlaces &list = lists_of(from)[kind];
            for (int32_t i = 0; i < list.many; i++) {
                Known its;
                float moves[4];
                tell(SOUND_AT, self, &list.all[i], &its, moves, 0u);
                sum = {kept((Exact)sum.x + its.x), kept((Exact)its.y + sum.y), kept((Exact)its.z + sum.z)};
            }
        }
    };
    if (self[HAS_FIRST]) summed_up(FIRST);
    if (self[HAS_SECOND]) summed_up(SECOND);
    int32_t many = 0;
    for (uint32_t kind = 0; kind < KINDS; kind++) many += lists_of(FIRST)[kind].many + lists_of(SECOND)[kind].many;
    const Exact share = 1.0f / (Exact)many;
    const float rounded = kept(share);
    *to = {(float)(share * sum.x), (float)((Exact)sum.y * rounded), (float)((Exact)sum.z * rounded)};
    return to;
}

// ---- 0x67f7f0 ----
// A calendar laid out: its two headings, the month's name, and a button for each day in rows of seven.
void __fastcall calendar_placed(uint8_t *self) {
    g_repeats_zzzzzzzzzze++;
    enum At : uint32_t { YEAR = 0xe0, CLOSES = 0xe4, MONTH_NAME = 0xe8, DAYS = 0xec, LAST_DAY = 0x164, MONTH = 0x16c, ITS_TEXT = 0x114 };
    enum : uint32_t { DAYS_IN = 0x10ec748, MONTH_NAMES = 0x10eee50, NAME_CHARS = 8 };
    enum : int32_t { MOST_DAYS = 31, WEEK = 7, FIRST_ROW = 62, ROW_HIGH = 12, DAY_WIDE = 21, FIRST_COLUMN = 2 };
    void *const year = child(self, YEAR);
    const Exact year_top = high(self) - high(year);
    put(year, 0, year_top, wide(year), high(year) + year_top);
    void *const closes = child(self, CLOSES);
    const Exact top = high(self) - high(closes), left = wide(self) - wide(closes);
    put(closes, left, top, wide(closes) + left, kept(high(closes)) + top);
    void *const beside = child(self, YEAR);
    const float name_top = in<float>(beside, Y0);
    const Exact name_left = (Exact)in<float>(beside, X1) + 10.0f;
    put(child(self, MONTH_NAME), name_left, name_top, (((Exact)in<float>(child(self, CLOSES), X0) - in<float>(beside, X1)) - 20.0f) + name_left, (Exact)name_top + 17.0f);
    const auto days_in = [](int32_t month) { return at<int32_t[]>(DAYS_IN)[month]; };
    const int32_t month = in<int32_t>(self, MONTH);
    int32_t before = 0;
    for (int32_t i = 0; i < month; i++) before += days_in(i);
    int32_t column = before % WEEK, row = FIRST_ROW;
    for (int32_t day = 0; day < MOST_DAYS; day++) {
        void *const button = in<void *[]>(self, DAYS)[day];
        const int32_t x = column * DAY_WIDE + FIRST_COLUMN;
        put(button, x, row, wide(button) + x, kept(high(button)) + row);
        if (++column >= WEEK) column = 0, row -= ROW_HIGH;
    }
    {
        const Text name(wide_or_none(in<const uint16_t *>(at<void *[]>(MONTH_NAMES)[in<int32_t>(self, MONTH)], NAME_CHARS)));
        text_shared(in<Block>(child(self, MONTH_NAME), ITS_TEXT), name.block);
    }
    const bool has_last = days_in(in<int32_t>(self, MONTH)) == MOST_DAYS;
    void *const last = child(self, LAST_DAY);
    if (has_last) shown(last);
    else hidden(last);
}

// ---- 0xbaa5e0 ----
// What of the park the pointer is over: a ride or the land, whichever is nearer, with the square there and the quarter of it.
uint8_t __thiscall pointed_over(void *, const float *pointer, uint8_t *column, uint8_t *row, uint8_t *quarter, Place *to) {
    g_repeats_zzzzzzzzzze++;
    enum : uint32_t { LINE_FROM = 0xcd79c0, NEAREST = 0x48c300, ON_LAND = 0x8c5360, SQUARE_AT = 0x8bcc90, RIDES_ONLY = 0xd, LOOKER_THERE = 0x44cc40 };
    enum Quarter : uint8_t { IS_RIGHT = 1, IS_BACK = 2 };
    uint8_t *const camera = camera_now(), *const grid = grid_known();
    const float left = in<float>(grid, LEFT), front = in<float>(grid, FRONT), across = in<float>(grid, WIDE), deep = in<float>(grid, DEEP);
    Known from, ahead;
    void *const page = at<void *>(PAGE);
    const Exact page_wide = wide(page), page_high = high(page);
    const float y = kept((((Exact)pointer[1] + pointer[1]) - page_high) / page_high), x = kept((((Exact)pointer[0] + pointer[0]) - page_wide) / page_wide);
    tell(LINE_FROM, camera, x, y, &from, &ahead);
    float ride_far = -1, land_far = -1;
    const uint32_t none[2] = {0, 0}, kinds[2] = {RIDES_ONLY, 0};
    void *const thing = tell<void *>(NEAREST, called<void *>(LOOKER_THERE), &from, &ahead, &ride_far, kinds, none);
    const bool is_ride = thing && part_in(thing, ATTRACTION);
    uint8_t its_column, its_row, unused;
    Known on_land;
    const bool is_land = tell<uint8_t>(ON_LAND, grid, &from, &ahead, &land_far, &on_land, &its_column, &its_row, &unused, 1u) != 0;
    const auto along = [&](float far_off) {
        const Exact by_x = (Exact)ahead.x * far_off;
        const float by_y = kept((Exact)ahead.y * far_off), by_z = kept((Exact)ahead.z * far_off);
        *to = {kept(by_x + from.x), kept((Exact)from.y + by_y), kept((Exact)from.z + by_z)};
    };
    if (is_ride && (!is_land || land_far > ride_far)) {
        along(ride_far);
        tell(SQUARE_AT, grid, to->x, to->z, column, row);
    } else if (is_land) {
        along(land_far);
        *column = its_column;
        *row = its_row;
    } else return 0;
    const float back = kept(left_over((Exact)to->z - front, deep) / deep);
    const bool is_right = left_over((Exact)to->x - left, across) / across > 0.5f;
    *quarter = (uint8_t)((is_right ? IS_RIGHT : 0) | (back > 0.5f ? IS_BACK : 0));
    return 1;
}

// ---- 0x666570 ----
// A paragraph put below the others of a page, as high as its words need at the width there is.
struct Paragraphs {
    uint8_t **all;
    int32_t many, room, grows;
    uint8_t *&operator[](int32_t i) {   // (the list is made longer for it)
        const int32_t needs = i + 1;
        if (needs > many) {
            if (needs > room) tell(0x665780, this, (grows ? grows : needs) + needs);
            many = needs;
        }
        return all[i];
    }
};
int32_t __thiscall paragraph_added(uint8_t *self, const Block *text) {
    g_repeats_zzzzzzzzzze++;
    enum At : uint32_t { SCROLLS = 0x16c, LIST = 0x174 };
    enum : uint32_t { FREE_ONE = 0x6663d0, LABEL_MADE = 0x6ab2a0, LABEL_SIZE = 0x118, LABEL_HOW = 0x208, LABEL_SCALE = 0x10c, LABEL_TEXT = 0x114, HEIGHT_AT = 0x24, PUT_BELOW = 0x6b1640, LAST_ABOVE = 6 };
    const int32_t which = of<int32_t>(FREE_ONE, self);
    void *const made = made_new(LABEL_SIZE, LABEL_MADE, 0u, 0u, (uint32_t)LABEL_HOW);
    Paragraphs &list = in<Paragraphs>(self, LIST);
    list[which] = (uint8_t *)made;
    in(list[which], LABEL_SCALE) = ONE;
    text_shared(in<Block>(list[which], LABEL_TEXT), *text);
    const float there_is = kept(((((Exact)in<float>(self, X1) - in<float>(self, SCROLLS)) - 5.0f) - 36.0f) - in<float>(self, X0));
    const float lines = kept(ask<Exact>(list[which], HEIGHT_AT, there_is) * 0.0625f), whole_lines = kept(above(lines));
    uint8_t *label = list[which];
    const float x = in<float>(label, X0), y = in<float>(label, Y0);
    put(label, x, y, (Exact)x + there_is, (Exact)whole_lines * 16.0f + y);
    const float last_bottom = which > 0 ? in<float>(list[which - 1], Y0) : 0;
    label = list[which];
    const Exact top = (Exact)last_bottom - high(label);
    const float left = in<float>(self, SCROLLS);
    const Rect there = {left, kept(top), kept(wide(label) + left), kept(high(label) + top)};
    tell(PUT_BELOW, label, (uint32_t)LAST_ABOVE, self, &there);
    return which;
}

// ---- 0x90c7d0 ----
// Glows flat above the ground, each larger and fainter the older it is, and fainter from afar when that is asked for.
struct Glow { Place at; uint32_t unknown; float lasts, strength, age; uint32_t unknown_too; };
static_assert(sizeof(Glow) == 0x20);
struct GlowCorner { float x; uint32_t y; float z; uint32_t colour; float u, v; };
void __thiscall glows_drawn(uint8_t *self, void *looked_from, float strength, uint8_t is_fainter_afar) {
    g_repeats_zzzzzzzzzze++;
    enum : uint32_t { ALL = 0x40, MANY = 0x48, EYE = 0x160, GLOW_FORMAT = 0x1201, WHOLE_BUFFER = 0x40000000, SHOWS_IT = 0x44 };
    const int32_t many = in<int32_t>(self, MANY);
    if (many <= 0) return;
    const Place eye = in<Place>(looked_from, EYE);
    const uint32_t corners = (uint32_t)many * 4, numbers_many = (uint32_t)many * 6;
    void *const vertices = card_vertices(corners, GLOW_FORMAT);
    GlowCorner *const first = card_opened<GlowCorner>(vertices, corners);
    if (first) {
        GlowCorner *to = first;
        for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
            Glow &glow = in<Glow *>(self, ALL)[i];
            const Exact part = (Exact)glow.age / glow.lasts;
            const float rounded = kept(part), size = kept(part * glow.lasts);
            Exact its = (1.0f - raised(rounded, 2.0)) * glow.strength;
            if (is_fainter_afar) its = its / root(squared<210>((Exact)glow.at.x - eye.x, (Exact)glow.at.y - eye.y, (Exact)glow.at.z - eye.z));
            its = its * strength;
            if (its > 1.0f) its = 1;
            const uint32_t light = (uint32_t)whole(its * 255.0f);
            const uint32_t colour = is_fainter_afar ? (((light | ~0xffu) << 8 | light) << 8) | light : light << 24 | 0xffffff;
            uint32_t height;
            memcpy(&height, &glow.at.y, sizeof(height));
            for (uint32_t k = 0; k < 4; k++, to++) {
                const bool is_right = k & 1, is_back = k & 2;
                *to = {(float)(is_right ? (Exact)size + glow.at.x : (Exact)glow.at.x - size), height, (float)(is_back ? (Exact)size + glow.at.z : (Exact)glow.at.z - size), colour, is_right ? 1.0f : 0.0f, is_back ? 1.0f : 0.0f};
            }
        }
        card_closed(vertices);
    }
    void *const numbers = card_numbers(numbers_many);
    uint16_t *const order = card_opened<uint16_t>(numbers, numbers_many);
    if (order) {
        static const uint8_t BOTH[] = {0, 1, 2, 2, 1, 3};
        uint16_t *to = order;
        for (int32_t i = 0; i < in<int32_t>(self, MANY); i++)
            for (uint8_t corner : BOTH) *to++ = (uint16_t)(i * 4 + corner);
        card_closed(numbers);
    }
    if (first && order) {
        void *const drawn = shape_of(vertices, numbers, WHOLE_BUFFER, 0);
        ask(at<void *>(SCREEN), SHOWS_IT, drawn);
        if (!--in<uint16_t>(drawn, 4)) ask(drawn, 4);
    }
    card_dropped(vertices);
    card_dropped(numbers);
}

// ---- 0x51e150 ----
// Sounds that go with a car: each of a list moved to where it is, and how high and loud it is when it is of the kinds that change.
struct CarSound { uint32_t unknown; int32_t its, other; uint32_t unknown_too; Place was; uint32_t unknown_last; };
static_assert(sizeof(CarSound) == 0x20);
struct CarSounds { CarSound *all; int32_t many; };
float within(float its, float least, float most) {
    const float low = least >= its ? least : its;
    return most > low ? low : most;
}
void __thiscall car_sounds_moved(uint8_t *self, CarSounds *list, float elapsed, int32_t how) {
    g_repeats_zzzzzzzzzze++;
    enum At : uint32_t { SPEED = 0x1a0, HAS_SPEED = 0x250, CHAIN = 0x264, HAS_CHAIN = 0x280 };
    enum How : int32_t { AS_IT_IS = 0, BY_SPEED = 1, BY_SPEED_AND_CHAIN = 2, BY_WAY_GONE = 3 };
    enum : uint32_t { SOUNDS = 0x133a380, SOUND_AT = 0x51b590, PUT = 0x94ddd0, MOVES = 0x94df40, HIGH = 0x94dfa0, LOUD = 0x94dfc0, GOES = 0x94dfe0 };
    if (elapsed <= 0) return;
    void *const sounds = at<void *>(SOUNDS);
    const float speed = self[HAS_SPEED] ? in<float>(self, SPEED) : 0;
    for (int32_t i = 0; i < list->many; i++) {
        const auto sound = [&]() -> CarSound & { return list->all[i]; };
        if (sound().its < 0) continue;
        Known there, moves;
        tell(SOUND_AT, self, &sound(), &there, &moves, how);
        tell(PUT, sounds, sound().its, &there);
        tell(MOVES, sounds, sound().its, &moves);
        const float its_high = within(kept((Exact)speed * 0.08f), 0.25f, 2.0f), loud = within(kept((Exact)speed * 0.1f), 0.5f, 2.0f);
        if (how == BY_SPEED || how == BY_SPEED_AND_CHAIN) {
            const uint8_t goes = !(how == BY_SPEED_AND_CHAIN && self[HAS_CHAIN] && in<float>(self, CHAIN) < 0);
            tell(HIGH, sounds, sound().its, its_high);
            tell(LOUD, sounds, sound().its, loud);
            if (how == BY_SPEED_AND_CHAIN) tell(GOES, sounds, sound().its, goes);
        } else if (how == BY_WAY_GONE) {   // (a fifth of it, but for its height)
            Place &was = sound().was;
            const Exact x = (Exact)was.x - there.x, y = (Exact)was.y - there.y;
            const float z = kept((Exact)was.z - there.z), often = kept(1.0f / (Exact)elapsed);
            const float by_x = kept(x * often);
            moves.x = kept((Exact)kept((Exact)by_x + moves.x) * 0.2f);
            moves.y = kept(y * often + moves.y);
            moves.z = kept(((Exact)z * often + moves.z) * 0.2f);
            memcpy(&was, &there, sizeof(was));
        }
        if (sound().other < 0) continue;
        tell(PUT, sounds, sound().other, &there);
        tell(MOVES, sounds, sound().other, &moves);
        if (how != BY_SPEED && how != BY_SPEED_AND_CHAIN) continue;
        tell(HIGH, sounds, sound().other, its_high);
        tell(LOUD, sounds, sound().other, loud);
    }
}

// ---- 0x493b60 ----
// The widest room that the things on a line leave free between its two ends.
struct Taken { float from, to; };
void __thiscall widest_room(uint8_t *self, int32_t many) {
    g_repeats_zzzzzzzzzze++;
    enum At : uint32_t { LEAST_TO = 0x28, STARTS = 0x2c, ENDS = 0x30, ROOM_FROM = 0x34, ROOM_TO = 0x38, ROOM = 0x3c, THINGS = 0x40, HAS_BOX = 0x12f464c, BOX_OF = 0x48caf0 };
    float &room_from = in<float>(self, ROOM_FROM), &room_to = in<float>(self, ROOM_TO), &room = in<float>(self, ROOM);
    const float &starts = in<float>(self, STARTS), &ends = in<float>(self, ENDS);
    if (!many) {
        room_from = starts;
        room_to = ends;
        room = kept((Exact)room_to - room_from);
        return;
    }
    Taken *const taken = (Taken *)room_for_many((uint32_t)many * sizeof(Taken));
    int32_t count = 0;
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const thing = in<uint8_t *[]>(self, THINGS)[i], *const part = thing ? part_in(thing, HAS_BOX) : nullptr;
        if (!part) continue;
        Known low, high;
        tell(BOX_OF, part, &low, &high);
        if (in<float>(self, LEAST_TO) <= high.y) taken[count++] = {low.y, high.y};
    }
    for (int32_t i = 1; i < count; i++) {   // in order of where they start
        const Taken its = taken[i];
        int32_t to = i;
        for (; to > 0 && taken[to - 1].from > its.from; to--) taken[to] = taken[to - 1];
        taken[to] = its;
    }
    Exact widest = (Exact)taken[0].from - starts;
    int32_t before = 0;   // (the one that the room ends at)
    const auto has_room = [&](Exact its, int32_t which) {
        const float rounded = kept(its);
        if (its > widest) widest = rounded, before = which;
    };
    for (int32_t i = 1; i < count; i++) has_room((Exact)taken[i].from - taken[i - 1].to, i);
    has_room((Exact)ends - taken[count - 1].to, count);
    room = (float)widest;
    room_from = before ? taken[before - 1].to : starts;
    room_to = before == count ? ends : taken[before].from;
    freed(taken);
}

// ---- 0x8ee400 ----
// Things drawn flat in the distance: each turned to who looks, then those that are seen drawn together.
struct FarThing {
    uint32_t unknown[2];
    float size;
    uint32_t unknownc[5];
    Place low;
    uint32_t unknown2c;
    Place high;
    uint32_t unknown3c[0x11];
    Place box_low;
    uint32_t unknown8c;
    Place box_high;
    uint32_t unknown9c[0x1d];
    Place ahead;
    uint32_t unknown11c;
    int32_t follows;
    uint32_t unknown124[3];
};
static_assert(sizeof(FarThing) == 0x130 && offsetof(FarThing, box_low) == 0x80 && offsetof(FarThing, ahead) == 0x110);
void __fastcall far_things_drawn(uint8_t *self) {
    g_repeats_zzzzzzzzzze++;
    enum At : uint32_t { ITS_VIEW = 0, MANY = 0x14, LIST = 0x1c };
    enum : uint32_t { SETTINGS = 0x13d0e34, PICTURE = 0xac, SETTING = 0xa4, FILLING = 9, IS_LIMITED = 0x1106dc1, CAMERA = 0x1400160, CAMERA_OLD = 0x1400304, IS_OLD = 2, CAMERA_MADE = 0xcd69c0, CAN_SEE = 0xc };
    enum : uint32_t { ALL = 0x118, TOGETHER = 0x1338f88, DRAWN = 0x8ec9d0, AHEAD_SET = 0x8e6150, TURNED = 0x8ea3c0, FOLLOWED = 0x78, FOLLOWED_ALL = 0x10, FOLLOWED_SIZE = 0x90, EYE = 0xe0, EYE_KEPT = 0xb0, NONE = ~0u };
    enum : int32_t { MOST = 1000 };
    if (!in(self, MANY)) return;
    void *const screen = at<void *>(SCREEN);
    uint32_t room[4];
    const uint32_t picture = ask(in<void *>(self, ITS_VIEW), 0, room);
    ask(screen, PICTURE, picture, at(SETTINGS));
    if (at<uint8_t>(IS_LIMITED)) ask(screen, SETTING, (uint32_t)FILLING, 8u);
    if (in<int32_t>(self, MANY) > 0) {
        if (at<uint8_t>(CAMERA_OLD) & IS_OLD) of(CAMERA_MADE, &at(CAMERA));
        int32_t seen = 0;
        const auto drawn = [&] {
            tell(DRAWN, self, &at(TOGETHER), seen, 0u, (uint32_t)NONE);
            seen = 0;
        };
        for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
            const int32_t which = in<const int32_t *>(self, LIST)[i];
            FarThing &thing = in<FarThing *>(the_view(), ALL)[which];
            if (!(thing.size > 0)) continue;
            const float x = kept(((Exact)thing.high.x + thing.low.x) * 0.5f), y = thing.low.y, z = kept(((Exact)thing.high.z + thing.low.z) * 0.5f);
            if (thing.follows != -1) {
                const Place &other = *(const Place *)(in<uint8_t *>(in<void *>(called<void *>(0x425920), FOLLOWED), FOLLOWED_ALL) + thing.follows * (int32_t)FOLLOWED_SIZE);
                Place &to = thing.ahead;
                to = {kept((Exact)x - other.x), kept((Exact)y - other.y), kept((Exact)z - other.z)};
                const Exact far_off = root(squared<12>(to.x, to.y, to.z));
                if (far_off == 0) to.z = 1;
                else {
                    const Exact scale = 1.0f / far_off;
                    to = {kept(scale * to.x), kept(scale * to.y), kept(scale * to.z)};
                }
            }
            tell(AHEAD_SET, the_view(), &thing.ahead);
            of(TURNED, &thing);
            const Place &low = thing.box_low, &high = thing.box_high;
            const float sum_z = kept((Exact)high.z + low.z);
            const Place middle = {kept(((Exact)low.x + high.x) * 0.5f), kept(((Exact)high.y + low.y) * 0.5f), kept((Exact)sum_z * 0.5f)};
            const float around = kept(root(squared<210>((Exact)high.x - middle.x, (Exact)high.y - middle.y, (Exact)high.z - middle.z)));
            if (!ask<uint8_t>(&at(CAMERA), CAN_SEE, &middle, around)) continue;
            if (seen >= MOST) drawn();
            at<int32_t[]>(TOGETHER)[seen++] = in<const int32_t *>(self, LIST)[i];
        }
        if (seen > 0) drawn();
        for (uint32_t k = 0; k < 3; k++) {   // where it is looked from, as it was
            const Bits &kept_there = in<Bits>(the_view(), EYE_KEPT + k * 0x10);
            in<Bits>(the_view(), EYE + k * 0x10) = kept_there;
        }
    }
    if (at<uint8_t>(IS_LIMITED)) ask(screen, SETTING, (uint32_t)FILLING, 0xfu);
}

// ---- 0x8f6920 ----
// The light on each corner of a mesh: what there is of every light, by how much of each falls there.
struct Light { uint32_t unknown[3], colour, unknown_too; };
void __fastcall corners_lit(uint8_t *self) {
    g_repeats_zzzzzzzzzze++;
    enum At : uint32_t { SIZE = 0, PARTS_MANY = 4, PARTS = 8, SHARES = 0xc, COLOURS = 0x20, PART_SIZE = 0x30, PART_COLOURS = 0x1c, LIT = 0x8f1060 };
    enum : uint32_t { LIGHTS = 0x1311614, LIGHTS_MANY = 0x1311618 };
    const uint8_t *const size = in<const uint8_t *>(self, SIZE);
    const int32_t corners = (size[5] + size[4]) * 4, lights_many = at<int32_t>(LIGHTS_MANY), fours = lights_many / 4 * 4;
    const float *share = in<const float *>(self, SHARES);
    uint32_t *to = in<uint32_t *>(self, COLOURS);
    for (int32_t corner = 0; corner < corners; corner++) {
        const Light *const lights = at<const Light *>(LIGHTS);
        Exact red = 0, green = 0, blue = 0;
        for (int32_t i = 0; i < lights_many; i++, share++) {
            const uint32_t colour = lights[(uint8_t)i].colour;
            const auto part = [&](uint32_t its) { return (Exact)(int32_t)its * *share * 0.0039215689f; };
            red = part(colour >> 16 & 0xff) + red;
            green = part(colour >> 8 & 0xff) + green;
            blue = part(colour & 0xff) + blue;
            // (taken four at a time, where each sum is rounded differs)
            const int32_t of_four = i < fours ? i % 4 : 4;
            if (of_four == 1 || of_four == 2) red = kept(red);
            if (of_four >= 2) green = kept(green);
            if (of_four != 1) blue = kept(blue);
        }
        const uint32_t r = (uint32_t)whole(red * 255.0f), g = (uint32_t)whole(green * 255.0f), b = (uint32_t)whole(blue * 255.0f);
        *to++ = (((r | ~0xffu) << 8 | g) << 8) | b;
    }
    tell(LIT, in<void *>(self, PARTS), in(self, COLOURS), 1u);
    for (int32_t i = 1; i < in<int32_t>(self, PARTS_MANY); i++) {
        uint8_t *const part = in<uint8_t *>(self, PARTS) + i * (int32_t)PART_SIZE;
        tell(LIT, part, in(part - PART_SIZE, PART_COLOURS), 0u);
    }
}

// ---- 0xb43a90 ----
// A thing that moves by itself as time goes on: a wheel turned, one motion after another played, a motion gone over to, or one played again and again.
void __thiscall moved_on(uint8_t *self, const uint32_t *elapsed) {
    g_repeats_zzzzzzzzzze++;
    enum At : int32_t {
        ITS_WHOLE = -0xe4, WHOLE_HOW = -0x50, HOW = 8, PLAYED = 0xc, IS_STEADY = 0x10, WHEEL_X = 0x14, WHEEL_Y = 0x18, MODEL = 0x40, NEXT = 0x44, GOING_OVER = 0x48, MOTION = 0x4c, TURNED = 0x50, TURNS = 0x54, LIGHT = 0x64,
        HEIGHT = 0x15c, HEIGHT_BEFORE = 0x184, HAS_HEIGHT = 0x188, MOTIONS = 0x18c, MOTIONS_MANY = 0x190, MOTION_AT = 0x194
    };
    enum : uint32_t { FADES = 4, WHEEL_TURNS = 1, GOES_OVER = 2, SHAPE = 0xa4, LENGTHS = 0x10, SHAPE_X = 0x28, SHAPE_Y = 0x2c };
    enum : uint32_t { PLAYED_ON = 0xb84800, WEIGHED = 0xb83ac0, TIME_SET = 0xb83aa0, TIME_OF = 0xb83a20, ALL_STILL = 0xb82870, POSED = 0xb83510, BLEND_MADE = 0xb43250, BLEND_SIZE = 0x120, BLEND_FROM = 0x1c, BLENDED = 0xb61420, WHOLE_MOVED = 0xb42910 };
    const auto its = [&](At where) -> uint32_t & { return *(uint32_t *)(self + where); };
    const auto number = [&](At where) -> float & { return *(float *)(self + where); };
    const auto model = [&] { return *(void **)(self + MODEL); };
    const auto off = (Exact)number(HEIGHT) - number(HEIGHT_BEFORE);
    const float by = kept(off);
    if (__builtin_fabsl(off) > 0.0001f && model() && its(WHOLE_HOW) & FADES && number(HEIGHT) != 0) {
        its(HEIGHT_BEFORE) = its(HEIGHT);
        if (self[HAS_HEIGHT]) number(LIGHT) = kept((1.0f - (Exact)by * 0.001f) * number(LIGHT));
        self[HAS_HEIGHT] = 1;
    }
    if (model()) {
        uint8_t *const shape = in<uint8_t *>(in<void *>(model(), SHAPE), 4);
        if (self[HOW] & WHEEL_TURNS) {
            enum : uint32_t { FIRST_TURNING = 0x19 };
            static const float EACH_TIME[] = {0.11111111f, 0.25f, 0.5f, -0.11111111f, -0.25f, -0.5f};
            Exact turns = number(TURNS);
            const uint32_t motion = its(MOTION), turning = motion - FIRST_TURNING;
            if (turning < sizeof(EACH_TIME) / sizeof(float)) turns = (Exact)EACH_TIME[turning] / in<const float *>(shape, LENGTHS)[motion];
            number(TURNED) = kept((*(const float *)elapsed * turns) * 3.1415927f + number(TURNED));
        }
        const float once = 6.2831855f;
        if (number(TURNED) >= once) number(TURNED) = kept((Exact)number(TURNED) - once);
        else if (number(TURNED) < 0) number(TURNED) = kept((Exact)number(TURNED) + once);
        in(shape, SHAPE_X) = its(WHEEL_X);
        in(shape, SHAPE_Y) = its(WHEEL_Y);
        if ((int32_t)its(MOTIONS_MANY) > 0) {
            const auto motion = [&] { return (*(const uint32_t **)(self + MOTIONS))[(int32_t)its(MOTION_AT)]; };
            if (tell<int32_t>(PLAYED_ON, model(), motion(), *elapsed) > 0) {   // (the next one)
                tell(WEIGHED, model(), motion(), 0.0f);
                if ((int32_t)++its(MOTION_AT) >= (int32_t)its(MOTIONS_MANY)) its(MOTION_AT) = 0;
                tell(WEIGHED, model(), motion(), 1.0f);
                tell(TIME_SET, model(), motion(), 0.0f);
            }
        } else if (self[HOW] & GOES_OVER && its(NEXT)) {
            void *&blend = *(void **)(self + GOING_OVER);
            if (!blend) {
                void *const made = made_new(BLEND_SIZE, BLEND_MADE, 0u, 0u, 0u);
                const uint32_t next = its(NEXT);
                blend = made;
                ask(made, BLEND_FROM, next);
            }
            if (tell(BLENDED, blend, *elapsed, its(NEXT))) {
                deleted(blend);
                blend = nullptr;
            }
        } else {
            void *&blend = *(void **)(self + GOING_OVER);
            if (blend) {
                deleted(blend);
                blend = nullptr;
            }
            of(ALL_STILL, model());
            tell(WEIGHED, model(), its(MOTION), 1.0f);
            float &played = number(PLAYED);
            if (self[IS_STEADY]) {
                tell(PLAYED_ON, model(), its(MOTION), *elapsed);
                played = tell<float>(TIME_OF, model(), its(MOTION));
            } else {
                const float length = in<const float *>(in<void *>(in<void *>(model(), SHAPE), 4), LENGTHS)[its(MOTION)];
                if (played >= length || played < 0) played = kept((Exact)played - (Exact)kept(below(kept((Exact)played / length))) * length);
                tell(TIME_SET, model(), its(MOTION), its(PLAYED));
            }
        }
        of(POSED, model());
    }
    of(WHOLE_MOVED, self + ITS_WHOLE);
}

// ---- 0x9138f0 ----
// A line made thick: two points for each of its own, either side by three quarters of half the line's box.
struct Spot2 { float x, y; };
struct LinePoint { float x, y; uint32_t unknown[3]; };
void __fastcall line_thickened(uint8_t *self) {
    g_repeats_zzzzzzzzzze++;
    enum At : uint32_t { STARTS = 4, STYLE = 0x1c, POINTS = 0x7c, MANY = 0x84, TO = 0x8c, TO_ROOM = 0x90, TO_MANY = 0x94, STYLE_LOW = 0x10, STYLE_HIGH = 0x18, MADE_LONGER = 0x46f560 };
    enum : int32_t { MORE = 8 };
    const int32_t many = in<int32_t>(self, MANY);
    in<int32_t>(self, TO_MANY) = 0;
    if (!many) return;
    const int32_t needs = many * 2 + 2;
    in<int32_t>(self, TO_MANY) = needs;
    if (needs >= in<int32_t>(self, TO_ROOM)) tell(MADE_LONGER, self + TO, needs + MORE);
    const auto style = [&](uint32_t which) -> const Spot2 & { return in<Spot2>(in<void *>(self, STYLE), which); };
    const auto to = [&](int32_t i) -> Spot2 & { return in<Spot2 *>(self, TO)[i]; };
    const auto points = [&] { return in<const LinePoint *>(self, POINTS); };
    const float half = kept(((Exact)style(STYLE_HIGH).x - style(STYLE_LOW).x) * 0.5f);
    const float by_x = kept((Exact)half * 0.75f), by_y = kept((((Exact)style(STYLE_HIGH).y - style(STYLE_LOW).y) * 0.5f) * 0.75f);
    const auto either_side = [&](float x, float y, int32_t i) {
        to(i) = {kept((Exact)x - by_x), kept((Exact)y - by_y)};
        to(i + 1) = {kept((Exact)by_x + x), kept((Exact)by_y + y)};
    };
    either_side(in<Spot2>(self, STARTS).x, in<Spot2>(self, STARTS).y, 0);
    int32_t at = 2;
    for (int32_t i = in<int32_t>(self, MANY) - 2; i >= 0; i--, at += 2) either_side(points()[i].x, points()[i].y, at);
    for (uint32_t corner = 0; corner < 2; corner++) {
        const Spot2 &its = style(corner ? STYLE_HIGH : STYLE_LOW);
        to(at + (int32_t)corner) = {kept((Exact)its.x * 0.75f + points()->x), kept((Exact)its.y * 0.75f + points()->y)};
    }
}

// ---- 0x91b6b0 ----
// A ribbon along a road, as a shape to draw: from one side of it some way to the other, its picture once across or as often as that is wide.
struct RibbonCorner { Place at; float ahead[3]; uint32_t colour; float u, v; };
static_assert(sizeof(RibbonCorner) == 0x24);
struct LinePlace { Place at; uint32_t unknown; };
struct LineAcross { const LinePlace *sides; uint32_t unknown[3]; };   // (the places side by side at one of its points)
void *__thiscall ribbon_made(uint8_t *self, float wide_by, uint8_t is_to_edge, float raised_by) {
    g_repeats_zzzzzzzzzze++;
    enum At : uint32_t { UPWARDS = 0xe0, POINTS_MANY = 0x154, SIDES_MANY = 0x158, POINTS = 0x15c, MANY = 0x164 };
    enum : uint32_t { WHITE = 0xffffffff, CLEAR_WHITE = 0xffffff, CARD = 0x310, TILES = 0x10f0bcc, RIBBON_FORMAT = 0x1205 };
    enum : int32_t { LEAST = 2 };
    if (in<int32_t>(self, POINTS_MANY) < LEAST || in<int32_t>(self, SIDES_MANY) < LEAST) return nullptr;
    const auto many = [&] { return in<int32_t>(self, MANY); };
    const uint32_t corners = (uint32_t)many() * 2, numbers_many = (uint32_t)many() * 6 - 6;
    void *const vertices = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(corners, RIBBON_FORMAT, 1);
    RibbonCorner *const first = card_opened<RibbonCorner>(vertices, corners);
    if (first) {
        const uint32_t colour = in(called<void *>(0x624440), CARD) == 1 ? WHITE : CLEAR_WHITE;
        RibbonCorner *to = first;
        for (int32_t i = 0; i < many(); i++, to += 2) {
            const Exact along = (Exact)i / (many() - 1);
            const LinePlace *const sides = in<const LineAcross *>(self, POINTS)[i].sides;
            const Place &its = sides[0].at, &next = sides[1].at, &up = in<Place>(self, UPWARDS);
            const Exact up_x = (Exact)raised_by * up.x;
            const float up_y = kept((Exact)raised_by * up.y), up_z = kept((Exact)raised_by * up.z), share = kept(along);
            to[0] = {{kept(up_x + its.x), kept((Exact)up_y + its.y), kept((Exact)up_z + its.z)}, {0, 1, 0}, WHITE, share, 0};
            const float way_z = kept((Exact)next.z - its.z), side_x = kept(((Exact)next.x - its.x) * wide_by);
            const float x = kept((Exact)side_x + its.x), y = kept(((Exact)next.y - its.y) * wide_by + its.y), z = kept((Exact)way_z * wide_by + its.z);
            to[1] = {{kept(up_x + x), kept((Exact)y + up_y), kept((Exact)z + up_z)}, {0, 1, 0}, colour, share, 0.99f};
            if (!is_to_edge) {
                const float by_x = kept((Exact)next.x - its.x), by_y = kept((Exact)next.y - its.y), by_z = kept((Exact)next.z - its.z);
                to[1].v = kept(root(squared<210>((Exact)by_x, (Exact)by_y, (Exact)by_z)) * at<float>(TILES));
            }
        }
        card_closed(vertices);
    }
    void *const numbers = ((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(numbers_many, 1);
    uint16_t *const order = card_opened<uint16_t>(numbers, numbers_many);
    if (order) {
        static const uint8_t BOTH[] = {0, 1, 2, 1, 3, 2};
        uint16_t *to = order;
        for (int32_t i = 0; i < many() - 1; i++)
            for (uint8_t corner : BOTH) *to++ = (uint16_t)(i * 2 + corner);
        card_closed(numbers);
    }
    void *const shape = first && order ? shape_of(vertices, numbers, numbers_many, corners) : (void *)(uintptr_t)corners;   // (the game answers so when the card has no room)
    card_dropped(vertices);
    card_dropped(numbers);
    return shape;
}

// ---- 0x720a20 ----
// A square of the land put level with the path beside it, when its corners are near enough to that: done, or only whether it can be.
uint8_t __thiscall land_levelled(uint8_t *self, int32_t column, int32_t row, uint8_t is_only_asked) {
    g_repeats_zzzzzzzzzze++;
    enum : uint32_t { SQUARES = 0x24, SQUARE_SIZE = 0x18, OWN_CORNERS = 0x14, HEIGHTS_AT = 0x8bcf80, PATH_AT = 0x71b370, PATH_CORNERS = 0x24, PATH_IS_AT = 0x48, LEVELS = 0x1106d08 };
    enum : uint32_t { MAY_CHANGE = 0x8fb1f0, CHANGED = 0x8fb270, AREA_WIDENED = 0x8bcff0, AREA_CHANGED = 0xc, WHAT_CHANGED = 0x33 };
    uint8_t *const grid = grid_known();
    float level, other_level;
    tell(HEIGHTS_AT, grid, column, row, &level, &other_level);
    const auto square = [&] { return in<uint8_t *>(grid, SQUARES) + (grid[ACROSS] * (uint8_t)row + (uint8_t)column) * (int32_t)SQUARE_SIZE; };
    float now[4], wanted[4];
    const float *const own = in<const float *>(square(), OWN_CORNERS);
    memcpy(now, own ? own : (const float *)square(), sizeof(now));
    const auto at_level = [](float its) { return whole(kept(above(kept((Exact)at<float>(LEVELS) * its)))); };
    bool is_set[4] = {}, has_path = false;
    static const int8_t SIDES[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (uint32_t side = 0; side < 4; side++) {
        const int32_t x = column + SIDES[side][0], y = row + SIDES[side][1];
        if (x < 0 || y < 0 || x >= grid[ACROSS] || y >= grid[ALONG]) continue;
        Place there;
        there.x = kept(((Exact)x * in<float>(grid, WIDE) + in<float>(grid, LEFT)) + 2.0f);
        there.y = kept((Exact)level + 2.0f);
        there.z = kept(((Exact)y * in<float>(grid, DEEP) + in<float>(grid, FRONT)) + 2.0f);
        void *const path = tell<void *>(PATH_AT, self, &there, 0u);
        if (!path) continue;
        Known corners[4];
        ask(path, PATH_CORNERS, corners, grid);
        if (ask<uint8_t>(path, PATH_IS_AT, side, at_level(corners[side].y))) {
            has_path = true;
            static const uint8_t MEETS[4][2][2] = {{{0, 1}, {2, 3}}, {{1, 0}, {3, 2}}, {{0, 2}, {1, 3}}, {{2, 0}, {3, 1}}};   // (a corner of the square, and the path's there)
            for (const auto &meets : MEETS[side]) wanted[meets[0]] = corners[meets[1]].y, is_set[meets[0]] = true;
        }
        break;
    }
    for (uint32_t i = 0; i < 4; i++)
        if (is_set[i]) {
            level = kept((Exact)at_level(wanted[i]));
            break;
        }
    for (uint32_t i = 0; i < 4; i++)
        if (!is_set[i]) wanted[i] = level;
    float nearest = 2e8f;
    for (uint32_t i = 0; i < 4; i++) {
        const float its = kept(__builtin_fabsl((Exact)now[i] - wanted[i]));
        nearest = its > nearest ? nearest : its;
    }
    enum : int32_t { NEAR_ENOUGH = 3 };
    if (nearest > (float)NEAR_ENOUGH || !has_path) return 0;
    if (!((uint8_t(__fastcall *)(uint8_t, uint8_t, const float *, const float *))MAY_CHANGE)((uint8_t)column, (uint8_t)row, now, wanted)) return 0;
    if (is_only_asked) return 1;
    for (uint32_t i = 0; i < 4; i++) in<float>(square(), i * 4) = wanted[i];
    uint8_t left = (uint8_t)column, right = (uint8_t)column, front = (uint8_t)row, back = (uint8_t)row;
    tell(AREA_WIDENED, grid, &left, &front, &right, &back);
    ask(grid, AREA_CHANGED, left, front, right, back, (uint32_t)WHAT_CHANGED);
    ((void(__fastcall *)(uint8_t, uint8_t, uint8_t, uint8_t))CHANGED)(left, front, right, back);
    return 1;
}

// ---- 0xccbda0 ----
// Triangles made thick and drawn: each and the same one moved along the way it faces, with the sides between them.
struct MeshCorner { float x, y, z; uint32_t others[6]; };
static_assert(sizeof(MeshCorner) == 0x24);
void __thiscall triangles_thickened(uint8_t *self, float by) {
    g_repeats_zzzzzzzzzze++;
    enum At : uint32_t { NUMBERS_MANY = 0x1c, CORNERS = 0x20, NUMBERS = 0x24 };
    enum : uint32_t { LIST = 0x1400318, EACH = 21 };
    const int32_t many = in<int32_t>(self, NUMBERS_MANY) / 3;
    const uint32_t corners_many = (uint32_t)many * 6, numbers_many = (uint32_t)many * EACH;
    void *const vertices = card_vertices(corners_many);
    MeshCorner *const first = card_opened<MeshCorner>(vertices, corners_many);
    if (first) {
        MeshCorner *to = first;
        for (int32_t i = 0; i < many; i++, to += 6) {
            const MeshCorner *const all = in<const MeshCorner *>(self, CORNERS);
            const int32_t *const which = &in<const int32_t *>(self, NUMBERS)[i * 3];
            const MeshCorner &a = all[which[0]], &b = all[which[1]], &c = all[which[2]];
            const float ab_x = kept((Exact)b.x - a.x), ab_y = kept((Exact)b.y - a.y), ab_z = kept((Exact)b.z - a.z);
            const float ac_x = kept((Exact)c.x - a.x), ac_y = kept((Exact)c.y - a.y);
            const Exact ac_z_exact = (Exact)c.z - a.z;
            const float ac_z = kept(ac_z_exact);
            Exact x = ac_z_exact * ab_y - (Exact)ac_y * ab_z, y = (Exact)ab_z * ac_x - (Exact)ac_z * ab_x;
            const Exact z = (Exact)ac_y * ab_x - (Exact)ab_y * ac_x, length = root(squared<210>(x, y, z));
            float faces_z = 1;
            if (length != 0) {
                const Exact scale = 1.0f / length;
                x = x * scale, y = y * scale;
                faces_z = kept(z * scale);
            }
            const float moved_x = kept(x * by);
            const Exact moved_y = y * by, moved_z = (Exact)faces_z * by;
            const MeshCorner *const its[3] = {&a, &b, &c};
            for (uint32_t k = 0; k < 3; k++) {
                memcpy(&to[k], its[k], sizeof(MeshCorner));
                memcpy(&to[k + 3], its[k], sizeof(MeshCorner));
                to[k + 3].x = (float)((Exact)moved_x + its[k]->x);
                to[k + 3].y = (float)(moved_y + its[k]->y);
                to[k + 3].z = (float)(moved_z + its[k]->z);
            }
        }
        card_closed(vertices);
    }
    void *const numbers = card_numbers(numbers_many);
    uint16_t *const order = card_opened<uint16_t>(numbers, numbers_many);
    if (order) {
        static const uint8_t SIDES[EACH] = {3, 4, 5, 0, 1, 3, 3, 1, 4, 1, 2, 4, 4, 2, 5, 2, 0, 5, 5, 0, 3};
        uint16_t *to = order;
        for (int32_t i = 0; i < many; i++)
            for (uint8_t corner : SIDES) *to++ = (uint16_t)(i * 6 + corner);
        card_closed(numbers);
    }
    if (first && order) card_shown(vertices, numbers, numbers_many, LIST);
    card_dropped(vertices);
    card_dropped(numbers);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xbcc1f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x04, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZZE::CurveMeasured", 0xbcc1f0, first_0xbcc1f0, (&curve_measured), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x864760[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x9c, 0x00, 0x00, 0x00, 0x8b, 0x41};
REWRITE("RepeatsZZZZZZZZZZE::FlatPiece", 0x864760, first_0x864760, (&flat_piece), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x7286f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x78, 0x56, 0x8b, 0xf1, 0x8b, 0x46};
REWRITE("RepeatsZZZZZZZZZZE::BoxAround", 0x7286f0, first_0x7286f0, (&box_around), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x51b7d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZZZZZZZZZZE::SoundsMiddle", 0x51b7d0, first_0x51b7d0, (&sounds_middle), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x67f7f0[] = {0x6a, 0xff, 0x68, 0xa3, 0x9a, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZE::CalendarPlaced", 0x67f7f0, first_0x67f7f0, (&calendar_placed), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0xbaa5e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0xa1, 0xa8, 0x29, 0x34, 0x01};
REWRITE("RepeatsZZZZZZZZZZE::PointedOver", 0xbaa5e0, first_0xbaa5e0, (&pointed_over), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x666570[] = {0x6a, 0xff, 0x68, 0x4b, 0x6f, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZE::ParagraphAdded", 0x666570, first_0x666570, (&paragraph_added), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x90c7d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x8b, 0xd9, 0x8b, 0x43};
REWRITE("RepeatsZZZZZZZZZZE::GlowsDrawn", 0x90c7d0, first_0x90c7d0, (&glows_drawn), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x51e150[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0xd9, 0x45, 0x0c, 0x53, 0xd8};
REWRITE("RepeatsZZZZZZZZZZE::CarSoundsMoved", 0x51e150, first_0x51e150, (&car_sounds_moved), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x493b60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x28, 0xf2, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZZE::WidestRoom", 0x493b60, first_0x493b60, (&widest_room), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x8ee400[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZZE::FarThingsDrawn", 0x8ee400, first_0x8ee400, (&far_things_drawn), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x8f6920[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x28, 0x53, 0x8b, 0xd9, 0x8b, 0x03};
REWRITE("RepeatsZZZZZZZZZZE::CornersLit", 0x8f6920, first_0x8f6920, (&corners_lit), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0xb43a90[] = {0x6a, 0xff, 0x68, 0x1b, 0x47, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZE::MovedOn", 0xb43a90, first_0xb43a90, (&moved_on), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x9138f0[] = {0x83, 0xec, 0x20, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x84, 0x00, 0x00, 0x00, 0x85, 0xc0};
REWRITE("RepeatsZZZZZZZZZZE::LineThickened", 0x9138f0, first_0x9138f0, (&line_thickened), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x91b6b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZZE::RibbonMade", 0x91b6b0, first_0x91b6b0, (&ribbon_made), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0x720a20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZZE::LandLevelled", 0x720a20, first_0x720a20, (&land_levelled), &g_repeats_zzzzzzzzzze);
static const uint8_t first_0xccbda0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZZE::TrianglesThickened", 0xccbda0, first_0xccbda0, (&triangles_thickened), &g_repeats_zzzzzzzzzze);
