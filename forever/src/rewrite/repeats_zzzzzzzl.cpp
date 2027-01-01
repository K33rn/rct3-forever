// Controls laid out in windows, colours mixed, a light's numbers kept within bounds, what stands over a place, a show's guests, a train told where it is, what the mouse
// is over, a splash, a score, a picture blurred, people who meet (tested by tools/equiv/tests/repeats_zzzzzzzl.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzl;

enum Window : uint32_t { ITS_PLACE = 0x7c, LAID_OUT = 0x6afaf0, LAID_IN = 0x6afd40, TIED = 0x6b1640 };
enum : uint32_t { ALL_SIDES = 6 };   // (moved with the window it is tied to, by its left and its top)
Rect &place_of(void *window) { return in<Rect>(window, ITS_PLACE); }
void laid_out(void *window, const Rect &at) { tell(LAID_OUT, window, &at); }
void tied(void *window, void *to, const Rect &at) { tell(TIED, window, (uint32_t)ALL_SIDES, to, &at); }
void set_text(Block &to, const Block &what) {
    if (what == to) return;
    let_go(to);
    to = what;
    to->holders++;
}
bool is_within(float v, float least, float most) { return v >= least && v <= most; }

// ---- 0x65be40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall table_laid_out(uint8_t *self) {   // the last row on top; below it two buttons and a bar
    g_repeats_zzzzzzzl++;
    enum : uint32_t { COLUMNS = 0xd8, ROWS = 0xdc, CELLS = 0xe0, LEFT_BUTTON = 0xe8, RIGHT_BUTTON = 0xec, BAR = 0xf0, SIZE = 0x20 };
    const auto cell = [self](int32_t i) { return *in<void **const *>(self, CELLS)[i]; };
    const float step = kept(wide(cell(0)) + 1.0f);
    for (int32_t column = 0; column < in<int32_t>(self, COLUMNS); column++)
        for (int32_t row = 0; row < in<int32_t>(self, ROWS); row++) {
            const float x = kept((Exact)column * step + 10.0f);
            const Exact y = (Exact)row * step + 13.0f;
            void *const its = cell((in<int32_t>(self, ROWS) - row - 1) * in<int32_t>(self, COLUMNS) + column);
            const Rect at = {x, kept(y), kept(wide(its) + x), kept(high(its) + y)};
            laid_out(its, at);
        }
    float size[2];
    ask(self, SIZE, size);
    const float bar = in(self, BAR) ? 18.0f : 0.0f, HIGH = 32;
    const float top = kept((Exact)size[1] - 8.0f - HIGH - bar), bottom = kept((Exact)top + HIGH);
    const Rect left = {8, top, 40, bottom}, right = {48, top, 80, bottom};
    tell(LAID_IN, in<void *>(self, LEFT_BUTTON), &left);
    tell(LAID_IN, in<void *>(self, RIGHT_BUTTON), &right);
    if (void *const its = in<void *>(self, BAR)) {
        const Exact above = (Exact)size[1] - bar;
        const Rect at = {10, kept(above), kept((Exact)size[0] + 10.0f), kept(above + bar)};
        tied(its, self, at);
    }
}

// ---- 0xac72a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall colour_between(uint8_t *self, const void *from, const void *to, float share) {   // of two looks, when both are known
    g_repeats_zzzzzzzl++;
    enum : uint32_t { COLOUR = 0x40, KNOWN = 0xac7490, NOT_CLEAR = 0xffffff00 };
    const uint8_t *const one = of<const uint8_t *>(KNOWN, from), *const other = of<const uint8_t *>(KNOWN, to);
    if (!one || !other) return;
    const float rest = kept(1.0f - (Exact)share);
    const auto mixed = [&](uint32_t which) {
        const float its = kept(((Exact)other[COLOUR + which] * share + (Exact)one[COLOUR + which] * rest) * 0.00392156886f);
        return its > 1 ? 1.0f : its;
    };
    const auto byte = [](float its) { return (uint32_t)whole((Exact)its * 255.0f); };
    const float red = mixed(0), green = mixed(1), blue = mixed(2);
    uint32_t &colour = in(self, COLOUR);
    colour = ((byte(blue) | NOT_CLEAR) << 8 | byte(green)) << 8 | byte(red);
    const uint32_t clear = byte(mixed(3));
    colour = clear << 24 | (colour & 0xffffff);
}

// ---- 0x6a0560 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lines_laid_out(uint8_t *self) {   // a window as wide as the widest of its lines and as high as all of them, as far as it may be
    g_repeats_zzzzzzzl++;
    enum : uint32_t { FONT = 0x13037e0, ALL = 0x154, FIRST = 0x164, SECOND = 0x168, HOW = 0x16c, LINES = 0x170, LOOK = 0x188, MOST_WIDE = 0x19c, SCALE = 0x1a0, BETWEEN = 0x1a4, SIDE = 0x1a8, TOP = 0x1ac, MOST = 0x1b8, SIZE = 0x1c0, TEXTS = 0x1c8, STEP = 0xec };
    enum : uint8_t { STAYS = 1 };
    const auto number = [self](uint32_t which) -> float & { return in<float>(self, which); };
    const uint8_t *const font = at<const uint8_t *>(FONT);
    const float line = kept(((Exact)in<const float>((void *)font, 8) + in<const float>((void *)font, 4)) * number(SCALE));
    float widest = 0;
    void *const writer = called<void *>(0x402f70);
    for (int32_t i = 0; i < in<int32_t>(self, LINES); i++) {
        float size[3];
        tell(0x692710, writer, size, &in<Block *>(self, TEXTS)[i], in(self, LOOK), number(SCALE), in(self, MOST_WIDE), 0u);
        if (size[0] > widest) widest = size[0];
    }
    const Exact top = number(TOP), side = number(SIDE);
    Rect &all = in<Rect>(self, ALL);
    const Rect needs = {0, kept(-((((Exact)line + number(BETWEEN)) * in<int32_t>(self, LINES) + (top + top)) + 2.0f)), kept(side + side + widest), 0};
    tell(0xbe7450, &all, &needs);
    of(0x6a3e90, self);
    float *const size = &number(SIZE), *const most = &number(MOST);
    size[0] = kept((Exact)all.right - all.left);
    size[1] = kept((Exact)all.bottom - all.top);
    for (uint32_t i = 0; i < 2; i++)
        if (size[i] > most[i]) size[i] = most[i];
    if (!(in<uint8_t>(self, HOW) & STAYS)) {   // (its lower left corner where it was)
        const Exact its_wide = wide(self);
        const float x = place_of(self).left, y = kept((Exact)place_of(self).bottom - size[1]);
        const Rect at = {x, y, kept(its_wide + x), kept((Exact)y + size[1])};
        laid_out(self, at);
    }
    const float step = kept((Exact)line + number(BETWEEN));
    in<float>(in<void *>(self, FIRST), STEP) = step;
    in<float>(in<void *>(self, SECOND), STEP) = step;
}

// ---- 0xa634c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall view_begun(uint8_t *self) {
    g_repeats_zzzzzzzl++;
    enum : uint32_t { MOVES = 0x360, HOW = 0x3a4, IS_NEW = 0x3a7, FAR_OFF = 0x3b0, WHICH = 0x3b4, ALL = 0x3b8, LAST = 0x410, IS_DONE = 0x414, SHAPE = 0x394 };
    enum : uint32_t { SIZE = 0xcc, WIDE = 4, HIGH = 8, BEGINS = 4 };
    const auto within = [](float v, float least, float most) {   // (the least for what isn't a number)
        const float its = v > most ? most : v;
        return its >= least ? its : least;
    };
    float *const moves = &in<float>(self, MOVES), &far_off = in<float>(self, FAR_OFF);
    for (uint32_t i = 0; i < 3; i++) moves[i] = within(moves[i], -1000, 1000);
    in<uint8_t>(self, HOW) |= in<uint8_t>(self, IS_NEW) ? 3 : 2;
    far_off = within(far_off, 1, 1000);
    void *const size = ask<void *>(at<void *>(SCREEN), SIZE);
    const float wide = (float)ask<int32_t>(size, WIDE);
    const Exact high = ask<int32_t>(size, HIGH);
    uint8_t *const show = at(SHOWS) ? at<uint8_t *>(SHOWS) : called<uint8_t *>(0xa63450);
    in<float>(show, SHAPE) = kept(wide / high);
    ask(in<void *[1]>(self, ALL)[in(self, WHICH)], BEGINS);
    in(self, LAST) = ~0u;
    in<uint8_t>(self, IS_DONE) = 0;
}

// ---- 0x92bc70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall bright_over(uint8_t *self, const Place *place, Place *found) {   // where what stands over this place is, when the place is between the ground and the top
    g_repeats_zzzzzzzl++;
    enum : uint32_t { ALL = 0x6c, HIGHEST = 0x328, HIGH = 0x24, SQUARES = 0x24, OVER = 0x133a158, STANDS_AT = 0xe0 };
    struct Square { float corners[4]; uint32_t unknown[2]; };
    uint8_t column, row;
    const uint32_t x = ((const Bits *)place)->x, z = ((const Bits *)place)->z;
    tell(0x8bcc90, grid_known(), x, z, &column, &row);
    if (place->y >= in<float>(in<void *>(self, HIGHEST), HIGH)) return false;
    uint8_t *const grid = grid_known();
    const float *const corners = in<const Square *>(grid, SQUARES)[grid[ACROSS] * row + column].corners;
    float lowest = corners[0];
    for (uint32_t i = 1; i < 4; i++)
        if (lowest > corners[i]) lowest = corners[i];
    if (lowest > place->y) return false;
    for (const Node *node = in<const Node *>(self, ALL); node && node->next; node = node->next) {
        uint8_t *const its = (uint8_t *)node->value;
        if (!tell<uint8_t>(0x91c1d0, (void *)ref_interface<OVER>(its), (uint32_t)column, (uint32_t)row)) continue;
        const Place &there = in<const Place>((void *)ref_interface<OVER>(its), STANDS_AT);
        *found = {kept(there.x), kept(there.y), kept(there.z)};
        return true;
    }
    return false;
}

// ---- 0x81ee70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall looked_at_by(uint8_t *self, uint8_t *const *people, int32_t many) {   // those who have it before them, as high as it can be seen from; some of them, by chance
    g_repeats_zzzzzzzl++;
    enum : uint32_t { LEAST_HIGH = 0x108, MOST_HIGH = 0x10c, SHOWN = 0x110, SHOWN_AT = 0x50, LOOKS = 0x70, STANDS = 0x80, THINKS = 0xe0, THOUGHT = 0xbd, REFERENCE = 0x14 };
    const auto by_chance = [] { return luck() < 0.75f; };
    for (int32_t i = 0; i < many; i++) {
        if (!by_chance()) continue;
        uint8_t *const person = people[i];
        const Place ahead = in<Place>(person, LOOKS), from = in<Place>(person, STANDS);
        if (!is_within(from.y, in<float>(self, LEAST_HIGH), in<float>(self, MOST_HIGH))) continue;
        uint8_t *const shown = in<uint8_t *>(self, SHOWN);
        const Place &to = in<Place>(shown, SHOWN_AT);
        const float z = kept((Exact)to.z - from.z), y = kept((Exact)to.y - from.y);
        if (!(((Exact)to.x - from.x) * ahead.x + (Exact)ahead.z * z + (Exact)ahead.y * y > 0.35)) continue;
        tell(0x7cac10, person, shown, 0.25f);
        if (!by_chance()) continue;
        call_in_place(in(*(void **)people[i], THINKS), people[i], 4 + 2 * REFERENCE, [](uint8_t *area, void *) {
            in_place::reference_null((uint32_t *)(area + 4 + REFERENCE));
            in_place::reference_null((uint32_t *)(area + 4));
            *(uint32_t *)area = THOUGHT;
        }, nullptr);
    }
}

// ---- 0x6b8580 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *put_last(Node *end, void *value) {   // into a list that ends with this
    Node *const node = (Node *)memory(sizeof(Node));
    if (node) node->value = value;
    node->prev = end->prev;
    end->prev->next = node;
    node->next = end;
    end->prev = node;
    return node;
}
struct Named { void *label, *mark; };
void __fastcall kinds_listed(uint8_t *self) {   // those of the park's, each with its colour and its name: two beside each other
    g_repeats_zzzzzzzl++;
    enum : uint32_t { PAGE_NOW = 0xd4, LIST = 0x118, KINDS = 0xc8, COLOURS = 0x10, LABEL_TEXT = 0x114, STYLE = 0x210, PICTURE = 0x13049e4 };
    enum : int32_t { THIS_PAGE = 2 };
    struct Kind { uint8_t unknown0[0x48]; uint32_t colour; };
    static_assert(sizeof(Kind) == 0x4c);
    of(0x6b84f0, self);
    if (in<int32_t>(self, PAGE_NOW) != THIS_PAGE) return;
    void *const park = called<void *>(0x841750), *const themes = called<void *>(0x8839b0);
    const float LEFT = 5, MARK = 14;
    float x = LEFT, y = 85;
    for (int32_t i = 0; i < in<int32_t>(park, KINDS); i++) {
        if (!tell<uint8_t>(0x8407e0, park, i)) continue;
        Named *const its = (Named *)memory(sizeof(Named));
        void *const mark = made_new(0xd4, 0x69a280, 0u, 0u, (uint32_t)PICTURE, 0u);
        its->mark = mark;
        const float hue = kept(((Exact(__stdcall *)(uint32_t))0x6b5b90)(in<const Kind *>(themes, COLOURS)[i].colour));
        uint32_t bright;
        tell(0x6b5d10, &bright, hue, 1.0f, 0.5f);
        tell(0x6ad0b0, its->mark, bright);
        const float below_it = kept((Exact)y + MARK);
        const Rect at = {x, y, kept((Exact)x + MARK), below_it};
        tied(its->mark, self, at);
        void *const label = made_new(0x118, 0x6ab2a0, 0u, 0u, (uint32_t)STYLE);
        its->label = label;
        {
            Text name;
            const Block &called_so = *tell<const Block *>(0x6722d0, themes, &name.block, i);
            set_text(in<Block>(its->label, LABEL_TEXT), called_so);
        }
        const Exact beside = (Exact)x + 19.0f;
        const Rect named = {kept(beside), y, kept(beside + 140.0f), below_it};
        tied(its->label, self, named);
        const Exact next = (Exact)x + 170.0f;
        x = kept(next);
        if (next > 340.0f) x = LEFT, y = kept((Exact)y - 19.0f);
        put_last(in<Node *>(self, LIST), its);
    }
}

// ---- 0x56f080 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Trip { uint8_t unknown00[0x10]; int32_t how; float along; uint8_t unknown18[0x10]; uint8_t is_over, unknown29[3]; uint32_t speed; };   // (of a train round its track)
static_assert(offsetof(Trip, along) == 0x14 && offsetof(Trip, is_over) == 0x28 && offsetof(Trip, speed) == 0x2c);
void __thiscall train_goes_on(uint8_t *self, Trip *trip) {   // kept on the track; the pieces its two ends are on
    g_repeats_zzzzzzzl++;
    enum : uint32_t { ALONG = 0x68, LONG = 0x6c, SPEED = 0x70, IS_HELD = 0x7c, FRONT = 0x80, BACK = 0x9c, CARS = 0x29c, IS_ROUND = 0x5d97a0, AT_FRONT = 0x5610c0, AT_BACK = 0x561120 };
    enum : int32_t { GOES_ROUND = 2 };
    float &along = in<float>(self, ALONG), &its_long = in<float>(self, LONG);
    const auto track = [self] { return of<void *>(0x564420, self); };
    const auto is_round = [&] { return of<uint8_t>(IS_ROUND, track()) != 0; };
    const auto back = [&] {
        float its = kept((Exact)along - its_long);
        void *const on = track();
        tell(0x5dbcd0, on, &its);
        return its;
    };
    if (back() <= 0 && !is_round() && in<float>(self, SPEED) < 0 && in<uint8_t>(self, IS_HELD) && trip->how == GOES_ROUND) {
        in(self, SPEED) = 0;
        in<uint8_t>(self, IS_HELD) = 0;
        along = kept((Exact)its_long + 0.100000001f);
    }
    if (its_long >= trip->along) of(0x569e50, self);
    if (is_round()) {
        if (along >= trip->along) along = kept((Exact)along - trip->along);
        else if (along < 0) along = kept((Exact)trip->along + along);
    } else {
        const auto stops_at_end = [self] {   // (cars that are new enough to know how)
            enum : uint32_t { VERSION = 9, STOPS = 0x13c };
            uint8_t *const car = tell<uint8_t *>(0xbcd1f0, in<void *>(self, CARS), 0u);
            return car && car[VERSION] >= 3 && in(car, STOPS);
        };
        if (stops_at_end()) {
            const float end = kept((Exact)trip->along - 1.0f);
            if (stops_at_end() && along >= end) {
                in(self, SPEED) = 0;
                trip->is_over = 1;
                trip->speed = 0;
                along = end;
            }
        }
    }
    struct { float words[3], nearest; } hit;
    Turn turned = UNTURNED;
    hit.nearest = 3.40282347e+38f;
    const auto keep = [&](float where, uint32_t known_by, uint32_t slot) {
        const uint32_t known = of(known_by, self);
        void *piece;
        if (tell<uint8_t>(0x5da220, track(), where, known, &hit, &turned, &piece, 0.5f, 0u, 0u, 0u, 0u, 0u)) kept_anew(self + slot, 0xf35618, piece, 0x4e6410);
    };
    keep(along, AT_FRONT, FRONT);
    keep(back(), AT_BACK, BACK);
}

// ---- 0x42b080 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mouse_over(uint8_t *self, const float *mouse) {   // what it is over says what it is, beside the mouse
    g_repeats_zzzzzzzl++;
    enum : uint32_t { IS_KNOWN = 0x124, SAYS = 0x128, MIDDLE = 0x130, LABEL = 0x140, SAYING = 0x12f0088, WITH_SIZE = 0x12f464c, SAYS_WHAT = 0x14, NO_WORDS = 0xf264ad, HIDDEN = 0x6b0990 };
    struct Spot { Place is; float most = 3.40282347e+38f; };
    Spot spot;
    void *const thing = ((void *(__fastcall *)(Spot *, const float *))0x474d20)(&spot, mouse);
    uint8_t *const says = thing ? part_in(thing, SAYING) : nullptr, *const sized = thing ? part_in(thing, WITH_SIZE) : nullptr;
    Block &words = in<Block>(self, SAYS);
    if (says) {
        Text its;
        set_text(words, *ask<const Block *>(says, SAYS_WHAT, &its.block, &spot));
    } else {
        let_go(words);
        void *const room = memory(0x10);
        words = room ? tell<Block>(0xbcf850, room, (const char *)NO_WORDS) : nullptr;
    }
    const auto label = [self] { return in<void *>(self, LABEL); };
    tell(0x42aee0, label(), &words);
    if (words->length > 0) {
        tell(0x6b1330, label(), (uint32_t)ALL_SIDES, at(PAGE));
        void *const its = label();
        const Exact y = (Exact)mouse[1] - 30.0f, x = (Exact)mouse[0] + 30.0f;
        const Rect at = {kept(x), kept(y), kept(wide(its) + x), kept(high(its) + y)};
        laid_out(its, at);
    } else of(HIDDEN, label());
    float *const middle = &in<float>(self, MIDDLE);
    in<uint8_t>(self, IS_KNOWN) = sized != nullptr;
    if (!sized) {
        middle[0] = middle[1] = middle[2] = 0;
        return;
    }
    Spot least, most;
    tell(0x48caf0, sized, &least, &most);
    const Exact x = (Exact)most.is.x + least.is.x;
    const float y = kept((Exact)most.is.y + least.is.y), z = kept((Exact)most.is.z + least.is.z);
    middle[0] = kept(x * 0.5f), middle[1] = kept((Exact)y * 0.5f), middle[2] = kept((Exact)z * 0.5f);
}

// ---- 0x8b5880 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall splash_made(uint8_t *self, const Place *place, uint32_t what) {   // drops and spray where something falls into the water
    g_repeats_zzzzzzzl++;
    enum : uint32_t { AT = 0x1c, SINCE = 0x2c, DROPS = 0x30, SPRAY = 0x34, WHAT = 0x38, TURNS = 0x3c, KIND = 0x18c, MAKER = 0x133a380, WAVES = 0x158, HEARD = 0x133a0f4, SPLASH = 0x14, CAMERA_AT = 0x160 };
    enum : uint32_t { FALLS = 2, DIVES = 3, NONE = ~0u };
    if (in(self, KIND) != FALLS && in(self, KIND) != DIVES) return;
    const auto maker = [] { return at<void *>(MAKER); };
    if (in(self, DROPS) == NONE) {
        struct Look { uint32_t many; float share, grows, fast, lasts; };
        const auto made = [&](const Look &its) {
            const Place goes = {0, its.fast, 0};
            return tell(0x950e10, maker(), its.many, 0.00499999989f, its.share, its.grows, 0.100000001f, 1.0f, 0u, 1.0f, 0.5f, &goes, its.fast, its.lasts, 0u, 0.150000006f, 1.99999996e+30f, 0u, 0u);
        };
        in(self, DROPS) = made({15, 0.625f, 0.200000003f, 8, 1.79999995f});
        in(self, SPRAY) = made({5, 0.75f, 0.400000006f, 4, 0.5f});
    }
    tell(0x94ddd0, maker(), in(self, DROPS), place);
    tell(0x94ddd0, maker(), in(self, SPRAY), place);
    const float flat[] = {place->x, place->z};
    tell(0x90b7e0, in<void *>(called<void *>(0x436770), WAVES), flat, 3.0f);
    const Place &camera = in<Place>(camera_now(), CAMERA_AT);
    Place to = {kept((Exact)camera.x - place->x), 0, 1};
    const Exact y = (Exact)camera.y - place->y, z = (Exact)camera.z - place->z, length = root((z * z + y * y) + (Exact)to.x * to.x);
    if (length != 0) {
        const Exact once = 1.0f / length;
        to = {kept(once * to.x), kept(y * once), kept(z * once)};
    } else to.x = 0;
    tell(0x916070, at<void *>(HEARD), place, &to, (uint32_t)SPLASH);
    in<Bits>(self, AT) = *(const Bits *)place;
    in(self, WHAT) = what;
    in(self, TURNS) = 0;
    in(self, SINCE) = 0;
}

// ---- 0x4fefc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact __fastcall ride_excites(const int32_t *self) {   // by how many there are of everything on it, each only up to a point
    g_repeats_zzzzzzzl++;
    enum How : uint8_t { EACH, ALWAYS, ONCE };   // (more of them count; they count even when few, if there are any; that there are any counts)
    enum : uint32_t { FIRST = 0x108 / 4, TWISTS = 5 };
    static const struct { How how; int8_t more, most; float share; } all[] = {
        {EACH, 0, 60, 0.00666666683f}, {EACH, 0, 22, 0.0227272734f}, {EACH, 0, 10, 0.0199999996f}, {EACH, 0, 40, 0.00625000009f}, {EACH, 0, 70, 0.0171428584f}, {EACH, 8, 12, 0.0625f},
        {ONCE, 0, 0, 0.400000006f}, {ONCE, 0, 0, 0.449999988f}, {ALWAYS, 10, 20, 0.0799999982f}, {EACH, 0, 0, 0}, {ALWAYS, 10, 15, 0.0333333351f}, {EACH, 0, 5, 0.0600000024f},
        {ALWAYS, 10, 15, 0.0266666673f}, {ALWAYS, 10, 15, 0.0466666669f}, {EACH, 0, 5, 0.0899999961f}, {EACH, 0, 35, 0.0142857144f}, {EACH, 0, 35, 0.00857142918f}, {ONCE, 0, 0, 0.550000012f},
        {ONCE, 0, 0, 0.25f}, {ALWAYS, 4, 6, 0.200000003f}, {ALWAYS, 4, 6, 0.149999991f}, {ONCE, 0, 0, 1}, {ALWAYS, 4, 6, 0.100000001f}, {ALWAYS, 10, 20, 0.0175000001f},
        {ALWAYS, 10, 20, 0.022499999f}, {ALWAYS, 10, 20, 0.0250000004f}};
    Exact sum = 0;
    for (uint32_t i = 0; i < sizeof all / sizeof *all; i++) {
        const auto &its = all[i];
        int32_t many = self[FIRST + i];
        if (!its.share) continue;   // (one that isn't looked at)
        if (its.how == ONCE) {
            if (many > 0) sum += its.share;
            continue;
        }
        if (its.how == EACH || many) many += its.more;
        sum += (Exact)(many < its.most ? many : its.most) * its.share;
    }
    return sum * 0.0682593882f;
}

// ---- 0xc1d460 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall picture_blurred(uint8_t *self, void *device) {   // drawn so many times from one picture to another, each time from a little further off
    g_repeats_zzzzzzzl++;
    enum : uint32_t { WIDE_NOW = 8, HIGH_NOW = 0xc, FIRST = 0x1c, TO = 0x24, FROM = 0x28, CORNERS = 0x34, SHADER = 0x38, LOOK = 0x50, TIMES = 0x74 };
    enum : uint32_t { OPENS = 8, CLOSES = 0xc, DRAWN = 0x14, BEGINS = 0x34, WITH = 0x44, ENDS = 0x50, PAINTED = 0xb0, DRAWN_TO = 0xc8 };
    struct Spot { float x, y; };
    struct Seen { float x, y, unknown8; };
    struct Corner { Spot is; float deep, one; Spot nearest; Seen others[3]; };
    static_assert(sizeof(Corner) == 0x3c);
    const auto corners = [self] { return in<void *>(self, CORNERS); };
    const Exact wide = in(self, WIDE_NOW), high = in(self, HIGH_NOW);
    const float each_x = kept(1.0f / wide), each_y = kept(1.0f / high);
    const auto triangle = [](Spot (&to)[3], float from, float wide, float high) {   // (with a right angle, over all of the picture)
        const Spot first = {from, from}, across = {wide, 0}, along = {0, high};
        tell(0xc1c2e0, to, &first, &across, &along);
    };
    Spot where[3], seen[3];
    triangle(where, -0.53125f, kept(wide), kept(high));
    triangle(seen, 0, 1, 1);
    const auto swapped = [self] {
        const uint32_t to = in(self, TO), from = in(self, FROM);
        in(self, TO) = from;
        in(self, FROM) = to;
    };
    for (uint32_t i = 1; i <= in(self, TIMES); i++) {
        const Exact off = (Exact)i + 0.5f;
        const float x = kept(off * each_x), y = kept(off * each_y);
        Corner *const to = ask<Corner *>(corners(), OPENS, 0u, 3u, 0u);
        for (uint32_t k = 0; k < 3; k++) {
            const float left = kept((Exact)seen[k].x - x), right = kept((Exact)seen[k].x + x), top = kept((Exact)seen[k].y - y), bottom = kept((Exact)seen[k].y + y);
            to[k] = {where[k], 0, 1, {left, top}, {{right, top, 0}, {left, bottom, 0}, {right, bottom, 0}}};
        }
        ask(corners(), CLOSES);
        uint32_t picture = of(0xbfc470, in<void *>(self, i == 1 ? FIRST : FROM)), made[0x48];
        uint32_t *const p = &picture;
        const uint32_t with = tell(0x431070, made, p, p, p, p, p, p, p, p, p, p, p, p, p, p, p, p);
        ask(device, PAINTED, in(self, LOOK), with);
        ask(device, DRAWN_TO, in(self, TO));
        ask(device, BEGINS);
        ask(device, WITH, in(self, SHADER));
        ask(device, ENDS);
        ask(corners(), DRAWN);
        swapped();
    }
    swapped();
}

// ---- 0x67a960 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall framed_laid_out(uint8_t *self) {   // what is within its frame, and a picture in the middle of that
    g_repeats_zzzzzzzl++;
    enum : uint32_t { HOW = 0x97, PICTURE = 0xe8, SCALE = 0xec, INNER = 0xf0, FRAME = 0xf4, LOOK = 0x128, WITHIN = 0x12c, ITS_PICTURE = 0xcc };
    enum : uint8_t { IS_IN_MIDDLE = 1 };
    enum : int32_t { PLAIN = 2, SHADED = 3 };
    const float its_wide = kept(wide(self)), its_high = kept(high(self));
    Rect sides = {0, 0, 0, 0};
    if (in(self, FRAME)) {
        enum : uint32_t { LEFT_SIDE = 0x10, BOTTOM_SIDE = 0x14, RIGHT_SIDE = 0xb8, TOP_SIDE = 0xbc };
        void *const look = in<void *>(self, LOOK);
        const int32_t kind = in<int32_t>(look, 0);
        if (kind == PLAIN || kind == SHADED) {
            void *const its = in<void *>(in<void *>(look, 0xc), 4);
            sides = {in<float>(its, LEFT_SIDE), in<float>(its, TOP_SIDE), in<float>(its, RIGHT_SIDE), in<float>(its, BOTTOM_SIDE)};
        }
    }
    Rect &within = in<Rect>(self, WITHIN);
    within = {sides.left, sides.top, kept((Exact)its_wide - sides.right), kept((Exact)its_high - sides.bottom)};
    void *const picture = in<void *>(self, PICTURE);
    if (in<uint8_t>(self, HOW) & IS_IN_MIDDLE && picture && in(picture, ITS_PICTURE)) {
        const float *const size = &in<const float>(in<void *>(in<void *>(picture, ITS_PICTURE), 0xc), 8);
        const Exact scale = in<float>(self, SCALE), tall = scale * size[1];
        const float across = kept(scale * size[0]);
        const float twice_x = kept((Exact)within.left + within.right), y = kept(((Exact)within.bottom + within.top) * 0.5f);
        const float left = kept((Exact)twice_x * 0.5f - (Exact)across * 0.5f);
        const Exact top = (Exact)y - tall * 0.5f;
        const Rect at = {left, kept(top), kept((Exact)left + across), kept(tall + top)};
        laid_out(picture, at);
    }
    if (void *const inner = in<void *>(self, INNER)) laid_out(inner, within);
    if (void *const frame = in<void *>(self, FRAME)) {
        const Rect all = {0, 0, its_wide, its_high};
        laid_out(frame, all);
    }
}

// ---- 0x9f6920 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall times_marked(uint8_t *self, uint8_t *show) {   // a mark along the bar for each part of a show, when it begins
    g_repeats_zzzzzzzl++;
    enum : uint32_t { NOW = 0xdc, BAR = 0xe0, MARKS = 0xf4, PARTS = 0x4c, CHOSEN = 0x15c };
    void *const bar = in<void *>(self, BAR);
    const float SIDE = 10;
    const Exact below_it = high(self) - SIDE;
    const Rect at = {0, SIDE, kept(wide(self) - SIDE), kept(below_it + SIDE)};
    tied(bar, self, at);
    of(0x9f6420, self);
    if (!show) return;
    const float across = kept(wide(in<void *>(self, BAR))), lasts = kept(of<Exact>(0x9f5440, show));
    tell(0x6a2b80, in<void *>(self, BAR), 0u, lasts);
    if (!(lasts > 0)) return;
    float since = 0;
    const Exact once = kept(1.0f / (Exact)lasts);
    for (const Node *node = in<const Node *>(show, PARTS); node && node->next; node = node->next) {
        struct Mark { void *window, *part; };
        since = kept((Exact)since + *(const float *)node->value);
        Mark *const mark = (Mark *)memory(sizeof(Mark));
        mark->part = node->value;
        void *const window = made_new(0x140, 0x9f6520, 0u, 0u, self);
        const Exact x = once * since * across;
        mark->window = window;
        const Rect where = {kept(x), 0, kept(x + SIDE), SIDE};
        tied(window, self, where);
        Node *const made = (Node *)memory(sizeof(Node)), *const head = in<Node *>(self, MARKS);
        if (made) made->value = mark;
        made->next = head->next;
        head->next->prev = made;
        made->prev = head;
        head->next = made;
        if (node->value == in<void *>(in<void *>(self, NOW), CHOSEN)) tell(0x67a580, mark->window, 1u);
    }
}

// ---- 0x41d750 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall turning_drawn(uint8_t *self) {   // a thing shown in a window, on a plain ground; its picture's upper half as wide as the window is high
    g_repeats_zzzzzzzl++;
    enum : uint32_t { PICTURE = 0xdc, THEME = 0xe0, GROUND = 0xffb2b2e5, THEMES = 0x1106e38, ALL = 0x14, MANY = 0x18, NO_THEME = 0x1c };
    const auto writer = [] { return called<void *>(0x402f70); };
    of(0x6ace50, self);
    const Rect all = {0, 0, kept(wide(self)), kept(high(self))};
    Rect drawn;
    tell(0xbe7450, &drawn, &all);
    const uint32_t ground = GROUND;
    tell(0x694e90, writer(), &drawn, &ground);
    void *const picture = in<void *>(self, PICTURE);
    if (!picture) return;
    const Rect half = {0, 0.5f, 1, 0};
    float one[2], other[2];
    const float across = tell<const float *>(0xbe68a0, picture, one)[0];
    const Exact shape = (Exact)across / tell<const float *>(0xbe68a0, in<void *>(self, PICTURE), other)[1], twice = shape + shape;
    const Exact left = (wide(self) - high(self) * twice) * 0.5f;
    const Rect middle = {kept(left), 0, kept(high(self) * twice + left), kept(high(self))};
    tell(0xbe7450, &drawn, &middle);
    tell(0x6950b0, writer(), &drawn, in<void *>(self, PICTURE), &half, 0u, 0u);
    void *const page = at<void *>(PAGE), *const themes = at<void *>(THEMES);
    const int32_t which = in<int32_t>(self, THEME);
    const float size[] = {kept(wide(page)), kept(high(page))};
    const Exact down = (Exact)drawn.bottom - drawn.top, along = (Exact)drawn.right - drawn.left;
    void *const theme = which >= 0 && which < in<int32_t>(themes, MANY) ? in<void *const *>(themes, ALL)[which] : in<void *>(themes, NO_THEME);
    const float length = kept(root(along * along + down * down));
    tell(0x45e510, theme, of(0x6adf50, self), length, 1.0f, size);
}

// ---- 0x75e860 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall people_meet(uint8_t *self, uint8_t *other) {   // a guest who is near someone they may talk to, by chance; the fewer people there are the more often
    g_repeats_zzzzzzzl++;
    enum : uint32_t { STANDS = 0x80, DOES = 0x190, TALKS_TO = 0x1bc, GROUP_OF = 0x4f0, ITS = 0xc, SHOW = 0x1306920, MANY = 0x48, SCENARIO = 0x1306194, LIMITS = 0x60, LEVEL = 0x64, TALKS = 0x12 };
    enum : uint32_t { WALKS = 4 };
    bool may = in(self, DOES) == WALKS;
    void *const group = in<void *>(in<void *>(self, GROUP_OF), ITS);
    uint8_t *const show = group ? part_in(group, SHOW) : nullptr;
    if (show) may = tell<uint8_t>(0x772f10, show, self) != 0;
    if (!may) return;
    const Place &here = in<Place>(self, STANDS), &there = in<Place>(other, STANDS);
    const float x = kept((Exact)here.x - there.x);
    const Exact y = (Exact)here.y - there.y, z = (Exact)here.z - there.z;
    const float NEAR_BY = 100;
    if (!((z * z + y * y) + (Exact)x * x < NEAR_BY) || tell<uint8_t>(0x7caa00, self, other)) return;
    const float chance = kept(luck());
    if (!(of<Exact>(0x7f85e0, other) > chance)) return;
    uint8_t *const scenario = at(SCENARIO) ? at<uint8_t *>(SCENARIO) : called<uint8_t *>(0x708520);
    const float *const limit = in<const float *>(scenario, LIMITS) + in(scenario, LEVEL);
    const float empty = kept(1.0f - called<Exact>(0x7e9130) / ((Exact)*limit + 1.0f) * 100.0f), LEAST = 0.100000001f;
    float often = empty >= LEAST ? empty : LEAST;
    if (show) often = kept(often / (Exact)in<int32_t>(show, MANY));
    if (!(luck() < often)) return;
    if (show) {
        tell(0x7797d0, show, other);
        return;
    }
    forget(self + TALKS_TO);
    refer(self + TALKS_TO, of<uint8_t *>(0x805700, other));
    tell(0x7cd220, self, (uint32_t)TALKS, 0u);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x65be40[] = {0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xe0, 0x00, 0x00, 0x00, 0x8b};
REWRITE("RepeatsZZZZZZZL::TableLaidOut", 0x65be40, first_0x65be40, (&table_laid_out), &g_repeats_zzzzzzzl);
static const uint8_t first_0xac72a0[] = {0x83, 0xec, 0x1c, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x4c, 0x24, 0x28, 0xe8, 0xe0, 0x01};
REWRITE("RepeatsZZZZZZZL::ColourBetween", 0xac72a0, first_0xac72a0, (&colour_between), &g_repeats_zzzzzzzl);
static const uint8_t first_0x6a0560[] = {0x83, 0xec, 0x1c, 0xa1, 0xe0, 0x37, 0x30, 0x01, 0xd9, 0x40, 0x08, 0x53, 0xd8, 0x40};
REWRITE("RepeatsZZZZZZZL::LinesLaidOut", 0x6a0560, first_0x6a0560, (&lines_laid_out), &g_repeats_zzzzzzzl);
static const uint8_t first_0xa634c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8b, 0x86};
REWRITE("RepeatsZZZZZZZL::ViewBegun", 0xa634c0, first_0xa634c0, (&view_begun), &g_repeats_zzzzzzzl);
static const uint8_t first_0x92bc70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x57, 0x8b, 0x7d};
REWRITE("RepeatsZZZZZZZL::BrightOver", 0x92bc70, first_0x92bc70, (&bright_over), &g_repeats_zzzzzzzl);
static const uint8_t first_0x81ee70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x68, 0xe4, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZL::LookedAtBy", 0x81ee70, first_0x81ee70, (&looked_at_by), &g_repeats_zzzzzzzl);
static const uint8_t first_0x6b8580[] = {0x6a, 0xff, 0x68, 0x6e, 0xf2, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZL::KindsListed", 0x6b8580, first_0x6b8580, (&kinds_listed), &g_repeats_zzzzzzzl);
static const uint8_t first_0x56f080[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x93, 0xf9, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZL::TrainGoesOn", 0x56f080, first_0x56f080, (&train_goes_on), &g_repeats_zzzzzzzl);
static const uint8_t first_0x42b080[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x73, 0x7c, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZL::MouseOver", 0x42b080, first_0x42b080, (&mouse_over), &g_repeats_zzzzzzzl);
static const uint8_t first_0x8b5880[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0x8b, 0x86};
REWRITE("RepeatsZZZZZZZL::SplashMade", 0x8b5880, first_0x8b5880, (&splash_made), &g_repeats_zzzzzzzl);
static const uint8_t first_0x4fefc0[] = {0x51, 0x8b, 0x81, 0x08, 0x01, 0x00, 0x00, 0x83, 0xf8, 0x3c, 0x89, 0x04, 0x24, 0x7c};
REWRITE("RepeatsZZZZZZZL::RideExcites", 0x4fefc0, first_0x4fefc0, (&ride_excites), &g_repeats_zzzzzzzl);
static const uint8_t first_0xc1d460[] = {0x83, 0xec, 0x68, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x08, 0xdb, 0x46, 0x08, 0x85};
REWRITE("RepeatsZZZZZZZL::PictureBlurred", 0xc1d460, first_0xc1d460, (&picture_blurred), &g_repeats_zzzzzzzl);
static const uint8_t first_0x67a960[] = {0x83, 0xec, 0x30, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x86};
REWRITE("RepeatsZZZZZZZL::FramedLaidOut", 0x67a960, first_0x67a960, (&framed_laid_out), &g_repeats_zzzzzzzl);
static const uint8_t first_0x9f6920[] = {0x6a, 0xff, 0x68, 0x7b, 0x7d, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZL::TimesMarked", 0x9f6920, first_0x9f6920, (&times_marked), &g_repeats_zzzzzzzl);
static const uint8_t first_0x41d750[] = {0x83, 0xec, 0x40, 0x56, 0x8b, 0xf1, 0xe8, 0xf5, 0xf6, 0x28, 0x00, 0xd9, 0x86, 0x84};
REWRITE("RepeatsZZZZZZZL::TurningDrawn", 0x41d750, first_0x41d750, (&turning_drawn), &g_repeats_zzzzzzzl);
static const uint8_t first_0x75e860[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x8b, 0xd9, 0x8b, 0x8b};
REWRITE("RepeatsZZZZZZZL::PeopleMeet", 0x75e860, first_0x75e860, (&people_meet), &g_repeats_zzzzzzzl);
