// A guest's head turned to what there is to see, the window of advertisements laid out, things on offer drawn in a row from above, and a car that
// is steered from point to point (tested by tools/equiv/tests/repeats_zzzzzzzs.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "game_text.h"
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzs;

// ---- 0x7cb120 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Guest : uint32_t {
    SIDE = 0x50, UP = 0x60, AHEAD = 0x70, STANDS = 0x80, FIGURE = 0xb8, EYES = 0xd0, LOOKS_FLAGS = 0xe0, LOOKED_AT = 0xf0, HASTE = 0x114, AGE_GROUP = 0x120, LOOKS_BY = 0x350, LOOKS_AT = 0x358, WHICH_CAR = 0x368, TURNED = 0x36c, RAISED = 0x370,
    TOO_NEAR = 0x374, WAS_STARTLED = 0x3f0
};
// the game's own sines, 1024 to a whole turn
const float (&QUARTER)[256] = *(const float (*)[256])0x1400368;
void sines_made() {
    enum : uint32_t { ARE_MADE = 0x1400768 };
    if (at(ARE_MADE)) return;
    at(ARE_MADE) = 1;
    of(0xcdf020, (void *)QUARTER);
}
struct Slant { float sine, cosine; };
Slant slant_of(float angle) {
    const float AS_MANY = 162.974655f;   // (to one radian)
    const auto sine_at = [](uint32_t turned) {
        const uint32_t part = turned & 0xff;
        const float its = QUARTER[turned & 0x100 ? 0xff - part : part];
        return turned & 0x200 ? -its : its;
    };
    const uint32_t which = (uint32_t)whole((Exact)angle * AS_MANY);
    return {sine_at(which), sine_at(which + 0x100)};
}
Place eyes_of(const uint8_t *guest) {   // how high depends on the figure and the age
    static const float BY_AGE[] = {0.7f, 1.2f, 1.5f};
    enum : uint32_t { FIGURES_HIGH = 0xfc4dd8, OLDEST = 2 };
    const Place &stands = *(const Place *)(guest + STANDS);
    const uint32_t age = guest[AGE_GROUP];
    const float high = ((const float *)FIGURES_HIGH)[*(const uint32_t *)(guest + FIGURE)];
    return {stands.x, kept((Exact)high * BY_AGE[age > OLDEST ? OLDEST : age] + stands.y), stands.z};
}
Exact along(const Place &a, Exact x, Exact y, Exact z) { return (a.x * x + a.z * z) + a.y * y; }
// where the line from the camera under the mouse meets a plane halfway to the eyes
Place pointed_at(const Place &eyes) {
    enum : uint32_t { MOUSE = 0xdc, MOUSE_X = 0x7c, MOUSE_Y = 0x80, FROM_X = 0xd4, FROM_Y = 0xd8 };
    struct Spot { Place is; uint32_t most = NO_NUMBER; } from, way;
    void *const page = at<void *>(PAGE);
    void *const mouse = in<void *>(page, MOUSE);
    tell(0x624770, page, kept((Exact)in<float>(mouse, MOUSE_X) - in<float>(mouse, FROM_X)), kept((Exact)in<float>(mouse, MOUSE_Y) - in<float>(mouse, FROM_Y)), &from, &way);
    Exact x = (Exact)eyes.x - from.is.x, y = (Exact)eyes.y - from.is.y;
    const Exact deep = (Exact)eyes.z - from.is.z, length = root(squared<210>(x, y, deep));
    float z = 1;
    if (length != 0) {
        const Exact once = 1.0f / length;
        x *= once, y *= once, z = kept(once * deep);
    }
    const Exact away_x = (Exact)kept((Exact)kept(x * 0.5f) + eyes.x) - from.is.x, away_y = (Exact)kept(y * 0.5f + eyes.y) - from.is.y, away_z = ((Exact)z * 0.5f + eyes.z) - from.is.z;
    const Exact far_off = root(squared<210>(away_x, away_y, away_z)), long_way = root(squared<210>(way.is.x, way.is.y, way.is.z));
    const float times = kept(long_way * far_off * far_off / summed<210>(away_x * way.is.x, away_y * way.is.y, away_z * way.is.z));
    return {kept((Exact)way.is.x * times + from.is.x), kept((Exact)kept((Exact)way.is.y * times) + from.is.y), kept((Exact)kept((Exact)way.is.z * times) + from.is.z)};
}
// an angle brought nearer to another, no more than so much
float nearer_to(float now, float to, Exact up_by, float down_by) {
    const Exact most = up_by + now;
    if (to > most) return kept(most);
    const Exact least = (Exact)now - down_by;
    return to < least ? kept(least) : to;
}
void __fastcall looks_at_it(uint8_t *self) {
    g_repeats_zzzzzzzs++;
    enum By : uint32_t { NOTHING, A_GUEST, A_CAR, THE_MOUSE, A_RIDE, A_THING, ANOTHER_THING, AN_ANIMAL };
    enum : uint32_t { HEAD_IS_TURNED = 2, TIME_STEP = 0x1307ee8, SHOWABLE = 0x1306c0c, NO_LONGER = 0x7cadd0 };
    self[WAS_STARTLED] = 0;
    float to_side = 0, to_above = 0;
    const auto by = [self] { return in(self, LOOKS_BY); };
    const auto whom = [self] { return in<void *>(in<void *>(self, LOOKS_AT), 0xc); };
    const auto row = [self](Guest which) -> const Place & { return *(const Place *)(self + which); };
    const auto stops = [self] { of(NO_LONGER, self); };
    const auto looks = [&] {
        const Place eyes = eyes_of(self);
        Place it = {};
        switch (by()) {
        case A_GUEST: it = eyes_of(of<uint8_t *>(0x40da20, whom())); break;
        case A_CAR: {
            enum : uint32_t { CARS = 0x58, CAR_AT = 0x94 };
            void *const train = of<void *>(0x483f00, whom());
            const int32_t which = in<int32_t>(self, WHICH_CAR);
            if (which >= 0 && which < ask<int32_t>(train, CARS)) {
                Matrix stands;
                ask(train, CAR_AT, &stands, which);
                it = stands.place();
            } else {
                stops();
                it = eyes;
            }
            break;
        }
        case THE_MOUSE: it = pointed_at(eyes); break;
        case A_RIDE: it = *(const Place *)(of<uint8_t *>(0x6647e0, whom()) + 0x130); break;
        case AN_ANIMAL: it = *(const Place *)(of<uint8_t *>(0x50b040, whom()) + 0x50); break;
        case A_THING:
        case ANOTHER_THING: ask(part_in(whom(), SHOWABLE), 0, &it); break;
        }
        Exact x = (Exact)it.x - eyes.x, y = (Exact)it.y - eyes.y, z = (Exact)it.z - eyes.z;
        const Exact far_off = root(squared<21>(x, y, z));
        if (far_off < in<float>(self, TOO_NEAR)) return stops();
        const Place &side = row(SIDE), &up = row(UP), &ahead = row(AHEAD);
        const float least = kept((Exact)kept(far_off) * 0.7f), before = kept(along(ahead, x, y, z));
        if (before < least) {   // (never so far back: what is behind is looked at sideways)
            const Exact more = (Exact)least - before;
            x += kept(more * ahead.x), y += kept(more * ahead.y), z += more * ahead.z;
        }
        in<Bits>(self, LOOKED_AT) = *(const Bits *)&it;
        const Exact forward = along(ahead, x, y, z);
        to_side = kept(turned_from(along(side, x, y, z), forward));
        to_above = kept(turned_from((x * up.x + z * up.z) + y * up.y, forward));
    };
    if (by()) {
        if (whom() || by() == THE_MOUSE) looks();
        else stops();
    }
    const Exact once = (Exact)at<float>(TIME_STEP) * in<float>(self, HASTE), step = once + once;
    const float a_step = kept(step);
    float &turned = in<float>(self, TURNED), &raised = in<float>(self, RAISED);
    turned = nearer_to(turned, to_side, step, a_step);
    raised = nearer_to(raised, to_above, a_step, a_step);
    if (raised == 0 && turned == 0) {
        in(self, LOOKS_FLAGS) &= ~HEAD_IS_TURNED;
        return;
    }
    const Place side = row(SIDE), up = row(UP), ahead = row(AHEAD), eyes = eyes_of(self);
    sines_made();
    const Slant aside = slant_of(turned), above = slant_of(raised);
    const Exact by_side = (Exact)aside.sine * above.cosine, by_ahead = (Exact)aside.cosine * above.cosine;
    const float side_y = kept(by_side * side.y), side_z = kept(by_side * side.z);
    const auto all_of = [&](Exact sideways, float from_eyes, float up_part, float ahead_part) { return (Exact)kept((sideways + from_eyes) + kept((Exact)above.sine * up_part)) + kept(by_ahead * ahead_part); };
    Place &to = in<Place>(self, EYES);
    const float x = kept(all_of(by_side * side.x, eyes.x, up.x, ahead.x)), y = kept(all_of(side_y, eyes.y, up.y, ahead.y));
    const Exact z = ((Exact)kept((Exact)side_z + eyes.z) + kept((Exact)above.sine * up.z)) + kept(by_ahead * ahead.z);
    to = {x, y, kept(z)};
    in(self, LOOKS_FLAGS) |= HEAD_IS_TURNED;
}

// ---- 0x41d9c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ads_laid_out(uint8_t *self) {
    g_repeats_zzzzzzzs++;
    enum Ads : uint32_t {
        ROWS = 0x100, NOT_A_ROW = 0x104, CORNER = 0x154, SEND = 0x158, BAR = 0x15c, COST = 0x160, TOTAL = 0x164, ONE_CHOICE = 0x168, OTHER_CHOICE = 0x16c, PICTURES = 0x170, QUEUES = 0x174, QUEUES_LABEL = 0x178, UNQUEUES = 0x17c,
        UNQUEUES_LABEL = 0x180, HAS_PICTURES = 0x184, THEME = 0x188, HEADING = 0x18c
    };
    enum : uint32_t { QUEUES_LOOK = 0x1303930, UNQUEUES_LOOK = 0x1302f04, THEMES = 0x1106e38, QUEUES_NAME = 0xf2763c, UNQUEUES_NAME = 0xf2761c, SIZE_OF = 0x20, LABEL_TEXT = 0x114, BAR_HOW = 0xe0, FIRST_ROW = 0x74 };
    struct Size { float wide, high; };
    const auto its = [self](Ads which) { return in<uint8_t *>(self, which); };
    const auto size_of = [](void *window) {
        float room[4];
        return *ask<const Size *>(window, SIZE_OF, room);
    };
    const auto looks_like = [&its](Ads button, uint32_t look) {
        tell(0x67b800, its(button), at(look), 1u);
        tell(0x67a7a0, its(button), 1u);
    };
    const auto reads = [&its](Ads label, uint32_t name) {
        const GameTextRef words((const char *)name);
        const Text text(wide_or_none(words.chars));
        text_shared(in<TextBlock *>(its(label), LABEL_TEXT), text.block);
    };
    put(its(QUEUES), 6, 6, 30, 30);
    looks_like(QUEUES, QUEUES_LOOK);
    reads(QUEUES_LABEL, QUEUES_NAME);
    Size size = size_of(its(QUEUES_LABEL));
    put(its(QUEUES_LABEL), 48, 12, (Exact)size.wide + 48.0f, (Exact)size.high + 12.0f);
    float top = 40;
    const auto right_end = [self] { return (wide(self) - 240.0f) + 20.0f; };
    if (self[HAS_PICTURES]) {
        enum Theme : uint32_t { ALL = 0x14, MANY = 0x18, NO_THEME = 0x1c, ITS_PICTURES = 0x40, PICTURES_MANY = 0x44 };
        enum : uint32_t { SHOWN = 0x1c8, MANY_SET = 0x6a0b20, CHANGED = 0x6a0560 };
        top = 120;
        tell(MANY_SET, its(PICTURES), 0u);
        const int32_t which = in<int32_t>(self, THEME);
        void *const themes = at<void *>(THEMES);
        uint8_t *const theme = which >= 0 && which < in<int32_t>(themes, MANY) ? in<uint8_t **>(themes, ALL)[which] : in<uint8_t *>(themes, NO_THEME);
        if (theme) {
            tell(MANY_SET, its(PICTURES), in(theme, PICTURES_MANY));
            for (int32_t i = 0; i < in<int32_t>(theme, PICTURES_MANY); i++) {
                uint8_t *const list = its(PICTURES);
                text_shared(in<TextBlock **>(list, SHOWN)[i], in<TextBlock **>(theme, ITS_PICTURES)[i]);
                of(CHANGED, list);
            }
        }
        put_and_shown(its(PICTURES), 20, 40, right_end(), 114);
        shown(its(UNQUEUES));
        put(its(UNQUEUES), 158, 6, 182, 30);
        looks_like(UNQUEUES, UNQUEUES_LOOK);
        reads(UNQUEUES_LABEL, UNQUEUES_NAME);
        size = size_of(its(UNQUEUES_LABEL));
        put_and_shown(its(UNQUEUES_LABEL), 200, 12, (Exact)size.wide + 200.0f, (Exact)size.high + 12.0f);
    } else
        for (const Ads none : (const Ads[]){PICTURES, UNQUEUES, UNQUEUES_LABEL}) hidden(its(none));

    // the rows, a bar below them, what it costs to the right
    const float rows_high = kept((high(self) - top) - 42.0f);
    const Exact bar_top = (high(self) - 6.0f) - 28.0f;
    put(its(BAR), 20, bar_top, right_end(), bar_top + 28.0f);
    in(its(BAR), BAR_HOW) = ~0u;
    put(its(ROWS), 20, top, right_end(), (Exact)rows_high + top);
    uint8_t *const corner = its(CORNER);
    const Exact corner_top = (high(self) - 8.0f) - high(corner), corner_left = (wide(self) - wide(corner)) - 20.0f;
    put(corner, corner_left, corner_top, wide(corner) + corner_left, high(corner) + corner_top);
    const float left = kept(wide(self) - 210.0f), right = kept((Exact)left + 190.0f);
    const Exact send_top = high(self) - 120.0f;
    put(its(SEND), left, send_top, right, send_top + 100.0f);
    const float all_high = kept(high(self));
    size = size_of(its(COST));
    const Exact cost_top = (Exact)all_high - 140.0f;
    put(its(COST), left, cost_top, (Exact)left + size.wide, cost_top + size.high);
    const float below = in<float>(its(COST), Y0), is_high = size_of(its(TOTAL)).high;
    size = size_of(its(TOTAL));
    const Exact total_top = (Exact)below - is_high;
    put(its(TOTAL), left, total_top, (Exact)left + size.wide, total_top + size.high);
    for (const Ads choice : (const Ads[]){ONE_CHOICE, OTHER_CHOICE})
        if (void *const it = its(choice)) put(it, left, 35, right, ((Exact)in<float>(its(TOTAL), Y0) - 45.0f) + 35.0f);
    if (void *const heading = its(HEADING)) {
        size = size_of(heading);
        put(heading, left, 6, (Exact)left + size.wide, (Exact)size.high + 6.0f);
    }

    // the advertisements side by side, as many in a row as there is room for, the last row at the bottom
    struct Node { uint32_t unknown; Node *next; void *its; };
    uint8_t *const list = its(ROWS);
    const float room = kept(wide(list) - 20.0f);
    const auto each_ad = [&](auto what) {
        const Node *node = in<const Node *>(list, FIRST_ROW);
        for (; node && node->next; node = node->next)
            if (node->its && node->its != in<void *>(self, NOT_A_ROW)) what(node->its);
    };
    const auto larger = [](int32_t a, int32_t b) { return a < b ? b : a; };
    int32_t along_by = 0, row_high = 0, all_rows = 0;
    each_ad([&](void *ad) {
        if (wide(ad) + along_by > room) all_rows += row_high, along_by = 0, row_high = 0;
        along_by += whole(wide(ad));
        row_high = larger(row_high, whole(high(ad)));
    });
    const int32_t all = larger(all_rows + row_high, whole(high(its(ROWS)) - 10.0f));
    int32_t row_top = all - row_high;
    along_by = 0, row_high = 0;
    each_ad([&](void *ad) {
        if (wide(ad) + along_by > room) row_top -= row_high, along_by = 0, row_high = 0;
        put(ad, along_by, row_top, wide(ad) + along_by, high(ad) + row_top);
        along_by += whole(wide(ad));
        row_high = larger(row_high, whole(high(ad)));
    });
    const float seen = kept(high(its(ROWS))), filled = kept((Exact)all + 10.0f);
    const Rect moves_in = {0, 0, room, seen < filled ? filled : seen};
    uint8_t *const rows = its(ROWS);
    tell(0xbe7450, rows + ROWS_ROOM, &moves_in);
    of(0x6a3e90, rows);
}

// ---- 0xa00bf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Offered {   // (one of a row of things)
    uint32_t unknown00;
    void *is;
    uint32_t unknown08[3];
    int32_t column, row, high;
    uint32_t turned, looks;
    Bits colours;
    uint32_t unknown34;
};
static_assert(sizeof(Offered) == 0x38 && offsetof(Offered, column) == 0x14 && offsetof(Offered, colours) == 0x28);
struct Lamp {
    enum : uint32_t { FROM_AFAR = 3, VERY_FAR = 0x49742400 };
    uint32_t kind, as;
    float bright[4], shine[4], all_over[4];
    uint32_t unknown38[2], is[3], unknown4c;
    Place shines;
    uint32_t unknown5c, reach, more[6];
    uint8_t is_shadowed;
};
static_assert(offsetof(Lamp, is) == 0x40 && offsetof(Lamp, shines) == 0x50 && offsetof(Lamp, reach) == 0x60 && offsetof(Lamp, is_shadowed) == 0x7c);
struct Model {   // as it is drawn
    uint32_t unknown00[7];
    void *skin, *dress;
    int32_t moves;
    void *shown;
    uint32_t unknown2c[2];
    Model() { of(0x83b2e0, this); }
    Model(const Model &) = delete;
    ~Model() { of(0x83b340, this); }
};
static_assert(offsetof(Model, skin) == 0x1c && offsetof(Model, moves) == 0x24 && offsetof(Model, shown) == 0x28);
Place once_long(Exact length, const volatile float (&way)[3]) {
    const Exact once = 1.0f / length;
    return {kept(once * way[0]), kept(once * way[1]), kept(once * way[2])};
}
void model_drawn(const Offered &it, uint8_t *design, const uint8_t *grid, void *device) {
    enum : uint32_t { MODEL = 0xcc, FIGURES = 0x54, PARTS = 0x18, MOVERS = 0x10ffa14, NOT_MOVED = 0x10f2fa0 };
    enum : int32_t { STILL = -1 };
    enum Kind : uint32_t { PLAIN = 0, SKINNED = 2, BENT = 3, FLAT = 4 };
    const auto movers = [] { return at<void *>(MOVERS); };
    Model model;
    tell(0x83b480, &model, in(design, MODEL), 0u);
    const auto square = [grid](int32_t where, Grid from, Grid size) { return whole((Exact)where - (Exact)*(const float *)(grid + from) / *(const float *)(grid + size)); };
    Matrix where;
    ((void(__fastcall *)(Matrix *, uint32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t))0x85db30)(&where, in(design, MODEL), square(it.column, LEFT, WIDE), square(it.row, FRONT, DEEP), it.high, it.turned, it.looks);
    if (model.moves != STILL) {
        const Bits colours = it.colours;
        tell(0x40c1b0, movers(), model.moves, &where, 1.0f, &colours, 0u, 0u);
        tell(0x40c260, movers(), model.moves, 0u, 1u);
        if (model.dress) tell(0xcc6310, tell<void *>(0x40c380, movers(), model.moves), 0u);
    }
    tell(0x83b8a0, &model, it.colours.x, it.colours.y, it.colours.z);
    void *const figure = *in<void **>(in<void *>(design, MODEL), FIGURES), *const part = *in<void **>(figure, PARTS);
    switch (in(part, 0)) {
    case PLAIN: {
        enum : uint32_t { MESH_OF = 8 };
        void *const drawn = tell<void *>(0xcec560, called<void *>(0xcec500), in(part, MESH_OF), 0u, (uint32_t)NOT_MOVED);
        tell(0xcf0740, drawn, &where, model.shown, 0u, 1.0f, 0u);
        break;
    }
    case BENT:
        tell(0x40c300, movers(), model.moves);
        ((void(__fastcall *)(void *, void *, uint32_t, float, int32_t))0xccc720)(tell<void *>(0x40c380, movers(), model.moves), model.shown, 0, 1, -1);
        break;
    case FLAT: {
        enum : uint32_t { ACROSS_IT = 0x20, UP_IT = 0x24, RED = 0x28, BLUE = 0x2c, GREEN = 0x30, STRONG = 0x34, PICTURES = 0x10ff9c4 };
        const struct { uint32_t red; float green, blue, strong; } colour = {in(part, RED), in<float>(part, GREEN), in<float>(part, BLUE), in<float>(part, STRONG)};
        const Bits is = where.bits();
        const Place up = {0, 1, 0};
        tell(0x409830, at<void *>(PICTURES), *(const uint32_t *)model.shown, &is, in(part, ACROSS_IT), in(part, UP_IT), -1, &up, &colour);
        break;
    }
    case SKINNED:
        if (model.skin) {
            tell(0xcd87a0, model.skin, &where);
            tell(0xcd8520, model.skin, device, 1u, 0u);
        }
        break;
    }
}
void __thiscall pictures_drawn(uint8_t *self, uint32_t on) {
    g_repeats_zzzzzzzs++;
    enum Row : uint32_t { SQUARES_ACROSS = 0x44, SQUARES_ALONG = 0x48, OFFERED = 0x68, OFFERED_MANY = 0x6c };
    enum Draws : uint32_t { BEGINS = 0x2c, MORE_ENDS = 0x30, MORE_BEGINS = 0x34, CLEARED = 0x3c, ENDS = 0x50, LAMP_SET = 0x88, LAMP_ON = 0x8c, MATRIX_SET = 0xb8, DRAWN_TO = 0xc8 };
    enum : uint32_t { WORLD, VIEW, LENS, DEVICE = 0x13d0db8, LAMPS = 4, ALL_OF_IT = 7, GREY = 0xcccccc };
    static const volatile double DOWN_LONG = 129, UP_LONG = 125, LIGHT_LONG = 3;   // (squared)
    static const volatile float DOWN[] = {-2, -5, 10}, UPWARDS[] = {0, 10, 5};
    const auto all = [self] { return in<const Offered *>(self, OFFERED); };
    const int32_t many = in<int32_t>(self, OFFERED_MANY);
    float highest = -1e8f, lowest = 1e8f;
    for (int32_t i = 0; i < many; i++) {
        const Exact high = all()[i].high;
        if (high < lowest) lowest = kept(high);
        if (high > highest) highest = kept(high);
    }
    const float tall = kept((Exact)highest - lowest);
    const uint8_t *const grid = in<const uint8_t *>(land_there(), ITS_GRID);
    const int32_t columns = in<int32_t>(self, SQUARES_ACROSS), rows = in<int32_t>(self, SQUARES_ALONG);
    const Place middle = {kept((Exact)*(const float *)(grid + WIDE) * ((Exact)columns * 0.5f)), kept((Exact)tall * 0.5f + lowest), kept((Exact)*(const float *)(grid + DEEP) * ((Exact)rows * 0.5f))};
    float wide_view = kept((Exact)columns + 5.0f);
    const Exact high_enough = (((Exact)tall * 1.5f + rows) + 3.0f) * 1.5f;
    float high_view = kept(high_enough);
    if (high_enough > wide_view) wide_view = high_view;
    if (wide_view > high_view) high_view = wide_view;

    void *const device = at<void *>(DEVICE);
    Matrix world, view, lens;
    of(0x85cb30, &world, 0u);
    const Place down = once_long(root(DOWN_LONG), DOWN);
    tell(0x4664e0, &lens, 100.0f, 2000.0f, wide_view, high_view);
    const float BACK = -1000;
    const Place from = {kept((Exact)down.x * BACK + middle.x), kept((Exact)down.y * BACK + middle.y), kept((Exact)kept((Exact)down.z * BACK) + middle.z)};
    const Place up = once_long(root(UP_LONG), UPWARDS);
    ((void(__fastcall *)(Matrix *, const Place *, const Place *, const Place *))0x466660)(&view, &from, &middle, &up);
    ask(device, DRAWN_TO, on);
    ask(device, BEGINS);
    ask(device, CLEARED, 0u, 0u, (uint32_t)ALL_OF_IT, (uint32_t)GREY, 1.0f, 0u);
    Lamp lamp = {.kind = Lamp::FROM_AFAR, .as = Lamp::FROM_AFAR, .bright = {1, 1, 1, 1}, .shine = {0.25f, 0.25f, 0.25f, 1}, .all_over = {0.4f, 0.4f, 0.4f, 1}};
    const float once = kept(1.0f / (Exact)kept(root(LIGHT_LONG)));
    lamp.shines = {once, -once, once};
    lamp.reach = Lamp::VERY_FAR;
    ask(device, LAMP_SET, 0u, &lamp);
    for (uint32_t i = 0; i < LAMPS; i++) ask(device, LAMP_ON, i, i == 0 ? 1u : 0u);
    ask(device, MORE_BEGINS);
    ask(device, MATRIX_SET, (uint32_t)LENS, &lens);
    ask(device, MATRIX_SET, (uint32_t)VIEW, &view);
    ask(device, MATRIX_SET, (uint32_t)WORLD, &world);
    for (int32_t i = 0; i < in<int32_t>(self, OFFERED_MANY); i++) {
        const Offered &it = all()[i];
        model_drawn(it, part_in(in<void *>(it.is, 0xc), DISPLAY), grid, device);
    }
    ask(device, ENDS);
    ask(device, MORE_ENDS);
    ask(device, DRAWN_TO, 0u);
}

// ---- 0x573ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall follows_points(uint8_t *self, float seconds, uint32_t how, const Place *other) {
    g_repeats_zzzzzzzs++;
    enum Steered : uint32_t {
        TRAIN_REF = 0x44, DOES = 0x60, IS_HELD = 0xf4, CAR_PLACE = 0x130, CAR_AHEAD = 0x140, CAR_WAY = 0x160, WAITED = 0x180, WHEELS = 0x184, OFF_BY = 0x188, POINTS = 0x18c, POINTS_MANY = 0x192, NEXT = 0x194, TUNED = 0x29c
    };
    enum Tuned : uint32_t { KIND = 0, STEERS = 0x6c, VERSION = 0xbc, REACH = 0xd8, LAST_REACH = 0xdc, LOOKS_ON = 0xe0 };
    enum : uint32_t { RUNS_AS = 0x38c, FREELY = 0xc, IS_DRIVEN = 0x2f, THEN = 0x30, DOES_NEXT = 0x34, IS_CLEAR = 0x560720 };
    enum : int16_t { NO_POINT = -1 };
    struct Steering { float most, by; };
    struct Point { Place is; uint32_t unknown; };
    const uint8_t *const tuned = in<const uint8_t *>(self, TUNED);
    const Steering &steering = *(const Steering *)(tuned + STEERS);
    grid_known();
    if (!in(self, IS_HELD)) in<float>(self, WAITED) = kept((Exact)seconds + in<float>(self, WAITED));
    int16_t &next = in<int16_t>(self, NEXT);
    if (next < 0) {
        tell(0x56a660, self, seconds, how);
        return;
    }
    const auto many = [self] { return (int32_t)in<int16_t>(self, POINTS_MANY); };
    const auto point = [self](int32_t i) -> const Place & { return in<const Point *>(self, POINTS)[i].is; };
    const auto is_free = [self] { return in(reference(self, TRAIN_REF).its<TRAIN>(), RUNS_AS) == FREELY; };
    // a number of its own, in the newer kind: none when it is below 0
    const auto own = [tuned](Tuned which) { return *(const int32_t *)(tuned + KIND) == -1 && *(const int32_t *)(tuned + VERSION) >= 3 ? *(const float *)(tuned + which) : -1.0f; };
    const Place &place = in<Place>(self, CAR_PLACE);
    for (int32_t i = next; i < many(); i++) {
        const Place &it = point(i);
        const float past_x = kept((Exact)it.x - other->x), past_z = kept((Exact)it.z - other->z), x = kept((Exact)it.x - place.x);
        const Exact deep = (Exact)it.z - place.z;
        const float z = kept(deep), far_off = kept(root(deep * z + (Exact)x * x));
        float reach = own(LAST_REACH);
        if (reach < 0) reach = 2;
        if (i + 1 < many()) {
            const float further = own(REACH);
            if (!(further < 0)) reach = further;
            else if (!is_free()) reach = 3;
        }
        if (!(far_off < reach) && !((Exact)z * past_z + (Exact)x * past_x < 0)) continue;   // (neither there nor gone by)
        if (i + 1 < many()) {
            next = (int16_t)(i + 1);
            in(self, WAITED) = 0;
            return;
        }
        const bool is_driven = in(self, DOES) == IS_DRIVEN;
        next = NO_POINT;
        if (is_driven) ask(self, DOES_NEXT, (uint32_t)THEN);
        return;
    }
    const float TOO_LONG = 10;
    if (in<float>(self, WAITED) > TOO_LONG && !is_free()) {
        next = NO_POINT;
        return;
    }
    if (next < 0) return;
    float to_x = point(next).x, to_z = point(next).z;
    if (next + 1 < many()) {   // on towards the one after it
        float part = own(LOOKS_ON);
        if (part < 0) part = is_free() ? 0.25f : 0;
        if (part > 0) {
            const Place &after = point(next + 1);
            const Exact rest = 1.0f - (Exact)part;
            const float after_z = kept((Exact)part * after.z), rest_x = kept(rest * to_x), rest_z = kept(rest * to_z);
            to_x = kept((Exact)part * after.x + rest_x), to_z = kept((Exact)rest_z + after_z);
        }
    }
    const Exact x = (Exact)to_x - place.x, z = (Exact)to_z - place.z, length = root(x * x + z * z);
    Place way;
    if (length != 0) {
        const Exact once = 1.0f / length;
        way = {kept(x * once), kept(once * 0.0f), kept(z * once)};
    } else way = {kept(x), 0, 1};
    enum : uint32_t { ANGLE_TO = 0x50bea0 };
    const Exact angle = ((Exact(__fastcall *)(const void *, const Place *))ANGLE_TO)(self + CAR_WAY, &way);
    float &off_by = in<float>(self, OFF_BY);
    off_by = kept(angle);
    if (angle < -2.3561945557594299 || angle > 2.3561945557594299) {   // nearly behind: round the side where there is room
        const float WHOLE_TURN = 6.28318548f, ROOM = 4;
        const auto is_clear = [&](const void *ahead) { return tell<uint8_t>(IS_CLEAR, self, &place, ahead, ROOM) != 0; };
        const Place &ahead = in<Place>(self, CAR_AHEAD);
        const bool before = is_clear(&ahead);
        const Place back = {-ahead.x, -ahead.y, -ahead.z};
        const bool behind = is_clear(&back);
        if (off_by < 0 && !before && behind) off_by = kept((Exact)off_by + WHOLE_TURN);
        else if (off_by > 0 && !behind && before) off_by = kept((Exact)off_by - WHOLE_TURN);
    }
    const Exact wheels = -((Exact)steering.by * off_by);
    float &to = in<float>(self, WHEELS);
    const float as_wanted = kept(wheels);
    to = as_wanted;
    if (wheels > steering.most) to = steering.most;
    else if (as_wanted < -steering.most) to = -steering.most;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7cb120[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZS::LooksAtIt", 0x7cb120, first_0x7cb120, (&looks_at_it), &g_repeats_zzzzzzzs);
static const uint8_t first_0x41d9c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x16, 0x69, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZS::AdsLaidOut", 0x41d9c0, first_0x41d9c0, (&ads_laid_out), &g_repeats_zzzzzzzs);
static const uint8_t first_0xa00bf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf9, 0x84, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZS::PicturesDrawn", 0xa00bf0, first_0xa00bf0, (&pictures_drawn), &g_repeats_zzzzzzzs);
static const uint8_t first_0x573ef0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZZS::FollowsPoints", 0x573ef0, first_0x573ef0, (&follows_points), &g_repeats_zzzzzzzs);
