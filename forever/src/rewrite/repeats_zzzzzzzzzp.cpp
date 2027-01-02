// Groups of near-alike functions: what a thing refers to put anew, drops made for a spray, what swims or floats turned to where it goes, windows with a picture
// and a tip, letters compared whatever their case, what is drawn of a tree of boxes, how high a building is put
// (tested by tools/equiv/tests/repeats_zzzzzzzzzp.inc).
#include "exact_math.h"
#include "land_levels.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzp;

// ---- 0x508280 ----
// What a thing refers to, put anew; some of them note something more.
enum : uint32_t { NOTHING_MORE = 0, VALUE = 1, FLAG = 2 };
template <uint32_t SLOT, uint32_t TABLE, uint32_t ASSIGN, uint32_t NOTE = 0, uint32_t HOW = NOTHING_MORE> void __fastcall refers_anew(uint8_t *self, uint32_t, void *object, uint32_t value) {
    g_repeats_zzzzzzzzzp++;
    kept_anew(self + SLOT, TABLE, object, ASSIGN);
    if (HOW == VALUE) in(self, NOTE) = value;
    if (HOW == FLAG) self[NOTE] = (uint8_t)value;
}
void __thiscall refers_only_to(uint8_t *self, void *object) {
    g_repeats_zzzzzzzzzp++;
    of(0x4d2c10, self + 0xc4);   // (what was there first taken away)
    kept_anew(self + 0xc4, 0xf3342c, object, 0x4d2460);
}
void __thiscall refers_to_this(uint8_t *self, void *object) {
    g_repeats_zzzzzzzzzp++;
    kept_anew(self, 0xf30b3c, object, 0x4aa7e0);
}
void __thiscall refers_to_one_more(uint8_t *self, void *object) {
    g_repeats_zzzzzzzzzp++;
    enum At : uint32_t { ALL = 0xc, COUNT = 0x14, SIZE = 0x1c };
    kept_anew(in<uint8_t *>(self, ALL) + in(self, COUNT)++ * SIZE, 0xf2cd44, object, 0x771dd0);
}
void __thiscall refers_and_knows(uint8_t *self, void *object) {
    g_repeats_zzzzzzzzzp++;
    kept_anew(self + 0x500, 0xf6fc44, object, 0x79a280);
    self[0x51c] = 1;
}
void __thiscall one_of_them_refers(uint8_t *self, void *object, uint32_t which) {
    g_repeats_zzzzzzzzzp++;
    enum : uint32_t { ALL = 0x6c, SIZE = 0x1c };
    kept_anew(self + ALL + which * SIZE, 0xf75b08, object, 0x8156c0);
}
void __thiscall refers_and_shows(uint8_t *self, void *object) {
    g_repeats_zzzzzzzzzp++;
    kept_anew(self + 0x134, 0xf72040, object, 0x7cbf50);
    tell(0x84b150, self + 0x40, object);
}

// ---- 0x915780 ----
// The drops of a spray and its splashes, each a square picture with a place by luck.
struct Flat { float x, y; };
struct Flats { Flat *all; int32_t count; };
struct Drop {
    uint32_t unknown;
    Flat place, place_before;
    Flats corners, corners_too;
    uint32_t age;
    float size;
    uint32_t is_new, which, is_flat, kind, unused, turns;
    float fades;
    uint32_t unused_two[2];
    float times;
    uint32_t colour;
    uint32_t unknown_two;
    uint8_t is_shown, unknown_three[3];
    int32_t follows;
    uint32_t unknown_four[2], looks;
    uint32_t unknown_five[2], unused_three;
    uint32_t unknown_six[2], unused_four[2];
    uint32_t unknown_seven[2], unused_five;
};
static_assert(sizeof(Drop) == 0x98 && __builtin_offsetof(Drop, corners) == 0x14 && __builtin_offsetof(Drop, size) == 0x28 && __builtin_offsetof(Drop, turns) == 0x40 && __builtin_offsetof(Drop, times) == 0x50 &&
              __builtin_offsetof(Drop, is_shown) == 0x5c && __builtin_offsetof(Drop, looks) == 0x6c && __builtin_offsetof(Drop, unused_three) == 0x78 && __builtin_offsetof(Drop, unused_four) == 0x84);
struct Drops {
    Drop *all;
    int32_t room, count;
    void with_room(int32_t more) {
        if (count >= room) tell(0x914550, this, count + more);
    }
};
struct Spray {
    enum Flags : uint32_t { IS_STOPPED = 8, SPLASHES = 0x40 };
    uint32_t unknown[2], flags;
    Drops drops, splashes;
};
static_assert(__builtin_offsetof(Spray, drops) == 0xc && __builtin_offsetof(Spray, splashes) == 0x18);
enum SpraySettings : uint32_t {
    CORNERS = 0x10f0b40, DROP_LEAST = 0x10f0b44, DROP_MORE = 0x10f0b48, SPLASH_LEAST = 0x10f0b4c, SPLASH_MORE = 0x10f0b50, DROP_KIND = 0x10f0b54, DROP_COLOUR = 0x10f0b58,
    SPLASH_TURNS = 0x10f0b5c, DROPS_MOST = 0x10f0ba0, SPLASHES_MOST = 0x10f0ba4, SPRAYS = 0x133a0f4, SPRAYS_WIDE = 0x40
};
void drop_shaped(Drop &drop) {
    const Exact size = drop.size, half = (Exact)in<float>(at<void *>(SPRAYS), SPRAYS_WIDE) * size;
    const float off = kept(half * 1.5f - half);
    const float top = kept(-size), bottom = kept((3.0f * size - size) + size);
    const Flat corners[] = {{kept(-half - off), top}, {kept(off + half), top}, {kept(-half), bottom}, {kept(half), bottom}};
    for (uint32_t i = 0; i < 4; i++) drop.corners_too.all[i] = drop.corners.all[i] = corners[i];
}
void drop_placed(Drop &drop) {
    const float y = kept(luck());
    drop.place.x = kept(luck());
    drop.place.y = y;
    drop.place_before = drop.place;
}
void drop_begun(Drop &drop, uint32_t which, bool is_flat) {
    enum : uint32_t { ROOM = 0x46f560 };
    drop.fades = -1;
    tell(ROOM, &drop.corners, at(CORNERS));
    tell(ROOM, &drop.corners_too, at(CORNERS));
    drop.colour = at(DROP_COLOUR);
    drop.age = 0, drop.is_new = 1, drop.which = which, drop.is_flat = is_flat, drop.unused = 0;
    drop.unused_two[0] = drop.unused_two[1] = 0, drop.times = 1;
    drop.is_shown = 1, drop.follows = -1, drop.looks = 2;
    drop.unused_three = drop.unused_four[0] = drop.unused_four[1] = drop.unused_five = 0;
    drop_shaped(drop);
}
void drops_made(Drops &drops, int32_t from) {
    for (int32_t i = from; i < drops.count; i++) {
        Drop &drop = drops.all[i];
        drop_placed(drop);
        drop.size = kept(luck() * at<float>(DROP_MORE) + at<float>(DROP_LEAST));
        drop.kind = luck() > at<float>(DROP_KIND);
        drop.turns = 0;
        drop_begun(drop, i, false);
    }
}
void splashes_made(Drops &splashes, int32_t from) {
    for (int32_t i = from; i < splashes.count; i++) {
        Drop &drop = splashes.all[i];
        drop_placed(drop);
        drop.size = kept(luck() * at<float>(SPLASH_MORE) + at<float>(SPLASH_LEAST));
        drop.kind = 1;
        const Exact way = luck();
        *(float *)&drop.turns = kept(((way + way) - 1.0f) * at<float>(SPLASH_TURNS));
        drop_begun(drop, i, true);
    }
}
void __fastcall all_drops_made(Spray *self) {
    g_repeats_zzzzzzzzzp++;
    self->drops.count = at<int32_t>(DROPS_MOST);
    self->drops.with_room(1);
    drops_made(self->drops, 0);
}
void __fastcall all_splashes_made(Spray *self) {
    g_repeats_zzzzzzzzzp++;
    if (!(self->flags & Spray::SPLASHES)) return;
    self->splashes.count = at<int32_t>(SPLASHES_MOST);
    self->splashes.with_room(1);
    splashes_made(self->splashes, 0);
}
void __thiscall more_drops_made(Spray *self, int32_t more) {
    g_repeats_zzzzzzzzzp++;
    if (self->flags & Spray::IS_STOPPED) return;
    const int32_t before = self->drops.count, wanted = before + more, most = at<int32_t>(DROPS_MOST);
    self->drops.count = wanted > most ? most : wanted;
    self->drops.with_room(0x20);
    drops_made(self->drops, before);
}
void __fastcall spray_filled(Spray *self) {
    g_repeats_zzzzzzzzzp++;
    if (self->flags & Spray::IS_STOPPED) return;
    tell(0x915bb0, self, at(DROPS_MOST));
    if (!(self->flags & Spray::SPLASHES)) return;
    const int32_t before = self->splashes.count;
    self->splashes.count = at<int32_t>(SPLASHES_MOST);
    self->splashes.with_room(1);
    splashes_made(self->splashes, before);
}

// ---- 0x7c2ac0 ----
// Something on the water goes on to a place: turned to it by as much as it may, then moved the way it faces. Whether it isn't there yet.
const float HALF_ROUND = 3.1415927f, ROUND = 6.2831855f;
template <uint32_t POSE, uint32_t ANGLE> uint8_t __thiscall goes_to(uint8_t *self, const Place *to, float step) {   // (ANGLE: where the angle it faces is kept; 0: only in its pose)
    g_repeats_zzzzzzzzzp++;
    enum : uint32_t { TURN = 0xc208c0 };
    const float no_way = 9.99999997e-07f, third = 0.33333334f;
    Matrix &pose = in<Matrix>(self, POSE);
    const Place here = pose.place();
    const float x_off = kept((Exact)to->x - here.x);
    const Exact z_off = (Exact)to->z - here.z;
    const float far_off = kept(root(z_off * z_off + (Exact)x_off * x_off));
    Exact way = ANGLE ? (Exact)in<float>(self, ANGLE) : -turned_from(pose[8], pose[10]);
    const float faces = kept(way);
    if (far_off > no_way) {
        const Exact each = 1.0f / (Exact)far_off;
        way = -turned_from(x_off * each, each * kept(z_off));
    }
    while (way - faces > HALF_ROUND) way -= ROUND;
    while (faces - way > HALF_ROUND) way += ROUND;
    const Exact off = __builtin_fabsl(faces - way), more = third * off * step;
    const float moves = kept(step - more);
    float turns = kept(step + more);
    const Exact sharpest = far_off > no_way ? (Exact)moves / far_off + (Exact)moves / far_off : (Exact)ROUND;
    if (turns < sharpest) turns = kept(sharpest);
    if (!(off < turns)) way = faces > way ? (Exact)faces - turns : (Exact)turns + faces;
    float angle = kept(way);
    if (!ANGLE) way = angle;
    if (way < 0) way += ROUND, angle = kept(way);
    if (!ANGLE) way = angle;
    if (way >= ROUND) way -= ROUND, angle = kept(way);
    if (ANGLE) in<float>(self, ANGLE) = angle;
    pose = UNMOVED;
    tell(TURN, &pose, angle);
    if (moves > far_off) {
        pose.bits() = *(const Bits *)to;
        return 0;
    }
    const float x = kept(-sine(angle) * moves), y = kept((Exact)moves * 0.0f);
    const float z = kept(cosine(angle) * moves + here.z);
    pose[14] = z, pose[12] = kept((Exact)x + here.x), pose[13] = kept((Exact)y + here.y);
    return 1;
}

// ---- 0x88c3d0 ----
// A window given its button, with a picture and a tip.
template <uint32_t OWNER, uint32_t PICTURE, uint32_t TIP> void __thiscall button_given(uint8_t *self, void *window) {
    g_repeats_zzzzzzzzzp++;
    enum : uint32_t { SIZE = 0x164, MADE = 0x6a2620, COMMAND = 0x9165, GIVEN = 0x6649b0, ITS_TIP = 0x9c };
    uint8_t *const button = (uint8_t *)made_new(SIZE, MADE, 0u, 0u, self + OWNER, (uint32_t)COMMAND);
    {
        const Picture picture(PICTURE);
        tell(GIVEN, window, button, &picture);
    }
    const GameTextRef tip(words(TIP));
    tell(0xbd14e0, button + ITS_TIP, &tip);
}

// ---- 0xcd2f10 ----
// Which of two texts comes first, whatever the case of their letters; both are left where they first differ.
template <class A, class B> int32_t __fastcall letters_compared(const A **one, const B **other) {
    g_repeats_zzzzzzzzzp++;
    const auto small_letter = [](int32_t letter) { return ((int32_t(__cdecl *)(int32_t))0xdde005)(letter); };
    for (; *one && *other && **one && **other; ++*one, ++*other) {
        const int32_t its = small_letter(**one), others = small_letter(**other);
        if (its != others) return its < others ? -1 : 1;
    }
    if (*one && **one) return 1;
    return *other && **other ? -1 : 0;
}

// ---- 0x8905d0 ----
// A tree of boxes, each of four in the level below it: all that stands in those that are seen is drawn, told how far off its box is.
struct TreeBox {
    void *its[4];
    Place low;
    uint32_t unknown;
    Place high;
    uint32_t unknown_two;
    int32_t many;
    uint32_t unknown_three[3];
};
static_assert(sizeof(TreeBox) == 0x40 && __builtin_offsetof(TreeBox, many) == 0x30);
struct TreeLevel { int32_t wide; uint32_t unknown; TreeBox *boxes; };
struct SeenSides {
    uint32_t unknown[4];
    struct { Place out; uint32_t unknown; float beyond; uint32_t unknown_two[3]; } all[6];
};
static_assert(sizeof(SeenSides) == 0xd0);
struct BoxTree {
    uint8_t unknown[0x390];
    TreeLevel **levels;
    TreeBox &box(int32_t level, int32_t column, int32_t row) { return levels[level]->boxes[levels[level]->wide * row + column]; }
};
float how_far(const TreeBox &box, const Place &from) {   // (nothing when it is inside)
    const auto within = [](float its, float low, float high) { return its > high ? high : its < low ? low : its; };
    const Exact z = (Exact)within(from.z, box.low.z, box.high.z) - from.z, y = (Exact)within(from.y, box.low.y, box.high.y) - from.y;
    const float x = kept((Exact)within(from.x, box.low.x, box.high.x) - from.x);
    return kept(root((z * z + y * y) + (Exact)x * x));
}
enum : uint32_t { ALL_DRAWN = 0x88efe0, ALL_DRAWN_AS = 0x88f1e0, DRAWS = 0, DRAWS_AS = 4 };
template <class... As> void box_drawn(BoxTree *tree, int32_t level, int32_t column, int32_t row, float far_off, As... as) {
    for (uint32_t i = 0; i < 4; i++)
        if (void *const its = tree->box(level, column, row).its[i]) ask(its, sizeof...(As) ? DRAWS_AS : DRAWS, far_off, as...);
}
template <class Below> void boxes_below(int32_t level, int32_t column, int32_t row, Below below) {
    if (level <= 0) return;
    for (int32_t i = 0; i < 4; i++) below(level - 1, column * 2 + (i & 1), row * 2 + (i >> 1));
}
// how many of a box's corners are on the seen side of one side (each way of adding is the game's own)
template <uint32_t FIRST_ONES, int FIRST, int REST> uint32_t corners_within(const TreeBox &box, const Place &out, float far_off) {
    uint32_t many = 0;
    for (uint32_t i = 0; i < 8; i++) {
        const Exact x = (Exact)(i & 1 ? box.high : box.low).x * out.x, y = (Exact)(i & 2 ? box.high : box.low).y * out.y, z = (Exact)(i & 4 ? box.high : box.low).z * out.z;
        many += (i < FIRST_ONES ? summed<FIRST>(x, y, z) : summed<REST>(x, y, z)) - far_off < 0;
    }
    return many;
}
template <uint32_t FIRST_ONES, int FIRST, int REST, uint32_t WHOLE, class... As>
void seen_drawn(BoxTree *tree, int32_t level, int32_t column, int32_t row, const SeenSides *seen, const Place *from, float far_off, As... as) {
    const TreeBox &box = tree->box(level, column, row);
    if (box.many <= 0) return;
    uint32_t whole_ones = 0;
    for (const auto &side : seen->all) {
        const uint32_t within = corners_within<FIRST_ONES, FIRST, REST>(box, side.out, side.beyond);
        if (!within) return;
        whole_ones += within == 8;
    }
    box_drawn(tree, level, column, row, far_off < 0 ? how_far(box, *from) : far_off, as...);
    boxes_below(level, column, row, [=](int32_t to, int32_t x, int32_t z) {
        if (whole_ones == 6) tell(WHOLE, tree, to, x, z, from, far_off, as...);
        else seen_drawn<FIRST_ONES, FIRST, REST, WHOLE>(tree, to, x, z, seen, from, far_off, as...);
    });
}
void __thiscall seen_tree_drawn(BoxTree *self, int32_t level, int32_t column, int32_t row, const SeenSides *seen, const Place *from, float far_off) {
    g_repeats_zzzzzzzzzp++;
    seen_drawn<2, 21, 102, ALL_DRAWN>(self, level, column, row, seen, from, far_off);
}
void __thiscall seen_tree_drawn_as(BoxTree *self, int32_t level, int32_t column, int32_t row, const SeenSides *seen, const Place *from, float far_off, uint32_t as) {
    g_repeats_zzzzzzzzzp++;
    seen_drawn<3, 102, 210, ALL_DRAWN_AS>(self, level, column, row, seen, from, far_off, as);
}

// ---- 0x4bc130 ----
// How high a building is put: by the land in its middle, or by the water there, with the steps it is raised by.
struct Squares { int32_t left, top, right, bottom, unused[2]; };
enum : uint32_t { STEPS_TO = 0x85cae0, STEPS_HIGH = 0x85cb20 };
int32_t steps_at_middle(uint8_t *self, uint32_t square, uint32_t design, uint32_t raised) {
    enum : uint32_t { ITS_SQUARES = 0x1c, FLOATS = 0x28, FLOATS_BY = 0x2c, WATER = 0x436770, WATER_AT = 0x93da00 };
    const LandHeights &land = *land_heights();
    const int32_t column = self[square], row = self[square + 1];
    Squares squares;
    tell(0x843900, &squares);
    void *const &its = in<void *>(self, design);
    ask(its, ITS_SQUARES, &squares);
    const auto middle = [](int32_t from, int32_t to, int32_t at) { return (Exact)(to - from + 1) * 0.5f + at; };
    float x = kept(middle(squares.left, squares.right, column) * land.square_wide);
    x = kept((Exact)x + land.left);
    const float z = kept(middle(squares.top, squares.bottom, row) * land.square_deep + land.top);
    uint32_t unused;
    float high;
    if (tell<uint8_t>(WATER_AT, called<void *>(WATER), (uint32_t)self[square], (uint32_t)self[square + 1], &unused, &high)) {
        if (ask<uint8_t>(its, FLOATS)) in(self, raised) = ask(its, FLOATS_BY);
    } else high = kept(height_at<true, true>(land, x, z));
    return ((int32_t(__stdcall *)(float))STEPS_TO)(high) + in<int32_t>(self, raised);
}
Exact high_by(int32_t steps) { return ((Exact(__fastcall *)(int32_t))STEPS_HIGH)(steps); }
Exact __fastcall building_high(uint8_t *self) {
    g_repeats_zzzzzzzzzp++;
    enum At : uint32_t { DESIGN = 0x2e0, SQUARE = 0x390, RAISED = 0x394 };
    return high_by(steps_at_middle(self, SQUARE, DESIGN, RAISED));
}
Exact __fastcall put_high(uint8_t *self) {   // (by hand higher still, unless a key is held)
    g_repeats_zzzzzzzzzp++;
    enum At : uint32_t { IS_FIXED = 0x16c, DESIGN = 0x1b8, SQUARE = 0x1e0, RAISED = 0x1e4, BY_HAND = 0x1ec };
    enum : uint32_t { KEYS = 0x436100, KEYS_HELD = 0x1313c64, IS_LEVEL = 2, KEY_WORKS = 0x10edc40, MAY_BE = 0x78 };
    const int32_t steps = steps_at_middle(self, SQUARE, DESIGN, RAISED);
    int32_t &by_hand = in<int32_t>(self, BY_HAND);
    const auto is_held = [](bool works) {
        called(KEYS);
        return (at(KEYS_HELD) & IS_LEVEL) && (at(KEY_WORKS) != 0) == works;
    };
    if (is_held(false) || is_held(true)) {
        by_hand = 0;
        return high_by(steps);
    }
    if (self[IS_FIXED]) return high_by(steps + by_hand);
    int32_t wanted = by_hand + steps;
    if (!ask<uint8_t>(in<void *>(self, DESIGN), MAY_BE, &wanted)) return high_by(steps);
    by_hand = wanted > steps ? wanted - steps : 0;
    return high_by(wanted > steps ? wanted : steps);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x508280[] = {0x6a, 0xff, 0x68, 0x38, 0x96, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::RefersTo", 0x508280, first_0x508280, (&refers_anew<0xc0, 0xf36c18, 0x5068d0, 0xdc, VALUE>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x55add0[] = {0x6a, 0xff, 0x68, 0xb8, 0xe7, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::RefersToOne", 0x55add0, first_0x55add0, (&refers_anew<0x9c, 0xf35618, 0x4e6410, 0xd4, FLAG>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x55ae80[] = {0x6a, 0xff, 0x68, 0xd8, 0xe7, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::RefersToOther", 0x55ae80, first_0x55ae80, (&refers_anew<0xb8, 0xf35618, 0x4e6410, 0xd5, FLAG>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x4d3390[] = {0x6a, 0xff, 0x68, 0x38, 0x42, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::RefersOnlyTo", 0x4d3390, first_0x4d3390, (&refers_only_to), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x55ac90[] = {0x6a, 0xff, 0x68, 0x78, 0xe7, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::RefersToThis", 0x55ac90, first_0x55ac90, (&refers_to_this), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x7722b0[] = {0x6a, 0xff, 0x68, 0x68, 0x15, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::RefersToOneMore", 0x7722b0, first_0x7722b0, (&refers_to_one_more), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x79aad0[] = {0x6a, 0xff, 0x68, 0x88, 0x52, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::RefersAndKnows", 0x79aad0, first_0x79aad0, (&refers_and_knows), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x820aa0[] = {0x6a, 0xff, 0x68, 0x38, 0xe5, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::OneOfThemRefers", 0x820aa0, first_0x820aa0, (&one_of_them_refers), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0xaa97d0[] = {0x6a, 0xff, 0x68, 0x58, 0x7b, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::RefersAndShows", 0xaa97d0, first_0xaa97d0, (&refers_and_shows), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x915780[] = {0x83, 0xec, 0x30, 0xa1, 0xa0, 0x0b, 0x0f, 0x01, 0x53, 0x56, 0x8b, 0xf1, 0x3b, 0x46};
REWRITE("RepeatsZZZZZZZZZP::AllDropsMade", 0x915780, first_0x915780, (&all_drops_made), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x915990[] = {0x83, 0xec, 0x34, 0x56, 0x8b, 0xf1, 0xf6, 0x46, 0x08, 0x40, 0x89, 0x74, 0x24, 0x0c};
REWRITE("RepeatsZZZZZZZZZP::AllSplashesMade", 0x915990, first_0x915990, (&all_splashes_made), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x915bb0[] = {0x83, 0xec, 0x2c, 0x56, 0x8b, 0xf1, 0xf6, 0x46, 0x08, 0x08, 0x89, 0x74, 0x24, 0x08};
REWRITE("RepeatsZZZZZZZZZP::MoreDropsMade", 0x915bb0, first_0x915bb0, (&more_drops_made), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x915df0[] = {0x83, 0xec, 0x34, 0x56, 0x8b, 0xf1, 0xf6, 0x46, 0x08, 0x08, 0x89, 0x74, 0x24, 0x0c};
REWRITE("RepeatsZZZZZZZZZP::SprayFilled", 0x915df0, first_0x915df0, (&spray_filled), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x7c2ac0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x38, 0x8b, 0x81, 0x80, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZP::GoesTo", 0x7c2ac0, first_0x7c2ac0, (&goes_to<0x50, 0x110>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0xa10bc0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x38, 0x8b, 0x81, 0xb0, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZP::GoesToToo", 0xa10bc0, first_0xa10bc0, (&goes_to<0x80, 0>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x88c3d0[] = {0x6a, 0xff, 0x68, 0xdb, 0x4d, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::ButtonGiven", 0x88c3d0, first_0x88c3d0, (&button_given<0x68, 0xf40130, 0xf7a198>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x8b14b0[] = {0x6a, 0xff, 0x68, 0x3b, 0x53, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::ButtonGivenToo", 0x8b14b0, first_0x8b14b0, (&button_given<0x8c, 0xf56200, 0xf5d2a0>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x8b6810[] = {0x6a, 0xff, 0x68, 0xfb, 0x59, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZP::ButtonGivenThree", 0x8b6810, first_0x8b6810, (&button_given<0x14c, 0xf56200, 0xf5d2a0>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0xcd2f10[] = {0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x85, 0xc0, 0x57, 0x8b, 0xfa, 0x74, 0x6a, 0x83, 0x3f};
REWRITE("RepeatsZZZZZZZZZP::LettersCompared", 0xcd2f10, first_0xcd2f10, (&letters_compared<char, char>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0xcd2fc0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x85, 0xc0, 0x57, 0x8b, 0xfa, 0x74, 0x6e, 0x83, 0x3f};
REWRITE("RepeatsZZZZZZZZZP::LettersComparedWide", 0xcd2fc0, first_0xcd2fc0, (&letters_compared<char, uint16_t>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0xcd3230[] = {0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x85, 0xc0, 0x57, 0x8b, 0xfa, 0x74, 0x6f, 0x83, 0x3f};
REWRITE("RepeatsZZZZZZZZZP::WideLettersCompared", 0xcd3230, first_0xcd3230, (&letters_compared<uint16_t, char>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0xcd32e0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x85, 0xc0, 0x57, 0x8b, 0xfa, 0x74, 0x73, 0x83, 0x3f};
REWRITE("RepeatsZZZZZZZZZP::WideLettersComparedWide", 0xcd32e0, first_0xcd32e0, (&letters_compared<uint16_t, uint16_t>), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x8905d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xae, 0x4f, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZP::SeenTreeDrawn", 0x8905d0, first_0x8905d0, (&seen_tree_drawn), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x890b50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xce, 0x4f, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZP::SeenTreeDrawnAs", 0x890b50, first_0x890b50, (&seen_tree_drawn_as), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x4bc130[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZP::BuildingHigh", 0x4bc130, first_0x4bc130, (&building_high), &g_repeats_zzzzzzzzzp);
static const uint8_t first_0x582e70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZZZZP::PutHigh", 0x582e70, first_0x582e70, (&put_high), &g_repeats_zzzzzzzzzp);
